#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// SEANCE's written pieces (docs/SEANCE.md): forms whose every note is composed, at its pitch and in its time, for instruments of the packs.
#include "seance.hpp"
namespace amalthea {
SeancePlan seanceDrawWritten(uint32_t seed, int form, int set);                 // a form from SeanceWrittenForms on
bool seanceWrittenSet(int set);                                                // a part of a written piece can be played on it
bool seanceWrittenThere(const SeancePlan &);                                   // every part of it has an instrument it was written for
std::vector<SeancePick> seanceWrittenPicks(const SeancePlan &, int root, int scale);   // the recordings its notes need, each for as long as it is needed (SeancePick::seed: seconds)
std::vector<SeanceEvent> seanceWrittenOut(const SeancePlan &, int section, const SeanceSteer &, const std::vector<std::shared_ptr<const SeanceSound>> &, const SeanceEntry &, SeanceOwns *own);
}
