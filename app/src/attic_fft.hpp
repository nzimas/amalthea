#pragma once
// ATTIC's real FFT (BAND's, attic_band_dsp.cpp; FREEZE's, attic_freeze_dsp.cpp): one implementation, N a power of two.
#include <cmath>
#include <cstring>
#include <utility>
#include <vector>
namespace amalthea {
namespace attic {
// A real FFT of N points through one complex FFT of M = N/2 points (radix 2, tables made in prepare()).
template <int N> struct RealFft {
  static constexpr int M = N / 2;
  std::vector<float> cw, sw;      // complex twiddles for the M-point FFT: exp(-2 pi i j / M), j < M/2
  std::vector<float> rc, rs;      // split twiddles: exp(-2 pi i k / N), k <= M
  std::vector<int> rev;
  void init() {
    cw.resize(M / 2); sw.resize(M / 2);
    for (int j = 0; j < M / 2; ++j) { cw[size_t(j)] = float(std::cos(2 * M_PI * j / M)); sw[size_t(j)] = float(-std::sin(2 * M_PI * j / M)); }
    rc.resize(M + 1); rs.resize(M + 1);
    for (int k = 0; k <= M; ++k) { rc[size_t(k)] = float(std::cos(2 * M_PI * k / N)); rs[size_t(k)] = float(-std::sin(2 * M_PI * k / N)); }
    rev.resize(M);
    int bits = 0;
    while ((1 << bits) < M) ++bits;
    for (int i = 0; i < M; ++i) {
      int r = 0;
      for (int b = 0; b < bits; ++b) if (i & (1 << b)) r |= 1 << (bits - 1 - b);
      rev[size_t(i)] = r;
    }
  }
  // In place on interleaved re/im, forward (conj = false: exp(-i...)) or inverse without scaling.
  void cfft(float *z, bool inverse) const {
    for (int i = 0; i < M; ++i) {
      const int r = rev[size_t(i)];
      if (r > i) { std::swap(z[2 * i], z[2 * r]); std::swap(z[2 * i + 1], z[2 * r + 1]); }
    }
    const float sg = inverse ? -1.f : 1.f;
    for (int len = 2; len <= M; len <<= 1) {
      const int half = len / 2, step = M / len;
      for (int s = 0; s < M; s += len)
        for (int j = 0; j < half; ++j) {
          const float wr = cw[size_t(j * step)], wi = sg * sw[size_t(j * step)];
          float *a = z + 2 * (s + j), *b = z + 2 * (s + j + half);
          const float tr = b[0] * wr - b[1] * wi, ti = b[0] * wi + b[1] * wr;
          b[0] = a[0] - tr; b[1] = a[1] - ti;
          a[0] += tr; a[1] += ti;
        }
    }
  }
  // x (N reals) -> X (Bins complex, interleaved). z: scratch of N floats.
  void forward(const float *x, float *X, float *z) const {
    std::memcpy(z, x, sizeof(float) * N);   // z[n] = x[2n] + i x[2n+1]
    cfft(z, false);
    for (int k = 0; k <= M; ++k) {
      const int a = k % M, b = (M - k) % M;
      const float zr = z[2 * a], zi = z[2 * a + 1], yr = z[2 * b], yi = -z[2 * b + 1];   // y = conj(Z[M-k])
      const float er = 0.5f * (zr + yr), ei = 0.5f * (zi + yi);          // even samples' spectrum
      const float dr = 0.5f * (zr - yr), di = 0.5f * (zi - yi);          // (Z - conj) / 2 = i * odd
      const float orr = di, oi = -dr;                                   // odd = d / i
      X[2 * k] = er + rc[size_t(k)] * orr - rs[size_t(k)] * oi;
      X[2 * k + 1] = ei + rc[size_t(k)] * oi + rs[size_t(k)] * orr;
    }
  }
  // X (Bins complex) -> x (N reals), exact inverse of forward().
  void inverse(const float *X, float *x, float *z) const {
    for (int k = 0; k < M; ++k) {
      const float xr = X[2 * k], xi = X[2 * k + 1], yr = X[2 * (M - k)], yi = -X[2 * (M - k) + 1];
      const float er = xr + yr, ei = xi + yi;          // 2 E
      const float dr = xr - yr, di = xi - yi;          // 2 O exp(-i theta)
      const float c = rc[size_t(k)], s = -rs[size_t(k)];   // exp(+i theta)
      const float orr = dr * c - di * s, oi = dr * s + di * c;   // 2 O
      z[2 * k] = er - oi;                              // E + i O
      z[2 * k + 1] = ei + orr;
    }
    cfft(z, true);
    const float sc = 0.5f / float(M);
    for (int i = 0; i < N; ++i) x[i] = z[i] * sc;
  }
};
} // namespace attic
} // namespace amalthea
