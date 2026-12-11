// SPDX-License-Identifier: GPL-3.0-or-later
// FILTER (docs/FILTER.md): the platform's multimode filter (multimode_filter.hpp, the FILTER insert) made an ATTIC
// module. A unit is one resonant filter: the insert's trapezoidal state-variable filter at twice the rate between the
// same matched half-band filters, its six modes (LOW PASS, BAND PASS, HIGH PASS, NOTCH, ALL PASS, PEAK, each with
// the insert's output weights; the low pass keeps unity gain at DC for every Q), its DRIVE (tanh into the filter at
// the high rate, normalised so a full-scale input comes out full scale).
//   a unit (up to eight)  its PITCH (the cutoff as a note: in a key it snaps to it, so resonant sweeps sing in the
//                         key), its RES (Q 0.5 .. 40: past the insert's 12, a ringing filter for the modulators to
//                         sweep), its MODE, its GAIN and SPREAD.
//   the module            DRIVE and TRANSPOSE shared (each unit its own copy all the same: polyadic); LEVEL, MIX.
// Changed from the insert: the cutoff, Q and mode glide per sample as the insert's do (its 3 ms), but from the value
// each block brings; the mode is a unit's, not the module's; the dry is not delayed to the half-band's 7 samples.
#include "attic_units.hpp"
#include "multimode_filter.hpp"
namespace amalthea {
namespace attic {
namespace {
enum FilterParam { FActive, FPitch, FRes, FMode, FGain, FSpread, FDrive, FTranspose, FLevel, FMix };

struct Cell {
  double ic1 = 0, ic2 = 0, g = -1, k = 1;
  double w[6] = {1, 0, 0, 0, 0, 0};
  MultimodeFilter::Halfband up, down;
  void clear() { *this = Cell{}; }
};

class FilterModule final : public UnitEffect {
public:
  FilterModule() : UnitEffect(AkFilter) {}

private:
  void prepared() override { for (auto &u : cells) for (auto &z : u) z.clear(); }
  void unit(ParamSource &P, int u, bool) override {
    const float note = keyNote(P, P.value(slot(FPitch, u), u) + P.value(slot(FTranspose), u));
    const double hz = std::clamp(440.0 * std::exp2((double(note) - 69) / 12), 16.0, std::min(18000.0, 0.45 * double(sr)));
    targetG[u] = std::tan(3.141592653589793 * hz / (2.0 * double(sr)));
    targetK[u] = 1.0 / std::max(0.5f, P.value(slot(FRes, u), u));
    mode[u] = std::clamp(int(std::lround(P.value(slot(FMode, u), u))), 0, 5);
    const float db = P.value(slot(FDrive), u);
    drive[u] = db > 0.01f ? double(dbToGain(db)) : 1.0;
  }
  void cell(int u, int c, const float *in, float *out, int n) override {
    Cell &z = cells[u][c];
    if (z.g < 0) { z.g = targetG[u]; z.k = targetK[u]; for (int m = 0; m < 6; ++m) z.w[m] = m == mode[u] ? 1 : 0; }
    constexpr double smooth = 0.0075;   // (the insert's: 3 ms at 44.1 kHz)
    const double gain = drive[u], driveScale = gain > 1.00001 ? 1 / std::tanh(gain) : 1;
    for (int i = 0; i < n; ++i) {
      z.g += (targetG[u] - z.g) * smooth; z.k += (targetK[u] - z.k) * smooth;
      for (int m = 0; m < 6; ++m) z.w[m] += ((m == mode[u] ? 1. : 0.) - z.w[m]) * smooth;
      const double a1 = 1 / (1 + z.g * (z.g + z.k));
      double iw, bw, lw;
      MultimodeFilter::outputWeights(z.w, z.k, iw, bw, lw);
      double wet = 0;
      for (int sub = 0; sub < 2; ++sub) {
        double x = z.up.tick(sub ? 0 : double(in[i]) * 2);
        if (gain > 1.00001) x = std::tanh(x * gain) * driveScale;
        const double v3 = x - z.ic2, v1 = a1 * (z.ic1 + z.g * v3), v2 = z.ic2 + z.g * v1;
        z.ic1 = 2 * v1 - z.ic1; z.ic2 = 2 * v2 - z.ic2;
        const double f = z.down.tick(iw * x + bw * v1 + lw * v2);
        if (sub == 0) wet = f;
      }
      if (!std::isfinite(wet)) { z.clear(); wet = 0; }
      out[i] = float(std::clamp(wet, -8., 8.));
    }
    if (std::fabs(z.ic1) < 1e-20) z.ic1 = 0;
    if (std::fabs(z.ic2) < 1e-20) z.ic2 = 0;
  }
  void clearUnit(int u) override { for (auto &z : cells[u]) z.clear(); }
  Cell cells[EffectUnits][MaxChannels];
  double targetG[EffectUnits] = {}, targetK[EffectUnits] = {}, drive[EffectUnits] = {};
  int mode[EffectUnits] = {};
};
} // namespace
std::unique_ptr<Module> makeFilter() { return std::make_unique<FilterModule>(); }
} // namespace attic
} // namespace amalthea
