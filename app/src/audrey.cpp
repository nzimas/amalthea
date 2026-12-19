// AUDREY's values, recipes and draws (audrey.hpp, docs/AUDREY.md). The mappings are the firmware's
// (FeedbackSynthControls.cpp: registerParams, Update; DaisySP's fmap).
#include "audrey.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
namespace amalthea {
namespace {
std::string number(const char *f, double x) { char b[32];std::snprintf(b, sizeof b, f, x);return b; }
struct Rng { uint32_t s;explicit Rng(uint32_t seed) : s(seed ? seed : 1) { for (int i = 0; i < 4; ++i) next(); }
             uint32_t next() { s ^= s << 13;s ^= s >> 17;s ^= s << 5;return s; }float u() { return float(next() >> 8) / 16777216.f; }int pick(int n) { return int(next() % uint32_t(std::max(1, n))); } };
float clamp01(float v) { return std::clamp(v, 0.f, 1.f); }
// DaisySP's fmap: EXP is the square, LOG an exponential sweep between the two ends
float mapExp(float v, float lo, float hi) { v = clamp01(v);return std::clamp(lo + v * v * (hi - lo), lo, hi); }
float mapLog(float v, float lo, float hi) { const float a = 1.f / std::log10(hi / lo);return std::clamp(lo * std::pow(10.f, clamp01(v) / a), lo, hi); }
// infrasonic::ftension
float tension(float in, float factor) { return std::expm1(in * factor) / std::expm1(factor); }

struct Recipe { int family;const char *name;float v[AudreyValues]; };
#include "audrey_recipes.inc"
constexpr int Families = int(sizeof familyNames / sizeof *familyNames);
constexpr int Count = int(sizeof recipes / sizeof *recipes);
static_assert(Count > 0, "AUDREY has recipes");
// A knob a draw may move: continuous, not VOLUME (the recipe's level) or INPUT (the track's)
bool knob(int v) { return audreySteps(v) == 0 && v != AvVolume && v != AvInput; }
void nudge(AudreyPatch &p, Rng &r, float by) {
  for (int k = 0; k < AudreyValues; ++k) if (knob(k)) { auto &x = p.v[size_t(k)];x = clamp01(x + (r.u() * 2 - 1) * by); }
}
const char *noteNames[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
} // namespace

float audreyNote(float v) { return 16 + clamp01(v) * 56; }
float audreyFeedbackDb(float v) { return -60 + clamp01(v) * 72; }
float audreyBodySeconds(float v) { return mapExp(v, .001f, .1f); }
float audreyLowpassHz(float v) { return mapLog(v, 100, 18000); }
float audreyHighpassHz(float v) { return mapLog(v, 10, 4000); }
float audreyDecay(float v) { return .2f + clamp01(tension(clamp01(v), -3)) * .8f; }
float audreySend(float v) { return mapExp(v, 0, 1); }
float audreyTimeSeconds(float v, bool half) { return mapExp(clamp01(v) * (half ? .5f : 1.f), .05f, 5); }
float audreyRepeats(float v) { return clamp01(v) * 1.5f; }
float audreyVolume(float v) { return mapExp(v, 0, 1); }

int audreySteps(int value) { return value == AvHalf || value == AvKey ? 2 : 0; }
std::string audreyValueName(int value) {
  static const char *n[AudreyValues] = {"FREQUENCY", "FEEDBACK", "BODY", "LOWPASS", "HIGHPASS", "DRY/WET", "DECAY", "MIX", "TIME", "REPEATS", "!!", "VOLUME", "KEY", "INPUT"};
  return value >= 0 && value < AudreyValues ? n[value] : "";
}
std::string audreyValueText(const AudreyPatch &p, int value) {
  const float v = value >= 0 && value < AudreyValues ? p.v[size_t(value)] : 0;
  auto hz = [](float f) { return f >= 1000 ? number("%.1f KHZ", f / 1000) : number("%.0f HZ", f); };
  switch (value) {
  case AvFrequency: { const float m = audreyNote(v);const int k = int(std::lround(m));return std::string(noteNames[k % 12]) + std::to_string(k / 12 - 1) + "  " + hz(440 * std::exp2((m - 69) / 12)); }
  case AvFeedback: return number("%+.0f DB", audreyFeedbackDb(v));
  case AvBody: return number("%.0f MS", audreyBodySeconds(v) * 1000);
  case AvLowpass: return hz(audreyLowpassHz(v));
  case AvHighpass: return hz(audreyHighpassHz(v));
  case AvTime: { const float s = audreyTimeSeconds(v, p.choice(AvHalf));return s < 1 ? number("%.0f MS", s * 1000) : number("%.2f S", s); }
  case AvRepeats: return number("%.0f%%", audreyRepeats(v) * 100);
  case AvHalf: return p.choice(AvHalf) ? "HALF TIME" : "OFF";
  case AvKey: return p.choice(AvKey) ? "IN KEY" : "FREE";
  default: return number("%.0f%%", v * 100);
  }
}
float audreyBar(const AudreyPatch &p, int value) { const int n = audreySteps(value);return n > 1 ? float(p.choice(value)) / float(n - 1) : p.v[size_t(value)]; }
void audreyStep(AudreyPatch &p, int value, int dir, bool coarse) {
  if (value < 0 || value >= AudreyValues) return;
  float &v = p.v[size_t(value)];
  if (const int n = audreySteps(value)) { v = float((p.choice(value) + dir + n) % n);return; }
  if (value == AvFrequency && p.choice(AvKey)) { v = clamp01(v + float(dir) * (coarse ? 12.f : 1.f) / 56);return; }   // (IN KEY: a semitone, SHIFT an octave)
  v = std::clamp(std::round((v + float(dir) * (coarse ? .1f : .01f)) * 100) / 100, 0.f, 1.f);
}
const char *audreyPanelName(int panel) { static const char *n[AudreyPanels] = {"LOOP", "REVERB", "DELAY", "OUT"};return n[std::clamp(panel, 0, AudreyPanels - 1)]; }
int audreyPanelBeside(int panel, int dx, int dy) {
  static const int8_t to[AudreyPanels][4] = {{-1, ApReverb, ApReverb, -1}, {ApLoop, ApDelay, -1, ApLoop}, {ApReverb, -1, ApOut, -1}, {ApReverb, -1, -1, ApDelay}};   // left, right, up, down
  panel = std::clamp(panel, 0, AudreyPanels - 1);
  const int k = dx ? to[panel][dx > 0] : dy ? to[panel][dy > 0 ? 3 : 2] : -1;
  return k < 0 ? panel : k;
}
int audreyPanelCells(int panel, int *list) {
  static const int loop[] = {AvFeedback, AvKey, AvFrequency, AvLowpass, AvBody, AvHighpass}, reverb[] = {AvDryWet, AvDecay},
                   delay[] = {AvRepeats, AvMix, AvTime, AvHalf}, out[] = {AvVolume, AvInput};
  const int *from = loop;int n = 6;
  switch (panel) { case ApReverb: from = reverb;n = 2;break;case ApDelay: from = delay;n = 4;break;case ApOut: from = out;n = 2;break;default: break; }
  std::copy(from, from + n, list);
  return n;
}

void audreyDefaults(AudreyPatch &p) {
  p = AudreyPatch{};
  // the firmware's start (registerParams), the FEEDBACK knob turned up to where the loop wakes
  p.v[AvFrequency] = (40.f - 16) / 56;p.v[AvFeedback] = .9f;p.v[AvBody] = 0;p.v[AvLowpass] = 1;
  p.v[AvHighpass] = std::log10(250.f / 10) / std::log10(400.f);p.v[AvDryWet] = 0;p.v[AvDecay] = 0;
  p.v[AvMix] = 0;p.v[AvTime] = std::sqrt((.5f - .05f) / 4.95f);p.v[AvRepeats] = 0;p.v[AvVolume] = std::sqrt(.5f);p.v[AvInput] = .5f;
}
void audreyCheck(AudreyPatch &p) {
  AudreyPatch d;audreyDefaults(d);
  for (int k = 0; k < AudreyValues; ++k) {
    auto &v = p.v[size_t(k)];const int n = audreySteps(k);
    if (!std::isfinite(v)) v = d.v[size_t(k)];
    v = n ? float(std::clamp(int(std::lround(v)), 0, n - 1)) : clamp01(v);
  }
  if (p.recipe < -1 || p.recipe >= Count) p.recipe = -1;
}

int audreyRecipes() { return Count; }
void audreyRecipe(AudreyPatch &p, int k) {
  k = std::clamp(k, 0, Count - 1);
  std::copy(std::begin(recipes[k].v), std::end(recipes[k].v), p.v.begin());
  p.recipe = int16_t(k);audreyCheck(p);
}
std::string audreyRecipeName(int k) { return k < 0 || k >= Count ? "AUDREY" : std::string(familyNames[recipes[k].family]) + " / " + recipes[k].name; }
int audreyFamilies() { return Families; }
const char *audreyFamilyName(int f) { return f >= 0 && f < Families ? familyNames[f] : ""; }
int audreyFamilyOf(const AudreyPatch &p) { return p.recipe >= 0 && p.recipe < Count ? recipes[p.recipe].family : -1; }
int audreyFamilyNext(int family, int dir) {
  for (int i = 1; i <= Families; ++i) {
    const int f = ((family + dir * i) % Families + Families) % Families;
    for (const auto &r : recipes) if (r.family == f) return f;
  }
  return family;
}

void audreyDraw(AudreyPatch &p, int family, uint32_t seed, float move) {
  Rng r(seed ^ 0x41d3e7a9u);
  int list[Count], n = 0;
  for (int k = 0; k < Count; ++k) if (family < 0 || recipes[k].family == family) list[n++] = k;
  if (!n) { family = -1;for (int k = 0; k < Count; ++k) list[n++] = k; }
  if (family < 0) {   // a family first, so a large one is not drawn more
    int g = r.pick(Families);
    for (int i = 0; i < Families; ++i, g = (g + 1) % Families) if (std::any_of(list, list + n, [&](int k) { return recipes[k].family == g; })) break;
    n = int(std::remove_if(list, list + n, [&](int k) { return recipes[k].family != g; }) - list);
  }
  const float input = p.v[AvInput];const bool kept = p.recipe >= 0 || p.v != AudreyPatch{}.v;
  int k = list[r.pick(n)];
  if (n > 1 && k == p.recipe) k = list[(int(std::find(list, list + n, k) - list) + 1) % n];   // (another than the one there)
  audreyRecipe(p, k);
  nudge(p, r, move);
  if (kept) p.v[AvInput] = input;   // (INPUT is the track's, as the performer set it)
  audreyCheck(p);
}
void audreyVary(AudreyPatch &p, uint32_t seed, float amount) {
  Rng r(seed ^ 0x6a09e667u);
  const float input = p.v[AvInput];
  if (p.recipe < 0) nudge(p, r, .02f + .12f * amount);
  else if (r.u() < amount * .6f) audreyDraw(p, audreyFamilyOf(p), seed, AudreyMove);
  else {
    if (r.u() < .5f) audreyDrawPart(p, r.pick(AudreyPanels - 1), seed);   // (one part of the panel as another of the family has it)
    nudge(p, r, .02f + .1f * amount);
  }
  p.v[AvInput] = input;
  audreyCheck(p);
}
void audreyDrawPart(AudreyPatch &p, int panel, uint32_t seed) {
  AudreyPatch to = p;audreyDraw(to, audreyFamilyOf(p), seed, AudreyMove);
  int list[8];const int n = audreyPanelCells(panel, list);
  for (int i = 0; i < n; ++i) if (list[i] != AvInput) p.v[size_t(list[i])] = to.v[size_t(list[i])];
  if (panel == ApLoop) p.v[AvVolume] = to.v[AvVolume];   // (the loop decides how loud it is: its level comes with it)
  audreyCheck(p);
}

const char *audreyMacroName(int m) {
  static const char *n[AudreyMacros] = {"FREQUENCY", "FEEDBACK", "BODY", "LOWPASS", "HIGHPASS", "DRY/WET", "MIX", "TIME", "REPEATS"};
  return m >= 0 && m < AudreyMacros ? n[m] : "";
}
int audreyMacroOf(int value) {
  switch (value) {
  case AvFrequency: return 0;case AvFeedback: return 1;case AvBody: return 2;case AvLowpass: return 3;case AvHighpass: return 4;
  case AvDryWet: return 5;case AvMix: return 6;case AvTime: return 7;case AvRepeats: return 8;default: return -1;
  }
}
} // namespace amalthea
