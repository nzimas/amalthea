#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// PULL and TURN, two ENGINEs of GRANOLA's SYNTH (docs/GRANOLA.md; docs/research/NEW-HEART.md has where they come from).
//   PULL  three swarms of sixteen oscillators that hear each other. Under a certain pull they slip past each other, over it
//         they fall in step, and the timbre lives at that edge. A leader holds the note, so pitch stays.
//   TURN  eight numbers on a sphere. A signal turns a plane of it, so nothing can blow up; HOLD draws it towards what it was
//         one cycle of the note ago: between running wild and standing still, pitch stays while the timbre moves.
// Three voices at most, the quietest giving way. A recipe's sound is drawn from the seed when the instrument is made.
#include <cstdint>
#include <memory>
namespace amalthea {
int granolaHeartRecipes(int engine);               // GePull or GeTurn (granola.hpp)
const char *granolaHeartName(int engine, int recipe);
int granolaHeartStyle(int engine, int recipe);     // the kind of line it plays (granola_synth.h's styles)
int granolaHeartOctave(int engine, int recipe);    // its register, octaves from C3
class GranolaHeart {
public:
  static constexpr int Block = 32, Voices = 3;
  GranolaHeart(int engine, int recipe, uint32_t seed, int capacity);   // (allocates: not on the audio thread)
  ~GranolaHeart();
  bool note(int delay, int length, int note, int velocity);   // `delay` frames from the next block; false: too many wait
  void release();                // every note let go, none waiting
  int active() const;            // voices sounding
  void block(float *stereo);     // Block frames, interleaved, written
private:
  struct Impl;std::unique_ptr<Impl> impl;
};
} // namespace amalthea
