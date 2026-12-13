// TESTY's engine (testy.hpp), our recreation of Arguments: what its arguments compute, its generator, the same output for
// the same seed, every recipe sounding (by itself or fed, as it says), the draws. (Against the plug-in itself, on all its
// factory presets: tools/testy_check, on the Mac.)
#include "testy.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>
using namespace amalthea;

static int failures = 0;
#define CHECK(c, m) do { if (!(c)) { std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, m); ++failures; } } while (0)

using Sound = std::vector<float>;
static Sound tone(double hz, float level, int frames) {
  Sound s(size_t(frames) * 2);
  for (int i = 0; i < frames; ++i) s[size_t(i) * 2] = s[size_t(i) * 2 + 1] = level * float(std::sin(6.283185307 * hz * i / 44100));
  return s;
}
static Sound play(const TestyPatch &p, int frames, const Sound *a, const Sound *b, uint32_t seed = 7) {
  TestyVoice v;v.reset(seed);
  Sound out(size_t(frames) * 2);
  for (int at = 0; at < frames; at += 256) {
    const int n = std::min(256, frames - at);
    TestyCtx ctx;ctx.a = a ? a->data() + at * 2 : nullptr;ctx.b = b ? b->data() + at * 2 : nullptr;ctx.sidechain = b != nullptr;
    ctx.seconds = double(at) / 44100;ctx.clocked = true;
    v.render(p, ctx, out.data() + at * 2, n);
  }
  return out;
}
static double rms(const Sound &s, size_t from = 0) { double t = 0;for (size_t i = from * 2; i < s.size(); ++i) t += double(s[i]) * s[i];return std::sqrt(t / double(std::max<size_t>(1, s.size() - from * 2))); }
static bool finite(const Sound &s) { return std::all_of(s.begin(), s.end(), [](float x) { return std::isfinite(x) && std::fabs(x) < 8; }); }

int main() {
  testyWarm();
  const int second = 44100;
  const Sound a = tone(220, .5f, second * 2), b = tone(330, .5f, second * 2);
  // ---- every argument and every function: a number, whatever comes in
  for (int g = 0; g < TestyArguments; ++g) for (int f = 0; f < testySteps(TvFunction); ++f) {
    TestyPatch p;testyDefaults(p);p.v[TvArgument] = float(g);p.v[TvFunction] = float(f);testyCheck(p);
    CHECK(finite(play(p, second / 2, &a, &b)), "an argument and a function: finite");
    CHECK(finite(play(p, second / 2, nullptr, nullptr)), "and with nothing fed");
  }
  // ---- the same seed, the same sound
  {
    TestyPatch p;testyRecipe(p, 0);
    CHECK(play(p, second, &a, nullptr, 3) == play(p, second, &a, nullptr, 3), "the same seed: the same output");
  }
  // ---- the laws and their inverses
  for (float hz : {55.f, 440.f, 2000.f}) CHECK(std::fabs(testyOscHz(testyOscValue(hz)) / hz - 1) < 1e-3f, "OSC: the control that gives a frequency gives it");
  // ---- the recipes: each with a name, a family and, as it says, a sound
  bool family[64] = {};
  for (int k = 0; k < testyRecipes(); ++k) {
    TestyPatch p;testyRecipe(p, k);
    CHECK(p.recipe == k && std::string(testyRecipeName(k)).size() > 2 && testyFamilyOf(p) >= 0, "a recipe: named, in a family");
    family[testyFamilyOf(p)] = true;
    TestyPatch q = p;testyCheck(q);CHECK(q == p, "and within its ranges");
    const Sound fed = play(p, second * 2, &a, testyDuet(k) ? &b : nullptr);
    CHECK(finite(fed), "fed: finite");
    if (testyAlone(k)) CHECK(rms(play(p, second * 2, nullptr, nullptr)) > 1e-3, "one that plays by itself does");
  }
  for (int f = 0; f < testyFamilies(); ++f) CHECK(family[f], "no family is empty");
  // ---- the draws suit what is fed
  for (uint32_t s = 1; s < 300; ++s) for (int inputs = 0; inputs < 3; ++inputs) {
    TestyPatch p;testyDraw(p, -1, s * 2654435761u, .04f, inputs);
    CHECK(p.recipe >= 0, "a draw: from a recipe");
    if (!inputs) CHECK(testyAlone(p.recipe), "nothing fed: one that plays by itself");
    if (inputs == 1) CHECK(!testyDuet(p.recipe), "B not fed: none that needs it");
    const int f = testyFamilyOf(p);TestyPatch v = p;testyVary(v, s * 40503u + 1, .5f, inputs);
    CHECK(testyFamilyOf(v) == f && v != p, "a variation: another, in its family");
  }
  if (!failures) std::printf("testy: ok\n");
  return failures ? 1 : 0;
}
