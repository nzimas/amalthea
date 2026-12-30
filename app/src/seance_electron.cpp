// SPDX-License-Identifier: GPL-3.0-or-later
// SEANCE's electronic sounds (seance_electron.hpp).
#include "seance_electron.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <complex>
namespace amalthea::seance_make {
namespace {
constexpr int Sr = 44100; constexpr float Tau = 6.2831853f; using Wave = std::vector<float>;   // stereo, interleaved
float mirror(float v, float lo, float hi) { const float w = hi - lo; if (w <= 0) return lo; v = std::fmod(v - lo, 2 * w); if (v < 0) v += 2 * w; return lo + (v > w ? 2 * w - v : v); }
struct Filter {   // state variable
  float g = 0, k = 1, a = 0, b = 0; void set(float hz, float q) { g = std::tan(float(M_PI) * std::clamp(hz, 15.f, 18000.f) / Sr); k = 1 / q; }
  void run(float x, float &low, float &band, float &high) { const float h = (x - (k + g) * a - b) / (1 + g * (g + k)); band = g * h + a; a = band + g * h; low = g * band + b; b = low + g * band; high = h; if (!std::isfinite(a + b)) a = b = 0; }
  float low(float x) { float l, m, h; run(x, l, m, h); return l; } float band(float x) { float l, m, h; run(x, l, m, h); return m * k; }
};
struct Ease { float v = 0, by = .01f; float to(float t) { return v += (t - v) * by; } };
float easing(float seconds) { return 1 - std::exp(-1 / (std::max(1e-5f, seconds) * Sr)); }
// states that last unequally: no two in a row alike in length, some very short beside some long
std::vector<int> regimes(Dice &d, int n, float mean) { std::vector<int> v; int at = 0; float was = mean; while (at < n) { float t = std::clamp(d.gap(mean), .035f * mean, 3.2f * mean); if (std::fabs(std::log(t / was)) < .25f) t *= d.chance(.5f) ? 2.1f : .4f; was = t; v.push_back(at); at += std::max(64, int(t * Sr)); } return v; }
float place(const Tuning &t, Dice &d, float lo, float hi) { std::vector<float> in; for (float f : t.hz) if (f >= lo && f <= hi) in.push_back(f); return in.empty() ? t.near(d.ex(lo, hi)) : d.of(in); }

// ---- a waveform of a few corners, each of which walks: in height as it likes, in time only against the others, so the pitch stays
void wave(Dice &d, Wave &o, int n, const Tuning &t) {
  const int layers = 3 + d.below(4);
  for (int l = 0; l < layers; ++l) {
    const auto cut = regimes(d, n, d.u(3.5f, 9)); const float share = d.u(.42f, .75f), pan = d.u(-.9f, .9f), lg = std::sqrt(.5f - .5f * pan), rg = std::sqrt(.5f + .5f * pan); const int m = 6 + d.below(16); std::vector<float> y(size_t(m), 0.f), dy(size_t(m), 0.f), w(size_t(m), 1.f); for (auto &v : y) v = d.u(-1, 1);
    for (size_t c = 0; c < cut.size(); ++c) {
      const int from = cut[c], to = c + 1 < cut.size() ? cut[c + 1] : n; if (!d.chance(l ? share : .85f)) continue;
      const bool noise = d.chance(.18f), low = d.chance(.4f); const float hz = place(t, d, low ? 45 : 110, low ? 180 : 900), period = Sr / hz, wall = d.ex(.001f, .09f), force = wall * d.u(.2f, 1), tw = noise ? d.u(.3f, .8f) : d.ex(.002f, .12f), g = .35f / std::sqrt(float(layers) * .6f) * std::min(1.f, 1.3f - hz / 1600); const int law = d.below(3);
      double at = from; const int fade = std::min(900, (to - from) / 3); float prev = y.back(); Filter f; f.set(d.ex(1800, 9000), .7f);
      while (at < to) {
        float sum = 0; for (int k = 0; k < m; ++k) { float s = law == 0 ? d.u(-1, 1) : law == 1 ? std::clamp(std::tan(1.45f * d.u(-1, 1)) * .15f, -3.f, 3.f) : std::log((d.u() + .001f) / (1.001f - d.u() * .999f)) * .3f; if (!std::isfinite(s)) s = 0; dy[size_t(k)] = mirror(dy[size_t(k)] + s * force, -wall, wall); y[size_t(k)] = mirror(y[size_t(k)] + dy[size_t(k)], -1, 1); w[size_t(k)] = mirror(w[size_t(k)] + d.u(-tw, tw), .25f, 2.5f); sum += w[size_t(k)]; }
        const double scale = noise ? period / m : double(period) / sum; for (int k = 0; k < m; ++k) { const double long_ = std::max(1.02, w[size_t(k)] * scale); const int a = int(std::ceil(at)), b = int(std::ceil(at + long_)); for (int i = a; i < std::min(b, to); ++i) { const float x = float((i - at) / long_); const float e = std::min({1.f, float(i - from) / fade, float(to - i) / fade}), v = f.low(prev + (y[size_t(k)] - prev) * x) * e * g; o[size_t(i) * 2] += v * lg; o[size_t(i) * 2 + 1] += v * rg; } at += long_; prev = y[size_t(k)]; }
      }
    }
  }
}
// ---- a row of small populations, each fed by its neighbours, each the loudness of one partial: waves, islands and sudden order cross the spectrum
void lattice(Dice &d, Wave &o, int n, const Tuning &t) {
  const int k = 28 + d.below(20); std::vector<float> x, amp(size_t(k), 0.f), hz, lg, rg; std::vector<std::complex<float>> z(size_t(k), 1.f), turn; const int kind = d.below(3); const float low = place(t, d, 45, 130), bend = kind == 1 ? d.u(1.02f, 1.12f) : 1;
  for (int i = 0; i < k; ++i) { x.push_back(d.u(-1, 1)); float f = kind == 2 ? t.near(low * std::exp2(float(i) * 6.2f / k)) * std::exp2(d.u(-.012f, .012f)) : low * std::pow(float(i + 1), bend); if (f > 9000) f = low * float(1 + d.below(12)); hz.push_back(f); turn.push_back(std::polar(1.f, Tau * f / Sr)); const float p = d.u(-.95f, .95f); lg.push_back(std::sqrt(.5f - .5f * p)); rg.push_back(std::sqrt(.5f + .5f * p)); }
  const auto cut = regimes(d, n, 5.5f); size_t c = 0; int due = 0; float a = 1.7f, e = .3f, tick = .1f, by = .001f, floor_ = 0;
  for (int i = 0; i < n; ++i) {
    if (c < cut.size() && i == cut[c]) { ++c; a = d.u(1.42f, 1.98f); e = d.ex(.03f, .6f); tick = d.ex(.045f, .9f); by = easing(d.ex(.004f, .35f)); floor_ = d.u(-.3f, .55f); if (d.chance(.3f)) for (auto &v : x) v = .1f + d.u(-.02f, .02f); }
    if (i >= due) { due = i + int(tick * d.u(.35f, 1.8f) * Sr) + 1; auto f = [&](float v) { return 1 - a * v * v; }; const auto was = x; for (int q = 0; q < k; ++q) x[size_t(q)] = std::clamp((1 - e) * f(was[size_t(q)]) + e * .5f * (f(was[size_t((q + 1) % k)]) + f(was[size_t((q + k - 1) % k)])), -1.f, 1.f); }
    float l = 0, r = 0; for (int q = 0; q < k; ++q) { const float want = std::max(0.f, x[size_t(q)] - floor_); amp[size_t(q)] += (want * want - amp[size_t(q)]) * by; z[size_t(q)] *= turn[size_t(q)]; const float v = amp[size_t(q)] * z[size_t(q)].imag() / (1 + hz[size_t(q)] * .0007f); l += v * lg[size_t(q)]; r += v * rg[size_t(q)]; } o[size_t(i) * 2] += l * .1f; o[size_t(i) * 2 + 1] += r * .1f;
    if (!(i & 1023)) for (auto &v : z) v /= std::abs(v);
  }
}
// ---- oscillators that turn each other's phases, all by all: what turns what changes at once, and stays
void crossed(Dice &d, Wave &o, int n, const Tuning &t) {
  constexpr int M = 4; float p[M]{}, y[M]{}, w[M]{}, m[M][M]{}, to[M][M]{}, lev[M]{}, lv[M]{}; const auto cut = regimes(d, n, d.u(1.6f, 6)); size_t c = 0; const float by = easing(.012f), base = place(t, d, 55, 220); Filter fl, fr; fl.set(11000, .6f); fr.set(11000, .6f); float dip = 1; float pan[M]; for (auto &v : pan) v = d.u(-.8f, .8f); float hold[2]{};
  for (int i = 0; i < n; ++i) {
    if (c < cut.size() && i == cut[c]) { const bool first = !c; ++c; for (int a = 0; a < M; ++a) { if (first || d.chance(.4f)) { w[a] = t.near(d.chance(.7f) ? base * float(1 + d.below(7)) : d.ex(60, 1800)) / (2 * Sr); dip = 0; } lev[a] = d.chance(.55f) ? d.u(.2f, 1) : 0; for (int b = 0; b < M; ++b) if (first || d.chance(.45f)) to[a][b] = d.chance(.55f) ? (d.chance(.25f) ? d.u(.5f, 1.6f) : d.u(0, .5f)) : 0; } if (*std::max_element(lev, lev + M) <= 0) lev[d.below(M)] = .8f; }
    dip += (1 - dip) * easing(.006f); float l = 0, r = 0;
    for (int over = 0; over < 2; ++over) { float now[M]; for (int a = 0; a < M; ++a) { p[a] += w[a]; p[a] -= std::floor(p[a]); float in = 0; for (int b = 0; b < M; ++b) in += m[a][b] * y[b]; now[a] = std::sin(Tau * (p[a] + in * .5f)); } for (int a = 0; a < M; ++a) y[a] = .5f * (y[a] + now[a]); float x = 0, z = 0; for (int a = 0; a < M; ++a) { x += y[a] * lv[a] * (.5f - .5f * pan[a]); z += y[a] * lv[a] * (.5f + .5f * pan[a]); } l += .25f * (x + hold[0]); r += .25f * (z + hold[1]); hold[0] = x; hold[1] = z; }
    for (int a = 0; a < M; ++a) { lv[a] += (lev[a] - lv[a]) * by; for (int b = 0; b < M; ++b) m[a][b] += (to[a][b] - m[a][b]) * by; }
    o[size_t(i) * 2] += fl.low(l) * dip * .4f; o[size_t(i) * 2 + 1] += fr.low(r) * dip * .4f;
  }
}
// ---- a mixing desk listening to itself: three delays, each through its own filter, all into all. Nothing goes in but the least noise
void loop(Dice &d, Wave &o, int n, const Tuning &t) {
  constexpr int M = 3, Long = 8192; std::vector<float> line[M]; for (auto &v : line) v.assign(Long, 0.f); float w[M][M]{}, gain = 1, tap[M]{}, was[M]{}, x = 1; Filter f[M], out[2]; out[0].set(9000, .6f); out[1].set(9000, .6f); const auto cut = regimes(d, n, d.u(2.5f, 7)); size_t c = 0; float env[M]{}; int cross = 0, still = 0, patience = 6 + d.below(24); float power = 0, slowZ = 0, slowL = 0, lastY = 0; bool bored = false;
  for (int i = 0; i < n; ++i) {
    if (c < cut.size() && i == cut[c]) { const bool first = !c; ++c; x = 0; for (int a = 0; a < M; ++a) { was[a] = tap[a]; if (first || d.chance(.5f)) { tap[a] = std::clamp(float(Sr) / place(t, d, 50, 700), 8.f, float(Long - 8)); if (d.chance(.25f)) tap[a] = d.u(1500, Long - 10.f); f[a].set(d.ex(120, 5000), d.ex(.7f, 9)); } for (int b = 0; b < M; ++b) if (first || d.chance(.5f)) w[a][b] = d.u(-1, 1); } gain = d.u(1.05f, 2.4f); }
    if (!(i % 4410)) { const float z = std::log2(1.f + float(cross)), l2 = std::log2(1e-5f + power / 4410); cross = 0; power = 0; still = std::fabs(z - slowZ) < .12f && std::fabs(l2 - slowL) < .5f ? still + 1 : 0; slowZ += (z - slowZ) * .3f; slowL += (l2 - slowL) * .3f; if (still > patience && i < n - 8000) { still = 0; patience = 4 + d.below(28); bored = true; } }   // (it has found something and stays with it: enough of that)
    if (bored) { bored = false; x = 0; for (int a = 0; a < M; ++a) was[a] = tap[a]; const int what = d.below(4); if (what == 0) for (auto &q : w) for (auto &v : q) v = d.u(-1, 1); else if (what == 1) tap[d.below(M)] = d.chance(.4f) ? d.u(1200, Long - 10.f) : std::clamp(float(Sr) / place(t, d, 50, 900), 8.f, float(Long - 8)); else if (what == 2) for (int q = 0; q < 3; ++q) w[d.below(M)][d.below(M)] = d.chance(.5f) ? 1.8f : -1.8f; else f[d.below(M)].set(d.ex(120, 6000), d.ex(.7f, 12)); }
    x = std::min(1.f, x + 1.f / 600); float y[M]; for (int a = 0; a < M; ++a) { auto at = [&](float s) { const float q = float(i & (Long - 1)) + Long - s; const int k = int(q); const float e = q - float(k); return line[a][size_t(k & (Long - 1))] * (1 - e) + line[a][size_t((k + 1) & (Long - 1))] * e; }; y[a] = tap[a] > 1 ? (at(std::max(2.f, tap[a])) * x + at(std::max(2.f, was[a])) * (1 - x)) : 0; }
    for (int a = 0; a < M; ++a) { float in = d.u(-1, 1) * .0008f; for (int b = 0; b < M; ++b) in += w[a][b] * y[b]; float lo, ba, hi; f[a].run(in * gain, lo, ba, hi); const float v = std::tanh(ba * 1.2f + lo * .3f); env[a] += (std::fabs(v) - env[a]) * .0004f; line[a][size_t(i & (Long - 1))] = v * (1 - .55f * std::min(1.f, env[a])); }   // (each tires of being loud, so that it never settles)
    cross += (y[0] > 0) != (lastY > 0); lastY = y[0]; power += y[0] * y[0];
    o[size_t(i) * 2] += out[0].low(y[0] + .5f * y[1]) * .3f; o[size_t(i) * 2 + 1] += out[1].low(y[2] + .5f * y[1]) * .3f;
  }
}
// ---- a line of cells, each alive or not by what its neighbours were; one that comes alive strikes its note
void cells(Dice &d, Wave &o, int n, const Tuning &t) {
  static const int rules[] = {30, 45, 54, 73, 90, 105, 110, 150, 106, 129}; const int k = 30 + d.below(22); std::vector<uint8_t> v(size_t(k), 0); int rule = rules[d.below(10)]; if (d.chance(.5f)) v[size_t(k / 2)] = 1; else for (auto &q : v) q = d.chance(.4f); const float low = d.ex(70, 200); std::vector<float> hz; for (int i = 0; i < k; ++i) hz.push_back(t.near(low * std::exp2(float(i) * 5.4f / k)) * (1 + d.u(-.003f, .003f)));
  const auto cut = regimes(d, n, 7); size_t c = 0; float tick = .1f, decay = .3f, some = .5f, inharm = 0;
  for (double at = 0; at < n;) {
    if (c < cut.size() && at >= cut[c]) { ++c; tick = d.ex(.05f, 1.3f); decay = d.ex(.03f, 1.6f); some = d.u(.15f, .6f); inharm = d.chance(.4f) ? d.u(1.4f, 5.3f) : 0; if (d.chance(.45f)) rule = rules[d.below(10)]; }
    const auto was = v; int alive = 0; for (int i = 0; i < k; ++i) { const int q = was[size_t((i + k - 1) % k)] << 2 | was[size_t(i)] << 1 | was[size_t((i + 1) % k)]; v[size_t(i)] = rule >> q & 1; alive += v[size_t(i)]; } if (!alive) v[size_t(d.below(k))] = 1; if (alive == k) for (auto &q : v) q = d.chance(.4f);
    for (int i = 0; i < k; ++i) if (v[size_t(i)] && !was[size_t(i)] && d.chance(some)) {
      const int from = int(at + d.u(0, tick * .6f) * Sr), len = int(std::min(6.f * decay, 5.f) * Sr); const float p = 2 * float(i) / k - 1, g = d.u(.03f, .12f) / std::sqrt(1 + hz[size_t(i)] * .001f), lg = std::sqrt(.5f - .45f * p) * g, rg = std::sqrt(.5f + .45f * p) * g, dk = std::exp(-1 / (decay * std::sqrt(400 / (hz[size_t(i)] + 200)) * Sr));
      std::complex<float> z = 1, tz = std::polar(1.f, Tau * hz[size_t(i)] / Sr), z2 = 1, t2 = std::polar(1.f, Tau * std::min(15000.f, hz[size_t(i)] * inharm) / Sr); float e = 1; for (int q = 0; q < len && from + q < n; ++q) { z *= tz; z2 *= t2; e *= dk; const float a = std::min(1.f, q / 40.f), s = (z.imag() + (inharm > 0 ? .4f * e * z2.imag() : 0)) * e * a; o[size_t(from + q) * 2] += s * lg; o[size_t(from + q) * 2 + 1] += s * rg; } }
    at += tick * d.u(.4f, 1.9f) * Sr;
  }
}
// ---- impulses in resonances. Few, they are strokes that keep no time; many, they are a tone; between them, by steps, a grain
void pulses(Dice &d, Wave &o, int n, const Tuning &t) {
  const int layers = 2 + d.below(2);
  for (int l = 0; l < layers; ++l) {
    const auto cut = regimes(d, n, d.u(2, 6)); size_t c = 0; Filter f[4]; float g[4]{}, p[4]{}; float rate = 10, order = 0, level = 0, want = 0; double due = 0; float body = 0, bodyBy = .9f; int sign = 1;
    for (int i = 0; i < n; ++i) {
      if (c < cut.size() && i == cut[c]) { ++c; const float x = d.u(); rate = x < .35f ? d.ex(1.2f, 9) : x < .7f ? d.ex(9, 38) : place(t, d, 45, 330); order = rate > 40 ? 1 : 0; want = d.chance(l ? .7f : .9f) ? d.u(.5f, 1) : 0; bodyBy = std::exp(-1 / (d.ex(.0001f, .0025f) * Sr)); for (int k = 0; k < 4; ++k) if (d.chance(.6f) || c == 1) { const float hz = place(t, d, 120, 5200); f[k].set(hz, d.ex(6, 260)); g[k] = d.u(.3f, 1); p[k] = d.u(-.9f, .9f); } due = i; }
      level += (want - level) * .002f; float x = 0; if (i >= due) { due += order > 0 ? Sr / rate : Sr * std::clamp(d.gap(1 / rate), .15f / rate, 4 / rate); body = order > 0 ? 1 : d.u(.25f, 1); sign = order > 0 ? 1 : d.chance(.5f) ? 1 : -1; } x = body * sign; body *= bodyBy;
      const float loud = level * std::min(1.f, 5 / std::sqrt(rate)) * 1.1f; float a = 0, b = 0; for (int k = 0; k < 4; ++k) { float lo, ba, hi; f[k].run(x, lo, ba, hi); ba *= g[k] * .7f; a += ba * (.5f - .5f * p[k]); b += ba * (.5f + .5f * p[k]); } o[size_t(i) * 2] += a * loud; o[size_t(i) * 2 + 1] += b * loud;
    }
  }
}
// ---- a sound taken as the pieces between its crossings of nought: some said again and again, some left out, turned round, or made into plain waves of the same length
void wavesets(Dice &d, Wave &o, int n, const Wave &src) {
  const int m = int(src.size() / 2); if (m < 4000) return; std::vector<int> z; for (int i = 1; i < m; ++i) { const float a = src[size_t(i - 1) * 2] + src[size_t(i - 1) * 2 + 1], b = src[size_t(i) * 2] + src[size_t(i) * 2 + 1]; if (a <= 0 && b > 0 && (z.empty() || i - z.back() > 12)) z.push_back(i); } if (z.size() < 60) return;
  const auto cut = regimes(d, n, 1.8f);
  for (size_t c = 0; c < cut.size(); ++c) {
    const int from = cut[c], to = c + 1 < cut.size() ? cut[c + 1] : n, op = d.below(7), many = 2 + d.below(op == 0 ? 14 : 5), group = 1 + d.below(5); size_t k = size_t(d.below(int(z.size()) - 40)); int at = from, turn = 0; const float side = d.u(-.5f, .5f);
    while (at < to) {
      if (k + size_t(group) + 1 >= z.size()) k = size_t(d.below(int(z.size()) / 2)); const int a = z[k], b = std::min(z[k + size_t(group)], a + 6000), len = b - a; float pk = 1e-6f; for (int i = a; i < b; ++i) pk = std::max({pk, std::fabs(src[size_t(i) * 2]), std::fabs(src[size_t(i) * 2 + 1])}); const float up = std::min(6.f, .3f / pk);
      const int times = op == 0 || op == 5 ? many : 1; for (int q = 0; q < times && at < to; ++q) for (int i = 0; i < len && at < to; ++i, ++at) {
        const float x = float(i) / len; float l, r; const int s = op == 1 ? b - 1 - i : a + i;
        if (op == 2 || (op == 5 && q % 2)) { l = r = std::sin(Tau * x * group) * pk; } else if (op == 3) { l = r = (x < .5f ? .8f : -.8f) * pk * std::min(1.f, 12 * std::min(x, 1 - x)); } else { l = src[size_t(s) * 2]; r = src[size_t(s) * 2 + 1]; }
        if (op == 4 && turn % many) l = r = 0; const float e = std::min({1.f, float(at - from) / 200, float(to - at) / 200, float(i + 1) / 6, float(len - i) / 6}) * up; o[size_t(at) * 2] += l * e * (1 - side); o[size_t(at) * 2 + 1] += r * e * (1 + side); }
      k += size_t(op == 6 ? group * many : group); ++turn; }
  }
}
// ---- sand let fall grain by grain on a table: nothing, nothing, and then a slide of any size, each toppling a spark of its own
void avalanche(Dice &d, Wave &o, int n, const Tuning &t) {
  constexpr int W = 22; std::vector<int> h(W * W); for (auto &v : h) v = d.below(4); std::vector<float> hz(W); const float low = d.ex(90, 260); for (int i = 0; i < W; ++i) hz[size_t(i)] = t.near(low * std::exp2(float(i) * 5.2f / W)); const auto cut = regimes(d, n, 8); size_t c = 0; float every = .1f, wave_ = .01f, ring = .02f; int kind = 0;
  for (double at = 0; at < n; at += std::max(.004f, d.gap(every)) * Sr) {
    if (c < cut.size() && at >= cut[c]) { ++c; every = d.ex(.02f, .4f); wave_ = d.ex(.004f, .09f); ring = d.ex(.004f, .35f); kind = d.below(3); }
    std::vector<int> go{d.below(W * W)}; ++h[size_t(go[0])]; double when = at; int all = 0;
    while (!go.empty() && all < 900) { std::vector<int> then; for (int q : go) if (h[size_t(q)] >= 4) { h[size_t(q)] -= 4; ++all; const int x = q % W, y = q / W; if (x) then.push_back(++h[size_t(q - 1)] > 0 ? q - 1 : 0); if (x + 1 < W) then.push_back(++h[size_t(q + 1)] > 0 ? q + 1 : 0); if (y) then.push_back(++h[size_t(q - W)] > 0 ? q - W : 0); if (y + 1 < W) then.push_back(++h[size_t(q + W)] > 0 ? q + W : 0);
        if (all < 260 || d.chance(.3f)) { const int from = int(when + d.u(0, wave_) * Sr); const float f = hz[size_t(W - 1 - y)] * (kind == 1 ? 2.76f : 1), g = .11f * d.u(.3f, 1) / (1 + f * .0006f) / std::sqrt(1 + all * .012f), p = 2.f * x / W - 1, lg = g * std::sqrt(.5f - .45f * p), rg = g * std::sqrt(.5f + .45f * p), dk = std::exp(-1 / (ring * d.u(.5f, 1.5f) * Sr)); std::complex<float> z = 1, tz = std::polar(1.f, Tau * std::min(f, 14000.f) / Sr); float e = 1; for (int i = 0; i < Sr * 2 && e > .002f && from + i < n; ++i) { z *= tz; e *= dk; const float s = (kind == 2 ? std::tanh(4 * z.imag()) * .6f : z.imag()) * e * std::min(1.f, i / 16.f); o[size_t(from + i) * 2] += s * lg; o[size_t(from + i) * 2 + 1] += s * rg; } } }
      std::sort(then.begin(), then.end()); then.erase(std::unique(then.begin(), then.end()), then.end()); go = then; when += wave_ * Sr; }
  }
}
// ---- a sound built upwards from single numbers: a few short rows of them, put after one another by a rule, and by another rule later
void orders(Dice &d, Wave &o, int n, const Tuning &t) {
  std::vector<std::vector<float>> pool; for (int k = 0; k < 7 + d.below(6); ++k) { const float period = Sr / t.near(d.ex(110, 1600)); const int len = std::max(8, int(period + .5f)); std::vector<float> v; float at = 0; const int kind = d.below(3); for (int i = 0; i < len; ++i) { if (kind == 0) { if (i % (1 + len / 9) == 0) at = d.u(-1, 1); } else if (kind == 1) at = mirror(at + d.u(-.5f, .5f), -1, 1); else at = std::sin(Tau * float(i) / len) * d.u(.85f, 1); v.push_back(at); } pool.push_back(v); }
  const auto cut = regimes(d, n, 2.6f); Filter f[2]; f[0].set(8500, .6f); f[1].set(8500, .6f);
  for (size_t c = 0; c < cut.size(); ++c) {
    const int from = cut[c], to = c + 1 < cut.size() ? cut[c + 1] : n, rule = d.below(5), repeat = 1 + d.below(rule == 3 ? 60 : 18); std::vector<int> row; for (int k = 0; k < 2 + d.below(4); ++k) row.push_back(d.below(int(pool.size()))); const float late = d.u(0, .012f) * Sr, g = d.chance(.12f) ? 0 : d.u(.12f, .32f); std::vector<float> back(2048, 0.f); size_t turn = 0; int at = from;
    while (at < to) { int k = rule == 0 ? row[turn % row.size()] : rule == 1 ? d.of(row) : rule == 2 ? row[std::min(row.size() - 1, size_t(double(at - from) / (to - from) * row.size()))] : rule == 3 ? row[(turn / 3) % row.size()] : row[turn % 2 ? 0 : (turn / 2) % row.size()]; ++turn; const auto &v = pool[size_t(k)];
      for (int q = 0; q < repeat && at < to; ++q) for (size_t i = 0; i < v.size() && at < to; ++i, ++at) { const float e = std::min({1.f, float(at - from) / 150, float(to - at) / 150}) * g, x = v[i] * e; const size_t w = size_t(at) & 2047; const float y = back[(size_t(at) - size_t(late)) & 2047]; back[w] = x; o[size_t(at) * 2] += f[0].low(x); o[size_t(at) * 2 + 1] += f[1].low(late > 1 ? y : x); } }
  }
}
// ---- one instrument of twelve settings, of which now one, now three are something else. It remembers: it may go back to what it was
void mutant(Dice &d, Wave &o, int n, const Tuning &t) {
  for (int l = 0; l < 2; ++l) {
    float v[12]; auto draw = [&](int k) { return d.u(); }; for (int k = 0; k < 12; ++k) v[k] = draw(k); std::vector<std::array<float, 12>> kept; const auto cut = regimes(d, n, d.u(.5f, 2.6f)); size_t c = 0; float p1 = 0, p2 = 0, p3 = 0, last = 0, held = 0, quiet = 1, lev = 0; int hold = 0; Filter f; std::vector<float> comb(4096, 0.f); float s[12]{}; const float side = l ? .75f : -.75f, by = easing(.004f); bool rests = false;
    float hz = 100, ratio = 1, ring = 1;
    for (int i = 0; i < n; ++i) {
      if (c < cut.size() && i == cut[c]) { ++c; if (!kept.empty() && d.chance(.22f)) { const auto &q = d.of(kept); std::copy(q.begin(), q.end(), v); } else { std::array<float, 12> q; std::copy(v, v + 12, q.begin()); kept.push_back(q); for (int k = 1 + d.below(3); k > 0; --k) { const int at = d.below(12); v[at] = draw(at); } } rests = d.chance(.16f); const float was = hz; hz = t.near(50 * std::exp2(v[0] * 4.6f)); ratio = v[1] < .5f ? float(1 + int(v[1] * 12)) * .5f : t.near(hz * (1 + v[1] * 3)) / hz; ring = t.near(60 * std::exp2(v[4] * 5)); if (was != hz) quiet = 0; f.set(120 * std::exp2(v[6] * 6.2f), .6f + 9 * v[7] * v[7]); }
      quiet += (1 - quiet) * easing(.004f); for (int k = 0; k < 12; ++k) s[k] += (v[k] - s[k]) * by;
      p1 += hz / Sr; p1 -= std::floor(p1); p2 += hz * ratio / Sr; p2 -= std::floor(p2); p3 += ring / Sr; p3 -= std::floor(p3); float x = std::sin(Tau * (p1 + s[2] * s[2] * 1.4f * std::sin(Tau * p2) + s[8] * s[8] * .5f * last)); x = std::sin(x * (1 + 5 * s[3] * s[3])); if (s[5] > .5f) x = x * (1 - (s[5] - .5f) * 2) + x * std::sin(Tau * p3) * (s[5] - .5f) * 2; last = x;
      if (s[9] > .6f) { if (--hold <= 0) { held = x; hold = int((s[9] - .6f) * 70); } x = held; } x = f.low(x); if (s[10] > .55f) { const size_t w = size_t(i) & 4095; const int lag = std::clamp(int(Sr / (hz * 2.5f)), 4, 4000); const float y = comb[(w + 4096 - size_t(lag)) & 4095]; comb[w] = std::tanh(x + y * (s[10] - .55f) * 2); x = .6f * comb[w]; } lev += ((rests ? 0.f : .35f + .65f * v[11]) - lev) * easing(.008f);
      const float y = x * quiet * lev * .3f / (1 + .0004f * hz); o[size_t(i) * 2] += y * (1 - side) * .6f; o[size_t(i) * 2 + 1] += y * (1 + side) * .6f; }
  }
}
// ---- many plain tones, each coming and going by itself: when one is gone, it comes back as another
void partials(Dice &d, Wave &o, int n, const Tuning &t) {
  const int many = 34 + d.below(30); const float low = place(t, d, 38, 98), bend = d.chance(.5f) ? 1 : d.u(.93f, 1.09f), wide = d.u(.25f, 1); float mid = d.u(0, 1); const auto cut = regimes(d, n, 11); std::vector<float> centre, sp; for (size_t k = 0; k < cut.size(); ++k) { centre.push_back(mid); mid = mirror(mid + d.u(-.5f, .5f), 0, 1); sp.push_back(d.u() < .3f ? .12f : wide); }
  for (int q = 0; q < many; ++q) { double at = d.u(-4, 3) * Sr;
    while (at < n) { size_t c = 0; while (c + 1 < cut.size() && cut[c + 1] <= at) ++c; const float x = std::clamp(centre[c] + d.bell() * .33f * sp[c], 0.f, 1.f); const float f = low * std::pow(std::max(1.f, std::round(std::exp2(x * 5.6f))), bend), len = d.ex(1.2f, 11) * std::sqrt(500 / (f + 250)) + .4f; const int from = int(at), N = int(len * Sr); const float g = .05f / (1 + f * .0008f) * d.u(.3f, 1), p = d.u(-1, 1), lg = g * std::sqrt(.5f - .5f * p), rg = g * std::sqrt(.5f + .5f * p), up = d.u(.15f, .7f), odd = std::exp2(d.u(-.004f, .004f));
      if (f < 9500) { std::complex<float> z = std::polar(1.f, d.u(0, Tau)), tz = std::polar(1.f, Tau * f * odd / Sr); for (int i = 0; i < N; ++i) { z *= tz; const int k = from + i; if (k < 0) continue; if (k >= n) break; const float a = float(i) / N, e = a < up ? a / up : (1 - a) / (1 - up), s = z.imag() * e * e * (3 - 2 * e); o[size_t(k) * 2] += s * lg; o[size_t(k) * 2 + 1] += s * rg; } }
      at += N + d.gap(.6f) * Sr; } }
}
// ---- noise heard through a few slits, each so narrow that it is nearly a tone; the slits open and shut, and when shut move
void bands(Dice &d, Wave &o, int n, const Tuning &t) {
  const int many = 9 + d.below(8); for (int q = 0; q < many; ++q) { double at = d.u(-3, 5) * Sr; while (at < n) { const int from = int(at), N = int(d.ex(.12f, 10) * Sr); const float hz = place(t, d, 90, 5200), quality = d.ex(18, 700), p = d.u(-1, 1), g = .9f * std::sqrt(quality / hz) * d.u(.4f, 1), up = d.chance(.25f) ? .01f : d.u(.2f, .8f); Filter a, b; a.set(hz, quality); b.set(hz, quality * .6f); for (int i = 0; i < N; ++i) { const int k = from + i; if (k < 0) continue; if (k >= n) break; const float x = float(i) / N, e = x < up ? x / up : (1 - x) / (1 - up), s = b.band(a.band(d.u(-1, 1))) * e * e * g; o[size_t(k) * 2] += s * (.5f - .5f * p); o[size_t(k) * 2 + 1] += s * (.5f + .5f * p); } at += N + d.gap(1.6f) * Sr; } }
}
// ---- a point drawn round and round by three equations, at the speed of a tone. By how hard it is driven it goes round, doubles, or never comes back the same
void orbit(Dice &d, Wave &o, int n, const Tuning &t) {
  for (int l = 0; l < 2; ++l) {
    const auto cut = regimes(d, n, d.u(1.8f, 6)); size_t c = 0; const int kind = d.below(2); double x = .1 + d.u(0, .1f), y = 0, z = .1, a = .2, b = .2, k = 5.7, dt = .01; float quiet = 0, level = 0, want = 1, dc[2]{}; Filter f; f.set(7000, .7f); const float p = l ? .7f : -.7f;
    for (int i = 0; i < n; ++i) {
      if (c < cut.size() && i == cut[c]) { ++c; const float hz = place(t, d, 50, 420); quiet = 0; if (kind) { k = d.u(2.4f, 17); b = .2; a = d.u(.1f, .32f); dt = hz * 5.9 / Sr; } else { k = d.u(20, 160); a = 10; b = 8. / 3; dt = hz * .75 / Sr; } want = d.chance(l ? .7f : .92f) ? 1 : 0; }
      const int steps = std::clamp(int(std::ceil(dt / (kind ? .06 : .008))), 1, 12); const double h = dt / steps; for (int q = 0; q < steps; ++q) { double dx, dy, dz; auto go = [&](double X, double Y, double Z) { if (kind) { dx = -Y - Z; dy = X + a * Y; dz = b + Z * (X - k); } else { dx = a * (Y - X); dy = X * (k - Z) - Y; dz = X * Y - b * Z; } }; go(x, y, z); const double mx = x + dx * h * .5, my = y + dy * h * .5, mz = z + dz * h * .5; go(mx, my, mz); x += dx * h; y += dy * h; z += dz * h; if (!(std::fabs(x) + std::fabs(y) + std::fabs(z) < 1e4)) { x = .1; y = 0; z = kind ? .1 : k; } }
      quiet += (1 - quiet) * .003f; level += (want - level) * .002f; const float s = float(kind ? x / 12 : x / 22), u = float(kind ? y / 12 : (z - k) / 30); dc[0] += (s - dc[0]) * .003f; dc[1] += (u - dc[1]) * .003f; const float v = f.low(std::tanh(s - dc[0])) * quiet * level * .32f, w = std::tanh(u - dc[1]) * quiet * level * .1f; o[size_t(i) * 2] += v * (.5f - .5f * p) + w * (.5f + .5f * p); o[size_t(i) * 2 + 1] += v * (.5f + .5f * p) + w * (.5f - .5f * p); }
  }
}
// ---- a small network that listens to itself, step by step: it settles, is driven harder, grows hot, breaks into another state, and in the end its parts give up one by one
void circuit(Dice &d, Wave &o, int n, const Tuning &t) {
  constexpr int M = 6; const int beings = 2 + d.below(2);
  for (int l = 0; l < beings; ++l) {
    float w[M][M], b[M], x[M]{}; bool dead[M]{}; std::vector<std::array<float, M>> past; for (auto &r : w) for (auto &v : r) v = d.chance(.4f) ? 0 : d.u(-1, 1); for (auto &v : b) v = d.u(-.5f, .5f); int lag[M][M]; for (auto &r : lag) for (auto &v : r) v = 1 + d.below(7);
    float heat = 0, sPrev = 0, amp = 0, p1 = 0, p2 = 0, idx = 0, rg = 0, quiet = 1, hz = place(t, d, 60, 300), to = hz; const float home = hz, step = d.ex(.09f, .7f), limit = d.u(2.5f, 6), pan = d.u(-.85f, .85f), ratio = d.u(.5f, 4.5f), burn = d.u(.8f, .95f); int due = int(d.u(0, 3) * Sr), jumps = 0; Filter f; f.set(1000, 1);
    for (int i = 0; i < n; ++i) { const float at = float(i) / n;
      if (i >= due) { due = i + int(step * d.u(.35f, 1.9f) * Sr); std::array<float, M> now; for (int a = 0; a < M; ++a) now[size_t(a)] = x[a]; past.push_back(now); const float g = .8f + 1.8f * std::min(1.f, at * 1.4f); float moved = 0; for (int a = 0; a < M; ++a) if (!dead[a]) { float in = b[a]; for (int q = 0; q < M; ++q) { const int from = int(past.size()) - lag[a][q]; in += w[a][q] * (from >= 0 ? past[size_t(from)][size_t(q)] : 0); } const float v = std::tanh(g * in); moved += std::fabs(v - x[a]); x[a] = v; } heat = heat * .97f + moved / M; if (heat > limit) { heat = 0; ++jumps; for (int k = 0; k < 2; ++k) std::swap(w[d.below(M)][d.below(M)], w[d.below(M)][d.below(M)]); for (auto &v : b) v = d.u(-.6f, .6f); } if (at > burn && d.chance(.12f)) dead[d.below(M)] = true;
        const float f0 = t.near(home * std::exp2(std::round(x[0] * 4) * .5f)); if (f0 != to) { to = f0; quiet = 0; hz = to; } f.set(200 * std::exp2(2.3f + 2.3f * x[2]), 1 + 7 * std::fabs(x[4])); }
      quiet += (1 - quiet) * easing(.012f); idx += ((x[1] + 1) * .55f - idx) * .003f; rg += (std::max(0.f, x[3]) - rg) * .003f; int gone = 0; for (bool q : dead) gone += q; amp += (std::max(0.f, .35f + .65f * x[5]) * (gone > 4 ? 0 : 1) - amp) * .0015f; p1 += hz / Sr; p1 -= std::floor(p1); p2 += hz * ratio / Sr; p2 -= std::floor(p2); const float m = std::sin(Tau * p2); float s = std::sin(Tau * (p1 + idx * m * .6f + .3f * rg * sPrev)); sPrev = s; s = f.low(s * (1 - rg) + s * m * rg) * amp * quiet * std::min(1.f, (n - i) / 4000.f) * .4f / std::sqrt(float(beings)); o[size_t(i) * 2] += s * (1 - pan) * .7f; o[size_t(i) * 2 + 1] += s * (1 + pan) * .7f; }
  }
}
// ---- one curve put through itself again and again: what goes in moves by almost nothing, what comes out breaks like surf, and nearly repeats
void folded(Dice &d, Wave &o, int n, const Tuning &t) {
  const float home = d.u(-1, 1);
  for (int l = 0; l < 2; ++l) { const auto cut = regimes(d, n, d.u(1.2f, 4.5f)); Filter f, h; f.set(6500, .6f); h.set(35, .7f); const float p = l ? .6f : -.6f;
    for (size_t c = 0; c < cut.size(); ++c) { const int from = cut[c], to = c + 1 < cut.size() ? cut[c + 1] : n; if (!d.chance(l ? .6f : .88f)) continue; const int times = 5 + d.below(8); const float r0 = d.u(3, 3.95f), dr = d.u(-.15f, .15f), at = home + d.u(-.2f, .2f), wide = d.ex(.0005f, .1f), g = d.u(.12f, .4f); double ph = d.u(); const double w = (d.chance(.6f) ? place(t, d, 40, 220) : d.ex(.5f, 12)) / Sr; const float in = d.chance(.4f) ? .004f : d.u(.05f, .4f), sec = float(to - from) / Sr, out = d.u(.1f, .7f);
      for (int i = from; i < to; ++i) { const float y = float(i - from) / (to - from), r = r0 + dr * std::floor(y * 8) / 8; ph += w; if (ph >= 1) ph -= 1; float v = 0; for (int over = 0; over < 2; ++over) { float x = at + wide * std::sin(Tau * float(ph + w * .5 * over)); for (int k = 0; k < times; ++k) x = std::sin(r * x); v += .5f * x; } float lo, ba, hi; h.run(f.low(v), lo, ba, hi); const float e = std::min({1.f, y * sec / in, (1 - y) / out}) * g; o[size_t(i) * 2] += hi * e * (.5f - .5f * p); o[size_t(i) * 2 + 1] += hi * e * (.5f + .5f * p); } } }
}
// ---- two oscillators that set each other's pitch through a row of eight switches: it all but repeats
void havoc(Dice &d, Wave &o, int n, const Tuning &t) {
  for (int l = 0; l < 2; ++l) { const auto cut = regimes(d, n, d.u(1.4f, 5)); size_t c = 0; int reg = 1 + d.below(254), rung = 0; double pa = 0, pb = 0; float a = 20, b = 100, ka = 1, kb = 1, jit = 1, open = 2000, q = 2, quiet = 0, level = 0, want = 1; bool other = true; Filter f; float hz = 100; const float p = l ? .65f : -.65f;
    for (int i = 0; i < n; ++i) {
      if (c < cut.size() && i == cut[c]) { ++c; for (int k = 0; k < (c == 1 ? 9 : 2); ++k) switch (c == 1 ? k % 6 : d.below(6)) { case 0: a = d.ex(3, 700); break; case 1: b = place(t, d, 60, 900); break; case 2: ka = d.u(0, 3.5f); break; case 3: kb = d.u(0, 3.5f); break; case 4: other = d.chance(.75f); break; default: open = d.ex(200, 6000); q = d.ex(.8f, 9); } want = d.chance(l ? .65f : .9f) ? 1 : 0; quiet = 0; }
      const float cv = float((reg & 1) + 2 * (reg >> 3 & 1) + 4 * (reg >> 6 & 1)) / 7; pa += a * std::exp2(ka * cv) * jit / Sr; if (pa >= 1) { pa -= std::floor(pa); reg = (reg << 1 | int((pb < .5) != (other && (reg >> 7 & 1)))) & 255; jit = a < 20 ? d.u(.5f, 2) : 1; const float to = t.near(b * std::exp2(kb * cv)); if (std::fabs(to - hz) > 1) quiet *= .5f; hz = to; if (rung++ % 4 == 0) f.set(open * (.3f + cv), q); }
      pb += hz / Sr; if (pb >= 1) pb -= std::floor(pb); const float tri = float(4 * std::fabs(pb - .5) - 1), s = f.low(std::tanh((tri - (2 * cv - 1)) * 6) * .5f + tri * .3f); quiet += (1 - quiet) * .006f; level += (want - level) * .002f; const float v = s * quiet * level * .3f; o[size_t(i) * 2] += v * (.5f - .5f * p); o[size_t(i) * 2 + 1] += v * (.5f + .5f * p); } }
}
// ---- a ring of cells, each pulled by its two neighbours, read round and round as a wave: a tone condenses out of noise, is hurt, heals or does not
void ring(Dice &d, Wave &o, int n, const Tuning &t) {
  for (int l = 0; l < 2; ++l) { const int N = std::clamp(int(Sr / place(t, d, 45, 420)), 60, 1100); std::vector<float> x, y(size_t(N), 0.f); const int m = 1 + d.below(20); const bool calm = d.chance(.6f); for (int i = 0; i < N; ++i) x.push_back(calm ? .5f + .4f * std::sin(Tau * float(i * m) / N) : d.u()); float w = 5.f / 9, K = 1, e = .3f, level = 0, want = 1; const auto cut = regimes(d, n, 2.4f); size_t c = 0; Filter f, h; f.set(6000, .6f); h.set(30, .7f); const float p = l ? .7f : -.7f; int slow = 1, turn = 0;
    for (int i = 0, k = 0; i < n; ++i) { if (c < cut.size() && i >= cut[c]) { ++c; const int what = d.below(3); if (what == 0) w = d.u(.05f, .95f); else if (what == 1) K = d.u(.2f, 1.3f); else e = d.ex(.04f, 1); const int from = d.below(N); for (int q = 0; q < N / 8; ++q) x[size_t((from + q) % N)] = d.u(); want = d.chance(l ? .65f : .9f) ? 1 : 0; slow = 1 + d.below(9); }
      if (k == N) { k = 0; if (++turn % slow == 0) { std::vector<float> &u = y; for (int q = 0; q < N; ++q) u[size_t(q)] = x[size_t(q)] + w - K / Tau * std::sin(Tau * x[size_t(q)]); for (int q = 0; q < N; ++q) { const float v = (1 - e) * u[size_t(q)] + e * .5f * (u[size_t(q ? q - 1 : N - 1)] + u[size_t(q + 1 < N ? q + 1 : 0)]); x[size_t(q)] = v - std::floor(v); } } }
      level += (want - level) * .0015f; float lo, ba, hi; h.run(f.low(std::sin(Tau * x[size_t(k)])), lo, ba, hi); ++k; const float v = hi * level * .25f; o[size_t(i) * 2] += v * (.5f - .5f * p); o[size_t(i) * 2 + 1] += v * (.5f + .5f * p); } }
}
void fft(std::vector<std::complex<float>> &a) { const size_t n = a.size(); for (size_t i = 1, j = 0; i < n; ++i) { size_t b = n >> 1; for (; j & b; b >>= 1) j ^= b; j ^= b; if (i < j) std::swap(a[i], a[j]); } for (size_t len = 2; len <= n; len <<= 1) { const std::complex<float> wl = std::polar(1.f, -Tau / float(len)); for (size_t i = 0; i < n; i += len) { std::complex<float> w = 1; for (size_t k = 0; k < len / 2; ++k) { const auto u = a[i + k], v = a[i + k + len / 2] * w; a[i + k] = u + v; a[i + k + len / 2] = u - v; w *= wl; } } } }
}
float Tuning::near(float f) const { if (hz.empty()) return f; float at = hz[0]; for (float h : hz) if (std::fabs(std::log(h / f)) < std::fabs(std::log(at / f))) at = h; return at; }
const char *processName(int p) { static const char *n[] = {"CORNERS", "LATTICE", "CROSSED", "SELF", "CELLS", "PULSES", "WAVESETS", "SAND", "NUMBERS", "MUTANT", "PARTIALS", "SLITS", "ORBIT", "CIRCUIT", "FOLDS", "HAVOC", "RING"}; static_assert(sizeof n / sizeof *n == Processes, "a name a process"); return n[std::clamp(p, 0, Processes - 1)]; }
// What is kept: not silent, not hiss, not one thing for ever, no siren.
float Trait::fault() const { if (peak < .0015f || rms < .0004f) return 9; float f = 0; auto over = [&](float v, float most) { f = std::max(f, v / most); }; over(silent, .7f); if (change < .2f) over(flat, .32f); over(siren, .035f); if (change < .07f) f = std::max(f, 1 + (.07f - change) * 10); if (bright > 7000) f = std::max(f, bright / 7000); return f; }
Trait measureTrait(const Wave &x) {
  Trait t; const int n = int(x.size() / 2); double q = 0; for (float v : x) { t.peak = std::max(t.peak, std::fabs(v)); q += double(v) * v; } t.rms = float(std::sqrt(q / std::max<size_t>(1, x.size()))); if (n < 3 * Sr) { t.change = 1; return t; }
  constexpr int N = 4096, Bands = 28; const int hop = std::max(2048, (n - N) / 500); std::vector<std::complex<float>> a(N); std::vector<std::array<float, Bands>> second; std::array<float, Bands> sum{}; int inSecond = 0, frames = 0, quiet = 0, all = 0, run = 0, dir = 0, slid = 0; float runBy = 0, was = 0; std::vector<float> flats, centres; const int per = std::max(1, Sr / hop);
  for (int i = 0; i + N <= n; i += hop) { float e2 = 0; for (int k = 0; k < N; ++k) { const float v = .5f * (x[size_t(i + k) * 2] + x[size_t(i + k) * 2 + 1]); e2 += v * v; a[size_t(k)] = v * (.5f - .5f * std::cos(Tau * k / N)); } ++all; const bool heard = std::sqrt(e2 / N) > .03f * t.rms; if (!heard) { ++quiet; run = 0; was = 0; }
    if (heard) { fft(a); double tot = 0, lg = 0, cen = 0; int top = 5; float best = 0; int bins = 0; for (int k = 5; k < 1114; ++k) { const float e = std::norm(a[size_t(k)]) + 1e-12f; tot += e; lg += std::log(e); cen += double(e) * k; ++bins; if (e > best) { best = e; top = k; } sum[size_t(std::clamp(int(std::log2(float(k) / 5) * 3.6f), 0, Bands - 1))] += e; } ++frames; flats.push_back(float(std::exp(lg / bins) / (tot / bins))); centres.push_back(float(cen / tot) * Sr / N);
      const float l = .5f * std::log(std::norm(a[size_t(top - 1)]) + 1e-12f), c = .5f * std::log(best), r = .5f * std::log(std::norm(a[size_t(top + 1)]) + 1e-12f), dd = l - 2 * c + r, f = (float(top) + (dd < 0 ? .5f * (l - r) / dd : 0)); const bool clear = best > 100 * tot / bins; const float cents = was > 0 ? 1200 * std::log2(f / was) : 0; const int way = clear && std::fabs(cents) > 8 && std::fabs(cents) < 200 ? (cents > 0 ? 1 : -1) : 0; if (way && way == dir) { ++run; runBy += std::fabs(cents); } else { run = way ? 1 : 0; runBy = std::fabs(cents); } dir = way; if (run >= 5 && runBy > 100) slid += run == 5 ? 5 : 1; was = clear ? f : 0; }
    if (++inSecond >= per) { double s = 0; for (float v : sum) s += v; std::array<float, Bands> u{}; if (s > 1e-9) for (int k = 0; k < Bands; ++k) u[size_t(k)] = std::sqrt(float(sum[size_t(k)] / s)); second.push_back(u); sum.fill(0); inSecond = 0; } }
  auto median = [](std::vector<float> v) { if (v.empty()) return 0.f; std::nth_element(v.begin(), v.begin() + long(v.size() / 2), v.end()); return v[v.size() / 2]; }; t.flat = median(flats); t.bright = median(centres); t.silent = all ? float(quiet) / all : 0; t.siren = frames ? float(slid) / frames : 0; std::vector<float> ch; for (size_t k = 2; k < second.size(); ++k) { float dot = 0; for (int b = 0; b < Bands; ++b) dot += second[k][size_t(b)] * second[k - 2][size_t(b)]; ch.push_back(std::sqrt(std::max(0.f, 1 - dot))); } t.change = median(ch); return t;
}
std::vector<float> samplesOf(const SeanceSound &s) { Wave x(s.pcm.size()); for (size_t i = 0; i < x.size(); ++i) x[i] = s.pcm[i] / 32768.f; return x; }
std::shared_ptr<const SeanceSound> asSound(Wave &x, const std::string &set, const std::string &name, bool pitched) {
  auto s = std::make_shared<SeanceSound>(); s->set = set; s->name = name; s->frames = int(x.size() / 2); const int n = s->frames; float a[2]{}, b[2]{}, pk = 1e-6f; for (int i = 0; i < n; ++i) for (int c = 0; c < 2; ++c) { float &v = x[size_t(i) * 2 + size_t(c)]; if (!std::isfinite(v)) v = 0; const float y = v - a[c] + .9965f * b[c]; a[c] = v; b[c] = y; v = y; }   // (no more than 25 Hz of nothing)
  for (int i = 0; i < std::min(n, 220); ++i) for (int c = 0; c < 2; ++c) x[size_t(i) * 2 + size_t(c)] *= float(i) / 220; for (int i = 0; i < std::min(n, 2200); ++i) for (int c = 0; c < 2; ++c) x[size_t(n - 1 - i) * 2 + size_t(c)] *= float(i) / 2200; for (float v : x) pk = std::max(pk, std::fabs(v)); s->pcm.resize(x.size()); for (size_t i = 0; i < x.size(); ++i) s->pcm[i] = int16_t(std::lround(x[i] * .89f / pk * 32767)); seanceMeasure(*s); if (!pitched) s->pitch = 0; return s;
}
std::shared_ptr<const SeanceSound> electron(int process, uint32_t seed, float seconds, const Tuning &t, const SeanceSound *on, Trait *said, const std::vector<uint32_t> &twist) {
  const int n = std::max(2000, int(seconds * Sr)); Wave best; Trait got; float least = 99; Dice s(seed ^ uint32_t(process) * 0x9e3779b1u);
  for (int tries = 0; tries < 7 && least > .999f; ++tries) {
    Dice d(s.next()); d.twist = twist; Wave o(size_t(n) * 2, 0.f);
    switch (process) {
      case EpWave: wave(d, o, n, t); break; case EpLattice: lattice(d, o, n, t); break; case EpCrossed: crossed(d, o, n, t); break; case EpLoop: loop(d, o, n, t); break; case EpCells: cells(d, o, n, t); break; case EpPulses: pulses(d, o, n, t); break;
      case EpWavesets: { if (on) wavesets(d, o, n, samplesOf(*on)); else { Wave q(size_t(8 * Sr) * 2, 0.f); (d.chance(.5f) ? crossed : d.chance(.5f) ? orbit : mutant)(d, q, 8 * Sr, t); wavesets(d, o, n, q); } break; }
      case EpAvalanche: avalanche(d, o, n, t); break; case EpOrders: orders(d, o, n, t); break; case EpMutant: mutant(d, o, n, t); break; case EpPartials: partials(d, o, n, t); break; case EpBands: bands(d, o, n, t); break; case EpOrbit: orbit(d, o, n, t); break; case EpFolded: folded(d, o, n, t); break; case EpHavoc: havoc(d, o, n, t); break; case EpRing: ring(d, o, n, t); break; default: circuit(d, o, n, t); break;
    }
    for (float &v : o) if (!std::isfinite(v)) v = 0; const Trait r = measureTrait(o); const float f = r.fault(); if (f < least) { least = f; best.swap(o); got = r; }
  }
  if (said) *said = got; if (best.empty()) best.assign(size_t(n) * 2, 0.f); return asSound(best, processName(process), processName(process));
}
std::shared_ptr<const SeanceSound> borrowed(uint32_t seed, float seconds, const SeanceSound &body, const SeanceSound &nerves) {   // each partial of the one moves as the same partial of the other moved
  constexpr int N = 2048, Hop = 512, Bins = N / 2; const int n = std::max(4 * N, int(seconds * Sr)); Dice d(seed); Wave o(size_t(n) * 2, 0.f); const Wave A = samplesOf(body), B = samplesOf(nerves); const int na = body.frames, nb = nerves.frames; if (na < 2 * N || nb < 2 * N) return asSound(o, "NERVES", "NERVES"); const int fa = d.below(std::max(1, na - n)), fb = d.below(std::max(1, nb - n));
  for (int c = 0; c < 2; ++c) { std::vector<float> m(Bins, 0.f), pa(Bins, 0.f), pb(Bins, 0.f); std::vector<uint8_t> mut(Bins, 0); Dice z(seed ^ 0x55u); double until = 0; int way = 0; float share = .5f; std::vector<std::complex<float>> a(N), b(N);
    for (int i = 0; i + N < n; i += Hop) { if (i >= until) { until = i + z.u(.5f, 5) * Sr; share = z.u(.15f, 1); way = z.below(3); const int clump = z.chance(.5f) ? 2 : 2 + z.below(38); for (int k = 0; k < Bins; k += clump) { const bool y = z.chance(share); for (int q = k; q < std::min(Bins, k + clump); ++q) mut[size_t(q)] = y; } }
      for (int k = 0; k < N; ++k) { const float h = .5f - .5f * std::cos(Tau * k / N); a[size_t(k)] = A[size_t((fa + i + k) % na) * 2 + size_t(c)] * h; b[size_t(k)] = B[size_t((fb + i + k) % nb) * 2 + size_t(c)] * h; } fft(a); fft(b); std::vector<std::complex<float>> y(N, 0.f);
      for (int k = 1; k < Bins; ++k) { const float ma = std::abs(a[size_t(k)]), mb = std::abs(b[size_t(k)]), da = ma - pa[size_t(k)], db = mb - pb[size_t(k)]; pa[size_t(k)] = ma; pb[size_t(k)] = mb; const bool u = mut[size_t(k)]; const float by = !u ? da : way == 0 ? db : way == 1 ? (da < 0 ? -1 : 1) * std::fabs(db) : (db < 0 ? -1 : 1) * std::fabs(da); m[size_t(k)] = std::clamp(.985f * (m[size_t(k)] + by), 0.f, 2 * std::max(ma, mb)); const auto &ph = u ? b[size_t(k)] : a[size_t(k)]; const float ab = std::abs(ph); if (ab > 1e-9f) y[size_t(k)] = ph * (m[size_t(k)] / ab); }
      for (auto &v : y) v = std::conj(v); fft(y); for (int k = 0; k < N; ++k) o[size_t(i + k) * 2 + size_t(c)] += y[size_t(k)].real() * (.5f - .5f * std::cos(Tau * k / N)) * (2.f / N) * .66f; } }
  return asSound(o, "NERVES", "NERVES");
}
}
