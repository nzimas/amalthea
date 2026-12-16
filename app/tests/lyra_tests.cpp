// LYRA's engine (lyra.hpp): silent untouched, a firm touch opening its voice sooner and further than a light one, FAST
// releasing quickly and asking for more skin, HOLD holding a drone, the body joining the fingers (a finger on an upper
// contact alone sounds only while another bridges), the FM sources, the delay feeding itself just over its middle, STOP
// ringing out, the same output for the same seed, every recipe sounding near the others' level, no patch that breaks
// it, IN KEY, what is fed heard, the stick and its latch, the macros, the draws, its cost.
#include "lyra.hpp"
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
struct Run { Sound s;std::vector<LyraView> views; };   // (a view every 256 frames)
static Run play(const LyraPatch &p, int frames, const Sound *in = nullptr, uint32_t seed = 1, int stop = -1, float transpose = 0,
                const std::array<float, LyraMacros> &macro = {}, LyraStick stick = {}, int lift = -1) {
  static LyraVoice v;v.reset(seed);
  Run r;r.s.resize(size_t(frames) * 2);
  for (int at = 0; at < frames; at += 256) {
    LyraCtx ctx;ctx.in = in ? in->data() + at * 2 : nullptr;ctx.running = stop < 0 || at < stop;
    ctx.transpose = transpose;ctx.macro = macro;ctx.stick = lift < 0 || at < lift ? stick : LyraStick{};ctx.root = 0;ctx.scaleMask = 0xab5;   // (C major)
    ctx.seconds = double(at) / Second;
    v.render(p, ctx, r.s.data() + at * 2, std::min(256, frames - at));
    r.views.push_back(v.view());
  }
  return r;
}
static double rms(const Sound &s, int from = 0, int to = -1) {
  double t = 0;size_t n = 0;const size_t end = to < 0 ? s.size() : size_t(to) * 2;
  for (size_t i = size_t(from) * 2; i < end; ++i, ++n) t += double(s[i]) * s[i];
  return std::sqrt(t / double(std::max<size_t>(1, n)));
}
static bool finite(const Sound &s) { return std::all_of(s.begin(), s.end(), [](float x) { return std::isfinite(x) && std::fabs(x) < 2; }); }
static float env(const Run &r, double seconds, int voice) { return r.views[std::min(r.views.size() - 1, size_t(seconds * Second / 256))].env[size_t(voice)]; }
// the first time voice reaches level (seconds; 99: never)
static double reach(const Run &r, int voice, float level) { for (size_t i = 0; i < r.views.size(); ++i) if (r.views[i].env[size_t(voice)] >= level) return double(i) * 256 / Second;return 99; }
// a quiet patch to touch: the hands lifted, the delay and distortion dry
static LyraPatch bare() {
  LyraPatch p;lyraDefaults(p);
  for (int h = 0; h < LyraHands; ++h) p.v[size_t(lyraHand(h, LhPlate))] = 0;
  p.v[LvDelayMix] = 0;p.v[LvDistMix] = 0;p.v[LvHold] = p.v[LvHold + 1] = 0;
  for (int q = 0; q < LyraPairs; ++q) p.v[size_t(lyraPair(q, LpSource))] = LsOff;
  return p;
}
static LyraStick finger(int plate, float press) { LyraStick s;s.on = true;s.x = float(plate) / (LyraVoices - 1) * 2 - 1;s.y = press;return s; }

int main() {
  // ---- the panel's mappings
  CHECK(std::fabs(lyraLfoHz(0) - .03f) < 1e-4f && std::fabs(lyraLfoHz(1) - 60) < .01f, "FREQ: .03 .. 60 Hz");
  CHECK(std::fabs(lyraDelaySeconds(0) - .005f) < 1e-5f && std::fabs(lyraDelaySeconds(1) - 1.2f) < 1e-3f, "TIME: 5 ms .. 1.2 s");
  CHECK(lyraVoiceHz(0, .5f, .85f) < lyraVoiceHz(7, .5f, .85f), "the higher voices tuned higher");
  CHECK(std::fabs(lyraVoiceHz(3, .5f, .85f) / lyraVoiceHz(3, .5f, .85f - 12.f / 48) - 2) < 1e-3f, "PITCH: twelve of its steps an octave");
  // ---- untouched: only the noise beneath
  LyraPatch p = bare();
  CHECK(rms(play(p, Second * 2).s, Second) < 3e-3, "untouched: near silence");
  // ---- a firm touch opens its voice sooner and further than a light one; lifted, SLOW lets it go slowly
  { const Run firm = play(p, Second * 8, nullptr, 1, -1, 0, {}, finger(0, 1), Second * 3), light = play(p, Second * 8, nullptr, 1, -1, 0, {}, finger(0, .25f), Second * 3);
    std::printf("LYRA: firm peaks %.2f (half open at %.2f s), light %.2f\n", env(firm, 2.9, 0), reach(firm, 0, .5f), env(light, 2.9, 0));
    CHECK(env(firm, 2.9, 0) > .85f, "a firm touch: open");
    CHECK(env(light, 2.9, 0) < env(firm, 2.9, 0) - .1f, "a light touch: open only partly");
    CHECK(reach(firm, 0, .3f) < reach(light, 0, .3f), "a light touch: slower");
    CHECK(rms(firm.s, Second, Second * 3) > .02, "touched: heard");
    CHECK(env(firm, 4, 0) > .3f, "SLOW: still sounding a second after the lift");
    // FAST: quick to go; a little slower to open and asking for more pressure (SOMA's manual), yet open under a firm finger
    LyraPatch f = p;f.v[size_t(lyraPair(0, LpFast))] = 1;
    const Run ff = play(f, Second * 5, nullptr, 1, -1, 0, {}, finger(0, 1), Second * 3), fl = play(f, Second * 5, nullptr, 1, -1, 0, {}, finger(0, .25f), Second * 3);
    std::printf("LYRA: FAST firm %.2f, light %.2f\n", env(ff, 2.9, 0), env(fl, 2.9, 0));
    CHECK(env(ff, 4.5, 0) < .05f, "FAST: gone soon after the lift");
    CHECK(env(fl, 2.9, 0) < env(light, 2.9, 0), "FAST: less sensitive");
    CHECK(reach(ff, 0, .3f) > reach(firm, 0, .3f), "FAST: a little slower to open");
    CHECK(env(ff, 2.9, 0) > .7f, "FAST: a firm finger still opens it (its release waits for the lift)"); }
  // ---- HOLD: a floor its voices never fall under, untouched; FAST asks for more of it
  { LyraPatch h = p;h.v[LvHold] = .8f;
    const Run r = play(h, Second * 4);
    CHECK(env(r, 3.5, 0) > .2f && env(r, 3.5, 3) > .2f && env(r, 3.5, 4) < .02f, "HOLD 1234: its four droning, the others not");
    h.v[size_t(lyraPair(0, LpFast))] = 1;CHECK(env(play(h, Second * 4), 3.5, 0) < env(r, 3.5, 0), "HOLD under FAST: lower"); }
  // ---- the body: a finger on an upper contact alone gives little; another finger bridging its own sensor wakes it
  { LyraPatch b = p;b.v[size_t(lyraHand(1, LhPlate))] = 6;b.v[size_t(lyraHand(1, LhReach))] = 0;b.v[size_t(lyraHand(1, LhGesture))] = LgRest;
    b.v[size_t(lyraHand(1, LhPressure))] = .9f;b.v[size_t(lyraHand(1, LhPlace))] = 0;b.v[size_t(lyraHand(1, LhChance))] = 1;
    const Run alone = play(b, Second * 4), joined = play(b, Second * 4, nullptr, 1, -1, 0, {}, finger(0, 1));
    std::printf("LYRA: upper contact alone %.2f, with a bridging finger %.2f\n", env(alone, 3.5, 5), env(joined, 3.5, 5));
    CHECK(env(joined, 3.5, 5) > env(alone, 3.5, 5) + .15f, "the body: one finger's bridge opens the other's voice"); }
  // ---- FM: a pair moved by its partner changes, MOD down leaves it alone
  { LyraPatch m = p;m.v[LvHold] = .9f;m.v[size_t(lyraPair(0, LpMod))] = 0;   // (MOD also scales the crosstalk every input hears)
    const Sound plain = play(m, Second * 3).s;
    m.v[size_t(lyraPair(0, LpSource))] = LsVoices;m.v[size_t(lyraPair(0, LpMod))] = .6f;
    const Sound moved = play(m, Second * 3).s;
    double d = 0;for (size_t i = size_t(Second) * 4; i < moved.size(); ++i) d += std::fabs(double(moved[i]) - plain[i]);
    CHECK(d / double(moved.size() - size_t(Second) * 4) > .005, "FM from 34: the sound changes");
    m.v[size_t(lyraPair(0, LpMod))] = 0;const Sound none = play(m, Second * 3).s;
    double e = 0;for (size_t i = size_t(Second) * 4; i < none.size(); ++i) e += std::fabs(double(none[i]) - plain[i]);
    CHECK(e < d * .3, "MOD at zero: hardly moved");
    // driven past its charge (MOD high, both ways), the chain stutters but never sticks silent
    for (int q = 0; q < LyraPairs; ++q) { m.v[size_t(lyraPair(q, LpSource))] = LsVoices;m.v[size_t(lyraPair(q, LpMod))] = 1; }
    m.v[LvHold + 1] = .9f;const Sound wild = play(m, Second * 12).s;
    for (int s = 2; s < 12; ++s) CHECK(rms(wild, Second * s, Second * (s + 1)) > .003, "MOD at its end: never stuck silent"); }
  // ---- the delay: a touch rings on in it; just over the middle of FB it feeds itself
  { LyraPatch d = p;d.v[LvDelayMix] = .6f;d.v[LvTime1] = d.v[LvTime2] = .4f;d.v[LvMod1] = d.v[LvMod2] = 0;
    d.v[LvFeedback] = .3f;const Run low = play(d, Second * 8, nullptr, 1, -1, 0, {}, finger(3, 1), Second / 2);
    d.v[LvFeedback] = .75f;const Run high = play(d, Second * 8, nullptr, 1, -1, 0, {}, finger(3, 1), Second / 2);
    std::printf("LYRA: delay tail at 7 s: FB .3 %.4f, FB .75 %.4f\n", rms(low.s, Second * 7), rms(high.s, Second * 7));
    CHECK(rms(high.s, Second * 7) > .01 && rms(high.s, Second * 7) > 5 * rms(low.s, Second * 7), "FB past the middle: the delay sings on its own");
    CHECK(finite(high.s), "self-oscillating: bounded"); }
  // ---- STOP: the hands lift, HOLD lets go, the envelopes and the delay ring out, then the noise alone
  { LyraPatch q;lyraRecipe(q, 0);
    const Run r = play(q, Second * 50, nullptr, 1, Second * 4);
    CHECK(rms(r.s, Second * 4, Second * 5) > .01, "stopped: it rings on");
    CHECK(rms(r.s, Second * 47) < 3e-3, "and falls quiet"); }
  // ---- the same seed: the same sound
  { LyraPatch q;lyraRecipe(q, 30);CHECK(play(q, Second * 2, nullptr, 7).s == play(q, Second * 2, nullptr, 7).s, "the same seed: the same output"); }
  // ---- IN KEY: every voice on a note of the key
  { LyraPatch q = p;q.v[LvKey] = 1;q.v[LvHold] = .9f;q.v[LvTune] = .4f;
    const Sound on = play(q, Second * 2).s;q.v[LvKey] = 0;const Sound off = play(q, Second * 2).s;
    CHECK(on != off, "IN KEY: the tuning moves"); }
  // ---- what is fed is heard (through the delay and the distortion), INPUT at zero still faintly
  { LyraPatch q = p;q.v[LvDelayMix] = .3f;
    Sound in(size_t(Second) * 4);for (int i = 0; i < Second * 2; ++i) in[size_t(i) * 2] = in[size_t(i) * 2 + 1] = .2f * float(std::sin(6.283185307 * 220 * i / Second));
    CHECK(rms(play(q, Second * 2, &in).s, Second) > .01, "fed: heard"); }
  // ---- the stick: a finger where it points; its click latches it, the next lifts it
  { LyraStick st = finger(5, 1);
    const Run r = play(p, Second * 3, nullptr, 1, -1, 0, {}, st);
    CHECK(env(r, 2.5, 5) > .8f && env(r, 2.5, 0) < .05f, "the stick: on the plate it points to");
    CHECK(std::fabs(r.views.back().at[LyraHands] - 5) < .1f, "the view: the stick's plate");
    static LyraVoice v;v.reset(1);float buf[512];
    auto run = [&](LyraStick s, double secs) { for (int b = 0; b < int(secs * Second / 256); ++b) { LyraCtx c;c.stick = s;v.render(p, c, buf, 256); } };
    run(st, 2);LyraStick latched = st;latched.latches = 1;run(latched, .1);latched.on = false;latched.y = 0;run(latched, 3);
    CHECK(v.view().env[5] > .6f, "latched: the finger stays when the stick lets go");
    latched.latches = 2;run(latched, 12);CHECK(v.view().env[5] < .2f, "the next click: lifted"); }
  // ---- the macros: PRESSURE presses harder, HOLD drones
  { LyraPatch q;lyraDefaults(q);q.v[LvDelayMix] = 0;q.v[LvHold] = q.v[LvHold + 1] = 0;
    for (int h = 0; h < LyraHands; ++h) q.v[size_t(lyraHand(h, LhPressure))] = .2f;
    std::array<float, LyraMacros> m{};m[0] = 1;
    CHECK(rms(play(q, Second * 4, nullptr, 1, -1, 0, m).s, Second * 2) > rms(play(q, Second * 4).s, Second * 2) * 1.2, "the PRESSURE macro: louder");
    for (int v = 0; v < LyraValues; ++v) if (lyraMacroOf(v) >= 0) CHECK(lyraMacroOf(v) < LyraMacros, "a macro: one of the nine"); }
  // ---- every recipe sounds, near the others' level, a number all the way
  { double lo = 1, hi = 0;std::string quiet, loud;
    for (int k = 0; k < lyraRecipes(); ++k) {
      LyraPatch q;lyraRecipe(q, k);const Sound s = play(q, Second * 12, nullptr, uint32_t(k + 3)).s;
      const double r = rms(s, Second * 4);
      if (r < lo) { lo = r;quiet = lyraRecipeName(k); }
      if (r > hi) { hi = r;loud = lyraRecipeName(k); }
      CHECK(finite(s), "a recipe: finite");
      double longest = 0, run = 0;for (int t = 1; t < 12; ++t) { if (rms(s, Second * t, Second * (t + 1)) < 3e-3) run += 1;else run = 0;longest = std::max(longest, run); }
      CHECK(longest <= 5, "a recipe: never silent over five seconds");
    }
    std::printf("LYRA: %d recipes, quietest %.1f dB (%s), loudest %.1f dB (%s)\n", lyraRecipes(), 20 * std::log10(lo), quiet.c_str(), 20 * std::log10(hi), loud.c_str());
    CHECK(lo > .04, "every recipe sounds (over -28 dB)");
    CHECK(hi < .3, "none far over the rest (under -10 dB)"); }
  // ---- any patch: a number
  { uint32_t r = 99;auto u = [&] { r ^= r << 13;r ^= r >> 17;r ^= r << 5;return float(r >> 8) / 16777216.f; };
    Sound in(static_cast<size_t>(Second));for (size_t i = 0; i < in.size(); ++i) in[i] = .9f * (u() * 2 - 1);
    for (int i = 0; i < 40; ++i) {
      LyraPatch q;for (int k = 0; k < LyraValues; ++k) q.v[size_t(k)] = lyraSteps(k) ? std::floor(u() * (float(lyraSteps(k)) - .0001f)) : u();
      if (i % 4 == 0) { q.v[LvFeedback] = 1;q.v[LvDelayMix] = 1;q.v[LvDrive] = 1;q.v[LvVolume] = 1;q.v[LvTotalFb] = 1;for (int k = 0; k < LyraPairs; ++k) q.v[size_t(lyraPair(k, LpMod))] = 1; }
      lyraCheck(q);
      CHECK(finite(play(q, Second / 2, i & 1 ? &in : nullptr, uint32_t(i + 1), -1, 0, {}, finger(i % 8, u())).s), "a random patch: finite");
    }
    LyraPatch bad;bad.v.fill(NAN);bad.v[LvTotalFb] = 7;lyraCheck(bad);
    bool ok = bad.choice(LvTotalFb) == 1;for (float x : bad.v) ok &= std::isfinite(x) && x >= 0 && x <= float(LyraVoices);CHECK(ok, "a broken patch: into range"); }
  // ---- the draws: a recipe of the family asked, INPUT kept; a part moves only its panel
  { LyraPatch q;lyraDefaults(q);q.v[LvInput] = .31f;
    for (int f = 0; f < lyraFamilies(); ++f) { lyraDraw(q, f, uint32_t(f * 77 + 1), LyraMove);CHECK(lyraFamilyOf(q) == f && q.v[LvInput] == .31f, "a draw: its family, INPUT kept"); }
    const LyraPatch was = q;lyraDrawPart(q, LyDelay, 5);
    bool kept = true;for (int v = 0; v < LyraValues; ++v) if (lyraPanelOf(v) != LyDelay) kept &= q.v[size_t(v)] == was.v[size_t(v)];CHECK(kept, "a part: the rest kept");
    // X held on a hand: it plays clearly otherwise, never lifted; a rhythmic hand's pairs FAST, a HOLD under it down
    int moved = 0, lifted = 0, slow = 0, held = 0;
    for (int k = 0; k < lyraRecipes(); ++k) for (int h = 0; h < LyraHands; ++h) {
      LyraPatch a;lyraRecipe(a, k);LyraPatch b = a;lyraDrawPart(b, h, uint32_t(k * 31 + h + 1));
      lifted += b.plate(h) < 0;
      moved += b.plate(h) != a.plate(h) || b.choice(lyraHand(h, LhGesture)) != a.choice(lyraHand(h, LhGesture));
      bool kept = true;for (int v = 0; v < LyraValues; ++v) if (lyraPanelOf(v) != h && lyraPanelOf(v) != LyPairsL && lyraPanelOf(v) != LyPairsR) kept &= a.v[size_t(v)] == b.v[size_t(v)];
      CHECK(kept, "X on a hand: the rest kept");
      const int g = b.choice(lyraHand(h, LhGesture)), first = std::clamp(b.plate(h), 0, LyraVoices - (b.choice(lyraHand(h, LhReach)) + 1));
      if (b.plate(h) >= 0 && g != LgRest && g != LgSwell) slow += !b.choice(lyraPair(first / 2, LpFast));
      if (b.plate(h) >= 0) held += b.v[size_t(LvHold + (b.plate(h) >= 4))] > .55f;
    }
    std::printf("LYRA: X on a hand moved it in %d of %d\n", moved, lyraRecipes() * 2);
    CHECK(!lifted, "X on a hand: never lifted");
    CHECK(moved > lyraRecipes() * 2 * 9 / 10, "X on a hand: to other sensors or another gesture");
    CHECK(!slow, "X on a hand: a rhythmic hand on FAST pairs");
    CHECK(!held, "X on a hand: no HOLD droning under it");
    // the GESTURE cell: a rhythmic gesture switches the hand's pairs FAST, resting leaves them
    { LyraPatch c = bare();c.v[size_t(lyraHand(0, LhPlate))] = 3;c.v[size_t(lyraHand(0, LhReach))] = 1;c.v[size_t(lyraHand(0, LhGesture))] = LgRest;
      LyraPatch d = c;lyraStep(d, lyraHand(0, LhGesture), 1, false);
      CHECK(d.choice(lyraHand(0, LhGesture)) == LgStroke && d.choice(lyraPair(1, LpFast)) && !d.choice(lyraPair(0, LpFast)) && !d.choice(lyraPair(2, LpFast)), "STROKE: its pair FAST, the others not"); }
    // a hand's gesture is heard: TAP on FAST pairs comes and goes, REST holds
    { LyraPatch c = bare();c.v[size_t(lyraHand(0, LhPlate))] = 1;c.v[size_t(lyraHand(0, LhReach))] = 0;c.v[size_t(lyraHand(0, LhPressure))] = .85f;
      c.v[size_t(lyraHand(0, LhRate))] = .3f;c.v[size_t(lyraHand(0, LhChance))] = 1;c.v[size_t(lyraPair(0, LpFast))] = 1;
      c.v[size_t(lyraHand(0, LhGesture))] = LgTap;const Run t = play(c, Second * 10);
      float hi = 0, lo = 1;for (size_t i = size_t(Second * 3 / 256); i < t.views.size(); ++i) { hi = std::max(hi, t.views[i].env[0]);lo = std::min(lo, t.views[i].env[0]); }
      std::printf("LYRA: FAST TAP between %.2f and %.2f\n", lo, hi);
      CHECK(hi > .35f && lo < .05f, "TAP on FAST: each tap heard, silence between"); }
    q = was;lyraVary(q, 9, .3f);CHECK(lyraFamilyOf(q) == lyraFamilyOf(was) && q != was, "a variation: in its family");
    int names = 0;for (int k = 0; k < lyraRecipes(); ++k) for (int j = 0; j < k; ++j) names += lyraRecipeName(k) == lyraRecipeName(j);CHECK(!names, "every recipe its own name"); }
  // ---- what it costs
  { LyraPatch q;lyraRecipe(q, 40);LyraVoice v;v.reset(1);LyraCtx c;float buf[512];
    const auto t0 = std::chrono::steady_clock::now();for (int i = 0; i < Second * 10 / 256; ++i) v.render(q, c, buf, 256);
    const double s = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    std::printf("LYRA: %.2f%% of real time a voice\n", s * 10); }
  if (failures) std::printf("%d FAILED\n", failures);
  else std::printf("lyra: all passed\n");
  return failures ? 1 : 0;
}
