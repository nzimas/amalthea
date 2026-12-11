// ATOMSMASH (atomsmash.hpp, docs/ATOMSMASH.md): one generator of GlitchScaper, rebuilt from what its behaviour and its
// tables showed. Per sample, at 44.1 kHz (GlitchScaper's engine rate): the sequencer (two Euclidean layers on the
// shared beat, five envelopes), the source (TONE's twelve stepped waves, NOISE's twelve loops, LOOP, STREAM), the
// glitch (a 4096-sample ring read through bit masks), the comb, the filter (two sections, the second all-pole), a
// 50 Hz high-pass, the gate; then the phaser, the chorus, LEVEL, the limiter, PAN. Echo and reverb are not here.
#include "atomsmash.hpp"
#include <algorithm>
#include <cmath>
#include <complex>
#include <cstring>
#include <mutex>
#include <vector>
namespace amalthea {
namespace {
constexpr float Sr = float(AtomRate);
constexpr double Pi = 3.14159265358979323846;
// GlitchScaper rounds half away from zero wherever a value becomes a count.
inline int rha(double x) { return x < 0 ? -int(std::floor(-x + .5)) : int(std::floor(x + .5)); }
// A stored value (0 .. 127) as GlitchScaper reads it: 64 is exactly the middle.
inline float unit(int n) { return n <= 0 ? 0.f : n == 64 ? .5f : n >= 127 ? 1.f : float(n) / 127.f; }
inline int store(double x) {   // and back
  if (!(x == x)) return 127;
  if (x <= 0) return 0;
  if (x > .4995 && x < .5075) return 64;
  return x < 1 ? int(x * 127) : 127;
}

// ---------------------------------------------------------------------------------------------- the patch
const char *const ValueNames[AtomValues] = {
  "MUTE", "LEVEL", "PAN", "PLAY", "BEATS", "STEPS", "PULSES", "SHIFT", "OVER", "O-PULSES", "O-SHIFT", "AUTOSHIFT",
  "SOURCE", "TYPE", "FREQ", "RANGE", "MOD", "GLITCH", "COMB", "FILTER", "RANGE", "RESONANCE",
  "ECHO", "ECHO TIME", "SPACE", "REFLECTIONS", "PHASER", "CHORUS",
  "GATE", "GATE", "PITCH", "PITCH", "GLITCH", "GLITCH", "COMB", "COMB", "FILTER", "FILTER"};
int choices(int value) {
  switch (value) {
  case AvMute: return 2;
  case AvPlay: return AtpLock;   // SEQUENCE, EVERY STEP (LOCKED, silence, is out of reach)
  case AvAutoshift: return 8;
  case AvSource: return AtomSources;
  case AvType: return 12;
  case AvRange: return 5;
  case AvGlitch: return 7;
  case AvComb: case AvFilter: return 4;
  case AvFilterRange: case AvResonance: return 3;
  case AvEchoTime: return 15;
  case AvPhaser: return 8;
  case AvChorus: return 5;
  case AvGateShape: case AvPitchShape: case AvGlitchShape: case AvCombShape: case AvFilterShape: return AtomShapes;
  default: return 0;
  }
}
// The counts the sequencer reads from the patch.
struct Counts { int beats, steps, pulses, shift, over, overPulses, overShift, mode, play; };
Counts counts(const std::array<uint8_t, AtomValues> &v) {
  Counts c;
  c.beats = v[AvBeats] / 2 + 1;
  c.steps = v[AvSteps] / 2 + 1;
  c.pulses = rha(double(unit(v[AvPulses])) * (c.steps - 1)) + 1;
  c.shift = rha(double(unit(v[AvShift]) - .5f) * (c.steps - 1));
  c.over = rha(double(unit(v[AvOver])) * 15) + 1;
  c.overPulses = rha(double(unit(v[AvOverPulses])) * (c.over - 1)) + 1;
  c.overShift = rha(double(unit(v[AvOverShift]) - .5f) * (c.over - 1));
  c.mode = std::min<int>(v[AvAutoshift], 7);
  c.play = std::min<int>(v[AvPlay], 2);
  return c;
}
int counted(const AtomPatch &p, int value) {
  const Counts c = counts(p.v);
  switch (value) {
  case AvBeats: return c.beats;
  case AvSteps: return c.steps;
  case AvPulses: return c.pulses;
  case AvShift: return c.shift;
  case AvOver: return c.over;
  case AvOverPulses: return c.overPulses;
  case AvOverShift: return c.overShift;
  default: return -1000;
  }
}
const float RangeLow[5] = {65.4064f, 130.813f, 261.626f, 523.251f, 1046.05f};
const float RangeHigh[5] = {130.813f, 261.626f, 523.251f, 1046.05f, 2093.f};
const float Speeds[6] = {.25f, .5f, 1, 2, 4, 6};
const char *const EchoTimes[15] = {"1/32T", "1/64D", "1/32", "1/16T", "1/32D", "1/16", "1/8T", "1/16D", "1/8", "1/4T", "1/8D", "1/4", "1/2T", "1/4D", "1/2"};
} // namespace

int atomSteps(int value) { return choices(value); }
const char *atomValueName(int value) { return value >= 0 && value < AtomValues ? ValueNames[value] : ""; }
bool atomCentred(int value) { return value == AvLevel || value == AvPan || value == AvShift || value == AvOverShift; }
const char *atomSourceName(int s) { static const char *n[] = {"TONE", "NOISE", "LOOP", "STREAM"}; return n[std::clamp(s, 0, 3)]; }
const char *atomShapeName(int s) {
  static const char *n[AtomShapes] = {"PEAK", "RISE / DROP", "SWELL / FALL", "OPEN / SHUT", "SHUT / OPEN", "HOLD / DROP",
                                      "SWELL / HOLD", "HOLD / FALL", "RISE / HOLD", "TWO STEPS", "THREE STEPS", "FOUR STEPS"};
  return n[std::clamp(s, 0, AtomShapes - 1)];
}
std::string atomValueText(const AtomPatch &p, int value) {
  if (value < 0 || value >= AtomValues) return "";
  const int n = p.v[size_t(value)];
  char b[32];
  switch (value) {
  case AvMute: return n ? "MUTED" : "ON";
  case AvLevel: std::snprintf(b, sizeof b, "%+.0f", (unit(n) * 2 - 1) * 100); return b;
  case AvPan: { const float x = unit(n) * 2 - 1; if (std::fabs(x) < .005f) return "C"; std::snprintf(b, sizeof b, "%.0f%c", std::fabs(x) * 100, x < 0 ? 'L' : 'R'); return b; }
  case AvPlay: { static const char *m[] = {"SEQUENCE", "EVERY STEP", "LOCKED"}; return m[std::min(n, 2)]; }
  case AvBeats: case AvSteps: case AvPulses: case AvOver: case AvOverPulses: return std::to_string(counted(p, value));
  case AvShift: case AvOverShift: { const int s = counted(p, value); std::snprintf(b, sizeof b, s ? "%+d" : "0", s); return b; }
  case AvAutoshift: { static const char *m[] = {"OFF", "RIGHT", "SWAY", "MORE", "MORE / LESS", "MORE RIGHT", "SWAY MORE", "INVERT"}; return m[std::min(n, 7)]; }
  case AvSource: return atomSourceName(n);
  case AvType:
    if (p.v[AvSource] == AsrNoise) { static const char *m[] = {"WHITE", "PINK", "BROWN", "BLUE", "VIOLET", "GRAY", "GREEN", "CASSETTE", "CABLES", "CIRCUIT", "ENGINE", "RADIO"}; return m[std::min(n, 11)]; }
    if (p.v[AvSource] == AsrLoop) { std::snprintf(b, sizeof b, "%.1f S", (std::min(n, 11) + 1) * .5); return b; }
    if (p.v[AvSource] == AsrStream) return "-";
    std::snprintf(b, sizeof b, "W%02d", std::min(n, 11) + 1); return b;
  case AvFreq: {
    const int r = std::min<int>(p.v[AvRange], 4);
    if (p.v[AvSource] == AsrTone) { std::snprintf(b, sizeof b, "%.0f HZ", RangeLow[r] * std::pow(RangeHigh[r] / RangeLow[r], unit(n))); return b; }
    std::snprintf(b, sizeof b, "x%.2f", Speeds[r] + (Speeds[r + 1] - Speeds[r]) * unit(n)); return b;
  }
  case AvRange: std::snprintf(b, sizeof b, "%d", std::min(n, 4) + 1); return b;
  case AvGlitch: if (!n) return "OFF"; std::snprintf(b, sizeof b, "%d", std::min(n, 6)); return b;
  case AvComb: if (!n) return "OFF"; std::snprintf(b, sizeof b, "%d", std::min(n, 3)); return b;
  case AvFilter: { static const char *m[] = {"OFF", "LOW PASS", "HIGH PASS", "BAND PASS"}; return m[std::min(n, 3)]; }
  case AvFilterRange: case AvResonance: { static const char *m[] = {"LOW", "MID", "HIGH"}; return m[std::min(n, 2)]; }
  case AvEchoTime: return EchoTimes[std::min(n, 14)];
  case AvPhaser: if (!n) return "OFF"; std::snprintf(b, sizeof b, "%d", std::min(n, 7)); return b;
  case AvChorus: { static const char *m[] = {"OFF", "LOW", "MIDDLE", "HIGH", "OVER"}; return m[std::min(n, 4)]; }
  case AvGateShape: case AvPitchShape: case AvGlitchShape: case AvCombShape: case AvFilterShape: return atomShapeName(n);
  default: std::snprintf(b, sizeof b, "%.0f%%", unit(n) * 100); return b;
  }
}
float atomBar(const AtomPatch &p, int value) {
  if (value < 0 || value >= AtomValues) return 0;
  const int c = choices(value), n = p.v[size_t(value)];
  if (c > 1) return float(std::min(n, c - 1)) / float(c - 1);
  return unit(n);
}
void atomStep(AtomPatch &p, int value, int dir) {
  if (value < 0 || value >= AtomValues || !dir) return;
  auto &n = p.v[size_t(value)];
  const int c = choices(value);
  if (c > 1) { n = uint8_t(std::clamp(int(n) + dir, 0, c - 1)); return; }
  const int was = counted(p, value);
  if (was == -1000) { n = uint8_t(std::clamp(int(n) + dir * 2, 0, 127)); if (n != 64 && std::abs(int(n) - 64) < 2) n = 64; return; }
  // a count: the next value that counts differently (the shifts land on their centre)
  for (int x = int(n) + dir; x >= 0 && x <= 127; x += dir) {
    n = uint8_t(x);
    if (counted(p, value) != was) {
      if ((value == AvShift || value == AvOverShift) && counted(p, value) == 0) n = 64;
      return;
    }
  }
}
void atomCheck(AtomPatch &p) {
  if (p.v[AvPlay] >= AtpLock) p.v[AvPlay] = AtpSequence;   // (LOCKED is silence: never, by the owner's rule)
  p.v[AvMute] = 0;                                         // (a track is muted in the MIXER)
  for (int k = 0; k < AtomValues; ++k) {
    const int c = choices(k);
    p.v[size_t(k)] = uint8_t(std::min<int>(p.v[size_t(k)], c > 1 ? c - 1 : 127));
  }
  for (auto &o : p.option) o = uint8_t(std::min<int>(o, 2));
}
const char *atomOptionName(int o) { static const char *n[AtomOptions] = {"PULSES", "LENGTH", "COUNTS", "PITCH", "TONE", "EFFECTS"}; return n[std::clamp(o, 0, AtomOptions - 1)]; }
const char *atomOptionText(int o, int c) {
  static const char *n[AtomOptions][3] = {{"FREQUENT", "REGULAR", "RARE"}, {"SHORT", "MEDIUM", "LONG"}, {"POWER", "PRIME", "ALL"},
                                          {"LOW", "MIDDLE", "HIGH"}, {"SMOOTH", "ROUGH", "SCRATCHY"}, {"FLAT", "REPEAT", "SPACEY"}};
  return n[std::clamp(o, 0, AtomOptions - 1)][std::clamp(c, 0, 2)];
}
const char *atomMacroName(int m) {
  static const char *n[AtomMacros] = {"FREQ", "MOD", "GATE", "PITCH ENV", "GLITCH ENV", "COMB ENV", "FILTER ENV", "LEVEL", "PAN"};
  return m >= 0 && m < AtomMacros ? n[m] : "";
}
float atomDelaySend(const AtomPatch &p) { return unit(p.v[AvEcho]) * .8f; }
float atomReverbSend(const AtomPatch &p) { return std::clamp(.5f * unit(p.v[AvSpace]) + .5f * unit(p.v[AvReflections]), 0.f, 1.f); }

// ---------------------------------------------------------------------------------------------- the recipes
namespace {
struct Recipe { const char *name; int generator; uint8_t v[AtomValues]; };
const Recipe Recipes[] = {
#include "atomsmash_presets.inc"
};
constexpr int RecipeCount = int(sizeof Recipes / sizeof Recipes[0]);
} // namespace
int atomFactoryCount() { return RecipeCount; }
void atomFactory(AtomPatch &p, int raw) {
  raw = std::clamp(raw, 0, RecipeCount - 1);
  std::copy(Recipes[raw].v, Recipes[raw].v + AtomValues, p.v.begin());
  p.recipe = int16_t(raw);
  atomCheck(p);
}
std::string atomRecipeName(int raw) {
  if (raw < 0 || raw >= RecipeCount) return "ATOMSMASH";
  return std::string(Recipes[raw].name) + " / " + std::to_string(Recipes[raw].generator);
}
// The RECIPEs: the factory channels that play on their own (tools/atomsmash_curate.cpp heard each alone, a minute at
// two tempos: the nearly empty ones left out, the ones only ever a quiet layer of their preset raised to be heard).
namespace {
struct Kept { int raw, level; };
const Kept KeptList[] = {
#include "atomsmash_kept.inc"
};
constexpr int KeptCount = int(sizeof KeptList / sizeof KeptList[0]);
// A family: a factory preset's channels (CLASSIC BEATS 01 .. 12 one family).
std::string familyOfName(const char *name) {
  std::string f = name;
  if (f.rfind("CLASSIC BEATS", 0) == 0) f = "CLASSIC BEATS";
  return f;
}
struct Families {
  std::vector<std::string> name;std::vector<std::vector<int>> member;std::vector<int> ofRaw;std::vector<int> keptOfRaw;
  Families() {
    ofRaw.assign(size_t(RecipeCount), -1);keptOfRaw.assign(size_t(RecipeCount), -1);
    for (int k = 0; k < KeptCount; ++k) {
      const int raw = KeptList[k].raw;const std::string f = familyOfName(Recipes[raw].name);
      int at = int(std::find(name.begin(), name.end(), f) - name.begin());
      if (at == int(name.size())) { name.push_back(f); member.emplace_back(); }
      member[size_t(at)].push_back(k);keptOfRaw[size_t(raw)] = k;
    }
    for (int r = 0; r < RecipeCount; ++r) { const auto f = std::find(name.begin(), name.end(), familyOfName(Recipes[r].name)); ofRaw[size_t(r)] = f == name.end() ? -1 : int(f - name.begin()); }
  }
};
const Families &families() { static const Families f; return f; }
} // namespace
int atomRecipes() { return KeptCount; }
int atomRecipeRaw(int k) { return KeptList[std::clamp(k, 0, KeptCount - 1)].raw; }
int atomRecipeOf(int raw) { return raw >= 0 && raw < RecipeCount ? families().keptOfRaw[size_t(raw)] : -1; }
std::string atomRecipeTitle(int k) { return atomRecipeName(atomRecipeRaw(k)); }
void atomRecipe(AtomPatch &p, int k) {
  k = std::clamp(k, 0, KeptCount - 1);
  atomFactory(p, KeptList[k].raw);
  p.v[AvLevel] = uint8_t(KeptList[k].level);
}
int atomFamilies() { return int(families().name.size()); }
const char *atomFamilyName(int f) { const auto &F = families(); return f >= 0 && f < int(F.name.size()) ? F.name[size_t(f)].c_str() : "ATOMSMASH"; }
int atomFamilyOf(const AtomPatch &p) { return p.recipe >= 0 && p.recipe < RecipeCount ? families().ofRaw[size_t(p.recipe)] : -1; }
int atomFamilySize(int f) { const auto &F = families(); return f >= 0 && f < int(F.member.size()) ? int(F.member[size_t(f)].size()) : 0; }
int atomFamilyMember(int f, int i) { const auto &m = families().member[size_t(std::clamp(f, 0, atomFamilies() - 1))]; return m[size_t(((i % int(m.size())) + int(m.size())) % int(m.size()))]; }

// ---------------------------------------------------------------------------------------------- the envelopes
namespace {
inline float curve(float x) { return 1.111111f / (10 - 9 * x) - .1111111f; }
const uint16_t StepsA[6] = {0x1, 0x2, 0x10, 0x12, 0x20, 0x21};
const uint16_t StepsB[12] = {0x10, 0x12, 0x20, 0x21, 0x101, 0x102, 0x120, 0x121, 0x201, 0x202, 0x210, 0x212};
const uint16_t StepsC[24] = {0x101, 0x102, 0x120, 0x121, 0x201, 0x202, 0x210, 0x212, 0x1010, 0x1012, 0x1020, 0x1021,
                             0x1201, 0x1202, 0x1210, 0x1212, 0x2010, 0x2012, 0x2020, 0x2021, 0x2101, 0x2102, 0x2120, 0x2121};
inline float nibble(uint16_t w, int k) { return float(w >> (4 * k) & 15) * .5f; }
// e: the phase at which the last 5 ms of the step begin (the gates close there).
float shape(int t, float c, float p, float e) {
  switch (t) {
  case 9: return nibble(StepsA[std::clamp(rha(double(c) * 5), 0, 5)], std::min(1, int(p * 2)));
  case 10: return nibble(StepsB[std::clamp(rha(double(c) * 11), 0, 11)], std::min(2, int(p * 3.000003f)));
  case 11: return nibble(StepsC[std::clamp(rha(double(c) * 23), 0, 23)], std::min(3, int(p * 4)));
  default: break;
  }
  if (t < 0 || t > 8) return 0;
  const float cc = std::max(0.f, std::min(c, e));
  const float gate = p <= e ? 1.f : 0.f;
  if (p == cc) return 1;
  if (p < cc) {
    const float up = p / cc;
    switch (t) { case 0: case 1: case 8: return up; case 2: case 6: return curve(up); case 4: return 0; default: return 1; }
  }
  const float down = cc < 1 ? std::max(0.f, 1 - (p - cc) / (1 - cc)) : 0.f;
  switch (t) { case 0: case 2: case 7: return down; case 1: case 5: return curve(down); case 3: return 0; default: return gate; }
}
} // namespace
float atomShape(int s, float c, float p) { return shape(s, c, p, .995f); }

// ---------------------------------------------------------------------------------------------- MAKE
namespace {
struct Rng {
  uint32_t s;
  explicit Rng(uint32_t seed) : s(seed ? seed : 0x9e3779b9u) { for (int i = 0; i < 4; ++i) next(); }
  uint32_t next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
  float r() { return float(next() >> 8) * (1.f / 16777216.f); }
  int ri(int n) { return int(std::floor(double(r()) * n + .5)); }   // 0 .. n, the ends half as likely
  template <size_t N> int pick(const int (&l)[N]) { return l[ri(int(N) - 1)]; }
  int pick(const std::vector<int> &l) { return l[size_t(ri(int(l.size()) - 1))]; }
  float u(float a, float b) { return a + r() * (b - a); }
  float k(float a, float b) { return a + (b - a) * (1 - std::log10(10 - 9 * r())); }
  bool coin() { return r() >= .5f; }
};
std::vector<int> span(int a, int b) { std::vector<int> l; for (int x = a; x <= b; ++x) l.push_back(x); return l; }
uint64_t euclid(int n, int p, int s) {
  if (n < 1) return 0;
  p = std::clamp(p, 0, n);
  uint64_t m = 0;
  for (int k = 0; k < n; ++k) {
    const int i = (((k - s - 1) % n) + n) % n;
    if (((i + 1) * p) % n < p) m |= uint64_t(1) << k;
  }
  return m;
}
// How alike two layers are: 2 the same, 1 similar, 0 apart (GlitchScaper's test: alike steps over all steps).
int alike(int n, int pa, int sa, int pb, int sb) {
  if (pa == pb && std::fabs(double(pa) / n) < .34 && std::abs(sb) >= 2) return 0;
  if (pa == pb && sa == sb) return 2;
  const uint64_t a = euclid(n, pa, sa), b = euclid(n, pb, sb);
  int same = 0;
  for (int k = 0; k < n; ++k) same += (a >> k & 1) == (b >> k & 1);
  const double f = double(same) / n;
  return f >= .76 ? 2 : f > .5 ? 1 : 0;
}
const std::vector<int> BeatsLists[3][3] = {
  {{1, 2, 4}, {1, 2, 3, 4}, span(1, 4)},
  {{2, 4, 8}, {2, 3, 4, 5, 7, 8}, span(2, 8)},
  {{8, 16, 32}, {8, 11, 13, 16, 17, 19, 23, 29, 31, 32}, span(8, 32)}};
// the steps lists, by their reach: 2..4, 4..8, 8..16, 16..32, 32..64
const std::vector<int> StepsLists[5][3] = {
  {{2, 4}, {2, 3, 4}, span(2, 4)},
  {{4, 8}, {4, 5, 7, 8}, span(4, 8)},
  {{8, 16}, {8, 11, 13, 15, 16}, span(8, 16)},
  {{16, 32}, {16, 17, 19, 23, 29, 31, 32}, span(16, 32)},
  {{32, 64}, {32, 37, 41, 43, 47, 53, 59, 61, 64}, span(32, 64)}};
int stepsReach(int a, int b) { return std::clamp(2 + a - b, 0, 4); }   // FREQUENT LONG 2..4 .. RARE SHORT 32..64
} // namespace

void atomMakeSequence(AtomPatch &p, int mode, uint32_t seed, const AtomPatch *const *others, int count) {
  Rng g(seed);
  const int A = std::min<int>(p.option[AoRate], 2), B = std::min<int>(p.option[AoLength], 2), C = std::min<int>(p.option[AoCount], 2);
  static const float OverShiftAmp[3] = {.6f, .4f, 1.f};
  static const int OverLo[3] = {8, 4, 1}, OverHi[3] = {16, 8, 4};
  static const float OverFrac[3][2] = {{0, .33f}, {.25f, .66f}, {.5f, 1}};
  static const std::vector<int> Modes[3] = {{0, 3, 4, 5, 6}, {0, 1, 2, 3, 4}, {0, 1, 2, 7}};
  p.v[AvPlay] = AtpSequence;
  if (mode == AmMinimal) {
    const float os = OverShiftAmp[B] * (2 * g.r() - 1);
    p.v[AvOverShift] = uint8_t(store(.5 + os / 2));
    p.v[AvAutoshift] = uint8_t(g.pick(Modes[B]));
    return;
  }
  const bool random = mode == AmRandom;
  static const float PulseFrac[3][2] = {{.5f, 1}, {.25f, .66f}, {0, .33f}};
  static const float ShiftAmp[3][3] = {{.6f, .8f, 1}, {.5f, .7f, .9f}, {.4f, .6f, .8f}};
  // the others' first layers and second layers, counted
  std::vector<Counts> other;
  for (int k = 0; k < count; ++k) if (others && others[k]) other.push_back(counts(others[k]->v));
  int beats = 1, steps = 1, pidx = 0;float s = 0, amp = random ? 1.f : ShiftAmp[A][B];
  std::vector<int> flagged, similar;
  for (int attempt = 0; attempt < 50; ++attempt) {
    beats = random ? g.ri(63) + 1 : g.pick(BeatsLists[B][C]);
    steps = random ? g.ri(63) + 1 : g.pick(StepsLists[stepsReach(A, B)][C]);
    const float lo = random ? 0.f : PulseFrac[A][0], hi = random ? 1.f : PulseFrac[A][1];
    pidx = std::min(rha(double(lo + g.r() * (hi - lo)) * (steps - 1)), steps - 1);
    s = amp * (2 * g.r() - 1);
    flagged.clear(); similar.clear();
    const int shift = rha(double(s / 2) * (steps - 1));
    for (int k = 0; k < int(other.size()); ++k) {
      const auto &o = other[size_t(k)];
      if (o.beats != beats || o.steps != steps) continue;
      const int a = alike(steps, pidx + 1, shift, o.pulses, o.shift);
      if (a == 2) flagged.push_back(k); else if (a == 1) similar.push_back(k);
    }
    if (flagged.empty()) break;
    amp = std::min(1.f, amp + .1f);
  }
  const int lo = random ? 1 : OverLo[B], hi = random ? 16 : OverHi[B];
  const float flo = random ? 0.f : OverFrac[B][0], fhi = random ? 1.f : OverFrac[B][1];
  float oamp = random ? 1.f : OverShiftAmp[B];
  const auto &against = flagged.empty() ? similar : flagged;
  int over = 1, oidx = 0;float os = 0;
  for (int attempt = 0; attempt < 50; ++attempt) {
    over = rha(double(g.r()) * (hi - lo)) + lo;
    oidx = std::min(rha(double(flo + g.r() * (fhi - flo)) * (over - 1)), over - 1);
    os = oamp * (2 * g.r() - 1);
    if (against.empty() || flagged.empty()) break;
    const int oshift = rha(double(os / 2) * (over - 1));
    bool clash = false;
    for (int k : against) { const auto &o = other[size_t(k)]; if (o.over == over && alike(over, oidx + 1, oshift, o.overPulses, o.overShift) == 2) clash = true; }
    if (!clash) break;
    oamp = std::min(1.f, oamp + .1f);
  }
  p.v[AvBeats] = uint8_t(store((beats - 1) / 63.0));
  p.v[AvSteps] = uint8_t(store((steps - 1) / 63.0));
  p.v[AvPulses] = uint8_t(steps > 1 ? store(double(pidx) / (steps - 1)) : 127);
  p.v[AvShift] = uint8_t(store(.5 + s / 2));
  p.v[AvOver] = uint8_t(store((over - 1) / 15.0));
  p.v[AvOverPulses] = uint8_t(over > 1 ? store(double(oidx) / (over - 1)) : 127);
  p.v[AvOverShift] = uint8_t(store(.5 + os / 2));
  p.v[AvAutoshift] = uint8_t(random ? g.ri(7) : g.pick(Modes[B]));
  // (the stored values are read back by rounding: BEATS and STEPS are n / 2 + 1, so they land where drawn)
  // (the recipe stays: its family is what FUNC + X varies within)
}

void atomMakeTone(AtomPatch &p, int mode, uint32_t seed, double tempo) {
  Rng g(seed);
  auto &v = p.v;
  const auto end = [&] { if (v[AvPlay] == AtpLock) v[AvPlay] = AtpSequence; if (v[AvLevel] < 3) v[AvLevel] = 64; };
  const bool keepSource = v[AvSource] == AsrLoop || v[AvSource] == AsrStream;
  if (mode == AmRandom) {
    if (!keepSource) v[AvSource] = uint8_t(g.ri(1));
    v[AvType] = uint8_t(g.ri(11)); v[AvFreq] = uint8_t(store(g.r())); v[AvRange] = uint8_t(g.ri(4));
    for (int e = 0; e < AtomEnvelopes; ++e) { v[size_t(AvGateShape + 2 * e)] = uint8_t(g.ri(11)); v[size_t(AvGateAt + 2 * e)] = uint8_t(store(g.r())); }
    v[AvFreqMod] = uint8_t(store(g.r())); v[AvGlitch] = uint8_t(g.ri(6)); v[AvComb] = uint8_t(g.ri(3));
    v[AvFilter] = uint8_t(g.ri(3)); v[AvFilterRange] = uint8_t(g.ri(2)); v[AvResonance] = uint8_t(g.ri(2));
    v[AvEcho] = uint8_t(store(g.r())); v[AvEchoTime] = uint8_t(g.ri(14)); v[AvReflections] = uint8_t(store(g.r()));
    v[AvChorus] = uint8_t(g.ri(4)); v[AvPhaser] = uint8_t(g.ri(7));
    end();
    return;
  }
  const int P = std::min<int>(p.option[AoPitch], 2), T = std::min<int>(p.option[AoTone], 2), E = std::min<int>(p.option[AoEffects], 2);
  // the class of the second layer's step: under 0.1 s, under a second, longer
  const Counts c = counts(v);
  const double stepSec = c.beats * 60.0 / (std::max(1.0, tempo) * c.over);
  const int L = stepSec < .1 ? 0 : stepSec < 1 ? 1 : 2;
  const bool minimal = mode == AmMinimal;
  // SOURCE
  int source = v[AvSource];
  if (!keepSource && !minimal) { static const float pn[3] = {.1f, .25f, .4f}; source = g.r() < pn[L] ? AsrNoise : AsrTone; }
  // TYPE
  int type;
  if (source == AsrNoise) {
    static const std::vector<int> l[3] = {{0, 1, 3, 4, 6, 7, 8, 9, 10, 11}, span(0, 10), {2, 6, 7, 8, 9, 10, 11}};
    type = g.pick(l[P]);
  } else type = g.ri(11);
  // FREQ, RANGE
  float freq;
  if (minimal) freq = std::clamp(unit(v[AvFreq]) + g.u(-.1f, .1f), 0.f, 1.f);
  else freq = source == AsrNoise || P == 0 ? .4f * g.r() : P == 1 ? g.u(.2f, .8f) : g.u(.6f, 1);
  const int range = P == 0 ? g.ri(1) : P == 1 ? g.ri(2) + 1 : g.ri(1) + 3;
  // GATE
  static const std::vector<int> gateTypes[3][3] = {
    {{5, 6, 7, 8}, {0, 5, 6, 7, 8}, {1, 2, 5, 6}},
    {span(3, 8), span(3, 10), {1, 2, 3, 4, 5, 6, 9, 10, 11}},
    {span(3, 9), span(0, 11), {0, 1, 2, 3, 4, 5, 6, 9, 10, 11}}};
  const int gateType = g.pick(gateTypes[T][L]);
  float gateAt;
  if (gateType >= 9) gateAt = g.r();
  else {
    static const float lo[3][3] = {{.80f, .50f, .10f}, {.85f, .60f, .20f}, {.85f, .65f, .25f}}, hi[3][3] = {{.95f, .95f, .50f}, {.99f, .90f, .60f}, {.99f, .90f, .60f}};
    gateAt = L == 0 ? g.u(lo[T][L], hi[T][L]) : g.k(lo[T][L], hi[T][L]);
    static const float factor[2][3][2] = {{{.9f, .8f}, {.9f, .7f}, {.8f, .6f}}, {{.9f, .8f}, {.8f, .7f}, {.7f, .6f}}};
    if (P > 0) gateAt *= factor[T == 0 ? 0 : 1][L][P - 1];
    if (gateType == 2 || gateType == 4 || gateType == 6 || gateType == 8) gateAt = 1 - gateAt;
  }
  // MOD (how far the pitch envelope reaches)
  static const float modChance[3][3][3] = {
    {{.10f, 0, 0}, {.25f, .20f, .15f}, {.20f, .15f, .10f}},
    {{.20f, .15f, .10f}, {.35f, .30f, .25f}, {.30f, .25f, .20f}},
    {{.30f, .25f, .20f}, {.45f, .40f, .35f}, {.50f, .45f, .40f}}};
  float mod = 0;
  if (g.r() < modChance[T][L][P]) mod = (source == AsrNoise ? 1 - .3f * g.r() : g.r()) * (1 - freq);
  // PITCH envelope
  static const std::vector<int> pitchTypes[2][3] = {{{0, 1, 2, 5, 6, 7, 8}, {0, 1, 2, 5, 6, 7, 8}, {1, 2, 5, 6}}, {span(0, 9), span(0, 11), span(1, 6)}};
  const int pitchType = g.pick(pitchTypes[T == 0 ? 0 : 1][L]);
  float pitchAt;
  if (pitchType >= 9) pitchAt = g.r();
  else {
    static const float lo[2][3] = {{.45f, .05f, .01f}, {.45f, .05f, .01f}}, hi[2][3] = {{.55f, .40f, .20f}, {.55f, .45f, .30f}};
    pitchAt = g.u(lo[T == 2][L], hi[T == 2][L]);
    if (g.coin()) pitchAt = 1 - pitchAt;
  }
  // GLITCH
  static const std::vector<int> glitchModes[3] = {{0}, {0, 1, 2, 3}, span(0, 6)};
  const int glitch = T == 0 ? 0 : g.pick(glitchModes[T]);
  static const std::vector<int> glitchTypes[2][3] = {{{3, 4, 5, 6, 9}, {3, 4, 5, 6, 9, 10, 11}, {3, 4, 5, 6}}, {span(3, 9), span(0, 11), span(1, 11)}};
  const int glitchType = g.pick(glitchTypes[T == 2][L]);
  float glitchAt;
  if (glitchType >= 9) glitchAt = g.r();
  else if (T == 2) { static const float lo[3] = {.30f, .15f, .05f}, hi[3] = {.50f, .45f, .35f}; glitchAt = g.u(lo[L], hi[L]); if (g.coin()) glitchAt = 1 - glitchAt; }
  else { static const float lo[3] = {.25f, .10f, .01f}, hi[3] = {.50f, .35f, .25f}; glitchAt = g.u(lo[L], hi[L]); if (glitchType == 2 || glitchType == 4 || glitchType == 6 || glitchType == 8) glitchAt = 1 - glitchAt; }
  // COMB
  int comb;
  if (T == 2) comb = g.ri(3);
  else if (L == 0) comb = g.ri(2);
  else comb = T == 1 ? g.ri(3) : g.pick(std::vector<int>{0, 1, 3});
  static const std::vector<int> combTypes[3][3] = {
    {{1, 2, 5, 6}, {0, 5, 6, 7, 8}, {3, 4, 5, 6}},
    {{1, 2, 5, 6, 9}, {0, 1, 2, 5, 6, 7, 8, 9, 10, 11}, {0, 1, 2, 5, 6, 7, 8}},
    {{1, 2, 5, 6, 9}, span(0, 11), {1, 2, 3, 4, 5, 6, 9, 10, 11}}};
  const int combType = g.pick(combTypes[T][L]);
  float combAt;
  if (combType >= 9) combAt = g.r();
  else if (T == 2) { static const float lo[3] = {.45f, .10f, .01f}, hi[3] = {.65f, .90f, .99f}; combAt = g.u(lo[L], hi[L]); }
  else if (T == 1) { static const float lo[3] = {.55f, .05f, .01f}, hi[3] = {.95f, .45f, .35f}; combAt = 1 - g.u(lo[L], hi[L]); }   // (always turned, as GlitchScaper does)
  else { static const float lo[3] = {.65f, .10f, .05f}, hi[3] = {.95f, .40f, .25f}; combAt = g.u(lo[L], hi[L]); if (combType == 2 || combType == 4 || combType == 6 || combType == 8) combAt = 1 - combAt; }
  // FILTER
  int filter = 0;
  { static const float chance[3] = {.35f, .55f, .70f};
    static const std::vector<int> l[3][3] = {
      {{1, 1, 1, 2, 3, 3}, {1, 1, 2, 3, 3}, {1, 2, 2, 3, 3, 3}},
      {{1, 1, 1, 2, 3, 3}, {1, 1, 2, 3, 3}, {1, 2, 2, 3, 3}},
      {{1, 1, 1, 2, 3, 3}, {1, 1, 2, 2, 3, 3}, {1, 2, 2, 2, 3, 3, 3}}};
    if (g.r() < chance[L] * (T == 0 ? 1.2f : 1.f)) filter = g.pick(l[T][P]); }
  static const std::vector<int> filterTypes[3][3] = {
    {{5, 6, 7, 8}, {0, 1, 2, 5, 6, 7, 8}, {1, 2, 5, 6, 7, 8}},
    {span(5, 9), {0, 1, 2, 5, 6, 7, 8, 9, 10, 11}, span(1, 8)},
    {span(3, 9), span(0, 11), span(1, 11)}};
  const int filterType = minimal ? v[AvFilterShape] : g.pick(filterTypes[T][L]);
  float filterAt;
  if (filterType >= 9) filterAt = g.r();
  else if (T == 2) { static const float lo[3] = {.35f, .05f, .01f}, hi[3] = {.65f, .95f, .99f}; filterAt = g.u(lo[L], hi[L]); }
  else if (T == 1) { static const float lo[3] = {.40f, .10f, .01f}, hi[3] = {.60f, .45f, .25f}; filterAt = 1 - g.u(lo[L], hi[L]); }
  else { static const float lo[3] = {.45f, .15f, .01f}, hi[3] = {.55f, .45f, .20f}; filterAt = g.u(lo[L], hi[L]); if (filterType == 2 || filterType == 4 || filterType == 6 || filterType == 8) filterAt = 1 - filterAt; }
  static const std::vector<int> filterRanges[3] = {{0, 1, 1, 2, 2, 2}, {0, 0, 1, 1, 2, 2}, {0, 0, 0, 1, 1, 1, 2, 2}};
  const int filterRange = T == 2 ? g.pick(std::vector<int>{0, 0, 1, 1, 2, 2}) : g.pick(filterRanges[L]);
  static const std::vector<int> resonances[3][3] = {
    {{0, 0, 1, 1, 2, 2, 2}, {0, 0, 1, 1, 2, 2}, {0, 0, 0, 1, 1, 2, 2}},
    {{0, 0, 1, 1, 2, 2, 2, 2}, {0, 0, 1, 1, 2, 2}, {0, 0, 0, 1, 1, 1, 2, 2}},
    {{0, 1, 1, 2, 2, 2, 2}, {0, 0, 1, 1, 2, 2, 2}, {0, 0, 1, 1, 1, 2, 2}}};
  const int resonance = g.pick(resonances[T][P]);
  // ECHO (the track's DELAY send), REFLECTIONS (its REVERB), CHORUS, PHASER
  static const float echoLo[3][3] = {{.30f, .35f, .40f}, {.25f, .30f, .35f}, {.20f, .25f, .30f}}, echoHi[3][3] = {{.80f, .75f, .70f}, {.85f, .80f, .75f}, {.80f, .75f, .70f}};
  float echo = g.u(echoLo[P][L], echoHi[P][L]);
  echo *= E == 0 ? 0.f : E == 1 ? 1.f : (g.r() < .25f ? 0.f : .8f);
  static const int Da[19] = {0, 1, 2, 2, 3, 3, 3, 4, 4, 5, 5, 5, 6, 6, 6, 7, 7, 8, 9}, Db[19] = {1, 2, 3, 3, 4, 4, 4, 5, 5, 5, 6, 6, 6, 7, 7, 7, 8, 9, 10},
                   Dc[19] = {2, 3, 4, 4, 5, 5, 5, 6, 6, 6, 7, 7, 7, 8, 8, 9, 9, 10, 11}, Dd[19] = {1, 2, 3, 3, 4, 4, 4, 5, 5, 5, 6, 6, 6, 7, 7, 8, 8, 9, 10},
                   De[19] = {3, 4, 5, 5, 6, 6, 7, 7, 7, 8, 8, 8, 9, 9, 9, 10, 10, 11, 12}, Df[19] = {4, 5, 6, 6, 7, 7, 8, 8, 8, 9, 9, 9, 10, 10, 10, 11, 12, 13, 14};
  static const int *const echoTimes[3][3] = {{Dc, De, Df}, {Dd, Dc, De}, {Da, Db, Dc}};
  const int echoTime = echoTimes[T][L][g.ri(18)];
  float reflections = 0;int chorus = 0;
  if (E == 2) {
    static const float lo[3][3] = {{.20f, .25f, .40f}, {.15f, .20f, .35f}, {.10f, .15f, .30f}}, hi[3][3] = {{.55f, .65f, .80f}, {.50f, .60f, .75f}, {.45f, .55f, .70f}};
    reflections = g.u(lo[T][L], hi[T][L]) * (P == 0 ? 1.f : P == 1 ? .9f : .8f);
    static const float chance[3] = {.30f, .35f, .45f};
    static const std::vector<int> rough[3] = {{1, 1, 1, 2, 2, 2, 3, 3, 4}, {1, 1, 2, 2, 2, 2, 3, 3, 3, 4}, {1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4}};
    static const std::vector<int> smooth[3] = {{1, 1, 1, 2, 2, 3, 3, 4}, {1, 1, 2, 2, 2, 3, 3, 3, 4}, {1, 2, 2, 2, 3, 3, 3, 3, 4, 4}};
    static const std::vector<int> scratchy[3] = {rough[1], rough[2], {1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4}};
    if (g.r() < chance[L]) chorus = g.pick(T == 0 ? smooth[P] : T == 1 ? rough[P] : scratchy[P]);
  }
  int phaser = 0;
  { static const float t[3] = {.55f, .45f, .35f}, f[3] = {1.2f, 1.f, .9f};
    static const std::vector<int> l[3] = {{3, 4, 4, 4, 5, 5, 6, 7}, {1, 2, 2, 2, 3, 3, 4, 4, 5}, {1, 1, 1, 2, 2, 2, 3, 3, 4, 5}};
    if (g.r() < t[T] * f[P]) phaser = g.pick(l[L]); }
  // what each make writes
  v[AvType] = uint8_t(type); v[AvFreq] = uint8_t(store(freq)); v[AvFreqMod] = uint8_t(store(mod));
  v[AvFilterAt] = uint8_t(store(filterAt)); v[AvEcho] = uint8_t(store(echo)); v[AvPhaser] = uint8_t(phaser);
  if (!minimal) {
    v[AvSource] = uint8_t(source); v[AvRange] = uint8_t(range);
    v[AvGateShape] = uint8_t(gateType); v[AvGateAt] = uint8_t(store(gateAt));
    v[AvPitchShape] = uint8_t(pitchType); v[AvPitchAt] = uint8_t(store(pitchAt));
    v[AvGlitch] = uint8_t(glitch); v[AvGlitchShape] = uint8_t(glitchType); v[AvGlitchAt] = uint8_t(store(glitchAt));
    v[AvComb] = uint8_t(comb); v[AvCombShape] = uint8_t(combType); v[AvCombAt] = uint8_t(store(combAt));
    v[AvFilter] = uint8_t(filter); v[AvFilterShape] = uint8_t(filterType); v[AvFilterRange] = uint8_t(filterRange); v[AvResonance] = uint8_t(resonance);
    v[AvEchoTime] = uint8_t(echoTime); v[AvReflections] = uint8_t(store(reflections)); v[AvChorus] = uint8_t(chorus);
  }
  end();
}

// ---------------------------------------------------------------------------------------------- the sources' data
namespace {
#include "atomsmash_waves.inc"
struct Wave { const uint8_t *bytes; int period, base; };
const Wave Waves[12] = {{W1, 32, 32}, {W2, 64, 64}, {W3, 64, 64}, {W4, 64, 64}, {W5, 128, 64}, {W6, 128, 64},
                        {W7, 32, 32}, {W8, 32, 32}, {W9, 64, 32}, {W10, 256, 64}, {W11, 128, 64}, {W12, 256, 64}};
float WaveTable[12][256];
// The twelve noises: each a loop of about a second, peak at full scale, as GlitchScaper's are. The first seven are
// colours (made to the same spectra); the five recordings are ours (made to their character: hiss, hum and
// crackle, a circuit's clicks, an engine's throb, a radio's band).
struct Noise { std::vector<int16_t> data; float rate = 44100; };
Noise Noises[12];
std::once_flag warmed;
void fft(std::vector<std::complex<double>> &a, bool inverse) {
  const size_t n = a.size();
  for (size_t i = 1, j = 0; i < n; ++i) { size_t bit = n >> 1; for (; j & bit; bit >>= 1) j ^= bit; j ^= bit; if (i < j) std::swap(a[i], a[j]); }
  for (size_t len = 2; len <= n; len <<= 1) {
    const double ang = 2 * Pi / double(len) * (inverse ? 1 : -1);
    const std::complex<double> wl(std::cos(ang), std::sin(ang));
    for (size_t i = 0; i < n; i += len) {
      std::complex<double> w(1, 0);
      for (size_t k = 0; k < len / 2; ++k) { auto u = a[i + k], t = a[i + k + len / 2] * w; a[i + k] = u + t; a[i + k + len / 2] = u - t; w *= wl; }
    }
  }
}
// band power relative to the loudest third-octave (GlitchScaper's gray and green), at 25 Hz .. 20 kHz
const float ThirdOctave[30] = {25, 31.5f, 40, 50, 63, 80, 100, 125, 160, 200, 250, 315, 400, 500, 630, 800, 1000, 1250, 1600, 2000, 2500, 3150, 4000, 5000, 6300, 8000, 10000, 12500, 16000, 20000};
const float GrayBands[30] = {0, -5, -10, -14, -16, -18, -22, -25, -26, -28, -30, -31, -31, -31, -33, -34, -34, -32, -32, -32, -30, -29, -27, -26, -23, -21, -19, -17, -14, -10};
const float GreenBands[30] = {-39, -41, -34, -27, -14, -10, -10, -11, -8, -8, -6, -6, -6, -6, -6, -4, -3, -3, -2, -2, -2, -2, -1, -1, 0, -1, -8, -9, -10, -10};
float bands(const float *t, float f) {   // the spectrum's amplitude at f from a band table
  f = std::clamp(f, 25.f, 20000.f);
  int i = 0;
  while (i < 28 && ThirdOctave[i + 1] < f) ++i;
  const float x = std::log(f / ThirdOctave[i]) / std::log(ThirdOctave[i + 1] / ThirdOctave[i]);
  const float db = t[i] + (t[i + 1] - t[i]) * std::clamp(x, 0.f, 1.f) - 10 * std::log10(f / 25);   // band power to density
  return std::pow(10.f, db / 20);
}
float resonance(float f, float centre, float q) { const float x = (f / centre - centre / f) * q; return 1 / std::sqrt(1 + x * x); }
void makeNoise(int kind, Rng &g) {
  static const int Frames[12] = {44641, 44544, 45135, 47968, 46882, 55212, 43703, 49913, 46053, 47515, 43140, 48635};
  Noise &out = Noises[kind];
  out.rate = kind == 5 ? 48000.f : 44100.f;
  const int n = 65536, frames = Frames[kind];
  std::vector<std::complex<double>> a(static_cast<size_t>(n));
  // the recordings' peaks: a radio's few resonances
  float peaks[4] = {g.u(500, 900), g.u(1200, 2000), g.u(2600, 3800), g.u(4500, 6500)};
  for (int k = 1; k < n / 2; ++k) {
    const float f = float(k) * out.rate / float(n);
    float m = 1;
    switch (kind) {
    case 1: m = 1 / std::sqrt(std::max(f, 5.f)); break;
    case 2: m = 1 / std::max(f, 3.f); break;
    case 3: m = std::sqrt(f); break;
    case 4: m = f; break;
    case 5: m = bands(GrayBands, f); break;
    case 6: m = bands(GreenBands, f); break;
    case 7: m = (f < 2000 ? std::sqrt(2000 / std::max(f, 40.f)) : 1) / (1 + std::pow(f / 12000, 4)) + 6 * resonance(f, 50, 8) * (f < 400); break;   // tape hiss, a little hum
    case 8: m = .15f / std::sqrt(std::max(f, 20.f)) + .02f; break;   // the hum and the crackle come later
    case 9: m = 1 + .3f * resonance(f, 7000, 1.5f); break;
    case 10: m = std::pow(std::max(f, 20.f) / 100, -1.41f) * (1 + 5 * resonance(f, 100, 3)); break;
    case 11: m = (1 / (1 + std::pow(200 / f, 4))) / (1 + std::pow(f / 8000, 6)) * (1 + 2 * resonance(f, peaks[0], 6) + 2.5f * resonance(f, peaks[1], 8) + 1.5f * resonance(f, peaks[2], 7) + resonance(f, peaks[3], 5)); break;
    default: break;
    }
    if (f < 12 && kind != 2) m *= f / 12;
    const float ph = g.r() * float(2 * Pi);
    a[size_t(k)] = std::polar(double(m), double(ph));
    a[size_t(n - k)] = std::conj(a[size_t(k)]);
  }
  fft(a, true);
  std::vector<float> x(static_cast<size_t>(frames));
  for (int i = 0; i < frames; ++i) x[size_t(i)] = float(a[size_t(i)].real());
  float rms = 0;for (float s : x) rms += s * s;rms = std::sqrt(rms / float(frames)) + 1e-12f;
  for (auto &s : x) s /= rms;
  const float sr = out.rate;
  switch (kind) {
  case 7: { const float w = g.u(.6f, 1.1f); for (int i = 0; i < frames; ++i) x[size_t(i)] *= 1 + .15f * std::sin(float(2 * Pi) * w * float(i) / sr); } break;   // wow
  case 8: {   // mains hum and its buzz, and crackles
    for (int i = 0; i < frames; ++i) { const float t = float(i) / sr; float h = 0; for (int k = 1; k <= 9; ++k) h += std::sin(float(2 * Pi) * 50 * float(k) * t + float(k)) / float(k * (k % 2 ? 1 : 2)); x[size_t(i)] = x[size_t(i)] * .3f + 2.2f * h; }
    for (int c = 0; c < 90; ++c) { int at = int(g.r() * float(frames - 400)); const float amp = g.u(3, 12) * (g.coin() ? 1 : -1); for (int i = 0; i < 300; ++i) x[size_t(at + i)] += amp * std::exp(-float(i) / g.u(4, 30)) * (g.r() * 2 - 1); }
  } break;
  case 9: for (int c = 0; c < 140; ++c) { int at = int(g.r() * float(frames - 64)); const float amp = g.u(2, 7) * (g.coin() ? 1 : -1); for (int i = 0; i < 48; ++i) x[size_t(at + i)] += amp * std::exp(-float(i) / 6); } break;
  case 10: { const float f = g.u(22, 30); for (int i = 0; i < frames; ++i) { const float ph = std::fmod(f * float(i) / sr, 1.f); x[size_t(i)] *= .45f + 1.3f * std::exp(-ph * 5); } } break;   // its firing
  case 11: { const float f = g.u(1.5f, 3.f); for (int i = 0; i < frames; ++i) x[size_t(i)] *= .7f + .3f * std::sin(float(2 * Pi) * f * float(i) / sr); } break;   // fading
  default: break;
  }
  // at the loudness GlitchScaper's loops have (their RMS, dBFS); the rare peaks beyond full scale clipped
  static const float Rms[12] = {-10.8f, -11.4f, -9.5f, -8.2f, -7.7f, -9.6f, -10.6f, -12.5f, -12.6f, -12.4f, -11.6f, -13.4f};
  rms = 0;for (float s : x) rms += s * s;rms = std::sqrt(rms / float(frames)) + 1e-12f;
  const float gain = std::pow(10.f, Rms[kind] / 20) / rms;
  out.data.resize(size_t(frames));
  for (int i = 0; i < frames; ++i) out.data[size_t(i)] = int16_t(std::lrint(std::clamp(x[size_t(i)] * gain, -1.f, 1.f) * 32767.f));
}
} // namespace
void atomWarm() {
  std::call_once(warmed, [] {
    for (int w = 0; w < 12; ++w)
      for (int i = 0; i < 256; ++i) WaveTable[w][i] = float(Waves[w].bytes[i % Waves[w].period]) * (2.f / 255.f) - 1;
    Rng g(0xa705u);
    for (int k = 0; k < 12; ++k) makeNoise(k, g);
  });
}

// ---------------------------------------------------------------------------------------------- the voice
namespace {
struct Biquad {
  float b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0, x1 = 0, x2 = 0, y1 = 0, y2 = 0;
  float run(float x) { const float y = b0 * x + b1 * x1 + b2 * x2 - a1 * y1 - a2 * y2; x2 = x1; x1 = x; y2 = y1; y1 = y; return y; }
  void clear() { x1 = x2 = y1 = y2 = 0; }
};
// GlitchScaper's second section: its input history holds its own output (an all-pole resonance above the first).
struct Folded {
  float y1 = 0, y2 = 0;
  float run(const Biquad &c, float u) { const float y = c.b0 * u + (c.b1 - c.a1) * y1 + (c.b2 - c.a2) * y2; y2 = y1; y1 = y; return y; }
  void clear() { y1 = y2 = 0; }
};
void highpass(Biquad &b, float hz, float q) {
  const double w = 2 * Pi * hz / Sr, cs = std::cos(w), al = std::sin(w) / (2 * q), a0 = 1 + al;
  b.b0 = float((1 + cs) / 2 / a0); b.b1 = float(-(1 + cs) / a0); b.b2 = b.b0; b.a1 = float(-2 * cs / a0); b.a2 = float((1 - al) / a0);
}
constexpr int QuietMax = 3 * 44100;   // the GATE shut this long: on to the next sound
struct Seq {   // a sequence as it plays
  int beats = 1, steps = 1, over = 1, play = 0;
  uint64_t first = 1;                // the first layer's pulses
  std::array<uint32_t, 8> second{};  // the second layer's eight variants
  std::array<uint8_t, 64> variant{}; // which variant each first-layer step plays (the AUTOSHIFT)
  bool operator==(const Seq &o) const { return beats == o.beats && steps == o.steps && over == o.over && play == o.play && first == o.first && second == o.second && variant == o.variant; }
};
Seq build(const Counts &c) {
  Seq s;
  s.beats = c.beats; s.steps = c.steps; s.over = c.over; s.play = c.play;
  const bool every = c.play == AtpStep;
  s.first = every ? euclid(c.steps, c.steps, 0) : euclid(c.steps, c.pulses, c.shift);
  const int n = c.over, p = c.overPulses, sh = c.overShift;
  if (every) s.second.fill(uint32_t(euclid(n, n, 0)));
  else {
    const uint32_t all = n >= 32 ? 0xffffffffu : (1u << n) - 1;
    s.second[0] = uint32_t(euclid(n, p, sh));
    s.second[1] = uint32_t(euclid(n, p, sh + 1));
    s.second[2] = uint32_t(euclid(n, p, sh - 1));
    s.second[3] = uint32_t(euclid(n, std::min(p + 1, n), sh));
    s.second[4] = p >= 2 ? uint32_t(euclid(n, p - 1, sh)) : 0;
    s.second[5] = uint32_t(euclid(n, std::min(p + 1, n), sh + 1));
    s.second[6] = p >= 2 ? uint32_t(euclid(n, p - 1, sh - 1)) : 0;
    s.second[7] = ~s.second[0] & all;
  }
  bool odd = false;int cnt = 0, dirn = 1;
  for (int k = 1; k < c.steps; ++k) {
    if (!(s.first >> k & 1)) continue;
    odd = !odd;
    cnt += dirn; if (cnt >= 1 || cnt <= -1) dirn = -dirn;
    int v = 0;
    switch (every ? 0 : c.mode) {
    case 1: v = odd ? 1 : 0; break;
    case 2: v = cnt == 1 ? 1 : cnt == -1 ? 2 : 0; break;
    case 3: v = odd ? 3 : 0; break;
    case 4: v = cnt == 1 ? 3 : cnt == -1 ? 4 : 0; break;
    case 5: v = odd ? 5 : 0; break;
    case 6: v = cnt == 1 ? 5 : cnt == -1 ? 6 : 0; break;
    case 7: v = odd ? 7 : 0; break;
    default: break;
    }
    s.variant[size_t(k)] = uint8_t(s.second[size_t(v)] ? v : 0);   // (a pulse never plays an empty second layer)
  }
  return s;
}
} // namespace

namespace {
// Where the gate next opens, in beats from `pos` on (searching two cycles ahead): the first pulse's second-layer step whose
// GATE shape rises past 0.4 (a step shape's lower step is 0.5). -1: never (it cannot happen: a sequence holds a pulse, a shape opens somewhere).
double nextSound(const Seq &q, double pos, int gateShape, float at, double tempo) {
  const double sub = double(q.beats) / q.over;
  const float end = float(1 - (double(q.over) / q.beats) * (tempo / 12000));
  const int64_t from = int64_t(std::floor(pos / sub));
  for (int64_t j = from; j <= from + 2 * int64_t(q.steps) * q.over + 1; ++j) {
    const int step = int((j / q.over) % q.steps), at2 = int(j % q.over);
    if (!(q.first >> step & 1) || !(q.second[q.variant[size_t(step)]] >> at2 & 1)) continue;
    const double p0 = j == from ? pos / sub - double(j) + 1e-4 : 0;
    for (int t = 0; t < 64; ++t) {
      const double p = p0 + (1 - p0) * t / 64;
      if (p < 1 && shape(gateShape, at, float(p), end) > .4f) return (double(j) + p) * sub;
    }
  }
  return -1;
}
} // namespace

AtomView atomPattern(const AtomPatch &p) {
  const Seq q = build(counts(p.v));
  AtomView v;
  v.steps = q.steps; v.over = q.over; v.pulses = q.first; v.overPulses = q.second[q.variant[0]];
  return v;
}

struct AtomVoiceImpl {
  // the sequencer
  Seq active, pending;bool hasPending = false, built = false;std::array<uint8_t, AtomValues> seen{};
  float fade = 1;int fading = 0;   // -1 down, 1 up
  double localBeat = 0;bool wasRunning = false, finishing = false;int64_t finishKey = -1;
  double skew = 0;int quiet = 0, unheard = 0;   // never three seconds unheard: the sequence skips ahead (see QuietMax)
  float prevPhase = 0;bool gate = false;
  std::array<float, AtomEnvelopes> env{};
  // values gliding as GlitchScaper's do (a full turn in half a second)
  std::array<float, AtomValues> now{};bool settled = false;
  // the source
  uint16_t t = 0;float phase = 0, prev = 0, cur = 0;
  int noisePos = 0;float noiseFrac = 0, nPrev = 0, nCur = 0;int noiseKind = -1;
  int loopPos = 0;float loopFrac = 0, lPrev = 0, lCur = 0;bool loopPlaying = false;int streamPos = 0;
  float inc = 0;
  // the glitch, the comb, the filter, the 50 Hz high-pass
  float ring[4096]{};int gw = 0;
  float line[500]{};int cw = 0, cr = 0, combN = 0;float combFrac = 0, fb = 0, combSeen = -1;int combMode = -1;
  Biquad filter;Folded folded;int filterKey = -1;float filterM = -1;
  Biquad hp1, hp2;
  // the phaser and the chorus
  float phW1 = 0, phH1 = 0, phY4 = 0, ph[4]{}, phPhase = 0, phG1 = 0;
  std::array<float, 128> lfoTable{};
  float chorusLine[1024]{};int chW = 0;float chPhase = 0;
  // the level, the limiter, the pan, the mute
  float levelGain = 1;float lim[2][64]{};int limAt = 0;float held = 0, runmax = 0, envL = 0;int holdCount = 0;
  float gainL = 1, gainR = 1, mute = 1;
  AtomView view;
  AtomVoiceImpl() {
    for (int j = 0; j < 128; ++j) { const float q = float(j) / 128, tri = q < .5f ? q : 1 - q; lfoTable[size_t(j)] = 1 - 1.02564108f * std::sin(2.69344211f * tri); }
    highpass(hp1, 50, .70710678f); hp2 = hp1;
    clearLimiter();
  }
  void clearLimiter() { std::memset(lim, 0, sizeof lim); held = runmax = envL = .98855310f; holdCount = 0; limAt = 0; }
};

AtomVoice::AtomVoice() : impl(new AtomVoiceImpl) { atomWarm(); }
AtomVoice::~AtomVoice() { delete impl; }
const AtomView &AtomVoice::view() const { return impl->view; }
void AtomVoice::reset(uint32_t) {
  AtomView v = impl->view;
  delete impl;
  impl = new AtomVoiceImpl;
  impl->view.serial = v.serial;
}

void AtomVoice::render(const AtomPatch &patch, const AtomCtx &ctx, float *out, int n) {
  auto &m = *impl;
  const auto &pv = patch.v;
  // ---- the sequence: a change fades the envelopes out and in again over a tenth of a second each way
  if (!m.built || pv != m.seen) {
    m.seen = pv;
    const Seq s = build(counts(pv));
    if (!m.built) { m.active = s; m.built = true; }
    else if (!(s == (m.hasPending ? m.pending : m.active))) { m.pending = s; m.hasPending = !(s == m.active); }
  }
  // ---- the values that glide (the MOD MATRIX's nine on theirs)
  std::array<float, AtomValues> target{};
  for (int k = 0; k < AtomValues; ++k) target[size_t(k)] = unit(pv[size_t(k)]);
  static const int macroValue[AtomMacros] = {AvFreq, AvFreqMod, AvGateAt, AvPitchAt, AvGlitchAt, AvCombAt, AvFilterAt, AvLevel, AvPan};
  for (int k = 0; k < AtomMacros; ++k) { auto &x = target[size_t(macroValue[k])]; x = std::clamp(x + ctx.macro[size_t(k)], 0.f, 1.f); }
  target[AvMute] = pv[AvMute] ? 1.f : 0.f;
  if (!m.settled) { m.now = target; m.settled = true; }
  const double tempo = std::clamp(ctx.tempo, 1.0, 999.0), perFrame = tempo / (60.0 * AtomRate);
  // stopped: the step that sounds plays to its end, on the voice's own clock
  if (ctx.running) { m.localBeat = ctx.beat + m.skew; m.finishing = false; }
  else if (m.wasRunning) { m.finishing = true; m.finishKey = -2; }
  m.wasRunning = ctx.running;
  // LOOP and STREAM read the track's sample: without one, NOISE of the same TYPE (never silence)
  const int source = std::min<int>(pv[AvSource], 3) >= AsrLoop && !(ctx.tape && ctx.tapeFrames > 0) ? int(AsrNoise) : std::min<int>(pv[AvSource], 3), type = std::min<int>(pv[AvType], 11), range = std::min<int>(pv[AvRange], 4);
  const float transpose = std::exp2(float(ctx.transpose) / 12.f);
  const int glitchMode = std::min<int>(pv[AvGlitch], 6), combMode = std::min<int>(pv[AvComb], 3);
  const int filterType = std::min<int>(pv[AvFilter], 3), filterRange = std::min<int>(pv[AvFilterRange], 2), resonance = std::min<int>(pv[AvResonance], 2);
  const int phaser = std::min<int>(pv[AvPhaser], 7), chorus = std::min<int>(pv[AvChorus], 4);
  const int shapes[AtomEnvelopes] = {pv[AvGateShape], pv[AvPitchShape], pv[AvGlitchShape], pv[AvCombShape], pv[AvFilterShape]};
  if (filterType * 9 + filterRange * 3 + resonance != m.filterKey) { m.filterKey = filterType * 9 + filterRange * 3 + resonance; m.filter.clear(); m.folded.clear(); m.filterM = -1; }
  if (combMode != m.combMode) { m.combMode = combMode; m.combSeen = -1; }
  if (source != AsrNoise) m.noiseKind = -1;
  else if (type != m.noiseKind) { m.noiseKind = type; m.noisePos %= int(Noises[type].data.size()); }
  const Noise &noise = Noises[source == AsrNoise ? type : 0];
  const int loopLen = std::max(1, std::min(int((type + 1) * .5f * AtomRate), ctx.tapeFrames));
  static const float PhaserPeriod[8] = {1, 480, 360, 320, 240, 180, 160, 120};
  static const float ChorusCentre[5] = {0, .010f, .0075f, .0075f, .0075f}, ChorusDepth[5] = {0, .002f, .0025f, .0015f, .0018f},
                     ChorusRate[5] = {0, .25f, .25f, .5f, .6f}, ChorusDry[5] = {1, 1, .9f, .8f, .6f}, ChorusOut[5] = {1, .85f, .87f, .89f, .95f};
  const float phK = std::exp(-207.345108f / Sr), phE = std::exp(-2 * float(Pi) * 450 / Sr), w440 = 2764.60156f / Sr;
  const float phRate = float(tempo / (2 * PhaserPeriod[phaser])) / Sr;
  constexpr float T = .98855310f;
  constexpr int D = 44, H = 132;
  static const float ca = std::pow(10.f, -2.f / D), cr = std::pow(10.f, -2.f / (.03f * Sr));
  float peak = 0;
  const float glide = 2.f / Sr * 16;
  int lastStep = -1, lastSub = -1;uint32_t lastPulses = 0;
  for (int b = 0; b < n; b += 16) {
    const int e = std::min(n, b + 16);
    // ---- the gliding values, every 16 frames
    for (int k = 0; k < AtomValues; ++k) {
      float &x = m.now[size_t(k)];const float tg = target[size_t(k)];
      x = x < tg ? std::min(tg, x + glide) : std::max(tg, x - glide);
    }
    { const float x = m.now[AvLevel] * 2 - 1; m.levelGain = x <= 0 ? 1 - std::log10(10 - 9 * (x + 1)) : 1 + 3 * x; }
    { const float x = m.now[AvPan] * 2 - 1; m.gainL = x > 0 ? std::log10(9 * (1 - x) + 1) : 1.f; m.gainR = x < 0 ? std::log10(9 * (1 + x) + 1) : 1.f; }
    for (int i = b; i < e; ++i) {
      // ---- the sequencer
      if (m.hasPending && m.fading == 0) m.fading = -1;
      if (m.fading < 0) { m.fade -= 10 / Sr; if (m.fade <= 0) { m.fade = 0; if (m.hasPending) { m.active = m.pending; m.hasPending = false; } m.fading = 1; } }
      else if (m.fading > 0) { m.fade += 10 / Sr; if (m.fade >= 1) { m.fade = 1; m.fading = 0; } }
      const Seq &q = m.active;
      const double pos = m.localBeat;
      m.localBeat += perFrame;
      bool on = false;float p = 0, end = 1;int step = -1, sub = -1;
      if ((ctx.running || m.finishing) && pos >= 0) {   // (LOCKED, from an older patch, plays as SEQUENCE)
        const int64_t k = int64_t(std::floor(pos)) / q.beats;
        step = int(k % q.steps);
        if (q.first >> step & 1) {
          sub = std::min(q.over - 1, int((pos - double(k * q.beats)) * q.over / q.beats));
          on = q.second[q.variant[size_t(step)]] >> sub & 1;
          const int64_t key = k * 16 + sub;
          if (m.finishing) { if (m.finishKey == -2) m.finishKey = on ? key : -1; if (key != m.finishKey) { on = false; m.finishing = false; } }
          if (on) {
            const double len = double(q.beats) / q.over;
            p = float((pos - len * std::floor(pos / len)) / len);
            end = float(1 - (double(q.over) / q.beats) * (tempo / 12000));
          }
        } else if (m.finishing) m.finishing = false;
        lastStep = step; lastSub = sub; lastPulses = q.second[q.variant[size_t(std::max(0, step))]];
      } else if (m.finishing) m.finishing = false;
      bool trigger = false;
      if (on) {
        const bool notch = m.prevPhase - p > .9f && p < m.prevPhase;
        const bool g = !notch;
        trigger = g && !m.gate;
        m.gate = g; m.prevPhase = p;
      } else { m.gate = false; m.prevPhase = 0; }
      for (int en = 0; en < AtomEnvelopes; ++en) {
        const float tg = on ? shape(shapes[en], m.now[size_t(AvGateAt + 2 * en)], p, end) * m.fade : 0.f;
        float &y = m.env[size_t(en)];
        y = y < tg ? std::min(tg, y + 200 / Sr) : std::max(tg, y - 200 / Sr);
      }
      // ---- never a long silence: three seconds with the GATE shut, or the sound under -34 dB before LEVEL (a slow
      // swell, a filter shut), and the sequence skips ahead to where the GATE opens wide next (the owner's rule: no
      // channel may pause for more than five seconds, nor stop by itself)
      if (ctx.running && !m.finishing) {
        if (on && m.env[0] > .1f && m.unheard < 882) m.quiet = 0;
        else if (++m.quiet > QuietMax) {
          m.quiet = 0;
          const double to = nextSound(q, m.localBeat, shapes[0], m.now[AvGateAt], tempo);
          if (to > m.localBeat) { m.skew += to - m.localBeat; m.localBeat = to; }
        }
      }
      // ---- the source
      const float eff = std::min(1.f, m.now[AvFreq] + m.now[AvFreqMod] * m.env[1]);
      float x = 0;
      if (source == AsrTone) {
        if ((i & 7) == 0 || m.inc == 0) {
          const float hz = RangeLow[range] * std::exp2(eff * std::log2(RangeHigh[range] / RangeLow[range])) * transpose;
          m.inc = float(Waves[type].base) * hz / Sr; m.view.freq = hz;
        }
        m.phase += m.inc;
        while (m.phase >= 1) { m.phase -= 1; m.prev = m.cur; m.cur = WaveTable[type][m.t & 255]; ++m.t; }
        x = m.prev + (m.cur - m.prev) * m.phase;
      } else {
        const float speed = (Speeds[range] + (Speeds[range + 1] - Speeds[range]) * eff) * transpose;
        if (source == AsrNoise && !noise.data.empty()) {
          m.noiseFrac += speed * noise.rate / Sr;
          const int frames = int(noise.data.size());
          while (m.noiseFrac >= 1) { m.noiseFrac -= 1; m.nPrev = m.nCur; const int16_t s = noise.data[size_t(m.noisePos)]; m.nCur = float(s) * (s > 0 ? 1.f / 32767 : 1.f / 32768); if (++m.noisePos >= frames) m.noisePos = 0; }
          x = m.nPrev + (m.nCur - m.nPrev) * m.noiseFrac;
          m.view.freq = speed;
        } else if (source == AsrLoop && ctx.tape && ctx.tapeFrames > 0) {
          if (trigger) { m.loopPlaying = true; m.lPrev = m.lCur = 0; m.loopPos = 0; m.loopFrac = 0; }
          if (m.gate && m.loopPlaying) {
            m.loopFrac += speed;
            while (m.loopFrac >= 1) { m.loopFrac -= 1; m.lPrev = m.lCur; const int16_t *f = ctx.tape + size_t(m.loopPos) * 2; m.lCur = (float(f[0]) + float(f[1])) * (.5f / 32768.f); if (++m.loopPos >= loopLen) m.loopPos = 0; }
            x = m.lPrev + (m.lCur - m.lPrev) * m.loopFrac;
          } else if (!on) m.loopPlaying = false;
          m.view.freq = speed;
        } else if (source == AsrStream && ctx.tape && ctx.tapeFrames > 0) {
          if (m.streamPos >= ctx.tapeFrames) m.streamPos = 0;
          const int16_t *f = ctx.tape + size_t(m.streamPos++) * 2;
          x = (float(f[0]) + float(f[1])) * (.5f / 32768.f);
        }
      }
      // ---- the glitch: the ring read back through the envelope's bit mask
      m.ring[m.gw] = x;
      int gr = m.gw;
      if (glitchMode) {
        const double ge = m.env[2];const int w = m.gw;
        switch (glitchMode) {
        case 1: { const int k = rha(ge * 9); if (k) gr = w & ~(0b1010 << (k - 1)); } break;
        case 2: { const int k = rha(ge * 8); if (k) gr = w & (0b10111 << (k - 1)); } break;
        case 3: { const int k = rha(ge * 9); if (k) gr = w ^ (0b1111 << (k - 1)); } break;
        case 4: { const int s = std::clamp(rha(ge * 12), 0, 12); gr = w & (int(-0xE81) >> s); } break;
        case 5: { const int s = std::clamp(rha(ge * 6), 0, 6); gr = w & ((0x40 >> s) | 0xF80); } break;
        case 6: { const int k = rha(ge * 5), s = (k + 9) % 13; const int u = w << s; gr = (u & 0xFFF) | (u >> 12); } break;
        default: break;
        }
        gr &= 4095;
      }
      x = m.ring[gr];
      m.gw = (m.gw + 1) & 4095;
      // ---- the comb
      if (combMode) {
        if (m.env[3] != m.combSeen) {
          m.combSeen = m.env[3];
          static const float base[4] = {0, .0005f, .0035f, .0005f}, spanS[4] = {0, .0035f, -.003f, .0035f};
          const float ds = Sr * (base[combMode] + m.env[3] * spanS[combMode]);
          m.combN = int(ds); m.combFrac = ds - float(m.combN);
          m.cr = ((m.cw - m.combN) % 500 + 500) % 500;
        }
        m.line[m.cw] = combMode == 3 ? x + .9f * m.fb : combMode == 2 ? .8f * m.fb : x;
        const float p0 = m.line[m.cr], p1 = m.line[(m.cr + 499) % 500], p2 = m.line[(m.cr + 498) % 500], p3 = m.line[(m.cr + 497) % 500];
        m.cr = (m.cr + 1) % 500; m.cw = (m.cw + 1) % 500;
        const float z = m.combFrac - .5f, e1 = p1 + p2, o1 = p2 - p1, e2 = p0 + p3, o2 = p3 - p0;
        const float c0 = .42334633f * e1 + .07668732f * e2, c1 = .26126047f * o1 + .24778879f * o2, c2 = -.21343979f * e1 + .21303593f * e2;
        const float d = (c2 * z + c1) * z + c0;
        if (combMode == 1) x = x - .8f * d;
        else if (combMode == 2) { m.fb = x - d; x = x - .6f * d; }
        else { m.fb = d; x = x + .4f * d; }
      } else { m.line[m.cw] = x; m.cw = (m.cw + 1) % 500; m.cr = (m.cr + 1) % 500; }
      // ---- the filter: two sections, the second all-pole (GlitchScaper's)
      if (filterType) {
        const float fm = m.env[4];
        if (fm != m.filterM && ((i & 7) == 0 || m.filterM < 0)) {
          m.filterM = fm;
          static const float lo[4][3] = {{0, 0, 0}, {960, 480, 240}, {50, 70, 100}, {480, 240, 120}}, hi[4][3] = {{0, 0, 0}, {18000, 16000, 14000}, {1200, 2400, 4800}, {1600, 3200, 6400}};
          static const float qs[4][3] = {{1, 1, 1}, {1, 2, 3.5f}, {1, 1.8f, 3.3f}, {2.5f, 1.5f, 1}};
          const float f0 = lo[filterType][filterRange], f1 = hi[filterType][filterRange];
          const float fc = f0 * std::pow(f1 / f0, filterType == 2 ? 1 - fm : fm);
          const double w = 2 * Pi * fc / Sr, cs = std::cos(w), sn = std::sin(w);
          const double al = filterType == 3 ? sn * std::sinh(std::log(2.0) / 2 * qs[3][resonance] * w / sn) : sn / (2 * qs[filterType][resonance]);
          const double a0 = 1 + al;
          auto &c = m.filter;
          if (filterType == 1) { c.b0 = float((1 - cs) / 2 / a0); c.b1 = float((1 - cs) / a0); c.b2 = c.b0; }
          else if (filterType == 2) { c.b0 = float((1 + cs) / 2 / a0); c.b1 = float(-(1 + cs) / a0); c.b2 = c.b0; }
          else { c.b0 = float(al / a0); c.b1 = 0; c.b2 = -c.b0; }
          c.a1 = float(-2 * cs / a0); c.a2 = float((1 - al) / a0);
        }
        x = m.folded.run(m.filter, m.filter.run(x));
      }
      x = m.hp2.run(m.hp1.run(x)) * m.env[0];
      // ---- the phaser
      if (phaser) {
        m.phG1 += (1 - m.phG1) * (10 / Sr);
        const float W = x + phK * m.phW1;
        const float h = m.phY4 + phE * m.phH1, hpfb = .5f * (1 + phE) * (h - m.phH1);
        m.phPhase += phRate; if (m.phPhase >= 1) m.phPhase -= 1;
        const float fj = m.phPhase * 128;const int j = int(fj);const float fr = fj - float(j);
        const float tt = m.lfoTable[size_t(j & 127)] + fr * (m.lfoTable[size_t((j + 1) & 127)] - m.lfoTable[size_t(j & 127)]);
        const float note = 39.4868202f + tt * (96.8631363f - 39.4868202f), xx = note / 12 - 69.f / 12;
        const float pc = xx * xx * w440 - 1;
        const float u = .5f * (1 + phK) * (W - m.phW1) + .75f * m.phG1 * hpfb;
        const float w0 = u - pc * m.ph[0], w1 = pc * (w0 - m.ph[1]) + m.ph[0], w2 = pc * (w1 - m.ph[2]) + m.ph[1], w3 = pc * (w2 - m.ph[3]) + m.ph[2];
        const float y4 = pc * w3 + m.ph[3];
        m.ph[0] = w0; m.ph[1] = w1; m.ph[2] = w2; m.ph[3] = w3; m.phW1 = W; m.phH1 = h; m.phY4 = y4;
        const float o1 = (x - m.phG1 * x) + m.phG1 * (.76040596f * x + .6494481f * y4);
        x = .4f * x + .6f * o1;
      } else m.phG1 = 0;
      // ---- the chorus: two taps of one line, their difference the sides
      float l = x, r = x;
      m.chorusLine[m.chW] = x;
      if (chorus) {
        m.chPhase += ChorusRate[chorus] / Sr; if (m.chPhase >= 1) m.chPhase -= 1;
        const float tri = m.chPhase < .25f ? m.chPhase * 4 : m.chPhase < .75f ? 2 - m.chPhase * 4 : m.chPhase * 4 - 4;
        const float da = (ChorusCentre[chorus] + ChorusDepth[chorus] * tri) * Sr + 1, db = (ChorusCentre[chorus] - ChorusDepth[chorus] * tri) * Sr + 1;
        auto tap = [&](float d) { const int di = int(d);const float f = d - float(di); const float a = m.chorusLine[(m.chW - di) & 1023], c = m.chorusLine[(m.chW - di - 1) & 1023]; return a + (c - a) * f; };
        const float side = tap(db) - tap(da);
        l = ChorusOut[chorus] * (ChorusDry[chorus] * x + side); r = ChorusOut[chorus] * (ChorusDry[chorus] * x - side);
      }
      m.chW = (m.chW + 1) & 1023;
      if (std::max(std::fabs(l), std::fabs(r)) > .02f) m.unheard = 0; else if (m.unheard < (1 << 30)) ++m.unheard;
      // ---- LEVEL, then the limiter (a millisecond ahead, -0.1 dB)
      l *= m.levelGain * T; r *= m.levelGain * T;
      const float pk = std::max(std::max(std::fabs(l), std::fabs(r)), T);
      if (pk > m.held) { m.held = pk; m.holdCount = 0; m.runmax = T; }
      else { m.runmax = std::max(m.runmax, pk); if (++m.holdCount >= H) { m.held = m.runmax; m.holdCount = 0; m.runmax = T; } }
      if (m.envL != m.held) { const float nx = m.held + (m.held > m.envL ? ca : cr) * (m.envL - m.held); m.envL = std::fabs(nx - m.envL) < 1e-10f ? m.held : nx; }
      const float g = T / m.envL;
      const int at = m.limAt;
      const float dl = m.lim[0][at], dr = m.lim[1][at];
      m.lim[0][at] = l; m.lim[1][at] = r; m.limAt = (at + 1) % D;
      // ---- PAN (a balance), MUTE (half a second), the mix's 0.4
      { const float mt = m.now[AvMute] > .5f ? 0.f : 1.f; m.mute = m.mute < mt ? std::min(mt, m.mute + 2 / Sr) : std::max(mt, m.mute - 2 / Sr); }
      const float o = .4f * m.mute;
      out[i * 2] = std::clamp(g * dl, -1.f, 1.f) * m.gainL * o;
      out[i * 2 + 1] = std::clamp(g * dr, -1.f, 1.f) * m.gainR * o;
      peak = std::max(peak, std::fabs(out[i * 2]) + std::fabs(out[i * 2 + 1]));
    }
  }
  if (!ctx.running && !m.finishing) m.localBeat = ctx.beat;
  // ---- what the screen shows
  m.view.steps = m.active.steps; m.view.over = m.active.over; m.view.step = lastStep; m.view.overStep = lastSub;
  m.view.pulses = m.active.first; m.view.overPulses = lastStep >= 0 ? lastPulses : m.active.second[0];
  m.view.env = m.env; m.view.level = std::max(peak * .5f, m.view.level * .8f);
  if (source != AsrTone && source != AsrNoise && source != AsrLoop) m.view.freq = 0;
  ++m.view.serial;
}

// ---------------------------------------------------------------------------------------------- draws from the recipes
namespace {
bool movable(int k) {   // a value a draw may nudge: levels, places, pitches, the change points; never a count or a choice
  switch (k) {
  case AvLevel: case AvPan: case AvShift: case AvOverShift: case AvFreq: case AvFreqMod: case AvEcho: case AvSpace: case AvReflections:
  case AvGateAt: case AvPitchAt: case AvGlitchAt: case AvCombAt: case AvFilterAt: return true;
  default: return false;
  }
}
int partOf(int k) {   // 1 the sequence (and the GATE that shapes it), 2 the sound, 4 the glitch
  switch (k) {
  case AvPlay: case AvBeats: case AvSteps: case AvPulses: case AvShift: case AvOver: case AvOverPulses: case AvOverShift: case AvAutoshift:
  case AvGateAt: case AvGateShape: return 1;
  case AvGlitch: case AvComb: case AvFilter: case AvFilterRange: case AvResonance:
  case AvGlitchAt: case AvGlitchShape: case AvCombAt: case AvCombShape: case AvFilterAt: case AvFilterShape: return 4;
  case AvMute: return 0;
  default: return 2;
  }
}
} // namespace
void atomDraw(AtomPatch &p, int family, uint32_t seed, float move) {
  Rng g(seed);
  if (family < 0 || family >= atomFamilies()) family = int(g.next() % uint32_t(atomFamilies()));
  const auto options = p.option;
  atomRecipe(p, atomFamilyMember(family, int(g.next() % uint32_t(atomFamilySize(family)))));
  p.option = options;
  for (int k = 0; k < AtomValues; ++k) if (movable(k)) {
    const float span = k == AvLevel ? 24.f : 127.f;   // (LEVEL: a few dB at most)
    p.v[size_t(k)] = uint8_t(std::clamp(int(std::lround(p.v[size_t(k)] + (2 * g.r() - 1) * move * span)), 0, 127));
  }
  atomCheck(p);
}
void atomDrawPart(AtomPatch &p, int parts, uint32_t seed) {
  AtomPatch d = p;atomDraw(d, atomFamilyOf(p), seed, .1f);
  for (int k = 0; k < AtomValues; ++k) if (partOf(k) & parts) p.v[size_t(k)] = d.v[size_t(k)];
  if (atomFamilyOf(p) < 0) p.recipe = d.recipe;   // (a patch of no family takes the draw's)
  atomCheck(p);
}
void atomVary(AtomPatch &p, uint32_t seed, float amount) {
  amount = std::clamp(amount, 0.f, 1.f);
  if (amount <= 0) return;
  Rng g(seed ^ 0x5bd1e995u);
  AtomPatch d = p;atomDraw(d, atomFamilyOf(p), seed, .2f);
  for (int k = 0; k < AtomValues; ++k) {
    if (k == AvMute) continue;
    auto &v = p.v[size_t(k)];const int to = d.v[size_t(k)];
    if (choices(k) > 0) { if (g.r() < amount) v = uint8_t(to); }
    else v = uint8_t(std::clamp(int(std::lround(v + amount * (to - v))), 0, 127));
  }
  if (atomFamilyOf(p) < 0) p.recipe = d.recipe;
  atomCheck(p);
}
} // namespace amalthea
