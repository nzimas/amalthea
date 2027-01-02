// SPDX-License-Identifier: GPL-3.0-or-later
// STEAMPIPE played (docs/STEAMPIPE.md): its controls by name, its voices, its slow oscillators, how its recipes are written.
#include "steam_synth.hpp"
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <cstring>
namespace amalthea {
namespace {
constexpr int Small = 16;   // frames between two looks at what moves
const char *const wOff[] = {"OFF", "ON"}, *const wPoles[] = {"2", "1"}, *const wWhere[] = {"INSIDE", "AFTER"}, *const wEnd[] = {"OPEN", "STOPPED"}, *const wFrom[] = {"WHEEL", "TOUCH", "SLIDE"}, *const wVoices[] = {"POLY", "MONO", "UNISON"};
const char *const wTo[SteamTos] = {"NONE", "PITCH", "TUNE", "OVERTONES", "SPLIT AT", "PUSH", "RING", "TAIL", "SOFT", "SKEW", "GAIN", "CUTOFF", "RESONANCE", "ENVELOPE", "NOISE", "LOW CUT", "HIGH CUT", "ATTACK", "DECAY", "SUSTAIN", "RELEASE"};
constexpr int To[SteamTos] = {-1, ScFine, ScTune, ScOvertones, ScPoint, ScPush, ScRing, ScDamp, ScSoft, ScSymmetry, ScGain, ScCutoff, ScResonance, ScEnvelope, ScNoise, ScHigh, ScLow, ScAttack, ScDecay, ScSustain, ScRelease};
constexpr float at(int steps, int place) { return (float(place) + .5f) / float(steps); }
#define LFO(n) {"l" n ".to", "LFO " n " TO", "TO", at(SteamTos, 0), SteamTos, wTo}, {"l" n ".amt", "LFO " n " AMOUNT", "AMOUNT", .1f, 0, nullptr}, {"l" n ".spd", "LFO " n " SPEED", "SPEED", .7f, 0, nullptr}, {"l" n ".shp", "LFO " n " SHAPE", "SHAPE", 0, 0, nullptr}, {"l" n ".syn", "LFO " n " SYNC", "SYNC", at(2, 0), 2, wOff}, {"l" n ".del", "LFO " n " DELAY", "DELAY", 0, 0, nullptr}, {"l" n ".by", "LFO " n " BY HAND", "BY HAND", .5f, 0, nullptr}, {"l" n ".from", "LFO " n " HAND", "HAND", at(SteamFroms, 0), SteamFroms, wFrom}
const SteamKnob Knobs[SteamParams] = {
  {"atk", "ATTACK", "ATTACK", .2f, 0, nullptr}, {"dec", "DECAY", "DECAY", .5f, 0, nullptr}, {"sus", "SUSTAIN", "SUSTAIN", .8f, 0, nullptr}, {"rel", "RELEASE", "RELEASE", .4f, 0, nullptr}, {"scl", "SHORTER UP THE KEYS", "SCALING", .3f, 0, nullptr}, {"vel", "VELOCITY", "VELOCITY", .5f, 0, nullptr}, {"leg", "LEGATO", "LEGATO", at(2, 0), 2, wOff}, {"noise", "NOISE", "NOISE", .15f, 0, nullptr},
  {"cut", "CUTOFF", "CUTOFF", .6f, 0, nullptr}, {"res", "RESONANCE", "RESONANCE", .2f, 0, nullptr}, {"keys", "CUTOFF BY KEYS", "KEYS", .4f, 0, nullptr}, {"env", "CUTOFF BY ENVELOPE", "ENVELOPE", .2f, 0, nullptr}, {"gain", "GAIN", "GAIN", .5f, 0, nullptr}, {"gby", "GAIN BY HAND", "GAIN", .5f, 0, nullptr}, {"poles", "FILTER POLES", "POLES", at(2, 0), 2, wPoles},
  {"push", "PUSH", "PUSH", .35f, 0, nullptr}, {"ring", "RING", "RING", .5f, 0, nullptr}, {"tail", "TAIL", "TAIL", .4f, 0, nullptr}, {"soft", "SOFT", "SOFT", .5f, 0, nullptr}, {"skew", "SKEW", "SKEW", .2f, 0, nullptr}, {"where", "SKEW WHERE", "WHERE", at(2, 0), 2, wWhere},
  {"tune", "TUNE", "TUNE", .5f, 0, nullptr}, {"fine", "FINE", "FINE", .5f, 0, nullptr}, {"pby", "PITCH BY HAND", "PITCH", .5f, 0, nullptr}, {"over", "OVERTONES", "OVERTONES", .5f, 0, nullptr}, {"point", "SPLIT AT", "SPLIT AT", .5f, 0, nullptr}, {"split", "SPLIT", "SPLIT", at(2, 0), 2, wOff}, {"end", "PIPE END", "END", at(2, 0), 2, wEnd},
  {"low", "LOW CUT", "LOW CUT", .2f, 0, nullptr}, {"loby", "LOW CUT BY HAND", "LOW CUT", .5f, 0, nullptr}, {"high", "HIGH CUT", "HIGH CUT", .7f, 0, nullptr}, {"hiby", "HIGH CUT BY HAND", "HIGH CUT", .5f, 0, nullptr}, {"lotrue", "LOW CUT IN TUNE", "IN TUNE", 1, 0, nullptr}, {"hitrue", "HIGH CUT IN TUNE", "IN TUNE", 1, 0, nullptr},
  {"gfrom", "GAIN HAND", "HAND", at(SteamFroms, 0), SteamFroms, wFrom}, {"pfrom", "PITCH HAND", "HAND", at(SteamFroms, 0), SteamFroms, wFrom}, {"lofrom", "LOW CUT HAND", "HAND", at(SteamFroms, 0), SteamFroms, wFrom}, {"hifrom", "HIGH CUT HAND", "HAND", at(SteamFroms, 0), SteamFroms, wFrom},
  LFO("1"), LFO("2"), LFO("3"), LFO("4"), LFO("5"), {"voices", "VOICES", "VOICES", at(3, 0), 3, wVoices}, {"spread", "SPREAD", "SPREAD", .4f, 0, nullptr}, {"drift", "DRIFT", "DRIFT", .15f, 0, nullptr}, {"volume", "VOLUME", "VOLUME", .7f, 0, nullptr}};
#undef LFO
constexpr float Places[SteamVoices] = {-.25f, .5f, -1, .75f, .25f, -.5f, 1, -.75f};   // where SPREAD puts each
} // namespace
const SteamKnob &steamKnob(int k) { return Knobs[size_t(std::clamp(k, 0, SteamParams - 1))]; }
int steamPlace(int k, float v) { const int n = steamKnob(k).steps; return n ? std::clamp(int(v * float(n)), 0, n - 1) : 0; }
float steamAt(int k, int place) { return at(std::max(1, steamKnob(k).steps), place); }
int steamTo(int place) { return To[size_t(std::clamp(place, 0, SteamTos - 1))]; }

// ---- played
SteamSynth::SteamSynth() { uint32_t s = 1; for (auto &q : v) { q.sound.setup(44100, s); s = s * 1664525u + 1013904223u; } for (int k = 0; k < SteamParams; ++k) want[size_t(k)] = Knobs[k].def; clear(); }
float SteamSynth::chance() { rnd ^= rnd << 13; rnd ^= rnd >> 17; rnd ^= rnd << 5; return float(int32_t(rnd)) * 4.656612873e-10f; }
void SteamSynth::set(int k, float x, bool at) { if (k < 0 || k >= SteamParams) return; want[size_t(k)] = x; if (at || Knobs[k].steps) now[size_t(k)] = x; dirty = true; if (k == StVoices && steamPlace(k, x) != mode) { mode = steamPlace(k, x); unders = 0; for (auto &q : v) end(q); } }
void SteamSynth::most(int n) { limit = std::clamp(n, 1, SteamVoices); }
void SteamSynth::begin(Voice &q, int key, float note, float velocity, bool again) {
  if (dirty) steamCook(now.data(), 44100, all);
  q.key = key; q.down = true; q.kept = q.sost = false; q.age = ++ages; q.velocity = velocity; q.touchTo = q.slideTo = q.bend = 0; if (!q.sound.sounding()) q.touch = q.slide = 0; if (!again) q.since = 0; q.sound.on(note, velocity, all, again); newest = int(&q - v.data());
}
void SteamSynth::end(Voice &q) { q.down = q.kept = q.sost = false; q.sound.off(); }
void SteamSynth::on(int key, float note, float velocity) {
  velocity = std::clamp(velocity, 0.f, 1.f);
  if (mode != SvPoly) {
    const bool again = v[0].down && steamPlace(ScLegato, now[ScLegato]); if (v[0].down && v[0].key != key && unders < int(under.size())) under[size_t(unders++)] = {v[0].key, v[0].sound.note, v[0].velocity}; const int n = mode == SvMono ? 1 : width(); for (int k = n - 1; k >= 0; --k) begin(v[size_t(k)], key, note, velocity, again); return;
  }
  Voice *q = nullptr; const int n = width(); for (auto &e : v) if (e.key == key && (e.down || e.kept)) q = &e;
  if (!q) for (int k = 0; k < n && !q; ++k) if (!v[size_t(k)].sound.sounding()) q = &v[size_t(k)];
  if (!q) for (int pass = 0; pass < 2 && !q; ++pass) for (int k = 0; k < n; ++k) { auto &e = v[size_t(k)]; if (!pass && (e.down || e.kept)) continue; if (!q || e.age < q->age) q = &e; }
  begin(*q, key, note, velocity, false);
}
void SteamSynth::off(int key) {
  for (int i = 0; i < unders; ++i) if (under[size_t(i)].key == key) { for (int j = i + 1; j < unders; ++j) under[size_t(j - 1)] = under[size_t(j)]; --unders; return; }
  const bool back = unders > 0 && !pedal; Under u{}; bool taken = false;
  for (auto &q : v) if (q.key == key && q.down) { if (back) { if (!taken) { u = under[size_t(--unders)]; taken = true; } begin(q, u.key, u.note, u.velocity, true); continue; } q.down = false; if (pedal || q.sost) q.kept = true; else end(q); }
}
void SteamSynth::touch(int key, float x) { for (auto &q : v) if (key < 0 || q.key == key) q.touchTo = x; touchNow = x; }
void SteamSynth::slide(int key, float x) { for (auto &q : v) if (key < 0 || q.key == key) q.slideTo = x; }
void SteamSynth::bend(int key, float s) { for (auto &q : v) if (key < 0 || q.key == key) q.bend = s; }
void SteamSynth::sustain(bool b) { pedal = b; if (!b) for (auto &q : v) if (q.kept && !q.sost) end(q); }
void SteamSynth::sostenuto(bool b) { for (auto &q : v) { const bool had = q.sost; q.sost = b && q.down; if (!b && had && q.kept && !pedal) end(q); } }
void SteamSynth::letGo() { pedal = false; unders = 0; for (auto &q : v) end(q); }
void SteamSynth::quiet() { pedal = false; unders = 0; for (auto &q : v) { q.sound.clear(); q.key = -1; q.down = q.kept = q.sost = false; q.touch = q.slide = q.bend = q.touchTo = q.slideTo = q.since = q.shown = 0; } }
void SteamSynth::clear() {
  quiet(); rnd = 0x2545F491; ages = 0; newest = 0; wheelTo = wheelNow = touchNow = 0; expressTo = expressNow = 1; now = want; mode = steamPlace(StVoices, now[StVoices]); for (auto &q : v) q.drift = chance(); for (auto &o : lfos) o = {}; for (auto &o : lfos) o.held = chance(); gain = now[StVolume]; gain *= gain * 1.5625f; dirty = true;
}
bool SteamSynth::render(float *l, float *r, int n) {
  std::fill(l, l + n, 0.f); std::fill(r, r + n, 0.f); bool any = false; for (auto &q : v) any |= q.sound.sounding(); if (!any && dirty) { now = want; steamCook(now.data(), 44100, all); dirty = false; }
  for (int from = 0; from < n; from += Small) {
    if (dirty) { bool still = true; for (size_t k = 0; k < SteamParams; ++k) if (now[k] != want[k]) { const float d = want[k] - now[k]; now[k] += std::fabs(d) < 1e-4f ? d : d * .07f; still &= now[k] == want[k]; } steamCook(now.data(), 44100, all); dirty = !still; }
    wheelNow += (wheelTo - wheelNow) * .1f; expressNow += (expressTo - expressNow) * .05f;
    int to[SteamLfos], byHand[SteamLfos]; float much[SteamLfos], more[SteamLfos], delay[SteamLfos]; moves = false;
    for (int k = 0; k < SteamLfos; ++k) {
      auto &o = lfos[size_t(k)]; const float *p = now.data() + stLfo(k, 0); to[k] = steamTo(steamPlace(stLfo(k, SlTo), p[SlTo])); much[k] = p[SlAmount]; more[k] = 2 * p[SlBy] - 1; delay[k] = steamLfoDelay(p[SlDelay]); byHand[k] = steamPlace(stLfo(k, SlFrom), p[SlFrom]); if (std::fabs(more[k]) < .002f) more[k] = 0; if (to[k] >= 0 && much[k] <= 0 && more[k] == 0) to[k] = -1; moves |= to[k] >= 0;
      o.phase += (steamPlace(stLfo(k, SlSync), p[SlSync]) ? float(1 << steamLfoBeats(p[SlSpeed])) * .125f * beats : steamLfoHz(p[SlSpeed])) * float(Small) / 44100; if (o.phase >= 1) { o.phase -= std::floor(o.phase); o.held = chance(); } o.y = steamLfoShape(p[SlShape], o.phase, o.held);
    }
    const float drifts = .5f * now[StDrift] * now[StDrift], spread = now[StSpread], loudTo = now[StVolume] * now[StVolume] * 1.5625f * expressNow * (mode == SvUnison ? 1 / std::sqrt(float(width())) : 1.f), step = (loudTo - gain) / float(Small);
    for (int k = 0; k < SteamVoices; ++k) {
      auto &q = v[size_t(k)]; if (!q.sound.sounding()) { q.shown = 0; continue; } q.touch += (q.touchTo - q.touch) * .1f; q.slide += (q.slideTo - q.slide) * .1f; q.since += float(Small) / 44100;
      const auto hand = [&](int from) { return from == SfTouch ? q.touch : from == SfSlide ? q.slide : wheelNow; }; const SteamHands h{q.bend, q.drift * drifts, hand(steamPlace(StGainFrom, now[StGainFrom])), hand(steamPlace(StPitchFrom, now[StPitchFrom])), hand(steamPlace(StHighFrom, now[StHighFrom])), hand(steamPlace(StLowFrom, now[StLowFrom]))};
      SteamSet own; const SteamSet *set = &all; if (moves) {
        float p[SteamControls]; std::copy(now.begin(), now.begin() + SteamControls, p); for (int j = 0; j < SteamLfos; ++j) if (to[j] >= 0) { const float in = delay[j] < .002f ? 1.f : std::clamp(2 * q.since / delay[j] - 1, 0.f, 1.f), x = lfos[size_t(j)].y * (much[j] + more[j] * hand(byHand[j])) * in; if (to[j] == ScFine) p[ScFine] += x * (4 / 1.2f); else p[to[j]] = std::clamp(p[to[j]] + x, 0.f, 1.f); } steamCook(p, 44100, own); set = &own; }
      float out[Small]; q.sound.render(*set, h, out, Small); q.shown = std::max(q.sound.level(), q.shown * .97f); if (mode == SvMono && !k) { for (int i = 0; i < Small; ++i) { l[from + i] += out[i]; r[from + i] += out[i]; } continue; }
      const float m = .5f + .5f * Places[k] * spread, gl = (1 - m) * (1 + m) * (1 / .75f), gr = m * (2 - m) * (1 / .75f); for (int i = 0; i < Small; ++i) { l[from + i] += gl * out[i]; r[from + i] += gr * out[i]; }
    }
    for (int i = 0; i < Small; ++i) { gain += step; l[from + i] *= gain; r[from + i] *= gain; }
  }
  return any;
}

// ---- the recipes. "id value, id value". Times in ms or s; cut, env, low, high as the filters have them, in semitones from MIDI note 0 (env: as many
// up); gain 0 .. 8, push 0 .. 3, tune and fine in semitones, over -98 .. 98, the rest in percent; a switch by its word. By hand: "gby 2 touch",
// "pby .3 wheel", "loby 20 wheel", "hiby 30 touch". An LFO: "l1 cutoff 20 .3hz sine", then if wanted a delay "2s" and "by 40 wheel"; its speed may be
// a note, "1/8", and its shape lies between two of seven: "1.5" is half ramp, half triangle.
namespace {
#include "steam_recipes.inc"
constexpr int Count = int(sizeof Recipes / sizeof *Recipes);
#include "steam_loudness.inc"
std::vector<std::string> faults;
int wordOf(const char *const *w, int n, const std::string &s) { for (int k = 0; k < n; ++k) { const char *a = w[k]; size_t i = 0; while (*a) { if (*a == ' ') { ++a; continue; } if (i >= s.size() || std::tolower(*a) != s[i]) break; ++a; ++i; } if (!*a && i == s.size()) return k; } return -1; }
float timeOf(float s) { return std::clamp(std::log10(std::max(s, .001f) * 1000) / 5, 0.f, 1.f); }
const char *const Beats[] = {"2bars", "1bar", "1/2", "1/4", "1/8", "1/16", "1/32"}, *const Figures[] = {"sine", "rise", "triangle", "square", "echo", "fall", "chance"};
} // namespace
int steamRecipes() { return Count; }
const SteamRecipe &steamRecipe(int n) { return Recipes[size_t(std::clamp(n, 0, Count - 1))]; }
const std::vector<std::string> &steamFaults() { return faults; }
void steamRead(int n, float *v) {
  for (int k = 0; k < SteamParams; ++k) v[k] = Knobs[k].def; n = std::clamp(n, 0, Count - 1); const auto &q = Recipes[n]; v[StVolume] = n < int(sizeof SteamLoudness) ? float(SteamLoudness[n]) * .01f : .6f; const auto fault = [&](const std::string &s) { faults.push_back(std::string(q.name) + ": " + s); };
  for (const char *c = q.text; *c;) {
    while (*c == ' ' || *c == ',') ++c; const char *b = c; while (*c && *c != ',') ++c; const std::string t(b, c); std::vector<std::string> w; for (size_t i = 0; i < t.size();) { const size_t e = std::min(t.find(' ', i), t.size()); if (e > i) w.push_back(t.substr(i, e - i)); i = e + 1; } if (w.empty()) continue;
    std::string unit; const auto number = [&](const std::string &s) { char *e = nullptr; const float x = std::strtof(s.c_str(), &e); unit = e; if (e == s.c_str()) { fault("no number: " + t); unit = ""; } return x; };
    const auto within = [&](float x) { if (x < -.0001f || x > 1.0001f) fault("too far: " + t); return std::clamp(x, 0.f, 1.f); }; const auto seconds = [&](const std::string &s) { const float x = number(s); if (unit != "ms" && unit != "s") fault("no time: " + t); return unit == "s" ? x : x * .001f; };
    if (w[0].size() == 2 && w[0][0] == 'l' && w[0][1] >= '1' && w[0][1] <= '5') {
      const int k = w[0][1] - '1'; if (w.size() < 5) { fault("not whole: " + t); continue; } const int to = wordOf(wTo, SteamTos, w[1]); if (to < 1) fault("moves nothing: " + t); v[stLfo(k, SlTo)] = at(SteamTos, std::max(0, to)); v[stLfo(k, SlAmount)] = within(number(w[2]) * .01f);
      int beat = -1; for (int i = 0; i < 7; ++i) if (w[3] == Beats[i]) beat = i; if (beat >= 0) { v[stLfo(k, SlSync)] = at(2, 1); v[stLfo(k, SlSpeed)] = std::min(1.f, (float(beat) + .5f) / 6.9f); } else { const float hz = number(w[3]); if (unit != "hz") fault("no speed: " + t); v[stLfo(k, SlSpeed)] = within((std::log10(hz + .0199915f) + 1.69914496f) / 3.39828992f); }
      int f = -1; for (int i = 0; i < 7; ++i) if (w[4] == Figures[i]) f = i; v[stLfo(k, SlShape)] = f >= 0 ? float(f) / 6 : within(number(w[4]) / 6); size_t i = 5; if (i < w.size() && w[i] != "by") v[stLfo(k, SlDelay)] = within(seconds(w[i++]) / 4);
      if (i < w.size()) { if (w[i] != "by" || i + 3 != w.size()) { fault("what is " + t); continue; } v[stLfo(k, SlBy)] = within(.5f + number(w[i + 1]) * .005f); const int from = wordOf(wFrom, SteamFroms, w[i + 2]); if (from < 0) fault("no hand: " + t); else v[stLfo(k, SlFrom)] = at(SteamFroms, from); } continue;
    }
    int k = -1; for (int i = 0; i < StLfo + SteamLfos * SteamLfoKeys + 4; ++i) if (w[0] == Knobs[i].id) k = i; const int from = k == ScGainBy ? int(StGainFrom) : k == ScPitchBy ? int(StPitchFrom) : k == ScHighBy ? int(StHighFrom) : k == ScLowBy ? int(StLowFrom) : -1; if (k < 0 || k == StVolume || w.size() != (from < 0 ? 2u : 3u)) { fault("what is " + t); continue; }
    if (Knobs[k].steps) { const int p = wordOf(Knobs[k].words, Knobs[k].steps, w[1]); if (p < 0) fault("no place: " + t); else v[k] = at(Knobs[k].steps, p); continue; }
    if (k == ScAttack || k == ScDecay || k == ScRelease || k == ScRing || k == ScDamp) { v[k] = timeOf(seconds(w[1])); continue; } const float x = number(w[1]); if (!unit.empty()) fault("what is " + t);
    switch (k) {
      case ScCutoff: case ScEnvelope: v[k] = within(x / 120); break; case ScGain: v[k] = within(std::cbrt(x / 8)); break; case ScPush: v[k] = within(x / 3); break; case ScTune: v[k] = within((x + 36) / 72); break; case ScFine: v[k] = within((x + .6f) / 1.2f); break; case ScOvertones: v[k] = within((x + 98) / 196); break; case ScHigh: case ScLow: v[k] = within(x / 127); break;
      case ScGainBy: case ScPitchBy: v[k] = within((x + 2) / 4); break; case ScHighBy: case ScLowBy: v[k] = within((x + 60) / 120); break; default: v[k] = within(x * .01f); break;
    }
    if (from >= 0) { const int p = wordOf(wFrom, SteamFroms, w[2]); if (p < 0) fault("no hand: " + t); else v[from] = at(SteamFroms, p); }
  }
  if (steamWorst(v) > .6f) fault("slides"); if (steamGain(v[ScGain]) < .02f) fault("no steam");
}
namespace {
// What a held note is heard at, in semitones from the key, looked for near `near`; false: it only rumbles, or it is wind
struct Listener {
  static constexpr int Run = 15360, Heard = 4096, Wait = Run - Heard - 1024; SteamVoice q; std::vector<float> x, c; Listener() : x(static_cast<size_t>(Run)) { q.setup(44100); }
  bool heard(const float *from, float near, float &semis) {
    std::array<float, SteamControls> v; std::copy(from, from + SteamControls, v.begin()); v[ScAttack] = .15f; v[ScGainBy] = v[ScPitchBy] = v[ScHighBy] = v[ScLowBy] = .5f; v[ScVelocity] = 0; SteamSet s; steamCook(v.data(), 44100, s);
    const float note = near < -18 ? 72.f : 60.f, hz = 261.6256f * std::pow(2.f, (note - 60 + near) / 12); const int turn = int(44100 / hz), lo = std::max(3, int(float(turn) * .84f)), hi = int(float(turn) * 1.19f) + 2; if (hi >= 1000) return false;
    q.clear(); q.on(note, .8f, s, false); for (int i = 0; i < Run; i += 32) q.render(s, SteamHands{}, &x[size_t(i)], 32); const float *y = &x[size_t(Wait)]; c.assign(size_t(hi + 2), -1);
    const auto like = [&](int t, int by) { double a = 0, b = 1e-12, d = 1e-12; for (int i = 0; i < Heard; i += by) { a += double(y[i]) * y[i + t]; b += double(y[i]) * y[i]; d += double(y[i + t]) * y[i + t]; } return float(a / std::sqrt(b * d)); };
    int at = 0; for (int t = lo; t <= hi; ++t) c[size_t(t)] = like(t, 1); for (int t = lo + 1; t < hi; ++t) if (c[size_t(t)] > c[size_t(t - 1)] && c[size_t(t)] >= c[size_t(t + 1)] && (!at || c[size_t(t)] > c[size_t(at)])) at = t; float least = 1; for (int t = turn / 3; t < lo; t += 2) least = std::min(least, like(t, 3));
    if (!at || c[size_t(at)] < .9f || least > .55f) return false; const float u = c[size_t(at - 1)], m = c[size_t(at)], w = c[size_t(at + 1)], bow = u - 2 * m + w; semis = near + 12 * std::log2(44100 / (float(at) + (bow < -1e-9f ? .5f * (u - w) / bow : 0)) / hz); return true;
  }
};
} // namespace
bool steamTune(float *v, const float *was) {
  if (v[ScSustain] < .15f || v[ScNoise] > .8f) return false; const auto set = [](const float *p) { return 72 * p[ScTune] - 36 + 1.2f * p[ScFine] - .6f; }; Listener ear; float tune = set(v), want = 12 * std::round(tune / 12), is = 0;
  if (was && was[ScSustain] >= .15f && was[ScNoise] <= .8f && ear.heard(was, set(was), is)) want = std::fabs(is - std::round(is)) < .06f ? std::round(is) : is;
  float low = v[ScHigh]; std::array<float, SteamControls> p; std::copy(v, v + SteamControls, p.begin()); bool good = false;
  for (int pass = 0; pass < 8; ++pass) {
    if (!ear.heard(p.data(), want, is)) { if (good || low * 127 > 46) break; low += 5 / 127.f; p[ScHigh] = low; continue; }   // it rumbles: less of what is low
    good = true; const float off = is - want; tune = std::clamp(tune - off, want - 4, want + 4); const float whole = std::clamp(std::round(tune), -36.f, 36.f); p[ScTune] = (whole + 36) / 72; p[ScFine] = std::clamp((tune - whole + .6f) / 1.2f, 0.f, 1.f); if (std::fabs(off) < .02f) break;
  }
  if (!good) return false; v[ScTune] = p[ScTune]; v[ScFine] = p[ScFine]; v[ScHigh] = p[ScHigh]; return true;
}
float steamWorst(const float *v) {
  float far = std::fabs(4 * v[ScPitchBy] - 2) > .01f ? std::fabs(4 * v[ScPitchBy] - 2) * .2f : 0;
  for (int k = 0; k < SteamLfos; ++k) { const int to = steamTo(steamPlace(stLfo(k, SlTo), v[stLfo(k, SlTo)])); if (to != ScFine && to != ScTune) continue; const float deep = std::max(v[stLfo(k, SlAmount)], std::fabs(v[stLfo(k, SlAmount)] + 2 * v[stLfo(k, SlBy)] - 1)) * (to == ScFine ? 4 : 36); const float shape = v[stLfo(k, SlShape)] * 6; const bool steps = std::fabs(shape - 3) < .02f || shape > 5.98f; far = std::max(far, steps ? 0 : deep); }
  return far;
}
} // namespace amalthea
