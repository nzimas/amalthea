// SPDX-License-Identifier: GPL-3.0-or-later
// The CS-80's sound (docs/VAULT.md: each law, and which page it comes from). Eight notes, two channels each: a sawtooth
// oscillator with its pulse and its sine, noise, a high-pass and a low-pass of two poles that follow the key, the filter
// envelope with its two levels, the sine past the filters, two amplifiers. Then one ring modulator, one tremolo and chorus.
//
// How it is made light: the sixteen channels are lanes of one program, four at a time (two notes), and notes at rest are not
// computed; what is slow (envelopes, touch, the sub oscillator, glide) is worked out once in 32 samples and drawn straight
// between; every exponential and tangent lives there. Only oscillators, filters and gains run at the sample's rate.
#include "vault_cs80.hpp"
#include "vault_dsp.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
namespace amalthea {
namespace {
typedef float F4 __attribute__((vector_size(16)));
typedef int32_t I4 __attribute__((vector_size(16)));
inline F4 f4(float x) { return F4{x, x, x, x}; }
inline F4 least(F4 a, F4 b) { return a < b ? a : b; }
inline F4 most(F4 a, F4 b) { return a > b ? a : b; }
constexpr int Voices = 8, Lanes = Voices * 2, Groups = Lanes / 4, N = VaultBlock;
constexpr float Sr = VaultRate, Dt = 1.f / VaultControlRate;
// the board's levels (page 15 of the adjustments: a whole sine 1.00 V from top to bottom, a square through open filters 0.80 V,
// the corners the high-pass lifts counted in; sawtooth and noise meet it through equal resistors)
constexpr float SawOut = .29f, PulseOut = .26f, SineOut = .5f, NoiseOut = .25f;
// what reaches the low-pass, in volts of its lever (the resistors of pages 39 and 41, against the lever's 39K), and the
// share of it the high-pass gets
constexpr float EnvVolts = 4.15f, HpfEnv = .47f, HpfRest = .325f, BrillVolts = 2.66f, KeyBrillVolts = 2.76f, TouchVolts = 6.4f, SubVolts = 1.6f, TouchSubVolts = 1.1f;
// what reaches the second amplifier, the LEVEL lever's whole way being 1
constexpr float TouchLevel = 23.7f / 18.9f, KeyLevel = 10.2f / 18.9f, SubLevel = 8.9f / 18.9f;
// the pitch, in semitones: DETUNE's one semitone, and the others by their resistors beside its own
constexpr float SubPitch = 1.07f, TouchPitch = 1.31f, BendPitch = 5.f;
constexpr float RingOctaves = 5.5f;

// A breakpoint's residue: the integral of a cubic B-spline less a step, four samples wide. p: phase, u: 1 / increment.
inline F4 residue(F4 p, F4 u) {
  const I4 after = p < f4(.5f); const F4 d = after ? p : f4(1) - p, a = d * u, b = f4(2) - a;
  const F4 in = f4(.5f) + a * (f4(-2.f / 3) + a * a * (f4(1.f / 3) - a * f4(.125f))), b2 = b * b, out = b2 * b2 * f4(1.f / 24);
  const F4 r = a < f4(1) ? in : a < f4(2) ? out : f4(0); return after ? r : -r;   // (what is missing of the way up: + after a fall)
}
struct Osc { F4 p{}, x1{}, x2{}; };
struct Svf { F4 a{}, b{}; };
struct Group { Osc osc; Svf hp, lp; F4 inc{}, duty{}, saw{}, pulse{}, sine{}, noise{}, vcf{}, amp{}, h1{}, h2{}, h3{}, hk{}, l1{}, l2{}, l3{}; bool live = false; };

struct Env {   // volts for the filter; 0 .. 1 for the amplifier
  float v = 0; int stage = 4;   // 0 attack, 1 decay, 2 rest, 3 release, 4 off
};
struct Note { int key = -1; float note = 60, at = 60; bool down = false, held = false, sounding = false, sost = false; float velocity = 0, pulse = 0, hit = 0, pressure = 0, pressed = 0, bend = 0, ribbon = 0; uint32_t age = 0; std::array<Env, 2> f, a; std::array<float, 2> loud{}; };

inline float exp2f_(float x) { return std::exp2(x); }
struct Cs80 final : VaultEngine {
  std::array<float, Cs80Params> want{}, v{}; std::array<bool, Cs80Params> still{};
  std::array<Note, Voices> note; std::array<Group, Groups> group{}; int next = 0; uint32_t ages = 0;
  bool sus = false, port = false, sost = false; float mod = 0, express = 1, expressed = 1;
  std::array<float, 2> pwm{}; float sub = 0, subNoise = 0, subLast = 0, ext = 0, ringPhase = 0, ringEnv = 0; int ringStage = 2; uint32_t rnd = 0x1234567;
  float out = 0;
  // tremolo and chorus
  static constexpr int LineSize = 1024; std::array<float, LineSize> line{}; int at = 0; float depth = 0, fast = 0, slow = 0, in1 = 0, in2 = 0, wl1 = 0, wr1 = 0, hl = 0, hr = 0, effect = 0, trem = 0; float gl = 0, ring = 0; int quietFor = 1 << 20;
  std::array<float, N> nz{};
  // the cards: no two alike, and each what it is for good
  std::array<float, Lanes> offTune{}, offCut{}, offTime{}, offLevel{}, walk{}; 
  Cs80() { uint32_t s = 0xC580; auto d = [&] { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return float(s >> 8) / 8388608.f - 1; }; for (int k = 0; k < Lanes; ++k) { offTune[size_t(k)] = d() * 2.2f; offCut[size_t(k)] = d() * .06f; offTime[size_t(k)] = 1 + d() * .06f; offLevel[size_t(k)] = 1 + d() * .05f; } clear(); }
  float random() { rnd ^= rnd << 13; rnd ^= rnd >> 17; rnd ^= rnd << 5; return float(rnd >> 8) / 8388608.f - 1; }

  void set(int p, float x, bool now) override { if (p < 0 || p >= Cs80Params) return; want[size_t(p)] = x; if (now) v[size_t(p)] = x; }
  int place(int p, int steps) const { return std::clamp(int(want[size_t(p)] * float(steps)), 0, steps - 1); }
  Note *find(int key) { for (auto &n : note) if (n.key == key && n.down) return &n; return nullptr; }
  void on(int key, float pitch, float velocity) override {
    for (auto &n : note) if (n.key == key) { if (n.down || n.held) release(n); n.key = -1; }
    if (place(CsSustainMode, 2)) for (auto &n : note) if (n.sounding && !n.down && !n.held) for (auto &e : n.a) e.stage = 5;   // (sustain II: a new note ends the ones ringing)
    int at = -1; for (int k = 0; k < Voices && at < 0; ++k) { const int q = (next + k) % Voices; if (!note[size_t(q)].sounding) at = q; }   // the next card at rest; else the one let go of longest ago
    if (at < 0) { uint32_t old = ~0u; for (int q = 0; q < Voices; ++q) { const auto &n = note[size_t(q)]; if (!n.down && !n.held && n.age < old) { old = n.age; at = q; } } }
    if (at < 0) return;   // (a ninth key: silent, as there)
    next = (at + 1) % Voices; bool any = false; for (auto &n : note) any |= n.down || n.held; if (!any) { ringStage = 0; ringEnv = 0; }   // (the ring modulator's envelope starts from the first key only)
    auto &n = note[size_t(at)]; const float from = n.at; const bool glide = v[CsPorta] > 0 && (place(CsPortaFoot, 2) == 0 || port); n.key = key; n.note = pitch; n.at = glide ? from : pitch; n.down = true; n.held = n.sost = false; n.sounding = true; n.velocity = velocity; n.pulse = n.hit = 1; n.pressure = n.pressed = 0; n.bend = 0; n.ribbon = 0; n.age = ++ages;
    for (int c = 0; c < 2; ++c) { n.f[size_t(c)].stage = 0; n.f[size_t(c)].v = -v[size_t(row(c) + CrIl)] * EnvVolts; n.a[size_t(c)].stage = 0; }
  }
  void release(Note &n) { for (auto &e : n.f) e.stage = 3; for (auto &e : n.a) if (e.stage < 3) e.stage = 3; n.down = n.held = false; n.age = ++ages; }
  bool pedal() const { return sus && place(CsSustainFoot, 2) == 0; }   // (FOOT SWITCH on: the pedal opens the SUSTAIN lever; off: it holds the notes)
  void off(int key, float) override { if (auto *n = find(key)) { n->down = false; if (pedal() || n->sost) n->held = true; else release(*n); } }
  void sustain(bool b) override { sus = b; if (!pedal()) for (auto &n : note) if (n.held && !n.sost) release(n); }
  void sostenuto(bool b) override { sost = b; for (auto &n : note) if (b) n.sost = n.down; else { const bool was = n.sost; n.sost = false; if (was && n.held && !pedal()) release(n); } }
  void portamento(bool b) override { port = b; }
  void touch(int key, float p) override { if (key < 0) { for (auto &n : note) n.pressure = p; return; } if (auto *n = find(key)) n->pressure = p; }
  void bend(int key, float s) override { if (key < 0) { for (auto &n : note) n.bend = s; return; } if (auto *n = find(key)) n->bend = s; }
  void slide(int key, float x) override { if (auto *n = find(key)) n->ribbon = x; }
  void wheel(float x) override { mod = x; }
  void expression(float x) override { express = x; }
  void letGo() override { for (auto &n : note) if (n.down || n.held) release(n); sus = false; }
  void quiet() override { for (auto &n : note) { n.key = -1; n.down = n.held = n.sounding = n.sost = false; for (auto &e : n.a) e = {0, 4}; } for (auto &g : group) { g.amp = f4(0); g.live = false; g.osc.x1 = g.osc.x2 = g.hp.a = g.hp.b = g.lp.a = g.lp.b = f4(0); } line.fill(0); in1 = in2 = wl1 = wr1 = hl = hr = 0; }
  void clear() override { quiet(); for (auto &n : note) { n = Note{}; for (auto &e : n.a) e.stage = 4; } for (int g = 0; g < Groups; ++g) { float p[4]; for (float &q : p) q = random() * .5f + .5f; std::memcpy(&group[size_t(g)].osc.p, p, 16); } next = 0; mod = 0; express = expressed = 1; sus = port = sost = false; v = want; }
  static int row(int c) { return c ? CsRow2 : CsRow1; }

  bool render(float *l, float *r) override {
    for (size_t k = 0; k < v.size(); ++k) v[k] += (want[k] - v[k]) * (std::fabs(want[k] - v[k]) < 1e-4f ? 1.f : .12f);   // (a lever moved by steps of 1/127 is heard as one that slides)
    expressed += (express - expressed) * .1f; bool any = false; for (auto &n : note) any |= n.sounding;
    if (!any && quietFor > 2048) { return false; } quietFor = any ? 0 : quietFor + N;
    lfos(); float bus[2][N]{};
    for (int i = 0; i < N; ++i) nz[size_t(i)] = random();
    for (int g = 0; g < Groups; ++g) { auto &a = note[size_t(g * 2)], &b = note[size_t(g * 2 + 1)]; if (a.sounding || b.sounding) lanes(g, bus); else group[size_t(g)].live = false; }
    master(bus, l, r); ext = std::clamp(out * 2, -1.f, 1.f); return true;
  }

  void lfos() {
    for (int c = 0; c < 2; ++c) { pwm[size_t(c)] += cs80PwmHz(v[size_t(row(c) + CrSpeed)]) * Dt; pwm[size_t(c)] -= std::floor(pwm[size_t(c)]); }
    float press = 0; for (auto &n : note) { n.pressed += (n.pressure - n.pressed) * .0072f; if (n.down || n.held) press = std::max(press, n.pressed); }   // (the pressure's 100 ms; the hardest key's goes to the sub oscillator)
    const float hz = cs80SubHz(v[CsSubSpeed]) * exp2f_(v[CsTouchSpeed] * press * 3.67f); sub += hz * Dt; sub -= std::floor(sub); pressNow = press;
    subNoise += (random() - subNoise) * .25f;
  }
  float pressNow = 0;
  float subWave() const { switch (place(CsSubWave, 6)) { case 0: return std::sin(sub * 6.2831853f); case 1: return 1 - 2 * sub; case 2: return 2 * sub - 1; case 3: return sub < .5f ? 1.f : -1.f; case 4: return subNoise * 2.4f; default: return ext; } }

  // one step of an envelope towards a place, `t` seconds the whole way: past the place by `over`, stopped there
  static bool go(float &x, float to, float span, float t, float over) { const float aim = to + span * (over - 1), k = 1 - std::exp(-Dt * std::log(over / (over - 1)) / std::max(t, 2e-4f)); x += (aim - x) * k; const bool there = span >= 0 ? x >= to : x <= to; if (there) x = to; return there; }
  void lanes(int g, float bus[2][N]) {
    auto &G = group[size_t(g)]; float zi[4], zd[4], zs[4], zp[4], zn[4], zo[4], zv[4], za[4], h[4][4], lo[4][4];
    const float wave = subWave();
    const float vib = wave * (SubPitch * std::min(1.f, v[CsSubVco] + mod * .5f) + TouchPitch * v[CsTouchVco] * pressNow), cutMod = wave * (SubVolts * v[CsSubVcf] + TouchSubVolts * v[CsTouchVcf] * pressNow), ampMod = wave * SubLevel * v[CsSubVca];
    const float tune = float(cs80Cents(CsPitch, v[CsPitch]) + cs80Cents(CsFine, v[CsFine])) * .01f, det = float(cs80Cents(CsDetune, v[CsDetune])) * .01f;
    const bool susOn = v[CsSustain] > .004f && (place(CsSustainFoot, 2) == 0 || sus);  static const float feet[] = {.5f, 1, 1.5f, 2, 3, 4};
    const bool wah = place(CsWah, 2); const float wahCut = wah ? (expressed - 1) * 4 : 0, wahRes = wah ? .45f : 0, brill = (v[CsBrilliance] - .5f) * 2 * BrillVolts, res = v[CsResonance];
    for (int q = 0; q < 2; ++q) {
      auto &n = note[size_t(g * 2 + q)];
      if (n.at != n.note) { const float t = cs80Glide(v[CsPorta]); if (t <= 0 || !(place(CsPortaFoot, 2) == 0 || port)) n.at = n.note; else { const float d = 12 * Dt / t; n.at = n.at < n.note ? std::min(n.note, n.at + d) : std::max(n.note, n.at - d); } }
      const float stepped = place(CsGliss, 2) ? std::round(n.at) : n.at; n.pulse *= BendFall; n.hit *= HitFall; const float hit = n.velocity * n.hit, bent = n.bend;
      const float keyed = std::clamp((n.note - 66) / 30, -1.f, 1.f), far = keyed * std::fabs(keyed), keyCut = (keyed < 0 ? (v[CsBrillLow] - .5f) : (v[CsBrillHigh] - .5f)) * 2 * KeyBrillVolts * std::fabs(far), keyAmp = (keyed < 0 ? (v[CsLevelLow] - .5f) : (v[CsLevelHigh] - .5f)) * 2 * KeyLevel * std::fabs(far);
      bool sounds = false;
      for (int c = 0; c < 2; ++c) {
        const int L = q * 2 + c, card = g * 4 + L; const size_t K = size_t(card); const float *p = &v[size_t(row(c))]; auto &fe = n.f[size_t(c)], &ae = n.a[size_t(c)]; const float slow = offTime[K];
        walk[K] += random() * .012f - walk[K] * .00004f;
        // the filter's envelope, in volts: from -IL up to +AL, down to nothing, and let go of to -IL again
        const float il = -p[CrIl] * EnvVolts, al = p[CrAl] * EnvVolts;
        if (fe.stage == 0 && go(fe.v, al, std::max(.001f, al - il), cs80Attack(p[CrFa]) * slow, 1.25f)) fe.stage = 1;
        else if (fe.stage == 1) fe.v += (0 - fe.v) * (1 - std::exp(-Dt * 4.6f / (cs80Decay(p[CrFd]) * slow)));
        else if (fe.stage == 3) fe.v += (il - fe.v) * (1 - std::exp(-Dt * 4.6f / (std::max(cs80Decay(p[CrFr]), susOn ? cs80Decay(v[CsSustain]) : 0.f) * slow)));
        // the amplifier's
        if (ae.stage == 0 && go(ae.v, 1, 1, cs80Attack(p[CrA]) * slow, 1.25f)) ae.stage = 1;
        else if (ae.stage == 1) ae.v += (p[CrS] - ae.v) * (1 - std::exp(-Dt * 4.6f / (cs80Decay(p[CrD]) * slow)));
        else if (ae.stage == 3) ae.v += (-.02f - ae.v) * (1 - std::exp(-Dt * 4.6f / (std::max(cs80Decay(p[CrR]), susOn ? cs80Decay(v[CsSustain]) : 0.f) * slow)));
        else if (ae.stage == 5) ae.v -= .1f;
        if (ae.v <= 0 && ae.stage >= 3) { ae.v = 0; ae.stage = 4; } sounds |= ae.stage != 4;
        const float bendIn = -v[CsTouchPitch] * n.velocity * n.pulse * BendPitch, semis = stepped + bent + tune + (c ? det : 0) + vib + bendIn + (offTune[K] + walk[K]) * .01f, hz = std::clamp(440.f * exp2f_((semis - 69) / 12) * feet[place(CsFeet1 + c, 6)], 4.f, 14000.f);
        zi[L] = hz / Sr; zd[L] = std::clamp(.5f + .4f * p[CrPw] + .4f * p[CrPwm] * std::sin(pwm[size_t(c)] * 6.2831853f), .04f, .96f);
        zo[L] = p[CrNoise] * NoiseOut; zv[L] = p[CrVcf];
        zs[L] = SawOut * std::clamp(p[CrSaw] * 2 - .5f, 0.f, 1.f); zp[L] = PulseOut * std::clamp(p[CrSquare] * 2 - .5f, 0.f, 1.f);   // (a rocker does not click)
        const float key = (stepped - 48) / 12 + offCut[K], rest = brill + keyCut + cutMod + wahCut + (p[CrInitBrill] * hit + p[CrAfterBrill] * n.pressed) * TouchVolts + n.ribbon * 2;
        auto poles = [&](float oct, float rs, float o[4]) { const float fc = std::clamp(22.6f + Cs80FilterLow * exp2f_(oct), 22.6f, Sr * .42f), gg = std::tan(3.14159265f * fc / Sr), k = cs80Damp(rs) + fc * 1.2e-5f, a = 1 / (1 + gg * (gg + k)); o[0] = a; o[1] = gg * a; o[2] = gg * gg * a; o[3] = k; };   // (22.6 Hz: the bridging resistors; resonance softens as the cutoff climbs)
        auto q_ = [&](float lever) { const float m = std::min(1.f, res + wahRes); return std::clamp(lever * .93f + m * (.55f - .48f * lever), 0.f, 1.f); };   // (the lever and RESONANCE meet in one point: both up, the most there is)
        poles(cs80FilterOct(p[CrHpf]) + key + Cs80Octaves * (fe.v * HpfEnv + rest * HpfRest), q_(p[CrHres]), h[L]); poles(cs80FilterOct(p[CrLpf]) + key + Cs80Octaves * (fe.v + rest), q_(p[CrLres]), lo[L]);
        const float level = std::clamp(p[CrLevel] + (p[CrInitLevel] * hit + p[CrAfterLevel] * n.pressed) * TouchLevel + keyAmp + ampMod, 0.f, 4.f);   // (currents into one point)
        za[L] = ae.v * level * offLevel[K]; zn[L] = SineOut * p[CrSine]; n.loud[size_t(c)] = za[L];
      }
      if (!sounds) n.sounding = false;
    }
    auto load = [](const float *x) { F4 o; std::memcpy(&o, x, 16); return o; }; auto turn = [](const float m[4][4], int k) { return F4{m[0][k], m[1][k], m[2][k], m[3][k]}; };
    Group to = G; to.inc = load(zi); to.duty = load(zd); to.saw = load(zs); to.pulse = load(zp); to.sine = load(zn); to.noise = load(zo); to.vcf = load(zv); to.amp = load(za); to.h1 = turn(h, 0); to.h2 = turn(h, 1); to.h3 = turn(h, 2); to.hk = turn(h, 3); to.l1 = turn(lo, 0); to.l2 = turn(lo, 1); to.l3 = turn(lo, 2);
    if (!G.live) { const F4 was = G.amp; const Osc o = G.osc; G = to; G.osc = o; G.amp = was * f4(0); G.hp = G.lp = Svf{}; G.live = true; }
    const F4 d = f4(1.f / N);
    #define RAMP(x) F4 x = G.x; const F4 d_##x = (to.x - G.x) * d;
    RAMP(inc) RAMP(duty) RAMP(saw) RAMP(pulse) RAMP(sine) RAMP(noise) RAMP(vcf) RAMP(amp) RAMP(h1) RAMP(h2) RAMP(h3) RAMP(hk) RAMP(l1) RAMP(l2) RAMP(l3)
    #undef RAMP
    F4 p = G.osc.p, x1 = G.osc.x1, x2 = G.osc.x2, ha = G.hp.a, hb = G.hp.b, la = G.lp.a, lb = G.lp.b; const F4 u = f4(1) / ((G.inc + to.inc) * f4(.5f)), zero = f4(0), unit = f4(1), two = f4(2);
    for (int i = 0; i < N; ++i) {
      p += inc; p = p >= unit ? p - unit : p; F4 q = p + unit - duty; q = q >= unit ? q - unit : q;   // (the pulse: the sawtooth less itself, the width later)
      const F4 s1 = unit - two * p - two * residue(p, u), s2 = unit - two * q - two * residue(q, u), w = s1 * saw + (s1 - s2 + two * duty - unit) * pulse;
      const F4 x = x1 * f4(1.4f) - (w + x2) * f4(.2f); x2 = x1; x1 = w;   // (what the breakpoint's kernel takes from the top, given back)
      const F4 in = x + noise * f4(nz[size_t(i)]);
      F4 v3 = in - hb, b = h1 * ha + h2 * v3, lw = hb + h2 * ha + h3 * v3; ha = two * b - ha; hb = two * lw - hb; F4 hi = in - hk * b - lw;
      hi = least(most(hi, f4(-2.4f)), f4(2.4f)); hi -= hi * hi * hi * f4(.0386f);   // (the low-pass's input bends a little, then no further)
      v3 = hi - lb; b = l1 * la + l2 * v3; lw = lb + l2 * la + l3 * v3; la = two * b - la; lb = two * lw - lb;
      F4 t = p - f4(.5f); t = t < zero ? -t : t; t = f4(4) * t - unit; const F4 sn = t * (f4(1.5f) - f4(.5f) * t * t);   // (the sine, folded from the same sawtooth, past the filters)
      const F4 o = (lw * vcf + sn * sine) * amp; bus[0][i] += o[0] + o[2]; bus[1][i] += o[1] + o[3];
      inc += d_inc; duty += d_duty; saw += d_saw; pulse += d_pulse; sine += d_sine; noise += d_noise; vcf += d_vcf; amp += d_amp; h1 += d_h1; h2 += d_h2; h3 += d_h3; hk += d_hk; l1 += d_l1; l2 += d_l2; l3 += d_l3;
    }
    to.osc = {p, x1, x2}; to.hp = {ha, hb}; to.lp = {la, lb}; to.live = true; G = to;
  }
  static constexpr float BendFall = .9856f, HitFall = .99978f;   // (INITIAL PITCHBEND gone in 50 ms; the touch itself sags over 3.3 s)

  void master(float bus[2][N], float *l, float *r) {
    // MIX: the middle both, an end one of them
    const float m = v[CsMix], g1 = std::min(1.f, 2 * (1 - m)), g2 = std::min(1.f, 2 * m), gain = expressed * .8f * v[CsVolume] * v[CsVolume] * 1.5625f;
    // the ring modulator: its own envelope pushes the speed up and lets it fall back
    if (ringStage == 0) { ringEnv += Dt / cs80Attack(v[CsRingAttack]); if (ringEnv >= 1) { ringEnv = 1; ringStage = 1; } } else if (ringStage == 1) { ringEnv -= ringEnv * (1 - std::exp(-Dt * 4.6f / cs80Decay(v[CsRingDecay]))); }
    const float rhz = std::min(cs80PwmHz(v[CsRingSpeed]) * exp2f_(v[CsRingDepth] * ringEnv * RingOctaves), 6000.f) / Sr, wet = v[CsRingMod], ringTo = wet;
    const bool fx = place(CsEffectOn, 2), tr = fx && place(CsTremolo, 2), ch = fx && place(CsChorus, 2) && !tr; const float effectTo = tr || ch ? 1.f : 0.f, tremTo = tr ? 1.f : 0.f, hz = place(CsTremolo, 2) ? cs80TremoloHz(v[CsEffectSpeed]) : cs80ChorusHz(v[CsEffectSpeed]);
    const float df = hz / Sr, ds = df / 9, step = 1.f / N, gFrom = gl; gl = gain; depth += (v[CsEffectDepth] - depth) * .1f;
    for (int i = 0; i < N; ++i) {
      const float t = float(i) * step, g = gFrom + (gain - gFrom) * t; float x = bus[0][i] * g1 + bus[1][i] * g2; ring += (ringTo - ring) * .003f;
      ringPhase += rhz; if (ringPhase >= 1) ringPhase -= std::floor(ringPhase);
      if (ring > .0005f) { const float c = std::sin(ringPhase * 6.2831853f); x = x * (1 - ring) + x * c * ring * 1.2f + c * ring * .002f; }   // (from the sound itself to the product alone; a little of the carrier gets by)
      x *= g; effect += (effectTo - effect) * .001f; trem += (tremTo - trem) * .001f;
      if (effect < .0005f) { l[i] = r[i] = x; continue; }
      // the delay line of two halves, read at the end of each; a quick and a slow sine open and close four amplifiers, two a
      // side and against each other, and between them push and pull the line's clock
      fast += df; if (fast >= 1) fast -= 1; slow += ds; if (slow >= 1) slow -= 1; const float q1 = std::sin(fast * 6.2831853f), q2 = std::sin(slow * 6.2831853f), d = std::sqrt(depth) * (1 - trem * .2f);
      in1 += (x - in1) * .87f; in2 += (in1 - in2) * .87f; at = (at + 1) & (LineSize - 1); line[size_t(at)] = in2;
      const float half = .0025f * Sr * (1 + depth * (.14f - trem * .09f) * (q2 - q1));
      auto tap = [&](float back) { const int k = int(back); const float q = back - float(k); const float a = line[size_t((at - k + 1) & (LineSize - 1))], b = line[size_t((at - k) & (LineSize - 1))], c = line[size_t((at - k - 1) & (LineSize - 1))], e = line[size_t((at - k - 2) & (LineSize - 1))], c1 = .5f * (c - a), c2 = a - 2.5f * b + 2 * c - .5f * e, c3 = .5f * (e - a) + 1.5f * (b - c); return ((c3 * q + c2) * q + c1) * q + b; };
      const float a = tap(half), b = tap(half * 2); float y = a * (.5f + .5f * d * q1) + b * (.5f + .5f * d * q2), z = b * (.5f - .5f * d * q1) + a * (.5f - .5f * d * q2);
      wl1 += (y - wl1) * .86f; wr1 += (z - wr1) * .86f; hl += (wl1 - hl) * .0023f; hr += (wr1 - hr) * .0023f;
      const float dry = 1 - effect * .33f, wet2 = effect * .985f; l[i] = x * dry + (wl1 - hl) * wet2; r[i] = x * dry + (wr1 - hr) * wet2;
    }
    out = l[N - 1];
  }

  void view(VaultState::View &o) const override { for (int k = 0; k < 16; ++k) { o.voice[size_t(k)] = 0; o.note[size_t(k)] = -1; } for (int k = 0; k < Voices; ++k) { const auto &n = note[size_t(k)]; if (!n.sounding) continue; o.voice[size_t(k)] = std::min(1.f, std::max(n.loud[0], n.loud[1])); o.note[size_t(k)] = int8_t(std::clamp(int(n.note), 0, 127)); } }
};
} // namespace
std::unique_ptr<VaultEngine> vaultCs80Engine() { return std::make_unique<Cs80>(); }
} // namespace amalthea
