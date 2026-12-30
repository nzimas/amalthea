// SPDX-License-Identifier: GPL-3.0-or-later
// Fizmo's table: its controls as the instrument numbers them, how the draws and the SEQUENCER may move them, its recipes (docs/FIZMO.md).
// Its sound: vault_fizmo_core.hpp; its panel: vault_fizmo_ui.cpp.
#include "vault_fizmo.hpp"
#include "vault_ui.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <deque>
#include <string>
namespace amalthea {
namespace {
const char *const wOff[] = {"OFF", "ON"}, *const wKeys[] = {"POLY", "MONO"}, *const wPlay[] = {"ONE FRAME", "TO AND FRO"}, *const wClock[] = {"SESSION", "OWN"};
const char *const wBus[] = {"INSERT", "CHORUS", "REVERB 1", "REVERB 2", "REVERB 3", "DRY"};
const char *const wSource[FzSources] = {"OFF", "FULL", "LFO", "NOISE", "SMOOTH NOISE", "ENVELOPE 1", "ENVELOPE 2", "ENVELOPE 3", "VELOCITY", "VELO + TOUCH", "KEY", "KEYBOARD", "TOUCH", "BEND", "WHEEL", "WHEEL + TOUCH", "PEDAL", "SUSTAIN", "SOSTENUTO", "SYSTEM 1", "SYSTEM 2", "KNOB F", "KNOB O", "SOURCE 23", "SOURCE 24"};
const char *const wFilter[] = {"LP 2 + HP 2", "LP 3 + HP 1", "LP 2 + LP 2", "LP 3 + LP 1", "RESO LOW", "RESO BAND", "BYPASS"};
const char *const wShift[] = {"0", "1", "2", "3", "4"}, *const wMode[] = {"NORMAL", "FINISH", "REPEAT"}, *const wRoll[] = {"OFF", "BELOW", "ABOVE"};
const char *const wShape[] = {"TRIANGLE", "SINE + TRI", "SINE", "TRIANGLE +", "SINE +", "SAW", "SQUARE", "SAW +", "RAMP"};
const char *const wSync[] = {"FREE", "1/1", "1/1 T", "1/2", "1/2 T", "1/4", "1/4 T", "1/8", "1/8 T", "1/16", "1/16 T", "1/32"};
const char *const wRoom[] = {"SMOOTH PLATE", "LARGE HALL", "SMALL HALL", "BIG ROOM", "SMALL ROOM", "REFLECTIONS", "BRIGHT", "HUGE PLACE"};
const char *const wWave[FzWaves] = {"SAWTOOTH", "SQUARE WAVE", "FIZDRUMS", "LONG GONG 2", "CHIME-X", "MIRROR-X", "SPARKLERS", "TUBULAR-X", "BELL XWAVE 3", "BELL XWAVE 4", "MULTI BELL", "REZ LOOPS-2", "FAT SQUAREZ", "SAW REZ SWEEP", "TRANS BOY", "QUITE ODD", "STEPS REZ", "REZ SWEEP", "TINE XWAVE", "REZ POP ATAKS",
  "VOWELS", "SYLLABLES", "VODER-X", "TRANSWAVE AA", "TRANSWAVE AH", "TRANSWAVE EE", "TRANSWAVE OO", "HARMONIX", "BASS REZ 2", "CYBORG", "TRANS E.PIANO", "FRANKENWAVE", "TRANZGRUV 04", "LIGHT YEARS", "TRANZGRUV 05", "RAT BREATH X", "PULSEWAVEMOD", "SAMPLE & HOLD", "GREEN TRANCE", "YELLOW TRANCE",
  "COLOR WHEEL", "1K TEST SINE", "TRAN-REZ BASS", "ANA BS XWAVE", "TRANZGRUV 09", "TRANZGRUV 10", "STEPS", "CLAVINEX", "TRANZGRUV 02", "U B RANDOM", "STEP UP", "REZ SQUARE", "GET EVEN", "POLYMOD SWEEP", "ANALOG PAD X", "ORGAN XWAVE", "TRI SWEEP", "BRAINIAC"};
constexpr FzEffect Effects[FzEffects] = {{"PARAMETRIC EQ", 0x1205, 5}, {"HALL REVERB", 0x0102, 8}, {"LARGE ROOM", 0x0104, 6}, {"SMALL ROOM", 0x0105, 8}, {"LARGE PLATE", 0x0106, 5}, {"SMALL PLATE", 0x0107, 5}, {"NON LINEAR 1", 0x0108, 4}, {"NON LINEAR 2", 0x0109, 6}, {"GATED REVERB", 0x010a, 4}, {"STEREO CHORUS", 0x0401, 7}, {"8 VOICE CHORUS", 0x0402, 6},
  {"REVERB + CHORUS", 0x1e0c, 4}, {"REVERB + FLANGER", 0x1e0d, 6}, {"REVERB + PHASER", 0x1e0e, 3}, {"CHORUS + REVERB", 0x1e04, 5}, {"FLANGER + REVERB", 0x1e05, 5}, {"PHASER + REVERB", 0x1e06, 6}, {"EQ + REVERB", 0x1e08, 5}, {"SPINNER + REVERB", 0x1e07, 5}, {"DELAY + CHORUS", 0x1e00, 6}, {"DELAY + FLANGER", 0x1e02, 6}, {"DELAY + PHASER", 0x1e03, 6}, {"DELAY + EQ", 0x1e01, 4},
  {"MULTI-TAP DELAY", 0x0300, 9}, {"DIST + CHORUS", 0x1e09, 7}, {"DIST + FLANGER", 0x1e0a, 4}, {"DIST + PHASER", 0x1e0b, 4}, {"DIST + AUTOWAH", 0x0e00, 12}, {"RESO + DELAY", 0x1304, 5}, {"DIST + VCF + DELAY", 0x1301, 6}, {"PITCH DETUNE", 0x1600, 7}, {"CHATTER BOX", 0x1302, 11}, {"FORMANT MORPH", 0x1303, 7}, {"ROTARY SPEAKER", 0x1000, 6}, {"TUNABLE SPEAKER", 0x0f00, 4},
  {"GUITAR AMP", 0x1103, 4}, {"DIST + DELAY + TREM", 0x1101, 9}, {"COMP + DELAY + TREM", 0x1102, 4}, {"EQ + COMP + GATE", 0x0a02, 4}, {"EQ + CHORUS + DELAY", 0x1100, 6}, {"VOCODER", 0x1700, 5}};
// which effect a preset has; negative: with one of its variations, not with settings of its own
constexpr int8_t EffectOf[FzPresets] = {19, 14, -12, 19, 19, 19, -12, 19, 22, -11, 20, -18, 9, 9, 21, 19, 9, 19, 20, 19, 10, 19, 25, 21, 16, 19, 15, 19, 10, 19, 16, 18, 19, 4, 19, 22, 11, 19, 39, 19, 14, 14, 19, 19, -22, 19, 11, 22, 14, 19, 19, 15, 19, 19, 14, 23, -33, 19, 19, 19, 30, -40, -25, 22};
constexpr uint32_t Cap = 0xff4a3c;
// One control of an oscillator: the instrument's number, its range, what a new oscillator has.
struct Row { uint8_t number; const char *id, *name, *label; int16_t low, high, def; const char *const *words; bool mid; float roam; bool cc; };
constexpr Row Osc[FzOscControls] = {
  {1, "on", "SWITCH", "Osc", 0, 1, 1, wOff, false, 0, false}, {51, "wave", "WAVE", "Wave", 0, FzWaves - 1, 0, wWave, false, .2f, false}, {56, "pos", "POSITION", "Position", 0, 127, 0, nullptr, false, 1, true}, {57, "pos.by", "POSITION MOVED BY", "Moved By", 0, 24, 5, wSource, false, .2f, false}, {58, "pos.amt", "POSITION DEPTH", "Depth", -127, 127, 127, nullptr, true, .7f, false}, {54, "shift", "SHIFT", "Shift", -64, 63, 0, nullptr, true, .3f, false}, {55, "shift.m", "SHIFT MODE", "Shift Mode", 0, 4, 0, wShift, false, 0, false}, {53, "play", "PLAYS", "Plays", 0, 1, 0, wPlay, false, 0, false},
  {14, "semi", "SEMITONES", "Semi", -64, 63, 0, nullptr, true, 0, false}, {15, "fine", "FINE", "Fine", -127, 127, 0, nullptr, true, .04f, false}, {25, "track", "KEY TRACKING", "Track", -16, 17, 17, nullptr, true, 0, false}, {12, "vol", "VOLUME", "Volume", -72, 14, -9, nullptr, false, .15f, true}, {13, "pan", "PAN", "Pan", -64, 63, 0, nullptr, true, .3f, true}, {20, "bus", "GOES TO", "Goes To", 0, 5, 0, wBus, false, 0, false},
  {23, "p.env", "ENVELOPE 1 TO PITCH", "Envelope 1", -127, 127, 0, nullptr, true, 0, false}, {24, "p.lfo", "LFO TO PITCH", "LFO", 0, 127, 0, nullptr, false, 0, false}, {26, "p.by", "PITCH MOVED BY", "Moved By", 0, 24, 0, wSource, false, 0, false}, {27, "p.amt", "PITCH DEPTH", "Depth", -127, 127, 127, nullptr, true, 0, false}, {28, "p.range", "PITCH RANGE", "Range", 0, 64, 0, nullptr, false, 0, false},
  {61, "v.by", "VOLUME MOVED BY", "Volume By", 0, 24, 0, wSource, false, .1f, false}, {62, "v.amt", "VOLUME DEPTH", "Depth", -127, 127, 0, nullptr, true, .2f, false}, {63, "n.by", "PAN MOVED BY", "Pan By", 0, 24, 0, wSource, false, .3f, false}, {64, "n.amt", "PAN DEPTH", "Depth", -127, 127, 0, nullptr, true, .5f, false}, {17, "glide", "GLIDE MODE", "Glide", 0, 1, 0, wOff, false, 0, false}, {18, "glide.t", "GLIDE TIME", "Glide Time", 0, 127, 0, nullptr, false, 0, false},
  {30, "f", "FILTER TYPE", "Type", 0, 6, 4, wFilter, false, .15f, false}, {31, "f.link", "FILTER LINK", "Link", 0, 1, 1, wOff, false, 0, false}, {32, "cut", "CUTOFF", "Cutoff", 0, 127, 64, nullptr, false, .6f, true}, {33, "res", "RESONANCE", "Resonance", 0, 50, 20, nullptr, false, .6f, true}, {34, "cut.env", "ENVELOPE 2 TO CUTOFF", "Envelope 2", 0, 127, 0, nullptr, false, .5f, true}, {35, "cut.by", "CUTOFF MOVED BY", "Moved By", 0, 24, 0, wSource, false, .2f, false}, {36, "cut.amt", "CUTOFF DEPTH", "Depth", -127, 127, 0, nullptr, true, .5f, false}, {37, "cut.key", "CUTOFF KEY TRACKING", "Track", -16, 16, 8, nullptr, true, .1f, false}, {38, "cut.at", "CUTOFF TRACKING KEY", "From Key", 0, 127, 60, nullptr, false, 0, false},
  {41, "cut2", "SECOND CUTOFF", "Cutoff 2", 0, 127, 127, nullptr, false, .4f, false}, {42, "res2", "SECOND RESONANCE", "Reso 2", 0, 50, 0, nullptr, false, 0, false}, {43, "cut2.env", "ENVELOPE 2 TO SECOND CUTOFF", "Envelope 2", 0, 127, 0, nullptr, false, .3f, false}, {44, "cut2.by", "SECOND CUTOFF MOVED BY", "Moved By", 0, 24, 0, wSource, false, .1f, false}, {45, "cut2.amt", "SECOND CUTOFF DEPTH", "Depth", -127, 127, 0, nullptr, true, .3f, false}, {46, "cut2.key", "SECOND CUTOFF KEY TRACKING", "Track", -16, 16, 0, nullptr, true, .1f, false}, {47, "cut2.at", "SECOND CUTOFF TRACKING KEY", "From Key", 0, 127, 60, nullptr, false, 0, false},
#define ENVELOPE(n, id, name, sus, rel, roam, first) \
  {n + 1, id "t1", name "TIME 1", "Time 1", 0, 99, 0, nullptr, false, first, false}, {n + 2, id "l1", name "LEVEL 1", "Level 1", 0, 127, 127, nullptr, false, roam, false}, {n + 3, id "t2", name "TIME 2", "Time 2", 0, 99, 0, nullptr, false, roam, false}, {n + 4, id "l2", name "LEVEL 2", "Level 2", 0, 127, 127, nullptr, false, roam, false}, {n + 5, id "t3", name "TIME 3", "Time 3", 0, 99, 0, nullptr, false, roam, false}, {n + 6, id "l3", name "LEVEL 3", "Level 3", 0, 127, 127, nullptr, false, roam, false}, \
  {n + 7, id "t4", name "TIME 4", "Time 4", 0, 99, 0, nullptr, false, roam, false}, {n + 8, id "s", name "SUSTAIN", "Sustain", 0, 127, sus, nullptr, false, roam, false}, {n + 9, id "r", name "RELEASE", "Release", 0, 99, rel, nullptr, false, roam * .5f, false}, {n + 10, id "vl", name "VELOCITY TO LEVELS", "Velo Level", 0, 127, 25, nullptr, false, .2f, false}, {n + 11, id "va", name "VELOCITY TO TIME 1", "Velo Time", 0, 99, 0, nullptr, false, 0, false}, {n, id "vr", name "VELOCITY TO RELEASE", "Velo Rel", -127, 127, 0, nullptr, true, 0, false}, \
  {n + 12, id "key", name "KEY SCALING", "Key Scale", 0, 99, 0, nullptr, false, 0, false}, {n + 13, id "m", name "MODE", "Mode", 0, 2, 0, wMode, false, 0, false}, {n + 14, id "c", name "VELOCITY CURVE", "Velo Curve", 0, 9, 4, nullptr, false, 0, false}
  ENVELOPE(78, "e1.", "ENVELOPE 1 ", 0, 20, .5f, .4f), ENVELOPE(94, "e2.", "ENVELOPE 2 ", 64, 40, .5f, .3f), ENVELOPE(110, "e3.", "ENVELOPE 3 ", 127, 30, .25f, .1f),
#undef ENVELOPE
  {126, "l", "LFO SHAPE", "Shape", 0, 8, 0, wShape, false, .3f, false}, {128, "l.rate", "LFO RATE", "Rate", 0, 99, 65, nullptr, false, .5f, true}, {136, "l.sync", "LFO SYNC", "Sync", 0, 11, 0, wSync, false, .1f, false}, {127, "l.depth", "LFO DEPTH", "Depth", 0, 127, 0, nullptr, false, .4f, true}, {129, "l.delay", "LFO DELAY", "Delay", 0, 99, 0, nullptr, false, .3f, false}, {130, "l.phase", "LFO START", "Start", 0, 127, 0, nullptr, false, .2f, false}, {135, "l.key", "LFO BEGINS WITH KEY", "By Key", 0, 1, 0, wOff, false, 0, false},
  {131, "l.d.by", "LFO DEPTH MOVED BY", "Depth By", 0, 24, 14, wSource, false, 0, false}, {132, "l.d.amt", "LFO DEPTH, HOW FAR", "How Far", -127, 127, 127, nullptr, true, .1f, false}, {133, "l.r.by", "LFO RATE MOVED BY", "Rate By", 0, 24, 0, wSource, false, .1f, false}, {134, "l.r.amt", "LFO RATE, HOW FAR", "How Far", -127, 127, 0, nullptr, true, .3f, false}, {70, "noise", "NOISE RATE", "Noise Rate", 0, 127, 64, nullptr, false, .3f, false}, {77, "noise.s", "NOISE SYNC", "Noise Sync", 0, 11, 0, wSync, false, .1f, false},
  {7, "k.low", "LOWEST KEY", "Low Key", 0, 127, 0, nullptr, false, 0, false}, {6, "k.high", "HIGHEST KEY", "High Key", 0, 127, 127, nullptr, false, 0, false}, {9, "k.vl", "LOWEST VELOCITY", "Low Velo", 0, 127, 0, nullptr, false, 0, false}, {8, "k.vh", "HIGHEST VELOCITY", "High Velo", 0, 127, 127, nullptr, false, 0, false}, {11, "k.dl", "DELAY, LOW", "Delay Low", 0, 164, 0, nullptr, false, 0, false}, {10, "k.dh", "DELAY, HIGH", "Delay High", 0, 127, 0, nullptr, false, 0, false},
  {2, "k.t", "TRIGGER", "Trigger", 0, 120, 0, nullptr, false, 0, false}, {4, "k.tl", "TRIGGER LOW", "Trig Low", 0, 127, 0, nullptr, false, 0, false}, {3, "k.th", "TRIGGER HIGH", "Trig High", 0, 127, 127, nullptr, false, 0, false}, {16, "k.mono", "KEYS", "Keys", 0, 1, 0, wKeys, false, 0, false}, {19, "k.group", "KEY GROUP", "Group", 0, 16, 0, nullptr, false, 0, false}, {74, "k.bend", "BEND", "Bend", 0, 1, 1, wOff, false, 0, false}, {75, "k.sus", "SUSTAIN PEDAL", "Sustain", 0, 1, 1, wOff, false, 0, false},
  {67, "k.roll", "ROLLOFF", "Rolloff", 0, 2, 0, wRoll, false, 0, false}, {66, "k.roll.k", "ROLLOFF KEY", "From Key", 0, 127, 60, nullptr, false, 0, false}, {65, "k.roll.s", "ROLLOFF SLOPE", "Slope", 0, 127, 0, nullptr, false, 0, false}};
constexpr const char *SectionName[ZsEach + 1] = {"PLAY", "WAVE", "PITCH + PAN", "FILTER", "ENVELOPE 1", "ENVELOPE 2", "ENVELOPE 3", "LFO", "KEYS"};
enum : uint8_t { PhBass, PhLead, PhSeq, PhHit, PhDrone, PhArp, PhPad, PhStab, PhSlow, PhPulse, PhMotion, PhMelody, Phrases };
struct FzRecipe { const char *name, *family, *text; uint8_t phrase; };
#include "vault_fizmo_recipes.inc"
int digit(char c) { return c >= 'a' ? c - 'a' + 10 : c - '0'; }
struct Span { int16_t low, high; };
struct Table {
  std::deque<std::string> text; std::vector<VaultParam> q; std::vector<Span> span; std::vector<VaultSection> section; int next = 0;
  const char *keep(const std::string &s) { text.push_back(s); return text.back().c_str(); }
  VaultParam &add(const std::string &id, const std::string &name, const char *label, int low, int high, int def, const char *const *words, bool mid, float roam, bool cc) {
    static const int free[] = {5, 8, 9, 10, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 33, 34, 35, 36, 37, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 68, 69, 70, 71, 72, 73, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 102, 103, 104, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119};
    VaultParam p; p.id = keep(id); p.name = keep(name); p.label = label; p.section = uint8_t(section.size() - 1); p.control = VcKnob; p.colour = Cap; p.roam = roam; p.cc = cc && next < int(std::size(free)) ? int16_t(free[next++]) : int16_t(-1); const int n = high - low;
    if (words) { p.control = VcSwitch; p.unit = VuWords; p.steps = uint8_t(n + 1); p.words = words; p.def = (float(def - low) + .5f) / float(n + 1); } else { p.notches = uint16_t(n); p.unit = mid ? VuBipolar : VuPercent; p.def = float(def - low) / float(n); }
    q.push_back(p); span.push_back({int16_t(low), int16_t(high)}); ++section.back().count; return q.back();
  }
  Table() {
    static const char *effectWords[FzEffects]; for (int i = 0; i < FzEffects; ++i) effectWords[i] = Effects[i].name;
    section.push_back({SectionName[0], 0, 0}); add("volume", "VOLUME", "Volume", 0, 100, 70, nullptr, false, 0, true);
    static const char *const knob[] = {"F", "I", "Z", "M", "O"}, *const low[] = {"f", "i", "z", "m", "o"}; for (int i = 0; i < 5; ++i) add(std::string("knob.") + low[i], std::string("KNOB ") + knob[i], knob[i], i == 1 || i == 2 ? -63 : 0, i == 1 || i == 2 ? 63 : 127, 0, nullptr, i == 1 || i == 2, .8f, true);   // (I and Z stand in the middle, the others begin at nothing)
    add("fx", "EFFECT", "Effect", 0, FzEffects - 1, 19, effectWords, false, .3f, true); add("fx.set", "EFFECT SETTING", "Setting", 0, 63, 0, nullptr, false, .5f, true); add("fx.mix", "EFFECT MIX", "Mix", 0, 127, 64, nullptr, false, .4f, true); add("room", "REVERB", "Reverb", 0, 7, 0, wRoom, false, .3f, true); add("room.mix", "REVERB MIX", "Reverb Mix", 0, 127, 127, nullptr, false, .2f, true);
    add("clock", "CLOCK", "Clock", 0, 1, 0, wClock, false, 0, false); add("tempo", "TEMPO", "Tempo", 25, 320, 120, nullptr, false, 0, true); add("level", "LEVEL", "Level", -48, 48, 0, nullptr, true, 0, true);
    for (int o = 0; o < FzOscs; ++o) for (int s = ZsWave; s <= ZsKeys; ++s) {
      const std::string n = std::to_string(o + 1); section.push_back({keep(std::string(SectionName[s]) + " " + n), int(q.size()), 0});
      for (int k = 0; k < FzCounts[s]; ++k) { const Row &r = Osc[fzFirst(s) + k]; add("o" + n + "." + r.id, "OSCILLATOR " + n + " " + r.name, r.label, r.low, r.high, r.number == 1 ? int(o == 0) : r.def, r.words, r.mid, r.roam, r.cc); }
    }
  }
};
const Table &T() { static const Table t; return t; }
const VaultParam &P(int k) { return T().q[size_t(k)]; }
int W(const float *v, int k) { return fzWhole(k, v[k]); }
int X(const float *v, int osc, int section, int control) { return W(v, fzAt(osc, section, control)); }
// which oscillator, section and place a control is of (osc -1: PLAY's)
struct Where { int osc, section, control; };
Where whereOf(int k) { if (k < FzPlayControls) return {-1, ZsPlay, k}; const int o = (k - FzPlayControls) / FzOscControls, i = (k - FzPlayControls) % FzOscControls; int s = ZsKeys; while (i < fzFirst(s)) --s; return {o, s, i - fzFirst(s)}; }
#include "vault_fizmo_moves.inc"
#include "vault_fizmo_read.inc"
} // namespace
int fzNumber(int k) { return k < FzPlayControls ? -1 : Osc[(k - FzPlayControls) % FzOscControls].number; }
int fzLeast(int k) { return T().span[size_t(k)].low; }
int fzWhole(int k, float v) { const auto &p = P(k); const auto s = T().span[size_t(k)]; if (p.steps) return s.low + vaultPlace(p, v); return s.low + int(std::lround(std::clamp(v, 0.f, 1.f) * float(s.high - s.low))); }
float fzFrom(int k, int x) { const auto &p = P(k); const auto s = T().span[size_t(k)]; x = std::clamp(x, int(s.low), int(s.high)) - s.low; return p.steps ? vaultAt(p, x) : float(x) / float(s.high - s.low); }
bool fzOn(const float *v, int o) { return X(v, o, ZsWave, ZwOn) && X(v, o, ZsWave, ZwVolume) > -72; }
const char *fzWaveName(int w) { return wWave[std::clamp(w, 0, FzWaves - 1)]; }
const FzEffect &fzEffect(int e) { return Effects[std::clamp(e, 0, FzEffects - 1)]; }
int fzSettings(int e) { int n = fzEffect(e).variations + 1; for (int p = 0; p < FzPresets; ++p) n += EffectOf[p] == e; return n; }
int fzSettingPreset(int e, int s) { s = std::min(s, fzSettings(e) - 1) - fzEffect(e).variations - 1; if (s < 0) return -1; for (int p = 0; p < FzPresets; ++p) if (EffectOf[p] == e && s-- == 0) return p; return -1; }
int fzEffectOf(int p) { return std::abs(int(EffectOf[std::clamp(p, 0, FzPresets - 1)])); }
int fzSettingOf(int p) { const int e = EffectOf[p]; if (e < 0) return -1; int n = fzEffect(e).variations + 1; for (int i = 0; i < p; ++i) n += EffectOf[i] == e; return n; }
float fzSeconds(int t) { return t <= 0 ? .02f : .0515f * std::exp2(float(t) / 10); }
const std::vector<std::string> &fizmoRecipeFaults() { return faults; }
const VaultPhrase &vaultFizmoPhrase(int r) { return PhraseTable[Recipes[std::clamp(r, 0, Count - 1)].phrase]; }
const VaultMachine &vaultFizmo() {
  static const VaultMachine m = [] {
    static std::vector<VaultRecipe> r; for (auto &q : Recipes) r.push_back({q.name, q.family, "", q.phrase}); const auto &t = T();
    VaultMachine k; k.name = "FIZMO"; k.maker = "ENSONIQ"; k.years = "1998"; k.voices = "48 VOICES"; k.param = t.q.data(); k.params = int(t.q.size()); k.section = t.section.data(); k.sections = int(t.section.size()); k.recipe = r.data(); k.recipes = Count; k.start = ZpF; k.read = read; k.text = text; k.sway = sway; k.scopes = scopes; k.cross = cross; k.idle = idle; k.fixed = fixed; k.place = fzPlace; k.row = fzRow; k.press = fzPress; k.modulate = modulate; k.reach = 10; k.rise = rise;
    return k;
  }();
  return m;
}
} // namespace amalthea
