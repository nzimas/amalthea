// LYRA on a GRANOLA track (granola.hpp, lyra.hpp): its input, its draws.
#include "granola.hpp"
namespace amalthea {

int granolaLyraDestOfValue(int value) { const int m = lyraMacroOf(value);return m < 0 ? -1 : GdPosition + m; }
bool granolaLyraFed(const GranolaTrackState &t) { return t.lyrIn != TinOff; }
std::string granolaLyraName(const GranolaTrackState &t) { return lyraRecipeName(t.lyr.recipe); }

void granolaLyraDraw(GranolaTrackState &t, int family, uint32_t seed) {
  lyraDraw(t.lyr, family, seed, LyraMove);
  t.lyrSeed = seed ? seed : 1;
  t.name = granolaLyraName(t);
}
void granolaLyraPart(GranolaTrackState &t, int panel, uint32_t seed) {
  lyraDrawPart(t.lyr, panel, seed);
  t.name = granolaLyraName(t);
}
} // namespace amalthea
