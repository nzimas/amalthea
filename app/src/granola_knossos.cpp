// GRANOLA's KNOSSOS source: the track's side of it (knossos.hpp has the instrument, docs/KNOSSOS.md describes it).
#include "granola.hpp"
namespace amalthea {
int granolaKnossosDestOfValue(int cell) { const int m = knossosMacroOf(cell);return m < 0 ? -1 : GdPosition + m; }
std::string granolaKnossosName(const GranolaTrackState &t) { return knossosRecipeName(t.kno.recipe); }
void granolaKnossosDraw(GranolaTrackState &t, int family, uint32_t seed) { knossosDraw(t.kno, family, seed, KnossosMove);t.knoSeed = seed ? seed : 1;t.name = granolaKnossosName(t); }
void granolaKnossosPart(GranolaTrackState &t, int panel, uint32_t seed) { knossosDrawPart(t.kno, panel, seed);t.name = granolaKnossosName(t); }
} // namespace amalthea
