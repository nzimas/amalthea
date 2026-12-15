// GARDEN's engine (garden.hpp): silent with both hands lifted, the same output for the same seed, every recipe sounding near
// the others' level, no patch that breaks it, STOP ringing out, TUNE moving its pitch, the macros reaching it, the draws.
#include "garden.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>
using namespace amalthea;

static int failures = 0;
#define CHECK(c, m) do { if (!(c)) { std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, m); ++failures; } } while (0)

using Sound = std::vector<float>;
constexpr int Second = 44100;
static Sound play(const GardenPatch &p, int frames, const Sound *in = nullptr, uint32_t seed = 1, int stop = -1, float transpose = 0,
                  const std::array<float, GardenMacros> &macro = {}, GardenStick stick = {}) {
  static GardenVoice v;v.reset(seed);
  Sound out(size_t(frames) * 2);
  for (int at = 0; at < frames; at += 256) {
    GardenCtx ctx;ctx.in = in ? in->data() + at * 2 : nullptr;ctx.seconds = double(at) / Second;ctx.running = stop < 0 || at < stop;
    ctx.transpose = transpose;ctx.macro = macro;ctx.stick = stick;ctx.root = 0;ctx.scaleMask = 0xab5;   // (C major)
    v.render(p, ctx, out.data() + at * 2, std::min(256, frames - at));
  }
  return out;
}
static double rms(const Sound &s, int from = 0, int to = -1) {
  double t = 0;size_t n = 0;const size_t end = to < 0 ? s.size() : size_t(to) * 2;
  for (size_t i = size_t(from) * 2; i < end; ++i, ++n) t += double(s[i]) * s[i];
  return std::sqrt(t / double(std::max<size_t>(1, n)));
}
static bool finite(const Sound &s) { return std::all_of(s.begin(), s.end(), [](float x) { return std::isfinite(x) && std::fabs(x) < 8; }); }
static double centroid(const Sound &s, int from) {   // a crude brightness: zero crossings a second
  int n = 0;for (size_t i = size_t(from) * 2 + 2; i < s.size(); i += 2) n += s[i - 2] <= 0 && s[i] > 0;
  return double(n) * Second / double(s.size() / 2 - size_t(from));
}

int main() {
  // ---- both hands lifted, nothing fed: silence
  GardenPatch p;gardenDefaults(p);
  p.v[size_t(gardenHand(0, GhSprout))] = 0;p.v[size_t(gardenHand(1, GhSprout))] = 0;gardenCheck(p);
  CHECK(p.sprout(0) < 0 && p.sprout(1) < 0, "both lifted");
  CHECK(rms(play(p, Second), Second / 2) < 1e-3, "no hand: silence");
  // ---- what is fed is heard through the processors
  Sound in(size_t(Second) * 4);for (int i = 0; i < Second * 2; ++i) in[size_t(i) * 2] = in[size_t(i) * 2 + 1] = .3f * float(std::sin(6.283185307 * 220 * i / Second));
  CHECK(rms(play(p, Second, &in), Second / 2) > .01, "fed: heard");
  // ---- the defaults play
  gardenDefaults(p);
  const Sound a = play(p, Second * 2, nullptr, 7), b = play(p, Second * 2, nullptr, 7);
  CHECK(rms(a, Second / 2) > .01, "the defaults sound");
  CHECK(a == b, "the same seed: the same garden");
  // ---- any patch: a number
  uint32_t r = 99;auto u = [&] { r ^= r << 13;r ^= r >> 17;r ^= r << 5;return float(r >> 8) / 16777216.f; };
  for (int i = 0; i < 60; ++i) {
    for (int k = 0; k < GardenValues; ++k) p.v[size_t(k)] = gardenSteps(k) ? std::floor(u() * .9999f * float(gardenSteps(k))) : u();
    gardenCheck(p);
    const Sound s = play(p, Second / 2, i & 1 ? &in : nullptr, uint32_t(i + 1));
    CHECK(finite(s), "a random patch: finite");
  }
  // ---- the recipes: each within its ranges, named, sounding near the others' level
  CHECK(gardenRecipes() >= 100, "a good many recipes");
  std::vector<bool> family(size_t(gardenFamilies()), false);
  double quietest = 1, loudest = 0;
  const auto begun = std::chrono::steady_clock::now();
  for (int k = 0; k < gardenRecipes(); ++k) {
    GardenPatch q;gardenRecipe(q, k);const GardenPatch same = q;gardenCheck(q);
    CHECK(q == same && q.recipe == k && gardenRecipeName(k).find(" / ") != std::string::npos, "a recipe: within its ranges, named");
    CHECK(q.sprout(0) >= 0 || q.sprout(1) >= 0, "a recipe: a hand plays");
    family[size_t(gardenFamilyOf(q))] = true;
    const Sound s = play(q, Second * 4, nullptr, uint32_t(k + 3));
    const double level = rms(s, Second * 2);
    quietest = std::min(quietest, level);loudest = std::max(loudest, level);
    if (!(finite(s) && level > .015 && level < .5)) std::printf("  %s: %.4f\n", gardenRecipeName(k).c_str(), level);
    CHECK(finite(s) && level > .015 && level < .5, "a recipe sounds, near the others' level");
  }
  const double took = std::chrono::duration<double>(std::chrono::steady_clock::now() - begun).count();
  std::printf("  recipes: quietest %.4f, loudest %.4f; %.1f%% of real time\n", quietest, loudest, 100 * took / (gardenRecipes() * 4.0));
  CHECK(std::all_of(family.begin(), family.end(), [](bool b) { return b; }), "every family has a recipe");
  // ---- STOP: the hands lift and what rings rings out
  gardenRecipe(p, 3);
  const Sound stopped = play(p, Second * 12, nullptr, 1, Second * 2);
  CHECK(rms(stopped, Second * 2, Second * 2 + Second / 4) > 1e-4, "stopped: it rings on");
  CHECK(rms(stopped, Second * 11) < 3e-3, "stopped: it dies away");
  // ---- TUNE moves the strings: a plucked garden, dry, an octave up crosses zero more often
  gardenDefaults(p);
  for (int e = 0; e < GardenEffects; ++e) p.v[size_t(gardenEffect(e, GeMix))] = 0;
  p.v[size_t(gardenHand(0, GhGesture))] = GgPluck;
  const double low = centroid(play(p, Second * 2, nullptr, 2), Second / 2), high = centroid(play(p, Second * 2, nullptr, 2, -1, 12), Second / 2);
  std::printf("  crossings: %.0f / %.0f a second\n", low, high);
  CHECK(high > low * 1.3, "TUNE up: higher");
  // ---- the macros reach it
  gardenRecipe(p, 10);
  std::array<float, GardenMacros> m{};
  const Sound plain = play(p, Second, nullptr, 4);
  for (int k = 0; k < GardenMacros; ++k) {
    m.fill(0);m[size_t(k)] = 1;
    CHECK(play(p, Second, nullptr, 4, -1, 0, m) != plain, "a macro moves the sound");
    CHECK(std::string(gardenMacroName(k)).size() > 0, "a macro is named");
  }
  // ---- the stick: a hand across the strings sounds by itself
  gardenDefaults(p);p.v[size_t(gardenHand(0, GhSprout))] = 0;gardenCheck(p);
  {
    static GardenVoice v;v.reset(5);
    Sound out(size_t(Second) * 2);
    for (int at = 0; at < Second; at += 256) {
      GardenCtx ctx;ctx.seconds = double(at) / Second;ctx.stick.on = true;ctx.stick.x = -1 + 2 * float(at) / Second;
      v.render(p, ctx, out.data() + at * 2, std::min(256, Second - at));
    }
    CHECK(finite(out) && rms(out) > .005, "the stick across the strings: heard");
  }
  // ---- the draws: in the family asked, INPUT kept; a variation stays in its family; a part redrawn keeps a hand playing
  for (int f = 0; f < gardenFamilies(); ++f) for (uint32_t s = 1; s < 6; ++s) {
    GardenPatch q;gardenDefaults(q);q.v[GvInput] = .25f;
    gardenDraw(q, f, s * 7919, GardenMove);
    CHECK(gardenFamilyOf(q) == f, "a draw in its family");
    CHECK(q.v[GvInput] == .25f, "a draw keeps INPUT");
    gardenVary(q, s, .5f);
    CHECK(gardenFamilyOf(q) == f && q.v[GvInput] == .25f, "a variation in its family, INPUT kept");
    for (int part = 0; part < GardenPanels; ++part) { gardenDrawPart(q, part, s + uint32_t(part));CHECK(q.sprout(0) >= 0 || q.sprout(1) >= 0, "a part: a hand still plays"); }
  }
  GardenPatch any;gardenDefaults(any);gardenDraw(any, -1, 3, GardenMove);
  CHECK(any.recipe >= 0 && gardenFamilyOf(any) >= 0, "a draw from any family");
  CHECK(gardenFamilyNext(0, -1) == gardenFamilies() - 1 && gardenFamilyNext(gardenFamilies() - 1, 1) == 0, "the families go round");
  if (failures) std::printf("%d failures\n", failures);
  else std::printf("garden: all passed\n");
  return failures ? 1 : 0;
}
