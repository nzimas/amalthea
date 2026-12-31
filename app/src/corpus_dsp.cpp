#include "corpus_dsp.hpp"
#include "attic_fft.hpp"
#include <algorithm>
#include <cmath>
#include <functional>
#include <numeric>
namespace amalthea::corpus {
namespace {
constexpr float Pi = 3.14159265358979f;
float db(float power) { return 10 * std::log10(std::max(power, 1e-12f)); }
float cents(float a, float b) { return 1200 * std::log2(a / b); }
template <int N> const attic::RealFft<N> &fft() {
  static const attic::RealFft<N> *f = [] { auto *x = new attic::RealFft<N>; x->init(); return x; }();
  return *f;
}
template <int N> const std::vector<float> &hann() {
  static const std::vector<float> w = [] { std::vector<float> v(N); for (int i = 0; i < N; ++i) v[size_t(i)] = .5f - .5f * std::cos(2 * Pi * float(i) / N); return v; }();
  return w;
}
float at(const std::vector<float> &x, long i) { return i >= 0 && size_t(i) < x.size() ? x[size_t(i)] : 0.f; }

// Magnitudes of every frame (hop N / 4, the first centred on sample 0).
template <int N> std::vector<std::vector<float>> magnitudes(const std::vector<float> &x) {
  const int hop = N / 4;
  std::vector<std::vector<float>> out(x.size() / hop + 1, std::vector<float>(N / 2 + 1));
  std::vector<float> in(N), X(N + 2), z(N);
  for (size_t f = 0; f < out.size(); ++f) {
    for (int i = 0; i < N; ++i) in[size_t(i)] = at(x, long(f) * hop + i - N / 2) * hann<N>()[size_t(i)];
    fft<N>().forward(in.data(), X.data(), z.data());
    for (int k = 0; k <= N / 2; ++k) out[f][size_t(k)] = std::hypot(X[size_t(2 * k)], X[size_t(2 * k + 1)]);
  }
  return out;
}
// Every bin of every frame scaled by gain(frame, bin), the phases left alone.
template <int N> std::vector<float> weigh(const std::vector<float> &x, const std::function<float(size_t, int)> &gain) {
  const int hop = N / 4;
  std::vector<float> out(x.size(), 0.f), in(N), X(N + 2), z(N);
  const size_t frames = x.size() / hop + 1;
  for (size_t f = 0; f < frames; ++f) {
    const long from = long(f) * hop - N / 2;
    for (int i = 0; i < N; ++i) in[size_t(i)] = at(x, from + i) * hann<N>()[size_t(i)];
    fft<N>().forward(in.data(), X.data(), z.data());
    for (int k = 0; k <= N / 2; ++k) { const float g = gain(f, k); X[size_t(2 * k)] *= g; X[size_t(2 * k + 1)] *= g; }
    fft<N>().inverse(X.data(), in.data(), z.data());
    for (int i = 0; i < N; ++i) if (from + i >= 0 && size_t(from + i) < out.size()) out[size_t(from + i)] += in[size_t(i)] * hann<N>()[size_t(i)] / 1.5f;
  }
  return out;
}
template <int N> Stereo weigh(const Stereo &x, const std::function<float(size_t, int)> &gain) { return {weigh<N>(x.l, gain), weigh<N>(x.r, gain)}; }

float median(std::vector<float> &v) { auto m = v.begin() + long(v.size() / 2); std::nth_element(v.begin(), m, v.end()); return *m; }
// How much of each bin is steady sound (1) and how much is attack or noise (0): medians along time and along frequency.
std::vector<std::vector<float>> steadiness(const std::vector<float> &x) {
  const auto M = magnitudes<2048>(x);
  const int F = int(M.size()), K = 1025;
  std::vector<std::vector<float>> out(M.size(), std::vector<float>(size_t(K)));
  std::vector<float> t, k;
  for (int f = 0; f < F; ++f) for (int b = 0; b < K; ++b) {
    t.clear(); k.clear();
    for (int i = std::max(0, f - 8); i <= std::min(F - 1, f + 8); ++i) t.push_back(M[size_t(i)][size_t(b)]);
    for (int i = std::max(0, b - 12); i <= std::min(K - 1, b + 12); ++i) k.push_back(M[size_t(f)][size_t(i)]);
    const float h = median(t), p = median(k);
    out[size_t(f)][size_t(b)] = h * h / (h * h + 2 * p * p + 1e-12f);
  }
  return out;
}

Stereo cut(const Stereo &x, long from, long frames) {
  Stereo y; y.resize(size_t(std::max(0L, frames)));
  for (size_t i = 0; i < y.size(); ++i) { y.l[i] = at(x.l, from + long(i)); y.r[i] = at(x.r, from + long(i)); }
  return y;
}
void highpass(Stereo &x, float hz) {   // two poles
  const float w = std::tan(Pi * std::min(hz, 18000.f) / Rate), q = 1.4142f, n = 1 / (1 + q * w + w * w);
  for (auto *v : {&x.l, &x.r}) {
    float x1 = 0, x2 = 0, y1 = 0, y2 = 0;
    for (auto &s : *v) { const float y = n * (s - 2 * x1 + x2) - n * (2 * (w * w - 1) * y1 + (1 - q * w + w * w) * y2); x2 = x1; x1 = s; y2 = y1; y1 = y; s = y; }
  }
}
std::vector<float> envelope(const Stereo &x, float seconds) {   // RMS, centred
  const long n = long(x.size()), h = std::max(1L, long(seconds * Rate / 2));
  std::vector<double> sum(size_t(n + 1), 0);
  for (long i = 0; i < n; ++i) sum[size_t(i + 1)] = sum[size_t(i)] + .5 * (double(x.l[size_t(i)]) * x.l[size_t(i)] + double(x.r[size_t(i)]) * x.r[size_t(i)]);
  std::vector<float> e(static_cast<size_t>(n));
  for (long i = 0; i < n; ++i) { const long a = std::max(0L, i - h), b = std::min(n, i + h); e[size_t(i)] = float(std::sqrt(std::max(0., (sum[size_t(b)] - sum[size_t(a)]) / double(b - a)))); }
  return e;
}
// Its own rise and fall taken away (`amount`), so another envelope can be put on it without the two multiplying.
void flatten(Stereo &x, float seconds, float amount) {
  if (!x.size()) return;
  const auto e = envelope(x, seconds);
  const float top = *std::max_element(e.begin(), e.end());
  if (top < 1e-6f) return;
  for (size_t i = 0; i < x.size(); ++i) { const float g = std::pow(std::max(e[i], top * .06f), -amount) * std::pow(.1f, 1 - (1 - amount)); x.l[i] *= g; x.r[i] *= g; }
}
float rms(const Stereo &x, size_t from, size_t to) {
  double s = 0; to = std::min(to, x.size());
  for (size_t i = from; i < to; ++i) s += .5 * (double(x.l[i]) * x.l[i] + double(x.r[i]) * x.r[i]);
  return to > from ? float(std::sqrt(s / double(to - from))) : 0;
}
void scale(Stereo &x, float g) { for (auto &v : x.l) v *= g; for (auto &v : x.r) v *= g; }

// A stretch made endless: its end is laid over its beginning where the two agree best. The result is read round.
Stereo endless(const Stereo &x, float fadeSeconds, bool align) {
  const long n = long(x.size()), fade = std::min(n / 3, long(fadeSeconds * Rate));
  long best = n - fade;
  if (align) {
    double most = -1e30;
    const long earliest = std::max(n / 2, fade);
    auto agree = [&](long s, int step) {   // the stretch ending at s + fade against the beginning
      double ab = 0, aa = 1e-9, bb = 1e-9;
      for (long i = 0; i < fade; i += step) { const float a = x.l[size_t(i)] + x.r[size_t(i)], b = x.l[size_t(s + i)] + x.r[size_t(s + i)]; ab += a * b; aa += a * a; bb += b * b; }
      return ab / std::sqrt(aa * bb);
    };
    for (long s = earliest; s <= n - fade; s += 8) { const double c = agree(s, 8); if (c > most) { most = c; best = s; } }
    const long near = best; most = -1e30;
    for (long s = std::max(earliest, near - 8); s <= std::min(n - fade, near + 8); ++s) { const double c = agree(s, 2); if (c > most) { most = c; best = s; } }
  }
  Stereo y; y.resize(size_t(best));
  for (long i = 0; i < best; ++i) {
    float in = 1, out = 0;
    if (i < fade) {
      const float t = (float(i) + .5f) / float(fade);
      if (align) { in = .5f - .5f * std::cos(Pi * t); out = 1 - in; } else { in = std::sin(Pi * t / 2); out = std::cos(Pi * t / 2); }
    }
    y.l[size_t(i)] = in * x.l[size_t(i)] + (out > 0 ? out * at(x.l, best + i) : 0);
    y.r[size_t(i)] = in * x.r[size_t(i)] + (out > 0 ? out * at(x.r, best + i) : 0);
  }
  return y;
}
// Read at another speed, a windowed sinc; round: the end runs into the beginning.
float readAt(const std::vector<float> &x, double p, float speed, bool round) {
  const long n = long(x.size()), i0 = long(std::floor(p));
  const float cutoff = speed > 1 ? .96f / speed : .98f;
  const int half = speed > 1 ? std::min(32, int(12 * speed)) : 12;
  float sum = 0, norm = 0;
  for (int k = -half + 1; k <= half; ++k) {
    const float d = float(p - double(i0 + k)), u = d / float(half);
    if (std::fabs(u) >= 1) continue;
    const float a = Pi * d * cutoff, w = (std::fabs(a) < 1e-4f ? 1.f : std::sin(a) / a) * (.5f + .5f * std::cos(Pi * u));
    long j = i0 + k;
    if (round) { j %= n; if (j < 0) j += n; } else if (j < 0 || j >= n) { norm += w; continue; }
    sum += w * x[size_t(j)]; norm += w;
  }
  return norm != 0 ? sum / norm : 0;
}

struct Peak { float hz, amp; };
// The mean spectrum of a stretch (16384 points: 2.7 Hz a bin) and its peaks.
std::vector<float> spectrum(const std::vector<float> &x, size_t from, size_t frames) {
  constexpr int N = 16384;
  std::vector<float> P(N / 2 + 1, 0.f), in(N), X(N + 2), z(N);
  const int len = int(std::min<size_t>(N, std::max<size_t>(frames, 2048)));
  int count = 0;
  for (size_t s = from;; s += size_t(len / 4)) {
    for (int i = 0; i < N; ++i) in[size_t(i)] = i < len ? at(x, long(s) + i) * (.5f - .5f * std::cos(2 * Pi * float(i) / float(len))) : 0;
    fft<N>().forward(in.data(), X.data(), z.data());
    for (int k = 0; k <= N / 2; ++k) P[size_t(k)] += X[size_t(2 * k)] * X[size_t(2 * k)] + X[size_t(2 * k + 1)] * X[size_t(2 * k + 1)];
    ++count;
    if (s + size_t(len) + size_t(len / 4) > from + frames) break;
  }
  const float n = 1.f / (float(count) * float(len) * float(len) * .0625f);
  for (auto &v : P) v *= n;
  return P;
}
std::vector<Peak> peaksOf(const std::vector<float> &P, float low, float high, float above) {
  const float bin = float(Rate) / 16384;
  std::vector<Peak> out;
  std::vector<float> near;
  for (int k = std::max(3, int(low / bin)); k < std::min(int(P.size()) - 3, int(high / bin)); ++k) {
    const float p = P[size_t(k)];
    if (p <= P[size_t(k - 1)] || p < P[size_t(k + 1)] || p <= P[size_t(k - 2)] || p < P[size_t(k + 2)]) continue;
    const int w = std::max(12, k / 12);
    near.clear();
    for (int j = std::max(1, k - w); j <= std::min(int(P.size()) - 1, k + w); j += std::max(1, w / 24)) near.push_back(P[size_t(j)]);
    if (db(p) - db(median(near)) < above) continue;
    const float a = db(P[size_t(k - 1)]), b = db(p), c = db(P[size_t(k + 1)]), d = a - 2 * b + c;
    out.push_back({(float(k) + (std::fabs(d) > 1e-6f ? .5f * (a - c) / d : 0)) * bin, std::sqrt(p)});
  }
  return out;
}
Note noteOf(const std::vector<Peak> &peaks, float low, float high) {
  Note best; float most = 0, all = 0;
  if (peaks.empty()) return best;
  auto sorted = peaks;
  std::sort(sorted.begin(), sorted.end(), [](auto &x, auto &y) { return x.amp > y.amp; });
  if (sorted.size() > 60) sorted.resize(60);
  for (auto &p : sorted) all += p.amp * p.amp;
  const float top = sorted[0].amp;
  for (size_t s = 0; s < std::min<size_t>(10, sorted.size()); ++s) for (int d = 1; d <= 5; ++d) {
    const float f = sorted[s].hz / float(d);
    if (f < low || f > high) continue;
    std::array<float, 17> harmonic{};
    float score = 0, power = 0, num = 0, den = 0;
    for (auto &p : sorted) {
      const int h = int(std::lround(p.hz / f));
      if (h < 1 || h > 16 || std::fabs(cents(p.hz, f * float(h))) > 35) continue;
      harmonic[size_t(h)] = std::max(harmonic[size_t(h)], p.amp); power += p.amp * p.amp;
      num += p.amp * p.hz / float(h); den += p.amp;
    }
    for (int h = 1; h <= 16; ++h) score += std::sqrt(harmonic[size_t(h)] / top) * std::pow(.8f, float(h - 1));
    if (harmonic[1] < .03f * top) score *= .6f;
    if (harmonic[1] < .03f * top && harmonic[2] < .03f * top) score *= .5f;
    if (score <= most) continue;
    most = score; best = {num / den, power / all, 0, 0};
    // how many overtones, and how steeply they fall (dB an octave)
    double n = 0, sx = 0, sy = 0, sxx = 0, sxy = 0;
    for (int h = 1; h <= 16; ++h) if (harmonic[size_t(h)] > .003f * top) { ++best.partials; const double X = std::log2(double(h)), Y = 20 * std::log10(double(harmonic[size_t(h)] / top)); ++n; sx += X; sy += Y; sxx += X * X; sxy += X * Y; }
    if (n > 1) best.slope = float((n * sxy - sx * sy) / (n * sxx - sx * sx));
  }
  return best;
}
} // namespace

std::vector<float> mono(const Stereo &x) { std::vector<float> m(x.size()); for (size_t i = 0; i < m.size(); ++i) m[i] = .5f * (x.l[i] + x.r[i]); return m; }
Note noteOf(const std::vector<float> &x, size_t from, size_t frames, float low, float high) { return noteOf(peaksOf(spectrum(x, from, frames), low * .9f, 6000, 8), low, high); }
Colour colourOf(const std::vector<float> &x, size_t from, size_t frames) {
  const auto P = spectrum(x, from, frames);
  Colour c{};
  float mean = 0;
  for (int b = 0; b < ColourBands; ++b) {   // 60 Hz .. 14 kHz
    const float lo = 60 * std::pow(233.f, float(b) / ColourBands), hi = 60 * std::pow(233.f, float(b + 1) / ColourBands);
    float s = 0;
    for (int k = int(lo * 16384 / Rate); k <= int(hi * 16384 / Rate); ++k) s += P[size_t(k)];
    c[size_t(b)] = std::max(-90.f, db(s)); mean += c[size_t(b)] / ColourBands;
  }
  for (auto &v : c) v = std::max(-40.f, v - mean);
  return c;
}
float colourDistance(const Colour &a, const Colour &b) { float s = 0; for (int i = 0; i < ColourBands; ++i) s += (a[size_t(i)] - b[size_t(i)]) * (a[size_t(i)] - b[size_t(i)]); return std::sqrt(s / ColourBands); }

static float sweeps(const std::vector<std::vector<float>> &M, size_t from, size_t to);
Material measure(const Stereo &x, const std::string &name) {
  Material m; m.name = name; m.seconds = float(x.size()) / Rate;
  if (x.size() < Rate / 20) return m;
  const auto y = mono(x);
  m.colour = colourOf(y, 0, y.size());
  // Hits: where the level (above 150 Hz, 5 ms blocks) jumps.
  Stereo hp = x; highpass(hp, 150);
  const int block = Rate / 200; const int B = int(x.size()) / block;
  std::vector<float> e(static_cast<size_t>(B));
  for (int b = 0; b < B; ++b) { const float r = rms(hp, size_t(b * block), size_t((b + 1) * block)); e[size_t(b)] = r * r; }
  auto level = [&](int a, int b) { float s = 0; a = std::max(0, a); b = std::min(B, b); for (int i = a; i < b; ++i) s += e[size_t(i)]; return db(b > a ? s / float(b - a) : 0); };
  std::vector<Hit> hits;
  for (int b = 0; b + 8 < B; ++b) {
    const float after = level(b, b + 8);
    // A passage cut out of something begins anywhere: its beginning is an attack only when the sound falls away after it.
    const float before = b < 12 ? std::max(level(b + 50, b + 90), b > 5 ? level(0, b) : -70.f) : std::max(-70.f, level(b - 12, b));
    if (after > -42 && after - before > 5) hits.push_back({float(b * block) / Rate, after - before, after});
  }
  std::sort(hits.begin(), hits.end(), [](auto &p, auto &q) { return p.rise > q.rise; });
  for (auto &h : hits) {
    bool apart = m.hits.size() < 6;
    for (auto &k : m.hits) if (std::fabs(k.at - h.at) < .15f) apart = false;
    if (!apart) continue;
    // to the sample: the first past a quarter of the peak of its 20 ms
    const long from = std::max(0L, long(h.at * Rate) - block), to = std::min(long(y.size()), from + Rate / 40);
    float top = 0; for (long i = from; i < to; ++i) top = std::max(top, std::fabs(hp.l[size_t(i)] + hp.r[size_t(i)]));
    for (long i = from; i < to; ++i) if (std::fabs(hp.l[size_t(i)] + hp.r[size_t(i)]) > .25f * top) { h.at = std::max(0.f, float(i) / Rate - .002f); break; }
    m.hits.push_back(h);
  }
  // Held notes: windows of 0.9 s (or what there is), every 0.15 s.
  const size_t window = std::min(x.size(), size_t(.9f * Rate));
  const auto M = magnitudes<2048>(y);
  std::vector<Held> held; std::vector<Air> air;
  for (size_t s = 0; s + window <= x.size(); s += size_t(.15f * Rate)) {
    const float lv = db(rms(x, s, s + window) * rms(x, s, s + window));
    if (lv < -48) continue;
    const Colour c = colourOf(y, s, window);
    const Note n = noteOf(y, s, window);
    if (n.hz > 0 && n.confidence > .25f) {
      Held h{float(s) / Rate, float(window) / Rate, n.hz, n.confidence, 0, 0, 0, lv, c};
      int good = 0;   // the same note in each third
      for (int t = 0; t < 3; ++t) { const Note q = noteOf(y, s + size_t(t) * window / 3, window / 3); float d = q.hz > 0 ? std::fabs(cents(q.hz, n.hz)) : 1200; d = std::min(d, std::fabs(d - 1200)); if (d < 30) ++good; }
      h.steady = float(good) / 3; h.partials = n.partials; h.slope = n.slope;
      held.push_back(h);
    }
    // Noise is told from tones frame by frame, so that a tone on the move (a siren, a bird) is not taken for noise: how
    // even each frame is within each octave above 800 Hz.
    double even = 0; int counted = 0;
    float high = 0;
    for (size_t f = s / 512 + 2; f < std::min(M.size(), (s + window) / 512); ++f) for (int o = 0; o < 4; ++o) {
      double logs = 0, sum = 1e-12; const int lo = 37 << o, hi = std::min(1024, 74 << o);
      for (int k = lo; k < hi; ++k) { const double p = double(M[f][size_t(k)]) * M[f][size_t(k)] + 1e-12; logs += std::log(p); sum += p; }
      even += std::exp(logs / (hi - lo)) / (sum / (hi - lo)); ++counted;
    }
    const auto P = spectrum(y, s, window);
    for (int k = int(800.f * 16384 / Rate); k < int(10000.f * 16384 / Rate); ++k) high += P[size_t(k)];
    const float worth = std::clamp(float(even / std::max(1, counted)) * 2.f, 0.f, 1.f), bright = db(high) - lv;   // dB of it above 800 Hz
    if (bright > -26 && sweeps(M, s / 512, (s + window) / 512) < .15f) air.push_back({float(s) / Rate, float(window) / Rate, worth, lv, c});
  }
  auto keep = [](auto &from, auto &to, auto worth, size_t most) {
    std::sort(from.begin(), from.end(), [&](auto &p, auto &q) { return worth(p) > worth(q); });
    for (auto &h : from) { bool apart = to.size() < most; for (auto &k : to) if (std::fabs(k.at - h.at) < .7f) apart = false; if (apart) to.push_back(h); }
  };
  keep(held, m.held, [](const Held &h) { return h.confidence * (.4f + .6f * h.steady) * (.3f + .1f * float(std::min(h.partials, 7))); }, 3);
  for (auto &h : m.held) for (int way = 0; way < 2; ++way)   // as long as that note goes on, up to 2.7 s
    while (h.seconds < 2.6f) {
      const float a = way ? h.at - .3f : h.at + h.seconds;
      if (a < 0 || a + .3f > m.seconds) break;
      const size_t s = size_t(a * Rate), len = size_t(.3f * Rate);
      const Note q = noteOf(y, s, len);
      const float d = q.hz > 0 ? std::fabs(cents(q.hz, h.hz)) : 1200, lv = db(rms(x, s, s + len) * rms(x, s, s + len));
      if (std::min(d, std::fabs(d - 1200)) > 40 || std::fabs(lv - h.level) > 9) break;
      h.seconds += .3f; if (way) h.at = a;
    }
  keep(air, m.air, [](const Air &a) { return a.noise; }, 2);
  // Units: cut where the sound changes most, 0.1 to 0.7 s apart.
  {
    const int F = int(M.size());
    std::vector<Colour> band(M.size());
    for (int f = 0; f < F; ++f) for (int b = 0; b < ColourBands; ++b) {
      const int lo = std::max(1, int(60 * std::pow(233.f, float(b) / ColourBands) * 2048 / Rate)), hi = std::max(lo, int(60 * std::pow(233.f, float(b + 1) / ColourBands) * 2048 / Rate));
      float q = 0; for (int k = lo; k <= hi; ++k) q += M[size_t(f)][size_t(k)] * M[size_t(f)][size_t(k)];
      band[size_t(f)][size_t(b)] = std::max(-70.f, db(q / (.0938f * 2048 * 2048)));
    }
    auto mean = [&](int a, int b) { Colour c{}; a = std::clamp(a, 0, F - 1); b = std::clamp(b, a + 1, F); for (int f = a; f < b; ++f) for (int k = 0; k < ColourBands; ++k) c[size_t(k)] += band[size_t(f)][size_t(k)] / float(b - a); return c; };
    std::vector<float> change(M.size(), 0.f);
    for (int f = 4; f + 4 < F; ++f) change[size_t(f)] = colourDistance(mean(f - 5, f), mean(f, f + 5));
    std::vector<int> cuts{0};
    while (F - cuts.back() > 9) {
      const int a = cuts.back() + 9, b = std::min(F, cuts.back() + 60);
      int best = b; float most = 0;
      for (int f = a; f < b; ++f) if (change[size_t(f)] * (1 - .004f * float(f - a)) > most) { most = change[size_t(f)] * (1 - .004f * float(f - a)); best = f; }
      if (F - best < 9) break;
      cuts.push_back(best);
    }
    cuts.push_back(F);
    for (size_t k = 0; k + 1 < cuts.size(); ++k) {
      Unit u; const int a = cuts[k], b = cuts[k + 1];
      u.at = float(a) * 512 / Rate; u.seconds = float(b - a) * 512 / Rate;
      const size_t from = size_t(a) * 512, len = std::min(x.size() - std::min(x.size(), from), size_t(b - a) * 512);
      if (len < 2048) continue;
      const float lv = rms(x, from, from + len); u.level = db(lv * lv);
      u.colour = mean(a, b); u.first = mean(a, a + 3); u.last = mean(b - 3, b);
      float avg = 0, w = 0, c = 0; for (float v : u.colour) avg += v / ColourBands;
      for (int q = 0; q < ColourBands; ++q) { const float pw = std::pow(10.f, u.colour[size_t(q)] / 10); w += pw; c += pw * std::log2(.06f * std::pow(233.f, (float(q) + .5f) / ColourBands)); u.colour[size_t(q)] -= avg; }
      u.bright = c / std::max(w, 1e-9f);
      const Note n = noteOf(y, from, len); u.hz = n.hz; u.confidence = n.confidence;
      double even = 0; int counted = 0;
      for (int f = a; f < b; ++f, ++counted) { double logs = 0, sum = 1e-12; for (int q = 74; q < 296; ++q) { const double pw = double(M[size_t(f)][size_t(q)]) * M[size_t(f)][size_t(q)] + 1e-12; logs += std::log(pw); sum += pw; } even += std::exp(logs / 222) / (sum / 222); }
      u.noise = std::clamp(float(even / std::max(1, counted)) * 2, 0.f, 1.f);
      // Nothing that bends: neither its neighbourhood sweeping nor its own strongest partials drifting one way.
      float drift = 0; int legs = 0;
      auto top = [&](int f) { int q = 6; for (int i = 6; i < 350; ++i) if (M[size_t(f)][size_t(i)] > M[size_t(f)][size_t(q)]) q = i; return q; };
      auto part = [&](int f0, int f1) { std::vector<int> v; for (int f = f0; f < f1; ++f) v.push_back(top(f)); std::nth_element(v.begin(), v.begin() + std::ptrdiff_t(v.size() / 2), v.end()); return float(v[v.size() / 2]); };
      if (b - a >= 12) { const int w4 = (b - a) / 4; float was = part(a, a + w4), sign = 0; for (int q = 1; q < 4; ++q) { const float now = part(a + q * w4, a + (q + 1) * w4), d = 12 * std::log2((now + .5f) / (was + .5f)); if (std::fabs(d) > .4f && std::fabs(d) < 5 && (now != was) && (sign == 0 || d * sign > 0)) { drift += std::fabs(d); sign = d; ++legs; } was = now; } }
      const bool bends = legs >= 2 && drift > 1.2f;
      if (const int mid = (a + b) / 2; u.level > -50 && !bends && sweeps(M, size_t(std::max(0, mid - 38)), size_t(mid + 38)) < .15f) m.units.push_back(u);
    }
  }
  for (auto &a : m.air) for (int way = 0; way < 2; ++way) while (a.seconds < 2.6f) {   // as long as it goes on at that level
    const float to = way ? a.at - .3f : a.at + a.seconds;
    if (to < 0 || to + .3f > m.seconds) break;
    const float e1 = rms(x, size_t(to * Rate), size_t((to + .3f) * Rate));
    if (std::fabs(db(e1 * e1) - a.level) > 9 || sweeps(M, size_t(to * Rate) / 512, size_t((to + .3f) * Rate) / 512) > .15f) break;
    a.seconds += .3f; if (way) a.at = to;
  }
  return m;
}

// Tones on the move (sirens, birds, a tape starting): how well the spectrum from 1.2 to 9.6 kHz, with what stands still taken
// away, agrees with itself 58 ms later once it is shifted up or down. Noise agrees with nothing, a held tone is not there.
static float sweeps(const std::vector<std::vector<float>> &M, size_t from, size_t to) {
  constexpr int Bins = 72, Later = 5, Shift = 14;
  to = std::min(to, M.size());
  if (to < from + 12) return 0;
  const size_t n = to - from;
  std::vector<std::array<float, Bins>> L(n);
  std::array<float, Bins> mean{};
  for (size_t f = 0; f < n; ++f) for (int b = 0; b < Bins; ++b) {
    const float k = 1200 * std::pow(2.f, float(b) / 24) * 2048 / Rate; const int i = int(k);
    L[f][size_t(b)] = std::log(M[from + f][size_t(i)] * (1 - (k - float(i))) + M[from + f][size_t(i + 1)] * (k - float(i)) + 1e-5f);
    mean[size_t(b)] += L[f][size_t(b)] / float(n);
  }
  for (auto &row : L) {
    for (int b = 0; b < Bins; ++b) row[size_t(b)] -= mean[size_t(b)];
    const auto r = row;   // a frame louder as a whole, or in one region, is no movement either
    for (int b = 0; b < Bins; ++b) { float s = 0; int c = 0; for (int j = std::max(0, b - 8); j <= std::min(Bins - 1, b + 8); ++j) { s += r[size_t(j)]; ++c; } row[size_t(b)] = r[size_t(b)] - s / float(c); }
  }
  float most = 0;
  for (int shift = -Shift; shift <= Shift; ++shift) {
    if (std::abs(shift) < 2) continue;
    double ab = 0, aa = 1e-9, bb = 1e-9;
    for (size_t f = 0; f + Later < n; ++f) for (int b = std::max(0, -shift); b < Bins - std::max(0, shift); ++b) { const float p = L[f][size_t(b)], q = L[f + Later][size_t(b + shift)]; ab += p * q; aa += p * p; bb += q * q; }
    most = std::max(most, float(ab / std::sqrt(aa * bb)));
  }
  return most;
}

// ---- recipes
const std::vector<Recipe> &recipes() {
  static const std::vector<Recipe> list = {
    // name        method sus    att   dec   sus  rel    hit   body  air   hitS  open close leak  ring damp pull  low  high
    {"PLUCK",      Graft, false, .004f, 1.6f, 0,   .35f, 1.0f, 1.0f, .18f, .09f, 18, 3.f, .28f, 0, 0, 0,       110, 440},
    {"MALLET",     Graft, false, .002f, 1.1f, 0,   .30f, 1.4f, 1.0f, .10f, .06f, 14, 2.f, .20f, 0, 0, 0,       130, 520},
    {"KEYS",       Graft, true,  .004f, 1.8f, .28f,.35f, .9f,  1.0f, .16f, .10f, 16, 4.f, .24f, 0, 0, 0,       110, 400},
    {"BOW",        Graft, true,  .11f,  .5f,  .85f,.45f, .35f, 1.0f, .35f, .16f, 18, 6.f, .34f, 0, 0, 0,        90, 330},
    {"PIPE",       Graft, true,  .03f,  .3f,  .9f, .25f, .55f, 1.0f, .45f, .12f, 14, 6.f, .18f, 0, 0, 0,       130, 500},
    {"BASS",       Graft, true,  .003f, .9f,  .35f,.18f, 1.1f, 1.0f, .08f, .05f, 28, 4.f, .22f, 0, 0, 0,        49, 98},
    {"HUSK",       Graft, true,  .02f,  .8f,  .5f, .40f, .7f,  .8f,  .9f,  .14f, 16, 4.f, .42f, 0, 0, 0,       110, 330},
    {"STRUCK",     Body,  false, .001f, 3.0f, 0,   .60f, 1.0f, .12f, 0.50f, .05f, 40, 40,   0,    3.4f, .6f, .85f, 110, 440},
    {"GONG",       Body,  false, .001f, 5.0f, 0,   1.4f, 1.0f, .25f, 0.40f, .10f, 40, 40,   0,    6.5f, .45f, .45f, 65, 165},
    {"WOOD",       Body,  false, .001f, .9f,  0,   .25f, 1.0f, .05f, 0.75f, .03f, 40, 40,   0,    .9f, .7f, .75f, 130, 440},
    {"RUBBED",     Body,  true,  .06f,  .6f,  .9f, .60f, .35f, 1.0f, 0.18f, .08f, 40, 40,   0,    1.6f, .6f, .95f, 98, 330},
    {"BREATHED",   Body,  true,  .05f,  .4f,  .9f, .35f, .20f, 1.0f, 0.40f, .05f, 40, 40,   0,    .7f,  .4f, 1.0f, 130, 440},
    {"SPOKEN",     Body,  true,  .02f,  .4f,  1.f, .40f, .60f, 1.0f, 0.25f, .08f, 40, 40,   0,    .45f, .5f, .95f, 98, 262},
    {"PHRASE",     Gesture, true, .008f, .4f, 1.f, .35f, 0,    1.0f, 0,     .03f, 0, 0,     .30f, 0, 0, 0,       110, 330, 3.4f, 0},
    {"MURMUR",     Gesture, true, .05f,  .4f, 1.f, .60f, 0,    1.0f, 0,     .06f, 0, 0,     .12f, 0, 0, 0,        98, 262, 3.8f, 0},
    {"TURNING",    Gesture, true, .02f,  .4f, 1.f, .45f, 0,    1.0f, 0,     .04f, 0, 0,     .45f, 0, 0, 0,       110, 330, 2.4f, 0},
    {"CUT",        Splice, false, .001f, 1.5f, 0,  .20f, 1.0f, 1.0f, 0,     .0015f, 0, 0,   .35f, 0, 0, 0,       110, 330, .16f, 5},
    {"PATCHWORK",  Splice, true,  .002f, .4f, 1.f, .12f, 1.0f, 1.0f, 0,     .002f, 0, 0,    .25f, 0, 0, 0,       110, 330, .34f, 6},
    {"SHARDS",     Splice, false, .001f, .9f, 0,   .15f, 1.2f, 1.0f, 0,     .001f, 0, 0,    .50f, 0, 0, 0,       130, 440, .09f, 5},
  };
  return list;
}

const char *methodName(int m) { static const char *const n[] = {"GRAFT", "BODY", "GESTURE", "SPLICE"}; return n[std::clamp(m, 0, int(Methods) - 1)]; }
const char *roleName(int m, int role) {
  static const char *const n[Methods][Roles] = {{"ATTACK", "BODY", "NOISE"}, {"EXCITER", "BODY", ""}, {"LEADER", "HOME", "PIECES"}, {"FIRST CUT", "HOME", "CUTS"}};
  return n[std::clamp(m, 0, int(Methods) - 1)][std::clamp(role, 0, int(Roles) - 1)];
}
namespace {
struct Spread { float level = 6, bright = 1, noise = .2f; };
Spread spreadOf(const Collection &c) {   // so that no measure counts for more than another
  double n = 0, m[3] = {}, q[3] = {};
  for (auto &f : c.files) for (auto &u : f.units) { const double v[3] = {u.level, u.bright, u.noise}; ++n; for (int i = 0; i < 3; ++i) { m[i] += v[i]; q[i] += v[i] * v[i]; } }
  auto dev = [&](int i, float least) { return n > 1 ? std::max(least, float(std::sqrt(std::max(0., q[i] / n - m[i] / n * (m[i] / n))))) : least * 4; };
  return {dev(0, 2), dev(1, .2f), dev(2, .05f)};
}
// The leader's units answered by units of others: near it in brightness and noise, and joined as recordings join themselves.
std::vector<Part> answer(const Collection &c, const std::vector<int> &from, const std::vector<Unit> &lead, harvest::Rng &rng) {
  const Spread sp = spreadOf(c);
  std::vector<Part> all; for (int f : from) for (int i = 0; i < int(c.files[size_t(f)].units.size()); ++i) all.push_back({f, i});
  std::vector<Part> out;
  if (all.empty() || lead.empty()) return out;
  auto unit = [&](const Part &p) -> const Unit & { return c.files[size_t(p.file)].units[size_t(p.index)]; };
  double centre = 0, mine = 0; for (auto &p : all) mine += unit(p).bright / double(all.size()); for (auto &u : lead) centre += u.bright / double(lead.size());
  struct Way { int p; float cost; int back; };
  std::vector<std::vector<Way>> ways(lead.size());
  std::vector<float> whim(all.size()); for (auto &w : whim) w = float(rng.uniform()) * .5f;
  for (size_t t = 0; t < lead.size(); ++t) {
    std::vector<Way> near;
    for (size_t k = 0; k < all.size(); ++k) {
      const Unit &u = unit(all[k]);   // its movement about its own middle, not the leader's own brightness
      const float b = float((u.bright - mine) - (lead[t].bright - centre)) / sp.bright, z = (u.noise - lead[t].noise) / sp.noise, brief = std::max(0.f, lead[t].seconds - u.seconds) * 6;
      near.push_back({int(k), b * b + .3f * z * z + brief + whim[k], -1});
    }
    const size_t keep = std::min<size_t>(40, near.size());
    std::partial_sort(near.begin(), near.begin() + long(keep), near.end(), [](auto &p, auto &q) { return p.cost < q.cost; });
    near.resize(keep);
    if (t) for (auto &w : near) {
      float least = 1e30f; const Part &q = all[size_t(w.p)];
      for (size_t k = 0; k < ways[t - 1].size(); ++k) {
        const Way &v = ways[t - 1][k]; const Part &p = all[size_t(v.p)];
        if (p.file == q.file && p.index == q.index) continue;   // no stutter
        float join = 0;
        if (p.file == q.file && p.index + 1 == q.index) join = -.6f;   // it goes on by itself
        else {
          const auto &pu = c.files[size_t(p.file)].units;   // a join may change as much as this recording changes there, no more and no less
          const float natural = size_t(p.index) + 1 < pu.size() ? colourDistance(pu[size_t(p.index)].last, pu[size_t(p.index) + 1].first) : 4;
          join = std::fabs(colourDistance(unit(p).last, unit(q).first) - natural) * .22f;
        }
        for (int at = int(k), s = int(t) - 1, n = 0; s >= 0 && n < 6; at = ways[size_t(s)][size_t(at)].back, --s, ++n) if (ways[size_t(s)][size_t(at)].p == w.p) join += 3;
        if (v.cost + join < least) { least = v.cost + join; w.back = int(k); }
      }
      w.cost += least;
    }
    ways[t] = near;
  }
  int at = 0; for (size_t k = 0; k < ways.back().size(); ++k) if (ways.back()[k].cost < ways.back()[size_t(at)].cost) at = int(k);
  for (int t = int(lead.size()) - 1; t >= 0; --t) { out.push_back(all[size_t(ways[size_t(t)][size_t(at)].p)]); at = std::max(0, ways[size_t(t)][size_t(at)].back); }
  std::reverse(out.begin(), out.end());
  return out;
}
// The stretch of a recording that leads: its units from `index` on, up to `seconds`.
std::vector<Unit> leading(const Material &m, int index, float seconds) {
  std::vector<Unit> v; float s = 0;
  for (size_t i = size_t(std::max(0, index)); i < m.units.size() && s < seconds; ++i) { v.push_back(m.units[i]); s += m.units[i].seconds; }
  return v;
}
} // namespace

bool breed(const Collection &c, Creature &g, int role, uint32_t seed) {
  Creature n = g; if (!choose(c, g.recipe, seed, n, ((1 << Roles) - 1) & ~(1 << role))) return false;
  if (role != Main) n.middle = g.middle;
  g = n; return true;
}
bool choose(const Collection &c, int recipe, uint32_t seed, Creature &out, int locked) {
  if (recipe < 0 || recipe >= int(recipes().size())) return false;
  const Recipe &r = recipes()[size_t(recipe)];
  harvest::Rng rng(uint64_t(seed) * 0x9e3779b97f4a7c15ull + uint64_t(recipe));
  const Creature was = out;
  out = {}; out.recipe = recipe; out.seed = seed;
  auto file = [&](const Part &p) { return p.file >= 0 && p.file < int(c.files.size()); };
  if (was.recipe < 0 || was.recipe >= int(recipes().size()) || recipes()[size_t(was.recipe)].method != r.method || recipes()[size_t(was.recipe)].sustains != r.sustains) locked &= 1 << Main;   // an attack is no exciter
  // The body first: everything else is chosen to go with it.
  std::vector<Part> parts; std::vector<double> w;
  for (int f = 0; f < int(c.files.size()); ++f) for (int i = 0; i < int(c.files[size_t(f)].held.size()); ++i) {
    const Held &h = c.files[size_t(f)].held[size_t(i)];
    double v = r.method == Graft ? std::pow(double(h.confidence * h.steady), 1.5) * std::pow(std::min(1., h.partials / 7.), 2.) * std::min(1., .4 + h.seconds / 3.) : (.15 + double(h.confidence) * .5) * std::min(1., .1 + h.partials / 8.);
    if (r.method == Graft) {   // near its own register, or it turns into a chipmunk
      if (h.hz > r.high * 2 || h.hz < r.low * .5f) v *= .1; else if (h.hz > r.high || h.hz < r.low) v *= .5;
      if (h.confidence < .35f) v *= .15;
    }
    parts.push_back({f, i}); w.push_back(v);
  }
  int k = rng.weighted(w);
  if ((locked & 1 << Main) && file(was.b) && size_t(was.b.index) < c.files[size_t(was.b.file)].held.size()) out.b = was.b;
  else if (k < 0) return false;
  else out.b = parts[size_t(k)];
  const Held &body = c.files[size_t(out.b.file)].held[size_t(out.b.index)];
  out.middle = body.hz;
  while (out.middle > r.high) out.middle /= 2;
  while (out.middle < r.low) out.middle *= 2;
  // Related enough to fuse, different enough to be new: neither a twin (under 3 dB apart) nor a stranger (over 16).
  auto kin = [&](const Colour &x) { const float d = colourDistance(x, body.colour); return d < 3 ? .1 + .3 * d : d < 11 ? 1. : std::max(.08, 1. - (d - 11) * .18); };
  auto other = [&](int f) { return f != out.b.file || c.files.size() < 2; };
  if (r.method == Gesture || r.method == Splice) {
    // Five relations of the home file give the pieces.
    std::vector<int> from{out.b.file};
    parts.clear(); w.clear();
    for (int f = 0; f < int(c.files.size()); ++f) if (other(f) && c.files[size_t(f)].units.size() > 1) { parts.push_back({f, 0}); w.push_back(kin(c.files[size_t(f)].colour)); }
    for (int n = 0; n < (r.method == Gesture ? 5 : 3); ++n) if ((k = rng.weighted(w)) >= 0) { from.push_back(parts[size_t(k)].file); w[size_t(k)] = 0; }
    if (r.method == Gesture) {
      if ((locked & 1 << Attack) && file(was.a)) out.a = was.a;
      else {   // who leads: a recording that moves, and is not among them
        parts.clear(); w.clear();
        for (int f = 0; f < int(c.files.size()); ++f) if ((std::find(from.begin(), from.end(), f) == from.end() || c.files.size() < 3) && c.files[size_t(f)].units.size() > 3) {
          float lo = 0, hi = -99, dark = 99, light = -99; for (auto &u : c.files[size_t(f)].units) { lo = std::min(lo, u.level); hi = std::max(hi, u.level); dark = std::min(dark, u.bright); light = std::max(light, u.bright); }
          parts.push_back({f, 0}); w.push_back(.05 + std::min(1.f, (hi - lo) / 18) + std::min(1.f, (light - dark) / 3));
        }
        if ((k = rng.weighted(w)) < 0) return false;
        out.a = parts[size_t(k)];
        const auto &u = c.files[size_t(out.a.file)].units; out.a.index = rng.below(std::max(1, int(u.size()) / 2));
      }
      const auto lead = leading(c.files[size_t(out.a.file)], out.a.index, r.piece);
      out.pieces = (locked & 1 << Noise) && was.pieces.size() == lead.size() ? was.pieces : answer(c, from, lead, rng);
    } else {
      auto unit = [&](bool first) {
        parts.clear(); w.clear();
        for (int f : from) if (first || out.pieces.empty() || f != out.pieces.back().file || from.size() < 2) for (int i = 0; i < int(c.files[size_t(f)].units.size()); ++i) {
          const Unit &u = c.files[size_t(f)].units[size_t(i)]; bool used = false; for (auto &p : out.pieces) used |= p.file == f && p.index == i;
          double v = used ? 0 : u.level > -36 ? 1 : .1;
          if (first) v *= i ? std::pow(std::clamp(double(c.files[size_t(f)].units[size_t(i)].level - c.files[size_t(f)].units[size_t(i - 1)].level + 2) / 10, .02, 1.), 2) : .05;
          parts.push_back({f, i}); w.push_back(v);
        }
        const int j = rng.weighted(w); return j >= 0 ? parts[size_t(j)] : Part{};
      };
      if ((locked & 1 << Noise) && was.pieces.size() > 1) out.pieces.assign(was.pieces.begin() + 1, was.pieces.end());
      else for (int n = 1; n < r.pieces; ++n) if (const Part p = unit(false); p.file >= 0) out.pieces.push_back(p);
      out.a = (locked & 1 << Attack) && file(was.a) ? was.a : unit(true);
      if (out.a.file >= 0) out.pieces.insert(out.pieces.begin(), out.a);
    }
    return !out.pieces.empty();
  }
  parts.clear(); w.clear();
  const bool rubs = r.method == Body && r.sustains;
  for (int f = 0; f < int(c.files.size()); ++f) if (other(f)) {
    const Material &m = c.files[size_t(f)];
    if (rubs) { for (int i = 0; i < int(m.air.size()); ++i) { parts.push_back({f, i}); w.push_back(std::pow(double(m.air[size_t(i)].noise), 1.5) * kin(m.air[size_t(i)].colour)); } }
    else for (int i = 0; i < int(m.hits.size()); ++i) { const Hit &h = m.hits[size_t(i)]; parts.push_back({f, i}); w.push_back(std::pow(std::clamp((h.rise - 4) / 20., .02, 1.), 2.) * kin(m.colour)); }
  }
  k = rng.weighted(w);
  if ((locked & 1 << Attack) && file(was.a)) out.a = was.a;
  else if (k < 0) return false;
  else out.a = parts[size_t(k)];
  if (r.method == Graft && (locked & 1 << Noise)) out.c = was.c;
  else if (r.method == Graft) {
    parts.clear(); w.clear();
    for (int f = 0; f < int(c.files.size()); ++f) if (other(f) && (f != out.a.file || c.files.size() < 3))
      for (int i = 0; i < int(c.files[size_t(f)].air.size()); ++i) { const Air &a = c.files[size_t(f)].air[size_t(i)]; parts.push_back({f, i}); w.push_back(std::pow(double(a.noise), 3.) * kin(a.colour)); }
    k = rng.weighted(w);
    if (k >= 0) out.c = parts[size_t(k)];
  }
  return true;
}

namespace {
// The strike: a hit without the note under it (the steady part is what would clash with the key).
Stereo strikeOf(const Loader &load, int file, float atSeconds, float seconds, bool bare) {
  const long lead = Rate / 5, from = long(atSeconds * Rate) - lead, len = long(seconds * Rate);
  Stereo s = load(file, from, lead + len + Rate / 5);
  if (bare) { const auto S = steadiness(mono(s)); s = weigh<2048>(s, [&](size_t f, int k) { return k < 2 ? 0.f : 1 - .92f * S[std::min(f, S.size() - 1)][size_t(k)]; }); }
  s = cut(s, lead, len);
  for (long i = 0; i < len; ++i) {   // in over 1 ms, out over its second half
    float g = std::min(1.f, float(i) / 44.f);
    if (i > len / 3) g *= .5f + .5f * std::cos(Pi * float(i - len / 3) / float(len - len / 3));
    s.l[size_t(i)] *= g; s.r[size_t(i)] *= g;
  }
  return s;
}
// Its own colour taken off (cepstrum of its mean spectrum, 40 quefrencies), its movement kept.
Stereo whitened(const Stereo &x) {
  constexpr int N = 2048;
  const auto M = magnitudes<N>(mono(x));
  std::vector<float> L(N / 2 + 1, 0.f);
  for (int k = 0; k <= N / 2; ++k) { double p = 0; for (auto &f : M) p += double(f[size_t(k)]) * f[size_t(k)]; L[size_t(k)] = .5f * float(std::log(p / double(M.size()) + 1e-10)); }
  std::vector<float> X(N + 2, 0.f), q(N), z(N);
  for (int k = 0; k <= N / 2; ++k) X[size_t(2 * k)] = L[size_t(k)];
  fft<N>().inverse(X.data(), q.data(), z.data());
  for (int i = 41; i < N - 40; ++i) q[size_t(i)] = 0;
  fft<N>().forward(q.data(), X.data(), z.data());
  const float top = *std::max_element(L.begin(), L.end());
  return weigh<N>(x, [&](size_t, int k) { return k < 2 ? 0.f : std::exp(-std::max(X[size_t(2 * k)], top - 6.f)); });
}
} // namespace

Voice prepare(const Collection &c, const Creature &g, const Loader &load) {
  Voice v; v.recipe = recipes()[size_t(g.recipe)]; v.seed = g.seed; v.middle = g.middle;
  const Recipe &r = v.recipe;
  const Held &held = c.files[size_t(g.b.file)].held[size_t(g.b.index)];
  v.bodyHz = held.hz;
  if (r.method == Gesture || r.method == Splice) {
    harvest::Rng rng(g.seed ^ 0x2545f491u);
    std::vector<Unit> lead;
    if (r.method == Gesture) lead = leading(c.files[size_t(g.a.file)], g.a.index, r.piece);
    const long margin = Rate * 60 / 1000;
    for (size_t i = 0; i < g.pieces.size(); ++i) {
      const Unit &u = c.files[size_t(g.pieces[i].file)].units[size_t(g.pieces[i].index)];
      Voice::Piece p; p.start = v.phrase;
      const float seconds = r.method == Gesture ? (i < lead.size() ? lead[i].seconds : .2f) : r.piece * std::array<float, 4>{.5f, 1, 1, 1.5f}[size_t(rng.below(4))];
      p.frames = long(seconds * Rate); p.attack = r.method == Splice || !i || lead[i].level - lead[i - 1].level > 5;
      p.hz = u.confidence > .45f ? u.hz : 0;
      // Up to an octave faster: twice its length is wanted, with room for the sieve's own frames.
      const long want = 2 * p.frames + 2 * margin, room = 4096;
      Stereo s = load(g.pieces[i].file, long(u.at * Rate) - margin - room, want + 2 * room);
      if (p.hz > 0) {   // its own note, the rest behind it
        const float bin = float(Rate) / 4096, f0 = p.hz; std::vector<float> sieve(2049);
        for (int k = 0; k <= 2048; ++k) { const float f = float(k) * bin; const int h = std::max(1, int(std::lround(f / f0))); const float wide = std::max(1.8f * bin, f0 * float(h) * .015f), d = (f - float(h) * f0) / wide; sieve[size_t(k)] = f < f0 * .7f ? r.leak * .3f : r.leak + (1 - r.leak) * std::exp(-.5f * d * d * d * d); }
        s = weigh<4096>(s, [&](size_t, int k) { return sieve[size_t(k)]; });
      } else {   // no note to tune: what holds a pitch there goes, what does not stays
        const auto S = steadiness(mono(s)); s = weigh<2048>(s, [&](size_t f, int k) { return k < 2 ? 0.f : 1 - .85f * S[std::min(f, S.size() - 1)][size_t(k)]; });
      }
      p.sound = cut(s, room, want);
      if (r.method == Gesture) flatten(p.sound, .1f, .7f);
      const float lv = rms(p.sound, size_t(margin), size_t(margin + p.frames));
      scale(p.sound, .14f / std::max(lv, 2e-3f));
      v.phrase += p.frames; v.pieces.push_back(std::move(p));
    }
    if (r.method == Gesture) {   // the leader: only how loud and how bright, every 10 ms
      const long from = long(lead.front().at * Rate);
      const Stereo s = load(g.a.file, from, v.phrase);
      const auto e = envelope(s, .06f); const float top = std::max(1e-5f, *std::max_element(e.begin(), e.end()));
      for (long i = 0; i <= v.phrase; i += Rate / 100) {
        v.loud.push_back(std::clamp(std::pow(e[size_t(std::min(i, v.phrase - 1))] / top, .8f), .06f, 1.f));
        float b = lead.back().bright, t = 0; for (auto &u : lead) { if (float(i) / Rate < t + u.seconds) { b = u.bright; break; } t += u.seconds; }
        v.bright.push_back(b);
      }
      auto q = v.bright; const float mid = median(q);
      float y = v.bright[0] - mid; for (auto &b : v.bright) { y += .15f * (b - mid - y); b = y; }
    }
    return v;
  }
  const Material &ma = c.files[size_t(g.a.file)];
  if (r.method == Graft) {
    v.hit = strikeOf(load, g.a.file, ma.hits[size_t(g.a.index)].at, r.hitSeconds, true);
    highpass(v.hit, 70);
    // The body: one note sieved out of what sounds there, whatever else is playing.
    const long margin = 8192;
    Stereo s = load(g.b.file, long(held.at * Rate) - margin, long(held.seconds * Rate) + 2 * margin);
    const float bin = float(Rate) / 8192, f0 = held.hz;
    std::vector<float> sieve(4097);
    for (int k = 0; k <= 4096; ++k) {
      const float f = float(k) * bin; const int h = std::max(1, int(std::lround(f / f0)));
      // A dull recording is opened a little: its overtones fall no faster than 9 dB an octave, or up to 7 dB less than they did.
      const float lift = std::pow(std::clamp(f / f0, 1.f, float(held.partials + 2)), std::clamp((-9 - held.slope) / 6.02f, 0.f, 1.2f));
      const float wide = std::max(2.f * bin, f0 * float(h) * .012f), d = (f - float(h) * f0) / wide;
      sieve[size_t(k)] = f < f0 * .7f ? r.leak * .3f : r.leak + (1 - r.leak) * std::exp(-.5f * d * d * d * d) * lift;
    }
    s = weigh<8192>(s, [&](size_t, int k) { return sieve[size_t(k)]; });
    s = cut(s, margin, long(held.seconds * Rate));
    flatten(s, .12f, .75f);
    v.body = endless(s, .16f, true);
    scale(v.body, .12f / std::max(1e-6f, rms(v.body, 0, v.body.size())));
    if (g.c.file >= 0) {
      const Air &q = c.files[size_t(g.c.file)].air[size_t(g.c.index)];
      Stereo n = load(g.c.file, long(q.at * Rate) - 2048, long(q.seconds * Rate) + 4096);
      const auto S = steadiness(mono(n));
      n = weigh<2048>(n, [&](size_t f, int k) { const float p = 1 - S[std::min(f, S.size() - 1)][size_t(k)]; return k < 4 ? 0.f : p * p; });
      n = cut(n, 2048, long(q.seconds * Rate));
      highpass(n, std::clamp(v.middle * 3, 500.f, 1800.f));
      flatten(n, .12f, .6f);
      v.air = endless(n, .12f, false);
      scale(v.air, .12f / std::max(1e-6f, rms(v.air, 0, v.air.size())));
    }
    const float top = rms(v.hit, 0, size_t(.03f * Rate));
    scale(v.hit, .17f / std::max(1e-6f, top));
  } else {
    // BODY: what rings in the second parent.
    const size_t from = 0, len = size_t(held.seconds * Rate);
    const auto y = mono(load(g.b.file, long(held.at * Rate), long(len)));
    auto P = peaksOf(spectrum(y, from, len), v.bodyHz * .45f, std::min(9000.f, v.bodyHz * 40), 7);
    std::sort(P.begin(), P.end(), [](auto &p, auto &q) { return p.amp > q.amp; });
    if (P.size() > 48) P.resize(48);
    harvest::Rng rng(g.seed ^ 0x5bd1e995u);
    const auto M = magnitudes<4096>(std::vector<float>(y.begin() + long(from), y.begin() + long(std::min(y.size(), from + len))));
    const float top = P.empty() ? 1 : P[0].amp;
    bool note = false;
    for (auto &p : P) {
      float ratio = p.hz / v.bodyHz;
      const int n = std::max(1, int(std::lround(ratio)));
      if (ratio < .9f) { if (std::fabs(ratio - .5f) > .03f) continue; ratio = .5f; }   // an octave under is a hum, anything else a wrong note
      else ratio = std::exp(std::log(ratio) * (1 - r.pull) + std::log(float(n)) * r.pull);
      if (std::fabs(cents(ratio, 1)) < 60) { ratio = std::exp(std::log(ratio) * .1f); note = true; }   // the note itself stays in tune
      // how fast it dies there, kept in part
      const size_t k = size_t(std::lround(p.hz * 4096 / Rate));
      float early = 1e-9f, late = 1e-9f;
      for (size_t f = 0; f < M.size(); ++f) (f < M.size() / 2 ? early : late) += M[f][std::min<size_t>(k, 2048)];
      const float falls = std::clamp(early / late, .7f, 2.5f);
      Mode m; m.ratio = ratio;
      m.gain = std::pow(p.amp / top, .8f);
      m.ring = r.ring * std::pow(std::max(1.f, ratio), -r.damp) * std::pow(falls, -.4f) * float(rng.range(.85, 1.15));
      m.pan = ratio < 1.5f ? 0 : float(rng.range(-.6, .6));
      v.modes.push_back(m);
    }
    float most = 1e-6f, one = 0;
    for (auto &m : v.modes) { most = std::max(most, m.gain); if (std::fabs(cents(m.ratio, 1)) < 60) one = std::max(one, m.gain); }
    if (!note) v.modes.push_back({1, .7f * most, r.ring, 0});
    else if (one < .5f * most) for (auto &m : v.modes) if (std::fabs(cents(m.ratio, 1)) < 60) m.gain *= .5f * most / one;
    // What sets it going.
    if (r.sustains) {
      const Air &q = ma.air[size_t(g.a.index)];
      Stereo s = load(g.a.file, long(q.at * Rate), long(q.seconds * Rate));
      const auto S = steadiness(mono(s));
      s = weigh<2048>(s, [&](size_t f, int k) { return 1 - .85f * S[std::min(f, S.size() - 1)][size_t(k)]; });
      s = whitened(s);
      flatten(s, .15f, std::string(r.name) == "SPOKEN" ? .25f : .7f);
      v.air = endless(s, .12f, false);
      scale(v.air, .12f / std::max(1e-6f, rms(v.air, 0, v.air.size())));
      v.hit = cut(v.air, 0, long(r.hitSeconds * Rate));
      for (size_t i = 0; i < v.hit.size(); ++i) { const float w = .5f + .5f * std::cos(Pi * float(i) / float(v.hit.size())); v.hit.l[i] *= w; v.hit.r[i] *= w; }
    } else {
      Stereo s = strikeOf(load, g.a.file, ma.hits[size_t(g.a.index)].at, std::max(.12f, r.hitSeconds * 2), true);
      s = whitened(s);
      v.hit = cut(s, 0, long(r.hitSeconds * Rate));
      for (size_t i = 0; i < v.hit.size(); ++i) { const float w = .5f + .5f * std::cos(Pi * float(i) / float(v.hit.size())); v.hit.l[i] *= w; v.hit.r[i] *= w; }
    }
    scale(v.hit, .3f / std::max(1e-6f, rms(v.hit, 0, size_t(.02f * Rate))));
  }
  return v;
}

namespace {
// GESTURE and SPLICE: the phrase at this note. Every piece with a note of its own is tuned to it: the note, its fifth, their octaves.
Stereo phraseOf(const Voice &v, float hz) {
  const Recipe &r = v.recipe;
  const long margin = Rate * 60 / 1000;
  Stereo out; out.resize(size_t(v.phrase));
  for (size_t n = 0; n < v.pieces.size(); ++n) {
    const auto &p = v.pieces[n];
    float speed = 1;
    if (p.hz > 0) { float best = 1e9f; for (float m : {.25f, .5f, 1.f, 1.5f, 2.f, 3.f, 4.f, 6.f}) { const float s = hz * m / p.hz, far = std::fabs(std::log2(s)) + (m == 1.5f || m == 3 || m == 6 ? .35f : 0); if (s <= 2 && s >= .4f && far < best) { best = far; speed = s; } } if (best > 1e8f) { speed = hz / p.hz; while (speed > 2) speed /= 2; while (speed < .5f) speed *= 2; } }
    const long fade = std::max(16L, long((p.attack ? std::min(.004f, r.hitSeconds) : r.hitSeconds) * Rate)), before = n ? fade : 0;
    // Where it meets what is there best, up to 12 ms either way.
    double shift = 0;
    if (n && r.method == Gesture && !p.attack) {
      double most = -1e30;
      for (long s = -Rate * 12 / 1000; s <= Rate * 12 / 1000; s += 12) {
        double ab = 0, bb = 1e-9;
        for (long i = 0; i < fade; i += 6) { const long o = p.start - fade + i; if (o < 0) continue; const double q = double(margin + s) + double(i - fade) * speed; const float b = at(p.sound.l, long(q)) + at(p.sound.r, long(q)); ab += (out.l[size_t(o)] + out.r[size_t(o)]) * b; bb += b * b; }
        if (ab / std::sqrt(bb) > most) { most = ab / std::sqrt(bb); shift = double(s); }
      }
    } else if (n && r.method == Splice) {   // a cut where it crosses zero
      for (long s = 0; s < 400; ++s) { const long q = margin + s; if ((at(p.sound.l, q) + at(p.sound.r, q)) * (at(p.sound.l, q + 1) + at(p.sound.r, q + 1)) <= 0) { shift = double(s); break; } }
    }
    for (long i = -before; i < p.frames; ++i) {
      const long o = p.start + i; if (o < 0 || o >= v.phrase) continue;
      const double q = double(margin) + shift + double(i) * speed;
      const float g = i < 0 ? .5f - .5f * std::cos(Pi * (float(i + before) + .5f) / float(before)) : 1;
      const float l = readAt(p.sound.l, q, speed, false), rr = readAt(p.sound.r, q, speed, false);
      out.l[size_t(o)] = out.l[size_t(o)] * (i < 0 ? 1 - g : 0) + g * l; out.r[size_t(o)] = out.r[size_t(o)] * (i < 0 ? 1 - g : 0) + g * rr;
    }
  }
  if (r.method == Gesture) {   // led: how loud, how bright
    float l1 = 0, l2 = 0, r1 = 0, r2 = 0;
    for (long i = 0; i < v.phrase; ++i) {
      const float t = float(i) / (Rate / 100); const size_t k = std::min(size_t(t), v.loud.size() - 1), j = std::min(k + 1, v.loud.size() - 1); const float x = t - float(k);
      const float loud = v.loud[k] + (v.loud[j] - v.loud[k]) * x, fc = std::clamp(3500 * std::exp2(1.2f * (v.bright[k] + (v.bright[j] - v.bright[k]) * x)), std::max(600.f, hz * 2.5f), 14000.f);
      const float g = std::tan(Pi * fc / Rate), q = 1.3f, d = 1 / (1 + g * (g + q));
      const float vl = d * (l1 + g * (out.l[size_t(i)] - l2)), wl = l2 + g * vl; l1 = 2 * vl - l1; l2 = 2 * wl - l2;
      const float vr = d * (r1 + g * (out.r[size_t(i)] - r2)), wr = r2 + g * vr; r1 = 2 * vr - r1; r2 = 2 * wr - r2;
      out.l[size_t(i)] = loud * wl; out.r[size_t(i)] = loud * wr;
    }
  }
  return out;
}
} // namespace

Stereo render(const Voice &v, float hz, float seconds, float velocity, int roles) {
  const Recipe &r = v.recipe;
  const float speed = r.method == Graft ? hz / v.bodyHz : 1;
  const float held = r.sustains ? seconds : std::max(seconds, r.decay * 2.2f), tail = r.release * 2.5f + (r.method == Body ? r.ring : 0);
  const size_t n = size_t((held + tail) * Rate);
  Stereo out; out.resize(n);
  harvest::Rng rng(uint64_t(v.seed) ^ uint64_t(hz * 100));
  // The one envelope.
  std::vector<float> env(n);
  {
    const size_t gate = size_t(held * Rate);
    float level = 0;
    const float dk = std::exp(-6.9f / (r.decay * Rate)), rk = std::exp(-6.9f / (std::max(.02f, r.release * 1.6f) * Rate));
    const size_t rise = std::max<size_t>(1, size_t(r.attack * Rate));
    for (size_t i = 0; i < n; ++i) {
      if (i < rise) level = .5f - .5f * std::cos(Pi * float(i) / float(rise));
      else if (i < gate) level = r.sustain + (level - r.sustain) * dk;
      else level *= rk;
      env[i] = level;
    }
  }
  const float up = std::pow(hz / v.middle, .5f), hitGain = r.hit * (.4f + .6f * velocity);
  // A strike that follows the keyboard half way.
  auto hit = [&](size_t i, float &l, float &rr) {
    const double p = double(i) * up; if (p >= double(v.hit.size()) + 16) { l = rr = 0; return; }
    l = readAt(v.hit.l, p, up, false); rr = readAt(v.hit.r, p, up, false);
  };
  if (r.method == Gesture || r.method == Splice) {
    Stereo s = phraseOf(v, hz);
    const long whole = long(s.size());
    if (r.sustains) s = endless(s, r.method == Gesture ? .08f : .004f, false);
    for (size_t i = 0; i < n; ++i) { if (!r.sustains && i >= s.size()) break; const float g = env[i] * (!r.sustains && long(i) > whole - 400 ? float(whole - long(i)) / 400 : 1.f); const size_t q = i % s.size(); out.l[i] = g * s.l[q]; out.r[i] = g * s.r[q]; }
  } else if (r.method == Graft) {
    const double at0 = rng.uniform() * .3 * double(v.body.size()), an0 = v.air.size() ? rng.uniform() * double(v.air.size()) : 0;
    float l1 = 0, l2 = 0, r1 = 0, r2 = 0;   // the filter's state
    for (size_t i = 0; i < n; ++i) {
      double p = std::fmod(at0 + double(i) * speed, double(v.body.size()));
      float hl, hr, L = 0, R = 0;
      if (roles & 1 << Main) { L = r.body * env[i] * readAt(v.body.l, p, speed, true); R = r.body * env[i] * readAt(v.body.r, p, speed, true); }
      if (v.air.size() && (roles & 1 << Noise)) { const size_t q = size_t(an0 + double(i)) % v.air.size(); const float e = r.air * env[i] * (r.sustains ? 1.f : env[i]); L += e * v.air.l[q]; R += e * v.air.r[q]; }
      if (roles & 1 << Attack) { hit(i, hl, hr); L += hitGain * hl; R += hitGain * hr; }
      // One filter over all three, closing as the sound dies: what makes them one thing.
      const float fc = std::clamp(hz * (r.close + (r.open - r.close) * env[i] * (.5f + .5f * velocity)) + (i < v.hit.size() ? 3500.f * (1 - float(i) / float(v.hit.size())) : 0), 200.f, 16000.f);
      const float g = std::tan(Pi * fc / Rate), k = 1.3f, d = 1 / (1 + g * (g + k));
      const float vl = d * (l1 + g * (L - l2)), wl = l2 + g * vl; l1 = 2 * vl - l1; l2 = 2 * wl - l2;
      const float vr = d * (r1 + g * (R - r2)), wr = r2 + g * vr; r1 = 2 * vr - r1; r2 = 2 * wr - r2;
      out.l[i] = wl; out.r[i] = wr;
    }
  } else {
    std::vector<float> xl(n, 0.f), xr(n, 0.f);
    const size_t a0 = v.air.size() ? size_t(rng.uniform() * double(v.air.size())) : 0;
    for (size_t i = 0; i < n; ++i) {
      float hl, hr; hit(i, hl, hr); xl[i] = hitGain * hl; xr[i] = hitGain * hr;
      if (v.air.size()) { const size_t q = (a0 + i) % v.air.size(); xl[i] += r.body * env[i] * v.air.l[q]; xr[i] += r.body * env[i] * v.air.r[q]; }
    }
    // Low modes ring longer than high ones do on the same body, and a small body rings less long than a big one.
    const float size = std::pow(v.middle / hz, .5f);
    const size_t gate = size_t(held * Rate);
    for (auto &m : v.modes) {
      const float f = hz * m.ratio; if (f > 15000) continue;
      const float T = std::max(.03f, m.ring * size), w = 2 * Pi * f / Rate;
      const float R0 = std::exp(-6.9f / (T * Rate)), R1 = std::exp(-6.9f / (std::min(T, r.release) * Rate));
      const float c = std::cos(w), s = std::sin(w);
      // Struck: every mode rises to its own level. Rubbed: noise through a narrow band, evened by its width.
      const float b = m.gain * (r.sustains ? std::sqrt(1 - R0 * R0) * 1.4f : .012f);
      const float gl = b * std::sqrt(.5f * (1 - m.pan)), gr = b * std::sqrt(.5f * (1 + m.pan));
      float re = 0, im = 0;
      for (size_t i = 0; i < n; ++i) {
        const float k = i < gate ? R0 : R1, x = .5f * (xl[i] + xr[i]);
        const float t = k * (re * c - im * s) + x; im = k * (re * s + im * c); re = t;
        out.l[i] += gl * im; out.r[i] += gr * im;
      }
    }
    // The exciter itself, above the note, at its place beside what rings (r.air: the one's peak level against the other's).
    Stereo bare; bare.resize(n);
    float pl = 0, pr = 0;
    const float hp = std::exp(-2 * Pi * std::min(4000.f, hz * 4) / Rate);
    for (size_t i = 0; i < n; ++i) { pl = hp * pl + (1 - hp) * xl[i]; pr = hp * pr + (1 - hp) * xr[i]; bare.l[i] = xl[i] - pl; bare.r[i] = xr[i] - pr; }
    const auto er = envelope(out, .03f), eb = envelope(bare, .03f);
    const float g = r.air * *std::max_element(er.begin(), er.end()) / std::max(1e-6f, *std::max_element(eb.begin(), eb.end()));
    for (size_t i = 0; i < n; ++i) { out.l[i] += g * bare.l[i]; out.r[i] += g * bare.r[i]; }
  }
  // Out at the end, whatever is left.
  const size_t fade = std::min(n, size_t(Rate / 20));
  for (size_t i = 0; i < fade; ++i) { const float g = float(i) / float(fade); out.l[n - 1 - i] *= g; out.r[n - 1 - i] *= g; }
  // Level only: its loudest 300 ms at -17 dB, peaks rounded off under full scale.
  const auto e = envelope(out, .3f);
  const float top = n ? *std::max_element(e.begin(), e.end()) : 0;
  const float g = std::min(60.f, .14f / std::max(top, 1e-6f)) * (.5f + .5f * velocity);
  for (auto *ch : {&out.l, &out.r}) for (auto &s : *ch) { s *= g; const float m = std::fabs(s); if (m > .6f) s = std::copysign(.6f + .35f * std::tanh((m - .6f) / .35f), s); }
  return out;
}

Verdict judge(const Voice &v, const Stereo &x, float hz, const std::vector<Colour> &parents) {
  Verdict d; const auto y = mono(x);
  const size_t from = size_t(.08f * Rate), len = std::min(y.size() - from, size_t(.8f * Rate));
  const Note n = noteOf(y, from, len, hz * .45f, hz * 2.2f);
  d.confidence = n.confidence; d.cents = n.hz > 0 ? cents(n.hz, hz) : 2400;
  const auto e = envelope(x, .02f);
  const float top = *std::max_element(e.begin(), e.end());
  size_t low = 0, first = 0; const size_t body = std::min(e.size(), size_t(1.2f * Rate));
  for (size_t i = 0; i < body; ++i) if (e[i] < top * .02f) ++low;
  while (first < e.size() && e[first] < top * .5f) ++first;
  d.quiet = float(low) / float(body); d.rise = float(first) / Rate;
  // A click: one sample's bend far beyond those of the 3 ms around it, after the strike is over.
  for (size_t i = size_t(.1f * Rate) + 128; i + 129 < y.size(); i += 1) {
    const float bend = std::fabs(y[i + 1] - 2 * y[i] + y[i - 1]); if (bend < .02f) continue;
    float s = 0; for (size_t j = i - 128; j < i + 128; j += 4) if (j + 3 < i || j > i + 3) { const float q = y[j + 1] - 2 * y[j] + y[j - 1]; s += q * q; }
    if (bend > 9 * std::sqrt(s / 62)) d.clicks += 1;
  }
  d.colour = colourOf(y, from, len);
  d.novelty = 99; for (auto &p : parents) d.novelty = std::min(d.novelty, colourDistance(p, d.colour));
  const bool struck = !v.recipe.sustains, joined = v.recipe.method >= Gesture;   // (a phrase of pieces is not one note, one attack)
  if (d.quiet > (struck ? .85f : .5f)) d.refused = "SILENT";
  else if (d.clicks > (v.recipe.method == Splice ? 12 : 3)) d.refused = "CLICKS";
  else if (struck && !joined && d.rise > .06f) d.refused = "WEAK ATTACK";
  else if (!struck && d.rise > .6f) d.refused = "SLOW";
  else if (std::fabs(joined ? d.cents - 1200 * std::round(d.cents / 1200) : d.cents) > (joined && d.confidence < .5f ? 1200 : joined && std::fabs(std::fabs(d.cents - 1200 * std::floor(d.cents / 1200)) - 702) < 30 ? 1200 : 25)) d.refused = "OUT OF TUNE";
  else if (d.confidence < (joined ? .12f : .3f)) d.refused = "NO CLEAR NOTE";
  else if (d.novelty < 2.5f) d.refused = "COPY OF A PARENT";
  // Middling novelty is best: too near is a copy, too far has lost both parents.
  d.score = std::min(1.f, d.confidence * 1.3f) + std::clamp(d.novelty / 6, 0.f, 1.f) - std::clamp((d.novelty - 13) / 8, 0.f, 1.f) - std::min(.5f, std::fabs(d.cents) / 50) - .1f * d.clicks;
  return d;
}
} // namespace amalthea::corpus
