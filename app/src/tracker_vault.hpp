#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// FIZMO, JD-990, ACXEL, GENDYN and STEAMPIPE as TRACKER instruments (docs/FIZMO.md, "TRACKER"). What VAULT plays is a whole machine: a running program, its memory and its
// effects. An instrument of the TRACKER's is a few bytes copied with every edit. So the machines are kept here, made and thrown away on a
// thread of their own, never the callback's: two tracks' at once, of any, and a third for a note auditioned, or for a new sound while the old one
// still plays. A track without a machine is silent; one whose new sound is not ready yet plays the old one.
#include "core.hpp"
#include <memory>
namespace amalthea {
constexpr int TrackerVaultTracks = 2;
int trackerVaultMachine(int engine);                    // VAULT's machine behind an instrument's engine (-1: none)
int trackerVaultRecipe(int machine, uint32_t seed);     // the recipe a patch's seed stands for, for good
int trackerVaultInUse(const Project &, int track = -1);  // how many tracks play one of them (`track`: not counting this one)
class TrackerVault {
 public:
  TrackerVault(); ~TrackerVault();
  TrackerVault(const TrackerVault &) = delete; TrackerVault &operator=(const TrackerVault &) = delete;
  // The producer: which tracks need a machine, and which sound (from the project; audition: a track heard while editing)
  void want(const Project &, int auditionTrack, const Step *audition);
  bool wait(int milliseconds);                          // tests: until all that is wanted is ready
  // The callback, before any voice of the block: `bpm` is what a sound that keeps time goes by
  void block(float bpm);
  // Before a voice's note goes on: which track it is, whether it adds to a chord, whether it may wait for its machine to be made
  void bind(void *voice, int track, bool chord, bool audition);
  struct Impl; std::unique_ptr<Impl> impl;              // (the voices' own)
};
} // namespace amalthea
