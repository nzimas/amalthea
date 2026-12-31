// SPDX-License-Identifier: GPL-3.0-or-later
// ACXEL's table: a section for every display of the Grapher, its keys and then its curves; how the hand goes over them; what of a patch is heard; how
// the draws and the SEQUENCER may move it; how its recipes are written (docs/ACXEL.md). Sound: vault_acxel_dsp.cpp; Grapher: vault_acxel_ui.cpp.
#include "vault_acxel.hpp"
#include "vault_acxel_kept.hpp"
#include "vault_ui.hpp"
#include <cstdio>
#include <cstdlib>
#include <deque>
namespace amalthea {
namespace {
const char *const wSwap[] = {"SWAP", "SWEEP", "DRIFT", "GRAFT"}, *const wCount[] = {"16", "32", "48", "64", "96", "128"}, *const wWay[] = {"FORWARD", "BACKWARD", "PENDULUM", "SCRAMBLE", "STILL"}, *const wRound[] = {"ONCE", "ROUND"}, *const wGrid[] = {"STEPPED", "SMOOTH"}, *const wCeiling[] = {"PILE", "MUTE", "FOLD"};
const char *const wSpectra[] = {"FAS", "DAS-I", "DAS-P"}, *const wTuning[] = {"DRAWN", "HARMONIC", "KEY"}, *const wConverter[] = {"CLEAN", "1987"}, *const wCards[] = {"1", "2"}, *const wVelMode[] = {"BLEND", "SWITCH"}, *const wKind[] = {"LOW 24", "LOW 12", "BAND", "HIGH", "OFF"}, *const wTo[] = {"PITCH", "VOLUME", "FILTER", "FM", "COLOR", "BEAT", "MORPH", "PLACE", "INT", "TILT"};
constexpr uint32_t Red = 0xe8332a, Bright = 0xe8e6e0;
float at(int steps, int place) { return (float(place) + .5f) / float(steps); }
struct Table {
  std::deque<std::string> text; std::vector<VaultParam> q; std::vector<VaultSection> section; std::vector<const char *> sounds, waves; int cc = 0;
  const char *keep(const std::string &s) { text.push_back(s); return text.back().c_str(); }
  VaultParam &add(const std::string &id, const std::string &name, const char *label, float def, float roam, bool numbered = true) {
    static constexpr int free[] = {74, 71, 73, 75, 72, 5, 8, 9, 10, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 33, 34, 35, 36, 37, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 68, 69, 70, 76, 77, 79, 80, 81, 82, 83, 85, 86, 87, 89, 90};
    VaultParam p; p.id = keep(id); p.name = keep(name); p.label = label; p.section = uint8_t(section.size() - 1); p.control = VcKnob; p.def = def; p.roam = roam; p.colour = numbered ? Bright : Red; p.cc = numbered && cc < int(sizeof free / sizeof *free) ? int16_t(free[cc++]) : int16_t(-1); q.push_back(p); ++section.back().count; return q.back();
  }
  void open(const char *n) { section.push_back({n, int(q.size()), 0}); }
  VaultParam &pick(const char *id, const std::string &name, const char *label, const char *const *words, int n, int def, float roam) { auto &p = add(id, name, label, at(n, def), roam); p.control = VcSwitch; p.steps = uint8_t(n); p.unit = VuWords; p.words = words; return p; }
  VaultParam &both(const char *id, const std::string &name, const char *label, float def, float roam) { auto &p = add(id, name, label, def, roam); p.unit = VuBipolar; return p; }
  VaultParam &time(const std::string &id, const std::string &name, const char *label, float def, float roam) { auto &p = add(id, name, label, def, roam); p.unit = VuSeconds; return p; }
  void points(const std::string &id, const std::string &name, float (*def)(int), float roam, bool both = false) { for (int k = 0; k < AxPoints; ++k) { auto &p = add(id + std::to_string(k + 1), name + " " + std::to_string(k + 1), "", def(k), roam, false); p.control = VcLever; p.unit = both ? VuBipolar : VuPercent; } }
  void envelope(const std::string &id, const std::string &name, float time_, int hold, int loop) { time(id + "t", name + " TIME", "TIME", time_, .5f); for (int k = 0; k < 2; ++k) { auto &p = add(id + (k ? "l" : "h"), name + (k ? " LOOP FROM" : " SUSTAIN"), k ? "LOOP" : "SUSTAIN", at(33, k ? loop : hold), .15f); p.control = VcSwitch; p.steps = 33; p.unit = VuWords; } }
  void shapes(const std::string &id, const std::string &name, float (*def)(int), bool both = false) { points(id + "s", name + " SOFT", def, .3f, both); points(id + "h", name + " HARD", def, .3f, both); }
  Table() {
    sounds.push_back("CELLS"); for (int k = 0; k < AxModels; ++k) sounds.push_back(axModelName(k)); sounds.push_back("MINE"); for (int k = 0; k <= AxWaves; ++k) waves.push_back(axWaveName(k));
    open("SOUND"); pick("a", "SOUND A", "SOUND A", sounds.data(), AxSoundPlaces, 0, .4f); pick("b", "SOUND B", "SOUND B", sounds.data(), AxSoundPlaces, 0, .4f); add("morph", "MORPH A TO B", "MORPH", 0, .9f); pick("swap", "MORPH BY", "MORPH BY", wSwap, AxSwaps, 0, .4f); pick("count", "CELLS OF A SOUND", "CELLS", wCount, 6, 3, .2f); add("breed", "BREED", "BREED", 0, .5f);
    pick("way", "DIRECTION", "DIRECTION", wWay, AxWays, 0, .3f); add("from", "PLACE", "PLACE", 0, .4f); pick("round", "ROUND", "PLAYS", wRound, 2, 1, .2f); { auto &p = add("len", "LENGTH", "LENGTH", .5f, .5f); p.notches = 160; } pick("grid", "MOMENTS", "MOMENTS", wGrid, 2, 0, .1f); pick("top", "CEILING", "CEILING", wCeiling, AxCeilings, 0, .1f);
    open("CELLS"); pick("das", "SPECTRA", "SPECTRA", wSpectra, AxSpectraKinds, 0, .3f); add("range", "DAS RANGE", "RANGE", .25f, .4f); both("stretch", "STRETCH", "STRETCH", .5f, .2f); both("tilt", "TILT", "TILT", .5f, .8f); add("stag", "STAGGER", "STAGGER", 0, .5f); add("width", "WIDTH", "WIDTH", .35f, .5f);
    pick("tuning", "TUNING", "TUNING", wTuning, AxTunings, 0, .15f); add("pull", "TUNING PULL", "PULL", 1, .2f); { auto &p = both("tune", "TUNE", "TUNE", .5f, 0); p.unit = VuSemis; p.notches = 480; } pick("conv", "CONVERTER", "CONVERTER", wConverter, 2, 1, 0); pick("cards", "CARDS", "CARDS", wCards, 2, 0, 0); { auto &p = add("voices", "VOICES", "VOICES", 1, 0); p.notches = 15; }
    open("AMP"); points("a", "CELL AMP", [](int k) { return std::sqrt(1.f / float(k + 1)); }, .8f); open("INT"); for (int k = 0; k < AxCells; ++k) { auto &p = add("i" + std::to_string(k + 1), "CELL INT " + std::to_string(k + 1), "", at(32, k), .2f, false); p.control = VcSwitch; p.steps = 32; p.unit = VuWords; }
    open("BEAT"); points("b", "CELL BEAT", [](int) { return .5f; }, .12f, true); open("PHASE"); points("p", "CELL PHASE", [](int) { return 0.f; }, .4f); open("WAVE"); for (int k = 0; k < AxCells; ++k) { auto &p = add("w" + std::to_string(k + 1), "CELL WAVE " + std::to_string(k + 1), "", at(AxWaves + 1, 0), .2f, false); p.control = VcSwitch; p.steps = AxWaves + 1; p.unit = VuWords; p.words = waves.data(); }
    open("DRAWN WAVE"); points("d", "WAVE", [](int k) { return .5f + .5f * std::sin(6.2831853f * (float(k) + .5f) / AxPoints); }, .6f, true); auto flat = [](int) { return 1.f; }; auto half = [](int) { return .5f; }; auto fall = [](int k) { return std::pow(1 - float(k) / (AxPoints - 1), 1.6f); };
    open("CELL VOLUME"); envelope("v", "CELL VOLUME", .5f, 0, 0); for (int z = 0; z < AxZones; ++z) { static const char *const n[] = {"LOW", "LOW MIDDLE", "HIGH MIDDLE", "HIGH"}; shapes("v" + std::to_string(z + 1), std::string(n[z]) + " CELLS", fall); }
    open("CELL PITCH"); envelope("q", "CELL PITCH", .5f, 0, 0); for (int z = 0; z < AxBends; ++z) shapes("q" + std::to_string(z + 1), z ? "HIGH CELLS PITCH" : "LOW CELLS PITCH", half, true);
    open("VOL"); envelope("e", "VOL", .5f, 0, 0); time("rel", "RELEASE", "RELEASE", .5f, .4f); add("vel", "VELOCITY TO VOL", "VELOCITY", .6f, 0); pick("velm", "SOFT AND HARD", "SOFT-HARD", wVelMode, 2, 0, .1f); shapes("e", "VOL", fall);
    open("FILTER"); envelope("f", "FL", .5f, 0, 0); both("fd", "FL DEPTH", "DEPTH", .5f, .5f); pick("kind", "FILTER", "FILTER", wKind, AxFilterKinds, 0, .15f); add("cut", "FREQUENCY", "FREQUENCY", 1, .4f).unit = VuHz; add("res", "RESONANCE", "RESONANCE", .15f, .5f); both("keys", "FILTER KEYS", "KEYS", .75f, .1f); shapes("f", "FL", fall);
    open("FM"); envelope("m", "FM", .45f, 0, 0); q[size_t(AxFmTime)].label = "DUR"; time("mdel", "FM DELAY", "DEL", 0, .3f); add("index", "FM INDEX", "INDEX", 0, .5f); { auto &p = add("ratio", "FM RATIO", "RATIO", .0625f, .1f); p.notches = 1600; } shapes("m", "FM", fall);
    open("COLOR"); envelope("c", "COLOR", .5f, 0, 0); both("cd", "COLOR DEPTH", "DEPTH", .5f, .6f); both("colour", "COLOR", "AMOUNT", .5f, .6f); add("centre", "COLOR CENTRE", "CENTRE", .2f, .8f); add("narrow", "COLOR NARROW", "NARROW", .4f, .6f); shapes("c", "COLOR", fall);
    for (int n = 0; n < 2; ++n) { const std::string s = n ? "y" : "x", w = n ? "LFO 2" : "LFO 1"; open(n ? "LFO 2" : "LFO 1"); add(s + "r", w + " RATE", "RATE", n ? .3f : .77f, .5f).unit = VuHz; add(s + "d", w + " DEPTH", "DEPTH", 0, .5f); pick(keep(s + "to"), w + " TO", "TO", wTo, AxTargets, n ? int(TgFilter) : int(TgPitch), .2f); time(s + "t", w + " FADE IN", "ENV TIME", .3f, .3f); points(s + "w", w + " WAVE", [](int k) { return .5f + .5f * std::sin(6.2831853f * (float(k) + .5f) / AxPoints); }, .3f, true); points(s + "e", w + " ENVELOPE", [](int k) { return std::min(1.f, float(k) / 12); }, .2f); }
    open("PLAY"); both("touch", "TOUCH", "TOUCH", .7f, 0); pick("touchto", "TOUCH TO", "TOUCH TO", wTo, AxTargets, TgFilter, 0); both("wheel", "WHEEL", "WHEEL", .85f, 0); pick("wheelto", "WHEEL TO", "WHEEL TO", wTo, AxTargets, TgMorph, 0); { auto &p = add("volume", "VOLUME", "VOLUME", .7f, 0); p.cc = 78; }
    (void)flat;
  }
};
const Table &T() { static const Table t; return t; }
const VaultParam &P(int k) { return T().q[size_t(k)]; }
int S(const float *v, int k) { return vaultPlace(P(k), v[k]); }
int displayOf(int k) { return P(k).section; }
constexpr int KeysOf[AxDisplays] = {12, 12, 0, 0, 0, 0, 0, 0, 3, 3, 6, 8, 6, 7, 4, 4, 5}, Above[AxDisplays] = {6, 6, 0, 0, 0, 0, 0, 0, 3, 3, 3, 4, 4, 4, 4, 4, 5};
} // namespace
int axKeysOf(int d, int &first) { first = T().section[size_t(d)].first; return KeysOf[d]; }
int axRows(int d) { return (T().section[size_t(d)].count - KeysOf[d]) / AxPoints; }
int axHome(int d) { return axRows(d) < 2 || d == AdLfo1 || d == AdLfo2 ? 0 : 1; }   // (an envelope: the hard shape, which recipes are written in)
int axRowOf(int k) { const int d = displayOf(k), at = k - T().section[size_t(d)].first - KeysOf[d]; return at < 0 ? -1 : at / AxPoints; }
int axColumnOf(int k) { const int d = displayOf(k), at = k - T().section[size_t(d)].first; return at < KeysOf[d] ? at : (at - KeysOf[d]) % AxPoints; }
namespace {
int point(int d, int row, int column) { return T().section[size_t(d)].first + KeysOf[d] + row * AxPoints + column; }
// ---- the hand. LEFT / RIGHT a key or a column; FUNC + UP / DOWN keys above, curve, keys below; ENTER on a point the same one of the next curve
void placed(int k, float &x, float &y) {
  const int d = displayOf(k), c = axColumnOf(k); if (axRowOf(k) >= 0) { x = 64 + 28 * (float(c) + .5f); y = 340; return; } const int above = Above[d]; const bool top = c < above; const int n = top ? above : KeysOf[d] - above, i = top ? c : c - above; const float w = 1000.f / float(std::max(n, 4)); x = 12 + (float(i) + .5f) * w; y = top ? 82 : 606;
}
int across(int k, int d) {
  const int s = displayOf(k), c = axColumnOf(k), row = axRowOf(k); if (row >= 0) return point(s, row, (c + d + AxPoints) % AxPoints); const int first = T().section[size_t(s)].first, n = KeysOf[s]; return first + (c + d + n) % n;
}
int row(int k, int d) {
  const int s = displayOf(k), c = axColumnOf(k), r = axRowOf(k), first = T().section[size_t(s)].first, above = Above[s], n = KeysOf[s], rows = axRows(s); auto near = [&](int a, int b) { float x, y, u, w; placed(k, x, y); int best = a; float far = 1e9f; for (int q = a; q < b; ++q) { placed(q, u, w); if (std::fabs(u - x) < far) { far = std::fabs(u - x); best = q; } } return best; }; auto column = [&] { float x, y; placed(k, x, y); return std::clamp(int((x - 64) / 28), 0, AxPoints - 1); };
  if (r >= 0) { if (d < 0) return n ? near(first, first + above) : k; return n > above ? near(first + above, first + n) : n ? near(first, first + above) : k; }
  if (c < above) return d > 0 ? rows ? point(s, axHome(s), column()) : n > above ? near(first + above, first + n) : k : n > above ? near(first + above, first + n) : rows ? point(s, axHome(s), column()) : k; return d < 0 ? rows ? point(s, axHome(s), column()) : near(first, first + above) : near(first, first + above);
}
int press(int k) { const int r = axRowOf(k), d = displayOf(k); return r < 0 || axRows(d) < 2 ? k : point(d, (r + 1) % axRows(d), axColumnOf(k)); }
int skip(const float *, int k, int d) { const int r = axRowOf(k), s = displayOf(k); return r < 0 || r + d < 0 || r + d >= axRows(s) ? -1 : point(s, r + d, axColumnOf(k)); }
// AMP weighs a sound's cells too, by the harmonic they are nearest. As it starts it is a falling curve, for drawn cells: a sound chosen then is heard as it is
void moved(VaultPatch &p, int k) {
  float *v = p.v.data();
  if (k != AxSoundA && k != AxSoundB) return; const bool tape = S(v, AxSoundA) || S(v, AxSoundB); bool first = true, flat = true; for (int c = 0; c < AxCells; ++c) { first &= v[AxAmp + c] == P(AxAmp + c).def; flat &= v[AxAmp + c] == 1; }
  if (tape && first) std::fill(v + AxAmp, v + AxAmp + AxCells, 1.f); else if (!tape && flat) for (int c = 0; c < AxCells; ++c) v[AxAmp + c] = P(AxAmp + c).def;
}
void taken(float *v, int) { std::fill(v + AxAmp, v + AxAmp + AxCells, 1.f); }
int takes(int k) { return k == AxSoundA ? 0 : k == AxSoundB ? 1 : -1; }

// ---- what is heard
bool drawnCells(const float *v) { return !S(v, AxSoundA) || (!S(v, AxSoundB) && v[AxMorph] > .01f); }
bool sounds(const float *v) { return S(v, AxSoundA) || (S(v, AxSoundB) && v[AxMorph] > .01f); }
bool idle(const float *v, int k) {
  const int d = displayOf(k), key = axRowOf(k) < 0 ? axColumnOf(k) : -1; const bool tape = sounds(v); if (k == AxVolume || k == AxVoiceMost || k == AxCards) return true;
  switch (d) {
    case AdSound: if (k == AxSoundB || k == AxMorph || k == AxSwap) return !S(v, AxSoundA) && !S(v, AxSoundB); if (k == AxCount || k == AxWay || k == AxRound || k == AxLength || k == AxFrom) return !tape; return false;
    case AdCells: if (k == AxRange) return S(v, AxSpectra) == SkFas; if (k == AxPull) return S(v, AxTuning) == TuDrawn; return false;
    case AdPhase: return !drawnCells(v); case AdDrawn: for (int c = 0; c < AxCells; ++c) if (S(v, AxWave + c) == AxWaves) return false; return true; case AdWave: case AdAmp: case AdInt: case AdBeat: return d != AdAmp && !tape && v[AxAmp + axColumnOf(k)] < .03f;
    case AdCellVolume: return S(v, AxSpectra) == SkFas; case AdCellPitch: return S(v, AxSpectra) == SkFas || v[AxRange] < .02f; case AdFilter: if (S(v, AxKind) == FkOff) return k != AxKind; return (key < 0 || k <= AxFlLoop) && std::fabs(v[AxFlDepth] - .5f) < .01f; case AdFm: return k != AxIndex && v[AxIndex] < .02f;
    case AdColour: if (std::fabs(v[AxColour] - .5f) < .01f) return k != AxColour; return (key < 0 || k <= AxCoLoop) && std::fabs(v[AxCoDepth] - .5f) < .01f; case AdLfo1: case AdLfo2: return v[axLfo(d - AdLfo1, AlDepth)] < .02f && k != axLfo(d - AdLfo1, AlDepth); default: return false;
  }
}
bool slides(const float *v) {   // cells gliding far enough to be heard as a siren
  if (S(v, AxSpectra) != SkDasP) return false; const float reach = axRange(v[AxRange]); float far = 0; for (int z = 0; z < AxBends; ++z) for (int k = 1; k < AxPoints; ++k) far = std::max(far, std::fabs(v[AxCp + (z * AxShapes + 1) * AxPoints + k] - v[AxCp + (z * AxShapes + 1) * AxPoints + k - 1])); return reach * far > .12f;
}
bool fixed(const float *, int k) { return k == AxTune || (displayOf(k) == AdInt) || k == AxStretch || k == AxRatio; }
bool spare(const float *v, int k) { return axRowOf(k) >= 0 && v[k] == P(k).def; }
bool listed(int k) { return axRowOf(k) < 0; }
int drawnPlaces(int k) { return k == AxSoundA || k == AxSoundB ? AxSoundPlaces - 1 : P(k).steps; }
VaultSway sway(int k) {
  if (axRowOf(k) >= 0) return displayOf(k) == AdAmp ? VaultSway{.16f, .3f} : displayOf(k) == AdBeat ? VaultSway{.05f, .06f} : VaultSway{};
  switch (k) { case AxMorph: return {2.4f, .4f}; case AxBreed: return {.4f, .3f}; case AxFrom: return {1, .3f}; case AxLength: return {.3f, .08f}; case AxRange: return {.6f, .15f}; case AxStretch: return {.25f, .03f}; case AxTilt: return {2, .16f}; case AxWidth: return {.4f, .3f}; case AxPull: return {.5f, .4f}; case AxCut: return {1.8f, .14f}; case AxRes: return {.8f, .2f}; case AxFlDepth: return {.7f, .15f}; case AxIndex: return {1.4f, .12f}; case AxCentre: return {1.8f, .35f}; case AxNarrow: return {.8f, .3f}; case AxColour: return {.8f, .2f}; case AxRelease: return {.4f, .14f}; case AxCvTime: return {.7f, .14f}; case AxStagger: return {.4f, .15f}; default: break; }
  for (int n = 0; n < 2; ++n) { if (k == axLfo(n, AlRate)) return {.6f, .12f}; if (k == axLfo(n, AlDepth)) return {.8f, .2f}; } return {};
}
VaultSway modulate(const float *v, int k) {
  if (k == VaultSeqTouch) return std::fabs(v[AxTouch] - .5f) > .05f ? VaultSway{1, .5f} : VaultSway{}; if (P(k).steps || idle(v, k)) return {}; VaultSway s = sway(k); if (k == AxMorph && !S(v, AxSoundA) && !S(v, AxSoundB)) return {}; if (axRowOf(k) >= 0 && v[k] < .05f) return {}; return s;
}

// ---- shapes, by name: for the recipes and for the draws
struct Turn { uint32_t s; float f() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return float(s >> 8) / 16777216.f; } };
const char *const Curves[] = {"pluck", "strike", "bell", "swell", "hold", "organ", "rise", "fall", "bump", "twice", "stairs", "random", "pulses", "echo", "late", "breath", "tremble", "teeth", "gap", "level", "decay", "burst", "climb", "arch"};
constexpr int CurveCount = int(sizeof Curves / sizeof *Curves);
void curve(int which, float arg, float *o) {
  Turn t{uint32_t(arg * 7919) * 2654435769u ^ 0x7a3du}; if (!t.s) t.s = 1; t.f(); t.f(); float held = .5f; const float n = arg > 0 ? arg : 4;
  for (int k = 0; k < AxPoints; ++k) { const float x = float(k) / (AxPoints - 1), g = std::fmod(x * n, 1.f), smooth = .5f - .5f * std::cos(6.2831853f * x); float y = 0;
    switch (which) {
      case 0: y = std::exp(-7 * x) * (1 - x); break; case 1: y = std::exp(-14 * x) * .8f + .2f * (1 - x) * (1 - x); break; case 2: y = std::exp(-3.2f * x) - .0408f * x; break; case 3: y = std::pow(std::sin(1.5707963f * std::min(1.f, x / .62f)), 1.5f) * (x > .8f ? 1 - (x - .8f) * 5 : 1); break; case 4: y = x < .06f ? .7f + 5 * x : x < .75f ? 1 - .25f * std::min(1.f, x * 4) : .75f * (1 - (x - .75f) * 4); break; case 5: y = k == AxPoints - 1 ? 0.f : 1.f; break;
      case 6: y = x; break; case 7: y = 1 - x; break; case 8: y = std::exp(-28 * (x - .25f) * (x - .25f)); break; case 9: y = std::max(std::exp(-11 * x), x > .42f ? .85f * std::exp(-9 * (x - .42f)) : 0.f) * (1 - x * x * x); break; case 10: y = 1 - std::floor(x * n) / n; break; case 11: if (k % std::max(1, int(32 / std::max(2.f, 8 + std::fmod(n, 9.f)))) == 0) held = t.f(); y = held; break;
      case 12: y = g < .45f ? 1 - .15f * x : .02f; break; case 13: y = std::exp(-5 * g) * (1 - std::floor(x * n) / n); break; case 14: y = x < .3f ? 0 : std::exp(-4 * (x - .3f)) * (1 - x) * 1.4f; break; case 15: y = std::pow(smooth, .7f); break; case 16: y = (.6f + .4f * std::sin(6.2831853f * x * n)) * (1 - x * x * x); break; case 17: y = 1 - g; break; case 18: y = x < .22f ? 1 - 2 * x : x < .5f ? .05f : .9f * (1 - (x - .5f) * 1.9f); break;
      case 19: y = std::clamp(arg, 0.f, 1.f); break; case 20: y = (1 - x) * (1 - x); break; case 21: y = k < 3 ? 1.f - .15f * float(k) : .32f * (1 - x); break; case 22: y = std::floor(x * n + 1e-4f) / std::max(1.f, n - 1); break; default: y = std::sin(3.1415927f * x); break; }
    o[k] = y < 1e-6f ? 0.f : std::min(y, 1.f); }   // (nothing next to nothing: a number too small to be read back from a session)
}
const char *const Amps[] = {"saw", "square", "soft", "flat", "one", "even", "hump", "comb", "random", "primes", "high", "pair", "organ", "hollow", "mouth", "spare", "octaves", "ladder", "dark", "twin"};
constexpr int AmpCount = int(sizeof Amps / sizeof *Amps);
void amps(int which, float a, float *o) {   // levels by ear, as the levers have them
  Turn t{uint32_t(a * 7919) * 2654435769u ^ 0x31c5u}; if (!t.s) t.s = 1; t.f(); t.f(); auto hump = [](float n, float c, float w) { const float d = (n - c) / w; return std::exp(-d * d); };
  for (int k = 0; k < AxCells; ++k) { const float n = float(k + 1); float y = 0; const int h = k + 1; auto in = [&](std::initializer_list<int> l) { for (int q : l) if (q == h) return true; return false; };
    switch (which) { case 0: y = std::sqrt(1 / n); break; case 1: y = h & 1 ? std::sqrt(1 / n) : 0; break; case 2: y = 1 / n; break; case 3: y = .7f; break; case 4: y = h == std::max(1, int(a)) ? 1.f : 0.f; break; case 5: y = h == 1 || !(h & 1) ? std::sqrt(1.2f / n) : 0; break; case 6: y = hump(n, a > 0 ? a : 6, 3) + (h == 1 ? .4f : 0); break; case 7: y = (h - 1) % std::max(2, int(a)) == 0 ? std::pow(n, -.3f) : 0; break; case 8: y = t.f(); y = y * y * std::pow(n, -.15f); break; case 9: y = in({1, 2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31}) ? std::pow(n, -.3f) : 0; break;
      case 10: y = h >= (a > 0 ? int(a) : 12) ? .7f : h == 1 ? .35f : 0; break; case 11: y = h == 1 ? 1.f : h == std::max(2, int(a)) ? .8f : 0; break; case 12: y = in({1, 2, 3, 4, 6, 8, 12, 16}) ? 1 - .03f * n : 0; break; case 13: y = h % 4 == 1 ? std::pow(n, -.25f) : 0; break; case 14: { static constexpr float f[5][3] = {{3, 5, 11}, {2, 7, 10}, {1.4f, 9, 12}, {2, 4, 10}, {1.3f, 3, 9}}; const auto &q = f[std::clamp(int(a), 0, 4)]; y = hump(n, q[0], 1.2f) + .7f * hump(n, q[1], 1.4f) + .4f * hump(n, q[2], 2) + (h == 1 ? .3f : 0); break; } case 15: y = t.f() < .28f || h == 1 ? .5f + .5f * t.f() : 0; break; case 16: y = in({1, 2, 4, 8, 16, 32}) ? .9f : 0; break; case 17: y = .15f + .85f * std::fmod(n / (a > 0 ? a : 8), 1.f); break; case 18: y = h < 6 ? 1 - .17f * n : 0; break; default: y = (h - 1) % 6 < 2 ? std::pow(n, -.25f) : 0; break; }
    o[k] = y < 1e-6f ? 0.f : std::min(y, 1.f); }   // (nothing next to nothing: a number too small to be read back from a session)
}
const char *const Ints[] = {"plain", "odd", "even", "doubled", "primes", "spiral", "octaves", "high", "fold", "stuck", "random", "squares", "fives", "crowd", "down", "thirds"};
constexpr int IntCount = int(sizeof Ints / sizeof *Ints);
void ints(int which, float a, float *o) {
  static constexpr int prime[] = {1, 2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31}, spiral[] = {1, 2, 3, 5, 8, 13, 21}, third[] = {4, 5, 6, 8, 10, 12, 16, 20, 24}; Turn t{uint32_t(a * 7919) * 2654435769u ^ 0x91b7u}; if (!t.s) t.s = 1; t.f(); t.f();
  for (int k = 0; k < AxCells; ++k) { int h = k + 1; switch (which) { case 1: h = 2 * (k % 16) + 1; break; case 2: h = k ? 2 * (1 + (k - 1) % 16) : 1; break; case 3: h = k / 2 + 1; break; case 4: h = prime[k % 12]; break; case 5: h = spiral[k % 7]; break; case 6: h = 1 << (k % 6); break; case 7: h = std::min(32, k + 1 + (a > 0 ? int(a) : 8)); break; case 8: h = k < 16 ? k + 1 : 32 - k; break; case 9: h = std::max(1, int(a)); break; case 10: h = 1 + int(t.f() * 31.9f); break; case 11: h = ((k * k) % 31) + 1; break; case 12: h = std::min(32, 1 + (k % 7) * 5); break; case 13: h = 1 + k % (a > 0 ? std::min(32, int(a)) : 4); break; case 14: h = 32 - k; break; case 15: h = third[k % 9]; break; default: break; } o[k] = at(32, std::clamp(h, 1, 32) - 1); }
}
const char *const Beats[] = {"none", "loose", "up", "twins", "metal", "wide", "down"};
constexpr int BeatCount = int(sizeof Beats / sizeof *Beats);
void beats(int which, float a, float *o) {   // a: how far, in hundredths of a harmonic
  Turn t{uint32_t(which * 131 + int(a * 10)) * 2654435769u ^ 0x5e1du}; if (!t.s) t.s = 1; t.f(); t.f(); const float far = (a > 0 ? a : 2) * .01f; for (int k = 0; k < AxCells; ++k) { const float n = float(k + 1), r = 2 * t.f() - 1; float x = 0; switch (which) { case 1: x = r * far; break; case 2: x = far * n / 8; break; case 3: x = k & 1 ? far : -far * .6f; break; case 4: x = r * far * n / 6; break; case 5: x = r * far * 3; break; case 6: x = -far * n / 10; break; default: break; } x = std::clamp(x, -1.f, 1.f); o[k] = .5f + .5f * std::cbrt(x); }
}
void soften(float *v, int env, int curveAt, float by) { float *s = v + AxCurves[env].first + curveAt * AxShapes * AxPoints; for (int k = 0; k < AxPoints; ++k) s[k] = std::clamp(s[k + AxPoints] * by, 0.f, 1.f); }

// ---- the recipes (vault_acxel_recipes.inc). Statements between commas: a key by its id and 0 .. 100, a word, or a measure (2s, 40ms, 900hz, 7st); a
// spectrum, "amp saw", "int primes", "beat metal 4", "wave SQUARE/SAW", "phase random"; an envelope, "vol pluck 1.2s h9 l4" (sustain, loop, by points);
// the cells' own, "cv pluck/bell/decay/burst 3s", "cp level/arch 2s"; "x pitch 20 5hz", an LFO, with "wave NAME" and "env NAME" after it
enum : uint8_t { PhBass, PhLead, PhSeq, PhHit, PhDrone, PhKeys, PhArp, PhSlow, PhSparse, PhChord, Phrases };
struct AxRecipe { const char *name, *family, *text; uint8_t phrase; };
#include "vault_acxel_recipes.inc"
constexpr int Count = int(sizeof Recipes / sizeof *Recipes);
#include "vault_acxel_loudness.inc"
std::vector<std::string> faults;
bool same(const std::string &a, const char *b) { size_t i = 0; while (i < a.size() && b[i] && std::tolower(a[i]) == std::tolower(b[i])) ++i; return i == a.size() && !b[i]; }
int find(const char *const *l, int n, const std::string &s) { for (int k = 0; k < n; ++k) if (same(s, l[k])) return k; return -1; }
float back(float (*f)(float), float want) { float a = 0, b = 1; for (int n = 0; n < 28; ++n) { const float m = (a + b) / 2; (f(m) < want ? a : b) = m; } return (a + b) / 2; }
std::vector<std::string> split(const std::string &s, char by) { std::vector<std::string> o; size_t i = 0; while (i <= s.size()) { const size_t e = std::min(s.find(by, i), s.size()); if (e > i) o.push_back(s.substr(i, e - i)); i = e + 1; } return o; }
bool measured(const std::string &s, float &x, std::string &unit) { char *e = nullptr; x = std::strtof(s.c_str(), &e); unit = e; return e != s.c_str(); }
void read(int n, float *v) {
  const auto &r = Recipes[n]; v[AxVolume] = n < int(sizeof AcxelLoudness) ? float(AcxelLoudness[n]) * .01f : .7f; auto fault = [&](const std::string &s) { faults.push_back(std::string(r.name) + ": " + s); };
  auto named = [&](const char *const *l, int count, const std::string &s, float &arg) { const auto p = split(s, '#'); arg = p.size() > 1 ? std::strtof(p[1].c_str(), nullptr) : 0; const int k = p.empty() ? -1 : find(l, count, p[0]); if (k < 0) fault("no shape " + s); return std::max(0, k); };
  if (const std::string s = std::string(" ") + r.text; s.find(" a ") != std::string::npos || s.find(" b ") != std::string::npos) std::fill(v + AxAmp, v + AxAmp + AxCells, 1.f);   // (a sound is as it is, unless AMP says otherwise)
  bool shapedPitch = false; for (const auto &text : split(r.text, ',')) {
    const auto w = split(text, ' '); if (w.empty()) continue; const std::string &id = w[0]; float arg = 0, x = 0; std::string unit; auto second = [&] { return w.size() > 1 ? w[1] : std::string(); };
    if (id == "amp") { if (second() == "at") { for (int k = 0; k < AxCells; ++k) v[AxAmp + k] = 0; for (size_t i = 2; i < w.size(); ++i) { const auto p = split(w[i], ':'); const int c = std::atoi(p[0].c_str()); if (c < 1 || c > 32) fault("no cell " + w[i]); else v[AxAmp + c - 1] = p.size() > 1 ? std::strtof(p[1].c_str(), nullptr) * .01f : 1.f; } } else { const int k = named(Amps, AmpCount, second(), arg); amps(k, arg, v + AxAmp); } continue; }
    if (id == "int") { const int k = named(Ints, IntCount, second(), arg); ints(k, arg, v + AxInt); continue; }
    if (id == "beat") { const int k = named(Beats, BeatCount, second(), arg); beats(k, w.size() > 2 ? std::strtof(w[2].c_str(), nullptr) : arg, v + AxBeat); continue; }
    if (id == "phase") { Turn t{uint32_t(n) * 2654435769u + 77}; for (int k = 0; k < AxCells; ++k) v[AxPhase + k] = second() == "random" ? t.f() : second() == "turned" ? float(k & 1) * .5f : 0; continue; }
    if (id == "wave") { std::string all = text.substr(text.find("wave") + 5); while (!all.empty() && all.back() == ' ') all.pop_back(); const auto p = split(all, '/'); if (p.empty()) { fault("no wave"); continue; } for (int k = 0; k < AxCells; ++k) { const int q = find(T().waves.data(), AxWaves + 1, p[size_t(k) % p.size()]); if (q < 0) { fault("no wave " + all); break; } v[AxWave + k] = at(AxWaves + 1, q); } continue; }
    if (id == "draw") { const int k = named(Curves, CurveCount, second(), arg); curve(k, arg, v + AxDrawn); continue; }
    if (id == "a" || id == "b") { std::string s = text.substr(text.find(id) + 2); while (!s.empty() && s.back() == ' ') s.pop_back(); const int k = find(T().sounds.data(), AxOwnSound, s); if (k < 0) fault("no sound " + s); else v[id == "a" ? AxSoundA : AxSoundB] = at(AxSoundPlaces, k); continue; }
    int env = -1; static const char *const Envs[] = {"cv", "cp", "vol", "fl", "fm", "co"}; for (int e = 0; e < AxEnvelopes; ++e) if (id == Envs[e]) env = e;
    if (env >= 0) {
      const auto names = split(second(), '/'); const int curves = env == EnCells ? AxZones : env == EnPitch ? AxBends : 1; if (names.empty()) { fault("no shape in " + text); continue; } for (int z = 0; z < curves; ++z) { const int k = named(Curves, CurveCount, names[std::min(size_t(z), names.size() - 1)], arg); curve(k, arg, v + AxCurves[env].first + (z * AxShapes + 1) * AxPoints); soften(v, env, z, env == EnPitch ? 1.f : env == EnCells ? 1 - .16f * float(z) : env == EnFilter ? .6f : env == EnFm ? .5f : env == EnColour ? .8f : 1.f); }
      v[AxCurves[env].hold] = at(33, 0); v[AxCurves[env].loop] = at(33, 0); if (env == EnPitch) shapedPitch = true;
      for (size_t i = 2; i < w.size(); ++i) { if (w[i][0] == 'h' || w[i][0] == 'l') { const int p = std::atoi(w[i].c_str() + 1); if (p < 1 || p > 32) fault("no point " + w[i]); else v[w[i][0] == 'h' ? AxCurves[env].hold : AxCurves[env].loop] = at(33, p); } else if (measured(w[i], x, unit) && (unit == "s" || unit == "ms")) v[AxCurves[env].time] = std::clamp(back(axTime, unit == "s" ? x : x * .001f), 0.f, 1.f); else fault("what is " + w[i] + " in " + text); } continue;
    }
    if (id == "x" || id == "y") {
      const int l = id == "y"; if (w.size() < 4) { fault("too little: " + text); continue; } const int to = find(wTo, AxTargets, w[1]); if (to < 0) fault("no target " + text); v[axLfo(l, AlTo)] = at(AxTargets, std::max(0, to)); v[axLfo(l, AlDepth)] = std::clamp(std::strtof(w[2].c_str(), nullptr) * .01f, 0.f, 1.f); if (measured(w[3], x, unit) && unit == "hz") v[axLfo(l, AlRate)] = std::clamp(back(axRate, x), 0.f, 1.f); else fault("no rate " + text);
      for (size_t i = 4; i < w.size(); ++i) { if (w[i] == "now") for (int k = 0; k < AxPoints; ++k) v[axLfo(l, AxLfoKeys + AxPoints + k)] = 1; else { const int k = named(Curves, CurveCount, w[i], arg); curve(k, arg, v + axLfo(l, AxLfoKeys)); } } continue;
    }
    int k = -1; for (int p = 0; p < AcxelParams && k < 0; ++p) if (axRowOf(p) < 0 && id == P(p).id) k = p; if (k < 0 || w.size() < 2) { fault("no " + text); continue; }
    if (P(k).steps && P(k).words) { std::string s = text.substr(text.find(id) + id.size() + 1); while (!s.empty() && s.back() == ' ') s.pop_back(); const int q = find(P(k).words, P(k).steps, s); if (q < 0) fault("no place " + text); else v[k] = at(P(k).steps, q); continue; }
    if (!measured(w[1], x, unit)) { fault("no number in " + text); continue; }
    if (unit == "hz") v[k] = std::clamp(back(k == AxCut ? axCut : axRate, x), 0.f, 1.f); else if (unit == "st") v[k] = std::clamp(.5f + x / 48, 0.f, 1.f); else if (unit == "s" || unit == "ms") v[k] = std::clamp(back(k == AxRelease ? axRelease : k == AxFmDelay ? axDelay : k == AxStagger ? axStagger : axTime, unit == "s" ? x : x * .001f), 0.f, 1.f); else if (k == AxRatio) v[k] = std::clamp(x / 16, 0.f, 1.f); else if (k == AxLength) v[k] = std::clamp(.5f + std::log2(std::max(x, .01f)) / 8, 0.f, 1.f); else if (!unit.empty()) fault("what is " + text); else { if (P(k).unit == VuBipolar ? std::fabs(x) > 100 : x < 0 || x > 100) fault("too far: " + text); v[k] = P(k).unit == VuBipolar ? .5f + x * .005f : x * .01f; }
  }
  if (S(v, AxSpectra) != SkFas && !shapedPitch && v[AxRange] > .3f && S(v, AxSpectra) != SkFas) fault("DAS with nothing for its pitch"); if (slides(v)) fault("it slides");
}
// ---- what a recipe is heard with when PLAY is on: sixteenths, in C
const VaultPhraseNote nBass[] = {{0,3,36,116,0},{3,1,48,74,0},{6,3,31,102,0},{10,1,43,82,0},{12,2,39,108,0},{16,3,36,112,0},{21,1,51,78,0},{23,2,34,98,0},{26,3,41,106,0},{30,1,46,84,0}};
const VaultPhraseNote nLead[] = {{0,5,63,96,20},{7,2,58,78,0},{10,8,67,108,60},{20,3,70,88,0},{24,6,65,100,30},{33,2,72,82,0},{36,11,60,106,80},{49,3,55,86,0},{53,9,62,98,50}};
const VaultPhraseNote nSeq[] = {{0,1,36,116,0},{1,1,48,70,0},{3,1,51,96,0},{4,1,43,84,0},{6,1,55,104,0},{7,1,60,76,0},{9,1,39,110,0},{10,1,46,82,0},{12,1,63,98,0},{14,1,53,88,0},{16,1,36,112,0},{18,1,58,92,0},{19,1,41,80,0},{21,1,67,106,0},{23,1,48,78,0},{24,1,34,108,0},{26,1,56,90,0},{29,1,51,100,0}};
const VaultPhraseNote nHit[] = {{0,2,48,120,0},{3,1,60,76,0},{5,1,53,96,0},{8,2,39,114,0},{10,1,65,82,0},{14,1,56,104,0},{16,2,46,116,0},{19,1,72,80,0},{22,1,51,98,0},{24,2,36,118,0},{27,1,63,88,0},{29,1,58,72,0}};
const VaultPhraseNote nDrone[] = {{0,90,36,92,30},{12,78,43,70,40},{96,60,34,88,60},{104,52,46,68,60}};
const VaultPhraseNote nKeys[] = {{0,4,60,104,0},{1,4,67,80,0},{4,3,63,92,0},{11,5,56,106,0},{13,4,70,82,0},{18,3,53,94,0},{23,6,65,108,0},{25,5,74,78,0},{34,4,51,102,0},{38,3,62,86,0},{41,7,70,104,0},{50,3,58,84,0},{53,8,48,106,0},{55,6,63,80,0}};
const VaultPhraseNote nArp[] = {{0,1,48,108,0},{2,1,60,82,0},{3,1,67,96,0},{5,1,55,84,0},{6,1,72,104,0},{8,1,63,86,0},{10,1,51,98,0},{11,1,70,80,0},{13,1,58,102,0},{14,1,75,88,0},{16,1,46,108,0},{18,1,65,84,0},{19,1,53,96,0},{21,1,77,102,0},{23,1,62,80,0},{24,1,70,94,0},{26,1,50,106,0},{28,1,58,86,0},{29,1,74,98,0},{31,1,65,82,0}};
const VaultPhraseNote nSlow[] = {{0,28,51,90,40},{30,22,58,82,50},{54,26,48,96,70},{84,18,63,80,30},{104,22,55,92,80}};
const VaultPhraseNote nSparse[] = {{0,6,46,114,0},{11,3,63,84,0},{26,5,55,104,0},{41,8,36,112,20},{57,3,70,88,0},{68,4,51,100,0},{83,7,39,116,30}};
const VaultPhraseNote nChord[] = {{0,29,41,92,30},{0,29,56,78,30},{1,28,60,84,30},{2,27,67,76,30},{32,29,36,94,50},{32,29,55,80,50},{33,28,63,82,50},{35,26,70,78,50},{64,29,44,90,60},{64,29,58,80,60},{65,28,63,84,60},{67,26,72,74,60},{96,29,39,92,40},{96,29,53,82,40},{98,27,62,78,40},{99,26,67,80,40}};
#define PH(n, l) {n, int(sizeof n / sizeof *n), l}
const VaultPhrase PhraseTable[Phrases] = {PH(nBass, 32), PH(nLead, 64), PH(nSeq, 32), PH(nHit, 32), PH(nDrone, 160), PH(nKeys, 64), PH(nArp, 32), PH(nSlow, 128), PH(nSparse, 96), PH(nChord, 128)};
#undef PH
uint32_t scopes(int r) {
  auto b = [](std::initializer_list<int> l) { uint32_t m = 0; for (int k : l) m |= 1u << k; return m; };
  switch (Recipes[std::clamp(r, 0, Count - 1)].phrase) { case PhBass: return b({VqBass, VqOstinato}); case PhLead: return b({VqLead, VqOstinato}); case PhSeq: return b({VqOstinato, VqBass, VqArp}); case PhHit: return b({VqPercussion, VqOstinato}); case PhArp: return b({VqArp, VqOstinato, VqLead}); case PhSlow: return b({VqLead, VqDrone}); case PhKeys: return b({VqLead, VqArp, VqHands}); case PhSparse: return b({VqPercussion, VqLead}); case PhChord: return b({VqChords, VqHands, VqDrone}); default: return b({VqDrone}); }
}
// ---- the draws. Whole displays go over from one recipe to another, or a spectrum is drawn anew by the same rules the recipes are written with
void whole(float *v, const float *o, int d) { const auto &s = T().section[size_t(d)]; for (int k = s.first; k < s.first + s.count; ++k) if (P(k).roam > 0) v[k] = o[k]; }
int any(const VaultParents &p, int n) { return std::min(n - 1, int(p.chance() * float(n))); }
bool redraw(float *v, int d, const VaultParents &p) {
  const float seed = 1 + std::floor(p.chance() * 997);
  switch (d) {
    case AdAmp: { const int k = any(p, AmpCount); amps(k, k == 4 ? 1 + float(any(p, 6)) : k == 6 ? 3 + float(any(p, 18)) : k == 7 ? 2 + float(any(p, 6)) : k == 10 ? 6 + float(any(p, 14)) : k == 11 ? 2 + float(any(p, 22)) : k == 14 ? float(any(p, 5)) : k == 17 ? 4 + float(any(p, 9)) : seed, v + AxAmp); return true; }
    case AdInt: { const int k = any(p, IntCount); ints(k, k == 7 ? 2 + float(any(p, 16)) : k == 9 ? 1 + float(any(p, 7)) : k == 13 ? 2 + float(any(p, 9)) : seed, v + AxInt); return true; }
    case AdBeat: { const int k = any(p, BeatCount); beats(k, k == 4 ? 2 + 14 * p.chance() : .3f + 5 * p.chance() * p.chance(), v + AxBeat); return true; }
    case AdPhase: for (int k = 0; k < AxCells; ++k) v[AxPhase + k] = p.chance(); return true;
    case AdWave: { const int n = 1 + any(p, 4); int w[4]; for (int &q : w) q = any(p, AxWaves + 1); for (int k = 0; k < AxCells; ++k) v[AxWave + k] = at(AxWaves + 1, w[k % n]); return true; }
    case AdDrawn: curve(any(p, CurveCount), 2 + float(any(p, 7)), v + AxDrawn); return true;
    case AdCellVolume: { if (p.chance() < .5f) return false; for (int z = 0; z < AxZones; ++z) { int k = any(p, CurveCount); if (k == 19) k = 2; curve(k, 2 + float(any(p, 8)), v + AxCv + (z * AxShapes + 1) * AxPoints); soften(v, EnCells, z, 1 - .16f * float(z)); } v[AxCvTime] = .25f + .5f * p.chance(); if (S(v, AxSpectra) == SkFas) v[AxSpectra] = at(AxSpectraKinds, SkDasI); return true; }
    case AdCellPitch: { for (int z = 0; z < AxBends; ++z) { curve(any(p, CurveCount), 2 + float(any(p, 6)), v + AxCp + (z * AxShapes + 1) * AxPoints); soften(v, EnPitch, z, 1); } v[AxSpectra] = at(AxSpectraKinds, SkDasI); v[AxRange] = .3f + .45f * p.chance(); v[AxCpTime] = .2f + .5f * p.chance(); return true; }
    default: return false;
  }
}
void cross(float *v, const VaultParents &p) {
  static constexpr struct { int display; float often, near; } way[] = {{AdSound, .4f, .5f}, {AdCells, .3f, .5f}, {AdAmp, .5f, .4f}, {AdInt, .3f, .4f}, {AdBeat, .35f, .5f}, {AdWave, .35f, .4f}, {AdCellVolume, .4f, .6f}, {AdCellPitch, .3f, .5f}, {AdVolume, .2f, 1}, {AdFilter, .35f, .5f}, {AdFm, .35f, .4f}, {AdColour, .4f, .4f}, {AdLfo1, .3f, .5f}, {AdLfo2, .35f, .4f}};
  for (auto &w : way) if (p.chance() < w.often) whole(v, p.other(p.chance() < w.near), w.display);
  for (int d : {AdAmp, AdInt, AdBeat, AdWave}) if (p.chance() < .18f) redraw(v, d, p);
  if (p.chance() < .22f) { v[AxSoundB] = at(AxSoundPlaces, any(p, AxOwnSound)); v[AxMorph] = .15f + .7f * p.chance(); v[AxSwap] = at(AxSwaps, any(p, AxSwaps)); } if (p.chance() < .12f) v[AxBreed] = .2f + .6f * p.chance(); if (S(v, AxSpectra) != SkFas && slides(v)) v[AxSpectra] = at(AxSpectraKinds, SkDasI);
}
bool fine(const float *v) { if (slides(v)) return false; float s = 0; for (int k = 0; k < AxCells; ++k) s += v[AxAmp + k]; return s > .3f; }
float rise(const float *v) {   // until the note is there: the volume's rise, or a sound that begins softly
  auto until = [&](int env, int first) { const float *c = v + first + AxPoints; float most = 0; for (int k = 0; k < AxPoints; ++k) most = std::max(most, c[k]); int k = 0; while (k < AxPoints - 1 && c[k] < most * .6f) ++k; return axTime(v[AxCurves[env].time]) * float(k) / (AxPoints - 1); }; float t = until(EnVolume, AxVl); if (S(v, AxSpectra) != SkFas) t = std::max(t, until(EnCells, AxCv)); if (const int a = S(v, AxSoundA); a && a < AxOwnSound) { static const char *const slow[] = {"BOW", "GONG", "CHOIR", "BREATH", "SURF", "SWARM"}; for (auto *n : slow) if (std::string(n) == axModelName(a - 1)) t = std::max(t, .5f * axLength(v[AxLength])); } return t > .08f ? t : 0;
}
std::string number(const char *f, double x) { char b[32]; std::snprintf(b, sizeof b, f, x); return b; }
std::string hertz(float h) { return h < .1f ? number("%.0f s", 1 / h) : h < 10 ? number("%.2f Hz", h) : h < 1000 ? number("%.0f Hz", h) : number("%.2f kHz", h / 1000); }
std::string seconds(float s) { return s < 1 ? number("%.0f ms", s * 1000) : number(s < 10 ? "%.2f s" : "%.1f s", s); }
std::string words(const VaultPatch &q, int k) {
  const float *v = q.v.data(), x = v[k]; const int d = displayOf(k); if ((k == AxSoundA || k == AxSoundB) && S(v, k) == AxOwnSound) { const auto &s = q.sound[size_t(k - AxSoundA)]; return s ? s->name : "NONE YET"; } for (auto &c : AxCurves) { if (k == c.time) return seconds(axTime(x)); if (k == c.hold || k == c.loop) { const int p = S(v, k); return p ? std::to_string(p) : "OFF"; } }
  if (axRowOf(k) >= 0) switch (d) { case AdInt: return "HARMONIC " + std::to_string(1 + S(v, k)); case AdBeat: { const float b = axBeat(x); return std::fabs(b) < 5e-5f ? "0" : number(std::fabs(b) < .1f ? "%+.4f" : "%+.3f", double(b)); } case AdPhase: return std::to_string(int(std::lround(x * 360))) + " DEG"; case AdCellPitch: case AdLfo1: case AdLfo2: case AdDrawn: return ""; default: return std::to_string(int(std::lround(x * 255))); }
  switch (k) { case AxLength: return number("x%.2f", double(axLength(x))); case AxStretch: return number("%+.3f", double(axStretch(x))); case AxStagger: return x < .005f ? "TOGETHER" : seconds(axStagger(x)); case AxTune: return number("%+.1f SEMIS", double(axSemis(x))); case AxVoiceMost: return std::to_string(1 + int(x * 15.99f)); case AxRelease: return seconds(axRelease(x)); case AxCut: return hertz(axCut(x)); case AxFmDelay: return seconds(axDelay(x)); case AxIndex: return number("%05.2f", double(axIndex(x))); case AxRatio: return number("%06.3f", double(axRatio(x))); case AxCentre: return "HARMONIC " + std::to_string(int(std::lround(axCentre(x)))); case AxRange: return S(v, AxSpectra) == SkDasI ? std::to_string(int(std::lround(axRange(x) * 31))) + " HARM." : number("%.3f", double(axRange(x))); default: break; }
  for (int n = 0; n < 2; ++n) { if (k == axLfo(n, AlRate)) return hertz(axRate(x)); if (k == axLfo(n, AlTime)) return seconds(axTime(x)); } return "";
}
} // namespace
bool acxelThere() { return true; }
const std::vector<std::string> &acxelRecipeFaults() { return faults; }
const VaultPhrase &vaultAcxelPhrase(int r) { return PhraseTable[Recipes[std::clamp(r, 0, Count - 1)].phrase]; }
const VaultMachine &vaultAcxel() {
  static const VaultMachine m = [] {
    static std::vector<VaultRecipe> r; for (auto &q : Recipes) r.push_back({q.name, q.family, "", q.phrase}); const auto &t = T(); VaultMachine k; k.name = "ACXEL"; k.maker = "TECHNOS"; k.years = "1987"; k.voices = "8 VOICES"; k.param = t.q.data(); k.params = int(t.q.size()); k.section = t.section.data(); k.sections = int(t.section.size()); k.recipe = r.data(); k.recipes = Count; k.start = AxAmp;
    k.read = read; k.taken = taken; k.moved = moved; k.place = placed; k.text = words; k.sway = sway; k.idle = idle; k.cross = cross; k.scopes = scopes; k.fixed = fixed; k.row = row; k.across = across; k.press = press; k.modulate = modulate; k.reach = 10; k.rise = rise; k.fine = fine; k.drawn = drawnPlaces; k.spare = spare; k.listed = listed; k.redraw = redraw; k.stick = [](const float *v, int p) { return idle(v, p) ? VaultSway{} : sway(p); }; k.skip = skip; k.takes = takes; return k; }();
  return m;
}
} // namespace amalthea
