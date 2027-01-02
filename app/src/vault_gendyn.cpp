// SPDX-License-Identifier: GPL-3.0-or-later
// GENDYN's table; how the hand goes over it; what of a patch is heard; how the draws and the SEQUENCER may move it; how its recipes are written
// (docs/GENDYN.md). Sound: vault_gendyn_dsp.cpp; panel: vault_gendyn_ui.cpp.
#include "vault_gendyn.hpp"
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <initializer_list>
namespace amalthea {
namespace {
const char *const wLaw[] = {"UNIFORM", "CAUCHY", "LOGISTIC", "HYPERBOLIC", "ARCSINE", "EXPONENTIAL", "GAUSS", "COIN"}, *const wJoin[] = {"LINE", "HOLD", "ARC", "SPIKE"}, *const wTurn[] = {"WHOLE", "HOLLOW", "MIRROR"}, *const wOrder[] = {"FIRST", "SECOND"}, *const wPace[] = {"1", "2", "4", "8", "16", "32", "64"}, *const wClock[] = {"FREE", "1", "2", "4", "8", "16"};
const char *const wPulse[] = {"FREE", "1/32", "1/16", "1/8"}, *const wHow[] = {"TOGETHER", "SERIES", "CHANCE", "WALK", "MARKOV"}, *const wMemory[] = {"ANEW", "SAME", "GOES ON"}, *const wKind[] = {"LOW", "BAND", "HIGH", "OFF"}, *const wTo[] = {"STEPS", "WALLS", "SPREAD", "TEAR", "VOLUME", "FILTER", "FOLD", "RING"}, *const wMotion[] = {"SINE", "FALL", "CLIMB", "SQUARE", "STEPS"};
const char *const Named[GyNamed] = {"SINE", "SAW", "SQUARE", "PULSE", "PEAKS", "TEETH", "RAMPS", "FLAT"};
constexpr uint32_t Hue[] = {0xf2f3f4, 0x9cc4e4, 0xe8a24c, 0xd8685c};
float at(int steps, int place) { return (float(place) + .5f) / float(steps); }
struct Table {
  std::deque<std::string> text; std::vector<VaultParam> q; std::vector<VaultSection> section; std::vector<const char *> shapes; int cc = 0;
  const char *keep(const std::string &s) { text.push_back(s); return text.back().c_str(); }
  VaultParam &add(const std::string &id, const std::string &name, const char *label, float def, float roam, bool numbered = true) {
    static constexpr int free[] = {74, 71, 73, 75, 72, 5, 8, 9, 10, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 33, 34, 35, 36, 37, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 68, 69, 70, 76, 77, 79, 80, 81, 82, 83, 85, 86, 87, 89, 90};
    VaultParam p; p.id = keep(id); p.name = keep(name); p.label = label; p.section = uint8_t(section.size() - 1); p.control = VcKnob; p.def = def; p.roam = roam; p.colour = section.size() <= GyStrands ? Hue[section.size() - 1] : 0xe8e6e0; p.cc = numbered && cc < int(sizeof free / sizeof *free) ? int16_t(free[cc++]) : int16_t(-1); q.push_back(p); ++section.back().count; return q.back();
  }
  void open(const char *n) { section.push_back({n, int(q.size()), 0}); }
  VaultParam &pick(const std::string &id, const std::string &name, const char *label, const char *const *words, int n, int def, float roam, bool numbered = true) { auto &p = add(id, name, label, at(n, def), roam, numbered); p.control = VcSwitch; p.steps = uint8_t(n); p.unit = VuWords; p.words = words; return p; }
  VaultParam &both(const std::string &id, const std::string &name, const char *label, float def, float roam, bool numbered = true) { auto &p = add(id, name, label, def, roam, numbered); p.unit = VuBipolar; return p; }
  VaultParam &time(const std::string &id, const std::string &name, const char *label, float def, float roam) { auto &p = add(id, name, label, def, roam); p.unit = VuSeconds; return p; }
  Table() {
    for (auto *n : Named) shapes.push_back(n); for (int k = GyNamed; k < GyShapes; ++k) shapes.push_back(keep("CHANCE " + std::to_string(k - GyNamed + 1)));
    static const char *const strands[] = {"STRAND A", "STRAND B", "STRAND C", "STRAND D"};
    for (int s = 0; s < GyStrands; ++s) {
      const std::string i = std::string(1, char('a' + s)) + ".", n = std::string(1, char('A' + s)) + " "; open(strands[s]);
      add(i + "lvl", n + "LEVEL", "LEVEL", s ? 0 : .85f, .3f); { auto &p = both(i + "pit", n + "PITCH", "PITCH", .5f, .1f); p.unit = VuSemis; p.notches = 48; } both(i + "fin", n + "FINE", "FINE", .5f, .2f, false).unit = VuCents; both(i + "pan", n + "PAN", "PAN", .5f, .4f, false);
      add(i + "pts", n + "POINTS", "POINTS", 6.f / 22, .8f).notches = GyMost - 2; pick(i + "shp", n + "SHAPE", "SHAPE", shapes.data(), GyShapes, ShSaw, .5f, false); pick(i + "law", n + "HEIGHT LAW", "LAW", wLaw, GyLaws, LwUniform, .5f, false); add(i + "stp", n + "HEIGHT STEP", "STEP", .5f, 1); add(i + "wal", n + "HEIGHT WALLS", "WALLS", .6f, 1); pick(i + "joi", n + "JOIN", "JOIN", wJoin, GyJoins, JnLine, .4f, false); pick(i + "trn", n + "SYMMETRY", "SYMMETRY", wTurn, GyTurns, TnWhole, .3f, false);
      pick(i + "ord", n + "ORDER", "ORDER", wOrder, 2, 1, .4f, false); pick(i + "tla", n + "LENGTH LAW", "LAW", wLaw, GyLaws, LwUniform, .4f, false); add(i + "tst", n + "LENGTH STEP", "STEP", .4f, .9f); add(i + "spr", n + "LENGTH SPREAD", "SPREAD", .35f, .9f); add(i + "tea", n + "TEAR", "TEAR", 0, .25f); pick(i + "pac", n + "EVERY SO MANY PERIODS", "EVERY", wPace, GyPaces, 0, .3f, false); pick(i + "clk", n + "CLOCK", "CLOCK", wClock, GyClocks, 0, .15f, false);
    }
    open("TIME FIELDS"); for (int s = 0; s < GyStrands; ++s) { const std::string i = std::string(1, char('a' + s)) + ".", n = std::string(1, char('A' + s)) + " FIELD "; time(i + "fln", n + "LENGTH", "LENGTH", 0, .3f); add(i + "fsi", n + "SILENCE", "SILENCE", .35f, .5f); add(i + "fle", n + "LEAP", "LEAP", 0, .15f).notches = 9; } pick("pulse", "FIELDS KEEP TO", "KEEP TO", wPulse, GyPulses, 0, .2f, false);
    open("VOICE"); pick("how", "STRANDS", "STRANDS", wHow, GyHows, 0, .25f); add("ring", "RING", "RING", 0, .4f); add("fold", "FOLD", "FOLD", 0, .6f); add("twin", "OTHER EAR", "OTHER EAR", .35f, .5f); both("heat", "HEAT", "HEAT", .5f, .7f); time("cool", "COOLING", "COOLING", .5f, .6f); pick("mem", "NEW NOTE", "NEW NOTE", wMemory, GyMemories, MmAnew, .15f); { auto &p = both("tune", "TUNE", "TUNE", .5f, 0, false); p.unit = VuSemis; p.notches = 24; }
    open("BODY"); time("att", "ATTACK", "ATTACK", .1f, .4f); time("dec", "DECAY", "DECAY", .6f, .5f); add("sus", "SUSTAIN", "SUSTAIN", .8f, .4f); time("rel", "RELEASE", "RELEASE", .4f, .4f); add("vel", "VELOCITY", "VELOCITY", .6f, 0); pick("kind", "FILTER", "FILTER", wKind, GyKinds, GkLow, .2f); add("cut", "CUTOFF", "CUTOFF", .95f, .5f).unit = VuHz; add("res", "RESONANCE", "RESONANCE", .15f, .5f); both("dep", "ENVELOPE TO FILTER", "ENVELOPE", .5f, .4f); both("trk", "KEYS TO FILTER", "KEYS", .75f, .1f);
    open("MOTION"); for (int n = 0; n < 2; ++n) { const std::string i = n ? "n" : "m", w = n ? "MOTION 2 " : "MOTION 1 "; add(i + "ra", w + "RATE", "RATE", n ? .55f : .3f, .6f).unit = VuHz; add(i + "de", w + "DEPTH", "DEPTH", 0, .5f); pick(i + "sh", w + "SHAPE", "SHAPE", wMotion, GyMotions, 0, .3f, false); pick(i + "to", w + "TO", "TO", wTo, GyTargets, n ? int(GtFilter) : int(GtSteps), .3f, false); }
    both("tou", "TOUCH", "TOUCH", .75f, 0); pick("touto", "TOUCH TO", "TOUCH TO", wTo, GyTargets, GtSteps, 0, false); both("whe", "WHEEL", "WHEEL", .8f, 0); pick("wheto", "WHEEL TO", "WHEEL TO", wTo, GyTargets, GtTear, 0, false); add("volume", "VOLUME", "VOLUME", .7f, 0, false).cc = 78; { auto &p = add("voices", "VOICES", "VOICES", 1, 0, false); p.notches = GyVoices - 1; }
  }
};
const Table &T() { static const Table t; return t; }
const VaultParam &P(int k) { return T().q[size_t(k)]; }
int S(const float *v, int k) { return vaultPlace(P(k), v[k]); }
int sectionOf(int k) { return P(k).section; }
int placeIn(int k) { return k - T().section[size_t(sectionOf(k))].first; }
// ---- the hand: in the order of the panel, FUNC + UP / DOWN by where it stands; ENTER on a knob of a strand, the same one of the next
void placed(int k, float &x, float &y) {
  const int s = sectionOf(k), i = placeIn(k); auto rows = [&](int n, int at, float top) { x = 12 + (float(at) + .5f) * 1000.f / float(n); y = top; };
  if (s < GyStrands) { if (i < 4) { x = 102; y = 95 + float(i) * 77; } else if (i < 11) rows(7, i - 4, 455); else rows(7, i - 11, 620); return; }
  switch (s) { case GyInFields: if (i == 12) { x = 512; y = 654; } else { x = 640 + float(i % 3) * 145; y = 123 + float(i / 3) * 134; } break; case GyInVoice: rows(4, i % 4, i < 4 ? 455 : 620); break; case GyInBody: rows(5, i % 5, i < 5 ? 455 : 620); break; default: if (i < 8) rows(4, i % 4, i < 4 ? 334 : 477); else rows(6, i - 8, 620); }
}
int press(int k) { return k < GyFields ? (k + GyKeys) % GyFields : k; }

// ---- what is heard
bool sounds(const float *v, int s) { return v[gy(s, GyLevel)] >= .01f; }
int sounding(const float *v) { int n = 0; for (int s = 0; s < GyStrands; ++s) n += sounds(v, s); return n; }
bool chained(const float *v) { return S(v, GyHow) != HwTogether; }
bool moves(const float *v, int target) { for (int n = 0; n < 2; ++n) if (v[gyMotion(n, GmDepth)] >= .02f && S(v, gyMotion(n, GmTo)) == target) return true; return false; }
bool ringing(const float *v) { return !chained(v) && ((sounds(v, 0) && sounds(v, 1)) || (sounds(v, 2) && sounds(v, 3))); }
bool idle(const float *v, int k) {
  if (k == GyVolume || k == GyVoiceMost) return true;
  if (k < GyFields) {
    const int s = k / GyKeys, i = k % GyKeys; auto x = [&](int q) { return v[gy(s, q)]; }; if (i == GyLevel) return false; if (!sounds(v, s)) return true; const bool wave = x(GyStep) >= .005f && (x(GyWalls) > .005f || moves(v, GtWalls)), time = x(GyTimeStep) >= .005f && (x(GySpread) > .005f || moves(v, GtSpread));
    switch (i) { case GyFine: return chained(v); case GyLaw: return !wave; case GyStep: return x(GyWalls) < .005f && !moves(v, GtWalls); case GyWalls: return x(GyStep) < .005f; case GyOrder: case GyPace: return !wave && !time; case GyTimeLaw: return !time && x(GyTear) < .01f && !moves(v, GtTear); case GyTimeStep: return x(GySpread) < .005f && !moves(v, GtSpread); case GySpread: return x(GyTimeStep) < .005f && S(v, gy(s, GyShape)) < GyNamed; default: return false; }
  }
  if (k < GyPulse) { const int s = (k - GyFields) / GfKeys; return !sounds(v, s) || ((k - GyFields) % GfKeys != GfLength && v[gyField(s, GfLength)] < .01f); }
  if (k == GyPulse) { for (int s = 0; s < GyStrands; ++s) if (sounds(v, s) && v[gyField(s, GfLength)] >= .01f) return false; return true; }
  if (k >= GyMotion && k < GyTouch) { const int n = (k - GyMotion) / GyMotionKeys; const int i = (k - GyMotion) % GyMotionKeys; return i != GmDepth && v[gyMotion(n, GmDepth)] < .02f; }
  switch (k) { case GyHow: return sounding(v) < 2; case GyRing: return !ringing(v); case GyCool: return std::fabs(v[GyHeat] - .5f) < .01f; case GyCut: case GyRes: case GyDepth: case GyKeysTo: return S(v, GyKind) == GkOff; case GyTouchTo: return std::fabs(v[GyTouch] - .5f) < .01f; case GyWheelTo: return std::fabs(v[GyWheel] - .5f) < .01f; default: return false; }
}
bool fixed(const float *, int k) { return k == GyTune || (k < GyFields && (k % GyKeys == GyPitch || k % GyKeys == GyFine)) || (k >= GyFields && k < GyPulse && (k - GyFields) % GfKeys == GfLeap); }
VaultSway sway(int k) {
  if (k < GyFields) switch (k % GyKeys) { case GyLevel: return {.8f, .25f}; case GyPan: return {.5f, .5f}; case GyPoints: return {1, .18f}; case GyStep: return {2, .2f}; case GyWalls: return {2, .3f}; case GyTimeStep: return {1, .2f}; case GySpread: return {1.4f, .25f}; case GyTear: return {.7f, .18f}; default: return {}; }
  if (k < GyPulse) return (k - GyFields) % GfKeys == GfSilence ? VaultSway{.4f, .3f} : (k - GyFields) % GfKeys == GfLength ? VaultSway{.3f, .1f} : VaultSway{};
  for (int n = 0; n < 2; ++n) { if (k == gyMotion(n, GmRate)) return {.5f, .15f}; if (k == gyMotion(n, GmDepth)) return {.6f, .25f}; }
  switch (k) { case GyRing: return {1, .3f}; case GyFold: return {1.6f, .2f}; case GyTwin: return {.4f, .3f}; case GyHeat: return {1.4f, .2f}; case GyCool: return {.5f, .2f}; case GyDecay: return {.5f, .12f}; case GyRelease: return {.4f, .14f}; case GyCut: return {1.6f, .15f}; case GyRes: return {.9f, .22f}; case GyDepth: return {.6f, .12f}; default: return {}; }
}
VaultSway modulate(const float *v, int k) {
  if (k == VaultSeqTouch) return std::fabs(v[GyTouch] - .5f) > .05f ? VaultSway{1, .5f} : VaultSway{}; if (P(k).steps || idle(v, k)) return {}; if (k < GyFields && k % GyKeys == GyLevel && (!sounds(v, k / GyKeys) || sounding(v) < 2)) return {}; if (k >= GyFields && k < GyPulse && v[k] < .01f) return {}; for (int n = 0; n < 2; ++n) if (k == gyMotion(n, GmDepth) && v[k] < .02f) return {}; return sway(k);
}

// ---- the recipes (vault_gendyn_recipes.inc). Statements between commas. "A torn o-1 p14 cauchy ~coin": a strand, first a KIND of walk it begins from, then
// what differs: l level, o octaves, i semitones, c cents, m pan, p points, s and w the heights' step and walls, t and x the lengths', r tear, n every so
// many periods, k clock, f a field's length in seconds, q its silence, j its leap; a shape or #1 .. #24, a law (~ for the lengths'), a join, a symmetry,
// an order. "body pad": an envelope and filter. "m STEPS 40 0.3hz SQUARE", and n: a MOTION. All else by its id: 0 .. 100, a word, or 900hz, 2s, 40ms
struct Kind { const char *name, *text; };
constexpr Kind Walks[] = {
  {"still", "p8 saw s0 w0 t0 x0 line whole second n1 k0 r0"}, {"hum", "p10 sine uniform s22 w35 ~uniform t18 x15 arc whole second"}, {"reed", "p7 pulse gauss s34 w45 ~gauss t26 x30 line whole second"}, {"buzz", "p9 saw uniform s42 w60 ~uniform t34 x40 line whole second"},
  {"rasp", "p13 ramps cauchy s52 w70 ~cauchy t40 x55 line whole second"}, {"wire", "p18 teeth logistic s30 w55 ~logistic t22 x62 line whole second"}, {"glass", "p6 peaks arcsine s16 w40 ~arcsine t12 x72 arc whole second"}, {"organ", "p12 #3 uniform s20 w30 ~uniform t10 x20 line hollow second n4"},
  {"square", "p8 square uniform s36 w50 ~uniform t30 x35 hold hollow second"}, {"steps", "p11 #7 coin s44 w65 ~coin t36 x45 hold whole first n2"}, {"spit", "p5 peaks expo s60 w80 ~expo t58 x80 spike whole first"}, {"needle", "p3 peaks hyper s38 w60 ~hyper t46 x90 spike whole second"},
  {"torn", "p10 #5 cauchy s74 w90 ~cauchy t66 x70 line whole first r34"}, {"hiss", "p16 #11 uniform s96 w100 ~uniform t92 x80 line whole first r62"}, {"gravel", "p6 #2 expo s82 w95 ~cauchy t80 x92 hold whole first r48"}, {"storm", "p20 flat arcsine s90 w100 ~arcsine t84 x66 line whole first r78"},
  {"clock", "p9 #9 coin s48 w70 ~coin t42 x50 hold whole first n8 k2"}, {"ghost", "p8 flat gauss s46 w38 ~gauss t30 x34 arc whole second"}, {"mirror", "p14 #14 logistic s34 w58 ~logistic t28 x44 line mirror second"}, {"swarm", "p7 #17 cauchy s56 w75 ~uniform t48 x52 line whole second r12"},
  {"frozen", "p12 #20 uniform s0 w0 ~uniform t0 x60 line whole second"}, {"slow", "p9 #6 uniform s26 w80 ~uniform t24 x70 line whole second n16"}, {"crush", "p12 ramps coin s50 w60 ~coin t38 x40 hold whole first k8"}, {"throat", "p11 #13 hyper s28 w48 ~hyper t20 x66 arc mirror second n2"}};
constexpr Kind Bodies[] = {
  {"hold", "att 6ms, dec 1s, sus 90, rel 140ms"}, {"bass", "att 2ms, dec 700ms, sus 45, rel 110ms, cut 700hz, res 30, dep 40"}, {"pluck", "att 1ms, dec 600ms, sus 0, rel 350ms, cut 1200hz, res 25, dep 45"}, {"pad", "att 900ms, dec 4s, sus 85, rel 2.4s, cut 3500hz, res 12"}, {"swell", "att 2.2s, dec 5s, sus 80, rel 3s, cut 1500hz, res 30, dep 35"},
  {"bell", "att 1ms, dec 4s, sus 0, rel 3s, kind OFF"}, {"keys", "att 2ms, dec 2.2s, sus 25, rel 320ms, cut 2400hz, res 15, dep 25"}, {"hit", "att 1ms, dec 240ms, sus 0, rel 160ms, kind OFF"}, {"gate", "att 3ms, dec 1s, sus 100, rel 50ms, kind OFF"}, {"band", "att 5ms, dec 1.4s, sus 70, rel 260ms, kind BAND, cut 900hz, res 60, dep 20"}, {"thin", "att 4ms, dec 2s, sus 80, rel 400ms, kind HIGH, cut 400hz, res 30"}, {"open", "att 30ms, dec 2s, sus 90, rel 900ms, kind OFF"}};
enum : uint8_t { PhBass, PhLead, PhSeq, PhHit, PhDrone, PhKeys, PhArp, PhSlow, PhSparse, PhChord, Phrases };
struct GyRecipe { const char *name, *family, *text; uint8_t phrase; };
#include "vault_gendyn_recipes.inc"
constexpr int Count = int(sizeof Recipes / sizeof *Recipes);
#include "vault_gendyn_loudness.inc"
std::vector<std::string> faults;
bool same(const std::string &a, const char *b) { size_t i = 0; while (i < a.size() && b[i] && std::tolower(static_cast<unsigned char>(a[i])) == std::tolower(static_cast<unsigned char>(b[i]))) ++i; return i == a.size() && !b[i]; }
int find(const char *const *l, int n, const std::string &s) { for (int k = 0; k < n; ++k) if (same(s, l[k])) return k; return -1; }
float back(float (*f)(float), float want) { float a = 0, b = 1; for (int n = 0; n < 28; ++n) { const float m = (a + b) / 2; (f(m) < want ? a : b) = m; } return (a + b) / 2; }
std::vector<std::string> split(const std::string &s, char by) { std::vector<std::string> o; size_t i = 0; while (i <= s.size()) { const size_t e = std::min(s.find(by, i), s.size()); if (e > i) o.push_back(s.substr(i, e - i)); i = e + 1; } return o; }
bool measured(const std::string &s, float &x, std::string &unit) { char *e = nullptr; x = std::strtof(s.c_str(), &e); unit = e; return e != s.c_str(); }
float lawful(float x) { return std::clamp(x, 0.f, 1.f); }
bool strandWord(float *v, int s, const std::string &w) {   // one word of a strand's; false: it means nothing
  static const char *const laws[] = {"uniform", "cauchy", "logistic", "hyper", "arcsine", "expo", "gauss", "coin"}; auto put = [&](int k, int place) { v[gy(s, k)] = at(P(gy(s, k)).steps, place); return true; };
  if (w[0] == '#') { const int n = std::atoi(w.c_str() + 1); return n >= 1 && n <= GyShapes - GyNamed && put(GyShape, GyNamed + n - 1); } if (w[0] == '~') { const int k = find(laws, GyLaws, w.substr(1)); return k >= 0 && put(GyTimeLaw, k); }
  if (const int k = find(Named, GyNamed, w); k >= 0) return put(GyShape, k); if (const int k = find(laws, GyLaws, w); k >= 0) return put(GyLaw, k); if (const int k = find(wJoin, GyJoins, w); k >= 0) return put(GyJoin, k); if (const int k = find(wTurn, GyTurns, w); k >= 0) return put(GyTurn, k); if (const int k = find(wOrder, 2, w); k >= 0) return put(GyOrder, k);
  float x = 0; std::string rest; if (w.size() < 2 || !measured(w.substr(1), x, rest) || !rest.empty()) return false; const auto part = [&](int k) { v[k] = lawful(x * .01f); return x >= 0 && x <= 100; };
  switch (w[0]) {
    case 'l': return part(gy(s, GyLevel)); case 'o': v[gy(s, GyPitch)] = lawful(.5f + x * 12 / 48); return std::fabs(x) <= 2; case 'i': v[gy(s, GyPitch)] = lawful(.5f + x / 48); return std::fabs(x) <= 24; case 'c': { const float c = std::sqrt(std::fabs(x) / 50); v[gy(s, GyFine)] = lawful(.5f + (x < 0 ? -c : c) * .5f); return std::fabs(x) <= 50; } case 'm': v[gy(s, GyPan)] = lawful(.5f + x * .005f); return std::fabs(x) <= 100;
    case 'p': v[gy(s, GyPoints)] = lawful((x - 2) / (GyMost - 2)); return x >= 2 && x <= GyMost; case 's': return part(gy(s, GyStep)); case 'w': return part(gy(s, GyWalls)); case 't': return part(gy(s, GyTimeStep)); case 'x': return part(gy(s, GySpread)); case 'r': return part(gy(s, GyTear));
    case 'n': for (int k = 0; k < GyPaces; ++k) if (gyPace(k) == int(x)) return put(GyPace, k); return false; case 'k': for (int k = 0; k < GyClocks; ++k) if (gyClock(k) == x) return put(GyClock, k); return false;
    case 'f': v[gyField(s, GfLength)] = x > 0 ? std::max(.011f, back(gyLength, x)) : 0; return x >= 0 && x <= 8; case 'q': return part(gyField(s, GfSilence)); case 'j': v[gyField(s, GfLeap)] = lawful(x / 9); return x >= 0 && x <= 9; default: return false;
  }
}
bool strandKind(float *v, int s, int kind) { bool good = true; for (const auto &w : split(Walks[kind].text, ' ')) good &= strandWord(v, s, w); return good; }
void statement(float *v, const std::string &text, const std::function<void(const std::string &)> &fault) {
  const auto w = split(text, ' '); if (w.empty()) return; const std::string &id = w[0]; float x = 0; std::string unit;
  if (id.size() == 1 && id[0] >= 'A' && id[0] <= 'D') {
    const int s = id[0] - 'A'; if (s && v[gy(s, GyLevel)] < .01f) v[gy(s, GyLevel)] = .75f; for (size_t i = 1; i < w.size(); ++i) { int kind = -1; for (int k = 0; k < int(std::size(Walks)); ++k) if (w[i] == Walks[k].name) kind = k; if (kind >= 0 && i == 1) { if (!strandKind(v, s, kind)) fault("a kind that is wrong: " + w[i]); } else if (!strandWord(v, s, w[i])) fault("what is " + w[i] + " in " + text); } return;
  }
  if (id == "body") { for (auto &b : Bodies) if (w.size() > 1 && w[1] == b.name) { for (const auto &q : split(b.text, ',')) statement(v, q, fault); return; } fault("no " + text); return; }
  if (id == "m" || id == "n") { const int n = id == "n"; if (w.size() < 4) { fault("too little: " + text); return; } const int to = find(wTo, GyTargets, w[1]); if (to < 0) fault("no target " + text); v[gyMotion(n, GmTo)] = at(GyTargets, std::max(0, to)); v[gyMotion(n, GmDepth)] = lawful(std::strtof(w[2].c_str(), nullptr) * .01f); if (measured(w[3], x, unit) && unit == "hz") v[gyMotion(n, GmRate)] = lawful(back(gyRate, x)); else fault("no rate " + text); if (w.size() > 4) { const int k = find(wMotion, GyMotions, w[4]); if (k < 0) fault("no motion " + text); v[gyMotion(n, GmShape)] = at(GyMotions, std::max(0, k)); } return; }
  int k = -1; for (int p = GyPulse; p < GendynParams; ++p) if (id == P(p).id) k = p; if (k < 0 || w.size() < 2) { fault("no " + text); return; }
  if (P(k).steps) { std::string s = text.substr(text.find(id) + id.size() + 1); while (!s.empty() && s.back() == ' ') s.pop_back(); const int q = find(P(k).words, P(k).steps, s); if (q < 0) fault("no place " + text); else v[k] = at(P(k).steps, q); return; }
  if (!measured(w[1], x, unit)) { fault("no number in " + text); return; }
  if (unit == "hz") v[k] = lawful(back(gyCut, x)); else if (unit == "s" || unit == "ms") v[k] = lawful(back(k == GyAttack ? gyAttack : k == GyCool ? gyCool : gyDecay, unit == "s" ? x : x * .001f)); else if (!unit.empty()) fault("what is " + text); else if (k == GyTune) { if (std::fabs(x) > 12) fault("too far: " + text); v[k] = .5f + x / 24; } else { if (P(k).unit == VuBipolar ? std::fabs(x) > 100 : x < 0 || x > 100) fault("too far: " + text); v[k] = P(k).unit == VuBipolar ? .5f + x * .005f : x * .01f; }
}
void read(int n, float *v) {
  const auto &r = Recipes[n]; v[GyVolume] = n < int(sizeof GendynLoudness) ? float(GendynLoudness[n]) * .01f : .7f; const std::function<void(const std::string &)> fault = [&](const std::string &s) { faults.push_back(std::string(r.name) + ": " + s); }; for (const auto &text : split(r.text, ',')) statement(v, text, fault); if (!sounding(v)) fault("silent");
}
// ---- what a recipe is heard with when PLAY is on: sixteenths, in C
const VaultPhraseNote nBass[] = {{0,2,36,118,0},{3,1,36,78,0},{5,3,43,104,0},{9,1,34,96,0},{11,2,46,110,0},{15,1,48,72,0},{17,4,39,114,0},{22,1,51,86,0},{24,2,41,108,0},{27,1,36,80,0},{29,2,31,112,0}};
const VaultPhraseNote nLead[] = {{0,7,60,98,30},{8,2,67,84,0},{11,4,65,104,0},{16,9,58,96,60},{27,2,63,78,0},{30,3,70,106,0},{35,10,68,100,70},{47,2,55,86,0},{50,5,62,102,20},{56,7,60,92,60}};
const VaultPhraseNote nSeq[] = {{0,1,48,118,0},{2,1,55,84,0},{3,1,46,98,0},{5,1,60,108,0},{6,1,51,76,0},{8,1,43,114,0},{10,1,58,90,0},{11,1,63,102,0},{13,1,41,86,0},{15,1,53,96,0},{16,1,48,116,0},{17,1,67,82,0},{19,1,56,104,0},{21,1,46,92,0},{23,1,62,110,0},{25,1,39,100,0},{26,1,51,78,0},{28,1,65,106,0},{30,1,44,94,0}};
const VaultPhraseNote nHit[] = {{0,1,43,122,0},{2,1,55,74,0},{5,2,50,106,0},{7,1,62,88,0},{11,1,38,118,0},{12,1,67,80,0},{15,2,53,102,0},{18,1,46,114,0},{21,1,70,76,0},{22,1,58,98,0},{26,2,41,120,0},{29,1,65,84,0},{31,1,48,92,0}};
const VaultPhraseNote nDrone[] = {{0,84,36,94,30},{20,60,43,72,50},{88,66,39,90,60},{100,50,50,66,40}};
const VaultPhraseNote nKeys[] = {{0,5,58,106,0},{2,3,65,82,0},{7,4,62,94,0},{12,3,53,102,0},{16,6,68,108,0},{17,5,60,76,0},{24,3,56,96,0},{29,4,72,84,0},{33,7,51,110,0},{36,3,67,88,0},{42,4,63,104,0},{47,3,55,80,0},{51,9,46,108,0},{53,7,70,78,0}};
const VaultPhraseNote nArp[] = {{0,1,55,110,0},{1,1,62,80,0},{3,1,70,98,0},{4,1,51,86,0},{6,1,67,104,0},{7,1,74,78,0},{9,1,58,100,0},{11,1,65,88,0},{12,1,46,112,0},{14,1,72,92,0},{16,1,53,108,0},{17,1,60,82,0},{19,1,77,96,0},{21,1,63,102,0},{22,1,48,84,0},{24,1,68,106,0},{26,1,56,80,0},{27,1,75,98,0},{29,1,50,110,0},{31,1,62,86,0}};
const VaultPhraseNote nSlow[] = {{0,26,53,92,50},{28,24,60,84,60},{56,30,46,98,80},{88,16,65,78,30},{106,20,51,94,70}};
const VaultPhraseNote nSparse[] = {{0,7,41,116,0},{13,2,65,82,0},{24,6,58,106,20},{39,3,72,78,0},{45,9,36,112,40},{63,4,53,98,0},{74,3,67,86,0},{82,8,48,114,30}};
const VaultPhraseNote nChord[] = {{0,30,39,94,30},{0,30,58,80,30},{2,28,63,84,30},{3,27,70,72,30},{32,30,44,96,60},{33,29,60,82,60},{35,27,67,76,60},{64,30,34,92,50},{64,30,53,84,50},{66,28,62,78,50},{67,27,69,74,50},{96,30,41,90,40},{97,29,56,82,40},{98,28,65,80,40}};
#define PH(n, l) {n, int(sizeof n / sizeof *n), l}
const VaultPhrase PhraseTable[Phrases] = {PH(nBass, 32), PH(nLead, 64), PH(nSeq, 32), PH(nHit, 32), PH(nDrone, 160), PH(nKeys, 64), PH(nArp, 32), PH(nSlow, 128), PH(nSparse, 96), PH(nChord, 128)};
#undef PH
uint32_t scopes(int r) {
  auto b = [](std::initializer_list<int> l) { uint32_t m = 0; for (int k : l) m |= 1u << k; return m; };
  switch (Recipes[std::clamp(r, 0, Count - 1)].phrase) { case PhBass: return b({VqBass, VqOstinato}); case PhLead: return b({VqLead, VqOstinato}); case PhSeq: return b({VqOstinato, VqBass, VqArp}); case PhHit: return b({VqPercussion, VqOstinato}); case PhArp: return b({VqArp, VqOstinato, VqLead}); case PhSlow: return b({VqLead, VqDrone}); case PhKeys: return b({VqLead, VqArp, VqHands}); case PhSparse: return b({VqPercussion, VqLead}); case PhChord: return b({VqChords, VqHands, VqDrone}); default: return b({VqDrone}); }
}
// ---- the draws. A strand goes over whole, with its time fields, or begins from a KIND of walk as the recipes do; its interval is a recipe's
void strandOver(float *v, int s, const float *o, int from, bool pitch, bool fields = true) { for (int k = 0; k < GyKeys; ++k) if (k != GyLevel && (pitch || (k != GyPitch && k != GyFine))) v[gy(s, k)] = o[gy(from, k)]; if (fields) for (int k = 0; k < GfKeys; ++k) v[gyField(s, k)] = o[gyField(from, k)]; }
int any(const VaultParents &p, int n) { return std::min(n - 1, int(p.chance() * float(n))); }
void newWalk(float *v, int s, const VaultParents &p) {
  strandKind(v, s, any(p, int(std::size(Walks)))); auto near = [&](int k, float by) { v[gy(s, k)] = lawful(v[gy(s, k)] + (2 * p.chance() - 1) * by); }; v[gy(s, GyPoints)] = float(any(p, 19)) / (GyMost - 2); near(GyStep, .15f); near(GyWalls, .2f); near(GyTimeStep, .15f); near(GySpread, .2f); if (p.chance() < .6f) v[gy(s, GyShape)] = at(GyShapes, any(p, GyShapes)); if (p.chance() < .3f) v[gy(s, GyLaw)] = at(GyLaws, any(p, GyLaws)); if (p.chance() < .25f) v[gy(s, GyJoin)] = at(GyJoins, any(p, GyJoins)); if (p.chance() < .2f) v[gy(s, GyTurn)] = at(GyTurns, any(p, GyTurns));
}
bool alive(const float *v) {   // something in it moves, or is folded or rung: never a plain wave standing still
  for (int s = 0; s < GyStrands; ++s) if (sounds(v, s) && ((v[gy(s, GyStep)] > .05f && v[gy(s, GyWalls)] > .08f) || (v[gy(s, GyTimeStep)] > .05f && v[gy(s, GySpread)] > .08f) || v[gy(s, GyTear)] > .1f)) return true; return v[GyFold] > .15f || (ringing(v) && v[GyRing] > .3f);
}
bool redraw(float *v, int d, const VaultParents &p) {
  if (d < GyStrands) { if (!sounds(v, d)) v[gy(d, GyLevel)] = .45f + .4f * p.chance(); if (p.chance() < .55f) newWalk(v, d, p); else { const float *o = p.other(p.chance() < .5f); int from = any(p, GyStrands); while (!sounds(o, from)) from = (from + 1) % GyStrands; strandOver(v, d, o, from, false, false); } return true; }
  if (d == GyInFields) { for (int s = 0; s < GyStrands; ++s) if (sounds(v, s)) { const bool there = p.chance() < .7f; v[gyField(s, GfLength)] = there ? back(gyLength, .06f * std::pow(40.f, p.chance())) : 0.f; v[gyField(s, GfSilence)] = .2f + .5f * p.chance(); v[gyField(s, GfLeap)] = there && p.chance() < .5f ? float(1 + any(p, 5)) / 9 : 0.f; } v[GyPulse] = at(GyPulses, any(p, GyPulses)); return true; }
  return false;
}
void cross(float *v, const VaultParents &p) {
  auto whole = [&](int d, const float *o) { const auto &s = T().section[size_t(d)]; for (int k = s.first; k < s.first + s.count; ++k) if (P(k).roam > 0) v[k] = o[k]; };
  for (int s = 0; s < GyStrands; ++s) { if (!sounds(v, s)) continue; const float x = p.chance(); if (x < .4f) { const float *o = p.other(p.chance() < .5f); int from = any(p, GyStrands); while (!sounds(o, from)) from = (from + 1) % GyStrands; strandOver(v, s, o, from, false); } else if (x < .6f) newWalk(v, s, p); }
  if (p.chance() < .35f) for (int s = 1; s < GyStrands; ++s) if (!sounds(v, s)) { const float *o = p.other(true); int from = any(p, GyStrands); while (!sounds(o, from)) from = (from + 1) % GyStrands; strandOver(v, s, o, from, true); v[gy(s, GyLevel)] = .35f + .4f * p.chance(); break; }   // (one more)
  if (p.chance() < .4f) whole(GyInVoice, p.other(p.chance() < .5f)); if (p.chance() < .3f) whole(GyInBody, p.other(true)); if (p.chance() < .4f) whole(GyInMotion, p.other(p.chance() < .5f)); if (p.chance() < .12f) redraw(v, GyInFields, p);
}
bool fine(const float *v) { float sum = 0; for (int s = 0; s < GyStrands; ++s) sum += v[gy(s, GyLevel)]; return sum > .3f && alive(v); }
float rise(const float *v) { const float t = gyAttack(v[GyAttack]) * .7f; return t > .08f ? t : 0; }
std::string number(const char *f, double x) { char b[32]; std::snprintf(b, sizeof b, f, x); return b; }
std::string hertz(float h) { return h < .1f ? number("%.0f s", 1 / h) : h < 10 ? number("%.2f Hz", h) : h < 1000 ? number("%.0f Hz", h) : number("%.2f kHz", h / 1000); }
std::string seconds(float s) { return s < 1 ? number("%.0f ms", s * 1000) : number(s < 10 ? "%.2f s" : "%.1f s", s); }
std::string words(const VaultPatch &q, int k) {
  const float *v = q.v.data(), x = v[k];
  if (k < GyFields) switch (k % GyKeys) { case GyPitch: if (chained(v)) { const int n = std::clamp(int(std::lround(std::exp2(gySemis(x) / 12))), 1, 4); return n == 1 ? "ONCE" : number("%.0f TIMES", n); } return number("%+.0f SEMIS", double(gySemis(x))); case GyFine: return number("%+.1f CENTS", double(gyCents(x))); case GyPoints: return std::to_string(gyPoints(x)); case GyTear: return x < .01f ? "NONE" : number("%.1f SEMIS", double(gyTear(x))); case GySpread: return number("%.1f : 1", std::exp2(2 * double(gySpread(x)))); default: return ""; }
  if (k < GyPulse) switch ((k - GyFields) % GfKeys) { case GfLength: return x < .01f ? "NONE" : seconds(gyLength(x)); case GfLeap: return gyLeap(x) ? std::to_string(gyLeap(x)) + (gyLeap(x) == 1 ? " STEP" : " STEPS") : "NONE"; default: return ""; }
  for (int n = 0; n < 2; ++n) if (k == gyMotion(n, GmRate)) return hertz(gyRate(x));
  switch (k) { case GyCool: return seconds(gyCool(x)); case GyTune: return number("%+.0f SEMIS", double(gyTune(x))); case GyAttack: return seconds(gyAttack(x)); case GyDecay: case GyRelease: return seconds(gyDecay(x)); case GyCut: return hertz(std::min(18000.f, gyCut(x))); case GyVoiceMost: return std::to_string(1 + int(x * (GyVoices - .01f))); default: return ""; }
}
} // namespace
bool gendynThere() { return true; }
const std::vector<std::string> &gendynRecipeFaults() { return faults; }
const VaultPhrase &vaultGendynPhrase(int r) { return PhraseTable[Recipes[std::clamp(r, 0, Count - 1)].phrase]; }
const VaultMachine &vaultGendyn() {
  static const VaultMachine m = [] {
    static std::vector<VaultRecipe> r; for (auto &q : Recipes) r.push_back({q.name, q.family, "", q.phrase}); const auto &t = T(); VaultMachine k; k.name = "GENDYN"; k.maker = "AFTER XENAKIS"; k.years = "1991"; k.voices = "8 VOICES"; k.param = t.q.data(); k.params = int(t.q.size()); k.section = t.section.data(); k.sections = int(t.section.size()); k.recipe = r.data(); k.recipes = Count; k.start = gy(0, GyStep);
    k.read = read; k.place = placed; k.text = words; k.sway = sway; k.idle = idle; k.cross = cross; k.scopes = scopes; k.fixed = fixed; k.press = press; k.modulate = modulate; k.reach = 10; k.rise = rise; k.fine = fine; k.redraw = redraw; k.stick = [](const float *v, int p) { return idle(v, p) ? VaultSway{} : sway(p); }; return k; }();
  return m;
}
} // namespace amalthea
