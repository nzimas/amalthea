// CIRCUITS on a GRANOLA track (granola.hpp, circuits.hpp): its inputs, its panels and cells, its draws.
#include "granola.hpp"
#include <algorithm>
namespace amalthea {

const char *granolaCircuitsPanelName(int panel) {
  static const char *n[GranolaCircuitsPanels] = {"FINGERS", "PRESSURE", "HANDS", "CIRCUIT"};
  return n[std::clamp(panel, 0, GranolaCircuitsPanels - 1)];
}
int granolaCircuitsCells(int panel, int *list) {
  int n = 0;
  switch (panel) {
  case CrnFingers: for (int i = 0; i < CircuitsFingers; ++i) list[n++] = CiFinger + i; break;
  case CrnPressure: for (int i = 0; i < CircuitsFingers; ++i) list[n++] = CiPress + i; break;
  case CrnHands: for (int v : {int(CiMotion), int(CiAmount), int(CiRate), int(CiSync), int(CiSkin), int(CiApart)}) list[n++] = v; break;
  default: for (int v : {int(CiGain1), int(CiGain2), int(CiInput), int(CiVolume1), int(CiVolume2)}) list[n++] = v; break;
  }
  return n;
}
int granolaCircuitsDestOfValue(int value) {
  if (value >= CiPress && value < CiPress + CircuitsFingers) return GdPosition;   // (PRESS moves all six)
  for (int m = 1; m < CircuitsMacros; ++m) if (circuitsMacroValue(m) == value) return GdPosition + m;
  return -1;
}
bool granolaCircuitsFed(const GranolaTrackState &t) { return t.crcA != TinOff || t.crcB != TinOff; }
std::string granolaCircuitsInputName(const Editor &e, int input, bool b) { return input == TinOff ? b ? "AS A" : "OFF" : granolaTestyInputName(e, input, b); }
std::string granolaCircuitsName(const GranolaTrackState &t) { return circuitsRecipeName(t.crc.recipe); }

void granolaCircuitsDraw(GranolaTrackState &t, int family, uint32_t seed) {
  circuitsDraw(t.crc, family, seed, CircuitsMove, granolaCircuitsFed(t));
  t.crcSeed = seed ? seed : 1;
  t.name = granolaCircuitsName(t);
}
void granolaCircuitsPart(GranolaTrackState &t, int panel, uint32_t seed) {
  circuitsDrawPart(t.crc, panel, seed, granolaCircuitsFed(t));
  t.name = granolaCircuitsName(t);
}
} // namespace amalthea
