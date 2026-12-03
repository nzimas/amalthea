#include "harvest_dsp.hpp"
#include <algorithm>
#include <cmath>
#include <complex>
#include <cstdio>
#include <cstring>
#include <numeric>
namespace amalthea::harvest {
namespace {
constexpr double PulseLimit = 0.35;   // rhythmicity above which a region has a beat and is refused
constexpr double LoosePulseLimit = 0.6;   // PITCHED and TEXTURE: melodies and electroacoustic gestures move in time without a beat
constexpr double Pi = 3.14159265358979323846;
template <class T> T clamp01(T v) { return v < T(0) ? T(0) : v > T(1) ? T(1) : v; }
double lerp(double a, double b, double t) { return a + (b - a) * t; }
// Rises 0 -> 1 over [a, b] (or falls, when a > b).
double ramp(double v, double a, double b) { return clamp01((v - a) / (b - a)); }
// 1 at `centre`, falling linearly to 0 at +-`width`.
double peak(double v, double centre, double width) { return clamp01(1.0 - std::fabs(v - centre) / width); }
double percentile(std::vector<double> v, double p) {
  if (v.empty()) return 0;
  size_t k = size_t(clamp01(p) * double(v.size() - 1));
  std::nth_element(v.begin(), v.begin() + long(k), v.end());
  return v[k];
}
double toDB(double amplitude) { return 20.0 * std::log10(std::max(amplitude, 1e-9)); }

// ---- FFT: iterative radix-2, tables built once per size. A real transform of N runs as one
// complex transform of N/2 plus a split pass, so every frame costs half a full complex FFT.
class Fft {
public:
  explicit Fft(int n) : n(n), h(n / 2), tw(size_t(n / 2)), split(size_t(n / 2)), rev(size_t(n / 2)), work(size_t(n / 2)) {
    for (int k = 0; k < h; ++k) tw[size_t(k)] = std::polar(1.0f, float(-2.0 * Pi * k / h));
    for (int k = 0; k < h; ++k) split[size_t(k)] = std::polar(1.0f, float(-2.0 * Pi * k / n));
    int bits = 0; while ((1 << bits) < h) ++bits;
    for (int i = 0; i < h; ++i) { int r = 0; for (int b = 0; b < bits; ++b) if (i & (1 << b)) r |= 1 << (bits - 1 - b); rev[size_t(i)] = r; }
  }
  // `in`: n reals. `out`: n/2 + 1 bins.
  void real(const float *in, std::complex<float> *out) {
    for (int i = 0; i < h; ++i) work[size_t(rev[size_t(i)])] = {in[2 * i], in[2 * i + 1]};
    complexInPlace(work.data());
    const auto z0 = work[0];
    out[0] = {z0.real() + z0.imag(), 0};
    out[h] = {z0.real() - z0.imag(), 0};
    for (int k = 1; k < h; ++k) {
      const auto a = work[size_t(k)], b = std::conj(work[size_t(h - k)]);
      const auto even = (a + b) * 0.5f, odd = (a - b) * std::complex<float>(0, -0.5f);
      out[k] = even + split[size_t(k)] * odd;
    }
  }
  // Inverse of a Hermitian spectrum given as n/2 + 1 bins; `out`: n reals (unscaled).
  void inverseReal(const std::complex<float> *in, float *out) {
    for (int k = 0; k < h; ++k) {
      const auto a = in[k], b = std::conj(in[h - k]);
      const auto even = a + b, odd = (a - b) * std::conj(split[size_t(k)]);
      const auto z = even + odd * std::complex<float>(0, 1);
      work[size_t(rev[size_t(k)])] = std::conj(z);
    }
    complexInPlace(work.data());
    for (int i = 0; i < h; ++i) { out[2 * i] = work[size_t(i)].real(); out[2 * i + 1] = -work[size_t(i)].imag(); }
  }
private:
  void complexInPlace(std::complex<float> *x) {
    for (int len = 2; len <= h; len <<= 1) {
      const int half = len >> 1, step = h / len;
      for (int i = 0; i < h; i += len)
        for (int j = 0; j < half; ++j) {
          const auto t = tw[size_t(j * step)] * x[i + j + half];
          x[i + j + half] = x[i + j] - t;
          x[i + j] += t;
        }
    }
  }
  int n, h;
  std::vector<std::complex<float>> tw, split;
  std::vector<int> rev;
  std::vector<std::complex<float>> work;
};

// ---- the resampling kernel: sinc times a Kaiser window, tabulated over [0, Taps] in input
// samples (scaled by the cutoff when decimating), read with linear interpolation.
constexpr int KernelTaps = 16, KernelSteps = 512;
const std::vector<float> &kernelTable() {
  static const std::vector<float> table = [] {
    auto bessel0 = [](double x) { double s = 1, t = 1; for (int k = 1; k < 30; ++k) { t *= (x / (2 * k)) * (x / (2 * k)); s += t; } return s; };
    const double beta = 8.6, norm = bessel0(beta);
    std::vector<float> t(size_t(KernelTaps * KernelSteps + 2));
    for (size_t i = 0; i < t.size(); ++i) {
      const double u = double(i) / KernelSteps;
      const double sinc = u < 1e-9 ? 1.0 : std::sin(Pi * u) / (Pi * u);
      const double r = u / KernelTaps;
      const double w = r >= 1 ? 0.0 : bessel0(beta * std::sqrt(1 - r * r)) / norm;
      t[i] = float(sinc * w);
    }
    return t;
  }();
  return table;
}
inline float kernel(const std::vector<float> &table, float u) {
  u = std::fabs(u) * KernelSteps;
  const int i = int(u);
  if (i >= KernelTaps * KernelSteps) return 0;
  const float f = u - float(i);
  return table[size_t(i)] + (table[size_t(i) + 1] - table[size_t(i)]) * f;
}

float sampleAt(const Pcm &p, int channel, long frame) {
  if (frame < 0 || frame >= long(p.frames())) return 0;
  const int16_t *s = p.data.data() + size_t(frame) * size_t(p.channels);
  if (channel >= 0) return float(s[std::min(channel, p.channels - 1)]) * (1.0f / 32768.0f);
  float sum = 0;
  for (int c = 0; c < p.channels; ++c) sum += float(s[c]);
  return sum * (1.0f / 32768.0f) / float(p.channels);
}

// Coefficient-of-variation regularity of intervals between successive times: 1 for a metronome.
double regularity(const std::vector<double> &times) {
  if (times.size() < 4) return 0;
  std::vector<double> d;
  for (size_t i = 1; i < times.size(); ++i) d.push_back(times[i] - times[i - 1]);
  const double mean = std::accumulate(d.begin(), d.end(), 0.0) / double(d.size());
  if (mean <= 0) return 0;
  double var = 0; for (double x : d) var += (x - mean) * (x - mean);
  const double cv = std::sqrt(var / double(d.size())) / mean;
  return clamp01(1.0 - cv / 0.6);
}
} // namespace

int Rng::weighted(const std::vector<double> &w) {
  double total = 0;
  for (double x : w) if (x > 0 && std::isfinite(x)) total += x;
  if (total <= 0) return -1;
  double r = uniform() * total;
  for (size_t i = 0; i < w.size(); ++i) {
    if (!(w[i] > 0) || !std::isfinite(w[i])) continue;
    if ((r -= w[i]) <= 0) return int(i);
  }
  for (size_t i = w.size(); i-- > 0;) if (w[i] > 0 && std::isfinite(w[i])) return int(i);
  return -1;
}

std::vector<float> resample(const Pcm &p, int channel, int rate, size_t fromFrame, size_t frames) {
  std::vector<float> out;
  if (!p.rate || !p.channels || rate <= 0) return out;
  const size_t total = p.frames();
  if (fromFrame >= total) return out;
  frames = std::min(frames, total - fromFrame);
  const double ratio = double(p.rate) / rate;                 // input frames per output frame
  const size_t count = size_t(double(frames) / ratio);
  out.resize(count);
  const auto &table = kernelTable();
  if (p.rate == rate) {
    for (size_t i = 0; i < count; ++i) out[i] = sampleAt(p, channel, long(fromFrame + i));
    return out;
  }
  const float cutoff = float(std::min(1.0, 1.0 / ratio)) * 0.97f;   // a little below Nyquist
  const int reach = int(std::ceil(KernelTaps / cutoff));
  // Fast path: mono-mix or channel read straight from the interleaved block.
  const int16_t *data = p.data.data();
  const long last = long(total) - 1;
  const int chans = p.channels;
  const int pick = channel >= 0 ? std::min(channel, chans - 1) : -1;
  const float scale = pick >= 0 ? 1.0f / 32768.0f : 1.0f / (32768.0f * float(chans));
  for (size_t i = 0; i < count; ++i) {
    const double t = double(fromFrame) + double(i) * ratio;
    const long centre = long(std::floor(t));
    const float frac = float(t - double(centre));
    float acc = 0;
    const long a = std::max(0L, centre - reach + 1), b = std::min(last, centre + reach);
    for (long k = a; k <= b; ++k) {
      const float w = kernel(table, (float(k - centre) - frac) * cutoff);
      const int16_t *s = data + size_t(k) * size_t(chans);
      float v;
      if (pick >= 0) v = float(s[pick]);
      else { int sum = 0; for (int c = 0; c < chans; ++c) sum += s[c]; v = float(sum); }
      acc += v * w;
    }
    out[i] = acc * cutoff * scale;
  }
  return out;
}

int Frames::index(double seconds) const {
  return std::clamp(int(std::lround(seconds / hop)), 0, std::max(0, count()));
}

Frames analyseFrames(const std::vector<float> &mono) {
  Frames f;
  if (mono.size() < size_t(FrameSize)) return f;
  const int n = int((mono.size() - size_t(FrameSize)) / size_t(HopSize)) + 1;
  for (auto *v : {&f.rms, &f.centroid, &f.bandwidth, &f.flatness, &f.flux, &f.harmonicity, &f.pitchHz, &f.salience, &f.grain}) v->assign(size_t(n), 0.0f);
  f.bands.assign(size_t(n), {});
  thread_local Fft fft(FrameSize);   // scratch buffers inside: one per worker thread
  static const std::vector<float> hann = [] {
    std::vector<float> w(FrameSize);
    for (int i = 0; i < FrameSize; ++i) w[size_t(i)] = float(0.5 - 0.5 * std::cos(2 * Pi * i / FrameSize));
    return w;
  }();
  const int bins = FrameSize / 2 + 1;
  const double binHz = double(AnalysisRate) / FrameSize;
  static const std::array<double, Bands + 1> edges{50, 150, 300, 600, 1000, 1800, 3400, 6000, 10000};
  std::array<int, Bands + 1> edgeBin;
  for (int b = 0; b <= Bands; ++b) edgeBin[size_t(b)] = std::min(bins - 1, int(edges[size_t(b)] / binHz + 0.5));
  const int lagMin = AnalysisRate / 1000, lagMax = AnalysisRate / 50;   // 50 .. 1000 Hz
  std::vector<float> frame(FrameSize), mag(static_cast<size_t>(bins)), prev(static_cast<size_t>(bins), 0.0f), acf(FrameSize);
  std::vector<std::complex<float>> spec(static_cast<size_t>(bins)), power(static_cast<size_t>(bins));
  for (int i = 0; i < n; ++i) {
    const float *x = mono.data() + size_t(i) * HopSize;
    double sq = 0;
    for (int k = 0; k < FrameSize; ++k) { sq += double(x[k]) * x[k]; frame[size_t(k)] = x[k] * hann[size_t(k)]; }
    const double rms = std::sqrt(sq / FrameSize);
    f.rms[size_t(i)] = float(rms);
    {
      double dsq = 0, top = 0;
      for (int k = 1; k < FrameSize; ++k) { const double d = double(x[k]) - x[k - 1]; dsq += d * d; top = std::max(top, std::fabs(d)); }
      const double drms = std::sqrt(dsq / (FrameSize - 1));
      f.grain[size_t(i)] = drms > 1e-7 ? float(top / drms) : 0.0f;
    }
    fft.real(frame.data(), spec.data());
    double sum = 0, weighted = 0, logSum = 0, pSum = 0, flux = 0;
    for (int k = 0; k < bins; ++k) {
      const float m = std::abs(spec[size_t(k)]);
      mag[size_t(k)] = m;
      sum += m; weighted += m * k * binHz;
      const double p = double(m) * m + 1e-12;
      pSum += p; logSum += std::log(p);
      const float c = std::sqrt(m), d = c - prev[size_t(k)];
      if (d > 0) flux += d;
      prev[size_t(k)] = c;
      power[size_t(k)] = {float(p), 0};
    }
    if (sum > 1e-9) {
      const double centroid = weighted / sum;
      double spread = 0;
      for (int k = 0; k < bins; ++k) { const double d = k * binHz - centroid; spread += d * d * mag[size_t(k)]; }
      f.centroid[size_t(i)] = float(centroid);
      f.bandwidth[size_t(i)] = float(std::sqrt(spread / sum));
      f.flatness[size_t(i)] = float(std::exp(logSum / bins) / (pSum / bins));
    }
    f.flux[size_t(i)] = float(flux / bins);
    double bandTotal = 0;
    for (int b = 0; b < Bands; ++b) {
      double e = 0;
      for (int k = edgeBin[size_t(b)]; k < edgeBin[size_t(b) + 1]; ++k) e += double(mag[size_t(k)]) * mag[size_t(k)];
      f.bands[size_t(i)][size_t(b)] = float(e);
      bandTotal += e;
    }
    if (bandTotal > 0) for (auto &e : f.bands[size_t(i)]) e = float(e / bandTotal);
    // Pitch: the autocorrelation (inverse transform of the power spectrum), normalised by lag 0.
    if (rms > 1e-4) {
      fft.inverseReal(power.data(), acf.data());
      const float zero = acf[0];
      if (zero > 0) {
        int best = -1; float bestValue = 0;
        // Bias against octave errors: the first lag that comes within 90% of the global peak wins.
        float global = 0;
        for (int L = lagMin; L <= lagMax; ++L) global = std::max(global, acf[size_t(L)]);
        for (int L = lagMin + 1; L < lagMax; ++L) {
          const float v = acf[size_t(L)];
          if (v >= acf[size_t(L) - 1] && v >= acf[size_t(L) + 1] && v >= 0.9f * global) { best = L; bestValue = v; break; }
        }
        if (best > 0) {
          const float a = acf[size_t(best) - 1], b = acf[size_t(best)], c = acf[size_t(best) + 1];
          const float denom = a - 2 * b + c;
          const float shift = std::fabs(denom) > 1e-12f ? 0.5f * (a - c) / denom : 0.0f;
          // Correct for the window's own autocorrelation taper at this lag.
          const float taper = 1.0f - float(best) / FrameSize;
          const float sal = std::min(1.0f, bestValue / zero / std::max(0.3f, taper));
          f.salience[size_t(i)] = sal;
          f.pitchHz[size_t(i)] = float(AnalysisRate / (best + shift));
          f.harmonicity[size_t(i)] = sal;
        }
      }
    }
  }
  return f;
}

std::vector<double> detectOnsets(const std::vector<float> &flux, double hop) {
  std::vector<double> onsets;
  const int n = int(flux.size());
  if (n < 5) return onsets;
  const int window = std::max(3, int(0.25 / hop));
  const int minGap = std::max(1, int(0.05 / hop));
  // Detection function smoothed a little, against a moving median plus a fraction of its spread.
  std::vector<float> d(static_cast<size_t>(n));
  for (int i = 0; i < n; ++i) d[size_t(i)] = (flux[size_t(std::max(0, i - 1))] + 2 * flux[size_t(i)] + flux[size_t(std::min(n - 1, i + 1))]) * 0.25f;
  std::vector<double> sorted(d.begin(), d.end());
  const double global = percentile(sorted, 0.5) * 0.5 + 1e-6;
  int last = -minGap;
  std::vector<double> local;
  for (int i = 1; i + 1 < n; ++i) {
    if (!(d[size_t(i)] > d[size_t(i) - 1] && d[size_t(i)] >= d[size_t(i) + 1])) continue;
    local.clear();
    for (int k = std::max(0, i - window); k <= std::min(n - 1, i + window); ++k) local.push_back(d[size_t(k)]);
    const double med = percentile(local, 0.5), hi = percentile(local, 0.9);
    const double threshold = med + 0.5 * (hi - med) + global;
    if (d[size_t(i)] > threshold && i - last >= minGap) { onsets.push_back(i * hop); last = i; }
  }
  return onsets;
}

double rhythmicity(const float *flux, int n, double hop, const std::vector<double> &onsets, double duration) {
  if (n < 16 || duration <= 0) return 0;
  const int lagMin = std::max(1, int(0.25 / hop)), lagMax = std::min(n / 2, int(2.0 / hop));   // 30 .. 240 BPM
  if (lagMax <= lagMin + 2) return 0;
  double mean = 0; for (int i = 0; i < n; ++i) mean += flux[i];
  mean /= n;
  std::vector<double> x(static_cast<size_t>(n));
  double zero = 0;
  for (int i = 0; i < n; ++i) { x[size_t(i)] = flux[i] - mean; zero += x[size_t(i)] * x[size_t(i)]; }
  if (zero <= 1e-12) return 0;
  auto acf = [&](int L) { double s = 0; for (int i = 0; i + L < n; ++i) s += x[size_t(i)] * x[size_t(i + L)]; return s / zero * double(n) / double(n - L); };
  int bestLag = 0; double best = 0;
  for (int L = lagMin; L <= lagMax; ++L) {
    const double v = acf(L);
    if (v > best) { best = v; bestLag = L; }
  }
  const double pulse = clamp01(best / 0.6);
  const double metrical = bestLag && 2 * bestLag < n - 4 ? clamp01(acf(2 * bestLag) / 0.5) : 0.0;
  const double reg = regularity(onsets);
  // The event guard: a periodicity needs events to carry it; a few onsets cannot make a pulse.
  const double rate = double(onsets.size()) / duration;
  const double guard = clamp01((double(onsets.size()) - 2.0) / 4.0) * ramp(rate, 0.3, 1.0);
  return clamp01((0.55 * pulse + 0.20 * metrical + 0.25 * reg) * guard);
}

double speechLikelihood(const Frames &f, int from, int to) {
  from = std::max(0, from); to = std::min(f.count(), to);
  const int n = to - from;
  if (n < 16) return 0;
  // Syllabic modulation: energy of the level envelope between 2 and 8 Hz against 0.5 .. 20 Hz.
  std::vector<double> env(static_cast<size_t>(n));
  double mean = 0;
  for (int i = 0; i < n; ++i) { env[size_t(i)] = std::sqrt(double(f.rms[size_t(from + i)])); mean += env[size_t(i)]; }
  mean /= n;
  double var = 0;
  for (auto &e : env) { e -= mean; var += e * e; }
  // Speech swings its level hard at the syllable rate; beating and tremolo only ripple it.
  const double depth = mean > 0 ? std::sqrt(var / n) / mean : 0;
  const double frameRate = 1.0 / f.hop;
  double syllabic = 0, all = 0;
  for (double hz = 0.5; hz <= std::min(20.0, frameRate / 2 - 0.5); hz += 0.5) {
    double re = 0, im = 0, c = 1, si = 0;
    const double w = 2 * Pi * hz / frameRate, cw = std::cos(w), sw = std::sin(w);
    for (int i = 0; i < n; ++i) {
      re += env[size_t(i)] * c; im += env[size_t(i)] * si;
      const double nc = c * cw - si * sw; si = si * cw + c * sw; c = nc;
    }
    const double e = re * re + im * im;
    all += e;
    if (hz >= 2 && hz <= 8) syllabic += e;
  }
  const double modulation = all > 0 ? syllabic / all : 0;
  // Voicing: speech is voiced roughly half the time, in the voice's register, with a moving pitch.
  std::vector<double> level;
  for (int i = from; i < to; ++i) level.push_back(toDB(f.rms[size_t(i)]));
  const double floorDB = percentile(level, 0.9) - 35;
  int sounding = 0, voiced = 0;
  std::vector<double> pitches;
  for (int i = from; i < to; ++i) {
    if (toDB(f.rms[size_t(i)]) < floorDB) continue;
    ++sounding;
    const double p = f.pitchHz[size_t(i)];
    if (f.salience[size_t(i)] > 0.45f && p > 70 && p < 420) { ++voiced; pitches.push_back(std::log2(p)); }
  }
  if (sounding < 8) return 0;
  const double vf = double(voiced) / sounding;
  const double silence = 1.0 - double(sounding) / n;
  double spread = 0;
  if (pitches.size() > 4) {
    const double m = std::accumulate(pitches.begin(), pitches.end(), 0.0) / double(pitches.size());
    for (double p : pitches) spread += (p - m) * (p - m);
    spread = std::sqrt(spread / double(pitches.size()));
  }
  const double voicing = peak(vf, 0.55, 0.45);
  const double contour = peak(spread, 0.3, 0.3);
  const double gaps = peak(silence, 0.18, 0.25);
  return clamp01((0.40 * ramp(modulation, 0.15, 0.5) + 0.25 * voicing + 0.20 * contour + 0.15 * gaps) * ramp(depth, 0.08, 0.3));
}

double pitchStability(const Frames &f, int from, int to) {
  from = std::max(0, from); to = std::min(f.count(), to);
  int pairs = 0, steady = 0; double sal = 0; int voiced = 0;
  for (int i = from; i < to; ++i) {
    if (f.salience[size_t(i)] < 0.5f || f.pitchHz[size_t(i)] <= 0) continue;
    sal += f.salience[size_t(i)]; ++voiced;
    if (i > from && f.salience[size_t(i) - 1] >= 0.5f && f.pitchHz[size_t(i) - 1] > 0) {
      ++pairs;
      if (std::fabs(std::log2(f.pitchHz[size_t(i)] / f.pitchHz[size_t(i) - 1])) < 0.03) ++steady;
    }
  }
  if (!pairs || to <= from) return 0;
  return clamp01(double(steady) / pairs * (sal / voiced) * (double(voiced) / (to - from) * 1.5));
}

std::array<double, 10> Descriptors::vector() const {
  return {clamp01((rmsDB + 60) / 60), clamp01(std::log2(std::max(centroid, 100.0) / 100.0) / std::log2(80.0)),
          clamp01(bandwidth / 4000), clamp01(flatness * 2), clamp01(harmonicity), clamp01(dynamicRange / 40),
          clamp01(pitchStability), clamp01(timbralChange), clamp01(transientDensity / 8), clamp01(rhythmicity)};
}

Descriptors aggregate(const Frames &f, int from, int to, const std::vector<double> &onsets, double duration) {
  Descriptors d;
  from = std::max(0, from); to = std::min(f.count(), to);
  d.duration = duration;
  const int n = to - from;
  if (n <= 0) return d;
  std::vector<double> level(static_cast<size_t>(n));
  double sq = 0;
  for (int i = 0; i < n; ++i) { const double r = f.rms[size_t(from + i)]; sq += r * r; level[size_t(i)] = toDB(r); }
  d.rmsDB = toDB(std::sqrt(sq / n));
  // Silence is relative (32 dB under the loud end) and absolute (-62 dBFS), whichever is higher.
  const double loud = percentile(level, 0.9);
  const double floorDB = std::max(loud - 32, -62.0);
  int silent = 0;
  std::vector<double> soundingDB;
  double wsum = 0, cen = 0, bw = 0, flat = 0, harm = 0, change = 0;
  int changes = 0;
  for (int i = from; i < to; ++i) {
    const double db = level[size_t(i - from)];
    if (db < floorDB) { ++silent; continue; }
    soundingDB.push_back(db);
    const double w = f.rms[size_t(i)];
    wsum += w; cen += w * f.centroid[size_t(i)]; bw += w * f.bandwidth[size_t(i)];
    flat += w * f.flatness[size_t(i)]; harm += w * f.harmonicity[size_t(i)];
    if (i > from && level[size_t(i - from - 1)] >= floorDB) {
      double dist = 0;
      for (int b = 0; b < Bands; ++b) dist += std::fabs(f.bands[size_t(i)][size_t(b)] - f.bands[size_t(i) - 1][size_t(b)]);
      const double c0 = std::max(50.0f, f.centroid[size_t(i) - 1]), c1 = std::max(50.0f, f.centroid[size_t(i)]);
      change += 0.5 * dist + 0.5 * std::min(1.0, std::fabs(std::log2(c1 / c0)));
      ++changes;
    }
  }
  d.silence = double(silent) / n;
  {
    // Lulls: a field recording never falls silent between its drips, but the floor sits well under them.
    const double top = percentile(level, 0.95);
    int under = 0; for (double db : level) under += db < top - 15;
    d.lull = double(under) / n;
  }
  {
    double g = 0; int k = 0;
    for (int i = from; i < to; ++i) if (level[size_t(i - from)] >= floorDB) { g += f.grain[size_t(i)]; ++k; }
    d.grain = k ? g / k : 0;
  }
  if (wsum > 0) { d.centroid = cen / wsum; d.bandwidth = bw / wsum; d.flatness = flat / wsum; d.harmonicity = harm / wsum; }
  if (soundingDB.size() > 2) d.dynamicRange = percentile(soundingDB, 0.95) - percentile(soundingDB, 0.1);
  d.noisiness = clamp01(0.5 * clamp01(d.flatness * 2.5) + 0.5 * (1 - d.harmonicity));
  d.pitchStability = pitchStability(f, from, to);
  // Per-frame change is small: 0.25 per frame is already a restless sound.
  d.timbralChange = changes ? clamp01(change / changes / 0.25) : 0;
  std::vector<double> inside;
  const double t0 = from * f.hop, t1 = to * f.hop;
  for (double t : onsets) if (t >= t0 && t < t1) inside.push_back(t);
  d.transientDensity = duration > 0 ? double(inside.size()) / duration : 0;
  d.onsetRegularity = regularity(inside);
  d.rhythmicity = rhythmicity(f.flux.data() + from, n, f.hop, inside, duration);
  // Pitch hold: how much of the pitched sound sits on one pitch class. A drone holds its note; a
  // melody, however slow, moves on. Octaves count as the same note (pitch trackers jump octaves).
  {
    std::array<int, 24> hist{};
    int voiced = 0;
    for (int i = from; i < to; ++i) {
      if (f.salience[size_t(i)] < 0.5f || f.pitchHz[size_t(i)] <= 0) continue;
      double pc = std::fmod(12 * std::log2(f.pitchHz[size_t(i)] / 440.0) + 1200, 12.0);
      ++hist[size_t(int(pc * 2) % 24)];
      ++voiced;
    }
    int best = 0;
    for (int b = 0; b < 24; ++b) best = std::max(best, hist[size_t(b)] + hist[size_t((b + 1) % 24)]);
    d.pitchHold = voiced >= 8 ? double(best) / voiced : 0;
    const int sounding = n - silent;
    d.voiced = sounding > 0 ? double(voiced) / sounding : 0;
  }
  // Flicker: the sounding frames' level against its own moving average over about a second.
  {
    const int half = std::max(2, int(0.5 / f.hop));
    double sum = 0; int count = 0;
    for (int i = from; i < to; ++i) {
      const double db = level[size_t(i - from)];
      if (db < floorDB) continue;
      double avg = 0; int k = 0;
      for (int j = std::max(from, i - half); j < std::min(to, i + half + 1); ++j)
        if (level[size_t(j - from)] >= floorDB) { avg += level[size_t(j - from)]; ++k; }
      avg /= k;
      sum += (db - avg) * (db - avg); ++count;
    }
    d.flicker = count ? std::sqrt(sum / count) : 0;
  }
  // Drift: the spectrum's balance (8 bands, in dB) block by block; the spread of each band across
  // the blocks, averaged. One sound throughout stays near 1 dB; music that moves on goes past 4.
  {
    const double blockSeconds = std::clamp(duration / 4, 0.5, 1.0);
    const int per = std::max(2, int(std::lround(blockSeconds / f.hop)));
    std::vector<std::array<double, Bands>> blocks;
    for (int b0 = from; b0 + per <= to; b0 += per) {
      std::array<double, Bands> mean{};
      int sounding = 0;
      for (int i = b0; i < b0 + per; ++i) {
        if (level[size_t(i - from)] < floorDB) continue;
        for (int b = 0; b < Bands; ++b) mean[size_t(b)] += f.bands[size_t(i)][size_t(b)];
        ++sounding;
      }
      if (sounding * 2 < per) continue;
      for (auto &m : mean) m = 10 * std::log10(m / sounding + 1e-3);
      blocks.push_back(mean);
    }
    if (blocks.size() >= 2) {
      double spread = 0;
      for (int b = 0; b < Bands; ++b) {
        double mu = 0; for (auto &k : blocks) mu += k[size_t(b)];
        mu /= double(blocks.size());
        double var = 0; for (auto &k : blocks) var += (k[size_t(b)] - mu) * (k[size_t(b)] - mu);
        spread += std::sqrt(var / double(blocks.size()));
      }
      d.drift = spread / Bands;
    }
  }
  return d;
}

// ---- MUSIC
const char *characterName(Character c) {
  static const char *names[] = {"ANY", "DRONE", "TEXTURE", "NOISE", "SPARSE", "PITCHED"};
  return c < Character::Count ? names[size_t(c)] : "?";
}

// Each character's test (docs/HARVESTER.md lists the same numbers). Calibrated on real recordings
// of each kind with tools/harvest_probe.
namespace {
struct Limits {
  // DRONE: a held note (tanpura, organ, hum): no attacks to speak of, one pitch class most of the time.
  double droneSilence = 0.03, droneOnsets = 0.8, droneVoiced = 0.7, droneHold = 0.5, droneHarmonic = 0.55, droneFlicker = 2.0, droneDrift = 2.5;
  // TEXTURE: continuous, no tune, the same surface throughout, busy in detail.
  double textureSilence = 0.15, textureDrift = 4.5, texturePitch = 0.55, textureHarmonic = 0.75;
  double textureGrain = 4.3, textureFlicker = 2.0, textureOnsets = 2.5;
  // ... or smooth but moving: a sound mass whose colour keeps changing, with no line in it.
  double textureMovingDrift = 2.0, textureMovingPitch = 0.4, textureMovingHarmonic = 0.6;
  // NOISE: continuous, unpitched, broadband and steady (a busy one is TEXTURE).
  double noiseNoisiness = 0.42, noiseHarmonic = 0.3, noisePitch = 0.1, noiseSilence = 0.05, noiseFlicker = 1.3, noiseGrain = 4.3;
  // SPARSE: events with lulls (silence, or a floor 15 dB down) between them.
  double sparseLullLo = 0.4, sparseLullHi = 0.9, sparseOnsetsLo = 0.12, sparseOnsetsHi = 2.5, sparseSilenceHi = 0.8;
  // PITCHED
  double pitchedVoiced = 0.5, pitchedHarmonic = 0.65, pitchedStability = 0.55, pitchedNoisiness = 0.45;
};
constexpr Limits L{};
} // namespace

bool characterFits(Character c, const Descriptors &d) {
  switch (c) {
  case Character::Any: return true;
  case Character::Drone:
    return d.silence <= L.droneSilence && d.transientDensity <= L.droneOnsets && d.voiced >= L.droneVoiced && d.pitchHold >= L.droneHold &&
           d.harmonicity >= L.droneHarmonic && d.flicker <= L.droneFlicker && d.drift <= L.droneDrift;
  case Character::Texture:
    return d.silence <= L.textureSilence && d.drift <= L.textureDrift && d.pitchStability <= L.texturePitch &&
           d.harmonicity <= L.textureHarmonic &&
           (d.grain >= L.textureGrain || d.flicker >= L.textureFlicker || d.transientDensity >= L.textureOnsets ||
            (d.drift >= L.textureMovingDrift && d.pitchStability <= L.textureMovingPitch && d.harmonicity <= L.textureMovingHarmonic));
  case Character::Noise:
    return d.silence <= L.noiseSilence && d.noisiness >= L.noiseNoisiness && d.harmonicity <= L.noiseHarmonic &&
           d.pitchStability <= L.noisePitch && d.flicker <= L.noiseFlicker && d.grain < L.noiseGrain;
  case Character::Sparse:
    return d.lull >= L.sparseLullLo && d.lull <= L.sparseLullHi && d.silence <= L.sparseSilenceHi &&
           d.transientDensity >= L.sparseOnsetsLo && d.transientDensity <= L.sparseOnsetsHi;
  case Character::Pitched:
    return d.voiced >= L.pitchedVoiced && d.harmonicity >= L.pitchedHarmonic && d.pitchStability >= L.pitchedStability &&
           d.noisiness <= L.pitchedNoisiness;
  default: return false;
  }
}

std::string characterMisses(Character c, const Descriptors &d) {
  std::string m;
  auto miss = [&](bool fail, const char *what) { if (fail) m += std::string(m.empty() ? "" : " ") + what; };
  switch (c) {
  case Character::Drone:
    miss(d.silence > L.droneSilence, "silence"); miss(d.transientDensity > L.droneOnsets, "onsets"); miss(d.voiced < L.droneVoiced, "voiced");
    miss(d.pitchHold < L.droneHold, "hold"); miss(d.harmonicity < L.droneHarmonic, "harm"); miss(d.flicker > L.droneFlicker, "flicker");
    miss(d.drift > L.droneDrift, "drift"); break;
  case Character::Texture:
    miss(d.silence > L.textureSilence, "silence"); miss(d.drift > L.textureDrift, "drift"); miss(d.pitchStability > L.texturePitch, "pitch");
    miss(d.harmonicity > L.textureHarmonic, "harm");
    miss(!(d.grain >= L.textureGrain || d.flicker >= L.textureFlicker || d.transientDensity >= L.textureOnsets ||
           (d.drift >= L.textureMovingDrift && d.pitchStability <= L.textureMovingPitch && d.harmonicity <= L.textureMovingHarmonic)), "calm"); break;
  case Character::Noise:
    miss(d.silence > L.noiseSilence, "silence"); miss(d.noisiness < L.noiseNoisiness, "noisy"); miss(d.harmonicity > L.noiseHarmonic, "harm");
    miss(d.pitchStability > L.noisePitch, "pitch"); miss(d.flicker > L.noiseFlicker, "flicker"); miss(d.grain >= L.noiseGrain, "grain"); break;
  case Character::Sparse:
    miss(d.lull < L.sparseLullLo || d.lull > L.sparseLullHi, "lull"); miss(d.silence > L.sparseSilenceHi, "silence");
    miss(d.transientDensity < L.sparseOnsetsLo || d.transientDensity > L.sparseOnsetsHi, "onsets"); break;
  case Character::Pitched:
    miss(d.voiced < L.pitchedVoiced, "voiced"); miss(d.harmonicity < L.pitchedHarmonic, "harm"); miss(d.pitchStability < L.pitchedStability, "pitch");
    miss(d.noisiness > L.pitchedNoisiness, "noisy"); break;
  default: break;
  }
  return m;
}

double characterScore(Character c, const Descriptors &d) {
  // How far inside its test a region sits: the more squarely, the likelier it is drawn.
  switch (c) {
  case Character::Drone:
    return 0.4 * ramp(d.pitchHold, L.droneHold, 1.0) + 0.3 * ramp(d.flicker, L.droneFlicker, 0.3) + 0.3 * ramp(d.drift, L.droneDrift, 0.5);
  case Character::Texture:
    return 0.4 * ramp(d.drift, L.textureDrift, 0.5) +
           0.6 * std::max({ramp(d.grain, 3.5, 9.0), ramp(d.flicker, 1.2, 4.0), ramp(d.transientDensity, 1.5, 6.0)});
  case Character::Noise:
    return 0.5 * ramp(d.noisiness, L.noiseNoisiness, 0.85) + 0.5 * ramp(d.flicker, L.noiseFlicker, 0.3);
  case Character::Sparse:
    return 0.6 * peak(d.lull, 0.65, 0.3) + 0.4 * peak(d.transientDensity, 0.6, 1.5);
  case Character::Pitched:
    return 0.5 * ramp(d.harmonicity, L.pitchedHarmonic, 0.95) + 0.5 * ramp(d.pitchStability, L.pitchedStability, 0.95);
  default: return 1;
  }
}

namespace {
// Within [lo, hi]: the desktop's weighted buckets (2-5 s: 0.15, 5-15: 0.55, 15-30: 0.25, 30-60: 0.05),
// each cut to the range, so the spread keeps its shape inside any MIN and MAX.
double drawLength(double lo, double hi, Rng &rng) {
  if (hi < lo) std::swap(lo, hi);
  if (hi - lo < 0.05) return lo;
  static const double from[] = {0, 5, 15, 30}, to[] = {5, 15, 30, 1e9}, weight[] = {0.15, 0.55, 0.25, 0.05};
  std::vector<double> w(4);
  for (int b = 0; b < 4; ++b) {
    const double a = std::max(lo, from[b]), z = std::min(hi, to[b]);
    w[size_t(b)] = z > a ? weight[b] * (z - a) / std::min(to[b] - from[b], 30.0) : 0;
  }
  const int b = rng.weighted(w);
  if (b < 0) return rng.range(lo, hi);
  return rng.range(std::max(lo, from[b]), std::min(hi, to[b]));
}
} // namespace

std::vector<Region> musicRegions(const Frames &f, const std::vector<double> &onsets, double duration,
                                 const MusicSettings &s, Rng &rng, int maximum) {
  std::vector<Region> out;
  if (f.count() < 8 || duration < 2) return out;
  int beats = 0, talk = 0;
  for (int i = 0; i < maximum; ++i) {
    Region r;
    const double len = std::min(drawLength(s.minSeconds, s.maxSeconds, rng), duration);
    if (len < std::min(1.0, s.minSeconds) || len < s.minSeconds - 0.01) continue;
    double start = rng.range(0, duration - len);
    // Enter on an attack when one is close: a clean first beat beats a clipped one.
    auto near = std::lower_bound(onsets.begin(), onsets.end(), start);
    if (near != onsets.end() && *near - start < 0.15) start = std::max(0.0, *near - 0.01);
    r.start = start; r.end = std::min(duration, start + len);
    const int a = f.index(r.start), b = f.index(r.end);
    if (b - a < 8) continue;
    r.d = aggregate(f, a, b, onsets, r.end - r.start);
    // The common gates: no beat, not mostly silent (SPARSE wants silence, within its own limit),
    // not too quiet, not trivial, not speech. Then the character's own test.
    // Melodies and electroacoustic gestures move in time without a beat: PITCHED and TEXTURE refuse
    // only a clear one (songs read 0.67 and up).
    const bool loose = s.character == Character::Pitched || s.character == Character::Texture;
    const bool pulsed = r.d.rhythmicity > (loose ? LoosePulseLimit : PulseLimit);
    const bool quiet = (s.character == Character::Sparse ? r.d.silence > 0.8 : r.d.silence > 0.40) || r.d.rmsDB < -52;
    const bool trivial = r.d.dynamicRange < 1.0 && r.d.timbralChange < 0.02 && r.d.flatness < 0.01;
    const bool speech = speechLikelihood(f, a, b) > 0.68;
    r.qualified = !pulsed && !quiet && !trivial && !speech && characterFits(s.character, r.d);
    // Sound that sits at a usable level weighs a little more than sound at the bottom.
    r.score = clamp01(characterScore(s.character, r.d)) * lerp(0.6, 1.0, ramp(r.d.rmsDB, -48, -24));
    beats += pulsed; talk += speech;
    out.push_back(r);
  }
  // A recording that mostly has a beat, or is a good deal talk, is not used at all: its few quiet
  // or wordless moments are not what was asked for.
  // And a recording that is that CHARACTER only for a moment (one held chord at a rock concert) is
  // not that character: at least one region in sixteen must pass.
  int passed = 0; for (auto &r : out) passed += r.qualified;
  if (!out.empty() && (beats * 2 > int(out.size()) || talk * 4 > int(out.size()) || passed * 16 < int(out.size())))
    for (auto &r : out) r.qualified = false;
  return out;
}

int drawRegion(const std::vector<Region> &regions, const std::vector<std::array<double, 10>> &chosen, Rng &rng) {
  // Among the regions that passed, the better fits are likelier (score squared), and a region
  // close to one already in this harvest is pushed back, so a harvest does not repeat itself.
  std::vector<double> w(regions.size(), 0);
  for (size_t i = 0; i < regions.size(); ++i) {
    if (!regions[i].qualified) continue;
    const auto v = regions[i].d.vector();
    double penalty = 0;
    for (const auto &c : chosen) {
      double dist = 0;
      for (size_t k = 0; k < v.size(); ++k) dist += (v[k] - c[k]) * (v[k] - c[k]);
      dist = std::sqrt(dist / double(v.size()));
      if (dist < 0.35) penalty = std::max(penalty, 1.0 - dist / 0.35);
    }
    const double base = 0.2 + 0.8 * clamp01(regions[i].score);
    w[i] = base * base * (1.0 - 0.95 * penalty);
  }
  return rng.weighted(w);
}

std::vector<Region> oneShotRegions(const std::vector<float> &mono, const Frames &f, const std::vector<double> &onsets,
                                   double minSeconds, double maxSeconds) {
  std::vector<Region> out;
  if (f.count() < 4 || mono.size() < size_t(AnalysisRate / 10)) return out;
  // Analysis frames are 93 ms long, too blunt for an attack: everything here is measured on the
  // samples, in 10 ms blocks.
  const size_t block = AnalysisRate / 100, blocks = mono.size() / block;
  std::vector<double> level(blocks);
  for (size_t b = 0; b < blocks; ++b) {
    double sq = 0;
    for (size_t i = b * block; i < (b + 1) * block; ++i) sq += double(mono[i]) * mono[i];
    level[b] = 10 * std::log10(sq / block + 1e-12);
  }
  auto rmsDB = [&](double from, double to) {
    const size_t a = size_t(std::max(0.0, from) * AnalysisRate), z = std::min(mono.size(), size_t(std::max(0.0, to) * AnalysisRate));
    if (z <= a) return -120.0;
    double sq = 0; for (size_t i = a; i < z; ++i) sq += double(mono[i]) * mono[i];
    return 10 * std::log10(sq / double(z - a) + 1e-12);
  };
  // Each onset located to the sample: the first sample past a tenth of the peak that follows it
  // (an onset frame's window reaches up to 93 ms past its start). A sound file that starts at once
  // has its attack at 0.
  std::vector<double> times = onsets;
  if (level[0] > -50) times.insert(times.begin(), 0.0);
  std::vector<double> attacks;
  for (double t : times) {
    const size_t s0 = size_t(std::max(0.0, t - 0.01) * AnalysisRate), s1 = std::min(mono.size(), size_t((t + double(FrameSize) / AnalysisRate + 0.03) * AnalysisRate));
    float top = 0;
    for (size_t i = s0; i < s1; ++i) top = std::max(top, std::fabs(mono[i]));
    if (top <= 0) continue;
    size_t first = s0;
    while (first < s1 && std::fabs(mono[first]) < 0.1f * top) ++first;
    const double at = double(first) / AnalysisRate;
    if (attacks.empty() || at - attacks.back() > 0.03) attacks.push_back(at);
  }
  const double duration = double(mono.size()) / AnalysisRate;
  for (size_t k = 0; k < attacks.size(); ++k) {
    const double at = attacks[k];
    const double before = at < 0.004 ? -120.0 : rmsDB(at - 0.05, at - 0.003), hit = rmsDB(at, at + 0.03);
    const double isolation = hit - before;
    if (hit < -45 || isolation < 12) continue;
    const double start = std::max(0.0, at - 0.002);
    const double next = k + 1 < attacks.size() ? attacks[k + 1] - 0.005 : duration;
    // The natural end: the 10 ms level 45 dB under the loudest block of the hit.
    double loudest = -120, natural = -1;
    for (size_t b = size_t(at * 100); b < blocks && double(b) / 100 < next; ++b) {
      loudest = std::max(loudest, level[b]);
      if (double(b) / 100 > at + 0.02 && level[b] < loudest - 45) { natural = double(b + 1) / 100; break; }
    }
    const bool decayed = natural > 0 && natural <= next;
    double end = decayed ? natural : next;
    if (end - start < minSeconds) {
      // Shorter than MIN: the tail may run on in silence, never into the next sound.
      if (start + minSeconds > next + 1e-6) continue;
      end = start + minSeconds;
    }
    end = std::min({end, start + maxSeconds, duration});
    if (end - start < std::min(minSeconds, 0.05)) continue;
    Region r;
    r.start = start; r.end = end;
    const int fa = f.index(start), fb = std::max(fa + 1, f.index(end));
    r.d = aggregate(f, fa, fb, onsets, end - start);
    r.qualified = true;
    // Clean attacks that die away on their own are the best one-shots.
    r.score = 0.6 * ramp(isolation, 12, 36) + 0.4 * (decayed ? 1.0 : 0.4);
    out.push_back(r);
  }
  return out;
}

// ---- VOICES
const char *voiceLengthName(VoiceLength l) {
  static const char *names[] = {"WORDS", "SENTENCE", "PASSAGE", "MIXED"};
  return l < VoiceLength::Count ? names[size_t(l)] : "?";
}

namespace {
// Speech-band level in 10 ms steps, and its floor and top.
struct Levels { std::vector<double> db; double lo = 0, hi = 0; };
Levels speechLevels(const std::vector<float> &mono) {
  Levels L;
  const int step = AnalysisRate / 100;
  const size_t n = mono.size() / size_t(step);
  if (n < 20) return L;
  // Speech band only (a crude 100 Hz .. 4 kHz band-pass), so hum and hiss do not read as voice.
  std::vector<double> db(n);
  float lp = 0, hp = 0, prev = 0;
  const float aLow = float(std::exp(-2 * Pi * 4000.0 / AnalysisRate)), aHigh = float(std::exp(-2 * Pi * 100.0 / AnalysisRate));
  for (size_t i = 0; i < n; ++i) {
    double sq = 0;
    for (int k = 0; k < step; ++k) {
      const float x = mono[i * size_t(step) + size_t(k)];
      lp = x + aLow * (lp - x);
      hp = aHigh * (hp + lp - prev); prev = lp;
      sq += double(hp) * hp;
    }
    db[i] = 10 * std::log10(sq / step + 1e-12);
  }
  L.lo = percentile(db, 0.10); L.hi = percentile(db, 0.95);
  L.db = std::move(db);
  return L;
}
} // namespace

std::vector<uint8_t> voiceActivity(const std::vector<float> &mono, double &stepSeconds) {
  stepSeconds = double(AnalysisRate / 100) / AnalysisRate;
  const Levels L = speechLevels(mono);
  const size_t n = L.db.size();
  std::vector<uint8_t> mask(n, 0);
  const double lo = L.lo, hi = L.hi;
  const auto &db = L.db;
  if (n < 20 || hi - lo < 12) return mask;              // no pauses to speak of
  const double threshold = std::max(lo + 6, lo + 0.35 * (hi - lo));
  for (size_t i = 0; i < n; ++i) mask[i] = db[i] > threshold;
  // Bridge holes shorter than 80 ms (stops, plosives), then drop blips shorter than 50 ms.
  auto runs = [&](uint8_t value, size_t shortest, uint8_t fill) {
    size_t i = 0;
    while (i < n) {
      if (mask[i] != value) { ++i; continue; }
      size_t j = i; while (j < n && mask[j] == value) ++j;
      if (i > 0 && j < n && j - i < shortest) std::fill(mask.begin() + long(i), mask.begin() + long(j), fill);
      i = j;
    }
  };
  runs(0, 8, 1);
  runs(1, 5, 0);
  return mask;
}

std::vector<Phrase> speechPhrases(const std::vector<float> &mono, const Frames &f, VoiceLength length, Rng &rng) {
  std::vector<Phrase> out;
  double step = 0;
  const auto mask = voiceActivity(mono, step);
  const Levels levels = speechLevels(mono);
  const size_t n = mask.size();
  if (n < 50) return out;
  // Speech runs, each with the pause before and after it.
  struct Run { double start, end, before, after; };
  std::vector<Run> runs;
  for (size_t i = 0; i < n;) {
    if (!mask[i]) { ++i; continue; }
    size_t j = i; while (j < n && mask[j]) ++j;
    runs.push_back({double(i) * step, double(j) * step, 0, 0});
    i = j;
  }
  if (runs.size() < 2) return out;
  for (size_t r = 0; r < runs.size(); ++r) {
    // The edges of the excerpt are not pauses: whatever touches them may be cut mid-word.
    runs[r].before = r ? runs[r].start - runs[r - 1].end : (runs[r].start > 0.25 ? runs[r].start : 0);
    runs[r].after = r + 1 < runs.size() ? runs[r + 1].start - runs[r].end
                                        : (double(n) * step - runs[r].end > 0.25 ? double(n) * step - runs[r].end : 0);
  }
  std::vector<double> pauses;
  for (size_t r = 1; r < runs.size(); ++r) pauses.push_back(runs[r].start - runs[r - 1].end);
  const double median = percentile(pauses, 0.5);
  const double sentence = std::clamp(1.6 * median, 0.3, 0.7), word = 0.09;
  auto window = [&](VoiceLength l, double &lo, double &hi, double &edge) {
    switch (l) {
    case VoiceLength::Words: lo = 0.35; hi = 2.2; edge = word; break;
    case VoiceLength::Passage: lo = 8; hi = 24; edge = sentence; break;
    default: lo = 1.8; hi = 9; edge = sentence; break;
    }
  };
  for (size_t a = 0; a < runs.size(); ++a) {
    const VoiceLength l = length == VoiceLength::Mixed ? VoiceLength(rng.below(3)) : length;
    double lo, hi, edge;
    window(l, lo, hi, edge);
    if (runs[a].before < edge) continue;
    for (size_t b = a; b < runs.size(); ++b) {
      const double span = runs[b].end - runs[a].start;
      if (span > hi) break;
      if (span < lo || runs[b].after < edge) continue;
      // WORDS should be a word or two, not a sentence squeezed short: few runs inside.
      if (l == VoiceLength::Words && b - a > 3) break;
      Phrase p;
      p.speechStart = runs[a].start; p.speechEnd = runs[b].end;
      // Soft onsets and word tails (breath, fricatives) can sit under the speech threshold: widen
      // the phrase while the level stays above a much lower one, never past the pause's middle.
      const double soft = levels.lo + 0.12 * (levels.hi - levels.lo);
      const double earliest = runs[a].start - runs[a].before * 0.5, latest = runs[b].end + runs[b].after * 0.5;
      while (p.speechStart - step > earliest && levels.db[size_t((p.speechStart - step) / step)] > soft) p.speechStart -= step;
      while (p.speechEnd + step < latest && size_t(p.speechEnd / step) < levels.db.size() && levels.db[size_t(p.speechEnd / step)] > soft) p.speechEnd += step;
      p.start = std::max(0.0, std::max(earliest, p.speechStart - 0.10));
      p.end = std::min(latest, p.speechEnd + 0.18);
      const int fa = f.index(p.speechStart), fb = f.index(p.speechEnd);
      const double likely = fb - fa >= 16 ? speechLikelihood(f, fa, fb) : 0.5;
      if (likely < 0.35) continue;
      double voiced = 0;
      for (size_t r = a; r <= b; ++r) voiced += runs[r].end - runs[r].start;
      // Dense, clearly spoken phrases that end on a real pause score highest.
      p.score = likely * (0.5 + 0.5 * voiced / span) * (0.7 + 0.3 * ramp(runs[b].after, edge, edge * 2.5));
      out.push_back(p);
    }
  }
  return out;
}

// ---- rendering
std::vector<float> renderRegion(const Pcm &p, double start, double end, double fadeInSeconds, double fadeOutSeconds) {
  std::vector<float> out;
  if (!p.rate || end <= start) return out;
  start = std::max(0.0, start);
  // The filter runs over up to 100 ms of what precedes the cut, so it has settled when the cut begins.
  const double preroll = std::min(start, 0.1);
  const size_t from = size_t((start - preroll) * p.rate);
  const size_t frames = size_t((end - start + preroll) * p.rate);
  const auto left = resample(p, 0, OutputRate, from, frames);
  const auto right = p.channels > 1 ? resample(p, 1, OutputRate, from, frames) : left;
  const size_t skip = size_t(preroll * OutputRate);
  const size_t all = std::min(left.size(), right.size());
  if (all <= skip) return out;
  const size_t n = all - skip;
  out.resize(n * 2);
  const std::vector<float> *ch[2] = {&left, &right};
  float peakValue = 0;
  // A 2nd-order Butterworth high-pass at 20 Hz (after DC removal) per channel.
  const double w = std::tan(Pi * 20.0 / OutputRate), k = std::sqrt(2.0);
  const double norm = 1 / (1 + k * w + w * w);
  const double b0 = norm, b1 = -2 * norm, b2 = norm, a1 = 2 * (w * w - 1) * norm, a2 = (1 - k * w + w * w) * norm;
  for (int c = 0; c < 2; ++c) {
    const auto &x = *ch[c];
    double mean = 0; for (size_t i = 0; i < all; ++i) mean += x[i];
    mean /= double(all);
    double x1 = 0, x2 = 0, y1 = 0, y2 = 0;
    for (size_t i = 0; i < all; ++i) {
      const double in = x[i] - mean;
      const double y = b0 * in + b1 * x1 + b2 * x2 - a1 * y1 - a2 * y2;
      x2 = x1; x1 = in; y2 = y1; y1 = y;
      if (i >= skip) out[(i - skip) * 2 + size_t(c)] = float(y);
    }
  }
  // Fades first, then the one static gain, so the filter's settling inside the fade-in cannot
  // set the level of everything after it.
  const size_t fadeIn = std::min(n / 2, size_t(fadeInSeconds * OutputRate));
  const size_t fadeOut = std::min(n / 2, size_t(fadeOutSeconds * OutputRate));
  for (size_t i = 0; i < n; ++i) {
    float g = 1;
    if (i < fadeIn) g *= float(0.5 - 0.5 * std::cos(Pi * double(i) / double(fadeIn)));
    if (n - 1 - i < fadeOut) g *= float(0.5 - 0.5 * std::cos(Pi * double(n - 1 - i) / double(fadeOut)));
    out[i * 2] *= g; out[i * 2 + 1] *= g;
    peakValue = std::max({peakValue, std::fabs(out[i * 2]), std::fabs(out[i * 2 + 1])});
  }
  const float gain = peakValue > 1e-6f ? std::min(0.891f / peakValue, 15.85f) : 1.0f;   // -1 dBFS, at most +24 dB
  for (auto &v : out) v *= gain;
  return out;
}

namespace {
void put16(std::string &s, uint16_t v) { s.push_back(char(v & 0xff)); s.push_back(char(v >> 8)); }
void put32(std::string &s, uint32_t v) { for (int i = 0; i < 4; ++i) s.push_back(char((v >> (8 * i)) & 0xff)); }
uint32_t get32(const unsigned char *p) { return uint32_t(p[0]) | uint32_t(p[1]) << 8 | uint32_t(p[2]) << 16 | uint32_t(p[3]) << 24; }
uint16_t get16(const unsigned char *p) { return uint16_t(p[0] | p[1] << 8); }
} // namespace

bool writeWav24(const std::string &path, const std::vector<float> &stereo, std::string &err) {
  const uint32_t frames = uint32_t(stereo.size() / 2), bytes = frames * 6;
  std::string h;
  h += "RIFF"; put32(h, 36 + bytes); h += "WAVEfmt "; put32(h, 16); put16(h, 1); put16(h, 2);
  put32(h, OutputRate); put32(h, OutputRate * 6); put16(h, 6); put16(h, 24); h += "data"; put32(h, bytes);
  const std::string temp = path + ".part";
  FILE *f = std::fopen(temp.c_str(), "wb");
  if (!f) { err = "CANNOT WRITE"; return false; }
  bool ok = std::fwrite(h.data(), 1, h.size(), f) == h.size();
  std::vector<unsigned char> block;
  block.reserve(6 * 4096);
  for (size_t i = 0; ok && i < stereo.size(); ++i) {
    const float v = std::clamp(stereo[i], -1.0f, 1.0f);
    const int32_t s = int32_t(std::lrint(double(v) * 8388607.0));
    block.push_back(uint8_t(s)); block.push_back(uint8_t(s >> 8)); block.push_back(uint8_t(s >> 16));
    if (block.size() >= 6 * 4096 || i + 1 == stereo.size()) { ok = std::fwrite(block.data(), 1, block.size(), f) == block.size(); block.clear(); }
  }
  ok = std::fflush(f) == 0 && ok;
  ok = std::fclose(f) == 0 && ok;
  if (!ok || std::rename(temp.c_str(), path.c_str()) != 0) { std::remove(temp.c_str()); err = "CARD FULL"; return false; }
  return true;
}

bool readWav(const std::string &path, std::vector<float> &stereo, int &rate, std::string &err) {
  FILE *f = std::fopen(path.c_str(), "rb");
  if (!f) { err = "CANNOT OPEN"; return false; }
  std::vector<unsigned char> b;
  unsigned char chunk[65536];
  size_t got;
  while ((got = std::fread(chunk, 1, sizeof chunk, f)) > 0) b.insert(b.end(), chunk, chunk + got);
  std::fclose(f);
  if (b.size() < 44 || std::memcmp(b.data(), "RIFF", 4) || std::memcmp(b.data() + 8, "WAVE", 4)) { err = "NOT A WAV"; return false; }
  int format = 0, channels = 0, bits = 0;
  size_t at = 12;
  while (at + 8 <= b.size()) {
    const uint32_t size = get32(b.data() + at + 4);
    const unsigned char *body = b.data() + at + 8;
    const size_t avail = std::min<size_t>(size, b.size() - at - 8);
    if (!std::memcmp(b.data() + at, "fmt ", 4) && avail >= 16) {
      format = get16(body); channels = get16(body + 2); rate = int(get32(body + 4)); bits = get16(body + 14);
      if (format == 0xfffe && avail >= 26) format = get16(body + 24);
    } else if (!std::memcmp(b.data() + at, "data", 4)) {
      if (channels < 1 || channels > 2 || !((format == 1 && (bits == 16 || bits == 24)) || (format == 3 && bits == 32))) { err = "UNSUPPORTED WAV"; return false; }
      const size_t width = size_t(bits / 8), frames = avail / (width * size_t(channels));
      stereo.resize(frames * 2);
      for (size_t i = 0; i < frames; ++i)
        for (int c = 0; c < 2; ++c) {
          const unsigned char *s = body + (i * size_t(channels) + size_t(std::min(c, channels - 1))) * width;
          float v;
          if (format == 3) std::memcpy(&v, s, 4);
          else if (bits == 16) v = float(int16_t(get16(s))) / 32768.0f;
          else v = float(int32_t(uint32_t(s[0]) << 8 | uint32_t(s[1]) << 16 | uint32_t(s[2]) << 24) >> 8) / 8388608.0f;
          stereo[i * 2 + size_t(c)] = v;
        }
      return true;
    }
    at += 8 + size + (size & 1);
  }
  err = "NO AUDIO";
  return false;
}

std::array<uint8_t, 48> peaks(const std::vector<float> &stereo) {
  std::array<uint8_t, 48> out{};
  const size_t frames = stereo.size() / 2;
  if (!frames) return out;
  float top = 0;
  std::array<float, 48> v{};
  for (size_t col = 0; col < 48; ++col) {
    const size_t a = frames * col / 48, b = std::max(a + 1, frames * (col + 1) / 48);
    float m = 0;
    for (size_t i = a; i < b && i < frames; ++i) m = std::max({m, std::fabs(stereo[i * 2]), std::fabs(stereo[i * 2 + 1])});
    v[col] = m; top = std::max(top, m);
  }
  for (size_t col = 0; col < 48; ++col) out[col] = uint8_t(top > 0 ? std::lround(255.0 * v[col] / top) : 0);
  return out;
}
} // namespace amalthea::harvest
