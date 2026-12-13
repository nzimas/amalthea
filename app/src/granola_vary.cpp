// FUNC + X held on a GRANOLA track (granola.hpp): a variation of what the track plays, inside its recipe.
#include "granola.hpp"
#include "lilliput.h"
#include "weasel.h"
#include "atomsmash.hpp"
#include <algorithm>
#include <cmath>
namespace amalthea {

float granolaVariationAmount(uint32_t seed) {
  uint32_t r = seed ? seed : 1;r ^= r << 13; r ^= r >> 17; r ^= r << 5; r ^= r << 13; r ^= r >> 17; r ^= r << 5;
  const float u = float(r >> 8) / 16777216.f;
  return .1f + .9f * std::pow(u, 1.5f);   // mostly a nudge, sometimes a turn, now and then nearly a new draw
}

float granolaVary(GranolaTrackState &t, uint32_t seed, int tempo) {
  // HOLOS: always sharp (the owner's: a variation of a rack is a real turn); the others: from a nudge to sharp
  const float a = t.holos ? .75f + .25f * granolaVariationAmount(seed ^ 0x2545f491u) : granolaVariationAmount(seed);
  uint32_t s = seed ^ 0x85ebca6bu;if (!s) s = 1;
  if (t.circuits) {   // CIRCUITS: likewise (its inputs and INPUT stay)
    circuitsVary(t.crc, s, a, granolaCircuitsFed(t));
    t.name = granolaCircuitsName(t);
    return a;
  }
  if (t.testy) {   // TESTY: likewise (its inputs stay)
    testyVary(t.tst, s, a, granolaTestyInputs(t));
    t.name = granolaTestyName(t);
    return a;
  }
  if (t.chown) {   // CHOWN: likewise, inside its recipe's family (the pads' HOLD and the levels stay)
    chownVary(t.chw, s, a);
    t.name = granolaChownName(t);
    return a;
  }
  if (t.atom) {   // ATOMSMASH: a draw of its family, the patch moved part of the way towards it
    atomVary(t.atm, s, a);
    t.name = granolaAtomName(t);
    (void)tempo;
    return a;
  }
  if (t.holos) {
    const HolosPatch was = t.hol;
    holosVary(t.hol, s, a);
    if (!holosSameStructure(was, t.hol)) ++t.holBuild;
    ++t.holTrim;
  } else if (t.weasel) {
    wsl_vary(&t.wsl, s, int(std::lround(a * 1000)));
    ++t.wslTrim;
  } else if (t.lilliput) {
    lil_vary(&t.lil, s, int(std::lround(a * 1000)));
    ++t.lilTrim;
  } else if (t.synth) {   // (whatever its MODE plays it: GRAINS, BALLSY, FUGITIVE)
    granolaVarySynth(t.syn, s, a);
    t.name = granolaSynthRecipeName(t.syn);
    ++t.synthSerial;
  } else if (t.mangling()) granolaVaryMangler(t, s, a);
  else granolaVaryCloud(t, s, a);
  return a;
}
} // namespace amalthea
