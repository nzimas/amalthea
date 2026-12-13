#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// The short-time Fourier transform MELT and MINCE share (docs/MELT.md, docs/MINCE.md): GRM Tools' conventions, from our
// study of its Fusion and Grinder (~/development/grm-dsp-research, ~/tools/grm_re), written here from the formulas.
//   frames     N from 4 to 131072 (chosen while running), a hop of N / 4, the window 0.5 - 0.5 cos(2 pi i / (N - 1)) before
//              the transform and after its inverse;
//   spectra    N / 2 bins of (re, im), bin 0 holding (DC, Nyquist) and treated as any other bin, as the plug-ins do;
//              the forward transform is the plain sum, the inverse its exact inverse.
// The transform: a Stockham radix-4 FFT (no bit reversal; each pass reads one buffer and writes the other, its inner
// loops long and vectorised). Every loop takes a range, so a long frame's work is shared out over many 64-sample blocks
// (FrameJob): no block carries a whole frame of 131072.
#include "attic_internal.hpp"
#include <array>
#include <cmath>
#include <cstdint>
#include <memory>
#include <mutex>
#include <vector>
namespace amalthea {
namespace attic {
#if defined(__GNUC__)
#define ATTIC_RESTRICT __restrict__
#else
#define ATTIC_RESTRICT
#endif

struct StftPlan {
  int log = 0, N = 0, M = 0, passes = 0;   // N real points, M = N / 2 complex ones (and bins)
  std::vector<float> tw;                   // exp(-2 pi i k / M), k < M
  std::vector<float> rt;                   // exp(-2 pi i k / N), k <= M / 2
  std::vector<float> win;                  // GRM's window
  std::vector<float> root;                 // sqrt(k / M): a bin's place on the frequency axis
  explicit StftPlan(int l) : log(l), N(1 << l), M(N / 2) {
    for (int n = M; n > 1; n = n >= 4 ? n / 4 : n / 2) ++passes;
    tw.resize(size_t(2 * M));
    for (int k = 0; k < M; ++k) { const double a = 2 * M_PI * k / M; tw[size_t(2 * k)] = float(std::cos(a)); tw[size_t(2 * k + 1)] = float(-std::sin(a)); }
    rt.resize(size_t(M + 2));
    for (int k = 0; k <= M / 2; ++k) { const double a = 2 * M_PI * k / N; rt[size_t(2 * k)] = float(std::cos(a)); rt[size_t(2 * k + 1)] = float(-std::sin(a)); }
    win.resize(size_t(N));
    for (int i = 0; i < N; ++i) win[size_t(i)] = float(0.5 - 0.5 * std::cos(2 * M_PI * i / (N - 1)));
    root.resize(size_t(M));
    for (int k = 0; k < M; ++k) root[size_t(k)] = std::sqrt(float(k) / float(M));
  }
  // Pass t works on this many butterflies.
  int count(int t) const { return (M >> (2 * t)) >= 4 ? M / 4 : M / 2; }
};
// A size's tables: made once, kept for every module (call it in prepare(), never on the audio thread).
inline const StftPlan *stftPlan(int log) {
  static std::mutex lock;
  static std::array<std::unique_ptr<StftPlan>, 18> plans;
  std::lock_guard<std::mutex> g(lock);
  auto &p = plans[size_t(std::clamp(log, 2, 17))];
  if (!p) p.reset(new StftPlan(std::clamp(log, 2, 17)));
  return p.get();
}

// One pass of the M-point complex FFT, x -> y, butterflies [from, to). Back: the inverse (unscaled).
template <bool Back> inline void stftPass(const StftPlan &P, int t, const float *x, float *y, int from, int to) {
  const int s = 1 << (2 * t), n = P.M >> (2 * t);
  if (n == 2) {
    const float *ATTIC_RESTRICT a = x, *ATTIC_RESTRICT b = x + 2 * s;
    float *ATTIC_RESTRICT u = y, *ATTIC_RESTRICT v = y + 2 * s;
    for (int i = 2 * from; i < 2 * to; ++i) { const float p = a[i], q = b[i]; u[i] = p + q; v[i] = p - q; }
    return;
  }
  const int quarter = P.M / 4;
  for (int e = from; e < to;) {
    const int p = e >> (2 * t), q0 = e - p * s, q1 = std::min(s, q0 + to - e);
    const float *w = P.tw.data();
    const float sg = Back ? -1.f : 1.f;
    const float w1r = w[2 * p * s], w1i = sg * w[2 * p * s + 1], w2r = w[4 * p * s], w2i = sg * w[4 * p * s + 1], w3r = w[6 * p * s], w3i = sg * w[6 * p * s + 1];
    const float *ATTIC_RESTRICT a = x + 2 * s * p, *ATTIC_RESTRICT b = a + 2 * quarter, *ATTIC_RESTRICT c = b + 2 * quarter, *ATTIC_RESTRICT d = c + 2 * quarter;
    float *ATTIC_RESTRICT y0 = y + 8 * s * p, *ATTIC_RESTRICT y1 = y0 + 2 * s, *ATTIC_RESTRICT y2 = y1 + 2 * s, *ATTIC_RESTRICT y3 = y2 + 2 * s;
    for (int q = q0; q < q1; ++q) {
      const int r = 2 * q, i = r + 1;
      const float pr = a[r] + c[r], pi = a[i] + c[i], mr = a[r] - c[r], mi = a[i] - c[i];
      const float ur = b[r] + d[r], ui = b[i] + d[i];
      const float jr = -sg * (b[i] - d[i]), ji = sg * (b[r] - d[r]);   // j (b - d), its sign turned for the inverse
      y0[r] = pr + ur; y0[i] = pi + ui;
      const float er = mr - jr, ei = mi - ji, fr = pr - ur, fi = pi - ui, gr = mr + jr, gi = mi + ji;
      y1[r] = er * w1r - ei * w1i; y1[i] = er * w1i + ei * w1r;
      y2[r] = fr * w2r - fi * w2i; y2[i] = fr * w2i + fi * w2r;
      y3[r] = gr * w3r - gi * w3i; y3[i] = gr * w3i + gi * w3r;
    }
    e += q1 - q0;
  }
}
// The real transform's halves around those passes, k in [from, to) of M / 2 + 1 (each k does bins k and M - k).
// Forward: the complex FFT z of the samples taken in pairs -> the bins, given to put(bin, re, im).
template <class Put> inline void stftSplit(const StftPlan &P, const float *z, int from, int to, Put &&put) {
  const int M = P.M;
  if (from == 0) { put(0, z[0] + z[1], z[0] - z[1]); from = 1; }
  for (int k = from; k < to; ++k) {
    const float *a = z + 2 * k, *b = z + 2 * (M - k);
    const float er = 0.5f * (a[0] + b[0]), ei = 0.5f * (a[1] - b[1]), dr = 0.5f * (a[0] - b[0]), di = 0.5f * (a[1] + b[1]);
    const float wr = P.rt[size_t(2 * k)], wi = P.rt[size_t(2 * k + 1)];
    const float tr = wr * di + wi * dr, ti = wi * di - wr * dr;
    put(k, er + tr, ei + ti);
    if (k != M - k) put(M - k, er - tr, ti - ei);
  }
}
// Inverse: the bins, read by get(bin, re, im) -> z, scaled so the passes give the samples.
template <class Get> inline void stftJoin(const StftPlan &P, float *z, int from, int to, Get &&get) {
  const int M = P.M;
  const float sc = 0.5f / float(M);
  if (from == 0) { float dc, ny; get(0, dc, ny); z[0] = sc * (dc + ny); z[1] = sc * (dc - ny); from = 1; }
  for (int k = from; k < to; ++k) {
    float ar, ai, br, bi;
    get(k, ar, ai); get(M - k, br, bi);
    const float er = sc * (ar + br), ei = sc * (ai - bi), tr = sc * (ar - br), ti = sc * (ai + bi);
    const float wr = P.rt[size_t(2 * k)], wi = P.rt[size_t(2 * k + 1)];
    const float qr = tr * wr + ti * wi, qi = ti * wr - tr * wi;
    z[2 * k] = er - qi; z[2 * k + 1] = ei + qr;
    if (k != M - k) { z[2 * (M - k)] = er + qi; z[2 * (M - k) + 1] = qr - ei; }
  }
}

// Sine and cosine of a phase that may have grown to tens of millions of radians (MINCE's do), to a float's precision.
inline void stftSinCos(float x, float &s, float &c) {
  const double q = double(x) * 0.6366197723675814, n = std::floor(q + 0.5);
  const float r = float((q - n) * 1.5707963267948966), z = r * r;
  const int i = int(int64_t(n) & 3);
  const float sn = ((-1.9515295891e-4f * z + 8.3321608736e-3f) * z - 1.6666654611e-1f) * z * r + r;
  const float cs = ((2.443315711809948e-5f * z - 1.388731625493765e-3f) * z + 4.166664568298827e-2f) * z * z - 0.5f * z + 1.f;
  const float a = (i & 1) ? cs : sn, b = (i & 1) ? sn : cs;
  s = (i & 2) ? -a : a;
  c = ((i + 1) & 2) ? -b : b;
}
inline float stftAtan2(float y, float x) {
  const float ax = std::fabs(x), ay = std::fabs(y), hi = std::max(ax, ay), lo = std::min(ax, ay);
  if (!(hi > 0)) return 0.f;
  const bool up = lo > 0.41421356f * hi;
  const float u = up ? (lo - hi) / (lo + hi) : lo / hi, z = u * u;
  float r = (((8.05374449538e-2f * z - 1.38776856032e-1f) * z + 1.99777106478e-1f) * z - 3.33329491539e-1f) * z * u + u;
  if (up) r += 0.78539816f;
  if (ay > ax) r = 1.57079633f - r;
  if (x < 0) r = 3.14159265f - r;
  return y < 0 ? -r : r;
}

// A frame's work as a list of loops, run a share at a time: run(owner, blocks) does what is left divided by the blocks
// left for it (1: all of it).
struct FrameJob {
  struct Step { uint8_t what; int8_t a, b; int count; float weight; };
  std::array<Step, 320> steps;
  int n = 0, at = 0, done = 0;
  float left = 0;
  void start() { n = at = done = 0; left = 0; }
  bool idle() const { return at >= n; }
  void add(int what, int a, int b, int count, float weight) {
    if (count <= 0 || n >= int(steps.size())) return;
    steps[size_t(n++)] = {uint8_t(what), int8_t(a), int8_t(b), count, weight};
    left += float(count) * weight;
  }
  template <class Owner> void run(Owner &o, int blocks) {
    float budget = blocks > 1 ? left / float(blocks) : 0;
    while (at < n && (blocks <= 1 || budget > 0)) {
      const Step &s = steps[size_t(at)];
      int m = s.count - done;
      if (blocks > 1) m = std::min(m, std::max(32, int(budget / s.weight) + 1));
      o.step(s.what, s.a, s.b, done, done + m);
      done += m;
      budget -= float(m) * s.weight; left -= float(m) * s.weight;
      if (done >= s.count) { ++at; done = 0; }
    }
  }
};

// How late a frame size comes out. The plug-ins': with blocks of 64, N - 64 samples (128 at 128, 64 below). Ours adds N / 8
// from 2048 up: the time a long frame's work is shared out over.
inline int stftOwnLatency(int N) { return N >= 256 ? N - Block : N == 128 ? 128 : Block; }
inline int stftSpare(int N) { return N >= 2048 ? N / 8 : 0; }
inline int stftLatency(int N) { return stftOwnLatency(N) + stftSpare(N); }

// Whole ticks of 64 samples for the frames, whatever the blocks handed over: 64 at a time they pass straight through;
// after a shorter one (a host buffer's end), one tick later from then on.
struct Ticks {
  float in[MaxChannels][Block] = {}, out[MaxChannels][Block] = {};
  int fill = 0;
  bool loose = false;
  template <class F> void run(Bus &io, int C, F &&tick) {
    auto clean = [](float x) { return std::isfinite(x) ? x : 0.f; };   // (a spectrum's memory would keep a NaN for ever)
    if (!loose && io.n == Block) {
      for (int c = 0; c < C; ++c) for (int i = 0; i < Block; ++i) in[c][i] = clean(io.ch[c][i]);
      tick();
      for (int c = 0; c < C; ++c) std::copy(out[c], out[c] + Block, io.ch[c]);
      return;
    }
    if (!loose) { loose = true; fill = 0; for (auto &o : out) std::fill(std::begin(o), std::end(o), 0.f); }
    for (int i = 0; i < io.n; ++i) {
      for (int c = 0; c < C; ++c) { const float x = clean(io.ch[c][i]); io.ch[c][i] = out[c][fill]; in[c][fill] = x; }
      if (++fill == Block) { fill = 0; tick(); }
    }
  }
};
} // namespace attic
} // namespace amalthea
