// SPDX-License-Identifier: GPL-3.0-or-later
// THRIFTY, DRUMATIC's eighth engine: its curves against the sequencer they come from, its supply, its voices, and its
// recipes, draws and controls. (In DRUMATIC itself: drumatic_tests, drumatic_heard_tests.)
#include "thrifty.hpp"
#include "rhythm_distance.hpp"
#include "rhythm_shape.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <set>
#include <string>
#include <vector>
using namespace amalthea;
static int failed = 0;
static void check(bool ok, const std::string &what) { if (!ok) { std::printf("FAILED: %s\n", what.c_str()); ++failed; } }
// Every tick of a curve, folded into one number: made with the model that played 48 patterns exactly as Scrooge's own
// program does (docs/research/SCROOGE.md). GATE, POKE, TILT, MELT, CHOP.
static const struct { int g, p, t, m, c; uint32_t all; } Curves[] = {
  {25, 200, 255, 0, 0, 0xa06e2ac2u},
  {40, 255, 215, 0, 0, 0xcf6a3b55u},
  {12, 245, 200, 0, 0, 0xef283322u},
  {22, 240, 160, 0, 0, 0x56e2c69eu},
  {7, 225, 230, 0, 0, 0x15545ed1u},
  {39, 255, 0, 0, 0, 0xb9ec9e83u},
  {30, 180, 127, 0, 0, 0xd5906d00u},
  {18, 210, 128, 37, 0, 0x82e3cb86u},
  {33, 255, 126, 120, 0, 0xa118b349u},
  {20, 133, 190, 201, 0, 0xab426b42u},
  {36, 250, 90, 255, 0, 0x50986e01u},
  {24, 200, 170, 64, 7, 0x304f40beu},
  {31, 255, 60, 0, 16, 0xb875e3a0u},
  {1, 255, 255, 3, 1, 0x1a95fa28u},
  {39, 97, 222, 180, 33, 0x945a05deu},
};
static std::vector<float> play(const ThriftyPatch &p, ThriftyCtx c, double seconds, int strike = -1, int block = 256, ThriftyView *view = nullptr, int *hits = nullptr) {
  ThriftyVoice v; std::vector<float> o; float b[1024]; c.trigger = 0; if (hits) *hits = 0;
  if (strike >= 0) { v.render(p, c, b, 64); c.trigger = 1; c.triggerVoice = strike; }
  for (int left = int(seconds * 44100); left > 0; left -= block) { const int n = std::min(left, block); v.render(p, c, b, n); o.insert(o.end(), b, b + n * 2); if (c.frame >= 0) c.frame += n; if (hits) *hits += v.sig.hits; }
  if (view) *view = v.view;
  return o;
}
static ThriftyCtx running(float bpm = 120) { ThriftyCtx c; c.frame = 0; c.running = true; c.bpm = bpm; c.scale = 0; return c; }
static double power(const std::vector<float> &o, double from, double to) { double s = 0; for (size_t i = size_t(from * 44100) * 2; i < size_t(to * 44100) * 2 && i < o.size(); ++i) s += double(o[i]) * o[i]; return s; }
// The circuit alone: a voice on steady volts, its crossings counted.
static double pitch(int voice, float volts) {
  ThriftyKit k; k.refill = .0001f; k.hunger = .01f; for (auto &q : k.voice) q.level = 0; k.voice[size_t(voice)].level = 1; if (voice == TkKick) k.voice[0].colour = 0;
  std::vector<float> o; float b[8]; for (int i = 0; i < 22050; ++i) { k.ask[size_t(voice)] = volts; k.block(b); if (i > 5000) for (int f = 0; f < 4; ++f) o.push_back(b[f * 2]); }
  float low = 0; std::vector<float> s; for (float x : o) { low += .02f * (x - low); s.push_back(low); }
  double mean = 0; for (float x : s) mean += x; mean /= double(s.size());
  int n = 0; double first = 0, last = 0; for (size_t i = 1; i < s.size(); ++i) if (s[i - 1] < mean && s[i] >= mean) { if (!n) first = double(i); last = double(i); ++n; }
  return n > 1 ? (n - 1) * 44100 / (last - first) : 0;
}
int main() {
  // ---- the curves
  for (const auto &q : Curves) {
    uint32_t h = 0; for (int t = 0; t < q.g * 8 + 3; ++t) h = h * 31 + uint32_t(thriftyCurve(t, q.g, q.p, q.t, q.m, q.c));
    check(h == q.all, "a curve as Scrooge's: GATE " + std::to_string(q.g) + " TILT " + std::to_string(q.t) + " MELT " + std::to_string(q.m) + " CHOP " + std::to_string(q.c));
  }
  check(thriftyCurve(0, 0, 255, 255, 0, 0) == 0, "GATE 0: silence");
  // ---- a low voice holds its pitch as its volts fall: nothing glides
  { const double a = pitch(TkKick, 9), b = pitch(TkKick, 4), c = pitch(TkKick, 2.6f);
    std::printf("KICK's oscillator: %.2f Hz at 9 V, %.2f at 4, %.2f at 2.6\n", a, b, c);
    check(a > 0 && b > 0 && std::fabs(12 * std::log2(b / a)) < 2 && (c == 0 || std::fabs(12 * std::log2(c / a)) < 2), "KICK: within two semitones until it stalls"); }
  // ---- the supply: a kick takes the hat's volts when it is weak, hardly when it is strong; a gap gives them back
  {
    auto hat = [](float thrift, int after) {   // a hat's power, so many frames after a kick (0: no kick)
      ThriftyPatch p; thriftyDraw(p, 7, 0); p.v[TqThrift] = int16_t(thrift); ThriftyKit k; thriftyTell(p, k); k.voice[TkKick].level = 0; k.voice[TkHat].level = 1;
      double sum = 0; float b[8]; for (int i = 0; i < 6000; ++i) { k.ask.fill(0); k.block(b); }
      if (after) for (int f = 0; f < after; f += 4) { k.ask[TkKick] = f < 4000 ? 10.f : 0; k.block(b); }
      k.ask.fill(0); for (int f = 0; f < 2200; f += 4) { k.ask[TkHat] = 9; k.block(b); for (float x : b) sum += double(x) * x; }
      return 10 * std::log10(sum + 1e-12);
    };
    const double weak = hat(96, 4400) - hat(96, 0), strong = hat(0, 4400) - hat(0, 0), later = hat(96, 44100) - hat(96, 0);
    std::printf("a hat after a kick: %.1f dB on a weak supply, %.1f on a strong one, %.1f a second later\n", weak, strong, later);
    check(weak < -3 && std::fabs(strong) < 1 && later > weak + 3 && later > -2, "the supply: what a kick takes a hat misses, until it is full again");
  }
  // ---- every recipe: heard, bounded, in its role; the same seed the same row; its level near its kin's
  {
    std::set<std::string> names; float least = 1e9f, most = 0; int roles[DrumRoles]{};
    for (int r = 0; r < thriftyRecipes(); ++r) {
      const std::string name = thriftyRecipeName(r); check(names.insert(name).second, name + ": one of that name"); ++roles[thriftyRecipeRole(r)];
      for (uint32_t s = 1; s <= 3; ++s) {
        ThriftyPatch p, q; thriftyDraw(p, s * 977 + uint32_t(r), r); thriftyDraw(q, s * 977 + uint32_t(r), r); check(p == q && p.recipe == r && p.seed, name + ": the same seed, the same row");
        q = p; thriftyCheck(q); check(p == q, name + ": within its controls");
        int hits = 0; q.v[TqClock] = 3; const auto o = play(q, running(), 4.2, -1, 256, nullptr, &hits); float peak = 0; double sum = 0; bool fine = true; for (float x : o) { fine &= std::isfinite(x); peak = std::max(peak, std::fabs(x)); sum += double(x) * x; }
        const float rms = float(std::sqrt(sum / double(o.size()))); least = std::min(least, rms); most = std::max(most, rms);
        check(fine && peak < 1.6f && rms > .004f && hits > 0, name + ": heard, bounded: peak " + std::to_string(peak) + ", rms " + std::to_string(rms));
      }
    }
    std::printf("%d recipes, rms %.3f .. %.3f\n", thriftyRecipes(), least, most);
    for (int k = 0; k < DrumRoles; ++k) { check(roles[k] >= 4, "recipes for role " + std::to_string(k)); check(thriftyRecipeRole(thriftyRecipeOfRole(k, 99)) == k, "a recipe of a role"); }
    for (uint32_t s = 1; s < 40; ++s) { const int r = thriftyRecipeOfRole(DrumKick, s); ThriftyPatch p; thriftyDraw(p, s, r); int on = 0; for (int v = 0; v < ThriftyVoices; ++v) on += p.of(v, TvOn) != 0; check(on >= 3, std::string(thriftyRecipeName(r)) + ": a KICK's recipe is a kit"); }
  }
  // ---- the same however it is asked for; the trigger strikes its voice; stopped and still, silence
  {
    ThriftyPatch p; thriftyDraw(p, 31, 0);
    const auto a = play(p, running(), 2, -1, 256), b = play(p, running(), 2, -1, 64), c = play(p, running(), 2, -1, 250); double d = 0, e = 0;
    for (size_t i = 0; i < std::min(a.size(), b.size()); ++i) d = std::max(d, double(std::fabs(a[i] - b[i])));
    for (size_t i = 0; i < std::min(a.size(), c.size()); ++i) e += double(a[i] - c[i]) * (a[i] - c[i]);
    check(d < 1e-3, "blocks of 64 and of 256 sound the same: " + std::to_string(d)); check(e < .05 * power(a, 0, 2), "and of 250, to a few frames");
    for (int v = 0; v < ThriftyVoices; ++v) { const auto o = play(p, {}, 1, v); check(power(o, 0, .2) > 1e-4, std::string("TRIGGER: ") + thriftyVoiceName(v)); }
    const auto quiet = play(p, {}, 1); check(power(quiet, 0, 1) == 0, "stopped: silence");
    ThriftyView view; play(p, running(), 1.6, -1, 256, &view); check(view.longest == thriftyLongest(p) && view.lowest < 9 && view.step >= 0, "the panel sees the supply and the steps");
  }
  // ---- DENSITY, X held, FUNC + X held, SHIFT + B held
  {
    int weak = 0, all = 0; double sum = 0;
    for (uint32_t s = 1; s <= 120; ++s) {
      ThriftyPatch p; thriftyDraw(p, s * 31, -1); HolosFeel f; f.density = int16_t(250 + s % 5 * 90); thriftyApplyFeel(p, f);
      const ThriftyPatch was = p; thriftyDrawRhythm(p, s * 7919, &f); const float d = thriftyNew(was, p); sum += d; weak += d < RhythmNew; ++all;
      bool kept = true; for (int k = 0; k < ThriftyParams; ++k) { const int kind = thriftyParamKind(k); if (thriftyParamVoice(k) < 0 || (kind != TvSteps && kind != TvHits && kind != TvRotate)) kept &= p.v[size_t(k)] == was.v[size_t(k)]; }
      check(kept, "X held keeps the sounds");
      ThriftyPatch v = p; thriftyVary(v, s, .9f); check(v != p && v.step == p.step && thriftyNew(p, v) == 0, "FUNC + X held: the sound moves, the rhythm stays");
      for (int q = 0; q < ThriftySections; ++q) { ThriftyPatch o = p; thriftyDrawSection(o, q, s * 13 + uint32_t(q)); check(o != p && o.step == p.step, std::string("SHIFT + B held: ") + thriftySectionName(q) + " anew"); }
    }
    std::printf("X held: %.0f%% of the hits move, %d of %d presses under half\n", 100 * sum / all, weak, all); check(weak * 20 <= all, "X held: another rhythm");
    ThriftyPatch p; thriftyDraw(p, 3, 0); HolosFeel lo, hi; lo.density = 100; hi.density = 1000; thriftyApplyFeel(p, lo); const float few = thriftyPlayedShare(p); thriftyApplyFeel(p, hi); check(few < .2f && thriftyPlayedShare(p) == 1, "DENSITY: from a few steps to all");
  }
  // ---- the controls: each in reach on the panel, each within its range, each with a name and a value
  {
    ThriftyPatch p; thriftyDraw(p, 5, 0); std::set<int> reached; int list[ThriftyCells];
    for (int q = 0; q < ThriftySections; ++q) for (int i = 0, n = thriftySectionControls(q, list); i < n; ++i) reached.insert(list[i]);
    check(int(reached.size()) == ThriftyParams, "every value is on the panel");
    for (int k = 0; k < ThriftyParams; ++k) {
      ThriftyPatch o = p; for (int i = 0; i < 300; ++i) thriftyStep(o, k, 1); const float top = thriftyBar(o, k); for (int i = 0; i < 300; ++i) thriftyStep(o, k, -1);
      const bool free = thriftyParamVoice(k) < 0 || thriftyParamKind(k) != TvRotate;
      check(!thriftyParamName(k).empty() && !thriftyParamText(o, k).empty() && (!free || top > .99f) && thriftyBar(o, k) >= 0 && thriftyBar(o, k) < .2f, thriftyParamName(k) + ": from one end to the other");
    }
    ThriftyPatch o = p; for (int v = 0; v < ThriftyVoices; ++v) thriftySet(o, thriftyParam(v, TvOn), 0); int on = 0; for (int v = 0; v < ThriftyVoices; ++v) on += o.of(v, TvOn); check(on == 1, "one voice stays on");
    o = p; for (int i = 0; i < 40 && thriftyLongest(o) != 14; ++i) thriftyLengthen(o, thriftyLongest(o) < 14 ? 1 : -1, false); check(thriftyWhole(o) == 14, "LENGTH: every loop at once");
    o = p; thriftyTurn(o, 1); bool turned = true; for (int v = 0; v < ThriftyVoices; ++v) for (int i = 0; i < thriftyLength(p, v); ++i) turned &= thriftyPlays(o, v, (i + 1) % thriftyLength(p, v)) == thriftyPlays(p, v, i); check(turned, "SHIFT: every loop a step later");
    for (int m = 0; m < ThriftyMacros; ++m) { std::array<float, ThriftyMacros> by{}; by[size_t(m)] = m ? 1.f : -1.f; ThriftyPatch q = p; thriftyMacro(q, by); check(q.v != p.v && *thriftyMacroName(m), std::string("macro ") + thriftyMacroName(m)); thriftyCheck(q); }
  }
  std::printf("THRIFTY: %s\n", failed ? "FAILED" : "ok");
  return failed != 0;
}
