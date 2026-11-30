#include "studio_profile.hpp"
#include "studio_recorder.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <sstream>
namespace amalthea {
namespace {
constexpr double Rate = 44100;
constexpr int N = 4096, Hop = 1024, Bins = N / 2 + 1, Sub = 4410, Rms50 = 2205;
constexpr double BinHz = Rate / N;
const float BandCentres[ProfileBands] = {20, 25, 31.5f, 40, 50, 63, 80, 100, 125, 160, 200, 250, 315, 400, 500, 630, 800, 1000,
                                         1250, 1600, 2000, 2500, 3150, 4000, 5000, 6300, 8000, 10000, 12500, 16000, 20000};
const float OctaveCentres[ProfileOctaves] = {31.5f, 63, 125, 250, 500, 1000, 2000, 4000, 8000, 16000};
const float NamedEdges[ProfileNamed][2] = {{20, 60}, {60, 200}, {200, 500}, {500, 1000}, {2000, 5000}, {5000, 9000}, {10000, 16000}};
const char *NamedNames[ProfileNamed] = {"SUB", "BASS", "MUD", "BOX", "PRESENCE", "HARSH", "AIR"};
const char *FamilyNames[ProfileFamilies] = {"DENSE", "POP/ROCK", "ACOUSTIC", "SPARSE"};
constexpr int First = 7, Last = 27;   // the 100 Hz .. 10 kHz bands: the reference span
// ITU-R BS.1770-5 Annex 2: the 48-tap, 4-phase true-peak interpolator. [phase][tap]
const float TruePeakFir[4][12] = {
  {0.0017089843750f, 0.0109863281250f, -0.0196533203125f, 0.0332031250000f, -0.0594482421875f, 0.1373291015625f, 0.9721679687500f, -0.1022949218750f, 0.0476074218750f, -0.0266113281250f, 0.0148925781250f, -0.0083007812500f},
  {-0.0291748046875f, 0.0292968750000f, -0.0517578125000f, 0.0891113281250f, -0.1665039062500f, 0.4650878906250f, 0.7797851562500f, -0.2003173828125f, 0.1015625000000f, -0.0582275390625f, 0.0330810546875f, -0.0189208984375f},
  {-0.0189208984375f, 0.0330810546875f, -0.0582275390625f, 0.1015625000000f, -0.2003173828125f, 0.7797851562500f, 0.4650878906250f, -0.1665039062500f, 0.0891113281250f, -0.0517578125000f, 0.0292968750000f, -0.0291748046875f},
  {-0.0083007812500f, 0.0148925781250f, -0.0266113281250f, 0.0476074218750f, -0.1022949218750f, 0.9721679687500f, 0.1373291015625f, -0.0594482421875f, 0.0332031250000f, -0.0196533203125f, 0.0109863281250f, 0.0017089843750f}};
// K-weighting at 44.1 kHz (BS.1770 analog prototype, libebur128's matched constants).
struct Biquad {
  double b0, b1, b2, a1, a2, x1 = 0, x2 = 0, y1 = 0, y2 = 0;
  double run(double x) { double y = b0 * x + b1 * x1 + b2 * x2 - a1 * y1 - a2 * y2; x2 = x1; x1 = x; y2 = y1; y1 = y; return y; }
};
Biquad kShelf() { return {1.53084123005035, -2.65097999515473, 1.16907907992159, -1.66365511325602, 0.71259542807323}; }
Biquad kHighPass() { return {1, -2, 1, -1.98916967362980, 0.98919903578704}; }
double lufs(double energy) { return energy > 0 ? -0.691 + 10 * std::log10(energy) : -200; }
float db(double power) { return float(10 * std::log10(std::max(power, 1e-30))); }
float percentile(std::vector<float> v, double p) {
  if (v.empty()) return 0;
  size_t k = size_t(std::clamp(p, 0.0, 1.0) * double(v.size() - 1) + .5);
  std::nth_element(v.begin(), v.begin() + long(k), v.end());
  return v[k];
}
// Radix-2 complex FFT, in place.
struct Fft {
  std::vector<float> c, s; std::vector<int> rev;
  Fft() : c(N / 2), s(N / 2), rev(N) {
    for (int i = 0; i < N / 2; i++) { c[i] = float(std::cos(2 * M_PI * i / N)); s[i] = float(std::sin(2 * M_PI * i / N)); }
    int bits = 0; while ((1 << bits) < N) bits++;
    for (int i = 0; i < N; i++) { int r = 0; for (int b = 0; b < bits; b++) if (i >> b & 1) r |= 1 << (bits - 1 - b); rev[i] = r; }
  }
  void run(float *re, float *im) const {
    for (int i = 0; i < N; i++) if (i < rev[i]) { std::swap(re[i], re[rev[i]]); std::swap(im[i], im[rev[i]]); }
    for (int len = 2; len <= N; len <<= 1) {
      int half = len / 2, step = N / len;
      for (int i = 0; i < N; i += len) for (int j = 0; j < half; j++) {
        float wr = c[j * step], wi = -s[j * step];
        float xr = re[i + j + half], xi = im[i + j + half];
        float tr = wr * xr - wi * xi, ti = wr * xi + wi * xr;
        re[i + j + half] = re[i + j] - tr; im[i + j + half] = im[i + j] - ti;
        re[i + j] += tr; im[i + j] += ti;
      }
    }
  }
};
// Reads stereo frames in order (float, 24 or 16-bit), through StudioWavReader.
struct Reader {
  StudioWavReader r; std::string why;
  bool open(const std::string &path) { return r.open(path, why); }
  size_t read(float *dst, size_t n) { return r.read(dst, n); }
};
// Band power by integrating the bin spectrum, linearly interpolated, over [lo, hi].
double integrate(const std::vector<double> &p, double lo, double hi) {
  constexpr int Steps = 16; double sum = 0;
  for (int i = 0; i < Steps; i++) {
    double f = lo + (i + .5) * (hi - lo) / Steps, x = f / BinHz;
    int k = std::clamp(int(x), 0, Bins - 2); double t = std::clamp(x - k, 0.0, 1.0);
    sum += p[size_t(k)] * (1 - t) + p[size_t(k) + 1] * t;
  }
  return sum * (hi - lo) / Steps / BinHz;
}
std::string hz(float f) {
  char b[24];
  if (f >= 1000) std::snprintf(b, sizeof b, "%.1f KHZ", f / 1000); else std::snprintf(b, sizeof b, "%.0f HZ", f);
  return b;
}
std::string num(float v, const char *unit, bool sign = false) {
  char b[32]; std::snprintf(b, sizeof b, sign ? "%+.1f %s" : "%.1f %s", v, unit); return b;
}
} // namespace

float profileBandCentre(int b) { return BandCentres[std::clamp(b, 0, ProfileBands - 1)]; }
float profileOctaveCentre(int o) { return OctaveCentres[std::clamp(o, 0, ProfileOctaves - 1)]; }
const char *profileNamedBand(int n) { return NamedNames[std::clamp(n, 0, ProfileNamed - 1)]; }
const char *profileFamilyName(int f) { return FamilyNames[std::clamp(f, 0, ProfileFamilies - 1)]; }

LoudnessMeter::LoudnessMeter() { energy.reserve(1 << 14); }
void LoudnessMeter::add(const float *x, size_t frames) {
  static const Biquad S = kShelf(), H = kHighPass();
  for (size_t i = 0; i < frames; i++) {
    for (int c = 0; c < 2; c++) {
      double v = x[i * 2 + c];
      double *s = shelf[c], *h = high[c];   // x1 x2 y1 y2
      double y = S.b0 * v + S.b1 * s[0] + S.b2 * s[1] - S.a1 * s[2] - S.a2 * s[3]; s[1] = s[0]; s[0] = v; s[3] = s[2]; s[2] = y;
      double z = H.b0 * y + H.b1 * h[0] + H.b2 * h[1] - H.a1 * h[2] - H.a2 * h[3]; h[1] = h[0]; h[0] = y; h[3] = h[2]; h[2] = z;
      acc += z * z;
      hist[c][w] = hist[c][w + 12] = float(v);
      for (int ph = 0; ph < 4; ph++) { float t = 0; for (int k = 0; k < 12; k++) t += TruePeakFir[ph][k] * hist[c][w + 12 - k]; peak = std::max(peak, std::abs(t)); }
    }
    w = (w + 1) % 12;
    if (++n == Sub) { energy.push_back(acc / Sub); acc = 0; n = 0; }
  }
}
float LoudnessMeter::integrated() const {
  double absSum = 0; size_t absN = 0;
  auto block = [&](size_t j) { return (energy[j] + energy[j - 1] + energy[j - 2] + energy[j - 3]) / 4; };
  for (size_t j = 3; j < energy.size(); j++) if (lufs(block(j)) > -70) { absSum += block(j); absN++; }
  if (!absN) return -70;
  double rel = lufs(absSum / double(absN)) - 10, sum = 0; size_t k = 0;
  for (size_t j = 3; j < energy.size(); j++) { double b = block(j); if (lufs(b) > -70 && lufs(b) > rel) { sum += b; k++; } }
  return k ? float(lufs(sum / double(k))) : -70;
}
float LoudnessMeter::truePeak() const { return 20 * std::log10(std::max(peak, 1e-9f)); }
float LoudnessMeter::shortTermMax() const {
  float best = -70; double sum = 0;
  for (size_t j = 0; j < energy.size(); j++) { sum += energy[j]; if (j >= 30) sum -= energy[j - 30]; if (j >= 29) best = std::max(best, float(lufs(sum / 30))); }
  return best;
}

bool analyseTake(const std::string &wav, StudioProfile &out, std::atomic<float> *progress, const std::atomic<bool> *cancel, std::string &err) {
  StudioProfile p;
  uint64_t frames = 0;
  { StudioWavReader probe; if (!probe.open(wav, err)) return false; frames = probe.frames(); }
  if (frames < uint64_t(Rate * 3)) { err = "TAKE TOO SHORT TO PROFILE (UNDER 3 S)"; return false; }
  p.seconds = double(frames) / Rate;
  auto stopped = [&] { return cancel && cancel->load(std::memory_order_relaxed); };
  auto report = [&](double v) { if (progress) progress->store(float(v), std::memory_order_relaxed); };

  // ---- pass 1: time domain
  std::vector<double> energy;                 // K-weighted mean square per 100 ms (channels summed)
  std::vector<float> subPeak, rms50;          // true peak per 100 ms; 50 ms RMS (dBFS)
  energy.reserve(size_t(frames / Sub + 2)); subPeak.reserve(energy.capacity()); rms50.reserve(size_t(frames / Rms50 + 2));
  {
    Reader in; if (!in.open(wav)) { err = "CANNOT READ THE TAKE"; return false; }
    Biquad shelf[2] = {kShelf(), kShelf()}, high[2] = {kHighPass(), kHighPass()};
    float hist[2][24]{}; int w = 0;
    double dc[2]{}, square = 0, kAcc = 0, rmsAcc = 0; float peak = 0, tpBlock = 0, tpAll = 0;
    int run[2]{}, subN = 0, rmsN = 0; int64_t firstSound = -1, lastSound = -1;
    std::vector<float> chunk(65536 * 2);
    uint64_t n = 0;
    while (n < frames) {
      if (stopped()) { err = "CANCELLED"; return false; }
      size_t got = in.read(chunk.data(), 65536);
      if (!got) break;
      for (size_t i = 0; i < got; i++, n++) {
        float x[2] = {chunk[i * 2], chunk[i * 2 + 1]};
        float loud = std::max(std::abs(x[0]), std::abs(x[1]));
        if (loud > 0.001f) { if (firstSound < 0) firstSound = int64_t(n); lastSound = int64_t(n); }
        peak = std::max(peak, loud);
        for (int c = 0; c < 2; c++) {
          dc[c] += x[c]; square += double(x[c]) * x[c]; rmsAcc += double(x[c]) * x[c];
          if (std::abs(x[c]) >= 0.999f) run[c]++; else { if (run[c] >= 3) p.clipRuns++; run[c] = 0; }
          double z = high[c].run(shelf[c].run(x[c])); kAcc += z * z;
          hist[c][w] = hist[c][w + 12] = x[c];
          for (int ph = 0; ph < 4; ph++) {
            float y = 0; for (int k = 0; k < 12; k++) y += TruePeakFir[ph][k] * hist[c][w + 12 - k];
            tpBlock = std::max(tpBlock, std::abs(y));
          }
        }
        w = (w + 1) % 12;
        if (++rmsN == Rms50) { rms50.push_back(db(rmsAcc / (2.0 * Rms50))); rmsAcc = 0; rmsN = 0; }
        if (++subN == Sub) { energy.push_back(kAcc / Sub); subPeak.push_back(tpBlock); tpAll = std::max(tpAll, tpBlock); kAcc = 0; tpBlock = 0; subN = 0; }
      }
      report(0.45 * double(n) / double(frames));
    }
    for (int c = 0; c < 2; c++) if (run[c] >= 3) p.clipRuns++;
    p.dcLeft = float(dc[0] / double(frames)); p.dcRight = float(dc[1] / double(frames));
    p.samplePeak = 20 * std::log10(std::max(peak, 1e-9f));
    p.truePeak = 20 * std::log10(std::max(std::max(tpAll, tpBlock), 1e-9f));
    double rms = std::sqrt(square / (2.0 * double(frames)));
    p.crest = p.samplePeak - float(20 * std::log10(std::max(rms, 1e-12)));
    p.silenceStart = firstSound < 0 ? p.seconds : double(firstSound) / Rate;
    p.silenceEnd = firstSound < 0 ? p.seconds : double(int64_t(frames) - 1 - lastSound) / Rate;
  }
  const size_t subs = energy.size();
  // Momentary (400 ms) blocks every 100 ms; the two-stage gate (-70 LUFS, then -10 LU).
  std::vector<double> block(subs, 0); std::vector<char> gated(subs, 0);
  double absSum = 0; size_t absCount = 0;
  for (size_t j = 3; j < subs; j++) {
    block[j] = (energy[j] + energy[j - 1] + energy[j - 2] + energy[j - 3]) / 4;
    p.momentaryMax = std::max(p.momentaryMax, float(lufs(block[j])));
    if (lufs(block[j]) > -70) { absSum += block[j]; absCount++; }
  }
  double relGate = absCount ? lufs(absSum / double(absCount)) - 10 : 0;
  double gatedSum = 0; size_t gatedCount = 0;
  for (size_t j = 3; j < subs; j++) if (lufs(block[j]) > -70 && lufs(block[j]) > relGate) { gated[j] = 1; gatedSum += block[j]; gatedCount++; }
  p.integrated = gatedCount ? float(lufs(gatedSum / double(gatedCount))) : -70;
  // Short-term (3 s): its maximum, LRA (-70 LUFS, then -20 LU; 10th to 95th percentile) and PSR.
  {
    std::vector<double> st; std::vector<float> stPeak; double sum = 0;
    for (size_t j = 0; j < subs; j++) {
      sum += energy[j]; if (j >= 30) sum -= energy[j - 30];
      if (j < 29) continue;
      st.push_back(sum / 30);
      float pk = 0; for (size_t k = j - 29; k <= j; k++) pk = std::max(pk, subPeak[k]);
      stPeak.push_back(pk);
    }
    double a = 0; size_t ac = 0;
    for (double e : st) { p.shortTermMax = std::max(p.shortTermMax, float(lufs(e))); if (lufs(e) > -70) { a += e; ac++; } }
    double rel = ac ? lufs(a / double(ac)) - 20 : 0;
    std::vector<float> vals, psr;
    for (size_t i = 0; i < st.size(); i++) {
      double l = lufs(st[i]);
      if (l > -70 && l > rel) vals.push_back(float(l));
      if (l > -70 && l > p.integrated - 20 && stPeak[i] > 0) psr.push_back(float(20 * std::log10(stPeak[i]) - l));
    }
    p.lra = vals.empty() ? 0 : percentile(vals, .95) - percentile(vals, .10);
    p.lraValid = p.seconds >= 60;
    p.psrMin = psr.empty() ? 0 : *std::min_element(psr.begin(), psr.end());
    p.psr10 = percentile(psr, .10);
  }
  p.plr = p.truePeak - p.integrated;
  {
    std::vector<float> sounding; for (float v : rms50) if (v > -70) sounding.push_back(v);
    p.noiseFloor = sounding.empty() ? -120 : percentile(sounding, .05);
  }
  if (gatedCount == 0) { err = "THE TAKE IS SILENT"; return false; }

  // ---- pass 2: spectrum, stereo and rhythm (4096-point STFT, hop 1024, Hann; gated frames)
  std::vector<double> sumTotal(Bins), sumMid(Bins), sumSide(Bins);
  std::array<double, ProfileOctaves> octL{}, octR{}, octX{};
  double lowL = 0, lowR = 0, lowX = 0, lowM = 0, lowS = 0, allL = 0, allR = 0, allX = 0, allM = 0, allS = 0;
  std::vector<float> flux; std::vector<char> frameGated; std::vector<std::array<float, ProfileNamed>> named;
  size_t frameCount = size_t((frames + Hop - 1) / Hop), used = 0;
  flux.reserve(frameCount); frameGated.reserve(frameCount); named.reserve(frameCount);
  {
    Reader in; if (!in.open(wav)) { err = "CANNOT READ THE TAKE"; return false; }
    Fft fft; std::vector<float> window(N), re(N), im(N), buf(size_t(N) * 2), prev(Bins, -30.f);
    for (int i = 0; i < N; i++) window[i] = float(0.5 - 0.5 * std::cos(2 * M_PI * i / N));
    std::vector<int> octOf(Bins, -1), namedOf(Bins, -1);
    for (int k = 1; k < Bins; k++) {
      double f = k * BinHz;
      for (int o = 0; o < ProfileOctaves; o++) if (f >= OctaveCentres[o] / M_SQRT2 && f < OctaveCentres[o] * M_SQRT2) octOf[k] = o;
      for (int b = 0; b < ProfileNamed; b++) if (f >= NamedEdges[b][0] && f < NamedEdges[b][1]) namedOf[k] = b;
    }
    in.read(buf.data(), N);
    for (size_t frame = 0; frame < frameCount; frame++) {
      if (stopped()) { err = "CANCELLED"; return false; }
      for (int i = 0; i < N; i++) { re[i] = buf[size_t(i) * 2] * window[i]; im[i] = buf[size_t(i) * 2 + 1] * window[i]; }
      fft.run(re.data(), im.data());
      uint64_t centre = uint64_t(frame) * Hop + N / 2;
      size_t j = std::min<size_t>(size_t(centre / Sub) + 2, subs - 1);
      bool g = j >= 3 && gated[j];
      std::array<float, ProfileNamed> bands{};
      float fl = 0;
      // Flux floor: 60 dB under the frame's strongest (left-channel) bin, so near-silent bins cannot fake onsets.
      double framePeak = 0;
      for (int k = 1; k < Bins; k++) { int m = N - k; float a = re[k] + re[m], b = im[k] - im[m]; framePeak = std::max(framePeak, (double(a) * a + double(b) * b) * .25); }
      double floorPower = std::max(1e-12, framePeak * 1e-6);
      for (int k = 0; k < Bins; k++) {
        int m = (N - k) % N;
        float zr = re[k], zi = im[k], cr = re[m], ci = -im[m];
        float lr = (zr + cr) * .5f, li = (zi + ci) * .5f, rr = (zi - ci) * .5f, ri = -(zr - cr) * .5f;
        double pl = double(lr) * lr + double(li) * li, pr = double(rr) * rr + double(ri) * ri, x = double(lr) * rr + double(li) * ri;
        double pm = ((lr + rr) * (lr + rr) + (li + ri) * (li + ri)) * .25, ps = ((lr - rr) * (lr - rr) + (li - ri) * (li - ri)) * .25;
        float lm = float(0.5 * std::log(std::max(pm, floorPower)));
        if (k > 0) { if (frame) fl += std::max(0.f, lm - prev[k]); prev[k] = lm; }
        if (namedOf[k] >= 0) bands[size_t(namedOf[k])] += float(pl + pr);
        if (!g) continue;
        sumTotal[k] += pl + pr; sumMid[k] += pm; sumSide[k] += ps;
        double f = k * BinHz;
        if (f >= 20 && f <= 20000) { allL += pl; allR += pr; allX += x; allM += pm; allS += ps; }
        if (octOf[k] >= 0) { octL[size_t(octOf[k])] += pl; octR[size_t(octOf[k])] += pr; octX[size_t(octOf[k])] += x; }
        if (f >= 20 && f < 120) { lowL += pl; lowR += pr; lowX += x; lowM += pm; lowS += ps; }
      }
      flux.push_back(fl); frameGated.push_back(g); named.push_back(bands);
      if (g) used++;
      std::memmove(buf.data(), buf.data() + size_t(Hop) * 2, size_t(N - Hop) * 2 * sizeof(float));
      in.read(buf.data() + size_t(N - Hop) * 2, Hop);
      if (frame % 64 == 0) report(0.45 + 0.5 * double(frame) / double(frameCount));
    }
  }
  if (!used) { err = "THE TAKE IS SILENT"; return false; }
  // Long-term spectrum per 1/3 octave, relative to the mean of the 100 Hz .. 10 kHz bands.
  {
    std::array<double, ProfileBands> t{}, m{}, s{};
    for (int b = 0; b < ProfileBands; b++) {
      double lo = BandCentres[b] / std::pow(2.0, 1.0 / 6), hi = std::min(BandCentres[b] * std::pow(2.0, 1.0 / 6), Rate / 2 - BinHz);
      t[b] = integrate(sumTotal, lo, hi); m[b] = integrate(sumMid, lo, hi); s[b] = integrate(sumSide, lo, hi);
    }
    double ref = 0; for (int b = First; b <= Last; b++) ref += db(t[b]); ref /= (Last - First + 1);
    for (int b = 0; b < ProfileBands; b++) { p.total[b] = db(t[b]) - float(ref); p.mid[b] = db(m[b]) - float(ref); p.side[b] = db(s[b]) - float(ref); }
    // Tilt: least squares over 100 Hz .. 10 kHz, dB per octave of band power; Pestana's slope
    // (per-bin magnitude exponent) follows: band power per octave = 3.01 (2 s + 1) dB.
    double sx = 0, sy = 0, sxx = 0, sxy = 0; int n = 0;
    for (int b = First; b <= Last; b++) { double x = std::log2(BandCentres[b] / 1000.0), y = p.total[b]; sx += x; sy += y; sxx += x * x; sxy += x * y; n++; }
    p.tilt = float((n * sxy - sx * sy) / (n * sxx - sx * sx));
    p.slope = float((p.tilt / 3.0103 - 1) / 2);
    // Band limit: the top falls away by more than 15 dB from one third octave to the next.
    for (int b = 27; b < ProfileBands; b++) if (p.total[b] < p.total[b - 1] - 15) { p.bandLimit = BandCentres[b - 1]; break; }
    double num = 0, den = 0;
    for (int k = 1; k < Bins; k++) { double f = k * BinHz; if (f < 20 || f > 20000) continue; num += f * sumTotal[k]; den += sumTotal[k]; }
    p.centroid = float(num / std::max(den, 1e-30));
    double acc = 0;
    for (int k = 1; k < Bins; k++) { double f = k * BinHz; if (f < 20 || f > 20000) continue; acc += sumTotal[k]; if (acc >= 0.85 * den) { p.rolloff = float(f); break; } }
    for (int b = 0; b < ProfileNamed; b++) {
      double e = 0; for (int k = 1; k < Bins; k++) { double f = k * BinHz; if (f >= NamedEdges[b][0] && f < NamedEdges[b][1]) e += sumTotal[k]; }
      p.share[b] = db(e / std::max(den, 1e-30));
    }
  }
  // How much each named band moves over time: 400 ms averages, 95th percentile minus median.
  for (int b = 0; b < ProfileNamed; b++) {
    std::vector<float> v; constexpr int W = 17; double sum = 0;
    for (size_t i = 0; i < named.size(); i++) {
      sum += named[i][size_t(b)]; if (i >= W) sum -= named[i - W][size_t(b)];
      if (i + 1 >= W && frameGated[i - W / 2]) v.push_back(db(sum / W));
    }
    p.variation[b] = v.empty() ? 0 : percentile(v, .95) - percentile(v, .5);
  }
  // Stereo.
  auto corr = [](double l, double r, double x) { return l > 0 && r > 0 ? float(x / std::sqrt(l * r)) : 1.f; };
  p.correlation = corr(allL, allR, allX);
  p.sideToMid = std::max(-60.f, db(allS / std::max(allM, 1e-30)));
  for (int o = 0; o < ProfileOctaves; o++) p.octaveCorrelation[o] = corr(octL[o], octR[o], octX[o]);
  p.lowCorrelation = corr(lowL, lowR, lowX);
  p.lowSideToMid = std::max(-60.f, db(lowS / std::max(lowM, 1e-30)));
  p.lowCancel = std::clamp(db(lowM / std::max((lowL + lowR) / 2, 1e-30)), -60.f, 3.f);
  // Onsets: half-wave rectified log-spectral flux above an adaptive median threshold.
  {
    double mean = 0; for (float f : flux) mean += f; mean /= double(std::max<size_t>(1, flux.size()));
    int count = 0; long last = -100; std::vector<float> win;
    for (size_t i = 1; i + 1 < flux.size(); i++) {
      size_t a = i >= 10 ? i - 10 : 0, z = std::min(flux.size(), i + 11);
      win.assign(flux.begin() + long(a), flux.begin() + long(z));
      float thr = percentile(win, .5) * 1.5f + float(mean) * .05f;
      if (flux[i] > thr && flux[i] >= flux[i - 1] && flux[i] > flux[i + 1] && long(i) - last >= 3) { count++; last = long(i); }
    }
    double sounding = std::max(1.0, p.seconds - p.silenceStart - p.silenceEnd);
    p.onsets = float(count / sounding);
    // Tempo: autocorrelation of the onset strength over 60 .. 200 BPM, gently favouring 120.
    std::vector<float> o(flux.size(), 0);
    for (size_t i = 0; i < flux.size(); i++) {
      size_t a = i >= 8 ? i - 8 : 0, z = std::min(flux.size(), i + 9); double s = 0;
      for (size_t k = a; k < z; k++) s += flux[k];
      o[i] = std::max(0.f, flux[i] - float(s / double(z - a)));
    }
    // A light blur lets a beat period that is not a whole number of frames still line up.
    { std::vector<float> b(o.size(), 0); for (size_t i = 1; i + 1 < o.size(); i++) b[i] = .25f * o[i - 1] + .5f * o[i] + .25f * o[i + 1]; o.swap(b); }
    auto acf = [&](int lag) { double s = 0; for (size_t i = size_t(lag); i < o.size(); i++) s += double(o[i]) * o[i - size_t(lag)]; return s; };
    double zero = acf(0);
    int lo = int(60 * Rate / (Hop * 200.0)), hi = int(std::ceil(60 * Rate / (Hop * 60.0)));
    std::vector<double> a(size_t(2 * hi + 3), 0);
    for (int lag = lo - 1; lag <= 2 * hi + 2; lag++) a[size_t(lag)] = acf(lag);
    int best = -1; double bestScore = 0;
    std::vector<double> score(size_t(hi + 2), 0);
    for (int lag = lo; lag <= hi; lag++) {
      // A comb (the lag and its double) favours the fundamental; a gentle preference for
      // tempi near 120 BPM settles the octave.
      double bpm = 60 * Rate / (Hop * double(lag)), prior = std::exp(-0.5 * std::pow(std::log2(bpm / 120), 2));
      double sc = (a[size_t(lag)] + 0.5 * a[size_t(2 * lag)]) * (0.5 + 0.5 * prior);
      score[size_t(lag)] = sc;
      if (sc > bestScore) { bestScore = sc; best = lag; }
    }
    // Octave: prefer 80 .. 160 BPM when the faster (or slower) pulse is nearly as strong.
    auto bpmOf = [&](int lag) { return 60 * Rate / (Hop * double(lag)); };
    for (int pass = 0; pass < 2 && best > 0; pass++) {
      if (bpmOf(best) < 80) {
        int half = best / 2, alt = half; for (int l : {half - 1, half, half + 1}) if (l >= lo && l <= hi && score[size_t(l)] > score[size_t(alt)]) alt = l;
        if (alt >= lo && score[size_t(alt)] >= 0.5 * bestScore) { best = alt; bestScore = score[size_t(alt)]; }
      } else if (bpmOf(best) > 160 && 2 * best <= hi) {
        int alt = 2 * best; for (int l : {2 * best - 1, 2 * best + 1}) if (l >= lo && l <= hi && score[size_t(l)] > score[size_t(alt)]) alt = l;
        if (score[size_t(alt)] >= 0.5 * bestScore) { best = alt; bestScore = score[size_t(alt)]; }
      }
    }
    // No pulse without onsets: steady material (a drone, noise) reports no tempo.
    if (best > 0 && zero > 0 && a[size_t(best)] / zero > 0.1 && p.onsets >= 0.3f) {
      double y0 = a[size_t(best - 1)], y1 = a[size_t(best)], y2 = a[size_t(best + 1)], d = y0 - 2 * y1 + y2;
      double lag = best + (d != 0 ? 0.5 * (y0 - y2) / d : 0);
      p.tempo = float(60 * Rate / (Hop * lag));
    }
  }
  report(0.99);
  placeProfile(p);
  out = std::move(p);
  report(1);
  return true;
}

// ---- Evidence-based placement. Every constant below is a starting point [H] seeded from
// Pestana et al. (AES 8960) and the loudness guidance in docs/reference/STUDIO-PROFILER.md;
// it is to be calibrated against the owner's reference tracks.
namespace {
struct Family { float slope, lowShare, crest, onsets, lra; float lowCorner, topRoll, loudness, plrFloor; };
const Family Families[ProfileFamilies] = {
  {-0.78f, -2.0f, 11, 4.0f, 5, 35, -4, -10.5f, 8},    // DENSE: electronic, hip-hop
  {-0.96f, -3.5f, 14, 3.0f, 7, 50, -6, -12.0f, 9},    // POP/ROCK
  {-1.24f, -7.0f, 18, 2.0f, 10, 70, -8, -15.0f, 12},  // ACOUSTIC: jazz, folk
  {-1.05f, -5.0f, 18, 0.8f, 12, 45, -6, -14.0f, 11}}; // SPARSE: ambient
const float Scale[5] = {0.12f, 2.5f, 4, 1.5f, 4}, Weight[5] = {1, 1, 0.4f, 0.7f, 0.4f};   // spectrum first: a raw take's dynamics describe the arrangement
float curve(const Family &f, float hzv) {
  float slopeDb = 3.0103f * (2 * f.slope + 1), v;
  if (hzv >= f.lowCorner) v = slopeDb * std::log2(hzv / 1000);
  else v = slopeDb * std::log2(f.lowCorner / 1000) - 12 * std::log2(f.lowCorner / hzv);
  if (hzv > 10000) v += f.topRoll * std::log2(hzv / 10000);
  return v;
}
float bandMax(const std::array<float, ProfileBands> &v, float lo, float hi, float &at) {
  float best = -1e9f; at = 0;
  for (int b = 0; b < ProfileBands; b++) if (BandCentres[b] >= lo && BandCentres[b] <= hi && v[b] > best) { best = v[b]; at = BandCentres[b]; }
  return best;
}
float bandMin(const std::array<float, ProfileBands> &v, float lo, float hi, float &at) {
  float best = 1e9f; at = 0;
  for (int b = 0; b < ProfileBands; b++) if (BandCentres[b] >= lo && BandCentres[b] <= hi && v[b] < best) { best = v[b]; at = BandCentres[b]; }
  return best;
}
} // namespace
void placeProfile(StudioProfile &p) {
  float low = db(std::pow(10.0, p.share[0] / 10.0) + std::pow(10.0, p.share[1] / 10.0));
  float x[5] = {p.slope, low, p.crest, p.onsets, p.lraValid ? p.lra : 7};
  std::array<double, ProfileFamilies> e{}; double sum = 0;
  for (int k = 0; k < ProfileFamilies; k++) {
    const float c[5] = {Families[k].slope, Families[k].lowShare, Families[k].crest, Families[k].onsets, Families[k].lra};
    double d = 0, ws = 0;
    for (int i = 0; i < 5; i++) { double z = (x[i] - c[i]) / Scale[i]; d += Weight[i] * z * z; ws += Weight[i]; }
    e[k] = std::exp(-std::sqrt(d / ws) / 0.4); sum += e[k];
  }
  float top = 0;
  for (int k = 0; k < ProfileFamilies; k++) { p.family[k] = float(e[k] / std::max(sum, 1e-30)); top = std::max(top, p.family[k]); }
  p.neutral = top < 0.4f;
  // The target: a blend of the family curves (the POP/ROCK curve when no family wins).
  p.targetLoudness = 0; p.plrFloor = 0;
  for (int b = 0; b < ProfileBands; b++) {
    float v = 0;
    if (p.neutral) v = curve(Families[1], BandCentres[b]);
    else for (int k = 0; k < ProfileFamilies; k++) v += p.family[k] * curve(Families[k], BandCentres[b]);
    p.target[b] = v;
  }
  if (p.neutral) { p.targetLoudness = -13; p.plrFloor = 10; }
  else for (int k = 0; k < ProfileFamilies; k++) { p.targetLoudness += p.family[k] * Families[k].loudness; p.plrFloor += p.family[k] * Families[k].plrFloor; }
  double ref = 0; for (int b = First; b <= Last; b++) ref += p.target[b]; ref /= (Last - First + 1);
  std::array<float, ProfileBands> raw{};
  for (int b = 0; b < ProfileBands; b++) { p.target[b] -= float(ref); raw[b] = p.total[b] - p.target[b]; }
  for (int b = 0; b < ProfileBands; b++) {   // smoothed over neighbouring bands
    float l = raw[size_t(std::max(0, b - 1))], r = raw[size_t(std::min(ProfileBands - 1, b + 1))];
    p.deviation[b] = .25f * l + .5f * raw[b] + .25f * r;
  }
  // ---- Findings: each one names its evidence. Thresholds [H].
  auto &f = p.findings; f.clear();
  auto add = [&](int sev, std::string label, std::string detail) { f.push_back({std::move(label), std::move(detail), sev}); };
  if (p.clipRuns) add(3, "CLIPPING", std::to_string(p.clipRuns) + " RUNS AT FULL SCALE");
  float dcMax = std::max(std::abs(p.dcLeft), std::abs(p.dcRight));
  if (dcMax > 0.001f) add(dcMax > 0.01f ? 3 : 2, "DC OFFSET", num(20 * std::log10(dcMax), "DBFS"));
  if (p.lowCorrelation < 0.5f || p.lowSideToMid > -10) add(3, "LOW END NOT MONO-SAFE", "BELOW 120 HZ: CORRELATION " + num(p.lowCorrelation, "") + ", SIDE " + num(p.lowSideToMid, "DB"));
  float at;
  float sub = bandMax(p.deviation, 20, 31.5f, at);
  if (sub > 3) add(2, "SUB RUMBLE", num(sub, "DB", true) + " AT " + hz(at));
  float mud = bandMax(p.deviation, 200, 500, at);
  if (mud > 2) add(2, "MUD", num(mud, "DB", true) + " AT " + hz(at) + (p.variation[2] > 6 ? ", VARIES (DYNAMIC)" : ", STEADY"));
  float box = bandMax(p.deviation, 500, 1000, at);
  if (box > 2) add(2, "BOXINESS", num(box, "DB", true) + " AT " + hz(at));
  float harsh = bandMax(p.deviation, 5000, 9000, at);
  if (harsh > 2 || p.variation[5] > 6) add(2, "HARSHNESS / SIBILANCE", (harsh > 2 ? num(harsh, "DB", true) + " AT " + hz(at) : std::string("PEAKS")) + ", SPREAD " + num(p.variation[5], "DB"));
  float presence = bandMin(p.deviation, 2000, 5000, at);
  if (presence < -2) add(2, "LACKS PRESENCE", num(presence, "DB", true) + " AT " + hz(at));
  float air = bandMin(p.deviation, 10000, 16000, at);
  if (p.bandLimit > 0) add(2, "TOP OCTAVE MISSING", "FALLS AWAY ABOVE " + hz(p.bandLimit) + ": EXCITER, NOT EQ");
  else if (air < -2) add(2, "LACKS AIR", num(air, "DB", true) + " AT " + hz(at));
  if (p.sideToMid < -15 && p.correlation > 0.9f) add(2, "NARROW", "SIDE " + num(p.sideToMid, "DB") + ", CORRELATION " + num(p.correlation, ""));
  if (p.correlation < 0.2f) add(3, "PHASE RISK", "CORRELATION " + num(p.correlation, ""));
  if (p.lraValid && p.lra > 10 && (p.neutral || p.family[2] < 0.5f)) add(2, "WIDE DYNAMICS", num(p.lra, "LU") + " RANGE: GLUE SUGGESTED");
  if (p.plr < p.plrFloor) add(2, "ALREADY DENSE", "PLR " + num(p.plr, "DB") + " UNDER THE FLOOR " + num(p.plrFloor, "DB"));
  if (p.noiseFloor > -60) add(1, "NOISE FLOOR", num(p.noiseFloor, "DBFS"));
  if (p.silenceStart > 1) add(1, "SILENCE AT START", num(float(p.silenceStart), "S"));
  if (p.silenceEnd > 1) add(1, "SILENCE AT END", num(float(p.silenceEnd), "S"));
  float gap = p.targetLoudness - p.integrated;
  add(std::abs(gap) > 1 ? 2 : 1, "LOUDNESS", num(p.integrated, "LUFS") + ", TARGET " + num(p.targetLoudness, "LUFS") + " (" + num(gap, "DB", true) + ")");
  std::stable_sort(f.begin(), f.end(), [](const ProfileFinding &a, const ProfileFinding &b) { return a.severity > b.severity; });
}

// ---- profile.txt
std::string profileText(const StudioProfile &p) {
  std::ostringstream o; o.setf(std::ios::fixed); o.precision(2);
  auto arr = [&](const char *k, const float *v, int n) { o << k << '='; for (int i = 0; i < n; i++) o << (i ? "," : "") << v[i]; o << '\n'; };
  o << "STUDIO PROFILE 1\n";
  o << "seconds=" << p.seconds << "\nsilence_start=" << p.silenceStart << "\nsilence_end=" << p.silenceEnd << '\n';
  o << "dc_left=" << p.dcLeft << "\ndc_right=" << p.dcRight << "\nclip_runs=" << p.clipRuns << "\nnoise_floor=" << p.noiseFloor << '\n';
  o << "integrated=" << p.integrated << "\nmomentary_max=" << p.momentaryMax << "\nshort_term_max=" << p.shortTermMax << "\nlra=" << p.lra << "\nlra_valid=" << int(p.lraValid) << '\n';
  o << "true_peak=" << p.truePeak << "\nsample_peak=" << p.samplePeak << "\nplr=" << p.plr << "\npsr_min=" << p.psrMin << "\npsr_10=" << p.psr10 << "\ncrest=" << p.crest << '\n';
  arr("total", p.total.data(), ProfileBands); arr("mid", p.mid.data(), ProfileBands); arr("side", p.side.data(), ProfileBands);
  arr("target", p.target.data(), ProfileBands); arr("deviation", p.deviation.data(), ProfileBands);
  o << "centroid=" << p.centroid << "\nrolloff=" << p.rolloff << "\ntilt=" << p.tilt << "\nslope=" << p.slope << "\nband_limit=" << p.bandLimit << '\n';
  arr("share", p.share.data(), ProfileNamed); arr("variation", p.variation.data(), ProfileNamed);
  o << "onsets=" << p.onsets << "\ntempo=" << p.tempo << "\ncorrelation=" << p.correlation << "\nside_to_mid=" << p.sideToMid << '\n';
  arr("octave_correlation", p.octaveCorrelation.data(), ProfileOctaves);
  o << "low_correlation=" << p.lowCorrelation << "\nlow_side_to_mid=" << p.lowSideToMid << "\nlow_cancel=" << p.lowCancel << '\n';
  arr("family", p.family.data(), ProfileFamilies);
  o << "neutral=" << int(p.neutral) << "\ntarget_loudness=" << p.targetLoudness << "\nplr_floor=" << p.plrFloor << '\n';
  for (auto &f : p.findings) o << "finding=" << f.severity << '|' << f.label << '|' << f.detail << '\n';
  return o.str();
}
bool parseProfile(const std::string &text, StudioProfile &out) {
  std::istringstream in(text); std::string line;
  if (!std::getline(in, line) || line != "STUDIO PROFILE 1") return false;
  StudioProfile p; int seen = 0;
  auto arr = [](const std::string &v, float *dst, int n) { std::istringstream s(v); std::string t; int i = 0; while (i < n && std::getline(s, t, ',')) dst[i++] = std::strtof(t.c_str(), nullptr); return i == n; };
  while (std::getline(in, line)) {
    auto eq = line.find('='); if (eq == std::string::npos) continue;
    std::string k = line.substr(0, eq), v = line.substr(eq + 1); float x = std::strtof(v.c_str(), nullptr); bool ok = true;
    if (k == "seconds") p.seconds = x; else if (k == "silence_start") p.silenceStart = x; else if (k == "silence_end") p.silenceEnd = x;
    else if (k == "dc_left") p.dcLeft = x; else if (k == "dc_right") p.dcRight = x; else if (k == "clip_runs") p.clipRuns = int(x); else if (k == "noise_floor") p.noiseFloor = x;
    else if (k == "integrated") p.integrated = x; else if (k == "momentary_max") p.momentaryMax = x; else if (k == "short_term_max") p.shortTermMax = x;
    else if (k == "lra") p.lra = x; else if (k == "lra_valid") p.lraValid = x != 0;
    else if (k == "true_peak") p.truePeak = x; else if (k == "sample_peak") p.samplePeak = x; else if (k == "plr") p.plr = x;
    else if (k == "psr_min") p.psrMin = x; else if (k == "psr_10") p.psr10 = x; else if (k == "crest") p.crest = x;
    else if (k == "total") ok = arr(v, p.total.data(), ProfileBands); else if (k == "mid") ok = arr(v, p.mid.data(), ProfileBands);
    else if (k == "side") ok = arr(v, p.side.data(), ProfileBands); else if (k == "target") ok = arr(v, p.target.data(), ProfileBands);
    else if (k == "deviation") ok = arr(v, p.deviation.data(), ProfileBands);
    else if (k == "centroid") p.centroid = x; else if (k == "rolloff") p.rolloff = x; else if (k == "tilt") p.tilt = x; else if (k == "slope") p.slope = x; else if (k == "band_limit") p.bandLimit = x;
    else if (k == "share") ok = arr(v, p.share.data(), ProfileNamed); else if (k == "variation") ok = arr(v, p.variation.data(), ProfileNamed);
    else if (k == "onsets") p.onsets = x; else if (k == "tempo") p.tempo = x; else if (k == "correlation") p.correlation = x; else if (k == "side_to_mid") p.sideToMid = x;
    else if (k == "octave_correlation") ok = arr(v, p.octaveCorrelation.data(), ProfileOctaves);
    else if (k == "low_correlation") p.lowCorrelation = x; else if (k == "low_side_to_mid") p.lowSideToMid = x; else if (k == "low_cancel") p.lowCancel = x;
    else if (k == "family") ok = arr(v, p.family.data(), ProfileFamilies);
    else if (k == "neutral") p.neutral = x != 0; else if (k == "target_loudness") p.targetLoudness = x; else if (k == "plr_floor") p.plrFloor = x;
    else if (k == "finding") {
      auto a = v.find('|'), b = v.find('|', a == std::string::npos ? a : a + 1);
      if (a == std::string::npos || b == std::string::npos) ok = false;
      else p.findings.push_back({v.substr(a + 1, b - a - 1), v.substr(b + 1), std::atoi(v.substr(0, a).c_str())});
    } else continue;
    if (!ok) return false;
    seen++;
  }
  if (seen < 40) return false;
  out = std::move(p);
  return true;
}
} // namespace amalthea
