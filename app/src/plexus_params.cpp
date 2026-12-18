// PLEXUS's values: what each may be, its name and its text as the pedal's display writes them (docs/PLEXUS.md).
#include "plexus.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
namespace amalthea {
namespace {
const char *const Prints[PlexusSwitches] = {"MULTIPLY", "INSERT", "REPLACE", "OVERDUB", "RECORD", "READ FX", "UNDO", "RESET", "MUTRIG"};
const char *const Funcs[PlexusFuncs] = {"NONE", "RECORD", "OVERDUB", "REPLACE", "SUBSTITUTE", "INSERT", "INSTUT", "REVINS", "MULTIPLY", "STACK", "HALFDUB",
                                        "MUTE", "PAUSE", "MUTRIG", "UNDO", "TRIG", "START", "RESET", "READ FX"};
constexpr double Fractions[PlexusFractions] = {2, 7. / 4, 6. / 4, 4. / 3, 5. / 4, 1, 7. / 8, 6. / 8, 2. / 3, 5. / 8, 1. / 2, 7. / 16, 6. / 16, 1. / 3, 5. / 16,
                                               1. / 4, 7. / 32, 3. / 16, 1. / 6, 5. / 32, 1. / 8, 1. / 16, 1. / 32, 1. / 64};
const char *const FractionNames[PlexusFractions] = {".5", ".5s", ".5o", ".5t", ".5q", "1", "1s", "1o", "1t", "1q", "2", "2s", "2o", "2t", "2q", "4", "4s", "4o", "4t", "4q", "8", "16", "32", "64"};
const char *const Notes[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
constexpr int PitchE1 = 28;   // MIDI
constexpr double DriftBy[10] = {16, 8, 6, 4, 3, 2, 3. / 2, 4. / 3, 8. / 7, 16. / 15};
const char *const DriftNames[PlexusDrifts + 1] = {"OFF", "16", "8", "6", "4", "3", "2", "W", "X", "Y", "Z", "B16", "B8", "B6", "B4", "B3", "B2", "BW", "BX", "BY", "BZ", "B"};
constexpr double Rabits[PlexusRabits] = {1. / 32, 1. / 16, 1. / 12, 1. / 8, 1. / 6, 3. / 16, 1. / 4, 5. / 16, 1. / 3, 3. / 8, 1. / 2, 5. / 8, 2. / 3, 3. / 4, 7. / 8};
const char *const RabitNames[PlexusRabits + 1] = {"OFF", "1/32", "1/16", "1/12", "1/8", "1/6", "3/16", "1/4", "5/16", "1/3", "3/8", "1/2", "5/8", "2/3", "3/4", "7/8"};
constexpr int SpeedBars = 22, SpeedHz = 22;
constexpr double BarSpeeds[SpeedBars] = {16, 12, 8, 6, 4, 3, 2, 1, 1. / 2, 1. / 3, 1. / 4, 1. / 6, 1. / 8, 1. / 12, 1. / 16, 1. / 24, 1. / 32, 1. / 48, 1. / 64, 1. / 96, 1. / 128, 1. / 192};
const char *const BarSpeedNames[SpeedBars] = {"x16", "x12", "x8", "x6", "x4", "x3", "x2", "1", "/2", "/3", "/4", "/6", "/8", "/12", "/16", "/24", "/32", "/48", "/64", "/96", "/128", "/192"};
constexpr double HzSpeeds[SpeedHz] = {.05, .1, .2, .3, .5, .75, 1, 1.5, 2, 3, 4, 5, 6, 8, 10, 12, 16, 20, 30, 50, 75, 100};
const char *const HzSpeedNames[SpeedHz] = {"0.05 Hz", "0.1 Hz", "0.2 Hz", "0.3 Hz", "0.5 Hz", "0.75 Hz", "1 Hz", "1.5 Hz", "2 Hz", "3 Hz", "4 Hz", "5 Hz", "6 Hz", "8 Hz", "10 Hz", "12 Hz", "16 Hz", "20 Hz", "30 Hz", "50 Hz", "75 Hz", "100 Hz"};
static_assert(SpeedBars + SpeedHz + 37 == PlexusSpeeds, "the LFO's speeds");
const PlexusWave Waves[100] = {
#include "plexus_lfo.inc"
};
constexpr int QuantDivs[8] = {1, 2, 3, 4, 5, 7, 8, 16}, Syncs[8] = {0, 1, 2, 4, 8, 16, 24, 48}, ScrollDivs[5] = {1, 2, 4, 8, 16};
constexpr float Lpfs[14] = {24000, 16000, 12000, 10000, 8000, 6000, 5000, 4000, 3000, 2000, 1500, 1000, 700, 500};
constexpr float Hpfs[10] = {20, 30, 40, 50, 70, 100, 150, 200, 300, 500};
int in(int v, int lo, int hi) { return std::max(lo, std::min(hi, v)); }
std::string signedText(int v) { char b[16]; std::snprintf(b, sizeof b, "%+d", v); return b; }
std::string noteName(int midi) { return std::string(Notes[midi % 12]) + std::to_string(midi / 12 - 1); }
} // namespace

const char *plexusSwitchPrint(int sw) { return Prints[in(sw, 0, PlexusSwitches - 1)]; }
const char *plexusFuncName(int f) { return Funcs[in(f, 0, PlexusFuncs - 1)]; }
std::string plexusFuncText(int f, int when) {
  static const char *const tail[PlexusWhens] = {"", "/B", "/Q", "/R", "/BPM"};
  return std::string(plexusFuncName(f)) + (plexusFuncAllows(f, when) ? tail[in(when, 0, PlexusWhens - 1)] : "");
}
bool plexusFuncAllows(int f, int when) {
  if (when == PwNow) return true;
  switch (f) {
  case PfNone: case PfPause: case PfUndo: case PfReset: return false;
  case PfTrig: case PfStart: return when == PwQuant;
  case PfRecord: return when != PwRound;
  case PfMultiply: case PfStack: return when != PwBpm;
  default: return when == PwBar || when == PwQuant;
  }
}
bool plexusTwoStep(int f) { return f >= PfRecord && f <= PfMutrig; }
bool plexusCycling(int f) { return f == PfRecord || f == PfInsert || f == PfInstut || f == PfRevins || f == PfMultiply || f == PfStack; }

// ---- the ReadFX
bool PlexusFx::operator==(const PlexusFx &o) const {
  for (int p = 0; p < PlexusFxParams; ++p) if (plexusFxGet(*this, p) != plexusFxGet(o, p)) return false;
  return true;
}
const char *plexusFxParamName(int p) {
  static const char *const n[PlexusFxParams] = {"PITCH", "SAVARTS", "GLIDE", "REVERSE", "STUTTER", "DRIFT", "AUTO-F", "HABIT", "RABIT", "REDUX", "LFO", "SPEED", "DEPTH", "LENGTH", "START"};
  return n[in(p, 0, PlexusFxParams - 1)];
}
int plexusFxGet(const PlexusFx &f, int p) {
  switch (p) {
  case PxPitch: return f.pitch;
  case PxSavarts: return f.savarts;
  case PxGlide: return f.glide;
  case PxReverse: return f.reverse;
  case PxStutter: return f.stutter;
  case PxDrift: return f.drift;
  case PxFollow: return f.follow;
  case PxHabit: return f.habit;
  case PxRabit: return f.rabit;
  case PxRedux: return f.redux;
  case PxWave: return f.wave;
  case PxSpeed: return f.speed;
  case PxDepth: return f.depth;
  case PxLength: return f.length;
  default: return f.start;
  }
}
int plexusFxLow(int p) { return p == PxPitch ? -25 : p == PxSavarts ? -24 : p == PxLength ? 1 : 0; }
int plexusFxHigh(int p) {
  static const int hi[PlexusFxParams] = {24, 24, 100, 2, PlexusStutters, PlexusDrifts, PlexusFractions, 16, PlexusRabits, 255, 100, PlexusSpeeds - 1, 48, 16, 15};
  return hi[in(p, 0, PlexusFxParams - 1)];
}
int plexusFxRest(int p) { static const PlexusFx plain; return plexusFxGet(plain, p); }
void plexusFxSet(PlexusFx &f, int p, int v) {
  v = in(v, plexusFxLow(p), plexusFxHigh(p));
  switch (p) {
  case PxPitch: f.pitch = int8_t(v); break;
  case PxSavarts: f.savarts = int8_t(v); break;
  case PxGlide: f.glide = uint8_t(v); break;
  case PxReverse: f.reverse = uint8_t(v); break;
  case PxStutter: f.stutter = uint8_t(v); break;
  case PxDrift: f.drift = uint8_t(v); break;
  case PxFollow: f.follow = uint8_t(v); break;
  case PxHabit: f.habit = uint8_t(v); break;
  case PxRabit: f.rabit = uint8_t(v); break;
  case PxRedux: f.redux = uint8_t(v); break;
  case PxWave: f.wave = uint8_t(v); break;
  case PxSpeed: f.speed = uint8_t(v); break;
  case PxDepth: f.depth = uint8_t(v); break;
  case PxLength: f.length = uint8_t(v); break;
  default: f.start = uint8_t(v); break;
  }
}
std::string plexusFxText(const PlexusFx &f, int p) {
  const int v = plexusFxGet(f, p);
  switch (p) {
  case PxPitch: return v <= -25 ? "STOP" : signedText(v);
  case PxSavarts: return signedText(v);
  case PxReverse: return v == 2 ? "INF" : v ? "ON" : "OFF";
  case PxStutter: return plexusStutterName(v);
  case PxDrift: return plexusDriftName(v);
  case PxFollow: return plexusStutterName(v);
  case PxHabit: return v ? std::to_string(v) + (v == 1 ? " BAR" : " BARS") : "OFF";
  case PxRabit: return plexusRabitName(v);
  case PxRedux: return v ? std::to_string(v + 1) : "OFF";
  case PxWave: return v ? std::string(plexusWave(v).name) : "OFF";
  case PxSpeed: return plexusSpeedName(v);
  case PxDepth: return std::to_string(v) + (v == 5 || v == 7 || v == 12 || v == 19 || v == 24 || v == 36 || v == 48 ? "*" : "");
  case PxStart: return std::to_string(v + 1);
  default: return std::to_string(v);
  }
}
std::string plexusFxSummary(const PlexusFx &f) {
  static const char *const tag[PlexusFxParams] = {"Pit", "Sav", "Gli", "Rev", "Stt", "Dft", "A-F", "Hab", "Rab", "Rdx", "", "Spd", "Dep", "Len", "Sta"};
  std::string s;int n = 0;
  for (int p = 0; p <= PxWave && n < 4; ++p) {
    if (plexusFxGet(f, p) == plexusFxRest(p)) continue;
    if (!s.empty()) s += ' ';
    if (p == PxWave) s += "LFO:" + plexusFxText(f, p);
    else if (p == PxReverse) s += f.reverse == 2 ? "Rev:Inf" : "Rev:On";
    else if (p == PxHabit) s += "Hab:" + std::to_string(f.habit);
    else s += std::string(tag[p]) + ":" + plexusFxText(f, p);
    ++n;
  }
  return s.empty() ? "PLAIN" : s;
}
bool plexusFxPlain(const PlexusFx &f) {
  return f.pitch == 0 && f.savarts == 0 && !f.reverse && !f.stutter && !f.habit && !f.rabit && !f.redux && (!f.wave || !f.depth);
}
double plexusStutterBars(int i) { return i >= 1 && i <= PlexusFractions ? Fractions[i - 1] : 0; }
double plexusStutterHz(int i) { return i > PlexusFractions && i <= PlexusStutters ? 440 * std::pow(2.0, (PitchE1 + i - PlexusFractions - 1 - 69) / 12.0) : 0; }
const char *plexusStutterName(int i) {
  static const std::array<std::string, 37> pitches = [] { std::array<std::string, 37> n; for (int k = 0; k < 37; ++k) n[size_t(k)] = noteName(PitchE1 + k); return n; }();
  i = in(i, 0, PlexusStutters);
  return !i ? "OFF" : i <= PlexusFractions ? FractionNames[i - 1] : pitches[size_t(i - PlexusFractions - 1)].c_str();
}
double plexusDriftOf(int i) { return i <= 0 ? 0 : i <= 10 ? 1 / DriftBy[i - 1] : i <= 20 ? -1 / DriftBy[i - 11] : -1; }
const char *plexusDriftName(int i) { return DriftNames[in(i, 0, PlexusDrifts)]; }
double plexusRabitOf(int i) { return i <= 0 ? 0 : Rabits[in(i, 1, PlexusRabits) - 1]; }
const char *plexusRabitName(int i) { return RabitNames[in(i, 0, PlexusRabits)]; }
void plexusSpeedOf(int i, double &bars, double &hz) {
  i = in(i, 0, PlexusSpeeds - 1);bars = hz = 0;
  if (i < SpeedBars) bars = BarSpeeds[i];
  else if (i < SpeedBars + SpeedHz) hz = HzSpeeds[i - SpeedBars];
  else hz = 440 * std::pow(2.0, (PitchE1 + i - SpeedBars - SpeedHz - 69) / 12.0);
}
std::string plexusSpeedName(int i) {
  i = in(i, 0, PlexusSpeeds - 1);
  return i < SpeedBars ? BarSpeedNames[i] : i < SpeedBars + SpeedHz ? HzSpeedNames[i - SpeedBars] : noteName(PitchE1 + i - SpeedBars - SpeedHz);
}
const PlexusWave &plexusWave(int i) { return Waves[in(i, 1, 100) - 1]; }
float plexusStepValue(const PlexusStep &s, float x) {
  constexpr float Half = 1.5707963f;
  float y = x;
  if (s.from != s.to) switch (s.curve) {
    case 1: y = 1 - std::cos(Half * x); break;
    case 2: y = std::sin(Half * x); break;
    case 3: y = .5f - .5f * std::cos(2 * Half * x); break;
    default: break;
  }
  return (float(s.from) + (float(s.to) - float(s.from)) * y) * float(s.times) * (1.f / 48);
}

// ---- a Game's parameters
int plexusQuantDivOf(int i) { return QuantDivs[in(i, 0, 7)]; }
int plexusSyncOf(int i) { return Syncs[in(i, 0, 7)]; }
int plexusScrollDivOf(int i) { return ScrollDivs[in(i, 0, 4)]; }
float plexusLpfOf(int i) { return Lpfs[in(i, 0, 13)]; }
float plexusHpfOf(int i) { return Hpfs[in(i, 0, 9)]; }
const char *plexusParamName(int p) {
  static const char *const n[PlexusParamCount] = {"MIX", "FEEDBACK", "RFX GAIN", "QUANT DIV", "SCROLL DIV", "SCROLL QUANT", "BPM", "SYNC", "LOW PASS", "HIGH PASS", "PEDAL", "FORCE DRY", "KILL DRY"};
  return n[in(p, 0, PlexusParamCount - 1)];
}
int plexusParamLow(int p) { return p == PgBpm ? 30 : 0; }
int plexusParamHigh(int p) {
  static const int hi[PlexusParamCount] = {10, 10, 10, 7, 4, 2, 250, 7, 13, 9, PlexusExps - 1, 1, 1};
  return hi[in(p, 0, PlexusParamCount - 1)];
}
int plexusParamGet(const PlexusParams &q, int p) {
  switch (p) {
  case PgMix: return q.mix;
  case PgFeedback: return q.feedback;
  case PgFxGain: return q.fxGain;
  case PgQuantDiv: return q.quantDiv;
  case PgScrollDiv: return q.scrollDiv;
  case PgScrollQuant: return q.scrollQuant;
  case PgBpm: return q.bpm;
  case PgSync: return q.sync;
  case PgLpf: return q.lpf;
  case PgHpf: return q.hpf;
  case PgExp: return q.exp;
  case PgForceDry: return q.forceDry;
  default: return q.killDry;
  }
}
void plexusParamSet(PlexusParams &q, int p, int v) {
  v = in(v, plexusParamLow(p), plexusParamHigh(p));
  switch (p) {
  case PgMix: q.mix = uint8_t(v); break;
  case PgFeedback: q.feedback = uint8_t(v); break;
  case PgFxGain: q.fxGain = uint8_t(v); break;
  case PgQuantDiv: q.quantDiv = uint8_t(v); break;
  case PgScrollDiv: q.scrollDiv = uint8_t(v); break;
  case PgScrollQuant: q.scrollQuant = uint8_t(v); break;
  case PgBpm: q.bpm = uint8_t(v); break;
  case PgSync: q.sync = uint8_t(v); break;
  case PgLpf: q.lpf = uint8_t(v); break;
  case PgHpf: q.hpf = uint8_t(v); break;
  case PgExp: q.exp = uint8_t(v); break;
  case PgForceDry: q.forceDry = v != 0; break;
  default: q.killDry = v != 0; break;
  }
}
std::string plexusParamText(const PlexusParams &q, int p) {
  static const char *const exps[PlexusExps] = {"OFF", "FEEDBACK", "SWELL 1", "SWELL 2", "TAILS"};
  const int v = plexusParamGet(q, p);
  switch (p) {
  case PgMix: case PgFeedback: return "D/" + std::to_string(10 - v) + " FX/" + std::to_string(v);
  case PgQuantDiv: return std::to_string(plexusQuantDivOf(v));
  case PgScrollDiv: return std::to_string(plexusScrollDivOf(v));
  case PgScrollQuant: return v == 2 ? "/Q" : v ? "/B" : "OFF";
  case PgSync: return v ? std::to_string(plexusSyncOf(v)) + " PPQ" : "OFF";
  case PgLpf: { const int f = int(plexusLpfOf(v)); return f >= 1000 ? (f % 1000 ? "1.5 kHz" : std::to_string(f / 1000) + " kHz") : std::to_string(f) + " Hz"; }
  case PgHpf: return std::to_string(int(plexusHpfOf(v))) + " Hz";
  case PgExp: return exps[in(v, 0, PlexusExps - 1)];
  case PgForceDry: case PgKillDry: return v ? "ON" : "OFF";
  default: return std::to_string(v);
  }
}
void plexusCheck(PlexusGame &g) {
  for (auto &s : g.sw) {
    if (s.func >= PlexusFuncs) s.func = PfNone;
    if (!plexusFuncAllows(s.func, s.when)) s.when = PwNow;
    for (int p = 0; p < PlexusFxParams; ++p) plexusFxSet(s.fx, p, plexusFxGet(s.fx, p));
  }
  for (int p = 0; p < PlexusParamCount; ++p) plexusParamSet(g.p, p, plexusParamGet(g.p, p));
}
} // namespace amalthea
