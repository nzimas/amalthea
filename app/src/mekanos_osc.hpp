#pragma once
// MEKANOS's oscillator (mekanos.hpp): Mutable Instruments' macro oscillator (third_party/braids, MIT), all 47 of its
// models, as the voice plays it: twelve frames at a time, rendered at twice the rate as blocks of 24 (the module's own
// size: its struck models decay by the block) and brought down by a half-band filter.
#include <cstdint>
#include <memory>
namespace amalthea {

constexpr int MekanosModels = 47, MekanosTick = 12;   // frames at 44.1 kHz
class MekanosOsc {
public:
  MekanosOsc();
  ~MekanosOsc();
  void reset();                  // silence, as new
  void strike();                 // a new hit
  // pitch: a MIDI note (its fractions kept to 1/128); timbre, color: 0 .. 1.
  void set(int model, float pitch, float timbre, float color);
  // 12 frames into `out`, about -1 .. 1; `sync` (or null): 12 frames, above 0 where the other oscillator's cycle starts
  // (at that fraction of the frame). `cycles` (or null) gets this one's, for the other to follow.
  void render(float *out, const float *sync, float *cycles);
private:
  struct Impl;
  std::unique_ptr<Impl> impl;    // (made once, with the voice: nothing is allocated while it plays)
};
// Models whose hit rings by itself (struck, plucked, the drums): the voice lets them ring.
bool mekanosStruck(int model);
} // namespace amalthea
