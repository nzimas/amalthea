#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// Amalthea's master REVERB: the Biofield's own, taken out of its translated program (docs/REVERB.md).
#include <memory>
namespace amalthea {
struct MasterSettings;
// The instrument's reverb by itself, bit for bit: sixteen frames at a time at 44.1 kHz, words of 24 bits, left and right in
// turn. Its two inputs are summed inside; both outputs are wet only.
class BiofieldReverb {
public:
  static constexpr int Frames = 16;
  struct Controls {   // as in its list, 0 .. 127 each; at first, what suits most sounds
    int size = 53, shape = 64, decay = 100, lowpass = 100, highpass = 0, diffusion = 100, damping = 110;
    bool operator==(const Controls &o) const { return size == o.size && shape == o.shape && decay == o.decay && lowpass == o.lowpass && highpass == o.highpass && diffusion == o.diffusion && damping == o.damping; }
  };
  BiofieldReverb();
  ~BiofieldReverb();
  void set(const Controls &);   // what rings goes on ringing
  void clear();
  void play(const int *in, int *out);   // Frames pairs each
private:
  struct Impl;
  std::unique_ptr<Impl> impl;
};
// It as a master bus: the settings of module 9 (DECAY, LOW and HIGH TONE, PREDELAY, WIDTH, their frequencies), floats, a frame
// at a time. PREDELAY and the two shelves are before it, WIDTH after it. Nothing here allocates but the constructor.
class MasterReverb {
public:
  MasterReverb();
  ~MasterReverb();
  void configure(const MasterSettings &);
  void clear();
  void process(float l, float r, float &outL, float &outR);
private:
  struct Impl;
  std::unique_ptr<Impl> impl;
};
int biofieldDecay(int decay);               // the instrument's DECAY for a master DECAY of 0 .. 100
float masterReverbSeconds(int decay);      // how long its tail takes to fall by 60 dB
} // namespace amalthea
