// GRANOLA's model: names, value texts, the draws behind X and A, the LFO shapes and the key a
// recording suggests (docs/GRANOLA.md).
#include "granola.hpp"
#include "core.hpp"
#include <algorithm>
#include <cmath>
#include <complex>
#include <cstdio>
namespace amalthea {
namespace {
float unit(uint32_t &seed) { return float(randomNext(seed) >> 8) / float(1u << 24); }
float between(uint32_t &seed, float a, float b) { return a + (b - a) * unit(seed); }
std::string number(const char *format, double v) { char b[32]; std::snprintf(b, sizeof b, format, v); return b; }
} // namespace

const char *granolaParamName(int p) {
  static const char *names[] = {"POSITION", "SCAN", "SIZE", "DENSITY", "SPRAY", "SHAPE", "HARMONY", "BODY", "TONE", "LEVEL", "PITCH"};
  return p >= 0 && p < GranolaParams ? names[p] : "";
}
float granolaParamDefault(int p) {
  static const float d[] = {0.f, 0.7f, 0.6f, 0.65f, 0.25f, 0.3f, 0.f, 0.f, 0.5f, 0.75f, 0.5f};
  return p >= 0 && p < GranolaParams ? d[p] : 0.f;
}
GranolaSound::GranolaSound() { for (int p = 0; p < GranolaParams; ++p) value[size_t(p)] = granolaParamDefault(p); }

// The units, shared with the audio (granola_dsp.cpp keeps the same curves).
float granolaScanSpeed(float v) { float d = (v - .5f) * 2; return (d < 0 ? -1.f : 1.f) * d * d * 2; }   // x real time
float granolaSizeSeconds(float v) { return .005f * std::pow(200.f, v); }                                // 5 ms .. 1 s
float granolaDensityHz(float v) { return std::pow(120.f, v); }                                          // 1 .. 120 a second
float granolaSpraySeconds(float v) { return 2.f * v * v; }                                              // 0 .. 2 s

int granolaPitchSemitones(float v) { return std::clamp(int(std::lround((v - .5f) * 48)), -24, 24); }
std::string granolaParamValue(int p, float v) {
  switch (p) {
  case GPosition: return std::to_string(int(std::lround(v * 100))) + "%";
  case GScan: {
    float s = granolaScanSpeed(v);
    if (std::fabs(s) < .005f) return "STILL";
    return (s < 0 ? "< x" : "x") + number(std::fabs(s) < .1f ? "%.2f" : "%.1f", std::fabs(s)) + (s < 0 ? "" : " >");
  }
  case GSize: { float s = granolaSizeSeconds(v); return s < 1 ? std::to_string(int(std::lround(s * 1000))) + " MS" : "1 S"; }
  case GDensity: { float d = granolaDensityHz(v); return number(d < 10 ? "%.1f" : "%.0f", d) + " / S"; }
  case GSpray: { float s = granolaSpraySeconds(v); return s < 1 ? std::to_string(int(std::lround(s * 1000))) + " MS" : number("%.1f S", s); }
  case GShape: return v < .2f ? "SMOOTH" : v < .45f ? "ROUND" : v < .65f ? "FLAT" : v < .85f ? "STRUCK" : "SHARP";
  case GPitch: { int s = granolaPitchSemitones(v); return s ? (s > 0 ? "+" : "") + std::to_string(s) + " ST" : "0 ST"; }
  case GTone: { float d = (v - .5f) * 2; if (std::fabs(d) < .02f) return "OPEN"; return (d < 0 ? "DARK " : "THIN ") + std::to_string(int(std::lround(std::fabs(d) * 100))) + "%"; }
  default: return std::to_string(int(std::lround(v * 100))) + "%";
  }
}
const char *granolaSettingName(int s) {
  static const char *names[] = {"SOURCE", "SAMPLE", "TUNE", "FINE", "PAN", "WIDTH", "RING", "FILTER", "CUTOFF", "RESONANCE", "DELAY", "REVERB"};
  return s >= 0 && s < GranolaSettings ? names[s] : "";
}
const char *granolaFilterName(int f) {
  static const char *names[] = {"OFF", "LOW PASS", "HIGH PASS", "BAND PASS", "NOTCH"};
  return f >= 0 && f < GranolaFilterModes ? names[f] : "";
}
float granolaCutoffHz(float v) { return 20.f * std::pow(1000.f, v); }
std::string granolaCutoffText(float v) { float hz = granolaCutoffHz(v); return hz < 1000 ? std::to_string(int(std::lround(hz))) + " HZ" : number("%.1f KHZ", hz / 1000); }
bool GranolaFx::operator==(const GranolaFx &o) const {
  return delayTime == o.delayTime && delayFeedback == o.delayFeedback && delayTone == o.delayTone && delayLevel == o.delayLevel &&
         reverbDecay == o.reverbDecay && reverbPredelay == o.reverbPredelay && reverbWidth == o.reverbWidth &&
         reverbLow == o.reverbLow && reverbHigh == o.reverbHigh && reverbLevel == o.reverbLevel &&
         compThreshold == o.compThreshold && compRatio == o.compRatio && compAttack == o.compAttack && compRelease == o.compRelease;
}
float granolaCompThreshold(int v) { return .02f + .93f * v / 100.f; }
float granolaCompRatio(int v) { return 1 + 19 * v / 100.f; }
float granolaCompAttackSeconds(int v) { return .0001f * std::pow(1000.f, v / 100.f); }
float granolaCompReleaseSeconds(int v) { return .01f * std::pow(200.f, v / 100.f); }
int granolaSettingsFields(int tab) { return tab == GtKey ? 3 : tab == GtDelay || tab == GtCompressor ? 4 : 6; }
const char *granolaSettingsTabName(int tab) { static const char *n[] = {"KEY", "DELAY", "REVERB", "COMP"}; return n[std::clamp(tab, 0, 3)]; }
const char *granolaSettingsFieldName(int tab, int f) {
  static const char *key[] = {"ROOT", "SCALE", "TEMPO"}, *delay[] = {"TIME", "FEEDBACK", "TONE", "LEVEL"},
                    *reverb[] = {"DECAY", "PREDELAY", "WIDTH", "LOW", "HIGH", "LEVEL"}, *comp[] = {"THRESHOLD", "RATIO", "ATTACK", "RELEASE"};
  if (f < 0 || f >= granolaSettingsFields(tab)) return "";
  return tab == GtKey ? key[f] : tab == GtDelay ? delay[f] : tab == GtCompressor ? comp[f] : reverb[f];
}
namespace {
int *fxField(GranolaFx &x, int tab, int f) {
  if (tab == GtDelay) { int *d[] = {&x.delayTime, &x.delayFeedback, &x.delayTone, &x.delayLevel}; return d[f]; }
  if (tab == GtCompressor) { int *c[] = {&x.compThreshold, &x.compRatio, &x.compAttack, &x.compRelease}; return c[f]; }
  int *r[] = {&x.reverbDecay, &x.reverbPredelay, &x.reverbWidth, &x.reverbLow, &x.reverbHigh, &x.reverbLevel};
  return r[f];
}
} // namespace
std::string granolaSettingsValue(const GranolaState &g, int tab, int f) {
  if (tab == GtKey) return f == 0 ? std::string(granolaRootName(g.root)) : f == 1 ? std::string(scaleName(g.scale)) : std::to_string(g.tempo) + " BPM";
  auto &x = const_cast<GranolaFx &>(g.fx);
  int v = *fxField(x, tab, f);
  if (tab == GtCompressor) {
    auto ms = [](float s) { return s < 1 ? (s < .01f ? number("%.1f MS", s * 1000) : std::to_string(int(std::lround(s * 1000))) + " MS") : number("%.1f S", s); };
    if (f == 0) return number("%.1f DB", 20 * std::log10(granolaCompThreshold(v)));
    if (f == 1) return number("%.1f : 1", granolaCompRatio(v));
    return ms(f == 2 ? granolaCompAttackSeconds(v) : granolaCompReleaseSeconds(v));
  }
  if (tab == GtDelay && f == 0) { double s = .02 * std::pow(100.0, v / 100.0); return s < 1 ? std::to_string(int(std::lround(s * 1000))) + " MS" : number("%.2f S", s); }
  return std::to_string(v) + "%";
}
float granolaSettingsBar(const GranolaState &g, int tab, int f) {
  if (tab == GtKey) return f == 2 ? float(g.tempo - GranolaTempoMin) / (GranolaTempoMax - GranolaTempoMin) : -1;
  return *fxField(const_cast<GranolaFx &>(g.fx), tab, f) / 100.f;
}
void granolaSettingsStep(GranolaState &g, int tab, int f, int d, bool coarse) {
  if (tab == GtKey) {
    if (f == 2) { g.tempo = std::clamp(g.tempo + d * (coarse ? 10 : 1), GranolaTempoMin, GranolaTempoMax); }
    else { if (f == 0) g.root = (g.root + d + 12) % 12; else g.scale = (g.scale + d + Scales) % Scales; g.keySet = true; }
    for (auto &t : g.track) if (t.synth) ++t.synthSerial;   // the lines are in the key, at the tempo
    return;
  }
  int &v = *fxField(g.fx, tab, f);
  v = std::clamp(v + d * (coarse ? 10 : 1), 0, 100);
}
const char *granolaLfoShapeName(int s) {
  static const char *names[] = {"OFF", "SINE", "TRIANGLE", "RAMP UP", "RAMP DOWN", "SQUARE", "STEPS", "DRIFT"};
  return s >= 0 && s < GranolaLfoShapes ? names[s] : "";
}
const char *granolaRootName(int r) {
  static const char *names[] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
  return names[((r % 12) + 12) % 12];
}

// X: new values for the cloud, inside bounds that always sound (the playhead anywhere, the cloud
// never so thick it smears to noise, nor so thin it stops). LEVEL stays where it is.
void granolaRandomize(GranolaSound &t, uint32_t &seed) {
  auto &v = t.value;
  v[GPosition] = unit(seed);
  // Mostly a slow drift through the sample, sometimes still, sometimes backwards.
  float r = unit(seed);
  v[GScan] = r < .15f ? .5f : r < .35f ? between(seed, .25f, .45f) : between(seed, .56f, .78f);
  v[GSize] = between(seed, .35f, .88f);
  // Thick clouds of long grains, or sparse ones of short grains: overlap at most ~24.
  float most = std::log(24.f / granolaSizeSeconds(v[GSize])) / std::log(120.f);
  v[GDensity] = std::min(between(seed, .35f, .9f), std::max(.2f, most));
  v[GSpray] = std::pow(unit(seed), 1.5f) * .7f;
  v[GShape] = between(seed, 0.f, .85f);
  v[GHarmony] = unit(seed) < .45f ? 0.f : between(seed, .1f, .6f);
  v[GBody] = unit(seed) < .3f ? 0.f : between(seed, .25f, .9f);
  v[GTone] = unit(seed) < .3f ? .5f : between(seed, .12f, .88f);
  t.width = between(seed, .3f, 1.f);
  t.ring = between(seed, .3f, .85f);
}
// The die on the LFO page: two to four LFOs running, slow enough to be music, and two to six
// routes, each from a running LFO to a different destination. POSITION moves least: past ~30 % the
// cloud jumps around the sample instead of drifting.
void granolaRandomizeLfos(GranolaSound &t, uint32_t &seed) {
  const int running = 2 + int(randomNext(seed) % 3);
  for (int k = 0; k < GranolaLfos; ++k) {
    auto &l = t.lfo[size_t(k)];
    l.shape = k < running ? uint8_t(GLfoSine + randomNext(seed) % (GranolaLfoShapes - GLfoSine)) : uint8_t(GLfoOff);
    l.rate = GranolaRateMin * std::pow(GranolaRateMax / GranolaRateMin, std::pow(unit(seed), 1.6f));   // mostly slow
    l.phase = std::round(unit(seed) * 20) / 20;
  }
  t.mod = GranolaMatrix{};
  const int routes = 2 + int(randomNext(seed) % 5);
  for (int r = 0; r < routes; ++r) {
    int dest = int(randomNext(seed) % GranolaDests), tries = 0;
    while (tries++ < 20) {   // a destination nothing moves yet
      bool used = false;for (auto a : t.mod[size_t(dest)]) used |= a != 0;
      if (!used) break;
      dest = int(randomNext(seed) % GranolaDests);
    }
    const int lfo = int(randomNext(seed) % uint32_t(running));
    const float most = dest == GdPosition ? 30 : dest == GdResonance ? 40 : 70;
    int amount = int(std::lround(between(seed, 15, most) / 5)) * 5;
    if (unit(seed) < .3f) amount = -amount;
    t.mod[size_t(dest)][size_t(lfo)] = int8_t(amount);
  }
}
void granolaClearLfos(GranolaSound &t) { for (auto &l : t.lfo) l = GranolaLfo{}; t.mod = GranolaMatrix{}; }
bool GranolaSound::modulates(int dest) const {
  if (dest < 0 || dest >= GranolaDests) return false;
  for (int k = 0; k < GranolaLfos; ++k) if (lfo[size_t(k)].shape != GLfoOff && mod[size_t(dest)][size_t(k)] != 0) return true;
  return false;
}
const char *granolaDestName(int d) {
  static const char *names[] = {"POSITION", "SCAN", "SIZE", "DENSITY", "SPRAY", "SHAPE", "HARMONY", "BODY", "TONE",
                                "PAN", "WIDTH", "CUTOFF", "RESONANCE", "DELAY SEND", "REVERB SEND"};
  return d >= 0 && d < GranolaDests ? names[d] : "";
}
std::string granolaRateText(float hz) { return hz < 1 ? number("%.2f HZ", hz) : number("%.1f HZ", hz); }

float granolaLfoValue(int shape, double phase, float held, float drift) {
  double p = phase - std::floor(phase);
  switch (shape) {
  case GLfoSine: return float(std::sin(p * 2 * M_PI));
  case GLfoTriangle: return float(p < .5 ? p * 4 - 1 : 3 - p * 4);
  case GLfoRampUp: return float(p * 2 - 1);
  case GLfoRampDown: return float(1 - p * 2);
  case GLfoSquare: return p < .5 ? 1.f : -1.f;
  case GLfoHold: return held;
  case GLfoDrift: return drift;
  default: return 0;
  }
}

std::array<int, 6> granolaBodyNotes(int root, int scale) {
  const uint16_t mask = scaleMask(scale);
  auto has = [&](int i) { return bool(mask >> (i % 12) & 1); };
  // The third the scale holds (minor, major), else its fourth, else the fifth again.
  int third = has(3) && !has(4) ? 3 : has(4) ? 4 : has(5) ? 5 : 7;
  int fifth = has(7) ? 7 : has(6) ? 6 : has(8) ? 8 : 7;
  int base = 36 + ((root % 12) + 12) % 12;
  return {base + 12, base + 12 + fifth, base + 24, base + 24 + third, base + 24 + fifth, base + 36};
}
std::vector<int> granolaHarmonyIntervals(int scale) {
  const uint16_t mask = scaleMask(scale);
  std::vector<int> v = {12, -12, 12, 24, 7, 19};   // octaves twice as often as anything else
  if (!(mask >> 7 & 1)) v = {12, -12, 12, 24};
  if (mask >> 5 & 1) v.push_back(-7);              // the fifth below (a fourth's inversion)
  return v;
}

// The key from the chroma of the tonal content: 8192-point spectra every 4096 frames, peaks
// between 65 Hz and 2 kHz folded onto the twelve pitch classes, then the Krumhansl-Kessler major
// and minor profiles correlated against every rotation.
bool granolaProposeKey(const float *stereo, size_t frames, int rate, int &root, int &scale) {
  constexpr int N = 8192;
  if (frames < size_t(N) || rate <= 0) return false;
  std::vector<std::complex<float>> buf(N);
  std::vector<float> window(N);
  for (int i = 0; i < N; ++i) window[size_t(i)] = float(.5 - .5 * std::cos(2 * M_PI * i / (N - 1)));
  std::array<double, 12> chroma{};
  auto fft = [&](std::vector<std::complex<float>> &a) {
    for (int i = 1, j = 0; i < N; ++i) { int bit = N >> 1; for (; j & bit; bit >>= 1) j ^= bit; j ^= bit; if (i < j) std::swap(a[size_t(i)], a[size_t(j)]); }
    for (int len = 2; len <= N; len <<= 1) {
      std::complex<float> w(std::cos(float(2 * M_PI / len)), -std::sin(float(2 * M_PI / len)));
      for (int i = 0; i < N; i += len) { std::complex<float> u(1, 0);
        for (int k = 0; k < len / 2; ++k) { auto x = a[size_t(i + k)], y = a[size_t(i + k + len / 2)] * u; a[size_t(i + k)] = x + y; a[size_t(i + k + len / 2)] = x - y; u *= w; } }
    }
  };
  int windows = 0;
  std::vector<float> mag(N / 2);
  const size_t hop = std::max<size_t>(4096, (frames - N) / 48 + 1);   // at most ~48 spectra
  for (size_t at = 0; at + N <= frames; at += hop, ++windows) {
    for (int i = 0; i < N; ++i) buf[size_t(i)] = {(stereo[(at + size_t(i)) * 2] + stereo[(at + size_t(i)) * 2 + 1]) * .5f * window[size_t(i)], 0};
    fft(buf);
    for (int k = 0; k < N / 2; ++k) mag[size_t(k)] = std::abs(buf[size_t(k)]);
    const int lo = int(65.0 * N / rate), hi = std::min(N / 2 - 2, int(2000.0 * N / rate));
    for (int k = std::max(2, lo); k <= hi; ++k) {
      if (mag[size_t(k)] < mag[size_t(k - 1)] || mag[size_t(k)] < mag[size_t(k + 1)]) continue;   // peaks only
      double f = double(k) * rate / N, midi = 69 + 12 * std::log2(f / 440);
      int pc = int(std::lround(midi)) % 12;
      if (pc < 0) pc += 12;
      double off = std::fabs(midi - std::round(midi));
      chroma[size_t(pc)] += double(mag[size_t(k)]) * (1 - off);   // in tune with the grid weighs more
    }
  }
  double total = 0;
  for (double c : chroma) total += c;
  if (windows == 0 || total <= 1e-9) return false;
  static const double major[12] = {6.35, 2.23, 3.48, 2.33, 4.38, 4.09, 2.52, 5.19, 2.39, 3.66, 2.29, 2.88};
  static const double minor[12] = {6.33, 2.68, 3.52, 5.38, 2.60, 3.53, 2.54, 4.75, 3.98, 2.69, 3.34, 3.17};
  auto correlate = [&](const double *profile, int r) {
    double mx = 0, my = 0;
    for (int i = 0; i < 12; ++i) { mx += chroma[size_t((i + r) % 12)]; my += profile[i]; }
    mx /= 12; my /= 12;
    double sxy = 0, sxx = 0, syy = 0;
    for (int i = 0; i < 12; ++i) { double x = chroma[size_t((i + r) % 12)] - mx, y = profile[i] - my; sxy += x * y; sxx += x * x; syy += y * y; }
    return sxx > 0 && syy > 0 ? sxy / std::sqrt(sxx * syy) : 0;
  };
  double best = -2;
  for (int r = 0; r < 12; ++r) {
    double a = correlate(major, r), b = correlate(minor, r);
    if (a > best) { best = a; root = r; scale = 3; }
    if (b > best) { best = b; root = r; scale = 2; }
  }
  return best > .45;
}
} // namespace amalthea
