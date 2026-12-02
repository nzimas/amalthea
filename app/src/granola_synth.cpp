// SPDX-License-Identifier: GPL-3.0-only
// GRANOLA's SYNTH source (docs/GRANOLA.md): the hybrid's sound (granola_synth.h, in engine_bigorna.c) and
// VASCULAR's line (granola_line.cpp), drawn, edited, and rendered into the buffer the grains read.
#include "granola.hpp"
#include "granola_dsp.hpp"
#include "granola_synth.h"
#include "core.hpp"
#include <algorithm>
#include <cmath>
namespace amalthea {
static_assert(GranolaSynthValues == GranolaSynthParams, "the hybrid's parameters");

bool GranolaLineDesign::operator==(const GranolaLineDesign &o) const {
  return pitch == o.pitch && rhythm == o.rhythm && density == o.density && complexity == o.complexity && range == o.range && leap == o.leap &&
         form == o.form && swing == o.swing && accent == o.accent && legato == o.legato && bars == o.bars && octave == o.octave;
}

int granolaSynthRecipes() { return granola_synth_recipes(); }
std::string granolaSynthRecipeName(int r) { return granola_synth_recipe_name(r); }

void granolaDrawSynthSound(GranolaSynth &s, int recipe, uint32_t seed) {
  if (!seed) seed = 1;
  if (recipe < 0) recipe = int((uint64_t(seed) * 2654435761u >> 16) % uint32_t(granola_synth_recipes()));
  s.recipe = std::clamp(recipe, 0, granola_synth_recipes() - 1);
  s.seed = seed;
  granola_synth_draw(s.recipe, seed, s.value.data());
}
int granolaSynthStyle(const GranolaSynth &s) { return granola_synth_recipe_style(s.recipe); }
void granolaDrawSynthLine(GranolaSynth &s, uint32_t seed) {
  if (!seed) seed = 1;
  s.lineSeed = seed;
  s.line = granolaDrawLine(seed, granolaSynthStyle(s));
}
int granolaSynthTempo(const GranolaSynth &s) { return granolaStyleTempo(granolaSynthStyle(s), s.lineSeed); }

void granolaStepSynthRecipe(GranolaSynth &s, int dir) {
  const int n = granola_synth_recipes(), was = granolaSynthStyle(s);
  granolaDrawSynthSound(s, (s.recipe + dir % n + n) % n, s.seed);
  if (granolaSynthStyle(s) != was) granolaDrawSynthLine(s, s.lineSeed);
}

// ---- the render: the line at its recipe's tempo, in the key, played by the hybrid
std::shared_ptr<GranolaSample> granolaRenderSynth(const GranolaSynth &s, int root, int scale, std::vector<GranolaNote> &steps, int &ticks) {
  steps = granolaLine(s.line, s.lineSeed, scaleMask(scale), ticks, granolaSynthStyle(s));
  const double perTick = GranolaRate * 60.0 / (granolaSynthTempo(s) * double(GranolaTicksPerBeat));
  const int frames = std::max(1, int(std::lround(ticks * perTick))), tail = GranolaRate * 4;
  const int base = 48 + root + 12 * (granola_synth_recipe_octave(s.recipe) + s.line.octave);
  std::vector<granola_synth_note> notes;
  for (const auto &n : steps)
    notes.push_back({int32_t(std::lround(n.tick * perTick)), int32_t(std::lround(n.duration * perTick)), int16_t(std::clamp(base + n.semitones, 24, 108)), uint8_t(std::clamp(n.velocity, 1, 127))});
  std::vector<float> mono(size_t(frames + tail));
  granola_synth_render(s.recipe, s.seed, s.value.data(), notes.data(), int(notes.size()), mono.data(), int(mono.size()));
  // What rings on past the end comes round to the start: the buffer loops as the line does.
  for (int i = 0; i < tail; ++i) mono[size_t(i % frames)] += mono[size_t(frames + i)];
  mono.resize(size_t(frames));
  float peak = 0;
  for (float v : mono) peak = std::max(peak, std::fabs(v));
  const float gain = peak > 1e-6f ? .89f / peak : 1.f;
  std::vector<float> stereo(size_t(frames) * 2);
  for (int i = 0; i < frames; ++i) stereo[size_t(i) * 2] = stereo[size_t(i) * 2 + 1] = mono[size_t(i)] * gain;
  auto sample = granolaFromFrames(stereo, GranolaRate, granola_synth_recipe_name(s.recipe), false);
  sample->path.clear();
  return sample;
}
} // namespace amalthea
