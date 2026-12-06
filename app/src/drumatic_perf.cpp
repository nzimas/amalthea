// DRUMATIC's PERFORMANCE: what X and A held do, drawn from a seed (drumatic_perf.hpp). Pure: the audio calls it.
#include "drumatic_perf.hpp"
#include "granola.hpp"
#include <algorithm>
#include <cmath>
namespace amalthea {
namespace {
uint32_t mix32(uint32_t h) { h ^= h >> 16; h *= 0x85ebca6bu; h ^= h >> 13; h *= 0xc2b2ae35u; h ^= h >> 16; return h; }
struct Rng {
  uint32_t s;
  explicit Rng(uint32_t seed) : s(mix32(seed) | 1) {}
  uint32_t next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
  float uni() { return float(next() >> 8) * (1.f / 16777216.f); }
  float between(float a, float b) { return a + (b - a) * uni(); }
  int below(int n) { return n > 0 ? int(next() % uint32_t(n)) : 0; }
  bool chance(float p) { return uni() < p; }
  // one of n weights
  int pick(const float *w, int n) { float sum = 0; for (int i = 0; i < n; ++i) sum += w[i]; float x = uni() * sum; for (int i = 0; i < n; ++i) { if ((x -= w[i]) < 0) return i; } return n - 1; }
};
int bits(uint32_t m) { int n = 0; for (; m; m &= m - 1) ++n; return n; }
int nth(uint32_t m, int i) { for (int k = 0; k < 32; ++k) if (m >> k & 1) { if (i-- == 0) return k; } return -1; }
} // namespace

const char *drumaticWarpName(int w) {
  static const char *n[] = {"", "STUTTER", "REPEAT", "HALF", "DOUBLE"};
  return n[std::clamp(w, 0, 4)];
}

int drumaticShufflePieceSteps(uint32_t seed) {
  Rng r(seed ^ 0x51a7e5u);
  const float w[3] = {3, 4, 2};   // half a beat, a beat, half a bar
  static const int steps[3] = {2, 4, 8};
  return steps[r.pick(w, 3)];
}

void drumaticShufflePiece(uint32_t seed, long long piece, int steps, const DrumaticShuffleRows &rows, DrumaticShufflePiece &out) {
  out = DrumaticShufflePiece{};
  Rng press(seed ^ 0x9e3779b9u);
  const float spice = press.between(.7f, 1.3f);          // how much breaks and twists, this press
  const float warpChance = press.between(.12f, .38f) * spice, twistChance = press.between(.12f, .3f) * spice;
  Rng r(seed ^ mix32(uint32_t(piece) * 0x2545f491u ^ uint32_t(piece >> 32) * 0x9e3779b1u));
  steps = std::max(1, steps);
  const long long at = piece * steps;                    // the piece's first sixteenth
  const bool barStart = at % 16 == 0, barEnd = (at + steps) % 16 == 0;
  // ---- the trade: each playing row plays a source's steps (now and then its own); never everyone on their own
  const uint32_t playing = rows.playing, sources = rows.sources & rows.playing;
  const int ns = bits(sources);
  if (ns >= 1 && bits(playing) >= 2) {
    bool moved = false;
    for (int k = 0; k < DrumaticPerfRows; ++k) {
      if (!(playing >> k & 1)) continue;
      if (barStart && (rows.kicks >> k & 1)) continue;   // a kick keeps the bar's first piece
      const uint32_t others = sources & ~(1u << k);
      if (!others || ((sources >> k & 1) && r.chance(.3f))) continue;
      out.row[size_t(k)].source = nth(others, r.below(bits(others)));
      moved = true;
    }
    if (!moved) {   // a row that may move, moved
      uint32_t free = 0;
      for (int k = 0; k < DrumaticPerfRows; ++k) if ((playing >> k & 1) && (sources & ~(1u << k)) && !(barStart && (rows.kicks >> k & 1))) free |= 1u << k;
      if (free) { const int k = nth(free, r.below(bits(free))); const uint32_t others = sources & ~(1u << k); out.row[size_t(k)].source = nth(others, r.below(bits(others))); }
    }
  }
  // ---- the break: the whole machine, for the piece
  if (r.chance(warpChance)) {
    const float w[4] = {3, steps >= 4 ? 2.f : 0.f, 2, 1.2f};
    switch (1 + r.pick(w, 4)) {
    case DwStutter: out.warp = DwStutter; out.window = r.chance(.5f) ? .5f : 1.f; break;            // a 32nd or 16th, over and over
    case DwRepeat: out.warp = DwRepeat; out.window = float(steps / 2); break;                      // the piece's first half, twice
    case DwHalf: out.warp = DwHalf; break;
    default: out.warp = DwDouble; break;
    }
  }
  // ---- the twists: a row now and then sounds otherwise for the piece
  for (int k = 0; k < DrumaticPerfRows; ++k) {
    if (!(playing >> k & 1) || !r.chance(twistChance)) continue;
    auto &t = out.row[size_t(k)];
    const bool kick = rows.kicks >> k & 1;
    const float w[6] = {2.5f, 2.5f, 2.f, 1.5f, 1.f, barEnd && !kick ? 1.2f : 0.f};
    switch (r.pick(w, 6)) {
    case 0: { static const int jumps[] = {12, -12, 7, -5, 5, -7, 24};const float jw[] = {3, 2, 2.5f, 2, 1, 1, .6f}; t.transpose = jumps[r.pick(jw, 7)]; break; }
    case 1: if (r.chance(.6f)) { t.filter = GfLowPass; t.cutoff = r.between(.22f, .5f); t.resonance = r.between(.3f, .75f); }
            else { t.filter = r.chance(.5f) ? GfHighPass : GfBandPass; t.cutoff = r.between(.5f, .8f); t.resonance = r.between(.2f, .6f); }
            break;
    case 2: for (int i = 0; i < 2; ++i) t.macro[size_t(r.below(DrumaticPerfMacros))] = (r.chance(.5f) ? 1 : -1) * r.between(.4f, .85f); break;
    case 3: if (r.chance(.6f)) t.delay = r.between(.45f, .8f); else t.reverb = r.between(.45f, .8f); break;   // a throw
    case 4: t.level = 1.35f; break;   // an accent
    default: t.level = 0; break;      // a gap at the end of the bar
    }
  }
}

void drumaticDrawGate(uint32_t seed, uint32_t playing, uint32_t kicks, DrumaticGate &out) {
  out = DrumaticGate{};
  Rng r(seed ^ 0x6a7e5eedu);
  playing &= 0xffu;
  const float fw[3] = {3, 3, 2};
  out.feel = r.pick(fw, 3);
  out.density = r.between(.4f, .65f);
  // each beat cut into slices of 1, 2 or 4 sixteenths
  static const int cuts[6][4] = {{1, 1, 1, 1}, {2, 1, 1, 0}, {1, 2, 1, 0}, {1, 1, 2, 0}, {2, 2, 0, 0}, {4, 0, 0, 0}};
  static const float byFeel[3][6] = {{1, 0, 0, 0, 0, 0}, {2, 2, 1.2f, 2, 2.5f, 0}, {1, 1.5f, 1, 1.5f, 2, 2}};
  int at = 0, slices = 0;
  for (int beat = 0; beat < 4; ++beat) {
    const int *c = cuts[r.pick(byFeel[out.feel], 6)];
    for (int i = 0; i < 4 && c[i]; ++i) {
      uint32_t open = 0;
      for (int k = 0; k < DrumaticPerfRows; ++k) if ((playing >> k & 1) && r.chance(out.density)) open |= 1u << k;
      if (slices == 0) open |= kicks & playing;              // the bar starts on the kick
      const int n = bits(playing);
      if (n >= 1 && (n >= 2 || slices == 0) && !(open & playing)) open |= 1u << nth(playing, r.below(n));   // one row open (a row alone: chopped)
      if (n >= 2 && (open & playing) == playing) {                                 // one row muted (not the bar's kick)
        uint32_t may = playing & ~(slices == 0 ? kicks : 0u);
        if (!may) may = playing;   // (every row a kick: one is muted all the same)
        open &= ~(1u << nth(may, r.below(bits(may))));
      }
      open |= ~playing & 0xffu;
      for (int s = 0; s < c[i]; ++s, ++at) { out.slice[size_t(at)] = uint8_t(slices); out.open[size_t(at)] = uint8_t(open); }
      ++slices;
    }
  }
}

int drumaticFreezeSteps(uint32_t seed) {
  Rng r(seed ^ 0xf4ee2e5u);
  const float w[3] = {3, 3, 2};
  static const int steps[3] = {4, 2, 1};
  return steps[r.pick(w, 3)];
}

void drumaticDrawWobble(uint32_t seed, uint32_t playing, DrumaticWobble &out) {
  out = DrumaticWobble{};
  Rng r(seed ^ 0x3c6ef372u);
  playing &= 0xffu;
  // the rows: three to eight, the playing ones first (in a random order), then the rest
  int order[DrumaticPerfRows], n = 0;
  int mine[DrumaticPerfRows], mn = 0, rest[DrumaticPerfRows], rn = 0;
  for (int k = 0; k < DrumaticPerfRows; ++k) (playing >> k & 1 ? mine[mn++] : rest[rn++]) = k;
  for (int i = mn - 1; i > 0; --i) std::swap(mine[i], mine[r.below(i + 1)]);
  for (int i = rn - 1; i > 0; --i) std::swap(rest[i], rest[r.below(i + 1)]);
  for (int i = 0; i < mn; ++i) order[n++] = mine[i];
  for (int i = 0; i < rn; ++i) order[n++] = rest[i];
  const int count = std::max(std::min(3 + r.below(6), DrumaticPerfRows), std::min(mn, 3));
  static const float slow[] = {2, 1, .5f, 1.f / 3, .25f, 1.f / 6}, fast[] = {1, .5f, .25f, 1.f / 6, .125f, 1.f / 3}, vib[] = {.25f, .125f, 1.f / 6, .5f, 1, 2};
  for (int i = 0; i < count && out.count < DrumaticWobbleMax; ++i) {
    const int row = order[i];
    out.rows |= 1u << row;
    const int lfos = 1 + r.below(3);
    uint32_t used = 0;
    for (int l = 0; l < lfos && out.count < DrumaticWobbleMax; ++l) {
      float w[DrumaticWobbleDests] = {3, 1, 3, 1, 2, 2, 1, 1};
      for (int m = 0; m < DrumaticPerfMacros; ++m) w[WdMacro + m] = 4.f / DrumaticPerfMacros;
      for (int d = 0; d < DrumaticWobbleDests; ++d) if (used >> d & 1) w[d] = 0;
      const int dest = r.pick(w, DrumaticWobbleDests);
      used |= 1u << dest;
      auto &x = out.lfo[size_t(out.count++)];
      x.row = int8_t(row); x.dest = int8_t(dest);
      x.shape = int8_t(r.below(DrumaticWobbleShapes));
      if (dest == WdLevel && r.chance(.5f)) x.shape = WsSquare;   // a chop, often
      const float *table = dest == WdPan || dest == WdLevel ? fast : dest == WdTune ? vib : slow;
      x.beats = table[r.below(6)];
      switch (dest) {
      case WdPan: x.depth = r.between(.6f, 1.f); break;
      case WdWidth: x.depth = r.between(.5f, 1.f); break;
      case WdCutoff: x.depth = r.between(.25f, .5f); break;
      case WdResonance: x.depth = r.between(.2f, .5f); break;
      case WdTune: { static const float semis[] = {1, 2, 5, 7, 12};const float sw[] = {1, 1.5f, 1, 1.5f, 2}; x.depth = semis[r.pick(sw, 5)]; break; }
      case WdLevel: x.depth = r.between(.4f, .95f); break;
      case WdDelay: case WdReverb: x.depth = r.between(.3f, .7f); break;
      default: x.depth = r.between(.45f, 1.f); break;
      }
      x.phase = std::round(r.uni() * 8) / 8;
      x.salt = r.next() | 1;
    }
  }
}

float drumaticWobbleValue(const DrumaticWobbleLfo &l, double beats) {
  const double pos = beats / std::max(.01f, l.beats) + l.phase;
  const double cyc = std::floor(pos);
  const float p = float(pos - cyc);
  auto noise = [&](double c) { return float(mix32(l.salt ^ uint32_t(int64_t(c)) * 0x27d4eb2fu) >> 8) * (2.f / 16777216.f) - 1.f; };
  switch (l.shape) {
  case WsSine: return std::sin(p * 6.2831853f);
  case WsTriangle: return p < .5f ? p * 4 - 1 : 3 - p * 4;
  case WsSquare: return p < .5f ? 1.f : -1.f;
  case WsRampUp: return p * 2 - 1;
  case WsRampDown: return 1 - p * 2;
  case WsStep: return noise(cyc);
  default: { const float a = noise(cyc), b = noise(cyc + 1), s = p * p * (3 - 2 * p); return a + (b - a) * s; }
  }
}
} // namespace amalthea
