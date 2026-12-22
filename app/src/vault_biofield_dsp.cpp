// SPDX-License-Identifier: GPL-3.0-or-later
// The Biofield's sound: its own synthesis program, translated instruction by instruction (vault_biofield_core*), run as the
// instrument runs it: sixteen frames at a time at 44.1 kHz, notes and controllers given to it as MIDI, its controls by the numbers
// of its own list, through the program's own way of changing one. What is VAULT's: how many voices there are, a bend for each
// note, the held notes behind the pedals, the output's level.
#include "vault_biofield.hpp"
#include "vault_biofield_core.hpp"
#include "vault_biofield_waves.hpp"
#include "vault_dsp.hpp"
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstddef>
namespace biofield {
namespace {
#include "vault_biofield_core.inc"
void unpack(const uint32_t *from, size_t n, int *to) { for (size_t i = 0; i < n; ++i) if (from[i] >> 24) to += from[i] - (1u << 24); else *to++ = sx(from[i]); }
// The flash chip: the sound the instrument starts with, and the wavetables; nothing else is in it.
int first(const State &S, int i) { return i < 0x17f ? S.Y[0x1e25 + i] & 0xff : 0; }
constexpr int FirstPage = 0x400, WavePages = 0x1200;
}
std::atomic<unsigned> skipped{0};
void State::trap(u32, int) { ++lost; skipped.fetch_add(1, std::memory_order_relaxed); }
void State::flash(int count, int column) {
  const u32 want = u32(y0) & 0xffffff, page = u32(y1) & 0xffffff, to = r0 & 0xffffff;
  if ((want & 0x100) && !(want & 0x8000)) {
    if (want & 0x4000) {
      const u32 w = page - WavePages; const bool there = w < u32(amalthea::BloTables) * 64; const int16_t *q = there ? amalthea::biofieldWaves().wave[w >> 6][w & 63] : nullptr;
      for (u32 i = 0; i < 254; ++i) Y[aty(to + i)] = there ? int(q[i]) * 256 : 0; Y[aty(to + 254)] = int(page & 0x3f);
    } else if (want & 0x2000) { for (int i = 0; i < 0x1600; ++i) Y[0x10000 + i] = -1; }
    else { const u32 at = want & 0x800 ? 0x2800 : to; for (int i = 0; i < count; ++i) X[atx(at + u32(i))] = page == FirstPage ? first(*this, column + i) : 0xff; }
  }
  if ((want & 0x800) && (want & 0x1000)) { X[0x2a1a] = int(to); X[6] |= 0x400; }
}
}
namespace amalthea {
namespace {
using biofield::State;
constexpr int Part = 0x936, VoiceList = 0x6d2, FirstVoice = 0xc500, VoiceSize = 0x106;
constexpr int Voices = 16;
void turn(State &S) { S.half ^= 0x20; S.X[biofield::MX] = S.Y[biofield::MY] = 0; f_19d(S); }
void write(State &S, int number, int value) {   // as a parameter message does it
  if (S.X[Part + number] == value) return;
  if ((number == 128 || number == 144) && (S.X[6] & 0x80)) { S.X[biofield::atx(S.X[0x15])] = S.X[0x16]; S.X[6] &= ~0x80; }   // a new effect forgets the one value still on its way (an effect's mix): it arrives first
  char kept[offsetof(State, half)]; std::memcpy(kept, &S, sizeof kept);
  S.m0 = S.m1 = S.m2 = S.m3 = S.m4 = S.m5 = S.m6 = S.m7 = 0xffffff; S.x0 = 0; S.a = int64_t(value << 16) << 32; S.b = int64_t(number) << 32; S.X[0x76c] = 0xc0; f_831(S);
  std::memcpy(static_cast<void *>(&S), kept, sizeof kept);
}
constexpr int Few = 6;
template <int Count> const State &started() {   // the instrument some moments after its switch, its first sound in it: made once
  static const std::unique_ptr<const State> s = [] {
    auto q = std::make_unique<State>(); std::fill(std::begin(q->X), std::end(q->X), 0); std::fill(std::begin(q->Y), std::end(q->Y), 0); biofield::unpack(biofield::BiofieldX, std::size(biofield::BiofieldX), q->X); biofield::unpack(biofield::BiofieldY, std::size(biofield::BiofieldY), q->Y);
    q->voices = Count; biofieldWaves(); f_10b(*q); for (int k = 0; k < 400; ++k) turn(*q);
    for (int o : {4, 20, 36}) write(*q, o, 64);   // the wheel bends through VAULT, note by note
    for (int k : {14, 30, 164, 176, 188, 311}) write(*q, k, 0); return q;
  }(); return *s;
}
const State &switchedOn() { return started<Voices>(); }
struct Key { int key = -1; int note = 60; float bend = 0; bool down = false, held = false, sost = false; uint32_t age = 0; };

struct Biofield final : VaultEngine {
  std::unique_ptr<State> s = std::make_unique<State>(switchedOn()); std::array<float, BiofieldParams> v{};
  std::array<Key, 32> key; uint32_t ages = 0; bool sus = false, port = true; float express = 1, gain = 0, gainTo = 0, every = 0, dcL = 0, dcR = 0; int quietFor = 1 << 20, wheeled = -1, pressed = -1;
  std::array<uint8_t, 1024> wire{}; int head = 0, tail = 0, settle = 0; std::array<float, 16> seen{};
  Biofield() { for (int k = 0; k < BiofieldParams; ++k) v[size_t(k)] = vaultBiofield().param[k].def; whole(); }
  void send(std::initializer_list<int> m) { if (((head - tail) & 1023) > 1000) return; for (int b : m) { wire[size_t(head)] = uint8_t(b); head = (head + 1) & 1023; } }
  // As a cable brings them, one after another: a message a turn. What follows a note's start waits a little more: until the voice has
  // begun, the word that will hold its key's pressure holds the address of its comb filter's memory.
  void feed() {
    State &S = *s; if (settle > 0) --settle; if (tail == head) return; const int kind = wire[size_t(tail)] & 0xf0; if (settle > 0 && kind != 0x90 && kind != 0x80) return;
    for (int n = kind == 0xd0 ? 2 : 3; n > 0 && tail != head; --n) { const int at = S.X[0x3b] & 0xffff; S.X[at] = biofield::sx(int64_t(wire[size_t(tail)]) << 16); S.X[0x3b] = 0x2f80 | ((at + 1) & 0x3f); tail = (tail + 1) & 1023; } if (kind == 0x90) settle = 4;
  }
  int value(int k) const { return biofieldValue(k, v[size_t(k)]); }
  void effect(int unit) {   // the type, its mix, and what its parameters are for that type
    static const uint8_t native[BxTypes] = {0, 1, 2, 3, 4, 5, 6, 8}; const int first = unit ? 144 : 128, k = unit ? BbFx2 : BbFx1, type = value(k);
    std::array<int, 14> to; for (int q = 2; q < 14; ++q) to[size_t(q)] = switchedOn().X[Part + first + q];   // (what this type does not show is as at first, not as the effect before it left it)
    for (int q = 0; q < (unit ? BloFx2 : BloFx1); ++q) if (const auto *p = biofieldFxPart(type, q)) { const float x = v[size_t(k + 2 + q)]; to[size_t(p->offset)] = p->kind == 1 ? std::min(11, int(x * 12)) : p->kind == 2 ? int(x >= .5f) : int(std::lround(x * 127)); }
    const bool other = s->X[Part + first] != native[type], stands = to[2] == 0 && s->X[Part + first + 2] != 0; auto tell = [&](int n, int x) { if (other) s->X[Part + n] = -1; write(*s, n, x); };   // (another type reads the same numbers its own way: all of them again)
    write(*s, first, native[type]); for (int q = 2; q < 14; ++q) tell(first + q, to[size_t(q)]); tell(first + 1, value(k + 1));
    // what the effect before left in the place of its sweep would jam the next one's SAMPLE & HOLD; and a sweep with SPEED at 0 stands: always at the same place
    if (type && type != BxDelay && type != BxReverb && type != BxOverdrive && (other || stands)) { const int at = unit ? 0x530 : 0x4f0; s->Y[at] = switchedOn().Y[at]; }
  }
  void give(int k) {
    switch (k) {
      case BbMono: case BbUnison: write(*s, 58, value(BbMono) | value(BbUnison) << 4); return;
      case BbGlide: write(*s, 53, value(BbGlide) && port); return;
      case BbVolume: gainTo = v[BbVolume] * v[BbVolume] * 16 * express; return;
      default: break;
    }
    if (k >= BbFx1 && k < BbFx2) { effect(0); return; } if (k >= BbFx2 && k < BbVolume) { effect(1); return; }
    const int n = biofieldNative(k); if (n < 0) return; int x = value(k); if (k < BbSync && k % BoCount == BoOctave) x = 16 + 12 * x; if (k < BbSync && k % BoCount == BoSemitone) x += 52; write(*s, n, x);
  }
  void whole() { for (int k = 0; k < BiofieldParams; ++k) give(k); gain = gainTo; }
  void set(int k, float x, bool now) override { if (k < 0 || k >= BiofieldParams) return; const int was = value(k); v[size_t(k)] = x; if (k == BbVolume || value(k) != was || (k >= BbFx1 && k < BbVolume)) give(k); if (now && k == BbVolume) gain = gainTo; }

  void end(Key &e) { const int n = e.note; e = Key{}; for (auto &o : key) if (o.key >= 0 && o.note == n) return; send({0x80, n, 64}); }
  void on(int k, float note, float vel) override {
    if (pressed > 0 && std::none_of(key.begin(), key.end(), [](const Key &o) { return o.key >= 0; })) { pressed = 0; send({0xd0, 0}); }   // (nobody leans on a key any more)
    Key *e = nullptr; for (auto &o : key) if (o.key == k) e = &o; if (e) end(*e); if (!e) for (auto &o : key) if (o.key < 0) { e = &o; break; } if (!e) { e = &key[0]; for (auto &o : key) if (o.age < e->age) e = &o; end(*e); }
    e->key = k; e->note = std::clamp(int(std::lround(note)), 0, 127); e->down = true; e->age = ++ages; quietFor = 0; send({0x90, e->note, std::clamp(int(std::lround(vel * 127)), 1, 127)});
  }
  void off(int k, float) override { for (auto &e : key) if (e.key == k && e.down) { e.down = false; if (sus || e.sost) e.held = true; else end(e); } }
  void sustain(bool b) override { sus = b; if (!b) for (auto &e : key) if (e.held && !e.sost) end(e); }
  void sostenuto(bool b) override { for (auto &e : key) { const bool was = e.sost; e.sost = b && e.down; if (!b && was && e.held && !sus) end(e); } }
  void portamento(bool b) override { port = b; give(BbGlide); }
  void touch(int k, float p) override {   // each note's own (Poly Prs), and the last one leant on for all (Pressure)
    const int x = std::clamp(int(std::lround(p * 127)), 0, 127); if (k >= 0) for (auto &e : key) if (e.key == k) send({0xa0, e.note, x}); if (x != pressed) { pressed = x; send({0xd0, x}); }
  }
  void bend(int k, float semis) override { for (auto &e : key) if (k < 0 || e.key == k) e.bend = semis; const int w = std::clamp(8192 + int(semis * 682), 0, 16383); send({0xe0, w & 127, w >> 7}); every = k < 0 ? semis : every; }
  void slide(int, float x) override { send({0xb0, 2, std::clamp(int(x * 127), 0, 127)}); }   // (BREATH)
  void wheel(float x) override { const int w = std::clamp(int(std::lround(x * 127)), 0, 127); if (w != wheeled) { wheeled = w; send({0xb0, 1, w}); } }
  void expression(float x) override { express = x; give(BbVolume); }
  void letGo() override { sus = false; for (auto &e : key) if (e.key >= 0) end(e); }
  bool few = false;
  void voices(int most) override { few = most < Voices; fresh(); }
  void fresh() { *s = few ? started<Few>() : switchedOn(); head = tail = settle = 0; key.fill(Key{}); sus = false; dcL = dcR = 0; quietFor = 1 << 20; pressed = wheeled = -1; whole(); }
  void mend() {   // its memory was spoiled: the instrument again as after its switch, with the same settings, and the keys that are down
    const auto held = key; const bool was = sus; fresh(); sus = was; key = held; for (auto &e : key) if (e.key >= 0) send({0x90, e.note, 90}); quietFor = 0;
  }
  void quiet() override { fresh(); }
  void clear() override { port = true; express = 1; every = 0; ages = 0; fresh(); }
  bool render(float *l, float *r) override {
    if (quietFor > int(VaultRate * 4) && head == tail) { gain = gainTo; return false; }
    State &S = *s; bool sounding = false;
    for (int i = 0; i < 25 && S.X[VoiceList + i]; ++i) {   // a bend is its key's: every voice sounding that note
      const int at = S.X[VoiceList + i] & 0xffff, slot = (at - FirstVoice) / VoiceSize; if (slot < 0 || slot >= 25) continue; const int n = S.X[at + 9] >> 16 & 127; sounding = true; const Key *k = nullptr; for (auto &e : key) if (e.key >= 0 && e.note == n && (!k || e.age > k->age)) k = &e; if (k) S.lean[slot] = int(k->bend * 65536);
    }
    float most = 0; for (int half = 0; half < 2; ++half) {
      feed(); turn(S); const int *x = S.X + 0x660 + S.X[5];
      for (int i = 0; i < 16; ++i) {
        gain += (gainTo - gain) * .004f; float a = float(x[2 * i + 1]) * (1 / 8388608.f), b = float(x[2 * i]) * (1 / 8388608.f); dcL += (a - dcL) * .0004f; dcR += (b - dcR) * .0004f; a -= dcL; b -= dcR; l[half * 16 + i] = a * gain; r[half * 16 + i] = b * gain; most = std::max({most, std::fabs(a), std::fabs(b)});
      }
    }
    if (S.lost) { mend(); std::fill(l, l + VaultBlock, 0.f); std::fill(r, r + VaultBlock, 0.f); return true; }
    if (sounding || most > 3e-5f) quietFor = 0; else quietFor += VaultBlock; return true;
  }
  void view(VaultState::View &q) const override {
    q.voice.fill(0); q.note.fill(-1); const State &S = *s; for (int i = 0, n = 0; i < 25 && n < 16 && S.X[VoiceList + i]; ++i) { const int at = S.X[VoiceList + i] & 0xffff; q.voice[size_t(n)] = std::max(.06f, std::clamp(float(S.X[at + 0x3f]) / 8388608.f, 0.f, 1.f)); q.note[size_t(n++)] = int8_t(S.X[at + 9] >> 16 & 127); }
  }
};
} // namespace
unsigned biofieldSkipped() { return biofield::skipped.load(std::memory_order_relaxed); }
std::unique_ptr<VaultEngine> vaultBiofieldEngine() { return std::make_unique<Biofield>(); }
} // namespace amalthea
