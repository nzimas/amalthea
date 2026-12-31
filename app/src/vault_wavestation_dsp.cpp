// SPDX-License-Identifier: GPL-3.0-or-later
// The Wavestation's sound: the A/D's own program on an interpreter (vault_wavestation_core.*), played as it is from outside. Notes,
// wheel, pressure and stick are given to it as MIDI; the panel's controls are written where its program reads a patch, a performance
// and its wave sequences; its effects are changed by parameter messages. What a note that sounds would not hear of any more (its
// cutoff, level, pitch) VAULT leans on in the chips themselves. 31250 samples a second, brought to 44100 by a table of sines.
#include "vault_wavestation.hpp"
#include "vault_wavestation_core.hpp"
#include "vault_dsp.hpp"
#include "vault_rom.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <mutex>
#include <string>
namespace amalthea {
namespace {
using wavestation::Machine; using wavestation::Pack; using wavestation::u8; using wavestation::u32;
std::shared_ptr<const Pack> awake() {   // its owner's ROMs, and its memory after the switch (vault_rom.cpp)
  WavestationRom r; if (!wavestationFromRoms(vaultRomFolder("WAVESTATION", "WAVESTATION_ROM"), r)) return nullptr;
  auto k = std::make_shared<Pack>(); k->rom = std::move(r.rom); k->wave.resize(wavestation::WaveWords); for (size_t i = 0; i < 0x80000; ++i) { k->wave[i] = int16_t(uint16_t(r.wave[0][i] << 8)); k->wave[0x80000 + i] = int16_t(uint16_t(r.wave[1][i] << 8)); k->wave[0x100000 + i] = int16_t(uint16_t(r.wave[3][i] << 8 | r.wave[2][i])); }
  k->first.resize(r.first.size() / 2); std::memcpy(k->first.data(), r.first.data(), r.first.size()); k->ram = std::move(r.ram); k->start.resize(r.start.size() / 4); std::memcpy(k->start.data(), r.start.data(), r.start.size()); return k;
}
struct Shelf { std::mutex one; std::shared_ptr<const Pack> k; std::chrono::steady_clock::time_point next{}; };
Shelf &shelf() { static Shelf s; return s; }
std::shared_ptr<const Pack> pack() {   // read once, shared by every one of them; while it is not there, asked for again every three seconds at most
  auto &[one, k, next] = shelf(); std::lock_guard<std::mutex> hold(one); const auto now = std::chrono::steady_clock::now(); if (!k && now >= next) { k = awake(); next = now + std::chrono::seconds(3); } return k;
}

// ---- where things stand in its memory: a byte in every second place. Patch 1 and performance 1 of RAM 1, its wave sequences' block.
constexpr u32 PatchAt = 0x148ce, PerfAt = 0x10030, SequencesAt = 0x1b9f6; constexpr int FirstOsc = 90, OscSize = 84, StepAt = 512, FirstPart = 37;
constexpr float CutStep = 331;      // its cutoff's steps in the filter chip's
constexpr int Rates[100] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 83, 85, 90, 95, 100, 110, 120, 130, 140, 150, 180, 210, 240, 270, 300, 400, 500, 600, 700};   // (Korg's table, published for developers)

// ---- 31250 to 44100: 625 new samples for every 882
constexpr int Up = 882, Down = 625, Taps = 24;
struct Bridge {
  std::vector<float> h = std::vector<float>(size_t(Up) * Taps);
  Bridge() {
    for (int p = 0; p < Up; ++p) { double sum = 0; for (int k = 0; k < Taps; ++k) { const double x = k - Taps / 2 + 1 - double(p) / Up, w = x / (Taps / 2.), c = .93, s = std::fabs(x) < 1e-9 ? c : std::sin(M_PI * c * x) / (M_PI * x); const double win = std::fabs(w) >= 1 ? 0 : .42 + .5 * std::cos(M_PI * w) + .08 * std::cos(2 * M_PI * w); h[size_t(p * Taps + k)] = float(s * win); sum += s * win; } for (int k = 0; k < Taps; ++k) h[size_t(p * Taps + k)] /= float(sum); }
  }
};
const Bridge &bridge() { static const Bridge b; return b; }
struct Key { int key = -1, note = 60; float cents = 0, bend = 0; bool down = false, held = false, sost = false; uint32_t age = 0; };

struct Wavestation final : VaultEngine {
  std::unique_ptr<Machine> m; std::array<float, WavestationParams> v{};
  std::array<Key, 32> key; uint32_t ages = 0; bool sus = false; float express = 1, gain = 0, gainTo = 0; int quietFor = 1 << 20, wheeled = -1, pressed = -1, most = wavestation::Voices;
  std::array<float, 2 * Taps> wl{}, wr{}; int turn = 0, phase = 0; float dcL = 0, dcR = 0; bool stale = false; int wait = 0, awake = 0;   // (awake: how long its processor goes on for a message, though nothing sounds)
  std::array<int, WavestationParams> told{};                     // an effect's numbers as last sent
  struct Began { u32 start = ~0u; double at = 0; float cut = 0, level = 1, semis = 0; int osc = 0, note = 60; bool dying = false; }; std::array<Began, wavestation::Voices> began;
  Wavestation() { if (auto k = pack()) m = std::make_unique<Machine>(k); bridge(); for (int k = 0; k < WavestationParams; ++k) v[size_t(k)] = vaultWavestation().param[k].def; fresh(); }

  // ---- the panel to its memory
  int n(int k) const { return wavestationWhole(k, v[size_t(k)]); }
  u8 *ram() { return m->ram(); }
  void put(u32 base, int i, int x) { ram()[base + u32(2 * i)] = u8(x); }
  void word(u32 base, int i, int x) { put(base, i, x >> 8); put(base, i + 1, x); }
  void wide(u32 base, int i, int x) { word(base, i, x >> 16); word(base, i + 2, x); }
  void patch(int i, int x) { put(PatchAt, i, x); }
  void osc(int w, int i, int x) { put(PatchAt, FirstOsc + OscSize * w + i, x); }
  int timed(int t) const { return t <= 0 ? 0 : std::clamp(t + n(WcTimes), 1, 99); }
  void wave(int w) {
    auto x = [&](int k) { return n(wsWave(w, k)); };
    osc(w, 0, x(WwSemi)); osc(w, 1, x(WwFine)); osc(w, 5, 50); osc(w, 73, wavestationSounds(v.data(), w) ? x(WwLevel) : 0); static const int bus[] = {3, 1, 2, 4, 8, 12, 15}; osc(w, 82, bus[x(WwBus)]);
    WsSeqStep step[WsStepsMost]; int how = 0; const int steps = wavestationSequence(v.data(), w, step, how);
    if (steps > 1) { osc(w, 2, 0); osc(w, 3, 0); osc(w, 4, w); osc(w, 83, 0); sequence(w, step, steps, how); } else { const int a = 397 + x(WwWave); osc(w, 2, 2); osc(w, 3, a >> 8); osc(w, 4, a); osc(w, 83, a - 396); }
    osc(w, 48, x(WwPitchSource)); osc(w, 49, x(WwPitchAmount)); osc(w, 50, 8); osc(w, 51, 0); osc(w, 70, x(WwRamp)); osc(w, 71, x(WwRampTime)); osc(w, 72, 0);
    osc(w, 66, std::clamp(x(WwCut) + n(WcCut), 0, 99)); osc(w, 67, x(WwExcite)); osc(w, 52, x(WwTrack)); osc(w, 53, x(WwCutSource1)); osc(w, 54, x(WwCutAmount1)); osc(w, 55, x(WwCutSource2)); osc(w, 56, x(WwCutAmount2));
    osc(w, 28, x(WwE0)); osc(w, 24, timed(x(WwT1))); osc(w, 29, x(WwE1)); osc(w, 25, timed(x(WwT2))); osc(w, 30, x(WwE2)); osc(w, 26, timed(x(WwT3))); osc(w, 31, x(WwE3)); osc(w, 27, timed(x(WwT4))); osc(w, 32, 0); osc(w, 33, x(WwEVelocity)); osc(w, 68, 0); osc(w, 69, 0);
    osc(w, 34, timed(x(WwA1))); osc(w, 38, x(WwA1) ? 0 : x(WwAL1)); osc(w, 39, x(WwAL1)); osc(w, 35, timed(x(WwA2))); osc(w, 40, x(WwAL2)); osc(w, 36, timed(x(WwA3))); osc(w, 41, x(WwAL3)); osc(w, 37, timed(x(WwA4))); osc(w, 57, x(WwAVelocity)); osc(w, 58, 0); osc(w, 59, 0); osc(w, 60, x(WwAmpSource)); osc(w, 61, x(WwAmpAmount)); osc(w, 62, 7); osc(w, 63, 0); osc(w, 64, x(WwPan)); osc(w, 65, 0);
    osc(w, 47, 12); slow(w, 6, 74, WwRate1, WwDepth1, x(WwDelay1), x(WwShape1)); slow(w, 15, 78, WwRate2, WwDepth2, 0, x(WwShape2));
  }
  void slow(int w, int at, int inc, int rate, int depth, int delay, int shape) {   // an LFO: delay and fade by one hand; the first six shapes go free, the others begin with the note
    const int d = n(wsWave(w, depth)), fade = delay ? std::min(99, delay) : 0; osc(w, at, n(wsWave(w, rate))); osc(w, at + 1, d); osc(w, at + 2, delay); osc(w, at + 3, fade); osc(w, at + 4, (shape % 5) | (shape >= 5 ? 0x80 : 0)); osc(w, at + 5, 7); osc(w, at + 6, 0); osc(w, at + 7, 9); osc(w, at + 8, 0);
    wide(PatchAt, FirstOsc + OscSize * w + inc, int(int64_t(0x7fffff) * d / ((fade ? Rates[fade] : 1) * 127)));
  }
  void sequence(int w, const WsSeqStep *s, int steps, int how) {   // sequence number w of RAM 1, its steps from 1 + 16 w on; step 0 is where all of them end
    const int first = 1 + w * WsStepsMost, last = first + steps - 1, q = w * 16; int total = 0; bool fades = false; for (int i = 0; i < steps; ++i) { total += s[i].time; fades |= s[i].fade > 0; }   // (with fades it takes two voices, one under the other)
    word(SequencesAt, q, first); word(SequencesAt, q + 2, first); put(SequencesAt, q + 4, how == 1 ? steps - 1 : 0); put(SequencesAt, q + 5, steps - 1); put(SequencesAt, q + 6, 127 | (how == 2 ? 128 : 0)); put(SequencesAt, q + 7, 0); put(SequencesAt, q + 8, fades ? 128 : 0); put(SequencesAt, q + 9, 0); word(SequencesAt, q + 10, 0); word(SequencesAt, q + 12, 0); word(SequencesAt, q + 14, total);
    for (int i = 0; i < steps; ++i) { const int at = StepAt + 16 * (first + i); word(SequencesAt, at, i + 1 < steps ? first + i + 1 : 0); word(SequencesAt, at + 2, i ? first + i - 1 : 0); word(SequencesAt, at + 4, i + 1 < steps ? (i || how == 1 ? 0xffff : 0xfffe) : how == 1 ? last : first); word(SequencesAt, at + 6, 0x8000 | (32 + s[i].wave)); put(SequencesAt, at + 8, 72 + s[i].semis); put(SequencesAt, at + 9, s[i].fine); word(SequencesAt, at + 10, s[i].fade); word(SequencesAt, at + 12, s[i].time); put(SequencesAt, at + 14, s[i].level); put(SequencesAt, at + 15, 127); }
  }
  void vector() {   // its mix envelope: where, how long, how steep
    int x[5], y[5]; for (int i = 0; i < WsPoints; ++i) { x[i] = n(WcX + i); y[i] = n(WcY + i); const int a = std::abs(x[i] - 127) + std::abs(y[i] - 127); if (a > 127) { x[i] = 127 + (x[i] - 127) * 127 / a; y[i] = 127 + (y[i] - 127) * 127 / a; } }   // (inside the square on its corner: past its sides the levels fall away, and no stick gets there)
    x[4] = x[3]; y[4] = y[3]; for (int i = 0; i < 5; ++i) { patch(66 + i, x[i]); patch(71 + i, y[i]); }
    static const int count[2][4] = {{20, 22, 24, 32}, {30, 28, 26, 32}}; for (int i = 0; i < 4; ++i) { const int t = timed(n(WcT + i)), r = Rates[t]; patch(16 + i, t); word(PatchAt, count[0][i], r); word(PatchAt, count[1][i], r); wide(PatchAt, 34 + 4 * i, int(int64_t(0xff0000) * (x[i + 1] - x[i]) / r)); wide(PatchAt, 50 + 4 * i, int(int64_t(0xff0000) * (y[i + 1] - y[i]) / r)); }
    patch(76, 127); patch(77, n(WcLoop)); patch(78, n(WcSourceAC)); patch(79, n(WcAmountAC)); patch(80, 7); patch(81, 0); patch(82, n(WcSourceBD)); patch(83, n(WcAmountBD)); patch(84, 9); patch(85, 0);
  }
  void common() { patch(86, n(WcWaves)); patch(87, 0); patch(88, 0); put(PerfAt, FirstPart + 4, n(WcMode) == 0 ? 0x36 : n(WcMode) == 1 ? 0x3a : 0x3e); }
  // ---- by its wire
  void send(std::initializer_list<int> b) { awake = VaultRate; u8 q[8]; int c = 0; for (int x : b) q[c++] = u8(x); m->midi(q, c); }
  void tell(int number, int x) {
    awake = VaultRate;
    char d[8]; int c = 0; const bool less = x < 0; x = std::abs(x); do { d[c++] = char('0' + x % 10); x /= 10; } while (x && c < 6); if (less) d[c++] = '-';
    u8 q[20] = {0xf0, 0x42, 0x30, 0x28, 0x41, u8(number & 127), u8(number >> 7)}; int k = 7; while (c) q[k++] = u8(d[--c]); q[k++] = 0; q[k++] = 0xf7; m->midi(q, k);
  }
  void effects() {   // what differs from what it was last told: which effects, where they stand, their dials
    static const int prog[2] = {WcFx1, WcFx2};
    for (int u = 0; u < 2; ++u) {
      const auto &f = wavestationFx(n(prog[u])); bool mine = false; auto here = [&] { if (!mine) tell(266, u + 1); mine = true; };
      if (told[size_t(prog[u])] != f.number) { told[size_t(prog[u])] = f.number; tell(258 + u, f.number); for (int d = 0; d < WsFxDials; ++d) told[size_t(prog[u] + 1 + d)] = f.at[d]; }
      for (int d = 0; d < WsFxDials; ++d) if (f.dial[d].param >= 0) { const int x = wavestationFxValue(f, d, v[size_t(prog[u] + 1 + d)]); int &was = told[size_t(prog[u] + 1 + d)]; if (x != was) { was = x; here(); tell(316 + f.dial[d].param, x); if (f.number == 17 && f.dial[d].param == 0) tell(319, x); } }
    }
    const std::pair<int, int> route[] = {{WcPlace, 257}, {WcMixC, 260}, {WcMixD, 261}}; for (auto [k, number] : route) if (told[size_t(k)] != n(k)) { told[size_t(k)] = n(k); tell(number, n(k)); }
  }
  void give(int k) {
    if (!m) return; if (k < WcWaves) { wave(k / WsWaveControls); return; }
    if (k == WcVolume) { gainTo = v[WcVolume] * v[WcVolume] * 12 * express; return; } if (k == WcTune) return;
    if (k == WcStickX || k == WcStickY) { send({0xb0, 16, joy(false)}); send({0xb0, 17, joy(true)}); return; }
    if (k >= WcPlace) { stale = true; return; }
    if (k == WcCut || k == WcTimes || k == WcWaves) for (int w = 0; w < WsWaves; ++w) wave(w);
    if (k == WcTimes || k >= WcX) vector();
    common();
  }
  int joy(bool y) const { const int a = n(WcStickX) - 64, b = n(WcStickY) - 64, c = std::abs(a) + std::abs(b), q = y ? b : a; return std::clamp(64 + (c > 64 ? q * 64 / c : q), 0, 127); }
  void whole() { if (!m) return;   // (not the stick: told before a note is there, it is used up)
    for (int w = 0; w < WsWaves; ++w) wave(w); vector(); common(); give(WcVolume); gain = gainTo; stale = true; }
  void set(int k, float x, bool now) override { if (k < 0 || k >= WavestationParams) return; const int was = n(k); v[size_t(k)] = x; if (k == WcVolume || n(k) != was) give(k); if (now && k == WcVolume) gain = gainTo; }

  // ---- played
  void end(Key &e) { const int at = e.note; e = Key{}; for (auto &o : key) if (o.key >= 0 && o.note == at) return; if (m) send({0x80, at, 64}); }
  void on(int k, float note, float vel) override {
    if (!m) return; if (pressed > 0 && std::none_of(key.begin(), key.end(), [](const Key &o) { return o.key >= 0; })) { pressed = 0; send({0xd0, 0}); }
    Key *e = nullptr; for (auto &o : key) if (o.key == k) e = &o; if (e) end(*e); if (!e) for (auto &o : key) if (o.key < 0) { e = &o; break; } if (!e) { e = &key[0]; for (auto &o : key) if (o.age < e->age) e = &o; end(*e); }
    if (most < wavestation::Voices) {   // a host with little room: the oldest notes go, and are heard going
      const int each = wavestationCount(v.data()); int held = 0; for (auto &o : key) held += o.key >= 0; while ((held + 1) * each > most && held > 0) { Key *old = nullptr; for (auto &o : key) if (o.key >= 0 && (!old || o.age < old->age)) old = &o; end(*old); --held; }
      int live = 0; for (auto &t : began) live += t.start != ~0u && !t.dying; for (int spare = live + each - most; spare > 0; --spare) { int at = -1; float least = 1e9f; for (int t = 0; t < wavestation::Voices; ++t) { const auto &q = began[size_t(t)]; if (q.start == ~0u || q.dying) continue; bool down = false; for (auto &o : key) down |= o.key >= 0 && o.note == q.note; const float loud = m->tones()[t].amp + (down ? 1e6f : 0); if (loud < least) { least = loud; at = t; } } if (at < 0) break; began[size_t(at)].dying = true; }
    }
    e->key = k; e->note = std::clamp(int(std::lround(note)), 0, 127); e->cents = note - float(e->note); e->bend = every; e->down = true; e->age = ++ages; quietFor = 0; send({0x90, e->note, std::clamp(int(std::lround(vel * 127)), 1, 127)}); stick();
  }
  int young = 0;                                           // a program just begun has not looked at its stick yet: it is told 60 ms on
  int later = 0;                                           // till the stick is told again: 11 ms after its voices are seen to begin, 200 ms at the most
  void stick() { if (wavestationCount(v.data()) > 1 && (n(WcStickX) != 64 || n(WcStickY) != 64)) later = int(VaultRate * .2); }
  void again() { for (int k : {int(WcStickX), int(WcStickY)}) if (const int x = joy(k == WcStickY); x != 64) { send({0xb0, k == WcStickX ? 16 : 17, x > 64 ? x - 1 : x + 1}); give(k); } }   // (a note begins where its envelope is, wherever the stick stands: it is moved there again)
  float every = 0;
  void off(int k, float) override { for (auto &e : key) if (e.key == k && e.down) { e.down = false; if (sus || e.sost) e.held = true; else end(e); } }
  void sustain(bool b) override { sus = b; if (!b) for (auto &e : key) if (e.held && !e.sost) end(e); }
  void sostenuto(bool b) override { for (auto &e : key) { const bool was = e.sost; e.sost = b && e.down; if (!b && was && e.held && !sus) end(e); } }
  void portamento(bool) override {}                              // (it has none)
  void touch(int, float p) override { const int x = std::clamp(int(std::lround(p * 127)), 0, 127); if (m && x != pressed) { pressed = x; send({0xd0, x}); } }   // (its pressure is every note's)
  void bend(int k, float semis) override { for (auto &e : key) if (k < 0 || e.key == k) e.bend = semis; if (k < 0) every = semis; }
  void wheel(float x) override { const int w = std::clamp(int(std::lround(x * 127)), 0, 127); if (m && w != wheeled) { wheeled = w; send({0xb0, 1, w}); } }
  void expression(float x) override { express = x; gainTo = v[WcVolume] * v[WcVolume] * 12 * express; }
  void letGo() override { sus = false; for (auto &e : key) if (e.key >= 0) end(e); }
  void voices(int n) override { most = std::clamp(n, 4, int(wavestation::Voices)); }
  void fresh() { if (!m) return; m->again(); key.fill(Key{}); began.fill(Began{}); sus = false; wl.fill(0); wr.fill(0); young = int(VaultRate * .06); turn = phase = later = awake = wait = 0; dcL = dcR = 0; quietFor = 1 << 20; pressed = wheeled = -1; told.fill(-9999); told[WcFx1] = told[WcFx2] = 0; told[WcPlace] = 0; told[WcMixC] = 1; told[WcMixD] = 11; whole(); }
  void quiet() override { fresh(); }
  void clear() override { express = 1; every = 0; ages = 0; fresh(); }

  // A voice begins with its patch as it is then: what the panel does after that, it hears from here.
  void lean() {
    auto *t = m->tones(); const float tune = v[WcTune] - .5f;
    for (int i = 0; i < wavestation::Voices; ++i) {
      auto &q = began[size_t(i)]; auto &o = t[i]; if (!o.on || (o.amp < 1 && o.df[1] == 0 && q.start != ~0u && o.at > 3000)) { q.start = ~0u; q.dying = false; o.louder = 1; o.open = 0; o.bent = 1; if (!o.on) continue; }
      const auto who = m->who(i); if (q.start != o.start || q.note != who.key || o.at < q.at - 200000) { if (later > 0) later = 500; const bool same = q.start != ~0u && q.osc == who.osc && q.note == who.key; q.start = o.start; if (!same) { q.osc = who.osc; q.note = who.key; q.cut = cutOf(who.osc); q.level = levelOf(who.osc); q.semis = float(n(wsWave(who.osc, WwSemi))); q.dying = false; o.louder = 1; } } q.at = o.at;
      const Key *k = nullptr; for (auto &e : key) if (e.key >= 0 && e.note == q.note && (!k || e.age > k->age)) k = &e;
      if (k) o.lift = k->bend + k->cents; const float semis = tune + o.lift + float(n(wsWave(q.osc, WwSemi))) - q.semis; o.bent = std::exp2(semis / 12);
      o.open = (q.cut - cutOf(q.osc)) * CutStep; const float to = q.dying ? 0 : q.level > 0 ? std::min(8.f, levelOf(q.osc) / q.level) : 1; o.louder += (to - o.louder) * .06f; if (q.dying && o.louder < .002f) { o.on = false; q.start = ~0u; q.dying = false; }
    }
  }
  float cutOf(int w) const { return std::clamp(std::round(v[size_t(wsWave(w, WwCut))] * 990) * .1f + float(n(WcCut)), 0.f, 99.f); }
  float levelOf(int w) const { return v[size_t(wsWave(w, WwLevel))] * 99; }
  bool render(float *l, float *r) override {
    if (!m) return false; if (stale && (wait -= VaultBlock) <= 0) { stale = false; wait = 1024; if (m->waiting() < 200) effects(); else stale = true; }
    if ((awake -= VaultBlock) < 0 && quietFor > int(VaultRate * 6) && std::none_of(key.begin(), key.end(), [](const Key &o) { return o.key >= 0; })) { gain = gainTo; return false; }
    if (young > 0) young -= VaultBlock; else if (later > 0 && !m->waiting() && (later -= VaultBlock) <= 0) again();
    lean(); const auto &b = bridge(); float most_ = 0;
    for (int i = 0; i < VaultBlock; ++i) {
      phase += Down; if (phase >= Up) { phase -= Up; float a, c; m->frame(a, c); dcL += (a - dcL) * .0006f; dcR += (c - dcR) * .0006f; turn = (turn + 1) % Taps; wl[size_t(turn)] = wl[size_t(turn + Taps)] = a - dcL; wr[size_t(turn)] = wr[size_t(turn + Taps)] = c - dcR; }
      const float *h = b.h.data() + size_t(phase) * Taps, *p = wl.data() + turn + 1, *q = wr.data() + turn + 1; float a = 0, c = 0; for (int k = 0; k < Taps; ++k) { a += h[k] * p[k]; c += h[k] * q[k]; }
      gain += (gainTo - gain) * .004f; l[i] = a * gain; r[i] = c * gain; most_ = std::max({most_, std::fabs(a), std::fabs(c)});
    }
    if (m->stopped()) { const auto held = key; fresh(); (void)held; }
    if (most_ > 2e-5f) quietFor = 0; else quietFor += VaultBlock; return true;
  }
  void view(VaultState::View &q) const override { q.voice.fill(0); q.note.fill(-1); if (!m) return; int c = 0; auto *t = m->tones(); for (int i = 0; i < wavestation::Voices && c < 16; ++i) if (t[i].on && t[i].amp > 60) { q.voice[size_t(c)] = std::clamp(t[i].amp * t[i].mix / (32767.f * 32767.f) * 2, .05f, 1.f); q.note[size_t(c++)] = int8_t(m->who(i).key); } }
};
} // namespace
std::unique_ptr<Machine> &shapesOf() { static std::unique_ptr<Machine> m; return m; }   // (what wavestationShape plays its waves on)
void wavestationRest() { auto &s = shelf(); std::lock_guard<std::mutex> hold(s.one); s.k.reset(); s.next = {}; shapesOf().reset(); }
bool wavestationThere() { static bool there = false; if (!there) there = pack() != nullptr; return there; }
const float *wavestationShape(int w) {   // read out of the waves themselves, as the program finds them for a low note; the screen's (one thread)
  static std::array<std::unique_ptr<std::array<float, WsShape>>, WsSounds> have; auto &m = shapesOf(); if (w < 0 || w >= WsSounds || !wavestationThere()) return nullptr; auto &o = have[size_t(w)]; if (o) return o->data();
  const auto k = pack(); if (!m) m = std::make_unique<Machine>(k); else m->again(); auto put = [&](int i, int x) { m->ram()[PatchAt + u32(2 * i)] = u8(x); }; const int a = 397 + w; put(86, 0); put(FirstOsc + 2, 2); put(FirstOsc + 3, a >> 8); put(FirstOsc + 4, a); put(FirstOsc + 83, a - 396); put(FirstOsc + 73, 99); put(FirstOsc + 34, 0); put(FirstOsc + 38, 99); put(FirstOsc + 39, 99);
  const u8 note[3] = {0x90, 40, 110}; m->midi(note, 3); const wavestation::Tone *t = nullptr; for (int i = 0; i < 60 && !t; ++i) { m->cpu(20000); for (int q = 0; q < wavestation::Voices; ++q) if (m->tones()[q].on) t = &m->tones()[q]; }
  o = std::make_unique<std::array<float, WsShape>>(); o->fill(0); if (!t || t->start < wavestation::WaveAt) return o->data();
  const bool turn = wavestationSound(w).kind == 2; const u32 first = turn ? t->loop : t->start, last = turn ? t->end : std::min(t->end, t->start + 6000u); float most = 1; std::array<float, WsShape> q{};
  for (int i = 0; i < WsShape; ++i) { const u32 from = first + u32(uint64_t(last - first) * unsigned(i) / WsShape) - wavestation::WaveAt; float x = 0; if (turn) x = k->wave[std::min(from, wavestation::WaveWords - 1)]; else for (u32 j = from; j < std::min(from + (last - first) / WsShape + 1, wavestation::WaveWords); ++j) if (std::fabs(float(k->wave[j])) > std::fabs(x)) x = k->wave[j]; q[size_t(i)] = x; most = std::max(most, std::fabs(x)); }
  for (int i = 0; i < WsShape; ++i) (*o)[size_t(i)] = q[size_t(i)] / most; return o->data();
}
std::unique_ptr<VaultEngine> vaultWavestationEngine() { return std::make_unique<Wavestation>(); }
} // namespace amalthea
