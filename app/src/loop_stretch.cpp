#include "loop_stretch.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <new>

namespace amalthea {
namespace {

constexpr double kPi = 3.14159265358979323846;
constexpr float kPif = 3.14159265358979f;

// Denormals flushed to zero while the call lasts.
struct FlushDenormals {
#if defined(__aarch64__)
  uint64_t previous = 0;
  FlushDenormals() {
    asm volatile("mrs %0, fpcr" : "=r"(previous));
    const uint64_t v = previous | (uint64_t(1) << 24);
    asm volatile("msr fpcr, %0" ::"r"(v));
  }
  ~FlushDenormals() { asm volatile("msr fpcr, %0" ::"r"(previous)); }
#else
  FlushDenormals() {}
  ~FlushDenormals() {}
#endif
};

// A zeroed array that reports a failed allocation instead of throwing.
template <typename T> struct Buf {
  T *p = nullptr;
  int64_t n = 0;
  Buf() = default;
  Buf(const Buf &) = delete;
  Buf &operator=(const Buf &) = delete;
  ~Buf() { delete[] p; }
  bool make(int64_t count, int64_t &bytes) {
    delete[] p;
    n = count > 0 ? count : 1;
    p = new (std::nothrow) T[size_t(n)]();
    if (!p) n = 0;
    bytes += n * int64_t(sizeof(T));
    return p != nullptr;
  }
  T &operator[](int64_t i) { return p[i]; }
  const T &operator[](int64_t i) const { return p[i]; }
};

// ---- small maths the compiler can run four at a time ----

inline float invSqrt(float x) {
  uint32_t i;
  std::memcpy(&i, &x, 4);
  i = 0x5f3759dfu - (i >> 1);
  float y;
  std::memcpy(&y, &i, 4);
  y *= 1.5f - 0.5f * x * y * y;
  y *= 1.5f - 0.5f * x * y * y;
  y *= 1.5f - 0.5f * x * y * y;
  return y;
}

// Angle of (x, y), about 1e-6 rad.
inline float angleOf(float y, float x) {
  const float ax = std::fabs(x), ay = std::fabs(y);
  const float hi = ax > ay ? ax : ay, lo = ax > ay ? ay : ax;
  const float q = lo / (hi + 1e-37f), s = q * q;
  float r = 0.0028662257f;
  r = r * s - 0.0161657367f;
  r = r * s + 0.0429096138f;
  r = r * s - 0.0752896400f;
  r = r * s + 0.1065626393f;
  r = r * s - 0.1420889944f;
  r = r * s + 0.1999355085f;
  r = r * s - 0.3333314528f;
  r = r * s * q + q;
  r = ay > ax ? 0.5f * kPif - r : r;
  r = x < 0.f ? kPif - r : r;
  return y < 0.f ? -r : r;
}

inline float wrapPi(float a) {
  const float t = a * (0.5f / kPif);
  const float k = float(int(t + (t >= 0.f ? 0.5f : -0.5f)));
  return a - k * 2.f * kPif;
}

// cos and sin of any moderate angle, about 1e-6.
inline void turnOf(float a, float &c, float &s) {
  const float w = wrapPi(a) * 0.5f, q = w * w;   // half angle in -pi/2..pi/2
  const float sn = w * (1.f + q * (-1.f / 6 + q * (1.f / 120 + q * (-1.f / 5040 + q * (1.f / 362880 - q * (1.f / 39916800))))));
  const float cs = 1.f + q * (-0.5f + q * (1.f / 24 + q * (-1.f / 720 + q * (1.f / 40320 + q * (-1.f / 3628800 + q * (1.f / 479001600))))));
  c = cs * cs - sn * sn;
  s = 2.f * sn * cs;
}

// Complex FFT, radix 4 (Stockham, so no bit reversal), split arrays, no scaling.
struct Fft {
  int n = 0;
  Buf<float> tw, tr, ti;   // twiddles for all stages in order; the second buffer
  bool init(int size, int64_t &bytes) {
    n = size;
    int64_t count = 0;
    for (int len = n; len >= 4; len /= 4) count += 6 * (len / 4);
    if (!tw.make(count, bytes) || !tr.make(n, bytes) || !ti.make(n, bytes)) return false;
    float *w = tw.p;
    for (int len = n; len >= 4; len /= 4) {
      const int m = len / 4;
      for (int p = 0; p < m; ++p)
        for (int k = 1; k <= 3; ++k) {
          w[(2 * k - 2) * m + p] = float(std::cos(2 * kPi * k * p / len));
          w[(2 * k - 1) * m + p] = float(-std::sin(2 * kPi * k * p / len));
        }
      w += 6 * m;
    }
    return true;
  }
  static inline void firstPass(int m, const float *w, const float *__restrict xr, const float *__restrict xi,
                               float *__restrict yr, float *__restrict yi) {
    const float *w1r = w, *w1i = w + m, *w2r = w + 2 * m, *w2i = w + 3 * m, *w3r = w + 4 * m, *w3i = w + 5 * m;
    for (int p = 0; p < m; ++p) {
      const float ar = xr[p], ai = xi[p], br = xr[p + m], bi = xi[p + m];
      const float cr = xr[p + 2 * m], ci = xi[p + 2 * m], dr = xr[p + 3 * m], di = xi[p + 3 * m];
      const float er = ar + cr, ei = ai + ci, fr = ar - cr, fi = ai - ci;
      const float gr = br + dr, gi = bi + di, hr = br - dr, hi = bi - di;
      const float ur = fr + hi, ui = fi - hr, vr = er - gr, vi = ei - gi, zr = fr - hi, zi = fi + hr;
      yr[4 * p] = er + gr;
      yr[4 * p + 1] = ur * w1r[p] - ui * w1i[p];
      yr[4 * p + 2] = vr * w2r[p] - vi * w2i[p];
      yr[4 * p + 3] = zr * w3r[p] - zi * w3i[p];
      yi[4 * p] = ei + gi;
      yi[4 * p + 1] = ur * w1i[p] + ui * w1r[p];
      yi[4 * p + 2] = vr * w2i[p] + vi * w2r[p];
      yi[4 * p + 3] = zr * w3i[p] + zi * w3r[p];
    }
  }
  static inline void pass(int m, int s, const float *w, const float *xr, const float *xi, float *yr, float *yi) {
    for (int p = 0; p < m; ++p) {
      const float w1r = w[p], w1i = w[p + m], w2r = w[p + 2 * m], w2i = w[p + 3 * m], w3r = w[p + 4 * m], w3i = w[p + 5 * m];
      const float *__restrict ar = xr + s * p, *__restrict ai = xi + s * p;
      const float *__restrict br = ar + s * m, *__restrict bi = ai + s * m;
      const float *__restrict cr = br + s * m, *__restrict ci = bi + s * m;
      const float *__restrict dr = cr + s * m, *__restrict di = ci + s * m;
      float *__restrict o0r = yr + 4 * s * p, *__restrict o0i = yi + 4 * s * p;
      float *__restrict o1r = o0r + s, *__restrict o1i = o0i + s;
      float *__restrict o2r = o1r + s, *__restrict o2i = o1i + s;
      float *__restrict o3r = o2r + s, *__restrict o3i = o2i + s;
      for (int q = 0; q < s; ++q) {
        const float er = ar[q] + cr[q], ei = ai[q] + ci[q], fr = ar[q] - cr[q], fi = ai[q] - ci[q];
        const float gr = br[q] + dr[q], gi = bi[q] + di[q], hr = br[q] - dr[q], hi = bi[q] - di[q];
        const float ur = fr + hi, ui = fi - hr, vr = er - gr, vi = ei - gi, zr = fr - hi, zi = fi + hr;
        o0r[q] = er + gr;
        o0i[q] = ei + gi;
        o1r[q] = ur * w1r - ui * w1i;
        o1i[q] = ur * w1i + ui * w1r;
        o2r[q] = vr * w2r - vi * w2i;
        o2i[q] = vr * w2i + vi * w2r;
        o3r[q] = zr * w3r - zi * w3i;
        o3i[q] = zr * w3i + zi * w3r;
      }
    }
  }
  // In place, forward. The inverse is run(im, re).
  void run(float *re, float *im) {
    float *xr = re, *xi = im, *yr = tr.p, *yi = ti.p;
    const float *w = tw.p;
    int s = 1, len = n;
    for (; len >= 4; len /= 4) {
      const int m = len / 4;
      if (s == 1) firstPass(m, w, xr, xi, yr, yi);
      else pass(m, s, w, xr, xi, yr, yi);
      w += 6 * m;
      s *= 4;
      std::swap(xr, yr);
      std::swap(xi, yi);
    }
    if (len == 2) {
      for (int q = 0; q < s; ++q) {
        const float ar = xr[q], ai = xi[q], br = xr[q + s], bi = xi[q + s];
        yr[q] = ar + br;
        yi[q] = ai + bi;
        yr[q + s] = ar - br;
        yi[q + s] = ai - bi;
      }
      std::swap(xr, yr);
      std::swap(xi, yi);
    }
    if (xr != re) {
      std::memcpy(re, xr, sizeof(float) * size_t(n));
      std::memcpy(im, xi, sizeof(float) * size_t(n));
    }
  }
};

// Both channels' spectra of one frame, bins 0..M/2.
struct Spectrum {
  Buf<float> lr, li, rr, ri;
  bool make(int bins, int64_t &bytes) { return lr.make(bins, bytes) && li.make(bins, bytes) && rr.make(bins, bytes) && ri.make(bins, bytes); }
  void swapWith(Spectrum &o) { std::swap(lr.p, o.lr.p); std::swap(li.p, o.li.p); std::swap(rr.p, o.rr.p); std::swap(ri.p, o.ri.p); }
};

// Bins waiting to pass their phase on, loudest first: one list per sixteenth of an octave of power.
struct LevelQueue {
  static constexpr int kLevels = 4096;
  int32_t head[kLevels];
  uint64_t used[kLevels / 64];
  Buf<int32_t> next;
  int top = -1;   // highest word that may hold something
  void clear() { std::memset(used, 0, sizeof used); top = -1; }
  static int levelOf(float power) {
    int32_t b;
    std::memcpy(&b, &power, 4);
    return std::max(0, b) >> 19;   // sign clear, so below 4096
  }
  void push(int node, float power) {
    const int l = levelOf(power), w = l >> 6;
    const uint64_t bit = uint64_t(1) << (l & 63);
    next[node] = (used[w] & bit) ? head[l] : -1;
    head[l] = node;
    used[w] |= bit;
    if (w > top) top = w;
  }
  int pop() {
    while (top >= 0 && !used[top]) --top;
    if (top < 0) return -1;
    const int b = 63 - __builtin_clzll(used[top]), l = top * 64 + b;
    const int node = head[l];
    head[l] = next[node];
    if (head[l] < 0) used[top] &= ~(uint64_t(1) << b);
    return node;
  }
};

struct Hit {
  int64_t at = 0;      // onset in the source (samples)
  int64_t out = 0;     // onset in the output
  float ratio = 0;     // the paper's compression rate r
  float strength = 0;  // how much it stands out, for choosing among neighbours and the lap's start
  int size = 0;        // window length at the hit
};

struct Frame {
  int64_t out = 0;     // centre in the output, from the lap's start
  int64_t src = 0;     // centre in the source, from the lap's start
  int32_t size = 0;    // window length
  float energy = 0;    // the source's mean square under the window, both channels (scaled)
  float gain = 1;      // level correction
  int32_t zone = -1;   // the hit whose attack this frame keeps at its own speed, or -1
};

class Stretcher {
public:
  const float *in = nullptr;
  float *out = nullptr;
  int64_t frames = 0, outFrames = 0;
  LoopStretchTuning tune;
  LoopStretchInfo *info = nullptr;
  const std::atomic<bool> *cancel = nullptr;
  std::atomic<float> *progress = nullptr;

  bool run();

private:
  static constexpr int kTable = 4096;
  double ratio = 1, slopeLimit = 2;
  int V = 4096, M = 8192, bins = 4097, overlap = 8;
  float inScale = 1;
  int64_t bytes = 0;
  Fft fft;
  Buf<float> hann, zr, zi, win;
  Spectrum cur, prev, back;
  Buf<float> power, powerPrev, rotR, rotI, stepR, stepI, slopeR, slopeI;
  Buf<uint8_t> done, fresh;
  LevelQueue queue;
  Buf<Hit> hits;
  int hitCount = 0;
  Buf<Frame> list;
  int64_t frameCount = 0;
  int64_t srcStart = 0, outStart = 0;
  // Closing the lap.
  Buf<float> savedR, savedI, turn, turnNow;
  Buf<int64_t> since;

  bool stopped() const { return cancel && cancel->load(std::memory_order_relaxed); }
  void report(double v) { if (progress) progress->store(float(v), std::memory_order_relaxed); }
  int64_t wrapSrc(int64_t i) const { i %= frames; return i < 0 ? i + frames : i; }

  // Half a Hann window as a table: hannAt(0) = 1 in the middle, 0 at the edge (x = 1).
  float hannAt(float x) const {
    const float p = x * kTable;
    const int i = int(p);
    if (i >= kTable) return 0.f;
    return hann[i] + (hann[i + 1] - hann[i]) * (p - float(i));
  }
  void makeWindow(int size) {   // win[j], j = 0..size/2, from the middle out
    const int half = size / 2;
    const float k = 1.f / float(half);
    for (int j = 0; j <= half; ++j) win[j] = hannAt(float(j) * k);
  }

  void split(Spectrum &s) const;
  void analyse(int64_t centre, int size, Spectrum &s, double *energy);
  void analyseSide(int64_t from, int length, int direction, Buf<float> &p);
  void sumPower(const Spectrum &s, Buf<float> &p) const {
    for (int m = 0; m < bins; ++m) p[m] = s.lr[m] * s.lr[m] + s.li[m] * s.li[m] + s.rr[m] * s.rr[m] + s.ri[m] * s.ri[m];
  }
  bool chooseWindow();
  bool findHits();
  int64_t placeOnset(int64_t near, int reach, float &rise);
  bool planHits();
  double sourceAt(double o, int k) const;
  int sizeAt(int64_t o, int64_t s, int k) const;
  bool planFrames();
  int64_t hitOut(int k) const { return k < hitCount ? hits[k].out : hits[k - hitCount].out + outFrames; }
  int64_t hitSrc(int k) const { return k < hitCount ? hits[k].at : hits[k - hitCount].at + frames; }
  int hitSize(int k) const { return hits[k % hitCount].size; }
  void markFresh(int k);
  void advance(int64_t f);
  void turnRotation(int64_t f, int64_t from, int64_t to);
  void render(int64_t f, bool turned);
  bool solve();
  void windowSums(int64_t from, int count, float *sum, float *gains, int64_t &first) const;
  bool finish();
};

// Two real signals went through one complex FFT; take them apart.
void Stretcher::split(Spectrum &s) const {
  const float *__restrict a = zr.p, *__restrict b = zi.p;
  float *__restrict lr = s.lr.p, *__restrict li = s.li.p, *__restrict rr = s.rr.p, *__restrict ri = s.ri.p;
  lr[0] = a[0]; li[0] = 0; rr[0] = b[0]; ri[0] = 0;
  const float *__restrict ae = a + M, *__restrict be = b + M;
  for (int m = 1; m < bins; ++m) {
    const float pr = a[m], pi = b[m], qr = ae[-m], qi = be[-m];
    lr[m] = 0.5f * (pr + qr);
    li[m] = 0.5f * (pi - qi);
    rr[m] = 0.5f * (pi + qi);
    ri[m] = 0.5f * (qr - pr);
  }
}

// Spectrum of the source around centre (from the lap's start), phases counted from the centre.
void Stretcher::analyse(int64_t centre, int size, Spectrum &s, double *energy) {
  const int half = size / 2;
  std::memset(zr.p + half, 0, sizeof(float) * size_t(M - 2 * half + 1));
  std::memset(zi.p + half, 0, sizeof(float) * size_t(M - 2 * half + 1));
  const float g = inScale * 2.f / float(size);
  int64_t i = wrapSrc(centre + srcStart);
  for (int j = 0; j < half; ++j) {
    const float w = win[j] * g;
    zr[j] = in[2 * i] * w;
    zi[j] = in[2 * i + 1] * w;
    if (++i >= frames) i = 0;
  }
  i = wrapSrc(centre + srcStart);
  for (int j = 1; j < half; ++j) {
    if (--i < 0) i = frames - 1;
    const float w = win[j] * g;
    zr[M - j] = in[2 * i] * w;
    zi[M - j] = in[2 * i + 1] * w;
  }
  if (energy) {
    double e = 0;
    for (int j = 0; j < half; ++j) e += double(zr[j] * zr[j] + zi[j] * zi[j]);
    for (int j = 1; j < half; ++j) e += double(zr[M - j] * zr[M - j] + zi[M - j] * zi[M - j]);
    // mean square under the window (sum of Hann squared = 3/8 of its length), scaled as the output is
    *energy = e / (0.375 * size) * 0.25 * size * size;
  }
  fft.run(zr.p, zi.p);
  split(s);
}

// Power spectrum of what lies on one side of a hit only (direction +1 after it, -1 before it).
void Stretcher::analyseSide(int64_t from, int length, int direction, Buf<float> &p) {
  std::memset(zr.p, 0, sizeof(float) * size_t(M));
  std::memset(zi.p, 0, sizeof(float) * size_t(M));
  int64_t i = wrapSrc(from + srcStart);
  const int edge = std::min(64, length / 4);
  const float g = inScale * 2.f / float(length);
  for (int j = 0; j < length; ++j) {
    float w = hannAt(float(j) / float(length)) * g;
    if (j < edge) w *= 1.f - hannAt(float(j) / float(edge));
    zr[j] = in[2 * i] * w;
    zi[j] = in[2 * i + 1] * w;
    i += direction;
    if (i >= frames) i = 0;
    if (i < 0) i = frames - 1;
  }
  fft.run(zr.p, zi.p);
  split(back);
  sumPower(back, p);
}

// The longest window that suits the loop: the one whose spectra hold the same energy in the fewest bins.
// Chords in the bass need a long one to come apart; drums, noise and vibrato are better off with a short one.
bool Stretcher::chooseWindow() {
  static const int sizes[3] = {4096, 6144, 8192};
  V = sizes[0];
  if (std::min(frames, outFrames) < 3 * sizes[2]) return true;
  Fft f;
  Buf<float> re, im;
  int64_t scratch = 0;
  const int N = sizes[2];
  if (!f.init(N, scratch) || !re.make(N, scratch) || !im.make(N, scratch)) return false;
  double cost[3] = {0, 0, 0};
  const int looks = int(std::min<int64_t>(96, frames / 2048));
  for (int i = 0; i < looks; ++i) {
    if (stopped()) return true;
    for (int k = 0; k < 3; ++k) {
      const int size = sizes[k];
      std::memset(re.p, 0, sizeof(float) * size_t(N));
      std::memset(im.p, 0, sizeof(float) * size_t(N));
      const int64_t from = i * frames / looks - size / 2;
      const float g = inScale / std::sqrt(float(size));
      for (int j = 0; j < size; ++j) {
        const float w = hannAt(std::fabs(float(j - size / 2)) / float(size / 2)) * g;
        const int64_t at = wrapSrc(from + j);
        re[j] = in[2 * at] * w;
        im[j] = in[2 * at + 1] * w;
      }
      f.run(re.p, im.p);
      for (int m = 0; m < N; ++m) cost[k] += std::sqrt(re[m] * re[m] + im[m] * im[m]);
    }
  }
  double best = 0.97 * cost[0];   // a longer one must earn its smear
  for (int k = 1; k < 3; ++k) {
    const double c = cost[k] * std::sqrt(std::sqrt(double(sizes[k]) / sizes[0]));
    if (c < best) { best = c; V = sizes[k]; }
  }
  return true;
}

// The sample where a rise starts, searched around near. rise: how many times the energy grows.
// The signal itself shows drums over hiss, its second difference shows hats over bass; the clearer one is used.
int64_t Stretcher::placeOnset(int64_t near, int reach, float &rise) {
  const int before = 512, after = 128;
  const int count = 2 * reach + before + after + 8;
  double bestScore = 0;
  int64_t best = near;
  const auto at = [&](int64_t i, int c) { return in[2 * wrapSrc(i) + c] * inScale; };
  const int64_t base = near - reach - before - 4;
  for (int kind = 0; kind < 2; ++kind) {
    // energy per sample in turnNow (long enough: see run())
    float *e = turnNow.p;
    double total = 0;
    for (int j = 0; j < count; ++j) {
      float sum = 0;
      for (int c = 0; c < 2; ++c) {
        const float a = at(base + j, c);
        const float v = kind == 0 ? a : a - 2.f * at(base + j - 1, c) + at(base + j - 2, c);
        sum += v * v;
      }
      e[j] = sum;
      total += sum;
    }
    const double floor = 1e-9 + 0.002 * total / count;
    double b = 0, a = 0;
    for (int j = 0; j < before; ++j) b += e[j];
    for (int j = before; j < before + after; ++j) a += e[j];
    double score = 0;
    int where = before;
    for (int j = before; j + after < count; ++j) {
      const double q = (a / after + floor) / (std::max(b, 0.0) / before + floor);
      if (q > score) { score = q; where = j; }
      b += e[j] - e[j - before];
      a += e[j + after] - e[j];
    }
    if (score > bestScore) {
      // the first sample of the rise that carries a few percent of its peak
      float peak = 0;
      for (int j = where; j < where + after && j < count; ++j) peak = std::max(peak, e[j]);
      float old = 0;
      for (int j = std::max(0, where - 256); j < where - 32; ++j) old = std::max(old, e[j]);
      const float mark = std::max(0.01f * peak, std::min(1.5f * old, 0.5f * peak));
      int j = std::max(0, where - 32);
      while (j < where + after - 1 && j < count - 1 && e[j] < mark) ++j;
      bestScore = score;
      best = base + j;
    }
  }
  rise = float(bestScore);
  return best;
}

// The paper's Sec. IV-B: bins whose phase has a mixed derivative near 1 are percussive; their share
// of each frame's magnitude peaks at the hits, and the peak's height says how far to shorten the windows.
bool Stretcher::findHits() {
  const int size = std::min(2048, std::max(512, V / 2)), hop = size / 8;
  const int64_t n = std::max<int64_t>(8, (frames + hop - 1) / hop);
  Buf<float> r, smooth, weight;
  int64_t scratch = 0;
  if (!r.make(n, scratch) || !smooth.make(n, scratch) || !weight.make(bins, scratch)) return false;
  bytes += scratch;
  // Loud lows would hide hats: count each bin against the loop's own mean spectrum.
  makeWindow(size);
  double sum = 0;
  const int64_t coarse = std::max<int64_t>(1, n / 64);
  for (int64_t f = 0; f < n; f += coarse) {
    analyse(f * frames / n, size, cur, nullptr);
    sumPower(cur, power);
    for (int m = 0; m < bins; ++m) weight[m] += power[m];
    if (stopped()) return true;
  }
  for (int m = 0; m < bins; ++m) sum += weight[m];
  const float little = float(sum / bins * 1e-5) + 1e-20f;
  {
    double run = 0;
    const int span = 8;
    for (int m = 0; m < bins; ++m) powerPrev[m] = weight[m];
    for (int m = -span; m < bins; ++m) {
      if (m + span < bins) run += powerPrev[m + span];
      if (m - span - 1 >= 0) run -= powerPrev[m - span - 1];
      if (m >= 0) weight[m] = 1.f / std::sqrt(std::sqrt(float(std::max(run, 0.0)) / (2 * span + 1) + little));
    }
  }
  const float expected = 2.f * kPif * float(hop) / float(M);   // the turn that a mixed derivative of 1 gives per bin
  for (int64_t f = -1; f < n; ++f) {
    if (stopped()) return true;
    const int64_t c = f * hop;
    analyse(c, size, cur, nullptr);
    analyse(c - hop, size, back, nullptr);
    sumPower(cur, power);
    sumPower(back, powerPrev);
    float loud = 0;
    for (int m = 0; m < bins; ++m) loud = std::max(loud, power[m] * weight[m] * weight[m]);
    if (f < 0) continue;
    double all = 0, hit = 0;
    const float least = 1e-4f * loud;   // theta_mag = 0.01 of the frame's top
    for (int m = 1; m + 1 < bins; ++m) {
      const float w2 = power[m] * weight[m] * weight[m];
      const float mag = std::sqrt(w2);
      all += mag;
      if (w2 < least || power[m] < 1.2f * powerPrev[m]) continue;   // only what grows: an onset, not an end
      float sr = 0, si = 0;
      for (int ch = 0; ch < 2; ++ch) {
        const float *ar = ch ? cur.rr.p : cur.lr.p, *ai = ch ? cur.ri.p : cur.li.p;
        const float *br = ch ? back.rr.p : back.lr.p, *bi = ch ? back.ri.p : back.li.p;
        const float ur = ar[m + 1] * ar[m] + ai[m + 1] * ai[m], ui = ai[m + 1] * ar[m] - ar[m + 1] * ai[m];
        const float vr = br[m + 1] * br[m] + bi[m + 1] * bi[m], vi = bi[m + 1] * br[m] - br[m + 1] * bi[m];
        sr += ur * vr + ui * vi;
        si += ui * vr - ur * vi;
      }
      const float mpd = angleOf(si * 1e12f, sr * 1e12f) / expected;
      if (mpd > 0.5f && mpd < 1.75f) hit += mag;
    }
    r[f] = loud > 1e-14f && all > 0 ? float(hit / all) : 0.f;
    if ((f & 15) == 0) report(0.08 * double(f) / double(n));
  }
  // Median of three against single odd frames, then peaks with a prominence of 0.1.
  for (int64_t f = 0; f < n; ++f) {
    const float a = r[(f + n - 1) % n], b = r[f], c = r[(f + 1) % n];
    smooth[f] = std::max(std::min(a, b), std::min(std::max(a, b), c));
  }
  int64_t room = 1;
  for (int64_t f = 0; f < n; ++f) room += smooth[f] > smooth[(f + n - 1) % n];
  if (!hits.make(room, bytes)) return false;
  hitCount = 0;
  for (int64_t f = 0; f < n && hitCount < room; ++f) {
    const float v = smooth[f];
    if (!(v > smooth[(f + n - 1) % n]) || v < 0.15f) continue;
    int64_t e = f;
    while (e - f < n && smooth[(e + 1) % n] == v) ++e;
    if (e - f >= n || smooth[(e + 1) % n] > v) continue;
    float left = v, right = v;
    for (int64_t k = 1; k < n; ++k) { const float q = smooth[(f + n - k) % n]; if (q > v) break; left = std::min(left, q); }
    for (int64_t k = 1; k < n; ++k) { const float q = smooth[(e + k) % n]; if (q > v) break; right = std::min(right, q); }
    if (v - std::max(left, right) < 0.1f) continue;
    float rise = 0;
    const int64_t centre = (f + e) / 2 * hop - hop / 2;
    const int64_t at = placeOnset(centre, size * 3 / 4, rise);
    // Beating chords and hiss make small peaks too, but the energy does not leap there.
    if (rise < (v < 0.3f ? 20.f : 4.f)) continue;
    Hit h;
    h.at = wrapSrc(at);
    h.ratio = std::min(1.f, v);
    double strong = 0;
    for (int j = 0; j < 1024; ++j) { const int64_t i = wrapSrc(at + j); strong += double(in[2 * i]) * in[2 * i] + double(in[2 * i + 1]) * in[2 * i + 1]; }
    h.strength = float(std::sqrt(strong / 2048) * inScale * h.ratio * std::min(1.0, std::log10(double(rise))));
    hits[hitCount++] = h;
  }
  return true;
}

// Which hits are kept, where each lands and how long its windows are; the lap starts at the strongest.
bool Stretcher::planHits() {
  Hit *h = hits.p;
  std::sort(h, h + hitCount, [](const Hit &a, const Hit &b) { return a.at < b.at; });
  // Two attacks closer than this, before or after, would pile up: the stronger keeps its place.
  const double apart = std::max(900.0, 660.0 / ratio);
  for (bool again = true; again && hitCount > 1;) {
    again = false;
    for (int k = 0; k < hitCount; ++k) {
      const int next = (k + 1) % hitCount;
      const int64_t gap = next > k ? h[next].at - h[k].at : h[next].at + frames - h[k].at;
      if (double(gap) >= apart) continue;
      const int gone = h[k].strength >= h[next].strength ? next : k;
      for (int j = gone; j + 1 < hitCount; ++j) h[j] = h[j + 1];
      --hitCount;
      again = true;
      break;
    }
  }
  if (info) {
    info->hits = hitCount;
    for (int k = 0; k < hitCount && k < info->room; ++k) {
      if (info->onsets) info->onsets[k] = h[k].at;
      if (info->ratios) info->ratios[k] = h[k].ratio;
    }
  }
  srcStart = outStart = 0;
  if (hitCount == 0) return true;
  int first = 0;
  for (int k = 1; k < hitCount; ++k) if (h[k].strength > h[first].strength) first = k;
  for (int k = 0; k < hitCount; ++k) h[k].out = std::min<int64_t>(outFrames - 1, std::llround(double(h[k].at) * ratio));
  srcStart = h[first].at;
  outStart = h[first].out;
  std::rotate(h, h + first, h + hitCount);
  for (int k = 0; k < hitCount; ++k) {
    h[k].at -= srcStart;
    h[k].out -= outStart;
    if (h[k].at < 0) { h[k].at += frames; h[k].out += outFrames; }
  }
  const int least = tune.shortest ? tune.shortest : 1024, most = tune.longest ? tune.longest : 2048;
  const double squeeze = 1.0 - std::min(ratio, 1.0 / ratio);
  for (int k = 0; k < hitCount; ++k) {
    // the paper's S = V - r^2 (1 - 1/alpha) V, the same for speeding up with alpha turned over
    double s = V - double(h[k].ratio) * h[k].ratio * squeeze * V;
    if (tune.hits == LoopStretchTuning::Anchored) {
      s = std::min<double>(std::max<double>(s, least), most);
      const int64_t gapS = hitSrc(k + 1) - hitSrc(k), gapO = hitOut(k + 1) - hitOut(k);
      const int64_t backS = k ? h[k].at - h[k - 1].at : hitSrc(hitCount) - h[hitCount - 1].at;
      const int64_t backO = k ? h[k].out - h[k - 1].out : hitOut(hitCount) - h[hitCount - 1].out;
      s = std::min(s, 0.6 * double(std::min(std::min(gapS, gapO), std::min(backS, backO))));
    }
    h[k].size = std::max(256, std::min(V, int(s))) & ~1;
  }
  return true;
}

// The time map, from the output to the source. k: the last hit at or before o.
double Stretcher::sourceAt(double o, int k) const {
  if (hitCount == 0 || tune.hits != LoopStretchTuning::Anchored) return o / ratio;
  const double o0 = double(hitOut(k)), o1 = double(hitOut(k + 1)), s0 = double(hitSrc(k)), s1 = double(hitSrc(k + 1));
  const double a = 0.5 * hitSize(k), b = 0.5 * hitSize(k + 1);
  if (o <= o0 + a) return s0 + (o - o0);
  if (o >= o1 - b) return s1 + (o - o1);
  return s0 + a + (o - o0 - a) * (s1 - b - s0 - a) / (o1 - b - o0 - a);
}

// Window length at a place: long windows stop short of the hits, in the source and in the output.
int Stretcher::sizeAt(int64_t o, int64_t s, int k) const {
  if (hitCount == 0) return V;
  int64_t w = V;
  for (int side = 0; side < 2; ++side) {
    const int j = k + side;
    int64_t ds = std::llabs(hitSrc(j) - s), dd = std::llabs(hitOut(j) - o);
    if (side) { ds -= 24; dd -= 24; }   // a rise may start a little before its mark
    if (tune.hits == LoopStretchTuning::Paper) dd = ds;
    w = std::min(w, std::max<int64_t>(hitSize(j), 2 * std::min(ds, dd)));
  }
  return int(w) & ~1;
}

bool Stretcher::planFrames() {
  for (int pass = 0; pass < 2; ++pass) {   // count, then keep
    int64_t o = 0, n = 0;
    int k = 0;
    while (o < outFrames) {
      if (hitCount) while (k + 1 < hitCount && hitOut(k + 1) <= o) ++k;
      Frame f;
      f.out = o;
      f.src = std::llround(sourceAt(double(o), k));
      f.size = sizeAt(o, f.src, k);
      if (hitCount && tune.hits == LoopStretchTuning::Anchored) {
        if (o - hitOut(k) <= hitSize(k) / 2) f.zone = k;
        else if (hitOut(k + 1) - o <= hitSize(k + 1) / 2) f.zone = (k + 1) % hitCount;
      }
      if (pass) list[n] = f;
      ++n;
      // The paper's overlaps: denser for long windows, a quarter of the window at the hits.
      const auto hopFor = [&](int size) {
        const double x = std::min(1.0, std::max(0.0, 2.0 * size / V - 0.5));   // 0 up to V/4, 1 from 3V/4
        return std::max(16, int(size / (4.0 + x * (overlap - 4))));
      };
      int64_t hop = hopFor(f.size);
      for (int t = 0; t < 2; ++t) {   // the next window may be shorter
        const int64_t q = std::min(o + hop, outFrames);
        int j = k;
        if (hitCount) while (j + 1 < hitCount && hitOut(j + 1) <= q) ++j;
        const int64_t s = std::llround(sourceAt(double(q), j));
        hop = std::min<int64_t>(hop, hopFor(sizeAt(q, s, j)));
      }
      o += hop;
    }
    frameCount = n;
    if (!pass && !list.make(n + 1, bytes)) return false;
  }
  list[frameCount] = list[0];   // the same frame a lap later
  list[frameCount].out = outFrames;
  list[frameCount].src = frames;
  return true;
}

// Bins that a hit brings, as against those that were sounding before it.
void Stretcher::markFresh(int k) {
  const Hit &h = hits[k];
  const int length = std::max(256, std::min<int>(2048, h.size));
  analyseSide(h.at - 8, length, 1, stepR);
  analyseSide(h.at - 24, length, -1, stepI);
  const int span = std::max(1, M / length);
  double a = 0, b = 0;
  for (int m = -span; m < bins; ++m) {
    if (m + span < bins) { a += stepR[m + span]; b += stepI[m + span]; }
    if (m - span - 1 >= 0) { a -= stepR[m - span - 1]; b -= stepI[m - span - 1]; }
    if (m >= 0) fresh[m] = a > 3.0 * b;
  }
}

// Finds the rotation of every bin of frame f from those of the frame before.
// Both channels are turned by the same angle, so what lies between them stays as it was; angles come
// from the sum of both channels' cross-spectra, which sides in opposite phase cannot cancel.
void Stretcher::advance(int64_t f) {
  const Frame &now = list[f], &last = list[f - 1];
  prev.swapWith(cur);
  std::swap(power.p, powerPrev.p);
  makeWindow(now.size);
  double energy = 0;
  analyse(now.src, now.size, cur, &energy);
  sumPower(cur, power);
  list[f].energy = float(energy);
  const int64_t hopOut = now.out - last.out, hopSrc = now.src - last.src;
  if (hopOut != hopSrc) {
    analyse(now.src - hopOut, now.size, back, nullptr);
    // Along time: the source's own advance over one output hop, so no phase has to be unwrapped.
    float top = 0;
    for (int m = 0; m < bins; ++m) top = std::max(top, std::max(power[m], powerPrev[m]));
    {
      const float *__restrict lr = cur.lr.p, *__restrict li = cur.li.p, *__restrict rr = cur.rr.p, *__restrict ri = cur.ri.p;
      const float *__restrict blr = back.lr.p, *__restrict bli = back.li.p, *__restrict brr = back.rr.p, *__restrict bri = back.ri.p;
      const float *__restrict plr = prev.lr.p, *__restrict pli = prev.li.p, *__restrict prr = prev.rr.p, *__restrict pri = prev.ri.p;
      float *__restrict sr = stepR.p, *__restrict si = stepI.p;
      for (int m = 0; m < bins; ++m) {
        const float tr = lr[m] * blr[m] + li[m] * bli[m] + rr[m] * brr[m] + ri[m] * bri[m];
        const float ti = li[m] * blr[m] - lr[m] * bli[m] + ri[m] * brr[m] - rr[m] * bri[m];
        const float cr = lr[m] * plr[m] + li[m] * pli[m] + rr[m] * prr[m] + ri[m] * pri[m];
        const float ci = li[m] * plr[m] - lr[m] * pli[m] + ri[m] * prr[m] - rr[m] * pri[m];
        const float kt = invSqrt(tr * tr + ti * ti + 1e-36f), kc = invSqrt(cr * cr + ci * ci + 1e-36f);
        const float ar = tr * kt, ai = ti * kt, br = cr * kc, bi = ci * kc;
        const float xr = ar * br + ai * bi, xi = ai * br - ar * bi, q = xr * xr + xi * xi;
        const float k = invSqrt(q + 1e-30f), ok = q > 0.5f ? 1.f : 0.f;
        sr[m] = ok * xr * k + (1.f - ok);
        si[m] = ok * xi * k;
      }
      // Along frequency: a bin's delay within the frame grows with the stretch. Past twice, that throws the
      // energy of noise and tails out of the window; the hits are kept whole by their anchors instead.
      const double stretch = double(hopOut) / double(std::max<int64_t>(1, hopSrc));
      const float extra = float(std::min(stretch, slopeLimit)) - 1.f;
      float *__restrict fr = slopeR.p, *__restrict fi = slopeI.p;
      for (int m = 0; m + 1 < bins; ++m) {
        const float dr = lr[m + 1] * lr[m] + li[m + 1] * li[m] + rr[m + 1] * rr[m] + ri[m + 1] * ri[m];
        const float di = li[m + 1] * lr[m] - lr[m + 1] * li[m] + ri[m + 1] * rr[m] - rr[m + 1] * ri[m];
        turnOf(angleOf(di, dr) * extra, fr[m], fi[m]);
      }
    }
    // Phase gradient heap integration: the loudest known bin hands its phase to its neighbours.
    const float floor = 1e-12f * top + 1e-30f;
    int left = 0;
    queue.clear();
    done[0] = done[bins - 1] = 1;   // these two are real and stay so
    for (int m = 1; m + 1 < bins; ++m) {
      const bool in = power[m] > floor;
      done[m] = !in;
      if (!in) continue;
      ++left;
      queue.push(m, std::max(powerPrev[m], floor));
    }
    float *zR = rotR.p, *zI = rotI.p;
    while (left > 0) {
      const int node = queue.pop();
      if (node < 0) break;
      if (node < bins) {   // from the frame before
        if (done[node]) continue;
        const float a = zR[node], b = zI[node];
        zR[node] = a * stepR[node] - b * stepI[node];
        zI[node] = a * stepI[node] + b * stepR[node];
        done[node] = 1;
        --left;
        queue.push(bins + node, power[node]);
        continue;
      }
      const int m = node - bins;
      const float a = zR[m], b = zI[m];
      if (!done[m + 1]) {
        zR[m + 1] = a * slopeR[m] - b * slopeI[m];
        zI[m + 1] = a * slopeI[m] + b * slopeR[m];
        done[m + 1] = 1;
        --left;
        queue.push(bins + m + 1, power[m + 1]);
      }
      if (!done[m - 1]) {
        zR[m - 1] = a * slopeR[m - 1] + b * slopeI[m - 1];
        zI[m - 1] = b * slopeR[m - 1] - a * slopeI[m - 1];
        done[m - 1] = 1;
        --left;
        queue.push(bins + m - 1, power[m - 1]);
      }
    }
    for (int m = 0; m < bins; ++m) {   // keep them on the circle
      const float k = 1.5f - 0.5f * (zR[m] * zR[m] + zI[m] * zI[m]);
      zR[m] *= k;
      zI[m] *= k;
    }
  }
  // A hit's own bins start again with the source's phases: its attack comes out as it went in.
  if (now.zone >= 0 && last.zone != now.zone) {
    markFresh(now.zone);
    for (int m = 1; m + 1 < bins; ++m)
      if (fresh[m]) { rotR[m] = 1.f; rotI[m] = 0.f; since[m] = now.out + hits[now.zone].size; }
  }
}

// How far each bin is turned towards the lap's start in frame f, into turnNow. A partial's bins turn together.
void Stretcher::turnRotation(int64_t f, int64_t from, int64_t to) {
  const int64_t o = list[f].out;
  const float late = float(std::min(1.0, std::max(0.0, 1.0 - double(to - o) / double(std::min<int64_t>(2 * V, std::max<int64_t>(1, to - from))))));
  int start = 0;
  const int near = std::max(1, M / std::max(1, int(list[f].size)));
  int peak = -1;
  const auto fill = [&](int end, int p) {
    const double s = double(std::max(from, since[p]));
    const float w = o >= to ? 1.f : float(std::min(1.0, std::max(0.0, (double(o) - s) / std::max(1.0, double(to) - s))));
    for (int m = start; m < end; ++m) turnNow[m] = w * turn[p] + (o >= to ? 1.f : late * w) * wrapPi(turn[m] - turn[p]);
    start = end;
  };
  int low = 0;
  for (int m = 1; m + 1 < bins; ++m) {
    bool top = true;
    for (int d = 1; d <= near && top; ++d)
      top = (m - d < 0 || power[m] > power[m - d]) && (m + d >= bins || power[m] >= power[m + d]);
    if (top) {
      if (peak >= 0) fill(low, peak);
      peak = m;
      low = m + 1;
    } else if (peak < 0 || power[m] < power[low < bins ? low : m]) low = m;
  }
  fill(bins, peak >= 0 ? peak : 0);
}

// Turns frame f's spectra and adds it to the output.
void Stretcher::render(int64_t f, bool turned) {
  const Frame &now = list[f];
  const float *zR = rotR.p, *zI = rotI.p;
  if (turned) {
    float *__restrict r = stepR.p, *__restrict i = stepI.p;
    for (int m = 0; m < bins; ++m) {
      float c, s;
      turnOf(turnNow[m], c, s);
      r[m] = rotR[m] * c - rotI[m] * s;
      i[m] = rotR[m] * s + rotI[m] * c;
    }
    r[0] = r[bins - 1] = 1.f;
    i[0] = i[bins - 1] = 0.f;
    zR = r;
    zI = i;
  }
  {
    const float *__restrict lr = cur.lr.p, *__restrict li = cur.li.p, *__restrict rr = cur.rr.p, *__restrict ri = cur.ri.p;
    const float *__restrict c = zR, *__restrict s = zI;
    float *__restrict a = zr.p, *__restrict b = zi.p;
    float *__restrict ae = a + M, *__restrict be = b + M;
    a[0] = lr[0];
    b[0] = rr[0];
    a[bins - 1] = lr[bins - 1];
    b[bins - 1] = rr[bins - 1];
    for (int m = 1; m + 1 < bins; ++m) {
      const float xr = lr[m] * c[m] - li[m] * s[m], xi = lr[m] * s[m] + li[m] * c[m];
      const float yr = rr[m] * c[m] - ri[m] * s[m], yi = rr[m] * s[m] + ri[m] * c[m];
      a[m] = xr - yi;
      b[m] = xi + yr;
      ae[-m] = xr + yi;
      be[-m] = yr - xi;
    }
  }
  fft.run(zi.p, zr.p);
  makeWindow(now.size);
  const int half = now.size / 2;
  const float g = float(now.size) / (2.f * float(M));
  const int64_t c = (now.out + outStart) % outFrames;
  int64_t i = c;
  for (int j = 0; j < half; ++j) {
    const float w = win[j] * g;
    out[2 * i] += zr[j] * w;
    out[2 * i + 1] += zi[j] * w;
    if (++i >= outFrames) i = 0;
  }
  i = c;
  for (int j = 1; j < half; ++j) {
    if (--i < 0) i = outFrames - 1;
    const float w = win[j] * g;
    out[2 * i] += zr[M - j] * w;
    out[2 * i + 1] += zi[M - j] * w;
  }
}

bool Stretcher::solve() {
  // The last seconds are solved twice: once to learn where the phases end, once turning them, little by
  // little, so that they end where the lap started. That is a detune of a small fraction of a hertz.
  const int64_t settle = std::min<int64_t>(outFrames, 4 * 44100);
  int64_t to = frameCount;   // from here on the phases must be the start's
  if (hitCount && tune.hits == LoopStretchTuning::Anchored) while (to > 1 && list[to - 1].zone == 0 && list[to - 1].out > outFrames / 2) --to;
  int64_t mark = 0;
  while (mark < frameCount && list[mark].out < outFrames - settle) ++mark;
  if (mark >= to) mark = std::max<int64_t>(0, to - 1);
  if (!tune.close) mark = frameCount;
  const double steps = double(frameCount) + 0.7 * double(tune.close ? to - mark : 0);
  double step = 0;

  for (int m = 0; m < bins; ++m) { rotR[m] = 1.f; rotI[m] = 0.f; since[m] = 0; }
  makeWindow(list[0].size);
  double energy = 0;
  analyse(list[0].src, list[0].size, cur, &energy);
  sumPower(cur, power);
  list[0].energy = float(energy);
  int64_t f = 0;
  const auto tick = [&] { step += 1; report(0.08 + 0.9 * step / steps); };
  for (;; ++f) {
    if (stopped()) return false;
    if (f) { if (f >= frameCount) break; advance(f); }
    if (f == mark) break;
    render(f, false);
    tick();
  }
  if (!tune.close) return true;
  // Look ahead.
  std::memcpy(savedR.p, rotR.p, sizeof(float) * size_t(bins));
  std::memcpy(savedI.p, rotI.p, sizeof(float) * size_t(bins));
  for (int64_t j = mark + 1; j <= to; ++j) {
    if (stopped()) return false;
    advance(j);
    step -= 0.3;
    tick();
  }
  for (int m = 0; m < bins; ++m) turn[m] = -angleOf(rotI[m], rotR[m]);
  // Again from the mark, turning.
  std::memcpy(rotR.p, savedR.p, sizeof(float) * size_t(bins));
  std::memcpy(rotI.p, savedI.p, sizeof(float) * size_t(bins));
  makeWindow(list[mark].size);
  analyse(list[mark].src, list[mark].size, cur, nullptr);
  sumPower(cur, power);
  const int64_t from = list[mark].out, end = list[to].out;
  for (f = mark; f < frameCount; ++f) {
    if (stopped()) return false;
    if (f > mark) advance(f);
    turnRotation(f, from, end);
    render(f, true);
    tick();
  }
  return true;
}

// Sums over the frames' windows for a block of output (from the lap's start), so nothing of the
// output's length has to be kept. gains: also the frames' level corrections, weighted by the windows.
void Stretcher::windowSums(int64_t from, int count, float *sum, float *gains, int64_t &first) const {
  std::memset(sum, 0, sizeof(float) * size_t(count));
  if (gains) std::memset(gains, 0, sizeof(float) * size_t(count));
  const auto add = [&](const Frame &f, int64_t centre) {
    const int half = f.size / 2;
    const int64_t lo = std::max<int64_t>(from, centre - half + 1), hi = std::min<int64_t>(from + count, centre + half);
    const float k = 1.f / float(half);
    for (int64_t i = lo; i < hi; ++i) {
      const float w = hannAt(float(std::llabs(i - centre)) * k), w2 = w * w;
      sum[i - from] += w2;
      if (gains) gains[i - from] += w2 * f.gain;
    }
  };
  while (first < frameCount && list[first].out + V / 2 < from) ++first;
  for (int64_t f = first; f < frameCount && list[f].out - V / 2 < from + count; ++f) add(list[f], list[f].out);
  // windows reaching over the seam, as many laps as they are long
  for (int64_t lap = 1; lap * outFrames - V / 2 <= outFrames; ++lap) {
    for (int64_t f = 0; f < frameCount && list[f].out + lap * outFrames - V / 2 < from + count; ++f) add(list[f], list[f].out + lap * outFrames);
    for (int64_t f = frameCount - 1; f >= 0 && list[f].out - lap * outFrames + V / 2 > from; --f) add(list[f], list[f].out - lap * outFrames);
  }
}

// Divides by the sum of the windows, then gives every moment the energy the source has there: phases
// that do not quite agree between frames cost level, mostly in noise and in the tails of hits.
bool Stretcher::finish() {
  constexpr int kBlock = 1024;
  float sum[kBlock], gains[kBlock];
  int64_t first = 0;
  for (int64_t b = 0; b < outFrames; b += kBlock) {
    if (stopped()) return false;
    const int count = int(std::min<int64_t>(kBlock, outFrames - b));
    windowSums(b, count, sum, nullptr, first);
    for (int j = 0; j < count; ++j) {
      const int64_t i = (b + j + outStart) % outFrames;
      const float k = 1.f / std::max(sum[j], 1e-3f);
      out[2 * i] *= k;
      out[2 * i + 1] *= k;
    }
  }
  double mean = 0;
  for (int64_t f = 0; f < frameCount; ++f) {
    if (stopped()) return false;
    Frame &now = list[f];
    now.gain = 1.f;
    if (now.zone >= 0) {
      int64_t d = std::llabs(now.out - hits[now.zone].out);
      d = std::min(d, outFrames - d);
      if (d <= hits[now.zone].size / 4) { mean += 1; continue; }   // an attack is already as it was
    }
    makeWindow(now.size);
    const int half = now.size / 2;
    double e = 0;
    int64_t i = (now.out + outStart - half + 1) % outFrames;
    if (i < 0) i += outFrames * (1 + (-i) / outFrames);
    for (int j = 1 - half; j < half; ++j) {
      const float w = win[j < 0 ? -j : j], l = out[2 * (i % outFrames)] * w, r = out[2 * (i % outFrames) + 1] * w;
      e += double(l * l + r * r);
      ++i;
    }
    e /= 0.375 * now.size;
    if (e > 1e-12 && now.energy > 1e-12) now.gain = float(std::min(1.5, std::max(0.6, std::sqrt(now.energy / e))));
    mean += now.gain;
  }
  if (info) info->gain = float(mean / double(frameCount));
  first = 0;
  for (int64_t b = 0; b < outFrames; b += kBlock) {
    if (stopped()) return false;
    const int count = int(std::min<int64_t>(kBlock, outFrames - b));
    windowSums(b, count, sum, gains, first);
    for (int j = 0; j < count; ++j) {
      const int64_t i = (b + j + outStart) % outFrames;
      const float k = gains[j] / std::max(sum[j], 1e-3f) / inScale;
      out[2 * i] *= k;
      out[2 * i + 1] *= k;
    }
  }
  return true;
}

bool Stretcher::run() {
  report(0);
  if (stopped()) return false;
  if (outFrames <= 0) return true;
  std::memset(out, 0, sizeof(float) * 2 * size_t(outFrames));
  if (frames <= 0) return true;
  float peak = 0;
  for (int64_t i = 0; i < 2 * frames; ++i) { const float a = std::fabs(in[i]); if (a > peak) peak = a; }
  if (!(peak > 1e-9f)) { report(1); return true; }
  if (frames == outFrames) {
    std::memcpy(out, in, sizeof(float) * 2 * size_t(frames));
    report(1);
    return true;
  }
  inScale = 1.f / peak;
  if (!hann.make(kTable + 2, bytes)) return false;
  ratio = double(outFrames) / double(frames);
  for (int i = 0; i <= kTable; ++i) hann[i] = float(0.5 + 0.5 * std::cos(kPi * i / kTable));
  hann[kTable] = hann[kTable + 1] = 0.f;
  if (tune.window) V = tune.window;
  else if (!chooseWindow()) return false;
  V = int(std::min<int64_t>(V, std::max<int64_t>(512, std::min(frames, outFrames)))) & ~7;
  overlap = tune.overlap ? tune.overlap : 8;
  // A delay in the frame grows with the slope: the transform must hold it without folding back into the window.
  slopeLimit = tune.hits == LoopStretchTuning::Anchored ? 2.0 : 8.0;
  const double need = V * std::max(1.0, 0.5 * (std::min(ratio, slopeLimit) + 1.0));
  M = 1024;
  while (M < need) M *= 2;
  M = std::max(M, 2048);
  bins = M / 2 + 1;
  const int scratch = std::max(bins, 8192);
  if (!fft.init(M, bytes) || !zr.make(M + 1, bytes) || !zi.make(M + 1, bytes) || !win.make(V + 4096, bytes)) return false;
  if (!cur.make(bins, bytes) || !prev.make(bins, bytes) || !back.make(bins, bytes)) return false;
  if (!power.make(bins, bytes) || !powerPrev.make(bins, bytes) || !rotR.make(bins, bytes) || !rotI.make(bins, bytes)) return false;
  if (!stepR.make(bins, bytes) || !stepI.make(bins, bytes) || !slopeR.make(bins, bytes) || !slopeI.make(bins, bytes)) return false;
  if (!done.make(bins, bytes) || !fresh.make(bins, bytes) || !queue.next.make(2 * bins, bytes)) return false;
  if (!savedR.make(bins, bytes) || !savedI.make(bins, bytes) || !turn.make(bins, bytes) || !turnNow.make(scratch, bytes) || !since.make(bins, bytes)) return false;

  if (tune.hits != LoopStretchTuning::Off && !findHits()) return false;
  if (stopped() || !planHits() || !planFrames()) return false;
  if (info) { info->start = srcStart; info->workBytes = bytes; info->window = V; }
  if (!solve() || !finish()) return false;
  report(1);
  return true;
}

} // namespace

bool stretchLoopTuned(const float *in, int64_t frames, float *out, int64_t outFrames, const LoopStretchTuning &tuning,
                      LoopStretchInfo *info, const std::atomic<bool> *cancel, std::atomic<float> *progress) {
  FlushDenormals flush;
  Stretcher *s = new (std::nothrow) Stretcher;
  if (!s) return false;
  s->in = in;
  s->out = out;
  s->frames = frames;
  s->outFrames = outFrames;
  s->tune = tuning;
  s->info = info;
  s->cancel = cancel;
  s->progress = progress;
  const bool ok = s->run();
  delete s;
  return ok;
}

bool stretchLoop(const float *in, int64_t frames, float *out, int64_t outFrames, const std::atomic<bool> *cancel,
                 std::atomic<float> *progress) {
  return stretchLoopTuned(in, frames, out, outFrames, LoopStretchTuning(), nullptr, cancel, progress);
}

} // namespace amalthea
