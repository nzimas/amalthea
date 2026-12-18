// SPDX-License-Identifier: GPL-3.0-or-later
// UNIVERSE's filters and shapers, and what makes time and space (universe_mod.hpp).
#include "universe_mod.hpp"
namespace amalthea {
namespace uni {
namespace {
alignas(16) const float Silence[N]{};
inline const float *some(const float *x) { return x ? x : Silence; }

struct Ladder final : Mod {
  float s[4]{}, gg = 0, fb = 0;
  void run() override {
    float b[N]; const float *x = some(au(0, b)); float *o = ao(0), *q = ao(1); const float g = std::tan(Pi * clampf(V(0) * std::exp2(cv(1) * 5), 16, 17000) / Sr), G = g / (1 + g); if (gg == 0) gg = G;
    const float k = V(1) * 4.15f, dr = .5f + V(2) * V(2) * 5, mk = (1 + k * .45f) / std::max(1.f, dr * .75f), st = (G - gg) / N;
    for (int i = 0; i < N; ++i) {
      gg += st; const float G1 = 1 - gg, S = G1 * (gg * gg * gg * s[0] + gg * gg * s[1] + gg * s[2] + s[3]), G4 = gg * gg * gg * gg; float u = tanhish((x[i] * dr - k * S) / (1 + k * G4)), y = u, y2 = 0;
      for (int j = 0; j < 4; ++j) { const float v = (y - s[j]) * gg; y = v + s[j]; s[j] = y + v; if (j == 1) y2 = y; }
      o[i] = y * mk; q[i] = (y2 - y) * mk * 1.6f;
    }
    gg = G;
  }
};
struct Multi final : Mod {
  Svf a, c;
  void run() override {
    float b[N]; const float *x = some(au(0, b)); const float f = clampf(V(0) * std::exp2(cv(1) * 5), 16, 17000), q = .6f + std::exp2(V(1) * 5.6f) - 1, t = 1 / std::sqrt(std::max(1.f, q * .7f)); a.set(f, q); c.set(clampf(f * std::exp2(V(2) * 2), 16, 17000), q);
    float *o0 = ao(0), *o1 = ao(1), *o2 = ao(2), *o3 = ao(3);
    for (int i = 0; i < N; ++i) { float l, p, h2, l2, p2, h3; a.run(x[i] * t, l, p, h2); c.run(x[i] * t, l2, p2, h3); a.ic1 = clampf(a.ic1, -6, 6); c.ic1 = clampf(c.ic1, -6, 6); o0[i] = tanhish(l); o1[i] = tanhish(p2); o2[i] = tanhish(h2); o3[i] = tanhish(l + h3); }
  }
};
struct Bank final : Mod {
  Bands<8> f; bool on = false; alignas(16) float g[8]{};
  void run() override {
    if (!on) { on = true; static const float hz[] = {80, 160, 320, 640, 1250, 2500, 5000, 10000}; for (int k = 0; k < 8; ++k) f.set(k, hz[k], 2.6f); }
    float b[N]; const float *x = some(au(0, b)); float *a = ao(0), *o = ao(1), *e = ao(2); for (int k = 0; k < 8; ++k) g[k] += (4 * V(k) * V(k) - g[k]) * .3f;
    for (int i = 0; i < N; ++i) { alignas(16) float y[8]; f.run(x[i], y); for (int k = 0; k < 8; ++k) y[k] *= g[k]; const float od = y[0] + y[2] + y[4] + y[6], ev = y[1] + y[3] + y[5] + y[7]; a[i] = od + ev; o[i] = od * 1.3f; e[i] = ev * 1.3f; }
  }
};
struct Vowel final : Mod {
  Bands<4> f;
  void run() override {
    static const float t[5][4] = {{700, 1150, 2500, 3400}, {480, 1750, 2450, 3400}, {280, 2150, 2900, 3700}, {430, 820, 2450, 3300}, {320, 680, 2300, 3200}};
    const float v = V(0) * 4; const int a = std::min(3, int(v)); const float m = v - float(a), s = std::exp2((.5f - V(1)) * 1.6f); for (int k = 0; k < 4; ++k) f.set(k, (t[a][k] + (t[a + 1][k] - t[a][k]) * m) * s, 2 + V(2) * 22);
    float b[N]; const float *x = some(au(0, b)); float *o = ao(0); const float mx = V(3), g = 1.2f + V(2) * 1.6f;
    for (int i = 0; i < N; ++i) { alignas(16) float y[4]; f.run(x[i], y); o[i] = x[i] * (1 - mx) + (y[0] + y[1] * .7f + y[2] * .4f + y[3] * .2f) * g * mx; }
  }
};
struct Lpg final : Mod {
  float e = 0, s1 = 0, s2 = 0, ping = 0;
  void run() override {
    float b[N]; const float *x = some(au(0, b)); float *o = ao(0); if (edge[2]) ping = 1; const float aim = clampf(V(0) + (has(1) ? clampf(cv(1), 0, 1.5f) * V(1) : 0) + ping * V(1), 0, 1.2f), was = e;
    e += (aim - e) * (aim > e ? .6f : coefBlock(V(2) * (.5f + 1.2f * (1 - std::min(1.f, e))))); if (ping > 0 && e > .85f * ping * V(1)) ping = 0;
    const float st = (e - was) / N, c = V(3); float v = was;
    for (int i = 0; i < N; ++i) { v += st; const float w = clampf(v, 0, 1), k = clampf(.004f + w * w * .9f, 0, .95f); s1 += (x[i] - s1) * k; s2 += (s1 - s2) * k; o[i] = (x[i] * (1 - c) + s2 * c) * w * (1 - c * .3f + .3f * c); }
  }
};
struct Folder final : Mod {
  float z = 0, d0 = 0, sy = 0;
  void run() override {
    float b[N]; const float *x = some(au(0, b)); float *o = ao(0); const float g = .25f + V(0) * V(0) * 2.2f, k = 1 - V(2) * .85f, l = V(3); sy += (V(1) * .25f - sy) * .1f;
    for (int i = 0; i < N; ++i) { const float y = sinw(x[i] * g + sy + 16); z += (y - z) * k; d0 += (z - d0) * .0008f; o[i] = (z - d0) * l; }
  }
};
struct Ring final : Mod {
  float ph = 0, inc = 0, z = 0;
  void run() override {
    float b1[N], b2[N]; const float *x = some(au(0, b1)), *c = au(1, b2); float *o = ao(0), *q = ao(1); const float to = V(0) / Sr, di = V(1), m = V(2), st = (to - inc) / N;
    for (int i = 0; i < N; ++i) { inc += st; ph += inc; if (ph >= 1) ph -= 1; const float s = sinp(ph), k = c ? c[i] : s, r0 = x[i] * k * 1.4f, dd = (std::fabs(x[i] + k) - std::fabs(x[i] - k)) * .6f, w = r0 + (dd - r0) * di; z += (w - z) * .85f; o[i] = x[i] * (1 - m) + z * m; q[i] = s; }
    inc = to;
  }
};
struct Meld final : Mod {
  float z = 0;
  void run() override {
    float b1[N], b2[N]; const float *x = some(au(0, b1)), *y = some(au(1, b2)); float *o = ao(0); const int a = int(V(0)); const float t = V(1), ga = .3f + V(2) * V(2) * 4, gb = .3f + V(3) * V(3) * 4;
    for (int i = 0; i < N; ++i) {
      const float p = tanhish(x[i] * ga), q = tanhish(y[i] * gb); float w = 0;
      switch (a) {
        case 0: w = p * (1 - t) + q * t; break;
        case 1: w = sinw((p + q + p * q * .25f) * (.08f + t * .9f) + 8); break;
        case 2: { const float s = q + p * 2, u = q - p * 2; w = tanhish((std::fabs(s) - std::fabs(u)) * (.25f + t * 1.6f)); break; }
        case 3: { const float k = p * q * (1 + t * 8); w = k / (1 + std::fabs(k)) * 1.3f; break; }
        case 4: { const int32_t i1 = int32_t(p * 32000), i2 = int32_t(q * 32000); const float e = float(int16_t(i1 ^ i2)) / 32768; w = (p + q) * .5f * (1 - t) + e * t; break; }
        default: { const float big = p > q ? p : q, alt = std::fabs(p) > std::fabs(q) ? p : q; w = t < .5f ? big + (alt - big) * t * 2 : alt + ((p > q ? p : -q) - alt) * (t * 2 - 1); break; }
      }
      z += (w - z) * .8f; o[i] = z;
    }
  }
};
struct Shifter final : Mod {   // two chains of all-passes, 90 degrees apart
  float x1[8]{}, x2[8]{}, y1[8]{}, y2[8]{}, ph = 0, inc = 0, fb = 0, last = 0;
  void run() override {
    static const float c[8] = {.6923878f * .6923878f, .9360654322959f * .9360654322959f, .9882295226860f * .9882295226860f, .9987488452737f * .9987488452737f, .4021921162426f * .4021921162426f, .8561710882420f * .8561710882420f, .9722909545651f * .9722909545651f, .9952884791278f * .9952884791278f};
    float b[N]; const float *x = some(au(0, b)); float *up = ao(0), *dn = ao(1); const float k = V(0), to = (k < 0 ? -1.f : 1.f) * std::fabs(k * k * k) * 2400 / Sr, f = V(1) * .85f, m = V(2), st = (to - inc) / N;
    for (int i = 0; i < N; ++i) {
      const float in = x[i] + tanhish(fb) * f; float p = in, q = last; last = in;
      for (int j = 0; j < 4; ++j) { const float y = c[j] * (p + y2[j]) - x2[j]; x2[j] = x1[j]; x1[j] = p; y2[j] = y1[j]; y1[j] = y; p = y; }
      for (int j = 4; j < 8; ++j) { const float y = c[j] * (q + y2[j]) - x2[j]; x2[j] = x1[j]; x1[j] = q; y2[j] = y1[j]; y1[j] = y; q = y; }
      inc += st; ph = wrap(ph + inc); const float s = sinp(ph), co = sinp(ph >= .75f ? ph - .75f : ph + .25f), u = q * co - p * s, d0 = q * co + p * s; fb = u; up[i] = x[i] * (1 - m) + u * m; dn[i] = x[i] * (1 - m) + d0 * m;
    }
    inc = to;
  }
};
struct Crush final : Mod {
  float c = 1, v = 0;
  void run() override { float b[N]; const float *x = some(au(0, b)); float *o = ao(0); const float st = V(0) / Sr, q = std::exp2(V(1) - 1), m = V(2); for (int i = 0; i < N; ++i) { c += st; if (c >= 1) { c -= 1; v = std::floor(x[i] * q + .5f) / q; } o[i] = x[i] * (1 - m) + v * m; } }
};
struct Comb final : Mod {
  Line d; float len = 0, z = 0;
  Comb() { d.make(.15f); }
  void run() override { float b[N]; const float *x = some(au(0, b)); float *o = ao(0); const float to = clampf(Sr / hzOf(octs(0, 1)), 2, 6000), f = V(1) * .985f, k = 1 - V(2) * .92f, m = V(3); if (len == 0) len = to;
    for (int i = 0; i < N; ++i) { len += (to - len) * .002f; z += (d.tap(len) - z) * k; const float w = tanhish(x[i] * .7f + z * f); d.push(w); o[i] = x[i] * (1 - m) + w * m; } }
};
struct Phaser final : Mod {
  float ph = 0, z[2][8]{}, fb[2]{};
  void run() override { float b[N]; const float *x = some(au(0, b)); ph = wrap(ph + V(0) / Cr); const float m = V(4) * .5f, f = V(3) * .9f;
    for (int c = 0; c < 2; ++c) { float *o = ao(c); const float hz = 120 * std::exp2(clampf(V(2) + V(1) * .4f * sinw(ph + float(c) * .25f), 0, 1) * 6.2f), t = std::tan(Pi * std::min(hz, 14000.f) / Sr), a = (t - 1) / (t + 1);
      for (int i = 0; i < N; ++i) { float y = x[i] + fb[c] * f; for (float &q : z[c]) { const float w = y - a * q, u = a * w + q; q = w; y = u; } fb[c] = tanhish(y); o[i] = x[i] * (1 - m) + y * m; } } }
};
struct Chorus final : Mod {
  Line d[2]; float ph = 0, p2 = 0, z[2]{};
  Chorus() { d[0].make(.05f); d[1].make(.05f); }
  void run() override { float b1[N], b2[N]; const float *x = some(au(0, b1)), *y = au(1, b2); if (!y) y = x; float *L = ao(0), *R = ao(1); const float i1 = V(0) / Sr, i2 = V(0) * 7.3f / Sr, dp = V(1) * 180, m = V(2);
    for (int i = 0; i < N; ++i) { ph = wrap(ph + i1); p2 = wrap(p2 + i2); d[0].push(x[i]); d[1].push(y[i]); const float a = sinp(ph), c = sinw(ph + .33f), e = sinw(ph + .67f), f = sinp(p2) * .12f;
      z[0] += ((d[0].tap(420 + dp * (a + f)) + d[0].tap(560 + dp * (c - f)) + d[1].tap(700 + dp * e)) * .5f - z[0]) * .6f; z[1] += ((d[1].tap(440 + dp * (c + f)) + d[1].tap(590 + dp * (e - f)) + d[0].tap(680 + dp * a)) * .5f - z[1]) * .6f; L[i] = x[i] * (1 - m) + z[0] * m; R[i] = y[i] * (1 - m) + z[1] * m; } }
};
struct Drive final : Mod {
  float z = 0, dc = 0;
  void run() override { float b[N]; const float *x = some(au(0, b)); float *o = ao(0); const int t = int(V(0)); const float g = 1 + V(1) * V(1) * 40, bi = V(2) * .5f, k = lpCoef(V(3)), l = V(4) / std::sqrt(1 + V(1) * 2);
    for (int i = 0; i < N; ++i) { float y = x[i] * g + bi; switch (t) { case 0: y = y > 0 ? tanhish(y) : tanhish(y * .7f) * 1.1f; break; case 1: y = y / (1 + std::fabs(y)) * 1.15f; break; case 2: y = clampf(tanhish(y * 3) * 1.2f, -.9f, .7f); break; default: y = sinw(y * .16f + 16); break; } dc += (y - dc) * .0006f; z += (y - dc - z) * k; o[i] = z * l; } }
};
const int8_t chords[12][5] = {{0, 12, 24, 0, 12}, {0, 7, 12, 19, 24}, {0, 7, 12, 15, 19}, {0, 7, 10, 15, 19}, {0, 10, 14, 15, 19}, {0, 5, 7, 12, 17}, {0, 7, 12, 16, 19}, {0, 7, 11, 16, 19}, {0, 1, 13, 14, 26}, {0, 6, 14, 20, 28}, {0, 12, 19, 22, 28}, {0, 6, 12, 18, 25}};
struct Chord final : Mod {
  Line d[5]; float z[5]{}, len[5]{}, dc[5]{};
  Chord() { for (auto &x : d) x.make(.12f); }
  void run() override {
    float b[N]; const float *x = some(au(0, b)); float *L = ao(0), *R = ao(1); const float f0 = octs(0, 1), t60 = .15f * std::exp2(V(2) * 7), k = .06f + .9f * V(3) * V(3), m = V(4); const int8_t *ch = chords[std::clamp(int(V(1)), 0, 11)]; std::fill(L, L + N, 0.f); std::fill(R, R + N, 0.f);
    for (int v = 0; v < 5; ++v) { const float f = hzOf(f0 + float(ch[v]) / 12 + .002f * float(v)), to = clampf(Sr / f, 3, 5000), g = std::pow(.001f, 1 / (f * t60)), p = v & 1 ? .25f : .75f; if (len[v] == 0) len[v] = to;
      for (int i = 0; i < N; ++i) { len[v] += (to - len[v]) * .001f; z[v] += (d[v].tap(std::max(1.f, len[v] - (1 - k) / k)) - z[v]) * k; dc[v] += (z[v] - dc[v]) * .0006f; d[v].push(tanhish(x[i] * .4f + (z[v] - dc[v]) * g)); L[i] += z[v] * p; R[i] += z[v] * (1 - p); } }
    for (int i = 0; i < N; ++i) { L[i] = x[i] * (1 - m) + L[i] * m * .9f; R[i] = x[i] * (1 - m) + R[i] * m * .9f; }
  }
};
struct Vocoder final : Mod {
  Bands<12> a, c; alignas(16) float e[12]{}; float ls = -1, lq = -1;
  void run() override {
    if (ls != V(0) || lq != V(1)) { ls = V(0); lq = V(1); for (int k = 0; k < 12; ++k) { const float hz = 110 * std::exp2(float(k) * .58f), q = 4 + 10 * V(1); a.set(k, hz, q); c.set(k, hz * std::exp2((V(0) - .5f) * 3), q); } }
    float b1[N], b2[N]; const float *x = some(au(0, b1)), *y = some(au(1, b2)); float *o = ao(0); const float k = coef(V(2)), up = std::min(1.f, k * 4), l = V(3) * 9;
    for (int i = 0; i < N; ++i) { alignas(16) float p[12], q[12]; a.run(x[i], p); c.run(y[i], q); float s = 0; for (int j = 0; j < 12; ++j) { const float v = std::fabs(p[j]); e[j] += (v - e[j]) * (v > e[j] ? up : k); s += q[j] * e[j]; } o[i] = tanhish(s * l); }
  }
};

// ---------------------------------------------------------------- time and space
struct Echo final : Mod {
  Line d[2]; float len = 0, z[2]{}, hp[2]{}, w1 = 0, w2 = 0, wn = 0, wnTo = 0; int since = 0, beat = 0;
  Echo() { d[0].make(4.2f); d[1].make(4.2f); }
  void run() override {
    float b1[N], b2[N]; const float *x = some(au(0, b1)), *y = au(1, b2); if (!y) y = x; float *L = ao(0), *R = ao(1); ++since; if (edge[2]) { if (since > 20) beat = since; since = 0; }
    float t = V(0); if (has(2) && beat > 0) { const float bt = float(beat) / Cr; static const float q[] = {.25f, 1 / 3.f, .5f, .75f, 1, 1.5f, 2, 3, 4, 6, 8}; float best = bt; for (float m : q) if (std::fabs(std::log2(bt * m / t)) < std::fabs(std::log2(best / t))) best = bt * m; t = std::min(best, 4.f); }
    w1 = wrap(w1 + .6f / Cr); w2 = wrap(w2 + 4.7f / Cr); if (r.uni() < .01f) wnTo = r.bi(); wn += (wnTo - wn) * .01f; const float to = clampf(t * Sr * (1 + V(3) * (.006f * sinp(w1) + .0015f * sinp(w2) + .004f * wn)), 8, 180000), f = V(1) * 1.06f, k = lpCoef(15000 * std::exp2(-V(2) * 3.6f)), hk = lpCoef(20 + V(2) * 220), cr = V(4), m = V(5); if (len == 0) len = to;
    const float dr = 1 + V(2);
    for (int i = 0; i < N; ++i) { len += (to - len) * .00025f; const float a = d[0].tap(len), c = d[1].tap(len); const float s[2] = {a * (1 - cr) + c * cr, c * (1 - cr) + a * cr}, in[2] = {x[i], y[i]};
      for (int j = 0; j < 2; ++j) { z[j] += (s[j] - z[j]) * k; hp[j] += (z[j] - hp[j]) * hk; d[j].push(tanhish((in[j] * .9f * (j ? 1 - cr * .6f : 1) + (z[j] - hp[j]) * f) * dr) / dr); } L[i] = x[i] * (1 - m) + a * m; R[i] = y[i] * (1 - m) + c * m; }
  }
};
struct Plate final : Mod {   // Dattorro's tank
  Line pre, ap[4], ta[4], td[4]; float bw = 0, lp[2]{}, hp[2]{}, m1 = 0, m2 = 0, sz = 0, odd[14]{}; bool drawn = false;   // (odd: how far BEND takes each of its measures, this plate's own)
  Plate() { pre.make(.52f); for (auto &x : ap) x.make(.02f); for (auto &x : ta) x.make(.19f); for (auto &x : td) x.make(.37f); }
  static float all(Line &l, float len, float x, float g) { const float y = l.tap(len), w = x - g * y; l.push(w); return y + g * w; }
  static float alli(Line &l, int len, float x, float g) { const float y = l.at(len), w = x - g * y; l.push(w); return y + g * w; }
  void run() override {
    float b1[N], b2[N]; const float *x = some(au(0, b1)), *y = au(1, b2); if (!y) y = x; float *L = ao(0), *R = ao(1); const float s = .35f + V(1) * 1.55f; if (sz == 0) sz = s; const float dec = V(0) >= .995f ? 1.f : std::pow(.1f + V(0) * .895f, .55f), da = 1 - V(2) * .82f, lc = lpCoef(15 + V(5) * V(5) * 700), m = V(6), mo = V(4) * 22; const int pd = std::max(1, int(V(3) * Sr));
    if (!drawn) { drawn = true; for (float &x : odd) x = r.bi(); }
    // BEND: the tank's lengths and its diffusers leave Dattorro's numbers, each its own way; far on it feeds back past one
    const float bend = V(7); float z[8]; static const float d0[] = {995, 6590, 2664, 5240, 1345, 6240, 3930, 5500}; for (int k = 0; k < 8; ++k) z[k] = d0[k] * (bend > 0 ? std::exp2(bend * (odd[k] > 0 ? .3f * odd[k] : 3.2f * odd[k])) : 1.f);
    const float g1 = -.7f + bend * .55f * odd[8], g2 = .5f + bend * .45f * odd[9], dk = dec * (1 + .05f * bend * bend * V(0)), hot = bend > 0 ? 1.f : 0.f;
    m1 = wrap(m1 + .37f / Cr); m2 = wrap(m2 + .23f / Cr); const float a1 = mo * (1 + sinp(m1)), a2 = mo * (1 + sinp(m2));
    for (int i = 0; i < N; ++i) {
      sz += (s - sz) * .0001f; pre.push((x[i] + y[i]) * .5f); bw += (pre.at(pd) - bw) * .7f; float v = alli(ap[0], 210, bw, .75f); v = alli(ap[1], 158, v, .75f); v = alli(ap[2], 561, v, .625f); v = alli(ap[3], 410, v, .625f);
      float ra = td[3].tap(z[7] * sz), rb = td[1].tap(z[3] * sz); if (hot > 0) { ra = tanhish(ra * .5f) * 2; rb = tanhish(rb * .5f) * 2; } float p = v + ra * dk, q = v + rb * dk;
      p = all(ta[0], z[0] * sz + a1, p, g1); td[0].push(p); p = td[0].tap(z[1] * sz); lp[0] += (p - lp[0]) * da; hp[0] += (lp[0] - hp[0]) * lc; p = all(ta[1], z[2] * sz, (lp[0] - hp[0]) * dk, g2); td[1].push(p);
      q = all(ta[2], z[4] * sz + a2, q, g1); td[2].push(q); q = td[2].tap(z[5] * sz); lp[1] += (q - lp[1]) * da; hp[1] += (lp[1] - hp[1]) * lc; q = all(ta[3], z[6] * sz, (lp[1] - hp[1]) * dk, g2); td[3].push(q);
      const float l = td[2].tap(393 * sz) + td[2].tap(4400 * sz) - ta[3].tap(2830 * sz) + td[3].tap(2955 * sz) - td[0].tap(2950 * sz) - ta[1].tap(277 * sz) - td[1].tap(1578 * sz);
      const float rr = td[0].tap(522 * sz) + td[0].tap(5368 * sz) - ta[1].tap(1817 * sz) + td[1].tap(3956 * sz) - td[2].tap(3124 * sz) - ta[3].tap(496 * sz) - td[3].tap(179 * sz); L[i] = x[i] * (1 - m) + l * .42f * m; R[i] = y[i] * (1 - m) + rr * .42f * m;
    }
  }
};
struct Spring final : Mod {
  struct S { Line d; float z[24][4]{}, lp = 0, fb = 0, dc = 0; } s[2]; float w = 0;
  Spring() { s[0].d.make(.08f); s[1].d.make(.08f); }
  void run() override {
    float b[N]; const float *x = some(au(0, b)); float *o[2] = {ao(0), ao(1)}; w = wrap(w + .31f / Cr); const float f = .3f + V(0) * .62f, a = .35f + V(1) * .4f, k = .18f + V(2) * .55f, m = V(3), wb = 1 + .0025f * sinp(w);
    for (int c = 0; c < 2; ++c) { auto &q = s[c]; const float len = (c ? 1871.f : 1553.f) * wb * (1.25f - V(1) * .5f);
      for (int i = 0; i < N; ++i) { float y = x[i] * .6f - q.d.tap(len) * f; for (auto &z : q.z) { const float v = y - a * z[3], u = a * v + z[3]; z[3] = z[2]; z[2] = z[1]; z[1] = z[0]; z[0] = v; y = u; } q.lp += (y - q.lp) * k; q.dc += (q.lp - q.dc) * .006f; q.d.push(tanhish(q.lp - q.dc)); o[c][i] = x[i] * (1 - m) + (q.lp - q.dc) * 2.2f * m; } }
  }
};
struct Loop final : Mod {   // sound on sound: what is on the tape comes round, a little worn
  std::vector<float> t; int w = 0, size = 0; float z = 0, hp = 0, rec = 0, hd = 0, sx = 1, hf = 0; double half = 0;
  Loop() : t(size_t(31 * 44100), 0.f) {}
  void run() override {
    float b[N]; const float *x = some(au(0, b)); float *L = ao(0), *R = ao(1); const int n = std::clamp(int(V(0) * Sr), 2000, int(t.size()) - 1); if (w >= n) w = 0; const float su = V(1) * 1.005f, k = 1 - V(2) * V(2) * .75f, m = V(4), aim = has(1) ? (high[1] ? 1.f : 0.f) : 1.f; hf += (V(3) - hf) * .02f;
    for (int i = 0; i < N; ++i) {
      rec += (aim - rec) * .0015f; const float was = t[size_t(w)]; z += (was - z) * k; hp += (z - hp) * .0012f; const float edgeGain = std::min(1.f, float(std::min(w, n - w)) / 600.f); t[size_t(w)] = tanhish((z - hp) * su + x[i] * rec * edgeGain * .8f); if (++w >= n) w = 0;
      half += .5; if (half >= n) half -= n; const int p = int(half); const float lag = float((p - w + n) % n), join = std::min(1.f, std::min(lag, float(n) - lag) / 2000.f), slow = (t[size_t(p)] + (t[size_t((p + 1) % n)] - t[size_t(p)]) * float(half - p)) * join, far = t[size_t((w + n / 3) % n)];
      L[i] = x[i] * (1 - m) + (was * (1 - hf) + slow * hf) * m; R[i] = x[i] * (1 - m) + ((was * .6f + far * .5f) * (1 - hf) + slow * hf) * m;
    }
  }
};
struct Reverse final : Mod {
  Line d; float a = 0, z = 0;
  Reverse() { d.make(12.2f); }
  void run() override { float b[N]; const float *x = some(au(0, b)); float *o = ao(0); const float n = V(0) * Sr, st = 1 / n, f = V(1) * .9f, m = V(2);
    for (int i = 0; i < N; ++i) { a += st; if (a >= 1) a -= 1; const float c = a < .5f ? a + .5f : a - .5f, g1 = .5f - .5f * sinw(a + .25f), g2 = 1 - g1, y = d.tap(1 + 2 * a * n) * g1 + d.tap(1 + 2 * c * n) * g2; z += (y - z) * .6f; d.push(tanhish(x[i] + z * f)); o[i] = x[i] * (1 - m) + y * 1.15f * m; } }
};
struct Pitch final : Mod {
  Line d; float a = 0, z = 0;
  Pitch() { d.make(.5f); }
  void run() override { float b[N]; const float *x = some(au(0, b)); float *o = ao(0); const float n = V(1) * Sr, rt = std::exp2(std::round(V(0)) / 12), st = (1 - rt) / n, f = V(2) * .92f, m = V(3);
    for (int i = 0; i < N; ++i) { a += st; if (a >= 1) a -= 1; if (a < 0) a += 1; const float c = a < .5f ? a + .5f : a - .5f, g1 = .5f - .5f * sinw(a + .25f), y = d.tap(2 + a * n) * g1 + d.tap(2 + c * n) * (1 - g1); z += (y - z) * .55f; d.push(tanhish(x[i] + z * f)); o[i] = x[i] * (1 - m) + y * 1.15f * m; } }
};
} // namespace
std::unique_ptr<Mod> makeColour(int kind) {
  switch (kind) {
    case UkLadder: return std::make_unique<Ladder>(); case UkMulti: return std::make_unique<Multi>(); case UkBank: return std::make_unique<Bank>(); case UkVowel: return std::make_unique<Vowel>(); case UkLpg: return std::make_unique<Lpg>(); case UkFolder: return std::make_unique<Folder>();
    case UkRing: return std::make_unique<Ring>(); case UkMeld: return std::make_unique<Meld>(); case UkShifter: return std::make_unique<Shifter>(); case UkCrush: return std::make_unique<Crush>(); case UkComb: return std::make_unique<Comb>(); case UkPhaser: return std::make_unique<Phaser>();
    case UkChorus: return std::make_unique<Chorus>(); case UkDrive: return std::make_unique<Drive>(); case UkChord: return std::make_unique<Chord>(); case UkVocoder: return std::make_unique<Vocoder>(); default: return nullptr;
  }
}
std::unique_ptr<Mod> makeSpace(int kind) {
  switch (kind) { case UkEcho: return std::make_unique<Echo>(); case UkPlate: return std::make_unique<Plate>(); case UkSpring: return std::make_unique<Spring>(); case UkLoop: return std::make_unique<Loop>(); case UkReverse: return std::make_unique<Reverse>(); case UkPitch: return std::make_unique<Pitch>(); default: return nullptr; }
}
} // namespace uni
} // namespace amalthea
