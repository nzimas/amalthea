// SPDX-License-Identifier: GPL-3.0-or-later
// MORPHINE, DRUMATIC's seventh engine: its voice against figures taken when it was proven, sample by sample, against the
// original; its recipes, draws, controls and sequencer. (In DRUMATIC itself: drumatic_tests, drumatic_heard_tests.)
#include "morphine_waves.hpp"
#include "rhythm_distance.hpp"
#include <algorithm>
#include <cstdio>
#include <set>
#include <string>
using namespace amalthea;
static int failed = 0;
static void check(bool ok, const std::string &what) { if (!ok) { std::printf("FAILED: %s\n", what.c_str()); ++failed; } }
static std::vector<float> play(const MorphinePatch &p, MorphineCtx c, double seconds, bool strike, int block = 256, int *hits = nullptr) {
  MorphineVoice v; std::vector<float> o; float b[1024]; c.trigger = 0;
  if (strike) { v.render(p, c, b, 64); c.trigger = 1; }
  if (hits) *hits = 0;
  for (int left = int(seconds * 44100); left > 0; left -= block) { const int n = std::min(left, block); v.render(p, c, b, n); o.insert(o.end(), b, b + n * 2); if (c.frame >= 0) c.frame += n; if (hits) *hits += v.sig.hits; }
  return o;
}
static MorphinePatch plain(int place) {   // a structure with every part of it at work
  MorphinePatch p; auto &v = p.v; p.seed = 77;
  v[MqStructure] = int16_t(morphineStructures(place)); v[MqBalance] = 10; v[MqBell] = 40; v[MqToneType] = 3; v[MqVelocity] = 100; v[MqTail] = 30; v[MqHpF] = 50; v[MqLpQ] = 40; v[MqLpF] = 70; v[MqMetallic] = 70; v[MqTone] = 40;
  v[MqModType] = int16_t(place % 3); v[MqOscDecay] = 60; v[MqTune] = 150; v[MqNote] = 55; v[MqWave1] = 5; v[MqEnd1] = 110; v[MqSpeed1] = 90; v[MqDirection1] = int16_t(place % 16); v[MqRatio1] = 23; v[MqLevel1] = 90;
  v[MqWave2] = 9; v[MqStart2] = 10; v[MqEnd2] = 100; v[MqSpeed2] = 70; v[MqRatio2] = 40; v[MqLevel2] = 90; v[MqNoiseType] = int16_t(place % 5); v[MqNoise] = 70; v[MqNoiseTime] = 40; v[MqNoiseTone] = 60; v[MqNoiseLpF] = 60; v[MqNoiseLpQ] = 50; v[MqResoFreq] = 50;
  v[MqTickType] = int16_t(place % 10); v[MqTick] = 70; v[MqTickTime] = 30; v[MqSweep] = -40; v[MqSweepTime] = 20; v[MqSweepCurve] = -40; v[MqSweep2] = -20; v[MqSweep2Time] = 10; v[MqClapRate] = 30; v[MqClaps] = 4; v[MqClapRandom] = 40; v[MqClapTail] = 40; v[MqClapAttack] = 60;
  v[MqFilter] = int16_t(1 + place % 6); v[MqCutoff] = 60; v[MqResonance] = 50; v[MqGain] = 20; v[MqFilterEnv] = 30; v[MqFilterDecay] = 40; v[MqVelTo1] = 61; v[MqVelAmount1] = 15; v[MqVelFrom1] = 60; v[MqEnvTo] = 47; v[MqEnvDecay] = 50; v[MqEnvDepth] = -20;
  v[MqVolume] = 100; v[MqAttack] = 5; v[MqDecay] = 70; v[MqBreak] = 60; v[MqRelease] = 70; v[MqShape] = -2; v[MqDist] = 20; v[MqSteps] = 15; v[MqHits] = 4; v[MqClock] = 3; v[MqGate] = 4;
  for (int i = 0; i < MorphineLoopMax; ++i) p.step[size_t(i)].rank = int8_t(i);
  return p;
}
static const double Proven[MorphineStructures] = {
  1781.348293,
  988.033906,
  567.276960,
  1438.936494,
  1409.104138,
  1420.890436,
  700.048471,
  756.531692,
  434.967638,
  1606.518415,
  133.511425,
  678.347163,
  103.756796,
  1759.000087,
  473.886174,
  1898.331123,
  1617.502693,
  795.747739,
  1701.305137,
  542.601268,
  593.761045,
  2908.826811,
};
int main(int argc, char **argv) {
  const bool own = !morphineTestWaves.all.empty();
  for (int k = 0; k < MorphineStructures; ++k) {   // ---- the voice: a quarter of a second of each structure
    double sum = 0; for (float x : play(plain(k), {}, .25, true)) sum += std::fabs(x);
    if (argc > 1 && std::string(argv[1]) == "figures") { std::printf("  %.6f,\n", sum); continue; }
    if (own) check(std::fabs(sum - Proven[k]) < 1e-3 * Proven[k], std::string("the voice as it was proven: ") + morphineStructureName(k) + " " + std::to_string(sum));
    check(sum > 1, std::string("it sounds: ") + morphineStructureName(k));
  }
  if (argc > 1) return 0;
  {   // ---- the way up to 44.1 kHz: a note where it should be
    auto p = plain(16); auto &v = p.v; v[MqModType] = 0; v[MqBalance] = -63; v[MqTune] = 0; v[MqNote] = 60; v[MqStart1] = v[MqEnd1] = 0; v[MqSweep] = 0; v[MqFilter] = v[MqEnvTo] = v[MqVelTo1] = v[MqDist] = 0; v[MqBreak] = 127; v[MqAttack] = v[MqGate] = 0;
    const auto o = play(p, {}, 1, true); int crossings = 0; for (size_t i = 22050; i < 44100; i += 2) crossings += o[i] < 0 && o[i + 2] >= 0;   // (a quarter of a second, the noise gone)
    check(std::abs(crossings - 65) <= 1, "NOTE C4 is 261.6 Hz: " + std::to_string(crossings) + " waves in a quarter of a second");
  }
  {   // ---- recipes
    std::set<std::string> names; int roles[DrumRoles]{}; std::set<int> kinds;
    for (int r = 0; r < morphineRecipes(); ++r) { names.insert(morphineRecipeName(r)); ++roles[morphineRecipeRole(r)]; MorphinePatch p; morphineDraw(p, 5, r); kinds.insert(p.v[MqStructure]); }
    check(morphineRecipes() >= 72 && int(names.size()) == morphineRecipes(), "seventy-two recipes, each its own name"); check(int(kinds.size()) == MorphineStructures, "every structure has recipes");
    for (int role = 0; role < DrumRoles; ++role) { check(roles[role] >= 9, "nine recipes a role"); for (uint32_t s = 1; s < 20; ++s) check(morphineRecipeRole(morphineRecipeOfRole(role, s)) == role, "a recipe of the role asked for"); }
    MorphinePatch a, b; morphineDraw(a, 1234, -1); morphineDraw(b, 1234, -1); check(a == b, "the same for the same seed");
    for (int r = 0; r < morphineRecipes(); ++r) for (uint32_t s = 1; s <= 3; ++s) {
      MorphinePatch p; morphineDraw(p, s * 7919 + uint32_t(r), r); auto q = p; morphineCheck(q); check(p == q, std::string("within its ranges: ") + morphineRecipeName(r));
      float loud = 0, peak = 0; check(morphineLoudness(p, loud, peak) && loud > .01f && peak < 1.6f, std::string("heard, and not too loud: ") + morphineRecipeName(r) + " " + std::to_string(loud) + " " + std::to_string(peak));
      for (int k : {MqVelTo1, MqVelTo2, MqEnvTo}) check(p.v[size_t(k)] != 21 && !(p.v[size_t(k)] >= 36 && p.v[size_t(k)] <= 41), "a draw never bends pitch");
    }
  }
  {   // ---- X held: another rhythm, plainly, the sound to the last value as it was
    for (int r = 0; r < morphineRecipes(); ++r) for (int density : {200, 400, 600}) {
      MorphinePatch p; morphineDraw(p, 31u + uint32_t(r), r); HolosFeel f; f.density = int16_t(density); morphineApplyFeel(p, f); const auto was = p; morphineDrawRhythm(p, 900u + uint32_t(r * 7 + density), &f);
      const auto a = morphineHitsOf(was), b = morphineHitsOf(p); check(rhythmHeard({a.hits, a.length, a.step}, {b.hits, b.length, b.step}) >= RhythmNew, std::string("a new rhythm: ") + morphineRecipeName(r));
      check(std::equal(p.v.begin(), p.v.begin() + MorphineValues, was.v.begin()) && p.v[MqGate] == was.v[MqGate], "and the sound kept");
    }
    MorphinePatch p; morphineDraw(p, 3, 0); HolosFeel f; f.density = 1000; morphineApplyFeel(p, f); check(morphineHits(p) == morphineLength(p), "DENSITY 100 %: every step");
  }
  {   // ---- a part drawn anew moves that part alone (and VOLUME, to stay as loud)
    MorphinePatch p; morphineDraw(p, 8, 0); int l[MorphineCells];
    for (int q = 0; q < MorphineSections; ++q) { const int n = morphineSectionControls(p, q, l); if (!n || q == MsRhythm) continue; auto o = p; morphineDrawSection(o, q, 55u + uint32_t(q)); check(!(o == p), std::string("drawn anew: ") + morphineSectionName(q));
      for (int k = 1; k < MorphineValues; ++k) if (o.v[size_t(k)] != p.v[size_t(k)] && k != MqVolume && std::find(l, l + n, k) == l + n && !(q == MsFilterEnv && (k == MqFilter || k == MqCutoff))) check(false, std::string(morphineSectionName(q)) + " moved " + morphineParamName(k)); }
  }
  {   // ---- the controls: every one named, turned from end to end, inside its range
    int l[MorphineCells];
    for (int kind = 0; kind < MorphineStructures; ++kind) { auto p = plain(kind); morphineCheck(p); for (int q = 0; q < MorphineSections; ++q) { const int n = morphineSectionControls(p, q, l); std::set<int> once(l, l + n); check(int(once.size()) == n, "a control once");
      for (int i = 0; i < n; ++i) { const int k = l[i]; check(*morphineParamName(k) && *morphineParamLabel(k), "named " + std::to_string(k)); if (k == MqStructure) continue; auto o = p; for (int t = 0; t < 300; ++t) morphineStep(o, k, 1); const int top = o.v[size_t(k)]; for (int t = 0; t < 300; ++t) morphineStep(o, k, -1); check(top > o.v[size_t(k)] && o.v[size_t(k)] == morphineParamMin(k), std::string("turned from end to end: ") + morphineParamName(k)); check(!morphineParamText(o, k).empty(), "its text"); } } }
    auto p = plain(0); int at = MsWave1; std::set<int> seen; for (int k = 0; k < MorphineSections; ++k) { seen.insert(at); at = morphineSectionGo(p, at, 1); } check(at != MsWave2 && !seen.count(MsWave2) && seen.count(MsRhythm), "SHIFT + RIGHT passes over what a KICK has not");
  }
  {   // ---- the clock: hits on their steps, the same in blocks of any size, none in RATCHETS' place with RATCHETS off
    MorphinePatch p; morphineDraw(p, 21, 0); HolosFeel f; morphineApplyFeel(p, f); MorphineCtx c; c.running = true; c.frame = 0; int a = 0, b = 0;
    const auto x = play(p, c, 4, false, 256, &a), y = play(p, c, 4, false, 100, &b); const int want = int(std::lround(4 * 8. * morphineHits(p) / morphineLength(p)));
    check(a == b && std::abs(a - want) <= morphineHits(p), "hits: " + std::to_string(a) + ", asked for " + std::to_string(want)); double sa = 0, sb = 0; for (float v : x) sa += v * v; for (float v : y) sb += v * v; check(sa > 0 && std::fabs(sa / sb - 1) < .1, "as loud in blocks of any size");
    c.ratchet = 1; int r = 0; play(p, c, 4, false, 256, &r); check(r > a, "RATCHETS on: more hits"); c.ratchet = 0; c.hush = true; play(p, c, 1, false, 256, &r); check(!r, "GATE: none");
  }
  {   // ---- a held note is let go: by GATE, and by the transport's stop
    auto p = plain(17); p.v[MqBreak] = 127; p.v[MqGate] = 4; const auto o = play(p, {}, 6, true); float end = 0; for (size_t i = o.size() - 8820; i < o.size(); ++i) end = std::max(end, std::fabs(o[i])); check(end < 1e-3f, "BASS: silent after GATE");
    p.v[MqGate] = 0; MorphineVoice v; MorphineCtx c; c.running = true; c.frame = 0; float b[512]; for (int i = 0; i < 200; ++i) { v.render(p, c, b, 256); c.frame += 256; } c.running = false; end = 0; for (int i = 0; i < 1400; ++i) { v.render(p, c, b, 256); if (i > 1300) for (float s : b) end = std::max(end, std::fabs(s)); } check(end < 1e-3f, "an open note ends when the transport stops");
  }
  {   // ---- the MOD MATRIX's pushes at both ends of every one: heard, bounded
    for (int m = 0; m < MorphineMacros; ++m) for (float by : {-1.f, 1.f}) { auto p = plain(1); MorphineCtx c; c.macro[size_t(m)] = by; bool other = false, sane = true; const auto x = play(p, {}, .3, true), y = play(p, c, .3, true); for (size_t i = 0; i < x.size(); ++i) { other |= x[i] != y[i]; sane &= std::isfinite(y[i]) && std::fabs(y[i]) < 8; } check(other && sane, std::string("moves the sound: ") + morphineMacroName(m)); }
  }
  {   // ---- cost: eight rows, on this computer
    std::vector<MorphineVoice> v(8); std::vector<MorphinePatch> p(8); for (int i = 0; i < 8; ++i) morphineDraw(p[size_t(i)], uint32_t(100 + i), i * 9); MorphineCtx c; c.running = true; c.frame = 0; float b[512]; const auto t = std::chrono::steady_clock::now();
    for (int k = 0; k < 1723; ++k) { for (int i = 0; i < 8; ++i) v[size_t(i)].render(p[size_t(i)], c, b, 256); c.frame += 256; } const double cost = std::chrono::duration<double>(std::chrono::steady_clock::now() - t).count() / 10; std::printf("MORPHINE: eight rows %.2f%% of a core\n", cost * 100); check(cost < .12, "eight rows within an eighth of a core");
  }
  std::printf("morphine: %s\n", failed ? "FAILED" : "ok"); return failed ? 1 : 0;
}
