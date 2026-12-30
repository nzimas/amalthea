#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// MORPHINE as TRACKER's eighteenth instrument (docs/DRUMATIC.md, "In TRACKER"). A sound is one of the 72 recipes and a draw of it, both
// from the patch's seed; notes, steps and length are TRACKER's own. One voice a track (three for a CHORD), struck again by each note as PERC's
// kit is, in the storage every voice of TRACKER has: nothing is made by the audio, and any number of tracks may play it.
#include "core.hpp"
namespace amalthea {
int trackerMorphineRecipe(uint32_t seed);                // the recipe a seed stands for, for good, with or without the waves
bool trackerMorphineStruck(uint32_t seed);               // a drum: its notes are hits, not a line (all but the lines of SYNTH and BASS)
bool trackerMorphineInUse(const Project &, int auditionTrack = -1, const Step *audition = nullptr);   // some track plays it
} // namespace amalthea
