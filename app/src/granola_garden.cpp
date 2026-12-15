// GARDEN on a GRANOLA track (granola.hpp, garden.hpp): its panels and cells, its input, its draws.
#include "granola.hpp"
#include <algorithm>
namespace amalthea {

const char *granolaGardenPanelName(int panel) {
  static const char *n[GardenPanels] = {"HAND 1", "HAND 2", "STRINGS", "LEFT", "MIDDLE", "RIGHT", "ROUTING"};
  return n[std::clamp(panel, 0, GardenPanels - 1)];
}
int granolaGardenCells(int panel, int *list) {
  int n = 0;
  switch (panel) {
  case GpHand1: case GpHand2: for (int k = 0; k < GardenHandValues; ++k) list[n++] = gardenHand(panel, k); break;
  case GpStrings: for (int v = GvTuning; v < GvEffect; ++v) list[n++] = v; break;
  case GpLeft: case GpMiddle: case GpRight: for (int k = 0; k < GardenEffectValues; ++k) list[n++] = gardenEffect(panel - GpLeft, k); break;
  default: for (int v = GvRoute; v < GardenValues; ++v) list[n++] = v; break;
  }
  return n;
}
int granolaGardenDestOfValue(int value) { const int m = gardenMacroOf(value);return m < 0 ? -1 : GdPosition + m; }
bool granolaGardenFed(const GranolaTrackState &t) { return t.gdnIn != TinOff; }
std::string granolaGardenName(const GranolaTrackState &t) { return gardenRecipeName(t.gdn.recipe); }

void granolaGardenDraw(GranolaTrackState &t, int family, uint32_t seed) {
  gardenDraw(t.gdn, family, seed, GardenMove);
  t.gdnSeed = seed ? seed : 1;
  t.name = granolaGardenName(t);
}
void granolaGardenPart(GranolaTrackState &t, int panel, uint32_t seed) {
  gardenDrawPart(t.gdn, panel, seed);
  t.name = granolaGardenName(t);
}
} // namespace amalthea
