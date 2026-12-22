// SPDX-License-Identifier: GPL-3.0-or-later
// The Synclavier II's table: four partial timbres and what is common to them, how the draws and the SEQUENCER may move them, its
// timbre frames, its recipes (docs/VAULT.md). Its sound: vault_synclavier_dsp.cpp; its panel: vault_synclavier_ui.cpp.
#include "vault_synclavier.hpp"
#include "vault_dsp.hpp"
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <string>
#include <vector>
namespace amalthea {
namespace {
const char *const wTrack[] = {"KEYBOARD", "FIXED PITCH", "FIXED FM", "BOTH FIXED"}, *const wVib[] = {"SINE", "TRIANGLE", "RAMP", "INV RAMP", "SQUARE", "RANDOM", "SINE 2", "TRIANGLE 2", "RAMP 2", "INV RAMP 2", "SQUARE 2", "RANDOM 2"};
const char *const wStereo[] = {"CENTER", "KEYS", "KEYS INV", "PING-PONG", "PING-PONG INV", "SYNC SINE", "SYNC SQUARE", "SINE", "SQUARE", "RANDOM", "SYNC TREMOLO", "TREMOLO"};
const char *const wFrames[] = {"OFF", "1", "2", "3", "4", "5", "6", "7", "1 LOOP", "2 LOOP", "3 LOOP", "4 LOOP", "5 LOOP", "6 LOOP", "7 LOOP"};
const char *const wSeries[] = {"OPENING", "CLOSING", "CLIMBING", "FALLING", "HOLLOW", "OCTAVES", "FIFTHS", "PRIMES", "COMB", "SCATTER", "GLASS", "VOWELS", "MIRROR", "TURNING", "TILT", "NEXT PARTIAL", "LAST PARTIAL", "SPARKLE"};
const char *const wDecay[] = {"LINEAR", "EXP"}, *const wPhases[] = {"ZERO", "QUARTER", "ALTERNATE", "SPREAD", "SCATTERED"}, *const wPoly[] = {"POLY", "MONO"}, *const wGlide[] = {"OFF", "LOG", "LINEAR"};
constexpr uint32_t Red = 0xe0483a, Cap = 0xc8ccd0;
struct Table {
  std::deque<std::string> text; std::vector<VaultParam> q; std::vector<VaultSection> section;
  const char *keep(const std::string &s) { text.push_back(s); return text.back().c_str(); }
  void open(const std::string &name) { section.push_back({keep(name), int(q.size()), 0}); }
  VaultParam &add(const std::string &id, const std::string &name, const char *label, int cc, float roam) { VaultParam p; p.id = keep(id); p.name = keep(name); p.label = label; p.section = uint8_t(section.size() - 1); p.control = VcButton; p.colour = Cap; p.cc = int16_t(cc); p.roam = roam; q.push_back(p); ++section.back().count; return q.back(); }
  void knob(const std::string &id, const std::string &name, const char *label, int notches, float def, int cc = -1, float roam = 1) { auto &p = add(id, name, label, cc, roam); p.notches = uint16_t(notches); p.def = def; }
  void both(const std::string &id, const std::string &name, const char *label, int notches, int cc = -1, float roam = 1) { knob(id, name, label, notches, .5f, cc, roam); q.back().unit = VuBipolar; }
  void choice(const std::string &id, const std::string &name, const char *label, const char *const *words, int n, int def, int cc = -1, float roam = .4f) { auto &p = add(id, name, label, cc, roam); p.unit = VuWords; p.steps = uint8_t(n); p.words = words; p.def = (float(def) + .5f) / float(n); }
  Table() {
    static const int free[] = {5, 8, 9, 10, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 33, 34, 35, 36, 37, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 68, 69, 70, 71, 72, 73, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 102, 103, 104, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119};
    int next = 0; auto cc = [&] { return next < int(std::size(free)) ? free[next++] : -1; };
    for (int p = 0; p < SynPartials; ++p) {
      const std::string i = "p" + std::to_string(p + 1) + ".", n = "PARTIAL " + std::to_string(p + 1) + " "; const float on = p ? 0.f : 1.f;
      open(n + "VOLUME ENVELOPE"); knob(i + "vd", n + "VOLUME DELAY", "Delay", 200, 0, -1, .3f); knob(i + "va", n + "VOLUME ATTACK", "Attack", 200, 0, cc(), .35f); knob(i + "vi", n + "VOLUME INITIAL DECAY", "Initial Decay", 200, .3f, cc(), .5f); knob(i + "vf", n + "VOLUME FINAL DECAY", "Final Decay", 200, .15f, cc(), .5f); knob(i + "vp", n + "VOLUME PEAK", "Peak", 100, 1, cc(), .2f); knob(i + "vs", n + "VOLUME SUSTAIN", "Sustain", 100, 1, cc(), .4f);
      open(n + "HARMONIC ENVELOPE"); knob(i + "hd", n + "HARMONIC DELAY", "Delay", 200, 0, -1, .3f); knob(i + "ha", n + "HARMONIC ATTACK", "Attack", 200, 0, cc(), .5f); knob(i + "hi", n + "HARMONIC INITIAL DECAY", "Initial Decay", 200, .3f, cc(), .7f); knob(i + "hf", n + "HARMONIC FINAL DECAY", "Final Decay", 200, .3f, cc(), .6f); knob(i + "hp", n + "HARMONIC PEAK", "Peak", 200, 0, cc(), .5f); knob(i + "hs", n + "HARMONIC SUSTAIN", "Sustain", 200, 0, cc(), .5f);
      open(n + "TUNING"); knob(i + "fm", n + "FM RATIO", "FM Ratio", 31, 1.f / 31, cc(), .1f); knob(i + "fmf", n + "FM RATIO FINE", "Ratio Fine", 1000, 0, cc(), .2f); choice(i + "track", n + "PITCH", "Pitch", wTrack, StTracks, 0, -1, .1f); both(i + "tune", n + "TUNING", "Partial Tuning", 96, cc(), .1f); both(i + "fine", n + "FINE TUNING", "Fine Tuning", 100, -1, .05f); knob(i + "chorus", n + "CHORUS", "Partial Chorus", 100, 0, cc(), .3f);
      open(n + "VOLUME"); knob(i + "vol", n + "VOLUME", "Partial Volume", 100, on, cc(), .4f); knob(i + "da", n + "DECAY ADJUST", "Decay Adjust", 100, 0, -1, .3f); both(i + "ha.j", n + "HARMONIC ADJUST", "Harmonic Adjust", 60, -1, .2f);
      open(n + "VIBRATO"); choice(i + "vw", n + "VIBRATO WAVE", "Wave", wVib, SynVibWaves, 0); knob(i + "vr", n + "VIBRATO RATE", "Rate", 200, .33f, cc(), .4f); knob(i + "vz", n + "VIBRATO DEPTH", "Depth", 200, 0, cc(), .1f); knob(i + "vt", n + "VIBRATO ATTACK", "Attack", 200, 0, -1, .4f);
      open(n + "STEREO"); choice(i + "st", n + "STEREO MODE", "Mode", wStereo, SsModes, 0); both(i + "pan", n + "PAN", "Center", 100, cc(), .5f); knob(i + "pr", n + "STEREO RATE", "Rate", 60, .2f, -1, .5f); knob(i + "pd", n + "STEREO DEPTH", "Depth", 50, .5f, -1, .5f);
      open(n + "TIMBRE FRAMES"); choice(i + "fr", n + "FRAMES", "Frames", wFrames, SynFramePlaces, 0); choice(i + "fw", n + "FRAME WAVES", "Waves", wSeries, SynSeriesCount, 0); knob(i + "ft", n + "SPLICE TIME", "Splice Time", 200, .45f, cc(), .5f);
      open(n + "HARMONICS"); for (int h = 0; h < SynHarmonics; ++h) { static const char *const num[] = {"1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15", "16", "17", "18", "19", "20", "21", "22", "23", "24"}; knob(i + "h" + num[h], n + "HARMONIC " + num[h], num[h], 100, h ? 0.f : 1.f, -1, .5f); }
    }
    open("REAL TIME EFFECTS"); knob("vel.v", "VELOCITY TO VOLUME", "Velocity, Volume", 100, .5f, cc(), .4f); knob("vel.h", "VELOCITY TO HARMONICS", "Velocity, Harmonics", 100, .3f, cc(), .5f); knob("prs.v", "PRESSURE TO VOLUME", "Pressure, Volume", 100, 0, cc(), .2f); knob("prs.h", "PRESSURE TO HARMONICS", "Pressure, Harmonics", 100, .2f, cc(), .5f); knob("prs.z", "PRESSURE TO VIBRATO", "Pressure, Vibrato", 100, 0, cc(), .3f);
    open("TIMBRE"); choice("decay", "DECAYS", "Decays", wDecay, 2, 1, -1, .1f); choice("phases", "HARMONIC PHASES", "Phases", wPhases, SynPhaseModes, 0, -1, .3f); choice("poly", "POLYPHONY", "Polyphony", wPoly, 2, 0, -1, .1f); choice("port", "PORTAMENTO", "Portamento", wGlide, 3, 0, -1, .1f); knob("port.r", "PORTAMENTO RATE", "Port. Rate", 100, .4f, cc(), .4f); knob("chorus", "TIMBRE CHORUS", "Chorus", 100, 0, cc(), .2f);
    open("CONTROL"); both("tune", "OVERALL TUNING", "Overall Tuning", 200, -1, 0); knob("volume", "VOLUME", "Volume", 100, .5f, cc(), 0);
  }
};
const Table &T() { static const Table t; return t; }
const VaultParam &P(int k) { return T().q[size_t(k)]; }
int place(const float *v, int k) { return vaultPlace(P(k), v[k]); }
uint32_t stir(uint32_t x) { x ^= x >> 16; x *= 0x7feb352du; x ^= x >> 15; x *= 0x846ca68bu; return x ^ x >> 16; }

// ---- what is heard of all this
bool fmOf(const float *v, int p) { return v[synPart(p, SpHPeak)] > .002f || v[synPart(p, SpHSustain)] > .002f; }
bool idle(const float *v, int k) {
  if (k >= ScVelVolume) switch (k) { case ScVelHarmonic: case ScPressHarmonic: for (int p = 0; p < SynPartials; ++p) if (synSounds(v, p) && fmOf(v, p)) return false; return true; case ScGlideRate: return !place(v, ScGlide); default: return false; }
  const int p = k / SpCount, q = k % SpCount; auto x = [&](int i) { return v[synPart(p, i)]; }; auto at = [&](int i) { return place(v, synPart(p, i)); };
  if (!synSounds(v, p)) { if (q >= SpHarmonic) for (int o = 0; o < SynPartials; ++o) if (o != p && synSounds(v, o) && synFrameCount(v, o) > 1) { const int s = place(v, synPart(o, SpSeries)); if ((s == 15 && (o + 1) % 4 == p) || (s == 16 && (o + 3) % 4 == p)) return false; } return true; }
  switch (q) {
    case SpHDelay: case SpHAttack: case SpHInitial: case SpHFinal: case SpRatio: case SpRatioFine: case SpHarmonicAdjust: return !fmOf(v, p); case SpVInitial: return std::fabs(x(SpVPeak) - x(SpVSustain)) < .01f; case SpHPeak: case SpHSustain: return !fmOf(v, p);
    case SpVibRate: case SpVibWave: case SpVibAttack: return x(SpVibDepth) < .003f; case SpPanRate: { const int m = at(SpStereo); return m < SsSine || m == SsRandom; } case SpPanDepth: return !at(SpStereo); case SpSeries: case SpSplice: return !at(SpFrames); default: return q >= SpHarmonic && x(q) < .004f;
  }
}
bool fixed(const float *, int k) { if (k >= ScVelVolume) return k == ScTune; const int q = k % SpCount; return q == SpTune || q == SpFine || q == SpRatio; }
VaultSway sway(int k) {   // what the SEQUENCER may move at all
  if (P(k).steps) return {}; if (k >= ScVelVolume) { if (k == ScGlideRate) return {.2f, .1f}; if (k == ScVelHarmonic || k == ScPressHarmonic) return {.2f, .2f}; return {}; }
  switch (k % SpCount) {
    case SpHPeak: return {2, .15f}; case SpHSustain: return {2, .15f}; case SpHInitial: return {1.2f, .12f}; case SpHFinal: return {.5f, .12f}; case SpHAttack: return {.4f, .1f}; case SpRatioFine: return {.5f, .05f}; case SpVInitial: return {.8f, .1f}; case SpVFinal: return {.7f, .1f}; case SpVSustain: return {.3f, .15f}; case SpVolume: return {.3f, .15f};
    case SpVibRate: return {.4f, .1f}; case SpPan: return {.6f, .3f}; case SpPanRate: case SpPanDepth: return {.3f, .2f}; case SpSplice: return {.9f, .15f}; case SpChorus: return {.3f, .06f}; case SpDecayAdjust: return {}; default: return k % SpCount >= SpHarmonic && k % SpCount < SpHarmonic + 12 ? VaultSway{.12f, .25f} : VaultSway{};
  }
}
// The SEQUENCER's MODULATION for the patch as it stands: how deep the FM goes and how long it lasts, the harmonics that make the
// carrier what it is, splices, places. Never an attack, a level, a pitch or a ratio, nor anything at rest.
VaultSway modulate(const float *v, int k) {
  if (k == VaultSeqTouch) return {v[ScPressHarmonic] > .05f ? 1.2f : 0.f, .5f}; if (P(k).steps || k >= ScVelVolume || idle(v, k)) return {}; const float x = v[k]; const bool up = x > .02f; const int p = k / SpCount, q = k % SpCount; const float loud = v[synPart(p, SpVolume)]; if (loud < .15f) return {};
  switch (q) {
    case SpHPeak: return up ? VaultSway{3 * loud, std::min(.12f, .35f * x)} : VaultSway{}; case SpHSustain: return up ? VaultSway{3 * loud, std::min(.12f, .4f * x)} : VaultSway{}; case SpHInitial: return up && v[synPart(p, SpHPeak)] > v[synPart(p, SpHSustain)] + .02f ? VaultSway{1.4f, std::min(.08f, .25f * x)} : VaultSway{}; case SpVInitial: return up && v[synPart(p, SpVSustain)] < .7f ? VaultSway{.7f, std::min(.06f, .2f * x)} : VaultSway{};
    case SpSplice: return {1, .08f}; case SpPan: return place(v, synPart(p, SpStereo)) ? VaultSway{} : VaultSway{.6f, .2f}; case SpPanRate: return {.4f, .12f}; case SpChorus: return up ? VaultSway{.3f, .04f} : VaultSway{}; default: return q > SpHarmonic && x > .08f && !fmOf(v, p) ? VaultSway{.35f, std::min(.3f, .6f * x)} : VaultSway{};
  }
}
// A new tone out of several: a whole partial from elsewhere, or its harmonics, its FM, its envelopes; a ratio always with its fine part.
void cross(float *v, const VaultParents &p) {
  auto part = [&](int to, int from, int first, int last, const float *o) { std::copy(o + synPart(from, first), o + synPart(from, last), v + synPart(to, first)); };
  for (int k = 0; k < SynPartials; ++k) {
    if (p.chance() < .3f) part(k, k, 0, SpCount, p.other(p.chance() < .8f)); if (!synSounds(v, k)) continue;
    if (p.chance() < .3f) part(k, k, SpHarmonic, SpCount, p.other(p.chance() < .6f)); if (p.chance() < .35f) part(k, k, SpHDelay, SpTrack, p.other(p.chance() < .8f)); if (p.chance() < .2f) part(k, k, SpVDelay, SpHDelay, p.other(true)); if (p.chance() < .25f) part(k, k, SpVibWave, SpFrames, p.other(p.chance() < .6f)); if (p.chance() < .15f) part(k, k, SpFrames, SpHarmonic, p.other(p.chance() < .5f));
    if (fmOf(v, k) && p.chance() < .3f) {   // a ratio nobody has used: whole ones and their neighbours, or anywhere
      static const float bells[] = {1.4f, 1.414f, 1.618f, 2.756f, 3.5f, 3.14f, 5.404f, 1.26f, 2.4f, 4.236f, 6.27f, 7.07f, .707f, 8.93f, 1.782f, 11.09f}; const float r = p.chance() < .6f ? bells[int(p.chance() * 15.99f)] * (1 + .02f * (p.chance() - .5f)) : .5f + p.chance() * p.chance() * 12; const float whole = std::floor(r); v[synPart(k, SpRatio)] = whole / 31; v[synPart(k, SpRatioFine)] = r - whole;
    }
  }
  bool any = false; for (int k = 0; k < SynPartials; ++k) any |= synSounds(v, k); if (!any) { v[synPart(0, SpVolume)] = 1; v[synPart(0, SpVPeak)] = 1; v[synPart(0, SpHarmonic)] = 1; }
}
std::string time(float ms) { char b[20]; if (ms < 10) std::snprintf(b, sizeof b, "%.1f ms", double(ms)); else if (ms < 1000) std::snprintf(b, sizeof b, "%.0f ms", double(ms)); else std::snprintf(b, sizeof b, "%.2f s", double(ms) / 1000); return ms < .05f ? "0 ms" : b; }
std::string number(const char *f, double x) { char b[24]; std::snprintf(b, sizeof b, f, x); return b; }
std::string text(const VaultPatch &q, int k) {
  const float x = q.v[size_t(k)]; if (P(k).steps) return ""; if (k == ScTune) return number("%+.0f c", (x - .5) * 200); if (k == ScChorus) return x > 0 ? number("%.2f c", double(synChorusCents(x))) : "OFF"; if (k >= ScVelVolume) return std::to_string(synWhole(x, 100));
  switch (k % SpCount) {
    case SpVDelay: case SpHDelay: case SpVibAttack: return time(synDelayMs(x)); case SpVAttack: case SpHAttack: return time(synAttackMs(x)); case SpVInitial: case SpVFinal: case SpHInitial: case SpHFinal: return time(synDecayMs(x)); case SpHPeak: case SpHSustain: return std::to_string(synWhole(x, 200) * 5);
    case SpRatio: case SpRatioFine: return number("%.3f", double(synRatio(q.v.data(), k / SpCount))); case SpTune: return number("%+.0f st", synWhole(x, 96) - 48); case SpFine: return number("%+.0f c", synWhole(x, 100) - 50); case SpChorus: return x > 0 ? number("%.2f c", double(synChorusCents(x))) : "OFF"; case SpHarmonicAdjust: return number("%+.0f", synWhole(x, 60) - 30);
    case SpVibRate: return number("%.2f Hz", double(synVibHz(x))); case SpVibDepth: return number("%.2f st", double(synVibSemis(x))); case SpPan: { const int c = synWhole(x, 100) - 50; return !c ? "CENTER" : (c < 0 ? "L" : "R") + std::to_string(std::abs(c)); } case SpPanRate: return number("%.1f Hz", synWhole(x, 60) * .1); case SpPanDepth: return std::to_string(synWhole(x, 50)); case SpSplice: return time(synSpliceMs(x)); default: return std::to_string(synWhole(x, 100));
  }
}

// ---- the recipes. Partials one after another, "1 ... 2 ...", each in words of its own:
//   h100,50,25 its harmonics (h5:40,9:20 by number)     v attack/initial/final/peak/sustain   x the same of its harmonic envelope
//   dv dx delays (seconds)     r ratio (kc km kb: carrier, modulator, both at a fixed pitch)     t semitones  c cents  ch chorus  l volume
//   da decay adjust  ha harmonic adjust     w wave/rate/depth/attack     s stereo mode/pan/rate/depth     f frames (l: round)/waves/seconds
// then "." and what is common: y velocity to volume/harmonics  z pressure to volume/harmonics/vibrato  g portamento/rate  cc chorus  ph phases  lin  mono
enum : uint8_t { PhBell, PhStruck, PhHit, PhPad, PhDrone, PhBass, PhLead, PhArp, PhKeys, PhSlow, Phrases };
struct SynRecipe { const char *name, *family, *text; uint8_t phrase; };
#include "vault_synclavier_recipes.inc"
constexpr int Count = int(sizeof Recipes / sizeof *Recipes);
#include "vault_synclavier_loudness.inc"
std::vector<std::string> faults;
float cube(double seconds, double most) { return float(std::cbrt(std::clamp(seconds / most, 0., 1.))); }
void read(int r, float *v) {
  const auto &q = Recipes[r]; v[ScVolume] = r < int(sizeof SynclavierLoudness) ? float(SynclavierLoudness[r]) * .01f : .5f; auto fault = [&](const std::string &s) { faults.push_back(std::string(q.name) + ": " + s); }; int p = -1; bool common = false; auto put = [&](int k, float x) { v[p < 0 ? k : synPart(p, k)] = std::clamp(x, 0.f, 1.f); };
  const char *c = q.text; while (*c) {
    while (*c == ' ') ++c; const char *b = c; while (*c && *c != ' ') ++c; const std::string t(b, c); if (t.empty()) break; if (t == ".") { common = true; p = -1; continue; } if (!common && t.size() == 1 && t[0] >= '1' && t[0] <= '4') { p = t[0] - '1'; put(SpVolume, 1); continue; }
    size_t n = 0; while (n < t.size() && std::isalpha(static_cast<unsigned char>(t[n]))) ++n; const std::string id = t.substr(0, n); std::vector<double> x; std::vector<int> at; int place = 0; const char *d = t.c_str() + n; bool loop = false; while (*d) { char *e = nullptr; const double a = std::strtod(d, &e); if (e == d) { if (*d == 'l') { loop = true; ++d; if (*d == '/') ++d; continue; } fault("what is " + t); break; } if (*e == ':') { place = int(a) - 1; d = e + 1; continue; } x.push_back(a); at.push_back(place++); d = e; if (*d == '/' || *d == ',') ++d; }
    auto get = [&](size_t i, double def) { return i < x.size() ? x[i] : def; };
    if (common) {
      if (id == "y") { v[ScVelVolume] = float(get(0, 50) / 100); v[ScVelHarmonic] = float(get(1, 30) / 100); } else if (id == "z") { v[ScPressVolume] = float(get(0, 0) / 100); v[ScPressHarmonic] = float(get(1, 20) / 100); v[ScPressVibrato] = float(get(2, 0) / 100); } else if (id == "g") { v[ScGlide] = vaultAt(P(ScGlide), int(get(0, 1))); v[ScGlideRate] = float(get(1, 40) / 100); } else if (id == "cc") v[ScChorus] = float(std::sqrt(get(0, 0) / 100)); else if (id == "ph") v[ScPhases] = vaultAt(P(ScPhases), int(get(0, 0))); else if (id == "lin") v[ScDecay] = vaultAt(P(ScDecay), 0); else if (id == "mono") v[ScPolyphony] = vaultAt(P(ScPolyphony), 1); else fault("no " + t); continue;
    }
    if (p < 0) { fault("whose is " + t); continue; }
    if (id == "h") { for (int k = 0; k < SynHarmonics; ++k) put(SpHarmonic + k, 0); for (size_t k = 0; k < x.size(); ++k) if (at[k] >= 0 && at[k] < SynHarmonics) put(SpHarmonic + at[k], float(x[k] / 100)); else fault("too many harmonics"); }
    else if (id == "v" || id == "x") { const bool h = id == "x"; const int s = h ? int(SpHDelay) : int(SpVDelay); put(s + 1, cube(get(0, 0), 15)); put(s + 2, cube(get(1, 1), 30)); put(s + 3, cube(get(2, 1), 30)); const double full = h ? 1000 : 100; put(s + 4, float(get(3, 0) / full)); put(s + 5, float(get(4, 0) / full)); if (x.size() != 5) fault("five numbers in " + t); }
    else if (id == "dv") put(SpVDelay, cube(get(0, 0), 10)); else if (id == "dx") put(SpHDelay, cube(get(0, 0), 10));
    else if (id == "r") { const double w = std::floor(get(0, 1)); put(SpRatio, float(w / 31)); put(SpRatioFine, float(get(0, 1) - w)); } else if (id == "kc" || id == "km" || id == "kb") put(SpTrack, vaultAt(P(SpTrack), id == "kc" ? 1 : id == "km" ? 2 : 3));
    else if (id == "t") put(SpTune, float((get(0, 0) + 48) / 96)); else if (id == "c") put(SpFine, float((get(0, 0) + 50) / 100)); else if (id == "ch") put(SpChorus, float(std::sqrt(get(0, 0) / 100))); else if (id == "l") put(SpVolume, float(get(0, 100) / 100)); else if (id == "da") put(SpDecayAdjust, float(get(0, 0) / 100)); else if (id == "ha") put(SpHarmonicAdjust, float((get(0, 0) + 30) / 60));
    else if (id == "w") { put(SpVibWave, vaultAt(P(SpVibWave), int(get(0, 0)))); put(SpVibRate, float(std::sqrt(get(1, 5.5) / 50))); put(SpVibDepth, cube(get(2, 0), 24)); put(SpVibAttack, cube(get(3, 0), 10)); }
    else if (id == "s") { put(SpStereo, vaultAt(P(SpStereo), int(get(0, 0)))); put(SpPan, float((get(1, 0) + 50) / 100)); put(SpPanRate, float(get(2, 1.2) / 6)); put(SpPanDepth, float(get(3, 25) / 50)); }
    else if (id == "f") { const int k = int(get(0, 0)); put(SpFrames, vaultAt(P(SpFrames), k ? k + (loop ? 7 : 0) : 0)); put(SpSeries, vaultAt(P(SpSeries), int(get(1, 0)))); put(SpSplice, float(std::cbrt(std::max(0., get(2, 1) * 1000 - 10) / 9990))); }
    else fault("no " + t);
  }
}

// ---- what a recipe is heard with when PLAY is on: sixteenths, in C
const VaultPhraseNote nBell[] = {{0,6,72,100,0},{6,6,79,84,0},{12,8,67,92,0},{20,4,74,76,0},{24,12,63,96,0},{36,6,70,86,0},{42,6,82,72,0},{48,10,60,100,0},{58,6,75,80,0},{64,8,65,94,0},{72,4,77,78,0},{76,20,72,90,0}};
const VaultPhraseNote nStruck[] = {{0,2,60,108,0},{3,2,67,80,0},{6,2,70,92,0},{8,2,63,84,0},{11,3,72,104,0},{16,2,58,100,0},{19,2,65,78,0},{22,2,74,96,0},{24,2,62,84,0},{27,4,70,102,0}};
const VaultPhraseNote nHit[] = {{0,1,48,118,0},{3,1,60,84,0},{4,2,41,104,0},{7,1,67,78,0},{8,1,48,96,0},{10,2,55,112,0},{13,1,72,82,0},{14,1,48,70,0},{16,2,36,118,0},{19,1,58,88,0},{20,1,63,100,0},{23,1,48,74,0},{24,2,44,108,0},{27,1,70,86,0},{29,1,55,94,0},{31,1,48,72,0}};
const VaultPhraseNote nPad[] = {{0,29,48,80,30},{0,29,55,76,30},{1,28,63,78,30},{2,27,70,74,50},{32,29,44,82,30},{32,29,55,74,30},{33,28,60,78,40},{34,27,67,74,60},{64,29,41,82,30},{64,29,53,74,40},{65,28,60,76,40},{66,27,68,78,70},{96,29,43,80,40},{96,29,53,74,40},{97,28,58,76,50},{98,27,65,74,80}};
const VaultPhraseNote nDrone[] = {{0,92,36,84,40},{4,86,43,72,60},{96,60,32,86,80},{100,54,46,72,40}};
const VaultPhraseNote nBass[] = {{0,6,36,108,0},{7,1,36,78,0},{10,2,48,96,0},{13,3,43,90,0},{16,5,34,106,0},{22,2,46,88,0},{24,4,41,98,0},{29,3,39,90,0},{32,7,36,110,40},{40,1,51,84,0},{42,2,48,96,0},{45,3,46,90,0},{48,6,32,108,0},{55,1,44,80,0},{57,3,39,94,0},{61,3,35,100,0}};
const VaultPhraseNote nLead[] = {{0,6,60,96,20},{6,5,67,92,0},{12,11,65,104,70},{24,3,63,86,0},{27,8,58,94,40},{36,4,62,90,0},{40,15,55,106,90},{56,3,60,84,0},{59,4,63,90,0},{64,9,68,100,30},{74,5,65,90,0},{80,14,67,108,100}};
const VaultPhraseNote nArp[] = {{0,1,60,104,0},{2,1,67,84,0},{4,1,75,92,0},{5,1,72,76,0},{7,1,79,98,0},{9,1,67,82,0},{10,1,82,94,0},{12,1,75,88,0},{14,1,72,80,0},{16,1,56,104,0},{18,1,63,84,0},{20,1,72,92,0},{21,1,68,76,0},{23,1,75,98,0},{25,1,63,82,0},{26,1,79,94,0},{28,1,72,88,0},{30,1,68,80,0}};
const VaultPhraseNote nKeys[] = {{0,7,48,100,0},{0,7,63,92,0},{0,7,67,90,0},{0,7,70,94,0},{10,3,72,84,0},{14,2,70,78,0},{16,7,44,98,0},{16,7,60,90,0},{16,7,63,88,0},{16,7,67,94,0},{26,5,75,86,0},{32,7,41,100,0},{32,7,60,90,0},{32,7,63,88,0},{32,7,68,94,0},{42,5,72,84,0},{48,12,43,98,0},{48,12,58,90,0},{48,12,62,88,0},{48,12,65,96,0}};
const VaultPhraseNote nSlow[] = {{0,30,48,80,40},{16,30,60,84,60},{48,28,55,80,50},{64,30,67,90,90},{80,28,44,82,30},{96,30,63,86,70},{112,15,58,82,60}};
#define PH(n, l) {n, int(sizeof n / sizeof *n), l}
const VaultPhrase PhraseTable[Phrases] = {PH(nBell, 96), PH(nStruck, 32), PH(nHit, 32), PH(nPad, 128), PH(nDrone, 160), PH(nBass, 64), PH(nLead, 96), PH(nArp, 32), PH(nKeys, 64), PH(nSlow, 128)};
#undef PH
uint32_t scopes(int r) {
  auto b = [](std::initializer_list<int> l) { uint32_t m = 0; for (int k : l) m |= 1u << k; return m; };
  switch (Recipes[std::clamp(r, 0, Count - 1)].phrase) {
    case PhBell: return b({VqLead, VqArp, VqHands, VqOstinato}); case PhStruck: return b({VqOstinato, VqArp, VqLead, VqPercussion}); case PhHit: return b({VqPercussion, VqOstinato}); case PhPad: return b({VqChords, VqDrone, VqHands}); case PhBass: return b({VqBass, VqOstinato}); case PhLead: return b({VqLead, VqOstinato}); case PhArp: return b({VqArp, VqOstinato, VqLead}); case PhKeys: return b({VqChords, VqHands, VqArp}); case PhSlow: return b({VqLead, VqDrone, VqChords}); default: return b({VqDrone});
  }
}
float rise(const float *v) {   // until the first partial that matters is up
  float least = 99; for (int p = 0; p < SynPartials; ++p) if (synSounds(v, p) && v[synPart(p, SpVolume)] > .3f) { const float peak = v[synPart(p, SpVPeak)], sus = v[synPart(p, SpVSustain)]; float t = synDelayMs(v[synPart(p, SpVDelay)]) + synAttackMs(v[synPart(p, SpVAttack)]) * .7f; if (peak < sus * .5f) t += synDecayMs(v[synPart(p, SpVInitial)]) * .3f; least = std::min(least, t / 1000); } return least > 98 || least < .12f ? 0 : least;
}
} // namespace
const char *synSeriesName(int s) { return wSeries[std::clamp(s, 0, SynSeriesCount - 1)]; }
bool synSounds(const float *v, int p) { return v[synPart(p, SpVolume)] > .004f && (v[synPart(p, SpVPeak)] > .004f || v[synPart(p, SpVSustain)] > .004f); }
int synFrameCount(const float *v, int p, bool *round) { const int k = place(v, synPart(p, SpFrames)); if (round) *round = k >= SynFrames; return k < SynFrames ? k + 1 : k - SynFrames + 2; }
void synFrame(const float *v, int p, int frame, int *c, int *h) {
  const float *a = v + synPart(p, SpHarmonic); const int mode = place(v, ScPhases); float x[SynHarmonics]; for (int k = 0; k < SynHarmonics; ++k) x[k] = std::clamp(a[k], 0.f, 1.f); const int n = synFrameCount(v, p), series = place(v, synPart(p, SpSeries)); int turn = 0;
  if (frame > 0) {
    const float u = float(frame) / float(std::max(1, n - 1)), at = 1 + u * 15; const uint32_t seed = stir(uint32_t(frame) * 977u + uint32_t(p) * 31u); auto chance = [&](int k) { return float(stir(seed + uint32_t(k) * 7919u) >> 8) / 16777216.f; };
    auto window = [&](int k, float mid, float wide) { const float d = (float(k + 1) - mid) / wide; return std::exp(-d * d); }; float most = 0; for (float y : x) most = std::max(most, y); if (most <= 0) most = 1;
    for (int k = 0; k < SynHarmonics; ++k) { const float num = float(k + 1); const int one = k + 1; switch (series) {
      case 0: x[k] = std::max(x[k], most * .9f / std::sqrt(num)) * (num <= 1 + u * 23 ? 1.f : 0.f); break; case 1: x[k] = std::max(x[k], most * .8f / num) * (num <= 24 - u * 22 ? 1.f : 0.f); break; case 2: x[k] = x[k] * (1 - u) * .5f + most * window(k, at, 1.6f); break; case 3: x[k] = x[k] * u * .5f + most * window(k, 17 - at, 1.6f); break;
      case 4: x[k] *= one & 1 ? 1.f : 1 - u; if (one & 1) x[k] = std::max(x[k], most * u / num); break; case 5: x[k] = x[k] * (1 - u) + ((one & k) == 0 ? most * u * (.4f + .6f * chance(k)) : 0); break; case 6: x[k] = x[k] * (1 - u) + (one % 3 == 0 || one == 1 ? most * u / std::sqrt(num / 3 + 1) : 0); break; case 7: { static const int prime[] = {1, 2, 3, 5, 7, 11, 13, 17, 19, 23}; bool is = false; for (int q : prime) is |= q == one; x[k] = x[k] * (1 - u) + (is ? most * u * (.3f + .7f * chance(k)) : 0); break; }
      case 8: x[k] = (x[k] * .6f + most * .5f / std::sqrt(num)) * (.5f + .5f * std::cos(float(k) * (.4f + u * 2.6f))); break; case 9: x[k] = most * chance(k) * chance(k + 40) / std::sqrt(std::sqrt(num)); break; case 10: x[k] = k == 0 ? most * .5f : one > 4 && chance(k) > .78f ? most * (.4f + .6f * chance(k + 60)) : 0; break;
      case 11: { static const float f[8][2] = {{3, 6}, {2, 9}, {2, 11}, {3, 5}, {1.6f, 4}, {4, 6}, {2, 7}, {3, 12}}; const int m = (frame + p * 3) & 7; x[k] = most * (.35f / num + .9f * window(k, f[m][0] + 1, .9f) + .6f * window(k, f[m][1] + 1, 1.2f)); break; } case 12: { int top = 0; for (int q = 0; q < SynHarmonics; ++q) if (a[q] > .004f) top = q; top = std::max(top, 7); const float back = k <= top ? std::clamp(a[top - k], 0.f, 1.f) : 0; x[k] = x[k] * (1 - u) + back * u; break; }
      case 13: break; case 14: x[k] = std::max(x[k], most * .15f) * std::pow(num, (u - .5f) * 1.4f); break; case 15: case 16: { const float *o = v + synPart((p + (series == 15 ? 1 : 3)) % SynPartials, SpHarmonic); x[k] = x[k] * (1 - u) + std::clamp(o[k], 0.f, 1.f) * u; break; } default: x[k] = x[k] * .55f + (k == int(chance(1) * 20) + 3 || k == int(chance(2) * 12) + 2 ? most : 0); break;
    } }
    if (series == 13) turn = frame * 11; float peak = 0; for (float y : x) peak = std::max(peak, y); if (peak > 1) for (float &y : x) y /= peak;
  }
  for (int k = 0; k < SynHarmonics; ++k) {
    c[k] = int(std::lround(x[k] * 1000)); int q = 0; switch (mode) { case 1: q = k ? 16 : 0; break; case 2: q = k & 1 ? 32 : 0; break; case 3: q = (k * k * 32 / 12) & 63; break; case 4: q = int(stir(uint32_t(k) + 5u) & 63); break; default: break; } h[k] = (q + turn * k) & 63;
  }
}
const std::vector<std::string> &synRecipeFaults() { return faults; }
const VaultPhrase &vaultSynclavierPhrase(int r) { return PhraseTable[Recipes[std::clamp(r, 0, Count - 1)].phrase]; }
const VaultMachine &vaultSynclavier() {
  static const VaultMachine m = [] {
    static std::vector<VaultRecipe> r; for (auto &q : Recipes) r.push_back({q.name, q.family, "", q.phrase}); const auto &t = T();
    VaultMachine k; k.name = "SYNCLAVIER"; k.maker = "NEW ENGLAND DIGITAL"; k.years = "1980"; k.voices = "32 VOICES"; k.param = t.q.data(); k.params = int(t.q.size()); k.section = t.section.data(); k.sections = int(t.section.size()); k.recipe = r.data(); k.recipes = Count; k.start = SpHPeak; k.read = read; k.text = text; k.sway = sway; k.scopes = scopes; k.cross = cross; k.idle = idle; k.fixed = fixed; k.place = synPlace; k.row = synRow; k.press = synPress; k.modulate = modulate; k.rise = rise; k.reach = 10; return k;
  }();
  return m;
}
} // namespace amalthea
