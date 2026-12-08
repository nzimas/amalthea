// BYTEME's generator: Relic Waves 1.1.1's smpgen_make_sample(), decoded from the app's Pixilang bytecode and checked
// bit for bit against it (docs/BYTEME-DECODE.md section 4; tools/byteme/refgen.py is the reference). Every float
// operation is float32 in the order the bytecode does it: this file is built with -ffp-contract=off (no fused
// multiply-add), and NaN / inf flow exactly as IEEE float32 does (they matter: escaped fractals, silent spectra).
// The kits are made here too, on a worker thread of their own, never the audio's.
#include "byteme.hpp"
#include <algorithm>
#include <atomic>
#include <cmath>
#include <condition_variable>
#include <cstring>
#include <deque>
#include <mutex>
#include <thread>
namespace amalthea {
namespace {
// (PIX_INT)float on arm64: truncation, NaN -> 0, saturation
inline int32_t f2i(float f) {
  if (f != f) return 0;
  if (f >= 2147483647.f) return 2147483647;
  if (f <= -2147483648.f) return INT32_MIN;
  return int32_t(f);
}
struct Rng {
  int32_t s;
  int rand15() { s = int32_t(uint32_t(s) * 1103515245u + 12345u); return (s >> 16) & 32767; }
  float rand() { const float a = float(rand15()) / 32768.f; const float b = (float(rand15()) / 32768.f) / 32768.f; return a + b; }
  float randExp() { const float r = rand(); return r * r; }
};
inline float interp(float a, float b, float t) { const float u = 1.f - t; const float x = a * u; const float y = b * t; return x + y; }
// sin and cos of a float32, correctly rounded to float32 (as the reference's and, near enough always, the app's libm)
inline float fsin(float x) { return std::isfinite(x) ? float(std::sin(double(x))) : NAN; }
inline float fcos(float x) { return std::isfinite(x) ? float(std::cos(double(x))) : NAN; }
// op_cn reductions: from element 0, C comparisons (a NaN is passed over unless it is element 0)
float cMaxAbs(const float *x, int n) { float m = std::fabs(x[0]); for (int i = 1; i < n; ++i) { const float a = std::fabs(x[i]); if (a > m) m = a; } return m; }
float cMin(const float *x, int n) { float m = x[0]; for (int i = 1; i < n; ++i) if (x[i] < m) m = x[i]; return m; }
float cMax(const float *x, int n) { float m = x[0]; for (int i = 1; i < n; ++i) if (x[i] > m) m = x[i]; return m; }
void mul(float *x, int n, float k) { for (int i = 0; i < n; ++i) x[i] = x[i] * k; }
// Pixilang's fft(inverse, im, re, size): lib_dsp do_fft<float>
void fft(bool inverse, float *im, float *re, int n) {
  const float isign = inverse ? 1.f : -1.f;
  int j = n / 2;
  for (int i = 1; i < n - 1; ++i) {
    if (i < j) { std::swap(re[i], re[j]); std::swap(im[i], im[j]); }
    int k = n / 2;
    while (k <= j) { j -= k; k >>= 1; }
    j += k;
  }
  for (int mmax = 1, istep; mmax < n; mmax = istep) {
    istep = mmax << 1;
    const float theta = float(double(isign) * 3.141592653589793 / double(mmax));
    float wtemp = float(std::sin(.5 * double(theta)));
    const float wpr = float(-2.0 * double(wtemp) * double(wtemp)), wpi = fsin(theta);
    float wr = 1, wi = 0;
    for (int m = 0; m < mmax; ++m) {
      for (int i = m; i < n; i += istep) {
        const int jj = i + mmax;
        const float a = wr * re[jj], b = wi * im[jj], tr = a - b;
        const float c = wr * im[jj], d = wi * re[jj], ti = c + d;
        re[jj] = re[i] - tr; im[jj] = im[i] - ti; re[i] += tr; im[i] += ti;
      }
      wtemp = wr;
      const float e = wtemp * wpr, f = wi * wpi; wr += e - f;
      const float g = wtemp * wpi, h = wi * wpr; wi += g + h;
    }
  }
  if (inverse) { const float k = 1.f / float(n); for (int i = 0; i < n; ++i) { re[i] *= k; im[i] = -im[i] * k; } }
}
} // namespace

uint32_t bytePadCode(const BytePatch &p, int pad) { return (p.locked >> pad & 1) ? p.lockCode[size_t(pad)] : p.code; }

void byteGenerate(ByteSound &out, uint32_t code, int algSetting, int pad) {
  Rng r{int32_t(code + uint32_t(pad) * 343u)};
  int alg = algSetting;
  if (alg == 3) { alg = r.rand15() % 3; if (alg == 0) alg = r.rand15() % 3; }
  float q = r.rand(); q = q * q;
  const int rate = f2i(interp(8000.f, 32000.f, q));
  int N = f2i(interp(1024.f, 65536.f, q));
  if (alg == 1) { int p = 1; while (p < N) p <<= 1; N = p; }
  int loopType = 2, loopStart = 0, loopLen = N;
  float xfade = 0;
  if (alg == 1) loopType = 1;
  else if (r.rand() < .125f) { loopType = 1; xfade = .2f; }
  std::vector<float> xs(size_t(N), 0.f);float *x = xs.data();

  if (alg <= 1) {   // ---- fractal: z <- z^2 + c along a sweep of the real axis
    for (;;) {
      float c0 = -2.f + (r.rand() * .5f) / 4.f;
      if (r.rand() < .2f) c0 = -2.f;
      float c1 = c0 + r.rand() * .5f;
      if (r.rand() < .2f) c1 = c0 + (r.rand() * .5f) / 256.f;
      const bool a = r.rand() < .2f;   // (always drawn: the && is eager)
      if (a && c0 > -2.f) { const float t = r.rand(); const float u = -2.f * (1.f - t), w = c0 * t; c1 = u + w; }
      const float span = c1 - c0;
      const int hi = span < .0625f ? 32 : 16;
      const int iters = r.rand15() % (hi - 6) + 6;
      const float step = span / float(N);
      float c = c0;
      for (int i = 0; i < N; ++i) {
        float z = 0;
        for (int k = 0; k < iters; ++k) { const float zz = z * z; z = zz + c; }
        x[i] = z;
        c = c + step;
      }
      if (x[0] == x[1] && x[0] == x[f2i(float(N) / 2.f)] && x[0] == x[N - 1]) continue;   // flat: drawn again
      break;
    }
  }
  if (alg == 2) {   // ---- FM: a carrier, its modulator, feedback, four gliding targets
    const float aMax = r.rand();
    float fTgt = r.randExp() * aMax;
    float amTgt = r.rand();
    const float mMax = r.rand() * 4.f;
    float mfTgt = r.randExp() * mMax;
    const float miMax = r.rand() * 16.f;
    float miTgt = r.rand() * miMax;
    float f = r.randExp() * aMax;
    float amp = r.rand();
    float mf = r.randExp() * mMax;
    float mi = r.rand() * miMax;
    const float k = r.randExp() * .01f, k1 = 1.f - k;
    int cnt1 = 0, cnt2 = 0;
    float ph = 0, mph = 0, fb = 0, prev = 0;
    if (r.rand() < .3f) { fb = r.rand(); fb = fb * fb; fb = fb * 4.f; }
    for (int i = 0; i < N; ++i) {
      const float m = fsin(mph) * mi;
      const float s = fsin((ph + m) + prev) * amp;
      x[i] = s;
      prev = s * fb;
      ph = ph + f; mph = mph + mf;
      if (--cnt1 < 0) { cnt1 = f2i(r.randExp() * float(N)); fTgt = r.randExp() * aMax; amTgt = r.rand(); }
      if (--cnt2 < 0) { cnt2 = f2i(r.randExp() * float(N)); mfTgt = r.randExp() * mMax; miTgt = r.rand() * miMax; }
      { const float a1 = f * k1, b1 = fTgt * k; f = a1 + b1; }
      { const float a1 = amp * k1, b1 = amTgt * k; amp = a1 + b1; }
      { const float a1 = mf * k1, b1 = mfTgt * k; mf = a1 + b1; }
      { const float a1 = mi * k1, b1 = miTgt * k; mi = a1 + b1; }
    }
  }
  if (alg == 1) {   // ---- spectrum: the fractal curve as a magnitude spectrum, inverse-transformed
    std::vector<float> fiv(size_t(N), 0.f), frv(size_t(N), 0.f);float *fi = fiv.data(), *fr = frv.data();
    const float m = cMaxAbs(x, N);
    if (m < 1.f) mul(x, N, 1.f / m);
    const float mn = cMin(x, N), mx = cMax(x, N);
    if (mn < 0 && mx > 0) {
      if (-mn > mx) mul(x, N, -1.f);
      for (int i = 0; i < N; ++i) if (x[i] < 0) x[i] = 0;
    }
    for (int i = 0; i < N; ++i) x[i] = x[i] * x[i];
    int sq = 1 + r.rand15() % 5;
    while (sq--) for (int i = 0; i < N; ++i) x[i] = x[i] * x[i];
    const int h = N / 2;
    if (r.rand15() & 1) {
      for (int i = 0; i < h; ++i) {
        const float mag = x[i << 1];
        const float phs = (r.rand() * 3.1415927f) * 2.f;
        const float a = mag * r.rand();
        fi[i] = fsin(phs) * a; fr[i] = fcos(phs) * a;
      }
    } else {
      const float p1 = r.rand() * 8.f, p2 = r.rand() * 8.f;
      for (int i = 0; i < h; ++i) {
        const float mag = x[i << 1];
        const float u = mag * p1, w = float(i) * p2, phs = u + w;
        const float a = mag * r.rand();
        fi[i] = fsin(phs) * a; fr[i] = fcos(phs) * a;
      }
    }
    const int t3 = h / 3;
    for (int i = 0; i < t3; ++i) { const float g = float(i) / float(t3); const int jj = h - 1 - i; fi[jj] = fi[jj] * g; fr[jj] = fr[jj] * g; }
    for (int i = 0; i < N / 2 - 1; ++i) { fi[N - 1 - i] = -fi[i + 1]; fr[N - 1 - i] = -fr[i + 1]; }
    fi[0] = fi[1] = fi[2] = 0; fr[0] = fr[1] = fr[2] = 0;
    fft(true, fi, fr, N);
    std::memcpy(x, fr, sizeof(float) * size_t(N));
  }
  // ---- the post effects
  const bool fx = alg == 0 ? true : r.rand() < .5f;
  if (fx) {
    for (int div : {128, 4}) {   // the two recursive combs
      if (r.rand() < .2f) {
        const int d = r.rand15() % (N / div) + 1;
        const float g = .5f + (float(r.rand15()) / 32768.f) * .45f;
        for (int i = 0; i < N; ++i) { const float pv = i >= d ? x[i - d] : 0.f; x[i] = (x[i] - pv) * g; }
        if (loopType == 1 && xfade < .2f) xfade = .2f;
      }
    }
    if (r.rand() < .2f) {   // [FM]
      const float w = (float(r.rand15()) / 32768.f) * q;
      const float depth = 4.f + r.rand() * 16.f;
      const float amt = .2f + r.rand() * .4f;
      for (int i = 0; i < N; ++i) { const float v = x[i]; const float a = float(i) * w, b = v * depth; x[i] = v + fcos(a + b) * amt; }
      if (loopType == 1 && xfade < .1f) xfade = .1f;
    }
    if (r.rand() < .2f) {   // [AM]
      const float p0 = ((float(r.rand15()) / 32768.f) * 3.1415927f) * 4.f;
      const float w = (float(r.rand15()) / 32768.f) * 4.f;
      for (int i = 0; i < N; ++i) { const float v = x[i]; const float s = fsin(p0 + float(i) * w); x[i] = (v + v * s) * .5f; }
      if (loopType == 1 && xfade < .1f) xfade = .1f;
    }
    int nd = f2i(float(r.rand15() * 3) / 32768.f - .5f);   // D: a reversed, decimated copy added, 0 .. 2 times
    if (nd > 0) {
      std::vector<float> src(static_cast<size_t>(N));
      while (nd--) {
        std::memcpy(src.data(), x, sizeof(float) * size_t(N));
        const int h = N / 2;
        for (int i = 0; i < h; ++i) x[i] = x[i] + src[size_t(N - 1 - 2 * i)] * .2f;
        for (int i = h; i < N; ++i) x[i] = x[i] + src[size_t(2 * (i - h))] * .2f;
      }
    }
  }
  {   // h: differentiated two or three times
    const bool a = r.rand() < .16666667f;
    if (a && alg != 1) {
      auto diff = [&] { for (int i = N - 1; i >= 1; --i) x[i] = x[i] - x[i - 1]; x[0] = x[1]; };
      diff(); diff();
      if (r.rand() < .2f) diff();
    }
  }
  { const float m = cMaxAbs(x, N); if (m > 1.f || m < .6f) mul(x, N, 1.f / m); }
  if (xfade != 0) {   // the crossfade loop
    const int L = f2i(float(N) * xfade), s2 = N - L;
    for (int i = 0; i < L; ++i) { const float t = float(i) / float(L), t1 = 1.f - t; const float a = x[i] * t, b = x[s2 + i] * t1; x[i] = a + b; }
    loopLen = s2; loopType = 1;
  }
  if (loopType == 2) {   // ping-pong: the quietest steps near both ends
    int ls = loopStart, le = ls + loopLen;
    int lim = N - f2i(float(N) * .01f);
    float best = 99999;
    for (int i = N - 1; i > lim; --i) { const float d = std::fabs(x[i] - x[i - 1]); if (d < best) { best = d; le = i + 1; } }
    lim = ls + f2i(float(N) * .01f);
    best = 99999;
    for (int i = ls; i < lim; ++i) { const float d = std::fabs(x[i] - x[i + 1]); if (d < best) { best = d; ls = i; } }
    loopStart = ls; loopLen = le - ls;
  }
  out.pcm.resize(size_t(N));
  for (int i = 0; i < N; ++i) { const int v = f2i(x[i] * 32767.f); out.pcm[size_t(i)] = int16_t(std::clamp(v, -32768, 32767)); }
  out.rate = rate; out.loopType = loopType; out.loopStart = loopStart; out.loopLen = std::max(1, loopLen); out.alg = alg;
  out.seedCode = code; out.algSetting = algSetting;
}

void byteThumbs(const ByteKit &k, ByteThumbs &t) {
  for (int p = 0; p < BytePads; ++p) {
    auto &row = t.peak[size_t(p)];row.fill(0);t.alg[size_t(p)] = -1;
    const auto &s = k.pad[size_t(p)];
    if (!s || s->pcm.empty()) continue;
    t.alg[size_t(p)] = int8_t(s->alg);
    const size_t n = s->pcm.size();
    for (int b = 0; b < ByteThumb; ++b) {
      const size_t a = n * size_t(b) / ByteThumb, e = std::max(a + 1, n * size_t(b + 1) / ByteThumb);
      int m = 0;for (size_t i = a; i < e && i < n; i += 4) m = std::max(m, std::abs(int(s->pcm[i])));
      row[size_t(b)] = uint8_t(m >> 7);
    }
  }
  ++t.serial;
}

// ---- the worker: one request per row (the newest), made one after another
struct ByteKitWorker::Impl {
  struct Want { uint32_t code[BytePads];int alg; };
  std::mutex mu;std::condition_variable cv;bool quit = false;
  std::array<bool, 8> asked{};std::array<Want, 8> want{};
  std::array<std::shared_ptr<const ByteKit>, 8> ready{};std::array<Want, 8> readyWant{};std::array<bool, 8> has{};
  std::atomic<int> working{0};
  std::thread thread;
  static bool same(const Want &a, const Want &b) { if (a.alg != b.alg) return false; for (int i = 0; i < BytePads; ++i) if (a.code[i] != b.code[i]) return false; return true; }
  void run() {
    std::unique_lock<std::mutex> lock(mu);
    while (!quit) {
      int row = -1;for (int k = 0; k < 8; ++k) if (asked[size_t(k)]) { row = k; break; }
      if (row < 0) { cv.wait(lock); continue; }
      asked[size_t(row)] = false;const Want w = want[size_t(row)];
      std::shared_ptr<const ByteKit> base = has[size_t(row)] ? ready[size_t(row)] : nullptr;
      ++working;lock.unlock();
      auto kit = std::make_shared<ByteKit>();
      for (int p = 0; p < BytePads; ++p) {
        if (base && base->pad[size_t(p)] && base->pad[size_t(p)]->seedCode == w.code[p] && base->pad[size_t(p)]->algSetting == w.alg) { kit->pad[size_t(p)] = base->pad[size_t(p)]; continue; }
        auto s = std::make_shared<ByteSound>();byteGenerate(*s, w.code[p], w.alg, p);kit->pad[size_t(p)] = s;
      }
      lock.lock();--working;
      ready[size_t(row)] = kit; readyWant[size_t(row)] = w; has[size_t(row)] = true;
    }
  }
};
ByteKitWorker::ByteKitWorker() : impl(std::make_unique<Impl>()) { impl->thread = std::thread([this] { impl->run(); }); }
ByteKitWorker::~ByteKitWorker() { { std::lock_guard<std::mutex> l(impl->mu); impl->quit = true; } impl->cv.notify_all(); impl->thread.join(); }
bool ByteKitWorker::busy() const { std::lock_guard<std::mutex> l(impl->mu); if (impl->working) return true; for (bool a : impl->asked) if (a) return true; return false; }
std::shared_ptr<const ByteKit> ByteKitWorker::kit(int row, const BytePatch &p) {
  auto &m = *impl;row = std::clamp(row, 0, 7);
  Impl::Want w{};w.alg = std::clamp(int(p.v[YpAlg]), 0, ByteAlgs - 1);
  for (int i = 0; i < BytePads; ++i) w.code[i] = bytePadCode(p, i);
  std::lock_guard<std::mutex> l(m.mu);
  const auto k = size_t(row);
  if (m.has[k] && Impl::same(m.readyWant[k], w)) return m.ready[k];
  if (!m.asked[k] || !Impl::same(m.want[k], w)) { m.want[k] = w; m.asked[k] = true; m.cv.notify_one(); }
  return m.has[k] ? m.ready[k] : nullptr;   // (the last one meanwhile)
}
} // namespace amalthea
