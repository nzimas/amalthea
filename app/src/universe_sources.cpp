// SPDX-License-Identifier: GPL-3.0-or-later
// UNIVERSE's sources (universe_mod.hpp): oscillators, noise, chaos, strings and bodies, voices, radio, tape.
#include "universe_mod.hpp"
#include "attic_engine.hpp"
#include "attic_recipes.hpp"
namespace amalthea {
namespace uni {
namespace {
struct Vco final : Mod {
  float ph = 0, inc = 0; int sub = 0; float sy = 0;
  void run() override {
    const float to = hzOf(octs(0, 0) + V(1) / 12) / Sr, s = V(2) * 3, w = .05f + .9f * V(3), fm = V(4) * V(4) * 6, sb = V(5);
    float b1[N], b2[N]; const float *x = au(1, b1), *syn = au(2, b2); if (inc == 0) inc = to;
    const float st = (to - inc) / N; float *o = ao(0), *q = ao(1);
    const int seg = std::min(2, int(s)); const float mx = s - float(seg);
    for (int i = 0; i < N; ++i) {
      inc += st; float d = inc; if (x) d = clampf(inc * (1 + fm * x[i]), -.45f, .45f);
      ph += d; if (ph >= 1) { ph -= 1; sub ^= 1; } else if (ph < 0) { ph += 1; sub ^= 1; }
      if (syn) { if (syn[i] > 0 && sy <= 0) ph = 0; sy = syn[i]; }
      const float dt = std::max(1e-5f, std::fabs(d));
      auto shape = [&](int k) { switch (k) {
        case 0: return sinp(ph);
        case 1: return 1.f - 4.f * std::fabs(ph - .5f) ;
        case 2: return (2 * ph - 1 - blep(ph, dt)) * .9f;
        default: { float p2 = ph - w; if (p2 < 0) p2 += 1; return ((ph < w ? 1.f : -1.f) + blep(ph, dt) - blep(p2, dt) - (2 * w - 1)) * .7f; } } };
      const float a = shape(seg), c = mx > .002f ? shape(seg + 1) : a, main = a + (c - a) * mx;
      const float u = (sub ? ph * .5f + .5f : ph * .5f), sq = (u < .5f ? .8f : -.8f) + .8f * (blep(u, dt * .5f) - blep(u < .5f ? u + .5f : u - .5f, dt * .5f));
      q[i] = sq; o[i] = main * (1 - .5f * sb) + sq * sb * .6f;
    }
    inc = to;
  }
};

// WAVETABLE: eight tables of eight frames, each bright enough for its octave (seven of them)
constexpr int Wt = 256, WtFrames = 8, WtMips = 7;
struct WaveTables {
  std::vector<float> t;
  const float *at(int table, int frame, int mip) const { return &t[size_t((table * WtFrames + frame) * WtMips + mip) * (Wt + 1)]; }
  WaveTables() : t(size_t(8 * WtFrames * WtMips) * (Wt + 1)) {
    float sine[Wt]; for (int i = 0; i < Wt; ++i) sine[i] = std::sin(TwoPi * float(i) / Wt);
    for (int k = 0; k < 8; ++k) for (int f = 0; f < WtFrames; ++f) {
      const float x = float(f) / (WtFrames - 1); Rng r; r.s = uint32_t(k * 977 + 31) * 2654435761u | 1;
      float amp[97]{}; int turn[97]{};
      for (int h = 1; h <= 96; ++h) {
        const float u = r.uni(); float a = 0; const float hf = float(h);
        auto hump = [&](float c, float w) { const float z = (hf - c) / w; return std::exp(-z * z); };
        switch (k) {
          case 0: a = (h == 1 ? 1.f : 0.f) + hump(3 + x * 22, 1.2f + x * 2) * .7f; break;                                  // GLASS
          case 1: a = (h == 1 || h == 2 || h == 3 || h == 4 || h == 6 || h == 8 || h == 12 || h == 16) ? (1 - x) / hf + x * (.2f + .8f * u) : 0; break;   // ORGAN
          case 2: a = (h % 2 ? 1.f : .15f + .6f * x) / std::pow(hf, 1.6f - x); break;                                       // REED
          case 3: a = (1 / hf) * (.1f + hump(4 + 6 * x, 2.5f) * 3 + hump(22 - 10 * x, 4) * 2); break;                    // VOICE
          case 4: a = u > .6f - .3f * x ? (.3f + .7f * u) / std::sqrt(hf) : 0; break;                                       // METAL
          case 5: a = h % 2 ? 1 / std::pow(hf, 2.2f - 1.4f * x) : 0; break;                                                // HOLLOW
          case 6: a = std::fabs(std::sin(Pi * hf * (.08f + .4f * x))) / hf; break;                                         // TEETH
          default: a = (h < 3 ? 1 / hf : 0) + (h > 10 ? u * u * x * .5f : 0); break;                                         // GHOST
        }
        amp[h] = a; turn[h] = k == 4 || k == 7 ? r.below(Wt) : 0;
      }
      for (int m = 0; m < WtMips; ++m) {
        float *o = &t[size_t((k * WtFrames + f) * WtMips + m) * (Wt + 1)]; const int top = std::max(1, 96 >> m); float peak = 1e-6f;
        for (int i = 0; i < Wt; ++i) { float s = 0; for (int h = 1; h <= top; ++h) if (amp[h] > 0) s += amp[h] * sine[(h * i + turn[h]) & (Wt - 1)]; o[i] = s; peak = std::max(peak, std::fabs(s)); }
        for (int i = 0; i < Wt; ++i) o[i] *= .85f / peak;
        o[Wt] = o[0];
      }
    }
  }
};
const WaveTables &waves() { static const WaveTables w; return w; }
struct Wave final : Mod {
  const WaveTables &T = waves(); float ph = 0, inc = 0, sc = 0;
  void run() override {
    const float to = hzOf(octs(0, 0) + V(1) / 12) / Sr, fm = V(5) * V(5) * 5, wp = 1 + V(4) * 3; if (inc == 0) inc = to;
    float b[N]; const float *x = au(1, b); float *o = ao(0);
    int mip = 0; while (mip < WtMips - 1 && to * wp * float(96 >> mip) > .5f) ++mip;
    sc += (V(3) * (WtFrames - 1) - sc) * .2f; const int f = std::min(WtFrames - 2, int(sc)), tb = int(V(2)); const float fx = clampf(sc - float(f), 0, 1);
    const float *A = T.at(tb, f, mip), *B = T.at(tb, f + 1, mip); const float st = (to - inc) / N;
    for (int i = 0; i < N; ++i) {
      inc += st; ph = wrap(ph + (x ? clampf(inc * (1 + fm * x[i]), -.45f, .45f) : inc));
      float p = ph * wp; p -= float(int(p)); if (wp > 1) { /* (the warp: a hard sync's window) */ }
      const float q = p * Wt; const int k = int(q); const float g = q - float(k);
      const float a = A[k] + (A[k + 1] - A[k]) * g, c = B[k] + (B[k + 1] - B[k]) * g;
      o[i] = (a + (c - a) * fx) * (wp > 1 ? 1 - V(4) * ph : 1.f);
    }
    inc = to;
  }
};

struct Complex final : Mod {
  float pc = 0, pm = 0, ic = 0, im = 0, sy = 0, z = 0;
  void run() override {
    const float f = hzOf(octs(0, 0)) / Sr, m = clampf(f * V(1), 0, .45f), ix = V(2) * V(2) * 1.6f, fo = .25f + V(3) * V(3) * 1.6f, rg = V(5); if (ic == 0) { ic = f; im = m; }
    float b[N]; const float *x = au(1, b); float *o = ao(0), *q = ao(1); const float sc = (f - ic) / N, sm = (m - im) / N; sy += (V(4) * .25f - sy) * .1f;
    const float dc = sinw(sy), gn = 1 / std::max(.5f, sinp(std::min(.25f, fo)) );
    for (int i = 0; i < N; ++i) {
      ic += sc; im += sm; pm = wrap(pm + im); pc = wrap(pc + ic * (x ? 1 + 2 * x[i] : 1.f));
      const float mo = sinp(pm); q[i] = mo;
      const float c = sinw(pc + mo * ix + 8); float y = (sinw(c * fo + sy + 4) - dc) * gn;
      y *= 1 - rg + rg * mo * 1.4f; z += (y - z) * .7f; o[i] = z * .8f;
    }
    ic = f; im = m;
  }
};

struct Operator final : Mod {
  float ph = 0, inc = 0, env = 0, fb = 0, fb2 = 0; bool up = false;
  void run() override {
    const float f = clampf(hzOf(octs(0, 0)) * V(1), .05f, 18000.f) / Sr; if (inc == 0) inc = f;
    float b[N]; const float *x = au(1, b); float *o = ao(0); const float st = (f - inc) / N, dp = V(2) * V(2) * 2.5f, fbk = V(3) * .45f, lv = V(6) * .8f;
    const float was = env;
    if (!has(2)) env = 1; else { if (edge[2]) up = true; if (up) { env += 1.2f * coefBlock(V(4)); if (env >= 1) { env = 1; up = false; } } else env -= env * coefBlock(V(5) * (high[2] ? 1.f : .6f)); }
    const float es = (env - was) / N; float e = was;
    for (int i = 0; i < N; ++i) { inc += st; e += es; ph = wrap(ph + inc); const float y = sinw(ph + (x ? x[i] * dp : 0) + (fb + fb2) * fbk * .5f + 8); fb2 = fb; fb = y; o[i] = y * e * e * lv; }
    inc = f;
  }
};

struct Harmon final : Mod {
  alignas(16) float s[32]{}, c[32], e[32]{}, gl[32]{}, gr[32]{}; float dr[32]{}, drTo[32]{}; int turn = 0;
  Harmon() { for (float &x : c) x = 1; }
  void run() override {
    const float f = hzOf(octs(0, 0)); const int n = int(V(1)); const float str = (V(2) - .3f) * .5f, ce = V(3) * 24, wi = .6f + V(4) * 14, oe = V(5), dv = V(6), sp = V(7);
    for (int q = 0; q < 8; ++q) {   // (a quarter of the partials each block)
      const int k = turn; turn = (turn + 1) & 31; const float h = float(k + 1), hz = f * std::exp2(std::log2(h) * (1 + str));
      if (r.uni() < .01f) drTo[k] = r.uni(); dr[k] += (drTo[k] - dr[k]) * .03f;
      const float z = (float(k) - ce) / wi; float a = k < n && hz < 17000 ? std::exp(-z * z) / std::sqrt(h) : 0; a *= (k & 1) ? std::min(1.f, 1 - oe) : std::min(1.f, 1 + oe); a *= 1 - dv * dr[k] * .97f;
      const float p = k ? sp * ((k & 1) ? -1.f : 1.f) * std::min(1.f, .3f + float(k) / 12) : 0;
      e[k] = 2 * std::sin(Pi * std::min(hz, 17000.f) / Sr); gl[k] += (a * (1 - p) * .45f - gl[k]) * .15f; gr[k] += (a * (1 + p) * .45f - gr[k]) * .15f;
    }
    float *L = ao(0), *R = ao(1); const int m = (n + 3) & ~3;
    for (int i = 0; i < N; ++i) { float l = 0, rr = 0; for (int k = 0; k < m; ++k) { s[k] += e[k] * c[k]; c[k] -= e[k] * s[k]; l += s[k] * gl[k]; rr += s[k] * gr[k]; } L[i] = l; R[i] = rr; }
    if (r.uni() < .02f) for (int k = 0; k < 32; ++k) { const float is = s[k] * s[k] + c[k] * c[k] - e[k] * s[k] * c[k]; if (!(is > .25f && is < 2)) { s[k] = 0; c[k] = 1; continue; } const float g = 1.5f - .5f * is; s[k] *= g; c[k] *= g; }   // (what such a circle keeps: high up it is far from round, and a plain sum of squares would drive it off)
  }
};

struct Swarm final : Mod {
  float ph[9]{}, inc[9]{}, w[9]{}, wTo[9]{}, g[9]{}; bool on = false;
  void run() override {
    if (!on) { on = true; for (int k = 0; k < 9; ++k) { ph[k] = r.uni(); w[k] = r.bi(); } }
    const float o0 = octs(0, 0), de = V(1) * V(1) * .5f, sh = V(3), wa = V(4); const int n = int(V(2)); float *L = ao(0), *R = ao(1); std::fill(L, L + N, 0.f); std::fill(R, R + N, 0.f);
    const float lv = .7f / std::sqrt(float(n));
    for (int k = 0; k < 9; ++k) {
      if (r.uni() < .0015f) wTo[k] = r.bi(); w[k] += (wTo[k] - w[k]) * .0015f;
      const float place = n > 1 ? float(k) / float(n - 1) * 2 - 1 : 0, to = hzOf(o0 + de * place * (k & 1 ? 1.f : .93f) + wa * .04f * w[k]) / Sr; if (inc[k] == 0) inc[k] = to;
      const float st = (to - inc[k]) / N, gt = k < n ? lv : 0, gs = (gt - g[k]) / N; if (gt == 0 && g[k] == 0) continue;
      const float pan = V(5) * ((k & 1) ? -place : place), al = std::sqrt(.5f * (1 - pan)), ar = std::sqrt(.5f * (1 + pan)); float p = ph[k], d = inc[k], a = g[k];
      for (int i = 0; i < N; ++i) { d += st; a += gs; p += d; if (p >= 1) p -= 1; const float sn = sinp(p), sw = 2 * p - 1 - blep(p, d), y = (sn + (sw - sn) * sh) * a; L[i] += y * al; R[i] += y * ar; }
      ph[k] = p; inc[k] = to; g[k] = gt;
    }
  }
};

struct Noise final : Mod {
  float b0 = 0, b1 = 0, b2 = 0, red = 0, hold = 0, cnt = 0, d = 0, dTo = 0, dp = 0, dc = 0;
  void run() override {
    float *w = ao(0), *p = ao(1), *q = ao(2); const float lv = V(0), st = std::exp2(-V(1) * 9);
    for (int i = 0; i < N; ++i) {
      cnt += st; if (cnt >= 1) { cnt -= 1; hold = r.bi(); } const float x = hold; w[i] = x * lv * .6f;
      b0 = .99765f * b0 + x * .0990460f; b1 = .96300f * b1 + x * .2965164f; b2 = .57000f * b2 + x * 1.0526913f; p[i] = (b0 + b1 + b2 + x * .1848f) * .22f * lv;
      red += (x - red) * .012f; dc += (red - dc) * .0005f; q[i] = (red - dc) * 5.f * lv;
    }
    dp += V(2) / Cr; if (dp >= 1) { dp -= 1; dTo = r.bi(); } d += (dTo - d) * std::min(1.f, V(2) / Cr * 3); co(3, d);
  }
};

struct Dust final : Mod {
  Svf f; float amp = 0, lastHz = 0; int held = 0;
  void run() override {
    float *pg = ao(0), *du = ao(1); const float p = std::min(.5f, V(0) / Sr), sp = V(1), q = 1 + V(3) * V(3) * 220; bool any = false;
    if (lastHz == 0) f.set(lastHz = V(2), q); else if (!held) f.set(lastHz, q);
    held = std::max(0, held - 1);
    for (int i = 0; i < N; ++i) {
      float x = 0; if (r.uni() < p) { x = (1 - sp * r.uni()) * (r.next() & 64 ? 1.f : -1.f); any = true; if (held == 0) { lastHz = V(2) * std::exp2(r.bi() * V(4) * 2.5f); f.set(lastHz, q); held = 6; } }
      du[i] = x * .9f; float l, b, h2; f.run(x * (2 + std::sqrt(q) * .9f), l, b, h2); pg[i] = tanhish(b * .8f);
    }
    go(2, any);
  }
};

struct Crackle final : Mod {
  float y1 = .3f, y2 = .5f, c = 0, lp = 0, dc = 0, v = 0, was = 0, hp = 0;
  void run() override {
    float *o = ao(0); const float a = 1 + V(0) * .96f, st = V(1) / Sr, k = lpCoef(V(2)), s = V(3);
    for (int i = 0; i < N; ++i) {
      c += st; if (c >= 1) { c -= 1; float y = std::fabs(a * y1 - y2 - .05f); if (!(y < 4)) y = .3f; y2 = y1; y1 = y; was = v; v = y; if (r.uni() < .0001f) y1 = r.uni(); }
      float x = was + (v - was) * c; if (s > 0) { if (r.uni() < s * .0007f) x += 2.5f * r.bi(); x += r.bi() * s * .05f; }
      dc += (x - dc) * .002f; lp += (x - dc - lp) * k; o[i] = tanhish(lp * 1.4f);
    }
  }
};

struct Rungler final : Mod {
  float pa = 0, pb = 0, rg = 0, rgs = 0; uint8_t reg = 0x5a; Svf f; bool was = false;
  void run() override {
    float b1[N], b2[N]; const float *xa = au(0, b1), *xb = au(1, b2); float *lo = ao(0), *xo = ao(1), *tr = ao(2);
    const float fa = V(0) / Sr, fb = V(1) / Sr, ca = V(2) * 5, cb = V(3) * 5, cf = V(5);
    float ia = std::min(.4f, fa * std::exp2(ca * rg)), ib = std::min(.4f, fb * std::exp2(cb * rg)); f.set(clampf(cf * std::exp2(rgs * 2.5f), 25, 15000), .7f + V(6) * 9);
    for (int i = 0; i < N; ++i) {
      pa = wrap(pa + (xa ? ia * std::exp2(2 * clampf(xa[i], -2, 2)) : ia)); pb = wrap(pb + (xb ? ib * std::exp2(2 * clampf(xb[i], -2, 2)) : ib));
      const float ta = 1 - 4 * std::fabs(pa - .5f), tb = 1 - 4 * std::fabs(pb - .5f); const bool hi = tb > 0;
      if (hi && !was) { const int old = reg >> 7, bit = r.uni() < V(4) ? old : old ^ (ta > 0 ? 1 : 0); reg = uint8_t(reg << 1 | bit); rg = float((reg & 1) | (reg >> 2 & 2) | (reg >> 3 & 4)) / 3.5f - 1; ia = std::min(.4f, fa * std::exp2(ca * rg)); ib = std::min(.4f, fb * std::exp2(cb * rg)); }
      was = hi; rgs += (rg - rgs) * .02f;
      const float x = ta > tb ? .6f : -.6f; float l, b, h2; f.run(x, l, b, h2); lo[i] = tanhish((l + b * V(6)) * .9f); xo[i] = x; tr[i] = ta * .7f;
    }
    co(3, rgs);
  }
};

struct Chaos final : Mod {
  float x = .1f, y = .1f, px = 0, py = 0, c = 0, lx = 0, ly = 0, dx = 0, dy = 0;
  void step(int m, float a, float b) {
    px = x; py = y; float u = x, v = y;
    switch (m) {
      case 0: { const float k = 3.45f + .55f * a; u = (x * .5f + .5f); u = k * u * (1 - u); u = u * 2 - 1; v = x; break; }
      case 1: u = 1 - (1.05f + .38f * a) * x * x + y; v = (.1f + .22f * b) * x; break;
      case 2: { const float X = x * 5 + 2, Y = y * 5 + 2; u = (1 - Y + std::fabs(X) * (.9f + .12f * a) - 2) / 5; v = (X - 2) / 5; break; }
      case 3: { const float k = .6f + a * 3.5f; float Y = y * Pi + k * sinw(x * .5f + 4); Y -= TwoPi * std::floor((Y + Pi) / TwoPi); float X = x * Pi + Y; X -= TwoPi * std::floor((X + Pi) / TwoPi); u = X / Pi; v = Y / Pi; break; }
      case 4: { const float X = x * 2, Y = y * 2, t = .4f - 6 / (1 + X * X + Y * Y), q = .6f + .32f * a, cs = std::cos(t), sn = std::sin(t); u = (1 + q * (X * cs - Y * sn)) / 2 - .4f * b; v = q * (X * sn + Y * cs) / 2; break; }
      case 5: { const float A = 1 + 2 * a, B = 1 + 2 * b, X = x * 2, Y = y * 2; u = (std::sin(Y * B) + .9f * std::sin(X * B)) / 2; v = (std::sin(X * A) + .8f * std::sin(Y * A)) / 2; break; }
      case 6: { const float k = 1.4f + .59f * a; u = k * (x < 0 ? x + 1 : 1 - x) - 1; v = x; break; }
      default: u = 1 - (1.2f + .75f * a) * std::sqrt(std::fabs(x)); v = x; break;
    }
    if (!(std::fabs(u) < 8) || !(std::fabs(v) < 8)) { u = r.bi() * .3f; v = r.bi() * .3f; }
    if (std::fabs(u - x) < 1e-6f) u += r.bi() * .01f;
    x = u; y = v;
  }
  void run() override {
    if (edge[0]) { x = r.bi() * .4f; y = r.bi() * .4f; }
    float *X = ao(0), *Y = ao(1); const float st = V(1) / Sr, sm = V(4), k = lpCoef(V(5)); const int m = int(V(0));
    for (int i = 0; i < N; ++i) {
      c += st; if (c >= 1) { c -= 1; step(m, V(2), V(3)); } const float t = sm > 0 ? std::min(1.f, c / std::max(.02f, sm)) : 1;
      const float u = px + (x - px) * t, v = py + (y - py) * t; dx += (u - dx) * .0006f; dy += (v - dy) * .0006f; lx += (u - dx - lx) * k; ly += (v - dy - ly) * k; X[i] = tanhish(lx); Y[i] = tanhish(ly);
    }
  }
};

struct Attract final : Mod {
  float p[3] = {.1f, .2f, .3f}, o[3]{}; int sys = -1; float pk[3] = {1, 1, 1};
  void slope(const float *q, float *d, int s, float a, float b) const {
    const float x = q[0], y = q[1], z = q[2];
    switch (s) {
      case 0: d[0] = (6 + 8 * b) * (y - x); d[1] = x * (20 + 20 * a - z) - y; d[2] = x * y - 2.667f * z; break;
      case 1: d[0] = -y - z; d[1] = x + (.15f + .12f * a) * y; d[2] = .2f + z * (x - (4 + 5 * b)); break;
      case 2: { const float k = .1f + .18f * (1 - a); d[0] = std::sin(y) - k * x; d[1] = std::sin(z) - k * y; d[2] = std::sin(x) - k * z; break; }
      case 3: { const float k = 1.3f + .5f * a; d[0] = -k * x - 4 * y - 4 * z - y * y; d[1] = -k * y - 4 * z - 4 * x - z * z; d[2] = -k * z - 4 * x - 4 * y - x * x; break; }
      case 4: { const float h1 = -.714f * x + .5f * (-1.143f + .714f) * (std::fabs(x + 1) - std::fabs(x - 1)); d[0] = (14 + 1.6f * a) * (y - x - h1); d[1] = x - y + z; d[2] = -(25 + 4 * b) * y; break; }
      default: d[0] = y; d[1] = z; d[2] = -.6f * z - y + std::fabs(x) - (1 - .2f * a); break;
    }
  }
  void run() override {
    const int s = int(V(0)); if (s != sys) { sys = s; p[0] = .4f + .2f * r.uni(); p[1] = .3f; p[2] = s == 0 ? 20.f : .2f; }
    static const float pace[] = {1.1f, 6.f, 8.f, 1.5f, 2.6f, 6.5f}, most[] = {.006f, .04f, .12f, .006f, .012f, .06f};
    const float T = V(1) * pace[s] * N / Sr; const int n = std::clamp(int(T / most[s]) + 1, 1, 48); const float dt = std::min(T / float(n), most[s]), push = has(0) ? cv(0) : 0;
    for (int k = 0; k < n; ++k) { float d1[3], m[3], d2[3]; slope(p, d1, s, V(2), V(3)); for (int j = 0; j < 3; ++j) m[j] = p[j] + d1[j] * dt * .5f; slope(m, d2, s, V(2), V(3)); for (int j = 0; j < 3; ++j) p[j] += d2[j] * dt; p[0] += push * dt * 4; }
    for (float &q : p) if (!(std::fabs(q) < 200)) { p[0] = .4f; p[1] = .3f; p[2] = s == 0 ? 20.f : .2f; break; }
    static const float size[6][3] = {{20, 27, 25}, {11, 11, 18}, {4, 4, 4}, {12, 12, 12}, {2.4f, .45f, 3.6f}, {4, 4, 4}}, mid[6][3] = {{0, 0, 25}, {0, 0, 6}, {0, 0, 0}, {-3, -3, -3}, {0, 0, 0}, {-.5f, 0, 0}};
    for (int j = 0; j < 3; ++j) { const float v = clampf((p[j] - mid[s][j]) / size[s][j], -1.2f, 1.2f), st = (v - o[j]) / N; float *q = ao(j); for (int i = 0; i < N; ++i) q[i] = o[j] += st; o[j] = v; }
  }
};

// BODY: what is struck, blown or bowed, and a body of 24 modes
struct Body final : Mod {
  Bands<24> b; alignas(16) float gl[24]{}, gr[24]{}; float y = 0, en = 0, hit = 0, lp = 0, lp2 = 0, bw = 0; int turn = 0; float dl = 0, dr = 0;
  Body() { resonates = true; }
  void run() override {
    const float f = hzOf(octs(0, 0)), ge = V(4), br = V(5), da = V(6), sp = V(7); const bool gated = has(1);
    for (int k = 0; k < 4; ++k) {
      const int m = turn; turn = (turn + 1) % 24; const float h = float(m);
      // from a tube (whole numbers) through a bar to a plate and beyond
      const float bar = std::exp2(ge * 1.1f * std::log2(1 + h * .9f)), hz = f * (1 + h) * (ge < .5f ? 1 + (bar - 1) * ge * .6f : 1 + (bar - 1) * .3f + (ge - .5f) * h * .23f * (1 + .4f * std::sin(h * 12.9f)));
      const float q = 6 + std::exp2(da * 11.5f) * (1 - (1 - br) * std::min(.97f, h / 14)); const bool in = hz < 16000; b.set(m, in ? hz : 16000, std::max(2.f, q));
      const float a = in ? std::pow(.35f + .62f * br, h * .55f) : 0, pn = sp * std::sin(h * 2.4f + 1) * .9f; gl[m] = a * (1 - pn); gr[m] = a * (1 + pn);
    }
    if (edge[1] || (!gated && h->started)) hit = 1;
    const float aim = h->running && (gated ? high[1] : true) ? 1.f : 0.f; float xb[N]; const float *x = au(2, xb); float *L = ao(0), *R = ao(1);
    // (a long ring takes less from each strike: struck harder for it, so that it is as loud)
    const float ring = std::clamp(.13f * (6 + std::exp2(da * 11.5f)) / (14 * 6.2832f * std::max(20.f, f) / Sr), 1.f, 900.f);
    const float bow = V(1) * .8f, blow = V(2) * V(2) * .5f, st = V(3) * 5 * ring, tone = .05f + br * br * .9f;
    for (int i = 0; i < N; ++i) {
      en += (aim - en) * .00025f; const float n = r.bi(); lp += (n - lp) * tone; lp2 += (lp - lp2) * .3f; float e = lp * blow * en + hit * st * (.6f + .4f * n); hit *= .93f - .5f * br * br;
      if (bow > 0) { const float v = en * .5f * (1 + .15f * lp2) - y * 2.2f; bw = v / (1 + v * v * 14); e += bow * (bw + n * .06f * en); } if (x) e += x[i] * 1.2f;
      alignas(16) float o[24]; b.run(e * .35f, o); float l = 0, rr = 0; for (int k = 0; k < 24; ++k) { l += o[k] * gl[k]; rr += o[k] * gr[k]; } y = tanhish((l + rr) * .5f); L[i] = tanhish(l * 1.3f); R[i] = tanhish(rr * 1.3f);
    }
  }
};

struct String final : Mod {
  Line d; float lp = 0, ap = 0, apx = 0, len = 0, burst = 0, en = 0, dc = 0, n1 = 0, pk = 0; 
  String() { d.make(.2f); resonates = true; }
  void run() override {
    const float f = hzOf(octs(0, 0)), to = clampf(Sr / f, 4, 8000); if (len == 0) len = to; const float br = V(2), st = V(3) * .75f, t60 = .08f * std::exp2(V(1) * 9.5f), fb = std::pow(.001f, 1 / (f * t60)), cut = .08f + .9f * br * br;
    const bool g = has(1); if (edge[1] || (!g && h->started)) { burst = std::min(to, 1400.f); pk = V(5); } const float aim = h->running && (!g || high[1]) ? V(4) : 0; float b[N]; const float *x = au(2, b); float *o = ao(0); const float comp = (1 - cut) / cut + (1 - st) / (1 + st) * 0 + 1, ls = (to - len) / N;
    for (int i = 0; i < N; ++i) {
      len += ls; const float y = d.tap(clampf(len - comp, 1.5f, 8100)); lp += (y - lp) * cut; const float a = -st * lp + apx + st * ap; apx = lp; ap = a; dc += (a - dc) * .0008f;
      const float n = r.bi(); n1 += (n - n1) * (.1f + .9f * br); float e = 0; if (burst > 0) { burst -= 1; e = n1 * (burst > to * pk ? 1.f : .25f) * .8f; } en += (aim - en) * .0004f;
      const float v = en * .4f * (1 + n1 * .3f) - a; e += en * v / (1 + v * v * 10) * .5f; if (x) e += x[i] * .5f; const float w = (a - dc) * fb + e; d.push(tanhish(w)); o[i] = w * .9f;
    }
    len = to;
  }
};

const float vowels[5][4] = {{700, 1150, 2500, 3400}, {480, 1750, 2450, 3400}, {280, 2150, 2900, 3700}, {430, 820, 2450, 3300}, {320, 680, 2300, 3200}};   // a e i o u
const float vowelGain[4] = {1, .6f, .32f, .16f};
void vowelAt(float v, float size, float *hz) { v = clampf(v, 0, 1) * 4; const int a = std::min(3, int(v)); const float t = v - float(a), s = std::exp2((.5f - size) * 1.2f); for (int k = 0; k < 4; ++k) hz[k] = (vowels[a][k] + (vowels[a + 1][k] - vowels[a][k]) * t) * s; }
struct Choir final : Mod {
  float ph[6]{}, vb[6]{}, dt[6]{}, g[6]{}, inc[6]{}; Bands<4> L, R; bool on = false; float bl = 0, hp = 0;
  void run() override {
    if (!on) { on = true; for (int k = 0; k < 6; ++k) { ph[k] = r.uni(); vb[k] = r.uni(); dt[k] = r.bi(); } }
    float hz[4]; vowelAt(V(1) + cv(1), V(5), hz); for (int k = 0; k < 4; ++k) { L.set(k, hz[k], 9 + 3 * float(k)); R.set(k, hz[k] * 1.015f, 9 + 3 * float(k)); }
    const float o0 = octs(0, 0); const int n = int(V(2)); float bL[N]{}, bR[N]{}; float *oL = ao(0), *oR = ao(1);
    for (int k = 0; k < 6; ++k) {
      const float gt = k < n ? 1 / std::sqrt(float(n)) : 0; if (gt == 0 && g[k] == 0) continue; vb[k] = wrap(vb[k] + (4.6f + .9f * dt[k]) / Cr); if (r.uni() < .002f) dt[k] += (r.bi() - dt[k]) * .3f;
      const float to = hzOf(o0 + dt[k] * .012f + sinp(vb[k]) * V(4) * .035f) / Sr; if (inc[k] == 0) inc[k] = to; const float st = (to - inc[k]) / N, gs = (gt - g[k]) / N, pn = n > 1 ? V(6) * (float(k) / float(n - 1) * 2 - 1) : 0; float p = ph[k], d = inc[k], a = g[k];
      for (int i = 0; i < N; ++i) { d += st; a += gs; p += d; if (p >= 1) p -= 1; const float y = (2 * p - 1 - blep(p, d)) * a; bL[i] += y * (1 - pn); bR[i] += y * (1 + pn); } ph[k] = p; inc[k] = to; g[k] = gt;
    }
    const float bre = V(3) * .9f;
    for (int i = 0; i < N; ++i) { const float nz = r.bi() * bre; alignas(16) float l[4], rr[4]; L.run(bL[i] * (1 - bre * .5f) + nz, l); R.run(bR[i] * (1 - bre * .5f) + nz, rr); float a = 0, c = 0; for (int k = 0; k < 4; ++k) { a += l[k] * vowelGain[k]; c += rr[k] * vowelGain[k]; } oL[i] = a * 1.1f; oR[i] = c * 1.1f; }
  }
};

struct NoInput final : Mod {
  Line d[2]; Svf f[2]; float y[2]{}, dc[2]{}, len[2]{}, w[3]{}, wTo[3]{}, lo[2]{}, hi[2]{};
  NoInput() { d[0].make(.4f); d[1].make(.4f); }
  void run() override {
    for (int k = 0; k < 3; ++k) { if (r.uni() < .004f) wTo[k] = r.bi(); w[k] += (wTo[k] - w[k]) * .004f; }
    const float u = V(6), g = 1.2f + V(0) * V(0) * 9, l = V(1) * 1.6f, m = V(2) * 2.2f, hg = V(3) * 1.4f, cr = V(4) * .7f; float b[N]; const float *x = au(0, b); float *o[2] = {ao(0), ao(1)};
    float to[2]; for (int c = 0; c < 2; ++c) { to[c] = clampf(V(5) * (c ? 1.37f : 1.f) * std::exp2(w[c] * u * 1.5f) * Sr, 3, 17000); if (len[c] == 0) len[c] = to[c]; f[c].set((c ? 700.f : 520.f) * std::exp2(w[2] * u * 2), 1.2f + 2 * V(2)); }
    for (int i = 0; i < N; ++i) { float q[2]; for (int c = 0; c < 2; ++c) { len[c] += (to[c] - len[c]) * .0006f; q[c] = d[c].tap(len[c]); }
      for (int c = 0; c < 2; ++c) { const float s = q[c] * (1 - cr) + q[1 - c] * cr; float lp, bp, hp; f[c].run(s, lp, bp, hp); float z = tanhish((lp * l + bp * m + hp * hg) * g + r.bi() * .002f + (x ? x[i] : 0)); dc[c] += (z - dc[c]) * .004f; z -= dc[c]; d[c].push(z); o[c][i] = z * .6f; } }
  }
};

struct Radio final : Mod {
  float dr = 0, drTo = 0, fa = 0, fp = 0, key = 0, keyTo = 0, p1 = 0, p2 = 0, p3 = 0, pw = 0, t = 0, syl = 0, sylTo = 0, f1 = 500, f2 = 1500, hp = 0, lp = 0, hz = 120, nz = 0; int left = 0; uint32_t st = 0; Svf a, b, band; bool mark = false; float m0 = 440, m1 = 660;
  void run() override {
    if (r.uni() < .0006f + V(1) * .003f) drTo = r.bi(); dr += (drTo - dr) * .0012f;
    const float pos = clampf(V(0) + dr * V(1) * .25f, 0, 1) * 13; const int k = int(pos + .5f); const float off = pos - float(k), near = std::max(0.f, 1 - std::fabs(off) * 3.2f), sig = near * near;
    const uint32_t id = uint32_t(k + 1) * 2654435761u; const int what = int(id >> 24) % 5; if (id != st) { st = id; hz = 90 + float(id >> 8 & 127); m0 = 300 + float(id >> 6 & 511); m1 = m0 * (1.2f + float(id & 63) / 80); left = 0; }
    if (--left <= 0) { switch (what) {
      case 0: left = int(Cr * (mark ? (r.uni() < .4f ? .07f : .2f) : (r.uni() < .75f ? .07f : .28f))); mark = !mark; keyTo = mark; break;
      case 1: left = int(Cr * (.06f + .16f * r.uni())); sylTo = r.uni() < .22f ? 0.f : .4f + .6f * r.uni(); f1 = 260 + 560 * r.uni(); f2 = 800 + 1700 * r.uni(); hz = clampf(hz * (1 + .12f * r.bi()), 80, 230); break;
      case 2: left = int(Cr * .022f); mark = r.next() & 8; break;
      case 3: left = int(Cr * (.5f + 1.6f * r.uni())); m0 = 261.6f * std::exp2(float(keyed(*h, r.below(15))) / 12); m1 = m0 * (r.next() & 1 ? 1.5f : 1.189f); break;
      default: left = int(Cr * (mark ? .1f : .9f)); mark = !mark; keyTo = mark; break; } }
    a.set(f1, 5); b.set(f2, 7); fp += (.08f + .3f * V(3)) / Cr; if (fp >= 1) fp -= 1; fa += ((1 - V(3) * (.5f + .5f * sinp(fp)) * .9f) - fa) * .01f; band.set(1300, .8f);
    const float nl = V(2) * (.16f + .5f * (1 - sig)), wl = V(4) * .3f * std::max(0.f, 1 - std::fabs(off) * 2) * (1 - std::exp(-off * off * 900)), wf = std::fabs(off) * 5200 / Sr, sp = V(5), code = V(6); float *o = ao(0);
    for (int i = 0; i < N; ++i) {
      key += (keyTo - key) * .01f; syl += (sylTo - syl) * .002f; float s = 0;
      switch (what) {
        case 0: p1 = wrap(p1 + 720 / Sr); s = sinp(p1) * key * code; break;
        case 1: { p1 += hz / Sr; if (p1 >= 1) p1 -= 1; const float g = (2 * p1 - 1 + r.bi() * .25f) * syl; s = (a.band(g) + b.band(g) * .7f) * 2.2f * sp; break; }
        case 2: p1 = wrap(p1 + (mark ? 1275.f : 1445.f) / Sr); s = sinp(p1) * .5f * code; break;
        case 3: p1 = wrap(p1 + m0 / Sr); p2 = wrap(p2 + m1 / Sr); p3 = wrap(p3 + m0 * .5f / Sr); s = (sinp(p1) + sinp(p2) * .7f + sinp(p3) * .6f) * .3f * sp; break;
        default: p1 = wrap(p1 + 1000 / Sr); s = sinp(p1) * key * .6f * code; break;
      }
      pw = wrap(pw + wf); nz += (r.bi() - nz) * .6f; const float x = tanhish((s * sig * 1.3f + nz * nl) * fa * 1.6f) + sinp(pw) * wl * fa; float l, bp, h2; band.run(x, l, bp, h2); o[i] = bp * 1.1f;
    }
  }
};

struct TapeHead { double p = 0; float g = 0, aim = 0; };
inline float readAt(const AtticSample &s, double p, int c) { const int n = s.frames; int i = int(p); const float f = float(p - i); i %= n; const int j = i + 1 < n ? i + 1 : 0; const float a = s.data[size_t(i * s.channels + c)], b = s.data[size_t(j * s.channels + c)]; return a + (b - a) * f; }
struct Tape final : Mod {
  std::shared_ptr<const AtticSample> s; TapeHead q[2]; int at = 0; double from = 0, len = 1; bool on = false; float w1 = 0, w2 = 0, sp = 0;
  int skip = 0;
  explicit Tape(std::shared_ptr<const AtticSample> x) : s(std::move(x)) {}
  bool sounds(double a) const { const double n = s->frames; for (int k = 0; k < 48; ++k) { double p = a + len * (double(k) + .5) / 48; while (p >= n) p -= n; if (std::fabs(readAt(*s, p, 0)) > .004f) return true; } return false; }
  void cut(float speed, bool jump) {
    const double n = s->frames; from = (jump ? double(r.uni()) : double(V(1))) * n; len = std::max(s->rate * .06, n * double(V(2)) * double(V(2))); if (jump) len *= .3 + .7 * double(r.uni());
    // (a recording's silence is not looped: on to the next place where there is something, and the same one again next time)
    if (!sounds(from)) { auto there = [&](int k) { const double a = from + len * .5 * k; return a - n * std::floor(a / n); }; if (!skip || !sounds(there(skip))) { skip = 0; const int most = std::min(24, int(2 * n / len)); const int step = std::max(1, int(2 * n / len) / 24); for (int k = 1; k <= most; ++k) if (sounds(there(k * step))) { skip = k * step; break; } } if (skip) from = there(skip); }
    if (from + len > n) from = std::max(0., n - len); at ^= 1; q[at].p = speed < 0 ? from + len - 2 : from; q[at].aim = 1; q[at ^ 1].aim = 0;
  }
  void run() override {
    float *L = ao(0), *R = ao(1); w1 = wrap(w1 + .7f / Cr); w2 = wrap(w2 + 6.3f / Cr); const float wow = 1 + V(4) * (.012f * sinp(w1) + .004f * sinp(w2)), to = V(0) * std::exp2(cv(0) * 5) * wow * float(s->rate) / Sr; if (!on) { on = true; sp = to; cut(to, false); }
    bool end = false; if (edge[1]) cut(to, r.uni() < V(3)); const float st = (to - sp) / N, lv = V(5); const int c2 = s->channels > 1; const double n = s->frames;
    for (int i = 0; i < N; ++i) {
      sp += st; float l = 0, rr = 0;
      for (auto &z : q) { if (z.g == 0 && z.aim == 0) continue; z.g += clampf(z.aim - z.g, -.002f, .002f); z.p += double(sp); if (z.p >= n) z.p -= n; if (z.p < 0) z.p += n; l += readAt(*s, z.p, 0) * z.g; rr += c2 ? readAt(*s, z.p, 1) * z.g : 0; }
      L[i] = l * lv; R[i] = (c2 ? rr : l) * lv; const double p = q[at].p - from; if (p >= len || p < 0) { if (has(1)) { if (q[at].aim > 0) { q[at].aim = 0; end = true; } } else { cut(sp, r.uni() < V(3)); end = true; } }
    }
    sp = to; go(2, end);
  }
};
struct Grains final : Mod {
  struct G { double p = 0; float d = 1, w = 0, dw = 0, l = 0, r = 0; bool on = false; }; std::array<G, 20> g; std::shared_ptr<const AtticSample> s; float c = 1, tr = 0; 
  explicit Grains(std::shared_ptr<const AtticSample> x) : s(std::move(x)) {}
  void run() override {
    float *L = ao(0), *R = ao(1); std::fill(L, L + N, 0.f); std::fill(R, R + N, 0.f); tr = wrap(tr + V(5) * V(5) * .25f / Cr); const bool by = has(1); bool born = false;
    if (by) born = edge[1]; else { c += V(2) / Cr * (.4f + 1.2f * r.uni()); if (c >= 1) { c = std::min(1.f, c - 1); born = true; } }
    const float size = V(1), lap = std::max(1.f, size * V(2));
    if (born) for (auto &x : g) if (!x.on) {
      const double n = s->frames; double p = double(wrap(V(0) + tr + V(4) * V(4) * .5f * r.bi() + 1)) * n; const float sz = size * (.6f + .8f * r.uni()); x.d = std::exp2(V(3) / 12 + cv(0) * 5 + V(4) * .03f * r.bi()) * float(s->rate) / Sr; if (r.uni() < V(6)) x.d = -x.d;
      x.p = p; x.w = 0; x.dw = 1 / (sz * Sr); const float pn = V(7) * r.bi(), a = .9f / std::sqrt(lap); x.l = a * (1 - pn); x.r = a * (1 + pn); x.on = true; break;
    }
    const int c2 = s->channels > 1 ? 1 : 0; const double n = s->frames;
    for (auto &x : g) if (x.on) for (int i = 0; i < N; ++i) { x.w += x.dw; if (x.w >= 1) { x.on = false; break; } x.p += double(x.d); if (x.p >= n) x.p -= n; if (x.p < 0) x.p += n; const float e = 4 * x.w * (1 - x.w), v = readAt(*s, x.p, c2 && x.r > x.l ? 1 : 0) * e * e; L[i] += v * x.l; R[i] += v * x.r; }
  }
};

struct Pulses final : Mod {
  float a = 0, b = 0, ja = 1, jb = 1, w = 0; Svf f, g;
  void run() override {
    const float rt = V(0) * std::exp2(cv(0) * 5) / Sr, q = .7f + V(3) * V(3) * V(3) * 160, jt = V(1) * .9f; f.set(V(2), q); g.set(V(2) * 1.507f, q); float *o = ao(0), *pl = ao(1); bool any = edge[1]; if (any) a = 1; const float gn = .7f + std::sqrt(q) * .55f, tw = V(4), wd = .02f + .9f * V(5), by = has(1) && V(0) < .2f;
    for (int i = 0; i < N; ++i) { float x = 0, y = 0; if (!by || a >= 1) a += std::min(.5f, rt * ja); if (a >= 1) { a -= 1; a = std::min(a, .99f); ja = 1 + jt * r.bi(); x = 1; any = true; } b += std::min(.5f, rt * 1.0137f * jb); if (b >= 1) { b -= 1; jb = 1 + jt * r.bi(); y = tw; } float l, p, h2, p2; f.run(x * gn, l, p, h2); g.run(y * gn, l, p2, h2); o[i] = tanhish((p + p2) * 1.2f + (x + y) * .25f); pl[i] = a < wd ? .7f : -.7f * wd; }
    go(2, any);
  }
};
} // namespace

// Where the card has no recordings (and in the tests): a tape made here, struck and rubbed things with rests between.
std::shared_ptr<const AtticSample> material(const std::string &path, uint32_t seed) {
  if (!path.empty()) if (auto s = atticSound(path)) if (s->frames > 2000 && s->channels > 0) return s;
  auto s = std::make_shared<AtticSample>(); s->rate = 44100; s->channels = 1; s->frames = 44100 * 9; s->data.assign(size_t(s->frames), 0.f); Rng r; r.s = seed * 2654435761u | 1; for (int k = 0; k < 4; ++k) r.next();
  for (int at = 0; at < s->frames;) {
    const int len = int(Sr * (.05f + 1.6f * r.uni() * r.uni())), kind = r.below(4); Bands<6> b; const float f0 = 80 * std::exp2(r.uni() * 4.5f); for (int k = 0; k < 6; ++k) b.set(k, f0 * (1 + float(k) * (1 + r.uni())), kind == 2 ? 3.f : 60 + 200 * r.uni());
    const float lv = .3f + .7f * r.uni(), grain = 20 + 300 * r.uni(); float c = 0;
    for (int i = 0; i < len && at + i < s->frames; ++i) { const float t = float(i) / float(len), n = r.bi(); float x = 0; if (kind == 0) x = i < 60 ? 6 * n : 0; else if (kind == 1) { c += grain / Sr; if (c >= 1) { c -= 1; x = 5 * r.bi(); } } else if (kind == 2) x = n * t; else x = n * (1 - t) * (1 - t) * .4f; alignas(16) float o[6]; b.run(x, o); float y = 0; for (float q : o) y += q; s->data[size_t(at + i)] = tanhish(y * lv * 1.2f) * .8f * std::min(1.f, float(len - i) / 400); }
    at += len + int(Sr * .4f * r.uni() * r.uni());
  }
  return s;
}
std::unique_ptr<Mod> makeSource(int kind, uint32_t seed, const std::string &source) {
  switch (kind) {
    case UkVco: return std::make_unique<Vco>(); case UkWave: return std::make_unique<Wave>(); case UkComplex: return std::make_unique<Complex>(); case UkOperator: return std::make_unique<Operator>();
    case UkHarmon: return std::make_unique<Harmon>(); case UkSwarm: return std::make_unique<Swarm>(); case UkNoise: return std::make_unique<Noise>(); case UkDust: return std::make_unique<Dust>();
    case UkCrackle: return std::make_unique<Crackle>(); case UkRungler: return std::make_unique<Rungler>(); case UkChaos: return std::make_unique<Chaos>(); case UkAttract: return std::make_unique<Attract>();
    case UkBody: return std::make_unique<Body>(); case UkString: return std::make_unique<String>(); case UkChoir: return std::make_unique<Choir>(); case UkNoInput: return std::make_unique<NoInput>();
    case UkRadio: return std::make_unique<Radio>(); case UkTape: return std::make_unique<Tape>(material(source, seed)); case UkGrains: return std::make_unique<Grains>(material(source, seed)); case UkPulses: return std::make_unique<Pulses>();
    default: return nullptr;
  }
}
} // namespace uni
} // namespace amalthea
