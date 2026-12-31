#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// VAULT's machines as ENGINEs of GRANOLA's SYNTH (docs/GRANOLA.md, "VAULT's machines"). A track holds a tone (VaultPatch: a recipe and every control)
// and plays it through VAULT's own engine: its line rendered once for the grains, or live under BALLSY and FUGITIVE. All of it goes by
// VAULT's table of machines: one more on VAULT's shelf is one more ENGINE here.
#include "granola.hpp"
#include "vault_dsp.hpp"
#include <array>
#include <memory>
#include <vector>
namespace amalthea {
struct GranolaSample;
// The machine played live: made off the audio thread, played on it, a block of VaultBlock frames at a time. A host has up to six of
// these: the engine is asked to keep to a few voices, and while all together take more than their share of the time, new notes are refused.
class GranolaVaultVoice {
 public:
  GranolaVaultVoice(const GranolaSynth &, int root, int scale = -1);   // scale: the session's (-1: none), for an engine that tunes by it
  ~GranolaVaultVoice();
  bool note(int delay, int length, int note, int velocity);   // frames from the next block's start
  void block(float *stereo);                                  // VaultBlock frames
  void release();
  void quiet();                                               // it has faded: nothing left to hear when it plays again
  int active() const { return sounding || events; }
  int holds() const { return hold; }                         // frames a note is held at least, to be heard at all
  void tempo(double bpm) { if (engine) engine->beat(-1, float(bpm)); }   // (its rhythms run by themselves, at the tempo)
 private:
  struct Event { int64_t at = 0; int16_t id = 0; int8_t note = -1; float velocity = 0; };   // (note -1: the key comes up)
  void push(const Event &);
  std::shared_ptr<const VaultPatch> tone;   // (its sounds are the engine's to read)
  std::unique_ptr<VaultEngine> engine; std::array<Event, 512> queue{}; int events = 0, next = 0, hold = 0; int64_t clock = 0; bool sounding = false; int share = 0, lift = 0; float left[VaultBlock]{}, right[VaultBlock]{};
};
struct GranolaVaultNote { int start, length, note, velocity; };
// What a tone asks of a line, found by playing it for a moment: how long its notes are held (until it has risen), and how many octaves up
// it is played where it says nothing in its register.
struct GranolaVaultFit { int hold = 1, lift = 0; };
GranolaVaultFit granolaVaultFit(const GranolaSynth &, int root, int scale = -1);
void granolaVaultRender(const GranolaSynth &, int root, const std::vector<GranolaVaultNote> &, float *stereo, int frames, int scale = -1);
int granolaVaultStyle(const GranolaSynth &);     // the kind of line its recipe plays (granola_synth.h's GsyDrone ..), by its family's name
int granolaVaultOctave(const GranolaSynth &);    // its register, octaves from C3, by the phrase VAULT plays it with
} // namespace amalthea
