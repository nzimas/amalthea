// How different two rhythms sound: of the steps where either one hits (over 64 steps, each loop repeated), the share
// where only one does. 0: the same; 1: nothing in common. X held ("NEW RHYTHM") asks for at least RhythmNew.
#pragma once
#include <cstdint>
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
} // namespace amalthea
