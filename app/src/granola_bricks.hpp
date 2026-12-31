#pragma once
// BRICKLAYER: a SYNTH track's fourth play mode (docs/GRANOLA.md), TONITOR's sequencer built a note at a time
// (firmware/src/bricks.c). Up to 32 notes of the key, played in the order they were added, spread over LENGTH steps as
// evenly as can be (a Euclidean rhythm). They are kept as steps of the scale and an octave, so they follow the key.
// Steps are divisions of the session's TEMPO (RESOLUTION, SPEED). What VARIATION does to the pace (a rest, a rush, a
// drag) lasts whole steps, so the sequence always comes back onto the beat.
//
// The SYNTH is played live by the track's engine (GranolaInstrument), as BALLSY and FUGITIVE play it.
#include "granola_ballsy.hpp"
#include <array>
#include <cstdint>
namespace amalthea {

struct BricksControls {
  std::array<BrickNote, BricksMax> note{};int count = 0;
  int length = 1, speed = FugitiveUnison, rate = 3, direction = 0, climb = 0;   // climb: -1 down, 0 off, 1 up
  float harmony = 0, variation = 0, stutter = 0, gate = .7f;
  double tempo = 100;        // the session's (PARLIAMENT's in a seat)
  int lowest = 48;           // the key's root, in the recipe's register (degree 0)
  std::array<int8_t, 12> scale{};int scaleSize = 7;   // the key's semitones above the root
  uint32_t seed = 1;
  bool playing = false;
  BrickPress press{};        // a note heard by hand (X)
};
// The controls the values (BrLength's first, as the LFOs move them now) ask for. The rest is the caller's.
BricksControls granolaBricksControls(const float *values);

class Bricks {
public:
  void reset() { fresh = true; }   // back to the first step
  // n frames (a multiple of 32, at most 256): the steps due play `instrument`, which is rendered into `out` (added).
  // The instrument rings on after the sequence stops.
  void render(float *out, int n, const BricksControls &, GranolaInstrument *);
  uint32_t pressed() const { return seen; }   // the last note heard by hand
  const GranolaState::Bricks &view() const { return picture; }
  int notesPlayed() const { return played; }   // (tests)
  const std::array<uint32_t, 128> &notesHeard() const { return heard; }   // (tests: how often each MIDI note was played)
private:
  struct Event { int64_t at = 0;int degree = 0, velocity = 0, length = 0; };
  double step(const BricksControls &, int64_t at, double frames);   // the step due, and how long until the next (frames)
  void strike(const BricksControls &, int64_t at, double frames);
  void advance(const BricksControls &, int length);
  void place(int64_t at, int degree, double velocity, double length);
  float rand();
  bool odds(float chance) { return rand() < chance; }
  int in(int lo, int hi);
  std::array<Event, 96> queue{};int queued = 0;
  std::array<int, 4> history{};int known = 0;   // the last steps played (a beat repeat plays them again)
  int64_t clock = 0;double until = 0;
  int pos = 0, now = 0, passed = 0, climbed = 0, way = 1, repeat = 0, rest = 0, rush = 0, drag = 0;
  uint32_t rng = 1, seen = 0;
  bool wasRunning = false, fresh = true;
  int played = 0;std::array<uint32_t, 128> heard{};
  float trim = 1, power = 0;   // the level: a slow ceiling over chords and stutters
  GranolaState::Bricks picture;
};
} // namespace amalthea
