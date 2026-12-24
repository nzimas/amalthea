#pragma once
// ORCHESTRA's playhead (docs/ORCHESTRA.md): how a seat goes round its loop. DIRECTION, SPEED, WANDER (BELLS, CRAWL,
// WINDOW), COPIES (OUTBURST, SLIP, RELAY, HOCKET) and GLITCH say where the loop is read, never how it sounds.
//
// The loop is in memory (OrchestraBank), already at its SPEED, so a frame of it is a frame of time and nothing is
// resampled while it plays. Where every playhead is follows from the time since the loop started and the seat's seed
// alone: nothing drifts, and what was wandered from is always there to come back to. A jump is a crossfade of a few ms.
#include <array>
#include <atomic>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
namespace amalthea {

enum OrchestraDirection : uint8_t { OdForward, OdBackward, OdPingPong, OdRandom, OdDrunk, OrchestraDirections };
enum OrchestraWander : uint8_t { OwOff, OwBells, OwCrawl, OwWindow, OrchestraWanders };
enum OrchestraCopies : uint8_t { OcOff, OcOutburst, OcSlip, OcRelay, OcHocket, OrchestraCopyModes };
constexpr int OrchestraSpeeds = 13, OrchestraSpeedOne = 7;
struct OrchestraRatio { int64_t num = 1, den = 1;bool operator==(const OrchestraRatio &o) const { return num == o.num && den == o.den; }bool one() const { return num == den; } };   // times as fast
OrchestraRatio orchestraRatio(int speed);
// ... and FIT: a loop whose bar is `recorded` frames, played so that it is `session` frames.
OrchestraRatio orchestraRatio(int speed, int64_t recorded, int64_t session);

struct OrchestraPlay {
  uint8_t direction = OdForward, speed = OrchestraSpeedOne;
  bool stretch = true;                                         // SPEED and FIT keep the pitch (off: as a tape)
  bool fit = false;                                            // played at the session's tempo, whatever its own is
  uint8_t fadeIn = 0, fadeOut = 0;                             // GRANOLA's steps: PLAY and STOP
  uint8_t wander = OwOff, copies = OcOff;
  std::array<std::array<uint8_t, 3>, OrchestraWanders> w{{{{0, 0, 0}}, {{1, 1, 0}}, {{2, 3, 0}}, {{2, 0, 0}}}};
  std::array<std::array<uint8_t, 4>, OrchestraCopyModes> c{{{{0, 0, 0, 0}}, {{2, 50, 50, 1}}, {{0, 1, 80, 0}}, {{0, 40, 2, 0}}, {{0, 0, 40, 0}}}};
  bool glitch = false;uint8_t intensity = 40, complexity = 40;
  uint32_t seed = 1;
  bool operator==(const OrchestraPlay &o) const {
    return direction == o.direction && speed == o.speed && stretch == o.stretch && fit == o.fit && fadeIn == o.fadeIn && fadeOut == o.fadeOut && wander == o.wander && copies == o.copies && w == o.w && c == o.c && glitch == o.glitch && intensity == o.intensity && complexity == o.complexity && seed == o.seed;
  }
  bool plain() const { return direction == OdForward && speed == OrchestraSpeedOne && !fit && wander == OwOff && copies == OcOff && !(glitch && intensity); }
};

// The seat's tabs. Every setting: its name, what it says, how far along its range (below 0: a choice), a step of it.
enum OrchestraStripTab : int { OpMix, OpPlay, OpWander, OpCopies, OpGlitch, OrchestraStripTabs };
enum OrchestraPlayRow : int { OrDirection, OrSpeed, OrFit, OrStretch, OrFadeIn, OrFadeOut, OrchestraPlayRows };   // PLAY's
const char *orchestraStripTabName(int tab);
int orchestraPlayRows(const OrchestraPlay &, int tab);
const char *orchestraPlayName(const OrchestraPlay &, int tab, int row);
std::string orchestraPlayValue(const OrchestraPlay &, int tab, int row);
float orchestraPlayBar(const OrchestraPlay &, int tab, int row);
void orchestraPlayStep(OrchestraPlay &, int tab, int row, int d, bool coarse);
void orchestraPlayDraw(OrchestraPlay &, int tab, uint32_t seed);   // the tab's settings anew (FIT, STRETCH and the fades stay the player's)
void orchestraPlayDrawAll(OrchestraPlay &, uint32_t seed);         // how the loop is played, all of it: never as it was, never straight
void orchestraPlayCheck(OrchestraPlay &);                          // within range (a session's)

// A loop in memory at one SPEED. Filled before the audio sees it; let go once no playhead reads it.
struct OrchestraRam {
  uint64_t id = 0;OrchestraRatio rate;bool stretch = false;
  int64_t frames = 0, whole = 0;                               // its own; the recording's
  float gain = 1;std::vector<int16_t> pcm;                     // stereo
  mutable std::atomic<int> users{0};                           // (the audio thread's count)
};

// One seat's playheads. Audio thread only.
class OrchestraHeads {
public:
  static constexpr int Reads = 24, Shown = 8, Desired = 12;
  // What a seat may borrow from: another seat's loop, and how long it has been playing.
  struct Other { const OrchestraRam *ram = nullptr;int64_t at = 0; };
  // (bar: the one whose sixteenth is the grid, the session's, or the loop's own where it goes at another tempo; recorded: a
  // bar of the recording in its own frames, where FIT makes that another, else 0; measure: the loop's bar, of `steps` steps,
  // as it is heard, where that is another, else 0)
  struct Scene { const OrchestraRam *ram = nullptr;int bars = 1;int64_t bar = 88200;const Other *other = nullptr;int others = 0, self = 0;int steps = 16;int64_t measure = 0;int64_t recorded = 0;int64_t own() const { return measure > 0 ? measure : bar; }int64_t rec() const { return recorded > 0 ? recorded : bar; } };
  // n frames (added) from `at`, frames since the loop started; with no loop in the scene they close. soft: joined on the
  // way, not at the loop's start.
  void render(const OrchestraPlay &, const Scene &, int64_t at, int n, float *out, bool soft = false);
  void reset();                                                // (every loop held is let go)
  bool idle() const { return !live; }
  // for the screen: where each playhead is (0 .. 1 of the loop) and how loud
  int shown = 0;std::array<float, Shown> where{}, loud{};std::array<int, Shown> way{};
  struct Want { const OrchestraRam *ram;int64_t pos;int dir;float gain, pan; };
  // Where the playheads are to be at `at`, and until when that holds. (The tests ask it too.)
  static int plan(const OrchestraPlay &, const Scene &, int64_t at, Want *want, int64_t &until);
private:
  struct Read { const OrchestraRam *ram = nullptr;int64_t pos = 0;int dir = 1;float l = 0, r = 0, toL = 0, toR = 0; };
  std::array<Read, Reads> read{};int live = 0;
  int64_t next = -1, until = 0;OrchestraPlay seen;const OrchestraRam *ram = nullptr;int64_t bar = 0, measure = 0;
};
} // namespace amalthea
