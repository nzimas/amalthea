#include "studio_master.hpp"
#include "studio_recorder.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <sstream>
namespace amalthea {
namespace {
constexpr double Fs = 44100;
const char *StageNames[MasterStages] = {"SUBSONIC", "MONO LOW END", "CORRECTIVE EQ", "DYNAMIC MUD", "DE-ESS", "AIR", "WIDTH", "GLUE", "SOFT CLIP", "LIMITER"};
std::string hz(float f) { char b[24]; if (f >= 1000) std::snprintf(b, sizeof b, "%.1f KHZ", f / 1000); else std::snprintf(b, sizeof b, "%.0f HZ", f); return b; }
std::string dbs(float v, bool sign = true) { char b[24]; std::snprintf(b, sizeof b, sign ? "%+.1f DB" : "%.1f DB", v); return b; }
float dbToGain(double d) { return float(std::pow(10.0, d / 20)); }

// Cytomic / Simper linear-trapezoidal state variable filter (docs/reference/STUDIO-DSP.md).
struct Svf {
  double a1 = 0, a2 = 0, a3 = 0, m0 = 1, m1 = 0, m2 = 0, ic1 = 0, ic2 = 0;
  void coefficients(double g, double k) { a1 = 1 / (1 + g * (g + k)); a2 = g * a1; a3 = g * a2; }
  void bell(double f, double q, double db) { double A = std::pow(10, db / 40), g = std::tan(M_PI * f / Fs), k = 1 / (q * A); coefficients(g, k); m0 = 1; m1 = k * (A * A - 1); m2 = 0; }
  void lowShelf(double f, double q, double db) { double A = std::pow(10, db / 40), g = std::tan(M_PI * f / Fs) / std::sqrt(A), k = 1 / q; coefficients(g, k); m0 = 1; m1 = k * (A - 1); m2 = A * A - 1; }
  void highShelf(double f, double q, double db) { double A = std::pow(10, db / 40), g = std::tan(M_PI * f / Fs) * std::sqrt(A), k = 1 / q; coefficients(g, k); m0 = A * A; m1 = k * (1 - A) * A; m2 = 1 - A * A; }
  void highPass(double f, double q) { double g = std::tan(M_PI * f / Fs), k = 1 / q; coefficients(g, k); m0 = 1; m1 = -k; m2 = -1; }
  void bandPass(double f, double q) { double g = std::tan(M_PI * f / Fs), k = 1 / q; coefficients(g, k); m0 = 0; m1 = k; m2 = 0; }
  double run(double v0) {
    double v3 = v0 - ic2, v1 = a1 * ic1 + a2 * v3, v2 = ic2 + a2 * ic1 + a3 * v3;
    ic1 = 2 * v1 - ic1; ic2 = 2 * v2 - ic2;
    return m0 * v0 + m1 * v1 + m2 * v2;
  }
};
// The response of a bell (bilinear, prewarped) in dB at f: what the EQ fit predicts.
double bellDb(double f, double f0, double q, double db) {
  double A = std::pow(10, db / 40), w = std::tan(M_PI * std::min(f, Fs * 0.49) / Fs) / std::tan(M_PI * f0 / Fs), o = 1 - w * w;
  double num = o * o + std::pow(w * A / q, 2), den = o * o + std::pow(w / (A * q), 2);
  return 10 * std::log10(num / den);
}
float percentile(std::vector<float> v, double p) {
  if (v.empty()) return 0;
  size_t k = size_t(std::clamp(p, 0.0, 1.0) * double(v.size() - 1));
  std::nth_element(v.begin(), v.begin() + long(k), v.end()); return v[k];
}
// Envelope follower (peak, attack / release in seconds).
struct Follower {
  double att, rel, v = 0;
  Follower(double a = .002, double r = .06) : att(std::exp(-1 / (a * Fs))), rel(std::exp(-1 / (r * Fs))) {}
  double run(double x) { x = std::abs(x); v = x > v ? att * v + (1 - att) * x : rel * v + (1 - rel) * x; return v; }
};
// The dynamic band detector: how far the band stands above the whole mid, in dB.
struct BandDetector {
  Svf bp; Follower band, full;
  void set(double f, double q) { bp.bandPass(f, q); }
  double run(double mid) { double b = band.run(bp.run(mid)), a = full.run(mid); return 20 * std::log10((b + 1e-9) / (a + 1e-9)); }
};
// ITU-R BS.1770 4x interpolator (the limiter's sidechain).
const float Fir[4][12] = {
  {0.0017089843750f, 0.0109863281250f, -0.0196533203125f, 0.0332031250000f, -0.0594482421875f, 0.1373291015625f, 0.9721679687500f, -0.1022949218750f, 0.0476074218750f, -0.0266113281250f, 0.0148925781250f, -0.0083007812500f},
  {-0.0291748046875f, 0.0292968750000f, -0.0517578125000f, 0.0891113281250f, -0.1665039062500f, 0.4650878906250f, 0.7797851562500f, -0.2003173828125f, 0.1015625000000f, -0.0582275390625f, 0.0330810546875f, -0.0189208984375f},
  {-0.0189208984375f, 0.0330810546875f, -0.0582275390625f, 0.1015625000000f, -0.2003173828125f, 0.7797851562500f, 0.4650878906250f, -0.1665039062500f, 0.0891113281250f, -0.0517578125000f, 0.0292968750000f, -0.0291748046875f},
  {-0.0083007812500f, 0.0148925781250f, -0.0266113281250f, 0.0476074218750f, -0.1022949218750f, 0.9721679687500f, 0.1373291015625f, -0.0594482421875f, 0.0332031250000f, -0.0196533203125f, 0.0109863281250f, 0.0017089843750f}};
// Half-band low-pass (31 taps, Blackman-windowed sinc at a quarter of the 2x rate) for the clipper.
struct HalfBand {
  static constexpr int Taps = 31;
  float h[Taps];
  HalfBand() {
    double sum = 0;
    for (int i = 0; i < Taps; i++) {
      double n = i - (Taps - 1) / 2.0, x = M_PI * n / 2, sinc = n == 0 ? 1 : std::sin(x) / x;
      double w = 0.42 - 0.5 * std::cos(2 * M_PI * i / (Taps - 1)) + 0.08 * std::cos(4 * M_PI * i / (Taps - 1));
      h[i] = float(sinc * w); sum += h[i];
    }
    for (float &v : h) v = float(v / sum);
  }
};
const HalfBand &halfBand() { static const HalfBand b; return b; }

// ---- The shaping stages (1 .. 8): M/S for the side moves, then glue on L/R.
struct Shaper {
  const MasterPlan &p;
  Svf dc[2], monoHp, eqM[8], eqS[8], tiltLoM, tiltHiM, tiltLoS, tiltHiS, airS, widthS, mudM, mudS, deessM, scHp[2], exHp1[2], exHp2[2];
  BandDetector mudDet, deessDet;
  double mudThr = 0, deessThr = 0, mudGr = 0, deessGr = 0, glueThr = 0, glueGr = 0;
  int eqCount = 0, tick = 0;
  bool on[MasterStages];
  double mudCut, deessCut, exMix, glueR;
  explicit Shaper(const MasterPlan &plan) : p(plan) {
    for (int s = 0; s < MasterStages; s++) on[s] = p.on[s] && p.amount[s] > 0;
    for (auto &f : dc) f.highPass(p.subsonic, 0.7071);
    monoHp.highPass(std::max(20.f, p.monoBelow), 0.7071);
    eqCount = on[StageEq] ? int(std::min<size_t>(p.eq.size(), 8)) : 0;
    for (int i = 0; i < eqCount; i++) { eqM[i].bell(p.eq[i].freq, p.eq[i].q, p.eq[i].gain * p.amount[StageEq]); eqS[i] = eqM[i]; }
    double t = p.character * 2;   // a tilt about 1 kHz from a shelf pair: +-2 dB per dB/oct
    tiltLoM.lowShelf(300, 0.5, -t); tiltHiM.highShelf(3000, 0.5, t); tiltLoS = tiltLoM; tiltHiS = tiltHiM;
    airS.highShelf(8000, 0.7071, p.sideAir * p.amount[StageAir]);
    widthS.highShelf(300, 0.7071, p.width * p.amount[StageWidth]);
    mudCut = p.mudCut * p.amount[StageMud]; deessCut = p.deessCut * p.amount[StageDeess];
    exMix = p.exciterMix * p.amount[StageAir]; glueR = 1 + (p.glueRatio - 1) * p.amount[StageGlue];
    mudM.bell(std::max(50.f, p.mudFreq), 1.2, 0); mudS = mudM; deessM.bell(std::max(1000.f, p.deessFreq), 2, 0);
    mudDet.set(std::max(50.f, p.mudFreq), 1.2); deessDet.set(std::max(1000.f, p.deessFreq), 2);
    for (auto &f : scHp) f.highPass(100, 0.7071);
    for (auto &f : exHp1) f.highPass(3500, 0.7071);
    for (auto &f : exHp2) f.highPass(3500, 0.7071);
  }
  void run(float *x, size_t n) {
    for (size_t i = 0; i < n; i++) {
      double l = x[i * 2], r = x[i * 2 + 1];
      l = dc[0].run(l); r = dc[1].run(r);   // stage 1 is always on: DC never reaches the limiter
      double m = (l + r) * .5, s = (l - r) * .5;
      if (on[StageMonoBass]) s = monoHp.run(s);
      for (int k = 0; k < eqCount; k++) { m = eqM[k].run(m); s = eqS[k].run(s); }
      if (p.character != 0) { m = tiltHiM.run(tiltLoM.run(m)); s = tiltHiS.run(tiltLoS.run(s)); }
      // Dynamic bands: the cut follows how far the band stands above the mid; gains update every 32 samples.
      bool update = (tick++ & 31) == 0;
      if (on[StageMud]) {
        double ex = mudDet.run(m) - mudThr, target = std::clamp(ex * 0.75, 0.0, mudCut);
        mudGr += (target - mudGr) * 0.002;
        if (update) { mudM.bell(p.mudFreq, 1.2, -mudGr); mudS.bell(p.mudFreq, 1.2, -mudGr); }
        m = mudM.run(m); s = mudS.run(s);
      }
      if (on[StageDeess]) {
        double ex = deessDet.run(m) - deessThr, target = std::clamp(ex * 0.75, 0.0, deessCut);
        deessGr += (target - deessGr) * (target > deessGr ? 0.05 : 0.0005);
        if (update) deessM.bell(p.deessFreq, 2, -deessGr);
        m = deessM.run(m);
      }
      if (on[StageAir]) {
        if (exMix > 0) {   // harmonics generated from the top only, then high-passed again
          double hm = exHp1[0].run(m), hs = exHp1[1].run(s);
          m += exMix * exHp2[0].run(std::tanh(hm * 4) / 4);
          s += exMix * exHp2[1].run(std::tanh(hs * 4) / 4);
        }
        if (p.sideAir != 0) s = airS.run(s);
      }
      if (on[StageWidth]) s = widthS.run(s);
      l = m + s; r = m - s;
      if (on[StageGlue]) {
        double lvl = 20 * std::log10(std::max(std::abs(scHp[0].run(l)), std::abs(scHp[1].run(r))) + 1e-9);
        constexpr double W = 8;
        double over = lvl - glueThr, y;
        if (2 * over < -W) y = lvl; else if (2 * std::abs(over) <= W) y = lvl + (1 / glueR - 1) * std::pow(over + W / 2, 2) / (2 * W); else y = glueThr + over / glueR;
        double target = lvl - y;   // gain reduction (dB), smoothed in the log domain: 25 ms attack, 300 ms release
        glueGr += (target - glueGr) * (target > glueGr ? 1 - std::exp(-1 / (0.025 * Fs)) : 1 - std::exp(-1 / (0.3 * Fs)));
        double g = std::pow(10, -glueGr / 20); l *= g; r *= g;
      }
      x[i * 2] = float(l); x[i * 2 + 1] = float(r);
    }
  }
};
// ---- Stages 9 .. 10: gain, soft clip (2x), look-ahead true-peak limiter. Latency compensated.
struct Finisher {
  double gain, ceiling, clipLevel; bool clip;
  // limiter
  static constexpr int L = 132;   // 3 ms look-ahead
  std::vector<float> delay; std::vector<double> req, hold; size_t at = 0;
  float tp[2][24] = {}; int tw = 0; double boxSum = 0, rel = 0, relCoef;
  std::vector<double> holdRing; size_t holdAt = 0;
  // sliding minimum of the last L+1 required gains: a monotonic queue (O(1) per sample)
  std::vector<std::pair<uint64_t, double>> mq; size_t mqHead = 0, mqTail = 0;
  // stats
  double peakGr = 0; std::vector<float> blockGr; double blockSum = 0; int blockN = 0;
  Finisher(double gainDb, double ceilingDb, bool clipOn, double clipDb) : gain(dbToGain(gainDb)), ceiling(dbToGain(ceilingDb)), clipLevel(dbToGain(ceilingDb + clipDb)), clip(clipOn) {
    delay.assign(size_t(L) * 2, 0.f); req.assign(size_t(L + 1), 1.0); holdRing.assign(size_t(L + 1), 1.0);
    mq.assign(size_t(L + 2), {0, 1.0});
    relCoef = 1 - std::exp(-1 / (0.15 * Fs));
    boxSum = L + 1;   // the hold ring starts at unity gain
  }
  static constexpr int ClipLatency = (HalfBand::Taps - 1) / 2;   // up (15) + down (15) at 2x = 15 base-rate samples
  static constexpr int Latency = ClipLatency + L;
  double soft(double v) const {   // linear to 70 % of the level, then a tanh knee that never passes it
    double a = std::abs(v), k = 0.7 * clipLevel;
    if (a <= k) return v;
    double y = k + (clipLevel - k) * std::tanh((a - k) / (clipLevel - k));
    return v < 0 ? -y : y;
  }
  // The clipper: upsample 2x (zero-stuffed, half-band), clip, half-band again and keep the even
  // phase, so the delay is exactly ClipLatency base-rate samples.
  // Histories written twice (at i and i + Taps), so each filter reads one contiguous run.
  float upc[2][2 * HalfBand::Taps] = {}, dnc[2][2 * HalfBand::Taps] = {}; int uix[2] = {0, 0}, dix[2] = {0, 0};
  static float dot(const float *h, const float *x) { float a = 0; for (int k = 0; k < HalfBand::Taps; k++) a += h[k] * x[HalfBand::Taps - 1 - k]; return a; }
  float clipChannel(int c, float x) {
    constexpr int T = HalfBand::Taps; const float *h = halfBand().h; float res = 0;
    for (int ph = 0; ph < 2; ph++) {
      float v = ph == 0 ? x * 2 : 0;
      upc[c][uix[c]] = upc[c][uix[c] + T] = v;
      float acc = dot(h, &upc[c][uix[c] + 1]);   // newest at [uix + T], oldest at [uix + 1]
      uix[c] = (uix[c] + 1) % T;
      float y = float(soft(acc));
      dnc[c][dix[c]] = dnc[c][dix[c] + T] = y;
      if (ph == 0) res = dot(h, &dnc[c][dix[c] + 1]);
      dix[c] = (dix[c] + 1) % T;
    }
    return res;
  }
  // One frame in, one (delayed by Latency) out.
  void run(float &l, float &r) {
    double a = l * gain, b = r * gain;
    if (clip) { a = clipChannel(0, float(a)); b = clipChannel(1, float(b)); }
    else { a = clipDelay(0, float(a)); b = clipDelay(1, float(b)); }
    // the required gain at this sample, from the true peak around it
    double pk = std::max(std::abs(a), std::abs(b));
    float v[2] = {float(a), float(b)};
    for (int c = 0; c < 2; c++) { tp[c][tw] = tp[c][tw + 12] = v[c]; for (int ph = 0; ph < 4; ph++) { float t = 0; for (int k = 0; k < 12; k++) t += Fir[ph][k] * tp[c][tw + 12 - k]; pk = std::max(pk, double(std::abs(t))); } }
    tw = (tw + 1) % 12;
    double g = pk > ceiling ? ceiling / pk : 1.0;
    // hold: the minimum of the last L+1 required gains (L = 132: a plain scan, cheap offline)
    {   // push g, drop larger values behind it, expire the one that left the window
      const size_t cap = mq.size();
      while (mqTail != mqHead && mq[(mqTail + cap - 1) % cap].second >= g) mqTail = (mqTail + cap - 1) % cap;
      mq[mqTail] = {at, g}; mqTail = (mqTail + 1) % cap;
      while (mq[mqHead].first + L < at) mqHead = (mqHead + 1) % cap;
    }
    double h = std::min(1.0, mq[mqHead].second);   // (the window starts full of unity gains)
    // box average of the last L+1 holds. Every hold in it covers the sample L back, so the
    // average never exceeds the gain that sample requires: the audio is delayed by exactly L.
    boxSum += h - holdRing[holdAt]; holdRing[holdAt] = h; holdAt = (holdAt + 1) % (L + 1);
    double smooth = std::min(1.0, boxSum / (L + 1));
    // release, in the dB domain
    double dbS = 20 * std::log10(std::max(smooth, 1e-6));
    if (dbS < rel) rel = dbS; else rel += (dbS - rel) * relCoef;
    double out = std::pow(10, rel / 20);
    size_t slot = at % size_t(L);
    float dl = delay[slot * 2], dr = delay[slot * 2 + 1];
    delay[slot * 2] = float(a); delay[slot * 2 + 1] = float(b);
    at++;
    l = float(dl * out); r = float(dr * out);
    double gr = -rel; peakGr = std::max(peakGr, gr); blockSum += gr;
    if (++blockN == 4410) { blockGr.push_back(float(blockSum / blockN)); blockSum = 0; blockN = 0; }
  }
  float plainDelay[2][ClipLatency] = {}; int pix[2] = {0, 0};
  float clipDelay(int c, float x) {   // the same latency as the clipper, without clipping
    float y = plainDelay[c][pix[c]]; plainDelay[c][pix[c]] = x; pix[c] = (pix[c] + 1) % ClipLatency; return y;
  }
  double averageGr() const {   // over the loudest tenth of 100 ms blocks
    if (blockGr.empty()) return 0;
    auto v = blockGr; std::sort(v.begin(), v.end(), std::greater<float>());
    size_t n = std::max<size_t>(1, v.size() / 10); double s = 0; for (size_t i = 0; i < n; i++) s += v[i]; return s / double(n);
  }
};
} // namespace

const char *masterStageName(int s) { return StageNames[std::clamp(s, 0, MasterStages - 1)]; }
float masterTarget(const MasterPlan &p) { return p.target == 1 ? -14.f : p.target == 2 ? -10.f : p.autoLoudness; }
float masterCeiling(const MasterPlan &p) { return masterTarget(p) > -12 ? -1.5f : -1.0f; }

// ---- The evidence -> moves mapping (docs/STUDIO.md, "Chain and the evidence"). Thresholds [H].
void proposeMaster(const StudioProfile &pr, MasterPlan &p) {
  MasterPlan d; d.target = p.target; d.character = p.character; d.source = p.source; p = d;
  p.amount.fill(1.f);
  auto maxIn = [&](float lo, float hi, float &at) { float best = -1e9f; at = 0; for (int b = 0; b < ProfileBands; b++) { float f = profileBandCentre(b); if (f >= lo && f <= hi && pr.deviation[b] > best) { best = pr.deviation[b]; at = f; } } return best; };
  auto minIn = [&](float lo, float hi, float &at) { float best = 1e9f; at = 0; for (int b = 0; b < ProfileBands; b++) { float f = profileBandCentre(b); if (f >= lo && f <= hi && pr.deviation[b] < best) { best = pr.deviation[b]; at = f; } } return best; };
  float at;
  // 1 subsonic
  float rumble = maxIn(20, 31.5f, at);
  p.on[StageSubsonic] = true; p.subsonic = rumble > 3 ? 25.f : 5.f;
  p.why[StageSubsonic] = rumble > 3 ? "SUB " + dbs(rumble) + " OVER TARGET: HIGH-PASS 25 HZ" : "DC REMOVAL (5 HZ)";
  // 2 mono low end
  if (pr.lowCorrelation < 0.5f || pr.lowSideToMid > -10) {
    p.on[StageMonoBass] = true; p.monoBelow = pr.lowCorrelation < 0.2f ? 150.f : 120.f;
    p.why[StageMonoBass] = "LOW END CORRELATION " + std::to_string(pr.lowCorrelation).substr(0, 4) + ": SIDE HIGH-PASS " + hz(p.monoBelow);
  } else p.why[StageMonoBass] = "LOW END ALREADY MONO-SAFE";
  // 4 / 5 dynamic bands first: their regions stay out of the static fit
  float mud = maxIn(200, 500, at), mudAt = at;
  bool mudDynamic = mud > 2 && pr.variation[2] > 6;
  if (mudDynamic) { p.on[StageMud] = true; p.mudFreq = mudAt; p.mudCut = std::min(4.f, mud); p.why[StageMud] = "MUD " + dbs(mud) + " AT " + hz(mudAt) + ", SWELLS " + dbs(pr.variation[2], false); }
  else p.why[StageMud] = mud > 2 ? "MUD IS STEADY: CORRECTIVE EQ" : "NO MUD";
  float harsh = maxIn(5000, 9000, at), harshAt = at;
  bool harshFound = harsh > 2 || pr.variation[5] > 6;
  if (harshFound) { p.on[StageDeess] = true; p.deessFreq = harsh > 2 ? harshAt : 7000.f; p.deessCut = std::clamp(std::max(harsh, 2.f), 2.f, 4.f); p.why[StageDeess] = "HARSH " + dbs(harsh) + " AT " + hz(p.deessFreq) + ", SPREAD " + dbs(pr.variation[5], false); }
  else p.why[StageDeess] = "NO HARSHNESS";
  // 3 corrective EQ: up to 6 bells, 60 % of the deviation, +-3 dB, ignoring under 1 dB
  {
    std::array<float, ProfileBands> want{};
    for (int b = 0; b < ProfileBands; b++) {
      float f = profileBandCentre(b);
      if (f < 40 || f > 14000) continue;
      if (mudDynamic && f >= 200 && f <= 500) continue;
      if (harshFound && f >= 5000 && f <= 9000) continue;
      float c = -0.6f * pr.deviation[b];
      if (c > 0 && harshFound && f >= 2000 && f <= 9000) c = 0;       // clarity before presence: no boost into harshness
      if (c > 0 && pr.bandLimit > 0 && f > pr.bandLimit) c = 0;       // nothing up there to boost: the exciter's job
      want[b] = c;
    }
    std::string list;
    std::array<bool, ProfileBands> used{};
    for (int n = 0; n < 6; n++) {
      int best = -1; float mag = 1.f;
      for (int b = 0; b < ProfileBands; b++) if (!used[b] && std::abs(want[b]) > mag) { mag = std::abs(want[b]); best = b; }
      if (best < 0) break;
      // Each third octave once, its neighbours too: a capped band never pulls the next one back.
      for (int k = std::max(0, best - 1); k <= std::min(ProfileBands - 1, best + 1); k++) used[k] = true;
      float f0 = profileBandCentre(best), cap = f0 < 60 ? 1.5f : 3.f;   // little boost where speakers cannot follow
      EqBand e; e.freq = f0; e.gain = std::clamp(want[best], -3.f, cap); e.q = 1.4f;
      p.eq.push_back(e);
      for (int b = 0; b < ProfileBands; b++) want[b] -= float(bellDb(profileBandCentre(b), e.freq, e.q, e.gain));
      if (p.eq.size() <= 3) { char b[24]; std::snprintf(b, sizeof b, "%+.1f@%s", e.gain, e.freq >= 1000 ? (std::to_string(int(e.freq / 100) / 10) + "." + std::to_string(int(e.freq / 100) % 10) + "K").c_str() : std::to_string(int(e.freq)).c_str()); list += (list.empty() ? "" : ", ") + std::string(b); }
    }
    p.on[StageEq] = !p.eq.empty();
    p.why[StageEq] = p.eq.empty() ? "SPECTRUM WITHIN 1 DB OF TARGET" : std::to_string(p.eq.size()) + " BANDS: " + list + (p.eq.size() > 3 ? " +" + std::to_string(p.eq.size() - 3) + " MORE" : "");
  }
  // 6 air: harmonics if the top octave is missing; a side shelf if air is short and there is a side
  float air = minIn(10000, 16000, at);
  if (pr.bandLimit > 0) { p.on[StageAir] = true; p.exciterMix = 0.05f; p.why[StageAir] = "TOP FALLS AWAY ABOVE " + hz(pr.bandLimit) + ": EXCITER 5 %"; }
  if (air < -2 && pr.bandLimit == 0 && pr.correlation < 0.98f && !harshFound) { p.on[StageAir] = true; p.sideAir = 1.f; p.why[StageAir] = "AIR " + dbs(air) + ": SIDE SHELF +1 DB ABOVE 8 KHZ"; }
  if (!p.on[StageAir]) p.why[StageAir] = "AIR IS PRESENT";
  // 7 width
  if (pr.sideToMid < -15 && pr.correlation > 0.9f) { p.on[StageWidth] = true; p.width = 1.5f; p.why[StageWidth] = "NARROW (SIDE " + dbs(pr.sideToMid, false) + "): SIDE +1.5 DB ABOVE 300 HZ"; }
  else p.why[StageWidth] = "WIDTH IS FINE";
  // 8 glue
  if (pr.lraValid && pr.lra > 10 && (pr.neutral || pr.family[2] < 0.5f)) { p.on[StageGlue] = true; p.glueRatio = 1.8f; p.why[StageGlue] = "RANGE " + dbs(pr.lra, false).substr(0, 4) + " LU: 1.8:1, 25 MS ATTACK"; }
  else p.why[StageGlue] = pr.lraValid ? "DYNAMICS ALREADY HOLD TOGETHER" : "UNDER 60 S: NO RANGE TO JUDGE";
  // 9 soft clip: not for acoustic material
  p.on[StageClip] = pr.neutral || pr.family[2] < 0.5f; p.clipDb = 1.5f;
  p.why[StageClip] = p.on[StageClip] ? "SHAVES PEAKS ABOVE CEILING +1.5 DB (2X OVERSAMPLED)" : "ACOUSTIC: PEAKS LEFT TO THE LIMITER";
  // 10 limiter, and the loudness the evidence asks for
  p.on[StageLimiter] = true; p.autoLoudness = pr.targetLoudness; p.plrFloor = pr.plrFloor;
  p.why[StageLimiter] = "TRUE-PEAK, 3 MS LOOK-AHEAD; PLR FLOOR " + dbs(p.plrFloor, false);
}
float masterReach(const MasterPlan &p, int target) {
  MasterPlan q = p; q.target = target;
  return std::min(masterTarget(q), masterCeiling(q) - q.plrFloor);
}
std::string masterSignature(const MasterPlan &p) {
  char b[64]; std::snprintf(b, sizeof b, "t%d c%.1f s%d ", p.target, p.character, p.source);
  std::string sig = b;
  for (int st = 0; st < MasterStages; st++) sig += p.on[size_t(st)] ? '1' : '0';
  return sig;
}
std::string masterStageSummary(const MasterPlan &p, int s) { return p.why[size_t(std::clamp(s, 0, MasterStages - 1))]; }

bool renderMaster(const std::string &in, const std::string &out, const std::string &work, const MasterPlan &plan, MasterReport &rep,
                  std::atomic<float> *progress, const std::atomic<bool> *cancel, std::string &err) {
  namespace fs = std::filesystem;
  auto stopped = [&] { return cancel && cancel->load(std::memory_order_relaxed); };
  auto report = [&](double v) { if (progress) progress->store(float(v), std::memory_order_relaxed); };
  constexpr size_t Chunk = 16384;
  std::vector<float> buf(Chunk * 2);
  StudioWavReader src;
  if (!src.open(in, err)) return false;
  const uint64_t frames = src.frames();
  if (frames < 44100 * 3) { err = "TOO SHORT TO MASTER (UNDER 3 S)"; return false; }
  MasterPlan p = plan;
  // ---- pass 0: the dynamic thresholds, from the take itself
  Shaper shaper(p);
  {
    BandDetector mud, ess; mud.set(std::max(50.f, p.mudFreq), 1.2); ess.set(std::max(1000.f, p.deessFreq), 2);
    Svf hp[2]; for (auto &f : hp) f.highPass(100, 0.7071);
    std::vector<float> mv, ev, gv; uint64_t n = 0; float glueMax = 0; int k = 0;
    while (size_t got = src.read(buf.data(), Chunk)) {
      if (stopped()) { err = "CANCELLED"; return false; }
      for (size_t i = 0; i < got; i++, n++) {
        double l = buf[i * 2], r = buf[i * 2 + 1], m = (l + r) * .5;
        double dm = shaper.on[StageMud] ? mud.run(m) : 0, de = shaper.on[StageDeess] ? ess.run(m) : 0;
        glueMax = std::max(glueMax, float(std::max(std::abs(hp[0].run(l)), std::abs(hp[1].run(r)))));
        if (++k == 441) { k = 0; if (shaper.on[StageMud]) mv.push_back(float(dm)); if (shaper.on[StageDeess]) ev.push_back(float(de)); gv.push_back(20 * std::log10(glueMax + 1e-9f)); glueMax = 0; }
      }
      report(0.10 * double(n) / double(frames));
    }
    auto loud = [&](std::vector<float> v) { std::vector<float> o; float top = percentile(v, 1); for (float x : v) if (x > top - 40) o.push_back(x); return o; };
    shaper.mudThr = percentile(mv, .80); shaper.deessThr = percentile(ev, .85);
    shaper.glueThr = percentile(loud(gv), .70);
  }
  // ---- pass 1: shaping (stages 1 .. 8) into the work file
  float shapedLoudness;
  {
    if (!src.seek(0)) { err = "CANNOT READ THE TAKE"; return false; }
    StudioWavWriter w; if (!w.open(work, 32, err)) return false;
    LoudnessMeter meter; uint64_t n = 0;
    while (size_t got = src.read(buf.data(), Chunk)) {
      if (stopped()) { w.close(); fs::remove(work); err = "CANCELLED"; return false; }
      shaper.run(buf.data(), got); meter.add(buf.data(), got);
      if (!w.write(buf.data(), got)) { w.close(); fs::remove(work); err = "CARD WRITE FAILED"; return false; }
      n += got; report(0.10 + 0.25 * double(n) / double(frames));
    }
    if (!w.close()) { fs::remove(work); err = "CARD WRITE FAILED"; return false; }
    shapedLoudness = meter.integrated();
  }
  // ---- the finishing pass: gain, clip, limiter; measured, and written on the last run
  double ceiling = masterCeiling(p) - 0.1;   // aim 0.1 dB under the ceiling; nothing above it is accepted
  auto finish = [&](double gainDb, double ceil, StudioWavWriter *writer, double from, double span, MasterReport &r) -> bool {
    StudioWavReader shaped; if (!shaped.open(work, err)) return false;
    Finisher fin(gainDb, ceil, p.on[StageClip] && p.amount[StageClip] > 0, p.clipDb * std::max(0.25f, p.amount[StageClip]));
    LoudnessMeter meter; uint64_t n = 0, skip = Finisher::Latency, emitted = 0;
    std::vector<float> outBuf(Chunk * 2);
    auto emit = [&](size_t count) -> bool {
      meter.add(outBuf.data(), count); emitted += count;
      return !writer || writer->write(outBuf.data(), count);
    };
    size_t fill = 0;
    auto push = [&](float l, float rr) -> bool {
      fin.run(l, rr);
      if (skip) { skip--; return true; }
      if (emitted + fill >= frames) return true;
      outBuf[fill * 2] = l; outBuf[fill * 2 + 1] = rr;
      if (++fill == Chunk) { if (!emit(fill)) return false; fill = 0; }
      return true;
    };
    while (size_t got = shaped.read(buf.data(), Chunk)) {
      if (stopped()) { err = "CANCELLED"; return false; }
      for (size_t i = 0; i < got; i++) if (!push(buf[i * 2], buf[i * 2 + 1])) { err = "CARD WRITE FAILED"; return false; }
      n += got; report(from + span * double(n) / double(frames));
    }
    for (int i = 0; i < Finisher::Latency; i++) if (!push(0, 0)) { err = "CARD WRITE FAILED"; return false; }   // flush the look-ahead
    if (fill && !emit(fill)) { err = "CARD WRITE FAILED"; return false; }
    r.integrated = meter.integrated(); r.truePeak = meter.truePeak(); r.shortTermMax = meter.shortTermMax();
    r.limiterPeak = float(fin.peakGr); r.limiterAverage = float(fin.averageGr()); r.gain = float(gainDb);
    r.plr = r.truePeak - r.integrated;
    return true;
  };
  // Loudness: the target, but never under the PLR floor (the true peak sits at the ceiling),
  // and never more than 4.5 dB peak / 1.5 dB average from the limiter.
  double want = std::min<double>(masterTarget(p), ceiling - p.plrFloor);
  std::string bound = want < masterTarget(p) - 0.05 ? "PLR FLOOR" : "TARGET";
  double gain = want - shapedLoudness, upper = 1e9;
  MasterReport r;
  int passes = 0;
  for (; passes < 5; passes++) {
    if (!finish(gain, ceiling, nullptr, 0.35 + passes * 0.1, 0.1, r)) { fs::remove(work); return false; }
    bool limited = r.limiterPeak > 4.5f || r.limiterAverage > 1.5f;
    if (limited) { upper = gain; gain -= std::max({double(r.limiterPeak) - 4.5, (double(r.limiterAverage) - 1.5) * 2, 0.5}); bound = "LIMITER"; continue; }
    double miss = want - r.integrated;
    if (std::abs(miss) < 0.15) break;
    gain = std::min(gain + miss * 1.1, upper - 0.1);
  }
  // ---- the master: 24-bit, TPDF dither; a true peak over the ceiling lowers it and runs again
  for (int attempt = 0; attempt < 3; attempt++) {
    StudioWavWriter w; if (!w.open(out, 24, err)) { fs::remove(work); return false; }
    if (!finish(gain, ceiling, &w, 0.85 + attempt * 0.05, 0.05, r)) { w.close(); fs::remove(out); fs::remove(work); return false; }
    if (!w.close()) { fs::remove(out); fs::remove(work); err = "CARD WRITE FAILED"; return false; }
    double over = r.truePeak - masterCeiling(p);
    if (over <= 0) break;
    ceiling -= over + 0.1;
  }
  fs::remove(work);
  r.boundBy = bound; r.passes = passes + 1;
  rep = r;
  report(1);
  return true;
}

std::string masterText(const MasterPlan &p, const MasterReport &r) {
  std::ostringstream o; o.setf(std::ios::fixed); o.precision(2);
  o << "STUDIO MASTER 1\n";
  o << "signature=" << masterSignature(p) << '\n';
  o << "source=" << (p.source ? "remix" : "mix") << "\ntarget=" << masterTarget(p) << "\nceiling=" << masterCeiling(p) << "\nplr_floor=" << p.plrFloor << "\ncharacter=" << p.character << '\n';
  for (int s = 0; s < MasterStages; s++) o << "stage=" << StageNames[s] << '|' << (p.on[s] ? "on" : "off") << '|' << p.amount[s] << '|' << p.why[s] << '\n';
  for (auto &e : p.eq) o << "eq=" << e.freq << ',' << e.gain << ',' << e.q << '\n';
  o << "integrated=" << r.integrated << "\ntrue_peak=" << r.truePeak << "\nplr=" << r.plr << "\nshort_term_max=" << r.shortTermMax << "\ngain=" << r.gain
    << "\nlimiter_peak=" << r.limiterPeak << "\nlimiter_average=" << r.limiterAverage << "\nbound_by=" << r.boundBy << "\npasses=" << r.passes << '\n';
  return o.str();
}
} // namespace amalthea
