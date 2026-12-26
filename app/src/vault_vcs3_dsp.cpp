// SPDX-License-Identifier: GPL-3.0-or-later
// The VCS3's sound (docs/VCS3.md). Our own code, part by part after EMS's service manual, its owner's manual and Graham Hinton's drawings.
//
// All of it is volts, and runs at twice the sample rate. The matrix is what it is on the instrument, resistors with nothing between: each output has
// a resistance of its own, each pin 2.7K or 68K, each input 10K to ground. So a second pin in a column takes something from the first, a second pin in a
// row loads its source, and what meets in one column leaks a little into others. The network is solved whole when a pin or a level moves; from then
// on a column is a sum over the outputs that reach it. A loop closes one sample late, at 88.2 kHz.
#include "vault_vcs3.hpp"
#include "vault_parts.hpp"
#include <array>
#include <cmath>
#include <vector>
namespace amalthea {
using namespace vault_parts;
namespace {
constexpr int N = VaultBlock;
constexpr float Sr = VaultRate, Fs = Sr * 2, T = 1 / Fs, Dt = 1 / VaultControlRate, Pi = 3.14159265f;
constexpr float InputOhms = 10e3f, Whole = (InputOhms + 2.7e3f + 300) / InputOhms;   // a source with one pin, alone, reads as what it gives
constexpr float Drive = .128f / .052f;                                               // the filter's door: 8.2K over 1.2K, then a pair of 2 x 26 mV
constexpr float LadderHz = 2 * Pi / .97335f;                                         // where four capacitors of a diode ladder, six diodes at its top, turn half a circle
constexpr float Diodes = 1.836f;                                                     // a diode's voltage over a transistor's
constexpr float FilterVolts = .5f, MakeUp = .55f, Agc = .15f;                         // its amplifier: more of it as RESPONSE takes from what passes, 1.5 V peak to peak when it oscillates
constexpr float FilterRoom = 2.2f, ShaperRoom = 2.4f;                                  // volts to which its amplifier and the shaper go: not measured, set by ear of others (docs/VCS3.md): neither stays clean when driven
constexpr float Crosstalk = 300 * 50e-12f * Fs;                                      // 50 pF from a row to the next

inline float sine_(float t) { const float q = t * t; return t * (1.5707963f - q * (.6459641f - q * (.0796926f - q * .0046817f))); }   // of a quarter turn
struct Osc {
  float p = 0, a = 0, b = 0; Edge ea, eb; float walk = 0, off = 0;
  void clear(float at) { p = at; ea = eb = Edge{}; a = b = walk = 0; }
  // Oscillator 1: a is the sine under SHAPE (round in the middle; else one half cusped, the other flattened), b the ramp
  void one(float d, float shape) {
    p += d; if (p >= 1) { p -= 1; eb.jump(-4, p / d); } b = eb.next(4 * p - 2);
    const float t = 1 - std::fabs(2 * p - 1) * 2, s = sine_(t), h = s > 0 ? shape : -shape, c = 1 - sine_(1 - std::fabs(t)), f = std::min(1.f, std::fabs(s) * 1.7f), y = h > 0 ? std::fabs(s) + (c - std::fabs(s)) * h : std::fabs(s) + (f - std::fabs(s)) * -h; a = std::copysign(y, s);
  }
  // Oscillators 2 and 3: a the pulse, up for `w` of its way; b the ramp, triangle, ramp that climbs while it is up
  void two(float d, float w) {
    const float wt = std::clamp(w, .004f, .996f), big = 1.5f + 1.5f * std::fabs(2 * w - 1), corner = big * (2 / wt + 2 / (1 - wt)) * d, q = p + d; const bool edge = w > 0 && w < 1;
    auto down = [&](float at) { if (p < w && at >= w && edge) ea.jump(-4, (at - w) / d); if (p < wt && at >= wt) eb.bend(-corner, (at - wt) / d); }; down(q);
    if (q >= 1) { const float r = q - 1; if (edge) ea.jump(4, r / d); eb.bend(corner, r / d); p = -1; down(r); p = r; } else p = q;
    a = ea.next(p < w ? 2.f : -2.f); b = eb.next(big * (p < wt ? 2 * p / wt - 1 : 1 - 2 * (p - wt) / (1 - wt)));
  }
};
struct Tone { float lp = 0; float run(float v, float dark, float thin, float k) { lp += (v - lp) * k; return v + (lp - v) * dark - lp * thin; } };   // the passive network of NOISE's COLOUR and the output filters
struct Key { int key = -1; float note = 60, velocity = 0, pressure = 0, bend = 0; bool down = false, held = false, sost = false; uint32_t age = 0; };

struct Vcs3 final : VaultEngine {
  std::array<float, Vcs3Params> want{}, v{}; bool fresh = true;
  // the matrix: for each column the outputs that reach it, how strongly, and how that moves over a block
  struct Way { uint8_t row; float g, dg, to; }; std::array<std::array<Way, EmRows>, EmColumns> way{}; std::array<uint8_t, EmColumns> ways{}; std::array<float, EmRows> ohms{}; bool wired = false, moving = false;
  std::array<float, EmRows> o{}, out{}, was{}; std::array<bool, EmRows> used{};
  std::array<Osc, 3> osc; Tone noiseTone; std::array<Tone, 2> outTone; std::array<float, 4> z{}, y{}; float drive = 0, agc = 0, acA = 0, acB = 0;
  float cap = 0, slope = 0; bool turned = false, pushed = false;
  std::array<Key, 12> key; uint32_t ages = 0; bool sus = false, gate = false, trigger = false; float mod = 0, express = 1, expressed = 1, note = 0, velocity = .8f, press = 0, pressed = 0; int lastNote = 60;
  std::array<Spring, 2> spring; float wet = 0, wetWas = 0, springIn = 0, springHp = 0, turn = 0; bool springs = false;
  std::array<Half, 2> half; float dcL = 0, dcR = 0, idle = 99, rest = 99, open = 0, loud = 0, meter = 0; int quietFor = 1 << 20; uint32_t rnd = 0x3C53A11; bool gated = true, dirty = true; std::array<float, 2> amp{};
  struct Slew { float x = 0, d = 0; void to(float w, bool now) { if (now) { x = w; d = 0; } else d = (w - x) / float(2 * N); } float next() { return x += d; } };
  std::array<Slew, EmRows> level; Slew s1, w2, w3, f1, f2, f3, fc, res, mix, dark, thin, a1, a2, vol, l1, r1, l2, r2; std::array<Slew, 2> darkOut, thinOut;

  Vcs3() { const float f[3] = {.9f, -1.3f, 1.5f}; for (int k = 0; k < 3; ++k) osc[size_t(k)].off = f[k] / 1200; spring[0].length = 1080; spring[1].length = 1300; spring[1].coef = .58f; for (auto &s : spring) s.back = .88f; for (int k = 0; k < Vcs3Params; ++k) want[size_t(k)] = vaultVcs3().param[k].def; clear(); }
  float random() { rnd ^= rnd << 13; rnd ^= rnd >> 17; rnd ^= rnd << 5; return float(int32_t(rnd)) * 4.6566129e-10f; }
  int place(int k) const { return vaultPlace(vaultVcs3().param[k], v[size_t(k)]); }
  void set(int k, float x, bool now) override { if (k < 0 || k >= Vcs3Params) return; want[size_t(k)] = x; const auto &q = vaultVcs3().param[k]; if (now || q.steps) { v[size_t(k)] = x; if (emIsPin(k)) wired = false; dirty = true; } if (!q.steps) dirty = true; }

  // ---- the keys: one voice. A key turns the envelope shaper's switch as ATTACK does, and holds it (HOLD) or lets it go at once (TAP)
  bool playing() const { for (auto &e : key) if (e.down || e.held) return true; return false; }
  void on(int k, float n, float vel) override {
    Key *q = nullptr; for (auto &e : key) if (e.key == k) q = &e; if (!q) for (auto &e : key) if (!e.down && !e.held) { q = &e; break; } if (!q) { q = &key[0]; for (auto &e : key) if (e.age < q->age) q = &e; }
    *q = Key{k, n, vel, 0, 0, true, false, false, ++ages}; velocity = vel; trigger = true; choose();
  }
  void choose() {
    const Key *a = nullptr; const int how = place(EmPriority); for (auto &e : key) if (e.down || e.held) if (!a || (how == 0 ? e.age > a->age : how == 1 ? e.note < a->note : e.note > a->note)) a = &e;
    gate = a != nullptr; if (!a) return; note = (a->note + a->bend - 60) / 12; press = a->pressure; lastNote = int(std::lround(a->note));
  }
  void drop(Key &e) { e = Key{}; choose(); }
  void off(int k, float) override { for (auto &e : key) if (e.key == k && e.down) { e.down = false; if (sus || e.sost) e.held = true; else drop(e); } }
  void sustain(bool b) override { sus = b; if (!b) for (auto &e : key) if (e.held && !e.sost) drop(e); }
  void sostenuto(bool b) override { for (auto &e : key) { const bool had = e.sost; e.sost = b && e.down; if (!b && had && e.held && !sus) drop(e); } }
  void portamento(bool) override {}
  void touch(int k, float p) override { for (auto &e : key) if (k < 0 || e.key == k) e.pressure = p; choose(); }
  void bend(int k, float s) override { for (auto &e : key) if (k < 0 || e.key == k) e.bend = s; choose(); }
  void wheel(float x) override { mod = x; }
  void expression(float x) override { express = x; }
  void letGo() override { sus = false; for (auto &e : key) e = Key{}; gate = false; }
  void quiet() override {
    letGo(); trigger = false; cap = slope = 0; turned = false; z.fill(0); y.fill(0); drive = agc = acA = acB = 0; o.fill(0); out.fill(0); was.fill(0); noiseTone = Tone{}; outTone.fill(Tone{}); for (auto &s : spring) s.clear(); for (auto &h : half) h.clear(); wet = wetWas = springIn = springHp = dcL = dcR = open = 0; amp.fill(0); idle = 99; quietFor = 1 << 20;
  }
  void clear() override { quiet(); for (int k = 0; k < 3; ++k) osc[size_t(k)].clear(.09f + .29f * float(k)); rnd = 0x3C53A11; mod = press = pressed = note = turn = loud = meter = 0; ages = 0; lastNote = 60; velocity = .8f; express = expressed = 1; v = want; wired = false; fresh = dirty = true; }

  // ---- the network: every output through its own resistance into its row, every pin from row to column, every column to ground
  void solve() {
    std::array<std::array<double, EmColumns>, EmRows> g{}; std::array<double, EmColumns> at{}; std::array<int, EmRows> row{}; int n = 0;
    for (int r = 0; r < EmRows; ++r) { bool any = false; for (int c = 0; c < EmColumns; ++c) if (const int k = emPinAt(v.data(), r, c)) { const uint32_t h = uint32_t(r * 16 + c + 1) * 2654435761u; const double off = double(h >> 8 & 0xffff) / 32767.5 - 1; g[size_t(r)][size_t(c)] = k == EpGreen ? 1 / 68e3 : 1 / (2.7e3 * (1 + (k == EpWhite ? .05 : .01) * off)); at[size_t(c)] += g[size_t(r)][size_t(c)]; any = true; } used[size_t(r)] = any; if (any) row[size_t(n++)] = r; }
    std::array<std::array<double, EmRows * 2>, EmRows> m{};   // currents into each row: its pins, less what comes back from the columns
    for (int i = 0; i < n; ++i) { const auto &a = g[size_t(row[size_t(i)])]; double sum = 1. / ohms[size_t(row[size_t(i)])]; for (double x : a) sum += x; m[size_t(i)][size_t(i)] = sum; for (int j = 0; j < n; ++j) for (int c = 0; c < EmColumns; ++c) if (a[size_t(c)] > 0) m[size_t(i)][size_t(j)] -= a[size_t(c)] * g[size_t(row[size_t(j)])][size_t(c)] / (at[size_t(c)] + 1. / InputOhms); m[size_t(i)][size_t(n + i)] = 1. / ohms[size_t(row[size_t(i)])]; }
    for (int i = 0; i < n; ++i) { const double p = 1 / m[size_t(i)][size_t(i)]; for (int j = i; j < 2 * n; ++j) m[size_t(i)][size_t(j)] *= p; for (int k = 0; k < n; ++k) if (k != i) { const double f = m[size_t(k)][size_t(i)]; if (f != 0) for (int j = i; j < 2 * n; ++j) m[size_t(k)][size_t(j)] -= f * m[size_t(i)][size_t(j)]; } }
    for (int c = 0; c < EmColumns; ++c) {
      std::array<float, EmRows> to{}; if (at[size_t(c)] > 0) for (int s = 0; s < n; ++s) { double x = 0; for (int i = 0; i < n; ++i) x += g[size_t(row[size_t(i)])][size_t(c)] * m[size_t(i)][size_t(n + s)]; to[size_t(row[size_t(s)])] = float(x / (at[size_t(c)] + 1. / InputOhms) * Whole); }
      auto &w = way[size_t(c)]; auto &k = ways[size_t(c)]; for (int i = 0; i < k; ++i) { w[size_t(i)].to = to[w[size_t(i)].row]; to[w[size_t(i)].row] = 0; } for (int r = 0; r < EmRows; ++r) if (std::fabs(to[size_t(r)]) > 2e-5f) w[k++] = {uint8_t(r), 0, 0, to[size_t(r)]};
      for (int i = 0; i < k; ++i) { auto &q = w[size_t(i)]; if (fresh) q.g = q.to; q.dg = (q.to - q.g) / float(2 * N); }
    }
    wired = true; moving = true;
  }
  void settle() { for (int c = 0; c < EmColumns; ++c) { auto &w = way[size_t(c)]; int n = 0; for (int i = 0; i < ways[size_t(c)]; ++i) { auto q = w[size_t(i)]; q.g = q.to; q.dg = 0; if (std::fabs(q.g) > 2e-5f) w[size_t(n++)] = q; } ways[size_t(c)] = uint8_t(n); } moving = false; }
  float into(int c) { float x = 0; auto &w = way[size_t(c)]; const int n = ways[size_t(c)]; if (moving) for (int i = 0; i < n; ++i) { auto &q = w[size_t(i)]; x += out[q.row] * (q.g += q.dg); } else for (int i = 0; i < n; ++i) x += out[w[size_t(i)].row] * w[size_t(i)].g; return x; }

  void coefficients() {
    const float *p = v.data(); static constexpr int pot[EmRows] = {EmSine, EmRamp, EmSquare2, EmTri2, EmSquare3, EmTri3, EmNoise, EmIn1, EmIn2, EmFilter, EmTrap, EmSignal, EmRing, EmReverb, EmRangeX, EmRangeY}; static constexpr float full[EmRows] = {1, 1, 1, 1, 1, 1, 1, -2, -2, 1.6f, 1, 1.5f, 1.2f, 1.6f, 1, 1};
    const bool now = fresh; bool heavy = !wired; for (int r = 0; r < EmRows; ++r) { const bool stick = r >= ErStickX; const float x = stick ? p[pot[r]] : emLog(p[pot[r]]), z = r == ErIn1 || r == ErIn2 ? 300.f : stick ? 500.f : 300 + 5000 * x * (1 - x); level[size_t(r)].to(x * full[r], now); if (std::fabs(z - ohms[size_t(r)]) > (wired ? 40.f : 0.f)) { ohms[size_t(r)] = z; heavy = true; } } if (heavy) solve();
    if (dirty) { gated = emGated(p); uint32_t a, b; emHeard(p, a, b); springs = a >> ErReverb & 1; }
    auto drift = [&](Osc &q) { q.walk += random() * 2.4e-6f - q.walk * 8e-4f; return q.walk + q.off; };
    f1.to(std::log2(emHz(p[EmF1]) * T) + (place(EmKey1) ? note : 0) + drift(osc[0]), true); f2.to(std::log2(emHz(p[EmF2]) * T) + (place(EmKey2) ? note : 0) + drift(osc[1]), true); f3.to(std::log2(emHz3(p[EmF3]) * T) + (place(EmKey3) ? note : 0) + drift(osc[2]), true);
    s1.to(2 * p[EmShape1] - 1, now); w2.to(p[EmShape2], now); w3.to(p[EmShape3], now); fc.to(std::log2(emCutHz(p[EmCut])) + (place(EmKeyCut) ? note : 0), now); res.to(Diodes * (.5f + 8.1f * p[EmResponse]), now); mix.to(p[EmMix], now);
    const float c = 2 * p[EmColour] - 1; dark.to(std::max(0.f, -c), now); thin.to(std::max(0.f, c), now); for (int k = 0; k < 2; ++k) { const float q = 2 * p[k ? EmTone2 : EmTone1] - 1; darkOut[size_t(k)].to(std::max(0.f, -q), now); thinOut[size_t(k)].to(std::max(0.f, q), now); }
    a1.to(200 * (p[EmLevel1] - .7f), now); a2.to(200 * (p[EmLevel2] - .7f), now);
    const float vel = 1 - p[EmVelocity] * (1 - velocity * velocity), g = p[EmVolume] * p[EmVolume] * 1.5625f; vol.to(g * vel * expressed, now); auto pan = [&](float x, float on, Slew &a, Slew &b) { a.to(on * std::cos(x * Pi / 2), now); b.to(on * std::sin(x * Pi / 2), now); }; pan(p[EmPan1], place(EmMute1) ? 1.f : 0.f, l1, r1); pan(p[EmPan2], place(EmMute2) ? 1.f : 0.f, l2, r2);
    dirty = false; fresh = false;
  }
  float input(int k) const { switch (place(k)) { case EfKeys: return note * EmOct1; case EfVelocity: return velocity; case EfTouch: return pressed; case EfWheel: return mod; case EfOut1: return amp[0]; default: return amp[1]; } }

  bool render(float *l, float *r) override {
    const bool keys = playing(); if (!keys && quietFor > 4096) { v = want; wired = false; fresh = dirty = true; return false; }
    if (dirty) for (size_t k = 0; k < v.size(); ++k) if (v[k] != want[k]) v[k] += (want[k] - v[k]) * (std::fabs(want[k] - v[k]) < 1e-4f ? 1.f : .14f);
    bool still = true; if (dirty) for (size_t k = 0; k < v.size() && still; ++k) still = v[k] == want[k];
    expressed += (express - expressed) * .1f; pressed += (press - pressed) * .03f; coefficients(); if (!still) dirty = true;
    if (keys) idle = rest = 0; else { rest += Dt; if (!gated || slope < .02f || place(EmButton)) idle += Dt; } const float openTo = idle < (gated && springs ? 2.4f : .9f) ? 1.f : 0.f; const bool again = rest < .9f;   // (what plays by itself plays while somebody plays, and a moment more; an envelope begun rings out)
    const float leak = T / 2.5f, onTo = T / (2.5e-6f * emOhms(v[EmOn])), offTo = T / (2.5e-6f * emOhms(v[EmOff])), kOn = std::min(.5f, onTo), kOff = std::min(.5f, offTo), up = T / emAttack(v[EmAttack]), down = T / emDecay(v[EmDecay]); const bool button = place(EmButton) == 1, hold = place(EmGate) == 0;
    const bool in1Out = place(EmFrom1) >= EfOut1, in2Out = place(EmFrom2) >= EfOut1; const float in1 = in1Out ? 0 : input(EmFrom1), in2 = in2Out ? 0 : input(EmFrom2), stickX = (2 * v[EmStickX] - 1) * 2, stickY = std::clamp(2 * v[EmStickY] - 1 + mod, -1.f, 1.f) * 2; const float gap = 1 - std::exp(-2 * Pi * 1254 * T), ac = 2 * Pi * 9.4f * T; float energy = 0, most = 0, metered = 0;
    const auto any = [&](int r) { return used[size_t(r)]; }; const bool o1 = any(ErSine) || any(ErRamp), o2 = any(ErSquare2) || any(ErTri2), o3 = any(ErSquare3) || any(ErTri3), filter = any(ErFilter), ring = any(ErRing);
    for (int i = 0; i < N; ++i) {
      float hl[2], hr[2], sent = 0;
      for (int s = 0; s < 2; ++s) {
        // what stands on the rows: each output through its level
        o[ErTrap] = 3 - 6 * slope; o[ErStickX] = stickX; o[ErStickY] = stickY; for (int r2 = 0; r2 < EmRows; ++r2) { const float g = level[size_t(r2)].next(); if (used[size_t(r2)]) out[size_t(r2)] = o[size_t(r2)] * g; }
        for (int r2 = 1; r2 < EmRows - 1; ++r2) if (used[size_t(r2)]) { const float d = out[size_t(r2)] - was[size_t(r2)]; was[size_t(r2)] = out[size_t(r2)]; if (used[size_t(r2 - 1)]) out[size_t(r2 - 1)] += d * Crosstalk; }
        // oscillators: less voltage, higher
        auto d = [&](float base, int c, float oct) { return ways[size_t(c)] ? std::clamp(exp2f_(base - into(c) * (1 / oct)), 1e-8f, .45f) : exp2f_(base); };
        const float shape = s1.next(), wa = w2.next(), wb = w3.next(); if (o1) { osc[0].one(d(f1.x, EcF1, EmOct1), shape); o[ErSine] = osc[0].a; o[ErRamp] = osc[0].b; } if (o2) { osc[1].two(d(f2.x, EcF2, EmOct1), wa); o[ErSquare2] = osc[1].a; o[ErTri2] = osc[1].b; } if (o3) { osc[2].two(std::min(.12f, d(f3.x, EcF3, EmOct3)), wb); o[ErSquare3] = osc[2].a; o[ErTri3] = osc[2].b; }
        const float w = random(), dk = dark.next(), th = thin.next(); if (used[ErNoise]) o[ErNoise] = noiseTone.run(w * 1.5f, dk * .92f, th, gap) * (1 + dk);
        if (used[ErIn1]) o[ErIn1] = std::clamp(in1Out ? input(EmFrom1) : in1, -1.8f, 1.8f); if (used[ErIn2]) o[ErIn2] = std::clamp(in2Out ? input(EmFrom2) : in2, -1.8f, 1.8f);
        // ring modulator: a multiplier of transistor pairs behind two capacitors, so a voltage counts while it moves
        if (ring) { const float a = into(EcRingA), b = into(EcRingB); acA += (a - acA) * ac; acB += (b - acB) * ac; const float x = a - acA, q = b - acB; o[ErRing] = 5.6f * tanh_(x * 1.1f) * tanh_(q * 1.1f) + .0025f * (x + q); }
        // the filter: a pair at the door, four capacitors between diodes, the topmost heard and fed back
        const float cut = fc.next(), rs = res.next(); if (filter) {
          const float hz = std::clamp(exp2f_(cut - (ways[EcCut] ? into(EcCut) * (1 / EmOctCut) : 0)), 2.f, 20000.f), g = tan_(std::min(1.2f, hz * LadderHz * T * .5f)), x = into(EcFilter) * Drive + w * 2e-5f, k = rs / (1 + Agc * agc);
          const float ta = g * bent(drive), a = g * bent(y[1] - y[0]), b = g * bent(y[2] - y[1]), c = g * bent(y[3] - y[2]), e = g * bent(y[3] * (1 / 3.f)) * (1 / 3.f);
          const float q4 = 1 / (1 + e + c), a4 = z[3] * q4, b4 = c * q4, q3 = 1 / (1 + b + c - c * b4), a3 = (z[2] + c * a4) * q3, b3 = b * q3, q2 = 1 / (1 + a + b - b * b3), a2 = (z[1] + b * a3) * q2, b2 = a * q2;
          const float top = a4 + b4 * (a3 + b3 * a2), way4 = b4 * b3 * b2, y1 = (z[0] + a * a2 + ta * (x - k * top)) / (1 + a - a * b2 + ta * k * way4), y2 = a2 + b2 * y1, y3 = a3 + b3 * y2, y4 = a4 + b4 * y3; y = {y1, y2, y3, y4}; for (size_t n = 0; n < 4; ++n) z[n] = 2 * y[n] - z[n];
          drive = x - k * y4; const float m = std::fabs(y4); agc += (m - agc) * (m > agc ? .004f : .0004f); o[ErFilter] = FilterRoom * tanh_(y4 * FilterVolts * (1 + MakeUp * rs) * (1 / FilterRoom)); }
        // envelope shaper: a capacitor fills towards the trapezoid through ON or OFF, and turns the switch that sends the trapezoid there and back
        { if ((gate && hold) || trigger || button) cap = EmPressed; const float t = 3 - 6 * slope; if (t > cap + EmDiode) cap += (t - EmDiode - cap) * kOff; else if (t < cap - EmDiode) cap += (t + EmDiode - cap) * kOn; cap -= cap * leak; trigger = false; if (!turned && cap >= EmTurnUp && again) turned = true; else if (turned && cap <= EmTurnDown) turned = false;
          slope = turned ? std::min(1.f, slope + up) : slope > 0 ? std::max(0.f, slope - (ways[EcDecay] ? down * exp2f_(-into(EcDecay) * (1 / EmOctDecay)) : down)) : 0; if (used[ErSignal]) o[ErSignal] = ShaperRoom * tanh_(into(EcShaper) * (1 / ShaperRoom)) * slope; }
        // reverberation: a crossfade between what comes in and the springs
        const float m0 = mix.next(); if (used[ErReverb]) { const float x = into(EcReverb), m = std::clamp(m0 + (ways[EcMix] ? into(EcMix) * .25f : 0), 0.f, 1.f); sent += x * .5f; const float w1 = s ? wet : .5f * (wet + wetWas); o[ErReverb] = 2.5f * tanh_((x * (1 - m) + w1 * m) * .4f); }
        // output channels: a level in decibels, bass or treble off, then across the two sides
        auto side = [&](int c, int lc, int n, Slew &a) { float db = a.next() + (ways[size_t(lc)] ? 15 * into(lc) : 0); db = db < 0 ? db : 6 * tanh_(db * (1 / 6.f)); const float x = ways[size_t(c)] && db > -95 ? 5 * tanh_(into(c) * exp2f_(db * .16609640f) * .2f) : 0; amp[size_t(n)] = x; return outTone[size_t(n)].run(x, darkOut[size_t(n)].next() * .92f, thinOut[size_t(n)].next(), gap); };
        const float a = side(EcOut1, EcLevel1, 0, a1), b = side(EcOut2, EcLevel2, 1, a2), gv = vol.next(); hl[s] = (a * l1.next() + b * l2.next()) * gv; hr[s] = (a * r1.next() + b * r2.next()) * gv; if (ways[EcMeter]) metered = std::max(metered, std::fabs(into(EcMeter)));
      }
      if (springs) { springIn += (sent - springIn) * .6f; springHp += (springIn - springHp) * .012f; turn += 9e-5f; if (turn >= 1) turn -= 1; const float q = tri(turn), x = 2.2f * tanh_((springIn - springHp) * .45f); wetWas = wet; wet = (spring[0].run(x, q) + spring[1].run(x, -q)) * .95f; }
      float a = half[0].put(hl[0], hl[1]), b = half[1].put(hr[0], hr[1]); dcL += (a - dcL) * .0012f; dcR += (b - dcR) * .0012f; a -= dcL; b -= dcR; open += (openTo - open) * (openTo > open ? .02f : .00012f); a *= open; b *= open;
      if (!std::isfinite(a + b)) { quiet(); std::fill(l, l + N, 0.f); std::fill(r, r + N, 0.f); return true; } l[i] = a; r[i] = b; energy += a * a + b * b; most = std::max(most, std::fabs(a) + std::fabs(b));
    }
    if (moving) settle(); meter += (metered - meter) * .2f; loud += (std::min(1.f, std::sqrt(energy / N) * 3) - loud) * .2f; quietFor = keys || most > 1e-5f || idle < 1 ? 0 : quietFor + N; return true;
  }
  static float tri(float p) { return std::fabs(p - .5f) * 4 - 1; }
  void view(VaultState::View &q) const override {   // the note; then the envelope shaper's lamp, the meter, how the trapezoid goes
    q.voice.fill(0); q.note.fill(-1); if (playing() || loud > .002f) { q.voice[0] = std::max(loud, playing() ? .06f : 0.f); q.note[0] = int8_t(std::clamp(lastNote, 0, 127)); q.voice[1] = turned ? 1.f : slope > 0 ? .35f : 0.f; q.voice[2] = std::min(1.f, meter * .5f); q.voice[3] = slope; } q.bend = 0; q.touch = pressed;
  }
};
} // namespace
std::unique_ptr<VaultEngine> vaultVcs3Engine() { return std::make_unique<Vcs3>(); }
} // namespace amalthea
