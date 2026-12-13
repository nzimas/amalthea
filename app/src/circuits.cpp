// CIRCUITS's values, recipes and draws (circuits.hpp, docs/CIRCUITS.md).
#include "circuits.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
namespace amalthea {
namespace {
const char *plateNames[CircuitsPerChannel] = {"IN", "BRIGHT IN", "MID IN", "DEEP IN", "FEEDBACK", "TONE", "BRIGHT OUT", "DEEP OUT", "JACK"};
const char *channelNames[CircuitsChannels] = {"1L ", "1R ", "2R ", "2L "};   // (circuit 2 is circuit 1 in a mirror)
const char *motionNames[CircuitsMotions] = {"STILL", "TREMBLE", "TAP", "STROKE", "BREATH"};
const char *syncNames[CircuitsSyncs] = {"4 BARS", "2 BARS", "1 BAR", "1/2 D", "1/2", "1/4 D", "1/4", "1/8 D", "1/4 T", "1/8", "1/8 T", "1/16", "1/16 T", "1/32"};
int syncStep(float v) { return std::clamp(int(v * (CircuitsSyncs - .001f)), 0, CircuitsSyncs - 1); }
std::string number(const char *f, double x) { char b[32];std::snprintf(b, sizeof b, f, x);return b; }
struct Rng { uint32_t s;explicit Rng(uint32_t seed) : s(seed ? seed : 1) { for (int i = 0; i < 4; ++i) next(); }
             uint32_t next() { s ^= s << 13;s ^= s >> 17;s ^= s << 5;return s; }float u() { return float(next() >> 8) / 16777216.f; }int pick(int n) { return int(next() % uint32_t(std::max(1, n))); } };

// ---- the recipes: touches found by playing thousands of them through the circuit, kept for how they sound, for
// staying alive when moved a little, and for being unlike each other (docs/CIRCUITS.md)
struct Recipe { int family;const char *name;bool alone, lets;float trim, trimFed;float v[CircuitsValues]; };
#include "circuits_recipes.inc"
constexpr int Families = int(sizeof familyNames / sizeof *familyNames);
constexpr int Count = int(sizeof recipes / sizeof *recipes);
bool suits(const Recipe &r, bool fed) { return fed ? r.lets : r.alone; }
bool knob(int v) { return circuitsSteps(v) == 0 && v != CiRate && v != CiInput; }   // (RATE means nothing without its SYNC; INPUT is the track's)
void nudge(CircuitsPatch &p, Rng &r, float by) {
  for (int k = 0; k < CircuitsValues; ++k) if (knob(k)) { auto &x = p.v[size_t(k)];x = std::clamp(x + (r.u() * 2 - 1) * by, 0.f, 1.f); }
}
} // namespace

int circuitsSteps(int value) {
  if (value >= CiFinger && value < CiFinger + CircuitsFingers) return CircuitsPlates + 2;
  return value == CiMotion ? int(CircuitsMotions) : value == CiSync ? 2 : 0;
}
std::string circuitsPlateName(int plate) {
  if (plate < 0) return "LIFTED";
  if (plate >= CircuitsGround) return "GROUND";
  return std::string(channelNames[plate / CircuitsPerChannel]) + plateNames[plate % CircuitsPerChannel];
}
std::string circuitsValueName(int value) {
  if (value >= CiFinger && value < CiFinger + CircuitsFingers) return "FINGER " + std::to_string(value - CiFinger + 1);
  if (value >= CiPress && value < CiPress + CircuitsFingers) return "PRESS " + std::to_string(value - CiPress + 1);
  switch (value) {
  case CiSkin: return "SKIN";
  case CiApart: return "HANDS APART";
  case CiMotion: return "MOTION";
  case CiAmount: return "AMOUNT";
  case CiRate: return "RATE";
  case CiSync: return "SYNC";
  case CiGain1: return "GAIN 1";
  case CiGain2: return "GAIN 2";
  case CiVolume1: return "VOLUME 1";
  case CiVolume2: return "VOLUME 2";
  case CiInput: return "INPUT";
  default: return "";
  }
}
std::string circuitsValueText(const CircuitsPatch &p, int value) {
  if (value < 0 || value >= CircuitsValues) return "";
  if (value < CiFinger + CircuitsFingers) return circuitsPlateName(p.plate(value - CiFinger));
  const float v = p.v[size_t(value)];
  switch (value) {
  case CiMotion: return motionNames[std::clamp(p.choice(value), 0, CircuitsMotions - 1)];
  case CiSync: return p.choice(value) ? "ON" : "OFF";
  case CiRate: { if (p.choice(CiSync)) return syncNames[syncStep(v)];const float hz = circuitsRateHz(v);return number(hz < 1 ? "%.2f HZ" : "%.1f HZ", hz); }
  default: return std::to_string(int(std::lround(v * 100))) + "%";
  }
}
float circuitsBar(const CircuitsPatch &p, int value) { const int n = circuitsSteps(value);return n > 1 ? float(p.choice(value)) / float(n - 1) : p.v[size_t(value)]; }
void circuitsStep(CircuitsPatch &p, int value, int dir, bool coarse) {
  if (value < 0 || value >= CircuitsValues) return;
  float &v = p.v[size_t(value)];
  if (const int n = circuitsSteps(value)) { v = float((p.choice(value) + dir + n) % n);return; }
  if (value == CiRate && p.choice(CiSync)) { v = (float(std::clamp(syncStep(v) + dir, 0, CircuitsSyncs - 1)) + .5f) / CircuitsSyncs;return; }
  v = std::clamp(std::round((v + float(dir) * (coarse ? .1f : .01f)) * 100) / 100, 0.f, 1.f);
}

void circuitsDefaults(CircuitsPatch &p) {
  p = CircuitsPatch{};
  for (int i = 0; i < CircuitsFingers; ++i) p.v[size_t(CiPress + i)] = .5f;
  p.v[CiSkin] = .5f;p.v[CiApart] = .3f;p.v[CiAmount] = .5f;p.v[CiRate] = .5f;
  p.v[CiGain1] = p.v[CiGain2] = .6f;p.v[CiVolume1] = p.v[CiVolume2] = .8f;p.v[CiInput] = .7f;
}
void circuitsCheck(CircuitsPatch &p) {
  CircuitsPatch d;circuitsDefaults(d);
  for (int k = 0; k < CircuitsValues; ++k) {
    auto &v = p.v[size_t(k)];const int n = circuitsSteps(k);
    if (!std::isfinite(v)) v = d.v[size_t(k)];
    v = n ? float(std::clamp(int(std::lround(v)), 0, n - 1)) : std::clamp(v, 0.f, 1.f);
  }
  if (p.recipe < -1 || p.recipe >= Count) p.recipe = -1;
}

int circuitsRecipes() { return Count; }
void circuitsRecipe(CircuitsPatch &p, int k) {
  k = std::clamp(k, 0, Count - 1);
  std::copy(std::begin(recipes[k].v), std::end(recipes[k].v), p.v.begin());
  p.recipe = int16_t(k);circuitsCheck(p);
}
std::string circuitsRecipeName(int k) { return k < 0 || k >= Count ? "CIRCUITS" : std::string(familyNames[recipes[k].family]) + " / " + recipes[k].name; }
bool circuitsAlone(int k) { return k >= 0 && k < Count && recipes[k].alone; }
bool circuitsLets(int k) { return k >= 0 && k < Count && recipes[k].lets; }
float circuitsTrim(const CircuitsPatch &p, bool fed) { return p.recipe >= 0 && p.recipe < Count ? fed ? recipes[p.recipe].trimFed : recipes[p.recipe].trim : .1f; }
int circuitsFamilies() { return Families; }
const char *circuitsFamilyName(int f) { return f >= 0 && f < Families ? familyNames[f] : ""; }
int circuitsFamilyOf(const CircuitsPatch &p) { return p.recipe >= 0 && p.recipe < Count ? recipes[p.recipe].family : -1; }
int circuitsFamilyNext(int family, int dir, bool fed) {
  for (int i = 1; i <= Families; ++i) {
    const int f = ((family + dir * i) % Families + Families) % Families;
    for (const auto &r : recipes) if (r.family == f && suits(r, fed)) return f;
  }
  return family;
}

void circuitsDraw(CircuitsPatch &p, int family, uint32_t seed, float move, bool fed) {
  Rng r(seed ^ 0x3ad8025fu);
  int list[Count], n = 0;
  for (int k = 0; k < Count; ++k) if ((family < 0 || recipes[k].family == family) && suits(recipes[k], fed)) list[n++] = k;
  if (!n) { family = -1;for (int k = 0; k < Count; ++k) if (suits(recipes[k], fed)) list[n++] = k; }   // (none of that family: any)
  if (family < 0) {   // a family first, so a large one is not drawn more
    int g = r.pick(Families);
    for (int i = 0; i < Families; ++i, g = (g + 1) % Families) if (std::any_of(list, list + n, [&](int k) { return recipes[k].family == g; })) break;
    n = int(std::remove_if(list, list + n, [&](int k) { return recipes[k].family != g; }) - list);
  }
  int k = list[r.pick(n)];
  if (n > 1 && k == p.recipe) k = list[(int(std::find(list, list + n, k) - list) + 1) % n];   // (another than the one there)
  circuitsRecipe(p, k);
  nudge(p, r, move);
}
// A variation: the same touch leant on differently, its motion now and then another of the family's; a sharp one is
// another touch of the family.
void circuitsVary(CircuitsPatch &p, uint32_t seed, float amount, bool fed) {
  Rng r(seed ^ 0x9d2c5680u);
  const float input = p.v[CiInput];
  if (p.recipe < 0) nudge(p, r, .02f + .12f * amount);
  else if (r.u() < amount * .8f) circuitsDraw(p, circuitsFamilyOf(p), seed, CircuitsMove, fed);
  else {
    if (r.u() < .4f) circuitsDrawPart(p, 2, seed, fed);
    nudge(p, r, .02f + .1f * amount);
  }
  p.v[CiInput] = input;
  circuitsCheck(p);
}
void circuitsDrawPart(CircuitsPatch &p, int part, uint32_t seed, bool fed) {
  Rng r(seed ^ 0x1f83d9abu);
  CircuitsPatch to = p;circuitsDraw(to, circuitsFamilyOf(p), seed, CircuitsMove, fed);
  auto take = [&](int from, int count) { for (int k = from; k < from + count; ++k) p.v[size_t(k)] = to.v[size_t(k)]; };
  switch (part) {
  case 0:   // the fingers land elsewhere, with the skin and the gains that touch needs to speak
    take(CiFinger, CircuitsFingers);take(CiPress, CircuitsFingers);take(CiSkin, 2);take(CiGain1, 2);
    p.recipe = to.recipe;
    break;
  case 1: for (int i = 0; i < CircuitsFingers; ++i) { auto &x = p.v[size_t(CiPress + i)];x = std::clamp(x + (r.u() * 2 - 1) * .3f, .25f, 1.f); } break;
  case 2: take(CiMotion, CiSync - CiMotion + 1);break;
  default:
    for (int k : {int(CiGain1), int(CiGain2)}) { auto &x = p.v[size_t(k)];x = std::clamp(x + (r.u() * 2 - 1) * .25f, .1f, 1.f); }
    for (int k : {int(CiVolume1), int(CiVolume2)}) p.v[size_t(k)] = .5f + .5f * r.u();
    break;
  }
  circuitsCheck(p);
}

const char *circuitsMacroName(int m) {
  static const char *n[CircuitsMacros] = {"PRESS", "SKIN", "GAIN 1", "GAIN 2", "VOLUME 1", "VOLUME 2", "RATE", "AMOUNT", "INPUT"};
  return m >= 0 && m < CircuitsMacros ? n[m] : "";
}
int circuitsMacroValue(int m) {
  static const int v[CircuitsMacros] = {-1, CiSkin, CiGain1, CiGain2, CiVolume1, CiVolume2, CiRate, CiAmount, CiInput};
  return m >= 0 && m < CircuitsMacros ? v[m] : -1;
}
} // namespace amalthea
