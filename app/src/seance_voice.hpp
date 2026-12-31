#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// SEANCE's notes and passages of Amalthea's engines (docs/SEANCE.md), from build 287: made as sounds, for the same voices that play the
// recordings. Which recipes of an engine may be used was found out beforehand by listening to each (tools/seance/listen.cpp, seance_voice.inc):
// none is silent, slides, or keeps time. So nothing has to be tried out on the machine itself.
#include "seance.hpp"
#include "seance_electron.hpp"
#include <memory>
#include <string>
#include <vector>
namespace amalthea {
struct GranolaSynth;
namespace seance_make {
enum Kind : int { VkLong = 1, VkStruck = 2, VkLow = 4, VkOdd = 8, VkPitched = 16 };   // LONG: stays as long as it is held, at its pitch. STRUCK: at once there, and soon over. LOW: fit for low notes. ODD: no pitch to speak of. PITCHED: at its pitch, however long
struct VoiceNote { float at = 0, held = 1; int key = 60; float velocity = .8f; };
struct Voice { std::shared_ptr<const GranolaSynth> synth; const char *engine = "", *recipe = ""; int kinds = 0; float stays = 0, cost = 0; explicit operator bool() const { return bool(synth); } };   // stays: seconds until a held note of it is over; cost: of a second of one note, in thousandths of a second on the Mac it was listened to on
bool playsNotes(const SeanceEngine &);                   // a synth that is there
bool hasKind(const SeanceEngine &, int kinds);           // some recipe of any of these
Voice voiceOf(const SeanceEngine &, int kinds);          // by the engine's seed one of its recipes of any of these kinds; none of them: any that has a pitch, or any
Voice voiceMade(const SeanceEngine &, int recipe, uint32_t seed);   // (for listening: whatever it is)
int voiceRecipes(const SeanceEngine &);
std::vector<float> perform(const Voice &, std::vector<VoiceNote>, float seconds);   // stereo, exactly so long
std::shared_ptr<const SeanceSound> voiceNote(const Voice &, int key, float held, float seconds, float velocity);
std::shared_ptr<const SeanceSound> voicePassage(const SeanceEngine &, uint32_t seed, float seconds, const Tuning &);   // left to itself: notes of the piece's pitches as they fall, near one another and far apart; null: nothing came of it
}
const char *seanceWord(const std::string &);             // the same words, kept for good: what a sound is called can be shown after it has gone
} // namespace amalthea
