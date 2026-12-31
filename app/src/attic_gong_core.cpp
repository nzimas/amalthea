// SPDX-License-Identifier: GPL-3.0-or-later
// GONG's DSP (docs/GONG.md): a unit is the Gong Amp handoff's processor (gongamp_dsp.cpp) on one or two lanes, its
// stages kept as they are:
//   Drive (0xa4cfc / 0xa5610: rational-soft and sinh shapers at 9.5 and 3.9, mixed .49 / .51, weighted by Drive cubed,
//   the input by 1 - Drive), drift and a cubic delay in and out for Modulation, Howl and the Chains (one per pair), three
//   serial pre-convolution biquads (their 44.1 kHz coefficients read from the initialised binary), the measured responses
//   of the microphones on every lane (left response on even lanes, right on odd), Trip's three triangles (phase offsets
//   0, spread x 0.5 and x 0.75; sync from the division table at 0x327d08), Low's 1.5 stage gain and the 0.98 trim, Wet.
// The convolution is the handoff's (64 direct taps, then partitions of 64, 256 and 1024 worked at their block's end),
// with its single long partition of 4096 replaced by three (4096, 16384 and 65536 samples, each starting at twice its
// size): their input transform, products and inverse transforms are worked out a slice every 64 samples over the next
// block, so a long tail costs little more than a short one and no block carries a whole transform. The 256 and 1024
// partitions work their older products over the block before, and the lanes end those blocks at different samples.
// The microphones of a lane share its input transforms and read its spectra once; the lanes share the responses (the
// bank's, read-only). The transforms are RealFft's, two stages at a time: the results differ only by rounding.
// The bank reads the responses from the card on a thread of its own and keeps them while modules use them.
#include "attic_gong.hpp"
#include "attic_fft.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdio>
#include <cstring>
#include <deque>
#include <mutex>
#include <thread>

namespace amalthea {
namespace attic {
namespace {

constexpr int Rate = GongRate;
constexpr double Tau = 6.283185307179586;
constexpr float TauF = float(Tau);
constexpr double Divisions[] = {16, 8, 4, 3, 2, 1, .75, 2./3., .5, .375, 1./3., .25,
                                .1875, 1./6., .125, .09375, 1./12., .0625, .046875, 1./24., .03125};

struct Ramp {
  float current = 0.f, target = 0.f, step = 0.f;
  int left = 0;
  void set(float value, int frames = 441) {
    if (frames == 0) { current = target = value; left = 0; return; }
    if (value == target) return;
    target = value;
    left = frames;
    step = (target - current) / float(frames);
  }
  float next() {
    if (left > 0) current = --left ? current + step : target;
    return current;
  }
};

template <typename Float> Float soft(Float x) {
  const Float v = std::abs(x), q = x * x;
  if constexpr (sizeof(Float) == 4) {
    return x * (Float(2.4555075) * v + Float(2.4555075) + q * (Float(.82122666) * v + Float(.89322984)))
        / (std::abs(x + v * x * Float(.8146427)) * (q + Float(2.4450665)) + Float(2.4450665));
  } else {
    return x * (Float(2.45550750702956) * v + Float(2.45550750702956) + q * (Float(.821226666969744) * v + Float(.893229853513558)))
        / (std::abs(x + v * x * Float(.814642734961073)) * (q + Float(2.44506634652299)) + Float(2.44506634652299));
  }
}

float drive(float sample, float amount) {
  if (amount == 0.f) return sample;
  const float rationalBranch = float(soft(double(sample) * 9.5) / soft(9.5f));
  const float sinhBranch = float(std::sinh(double(sample) * double(3.9f)) / std::sinh(3.9f));
  float shaped = std::fma(sinhBranch, .51f, rationalBranch * .49f);
  if (std::abs(shaped) > 7.9f) shaped = std::copysign(.99f, shaped);
  return std::fma(amount * amount * amount, shaped, sample * (1.f - amount));
}

constexpr double Prefilter[3][5] = {
  {0x1.f9aa4c0019f4dp-1, -0x1.f71894c2049f3p+0, 0x1.f681d8494abbep-1, -0x1.f71894c2049f3p+0, 0x1.f02c244964b0ap-1},
  {0x1.f531cf0932d38p-1, -0x1.f22687401d5c1p+0, 0x1.f1a3cbd711c25p-1, -0x1.f22687401d5c1p+0, 0x1.e6d59ae04495fp-1},
  {0x1.f871f33fcb2d8p-1, -0x1.f358531f22465p+0, 0x1.f36065969f4afp-1, -0x1.f358531f22465p+0, 0x1.ebd258d66a787p-1}
};

struct Biquad {
  double z1 = 0.0, z2 = 0.0;
  float tick(float x, const double *c) {
    const double y = std::fma(c[0], double(x), z1);
    z1 = std::fma(-c[3], y, std::fma(c[1], double(x), z2));
    z2 = std::fma(-c[4], y, c[2] * x);
    return float(y);
  }
};

float randomUnit(uint64_t &seed) {
  seed = (0x5deece66dull * seed + 0xb) & 0xffffffffffffull;
  return std::min(float(uint32_t(seed >> 16)) * 0x1p-32f, .9999999f);
}

struct HeldNoise {
  uint64_t seed = 0;
  float speed = 3.f, phase = 0.f, value[2] = {};
  double smoothed = 0.0;
  void renew() {
    value[0] = 2.f * randomUnit(seed) - 1.f;
    value[1] = 2.f * randomUnit(seed) - 1.f;
  }
  void init(uint64_t state) {
    seed = state;
    const float fractional = randomUnit(seed);
    speed = fractional + float(2 + int(3.f * randomUnit(seed)));
    renew();
  }
  float tick() {
    if (phase >= 1.f) { phase -= 1.f; renew(); }
    const float raw = value[phase >= .5f];
    phase += speed / float(Rate);
    constexpr double pole = 0.9858534308027079;   // 100 Hz at 44.1 kHz
    smoothed = std::fma(pole, smoothed, (1.0 - pole) * raw);
    return float(smoothed);
  }
};

struct Drift {
  HeldNoise state;
  uint64_t seed = 0;
  Ramp amplitude, weight;
  int duration = 1;
  bool odd = false;
  void init(uint64_t aSeed, bool right) {
    seed = aSeed;
    state.init(seed);
    odd = right;
    duration = int((double(randomUnit(seed)) * .2 + (right ? .5 : .5678)) * Rate);
    amplitude.set(1.f, 0);
    weight.set(0.f, 0);
  }
  void set(float depth) { weight.set(depth * 3.f); }
  float tick(float input) {
    const float noise = (state.tick() + 1.f) * .5f * (odd ? .08976f : .0996f);
    const float total = noise + randomUnit(seed) * (odd ? .0088f : .0096f);
    amplitude.set(std::fma(-weight.next(), total, 1.f), duration);
    return input * amplitude.next();
  }
};

struct Delay {
  std::array<float, 128> history{};
  unsigned position = 0;
  float tick(float sample, float interval) {
    const unsigned whole = unsigned(interval);
    const double t = double(interval - float(whole));
    const auto at = [&](unsigned offset) { return double(history[(position - offset) & 127u]); };
    const double ym = at(whole - 1), y0 = at(whole), y1 = at(whole + 1), y2 = at(whole + 2);
    const double a = .5 * (y1 - ym);
    const double b = ym - 2.5 * y0 + 2. * y1 - .5 * y2;
    const double c = 1.5 * (y0 - y1) + .5 * (y2 - ym);
    history[position] = sample;
    position = (position + 1) & 127u;
    return float(y0 + t * (a + t * (b + t * c)));
  }
};

struct DelayControl {
  HeldNoise noise;
  float phase = 0.f;
  Ramp rate, depth;
  void init(uint64_t state) {
    noise.init(state);
    rate.set(2.f, 0);
    depth.set(.05f, 0);
  }
  float next(float modulation) {
    if (modulation > 0.f) {
      depth.set(modulation * .75f);
      rate.set(std::max(.0001f, noise.tick() + .2f));
    }
    phase += (rate.next() * TauF) / float(Rate);
    if (phase > TauF) phase -= TauF;
    return (std::sin(phase) + 1.f) * .5f * depth.next() * 88.f + 3.f;
  }
};

// ---- the transforms
// A real transform's tables: RealFft's, and its complex twiddles laid out stage by stage (stage s, half = 2^s: entry j
// is cw[j M / 2^(s+1)], the value RealFft reads there), so a stage reads them in order.
struct Tables {
  int N = 0, M = 0, stages = 0;
  const float *cw = nullptr, *sw = nullptr, *rc = nullptr, *rs = nullptr;
  const int *rev = nullptr;
  std::vector<float> twr, twi;   // (stage s from 2^s - 1)
  template <int L> void from(const RealFft<L> &f) {
    N = L; M = L / 2; stages = 0;
    while ((1 << stages) < M) ++stages;
    cw = f.cw.data(); sw = f.sw.data(); rc = f.rc.data(); rs = f.rs.data(); rev = f.rev.data();
    twr.assign(size_t(std::max(1, M - 1)), 0.f); twi.assign(twr.size(), 0.f);
    for (int st = 0; st < stages; ++st) {
      const int half = 1 << st, step = M / (2 * half);
      for (int j = 0; j < half; ++j) { twr[size_t(half - 1 + j)] = cw[size_t(j * step)]; twi[size_t(half - 1 + j)] = sw[size_t(j * step)]; }
    }
  }
};
struct Plans {
  RealFft<128> a;
  RealFft<512> b;
  RealFft<2048> c;
  RealFft<8192> d;
  RealFft<32768> e;
  RealFft<131072> f;
  Tables t[GongLevels];
  Plans() {
    a.init(); b.init(); c.init(); d.init(); e.init(); f.init();
    t[0].from(a); t[1].from(b); t[2].from(c); t[3].from(d); t[4].from(e); t[5].from(f);
  }
  // (a partition of `level` into its spectrum: x 2P reals, X P + 1 bins, z 2P scratch)
  void forward(int level, const float *x, float *X, float *z) const {
    switch (level) {
      case 0: a.forward(x, X, z); break;
      case 1: b.forward(x, X, z); break;
      case 2: c.forward(x, X, z); break;
      case 3: d.forward(x, X, z); break;
      case 4: e.forward(x, X, z); break;
      default: f.forward(x, X, z); break;
    }
  }
};
const Plans &plans() { static const Plans p; return p; }   // (first made off the audio thread: prepare, the loader)

// A real transform worked a slice at a time: RealFft's arithmetic, butterfly for butterfly (the same results).
// Forward: copy, bit reversal, the stages, the split into P + 1 bins. Inverse: the merge, bit reversal, the stages, scale.
struct SlicedFft {
  const Tables *t = nullptr;
  bool inverse = false;
  const float *src = nullptr;
  float *dst = nullptr, *z = nullptr;
  int pass = 4, stage = 0, at = 0;
  static long size(const Tables &tb, bool inv) { return long(inv ? tb.M : tb.N) + tb.M + long(tb.stages) * (tb.M / 2) + (inv ? tb.N : tb.M + 1); }
  void start(const Tables &tb, bool inv, const float *s, float *d, float *scratch) {
    t = &tb; inverse = inv; src = s; dst = d; z = scratch; pass = 0; stage = 0; at = 0;
  }
  bool done() const { return pass >= 4; }
  // the whole of it now (RealFft's forward or inverse)
  void all(const Tables &tb, bool inv, const float *s, float *d, float *scratch) {
    start(tb, inv, s, d, scratch);
    run(1L << 40);
  }
  // butterflies [from, to) of stage `st` (i: group i >> st, j = i & (half - 1)), RealFft's arithmetic
  static void butterflies(float *z, const Tables &tb, int st, bool inv, int from, int to) {
    const int half = 1 << st, len = 2 * half;
    const float *twr = tb.twr.data() + (half - 1), *twi = tb.twi.data() + (half - 1);
    const float sg = inv ? -1.f : 1.f;
    if (half <= 2) {   // (the first two stages: a group at a time)
      for (int i = from; i < to; ++i) {
        const int j = i & (half - 1);
        float *a = z + 2 * ((i >> st) * len + j), *b = a + 2 * half;
        const float wr = twr[j], wi = sg * twi[j];
        const float br = b[0], bi = b[1];
        const float tr = br * wr - bi * wi, ti = br * wi + bi * wr;
        b[0] = a[0] - tr; b[1] = a[1] - ti;
        a[0] += tr; a[1] += ti;
      }
      return;
    }
    int i = from;
    while (i < to) {
      const int j0 = i & (half - 1), n = std::min(to - i, half - j0);
      float *a = z + 2 * ((i >> st) * len + j0), *b = a + 2 * half;
      const float *cr = twr + j0, *ci = twi + j0;
      for (int k = 0; k < n; ++k) {
        const float wr = cr[k], wi = sg * ci[k];
        const float br = b[2 * k], bi = b[2 * k + 1];
        const float tr = br * wr - bi * wi, ti = br * wi + bi * wr;
        b[2 * k] = a[2 * k] - tr; b[2 * k + 1] = a[2 * k + 1] - ti;
        a[2 * k] += tr; a[2 * k + 1] += ti;
      }
      i += n;
    }
  }
  // stages st and st + 1 at once, item i: j = i & (half - 1) of the group of 4 half; the two butterflies of stage st
  // then the two of st + 1 on the same four values, as RealFft works them stage after stage (the same results)
  static void quads(float *z, const Tables &tb, int st, bool inv, int from, int to) {
    const int half = 1 << st, len = 4 * half;
    const float *w1r = tb.twr.data() + (half - 1), *w1i = tb.twi.data() + (half - 1);
    const float *w2r = tb.twr.data() + (2 * half - 1), *w2i = tb.twi.data() + (2 * half - 1);
    const float sg = inv ? -1.f : 1.f;
    const auto fly = [](float &ar, float &ai, float &br, float &bi, float wr, float wi) {
      const float tr = br * wr - bi * wi, ti = br * wi + bi * wr;
      br = ar - tr; bi = ai - ti;
      ar += tr; ai += ti;
    };
    if (half == 1) {   // (stages 0 and 1: four values in a row, the same twiddles for each)
      const float wr = w1r[0], wi = sg * w1i[0], vr = w2r[0], vi = sg * w2i[0], ur = w2r[1], ui = sg * w2i[1];
      for (int i = from; i < to; ++i) {
        float *p = z + 8 * i;
        float a0r = p[0], a0i = p[1], a1r = p[2], a1i = p[3], a2r = p[4], a2i = p[5], a3r = p[6], a3i = p[7];
        fly(a0r, a0i, a1r, a1i, wr, wi);
        fly(a2r, a2i, a3r, a3i, wr, wi);
        fly(a0r, a0i, a2r, a2i, vr, vi);
        fly(a1r, a1i, a3r, a3i, ur, ui);
        p[0] = a0r; p[1] = a0i; p[2] = a1r; p[3] = a1i; p[4] = a2r; p[5] = a2i; p[6] = a3r; p[7] = a3i;
      }
      return;
    }
    int i = from;
    while (i < to) {
      const int j0 = i & (half - 1), n = std::min(to - i, half - j0);
      float *__restrict p0 = z + 2 * ((i >> st) * len + j0), *__restrict p1 = p0 + 2 * half, *__restrict p2 = p0 + 4 * half,
                        *__restrict p3 = p0 + 6 * half;
      for (int k = 0; k < n; ++k) {
        const int j = j0 + k;
        float a0r = p0[2 * k], a0i = p0[2 * k + 1], a1r = p1[2 * k], a1i = p1[2 * k + 1];
        float a2r = p2[2 * k], a2i = p2[2 * k + 1], a3r = p3[2 * k], a3i = p3[2 * k + 1];
        const float wr = w1r[j], wi = sg * w1i[j];
        fly(a0r, a0i, a1r, a1i, wr, wi);
        fly(a2r, a2i, a3r, a3i, wr, wi);
        fly(a0r, a0i, a2r, a2i, w2r[j], sg * w2i[j]);
        fly(a1r, a1i, a3r, a3i, w2r[j + half], sg * w2i[j + half]);
        p0[2 * k] = a0r; p0[2 * k + 1] = a0i; p1[2 * k] = a1r; p1[2 * k + 1] = a1i;
        p2[2 * k] = a2r; p2[2 * k + 1] = a2i; p3[2 * k] = a3r; p3[2 * k + 1] = a3i;
      }
      i += n;
    }
  }
  long run(long budget) {
    long did = 0;
    const int N = t->N, M = t->M;
    while (budget > 0 && pass < 4) {
      if (pass == 0 && !inverse) {   // z = x
        const int n = int(std::min<long>(budget, N - at));
        std::memcpy(z + at, src + at, sizeof(float) * size_t(n));
        at += n; budget -= n; did += n;
        if (at == N) { pass = 1; at = 0; }
      } else if (pass == 0) {   // the merge: E + i O from the bins
        const int end = int(std::min<long>(M, at + budget));
        const float *X = src;
        for (int k = at; k < end; ++k) {
          const float xr = X[2 * k], xi = X[2 * k + 1], yr = X[2 * (M - k)], yi = -X[2 * (M - k) + 1];
          const float er = xr + yr, ei = xi + yi;
          const float dr = xr - yr, di = xi - yi;
          const float c = t->rc[k], s = -t->rs[k];
          const float orr = dr * c - di * s, oi = dr * s + di * c;
          z[2 * k] = er - oi;
          z[2 * k + 1] = ei + orr;
        }
        budget -= end - at; did += end - at; at = end;
        if (at == M) { pass = 1; at = 0; }
      } else if (pass == 1) {   // bit reversal
        const int end = int(std::min<long>(M, at + budget));
        for (int i = at; i < end; ++i) {
          const int r = t->rev[i];
          if (r > i) { std::swap(z[2 * i], z[2 * r]); std::swap(z[2 * i + 1], z[2 * r + 1]); }
        }
        budget -= end - at; did += end - at; at = end;
        if (at == M) { pass = t->stages > 0 ? 2 : 3; at = 0; stage = 0; }
      } else if (pass == 2 && stage + 1 < t->stages) {   // two stages' butterflies (an item: four, of the M / 2 a stage)
        const int end = int(std::min<long>(M / 4, at + std::max<long>(1, budget / 4)));
        quads(z, *t, stage, inverse, at, end);
        budget -= 4L * (end - at); did += 4L * (end - at); at = end;
        if (at == M / 4) { at = 0; stage += 2; if (stage == t->stages) pass = 3; }
      } else if (pass == 2) {   // a stage's butterflies
        const int end = int(std::min<long>(M / 2, at + budget));
        butterflies(z, *t, stage, inverse, at, end);
        budget -= end - at; did += end - at; at = end;
        if (at == M / 2) { at = 0; if (++stage == t->stages) pass = 3; }
      } else if (!inverse) {   // the split: P + 1 bins
        const int end = int(std::min<long>(M + 1, at + budget));
        float *X = dst;
        for (int k = at; k < end; ++k) {
          const int a = k == M ? 0 : k, b = k == 0 ? 0 : M - k;   // (k % M, (M - k) % M)
          const float zr = z[2 * a], zi = z[2 * a + 1], yr = z[2 * b], yi = -z[2 * b + 1];
          const float er = 0.5f * (zr + yr), ei = 0.5f * (zi + yi);
          const float dr = 0.5f * (zr - yr), di = 0.5f * (zi - yi);
          const float orr = di, oi = -dr;
          X[2 * k] = er + t->rc[k] * orr - t->rs[k] * oi;
          X[2 * k + 1] = ei + t->rc[k] * oi + t->rs[k] * orr;
        }
        budget -= end - at; did += end - at; at = end;
        if (at == M + 1) pass = 4;
      } else {   // scale
        const int end = int(std::min<long>(N, at + budget));
        const float sc = 0.5f / float(M);
        for (int i = at; i < end; ++i) dst[i] = z[i] * sc;
        budget -= end - at; did += end - at; at = end;
        if (at == N) pass = 4;
      }
    }
    return did;
  }
};

// The products of a block's spectrum history with a microphone's partitions, bins [start, end): the handoff's sum,
// partition by partition from the newest spectrum (the same order of sums).
void accumulate(float *__restrict sum, const float *past, int ring, int newest, int S, const float *kernels, int parts, int start, int end) {
  std::fill(sum + 2 * start, sum + 2 * end, 0.f);
  int h = newest;
  for (int j = 0; j < parts; ++j) {
    const float *__restrict spectrum = past + size_t(h) * size_t(S), *__restrict kernel = kernels + size_t(j) * size_t(S);
    for (int k = start; k < end; ++k) {
      const int a = 2 * k;
      const float xr = spectrum[a], xi = spectrum[a + 1], hr = kernel[a], hi = kernel[a + 1];
      sum[a] += xr * hr - xi * hi;
      sum[a + 1] += xr * hi + xi * hr;
    }
    h = h == 0 ? ring - 1 : h - 1;
  }
}

// The same for several microphones at once: each its own sums, in accumulate's order; the spectra read once for all.
struct MicProducts {
  float *sum = nullptr;
  const float *kernels = nullptr;
  int parts = 0;
};
void accumulate(const MicProducts *mic, int mics, const float *past, int ring, int newest, int S, int start, int end) {
  int most = 0;
  for (int c = 0; c < mics; ++c) { std::fill(mic[c].sum + 2 * start, mic[c].sum + 2 * end, 0.f); most = std::max(most, mic[c].parts); }
  int h = newest;
  for (int j = 0; j < most; ++j) {
    const float *__restrict spectrum = past + size_t(h) * size_t(S);
    for (int c = 0; c < mics; ++c) {
      if (j >= mic[c].parts) continue;
      const float *__restrict kernel = mic[c].kernels + size_t(j) * size_t(S);
      float *__restrict sum = mic[c].sum;
      for (int k = start; k < end; ++k) {
        const int a = 2 * k;
        const float xr = spectrum[a], xi = spectrum[a + 1], hr = kernel[a], hi = kernel[a + 1];
        sum[a] += xr * hr - xi * hi;
        sum[a + 1] += xr * hi + xi * hr;
      }
    }
    h = h == 0 ? ring - 1 : h - 1;
  }
}

// Partitions of P worked at their block's end (the handoff's), one input history a lane for every microphone. From
// P 256 the products with the older spectra (every partition but the first) are worked out over the block before, a
// slice every 64 samples, so the block's end carries only the newest spectrum's products and the transforms.
template <int P> struct DirectLevel {
  static constexpr int S = 2 * (P + 1);
  static constexpr bool Ahead = P >= 256;
  const Tables *tb = nullptr;
  int ring = 0, current = 0, count = 0;
  std::vector<float> past;
  std::array<float, 2 * P> input{}, scratch{};
  SlicedFft fft;
  struct Out {
    const float *kernels = nullptr;
    int parts = 0;
    bool armed = false, live = false;
    std::array<float, S> sum{}, ahead{};
    std::array<float, 2 * P> output{};
    std::array<float, P> overlap{};
  };
  Out out[GongMics];
  MicProducts ahead[GongMics];   // (the microphones whose older products are being worked out, their partitions after the first)
  int aheadMics = 0, aheadBin = P + 1, aheadWeight = 0;
  long aheadTotal = 0, aheadDone = 0;
  // phase: where in its first block the lane starts (lanes stagger their block ends; the sums are the same)
  void prepare(const Tables &t, const int (&parts)[GongMics], int phase) {
    tb = &t;
    ring = 0;
    for (int m = 0; m < GongMics; ++m) ring = std::max(ring, parts[m]);
    past.assign(size_t(ring) * S, 0.f);
    count = phase & (P - 1) & ~63;
  }
  void attach(int m, const float *kernels, int parts) {
    if (!ring || parts <= 0) return;
    out[m].kernels = kernels; out[m].parts = std::min(parts, ring); out[m].armed = true;
  }
  // the older products: n bin-partitions more, every microphone's bins at once
  void work(long n) {
    const int newest = current == 0 ? ring - 1 : current - 1;   // (the block before's spectrum: the second partition's)
    const int end = std::min(P + 1, aheadBin + int(std::max<long>(1, n / aheadWeight)));
    accumulate(ahead, aheadMics, past.data(), ring, newest, S, aheadBin, end);
    aheadDone += long(end - aheadBin) * aheadWeight;
    aheadBin = end;
  }
  void tick(float x, float (&y)[GongMics]) {
    if (!ring) return;
    for (int m = 0; m < GongMics; ++m) if (out[m].live) y[m] += out[m].output[size_t(count)] + out[m].overlap[size_t(count)];
    input[size_t(count)] = x;
    ++count;
    if (Ahead && aheadDone < aheadTotal && (count & 63) == 0) {
      const long want = aheadTotal * count / P;
      if (want > aheadDone) work(want - aheadDone);
    }
    if (count < P) return;
    count = 0;
    const int at = current;
    current = current + 1 == ring ? 0 : current + 1;
    fft.all(*tb, false, input.data(), past.data() + size_t(at) * S, scratch.data());
    for (auto &o : out) {
      if (!o.live) continue;
      if (Ahead && o.parts > 1) {   // the older products, done, and the newest spectrum's
        const float *__restrict spectrum = past.data() + size_t(at) * S, *__restrict kernel = o.kernels;
        const float *__restrict before = o.ahead.data();
        float *__restrict sum = o.sum.data();
        for (int k = 0; k <= P; ++k) {
          const int a = 2 * k;
          const float xr = spectrum[a], xi = spectrum[a + 1], hr = kernel[a], hi = kernel[a + 1];
          sum[a] = before[a] + (xr * hr - xi * hi);
          sum[a + 1] = before[a + 1] + (xr * hi + xi * hr);
        }
      } else {
        accumulate(o.sum.data(), past.data(), ring, at, S, o.kernels, o.parts, 0, P + 1);
      }
      for (int k = 0; k < P; ++k) o.overlap[size_t(k)] = o.output[size_t(P + k)];
      fft.all(*tb, true, o.sum.data(), o.output.data(), scratch.data());
    }
    for (auto &o : out) if (o.armed) { o.armed = false; o.live = true; }
    if (!Ahead) return;
    aheadTotal = aheadDone = 0;   // (the next block's older products)
    aheadMics = aheadWeight = 0; aheadBin = 0;
    for (auto &o : out)
      if (o.live && o.parts > 1) { ahead[aheadMics++] = {o.ahead.data(), o.kernels + S, o.parts - 1}; aheadWeight += o.parts - 1; }
    aheadTotal = long(aheadWeight) * (P + 1);
  }
};

// Partitions of P starting at 2P: the block just ended is transformed, multiplied and transformed back a slice every 64
// samples over the next block, all of it by that block's end. Each microphone's results in three buffers: the newest (its first
// half heard now), the one before (its second half, the overlap), the one being made.
struct SlicedLevel {
  int P = 0, S = 0, ring = 0, count = 0, current = 0, newest = 0;
  const Tables *tb = nullptr;
  std::vector<float> fill, work, past, z;
  struct Out {
    const float *kernels = nullptr;
    int parts = 0, k = 0;
    bool armed = false, live = false;
    std::vector<float> buf[3], sum;
  };
  Out out[GongMics];
  SlicedFft fft;
  MicProducts products[GongMics];
  int order[GongMics] = {}, mics = 0, weight = 0, steps = 0, step = 0, bin = 0;
  long total = 0, done = 0;
  void prepare(const Tables &t, const int (&parts)[GongMics]) {
    tb = &t;
    P = t.M; S = 2 * (P + 1);
    ring = 0;
    for (int m = 0; m < GongMics; ++m) ring = std::max(ring, parts[m]);
    if (!ring) return;
    fill.assign(size_t(2 * P), 0.f); work.assign(size_t(2 * P), 0.f);
    past.assign(size_t(ring) * size_t(S), 0.f);
    z.assign(size_t(2 * P), 0.f);
    for (int m = 0; m < GongMics; ++m)
      if (parts[m] > 0) { for (auto &b : out[m].buf) b.assign(size_t(2 * P), 0.f); out[m].sum.assign(size_t(S), 0.f); }
  }
  void attach(int m, const float *kernels, int parts) {
    if (!ring || parts <= 0 || out[m].buf[0].empty()) return;
    out[m].kernels = kernels; out[m].parts = std::min(parts, ring); out[m].armed = true;
  }
  // step 0 the input's transform, 1 every microphone's products (a few bins over every partition), then each one's
  // inverse transform
  void startInverse(int i) {
    Out &o = out[order[i]];
    fft.start(*tb, true, o.sum.data(), o.buf[(o.k + 1) % 3].data(), z.data());
  }
  void advance(long n) {
    while (n > 0 && step < steps) {
      if (step == 1) {
        const int end = std::min(P + 1, bin + int(std::max<long>(1, n / weight)));
        accumulate(products, mics, past.data(), ring, newest, S, bin, end);
        const long d = long(end - bin) * weight;
        n -= d; done += d; bin = end;
        if (bin == P + 1) { ++step; startInverse(0); }
        continue;
      }
      const long d = fft.run(n);
      n -= d; done += d;
      if (!fft.done()) continue;
      if (++step > 1 && step < steps) startInverse(step - 2);
    }
  }
  void tick(float x, float (&y)[GongMics]) {
    if (!ring) return;
    for (int m = 0; m < GongMics; ++m) {
      const Out &o = out[m];
      if (o.live) y[m] += o.buf[o.k][size_t(count)] + o.buf[(o.k + 2) % 3][size_t(P + count)];
    }
    fill[size_t(count)] = x;
    ++count;
    if (done < total && (count & 63) == 0) { const long want = long((long long)total * count / P); if (want > done) advance(want - done); }
    if (count < P) return;
    count = 0;
    if (done < total) advance(total - done);   // (never: the slices add up to it)
    for (auto &o : out) if (o.live) o.k = (o.k + 1) % 3;   // (what was made over this block is heard from now)
    for (auto &o : out) if (o.armed) { o.armed = false; o.live = true; }
    // the block just ended: its work for the next one
    std::swap(fill, work);
    newest = current;
    current = current + 1 == ring ? 0 : current + 1;
    fft.start(*tb, false, work.data(), past.data() + size_t(newest) * size_t(S), z.data());
    step = 0; bin = 0; done = 0; mics = weight = 0;
    total = SlicedFft::size(*tb, false);
    for (int m = 0; m < GongMics; ++m)
      if (out[m].live) {
        order[mics] = m;
        products[mics++] = {out[m].sum.data(), out[m].kernels, out[m].parts};
        weight += out[m].parts;
        total += long(out[m].parts) * (P + 1) + SlicedFft::size(*tb, true);
      }
    steps = mics ? 2 + mics : 1;
  }
};

// One lane's convolution: the direct taps and the six partition sizes, every microphone on the same input. The taps
// run on a doubled history (the newest 64 inputs in order from `current + 1`) against each response's taps reversed.
struct Convolver {
  std::array<float, 2 * GongHead> ring{};
  unsigned current = 0;
  bool tapped[GongMics] = {};
  alignas(16) float taps[GongMics][GongHead] = {};   // (reversed: taps[m][i] is the response's tap 63 - i)
  DirectLevel<64> a;
  DirectLevel<256> b;
  DirectLevel<1024> c;
  SlicedLevel d, e, f;
  // stagger: the lane's place among its unit's and the other units' (the 256 and 1024 partitions end their blocks
  // at different samples on different lanes, so no block carries two lanes' transforms of them)
  void prepare(const int (&frames)[GongMics], int stagger) {
    const Plans &pl = plans();
    int parts[GongLevels][GongMics] = {};
    for (int l = 0; l < GongLevels; ++l)
      for (int m = 0; m < GongMics; ++m) parts[l][m] = frames[m] > 0 ? gongPartitions(l, frames[m]) : 0;
    a.prepare(pl.t[0], parts[0], 0); b.prepare(pl.t[1], parts[1], 64 * stagger); c.prepare(pl.t[2], parts[2], 256 * stagger);
    d.prepare(pl.t[3], parts[3]); e.prepare(pl.t[4], parts[4]); f.prepare(pl.t[5], parts[5]);
  }
  void attach(int m, const GongResponse &r, int channel) {
    for (int i = 0; i < GongHead; ++i) taps[m][i] = r.head[channel][GongHead - 1 - i];
    tapped[m] = true;
    a.attach(m, r.spectra[channel][0].data(), r.count[0]);
    b.attach(m, r.spectra[channel][1].data(), r.count[1]);
    c.attach(m, r.spectra[channel][2].data(), r.count[2]);
    d.attach(m, r.spectra[channel][3].data(), r.count[3]);
    e.attach(m, r.spectra[channel][4].data(), r.count[4]);
    f.attach(m, r.spectra[channel][5].data(), r.count[5]);
  }
  void tick(float x, float (&y)[GongMics]) {
    ring[current] = x;
    ring[current + GongHead] = x;
    const float *__restrict h = ring.data() + current + 1;   // (oldest first, the newest last)
    for (int m = 0; m < GongMics; ++m) {
      if (!tapped[m]) { y[m] = 0.f; continue; }
      const float *__restrict t = taps[m];
      float s[8] = {};
      for (int i = 0; i < GongHead; i += 8)
        for (int l = 0; l < 8; ++l) s[l] += t[i + l] * h[i + l];
      y[m] = ((s[0] + s[4]) + (s[1] + s[5])) + ((s[2] + s[6]) + (s[3] + s[7]));
    }
    current = (current + 1) & 63u;
    a.tick(x, y); b.tick(x, y); c.tick(x, y); d.tick(x, y); e.tick(x, y); f.tick(x, y);
  }
};

} // namespace

float gongGain(float x) { return x <= .5f ? 4.f * x * x : 1.f + 6.f * (x - .5f); }
float gongSoft(float x) { return soft(x); }

int gongPartitions(int level, int frames) {
  if (level < 0 || level >= GongLevels || frames <= GongLevelFrom[level]) return 0;
  const int P = GongLevelP[level], to = std::min(GongLevelTo[level], frames);
  return (to - GongLevelFrom[level] + P - 1) / P;
}
std::size_t GongResponse::bytes() const {
  std::size_t n = sizeof(*this);
  for (const auto &ch : spectra) for (const auto &v : ch) n += v.size() * sizeof(float);
  return n;
}

// ---- a unit
struct GongUnit::Impl {
  struct Lane {
    Biquad filter[3];
    Drift preDrift, postDrift;
    Delay preDelay, postDelay;
    Convolver conv;
  };
  GongPatch patch;
  int lanes = 2;
  Lane lane[2];
  Ramp wet, driveAmount, micGain[GongMics], micEnable[GongMics], modulation;
  DelayControl preDelay, postDelay;
  double phase = 0.0;
  Ramp tripFreq;
  GongExcitation excitation;
  const std::vector<float> *loop = nullptr;
  bool attached[GongMics] = {};

  void configure(const GongPatch &p, int smooth) {
    const GongPitch pitch = patch.pitch;
    const bool pillow = patch.pillow, high = patch.dynamicHigh;
    patch = p;
    patch.pitch = pitch; patch.pillow = pillow; patch.dynamicHigh = high;   // (the prepared responses')
    wet.set(gongGain(p.wet), smooth);
    driveAmount.set(p.drive, smooth);
    modulation.set(p.modulation, smooth);
    for (unsigned c = 0; c < GongMics; ++c) {
      micGain[c].set(p.mic[c], smooth);
      micEnable[c].set(float(p.micEnabled[c] && attached[c]), smooth);
    }
    for (int c = 0; c < lanes; ++c) {
      lane[c].preDrift.set(p.modulation);
      lane[c].postDrift.set(p.modulation);
    }
  }

  std::array<float, GongMics> gains(double bpm) {
    std::array<float, GongMics> result{};
    if (patch.trip) {
      bpm = std::isfinite(bpm) && bpm > 0.0 ? bpm : 120.0;
      const double beats = 4.0;   // (ATTIC gives no meter: 4/4)
      const float hz = patch.tripSync ? float(bpm / (60.0 * beats * Divisions[int(patch.tripSpeed * 20.f)]))
                                      : std::exp(std::fma(patch.tripSpeed, 7.6009026f, -4.6051702f));
      tripFreq.set(std::min(1000.f, hz), 2205);
      const double offsets[] = {0., .5, .75};
      for (unsigned c = 0; c < GongMics; ++c) {
        const double shifted = std::fmod(phase + Tau * (.25 + offsets[c] * patch.tripSpread), Tau);
        const float triangle = shifted >= Tau * .5 ? float(3.0 - shifted * 4.0 / Tau) : float(shifted * 4.0 / Tau - 1.0);
        micGain[c].set(std::fma(triangle, .5f, .5f));
      }
      phase += (Tau * tripFreq.next()) / Rate;
      if (phase >= Tau) phase -= Tau;
    }
    for (unsigned c = 0; c < GongMics; ++c) result[c] = micGain[c].next() * micEnable[c].next();
    return result;
  }
};

GongUnit::GongUnit() = default;
GongUnit::~GongUnit() = default;

void GongUnit::prepare(int lanes, uint64_t seed, const GongPatch &patch, const int (&frames)[GongMics], int place) {
  auto next = std::make_unique<Impl>();
  next->lanes = std::clamp(lanes, 1, 2);
  next->patch.pitch = patch.pitch; next->patch.pillow = patch.pillow; next->patch.dynamicHigh = patch.dynamicHigh;
  for (int c = 0; c < next->lanes; ++c) next->lane[c].conv.prepare(frames, 2 * place + c);
  next->excitation.prepare(seed + 31, GongLoopFrames, patch.dynamicHigh, patch.pillow);
  next->preDelay.init(seed);
  next->postDelay.init(seed + 1);
  for (int c = 0; c < next->lanes; ++c) {
    next->lane[c].preDrift.init(seed + 2 + 2 * uint64_t(c), c & 1);
    next->lane[c].postDrift.init(seed + 3 + 2 * uint64_t(c), c & 1);
  }
  next->tripFreq.set(.01f, 0);
  next->configure(patch, 0);
  impl_ = std::move(next);
}

void GongUnit::attach(int mic, const GongResponse *r) {
  if (!impl_ || !r || mic < 0 || mic >= GongMics || impl_->attached[mic]) return;
  for (int c = 0; c < impl_->lanes; ++c) impl_->lane[c].conv.attach(mic, *r, c & 1);
  impl_->attached[mic] = true;
  impl_->micEnable[mic].set(float(impl_->patch.micEnabled[mic]));   // (heard from now, on the AU's ramp)
}
void GongUnit::setLoop(const std::vector<float> *loop) { if (impl_) impl_->loop = loop; }
bool GongUnit::attached(int mic) const { return impl_ && mic >= 0 && mic < GongMics && impl_->attached[mic]; }
void GongUnit::set(const GongPatch &p, int smooth) { if (impl_) impl_->configure(p, smooth); }

void GongUnit::render(const float *const *in, float *const *out, int frames, double bpm) {
  if (!impl_ || !in || !out || frames <= 0) return;
  auto &s = *impl_;
  static const std::vector<float> none;
  const std::vector<float> &loop = s.loop ? *s.loop : none;
  const float pitchGain = s.patch.pitch == GongPitch::Low ? 1.5f : 1.f;
  constexpr int Block = 64;
  for (int offset = 0; offset < frames; offset += Block) {
    const int count = std::min(frames - offset, Block);
    float block[2][Block];
    float modulation[Block], postDelay[Block], wet[Block];
    std::array<float, GongMics> gains[Block];
    for (int n = 0; n < count; ++n) {
      gains[n] = s.gains(bpm);
      modulation[n] = s.modulation.next();
      const float preDelay = s.preDelay.next(modulation[n]);
      postDelay[n] = s.postDelay.next(modulation[n]);
      wet[n] = s.wet.next();
      const float amount = s.driveAmount.next();
      for (int c = 0; c < s.lanes; ++c) {
        auto &lane = s.lane[c];
        const float input = in[c][offset + n];
        const float driven = lane.preDrift.tick(drive(input, amount));
        const float delayed = lane.preDelay.tick(driven, preDelay);
        block[c][n] = modulation[n] > 0.f ? delayed : driven;
      }
    }
    float *left = block[0];
    float *right = s.lanes > 1 ? block[1] : left;
    if (s.patch.howl) s.excitation.howl(left, right, count);
    if (s.patch.chain1 || s.patch.chain2) s.excitation.chains(left, right, count, s.patch.chain1, s.patch.chain2, s.patch.pillow, loop);
    for (int n = 0; n < count; ++n) {
      for (int c = 0; c < s.lanes; ++c) {
        auto &lane = s.lane[c];
        float excitation = block[c][n];
        for (int k = 0; k < 3; ++k) excitation = lane.filter[k].tick(excitation, Prefilter[k]);
        float heard[GongMics];
        lane.conv.tick(excitation, heard);
        float output = 0.f;
        for (int mic = 0; mic < GongMics; ++mic)
          if (s.attached[mic]) output += gains[n][size_t(mic)] * heard[mic];
        output = lane.postDrift.tick(output * (.98f * pitchGain));
        const float delayed = lane.postDelay.tick(output, postDelay[n]);
        if (modulation[n] > 0.f) output = delayed;
        out[c][offset + n] = wet[n] * output;
      }
    }
  }
}

// ---- the bank
namespace {
// the 36 responses' frames (gongamp-dsp-research/reference/prepared-kernels/index.json): [pitch][pillow][Dynamic][mic]
constexpr int FileFrames[3][2][2][GongMics] = {
  {{{1905280, 2184256, 2298816}, {2298432, 2331648, 2823424}}, {{249856, 290944, 331904}, {290816, 274560, 372992}}},
  {{{462400, 544384, 544448}, {552576, 552640, 650944}}, {{77312, 77312, 93696}, {85504, 77312, 110080}}},
  {{{241216, 274048, 282304}, {282176, 282240, 331392}}, {{44480, 44544, 52736}, {44544, 44544, 60928}}},
};
constexpr long MostFrames = 2883584;   // (the longest a response file may be: 65.4 s)

bool makeResponse(const std::vector<float> &interleaved, int frames, GongResponse &r) {
  const Plans &pl = plans();
  r.frames = frames;
  std::vector<float> x, z;
  for (int ch = 0; ch < 2; ++ch) {
    for (int i = 0; i < GongHead; ++i) r.head[ch][i] = i < frames ? interleaved[size_t(2 * i + ch)] : 0.f;
    for (int l = 0; l < GongLevels; ++l) {
      const int P = GongLevelP[l], S = 2 * (P + 1), n = gongPartitions(l, frames);
      r.count[l] = n;
      r.spectra[ch][l].assign(size_t(n) * size_t(S), 0.f);
      x.assign(size_t(2 * P), 0.f); z.assign(size_t(2 * P), 0.f);
      for (int j = 0; j < n; ++j) {
        const int from = GongLevelFrom[l] + j * P, take = std::min(P, frames - from);
        std::fill(x.begin(), x.end(), 0.f);
        for (int i = 0; i < take; ++i) x[size_t(i)] = interleaved[size_t(2 * (from + i) + ch)];
        pl.forward(l, x.data(), r.spectra[ch][l].data() + size_t(j) * size_t(S), z.data());
      }
    }
  }
  return true;
}

struct Bank {
  std::mutex lock;
  std::condition_variable wake;
  struct Held { std::shared_ptr<GongAsset> asset; uint64_t used = 0; };
  std::vector<Held> held;
  std::deque<std::shared_ptr<GongAsset>> queue;
  std::string (*folder)() = nullptr;
  bool started = false;
  uint64_t clock = 0;
  std::atomic<int> pending{0};

  void loader() {
    for (;;) {
      std::shared_ptr<GongAsset> a;
      std::string (*where)() = nullptr;
      {
        std::unique_lock<std::mutex> l(lock);
        wake.wait(l, [&] { return !queue.empty(); });
        a = queue.front(); queue.pop_front();
        where = folder;
      }
      const std::string dir = where ? where() : std::string();
      bool ok = false;
      try { ok = !dir.empty() && gongLoad(*a, dir); } catch (...) { ok = false; }   // (no memory for it: as missing)
      if (!ok) a->state.store(GongAsset::Missing, std::memory_order_release);
      pending.fetch_sub(1, std::memory_order_relaxed);
    }
  }
  // (locked) idle assets past GongIdleBytes go, the longest unused first
  void trim() {
    for (;;) {
      std::size_t idle = 0;
      int oldest = -1;
      for (size_t i = 0; i < held.size(); ++i) {
        const auto &h = held[i];
        if (h.asset.use_count() > 1 || h.asset->state.load(std::memory_order_acquire) == GongAsset::Waiting) continue;
        idle += h.asset->response ? h.asset->response->bytes() : h.asset->loop.size() * sizeof(float);
        if (oldest < 0 || h.used < held[size_t(oldest)].used) oldest = int(i);
      }
      if (idle <= GongIdleBytes || oldest < 0) return;
      held.erase(held.begin() + oldest);
    }
  }
};
Bank &bank() { static Bank *b = new Bank; return *b; }   // (never destroyed: its thread may outlive main)
} // namespace

int gongFileFrames(int pitch, bool pillow, bool high, int mic) {
  if (pitch < 0 || pitch > 2 || mic < 0 || mic >= GongMics) return 0;
  return FileFrames[pitch][pillow][high][mic];
}
std::string gongFileName(const GongKey &k) {
  if (k.mic >= GongMics) return "chain-loop.f32";
  char b[32];
  std::snprintf(b, sizeof b, "p%d-h%d-d%d-m%d.f32", std::clamp(k.pitch, 0, 2), int(k.pillow), int(k.high), std::clamp(k.mic, 0, GongMics - 1));
  return b;
}

bool gongLoad(GongAsset &a, const std::string &folder) {
  const std::string path = folder + "/" + gongFileName(a.key);
  FILE *in = std::fopen(path.c_str(), "rb");
  if (!in) return false;
  bool ok = std::fseek(in, 0, SEEK_END) == 0;
  const long bytes = ok ? std::ftell(in) : -1;
  ok = ok && bytes > 0 && std::fseek(in, 0, SEEK_SET) == 0;
  if (ok && a.key.mic >= GongMics) {   // Chain 1's loop: mono float32, its own length
    ok = bytes == long(GongLoopFrames * sizeof(float));
    std::vector<float> loop(ok ? size_t(GongLoopFrames) : 0);
    ok = ok && std::fread(loop.data(), sizeof(float), loop.size(), in) == loop.size();
    ok = ok && std::all_of(loop.begin(), loop.end(), [](float v) { return std::isfinite(v); });
    std::fclose(in);
    if (!ok) return false;
    a.loop = std::move(loop);
    a.state.store(GongAsset::Ready, std::memory_order_release);
    return true;
  }
  ok = ok && bytes % 8 == 0 && bytes / 8 <= MostFrames;
  const int fileFrames = ok ? int(bytes / 8) : 0;
  const int frames = a.key.frames > 0 ? std::min(a.key.frames, fileFrames) : fileFrames;
  std::vector<float> data(ok ? size_t(2 * frames) : 0);
  ok = ok && frames > 0 && std::fread(data.data(), sizeof(float), data.size(), in) == data.size();
  std::fclose(in);
  ok = ok && std::all_of(data.begin(), data.end(), [](float v) { return std::isfinite(v); });
  if (!ok) return false;
  if (frames < fileFrames) {   // cut to its TAIL: the last second (a quarter at most) faded out, a raised cosine
    const int len = std::max(1, std::min(44100, frames / 4)), from = frames - len;
    for (int i = from; i < frames; ++i) {
      const float g = float(0.5 + 0.5 * std::cos(3.141592653589793 * double(i - from + 1) / double(len)));
      data[size_t(2 * i)] *= g; data[size_t(2 * i + 1)] *= g;
    }
  }
  auto r = std::make_unique<GongResponse>();
  if (!makeResponse(data, frames, *r)) return false;
  a.response = std::move(r);
  a.state.store(GongAsset::Ready, std::memory_order_release);
  return true;
}

void gongSetFolder(std::string (*folder)()) {
  auto &b = bank();
  std::lock_guard<std::mutex> l(b.lock);
  b.folder = folder;
}

std::shared_ptr<GongAsset> gongAsset(const GongKey &key, bool load) {
  auto &b = bank();
  std::lock_guard<std::mutex> l(b.lock);
  ++b.clock;
  for (auto &h : b.held) {
    if (!(h.asset->key == key)) continue;
    h.used = b.clock;
    if (load && h.asset->state.load(std::memory_order_acquire) == GongAsset::Missing) {   // (the files may have come since)
      h.asset->state.store(GongAsset::Waiting, std::memory_order_release);
      b.queue.push_back(h.asset);
      b.pending.fetch_add(1, std::memory_order_relaxed);
      b.wake.notify_one();
    }
    return h.asset;
  }
  if (!load) return nullptr;
  auto a = std::make_shared<GongAsset>();
  a->key = key;
  b.held.push_back({a, b.clock});
  b.queue.push_back(a);
  b.pending.fetch_add(1, std::memory_order_relaxed);
  if (!b.started) { b.started = true; std::thread([&b] { b.loader(); }).detach(); }
  b.wake.notify_one();
  b.trim();
  return a;
}

void gongRest() {
  auto &b = bank();
  std::lock_guard<std::mutex> l(b.lock);
  b.held.erase(std::remove_if(b.held.begin(), b.held.end(), [](const Bank::Held &h) { return h.asset.use_count() == 1; }), b.held.end());   // (one still waiting to be read is in the queue too)
}

int gongBankState() {
  auto &b = bank();
  if (b.pending.load(std::memory_order_relaxed) > 0) return 1;
  std::lock_guard<std::mutex> l(b.lock);
  for (const auto &h : b.held)   // (only those a module still holds)
    if (h.asset.use_count() > 1 && h.asset->state.load(std::memory_order_acquire) == GongAsset::Missing) return 2;
  return 0;
}

} // namespace attic
int atticGongFrames(int pitch, bool pillow, bool high, int mic) { return attic::gongFileFrames(pitch, pillow, high, mic); }
} // namespace amalthea
