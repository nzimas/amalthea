// CHOWN (chown.hpp, docs/CHOWN.md): the patch, its values as Stria shows them, the pitch grids, the recipes.
// The sound is in chown_dsp.cpp.
#include "chown.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <vector>
namespace amalthea {
namespace {
#include "chown_presets.inc"
#include "chown_recipes.inc"
#include "chown_levels.inc"
constexpr int FactoryCount = int(sizeof ChownFactoryPresets / sizeof ChownFactoryPresets[0]);
constexpr int RecipeCount = int(sizeof ChownRecipeDefs / sizeof ChownRecipeDefs[0]);
constexpr int RecipeFamilyCount = int(sizeof ChownRecipeFamilyNames / sizeof ChownRecipeFamilyNames[0]);
static_assert(sizeof ChownFactoryPresets[0].v / sizeof(float) == ChownValues, "chown_presets.inc follows ChownValue");
static_assert(sizeof ChownRecipeDefs[0].v / sizeof(float) == ChownValues, "chown_recipes.inc follows ChownValue");
static_assert(sizeof ChownRecipeLevels / sizeof ChownRecipeLevels[0] == RecipeCount, "chown_levels.inc: a line for every recipe");

struct Rng {
  uint32_t s;
  explicit Rng(uint32_t seed) : s(seed ? seed : 0x9e3779b9u) {}
  uint32_t next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
  float r() { return float(next() >> 8) / 16777216.f; }
};

// Stria's ranges and defaults (its interface files), widened where a factory preset goes beyond them.
const ChownRange Ranges[ChownValues] = {
  {0, 1, 0, 0}, {0, 1, .5f, 0}, {0, 1, .5f, 0}, {.25f, 10, 4, 0}, {.1f, 4, 1, 0}, {.001f, 100, 10, 0}, {0, 4, 0, 0},
  {1, 8, 1, 0}, {.05f, .5f, .25f, 0}, {.05f, .5f, .25f, 0}, {0, 1, 0, 2}, {.01f, 12, 1, 0}, {.001f, 5, .05f, 0},
  {1, 8.99f, 4, 0}, {1, 9.99f, 1, 0}, {0, 8, 0, ChownShapes}, {0, 1, 0, 2},
  {0, 1, .5f, 0}, {0, 1, .5f, 0}, {0, 1, .5f, 0}, {.25f, 10, 4, 0}, {.1f, 4, 1, 0}, {.001f, 100, 10, 0}, {0, 4, 0, 0},
  {1, 8, 1, 0}, {.05f, .5f, .25f, 0}, {.05f, .5f, .25f, 0}, {0, 1, 0, 2}, {.01f, 12, 1, 0}, {.001f, 5, .05f, 0},
  {1, 8, 3, 8}, {12, 84, 48, 7}, {0, 1, 0, 2}, {0, 1, .5f, 0}, {0, 1, 0, 0},
  {1, 14, 1, 0}, {1, 14, 1, 0}, {.5f, 13, 1, 0}, {.5f, 13, 1, 0}, {0, 1, 0, 2},
  {0, 4, 0, ChownGrids}, {50, 400, 100, 0}, {1.01f, 2, 1.5f, 0}, {1, 400, 100, 0}, {-.02f, .02f, 0, 0}, {1, 40, 10, 0},
  {.001f, 100, 10, 0}, {0, 10, 1, 11}, {20, 20000, 100, 0}, {20, 20000, 1000, 0}, {2, 100, 10, 0}, {0, 127, 60, 0},
  {0, 1, .5f, 0}, {0, 1, 1, 2}, {0, 1, 1, 2}, {4, 40, 15, 37}, {0, 8, 1, 9},
  {0, 1, 0, 2}, {.05f, 1.5f, .7f, 0},
  {0, 1, 0, 2}, {0, 6.6f, 1.7f, 0}, {0, 6.6f, 2.2f, 0}, {0, 20, 3, 0}, {0, 20, 2, 0},
  {0, 1, 0, 2}, {0, 1.5f, .77f, 0}, {0, 30, 3, 0}, {0, 1, .5f, 0},
  {0, 1, 0, 2}, {.005f, .1f, .02f, 0}, {1, 10, 2, 0}, {0, 1, .2f, 0},
  {0, 1, 0, 2}, {.125f, 10, 2, 0}, {.001f, .999f, .2f, 0}, {.7f, 1, .9f, 0},
  {0, 1, 0, 2}, {0, .998f, .6f, 0}, {0, 1, 1, 0}, {0, 1, .5f, 0},
  {0, 1, 1, 2}, {-100, 20, 0, 0}, {0, 120, 48, 0}, {0, 120, 60, 0}, {.25f, 8, 1, 0}, {0, 1, .1f, 0}, {0, 1, .5f, 0},
};
const char *const Names[ChownValues] = {
  "X", "Y", "VOLUME", "RATE", "LENGTH", "SPREAD", "FM INDEX", "MORPH", "ATTACK", "RELEASE",
  "JITTER", "DELTA", "JITTER HZ", "VOICES", "STEP", "SHAPE", "FM / WS",
  "X", "Y", "VOLUME", "RATE", "LENGTH", "SPREAD", "FM INDEX", "MORPH", "ATTACK", "RELEASE",
  "JITTER", "DELTA", "JITTER HZ", "OCTAVES", "BASE", "AUTO", "AUTO X", "AUTO Y",
  "CARRIER MIN", "CARRIER MAX", "MOD MIN", "MOD MAX", "RATIOS",
  "GRID", "FUNDAMENTAL", "RATIO", "FUNDAMENTAL", "INHARMONIC", "HARMONICS", "FUNDAMENTAL", "FIRST", "MINIMUM", "MAXIMUM",
  "PARTIALS", "BASE NOTE",
  "X-FADE", "HOLD", "CH2 HOLD", "POLYPHONY", "Y MOVES",
  "DOPPLER", "SPEED",
  "CHOPPER", "AMOUNT L", "AMOUNT R", "SPEED L", "SPEED R",
  "OUT OF RANGE", "THRESHOLD", "RANDOM", "DRY / WET",
  "SYNC GRAIN", "GRAIN", "OVERLAP", "PITCH DEV",
  "SPECTRAL ARP", "LFO", "RANGE", "DEPTH",
  "REVERB", "FEEDBACK", "CUTOFF", "DRY / WET",
  "DYNAMICS", "THRESHOLD", "LOW KNEE", "HIGH KNEE", "COMP / EXP", "ATTACK", "RELEASE",
};
// Y MOVES: what PAD 1's Y writes as it moves (Stria's Scrub Y; LENGTH at its INIT)
// (Stria's ninth, X-FADE, is RELEASE here: CHOWN plays one channel, so there is no balance to move)
const int YTargets[9] = {-1, CvLength1, CvRate1, CvSpread1, CvIndex1, CvMorph1, CvVoices, CvStep, CvRelease1};
const char *const YTargetNames[9] = {"NOTHING", "LENGTH", "RATE", "SPREAD", "FM INDEX", "MORPH", "VOICES", "STEP", "RELEASE"};
std::string fmt(const char *f, double x) { char b[32]; std::snprintf(b, sizeof b, f, x); return b; }
const char *const NoteNames[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
} // namespace

const ChownRange &chownRange(int value) { return Ranges[std::clamp(value, 0, ChownValues - 1)]; }
const char *chownValueName(int value) { return Names[std::clamp(value, 0, ChownValues - 1)]; }
const char *chownGridName(int grid) {
  static const char *n[ChownGrids] = {"GEOMETRIC", "HARMONIC", "FIBONACCI", "SCALAR", "TEMPERED"};
  return n[std::clamp(grid, 0, ChownGrids - 1)];
}
const char *chownShapeName(int shape) {
  static const char *n[ChownShapes] = {"FLAT", "FALLING", "RISING", "LOG FALL", "LOG RISE", "EXP FALL", "EXP RISE", "VALLEY", "PEAK"};
  return n[std::clamp(shape, 0, ChownShapes - 1)];
}
const char *chownLfoShapeName(int shape) {
  static const char *n[ChownLfoShapes] = {"SINE", "SQUARE", "TRIANGLE", "RAMP UP", "RAMP DOWN", "RANDOM", "SMOOTH RANDOM"};
  return n[std::clamp(shape, 0, ChownLfoShapes - 1)];
}
int chownYTarget(int choice) { return YTargets[std::clamp(choice, 0, 8)]; }
std::string chownValueText(const ChownPatch &p, int k) {
  k = std::clamp(k, 0, ChownValues - 1);
  const float x = p.v[size_t(k)];
  const int i = int(x);
  switch (k) {
  case CvJitter1: case CvJitter2: case CvAutoGen: case CvDoppler: case CvChopper: case CvOor: case CvSync: case CvArp:
  case CvReverb: case CvDyn: case CvHold1: case CvHold2: return i ? "ON" : "OFF";
  case CvFmWs: return i ? "WS" : "FM";
  case CvIntFloat: return i ? "FLOAT" : "WHOLE";
  case CvShape: return chownShapeName(i);
  case CvGrid: return chownGridName(i);
  case CvYTarget: return YTargetNames[std::clamp(i, 0, 8)];
  case CvVoices: case CvStep: case CvOctaves: case CvPolyphony: case CvFibFirst: return std::to_string(i);
  case CvHarmNum: case CvScalNum: return fmt("%.1f", x);
  case CvBase: { const int n = int(std::lround(x)); return std::string(NoteNames[n % 12]) + std::to_string(n / 12 - 1); }
  case CvTempBase: { const int n = int(x); return std::string(NoteNames[n % 12]) + std::to_string(n / 12 - 1) + (x - n > .05f ? fmt(" +%.0f", (x - n) * 100) : ""); }
  case CvRate1: case CvRate2: case CvJitterHz1: case CvJitterHz2: case CvChopSpdL: case CvChopSpdR: case CvOorHz: case CvArpLfo:
    return fmt(x < 1 ? "%.2f HZ" : "%.1f HZ", x);
  case CvLength1: case CvLength2: return fmt("%.2f S", x);
  case CvSpread1: case CvSpread2: return fmt(x < 10 ? "%.2f HZ" : "%.0f HZ", x);
  case CvJitterDelta1: case CvJitterDelta2: return fmt("%.1f ST", x);
  case CvGeoFund: case CvHarmFund: case CvScalMin: case CvScalMax: return fmt(x < 100 ? "%.1f HZ" : "%.0f HZ", x);
  case CvFibFund: return fmt("%.2f HZ", x);
  case CvGeoRatio: return fmt("x%.3f", x);
  case CvHarmInharm: return fmt("%+.4f", x);
  case CvSyncDur: return fmt("%.0f MS", x * 1000);
  case CvChopAmtL: case CvChopAmtR: return fmt("%.1f MS", x);
  case CvDynThresh: case CvDynLow: case CvDynHigh: return fmt("%.0f DB", x);
  case CvDynRatio: return fmt("%.2f", x);
  case CvDynAtt: case CvDynRel: return fmt("%.2f S", x);
  case CvCarMin: case CvCarMax: case CvModMin: case CvModMax: case CvIndex1: case CvIndex2: case CvMorph1: case CvMorph2:
  case CvSyncOver: case CvDopSpeed: case CvOorThresh: return fmt("%.2f", x);
  default: return fmt("%.0f%%", (x - Ranges[k].lo) / (Ranges[k].hi - Ranges[k].lo) * 100);
  }
}
float chownBar(const ChownPatch &p, int k) {
  k = std::clamp(k, 0, ChownValues - 1);
  const auto &r = Ranges[k];
  return std::clamp((p.v[size_t(k)] - r.lo) / (r.hi - r.lo), 0.f, 1.f);
}
void chownStep(ChownPatch &p, int k, int dir, bool coarse) {
  k = std::clamp(k, 0, ChownValues - 1);
  const auto &r = Ranges[k];
  float &x = p.v[size_t(k)];
  if (r.steps > 0) {
    const float one = r.steps > 1 ? (r.hi - r.lo) / float(r.steps - 1) : 1;
    x = std::clamp(r.lo + one * float(std::lround((x - r.lo) / one) + dir), r.lo, r.hi);
    return;
  }
  // whole-numbered values step by one; wide ranges move in proportion (finely near their bottom)
  if (k == CvVoices || k == CvStep) { x = std::clamp(std::floor(x) + float(dir), r.lo, r.hi); return; }
  const bool wide = r.lo > 0 && r.hi / r.lo >= 100;
  if (wide) x = std::clamp(x * std::pow(coarse ? 1.25f : 1.05f, float(dir)), r.lo, r.hi);
  else x = std::clamp(x + float(dir) * (r.hi - r.lo) / (coarse ? 16.f : 100.f), r.lo, r.hi);
}
void chownDefaults(ChownPatch &p) {
  for (int k = 0; k < ChownValues; ++k) p.v[size_t(k)] = Ranges[k].def;
  p.lfo = {};
  p.recipe = -1;
}
void chownCheck(ChownPatch &p) {
  for (int k = 0; k < ChownValues; ++k) {
    float &x = p.v[size_t(k)];
    if (!std::isfinite(x)) x = Ranges[k].def;
    x = std::clamp(x, Ranges[k].lo, Ranges[k].hi);
    if (Ranges[k].steps > 0 && k != CvBase) x = std::round(x);
  }
  p.v[CvAutoGen] = 0;   // (no AUTO here: a channel plays while held or while its stick moves it)
  for (auto &l : p.lfo) {
    if (l.value < 0 || l.value >= ChownValues || Ranges[l.value].steps > 0) { l = ChownLfo{}; continue; }
    l.shape = uint8_t(std::min<int>(l.shape, ChownLfoShapes - 1));
    l.hz = std::isfinite(l.hz) ? std::clamp(l.hz, .001f, 20.f) : 1;
    l.lo = std::isfinite(l.lo) ? std::clamp(l.lo, 0.f, 1.f) : 0;
    l.hi = std::isfinite(l.hi) ? std::clamp(l.hi, 0.f, 1.f) : 1;
  }
}

// ---- the pitch grids (Stria's five spectral compilers; DSP.md section 3)
int chownGridBuild(const ChownPatch &p, float *out, int capacity, int *top) {
  const double ny = ChownRate / 2.0;
  int n = 0;
  auto put = [&](double f) { if (n < capacity) out[n] = float(f); ++n; };
  const auto &v = p.v;
  switch (int(v[CvGrid])) {
  case CgGeometric: {   // f0 r^k up to Nyquist; X reaches the last
    const double f0 = v[CvGeoFund], r = v[CvGeoRatio];
    if (f0 > 0 && r >= 1) { double f = f0; put(f); while (f * r <= ny && n < capacity) { f *= r; put(f); } }
    *top = std::max(0, n - 1);
    break;
  }
  case CgHarmonic: {    // f0 n^(1 + e) for n up to HARMONICS; X's top is one past the last (silent there)
    const int count = std::max(1, int(std::floor(v[CvHarmNum])));
    for (int h = 1; h <= count; ++h) put(v[CvHarmFund] * std::pow(double(h), 1.0 + v[CvHarmInharm]));
    *top = n;
    break;
  }
  case CgFibonacci: {   // f0 Fib(i + FIRST), every one under Nyquist
    const double phi = (1 + std::sqrt(5.0)) / 2;
    const int first = int(v[CvFibFirst]);
    for (int i = 0; n < capacity; ++i) {
      const int k = i + first;
      const double fib = (std::pow(phi, k) - std::pow(1 - phi, k)) / std::sqrt(5.0), f = v[CvFibFund] * fib;
      if (f > ny) break;
      put(f);
    }
    *top = n;
    break;
  }
  case CgScalar: {      // MINIMUM to MAXIMUM in PARTIALS equal steps of Hz
    const double a = v[CvScalMin], step = (v[CvScalMax] - a) / v[CvScalNum];
    for (int k = 0; n < capacity; ++k) {
      put(a + k * step);
      if (a + (k + 1) * step > ny || k + 1 > v[CvScalNum]) break;
    }
    *top = n;
    break;
  }
  default: {            // the tempered scale from BASE NOTE up (the first note past Nyquist written too)
    for (int i = 0; n < capacity; ++i) {
      const double f = 440.0 * std::pow(2.0, (v[CvTempBase] + i - 69) / 12.0);
      put(f);
      if (f > ny) break;
    }
    *top = n;
    break;
  }
  }
  return std::min(n, capacity);
}

// PAD 2: X spans OCTAVES above BASE, each position held to the nearest note of the key at or below it.
float chownPad2Hz(float x, int octaves, float base, int root, uint16_t scaleMask) {
  if (!(scaleMask & 0xfff)) scaleMask = 0xfff;
  const float semis = std::clamp(x, 0.f, 1.f) * 12.f * float(std::max(1, octaves));
  int s = int(std::floor(semis));
  const int b = int(std::lround(base));
  for (int k = 0; k < 12 && !(scaleMask & (1u << (((b + s - root) % 12 + 12) % 12))); ++k) --s;
  const float hz = 440.f * std::pow(2.f, (float(b + s) - 69.f) / 12.f);
  return std::clamp(hz, 20.f, 2500.f);
}

// ---- the factory presets (Stria's, as they are: the reference tools/chown_ref.py compares against)
int chownFactoryCount() { return FactoryCount; }
void chownFactory(ChownPatch &p, int raw) {
  raw = (raw % FactoryCount + FactoryCount) % FactoryCount;
  const auto &f = ChownFactoryPresets[raw];
  for (int k = 0; k < ChownValues; ++k) p.v[size_t(k)] = f.v[k];
  p.lfo = {};
  for (int l = 0; l < f.lfos && l < ChownLfos; ++l)
    p.lfo[size_t(l)] = ChownLfo{int8_t(f.lfo[l][0]), uint8_t(f.lfo[l][1]), f.lfo[l][2], f.lfo[l][3], f.lfo[l][4]};
  p.recipe = -1;
  chownCheck(p);
}
// ---- the recipes: ours (chown_recipes.inc), some begun from a factory preset, in our families
namespace {
struct Index {
  std::vector<std::vector<int>> family;
  Index() : family(size_t(RecipeFamilyCount)) { for (int k = 0; k < RecipeCount; ++k) family[size_t(ChownRecipeDefs[k].family)].push_back(k); }
};
const Index &index() { static const Index i; return i; }
} // namespace
int chownRecipes() { return RecipeCount; }
void chownRecipe(ChownPatch &p, int k, bool balanced) {
  k = (k % RecipeCount + RecipeCount) % RecipeCount;
  const auto &f = ChownRecipeDefs[k];
  for (int i = 0; i < ChownValues; ++i) p.v[size_t(i)] = f.v[i];
  if (balanced) p.v[CvVolume1] = ChownRecipeLevels[k][0];
  p.lfo = {};
  for (int l = 0; l < f.lfos && l < ChownLfos; ++l)
    p.lfo[size_t(l)] = ChownLfo{int8_t(f.lfo[l][0]), uint8_t(f.lfo[l][1]), f.lfo[l][2], f.lfo[l][3], f.lfo[l][4]};
  p.recipe = int16_t(k);
  chownCheck(p);
  chownSingle(p);
}
namespace {
bool secondChannel(int k) { return (k >= CvPad2X && k <= CvAutoY) || k == CvXFade || k == CvHold2; }
} // namespace
void chownSingle(ChownPatch &p) {
  p.v[CvHold2] = 0; p.v[CvXFade] = 0;   // (Stria's X-FADE 0: PAD 1 alone, at its full level)
  for (auto &l : p.lfo) if (l.value >= 0 && secondChannel(l.value)) l = ChownLfo{};
}
std::string chownRecipeName(int k) {
  if (k < 0 || k >= RecipeCount) return "CHOWN";
  return std::string(ChownRecipeFamilyNames[ChownRecipeDefs[k].family]) + " / " + ChownRecipeDefs[k].name;
}
int chownFamilies() { return RecipeFamilyCount; }
const char *chownFamilyName(int family) { return ChownRecipeFamilyNames[std::clamp(family, 0, RecipeFamilyCount - 1)]; }
int chownFamilyOf(const ChownPatch &p) { return p.recipe >= 0 && p.recipe < RecipeCount ? ChownRecipeDefs[p.recipe].family : -1; }
int chownFamilySize(int family) { return family >= 0 && family < RecipeFamilyCount ? int(index().family[size_t(family)].size()) : 0; }
int chownFamilyMember(int family, int i) {
  const auto &f = index().family[size_t(std::clamp(family, 0, RecipeFamilyCount - 1))];
  return f.empty() ? 0 : f[size_t(std::clamp(i, 0, int(f.size()) - 1))];
}
namespace {
// What a draw may move: the sound's continuous values. The pads' switches, the grid's kind, the mixture's shape,
// the effects' switches and the dynamics' settings stay as the recipe has them.
bool movable(int k) {
  if (Ranges[k].steps > 0) return false;
  switch (k) {
  case CvDynThresh: case CvDynLow: case CvDynHigh: case CvDynRatio: case CvDynAtt: case CvDynRel: case CvPolyphony:
  case CvVolume1: case CvVolume2: return false;
  default: return true;
  }
}
} // namespace
namespace {
// What another recipe lends a draw, in blocks that belong together.
constexpr int GridKeys[] = {CvGrid, CvGeoFund, CvGeoRatio, CvHarmFund, CvHarmInharm, CvHarmNum, CvFibFund, CvFibFirst, CvScalMin, CvScalMax, CvScalNum, CvTempBase};
constexpr int MixtureKeys[] = {CvFmWs, CvShape, CvIntFloat, CvCarMin, CvCarMax, CvModMin, CvModMax};
constexpr int EffectBlocks[4][5] = {{CvDoppler, CvDopSpeed, -1, -1, -1}, {CvChopper, CvChopAmtL, CvChopAmtR, CvChopSpdL, CvChopSpdR},
                                    {CvSync, CvSyncDur, CvSyncOver, CvSyncPitch, -1}, {CvArp, CvArpLfo, CvArpRange, CvArpDepth, -1}};
template <size_t N> void lend(ChownPatch &p, const ChownPatch &from, const int (&keys)[N]) { for (int k : keys) if (k >= 0) p.v[size_t(k)] = from.v[size_t(k)]; }
float within(int k, float x) { return std::clamp(x, Ranges[k].lo, Ranges[k].hi); }
// The tone moved, `wild` (0 .. 1) how far: the grid (another recipe's, or this one's in another register), the
// mixture (its FM ratios, the waves, the partials' shape), how many partials and how far apart, MORPH, the FM index,
// now and then another recipe's movement and one of its colouring effects. What sets the level stays: VOLUME,
// POLYPHONY, OUT OF RANGE, REVERB, DYNAMICS.
void mutate(ChownPatch &p, Rng &g, float wild) {
  if (wild <= 0) return;
  auto chance = [&](float x) { return g.r() < x * wild; };
  auto donor = [&] { ChownPatch d;chownRecipe(d, int(g.next() % uint32_t(RecipeCount)), false);return d; };
  auto &v = p.v;
  if (chance(.55f)) lend(p, donor(), GridKeys);
  {   // the register: up to an octave and a half either way
    const float oct = (2 * g.r() - 1) * 1.5f * wild, m = std::pow(2.f, oct);
    switch (int(v[CvGrid])) {
    case CgGeometric: v[CvGeoFund] = within(CvGeoFund, v[CvGeoFund] * m); v[CvGeoRatio] = within(CvGeoRatio, v[CvGeoRatio] + (2 * g.r() - 1) * .25f * wild); break;
    case CgHarmonic: v[CvHarmFund] = std::clamp(v[CvHarmFund] * m, 25.f, 400.f); v[CvHarmInharm] = within(CvHarmInharm, v[CvHarmInharm] + (2 * g.r() - 1) * .008f * wild); break;
    case CgFibonacci: v[CvFibFund] = within(CvFibFund, v[CvFibFund] * m); break;
    case CgScalar: v[CvScalMin] = std::clamp(v[CvScalMin] * m, 30.f, 9000.f); v[CvScalMax] = std::clamp(v[CvScalMax] * m, v[CvScalMin] * 1.5f, 18000.f); break;
    default: v[CvTempBase] = std::clamp(std::round(v[CvTempBase] + 12 * oct), 24.f, 100.f); break;
    }
  }
  if (chance(.5f)) lend(p, donor(), MixtureKeys);
  else {
    if (chance(.5f)) { v[CvCarMin] = 1 + std::floor(g.r() * 3); v[CvCarMax] = within(CvCarMax, v[CvCarMin] + std::floor(g.r() * 4)); }
    if (chance(.5f)) { v[CvModMin] = .5f + g.r() * 4; v[CvModMax] = within(CvModMax, v[CvModMin] + g.r() * 6); }
    if (chance(.3f)) v[CvIntFloat] = 1 - v[CvIntFloat];
    if (chance(.35f)) v[CvShape] = std::floor(g.r() * ChownShapes);
    if (chance(.2f)) v[CvFmWs] = 1 - v[CvFmWs];
  }
  if (chance(.6f)) v[CvMorph1] = 1 + 7 * g.r();
  if (chance(.5f)) v[CvIndex1] = 4 * std::pow(g.r(), 1.4f);
  if (chance(.35f)) v[CvVoices] = 1 + std::floor(g.r() * 8);
  if (chance(.35f)) v[CvStep] = 1 + std::floor(g.r() * 6);
  if (chance(.3f)) v[CvSpread1] = within(CvSpread1, .1f * std::pow(1000.f, g.r()));
  if (chance(.3f)) p.lfo = donor().lfo;
  if (chance(.3f)) lend(p, donor(), EffectBlocks[g.next() % 4]);
}
} // namespace
void chownDraw(ChownPatch &p, int family, uint32_t seed, float move, float wild) {
  Rng g(seed);
  if (family < 0 || family >= RecipeFamilyCount || chownFamilySize(family) == 0) {
    do family = int(g.next() % uint32_t(RecipeFamilyCount)); while (chownFamilySize(family) == 0);
  }
  chownRecipe(p, chownFamilyMember(family, int(g.next() % uint32_t(chownFamilySize(family)))));
  for (int k = 0; k < ChownValues; ++k) if (movable(k)) {
    const auto &r = Ranges[k];
    p.v[size_t(k)] = std::clamp(p.v[size_t(k)] + (2 * g.r() - 1) * move * (r.hi - r.lo), r.lo, r.hi);
  }
  mutate(p, g, wild);
  chownCheck(p);
  chownSingle(p);
}
void chownVary(ChownPatch &p, uint32_t seed, float amount) {
  amount = std::clamp(amount, 0.f, 1.f);
  if (amount <= 0) return;
  Rng g(seed ^ 0x5bd1e995u);
  ChownPatch d = p;
  chownDraw(d, chownFamilyOf(p), seed, .2f, .5f + .5f * amount);   // (a draw of the family, its tone moved)
  for (int k = 0; k < ChownValues; ++k) {
    if (k == CvHold1 || k == CvHold2 || k == CvPolyphony || k == CvYTarget || k == CvVolume1 || k == CvVolume2) continue;
    float &v = p.v[size_t(k)];
    if (Ranges[k].steps > 0) { if (g.r() < amount) v = d.v[size_t(k)]; }
    else v += amount * (d.v[size_t(k)] - v);
  }
  if (g.r() < amount) p.lfo = d.lfo;
  if (chownFamilyOf(p) < 0) p.recipe = d.recipe;
  chownCheck(p);
  chownSingle(p);
}
void chownPlacePads(ChownPatch &p, uint32_t seed) {
  Rng g(seed ^ 0x27d4eb2du);
  // X anywhere short of a grid's silent top; Y anywhere.
  p.v[CvPad1X] = .04f + .9f * g.r();
  p.v[CvPad1Y] = g.r();
  chownScrubY(p);
  chownCheck(p);
}
void chownScrubY(ChownPatch &p) {
  const int target = chownYTarget(int(p.v[CvYTarget]));
  if (target < 0) return;
  const auto &r = Ranges[target];
  float v = r.lo + std::clamp(p.v[CvPad1Y], 0.f, 1.f) * (r.hi - r.lo);
  if (r.steps > 0) v = std::round(v);
  p.v[size_t(target)] = v;
}
float chownTrim(const ChownPatch &p) {
  if (p.recipe < 0 || p.recipe >= RecipeCount) return 1.f;
  const auto &l = ChownRecipeLevels[p.recipe];   // to -20 dB RMS, its peaks kept under -3 dB
  const float db = std::clamp(std::min(-20.f - l[2], -3.f - l[3]), -30.f, 40.f);
  return std::pow(10.f, db / 20);
}
void ChownLeveller::reset(float trim) {
  g = std::clamp(trim, .0316f, 100.f); guard = 1;
  env = .01 / double(g) / double(g);   // (the power that trim brings to -20 dB)
}
void ChownLeveller::process(float *io, int n, bool follow) {
  if (n <= 0) return;
  const float from = g;
  if (follow) {
    double pw = 0;
    for (int i = 0; i < 2 * n; ++i) pw += double(io[i]) * io[i];
    pw /= 2 * n;
    if (pw > 1e-7) env += (pw - env) * (1 - std::exp(-n / (3.0 * ChownRate)));
    const float want = std::clamp(float(std::sqrt(.01 / std::max(env, 1e-12))), .0316f, 100.f);
    g += (want - g) * float(1 - std::exp(-n / ((want < g ? .25 : 2.0) * ChownRate)));
  }
  const float rel = 1 - std::exp(-1.f / (.15f * ChownRate)), ceiling = .891f;   // (-1 dB)
  for (int f = 0; f < n; ++f) {
    const float k = from + (g - from) * float(f + 1) / float(n);
    float &l = io[2 * f], &r = io[2 * f + 1];
    l *= k; r *= k;
    const float a = std::max(std::fabs(l), std::fabs(r));
    if (a * guard > ceiling) guard = ceiling / a; else guard += (1 - guard) * rel;
    l *= guard; r *= guard;
  }
}
const char *chownMacroName(int m) {
  static const char *n[ChownMacros] = {"X", "VOICES", "STEP", "RATE", "LENGTH", "SPREAD", "FM INDEX", "MORPH", "RELEASE"};
  return n[std::clamp(m, 0, ChownMacros - 1)];
}
} // namespace amalthea
