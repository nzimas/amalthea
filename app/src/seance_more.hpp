#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// SEANCE's processes, and the forms and electronic sounds that came with them (docs/SEANCE.md, build 281).
#include "seance.hpp"
#include "seance_electron.hpp"
namespace amalthea {
SeancePlan seanceDrawMore(uint32_t seed, int form, int set);                 // a form from SeanceTableForms on
SeancePlan seanceDrawStudy(uint32_t seed, int form, int set);                // a form from SeanceStudyForms on: its instruments and sections, not yet its engines
std::vector<SeanceEvent> seanceStudyOut(const SeancePlan &, int section, const SeanceSteer &, const std::vector<std::shared_ptr<const SeanceSound>> &, const SeanceEntry &, SeanceOwns *own);
const char *seanceStudyPart(int part);
void seanceRedrawMore(SeancePlan &, int section, uint32_t seed);
std::vector<SeanceEvent> seanceWorkOut(const SeancePlan &, int section, const SeanceSteer &, const std::vector<std::shared_ptr<const SeanceSound>> &, const SeanceEntry &, SeanceOwns *own);   // a process's own events
const std::vector<int> &seanceTemper(seance_make::Dice &);                   // processes that belong together
std::shared_ptr<SeanceOwn> seanceTone(int octave, uint32_t seed);              // 82.4 Hz and octaves of it, held for 26 seconds
constexpr int SeanceMadeSounds = 6;                                          // an electronic set: one long, one shorter, the others struck
}
