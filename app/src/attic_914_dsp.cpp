// SPDX-License-Identifier: GPL-3.0-or-later
// 914 (docs/914.md): a fixed filter bank, after Moog's 914 and the plug-ins that follow it. Written from the textbook
// filters (Zavalishin's and Simper's trapezoidal state-variable filter, Butterworth's fourth order); no code of theirs.
//   the bands    fourteen, always in the same places: a low pass at 80 Hz, twelve band passes half an octave apart
//                (125 Hz .. 5.6 kHz), a high pass at 8 kHz, side by side on the same input and summed. Each has its level.
//   a band pass  unity at its centre, BANDWIDTH octaves wide at -3 dB; narrower than half an octave it is brought up by
//                (Q / Q of half an octave)^1/4, so noise through the bank keeps its loudness. TRANSPOSE moves the twelve
//                together (in a key each snaps to it), never the two ends.
//   DRIVE        a soft saturation in each band, before its level: the bands do not intermodulate. At 0 dB, none.
//   channels     band k of A open plays channel c when (k mod C) == (c mod A), as every ATTIC unit; on the others it plays
//                at SPREAD^2. SPREAD up: the whole bank on every channel; down: the bands shared out over the channels.
//                A band filters each channel's own sound, so nothing is folded together.
//   the module   LEVEL on the wet, then MIX (the shared dry / wet law). No feedback, no latency.
#include "attic_internal.hpp"
namespace amalthea {
namespace attic {
namespace {
enum BankParam { BActive, BGain, BTranspose, BWidth, BDrive, BSpread, BLevel, BMix };
constexpr float Pi = 3.14159265358979f;

// tanh(x e) / e by its rational stand-in: the sound as it is while e is near nothing, held under 1 / e as it grows
inline float soft(float x, float e) {
  x = std::clamp(x * e, -3.f, 3.f);
  const float q = x * x;
  return x * (27 + q) / ((27 + 9 * q) * e);
}

// The trapezoidal state-variable filter: steady however fast its frequency moves.
struct Coef {
  float a1 = 0, a2 = 0, a3 = 0, k = 1;
  void set(float g, float damp) { k = damp; a1 = 1 / (1 + g * (g + k)); a2 = g * a1; a3 = g * a2; }
};
struct State {
  float s1 = 0, s2 = 0;
  void run(const Coef &c, float x, float &band, float &low) {
    const float v3 = x - s2;
    band = c.a1 * s1 + c.a2 * v3;
    low = s2 + c.a2 * s1 + c.a3 * v3;
    s1 = 2 * band - s1;
    s2 = 2 * low - s2;
  }
};
struct Cell {
  State a, b;          // (the ends use both, a band pass the first)
  float weight = 0;    // how much of the band this channel hears, as it last was
};
struct Band {
  bool on = false;
  float fade = 0, gain = -1, drive = 1, note = -1, width = -1;   // (gain -1: not yet heard)
  Coef c1, c2;
  float up = 1;        // what a narrow band is brought up by
  Cell cell[MaxChannels];
};

class BankModule final : public Module {
public:
  void prepare(double rate, int channels) override {
    sr = float(rate);
    C = std::clamp(channels, 1, MaxChannels);
    for (auto &b : band) b = Band{};
    for (int u : {0, Atti914Bands - 1}) {   // the ends: two sections each, Butterworth's damping
      const float g = std::tan(Pi * std::min(atti914Hz(u), 0.45f * sr) / sr);
      band[u].c1.set(g, 1.847759f);
      band[u].c2.set(g, 0.765367f);
    }
    mixPrev = levelPrev = -1;
  }
  void block(ParamSource &P, Bus &io) override {
    const int n = io.n;
    const auto &def = atticKind(Ak914);
    auto slot = [&](int p, int u = 0) { return atticSlot(def, p, u); };
    float dry[MaxChannels][Block], wet[MaxChannels][Block] = {};
    for (int c = 0; c < C; ++c) std::copy(io.ch[c], io.ch[c] + n, dry[c]);
    // the bands open (switched on, or fading out): their ranks place them on the channels
    int list[Atti914Bands], A = 0;
    for (int u = 0; u < Atti914Bands; ++u) {
      Band &b = band[u];
      if (P.on(slot(BActive, u), u) && !b.on) {
        b.on = true; b.gain = -1;
        for (auto &z : b.cell) z = Cell{};
      }
      if (b.on) list[A++] = u;
    }
    const float step = 1.f / float(n);
    for (int r = 0; r < A; ++r) {
      const int u = list[r];
      Band &b = band[u];
      const bool want = P.on(slot(BActive, u), u), end = u == 0 || u == Atti914Bands - 1;
      const float f0 = b.fade, f1 = std::clamp(b.fade + (want ? 1280.f : -1280.f) / sr, 0.f, 1.f);
      b.fade = f1;
      const float gdb = P.value(slot(BGain, u), u), gain = gdb <= -40 + 0.01f ? 0.f : dbToGain(gdb);
      const float drive = dbToGain(std::max(0.f, P.value(slot(BDrive), u)));
      if (!end) {
        // (each band its own copy of the shared values: a polyadic modulator moves every band its own way)
        const float note = keyNote(P, 69 + 12 * std::log2(atti914Hz(u) / 440) + P.value(slot(BTranspose), u));
        const float width = std::clamp(P.value(slot(BWidth), u), 0.01f, 4.f);
        if (note != b.note || width != b.width) {
          b.note = note; b.width = width;
          const float damp = 2 * std::sinh(0.34657359f * width);   // 1 / Q of a band `width` octaves wide
          b.c1.set(std::tan(Pi * std::min(440 * std::exp2((note - 69) / 12), 0.45f * sr) / sr), damp);
          b.up = std::sqrt(std::sqrt(std::max(1.f, 0.348311f / damp)));
        }
      }
      // from the last block's values to this one's: level, fade and drive
      const bool first = b.gain < 0;
      const float d0 = first ? drive : b.drive, d1 = drive;   // (what DRIVE holds down is half given back: its square root)
      const float g0 = (first ? gain : b.gain) * f0 * std::sqrt(d0), g1 = gain * f1 * std::sqrt(d1);
      b.gain = gain; b.drive = drive;
      const bool shaped = d0 > 1.0001f || d1 > 1.0001f;
      const float spread = P.value(slot(BSpread), u), s2 = spread * spread;
      for (int c = 0; c < C; ++c) {
        Cell &z = b.cell[c];
        const float w1 = (r % C) == (c % A) ? 1.f : s2, w0 = first ? w1 : z.weight;
        z.weight = w1;
        if (w0 <= 0 && w1 <= 0) { z.a = z.b = State{}; continue; }
        const float from = g0 * w0, rise = (g1 * w1 - from) * step;
        const float *in = dry[c];
        float *out = wet[c];
        for (int k = 0; k < n; ++k) {
          float bp, lp, y;
          z.a.run(b.c1, in[k], bp, lp);
          if (!end) y = b.c1.k * b.up * bp;
          else {
            y = u == 0 ? lp : in[k] - b.c1.k * bp - lp;
            const float x = y;
            z.b.run(b.c2, x, bp, lp);
            y = u == 0 ? lp : x - b.c2.k * bp - lp;
          }
          const float t = float(k + 1);
          if (shaped) y = soft(y, std::max(1e-4f, d0 + (d1 - d0) * t * step - 1));
          out[k] += y * (from + rise * t);
        }
      }
      if (!want && f1 <= 0) { b.on = false; b.fade = 0; for (auto &z : b.cell) z = Cell{}; }
    }
    // LEVEL on the wet, then MIX
    const float level = P.value(slot(BLevel), 0), l1 = level <= -40 + 0.01f ? 0.f : dbToGain(level);
    const float l0 = levelPrev < 0 ? l1 : levelPrev;
    levelPrev = l1;
    Bus d = io;
    for (int c = 0; c < C; ++c) {
      d.ch[c] = dry[c];
      bool sound = true;
      for (int k = 0; k < n; ++k) {
        sound = sound && std::isfinite(wet[c][k]);
        io.ch[c][k] = sound ? wet[c][k] * (l0 + (l1 - l0) * float(k + 1) * step) : 0.f;
      }
      if (!sound) for (auto &b : band) b.cell[c].a = b.cell[c].b = State{};   // (something broken came in: start clean)
    }
    const float m = P.value(slot(BMix), 0);
    mixDryWet(d, io, mixPrev < 0 ? m : mixPrev, m);
    mixPrev = m;
  }

private:
  float sr = 44100;
  int C = 2;
  Band band[Atti914Bands];
  float mixPrev = -1, levelPrev = -1;
};
} // namespace
std::unique_ptr<Module> make914() { return std::make_unique<BankModule>(); }
} // namespace attic
} // namespace amalthea
