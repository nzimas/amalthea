// SPDX-License-Identifier: GPL-3.0-or-later
// STEAMPIPE's panel as a table, where everything stands, what the draws and the SEQUENCER may do with it (docs/STEAMPIPE.md).
#include "vault_steam.hpp"
#include "vault_ui.hpp"
#include <algorithm>
#include <cstdio>
namespace amalthea {
namespace {
constexpr uint32_t Cap = 0xe8e6e0;
struct Kind { int k; float roam; uint8_t unit; int16_t cc; uint16_t notches; };
// how freely a draw moves it; its measure; the control change it has at first
constexpr Kind Kinds[] = {
  {ScAttack, .3f, VuSeconds, 73, 0}, {ScDecay, .5f, VuSeconds, 75, 0}, {ScSustain, .4f, VuPercent, 70, 0}, {ScRelease, .4f, VuSeconds, 72, 0}, {ScScaling, .4f, VuPercent, 76, 0}, {ScVelocity, 0, VuPercent, -1, 0}, {ScLegato, 0, VuPercent, 68, 0}, {ScNoise, .7f, VuPercent, 77, 0},
  {ScCutoff, .6f, VuHz, 74, 120}, {ScResonance, .8f, VuPercent, 71, 0}, {ScKeys, .5f, VuPercent, 79, 0}, {ScEnvelope, .7f, VuSemis, 80, 120}, {ScGain, .4f, VuPercent, 81, 0}, {ScGainBy, 0, VuBipolar, -1, 0}, {ScOnePole, .2f, VuWords, 82, 0},
  {ScPush, .5f, VuPercent, 12, 0}, {ScRing, .5f, VuSeconds, 13, 0}, {ScDamp, .5f, VuSeconds, 14, 0}, {ScSoft, .8f, VuPercent, 15, 0}, {ScSymmetry, .8f, VuPercent, 16, 0}, {ScAfter, .2f, VuWords, 17, 0},
  {ScTune, 0, VuSemis, 18, 72}, {ScFine, 0, VuCents, 19, 120}, {ScPitchBy, 0, VuBipolar, -1, 0}, {ScOvertones, .5f, VuBipolar, 20, 196}, {ScPoint, .4f, VuPercent, 21, 0}, {ScSplit, .2f, VuWords, 22, 0}, {ScTurned, .2f, VuWords, 23, 0},
  {ScHigh, .3f, VuSemis, 24, 127}, {ScHighBy, 0, VuBipolar, -1, 120}, {ScLow, .5f, VuSemis, 25, 127}, {ScLowBy, 0, VuBipolar, -1, 120}, {ScHighTuned, 0, VuPercent, 26, 0}, {ScLowTuned, 0, VuPercent, 27, 0}, {StGainFrom, 0, VuWords, -1, 0}, {StPitchFrom, 0, VuWords, -1, 0}, {StHighFrom, 0, VuWords, -1, 0}, {StLowFrom, 0, VuWords, -1, 0}};
constexpr Kind Slow[] = {{SlTo, 0, VuWords, 0, 0}, {SlAmount, .3f, VuPercent, 1, 0}, {SlSpeed, .4f, VuHz, 2, 0}, {SlShape, .5f, VuPercent, 3, 60}, {SlSync, 0, VuWords, -1, 0}, {SlDelay, .2f, VuSeconds, -1, 0}, {SlBy, 0, VuBipolar, -1, 0}, {SlFrom, 0, VuWords, -1, 0}};
constexpr int16_t SlowCc[SteamLfos][4] = {{28, 29, 30, 31}, {33, 34, 35, 36}, {37, 39, 40, 41}, {42, 43, 44, 45}, {46, 47, 48, 49}};
constexpr struct { const char *name; int first, last; } Parts[] = {{"BREATH", ScAttack, ScNoise}, {"FILTER", ScCutoff, ScOnePole}, {"PIPE", ScPush, ScAfter}, {"NOTE", ScTune, ScTurned}, {"CUTS", ScHigh, ScLowTuned}, {"HANDS", StGainFrom, StLowFrom}, {"LFO 1", stLfo(0, 0), stLfo(0, 7)}, {"LFO 2", stLfo(1, 0), stLfo(1, 7)}, {"LFO 3", stLfo(2, 0), stLfo(2, 7)}, {"LFO 4", stLfo(3, 0), stLfo(3, 7)}, {"LFO 5", stLfo(4, 0), stLfo(4, 7)}, {"KEYS", StVoices, StVolume}};
struct Table {
  std::vector<VaultParam> q; std::vector<VaultSection> section;
  Table() {
    for (int k = 0; k < SteamParams; ++k) { const auto &s = steamKnob(k); VaultParam p; p.id = s.id; p.name = s.name; p.label = s.label; p.def = s.def; p.steps = uint8_t(s.steps); p.words = s.words; p.control = s.steps ? VcSwitch : VcKnob; p.unit = s.steps ? VuWords : VuPercent; p.colour = Cap; q.push_back(p); }
    const auto put = [&](int k, const Kind &a, int cc) { auto &p = q[size_t(k)]; p.roam = a.roam; if (!p.steps) p.unit = a.unit; p.cc = int16_t(cc); p.notches = a.notches; }; for (auto &a : Kinds) put(a.k, a, a.cc); for (int l = 0; l < SteamLfos; ++l) for (auto &a : Slow) put(stLfo(l, a.k), a, a.cc < 0 ? -1 : SlowCc[l][a.cc]);
    put(StVoices, {0, 0, VuWords, 50, 0}, 50); put(StSpread, {0, .4f, VuPercent, 51, 0}, 51); put(StDrift, {0, .3f, VuPercent, 52, 0}, 52); put(StVolume, {0, 0, VuPercent, 78, 0}, 78);
    for (auto &p : Parts) { for (int k = p.first; k <= p.last; ++k) q[size_t(k)].section = uint8_t(section.size()); section.push_back({p.name, p.first, p.last - p.first + 1}); }
  }
};
const Table &T() { static const Table t; return t; }
int S(const float *v, int k) { return steamPlace(k, v[k]); }
// ---- where it all stands: eight across, four down with the pipe in their midst; then the oscillators, the hands, the keys
constexpr int First[4][8] = {{ScAttack, ScDecay, ScSustain, ScRelease, ScScaling, ScVelocity, ScNoise, ScLegato}, {ScCutoff, ScResonance, ScKeys, ScEnvelope, ScOnePole, ScGain, ScPush, ScTurned}, {ScRing, ScDamp, ScSoft, ScSymmetry, ScAfter, ScOvertones, ScSplit, ScPoint}, {ScTune, ScFine, ScHigh, ScHighTuned, ScLow, ScLowTuned, StVoices, StVolume}};
constexpr int Hands[8] = {ScGainBy, StGainFrom, ScPitchBy, StPitchFrom, ScHighBy, StHighFrom, ScLowBy, StLowFrom};
constexpr int Along[SteamLfoKeys] = {SlTo, SlAmount, SlSpeed, SlSync, SlShape, SlDelay, SlBy, SlFrom};
constexpr float FirstY[4] = {126, 272, 494, 640}, AlongX[SteamLfoKeys] = {158, 290, 388, 484, 588, 692, 790, 918};
struct Order { std::array<int, SteamParams> list{}; std::array<int, SteamParams> place{}; int first = 0; Order() { int n = 0; for (auto &r : First) for (int k : r) list[size_t(n++)] = k; first = n; for (int l = 0; l < SteamLfos; ++l) for (int k : Along) list[size_t(n++)] = stLfo(l, k); for (int k : Hands) list[size_t(n++)] = k; list[size_t(n++)] = StSpread; list[size_t(n++)] = StDrift; for (int i = 0; i < n; ++i) place[size_t(list[size_t(i)])] = i; } };
const Order &O() { static const Order o; return o; }
int across(int k, int d) { const auto &o = O(); const int from = steamPage(k) ? o.first : 0, n = steamPage(k) ? SteamParams - o.first : o.first; return o.list[size_t(from + (o.place[size_t(k)] - from + d + n) % n)]; }   // (round its own page)
int down(int k, int d) {
  float x, y; steamSpot(k, x, y); int best = k; float score = 1e9f; for (int q = 0; q < SteamParams; ++q) { float u, w; steamSpot(q, u, w); const float off = (w - y) * float(d); if (off < 30) continue; const float s = off * 3 + std::fabs(u - x); if (s < score) { score = s; best = q; } } return best;
}
// ---- what of it is heard, what a draw may not touch
bool fixed(const float *, int k) { return k == ScTune || k == ScFine || k == ScHighTuned || k == ScLowTuned || (k >= StLfo && k < StVoices && (k - StLfo) % SteamLfoKeys == SlTo); }
bool fine(const float *v) { return steamWorst(v) <= .6f && steamGain(v[ScGain]) > .02f; }
float rise(const float *v) { const float a = steamSeconds(v[ScAttack]); return a > .08f ? a * .7f : 0; }
// MODULATION and the right stick: breath, filter, what bends; never the tuning, and of what shifts it a little
VaultSway sway(int k) {
  if (T().q[size_t(k)].steps) return {}; switch (k) {
    case ScCutoff: return {2.4f, .12f}; case ScNoise: return {1.8f, .3f}; case ScResonance: return {1.2f, .25f}; case ScEnvelope: return {1, .15f}; case ScGain: return {1.2f, .1f}; case ScPush: return {1.4f, .1f}; case ScRing: return {.9f, .14f}; case ScDamp: return {.5f, .14f}; case ScSoft: return {1.6f, .3f}; case ScSymmetry: return {1.6f, .25f};
    case ScOvertones: return {.8f, .06f}; case ScPoint: return {.7f, .05f}; case ScLow: return {1.4f, .12f}; case ScHigh: return {.6f, .06f}; case ScDecay: return {.7f, .12f}; case ScSustain: return {.4f, .15f}; case ScRelease: return {.4f, .12f}; case ScKeys: return {.3f, .2f}; case StSpread: return {.3f, .3f}; default: break;
  }
  if (k >= StLfo && k < StVoices) switch ((k - StLfo) % SteamLfoKeys) { case SlAmount: return {.5f, .08f}; case SlSpeed: return {.5f, .1f}; case SlShape: return {.3f, .3f}; default: return {}; } return {};
}
bool pitched(const float *v, int k) { if (k < StLfo || k >= StVoices) return false; const int to = steamTo(S(v, stLfo((k - StLfo) / SteamLfoKeys, SlTo))); return to == ScFine || to == ScTune; }
VaultSway modulate(const float *v, int k) { if (k == VaultSeqTouch) return {.5f, .5f}; if (k < 0 || k >= SteamParams || steamIdle(v, k) || pitched(v, k)) return {}; return sway(k); }
// A new sound out of several. What is tuned together comes together: the pipe's parts with TUNE, FINE and the cuts; then it is tuned (`tuned`)
void part(float *v, const float *o, int a, int b) { std::copy(o + a, o + b + 1, v + a); }
void calm(float *v) { for (int l = 0; l < SteamLfos; ++l) if (pitched(v, stLfo(l, 0))) { v[stLfo(l, SlAmount)] = std::min(v[stLfo(l, SlAmount)], .03f); v[stLfo(l, SlBy)] = std::clamp(v[stLfo(l, SlBy)], .44f, .56f); } }   // (on the pitch a breath's tremble, no siren)
void cross(float *v, const VaultParents &p) {
  const auto often = [&](float x) { return p.chance() < x; }; if (often(.45f)) part(v, p.other(true), ScAttack, ScScaling); if (often(.45f)) v[ScNoise] = p.other(often(.5f))[ScNoise]; if (often(.5f)) { const float *o = p.other(often(.5f)); part(v, o, ScCutoff, ScEnvelope); v[ScOnePole] = o[ScOnePole]; }
  if (often(.35f)) { const float *o = p.other(often(.6f)); v[ScGain] = o[ScGain]; v[ScPush] = o[ScPush]; } if (often(.35f)) { const float *o = p.other(true); v[ScRing] = o[ScRing]; v[ScDamp] = o[ScDamp]; } if (often(.5f)) { const float *o = p.other(often(.4f)); part(v, o, ScSoft, ScAfter); }
  if (often(.45f)) { const float *o = p.other(often(v[ScSustain] < .15f ? 1.f : .6f)); const float tune = v[ScTune]; part(v, o, ScTune, ScFine); part(v, o, ScOvertones, ScTurned); v[ScHigh] = o[ScHigh]; if (v[ScSustain] >= .15f) v[ScTune] = tune; } if (often(.35f)) v[ScLow] = p.other(often(.5f))[ScLow];
  for (int l = 0; l < SteamLfos; ++l) if (often(.3f)) { const float *o = p.other(often(.5f)); part(v, o, stLfo(l, 0), stLfo(l, SteamLfoKeys - 1)); }
  if (often(.3f)) { const float *o = p.other(often(.5f)); for (int k : Hands) v[k] = o[k]; } if (often(.4f)) part(v, p.other(often(.4f)), StSpread, StDrift);
  calm(v);
}
// X on an oscillator: another recipe's, whole, one that is in use; on HANDS: another's hands. All else as everywhere
bool redraw(float *v, int section, const VaultParents &p) {
  const int first = T().section[size_t(section)].first; if (first == StGainFrom) { for (int t = 0; t < 30; ++t) { const float *o = p.other(t < 8); bool any = false; for (int k : {ScGainBy, ScPitchBy, ScHighBy, ScLowBy}) any |= std::fabs(o[k] - .5f) > .01f; if (!any) continue; for (int k : Hands) v[k] = o[k]; break; } return true; }
  if (first < StLfo || first >= StVoices) return false;
  for (int t = 0; t < 30; ++t) { const float *o = p.other(t < 8 && p.chance() < .5f); const int from = std::min(SteamLfos - 1, int(p.chance() * SteamLfos)); if (!S(o, stLfo(from, SlTo))) continue; std::copy(o + stLfo(from, 0), o + stLfo(from, 0) + SteamLfoKeys, v + first); break; } calm(v); return true;
}
void tuned(float *v, const float *was) { steamTune(v, was); }
// ---- values as they are read
std::string number(const char *f, double x) { char b[32]; std::snprintf(b, sizeof b, f, x); return b; }
std::string hertz(float h) { return h < .1f ? number("%.0f s", 1 / std::max(h, .005f)) : h < 10 ? number("%.2f Hz", h) : h < 1000 ? number("%.0f Hz", h) : number("%.1f kHz", h / 1000); }
std::string seconds(float s) { return s < .1f ? number(s < .01f ? "%.1f ms" : "%.0f ms", s * 1000) : number(s < 10 ? "%.2f s" : "%.0f s", s); }
std::string from(float semis) { const float o = semis / 12; return std::fabs(o) < .04f ? "NOTE" : number("%+.1f OCT", o); }   // where a cut stands, from the note played
std::string words(const VaultPatch &q, int k) {
  const float x = q.v[size_t(k)]; static const char *const beats[] = {"2 BARS", "1 BAR", "1/2", "1/4", "1/8", "1/16", "1/32"}, *const shapes[] = {"SINE", "RISE", "TRIANGLE", "SQUARE", "ECHO", "FALL", "CHANCE"};
  if (k >= StLfo && k < StVoices) { const int l = (k - StLfo) / SteamLfoKeys; switch ((k - StLfo) % SteamLfoKeys) { case SlSpeed: return S(q.v.data(), stLfo(l, SlSync)) ? beats[steamLfoBeats(x)] : hertz(steamLfoHz(x)); case SlShape: { const float s = x * 6; const int n = std::clamp(int(s + .5f), 0, 6); return std::fabs(s - float(n)) < .06f ? shapes[n] : std::string(shapes[std::min(5, int(s))]) + " - " + shapes[std::min(6, int(s) + 1)]; } case SlDelay: return x < .003f ? "NONE" : seconds(steamLfoDelay(x)); default: return ""; } }
  switch (k) {
    case ScAttack: case ScDecay: case ScRelease: return seconds(steamSeconds(x)); case ScRing: case ScDamp: return seconds(steamRing(x)); case ScCutoff: return hertz(8.1758f * std::pow(2.f, x * 10)); case ScEnvelope: return number("+%.1f OCT", x * 10); case ScGain: return number("x %.2f", steamGain(x)); case ScPush: return number("%.2f", x * 3);
    case ScTune: { const int s = int(std::lround(x * 72 - 36)); return !s ? "0" : number("%+.0f SEMIS", s); } case ScFine: return number("%+.0f CENTS", (x - .5f) * 120); case ScOvertones: return number("%+.0f", x * 196 - 98); case ScHigh: case ScLow: return from(x * 127 - 60); case ScPitchBy: return number("%+.2f SEMIS", x * 4 - 2); case ScGainBy: return number("%+.1f", x * 4 - 2); case ScHighBy: case ScLowBy: return number("%+.1f OCT", x * 10 - 5); default: return "";
  }
}
// ---- what a recipe is heard with when PLAY is on: sixteenths, in C
const VaultPhraseNote nHeld[] = {{0, 62, 48, 96, 30}, {64, 62, 53, 92, 60}};
const VaultPhraseNote nLead[] = {{0, 7, 60, 98, 20}, {8, 3, 67, 84, 0}, {12, 9, 63, 104, 60}, {24, 3, 58, 86, 0}, {28, 5, 65, 96, 30}, {36, 2, 55, 82, 0}, {39, 12, 70, 106, 80}, {55, 2, 62, 84, 0}, {58, 6, 60, 96, 20}};
const VaultPhraseNote nBass[] = {{0, 3, 36, 112, 0}, {4, 1, 48, 80, 0}, {7, 2, 39, 98, 0}, {11, 1, 46, 86, 0}, {14, 4, 34, 106, 0}, {20, 1, 43, 82, 0}, {22, 3, 36, 102, 0}, {27, 1, 51, 78, 0}, {29, 2, 41, 94, 0}};
const VaultPhraseNote nSeq[] = {{0, 1, 36, 114, 0}, {2, 1, 48, 82, 0}, {3, 1, 55, 94, 0}, {5, 1, 43, 88, 0}, {6, 1, 58, 100, 0}, {8, 1, 39, 108, 0}, {9, 1, 51, 78, 0}, {11, 1, 63, 98, 0}, {12, 1, 46, 86, 0}, {14, 1, 53, 102, 0}, {16, 1, 36, 112, 0}, {17, 1, 60, 80, 0}, {19, 1, 41, 96, 0}, {21, 1, 55, 90, 0}, {22, 1, 67, 104, 0}, {24, 1, 48, 86, 0}, {26, 1, 38, 106, 0}, {29, 1, 51, 98, 0}};
const VaultPhraseNote nHit[] = {{0, 2, 48, 118, 0}, {3, 1, 63, 82, 0}, {6, 1, 55, 98, 0}, {8, 2, 41, 112, 0}, {11, 1, 70, 78, 0}, {13, 1, 53, 102, 0}, {16, 2, 48, 114, 0}, {19, 1, 58, 86, 0}, {22, 1, 43, 106, 0}, {25, 1, 60, 88, 0}, {28, 2, 39, 116, 0}, {31, 1, 65, 80, 0}};
const VaultPhraseNote nDrone[] = {{0, 94, 36, 90, 40}, {96, 62, 43, 86, 80}};
const VaultPhraseNote nChord[] = {{0, 28, 43, 88, 30}, {0, 28, 55, 78, 30}, {1, 27, 62, 82, 30}, {2, 26, 70, 80, 30}, {32, 28, 39, 88, 50}, {32, 28, 55, 78, 50}, {33, 27, 60, 82, 50}, {35, 25, 67, 84, 50}, {64, 30, 41, 90, 60}, {64, 30, 53, 80, 60}, {65, 29, 60, 82, 60}, {67, 27, 69, 80, 60}};
const VaultPhraseNote nKeys[] = {{0, 4, 60, 102, 0}, {2, 4, 67, 82, 0}, {6, 3, 63, 96, 0}, {12, 5, 58, 104, 0}, {15, 4, 70, 84, 0}, {20, 3, 55, 98, 0}, {26, 6, 65, 106, 0}, {28, 5, 74, 80, 0}, {36, 4, 51, 100, 0}, {40, 3, 62, 88, 0}, {44, 6, 72, 102, 0}, {52, 3, 55, 86, 0}, {56, 7, 48, 104, 0}};
const VaultPhraseNote nSlow[] = {{0, 30, 48, 86, 40}, {32, 24, 55, 90, 60}, {58, 22, 63, 82, 30}, {82, 32, 51, 94, 80}};
const VaultPhraseNote nSparse[] = {{0, 5, 48, 114, 0}, {13, 3, 65, 90, 0}, {25, 2, 55, 102, 0}, {38, 8, 41, 112, 30}, {54, 2, 70, 84, 0}, {63, 4, 51, 106, 0}, {77, 2, 60, 92, 0}};
#define PH(n, l) {n, int(sizeof n / sizeof *n), l}
const VaultPhrase PhraseTable[SteamPhrases] = {PH(nHeld, 128), PH(nLead, 64), PH(nBass, 32), PH(nSeq, 32), PH(nHit, 32), PH(nDrone, 160), PH(nChord, 96), PH(nKeys, 64), PH(nSlow, 116), PH(nSparse, 96)};
#undef PH
uint32_t scopes(int r) {
  const auto b = [](std::initializer_list<int> l) { uint32_t m = 0; for (int k : l) m |= 1u << k; return m; };
  switch (steamRecipe(r).phrase) { case SpLead: return b({VqLead, VqOstinato}); case SpBass: return b({VqBass, VqOstinato}); case SpSeq: return b({VqOstinato, VqBass, VqArp}); case SpHit: return b({VqPercussion, VqOstinato}); case SpKeys: return b({VqArp, VqLead, VqOstinato}); case SpSlow: return b({VqLead, VqDrone}); case SpSparse: return b({VqPercussion, VqLead}); default: return b({VqDrone}); }
}
} // namespace
int steamPage(int k) { return O().place[size_t(std::clamp(k, 0, SteamParams - 1))] >= O().first; }
void steamSpot(int k, float &x, float &y) {
  const int i = O().place[size_t(std::clamp(k, 0, SteamParams - 1))]; if (i < O().first) { x = 70 + 126 * float(i % 8); y = FirstY[i / 8]; return; } const int j = i - O().first; y = SteamPage;
  if (j < SteamLfos * SteamLfoKeys) { x = AlongX[j % SteamLfoKeys]; y += 108 + 72 * float(j / SteamLfoKeys); return; } const int h = j - SteamLfos * SteamLfoKeys; if (h < 8) { x = 70 + 126 * float(h); y += 514; return; } x = 70 + 126 * float(h - 8); y += 656;
}
bool steamIdle(const float *v, int k) {
  if (k >= StLfo && k < StVoices) { const int l = (k - StLfo) / SteamLfoKeys, i = (k - StLfo) % SteamLfoKeys; if (i == SlTo) return false; if (!S(v, stLfo(l, SlTo))) return true; return i == SlFrom && std::fabs(v[stLfo(l, SlBy)] - .5f) < .002f; }
  switch (k) { case ScLegato: return S(v, StVoices) == SvPoly; case ScResonance: return S(v, ScOnePole) != 0; case ScPoint: return !S(v, ScSplit); case ScAfter: return v[ScSymmetry] < .005f; case StGainFrom: return std::fabs(v[ScGainBy] - .5f) < .002f; case StPitchFrom: return std::fabs(v[ScPitchBy] - .5f) < .002f; case StHighFrom: return std::fabs(v[ScHighBy] - .5f) < .002f; case StLowFrom: return std::fabs(v[ScLowBy] - .5f) < .002f; case StSpread: return S(v, StVoices) == SvMono; default: return false; }
}
bool steamStill(const float *v) {
  for (int l = 0; l < SteamLfos; ++l) {
    if (!S(v, stLfo(l, SlTo)) || (v[stLfo(l, SlAmount)] < .02f && std::fabs(v[stLfo(l, SlBy)] - .5f) < .02f)) continue; if (S(v, stLfo(l, SlSync))) return false;
    const float hz = steamLfoHz(v[stLfo(l, SlSpeed)]); const int figure = std::clamp(int(v[stLfo(l, SlShape)] * 6 + .5f), 0, 6); if (figure != 0 && figure != 2 && hz > .4f && hz < 12) return false;   // (a jump again and again is a beat)
  }
  return true;
}
const std::vector<int> &steamStillRecipes() { static const std::vector<int> all = [] { std::vector<int> r; VaultPatch p; for (int k = 0; k < steamRecipes(); ++k) { vaultRecall(p, VmSteam, k); if (steamStill(p.v.data())) r.push_back(k); } return r; }(); return all; }
bool steamStillDraw(VaultPatch &p, int recipe, uint32_t seed) {
  const auto &all = steamStillRecipes(); if (all.empty()) return false; if (!seed) seed = 1; if (recipe < 0) recipe = all[size_t((uint64_t(seed) * 2654435761u >> 9) % all.size())]; if (std::find(all.begin(), all.end(), recipe) == all.end()) return false;
  for (uint32_t k = 0; k < 6; ++k) { vaultDraw(p, VmSteam, recipe, (seed + k * 40503u) | 1u); if (steamStill(p.v.data())) return true; } vaultRecall(p, VmSteam, recipe); return true;
}
bool steamThere() { return true; }
const std::vector<std::string> &steamRecipeFaults() { return steamFaults(); }
const VaultPhrase &vaultSteamPhrase(int r) { return PhraseTable[steamRecipe(r).phrase]; }
const VaultMachine &vaultSteam() {
  static const VaultMachine m = [] {
    static std::vector<VaultRecipe> r; for (int k = 0; k < steamRecipes(); ++k) { const auto &q = steamRecipe(k); r.push_back({q.name, q.family, "", q.phrase}); } const auto &t = T();
    VaultMachine k; k.name = "STEAMPIPE"; k.maker = "AFTER ERICA SYNTHS"; k.years = "2024"; k.voices = "8 VOICES"; k.param = t.q.data(); k.params = int(t.q.size()); k.section = t.section.data(); k.sections = int(t.section.size()); k.recipe = r.data(); k.recipes = int(r.size()); k.start = ScPush; k.read = steamRead; k.place = steamSpot; k.text = words; k.sway = sway; k.idle = steamIdle; k.cross = cross; k.redraw = redraw; k.scopes = scopes; k.fixed = fixed; k.row = down; k.across = across; k.modulate = modulate; k.reach = 6; k.rise = rise; k.fine = fine; k.tuned = tuned; k.stick = [](const float *v, int p) { return steamIdle(v, p) || pitched(v, p) ? VaultSway{} : sway(p); }; return k; }();
  return m;
}
} // namespace amalthea
