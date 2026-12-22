// SPDX-License-Identifier: GPL-3.0-or-later
// The Biofield's table: its controls as its display counts them, where each is on the instrument, how the draws and the SEQUENCER
// may move them, and its recipes (docs/VAULT.md). Its sound: vault_biofield_dsp.cpp; its panel: vault_biofield_ui.cpp.
#include "vault_biofield.hpp"
#include "vault_dsp.hpp"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <deque>
namespace amalthea {
namespace {
const char *const wOff[] = {"OFF", "ON"}, *const wOctave[] = {"128'", "64'", "32'", "16'", "8'", "4'", "2'", "1'", "1/2'"}, *const wFm[] = {"OFF", "OSC 1", "OSC 2", "OSC 3", "NOISE", "LFO 1", "LFO 2", "LFO 3", "FILTER ENV", "AMP ENV", "ENV 3", "ENV 4"};
const char *const wAllocation[] = {"POLY", "MONO"}, *const wUnison[] = {"OFF", "DUAL", "3", "4", "5", "6"}, *const wGlide[] = {"PORTAMENTO", "FINGERED P", "GLISSANDO", "FINGERED G"}, *const wRouting[] = {"PARALLEL", "SERIAL"};
const char *const wType[] = {"BYPASS", "LP 24 dB", "LP 12 dB", "BP 24 dB", "BP 12 dB", "HP 24 dB", "HP 12 dB", "NOTCH 24", "NOTCH 12", "COMB +", "COMB -", "PPG LP"}, *const wCurve[] = {"CLIPPING", "TUBE", "HARD", "MEDIUM", "SOFT", "PICKUP 1", "PICKUP 2", "RECTIFIER", "SQUARE", "BINARY", "OVERFLOW", "SINE SHAPER", "OSC 1 MOD"};
const char *const wMode[] = {"ADSR", "ADS1DS2R", "ONE SHOT", "LOOP S1S2", "LOOP ALL"}, *const wLfo[] = {"SINE", "TRIANGLE", "SQUARE", "SAW", "RANDOM", "S&H"}, *const wOp[] = {"+", "-", "*", "AND", "OR", "XOR", "MAX", "MIN"};
const char *const wSource[] = {"OFF", "LFO 1", "LFO 1 * MW", "LFO 2", "LFO 2 * PRS", "LFO 3", "FILTER ENV", "AMP ENV", "ENV 3", "ENV 4", "KEYTRACK", "VELOCITY", "REL. VELO", "PRESSURE", "POLY PRS", "PITCHBEND", "MODWHEEL", "SUSTAIN", "FOOT CTRL", "BREATH", "CONTROL W", "CONTROL X", "CONTROL Y", "CONTROL Z", "UNISONO V", "MODIFIER 1", "MODIFIER 2", "MODIFIER 3", "MODIFIER 4", "MINIMUM", "MAXIMUM"};
const char *const wSourceB[] = {"CONSTANT", "LFO 1", "LFO 1 * MW", "LFO 2", "LFO 2 * PRS", "LFO 3", "FILTER ENV", "AMP ENV", "ENV 3", "ENV 4", "KEYTRACK", "VELOCITY", "REL. VELO", "PRESSURE", "POLY PRS", "PITCHBEND", "MODWHEEL", "SUSTAIN", "FOOT CTRL", "BREATH", "CONTROL W", "CONTROL X", "CONTROL Y", "CONTROL Z", "UNISONO V", "MODIFIER 1", "MODIFIER 2", "MODIFIER 3", "MODIFIER 4", "MINIMUM", "MAXIMUM"};
const char *const wDestination[] = {"PITCH", "O1 PITCH", "O1 FM", "O1 PW/WAVE", "O2 PITCH", "O2 FM", "O2 PW/WAVE", "O3 PITCH", "O3 FM", "O3 PW", "O1 LEVEL", "O1 BALANCE", "O2 LEVEL", "O2 BALANCE", "O3 LEVEL", "O3 BALANCE", "RING LEVEL", "RING BAL.", "NOISE LEVEL", "NOISE BAL.", "F1 CUTOFF", "F1 RESON.", "F1 FM", "F1 DRIVE", "F1 PAN", "F2 CUTOFF", "F2 RESON.", "F2 FM", "F2 DRIVE", "F2 PAN", "VOLUME", "LFO 1 SPEED", "LFO 2 SPEED", "LFO 3 SPEED", "FE ATTACK", "FE DECAY", "FE SUSTAIN", "FE RELEASE", "AE ATTACK", "AE DECAY", "AE SUSTAIN", "AE RELEASE", "E3 ATTACK", "E3 DECAY", "E3 SUSTAIN", "E3 RELEASE", "E4 ATTACK", "E4 DECAY", "E4 SUSTAIN", "E4 RELEASE", "M1 AMOUNT", "M2 AMOUNT", "M3 AMOUNT", "M4 AMOUNT"};
const char *const wFx1[] = {"BYPASS", "CHORUS", "FLANGER", "PHASER", "OVERDRIVE", "TRIPLE FX"}, *const wFx2[] = {"BYPASS", "CHORUS", "FLANGER", "PHASER", "OVERDRIVE", "TRIPLE FX", "DELAY", "REVERB"};
// as the recipes call them
const char *const cSource[] = {"off", "lfo1", "lfo1*mw", "lfo2", "lfo2*prs", "lfo3", "fenv", "aenv", "env3", "env4", "key", "vel", "rvel", "press", "poly", "bend", "wheel", "sus", "foot", "breath", "w", "x", "y", "z", "uni", "mod1", "mod2", "mod3", "mod4", "min", "max"};
const char *const cDestination[] = {"pitch", "o1.pitch", "o1.fm", "o1.pw", "o2.pitch", "o2.fm", "o2.pw", "o3.pitch", "o3.fm", "o3.pw", "o1.lvl", "o1.bal", "o2.lvl", "o2.bal", "o3.lvl", "o3.bal", "ring", "ring.bal", "noise", "noise.bal", "f1.cut", "f1.res", "f1.fm", "f1.drv", "f1.pan", "f2.cut", "f2.res", "f2.fm", "f2.drv", "f2.pan", "vol", "l1.spd", "l2.spd", "l3.spd", "fe.a", "fe.d", "fe.s", "fe.r", "ae.a", "ae.d", "ae.s", "ae.r", "e3.a", "e3.d", "e3.s", "e3.r", "e4.a", "e4.d", "e4.s", "e4.r", "x1.k", "x2.k", "x3.k", "x4.k"};
static_assert(std::size(wSource) == BloSources && std::size(cSource) == BloSources && std::size(wDestination) == BloDestinations && std::size(cDestination) == BloDestinations && std::size(wCurve) == BloCurves && std::size(wType) == BftTypes && std::size(wFx2) == BxTypes);
constexpr uint32_t Silver = 0xc8ccd0;

struct Table {
  std::deque<std::string> text; std::vector<VaultParam> q; std::vector<int> number; std::vector<VaultSection> section; std::vector<const char *> shape;
  const char *keep(const std::string &s) { text.push_back(s); return text.back().c_str(); }
  void open(const char *name) { section.push_back({name, int(q.size()), 0}); }
  VaultParam &add(const std::string &id, const std::string &name, const char *label, int native, int cc, float roam) {
    VaultParam p; p.id = keep(id); p.name = keep(name); p.label = label; p.section = uint8_t(section.size() - 1); p.control = VcKnob; p.colour = Silver; p.cc = int16_t(cc); p.roam = roam; q.push_back(p); number.push_back(native); ++section.back().count; return q.back();
  }
  void dial(const std::string &id, const std::string &name, const char *label, int native, int def, int cc = -1, float roam = 1) { auto &p = add(id, name, label, native, cc, roam); p.notches = 127; p.def = float(def) / 127; }
  void both(const std::string &id, const std::string &name, const char *label, int native, int def, int cc = -1, float roam = 1) { dial(id, name, label, native, def + 64, cc, roam); q.back().unit = VuBipolar; if (!def) q.back().def = .5f; }
  void choice(const std::string &id, const std::string &name, const char *label, int native, const char *const *words, int n, int def, int cc = -1, float roam = .5f) { auto &p = add(id, name, label, native, cc, roam); p.unit = VuWords; p.steps = uint8_t(n); p.words = words; p.def = (float(def) + .5f) / float(n); }
  Table() {
    for (const char *s : {"OFF", "PULSE", "SAW", "TRIANGLE", "SINE"}) shape.push_back(s); for (int t = 0; t < BloTables; ++t) shape.push_back(biofieldTableName(t));
    static const int octaveCc[] = {27, 35, 42};
    for (int o = 0; o < 3; ++o) {
      const std::string i = "o" + std::to_string(o + 1) + ".", n = "OSC " + std::to_string(o + 1) + " "; const int at = 1 + 16 * o, c = octaveCc[o]; static const char *const names[] = {"OSCILLATOR 1", "OSCILLATOR 2", "OSCILLATOR 3"}; open(names[o]); const int skip = o ? 0 : 1;   // (CC 32 is the bank's)
      choice(i + "shape", n + "SHAPE", "Shape", at + 7, shape.data(), o == 2 ? 5 : int(BsShapes), o ? 0 : 2, c + 4, .5f);
      auto &s = add(i + "semi", n + "SEMITONE", "Semitone", at + 1, c + 1, .1f); s.unit = VuSemis; s.notches = 24; s.def = .5f; both(i + "det", n + "DETUNE", "Detune", at + 2, 0, c + 2, .04f); dial(i + "lvl", n + "LEVEL", "Level", o == 0 ? 61 : o == 1 ? 63 : 65, 100, o == 0 ? 52 : o == 1 ? 56 : 58, .5f);
      choice(i + "oct", n + "OCTAVE", "Octave", at, wOctave, 9, 4, c, .1f); both(i + "bal", n + "BALANCE", "Balance", o == 0 ? 62 : o == 1 ? 64 : 66, -64, o == 0 ? 53 : o == 1 ? 57 : 59, .4f);
      dial(i + "pw", n + "PULSEWIDTH", "Pulsewidth", at + 8, 64, c + 5 + skip); both(i + "pwm", n + "PWM AMOUNT", "PWM Amount", at + 10, 0, c + 6 + skip, .7f); choice(i + "pwms", n + "PWM SOURCE", "PWM Source", at + 9, wSource, BloSources, 1); dial(i + "bri", n + "BRILLIANCE", "Brilliance", at + 15, 64);
      choice(i + "fms", n + "FM SOURCE", "FM Source", at + 5, wFm, 12, 0); dial(i + "fm", n + "FM AMOUNT", "FM Amount", at + 6, 0, o == 1 ? -1 : c + 3, .4f); both(i + "key", n + "KEYTRACK", "Keytrack", at + 4, 32, -1, .05f);
    }
    open("OSC COMMON"); choice("sync", "OSC 2 SYNC TO OSC 3", "Sync to O3", 49, wOff, 2, 0, 49, .3f); choice("pmod.s", "PITCH SOURCE", "Pitch Source", 50, wSource, BloSources, 1, -1, .2f); both("pmod", "PITCH AMOUNT", "Pitch Amount", 51, 0, 50, .05f); choice("mono", "ALLOCATION", "Allocation", -1, wAllocation, 2, 0, -1, .2f); choice("uni", "UNISONO", "Unisono", -1, wUnison, 6, 0, -1, .2f); dial("uni.det", "UNISONO DETUNE", "Uni Detune", 59, 20, -1, .4f);
    choice("glide", "GLIDE", "Glide", 53, wOff, 2, 0, -1, .2f); dial("glide.rate", "GLIDE RATE", "Rate", 57, 30, 5, .5f); choice("glide.mode", "GLIDE MODE", "Mode", 56, wGlide, 4, 0, 51, .2f);
    open("RING MOD, NOISE"); dial("ring", "RING MOD LEVEL", "Level", 71, 0, 54, .5f); both("ring.bal", "RING MOD BALANCE", "Balance", 72, -64, 55, .4f); dial("noise", "NOISE LEVEL", "Level", 67, 0, 60, .4f); both("noise.bal", "NOISE BALANCE", "Balance", 68, -64, 61, .4f); both("noise.col", "NOISE COLOUR", "Colour", 69, 0, 62);
    for (int f = 0; f < 2; ++f) {
      const std::string i = f ? "f2." : "f1.", n = f ? "FILTER 2 " : "FILTER 1 "; const int at = f ? 97 : 77, c = f ? 79 : 68; open(f ? "FILTER 2" : "FILTER 1");
      dial(i + "cut", n + "CUTOFF", "Cutoff", at + 1, f ? 127 : 90, c + 1, .5f); dial(i + "res", n + "RESONANCE", "Resonance", at + 3, 0, c + 2, .6f); choice(i + "type", n + "TYPE", "Type", at, wType, BftTypes, f ? 0 : 1, c, .4f); both(i + "env", n + "ENV AMOUNT", "Env Amount", at + 10, 0, c + 5, .5f); both(i + "key", n + "KEYTRACK", "Keytrack", at + 9, 16, c + 4, .3f); both(i + "vel", n + "ENV VELOCITY", "Env Velocity", at + 11, 0, c + 6, .6f);
      choice(i + "ms", n + "MOD SOURCE", "Mod Source", at + 12, wSource, BloSources, 0); both(i + "mod", n + "MOD AMOUNT", "Mod Amount", at + 13, 0, c + 7, .6f); choice(i + "fms", n + "FM SOURCE", "FM Source", at + 14, wFm, 12, 0); dial(i + "fm", n + "FM AMOUNT", "FM Amount", at + 15, 0, c + 8, .4f); dial(i + "drv", n + "DRIVE", "Drive", at + 4, 0, c + 3, .7f); choice(i + "crv", n + "DRIVE CURVE", "Drive Curve", at + 5, wCurve, BloCurves, 0);
      both(i + "pan", n + "PAN", "Pan", at + 16, 0, c + 9, .4f); choice(i + "ps", n + "PAN SOURCE", "Pan Source", at + 17, wSource, BloSources, 0); both(i + "pm", n + "PAN AMOUNT", "Pan Amount", at + 18, 0, c + 10, .5f);
    }
    choice("route", "FILTER ROUTING", "Routing", 117, wRouting, 2, 0, 67, .3f);
    static const char *const envName[] = {"FILTER ENV", "AMP ENV", "ENV 3", "ENV 4"}, *const envId[] = {"fe.", "ae.", "e3.", "e4."}; static const int envCc[4][7] = {{95, 12, 9, 8, -1, -1, -1}, {13, 102, 103, 14, -1, 104, -1}, {-1, 108, 109, 112, -1, 110, 111}, {113, 114, 115, 118, -1, 116, 117}};
    static const int envDef[4][4] = {{0, 50, 0, 20}, {0, 60, 127, 12}, {0, 60, 0, 30}, {0, 60, 0, 30}};
    for (int e = 0; e < 4; ++e) {
      const std::string i = envId[e], n = std::string(envName[e]) + " "; const int at = 196 + 12 * e; const int *c = envCc[e], *d = envDef[e]; open(envName[e]);
      dial(i + "a", n + "ATTACK", "Attack", at + 3, d[0], c[0], .5f); dial(i + "d", n + "DECAY", "Decay", at + 5, d[1], c[1], .6f); dial(i + "s", n + "SUSTAIN", "Sustain", at + 6, d[2], c[2], .5f); dial(i + "r", n + "RELEASE", "Release", at + 9, d[3], c[3], .5f); choice(i + "mode", n + "MODE", "Mode", at, wMode, 5, 0, -1, .3f); dial(i + "al", n + "ATTACK LEVEL", "Attack Level", at + 4, 127, -1, .2f); dial(i + "d2", n + "DECAY 2", "Decay 2", at + 7, 60, c[5], .5f); dial(i + "s2", n + "SUSTAIN 2", "Sustain 2", at + 8, 64, c[6], .5f);
    }
    for (int l = 0; l < 3; ++l) {
      static const char *const name[] = {"LFO 1", "LFO 2", "LFO 3"}; const std::string i = "l" + std::to_string(l + 1) + ".", n = std::string(name[l]) + " "; const int at = 160 + 12 * l, c = 15 + 4 * l; static const int speed[] = {52, 30, 22}; open(name[l]);
      choice(i + "shape", n + "SHAPE", "Shape", at, wLfo, 6, 0, c); dial(i + "spd", n + "SPEED", "Speed", at + 1, speed[l], c + 1, .5f); choice(i + "sync", n + "SYNC", "Sync", at + 3, wOff, 2, 0, c + 2, .3f); dial(i + "phase", n + "START PHASE", "Start Phase", at + 5, 0, -1, .4f); both(i + "key", n + "KEYTRACK", "Keytrack", at + 10, 0, -1, .4f); dial(i + "dly", n + "DELAY", "Delay", at + 6, 0, c + 3, .5f); both(i + "fade", n + "FADE", "Fade", at + 7, 0, -1, .5f);
    }
    open("MATRIX");
    for (int m = 0; m < BloSlots; ++m) { const std::string i = "m" + std::to_string(m + 1) + ".", n = "MATRIX " + std::to_string(m + 1) + " "; const int at = 261 + 3 * m; choice(i + "s", n + "SOURCE", "Source", at, wSource, BloSources, m == 14 ? 13 : m == 15 ? 2 : 0); both(i + "a", n + "AMOUNT", "Amount", at + 2, m == 14 ? 12 : m == 15 ? 20 : 0, -1, .4f); choice(i + "d", n + "DESTINATION", "Destination", at + 1, wDestination, BloDestinations, m == 14 ? 20 : 0); }
    open("MODIFIERS");
    for (int m = 0; m < BloModifiers; ++m) { const std::string i = "x" + std::to_string(m + 1) + ".", n = "MODIFIER " + std::to_string(m + 1) + " "; const int at = 245 + 4 * m; choice(i + "a", n + "SOURCE A", "Source A", at, wSource, BloSources, 0); choice(i + "b", n + "SOURCE B", "Source B", at + 1, wSourceB, BloSources, 0); choice(i + "op", n + "OPERATION", "Operation", at + 2, wOp, 8, 0); both(i + "k", n + "CONSTANT", "Constant", at + 3, 0, -1, .6f); }
    open("AMPLIFIER"); dial("amp", "AMP VOLUME", "Volume", 121, 110, 90, .15f); both("amp.vel", "AMP VELOCITY", "Velocity", 122, 30, 91, .4f); choice("amp.s", "AMP MOD SOURCE", "Mod Source", 123, wSource, BloSources, 0); both("amp.mod", "AMP MOD AMOUNT", "Mod Amount", 124, 0, 92, .4f);
    static const char *const part[] = {"Parameter 1", "Parameter 2", "Parameter 3", "Parameter 4", "Parameter 5", "Parameter 6", "Parameter 7"};
    for (int u = 0; u < 2; ++u) { const std::string i = u ? "fx2" : "fx1", n = u ? "EFFECT 2 " : "EFFECT 1 "; open(u ? "EFFECT 2" : "EFFECT 1"); choice(i, n + "TYPE", "Type", -1, u ? wFx2 : wFx1, u ? int(BxTypes) : 6, 0); dial(i + ".mix", n + "MIX", "Mix", -1, 0, u ? 94 : 93, .4f); for (int k = 0; k < (u ? BloFx2 : BloFx1); ++k) dial(i + "." + std::to_string(k + 1), n + "PARAMETER " + std::to_string(k + 1), part[k], -1, 50, -1, .5f); }
    open("SYSTEM VOLUME"); auto &p = add("volume", "SYSTEM VOLUME", "System Volume", -1, 10, 0); p.def = .5f;
  }
};
const Table &T() { static const Table t; return t; }
const VaultParam &P(int k) { return T().q[size_t(k)]; }
float at(int k, int place) { return vaultAt(P(k), place); }

const BloFxPart Fx[BxTypes][BloFx2] = {{}, {{"Speed", 2, 0}, {"Depth", 3, 0}}, {{"Speed", 2, 0}, {"Depth", 3, 0}, {"Feedback", 6, 0}, {"Polarity", 10, 2}}, {{"Speed", 2, 0}, {"Depth", 3, 0}, {"Center", 7, 0}, {"Spacing", 8, 0}, {"Feedback", 6, 0}, {"Polarity", 10, 2}}, {{"Drive", 3, 0}, {"Post Gain", 4, 0}, {"Cutoff", 7, 0}, {"Drive Curve", 11, 1}},
  {{"S & H", 6, 0}, {"Overdrive", 7, 0}, {"Chorus Mix", 5, 0}, {"Speed", 2, 0}, {"Depth", 3, 0}}, {{"Length", 5, 0}, {"Feedback", 6, 0}, {"Cutoff", 7, 0}, {"Polarity", 10, 2}, {"Spread", 11, 0}}, {{"Size", 2, 0}, {"Shape", 3, 0}, {"Decay", 4, 0}, {"Lowpass", 7, 0}, {"Highpass", 8, 0}, {"Diffusion", 9, 0}, {"Damping", 10, 0}}};
bool fxOf(int k, int &unit, int &slot) { if (k < BbFx1 || k >= BbVolume) return false; unit = k >= BbFx2; slot = k - (unit ? BbFx2 : BbFx1) - 2; return slot >= 0; }

// ---- what is heard of all this
int place(const float *v, int k) { return vaultPlace(P(k), v[k]); }
bool drives(const float *v, int source) {   // somebody listens to that modulation source
  auto is = [&](int k) { return place(v, k) == source; }; auto more = [&](int k) { return std::fabs(v[k] - .5f) > .004f; };
  for (int o = 0; o < 3; ++o) if (is(bloOsc(o, BoPwmSource)) && more(bloOsc(o, BoPwm))) return true; for (int f = 0; f < 2; ++f) if ((is(bloFilter(f, BfModSource)) && more(bloFilter(f, BfMod))) || (is(bloFilter(f, BfPanSource)) && more(bloFilter(f, BfPanMod)))) return true;
  if ((is(BbPitchSource) && more(BbPitchMod)) || (is(BbAmpSource) && more(BbAmpMod))) return true; for (int m = 0; m < BloSlots; ++m) if (is(bloMatrix(m, BmSource)) && more(bloMatrix(m, BmAmount))) return true; for (int m = 0; m < BloModifiers; ++m) if (is(bloModifier(m, BdA)) || is(bloModifier(m, BdB))) return source < 25 ? drives(v, 25 + m) : false; return false;
}
bool shakes(const float *v, int source) { for (int o = 0; o < 3; ++o) if (place(v, bloOsc(o, BoFmSource)) == source && v[bloOsc(o, BoFm)] > .004f) return true; for (int f = 0; f < 2; ++f) if (place(v, bloFilter(f, BfFmSource)) == source && v[bloFilter(f, BfFm)] > .004f) return true; return false; }
bool lfoUsed(const float *v, int l) { return drives(v, l == 0 ? 1 : l == 1 ? 3 : 5) || (l == 0 && drives(v, 2)) || (l == 1 && drives(v, 4)) || shakes(v, 5 + l); }
bool envUsed(const float *v, int e) { if (e == 1) return true; if (e == 0) for (int f = 0; f < 2; ++f) if (std::fabs(v[bloFilter(f, BfEnv)] - .5f) > .004f || std::fabs(v[bloFilter(f, BfVelocity)] - .5f) > .004f) return true; return drives(v, 6 + e) || shakes(v, 8 + e); }
bool oscUsed(const float *v, int o) { if (!place(v, bloOsc(o, BoShape))) return false; return v[bloOsc(o, BoLevel)] > .004f || shakes(v, 1 + o) || (o < 2 && v[BbRing] > .004f) || (o == 2 && place(v, BbSync)); }
bool secondUsed(const float *v) { if (place(v, BbRouting)) return true; for (int o = 0; o < 3; ++o) if (v[bloOsc(o, BoLevel)] > .004f && place(v, bloOsc(o, BoShape)) && v[bloOsc(o, BoBalance)] > .02f) return true; return (v[BbRing] > .004f && v[BbRingBalance] > .02f) || (v[BbNoise] > .004f && v[BbNoiseBalance] > .02f); }
bool idle(const float *v, int k) {
  if (k < BbSync) {
    const int o = k / BoCount, p = k % BoCount, s = place(v, bloOsc(o, BoShape)); if (p == BoShape) return false; if (!oscUsed(v, o)) return true;
    switch (p) { case BoWidth: return s != BsPulse && s < BsTable; case BoPwm: return (s != BsPulse && s < BsTable) || !place(v, bloOsc(o, BoPwmSource)); case BoPwmSource: return (s != BsPulse && s < BsTable) || std::fabs(v[bloOsc(o, BoPwm)] - .5f) < .004f; case BoBright: return s < BsTable; case BoFm: return !place(v, bloOsc(o, BoFmSource)); case BoFmSource: return v[bloOsc(o, BoFm)] < .004f; default: return false; }
  }
  switch (k) { case BbPitchMod: return !place(v, BbPitchSource); case BbPitchSource: return std::fabs(v[BbPitchMod] - .5f) < .004f; case BbUniDetune: return !place(v, BbUnison); case BbGlideRate: case BbGlideMode: return !place(v, BbGlide); case BbRingBalance: return v[BbRing] < .004f; case BbNoiseBalance: case BbColour: return v[BbNoise] < .004f; default: break; }
  if (k >= BloFilterBase && k < BbRouting) {
    const int f = k >= BloFilter2Base, p = k - bloFilter(f, 0); if (f && !secondUsed(v)) return true; const int s = place(v, bloFilter(f, BfType));
    switch (p) { case BfPan: case BfPanSource: case BfPanMod: return p == BfPanMod && !place(v, bloFilter(f, BfPanSource)); case BfType: return false; case BfDrive: return false; case BfCurve: return v[bloFilter(f, BfDrive)] < .004f; case BfMod: return !s || !place(v, bloFilter(f, BfModSource)); case BfFm: return !s || !place(v, bloFilter(f, BfFmSource)); default: return !s; }
  }
  if (k >= BloEnvBase && k < BloLfoBase) { const int e = (k - BloEnvBase) / BeCount, p = (k - BloEnvBase) % BeCount, m = place(v, bloEnv(e, BeMode)); return !envUsed(v, e) || ((p == BeAttackLevel || p == BeDecay2 || p == BeSustain2) && m != 1 && m != 3 && m != 4); }
  if (k >= BloLfoBase && k < BloMatrixBase) return !lfoUsed(v, (k - BloLfoBase) / BlCount);
  if (k >= BloMatrixBase && k < BloModifierBase) { const int m = (k - BloMatrixBase) / BmCount, p = (k - BloMatrixBase) % BmCount; return p != BmSource && !place(v, bloMatrix(m, BmSource)); }
  if (k >= BloModifierBase && k < BbAmp) return !drives(v, 25 + (k - BloModifierBase) / BdCount);
  if (k == BbAmpMod) return !place(v, BbAmpSource); if (k >= BbFx1 && k < BbVolume) { const int first = k >= BbFx2 ? BbFx2 : BbFx1, type = place(v, first); if (k == first) return false; if (!type) return true; return k > first + 1 && (v[first + 1] < .004f || !biofieldFxPart(type, k - first - 2)); }
  return false;
}
bool pitched(const float *v, int m) { const int d = place(v, bloMatrix(m, BmDestination)); return d == 0 || d == 1 || d == 4 || d == 7; }
bool fixed(const float *v, int k) {   // the tuning, and what bends it
  if (k < BbSync) { const int p = k % BoCount; return p == BoSemitone || p == BoKey || p == BoDetune || p == BoOctave; } if (k == BbPitchMod) return true;
  if (k >= BloMatrixBase && k < BloModifierBase && (k - BloMatrixBase) % BmCount == BmAmount) return pitched(v, (k - BloMatrixBase) / BmCount); return false;
}
VaultSway sway(int k) {   // what the SEQUENCER may move; pitches, choices and what opens the sound stay out
  if (P(k).steps) return {};
  if (k < BbSync) switch (k % BoCount) { case BoWidth: return {2.4f, .3f}; case BoPwm: return {1, .2f}; case BoFm: return {1.1f, .12f}; case BoLevel: return {.6f, .25f}; case BoBalance: return {.6f, .35f}; case BoBright: return {.5f, .3f}; case BoDetune: return {.1f, .02f}; default: return {}; }
  switch (k) { case BbUniDetune: return {.4f, .15f}; case BbGlideRate: return {.3f, .15f}; case BbRing: return {.7f, .25f}; case BbNoise: return {.4f, .15f}; case BbRingBalance: case BbNoiseBalance: case BbColour: return {.5f, .35f}; case BbPitchMod: case BbVolume: case BbAmp: case BbAmpVelocity: return {}; case BbAmpMod: return {.2f, .1f}; default: break; }
  if (k >= BloFilterBase && k < BbRouting) switch ((k - BloFilterBase) % BfCount) { case BfCut: return {3, .15f}; case BfRes: return {1.6f, .22f}; case BfEnv: return {1.3f, .16f}; case BfKey: return {.1f, .1f}; case BfVelocity: return {.2f, .15f}; case BfMod: return {.8f, .15f}; case BfFm: return {.9f, .15f}; case BfDrive: return {1.1f, .25f}; case BfPan: return {.7f, .3f}; default: return {.5f, .25f}; }
  if (k >= BloEnvBase && k < BloLfoBase) { const int e = (k - BloEnvBase) / BeCount; switch ((k - BloEnvBase) % BeCount) { case BeAttack: return {.4f, .14f}; case BeDecay: return {1, .16f}; case BeSustain: return {e == 1 ? .3f : .8f, .2f}; case BeRelease: return {.8f, .16f}; default: return {.4f, .15f}; } }
  if (k >= BloLfoBase && k < BloMatrixBase) switch ((k - BloLfoBase) % BlCount) { case BlSpeed: return {1, .15f}; default: return {}; }
  if (k >= BloMatrixBase && k < BloModifierBase) return {.35f, .12f}; if (k >= BloModifierBase && k < BbAmp) return {.3f, .15f};
  int u, s; if (fxOf(k, u, s)) return {.4f, .2f}; return {.6f, .2f};   // (an effect's MIX)
}
// The SEQUENCER's MODULATION: a short list, of what gives a patch its movement and leaves it what it is. Never what the patch leaves
// at rest or does not hear, never a pitch, a level, an attack, noise, or an amount of the matrix; a cutoff in proportion to where it stands.
VaultSway modulate(const float *v, int k) {
  if (k == VaultSeqTouch) return {drives(v, 13) || drives(v, 14) || drives(v, 4) ? 1.2f : 0.f, .5f};   // (somebody listens to pressure)
  if (P(k).steps || idle(v, k)) return {}; const float x = v[k]; const bool up = x > .02f, off = std::fabs(x - .5f) > .03f;   // (turned up; a bipolar one off its middle)
  if (k < BbSync) switch (k % BoCount) { case BoWidth: return v[k - BoWidth + BoLevel] > .05f ? VaultSway{2.4f, .13f} : VaultSway{}; case BoPwm: return off ? VaultSway{.8f, .08f} : VaultSway{}; case BoFm: return up ? VaultSway{.7f, .3f * std::min(x, .2f)} : VaultSway{}; default: return {}; }
  if (k == BbUniDetune) return up ? VaultSway{.5f, .06f} : VaultSway{};
  if (k >= BloFilterBase && k < BbRouting) { const float first = k < BloFilter2Base ? 1.f : .5f; switch ((k - BloFilterBase) % BfCount) { case BfCut: return {4 * first, std::min(.12f, .28f * x)}; case BfRes: return up ? VaultSway{1.4f * first, std::min(.1f, .5f * x)} : VaultSway{}; case BfEnv: return off ? VaultSway{1.4f * first, .5f * std::min(.16f, std::fabs(x - .5f))} : VaultSway{}; case BfMod: return off ? VaultSway{.8f * first, .5f * std::min(.16f, std::fabs(x - .5f))} : VaultSway{}; case BfDrive: return up ? VaultSway{.7f * first, std::min(.1f, .4f * x)} : VaultSway{}; default: return {}; } }
  if (k == bloEnv(0, BeDecay)) return up ? VaultSway{1.2f, std::min(.09f, .3f * x)} : VaultSway{}; if (k == bloEnv(1, BeDecay)) return up && v[bloEnv(1, BeSustain)] < .8f ? VaultSway{.7f, std::min(.07f, .2f * x)} : VaultSway{};
  if (k == bloLfo(0, BlSpeed) || k == bloLfo(1, BlSpeed)) return up ? VaultSway{.6f, .07f} : VaultSway{};
  if (k == BbFx1Mix || k == BbFx2Mix) return up ? VaultSway{.5f, std::min(.12f, .4f * x)} : VaultSway{}; return {};
}

// A new tone out of several: a whole oscillator, a whole filter, an envelope; the modulations with everything that makes them, for
// they name what they move.
void cross(float *v, const VaultParents &p) {
  auto part = [&](int first, int last, const float *from) { std::copy(from + first, from + last, v + first); };
  static const struct { int first, last; float often, near; } parts[] = {{bloOsc(0, 0), bloOsc(1, 0), .35f, 1}, {bloOsc(1, 0), bloOsc(2, 0), .35f, 1}, {bloOsc(2, 0), BbSync, .3f, 1}, {BbUnison, BbUniDetune + 1, .2f, .8f}, {BbGlide, BbGlideMode + 1, .15f, .9f}, {BbRing, BloFilterBase, .3f, .7f}, {BloFilterBase, BloFilter2Base, .4f, .75f}, {BloFilter2Base, BbRouting + 1, .4f, .7f},
    {bloEnv(0, 0), bloEnv(1, 0), .4f, .8f}, {bloEnv(1, 0), bloEnv(2, 0), .35f, .95f}, {bloEnv(2, 0), BbAmp, .4f, .7f}, {BbFx1, BbFx2, .4f, .6f}, {BbFx2, BbVolume, .4f, .6f}};
  for (auto &q : parts) if (p.chance() < q.often) part(q.first, q.last, p.other(p.chance() < q.near));
}
std::string text(const VaultPatch &p, int k) {
  const float x = p.v[size_t(k)]; const int n = biofieldValue(k, x); char b[24]; int u, s;
  if (k == BbVolume) return ""; if (fxOf(k, u, s)) { const auto *q = biofieldFxPart(place(p.v.data(), u ? BbFx2 : BbFx1), s); if (!q) return "-"; return q->kind == 1 ? wCurve[std::min(11, int(x * 12))] : q->kind == 2 ? (x < .5f ? "POSITIVE" : "NEGATIVE") : std::to_string(n); }
  if (k < BbSync) { const int q = k % BoCount; if (q == BoSemitone) { std::snprintf(b, sizeof b, "%+d", n - 12); return n == 12 ? "0" : b; } if (q == BoWidth) { if (place(p.v.data(), k - BoWidth + BoShape) >= BsTable) { return "WAVE " + std::to_string(std::min(n * BloFrames / 128, BloFrames - 1)); } return std::to_string(n); } }
  if (P(k).unit != VuBipolar) return std::to_string(n); const int c = n - 64;
  const bool balance = k == BbRingBalance || k == BbNoiseBalance || (k < BbSync && k % BoCount == BoBalance), pan = k >= BloFilterBase && k < BbRouting && (k - BloFilterBase) % BfCount == BfPan, key = (k < BbSync && k % BoCount == BoKey) || (k >= BloFilterBase && k < BbRouting && (k - BloFilterBase) % BfCount == BfKey) || (k >= BloLfoBase && k < BloMatrixBase && (k - BloLfoBase) % BlCount == BlKey);
  if (balance) return !c ? "MID" : (c < 0 ? "F1 " : "F2 ") + std::to_string(std::abs(c)); if (pan) return !c ? "CENTER" : (c < 0 ? "L" : "R") + std::to_string(std::abs(c)); if (key) { std::snprintf(b, sizeof b, "%+d%%", int(std::lround(c * 3.125))); return b; } std::snprintf(b, sizeof b, "%+d", c); return c ? b : "0";
}

// ---- the recipes. "id value": a number as the display shows it (from -64 where it has a middle), a choice by its name with no
// spaces or its place; an octave by its feet; "o1 saw" an oscillator's shape; "source>destination amount" the next free place of the matrix.
enum : uint8_t { PhBass, PhLead, PhSeq, PhHit, PhDrone, PhArp, PhPad, PhStab, PhSlow, PhHold, PhFunk, PhMelody, Phrases };
struct BloRecipe { const char *name, *family, *text; uint8_t phrase; };
#ifdef AMALTHEA_MORE_RECIPES
#include "vault_biofield_recipes_more.inc"
#else
#include "vault_biofield_recipes.inc"
#endif
constexpr int Count = int(sizeof Recipes / sizeof *Recipes);
#ifdef AMALTHEA_MORE_RECIPES
#include "vault_biofield_loudness_more.inc"
#else
#include "vault_biofield_loudness.inc"
#endif
std::vector<std::string> faults;
std::string plain(const std::string &s) { std::string o; for (char c : s) if (c != ' ' && c != '\'') o += char(std::tolower(static_cast<unsigned char>(c))); return o; }
void read(int r, float *v) {
  const auto &q = Recipes[r]; v[BbVolume] = r < int(sizeof BiofieldLoudness) ? float(BiofieldLoudness[r]) * .01f : .5f; const char *c = q.text; int slot = 0; auto fault = [&](const std::string &s) { faults.push_back(std::string(q.name) + ": " + s); };
  while (*c) {
    while (*c == ' ' || *c == ',') ++c; const char *b = c; while (*c && *c != ',') ++c; std::string t(b, c); while (!t.empty() && t.back() == ' ') t.pop_back(); if (t.empty()) continue;
    const size_t gap = t.find(' '); if (gap == std::string::npos) { fault("what is " + t); continue; } std::string id = t.substr(0, gap); const std::string w = plain(t.substr(gap + 1)); char *e = nullptr; const float x = std::strtof(w.c_str(), &e); const bool number = e != w.c_str() && !*e;
    if (const size_t to = id.find('>'); to != std::string::npos) {
      const std::string a = id.substr(0, to), d = id.substr(to + 1); int s = -1, g = -1; for (int k = 0; k < BloSources; ++k) if (a == cSource[k]) s = k; for (int k = 0; k < BloDestinations; ++k) if (d == cDestination[k]) g = k; if (s < 0 || g < 0 || !number || std::fabs(x) > 64 || slot >= 14) { fault("no way " + t); continue; }
      v[bloMatrix(slot, BmSource)] = at(bloMatrix(slot, BmSource), s); v[bloMatrix(slot, BmDestination)] = at(bloMatrix(slot, BmDestination), g); v[bloMatrix(slot, BmAmount)] = std::min(1.f, (x + 64) / 127); ++slot; continue;
    }
    if (id == "o1" || id == "o2" || id == "o3") id += ".shape"; int k = -1; for (int p = 0; p < BiofieldParams; ++p) if (id == P(p).id) k = p; if (k < 0) { fault("no " + t); continue; }
    if (P(k).steps) { int n = -1; for (int p = 0; p < P(k).steps && n < 0; ++p) if (w == plain(P(k).words[p])) n = p; if (n < 0) { if (P(k).words == wSource || P(k).words == wSourceB) { for (int p = 0; p < BloSources; ++p) if (w == cSource[p]) n = p; } else if (number && P(k).words != wUnison && P(k).words != wOctave) n = int(x); } if (n < 0 || n >= P(k).steps) fault("no place " + t); else v[k] = at(k, n); continue; }
    if (!number) { fault("no number in " + t); continue; } int u, s; if (fxOf(k, u, s)) { const auto *part = biofieldFxPart(place(v, u ? BbFx2 : BbFx1), s); if (!part) fault("nothing there " + t); else v[k] = part->kind == 1 ? (x + .5f) / 12 : part->kind == 2 ? (x > 0 ? 1.f : 0.f) : x / 127; continue; }
    const int steps = P(k).notches ? P(k).notches : 100; const float n = P(k).unit == VuSemis ? x + 12 : P(k).unit == VuBipolar ? x + 64 : x; if (n < 0 || n > float(steps) + 1) fault("too far " + t); v[k] = std::clamp(n / float(steps), 0.f, 1.f);
  }
}

// ---- what a recipe is heard with when PLAY is on: sixteenths, in C
const VaultPhraseNote nBass[] = {{0,6,36,108,0},{7,1,36,78,0},{10,2,48,96,0},{13,3,43,90,0},{16,5,34,106,0},{22,2,46,88,0},{24,4,41,98,0},{29,3,39,90,0},{32,7,36,110,40},{40,1,51,84,0},{42,2,48,96,0},{45,3,46,90,0},{48,6,32,108,0},{55,1,44,80,0},{57,3,39,94,0},{61,3,35,100,0}};
const VaultPhraseNote nLead[] = {{0,6,60,96,20},{6,5,67,92,0},{12,11,65,104,70},{24,3,63,86,0},{27,8,58,94,40},{36,4,62,90,0},{40,15,55,106,90},{56,3,60,84,0},{59,4,63,90,0},{64,9,68,100,30},{74,5,65,90,0},{80,14,67,108,100}};
const VaultPhraseNote nSeq[] = {{0,1,36,110,0},{1,1,48,74,0},{3,1,55,92,0},{4,1,36,86,0},{6,1,58,104,0},{7,1,48,72,0},{9,1,51,96,0},{10,1,36,84,0},{12,2,60,106,0},{14,1,43,82,0},{15,1,55,76,0},{16,1,32,110,0},{17,1,44,74,0},{19,1,51,92,0},{20,1,32,86,0},{22,1,56,104,0},{23,1,44,72,0},{25,1,48,96,0},{26,1,32,84,0},{28,2,63,106,0},{30,1,39,82,0},{31,1,51,76,0}};
const VaultPhraseNote nHit[] = {{0,1,48,118,0},{3,1,60,84,0},{4,2,41,104,0},{7,1,67,78,0},{8,1,48,96,0},{10,2,55,112,0},{13,1,72,82,0},{14,1,48,70,0},{16,2,36,118,0},{19,1,58,88,0},{20,1,63,100,0},{23,1,48,74,0},{24,2,44,108,0},{27,1,70,86,0},{29,1,55,94,0},{31,1,48,72,0}};
const VaultPhraseNote nDrone[] = {{0,92,36,84,40},{4,86,43,72,60},{96,60,32,86,80},{100,54,46,72,40}};
const VaultPhraseNote nArp[] = {{0,1,48,104,0},{2,1,55,84,0},{4,1,63,92,0},{5,1,60,76,0},{7,1,67,98,0},{9,1,55,82,0},{10,1,70,94,0},{12,1,63,88,0},{14,1,60,80,0},{16,1,44,104,0},{18,1,51,84,0},{20,1,60,92,0},{21,1,56,76,0},{23,1,63,98,0},{25,1,51,82,0},{26,1,67,94,0},{28,1,60,88,0},{30,1,56,80,0}};
const VaultPhraseNote nPad[] = {{0,29,48,80,30},{0,29,55,76,30},{1,28,63,78,30},{2,27,70,74,50},{32,29,44,82,30},{32,29,55,74,30},{33,28,60,78,40},{34,27,67,74,60},{64,29,41,82,30},{64,29,53,74,40},{65,28,60,76,40},{66,27,68,78,70},{96,29,43,80,40},{96,29,53,74,40},{97,28,58,76,50},{98,27,65,74,80}};
const VaultPhraseNote nStab[] = {{0,2,48,112,0},{0,2,55,104,0},{0,2,63,106,0},{6,1,48,88,0},{6,1,55,84,0},{6,1,63,86,0},{11,2,46,104,0},{11,2,53,96,0},{11,2,62,100,0},{16,3,44,112,0},{16,3,51,104,0},{16,3,60,106,0},{22,1,44,84,0},{22,1,51,80,0},{22,1,60,84,0},{26,1,43,104,0},{26,1,53,96,0},{26,1,58,100,0},{29,2,43,92,0},{29,2,50,86,0},{29,2,58,90,0}};
const VaultPhraseNote nSlow[] = {{0,30,48,80,40},{16,30,60,84,60},{48,28,55,80,50},{64,30,67,90,90},{80,28,44,82,30},{96,30,63,86,70},{112,15,58,82,60}};
const VaultPhraseNote nHold[] = {{0,26,48,108,40},{32,22,60,100,60},{64,18,43,112,0},{88,6,55,92,0}};
const VaultPhraseNote nFunk[] = {{0,2,36,118,0},{3,1,36,76,0},{5,1,48,102,0},{8,1,34,92,0},{10,2,46,110,0},{14,1,41,84,0},{16,2,36,116,0},{19,1,39,90,0},{21,1,48,78,0},{22,2,51,108,0},{25,1,48,88,0},{27,1,53,104,0},{29,1,41,80,0},{30,2,54,112,0}};
const VaultPhraseNote nMelody[] = {{0,4,60,98,0},{4,3,67,84,0},{8,2,63,92,0},{11,5,70,100,20},{18,2,65,82,0},{20,4,62,94,0},{26,5,55,88,0},{32,4,58,98,0},{36,2,65,84,0},{39,4,68,102,30},{45,2,63,82,0},{48,3,60,94,0},{52,2,56,84,0},{55,8,67,104,50}};
#define PH(n, l) {n, int(sizeof n / sizeof *n), l}
const VaultPhrase PhraseTable[Phrases] = {PH(nBass, 64), PH(nLead, 96), PH(nSeq, 32), PH(nHit, 32), PH(nDrone, 160), PH(nArp, 32), PH(nPad, 128), PH(nStab, 32), PH(nSlow, 128), PH(nHold, 96), PH(nFunk, 32), PH(nMelody, 64)};
#undef PH
uint32_t scopes(int r) {
  auto b = [](std::initializer_list<int> l) { uint32_t m = 0; for (int k : l) m |= 1u << k; return m; };
  switch (Recipes[std::clamp(r, 0, Count - 1)].phrase) {
    case PhBass: case PhFunk: return b({VqBass, VqOstinato}); case PhLead: return b({VqLead, VqOstinato}); case PhSeq: return b({VqOstinato, VqBass, VqArp}); case PhHit: return b({VqPercussion, VqOstinato}); case PhArp: return b({VqArp, VqOstinato, VqLead}); case PhStab: return b({VqChords, VqArp, VqOstinato}); case PhPad: return b({VqChords, VqDrone, VqHands}); case PhSlow: return b({VqLead, VqDrone, VqChords}); case PhMelody: return b({VqLead, VqArp, VqOstinato}); case PhHold: return b({VqPercussion, VqLead, VqDrone}); default: return b({VqDrone});
  }
}
} // namespace
int biofieldNative(int k) { return T().number[size_t(std::clamp(k, 0, int(BiofieldParams) - 1))]; }
int biofieldValue(int k, float v) { const auto &q = P(std::clamp(k, 0, int(BiofieldParams) - 1)); return q.steps ? vaultPlace(q, v) : int(std::lround(std::clamp(v, 0.f, 1.f) * float(q.notches ? q.notches : 127))); }
const BloFxPart *biofieldFxPart(int type, int slot) { if (type <= 0 || type >= BxTypes || slot < 0 || slot >= BloFx2 || !Fx[type][slot].name) return nullptr; return &Fx[type][slot]; }
BloPage biofieldPage(int k) {
  auto page = [&](const char *name, int n, int of, int l, int r = -1) { return BloPage{name, n, of, l, r, -1, 0, {-1, -1, -1, -1}}; }; auto dials = [&](const char *name, int row, int led, int a, int b, int c, int d) { return BloPage{name, 0, 0, a, b, row, led, {a, b, c, d}}; };
  if (k < BbSync) {
    static const char *const name[] = {"Oscillator 1", "Oscillator 2", "Oscillator 3"}; const int o = k / BoCount, p = k % BoCount; auto q = [&](int x) { return bloOsc(o, x); }; const char *n = name[o];
    if (p <= BoLevel) return dials(n, 0, o, q(BoShape), q(BoSemitone), q(BoDetune), q(BoLevel)); if (p <= BoBalance) return page(n, 1, 6, q(BoOctave), q(BoBalance)); if (p <= BoPwm) return page(n, 2, 6, q(BoWidth), q(BoPwm)); if (p == BoPwmSource) return page(n, 3, 6, q(BoPwmSource)); if (p == BoBright) return page(n, 4, 6, q(BoBright)); if (p <= BoFm) return page(n, 5, 6, q(BoFmSource), q(BoFm)); return page(n, 6, 6, q(BoKey));
  }
  if (k < BbRing) { const char *n = "Osc Common"; if (k == BbSync) return page(n, 1, 6, BbSync); if (k <= BbPitchMod) return page(n, 2, 6, BbPitchSource, BbPitchMod); if (k == BbMono) return page(n, 3, 6, BbMono); if (k <= BbUniDetune) return page(n, 4, 6, BbUnison, BbUniDetune); if (k <= BbGlideRate) return page(n, 5, 6, BbGlide, BbGlideRate); return page(n, 6, 6, BbGlideMode); }
  if (k < BloFilterBase) { if (k <= BbRingBalance) return page("Ring Modulation", 1, 1, BbRing, BbRingBalance); if (k <= BbNoiseBalance) return page("Noise", 1, 2, BbNoise, BbNoiseBalance); return page("Noise", 2, 2, BbColour); }
  if (k < BbRouting) {
    const int f = k >= BloFilter2Base, p = k - bloFilter(f, 0); auto q = [&](int x) { return bloFilter(f, x); }; const char *n = f ? "Filter 2" : "Filter 1"; if (p <= BfEnv) return dials(n, 1, f, q(BfCut), q(BfRes), q(BfType), q(BfEnv)); if (p <= BfVelocity) return page(n, 1, 6, q(BfKey), q(BfVelocity)); if (p <= BfMod) return page(n, 2, 6, q(BfModSource), q(BfMod)); if (p <= BfFm) return page(n, 3, 6, q(BfFmSource), q(BfFm)); if (p <= BfCurve) return page(n, 4, 6, q(BfDrive), q(BfCurve)); if (p == BfPan) return page(n, 5, 6, q(BfPan)); return page(n, 6, 6, q(BfPanSource), q(BfPanMod));
  }
  if (k == BbRouting) return page("Filter Routing", 1, 1, BbRouting);
  if (k < BloLfoBase) {
    static const char *const name[] = {"Filter Envelope", "Amp Envelope", "Envelope 3", "Envelope 4"}; const int e = (k - BloEnvBase) / BeCount, p = (k - BloEnvBase) % BeCount; auto q = [&](int x) { return bloEnv(e, x); }; const char *n = name[e];
    if (e < 2) { if (p <= BeRelease) return dials(n, 2, e, q(BeAttack), q(BeDecay), q(BeSustain), q(BeRelease)); if (p == BeMode) return page(n, 1, 3, q(BeMode)); if (p == BeAttackLevel) return page(n, 2, 3, q(BeAttackLevel)); return page(n, 3, 3, q(BeDecay2), q(BeSustain2)); }
    if (p <= BeDecay) return page(n, 1, 5, q(BeAttack), q(BeDecay)); if (p <= BeRelease) return page(n, 2, 5, q(BeSustain), q(BeRelease)); if (p == BeMode) return page(n, 3, 5, q(BeMode)); if (p == BeAttackLevel) return page(n, 4, 5, q(BeAttackLevel)); return page(n, 5, 5, q(BeDecay2), q(BeSustain2));
  }
  if (k < BloMatrixBase) {
    static const char *const name[] = {"LFO 1", "LFO 2", "LFO 3"}; const int l = (k - BloLfoBase) / BlCount, p = (k - BloLfoBase) % BlCount; auto q = [&](int x) { return bloLfo(l, x); }; const char *n = name[l]; if (p <= BlSpeed && l < 2) return dials(n, 3, 2, bloLfo(0, BlShape), bloLfo(0, BlSpeed), bloLfo(1, BlShape), bloLfo(1, BlSpeed));
    if (p <= BlSpeed) return page(n, 1, 4, q(BlShape), q(BlSpeed)); if (p == BlSync) return page(n, 2, 4, q(BlSync)); if (p <= BlKey) return page(n, 3, 4, q(BlPhase), q(BlKey)); return page(n, 4, 4, q(BlDelay), q(BlFade));
  }
  if (k < BloModifierBase) { const int m = (k - BloMatrixBase) / BmCount; static const char *const name[] = {"Modulation 1", "Modulation 2", "Modulation 3", "Modulation 4", "Modulation 5", "Modulation 6", "Modulation 7", "Modulation 8", "Modulation 9", "Modulation 10", "Modulation 11", "Modulation 12", "Modulation 13", "Modulation 14", "Modulation 15", "Modulation 16"}; return dials(name[m], 4, 3, -1, bloMatrix(m, BmSource), bloMatrix(m, BmAmount), bloMatrix(m, BmDestination)); }
  if (k < BbAmp) { static const char *const name[] = {"Modifier 1", "Modifier 2", "Modifier 3", "Modifier 4"}; const int m = (k - BloModifierBase) / BdCount, p = (k - BloModifierBase) % BdCount; return p <= BdB ? page(name[m], 1, 2, bloModifier(m, BdA), bloModifier(m, BdB)) : page(name[m], 2, 2, bloModifier(m, BdOp), bloModifier(m, BdConstant)); }
  if (k < BbFx1) return k <= BbAmpVelocity ? page("Amplifier", 1, 2, BbAmp, BbAmpVelocity) : page("Amplifier", 2, 2, BbAmpSource, BbAmpMod);
  if (k < BbVolume) {
    const int u = k >= BbFx2, first = u ? BbFx2 : BbFx1, p = k - first; const char *n = u ? "Effect 2" : "Effect 1"; if (p == 1) return dials(n, 5, 0, BbFx1Mix, BbFx2Mix, -1, -1); if (!p) return page(n, 1, u ? 5 : 4, first); const int a = (p - 2) & ~1; return page(n, 2 + a / 2, u ? 5 : 4, first + 2 + a, a + 1 < (u ? BloFx2 : BloFx1) ? first + 3 + a : -1);
  }
  return BloPage{"System Volume", 0, 0, BbVolume, -1, -2, 0, {-1, -1, -1, -1}};
}
void biofieldPlace(int k, float &x, float &y) {   // (never below the display: a notice then stands over the dials, not over the display)
  const BloPage q = biofieldPage(k); x = 300; y = 240; if (q.row < 0) return; y = std::min(BloPanelY[q.row], 399.f); for (int i = 0; i < 4; ++i) if (q.four[i] == k) x = BloPanelX[i];
}
int biofieldRow(int k, int d) {   // the same control of the next oscillator, filter, envelope, slot; past the last, the next kind
  struct Block { int first, count; }; static const std::vector<Block> blocks = [] { std::vector<Block> b; for (int o = 0; o < 3; ++o) b.push_back({bloOsc(o, 0), BoCount}); b.push_back({BbSync, BbRing - BbSync}); b.push_back({BbRing, BloFilterBase - BbRing}); for (int f = 0; f < 2; ++f) b.push_back({bloFilter(f, 0), BfCount}); b.push_back({BbRouting, 1}); for (int e = 0; e < 4; ++e) b.push_back({bloEnv(e, 0), BeCount}); for (int l = 0; l < 3; ++l) b.push_back({bloLfo(l, 0), BlCount}); for (int m = 0; m < BloSlots; ++m) b.push_back({bloMatrix(m, 0), BmCount}); for (int m = 0; m < BloModifiers; ++m) b.push_back({bloModifier(m, 0), BdCount}); b.push_back({BbAmp, 4}); b.push_back({BbFx1, BbFx2 - BbFx1}); b.push_back({BbFx2, BbVolume - BbFx2}); b.push_back({BbVolume, 1}); return b; }();
  const int n = int(blocks.size()); for (int b = 0; b < n; ++b) if (k >= blocks[size_t(b)].first && k < blocks[size_t(b)].first + blocks[size_t(b)].count) { const auto &to = blocks[size_t(std::clamp(b + d, 0, n - 1))]; return to.first + std::min(k - blocks[size_t(b)].first, to.count - 1); } return k;
}
const std::vector<std::string> &biofieldRecipeFaults() { return faults; }
const VaultPhrase &vaultBiofieldPhrase(int r) { return PhraseTable[Recipes[std::clamp(r, 0, Count - 1)].phrase]; }
const VaultMachine &vaultBiofield() {
  static const VaultMachine m = [] {
    static std::vector<VaultRecipe> r; for (auto &q : Recipes) r.push_back({q.name, q.family, "", q.phrase}); const auto &t = T();
    VaultMachine k; k.name = "BIOFIELD"; k.maker = "AMALTHEA"; k.years = "2026"; k.voices = "16 VOICES"; k.param = t.q.data(); k.params = int(t.q.size()); k.section = t.section.data(); k.sections = int(t.section.size()); k.recipe = r.data(); k.recipes = Count; k.start = bloFilter(0, BfCut); k.read = read; k.text = text; k.sway = sway; k.scopes = scopes; k.cross = cross; k.idle = idle; k.fixed = fixed; k.place = biofieldPlace; k.row = biofieldRow; k.modulate = modulate; k.rise = [](const float *v) { const float a = v[bloEnv(1, BeAttack)] * 127; return a < 40 ? 0.f : .1f * std::exp2((a - 64) / 7.7f); }; k.reach = 10; k.drawn = [](int p) { return p == BbFx2 ? int(BxDelay) : int(P(p).steps); };   // (delay and reverb by hand only: VAULT has its own)
    return k;
  }();
  return m;
}
} // namespace amalthea
