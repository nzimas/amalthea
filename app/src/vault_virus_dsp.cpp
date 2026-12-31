// SPDX-License-Identifier: GPL-3.0-or-later
// The Virus C's sound: its own synthesis program, translated instruction by instruction (vault_virus_core*), run as the instrument
// runs it: 128 frames at a time at 46875 Hz, notes given to it as MIDI and its controls as its panel sends them. What is VAULT's: how
// many voices there are, a bend for each note, the held notes behind the pedals, the output's level, the way from 46875 to 44100.
#include "vault_virus.hpp"
#include "vault_virus_core.hpp"
#include "vault_rom.hpp"
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <string>
namespace virus {
std::atomic<unsigned> skipped{0};
void State::trap(u32, int) { ++lost; skipped.fetch_add(1, std::memory_order_relaxed); }
}
namespace amalthea {
namespace {
using virus::State;
constexpr int Slots = 45, FirstSlot = 0x16, SlotSize = 0x2d, YLow = 0x40000, Single = 0x83f, Frames = 128;
constexpr int Voices = 32, Few = 8, Keys = 94;
int &yAt(State &S, uint32_t a) { return S.X[a >= 0x20000 ? a : YLow + a]; }
void block(State &S) {   // one turn of the program: the frames it made last are read before it (Virus::take)
  S.X[0x2c9b7] = S.X[0x2c9b6]; S.X[virus::SPARE] = 0; f_2c02e(S);
}
void word(State &S, uint32_t w, bool midi) { const uint32_t at = midi ? 0x2c9aa : 0x2c9ac, m = midi ? 63 : 255, a = uint32_t(S.X[at]) & 0xffffff; S.X[a] = virus::sx(w); S.X[at] = int((a & ~m) | ((a + 1) & m)); }   // (its rings of words from the panel's processor)
void one(State &S, int page, int part, int number, int value) { word(S, 0xf4f400u | uint32_t(page), false); word(S, uint32_t(part << 16 | number << 8 | value), false); }
void next(State &S) { S.r7 = S.r7 + 0x400 >= 0x3ac00 ? S.r7 + 0x400 - 0xc00 : S.r7 + 0x400; }
void whole(State &S, const uint8_t *sound) { word(S, 0xf47555, false); word(S, 0x100000 | 0x40 << 8, false); for (int i = 0; i < 258; i += 3) { auto b = [&](int k) { return k < 256 ? uint32_t(sound[k]) : 0u; }; word(S, b(i) << 16 | b(i + 1) << 8 | b(i + 2), false); } }
struct Pack { State state; std::array<std::array<float, ViShape>, 64> wave; };
std::shared_ptr<const Pack> awake(const std::vector<uint8_t> &d) {   // its memory after the switch, as vault_rom.cpp makes it
  constexpr size_t X = 0x40000, Y = 0x20000, Low = 0xf00;
  if (d.size() < (X + Y + Low) * 3 + 4) return nullptr; const uint8_t *q = d.data(); auto three = [&] { const uint32_t v = uint32_t(q[0]) | uint32_t(q[1]) << 8 | uint32_t(q[2]) << 16; q += 3; return virus::sx(v); }; auto four = [&] { uint32_t v; std::memcpy(&v, q, 4); q += 4; return v; };
  auto k = std::make_shared<Pack>(); State &S = k->state; for (size_t i = 0; i < X; ++i) S.X[i] = three(); for (size_t i = 0; i < Y; ++i) S.X[YLow + int(i)] = three(); for (size_t i = 0; i < Low; ++i) S.low[i] = three();
  const uint32_t n = four(); if (n > 64 || d.size() != (X + Y + Low + n) * 3 + 4 + 256 + 64 * ViShape) return nullptr; for (uint32_t i = 0; i < n; ++i) S.over[i] = three();
  uint32_t w[64]; for (auto &x : w) x = four(); uint32_t *const reg[] = {&S.r0, &S.r1, &S.r2, &S.r3, &S.r4, &S.r5, &S.r6, &S.r7, &S.n0, &S.n1, &S.n2, &S.n3, &S.n4, &S.n5, &S.n6, &S.n7, &S.m0, &S.m1, &S.m2, &S.m3, &S.m4, &S.m5, &S.m6, &S.m7}; for (int i = 0; i < 24; ++i) *reg[i] = w[i];
  uint64_t a[4]; std::memcpy(a, w + 24, 32); S.a = int64_t(a[0]); S.b = int64_t(a[1]); S.x0 = virus::sx(int64_t(a[2])); S.x1 = virus::sx(int64_t(a[2] >> 24)); S.y0 = virus::sx(int64_t(a[3])); S.y1 = virus::sx(int64_t(a[3] >> 24));
  for (auto &t : k->wave) for (auto &x : t) x = float(int8_t(*q++)) / 127;
  // some moments after its switch: what its panel's processor sends it first, a sound with nothing in it, its output at half, so that nothing clips before VAULT's own level
  S.most = Voices; S.r7 = (uint32_t(yAt(S, 0x2c02b)) & 0xffffff) + 0x400; if (S.r7 >= 0x3ac00) S.r7 -= 0xc00; static constexpr int first[][2] = {{122, 0}, {106, 1}, {124, 0}, {94, 1}, {95, 0}, {127, 64}, {92, 64}, {93, 16}}; block(S); next(S); for (auto &p : first) one(S, 0x72, 0, p[0], p[1]); for (int i = 0; i < 4; ++i) { block(S); next(S); }
  whole(S, VirusStart); for (int i = 0; i < 400; ++i) { block(S); for (int j = 0; j < Frames * 8; j += 4) yAt(S, S.r7 + uint32_t(j)) = 0; next(S); } if (S.lost) return nullptr; return k;
}
struct Shelf { std::mutex one; std::shared_ptr<const Pack> k; std::chrono::steady_clock::time_point next{}; };
Shelf &shelf() { static Shelf s; return s; }
std::shared_ptr<const Pack> pack() {   // read once, shared by every one of them; while it is not there, asked for again every three seconds at most
  auto &[one, k, next] = shelf(); std::lock_guard<std::mutex> hold(one); const auto now = std::chrono::steady_clock::now(); if (!k && now >= next) { k = awake(virusFromUpdate(vaultRomFolder("VIRUS", "VIRUS_ROM"))); next = now + std::chrono::seconds(3); } return k;
}

// ---- 46875 to 44100: 588 new samples for every 625
constexpr int Up = 588, Down = 625, Taps = 32;
struct Bridge {
  std::vector<float> h = std::vector<float>(size_t(Up) * Taps);
  Bridge() {
    for (int p = 0; p < Up; ++p) { double sum = 0; for (int k = 0; k < Taps; ++k) { const double x = k - Taps / 2 + 1 - double(p) / Up, w = x / (Taps / 2.), c = .9, s = std::fabs(x) < 1e-9 ? c : std::sin(M_PI * c * x) / (M_PI * x); const double win = std::fabs(w) >= 1 ? 0 : .42 + .5 * std::cos(M_PI * w) + .08 * std::cos(2 * M_PI * w); h[size_t(p * Taps + k)] = float(s * win); sum += s * win; } for (int k = 0; k < Taps; ++k) h[size_t(p * Taps + k)] /= float(sum); }
  }
};
const Bridge &bridge() { static const Bridge b; return b; }
struct Key { int key = -1, note = 60; float bend = 0; bool down = false, held = false, sost = false; uint32_t age = 0; };

struct Virus final : VaultEngine {
  std::shared_ptr<const Pack> from; std::unique_ptr<State> s; std::array<float, VaultParamsMax> v{}; const VaultMachine &m = vaultVirus();
  std::array<Key, 32> key; uint32_t ages = 0; bool sus = false, port = true; float express = 1, gain = 0, gainTo = 0, dcL = 0, dcR = 0; int quietFor = 1 << 20, wheeled = -1, pressed = -1, most = Voices;
  std::array<uint8_t, 1024> wire{}; int head = 0, tail = 0; std::array<int16_t, 256> told{}; std::array<uint8_t, 256> want{}; std::array<uint8_t, 128> struck{}; int swap = 0; int turn = 0; bool all = false; int hold = 0;   // (struck: how often a note was begun since it was last ended, for MONO counts them; swap: KEYS is about to change; told: a control's value as last sent; all: the whole sound is to be sent)
  std::array<float, Taps + Frames> wl{}, wr{}; int have = 0, phase = 0;
  Virus() { bridge(); for (int k = 0; k < m.params; ++k) v[size_t(k)] = m.param[k].def; take(); fresh(); }
  void take() { if (!from && (from = pack())) s = std::make_unique<State>(from->state); }
  void send(std::initializer_list<int> b) { if (((head - tail) & 1023) > 1000) return; for (int x : b) { wire[size_t(head)] = uint8_t(x); head = (head + 1) & 1023; } }
  int value(int n) const { const int k = virusOf(n); const int x = k < 0 ? VirusStart[n] : virusWhole(k, v[size_t(k)]); return n == 5 && !port ? 0 : x; }
  void set(int k, float x, bool now) override { if (k < 0 || k >= m.params) return; v[size_t(k)] = x; const int n = virusNumber(k); if (n == ViVolume) { gainTo = level(); if (now) gain = gainTo; } else want[size_t(n)] = uint8_t(value(n)); }
  float level() const { const float x = v[size_t(virusOf(ViVolume))]; return x * x * 22 * express; }
  // What the panel's processor would have sent by now: MIDI first come first served, then the controls that moved, a few a turn.
  void feed() {
    State &S = *s; if (all) { uint8_t b[256]; for (int n = 0; n < 256; ++n) { b[n] = virusOf(n) < 0 ? VirusStart[n] : want[size_t(n)]; told[size_t(n)] = b[n]; } b[128 + 26] = b[128 + 27] = 64; whole(S, b); all = false; hold = 3; wheeled = pressed = -1; return; }   // (the wheel bends through VAULT, note by note)
    if (hold > 0) { --hold; return; }   // (a sound is taken in before anything is played on it)
    if (!swap && told[Keys] != want[Keys]) { for (int n = 0; n < 128; ++n) if (struck[size_t(n)]) release(n); swap = 1; }   // (KEYS changes with every note let go, or it forgets those it had; those held begin again)
    for (int sent = 0; tail != head && sent < 45;) { const int n = (wire[size_t(tail)] & 0xf0) == 0xd0 ? 2 : 3; for (int i = 0; i < n; ++i) { word(S, uint32_t(wire[size_t(tail)]) << 16, true); tail = (tail + 1) & 1023; } sent += n; }
    if (swap == 1) { if (tail == head) swap = 2; return; }
    if (swap == 2) { told[Keys] = want[Keys]; one(S, Keys < 128 ? 0x70 : 0x71, 0x40, Keys & 127, want[Keys]); swap = 0; hold = 1; for (auto &e : key) if (e.key >= 0) begin(e.note, 90); return; }
    for (int i = 0, sent = 0; i < 256 && sent < 40; ++i) { const int n = turn; turn = (turn + 1) & 255; if (virusOf(n) < 0 || told[size_t(n)] == want[size_t(n)]) continue; told[size_t(n)] = want[size_t(n)]; one(S, n < 128 ? 0x70 : 0x71, 0x40, n & 127, want[size_t(n)]); ++sent; }
  }
  void fresh() {
    if (s) { *s = from->state; s->most = most; } head = tail = 0; struck.fill(0); swap = 0; key.fill(Key{}); sus = false; dcL = dcR = 0; quietFor = 1 << 20; wheeled = pressed = -1; wl.fill(0); wr.fill(0); have = Taps; used = phase = 0; for (int n = 0; n < 256; ++n) want[size_t(n)] = uint8_t(value(n)); all = true; hold = 0; gain = gainTo = level();
  }
  void begin(int n, int vel) { send({0x90, n, vel}); if (struck[size_t(n)] < 32) ++struck[size_t(n)]; }
  void release(int n) { for (int i = std::max<int>(1, struck[size_t(n)]); i > 0; --i) send({0x80, n, 64}); struck[size_t(n)] = 0; }
  void end(Key &e) { const int n = e.note; e = Key{}; for (auto &o : key) if (o.key >= 0 && o.note == n) return; release(n); }
  void on(int k, float note, float vel) override {
    if (pressed > 0 && std::none_of(key.begin(), key.end(), [](const Key &o) { return o.key >= 0; })) { pressed = 0; send({0xd0, 0}); }   // (nobody leans on a key any more)
    Key *e = nullptr; for (auto &o : key) if (o.key == k) e = &o; if (e) end(*e); if (!e) for (auto &o : key) if (o.key < 0) { e = &o; break; } if (!e) { e = &key[0]; for (auto &o : key) if (o.age < e->age) e = &o; end(*e); }
    e->key = k; e->note = std::clamp(int(std::lround(note)), 0, 127); e->down = true; e->age = ++ages; quietFor = 0; begin(e->note, std::clamp(int(std::lround(vel * 127)), 1, 127));
  }
  void off(int k, float) override { for (auto &e : key) if (e.key == k && e.down) { e.down = false; if (sus || e.sost) e.held = true; else end(e); } }
  void sustain(bool b) override { sus = b; if (!b) for (auto &e : key) if (e.held && !e.sost) end(e); }
  void sostenuto(bool b) override { for (auto &e : key) { const bool was = e.sost; e.sost = b && e.down; if (!b && was && e.held && !sus) end(e); } }
  void portamento(bool b) override { port = b; want[5] = uint8_t(value(5)); }
  void touch(int, float p) override { const int x = std::clamp(int(std::lround(p * 127)), 0, 127); if (x != pressed) { pressed = x; send({0xd0, x}); } }   // (the instrument knows a channel's pressure, not a key's)
  void bend(int k, float semis) override { for (auto &e : key) if (k < 0 || e.key == k) e.bend = semis; const int w = std::clamp(8192 + int(semis * 682), 0, 16383); send({0xe0, w & 127, w >> 7}); }   // (for the matrix; the pitch itself is leaned on, voice by voice)
  void slide(int, float x) override { send({0xb0, 2, std::clamp(int(x * 127), 0, 127)}); }   // (BREATH)
  void wheel(float x) override { const int w = std::clamp(int(std::lround(x * 127)), 0, 127); if (w != wheeled) { wheeled = w; send({0xb0, 1, w}); } }
  void expression(float x) override { express = x; gainTo = level(); }
  void letGo() override { sus = false; for (auto &e : key) if (e.key >= 0) end(e); }
  void voices(int n) override { most = n < 16 ? Few : Voices; fresh(); }
  void quiet() override { const int w = wheeled; fresh(); if (w > 0) wheel(float(w) / 127); }
  void clear() override { port = true; express = 1; ages = 0; take(); fresh(); }
  void mend() {   // its memory was spoiled: the instrument again as after its switch, with the same settings, and the keys that are down
    const auto held = key; const bool was = sus; const int w = wheeled; fresh(); sus = was; key = held; if (w > 0) wheel(float(w) / 127); for (auto &e : key) if (e.key >= 0) begin(e.note, 90); quietFor = 0;
  }
  bool more() {   // 128 frames more from it, behind those still to be used; true: something sounds
    State &S = *s; bool sounding = false;
    for (int i = 0; i < Slots; ++i) {   // a bend is its key's: every voice sounding that note
      const int at = FirstSlot + SlotSize * i; if ((S.X[at + 1] & 0xffffff) != Single || (S.X[YLow + at + 3] & 0xffffff) == 0xfc) { S.lean[i] = 0; continue; } sounding = true; const int n = S.X[at + 3] >> 16 & 127; const Key *k = nullptr; for (auto &e : key) if (e.key >= 0 && e.note == n && (!k || e.age > k->age)) k = &e; if (k) S.lean[i] = int(std::lround(k->bend * 4096));
    }
    feed(); block(S); if (S.lost) return sounding; const uint32_t r = S.r7;
    std::memmove(wl.data(), wl.data() + have - Taps, sizeof(float) * Taps); std::memmove(wr.data(), wr.data() + have - Taps, sizeof(float) * Taps); have = Taps;
    for (int i = 0; i < Frames; ++i) { wl[size_t(have + i)] = float(yAt(S, r + uint32_t(i) * 8 + 1)) * (1 / 8388608.f); wr[size_t(have + i)] = float(yAt(S, r + uint32_t(i) * 8 + 5)) * (1 / 8388608.f); yAt(S, r + uint32_t(i) * 8) = yAt(S, r + uint32_t(i) * 8 + 4) = 0; } have += Frames; next(S); return sounding;
  }
  int used = 0; bool going = false;   // (used: how far into the window the next frame's first tap is)
  bool render(float *l, float *r) override {
    if (!s || (quietFor > int(VaultRate * 4) && head == tail)) { gain = gainTo; return false; }
    const float *const h = bridge().h.data(); float top = 0;
    for (int i = 0; i < VaultBlock; ++i) {
      if (used + Taps > have) { const int behind = Taps - (have - used); going = more(); used = behind; if (s->lost) { mend(); used = 0; std::fill(l, l + VaultBlock, 0.f); std::fill(r, r + VaultBlock, 0.f); return true; } }
      const float *t = h + phase * Taps, *x = wl.data() + used, *y = wr.data() + used; float a = 0, b = 0; for (int k = 0; k < Taps; ++k) { a += t[k] * x[k]; b += t[k] * y[k]; } phase += Down; while (phase >= Up) { phase -= Up; ++used; }
      gain += (gainTo - gain) * .004f; dcL += (a - dcL) * .0004f; dcR += (b - dcR) * .0004f; a -= dcL; b -= dcR; l[i] = a * gain; r[i] = b * gain; top = std::max({top, std::fabs(a), std::fabs(b)});
    }
    if (going || top > 8e-6f) quietFor = 0; else quietFor += VaultBlock; return true;
  }
  void view(VaultState::View &q) const override {
    q.voice.fill(0); q.note.fill(-1); if (!s) return; const State &S = *s; int n = 0; for (int i = 0; i < Slots && n < 16; ++i) { const int at = FirstSlot + SlotSize * i; if ((S.X[at + 1] & 0xffffff) != Single || (S.X[YLow + at + 3] & 0xffffff) == 0xfc) continue; q.voice[size_t(n)] = std::max(.06f, std::clamp(float(S.X[at + 7]) / 8388608.f, 0.f, 1.f)); q.note[size_t(n++)] = int8_t(S.X[at + 3] >> 16 & 127); }
  }
};
} // namespace
void virusRest() { auto &s = shelf(); std::lock_guard<std::mutex> hold(s.one); s.k.reset(); s.next = {}; }
bool virusThere() { return pack() != nullptr; }
unsigned virusSkipped() { return virus::skipped.load(std::memory_order_relaxed); }
const float *virusWave(int w) { const auto k = pack(); return k ? k->wave[size_t(std::clamp(w, 0, 63))].data() : nullptr; }
std::unique_ptr<VaultEngine> vaultVirusEngine() { return std::make_unique<Virus>(); }
} // namespace amalthea
