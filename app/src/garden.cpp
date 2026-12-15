// GARDEN's values, recipes and draws (garden.hpp, docs/GARDEN.md).
#include "garden.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
namespace amalthea {
namespace {
const char *gestureNames[GardenGestures] = {"PLUCK", "STRUM", "TAP", "RUB", "BOW", "SCRAPE", "KNOCK"};
const char *outerNames[GardenPrograms] = {"LONG DELAY", "GRAIN DELAY", "PLATE", "SHIMMER", "DIRT", "PITCH DELAY", "STUTTER"};
const char *middleNames[GardenPrograms] = {"TAPE DELAY", "CAPTURE", "CHOIR", "PALINDROME", "STRETCH", "PITCH", "STRETCH GLITCH"};
const char *effectNames[GardenEffects] = {"LEFT", "MIDDLE", "RIGHT"};
const char *routeNames[GardenRoutes] = {"SIDE BY SIDE", "L>M AND R", "L AND M>R", "L>M>R"};
const char *followNames[GardenFollows] = {"OFF", "X", "Y", "SIFT", "MIX"};
const char *syncNames[GardenSyncs] = {"4 BARS", "2 BARS", "1 BAR", "1/2 D", "1/2", "1/4 D", "1/4", "1/8 D", "1/4 T", "1/8", "1/8 T", "1/16", "1/16 T", "1/32"};
constexpr double syncBars[GardenSyncs] = {4, 2, 1, .75, .5, .375, .25, .1875, 1. / 6, .125, 1. / 12, .0625, 1. / 24, .03125};
// What X, Y and SIFT do in each program (LEFT and RIGHT, then MIDDLE)
const char *outerKnobs[GardenPrograms][3] = {{"TIME", "FEEDBACK", "LOW PASS"}, {"TIME", "FEEDBACK", "LOW PASS"}, {"PRE-DELAY", "DECAY", "DAMPING"},
  {"DECAY", "FEEDBACK", "DAMPING"}, {"GAIN", "LOW PASS", "HIGH SHELF"}, {"TIME", "FEEDBACK", "DAMPING"}, {"DEPTH", "LFO", "LOW PASS"}};
const char *middleKnobs[GardenPrograms][3] = {{"TIME", "FEEDBACK", "LOW PASS"}, {"TO INFINITY", "HIGH PASS", "LOW PASS"}, {"PITCH", "DECAY", "LOW PASS"},
  {"TIME", "FEEDBACK", "LOW PASS"}, {"TIME", "FEEDBACK", "DAMPING"}, {"PITCH", "FEEDBACK", "LOW PASS"}, {"TIME", "FEEDBACK", "DAMPING"}};
int syncStep(float v) { return std::clamp(int(v * (GardenSyncs - .001f)), 0, GardenSyncs - 1); }
std::string number(const char *f, double x) { char b[32];std::snprintf(b, sizeof b, f, x);return b; }
struct Rng { uint32_t s;explicit Rng(uint32_t seed) : s(seed ? seed : 1) { for (int i = 0; i < 4; ++i) next(); }
             uint32_t next() { s ^= s << 13;s ^= s >> 17;s ^= s << 5;return s; }float u() { return float(next() >> 8) / 16777216.f; }int pick(int n) { return int(next() % uint32_t(std::max(1, n))); } };

struct Recipe { int family;const char *name;float v[GardenValues]; };
#include "garden_recipes.inc"
constexpr int Families = int(sizeof familyNames / sizeof *familyNames);
constexpr int Count = int(sizeof recipes / sizeof *recipes);
static_assert(Count > 0, "GARDEN has recipes");
// A knob a draw may move: continuous, not RATE (it means nothing without its SYNC), not INPUT (the track's)
bool knob(int v) { return gardenSteps(v) == 0 && v != GvInput && (v < GvHand || v >= GvTuning || (v - GvHand) % GardenHandValues != GhRate); }
void nudge(GardenPatch &p, Rng &r, float by) {
  for (int k = 0; k < GardenValues; ++k) if (knob(k)) { auto &x = p.v[size_t(k)];x = std::clamp(x + (r.u() * 2 - 1) * by, 0.f, 1.f); }
}
int handOf(int value) { return value >= GvHand && value < GvTuning ? (value - GvHand) / GardenHandValues : -1; }
int effectOf(int value) { return value >= GvEffect && value < GvRoute ? (value - GvEffect) / GardenEffectValues : -1; }
} // namespace

float gardenRateHz(float v) { return .1f * std::pow(200.f, std::clamp(v, 0.f, 1.f)); }
double gardenSyncBars(float v) { return syncBars[syncStep(v)]; }
float gardenClockHz(float v) { return 32768.f * std::exp2(3.2f * (std::clamp(v, 0.f, 1.f) - .85f)); }

int gardenSteps(int value) {
  if (const int h = handOf(value); h >= 0) {
    switch ((value - GvHand) % GardenHandValues) { case GhSprout: return GardenSprouts + 1;case GhGesture: return GardenGestures;case GhSync: return 2;default: return 0; }
  }
  if (const int e = effectOf(value); e >= 0) return (value - GvEffect) % GardenEffectValues == GeProgram ? GardenPrograms : 0;
  switch (value) { case GvTuning: return 2;case GvRoute: return GardenRoutes;case GvFollow: return GardenFollows;default: return 0; }
}
const char *gardenGestureName(int g) { return gestureNames[std::clamp(g, 0, GardenGestures - 1)]; }
const char *gardenProgramName(int effect, int program) { program = std::clamp(program, 0, GardenPrograms - 1);return effect == 1 ? middleNames[program] : outerNames[program]; }
const char *gardenEffectName(int effect) { return effectNames[std::clamp(effect, 0, GardenEffects - 1)]; }
const char *gardenRouteName(int route) { return routeNames[std::clamp(route, 0, GardenRoutes - 1)]; }

std::string gardenValueName(int value) {
  if (const int h = handOf(value); h >= 0) {
    static const char *n[GardenHandValues] = {"SPROUT", "GESTURE", "FORCE", "PLACE", "SPREAD", "RATE", "SYNC", "CHANCE"};
    return n[(value - GvHand) % GardenHandValues];
  }
  if (const int e = effectOf(value); e >= 0) {
    static const char *n[GardenEffectValues] = {"PROGRAM", "X", "Y", "SIFT", "MIX", "CLOCK", "LEVEL"};
    return n[(value - GvEffect) % GardenEffectValues];
  }
  switch (value) {
  case GvTuning: return "TUNING";
  case GvTension: return "TENSION";
  case GvScatter: return "SCATTER";
  case GvDamp: return "DAMP";
  case GvMetal: return "METAL";
  case GvSympathy: return "SYMPATHY";
  case GvBody: return "BODY";
  case GvMic: return "MIC GAIN";
  case GvRoute: return "ROUTE";
  case GvFollow: return "FOLLOW";
  case GvDepth: return "DEPTH";
  case GvInput: return "INPUT";
  default: return "";
  }
}
// X, Y and SIFT named for what they do in the program chosen ("X  TIME")
static std::string knobText(const GardenPatch &p, int value) {
  const int e = effectOf(value), k = (value - GvEffect) % GardenEffectValues - GeX;
  if (k < 0 || k > 2) return "";
  return (e == 1 ? middleKnobs : outerKnobs)[std::clamp(p.program(e), 0, GardenPrograms - 1)][k];
}
std::string gardenValueText(const GardenPatch &p, int value) {
  if (value < 0 || value >= GardenValues) return "";
  const float v = p.v[size_t(value)];
  const std::string percent = std::to_string(int(std::lround(v * 100))) + "%";
  if (const int h = handOf(value); h >= 0) {
    switch ((value - GvHand) % GardenHandValues) {
    case GhSprout: { const int s = p.choice(value);return s ? "SPROUT " + std::to_string(s) : "LIFTED"; }
    case GhGesture: return gestureNames[std::clamp(p.choice(value), 0, GardenGestures - 1)];
    case GhSync: return p.choice(value) ? "ON" : "OFF";
    case GhRate: { if (p.choice(gardenHand(h, GhSync))) return syncNames[syncStep(v)];const float hz = gardenRateHz(v);return number(hz < 1 ? "%.2f HZ" : "%.1f HZ", hz); }
    case GhSpread: { const int n = 1 + int(std::lround(v * (GardenStringsPer - 1)));return std::to_string(n) + (n == 1 ? " STRING" : " STRINGS"); }
    default: return percent;
    }
  }
  if (const int e = effectOf(value); e >= 0) {
    const int k = (value - GvEffect) % GardenEffectValues;
    if (k == GeProgram) return std::to_string(p.program(e) + 1) + "  " + gardenProgramName(e, p.program(e));
    if (k == GeClock) return number("%.1f KHZ", gardenClockHz(v) / 1000);
    if (k >= GeX && k <= GeSift) {
      // the middle's PITCH and CHOIR are in steps: say which
      if (e == 1 && k == GeX && p.program(e) == 5) { const int st = int(std::lround(v * 24)) - 12;return (st > 0 ? "+" : "") + std::to_string(st) + " ST"; }
      if (e == 1 && k == GeX && p.program(e) == 2) { static const int iv[7] = {-12, -7, -5, 0, 5, 7, 12};const int st = iv[std::clamp(int(v * 6.999f), 0, 6)];return (st > 0 ? "+" : "") + std::to_string(st) + " ST"; }
      return knobText(p, value) + "  " + percent;
    }
    return percent;
  }
  switch (value) {
  case GvTuning: return p.choice(value) ? "IN KEY" : "FREE";
  case GvRoute: return routeNames[std::clamp(p.choice(value), 0, GardenRoutes - 1)];
  case GvFollow: return followNames[std::clamp(p.choice(value), 0, GardenFollows - 1)];
  default: return percent;
  }
}
float gardenBar(const GardenPatch &p, int value) { const int n = gardenSteps(value);return n > 1 ? float(p.choice(value)) / float(n - 1) : p.v[size_t(value)]; }
void gardenStep(GardenPatch &p, int value, int dir, bool coarse) {
  if (value < 0 || value >= GardenValues) return;
  float &v = p.v[size_t(value)];
  if (const int n = gardenSteps(value)) { v = float((p.choice(value) + dir + n) % n);return; }
  if (const int h = handOf(value); h >= 0 && (value - GvHand) % GardenHandValues == GhRate && p.choice(gardenHand(h, GhSync))) {
    v = (float(std::clamp(syncStep(v) + dir, 0, GardenSyncs - 1)) + .5f) / GardenSyncs;return;
  }
  v = std::clamp(std::round((v + float(dir) * (coarse ? .1f : .01f)) * 100) / 100, 0.f, 1.f);
}

void gardenDefaults(GardenPatch &p) {
  p = GardenPatch{};
  for (int h = 0; h < GardenHands; ++h) {
    p.v[size_t(gardenHand(h, GhSprout))] = float(h == 0 ? 1 : 0);
    p.v[size_t(gardenHand(h, GhForce))] = .6f;p.v[size_t(gardenHand(h, GhPlace))] = .3f;
    p.v[size_t(gardenHand(h, GhSpread))] = .5f;p.v[size_t(gardenHand(h, GhRate))] = .45f;p.v[size_t(gardenHand(h, GhChance))] = .8f;
  }
  p.v[GvTension] = .5f;p.v[GvScatter] = .5f;p.v[GvDamp] = .4f;p.v[GvMetal] = .4f;p.v[GvSympathy] = .3f;p.v[GvBody] = .4f;p.v[GvMic] = .5f;
  for (int e = 0; e < GardenEffects; ++e) {
    p.v[size_t(gardenEffect(e, GeX))] = .5f;p.v[size_t(gardenEffect(e, GeY))] = .4f;p.v[size_t(gardenEffect(e, GeSift))] = .6f;
    p.v[size_t(gardenEffect(e, GeMix))] = .5f;p.v[size_t(gardenEffect(e, GeClock))] = .85f;p.v[size_t(gardenEffect(e, GeLevel))] = .5f;
  }
  p.v[size_t(gardenEffect(0, GeProgram))] = 2;p.v[size_t(gardenEffect(1, GeProgram))] = 0;p.v[size_t(gardenEffect(2, GeProgram))] = 1;
  p.v[GvRoute] = GrSeries;p.v[GvDepth] = .5f;p.v[GvInput] = .5f;
}
void gardenCheck(GardenPatch &p) {
  GardenPatch d;gardenDefaults(d);
  for (int k = 0; k < GardenValues; ++k) {
    auto &v = p.v[size_t(k)];const int n = gardenSteps(k);
    if (!std::isfinite(v)) v = d.v[size_t(k)];
    v = n ? float(std::clamp(int(std::lround(v)), 0, n - 1)) : std::clamp(v, 0.f, 1.f);
  }
  if (p.recipe < -1 || p.recipe >= Count) p.recipe = -1;
}

int gardenRecipes() { return Count; }
void gardenRecipe(GardenPatch &p, int k) {
  k = std::clamp(k, 0, Count - 1);
  std::copy(std::begin(recipes[k].v), std::end(recipes[k].v), p.v.begin());
  p.recipe = int16_t(k);gardenCheck(p);
}
std::string gardenRecipeName(int k) { return k < 0 || k >= Count ? "GARDEN" : std::string(familyNames[recipes[k].family]) + " / " + recipes[k].name; }
int gardenFamilies() { return Families; }
const char *gardenFamilyName(int f) { return f >= 0 && f < Families ? familyNames[f] : ""; }
int gardenFamilyOf(const GardenPatch &p) { return p.recipe >= 0 && p.recipe < Count ? recipes[p.recipe].family : -1; }
int gardenFamilyNext(int family, int dir) {
  for (int i = 1; i <= Families; ++i) {
    const int f = ((family + dir * i) % Families + Families) % Families;
    for (const auto &r : recipes) if (r.family == f) return f;
  }
  return family;
}

void gardenDraw(GardenPatch &p, int family, uint32_t seed, float move) {
  Rng r(seed ^ 0x6c8e9cf5u);
  int list[Count], n = 0;
  for (int k = 0; k < Count; ++k) if (family < 0 || recipes[k].family == family) list[n++] = k;
  if (!n) { family = -1;for (int k = 0; k < Count; ++k) list[n++] = k; }
  if (family < 0) {   // a family first, so a large one is not drawn more
    int g = r.pick(Families);
    for (int i = 0; i < Families; ++i, g = (g + 1) % Families) if (std::any_of(list, list + n, [&](int k) { return recipes[k].family == g; })) break;
    n = int(std::remove_if(list, list + n, [&](int k) { return recipes[k].family != g; }) - list);
  }
  const float input = p.v[GvInput];const bool kept = p.recipe >= 0 || p.v != GardenPatch{}.v;
  int k = list[r.pick(n)];
  if (n > 1 && k == p.recipe) k = list[(int(std::find(list, list + n, k) - list) + 1) % n];   // (another than the one there)
  gardenRecipe(p, k);
  nudge(p, r, move);
  if (kept) p.v[GvInput] = input;   // (INPUT is the track's, as the performer set it)
  gardenCheck(p);
}
// A variation: the same garden played differently, now and then another of the family's; a sharp one is another of the family.
void gardenVary(GardenPatch &p, uint32_t seed, float amount) {
  Rng r(seed ^ 0x2f6b1c3du);
  const float input = p.v[GvInput];
  if (p.recipe < 0) nudge(p, r, .02f + .12f * amount);
  else if (r.u() < amount * .7f) gardenDraw(p, gardenFamilyOf(p), seed, GardenMove);
  else {
    const float u = r.u();
    if (u < .35f) gardenDrawPart(p, r.pick(2), seed);            // a hand plays otherwise
    else if (u < .6f) gardenDrawPart(p, GpLeft + r.pick(3), seed);   // one processor another way
    nudge(p, r, .02f + .1f * amount);
  }
  p.v[GvInput] = input;
  gardenCheck(p);
}
void gardenDrawPart(GardenPatch &p, int part, uint32_t seed) {
  Rng r(seed ^ 0x5851f42du);
  GardenPatch to = p;gardenDraw(to, gardenFamilyOf(p), seed, GardenMove);
  auto take = [&](int from, int count) { for (int k = from; k < from + count; ++k) p.v[size_t(k)] = to.v[size_t(k)]; };
  switch (part) {
  case GpHand1: case GpHand2: {   // that hand as another recipe of the family plays it, from either of its hands
    const int from = r.pick(GardenHands);
    for (int k = 0; k < GardenHandValues; ++k) p.v[size_t(gardenHand(part, k))] = to.v[size_t(gardenHand(from, k))];
    if (p.sprout(part) < 0 && p.sprout(1 - part) < 0) p.v[size_t(gardenHand(part, GhSprout))] = float(1 + r.pick(GardenSprouts));   // (one hand plays at least)
    break;
  }
  case GpStrings: take(GvTuning, GvEffect - GvTuning);break;
  case GpLeft: case GpMiddle: case GpRight: take(gardenEffect(part - GpLeft, 0), GardenEffectValues);break;
  default: take(GvRoute, 3);break;   // (not INPUT)
  }
  gardenCheck(p);
}

const char *gardenMacroName(int m) {
  static const char *n[GardenMacros] = {"FORCE", "RATE", "PLACE", "DAMP", "X LEFT", "X MIDDLE", "X RIGHT", "MIX", "CLOCK"};
  return m >= 0 && m < GardenMacros ? n[m] : "";
}
int gardenMacroOf(int value) {
  if (const int h = handOf(value); h >= 0) {
    switch ((value - GvHand) % GardenHandValues) { case GhForce: return 0;case GhRate: return 1;case GhPlace: return 2;default: return -1; }
  }
  if (const int e = effectOf(value); e >= 0) {
    switch ((value - GvEffect) % GardenEffectValues) { case GeX: return 4 + e;case GeMix: return 7;case GeClock: return 8;default: return -1; }
  }
  return value == GvDamp ? 3 : -1;
}
} // namespace amalthea
