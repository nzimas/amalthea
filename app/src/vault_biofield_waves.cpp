// SPDX-License-Identifier: GPL-3.0-or-later
// The Biofield's wave memory. Its program reads waves in the form made
// here: a wave is 128 samples, then half as many five times over, down to 2. Shapes 5 to 72 are made by
// formula from what each name says (a sync sweep, a pulse closing, a vowel, a string dying away). Shapes 73 to 123
// are in vault_biofield_tables.inc. The last three waves of a
// table are a triangle, a square and a saw.
#include "vault_biofield_waves.hpp"
#include <array>
#include <complex>
#include <cstring>
namespace amalthea {
namespace {
#include "vault_biofield_tables.inc"
constexpr float Pi = 3.14159265358979f;
constexpr int Half = 63, Fine = 512;
const char *const Names[BloMade] = {"ALT 1", "ALT 2", "RESONANT", "RESONANT2", "MALLETSYN", "SQR-SWEEP", "BELLISH", "PUL-SWEEP", "SAW-SWEEP", "MELLOWSAW", "FEEDBACK", "ADD HARM", "RESO 3 HP", "WIND SYN", "HIGH HARM", "CLIPPER", "ORGAN SYN", "SQUARESAW", "FORMANT1", "POLATED",
  "TRANSIENT", "ELECTRICP", "ROBOTIC", "STRONGHRM", "PERCORGAN", "CLIPSWEEP", "RESOHARMS", "2 ECHOES", "FORMANT2", "FMNTVOCAL", "MICROSYNC", "MICRO PWM", "GLASSY", "SQUARE HP", "SAWSYNC1", "SAWSYNC2", "SAWSYNC3", "PULSYNC1", "PULSYNC2", "PULSYNC3", "SINSYNC1", "SINSYNC2", "SINSYNC3",
  "PWM PULSE", "PWM SAW", "FUZZ WAVE", "DISTORTED", "HEAVYFUZZ", "FUZZ SYNC", "K+STRONG1", "K+STRONG2", "K+STRONG3", "1-2-3-4-5", "19/TWENTY", "WAVETRIP1", "WAVETRIP2", "WAVETRIP3", "WAVETRIP4", "MALEVOICE", "LOW PIANO", "RESOSWEEP", "XMAS BELL", "FM PIANO", "FAT ORGAN", "VIBES", "CHORUS 2", "TRUE PWM", "UPPERWAVES"};
float mix(float a, float b, float t) { return a + (b - a) * t; }
float frac(float p) { return p - std::floor(p); }
float saw(float p) { return 2 * frac(p) - 1; }
float hash(uint32_t a, uint32_t b, uint32_t c = 0) { uint32_t h = a * 0x9e3779b1u ^ b * 0x85ebca77u ^ c * 0xc2b2ae3du; h ^= h >> 15; h *= 0x2c1b3c6du; h ^= h >> 12; h *= 0x297a2d39u; h ^= h >> 15; return float(h >> 8) / 16777216.f; }
float peak(float k, float at, float wide) { const float d = (k - at) / wide; return std::exp(-d * d); }
struct Spectrum { std::array<std::complex<float>, Half + 1> h{}; void sine(int k, float a, float phase = 0) { h[size_t(k)] += a * std::polar(1.f, phase); } };   // each: a sine of so much, begun so far on

void transform(std::array<std::complex<float>, Fine> &x) {
  for (int i = 1, j = 0; i < Fine; ++i) { int bit = Fine >> 1; for (; j & bit; bit >>= 1) j ^= bit; j ^= bit; if (i < j) std::swap(x[size_t(i)], x[size_t(j)]); }
  static const auto turn = [] { std::array<std::complex<float>, Fine / 2> t; for (int k = 0; k < Fine / 2; ++k) t[size_t(k)] = std::polar(1.f, -2 * Pi * float(k) / Fine); return t; }();
  for (int n = 2; n <= Fine; n <<= 1) for (int i = 0; i < Fine; i += n) for (int k = 0; k < n / 2; ++k) { const auto a = x[size_t(i + k)], b = x[size_t(i + k + n / 2)] * turn[size_t(k * (Fine / n))]; x[size_t(i + k)] = a + b; x[size_t(i + k + n / 2)] = a - b; }
}
template <class F> void shape(Spectrum &s, F f) {   // a wave given as a curve
  static std::array<std::complex<float>, Fine> x; for (int i = 0; i < Fine; ++i) x[size_t(i)] = f((float(i) + .5f) / Fine); transform(x);
  for (int k = 1; k <= Half; ++k) s.h[size_t(k)] += x[size_t(k)] * std::complex<float>(0, 2.f / Fine);   // (sines)
}
float vowel(float k, const float (*v)[3], int n, float x, float narrow) {   // formants on the harmonic scale of a low voice, gliding from one to the next
  const float p = x * float(n - 1); const int a = std::min(int(p), n - 2); const float t = p - float(a), s = t * t * (3 - 2 * t); float y = 0; static const float loud[] = {1, .6f, .35f}; for (int f = 0; f < 3; ++f) y += loud[f] * peak(k, mix(v[a][f], v[a + 1][f], s), narrow * (1 + .35f * float(f))); return y;
}
void frame(int t, float x, Spectrum &s) {
  auto all = [&](auto f) { for (int k = 1; k <= Half; ++k) s.sine(k, f(float(k))); }; auto odd = [](float k) { return int(k) & 1 ? 1.f : 0.f; };
  auto low = [](float k, float c) { return 1 / (1 + std::pow(k / c, 4.f)); }; auto high = [](float k, float c) { const float r = std::pow(k / c, 4.f); return r / (1 + r); }; const float up = std::pow(40.f, x);   // 1 .. 40
  auto trip = [&](uint32_t seed, int keys, float tilt, float sparse) { const float p = x * float(keys - 1); const int a = std::min(int(p), keys - 2); const float u = p - float(a), q = u * u * (3 - 2 * u); for (int k = 1; k <= Half; ++k) { auto one = [&](int key) { const float r = hash(seed, uint32_t(k), uint32_t(key)); const float on = hash(seed + 77, uint32_t(k), uint32_t(key)) > sparse || k == 1 ? 1.f : .04f; return on * (.15f + r * r) * std::pow(float(k), -tilt); }; s.sine(k, mix(one(a), one(a + 1), q), hash(seed + 5, uint32_t(k)) * 2 * Pi); } };
  auto sync = [&](int kind, float most) { const float r = 1 + (most - 1) * x; shape(s, [&](float p) { const float q = p * r; return kind == 0 ? saw(q) : kind == 1 ? (frac(q) < .5f ? 1.f : -1.f) : std::sin(2 * Pi * q); }); };
  auto fm = [&](float ratio, float index, float a) { shape(s, [&](float p) { return a * std::sin(2 * Pi * p + index * std::sin(2 * Pi * p * ratio)); }); };
  switch (t) {
    case 0: all([&](float k) { return std::pow(k, -mix(3.2f, .8f, x)); }); break;
    case 1: all([&](float k) { return (odd(k) + (1 - odd(k)) * x) * std::pow(k, -1.5f + .5f * x); }); break;
    case 2: all([&](float k) { return low(k, up * 1.3f) / k + .55f * peak(k, up, .8f + up * .06f); }); break;
    case 3: all([&](float k) { return odd(k) * low(k, up * 1.2f) / k + .8f * peak(k, up, .7f + up * .03f); }); break;
    case 4: s.sine(1, 1); s.sine(4, mix(.9f, .05f, x)); s.sine(10, mix(.7f, 0, std::min(1.f, x * 1.6f))); s.sine(19, mix(.5f, 0, std::min(1.f, x * 2.5f))); s.sine(2, .15f * x); break;
    case 5: all([&](float k) { return odd(k) / k * low(k, up); }); break;
    case 6: { static const int p[] = {1, 3, 7, 11, 17, 26, 38, 53}; for (int i = 0; i < 8; ++i) s.sine(p[i], (.35f + .65f * std::pow(std::sin(Pi * (x * 1.7f + float(i) * .23f)), 2.f)) / std::sqrt(1 + float(i)), float(i)); break; }
    case 7: all([&](float k) { return std::sin(Pi * k * .1f) / k * 4 * low(k, up); }); break;
    case 8: all([&](float k) { return low(k, up) / k; }); break;
    case 9: all([&](float k) { return std::exp(-k * mix(.7f, .05f, x)) / std::sqrt(k); }); break;
    case 10: { const float b = 1.5f * x; float y = 0; std::array<float, Fine> w; for (int turn = 0; turn < 3; ++turn) for (int i = 0; i < Fine; ++i) { const float n = std::sin(2 * Pi * (float(i) + .5f) / Fine + b * y); y = .5f * (y + n); w[size_t(i)] = n; } shape(s, [&](float p) { return w[size_t(std::min(Fine - 1, int(p * Fine)))]; }); break; }
    case 11: { const float n = 1 + 31 * x; all([&](float k) { return std::clamp(n + 1 - k, 0.f, 1.f) / std::sqrt(k); }); break; }
    case 12: all([&](float k) { return high(k, up * .8f) / k + .7f * peak(k, up, .7f + up * .04f); }); break;
    case 13: all([&](float k) { return (odd(k) + .35f * (1 - odd(k))) * (peak(k, 2 + 9 * x, 2.2f) + .35f * peak(k, 9 + 14 * x, 3.f)) + (k == 1 ? .7f : 0.f); }); break;
    case 14: all([&](float k) { return peak(k, 8 + 40 * x, 3.5f) + (k == 1 ? .5f : 0.f); }); break;
    case 15: { const float g = std::pow(30.f, x); shape(s, [&](float p) { return std::clamp(g * std::sin(2 * Pi * p), -1.f, 1.f); }); break; }
    case 16: { static const int bar[] = {1, 2, 3, 4, 6, 8, 10, 12, 16}; for (int i = 0; i < 9; ++i) s.sine(bar[i], .1f + .9f * std::pow(std::max(0.f, std::cos((x * 8 - float(i)) * .55f)), 2.f)); break; }
    case 17: all([&](float k) { return mix(odd(k), 1, x) / k; }); break;
    case 18: { static const float v[][3] = {{7, 11, 24}, {5, 18, 25}, {3, 23, 30}, {5, 9, 24}, {3, 7, 22}}; all([&](float k) { return vowel(k, v, 5, x, 1.6f) + .2f / k; }); break; }
    case 19: trip(1901, 4, .5f, .3f); break;
    case 20: { const float calm = std::pow(1 - x, 1.5f); for (int k = 1; k <= Half; ++k) s.sine(k, k == 1 ? 1 : calm * (.2f + .5f * hash(2000, uint32_t(k), uint32_t(x * 21))) + .3f * x / float(k * k), 2 * Pi * hash(2001, uint32_t(k), uint32_t(x * 21)) * calm); break; }
    case 21: fm(1, 1.6f * (1 - x), .8f); fm(14, .9f * (1 - x) * (1 - x), .5f); break;
    case 22: { const float q = std::floor(x * 9) / 8; all([&](float k) { return (int(k) % 3 ? 1.f : .1f) * (peak(k, 4 + 16 * hash(22, uint32_t(q * 8)), 1.4f) + .7f * peak(k, 14 + 30 * hash(23, uint32_t(q * 8)), 2.f)) + .12f / k; }); break; }
    case 23: { const float n = 1 + 23 * x; all([&](float k) { return std::max(0.f, 1 - std::fabs(k - n)) + (k == 1 ? .45f : 0.f) + .06f / k; }); break; }
    case 24: s.sine(1, 1); s.sine(2, .7f); s.sine(3, mix(1, .1f, x)); s.sine(6, mix(.8f, .05f, x)); s.sine(8, .3f * (1 - x)); s.sine(16, .5f * std::max(0.f, 1 - 3 * x)); break;
    case 25: { Spectrum q; for (int k = 1; k <= Half; ++k) q.sine(k, low(float(k), up) / float(k) + .5f * peak(float(k), up, 1.2f)); std::array<float, Fine> w{}; for (int k = 1; k <= Half; ++k) for (int i = 0; i < Fine; i += 2) w[size_t(i)] += q.h[size_t(k)].real() * std::sin(2 * Pi * float((i * k) % Fine) / Fine); shape(s, [&](float p) { return std::clamp(2.4f * w[size_t(std::min(Fine - 2, int(p * Fine) & ~1))], -1.f, 1.f); }); break; }
    case 26: all([&](float k) { return .25f / k + peak(k, 2 + 12 * x, .8f) + .7f * peak(k, 5 + 22 * x, 1.f) + .5f * peak(k, 9 + 40 * x, 1.2f); }); break;
    case 27: shape(s, [&](float p) { return saw(p) + .7f * saw(p + .47f * x) + .5f * saw(p - .31f * x); }); break;
    case 28: { static const float v[][3] = {{3, 7, 22}, {4, 19, 26}, {7, 12, 25}, {3, 24, 33}}; all([&](float k) { return vowel(k, v, 4, x, 1.1f) + .1f / k; }); break; }
    case 29: { static const float v[][3] = {{7, 11, 25}, {6, 17, 25}, {4, 20, 27}, {3, 23, 31}, {5, 8, 24}, {3, 6, 23}, {7, 11, 25}}; all([&](float k) { return vowel(k, v, 7, x, 2.f) + .3f / k; }); break; }
    case 30: sync(0, 2); break;
    case 31: { const float w = mix(.5f, .34f, x); all([&](float k) { return std::sin(Pi * k * w) / k; }); break; }
    case 32: fm(7, .3f + 2.4f * x, .7f); s.sine(int(9 + 22 * x), .35f); s.sine(1, .3f); break;
    case 33: all([&](float k) { return odd(k) / k * high(k, up * .9f); }); break;
    case 34: sync(0, 3); break; case 35: sync(0, 5.5f); break; case 36: sync(0, 12); break; case 37: sync(1, 3); break; case 38: sync(1, 5.5f); break; case 39: sync(1, 12); break; case 40: sync(2, 3); break; case 41: sync(2, 5.5f); break; case 42: sync(2, 12); break;
    case 43: { const float w = mix(.5f, .04f, x); all([&](float k) { return std::sin(Pi * k * w) / k; }); break; }
    case 44: shape(s, [&](float p) { return saw(p) + saw(p + .5f * x); }); break;
    case 45: { const float g = 1 + 11 * x; shape(s, [&](float p) { return std::tanh(g * (.6f * std::sin(2 * Pi * p) + .4f * saw(p) + .25f * x)); }); break; }
    case 46: { const float g = .5f * Pi * (1 + 5 * x); shape(s, [&](float p) { return std::sin(g * std::sin(2 * Pi * p)); }); break; }
    case 47: { const float n = std::floor(12 - 10 * x), g = 1 + 6 * x; shape(s, [&](float p) { const float y = std::clamp(g * (.7f * saw(p) + .5f * std::sin(6 * Pi * p)), -1.f, 1.f); return std::round(y * n) / n; }); break; }
    case 48: { const float r = 1 + 6 * x; shape(s, [&](float p) { return std::tanh(3.5f * std::sin(2 * Pi * p * r) + .8f * std::sin(2 * Pi * p)); }); break; }
    case 49: case 50: case 51: { const float hard[] = {.6f, 2.2f, 7.f}; for (int k = 1; k <= Half; ++k) s.sine(k, (.25f + hash(uint32_t(4900 + t), uint32_t(k))) * std::exp(-float((k - 1) * (k - 1)) * .002f * hard[t - 49] * (.02f + 4 * x * x)) / std::pow(float(k), t == 50 ? .5f : .2f), 2 * Pi * hash(uint32_t(4950 + t), uint32_t(k))); break; }
    case 52: { const float n = 1 + 4 * x; for (int k = 1; k <= 5; ++k) s.sine(k, .06f + std::max(0.f, 1 - std::fabs(float(k) - n))); break; }
    case 53: s.sine(1, 1 - .6f * x); s.sine(19, .7f * (.5f + .5f * std::cos(2 * Pi * x * 3))); s.sine(20, .7f * (.5f - .5f * std::cos(2 * Pi * x * 3))); s.sine(10, .4f * x); s.sine(39, .3f * x); break;
    case 54: trip(5401, 5, .9f, .2f); break; case 55: trip(5502, 9, .45f, .55f); break; case 56: trip(5603, 17, .3f, .7f); break; case 57: trip(5704, 33, .15f, .8f); break;
    case 58: { static const float v[][3] = {{3, 6, 21}, {4, 7, 22}, {6, 10, 22}, {5, 14, 22}}; all([&](float k) { return vowel(k, v, 4, x, 1.8f) + .5f / (k * k); }); break; }
    case 59: for (int k = 1; k <= Half; ++k) s.sine(k, (.3f + .7f * hash(59, uint32_t(k))) * std::exp(-float(k) * (.04f + .5f * x)) * (k % 8 ? 1 : .15f), .3f * float(k)); break;
    case 60: all([&](float k) { return peak(k, 1 + 50 * x * std::sqrt(x), .75f) + .12f / k; }); break;
    case 61: { static const int p[] = {1, 5, 9, 14, 21, 29, 40, 52}; for (int i = 0; i < 8; ++i) s.sine(p[i], std::exp(-float(i) * (.1f + 1.4f * x)) * (.6f + .4f * hash(61, uint32_t(i))), 1.7f * float(i)); break; }
    case 62: fm(3, 2.6f * (1 - x) * (1 - x), .8f); s.sine(1, .3f * x); break;
    case 63: for (int k : {1, 2, 3, 4, 6, 8}) s.sine(k, k < 4 ? 1.f : x); s.sine(12, .5f * x * x); s.sine(16, .5f * x * x); break;
    case 64: s.sine(1, 1); s.sine(4, .8f * (1 - x)); s.sine(11, .5f * std::max(0.f, 1 - 2 * x)); s.sine(3, .2f * x); break;
    case 65: for (int k = 1; k <= Half; ++k) { std::complex<float> sum = 0; for (int i = 0; i < 5; ++i) sum += std::polar(1.f, 2 * Pi * float(k) * (hash(65, uint32_t(i)) - .5f) * (.05f + .9f * x)); s.h[size_t(k)] += sum / float(k); } break;
    case 66: { const float w = mix(.5f, .008f, x); shape(s, [&](float p) { return p < w ? 1.f : -1.f; }); break; }
    default: for (int k = 8; k <= Half; ++k) s.sine(k, std::pow(std::max(0.f, std::cos(Pi * (float(k) / 14 - 2.5f * x))), 4.f) / std::sqrt(float(k)), float(k * k) * .11f); s.sine(1, .25f); break;
  }
}
static_assert(int(sizeof TableNames / sizeof *TableNames) == BloTables - BloMade);
// A wave out of its partials, a whole one and its smaller sisters: sample i of n stands in the middle of its place.
void press(const Spectrum &s, int16_t *o) {
  static const auto sine = [] { std::array<float, 256> t; for (int i = 0; i < 256; ++i) t[size_t(i)] = std::sin(2 * Pi * float(i) / 256); return t; }();
  float w[BloWave], top = 1e-4f; int at = 0;
  for (int n = 128; n >= 2; n >>= 1) {
    const int most = std::max(1, n / 2 - 1), by = 256 / n; float *x = w + at; std::fill(x, x + n, 0.f);
    for (int k = 1; k <= most; ++k) { const float a = s.h[size_t(k)].real(), b = s.h[size_t(k)].imag(); if (std::fabs(a) + std::fabs(b) < 1e-5f) continue; for (int i = 0; i < n; ++i) { const int q = (2 * i + 1) * k * by / 2; x[i] += a * sine[size_t(q & 255)] + b * sine[size_t((q + 64) & 255)]; } }
    if (n == 128) for (int i = 0; i < n; ++i) top = std::max(top, std::fabs(x[i])); at += n;
  }
  for (int i = 0; i < BloWave; ++i) o[i] = int16_t(std::clamp(std::lround(w[i] / top * 32000), -32767l, 32767l));
}
} // namespace
const char *biofieldTableName(int t) { t = std::clamp(t, 0, BloTables - 1); return t < BloMade ? Names[t] : TableNames[t - BloMade]; }
BiofieldWaves::BiofieldWaves() {
  Spectrum last[3]; for (int k = 1; k <= Half; k += 2) { last[0].sine(k, (k & 2 ? -1.f : 1.f) / float(k * k)); last[1].sine(k, 1 / float(k)); } for (int k = 1; k <= Half; ++k) last[2].sine(k, (k & 1 ? 1.f : -1.f) / float(k));
  int16_t end[3][BloWave]; for (int k = 0; k < 3; ++k) press(last[k], end[k]);
  const int16_t *row = TableRows;
  for (int t = 0; t < BloTables; ++t) {
    if (t < BloMade) for (int f = 0; f < BloFrames; ++f) { Spectrum s; frame(t, float(f) / (BloFrames - 1), s); press(s, wave[t][f]); }
    else for (int f = 0; f < BloFrames;) {   // (the smaller ones from its partials: nothing folds)
      const int n = *row++; int16_t *o = wave[t][f]; float x[128]; for (int i = 0; i < 64; ++i) { x[i] = row[i]; x[127 - i] = -float(row[i]); } row += 64; int at = 0;
      Spectrum s; for (int k = 1; k <= Half; ++k) { float a = 0; for (int i = 0; i < 128; ++i) { const int q = (2 * i + 1) * k; a += x[i] * std::sin(Pi * float(q & 255) / 128); } s.h[size_t(k)] = a / 64; }
      for (int i = 0; i < 128; ++i) o[i] = int16_t(std::clamp(std::lround(x[i] * 1.95f), -32767l, 32767l));
      at = 128; for (int m = 64; m >= 2; m >>= 1) { const int most = std::max(1, m / 2 - 1); for (int i = 0; i < m; ++i) { float y = 0; for (int k = 1; k <= most; ++k) y += s.h[size_t(k)].real() * std::sin(Pi * float(((2 * i + 1) * k) % (2 * m)) / float(m)); o[at + i] = int16_t(std::clamp(std::lround(y * 1.95f), -32767l, 32767l)); } at += m; }
      for (int k = 1; k < n; ++k) std::copy(o, o + BloWave, wave[t][f + k]); f += n;
    }
    std::copy(wave[t][BloFrames - 1], wave[t][BloFrames - 1] + BloWave, wave[t][BloFrames]); for (int k = 0; k < 3; ++k) std::copy(end[k], end[k] + BloWave, wave[t][BloFrames + 1 + k]);
  }
}
const BiofieldWaves &biofieldWaves() { static const auto w = std::make_unique<BiofieldWaves>(); return *w; }
void biofieldFrame(int table, float at, float *o) { const auto &b = biofieldWaves(); const int16_t *w = b.wave[std::clamp(table, 0, BloTables - 1)][std::clamp(int(at * BloFrames), 0, BloFrames - 1)]; for (int i = 0; i < 128; ++i) o[i] = float(w[i]) / 32767; }
} // namespace amalthea
