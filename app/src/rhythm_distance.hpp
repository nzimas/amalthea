// How different two rhythms sound: of the steps where either one hits (over 64 steps, each loop repeated), the share
// where only one does. 0: the same; 1: nothing in common. X held ("NEW RHYTHM") asks for at least RhythmNew.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>
namespace amalthea {
constexpr float RhythmNew = .5f;
struct RhythmCount { float differ = 0, either = 0; };
inline void rhythmCount(RhythmCount &c, uint32_t a, int la, uint32_t b, int lb, float weight = 1) {
  for (int i = 0; i < 64; ++i) {
    const bool x = la > 0 && (a >> (i % la) & 1), y = lb > 0 && (b >> (i % lb) & 1);
    c.differ += weight * float(x != y); c.either += weight * float(x || y);
  }
}
inline float rhythmDistance(const RhythmCount &c) { return c.either > 0 ? c.differ / c.either : 0; }
inline float rhythmDistance(uint32_t a, int la, uint32_t b, int lb) { RhythmCount c; rhythmCount(c, a, la, b, lb); return rhythmDistance(c); }
// The same as it is heard: each loop at its own clock (`step`: a step in sixteenths), over 64 sixteenths, and a rhythm
// only shifted counts for little, since a row playing by itself sounds the same: 0 for a pure shift, RhythmNew and over
// when half the hits move and a quarter of them still do with the two laid over each other as well as they go.
struct RhythmHeard { uint32_t hits = 0; int length = 0; float step = 1; };
inline float rhythmHeard(const RhythmHeard &a, const RhythmHeard &b) {
  constexpr int Unit = 48, Window = 64 * Unit;
  auto times = [](const RhythmHeard &r, int from) {
    std::vector<int> t;
    if (r.hits && r.length > 0 && r.step > 0) for (int i = int(std::floor(float(from) / (r.step * Unit) / float(r.length))) * r.length;; ++i) {
      const int at = int(std::lround(double(i) * r.step * Unit)); if (at >= Window * 2) break;
      if (at >= from && (r.hits >> (((i % r.length) + r.length) % r.length) & 1)) t.push_back(at);
    }
    return t;
  };
  const auto x = times(a, 0), y = times(b, -Window);
  if (x.empty() || y.empty()) return x.empty() == y.empty() ? 0.f : 1.f;
  auto apart = [&](int shift) {   // b moved by `shift`: the share of the hits only one of them has
    size_t i = 0, j = 0; int both = 0, either = 0;
    while (j < y.size() && y[j] + shift < 0) ++j;
    for (;;) {
      const int p = i < x.size() && x[i] < Window ? x[i] : Window, q = j < y.size() && y[j] + shift < Window ? y[j] + shift : Window;
      if (p >= Window && q >= Window) break;
      ++either;
      if (std::abs(p - q) <= 1) { ++both; ++i; ++j; } else if (p < q) ++i; else ++j;
    }
    return either ? 1.f - float(both) / float(either) : 0.f;
  };
  const float plain = apart(0); float least = plain;
  const int loop = int(std::lround(b.length * b.step * Unit));
  for (int t : y) if (t >= 0 && t < std::min(loop, Window)) least = std::min(least, apart(x[0] - t));
  return std::min(plain, 2 * least) + .01f * plain;
}
} // namespace amalthea
