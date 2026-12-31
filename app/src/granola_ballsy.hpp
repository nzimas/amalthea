#pragma once
// BALLSY: a SYNTH track's other play mode (docs/GRANOLA.md), a physics sequencer. Grown from Tonitor's BALLSY
// (balls in a box whose walls are the scale's notes), with what the instruments around it taught: the box
// is a polygon of three to eight sides or a circle and can turn (the OP-1's Tombola, Bitwig's Ricochet),
// gravity pulls the balls down and BOUNCE takes energy at each hit until they rest and are thrown again
// (Bitwig's Dribble, the bouncing ball), the balls knock into each other, a hit is as loud as the ball struck
// the wall (its speed across it), and the notes pass through three note FX that mangle the line without
// ratchets: ECHO (each repeat a step further along the key, Ableton's Note Echo with its pitch in the
// feedback), HARMONY (a chord of the key, strummed) and SCATTER (a note thrown a step, two or an octave away).
//
// The SYNTH is played live by the track's engine (GranolaInstrument), not rendered and granulated: BALLSY is
// what the balls play, as they play it.
#include "granola_dsp.hpp"
#include "granola_vault.hpp"
#include "metalbox.hpp"
#include "granola_heart.hpp"
#include <array>
#include <cstdint>
#include <memory>
namespace amalthea {

// One of the SYNTH's engines played live (granola_synth.h's granola_*_new): made off the audio thread, played
// on it. Notes start `delay` frames into the next render.
class GranolaInstrument {
public:
  // `gain`: what brings the recipe to the level its rendered line has (granolaRenderSynth's).
  static std::shared_ptr<GranolaInstrument> make(const GranolaSynth &, int root, float gain, int scale = -1);   // scale: the session's, for an engine that tunes by it
  ~GranolaInstrument();
  bool note(int delay, int length, int note, int velocity);
  void render(float *stereo, int n);   // adds n frames (any number), stereo interleaved
  void release();                      // every note let go
  void tempo(double bpm);              // METALBOX's SHIFT and PLIANT's rhythms keep to the beat
  int active() const;                  // voices sounding
  GranolaInstrument(const GranolaInstrument &) = delete;
  GranolaInstrument &operator=(const GranolaInstrument &) = delete;
private:
  GranolaInstrument() = default;
  int engine = 0;float gain = 1;
  int released = -1;   // frames since release() (-1: playing): it rings on, then fades (a drone would ring forever)
  float fade = 1;
  void *hybrid = nullptr, *rings = nullptr, *other = nullptr;
  std::unique_ptr<Metalbox> tines;
  std::unique_ptr<GranolaHeart> heart;        // PULL, TURN
  std::unique_ptr<GranolaVaultVoice> vault;   // one of VAULT's machines
  std::unique_ptr<CorpusVoices> creature;     // CORPUS
  std::array<float, 64> spare{};int spareN = 0;   // frames the engine made beyond the last block, 31 at most
};

struct BallsyControls {
  float speed = .45f, gravity = 0, spin = .5f, chaos = .2f, length = .45f, echo = 0, harmony = 0, scatter = 0, bounce = 1;
  int balls = 3, sides = 4, range = 2, echoStep = 2;
  double tempo = 100;        // the recipe's (ECHO TIME's beats)
  int lowest = 48;           // the lowest wall note's MIDI note (degree 0)
  std::array<int8_t, 12> scale{};int scaleSize = 7;   // the key's semitones above the root
  uint32_t seed = 1;         // the design (ECHO's walk, HARMONY's chord and strum, the throws)
  bool playing = false;
};

class Ballsy {
public:
  Ballsy();
  void reset(uint32_t seed);   // the balls thrown again from near the middle
  // n frames (a multiple of 32, at most 256): the balls move, their hits play `instrument`, which is
  // rendered into `out` (added). The instrument rings on after the balls stop.
  void render(float *out, int n, const BallsyControls &, GranolaInstrument *);
  const GranolaState::Ballsy &view() const { return picture; }
  int notesPlayed() const { return played; }   // (tests)
  struct Ball { float x = 0, y = 0, vx = 0, vy = 0, ws = 0, wa = 0, ts = 0, ta = 0, slow = 0;double lastHit = -1; };
  struct Event { int64_t at = 0;int degree = 0, velocity = 0, length = 0;uint8_t kind = 0;float hx = 0, hy = 0; };
  // A hit's notes, as the FX make them (tests: what ECHO, HARMONY and SCATTER do).
  void hit(const BallsyControls &, int64_t at, int degree, float strength, float hx, float hy);
  const std::array<Event, 96> &pending(int &count) const { count = queued; return queue; }
private:
  void step(const BallsyControls &, float dt, int64_t at);
  void throwBall(Ball &, const BallsyControls &, bool up);
  float rand();
  float bi() { return rand() * 2 - 1; }
  void push(const Event &);
  std::array<Ball, BallsyMaxBalls> balls{};int thrown = 0;
  float angle = 0;
  uint32_t rng = 1, design = 1;
  int64_t clock = 0;
  std::array<Event, 96> queue{};int queued = 0;
  bool wasRunning = false;
  int played = 0;
  GranolaState::Ballsy picture;
};
} // namespace amalthea
