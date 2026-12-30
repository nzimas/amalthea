// MEKANOS's controls, recipes and draws (mekanos.hpp).
//
// A row is a whole kit (owner, after the first build: one sound a row brought too little; the ONO-SENDAI plays a full
// pattern from one voice by giving each step its own sound). A recipe names up to six KINDS of sound (a kick, a hat, a
// drone ...); the draw makes each a sound of the kit from its kind's ranges, and the rhythm's ranks hand them out: the
// first bones the anchors, the next the accents, the flesh the fills, and now and then a long sound that rings under
// the rest. Not only short hits: drones, pads, bowls and sweeps ring for seconds.
//
// How a pattern is drawn follows what Autechre and Richard Devine have said of their own ways (docs/DRUMATIC.md,
// MEKANOS): a rhythm has bones (an anchor, a Euclidean spread flexed by a step, a bouncing cluster, or a sparse walk
// that seldom puts two hits side by side) and flesh around them, and DENSITY takes the flesh away first; a row plays a
// small palette of models, moving between them by a sticky Markov walk, never all 47 at once; a step's decay, TIMBRE
// and COLOR move together (a shorter hit is a brighter one), not each by its own die; rolls are shaped (faster or
// slower, a pitch on each hit); a row may listen to the rows beside it. The recipes are MEKANOS's own.
#include "mekanos.hpp"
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
int pick(uint32_t &s, int n) { return n > 0 ? int((uint64_t(next(s)) * uint32_t(n)) >> 32) : 0; }
int16_t knobOf(float x) { return int16_t(std::clamp(int(std::lround(x * MekanosKnob)), 0, MekanosKnob)); }
float q(const MekanosPatch &p, int k) { return p.v[size_t(k)] / float(MekanosKnob); }
std::string fmt(const char *f, double v) { char b[32]; std::snprintf(b, sizeof b, f, v); return b; }

// the models, by the module's own order
enum : int8_t { CSAW, MORPH, SAWSQ, FOLD, BUZZ, SQSUB, SAWSUB, SQSYNC, SAWSYNC, S3SAW, S3SQ, S3TRI, S3SINE, RING, SWARM, COMB, TOY,
                FLP, FPK, FBP, FHP, VOSIM, VOWEL, FOF, HARM, FM, FBFM, CHAOS, PLUCK, BOWED, BLOWN, FLUTE, BELL, DRUM, KICK, CYMBAL, SNARE,
                WTBL, WMAP, WLINE, WPARA, NOISE, TWIN, CLOCKED, CLOUD, PARTICLE, DATA };
const char *const ModelNames[MekanosModels] = {
  "CSAW", "MORPH", "SAW SQUARE", "FOLD", "BUZZ", "SQUARE SUB", "SAW SUB", "SQUARE SYNC", "SAW SYNC", "TRIPLE SAW", "TRIPLE SQUARE",
  "TRIPLE TRI", "TRIPLE SINE", "RING", "SWARM", "COMB", "TOY", "FILTER LP", "FILTER PEAK", "FILTER BP", "FILTER HP", "VOSIM", "VOWEL",
  "FOF", "HARMONICS", "FM", "FEEDBACK FM", "CHAOS FM", "PLUCK", "BOWED", "BLOWN", "FLUTE", "BELL", "DRUM", "KICK", "CYMBAL", "SNARE",
  "WAVETABLE", "WAVE MAP", "WAVE LINE", "PARAPHONIC", "NOISE", "TWIN PEAKS", "CLOCKED", "CLOUD", "PARTICLE", "DATA"};

const char *const Names[MekanosParams] = {
  "MODEL", "NOTE", "FINE", "TIMBRE", "COLOR", "LEVEL",
  "ATTACK", "DECAY", "PITCH DECAY", "PITCH TIME", "BITS", "RATE",
  "LFO A", "LFO A RATE", "LFO A DEPTH", "LFO B", "LFO B RATE", "LFO B DEPTH",
  "CROSS 1 FROM", "CROSS 1 TO", "CROSS 1 DEPTH", "CROSS 2 FROM", "CROSS 2 TO", "CROSS 2 DEPTH",
  "STEPS", "HITS", "ROTATE", "CLOCK", "NUDGE", "YIELD",
  "ROLL", "ROLL CURVE", "ROLL PITCH", "ROLL SPEED",
  "CHAIN", "MUTATE", "CHAOS", "RULE WHEN", "RULE COUNT", "RULE DO", "SOUND", "VOICES", "CHANCE"};
const char *const Labels[MekanosParams] = {
  "MODEL", "NOTE", "FINE", "TIMBRE", "COLOR", "LEVEL",
  "ATTACK", "DECAY", "P DECAY", "P TIME", "BITS", "RATE",
  "LFO A", "RATE", "DEPTH", "LFO B", "RATE", "DEPTH",
  "FROM", "TO", "DEPTH", "FROM", "TO", "DEPTH",
  "STEPS", "HITS", "ROTATE", "CLOCK", "NUDGE", "YIELD",
  "ROLL", "CURVE", "PITCH", "SPEED",
  "CHAIN", "MUTATE", "CHAOS", "WHEN", "COUNT", "DO", "SOUND", "VOICES", "CHANCE"};
const char *const VoicesNames[MekanosVoicesModes] = {"OFF", "KIT", "ALL"};
// a sound's knobs, in their place in MekanosPatch::kit
const int SoundParam[MekanosSoundParams] = {MpModel, MpNote, MpFine, MpTimbre, MpColor, MpLevel, MpAttack, MpDecay, MpPitchAmt, MpPitchTime, MpBits, MpRate};
const char *const CrossNames[MekanosCrossTos] = {"PITCH", "TIMBRE", "COLOR", "DECAY", "MODEL", "ADDRESS", "LEVEL", "CRUSH"};
const char *const RuleNames[MekanosRuleDos] = {"SWAP", "MUTE", "RESTART", "REVERSE", "SHORT", "OCTAVE", "ROLL"};
const char *const LfoNames[MekanosLfoShapes + 1] = {"OFF", "SINE", "TRIANGLE", "RAMP", "SQUARE", "S+H", "DRIFT"};
const char *const BitNames[MekanosBits] = {"16", "12", "10", "8", "6", "5", "4"};
const char *const RateNames[MekanosRates] = {"44K", "22K", "15K", "11K", "7K", "5K", "4K"};
const char *const ClockNames[MekanosClocks] = {"1/2X", "2/3X", "3/4X", "1X", "5/4X", "4/3X", "3/2X", "2X"};
const float ClockRatios[MekanosClocks] = {.5f, 2.f / 3, .75f, 1, 1.25f, 4.f / 3, 1.5f, 2};

int stepsOf(int k) {
  switch (k) {
  case MpModel: return MekanosModels;
  case MpNote: return 128;
  case MpBits: return MekanosBits;
  case MpRate: return MekanosRates;
  case MpLfoA: case MpLfoB: return MekanosLfoShapes + 1;
  case MpRateA: case MpRateB: return HolosSyncDivisions;
  case MpX1From: case MpX2From: case MpRuleWhen: return 9;   // OFF, ROW 1 .. 8
  case MpX1To: case MpX2To: return MekanosCrossTos;
  case MpSteps: return MekanosLoopMax;                         // 1 .. 32
  case MpHits: return MekanosLoopMax + 1;                      // 0 .. 32
  case MpRotate: return MekanosLoopMax;
  case MpClock: return MekanosClocks;
  case MpRuleCount: return 15;                                 // 2 .. 16
  case MpRuleDo: return MekanosRuleDos;
  case MpSound: return MekanosSounds;
  case MpVoices: return MekanosVoicesModes;
  default: return 0;
  }
}
MekanosPatch defaults() {
  MekanosPatch o;
  o.v[MpModel] = CSAW; o.v[MpNote] = 48; o.v[MpFine] = 500; o.v[MpTimbre] = 500; o.v[MpColor] = 500; o.v[MpLevel] = 700;
  o.v[MpDecay] = 450; o.v[MpPitchAmt] = 500; o.v[MpPitchTime] = 300;
  o.v[MpRateA] = 6; o.v[MpDepthA] = 300; o.v[MpRateB] = 4; o.v[MpDepthB] = 300;
  o.v[MpX1Depth] = 500; o.v[MpX2Depth] = 500; o.v[MpX1To] = MxTimbre; o.v[MpX2To] = MxPitch;
  o.v[MpSteps] = 15; o.v[MpHits] = 5; o.v[MpClock] = 3;
  o.v[MpRollCurve] = 500; o.v[MpRollPitch] = 500; o.v[MpRollSpeed] = 500; o.v[MpChaos] = 700; o.v[MpRuleCount] = 2;
  o.v[MpChance] = 300;
  for (int i = 0; i < MekanosLoopMax; ++i) o.step[size_t(i)].rank = int8_t(i);
  o.sounds = 1;
  for (auto &k : o.kit) for (int i = 0; i < MekanosSoundParams; ++i) k[size_t(i)] = o.v[size_t(SoundParam[i])];
  return o;
}
} // namespace

// ---------------------------------------------------------------- the kit
int mekanosSoundSlot(int k) { for (int i = 0; i < MekanosSoundParams; ++i) if (SoundParam[i] == k) return i; return -1; }
void mekanosShowSound(MekanosPatch &p, int sound) {
  sound = std::clamp(sound, 0, std::max(1, int(p.sounds)) - 1);
  p.v[MpSound] = int16_t(sound);
  for (int i = 0; i < MekanosSoundParams; ++i) p.v[size_t(SoundParam[i])] = p.kit[size_t(sound)][size_t(i)];
}
int mekanosSoundValue(const MekanosPatch &p, int sound, int k) {
  const int slot = mekanosSoundSlot(k);
  if (slot < 0) return p.v[size_t(std::clamp(k, 0, MekanosParams - 1))];
  return p.kit[size_t(std::clamp(sound, 0, MekanosSounds - 1))][size_t(slot)];
}

// ---------------------------------------------------------------- the controls
const char *mekanosParamName(int k) { return k >= 0 && k < MekanosParams ? Names[k] : ""; }
const char *mekanosParamLabel(int k) { return k >= 0 && k < MekanosParams ? Labels[k] : ""; }
int mekanosParamSteps(int k) { return stepsOf(k); }
bool mekanosParamCentred(int k) { return k == MpFine || k == MpPitchAmt || k == MpX1Depth || k == MpX2Depth || k == MpRollCurve || k == MpRollPitch; }
const char *mekanosModelName(int m) { return ModelNames[std::clamp(m, 0, MekanosModels - 1)]; }
const char *mekanosClockName(int c) { return ClockNames[std::clamp(c, 0, MekanosClocks - 1)]; }
float mekanosClockRatio(int c) { return ClockRatios[std::clamp(c, 0, MekanosClocks - 1)]; }
int mekanosLength(const MekanosPatch &p) { return std::clamp(int(p.v[MpSteps]) + 1, 1, MekanosLoopMax); }
int mekanosHits(const MekanosPatch &p) { return std::clamp(int(p.v[MpHits]), 0, mekanosLength(p)); }
float mekanosDecayMs(int k) { return 6.f * std::pow(4000.f / 6.f, std::clamp(k, 0, MekanosKnob) / 1000.f); }
float mekanosAttackMs(int k) { const float x = std::clamp(k, 0, MekanosKnob) / 1000.f; return 2000.f * x * x * x; }   // (to 2 s: pads and drones swell)
float mekanosPitchTimeMs(int k) { return 2.f * std::pow(600.f, std::clamp(k, 0, MekanosKnob) / 1000.f); }
float mekanosPitchSemis(int k) { return (std::clamp(k, 0, MekanosKnob) - 500) * .06f; }
float mekanosRollSpeed(int k) { return 16.f + 32.f * std::clamp(k, 0, MekanosKnob) / 1000.f; }
std::string mekanosParamText(const MekanosPatch &p, int k, int row) {
  const int v = p.v[size_t(std::clamp(k, 0, MekanosParams - 1))];
  auto pct = [&] { return std::to_string(v / 10) + "%"; };
  auto from = [&] { return v <= 0 ? std::string("OFF") : v - 1 == row ? std::string("SELF") : "ROW " + std::to_string(v); };
  auto ms = [](float m) { return m >= 1000 ? fmt("%.2f S", m / 1000) : m >= 10 ? fmt("%.0f MS", m) : fmt("%.1f MS", m); };
  auto signedPct = [&] { const int x = (v - 500) / 5; return (x > 0 ? "+" : "") + std::to_string(x) + "%"; };
  switch (k) {
  case MpModel: return mekanosModelName(v);
  case MpNote: { static const char *n[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"}; return std::string(n[v % 12]) + std::to_string(v / 12 - 1); }
  case MpFine: { const int c = (v - 500) / 5; return (c > 0 ? "+" : "") + std::to_string(c) + " CENTS"; }
  case MpAttack: return ms(mekanosAttackMs(v));
  case MpDecay: return ms(mekanosDecayMs(v));
  case MpPitchAmt: { const float s = mekanosPitchSemis(v); return std::fabs(s) < .05f ? std::string("NONE") : fmt(s > 0 ? "+%.1f ST" : "%.1f ST", s); }
  case MpPitchTime: return ms(mekanosPitchTimeMs(v));
  case MpBits: return std::string(BitNames[std::clamp(v, 0, MekanosBits - 1)]) + " BITS";
  case MpRate: return RateNames[std::clamp(v, 0, MekanosRates - 1)];
  case MpLfoA: case MpLfoB: return LfoNames[std::clamp(v, 0, MekanosLfoShapes)];
  case MpRateA: case MpRateB: return holosSyncName(v);
  case MpX1From: case MpX2From: case MpRuleWhen: return from();
  case MpX1To: case MpX2To: return CrossNames[std::clamp(v, 0, MekanosCrossTos - 1)];
  case MpX1Depth: case MpX2Depth: case MpRollCurve: return signedPct();
  case MpRollPitch: { const float s = (v - 500) * .024f; return std::fabs(s) < .05f ? std::string("NONE") : fmt(s > 0 ? "+%.1f ST" : "%.1f ST", s); }
  case MpRollSpeed: return fmt("%.0f / S", mekanosRollSpeed(v));
  case MpSteps: return std::to_string(mekanosLength(p));
  case MpHits: return std::to_string(mekanosHits(p));
  case MpRotate: return std::to_string(v);
  case MpClock: return mekanosClockName(v);
  case MpYield: return v ? fmt("%.0f MS", v * .06) : std::string("OFF");
  case MpRuleCount: return std::to_string(v + 2) + " HITS";
  case MpRuleDo: return RuleNames[std::clamp(v, 0, MekanosRuleDos - 1)];
  case MpSound: return std::to_string(v + 1) + " OF " + std::to_string(int(p.sounds));
  case MpVoices: return VoicesNames[std::clamp(v, 0, MekanosVoicesModes - 1)];
  default: return pct();
  }
}
float mekanosBar(const MekanosPatch &p, int k) {
  const int s = stepsOf(k), v = p.v[size_t(std::clamp(k, 0, MekanosParams - 1))];
  if (s) return s > 1 ? std::clamp(v / float(s - 1), 0.f, 1.f) : 0.f;
  return std::clamp(v / float(MekanosKnob), 0.f, 1.f);
}
void mekanosSet(MekanosPatch &p, int k, int value) {
  if (k < 0 || k >= MekanosParams) return;
  if (k == MpSound) { mekanosShowSound(p, value); return; }
  const int s = stepsOf(k);
  const int was = p.v[size_t(k)];
  p.v[size_t(k)] = int16_t(s ? std::clamp(value, 0, s - 1) : std::clamp(value, 0, MekanosKnob));
  if (k == MpSteps || k == MpRotate) p.v[MpRotate] = int16_t(p.v[MpRotate] % mekanosLength(p));
  if (k == MpSteps && p.v[MpSteps] != was) {   // the steps in the loop ranked 0 .. length - 1 again, in their order (the rest after)
    const int len = mekanosLength(p);int order[MekanosLoopMax];
    for (int i = 0; i < MekanosLoopMax; ++i) order[i] = i;
    std::stable_sort(order, order + MekanosLoopMax, [&](int a, int b) { const bool ia = a < len, ib = b < len; if (ia != ib) return ia; return p.step[size_t(a)].rank < p.step[size_t(b)].rank; });
    for (int r = 0; r < MekanosLoopMax; ++r) p.step[size_t(order[r])].rank = int8_t(r);
  }
  const int slot = mekanosSoundSlot(k);   // a sound's knob: the sound shown turns
  if (slot >= 0) p.kit[size_t(std::clamp(int(p.v[MpSound]), 0, MekanosSounds - 1))][size_t(slot)] = p.v[size_t(k)];
}
void mekanosStep(MekanosPatch &p, int k, int d, bool coarse) {
  if (k < 0 || k >= MekanosParams || !d) return;
  const int s = stepsOf(k);
  if (s) {
    const bool wrap = k == MpModel || k == MpLfoA || k == MpLfoB || k == MpX1To || k == MpX2To || k == MpRuleDo || k == MpRotate || k == MpSound || k == MpVoices;
    const int at = p.v[size_t(k)] + d * (coarse && s > 12 ? (s == 128 ? 12 : 4) : 1);
    const int lim = k == MpRotate ? mekanosLength(p) : k == MpSound ? std::max(1, int(p.sounds)) : s;
    mekanosSet(p, k, wrap ? (at % lim + lim) % lim : std::clamp(at, 0, s - 1));
  } else mekanosSet(p, k, p.v[size_t(k)] + d * (coarse ? 100 : 20));
}
void mekanosCheck(MekanosPatch &p) {
  p.sounds = int8_t(std::clamp(int(p.sounds), 1, MekanosSounds));
  for (auto &snd : p.kit)
    for (int i = 0; i < MekanosSoundParams; ++i) {
      const int st = stepsOf(SoundParam[i]);
      snd[size_t(i)] = int16_t(st ? std::clamp(int(snd[size_t(i)]), 0, st - 1) : std::clamp(int(snd[size_t(i)]), 0, MekanosKnob));
    }
  for (int k = 0; k < MekanosParams; ++k) if (k != MpSound && mekanosSoundSlot(k) < 0) mekanosSet(p, k, p.v[size_t(k)]);
  mekanosShowSound(p, p.v[MpSound]);
  if (!(p.bent.bendHz >= 20 && p.bent.bendHz <= 20000)) p.bent = BentPatch{};   // (a damaged file: BENT's default)
  p.bentPreset = int8_t(std::clamp(int(p.bentPreset), 0, bentPresets()));
  for (auto &st : p.step) {
    st.rank = int8_t(std::clamp(int(st.rank), 0, MekanosLoopMax - 1));
    st.model = int8_t(std::clamp(int(st.model), -1, MekanosModels - 1));
    st.note = int8_t(std::clamp(int(st.note), -36, 36));
    st.roll = int8_t(std::clamp(int(st.roll), 0, 12));
    st.nudge = int8_t(std::clamp(int(st.nudge), -100, 100));
    for (int16_t *x : {&st.decay, &st.pitch, &st.timbre, &st.color}) *x = int16_t(*x < 0 ? -1 : std::min(int(*x), MekanosKnob));
    st.sound = int8_t(std::clamp(int(st.sound), 0, p.sounds - 1));
  }
  p.recipe = int16_t(std::clamp(int(p.recipe), 0, mekanosRecipes() - 1));
}
bool mekanosLockable(int k) { return k == MpModel || k == MpNote || k == MpTimbre || k == MpColor || k == MpDecay || k == MpPitchAmt; }
void mekanosLock(MekanosPatch &p, int slot, int k, int value) {
  const int len = mekanosLength(p);
  auto &st = p.step[size_t(((slot - p.v[MpRotate]) % len + len) % len)];
  const int16_t knob = int16_t(std::clamp(value, 0, MekanosKnob));
  switch (k) {
  case MpModel: st.model = int8_t(std::clamp(value, 0, MekanosModels - 1)); break;
  case MpNote: st.note = int8_t(std::clamp(value - mekanosSoundValue(p, st.sound, MpNote), -36, 36)); break;
  case MpTimbre: st.timbre = knob; break;
  case MpColor: st.color = knob; break;
  case MpDecay: st.decay = knob; break;
  case MpPitchAmt: st.pitch = knob; break;
  default: break;
  }
}
int mekanosLockValue(const MekanosPatch &p, int slot, int k) {
  const int len = mekanosLength(p);
  const auto &st = p.step[size_t(((slot - p.v[MpRotate]) % len + len) % len)];
  auto of = [&](int kk) { return mekanosSoundValue(p, st.sound, kk); };   // (the step's sound's own knob)
  switch (k) {
  case MpModel: return st.model >= 0 ? st.model : of(MpModel);
  case MpNote: return std::clamp(of(MpNote) + st.note, 0, 127);
  case MpTimbre: return st.timbre >= 0 ? st.timbre : of(MpTimbre);
  case MpColor: return st.color >= 0 ? st.color : of(MpColor);
  case MpDecay: return st.decay >= 0 ? st.decay : of(MpDecay);
  case MpPitchAmt: return st.pitch >= 0 ? st.pitch : of(MpPitchAmt);
  default: return of(k);
  }
}
int mekanosClearLocks(MekanosPatch &p, int k) {
  int n = 0;
  for (auto &st : p.step)
    switch (k) {
    case MpModel: n += st.model >= 0; st.model = -1; break;
    case MpNote: n += st.note != 0; st.note = 0; break;
    case MpTimbre: n += st.timbre >= 0; st.timbre = -1; break;
    case MpColor: n += st.color >= 0; st.color = -1; break;
    case MpDecay: n += st.decay >= 0; st.decay = -1; break;
    case MpPitchAmt: n += st.pitch >= 0; st.pitch = -1; break;
    default: break;
    }
  return n;
}
const char *mekanosMacroName(int m) {
  static const char *n[MekanosMacros] = {"TIMBRE", "COLOR", "NOTE", "DECAY", "PITCH DECAY", "CRUSH", "CROSS", "CHAIN", "MUTATE"};
  return n[std::clamp(m, 0, MekanosMacros - 1)];
}
const char *mekanosSectionName(int s) {
  static const char *n[MekanosSections] = {"VOICE", "ENVELOPE", "LFO", "CROSS", "RHYTHM", "ROLLS", "LOGIC"};
  return n[std::clamp(s, 0, MekanosSections - 1)];
}
int mekanosSectionControls(int s, int *list) {
  static const int lists[MekanosSections][6] = {{MpSound, MpModel, MpNote, MpTimbre, MpColor, MpLevel},   // (FINE: drawn, not shown)
                                                {MpAttack, MpDecay, MpPitchAmt, MpPitchTime, MpBits, MpRate},
                                                {MpLfoA, MpRateA, MpDepthA, MpLfoB, MpRateB, MpDepthB},
                                                {MpX1From, MpX1To, MpX1Depth, MpX2From, MpX2To, MpX2Depth},
                                                {MpSteps, MpHits, MpRotate, MpClock, MpNudge, MpYield},
                                                {MpRoll, MpRollCurve, MpRollPitch, MpRollSpeed, -1, -1},
                                                {MpChain, MpMutate, MpChaos, MpRuleWhen, MpRuleCount, MpRuleDo}};
  s = std::clamp(s, 0, MekanosSections - 1);
  int n = 0;
  for (int k : lists[s]) if (k >= 0) list[n++] = k;
  return n;
}
int mekanosSectionOf(int k) {
  for (int s = 0; s < MekanosSections; ++s) { int l[6];const int n = mekanosSectionControls(s, l); for (int i = 0; i < n; ++i) if (l[i] == k) return s; }
  return 0;
}

// ---------------------------------------------------------------- the ENGINE tab
namespace {
// BEND and CUTOFF turn on Malfunction's own curve (20 + 19980 u^3 Hz)
float hzKnob(float hz) { return std::cbrt(std::clamp((hz - 20.f) / 19980.f, 0.f, 1.f)); }
float knobHz(float u) { u = std::clamp(u, 0.f, 1.f); return 20.f + 19980.f * u * u * u; }
std::string hzText(float hz) { return hz >= 1000 ? fmt("%.2f KHZ", hz / 1000) : fmt("%.0f HZ", hz); }
const char *const FilterNames[] = {"OFF", "LP", "HP", "BP", "NOTCH", "PEAK"};
}
const char *mekanosEngineName(int f) {
  static const char *n[MekanosEngineFields] = {"VOICES", "CHANCE", "BENT", "MODE", "BEND", "RESONANCE", "CUTOFF", "MIX"};
  return n[std::clamp(f, 0, MekanosEngineFields - 1)];
}
std::string mekanosEngineText(const MekanosPatch &p, int f) {
  const auto &b = p.bent;
  switch (f) {
  case MeVoices: return VoicesNames[std::clamp(int(p.v[MpVoices]), 0, MekanosVoicesModes - 1)];
  case MeChance: return std::to_string(p.v[MpChance] / 10) + "%";
  case MeBent: return p.bentPreset ? bentPresetName(p.bentPreset - 1) : "OFF";
  case MeMode: return b.bendB ? "B" : "A";
  case MeBend: return hzText(b.bendHz);
  case MeResonance: return fmt("%.0f%%", b.bendResonancePercent);
  case MeCutoff: return std::string(FilterNames[std::clamp(int(b.filter), 0, 5)]) + (b.filter == BentFilter::bypass ? "" : " " + hzText(b.filterHz));
  default: return fmt("%.0f%%", b.mixPercent);
  }
}
float mekanosEngineBar(const MekanosPatch &p, int f) {
  const auto &b = p.bent;
  switch (f) {
  case MeChance: return p.v[MpChance] / 1000.f;
  case MeBend: return hzKnob(b.bendHz);
  case MeResonance: return b.bendResonancePercent / 100.f;
  case MeCutoff: return b.filter == BentFilter::bypass ? -1.f : hzKnob(b.filterHz);
  case MeMix: return b.mixPercent / 100.f;
  default: return -1;
  }
}
bool mekanosEngineQuiet(const MekanosPatch &p, int f) { return (f == MeChance && !p.v[MpVoices]) || (f > MeBent && !p.bentPreset); }
void mekanosEngineStep(MekanosPatch &p, int f, int d, bool coarse) {
  if (!d) return;
  auto &b = p.bent;
  const float step = coarse ? .1f : .02f;
  switch (f) {
  case MeVoices: mekanosStep(p, MpVoices, d); break;
  case MeChance: mekanosStep(p, MpChance, d, coarse); break;
  case MeBent: {   // OFF, then each preset: choosing one sets BENT's values to it
    const int n = bentPresets() + 1;
    p.bentPreset = int8_t(((p.bentPreset + d) % n + n) % n);
    if (p.bentPreset) b = bentPreset(p.bentPreset - 1);
    break;
  }
  case MeMode: b.bendB = !b.bendB; break;
  case MeBend: b.bendHz = knobHz(hzKnob(b.bendHz) + d * step); break;
  case MeResonance: b.bendResonancePercent = std::clamp(b.bendResonancePercent + d * (coarse ? 10.f : 2.f), 0.f, 100.f); break;
  case MeCutoff:
    if (b.filter == BentFilter::bypass) { if (d > 0) { b.filter = BentFilter::lowPass; b.filterHz = 20000; } break; }
    b.filterHz = knobHz(hzKnob(b.filterHz) + d * step);
    break;
  default: b.mixPercent = std::clamp(b.mixPercent + d * (coarse ? 10.f : 2.f), 0.f, 100.f); break;
  }
}

// ---------------------------------------------------------------- the loop as it stands
bool mekanosPlays(const MekanosPatch &p, int slot) {
  const int len = mekanosLength(p), idx = ((slot - p.v[MpRotate]) % len + len) % len;
  return p.step[size_t(idx)].rank < mekanosHits(p);
}
MekanosHits mekanosHitsOf(const MekanosPatch &p) {
  MekanosHits h;h.length = mekanosLength(p);
  const int len = h.length;
  for (int i = 0; i < len; ++i) {
    if (!mekanosPlays(p, i)) continue;
    const auto &st = p.step[size_t(((i - p.v[MpRotate]) % len + len) % len)];
    h.hits |= 1u << i;
    if (st.roll > 1) h.rolls |= 1u << i;
    if (st.accent) h.accents |= 1u << i;
  }
  return h;
}
uint32_t mekanosListensTo(const MekanosPatch &p, int row) {
  uint32_t m = 0;
  for (int k : {MpX1From, MpX2From, MpRuleWhen}) if (p.v[size_t(k)] > 0) m |= 1u << (p.v[size_t(k)] - 1);
  return row >= 0 ? m & ~(1u << row) : m;
}

// ---------------------------------------------------------------- the recipes
namespace {
// ---- the kinds of sound a kit is made of: the models it may take, and the ranges of its knobs (0 .. 1). TIER: where
// the rhythm puts it (0 the anchors, 1 the accents, 2 the fills, 3 now and then: a long sound ringing under the rest).
struct Kind {
  int8_t pal[4];int8_t palN;int8_t noteLo, noteHi;
  float tLo, tHi, cLo, cHi, dLo, dHi, pLo, pHi, ptLo, ptHi, attack, crush, level;
  int8_t tier;bool tonal;
};
enum : int8_t { KKick, KSub, KSnare, KCrack, KHat, KClick, KMetal, KZap, KBlip, KPluck, KBass, KDrone, KPad, KStab, KGrain, KVox, KGlitch, KTom, KBowl, KSweep, Kinds };
const Kind KindTable[Kinds] = {
  // pal, n, notes, TIMBRE, COLOR, DECAY, PITCH DECAY (.5 none; above: from above), PITCH TIME, ATTACK top, crush odds, level, tier, tonal
  {{KICK, DRUM, FBFM}, 3, 24, 38, .20f, .70f, .20f, .60f, .40f, .62f, .60f, .80f, .15f, .40f, .00f, .05f, 1.f, 0, false},   // KICK
  {{SQSUB, S3SINE, KICK, S3SQ}, 4, 22, 34, .10f, .40f, .10f, .50f, .55f, .76f, .52f, .66f, .25f, .55f, .10f, .00f, .95f, 0, true},   // SUB
  {{SNARE, NOISE, TWIN}, 3, 46, 64, .30f, .90f, .40f, 1.f, .28f, .50f, .50f, .60f, .05f, .25f, .05f, .10f, .60f, 1, false},   // SNARE
  {{NOISE, FBP, CLOCKED}, 3, 50, 74, .50f, 1.f, .50f, 1.f, .16f, .38f, .50f, .56f, .05f, .20f, .00f, .25f, .52f, 1, false},   // CRACK
  {{CYMBAL, CLOCKED, FHP}, 3, 80, 110, .50f, 1.f, .40f, 1.f, .04f, .28f, .50f, .52f, .05f, .15f, .00f, .15f, .42f, 2, false},  // HAT
  {{DATA, PARTICLE, CLOCKED}, 3, 70, 110, .20f, 1.f, .20f, 1.f, .00f, .16f, .48f, .60f, .03f, .12f, .00f, .35f, .42f, 2, false},  // CLICK
  {{BELL, RING, FM, HARM}, 4, 56, 86, .20f, .90f, .20f, .90f, .45f, .75f, .48f, .56f, .05f, .25f, .05f, .15f, .50f, 2, true},  // METAL
  {{FM, FBFM, CHAOS, FOLD}, 4, 40, 76, .30f, 1.f, .30f, 1.f, .25f, .52f, .75f, .95f, .10f, .35f, .00f, .20f, .65f, 2, false},  // ZAP
  {{S3SINE, SQSUB, TOY, VOSIM}, 4, 60, 90, .20f, .80f, .20f, .80f, .15f, .42f, .50f, .56f, .05f, .20f, .05f, .20f, .60f, 2, true},  // BLIP
  {{PLUCK, COMB, BOWED, FLUTE}, 4, 40, 72, .20f, .80f, .20f, .80f, .45f, .72f, .50f, .54f, .05f, .20f, .00f, .05f, .70f, 2, true},   // PLUCK
  {{CSAW, SAWSUB, SQSUB, FLP}, 4, 28, 46, .20f, .70f, .20f, .70f, .45f, .74f, .50f, .58f, .05f, .30f, .15f, .10f, .75f, 0, true},  // BASS
  {{CLOUD, SWARM, WTBL, BLOWN}, 4, 36, 60, .20f, .80f, .20f, .80f, .84f, 1.f, .48f, .52f, .30f, .80f, .80f, .10f, .50f, 3, true},  // DRONE
  {{VOWEL, FOF, WMAP, S3SAW}, 4, 40, 66, .20f, .80f, .20f, .80f, .76f, .95f, .49f, .51f, .30f, .70f, .70f, .05f, .50f, 3, true},  // PAD
  {{MORPH, SAWSQ, BUZZ, SAWSYNC}, 4, 40, 64, .20f, .90f, .20f, .90f, .30f, .56f, .50f, .60f, .05f, .25f, .10f, .15f, .65f, 1, true},  // STAB
  {{PARTICLE, CLOUD, TWIN, FPK}, 4, 50, 90, .30f, 1.f, .30f, 1.f, .30f, .70f, .48f, .56f, .05f, .30f, .30f, .30f, .55f, 2, false},  // GRAIN
  {{VOWEL, FOF, VOSIM}, 3, 48, 72, .20f, .90f, .20f, .90f, .35f, .65f, .48f, .58f, .05f, .30f, .20f, .10f, .60f, 2, true},   // VOX
  {{DATA, CHAOS, TWIN, CLOCKED}, 4, 40, 100, .20f, 1.f, .20f, 1.f, .08f, .45f, .40f, .70f, .03f, .20f, .00f, .65f, .48f, 2, false},  // GLITCH
  {{DRUM, PLUCK, KICK, S3TRI}, 4, 36, 56, .30f, .70f, .30f, .70f, .38f, .60f, .56f, .70f, .10f, .30f, .00f, .05f, .70f, 1, true},   // TOM
  {{BELL, HARM, WPARA}, 3, 50, 80, .20f, .80f, .20f, .80f, .78f, .95f, .49f, .52f, .10f, .40f, .10f, .05f, .50f, 3, true},  // BOWL
  {{SAWSYNC, WLINE, FBP, SQSYNC}, 4, 36, 64, .20f, .90f, .20f, .90f, .60f, .86f, .20f, .34f, .55f, .90f, .30f, .15f, .55f, 3, true},  // SWEEP (from below)
};
enum Gen : int8_t { GAnchor, GEuclid, GBounce, GScatter, GAny };
struct Recipe {
  const char *name;int role;
  int8_t kind[MekanosSounds];int8_t kinds;   // the kit: the first is the row's own (its anchor or its voice)
  int8_t gen;float steady;                   // the rhythm's bones; how often it keeps a plain length of 16
  float roll, chain, mutate, cross, rule;    // how much of each the draw puts in
  float bent, random;                        // how often BENT is on; how often VOICES randomise
};
// Held by place (sessions keep a recipe's number): append only. The first forty kept their names from build 197,
// when each was one sound; they are kits now.
const Recipe Recipes[] = {
  // KICK: kits built on a low anchor
  {"CRANKCASE", DrumKick, {KKick, KSnare, KHat, KClick, KMetal}, 5, GAnchor, .8f, .10f, .15f, .15f, .25f, .25f, .25f, .25f},
  {"FLYWHEEL", DrumKick, {KKick, KCrack, KHat, KZap, KBlip}, 5, GEuclid, .7f, .10f, .25f, .20f, .30f, .30f, .30f, .30f},
  {"BALLAST", DrumKick, {KKick, KSub, KTom, KHat, KGrain, KDrone}, 6, GBounce, .6f, .25f, .25f, .25f, .25f, .35f, .25f, .25f},
  {"SUMP", DrumKick, {KSub, KKick, KGlitch, KZap, KClick}, 5, GScatter, .6f, .20f, .35f, .30f, .30f, .40f, .45f, .40f},
  {"GOVERNOR", DrumKick, {KKick, KSnare, KHat, KTom}, 4, GAnchor, 1.f, .05f, .05f, .05f, .10f, .10f, .15f, .15f},
  // SNARE: kits whose accents carry them
  {"SHEAR PIN", DrumSnare, {KSnare, KKick, KHat, KGlitch, KMetal}, 5, GAnchor, .8f, .25f, .15f, .15f, .25f, .25f, .30f, .30f},
  {"ESCAPEMENT", DrumSnare, {KSnare, KCrack, KClick, KZap, KKick}, 5, GBounce, .5f, .40f, .30f, .25f, .30f, .40f, .40f, .40f},
  {"SPRAG", DrumSnare, {KCrack, KKick, KHat, KGrain, KSweep}, 5, GEuclid, .6f, .20f, .25f, .20f, .30f, .30f, .35f, .30f},
  {"DETENT", DrumSnare, {KSnare, KGlitch, KClick, KBlip, KSub}, 5, GScatter, .6f, .30f, .40f, .35f, .35f, .45f, .40f, .45f},
  {"COTTER", DrumSnare, {KSnare, KKick, KHat, KPluck}, 4, GAnchor, 1.f, .05f, .05f, .05f, .10f, .10f, .15f, .15f},
  // HATS: high, busy kits
  {"SPROCKET", DrumHats, {KHat, KClick, KKick, KSnare, KBlip}, 5, GEuclid, .5f, .35f, .30f, .25f, .30f, .30f, .30f, .35f},
  {"PAWL", DrumHats, {KClick, KHat, KGlitch, KZap, KCrack}, 5, GScatter, .4f, .50f, .40f, .35f, .35f, .40f, .45f, .50f},
  {"SWASH", DrumHats, {KHat, KSnare, KKick, KBowl}, 4, GAnchor, .8f, .15f, .15f, .15f, .30f, .20f, .20f, .20f},
  {"BURR", DrumHats, {KGlitch, KClick, KHat, KBlip, KKick}, 5, GBounce, .5f, .55f, .40f, .40f, .30f, .45f, .45f, .50f},
  {"KNURL", DrumHats, {KHat, KCrack, KGrain, KMetal, KSub}, 5, GEuclid, .4f, .40f, .30f, .30f, .35f, .35f, .35f, .35f},
  // METAL: struck and rung metal
  {"TAPPET", DrumMetal, {KMetal, KKick, KClick, KBowl, KZap}, 5, GBounce, .5f, .35f, .30f, .30f, .30f, .40f, .35f, .40f},
  {"CAMSHAFT", DrumMetal, {KMetal, KZap, KHat, KKick, KPluck}, 5, GEuclid, .5f, .30f, .35f, .30f, .30f, .45f, .35f, .40f},
  {"BUSHING", DrumMetal, {KMetal, KGrain, KClick, KSub, KBowl}, 5, GScatter, .5f, .30f, .35f, .35f, .30f, .40f, .35f, .40f},
  {"GIMBAL", DrumMetal, {KBowl, KMetal, KTom, KHat}, 4, GAnchor, .8f, .15f, .15f, .20f, .25f, .20f, .20f, .25f},
  {"ARMATURE", DrumMetal, {KMetal, KBlip, KPluck, KKick, KPad}, 5, GBounce, .5f, .40f, .30f, .30f, .40f, .40f, .30f, .40f},
  // NOISE: broken machines
  {"SPARK GAP", DrumNoise, {KGlitch, KClick, KKick, KCrack, KGrain}, 5, GScatter, .4f, .45f, .35f, .45f, .30f, .45f, .55f, .50f},
  {"COMMUTATOR", DrumNoise, {KClick, KGlitch, KZap, KSub, KHat}, 5, GBounce, .4f, .50f, .40f, .40f, .30f, .50f, .50f, .50f},
  {"ARC", DrumNoise, {KZap, KCrack, KKick, KGrain, KSweep}, 5, GEuclid, .5f, .40f, .30f, .35f, .35f, .45f, .50f, .45f},
  {"BRUSHGEAR", DrumNoise, {KGrain, KCrack, KHat, KDrone, KKick}, 5, GScatter, .5f, .25f, .30f, .30f, .45f, .40f, .45f, .40f},
  {"SLAG", DrumNoise, {KGlitch, KZap, KSnare, KKick, KGrain}, 5, GBounce, .4f, .55f, .45f, .45f, .35f, .55f, .60f, .55f},
  // PERC: tuned hands
  {"CLEVIS", DrumPerc, {KPluck, KTom, KClick, KKick, KMetal}, 5, GEuclid, .5f, .30f, .30f, .25f, .25f, .40f, .30f, .40f},
  {"TOGGLE", DrumPerc, {KVox, KBlip, KClick, KKick, KSnare}, 5, GScatter, .5f, .35f, .35f, .30f, .30f, .45f, .30f, .45f},
  {"LINKAGE", DrumPerc, {KTom, KPluck, KKick, KHat, KBowl}, 5, GBounce, .6f, .35f, .25f, .20f, .20f, .35f, .25f, .35f},
  {"CLUTCH", DrumPerc, {KPluck, KVox, KTom, KPad, KClick}, 5, GEuclid, .5f, .25f, .30f, .30f, .30f, .35f, .25f, .35f},
  {"ROCKER", DrumPerc, {KPluck, KBlip, KGlitch, KKick, KCrack}, 5, GScatter, .4f, .40f, .35f, .35f, .30f, .45f, .40f, .45f},
  // TEXTURE: long sounds and the hits that cut them
  {"DRIVETRAIN", DrumTexture, {KDrone, KClick, KGrain, KKick}, 4, GScatter, .6f, .10f, .25f, .40f, .55f, .40f, .40f, .35f},
  {"BELLOWS", DrumTexture, {KPad, KPluck, KClick, KSub}, 4, GEuclid, .6f, .05f, .20f, .35f, .50f, .35f, .30f, .30f},
  {"GEARTRAIN", DrumTexture, {KSweep, KGlitch, KHat, KKick, KDrone}, 5, GBounce, .5f, .20f, .30f, .40f, .55f, .45f, .45f, .40f},
  {"CARDAN", DrumTexture, {KDrone, KPad, KBowl, KClick}, 4, GAnchor, .7f, .05f, .15f, .30f, .60f, .30f, .30f, .25f},
  {"MAINSPRING", DrumTexture, {KGrain, KPad, KVox, KClick, KZap}, 5, GScatter, .5f, .20f, .35f, .45f, .50f, .45f, .40f, .45f},
  // PULSE: a bass line and its kit
  {"SOLENOID", DrumPulse, {KBass, KKick, KHat, KStab, KClick}, 5, GEuclid, .6f, .30f, .25f, .25f, .40f, .40f, .35f, .35f},
  {"RELAY", DrumPulse, {KBass, KBlip, KClick, KSnare, KPad}, 5, GScatter, .5f, .35f, .30f, .30f, .40f, .45f, .35f, .40f},
  {"STEPPER", DrumPulse, {KStab, KBass, KKick, KHat, KSweep}, 5, GBounce, .5f, .40f, .35f, .35f, .45f, .45f, .40f, .40f},
  {"SERVO", DrumPulse, {KBass, KKick, KSnare, KHat, KMetal}, 5, GAnchor, .8f, .15f, .15f, .20f, .35f, .30f, .30f, .25f},
  {"ACTUATOR", DrumPulse, {KStab, KBlip, KGlitch, KSub, KZap}, 5, GScatter, .4f, .45f, .40f, .40f, .40f, .50f, .50f, .50f},
  // (build 198) three more a role
  {"PISTON", DrumKick, {KKick, KSnare, KHat, KClick, KZap, KDrone}, 6, GScatter, .5f, .30f, .35f, .35f, .30f, .40f, .40f, .45f},
  {"FORGE", DrumKick, {KKick, KSub, KCrack, KMetal, KGlitch}, 5, GBounce, .5f, .35f, .30f, .30f, .30f, .40f, .55f, .40f},
  {"RAM", DrumKick, {KKick, KTom, KSnare, KHat, KBass}, 5, GEuclid, .7f, .20f, .20f, .20f, .25f, .30f, .25f, .30f},
  {"RATCHET", DrumSnare, {KSnare, KClick, KKick, KZap, KGlitch}, 5, GBounce, .4f, .70f, .35f, .35f, .30f, .45f, .45f, .45f},
  {"SPRING PIN", DrumSnare, {KCrack, KSnare, KKick, KBowl, KHat}, 5, GScatter, .5f, .30f, .30f, .30f, .30f, .35f, .35f, .40f},
  {"LATCH", DrumSnare, {KSnare, KKick, KSub, KGrain, KStab}, 5, GEuclid, .6f, .25f, .25f, .25f, .35f, .35f, .35f, .35f},
  {"TIMING CHAIN", DrumHats, {KHat, KClick, KKick, KSnare, KMetal, KBlip}, 6, GEuclid, .6f, .35f, .30f, .25f, .30f, .35f, .30f, .40f},
  {"STROBE", DrumHats, {KClick, KHat, KZap, KSweep, KSub}, 5, GScatter, .4f, .45f, .40f, .40f, .40f, .45f, .45f, .50f},
  {"FERRULE", DrumHats, {KHat, KGlitch, KCrack, KKick, KPad}, 5, GBounce, .5f, .40f, .35f, .35f, .40f, .40f, .40f, .45f},
  {"CRANKPIN", DrumMetal, {KMetal, KBowl, KZap, KKick, KGlitch}, 5, GScatter, .4f, .40f, .40f, .40f, .35f, .45f, .45f, .50f},
  {"PULLEY", DrumMetal, {KMetal, KPluck, KBlip, KTom, KDrone}, 5, GEuclid, .6f, .30f, .30f, .30f, .40f, .40f, .30f, .40f},
  {"BEARING", DrumMetal, {KBowl, KMetal, KClick, KSub, KSweep}, 5, GBounce, .5f, .30f, .30f, .35f, .45f, .40f, .35f, .40f},
  {"SHORT CIRCUIT", DrumNoise, {KGlitch, KZap, KClick, KCrack, KKick, KSub}, 6, GScatter, .3f, .55f, .50f, .50f, .35f, .55f, .65f, .60f},
  {"STATIC", DrumNoise, {KGrain, KGlitch, KHat, KDrone, KKick}, 5, GEuclid, .5f, .30f, .35f, .40f, .45f, .45f, .55f, .45f},
  {"FUSE", DrumNoise, {KCrack, KGlitch, KZap, KKick, KSnare}, 5, GBounce, .4f, .50f, .40f, .40f, .35f, .50f, .55f, .50f},
  {"TAPPING", DrumPerc, {KPluck, KClick, KTom, KMetal, KVox}, 5, GScatter, .4f, .40f, .40f, .35f, .35f, .45f, .35f, .50f},
  {"ROTOR", DrumPerc, {KTom, KPluck, KBlip, KKick, KSweep}, 5, GBounce, .5f, .40f, .30f, .30f, .40f, .40f, .35f, .40f},
  {"DOWEL", DrumPerc, {KVox, KPluck, KKick, KSnare, KHat}, 5, GEuclid, .6f, .25f, .25f, .25f, .30f, .35f, .25f, .35f},
  {"FURNACE", DrumTexture, {KDrone, KGlitch, KKick, KGrain, KBowl}, 5, GScatter, .5f, .20f, .30f, .40f, .55f, .45f, .55f, .40f},
  {"DYNAMO", DrumTexture, {KPad, KSweep, KClick, KSub, KMetal}, 5, GBounce, .5f, .20f, .30f, .40f, .55f, .40f, .40f, .40f},
  {"BOILER", DrumTexture, {KDrone, KPad, KCrack, KHat}, 4, GEuclid, .6f, .10f, .20f, .35f, .60f, .35f, .45f, .30f},
  {"OSCILLATOR", DrumPulse, {KBass, KBlip, KKick, KSnare, KHat, KPad}, 6, GEuclid, .6f, .30f, .30f, .30f, .40f, .40f, .30f, .40f},
  {"TREADLE", DrumPulse, {KStab, KBass, KGlitch, KKick, KClick}, 5, GScatter, .4f, .45f, .40f, .40f, .40f, .50f, .50f, .50f},
  {"ESCAPE WHEEL", DrumPulse, {KBass, KPluck, KKick, KHat, KSweep}, 5, GBounce, .5f, .35f, .35f, .35f, .45f, .45f, .35f, .40f},
};
constexpr int RecipeCount = int(sizeof Recipes / sizeof *Recipes);
const Recipe &recipeOf(const MekanosPatch &p) { return Recipes[std::clamp(int(p.recipe), 0, RecipeCount - 1)]; }
int kindOf(const MekanosPatch &p, int sound) { const Recipe &r = recipeOf(p); return r.kind[std::clamp(sound, 0, std::max(1, int(r.kinds)) - 1)]; }
int16_t &kv(MekanosPatch &p, int sound, int k) { return p.kit[size_t(sound)][size_t(mekanosSoundSlot(k))]; }

// ---- the rhythm's bones: a score per step (high: it plays early as DENSITY rises), the accents among the bones
void bones(uint32_t &s, int len, int gen, int role, float *score) {
  for (int i = 0; i < len; ++i) score[i] = uni(s) * .5f;   // the flesh: drawn in any order
  auto bone = [&](int i, float w) { i = ((i % len) + len) % len; score[i] = std::max(score[i], 1.f + w + uni(s) * .2f); };
  if (gen == GAny) gen = pick(s, 4);
  switch (gen) {
  case GAnchor: {   // a plain figure (a kit's: anchor, backbeat, the off-beats), one bone flexed a step
    bone(0, 1); if (len >= 8) bone(len / 2 + (uni(s) < .3f ? 1 : 0), .6f); if (len >= 12 && uni(s) < .5f) bone(len * 3 / 4 - 1, .3f);
    if (len >= 8) { bone(len / 4, .8f); bone(len * 3 / 4, .7f); }
    if (role == DrumHats) for (int i = 2; i < len; i += 4) bone(i, .4f);
    else if (uni(s) < .5f) bone(len * 3 / 4 + 1 + pick(s, 2), .3f);
    break;
  }
  case GEuclid: {   // a Euclidean spread, turned, one bone moved a step (flexed, not broken)
    const int pulses = std::clamp(3 + pick(s, std::max(1, len / 3)), 1, len), rot = pick(s, len);
    int moved = uni(s) < .6f ? pick(s, pulses) : -1, nth = 0;
    for (int i = 0; i < len; ++i)
      if ((i * pulses) % len < pulses) { bone(i + rot + (nth == moved ? (uni(s) < .5f ? 1 : -1) : 0), nth ? .5f : .9f); ++nth; }
    break;
  }
  case GBounce: {   // clusters whose gaps shrink (a ball coming to rest) or grow
    const int clusters = 1 + pick(s, len >= 12 ? 3 : 2);
    for (int c = 0; c < clusters; ++c) {
      int at = c == 0 ? 0 : pick(s, len);
      const bool faster = uni(s) < .65f;
      static const int shrink[5] = {4, 3, 2, 1, 1}, grow[5] = {1, 1, 2, 3, 4};
      const int n = 3 + pick(s, 3);
      for (int i = 0; i < n && at < len * 2; ++i) { bone(at, i ? .6f - .08f * i : .9f); at += faster ? shrink[std::min(4, i + (5 - n))] : grow[std::min(4, i)]; }
    }
    break;
  }
  default: {   // a sparse walk: after a hit, seldom another at once; after a rest, often
    bool was = false;
    for (int i = 0; i < len; ++i) { const bool hit = uni(s) < (was ? .12f : .42f); if (hit) bone(i, .5f + uni(s) * .3f); was = hit; }
    bone(pick(s, len), .9f);
    break;
  }
  }
}
// The steps' ranks and accents from the scores; rolls, CHAIN's exits and nudges drawn beside them.
// figure: a structured rhythm's (rhythm_shape.hpp), in place of the bones; -1: the bones
int figureOf(int role) { return role == DrumKick ? RfGround : role == DrumSnare ? RfAnswer : role == DrumHats ? RfSteady : role == DrumTexture ? RfLong : RfMotif; }
void drawSteps(MekanosPatch &p, uint32_t &s, const Recipe &r, int figure = -1) {
  const int len = mekanosLength(p);
  float score[MekanosLoopMax];
  if (figure < 0) bones(s, len, r.gen, r.role, score);
  else {
    const RhythmShape shape = rhythmShape(next(s), figure, len, 4);
    for (int k = 0; k < len; ++k) score[shape.order[k]] = shape.accent[shape.order[k]] > .8f ? 1.9f - .01f * float(k) : 1.5f - .01f * float(k);
    // (the order first of all: an accent never jumps it)
    for (int k = 1; k < len; ++k) score[shape.order[k]] = std::min(score[shape.order[k]], score[shape.order[k - 1]] - .001f);
  }
  int order[MekanosLoopMax];
  for (int i = 0; i < len; ++i) order[i] = i;
  std::stable_sort(order, order + len, [&](int a, int b) { return score[a] > score[b]; });
  for (int k = 0; k < len; ++k) {
    auto &st = p.step[size_t(order[k])];
    st.rank = int8_t(k);
    st.accent = k < 3 && score[order[k]] > 1.6f && uni(s) < .7f;
  }
  for (int i = len; i < MekanosLoopMax; ++i) p.step[size_t(i)].rank = int8_t(i);
  for (int i = 0; i < MekanosLoopMax; ++i) {
    auto &st = p.step[size_t(i)];
    st.roll = int8_t(uni(s) < .2f + r.roll * .6f ? 3 + pick(s, 7) : 0);
    // EXITS: a sparse network (a few permitted jumps a step: sparse matrices sound the more musical), now and then
    // back to the top, now and then a step to itself (a stutter)
    st.exits = 0;
    if (i < len && uni(s) < .2f + r.chain * .7f) {
      const int ways = 1 + pick(s, 3);
      for (int w = 0; w < ways; ++w) {
        const float u = uni(s);
        const int to = u < .2f ? 0 : u < .3f ? i : (i + 2 + pick(s, std::max(1, len - 2))) % len;
        st.exits |= 1u << to;
      }
    }
    st.nudge = int8_t(uni(s) < .2f && figure < 0 ? 20 + pick(s, 80) : 0);   // (late only: a hit can be pushed back, never pulled ahead of its step)
  }
}
// The kit's sounds handed to the steps by the order they play in: the first bones the anchors (on the downbeats), the
// next the accents, the flesh the fills (a fill sound kept a few steps running), and one or two of the steps sure to
// play a long sound (TIER 3) that rings under the rest.
void assignSounds(MekanosPatch &p, uint32_t &s, bool structured = false) {
  const int len = mekanosLength(p);
  int byTier[4][MekanosSounds], nt[4] = {0, 0, 0, 0};
  for (int k = 0; k < p.sounds; ++k) { const int t = KindTable[kindOf(p, k)].tier; byTier[t][nt[t]++] = k; }
  static const int fall[4][4] = {{0, 1, 2, 3}, {1, 0, 2, 3}, {2, 1, 0, 3}, {2, 1, 0, 3}};   // (no long sound for a step that asks for none)
  auto from = [&](int t) { for (int f : fall[t]) if (nt[f]) return byTier[f][pick(s, nt[f])]; return 0; };
  int fill = -1;
  for (int i = 0; i < MekanosLoopMax; ++i) {
    auto &st = p.step[size_t(i)];
    if (i >= len) { st.sound = int8_t(from(2)); continue; }
    int t = st.rank == 0 ? 0 : st.rank < 3 ? (i % 4 == 0 ? 0 : 1) : st.rank < 6 ? (uni(s) < .5f ? 1 : 2) : 2;
    if (t == 0 && i % 4 != 0 && uni(s) < .5f) t = 1;
    if (structured) t = i % 8 == 0 ? 0 : i % 8 == 4 ? 1 : 2;   // (a beat: the anchors on 1 and 3, the accents on 2 and 4, the fills between)
    if (t == 2) { if (fill < 0 || uni(s) < .4f) fill = from(2); st.sound = int8_t(fill); }
    else st.sound = int8_t(from(t));
  }
  if (nt[3]) {
    const int sure = std::max(2, len / 4), n = 1 + pick(s, 2);
    for (int j = 0; j < n; ++j) {
      const int want = pick(s, sure);
      for (int i = 0; i < len; ++i) if (p.step[size_t(i)].rank == want) { p.step[size_t(i)].sound = int8_t(byTier[3][pick(s, nt[3])]); break; }
    }
  }
}
// Each step's own touch on its sound: a step's decay, TIMBRE and COLOR moved together (a shorter hit is a brighter
// one), a tuned sound's step now and then another note, now and then another model of the same kind.
void drawStepTones(MekanosPatch &p, uint32_t &s) {
  const int len = mekanosLength(p);
  for (int i = 0; i < MekanosLoopMax; ++i) {
    auto &st = p.step[size_t(i)];
    const Kind &kd = KindTable[kindOf(p, st.sound)];
    const bool lock = i < len && kd.tier < 3 && uni(s) < .4f;
    const float e = uni(s) - .5f;   // this step's energy: shorter and brighter, or longer and darker
    auto knob = [&](int k) { return mekanosSoundValue(p, st.sound, k) / 1000.f; };
    st.decay = lock ? knobOf(knob(MpDecay) - e * .25f) : int16_t(-1);
    st.timbre = lock ? knobOf(knob(MpTimbre) + e * .45f) : int16_t(-1);
    st.color = lock && uni(s) < .7f ? knobOf(knob(MpColor) + (uni(s) - .5f) * .4f) : int16_t(-1);
    st.pitch = lock && uni(s) < .3f ? knobOf(knob(MpPitchAmt) + e * .2f) : int16_t(-1);
    st.model = int8_t(i < len && uni(s) < .08f ? kd.pal[pick(s, kd.palN)] : -1);
    static const int8_t moves[] = {12, -12, 7, 5, -5, 3, -2, 24, 10, -7};
    st.note = int8_t(kd.tonal && uni(s) < .3f ? moves[pick(s, 10)] : 0);
  }
}
// A new rhythm of the same kit: a step takes the touch of a step that played the same sound before (none: its sound as
// it is), so X held never brings a tone that was not there.
void keepStepTones(MekanosPatch &p, uint32_t &s, const MekanosPatch &was) {
  const int len = mekanosLength(was);
  for (auto &st : p.step) {
    int from[MekanosLoopMax], n = 0;
    for (int i = 0; i < len; ++i) if (was.step[size_t(i)].sound == st.sound) from[n++] = i;
    const int at = n ? from[pick(s, n)] : -1;
    if (at < 0) { st.decay = st.timbre = st.color = st.pitch = -1; st.model = -1; st.note = 0; continue; }
    const auto &o = was.step[size_t(at)];
    st.decay = o.decay; st.timbre = o.timbre; st.color = o.color; st.pitch = o.pitch; st.model = o.model; st.note = o.note;
  }
}
// The kit: each sound from its kind's ranges
void drawSoundVoice(MekanosPatch &p, uint32_t &s, int k) {
  const Kind &kd = KindTable[kindOf(p, k)];
  auto in = [&](float lo, float hi) { return knobOf(lo + (hi - lo) * uni(s)); };
  kv(p, k, MpModel) = kd.pal[pick(s, kd.palN)];
  kv(p, k, MpNote) = int16_t(kd.noteLo + pick(s, kd.noteHi - kd.noteLo + 1));
  kv(p, k, MpFine) = int16_t(500 + pick(s, 61) - 30);
  kv(p, k, MpTimbre) = in(kd.tLo, kd.tHi); kv(p, k, MpColor) = in(kd.cLo, kd.cHi);
  kv(p, k, MpLevel) = knobOf(std::min(1.f, kd.level * (.85f + .3f * uni(s))));
}
void drawSoundEnv(MekanosPatch &p, uint32_t &s, int k) {
  const Kind &kd = KindTable[kindOf(p, k)];
  auto in = [&](float lo, float hi) { return knobOf(lo + (hi - lo) * uni(s)); };
  kv(p, k, MpDecay) = in(kd.dLo, kd.dHi); kv(p, k, MpPitchAmt) = in(kd.pLo, kd.pHi); kv(p, k, MpPitchTime) = in(kd.ptLo, kd.ptHi);
  kv(p, k, MpAttack) = kd.attack > 0 ? in(kd.attack * .3f, kd.attack) : int16_t(0);
  kv(p, k, MpBits) = int16_t(uni(s) < kd.crush ? 1 + pick(s, MekanosBits - 1) : 0);
  kv(p, k, MpRate) = int16_t(uni(s) < kd.crush ? 1 + pick(s, MekanosRates - 1) : 0);
}
void drawKit(MekanosPatch &p, uint32_t &s, const Recipe &r) {
  p.sounds = int8_t(std::clamp(int(r.kinds), 1, MekanosSounds));
  for (int k = 0; k < p.sounds; ++k) { drawSoundVoice(p, s, k); drawSoundEnv(p, s, k); }
}
// CROSS and the RULE: the rows beside this one
int neighbour(uint32_t &s, int row) { if (row < 0) return 0; if (row == 0) return 2; if (row >= 7) return row; return uni(s) < .6f ? row : row + 2; }   // (a FROM: 1 + a row)
void drawCross(MekanosPatch &p, uint32_t &s, const Recipe &r, int row) {
  p.v[MpX1From] = p.v[MpX2From] = 0;p.v[MpX1Depth] = p.v[MpX2Depth] = 500;
  static const int8_t tos[] = {MxTimbre, MxTimbre, MxColor, MxPitch, MxDecay, MxAddress, MxModel, MxLevel, MxCrush};
  for (int lane = 0; lane < 2; ++lane) {
    if (row < 0 || uni(s) >= r.cross * (lane ? .5f : 1.f)) continue;
    const int base = lane ? MpX2From : MpX1From;
    p.v[size_t(base)] = int16_t(uni(s) < .15f ? row + 1 : neighbour(s, row));   // (now and then itself: its own contour)
    p.v[size_t(base + 1)] = tos[pick(s, 9)];
    const float depth = .15f + .55f * uni(s);
    p.v[size_t(base + 2)] = knobOf(.5f + (uni(s) < .7f ? depth : -depth) * .5f);
  }
}
void drawLogic(MekanosPatch &p, uint32_t &s, const Recipe &r, int row) {
  p.v[MpChain] = knobOf(r.chain * (.6f + .8f * uni(s)));
  p.v[MpMutate] = knobOf(r.mutate * (.5f + uni(s)));
  p.v[MpChaos] = knobOf(.4f + .6f * uni(s));
  p.v[MpRuleWhen] = 0;
  if (row >= 0 && uni(s) < r.rule) {
    p.v[MpRuleWhen] = int16_t(uni(s) < .25f ? row + 1 : neighbour(s, row));
    p.v[MpRuleCount] = int16_t(1 + pick(s, 7));   // 3 .. 9 hits
    p.v[MpRuleDo] = int16_t(pick(s, MekanosRuleDos));
  }
}
void drawLfos(MekanosPatch &p, uint32_t &s) {
  p.v[MpLfoA] = int16_t(uni(s) < .45f ? 1 + pick(s, MekanosLfoShapes) : 0);
  p.v[MpLfoB] = int16_t(uni(s) < .3f ? 1 + pick(s, MekanosLfoShapes) : 0);
  p.v[MpRateA] = int16_t(2 + pick(s, HolosSyncDivisions - 2)); p.v[MpRateB] = int16_t(pick(s, HolosSyncDivisions));
  p.v[MpDepthA] = knobOf(.15f + .5f * uni(s)); p.v[MpDepthB] = knobOf(.1f + .5f * uni(s));
}
void drawRolls(MekanosPatch &p, uint32_t &s) {
  p.v[MpRollCurve] = knobOf(uni(s) < .7f ? .5f + .5f * uni(s) : .5f * uni(s));   // mostly faster (a ball coming to rest)
  p.v[MpRollPitch] = knobOf(uni(s) < .5f ? .5f : .5f + (uni(s) - .5f) * .6f);
  p.v[MpRollSpeed] = knobOf(.2f + .7f * uni(s));
}
// BENT: one of its presets, its bend and its blend moved a little (a recipe's odds whether it is on at all)
void drawBent(MekanosPatch &p, uint32_t &s, float odds) {
  if (uni(s) >= odds) { p.bentPreset = 0; p.bent = BentPatch{}; return; }
  p.bentPreset = int8_t(1 + pick(s, bentPresets()));
  p.bent = bentPreset(p.bentPreset - 1);
  p.bent.bendHz = std::clamp(p.bent.bendHz * std::exp2((uni(s) - .5f) * 2), 20.f, 20000.f);
  if (uni(s) < .5f) p.bent.mixPercent = std::clamp(35.f + 65.f * uni(s), 0.f, 100.f);
}
void drawVoices(MekanosPatch &p, uint32_t &s, float odds) {
  p.v[MpVoices] = int16_t(uni(s) < odds ? (uni(s) < .6f ? MvKit : MvAll) : MvOff);
  p.v[MpChance] = knobOf(.15f + .45f * uni(s));
}
int drawLength(uint32_t &s, const Recipe &r) {
  if (uni(s) < r.steady) return 16;
  static const int odd[] = {12, 13, 14, 15, 10, 11, 7, 9, 5, 24, 20, 32};   // polymeter: loops that slide against the bar
  return odd[pick(s, 12)];
}
} // namespace

int mekanosRecipes() { return RecipeCount; }
const char *mekanosRecipeName(int r) { return Recipes[std::clamp(r, 0, RecipeCount - 1)].name; }
int mekanosRecipeRole(int r) { return Recipes[std::clamp(r, 0, RecipeCount - 1)].role; }
int mekanosRecipeOfRole(int role, uint32_t seed) {
  int list[RecipeCount], n = 0;
  for (int r = 0; r < RecipeCount; ++r) if (Recipes[r].role == role) list[n++] = r;
  return n ? list[mix32(seed) % uint32_t(n)] : 0;
}
void mekanosDraw(MekanosPatch &p, uint32_t seed, int recipe, int row) {
  uint32_t s = mix32(seed ? seed : 1) | 1;
  if (recipe < 0 || recipe >= RecipeCount) recipe = pick(s, RecipeCount);
  const Recipe &r = Recipes[recipe];
  MekanosPatch o = defaults();
  o.recipe = int16_t(recipe);
  drawKit(o, s, r);
  o.v[MpSteps] = int16_t(drawLength(s, r) - 1);
  o.v[MpClock] = int16_t(r.steady >= .8f ? 3 : uni(s) < .7f ? 3 : pick(s, MekanosClocks));
  o.v[MpHits] = int16_t(std::max(1, int(std::lround(mekanosLength(o) * .44f))));
  o.v[MpRotate] = 0;
  o.v[MpNudge] = knobOf(uni(s) < .4f ? .2f + .6f * uni(s) : 0.f);
  o.v[MpYield] = knobOf(uni(s) < .15f ? .3f + .7f * uni(s) : 0.f);
  o.v[MpRoll] = 0;   // (the row's RATCHETS decide: mekanosApplyFeel)
  drawSteps(o, s, r);
  assignSounds(o, s);
  drawStepTones(o, s);
  drawRolls(o, s);
  drawLfos(o, s);
  drawCross(o, s, r, row);
  drawLogic(o, s, r, row);
  drawBent(o, s, r.bent);
  drawVoices(o, s, r.random);
  o.seed = next(s) | 1;
  mekanosShowSound(o, 0);
  p = o;
}
void mekanosCalm(MekanosPatch &p) {
  for (int k : {MpChain, MpMutate, MpRuleWhen, MpNudge, MpYield}) p.v[size_t(k)] = 0;
  p.v[MpClock] = 3;
  for (int k : {MpX1To, MpX2To}) if (p.v[size_t(k)] == MxAddress) p.v[size_t(k)] = MxTimbre;   // (no other row picks its steps)
}
// DENSITY: a kit plays more of its steps than one sound would (40 %: a third of the loop, half of it for the hats)
void mekanosApplyFeel(MekanosPatch &p, const HolosFeel &f) {
  const int len = mekanosLength(p);
  const int role = mekanosRecipeRole(p.recipe);
  const float share = feelSpread(std::pow(feelShare(f.density), role == DrumHats ? .5f : role == DrumTexture ? 1.2f : .75f), mekanosClockRatio(p.v[MpClock]));
  p.v[MpHits] = int16_t(std::clamp(int(std::lround(share * len)), 1, len));
  p.v[MpRoll] = int16_t(f.ratchets ? std::clamp<int>(f.ratchet, 0, MekanosKnob) : 0);
}
void mekanosDrawRhythm(MekanosPatch &p, uint32_t seed, const HolosFeel *feel) {
  uint32_t s = mix32(seed ? seed : 1) | 1;
  const Recipe &r = recipeOf(p);
  const MekanosHits before = mekanosHitsOf(p);
  const bool structured = feel && feelStructured(feel->complexity, seed), crowded = !feel || feel->density >= FeelCrowded;
  MekanosPatch best = p;float bestD = -1;
  for (int tries = 0; tries < 64; ++tries) {
    MekanosPatch o = p;
    if (uni(s) < .35f) o.v[MpSteps] = int16_t(drawLength(s, r) - 1);
    Recipe g = r;if (tries >= 8) g.gen = int8_t(pick(s, 4));   // (past the first tries, any bones)
    if (!crowded && g.gen == GBounce) g.gen = GEuclid;   // (clusters: only with DENSITY high)
    drawSteps(o, s, g, structured ? (tries < 24 ? figureOf(r.role) : pick(s, 2) ? RfMotif : RfGround) : -1);
    assignSounds(o, s, structured);
    keepStepTones(o, s, p);
    o.v[MpRotate] = int16_t(structured || uni(s) < .6f ? 0 : pick(s, mekanosLength(o)));
    if (feel) mekanosApplyFeel(o, *feel);
    else o.v[MpHits] = int16_t(std::clamp(int(std::lround(mekanosHits(p) / float(mekanosLength(p)) * mekanosLength(o))), 1, mekanosLength(o)));
    if (tries >= 24) o.v[MpHits] = int16_t(std::clamp(int(o.v[MpHits]) + pick(s, 3) - 1, 1, mekanosLength(o)));
    o.seed = next(s) | 1;
    const MekanosHits now = mekanosHitsOf(o);
    if (!now.hits || now == before) continue;
    const float d = rhythmHeard({uint32_t(before.hits), before.length}, {uint32_t(now.hits), now.length});
    if (d >= RhythmNew) { p = o; return; }
    if (d > bestD) { bestD = d; best = o; }
  }
  if (bestD >= 0) p = best; else p.seed = next(s) | 1;
}
void mekanosVary(MekanosPatch &p, uint32_t seed, float amount) {
  uint32_t s = mix32(seed ? seed : 1) | 1;
  amount = std::clamp(amount, 0.f, 1.f);
  for (int k = 0; k < p.sounds; ++k) {
    for (int kk : {MpTimbre, MpColor, MpDecay, MpPitchAmt, MpPitchTime, MpFine}) {
      const float reach = kk == MpFine ? .04f : kk == MpPitchAmt ? .1f : .22f;
      kv(p, k, kk) = knobOf(kv(p, k, kk) / 1000.f + (uni(s) * 2 - 1) * reach * amount);
    }
    const Kind &kd = KindTable[kindOf(p, k)];
    if (uni(s) < amount * .25f) kv(p, k, MpModel) = kd.pal[pick(s, kd.palN)];   // another of its kind
    if (kd.tonal && uni(s) < amount * .3f) kv(p, k, MpNote) = int16_t(std::clamp(kv(p, k, MpNote) + pick(s, 13) - 6, 0, 127));
  }
  for (int k : {MpDepthA, MpDepthB}) p.v[size_t(k)] = knobOf(q(p, k) + (uni(s) * 2 - 1) * .22f * amount);
  for (auto &st : p.step) {
    for (int16_t *x : {&st.timbre, &st.color, &st.decay}) if (*x >= 0) *x = knobOf(*x / 1000.f + (uni(s) * 2 - 1) * .2f * amount);
    if (st.model >= 0 && uni(s) < amount * .15f) st.model = int8_t(pick(s, MekanosModels));
  }
  if (p.bentPreset) p.bent.bendHz = std::clamp(p.bent.bendHz * std::exp2((uni(s) - .5f) * amount), 20.f, 20000.f);
  mekanosShowSound(p, p.v[MpSound]);
}
void mekanosDrawSection(MekanosPatch &p, int section, uint32_t seed, int row) {
  uint32_t s = mix32(seed ? seed : 1) | 1;
  const Recipe &r = recipeOf(p);
  switch (std::clamp(section, 0, MekanosSections - 1)) {
  case MsecVoice: for (int k = 0; k < p.sounds; ++k) drawSoundVoice(p, s, k); drawStepTones(p, s); break;
  case MsecEnv: for (int k = 0; k < p.sounds; ++k) drawSoundEnv(p, s, k); break;
  case MsecLfo: drawLfos(p, s); if (!p.v[MpLfoA] && !p.v[MpLfoB]) p.v[MpLfoA] = int16_t(1 + pick(s, MekanosLfoShapes)); break;
  case MsecCross: { Recipe g = r;g.cross = 1;drawCross(p, s, g, row); break; }
  case MsecRhythm: mekanosDrawRhythm(p, next(s)); break;
  case MsecRolls: { drawRolls(p, s); for (auto &st : p.step) st.roll = int8_t(uni(s) < .35f ? 3 + pick(s, 7) : 0); break; }
  default: { Recipe g = r;g.rule = .8f;drawLogic(p, s, g, row); const int len = mekanosLength(p);
    for (int i = 0; i < MekanosLoopMax; ++i) { auto &st = p.step[size_t(i)]; st.exits = 0; if (i < len && uni(s) < .5f) for (int w = 1 + pick(s, 3); w > 0; --w) st.exits |= 1u << pick(s, len); } p.seed = next(s) | 1; break; }
  }
  mekanosShowSound(p, p.v[MpSound]);
}
} // namespace amalthea
