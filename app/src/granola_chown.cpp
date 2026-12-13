// CHOWN on a GRANOLA track (granola.hpp, chown.hpp): its panels and cells, its draws, its cursors.
#include "granola.hpp"
#include <algorithm>
#include <cmath>
namespace amalthea {

const char *granolaChownPanelName(int panel) {
  static const char *n[GranolaChownPanels] = {"CH1", "CH2", "GRID", "MOTION", "PLAY", "CHOP", "SYNC", "REVERB", "DYNAMICS"};
  return n[std::clamp(panel, 0, GranolaChownPanels - 1)];
}
int granolaChownCells(const ChownPatch &p, int panel, int *list) {
  int n = 0;
  auto add = [&](std::initializer_list<int> v) { for (int x : v) list[n++] = x; };
  switch (panel) {
  case CpnPad1: add({CvHold1, CvVolume1, CvRate1, CvLength1, CvSpread1, CvIndex1, CvMorph1, CvVoices, CvStep, CvShape}); break;
  case CpnPad2: add({CvHold2, CvVolume2, CvRate2, CvLength2, CvSpread2, CvIndex2, CvMorph2, CvOctaves, CvBase, CvXFade}); break;
  case CpnGrid:   // the grid's kind, its own values, then the mixture's FM ratios
    add({CvGrid});
    switch (int(p.v[CvGrid])) {
    case CgGeometric: add({CvGeoFund, CvGeoRatio}); break;
    case CgHarmonic: add({CvHarmFund, CvHarmInharm, CvHarmNum}); break;
    case CgFibonacci: add({CvFibFund, CvFibFirst}); break;
    case CgScalar: add({CvScalMin, CvScalMax, CvScalNum}); break;
    default: add({CvTempBase}); break;
    }
    add({CvFmWs, CvIntFloat, CvCarMin, CvCarMax, CvModMin, CvModMax});
    break;
  case CpnMotion: add({CvAttack1, CvRelease1, CvAttack2, CvRelease2, CvJitter1, CvJitterDelta1, CvJitterHz1, CvJitter2, CvJitterDelta2, CvJitterHz2}); break;
  case CpnPlay: add({CvYTarget, CvPolyphony, CvDoppler, CvDopSpeed}); break;
  case CpnChop: add({CvChopper, CvChopAmtL, CvChopAmtR, CvChopSpdL, CvChopSpdR, CvOor, CvOorThresh, CvOorHz, CvOorWet}); break;
  case CpnSync: add({CvSync, CvSyncDur, CvSyncOver, CvSyncPitch, CvArp, CvArpLfo, CvArpRange, CvArpDepth}); break;
  case CpnReverb: add({CvReverb, CvRevFb, CvRevCut, CvRevWet}); break;
  default: add({CvDyn, CvDynThresh, CvDynLow, CvDynHigh, CvDynRatio, CvDynAtt, CvDynRel}); break;
  }
  return n;
}
int granolaChownDestOfValue(int value) {
  static const int dest[ChownMacros] = {CvPad1X, CvPad2X, CvPad2Y, CvRate1, CvLength1, CvSpread1, CvIndex1, CvMorph1, CvXFade};
  for (int m = 0; m < ChownMacros; ++m) if (dest[m] == value) return GdPosition + m;
  return -1;
}
bool granolaChownSwept(const ChownPatch &p, int value) {
  for (const auto &l : p.lfo) if (l.value == value) return true;
  return false;
}
std::string granolaChownName(const GranolaTrackState &t) { return t.chw.recipe >= 0 ? chownRecipeName(t.chw.recipe) : "CHOWN"; }

void granolaChownDraw(GranolaTrackState &t, int family, uint32_t seed) {
  chownDraw(t.chw, family, seed, .04f);   // (a little moved: always one of the recipes, as it plays)
  t.chwSeed = seed ? seed : 1;
  t.name = granolaChownName(t);
}
void granolaChownPlace(GranolaTrackState &t, uint32_t seed) {
  chownPlacePads(t.chw, seed);
  t.name = granolaChownName(t);
}
void granolaChownMove(GranolaTrackState &t, int pad, float dx, float dy) {
  auto &v = t.chw.v;
  const int x = pad ? CvPad2X : CvPad1X, y = pad ? CvPad2Y : CvPad1Y;
  v[size_t(x)] = std::clamp(v[size_t(x)] + dx, 0.f, 1.f);
  if (dy != 0) {
    v[size_t(y)] = std::clamp(v[size_t(y)] + dy, 0.f, 1.f);
    if (!pad) chownScrubY(t.chw);   // (Stria's SCRUB Y: only when Y moves)
  }
}
} // namespace amalthea
