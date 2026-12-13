// TESTY's controls, recipes and draws (testy.hpp, docs/TESTY.md).
#include "testy.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
namespace amalthea {
namespace {
const char *argumentNames[TestyArguments] = {"A", "B", "A + B", "A - B", "B - A", "A x B / 10", "ROOT A2 + B2", "A / |B|", "10 A / |B|"};
const char *functionNames[TestyFunctions] = {"LN |X|", "ROOT |X|", "X", "X2", "-DX/DT /100", "-DX/DT"};
const char *waveNames[TestyWaves] = {"SINE", "TRIANGLE", "RAMP UP", "RAMP DOWN", "SQUARE", "SINE UP", "SINE DOWN", "EXP UP", "EXP DOWN", "S & H"};
const char *filterNames[TestyFilters] = {"LOW 12", "LOW 24", "HIGH 12", "HIGH 24", "BAND 12", "BAND 24", "NOTCH 12", "NOTCH 24"};
const char *oversampleNames[TestyOversamples] = {"OFF", "2X", "4X", "8X", "16X"};
struct Sync { const char *name;double bars; };
const Sync syncs[TestySyncs] = {{"64 BARS", 64}, {"32 BARS", 32}, {"16 BARS", 16}, {"8 BARS", 8}, {"4 BARS", 4}, {"3 BARS", 3}, {"2 BARS", 2}, {"1 BAR", 1},
  {"1/2 D", .75}, {"1/1 T", 2. / 3}, {"1/2", .5}, {"1/4 D", .375}, {"1/2 T", 1. / 3}, {"1/4", .25}, {"1/8 D", .1875}, {"1/4 T", 1. / 6}, {"1/8", .125},
  {"1/16 D", .09375}, {"1/8 T", 1. / 12}, {"1/16", .0625}, {"1/32 D", .046875}, {"1/16 T", 1. / 24}, {"1/32", .03125}, {"1/64 D", .0234375}, {"1/32 T", 1. / 48}, {"1/64", .015625}};
constexpr float OscLow = .1f, OscHigh = 20000, LfoLow = .01f, LfoHigh = 50, CutLow = 20, CutHigh = 20000, TrimLow = .063096f;
float span(float lo, float hi, float v) { return lo * std::pow(hi / lo, v); }
float place(float lo, float hi, float x) { return std::clamp(std::log(x / lo) / std::log(hi / lo), 0.f, 1.f); }
float syncValue(int k) { return std::min(1.f, (float(k) + .25f) / (TestySyncs - 1)); }
int syncStep(const TestyPatch &p) { return std::clamp(int(p.v[TvFreq] * (TestySyncs - 1)), 0, TestySyncs - 1); }
bool synced(const TestyPatch &p) { return p.choice(TvMode) && p.choice(TvSync); }
std::string number(const char *f, double x) { char b[32];std::snprintf(b, sizeof b, f, x);return b; }
std::string hertz(float f) { return f >= 1000 ? number("%.2f KHZ", f / 1000) : f >= 100 ? number("%.0f HZ", f) : f >= 10 ? number("%.1f HZ", f) : number("%.2f HZ", f); }
std::string percent(float v) { return std::to_string(int(std::lround(v * 100))) + "%"; }
struct Rng { uint32_t s;explicit Rng(uint32_t seed) : s(seed ? seed : 1) { for (int i = 0; i < 4; ++i) next(); }
             uint32_t next() { s ^= s << 13;s ^= s >> 17;s ^= s << 5;return s; }float u() { return float(next() >> 8) / 16777216.f; }int pick(int n) { return int(next() % uint32_t(std::max(1, n))); } };

// ---- the recipes (tools/testy_recipes.py): each began as a factory setting of the plug-in's
const char *familyNames[] = {"DRONE", "TONE", "RHYTHM", "DRUMS", "CHOP", "MOVE", "TUNE", "DIRT", "DUET"};
constexpr int Families = int(sizeof familyNames / sizeof *familyNames);
struct Recipe { int family;const char *name;bool duet, alone;float v[TestyValues]; };
const Recipe recipes[] = {
#include "testy_recipes.inc"
};
constexpr int Count = int(sizeof recipes / sizeof *recipes);
// Whether a recipe suits what is fed (0 nothing, 1 A, 2 A and B). Nothing fed: it must play by itself. Drawn from any
// family: it must use what is fed, and a DUET needs both; from a family asked for, any of it.
bool suits(const Recipe &r, int inputs, bool asked) { return inputs == 0 ? r.alone : asked || (int(r.v[TvArgument]) != TaB && (inputs > 1 || !r.duet)); }
bool continuous(int v) { return testySteps(v) == 0; }
} // namespace

float testyGain(float v) { return v <= .5f ? 4 * v * v : 1 + 6 * (v - .5f); }
float testyTrim(float v) { return span(TrimLow, 1, v); }
float testyCutoffHz(float v) { return span(CutLow, CutHigh, v); }
float testyOscHz(float v) { return span(OscLow, OscHigh, v); }
float testyLfoHz(float v) { return span(LfoLow, LfoHigh, v); }
float testyOscValue(float hz) { return place(OscLow, OscHigh, hz); }
double testySyncBars(int k) { return syncs[std::clamp(k, 0, TestySyncs - 1)].bars; }

int testySteps(int value) {
  switch (value) {
  case TvArgument: return TestyArguments;
  case TvFunction: return TestyFunctions;
  case TvWave: return TestyWaves;
  case TvFilter: return TestyFilters;
  case TvOversample: return TestyOversamples;
  case TvSoftClip: case TvMode: case TvSync: case TvRoulette: case TvFilterOn: return 2;
  default: return 0;
  }
}
const char *testyArgumentName(int k) { return argumentNames[std::clamp(k, 0, TestyArguments - 1)]; }
const char *testyFunctionName(int k) { return functionNames[std::clamp(k, 0, TestyFunctions - 1)]; }
const char *testyValueName(int value) {
  static const char *names[TestyValues] = {"ARGUMENT", "FUNCTION", "A GAIN", "B GAIN", "MIX", "OUTPUT", "SOFT CLIP", "OVERSAMPLE",
    "WAVE", "MODE", "RATE", "SYNC", "PHASE", "FUZZY", "TRIM", "ROULETTE", "FILTER", "TYPE", "CUTOFF", "RESONANCE", "GEN > CUTOFF", "GEN > RESO"};
  return value >= 0 && value < TestyValues ? names[value] : "";
}
std::string testyValueText(const TestyPatch &p, int value) {
  const float v = p.v[size_t(value)];const int k = p.choice(value);
  switch (value) {
  case TvArgument: return testyArgumentName(k);
  case TvFunction: return testyFunctionName(k);
  case TvWave: return waveNames[std::clamp(k, 0, TestyWaves - 1)];
  case TvFilter: return filterNames[std::clamp(k, 0, TestyFilters - 1)];
  case TvOversample: return oversampleNames[std::clamp(k, 0, TestyOversamples - 1)];
  case TvMode: return k ? "LFO" : "OSC";
  case TvSoftClip: case TvSync: case TvRoulette: case TvFilterOn: return k ? "ON" : "OFF";
  case TvGainA: case TvGainB: case TvOutput: { const float g = testyGain(v);return g < .0005f ? "OFF" : number("%+.1f DB", 20 * std::log10(g)); }
  case TvTrim: return number("%+.1f DB", 20 * std::log10(testyTrim(v)));
  case TvFreq: return synced(p) ? syncs[syncStep(p)].name : hertz(p.choice(TvMode) ? testyLfoHz(v) : testyOscHz(v));
  case TvPhase: return std::to_string(int(std::lround(v * 360))) + " DEG";
  case TvCutoff: return hertz(testyCutoffHz(v));
  case TvToCutoff: case TvToResonance: { const int x = int(std::lround((v * 2 - 1) * 100));return (x > 0 ? "+" : "") + std::to_string(x) + "%"; }
  default: return percent(v);
  }
}
float testyBar(const TestyPatch &p, int value) { const int n = testySteps(value);return n > 1 ? float(p.choice(value)) / float(n - 1) : p.v[size_t(value)]; }
bool testyCentred(int value) { return value == TvToCutoff || value == TvToResonance; }
void testyStep(TestyPatch &p, int value, int dir, bool coarse) {
  float &v = p.v[size_t(value)];
  if (const int n = testySteps(value)) { v = float((p.choice(value) + dir + n) % n);return; }
  if (value == TvFreq && synced(p)) { v = syncValue(std::clamp(syncStep(p) + dir * (coarse ? 4 : 1), 0, TestySyncs - 1));return; }
  if (value == TvFreq && !p.choice(TvMode)) {   // an OSC: a semitone a click, an octave with SHIFT
    const double note = std::round(69 + 12 * std::log2(testyOscHz(v) / 440.)) + dir * (coarse ? 12 : 1);
    v = testyOscValue(float(440 * std::exp2((note - 69) / 12)));return;
  }
  v = std::clamp(std::round((v + float(dir) * (coarse ? .1f : .01f)) * 100) / 100, 0.f, 1.f);
}

void testyDefaults(TestyPatch &p) {
  p = TestyPatch{};
  p.v[TvFunction] = TfLine;p.v[TvGainA] = p.v[TvGainB] = p.v[TvOutput] = .5f;p.v[TvMix] = 1;p.v[TvSoftClip] = 1;
  p.v[TvFreq] = .5f;p.v[TvSync] = 1;p.v[TvTrim] = .5f;
  p.v[TvFilterOn] = 1;p.v[TvCutoff] = 1;p.v[TvToCutoff] = p.v[TvToResonance] = .5f;
}
void testyCheck(TestyPatch &p) {
  TestyPatch d;testyDefaults(d);
  for (int k = 0; k < TestyValues; ++k) {
    auto &v = p.v[size_t(k)];const int n = testySteps(k);
    if (!std::isfinite(v)) v = d.v[size_t(k)];
    v = n ? float(std::clamp(int(std::lround(v)), 0, n - 1)) : std::clamp(v, 0.f, 1.f);
  }
  if (p.recipe < -1 || p.recipe >= Count) p.recipe = -1;
}

int testyRecipes() { return Count; }
void testyRecipe(TestyPatch &p, int k) {
  k = std::clamp(k, 0, Count - 1);
  std::copy(std::begin(recipes[k].v), std::end(recipes[k].v), p.v.begin());
  p.recipe = int16_t(k);testyCheck(p);
}
std::string testyRecipeName(int k) { return k < 0 || k >= Count ? "TESTY" : std::string(familyNames[recipes[k].family]) + " / " + recipes[k].name; }
bool testyAlone(int k) { return k >= 0 && k < Count && recipes[k].alone; }
bool testyDuet(int k) { return k >= 0 && k < Count && recipes[k].duet; }
int testyFamilies() { return Families; }
const char *testyFamilyName(int f) { return f >= 0 && f < Families ? familyNames[f] : ""; }
int testyFamilyOf(const TestyPatch &p) { return p.recipe >= 0 && p.recipe < Count ? recipes[p.recipe].family : -1; }
int testyFamilyNext(int family, int dir, int inputs) {
  for (int i = 1; i <= Families; ++i) {
    const int f = ((family + dir * i) % Families + Families) % Families;
    for (const auto &r : recipes) if (r.family == f && suits(r, inputs, true)) return f;
  }
  return family;
}

void testyDraw(TestyPatch &p, int family, uint32_t seed, float move, int inputs) {
  Rng r(seed ^ 0x51ed270bu);
  int list[Count], n = 0;
  for (int k = 0; k < Count; ++k) if ((family < 0 || recipes[k].family == family) && suits(recipes[k], inputs, family >= 0)) list[n++] = k;
  if (!n) for (int k = 0; k < Count; ++k) if (suits(recipes[k], inputs, false)) list[n++] = k;   // (none of that family: any)
  if (family < 0) {   // a family first, so a large one is not drawn more
    int g = int(r.next() % uint32_t(Families));
    for (int i = 0; i < Families; ++i, g = (g + 1) % Families) if (std::any_of(list, list + n, [&](int k) { return recipes[k].family == g; })) break;
    n = int(std::remove_if(list, list + n, [&](int k) { return recipes[k].family != g; }) - list);
  }
  int k = list[r.pick(n)];
  if (n > 1 && k == p.recipe) k = list[(int(std::find(list, list + n, k) - list) + 1) % n];   // (another than the one there)
  testyRecipe(p, k);
  for (int v : {int(TvGainA), int(TvGainB), int(TvFuzzy), int(TvTrim), int(TvCutoff), int(TvResonance), int(TvToCutoff), int(TvToResonance)}) {
    auto &x = p.v[size_t(v)];const float was = x;
    if ((v == TvToCutoff || v == TvToResonance) && std::fabs(x - .5f) < .005f) continue;   // (no route: none made)
    if (x < .05f) continue;                                                                // (shut, or nearly: it stays so)
    x = std::clamp(x + (r.u() * 2 - 1) * move * (v == TvGainA || v == TvGainB ? .6f : 1.f), 0.f, v == TvResonance ? std::max(was, .97f) : 1.f);
  }
}
void testyVary(TestyPatch &p, uint32_t seed, float amount, int inputs) {
  const int family = testyFamilyOf(p);
  TestyPatch to = p;testyDraw(to, family, seed, .08f, inputs);
  Rng r(seed ^ 0x2545f491u);
  const bool clock = r.u() < amount * .6f;   // (MODE, SYNC and RATE go together: a rate means nothing without them)
  for (int k = 0; k < TestyValues; ++k) {
    auto &v = p.v[size_t(k)];const float t = to.v[size_t(k)];
    if (k == TvOversample || k == TvMix || k == TvRoulette) continue;
    if (k == TvMode || k == TvSync || k == TvFreq) { if (clock) v = t; }
    else if (continuous(k)) v += (t - v) * amount * (.5f + .5f * r.u());
    else if (r.u() < amount * .5f) v = t;
  }
  testyCheck(p);
}
void testyDrawPart(TestyPatch &p, int part, uint32_t seed, int inputs) {
  static const int from[4] = {TvArgument, TvWave, TvFilterOn, TestyValues};
  const int16_t recipe = p.recipe;
  part = std::clamp(part, 0, 2);
  TestyPatch to = p;testyDraw(to, testyFamilyOf(p), seed, .08f, inputs);
  for (int k = from[part]; k < from[part + 1]; ++k) if (k != TvMix && k != TvOversample) p.v[size_t(k)] = to.v[size_t(k)];
  p.recipe = recipe;
}

const char *testyMacroName(int m) {
  static const char *n[TestyMacros] = {"A GAIN", "B GAIN", "RATE", "FUZZY", "FILTER CUTOFF", "FILTER RESO", "GEN > CUTOFF", "GEN > RESO", "MIX"};
  return m >= 0 && m < TestyMacros ? n[m] : "";
}
int testyMacroValue(int m) {
  static const int v[TestyMacros] = {TvGainA, TvGainB, TvFreq, TvFuzzy, TvCutoff, TvResonance, TvToCutoff, TvToResonance, TvMix};
  return m >= 0 && m < TestyMacros ? v[m] : -1;
}
} // namespace amalthea
