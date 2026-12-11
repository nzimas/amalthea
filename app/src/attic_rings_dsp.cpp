// SPDX-License-Identifier: GPL-3.0-or-later
// RINGS (docs/RINGS.md): Mutable Instruments Rings' resonators (third_party/rings, unchanged: Emilie Gillet's code,
// MIT) made an ATTIC module, the sound coming in as the exciter, as a cable into Rings' IN does.
//   MODEL                 MODAL: rings::Resonator, the modal bank (up to 64 band-pass modes, their partials
//                         stretched by STRUCTURE, their Q from DAMPING and BRIGHTNESS, picked up at POSITION as the
//                         module does, odd and even modes summed); STRING: rings::String, the Karplus-Strong string
//                         with its dispersion (from STRUCTURE, as Rings' part.cc works it out), brightness, damping
//                         and position.
//   a unit (up to eight)  one resonator tuned to its PITCH (in a key it snaps to it), its own DAMPING and
//                         BRIGHTNESS, GAIN and SPREAD: units on one channel are Rings' voices side by side.
//   the module            STRUCTURE, POSITION, MODES (the modal bank's resolution: 8 .. 64, Rings' polyphony
//                         halving it; the CPU it takes), INPUT (the drive into the resonators), TRANSPOSE; LEVEL, MIX.
// Rings runs at 48 kHz; here at ATTIC's rate (the filters take frequencies per sample, so a pitch stays a pitch;
// decays scale with the rate, by under 9 %).
#include "attic_units.hpp"
#include "rings/dsp/resonator.h"
#include "rings/dsp/string.h"
#include <cstring>
#include <memory>
namespace amalthea {
namespace attic {
namespace {
enum RingsParam { RActive, RPitch, RDamping, RBrightness, RGain, RSpread, RModel, RStructure, RPosition, RModes, RInput, RTranspose, RLevel, RMix };

struct Cell {
  rings::Resonator modal;
  rings::String string;
  // zeroed first, as Rings' static objects are: String::Init leaves src_phase_ unset (on the heap, whatever was there;
  // on Linux the string never ran)
  void init() { std::memset(static_cast<void *>(this), 0, sizeof *this); modal.Init(); string.Init(true); }
};

class RingsModule final : public UnitEffect {
public:
  RingsModule() : UnitEffect(AkRings) {}

private:
  void prepared() override {
    if (!cells) cells.reset(new Cell[EffectUnits * MaxChannels]);
    for (int i = 0; i < EffectUnits * MaxChannels; ++i) cells[size_t(i)].init();
  }
  void unit(ParamSource &P, int u, bool fresh) override {
    const float note = keyNote(P, P.value(slot(RPitch, u), u) + P.value(slot(RTranspose), u));
    freq[u] = std::clamp(440.f * std::exp2((note - 69) / 12) / sr, 0.0002f, 0.24f);
    damping[u] = std::clamp(P.value(slot(RDamping, u), u), 0.f, 0.995f);
    brightness[u] = std::clamp(P.value(slot(RBrightness, u), u), 0.f, 1.f);
    structure[u] = std::clamp(P.value(slot(RStructure), u), 0.f, 0.9995f);
    position[u] = std::clamp(P.value(slot(RPosition), u), 0.f, 1.f);
    model[u] = P.value(slot(RModel), u) >= 0.5f ? 1 : 0;
    modes[u] = std::clamp(int(std::lround(P.value(slot(RModes), u))), 8, 64);
    drive[u] = dbToGain(P.value(slot(RInput), u));
    if (fresh) for (int c = 0; c < MaxChannels; ++c) at(u, c).init();
  }
  Cell &at(int u, int c) { return cells[size_t(u * MaxChannels + c)]; }
  void cell(int u, int c, const float *in, float *out, int n) override {
    Cell &z = at(u, c);
    float x[Block], a[Block], b[Block];
    for (int k = 0; k < n; ++k) x[k] = std::clamp(in[k] * drive[u], -4.f, 4.f);
    if (model[u] == 0) {
      z.modal.set_frequency(freq[u]);
      z.modal.set_structure(structure[u]);
      z.modal.set_brightness(brightness[u]);
      z.modal.set_damping(damping[u]);
      z.modal.set_position(position[u]);
      z.modal.set_resolution(modes[u]);
      z.modal.Process(x, a, b, size_t(n));
      for (int k = 0; k < n; ++k) out[k] = a[k] + b[k];
    } else {
      // Rings' part.cc: the dispersion from STRUCTURE (none about a quarter, then stiffer, or a negative stretch)
      const float s = structure[u];
      float dispersion = s < 0.24f ? (s - 0.24f) * 4.166f : s > 0.26f ? (s - 0.26f) * 1.35f : 0.f;
      z.string.set_dispersion(dispersion);
      z.string.set_frequency(freq[u]);
      z.string.set_brightness(brightness[u]);
      z.string.set_damping(damping[u]);
      z.string.set_position(position[u]);
      // (the string at Rings' own input level: with tones in it comes out about as loud as the modal bank, with noise
      // in quieter; a draw's level check evens a patch out)
      std::fill(a, a + n, 0.f); std::fill(b, b + n, 0.f);   // (String::Process adds into its outputs, as Rings' part.cc expects)
      for (int at0 = 0; at0 < n; at0 += int(rings::kMaxBlockSize)) {   // (in Rings' own block size)
        const int m = std::min(int(rings::kMaxBlockSize), n - at0);
        z.string.Process(x + at0, a + at0, b + at0, size_t(m));
      }
      for (int k = 0; k < n; ++k) out[k] = (a[k] + b[k]) * 0.5f;
    }
    for (int k = 0; k < n; ++k) if (!std::isfinite(out[k]) || std::fabs(out[k]) > 64.f) { z.init(); std::fill(out, out + n, 0.f); break; }
    for (int k = 0; k < n; ++k) {   // a soft ceiling past +12 dB (a resonance struck square on its pitch); below, untouched
      const float v = out[k] * 0.25f;
      out[k] = 4 * v * (27 + v * v) / (27 + 9 * v * v);
    }
  }
  void clearUnit(int u) override { for (int c = 0; c < MaxChannels; ++c) at(u, c).init(); }
  std::unique_ptr<Cell[]> cells;
  float freq[EffectUnits] = {}, damping[EffectUnits] = {}, brightness[EffectUnits] = {}, structure[EffectUnits] = {}, position[EffectUnits] = {}, drive[EffectUnits] = {};
  int model[EffectUnits] = {}, modes[EffectUnits] = {};
};
} // namespace
std::unique_ptr<Module> makeRings() { return std::make_unique<RingsModule>(); }
} // namespace attic
} // namespace amalthea
