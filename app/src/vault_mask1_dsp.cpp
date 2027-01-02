// SPDX-License-Identifier: GPL-3.0-or-later
// MASK1 in VAULT (vault_mask1.hpp, docs/MASK1.md): which voice a key gets, the pedals, and the way from its own 38,010 frames a second to ours.
#include "vault_mask1.hpp"
#include <array>
#include <mutex>
namespace amalthea {
namespace {
constexpr int Taps = 24, Phases = 128, Kept = 256;
struct Ways { float k[Phases + 1][Taps]; };   // a windowed sinc between its frames and ours
const Ways &ways() {
  static const Ways w = [] {
    Ways q; const double pi = 3.14159265358979, cut = .93; const auto bessel = [](double x) { double s = 1, t = 1; for (int n = 1; n < 24; ++n) { t *= x / (2 * n) * (x / (2 * n)); s += t; } return s; };
    for (int p = 0; p <= Phases; ++p) { double sum = 0; for (int i = 0; i < Taps; ++i) { const double x = i - (Taps / 2 - 1) - double(p) / Phases, u = x / (Taps / 2); const double s = std::fabs(x) < 1e-9 ? cut : std::sin(pi * cut * x) / (pi * x), h = std::fabs(u) >= 1 ? 0 : bessel(7 * std::sqrt(1 - u * u)) / bessel(7); q.k[p][i] = float(s * h); sum += s * h; } for (float &x : q.k[p]) x = float(x / sum); }
    return q;
  }(); return w;
}
struct Mask1 final : VaultEngine {
  struct Held { int key = -1; bool down = false, pedal = false, sost = false; uint32_t age = 0; };
  std::array<float, Mask1Params> v{}; Mask1Core core; const Ways &way = ways(); std::array<Held, M1Voices> held; std::array<std::array<float, Kept>, 2> own{}; std::array<float, 2> mean{}; uint32_t written = 0; double at = 0; uint32_t ages = 0; int cap = M1Voices, calm = 99; float gain = 0, express = 1; bool dirty = true, sus = false;
  Mask1() { for (int k = 0; k < Mask1Params; ++k) v[size_t(k)] = vaultMask1().param[k].def; }
  void set(int k, float x, bool) override { if (k < 0 || k >= Mask1Params || v[size_t(k)] == x) return; v[size_t(k)] = x; if (k != MkVolume && k != MkVoices) dirty = true; }
  void read() { dirty = false; M1Patch p; mkPatch(v.data(), p); core.patch(p); }
  void settle() override { read(); }
  void voices(int n) override { cap = std::clamp(n, 1, M1Voices); }
  // ---- keys
  void on(int key, float note, float velocity) override {
    if (dirty) read(); for (int k = 0; k < M1Voices; ++k) if (held[size_t(k)].key == key && held[size_t(k)].down) lift(k);
    const int want = std::min(cap, mkNative(MkVoices, v[MkVoices])); int used = 0; for (int k = 0; k < M1Voices; ++k) used += core.sounds(k); int is = -1; if (used < want) for (int k = 0; k < M1Voices && is < 0; ++k) if (!core.sounds(k)) is = k;
    if (is < 0) { float least = 1e9f; for (int k = 0; k < M1Voices; ++k) if (core.sounds(k)) { const float x = core.loud(k) + (core.down(k) ? 10 - 1e-6f * float(ages - held[size_t(k)].age) : 0); if (x < least) { least = x; is = k; } } }   // (the quietest let go, as it does; else the oldest)
    if (is < 0) return; const int n = int(std::lround(note)); core.bend(is, 1); core.touch(is, 0); core.on(is, std::clamp(n, 0, 127), velocity, (note - float(n)) * 100); held[size_t(is)] = {key, true, false, false, ++ages}; calm = 0;
  }
  void lift(int k) { auto &h = held[size_t(k)]; h.down = h.pedal = false; core.off(k); }
  void off(int key, float) override { for (int k = 0; k < M1Voices; ++k) { auto &h = held[size_t(k)]; if (h.key == key && h.down && !h.pedal) { if (sus || h.sost) h.pedal = true; else lift(k); } } }
  void sustain(bool b) override { sus = b; if (!b) for (int k = 0; k < M1Voices; ++k) if (held[size_t(k)].pedal && !held[size_t(k)].sost) lift(k); }
  void sostenuto(bool b) override { for (int k = 0; k < M1Voices; ++k) { auto &h = held[size_t(k)]; const bool was = h.sost; h.sost = b && h.down && !h.pedal; if (!b && was && h.pedal && !sus) lift(k); } }
  void portamento(bool) override {}   // (it never glides here)
  void touch(int key, float p) override { for (int k = 0; k < M1Voices; ++k) if (key < 0 || held[size_t(k)].key == key) core.touch(k, p); }
  void bend(int key, float s) override { const float r = std::exp2(s / 12); for (int k = 0; k < M1Voices; ++k) if (key < 0 || held[size_t(k)].key == key) core.bend(k, r); }
  void wheel(float x) override { core.wheel(x); }
  void expression(float x) override { express = x; }
  void letGo() override { sus = false; for (int k = 0; k < M1Voices; ++k) { held[size_t(k)].sost = false; if (held[size_t(k)].down) lift(k); } }
  void quiet() override { for (int k = 0; k < M1Voices; ++k) { core.stop(k); held[size_t(k)] = {}; } for (auto &o : own) o.fill(0); sus = false; }
  void clear() override { quiet(); core.clear(); read(); ages = 0; express = 1; mean = {}; written = 0; at = 0; calm = 99; gain = 0; }
  // ---- sound
  void more() {
    float l[M1Block], r[M1Block]; core.render(l, r); float most = 0; for (int i = 0; i < M1Block; ++i) { const float a = std::isfinite(l[i]) ? std::clamp(l[i], -4.f, 4.f) : 0, b = std::isfinite(r[i]) ? std::clamp(r[i], -4.f, 4.f) : 0; most = std::max(most, std::fabs(a - own[0][(written + uint32_t(i) - 1) & (Kept - 1)]) + std::fabs(b - own[1][(written + uint32_t(i) - 1) & (Kept - 1)])); own[0][(written + uint32_t(i)) & (Kept - 1)] = a; own[1][(written + uint32_t(i)) & (Kept - 1)] = b; }
    written += M1Block; bool any = false; for (int k = 0; k < M1Voices; ++k) any |= core.sounds(k); calm = any || most > 2e-6f ? 0 : calm + 1;
  }
  bool render(float *l, float *r) override {
    if (dirty) read(); const float x = v[MkVolume], to = x * x * 24.f * express * 20 / float(std::max(1, mkNative(MkDrive, v[MkDrive]))), by = (to - gain) / VaultBlock;
    if (calm > 24) { std::fill(l, l + VaultBlock, 0.f); std::fill(r, r + VaultBlock, 0.f); gain = to; return false; }
    constexpr double step = M1Rate / double(VaultRate);
    for (int i = 0; i < VaultBlock; ++i) {
      while (at + Taps > double(written)) more(); const uint32_t n = uint32_t(at); const float f = float(at - double(n)) * Phases; const int p = int(f); const float u = f - float(p); const float *a = way.k[p], *b = way.k[p + 1]; float s[2] = {};
      for (int t = 0; t < Taps; ++t) { const float k = a[t] + (b[t] - a[t]) * u; const size_t q = (n + uint32_t(t)) & (Kept - 1); s[0] += own[0][q] * k; s[1] += own[1][q] * k; }
      gain += by; for (size_t e = 0; e < 2; ++e) { mean[e] += (s[e] - mean[e]) * .0006f; s[e] -= mean[e]; } l[i] = s[0] * gain; r[i] = s[1] * gain; at += step;   // (what stands still is no sound: 4 Hz)
    }
    if (at > 1048576) { at -= 1048576 - 1048576 % Kept; written -= 1048576 - 1048576 % Kept; } gain = to; return true;
  }
  // voices in the first eight; of the newest note: its masks as they are, both LFOs, its four envelopes
  void view(VaultState::View &w) const override {
    w.voice.fill(0); w.note.fill(-1); int n = 0, is = -1; for (int k = 0; k < M1Voices; ++k) if (core.sounds(k)) { if (n < 8) { w.voice[size_t(n)] = std::min(1.f, core.loud(k)); w.note[size_t(n++)] = int8_t(core.noteOf(k)); } if (is < 0 || held[size_t(k)].age > held[size_t(is)].age) is = k; }
    w.voice[8] = is < 0 ? -1.f : float(core.maskNow(is, 0)); w.voice[9] = is < 0 ? -1.f : float(core.maskNow(is, 1)); w.voice[10] = core.lfo(0); w.voice[11] = core.lfo(1); for (int k = 0; k < 4; ++k) w.voice[size_t(12 + k)] = is < 0 ? 0.f : core.envelope(is, k);
  }
};
} // namespace
std::unique_ptr<VaultEngine> vaultMask1Engine() { return std::make_unique<Mask1>(); }
} // namespace amalthea
