// SPDX-License-Identifier: GPL-3.0-only
// GRANOLA's SYNTH line: VASCULAR's melody controller (vascular-ios, Melody/MelodyController.swift), ported.
// A line is built in two halves that know nothing of each other until the end: a rhythm engine lays onsets
// across a bar, a pitch engine walks scale degrees, a phrase plan decides which bars restate the first, which
// answer it and which leave it, and the whole is voiced -- durations, dynamics, a cadence -- last.
// Everything is drawn from the seed, so a line comes back identical from a session.
#include "granola.hpp"
#include "granola_synth.h"
#include <algorithm>
#include <cmath>
#include <functional>
#include <map>
#include <set>
namespace amalthea {
namespace {
struct Rng {
  uint64_t s;
  explicit Rng(uint32_t seed) : s(uint64_t(seed) * 0x9e3779b97f4a7c15ull + 0x632be59bd9b4e019ull) { next(); next(); }
  uint64_t next() { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return s * 0x2545f4914f6cdd1dull; }
  double unit() { return double(next() >> 11) * (1.0 / 9007199254740992.0); }
  double in(double lo, double hi) { return lo + (hi - lo) * unit(); }
  int below(int n) { return n <= 1 ? 0 : std::min(n - 1, int(unit() * n)); }
  int weighted(const std::vector<std::pair<int, double>> &c) {
    double t = 0;
    for (auto &p : c) t += std::max(0.0, p.second);
    double x = unit() * t;
    for (auto &p : c) { if (x < std::max(0.0, p.second)) return p.first; x -= std::max(0.0, p.second); }
    return c.empty() ? 0 : c.back().first;
  }
};

// The scale degrees a line may use: every degree of the mode from the root up across the range.
struct Pool {
  std::vector<int> list;
  int perOctave = 7;
  Pool(uint16_t mask, float range) {
    std::vector<int> degrees;
    for (int d = 0; d < 12; ++d) if (mask & (1 << d)) degrees.push_back(d);
    if (degrees.empty()) degrees = {0, 2, 4, 5, 7, 9, 11};
    perOctave = int(degrees.size());
    const int octaves = 1 + int(std::lround(range * 2));
    for (int o = 0; o < octaves; ++o) for (int d : degrees) list.push_back(o * 12 + d);
    list.push_back(octaves * 12);
  }
  int count() const { return int(list.size()); }
  int centre() const { return count() / 2; }
  int clamp(int i) const { return std::clamp(i, 0, count() - 1); }
  int semitones(int i) const { return list[size_t(clamp(i))]; }
  int index(int semis) const {
    int best = 0;
    for (int i = 0; i < count(); ++i) if (std::abs(list[size_t(i)] - semis) < std::abs(list[size_t(best)] - semis)) best = i;
    return best;
  }
  bool tonic(int i) const { return semitones(i) % 12 == 0; }
  int nearestTonic(int i) const {
    int best = 0;
    for (int c = 0; c < count(); ++c) if (tonic(c) && std::abs(c - i) < std::abs(best - i)) best = c;
    return best;
  }
};

struct Design {
  int pitch, rhythm;
  double density, complexity, range, leap, form, swing, accent, legato;
};

// Walks one pitch engine across the whole line, bar after bar, so its memory carries.
struct PitchWalker {
  const Design &d;
  const Pool &pool;
  Rng &r;
  std::vector<int> history;
  int produced = 0, cursor = 0, turtlePosition = 0, recamanValue = 0, expected = 16;
  std::vector<std::vector<double>> markov;
  std::string lsystem;
  std::set<int> recamanSeen{0};
  int fib0 = 0, fib1 = 1;
  double lx = .1, ly = 0, lz = 0;
  std::vector<bool> cells;
  uint8_t rule = 30;
  int contour = 0;
  PitchWalker(const Design &design, const Pool &p, Rng &rng) : d(design), pool(p), r(rng) {
    contour = r.below(5);
    switch (d.pitch) {
    case GlMarkov:
      for (int from = 0; from < pool.count(); ++from) {
        std::vector<double> row;
        for (int to = 0; to < pool.count(); ++to) {
          const double distance = std::abs(to - from), shape = std::exp(-distance / (.8 + d.leap * 4));
          row.push_back((distance == 0 ? .3 : 1) * shape * r.in(.2, 1.8));
        }
        markov.push_back(row);
      }
      break;
    case GlLsystem: lsystem = grow(); break;
    case GlFibonacci: fib0 = r.below(3); fib1 = 1 + r.below(3); break;
    case GlLorenz: lx = r.in(-5, 5); ly = r.in(-5, 5); lz = r.in(15, 30); break;
    case GlAutomaton: {
      static const uint8_t rules[] = {30, 45, 73, 86, 89, 101, 110, 150};
      rule = rules[r.below(8)];
      for (int i = 0; i < pool.count(); ++i) cells.push_back(r.unit() < .35);
      cells[size_t(pool.centre())] = true;
      break;
    }
    default: break;
    }
    history = {pool.centre()};
  }
  double target(double x) const {
    switch (contour) {
    case 0: return .15 + .8 * std::sin(M_PI * x);
    case 1: return .95 - .8 * std::sin(M_PI * x);
    case 2: return .1 + .85 * x;
    case 3: return .95 - .85 * x;
    default: return .5 + .35 * std::sin(2 * M_PI * x);
    }
  }
  std::vector<int> next(int count) {
    std::vector<int> out;
    for (int k = 0; k < count; ++k) {
      const int i = pool.clamp(step());
      history.push_back(i);
      if (history.size() > 6) history.erase(history.begin());
      ++produced;
      out.push_back(i);
    }
    return out;
  }
  int last() const { return history.empty() ? pool.centre() : history.back(); }
  int step() {
    switch (d.pitch) {
    case GlWeave: return weave();
    case GlMarkov: {
      const auto &row = markov[size_t(pool.clamp(last()))];
      std::vector<std::pair<int, double>> c;
      for (int k = 0; k < int(row.size()); ++k) c.push_back({k, row[size_t(k)]});
      return r.weighted(c);
    }
    case GlLsystem: return turtle();
    case GlWalk: return walk();
    case GlRecaman: {
      const int n = produced + 1, back = recamanValue - n;
      recamanValue = back > 0 && !recamanSeen.count(back) ? back : recamanValue + n;
      recamanSeen.insert(recamanValue);
      return reflect(recamanValue % (pool.count() * 2));
    }
    case GlFibonacci: {
      const int value = fib0;
      const int next = (fib0 + fib1) % (pool.perOctave * 2);
      fib0 = fib1; fib1 = next;
      return pool.centre() - pool.perOctave / 2 + value;
    }
    case GlLorenz: {
      const double dt = .012 + d.leap * .02;
      for (int k = 0; k < 4; ++k) {
        const double x = lx, y = ly, z = lz;
        lx = x + 10 * (y - x) * dt; ly = y + (x * (28 - z) - y) * dt; lz = z + (x * y - 8.0 / 3.0 * z) * dt;
      }
      const double unit = std::clamp((lx + 20) / 40, 0.0, 1.0);
      return int(unit * (pool.count() - 1));
    }
    default: return automaton();
    }
  }
  // Every degree in range scored against what a listener expects next, then one drawn by those scores.
  int weave() {
    const int previous = history.size() >= 2 ? last() - history[history.size() - 2] : 0;
    const double t = target(double(produced % std::max(expected, 1)) / std::max(expected, 1));
    std::vector<std::pair<int, double>> choices;
    for (int c = 0; c < pool.count(); ++c) {
      const int interval = c - last();
      double boost = 0;
      if (std::abs(previous) > 2) { if (interval * previous < 0) boost += .5; if (std::abs(interval) <= 2) boost += .3; }
      else if (previous != 0) { if (interval * previous > 0) boost += .4; if (std::abs(std::abs(interval) - std::abs(previous)) <= 1) boost += .2; }
      if (pool.tonic(c)) boost += .2;
      if (std::abs(interval) >= 1 && std::abs(interval) <= 2) boost += .3 * (1 - d.leap);
      if (std::abs(interval) >= 3 && std::abs(interval) <= 5) boost += .35 * d.leap;
      double score = 1 + boost;
      const double height = double(c) / std::max(pool.count() - 1, 1);
      score *= std::max(std::pow(1 - std::fabs(height - t), 3), .04);
      const double fromCentre = double(c - pool.centre()) / std::max(pool.centre(), 1);
      score *= std::max(1 - .3 * fromCentre * fromCentre, .05);
      score *= std::pow(.45, double(std::count(history.begin(), history.end(), c)));
      if (std::abs(interval) > 4 + int(d.leap * 6)) score *= .05;
      choices.push_back({c, score});
    }
    return r.weighted(choices);
  }
  std::string grow() {
    static const std::map<char, std::vector<std::string>> options[3] = {
        {{'a', {"a+b", "a-b+a"}}, {'b', {"-a", "b+b-"}}},
        {{'a', {"ab+", "a--b"}}, {'b', {"+a-b", "a"}}},
        {{'a', {"a+a-b", "b+"}}, {'b', {"-ab", "b-a"}}}};
    const auto &rules = options[r.below(3)];
    std::string text = "a";
    while (text.size() < 96) {
      std::string next;
      for (char s : text) {
        auto it = rules.find(s);
        if (it != rules.end()) next += it->second[size_t(r.below(int(it->second.size())))];
        else next += s;
      }
      if (next.size() == text.size()) break;
      text = next;
    }
    return text;
  }
  int turtle() {
    if (turtlePosition == 0) turtlePosition = pool.centre();
    const int span = 1 + (r.unit() < d.leap ? 1 : 0);
    for (size_t k = 0; k < lsystem.size() * 2; ++k) {
      const char s = lsystem[size_t(cursor) % lsystem.size()];
      ++cursor;
      if (s == '+') turtlePosition += span;
      else if (s == '-') turtlePosition -= span;
      else { turtlePosition = reflect(turtlePosition); return turtlePosition; }
    }
    return turtlePosition;
  }
  int walk() {
    const size_t keep = size_t(std::max(2, std::min(pool.count() / 2, 4)));
    std::set<int> recent(history.end() - long(std::min(keep, history.size())), history.end());
    const bool far = r.unit() < d.leap * .6;
    std::vector<int> options;
    for (int s : {-1, 1}) { const int o = last() + s * (far ? 2 : 1); if (o >= 0 && o < pool.count()) options.push_back(o); }
    std::vector<int> fresh;
    for (int o : options) if (!recent.count(o)) fresh.push_back(o);
    if (!fresh.empty()) options = fresh;
    return options.empty() ? pool.centre() : options[size_t(r.below(int(options.size())))];
  }
  int automaton() {
    const int width = int(cells.size());
    std::vector<bool> next(cells.size());
    for (int i = 0; i < width; ++i) {
      const int l = cells[size_t((i - 1 + width) % width)] ? 4 : 0, m = cells[size_t(i)] ? 2 : 0, rr = cells[size_t((i + 1) % width)] ? 1 : 0;
      next[size_t(i)] = (rule >> (l + m + rr)) & 1;
    }
    if (std::find(next.begin(), next.end(), true) == next.end()) next[size_t(r.below(width))] = true;
    cells = next;
    int best = last(), bestDistance = 1 << 30;
    for (int i = 0; i < width; ++i) if (cells[size_t(i)] && std::abs(i - last()) < bestDistance) { best = i; bestDistance = std::abs(i - last()); }
    return best;
  }
  int reflect(int index) const {
    const int span = std::max(pool.count() - 1, 1);
    int v = index % (span * 2);
    if (v < 0) v += span * 2;
    return v > span ? span * 2 - v : v;
  }
};

std::vector<int> vary(const std::vector<int> &degrees, const Pool &pool, double amount, Rng &r) {
  const double mode = r.unit();
  std::vector<int> out = degrees;
  if (mode < .15 && degrees.size() > 1) { const int shift = r.unit() < .5 ? -1 : 1; for (auto &d : out) d = pool.clamp(d + shift); return out; }
  if (mode < .25 && degrees.size() > 1) { const int axis = degrees[0]; for (auto &d : out) d = pool.clamp(axis - (d - axis)); return out; }
  for (size_t i = 1; i < out.size(); ++i) if (r.unit() < amount) out[i] = pool.clamp(out[i] + (r.unit() < .5 ? -1 : 1));
  return out;
}

struct Onset { int tick, ratchet; };
struct Cycle { int beats = 0; std::vector<int> steps; };

std::vector<bool> euclid(int pulses, int steps) {
  std::vector<bool> out(size_t(std::max(steps, 0)));
  pulses = std::clamp(pulses, 0, steps);
  for (int i = 0; i < steps; ++i) out[size_t(i)] = (i * pulses) % steps < pulses;
  return out;
}

bool rhythmCycle(const Design &d, Rng &r, Cycle &cycle) {
  if (!(d.complexity > .55) || !(r.unit() < d.complexity)) return false;
  cycle.beats = r.unit() < .5 ? 3 : 5;
  const int slots = cycle.beats * 4, pulses = std::max(2, int(slots * (.2 + d.density * .5)));
  const auto pattern = euclid(pulses, slots);
  const int rotation = r.below(slots);
  for (int s = 0; s < slots; ++s) if (pattern[size_t((s + rotation) % slots)]) cycle.steps.push_back(s);
  return true;
}

std::vector<int> rhythmSteps(int engine, int steps, double density, int bar, Rng &r) {
  const int pulses = std::max(1, int(std::lround(steps * (.12 + density * .55))));
  std::vector<int> hits;
  switch (engine) {
  case GrEuclid: {
    const auto pattern = euclid(pulses, steps);
    const int rotation = r.below(steps);
    for (int i = 0; i < steps; ++i) if (pattern[size_t((i + rotation) % steps)]) hits.push_back(i);
    break;
  }
  case GrStream: {
    const int every = steps >= 16 ? (density > .6 ? 1 : 2) : 1;
    for (int i = 0; i < steps; i += every) if (r.unit() < .45 + density * .5) hits.push_back(i);
    break;
  }
  case GrClave: {
    int at = 0;
    while (at < steps) { hits.push_back(at); const int group = r.unit() < .5 ? 2 : 3; at += group * std::max(1, steps / 16) * (density > .5 ? 1 : 2); }
    break;
  }
  case GrAutomaton: {
    static const uint8_t rules[] = {30, 90, 110, 150, 105};
    const uint8_t rule = rules[r.below(5)];
    std::vector<bool> row(static_cast<size_t>(steps));
    for (int i = 0; i < steps; ++i) row[size_t(i)] = r.unit() < density * .6;
    for (int g = 0; g < bar + 3; ++g) {
      std::vector<bool> next(static_cast<size_t>(steps));
      for (int i = 0; i < steps; ++i) {
        const int l = row[size_t((i - 1 + steps) % steps)] ? 4 : 0, m = row[size_t(i)] ? 2 : 0, rr = row[size_t((i + 1) % steps)] ? 1 : 0;
        next[size_t(i)] = (rule >> (l + m + rr)) & 1;
      }
      row = next;
    }
    for (int i = 0; i < steps; ++i) if (row[size_t(i)]) hits.push_back(i);
    if (int(hits.size()) > pulses + 2) hits.resize(size_t(pulses + 2));
    break;
  }
  case GrThueMorse: {
    const int offset = r.below(64) + bar * steps;
    for (int i = 0; i < steps; ++i) {
      int bits = 0;
      for (unsigned v = unsigned(offset + i); v; v &= v - 1) ++bits;
      if (bits % 2 == 1 && r.unit() < .35 + density * .65) hits.push_back(i);
    }
    break;
  }
  case GrGolden: {
    const double phi = .61803398875, start = r.unit();
    std::set<int> s;
    for (int i = 0; i < pulses; ++i) { double x = start + i * phi; x -= std::floor(x); s.insert(int(x * steps)); }
    hits.assign(s.begin(), s.end());
    break;
  }
  default: {   // broken: anticipations and offbeats, the beat implied and rarely struck
    const int beat = std::max(1, steps / 4);
    for (int i = 0; i < steps; ++i) {
      const bool onBeat = i % beat == 0, anticipation = (i + 1) % beat == 0;
      const double w = onBeat ? .18 : anticipation ? .8 : .45;
      if (r.unit() < w * (.4 + density)) hits.push_back(i);
    }
    break;
  }
  }
  return hits;
}

std::vector<Onset> rhythmBar(const Design &d, int bar, const Cycle *cycle, Rng &r) {
  std::vector<int> ticks;
  if (cycle) {
    const int sixteenth = GranolaTicksPerBeat / 4, cycleTicks = cycle->beats * GranolaTicksPerBeat, barStart = bar * GranolaTicksPerBar;
    for (int s = 0; s < 16; ++s) {
      const int inCycle = ((barStart + s * sixteenth) % cycleTicks) / sixteenth;
      if (std::find(cycle->steps.begin(), cycle->steps.end(), inCycle) != cycle->steps.end()) ticks.push_back(s * sixteenth);
    }
  } else {
    const bool triplets = r.unit() < d.complexity * .5;
    const int steps = triplets ? (r.unit() < .5 ? 12 : 24) : 16, size = GranolaTicksPerBar / steps;
    for (int h : rhythmSteps(d.rhythm, steps, d.density, bar, r)) ticks.push_back(h * size);
  }
  if (ticks.empty()) ticks = {0};
  std::vector<Onset> out;
  for (int t : ticks) out.push_back({t, r.unit() < d.complexity * .18 ? (r.unit() < .6 ? 2 : 3) : 1});
  return out;
}

std::vector<char> phrasePlan(int bars, double form, Rng &r) {
  if (bars == 1) return {'A'};
  if (bars == 2) return r.unit() < form ? std::vector<char>{'A', 'B'} : std::vector<char>{'A', 'A'};
  std::vector<std::vector<char>> plans;
  if (form < .33) plans = {{'A', 'A', 'A', 'B'}, {'A', 'A', 'B', 'A'}};
  else if (form < .66) plans = {{'A', 'B', 'A', 'C'}, {'A', 'A', 'B', 'C'}, {'A', 'B', 'A', 'B'}};
  else plans = {{'A', 'B', 'C', 'D'}, {'A', 'B', 'C', 'A'}};
  auto plan = plans[size_t(r.below(int(plans.size())))];
  plan.resize(size_t(bars), 'A');
  return plan;
}
} // namespace

const char *granolaPitchEngineName(int k) {
  static const char *n[] = {"WEAVE", "MARKOV", "L-SYSTEM", "WALK", "RECAMAN", "FIBONACCI", "LORENZ", "AUTOMATON"};
  return n[std::clamp(k, 0, GranolaPitchEngines - 1)];
}
const char *granolaRhythmEngineName(int k) {
  static const char *n[] = {"EUCLID", "STREAM", "CLAVE", "AUTOMATON", "THUE-MORSE", "GOLDEN", "BROKEN"};
  return n[std::clamp(k, 0, GranolaRhythmEngines - 1)];
}

// ---- the melodic recipes: one for each kind of sound, so a drone drifts, a pad breathes, a pluck runs
// and a metal clatters. Each sets the tempo range the line is drawn at (the grains travel through it at
// their own pace; the tempo is where the notes fall in the buffer), the engines it may use, and the
// ranges of the controls.
namespace {
constexpr uint8_t P(int e) { return uint8_t(1u << e); }
struct Range { double lo, hi; };
struct Style {
  const char *name;
  int tempoLo, tempoHi;
  Range density, complexity, range, leap, form, accent, legato;
  int swingChance;     // % of lines that swing
  int barsLo, barsHi;
  uint8_t pitch, rhythm;   // the engines it may draw (bits)
  int perBar;          // at most this many notes a bar (0: as drawn)
};
const Style Styles[GranolaSynthStyles] = {
  // DRONE: a note or so a bar, held into the next, near the centre, slow
  {"DRONE", 40, 66, {0, .2}, {0, .12}, {.1, .35}, {.05, .3}, {.1, .4}, {.1, .3}, {.92, 1}, 0, 2, 4,
   P(GlWeave) | P(GlWalk) | P(GlLorenz), P(GrEuclid) | P(GrGolden), 1},
  // PAD: two or three long notes a bar, gently moving
  {"PAD", 50, 80, {.1, .3}, {.05, .25}, {.15, .45}, {.1, .4}, {.2, .5}, {.2, .4}, {.85, 1}, 0, 2, 4,
   P(GlWeave) | P(GlMarkov) | P(GlWalk) | P(GlLorenz), P(GrEuclid) | P(GrGolden) | P(GrClave), 3},
  // TEXTURE: irregular, never quite periodic, wide
  {"TEXTURE", 60, 110, {.2, .55}, {.3, .75}, {.3, .7}, {.3, .8}, {.4, .9}, {.3, .7}, {.4, .9}, 0, 2, 4,
   P(GlLorenz) | P(GlAutomaton) | P(GlRecaman) | P(GlLsystem), P(GrGolden) | P(GrThueMorse) | P(GrAutomaton) | P(GrBroken), 0},
  // KEYS: phrases, a little swing now and then
  {"KEYS", 80, 124, {.35, .7}, {.15, .5}, {.25, .6}, {.2, .5}, {.2, .6}, {.4, .7}, {.45, .85}, 35, 1, 4,
   P(GlWeave) | P(GlMarkov) | P(GlFibonacci) | P(GlLsystem), P(GrEuclid) | P(GrClave) | P(GrBroken) | P(GrStream), 0},
  // PLUCK: running figures, short notes
  {"PLUCK", 96, 150, {.5, .85}, {.2, .6}, {.3, .7}, {.25, .6}, {.2, .6}, {.5, .85}, {.15, .45}, 30, 1, 4,
   P(GlFibonacci) | P(GlLsystem) | P(GlWeave) | P(GlWalk) | P(GlRecaman), P(GrStream) | P(GrEuclid) | P(GrClave), 0},
  // BELL: spaced strikes that ring, wide leaps
  {"BELL", 64, 110, {.2, .5}, {.1, .45}, {.3, .7}, {.3, .7}, {.2, .6}, {.4, .8}, {.2, .6}, 0, 1, 4,
   P(GlWeave) | P(GlRecaman) | P(GlFibonacci) | P(GlMarkov), P(GrGolden) | P(GrEuclid) | P(GrClave), 0},
  // BASS: a riff low down, an octave or so, syncopated
  {"BASS", 96, 136, {.4, .75}, {.15, .5}, {.05, .3}, {.2, .6}, {.1, .5}, {.5, .9}, {.3, .7}, 35, 1, 2,
   P(GlMarkov) | P(GlWalk) | P(GlWeave), P(GrEuclid) | P(GrBroken) | P(GrClave) | P(GrStream), 0},
  // LEAD: a singing line, held, with leaps answered
  {"LEAD", 84, 128, {.35, .65}, {.2, .55}, {.3, .65}, {.25, .6}, {.3, .7}, {.4, .75}, {.55, .95}, 25, 2, 4,
   P(GlWeave) | P(GlMarkov) | P(GlLsystem), P(GrEuclid) | P(GrBroken) | P(GrClave), 0},
  // METAL: fast, dense, ratcheting, clipped
  {"METAL", 110, 170, {.45, .85}, {.5, .9}, {.3, .8}, {.4, .9}, {.3, .8}, {.5, .95}, {.05, .3}, 0, 1, 4,
   P(GlAutomaton) | P(GlRecaman) | P(GlLorenz) | P(GlFibonacci), P(GrThueMorse) | P(GrAutomaton) | P(GrBroken) | P(GrEuclid), 0},
};
const Style &style(int k) { return Styles[std::clamp(k, 0, GranolaSynthStyles - 1)]; }
int pickBit(uint8_t mask, int n, Rng &r) {
  std::vector<int> c;
  for (int k = 0; k < n; ++k) if (mask & (1u << k)) c.push_back(k);
  return c.empty() ? 0 : c[size_t(r.below(int(c.size())))];
}
} // namespace

const char *granolaStyleName(int k) { return style(k).name; }
int granolaStyleTempo(int k, uint32_t lineSeed) {
  const auto &st = style(k);
  uint32_t h = lineSeed * 0x9e3779b1u; h ^= h >> 15; h *= 0x85ebca77u; h ^= h >> 13;
  return st.tempoLo + int(h % uint32_t(st.tempoHi - st.tempoLo + 1));
}
GranolaLineDesign granolaDrawLine(uint32_t seed, int kind) {
  const auto &st = style(kind);
  Rng r(seed ^ 0x51ed2701u);
  auto pct = [&](Range x) { return uint8_t(std::lround(r.in(x.lo, x.hi) * 100)); };
  GranolaLineDesign d;
  d.pitch = uint8_t(pickBit(st.pitch, GranolaPitchEngines, r));
  d.rhythm = uint8_t(pickBit(st.rhythm, GranolaRhythmEngines, r));
  d.density = pct(st.density); d.complexity = pct(st.complexity); d.range = pct(st.range); d.leap = pct(st.leap);
  d.form = pct(st.form);
  d.swing = r.below(100) < st.swingChance ? pct({.2, .6}) : 0;
  d.accent = pct(st.accent); d.legato = pct(st.legato);
  d.bars = uint8_t(st.barsLo + r.below(st.barsHi - st.barsLo + 1));
  d.octave = 0;
  return d;
}

std::vector<GranolaNote> granolaLine(const GranolaLineDesign &ld, uint32_t seed, uint16_t mask, int &ticksOut, int kind) {
  const int perBar = kind >= 0 ? style(kind).perBar : 0;
  const int bars = std::clamp(int(ld.bars), 1, 4);
  Design d{std::clamp(int(ld.pitch), 0, GranolaPitchEngines - 1), std::clamp(int(ld.rhythm), 0, GranolaRhythmEngines - 1),
           ld.density / 100.0, ld.complexity / 100.0, ld.range / 100.0, ld.leap / 100.0, ld.form / 100.0, ld.swing / 100.0, ld.accent / 100.0, ld.legato / 100.0};
  Rng r(seed ? seed : 1);
  const Pool pool(mask, float(d.range));
  Cycle cycle;
  const bool cycled = rhythmCycle(d, r, cycle);
  const auto plan = phrasePlan(bars, d.form, r);
  std::map<char, std::vector<Onset>> byLetter;
  std::map<char, std::vector<int>> pitchesByLetter;
  struct Raw { int tick, semis, velocity, duration; };
  std::vector<Raw> notes;
  PitchWalker walker(d, pool, r);
  for (int bar = 0; bar < bars; ++bar) {
    const char letter = plan[size_t(bar)];
    const int start = bar * GranolaTicksPerBar;
    std::vector<Onset> onsets;
    std::vector<int> degrees;
    if (byLetter.count(letter) && pitchesByLetter.count(letter)) {
      onsets = byLetter[letter];
      degrees = vary(pitchesByLetter[letter], pool, .15 + d.form * .3, r);
    } else if (letter != plan[0] && byLetter.count(plan[0]) && r.unit() < .5) {
      // A new letter that keeps the first bar's rhythm and answers it with new pitches.
      onsets = byLetter[plan[0]];
      degrees = walker.next(int(onsets.size()));
    } else {
      onsets = rhythmBar(d, bar, cycled ? &cycle : nullptr, r);
      degrees = walker.next(int(onsets.size()));
    }
    if (!byLetter.count(letter)) byLetter[letter] = onsets;
    if (!pitchesByLetter.count(letter)) pitchesByLetter[letter] = degrees;
    for (size_t i = 0; i < onsets.size() && i < degrees.size(); ++i)
      notes.push_back({start + onsets[i].tick, pool.semitones(degrees[i]), 0, onsets[i].ratchet});
  }
  // The style's ceiling: a drone's note or so a bar, a pad's few (the first of each bar kept, then evenly).
  if (perBar > 0) {
    std::vector<Raw> kept;
    for (int bar = 0; bar < bars; ++bar) {
      std::vector<Raw> in;
      for (auto &n : notes) if (n.tick / GranolaTicksPerBar == bar) in.push_back(n);
      for (int k = 0; k < std::min(perBar, int(in.size())); ++k) { auto n = in[size_t(k * int(in.size()) / perBar)]; n.duration = 1; kept.push_back(n); }
    }
    notes = kept;
  }
  // A cadence: the phrase comes home on its last note.
  if (!notes.empty() && r.unit() < .75) notes.back().semis = pool.semitones(pool.nearestTonic(pool.index(notes.back().semis)));
  const int ticks = bars * GranolaTicksPerBar;
  // Ratchets: a note repeated inside its own span, each repeat quieter.
  std::sort(notes.begin(), notes.end(), [](const Raw &a, const Raw &b) { return a.tick < b.tick; });
  std::vector<Raw> expanded;
  for (size_t i = 0; i < notes.size(); ++i) {
    const auto &n = notes[i];
    const int repeats = std::max(n.duration, 1);
    if (repeats <= 1) { expanded.push_back({n.tick, n.semis, 0, 0}); continue; }
    const int next = i + 1 < notes.size() ? notes[i + 1].tick : n.tick + GranolaTicksPerBeat / 2;
    const int span = std::max(next - n.tick, repeats);
    for (int k = 0; k < repeats; ++k) expanded.push_back({n.tick + k * span / repeats, n.semis, -1 - k, 0});
  }
  // Swing: every second sixteenth late, by up to a third of one.
  if (d.swing > .01) {
    const int sixteenth = GranolaTicksPerBeat / 4, delay = int(std::lround(d.swing * sixteenth * .66));
    for (auto &n : expanded) if (n.tick % sixteenth == 0 && (n.tick / sixteenth) % 2 == 1) n.tick += delay;
  }
  // Voicing: lengths from the gaps and the legato, velocities from the metre and the accent.
  std::sort(expanded.begin(), expanded.end(), [](const Raw &a, const Raw &b) { return a.tick < b.tick; });
  std::vector<GranolaNote> out;
  std::set<int> seen;
  for (size_t i = 0; i < expanded.size(); ++i) {
    auto n = expanded[i];
    if (n.tick < 0 || n.tick >= ticks || !seen.insert(n.tick).second) continue;
    const int next = i + 1 < expanded.size() ? expanded[i + 1].tick : ticks + (expanded.empty() ? 0 : expanded[0].tick);
    const int gap = std::max(next - n.tick, 2);
    const int duration = std::max(2, int(gap * (.3 + d.legato * .68)));
    const int beat = GranolaTicksPerBeat;
    const double strength = n.tick % GranolaTicksPerBar == 0 ? 1 : n.tick % (beat * 2) == 0 ? .75 : n.tick % beat == 0 ? .6 : n.tick % (beat / 2) == 0 ? .45 : .3;
    double velocity = 70 + (strength - .5) * 90 * d.accent + r.in(-6, 6);
    if (n.velocity < -1) velocity *= std::pow(.78, double(-n.velocity - 1));
    out.push_back({n.tick, n.semis, int(std::clamp(velocity, 20.0, 127.0)), duration});
  }
  ticksOut = ticks;
  return out;
}
} // namespace amalthea
