#pragma once
// ATTIC's engine internals, shared by the processors (attic_*_dsp.cpp). Atelier runs everything in 64-sample
// control blocks: parameters (and their modulation) are evaluated once a block, the DSP runs per sample within.
#include "attic_engine.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>
namespace amalthea {
namespace attic {

constexpr int Block = 64;
constexpr int MaxChannels = 8;

// What a processor asks for while it renders a block: a parameter's value for one unit (every unit holds its own
// copy of every parameter, global ones too, so a polyadic modulator moves each unit its own way).
struct ParamSource {
  virtual ~ParamSource() = default;
  virtual float value(int slot, int unit) = 0;       // real units, modulation applied
  virtual bool on(int slot, int unit) = 0;           // a bool parameter (> 0.5 after modulation)
  virtual const AtticSample *sample() { return nullptr; }   // PLAY: the processor's sound, if loaded
  // The key (PARLIAMENT's seats): every pitch snapped into it. keyMask bit k: k semitones above keyRoot; 0 = off.
  int keyRoot = 0;
  uint16_t keyMask = 0;
  // The tempo (PARLIAMENT's seats, BPM); 0: none given (CLONE then keeps its own TEMPO).
  float bpm = 0;
};

// A note (MIDI, fractional) snapped to the nearest one in the key (ties go down); unchanged with no key.
inline float keyNote(const ParamSource &P, float note) {
  if (!P.keyMask) return note;
  const int n = int(std::floor(note));
  float best = note, dist = 1e9f;
  for (int s = n - 12; s <= n + 13; ++s) {
    if (!(P.keyMask >> (((s - P.keyRoot) % 12 + 12) % 12) & 1)) continue;
    const float d = std::fabs(float(s) - note);
    if (d < dist - 1e-6f) { dist = d; best = float(s); }   // (ties: the lower)
  }
  return best;
}
// A shift in semitones snapped to the nearest interval of the scale (counted from its root: material in the key,
// moved by one of its own intervals, keeps its root's degrees).
inline float keyShift(const ParamSource &P, float semitones) {
  if (!P.keyMask) return semitones;
  const int n = int(std::floor(semitones));
  float best = semitones, dist = 1e9f;
  for (int s = n - 12; s <= n + 13; ++s) {
    if (!(P.keyMask >> (((s % 12) + 12) % 12) & 1)) continue;
    const float d = std::fabs(float(s) - semitones);
    if (d < dist - 1e-6f) { dist = d; best = float(s); }
  }
  return best;
}
// A speed ratio (sign: direction) snapped as a shift: |r| = 2^(semitones / 12).
inline float keyRatio(const ParamSource &P, float r) {
  if (!P.keyMask || std::fabs(r) < 1e-6f) return r;
  const float st = keyShift(P, 12.f * std::log2(std::fabs(r)));
  return std::copysign(std::exp2(st * (1.f / 12)), r);
}

// A block of audio: C channels of Block samples (n may be shorter at the end of a host buffer).
struct Bus {
  int channels = 2, n = Block;
  float *ch[MaxChannels] = {};
};

class Module {
public:
  virtual ~Module() = default;
  virtual void prepare(double fs, int channels) = 0;
  // In place: io holds the input (the chain so far) and receives the output.
  virtual void block(ParamSource &, Bus &io) = 0;
  // The loaded patch's values changed (a new patch, a snapshot): nothing to do by default.
  virtual void reset() {}
  // Built for this processor (after prepare, before any block; off the audio thread): memory the patch needs.
  virtual void configure(const AtticProcessor &) {}
};
std::unique_ptr<Module> makeGen();
std::unique_ptr<Module> makeComb();
std::unique_ptr<Module> makeGain();
std::unique_ptr<Module> makeTime();
std::unique_ptr<Module> makePlay();
std::unique_ptr<Module> makeBand();
std::unique_ptr<Module> makePitch();
std::unique_ptr<Module> makeHole();
std::unique_ptr<Module> makeClone();
std::unique_ptr<Module> makePhase();
std::unique_ptr<Module> makeSpace();
std::unique_ptr<Module> makeDist();
std::unique_ptr<Module> makeCrush();
std::unique_ptr<Module> makeFilter();
std::unique_ptr<Module> makeShift();
std::unique_ptr<Module> makeFreeze();
std::unique_ptr<Module> makeRings();
std::unique_ptr<Module> makeWarps();
std::unique_ptr<Module> makeXr();
std::unique_ptr<Module> makeMelt();
std::unique_ptr<Module> makeMince();
std::unique_ptr<Module> makeVibra();
std::unique_ptr<Module> make914();
std::unique_ptr<Module> makeGong();
std::unique_ptr<Module> makePlaits();
std::unique_ptr<Module> makeSyncla();
std::unique_ptr<Module> makeGendyn();
// SPACE (tools): its units' random source (the plug-in draws arc4random) and the reverb's rebuilds done in line, as the
// reference emulates the plug-in's worker; for comparisons with ~/tools/sf_re.
void atticSpaceTools(uint32_t (*rand)(void *), void *ctx, bool syncReverb);
void atticCloneSeed(uint64_t);   // (tools: the next CLONE's random state, as a fresh Replicant's)

// Atelier's dB -> gain (2^(dB * log2(10)/20), as it computes it).
inline float dbToGain(float db) { return std::exp2(db * 0.1660964f); }
// tan(pi * fn), the cubic stand-in both Gen state-variable filters use (fn: cycles a sample).
inline float tanApprox(float fn) { return 3.14159265f * fn + 11.583946f * fn * fn * fn; }

// The unit-to-channel rule (spec/gen.md §4): unit k of A rendered units owns channel c when (k mod C) == (c mod A);
// the other channels get spread^2; weights normalised to constant power with two full channels as the reference.
void spreadTargets(int k, int A, int C, float spread, float *t);

// The shared dry/wet crossfade (spec/gen.md §7): m ramps per sample from `from` to `to` over the block;
// s = m^2 (3 - 2m); out = dry (1 - s^2) + wet (1 - (1 - s)^2). wet is overwritten by the result.
void mixDryWet(const Bus &dry, Bus &wet, float from, float to);
} // namespace attic
} // namespace amalthea
