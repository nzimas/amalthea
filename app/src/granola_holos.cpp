// HOLOS on a GRANOLA track (granola.hpp, holos.hpp): the rack's rows, a knob's text, the draws.
#include "granola.hpp"
#include <algorithm>
namespace amalthea {

int granolaHolosRow(int panel) { return panel >= HuMod1 ? 1 : 0; }
int granolaHolosRowUnits(const HolosPatch &h, int row, int *list) {
  int n = 0;
  if (row == 0) { for (int u = HuSeq; u <= HuOut; ++u) if (h.unit[size_t(u)].kind != HkNone) list[n++] = u; }
  else {
    for (int u = HuMod1; u <= HuMod4; ++u) if (h.unit[size_t(u)].kind != HkNone) list[n++] = u;
    list[n++] = HolosPanelMacros; list[n++] = HolosPanelScope;
  }
  return n;
}
std::string granolaHolosValue(const HolosPatch &h, int unit, int param) {
  if (unit < 0 || unit >= HolosUnits) return "";
  const auto &m = h.unit[size_t(unit)];
  if (holosIsMod(m.kind) && param == HolosTargetParam) return holosTargetText(h, m.v[HolosTargetParam]);
  return holosParamText(m, param, m.v[size_t(std::clamp(param, 0, HolosValues - 1))], h.family == 1);
}
int granolaHolosDestOfParam(const HolosPatch &h, int unit, int param) {
  for (int i = 0; i < HolosMacros; ++i) if (h.macro[size_t(i)].unit == unit && h.macro[size_t(i)].param == param) return GdPosition + i;
  return -1;
}

void granolaHolDraw(GranolaTrackState &t, uint32_t seed, int recipe) {
  holosDraw(t.hol, seed, recipe);
  t.holSeed = seed ? seed : 1;
  ++t.holTrim; ++t.holBuild;
  t.name = holosRecipeName(t.hol.recipe);
  t.reverb = std::clamp(t.hol.space / 1000.f, 0.f, 1.f);   // the recipe's space: GRANOLA's REVERB
}
void granolaHolDrawValues(GranolaTrackState &t, int unit, uint32_t seed) {
  const HolosPatch was = t.hol;
  holosDrawValues(t.hol, unit, seed);
  if (!holosSameStructure(was, t.hol)) ++t.holBuild;   // (a new line for the SEQ)
  ++t.holTrim;
}
void granolaHolSwap(GranolaTrackState &t, int unit, uint32_t seed) {
  holosSwap(t.hol, unit, seed);
  ++t.holTrim; ++t.holBuild;
}
} // namespace amalthea
