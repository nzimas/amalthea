#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// FIREFLIES' stages (docs/FIREFLIES.md): what a pulse's sound goes through before its level and pan, a chain a pulse.
//
//   RATE  ->  DRIVE  ->  FILTER  ->  BITS  ->  CHORUS        (DRIVE after the filter where a sound asks for it)
//
// After the Digitone II's track effects and filters. A voice names its stages (fireflies_timbres.inc); the voices of build 265
// and before have none, and a pulse with none passes untouched, to the last bit. Knows nothing of rhythm, voices or patches.
#include <array>
#include <cstdint>
#include <memory>
namespace amalthea {
enum PulseFilter : uint8_t { PfOff, PfLadder, PfLow, PfBand, PfHigh, PfCombPlus, PfCombMinus, PulseFilters };   // (saved by number: append only)
enum PulseDrive : uint8_t { PdOff, PdClip, PdValve, PdFold, PulseDrives };
const char *pulseFilterName(int);
const char *pulseDriveName(int);
struct PulseStages {
  uint8_t filter = PfOff; float cutoff = .75f, reso = .2f;   // a comb: how bright it rings, how long
  float sweep = 0, fall = .3f;                               // what a strike opens it by, and how long that takes to go. A comb: its interval (pulseCombSteps)
  uint8_t drive = PdOff; float amount = .4f; bool after = false;
  float bits = 0, rate = 0, chorus = 0;
  bool any() const { return filter || drive || bits > 0 || rate > 0 || chorus > 0; }
  bool operator==(const PulseStages &o) const { return filter == o.filter && cutoff == o.cutoff && reso == o.reso && sweep == o.sweep && fall == o.fall && drive == o.drive && amount == o.amount && after == o.after && bits == o.bits && rate == o.rate && chorus == o.chorus; }
};
void pulseStagesCheck(PulseStages &);
int pulseCombSteps(float sweep);                             // semitones off its pulse's note
float pulseBits(float v);                                    // 16 .. 1.9
float pulseRateHz(float v);                                  // 48000 .. 475
float pulseCutoffHz(float v);                                // 5 .. 22000
class PulseChain {
 public:
  PulseChain(); ~PulseChain(); PulseChain(PulseChain &&) noexcept; PulseChain &operator=(PulseChain &&) noexcept;
  void set(const PulseStages &, float gain);                 // gain: a voice's, so that it comes out as loud as the others
  void strike(int at, float hz, float attack, float open);
  bool run(float *l, float *r, bool sounding);               // a block in place; false: silent
  void quiet();
 private:
  struct Impl; std::unique_ptr<Impl> m;
};
} // namespace amalthea
