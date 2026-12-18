#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// UNIVERSE: one module as the engine runs it (universe_dsp.cpp). Blocks of 32 frames; an output holds either 32 samples
// or one value (ramped to samples where a module wants them); a gate or trigger is one value high. Everything a module
// needs is allocated when it is made, off the audio thread.
#include "universe.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <memory>
#include <vector>
namespace amalthea {
struct AtticSample;
namespace uni {
constexpr int N = 32;
constexpr float Sr = 44100.f, Cr = Sr / float(N), Pi = 3.14159265358979f, TwoPi = 6.28318530717959f;

inline float clampf(float x, float a, float b) { return x < a ? a : x > b ? b : x; }
inline float tanhish(float x) { x = clampf(x, -3.f, 3.f); return x * (27.f + x * x) / (27.f + 9.f * x * x); }
inline float frac(float x) { return x - std::floor(x); }
inline float wrap(float x) { const float y = x - float(int(x)); return y < 0 ? y + 1.f : y; }   // (into 0 .. 1)
inline float sinp(float t) {   // a phase 0 .. 1
  const float x = 1.f - 2.f * t, y = 4.f * x * (1.f - std::fabs(x));
  return y * (.775f + .225f * std::fabs(y));
}
inline float sinw(float t) { return sinp(wrap(t)); }
inline float blep(float t, float dt) {
  if (t < dt) { t /= dt; return t + t - t * t - 1.f; }
  if (t > 1.f - dt) { t = (t - 1.f) / dt; return t * t + t + t + 1.f; }
  return 0;
}
inline float coef(float seconds) { return seconds <= 0 ? 1.f : 1.f - std::exp(-1.f / (seconds * Sr)); }        // a sample
inline float coefBlock(float seconds) { return seconds <= 0 ? 1.f : 1.f - std::exp(-1.f / (seconds * Cr)); }    // a block
inline float lpCoef(float hz) { return 1.f - std::exp(-TwoPi * clampf(hz, 1.f, 20000.f) / Sr); }

struct Rng {
  uint32_t s = 1;
  uint32_t next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
  float bi() { return float(int32_t(next())) * (1.f / 2147483648.f); }
  float uni() { return float(next() >> 8) * (1.f / 16777216.f); }
  int below(int n) { return n > 0 ? int(next() >> 4) % n : 0; }
};
struct Svf {   // topology preserving: low, band, high from one input
  float ic1 = 0, ic2 = 0, k = 1, a1 = 1, a2 = 0, a3 = 0;
  void set(float hz, float q) { const float g = std::tan(Pi * clampf(hz, 8.f, Sr * .45f) / Sr); k = 1.f / std::max(.4f, q); a1 = 1.f / (1.f + g * (g + k)); a2 = g * a1; a3 = g * a2; }
  void run(float x, float &lp, float &bp, float &hp) { const float v3 = x - ic2, v1 = a1 * ic1 + a2 * v3, v2 = ic2 + a2 * ic1 + a3 * v3; ic1 = 2 * v1 - ic1; ic2 = 2 * v2 - ic2; lp = v2; bp = v1; hp = x - k * v1 - v2; }
  float band(float x) { float l, b, h; run(x, l, b, h); return b * k; }   // (its peak 1)
};
// Up to M band-pass filters at once on one input (the compiler runs them four at a time).
template <int M> struct Bands {
  alignas(16) float a1[M]{}, a2[M]{}, a3[M]{}, k[M]{}, s1[M]{}, s2[M]{};
  void set(int i, float hz, float q) { const float g = std::tan(Pi * clampf(hz, 8.f, Sr * .45f) / Sr); k[i] = 1.f / std::max(.4f, q); a1[i] = 1.f / (1.f + g * (g + k[i])); a2[i] = g * a1[i]; a3[i] = g * a2[i]; }
  void run(float x, float *out) {
    for (int i = 0; i < M; ++i) { const float v3 = x - s2[i], v1 = a1[i] * s1[i] + a2[i] * v3, v2 = s2[i] + a2[i] * s1[i] + a3[i] * v3; s1[i] = 2 * v1 - s1[i]; s2[i] = 2 * v2 - s2[i]; out[i] = v1 * k[i]; }
  }
  void runEach(const float *x, float *out) {
    for (int i = 0; i < M; ++i) { const float v3 = x[i] - s2[i], v1 = a1[i] * s1[i] + a2[i] * v3, v2 = s2[i] + a2[i] * s1[i] + a3[i] * v3; s1[i] = 2 * v1 - s1[i]; s2[i] = 2 * v2 - s2[i]; out[i] = v1 * k[i]; }
  }
};
struct Line {   // a delay line, its size a power of two
  std::vector<float> b; int mask = 0, w = 0;
  void make(float seconds) { int n = 64; while (n < int(seconds * Sr) + 8) n *= 2; b.assign(size_t(n), 0.f); mask = n - 1; w = 0; }
  void push(float x) { b[size_t(w)] = x; w = (w + 1) & mask; }
  float at(int d) const { return b[size_t((w - d) & mask)]; }      // the sample pushed d pushes ago (1: the last)
  float tap(float d) const { const int i = int(d); const float f = d - float(i), a = at(i), c = at(i + 1); return a + (c - a) * f; }
};

// What the whole machine shares.
struct Host {
  bool running = false, started = false;   // PLAY; its first block
  float run = 0, runTo = 0;                // the sources' gain over the block: PLAY, STOP
  int root = 0; uint16_t mask = 0xfff;     // the key pitches stand in
  float bpm = 0;                           // PARLIAMENT's tempo (0: each CLOCK its own)
  int shift = 0;                           // EVOLVE's transposition, semitones
};
struct Sig { alignas(16) float a[N]{}; float v = 0, was = 0; bool audio = false; };
struct Plug { const Sig *s = nullptr; float depth = 1; };

struct Mod {
  const UniKindDef *d = nullptr; const Host *h = nullptr;
  int kind = 0; uint32_t uid = 0; Rng r;
  std::array<float, UniParams> aim{}, base{}, norm{}, val{};      // the knob as set, gliding there, with its cables, its value
  std::array<float, UniParams> off{}, offAim{}, offRate{};        // EVOLVE's hand on it
  std::array<float, UniParams> seen{};
  std::array<float, UniParams> tune{};                            // a pitch, gliding between notes (octaves)
  float presence = 1, presenceAim = 1, presenceRate = .01f;       // EVOLVE: a source leaving or coming back
  std::array<std::array<Plug, 6>, UniIns> in{}; std::array<uint8_t, UniIns> ins{};
  std::array<std::array<Plug, 4>, UniParams> knobIn{}; std::array<uint8_t, UniParams> knobIns{};
  std::array<Sig, UniOuts> out{}; uint8_t used = 0;               // outputs with a cable
  std::array<bool, UniIns> high{}, edge{};
  uint8_t step = 0; uint32_t pattern = 0; float lamp = 0;
  float shade = 1;                                                // FORM: the level of the whole, after the leveller
  bool resonates = false;                                         // goes on ringing when PLAY stops
  virtual ~Mod() = default;
  virtual void run() = 0;

  bool has(int k) const { return ins[size_t(k)] > 0; }
  bool wants(int k) const { return used >> k & 1; }
  float V(int k) const { return val[size_t(k)]; }
  float cv(int k) const { float s = 0; for (int i = 0; i < ins[size_t(k)]; ++i) s += in[size_t(k)][size_t(i)].s->v * in[size_t(k)][size_t(i)].depth; return s; }
  // an input as samples: null when nothing is plugged in
  const float *au(int k, float *buf) const {
    const int n = ins[size_t(k)]; if (!n) return nullptr;
    const auto &q = in[size_t(k)]; if (n == 1 && q[0].s->audio && q[0].depth == 1.f) return q[0].s->a;
    for (int i = 0; i < n; ++i) {
      const Sig &s = *q[size_t(i)].s; const float g = q[size_t(i)].depth;
      if (s.audio) { if (i) for (int f = 0; f < N; ++f) buf[f] += s.a[f] * g; else for (int f = 0; f < N; ++f) buf[f] = s.a[f] * g; }
      else { const float a = s.was * g, st = (s.v - s.was) * g / float(N); if (i) for (int f = 0; f < N; ++f) buf[f] += a + st * float(f + 1); else for (int f = 0; f < N; ++f) buf[f] = a + st * float(f + 1); }
    }
    return buf;
  }
  float *ao(int k) { out[size_t(k)].audio = true; return out[size_t(k)].a; }
  void co(int k, float v) { auto &s = out[size_t(k)]; s.audio = false; s.was = s.v; s.v = v; }
  void go(int k, bool on) { auto &s = out[size_t(k)]; s.audio = false; s.v = s.was = on ? 1.f : 0.f; }
  // a pitch in Hz: the PITCH knob (in the key), its cables, V/OCT
  float octs(int knob, int jack) const { return V(knob) + (jack >= 0 ? cv(jack) * 5.f : 0.f); }
  static float hzOf(float oct) { return clampf(261.6256f * std::exp2(clampf(oct, -8.f, 6.f)), 1.f, 18000.f); }
};
std::unique_ptr<Mod> makeMod(int kind, uint32_t seed, const std::string &source);
// (the families of modules, each in its file)
std::unique_ptr<Mod> makeSource(int kind, uint32_t seed, const std::string &source);
std::unique_ptr<Mod> makeColour(int kind);
std::unique_ptr<Mod> makeSpace(int kind);
std::unique_ptr<Mod> makeControl(int kind);
std::unique_ptr<Mod> makeMatter(int kind);   // (universe_matter.cpp)
std::unique_ptr<Mod> makePlace(int kind);    // (universe_places.cpp)
std::unique_ptr<Mod> makeMacro();
std::unique_ptr<Mod> makeResonator();
std::unique_ptr<Mod> makeTexture();
std::shared_ptr<const AtticSample> material(const std::string &path, uint32_t seed);   // a recording, or one made here
void glideKnob(Mod &, int p);              // (the engine's, every block before run)
int keyed(const Host &, int semitone);     // the key's note nearest (0: middle C)
} // namespace uni
} // namespace amalthea
