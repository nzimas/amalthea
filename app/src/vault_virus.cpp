// SPDX-License-Identifier: GPL-3.0-or-later
// The Virus C's table: its controls as the panel has them, how the draws and the SEQUENCER may move them, its recipes, which are the
// instrument's own factory sounds (docs/VIRUS-C.md). Its sound: vault_virus_dsp.cpp; its panel: vault_virus_ui.cpp.
#include "vault_virus.hpp"
#include "vault_ui.hpp"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <string>
namespace amalthea {
const uint8_t VirusStart[256] = {
  7,0,0,0,0,0,0,127,0,0,64,127,0,0,0,0,0,64,0,0,64,96,64,0,0,64,32,0,0,64,64,96,0,64,0,0,64,0,0,64,127,64,0,0,0,0,64,64,64,0,0,0,0,0,0,46,0,64,127,0,127,127,64,4,
  0,0,0,48,1,0,0,64,0,0,64,64,64,64,64,48,1,0,0,64,0,0,64,64,64,64,64,100,1,64,0,0,0,0,48,127,64,0,1,0,1,0,69,16,127,64,1,0,0,0,64,0,16,12,1,64,0,0,0,1,0,0,0,0,
  0,0,0,0,0,64,0,92,1,0,0,1,0,0,0,0,57,4,0,0,0,0,127,0,0,1,64,64,1,0,1,1,1,36,0,0,64,0,0,0,0,0,64,64,40,43,85,64,64,64,64,0,0,64,64,64,64,64,0,64,64,64,0,0,
  0,0,64,0,0,64,0,64,0,0,64,0,64,0,64,0,64,0,64,0,3,0,36,112,48,64,127,0,64,71,51,64,64,40,32,0,0,0,0,3,0,64,3,0,64,3,0,64,65,77,65,76,84,72,69,65,32,32,0,0,0,1,0,127};
namespace {
constexpr int B = 128;                 // its page B
const char *const wOff[] = {"OFF", "ON"}, *const wPole[] = {"NEGATIVE", "POSITIVE"}, *const wSub[] = {"SQUARE", "TRIANGLE"}, *const wFm[] = {"TRI +", "TRI", "WAVE", "NOISE"}, *const wLfoMode[] = {"POLY", "MONO"};
const char *const wSat[] = {"OFF", "LIGHT", "SOFT", "MIDDLE", "HARD", "DIGITAL", "SHAPER", "RECTIFY", "BITS", "RATE", "RATE+F", "LOWPASS", "LOW+F", "HIGHPASS", "HIGH+F"}, *const wDist[] = {"OFF", "LIGHT", "SOFT", "MIDDLE", "HARD", "DIGITAL", "SHAPER", "RECTIFY", "BITS", "RATE", "LOWPASS", "HIGHPASS"};
const char *const wMode1[] = {"LOW", "HIGH", "BAND", "STOP", "ANALOG 1", "ANALOG 2", "ANALOG 3", "ANALOG 4"}, *const wRoute[] = {"SERIAL 4", "SERIAL 6", "PARALLEL", "SPLIT"};
const char *const wKeys[] = {"POLY", "MONO 1", "MONO 2", "MONO 3", "MONO 4"}, *const wSmooth[] = {"OFF", "ON", "AUTO", "NOTE"}, *const wUnison[] = {"OFF", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15", "16"}, *const wLfo3[] = {"OSC 1", "OSC 1+2", "OSC 2", "PW 1", "PW 1+2", "PW 2"}, *const wStages[] = {"1", "2", "3", "4", "5", "6"};
const char *const wClock[] = {"OFF", "1/64", "1/32", "1/16", "1/8", "1/4", "1/2", "3/64", "3/32", "3/16", "3/8", "1/24", "1/12", "1/6", "1/3", "2/3", "3/4", "1/1", "2/1", "4/1", "8/1", "16/1"};
const char *const wMode2[] = {"LOW", "HIGH", "BAND", "STOP"};
const char *const wSource[] = {"OFF", "BEND", "PRESSURE", "WHEEL", "BREATH", "CC 3", "FOOT", "DATA", "BALANCE", "CC 9", "EXPRESS", "CC 12", "CC 13", "CC 14", "CC 15", "CC 16", "HOLD", "PORTA", "SOSTEN", "AMP ENV", "FILT ENV", "LFO 1", "LFO 2", "LFO 3", "VELOCITY", "VEL OFF", "KEY", "RANDOM"};
const char *const wDest[] = {"OFF", "PATCH VOL", "CHAN VOL", "PAN", "TRANSPOSE", "PORTA", "1 SHAPE", "1 PW", "1 WAVE", "1 PITCH", "1 KEY", "2 SHAPE", "2 PW", "2 WAVE", "2 PITCH", "2 DETUNE", "FM", "ENV>PITCH", "ENV>FM", "2 KEY", "BALANCE", "SUB", "OSC VOL", "NOISE", "CUTOFF", "CUTOFF 2", "RESO 1", "RESO 2", "ENV 1", "ENV 2", "KEY 1", "KEY 2", "FILT BAL", "F ATTACK", "F DECAY", "F SUSTAIN", "F SLOPE", "F RELEASE", "A ATTACK", "A DECAY", "A SUSTAIN", "A SLOPE", "A RELEASE",
  "L1 RATE", "L1 CONT", "L1>OSC 1", "L1>OSC 2", "L1>PW", "L1>RESO", "L1>GAIN", "L2 RATE", "L2 CONT", "L2>SHAPE", "L2>FM", "L2>CUT 1", "L2>CUT 2", "L2>PAN", "L3 RATE", "L3 AMOUNT", "UNI DETUNE", "UNI SPREAD", "UNI PHASE", "CHO MIX", "CHO RATE", "CHO DEPTH", "CHO DELAY", "CHO FEED", "SEND", "DLY TIME", "DLY FEED", "DLY RATE", "DLY DEPTH", "VEL>SHP 1", "VEL>SHP 2", "VEL>PW", "VEL>FM", "VEL>ENV 1", "VEL>ENV 2", "VEL>RES 1", "VEL>RES 2", "VEL>AMP", "VEL>PAN",
  "M1 AMT", "M2 AMT 1", "M2 AMT 2", "M3 AMT 1", "M3 AMT 2", "M3 AMT 3", "OSC PHASE", "PUNCH", "RING", "COLOR", "DLY COLOR", "BOOST", "BOOST TUNE", "DISTORT", "RING MIX", "3 VOLUME", "3 SEMI", "3 DETUNE", "L1 AMT", "L2 AMT", "PHA MIX", "PHA RATE", "PHA DEPTH", "PHA FREQ", "PHA FEED", "PHA SPREAD", "REV DECAY", "REV DAMP", "REV COLOR", "REV PRE", "REV FEED", "SECOND OUT", "ARP LEN", "ARP SWING", "ARP PAT", "EQ GAIN", "EQ FREQ", "EQ Q", "M4 AMT", "M5 AMT", "M6 AMT"};
constexpr int Dests = int(std::size(wDest)); static_assert(Dests == 123 && std::size(wSource) == 28 && std::size(wClock) == 22);
const char *wWave[64], *wLfoShape[68], *wOsc3[68];
const ViUnit Units[ViUnits] = {{"OSC 1", 0, 5, 0, 0}, {"OSC 2", 0, 11, 0, 0}, {"OSC 3", 0, 5, 0, 0}, {"MIXER", 0, 7, 1, 1}, {"SATURATION", 0, 5, 1, 1}, {"FILTERS", 0, 12, 2, 2}, {"FILTER ENV", 0, 5, 3, 3}, {"AMP ENV", 0, 5, 3, 3}, {"OUTPUT", 0, 1, 3, 3},
  {"LFO 1", 0, 15, 4, 4}, {"LFO 2", 0, 15, 4, 4}, {"LFO 3", 0, 8, 4, 4}, {"ASSIGN 1-3", 0, 15, 4, 4}, {"ASSIGN 4-6", 0, 9, 4, 4}, {"VELOCITY", 0, 10, 4, 4}, {"PATCH", 0, 12, 6, 6}, {"DIST / EQ", 0, 11, 6, 6}, {"CHORUS", 0, 6, 6, 6}, {"PHASER", 0, 7, 6, 6}, {"", 0, 0, 0, 5}};
constexpr uint32_t Cap = 0xe8e9ea;
// What the matrix may move: not its delay, reverb, second output and arpeggiator, which are not there. (kept: a place in the list to the instrument's own number)
struct Aimable { std::vector<const char *> word; std::vector<int> kept; Aimable() { for (int i = 0; i < Dests; ++i) { const std::string w = wDest[i]; if (w == "SEND" || w == "SECOND OUT" || !w.rfind("DLY ", 0) || !w.rfind("REV ", 0) || !w.rfind("ARP ", 0)) continue; word.push_back(wDest[i]); kept.push_back(i); } } int place(int x) const { const auto i = std::find(kept.begin(), kept.end(), x); return i == kept.end() ? 0 : int(i - kept.begin()); } };
const Aimable &aimable() { static const Aimable a; return a; }
struct Table {
  std::deque<std::string> text; std::vector<VaultParam> q; std::vector<VaultSection> section; std::vector<int16_t> number; std::array<int16_t, 257> of{}; std::array<ViUnit, ViUnits> unit{};
  const char *keep(const std::string &s) { text.push_back(s); return text.back().c_str(); }
  int next = 0, units = 0;
  void open(const char *name) { section.push_back({name, int(q.size()), 0}); unit[size_t(units)] = Units[units]; unit[size_t(units)].first = int(q.size()); ++units; }
  VaultParam &add(int n, const char *id, const char *name, const char *label, float roam, bool cc) {
    static const int free[] = {5, 8, 9, 10, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 33, 34, 35, 36, 37, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 68, 69, 70, 71, 72, 73, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 102, 103, 104, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119};
    VaultParam p; p.id = id; p.name = name; p.label = label; p.section = uint8_t(section.size() - 1); p.control = VcKnob; p.colour = Cap; p.cc = cc && next < int(std::size(free)) ? int16_t(free[next++]) : int16_t(-1); p.roam = roam; of[size_t(n)] = int16_t(q.size()); number.push_back(int16_t(n)); q.push_back(p); ++section.back().count; return q.back();
  }
  void knob(int n, const char *id, const char *name, const char *label, float roam = 1, bool cc = true) { auto &p = add(n, id, name, label, roam, cc); p.notches = 127; p.def = float(VirusStart[n]) / 127; }
  void both(int n, const char *id, const char *name, const char *label, float roam = 1, bool cc = true) { knob(n, id, name, label, roam, cc); q.back().unit = VuBipolar; }
  void semis(int n, const char *id, const char *name) { auto &p = add(n, id, name, "Semi", .1f, true); p.unit = VuBipolar; p.notches = 96; p.def = float(VirusStart[n] - 16) / 96; }
  template <size_t N> void pick(int n, const char *id, const char *name, const char *label, const char *const (&words)[N], float roam = .35f, bool cc = false) { auto &p = add(n, id, name, label, roam, cc); p.control = VcSwitch; p.unit = VuWords; p.steps = uint8_t(N); p.words = words; const int at = n == 28 ? VirusStart[n] > 0 : std::min(int(VirusStart[n]), int(N) - 1); p.def = (float(at) + .5f) / float(N); }
  void aim(int n, const char *id, const char *name, const char *label) { auto &p = add(n, id, name, label, .05f, false); const auto &a = aimable(); p.control = VcSwitch; p.unit = VuWords; p.steps = uint8_t(a.word.size()); p.words = a.word.data(); p.def = (float(a.place(VirusStart[n])) + .5f) / float(a.word.size()); }
  void lfo(int o) {   // the first two are alike but for what they move
    const bool two = o > 0; const int a = two ? 79 : 67; const std::string i = two ? "l2." : "l1.", n = two ? "LFO 2 " : "LFO 1 "; auto k = [&](const char *s) { return keep(i + s); }; auto m = [&](const char *s) { return keep(n + s); };
    knob(a, k("rate"), m("RATE"), "Rate"); pick(B + (two ? 19 : 18), k("clock"), m("CLOCK"), "Clock", wClock, .2f); pick(a + 1, k("shape"), m("SHAPE"), "Shape", wLfoShape, .4f, true); pick(a + 3, k("mode"), m("MODE"), "Mode", wLfoMode); pick(a + 2, k("env"), m("ENVELOPE MODE"), "Env Mode", wOff, .1f); both(a + 4, k("cont"), m("CONTOUR"), "Contour", .6f); knob(a + 5, k("key"), m("KEY FOLLOW"), "Key", .3f, false); knob(a + 6, k("trig"), m("TRIGGER PHASE"), "Trigger", .3f, false);
    if (!two) { both(74, "l1.osc1", "LFO 1 TO OSC 1", "Osc 1", .04f); both(75, "l1.osc2", "LFO 1 TO OSC 2", "Osc 2", .04f); both(76, "l1.pw", "LFO 1 TO PULSE WIDTH", "Pulse W", .6f); both(77, "l1.res", "LFO 1 TO RESONANCE", "Reso", .5f); both(78, "l1.gain", "LFO 1 TO FILTER GAIN", "Filt Gain", .3f); aim(B + 79, "l1.to", "LFO 1 ASSIGN", "Assign"); both(B + 80, "l1.amt", "LFO 1 ASSIGN AMOUNT", "Amount", .3f, false); }
    else { both(86, "l2.shp", "LFO 2 TO SHAPE", "Shape", .6f); both(87, "l2.fm", "LFO 2 TO FM", "FM", .4f); both(88, "l2.cut1", "LFO 2 TO CUTOFF 1", "Cutoff 1", .6f); both(89, "l2.cut2", "LFO 2 TO CUTOFF 2", "Cutoff 2", .5f); both(90, "l2.pan", "LFO 2 TO PAN", "Pan", .5f); aim(B + 81, "l2.to", "LFO 2 ASSIGN", "Assign"); both(B + 82, "l2.amt", "LFO 2 ASSIGN AMOUNT", "Amount", .3f, false); }
  }
  void way(int m, int source, std::initializer_list<int> to) {   // an ASSIGN: a source, and what it moves
    const std::string i = "m" + std::to_string(m) + ".", n = "ASSIGN " + std::to_string(m) + " "; pick(source, keep(i + "src"), keep(n + "SOURCE"), keep("Source " + std::to_string(m)), wSource, .1f); int k = 0; for (int d : to) { ++k; const std::string x = to.size() > 1 ? std::to_string(k) : ""; aim(d, keep(i + "to" + x), keep(n + "DESTINATION" + (x.empty() ? "" : " " + x)), keep(to.size() > 1 ? "Dest " + x : "Dest")); both(d + 1, keep(i + "amt" + x), keep(n + "AMOUNT" + (x.empty() ? "" : " " + x)), keep(to.size() > 1 ? "Amt " + x : "Amount"), .3f, m < 3); }
  }
  Table() {
    of.fill(-1);
    static const auto wave = [this](const char *const *first, int n, int from, const char **to) { for (int i = 0; i < from; ++i) to[i] = first[i]; for (int i = from; i < n; ++i) to[i] = keep("WAVE " + std::to_string(i - from + 3)); }; static const char *const w1[] = {"SINE", "TRIANGLE"}, *const w2[] = {"SINE", "TRI", "SAW", "SQUARE", "S & H", "S & G"}, *const w3[] = {"OFF", "SLAVE", "SAW", "PULSE", "SINE", "TRI"}; wave(w1, 64, 2, wWave); wave(w2, 68, 6, wLfoShape); wave(w3, 68, 6, wOsc3);
    open("OSCILLATOR 1"); both(17, "o1.shape", "OSC 1 SHAPE", "Shape", .7f); knob(18, "o1.pw", "OSC 1 PULSE WIDTH", "Pulse W"); pick(19, "o1.wave", "OSC 1 WAVE", "Wave", wWave, .5f, true); semis(20, "o1.semi", "OSC 1 SEMITONE"); both(21, "o1.key", "OSC 1 KEY FOLLOW", "Key", 0, false);
    open("OSCILLATOR 2"); both(22, "o2.shape", "OSC 2 SHAPE", "Shape", .7f); knob(23, "o2.pw", "OSC 2 PULSE WIDTH", "Pulse W"); pick(24, "o2.wave", "OSC 2 WAVE", "Wave", wWave, .5f, true); semis(25, "o2.semi", "OSC 2 SEMITONE"); knob(26, "o2.det", "OSC 2 DETUNE", "Detune", .15f); both(31, "o2.key", "OSC 2 KEY FOLLOW", "Key", 0, false); knob(27, "o2.fm", "FM AMOUNT", "FM", .5f); pick(B + 34, "o2.fmmode", "FM MODE", "FM Mode", wFm); pick(28, "o2.sync", "SYNC", "Sync", wOff, .2f); both(29, "o2.env", "ENVELOPE TO OSC 2 PITCH", "Env>Pitch", .05f); both(30, "o2.envfm", "ENVELOPE TO FM", "Env>FM", .4f);
    open("OSCILLATOR 3"); pick(B + 41, "o3.mode", "OSC 3 MODE", "Mode", wOsc3, .3f, true); knob(B + 42, "o3.vol", "OSC 3 VOLUME", "Volume", .5f); semis(B + 43, "o3.semi", "OSC 3 SEMITONE"); knob(B + 44, "o3.det", "OSC 3 DETUNE", "Detune", .15f); knob(B + 35, "phase", "OSCILLATOR INIT PHASE", "Init Phase", .5f, false);
    open("MIXER"); both(33, "bal", "OSCILLATOR BALANCE", "Balance", .7f); knob(34, "sub", "SUBOSCILLATOR VOLUME", "Sub", .5f); pick(35, "sub.shape", "SUBOSCILLATOR SHAPE", "Sub Wave", wSub); both(36, "vol", "OSCILLATOR VOLUME", "Osc Vol", .15f); knob(37, "noise", "NOISE VOLUME", "Noise", .3f); both(39, "color", "NOISE COLOR", "Color", .5f); knob(38, "ring", "RING MODULATOR", "Ring", .3f);
    open("SATURATION"); pick(49, "sat", "SATURATION CURVE", "Satur", wSat, .4f); pick(B + 32, "link", "CUTOFF 2 LINK", "Link", wOff, 0); pick(B + 30, "pol1", "FILTER 1 ENVELOPE POLARITY", "Pole 1", wPole, .1f); pick(B + 31, "pol2", "FILTER 2 ENVELOPE POLARITY", "Pole 2", wPole, .1f); knob(B + 33, "keybase", "FILTER KEY BASE", "Key Base", 0, false);
    open("FILTERS"); knob(40, "cut", "CUTOFF", "Cutoff", .6f); both(41, "cut2", "CUTOFF 2", "Cutoff 2", .6f); knob(42, "res1", "RESONANCE 1", "Reso 1", .8f); knob(43, "res2", "RESONANCE 2", "Reso 2", .8f); knob(44, "env1", "ENVELOPE TO FILTER 1", "Env 1", .8f); knob(45, "env2", "ENVELOPE TO FILTER 2", "Env 2", .8f); both(46, "key1", "KEY TO FILTER 1", "Key 1", .3f); both(47, "key2", "KEY TO FILTER 2", "Key 2", .3f); both(48, "fbal", "FILTER BALANCE", "Balance", .7f); pick(51, "mode1", "FILTER 1 MODE", "Mode 1", wMode1, .3f, true); pick(52, "mode2", "FILTER 2 MODE", "Mode 2", wMode2, .3f, true); pick(53, "route", "FILTER ROUTING", "Routing", wRoute, .3f, true);
    open("FILTER ENVELOPE"); knob(54, "fa", "FILTER ATTACK", "Attack", .5f); knob(55, "fd", "FILTER DECAY", "Decay"); knob(56, "fs", "FILTER SUSTAIN", "Sustain"); both(57, "ft", "FILTER SUSTAIN SLOPE", "Slope", .3f, false); knob(58, "fr", "FILTER RELEASE", "Release", .6f);
    open("AMPLIFIER ENVELOPE"); knob(59, "aa", "AMP ATTACK", "Attack", .4f); knob(60, "ad", "AMP DECAY", "Decay", .6f); knob(61, "as", "AMP SUSTAIN", "Sustain", .3f); both(62, "at", "AMP SUSTAIN SLOPE", "Slope", .1f, false); knob(63, "ar", "AMP RELEASE", "Release", .5f);
    open("OUTPUT"); add(ViVolume, "volume", "VOLUME", "Volume", 0, true); q.back().def = .5f;
    open("LFO 1"); lfo(0); open("LFO 2"); lfo(1);
    open("LFO 3"); knob(B + 7, "l3.rate", "LFO 3 RATE", "Rate"); pick(B + 21, "l3.clock", "LFO 3 CLOCK", "Clock", wClock, .2f); pick(B + 8, "l3.shape", "LFO 3 SHAPE", "Shape", wLfoShape, .4f); pick(B + 9, "l3.mode", "LFO 3 MODE", "Mode", wLfoMode); knob(B + 10, "l3.key", "LFO 3 KEY FOLLOW", "Key", .3f, false); pick(B + 11, "l3.to", "LFO 3 DESTINATION", "Dest", wLfo3, .1f); knob(B + 12, "l3.amt", "LFO 3 AMOUNT", "Amount", .05f); knob(B + 13, "l3.fade", "LFO 3 FADE IN", "Fade In", .5f);
    open("ASSIGN 1-3"); way(1, B + 64, {B + 65}); way(2, B + 67, {B + 68, B + 70}); way(3, B + 72, {B + 73, B + 75, B + 77}); open("ASSIGN 4-6"); way(4, B + 103, {B + 104}); way(5, B + 106, {B + 107}); way(6, B + 109, {B + 110});
    open("VELOCITY"); both(B + 47, "v.shape1", "VELOCITY TO OSC 1 SHAPE", "Shape 1", .3f, false); both(B + 48, "v.shape2", "VELOCITY TO OSC 2 SHAPE", "Shape 2", .3f, false); both(B + 49, "v.pw", "VELOCITY TO PULSE WIDTH", "Pulse W", .3f, false); both(B + 50, "v.fm", "VELOCITY TO FM", "FM", .3f, false); both(B + 54, "v.env1", "VELOCITY TO FILTER 1 ENV", "Env 1", .4f, false); both(B + 55, "v.env2", "VELOCITY TO FILTER 2 ENV", "Env 2", .4f, false); both(B + 56, "v.res1", "VELOCITY TO RESONANCE 1", "Reso 1", .3f, false); both(B + 57, "v.res2", "VELOCITY TO RESONANCE 2", "Reso 2", .3f, false); both(B + 60, "v.amp", "VELOCITY TO VOLUME", "Volume", .2f, false); both(B + 61, "v.pan", "VELOCITY TO PAN", "Pan", .3f, false);
    open("PATCH"); pick(94, "keys", "KEY MODE", "Keys", wKeys, .02f); knob(5, "porta", "PORTAMENTO", "Porta", .1f); both(93, "trans", "TRANSPOSE", "Transp", 0, false); both(10, "pan", "PAN", "Pan", .1f); knob(91, "patch", "PATCH VOLUME", "Patch Vol", 0, false); pick(97, "uni", "UNISON", "Unison", wUnison, .1f); knob(98, "uni.det", "UNISON DETUNE", "U Detune", .3f); knob(99, "uni.pan", "UNISON PAN SPREAD", "U Spread", .6f); both(100, "uni.lfo", "UNISON LFO PHASE", "U Phase", .6f, false); pick(B + 25, "smooth", "CONTROL SMOOTHING", "Smooth", wSmooth, 0); knob(B + 16, "tempo", "CLOCK TEMPO", "Tempo", .4f); knob(B + 36, "punch", "PUNCH", "Punch", .4f);
    open("DISTORTION AND EQ"); pick(B + 100, "dist", "DISTORTION CURVE", "Distort", wDist, .2f); knob(B + 101, "dist.amt", "DISTORTION INTENSITY", "Intensity", .3f); knob(B + 97, "boost", "ANALOG BOOST", "Boost", .3f); knob(B + 98, "boost.t", "ANALOG BOOST TUNE", "B Tune", .5f, false); both(B + 95, "eq.lo", "LOW EQ GAIN", "Low", .3f, false); knob(B + 45, "eq.lof", "LOW EQ FREQUENCY", "Low Freq", .4f, false); both(B + 92, "eq.mid", "MID EQ GAIN", "Mid", .3f, false); knob(B + 93, "eq.midf", "MID EQ FREQUENCY", "Mid Freq", .5f, false); knob(B + 94, "eq.q", "MID EQ Q", "Mid Q", .4f, false); both(B + 96, "eq.hi", "HIGH EQ GAIN", "High", .3f, false); knob(B + 46, "eq.hif", "HIGH EQ FREQUENCY", "High Freq", .4f, false);
    open("CHORUS"); knob(105, "cho", "CHORUS MIX", "Mix", .5f); knob(106, "cho.rate", "CHORUS RATE", "Rate", .5f); knob(107, "cho.depth", "CHORUS DEPTH", "Depth", .5f); knob(108, "cho.delay", "CHORUS DELAY", "Delay", .5f, false); both(109, "cho.fb", "CHORUS FEEDBACK", "Feedback", .4f, false); pick(110, "cho.shape", "CHORUS LFO SHAPE", "Shape", wLfoShape, .1f);
    open("PHASER"); pick(B + 84, "pha.n", "PHASER STAGES", "Stages", wStages, .3f); knob(B + 85, "pha", "PHASER MIX", "Mix", .4f); knob(B + 86, "pha.rate", "PHASER RATE", "Rate", .5f); knob(B + 87, "pha.depth", "PHASER DEPTH", "Depth", .5f); knob(B + 88, "pha.freq", "PHASER FREQUENCY", "Freq", .5f); both(B + 89, "pha.fb", "PHASER FEEDBACK", "Feedback", .4f, false); knob(B + 90, "pha.spread", "PHASER SPREAD", "Spread", .5f, false);
    // (its delay and reverb stay off and have no controls: every appliance it plays in has sends of its own)
    unit[size_t(units)] = {"", int(q.size()), 0, 0, 5};
  }
};
const Table &T() { static const Table t; return t; }
const VaultParam &P(int k) { return T().q[size_t(k)]; }
int N(const float *v, int number) { const int k = T().of[size_t(number)]; return k < 0 ? VirusStart[number] : virusWhole(k, v[k]); }
#include "vault_virus_moves.inc"
#include "vault_virus_read.inc"
} // namespace
int virusOf(int number) { return number < 0 || number > 256 ? -1 : T().of[size_t(number)]; }
int virusNumber(int k) { return T().number[size_t(std::clamp(k, 0, int(T().number.size()) - 1))]; }
int virusWhole(int k, float v) { const auto &p = P(k); const int n = T().number[size_t(k)]; if (p.steps) { const int x = vaultPlace(p, v); if (p.words == aimable().word.data()) return aimable().kept[size_t(x)]; return n == 28 || n == 69 || n == 81 ? x * 127 : x; } if (n == ViVolume) return int(std::lround(v * 100)); const int x = int(std::lround(std::clamp(v, 0.f, 1.f) * float(p.notches))); return p.notches == 96 ? x + 16 : x; }
float virusFrom(int k, int x) { const auto &p = P(k); if (p.words == aimable().word.data()) return vaultAt(p, aimable().place(x)); if (p.steps) return vaultAt(p, std::clamp(T().number[size_t(k)] == 28 || T().number[size_t(k)] == 69 || T().number[size_t(k)] == 81 ? int(x > 0) : x, 0, int(p.steps) - 1)); return std::clamp(float(p.notches == 96 ? x - 16 : x) / float(p.notches), 0.f, 1.f); }
const ViUnit &virusUnit(int k) { return T().unit[size_t(std::clamp(k, 0, ViUnits - 1))]; }
int virusUnitOf(int k) { return P(k).section; }
bool virusDest(const float *v, int number) { return aimed(v, number); }
void virusSound(const float *v, uint8_t *o) { std::copy(VirusStart, VirusStart + 256, o); for (int k = 0; k < int(T().q.size()); ++k) if (T().number[size_t(k)] < 256) o[T().number[size_t(k)]] = uint8_t(virusWhole(k, v[k])); }
const std::vector<std::string> &virusRecipeFaults() { return faults; }
const VaultPhrase &vaultVirusPhrase(int r) { return PhraseTable[Recipes[std::clamp(r, 0, Count - 1)].phrase]; }
const VaultMachine &vaultVirus() {
  static const VaultMachine m = [] {
    static std::vector<VaultRecipe> r; for (auto &q : Recipes) r.push_back({q.name, q.family, "", q.phrase}); const auto &t = T();
    VaultMachine k; k.name = "VIRUS C"; k.maker = "ACCESS"; k.years = "2002"; k.voices = "32 VOICES"; k.param = t.q.data(); k.params = int(t.q.size()); k.section = t.section.data(); k.sections = int(t.section.size()); k.recipe = r.data(); k.recipes = Count; k.start = t.of[40]; k.read = read; k.text = text; k.sway = sway; k.scopes = scopes; k.cross = cross; k.idle = idle; k.fixed = fixed; k.place = virusPlace; k.row = virusRow; k.press = virusPress; k.modulate = modulate; k.reach = 10;
    k.rise = [](const float *v) { const float a = std::max(float(N(v, 59)), N(v, 44) >= 80 && N(v, 40) < 50 ? float(N(v, 54)) - 8.f : 0.f); return a < 55 ? 0.f : .19f * std::exp2((a - 80) / 8.3f); };
    return k;
  }();
  return m;
}
} // namespace amalthea
