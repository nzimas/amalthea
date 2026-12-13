// CIRCUITS's engine (circuits.hpp): silent untouched, the same output for the same seed, every recipe sounding by itself
// or fed as it says, no touch that breaks it, STOP ringing out, TUNE moving its pitch, the draws.
#include "circuits.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>
using namespace amalthea;

static int failures = 0;
#define CHECK(c, m) do { if (!(c)) { std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, m); ++failures; } } while (0)

using Sound = std::vector<float>;
constexpr int Second = 44100;
static Sound play(const CircuitsPatch &p, int frames, const Sound *a = nullptr, uint32_t seed = 1, int stop = -1, float transpose = 0, const std::array<float, CircuitsMacros> &macro = {}) {
  static CircuitsVoice v;v.reset(seed);
  Sound out(size_t(frames) * 2);
  for (int at = 0; at < frames; at += 256) {
    CircuitsCtx ctx;ctx.a = ctx.b = a ? a->data() + at * 2 : nullptr;ctx.seconds = double(at) / Second;ctx.running = stop < 0 || at < stop;ctx.transpose = transpose;ctx.macro = macro;
    v.render(p, ctx, out.data() + at * 2, std::min(256, frames - at));
  }
  return out;
}
static double rms(const Sound &s, int from = 0, int to = -1) {
  double t = 0;size_t n = 0;const size_t end = to < 0 ? s.size() : size_t(to) * 2;
  for (size_t i = size_t(from) * 2; i < end; ++i, ++n) t += double(s[i]) * s[i];
  return std::sqrt(t / double(std::max<size_t>(1, n)));
}
static bool finite(const Sound &s) { return std::all_of(s.begin(), s.end(), [](float x) { return std::isfinite(x) && std::fabs(x) < 40; }); }
static int crossings(const Sound &s, int from) { int n = 0;for (size_t i = size_t(from) * 2 + 2; i < s.size(); i += 2) n += s[i - 2] <= 0 && s[i] > 0;return n; }

int main() {
  // ---- untouched, or with one finger: silent
  CircuitsPatch p;circuitsDefaults(p);
  CHECK(rms(play(p, Second), Second / 2) < 2e-3, "no finger: silence");
  p.v[CiFinger] = 1 + 7;CHECK(rms(play(p, Second), Second / 2) < 2e-3, "one finger: still silence");
  // ---- what goes in comes out, untouched too
  Sound in(size_t(Second) * 4);for (int i = 0; i < Second * 2; ++i) in[size_t(i) * 2] = in[size_t(i) * 2 + 1] = .4f * float(std::sin(6.283185307 * 220 * i / Second));
  circuitsDefaults(p);CHECK(rms(play(p, Second, &in), Second / 2) > .02, "fed: heard through the open circuit");
  // ---- any touch: a number (the circuit is solved, whatever joins what)
  uint32_t r = 99;auto u = [&] { r ^= r << 13;r ^= r >> 17;r ^= r << 5;return float(r >> 8) / 16777216.f; };
  for (int i = 0; i < 60; ++i) {
    for (int k = 0; k < CircuitsValues; ++k) p.v[size_t(k)] = circuitsSteps(k) ? std::floor(u() * .9999f * float(circuitsSteps(k))) : u();
    circuitsCheck(p);CHECK(finite(play(p, Second / 2, i & 1 ? &in : nullptr)), "a random touch: finite");
  }
  // ---- the recipes
  std::vector<bool> family(size_t(circuitsFamilies()), false);
  CHECK(circuitsRecipes() >= 60, "a good many recipes");
  for (int k = 0; k < circuitsRecipes(); ++k) {
    CircuitsPatch q;circuitsRecipe(q, k);const CircuitsPatch same = q;circuitsCheck(q);
    CHECK(q == same && q.recipe == k && circuitsRecipeName(k).find(" / ") != std::string::npos, "a recipe: within its ranges, named");
    CHECK(circuitsAlone(k) || circuitsLets(k), "it can be drawn");
    family[size_t(circuitsFamilyOf(q))] = true;
    if (circuitsAlone(k)) {
      const Sound s = play(q, Second * 2);const double level = rms(s, Second / 2) * circuitsTrim(q, false);
      if (!(finite(s) && level > .03 && level < .6)) std::printf("  %s: %.4f\n", circuitsRecipeName(k).c_str(), level);
      CHECK(finite(s) && level > .03 && level < .6, "one that plays by itself does, near the others' level");
    }
    if (circuitsLets(k)) { const double level = rms(play(q, Second, &in), Second / 4) * circuitsTrim(q, true);CHECK(level > .02 && level < .8, "one to be fed: heard"); }
  }
  for (bool f : family) CHECK(f, "no family is empty");
  // ---- the same seed, the same sound; STOP: the fingers lift, what is left dies away; TUNE moves it
  int steady = 0;for (int k = 0; k < circuitsRecipes() && !steady; ++k) { CircuitsPatch q;circuitsRecipe(q, k);if (circuitsAlone(k) && q.choice(CiMotion) == CmStill && std::string(circuitsFamilyName(circuitsFamilyOf(q))) == "VOICE") steady = k; }
  circuitsRecipe(p, steady);
  const Sound s = play(p, Second * 2);CHECK(s == play(p, Second * 2), "the same seed: the same output");
  const Sound ended = play(p, Second * 2, nullptr, 1, Second);CHECK(rms(ended, Second * 3 / 2) < .05 * rms(ended, Second / 2, Second), "STOP: it dies away");
  const Sound up = play(p, Second * 2, nullptr, 1, -1, 12);const double ratio = double(crossings(up, Second)) / std::max(1, crossings(s, Second));
  if (!(ratio > 1.3 && ratio < 3)) std::printf("  an octave up: x %.2f\n", ratio);
  CHECK(ratio > 1.3 && ratio < 3, "TUNE: an octave up is about twice as fast");
  // ---- the macros reach it
  { std::array<float, CircuitsMacros> m{};m[0] = -1;m[2] = m[3] = -1;CHECK(play(p, Second, nullptr, 1, -1, 0, m) != play(p, Second), "PRESS and GAIN from the MOD MATRIX"); }
  // ---- the draws suit what is fed
  for (uint32_t sd = 1; sd < 200; ++sd) for (int fed = 0; fed < 2; ++fed) {
    CircuitsPatch q;circuitsDraw(q, -1, sd * 2654435761u, CircuitsMove, fed);
    CHECK(q.recipe >= 0 && (fed ? circuitsLets(q.recipe) : circuitsAlone(q.recipe)), "a draw: a recipe that suits");
    const int f = circuitsFamilyOf(q);CircuitsPatch v = q;v.v[CiInput] = .77f;circuitsVary(v, sd * 40503u + 1, .5f, fed);
    CHECK(circuitsFamilyOf(v) == f && v != q && v.v[CiInput] == .77f, "a variation: another, in its family, INPUT kept");
    for (int part = 0; part < 4; ++part) { CircuitsPatch w = q;circuitsDrawPart(w, part, sd * 31u + uint32_t(part), fed);CHECK(circuitsFamilyOf(w) == f, "a part anew: in its family"); }
  }
  if (!failures) std::printf("circuits: ok\n");
  return failures ? 1 : 0;
}
