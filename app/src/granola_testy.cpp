// TESTY on a GRANOLA track (granola.hpp, testy.hpp): its inputs, its panels and cells, its draws.
#include "granola.hpp"
#include "core.hpp"
#include "parliament.hpp"
#include <algorithm>
#include <cmath>
namespace amalthea {

const char *granolaTestyPanelName(int panel) {
  static const char *n[GranolaTestyPanels] = {"ARGUMENT", "GENERATOR", "FILTER"};
  return n[std::clamp(panel, 0, GranolaTestyPanels - 1)];
}
int granolaTestyCells(const TestyPatch &p, int panel, int *list) {
  int n = 0;
  auto add = [&](std::initializer_list<int> v) { for (int x : v) list[n++] = x; };
  switch (panel) {
  case TpnArgument: add({TvArgument, TvFunction, TvGainA, TvGainB, TvMix, TvOutput, TvSoftClip, TvOversample}); break;
  case TpnGenerator:   // (SYNC is the LFO's, PHASE a synced LFO's)
    add({TvWave, TvMode, TvFreq});
    if (p.choice(TvMode)) { add({TvSync}); if (p.choice(TvSync)) add({TvPhase}); }
    add({TvFuzzy, TvTrim, TvRoulette});
    break;
  default: add({TvFilterOn, TvFilter, TvCutoff, TvResonance, TvToCutoff, TvToResonance}); break;
  }
  return n;
}
int granolaTestyDestOfValue(int value) {
  for (int m = 0; m < TestyMacros; ++m) if (testyMacroValue(m) == value) return GdPosition + m;
  return -1;
}
std::string granolaTestyName(const GranolaTrackState &t) { return testyRecipeName(t.tst.recipe); }
int granolaTestyInputs(const GranolaTrackState &t) { return t.tstB ? 2 : t.tstA ? 1 : 0; }

// In PARLIAMENT the tracks are seats: only those of GRANOLA's can be heard, and a seat is called by its own number.
static int seatOf(const Editor &e, int track) { return e.hostSeat() >= 0 && e.parliament ? e.parliament->seatOf(PkGranola, track) : track; }
int granolaTestyInputStep(const Editor &e, int track, int input, int dir) {
  for (int i = 0; i < GranolaTestyInputs; ++i) {
    input = (input + dir + GranolaTestyInputs) % GranolaTestyInputs;
    if (input < TinTrack || (input - TinTrack != track && seatOf(e, input - TinTrack) >= 0)) return input;
  }
  return TinOff;
}
std::string granolaTestyInputName(const Editor &e, int input, bool b) {
  if (input == TinSample) return "SAMPLE";
  if (input < TinTrack) return b ? "GENERATOR" : "OFF";
  const int s = seatOf(e, input - TinTrack);
  return (e.hostSeat() >= 0 ? "SEAT " : "TRACK ") + (s < 0 ? std::string("-") : std::to_string(s + 1));
}

// What a recipe sounds at a pitch is brought to the key: an OSC one hears as a note, a filter that rings one.
static void toKey(TestyPatch &p, int root, int scale) {
  const uint16_t mask = scaleMask(scale);
  auto nearest = [&](float hz) {
    const double at = 69 + 12 * std::log2(hz / 440.);double best = std::round(at), gap = 99;
    for (int n = int(at) - 7; n <= int(at) + 8; ++n) if (mask >> (((n - root) % 12 + 12) % 12) & 1 && std::fabs(n - at) < gap) { gap = std::fabs(n - at); best = n; }
    return float(440 * std::exp2((best - 69) / 12));
  };
  if (!p.choice(TvMode) && p.choice(TvWave) != TwHold) { const float hz = testyOscHz(p.v[TvFreq]); if (hz > 20 && hz < 3000) p.v[TvFreq] = testyOscValue(nearest(hz)); }
  if (p.choice(TvFilterOn) && p.v[TvResonance] > .9f && std::fabs(p.v[TvToCutoff] - .5f) < .02f) {
    const float hz = testyCutoffHz(p.v[TvCutoff]);
    if (hz > 40 && hz < 3000) p.v[TvCutoff] = float(std::log(nearest(hz) / 20) / std::log(1000.));
  }
}
void granolaTestyDraw(GranolaTrackState &t, int family, uint32_t seed, int root, int scale) {
  testyDraw(t.tst, family, seed, .04f, granolaTestyInputs(t));   // (a little moved: always one of the recipes, as it plays)
  toKey(t.tst, root, scale);
  t.tstSeed = seed ? seed : 1;
  t.name = granolaTestyName(t);
}
void granolaTestyPart(GranolaTrackState &t, int panel, uint32_t seed, int root, int scale) {
  testyDrawPart(t.tst, panel, seed, granolaTestyInputs(t));
  toKey(t.tst, root, scale);
  t.name = granolaTestyName(t);
}
} // namespace amalthea
