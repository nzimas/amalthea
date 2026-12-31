// SPDX-License-Identifier: GPL-3.0-or-later
// ACXEL: its waves, the sounds of its own, and how a sample is taken apart into cells (vault_acxel.hpp, docs/ACXEL.md). Ours throughout: how the
// instrument itself did this is not known. What is known, and kept to: 128 moments over four seconds and a fifth at most, cells on and off with them.
#include "vault_acxel_kept.hpp"
#include <complex>
#include <cstring>
#include <mutex>
namespace amalthea {
namespace {
constexpr double Pi = 3.14159265358979323846;
uint32_t mixed(uint32_t x) { x ^= x >> 16; x *= 0x7feb352du; x ^= x >> 15; x *= 0x846ca68bu; return x ^ x >> 16; }
float chance(uint32_t a, uint32_t b) { return float(mixed(a * 2654435769u ^ mixed(b + 0x51ed27u)) >> 8) / 16777216.f; }
const char *const WaveName[AxWaves] = {"SINE", "TRIANGLE", "SAW", "SQUARE", "PULSE 4", "PULSE 8", "HALF", "SOFT SAW", "ROUND", "OCTAVE", "TWELFTH", "FIFTH", "OCTAVES", "THREE ODD", "THREE EVEN", "HOLLOW", "REED", "BRASS", "VOWEL A", "VOWEL E", "VOWEL I", "VOWEL O", "VOWEL U", "BELL", "GLASS", "NASAL", "THIN", "BUZZ", "PRIMES", "SPIRAL", "DRAWBAR", "GRAIN"};
// a preset's harmonics: how much of the h-th, as a sine (s) and a cosine (c)
void partial(int w, int h, double &s, double &c) {
  s = c = 0; auto in = [&](std::initializer_list<int> l) { for (int k : l) if (k == h) return true; return false; }; auto hump = [&](double at, double wide) { const double d = (h - at) / wide; return std::exp(-d * d); };
  switch (w) {
    case 0: s = h == 1; break; case 1: if (h & 1) s = ((h / 2) & 1 ? -1. : 1.) / (h * h); break; case 2: s = 1. / h; break; case 3: if (h & 1) s = 1. / h; break; case 4: c = std::sin(Pi * h * .25) / h; break; case 5: c = std::sin(Pi * h * .125) / h; break;
    case 6: if (h == 1) s = .7854; else if (!(h & 1)) c = -1. / (h * h - 1); break; case 7: s = 1. / (h * h); break; case 8: s = h < 5 ? std::pow(.42, h - 1) : 0; break; case 9: s = h == 1 ? 1 : h == 2 ? .8 : 0; break; case 10: s = h == 1 ? 1 : h == 3 ? .8 : 0; break; case 11: s = h == 2 ? 1 : h == 3 ? .9 : 0; break;
    case 12: if (in({1, 2, 4, 8, 16, 32})) s = 1 / std::sqrt(double(h)); break; case 13: if (in({1, 3, 5})) s = 1; break; case 14: if (in({2, 4, 6})) s = 1; break; case 15: if (h % 4 == 1) s = 1. / std::sqrt(double(h)); break;
    case 16: s = (h & 1 ? 1. : .35) / h * (1 + 2 * hump(9, 3)); break; case 17: s = std::pow(h, -.6) * std::exp(-h / 9.); break; case 18: s = (hump(5, 2) + .6 * hump(9, 2) + .25 * hump(20, 3)) + (h == 1) * .5; break; case 19: s = hump(3, 1.2) + .5 * hump(14, 2.4) + .3 * hump(19, 3); break; case 20: s = hump(2, 1) + .4 * hump(17, 2.4) + .35 * hump(23, 3); break;
    case 21: s = hump(3, 1.6) + .5 * hump(6, 1.6) + .08 * hump(19, 3); break; case 22: s = hump(2, 1.1) + .2 * hump(5, 1.4); break; case 23: if (in({1, 4, 7, 11, 16})) s = std::pow(h, -.35); break; case 24: if (in({3, 7, 13})) s = std::pow(h, -.25); break; case 25: s = .3 * (h == 1) + hump(8, 2.2); break;
    case 26: s = h >= 8 && h <= 16 ? 1 : 0; break; case 27: s = h <= 24 ? ((h * h) & 2 ? -1. : 1.) : 0; break; case 28: if (in({1, 2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31})) s = std::pow(h, -.4); break; case 29: if (in({1, 2, 3, 5, 8, 13, 21, 34})) s = std::pow(h, -.35); break; case 30: s = h == 1 ? 1 : h == 2 ? .9 : h == 3 ? .7 : h == 4 ? .5 : h == 6 ? .4 : h == 8 ? .45 : 0; break;
    default: { const double a = std::pow(h, -.35) * double(chance(uint32_t(h), 4)); s = a * std::cos(2 * Pi * double(chance(uint32_t(h), 8))); c = a * std::sin(2 * Pi * double(chance(uint32_t(h), 8))); }
  }
}
void sumInto(float *o, int points, int top, const double *s, const double *c) {
  static const std::vector<float> sine = [] { std::vector<float> t(AxPointsWave); for (int i = 0; i < AxPointsWave; ++i) t[size_t(i)] = float(std::sin(2 * Pi * i / AxPointsWave)); return t; }(); const int by = AxPointsWave / points;
  std::fill(o, o + points, 0.f); for (int h = 1; h <= top; ++h) { const float a = float(s[h]), b = float(c[h]); if (a == 0 && b == 0) continue; int j = 0; for (int i = 0; i < points; ++i) { o[i] += a * sine[size_t(j)] + b * sine[size_t((j + AxPointsWave / 4) & (AxPointsWave - 1))]; j = (j + h * by) & (AxPointsWave - 1); } }
}
// ---- its own sounds, each a few numbers. law: where its cells lie; x: the law's number
enum Law : uint8_t { LwHarmonic, LwOdd, LwStretched, LwBar, LwPlate, LwDrum, LwBell, LwScatter, LwCluster, LwTwo };
struct Model { const char *name; Law law; int cells; float x, slope, seconds, attack, decay, darker, rough, grains; const char *mouth; int beats; };   // slope dB an octave; decay s (0: it holds), darker: how much sooner the high ones go; rough: how its cells tremble; grains: how many are away at any moment; mouth: vowels it goes through; beats: strokes in it
constexpr Model Models[AxModels] = {
  {"STRING", LwStretched, 48, .0004f, -5, 3.2f, .001f, 1.2f, .8f, .02f, 0, "", 1}, {"PIANO", LwStretched, 64, .0007f, -7, 4.2f, .004f, 1.9f, .7f, .03f, 0, "", 1}, {"HARP", LwHarmonic, 40, 0, -9, 2.8f, .002f, .8f, 1, .01f, 0, "", 1}, {"BOW", LwHarmonic, 56, 0, -5, 4.2f, .28f, 0, 0, .22f, .04f, "", 1}, {"BRASS", LwHarmonic, 48, 0, -3, 3, .11f, 0, 0, .08f, 0, "uoa", 1},
  {"REED", LwOdd, 40, .18f, -4, 3, .05f, 0, 0, .06f, 0, "", 1}, {"FLUTE", LwHarmonic, 40, 0, -14, 3.4f, .09f, 0, 0, .25f, .3f, "", 1}, {"ORGAN", LwCluster, 48, .004f, -5, 4.2f, .01f, 0, 0, .03f, 0, "", 1}, {"BELL", LwBell, 56, 0, -3, 4.2f, .001f, 2.4f, .8f, .03f, 0, "", 1}, {"TUBE", LwBar, 40, .22f, -3, 4.2f, .001f, 2.2f, .5f, .02f, 0, "", 1},
  {"BAR", LwBar, 24, 1, -8, 1.6f, .001f, .4f, .9f, .01f, 0, "", 1}, {"PLATE", LwPlate, 96, 1.41f, -2, 4.2f, .002f, 1.8f, .45f, .1f, 0, "", 1}, {"GONG", LwPlate, 128, 1.17f, -4, 4.2f, .5f, 3, .2f, .35f, .1f, "", 1}, {"CYMBAL", LwScatter, 128, 6.5f, 3, 3.6f, .001f, 1, .1f, .6f, .35f, "", 1}, {"DRUM", LwDrum, 48, 0, -5, 1.2f, .001f, .22f, .6f, .08f, .1f, "", 1},
  {"GLASS", LwTwo, 40, 2.32f, -1, 3.8f, .002f, 1.4f, .3f, .02f, 0, "", 1}, {"CHOIR", LwCluster, 96, .011f, -4, 4.2f, .35f, 0, 0, .25f, .05f, "aou", 1}, {"VOICE", LwHarmonic, 48, 0, -3, 3, .06f, 0, 0, .1f, .02f, "aei", 1}, {"TALK", LwHarmonic, 56, 0, -3, 3.4f, .02f, 0, 0, .2f, .1f, "oaieuaio", 7}, {"WHISPER", LwScatter, 128, 5, 0, 3.2f, .04f, 0, 0, .9f, .65f, "iaeou", 5},
  {"BREATH", LwScatter, 128, 5.5f, -4, 4.2f, .9f, 0, 0, .7f, .5f, "u", 1}, {"RAIN", LwScatter, 128, 6, 1, 4.2f, .05f, 0, 0, 1, .92f, "", 1}, {"STEAM", LwScatter, 128, 6.5f, 4, 4.2f, .2f, 0, 0, .8f, .4f, "", 1}, {"SURF", LwScatter, 128, 6.5f, -3, 4.2f, 1.6f, 1.4f, .3f, .7f, .4f, "", 1}, {"ENGINE", LwHarmonic, 64, 0, -2, 4.2f, .02f, 0, 0, .3f, .1f, "", 14},
  {"TRAIN", LwScatter, 112, 5, -2, 4.2f, .02f, .16f, .3f, .4f, .3f, "", 8}, {"INSECTS", LwCluster, 96, .03f, 5, 4.2f, .1f, 0, 0, .8f, .55f, "", 22}, {"SWARM", LwCluster, 128, .07f, -1, 4.2f, .5f, 0, 0, .5f, .25f, "", 1}, {"CLOCK", LwBar, 32, 1.4f, 1, 4.2f, .001f, .05f, .3f, .05f, 0, "", 8}, {"ICE", LwTwo, 96, 3.7f, 4, 4.2f, .001f, .5f, -.2f, .2f, .8f, "", 1},
  {"CREAK", LwOdd, 64, .6f, 1, 3.6f, .01f, .1f, .2f, .5f, .3f, "eoa", 11}, {"SHATTER", LwScatter, 128, 5, 5, 2.4f, .001f, .35f, -.1f, .4f, .6f, "", 3}, {"METAL", LwPlate, 96, 2.7f, 0, 3, .001f, .7f, .2f, .15f, 0, "", 1}, {"BOTTLE", LwTwo, 24, 6.8f, -10, 3, .12f, 0, 0, .15f, .2f, "", 1}, {"RADIO", LwScatter, 112, 4, 0, 4.2f, .01f, 0, 0, .9f, .5f, "eiaeoi", 9},
  {"SPOKES", LwHarmonic, 64, 0, 0, 4.2f, .002f, .09f, 0, 0, .75f, "", 16}, {"GAMELAN", LwBell, 64, 1, -1, 3.8f, .001f, 1.1f, .3f, .12f, 0, "", 2}, {"HARMONIUM", LwCluster, 64, .007f, -3, 4.2f, .15f, 0, 0, .12f, 0, "oe", 1}, {"KNOCK", LwDrum, 40, 1, -2, .8f, .001f, .07f, .5f, .1f, .1f, "", 2}, {"MACHINE", LwPlate, 112, 3.3f, 1, 4.2f, .004f, .12f, .1f, .3f, .4f, "", 12}};
double lawOf(const Model &m, int i, uint32_t seed) {
  const double x = double(m.x), n = i + 1, u = double(chance(seed, uint32_t(i)));
  switch (m.law) {
    case LwHarmonic: return n; case LwOdd: return i < 28 ? 2 * i + 1 : 2 * (i - 27) * (1 + .004 * x); case LwStretched: return n * std::sqrt((1 + x * n * n) / (1 + x));
    case LwBar: { const double k = (2 * n + 1) * (2 * n + 1) / 9.; return std::pow(k, .5 + .5 * std::min(1., x)) * (1 + .02 * (x - 1) * (n - 1)); }
    case LwPlate: { const int a = 1 + i % 11, b = 1 + i / 11; return (a * a + x * b * b) / (1 + x) * (1 + .006 * (u - .5)); }
    case LwDrum: { static constexpr double z[] = {1, 1.593, 2.135, 2.295, 2.653, 2.917, 3.155, 3.5, 3.598, 3.649, 4.058, 4.15, 4.23, 4.6, 4.83, 5.13}; return z[i % 16] * (1 + (i / 16) * (.83 + .3 * x)) * (1 + .01 * (u - .5)); }
    case LwBell: { static constexpr double a[] = {.5, 1, 1.183, 1.506, 2, 2.514, 2.662, 3.011, 4.166, 5.433, 6.796, 8.215, 9.6, 11.2, 12.9, 14.7}, g[] = {1, 1.02, 2.71, 2.76, 5.15, 5.18, 8.43, 8.5, 1.52, 3.91, 12.2, 12.3, 6.6, 10.1, 15.8, 17.1}; return (x > .5 ? g : a)[i % 16] * (1 + .0045 * (i / 16)); }
    case LwScatter: return std::exp2(-.5 + x * u); case LwCluster: return (1 + i % 16) * (1 + x * 2 * (u - .5) + (i < 16 ? 0 : .0008 * (i / 16)));
    default: { const int a = i / 6, b = i % 6; return std::fabs((a + 1) + (b - 2) * x) + .07; }   // (sums and differences of two)
  }
}
double mouthAt(const char *m, double t, double hz) {   // three humps, going from vowel to vowel
  if (!*m) return 1; static constexpr double f[5][3] = {{750, 1150, 2600}, {480, 1850, 2550}, {290, 2250, 3000}, {480, 850, 2500}, {320, 700, 2300}}; auto of = [](char c) { return c == 'a' ? 0 : c == 'e' ? 1 : c == 'i' ? 2 : c == 'o' ? 3 : 4; }; const int n = int(std::strlen(m)); const double at = t * (n - 1); const int k = std::min(int(at), std::max(0, n - 2)); const double w = n > 1 ? .5 - .5 * std::cos(Pi * std::clamp((at - k) * 1.8 - .4, 0., 1.)) : 0; const auto *a = f[of(m[k])], *b = f[of(m[std::min(k + 1, n - 1)])];
  double s = .02; static constexpr double g[] = {1, .6, .3}; for (int j = 0; j < 3; ++j) { const double c = a[j] + (b[j] - a[j]) * w, d = (hz - c) / (90 + c * .09); s += g[j] / (1 + d * d); } return s;
}
uint64_t named(const VaultSound &s) { uint64_t h = 1469598103934665603ull; auto in = [&](const void *p, size_t n) { const auto *b = static_cast<const uint8_t *>(p); for (size_t i = 0; i < n; ++i) { h ^= b[i]; h *= 1099511628211ull; } }; in(&s.cells, sizeof s.cells); in(&s.frames, sizeof s.frames); in(&s.seconds, sizeof s.seconds); in(s.level.data(), s.level.size()); in(s.pitch.data(), s.pitch.size() * 2); return h ? h : 1; }
// levels to bytes, the loudest moment's cells together making one; the strongest cells first
std::shared_ptr<const VaultSound> pack(const std::string &name, int cells, int frames, float seconds, const std::vector<float> &level, const std::vector<float> &pitch) {
  double most = 0; for (int f = 0; f < frames; ++f) { double q = 0; for (int c = 0; c < cells; ++c) { const float a = level[size_t(c * frames + f)]; q += double(a) * a; } most = std::max(most, q); } if (most <= 0) return nullptr; const float by = float(1 / std::sqrt(most));
  std::vector<std::pair<double, int>> order; for (int c = 0; c < cells; ++c) { double q = 0; for (int f = 0; f < frames; ++f) { const float a = level[size_t(c * frames + f)]; q += double(a) * a; } if (q > most * 1e-8) order.push_back({-q, c}); } std::sort(order.begin(), order.end());
  std::vector<float> where = pitch; for (int c = 0; c < cells; ++c) { float next = 0; bool any = false; for (int f = frames - 1; f >= 0; --f) { const size_t at = size_t(c * frames + f); if (level[at] > 0) { next = pitch[at]; any = true; } else if (any) where[at] = next; } }   // (a cell that is silent is already where it will sound)
  auto s = std::make_shared<VaultSound>(); s->name = name; s->cells = int(order.size()); s->frames = frames; s->seconds = seconds; for (auto &o : order) for (int f = 0; f < frames; ++f) { const size_t at = size_t(o.second * frames + f); s->level.push_back(axLevelOf(level[at] * by)); s->pitch.push_back(int16_t(std::clamp(std::lround(where[at] * 256), -32000l, 32000l))); } s->key = named(*s); return s;
}
std::shared_ptr<const VaultSound> made(int which) {
  const Model &m = Models[which]; const uint32_t seed = uint32_t(which) * 977u + 13; const int frames = AxFrames, cells = m.cells; std::vector<float> level(size_t(cells * frames)), pitch(size_t(cells * frames)); const double low = 261.63;
  for (int c = 0; c < cells; ++c) {
    const double ratio = std::max(.05, lawOf(m, c, seed)), oct = std::log2(std::max(ratio, .3)), start = std::pow(10., double(m.slope) * oct / 20) * (.55 + .9 * double(chance(seed + 1, uint32_t(c)))), decay = m.decay > 0 ? double(m.decay) * std::pow(std::max(ratio, .5), -double(m.darker)) : 0;
    for (int f = 0; f < frames; ++f) {
      const double t = (f + .5) / frames, now = t * double(m.seconds); const double stroke = double(m.seconds) / m.beats, turn = std::floor(now / stroke); const double since = now - turn * stroke, uneven = m.beats > 1 ? .55 + .45 * double(chance(seed + 5, uint32_t(turn))) : 1; double a = start * uneven * (since < double(m.attack) ? since / double(m.attack) : 1);
      if (decay > 0) a *= std::exp(-3 * std::max(0., since - double(m.attack)) / decay); else a *= std::min(1., (stroke - since) / (m.beats > 1 ? stroke * .35 : .3)); if (m.rough > 0) { const float x = float(f) * .4f, y = std::floor(x); const float p = chance(seed + uint32_t(c) * 31, uint32_t(y)), q = chance(seed + uint32_t(c) * 31, uint32_t(y) + 1); a *= std::max(0., 1 - double(m.rough) * double(p + (q - p) * (x - y))); }
      if (m.grains > 0 && chance(seed + uint32_t(c) * 17 + 3, uint32_t(f / (m.grains > .7f ? 2 : 4))) < m.grains) a = 0; a *= mouthAt(m.mouth, t, ratio * low); level[size_t(c * frames + f)] = float(std::max(0., a)); pitch[size_t(c * frames + f)] = float(12 * std::log2(ratio));
    }
  }
  return pack(m.name, cells, frames, m.seconds, level, pitch);
}
std::mutex keptMutex; std::shared_ptr<const AxKept> keptNow;

void fft(std::vector<std::complex<float>> &x) {
  const size_t n = x.size(); static const std::vector<std::complex<float>> turn = [] { std::vector<std::complex<float>> t(2048); for (size_t k = 0; k < t.size(); ++k) t[k] = std::polar(1.f, float(-2 * Pi * double(k) / 4096)); return t; }();
  for (size_t i = 1, j = 0; i < n; ++i) { size_t b = n >> 1; for (; j & b; b >>= 1) j ^= b; j ^= b; if (i < j) std::swap(x[i], x[j]); } for (size_t len = 2; len <= n; len <<= 1) { const size_t by = 4096 / len, half = len / 2; for (size_t i = 0; i < n; i += len) for (size_t k = 0; k < half; ++k) { const auto u = x[i + k], w = x[i + k + half] * turn[k * by]; x[i + k] = u + w; x[i + k + half] = u - w; } }
}
float ownPitch(const float *x, size_t n, float rate) {   // 0: it has none
  std::vector<float> found; const size_t wide = size_t(rate * .046f), far = size_t(rate / 48); if (n < wide + far) return 0;
  std::vector<std::pair<double, size_t>> loud; for (size_t at = 0; at + wide + far <= n; at += wide) { double q = 0; for (size_t i = 0; i < wide; i += 4) q += double(x[at + i]) * x[at + i]; loud.push_back({-q, at}); } std::sort(loud.begin(), loud.end()); if (loud.size() > 5) loud.resize(5);
  for (auto &l : loud) {
    const float *p = x + l.second; std::vector<float> r(far + 1); double e0 = 0; for (size_t i = 0; i < wide; ++i) e0 += double(p[i]) * p[i]; float best = 0; const size_t near = size_t(rate / 1400); for (size_t lag = near; lag <= far; ++lag) { double s = 0, e = 0; for (size_t i = 0; i < wide; i += 2) { s += double(p[i]) * p[i + lag]; e += double(p[i + lag]) * p[i + lag]; } r[lag] = float(2 * s / std::sqrt(std::max(1e-12, e0 * 2 * e))); best = std::max(best, r[lag]); }
    if (best < .8f) continue; for (size_t lag = near + 1; lag < far; ++lag) if (r[lag] > best * .93f && r[lag] >= r[lag - 1] && r[lag] >= r[lag + 1]) { const float a = r[lag - 1], b = r[lag], c = r[lag + 1], o = std::fabs(a - 2 * b + c) > 1e-9f ? .5f * (a - c) / (a - 2 * b + c) : 0; found.push_back(rate / (float(lag) + o)); break; }
  }
  if (found.size() < 2) return 0; std::sort(found.begin(), found.end()); const float mid = found[found.size() / 2]; int with = 0; for (float f : found) with += std::fabs(std::log2(f / mid)) < .04f; return with * 2 > int(found.size()) ? mid : 0;
}
} // namespace

const char *axWaveName(int w) { return w < AxWaves ? WaveName[std::max(0, w)] : "DRAWN"; }
const char *axModelName(int m) { return Models[std::clamp(m, 0, AxModels - 1)].name; }
void axPresetPoints(int w, float *o) { double s[65]{}, c[65]{}; for (int h = 1; h <= 64; ++h) partial(w, h, s[h], c[h]); std::vector<float> t(AxPointsWave); sumInto(t.data(), AxPointsWave, 48, s, c); float most = 1e-6f; for (float x : t) most = std::max(most, std::fabs(x)); for (int k = 0; k < AxPoints; ++k) o[k] = .5f + .48f * t[size_t(k * AxPointsWave / AxPoints + AxPointsWave / (2 * AxPoints))] / most; }
void axDrawWave(const float *p, int size, float *o) {   // sixteen harmonics: all that 32 points can say
  double s[17]{}, c[17]{}; const int top = std::min(16, 64 >> size); for (int h = 1; h <= top; ++h) { for (int k = 0; k < AxPoints; ++k) { const double t = 2 * Pi * h * k / AxPoints, x = 2 * double(p[k]) - 1; s[h] += x * std::sin(t) / 16; c[h] += x * std::cos(t) / 16; } if (h == 16) { s[h] *= .5; c[h] *= .5; } } sumInto(o, AxPointsWave, top, s, c); o[AxPointsWave] = o[0];
}
std::shared_ptr<const AxKept> axKept() {
  std::lock_guard<std::mutex> l(keptMutex); if (keptNow) return keptNow; auto k = std::make_shared<AxKept>(); k->waves.resize(size_t(AxWaves * AxLevels) * (AxPointsWave + 1));
  for (int w = 0; w < AxWaves; ++w) { double s[65]{}, c[65]{}, q = 0; for (int h = 1; h <= 64; ++h) { partial(w, h, s[h], c[h]); q += s[h] * s[h] + c[h] * c[h]; } q = 1 / std::sqrt(std::max(q, 1e-9)); for (int h = 1; h <= 64; ++h) { s[h] *= q; c[h] *= q; } for (int z = 0; z < AxLevels; ++z) { float *o = k->waves.data() + size_t(w * AxLevels + z) * (AxPointsWave + 1); sumInto(o, AxPointsWave, 64 >> z, s, c); o[AxPointsWave] = o[0]; } }
  for (int m = 0; m < AxModels; ++m) k->model[size_t(m)] = made(m); keptNow = k; return keptNow;
}
void axRest() { std::lock_guard<std::mutex> l(keptMutex); keptNow.reset(); }
std::shared_ptr<const VaultSound> axModel(int m) { return m >= 0 && m < AxModels ? axKept()->model[size_t(m)] : nullptr; }

std::shared_ptr<const VaultSound> axTakeApart(const float *mono, size_t n, float rate, const std::string &name, const AxTold &told) {
  if (!mono || n < 64 || rate < 4000) return nullptr; float peak = 0; for (size_t i = 0; i < n; ++i) if (std::isfinite(mono[i])) peak = std::max(peak, std::fabs(mono[i])); if (peak < 2e-4f) return nullptr;
  size_t from = 0, to = n; while (from < n && std::fabs(mono[from]) < peak * .004f) ++from; while (to > from && std::fabs(mono[to - 1]) < peak * .002f) --to; const size_t most = size_t(double(told.seconds > 0 ? std::min(told.seconds, 4.2f) : 4.2f) * double(rate)); to = std::min(to, from + most); if (to - from < size_t(rate * .02f)) to = std::min(n, from + size_t(rate * .02f)); const float *x = mono + from; const size_t len = to - from;
  const int cells = std::clamp(told.cells, 16, AxMost), frames = AxFrames; constexpr int Size = 4096; const float seconds = float(len) / rate, base = [&] { const float f = ownPitch(x, len, rate); return f > 0 ? f : 261.63f; }();
  // two looks at every moment: a long one, true in pitch, for what is low, a short one, true in time, above
  std::array<std::vector<float>, 2> window; const int span[2] = {std::min(Size, int(rate * .093f)), std::min(Size, int(rate * .034f))}; for (int k = 0; k < 2; ++k) { window[size_t(k)].resize(size_t(span[k])); for (int i = 0; i < span[k]; ++i) window[size_t(k)][size_t(i)] = float(.5 - .5 * std::cos(2 * Pi * (i + .5) / span[k])); }
  struct Peak { float hz, a; }; std::vector<float> level(size_t(cells * frames)), pitch(size_t(cells * frames)); std::vector<float> now(size_t(cells), 0.f), loud(size_t(cells), 0.f); std::vector<std::complex<float>> z(Size); std::vector<float> mag(Size / 2 + 1); const float split = 1300;
  for (int f = 0; f < frames; ++f) {
    const double mid = (f + .5) * double(len) / frames; std::vector<Peak> peaks; double energy = 0; { const int hop = std::max(256, int(len / size_t(frames))); int got = 0; for (int i = -hop / 2; i < hop / 2; ++i) { const long at = long(mid) + i; if (at >= 0 && at < long(len)) { energy += double(x[at]) * x[at]; } ++got; } energy /= std::max(1, got); }
    for (int k = 0; k < 2; ++k) {
      std::fill(z.begin(), z.end(), std::complex<float>()); double whole = 0; for (int i = 0; i < span[k]; ++i) { const long at = long(mid) + i - span[k] / 2; const float w = window[size_t(k)][size_t(i)]; whole += w; if (at >= 0 && at < long(len)) z[size_t(i)] = x[at] * w; } fft(z); for (int b = 0; b <= Size / 2; ++b) mag[size_t(b)] = float(2 * std::abs(z[size_t(b)]) / whole);
      const int first = std::max(2, int((k ? split : 28.f) * Size / rate)), last = std::min(Size / 2 - 2, int((k ? 20000.f : split) * Size / rate)); for (int b = first; b < last; ++b) { const float m = mag[size_t(b)]; if (m < peak * 2.5e-4f || m < mag[size_t(b - 1)] || m <= mag[size_t(b + 1)]) continue; const float p = std::log(mag[size_t(b - 1)] + 1e-12f), q = std::log(m), r = std::log(mag[size_t(b + 1)] + 1e-12f), d = p - 2 * q + r, o = d < -1e-9f ? std::clamp(.5f * (p - r) / d, -.5f, .5f) : 0; peaks.push_back({(float(b) + o) * rate / Size, m * std::exp(-.25f * (p - r) * o)}); }
    }
    std::sort(peaks.begin(), peaks.end(), [](const Peak &a, const Peak &b) { return a.a > b.a; }); if (int(peaks.size()) > cells) peaks.resize(size_t(cells)); std::vector<char> taken(size_t(cells), 0), done(peaks.size(), 0);
    for (size_t p = 0; p < peaks.size(); ++p) { int best = -1; float near = .035f; for (int c = 0; c < cells; ++c) if (!taken[size_t(c)] && loud[size_t(c)] > 0) { const float d = std::fabs(std::log2(peaks[p].hz / now[size_t(c)])); if (d < near) { near = d; best = c; } } if (best >= 0) { taken[size_t(best)] = done[p] = 1; now[size_t(best)] = peaks[p].hz; loud[size_t(best)] = peaks[p].a; } }   // (the same tone goes on in the same cell)
    for (size_t p = 0; p < peaks.size(); ++p) if (!done[p]) { int best = -1; for (int c = 0; c < cells; ++c) if (!taken[size_t(c)] && (best < 0 || loud[size_t(c)] < loud[size_t(best)])) best = c; if (best < 0) break; taken[size_t(best)] = 1; now[size_t(best)] = peaks[p].hz; loud[size_t(best)] = peaks[p].a; }
    double sum = 0; for (int c = 0; c < cells; ++c) { if (!taken[size_t(c)]) loud[size_t(c)] = 0; sum += double(loud[size_t(c)]) * loud[size_t(c)] * .5; } const float by = sum > 0 ? float(std::clamp(std::sqrt(energy / sum), .25, 3.)) : 0;   // (noise is more than its peaks: together they are as loud as it was)
    for (int c = 0; c < cells; ++c) { level[size_t(c * frames + f)] = loud[size_t(c)] * by; pitch[size_t(c * frames + f)] = now[size_t(c)] > 0 ? 12 * std::log2(now[size_t(c)] / base) : 0; }
  }
  return pack(name, cells, frames, seconds, level, pitch);
}
} // namespace amalthea
