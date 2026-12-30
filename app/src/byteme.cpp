// BYTEME's controls, recipes and draws, and BITSTREAM's passes (byteme.hpp; docs/DRUMATIC.md#byteme).
#include "byteme.hpp"
#include "rhythm_distance.hpp"
#include "rhythm_shape.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
namespace amalthea {
namespace {
uint32_t mix32(uint32_t h) { h ^= h >> 16; h *= 0x85ebca6bu; h ^= h >> 13; h *= 0xc2b2ae35u; h ^= h >> 16; return h; }
uint32_t next(uint32_t &s) { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
float uni(uint32_t &s) { return float(next(s) >> 8) * (1.f / 16777216.f); }
int pick(uint32_t &s, int lo, int hi) { return lo + int((uint64_t(next(s)) * uint32_t(hi - lo + 1)) >> 32); }
std::string fmt(const char *f, double v) { char b[32]; std::snprintf(b, sizeof b, f, v); return b; }
struct Range { int lo, hi, def; };
const Range ParamRange[ByteParams] = {{0, 3, 3}, {0, 100, 50}, {-24, 24, 0}, {0, 100, 50},
                                      {0, 2, 0}, {0, ByteGrooves - 1, 0}, {0, 100, 40}, {0, 100, 30}, {0, 100, 35}, {0, 5, 2},
                                      {0, ByteSources - 1, BsRole}, {0, 100, 15}, {2, 32, 16}, {0, 31, 0}};
const char *ParamNames[ByteParams] = {"ALGORITHM", "VOLUME", "TRANSPOSE", "STEREO", "GENERATOR", "GROOVE", "SPLIT", "CUT", "EVOLVE", "LOOP",
                                      "STATE SOURCE", "WANDER", "STEPS", "ROTATE"};
const char *ParamLabels[ByteParams] = {"ALG", "VOLUME", "TRANSP", "STEREO", "GEN", "GROOVE", "SPLIT", "CUT", "EVOLVE", "LOOP", "SOURCE", "WANDER", "STEPS", "ROTATE"};
const Range StateRange[ByteStateParams] = {{0, 11, 0}, {-24, 24, 0}, {0, 100, 100}, {0, 1000, 59}, {0, 100, 50}, {-50, 50, 0}, {0, 100, 50}, {0, 100, 0}};
const char *StateNames[ByteStateParams] = {"PAD", "PITCH", "LEVEL", "ENVELOPE", "GATE", "PAN", "REVERB", "ECHO"};
const char *StateLabels[ByteStateParams] = {"PAD", "PITCH", "LEVEL", "ENV", "GATE", "PAN", "REVERB", "ECHO"};
const int Rules[12] = {30, 45, 54, 60, 73, 90, 105, 110, 126, 150, 184, 225};
const char *PadNames[BytePads] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};

// ---- the recipes: Relic Waves has no presets; these only steer the draws (ALG, the GENERATOR, the STATES' ranges)
struct Recipe {
  const char *name;int role;
  int alg;                        // ALGORITHM (3: RANDOM, Relic's own default)
  int gen, source;                // BITSTREAM
  int pitchLo, pitchHi;           // the STATES' PITCH (semitones from Relic's own keyboard)
  int envLo, envHi;               // ENVELOPE slider (0 .. 1000; 59 = Relic's 2 %)
  int gateLo, gateHi;             // GATE
  int revHi, echoHi;              // the sends' reach
  int steps;                      // the loop
};
const Recipe Recipes[] = {
  {"BIT KICK", DrumKick, 2, BgShift, BsRole, -24, -14, 0, 120, 25, 55, 20, 0, 16},
  {"FM THUMP", DrumKick, 2, BgByte, BsRole, -22, -10, 20, 200, 30, 70, 35, 10, 16},
  {"FRACTAL SNAP", DrumSnare, 0, BgRule, BsRole, -6, 6, 0, 150, 15, 45, 60, 20, 16},
  {"SPECTRAL CRACK", DrumSnare, 1, BgShift, BsRole, -10, 4, 20, 220, 20, 60, 70, 30, 16},
  {"BYTE HATS", DrumHats, 3, BgByte, BsRole, 6, 24, 0, 60, 5, 30, 40, 15, 16},
  {"SHIFT TICKS", DrumHats, 1, BgShift, BsRole, 10, 24, 0, 40, 4, 22, 30, 25, 32},
  {"RELIC METAL", DrumMetal, 2, BgRule, BsRole, -4, 14, 40, 300, 30, 80, 80, 40, 16},
  {"RING CODE", DrumMetal, 3, BgByte, BsRole, 0, 18, 30, 250, 20, 70, 60, 50, 12},
  {"RULE 30 NOISE", DrumNoise, 0, BgRule, BsRole, -12, 12, 0, 200, 20, 90, 70, 30, 16},
  {"FOLDED STATIC", DrumNoise, 1, BgShift, BsRole, -8, 16, 60, 350, 40, 100, 90, 60, 16},
  {"CODE PERC", DrumPerc, 3, BgShift, BsRole, -8, 12, 10, 180, 15, 55, 50, 25, 16},
  {"GRAY BLIPS", DrumPerc, 2, BgByte, BsGray, -2, 20, 0, 120, 10, 40, 40, 35, 16},
  {"PING-PONG DUST", DrumTexture, 3, BgRule, BsRole, -12, 24, 150, 600, 50, 100, 100, 80, 32},
  {"LONG RELIC", DrumTexture, 1, BgShift, BsRole, -12, 12, 250, 800, 70, 100, 100, 70, 16},
  {"BYTE PULSE", DrumPulse, 2, BgByte, BsRole, -24, -5, 20, 200, 30, 80, 40, 30, 16},
  {"CHAIN BASS", DrumPulse, 3, BgShift, BsChain, -24, -7, 40, 260, 40, 95, 30, 20, 16},
};
constexpr int RecipeCount = int(sizeof Recipes / sizeof Recipes[0]);
int16_t clampTo(const Range &r, int v) { return int16_t(std::clamp(v, r.lo, r.hi)); }
void pushHistory(BytePatch &p) {
  if (p.histN > 0 && p.histAt >= 0 && p.hist[size_t(p.histAt)] == p.code) return;
  if (p.histAt >= 0 && p.histAt < p.histN - 1) p.histN = p.histAt + 1;   // (a new branch: what was ahead goes)
  if (p.histN == ByteHistory) { for (int i = 1; i < ByteHistory; ++i) p.hist[size_t(i - 1)] = p.hist[size_t(i)]; --p.histN; }
  p.hist[size_t(p.histN++)] = p.code; p.histAt = p.histN - 1;
}
} // namespace

// ---- the controls
const char *byteParamName(int k) { return k >= 0 && k < ByteParams ? ParamNames[k] : ""; }
const char *byteParamLabel(int k) { return k >= 0 && k < ByteParams ? ParamLabels[k] : ""; }
int byteParamMin(int k) { return k >= 0 && k < ByteParams ? ParamRange[k].lo : 0; }
int byteParamMax(int k) { return k >= 0 && k < ByteParams ? ParamRange[k].hi : 0; }
const char *byteAlgName(int a) { static const char *n[ByteAlgs] = {"FRACTAL", "SPECTRUM", "FM", "RANDOM"}; return n[std::clamp(a, 0, ByteAlgs - 1)]; }
const char *byteGenName(int g) { static const char *n[ByteGens] = {"SHIFT", "RULE", "BYTE"}; return n[std::clamp(g, 0, ByteGens - 1)]; }
const char *byteSourceName(int s) { static const char *n[ByteSources] = {"STEPS", "BITS", "CHAIN", "GRAY", "ROLE"}; return n[std::clamp(s, 0, ByteSources - 1)]; }
const char *byteMacroName(int m) { static const char *n[ByteMacros] = {"PITCH", "LEVEL", "ENVELOPE", "GATE", "PAN", "REVERB", "ECHO", "EVOLVE", "STATE"}; return n[std::clamp(m, 0, ByteMacros - 1)]; }
std::string byteCodeText(uint32_t c) { char b[12]; std::snprintf(b, sizeof b, "%08X", c); return b; }
int byteLength(const BytePatch &p) { return std::clamp(int(p.v[YpSteps]), 2, ByteLoopMax); }
int byteLoopPasses(const BytePatch &p) { return 1 << std::clamp(int(p.v[YpLoop]), 0, 5); }
std::string byteParamText(const BytePatch &p, int k) {
  const int v = p.v[size_t(std::clamp(k, 0, ByteParams - 1))];
  switch (k) {
  case YpAlg: return byteAlgName(v);
  case YpVolume: case YpStereo: case YpEvolve: case YpWander: case YpA: case YpB: return std::to_string(v) + "%";
  case YpTranspose: return (v > 0 ? "+" : "") + std::to_string(v);
  case YpGen: return byteGenName(v);
  case YpForm: return byteGrooveName(v);
  case YpLoop: return std::to_string(1 << std::clamp(v, 0, 5)) + (v ? " PASSES" : " PASS");
  case YpSource: return byteSourceName(v);
  default: return std::to_string(v);
  }
}
float byteParamBar(const BytePatch &p, int k) {
  if (k < 0 || k >= ByteParams) return 0;
  const auto &r = ParamRange[k];return float(p.v[size_t(k)] - r.lo) / float(std::max(1, r.hi - r.lo));
}
void byteStep(BytePatch &p, int k, int d, bool coarse) {
  if (k < 0 || k >= ByteParams) return;
  const auto &r = ParamRange[k];const int span = r.hi - r.lo;
  const int by = coarse ? std::max(1, span >= 50 ? 10 : span >= 20 ? 4 : 1) : 1;
  p.v[size_t(k)] = clampTo(r, p.v[size_t(k)] + d * by);
}
const char *byteStateName(int s) { return s >= 0 && s < ByteStateParams ? StateNames[s] : ""; }
const char *byteStateLabel(int s) { return s >= 0 && s < ByteStateParams ? StateLabels[s] : ""; }
int byteStateMin(int s) { return s >= 0 && s < ByteStateParams ? StateRange[s].lo : 0; }
int byteStateMax(int s) { return s >= 0 && s < ByteStateParams ? StateRange[s].hi : 0; }
// ENVELOPE: Relic's slider (curve EXP3): position s, value v = 1 - (1 - s)^(1/3)
static float envValue(int slider) { const float s = std::clamp(slider / 1000.f, 0.f, 1.f); return 1.f - std::cbrt(1.f - s); }
std::string byteStateText(const BytePatch &p, int st, int s) {
  st = std::clamp(st, 0, ByteStates - 1);
  const int v = p.st[size_t(st)][size_t(std::clamp(s, 0, ByteStateParams - 1))];
  switch (s) {
  case SpPad: return PadNames[std::clamp(v, 0, 11)];
  case SpPitch: return (v > 0 ? "+" : "") + std::to_string(v);
  case SpEnvelope: { const float e = envValue(v) * 100;return fmt(e < 10 ? "%.1f%%" : "%.0f%%", e); }
  case SpGate: { const float steps = std::exp2((v - 50) / 50.f * 3.f) * .5f;return steps < 1 ? fmt("%.2f", steps) : fmt("%.1f", steps); }
  case SpPan: return v == 0 ? "C" : (v < 0 ? "L" : "R") + std::to_string(std::abs(v));
  default: return std::to_string(v) + "%";
  }
}
float byteStateBar(const BytePatch &p, int st, int s) {
  if (s < 0 || s >= ByteStateParams) return 0;
  const auto &r = StateRange[s];return float(p.st[size_t(std::clamp(st, 0, ByteStates - 1))][size_t(s)] - r.lo) / float(std::max(1, r.hi - r.lo));
}
void byteStateStep(BytePatch &p, int st, int s, int d, bool coarse) {
  if (s < 0 || s >= ByteStateParams) return;
  auto &x = p.st[size_t(std::clamp(st, 0, ByteStates - 1))][size_t(s)];
  const auto &r = StateRange[s];
  int by = s == SpEnvelope ? (coarse ? 50 : 10) : (coarse ? (r.hi - r.lo >= 50 ? 10 : 12) : 1);
  if (s == SpPad) by = 1;
  x = s == SpPad ? int16_t((x + d + BytePads) % BytePads) : clampTo(r, x + d * by);
}
void byteCheck(BytePatch &p) {
  for (int k = 0; k < ByteParams; ++k) p.v[size_t(k)] = clampTo(ParamRange[k], p.v[size_t(k)]);
  for (auto &s : p.st) for (int k = 0; k < ByteStateParams; ++k) s[size_t(k)] = clampTo(StateRange[k], s[size_t(k)]);
  for (auto &s : p.step) s.state = int8_t(std::clamp(int(s.state), 0, ByteStates - 1));
  p.recipe = int16_t(std::clamp(int(p.recipe), 0, RecipeCount - 1));
  p.locked &= (1u << BytePads) - 1;
}
void byteNextCode(BytePatch &p, uint32_t salt) {
  if (p.histN == 0) pushHistory(p);
  uint32_t s = mix32(salt ^ p.code) | 1;
  if (int(next(s) % 32768u) < 24000) p.code += 1;   // Relic's: mostly the next code ...
  else p.code += 1 + next(s) + (next(s) << 16);       // ... now and then a leap
  pushHistory(p);
}
bool bytePrevCode(BytePatch &p) {
  if (p.histAt <= 0) return false;
  p.code = p.hist[size_t(--p.histAt)];return true;
}
void byteToggleLock(BytePatch &p, int pad) {
  pad = std::clamp(pad, 0, BytePads - 1);
  p.locked ^= uint16_t(1u << pad);
  p.lockCode[size_t(pad)] = p.code;
}
const char *byteSectionName(int s) { static const char *n[ByteSections] = {"CODE", "SOUND", "BITS", "STATES", "STEPS"}; return n[std::clamp(s, 0, ByteSections - 1)]; }
int byteSectionControls(int s, int *list) {
  int n = 0;
  switch (s) {
  case BsecCode: list[n++] = BcCode; list[n++] = BcPad; list[n++] = BcLock; break;
  case BsecSound: for (int k : {YpAlg, YpVolume, YpTranspose, YpStereo}) list[n++] = k; break;
  case BsecBits: for (int k : {YpGen, YpForm, YpA, YpB, YpEvolve, YpLoop}) list[n++] = k; break;
  case BsecStates: list[n++] = BcState; for (int k = 0; k < ByteStateParams; ++k) list[n++] = BcStateParam + k; break;
  default: for (int k : {int(YpSource), int(YpWander), int(BcStep), int(BcStepState), int(BcStepLock), int(BcStepGlide)}) list[n++] = k; break;
  }
  return n;
}
std::string byteControlName(int c) {
  if (c >= BcStateParam) return byteStateName(c - BcStateParam);
  switch (c) {
  case BcPad: return "PAD";
  case BcLock: return "LOCK";
  case BcCode: return "CODE";
  case BcState: return "STATE";
  case BcStep: return "STEP";
  case BcStepState: return "STEP STATE";
  case BcStepLock: return "STEP LOCK";
  case BcStepGlide: return "GLIDE";
  default: return byteParamName(c);
  }
}

// ---- recipes and draws
int byteRecipes() { return RecipeCount; }
const char *byteRecipeName(int r) { return Recipes[std::clamp(r, 0, RecipeCount - 1)].name; }
int byteRecipeRole(int r) { return Recipes[std::clamp(r, 0, RecipeCount - 1)].role; }
int byteRecipeOfRole(int role, uint32_t seed) {
  int list[RecipeCount], n = 0;for (int i = 0; i < RecipeCount; ++i) if (Recipes[i].role == role) list[n++] = i;
  if (!n) return int(seed % uint32_t(RecipeCount));
  return list[mix32(seed) % uint32_t(n)];
}
void byteDrawStates(BytePatch &p, uint32_t seed) {
  // a cube of three features: bit 0 the sound (two pads), bit 1 short / long, bit 2 low / high
  const auto &R = Recipes[std::clamp(int(p.recipe), 0, RecipeCount - 1)];
  uint32_t s = mix32(seed ^ 0x5be0cd19u) | 1;
  const int padA = pick(s, 0, 11), padB = (padA + pick(s, 1, 11)) % 12;
  const int pLo = pick(s, R.pitchLo, (R.pitchLo + R.pitchHi) / 2), pHi = pick(s, (R.pitchLo + R.pitchHi + 1) / 2, R.pitchHi);
  const int eLo = pick(s, R.envLo, (R.envLo + R.envHi) / 2), eHi = pick(s, (R.envLo + R.envHi + 1) / 2, R.envHi);
  const int gLo = pick(s, R.gateLo, (R.gateLo + R.gateHi) / 2), gHi = pick(s, (R.gateLo + R.gateHi + 1) / 2, R.gateHi);
  for (int i = 0; i < ByteStates; ++i) {
    auto &x = p.st[size_t(i)];
    x[SpPad] = int16_t((i & 1) ? padB : padA);
    if (uni(s) < .25f) x[SpPad] = int16_t(pick(s, 0, 11));   // now and then a third sound
    x[SpPitch] = int16_t((i & 4) ? pHi : pLo);
    x[SpEnvelope] = int16_t((i & 2) ? eHi : eLo);
    x[SpGate] = int16_t((i & 2) ? gHi : gLo);
    x[SpLevel] = int16_t(pick(s, 70, 100));
    x[SpPan] = int16_t(pick(s, -20, 20));
    x[SpReverb] = int16_t(pick(s, 0, R.revHi));
    x[SpEcho] = int16_t(uni(s) < .5f ? 0 : pick(s, 0, R.echoHi));
  }
  // CHAIN: two or three ways out of each state
  for (int i = 0; i < ByteStates; ++i) {
    auto &w = p.chain[size_t(i)];w.fill(0);
    const int ways = pick(s, 2, 3);
    for (int k = 0; k < ways; ++k) w[size_t(pick(s, 0, ByteStates - 1))] += uint8_t(pick(s, 1, 9));
  }
}
void byteDraw(BytePatch &p, uint32_t seed, int recipe) {
  uint32_t s = mix32(seed ^ 0x6a09e667u) | 1;
  if (recipe < 0) recipe = pick(s, 0, RecipeCount - 1);
  const auto &R = Recipes[std::clamp(recipe, 0, RecipeCount - 1)];
  const auto hist = p.hist;const int histN = p.histN, histAt = p.histAt;const uint32_t old = p.code;
  p = BytePatch{};
  p.hist = hist; p.histN = histN; p.histAt = histAt;
  p.recipe = int16_t(recipe);
  for (int k = 0; k < ByteParams; ++k) p.v[size_t(k)] = int16_t(ParamRange[k].def);
  for (auto &x : p.st) for (int k = 0; k < ByteStateParams; ++k) x[size_t(k)] = int16_t(StateRange[k].def);
  p.code = next(s); if (!p.code) p.code = 1;
  if (old && histN == 0) { p.hist[0] = old; p.histN = 1; p.histAt = 0; }
  pushHistory(p);
  p.v[YpAlg] = int16_t(R.alg);
  p.v[YpGen] = int16_t(R.gen); p.v[YpSource] = int16_t(R.source); p.v[YpSteps] = int16_t(R.steps);
  p.v[YpStereo] = int16_t(pick(s, 30, 70));
  p.v[YpLoop] = int16_t(pick(s, 1, 3)); p.v[YpEvolve] = int16_t(pick(s, 20, 60)); p.v[YpWander] = int16_t(pick(s, 0, 25));
  byteDrawStates(p, next(s));
  byteDrawRhythm(p, next(s));
  for (int i = 0; i < ByteLoopMax; ++i) p.step[size_t(i)].state = int8_t(pick(s, 0, ByteStates - 1));
}
void byteCalm(BytePatch &p) { p.v[YpEvolve] = int16_t(5 + p.v[YpEvolve] / 6); p.v[YpWander] = 0; }
void byteApplyFeel(BytePatch &, const HolosFeel &) {}   // (the DENSITY is read as it plays; COMPLEXITY and RATCHETS too)
void byteDrawRhythm(BytePatch &p, uint32_t seed, const HolosFeel *feel) {
  const float density = feel ? feelBreakShare(feel->density) : .3f;
  const bool structured = feel && feelStructured(feel->complexity, seed);   // the GROOVE nearly whole: few slices moved, fewer split
  const int len = byteLength(p);
  const uint32_t was = p.seed ? byteHits(p, density) : 0;
  const BytePatch keep = p;
  uint32_t s = mix32(seed ^ 0x3c6ef372u) | 1;
  BytePatch best = p;float bestD = -1;
  for (int tries = 0; tries < 24; ++tries) {
    p = keep;
    p.seed = next(s) | 1;
    // the generator's shape too (its kind kept: the recipe's), now and then another
    if (tries > 6 && uni(s) < .3f) p.v[YpGen] = int16_t(pick(s, 0, ByteGens - 1));
    p.v[YpForm] = int16_t(pick(s, 0, ByteGrooves - 1)); p.v[YpA] = int16_t(pick(s, 15, 75)); p.v[YpB] = int16_t(pick(s, 5, 60));
    if (structured) { p.v[YpA] = int16_t(pick(s, 0, tries < 12 ? 10 : 20)); p.v[YpB] = int16_t(pick(s, 0, tries < 12 ? 20 : 35)); }
    if (!keep.seed) break;
    const float d = rhythmDistance(was, len, byteHits(p, density), len);
    if (d >= (tries < 12 ? std::max(RhythmNew, .68f) : RhythmNew)) return;   // (aim higher first: a press should sound new)
    if (d > bestD) { bestD = d; best = p; }
    if (tries == 23) p = best;
  }
}
void byteVary(BytePatch &p, uint32_t seed, float amount) {
  uint32_t s = mix32(seed ^ 0x1f83d9abu) | 1;
  for (auto &x : p.st)
    for (int k = SpPitch; k < ByteStateParams; ++k) {
      const auto &r = StateRange[k];const int span = r.hi - r.lo;
      x[size_t(k)] = clampTo(r, x[size_t(k)] + int(std::lround((uni(s) * 2 - 1) * amount * span * .35f)));
    }
  if (uni(s) < amount) { auto &x = p.st[size_t(pick(s, 0, ByteStates - 1))]; x[SpPad] = int16_t(pick(s, 0, 11)); }
}
void byteDrawSection(BytePatch &p, int section, uint32_t seed) {
  uint32_t s = mix32(seed ^ 0x9b05688cu) | 1;
  switch (section) {
  case BsecCode: p.code = next(s); if (!p.code) p.code = 1; pushHistory(p); break;
  case BsecSound: p.v[YpAlg] = int16_t(pick(s, 0, 3)); p.v[YpStereo] = int16_t(pick(s, 20, 90)); p.v[YpTranspose] = int16_t(pick(s, -5, 5)); break;
  case BsecBits: p.v[YpGen] = int16_t(pick(s, 0, ByteGens - 1)); p.v[YpEvolve] = int16_t(pick(s, 10, 70)); p.v[YpLoop] = int16_t(pick(s, 1, 4)); byteDrawRhythm(p, next(s)); break;
  case BsecStates: byteDrawStates(p, next(s)); break;
  default:
    p.v[YpSource] = int16_t(pick(s, 0, ByteSources - 1)); p.v[YpWander] = int16_t(pick(s, 0, 60));
    for (auto &st : p.step) { st.state = int8_t(pick(s, 0, ByteStates - 1)); st.lock = uni(s) < .1f; st.glide = uni(s) < .2f; }
    break;
  }
}

// ---- BITSTREAM
namespace {
// The GROOVES: a bar's skeleton (K kick, S snare, k and s their ghosts), and how much each leans to triplets and to
// 32nds. Common break and club patterns, laid on sixteen steps and stretched to the loop.
struct Groove { const char *name, *pat; float triplet, drill; };
const Groove Grooves[ByteGrooves] = {
  {"BREAK", "K...S.....K.S...", 1, 1},      {"JUNGLE", "K.k.S..s.sK.S..s", 1, 1.5f},  {"2-STEP", "K...S..K....S.k.", 1.5f, 1},
  {"HALFTIME", "K..k..k.S.....k.", 1, 1},   {"FOOTWORK", "K..K..K.S.kK..K.", 2, 1},   {"DEMBOW", "K..SK.S.K..SK.S.", 1, 1},
  {"BROKEN", "K...S.K..k...S..", 1.5f, 1},  {"DRILL", "K...S.....K.SKs.", 1, 3},      {"ELECTRO", "K...S..K..K.S...", .5f, 1},
  {"SKIP", "K....K..S..K..S.", 1, 1},       {"LIMP", "K..S.K..S.K..S..", 1, 1},       {"SEVENS", "K...S..K...K..S.", 1, 1.5f},
  {"CLAVE", "K..K..K...S.S...", 1.5f, 1},   {"SHUFFLE", "K...S.....K.S...", 5, .5f},  {"STOMP", "K.K.S...KK..S...", .5f, 1},
  {"SCATTER", "K.....S..K.s.S..", 2, 2},
};
// The GENERATOR's material for a pass: a score and a value (0 .. 7) per step. EVOLVE changes it pass by pass.
void material(const BytePatch &p, int g, uint8_t *score, uint8_t *value) {
  const int len = byteLength(p);
  const uint32_t seed = p.seed | 1, h = mix32(seed ^ 0xb5297a4du);
  const int evolve = p.v[YpEvolve], A = 1 + int(h % 15), B = 1 + int((h >> 4) % 15), form = int((h >> 8) % 12);
  switch (p.v[YpGen]) {
  case BgShift: {   // a register rolled along the steps; EVOLVE flips bits on every later pass
    const int L = 5 + int((h >> 12) % 11);const uint32_t mask = (1u << L) - 1;
    uint32_t reg = (seed >> 3) & mask;if (!reg) reg = 1;
    const int tap = form % L;
    for (int gg = 0; gg <= g; ++gg)
      for (int i = 0; i < len; ++i) {
        uint32_t bit = (reg >> (L - 1) ^ reg >> (tap ? tap - 1 : 0)) & 1;
        if (gg > 0 && evolve > 0 && (evolve >= 100 || int(mix32(seed ^ uint32_t(gg * 7919 + i * 104729)) % 100u) < evolve)) bit ^= 1;
        reg = ((reg << 1) | bit) & mask;
        if (gg == g) {
          const uint32_t r = ((reg >> tap) | (reg << (L - tap))) & mask;
          score[i] = uint8_t(L >= 8 ? (r >> (L - 8)) & 255 : (r << (8 - L)) & 255);
          value[i] = uint8_t((r >> 1) & 7);
        }
      }
    break;
  }
  case BgRule: {   // a cellular automaton over the steps; a generation every pass EVOLVE lets
    const int rule = Rules[form];
    const uint32_t full = len >= 32 ? 0xffffffffu : (1u << len) - 1;
    auto start = [&] { uint32_t w = 0, s = seed;const int cells = std::clamp(A, 1, len);
      for (int c = 0, guard = 0; c < cells && guard < 256; ++guard) { const int at = int(next(s) % uint32_t(len)); if (!(w >> at & 1)) { w |= 1u << at; ++c; } } return w; };
    auto gen = [&](uint32_t w) {
      uint32_t o2 = 0;
      for (int i = 0; i < len; ++i) {
        const int l = int(w >> ((i + 1) % len) & 1), c = int(w >> i & 1), r = int(w >> ((i + len - 1) % len) & 1);
        if (rule >> (l << 2 | c << 1 | r) & 1) o2 |= 1u << i;
      }
      return o2 & full;
    };
    uint32_t w = start();
    for (int b = 0; b < 1 + B / 5; ++b) { w = gen(w); if (!w) w = start(); }
    for (int gg = 1; gg <= g; ++gg)
      if (evolve >= 100 || int(mix32(seed ^ uint32_t(gg * 2654435761u)) % 100u) < evolve) { w = gen(w); if (!w) w = start(); }
    for (int i = 0; i < len; ++i) {
      const int l = int(w >> ((i + 1) % len) & 1), c = int(w >> i & 1), r = int(w >> ((i + len - 1) % len) & 1);
      value[i] = uint8_t(l << 2 | c << 1 | r);
      score[i] = uint8_t(c * 160 + value[i] * 12 + (mix32(seed + uint32_t(i)) & 15));
    }
    break;
  }
  default: {   // BYTE: a bytebeat formula on the step's count; EVOLVE moves the count along on every pass
    const uint32_t shiftBy = uint32_t((len * evolve + 50) / 100);
    for (int i = 0; i < len; ++i) {
      const uint32_t t = uint32_t(i) + uint32_t(g) * shiftBy + (seed & 255), a = uint32_t(A), b = uint32_t(B);
      uint32_t v;
      switch (form) {
      case 0: v = (t * a) & (t >> (b & 7)); break;
      case 1: v = (t ^ (t >> (b & 7))) * a; break;
      case 2: v = (t * a) >> (b & 7); break;
      case 3: v = ((t & a) * 37u) ^ (t >> (b & 7)); break;
      case 4: v = (t | (t >> (a & 7))) * b; break;
      case 5: v = t * ((t >> (a & 7)) & (t >> (b & 7))); break;
      case 6: v = ((t * a) & 255u) ^ ((t * b) >> 2); break;
      case 7: v = ((t >> (a & 7)) | (t << (b & 7))) ^ t; break;
      case 8: v = t * (((t >> (a & 7)) | (t >> (b & 7))) & 7u); break;
      case 9: v = ((t * a) % (b * 3u + 1u)) * 17u; break;
      case 10: v = (t ^ (t * a)) >> (b & 7); break;
      default: v = (t * t * a) >> (b & 7); break;
      }
      score[i] = uint8_t(v * 0x9du ^ (v >> 8));
      value[i] = uint8_t((t * a ^ (t >> (b & 7))) & 7);
    }
    break;
  }
  }
}
} // namespace
const char *byteGrooveName(int g) { return Grooves[std::clamp(g, 0, ByteGrooves - 1)].name; }

BytePass bytePassAt(const BytePatch &p, long long passNo, float density, float rolls) {
  BytePass o;
  const int len = byteLength(p);o.length = len;
  const int loop = byteLoopPasses(p);
  const int g = int(((passNo % loop) + loop) % loop);
  const uint32_t seed = p.seed | 1;
  const int evolve = p.v[YpEvolve];
  const float split = p.v[YpA] / 100.f, cut = p.v[YpB] / 100.f;
  density = std::clamp(density, 0.f, 1.f);
  const Groove &G = Grooves[std::clamp(int(p.v[YpForm]), 0, ByteGrooves - 1)];
  uint8_t s0[ByteLoopMax] = {}, v0[ByteLoopMax] = {}, sg[ByteLoopMax] = {}, vg[ByteLoopMax] = {};
  material(p, 0, s0, v0);
  if (g) material(p, g, sg, vg); else { std::copy(s0, s0 + len, sg); std::copy(v0, v0 + len, vg); }
  // the bits every choice reads: the generator's material at the step (pass 0's for the loop, this pass's for its edits)
  auto rb = [&](int i, uint32_t salt) { i = ((i % len) + len) % len; return mix32(seed ^ (uint32_t(s0[i]) << 8 | v0[i]) * 0x9e3779b9u ^ salt * 0x85ebca6bu ^ uint32_t(i) * 0xc2b2ae35u); };
  auto rg = [&](int i, uint32_t salt) { i = ((i % len) + len) % len; return mix32(seed ^ (uint32_t(sg[i]) << 8 | vg[i]) * 0x27d4eb2du ^ salt * 0x165667b1u ^ uint32_t(i + g * 977) * 0xd3a2646cu); };
  auto chance = [](uint32_t r, float p2) { return float(r % 10000u) < p2 * 10000.f; };
  // ---- the break: the GROOVE's kicks and snares, a hat layer as busy as the DENSITY, ghosts, pickups and glitches
  struct Src { float pos, vel;uint8_t role; };
  Src src[ByteHitsMax];int sn = 0;
  auto add = [&](float pos, uint8_t role, float vel) { if (sn < ByteHitsMax && pos >= 0 && pos < float(len)) src[sn++] = {pos, vel, role}; };
  char anchor[ByteLoopMax];std::fill(anchor, anchor + ByteLoopMax, '.');
  for (int k = 0; k < 16; ++k) {
    const char a = G.pat[k];if (a == '.') continue;
    const int at = std::clamp(k * len / 16, 0, len - 1);
    if (anchor[at] == '.' || a == 'K' || (a == 'S' && anchor[at] != 'K')) anchor[at] = a;
  }
  anchor[0] = 'K';
  // the hats: on a lattice of the draw's (the eighths, the off-beat sixteenths, dotted eighths against the bar, the
  // off-beat eighths, or 3-3-2) from a fifth of the DENSITY on; the steps in between the generator's best
  const int lattice = int(mix32(seed ^ 0x7f4a7c15u) % 5u);
  auto onLattice = [&](int i) { switch (lattice) { case 0: return i % 2 == 0; case 1: return i % 2 == 1; case 2: return i % 3 == 0; case 3: return i % 4 == 2; default: { const int m = i % 8; return m == 0 || m == 3 || m == 6; } } };
  int odd[ByteLoopMax], oddN = 0;
  for (int i = 0; i < len; ++i) {
    const char a = anchor[i];
    if (a == 'K') add(float(i), BrKick, 1.f);
    else if (a == 'S') { if (density >= .06f) add(float(i), BrSnare, .82f); }
    else if (a == 'k') { if (density >= .3f || (rb(i, 3) & 3) == 0) add(float(i), BrGhostKick, .66f); }
    else if (a == 's') { if (density >= .3f || (rb(i, 5) & 3) == 0) add(float(i), BrGhostSnare, .45f); }
    if (a == 'K' || a == 'S') continue;
    if (onLattice(i)) { if (density >= .2f || chance(rb(i, 7), density * 3)) add(float(i), BrHat, a == '.' ? .55f : .4f); }
    else odd[oddN++] = i;
  }
  std::sort(odd, odd + oddN, [&](int a, int b) { return (uint32_t(s0[a]) << 24 | rb(a, 9) >> 8) > (uint32_t(s0[b]) << 24 | rb(b, 9) >> 8); });
  const int oddWant = int(std::lround(std::clamp((density - .2f) / .8f, 0.f, 1.f) * oddN));
  for (int j = 0; j < oddWant; ++j) { const int i = odd[j]; add(float(i), (rb(i, 13) & 7) == 0 ? BrGlitch : (rb(i, 13) & 7) < 3 ? BrGhost : BrHat, .44f); }
  for (int i = 0; i < len; ++i)   // a 32nd pickup into the snares, ghost snares in the gaps
    if (anchor[i] == 'S' && density >= .4f && chance(rb(i, 17), .35f + .5f * density)) add(float(i) - .5f, BrGhostSnare, .4f);
  for (int i = 1; i < len; ++i) if (anchor[i] == '.' && density >= .45f && chance(rb(i, 19), .25f * density)) add(float(i) + .5f, BrGhost, .36f);
  std::sort(src, src + sn, [](const Src &a, const Src &b) { return a.pos < b.pos; });
  // ---- the slices: the loop cut into pieces of one to four steps; each plays a piece of the break: its own (the
  // first always), another (CUT), faster or slower (SPLIT: 2 for 32nds, 1.5 and 3 for triplets, a half), or backwards
  struct Slice { int start, len, from;float rate;bool back, fill; };
  Slice sl[ByteLoopMax];int sls = 0;
  for (int i = 0; i < len;) {
    static const int lens[9] = {1, 2, 2, 2, 2, 3, 4, 4, 4};
    const int l = std::min(len - i, lens[rb(i, 23) % 9u]);
    sl[sls++] = {i, l, i, 1.f, false, false};
    i += l;
  }
  auto decide = [&](Slice &x, uint32_t r1, uint32_t r2, uint32_t r3, float cutP, float splitP) {
    x.from = x.start; x.rate = 1; x.back = false;
    if (chance(r1, cutP)) {   // another piece of the break: most often one that starts on a hit (a snare's above all)
      int pick2 = int((r1 >> 14) % uint32_t(len));
      for (int t = 0; t < 4; ++t) { const int c = int((r1 >> (t * 5)) % uint32_t(len)); if (anchor[c] == 'S' || anchor[c] == 'K') { pick2 = c; break; } }
      x.from = pick2;
      x.back = chance(r3, .22f);
    }
    if (chance(r2, splitP)) {
      static const float rates[8] = {2, 2, 1.5f, 1.5f, 3, .5f, 2, 1.5f};
      x.rate = rates[(r2 >> 16) % 8u] * (G.triplet > 2 && ((r2 >> 20) & 1) ? .75f : 1.f);
      if (G.drill > 2 && ((r2 >> 22) & 1)) x.rate = 2;
    }
  };
  for (int c = 1; c < sls; ++c) decide(sl[c], rb(sl[c].start, 29), rb(sl[c].start, 31), rb(sl[c].start, 37), cut * .7f, split * .6f);
  // the pass's own edits (EVOLVE of the slices, where its bits differ); the phrase's last pass ends in a fill
  if (g > 0 && evolve > 0) {
    for (int c = 1; c < sls; ++c) {
      const int at = sl[c].start;
      if (sg[at] == s0[at] && vg[at] == v0[at]) continue;
      if (rg(at, 41) % 100u >= uint32_t(evolve)) continue;
      decide(sl[c], rg(at, 43), rg(at, 47), rg(at, 53), .3f + cut * .7f, .3f + split * .7f);
    }
    if (loop >= 2 && g == loop - 1) {
      static const int eighths[4] = {6, 6, 7, 5};
      const int from = std::max(1, len * eighths[rg(0, 59) % 4u] / 8);
      int snare = -1;for (int i = 0; i < len; ++i) if (anchor[i] == 'S') { snare = i; break; }
      for (int c = 1; c < sls; ++c) {
        if (sl[c].start < from) continue;
        static const float fr[4] = {2, 1.5f, 3, 2};
        sl[c].from = snare >= 0 ? snare : sl[c].start; sl[c].rate = fr[rg(sl[c].start, 61) % 4u]; sl[c].back = false; sl[c].fill = true;
      }
    }
  }
  // ---- the hits: each slice reads its piece of the break (wrapping round the loop) at its rate
  struct Out { float pos, vel;uint8_t role;int slice; };
  Out out[ByteHitsMax];int on = 0;
  for (int c = 0; c < sls && on < ByteHitsMax; ++c) {
    const Slice &x = sl[c];
    const float span = float(x.len) * x.rate;
    for (int lap = 0; lap < 4; ++lap)   // (a fast read can run past the loop's end: it wraps)
      for (int j = 0; j < sn && on < ByteHitsMax; ++j) {
        float u = src[j].pos + float(lap * len) - float(x.from);
        if (u < 0 || u >= span) continue;
        if (x.back) u = span - u - .5f * x.rate;
        if (u < 0) continue;
        const float pos = float(x.start) + u / x.rate;
        if (pos >= float(x.start + x.len)) continue;
        uint8_t role = src[j].role;float vel = src[j].vel;
        if (x.fill) { role = BrFill; vel = .62f + .38f * std::min(1.f, (pos - float(x.start) + float(c)) / float(len)); }
        else if (x.from != x.start || x.rate != 1) { if (role == BrKick && c) { role = BrGhostKick; vel = .82f; } if (x.rate > 1.4f) vel *= .9f; }
        out[on++] = {pos, vel, role, c};
      }
  }
  // drill rolls (RATCHETS on): a slice's last hit runs on to its end, faster and faster
  if (rolls > 0)
    for (int c = 0; c < sls; ++c) {
      if (!chance(rb(sl[c].start, 67), rolls * .35f)) continue;
      int lastI = -1;for (int i = 0; i < on; ++i) if (out[i].slice == c && (lastI < 0 || out[i].pos > out[lastI].pos)) lastI = i;
      if (lastI < 0) continue;
      const float t0 = out[lastI].pos, span = float(sl[c].start + sl[c].len) - t0;
      if (span < .5f) continue;
      const int k = 3 + int(rb(sl[c].start, 71) % 5u);
      for (int j = 1; j <= k && on < ByteHitsMax; ++j) out[on++] = {t0 + span * std::sqrt(float(j) / float(k + 1)), .5f + .45f * float(j) / float(k), BrRoll, c};
    }
  // ---- the hits, in time (ROTATE moves them round the loop; ghosts sit a hair late)
  const int rotate = std::clamp(int(p.v[YpRotate]), 0, len - 1);
  ByteHit tmp[ByteHitsMax];int n = 0;
  int sliceAt[ByteLoopMax];for (int c = 0; c < sls; ++c) sliceAt[c] = sl[c].start;
  for (int i = 0; i < on; ++i) {
    const auto &h = out[i];
    float pos = h.pos + ((h.role == BrGhost || h.role == BrGhostSnare) ? .06f : 0.f) + float(rotate);
    pos = std::fmod(pos, float(len));
    tmp[n].pos = pos; tmp[n].vel = h.vel; tmp[n].role = h.role; tmp[n].state = int8_t(h.slice);
    ++n;
  }
  std::stable_sort(tmp, tmp + n, [](const ByteHit &a, const ByteHit &b) { return a.pos < b.pos; });
  // (two hits a hair apart: the first kept)
  int m = 0;for (int i = 0; i < n; ++i) if (!m || tmp[i].pos - tmp[m - 1].pos > .08f) tmp[m++] = tmp[i];
  n = m;
  for (int i = 0; i < n; ++i) tmp[i].dur = std::clamp((i + 1 < n ? tmp[i + 1].pos : float(len) + (n ? tmp[0].pos : 0.f)) - tmp[i].pos, .25f, 4.f);
  // ---- the STATES: each step's from its SOURCE; each hit's from its role (ROLE), its step, or the CHAIN
  const int source = p.v[YpSource];
  int order[ByteStates];for (int i = 0; i < ByteStates; ++i) order[i] = i;
  std::stable_sort(order, order + ByteStates, [&](int a, int b) { return p.st[size_t(a)][SpPitch] * 16 + p.st[size_t(a)][SpPad] < p.st[size_t(b)][SpPitch] * 16 + p.st[size_t(b)][SpPad]; });
  uint32_t cs = mix32(seed ^ uint32_t(g * 0x27d4eb2d)) | 1;
  int prev = int(cs % ByteStates);
  for (int i = 0; i < len; ++i) {
    const int src = (i - rotate + len) % len;
    int st;
    if (p.step[size_t(i)].lock || source == BsSteps) st = p.step[size_t(i)].state;
    else if (source == BsBits) st = vg[src];
    else if (source == BsGray) { const uint32_t n2 = uint32_t(g * len + i);st = int((n2 ^ (n2 >> 1)) & 7); }
    else if (source == BsRole) st = order[std::min(7, int(vg[src]) )];
    else {
      const auto &w = p.chain[size_t(prev)];int sum = 0;for (int j = 0; j < ByteStates; ++j) sum += w[size_t(j)];
      if (sum <= 0 || int(next(cs) % 100u) < p.v[YpWander]) st = int(next(cs) % ByteStates);
      else { int r = int(next(cs) % uint32_t(sum));st = 0;for (int j = 0; j < ByteStates; ++j) { r -= w[size_t(j)]; if (r < 0) { st = j; break; } } }
      prev = st;
    }
    o.state[size_t(i)] = int8_t(std::clamp(st, 0, ByteStates - 1));
  }
  int fillRank = 0, last = order[0];prev = int(cs % ByteStates);
  for (int i = 0; i < n; ++i) {
    auto &h = tmp[i];
    const int step = std::clamp(int(h.pos), 0, len - 1), c = h.state;
    const int at = sliceAt[std::clamp(c, 0, sls - 1)];
    int st;
    if (p.step[size_t(step)].lock) st = p.step[size_t(step)].state;
    else if (source == BsRole) {
      const uint32_t r = rb(at, 61 + uint32_t(h.role));
      switch (h.role) {
      case BrKick: st = order[r % 2u]; break;
      case BrGhostKick: st = order[0]; break;
      case BrSnare: st = order[3 + r % 2u]; break;
      case BrGhostSnare: st = order[3]; break;
      case BrHat: st = order[5 + (r ^ uint32_t(i & 1) * 0x51u) % 3u]; break;
      case BrGhost: st = order[2 + r % 4u]; break;
      case BrFill: st = order[std::min(7, 1 + fillRank++ * 6 / 8)]; break;
      case BrRoll: st = last; break;
      default: st = int(r % ByteStates); break;
      }
      if (h.role != BrRoll && p.v[YpWander] > 0 && int(rg(step, 67 + uint32_t(i)) % 100u) < p.v[YpWander] / 2) st = int(rg(step, 71 + uint32_t(i)) % ByteStates);
    } else if (source == BsChain) {
      const auto &w = p.chain[size_t(prev)];int sum = 0;for (int j = 0; j < ByteStates; ++j) sum += w[size_t(j)];
      if (sum <= 0 || int(next(cs) % 100u) < p.v[YpWander]) st = int(next(cs) % ByteStates);
      else { int r = int(next(cs) % uint32_t(sum));st = 0;for (int j = 0; j < ByteStates; ++j) { r -= w[size_t(j)]; if (r < 0) { st = j; break; } } }
      prev = st;
    } else st = o.state[size_t(step)];
    h.state = int8_t(std::clamp(st, 0, ByteStates - 1));
    last = h.state;
  }
  // ---- the pass: its hits, each step's first hit and its STATE
  o.count = n;
  int k = 0;
  for (int i = 0; i < len; ++i) {
    o.first[size_t(i)] = uint8_t(k);
    bool firstHit = true;
    while (k < n && int(tmp[k].pos) <= i) {
      o.hit[size_t(k)] = tmp[k];
      o.hits |= 1u << i;
      if (tmp[k].role == BrKick || tmp[k].role == BrSnare) o.accents |= 1u << i;
      if (firstHit) { o.state[size_t(i)] = tmp[k].state; firstHit = false; }
      ++k;
    }
  }
  o.first[size_t(len)] = uint8_t(k);
  return o;
}
uint32_t byteHits(const BytePatch &p, float density) { return bytePassAt(p, 0, density).hits; }
} // namespace amalthea
