#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// What FIREFLIES, DRUMATIC and VAULT share to keep a pattern alive without throwing it about:
//   swell()  smooth noise (Perlin's, in one dimension): how hard a note is played rises and falls over several notes
//   Habit    a Markov chain that learns from what is playing: what usually comes after this
//   Growth   rewriting rules (Lindenmayer's): a motif of one note that grows each time it has been played through (FIREFLIES)
// No allocation, no state outside what is given.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
namespace amalthea {
inline uint32_t habitStir(uint32_t x) { x ^= x >> 16; x *= 0x7feb352du; x ^= x >> 15; x *= 0x846ca68bu; return x ^ (x >> 16); }
// -1 .. 1, smooth, a new slope at every whole `at`. round: comes back after so many (0: never)
inline float swell(uint32_t seed, double at, int round = 0) {
  const double low = std::floor(at); const float f = float(at - low); const int64_t i = int64_t(low);
  auto slope = [&](int64_t k) { if (round > 0) k = (k % round + round) % round; return float(habitStir(seed ^ uint32_t(k) * 0x9e3779b1u) >> 8) / 8388608.f - 1; };
  const float a = slope(i) * f, b = slope(i + 1) * (f - 1), t = f * f * f * (f * (f * 6 - 15) + 10); return std::clamp((a + (b - a) * t) * 2, -1.f, 1.f);
}
// How hard to play a drum's step: `depth` 0 .. 1. A bar's first beat never gives way, an accent hardly.
inline float swellHit(uint32_t seed, double step, float velocity, float depth) {
  if (depth <= 0) return velocity; const double bar = step / 16, off = std::fabs(bar - std::round(bar)) * 16; if (off < .01) return velocity;
  return velocity * (1 - depth * (velocity > .95f ? .22f : .55f) * (.5f + .5f * swell(seed, step / 5)));
}
// N things that can come one after another. learn() what came, next() what would.
template <int N> struct Habit {
  std::array<std::array<float, N>, N> seen{}; int last = -1;
  void clear() { for (auto &r : seen) r.fill(0); last = -1; }
  void learn(int k) { if (k < 0 || k >= N) return; if (last >= 0) { auto &r = seen[size_t(last)]; for (float &v : r) v *= .96f; r[size_t(k)] += 1; } last = k; }
  int next(float u) const { if (last < 0) return -1; const auto &r = seen[size_t(last)]; float sum = 0; for (float v : r) sum += v; if (sum < 1.5f) return -1; u *= sum; for (int k = 0; k < N; ++k) if ((u -= r[size_t(k)]) < 0) return k; return -1; }   // -1: it has not heard enough yet
};
// A step of a motif: how far from the note it stands on, in thirds of the scale, and how hard.
struct GrowthStep { int8_t up = 0; bool soft = false; };
struct GrowthLine { std::array<GrowthStep, 96> step{}; int many = 0; };
constexpr int Growths = 8, GrowthAges = 6;   // 0: none
inline const char *growthName(int k) { static const char *const n[Growths] = {"OFF", "BRANCHES", "RABBITS", "MIRROR", "SPIRAL", "HOLLOW", "STAIRS", "FERN"}; return n[std::clamp(k, 0, Growths - 1)]; }
// The motif of a rule at an age (0: a note or two). F a note, f a soft one, + - a third up or down, [ ] there and back; A and B only grow.
inline GrowthLine growthLine(int rule, int age) {
  struct Rule { const char *start, *f, *a, *b; }; static const Rule rules[Growths] = {
    {"F", "F", "", ""}, {"FA", "F", "F[+fA]FA", ""}, {"FA", "F", "A+FB-", "A"}, {"FA", "F", "F+A-fB", "fB-F+A"},
    {"FA", "F", "F+F-A", ""}, {"F", "FfF", "", ""}, {"FA", "F", "F+f+F--B", "f-F+A"}, {"FA", "F", "F[+f][-f]A", ""}};
  const auto &r = rules[std::clamp(rule, 0, Growths - 1)]; char s[2][512]; int n = 0; for (const char *c = r.start; *c; ++c) s[0][n++] = *c; int now = 0;
  for (int k = 0; k < std::clamp(age, 0, GrowthAges - 1); ++k) { int m = 0; for (int i = 0; i < n; ++i) { const char c = s[now][i], one[2] = {c, 0}; const char *to = c == 'F' ? r.f : c == 'A' ? r.a : c == 'B' ? r.b : one; for (; *to && m < 512; ++to) s[1 - now][m++] = *to; } now = 1 - now; n = m; }
  GrowthLine o; int at = 0, held[16], deep = 0; for (int i = 0; i < n && o.many < int(o.step.size()); ++i) switch (s[now][i]) {
    case '+': ++at; break; case '-': --at; break; case '[': if (deep < 16) held[deep++] = at; break; case ']': if (deep) at = held[--deep]; break;
    case 'F': case 'f': { const int z = ((at + 1) % 8 + 8) % 8; o.step[size_t(o.many++)] = {int8_t((z < 5 ? z : 8 - z) - 1), s[now][i] == 'f'}; break; }   // (folded between one below and three above)
    default: break; }
  if (!o.many) o.many = 1; return o;
}
} // namespace amalthea
