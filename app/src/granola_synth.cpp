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
void granolaDrawSynthLine(GranolaSynth &s, uint32_t seed) {
  if (!seed) seed = 1;
  s.lineSeed = seed;
  s.line = granolaDrawLine(seed);
}

// ---- the LINE tab
const char *granolaLineFieldName(int f) {
  static const char *n[] = {"PITCH", "RHYTHM", "BARS", "OCTAVE", "DENSITY", "COMPLEXITY", "RANGE", "LEAP", "FORM", "ACCENT", "LEGATO", "SWING"};
  return n[std::clamp(f, 0, GranolaLineFields - 1)];
}
namespace {
uint8_t *linePercent(GranolaLineDesign &d, int f) {
  switch (f) {
  case GlfDensity: return &d.density;
  case GlfComplexity: return &d.complexity;
  case GlfRange: return &d.range;
  case GlfLeap: return &d.leap;
  case GlfForm: return &d.form;
  case GlfAccent: return &d.accent;
  case GlfLegato: return &d.legato;
  case GlfSwing: return &d.swing;
  default: return nullptr;
  }
}
} // namespace
std::string granolaLineFieldValue(const GranolaLineDesign &d, int f) {
  switch (f) {
  case GlfPitch: return granolaPitchEngineName(d.pitch);
  case GlfRhythm: return granolaRhythmEngineName(d.rhythm);
  case GlfBars: return std::to_string(int(d.bars)) + (d.bars == 1 ? " BAR" : " BARS");
  case GlfOctave: return d.octave ? (d.octave > 0 ? "+" : "") + std::to_string(int(d.octave)) : "0";
  default: return std::to_string(int(*linePercent(const_cast<GranolaLineDesign &>(d), f))) + "%";
  }
}
float granolaLineFieldBar(const GranolaLineDesign &d, int f) {
  if (f == GlfPitch || f == GlfRhythm) return -1;
  if (f == GlfBars) return (d.bars - 1) / 3.f;
  if (f == GlfOctave) return (d.octave + 2) / 4.f;
  return *linePercent(const_cast<GranolaLineDesign &>(d), f) / 100.f;
}
void granolaLineFieldStep(GranolaLineDesign &d, int f, int dir, bool coarse) {
  switch (f) {
  case GlfPitch: d.pitch = uint8_t((d.pitch + dir + GranolaPitchEngines) % GranolaPitchEngines); break;
  case GlfRhythm: d.rhythm = uint8_t((d.rhythm + dir + GranolaRhythmEngines) % GranolaRhythmEngines); break;
  case GlfBars: d.bars = uint8_t(std::clamp(d.bars + dir, 1, 4)); break;
  case GlfOctave: d.octave = int8_t(std::clamp(d.octave + dir, -2, 2)); break;
  default: { auto *v = linePercent(d, f); *v = uint8_t(std::clamp(int(*v) + dir * (coarse ? 10 : 1), 0, 100)); }
  }
}

// ---- the SOUND tab: cell 0 the recipe, then the hybrid's parameters in its order (4-OP, HIVE, the voice)
std::string granolaSoundCellName(int cell) { return cell == 0 ? "RECIPE" : granola_synth_param_info(cell - 1)->name; }
std::string granolaSoundCellValue(const GranolaSynth &s, int cell) {
  if (cell == 0) return granola_synth_recipe_name(s.recipe);
  char b[24];
  granola_synth_value_text(cell - 1, s.value[size_t(cell - 1)], b, sizeof b);
  return b;
}
float granolaSoundCellBar(const GranolaSynth &s, int cell) {
  if (cell <= 0 || cell - 1 == GsyAlgo) return -1;
  const auto *d = granola_synth_param_info(cell - 1);
  return float(std::clamp<int>(s.value[size_t(cell - 1)], d->lo, d->hi) - d->lo) / float(d->hi - d->lo);
}
int granolaSoundCellSection(int cell) { return cell == 0 ? 3 : granola_synth_param_info(cell - 1)->section; }
void granolaSoundCellStep(GranolaSynth &s, int cell, int dir, bool coarse) {
  if (cell == 0) {   // another recipe: its sound, drawn from the same seed
    const int n = granola_synth_recipes();
    granolaDrawSynthSound(s, (s.recipe + dir + n) % n, s.seed);
    return;
  }
  const int p = cell - 1;
  const auto *d = granola_synth_param_info(p);
  const int range = d->hi - d->lo;
  int step = 1;
  if (p == GsyRatioB) step = coarse ? 19 : 1;   // (B1 with SHIFT, B2 without)
  else if (coarse) step = std::max(1, range / 10);
  auto &v = s.value[size_t(p)];
  v = int16_t(std::clamp(int(v) + dir * step, int(d->lo), int(d->hi)));
}

// ---- the render: the line at the session's tempo, in its key, played by the hybrid
std::shared_ptr<GranolaSample> granolaRenderSynth(const GranolaSynth &s, int root, int scale, int tempo, std::vector<GranolaNote> &steps, int &ticks) {
  steps = granolaLine(s.line, s.lineSeed, scaleMask(scale), ticks);
  const double perTick = GranolaRate * 60.0 / (std::clamp(tempo, GranolaTempoMin, GranolaTempoMax) * double(GranolaTicksPerBeat));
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
