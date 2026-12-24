// SPDX-License-Identifier: GPL-3.0-or-later
// The K5000 played by VAULT: its engine (vault_k5000_core.hpp) as it stands, at the instrument's own 44.1 kHz. What is VAULT's: a bend for
// every note, the pedals, a sounding note that follows the hand where the instrument would wait for the next one, the output's level.
#include "vault_k5000.hpp"
#include "vault_k5000_core.hpp"
namespace amalthea {
namespace {
float levelOf(int volume, int patch) { const int step = volume < 4 ? 1 : volume < 31 ? 2 * (volume - 4) + 2 : 54 + (volume - 30) * 17 / 24; return std::exp2(float(step) * (patch < 32 ? .08f + .0196f * float(patch - 1) : .686f + .0033f * float(patch - 32)) / 8); }   // steps of 0.75 dB as the program has them for each, less by the patch's own volume
float panOf(int pan) {   // and where it puts a pan
  static constexpr uint8_t At[] = {0, 3, 6, 9, 12, 15, 19, 23, 28, 32, 37, 42, 50, 57, 65, 72, 80, 89, 98, 107, 116, 125, 134, 143, 152, 161, 170, 178, 186, 193, 201, 208, 216, 220, 225, 229, 234, 238, 242, 245, 248, 251, 254}; const float x = float(std::clamp(pan, 1, 127) - 1) / 3; const int k = std::min(int(x), 41); return float(At[k]) + float(At[k + 1] - At[k]) * (x - float(k));
}
struct Hand {   // the controls as the engine has them
  K5Memory m = k5Start(); std::array<float, VaultParamsMax> v{}; const VaultMachine &t = vaultK5000(); uint32_t stale = 63; std::array<int, 12> knobs{}; uint32_t turned = 0;
  static int part(int section) { return section == KsPlay ? -1 : (section - KsSource) / KsEach; }
  void take(int k) {
    const int x = k5Whole(k, v[size_t(k)]), sec = t.param[k].section; if (k5Write(m, k, x)) stale |= sec == KsPlay ? 63u : 1u << part(sec); else if (sec == KsPlay && k != k5At(KsPlay, KpVolume)) { static constexpr int Which[] = {k5000::KnCutoff, k5000::KnResonance, k5000::KnAttack, k5000::KnDecay, k5000::KnRelease, k5000::KnVelocity, k5000::KnLow, k5000::KnHigh, k5000::KnEvenOdd, k5000::KnBias, k5000::KnDepth, k5000::KnSpeed}; const int q = Which[k - k5At(KsPlay, KpCutoff)]; knobs[size_t(q)] = x; turned |= 1u << q; }
  }
  void all() { for (int k = 0; k < t.params; ++k) take(k); stale = 63; }
  void live(k5000::Synth &s, int i) const {
    const uint8_t *w = m.work + 82 + 86 * i, *p = m.par[i]; auto &a = s.chips.live[size_t(i)]; a.cut = 2.f * float(w[45]); a.level = levelOf(w[4], m.work[48]); a.pan = panOf(w[27]); a.tune = float(w[30]) + float(w[31]) * 50 / 6400; a.bias = float(p[19]); a.depth = k5000::curves().swing[size_t(std::clamp(128 + 2 * (int(p[21]) - 64), 0, 255))];
    const int8_t *z = m.trim[i]; bool any = false; for (int h = 0; h < k5000::Harmonics; ++h) { int by = z[k5ZoneOf(h + 1)]; const int eo = z[7]; if ((h + 1) % 2 ? eo < 0 : eo > 0) by -= std::abs(eo); any |= by != 0; s.chips.zone[size_t(i)][size_t(h)] = std::exp2(float(by) / 8); } s.chips.zoned[size_t(i)] = any; for (auto &x : s.chips.v) if (x.on && x.source == i) x.still = false;
  }
  void put(k5000::Synth &s) {
    if (stale) { k5Work(m, s.work.data()); for (int i = 0; i < KSources; ++i) if (stale >> i & 1) { k5Kit(m, i, s.kit[size_t(i)].data()); live(s, i); } s.apply(stale); stale = 0; }
    if (turned) { for (int k = 0; k < 12; ++k) if (turned >> k & 1) s.knob(k, knobs[size_t(k)]); turned = 0; }
  }
};
struct K5000 final : VaultEngine {
  k5000::Synth s; Hand h; const int volume = k5At(KsPlay, KpVolume), patch = k5At(KsPlay, KpLevel), porta = k5At(KsPlay, KpPorta); float express = 1, gain = 0, gainTo = 0; bool sus = false, pedal = false; int quietFor = 1 << 20;
  struct Held { int key = -1; bool down = false, sost = false; }; std::array<Held, 128> held{};   // by the note the program was given
  K5000() { for (int k = 0; k < h.t.params; ++k) h.v[size_t(k)] = h.t.param[k].def; clear(); }
  float level() const { const float x = h.v[size_t(volume)]; return x * x * 3.6f * std::exp2(float(h.m.work[50] - 64) / 8) * express; }
  void set(int k, float x, bool now) override {
    if (k < 0 || k >= h.t.params) return; const int was = k5Whole(k, h.v[size_t(k)]); h.v[size_t(k)] = x; if (k == volume) { gainTo = level(); if (now) gain = gainTo; return; } if (k5Whole(k, x) == was) return; h.take(k); if (k == patch) { gainTo = level(); if (now) gain = gainTo; } if (k == porta && pedal) h.m.work[60] |= 1;
  }
  void flush() { h.put(s); }
  int of(int key) const { for (int n = 0; n < 128; ++n) if (held[size_t(n)].key == key) return n; return -1; }
  void up(int n) { auto &x = held[size_t(n)]; if (x.key < 0) return; s.note(n, 0, x.key); x = {}; }
  void on(int key, float note, float vel) override {
    flush(); const int n = std::clamp(int(std::lround(note)), 0, 127); if (const int was = of(key); was >= 0) up(was); up(n); quietFor = 0; held[size_t(n)] = {key, true, false}; s.note(n, std::clamp(int(std::lround(vel * 127)), 1, 127), key, note - float(n));
  }
  void off(int key, float) override { const int n = of(key); if (n < 0) return; auto &x = held[size_t(n)]; x.down = false; if (!sus && !x.sost) up(n); }
  void loose() { for (int n = 0; n < 128; ++n) { auto &x = held[size_t(n)]; if (x.key >= 0 && !x.down && !sus && !x.sost) up(n); } }
  void sustain(bool b) override { sus = b; if (!b) loose(); }
  void sostenuto(bool b) override { for (auto &x : held) x.sost = b && x.key >= 0 && (x.down || x.sost); if (!b) loose(); }
  void portamento(bool b) override { if (b == pedal) return; pedal = b; const uint8_t was = h.m.work[60]; h.take(porta); if (b) h.m.work[60] |= 1; if (h.m.work[60] == was && !h.stale) return; h.stale = 63; }
  void touch(int, float p) override { const int x = std::clamp(int(std::lround(p * 127)), 0, 127); if (x != s.pressAt) s.pressure(x); }   // (the instrument has pressure for all its keys together)
  void slide(int, float p) override { wheel(p); }
  void wheel(float p) override { const int x = std::clamp(int(std::lround(p * 127)), 0, 127); if (x != s.wheelAt) s.wheel(x); }
  void bend(int key, float semis) override { for (auto &x : s.chips.v) if (x.on && (key < 0 || x.key == key)) x.bend = semis; for (int n = 0; n < 128; ++n) if (held[size_t(n)].key >= 0 && (key < 0 || held[size_t(n)].key == key)) s.chips.bendOf[size_t(n)] = semis; }
  void expression(float x) override { express = x; gainTo = level(); }
  void letGo() override { sus = false; for (int n = 0; n < 128; ++n) up(n); }
  void quiet() override { letGo(); for (int i = 0; i < k5000::Voices; ++i) if (s.chips.v[size_t(i)].on) { s.chips.trigger(0, 0x80 | i); s.chips.v[size_t(i)].on = false; } s.chips.tailL = s.chips.tailR = 0; s.waits = 0; quietFor = 1 << 20; gain = gainTo = level(); }
  void voices(int n) override { quiet(); s.most = n < 16 ? 16 : k5000::Voices; }
  void clear() override { s.wake(); held = {}; express = 1; sus = pedal = false; h.m = k5Start(); h.all(); flush(); quietFor = 1 << 20; gain = gainTo = level(); }
  bool render(float *l, float *r) override {
    if (h.stale | h.turned) flush(); if (quietFor > 512) { gain = gainTo; return false; }
    std::fill(l, l + VaultBlock, 0.f); std::fill(r, r + VaultBlock, 0.f); const bool any = s.render(l, r, VaultBlock); const float slew = 1.f - std::exp(-1.f / (.005f * VaultRate)); for (int i = 0; i < VaultBlock; ++i) { gain += (gainTo - gain) * slew; l[i] *= gain; r[i] *= gain; } quietFor = any ? 0 : quietFor + VaultBlock; return true;
  }
  void view(VaultState::View &q) const override { q.voice.fill(0); q.note.fill(-1); size_t n = 0; for (auto &x : s.chips.v) if (x.on && n < q.voice.size()) { q.voice[n] = std::max(.06f, std::clamp(float(1 + std::log10(1e-6f + x.loud * 4) / 2.5f), 0.f, 1.f)); q.note[n++] = int8_t(std::clamp(x.key & 127, 0, 127)); } }
};
} // namespace
float k5Rise(const float *v) {   // how long a note takes to be there, by playing one: up to 4 s of it
  static k5000::Synth s; s.wake(); Hand h; std::copy(v, v + h.t.params, h.v.begin()); h.all(); h.put(s); s.note(60, 100, 60); constexpr int Steps = 80; std::array<float, Steps> loud{}; float most = 0, l[245], r[245];
  for (float &x : loud) { double sum = 0; for (int b = 0; b < 9; ++b) { std::fill(std::begin(l), std::end(l), 0.f); std::fill(std::begin(r), std::end(r), 0.f); s.render(l, r, 245); for (int i = 0; i < 245; ++i) sum += l[i] * l[i] + r[i] * r[i]; } x = float(std::sqrt(sum)); most = std::max(most, x); }
  for (int i = 0; i < Steps; ++i) if (loud[size_t(i)] >= most * .55f) return i < 2 ? 0 : float(i + 1) * .05f; return 0;
}
std::unique_ptr<VaultEngine> vaultK5000Engine() { return std::make_unique<K5000>(); }
} // namespace amalthea
