// SPDX-License-Identifier: GPL-3.0-or-later
// The FS1R played by VAULT: its engine (vault_fs1r_core.hpp) sixteen frames at a time at 48 kHz, and the way from there to 44100. What is
// VAULT's: a bend for every note, pressure and slide a note's own, the pedals, the output's level.
#include "vault_fs1r.hpp"
#include "vault_fs1r_core.hpp"
#include <cstdlib>
#include <memory>
#include <vector>
extern "C" const uint8_t amalthea_fs1r_sequences[], amalthea_fs1r_sequences_end[];   // assets/fs1r/sequences.bin
namespace amalthea {
namespace {
constexpr int Sequences = 90;
#ifdef __APPLE__
#define SEQUENCES_AT ".const_data\n"
#define SEQUENCES_NAME "_amalthea_fs1r_sequences"
#define SEQUENCES_AFTER ".text\n"
#else
#define SEQUENCES_AT ".pushsection .rodata\n"
#define SEQUENCES_NAME "amalthea_fs1r_sequences"
#define SEQUENCES_AFTER ".popsection\n"
#endif
__asm__(SEQUENCES_AT ".globl " SEQUENCES_NAME "\n.globl " SEQUENCES_NAME "_end\n.balign 16\n" SEQUENCES_NAME ":\n.incbin \"" FS1R_SEQUENCES "\"\n" SEQUENCES_NAME "_end:\n" SEQUENCES_AFTER);
struct Pack { std::vector<uint8_t> all; std::array<FsSequenceData, Sequences> seq; };
std::shared_ptr<const Pack> readPack() {   // "FS1RSEQ1", ninety lengths in frames (16 bits), the sequences one after another
  auto k = std::make_shared<Pack>(); k->all.assign(amalthea_fs1r_sequences, amalthea_fs1r_sequences_end); const auto &d = k->all; size_t at = 8 + Sequences * 2; if (d.size() < at || std::memcmp(d.data(), "FS1RSEQ1", 8)) return nullptr;
  for (int i = 0; i < Sequences; ++i) { const int n = d[size_t(8 + 2 * i)] | d[size_t(9 + 2 * i)] << 8; if (n < 1 || n > 512 || at + size_t(32 + n * 50) > d.size()) return nullptr; k->seq[size_t(i)] = {d.data() + at, n}; at += size_t(32 + n * 50); } return at == d.size() ? k : nullptr;
}
std::shared_ptr<const Pack> pack() { static const std::shared_ptr<const Pack> k = readPack(); return k; }
// ---- 48000 to 44100: 147 new samples for every 160
constexpr int Up = 147, Down = 160, Taps = 32, Frames = fs1r::Block;
struct Bridge {
  std::vector<float> h = std::vector<float>(size_t(Up) * Taps);
  Bridge() { for (int p = 0; p < Up; ++p) { double sum = 0; for (int k = 0; k < Taps; ++k) { const double x = k - Taps / 2 + 1 - double(p) / Up, w = x / (Taps / 2.), c = .88, s = std::fabs(x) < 1e-9 ? c : std::sin(M_PI * c * x) / (M_PI * x); const double win = std::fabs(w) >= 1 ? 0 : .42 + .5 * std::cos(M_PI * w) + .08 * std::cos(2 * M_PI * w); h[size_t(p * Taps + k)] = float(s * win); sum += s * win; } for (int k = 0; k < Taps; ++k) h[size_t(p * Taps + k)] /= float(sum); } }
};
const Bridge &bridge() { static const Bridge b; return b; }

struct Fs1r final : VaultEngine {
  using Synth = fs1r::Synth<fs1r::Fast>;
  std::shared_ptr<const Pack> from; Synth s; std::array<float, VaultParamsMax> v{}; const VaultMachine &m = vaultFs1r(); const int volume = fs1rAt(FsPlay, FpVolume), which = fs1rAt(FsSequence, FqWhich), scratch = fs1rAt(FsSequence, FqScratch);
  FsMemory memory; float express = 1, gain = 0, gainTo = 0, dcL = 0, dcR = 0; bool sus = false; int quietFor = 1 << 20;
  std::array<float, Taps + Frames + fs1r::Pad> wl{}, wr{}; int have = Taps, used = 0, phase = 0;
  Fs1r() { bridge(); memory = fs1rStart(); for (int k = 0; k < m.params; ++k) v[size_t(k)] = m.param[k].def; clear(); }
  float level() const { const float x = v[size_t(volume)]; return x * x * 3.6f * express; }
  void whole() { std::memcpy(s.V.raw, memory.voice, 608); std::memcpy(s.part, memory.part, 52); std::memcpy(s.common, memory.common, 80); s.changed(); }
  void sequence() {   // another one under the hand: from its beginning
    const int n = fs1rWhole(which, v[size_t(which)]) - 1; if (n < 0 || !from) { s.fseqValid = false; s.fseqRun = false; } else { const auto &q = from->seq[size_t(std::min(n, Sequences - 1))]; s.fseq = fs1r::Fseq(q.head, q.frames); s.fseqValid = true; s.fseqKeys(); if (s.fseqHeld) s.fseqStart(100); } s.changed();
  }
  void set(int k, float x, bool now) override {
    if (k < 0 || k >= m.params) return; const int was = fs1rWhole(k, v[size_t(k)]); v[size_t(k)] = x; if (k == volume) { gainTo = level(); if (now) gain = gainTo; return; } const int to = fs1rWhole(k, x); if (to == was) return;
    if (k == which) { sequence(); return; } if (k == scratch) { s.scratch = to; return; } if (fs1rWrite(memory, k, to)) whole();
  }
  Synth::Chan *of(int key) { Synth::Chan *c = nullptr; for (auto &x : s.ch) if (x.active && x.key == key && (!c || x.age > c->age)) c = &x; return c; }
  void forget(int key) { int n = 0; for (int i = 0; i < s.nheld; ++i) if (s.held[i].key != key) s.held[n++] = s.held[i]; s.nheld = n; }   // (a key begun twice is one key: MONO would hold it for good)
  void on(int key, float note, float vel) override { if (Synth::Chan *c = of(key); c && c->held) s.noteOff(key, false); forget(key); const int n = std::clamp(int(std::lround(note)), 0, 127); quietFor = 0; s.noteOn(key, n, std::clamp(int(std::lround(vel * 127)), 1, 127), note - float(n)); }
  void off(int key, float) override { s.noteOff(key, sus); }
  void sustain(bool b) override { sus = b; if (!b) for (auto &c : s.ch) if (c.active && c.sustained && !c.sost) s.release(c); }
  void sostenuto(bool b) override { for (auto &c : s.ch) if (c.active) { const bool was = c.sost; c.sost = b && c.held; if (was && !c.sost && c.sustained && !sus) s.release(c); } }
  void portamento(bool b) override { s.pedal = b; }
  void touch(int key, float p) override { const int x = std::clamp(int(std::lround(p * 127)), 0, 127); if (key < 0) { s.src[7] = x; for (auto &c : s.ch) c.touch = 0; } else if (auto *c = of(key)) c->touch = x; }
  void slide(int key, float p) override { const int x = std::clamp(int(std::lround(p * 127)), 0, 127); if (key < 0) s.src[12] = x; else if (auto *c = of(key)) c->slide = x; }
  void wheel(float x) override { s.src[12] = std::clamp(int(std::lround(x * 127)), 0, 127); }
  void bend(int key, float semis) override { for (auto &c : s.ch) if (c.active && (key < 0 || c.key == key) && c.bend != semis) { c.bend = semis; s.refreshRegs(c); } }
  void expression(float x) override { express = x; gainTo = level(); }
  void letGo() override { sus = false; s.nheld = 0; for (auto &c : s.ch) if (c.active && (c.held || c.sustained)) { c.held = c.sost = false; s.release(c); } }
  void quiet() override { s.quiet(); sus = false; dcL = dcR = 0; quietFor = 1 << 20; wl.fill(0); wr.fill(0); have = Taps; used = phase = 0; gain = gainTo = level(); }
  void voices(int n) override { quiet(); s.most = n < 16 ? 8 : 16; }
  void clear() override {   // as just switched on, and every one of them alike
    if (!from) from = pack(); const int most = s.most; s = Synth(); s.most = most; express = 1; for (int k = 0; k < m.params; ++k) fs1rWrite(memory, k, fs1rWhole(k, v[size_t(k)])); s.scratch = fs1rWhole(scratch, v[size_t(scratch)]); whole(); sequence(); s.wake(); quiet();
  }
  bool more() {   // sixteen frames more, behind those still to be used
    std::memmove(wl.data(), wl.data() + have - Taps, sizeof(float) * Taps); std::memmove(wr.data(), wr.data() + have - Taps, sizeof(float) * Taps); have = Taps; std::fill(wl.begin() + have, wl.end(), 0.f); std::fill(wr.begin() + have, wr.end(), 0.f);
    const bool any = s.render(wl.data() + have, wr.data() + have, Frames); have += Frames; return any;
  }
  bool render(float *l, float *r) override {
    if (quietFor > 512) { gain = gainTo; return false; }
    const float *const h = bridge().h.data(); bool going = false; const float slew = 1.f - std::exp(-1.f / (.005f * VaultRate));
    for (int i = 0; i < VaultBlock; ++i) {
      while (used + Taps > have) { const int behind = Taps - (have - used); going |= more(); used = behind; }
      const float *t = h + phase * Taps, *x = wl.data() + used, *y = wr.data() + used; fs1r::F4 a = fs1r::all(0), b = a; for (int k = 0; k < Taps; k += 4) { const auto q = fs1r::get(t + k); a += q * fs1r::get(x + k); b += q * fs1r::get(y + k); } float p = a[0] + a[1] + a[2] + a[3], q = b[0] + b[1] + b[2] + b[3]; phase += Down; while (phase >= Up) { phase -= Up; ++used; }
      gain += (gainTo - gain) * slew; dcL += (p - dcL) * .0006f; dcR += (q - dcR) * .0006f; l[i] = (p - dcL) * gain; r[i] = (q - dcR) * gain;
    }
    if (going || std::fabs(dcL) + std::fabs(dcR) > 1e-5f) quietFor = 0; else quietFor += VaultBlock; return true;
  }
  void view(VaultState::View &q) const override { q.voice.fill(0); q.note.fill(-1); int n = 0; for (auto &c : s.ch) if (c.active && n < 16) { q.voice[size_t(n)] = std::max(.06f, std::clamp(float(1 + c.loud / 50), 0.f, 1.f)); q.note[size_t(n++)] = int8_t(c.note); } }
};
} // namespace
float fs1rRise(const float *v) {   // how long a note takes to be there, by playing one: up to 4 s of it
  static fs1r::Synth<fs1r::Fast> s; s = fs1r::Synth<fs1r::Fast>(); FsMemory m = fs1rStart(); const auto &t = vaultFs1r(); for (int k = 0; k < t.params; ++k) fs1rWrite(m, k, fs1rWhole(k, v[k])); std::memcpy(s.V.raw, m.voice, 608); std::memcpy(s.part, m.part, 52); std::memcpy(s.common, m.common, 80);
  const int q = fs1rWhole(fs1rAt(FsSequence, FqWhich), v[fs1rAt(FsSequence, FqWhich)]); if (const auto d = fs1rSequence(q - 1); d.head) { s.fseq = fs1r::Fseq(d.head, d.frames); s.fseqValid = true; } s.changed(); s.noteOn(1, 60, 100);
  constexpr int Steps = 80; std::array<float, Steps> loud{}; float most = 0, l[Frames + fs1r::Pad], r[Frames + fs1r::Pad]; for (float &x : loud) { double sum = 0; for (int b = 0; b < 150; ++b) { std::fill(std::begin(l), std::end(l), 0.f); std::fill(std::begin(r), std::end(r), 0.f); s.render(l, r, Frames); for (int i = 0; i < Frames; ++i) sum += l[i] * l[i] + r[i] * r[i]; } x = float(std::sqrt(sum)); most = std::max(most, x); }
  for (int i = 0; i < Steps; ++i) if (loud[size_t(i)] >= most * .55f) return i < 2 ? 0 : float(i + 1) * .05f; return 0;
}
bool fs1rThere() { return pack() != nullptr; }
FsSequenceData fs1rSequence(int n) { static std::shared_ptr<const Pack> k; if (!k) k = pack(); return k && n >= 0 && n < Sequences ? k->seq[size_t(n)] : FsSequenceData{}; }
std::unique_ptr<VaultEngine> vaultFs1rEngine() { return std::make_unique<Fs1r>(); }
} // namespace amalthea
