#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// FIREFLIES' group at work (docs/FIREFLIES.md): the rhythm's strikes given notes and handed to each pulse's voice. A lane a pulse.
#include "fireflies.hpp"
#include "fireflies_group.hpp"
#include "fireflies_sound.hpp"
#include "habits.hpp"
#include <array>
#include <memory>
#include <vector>
namespace amalthea {
struct FirefliesKey { uint16_t mask = 0xfff; int root = 0; int held = 0; std::array<uint8_t, 8> note{}; };   // held: a chord from outside (MIDI) in place of its own
struct FirefliesPlayed { uint8_t body, note; float velocity; int at; };
class FirefliesEngine {
 public:
  FirefliesEngine();
  void set(const FirefliesPatch &, const FirefliesKey &, bool clock, float bpm);   // (audio thread; copies)
  void start();                                             // PLAY
  void stop();                                              // what sounds rings out
  void quiet();                                             // everything gone
  void scatter(uint32_t seed) { field.scatter(seed); }
  // FREEZE: what was played last goes round and round, every strike as it was. Its sounds, speed, key and levels stay in the hand; a pulse added since plays on by itself.
  void freeze(uint32_t serial);                             // now, or as soon as there is something that comes round
  void freeze(const PulseLoop &);                           // this one
  void thaw();                                              // and on from there
  int frozen() const { return loop.id ? 2 : waits ? 1 : 0; }
  const PulseLoop &kept() const { return loop; }
  // PulseBlock frames: each pulse's lane, level and pan on it. false: all silent
  bool block(float (*l)[PulseBlock], float (*r)[PulseBlock]);
  void view(FirefliesState::View &) const;
  int struck(FirefliesPlayed *out, int room);                  // the last block's strikes, as notes
  double beatsGone() const { return beat; }
  bool running = false;
  const PulseGroup &instrument() const { return group; }
 private:
  int noteOf(int body, bool together, int beside, int up = 0, int tone = -1) const; void think(PulseEvent &); void heard(int note);
  void paced(); void sound(const PulseEvent &, int frame, bool again); void take(); void round(); void seek(); float pulseRate() const;
  void moved(const FirefliesPatch &);                          // a pulse taken out, or put back in, among the others: each keeps its voice, its place and what it is sounding
  FirefliesPatch p; FirefliesKey key; bool clock = false; float bpm = 100; PulseFieldSet set_; PulseField field; std::array<std::unique_ptr<PulseVoice>, FirefliesMost> voice; std::array<bool, FirefliesMost> training{}; PulseGroup group; std::array<PulseChain, FirefliesMost> chain; float pace = -1;   // pace: the speed it is at, on its way to the patch's
  PulseLoop loop; bool waits = false; uint32_t waitSerial = 0; double loopAt = 0, gone = 0; int loopNext = 0; std::array<PulseEvent, PulseHistory> past{}; int pastMany = 0;   // gone: rounds since PLAY
  Habit<7> habit; int growing = -1; std::array<GrowthLine, GrowthAges> motif{}; std::array<uint8_t, FirefliesMost> age{}; std::array<uint16_t, FirefliesMost> place{}; uint32_t dice = 1;   // what the group usually plays next; every pulse's motif, how old it is and where in it it stands
  double beat = 0; uint32_t rounds = 0; double sinceRound = 0; int chord = 0; std::array<bool, FirefliesMost> together{};
  std::array<float, FirefliesMost> gl{}, gr{}, meter{}, flash{}; std::array<uint32_t, FirefliesMost> hits{}; std::array<FirefliesPlayed, 24> played{}; int playedMany = 0; bool fresh = true;
};
float firefliesOut(float);          // the way out: straight up to a half, a strike's peak rounded above it
struct FirefliesHeard { float rms = 0, peak = 0, bright = 0, quietest = 0; double cpu = 0; bool bad = false; float together = 0, apart = 0, strikes = 0; int sines = 0; uint32_t starved = 0; };
// Offline (tests, tools): `turn` may move the patch as it goes (once a block).
FirefliesHeard firefliesRenderOffline(FirefliesPatch, double seconds, std::vector<float> *stereo, int root = 0, int scale = 2, bool clock = false, float bpm = 100, double stopAt = -1, void (*turn)(FirefliesPatch &, double) = nullptr);
} // namespace amalthea
