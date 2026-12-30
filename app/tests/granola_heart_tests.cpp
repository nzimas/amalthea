// SPDX-License-Identifier: GPL-3.0-or-later
// PULL and TURN (granola_heart.hpp): every recipe heard, in tune, different from the next, silent in the end; as a line of the SYNTH and
// as an instrument played live. granola_heart_tests pull | turn | line | instrument | cost
#include "granola.hpp"
#include "granola_ballsy.hpp"
#include "granola_heart.hpp"
#include "granola_synth.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
using namespace amalthea;
static int failed = 0;
static void check(bool ok, const std::string &what) { if (!ok) { ++failed; std::printf("FAIL %s\n", what.c_str()); } }
static std::vector<float> play(int engine, int recipe, uint32_t seed, int note, double held, double all, double *cost = nullptr, int notes = 1) {
  GranolaHeart h(engine, recipe, seed, 8); for (int k = 0; k < notes; ++k) h.note(100, int(held * 44100), note + k * 7, 100); std::vector<float> o; float b[GranolaHeart::Block * 2]; const auto t = std::chrono::steady_clock::now();
  while (o.size() < size_t(all * 88200)) { h.block(b); o.insert(o.end(), b, b + GranolaHeart::Block * 2); } if (cost) *cost = std::chrono::duration<double>(std::chrono::steady_clock::now() - t).count() / all; return o;
}
static double rms(const std::vector<float> &x, double from, double to) { double s = 0; size_t n = 0; for (size_t i = size_t(from * 44100) * 2; i < std::min(x.size(), size_t(to * 44100) * 2); ++i, ++n) s += double(x[i]) * x[i]; return std::sqrt(s / double(std::max<size_t>(1, n))); }
// how far off the note the sound is, in cents: where it is most like itself eight cycles on
static double off(const std::vector<float> &x, double hz, double from, double *sure) {
  const double T = 44100 / hz; const int m = 8, W = 6000, s = int(from * 44100); auto at = [&](int i) { return double(x[size_t(i) * 2] + x[size_t(i) * 2 + 1]); }; double best = -2; int where = 0; std::vector<double> r; const int lo = int(m * T * .965), hi = int(m * T * 1.035);
  for (int k = lo; k <= hi; ++k) { double ab = 0, aa = 1e-12, bb = 1e-12; for (int i = 0; i < W; ++i) { const double a = at(s + i), b = at(s + i + k); ab += a * b; aa += a * a; bb += b * b; } r.push_back(ab / std::sqrt(aa * bb)); if (r.back() > best) { best = r.back(); where = k; } }
  *sure = best; double y = where; const size_t i = size_t(where - lo); if (i && i + 1 < r.size()) y += .5 * (r[i - 1] - r[i + 1]) / (r[i - 1] - 2 * r[i] + r[i + 1] - 1e-12); return 1200 * std::log2(m * T / y);
}
int main(int argc, char **argv) {
  const std::string part = argc > 1 ? argv[1] : "pull";
  if (part == "pull" || part == "turn") {
    std::vector<uint32_t> seeds{5, 90210}; for (int k = 2; k < argc; ++k) seeds.push_back(uint32_t(std::atoi(argv[k])));   // (more, by hand)
    const int e = part == "pull" ? GePull : GeTurn; std::vector<std::vector<double>> face; check(granolaHeartRecipes(e) >= 16, "sixteen recipes and more");
    for (int r = 0; r < granolaHeartRecipes(e); ++r) for (uint32_t seed : seeds) {
      const std::string n = std::string(granolaHeartName(e, r)) + " " + std::to_string(seed); const int style = granolaHeartStyle(e, r), note = 48 + 12 * granolaHeartOctave(e, r); const auto x = play(e, r, seed, note, 2.4, 12); float pk = 0; bool bad = false; for (float v : x) { bad |= !std::isfinite(v); pk = std::max(pk, std::fabs(v)); }
      double loud = 0; for (double t = 0; t < 2.4; t += .1) loud = std::max(loud, rms(x, t, t + .1)); check(!bad, n + " is finite"); check(loud > .02 && pk < 1.4, n + " is heard: " + std::to_string(loud) + ", " + std::to_string(pk)); check(rms(x, 11.5, 12) < 1e-3, n + " is silent in the end"); check(x == play(e, r, seed, note, 2.4, 12), n + " is the same for a seed");
      double sure = 0, cents = 0, most = 0; const bool quick = style == GsyPluck || style == GsyBell || style == GsyKeys; for (double t : quick ? std::vector<double>{.12, .2} : std::vector<double>{.8, 1.2, 1.6}) { double q; const double c = off(x, 440 * std::exp2((note - 69) / 12.), t, &q); if (q > sure) sure = q; if (q > .75 && std::fabs(c) > most) { most = std::fabs(c); cents = c; } }
      std::printf("%-22s loud %.3f peak %.2f  %+.1f cents, sure %.2f\n", n.c_str(), loud, pk, cents, sure); if (style != GsyMetal && style != GsyTexture && style != GsyBell) check(most < 8, n + " is in tune: " + std::to_string(cents));
      if (seed == 5) { std::vector<double> f; for (double t : {.05, .3, 1., 2., 2.6}) { const double l = rms(x, t, t + .15); double hi = 0; for (size_t i = size_t(t * 44100) * 2; i < size_t((t + .15) * 44100) * 2; ++i) hi += std::pow(double(x[i] - x[i - 2]), 2); f.push_back(l / loud); f.push_back(std::sqrt(hi / (.15 * 88200)) / (l + 1e-4)); } face.push_back(f); }
    }
    for (size_t i = 0; i < face.size(); ++i) for (size_t j = 0; j < i; ++j) { double d = 0; for (size_t k = 0; k < face[i].size(); ++k) d += std::fabs(face[i][k] - face[j][k]); check(d > .15, std::string(granolaHeartName(e, int(i))) + " and " + granolaHeartName(e, int(j)) + " are told apart: " + std::to_string(d)); }
  }
  if (part == "line") {   // an ENGINE like the others: chosen by its place, named, its recipes gone through, its line rendered as a loop
    int seen = 0; for (int c = 0; c < granolaEngines(); ++c) { GranolaTrackState t; granolaTakeEngine(t, c, 77 + uint32_t(c)); check(granolaEngineOf(t.syn) == c, "ENGINE " + std::to_string(c) + " is itself"); check(t.syn.engine != GeMetalbox, "METALBOX is a SOURCE, not an ENGINE"); if (t.syn.engine != GePull && t.syn.engine != GeTurn) continue; ++seen;
      const std::string n = granolaEngineName(c); check(n == (t.syn.engine == GePull ? "PULL" : "TURN"), "its name"); for (int k = 0; k < 4; ++k) { granolaDrawSynthSound(t.syn, k * 5, 31 + uint32_t(k)); std::vector<GranolaNote> steps; int ticks = 0; float level = 0; const auto s = granolaRenderSynth(t.syn, 2, 1, steps, ticks, &level); check(s && s->frames > 4410 && !steps.empty() && level > 0 && level < 30, n + " " + granolaSynthRecipeName(t.syn) + ": a line, " + std::to_string(level)); }
      const auto was = t.syn; granolaStepSynthRecipe(t.syn, 1); check(t.syn.recipe != was.recipe, "the next recipe"); granolaStepSynthRecipe(t.syn, -1); check(t.syn.recipe == was.recipe, "and back"); granolaVarySynth(t.syn, 5, .8f); check(t.syn != was && t.syn.recipe == was.recipe, "a variation stays in its recipe"); }
    check(seen == 2, "both are ENGINEs");
  }
  if (part == "instrument") for (int e : {int(GePull), int(GeTurn)}) {   // blocks of any length, many notes, let go
    GranolaSynth s; s.engine = e; granolaDrawSynthSound(s, 5, 9); auto i = GranolaInstrument::make(s, 0, 1); auto j = GranolaInstrument::make(s, 0, 1); std::vector<float> a(88200 * 2), b(a.size()); for (auto *q : {i.get(), j.get()}) for (int k = 0; k < 12; ++k) q->note(k * 3000, 5000, 48 + k * 5 % 24, 90);
    for (int at = 0; at < 88200; at += 256) i->render(a.data() + at * 2, std::min(256, 88200 - at)); for (int at = 0, n = 0; at < 88200; at += n) { n = std::min(1 + at * 7 % 200, 88200 - at); j->render(b.data() + at * 2, n); }
    check(a == b, "blocks of any length sound the same"); check(rms(a, 0, 1) > .01, "it is heard"); i->release(); std::vector<float> x(256 * 2); for (int k = 0; k < 2600; ++k) { std::fill(x.begin(), x.end(), 0.f); i->render(x.data(), 256); } check(rms(x, 0, 1) == 0 && !i->active(), "let go: silent, and it costs nothing");
  }
  if (part == "cost") for (int e : {int(GePull), int(GeTurn)}) { double worst = 0; for (int r = 0; r < granolaHeartRecipes(e); r += 4) { double c; play(e, r, 3, 45, 2, 2, &c, 3); worst = std::max(worst, c); } std::printf("%s: three voices %.1f%% of a core\n", granolaSynthEngineName(e), worst * 100); check(worst < .25, "three voices cost too much"); }
  if (failed) std::printf("%d failed\n", failed); return failed ? 1 : 0;
}
