// SPDX-License-Identifier: GPL-3.0-or-later
// The VCS3's table: its two panels' controls and the 256 places of its matrix, what of a patch is heard, how the draws and the SEQUENCER may move
// it, and how its recipes are written (docs/VCS3.md). Its sound: vault_vcs3_dsp.cpp; its panel: vault_vcs3_ui.cpp.
#include "vault_vcs3.hpp"
#include "vault_ui.hpp"
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <functional>
namespace amalthea {
const char *const emRowName[EmRows] = {"OSC 1 SINE", "OSC 1 RAMP", "OSC 2 SQUARE", "OSC 2 TRIANGLE", "OSC 3 SQUARE", "OSC 3 TRIANGLE", "NOISE", "INPUT 1", "INPUT 2", "FILTER", "TRAPEZOID", "ENVELOPE SIGNAL", "RING MODULATOR", "REVERB", "STICK LEFT-RIGHT", "STICK UP-DOWN"};
const char *const emColumnName[EmColumns] = {"METER", "OUTPUT 1", "OUTPUT 2", "ENVELOPE SHAPER", "RING A", "RING B", "REVERB", "FILTER", "OSC 1 FREQUENCY", "OSC 2 FREQUENCY", "OSC 3 FREQUENCY", "DECAY", "REVERB MIX", "FILTER FREQUENCY", "LEVEL 1", "LEVEL 2"};
namespace {
const char *const RowId[EmRows] = {"sin1", "ramp1", "sq2", "tri2", "sq3", "tri3", "noise", "in1", "in2", "flt", "trap", "env", "ring", "rev", "x", "y"}, *const ColumnId[EmColumns] = {"meter", "out1", "out2", "env", "ra", "rb", "rev", "flt", "f1", "f2", "f3", "dec", "mix", "cut", "lev1", "lev2"};
const char *const wOff[] = {"OFF", "ON"}, *const wPin[] = {"NO PIN", "WHITE 2.7K", "RED 2.7K", "GREEN 68K"}, *const wFrom[] = {"KEYS", "VELOCITY", "TOUCH", "WHEEL", "OUTPUT 1", "OUTPUT 2"}, *const wGate[] = {"HOLD", "TAP"}, *const wKeys[] = {"LAST", "LOWEST", "HIGHEST"};
constexpr uint32_t Cap = 0xe8e6e0;
float at(int steps, int place) { return (float(place) + .5f) / float(steps); }
struct Table {
  std::deque<std::string> text; std::vector<VaultParam> q; std::vector<VaultSection> section; int cc = 0;
  const char *keep(const std::string &s) { text.push_back(s); return text.back().c_str(); }
  VaultParam &add(const char *id, const char *name, const char *label, float def, float roam) {
    static const int free[] = {5, 8, 9, 10, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 33, 34, 35, 36, 37, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 68, 69, 70, 71, 72, 73, 75, 76, 77, 78, 79, 80};
    VaultParam p; p.id = id; p.name = name; p.label = label; p.section = uint8_t(section.size() - 1); p.control = VcKnob; p.def = def; p.roam = roam; p.colour = Cap; p.cc = int16_t(free[cc++]); q.push_back(p); ++section.back().count; return q.back();
  }
  void open(const char *n) { section.push_back({n, int(q.size()), 0}); }
  void pick(const char *id, const char *name, const char *label, const char *const *words, int n, int def, float roam) { auto &p = add(id, name, label, at(n, def), roam); p.control = VcSwitch; p.steps = uint8_t(n); p.unit = VuWords; p.words = words; }
  void dial(const char *id, const char *name, float def) { auto &p = add(id, name, "FREQUENCY", def, .5f); p.notches = EmDial; p.unit = VuHz; }
  void both(const char *id, const char *name, const char *label, float def, float roam) { add(id, name, label, def, roam).unit = VuBipolar; }
  Table() {
    open("OSCILLATOR 1"); dial("o1", "OSC 1 FREQUENCY", .6f); pick("k1", "OSC 1 KEYS", "KEYS", wOff, 2, 1, 0); both("shape1", "OSC 1 SHAPE", "SHAPE", .5f, 1); add("sin1", "OSC 1 SINE LEVEL", "SINE", 0, .6f); add("ramp1", "OSC 1 RAMP LEVEL", "RAMP", 0, .6f);
    open("OSCILLATOR 2"); dial("o2", "OSC 2 FREQUENCY", .6f); pick("k2", "OSC 2 KEYS", "KEYS", wOff, 2, 1, 0); both("shape2", "OSC 2 SHAPE", "SHAPE", .5f, 1); add("sq2", "OSC 2 SQUARE LEVEL", "SQUARE", 0, .6f); add("tri2", "OSC 2 TRIANGLE LEVEL", "TRIANGLE", 0, .6f);
    open("OSCILLATOR 3"); dial("o3", "OSC 3 FREQUENCY", .4f); pick("k3", "OSC 3 KEYS", "KEYS", wOff, 2, 0, 0); both("shape3", "OSC 3 SHAPE", "SHAPE", .5f, 1); add("sq3", "OSC 3 SQUARE LEVEL", "SQUARE", 0, .6f); add("tri3", "OSC 3 TRIANGLE LEVEL", "TRIANGLE", 0, .6f);
    open("NOISE GENERATOR"); both("colour", "NOISE COLOUR", "COLOUR", .5f, 1); add("noise", "NOISE LEVEL", "LEVEL", 0, .7f);
    open("INPUT AMPLIFIERS"); add("in1", "INPUT 1 LEVEL", "INPUT 1", 0, .4f); pick("from1", "INPUT 1 FROM", "", wFrom, EmFroms, EfKeys, 0); add("in2", "INPUT 2 LEVEL", "INPUT 2", 0, .4f); pick("from2", "INPUT 2 FROM", "", wFrom, EmFroms, EfVelocity, 0);
    open("RING MODULATOR"); add("ring", "RING MODULATOR LEVEL", "LEVEL", .75f, .5f); open("FILTER / OSCILLATOR"); { auto &p = add("cut", "FILTER FREQUENCY", "FREQUENCY", .5f, .9f); p.unit = VuHz; p.notches = 660; } pick("kcut", "FILTER KEYS", "KEYS", wOff, 2, 0, .2f); add("res", "FILTER RESPONSE", "RESPONSE", .2f, .9f); add("flt", "FILTER LEVEL", "LEVEL", .8f, .4f);
    open("ENVELOPE SHAPER"); add("atk", "ATTACK", "ATTACK", 0, .5f).unit = VuSeconds; add("on", "ON", "ON", .1f, .5f).unit = VuSeconds; add("dec", "DECAY", "DECAY", .6f, .7f).unit = VuSeconds; add("off", "OFF", "OFF", 1, .2f).unit = VuSeconds; add("trap", "TRAPEZOID LEVEL", "TRAPEZOID", 0, .5f); add("env", "ENVELOPE SIGNAL LEVEL", "SIGNAL", .82f, .3f);
    open("REVERBERATION"); add("mix", "REVERB MIX", "MIX", .25f, .4f); add("rev", "REVERB LEVEL", "LEVEL", .8f, .3f);
    open("OUTPUT FILTERS"); both("tone1", "OUTPUT FILTER 1", "FILTER 1", .5f, .4f); both("tone2", "OUTPUT FILTER 2", "FILTER 2", .5f, .4f); pick("mute1", "OUTPUT 1 SWITCH", "1", wOff, 2, 1, 0); pick("mute2", "OUTPUT 2 SWITCH", "2", wOff, 2, 1, 0);
    open("MATRIX"); for (int r = 0; r < EmRows; ++r) for (int c = 0; c < EmColumns; ++c) { VaultParam p; p.id = keep(std::string(RowId[r]) + ">" + ColumnId[c]); p.name = keep(std::string(emRowName[r]) + " > " + emColumnName[c]); p.section = uint8_t(section.size() - 1); p.control = VcPin; p.steps = EmPinKinds; p.unit = VuWords; p.words = wPin; p.def = at(EmPinKinds, 0); p.roam = .5f; q.push_back(p); ++section.back().count; }
    open("JOYSTICK"); both("x", "STICK LEFT-RIGHT", "", .5f, 1); both("y", "STICK UP-DOWN", "", .5f, 1); add("rx", "RANGE LEFT-RIGHT", "RANGE", 0, .5f); add("ry", "RANGE UP-DOWN", "RANGE", 0, .5f); pick("button", "ATTACK BUTTON", "ATTACK", wOff, 2, 0, 0);
    open("OUTPUT CHANNELS"); add("lev1", "OUTPUT 1 LEVEL", "LEVEL 1", .7f, 0); add("lev2", "OUTPUT 2 LEVEL", "LEVEL 2", .7f, 0); both("pan1", "OUTPUT 1 PAN", "PAN 1", .15f, .3f); both("pan2", "OUTPUT 2 PAN", "PAN 2", .85f, .3f);
    open("KEYBOARD"); add("vel", "VELOCITY TO VOLUME", "VELOCITY", .45f, 0); pick("gate", "ENVELOPE BY KEYS", "GATE", wGate, 2, 0, 0); pick("keys", "KEY THAT COUNTS", "KEYS", wKeys, 3, 0, 0); { auto &p = add("volume", "VOLUME", "VOLUME", .7f, 0); p.cc = 78; }
  }
};
const Table &T() { static const Table t; return t; }
const VaultParam &P(int k) { return T().q[size_t(k)]; }
int S(const float *v, int k) { return vaultPlace(P(k), v[k]); }
constexpr int LevelOf[EmRows] = {EmSine, EmRamp, EmSquare2, EmTri2, EmSquare3, EmTri3, EmNoise, EmIn1, EmIn2, EmFilter, EmTrap, EmSignal, EmRing, EmReverb, EmRangeX, EmRangeY};
constexpr float VoltsOf[EmRows] = {1, 2, 2, 1.5f, 2, 1.5f, 1.5f, 0, 0, 0, 3, 0, 0, 0, 2, 2};   // how far each goes either way with its level full up (0: that depends)
// what a row needs of the columns to sound (its module's inputs), signals first
void inputs(int row, uint32_t &c) {
  auto on = [&](std::initializer_list<int> l) { for (int k : l) c |= 1u << k; };
  switch (row) { case ErSine: case ErRamp: on({EcF1}); break; case ErSquare2: case ErTri2: on({EcF2}); break; case ErSquare3: case ErTri3: on({EcF3}); break; case ErFilter: on({EcFilter, EcCut}); break; case ErTrap: on({EcDecay}); break; case ErSignal: on({EcShaper, EcDecay}); break; case ErRing: on({EcRingA, EcRingB}); break; case ErReverb: on({EcReverb, EcMix}); break; default: break; }
}
int rowOf(int k) {   // the module a knob belongs to, by one of its rows; -1: none
  if (k <= EmRamp) return ErSine; if (k <= EmTri2) return ErSquare2; if (k <= EmTri3) return ErSquare3; if (k <= EmNoise) return ErNoise; if (k <= EmFrom1) return ErIn1; if (k <= EmFrom2) return ErIn2; if (k == EmRing) return ErRing; if (k <= EmFilter) return ErFilter; if (k <= EmSignal) return ErTrap; if (k <= EmReverb) return ErReverb; if (k == EmStickX || k == EmRangeX) return ErStickX; if (k == EmStickY || k == EmRangeY) return ErStickY; return -1;
}
bool idle(const float *v, int k) {
  uint32_t rows, columns; emHeard(v, rows, columns); auto row = [&](int r) { return (rows >> r & 1) != 0; };
  if (emIsPin(k)) return !(columns >> ((k - EmPins) % EmColumns) & 1); for (int r = 0; r < EmRows; ++r) if (LevelOf[r] == k) return !row(r);
  switch (k) {
    case EmF1: case EmKey1: return !row(ErSine) && !row(ErRamp); case EmShape1: return !row(ErSine); case EmF2: case EmKey2: case EmShape2: return !row(ErSquare2) && !row(ErTri2); case EmF3: case EmKey3: case EmShape3: return !row(ErSquare3) && !row(ErTri3);
    case EmColour: return !row(ErNoise); case EmFrom1: return !row(ErIn1); case EmFrom2: return !row(ErIn2); case EmCut: case EmKeyCut: case EmResponse: return !row(ErFilter); case EmAttack: case EmOn: case EmDecay: case EmOff: case EmButton: case EmGate: return !row(ErTrap) && !row(ErSignal); case EmMix: return !row(ErReverb);
    case EmStickX: return !row(ErStickX) || v[EmRangeX] < .02f; case EmStickY: return !row(ErStickY) || v[EmRangeY] < .02f; case EmTone1: case EmPan1: case EmLevel1: return !(columns >> EcOut1 & 1); case EmTone2: case EmPan2: case EmLevel2: return !(columns >> EcOut2 & 1); case EmVelocity: return true; default: return false;
  }
}
bool pitched(const float *v, int r) { return r <= ErRamp ? S(v, EmKey1) : r <= ErTri2 ? S(v, EmKey2) : r <= ErTri3 ? S(v, EmKey3) : false; }
bool fixed(const float *v, int k) {   // the tuning, and whatever voltage stands on a pitch that follows the keys
  if (k == EmF1 || k == EmF2 || k == EmF3) return S(v, k + 1) != 0; if (k == EmCut) return S(v, EmKeyCut) != 0; if ((k == EmIn1 && S(v, EmFrom1) == EfKeys) || (k == EmIn2 && S(v, EmFrom2) == EfKeys)) return true;
  for (int r = 0; r < EmRows; ++r) if (LevelOf[r] == k || (r == ErStickX && k == EmStickX) || (r == ErStickY && k == EmStickY) || (r >= ErStickX && LevelOf[r] == k)) for (int c = EcF1; c <= EcF3; ++c) if (pitched(v, c == EcF1 ? ErSine : c == EcF2 ? ErSquare2 : ErSquare3) && emPinAt(v, r, c)) return true; return false;
}
// ---- MODULATION and the right stick: colour, shares, times, slow speeds. Pitches, levels of the outputs and pins stay out
VaultSway sway(int k) {
  if (P(k).steps) return {}; switch (k) {
    case EmF3: return {1, .1f}; case EmShape1: case EmShape2: case EmShape3: return {1.4f, .3f}; case EmSine: case EmRamp: case EmSquare2: case EmTri2: case EmSquare3: case EmTri3: return {.6f, .16f}; case EmColour: return {1.2f, .3f}; case EmNoise: return {.6f, .15f}; case EmIn1: case EmIn2: return {.3f, .1f};
    case EmRing: return {.4f, .12f}; case EmCut: return {3, .13f}; case EmResponse: return {1.6f, .2f}; case EmFilter: return {.2f, .08f}; case EmAttack: return {.3f, .2f}; case EmOn: return {.6f, .2f}; case EmDecay: return {1.3f, .16f}; case EmTrap: return {.7f, .12f}; case EmMix: return {.7f, .25f}; case EmTone1: case EmTone2: return {.6f, .3f}; case EmPan1: case EmPan2: return {.5f, .35f}; case EmStickX: case EmStickY: return {1.6f, .35f}; default: return {};
  }
}
VaultSway modulate(const float *v, int k) {
  if (k == VaultSeqTouch) { uint32_t rows, columns; emHeard(v, rows, columns); return (rows >> ErIn1 & 1 && S(v, EmFrom1) == EfTouch) || (rows >> ErIn2 & 1 && S(v, EmFrom2) == EfTouch) ? VaultSway{1, .5f} : VaultSway{}; }
  if (idle(v, k) || fixed(v, k)) return {}; VaultSway s = sway(k); if (s.weight <= 0) return {}; if (k == EmF3 && emHz3(v[k]) > 25) return {};   // (a pitch by now)
  if (k == EmCut && v[EmResponse] > .52f) s.depth = .06f; s.depth *= .75f; return s;
}
float back(float (*f)(float), float want) { float a = 0, b = 1; for (int n = 0; n < 26; ++n) { const float m = (a + b) / 2; (f(m) < want ? a : b) = m; } return (a + b) / 2; }
float offTime(float x) { const float t = emOffTime(x); return t < 0 ? 1e9f : t; }

// ---- the recipes. A knob by its travel, 0 to 100, a switch by its place; o1, o2, o3 in semitones from the key ("0st") or in Hz (then it leaves the
// keys alone); a level in volts, as far as it goes each way ("tri3 .2v"); times in ms or s; an input that hears KEYS in per cent of the keys' own
// steps; pins "row>column/column", ".g" after a column for a green one, ".r" for a red. The rest is as the table has it.
enum : uint8_t { PhBass, PhLead, PhSeq, PhHit, PhDrone, PhSelf, PhArp, PhSlow, PhKeys, PhSparse, PhLow, PhPulse, PhSeven, PhCluster, PhCall, PhHold, PhWide, Phrases };
struct EmRecipe { const char *name, *family, *text; uint8_t phrase; };
#include "vault_vcs3_recipes.inc"
constexpr int Count = int(sizeof Recipes / sizeof *Recipes);
#include "vault_vcs3_loudness.inc"
std::vector<std::string> faults;
void write(const char *text, float *v, const std::function<void(const std::string &)> &fault) {
  auto find = [](const char *const *l, int m, const std::string &s) { for (int k = 0; k < m; ++k) if (s == l[k]) return k; return -1; };
  for (const char *c = text; *c;) {
    while (*c == ' ' || *c == ',') ++c; const char *b = c; while (*c && *c != ',') ++c; std::string t(b, c); while (!t.empty() && t.back() == ' ') t.pop_back(); if (t.empty()) continue;
    if (const size_t p = t.find('>'); p != std::string::npos) {
      const int r = find(RowId, EmRows, t.substr(0, p)); if (r < 0) { fault("no output " + t); continue; } std::string rest = t.substr(p + 1);
      while (!rest.empty()) { const size_t e = rest.find('/'); std::string w = rest.substr(0, e); rest = e == std::string::npos ? "" : rest.substr(e + 1); int kind = EpWhite; if (const size_t d = w.find('.'); d != std::string::npos) { kind = w[d + 1] == 'g' ? EpGreen : w[d + 1] == 'r' ? EpRed : 0; w = w.substr(0, d); } const int d = find(ColumnId, EmColumns, w); if (d < 0 || !kind) fault("no input " + t); else v[emPin(r, d)] = at(EmPinKinds, kind); } continue;
    }
    const size_t gap = t.find(' '); int k = -1; for (int p = 0; p < Vcs3Params; ++p) if (gap != std::string::npos && t.compare(0, gap, P(p).id) == 0) k = p; if (k < 0) { fault("no " + t); continue; }
    const std::string w = t.substr(gap + 1); char *e = nullptr; const float x = std::strtof(w.c_str(), &e); const std::string unit(e); if (e == w.c_str()) { fault("no number in " + t); continue; } const bool osc = k == EmF1 || k == EmF2 || k == EmF3;
    if (unit == "st") { if (!osc) fault("no pitch: " + t); v[k] = (k == EmF3 ? 1 + std::log2(261.6256f / 500) / 15 : .6f) + x / 180; v[k + 1] = at(2, 1); if (v[k] < 0 || v[k] > 1) fault("too far: " + t); }
    else if (unit == "hz") { if (!osc && k != EmCut) fault("no Hz: " + t); v[k] = std::clamp(back(k == EmF3 ? emHz3 : k == EmCut ? emCutHz : emHz, x), 0.f, 1.f); if (osc) v[k + 1] = at(2, 0); }
    else if (unit == "v") { int r = -1; for (int i = 0; i < EmRows; ++i) if (LevelOf[i] == k) r = i; if (r < 0 || VoltsOf[r] <= 0) { fault("no volts: " + t); continue; } if (x > VoltsOf[r]) fault("too far: " + t); v[k] = r >= ErStickX ? x / VoltsOf[r] : emUnlog(x / VoltsOf[r]); }
    else if (unit == "%") { if (k != EmIn1 && k != EmIn2) fault("what is " + t); v[k] = emUnlog(x * .005f); }
    else if (unit == "ms" || unit == "s") { const float s = unit == "s" ? x : x * .001f; if (k < EmAttack || k > EmOff) fault("no time: " + t); v[k] = back(k == EmAttack ? emAttack : k == EmOn ? emOnTime : k == EmDecay ? emDecay : offTime, s); }
    else if (!unit.empty()) fault("what is " + t); else if (P(k).steps) { if (x < 0 || x >= float(P(k).steps)) fault("no place " + t); v[k] = at(P(k).steps, int(x)); } else { if (x < 0 || x > 100) fault("too far: " + t); v[k] = x * .01f; }
  }
  if (S(v, EmKeyCut) && v[EmResponse] > .6f) v[EmCut] += .29f / 132 * std::min(1.45f, std::pow((v[EmResponse] - .6f) * 5, .75f));   // (an oscillating ladder sinks a little below its dial: tuned by ear, as one would)
  uint32_t a, b; if (!emHeard(v, a, b)) fault("nothing reaches an output"); for (int r = 0; r < EmRows; ++r) for (int c = 0; c < EmColumns; ++c) if (emPinAt(v, r, c)) { if (!(b >> c & 1) && c != EcMeter) fault(std::string("a pin for nothing: ") + RowId[r] + ">" + ColumnId[c]); else if (v[LevelOf[r]] < .01f) fault(std::string("no level: ") + RowId[r]); }
}
void read(int n, float *v) { const auto &q = Recipes[n]; v[EmVolume] = n < int(sizeof Vcs3Loudness) ? float(Vcs3Loudness[n]) * .01f : .7f; write(q.text, v, [&](const std::string &s) { faults.push_back(std::string(q.name) + ": " + s); }); }
// ---- what a recipe is heard with when PLAY is on: sixteenths, in C, a note at a time
const VaultPhraseNote nBass[] = {{0,4,36,110,0},{6,1,48,82,0},{8,3,39,98,0},{13,2,34,90,0},{16,5,36,108,0},{23,1,43,80,0},{25,3,46,96,0},{30,2,41,88,0},{32,4,36,110,0},{39,1,51,84,0},{40,3,31,100,0},{45,2,43,92,0},{48,7,34,108,40},{57,2,46,84,0},{61,3,35,98,0}};
const VaultPhraseNote nLead[] = {{0,5,60,98,10},{7,3,66,86,0},{12,8,65,104,50},{22,2,58,84,0},{25,6,61,96,20},{33,3,53,88,0},{38,12,68,106,80},{54,3,63,82,0},{58,5,60,94,0},{66,6,71,102,40},{75,4,65,90,0},{80,12,59,104,90}};
const VaultPhraseNote nSeq[] = {{0,1,36,112,0},{1,1,48,78,0},{3,1,55,92,0},{4,1,42,100,0},{6,1,60,84,0},{7,1,49,96,0},{9,1,37,106,0},{10,1,53,80,0},{12,1,46,98,0},{13,1,61,86,0},{15,1,41,76,0},{16,1,36,112,0},{18,1,54,90,0},{19,1,43,82,0},{21,1,59,100,0},{22,1,48,78,0},{24,1,39,104,0},{26,1,51,88,0},{27,1,63,94,0},{29,1,44,80,0},{30,1,56,98,0}};
const VaultPhraseNote nHit[] = {{0,2,48,116,0},{3,1,60,84,0},{5,1,55,96,0},{8,2,42,110,0},{11,1,67,80,0},{12,1,51,100,0},{16,2,48,114,0},{18,1,73,78,0},{21,2,57,104,0},{24,1,39,112,0},{26,1,64,86,0},{27,1,61,90,0},{30,1,46,98,0}};
const VaultPhraseNote nDrone[] = {{0,94,36,88,40},{96,62,43,84,80}};
const VaultPhraseNote nSelf[] = {{0,62,48,100,30},{64,62,54,96,70}};
const VaultPhraseNote nArp[] = {{0,1,48,104,0},{2,1,54,84,0},{4,1,61,94,0},{5,1,65,78,0},{8,1,71,102,0},{10,1,63,84,0},{12,1,58,92,0},{15,1,51,80,0},{16,1,46,104,0},{18,1,53,84,0},{20,1,60,94,0},{21,1,68,78,0},{24,1,73,102,0},{26,1,66,84,0},{28,1,59,92,0},{31,1,52,80,0}};
const VaultPhraseNote nSlow[] = {{0,28,48,84,40},{32,22,58,88,60},{58,20,53,80,30},{80,30,63,92,90},{114,12,50,82,40}};
const VaultPhraseNote nKeys[] = {{0,3,60,100,0},{5,2,65,86,0},{8,4,58,104,0},{14,2,63,82,0},{18,4,70,98,0},{24,3,61,90,0},{28,3,54,100,0},{34,2,59,86,0},{38,5,66,104,0},{46,2,57,80,0},{49,4,62,96,0},{56,6,55,92,0}};
const VaultPhraseNote nSparse[] = {{0,4,48,112,0},{14,3,62,92,0},{23,2,55,100,0},{40,6,43,110,30},{55,2,69,84,0},{64,3,51,106,0},{75,2,58,90,0},{86,5,39,112,0}};
const VaultPhraseNote nLow[] = {{0,3,36,112,0},{3,1,36,76,0},{5,2,48,96,0},{8,1,35,88,0},{10,3,43,106,0},{15,1,31,92,0},{16,2,36,112,0},{20,3,39,98,30},{25,1,51,84,0},{26,1,38,78,0},{28,5,32,108,40},{35,1,44,80,0},{37,3,36,110,0},{42,1,55,94,0},{43,2,41,86,0},{47,1,30,100,0}};
const VaultPhraseNote nPulse[] = {{0,1,43,120,0},{2,1,43,58,0},{3,1,43,84,0},{5,1,43,104,0},{6,1,43,48,0},{8,1,46,118,0},{10,1,43,70,0},{11,1,43,92,0},{13,1,55,110,0},{14,1,43,54,0},{16,1,41,122,0},{18,1,41,64,0},{19,1,41,88,0},{21,1,53,108,0},{23,1,41,76,0},{24,1,48,116,0},{26,1,41,52,0},{27,1,60,98,0},{29,1,41,82,0},{30,1,39,112,0}};
const VaultPhraseNote nSeven[] = {{0,1,48,112,0},{2,1,55,80,0},{3,2,51,96,0},{5,1,63,88,0},{7,1,46,110,0},{8,1,58,74,0},{10,2,53,98,0},{13,1,67,84,0},{14,1,48,112,0},{16,1,60,90,0},{17,1,54,76,0},{19,2,61,102,0},{21,1,43,108,0},{23,1,56,82,0},{24,1,70,94,0},{26,1,50,78,0}};
const VaultPhraseNote nCluster[] = {{0,1,62,110,0},{1,1,67,78,0},{2,1,61,92,0},{3,1,70,104,0},{13,1,50,112,0},{14,1,56,80,0},{22,1,73,96,0},{23,1,66,84,0},{24,1,59,100,0},{25,1,54,72,0},{26,2,45,114,0},{39,1,64,90,0},{44,1,52,108,0},{45,1,71,76,0},{46,1,57,98,0},{55,3,48,112,0}};
const VaultPhraseNote nCall[] = {{0,3,45,108,20},{4,2,48,88,0},{8,5,43,100,50},{20,2,64,96,0},{23,1,67,80,0},{25,4,62,104,40},{36,2,47,110,0},{39,6,41,94,70},{52,1,69,92,0},{54,1,66,84,0},{56,5,61,102,30}};
const VaultPhraseNote nHold[] = {{0,10,45,104,60},{13,7,52,86,20},{24,11,57,98,90},{38,3,50,80,0},{44,12,43,110,70},{60,9,61,90,40},{72,4,54,84,0},{80,13,48,102,100}};
const VaultPhraseNote nWide[] = {{0,3,36,112,0},{11,2,72,88,0},{19,4,55,102,20},{34,2,79,80,0},{41,3,43,110,0},{53,1,66,92,0},{56,5,50,98,40},{73,2,84,76,0},{80,4,39,108,0},{91,2,61,86,0}};
#define PH(n, l) {n, int(sizeof n / sizeof *n), l}
const VaultPhrase PhraseTable[Phrases] = {PH(nBass, 64), PH(nLead, 96), PH(nSeq, 32), PH(nHit, 32), PH(nDrone, 160), PH(nSelf, 128), PH(nArp, 32), PH(nSlow, 128), PH(nKeys, 64), PH(nSparse, 96), PH(nLow, 48), PH(nPulse, 32), PH(nSeven, 28), PH(nCluster, 64), PH(nCall, 64), PH(nHold, 96), PH(nWide, 104)};
#undef PH
uint32_t scopes(int r) {
  auto b = [](std::initializer_list<int> l) { uint32_t m = 0; for (int k : l) m |= 1u << k; return m; };
  switch (Recipes[std::clamp(r, 0, Count - 1)].phrase) { case PhBass: return b({VqBass, VqOstinato}); case PhLead: return b({VqLead, VqOstinato}); case PhSeq: return b({VqOstinato, VqBass, VqArp}); case PhHit: return b({VqPercussion, VqOstinato}); case PhArp: return b({VqArp, VqOstinato, VqLead}); case PhSlow: return b({VqLead, VqDrone}); case PhKeys: return b({VqLead, VqArp, VqOstinato}); case PhSparse: case PhWide: case PhCluster: return b({VqPercussion, VqLead}); case PhLow: return b({VqBass, VqOstinato}); case PhPulse: case PhSeven: return b({VqOstinato, VqBass, VqArp}); case PhCall: return b({VqLead, VqOstinato}); case PhHold: return b({VqLead, VqDrone}); default: return b({VqDrone}); }
}
// A new tone out of several. What decides a patch is its matrix: a control column comes over whole, with the knobs of the outputs on it as long as
// the patch does nothing else with them; so does what makes the sound at a signal input. The tuning stays in the family.
void cross(float *v, const VaultParents &p) {
  auto part = [&](int a, int b, const float *o) { std::copy(o + a, o + b + 1, v + a); }; static constexpr int First[EmRows] = {EmF1, EmF1, EmF2, EmF2, EmF3, EmF3, EmColour, EmIn1, EmIn2, EmCut, EmAttack, EmAttack, EmRing, EmMix, EmStickX, EmStickY}, Last[EmRows] = {EmRamp, EmRamp, EmTri2, EmTri2, EmTri3, EmTri3, EmNoise, EmFrom1, EmFrom2, EmFilter, EmSignal, EmSignal, EmRing, EmReverb, EmStickX, EmStickY};
  auto busy = [&](int r) { for (int c = 1; c < EmColumns; ++c) for (int q = 0; q < EmRows; ++q) if (First[q] == First[r] && emPinAt(v, q, c)) return true; return false; };
  auto column = [&](int c, const float *o) { for (int r = 0; r < EmRows; ++r) v[emPin(r, c)] = P(emPin(r, c)).def; for (int r = 0; r < EmRows; ++r) if (emPinAt(o, r, c)) { const int module = r == ErSine || r == ErRamp ? int(EcF1) : r == ErSquare2 || r == ErTri2 ? int(EcF2) : r == ErSquare3 || r == ErTri3 ? int(EcF3) : -1; if (module == c && pitched(v, r)) continue; if (!busy(r)) { part(First[r], Last[r], o); if (r >= ErStickX) v[r == ErStickX ? EmRangeX : EmRangeY] = o[r == ErStickX ? EmRangeX : EmRangeY]; } else if (v[LevelOf[r]] < .05f) v[LevelOf[r]] = o[LevelOf[r]]; v[emPin(r, c)] = o[emPin(r, c)]; } };
  for (int c : {EcF1, EcF2, EcF3}) if (p.chance() < .28f) column(c, p.other(true)); for (int c : {EcCut, EcDecay, EcMix, EcLevel1, EcLevel2}) if (p.chance() < .4f) column(c, p.other(p.chance() < .5f)); for (int c : {EcRingA, EcRingB, EcFilter}) if (p.chance() < .22f) column(c, p.other(p.chance() < .6f));
  static const struct { int first, last; float often, near; } knobs[] = {{EmCut, EmFilter, .35f, .6f}, {EmAttack, EmOff, .45f, .7f}, {EmShape1, EmShape1, .4f, .3f}, {EmShape2, EmShape2, .4f, .3f}, {EmShape3, EmShape3, .4f, .3f}, {EmColour, EmColour, .4f, .3f}, {EmTrap, EmTrap, .3f, .6f}, {EmMix, EmMix, .3f, .7f}, {EmStickX, EmStickY, .3f, .5f}, {EmPan1, EmPan2, .3f, .4f}};
  for (auto &q : knobs) if (p.chance() < q.often) part(q.first, q.last, p.other(p.chance() < q.near));
  for (int r = 0; r < EmRows; ++r) for (int c = 1; c < EmColumns; ++c) if (emPinAt(v, r, c) && v[LevelOf[r]] < .02f) v[LevelOf[r]] = c >= EcF1 ? .35f : .6f;   // (a pin and no level: something)
  for (int c = EcF1; c <= EcF3; ++c) for (int r = 0; r < EmRows; ++r) if (emSlides(v, r, c) > .55f) v[emPin(r, c)] = P(emPin(r, c)).def;   // (nothing glides)
  if (emGated(v)) { const float t = emDecay(v[EmDecay]) + emOnTime(v[EmOn]); if (t < .03f) v[EmDecay] = .55f; }
}
bool fine(const float *v) { for (int c = EcF1; c <= EcF3; ++c) for (int r = 0; r < EmRows; ++r) if (emSlides(v, r, c) > .55f) return false; return true; }
float rise(const float *v) { if (!emGated(v)) return 0; const float a = emAttack(v[EmAttack]); return a > .08f ? a * .7f : 0; }
std::string number(const char *f, double x) { char b[32]; std::snprintf(b, sizeof b, f, x); return b; }
std::string hertz(float h) { return h < 1 ? h < .1f ? number("%.0f s", 1 / h) : number("%.2f Hz", h) : h < 10 ? number("%.2f Hz", h) : h < 1000 ? number("%.1f Hz", h) : number("%.2f kHz", h / 1000); }
std::string seconds(float s) { return s < .1f ? number(s < .01f ? "%.1f ms" : "%.0f ms", s * 1000) : number(s < 1 ? "%.2f s" : "%.1f s", s); }
std::string words(const VaultPatch &q, int k) {
  const float *v = q.v.data(), x = v[k];
  switch (k) {
    case EmF1: case EmF2: case EmF3: { const float h = k == EmF3 ? emHz3(x) : emHz(x); if (!S(v, k + 1)) return hertz(h); const float st = 12 * std::log2(h / 261.6256f); return std::fabs(st) < .05f ? "UNISON" : std::fabs(st / 12 - std::round(st / 12)) < .004f ? number("%+.0f OCT", std::round(st / 12)) : number("%+.1f SEMIS", st); }
    case EmCut: return hertz(emCutHz(x)); case EmAttack: return seconds(emAttack(x)); case EmDecay: return seconds(emDecay(x)); case EmOn: return seconds(emOnTime(x)); case EmOff: { const float t = emOffTime(x); return t < 0 ? "KEYS" : seconds(t); }
    case EmIn1: case EmIn2: return S(v, k + 1) == EfKeys ? number("KEYS %.0f%%", 200 * emLog(x)) : ""; case EmPan1: case EmPan2: { const int p = int(std::lround((x - .5f) * 200)); return !p ? "CENTRE" : (p < 0 ? "L " : "R ") + std::to_string(std::abs(p)); }
    case EmColour: return x < .02f ? "DARK" : x > .98f ? "LIGHT" : std::fabs(x - .5f) < .015f ? "WHITE" : ""; case EmLevel1: case EmLevel2: return x < .02f ? "OFF" : number("%+.0f dB", std::min(6.f, 200 * (x - .7f)));
    default: break;
  }
  for (int r = 0; r < EmRows; ++r) if (LevelOf[r] == k && VoltsOf[r] > 0) { const float y = VoltsOf[r] * (r >= ErStickX ? x : emLog(x)); return y < .0995f ? number("%.0f mV", y * 1000) : number("%.2f V", y); } return "";
}
} // namespace
float emOffTime(float x) { const float r = emOhms(x), to = (3 - EmDiode) * 1e6f / (1e6f + r), tau = 2.5e-6f * r * 1e6f / (1e6f + r); return to <= EmTurnUp + .004f ? -1 : tau * std::log((to - EmTurnDown) / (to - EmTurnUp)); }
float emOnTime(float x) { const float r = emOhms(x), to = -(3 - EmDiode) * 1e6f / (1e6f + r), tau = 2.5e-6f * r * 1e6f / (1e6f + r); return tau * std::log((EmTurnUp - to) / (EmTurnDown - to)); }
bool emHeard(const float *v, uint32_t &rows, uint32_t &columns) {
  rows = columns = 0; bool any = false; for (int n = 0; n < 2; ++n) if (S(v, EmMute1 + n) && v[EmLevel1 + n] > .15f) columns |= 1u << (EcOut1 + n) | 1u << (EcLevel1 + n);
  for (bool more = true; more;) { more = false; for (int c = 1; c < EmColumns; ++c) if (columns >> c & 1) for (int r = 0; r < EmRows; ++r) if (!(rows >> r & 1) && emPinAt(v, r, c)) { rows |= 1u << r; any |= c == EcOut1 || c == EcOut2; more = true; inputs(r, columns); const int from = r == ErIn1 ? S(v, EmFrom1) : r == ErIn2 ? S(v, EmFrom2) : 0; if (from == EfOut1) columns |= 1u << EcOut1 | 1u << EcLevel1; if (from == EfOut2) columns |= 1u << EcOut2 | 1u << EcLevel2; } } return any;
}
float emSlides(const float *v, int r, int c) {
  const int pin = emPinAt(v, r, c), o = c - EcF1; if (!pin || o < 0 || o > 2) return 0; const int key[3] = {EmKey1, EmKey2, EmKey3}; const float hz[3] = {emHz(v[EmF1]), emHz(v[EmF2]), emHz3(v[EmF3])}; if (!S(v, key[o]) && hz[o] < 25) return 0; float volts = 0; if ((r == ErTri2 || r == ErTri3) && emPinAt(v, ErTri2, c) && emPinAt(v, ErTri3, c) && std::fabs(v[EmShape2] - v[EmShape3]) > .9f) return 0;   // (two ramps against each other: stairs)
  auto slow = [&](int n) { return !S(v, key[n]) && hz[n] < 20; }; switch (r) { case ErSine: volts = slow(0) ? 1.f : 0; break; case ErRamp: volts = slow(0) ? 2.f : 0; break; case ErTri2: volts = slow(1) ? 1.5f : 0; break; case ErTri3: volts = slow(2) ? 1.5f : 0; break; case ErTrap: volts = emDecay(v[EmDecay]) < .13f && emAttack(v[EmAttack]) < .06f ? 0 : 3.f; break; default: break; }
  return emLog(v[LevelOf[r]]) * volts * (pin == EpGreen ? .15f : 1.f) / (c == EcF3 ? EmOct3 : EmOct1) * 12;
}
bool emGated(const float *v) {
  uint32_t todo = 0, done = 0; for (int n = 0; n < 2; ++n) if (S(v, EmMute1 + n)) todo |= 1u << (EcOut1 + n);
  while (todo) { int c = 0; while (!(todo >> c & 1)) ++c; todo &= ~(1u << c); done |= 1u << c; for (int r = 0; r < EmRows; ++r) if (emPinAt(v, r, c) && v[LevelOf[r]] > .01f) { uint32_t more = 0; switch (r) { case ErSignal: case ErTrap: case ErStickX: case ErStickY: break; case ErRing: more = 1u << EcRingA; { bool a = false; for (int q : {ErSignal, ErTrap}) a |= emPinAt(v, q, EcRingA) || emPinAt(v, q, EcRingB); if (a) more = 0; } break; case ErReverb: more = 1u << EcReverb; break; case ErFilter: if (v[EmResponse] > .52f) return false; more = 1u << EcFilter; break; case ErIn1: case ErIn2: { const int f = S(v, r == ErIn1 ? EmFrom1 : EmFrom2); if (f == EfOut1) more = 1u << EcOut1; if (f == EfOut2) more = 1u << EcOut2; break; } default: return false; } todo |= more & ~done; } } return true;
}
void emPlace(int k, float &x, float &y) {
  if (emIsPin(k)) { x = 152 + 36 * float((k - EmPins) % EmColumns); y = 875 + 36 * float((k - EmPins) / EmColumns); return; }
  static const struct { int k; float x, y; } at[] = {{EmF1, 74, 128}, {EmKey1, 162, 128}, {EmShape1, 244, 128}, {EmSine, 342, 128}, {EmRamp, 440, 128}, {EmF2, 74, 297}, {EmKey2, 162, 297}, {EmShape2, 244, 297}, {EmSquare2, 342, 297}, {EmTri2, 440, 297}, {EmF3, 74, 466}, {EmKey3, 162, 466}, {EmShape3, 244, 466}, {EmSquare3, 342, 466}, {EmTri3, 440, 466},
    {EmColour, 64, 632}, {EmNoise, 160, 632}, {EmIn1, 292, 620}, {EmFrom1, 292, 686}, {EmIn2, 428, 620}, {EmFrom2, 428, 686}, {EmRing, 572, 128}, {EmCut, 698, 128}, {EmKeyCut, 786, 128}, {EmResponse, 866, 128}, {EmFilter, 962, 128}, {EmAttack, 572, 297}, {EmOn, 702, 297}, {EmDecay, 832, 297}, {EmOff, 962, 297}, {EmMix, 572, 466}, {EmReverb, 702, 466}, {EmTrap, 832, 466}, {EmSignal, 962, 466}, {EmTone1, 572, 632}, {EmTone2, 670, 632}, {EmMute1, 752, 632}, {EmMute2, 806, 632},
    {EmRangeX, 770, 852}, {EmRangeY, 770, 956}, {EmStickX, 926, 1010}, {EmStickY, 988, 902}, {EmButton, 848, 1064}, {EmLevel1, 792, 1150}, {EmLevel2, 938, 1150}, {EmPan1, 792, 1262}, {EmPan2, 938, 1262}, {EmVelocity, 772, 1384}, {EmGate, 846, 1384}, {EmPriority, 906, 1384}, {EmVolume, 974, 1384}};
  for (auto &q : at) if (q.k == k) { x = q.x; y = q.y; return; } x = y = 0;
}
int emAcross(int k, int d) {
  if (emIsPin(k)) { const int r = (k - EmPins) / EmColumns, c = (k - EmPins) % EmColumns + d; if (c >= 0 && c < EmColumns) return emPin(r, c); if (c < 0) return k; float x, y; emPlace(k, x, y); int best = EmRangeX; float near = 1e9f; for (int q : {EmRangeX, EmRangeY, EmLevel1, EmPan1, EmVelocity}) { float u, w; emPlace(q, u, w); if (std::fabs(w - y) < near) { near = std::fabs(w - y); best = q; } } return best; }
  if (d < 0) for (int q : {EmRangeX, EmRangeY, EmLevel1, EmPan1, EmVelocity}) if (q == k) { float x, y; emPlace(k, x, y); return emPin(std::clamp(int(std::lround((y - 875) / 36)), 0, EmRows - 1), EmColumns - 1); }
  if (k == EmRangeX && d > 0) return EmStickY; if (k == EmRangeY && d > 0) return EmStickX; if ((k == EmStickX || k == EmStickY) && d < 0) return k == EmStickX ? EmRangeY : EmRangeX; if (k == EmStickX && d > 0) return EmStickY; if (k == EmStickY && d > 0) return EmStickY; if (k == EmButton) return k;
  if (k == EmSignal && d > 0) return EmTone1; if (k == EmReverb && d > 0) return EmTrap; if (k == EmTrap && d < 0) return EmReverb; if (k == EmMix && d < 0) return EmTri3; if (k == EmTri3 && d > 0) return EmMix; if (k == EmOff && d > 0) return EmF3; if (k == EmF3 && d < 0) return EmOff; if (k == EmRamp && d > 0) return EmRing; if (k == EmRing && d < 0) return EmRamp; if (k == EmTri2 && d > 0) return EmAttack; if (k == EmAttack && d < 0) return EmTri2; if (k == EmFilter && d > 0) return EmF2; if (k == EmF2 && d < 0) return EmFilter; if (k == EmColour && d < 0) return EmSignal; if (k == EmFrom2 && d > 0) return EmTone1; if (k == EmTone1 && d < 0) return EmFrom2;   // (a row of the panel after another)
  if (k == EmLevel2 && d > 0) return k; if (k == EmPan1 && d > 0) return EmPan2; if (k == EmPan2 && d > 0) return k; return (k + d + Vcs3Params) % Vcs3Params;
}
int emDown(int k, int d) {
  float x, y; emPlace(k, x, y); if (emIsPin(k)) { const int r = (k - EmPins) / EmColumns + d, c = (k - EmPins) % EmColumns; if (r >= 0 && r < EmRows) return emPin(r, c); if (r >= EmRows) return k; }
  if (d > 0 && !emIsPin(k) && y > 600 && y < 768 && k != EmIn1 && k != EmIn2) return emPin(0, std::clamp(int(std::lround((x - 152) / 36)), 0, EmColumns - 1));
  int best = k; float score = 1e9f; for (int q = 0; q < Vcs3Params; ++q) { if (q == k || emIsPin(q)) continue; float u, w; emPlace(q, u, w); const float off = (w - y) * float(d); if (off < 30) continue; const float s = off + std::fabs(u - x) * .9f; if (s < score) { score = s; best = q; } } return best;
}
void emWrite(const char *text, float *v, std::string *faults) { for (int k = 0; k < Vcs3Params; ++k) v[k] = P(k).def; write(text, v, [&](const std::string &s) { if (faults) *faults += s + "; "; }); }
bool vcs3There() { return true; }
const std::vector<std::string> &vcs3RecipeFaults() { return faults; }
const VaultPhrase &vaultVcs3Phrase(int r) { return PhraseTable[Recipes[std::clamp(r, 0, Count - 1)].phrase]; }
const VaultMachine &vaultVcs3() {
  static const VaultMachine m = [] {
    static std::vector<VaultRecipe> r; for (auto &q : Recipes) r.push_back({q.name, q.family, "", q.phrase}); const auto &t = T();
    VaultMachine k; k.name = "VCS3"; k.maker = "EMS"; k.years = "1969"; k.voices = "1 VOICE"; k.param = t.q.data(); k.params = int(t.q.size()); k.section = t.section.data(); k.sections = int(t.section.size()); k.recipe = r.data(); k.recipes = Count; k.start = EmCut; k.read = read; k.place = emPlace; k.text = words; k.sway = sway; k.idle = idle; k.cross = cross; k.scopes = scopes; k.fixed = fixed; k.row = emDown; k.across = emAcross; k.modulate = modulate; k.fine = fine; k.reach = 8; k.rise = rise; return k; }();
  return m;
}
} // namespace amalthea
