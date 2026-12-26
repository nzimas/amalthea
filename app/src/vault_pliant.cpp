// SPDX-License-Identifier: GPL-3.0-or-later
// PLIANT's table: its three pages of controls and the 256 holes of its matrix with what each pin is, what of a patch is heard, how the draws and the
// SEQUENCER may move it, and how its recipes are written (docs/PLIANT.md). Its sound: vault_pliant_dsp.cpp; its panel: vault_pliant_ui.cpp.
#include "vault_pliant.hpp"
#include "vault_ui.hpp"
#include <cstdio>
#include <cstdlib>
#include <deque>
namespace amalthea {
const char *const plRowName[PlRows] = {"READER 1", "READER 1 SLOPE", "READER 2", "READER 2 SLOPE", "READER 3", "NOISE", "TIDE", "INPUT", "BODY A", "BODY B", "ENVELOPE", "RING", "FILTER", "SHIVER", "SMEAR", "STICK"};
const char *const plColumnName[PlColumns] = {"OUTPUT 1", "OUTPUT 2", "PUSH A", "PUSH B", "RING A", "RING B", "FILTER", "SHIVER", "SMEAR", "READER 1 PLACE", "READER 2 PLACE", "READER 3 PLACE", "BEND", "TENSION", "FRICTION", "FILTER FREQUENCY"};
const char *const plMaterialName[PlMaterials] = {"NONE", "WIRE", "DIODE", "FOLD", "DELAY", "TIMES"};
namespace {
const char *const RowId[PlRows] = {"r1", "s1", "r2", "s2", "r3", "noise", "tide", "in", "ba", "bb", "env", "ring", "flt", "shv", "smr", "sty"}, *const ColumnId[PlColumns] = {"o1", "o2", "pa", "pb", "ra", "rb", "flt", "shv", "smr", "p1", "p2", "p3", "knee", "ten", "fri", "cut"}, *const FieldId[PlFields] = {"", ".m", ".a", ".b", ".t", ".by", ".rh"};
const char *const wOff[] = {"OFF", "ON"}, *const wHole[] = {"NO PIN", "PIN"}, *const wRoute[] = {"ROUND", "TWICE", "THRICE", "FIVE", "BACK", "LEAP", "ARC", "KNOT"}, *const wWeave[] = {"PLAIN", "COIL", "MIRROR", "TANGLE"}, *const wShape[] = {"SINE", "RAMP", "SQUARE", "STEPS", "WANDER"}, *const wKind[] = {"LOW", "BAND", "HIGH", "TWIN"}, *const wVoices[] = {"1", "2", "3", "4"};
const char *const wFrom[] = {"VELOCITY", "TOUCH", "WHEEL", "HEIGHT", "INTERVAL", "CHANCE", "SINCE", "OUTPUT"}, *const wBy[] = {"NOTHING", "READER 1", "SLOPE 1", "READER 2", "SLOPE 2", "READER 3", "NOISE", "TIDE", "INPUT", "BODY A", "BODY B", "ENVELOPE", "RING", "FILTER", "SHIVER", "SMEAR", "STICK"};
const char *const wBeat[] = {"NONE", "QUARTERS", "OFF BEATS", "EIGHTHS", "THREES", "FIVES", "HALVES", "BACK BEAT", "SEVEN", "SKIP", "LEAN", "LATE", "BLOCKS", "PAIRS", "CROWD", "RARE"};
constexpr uint32_t Cap = 0xe8e6e0; constexpr int LevelOf[PlRows] = {PlWave1, PlSlope1, PlWave2, PlSlope2, PlWave3, PlNoise, PlTide, PlInput, -1, -1, PlEnvelope, PlRing, PlFilter, PlShiver, PlSmear, PlStick};
constexpr float DeepDef = .9f;
float at(int steps, int place) { return (float(place) + .5f) / float(steps); }
struct Table {
  std::deque<std::string> text; std::vector<VaultParam> q; std::vector<VaultSection> section; int cc = 0;
  const char *keep(const std::string &s) { text.push_back(s); return text.back().c_str(); }
  VaultParam &add(const char *id, const char *name, const char *label, float def, float roam) {
    static constexpr int free[] = {74, 71, 73, 75, 72, 5, 8, 9, 10, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 33, 34, 35, 36, 37, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 68, 69, 70, 76, 77, 79, 80, 81, 82, 83, 85, 86, 87, 89, 90};
    VaultParam p; p.id = id; p.name = name; p.label = label; p.section = uint8_t(section.size() - 1); p.control = VcKnob; p.def = def; p.roam = roam; p.colour = Cap; p.cc = cc < int(sizeof free / sizeof *free) ? int16_t(free[cc++]) : int16_t(-1); q.push_back(p); ++section.back().count; return q.back();
  }
  void open(const char *n) { section.push_back({n, int(q.size()), 0}); }
  void pick(const char *id, const char *name, const char *label, const char *const *words, int n, int def, float roam) { auto &p = add(id, name, label, at(n, def), roam); p.control = VcSwitch; p.steps = uint8_t(n); p.unit = VuWords; p.words = words; }
  void dial(const char *id, const char *name) { auto &p = add(id, name, "TUNE", .5f, .4f); p.notches = PlTuneSteps; p.unit = VuSemis; }
  void both(const char *id, const char *name, const char *label, float def, float roam) { add(id, name, label, def, roam).unit = VuBipolar; }
  void time(const char *id, const char *name, const char *label, float def, float roam) { add(id, name, label, def, roam).unit = VuSeconds; }
  Table() {
    for (int n = 1; n <= 3; ++n) { const std::string s = std::to_string(n), r = "READER " + s; open(keep(r)); dial(keep("t" + s), keep(r + " TUNE")); pick(keep("k" + s), keep(r + " KEYS"), "KEYS", wOff, 2, 1, 0); pick(keep("w" + s), keep(r + " ROUTE"), "ROUTE", wRoute, PlRoutes, 0, .5f); both(keep("b" + s), keep(r + " BEND"), "BEND", .5f, .9f); add(keep("l" + s), keep(r + " LEVEL"), "LEVEL", .8f, .4f); if (n < 3) add(keep("sl" + s), keep(r + " SLOPE LEVEL"), "SLOPE", .7f, .4f); else add("width", "READERS WIDTH", "WIDTH", .35f, .6f); }
    open("BODY"); pick("weave", "WEAVE", "WEAVE", wWeave, 4, 0, .5f); add("ten", "TENSION", "TENSION", .4f, .7f); add("stiff", "STIFFNESS", "STIFF", .1f, .7f); add("hard", "HARDENING", "HARDEN", .2f, .7f); add("web", "WEB", "WEB", .3f, .8f); add("fri", "FRICTION", "FRICTION", .35f, .5f); add("ret", "RETURN", "RETURN", .15f, .7f);
    open("STRIKE"); add("where", "STRIKE WHERE", "WHERE", .2f, 1); add("spread", "STRIKE SPREAD", "SPREAD", .4f, .8f); add("force", "STRIKE FORCE", "FORCE", .7f, .3f); add("scat", "STRIKE SCATTER", "SCATTER", 0, .8f); add("edge", "STRIKE EDGE", "EDGE", .3f, .9f);
    open("NOISE"); both("colour", "NOISE COLOUR", "COLOUR", .5f, 1); add("noise", "NOISE LEVEL", "LEVEL", .6f, .5f); open("TIDE"); add("rate", "TIDE RATE", "RATE", .5f, .8f).unit = VuHz; pick("shape", "TIDE SHAPE", "SHAPE", wShape, PlTideShapes, 0, .4f); add("tide", "TIDE LEVEL", "LEVEL", .8f, .4f); open("INPUT"); pick("from", "INPUT FROM", "FROM", wFrom, PlSources, PiVelocity, .2f); add("in", "INPUT LEVEL", "LEVEL", .8f, .3f); open("RING"); add("ring", "RING LEVEL", "LEVEL", .8f, .4f);
    open("ENVELOPE"); time("atk", "ATTACK", "ATTACK", .1f, .4f); time("dec", "DECAY", "DECAY", .5f, .6f); add("sus", "SUSTAIN", "SUSTAIN", .7f, .6f); time("rel", "RELEASE", "RELEASE", .45f, .5f); add("env", "ENVELOPE LEVEL", "LEVEL", .9f, .3f);
    open("DRIVE"); add("drive", "DRIVE", "DRIVE", .15f, .8f); add("fold", "FOLD", "FOLD", 0, .9f); open("FILTER"); { auto &p = add("cut", "FILTER FREQUENCY", "FREQUENCY", .75f, .7f); p.unit = VuHz; p.notches = 600; } pick("kcut", "FILTER KEYS", "KEYS", wOff, 2, 1, .2f); add("res", "FILTER RESPONSE", "RESPONSE", .25f, .8f); pick("kind", "FILTER KIND", "KIND", wKind, PlFilterKinds, 0, .4f); add("flt", "FILTER LEVEL", "LEVEL", .85f, .3f);
    open("SHIVER"); time("time", "SHIVER TIME", "TIME", .55f, .8f); add("depth", "SHIVER DEPTH", "DEPTH", .3f, .4f); both("back", "SHIVER FEEDBACK", "FEEDBACK", .5f, .8f); add("shv", "SHIVER LEVEL", "LEVEL", .8f, .3f); open("SMEAR"); time("len", "SMEAR LENGTH", "LENGTH", .45f, .7f); add("dark", "SMEAR DARKNESS", "DARK", .3f, .8f); pick("freeze", "SMEAR FREEZE", "FREEZE", wOff, 2, 0, 0); add("smr", "SMEAR LEVEL", "LEVEL", .8f, .3f);
    open("OUTPUTS"); add("lev1", "OUTPUT 1 LEVEL", "LEVEL 1", .7f, 0); add("lev2", "OUTPUT 2 LEVEL", "LEVEL 2", .7f, 0); both("pan1", "OUTPUT 1 PAN", "PAN 1", .25f, .3f); both("pan2", "OUTPUT 2 PAN", "PAN 2", .75f, .3f); open("KEYBOARD"); add("vel", "VELOCITY TO VOLUME", "VELOCITY", .5f, 0); pick("voices", "VOICES", "VOICES", wVoices, 4, 3, 0); { auto &p = add("volume", "VOLUME", "VOLUME", .7f, 0); p.cc = 78; --cc; }
    open("JOYSTICK"); add("x", "STICK, MATRIX A TO B", "A - B", 0, .8f); both("y", "STICK UP-DOWN", "STICK", .5f, .8f); add("sty", "STICK LEVEL", "LEVEL", .8f, .4f);
    open("MATRIX"); for (int f = 0; f < PlFields; ++f) for (int h = 0; h < PlHoles; ++h) {
      static const char *const n[] = {"", " MADE OF", " DEPTH A", " DEPTH B", " TIME", " BY", " RHYTHM"}, *const label[] = {"", "MADE OF", "A", "B", "TIME", "BY", "RHYTHM"}; const int r = h / PlSide, c = h % PlSide; VaultParam p; p.id = keep(std::string(RowId[r]) + ">" + ColumnId[c] + FieldId[f]); p.name = keep(std::string(plRowName[r]) + " > " + plColumnName[c] + n[f]); p.label = label[f]; p.section = uint8_t(section.size() - 1); p.colour = Cap; p.roam = .5f;
      switch (f) { case 0: p.control = VcPin; p.steps = 2; p.words = wHole; p.def = at(2, 0); break; case 1: p.control = VcSwitch; p.steps = PlMaterials; p.words = plMaterialName; p.def = at(PlMaterials, 0); break; case 2: case 3: p.control = VcKnob; p.unit = VuBipolar; p.def = DeepDef; break; case 4: p.control = VcKnob; p.unit = VuSeconds; p.def = 0; p.roam = .2f; break; case 5: p.control = VcSwitch; p.steps = PlRows + 1; p.words = wBy; p.def = at(PlRows + 1, 0); break; default: p.control = VcSwitch; p.steps = PlBeats; p.words = wBeat; p.def = at(PlBeats, 0); break; }
      q.push_back(p); ++section.back().count; }
  }
};
const Table &T() { static const Table t; return t; }
const VaultParam &P(int k) { return T().q[size_t(k)]; }
int S(const float *v, int k) { return vaultPlace(P(k), v[k]); }
int keyOf(int row) { return row < PrWave2 ? PlKeys1 : row < PrWave3 ? PlKeys2 : PlKeys3; }
void lift(float *v, int h) { for (int f = 0; f < PlFields; ++f) v[PlHole + f * PlHoles + h] = P(PlHole + f * PlHoles + h).def; }   // out it comes
void put(float *v, int h, int made, float a, float b, float t = 0, int by = 0, int beat = 0) { v[PlHole + h] = at(2, 1); v[PlMade + h] = at(PlMaterials, made); v[PlDeepA + h] = a; v[PlDeepB + h] = b; v[PlWait + h] = t; v[PlVia + h] = at(PlRows + 1, by); v[PlBeat + h] = at(PlBeats, beat); }
void same(float *v, const float *o, int h) { for (int f = 0; f < PlFields; ++f) v[PlHole + f * PlHoles + h] = o[PlHole + f * PlHoles + h]; }
void moved(VaultPatch &p, int k) {   // a hole and what its pin is made of go together
  if (!plIsPin(k)) return; const int h = plHoleOf(k); float *v = p.v.data(); const bool in = v[PlHole + h] >= .5f; const int made = S(v, PlMade + h);
  if (plIsHole(k)) { if (!in) lift(v, h); else if (!made) v[PlMade + h] = at(PlMaterials, PmWire); } else if (plFieldOf(k) == 1) { if (made) v[PlHole + h] = at(2, 1); else lift(v, h); }
}
bool spare(const float *v, int k) { return plIsPin(k) && v[PlHole + plHoleOf(k)] < .5f && v[k] == P(k).def; }
bool listed(int k) { return !plIsPin(k); }
void inputs(int row, uint32_t &c) {
  auto on = [&](std::initializer_list<int> l) { for (int k : l) c |= 1u << k; }; if (row <= PrWave3 || row == PrBodyA || row == PrBodyB) on({PcPushA, PcPushB, PcTension, PcFriction});
  switch (row) { case PrWave1: case PrSlope1: on({PcPhase1, PcRoute}); break; case PrWave2: case PrSlope2: on({PcPhase2, PcRoute}); break; case PrWave3: on({PcPhase3, PcRoute}); break; case PrRing: on({PcRingA, PcRingB}); break; case PrFilter: on({PcFilter, PcCut}); break; case PrShiver: on({PcShiver}); break; case PrSmear: on({PcSmear}); break; default: break; }
}
struct Known { uint32_t rows = 0, columns = 0; bool heard = false; explicit Known(const float *v) { heard = plHeard(v, rows, columns); } bool row(int r) const { return rows >> r & 1; } bool column(int c) const { return columns >> c & 1; } };
bool idle(const float *v, int k) {
  if (plIsPin(k)) { const int h = plHoleOf(k), made = plMade(v, h); if (!made) return true; const int f = plFieldOf(k); if (f == 2 && v[PlStickX] > .97f) return true; if (f == 3 && v[PlStickX] < .03f) return true; return !Known(v).column(h % PlSide); }
  const Known n(v); for (int r = 0; r < PlRows; ++r) if (LevelOf[r] == k) return !n.row(r); const bool one = n.row(PrWave1) || n.row(PrSlope1), two = n.row(PrWave2) || n.row(PrSlope2), three = n.row(PrWave3);
  if (k <= PlSlope1) return !one; if (k <= PlSlope2) return !two; if (k <= PlWave3) return !three; if (k <= PlEdge) return !(one || two || three || n.row(PrBodyA) || n.row(PrBodyB)) || (k == PlWeb && S(v, PlWeave) == 0) || (k == PlWeave && v[PlWeb] < .02f);
  switch (k) {
    case PlColour: return !n.row(PrNoise); case PlRate: case PlShape: return !n.row(PrTide); case PlFrom: return !n.row(PrInput); case PlDrive: case PlFold: case PlCut: case PlKeyCut: case PlResponse: case PlKind: return !n.row(PrFilter); case PlTime: case PlDepth: case PlBack: return !n.row(PrShiver); case PlLength: case PlDark: case PlFreeze: return !n.row(PrSmear);
    case PlLevel1: case PlPan1: return !n.column(PcOut1); case PlLevel2: case PlPan2: return !n.column(PcOut2); case PlVelocity: case PlVoices: return true; case PlStickY: return !n.row(PrStick) || v[PlStick] < .02f;
    case PlStickX: for (int h = 0; h < PlHoles; ++h) if (plMade(v, h) && std::fabs(v[PlDeepA + h] - v[PlDeepB + h]) > .04f) return false; return true; default: return false;
  }
}
bool slow(const float *v, int r) { return r == PrTide || r == PrBodyA || r == PrBodyB || r == PrEnvelope || r == PrStick || r == PrInput || (r <= PrWave3 && !S(v, keyOf(r))); }
bool fixed(const float *v, int k) {   // the tuning; a pin that is not there; a slow signal that turns a reader
  if (k == PlTune1 || k == PlTune2 || k == PlTune3) return S(v, k + 1) != 0; if (k == PlStickX) return true; if (!plIsPin(k)) return false; const int h = plHoleOf(k); if (!plMade(v, h)) return true; const int c = h % PlSide; return c >= PcPhase1 && c <= PcPhase3 && slow(v, h / PlSide);
}
// ---- MODULATION and the right stick: what shapes the body, colours, times; tuning, levels of the outputs, holes stay out
VaultSway sway(int k) {
  if (plIsPin(k) || P(k).steps) return {}; switch (k) {
    case PlBend1: case PlBend2: case PlBend3: return {1.6f, .22f}; case PlWave1: case PlWave2: case PlWave3: return {.5f, .14f}; case PlSlope1: case PlSlope2: return {.8f, .2f}; case PlTension: return {2, .16f}; case PlStiff: return {1, .2f}; case PlHarden: return {.8f, .25f}; case PlWeb: return {1.4f, .3f}; case PlFriction: return {1.2f, .12f}; case PlReturn: return {.7f, .2f};
    case PlWhere: return {1.6f, .4f}; case PlSpread: return {1.4f, .22f}; case PlEdge: return {1, .3f}; case PlScatter: return {.4f, .2f}; case PlColour: return {1, .3f}; case PlNoise: return {.6f, .15f}; case PlRate: return {.7f, .12f}; case PlTide: return {.7f, .2f}; case PlRing: return {.4f, .12f};
    case PlDecay: return {.7f, .14f}; case PlDrive: return {1, .2f}; case PlFold: return {1, .2f}; case PlCut: return {2.4f, .12f}; case PlResponse: return {1.2f, .2f}; case PlTime: return {.7f, .2f}; case PlBack: return {.7f, .2f}; case PlLength: return {.3f, .15f}; case PlDark: return {.4f, .2f}; case PlStickX: return {2.4f, .45f}; case PlStickY: return {1.6f, .35f}; default: return {};
  }
}
VaultSway stick(const float *v, int k) { if (!plIsPin(k)) return sway(k); const int f = plFieldOf(k); if ((f != 2 && f != 3) || !plMade(v, plHoleOf(k)) || fixed(v, k)) return {}; return {plHoleOf(k) % PlSide <= PcOut2 ? .5f : 1.6f, plHoleOf(k) % PlSide <= PcOut2 ? .08f : .18f}; }
VaultSway modulate(const float *v, int k) {
  if (k == VaultSeqTouch) return Known(v).row(PrInput) && S(v, PlFrom) == PiTouch ? VaultSway{1, .5f} : VaultSway{}; if (plIsPin(k)) { const int f = plFieldOf(k); if (f != 2 && f != 3) return {}; if (v[PlHole + plHoleOf(k)] < .5f) return {}; } else if (P(k).steps || sway(k).weight <= 0) return {};
  if (idle(v, k)) return {}; VaultSway s = stick(v, k); if (plIsPin(k)) s.weight *= .45f; if (k == PlStickX) { VaultPatch a; std::copy(v, v + PliantParams, a.v.begin()); for (float x : {0.f, 1.f}) { a.v[PlStickX] = x; if (plSlides(a.v.data()) > 45) return {}; } } s.depth *= .8f; return s;
}
float back(float (*f)(float), float want) { float a = 0, b = 1; for (int n = 0; n < 26; ++n) { const float m = (a + b) / 2; (f(m) < want ? a : b) = m; } return (a + b) / 2; }

// ---- the recipes. A knob by its travel, 0 to 100; a switch by its word; t1, t2, t3 in semitones from the key ("7st") or in Hz (then KEYS is off); `cut`
// and `rate` in Hz; times in ms or s. A pin: "row>column/column", then what it is: a depth -100 .. 100 ("40"), two for A and B ("40|-20"), its
// material, "ms N" (a DELAY's time, any other's lag), "by row", "rh RHYTHM" by its number. A bare one is a wire at 80. The rest is as the table has it.
enum : uint8_t { PhBass, PhLead, PhSeq, PhHit, PhDrone, PhSelf, PhArp, PhSlow, PhKeys, PhSparse, PhChord, Phrases };
struct PlRecipe { const char *name, *family, *text; uint8_t phrase; };
#include "vault_pliant_recipes.inc"
constexpr int Count = int(sizeof Recipes / sizeof *Recipes);
#include "vault_pliant_loudness.inc"
std::vector<std::string> faults;
int find(const char *const *l, int m, const std::string &s) { for (int k = 0; k < m; ++k) { const char *a = l[k]; size_t i = 0; while (i < s.size() && a[i] && std::tolower(a[i]) == s[i]) ++i; if (i == s.size() && !a[i]) return k; } return -1; }
void read(int n, float *v) {
  const auto &q = Recipes[n]; v[PlVolume] = n < int(sizeof PliantLoudness) ? float(PliantLoudness[n]) * .01f : .7f; auto fault = [&](const std::string &s) { faults.push_back(std::string(q.name) + ": " + s); };
  for (const char *c = q.text; *c;) {
    while (*c == ' ' || *c == ',') ++c; const char *b = c; while (*c && *c != ',') ++c; std::string t(b, c); while (!t.empty() && t.back() == ' ') t.pop_back(); if (t.empty()) continue; std::vector<std::string> w; for (size_t i = 0; i < t.size();) { const size_t e = std::min(t.find(' ', i), t.size()); if (e > i) w.push_back(t.substr(i, e - i)); i = e + 1; }
    if (const size_t p = w[0].find('>'); p != std::string::npos) {
      const int r = find(RowId, PlRows, w[0].substr(0, p)); int made = PmWire, by = 0, beat = 0; float a = 80, z = 80, ms = 0; if (r < 0) { fault("no output " + t); continue; }
      for (size_t i = 1; i < w.size(); ++i) { const auto &x = w[i]; const bool more = i + 1 < w.size(); if (const int m = find(plMaterialName, PlMaterials, x); m > 0) made = m; else if (x == "ms" && more) ms = std::strtof(w[++i].c_str(), nullptr); else if (x == "by" && more) { by = find(RowId, PlRows, w[++i]) + 1; if (!by) fault("no " + t); } else if (x == "rh" && more) { beat = std::atoi(w[++i].c_str()); if (beat < 1 || beat >= PlBeats) fault("no rhythm " + t); } else { char *e = nullptr; a = z = std::strtof(x.c_str(), &e); if (e == x.c_str()) fault("what is " + x + " in " + t); if (*e == '|') z = std::strtof(e + 1, &e); if (*e || std::fabs(a) > 100 || std::fabs(z) > 100) fault("too far: " + t); } }
      if (made == PmDelay && ms <= 0) fault("no time: " + t); const float wait = ms <= 0 ? 0 : std::clamp(back(made == PmDelay ? plWait : plLag, ms * .001f), 0.f, 1.f); std::string rest = w[0].substr(p + 1);
      while (!rest.empty()) { const size_t e = rest.find('/'); const int d = find(ColumnId, PlColumns, rest.substr(0, e)); rest = e == std::string::npos ? "" : rest.substr(e + 1); if (d < 0) { fault("no input " + t); continue; } if (plMade(v, r * PlSide + d)) fault("twice: " + t); put(v, r * PlSide + d, made, .5f + a * .005f, .5f + z * .005f, wait, by, beat); } continue;
    }
    int k = -1; for (int p = 0; p < PlHole; ++p) if (w[0] == P(p).id) k = p; if (k < 0 || w.size() != 2) { fault("no " + t); continue; } if (P(k).steps) { const int m = find(P(k).words, P(k).steps, w[1]); if (m < 0) fault("no place " + t); else v[k] = at(P(k).steps, m); continue; }
    char *e = nullptr; const float x = std::strtof(w[1].c_str(), &e); const std::string unit(e); if (e == w[1].c_str()) { fault("no number in " + t); continue; } const bool tune = k == PlTune1 || k == PlTune2 || k == PlTune3;
    if (unit == "st") { if (!tune || std::fabs(x) > 48) fault("no pitch: " + t); v[k] = .5f + x / 96; v[k + 1] = at(2, 1); } else if (unit == "hz") { if (!tune && k != PlCut && k != PlRate) fault("no Hz: " + t); v[k] = std::clamp(back(tune ? plFree : k == PlCut ? plCut : plTide, x), 0.f, 1.f); if (tune) v[k + 1] = at(2, 0); }
    else if (unit == "ms" || unit == "s") { const float s = unit == "s" ? x : x * .001f; if (P(k).unit != VuSeconds) fault("no time: " + t); v[k] = back(k == PlAttack ? plAttack : k == PlTime ? plShiver : k == PlLength ? plSmear : plFall, s); } else if (!unit.empty()) fault("what is " + t); else { if (x < 0 || x > 100) fault("too far: " + t); v[k] = x * .01f; }
  }
  const Known n2(v); if (!n2.heard) fault("nothing reaches an output"); for (int h = 0; h < PlHoles; ++h) if (plMade(v, h)) { const int r = h / PlSide, c = h % PlSide; if (!n2.column(c)) fault(std::string("a pin for nothing: ") + RowId[r] + ">" + ColumnId[c]); else if (LevelOf[r] >= 0 && v[LevelOf[r]] < .01f) fault(std::string("no level: ") + RowId[r]); }
}
// ---- what a recipe is heard with when PLAY is on: sixteenths, in C
const VaultPhraseNote nBass[] = {{0,3,36,112,0},{4,1,48,80,0},{7,2,39,98,0},{11,1,46,86,0},{14,4,34,106,0},{20,1,43,82,0},{22,3,36,102,0},{27,1,51,78,0},{29,2,41,94,0},{32,6,31,110,30},{40,1,43,84,0},{43,2,38,96,0},{47,1,50,80,0},{50,5,36,108,0},{58,1,46,84,0},{61,2,33,98,0}};
const VaultPhraseNote nLead[] = {{0,6,60,98,20},{8,2,67,84,0},{11,9,63,104,60},{24,3,58,86,0},{28,5,65,96,30},{36,2,55,82,0},{39,12,70,108,90},{55,2,62,84,0},{58,6,59,96,20},{67,5,72,102,50},{75,3,65,88,0},{80,13,56,104,90}};
const VaultPhraseNote nSeq[] = {{0,1,36,114,0},{2,1,48,82,0},{3,1,55,94,0},{5,1,43,88,0},{6,1,58,100,0},{8,1,39,108,0},{9,1,51,78,0},{11,1,63,98,0},{12,1,46,86,0},{14,1,53,102,0},{16,1,36,112,0},{17,1,60,80,0},{19,1,42,96,0},{21,1,55,90,0},{22,1,67,104,0},{24,1,48,86,0},{26,1,38,106,0},{27,1,59,82,0},{29,1,51,98,0},{30,1,45,90,0}};
const VaultPhraseNote nHit[] = {{0,2,48,118,0},{3,1,63,82,0},{6,1,55,98,0},{8,2,41,112,0},{11,1,70,78,0},{13,1,52,102,0},{16,2,48,114,0},{19,1,58,86,0},{21,1,75,94,0},{22,1,44,106,0},{25,1,61,88,0},{28,2,38,116,0},{31,1,66,80,0}};
const VaultPhraseNote nDrone[] = {{0,94,36,90,40},{96,62,41,86,80}};
const VaultPhraseNote nSelf[] = {{0,62,48,100,30},{64,62,53,96,70}};
const VaultPhraseNote nArp[] = {{0,1,48,104,0},{1,1,55,82,0},{3,1,63,96,0},{4,1,70,84,0},{6,1,65,100,0},{8,1,58,88,0},{9,1,51,80,0},{11,1,74,102,0},{12,1,67,86,0},{14,1,60,94,0},{16,1,46,106,0},{17,1,53,82,0},{19,1,62,96,0},{20,1,69,84,0},{22,1,77,100,0},{24,1,65,88,0},{25,1,58,80,0},{27,1,50,102,0},{28,1,72,86,0},{30,1,57,94,0}};
const VaultPhraseNote nSlow[] = {{0,30,48,86,40},{32,24,55,90,60},{58,22,63,82,30},{82,32,51,94,90},{116,12,58,84,40}};
const VaultPhraseNote nKeys[] = {{0,4,60,102,0},{2,4,67,82,0},{6,3,63,96,0},{12,5,58,104,0},{15,4,70,84,0},{20,3,55,98,0},{26,6,65,106,0},{28,5,74,80,0},{36,4,51,100,0},{40,3,62,88,0},{44,6,72,102,0},{52,3,57,86,0},{56,7,48,104,0},{58,5,64,82,0}};
const VaultPhraseNote nSparse[] = {{0,5,48,114,0},{13,3,65,90,0},{25,2,56,102,0},{38,8,41,112,30},{54,2,71,84,0},{63,4,51,106,0},{77,2,60,92,0},{87,6,36,114,0}};
const VaultPhraseNote nChord[] = {{0,28,43,90,30},{0,28,55,78,30},{1,27,62,82,30},{2,26,70,80,30},{32,28,39,90,50},{32,28,53,78,50},{33,27,60,82,50},{35,25,67,84,50},{64,28,46,92,40},{64,28,57,80,40},{66,26,65,82,40},{67,25,72,78,40},{96,30,41,92,70},{96,30,51,80,70},{97,29,63,84,70},{99,27,68,80,70}};
#define PH(n, l) {n, int(sizeof n / sizeof *n), l}
const VaultPhrase PhraseTable[Phrases] = {PH(nBass, 64), PH(nLead, 96), PH(nSeq, 32), PH(nHit, 32), PH(nDrone, 160), PH(nSelf, 128), PH(nArp, 32), PH(nSlow, 128), PH(nKeys, 64), PH(nSparse, 96), PH(nChord, 128)};
#undef PH
uint32_t scopes(int r) {
  auto b = [](std::initializer_list<int> l) { uint32_t m = 0; for (int k : l) m |= 1u << k; return m; };
  switch (Recipes[std::clamp(r, 0, Count - 1)].phrase) { case PhBass: return b({VqBass, VqOstinato}); case PhLead: return b({VqLead, VqOstinato}); case PhSeq: return b({VqOstinato, VqBass, VqArp}); case PhHit: return b({VqPercussion, VqOstinato}); case PhArp: return b({VqArp, VqOstinato, VqLead}); case PhSlow: return b({VqLead, VqDrone}); case PhKeys: return b({VqLead, VqArp, VqOstinato}); case PhSparse: return b({VqPercussion, VqLead}); default: return b({VqDrone}); }
}
constexpr struct { int first, last; } Module[PlRows] = {{PlTune1, PlSlope1}, {PlTune1, PlSlope1}, {PlTune2, PlSlope2}, {PlTune2, PlSlope2}, {PlTune3, PlWave3}, {PlColour, PlNoise}, {PlRate, PlTide}, {PlFrom, PlInput}, {0, -1}, {0, -1}, {PlAttack, PlEnvelope}, {PlRing, PlRing}, {PlDrive, PlFilter}, {PlTime, PlShiver}, {PlLength, PlSmear}, {PlStickY, PlStick}};
void part(float *v, const float *o, int a, int b) { if (b >= a) std::copy(o + a, o + b + 1, v + a); }
bool busy(const float *v, int r) { for (int h = 0; h < PlHoles; ++h) if (Module[h / PlSide].first == Module[r].first && plMade(v, h)) return true; return false; }
void column(float *v, const float *o, int c) {   // a column as another recipe has it, with the modules on it as long as the patch does nothing else with them
  for (int r = 0; r < PlRows; ++r) lift(v, r * PlSide + c); for (int r = 0; r < PlRows; ++r) { const int h = r * PlSide + c; if (!plMade(o, h)) continue; if (!busy(v, r)) part(v, o, Module[r].first, Module[r].last); else if (LevelOf[r] >= 0 && v[LevelOf[r]] < .1f) v[LevelOf[r]] = o[LevelOf[r]]; same(v, o, h); }
}
bool nothing(const float *v) { for (int h = 0; h < PlHoles; ++h) if (h % PlSide <= PcOut2 && plMade(v, h)) return false; return true; }
void calm(float *v) {   // nothing slides: what turns a reader slowly turns it less, then not at all
  for (int n = 0; n < 6 && plSlides(v) > 45; ++n) for (int h = 0; h < PlHoles; ++h) { const int c = h % PlSide; if (c < PcPhase1 || c > PcPhase3 || !plMade(v, h) || !slow(v, h / PlSide)) continue; if (n == 5) lift(v, h); else for (int k : {PlDeepA + h, PlDeepB + h}) v[k] = .5f + (v[k] - .5f) * .6f; }
}
// One more pin, somewhere it is heard: another way into the body, into a reader's place, into the filter
void more(float *v, const VaultParents &p, int hole = -1) {
  const Known n(v); std::vector<int> can; if (hole >= 0) can.push_back(hole); else for (int c = 0; c < PlColumns; ++c) if (n.column(c) && c != PcRingA && c != PcRingB) for (int r = 0; r < PlRows; ++r) { const int h = r * PlSide + c; if (plMade(v, h) || (c <= PcOut2 && (r == PrEnvelope || r == PrInput || r == PrStick || r == PrTide || r == PrBodyA || r == PrBodyB)) || (c >= PcPhase1 && c <= PcPhase3 && (r == PrInput || r == PrStick)) || (r >= PrFilter && r <= PrSmear && r - PrFilter == c - PcFilter)) continue; can.push_back(h); if (n.row(r)) { can.push_back(h); can.push_back(h); } } if (can.empty()) return;
  const int h = can[std::min(can.size() - 1, size_t(p.chance() * float(can.size())))], r = h / PlSide, c = h % PlSide; static constexpr int Often[] = {PmWire, PmWire, PmWire, PmDiode, PmFold, PmFold, PmDelay, PmTimes, PmTimes}; const int made = Often[std::min(8, int(p.chance() * 9))]; const bool calmly = c >= PcPhase1; float deep = calmly ? .1f + .35f * p.chance() : .45f + .4f * p.chance(); if (slow(v, r) && c >= PcPhase1 && c <= PcPhase3) deep = .08f + .06f * p.chance(); if (p.chance() < .4f) deep = -deep;
  const float a = .5f + .5f * deep, b = p.chance() < .5f ? a : std::clamp(.5f + .5f * deep * (p.chance() * 2.4f - 1), 0.f, 1.f); put(v, h, made, a, b, made == PmDelay ? .2f + .75f * p.chance() : 0, made == PmTimes || p.chance() < .2f ? 1 + std::min(PlRows - 1, int(p.chance() * PlRows)) : 0, p.chance() < .12f ? 1 + std::min(PlBeats - 2, int(p.chance() * (PlBeats - 1))) : 0);
  if (LevelOf[r] >= 0 && v[LevelOf[r]] < .2f) v[LevelOf[r]] = .7f;
}
void another(float *v, const VaultParents &p, int k) {   // one thing about a pin that is there
  const int h = plHoleOf(k), f = plFieldOf(k); auto any = [&](int n) { return std::min(n - 1, int(p.chance() * float(n))); };
  switch (f) { case 1: { const int was = plMade(v, h); v[k] = at(PlMaterials, 1 + (was + any(PlMaterials - 2)) % (PlMaterials - 1)); if (plMade(v, h) == PmDelay && v[PlWait + h] < .1f) v[PlWait + h] = .2f + .7f * p.chance(); break; } case 2: case 3: v[k] = .5f + (.05f + .4f * p.chance()) * (p.chance() < .5f ? -1.f : 1.f); break; case 4: v[k] = p.chance(); break; case 5: v[k] = at(PlRows + 1, any(PlRows + 1)); break; case 6: v[k] = at(PlBeats, any(PlBeats)); break; default: break; }
}
bool redraw(float *v, int section, const VaultParents &p) {
  if (section != P(PlHole).section) return false; const float w = p.chance();
  if (w < .4f) { const float *o = p.other(p.chance() < .4f); std::vector<int> c; for (int k = 0; k < PlColumns; ++k) for (int r = 0; r < PlRows; ++r) if (plMade(o, r * PlSide + k)) { c.push_back(k); break; } for (int n = 0; n < 3 && !c.empty(); ++n) { const int k = c[std::min(c.size() - 1, size_t(p.chance() * float(c.size())))]; for (int r = 0; r < PlRows; ++r) { lift(v, r * PlSide + k); same(v, o, r * PlSide + k); } } }
  else if (w < .75f) for (int n = 1 + int(p.chance() * 2.9f); n > 0; --n) more(v, p);
  else { std::vector<int> there; for (int h = 0; h < PlHoles; ++h) if (plMade(v, h)) there.push_back(h); for (int n = 1 + int(p.chance() * 3.9f); n > 0 && !there.empty(); --n) another(v, p, PlHole + there[std::min(there.size() - 1, size_t(p.chance() * float(there.size())))] + PlHoles * (1 + std::min(5, int(p.chance() * 6)))); }
  calm(v); return true;
}
bool redrawPin(float *v, int k, const VaultParents &p) { if (!plIsPin(k)) return false; const int h = plHoleOf(k); if (plIsHole(k) || !plMade(v, h)) { lift(v, h); more(v, p, h); } else another(v, p, k); return true; }
// A new tone out of several. The body and its strike come over together or not at all; then columns, whole; then modules
void cross(float *v, const VaultParents &p) {
  if (p.chance() < .55f) part(v, p.other(p.chance() < .5f), PlWeave, PlEdge); else { if (p.chance() < .4f) part(v, p.other(false), PlWhere, PlEdge); if (p.chance() < .3f) part(v, p.other(true), PlWeave, PlReturn); }
  for (int c : {PcPushA, PcPushB, PcRoute, PcTension, PcFriction, PcCut}) if (p.chance() < .33f) column(v, p.other(p.chance() < .4f), c); for (int c : {PcPhase1, PcPhase2, PcPhase3}) if (p.chance() < .3f) column(v, p.other(p.chance() < .6f), c); for (int c : {PcFilter, PcShiver, PcSmear}) if (p.chance() < .2f) column(v, p.other(p.chance() < .6f), c); if (p.chance() < .15f) { const float *o = p.other(true); column(v, o, PcRingA); column(v, o, PcRingB); }
  static const struct { int first, last; float often, near; } knobs[] = {{PlDrive, PlFold, .4f, .4f}, {PlCut, PlKind, .3f, .7f}, {PlRoute1, PlBend1, .35f, .3f}, {PlRoute2, PlBend2, .35f, .3f}, {PlRoute3, PlBend3, .35f, .3f}, {PlAttack, PlSustain, .35f, .9f}, {PlColour, PlColour, .4f, .3f}, {PlRate, PlShape, .35f, .3f}, {PlTime, PlBack, .3f, .4f}, {PlLength, PlDark, .3f, .6f}, {PlWidth, PlWidth, .3f, .4f}}; for (auto &q : knobs) if (p.chance() < q.often) part(v, p.other(p.chance() < q.near), q.first, q.last);
  if (p.chance() < .5f) more(v, p); if (p.chance() < .2f) more(v, p); for (int h = 0; h < PlHoles; ++h) if (plMade(v, h) && LevelOf[h / PlSide] >= 0 && v[LevelOf[h / PlSide]] < .05f) v[LevelOf[h / PlSide]] = .6f; if (nothing(v)) { put(v, plHoleOf(plPin(PrWave1, PcOut1)), PmWire, .9f, .9f); put(v, plHoleOf(plPin(PrWave1, PcOut2)), PmWire, .9f, .9f); } calm(v);
}
bool fine(const float *v) { return Known(v).heard && plSlides(v) <= 60; }
float rise(const float *v) { const float a = plAttack(v[PlAttack]); return a > .08f ? a * .7f : 0; }
std::string number(const char *f, double x) { char b[32]; std::snprintf(b, sizeof b, f, x); return b; }
std::string hertz(float h) { return h < .1f ? number("%.0f s", 1 / h) : h < 10 ? number("%.2f Hz", h) : h < 1000 ? number("%.0f Hz", h) : number("%.2f kHz", h / 1000); }
std::string seconds(float s) { return s < .1f ? number(s < .01f ? "%.1f ms" : "%.0f ms", s * 1000) : number(s < 1 ? "%.2f s" : "%.1f s", s); }
std::string words(const VaultPatch &q, int k) {
  const float *v = q.v.data(), x = v[k]; if (plIsPin(k)) { if (plFieldOf(k) != 4) return ""; if (plMade(v, plHoleOf(k)) == PmDelay) return seconds(plWait(x)); const float l = plLag(x); return l <= 0 ? "AT ONCE" : seconds(l); }
  switch (k) {
    case PlTune1: case PlTune2: case PlTune3: { if (!S(v, k + 1)) return hertz(plFree(x)); const float st = plSemis(x); return std::fabs(st) < .05f ? "UNISON" : std::fabs(st / 12 - std::round(st / 12)) < .004f ? number("%+.0f OCT", std::round(st / 12)) : number("%+.1f SEMIS", st); }
    case PlCut: return hertz(plCut(x)); case PlRate: return hertz(plTide(x)); case PlAttack: return seconds(plAttack(x)); case PlDecay: case PlRelease: return seconds(plFall(x)); case PlTime: return seconds(plShiver(x)); case PlLength: return seconds(plSmear(x));
    case PlPan1: case PlPan2: { const int p = int(std::lround((x - .5f) * 200)); return !p ? "CENTRE" : (p < 0 ? "L " : "R ") + std::to_string(std::abs(p)); } case PlColour: return x < .02f ? "DARK" : x > .98f ? "LIGHT" : std::fabs(x - .5f) < .015f ? "WHITE" : ""; case PlStickX: return x < .005f ? "A" : x > .995f ? "B" : ""; default: return "";
  }
}
} // namespace
bool plHeard(const float *v, uint32_t &rows, uint32_t &columns) {
  uint8_t there[PlHoles]; int n = 0; for (int h = 0; h < PlHoles; ++h) if (plMade(v, h)) there[n++] = uint8_t(h);
  rows = columns = 0; bool any = false; for (int k = 0; k < 2; ++k) if (v[PlLevel1 + k] > .05f) columns |= 1u << (PcOut1 + k); auto on = [&](int r) { rows |= 1u << r; inputs(r, columns); if (r == PrInput && S(v, PlFrom) == PiOutput) columns |= 3; };
  for (uint32_t a = 0, b = 0; a != rows || b != columns || !any;) { a = rows; b = columns; for (int k = 0; k < n; ++k) { const int r = there[k] / PlSide, c = there[k] % PlSide; if (!(columns >> c & 1)) continue; any |= c <= PcOut2; on(r); if (const int by = plBy(v, there[k])) on(by - 1); } if (a == rows && b == columns) break; } return any;
}
float plSlides(const float *v) {   // a turn's share the signal takes the reader, times how often it goes there and back, against middle C
  float worst = 0; for (int c = PcPhase1; c <= PcPhase3; ++c) { float sum = 0; const int reader = c == PcPhase1 ? int(PrWave1) : c == PcPhase2 ? int(PrWave2) : int(PrWave3); if (!S(v, keyOf(reader))) continue;
    for (int r = 0; r < PlRows; ++r) { const int h = r * PlSide + c; if (!plMade(v, h) || !slow(v, r) || r == PrInput) continue; float hz = 2; if (r == PrTide) { hz = plTide(v[PlRate]); if (S(v, PlShape) == PtSquare || S(v, PlShape) == PtSteps) hz = 0; } else if (r == PrBodyA || r == PrBodyB) hz = 1.5f + 30 * v[PlTension] * v[PlTension]; else if (r == PrEnvelope) hz = .16f / std::min(plAttack(v[PlAttack]) + .003f, plFall(v[PlDecay]) * .4f); else if (r <= PrWave3) { hz = plFree(v[keyOf(r) - 1]) * 2; if (hz > 50) continue; }
      const float a = 2 * v[PlDeepA + h] - 1, b = 2 * v[PlDeepB + h] - 1, x = v[PlStickX], d = a + (b - a) * x, l = LevelOf[r] >= 0 ? v[LevelOf[r]] : 1.f, lag = plMade(v, h) == PmDelay ? 0 : plLag(v[PlWait + h]); if (r == PrEnvelope && hz > 25) continue; sum += d * d * l * l * hz / std::sqrt(1 + 39 * hz * hz * lag * lag); }
    worst = std::max(worst, 1200 * std::log2(1 + 6.283f * sum / 261.6f)); } return worst;
}
int plPage(int k) { return k >= PlStickX ? 1 : k >= PlAttack ? 2 : 0; }
void plPlace(int k, float &x, float &y) {
  if (plIsHole(k)) { x = 152 + 36 * float((k - PlHole) % PlSide); y = 875 + 36 * float((k - PlHole) / PlSide); return; } if (plIsPin(k)) { const int f = plFieldOf(k); static constexpr float X[] = {0, 800, 800, 944, 800, 944, 944}, Y[] = {0, 902, 968, 968, 1034, 902, 1034}; x = X[f]; y = Y[f]; return; }
  static const struct { int k; float x, y; } put[] = {{PlTune1, 66, 128}, {PlKeys1, 150, 128}, {PlRoute1, 230, 128}, {PlBend1, 318, 128}, {PlWave1, 392, 128}, {PlSlope1, 464, 128}, {PlTune2, 66, 297}, {PlKeys2, 150, 297}, {PlRoute2, 230, 297}, {PlBend2, 318, 297}, {PlWave2, 392, 297}, {PlSlope2, 464, 297}, {PlTune3, 66, 466}, {PlKeys3, 150, 466}, {PlRoute3, 230, 466}, {PlBend3, 318, 466}, {PlWave3, 392, 466}, {PlWidth, 464, 466},
    {PlWeave, 555, 336}, {PlTension, 640, 336}, {PlStiff, 707, 336}, {PlHarden, 774, 336}, {PlWeb, 841, 336}, {PlFriction, 908, 336}, {PlReturn, 980, 336}, {PlWhere, 560, 472}, {PlSpread, 664, 472}, {PlForce, 768, 472}, {PlScatter, 872, 472}, {PlEdge, 976, 472}, {PlColour, 64, 640}, {PlNoise, 160, 640}, {PlRate, 296, 640}, {PlShape, 394, 640}, {PlTide, 492, 640}, {PlFrom, 646, 640}, {PlInput, 766, 640}, {PlRing, 930, 640},
    {PlAttack, 74, 1572}, {PlDecay, 192, 1572}, {PlSustain, 310, 1572}, {PlRelease, 428, 1572}, {PlEnvelope, 546, 1572}, {PlDrive, 74, 1741}, {PlFold, 192, 1741}, {PlCut, 366, 1741}, {PlKeyCut, 484, 1741}, {PlResponse, 602, 1741}, {PlKind, 756, 1741}, {PlFilter, 910, 1741}, {PlTime, 74, 1910}, {PlDepth, 192, 1910}, {PlBack, 310, 1910}, {PlShiver, 428, 1910}, {PlLength, 586, 1910}, {PlDark, 704, 1910}, {PlFreeze, 806, 1910}, {PlSmear, 910, 1910},
    {PlLevel1, 74, 2084}, {PlLevel2, 192, 2084}, {PlPan1, 310, 2084}, {PlPan2, 428, 2084}, {PlVelocity, 586, 2084}, {PlVoices, 730, 2084}, {PlVolume, 910, 2084}, {PlStickX, 806, 1412}, {PlStickY, 752, 1290}, {PlStick, 962, 1290}};
  for (auto &q : put) if (q.k == k) { x = q.x; y = q.y; return; } x = y = 0;
}
int plAcross(int k, int d) {
  if (plIsHole(k)) { const int r = (k - PlHole) / PlSide, c = (k - PlHole) % PlSide + d; return c < 0 ? k : c < PlSide ? plPin(r, c) : r < 7 ? k + PlHoles : PlStickY; }
  static constexpr int Walk[] = {1, 5, 2, 3, 4, 6}; if (plIsPin(k)) { const int h = plHoleOf(k), f = plFieldOf(k); int i = 0; while (Walk[i] != f) ++i; i += d; return i < 0 ? PlHole + h : i > 5 ? PlStickY : PlHole + Walk[i] * PlHoles + h; }
  if (k >= PlStickX) { static constexpr int Row[] = {PlStickY, PlStick, PlStickX}; int i = k == PlStickY ? 0 : k == PlStick ? 1 : 2; i += d; return i < 0 ? plPin(11, PlSide - 1) : i > 2 ? k : Row[i]; }
  const int first = k >= PlAttack ? int(PlAttack) : 0, last = k >= PlAttack ? int(PlVolume) : int(PlRing); return k + d < first ? last : k + d > last ? first : k + d;   // (round its own page)
}
int plDown(int k, int d) {
  if (plIsHole(k)) { const int r = (k - PlHole) / PlSide + d, c = (k - PlHole) % PlSide; if (r >= 0 && r < PlSide) return plPin(r, c); }
  if (plIsPin(k) && !plIsHole(k)) { const int h = plHoleOf(k), f = plFieldOf(k); static constexpr int Under[] = {0, 2, 4, 6, 0, 3, 0}, Over[] = {0, 0, 1, 5, 2, 0, 3}; const int to = d > 0 ? Under[f] : Over[f]; return to ? PlHole + to * PlHoles + h : d > 0 ? PlStickY : PlHole + h; }
  float x, y; plPlace(k, x, y); if (k == PlStickY || k == PlStick) return d > 0 ? int(PlStickX) : plPin(9, PlSide - 1); if (d > 0 && plPage(k) == 0 && y > 600) return plPin(0, std::clamp(int(std::lround((x - 152) / 36)), 0, PlSide - 1)); if (d < 0 && plPage(k) == 2 && y < 1600) return plPin(PlSide - 1, std::clamp(int(std::lround((x - 152) / 36)), 0, PlSide - 1));
  int best = k; float score = 1e9f; for (int q = 0; q < PlHole; ++q) { if (q == k || (plPage(q) == 1 && !(k == PlStickX && d < 0))) continue; float u, w; plPlace(q, u, w); const float off = (w - y) * float(d); if (off < 30) continue; const float s = off + std::fabs(u - x) * .9f; if (s < score) { score = s; best = q; } } return best;
}
namespace {
int press(int k) { return plIsHole(k) ? k + PlHoles : k; }
int home(int k) { return plIsPin(k) && !plIsHole(k) ? PlHole + plHoleOf(k) : -1; }
int skip(const float *v, int k, int d) { if (!plIsPin(k)) return -1; const int h = plHoleOf(k); for (int n = 1; n < PlHoles; ++n) { const int o = (h + d * n + PlHoles) % PlHoles; if (v[PlHole + o] >= .5f) return k - h + o; } return -1; }
} // namespace
bool pliantThere() { return true; }
const std::vector<std::string> &pliantRecipeFaults() { return faults; }
const VaultPhrase &vaultPliantPhrase(int r) { return PhraseTable[Recipes[std::clamp(r, 0, Count - 1)].phrase]; }
const VaultMachine &vaultPliant() {
  static const VaultMachine m = [] {
    static std::vector<VaultRecipe> r; for (auto &q : Recipes) r.push_back({q.name, q.family, "", q.phrase}); static std::vector<VaultSection> s; const auto &t = T();
    s = t.section;
    VaultMachine k; k.name = "PLIANT"; k.maker = "AMALTHEA"; k.years = "2026"; k.voices = "4 VOICES"; k.param = t.q.data(); k.params = int(t.q.size()); k.section = s.data(); k.sections = int(s.size()); k.recipe = r.data(); k.recipes = Count; k.start = PlTension; k.read = read; k.moved = moved; k.place = plPlace; k.text = words; k.sway = sway; k.idle = idle; k.cross = cross; k.scopes = scopes; k.fixed = fixed; k.row = plDown; k.across = plAcross; k.press = press; k.modulate = modulate; k.fine = fine; k.reach = 8; k.rise = rise;
    k.spare = spare; k.listed = listed; k.redraw = redraw; k.redrawPin = redrawPin; k.stick = stick; k.skip = skip; k.back = home; return k; }();
  return m;
}
} // namespace amalthea
