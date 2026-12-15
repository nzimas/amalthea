// AUDREY on a GRANOLA track (granola.hpp, audrey.hpp): its input, its draws.
#include "granola.hpp"
namespace amalthea {

int granolaAudreyDestOfValue(int value) { const int m = audreyMacroOf(value);return m < 0 ? -1 : GdPosition + m; }
bool granolaAudreyFed(const GranolaTrackState &t) { return t.audIn != TinOff; }
std::string granolaAudreyName(const GranolaTrackState &t) { return audreyRecipeName(t.aud.recipe); }

void granolaAudreyDraw(GranolaTrackState &t, int family, uint32_t seed) {
  audreyDraw(t.aud, family, seed, AudreyMove);
  t.audSeed = seed ? seed : 1;
  t.name = granolaAudreyName(t);
}
void granolaAudreyPart(GranolaTrackState &t, int panel, uint32_t seed) {
  audreyDrawPart(t.aud, panel, seed);
  t.name = granolaAudreyName(t);
}
} // namespace amalthea
