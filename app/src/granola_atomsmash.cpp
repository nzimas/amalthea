// ATOMSMASH on a GRANOLA track (granola.hpp, atomsmash.hpp): its panels and cells, its makes, its recipes.
#include "granola.hpp"
#include <algorithm>
#include <cmath>
namespace amalthea {

const char *granolaAtomPanelName(int panel) {
  static const char *n[GranolaAtomPanels] = {"SEQUENCE", "SOUND", "GLITCH", "MAKE"};
  return n[std::clamp(panel, 0, GranolaAtomPanels - 1)];
}
int granolaAtomCells(int panel, int *list) {
  static const int seq[] = {AvBeats, AvSteps, AvPulses, AvShift, AvPlay, AvOver, AvOverPulses, AvOverShift, AvAutoshift, AvLevel};
  static const int sound[] = {AvSource, AvType, AvFreq, AvRange, AvFreqMod, GranolaAtomEnv + 0, GranolaAtomEnv + 1, AvPhaser, AvChorus, AvPan};
  static const int glitch[] = {AvGlitch, GranolaAtomEnv + 2, AvComb, GranolaAtomEnv + 3, AvFilter, GranolaAtomEnv + 4, AvFilterRange, AvResonance};
  static const int make[] = {GranolaAtomOption + AoRate, GranolaAtomOption + AoLength, GranolaAtomOption + AoCount,
                             GranolaAtomOption + AoPitch, GranolaAtomOption + AoTone, GranolaAtomOption + AoEffects};
  const int *l = seq;int n = 10;
  switch (panel) {
  case ApnSound: l = sound; break;
  case ApnGlitch: l = glitch; n = 8; break;
  case ApnMake: l = make; n = 6; break;
  default: break;
  }
  std::copy(l, l + n, list);
  return n;
}
const char *granolaAtomCellName(int cell) {
  if (cell >= GranolaAtomOption) return atomOptionName(cell - GranolaAtomOption);
  if (cell >= GranolaAtomEnv) { static const char *n[AtomEnvelopes] = {"GATE", "PITCH", "GLITCH ENV", "COMB ENV", "FILTER ENV"}; return n[std::clamp(cell - GranolaAtomEnv, 0, AtomEnvelopes - 1)]; }
  if (cell == AvFilterRange) return "F RANGE";
  return atomValueName(cell);
}
std::string granolaAtomCellText(const AtomPatch &p, int cell) {
  if (cell >= GranolaAtomOption) return atomOptionText(cell - GranolaAtomOption, p.option[size_t(std::clamp(cell - GranolaAtomOption, 0, AtomOptions - 1))]);
  if (cell >= GranolaAtomEnv) { const int e = std::clamp(cell - GranolaAtomEnv, 0, AtomEnvelopes - 1); return atomValueText(p, AvGateShape + 2 * e) + " " + atomValueText(p, AvGateAt + 2 * e); }
  return atomValueText(p, cell);
}
float granolaAtomCellBar(const AtomPatch &p, int cell) {
  if (cell >= GranolaAtomOption) return p.option[size_t(std::clamp(cell - GranolaAtomOption, 0, AtomOptions - 1))] / 2.f;
  if (cell >= GranolaAtomEnv) return atomBar(p, AvGateAt + 2 * std::clamp(cell - GranolaAtomEnv, 0, AtomEnvelopes - 1));
  return atomBar(p, cell);
}
void granolaAtomStep(AtomPatch &p, int cell, int dir) {
  if (cell >= GranolaAtomOption) { auto &o = p.option[size_t(std::clamp(cell - GranolaAtomOption, 0, AtomOptions - 1))]; o = uint8_t(std::clamp(int(o) + dir, 0, 2)); return; }
  if (cell >= GranolaAtomEnv) { atomStep(p, AvGateAt + 2 * std::clamp(cell - GranolaAtomEnv, 0, AtomEnvelopes - 1), dir); return; }
  atomStep(p, cell, dir);
}
bool granolaAtomShape(AtomPatch &p, int cell, int dir) {
  if (cell < GranolaAtomEnv || cell >= GranolaAtomOption) return false;
  auto &s = p.v[size_t(AvGateShape + 2 * std::clamp(cell - GranolaAtomEnv, 0, AtomEnvelopes - 1))];
  s = uint8_t((int(s) + dir + AtomShapes) % AtomShapes);
  return true;
}
int granolaAtomDestOfCell(int cell) {
  switch (cell) {
  case AvFreq: return GdPosition;
  case AvFreqMod: return GdPosition + 1;
  case AvLevel: return GdPosition + 7;
  case AvPan: return GdPosition + 8;
  default: return cell >= GranolaAtomEnv && cell < GranolaAtomEnv + AtomEnvelopes ? GdPosition + 2 + (cell - GranolaAtomEnv) : -1;
  }
}
int granolaAtomTempo(const GranolaState &g) { return std::clamp(g.hostTempo > 0 ? g.hostTempo : g.tempo, GranolaTempoMin, GranolaTempoMax); }
std::string granolaAtomName(const GranolaTrackState &t) { return t.atm.recipe >= 0 ? atomRecipeName(t.atm.recipe) : "ATOMSMASH"; }

void granolaAtomMake(GranolaTrackState &t, const GranolaState &g, int what, int mode, uint32_t seed) {
  if (!t.atmSeed) {   // a patch never made: GlitchScaper's new generator (centred, at its middle level)
    t.atm = AtomPatch{};
    t.atm.v[AvLevel] = t.atm.v[AvPan] = t.atm.v[AvShift] = t.atm.v[AvOverShift] = 64;
  }
  const AtomPatch *others[GranolaTracks];int count = 0;
  for (const auto &o : g.track) if (&o != &t && o.atom && o.atmSeed) others[count++] = &o.atm;
  if (what & 1) atomMakeSequence(t.atm, mode, seed, others, count);
  if (what & 2) {
    atomMakeTone(t.atm, mode, seed ^ 0x68e31da4u, granolaAtomTempo(g));
    t.delay = atomDelaySend(t.atm);
    if (mode != AmMinimal) t.reverb = atomReverbSend(t.atm);
  }
  t.atmSeed = seed ? seed : 1;
  t.name = granolaAtomName(t);
}
void granolaAtomRecipe(GranolaTrackState &t, int recipe) {
  atomRecipe(t.atm, (recipe % atomRecipes() + atomRecipes()) % atomRecipes());
  t.atmSeed = t.atmSeed ? t.atmSeed : 1;
  t.delay = atomDelaySend(t.atm); t.reverb = atomReverbSend(t.atm);
  t.name = granolaAtomName(t);
}
void granolaAtomDraw(GranolaTrackState &t, int family, uint32_t seed) {
  atomDraw(t.atm, family, seed, .06f);   // (a little moved: always one of the recipes, as it plays)
  t.atmSeed = seed ? seed : 1;
  t.delay = atomDelaySend(t.atm); t.reverb = atomReverbSend(t.atm);
  t.name = granolaAtomName(t);
}
void granolaAtomPart(GranolaTrackState &t, int parts, uint32_t seed) {
  atomDrawPart(t.atm, parts, seed);
  t.name = granolaAtomName(t);
}
} // namespace amalthea
