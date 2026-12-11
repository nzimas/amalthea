// SPDX-License-Identifier: GPL-3.0-or-later
// DIST (docs/DIST.md): Biztortion's distortion made an ATTIC module. Biztortion is Gabriel Bizzo's modular
// distortion (https://github.com/killbizz/Biztortion, GPL-3.0); the platform already runs our native port of it
// (third_party/nornios/BiztortionEngine.cpp). Here its filter, waveshaper and slew limiter, with the formulas they
// take from JUCE, are one unit's chain, and the units are fanned and folded over the channels as Atelier's are:
//   a unit (up to eight)  Biztortion's FILTER on a band of its own (low cut and high cut either side of its PITCH,
//                         WIDTH apart, at the module's SLOPE; PEAK at the PITCH, a resonance to drive into), its
//                         DRIVE, the WAVESHAPER (TANH AMP * tanh(x TANH SLOPE) + SINE AMP * sin(x SINE FREQ)), the
//                         SYMMETRY about BIAS, the hard clip; SLEW (Biztortion's slew limiter) when it is on; a 5 Hz
//                         DC filter (Biztortion's, always in: the asymmetric shapes leave an offset the later
//                         modules' loops must not get); its GAIN.
//   channels              unit k of A sounding plays every channel c with (k mod C) == (c mod A) (gen.md §4), each
//                         with its own filter and slew state: one unit in stereo is a stereo Biztortion; two are a
//                         channel each; more than the channels stack on a channel as bands of one multiband
//                         distortion. SPREAD sends what a unit makes to the other channels (spread^2, its power kept).
//   the module            LEVEL on the wet, then MIX (the shared dry / wet law). Nothing to latency, no feedback.
// Changed from Biztortion: no input stage, oscilloscope or meters (ATTIC draws its own); the module mix is ATTIC's; the
// slew limiter has no drive of its own and keeps its state per channel (upstream's two channels share the right's);
// drive and gain ramp across the block. Kept: no oversampling (its aliasing is its sound), the hard clip, the
// symmetry's driven-dry half, the slew limiter's rise and fall the other way round.
#include "attic_internal.hpp"
namespace amalthea {
namespace attic {
namespace {
enum DistParam { DActive, DPitch, DWidth, DDrive, DGain, DSpread, DSineFreq, DTanhAmp, DTanhSlope, DSineAmp, DSymmetry,
                 DBias, DPeak, DPeakQ, DSlope, DTranspose, DSlew, DRise, DFall, DLevel, DMix };
constexpr int Units = 8;
constexpr float Pi = 3.14159265358979f;

// juce::dsp::IIR::Filter: up to second order, a0 divided out, transposed direct form II
struct Biquad {
  float b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0, s1 = 0, s2 = 0;
  void set(float c0, float c1, float c2, float c3, float c4, float c5) {
    const float inv = c3 != 0 ? 1 / c3 : 0;
    b0 = c0 * inv; b1 = c1 * inv; b2 = c2 * inv; a1 = c4 * inv; a2 = c5 * inv;
  }
  float run(float x) {
    const float y = b0 * x + s1;
    s1 = b1 * x - a1 * y + s2;
    s2 = b2 * x - a2 * y;
    return y;
  }
  void snap() { if (!(s1 < -1e-8f || s1 > 1e-8f)) s1 = 0; if (!(s2 < -1e-8f || s2 > 1e-8f)) s2 = 0; }
  void clear() { s1 = s2 = 0; }
};
// IIR::Coefficients: makeLowPass, makeHighPass, makePeakFilter (JUCE 6.1's formulas, as Biztortion uses them)
void lowPass(Biquad &b, float sr, float f, float Q) {
  const float n = 1 / std::tan(Pi * f / sr), n2 = n * n, c1 = 1 / (1 + n / Q + n2);
  b.set(c1, c1 * 2, c1, 1, c1 * 2 * (1 - n2), c1 * (1 - n / Q + n2));
}
void highPass(Biquad &b, float sr, float f, float Q) {
  const float n = std::tan(Pi * f / sr), n2 = n * n, c1 = 1 / (1 + n / Q + n2);
  b.set(c1, c1 * -2, c1, 1, c1 * 2 * (n2 - 1), c1 * (1 - n / Q + n2));
}
void peakFilter(Biquad &b, float sr, float f, float Q, float gain) {
  const float A = std::max(0.f, std::sqrt(gain)), w = 2 * Pi * std::max(f, 2.f) / sr;
  const float alpha = std::sin(w) / (Q * 2), c2 = -2 * std::cos(w);
  b.set(1 + alpha * A, c2, 1 - alpha * A, 1 + alpha / A, c2, 1 - alpha / A);
}
// FilterDesign's high-order Butterworth: the Q of biquad i of an even order
float butterworthQ(int i, int order) { return float(1.0 / (2.0 * std::cos((2.0 * i + 1.0) * 3.141592653589793 / (order * 2.0)))); }
inline float dbGain(float db) { return db > -100 ? std::pow(10.f, db * 0.05f) : 0.f; }

// One unit on one channel: its filters, its slew limiter, its DC filter.
struct Cell {
  Biquad lo[4], hi[4], pk;
  float slew = 0, dcX = 0, dcY = 0;
  void clear() { for (auto &b : lo) b.clear(); for (auto &b : hi) b.clear(); pk.clear(); slew = dcX = dcY = 0; }
};
struct Unit {
  bool on = false;
  float fade = 0, drive = -1, gain = -1;   // (-1: not yet heard: no ramp from nothing)
  Cell cell[MaxChannels];
};

class DistModule final : public Module {
public:
  void prepare(double rate, int channels) override {
    sr = float(rate);
    C = std::clamp(channels, 1, MaxChannels);
    const float n = std::tan(Pi * 5 / sr);   // the first-order high pass at 5 Hz: {1, -1} over {n + 1, n - 1}
    dcB = 1 / (n + 1); dcA = (n - 1) / (n + 1);
    for (auto &u : unit) u = Unit{};
    mixPrev = -1;
  }
  void block(ParamSource &P, Bus &io) override {
    const int n = io.n;
    const auto &def = atticKind(AkDist);
    auto slot = [&](int p, int u = 0) { return atticSlot(def, p, u); };
    float dry[MaxChannels][Block], wet[MaxChannels][Block] = {};
    for (int c = 0; c < C; ++c) std::copy(io.ch[c], io.ch[c] + n, dry[c]);
    // the units sounding (switched on, or fading out): their ranks place them on the channels
    int list[Units], A = 0;
    for (int i = 0; i < Units; ++i) {
      Unit &u = unit[i];
      if (P.on(slot(DActive, i), i) && !u.on) { u.on = true; u.drive = u.gain = -1; }
      if (u.on) list[A++] = i;
    }
    float y[Block], leak[Block];
    for (int r = 0; r < A; ++r) {
      const int i = list[r];
      Unit &u = unit[i];
      const bool want = P.on(slot(DActive, i), i);
      const float f0 = u.fade, f1 = std::clamp(u.fade + (want ? 1280.f : -1280.f) / sr, 0.f, 1.f);
      u.fade = f1;
      // the unit's values this block (each unit its own copy of the global ones: polyadic)
      const float pitch = keyNote(P, P.value(slot(DPitch, i), i) + P.value(slot(DTranspose), i));
      const float width = P.value(slot(DWidth, i), i), q = std::max(0.1f, P.value(slot(DPeakQ), i));
      const float peakDb = P.value(slot(DPeak), i);
      const int stages = std::clamp(int(std::lround(P.value(slot(DSlope), i))), 0, 3) + 1;
      const float gdb = P.value(slot(DGain, i), i);
      const float drive = dbGain(P.value(slot(DDrive, i), i)), gain = gdb <= -40 + 0.01f ? 0.f : dbToGain(gdb);
      const float ta = P.value(slot(DTanhAmp), i) * 0.01f, ts = P.value(slot(DTanhSlope), i);
      const float sa = P.value(slot(DSineAmp), i) * 0.01f, sf = P.value(slot(DSineFreq, i), i);
      const float sym = P.value(slot(DSymmetry), i) * 0.01f, bias = P.value(slot(DBias), i);
      const bool slew = P.on(slot(DSlew), i);
      const float Ts = 1 / sr;
      const float rise = 10000.f * Ts * std::pow(0.1f / 10000.f, P.value(slot(DRise), i) * 0.01f);
      const float fall = 10000.f * Ts * std::pow(0.1f / 10000.f, P.value(slot(DFall), i) * 0.01f);
      const float spread = P.value(slot(DSpread, i), i);
      const float d0 = u.drive < 0 ? drive : u.drive, g0 = u.gain < 0 ? gain : u.gain;
      u.drive = drive; u.gain = gain;
      // the band: its edges either side of the pitch (a cut past the audio's ends is left out)
      const float fc = 8.175799f * std::exp2(pitch / 12), nyq = sr * 0.5f * 0.999f;
      const float lo = std::min(fc * std::exp2(-width / 24), nyq), hi = std::min(fc * std::exp2(width / 24), nyq);
      const bool useLo = lo > 20.f, useHi = hi < std::min(20000.f, nyq), usePk = std::fabs(peakDb) > 0.05f;
      // its channels
      bool own[MaxChannels];
      int owned = 0;
      for (int c = 0; c < C; ++c) { own[c] = (r % C) == (c % A); owned += own[c]; }
      const int others = C - owned;
      const float s2 = spread * spread, norm = 1 / std::sqrt(1 + s2 * s2 * float(others) / float(std::max(1, owned)));
      std::fill(leak, leak + n, 0.f);
      for (int c = 0; c < C; ++c) {
        if (!own[c]) continue;
        Cell &z = u.cell[c];
        for (int s = 0; s < stages; ++s) {
          if (useLo) highPass(z.lo[s], sr, lo, butterworthQ(s, 2 * stages));
          if (useHi) lowPass(z.hi[s], sr, hi, butterworthQ(s, 2 * stages));
        }
        if (usePk) peakFilter(z.pk, sr, std::min(fc, nyq), q, dbGain(peakDb));
        for (int k = 0; k < n; ++k) {
          float x = dry[c][k];
          if (useLo) for (int s = 0; s < stages; ++s) x = z.lo[s].run(x);
          if (usePk) x = z.pk.run(x);
          if (useHi) for (int s = 0; s < stages; ++s) x = z.hi[s].run(x);
          const float t = float(k + 1) / float(n);
          const float d = x * (d0 + (drive - d0) * t);
          float w = 0;   // the waveshaper
          if (ta > 0) w += ta * std::tanh(d * ts);
          if (sa > 0) w += sa * std::sin(d * sf);
          float v;       // the symmetry: one side shaped, the other the driven signal partly through
          if (sym == 0) v = w;
          else if (sym > 0) v = d < -bias ? w : d * sym + w * (1 - sym);
          else v = d >= -bias ? w : d * -sym + w * (1 + sym);
          v = std::clamp(v, -1.f, 1.f);   // the hard clip
          if (slew) {   // (as upstream: a rise is held by FALL, a fall by RISE)
            if (v > z.slew) z.slew = std::min(v, z.slew + fall); else z.slew = std::max(v, z.slew - rise);
            v = z.slew;
          }
          const float h = dcB * (v - z.dcX) - dcA * z.dcY;   // the DC filter
          z.dcX = v; z.dcY = h;
          y[k] = h * (g0 + (gain - g0) * t) * (f0 + (f1 - f0) * t);
        }
        if (useLo) for (int s = 0; s < stages; ++s) z.lo[s].snap();
        if (useHi) for (int s = 0; s < stages; ++s) z.hi[s].snap();
        if (usePk) z.pk.snap();
        if (std::fabs(z.dcY) < 1e-15f) z.dcY = 0;
        for (int k = 0; k < n; ++k) { wet[c][k] += y[k] * norm; leak[k] += y[k] / float(owned); }
      }
      if (s2 > 0 && others > 0)
        for (int c = 0; c < C; ++c) if (!own[c]) for (int k = 0; k < n; ++k) wet[c][k] += leak[k] * s2 * norm;
      if (!want && f1 <= 0) { u.on = false; u.fade = 0; for (auto &z : u.cell) z.clear(); }
    }
    // LEVEL on the wet, then MIX
    const float level = P.value(slot(DLevel), 0), lg = level <= -40 + 0.01f ? 0.f : dbToGain(level);
    float dryBuf[MaxChannels][Block];
    Bus d = io;
    for (int c = 0; c < C; ++c) {
      std::copy(dry[c], dry[c] + n, dryBuf[c]);
      d.ch[c] = dryBuf[c];
      for (int k = 0; k < n; ++k) io.ch[c][k] = wet[c][k] * lg;
    }
    const float m = P.value(slot(DMix), 0);
    mixDryWet(d, io, mixPrev < 0 ? m : mixPrev, m);
    mixPrev = m;
  }

private:
  float sr = 44100, dcB = 1, dcA = 0;
  int C = 2;
  Unit unit[Units];
  float mixPrev = -1;
};
} // namespace
std::unique_ptr<Module> makeDist() { return std::make_unique<DistModule>(); }
} // namespace attic
} // namespace amalthea
