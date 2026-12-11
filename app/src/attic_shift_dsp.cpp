// SPDX-License-Identifier: GPL-3.0-or-later
// SHIFT (docs/SHIFT.md): the platform's FREQ SHIFTER and RING MOD merged into one ATTIC module. A unit is a
// single-sideband modulator: Signalsmith's Hilbert IIR (hilbert_iir.hpp, FREQ SHIFTER's) makes the analytic signal,
// a complex oscillator at the unit's HZ turns it.
//   a unit (up to eight)  HZ (0.1 .. 2000 Hz, every unit its own: shifted partials stop being harmonic), SIDE: +1 the
//                         upper sideband (shifted up), -1 the lower (down), 0 both at once, which is a ring
//                         modulator with a sine carrier and no carrier heard (x cos); in between, the two sidebands in
//                         that balance. GAIN, SPREAD.
//   DIODE                 RING MOD's diode ring (Parker's model, as Surge's Ring Modulator has it: four diode
//                         branches, off below the bias, quadratic up to the linear region, linear above) in place of
//                         the clean product, for the part of a unit that is ring modulation (1 - |SIDE|).
//   FEEDBACK, TIME        FREQ SHIFTER's feedback: what the module makes on a channel goes back into it after TIME
//                         (2 ms .. 0.5 s), softly bounded, its gain limited so a loop falls 60 dB in about 10 s:
//                         each pass shifted again, the barber-pole spirals.
//   the module            LEVEL on the wet, then MIX.
// Changed: FREQ SHIFTER's REFLECT modes, tempo sweeps and stereo offset are ATTIC's modulators' work here (wire one
// to HZ); RING MOD's 32 carrier shapes, unison and oversampling are left out (a sine carrier, as the shifter's).
#include "attic_units.hpp"
#include "native/hilbert_iir.hpp"
#include <vector>
namespace amalthea {
namespace attic {
namespace {
enum ShiftParam { SActive, SHz, SSide, SGain, SSpread, SDiode, SFeedback, STime, SLevel, SMix };
constexpr double TwoPi = 6.283185307179586;

// RING MOD's diode (Parker, DAFx-11): off below the forward bias, quadratic to the linear region, then linear.
inline float diode(float x) {
  constexpr float vb = 0.2f, vl = 0.4f, h = 1.f;
  if (x <= vb) return 0;
  if (x <= vl) return h * (x - vb) * (x - vb) / (2 * (vl - vb));
  return h * (x - vl) + h * (vl - vb) / 2;
}
inline float diodeRing(float v, float c) {   // input v, carrier c: four branches
  const float a = 0.5f * v + c, b = c - 0.5f * v;
  return diode(a) + diode(-a) - diode(b) - diode(-b);
}

struct Cell {
  HilbertIir hilbert;
  double phase = 0;
  void clear() { hilbert.clear(); phase = 0; }
};

class ShiftModule final : public UnitEffect {
public:
  ShiftModule() : UnitEffect(AkShift) {}

private:
  void prepared() override {
    for (auto &u : cells) for (auto &z : u) { z.hilbert = HilbertIir(double(sr)); z.clear(); }
    lineLength = int(0.5 * double(sr)) + 2 * Block;
    for (auto &l : line) l.assign(size_t(lineLength), 0.f);
    write = 0;
  }
  void begin(ParamSource &P, int n) override {
    // FEEDBACK: the module's wet from TIME ago, back into every channel's input (each unit its copy: the first's)
    const float fb = P.value(slot(SFeedback), 0), time = std::clamp(P.value(slot(STime), 0), 0.002f, 0.5f);
    const int D = std::clamp(int(time * sr), Block, lineLength - Block);
    // (as FREQ SHIFTER: at most 0.9 a pass, and the loop down 60 dB in about 10 s)
    gainFb = std::min(0.9f * fb, float(std::pow(0.001, double(D) / double(sr) / 10)));
    for (int c = 0; c < C; ++c) {
      const auto &l = line[size_t(c)];
      const float share = 1.f / std::sqrt(float(std::max(1, owners[c])));
      for (int k = 0; k < n; ++k) {
        const float back = gainFb > 0 ? gainFb * std::tanh(l[size_t((write - D + k + lineLength) % lineLength)]) * share : 0.f;
        in[c][k] = dry[c][k] + back;
      }
    }
  }
  const float *input(int c) override { return in[c]; }
  void unit(ParamSource &P, int u, bool) override {
    hz[u] = std::clamp(P.value(slot(SHz, u), u), 0.f, 0.45f * sr);
    side[u] = std::clamp(P.value(slot(SSide, u), u), -1.f, 1.f);
    diodeAmt[u] = std::clamp(P.value(slot(SDiode), u), 0.f, 1.f);
  }
  void cell(int u, int c, const float *x, float *out, int n) override {
    Cell &z = cells[u][c];
    const double step = double(hz[u]) / double(sr);
    const float s = side[u], gu = 0.5f * (1 + s), gd = 0.5f * (1 - s), ring = diodeAmt[u] * (1 - std::fabs(s));
    // the carrier: a rotor, exact again at every block's edge
    float cr = float(std::cos(TwoPi * z.phase)), ci = float(std::sin(TwoPi * z.phase));
    const float dr = float(std::cos(TwoPi * step)), di = float(std::sin(TwoPi * step));
    for (int k = 0; k < n; ++k) {
      float yr, yi;
      z.hilbert.process(x[k], 0, yr, yi);
      const float up = yr * cr - yi * ci, down = yr * cr + yi * ci;
      float v = gu * up + gd * down;
      if (ring > 0) v += ring * (0.7f * diodeRing(yr, cr) - yr * cr);   // (0.7: the diode ring near the clean level)
      out[k] = v;
      const float nr = cr * dr - ci * di, ni = cr * di + ci * dr;
      cr = nr; ci = ni;
    }
    z.phase += step * n;
    z.phase -= std::floor(z.phase);
  }
  void end(float (*wet)[Block], int n) override {
    for (int c = 0; c < C; ++c) {
      auto &l = line[size_t(c)];
      for (int k = 0; k < n; ++k) { const float v = wet[c][k]; l[size_t((write + k) % lineLength)] = std::isfinite(v) ? v : 0.f; }
    }
    write = (write + n) % lineLength;
  }
  void clearUnit(int u) override { for (auto &z : cells[u]) z.clear(); }
  Cell cells[EffectUnits][MaxChannels];
  float hz[EffectUnits] = {}, side[EffectUnits] = {}, diodeAmt[EffectUnits] = {};
  float in[MaxChannels][Block] = {};
  std::vector<float> line[MaxChannels];
  int lineLength = 0, write = 0;
  float gainFb = 0;
};
} // namespace
std::unique_ptr<Module> makeShift() { return std::make_unique<ShiftModule>(); }
} // namespace attic
} // namespace amalthea
