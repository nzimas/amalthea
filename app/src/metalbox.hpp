#pragma once
// METALBOX, GRANOLA's fifteenth SOURCE (docs/METALBOX.md): the tuned percussion, from the kalimba to the
// glockenspiel, the celesta, the vibraphone, the xylophone, the marimba and the tubular bells, held by a coil when asked,
// after Korg's phase8.
//   TINE    a clamped strip of steel: its fundamental (twice, a hair apart), two bending overtones and two of twisting,
//           struck by a pulse (how hard, where), damped by FELT, kept sounding by the coil when ENVELOPE asks for it
//   BAR     the strip let go of its clamp: from a kalimba's tine to a glockenspiel's bar, free at both ends
//   BOX     a wooden box tuned to the note under it, as a celesta has: the note comes up, the overtones go quiet
//   WOOD    the bar's matter, from steel to rosewood: it rings briefly, its overtones more briefly still
//   TUBE    the bar rolled into a tube, a tubular bell: the note heard is the one its overtones agree on
//   TURN    the matter changes while it rings: wood into steel, steel into wood, over PACE
//   SETTLE  its overtones move while it rings: up to the middle they fall into octaves and fifths of the note, past it they
//           start there and drift out to their own, over PACE
//   UNFOLD  the strike taken apart: the highest overtone first, the note itself last
//   HAND    a note hands what it has over to another tine in tune with it, which wakes as it fades
//   BOLT    something loose on the tine: it rattles while the tine swings far enough to touch it
//   PICKUP  a plate under the tine: the nearer the tine swings to it the louder, one way only (GAP)
//   FOLDER  VELOCITY strikes harder and, past the middle, folds
//   AM      TREMOLO, DIVE (a sine that falls onto the tine's pitch at each note) or PITCHED (a sine at a ratio of it)
//   OUT     the folded sound through the ENVELOPE, and AIR: the bare pickups of every tine, never closed
// Eight tines. A note plays the tine tuned to it, or tunes the quietest one; each strike shakes the others a little.
// The track plays it as it plays the SYNTH (granola_synth.cpp): a line granulated, BALLSY or FUGITIVE.
#include <array>
#include <cstdint>
#include <vector>
namespace amalthea {
// A sound: 0 .. 100 each, but MOD (0 .. 2) and QUANT (0, 1). Saved by place: append only.
enum MetalboxValue : int { LmShape, LmTwist, LmHard, LmPlace, LmRing, LmFelt, LmGap, LmVelocity, LmEnvelope, LmAir, LmMod, LmDepth, LmRate, LmQuant,
                          LmShift, LmBolt, LmSympathy, LmFrame, LmSpread, LmBar, LmBox, LmWood, LmTube,
                          LmTurn, LmSettle, LmUnfold, LmHand, LmPace, MetalboxValues };
enum MetalboxMod : int { LmTremolo, LmDive, LmPitched, MetalboxMods };
using MetalboxSound = std::array<int16_t, MetalboxValues>;
struct GranolaSynth;
MetalboxSound granolaMetalboxSound(const GranolaSynth &);   // a track's patch (granola_synth.cpp)

int metalboxRecipes();
const char *metalboxRecipeName(int recipe);
int metalboxRecipeStyle(int recipe);    // the kind of line it plays (granola_synth.h's styles)
int metalboxRecipeOctave(int recipe);   // its register, octaves from C3
MetalboxSound metalboxRecipe(int recipe);                  // as written
MetalboxSound metalboxDraw(int recipe, uint32_t seed);     // a little moved, the same for a seed
// SHIFT's echo, in beats (0: none); PITCHED's ratio to the tine.
double metalboxShiftBeats(int shift);
float metalboxRatio(int rate, bool quant);

class Metalbox {
public:
  static constexpr int Block = 32, Tines = 8, Modes = 6;
  // Made off the audio thread (it allocates). `root`: the key's (0 = C), what the untouched tines are tuned to.
  // `capacity`: how many notes may wait at once.
  Metalbox(const MetalboxSound &, uint32_t seed, int root, double tempo, int capacity);
  void tempo(double bpm) { if (bpm > 0) bpmNow = bpm; }
  bool note(int delay, int length, int note, int velocity);   // `delay` frames from the next block; SHIFT's echo is added
  void release();                // every note let go, none waiting
  int active() const;            // tines sounding
  void block(float *stereo);     // Block frames, interleaved, written
private:
  struct Note { int64_t start; int length, note; float velocity; };
  struct Tine {
    bool tuned = false;int note = 0;float f0 = 0;uint64_t age = 0;
    std::array<float, Modes> re{}, im{}, c{}, s{}, w{}, tip{}, omega{}, keep{}, radius{};   // each mode: where it is, how it turns, how a strike reaches it and it the pickup
    int pulse = 0, pulseFrames = 0, pulseEnd = 0;float pulseGain = 0, drag = 1, rise = 0;   // the strike under way
    std::array<int, Modes> wait{};                                     // UNFOLD: how long each mode waits for it
    std::array<float, Modes> omegaTo{}, keepTo{};int64_t struck = 0;    // TURN, SETTLE: where each mode is going, and since when
    int partner = -1;bool woke = false;                                // HAND
    enum Stage : uint8_t { Off, Attack, Decay, Sustain, Release } stage = Off;
    float env = 0, target = 1;bool held = false, fed = false;int64_t end = 0;
    float boxC = 0, boxS = 0, boxRe = 0, boxIm = 0, boxFeed = 0;                    // the box under it
    float grip = 1, had = 0;bool touching = false;                              // the bolt, this touch
    float phase = 0, dive = 0;                                         // the AM
    float low = 0, foldAt = 0, foldIntegral = -1, left = .7f, right = .7f, outL = 0, outR = 0;
    float energy() const;
    float store() const;
  };
  bool push(const Note &);
  void strike(const Note &);
  void tune(Tine &, int note);
  void segment(float *stereo, int n);
  float rand() { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return float(rng >> 8) * (1.f / 16777216.f); }

  std::array<float, MetalboxValues> v{};   // 0 .. 1
  int mod = 0;bool quant = false;
  uint32_t seed = 1, rng = 1;
  double bpmNow = 100;
  float motor = 0;bool travels = false;
  float ratio = 1, rattleC = 0, rattleS = 0, rattleRe = 0, rattleIm = 0;
  std::array<float, 2> frameRe{}, frameIm{}, frameC{}, frameS{};
  float tick = 0, tickLast = 0, ghostL = 0, ghostR = 0;
  float attackK = 1, decayK = 1, releaseK = 1, attackSeconds = 0;bool sustains = false;
  std::array<Tine, Tines> tine{};
  std::vector<Note> queue;size_t capacity;
  int64_t clock = 0;uint64_t ages = 0;
};
} // namespace amalthea
