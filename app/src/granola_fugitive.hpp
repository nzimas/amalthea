#pragma once
// FUGITIVE: a SYNTH track's third play mode (docs/GRANOLA.md), VASCULAR's fugue machine on one track. A subject,
// an arpeggio of a chord of the key broken in a pattern, is walked by up to four playheads at once. Each walks it
// its own way (FORWARD, REVERSE, PENDULUM, RANDOM), at its own pace (1/32 to four times the subject's), and
// answers it in the key (TRANSPOSE, OCTAVE); each adds its own ornaments: RATCHET (a step struck two to four
// times), LOOP (the last two or three notes again), ORNAMENT (a grace note from the degree beside it) and ECHO
// (dotted repeats, softer each time). Every eight bars the heads meet again at the top of the subject and play
// the same eight bars over: a fugue, not a stream. A head slower than x1/4 makes that longer (x1/32: 64 bars), or it
// would never get past its first notes.
//
// The SYNTH is played live by the track's engine (GranolaInstrument), as BALLSY plays it.
#include "granola_ballsy.hpp"
#include <array>
#include <cstdint>
namespace amalthea {

struct FugitiveHead {
  int direction = 0, speed = FugitiveUnison, transpose = 0, octave = 0;   // transpose: degrees, -7 .. 7; octave -2 .. 2
  float ratchet = 0, loop = 0, ornament = 0, echo = 0;
};
struct FugitiveControls {
  int chord = 0, pattern = 0, rate = 1, root = 0, span = 2, registerShift = 0, heads = 2;   // registerShift: octaves
  float gate = .6f;
  std::array<FugitiveHead, FugitiveHeads> head{};
  double tempo = 100;        // the session's (PARLIAMENT's in a seat)
  int lowest = 48;           // the key's root, in the recipe's register (degree 0)
  std::array<int8_t, 12> scale{};int scaleSize = 7;   // the key's semitones above the root
  uint32_t seed = 1;         // the heads' streams (their ornaments, the RANDOM walk)
  bool playing = false;
};
// The controls a sound's values ask for; `offsets` (when given): the MOD MATRIX's first nine destinations' moves now
// (granolaFugitiveDest), every head moved alike. The key, tempo, register and transport are the caller's.
using FugitiveHeadValues = std::array<std::array<float, FugitiveHeadParams>, FugitiveHeads>;
using FugitiveSubjectValues = std::array<float, FugitiveSubjectParams>;
FugitiveControls granolaFugitiveControls(const FugitiveHeadValues &, const FugitiveSubjectValues &, const float *offsets = nullptr);

class Fugitive {
public:
  static constexpr int Bars = 8, Total = Bars * GranolaTicksPerBar;   // the cycle the heads meet again at (longer with a slow head)
  void reset();   // the heads back to the top of the subject
  // n frames (a multiple of 32, at most 256): the heads walk, their notes play `instrument`, which is rendered
  // into `out` (added). The instrument rings on after the heads stop.
  void render(float *out, int n, const FugitiveControls &, GranolaInstrument *);
  const GranolaState::Fugitive &view() const { return picture; }
  int notesPlayed() const { return played; }   // (tests)
  int notesQueued() const { return queued; }
  const std::array<uint32_t, 128> &notesHeard() const { return heard; }   // (tests: how often each MIDI note was played)
private:
  struct Voice {
    double t = 0;int i = 0, cooled = 0, count = 0;
    std::array<int, 8> history{};   // the subject's notes it played last (newest last)
    std::array<int, 16> taken{};int takenAt = 0;   // the quarter ticks it placed notes on lately (never two on one)
    uint32_t rng = 1;
  };
  struct Event { int64_t at = 0;int note = 0, velocity = 0, length = 0;int8_t k = 0, head = 0; };
  static double cycleOf(const FugitiveControls &);
  void restart(const FugitiveControls &);
  void stepVoice(int h, const FugitiveControls &, double startTick, double base, double fpt);
  void place(int h, const FugitiveControls &, double t, int k, int degree, double velocity, double length, double startTick, double base, double fpt);
  int position(Voice &, int direction);
  float rand(Voice &v);
  std::array<Voice, FugitiveHeads> voice{};
  std::array<int8_t, FugitiveSubjectMax> notes{};int count = 0;
  double end = Total;        // this cycle's length in ticks
  double tick = 0;           // where in the cycle the next block starts
  int64_t clock = 0;
  std::array<Event, 192> queue{};int queued = 0;
  bool wasRunning = false, fresh = true;
  int played = 0;std::array<uint32_t, 128> heard{};
  float trim = 1, power = 0;   // the level: what four busy heads are brought down by, and their slow mean square
  GranolaState::Fugitive picture;
};
} // namespace amalthea
