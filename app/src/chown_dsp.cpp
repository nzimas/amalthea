// CHOWN's sound (chown.hpp, docs/CHOWN.md): Stria's engine rebuilt, block for block. Everything runs on Stria's
// control period (1024 samples at 44.1 kHz): notes start on it, the k-rate values step on it, the morph glides on it.
// Inside a period the audio is sample-accurate. Written from our own study of how Stria behaves; no code of its own.
#include "chown.hpp"
#include "attic_fft.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <vector>
namespace amalthea {
int chownYTarget(int choice);
namespace {
constexpr double Pi = 3.14159265358979323846;
constexpr int B = ChownBlock;
constexpr double Sr = ChownRate, Kr = Sr / B;
constexpr int TabN = 16384, TabShift = 18;   // the wave tables: 2^14 points, read by the top bits of a 32-bit phase
constexpr double PhaseK = 4294967296.0 / Sr;  // Hz to phase increment

struct Rng {
  uint32_t s;
  explicit Rng(uint32_t seed = 1) : s(seed ? seed : 0x9e3779b9u) {}
  uint32_t next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
  float r() { return float(next() >> 8) / 16777216.f; }          // [0, 1)
  float bi() { return 2 * r() - 1; }                              // [-1, 1)
};

// ---- the shared tables (built once, in chownWarm)
struct Tables {
  std::vector<float> wave[8];   // Stria's eight basic waves (Fourier sums, each scaled to a peak of 1)
  float shape[ChownShapes][8];  // the mixture shapes: each partial's level
  std::vector<float> hann8192, blackman, dop, saw, half, win4096;
  Tables() {
    static const std::vector<std::pair<int, double>> h[8] = {
      {{1, 1}},
      {{1, 1}, {4, .01}, {6, .03}, {7, .02}, {15, .01}},
      {{1, 1}, {3, .1}, {15, .1}, {21, .1}},
      {{1, 1}, {9, .1}, {10, .2}, {15, .3}, {16, .31}, {21, .1}, {23, .05}},
      {{1, 1}, {4, .125}, {5, .25}, {6, .7}, {7, 1}, {8, .7}, {9, .25}, {14, .2}, {15, .5}, {16, .7}, {17, .5}, {18, .1}},
      {{1, 1}, {3, .1}, {11, 1}, {15, .1}, {21, .1}},
      {{1, 1}, {9, .1}, {10, .2}, {15, 1}, {16, 1}, {21, .1}, {23, .05}},
      {{1, 1}, {4, .125}, {5, .25}, {6, .7}, {7, 1}, {8, .7}, {9, .25}, {14, .2}, {15, .5}, {16, .7}, {17, .5}, {18, .1}},
    };
    for (int t = 0; t < 8; ++t) {
      auto &w = wave[t];w.assign(TabN + 1, 0.f);
      std::vector<double> d(TabN);double peak = 0;
      for (int i = 0; i < TabN; ++i) {
        double s = 0;
        for (const auto &[n, a] : h[t]) s += a * std::sin(2 * Pi * n * i / TabN);
        d[size_t(i)] = s; peak = std::max(peak, std::fabs(s));
      }
      for (int i = 0; i < TabN; ++i) w[size_t(i)] = float(d[size_t(i)] / peak);
      w[TabN] = w[0];
    }
    // The mixture shapes: eight points of a curve from a to b whose end is never reached (index 8 would hold it),
    // each then scaled to a top of 1. c: the curve (0 straight).
    struct Seg { double a, b, c; int len; };
    static const std::vector<Seg> sh[ChownShapes] = {
      {{1, 0, 0, 8}}, {{1, .1, 0, 8}}, {{.1, 1, 0, 8}}, {{1, .1, 2, 8}}, {{.1, 1, -2, 8}}, {{1, .1, -2, 8}}, {{.1, 1, 2, 8}},
      {{1, .1, 0, 4}, {.1, 1, 0, 4}}, {{.1, 1, 0, 4}, {1, .1, 0, 4}},
    };
    for (int s = 0; s < ChownShapes; ++s) {
      double v[9];int at = 0;v[0] = sh[s][0].a;
      if (s == 0) { for (double &x : v) x = 1; }
      else for (const auto &g : sh[s]) {
        for (int i = 1; i <= g.len && at + i <= 8; ++i)
          v[at + i] = g.c == 0 ? g.a + (g.b - g.a) * i / g.len : g.a + (g.b - g.a) * (1 - std::exp(g.c * i / g.len)) / (1 - std::exp(g.c));
        at += g.len;
      }
      double peak = 0;for (int i = 0; i < 8; ++i) peak = std::max(peak, std::fabs(v[i]));
      for (int i = 0; i < 8; ++i) shape[s][i] = float(v[i] / peak);
    }
    hann8192.resize(8193);blackman.resize(8193);
    double bpeak = 0;
    for (int i = 0; i <= 8192; ++i) {
      const double x = 2 * Pi * i / 8192;
      hann8192[size_t(i)] = float(.5 - .5 * std::cos(x));
      const double b = .35878 - .48829 * std::cos(x) + .14128 * std::cos(2 * x) - .01168 * std::cos(3 * x);
      blackman[size_t(i)] = float(b); bpeak = std::max(bpeak, b);
    }
    for (auto &b : blackman) b = float(b / bpeak);
    // DOPPLER's pitch curve: a cubic spline through (0, 1) (210, .8) (302, -.8) (512, -1), flat at both ends, each
    // inner slope that of the parabola through the point and its neighbours; then scaled to a peak of 1.
    {
      const double px[4] = {0, 210, 302, 512}, py[4] = {1, .8, -.8, -1};
      double m[4] = {0, 0, 0, 0};
      for (int i = 1; i < 3; ++i) {   // the parabola's slope at the middle point
        const double x0 = px[i - 1], x1 = px[i], x2 = px[i + 1], y0 = py[i - 1], y1 = py[i], y2 = py[i + 1];
        m[i] = y0 * (x1 - x2) / ((x0 - x1) * (x0 - x2)) + y1 * (2 * x1 - x0 - x2) / ((x1 - x0) * (x1 - x2)) + y2 * (x1 - x0) / ((x2 - x0) * (x2 - x1));
      }
      dop.resize(513);double peak = 0;
      for (int i = 0; i <= 512; ++i) {
        int s = i < 210 ? 0 : i < 302 ? 1 : 2;
        const double hgt = px[s + 1] - px[s], t = (i - px[s]) / hgt, t2 = t * t, t3 = t2 * t;
        const double y = (2 * t3 - 3 * t2 + 1) * py[s] + (t3 - 2 * t2 + t) * hgt * m[s] + (-2 * t3 + 3 * t2) * py[s + 1] + (t3 - t2) * hgt * m[s + 1];
        dop[size_t(i)] = float(y); peak = std::max(peak, std::fabs(y));
      }
      for (auto &d : dop) d = float(d / peak);
    }
    // CHOPPER's soft saw: 0 .9 1 -1 0 at 0 200 500 3596 4096
    saw.resize(4097);
    {
      const int x[5] = {0, 200, 500, 3596, 4096};const float y[5] = {0, .9f, 1, -1, 0};
      for (int i = 0; i <= 4096; ++i) { int s = 0; while (s < 3 && i > x[s + 1]) ++s; saw[size_t(i)] = y[s] + (y[s + 1] - y[s]) * float(i - x[s]) / float(x[s + 1] - x[s]); }
    }
    half.resize(1025);for (int i = 0; i <= 1024; ++i) half[size_t(i)] = float(std::sin(Pi * i / 1024));
    win4096.resize(4097);for (int i = 0; i <= 4096; ++i) win4096[size_t(i)] = float(.5 - .5 * std::cos(2 * Pi * i / 4096));
  }
};
const Tables &tables() { static const Tables t; return t; }

// A one-pole glide with a half-time (Stria's "port"), stepped once a control period.
inline float portCoef(double half) { return half <= 0 ? 1.f : float(1 - std::pow(.5, 1 / (Kr * half))); }

// Stria's level curve: the first half of a Hann window read at L / 2 without interpolation (8192 steps).
inline float levelCurve(float l) { const auto &t = tables(); return t.hann8192[size_t(std::clamp(int(std::clamp(l, 0.f, 1.f) * .5f * 8192), 0, 8192))]; }

// One note: PAD 1's (up to eight partials, FM pairs or plain oscillators) or PAD 2's (one FM pair).
struct Note {
  bool on = false;
  int pad = 0;bool ws = false, doppler = false;
  int lifeBlocks = 0, block = 0;   // how many control periods it lives, and the one it is in
  double dur = 1;                  // its length (s)
  int atk = 0, sus = 0, rel = 0;   // the envelope's segments, samples
  float lev = 0;                   // its level (PAD 1: shared by its partials)
  float c = 1, m = 1, ipk = 0, r = 0, y = 1, dopRange = 0;
  int side = 0, panDown = 0, n = 1;
  float f[8]{}, a[8]{};
  uint32_t cph[8]{}, mph[8]{};
  uint32_t gate = 0, pan = 0;      // DOPPLER's gate and pan phases (one cycle a note; they wrap)
  uint32_t order = 0;              // its age among PAD 2's (oldest first)
};

// ---- the effects
struct Fade {   // an effect switched on fades in, switched off fades out (from where it is), then rests
  float g = 0;bool on = false;
  void set(bool want) { on = want; }
  bool active() const { return on || g > 0; }
  // the gain at each sample of the period
  void run(float *out, double secs) {
    const float step = float(1 / (secs * Sr));
    for (int i = 0; i < B; ++i) { g = on ? std::min(1.f, g + step) : std::max(0.f, g - step); out[i] = g; }
  }
};

struct Delay {   // a delay line read with linear interpolation (Stria's vdelay: milliseconds)
  std::vector<float> buf;int w = 0;
  void init(int n) { buf.assign(size_t(n), 0.f); w = 0; }
  void clear() { std::fill(buf.begin(), buf.end(), 0.f); }
  float tick(float x, float ms) {
    buf[size_t(w)] = x;
    const int n = int(buf.size());
    double d = std::clamp(double(ms) * Sr / 1000, 0.0, double(n - 2));
    double rp = w - d;if (rp < 0) rp += n;
    const int i0 = int(rp);const float fr = float(rp - i0);const int i1 = i0 + 1 >= n ? 0 : i0 + 1;
    if (++w >= n) w = 0;
    return buf[size_t(i0)] + fr * (buf[size_t(i1)] - buf[size_t(i0)]);
  }
};

struct Chopper {   // a delay swept by a soft saw, a tremolo whose speed follows the sweep, then a fixed gain
  Delay d[2];double ph[2]{0, .2}, tph[2]{0, .2};float lastA[2]{};
  void init() { for (auto &x : d) x.init(int(Sr * .1) + 4); clear(); }
  void clear() { for (auto &x : d) x.clear(); ph[0] = 0; ph[1] = .2; tph[0] = 0; tph[1] = .2; }
  void run(float *l, float *r, float aL, float aR, float wL, float wR) {
    const auto &saw = tables().saw;
    float *io[2] = {l, r};const float A[2] = {aL, aR}, W[2] = {wL, wR}, tr[2] = {20, 25};
    for (int c = 0; c < 2; ++c) {
      const float a0 = lastA[c], da = (A[c] - a0) / B;
      for (int i = 0; i < B; ++i) {
        const float a = a0 + da * float(i);
        const float s = saw[size_t(int(ph[c] * 4096) & 4095)];
        const float ms = a * s + a + .01f;
        float y = d[c].tick(io[c][i], ms);
        const float vol = .2f * ms;
        const float t = .25f * saw[size_t(int(tph[c] * 4096) & 4095)];
        y *= (1 + vol) * (1 + t);
        io[c][i] = y * .2875f;
        ph[c] += W[c] / Sr; ph[c] -= std::floor(ph[c]);
        tph[c] += tr[c] * vol / Sr; tph[c] -= std::floor(tph[c]);
      }
      lastA[c] = A[c];
    }
  }
};

struct OutOfRange {   // a gate on one sample a period, held, rung through a randomly tuned resonator, soft-clipped
  double ph = 0;float cf = 20, bw = 1;Rng g{0x0005eed1u};
  float x1[2]{}, x2[2]{}, y1[2]{}, y2[2]{}, wetLast = 0;
  void clear() { ph = 0; cf = 20; bw = 1; g = Rng(0x0005eed1u); for (int c = 0; c < 2; ++c) x1[c] = x2[c] = y1[c] = y2[c] = 0; }
  static float clip(float x) {
    const float a = std::fabs(x), s = x < 0 ? -1.f : 1.f;
    if (a <= .45f) return x;
    if (a <= .9f) { const float e = a - .45f; return s * (.45f + e / (1 + 4.938f * e * e)); }
    return s * .675f;
  }
  void run(float *l, float *r, float th, float hz, float wet) {
    ph += hz / Kr;
    if (ph >= 1) { ph -= std::floor(ph); cf = 20 + g.r() * float(Sr / 2 - 20); bw = 1 + g.r() * 499; }
    const double R = std::exp(-Pi * bw / Sr), c1 = 2 * R * std::cos(2 * Pi * cf / Sr), c2 = R * R;
    float *io[2] = {l, r};
    for (int c = 0; c < 2; ++c) {
      const float s = io[c][0], x = std::fabs(s) > th ? s : 0.f;
      for (int i = 0; i < B; ++i) {
        const float w = wetLast + (wet - wetLast) * float(i) / B;
        const float y = float((x - R * x2[c]) + c1 * y1[c] - c2 * y2[c]);
        x2[c] = x1[c]; x1[c] = x; y2[c] = y1[c]; y1[c] = y;
        io[c][i] = w * clip(y) + (1 - w) * io[c][i];
      }
    }
    wetLast = wet;
  }
};

struct SyncGrain {   // a ring buffer written as it plays, read back by overlapping windowed grains
  static constexpr int Len = 131072, MaxGrains = 27;
  std::vector<float> ring[2];double wp = .01;
  struct G { bool on; double idx; double age; };
  G gr[2][MaxGrains]{};double start[2]{}, count[2]{};
  Rng g{0x5eed5eedu};
  void init() { for (auto &b : ring) b.assign(Len + 1, 0.f); clear(); }
  void clear() { for (auto &b : ring) std::fill(b.begin(), b.end(), 0.f); wp = .01; for (int c = 0; c < 2; ++c) { start[c] = 0; count[c] = 0; for (auto &x : gr[c]) x.on = false; } }
  void run(float *l, float *r, float gdur, float over, float pdev) {
    const auto &win = tables().win4096;
    const float pitch = 1 - g.r() * pdev;
    const double grSamples = std::max(2.0, double(gdur) * Sr), period = grSamples / std::max(1.f, over);
    float *io[2] = {l, r};
    for (int i = 0; i < B; ++i) {
      const double pos = wp * Len;const int wi = int(pos) % Len;
      const float env = wi < 36 ? float(wi) / 36 : wi > Len - 36 ? float(Len - wi) / 36 : 1.f;
      for (int c = 0; c < 2; ++c) {
        ring[c][size_t(wi)] = io[c][i] * env;
        if (count[c] <= 0) {   // a new grain at the shared read pointer, which then moves one grain period on
          for (auto &x : gr[c]) if (!x.on) { x.on = true; x.idx = start[c]; x.age = 0; break; }
          start[c] += period; if (start[c] >= Len) start[c] -= Len;
          count[c] += period;
        }
        count[c] -= 1;
        float sum = 0;
        for (auto &x : gr[c]) if (x.on) {
          const int i0 = int(x.idx);const float fr = float(x.idx - i0);
          const float s = ring[c][size_t(i0 % Len)] + fr * (ring[c][size_t((i0 + 1) % Len)] - ring[c][size_t(i0 % Len)]);
          const double we = x.age / grSamples * 4096;const int wi0 = std::min(4095, int(we));
          sum += s * (win[size_t(wi0)] + float(we - wi0) * (win[size_t(wi0 + 1)] - win[size_t(wi0)]));
          x.idx += pitch; if (x.idx >= Len) x.idx -= Len;
          if (++x.age >= grSamples) x.on = false;
        }
        io[c][i] = sum;
      }
      wp += 1.0 / Len; if (wp >= 1) wp -= 1;
    }
  }
};

struct SpecArp {   // a phase vocoder: one band of the spectrum kept loud (x3) and swept, the rest turned down
  static constexpr int N = 512, Hop = 128, Bins = N / 2 + 1;
  attic::RealFft<N> fft;
  std::vector<float> window;
  struct Ch {
    std::vector<float> in, out, lastPhase, sumPhase;int w = 0, r = 0, fill = 0;   // in: a ring of N; out: a ring of N
  } ch[2];
  std::vector<float> z, X, frame;
  double lfo = 0;
  void init() {
    fft.init();window.resize(N);for (int i = 0; i < N; ++i) window[size_t(i)] = float(.5 - .5 * std::cos(2 * Pi * i / N));
    z.assign(N, 0.f); X.assign(2 * Bins, 0.f); frame.assign(N, 0.f);
    for (auto &c : ch) { c.in.assign(N, 0.f); c.out.assign(N, 0.f); c.lastPhase.assign(Bins, 0.f); c.sumPhase.assign(Bins, 0.f); }
    clear();
  }
  void clear() { lfo = 0; for (auto &c : ch) { std::fill(c.in.begin(), c.in.end(), 0.f); std::fill(c.out.begin(), c.out.end(), 0.f); std::fill(c.lastPhase.begin(), c.lastPhase.end(), 0.f); std::fill(c.sumPhase.begin(), c.sumPhase.end(), 0.f); c.w = c.r = c.fill = 0; } }
  void frameOf(Ch &c, float b, float depth) {
    for (int i = 0; i < N; ++i) frame[size_t(i)] = c.in[size_t((c.w + i) & (N - 1))] * window[size_t(i)];   // the last N, oldest first
    fft.forward(frame.data(), X.data(), z.data());
    const int sel = int(b * Bins);
    const double expect = 2 * Pi * Hop / N;
    for (int k = 0; k < Bins; ++k) {
      const float re = X[size_t(2 * k)], im = X[size_t(2 * k + 1)];
      float mag = std::sqrt(re * re + im * im);const float ph = std::atan2(im, re);
      double d = ph - c.lastPhase[size_t(k)] - k * expect;c.lastPhase[size_t(k)] = ph;
      d -= 2 * Pi * std::floor(d / (2 * Pi) + .5);
      c.sumPhase[size_t(k)] = float(std::fmod(c.sumPhase[size_t(k)] + k * expect + d, 2 * Pi));
      mag *= k == sel ? 3.f : 1 - depth;
      X[size_t(2 * k)] = mag * std::cos(c.sumPhase[size_t(k)]); X[size_t(2 * k + 1)] = mag * std::sin(c.sumPhase[size_t(k)]);
    }
    fft.inverse(X.data(), frame.data(), z.data());
    for (int i = 0; i < N; ++i) c.out[size_t((c.r + i) & (N - 1))] += frame[size_t(i)] * window[size_t(i)] / 1.5f;   // Hann twice at a quarter hop: 1.5
  }
  void run(float *l, float *r, float rate, float range, float depth) {
    float *io[2] = {l, r};
    for (int i0 = 0; i0 < B; i0 += 64) {   // its own control period: 64 samples
      const float b = float(range * lfo);
      lfo += rate * 64 / Sr; lfo -= std::floor(lfo);
      for (int c = 0; c < 2; ++c) {
        auto &C = ch[c];
        for (int i = i0; i < i0 + 64; ++i) {
          C.in[size_t(C.w)] = io[c][i]; C.w = (C.w + 1) & (N - 1);
          io[c][i] = C.out[size_t(C.r)]; C.out[size_t(C.r)] = 0; C.r = (C.r + 1) & (N - 1);
          if (++C.fill >= Hop) { C.fill = 0; frameOf(C, c == 0 ? b : 1 - b, depth); }
        }
      }
    }
  }
};

struct Reverb {   // eight delay lines in a feedback network, each line's delay wandering, damped by one pole each
  struct Line { std::vector<float> buf;int w = 0;double base, exc, rate;int seed;double cur, target, inc;int left;float s = 0; };
  Line line[8];float wetLast = 0;float dcx[2]{}, dcy[2]{};
  void init() {
    static const double p[8][4] = {{2473, .0010, 3.100, 1966}, {2767, .0011, 3.500, 29491}, {3217, .0017, 1.110, 22937}, {3557, .0006, 3.973, 9830},
                                   {3907, .0010, 2.341, 20643}, {4127, .0011, 1.897, 22937}, {2143, .0017, .891, 29491}, {1933, .0006, 3.221, 14417}};
    for (int i = 0; i < 8; ++i) {
      // (the line lengths are given at 29761 Hz: 2473 is 2473 / 29761 s; the wander is in seconds)
      auto &L = line[i];L.base = p[i][0] / 29761.0 * Sr;L.exc = p[i][1] * Sr;L.rate = p[i][2];L.seed = int(p[i][3]);
      L.buf.assign(size_t(L.base + L.exc * 1.125 + 16.5), 0.f);
    }
    clear();
  }
  void next(Line &L) {   // the next stretch of a line's wander: a straight move to a new delay over 1 / rate seconds
    L.seed = (L.seed * 15625 + 1) & 0xffff;
    const int sv = L.seed >= 32768 ? L.seed - 65536 : L.seed;
    L.target = L.base + L.exc * sv / 32768.0;
    L.left = std::max(1, int(std::lround(Sr / L.rate)));
    L.inc = (L.target - L.cur) / L.left;
  }
  void clear() {
    for (int i = 0; i < 8; ++i) {
      auto &L = line[i];std::fill(L.buf.begin(), L.buf.end(), 0.f);L.w = 0;L.s = 0;
      static const int seeds[8] = {1966, 29491, 22937, 9830, 20643, 22937, 29491, 14417};
      L.seed = seeds[i];
      const int sv = L.seed >= 32768 ? L.seed - 65536 : L.seed;
      L.cur = L.base + L.exc * sv / 32768.0;next(L);
    }
    dcx[0] = dcx[1] = dcy[0] = dcy[1] = 0;
  }
  void run(float *l, float *r, float fb, float cut, float wet) {
    const double fco = 50 + cut * (Sr / 2 - 50), w = 2 * Pi * std::min(fco, Sr / 2) / Sr, cw = 2 - std::cos(w);
    const float k = float(cw - std::sqrt(cw * cw - 1));
    for (int i = 0; i < B; ++i) {
      float jn = 0;for (auto &L : line) jn += L.s;
      jn *= .25f;
      const float inL = l[i] + jn, inR = r[i] + jn;
      float oL = 0, oR = 0;
      for (int j = 0; j < 8; ++j) {
        auto &L = line[j];const int n = int(L.buf.size());
        L.buf[size_t(L.w)] = (j & 1 ? inR : inL) - L.s;
        double rp = L.w - L.cur;while (rp < 0) rp += n;
        const int i1 = int(rp);const float f = float(rp - i1);
        const int i0 = (i1 - 1 + n) % n, i2 = (i1 + 1) % n, i3 = (i1 + 2) % n;
        const float y0 = L.buf[size_t(i0)], y1 = L.buf[size_t(i1)], y2 = L.buf[size_t(i2)], y3 = L.buf[size_t(i3)];
        // four-point Lagrange cubic through y0 .. y3, read at y1 + f
        const float f2 = f * f;
        const float c3 = (f2 - 1) * (1.f / 6), cm = .5f * (f - 1) - c3, c2 = .5f * (f + 1) - .5f * (f2 - 1), c1 = .5f * (f2 - 1) - f;
        const float v = y1 + f * (cm * y0 + c1 * y1 + c2 * y2 + c3 * y3);
        const float vm = v * fb;
        L.s = vm + (L.s - vm) * k;
        (j & 1 ? oR : oL) += L.s;
        if (++L.w >= n) L.w = 0;
        L.cur += L.inc; if (--L.left <= 0) next(L);
      }
      float out[2] = {oL * .35f, oR * .35f};
      for (int c = 0; c < 2; ++c) { const float y = out[c] - dcx[c] + .99f * dcy[c]; dcx[c] = out[c]; dcy[c] = y; out[c] = y; }
      const float wv = wetLast + (wet - wetLast) * float(i) / B;
      l[i] = wv * out[0] + (1 - wv) * l[i]; r[i] = wv * out[1] + (1 - wv) * r[i];
    }
    wetLast = wet;
  }
};

struct Dynamics {   // a look-ahead compressor / expander with a soft knee, each side on its own, in 16-bit decibels
  static constexpr int Look = int(Sr * .05), Q = 4096;   // the queue of the window's maxima (a ring)
  struct Ch { std::vector<float> d;int w = 0;int qt[Q];float qv[Q];int qh = 0, qn = 0;float env = 0, gain = 1, last = -1;int t = 0; } ch[2];
  float ratio = 1;
  void init() { for (auto &c : ch) c.d.assign(Look, 0.f); clear(); }
  void clear() { for (auto &c : ch) { std::fill(c.d.begin(), c.d.end(), 0.f); c.w = 0; c.qh = c.qn = 0; c.env = 0; c.gain = 1; c.last = -1; c.t = 0; } }
  void run(float *l, float *r, float thresh, float low, float high, float ratioTarget, float att, float rel, const float *g) {
    ratio += portCoef(1) * (ratioTarget - ratio);
    const float ra = std::max(.01f, ratio), K = float(std::log(10.0) / 20) * (1 - ra) / ra, span = std::max(0.f, high - low);
    const float ca = att * Sr < 1 ? 1.f : float(1 - std::pow(.5, 1 / (Sr * att))), cr = rel * Sr < 1 ? 1.f : float(1 - std::pow(.5, 1 / (Sr * rel)));
    float *io[2] = {l, r};
    for (int c = 0; c < 2; ++c) {
      auto &C = ch[c];
      for (int i = 0; i < B; ++i) {
        const float x = io[c][i], ax = std::fabs(x) * 32768;
        while (C.qn > 0 && C.qv[(C.qh + C.qn - 1) & (Q - 1)] <= ax) --C.qn;
        C.qt[(C.qh + C.qn) & (Q - 1)] = C.t; C.qv[(C.qh + C.qn) & (Q - 1)] = ax; ++C.qn;
        while (C.qt[C.qh] <= C.t - Look) { C.qh = (C.qh + 1) & (Q - 1); --C.qn; }
        if (ax > C.env) C.env += ca * (ax - C.env);
        else if (C.env > C.qv[C.qh]) C.env += cr * (ax - C.env);
        if (C.env != C.last) {
          C.last = C.env;
          const float db = 20 * std::log10(C.env + .001f), ex = db - low;
          if (db >= low) C.gain = span > 0 && ex < span ? std::exp(K / (2 * span) * ex * ex) : std::exp(K * span / 2) * std::exp(K * (ex - span));
          else C.gain = db < thresh ? 0.f : 1.f;
        }
        const float delayed = C.d[size_t(C.w)];C.d[size_t(C.w)] = x;if (++C.w >= Look) C.w = 0;
        ++C.t;
        io[c][i] = g[i] * delayed * C.gain + (1 - g[i]) * x;
      }
    }
  }
};

// The live wave of a pad: Stria's morph. A change of MORPH starts a glide of 0.2 s from the sine towards the new
// position, which covers only about half the way before it ends; a change that comes while a glide runs is lost.
struct Morph {
  std::vector<float> tab;float lastValue = -1, written = -1, y = 0, target = 0;int left = 0;
  void init() { tab = tables().wave[0]; }
  void clear() { tab = tables().wave[0]; lastValue = -1; written = 0; left = 0; y = 0; }
  void step(float value) {
    const bool changed = value != lastValue;
    lastValue = value;
    if (changed && left <= 0) { target = value - 1; y = 0; left = int(std::lround(.2 * Kr)); }
    if (left <= 0) return;
    y += portCoef(.2) * (target - y);
    --left;
    write(y);
  }
  void write(float m) {
    m = std::clamp(m, 0.f, 7.f);
    if (m == written) return;
    written = m;
    const auto &w = tables().wave;
    const int i = std::min(6, int(m));const float f = m - float(i);
    const float *a = w[i].data(), *b = w[i + 1].data();
    for (int k = 0; k <= TabN; ++k) tab[size_t(k)] = a[k] + f * (b[k] - a[k]);
  }
};
} // namespace

struct ChownVoiceImpl {
  Rng rng;
  std::array<float, ChownValues> e{};   // the values this period (the patch, its LFOs and the macros in them)
  std::array<double, ChownLfos> lfoPh{};std::array<float, ChownLfos> lfoHeld{}, lfoFrom{};
  std::vector<float> grid;int gridCount = 0, gridTop = 0;std::array<float, 12> gridKey{};bool gridMade = false;
  Morph morph[2];
  std::vector<Note> notes;   // PAD 1's and PAD 2's, ChownMaxPolyphony each
  uint32_t order = 0;
  bool padOn[2]{};int countdown[2]{};
  bool jitOn[2]{};double jitPh[2]{};float jitNum[2]{};Rng jitRng[2];float jit[2]{};
  float lev[2]{}, xfade = 0, gP1 = 1, gP2 = 0, gP1Last = 1, gP2Last = 0;bool levInit = false;
  Fade fx[6];Chopper chop;OutOfRange oor;SyncGrain sync;SpecArp arp;Reverb rev;Dynamics dyn;
  float busL[B]{}, busR[B]{}, fade[B]{}, xf1[B]{}, xf2[B]{};
  float out[2 * B]{};int outAt = B;   // the period ready to be played, interleaved, and where playing is in it
  float dcx[2]{}, dcy[2]{};
  float tailEnergy = 0;
  ChownView view;
  ChownVoiceImpl() {
    grid.assign(ChownGridMax, 0.f);
    for (auto &m : morph) m.init();
    notes.resize(2 * ChownMaxPolyphony);
    chop.init(); sync.init(); arp.init(); rev.init(); dyn.init();
  }
  void reset(uint32_t seed, int stagger) {
    rng = Rng(seed * 2654435761u + 1);
    for (auto &n : notes) n.on = false;
    for (auto &m : morph) m.clear();
    gridMade = false; padOn[0] = padOn[1] = false; jitOn[0] = jitOn[1] = false; jit[0] = jit[1] = 0;
    levInit = false; lfoPh = {}; lfoHeld = {}; lfoFrom = {};
    for (auto &f : fx) f = Fade{};
    chop.clear(); oor.clear(); sync.clear(); arp.clear(); rev.clear(); dyn.clear();
    std::memset(out, 0, sizeof out);
    outAt = B - std::clamp(stagger, 0, B - 1); dcx[0] = dcx[1] = dcy[0] = dcy[1] = 0; tailEnergy = 0;
    view = ChownView{};
  }
  // The values this period: the patch, every LFO sweeping its value, the macros on top.
  void values(const ChownPatch &p, const ChownCtx &ctx) {
    e = p.v;
    for (int l = 0; l < ChownLfos; ++l) {
      const auto &L = p.lfo[size_t(l)];
      if (L.value < 0 || L.value >= ChownValues) continue;
      double &ph = lfoPh[size_t(l)];
      const double prev = ph;
      ph += L.hz / Kr;
      const bool wrapped = ph >= 1;ph -= std::floor(ph);
      if (wrapped || prev == 0) { lfoFrom[size_t(l)] = lfoHeld[size_t(l)]; lfoHeld[size_t(l)] = rng.r(); }
      float u;
      switch (L.shape) {
      case 1: u = ph < .5 ? 1.f : 0.f; break;
      case 2: u = float(ph < .5 ? 2 * ph : 2 - 2 * ph); break;
      case 3: u = float(ph); break;
      case 4: u = float(1 - ph); break;
      case 5: u = lfoHeld[size_t(l)]; break;
      case 6: u = lfoFrom[size_t(l)] + float(ph) * (lfoHeld[size_t(l)] - lfoFrom[size_t(l)]); break;
      default: u = float(.5 + .5 * std::sin(2 * Pi * ph)); break;
      }
      const auto &r = chownRange(L.value);
      e[size_t(L.value)] = r.lo + (L.lo + (L.hi - L.lo) * u) * (r.hi - r.lo);
    }
    static const int dest[ChownMacros] = {CvPad1X, CvVoices, CvStep, CvRate1, CvLength1, CvSpread1, CvIndex1, CvMorph1, CvRelease1};
    for (int m = 0; m < ChownMacros; ++m) {
      const float o = ctx.macro[size_t(m)];
      if (o == 0) continue;
      const auto &r = chownRange(dest[m]);
      e[size_t(dest[m])] = std::clamp(e[size_t(dest[m])] + o * .5f * (r.hi - r.lo), r.lo, r.hi);
    }
  }
  void buildGrid() {
    static const int keys[12] = {CvGrid, CvGeoFund, CvGeoRatio, CvHarmFund, CvHarmInharm, CvHarmNum, CvFibFund, CvFibFirst, CvScalMin, CvScalMax, CvScalNum, CvTempBase};
    std::array<float, 12> k;
    for (int i = 0; i < 12; ++i) k[size_t(i)] = e[size_t(keys[i])];
    if (gridMade && k == gridKey) return;
    gridKey = k; gridMade = true;
    ChownPatch g;g.v = e;
    std::fill(grid.begin(), grid.end(), 0.f);
    gridCount = chownGridBuild(g, grid.data(), ChownGridMax, &gridTop);
  }
  float gridAt(int i) const { return i >= 0 && i < ChownGridMax ? grid[size_t(i)] : 0.f; }
  int count(int pad, bool ws) const { int c = 0; for (const auto &n : notes) c += n.on && n.pad == pad && n.ws == ws; return c; }
  Note *freeNote() { for (auto &n : notes) if (!n.on) return &n; return nullptr; }
  void startCommon(Note &n, double dur, float atk, float rel) {
    n.on = true; n.block = 0; n.dur = dur;
    n.atk = int(dur * atk * Sr); n.rel = int(dur * rel * Sr); n.sus = std::max(0, int(dur * Sr) - n.atk - n.rel);
    n.doppler = fx[0].on;
    n.dopRange = n.doppler ? float(e[CvDopSpeed] / dur) : 0.f;
    n.gate = 0; n.pan = 0;
    for (int k = 0; k < 8; ++k) { n.cph[k] = 0; n.mph[k] = 0; }
  }
  void drawRatios(Note &n, float carHi, float modHi) {
    const float cmin = e[CvCarMin], mmin = e[CvModMin];
    n.c = cmin + rng.r() * (carHi - cmin);
    n.m = mmin + rng.r() * (modHi - mmin);
    if (e[CvIntFloat] < .5f) { n.c = std::trunc(n.c); n.m = std::trunc(n.m); }
  }
  void firePad1(float transposeRatio) {
    const bool ws = e[CvFmWs] >= .5f;
    if (count(0, ws) >= int(e[CvPolyphony])) return;   // full: the note is lost, nothing is stolen
    Note *n = freeNote();if (!n) return;
    const double dur = e[CvLength1];
    startCommon(*n, dur, e[CvAttack1], e[CvRelease1]);
    n->pad = 0; n->ws = ws; n->lifeBlocks = std::max(1, int(std::lround((dur + .05) * Kr)));
    n->r = rng.bi(); n->side = rng.bi() < 0 ? 0 : 1;
    drawRatios(*n, e[CvCarMax], e[CvModMax]);
    n->ipk = rng.r() * e[CvIndex1];
    const int shape = std::clamp(int(e[CvShape]), 0, ChownShapes - 1);
    n->n = std::clamp(int(e[CvVoices]), 1, 8);
    n->lev = levelCurve(lev[0]) / float(n->n);
    const float p = e[CvPad1X] * float(gridTop);
    const int b = int(p), step = std::clamp(int(e[CvStep]), 1, 9);
    const float j = std::pow(2.f, jit[0] / 12) * transposeRatio;
    for (int k = 0; k < 8; ++k) { n->f[k] = gridAt(b + k * step) * j; n->a[k] = tables().shape[shape][k]; }
    n->panDown = int(rng.next() & 1);
    ++view.fired;
  }
  void firePad2(const ChownCtx &ctx, float transposeRatio) {
    if (count(1, false) >= int(e[CvPolyphony])) return;
    Note *n = freeNote();if (!n) return;
    const float x = e[CvPad2X], y = e[CvPad2Y];
    const double dur = e[CvLength2];
    startCommon(*n, dur, e[CvAttack2], e[CvRelease2]);
    n->pad = 1; n->ws = false; n->lifeBlocks = std::max(1, int(std::lround(dur * Kr)));
    n->y = y; n->r = rng.bi() * y; n->side = rng.bi() <= 0 ? 0 : 1;
    drawRatios(*n, e[CvCarMin] + y * (e[CvCarMax] - e[CvCarMin]), e[CvModMin] + y * (e[CvModMax] - e[CvModMin]));
    n->ipk = rng.r() * e[CvIndex2] * y;
    n->n = 1; n->a[0] = 1;
    n->lev = levelCurve(lev[1]);
    n->f[0] = chownPad2Hz(x, int(e[CvOctaves]), e[CvBase], ctx.root, ctx.scaleMask) * std::pow(2.f, jit[1] / 12) * transposeRatio;
    n->panDown = int(rng.next() & 1);
    n->order = ++order;
    ++view.fired;
  }
  // The pads' clocks: a note when a pad starts, then one every round(kr / RATE) + 1 periods.
  void schedule(const ChownCtx &ctx) {
    const float tr = std::pow(2.f, float(ctx.transpose) / 12);
    // a pad plays while it is touched or HELD (PAD 2 also on AUTO)
    const bool want[2] = {ctx.running && (ctx.touch[0] || e[CvHold1] >= .5f), ctx.running && (ctx.touch[1] || e[CvHold2] >= .5f)};
    for (int p = 0; p < 2; ++p) {
      if (!want[p]) { padOn[p] = false; continue; }
      if (!padOn[p]) { padOn[p] = true; countdown[p] = 1; }
      if (--countdown[p] <= 0) {
        const float rate = e[p ? CvRate2 : CvRate1];
        countdown[p] = int(std::lround(Kr / rate)) + 1;
        if (p == 0) firePad1(tr); else firePad2(ctx, tr);
      }
    }
  }
  // Each pad's pitch jitter: a held random transposition (semitones), a new one every 1 / HZ seconds. Each time it
  // is switched on it starts over the same way (its first value half its DELTA up).
  void jitter() {
    for (int p = 0; p < 2; ++p) {
      const bool on = e[p ? CvJitter2 : CvJitter1] >= .5f;
      if (!on) { jitOn[p] = false; jit[p] = 0; continue; }
      if (!jitOn[p]) { jitOn[p] = true; jitPh[p] = 0; jitNum[p] = .5f; jitRng[p] = Rng(0x2545f491u + uint32_t(p)); }
      jit[p] = jitNum[p] * e[p ? CvJitterDelta2 : CvJitterDelta1];
      jitPh[p] += e[p ? CvJitterHz2 : CvJitterHz1] / Kr;
      if (jitPh[p] >= 1) { jitPh[p] -= std::floor(jitPh[p]); jitNum[p] = jitRng[p].bi(); }
    }
  }
  void renderNote(Note &n, float spreadNow) {
    const auto &t = tables();
    const float *tab = morph[n.pad].tab.data();
    const double t0 = double(n.block) * B / Sr;
    // this period's k values: DOPPLER's bend, the index's rise and fall
    float dop = 0;
    if (n.doppler) {
      const double u = std::min(1.0, t0 / n.dur), x = u * 512;const int i = std::min(511, int(x));
      dop = float((t.dop[size_t(i)] + (x - i) * (t.dop[size_t(i + 1)] - t.dop[size_t(i)])) * n.f[0] * n.dopRange);
    }
    const double half = n.dur / 2;
    const float index = n.ws ? 0.f : float(t0 < half ? n.ipk * t0 / half : t0 < n.dur ? n.ipk * (n.dur - t0) / half : 0.0);
    float cinc[8], dev[8];uint32_t minc[8];
    for (int k = 0; k < n.n; ++k) {
      const float base = n.f[k] + dop + n.r * spreadNow;
      if (n.ws) { cinc[k] = float(base * PhaseK); dev[k] = 0; minc[k] = 0; continue; }
      const double fm = double(base) * n.m;
      cinc[k] = float(double(base) * n.c * PhaseK);
      dev[k] = float(index * fm * PhaseK);
      minc[k] = uint32_t(int64_t(fm * PhaseK));
    }
    const float *xf = n.pad ? xf2 : xf1;
    float *dst = n.side ? busR : busL;
    const int at0 = n.block * B, total = int(n.dur * Sr);
    const uint32_t gateInc = uint32_t(int64_t(1.0 / n.dur * PhaseK));
    for (int i = 0; i < B; ++i) {
      float s = 0;
      for (int k = 0; k < n.n; ++k) {
        if (n.ws) { s += n.a[k] * tab[n.cph[k] >> TabShift]; n.cph[k] += uint32_t(int64_t(cinc[k])); continue; }
        const float mod = tab[n.mph[k] >> TabShift] * dev[k];
        s += n.a[k] * tab[n.cph[k] >> TabShift];
        n.mph[k] += minc[k];
        n.cph[k] += uint32_t(int64_t(cinc[k] + mod));
      }
      const int at = at0 + i;
      float env;   // the note's envelope: up over ATTACK, held, down over RELEASE (PAD 2: twice, its own linen in its FM)
      if (n.doppler) {
        const double g = double(n.gate) / 4294967296.0 * 8192;const int gi = int(g);
        env = n.lev * (t.blackman[size_t(gi)] + float(g - gi) * (t.blackman[size_t(gi + 1)] - t.blackman[size_t(gi)]));
        n.gate += gateInc;
      } else {
        env = at < n.atk ? n.lev * float(at) / float(std::max(1, n.atk))
            : at < n.atk + n.sus ? n.lev
            : at < total ? n.lev * float(total - at) / float(std::max(1, n.rel)) : 0.f;
      }
      if (n.pad == 1) {   // PAD 2's FM pair is fed its own trapezoid: the level squared
        const float lin = at < n.atk ? n.lev * float(at) / float(std::max(1, n.atk)) : at < n.atk + n.sus ? n.lev : at < total ? n.lev * float(total - at) / float(std::max(1, n.rel)) : 0.f;
        s *= lin;
      }
      const float v = s * env * xf[i];
      if (n.doppler) {   // DOPPLER: a pan across the note, left to right or back
        double pp = double(n.pan) / 4294967296.0;if (n.panDown) pp = 1 - pp;
        busL[i] += v * float(std::cos(pp * Pi / 2)); busR[i] += v * float(std::sin(pp * Pi / 2));
        n.pan += gateInc;
      } else dst[i] += v;
    }
    if (++n.block >= n.lifeBlocks) n.on = false;
  }
  void period(const ChownPatch &p, const ChownCtx &ctx) {
    values(p, ctx);
    buildGrid();
    morph[0].step(e[CvMorph1]); morph[1].step(e[CvMorph2]);
    // levels (a quarter-second glide) and the pads' balance (Stria's law: PAD 1 favoured less than an equal-power fade)
    const float lc = portCoef(.25), xc = portCoef(.05);
    if (!levInit) { lev[0] = e[CvVolume1]; lev[1] = e[CvVolume2]; xfade = e[CvXFade]; levInit = true; }
    lev[0] += lc * (e[CvVolume1] - lev[0]); lev[1] += lc * (e[CvVolume2] - lev[1]);
    xfade += xc * (e[CvXFade] - xfade);
    const auto &half = tables().half;
    gP2 = half[size_t(std::clamp(int(xfade * .5f * 1024), 0, 1024))];
    gP1 = half[size_t(std::clamp(int((gP2 * .5f + .5f) * 1024), 0, 1024))];
    for (int i = 0; i < B; ++i) { const float f = float(i) / B; xf1[i] = gP1Last + f * (gP1 - gP1Last); xf2[i] = gP2Last + f * (gP2 - gP2Last); }
    gP1Last = gP1; gP2Last = gP2;
    fx[0].set(e[CvDoppler] >= .5f);
    schedule(ctx);
    jitter();
    std::memset(busL, 0, sizeof busL); std::memset(busR, 0, sizeof busR);
    // PAD 2's spread: each note, oldest first, scales the running spread by its own Y
    Note *p2[2 * ChownMaxPolyphony];int n2 = 0;
    for (auto &n : notes) if (n.on && n.pad == 1) p2[n2++] = &n;
    std::sort(p2, p2 + n2, [](const Note *a, const Note *b) { return a->order < b->order; });
    float spread2 = e[CvSpread2];
    std::array<uint8_t, 2> sounding{};
    for (int k = 0; k < n2; ++k) { spread2 *= p2[k]->y; renderNote(*p2[k], spread2); ++sounding[1]; }
    for (auto &n : notes) if (n.on && n.pad == 0) { renderNote(n, e[CvSpread1]); ++sounding[0]; }
    float lvl[2] = {0, 0};
    for (int i = 0; i < B; ++i) lvl[0] = std::max(lvl[0], std::max(std::fabs(busL[i]), std::fabs(busR[i])));
    // the effects, in Stria's order
    const bool sw[6] = {e[CvChopper] >= .5f, e[CvOor] >= .5f, e[CvSync] >= .5f, e[CvArp] >= .5f, e[CvReverb] >= .5f, e[CvDyn] >= .5f};
    for (int f = 1; f < 6; ++f) fx[f].set(sw[f - 1]);
    auto mixIn = [&](Fade &F, double secs, auto &&fn) {
      if (!F.active()) return;
      float dl[B], dr[B];std::memcpy(dl, busL, sizeof dl); std::memcpy(dr, busR, sizeof dr);
      fn(busL, busR);
      F.run(fade, secs);
      for (int i = 0; i < B; ++i) { busL[i] = fade[i] * busL[i] + (1 - fade[i]) * dl[i]; busR[i] = fade[i] * busR[i] + (1 - fade[i]) * dr[i]; }
    };
    mixIn(fx[1], 1.25, [&](float *l, float *r) { chop.run(l, r, e[CvChopAmtL], e[CvChopAmtR], e[CvChopSpdL], e[CvChopSpdR]); });
    mixIn(fx[2], .5, [&](float *l, float *r) { oor.run(l, r, e[CvOorThresh], e[CvOorHz], e[CvOorWet]); });
    mixIn(fx[3], .5, [&](float *l, float *r) { sync.run(l, r, e[CvSyncDur], e[CvSyncOver], e[CvSyncPitch]); });
    mixIn(fx[4], .5, [&](float *l, float *r) { arp.run(l, r, e[CvArpLfo], e[CvArpRange], e[CvArpDepth]); });
    mixIn(fx[5], .5, [&](float *l, float *r) { rev.run(l, r, e[CvRevFb], e[CvRevCut], e[CvRevWet]); });
    dynOn.set(sw[5]);
    if (dynOn.active()) { dynOn.run(fade, .5); dyn.run(busL, busR, e[CvDynThresh], e[CvDynLow], e[CvDynHigh], e[CvDynRatio], e[CvDynAtt], e[CvDynRel], fade); }
    else dyn.clear();
    if (!fx[1].active()) chop.clear();
    if (!fx[3].active()) sync.clear();
    if (!fx[4].active()) arp.clear();
    // the output stage: .707, the DC block (about 70 Hz), interleaved
    float energy = 0;
    for (int i = 0; i < B; ++i) {
      const float in[2] = {busL[i] * .707f, busR[i] * .707f};
      for (int c = 0; c < 2; ++c) { const float y = in[c] - dcx[c] + .99f * dcy[c]; dcx[c] = in[c]; dcy[c] = y; out[2 * i + c] = y; energy = std::max(energy, std::fabs(y)); }
    }
    tailEnergy = energy;
    outAt = 0;
    // what the screen draws
    view.gridCount = gridCount; view.gridTop = gridTop;
    {
      const float pp = e[CvPad1X] * float(gridTop);const int b = int(pp), step = std::clamp(int(e[CvStep]), 1, 9), nv = std::clamp(int(e[CvVoices]), 1, 8);
      for (int k = 0; k < 8; ++k) view.partial[size_t(k)] = k < nv ? gridAt(b + k * step) : 0.f;
    }
    view.pad2Hz = chownPad2Hz(e[CvPad2X], int(e[CvOctaves]), e[CvBase], ctx.root, ctx.scaleMask);
    view.notes = sounding; view.level[0] = lvl[0]; view.level[1] = energy;
    view.pos = {e[CvPad1X], e[CvPad1Y], e[CvPad2X], e[CvPad2Y]};
    ++view.serial;
  }
  Fade dynOn;
};

void chownWarm() { (void)tables(); }
ChownVoice::ChownVoice() : impl(new ChownVoiceImpl) {}
ChownVoice::~ChownVoice() { delete impl; }
void ChownVoice::reset(uint32_t seed, int stagger) { impl->reset(seed, stagger); }
void ChownVoice::render(const ChownPatch &p, const ChownCtx &ctx, float *out, int n) {
  auto &I = *impl;
  for (int f = 0; f < n; ++f) {
    if (I.outAt >= B) I.period(p, ctx);
    out[2 * f] = I.out[2 * I.outAt]; out[2 * f + 1] = I.out[2 * I.outAt + 1];
    ++I.outAt;
  }
}
const ChownView &ChownVoice::view() const { return impl->view; }
bool ChownVoice::quiet() const {
  for (const auto &n : impl->notes) if (n.on) return false;
  return impl->tailEnergy < 1e-5f;
}
} // namespace amalthea
