// SPDX-License-Identifier: GPL-3.0-or-later
// The K5000's table: its controls as the panel has them, each a few bits of a patch as the instrument keeps it, how the draws and the SEQUENCER
// may move them, its recipes (docs/K5000.md). Its sound: vault_k5000_core.hpp; its panel: vault_k5000_ui.cpp.
#include "vault_k5000.hpp"
#include "vault_ui.hpp"
#include "vault_k5000_core.hpp"
#include <cmath>
#include <cstdio>
#include <deque>
#include <string>
namespace amalthea {
namespace {
enum Home : uint8_t { HmBits, HmTrim, HmKnob, HmOwn };   // where a control lives: bits of K5Memory, a signed byte of it, one of the front's knobs, nowhere
struct Field { Home home; uint16_t at; uint8_t shift, bits; int16_t low, high; };
const char *const wOff[] = {"OFF", "ON"}, *const wOn[] = {"ON", "OFF"}, *const wKeys[] = {"POLY", "SOLO 1", "SOLO 2"}, *const wAm[] = {"OFF", "2 x 1", "3 x 2", "4 x 3", "5 x 4", "6 x 5"}, *const wPanType[] = {"NORMAL", "BY KEY", "- BY KEY", "RANDOM"}, *const wVelo[] = {"OFF", "LOUD", "SOFT"};
const char *const wGroup[] = {"1-64", "65-128"}, *const wLevels[] = {"SPECTRUM", "ENVELOPE"}, *const wBy[] = {"ENVELOPE", "LFO"}, *const wLoop[] = {"OFF", "LOOP 1", "LOOP 2"}, *const wShape[] = {"TRIANGLE", "SAW", "RANDOM"}, *const wFilter[] = {"LOW", "HIGH"}, *const wWave[] = {"TRIANGLE", "SQUARE", "SAW", "SINE", "RANDOM"};
const char *const wDest[] = {"PITCH", "CUTOFF", "LEVEL", "VIBRATO", "GROWL", "TREMOLO", "LFO SPEED", "ATTACK", "DECAY 1", "RELEASE", "VELOCITY", "RESONANCE", "PAN", "FORMANT", "FORM DEPTH", "FORM SPEED", "LOW HARM", "HIGH HARM", "EVEN", "ODD"};
constexpr uint32_t Cap = 0xf0a040;
enum : uint8_t { PhBass, PhLead, PhSeq, PhHit, PhDrone, PhArp, PhPad, PhStab, PhSlow, PhPulse, PhChant, PhMelody, Phrases };
struct K5Recipe { const char *name, *family, *text; uint8_t phrase; };
#include "vault_k5000_recipes.inc"
int digit(char c) { return c >= 'a' ? c - 'a' + 10 : c - '0'; }
struct Shelf {   // the libraries, out of their text: hexadecimal, "=" a step as the one before it, "*NN" so many of those
  std::array<std::vector<uint8_t>, 4> all; std::array<K5Library, 4> lib{};
  void fill(int w, const char *const *text, int count, int size, int step) {
    auto &a = all[size_t(w)]; a.reserve(size_t(count) * size_t(size)); for (int i = 0; i < count; ++i) { const size_t from = a.size(); for (const char *c = text[i]; *c;) { int again = 0; if (*c == '=') { again = 1; ++c; } else if (*c == '*') { again = digit(c[1]) * 16 + digit(c[2]); c += 3; } if (again) { for (int n = again * step; n > 0; --n) a.push_back(a[a.size() - size_t(step)]); } else { a.push_back(uint8_t(digit(c[0]) * 16 + digit(c[1]))); c += 2; } } a.resize(from + size_t(size)); }
    lib[size_t(w)] = {a.data(), size, count};
  }
  Shelf() { fill(0, Spectra, int(std::size(Spectra)), 64, 1); fill(1, Formants, int(std::size(Formants)), 128, 2); fill(2, Envelopes, int(std::size(Envelopes)), 512, 8); fill(3, Touches, int(std::size(Touches)), 14, 1); }
};
const Shelf &shelf() { static const Shelf s; return s; }
struct Table {
  std::deque<std::string> text; std::vector<VaultParam> q; std::vector<Field> f; std::vector<VaultSection> section; K5Memory start{};
  const char *keep(const std::string &s) { text.push_back(s); return text.back().c_str(); }
  int next = 0; std::string id, name;
  void open(const std::string &n, const std::string &i, const std::string &full) { section.push_back({keep(n), int(q.size()), 0}); id = i; name = full; }
  VaultParam &add(const char *i, const char *n, const char *label, Field g, float roam, bool cc) {
    static const int free[] = {5, 8, 9, 10, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 33, 34, 35, 36, 37, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 68, 69, 70, 71, 72, 73, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 102, 103, 104, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119};
    VaultParam p; p.id = keep(id + i); p.name = keep(name + n); p.label = label; p.section = uint8_t(section.size() - 1); p.control = VcKnob; p.colour = Cap; p.cc = cc && next < int(std::size(free)) ? int16_t(free[next++]) : int16_t(-1); p.roam = roam; q.push_back(p); f.push_back(g); ++section.back().count; return q.back();
  }
  int now(const Field &g) const { const auto *m = reinterpret_cast<const uint8_t *>(&start) + g.at; return g.home == HmTrim ? int8_t(*m) : g.bits > 8 ? m[0] << 8 | m[1] : m[0] >> g.shift & ((1 << g.bits) - 1); }
  // a knob over the instrument's own values low .. high; `mid`: it goes both ways
  void knob(const char *i, const char *n, const char *label, int at, int low, int high, bool mid = false, float roam = 1, bool cc = false, int shift = 0, int bits = 7) { const Field g{HmBits, uint16_t(at), uint8_t(shift), uint8_t(bits), int16_t(low), int16_t(high)}; auto &p = add(i, n, label, g, roam, cc); p.notches = uint16_t(high - low); p.unit = mid ? VuBipolar : VuPercent; p.def = float(now(g) - low) / float(high - low); }
  void pick(const char *i, const char *n, const char *label, int at, int shift, int bits, const char *const *words, int many, float roam = .3f, bool cc = false) { const Field g{HmBits, uint16_t(at), uint8_t(shift), uint8_t(bits), 0, int16_t(many - 1)}; auto &p = add(i, n, label, g, roam, cc); p.control = VcSwitch; p.unit = VuWords; p.steps = uint8_t(many); p.words = words; p.def = (float(now(g)) + .5f) / float(many); }
  void trim(const char *i, const char *n, const char *label, int at, int far, float roam, bool cc = false) { auto &p = add(i, n, label, {HmTrim, uint16_t(at), 0, 8, int16_t(-far), int16_t(far)}, roam, cc); p.notches = uint16_t(2 * far); p.unit = VuBipolar; p.def = .5f; }
  void front(const char *i, const char *n, const char *label, int which, float roam) { auto &p = add(i, n, label, {HmKnob, uint16_t(which), 0, 7, 1, 127}, roam, true); p.notches = 126; p.unit = VuBipolar; p.def = .5f; }
  void shelfOf(const char *i, const char *n, const char *label, int source, int k, int which, float roam, bool cc = false) { const int at = 814 + 10 * source + 2 * k; knob(i, n, label, at, 0, shelf().lib[size_t(which)].count - 1, false, roam, cc, 0, 16); }
  void source(int s) {
    const int w = 82 + 86 * s, p = 598 + 36 * s, t = 874 + 19 * s; const std::string n = std::to_string(s + 1);
    open("SOURCE " + n, "s" + n + ".", "SOURCE " + n + " "); pick("on", "SWITCH", "Source", 52, s, 1, wOff, 2, 0); knob("volume", "VOLUME", "Volume", w + 4, 0, 127, false, .3f, true); knob("pan", "PAN", "Pan", w + 27, 1, 127, true, .3f, true); pick("pantype", "PAN TYPE", "Pan Type", w + 26, 0, 2, wPanType, 4, .2f); knob("coarse", "COARSE", "Coarse", w + 30, 40, 88, true, .1f); knob("fine", "FINE", "Fine", w + 31, 1, 127, true, .15f); knob("fixed", "FIXED KEY", "Fixed Key", w + 32, 0, 127, false, 0); knob("delay", "KEY ON DELAY", "Delay", w + 25, 0, 127, false, .2f);
    knob("low", "LOWEST KEY", "Low Key", w, 0, 127, false, 0); knob("high", "HIGHEST KEY", "High Key", w + 1, 0, 127, false, 0); pick("velo", "VELOCITY SWITCH", "Velo Sw", w + 2, 5, 2, wVelo, 3, 0); knob("veloat", "VELOCITY SWITCH AT", "Velo At", w + 2, 0, 31, false, 0, false, 0, 5); knob("p0", "PITCH START", "Start", w + 34, 1, 127, true, .05f); knob("pt1", "PITCH ATTACK TIME", "Attack T", w + 35, 0, 127, false, .5f); knob("p1", "PITCH ATTACK LEVEL", "Attack L", w + 36, 1, 127, true, .05f); knob("pt2", "PITCH DECAY TIME", "Decay T", w + 37, 0, 127, false, .5f); shelfOf("touch", "KEY AND VELOCITY SET", "Key + Velo", s, 4, 3, .1f);
    open("HARMONICS " + n, "h" + n + ".", "SOURCE " + n + " "); shelfOf("soft", "SOFT SPECTRUM", "Soft", s, 0, 0, .12f, true); shelfOf("loud", "LOUD SPECTRUM", "Loud", s, 1, 0, .12f, true); shelfOf("env", "ENVELOPES", "Envelopes", s, 3, 2, .12f, true); { static const char *const zi[] = {"z1", "z2", "z3", "z4", "z5", "z6", "z7"}, *const zn[] = {"HARMONIC 1", "HARMONIC 2", "HARMONICS 3-4", "HARMONICS 5-8", "HARMONICS 9-16", "HARMONICS 17-32", "HARMONICS 33-64"}, *const zl[] = {"1", "2", "3-4", "5-8", "9-16", "17-32", "33-64"}; for (int z = 0; z < 7; ++z) trim(zi[z], zn[z], zl[z], t + z, 32, .7f); } trim("eo", "EVEN OR ODD", "Even-Odd", t + 7, 32, .5f); trim("atk", "ATTACK OF ALL", "Attack", t + 8, 64, .2f); trim("dec", "DECAY OF ALL", "Decay", t + 9, 64, .5f); trim("rel", "RELEASE OF ALL", "Release", t + 10, 64, .3f);
    pick("group", "WHICH HARMONICS", "Group", p + 2, 0, 1, wGroup, 2, 0); pick("morph", "LEVELS FROM", "Levels", p, 0, 1, wLevels, 2, 0); knob("gain", "GAIN", "Gain", p + 1, 1, 63, false, .2f); knob("kgain", "KEY TO GAIN", "Key Gain", p + 3, 1, 127, true, .1f); knob("curve", "VELOCITY CURVE", "Curve", p + 4, 0, 11, false, .3f); knob("vel", "VELOCITY DEPTH", "Velocity", p + 5, 0, 127, false, .4f);
    open("FORMANT " + n, "f" + n + ".", "FORMANT " + n + " "); shelfOf("bands", "BANDS", "Bands", s, 2, 1, .12f, true); { static const char *const zi[] = {"z1", "z2", "z3", "z4", "z5", "z6", "z7", "z8"}, *const zn[] = {"BANDS 1-16", "BANDS 17-32", "BANDS 33-48", "BANDS 49-64", "BANDS 65-80", "BANDS 81-96", "BANDS 97-112", "BANDS 113-128"}, *const zl[] = {"1-16", "17-32", "33-48", "49-64", "65-80", "81-96", "97-112", "113-128"}; for (int z = 0; z < 8; ++z) trim(zi[z], zn[z], zl[z], t + 11 + z, 32, .5f); }
    knob("bias", "BIAS", "Bias", p + 19, 1, 127, true, .35f, true); pick("by", "MOVED BY", "Moved By", p + 20, 0, 1, wBy, 2, .3f); knob("depth", "ENVELOPE DEPTH", "Depth", p + 21, 1, 127, true, .5f, true); { static const char *const ti[] = {"t1", "t2", "t3", "t4"}, *const li[] = {"l1", "l2", "l3", "l4"}, *const tn[] = {"ATTACK RATE", "DECAY 1 RATE", "DECAY 2 RATE", "RELEASE RATE"}, *const ln[] = {"ATTACK LEVEL", "DECAY 1 LEVEL", "DECAY 2 LEVEL", "RELEASE LEVEL"}, *const tl[] = {"Attack R", "Decay 1 R", "Decay 2 R", "Release R"}, *const ll[] = {"Attack L", "Decay 1 L", "Decay 2 L", "Release L"}; for (int k = 0; k < 4; ++k) { knob(ti[k], tn[k], tl[k], p + 22 + 2 * k, 0, 127, false, .5f); knob(li[k], ln[k], ll[k], p + 23 + 2 * k, 1, 127, true, .4f); } }
    pick("loop", "ENVELOPE LOOP", "Loop", p + 30, 0, 2, wLoop, 3, .3f); knob("vel", "VELOCITY TO ENVELOPE", "Velo Env", p + 31, 1, 127, true, .3f); knob("key", "KEY SCALING", "Key Scale", p + 32, 1, 127, true, .1f); pick("shape", "LFO SHAPE", "LFO Shape", p + 34, 0, 2, wShape, 3, .4f); knob("speed", "LFO SPEED", "LFO Speed", p + 33, 0, 127, false, .5f); knob("swing", "LFO DEPTH", "LFO Depth", p + 35, 0, 63, false, .5f);
    open("FILTER " + n, "c" + n + ".", "FILTER " + n + " "); pick("on", "SWITCH", "Filter", w + 40, 0, 1, wOn, 2, .1f); pick("mode", "TYPE", "Type", w + 41, 0, 1, wFilter, 2, .1f); knob("cut", "CUTOFF", "Cutoff", w + 45, 0, 127, false, .4f, true); knob("res", "RESONANCE", "Resonance", w + 43, 0, 7, false, .6f, true); knob("level", "LEVEL", "Level", w + 44, 0, 7, false, .1f); knob("key", "KEY SCALING", "Key Scale", w + 46, 1, 127, true, .2f); knob("vel", "VELOCITY TO CUTOFF", "Velo Cut", w + 47, 1, 127, true, .3f); knob("curve", "VELOCITY CURVE", "Velo Curve", w + 42, 0, 11, false, .2f);
    knob("env", "ENVELOPE DEPTH", "Depth", w + 48, 1, 127, true, .4f, true); knob("a", "ATTACK TIME", "Attack", w + 49, 0, 127, false, .4f); knob("t1", "DECAY 1 TIME", "Decay 1", w + 50, 0, 127, false, .5f); knob("l1", "DECAY 1 LEVEL", "Level 1", w + 51, 1, 127, true, .4f); knob("t2", "DECAY 2 TIME", "Decay 2", w + 52, 0, 127, false, .5f); knob("l2", "DECAY 2 LEVEL", "Level 2", w + 53, 1, 127, true, .4f); knob("r", "RELEASE TIME", "Release", w + 54, 0, 127, false, .4f); knob("vele", "VELOCITY TO ENVELOPE", "Velo Env", w + 57, 1, 127, true, .3f);
    open("AMPLIFIER " + n, "a" + n + ".", "AMPLIFIER " + n + " "); knob("a", "ATTACK TIME", "Attack", w + 61, 0, 127, false, .15f); knob("t1", "DECAY 1 TIME", "Decay 1", w + 62, 0, 127, false, .4f); knob("l1", "DECAY 1 LEVEL", "Level 1", w + 63, 0, 127, false, .15f); knob("t2", "DECAY 2 TIME", "Decay 2", w + 64, 0, 127, false, .4f); knob("l2", "DECAY 2 LEVEL", "Level 2", w + 65, 0, 127, false, .15f); knob("r", "RELEASE TIME", "Release", w + 66, 0, 127, false, .3f); knob("key", "KEY SCALING", "Key Scale", w + 67, 1, 127, true, .05f); knob("vel", "VELOCITY DEPTH", "Velocity", w + 71, 0, 63, false, .3f); knob("curve", "VELOCITY CURVE", "Velo Curve", w + 60, 0, 11, false, .2f); knob("vela", "VELOCITY TO ATTACK", "Velo Atk", w + 72, 1, 127, true, .2f); knob("velr", "VELOCITY TO RELEASE", "Velo Rel", w + 74, 1, 127, true, .2f);
    open("LFO " + n, "l" + n + ".", "LFO " + n + " "); pick("wave", "WAVE", "Wave", w + 75, 0, 3, wWave, 5, .3f); knob("speed", "SPEED", "Speed", w + 76, 0, 127, false, .4f, true); knob("delay", "DELAY", "Delay", w + 77, 0, 127, false, .3f); knob("fade", "FADE IN", "Fade In", w + 78, 0, 127, false, .3f); knob("slower", "FADE IN TO SPEED", "Speeds Up", w + 79, 0, 63, false, .3f); knob("vib", "TO PITCH", "Vibrato", w + 80, 0, 63, false, .05f); knob("growl", "TO CUTOFF", "Growl", w + 82, 0, 63, false, .4f, true); knob("trem", "TO LEVEL", "Tremolo", w + 84, 0, 63, false, .3f, true);
    open("WHEEL AND TOUCH " + n, "m" + n + ".", "SOURCE " + n + " "); { static const char *const hi[] = {"wheel", "wheel2", "touch", "touch2"}, *const hn[] = {"WHEEL", "WHEEL SECOND", "TOUCH", "TOUCH SECOND"}; static const int at[] = {11, 13, 7, 9}; for (int h = 0; h < 4; ++h) { pick(keep(std::string(hi[h]) + ".to"), keep(std::string(hn[h]) + " MOVES"), h % 2 ? "And" : "Moves", w + at[h], 0, 7, wDest, 20, 0); knob(keep(std::string(hi[h]) + ".amt"), keep(std::string(hn[h]) + " DEPTH"), "Depth", w + at[h] + 1, 33, 95, true, 0); } }
  }
  Table() {
    { auto *b = reinterpret_cast<uint8_t *>(&start); const char *c = PlainText; for (size_t i = 0; i < sizeof start; ++i, c += 2) b[i] = uint8_t(digit(c[0]) * 16 + digit(c[1])); }
    open("PLAY", "", ""); { auto &p = add("volume", "VOLUME", "Volume", {HmOwn, 0, 0, 8, 0, 100}, 0, true); p.notches = 100; p.def = .5f; }
    front("cut", "CUTOFF OF ALL", "Cutoff", k5000::KnCutoff, 1); front("res", "RESONANCE OF ALL", "Resonance", k5000::KnResonance, .6f); front("attack", "ATTACK OF ALL", "Attack", k5000::KnAttack, .1f); front("decay", "DECAY OF ALL", "Decay", k5000::KnDecay, .4f); front("release", "RELEASE OF ALL", "Release", k5000::KnRelease, .3f); front("vel", "VELOCITY OF ALL", "Velocity", k5000::KnVelocity, 0);
    front("low", "LOW HARMONICS", "Low", k5000::KnLow, .5f); front("high", "HIGH HARMONICS", "High", k5000::KnHigh, .5f); front("eo", "EVEN OR ODD HARMONICS", "Even-Odd", k5000::KnEvenOdd, .4f); front("bias", "FORMANT BIAS OF ALL", "Bias", k5000::KnBias, .3f); front("depth", "FORMANT DEPTH OF ALL", "Depth", k5000::KnDepth, .4f); front("speed", "FORMANT SPEED OF ALL", "Speed", k5000::KnSpeed, .4f);
    pick("keys", "KEYS", "Keys", 49, 0, 2, wKeys, 3, 0, true); pick("am", "AMPLITUDE MODULATION", "AM", 53, 0, 3, wAm, 6, .1f, true); pick("porta", "PORTAMENTO", "Porta", 60, 0, 1, wOff, 2, 0, true); knob("porta.t", "PORTAMENTO SPEED", "Porta Speed", 61, 0, 127, false, 0, true); knob("patch", "PATCH VOLUME", "Patch Vol", 48, 1, 127, false, 0, true); knob("level", "LEVEL", "Level", 50, 24, 104, true, 0, true);
    for (int s = 0; s < KSources; ++s) source(s);
  }
};
const Table &T() { static const Table t; return t; }
const VaultParam &P(int k) { return T().q[size_t(k)]; }
int Q(const float *v, int section, int control) { const int k = k5At(section, control); return k5Whole(k, v[k]); }
int S(const float *v, int source, int section, int control) { return Q(v, k5Sec(source, section), control); }
#include "vault_k5000_moves.inc"
#include "vault_k5000_read.inc"
} // namespace
int k5At(int section, int control) { return T().section[size_t(section)].first + control; }
int k5Whole(int k, float v) { const auto &p = P(k); const auto &f = T().f[size_t(k)]; if (p.steps) return f.low + vaultPlace(p, v); return f.low + int(std::lround(std::clamp(v, 0.f, 1.f) * float(f.high - f.low))); }
float k5From(int k, int x) { const auto &p = P(k); const auto &f = T().f[size_t(k)]; x = std::clamp(x, int(f.low), int(f.high)) - f.low; return p.steps ? vaultAt(p, x) : float(x) / float(f.high - f.low); }
const K5Memory &k5Start() { return T().start; }
bool k5Write(K5Memory &m, int k, int x) {
  const auto &f = T().f[size_t(k)]; if (f.home >= HmKnob) return false; auto *b = reinterpret_cast<uint8_t *>(&m) + f.at; if (f.home == HmTrim) { *b = uint8_t(int8_t(x)); return true; }
  if (f.bits > 8) { b[0] = uint8_t(x >> 8); b[1] = uint8_t(x); } else { const int mask = ((1 << f.bits) - 1) << f.shift; *b = uint8_t((*b & ~mask) | (x << f.shift & mask)); } return true;
}
int k5Read(const K5Memory &m, int k) { const auto &f = T().f[size_t(k)]; if (f.home >= HmKnob) return 0; const auto *b = reinterpret_cast<const uint8_t *>(&m) + f.at; return f.home == HmTrim ? int8_t(*b) : f.bits > 8 ? b[0] << 8 | b[1] : b[0] >> f.shift & ((1 << f.bits) - 1); }
K5Library k5Library(int w) { return shelf().lib[size_t(w)]; }
int k5ZoneOf(int h) { return h <= 2 ? h - 1 : h <= 4 ? 2 : h <= 8 ? 3 : h <= 16 ? 4 : h <= 32 ? 5 : 6; }
void k5Kit(const K5Memory &m, int s, uint8_t *o) {
  const auto pick = [&](int which, int k) { const auto l = shelf().lib[size_t(which)]; return l.data + size_t(std::min(m.lib[s][k][0] << 8 | m.lib[s][k][1], l.count - 1)) * size_t(l.size); }; const int8_t *t = m.trim[s];
  o[0] = 0; std::memcpy(o + 1, m.par[s], 36); std::memcpy(o + 37, pick(0, 0), 64); std::memcpy(o + 101, pick(0, 1), 64); std::memcpy(o + 165, pick(1, 2), 128); std::memcpy(o + 293, pick(2, 3), 512);
  for (int b = 0; b < 128; ++b) if (const int by = t[11 + b / 16]) { uint8_t &x = o[165 + b]; if (x) x = uint8_t(std::clamp(x + by, 0, 127)); }
  if (t[8] | t[9] | t[10]) for (int i = 0; i < 256; ++i) if (const int by = t[i % 4 == 0 ? 8 : i % 4 == 3 ? 10 : 9]) { uint8_t &x = o[293 + 2 * i]; x = uint8_t(std::clamp(x - by, 0, 127)); }   // (a rate: less of it is longer)
}
void k5Work(const K5Memory &m, uint8_t *w) { static constexpr uint8_t Rare[] = {33, 38, 39, 55, 56, 58, 59, 68, 69, 70, 73, 81, 83, 85}; std::memcpy(w, m.work, 598); w[50] = 0; const auto l = shelf().lib[3]; for (int s = 0; s < KSources; ++s) { const uint8_t *r = l.data + size_t(std::min(m.lib[s][4][0] << 8 | m.lib[s][4][1], l.count - 1)) * size_t(l.size); for (size_t i = 0; i < std::size(Rare); ++i) w[size_t(82 + 86 * s) + Rare[i]] = r[i]; } }
bool k5On(const float *v, int s) { return S(v, s, KsSource, KoOn) && S(v, s, KsSource, KoVolume); }
bool k5000There() { return true; }
const std::vector<std::string> &k5000RecipeFaults() { return faults; }
const VaultPhrase &vaultK5000Phrase(int r) { return PhraseTable[Recipes[std::clamp(r, 0, Count - 1)].phrase]; }
const VaultMachine &vaultK5000() {
  static const VaultMachine m = [] {
    static std::vector<VaultRecipe> r; for (auto &q : Recipes) r.push_back({q.name, q.family, "", q.phrase}); const auto &t = T();
    VaultMachine k; k.name = "K5000"; k.maker = "KAWAI"; k.years = "1996-1999"; k.voices = "32 VOICES"; k.param = t.q.data(); k.params = int(t.q.size()); k.section = t.section.data(); k.sections = int(t.section.size()); k.recipe = r.data(); k.recipes = Count; k.start = k.section[KsPlay].first + KpBias; k.read = read; k.text = text; k.sway = sway; k.scopes = scopes; k.cross = cross; k.idle = idle; k.fixed = fixed; k.place = k5Place; k.row = k5Row; k.press = k5Press; k.modulate = modulate; k.reach = 10; k.rise = rise;
    return k;
  }();
  return m;
}
} // namespace amalthea
