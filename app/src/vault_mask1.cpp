// SPDX-License-Identifier: GPL-3.0-or-later
// MASK1's table, every control in the instrument's own whole numbers; how the hand goes over it; what of a patch is heard; how the draws and the SEQUENCER
// may move it; how its recipes are written (docs/MASK1.md). Sound: vault_mask1_dsp.cpp; panel: vault_mask1_ui.cpp.
#include "vault_mask1.hpp"
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <initializer_list>
namespace amalthea {
namespace {
const char *const wLoop[] = {"ONCE", "AGAIN", "BOTH WAYS"}, *const wOnOff[] = {"OFF", "ON"}, *const wFilter[] = {"LOW", "HIGH", "BAND", "NOTCH"}, *const wWave[] = {"SINE", "SQUARE", "CLIMB", "FALL", "SAWS", "STEP", "HALF SINE", "RANDOM"}, *const wEffect[] = {"CHORUS", "DISTORTION", "BITS", "RING"}, *const wVelocity[] = {"CUTOFF", "FILTER ENV", "VOLUME", "MASKS", "PITCH ENV", "ATTACK"};
const char *const wExtra[] = {"OFF", "AS FILTER", "LOW 1", "LOW 2", "LOW 3", "LOW 4", "LOW 5", "LOW 6", "LOW 7", "HIGH 1", "HIGH 2", "HIGH 3", "HIGH 4", "HIGH 5", "HIGH 6", "HIGH 7"};
const char *const wTo[] = {"PITCH", "VOLUME", "FILTER", "MASKS", "PAN", "PITCH 1", "VOLUME 1", "MASK 1", "PITCH 2", "VOLUME 2", "MASK 2", "NOISE RATE", "NOISE", "EFFECT", "DIRT KIND", "DIRT MIX"};
const char *const wHand[] = {"FILTER", "LFO 1 DEPTH", "LFO 1 SPEED", "LFO 2 DEPTH", "LFO 2 SPEED", "VOLUME", "MASKS", "PITCH", "VOLUME 1", "MASK 1", "VOLUME 2", "MASK 2", "NOISE RATE", "NOISE", "SEND", "DIRT MIX"};
constexpr uint32_t Hue[] = {0xf2f3f4, 0xe8a24c, 0x9cc4e4, 0xd8685c};
struct Table {
  std::deque<std::string> text; std::vector<VaultParam> q; std::vector<VaultSection> section; std::vector<int> lo, hi; int cc = 0;
  const char *keep(const std::string &s) { text.push_back(s); return text.back().c_str(); }
  VaultParam &add(const std::string &id, const std::string &name, const char *label, int least, int most, int def, float roam, bool numbered = true) {
    static constexpr int free[] = {74, 71, 73, 75, 72, 5, 8, 9, 10, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 33, 34, 35, 36, 37, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 68, 69, 70, 76, 77, 79, 80, 81, 82, 83, 85, 86, 87, 89, 90};
    VaultParam p; p.id = keep(id); p.name = keep(name); p.label = label; p.section = uint8_t(section.size() - 1); p.control = VcKnob; p.def = float(def - least) / float(most - least); p.roam = roam; p.colour = section.size() < 3 ? Hue[section.size() - 1] : 0xe8e6e0; p.notches = uint16_t(most - least); p.cc = numbered && cc < int(sizeof free / sizeof *free) ? int16_t(free[cc++]) : int16_t(-1); lo.push_back(least); hi.push_back(most); q.push_back(p); ++section.back().count; return q.back();
  }
  VaultParam &both(const std::string &id, const std::string &name, const char *label, int most, int def, float roam, bool numbered = true) { auto &p = add(id, name, label, -most, most, def, roam, numbered); p.unit = VuBipolar; return p; }
  VaultParam &pick(const std::string &id, const std::string &name, const char *label, const char *const *words, int n, int def, float roam, bool numbered = true) { auto &p = add(id, name, label, 0, n - 1, def, roam, numbered); p.control = VcSwitch; p.steps = uint8_t(n); p.notches = 0; p.unit = VuWords; p.words = words; p.def = (float(def) + .5f) / float(n); return p; }
  void open(const char *n) { section.push_back({n, int(q.size()), 0}); }
  Table() {
    for (int n = 0; n < 2; ++n) { const std::string i = n ? "b." : "a.", w = n ? "OSC 2 " : "OSC 1 "; open(n ? "OSCILLATOR 2" : "OSCILLATOR 1"); add(i + "mask", w + "MASK", "MASK", 0, 511, n ? 31 : 7, 1); both(i + "lvl", w + "LEVEL", "LEVEL", 63, n ? 0 : 40, .3f); both(i + "semi", w + "SEMITONES", "SEMIS", 60, n ? 0 : -24, .1f).unit = VuSemis; both(i + "fine", w + "FINE", "FINE", 30, 0, .2f).unit = VuCents; both(i + "from", w + "MASK SETS OUT", "SETS OUT", 127, 0, .6f); add(i + "walk", w + "MASK WALK", "WALK", 0, 32, 10, .6f); pick(i + "loop", w + "MASK LOOP", "LOOP", wLoop, 3, 0, .4f, false); }
    open("FILTER"); pick("kind", "FILTER", "FILTER", wFilter, 4, 0, .2f); add("cut", "CUTOFF", "CUTOFF", 0, 115, 110, .5f).unit = VuHz; add("res", "RESONANCE", "RESONANCE", 0, 30, 6, .5f); add("track", "KEYS TO FILTER", "KEYS", 0, 20, 0, .2f); pick("extra", "EXTRA FILTER", "EXTRA", wExtra, 16, 0, .3f); both("fenv", "ENVELOPE TO FILTER", "ENVELOPE", 63, 0, .5f); both("noise", "NOISE LEVEL", "NOISE", 63, 0, .3f); add("nrate", "NOISE EVERY SO MANY FRAMES", "NOISE EVERY", 1, 127, 1, .5f); add("nkeys", "KEYS TO NOISE", "NOISE KEYS", 0, 20, 0, .3f);
    open("ENVELOPES"); for (int n = 0; n < 4; ++n) { static const char *const id[] = {"a.", "b.", "f.", "n."}, *const name[] = {"OSC 1 ", "OSC 2 ", "FILTER ", "NOISE "}; const std::string i = id[n], w = name[n]; add(i + "att", w + "ATTACK", "ATTACK", 0, 15, 0, .4f).unit = VuSeconds; add(i + "dec", w + "DECAY", "DECAY", 0, 15, 8, .5f).unit = VuSeconds; add(i + "sus", w + "SUSTAIN", "SUSTAIN", 0, 15, 13, .4f); add(i + "rel", w + "RELEASE", "RELEASE", 0, 15, 5, .4f).unit = VuSeconds; pick(i + "again", w + "ENVELOPE AGAIN", "AGAIN", wOnOff, 2, 0, .15f, false); }
    open("LFOS"); for (int n = 0; n < 2; ++n) { const std::string i = n ? "m." : "l.", w = n ? "LFO 2 " : "LFO 1 "; add(i + "speed", w + "SPEED", "SPEED", 0, 15, n ? 3 : 10, .6f).unit = VuHz; pick(i + "wave", w + "WAVE", "WAVE", wWave, M1Waves, 0, .4f, false); add(i + "depth", w + "DEPTH", "DEPTH", 0, 15, 0, .5f); pick(i + "to", w + "TO", "TO", wTo, 16, n ? int(MtFilter) : int(MtMask), 0, false); add(i + "delay", w + "DELAY", "DELAY", 0, 15, 0, .3f, false).unit = VuSeconds; add(i + "fade", w + "DIES AWAY", "DIES AWAY", 0, 15, 0, .2f, false).unit = VuSeconds; }
    both("pfrom", "PITCH SETS OUT", "PITCH FROM", 48, 0, 0, false); add("ptime", "PITCH ENVELOPE SPEED", "PITCH SPEED", 0, 40, 20, 0, false); both("pto", "PITCH ONCE LET GO", "LET GO", 48, 0, 0, false);
    open("EFFECTS"); pick("fx", "EFFECT", "EFFECT", wEffect, 4, 0, .3f); add("fxset", "EFFECT SETTING", "SETTING", 1, 16, 3, .7f); add("send", "SEND", "SEND", 0, 20, 0, .5f); add("drive", "DRIVE", "DRIVE", 1, 31, 20, .4f); add("dirt", "DIRT KIND", "DIRT", 1, 16, 4, .7f); add("dmix", "DIRT MIX", "DIRT MIX", 0, 20, 0, .3f);
    open("HAND"); pick("velto", "VELOCITY TO", "VELOCITY TO", wVelocity, 6, int(MvVolume), 0, false); add("vel", "VELOCITY", "VELOCITY", 0, 15, 8, 0); pick("wheto", "WHEEL TO", "WHEEL TO", wHand, 16, 0, 0, false); add("whe", "WHEEL", "WHEEL", 0, 15, 11, 0); pick("touto", "TOUCH TO", "TOUCH TO", wHand, 16, 0, 0, false); add("tou", "TOUCH", "TOUCH", 0, 15, 9, 0); add("krate", "KEYS TO ENVELOPES", "KEYS", 0, 15, 2, .1f, false); add("spread", "SPREAD", "SPREAD", 0, 15, 4, .2f, false); add("voices", "VOICES", "VOICES", 1, M1Voices, M1Voices, 0, false); both("tune", "TUNE", "TUNE", 12, 0, 0, false).unit = VuSemis; { auto &p = add("volume", "VOLUME", "VOLUME", 0, 100, 70, 0, false); p.notches = 0; p.cc = 78; }
  }
};
const Table &T() { static const Table t; return t; }
const VaultParam &P(int k) { return T().q[size_t(k)]; }
int N(const float *v, int k) { return mkNative(k, v[k]); }
int sectionOf(int k) { return P(k).section; }
// ---- the hand: the panel's order, FUNC + UP / DOWN by where it stands; ENTER on a control of OSC 1 or LFO 1, the same one of 2
void placed(int k, float &x, float &y) {
  const int s = sectionOf(k), i = k - T().section[size_t(s)].first; const auto row = [&](int n, int at, float top) { x = 12 + (float(at) + .5f) * 1000.f / float(n); y = top; };
  switch (s) {
    case MkInOne: case MkInTwo: row(7, i, 612); break; case MkInFilter: if (i < 5) row(5, i, 462); else row(4, i - 5, 626); break; case MkInEnvs: x = 404 + float(i % MkEnvKeys) * 136; y = 134 + float(i / MkEnvKeys) * 162; break;
    case MkInLfos: if (i < 12) { x = 456 + float(i % 3) * 224; y = 112 + float(i / 6) * 228 + float(i % 6 / 3) * 108; } else { x = 456 + float(i - 12) * 224; y = 616; } break; case MkInEffects: row(6, i, 600); break; default: if (i < 6) { x = 179 + float(i / 2) * 333; y = 148 + float(i % 2) * 190; } else row(5, i - 6, 596);
  }
}
int press(int k) { if (k < 2 * MkOscKeys) return (k + MkOscKeys) % (2 * MkOscKeys); if (k >= MkLfos && k < MkPitchFrom) return MkLfos + (k - MkLfos + MkLfoKeys) % (2 * MkLfoKeys); if (k >= MkEnvs && k < MkLfos) return MkEnvs + (k - MkEnvs + MkEnvKeys) % (4 * MkEnvKeys); return k; }

// ---- what is heard
bool sounds(const float *v, int n) { return N(v, mkOsc(n, MkLevel)) != 0; }
bool noisy(const float *v) { return N(v, MkNoise) != 0; }
int handTo(const float *v, int k) { return MkHandTo[std::clamp(N(v, k), 0, 15)]; }
bool handed(const float *v, int target) { return (N(v, MkWheel) && handTo(v, MkWheelTo) == target) || (N(v, MkTouch) && handTo(v, MkTouchTo) == target); }
bool moving(const float *v, int n) { return N(v, mkLfo(n, MkDepth)) || handed(v, n ? MtLfo2 : MtLfo1); }
bool led(const float *v, int target) { for (int n = 0; n < 2; ++n) if (moving(v, n) && N(v, mkLfo(n, MkTo)) == target) return true; return handed(v, target); }
bool sent(const float *v) { return N(v, MkSend) || led(v, MtSend); }
bool dirty(const float *v) { return N(v, MkDirtMix) || led(v, MtDirt); }
bool reaches(const float *v, int target) {   // something is there for it to move
  switch (target) { case MtPitch1: case MtVolume1: case MtMask1: return sounds(v, 0); case MtPitch2: case MtVolume2: case MtMask2: return sounds(v, 1); case MtNoiseRate: case MtNoise: return noisy(v); case MtEffect: return sent(v); case MtDirtKind: return dirty(v); case MtMask: case MtPitch: return sounds(v, 0) || sounds(v, 1); case MtLfo1: case MtLfo2: return true; case MtRate1: return N(v, mkLfo(0, MkDepth)); case MtRate2: return N(v, mkLfo(1, MkDepth)); default: return true; }
}
bool idle(const float *v, int k) {
  if (k == MkVolume || k == MkVoices) return true;
  if (k < MkFilter) { const int n = k / MkOscKeys, i = k % MkOscKeys; return i != MkLevel && (!sounds(v, n) || (i > MkStart && !N(v, mkOsc(n, MkStart)))); }
  if (k >= MkEnvs && k < MkLfos) { const int n = (k - MkEnvs) / MkEnvKeys; return n < 2 ? !sounds(v, n) : n == 2 ? !N(v, MkFilterEnv) : !noisy(v); }
  if (k >= MkLfos && k < MkPitchFrom) { const int n = (k - MkLfos) / MkLfoKeys, i = (k - MkLfos) % MkLfoKeys; if (!reaches(v, N(v, mkLfo(n, MkTo)))) return i != MkTo; return i != MkDepth && !moving(v, n); }
  switch (k) {
    case MkNoiseRate: case MkNoiseKeys: return !noisy(v); case MkPitchTime: return !N(v, MkPitchFrom) && !N(v, MkPitchTo); case MkEffect: case MkSetting: return !sent(v); case MkDirt: return !dirty(v); case MkDrive: return !dirty(v) && !(sent(v) && (N(v, MkEffect) == MeCrush || N(v, MkEffect) == MeBits));
    case MkWheelTo: return !N(v, MkWheel); case MkTouchTo: return !N(v, MkTouch); case MkWheel: return !reaches(v, handTo(v, MkWheelTo)); case MkTouch: return !reaches(v, handTo(v, MkTouchTo)); case MkVelocity: return N(v, MkVelocityTo) == MvFilterEnv ? !N(v, MkFilterEnv) : N(v, MkVelocityTo) == MvPitch ? !N(v, MkPitchFrom) : false; default: return false;
  }
}
bool fixed(const float *, int k) { return k == MkTune || (k < MkFilter && (k % MkOscKeys == MkMask || k % MkOscKeys == MkSemis || k % MkOscKeys == MkFine)) || (k >= MkPitchFrom && k <= MkPitchTo); }
VaultSway sway(int k) {
  if (k < MkFilter) switch (k % MkOscKeys) { case MkMask: return {2.4f, .05f}; case MkLevel: return {.7f, .12f}; case MkStart: return {1, .15f}; case MkWalk: return {.6f, .15f}; default: return {}; }
  if (k >= MkEnvs && k < MkLfos) switch ((k - MkEnvs) % MkEnvKeys) { case MkDecay: return {.5f, .14f}; case MkSustain: return {.4f, .2f}; case MkRelease: return {.3f, .14f}; default: return {}; }
  if (k >= MkLfos && k < MkPitchFrom) switch ((k - MkLfos) % MkLfoKeys) { case MkSpeed: return {.6f, .2f}; case MkDepth: return {.7f, .2f}; default: return {}; }
  switch (k) { case MkCutoff: return {1.8f, .16f}; case MkResonance: return {1, .25f}; case MkFilterEnv: return {.7f, .14f}; case MkNoise: return {.5f, .1f}; case MkNoiseRate: return {.7f, .2f}; case MkSetting: return {.5f, .25f}; case MkSend: return {.6f, .3f}; case MkDrive: return {.5f, .25f}; case MkDirtMix: return {.5f, .25f}; case MkSpread: return {.3f, .3f}; default: return {}; }
}
bool sings(const float *v, int k) { for (int n = 0; n < 2; ++n) if (k == mkLfo(n, MkDepth) || k == mkLfo(n, MkSpeed)) { const int t = N(v, mkLfo(n, MkTo)); return t == MtPitch || t == MtPitch1 || t == MtPitch2; } return false; }   // (an LFO on a pitch: no draw deepens it)
VaultSway modulate(const float *v, int k) {
  if (k == VaultSeqTouch) return N(v, MkTouch) && !idle(v, MkTouch) ? VaultSway{1, .5f} : VaultSway{}; if (P(k).steps || idle(v, k) || sings(v, k)) return {}; if (k < MkFilter && k % MkOscKeys == MkLevel && !sounds(v, k / MkOscKeys)) return {}; if (k < MkFilter && k % MkOscKeys == MkStart && !N(v, k)) return {};
  for (int q : {int(MkNoise), int(MkFilterEnv), int(MkSend), int(MkDirtMix), mkLfo(0, MkDepth), mkLfo(1, MkDepth)}) if (k == q && !N(v, q)) return {}; return sway(k);
}

// ---- the recipes (vault_mask1_recipes.inc). Statements between commas, each an id and the instrument's own number, or a word: "a.mask 47, kind BAND".
// Shorthand: "A 47 40 +0 2" is oscillator 1: mask, level, semitones from the note (its mask's octave is reckoned with), fine; "A walk 64 9 BOTH WAYS"; "E a 0 8 13 5" an envelope;
// "L 10 SINE 6 MASKS" LFO 1, "M ..." LFO 2; "fx RING 5 12"; "dirt 4 10"
struct MkRecipe { const char *name, *family, *text; uint8_t phrase; };
enum : uint8_t { PhBass, PhLead, PhSeq, PhHit, PhDrone, PhKeys, PhArp, PhSlow, PhSparse, PhChord, Phrases };
#include "vault_mask1_recipes.inc"
constexpr int Count = int(sizeof Recipes / sizeof *Recipes);
#include "vault_mask1_loudness.inc"
std::vector<std::string> faults;
bool same(const std::string &a, const char *b) { size_t i = 0; while (i < a.size() && b[i] && std::tolower(static_cast<unsigned char>(a[i])) == std::tolower(static_cast<unsigned char>(b[i]))) ++i; return i == a.size() && !b[i]; }
std::vector<std::string> split(const std::string &s, char by) { std::vector<std::string> o; size_t i = 0; while (i <= s.size()) { const size_t e = std::min(s.find(by, i), s.size()); if (e > i) o.push_back(s.substr(i, e - i)); i = e + 1; } return o; }
using Fault = std::function<void(const std::string &)>;
void put(float *v, int k, const std::string &s, const Fault &fault) {
  if (P(k).steps) for (int q = 0; q < P(k).steps; ++q) if (same(s, P(k).words[q])) { v[k] = mkFrom(k, q); return; } char *e = nullptr; const long x = std::strtol(s.c_str(), &e, 10); if (P(k).steps || e == s.c_str() || *e || x < T().lo[size_t(k)] || x > T().hi[size_t(k)]) { fault(std::string(P(k).id) + " cannot be " + s); return; } v[k] = mkFrom(k, int(x));
}
void statement(float *v, const std::string &text, const Fault &fault) {
  const auto w = split(text, ' '); if (w.size() < 2) { fault("too little: " + text); return; } const std::string &id = w[0]; const auto rest = [&](size_t from) { std::string s; for (size_t i = from; i < w.size(); ++i) s += (i > from ? " " : "") + w[i]; return s; };
  if (id == "A" || id == "B") { const int n = id == "B"; if (w[1] == "walk") { if (w.size() < 4) { fault("too little: " + text); return; } put(v, mkOsc(n, MkStart), w[2], fault); put(v, mkOsc(n, MkWalk), w[3], fault); if (w.size() > 4) put(v, mkOsc(n, MkLoop), rest(4), fault); return; } if (w.size() < 4) { fault("too little: " + text); return; } put(v, mkOsc(n, MkMask), w[1], fault); put(v, mkOsc(n, MkLevel), w[2], fault); put(v, mkOsc(n, MkSemis), std::to_string(std::atoi(w[3].c_str()) - 12 * mkOctave(std::atoi(w[1].c_str()))), fault); if (w.size() > 4) put(v, mkOsc(n, MkFine), w[4], fault); return; }
  if (id == "E") { if (w.size() < 6) { fault("too little: " + text); return; } for (char c : w[1]) { const int n = c == 'a' ? 0 : c == 'b' ? 1 : c == 'f' ? 2 : 3; for (int i = 0; i < 4; ++i) put(v, mkEnv(n, i), w[size_t(2 + i)], fault); if (w.size() > 6) v[mkEnv(n, MkAgain)] = mkFrom(mkEnv(n, MkAgain), 1); } return; }
  if (id == "L" || id == "M") { const int n = id == "M"; const std::string all = rest(2); for (int q = 0; q < M1Waves; ++q) { const std::string name = wWave[q]; if (all.compare(0, name.size() + 1, name + " ") == 0) { put(v, mkLfo(n, MkSpeed), w[1], fault); v[mkLfo(n, MkWave)] = mkFrom(mkLfo(n, MkWave), q); const auto more = split(all.substr(name.size() + 1), ' '); if (more.size() < 2) break; put(v, mkLfo(n, MkDepth), more[0], fault); put(v, mkLfo(n, MkTo), all.substr(name.size() + 2 + more[0].size()), fault); return; } } fault("no LFO: " + text); return; }
  if (id == "fx" && w.size() > 3) { put(v, MkEffect, w[1], fault); put(v, MkSetting, w[2], fault); put(v, MkSend, w[3], fault); return; } if (id == "dirt" && w.size() > 2) { put(v, MkDirt, w[1], fault); put(v, MkDirtMix, w[2], fault); return; }
  for (int k = 0; k < Mask1Params; ++k) if (id == P(k).id) { put(v, k, rest(1), fault); return; } fault("no " + text);
}
void read(int n, float *v) {
  const auto &r = Recipes[n]; v[MkVolume] = n < int(sizeof Mask1Loudness) ? float(Mask1Loudness[n]) * .01f : .7f; const Fault fault = [&](const std::string &s) { faults.push_back(std::string(r.name) + ": " + s); }; for (const auto &text : split(r.text, ',')) { size_t i = 0; while (i < text.size() && text[i] == ' ') ++i; statement(v, text.substr(i), fault); } if (!sounds(v, 0) && !sounds(v, 1) && !noisy(v)) fault("silent");
}
// ---- what a recipe is heard with when PLAY is on: sixteenths, in C
const VaultPhraseNote nBass[] = {{0,3,36,116,0},{4,1,36,74,0},{6,2,48,102,0},{9,2,39,94,0},{12,3,41,110,0},{16,2,36,118,0},{19,1,46,82,0},{21,2,43,104,0},{25,1,36,78,0},{26,2,51,98,0},{29,2,34,112,0}};
const VaultPhraseNote nLead[] = {{0,6,63,100,20},{7,3,60,82,0},{11,5,67,106,30},{18,2,65,86,0},{21,8,70,98,60},{31,3,58,90,0},{35,7,63,104,40},{44,2,72,80,0},{47,5,68,100,0},{54,8,65,94,70}};
const VaultPhraseNote nSeq[] = {{0,1,48,116,0},{1,1,60,78,0},{3,1,55,102,0},{4,1,51,88,0},{6,1,63,110,0},{8,1,46,112,0},{9,1,58,80,0},{11,1,65,98,0},{13,1,53,90,0},{14,1,48,106,0},{16,1,60,114,0},{18,1,43,100,0},{19,1,67,84,0},{21,1,55,104,0},{23,1,50,92,0},{24,1,62,108,0},{26,1,46,96,0},{27,1,70,82,0},{29,1,58,102,0},{31,1,53,88,0}};
const VaultPhraseNote nHit[] = {{0,1,41,120,0},{3,1,53,82,0},{4,1,48,104,0},{6,1,65,92,0},{8,1,36,116,0},{11,1,60,86,0},{13,1,50,108,0},{14,1,72,74,0},{16,1,43,118,0},{19,1,57,98,0},{22,1,46,106,0},{23,1,69,80,0},{25,1,38,114,0},{28,1,62,94,0},{30,1,55,84,0}};
const VaultPhraseNote nDrone[] = {{0,80,38,96,30},{16,70,45,76,50},{84,68,41,92,60},{100,48,53,68,40}};
const VaultPhraseNote nKeys[] = {{0,4,60,104,0},{1,4,67,84,0},{6,3,63,96,0},{10,5,55,106,0},{14,3,70,88,0},{18,6,62,110,0},{19,5,58,78,0},{25,3,65,98,0},{30,4,74,86,0},{32,8,53,108,0},{34,4,68,90,0},{41,3,60,102,0},{45,4,57,82,0},{49,6,64,106,0},{52,8,48,112,0},{56,4,72,84,0}};
const VaultPhraseNote nArp[] = {{0,1,53,108,0},{1,1,60,84,0},{2,1,68,100,0},{4,1,75,90,0},{5,1,56,104,0},{7,1,63,80,0},{8,1,70,106,0},{10,1,48,112,0},{11,1,65,86,0},{13,1,72,98,0},{15,1,58,92,0},{16,1,51,110,0},{18,1,67,82,0},{19,1,74,102,0},{21,1,60,96,0},{22,1,55,108,0},{24,1,70,84,0},{25,1,79,94,0},{27,1,63,104,0},{29,1,46,110,0},{30,1,58,88,0}};
const VaultPhraseNote nSlow[] = {{0,24,55,94,40},{26,26,62,82,60},{54,28,48,100,80},{84,18,67,80,30},{104,22,53,92,70}};
const VaultPhraseNote nSparse[] = {{0,6,43,114,0},{11,3,67,84,0},{22,7,55,104,20},{35,2,74,80,0},{41,9,38,112,40},{58,4,60,96,0},{69,3,70,86,0},{79,9,46,110,30}};
const VaultPhraseNote nChord[] = {{0,29,41,92,30},{0,29,56,82,30},{1,28,63,78,30},{2,27,72,74,30},{32,29,39,94,50},{32,29,58,80,50},{34,27,65,76,50},{64,29,46,92,60},{64,29,61,82,60},{65,28,68,78,60},{67,26,70,72,60},{96,29,43,90,40},{96,29,55,84,40},{98,27,62,78,40}};
#define PH(n, l) {n, int(sizeof n / sizeof *n), l}
const VaultPhrase PhraseTable[Phrases] = {PH(nBass, 32), PH(nLead, 64), PH(nSeq, 32), PH(nHit, 32), PH(nDrone, 160), PH(nKeys, 64), PH(nArp, 32), PH(nSlow, 128), PH(nSparse, 96), PH(nChord, 128)};
#undef PH
uint32_t scopes(int r) {
  const auto b = [](std::initializer_list<int> l) { uint32_t m = 0; for (int k : l) m |= 1u << k; return m; };
  switch (Recipes[std::clamp(r, 0, Count - 1)].phrase) { case PhBass: return b({VqBass, VqOstinato}); case PhLead: return b({VqLead, VqOstinato}); case PhSeq: return b({VqOstinato, VqBass, VqArp}); case PhHit: return b({VqPercussion, VqOstinato}); case PhArp: return b({VqArp, VqOstinato, VqLead}); case PhSlow: return b({VqLead, VqDrone}); case PhKeys: return b({VqLead, VqArp, VqHands}); case PhSparse: return b({VqPercussion, VqLead}); case PhChord: return b({VqChords, VqHands, VqDrone}); default: return b({VqDrone}); }
}
// ---- the draws. A new mask keeps the note: what octave its wave has is taken from SEMITONES
int any(const VaultParents &p, int n) { return std::min(n - 1, int(p.chance() * float(n))); }
int heard(const float *v, int n) { return N(v, mkOsc(n, MkSemis)) + 12 * mkOctave(N(v, mkOsc(n, MkMask))); }
bool fits(int mask, int semis) { return std::abs(semis - 12 * mkOctave(mask)) <= 60; }
void masked(float *v, int n, int mask, int semis) { v[mkOsc(n, MkMask)] = mkFrom(mkOsc(n, MkMask), mask); v[mkOsc(n, MkSemis)] = mkFrom(mkOsc(n, MkSemis), std::clamp(semis - 12 * mkOctave(mask), -60, 60)); }
void newMask(float *v, int n, const VaultParents &p) { const int semis = heard(v, n), was = N(v, mkOsc(n, MkMask)); for (int t = 0; t < 40; ++t) { const int m = 2 + any(p, 510); if (m != was && mkPower(m) > .06f && mkOctave(m) > -5 && fits(m, semis)) { masked(v, n, m, semis); return; } } }
void newWalk(float *v, int n, const VaultParents &p) { const int far = (p.chance() < .5f ? -1 : 1) * (4 + int(110 * p.chance() * p.chance())); v[mkOsc(n, MkStart)] = mkFrom(mkOsc(n, MkStart), far); v[mkOsc(n, MkWalk)] = mkFrom(mkOsc(n, MkWalk), 3 + any(p, 18)); v[mkOsc(n, MkLoop)] = mkFrom(mkOsc(n, MkLoop), any(p, 3)); }
void oscOver(float *v, int n, const float *o, int from) { const int semis = heard(v, n); for (int k : {int(MkStart), int(MkWalk), int(MkLoop)}) v[mkOsc(n, k)] = o[mkOsc(from, k)]; const int m = N(o, mkOsc(from, MkMask)); if (fits(m, semis)) masked(v, n, m, semis); }
int there(const float *o) { return sounds(o, 0) ? 0 : 1; }
bool redraw(float *v, int d, const VaultParents &p) {
  if (d == MkInOne || d == MkInTwo) { if (!sounds(v, d)) v[mkOsc(d, MkLevel)] = mkFrom(mkOsc(d, MkLevel), 20 + any(p, 26)); newMask(v, d, p); if (p.chance() < .55f) newWalk(v, d, p); else v[mkOsc(d, MkStart)] = mkFrom(mkOsc(d, MkStart), 0); return true; }
  if (d == MkInLfos) { for (int n = 0; n < 2; ++n) { const auto set = [&](int k, int x) { v[mkLfo(n, k)] = mkFrom(mkLfo(n, k), x); }; static constexpr int to[] = {MtFilter, MtMask, MtMask1, MtMask2, MtVolume1, MtVolume2, MtPan, MtFilter, MtMask}; int t = to[any(p, 9)]; for (int q = 0; q < 6 && !reaches(v, t); ++q) t = to[any(p, 9)]; set(MkTo, t); set(MkWave, any(p, M1Waves)); set(MkSpeed, 1 + any(p, 15)); set(MkDepth, 6 + any(p, 9)); set(MkDelay, p.chance() < .3f ? any(p, 12) : 0); set(MkFade, p.chance() < .15f ? 3 + any(p, 12) : 0); } return true; }
  return false;
}
// X held on one control: a mask keeps its note, an LFO never goes to a pitch, nor deep into one
bool redrawOne(float *v, int k, const VaultParents &p) {
  for (int n = 0; n < 2; ++n) { if (k == mkOsc(n, MkMask)) { newMask(v, n, p); return true; } if (k == mkLfo(n, MkTo)) { static constexpr int to[] = {MtFilter, MtMask, MtMask1, MtMask2, MtVolume1, MtVolume2, MtPan, MtNoiseRate, MtNoise, MtEffect, MtDirt, MtDirtKind}; int t = to[any(p, 12)]; for (int q = 0; q < 20 && (!reaches(v, t) || t == N(v, k)); ++q) t = to[any(p, 12)]; v[k] = mkFrom(k, t); return true; } if (k == mkLfo(n, MkDepth) && sings(v, k)) { v[k] = mkFrom(k, 1 + any(p, 3)); return true; } }
  return false;
}
void cross(float *v, const VaultParents &p) {
  const auto whole = [&](int d, const float *o) { const auto &s = T().section[size_t(d)]; for (int k = s.first; k < s.first + s.count; ++k) if (P(k).roam > 0) v[k] = o[k]; };
  for (int n = 0; n < 2; ++n) if (sounds(v, n)) { const float x = p.chance(); if (x < .4f) newMask(v, n, p); else if (x < .7f) { const float *o = p.other(p.chance() < .5f); oscOver(v, n, o, sounds(o, 1) && p.chance() < .5f ? 1 : there(o)); } if (p.chance() < .2f) newWalk(v, n, p); }
  if (p.chance() < .3f && !sounds(v, 1) && sounds(v, 0)) { const float *o = p.other(true); v[mkOsc(1, MkLevel)] = mkFrom(mkOsc(1, MkLevel), 16 + any(p, 24)); masked(v, 1, 31, heard(v, 0)); v[mkOsc(1, MkFine)] = mkFrom(mkOsc(1, MkFine), any(p, 7) - 3); oscOver(v, 1, o, there(o)); for (int k = 0; k < MkEnvKeys; ++k) v[mkEnv(1, k)] = v[mkEnv(0, k)]; }
  if (p.chance() < .35f) { const float *o = p.other(true); for (int k : {int(MkFilter), int(MkCutoff), int(MkResonance), int(MkTrack), int(MkExtra), int(MkFilterEnv)}) v[k] = o[k]; for (int k = 0; k < MkEnvKeys; ++k) v[mkEnv(2, k)] = o[mkEnv(2, k)]; }
  if (p.chance() < .5f) { if (p.chance() < .5f) redraw(v, MkInLfos, p); else { const float *o = p.other(p.chance() < .5f); std::copy(o + MkLfos, o + MkPitchFrom, v + MkLfos); }; } if (p.chance() < .45f) whole(MkInEffects, p.other(p.chance() < .5f));
}
bool fine(const float *v) {   // it sounds, the filter lets it through, and no LFO makes a siren of it
  for (int n = 0; n < 2; ++n) if (const int t = N(v, mkLfo(n, MkTo)), d = N(v, mkLfo(n, MkDepth)); (t == MtPitch || t == MtPitch1 || t == MtPitch2) && d > 3) return false;
  float sum = noisy(v) ? .25f * std::fabs(float(N(v, MkNoise))) / 40 : 0; for (int n = 0; n < 2; ++n) sum += std::fabs(float(N(v, mkOsc(n, MkLevel)))) / 40 * std::sqrt(mkPower(N(v, mkOsc(n, MkMask)))); const int cut = N(v, MkCutoff) + std::max(0, N(v, MkFilterEnv)), kind = N(v, MkFilter); return sum > .15f && (kind == MfLow ? cut > 22 : kind == MfHigh ? N(v, MkCutoff) < 84 : true);
}
float rise(const float *v) { float t = 99; for (int n = 0; n < 2; ++n) if (sounds(v, n)) t = std::min(t, mkAttackMs(N(v, mkEnv(n, MkAttack))) * .0007f); if (noisy(v)) t = std::min(t, mkAttackMs(N(v, mkEnv(3, MkAttack))) * .0007f); return t > .08f && t < 90 ? t : 0; }
std::string number(const char *f, double x) { char b[32]; std::snprintf(b, sizeof b, f, x); return b; }
std::string seconds(double s) { return s < 1 ? number("%.0f ms", s * 1000) : number(s < 10 ? "%.2f s" : "%.1f s", s); }
std::string words(const VaultPatch &q, int k) {
  const float *v = q.v.data(); const int x = N(v, k); if (P(k).steps) return ""; if (k == MkVolume) return "";
  if (k < MkFilter) switch (k % MkOscKeys) { case MkMask: return std::to_string(x); case MkSemis: { const int n = heard(v, k / MkOscKeys); return number("%+.0f SEMIS", n); } case MkFine: return number("%+.1f CENTS", 1200 * std::log2(1 + x * .001)); case MkStart: return x ? number("%+.0f", x) : "NONE"; case MkWalk: return number("%.0f / s", std::pow(x * .125, 3) * 593.9 / 16); default: return number("%+.0f", x); }
  if (k >= MkEnvs && k < MkLfos) return (k - MkEnvs) % MkEnvKeys == MkSustain ? number("%.0f%%", 100 * std::array<double, 16>{0, .007, .01, .02, .03, .05, .075, .1, .15, .2, .3, .4, .5, .75, .8, 1}[size_t(x)]) : seconds(mkAttackMs(x) * .001);
  if (k >= MkLfos && k < MkPitchFrom) { const int n = (k - MkLfos) / MkLfoKeys; switch ((k - MkLfos) % MkLfoKeys) { case MkSpeed: { static constexpr double hz[16] = {.148, .297, .445, .594, .89, 1.187, 1.781, 2.375, 2.969, 3.859, 5.048, 6.236, 7.72, 11.877, 20.787, 38.01}, by[8] = {1, .5, .25, .25, 1, 1, 2, 1}; return number("%.2f Hz", hz[x] * by[N(v, mkLfo(n, MkWave))]); } case MkDelay: return x ? seconds(4. * x * x / 593.9) : "NONE"; case MkFade: return x ? seconds(x * x / 593.9) : "NEVER"; default: return std::to_string(x); } }
  switch (k) { case MkCutoff: { const double c = std::pow((x + 12) / 127., 3); return number(c < .17 ? "%.0f Hz" : "%.1f kHz", c < .17 ? std::max(.0015, c) * 38010.2 * 3 / 6.2832 : c * 38.0102 * 3 / 6.2832); } case MkTune: return number("%+.0f SEMIS", x); case MkPitchFrom: case MkPitchTo: return x ? number("%+.0f SEMIS", 12 * std::log2(1 + (x < 0 ? x * .02 : x * x * .01))) : "NONE"; case MkFilterEnv: case MkNoise: return number("%+.0f", x); default: return std::to_string(x); }
}
} // namespace
int mkNative(int k, float x) { const auto &t = T(); if (t.q[size_t(k)].steps) return std::clamp(int(x * float(t.q[size_t(k)].steps)), 0, int(t.q[size_t(k)].steps) - 1); return t.lo[size_t(k)] + int(std::lround(std::clamp(x, 0.f, 1.f) * float(t.hi[size_t(k)] - t.lo[size_t(k)]))); }
float mkFrom(int k, int n) { const auto &t = T(); if (t.q[size_t(k)].steps) return (float(n) + .5f) / float(t.q[size_t(k)].steps); return std::clamp(float(n - t.lo[size_t(k)]) / float(t.hi[size_t(k)] - t.lo[size_t(k)]), 0.f, 1.f); }
float mkPower(int mask) { static const auto all = [] { std::array<float, 512> a{}; for (int m = 0; m < 512; ++m) { double s = 0, q = 0; for (int k = 0; k < 8192; ++k) { const double x = mkSine(k & (m << 4 | 15)); s += x; q += x * x; } a[size_t(m)] = float(q / 8192 - s / 8192 * s / 8192); } return a; }(); return all[size_t(std::clamp(mask, 0, 511))]; }
void mkPatch(const float *v, M1Patch &p) {
  for (int n = 0; n < 2; ++n) { auto &o = p.osc[size_t(n)]; const auto x = [&](int k) { return N(v, mkOsc(n, k)); }; o.mask = x(MkMask); o.semis = x(MkSemis); o.fine = x(MkFine); o.start = x(MkStart); o.time = x(MkWalk); o.loop = x(MkLoop); auto &l = p.lfo[size_t(n)]; const auto y = [&](int k) { return N(v, mkLfo(n, k)); }; l.speed = y(MkSpeed); l.wave = y(MkWave); l.depth = y(MkDepth); l.target = y(MkTo); l.delay = y(MkDelay); l.decay = y(MkFade); }
  const int level[4] = {N(v, mkOsc(0, MkLevel)), N(v, mkOsc(1, MkLevel)), N(v, MkFilterEnv), N(v, MkNoise)}; for (int n = 0; n < 4; ++n) { auto &e = p.env[size_t(n)]; const auto x = [&](int k) { return N(v, mkEnv(n, k)); }; e.attack = x(MkAttack); e.decay = x(MkDecay); e.sustain = x(MkSustain); e.release = x(MkRelease); e.loop = x(MkAgain); e.level = level[n]; }
  p.filter = N(v, MkFilter); p.cutoff = N(v, MkCutoff); p.resonance = N(v, MkResonance); p.track = N(v, MkTrack); p.extra = N(v, MkExtra); p.pitchFrom = N(v, MkPitchFrom); p.pitchTime = N(v, MkPitchTime); p.pitchTo = N(v, MkPitchTo); p.noiseEvery = N(v, MkNoiseRate); p.noiseTrack = N(v, MkNoiseKeys); p.transpose = N(v, MkTune); p.volume = N(v, MkDrive); p.spread = N(v, MkSpread);
  p.velocity = N(v, MkVelocityTo); p.velocityBy = N(v, MkVelocity); p.keyRate = N(v, MkKeyRate); p.effect = 16 * N(v, MkEffect) + N(v, MkSetting) - 1; p.send = N(v, MkSend); p.dirt = 31 + N(v, MkDirt); p.dirtMix = N(v, MkDirtMix); p.wheel = handTo(v, MkWheelTo); p.wheelBy = N(v, MkWheel); p.touch = handTo(v, MkTouchTo); p.touchBy = N(v, MkTouch);
}
bool mask1There() { return true; }
const std::vector<std::string> &mask1RecipeFaults() { return faults; }
const VaultPhrase &vaultMask1Phrase(int r) { return PhraseTable[Recipes[std::clamp(r, 0, Count - 1)].phrase]; }
const VaultMachine &vaultMask1() {
  static const VaultMachine m = [] {
    static std::vector<VaultRecipe> r; for (auto &q : Recipes) r.push_back({q.name, q.family, "", q.phrase}); const auto &t = T(); VaultMachine k; k.name = "MASK1"; k.maker = "AFTER KODAMO"; k.years = "2022"; k.voices = "12 VOICES"; k.param = t.q.data(); k.params = int(t.q.size()); k.section = t.section.data(); k.sections = int(t.section.size()); k.recipe = r.data(); k.recipes = Count; k.start = MkMask;
    k.read = read; k.place = placed; k.text = words; k.sway = sway; k.idle = idle; k.cross = cross; k.scopes = scopes; k.fixed = fixed; k.press = press; k.modulate = modulate; k.reach = 10; k.rise = rise; k.fine = fine; k.redraw = redraw; k.redrawPin = redrawOne; k.stick = [](const float *v, int p) { return idle(v, p) || sings(v, p) ? VaultSway{} : sway(p); }; return k; }();
  return m;
}
} // namespace amalthea
