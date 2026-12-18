// SPDX-License-Identifier: GPL-3.0-or-later
// UNIVERSE's modulation, its clocks, sequences and logic, and its mixing (universe_mod.hpp). What moves slowly is worked
// out once a block (1378 times a second).
#include "universe_mod.hpp"
#include "universe_out.hpp"
namespace amalthea {
namespace uni {
int keyed(const Host &h, int s) { for (int d = 0; d < 12; ++d) { if (h.mask >> (((s - d - h.root) % 12 + 12) % 12) & 1) return s - d; if (h.mask >> (((s + d - h.root) % 12 + 12) % 12) & 1) return s + d; } return s; }
namespace {
struct Lfo final : Mod {
  float ph = 0;
  void run() override {
    if (edge[0]) ph = 0; ph = wrap(ph + std::min(.45f, V(0) / Cr)); const float w = clampf(V(2), .03f, .97f), s = V(1) * 3; const int k = std::min(2, int(s)); const float m = s - float(k), q = ph < w ? ph / w * .5f : .5f + (ph - w) / (1 - w) * .5f;
    auto sh = [&](int j) { return j == 0 ? sinp(q) : j == 1 ? 1 - 4 * std::fabs(q - .5f) : j == 2 ? 1 - 2 * ph : ph < w ? 1.f : -1.f; };
    const float v = sh(k) * (1 - m) + sh(k + 1) * m; co(0, v + V(3)); co(1, -v + V(3)); go(2, ph < w); lamp = v;
  }
};
struct Phases final : Mod {
  float ph[4]{}, d[4]{}, dT[4]{}; bool on = false;
  void run() override { if (!on) { on = true; const float s = r.uni(); for (float &x : ph) x = s; } for (int k = 0; k < 4; ++k) { if (r.uni() < .001f) dT[k] = r.bi(); d[k] += (dT[k] - d[k]) * .001f; ph[k] = wrap(ph[k] + V(0) / Cr * std::exp2(d[k] * V(2) * 2)); co(k, sinw(ph[k] + V(1) * float(k)) * V(3)); } lamp = out[0].v; }
};
struct Env final : Mod {
  float v = 0; bool up = false;
  void run() override { if (edge[0]) up = true; const bool g = high[0] && h->running; if (!g) up = false; if (up) { v += 1.25f * coefBlock(V(0) * .62f) * (1.25f - v); if (v >= 1) { v = 1; up = false; } } else if (g) v += (V(2) - v) * coefBlock(V(1) * .33f); else v -= v * coefBlock(V(3) * .25f); co(0, v); co(1, 1 - v); lamp = v; }
};
struct Function final : Mod {
  float t = 0; int s = 0;
  void run() override {
    if (edge[0]) s = 1; if (s == 0 && V(3) > .5f && h->running) s = 1; bool end = false;
    if (s == 1) { t += 1 / (V(0) * Cr); if (t >= 1) { t = 1; s = 2; } } else if (s == 2) { t -= 1 / (V(1) * Cr); if (t <= 0) { t = 0; s = 0; end = true; } }
    const float c = V(2), v = c < 0 ? t * (1 + c) - c * t * t * t : t * (1 - c) + c * (1 - (1 - t) * (1 - t) * (1 - t)); co(0, v); go(1, s == 1); go(2, end); lamp = v;
  }
};
struct Random final : Mod {
  float p = 1, v = 0, was = 0, sm = 0, t = 0, len = 1; bool g = false, first = true;   // (its first is always a gate: a patch begins at once)
  void run() override { if (h->started) { first = true; if (!has(0)) p = 1; } bool n = false; t += 1; if (has(0)) n = edge[0]; else { p += V(0) / Cr; if (p >= 1) { p = std::min(.99f, p - 1); n = true; } } if (n) { was = sm; v = r.bi() * V(2); g = r.uni() < V(3) || first; first = false; len = std::max(1.f, t); t = 0; }
    const float k = std::min(1.f, t / (len * (.05f + V(1)))), e = k * k * (3 - 2 * k); sm = was + (v - was) * e; co(0, v); co(1, sm); go(2, g && t < len * .5f); lamp = sm; }
};
struct Walk final : Mod {
  float x[2]{}, v[2]{};
  void run() override { const float f = V(0) / Cr, in = V(2); for (int k = 0; k < 2; ++k) { v[k] += (r.bi() * 5 * f - v[k] * f * 2) * (1.4f - in); v[k] -= x[k] * f * .05f; x[k] += v[k] * std::sqrt(f) * 1.6f; if (x[k] > 1) { x[k] = 1; v[k] = -std::fabs(v[k]) * .5f; } if (x[k] < -1) { x[k] = -1; v[k] = std::fabs(v[k]) * .5f; } co(k, x[k] * V(1)); } lamp = x[0]; }
};
struct Hold final : Mod {
  float v = 0, s = 0;
  void run() override { if (edge[1]) v = (has(0) ? clampf(cv(0), -1.5f, 1.5f) : r.bi()) * V(1); s += (v - s) * coefBlock(V(0) * .4f); co(0, s); lamp = s; }
};
struct Slew final : Mod {
  float s = 0;
  void run() override { const float x = cv(0); s += (x - s) * coefBlock(V(x > s ? 0 : 1) * .4f); co(0, s); lamp = s; }
};
struct Follow final : Mod {
  float e = 0; bool g = false;
  void run() override { float b[N]; const float *x = au(0, b); float m = 0; if (x) for (int i = 0; i < N; ++i) m = std::max(m, std::fabs(x[i])); m *= V(2) * 2.5f; e += (m - e) * coefBlock(V(m > e ? 0 : 1) * .5f); if (e > V(3)) g = true; else if (e < V(3) * .7f) g = false; co(0, std::min(1.2f, e)); go(1, g); lamp = e; }
};
struct Bounce final : Mod {
  float t = 0, len = 0, f = 0, wait = 0, e = 0;
  void drop() { len = V(0); t = len * .5f; f = 1; }
  void run() override { bool hit = false; if (edge[0] || h->started) drop(); if (f > 0) { t += 1 / Cr; if (t >= len) { t = 0; hit = true; e = f; len *= V(1) * .96f; f *= V(1); if (len < .012f || f < .03f) { f = 0; wait = V(2) * (.5f + r.uni()); } } } else if (!has(0) && (wait -= 1 / Cr) <= 0 && h->running) drop();
    const float q = len > 0 ? t / len : 0; go(0, hit); e -= e * .03f; co(1, e); co(2, f > 0 ? 4 * q * (1 - q) * f : 0); lamp = e; }
};
struct Conduct final : Mod {
  float a[3]{}, from[3]{}, to[3]{}, keep[4][3]{}; float t = 1e9f, len = 1; int n = 0; bool on = false;
  void run() override {
    bool fresh = false; if (h->running || !on) t += 1 / Cr;
    if (t >= len) { fresh = on; len = V(0) * (on ? .5f + 1.1f * r.uni() : 1); t = 0; const bool back = n > 2 && r.uni() < V(3); const int m = r.below(std::min(n, 4)); for (int k = 0; k < 3; ++k) { from[k] = a[k]; float x = r.bi(); x = (x < 0 ? -1.f : 1.f) * std::sqrt(std::fabs(x)); to[k] = back ? keep[m][k] : clampf(x * V(2), -1, 1); if (!on) { from[k] = a[k] = to[k]; } if (!back) keep[n & 3][k] = to[k]; } if (!back) ++n; on = true; ++step; }
    const float g = std::max(.02f, V(1) * V(1) * len * .9f), q = std::min(1.f, t / g), e = q * q * (3 - 2 * q); for (int k = 0; k < 3; ++k) { a[k] = from[k] + (to[k] - from[k]) * e; co(k, a[k]); } go(3, fresh); lamp = 1 - std::min(1.f, t / len);
  }
};

struct Clock final : Mod {
  float p = 0, d = 0, dT = 0; int n = 0; bool skip = false;
  void run() override {
    if (h->started || edge[0]) { p = 0; n = 0; skip = false; } if (!h->running) { for (int k = 0; k < 4; ++k) go(k, false); lamp = 0; return; }
    float bpm = V(0); if (h->bpm > 0) { static const float q[] = {.125f, .25f, 1 / 3.f, .5f, 2 / 3.f, .75f, 1, 1.5f, 2, 3, 4}; float best = 1; for (float m : q) if (std::fabs(std::log2(h->bpm * m / bpm)) < std::fabs(std::log2(h->bpm * best / bpm))) best = m; bpm = h->bpm * best; }
    if (r.uni() < .003f) dT = r.bi(); d += (dT - d) * .003f; p += bpm * 4 / 60 / Cr * std::exp2(d * V(1) * 1.6f); const float sw = (n & 1) ? 1 - V(3) * .5f : 1 + V(3) * .5f; if (p >= sw) { p -= sw; n = (n + 1) & 15; skip = r.uni() < V(2); }
    const bool f = p < .5f && !skip; go(2, f); go(1, (n & 1) == 0 && !skip); go(0, (n & 3) < 2 && !skip); go(3, n < 8); step = uint8_t(n); lamp = (n & 3) == 0 ? 1 - p : 0;
  }
};
struct Divide final : Mod {
  int c[4]{-1, -1, -1, -1};
  void run() override { if (h->started || edge[1]) for (int &x : c) x = -1; if (edge[0]) for (int k = 0; k < 4; ++k) c[k] = (c[k] + 1) % std::max(1, int(V(k))); lamp = 0; for (int k = 0; k < 4; ++k) { const bool g = high[0] && c[k] == 0; go(k, g); if (g) lamp = 1; } }
};
uint32_t euclid(int n, int k, int turn) { uint32_t m = 0; n = std::max(1, n); k = std::min(k, n); for (int i = 0; i < n; ++i) if (((i + turn) * k) % n < k) m |= 1u << i; return m; }
struct Euclid final : Mod {
  int at = -1; bool pass = true;
  void run() override { const int n = int(V(0)); pattern = euclid(n, int(V(1)), int(V(2))); if (h->started || edge[1]) at = -1; if (edge[0]) { at = (at + 1) % n; pass = r.uni() < V(3); } const bool on = at >= 0 && (pattern >> (at % n) & 1); go(0, high[0] && on && pass); go(1, high[0] && !on); go(2, high[0] && at == 0 && pass); step = uint8_t(std::max(0, at)); lamp = high[0] && on && pass; }
};
struct Turing final : Mod {
  uint32_t reg = 0; bool on = false; float v = 0;
  void run() override { if (!on) { on = true; reg = r.next(); } const int n = int(V(1)); if (edge[0]) { uint32_t b = reg >> (n - 1) & 1; if (r.uni() < V(0)) b = r.next() >> 7 & 1; reg = reg << 1 | b; v = (float(reg & 255) / 127.5f - 1) * V(2); } co(0, v); go(1, high[0] && (reg & 1)); co(2, float(reg >> 3 & 31) / 15.5f - 1); pattern = reg; step = uint8_t(n); lamp = high[0] && (reg & 1); }
};
struct Marbles final : Mod {
  float bag[16][4]{}; bool on = false; int at = 0; float x[2]{}; int wait = -1, gate = 0; bool one = false;
  void run() override {
    if (!on) { on = true; for (auto &b : bag) for (float &q : b) q = r.uni(); }
    if (edge[0]) { at = (at + 1) % std::max(1, int(V(3))); if (r.uni() >= V(2)) for (float &q : bag[at]) q = r.uni(); one = bag[at][0] < V(0); wait = int(V(1) * V(1) * .25f * Cr * r.uni());
      for (int k = 0; k < 2; ++k) { const float u = bag[at][1 + k] * 2 - 1, sp = V(4); float y = u * (sp < .5f ? std::fabs(u) * (1 - sp * 2) + sp * 2 : 1) * std::min(1.f, .1f + sp * 1.6f) + V(6) * 2 - 1; if (V(5) > .3f) { const float q = 24 - 20 * (V(5) - .3f) / .7f; y = std::round(y * q) / q; } x[k] = clampf(y, -1, 1); } gate = 0; }
    if (wait >= 0 && wait-- == 0) gate = int(Cr * .06f); const bool g = gate > 0; if (gate > 0) --gate; go(0, g && one); go(1, g && !one); if (V(5) < .05f) { out[2].v += (x[0] - out[2].v) * .05f; out[3].v += (x[1] - out[3].v) * .05f; co(2, out[2].v); co(3, out[3].v); } else { co(2, x[0]); co(3, x[1]); } step = uint8_t(at); lamp = g;
  }
};
struct Seq final : Mod {
  int at = -1;
  void run() override { if (h->started || edge[1]) at = -1; const int n = has(2) ? std::clamp(int(4.5f + cv(2) * 4), 1, 8) : 8; bool end = false; if (edge[0]) { at = (at + 1) % n; end = at == 0; } const int k = std::max(0, at); co(0, V(k)); go(1, high[0] && at >= 0); go(2, end); step = uint8_t(k); lamp = high[0]; }
};
struct Switch final : Mod {
  int at = 0, dir = 1; float g[4] = {1, 0, 0, 0};
  void run() override {
    const int n = int(V(1)); if (h->started) at = 0; if (edge[4]) { if (V(0) < .5f) at = (at + 1) % n; else if (V(0) < 1.5f) { at += dir; if (at >= n - 1 || at <= 0) dir = at <= 0 ? 1 : -1; } else at = r.below(n); } at = std::clamp(at, 0, n - 1);
    float *o = ao(0); std::fill(o, o + N, 0.f); const float k = coefBlock(V(2) * .4f); for (int j = 0; j < 4; ++j) { const float t = j == at ? 1.f : 0.f, was = g[j]; g[j] += (t - g[j]) * k; if (std::fabs(g[j] - t) < .002f) g[j] = t; if (g[j] == 0 && was == 0) continue; float b[N]; if (const float *x = au(j, b)) for (int i = 0; i < N; ++i) o[i] += x[i] * (was + (g[j] - was) * float(i + 1) / N); } step = uint8_t(at); lamp = 1;
  }
};
struct Logic final : Mod { bool hot(int k) { float b[N]; const float *x = au(k, b); float m = -9; if (x) for (int i = 0; i < N; ++i) m = std::max(m, x[i]); return m > V(k) * .98f + .01f; } void run() override { const bool a = hot(0), b = hot(1); go(0, a && b); go(1, a || b); go(2, a != b); go(3, !a); lamp = a != b; } };
struct Quant final : Mod {
  int note = -999; float s = 0; bool on = false;
  void run() override {
    const bool take = !on || !has(1) || edge[1]; bool ch = false; if (take) { const int c = int(V(0)); uint16_t m = h->mask; const bool major = (m >> 4 & 1) && !(m >> 3 & 1); if (c == 1) m = 1 | 1 << 7; else if (c == 2) m = 1; else if (c == 3) m = 0xfff; else if (c == 4) m = major ? 0x295 : 0x4a9;
      const float x = clampf(cv(0), -1.2f, 1.2f) * V(1) * 12; Host k; k.mask = m; int q = keyed(k, int(std::lround(x))); if (std::abs(q - note) >= 1 && (std::fabs(x - float(note)) > .62f || note < -900)) { note = q; ch = on; } on = true; }
    const float to = float(note) / 60 + V(2) * .2f; s += (to - s) * coefBlock(V(3) * .4f); co(0, s); go(1, ch); lamp = ch ? 1 : lamp * .95f;
  }
};
struct Burst final : Mod {
  int left = 0, n = 1; float t = 0, e = 0;
  void run() override { if (edge[0]) { left = n = int(V(0)); t = 0; } bool hit = false, end = false; if (left > 0 && (t -= 1 / Cr) <= 0) { const float q = 1 - float(left) / float(std::max(1, n)); hit = r.uni() < V(3); if (hit) e = 1 - .5f * q; t += V(1) * std::exp2(-V(2) * (q * 2 - 1) * 2.2f); if (--left == 0) end = true; } go(0, hit); e -= e * .05f; co(1, e); go(2, end); lamp = e; }
};
struct Coin final : Mod { bool hd = true; void run() override { if (edge[0]) hd = r.uni() < V(0); go(0, high[0] && hd); go(1, high[0] && !hd); lamp = high[0] ? (hd ? 1.f : -1.f) : 0; } };

// ---------------------------------------------------------------- mixing
struct Mixer final : Mod {
  float g[4]{};
  void run() override { float *o = ao(0); std::fill(o, o + N, 0.f); const float m = V(4) * V(4) * 2.04f; for (int k = 0; k < 4; ++k) { const float t = V(k) * V(k) * 2.04f * m, st = (t - g[k]) / N; float b[N]; if (const float *x = au(k, b)) { float a = g[k]; for (int i = 0; i < N; ++i) { a += st; o[i] += x[i] * a; } } g[k] = t; } if (V(5) > .01f) { const float d = 1 + V(5) * V(5) * 12, q = 1 / std::sqrt(d); for (int i = 0; i < N; ++i) o[i] = tanhish(o[i] * d) * q; } }
};
struct Stage final : Mod {
  float l[4]{}, rr[4]{}, w[4]{}; bool on = false;
  void run() override {
    if (!on) { on = true; for (float &x : w) x = r.uni(); } float *L = ao(0), *R = ao(1), b[N]; std::fill(L, L + N, 0.f); std::fill(R, R + N, 0.f); if (const float *x = au(4, b)) for (int i = 0; i < N; ++i) { L[i] = x[i]; if (!has(5)) R[i] = x[i]; } if (const float *x = au(5, b)) for (int i = 0; i < N; ++i) R[i] = x[i];
    static const float place[] = {-.8f, .8f, -.35f, .35f}; const float m = V(5) * V(5) * 2.04f; for (int k = 0; k < 4; ++k) { w[k] = wrap(w[k] + (.013f + .007f * float(k)) / Cr); const float p = clampf(place[k] * V(4) + V(6) * sinp(w[k]), -1, 1), a = V(k) * V(k) * 2.04f * m, tl = a * std::sqrt(.5f * (1 - p)) * 1.2f, tr = a * std::sqrt(.5f * (1 + p)) * 1.2f, sl = (tl - l[k]) / N, sr = (tr - rr[k]) / N; if (const float *x = au(k, b)) { float u = l[k], v = rr[k]; for (int i = 0; i < N; ++i) { u += sl; v += sr; L[i] += x[i] * u; R[i] += x[i] * v; } } l[k] = tl; rr[k] = tr; }
  }
};
struct Vca final : Mod {
  float g[2]{};
  void run() override { for (int k = 0; k < 2; ++k) { const int c = k && !has(3) ? 1 : 1 + 2 * k, s = k && !has(2) ? 0 : 2 * k; float v = clampf(V(0) + (has(c) ? cv(c) * V(1) : 0), 0, 1.2f); v = v * (1 - V(2)) + v * v * V(2); if (k && !wants(1)) break; float b[N], *o = ao(k); const float *x = au(s, b), st = (v - g[k]) / N; float a = g[k]; if (x) for (int i = 0; i < N; ++i) { a += st; o[i] = x[i] * a; } else std::fill(o, o + N, 0.f); g[k] = v; } lamp = g[0]; }
};
struct Pan final : Mod {
  float ph = 0, l = 0, rr = 0, z = 0;
  void run() override { ph = wrap(ph + V(1) / Cr); const float p = clampf(V(0) + (has(1) ? cv(1) : sinp(ph)) * V(2), -1, 1), d = V(3), a = 1 - .65f * d, tl = std::sqrt(.5f * (1 - p)) * a * 1.25f, tr = std::sqrt(.5f * (1 + p)) * a * 1.25f, k = lpCoef(18000 * std::exp2(-d * 4)); float b[N]; const float *x = au(0, b); float *L = ao(0), *R = ao(1); const float sl = (tl - l) / N, sr = (tr - rr) / N; for (int i = 0; i < N; ++i) { l += sl; rr += sr; z += ((x ? x[i] : 0) - z) * k; L[i] = z * l; R[i] = z * rr; } l = tl; rr = tr; lamp = p; }
};
struct Matrix final : Mod {
  float g[8]{};
  void run() override { for (int o = 0; o < 2; ++o) { float *y = ao(o); std::fill(y, y + N, 0.f); for (int k = 0; k < 4; ++k) { const int j = o * 4 + k; const float t = V(j), st = (t - g[j]) / N; float b[N]; if (const float *x = au(k, b)) { float a = g[j]; for (int i = 0; i < N; ++i) { a += st; y[i] += x[i] * a; } } g[j] = t; } } }
};
struct Fade final : Mod {
  float a = 0, c = 0;
  void run() override { const float f = clampf(V(0) + (has(2) ? cv(2) * .5f : 0), 0, 1), u = V(1), ta = (1 - f) * (1 - u) + std::sqrt(1 - f) * u, tb = f * (1 - u) + std::sqrt(f) * u, sa = (ta - a) / N, sb = (tb - c) / N; float b1[N], b2[N]; const float *x = au(0, b1), *y = au(1, b2); float *o = ao(0); for (int i = 0; i < N; ++i) { a += sa; c += sb; o[i] = (x ? x[i] * a : 0) + (y ? y[i] * c : 0); } a = ta; c = tb; lamp = f * 2 - 1; }
};
struct Offset final : Mod { float s = 0, f = 0; void run() override { float b[N]; const float *x = au(0, b); float *o = ao(0), *q = ao(1); const float a = (V(0) - s) / N, c = (V(1) - f) / N; for (int i = 0; i < N; ++i) { s += a; f += c; o[i] = (x ? x[i] : 0) * s + f; q[i] = -o[i]; } lamp = o[N - 1]; } };
} // namespace
void Scope::run() { float b[N]; const float *x = au(0, b); float *o = ao(0); if (x) std::memcpy(o, x, sizeof(float) * N); else std::fill(o, o + N, 0.f); const float st = 96 / (V(0) * Sr); for (int i = 0; i < N; ++i) { c += st; if (c >= 1) { c -= 1; if (at < 96) now[size_t(at++)] = clampf(o[i] * V(1) * 2.4f, -1, 1); } if (at >= 96 && was <= 0 && o[i] > 0) { shown = now; at = 0; } was = o[i]; } if (++since > 2000) { since = 0; at = 0; } lamp = o[0]; }
void Output::run() {
  float b1[N], b2[N]; const float *x = au(0, b1), *y = au(1, b2); if (!x) x = y; if (!y) y = x; const float k = lpCoef(8 + V(1) * V(1) * 400), t = V(0) * V(0) * 1.6f, was = g, st = (t - g) / N, w = V(2) * 2;
  for (int i = 0; i < N; ++i) { g += st; const float a = x ? x[i] : 0, b = y ? y[i] : 0; z[0] += (a - z[0]) * k; z[1] += (b - z[1]) * k; const float p = a - z[0], q = b - z[1], m = (p + q) * .5f, s = (p - q) * .5f * w; l[i] = (m + s) * g; r2[i] = (m - s) * g; }
  direct = 0; for (int q = 0; q < UniSpeakers; ++q) if (has(2 + q)) { float b[N]; const float *s = au(2 + q, b), sg = (t - was) / N; float e = was; direct |= uint8_t(1 << q); for (int i = 0; i < N; ++i) { e += sg; zd[q] += (s[i] - zd[q]) * k; d[q][i] = (s[i] - zd[q]) * e; } }
  g = t; lamp = std::fabs(l[0]);
}
std::unique_ptr<Mod> makeControl(int kind) {
  switch (kind) {
    case UkLfo: return std::make_unique<Lfo>(); case UkPhases: return std::make_unique<Phases>(); case UkEnv: return std::make_unique<Env>(); case UkFunction: return std::make_unique<Function>(); case UkRandom: return std::make_unique<Random>(); case UkWalk: return std::make_unique<Walk>();
    case UkHold: return std::make_unique<Hold>(); case UkSlew: return std::make_unique<Slew>(); case UkFollow: return std::make_unique<Follow>(); case UkBounce: return std::make_unique<Bounce>(); case UkConduct: return std::make_unique<Conduct>(); case UkClock: return std::make_unique<Clock>();
    case UkDivide: return std::make_unique<Divide>(); case UkEuclid: return std::make_unique<Euclid>(); case UkTuring: return std::make_unique<Turing>(); case UkMarbles: return std::make_unique<Marbles>(); case UkSeq: return std::make_unique<Seq>(); case UkSwitch: return std::make_unique<Switch>();
    case UkLogic: return std::make_unique<Logic>(); case UkQuant: return std::make_unique<Quant>(); case UkBurst: return std::make_unique<Burst>(); case UkCoin: return std::make_unique<Coin>(); case UkMixer: return std::make_unique<Mixer>(); case UkStereo: return std::make_unique<Stage>();
    case UkVca: return std::make_unique<Vca>(); case UkPan: return std::make_unique<Pan>(); case UkMatrix: return std::make_unique<Matrix>(); case UkFade: return std::make_unique<Fade>(); case UkOffset: return std::make_unique<Offset>(); case UkScope: return std::make_unique<Scope>(); case UkOut: return std::make_unique<Output>(); default: return nullptr;
  }
}
std::unique_ptr<Mod> makeMod(int kind, uint32_t seed, const std::string &source) {
  std::unique_ptr<Mod> m;
  if (kind == UkMacro) m = makeMacro(); else if (kind == UkRings) m = makeResonator(); else if (kind == UkClouds) m = makeTexture();
  if (!m) m = makeSource(kind, seed, source); if (!m) m = makeColour(kind); if (!m) m = makeSpace(kind); if (!m) m = makeControl(kind); if (!m) m = makeMatter(kind); if (!m) m = makePlace(kind); if (!m) return m;
  m->kind = kind; m->d = &uniKind(kind); m->r.s = (seed * 2654435761u) ^ 0x9e3779b9u; if (!m->r.s) m->r.s = 1; for (int k = 0; k < 3; ++k) m->r.next(); return m;
}
} // namespace uni
} // namespace amalthea
