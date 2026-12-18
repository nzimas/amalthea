// HUMUS's values, recipes and draws (humus.hpp, docs/HUMUS.md).
#include "humus.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
namespace amalthea {
namespace {
float clamp01(float v) { return std::clamp(v, 0.f, 1.f); }
std::string number(const char *f, double x) { char b[32];std::snprintf(b, sizeof b, f, x);return b; }
struct Rng { uint32_t s;explicit Rng(uint32_t seed) : s(seed ? seed : 1) { for (int i = 0; i < 4; ++i) next(); }
             uint32_t next() { s ^= s << 13;s ^= s >> 17;s ^= s << 5;return s; }float u() { return float(next() >> 8) / 16777216.f; }int pick(int n) { return int(next() % uint32_t(std::max(1, n))); } };

// A recipe: its family, its name and the values it sets over the defaults (k: the value + 1; 0 ends the list).
struct Set { int16_t k;float v; };
struct Recipe { int family;const char *name;Set s[28]; };
#include "humus_recipes.inc"
constexpr int Families = int(sizeof familyNames / sizeof *familyNames);
constexpr int Count = int(sizeof recipes / sizeof *recipes);
static_assert(Count > 0, "HUMUS has recipes");

const char *effectNames[HumusEffects] = {"STRETCH", "FILTER", "LOFI", "REVERB", "PITCH"};
const char *speedNames[HumusSpeeds] = {"-4X", "-2X", "-1X", "-1/2X", "1/2X", "1X", "2X", "4X"};
const char *pitchNames[HumusPitches] = {"-2 OCT", "-1 OCT", "-5TH", "DETUNE", "+5TH", "+1 OCT", "+2 OCT"};
constexpr float speeds[HumusSpeeds] = {-4, -2, -1, -.5f, .5f, 1, 2, 4};
constexpr float pitchSemis[HumusPitches] = {-24, -12, -7, .08f, 7, 12, 24};   // (detune: eight cents)

// The performer's: no draw changes them.
bool performers(int v) { return v == KvLink || v == KvWait || v == KvSync; }
// A knob a draw may nudge: continuous and not the performer's.
bool knob(int v) { return humusSteps(v) == 0 && !performers(v); }
void nudge(HumusPatch &p, Rng &r, float by) {
  for (int k = 0; k < HumusValues; ++k)
    if (knob(k)) { auto &x = p.v[size_t(k)];const int role = humusRole(k);
      // the levels and FADE move less: a draw keeps the balance its recipe set
      const float scale = role == KlDirect || role == KlLoop || role == KlFade ? .3f : 1.f;
      x = clamp01(x + (r.u() * 2 - 1) * by * scale); }
}
} // namespace

float humusSpeed(int step) { return speeds[std::clamp(step, 0, HumusSpeeds - 1)]; }
float humusLevel(float v) { v = clamp01(v);return v <= .5f ? (v * 2) * (v * 2) : std::exp2((v - .5f) * 2); }
float humusFade(float v) { v = clamp01(v);return v >= .985f ? 1.f : std::pow(v, .55f) * .985f; }
float humusStretchRate(float v) { v = clamp01(v);return v < .03f ? 0.f : std::pow(4.f, (v - .5f) * 2); }
int humusPitchStep(float v) { return std::clamp(int(clamp01(v) * (HumusPitches - .001f)), 0, HumusPitches - 1); }
float humusPitchSemis(int step) { return pitchSemis[std::clamp(step, 0, HumusPitches - 1)]; }
const char *humusEffectName(int e) { return effectNames[std::clamp(e, 0, HumusEffects - 1)]; }

int humusSteps(int value) {
  switch (humusRole(value)) {
  case KlSpeed: return HumusSpeeds;
  case KlSpeedOn: case KlSliceOn: case KlFxOn: case KlLoopFx: case KlDirectFx: case KlDryStretch: case KlOther: return 2;
  case KlEffect: return HumusEffects;
  case KlOut: return HumusOuts;
  case -1: break;
  default: return 0;
  }
  switch (value) {
  case KvLink: return HumusLinks;
  case KvWait: case KvSync: case KvSpread: case KvTails: return 2;
  default: return 0;
  }
}

std::string humusValueName(const HumusPatch &p, int value) {
  const int l = humusLooperOf(value);
  const std::string n = l >= 0 ? " " + std::to_string(l + 1) : "";
  switch (humusRole(value)) {
  case KlFade: return "FADE";
  case KlDirect: return "DIRECT";
  case KlLoop: return "LOOP";
  case KlSpeed: return "SPEED";
  case KlSpeedOn: return "SPEED ON";
  case KlLength: return "LENGTH";
  case KlStart: return "START";
  case KlSliceOn: return "SLICE ON";
  case KlFxOn: return "EFFECT ON";
  case KlEffect: return "EFFECT";
  case KlFx1: case KlFx2: {
    static const char *c1[HumusEffects] = {"GRAIN", "Q", "ALIASING", "SIZE", "PITCH"};
    static const char *c2[HumusEffects] = {"STRETCH", "SWEEP", "BIT CRUSH", "BLEND", "MIX"};
    const int e = std::clamp(p.choice(humusLooper(l, KlEffect)), 0, HumusEffects - 1);
    return humusRole(value) == KlFx1 ? c1[e] : c2[e];
  }
  case KlLoopFx: return "LOOP > FX";
  case KlDirectFx: return "DIRECT > FX";
  case KlDryStretch: return "DRY + STRETCH";
  case KlOther: return l == 0 ? "1 RECORDS 2" : "2 RECORDS 1";
  case KlOut: return "OUT" + n;
  default: break;
  }
  switch (value) {
  case KvLink: return "LINK";
  case KvWait: return "WAIT";
  case KvSync: return "SYNC";
  case KvSpread: return "SPREAD";
  case KvTails: return "TAILS";
  default: return "";
  }
}
std::string humusValueText(const HumusPatch &p, int value) {
  if (value < 0 || value >= HumusValues) return "";
  const float v = p.v[size_t(value)];
  const std::string percent = std::to_string(int(std::lround(v * 100))) + "%";
  const int l = humusLooperOf(value);
  auto onOff = [&] { return p.choice(value) ? std::string("ON") : std::string("OFF"); };
  switch (humusRole(value)) {
  case KlFade: { const float f = humusFade(v);return f >= 1 ? "KEEP ALL" : number("%.0f%% A PASS", f * 100); }
  case KlDirect: case KlLoop: { const float g = humusLevel(v);return g < .001f ? "OFF" : number("%+.1f DB", 20 * std::log10(g)); }
  case KlSpeed: return speedNames[std::clamp(p.choice(value), 0, HumusSpeeds - 1)];
  case KlEffect: return effectNames[std::clamp(p.choice(value), 0, HumusEffects - 1)];
  case KlOut: { static const char *o[HumusOuts] = {"BOTH", "OUT 1 (LEFT)", "OUT 2 (RIGHT)"};return o[std::clamp(p.choice(value), 0, HumusOuts - 1)]; }
  case KlOther: return p.choice(value) ? "YES" : "NO";
  case KlLength: case KlStart: return percent;
  case KlFx1: case KlFx2: {
    const int e = std::clamp(p.choice(humusLooper(l, KlEffect)), 0, HumusEffects - 1);
    const bool one = humusRole(value) == KlFx1;
    switch (e) {
    case KeStretch: if (one) return v > .97f ? "WHOLE" : percent;
                    { const float r = humusStretchRate(v);return r <= 0 ? "STILL" : number("%.2fX", r); }
    case KeFilter: if (one) return percent;
                   return std::fabs(v - .5f) < .02f ? "OPEN" : v < .5f ? "LOW PASS " + std::to_string(int(std::lround((.5f - v) * 200))) + "%" : "HIGH PASS " + std::to_string(int(std::lround((v - .5f) * 200))) + "%";
    case KePitch: if (one) return pitchNames[humusPitchStep(v)];return percent;
    default: return percent;
    }
  }
  case -1: break;
  default: return onOff();
  }
  switch (value) {
  case KvLink: { static const char *k[HumusLinks] = {"OFF", "FOOTSWITCHES", "CONTROLS", "BOTH"};return k[std::clamp(p.choice(value), 0, HumusLinks - 1)]; }
  default: return onOff();
  }
}
float humusBar(const HumusPatch &p, int value) { const int n = humusSteps(value);return n > 1 ? float(p.choice(value)) / float(n - 1) : p.v[size_t(value)]; }
void humusStep(HumusPatch &p, int value, int dir, bool coarse) {
  if (value < 0 || value >= HumusValues) return;
  float &v = p.v[size_t(value)];
  if (const int n = humusSteps(value)) {   // SPEED and the effect stop at their ends, as knobs; the rest go round
    if (humusRole(value) == KlSpeed) v = float(std::clamp(p.choice(value) + dir, 0, n - 1));
    else v = float((p.choice(value) + dir + n) % n);
    return;
  }
  if (humusRole(value) == KlFx1 && p.choice(humusLooper(humusLooperOf(value), KlEffect)) == KePitch) {   // PITCH: its seven steps
    v = (float(std::clamp(humusPitchStep(v) + dir, 0, HumusPitches - 1)) + .5f) / HumusPitches;return;
  }
  v = std::clamp(std::round((v + float(dir) * (coarse ? .1f : .01f)) * 100) / 100, 0.f, 1.f);
}

const char *humusPanelName(int panel) {
  static const char *n[HumusPanels] = {"LOOPER 1", "EFFECT 1", "LOOPER 2", "EFFECT 2", "ROUTING", "SETUP"};
  return n[std::clamp(panel, 0, HumusPanels - 1)];
}
int humusPanelCells(int panel, int *list) {
  int n = 0;
  switch (panel) {
  case KpLooper1: case KpLooper2: { const int l = panel == KpLooper2;
    for (int r : {KlFade, KlDirect, KlLoop, KlSpeedOn, KlSpeed, KlSliceOn, KlLength, KlStart}) list[n++] = humusLooper(l, r);break; }
  case KpEffect1: case KpEffect2: { const int l = panel == KpEffect2;
    for (int r : {KlFxOn, KlEffect, KlFx1, KlFx2, KlLoopFx, KlDirectFx, KlDryStretch}) list[n++] = humusLooper(l, r);break; }
  case KpRouting: for (int v : {humusLooper(0, KlOther), humusLooper(1, KlOther), humusLooper(0, KlOut), humusLooper(1, KlOut)}) list[n++] = v;break;
  default: for (int v : {KvLink, KvWait, KvSync, KvSpread, KvTails}) list[n++] = v;break;
  }
  return n;
}
int humusPanelOf(int value) {
  for (int p = 0; p < HumusPanels; ++p) { int list[HumusMaxCells];const int n = humusPanelCells(p, list);for (int i = 0; i < n; ++i) if (list[i] == value) return p; }
  return 0;
}
int humusPanelLooper(int panel) { return panel == KpLooper2 || panel == KpEffect2 ? 1 : 0; }

void humusDefaults(HumusPatch &p) {
  p = HumusPatch{};
  for (int l = 0; l < HumusLoopers; ++l) {
    auto set = [&](int r, float x) { p.v[size_t(humusLooper(l, r))] = x; };
    set(KlFade, 1);set(KlDirect, 0);set(KlLoop, .5f);   // (DIRECT down: the track that feeds it is heard on its own)
    set(KlSpeed, HumusSpeedOne);set(KlSpeedOn, 1);
    set(KlLength, .5f);set(KlStart, 0);set(KlSliceOn, 0);
    set(KlFxOn, 0);set(KlEffect, KeStretch);set(KlFx1, .5f);set(KlFx2, .5f);
    set(KlLoopFx, 1);set(KlDirectFx, 0);set(KlDryStretch, 0);set(KlOther, 0);set(KlOut, KoBoth);
  }
  p.v[KvLink] = KkOff;p.v[KvWait] = 1;p.v[KvSync] = 0;p.v[KvSpread] = 0;p.v[KvTails] = 1;
}
void humusCheck(HumusPatch &p) {
  HumusPatch d;humusDefaults(d);
  for (int k = 0; k < HumusValues; ++k) {
    auto &v = p.v[size_t(k)];const int n = humusSteps(k);
    if (!std::isfinite(v)) v = d.v[size_t(k)];
    v = n ? float(std::clamp(int(std::lround(v)), 0, n - 1)) : clamp01(v);
  }
  if (p.recipe < -1 || p.recipe >= Count) p.recipe = -1;
}

int humusRecipes() { return Count; }
void humusRecipe(HumusPatch &p, int k) {
  k = std::clamp(k, 0, Count - 1);
  humusDefaults(p);
  for (const auto &s : recipes[k].s) if (s.k > 0 && s.k <= HumusValues) p.v[size_t(s.k - 1)] = s.v;
  p.recipe = int16_t(k);humusCheck(p);
}
std::string humusRecipeName(int k) { return k < 0 || k >= Count ? "HUMUS" : std::string(familyNames[recipes[k].family]) + " / " + recipes[k].name; }
int humusFamilies() { return Families; }
const char *humusFamilyName(int f) { return f >= 0 && f < Families ? familyNames[f] : ""; }
int humusFamilyOf(const HumusPatch &p) { return p.recipe >= 0 && p.recipe < Count ? recipes[p.recipe].family : -1; }
int humusFamilyNext(int family, int dir) {
  for (int i = 1; i <= Families; ++i) {
    const int f = ((family + dir * i) % Families + Families) % Families;
    for (const auto &r : recipes) if (r.family == f) return f;
  }
  return family;
}

void humusDraw(HumusPatch &p, int family, uint32_t seed, float move) {
  Rng r(seed ^ 0x51ed270bu);
  int list[Count], n = 0;
  for (int k = 0; k < Count; ++k) if (family < 0 || recipes[k].family == family) list[n++] = k;
  if (!n) { family = -1;for (int k = 0; k < Count; ++k) list[n++] = k; }
  if (family < 0) {   // a family first, so a large one is not drawn more
    int g = r.pick(Families);
    for (int i = 0; i < Families; ++i, g = (g + 1) % Families) if (std::any_of(list, list + n, [&](int k) { return recipes[k].family == g; })) break;
    n = int(std::remove_if(list, list + n, [&](int k) { return recipes[k].family != g; }) - list);
  }
  float kept[HumusValues];std::copy(p.v.begin(), p.v.end(), kept);
  const bool fresh = p.recipe < 0 && p.v == HumusPatch{}.v;   // (never set: the defaults' LINK, WAIT and SYNC)
  int k = list[r.pick(n)];
  if (n > 1 && k == p.recipe) k = list[(int(std::find(list, list + n, k) - list) + 1) % n];   // (another than the one there)
  humusRecipe(p, k);
  nudge(p, r, move);
  if (!fresh) for (int v = 0; v < HumusValues; ++v) if (performers(v)) p.v[size_t(v)] = kept[v];
  humusCheck(p);
}
// A variation: one looper or one effect played as another of the family has it, a slice moved, a speed stepped, and the
// knobs nudged; now and then (more often as it goes further) another of the family.
void humusVary(HumusPatch &p, uint32_t seed, float amount) {
  Rng r(seed ^ 0x2f6b9c1du);
  float kept[HumusValues];std::copy(p.v.begin(), p.v.end(), kept);
  if (p.recipe < 0) nudge(p, r, .02f + .12f * amount);
  else if (r.u() < amount * .6f) humusDraw(p, humusFamilyOf(p), seed, HumusMove);
  else {
    const float u = r.u();const int l = r.pick(HumusLoopers);
    if (u < .3f) humusDrawPart(p, l ? KpEffect2 : KpEffect1, seed);           // an effect as another of the family's
    else if (u < .5f) humusDrawPart(p, l ? KpLooper2 : KpLooper1, seed);      // a looper likewise
    else if (u < .7f) {                                                         // the slice elsewhere
      p.v[size_t(humusLooper(l, KlStart))] = r.u();
      if (p.choice(humusLooper(l, KlSliceOn))) p.v[size_t(humusLooper(l, KlLength))] = clamp01(p.v[size_t(humusLooper(l, KlLength))] * (.5f + r.u()));
    } else if (u < .85f && p.choice(humusLooper(l, KlSpeedOn))) {             // a speed a step either way
      auto &s = p.v[size_t(humusLooper(l, KlSpeed))];s = float(std::clamp(int(s + .5f) + (r.pick(2) ? 1 : -1), 0, HumusSpeeds - 1));
    }
    nudge(p, r, .02f + .1f * amount);
  }
  for (int v = 0; v < HumusValues; ++v) if (performers(v)) p.v[size_t(v)] = kept[v];
  humusCheck(p);
}
// X held: the panel shown, as another recipe of the family has it (LINK, WAIT and SYNC stay the performer's). A looper's
// panel is taken from either looper of that recipe, so the two may come to play alike or apart.
void humusDrawPart(HumusPatch &p, int panel, uint32_t seed) {
  Rng r(seed ^ 0x7f4a7c15u);
  HumusPatch to = p;humusDraw(to, humusFamilyOf(p), seed, HumusMove);
  int list[HumusMaxCells];const int n = humusPanelCells(panel, list);
  const int l = humusPanelLooper(panel);
  const int from = panel == KpRouting || panel == KpSetup ? -1 : r.pick(HumusLoopers);
  for (int i = 0; i < n; ++i) {
    const int v = list[i];if (performers(v)) continue;
    const int src = from < 0 ? v : humusLooper(from, humusRole(v));
    p.v[size_t(v)] = to.v[size_t(src)];
  }
  (void)l;
  humusCheck(p);
}

const char *humusMacroName(int m) {
  static const char *n[HumusMacros] = {"START 1", "LENGTH 1", "FX 1 A", "FX 1 B", "START 2", "LENGTH 2", "FX 2 A", "FX 2 B", "FADE"};
  return m >= 0 && m < HumusMacros ? n[m] : "";
}
int humusMacroOf(int value) {
  const int l = humusLooperOf(value);
  switch (humusRole(value)) {
  case KlStart: return l * 4;
  case KlLength: return l * 4 + 1;
  case KlFx1: return l * 4 + 2;
  case KlFx2: return l * 4 + 3;
  case KlFade: return 8;
  default: return -1;
  }
}

HumusTape::HumusTape() {
  for (auto &b : buf) b = static_cast<int16_t *>(std::calloc(size_t(HumusFrames) * 2, sizeof(int16_t)));   // (pages only taken as written)
  for (auto &r : ring) r = static_cast<float *>(std::calloc(size_t(1) << 17, sizeof(float)));
}
HumusTape::~HumusTape() { for (auto &b : buf) std::free(b);for (auto &r : ring) std::free(r); }
} // namespace amalthea
