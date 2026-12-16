// LYRA's values, recipes and draws (lyra.hpp, docs/LYRA.md).
#include "lyra.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
namespace amalthea {
namespace {
const char *gestureNames[LyraGestures] = {"REST", "STROKE", "TAP", "ROLL", "SWELL", "SLIDE", "CHORD", "GRAZE"};
const char *pairNames[LyraPairs] = {"12", "34", "56", "78"};
const char *syncNames[LyraSyncs] = {"4 BARS", "2 BARS", "1 BAR", "1/2 D", "1/2", "1/4 D", "1/4", "1/8 D", "1/4 T", "1/8", "1/8 T", "1/16", "1/16 T", "1/32"};
constexpr double syncBars[LyraSyncs] = {4, 2, 1, .75, .5, .375, .25, .1875, 1. / 6, .125, 1. / 12, .0625, 1. / 24, .03125};
const char *noteNames[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
int syncStep(float v) { return std::clamp(int(v * (LyraSyncs - .001f)), 0, LyraSyncs - 1); }
std::string number(const char *f, double x) { char b[32];std::snprintf(b, sizeof b, f, x);return b; }
float clamp01(float v) { return std::clamp(v, 0.f, 1.f); }
struct Rng { uint32_t s;explicit Rng(uint32_t seed) : s(seed ? seed : 1) { for (int i = 0; i < 4; ++i) next(); }
             uint32_t next() { s ^= s << 13;s ^= s >> 17;s ^= s << 5;return s; }float u() { return float(next() >> 8) / 16777216.f; }int pick(int n) { return int(next() % uint32_t(std::max(1, n))); } };

struct Recipe { int family;const char *name;float v[LyraValues]; };
#include "lyra_recipes.inc"
constexpr int Families = int(sizeof familyNames / sizeof *familyNames);
constexpr int Count = int(sizeof recipes / sizeof *recipes);
static_assert(Count > 0, "LYRA has recipes");

int handOf(int value) { return value >= LvHand && value < LvTune ? (value - LvHand) / LyraHandValues : -1; }
int pairOf(int value) { return value >= LvPair && value < LvPitch ? (value - LvPair) / LyraPairValues : -1; }
// A knob a draw may move: continuous, not RATE (it means nothing without its SYNC), VOLUME (the recipe's level) or INPUT
// (the track's). TUNE moves less: its knob is the instrument's intonation.
bool knob(int v) { return lyraSteps(v) == 0 && v != LvInput && v != LvVolume && !(handOf(v) >= 0 && (v - LvHand) % LyraHandValues == LhRate); }
void nudge(LyraPatch &p, Rng &r, float by) {
  for (int k = 0; k < LyraValues; ++k)
    if (knob(k)) { auto &x = p.v[size_t(k)];x = clamp01(x + (r.u() * 2 - 1) * by * (k >= LvTune && k < LvPair ? .2f : 1.f)); }
}
} // namespace

// TUNE: a multi-turn knob over seven octaves ("from tens to thousands of hertz"). Voices 3 to 6 from 40 Hz, 1 and 2 an
// octave lower, 7 and 8 an octave higher. PITCH moves a side's four together: its normal place is near the top (.85,
// the notes as tuned); below it they fall over three octaves (into clicks and pulses), above it they rise half of one.
float lyraVoiceHz(int voice, float tune, float pitch) {
  const float base = voice < 2 ? 20.f : voice < 6 ? 40.f : 80.f;
  return base * std::exp2(7 * clamp01(tune) + 4 * (clamp01(pitch) - .85f));
}
float lyraLfoHz(float v) { return .03f * std::pow(2000.f, clamp01(v)); }
float lyraDelaySeconds(float v) { return .005f * std::pow(240.f, clamp01(v)); }
float lyraRateHz(float v) { return .05f * std::pow(240.f, clamp01(v)); }
double lyraSyncBars(float v) { return syncBars[syncStep(v)]; }

int lyraSteps(int value) {
  if (const int h = handOf(value); h >= 0) {
    switch ((value - LvHand) % LyraHandValues) { case LhPlate: return LyraVoices + 1;case LhReach: return LyraFingers;case LhGesture: return LyraGestures;case LhSync: return 2;default: return 0; }
  }
  if (const int p = pairOf(value); p >= 0) {
    switch ((value - LvPair) % LyraPairValues) { case LpSource: return LyraSources;case LpFast: return 2;default: return 0; }
  }
  switch (value) {
  case LvStructure: case LvTotalFb: case LvVibrato: case LvAndOr: case LvLink: case LvSelf: case LvWave: case LvKey: return 2;
  default: return 0;
  }
}
const char *lyraGestureName(int g) { return gestureNames[std::clamp(g, 0, LyraGestures - 1)]; }

std::string lyraValueName(int value) {
  if (const int h = handOf(value); h >= 0) {
    static const char *n[LyraHandValues] = {"PLATE", "REACH", "GESTURE", "PRESSURE", "PLACE", "RATE", "SYNC", "CHANCE"};
    return n[(value - LvHand) % LyraHandValues];
  }
  if (value >= LvTune && value < LvPair) return "TUNE " + std::to_string(value - LvTune + 1);
  if (const int p = pairOf(value); p >= 0) {
    static const char *n[LyraPairValues] = {"MOD ", "SHARP ", "FM ", "FAST "};
    return n[(value - LvPair) % LyraPairValues] + std::string(pairNames[p]);
  }
  switch (value) {
  case LvPitch: return "PITCH 1234";
  case LvPitch + 1: return "PITCH 5678";
  case LvHold: return "HOLD 1234";
  case LvHold + 1: return "HOLD 5678";
  case LvStructure: return "34>56 78>12";
  case LvTotalFb: return "TOTAL FB";
  case LvVibrato: return "VIBRATO";
  case LvFreqA: return "FREQ A";
  case LvFreqB: return "FREQ B";
  case LvAndOr: return "AND/OR";
  case LvLink: return "LINK";
  case LvTime1: return "TIME 1";
  case LvTime2: return "TIME 2";
  case LvMod1: return "MOD 1";
  case LvMod2: return "MOD 2";
  case LvSelf: return "SELF/LFO";
  case LvWave: return "WAVE";
  case LvFeedback: return "FB";
  case LvDelayMix: return "MIX";
  case LvDrive: return "DRIVE";
  case LvDistMix: return "MIX";
  case LvVolume: return "VOLUME";
  case LvSkin: return "SKIN";
  case LvKey: return "KEY";
  case LvInput: return "INPUT";
  default: return "";
  }
}
std::string lyraValueText(const LyraPatch &p, int value) {
  if (value < 0 || value >= LyraValues) return "";
  const float v = p.v[size_t(value)];
  const std::string percent = std::to_string(int(std::lround(v * 100))) + "%";
  auto hz = [](float f) { return f >= 1000 ? number("%.2f KHZ", f / 1000) : f >= 10 ? number("%.0f HZ", f) : f >= 1 ? number("%.1f HZ", f) : number("%.2f HZ", f); };
  if (const int h = handOf(value); h >= 0) {
    switch ((value - LvHand) % LyraHandValues) {
    case LhPlate: { const int s = p.choice(value);return s ? "PLATE " + std::to_string(s) : "LIFTED"; }
    case LhReach: { const int n = p.choice(value) + 1;return std::to_string(n) + (n == 1 ? " FINGER" : " FINGERS"); }
    case LhGesture: return gestureNames[std::clamp(p.choice(value), 0, LyraGestures - 1)];
    case LhSync: return p.choice(value) ? "ON" : "OFF";
    case LhRate: { if (p.choice(lyraHand(h, LhSync))) return syncNames[syncStep(v)];return hz(lyraRateHz(v)); }
    case LhPlace: return v < .3f ? "UPPER " + percent : v > .7f ? "LOWER " + percent : "ACROSS " + percent;
    default: return percent;
    }
  }
  if (value >= LvTune && value < LvPair) {   // its pitch with its side's PITCH: the hertz, the nearest note and how far off
    const int k = value - LvTune;
    const float f = lyraVoiceHz(k, v, p.v[size_t(LvPitch + k / 4)]);
    const float m = 69 + 12 * std::log2(f / 440);const int n = int(std::lround(m)), cents = int(std::lround((m - float(n)) * 100));
    std::string note = n >= 0 && n < 140 ? std::string(noteNames[n % 12]) + std::to_string(n / 12 - 1) : "";
    if (cents) note += number(" %+.0f", cents);
    return hz(f) + "  " + note;
  }
  if (const int pr = pairOf(value); pr >= 0) {
    switch ((value - LvPair) % LyraPairValues) {
    case LpSource: {   // up the partner pair (the 34>56 78>12 switch moves two of them), down the LFO or the output
      static const int partner[2][LyraPairs] = {{1, 0, 3, 2}, {3, 0, 1, 2}};
      const int s = p.choice(value);
      if (s == LsVoices) return std::string("FROM ") + pairNames[partner[p.choice(LvStructure)][pr]];
      if (s == LsLfo) return p.choice(LvTotalFb) ? "FROM OUTPUT" : "FROM LFO";
      return "OFF";
    }
    case LpFast: return p.choice(value) ? "FAST" : "SLOW";
    default: return percent;
    }
  }
  switch (value) {
  case LvPitch: case LvPitch + 1: { const float st = 48 * (v - .85f);return number(std::fabs(st) < .05f ? "%.0f ST" : "%+.1f ST", st); }
  case LvStructure: return p.choice(value) ? "ONE LOOP" : "TWO LOOPS";
  case LvTotalFb: case LvVibrato: case LvLink: return p.choice(value) ? "ON" : "OFF";
  case LvAndOr: return p.choice(value) ? "AND" : "OR";
  case LvFreqA: case LvFreqB: return hz(lyraLfoHz(v));
  case LvTime1: case LvTime2: { const float s = lyraDelaySeconds(v);return s < 1 ? number("%.0f MS", s * 1000) : number("%.2f S", s); }
  case LvSelf: return p.choice(value) ? "SELF" : "LFO";
  case LvWave: return p.choice(value) ? "SQUARE" : "TRIANGLE";
  case LvSkin: return v < .3f ? "DRY " + percent : v > .7f ? "DAMP " + percent : percent;
  case LvKey: return p.choice(value) ? "IN KEY" : "FREE";
  default: return percent;
  }
}
float lyraBar(const LyraPatch &p, int value) { const int n = lyraSteps(value);return n > 1 ? float(p.choice(value)) / float(n - 1) : p.v[size_t(value)]; }
// A hand that taps, strokes, rolls, slides, plays chords or grazes plays its pairs FAST, as a player switches them: on
// SLOW a voice rings ten seconds after the finger leaves, and every such touch runs into one long note. A hand resting
// or swelling leaves its pairs as they are. (Only when the hand is played otherwise: SWITCHES can put them back.)
namespace {
bool rhythmic(int g) { return g != LgRest && g != LgSwell; }
float handHold(const LyraPatch &p, int plate) { return p.v[size_t(LvHold + (plate >= 4))]; }
void fastUnder(LyraPatch &p, int h) {
  const int plate = p.plate(h), reach = p.choice(lyraHand(h, LhReach)) + 1;
  if (plate < 0 || !rhythmic(p.choice(lyraHand(h, LhGesture)))) return;
  const int first = std::clamp(plate, 0, LyraVoices - reach);
  for (int q = first / 2; q <= (first + reach - 1) / 2; ++q) p.v[size_t(lyraPair(q, LpFast))] = 1;
}
}
void lyraStep(LyraPatch &p, int value, int dir, bool coarse) {
  if (value < 0 || value >= LyraValues) return;
  float &v = p.v[size_t(value)];
  if (const int n = lyraSteps(value)) {
    v = float((p.choice(value) + dir + n) % n);
    if (const int h = handOf(value); h >= 0) { const int k = (value - LvHand) % LyraHandValues;if (k == LhGesture || k == LhPlate || k == LhReach) fastUnder(p, h); }
    return;
  }
  if (const int h = handOf(value); h >= 0 && (value - LvHand) % LyraHandValues == LhRate && p.choice(lyraHand(h, LhSync))) {
    v = (float(std::clamp(syncStep(v) + dir, 0, LyraSyncs - 1)) + .5f) / LyraSyncs;return;
  }
  if (value >= LvTune && value < LvPair) {   // TUNE: a quarter tone, SHIFT a fifth (IN KEY: a semitone, SHIFT an octave)
    const float st = p.choice(LvKey) ? (coarse ? 12.f : 1.f) : (coarse ? 7.f : .5f);
    v = clamp01(v + float(dir) * st / 84);return;
  }
  v = std::clamp(std::round((v + float(dir) * (coarse ? .1f : .01f)) * 100) / 100, 0.f, 1.f);
}

const char *lyraPanelName(int panel) {
  static const char *n[LyraPanels] = {"HAND 1", "HAND 2", "VOICES 1234", "SWITCHES 1234", "VOICES 5678", "SWITCHES 5678", "HYPER LFO", "MOD DELAY", "DISTORTION"};
  return n[std::clamp(panel, 0, LyraPanels - 1)];
}
int lyraPanelCells(int panel, int *list) {
  int n = 0;
  switch (panel) {
  case LyHand1: case LyHand2: for (int k = 0; k < LyraHandValues; ++k) list[n++] = lyraHand(panel, k);break;
  case LyVoicesL: case LyVoicesR: {
    const int side = panel == LyVoicesR;
    for (int k = 0; k < 4; ++k) list[n++] = LvTune + side * 4 + k;
    for (int q = 0; q < 2; ++q) { list[n++] = lyraPair(side * 2 + q, LpMod);list[n++] = lyraPair(side * 2 + q, LpSharp); }
    break;
  }
  case LyPairsL: case LyPairsR: {
    const int side = panel == LyPairsR;
    for (int q = 0; q < 2; ++q) list[n++] = lyraPair(side * 2 + q, LpSource);
    for (int q = 0; q < 2; ++q) list[n++] = lyraPair(side * 2 + q, LpFast);
    list[n++] = LvPitch + side;list[n++] = LvHold + side;
    break;
  }
  case LyLfo: for (int v : {LvFreqA, LvFreqB, LvAndOr, LvLink, LvStructure, LvTotalFb, LvVibrato, LvKey}) list[n++] = v;break;
  case LyDelay: for (int v = LvTime1; v <= LvDelayMix; ++v) list[n++] = v;break;
  default: for (int v : {LvDrive, LvDistMix, LvVolume, LvSkin, LvInput}) list[n++] = v;break;
  }
  return n;
}
int lyraPanelOf(int value) {
  for (int p = 0; p < LyraPanels; ++p) { int list[LyraMaxCells];const int n = lyraPanelCells(p, list);for (int i = 0; i < n; ++i) if (list[i] == value) return p; }
  return 0;
}

void lyraDefaults(LyraPatch &p) {
  p = LyraPatch{};
  // the manual's first step, THE ORGAN: the sources off, HOLD at zero, PITCH near the top, the delay's MOD at zero, TIME
  // between 11 and 3 o'clock, FB below the middle, its MIX below 2 o'clock, the distortion's mix at zero
  p.v[size_t(lyraHand(0, LhPlate))] = 1;p.v[size_t(lyraHand(1, LhPlate))] = 5;
  for (int h = 0; h < LyraHands; ++h) {
    p.v[size_t(lyraHand(h, LhReach))] = 3;p.v[size_t(lyraHand(h, LhGesture))] = LgRoll;
    p.v[size_t(lyraHand(h, LhPressure))] = .7f;p.v[size_t(lyraHand(h, LhPlace))] = .5f;p.v[size_t(lyraHand(h, LhRate))] = .35f + .1f * float(h);
    p.v[size_t(lyraHand(h, LhChance))] = .85f;
  }
  static const float semis[LyraVoices] = {12, 19, 12, 16, 19, 24, 16, 19};   // C, G / C, E / G, C / E, G (from 65 Hz)
  for (int k = 0; k < LyraVoices; ++k) {
    const float base = k < 2 ? 20.f : k < 6 ? 40.f : 80.f;
    p.v[size_t(LvTune + k)] = clamp01(std::log2(65.4f * std::exp2(semis[k] / 12) / base) / 7);
  }
  for (int q = 0; q < LyraPairs; ++q) { p.v[size_t(lyraPair(q, LpMod))] = .3f;p.v[size_t(lyraPair(q, LpSharp))] = .25f;p.v[size_t(lyraPair(q, LpSource))] = LsOff; }
  p.v[LvPitch] = p.v[LvPitch + 1] = .85f;
  p.v[LvFreqA] = .35f;p.v[LvFreqB] = .45f;
  p.v[LvTime1] = .55f;p.v[LvTime2] = .68f;p.v[LvFeedback] = .3f;p.v[LvDelayMix] = .4f;
  p.v[LvDrive] = .3f;p.v[LvVolume] = .4f;p.v[LvSkin] = .5f;p.v[LvInput] = .5f;
}
void lyraCheck(LyraPatch &p) {
  LyraPatch d;lyraDefaults(d);
  for (int k = 0; k < LyraValues; ++k) {
    auto &v = p.v[size_t(k)];const int n = lyraSteps(k);
    if (!std::isfinite(v)) v = d.v[size_t(k)];
    v = n ? float(std::clamp(int(std::lround(v)), 0, n - 1)) : clamp01(v);
  }
  if (p.recipe < -1 || p.recipe >= Count) p.recipe = -1;
}

int lyraRecipes() { return Count; }
void lyraRecipe(LyraPatch &p, int k) {
  k = std::clamp(k, 0, Count - 1);
  std::copy(std::begin(recipes[k].v), std::end(recipes[k].v), p.v.begin());
  p.recipe = int16_t(k);lyraCheck(p);
}
std::string lyraRecipeName(int k) { return k < 0 || k >= Count ? "LYRA" : std::string(familyNames[recipes[k].family]) + " / " + recipes[k].name; }
int lyraFamilies() { return Families; }
const char *lyraFamilyName(int f) { return f >= 0 && f < Families ? familyNames[f] : ""; }
int lyraFamilyOf(const LyraPatch &p) { return p.recipe >= 0 && p.recipe < Count ? recipes[p.recipe].family : -1; }
int lyraFamilyNext(int family, int dir) {
  for (int i = 1; i <= Families; ++i) {
    const int f = ((family + dir * i) % Families + Families) % Families;
    for (const auto &r : recipes) if (r.family == f) return f;
  }
  return family;
}

void lyraDraw(LyraPatch &p, int family, uint32_t seed, float move) {
  Rng r(seed ^ 0x3c6ef372u);
  int list[Count], n = 0;
  for (int k = 0; k < Count; ++k) if (family < 0 || recipes[k].family == family) list[n++] = k;
  if (!n) { family = -1;for (int k = 0; k < Count; ++k) list[n++] = k; }
  if (family < 0) {   // a family first, so a large one is not drawn more
    int g = r.pick(Families);
    for (int i = 0; i < Families; ++i, g = (g + 1) % Families) if (std::any_of(list, list + n, [&](int k) { return recipes[k].family == g; })) break;
    n = int(std::remove_if(list, list + n, [&](int k) { return recipes[k].family != g; }) - list);
  }
  const float input = p.v[LvInput];const bool kept = p.recipe >= 0 || p.v != LyraPatch{}.v;
  int k = list[r.pick(n)];
  if (n > 1 && k == p.recipe) k = list[(int(std::find(list, list + n, k) - list) + 1) % n];   // (another than the one there)
  lyraRecipe(p, k);
  nudge(p, r, move);
  if (kept) p.v[LvInput] = input;   // (INPUT is the track's, as the performer set it)
  lyraCheck(p);
}
// A variation: the same instrument played otherwise, or retuned on one side, now and then another of the family; a sharp
// one is another of the family.
void lyraVary(LyraPatch &p, uint32_t seed, float amount) {
  Rng r(seed ^ 0x9e3779b9u);
  const float input = p.v[LvInput];
  if (p.recipe < 0) nudge(p, r, .02f + .12f * amount);
  else if (r.u() < amount * .7f) lyraDraw(p, lyraFamilyOf(p), seed, LyraMove);
  else {
    const float u = r.u();
    if (u < .35f) {                                                           // a hand plays as another of the family's (a lifted one too)
      const int h = r.pick(2);LyraPatch to = p;lyraDraw(to, lyraFamilyOf(p), seed, LyraMove);
      const int from = r.pick(LyraHands);
      for (int k = 0; k < LyraHandValues; ++k) p.v[size_t(lyraHand(h, k))] = to.v[size_t(lyraHand(from, k))];
      if (p.plate(0) < 0 && p.plate(1) < 0 && p.v[LvHold] < .4f && p.v[LvHold + 1] < .4f) p.v[size_t(lyraHand(h, LhPlate))] = float(1 + r.pick(LyraVoices));
    }
    else if (u < .55f) lyraDrawPart(p, r.pick(2) ? LyVoicesR : LyVoicesL, seed);   // a side retuned
    else if (u < .7f) lyraDrawPart(p, LyDelay, seed);                       // the delay another way
    nudge(p, r, .02f + .1f * amount);
  }
  p.v[LvInput] = input;
  lyraCheck(p);
}
// X held on a hand: it plays otherwise, as clearly as a player's hand moving to other sensors and another way of
// touching them. The hands of the family's other recipes are its candidates (a lifted one is never taken: a hand that
// lands on nothing changes nothing), then one of its own from the family's gestures; the one furthest from how the hand
// plays now is kept, away from a side HOLD already drones. The pairs under it are switched as its gesture needs: a
// rhythmic touch on a SLOW pair rings into one long note (its release is ten seconds), so those go FAST, as a player
// would switch them; resting and swelling hands are left as the recipe had them.
void lyraDrawPart(LyraPatch &p, int panel, uint32_t seed) {
  Rng r(seed ^ 0x7f4a7c15u);
  if (panel == LyHand1 || panel == LyHand2) {
    const int h = panel;
    float was[LyraHandValues];for (int k = 0; k < LyraHandValues; ++k) was[k] = p.v[size_t(lyraHand(h, k))];
    const int family = lyraFamilyOf(p);
    struct Cand { float v[LyraHandValues];float score; };
    Cand best{};best.score = -1e9f;
    // the family's gestures (those its recipes play), to make a hand of its own from
    bool seen[LyraGestures]{};
    for (const auto &rc : recipes) if (family < 0 || rc.family == family)
      for (int g = 0; g < LyraHands; ++g) if (rc.v[lyraHand(g, LhPlate)] >= .5f) seen[std::clamp(int(rc.v[lyraHand(g, LhGesture)] + .5f), 0, LyraGestures - 1)] = true;
    int gestures[LyraGestures], ng = 0;for (int g = 0; g < LyraGestures; ++g) if (seen[g]) gestures[ng++] = g;
    if (ng < 3) { ng = 0;for (int g = 0; g < LyraGestures; ++g) gestures[ng++] = g; }
    auto consider = [&](const float *v) {
      Cand c{};std::copy(v, v + LyraHandValues, c.v);
      const int plate = int(c.v[LhPlate] + .5f) - 1, wasPlate = int(was[LhPlate] + .5f) - 1;
      if (plate < 0) return;
      const int g = int(c.v[LhGesture] + .5f), wg = int(was[LhGesture] + .5f);
      float score = wasPlate < 0 ? 2.f : std::fabs(float(plate - wasPlate)) * .45f;
      score += g != wg ? 1.2f : 0.f;
      score += std::fabs(c.v[LhReach] - was[LhReach]) * .3f + std::fabs(c.v[LhPressure] - was[LhPressure]) * 1.2f;
      score += c.v[LhSync] != was[LhSync] ? .2f : std::fabs(c.v[LhRate] - was[LhRate]) * 2.f;
      score -= std::max(0.f, handHold(p, plate) - .45f) * 4;   // (under a high HOLD a touch adds little)
      if (const int o = p.plate(1 - h); o >= 0) {   // (nor on sensors the other hand already plays)
        const int oreach = p.choice(lyraHand(1 - h, LhReach)) + 1, ofirst = std::clamp(o, 0, LyraVoices - oreach);
        const int reach = int(c.v[LhReach] + .5f) + 1, first = std::clamp(plate, 0, LyraVoices - reach);
        score -= .6f * float(std::max(0, std::min(first + reach, ofirst + oreach) - std::max(first, ofirst)));
      }
      score += r.u() * .4f;
      c.score = score;if (score > best.score) best = c;
    };
    for (int i = 0; i < 6; ++i) {
      LyraPatch to = p;lyraDraw(to, family, seed + uint32_t(i) * 0x9e3779b9u, LyraMove);
      for (int g = 0; g < LyraHands; ++g) { float v[LyraHandValues];for (int k = 0; k < LyraHandValues; ++k) v[k] = to.v[size_t(lyraHand(g, k))];consider(v); }
    }
    for (int i = 0; i < 4; ++i) {   // hands of its own, from the family's gestures
      float v[LyraHandValues];
      const int reach = 1 + r.pick(4);
      v[LhPlate] = float(1 + r.pick(LyraVoices - reach + 1));v[LhReach] = float(reach - 1);
      v[LhGesture] = float(gestures[r.pick(ng)]);
      v[LhPressure] = .55f + .4f * r.u();v[LhPlace] = .3f + .4f * r.u();
      v[LhRate] = .2f + .45f * r.u();v[LhSync] = 0;v[LhChance] = .6f + .35f * r.u();
      consider(v);
    }
    if (best.score > -1e8f) {
      for (int k = 0; k < LyraHandValues; ++k) p.v[size_t(lyraHand(h, k))] = best.v[k];
      fastUnder(p, h);
      // a HOLD droning the side it lands on is turned down, so the touch is heard (a player does it, hand on the sensors)
      float &hold = p.v[size_t(LvHold + (p.plate(h) >= 4))];
      if (hold > .55f) hold = .25f + .1f * r.u();
    }
  } else {
    LyraPatch to = p;lyraDraw(to, lyraFamilyOf(p), seed, LyraMove);
    int list[LyraMaxCells];const int n = lyraPanelCells(panel, list);
    for (int i = 0; i < n; ++i) if (list[i] != LvInput && list[i] != LvVolume) p.v[size_t(list[i])] = to.v[size_t(list[i])];
  }
  lyraCheck(p);
}

const char *lyraMacroName(int m) {
  static const char *n[LyraMacros] = {"PRESSURE", "RATE", "MOD", "SHARP", "PITCH", "HOLD", "TIME", "FB", "DRIVE"};
  return m >= 0 && m < LyraMacros ? n[m] : "";
}
int lyraMacroOf(int value) {
  if (const int h = handOf(value); h >= 0) {
    switch ((value - LvHand) % LyraHandValues) { case LhPressure: return 0;case LhRate: return 1;default: return -1; }
  }
  if (const int p = pairOf(value); p >= 0) {
    switch ((value - LvPair) % LyraPairValues) { case LpMod: return 2;case LpSharp: return 3;default: return -1; }
  }
  switch (value) {
  case LvPitch: case LvPitch + 1: return 4;
  case LvHold: case LvHold + 1: return 5;
  case LvTime1: case LvTime2: return 6;
  case LvFeedback: return 7;
  case LvDrive: return 8;
  default: return -1;
  }
}
} // namespace amalthea
