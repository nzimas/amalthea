// SPDX-License-Identifier: GPL-3.0-or-later
// The ARP 2600's sound (docs/VAULT.md). Our own code, after ARP's manuals and module schematics.
//
// Every output is a voltage, every input reads one, and all of it runs at twice the sample rate, in step: so any cable carries
// sound or control alike, an oscillator bends another or the filter at the speed of sound, and a loop closes one sample late.
// What the sliders ask for is worked out once a block and drawn straight between.
#include "vault_arp2600.hpp"
#include "vault_dsp.hpp"
#include <array>
#include <cmath>
#include <cstring>
#include <utility>
#include <vector>
namespace amalthea {
namespace {
constexpr int N = VaultBlock;
constexpr float Sr = VaultRate, Fs = Sr * 2, T = 1 / Fs, Dt = 1 / VaultControlRate;
constexpr float Pair = 23.6f;            // volts that fill a transistor pair behind 100K and 220 ohms: filter and amplifier
constexpr float MostK = 6.6f;            // what comes round with RESONANCE at MAX (a filter of four poles sings from 4 on)
constexpr float Top4072 = 12000.f;
inline float exp2f_(float x) {           // within 0.02 cents
  x = std::clamp(x, -30.f, 30.f); const float f = std::floor(x), r = x - f; const int32_t i = (int32_t(f) + 127) << 23; float b; std::memcpy(&b, &i, 4);
  return b * (1.f + r * (.693147182f + r * (.240226462f + r * (.0555032f + r * (.0096820f + r * .0012416f + r * r * .0001995f)))));
}
inline float tanh_(float x) { x = std::clamp(x, -4.97f, 4.97f); const float q = x * x; return x * (135135 + q * (17325 + q * (378 + q))) / (135135 + q * (62370 + q * (3150 + q * 28))); }
inline float bent(float x) { const float q = std::min(x * x, 24.7f); return (135135 + q * (17325 + q * (378 + q))) / (135135 + q * (62370 + q * (3150 + q * 28))); }   // tanh(x) / x
inline float tan_(float x) { const float q = x * x; return x * (15 - q) / (15 - 6 * q); }

// An edge inside a sample, told to the one before it and the one after (held back by one).
struct Edge { float hold = 0, add = 0;
  void jump(float h, float ago) { ago = std::clamp(ago, 0.f, 1.f); hold += h * ago * ago * .5f; add -= h * (1 - ago) * (1 - ago) * .5f; }
  float next(float v) { const float o = hold; hold = v + add; add = 0; return o; } };
struct Vco {
  float p = 0, saw = 0, pulse = 0, tri = 0, sine = 0; bool high = true; Edge es, ep; float off = 0, walk = 0;
  void clear(float at) { p = at; es = ep = Edge{}; high = true; }
  // d: cycles a sample. Saw 0 to 10 V rising; the pulse goes up where the saw falls, and down where the saw passes `width`.
  void step(float d, float width, bool full) {
    const float was = p; p += d; bool wrap = false; if (p >= 1) { p -= 1; if (p >= 1) p -= std::floor(p); wrap = true; es.jump(-10, p / d); }
    if (wrap) { if (high && width < 1) { const float back = width - was; ep.jump(-10, std::clamp((d - std::max(0.f, back)) / d, 0.f, 1.f)); high = false; } if (!high && width > 0) { ep.jump(10, p / d); high = true; } }
    if (high && p >= width) { ep.jump(-10, wrap ? (p - width) / d : std::min(1.f, (p - width) / d)); high = false; } else if (!high && !wrap && p < width) { ep.jump(10, .5f); high = true; }   // (width moved over it: up again, as a comparator goes)
    saw = es.next(p * 10); pulse = ep.next(high ? 10.f : 0.f); if (!full) return; const float t = std::fabs(p - .5f) * 4 - 1; tri = 5 * t; sine = -5 * t * (1.5f - .5f * t * t);
  }
};
struct Half {   // half the rate again: 31 taps
  std::array<float, 64> z{}; int at = 0;
  float put(float a, float b) {
    static const std::array<float, 8> h = [] { std::array<float, 8> q{}; float s = .5f; for (int k = 0; k < 8; ++k) { const float n = float(2 * k + 1), w = .42f + .5f * std::cos(3.14159265f * n / 16) + .08f * std::cos(2 * 3.14159265f * n / 16); q[size_t(k)] = (k & 1 ? -1.f : 1.f) / (3.14159265f * n) * w; s += 2 * q[size_t(k)]; } for (float &v : q) v /= s; return q; }();
    at = (at + 2) & 31; z[size_t(at)] = z[size_t(at + 32)] = a; z[size_t(at + 1)] = z[size_t(at + 33)] = b; const float *c = &z[size_t(at + 1 + 32 - 15)]; float o = c[0] * .5f; for (int k = 0; k < 8; ++k) o += h[size_t(k)] * (c[-(2 * k + 1)] + c[2 * k + 1]); return o;
  }
  void clear() { z.fill(0); }
};
// A pair of springs: a chirp (low sounds run ahead of high ones) going back and forth, darker each way.
struct Spring {
  static constexpr int Size = 4096, Stages = 24; std::vector<float> line = std::vector<float>(Size); std::array<std::array<float, 4>, Stages> z{}; int at = 0, length = 1900, slot = 0; float lp = 0, hp = 0, lfo = 0, coef = .62f;
  void clear() { std::fill(line.begin(), line.end(), 0.f); for (auto &q : z) q.fill(0); lp = hp = 0; }
  float run(float x, float turn) {
    const float back = float(length) + 2.2f * turn; const int k = int(back); const float f = back - float(k), a = line[size_t((at - k) & (Size - 1))], b = line[size_t((at - k - 1) & (Size - 1))]; float e = a + (b - a) * f;
    lp += (e - lp) * .42f; hp += (lp - hp) * .011f; e = lp - hp; const float o = e; float y = x - e * .74f; slot = (slot + 1) & 3; const size_t s = size_t(slot);
    for (auto &q : z) { const float d = q[s], v = y + coef * d; y = d - coef * v; q[s] = v; }   // (stretched all-passes: the chirp under about 5 kHz)
    at = (at + 1) & (Size - 1); line[size_t(at)] = y; return o;
  }
};
struct Key { int key = -1; float note = 60, velocity = 0, pressure = 0, bend = 0; bool down = false, held = false, sost = false; uint32_t age = 0; };

enum : int { C1, C1a, C1b, C1c, C2, C2a, C2b, C2c, C2w, C2p, C3, C3a, C3b, C3c, C3w, Ccut, Cres, Cin1, Cin2, Cin3, Cin4, Cin5, Cfa, Cfb, Cgain, Cam1, Cam2, Clin, Cexp, Cmx1, Cmx2, Cpl, Cpr, Crl, Crr, Cra, Crb, Cef, Cpre, Cwhite, Cpink, Cbrown, Cnoise, Cv2, Cv4, Cv6, Csh, Cvib, Cvel, Cout, Cslots, Coefs = 52 };

struct Arp final : VaultEngine {
  std::array<float, Arp2600Params> want{}, v{}; std::array<float, ArpSignals> o{}; std::array<int, Arp2600Params> from{};
  std::array<Vco, 3> vco; std::array<float, Coefs> c{}, dc{}; bool fresh = true, upperUsed = false;
  std::array<Key, 12> key; uint32_t ages = 0; bool sus = false, sost = false, port = true; float mod = 0, express = 1, expressed = 1;
  float cvTo = 0, cv = 0, upTo = 0, up = 0, velocity = .8f, press = 0, pressed = 0, slideTo = 0; bool gate = false, trigger = false;
  float lfo = 0, since = 0; bool lfoHigh = false; float clock = 0, held = 0, extWas = 0, trigLeft = 0; bool clockHigh = true, gateWas = false;
  float adsr = 0, ar = 0; bool attack = false;
  std::array<float, 4> z{}, y{}; float u0 = 0; std::array<float, 4> ef{}; float acA = 0, acB = 0, lag = 0, shLp = 0, b0 = 0, b1 = 0, b2 = 0, brown = 0; uint32_t rnd = 0x2600ABC;
  std::array<Half, 2> half; std::array<Spring, 2> spring; float springIn = 0, springHp = 0, turn = 0, dcL = 0, dcR = 0; bool reverbOn = false;
  float idle = 99, open = 0, loud = 0; int quietFor = 1 << 20; int lastNote = 60;
  Arp() { spring[0].length = 1640; spring[1].length = 2030; spring[1].coef = .58f; const float f[3] = {1.1f, -1.6f, .9f}; for (int k = 0; k < 3; ++k) vco[size_t(k)].off = f[k] / 1200; want.fill(0); for (int k = 0; k < Arp2600Params; ++k) want[size_t(k)] = vaultArp2600().param[k].def; clear(); }
  float random() { rnd ^= rnd << 13; rnd ^= rnd >> 17; rnd ^= rnd << 5; return float(int32_t(rnd)) * 4.6566129e-10f; }

  void set(int p, float x, bool now) override { if (p < 0 || p >= Arp2600Params) return; want[size_t(p)] = x; if (now || vaultArp2600().param[p].steps || vaultArp2600().param[p].notches) v[size_t(p)] = x; if (vaultArp2600().param[p].control == VcJack || p == Ar1Range || p == Ar2Range || p == Ar3Range) wires(); }
  void wires() { upperUsed = false; for (int k = 0; k < Arp2600Params; ++k) { from[size_t(k)] = AsNone; if (vaultArp2600().param[k].control != VcJack) continue; from[size_t(k)] = arpFrom(v.data(), k); upperUsed |= from[size_t(k)] == AsUpper; }
    for (auto &q : {std::pair{Ar1Range, Ar1KbdJ}, std::pair{Ar2Range, Ar2KbdJ}, std::pair{Ar3Range, Ar3KbdJ}}) if (place(q.first) == 1 && arpPlug(v.data(), q.second) < 0) from[size_t(q.second)] = AsNone; }   // (L F, KBD OFF)
  int place(int p) const { return vaultPlace(vaultArp2600().param[p], v[size_t(p)]); }

  // ---- the keyboard. One voice: the LAST key, the LOWest (the instrument's own) or the HIGHest. With UPPER VOICE in use the lowest
  // key is KBD CV and the highest UPPER VOICE, as on the 3620
  void on(int k, float note, float vel) override {
    Key *q = nullptr; for (auto &e : key) if (e.key == k) q = &e; const bool any = playing(); if (!q) for (auto &e : key) if (!e.down && !e.held) { q = &e; break; }
    if (!q) { q = &key[0]; for (auto &e : key) if (e.age < q->age) q = &e; }
    *q = Key{k, note, vel, 0, 0, true, false, false, ++ages}; velocity = vel; choose(!any); if (!any || place(ArTrig) == 1) trigger = true; gate = true; lastNote = int(std::lround(note));
  }
  bool playing() const { for (auto &e : key) if (e.down || e.held) return true; return false; }
  void choose(bool first) {
    const Key *low = nullptr, *high = nullptr, *last = nullptr; for (auto &e : key) if (e.down || e.held) { if (!low || e.note < low->note) low = &e; if (!high || e.note > high->note) high = &e; if (!last || e.age > last->age) last = &e; } if (!low) { gate = false; return; }
    const int how = place(ArPriority); const Key *k = upperUsed ? low : how == 0 ? last : how == 1 ? low : high; cvTo = (k->note + k->bend - 60) / 12; upTo = (high->note + high->bend - 60) / 12; press = last->pressure; const float t = arpPorta(v[ArPorta]); if (t <= 0 || !port) { cv = cvTo; up = upTo; } if (first) since = 0; lastNote = int(std::lround(k->note));
  }
  void drop(Key &e) { e = Key{}; choose(false); }
  void off(int k, float) override { for (auto &e : key) if (e.key == k && e.down) { e.down = false; if (sus || e.sost) e.held = true; else drop(e); } }
  void sustain(bool b) override { sus = b; if (!b) for (auto &e : key) if (e.held && !e.sost) drop(e); }
  void sostenuto(bool b) override { sost = b; for (auto &e : key) { const bool was = e.sost; e.sost = b && e.down; if (!b && was && e.held && !sus) drop(e); } }
  void portamento(bool b) override { port = b; }
  void touch(int k, float p) override { for (auto &e : key) if (k < 0 || e.key == k) e.pressure = p; if (playing()) { const Key *l = nullptr; for (auto &e : key) if ((e.down || e.held) && (!l || e.age > l->age)) l = &e; press = l->pressure; } }
  void bend(int k, float s) override { for (auto &e : key) if (k < 0 || e.key == k) e.bend = s; if (playing()) { const float a = cv, b = up; choose(false); if (arpPorta(v[ArPorta]) > 0 && port) { cv = a; up = b; } } }
  void slide(int, float x) override { slideTo = x; }
  void wheel(float x) override { mod = x; }
  void expression(float x) override { express = x; }
  void letGo() override { sus = false; for (auto &e : key) e = Key{}; gate = false; }
  void quiet() override { letGo(); adsr = ar = 0; attack = false; open = 0; idle = 99; quietFor = 1 << 20; z.fill(0); y.fill(0); u0 = 0; ef.fill(0); for (auto &h : half) h.clear(); for (auto &s : spring) s.clear(); dcL = dcR = springIn = springHp = 0; o.fill(0); }
  void clear() override { quiet(); for (int k = 0; k < 3; ++k) vco[size_t(k)].clear(.11f + .31f * float(k)); rnd = 0x2600ABC; lfo = clock = 0; clockHigh = true; gateWas = false; held = 0; cv = up = cvTo = upTo = 0; mod = press = pressed = slideTo = 0; express = expressed = 1; port = true; sost = false; v = want; wires(); fresh = true; }

  void coefficients() {
    std::array<float, Coefs> n{}; const auto &p = v; const float tune = float(arpNotch(v[ArTune]) - ArpNotches / 2) / 1200 * 1.6667f;   // (TUNING: a semitone each way)
    auto osc = [&](int k, int freq, int fine, int range) { auto &q = vco[size_t(k)]; q.walk += random() * 2.2e-6f - q.walk * 8e-4f; const float f = arpFine(p[size_t(fine)]); return place(range) ? std::log2(arpLowHz(p[size_t(freq)]) * T) + f : std::log2(261.6256f * T) + float(arpNotch(p[size_t(freq)]) - ArpUnison) / 12 + f + tune + q.off + q.walk; };
    n[C1] = osc(0, Ar1Freq, Ar1Fine, Ar1Range); n[C2] = osc(1, Ar2Freq, Ar2Fine, Ar2Range); n[C3] = osc(2, Ar3Freq, Ar3Fine, Ar3Range);
    const int fm[3][3] = {{Ar1Sh, Ar1Adsr, Ar1Fm}, {Ar2Sh, Ar2Adsr, Ar2Fm}, {Ar3Sh, Ar3Adsr, Ar3Fm}}, at[3] = {C1a, C2a, C3a}; for (int k = 0; k < 3; ++k) { n[size_t(at[k])] = arpTaper(p[size_t(fm[k][0])]); n[size_t(at[k] + 1)] = arpTaper(p[size_t(fm[k][1])]) * .455f; n[size_t(at[k] + 2)] = arpTaper(p[size_t(fm[k][2])]) * .213f; }   // (100K, 220K, 470K)
    n[C2w] = .1f + .8f * p[Ar2Pw]; n[C3w] = .1f + .8f * p[Ar3Pw]; n[C2p] = p[Ar2Pwm] * .1f;
    n[Ccut] = 10 * p[ArCut] + arpFine(p[ArCutFine]) + slideTo * 2 - 3 * p[ArVelVcf] * (1 - velocity); const float r = p[ArRes]; n[Cres] = MostK * r / (1 + .657f * r * (1 - r));   // (100K, loaded with 150)
    for (int k = 0; k < 5; ++k) n[size_t(Cin1 + k)] = arpTaper(p[size_t(ArIn1 + k)]) / Pair; n[Cfa] = p[ArCutAdsr]; n[Cfb] = p[ArCutFm];
    n[Cgain] = p[ArGain]; n[Cam1] = arpTaper(p[ArAmp1]) / Pair; n[Cam2] = -arpTaper(p[ArAmp2]) / Pair; n[Clin] = p[ArAmpLin] * .1f; n[Cexp] = p[ArAmpExp]; n[Cmx1] = arpTaper(p[ArMix1]) * .85f; n[Cmx2] = arpTaper(p[ArMix2]) * .85f;
    const float pan = p[ArPan]; n[Cpl] = std::min(1.f, 1.18f * std::sqrt(std::max(0.f, 1 - pan))); n[Cpr] = std::min(1.f, 1.18f * std::sqrt(pan)); n[Crl] = p[ArRevL]; n[Crr] = p[ArRevR];
    n[Cra] = p[ArRingA]; n[Crb] = p[ArRingB]; n[Cef] = p[ArEf] * 8; n[Cpre] = arpTaper(p[ArPreGain]) * (place(ArPreRange) == 0 ? 10.f : place(ArPreRange) == 1 ? 100.f : 1000.f);
    const float w = p[ArColour]; n[Cwhite] = std::max(0.f, w * 2 - 1); n[Cpink] = 1 - std::fabs(w * 2 - 1); n[Cbrown] = std::max(0.f, 1 - w * 2); n[Cnoise] = arpTaper(p[ArNoise]) * 40;
    n[Cv2] = p[ArVp2]; n[Cv4] = p[ArVp4]; n[Cv6] = p[ArVp6]; n[Csh] = p[ArShLevel]; n[Cvib] = std::min(1.f, p[ArVibDepth] * p[ArVibDepth] + mod * mod * .6f) * .1f; n[Cvel] = 1 - p[ArVelVca] * (1 - velocity * velocity);
    const float vol = v[ArVolume]; n[Cout] = vol * vol * 1.5625f * expressed * .19f;
    if (fresh) { c = n; dc.fill(0); fresh = false; } else for (int k = 0; k < Coefs; ++k) dc[size_t(k)] = (n[size_t(k)] - c[size_t(k)]) / float(2 * N);
  }

  bool render(float *l, float *r) override {
    const bool keys = playing(); if (!keys && quietFor > 4096) { v = want; return false; }
    if (quietFor) { if (quietFor > 4096) { fresh = true; } }
    for (size_t k = 0; k < v.size(); ++k) v[k] += (want[k] - v[k]) * (std::fabs(want[k] - v[k]) < 1e-4f ? 1.f : .14f);
    expressed += (express - expressed) * .1f; pressed += (press - pressed) * .03f; coefficients();
    // a patch that plays by itself plays while somebody plays, and some moments more: silence has to come after STOP
    const bool self = place(ArGateFrom) == 1 || place(ArManual) == 1 || place(ArRepeat) == 2; if (keys) idle = 0; else if (self || (adsr < .03f && ar < .03f)) idle += Dt; const float openTo = idle < .9f ? 1.f : 0.f;
    const float glide = arpPorta(v[ArPorta]) > 0 && port ? 1 - std::exp(-T / arpPorta(v[ArPorta])) : 1.f, ka = 1 - std::exp(-T / arpAttack(v[ArA])), kd = 1 - std::exp(-T / arpDecay(v[ArD])), kr = 1 - std::exp(-T / arpDecay(v[ArR])), sustainAt = 10 * v[ArS], kAa = 1 - std::exp(-T / arpArTime(v[ArArA])), kAr = 1 - std::exp(-T / arpArTime(v[ArArR])), kLag = 1 - std::exp(-T / arpLagTime(v[ArLag]));
    const float lfoStep = arpLfoHz(v[ArLfo]) * T, clockStep = arpClockHz(v[ArShRate]) * T, delay = 2.5f * v[ArVibDelay]; const int repeat = place(ArRepeat); const bool byClock = place(ArGateFrom) == 1, manual = place(ArManual) == 1, ring = place(ArRingMode) == 1, old = place(ArType) == 0, extClock = from[ArClockJ] != AsClock;
    const bool springs = v[ArRevL] > .001f || v[ArRevR] > .001f || reverbUsed(); if (!springs && reverbOn) for (auto &s : spring) s.clear(); reverbOn = springs; const bool swBack = from[ArSwCJ] != AsNone;
    o[AsMinus] = -10; o[AsPlus] = 10; o[AsNone] = 0; o[AsPlug] = 0; o[AsVelocity] = velocity * 10; o[AsPressure] = pressed * 10; auto in = [&](int jack) { return o[size_t(from[size_t(jack)])]; }; float energy = 0, most = 0;
    for (int i = 0; i < N; ++i) {
      float hl[2], hr[2];
      for (int s = 0; s < 2; ++s) {
        for (int k = 0; k < Coefs; ++k) c[size_t(k)] += dc[size_t(k)];
        // keyboard, its LFO, the delayed vibrato
        cv += (cvTo - cv) * glide; up += (upTo - up) * glide; since += T; lfo += lfoStep; if (lfo >= 1) lfo -= 1; const float lt = std::fabs(lfo - .5f) * 4 - 1, sn = lt * (1.5f - .5f * lt * lt), grown = delay < .002f ? 1.f : std::clamp(since * 2 / delay - 1, 0.f, 1.f);
        o[AsLfoTri] = lt * 5; o[AsLfoSquare] = lfo < .5f ? 10.f : 0.f; o[AsVibrato] = sn * 3 * std::max(grown, mod); const float vib = in(ArVibJ) * c[Cvib]; o[AsKbd] = cv + vib; o[AsUpper] = up + vib;
        // oscillators
        auto d = [&](int base, int kbd, int a, int b, int e) { return std::min(.45f, exp2f_(c[size_t(base)] + in(kbd) + in(a) * c[size_t(base + 1)] + in(b) * c[size_t(base + 2)] + in(e) * c[size_t(base + 3)])); };
        const float d1 = d(C1, Ar1KbdJ, Ar1ShJ, Ar1AdsrJ, Ar1FmJ), d2 = d(C2, Ar2KbdJ, Ar2ShJ, Ar2AdsrJ, Ar2FmJ), d3 = d(C3, Ar3KbdJ, Ar3ShJ, Ar3AdsrJ, Ar3FmJ), w2 = c[C2w] + in(Ar2PwmJ) * c[C2p];
        vco[0].step(d1, .5f, false); vco[1].step(d2, w2, true); vco[2].step(d3, c[C3w], false); o[As1Saw] = vco[0].saw; o[As1Square] = vco[0].pulse; o[As2Saw] = vco[1].saw; o[As2Pulse] = vco[1].pulse; o[As2Tri] = vco[1].tri; o[As2Sine] = vco[1].sine; o[As3Saw] = vco[2].saw; o[As3Pulse] = vco[2].pulse;
        // noise: white, pink, red along one slider; LEVEL drives it into its rails
        const float w = random(); b0 += (w - b0) * .0075f; b1 += (w - b1) * .07f; b2 += (w - b2) * .45f; brown += (w - brown) * .00105f; o[AsNoise] = std::clamp((w * c[Cwhite] + (b0 * 6.f + b1 * 1.9f + b2 * .55f) * c[Cpink] + brown * 26 * c[Cbrown]) * c[Cnoise], -10.f, 10.f);
        // the clock: sample and hold, the electronic switch
        clock += clockStep; if (clock >= 1) clock -= 1; o[AsClock] = clock < .5f ? 10.f : 0.f; const float e = extClock ? in(ArClockJ) : o[AsClock]; const bool h = clockHigh ? e > 1.5f : e > 3; shLp += (o[AsNoise] - shLp) * .23f; if (h && !clockHigh) held = (from[ArShJ] == AsNoise ? shLp * 1.8f : in(ArShJ)) * c[Csh]; clockHigh = h; o[AsSh] = held;
        const bool first = o[AsClock] > 5; if (swBack) { const float x = in(ArSwCJ); o[AsSwA] = first ? x : 0; o[AsSwB] = first ? 0 : x; o[AsSwC] = x; } else o[AsSwC] = first ? in(ArSwAJ) : in(ArSwBJ);
        // ring modulator: the product over five volts. AUDIO parts it from what stands still
        { float a = in(ArRingAJ) * c[Cra], b = in(ArRingBJ) * c[Crb]; if (!ring) { acA += (a - acA) * .00013f; acB += (b - acB) * .00005f; a -= acA; b -= acB; } o[AsRing] = std::clamp(a * 11 * tanh_(b * (1 / 11.f)) * .2f + b * .001f, -13.f, 13.f); }
        o[AsPreamp] = in(ArPreJ) == 0 ? 0 : 13 * tanh_(in(ArPreJ) * c[Cpre] * (1 / 13.f)); { float x = std::fabs(in(ArEfJ)) * c[Cef]; for (float &q : ef) { q += (x - q) * .0042f; x = q; } o[AsFollower] = std::min(10.f, ef[3]); }
        // voltage processors
        o[AsInv1] = std::clamp(-(in(ArVp1J) + in(ArVp3J) + in(ArVp2J) * c[Cv2] + in(ArVp4J) * c[Cv4]), -13.f, 13.f); o[AsInv2] = std::clamp(-(in(ArVp5J) + in(ArVp6J) * c[Cv6]), -13.f, 13.f); lag += (in(ArLagJ) - lag) * kLag; o[AsLag] = lag;
        // gate, trigger, envelopes
        bool g = byClock ? in(ArGateJ) > 3 : gate; if (!byClock) { const bool beat = lfo < .5f; if (repeat == 1) g = g && beat; else if (repeat == 2) g = beat; } g |= manual; const bool hit = trigger && !byClock; trigger = false; if (g && (!gateWas || hit)) { attack = true; trigLeft = .0005f; } gateWas = g; trigLeft -= T; o[AsGate] = g ? 10.f : 0.f; o[AsTrig] = trigLeft > 0 ? 10.f : 0.f;
        if (!g) { attack = false; adsr += (0 - adsr) * kr; ar += (0 - ar) * kAr; } else { if (attack) { adsr += (28.4f - adsr) * ka; if (adsr >= 10) { adsr = 10; attack = false; } } else adsr += (sustainAt - adsr) * kd; ar += (10 - ar) * kAa; } o[AsAdsr] = adsr; o[AsAr] = ar;
        // the filter: four poles round a loop, a transistor pair at its door (4012: a ladder, its pairs one over the other; 4072: four alike, and closed over 12 kHz)
        { float hz = 10 * exp2f_(c[Ccut] + in(ArCutKbdJ) + in(ArCutAdsrJ) * c[Cfa] + in(ArCutFmJ) * c[Cfb]); if (!old) { const float q = hz * (1 / Top4072), q4 = q * q * q * q; hz = q > 30 ? Top4072 : hz / std::sqrt(std::sqrt(1 + q4)); } hz = std::clamp(hz, 1.f, 32000.f);
          const float gg = tan_(3.14159265f * hz * T), x = in(ArIn1J) * c[Cin1] + in(ArIn2J) * c[Cin2] + in(ArIn3J) * c[Cin3] + in(ArIn4J) * c[Cin4] + in(ArIn5J) * c[Cin5] + w * 4e-6f, k = c[Cres]; float P = 1, S = 0;
          if (old) {   // each pole: what the pair before lets through, less what its own does
            float t[4]; for (int n = 0; n < 4; ++n) t[n] = bent(y[size_t(n)]); for (int n = 0; n < 4; ++n) { const float q = 1 / (1 + gg * t[n]), m = gg * (n ? t[n - 1] : bent(u0)) * q; P *= m; S = S * m + z[size_t(n)] * q; }
            const float out = (P * x + S) / (1 + k * P * t[3]); u0 = x - k * t[3] * out; float from = u0 * bent(u0); for (int n = 0; n < 4; ++n) { const float q = (z[size_t(n)] + gg * from) / (1 + gg * t[n]); z[size_t(n)] = 2 * q - z[size_t(n)]; y[size_t(n)] = q; from = q * t[n]; } o[AsVcf] = std::clamp(Pair * from, -13.f, 13.f);
          } else {     // each pole: a pair over the difference
            float m[4]; for (int n = 0; n < 4; ++n) { const float t = gg * bent(((n ? y[size_t(n - 1)] : u0) - y[size_t(n)]) * 1.05f), q = 1 / (1 + t); m[n] = t * q; P *= m[n]; S = S * m[n] + z[size_t(n)] * q; }
            float out = (P * x + S) / (1 + k * P); for (int t = 0; t < 2; ++t) { const float u = tanh_(x - k * out); out -= (out - P * u - S) / (1 + P * k * (1 - u * u)); }   // (the pair at its door, round the loop: two steps of Newton's)
            u0 = tanh_(x - k * out); float from = u0; for (int n = 0; n < 4; ++n) { const float q = z[size_t(n)] + m[n] * (from - z[size_t(n)]); z[size_t(n)] = 2 * q - z[size_t(n)]; y[size_t(n)] = from = q; } o[AsVcf] = std::clamp(Pair * from, -13.f, 13.f);
          } }
        // the amplifier: INITIAL GAIN, LINEAR and EXPONENTIAL add up
        { const float ex = in(ArAmpExpJ) * c[Cexp], gain = std::max(0.f, (c[Cgain] + std::max(-1.f, in(ArAmpLinJ) * c[Clin])) + (ex > .05f ? exp2f_((std::min(ex, 11.f) - 10) * 1.6609640f) - 1e-5f : 0.f)), a = in(ArAmp1J) * c[Cam1] + in(ArAmp2J) * c[Cam2]; o[AsVca] = std::clamp((Pair * tanh_(a) + .012f) * gain, -13.f, 13.f); }
        // mixer, pan, what is put in beside them
        const float m = in(ArMix1J) * c[Cmx1] + in(ArMix2J) * c[Cmx2]; o[AsMix] = 12 * tanh_(m * (1 / 12.f)); const float p = in(ArPanJ); o[AsLeft] = p * c[Cpl] + in(ArLeftJ) * .6f + (from[ArRevJ] == AsNone ? 0 : springL * c[Crl]); o[AsRight] = p * c[Cpr] + in(ArRightJ) * .6f + springR * c[Crr]; hl[s] = o[AsLeft]; hr[s] = o[AsRight];
      }
      if (springs) { const float x = in(ArRevJ); springIn += (x - springIn) * .72f; springHp += (springIn - springHp) * .0114f; turn += 1.1e-4f; if (turn >= 1) turn -= 1; const float a = std::sin(turn * 6.2831853f), d = 10 * tanh_((springIn - springHp) * .1f), p = spring[0].run(d, a), q = spring[1].run(d, -a); springL = (p * .9f + q * .35f) * 1.3f; springR = (q * .9f - p * .45f) * 1.3f; o[AsReverb] = p + q; } else springL = springR = o[AsReverb] = 0;
      float a = half[0].put(hl[0], hl[1]), b = half[1].put(hr[0], hr[1]); dcL += (a - dcL) * .0012f; dcR += (b - dcR) * .0012f; a -= dcL; b -= dcR; open += (openTo - open) * (openTo > open ? .02f : .00012f);
      const float g = c[Cout] * c[Cvel] * open; a *= g; b *= g; if (!std::isfinite(a + b)) { quiet(); std::fill(l, l + N, 0.f); std::fill(r, r + N, 0.f); return true; } l[i] = a; r[i] = b; energy += a * a + b * b; most = std::max(most, std::fabs(a) + std::fabs(b));
    }
    loud += (std::min(1.f, std::sqrt(energy / N) * 3) - loud) * .2f; quietFor = keys || most > 1e-5f || idle < 1 ? 0 : quietFor + N; return true;
  }
  float springL = 0, springR = 0;
  bool reverbUsed() const { for (int k = 0; k < Arp2600Params; ++k) if (from[size_t(k)] == AsReverb) return true; return false; }
  void view(VaultState::View &q) const override { q.voice.fill(0); q.note.fill(-1); if (playing() || loud > .002f) { q.voice[0] = std::max(loud, playing() ? .06f : 0.f); q.note[0] = int8_t(std::clamp(lastNote, 0, 127)); if (upperUsed && playing()) { int high = lastNote; for (auto &e : key) if (e.down || e.held) high = std::max(high, int(std::lround(e.note))); if (high != lastNote) { q.voice[1] = q.voice[0]; q.note[1] = int8_t(std::clamp(high, 0, 127)); } } } }
};
} // namespace
std::unique_ptr<VaultEngine> vaultArp2600Engine() { return std::make_unique<Arp>(); }
} // namespace amalthea
