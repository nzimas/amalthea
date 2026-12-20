// SPDX-License-Identifier: GPL-3.0-only
// METALBOX (metalbox.hpp): its recipes and their draws.
#include "metalbox.hpp"
#include "granola_synth.h"
#include <algorithm>
#include <cmath>
namespace amalthea {
namespace {
struct Recipe { const char *name;int style, octave;std::array<int16_t, MetalboxValues> value; };
const Recipe recipes[] = {
#include "metalbox_recipes.inc"
};
constexpr int Count = int(sizeof recipes / sizeof recipes[0]);
const Recipe &at(int k) { return recipes[std::clamp(k, 0, Count - 1)]; }
// How far a draw moves each value from the recipe's, either way. What makes the recipe itself (the kind of AM, SHIFT's
// time, a rattle or none) stays.
constexpr int16_t reach[MetalboxValues] = {10, 12, 10, 15, 8, 5, 10, 5, 4, 12, 0, 8, 5, 0, 0, 10, 12, 10, 12, 6, 10, 6, 4, 10, 6, 8, 10, 12};
} // namespace

int metalboxRecipes() { return Count; }
const char *metalboxRecipeName(int k) { return at(k).name; }
int metalboxRecipeStyle(int k) { return at(k).style; }
int metalboxRecipeOctave(int k) { return at(k).octave; }
MetalboxSound metalboxRecipe(int k) { return at(k).value; }

MetalboxSound metalboxDraw(int recipe, uint32_t seed) {
  MetalboxSound s = at(recipe).value;
  uint32_t r = (seed ? seed : 1) * 2654435761u;if (!r) r = 1;
  auto next = [&] { r ^= r << 13; r ^= r >> 17; r ^= r << 5; return float(r >> 8) / 16777216.f; };
  next();
  for (int k = 0; k < MetalboxValues; ++k) {
    const float move = (next() * 2 - 1) * float(reach[k]);   // (always taken, so a value's draw never depends on another's)
    if (!reach[k] || s[size_t(k)] == 0) continue;            // (nothing stays nothing)
    if (k == LmRate && s[LmQuant]) continue;                 // (a step of the scale of harmonics: the recipe's)
    // ENVELOPE never crosses the middle: a plucked recipe stays plucked, a held one held (nor SETTLE: in stays in, out out)
    const int was = s[size_t(k)], lo = (k == LmEnvelope || k == LmSettle) && was >= 50 ? 50 : 1, hi = (k == LmEnvelope || k == LmSettle) && was < 50 ? 49 : 100;
    s[size_t(k)] = int16_t(std::clamp(was + int(std::lround(move)), lo, hi));
  }
  return s;
}

double metalboxShiftBeats(int shift) {
  static const double beats[] = {0, 1. / 6, 1. / 4, 1. / 3, 3. / 8, 1. / 2, 2. / 3, 3. / 4, 1};
  return beats[std::clamp((std::clamp(shift, 0, 100) * 8 + 50) / 100, 0, 8)];
}
float metalboxRatio(int rate, bool quant) {
  rate = std::clamp(rate, 0, 100);
  if (!quant) return std::exp2(-2.f + 5.f * float(rate) / 100.f);   // a quarter of the pitch to eight times it
  static const float steps[] = {.5f, 1, 1.5f, 2, 3, 4, 5, 6, 7, 8};
  return steps[std::clamp((rate * 9 + 50) / 100, 0, 9)];
}
} // namespace amalthea
