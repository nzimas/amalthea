#pragma once
// ATTIC's PERFORMANCE (Brick Pro, docs/ATTIC.md "PERFORMANCE"): the side button held turns it on and off; while it is
// on everything may change, and when it goes off the machine is as it was when it began (PLAY left as the performer
// left it). Its own page (the side button tapped) gates the channel outputs: by hand (a channel's tile) or by a MODE
// that mutes and unmutes them on its own, never on a grid: the time between moves wanders, stalls and rushes (after
// Vascular's drift clock), around the PACE set. The gates are the audio's (AtticGates, on the audio thread); a gate
// opens in 3 to 23 ms and closes in 8 to 158 ms, the softness drawn with each X.
#include "attic.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
namespace amalthea {

// The MODE tiles, in their order on the page (three across). Not saved.
enum AtticGateMode : int {
  AgmScatter,   // channels muted and unmuted at random, one, two or three at a time, the density wandering
  AgmVortex,    // one channel (or two side by side) open, going round the speakers; it speeds, slows, turns back
  AgmPairs,     // two groups (1 3 against 2 4, halves ...) taking turns; now and then both, now and then regrouped
  AgmSolo,      // one channel at a time, jumping anywhere but where it was
  AgmSwarm,     // every channel its own gate, each with its own pace
  AgmBuild,     // channels open one by one until all play, then it falls back to one (or empties slowly)
  AgmFlicker,   // all open, then sudden bursts of fast random gating
  AgmDrops,     // all open, and short holes where everything stops at once
  AtticGateModes,
  AgmOpen = AtticGateModes   // the ninth tile: no MODE, every channel open (hand mutes cleared too)
};
const char *atticGateModeName(int mode);   // SCATTER .. DROPS, OPEN
constexpr int AtticPerfLanes = 8;          // ATTIC plays on at most eight channels
constexpr int AtticPerfTiles = AtticGateModes + 1;
constexpr int AtticPerfRows = 1 + (AtticPerfTiles + 2) / 3 + 1;   // the channels, the MODE tiles three across, PACE

// The audio thread's gates: one per lane (the channels ATTIC plays on, in order). Per block: gains from -> to.
class AtticGates {
 public:
  // What the page asks for: MODE (-1 none), PACE (0 .. 1), a new serial redraws the MODE, held: lanes muted by hand.
  void control(int mode, float pace, uint32_t serial, uint16_t held, int lanes);
  // n samples on: from[k] the gain lane k had, to[k] the one it has now (ramp between them).
  void step(int n, double rate, float *from, float *to);
  uint16_t open() const { return mask & ~held; }   // lanes open now (the target)
 private:
  uint32_t rng = 0x9e3779b9u;
  float uni() { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return float(rng >> 8) * (1.f / 16777216.f); }
  float uni(float a, float b) { return a + (b - a) * uni(); }
  int pick(int n) { return std::min(n - 1, int(uni() * float(n))); }
  void draw();             // the MODE begins (its first mask, its softness)
  void move();             // the MODE's next move
  double interval(float sigma);   // seconds to the next move: PACE, the wander, stalls and rushes
  float mean() const;      // PACE's mean time between moves
  int mode = -1, lanes = 2;
  float pace = .5f;
  uint32_t serial = 0;
  uint16_t held = 0, mask = 0xff;
  bool started = false;
  double until = 0;        // seconds to the next move
  float wander = 1, wanderTo = 1;
  double wanderUntil = 0;
  int rush = 0;            // moves left in a rush
  float openSec = .01f, closeSec = .05f;
  std::array<float, AtticPerfLanes> gain{1, 1, 1, 1, 1, 1, 1, 1};
  // the MODEs' own state
  int pos = 0, dir = 1, width = 1, part = 0, side = 0, burst = 0;
  bool up = true, slowFall = false, rest = true;
  std::array<double, AtticPerfLanes> laneUntil{};
  std::array<float, AtticPerfLanes> laneScale{};
  uint16_t groupA = 0x55;
  void regroup();
};

// The editor's: PERFORMANCE's state and the page's cursor. Not saved; never in snapshots or undo.
struct AtticPerf {
  bool on = false;
  std::shared_ptr<const AtticState> base;   // the machine when PERF began
  int row = 1, col = 0;                     // 0 the channels, then the MODE rows, last PACE
  int mode = -1;                            // the MODE playing (-1 none)
  float pace = .5f;
  uint32_t serial = 0;                      // bumped by X on a MODE: drawn anew
  uint16_t held = 0;                        // lanes muted by hand
  // the main loop's report: the channels ATTIC plays on (bit c: channel c + 1), and each lane's gate now (0 .. 255)
  uint16_t channels = 3;
  std::array<uint8_t, AtticPerfLanes> level{};
};
int atticPerfLanes(const AtticPerf &);      // the lanes there are (1 .. 8)
int atticPerfLaneChannel(const AtticPerf &, int lane);   // its channel number (1 .. 16)
void atticPerfStart(AtticPerf &, const AtticState &);
// The machine back to `base` (PLAY, the cursors and the reports stay as they are); the caller bumps the revision.
void atticPerfRestore(AtticState &, const AtticState &base);
} // namespace amalthea
