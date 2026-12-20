// METALBOX's engine (metalbox.hpp): every recipe heard, in tune, finite, quiet once let go; what each value does (ENVELOPE, AIR,
// FELT, VELOCITY's folds, PITCHED, SHIFT, BOLT, BAR, BOX, WOOD, TUBE, TURN, SETTLE, UNFOLD, HAND); nine notes on eight tines; draws that keep their recipe; the same output for
// the same seed; its cost.
#include "metalbox.hpp"
#include "granola_synth.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <set>
#include <string>
#include <vector>
using namespace amalthea;

static int failures = 0;
#define CHECK(c, m) do { if (!(c)) { std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, m); ++failures; } } while (0)

constexpr int Second = 44100;
struct Hit { double at, length;int note, velocity; };
static std::vector<float> play(const MetalboxSound &v, const std::vector<Hit> &hits, double seconds, uint32_t seed = 7, double tempo = 100) {
  Metalbox l(v, seed, 9, tempo, 400);
  for (const auto &h : hits) l.note(int(h.at * Second), int(h.length * Second), h.note, h.velocity);
  const int blocks = int(seconds * Second) / Metalbox::Block + 1;
  std::vector<float> o(size_t(blocks) * Metalbox::Block * 2);
  for (int i = 0; i < blocks; ++i) l.block(o.data() + size_t(i) * Metalbox::Block * 2);
  return o;
}
static double rms(const std::vector<float> &o, double from, double to) {
  double t = 0;size_t n = 0;
  for (size_t i = size_t(from * Second) * 2; i < std::min(o.size(), size_t(to * Second) * 2); ++i, ++n) t += double(o[i]) * o[i];
  return std::sqrt(t / double(std::max<size_t>(1, n)));
}
static double at(const std::vector<float> &o, double from, double hz, int frames = 8192) {   // how much of `hz` there is
  double x = 0, y = 0;const size_t s = size_t(from * Second);
  for (int i = 0; i < frames; ++i) { const double w = .5 - .5 * std::cos(2 * M_PI * i / frames), m = o[(s + size_t(i)) * 2] + o[(s + size_t(i)) * 2 + 1], a = 2 * M_PI * hz * i / Second;x += w * m * std::cos(a);y += w * m * std::sin(a); }
  return std::sqrt(x * x + y * y) / frames * 2;
}
static bool bounded(const std::vector<float> &o) { return std::all_of(o.begin(), o.end(), [](float x) { return std::isfinite(x) && std::fabs(x) < 3.9f; }); }
static MetalboxSound plain() { MetalboxSound v = metalboxRecipe(0);v[LmFrame] = 0;v[LmSympathy] = 0;return v; }

static void recipes() {
  CHECK(metalboxRecipes() >= 150, "a wide spread of recipes");
  std::set<std::string> names;int seen[GranolaSynthStyles] = {};
  for (int r = 0; r < metalboxRecipes(); ++r) {
    const MetalboxSound v = metalboxRecipe(r);const std::string name = metalboxRecipeName(r);
    names.insert(name);++seen[metalboxRecipeStyle(r)];
    for (int k = 0; k < MetalboxValues; ++k) CHECK(v[size_t(k)] >= 0 && v[size_t(k)] <= (k == LmMod ? MetalboxMods - 1 : k == LmQuant ? 1 : 100), (name + ": a value out of its range").c_str());
    const int note = 57 + 12 * metalboxRecipeOctave(r);
    const auto o = play(v, {{0, .5, note, 100}}, 3);
    CHECK(bounded(o) && rms(o, 0, .3) > .008, (name + ": heard, finite").c_str());
    // a hard, crowded passage, then silence
    std::vector<Hit> many;const int key[] = {0, 2, 3, 5, 7, 8, 10};
    for (int i = 0; i < 60; ++i) many.push_back({i * .11, .05 + .02 * (i * 7 % 40), note + key[i * 5 % 7] + 12 * (i * 3 % 2), 30 + i * 37 % 98});
    const auto p = play(v, many, 25);
    CHECK(bounded(p) && rms(p, 0, 6) > .012, (name + ": a crowd of notes, bounded").c_str());
    CHECK(rms(p, 24, 25) < .003, (name + ": let go, it falls quiet").c_str());
    // draws
    const MetalboxSound a = metalboxDraw(r, 11), b = metalboxDraw(r, 11), c = metalboxDraw(r, 12);
    CHECK(a == b && a != c, "a draw is its seed's");
    for (uint32_t s = 1; s < 40; ++s) { const MetalboxSound d = metalboxDraw(r, s);
      CHECK(d[LmMod] == v[LmMod] && d[LmQuant] == v[LmQuant] && d[LmShift] == v[LmShift] && (d[LmEnvelope] >= 50) == (v[LmEnvelope] >= 50) && (d[LmBolt] > 0) == (v[LmBolt] > 0), "and keeps what makes the recipe");
      if (d[LmBolt] > 0 && s <= 4) { const auto q = play(d, many, 25, s);CHECK(bounded(q) && rms(q, 24, 25) < .003, (name + ": a bolt never feeds what it touches").c_str()); }
      for (auto x : d) CHECK(x >= 0 && x <= 100, "within range"); }
  }
  CHECK(int(names.size()) == metalboxRecipes(), "each name once");
  for (int s = 0; s < GranolaSynthStyles; ++s) CHECK(seen[s] > 0, "a recipe for every kind of line");
}

static void sound() {
  const MetalboxSound v = plain();
  for (int note : {45, 57, 69, 81}) {   // in tune, over its whole register
    const auto o = play(v, {{0, .3, note, 100}}, 1);const double f = 440 * std::exp2((note - 69) / 12.);
    const double own = at(o, .05, f, 16384);CHECK(own > 4 * at(o, .05, f * std::exp2(1 / 12.), 16384) && own > 4 * at(o, .05, f * std::exp2(-1 / 12.), 16384), "a tine plays the note it is given");
  }
  { const auto a = play(v, {{0, .3, 57, 100}}, 1), b = play(v, {{0, .3, 57, 100}}, 1);CHECK(a == b, "the same sound twice"); }
  { const auto soft = play(v, {{0, .3, 57, 30}}, 1), loud = play(v, {{0, .3, 57, 120}}, 1);CHECK(rms(loud, 0, .2) > 1.6 * rms(soft, 0, .2), "a hard strike is louder"); }
  { // ENVELOPE: below the middle it falls by itself; above, it holds as long as the note
    auto s = v, h = v;s[LmAir] = h[LmAir] = 0;s[LmEnvelope] = 10;h[LmEnvelope] = 70;
    const auto a = play(s, {{0, 2, 57, 100}}, 5), b = play(h, {{0, 2, 57, 100}}, 5);
    CHECK(rms(a, 1.5, 1.9) < .001 && rms(b, 1.5, 1.9) > .05, "ENVELOPE: plucked below the middle, held by the coil above it");
    CHECK(rms(b, 4.5, 5) < .05 * rms(b, 1.5, 1.9), "and let go at the note's end"); }
  { // AIR: the bare pickups ring on after the envelope has closed
    auto s = v;s[LmEnvelope] = 0;s[LmRing] = 80;s[LmAir] = 0;const double shut = rms(play(s, {{0, .1, 57, 100}}, 1), .6, .9);
    s[LmAir] = 90;const double open = rms(play(s, {{0, .1, 57, 100}}, 1), .6, .9);CHECK(open > .01 && open > 20 * shut, "AIR: the tine rings on behind the envelope"); }
  { auto s = v;s[LmEnvelope] = 49;s[LmFelt] = 0;const double bare = rms(play(s, {{0, .1, 57, 100}}, 1), .3, .6);s[LmFelt] = 90;const double felt = rms(play(s, {{0, .1, 57, 100}}, 1), .3, .6);CHECK(felt < .2 * bare, "FELT stops it"); }
  { // VELOCITY past the middle: odd harmonics out of the folder
    auto s = v;s[LmGap] = 0;s[LmEnvelope] = 60;s[LmVelocity] = 30;auto o = play(s, {{0, 1, 57, 110}}, 1);const double clean = at(o, .3, 660) / at(o, .3, 220);
    s[LmVelocity] = 95;o = play(s, {{0, 1, 57, 110}}, 1);CHECK(at(o, .3, 660) / at(o, .3, 220) > 4 * clean, "VELOCITY past the middle folds"); }
  { // PITCHED in step: a sine at three times the pitch leaves twice and four times
    auto s = v;s[LmGap] = 0;s[LmVelocity] = 30;s[LmEnvelope] = 60;s[LmMod] = LmPitched;s[LmQuant] = 1;s[LmRate] = 44;s[LmDepth] = 0;
    CHECK(metalboxRatio(44, true) == 3 && metalboxRatio(0, true) == .5f && metalboxRatio(100, true) == 8 && std::fabs(metalboxRatio(40, false) - 1) < 1e-4f, "its ratios");
    auto o = play(s, {{0, 1, 57, 110}}, 1);const double none = at(o, .3, 440);s[LmDepth] = 100;o = play(s, {{0, 1, 57, 110}}, 1);
    CHECK(at(o, .3, 440) > 5 * none && at(o, .3, 880) > 5 * none, "PITCHED: its sidebands, on the harmonics"); }
  { // SHIFT: struck again, in time with the tempo
    auto s = v;s[LmEnvelope] = 0;s[LmAir] = 0;s[LmShift] = 63;CHECK(metalboxShiftBeats(63) == .5 && metalboxShiftBeats(0) == 0 && metalboxShiftBeats(100) == 1, "its times");
    const auto o = play(s, {{0, .05, 57, 100}}, 1.2, 7, 60);CHECK(rms(o, .4, .49) < .1 * rms(o, .5, .59), "SHIFT: the echo falls half a beat later");
    const auto q = play(s, {{0, .05, 57, 100}}, 1.2, 7, 120);CHECK(rms(q, .25, .34) > 4 * rms(q, .5, .59), "and follows the tempo"); }
  { auto s = v;s[LmBolt] = 0;auto high = [](const std::vector<float> &o) { double t = 0;for (size_t i = 4; i < 44100; i += 2) { const double d = o[i] - 2 * o[i - 2] + o[i - 4];t += d * d; }return t; };
    const double bare = high(play(s, {{0, .5, 57, 110}}, 1));s[LmBolt] = 85;CHECK(high(play(s, {{0, .5, 57, 110}}, 1)) > 2 * bare, "BOLT: it rattles"); }
  { // BAR: a glockenspiel's overtones in place of a tine's, and SHAPE undercuts it; BOX: the note up, the overtones down
    auto s = v;s[LmShape] = s[LmTwist] = s[LmGap] = s[LmAir] = s[LmBolt] = s[LmFelt] = 0;s[LmEnvelope] = 45;s[LmHard] = 70;s[LmPlace] = 20;s[LmRing] = 60;
    auto part = [](const std::vector<float> &o, double ratio) { double most = 0;for (double c = -30; c <= 30; c += 3) most = std::max(most, at(o, .01, 440 * ratio * std::exp2(c / 1200)));return most / at(o, .01, 440); };
    const auto tine = play(s, {{0, 1, 69, 100}}, 1);s[LmBar] = 100;const auto bar = play(s, {{0, 1, 69, 100}}, 1);
    CHECK(part(bar, 2.71) > 10 * part(tine, 2.71) && part(bar, 5.15) > 4 * part(tine, 5.15) && part(tine, 6.267) > 4 * part(bar, 6.267), "BAR: free at both ends");
    s[LmShape] = 100;const auto cut = play(s, {{0, 1, 69, 100}}, 1);CHECK(part(cut, 4) > 4 * part(bar, 4) && part(cut, 2.71) < .25 * part(bar, 2.71), "SHAPE undercuts it");
    s[LmShape] = 0;s[LmBox] = 100;const auto box = play(s, {{0, 1, 69, 100}}, 1);CHECK(part(box, 2.71) < .5 * part(bar, 2.71) && at(box, .01, 440) > .8 * at(bar, .01, 440), "BOX: the note, and little else"); }
  { // WOOD: it stops far sooner than steel; SHAPE a quarter up, the xylophone's third harmonic; TUBE: overtones on 2, 3 and 4 times the note
    auto s = v;s[LmTwist] = s[LmGap] = s[LmAir] = s[LmBolt] = s[LmFelt] = 0;s[LmEnvelope] = 49;s[LmHard] = 70;s[LmPlace] = 20;s[LmRing] = 70;s[LmBar] = 100;s[LmShape] = 23;
    auto part = [](const std::vector<float> &o, double ratio) { double most = 0;for (double c = -30; c <= 30; c += 3) most = std::max(most, at(o, .01, 440 * ratio * std::exp2(c / 1200)));return most / at(o, .01, 440); };
    const auto steel = play(s, {{0, 1, 69, 100}}, 1);CHECK(part(steel, 3) > 4 * part(steel, 2.5) && part(steel, 3) > 4 * part(steel, 4), "SHAPE: the third harmonic on the way");
    s[LmWood] = 90;const auto wood = play(s, {{0, 1, 69, 100}}, 1);CHECK(rms(wood, 0, .03) > .5 * rms(steel, 0, .03) && rms(wood, .5, .7) < .05 * rms(steel, .5, .7), "WOOD: as loud, and soon gone");
    s[LmWood] = 0;s[LmShape] = 0;const auto bar = play(s, {{0, 1, 69, 100}}, 1);s[LmTube] = 100;const auto tube = play(s, {{0, 1, 69, 100}}, 1);
    for (double r : {1.99, 2.86, 3.81}) CHECK(part(tube, r) > .15 && part(tube, r) > 4 * part(bar, r), "TUBE: a tubular bell's partials"); }
  { // what changes while it rings
    auto s = v;s[LmTwist] = s[LmGap] = s[LmAir] = s[LmBolt] = s[LmFelt] = s[LmShape] = 0;s[LmEnvelope] = 49;s[LmHard] = 70;s[LmPlace] = 10;s[LmRing] = 95;s[LmBar] = 100;
    auto part = [](const std::vector<float> &o, double from, double ratio) { double most = 0;for (double c = -20; c <= 20; c += 4) most = std::max(most, at(o, from, 440 * ratio * std::exp2(c / 1200)));return most; };
    const std::vector<Hit> one = {{0, .1, 69, 100}};
    const auto still = play(s, one, 1.5);
    { auto w = s;w[LmWood] = 85;const auto wood = play(w, one, 1.5);w[LmTurn] = 100;w[LmPace] = 20;const auto turned = play(w, one, 1.5);
      CHECK(rms(turned, 0, .03) > .7 * rms(wood, 0, .03) && rms(turned, 0, .03) < 1.4 * rms(wood, 0, .03) && rms(turned, .9, 1.2) > 8 * rms(wood, .9, 1.2), "TURN: struck as wood, it rings on as steel"); }
    { auto w = s;w[LmSettle] = 50;w[LmPace] = 0;const auto falls = play(w, one, 1.5);CHECK(part(falls, .3, 3) > 4 * part(falls, .3, 2.71) && part(still, .3, 2.71) > 4 * part(still, .3, 3), "SETTLE: the overtone falls into a twelfth");
      w[LmSettle] = 100;const auto out = play(w, one, 1.5);CHECK(part(out, .3, 2.71) > 4 * part(out, .3, 3), "past the middle it ends at its own");
      w[LmPace] = 100;const auto slow = play(w, one, 1.5);CHECK(part(slow, .01, 3) > 4 * part(slow, .01, 2.71), "and begins in tune"); }
    { auto w = s;w[LmUnfold] = 100;const auto apart = play(w, one, 1.5);CHECK(at(apart, 0, 440, 8192) < .1 * at(apart, .35, 440, 8192) && at(still, 0, 440, 8192) > .5 * at(still, .35, 440, 8192), "UNFOLD: the note itself comes last"); }
    { auto w = s;w[LmHand] = 80;const auto gives = play(w, {{0, .1, 57, 100}}, 2.5);const auto keeps = play(s, {{0, .1, 57, 100}}, 2.5);   // (the key's own A an octave up is tuned and waiting)
      CHECK(at(gives, 1, 440) > 20 * at(keeps, 1, 440) && at(gives, 1, 220) < .5 * at(keeps, 1, 220) && at(gives, 1, 440) < at(keeps, 0.05, 220) * 1.2, "HAND: an octave wakes as the note fades, and never outgrows it"); } }
  { // nine notes, eight tines; every note let go; nothing left
    Metalbox l(v, 3, 0, 100, 40);float b[Metalbox::Block * 2];
    for (int k = 0; k < 9; ++k) CHECK(l.note(0, Second * 20, 50 + k, 100), "a note taken");
    l.block(b);CHECK(l.active() <= Metalbox::Tines && l.active() >= 7, "eight tines, no more");
    l.release();for (int i = 0; i < Second * 20 / Metalbox::Block; ++i) l.block(b);
    CHECK(l.active() == 0 && *std::max_element(b, b + Metalbox::Block * 2) < 1e-4f, "let go, it falls silent"); }
  { Metalbox l(v, 3, 0, 100, 4);int taken = 0;for (int k = 0; k < 10; ++k) taken += l.note(Second, 100, 60, 100);CHECK(taken == 4, "a full queue refuses"); }
}

int main() {
  recipes();sound();
  { std::vector<Hit> h;for (int i = 0; i < 80; ++i) h.push_back({i * .25, 2, 45 + i * 7 % 24, 100});
    int at = 0;for (int r = 0; r < metalboxRecipes(); ++r) if (std::string(metalboxRecipeName(r)) == "NIGHT TRAFFIC") at = r;
    const auto t = std::chrono::steady_clock::now();play(metalboxRecipe(at), h, 20);
    std::printf("cost: %.2f%% of a core here, eight tines held\n", std::chrono::duration<double>(std::chrono::steady_clock::now() - t).count() / 20 * 100); }
  if (!failures) std::printf("metalbox: all good\n");
  return failures ? 1 : 0;
}
