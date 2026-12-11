// SPDX-License-Identifier: GPL-3.0-or-later
// CRUSH (docs/CRUSH.md): sample-rate reduction and bit crushing as an ATTIC module, the platform's two best crushers
// merged (owner's choice, 2026-12-11):
//   CORROSION   our TRACKER / LIFEBLOOD macro (src/track_macros.cpp): the input driven and weighted by sign
//               (ASYMMETRY), held at RATE with JITTER on the hold timing, rounded to BITS; the held steps slewed (SLEW),
//               darkened (TONE). No noise: silence stays silent.
//   BITGLITTER  Airwindows BitGlitter (Chris Johnson, MIT; our recreation src/native/bit_glitter.cpp): a sine-law
//               saturator into two holds, one on the sample at RATE, one on a crude half-way sample at RATE times the
//               golden ratio, each interpolating against zero as the plug-in does and softening its edge, quantised
//               away from zero with the smallest step gated; the two blended and darkened by a one-sample average. Here
//               its holds run at the unit's RATE (with the same JITTER) and its steps follow BITS (B 1.6 times A's, as
//               the plug-in's fixed steps are).
// GLITTER blends the two (0: CORROSION alone, 1: BITGLITTER alone). Both share the drive, the slew, the tone and a DC
// filter (CORROSION's .997 high pass).
//   a unit (up to eight)  one such crusher: its RATE, BITS, JITTER, GAIN and SPREAD.
//   channels              as DIST (and Atelier, gen.md §4): unit k of A sounding plays every channel c with
//                         (k mod C) == (c mod A), each with its own state; more units than channels layer on a channel
//                         (two rates, two depths at once); SPREAD sends a unit to the others (spread^2, power kept).
//   the module            LEVEL on the wet, then MIX.
#include "attic_internal.hpp"
namespace amalthea {
namespace attic {
namespace {
enum CrushParam { CActive, CRate, CBits, CGain, CSpread, CJitter, CDrive, CAsym, CSlew, CTone, CGlitter, CLevel, CMix };
constexpr int Units = 8;
constexpr float Golden = 1.61803398875f;

// BitGlitter's quantiser: away from zero to steps of rez, scaled by (1 - rez), the smallest step gated to silence
inline float derez(float x, float rez) {
  if (x > 0) x = std::ceil(x / rez) * rez;
  else if (x < 0) x = std::floor(x / rez) * rez;
  x *= 1 - rez;
  return std::fabs(x) < rez ? 0.f : x;
}
// BitGlitter's hold: the held value interpolated against zero by where the hold fell (the plug-in's never-updated last
// sample), the edge softened by a half step
inline float glitterHold(float x, float rate, float &position, float &held) {
  position += rate;
  float out = held;
  if (position > 1) {
    position -= 1;
    held = x * (1 - position);
    out = 0.5f * (out + held);
  }
  return out;
}
struct Cell {
  float phase = 1, held = 0;                                    // CORROSION's hold (1: the first sample is taken)
  float posA = 0, heldA = 0, posB = 0, heldB = 0, half = 0, last = 0;   // BITGLITTER's holds, its half-way, its darkening
  float slew = 0, tone = 0, dcX = 0, dcY = 0;
  uint32_t rng = 0x9e3779b9u;
};
struct Unit {
  bool on = false;
  float fade = 0, gain = -1;
  Cell cell[MaxChannels];
};

class CrushModule final : public Module {
public:
  void prepare(double rate, int channels) override {
    sr = float(rate);
    C = std::clamp(channels, 1, MaxChannels);
    for (int i = 0; i < Units; ++i) { unit[i] = Unit{}; seed(i); }
    mixPrev = -1;
  }
  void block(ParamSource &P, Bus &io) override {
    const int n = io.n;
    const auto &def = atticKind(AkCrush);
    auto slot = [&](int p, int u = 0) { return atticSlot(def, p, u); };
    float dry[MaxChannels][Block], wet[MaxChannels][Block] = {};
    for (int c = 0; c < C; ++c) std::copy(io.ch[c], io.ch[c] + n, dry[c]);
    int list[Units], A = 0;
    for (int i = 0; i < Units; ++i) {
      Unit &u = unit[i];
      if (P.on(slot(CActive, i), i) && !u.on) { u.on = true; u.gain = -1; }
      if (u.on) list[A++] = i;
    }
    float y[Block], leak[Block];
    for (int r = 0; r < A; ++r) {
      const int i = list[r];
      Unit &u = unit[i];
      const bool want = P.on(slot(CActive, i), i);
      const float f0 = u.fade, f1 = std::clamp(u.fade + (want ? 1280.f : -1280.f) / sr, 0.f, 1.f);
      u.fade = f1;
      const float inc = std::min(P.value(slot(CRate, i), i) / sr, 1.f);
      const float levels = std::exp2(P.value(slot(CBits, i), i) - 1), rez = 1 / levels;   // (steps a unit of amplitude)
      const float jitter = P.value(slot(CJitter, i), i) * 0.8f;
      const float gdb = P.value(slot(CGain, i), i), gain = gdb <= -40 + 0.01f ? 0.f : dbToGain(gdb);
      const float drive = dbToGain(P.value(slot(CDrive), i)), asym = P.value(slot(CAsym), i) * 0.8f;
      const float slew = std::pow(0.01f, P.value(slot(CSlew), i));
      const float tone = 1 - std::exp(-6.28318530718f * P.value(slot(CTone), i) / sr);
      const float glitter = P.value(slot(CGlitter), i);
      const float spread = P.value(slot(CSpread, i), i);
      const float g0 = u.gain < 0 ? gain : u.gain;
      u.gain = gain;
      bool own[MaxChannels];
      int owned = 0;
      for (int c = 0; c < C; ++c) { own[c] = (r % C) == (c % A); owned += own[c]; }
      const int others = C - owned;
      const float s2 = spread * spread, norm = 1 / std::sqrt(1 + s2 * s2 * float(others) / float(std::max(1, owned)));
      std::fill(leak, leak + n, 0.f);
      for (int c = 0; c < C; ++c) {
        if (!own[c]) continue;
        Cell &z = u.cell[c];
        for (int k = 0; k < n; ++k) {
          const float x = dry[c][k];
          const float v = x * drive * (x < 0 ? 1 - asym : 1 + asym);
          z.rng ^= z.rng << 13; z.rng ^= z.rng >> 17; z.rng ^= z.rng << 5;
          const float j = 1 + jitter * (float(int(z.rng & 65535) - 32768) / 32768.f);
          float out = 0;
          if (glitter < 1) {   // CORROSION: a new step when the hold comes round, rounded to the bits
            if (z.phase >= 1) { z.phase -= std::floor(z.phase); z.held = std::round(std::clamp(v, -2.f, 2.f) * levels) * rez; }
            z.phase += inc * j;
            out = z.held * (1 - glitter);
          }
          if (glitter > 0) {   // BITGLITTER: the sine law, two holds a golden ratio apart, blended and darkened
            float g = std::clamp(v, -1.f, 1.f) * 1.2533141373155f;
            const float ag = std::fabs(g);
            g = ag == 0 ? 0.f : std::sin(g * ag) / ag;
            const float half = 0.5f * (g + z.half);
            z.half = g;
            const float a = derez(glitterHold(g, inc * j, z.posA, z.heldA), rez);
            const float b = derez(glitterHold(half, inc * j * Golden, z.posB, z.heldB), rez * 1.6f);
            const float m = 0.5f * (a + b), dark = 0.5f * (m + z.last);
            z.last = m;
            out += dark * glitter;
          }
          z.slew += slew * (out - z.slew);
          z.tone += tone * (z.slew - z.tone);
          const float h = z.tone - z.dcX + 0.997f * z.dcY;
          z.dcX = z.tone; z.dcY = std::fabs(h) < 1e-15f ? 0.f : h;
          const float t = float(k + 1) / float(n);
          y[k] = z.dcY * (g0 + (gain - g0) * t) * (f0 + (f1 - f0) * t);
        }
        for (int k = 0; k < n; ++k) { wet[c][k] += y[k] * norm; leak[k] += y[k] / float(owned); }
      }
      if (s2 > 0 && others > 0)
        for (int c = 0; c < C; ++c) if (!own[c]) for (int k = 0; k < n; ++k) wet[c][k] += leak[k] * s2 * norm;
      if (!want && f1 <= 0) { u = Unit{}; seed(i); }
    }
    const float level = P.value(slot(CLevel), 0), lg = level <= -40 + 0.01f ? 0.f : dbToGain(level);
    float dryBuf[MaxChannels][Block];
    Bus d = io;
    for (int c = 0; c < C; ++c) {
      std::copy(dry[c], dry[c] + n, dryBuf[c]);
      d.ch[c] = dryBuf[c];
      for (int k = 0; k < n; ++k) io.ch[c][k] = wet[c][k] * lg;
    }
    const float m = P.value(slot(CMix), 0);
    mixDryWet(d, io, mixPrev < 0 ? m : mixPrev, m);
    mixPrev = m;
  }

private:
  void seed(int i) {   // (each unit and channel its own jitter, the same every time it is built)
    for (int c = 0; c < MaxChannels; ++c) unit[i].cell[c].rng = 0x9e3779b9u * uint32_t(i * MaxChannels + c + 1) | 1u;
  }
  float sr = 44100;
  int C = 2;
  Unit unit[Units];
  float mixPrev = -1;
};
} // namespace
std::unique_ptr<Module> makeCrush() { return std::make_unique<CrushModule>(); }
} // namespace attic
} // namespace amalthea
