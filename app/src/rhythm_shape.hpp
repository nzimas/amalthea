// The structured rhythms every DRUMATIC engine draws by default, and the curves of its FEEL (docs/DRUMATIC.md, FEEL).
//
// A loop of any length is cut into beats (four steps, three on a triplet clock; what is left over makes the last beats
// shorter: 7 is 4 + 3, 10 is 4 + 3 + 3), the beats go in pairs, and a FIGURE says which places of a pair a drum takes,
// in which order. The same places come back in every pair, so the loop repeats inside itself; the last pair may turn
// round. DENSITY adds places in that order, one by one.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
namespace amalthea {
enum RhythmFigure : int { RfGround, RfAnswer, RfSteady, RfMotif, RfLong, RhythmFigures };   // a kick's, a snare's, the hats', a figure of three, a long sound's
constexpr int RhythmShapeMax = 32;

// ---- the FEEL's curves. DENSITY: the share of the steps that play, slow at first (40 % is a quarter of them) and all of
// them at 100 %. COMPLEXITY: how often the rhythm plays up, slower still (20 % is one bar in twenty or so).
inline float feelShare(int density) { const float d = std::clamp(density / 1000.f, 0.f, 1.f); return d * std::sqrt(d); }
inline float feelTurns(int complexity) { const float c = std::clamp(complexity / 1000.f, 0.f, 1.f); return c * (.15f + .85f * c); }
// ... and back: the DENSITY and COMPLEXITY that do what a value of the straight curves did (sessions from before).
inline int feelDensityOf(float share) { return std::clamp(int(std::ceil(std::pow(std::clamp(share, 0.f, 1.f), 2.f / 3.f) * 1000.f - 1e-3f)), 0, 1000); }
inline int feelComplexityOf(float turns) { return std::clamp(int(std::lround((std::sqrt(.0225f + 3.4f * std::clamp(turns, 0.f, 1.f)) - .15f) / 1.7f * 1000.f)), 0, 1000); }
// A BYTEME row plays a whole break (kick, snare and hats), so it thins sooner: at 40 % its hats are half there.
inline float feelBreakShare(int density) { return std::pow(feelShare(density), 1.3f); }
inline int feelBreakDensityOf(float share) { return feelDensityOf(std::pow(std::clamp(share, 0.f, 1.f), 1 / 1.3f)); }
// A clock faster than sixteenths (`perSixteenth` steps in one) spreads the same hits over more steps: never a swarm for
// the clock's sake. All of them still at 100 %.
inline float feelSpread(float share, float perSixteenth) { return perSixteenth > 1 ? share / (1 + (perSixteenth - 1) * (1 - share * share)) : share; }
// The share a drum plays: at 40 % a kick takes four steps of sixteen, a snare two, hats eight, a long sound one.
inline float feelShareOf(int density, int figure, float perSixteenth = 1) {
  const float power = figure == RfAnswer ? 1.5f : figure == RfSteady ? .5f : figure == RfLong ? 2.f : 1.f;
  return feelSpread(std::pow(feelShare(density), power), perSixteenth);
}
// Whether a draw is a structured one: always with COMPLEXITY at 0, then less and less often (half the draws at 45 %).
inline bool feelStructured(int complexity, uint32_t seed) {
  uint32_t h = seed ^ 0x6c8e9cf5u; h ^= h >> 16; h *= 0x85ebca6bu; h ^= h >> 13; h *= 0xc2b2ae35u; h ^= h >> 16;
  return float(h >> 8) * (1.f / 16777216.f) >= 2 * feelTurns(complexity);
}
// (clusters of hits, rolls and the like: only with DENSITY this high)
constexpr int FeelCrowded = 600;

struct RhythmShape {
  int len = 0;
  int order[RhythmShapeMax]{};      // the steps, the first to play first
  float accent[RhythmShapeMax]{};   // each step's, 0 .. 1
};
inline RhythmShape rhythmShape(uint32_t seed, int figure, int len, int beat = 4) {
  RhythmShape o;
  o.len = len = std::clamp(len, 1, RhythmShapeMax); beat = std::max(2, beat);
  uint32_t s = seed * 0x9e3779b1u ^ 0x5bd1e995u; if (!s) s = 1;
  auto uni = [&] { s ^= s << 13; s ^= s >> 17; s ^= s << 5; uint32_t h = s; h ^= h >> 16; h *= 0x85ebca6bu; h ^= h >> 13; return float(h >> 8) * (1.f / 16777216.f); };
  auto below = [&](int n) { return std::min(n - 1, int(uni() * float(n))); };
  for (int k = 0; k < 4; ++k) uni();
  // the beats, and the pairs they go in (three beats make one group of three, the last of an odd count too)
  int start[RhythmShapeMax], size[RhythmShapeMax];
  const int beats = (len + beat - 1) / beat;
  for (int b = 0, at = 0; b < beats; ++b) { start[b] = at; size[b] = len / beats + (b < len % beats); at += size[b]; }
  const int pairs = std::max(1, beats / 2);
  auto beatsIn = [&](int c) { return c == pairs - 1 ? beats - 2 * c : 2; };
  auto pairStep = [&](int c) { return start[2 * c]; };
  auto pairLen = [&](int c) { return (c == pairs - 1 ? len : start[2 * c + 2]) - start[2 * c]; };
  // first, then the middle, then the others: a loop half full is the same in both halves
  int pairAt[RhythmShapeMax], beatAt[RhythmShapeMax];
  auto fromMiddle = [](int *out, int n) { int k = 0; out[k++] = 0; if (n > 1) out[k++] = n / 2; for (int i = 1; i < n; ++i) if (i != n / 2) out[k++] = i; };
  fromMiddle(pairAt, pairs); fromMiddle(beatAt, beats);
  bool taken[RhythmShapeMax]{}; int n = 0;
  auto put = [&](int step) { if (step >= 0 && step < len && !taken[step]) { taken[step] = true; o.order[n++] = step; } };
  enum { Head, Mid, Last, Second };
  auto place = [&](int b, int where) {   // a place in a beat; -1: this beat is too short for it
    switch (where) {
    case Head: return start[b];
    case Mid: return size[b] > 1 ? start[b] + size[b] / 2 : -1;
    case Last: return size[b] > 2 ? start[b] + size[b] - 1 : -1;
    default: return size[b] > 3 ? start[b] + 1 : -1;
    }
  };
  // a place in a pair: beat * 4 + where; -1: none
  auto inPair = [&](int c, int code) { const int b = code >> 2; return code < 0 || b >= beatsIn(c) ? -1 : place(2 * c + b, code & 3); };
  constexpr int H0 = 0, M0 = 1, L0 = 2, H1 = 4, M1 = 5, L1 = 6, H2 = 8, None = -1, Entries = 5;
  int first[RhythmShapeMax], firsts = 0;   // the figure's own first places (the accents)
  const bool turn = pairs > 1 && uni() < .4f;   // the last pair answers: its second and third places change over
  auto figures = [&](auto &&of) {   // the same entries for every pair, one entry at a time over all the pairs
    for (int e = 0; e < Entries; ++e) for (int k = 0; k < pairs; ++k) {
      const int c = pairAt[k], at = turn && c == pairs - 1 && (e == 1 || e == 2) ? 3 - e : e, step = of(c, at);
      if (e == 0 && step >= 0) first[firsts++] = step;
      put(step);
    }
  };
  switch (figure) {
  case RfGround: {
    static const int codes[5][Entries] = {{H0, H1, M1, L1, H2}, {H0, M1, H1, L0, H2}, {H0, L0, M1, H1, H2}, {H0, L1, H1, M0, H2}, {H0, M0, M1, H1, H2}};
    const float u = uni(); const int v = u < .3f ? 0 : 1 + below(4);
    figures([&](int c, int e) { return inPair(c, codes[v][e]); });
    break;
  }
  case RfAnswer: {   // the backbeat, early or late in one half, or once in half time
    const float u = uni(); int v = u < .4f ? 0 : 1 + below(4); if (pairs == 1 && v == 4) v = 0;
    const bool odd0 = pairs == 1 && uni() < .5f;
    figures([&](int c, int e) {
      static const int straight[] = {H1, H2, L1, M1, M0}, early[] = {M0, L1, H1, H2, M1}, late[] = {M1, L0, H1, H2, M0},
                       halfOn[] = {H0, L1, M1, H1, H2}, halfOff[] = {None, None, L1, M1, H1};
      const bool odd = (c & 1) || odd0;
      const int *l = v == 0 ? straight : v == 1 ? (odd ? early : straight) : v == 2 ? (odd ? late : straight) : v == 3 ? (odd ? straight : late) : (odd ? halfOn : halfOff);
      return inPair(c, l[e]);
    });
    break;
  }
  case RfSteady: {   // the same places in every beat
    static const int lists[6][4] = {{Head, Mid, Last, Second}, {Mid, Head, Last, Second}, {Head, Last, Mid, Second}, {Mid, Last, Head, Second}, {Head, Second, Mid, Last}, {Mid, Second, Head, Last}};
    const float u = uni(); const int *l = lists[u < .3f ? 0 : 1 + below(5)];
    for (int e = 0; e < 4; ++e) for (int k = 0; k < beats; ++k) { const int step = place(beatAt[k], l[e]); if (!e && step >= 0) first[firsts++] = step; put(step); }
    break;
  }
  case RfMotif: {   // three hits spread over the pair (3 + 3 + 2 on eight steps), turned
    const int turned = below(std::max(1, pairLen(0)));
    figures([&](int c, int e) { const int l = pairLen(c), hits = l >= 6 ? 3 : 2; return e < hits ? pairStep(c) + (e * l / hits + (l >= 6 && l % 3 && e ? 1 : 0) + turned) % l : -1; });
    break;
  }
  default: {   // LONG: one place in the loop, then the same half a loop later
    const int b = below(beats), where = uni() < .6f ? Head : Mid, step = std::max(place(b, where), start[b]);
    first[firsts++] = step; put(step); if (beats > 1) put(place((b + beats / 2) % beats, Head));
    break;
  }
  }
  for (int where : {Head, Mid, Last, Second}) for (int k = 0; k < beats; ++k) put(place(beatAt[k], where));
  for (int i = 0; i < len; ++i) put(i);
  for (int i = 0; i < len; ++i) o.accent[i] = .14f + .06f * uni();
  for (int b = 0; b < beats; ++b) { if (const int m = place(b, Mid); m >= 0) o.accent[m] = .36f + .04f * uni(); o.accent[start[b]] = .6f + .04f * uni(); }
  for (int k = 0; k < firsts; ++k) if (figure != RfSteady || k * 2 < firsts) o.accent[first[k]] = .92f - .01f * float(std::min(k, 8));
  return o;
}
} // namespace amalthea
