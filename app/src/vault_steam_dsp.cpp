// SPDX-License-Identifier: GPL-3.0-or-later
// STEAMPIPE between VAULT and its sound (steam_synth.cpp).
#include "vault_steam.hpp"
#include <algorithm>
#include <cmath>
namespace amalthea {
namespace {
struct Steam final : VaultEngine {
  SteamSynth s;
  void set(int k, float v, bool now) override { s.set(k, v, now); }
  void on(int key, float note, float velocity) override { s.on(key, note, velocity); }
  void off(int key, float) override { s.off(key); }
  void touch(int key, float p) override { s.touch(key, p); }
  void bend(int key, float semis) override { s.bend(key, semis); }
  void slide(int key, float v) override { s.slide(key, v); }
  void wheel(float v) override { s.wheel(v); }
  void expression(float v) override { s.expression(v); }
  void sustain(bool b) override { s.sustain(b); }
  void portamento(bool) override {}   // (it has none)
  void sostenuto(bool b) override { s.sostenuto(b); }
  void quiet() override { s.quiet(); }
  void letGo() override { s.letGo(); }
  void clear() override { s.clear(); }
  void beat(double, float bpm) override { s.tempo(std::clamp(bpm, 20.f, 400.f)); }
  void voices(int most) override { s.most(most); }
  bool render(float *l, float *r) override { return s.render(l, r, VaultBlock); }
  void view(VaultState::View &q) const override {   // its voices; the breath, the oscillators; what is in the pipe
    q.voice.fill(0); q.note.fill(-1); float all = 0; for (int k = 0; k < SteamVoices; ++k) if (const int n = s.noteOf(k); n >= 0) { const float l = std::min(1.f, s.loud(k)); q.voice[size_t(k)] = std::max(.03f, l); q.note[size_t(k)] = int8_t(std::clamp(n, 0, 127)); all = std::max(all, l); }
    q.voice[8] = all; q.voice[9] = std::clamp(s.breath(), 0.f, 1.f); for (int k = 0; k < SteamLfos; ++k) q.voice[size_t(10 + k)] = .5f + .5f * s.moving(k); s.shape(q.form.data(), int(q.form.size())); q.bend = 0; q.touch = s.touched();
  }
};
} // namespace
std::unique_ptr<VaultEngine> vaultSteamEngine() { return std::make_unique<Steam>(); }
} // namespace amalthea
