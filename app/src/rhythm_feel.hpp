#pragma once
// COMPLEXITY and RATCHETS as DRUMATIC's players hear them (the FEEL, holos.hpp's HolosFeel; docs/DRUMATIC.md): the
// same in every engine. Now and then (more often the higher COMPLEXITY) a bar plays up, once, over a few steps:
//   STOP  quiet, then on again (by fits and starts)     SKIP  on a few steps, to the end of the bar
//   LOOP  the last steps again                          RUSH  twice as fast (each step and the next, half a step apart)
//   DRAG  half as fast
// and a step now and then drops out (or, less often, is added), and the end of every fourth bar may get a fill. A
// player asks map() which steps (absolute numbers on its clock) to play in a step's place, and plays those as its own.
#include "habits.hpp"
#include <climits>
#include <cstdint>
namespace amalthea {

struct FeelTurns {
  enum { None, Stop, Skip, Loop, Rush, Drag };
  long long bar = LLONG_MIN, from = 0;
  int turn = None, len = 0, by = 1;
  uint32_t r = 0x2545f491u;
  static constexpr int Lanes = 8;
  struct Lane { float seen[8][2]{}; uint8_t past = 0, heard = 0; } habit[Lanes];
  float uni() { r ^= r << 13; r ^= r >> 17; r ^= r << 5; return float(r >> 8) * (1.f / 16777216.f); }
  static long long barOf(long long st, int loop) { return (st >= 0 ? st : st - loop + 1) / loop; }
  // Step `st` of a loop of `loop` steps: the steps to play in its place (up to two; the second `later` half a step on).
  // 0: a quiet step.
  int map(long long st, int loop, float complexity, long long *play, double *later) {
    if (loop < 3) loop = 16;   // (no loop: turns over a bar of sixteen)
    const long long b = barOf(st, loop);
    if (b != bar) {
      bar = b; turn = None;
      if (complexity > .01f && uni() < complexity * .7f) {
        turn = 1 + int(uni() * 4.999f);
        const int quarter = loop / 4 > 1 ? loop / 4 : 1;
        len = 2 + int(uni() * float(quarter) * (.5f + complexity));
        if (len > loop - 1) len = loop - 1;
        from = b * loop + 1 + int(uni() * float(loop - len > 1 ? loop - len : 1));
        by = 1 + int(uni() * 2.999f);
      }
    }
    const long long off = st - from;
    const bool in = turn != None && off >= 0 && off < len;
    play[0] = st; later[0] = 0;
    if (in && turn == Stop) return 0;
    if (turn == Skip && off >= 0 && st < (b + 1) * loop) play[0] = st + by;
    if (in && turn == Loop) play[0] = from - by + off % by;
    if (in && turn == Rush) { play[0] = from + 2 * off; play[1] = play[0] + 1; later[1] = .5; return 2; }
    if (in && turn == Drag) { if (off & 1) return 0; play[0] = from + off / 2; }
    return 1;
  }
  bool rushing(long long st) const { return turn == Rush && st - from >= 0 && st - from < len; }
  // the fill at the end of every fourth bar (position: the step's place in its loop)
  bool fill(long long st, int loop, int position, float complexity) {
    if (loop < 3) loop = 16;
    return complexity > .05f && ((barOf(st, loop) % 4) + 4) % 4 == 3 && position >= loop - 2 && uni() < complexity;
  }
  // a step now and then otherwise: more often dropped than added (irregular, not busier)
  // What it does otherwise it has from the pattern itself: `lane` (a voice of the row) keeps what usually follows its last
  // three steps, and a step changes most where the pattern goes both ways. lane -1: anywhere alike.
  bool flip(bool hit, float complexity, int lane = -1) {
    if (lane < 0 || lane >= Lanes) return complexity <= 0 ? hit : hit ? !(uni() < complexity * .12f) : uni() < complexity * .05f;
    auto &l = habit[lane]; float *c = l.seen[l.past & 7]; const float all = c[0] + c[1], often = all > 0 ? c[1] / all : .5f; const bool knows = l.heard >= 16;
    c[0] *= .98f; c[1] *= .98f; c[hit] += 1; l.past = uint8_t(l.past << 1 | int(hit)); if (l.heard < 255) ++l.heard;
    if (complexity <= 0) return hit;
    return hit ? !(uni() < complexity * (knows ? .04f + .2f * (1 - often) : .12f)) : uni() < complexity * (knows ? .015f + .09f * often : .05f);
  }
  // how many times a hit sounds in its step (1: once; RATCHETS off is 0: never more, a fill included)
  int repeats(float ratchet, bool fill) {
    if (ratchet <= 0) return 1;
    if (fill) return 2 + int(uni() * 2.f);
    return uni() < ratchet * ratchet * 1.2f ? 2 + int(uni() * (ratchet > .6f ? 3.f : 2.f)) : 1;
  }
};

} // namespace amalthea
