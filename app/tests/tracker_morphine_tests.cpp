// SPDX-License-Identifier: GPL-3.0-or-later
// MORPHINE as TRACKER's instrument 18: its sounds by seed, its notes, its draws, twelve tracks of it at once and what they cost, its
// place in a session, and what happens without its waves. (The voice itself: morphine_tests.)
#include "morphine_waves.hpp"
#include "audio.hpp"
#include "core.hpp"
#include "legacy_project.hpp"
#include "tracker_morphine.hpp"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <memory>
#include <set>
#include <string>
extern "C" {
#include "eng.h"
extern const eng_t ENG_MORPHINE;
void amalthea_patch_variant(int, uint32_t, uint32_t, int32_t *);
}
using namespace amalthea;
static int failures = 0;
static void check(bool ok, const std::string &what) { if (!ok) { std::printf("FAILED: %s\n", what.c_str()); ++failures; } }
static double rms(const std::vector<float> &x, double from = 0, double to = 1e9) {
  const size_t a = std::min(x.size(), size_t(from * 44100)), b = size_t(std::min(double(x.size()), to * 44100)); double s = 0;
  for (size_t i = a; i < b; ++i) s += double(x[i]) * x[i];
  return b > a ? std::sqrt(s / double(b - a)) : 0;
}
// One note of a seed's sound, straight from the engine: let go after `held` seconds.
static std::vector<float> note(uint32_t seed, uint32_t variation, int key, int velocity, double held, double seconds) {
  static std::vector<uint64_t> patch(ENG_CK_MAX / 8 + 2); alignas(16) static unsigned char voice[ENG_V_MAX];
  int32_t val[ENG_NPAR]{}; amalthea_patch_variant(MorphineEngine, seed, variation, val);
  void *ck = patch.data();
  ENG_MORPHINE.cook(ck, val); ENG_MORPHINE.reset(voice); ENG_MORPHINE.on(voice, ck, key * 65536, velocity);
  std::vector<float> out; bool off = false;
  for (int b = 0; b * ENG_BLK < seconds * 44100; ++b) {
    if (!off && b * ENG_BLK >= held * 44100) { off = true; ENG_MORPHINE.off(voice, ck, key * 65536); }
    int32_t l[ENG_BLK]{}, r[ENG_BLK]{}; ENG_MORPHINE.render(voice, ck, l, r);
    for (int32_t v : l) out.push_back(float(v) / 32768.f);
  }
  return out;
}
static double apart(const std::vector<float> &a, const std::vector<float> &b) {   // 0: the same
  double d = 0, e = 0; for (size_t i = 0; i < std::min(a.size(), b.size()); ++i) { d += std::pow(double(a[i]) - b[i], 2); e += double(a[i]) * a[i] + double(b[i]) * b[i]; }
  return e > 0 ? std::sqrt(d / e) : 0;
}
static std::unique_ptr<Project> song(int tracks, uint32_t seed, int every = 4) {
  auto p = std::make_unique<Project>(blankProject());
  for (int t = 0; t < tracks; ++t) {
    auto &tr = p->tracks[size_t(t)]; tr.instrument = MorphineEngine; editTrackPatch(*p, t, MorphineEngine).seed = seed + uint32_t(t) * 7919u;
    for (int r = 0; r < 16; r += every) { auto &s = tr.steps[size_t(r)]; s.instrument = MorphineEngine; s.note = 60; s.length = 1; }
  }
  return p;
}
static std::array<double, Tracks> heard(Audio &a, double seconds) {   // each track's own peak
  static float lanes[Tracks][512]; std::array<double, Tracks> top{};
  for (int n = 0; n < int(seconds * 44100 / 256); ++n) {
    a.tracks(lanes, 256);
    for (int t = 0; t < Tracks; ++t) for (float v : lanes[t]) { if (!std::isfinite(v) || std::fabs(v) > 8) { check(false, "a number, and a bounded one"); return top; } top[size_t(t)] = std::max(top[size_t(t)], double(std::fabs(v))); }
  }
  return top;
}

static void slot() {
  auto p = blankProject();
  check(Instruments == 18 && trackPatch(p, 3, 17).engine == MorphineEngine && std::string(instrumentName(MorphineEngine)) == "MORPHINE", "instrument 18");
  std::set<int> recipes; int struck = 0;
  for (uint32_t s = 0; s < 6000; ++s) { const int r = trackerMorphineRecipe(s); check(r >= 0 && r < morphineRecipes(), "a recipe a seed"); recipes.insert(r); struck += trackerMorphineStruck(s); check(patchFamily({MorphineEngine, s}) == std::string(morphineRecipeName(r)), "its family is its recipe"); }
  check(int(recipes.size()) == 72, "every recipe comes up: " + std::to_string(recipes.size()));
  check(struck > 4000 && struck < 5900, "drums, and some lines: " + std::to_string(struck));
  check(engineFamilies(MorphineEngine).size() == 72, "and RECIPE lists them all");
  std::set<int> shapes; for (uint32_t s = 1; s < 600; ++s) { MorphinePatch q; morphineDraw(q, s, trackerMorphineRecipe(s)); shapes.insert(q.v[MqStructure]); }
  check(int(shapes.size()) == MorphineStructures, "all 22 structures among them: " + std::to_string(shapes.size()));
}
static void session() {
  auto p = blankProject(); std::string why; Project q;
  editTrackPatch(p, 4, 17).seed = 77; p.patches[17].seed = 5; p.tracks[4].instrument = 17; p.tracks[4].steps[3].instrument = 17; p.tracks[4].steps[3].variation = 9;
  const auto b = encodeProject(p);
  check(b[4] == 40 && decodeProject(q, b, why) && trackPatch(q, 4, 17).seed == 77 && trackPatch(q, 2, 17).seed == 5 && q.tracks[4].instrument == 17 && q.tracks[4].steps[3].instrument == 17 && q.tracks[4].steps[3].variation == 9 && encodeProject(q) == b, "saved whole: " + why);
  auto old = blankProject(); editTrackPatch(old, 7, 16).seed = 99; editTrackPatch(old, 8, 15).seed = 98; old.patches[16].seed = 97; old.tracks[1].steps[2].instrument = 16;
  check(decodeProject(q, seventeenSlotBytes(encodeProject(old)), why) && trackPatch(q, 7, 16).seed == 99 && trackPatch(q, 8, 15).seed == 98 && trackPatch(q, 0, 16).seed == 97 && q.tracks[1].steps[2].instrument == 16 && trackPatch(q, 0, 17).engine == MorphineEngine && encodeProject(q) == encodeProject(old), "a session of build 285 loads as it was: " + why);
  check(decodeProject(q, sixteenSlotBytes(encodeProject(blankProject())), why) && decodeProject(q, fifteenSlotBytes(encodeProject(blankProject())), why) && trackPatch(q, 0, 17).engine == MorphineEngine, "and older ones: " + why);
  check(!decodeProject(q, seventeenSlotBytes(encodeProject(p)), why), "which could not have held an eighteenth");
}
static void notes() {
  int soft = 0, lines = 0, held = 0, drums = 0, tuned = 0;
  for (uint32_t s = 1; s <= 240; ++s) {
    const uint32_t seed = s * 7919u; const std::string who = std::string(morphineRecipeName(trackerMorphineRecipe(seed))) + " " + std::to_string(seed);
    const auto full = note(seed, 0, 60, 127, .1, 1.5);
    check(rms(full, 0, .5) > 1e-3, "heard in a short note: " + who);
    check(note(seed, 0, 60, 127, .1, 1.5) == full, "a seed is a sound: " + who);
    soft += rms(note(seed, 0, 60, 30, .1, 1.5)) < .8 * rms(full);
    const auto open = note(seed, 0, 60, 127, 9, 1.5);
    if (trackerMorphineStruck(seed) && std::string(morphineRecipeName(trackerMorphineRecipe(seed))) != "SEDIMENT") { ++drums; check(open == full, "a drum rings whatever its length: " + who); }
    else { ++lines; held += rms(open, 1, 1.5) > 1.5 * rms(full, 1, 1.5); }
    if (s % 8 == 0) tuned += apart(full, note(seed, 0, 67, 127, .1, 1.5)) > .05;
  }
  for (uint32_t seed = 1, n = 0; n < 12; ++seed) if (!trackerMorphineStruck(seed)) {   // struck again and let go at once, while the last note still fades
    ++n; static std::vector<uint64_t> patch(ENG_CK_MAX / 8 + 2); alignas(16) static unsigned char voice[ENG_V_MAX]; void *ck = patch.data();
    int32_t val[ENG_NPAR]{}; amalthea_patch_variant(MorphineEngine, seed, 0, val); ENG_MORPHINE.cook(ck, val); ENG_MORPHINE.reset(voice); ENG_MORPHINE.on(voice, ck, 60 * 65536, 127);
    bool on = true; int32_t l[ENG_BLK], r[ENG_BLK]; for (int b = 0; b < 200; ++b) ENG_MORPHINE.render(voice, ck, l, r);
    ENG_MORPHINE.on(voice, ck, 62 * 65536, 127); ENG_MORPHINE.off(voice, ck, 62 * 65536);
    for (int b = 0; on && b < 30 * 44100 / ENG_BLK; ++b) on = ENG_MORPHINE.render(voice, ck, l, r);
    check(!on, "no note hangs: " + std::to_string(seed));
  }
  int again = 0, first = 0;
  for (uint32_t seed = 1, n = 0; n < 24; ++seed) if (!trackerMorphineStruck(seed)) {   // the second note is held as the first was (build 285: it was not)
    ++n; static std::vector<uint64_t> patch(ENG_CK_MAX / 8 + 2); alignas(16) static unsigned char voice[ENG_V_MAX]; void *ck = patch.data();
    int32_t val[ENG_NPAR]{}; amalthea_patch_variant(MorphineEngine, seed, 0, val); ENG_MORPHINE.cook(ck, val); ENG_MORPHINE.reset(voice);
    double sum[2]{}; for (int k = 0; k < 2; ++k) {
      ENG_MORPHINE.on(voice, ck, 60 * 65536, 127); int32_t l[ENG_BLK]{}, r[ENG_BLK]{};
      for (int b = 0; b < 3 * 44100 / ENG_BLK; ++b) { ENG_MORPHINE.render(voice, ck, l, r); if (b > 2 * 44100 / ENG_BLK) for (int32_t v : l) sum[k] += double(v) * v; }
      ENG_MORPHINE.off(voice, ck, 60 * 65536); for (int b = 0; b < 100; ++b) ENG_MORPHINE.render(voice, ck, l, r);
    }
    if (sum[0] > 1e9) { ++first; again += sum[1] > .1 * sum[0]; }
  }
  check(first > 5 && again >= first - 1, "each note is held, not only the first: " + std::to_string(again) + " of " + std::to_string(first));
  check(tuned > 24, "another note is another pitch, but for a hat of noise: " + std::to_string(tuned) + " of 30");
  check(soft > 200, "a soft note is softer: " + std::to_string(soft) + " of 240");
  check(drums > 100 && lines > 10 && held * 2 > lines, "a line is held by its note: " + std::to_string(held) + " of " + std::to_string(lines));
}
static void draws() {
  Editor e; e.splash = false; e.entropy = 0x51c1a7u; e.project = blankProject(); e.page = Page::Pattern; e.column = 1; e.project.tracks[0].instrument = MorphineEngine;
  std::vector<float> last; std::set<std::string> names;
  for (int k = 0; k < 30; ++k) {
    e.action(Action::RandomizeColumn); const auto &q = trackPatch(e.project, 0, MorphineEngine);
    check(q.engine == MorphineEngine && e.project.tracks[0].steps[5].instrument == MorphineEngine, "X held stays with MORPHINE"); names.insert(patchFamily(q));
    auto x = note(q.seed, 0, 60, 127, .1, .6); check(last.empty() || apart(last, x) > .3, "and is plainly another sound"); last = std::move(x);
  }
  check(names.size() > 15, "of many recipes: " + std::to_string(names.size()));
  const auto before = trackPatch(e.project, 0, MorphineEngine).seed;
  e.action(Action::Undo); check(trackPatch(e.project, 0, MorphineEngine).seed != before, "undone"); e.action(Action::Redo); check(trackPatch(e.project, 0, MorphineEngine).seed == before, "and done again");
  e.action(Action::Shift2Down); e.action(Action::RandomizeColumn); e.action(Action::Shift2Up);
  int varied = 0; for (int r = 0; r < 16; ++r) varied += e.project.tracks[0].steps[size_t(r)].variation != 0;
  check(varied == 16, "FUNC and X vary the rows");
  double least = 9; for (uint32_t s = 1; s <= 60; ++s) least = std::min(least, apart(note(s * 31, 0, 60, 127, .1, .6), note(s * 31, s * 977 + 5, 60, 127, .1, .6)));
  check(least > .05, "a variation is heard: " + std::to_string(least));
  bool came = false;
  for (int k = 0; k < 30; ++k) { e.action(Action::ShiftDown); e.action(Action::RandomizeColumn); e.action(Action::ShiftUp); for (const auto &s : e.project.tracks[0].steps) { came |= s.instrument == MorphineEngine; check(s.instrument != FizmoEngine && s.instrument != Jd990Engine, "SHIFT and X never bring the two that need two tracks"); } }
  check(came, "with its waves there, SHIFT and X bring MORPHINE too");
}
static void plays() {
  {
    auto p = song(Tracks, 3); Audio a(64), b(64); check(a.submit(*p, true) && b.submit(*p, true) && !a.stale(), "taken");
    std::vector<float> x(44100 * 2), y(x.size()); a.render(x.data(), 44100); b.render(y.data(), 44100); check(x == y, "twelve tracks, the same twice");
    Audio d(64); d.submit(*p, true); const auto top = heard(d, 2); for (int t = 0; t < Tracks; ++t) check(top[size_t(t)] > .005, "track " + std::to_string(t + 1) + " of twelve is heard: " + std::to_string(top[size_t(t)]));
    check(a.stats.steals.load() == 0 && d.stats.steals.load() == 0, "no voice is stolen");
    d.submit(*p, false); heard(d, 14); const auto after = heard(d, .5); for (double v : after) check(v < 1e-3, "stopped: it dies away");
  }
  {
    auto p = song(1, 3); p->tracks[0].mute = true; Audio a(64); a.submit(*p, true); check(heard(a, 1)[0] < 1e-6, "muted"); p->tracks[0].mute = false; a.submit(*p, true); check(heard(a, 1)[0] > .005, "and back");
    editTrackPatch(*p, 0, MorphineEngine).seed = 4242; a.submit(*p, true); check(heard(a, 1)[0] > .005, "another sound taken up while it plays");
  }
  {   // the dearest use: twelve tracks, a hit on every step
    double worst = 0;
    for (uint32_t s : {1u, 500u, 9000u}) {
      auto p = song(Tracks, s, 1); Audio a(64); a.submit(*p, true); std::vector<float> x(256 * 2);
      const auto from = std::chrono::steady_clock::now(); for (int n = 0; n < 4 * 44100 / 256; ++n) a.render(x.data(), 256);
      worst = std::max(worst, std::chrono::duration<double>(std::chrono::steady_clock::now() - from).count() / 4);
    }
    std::printf("twelve tracks, a hit a step: %.1f%% of the time there is\n", worst * 100); check(worst < .5, "its cost");
  }
}
static void absent() {   // the waves gone, then back: last, and only with the waves made here
  if (morphineTestWaves.all.empty()) return;
  const int before = trackerMorphineRecipe(11);
  morphineUseWaves(nullptr);
  auto p = song(2, 11); Audio a(64); check(a.submit(*p, true), "taken without waves"); while (morphineWaves() == MwLoading) std::this_thread::sleep_for(std::chrono::milliseconds(5));
  if (morphineWaves() == MwReady) { std::printf("the waves are on this machine: not tried without\n"); return; }
  check(heard(a, 1)[0] == 0 && !a.stale(), "silent"); check(patchFamily({MorphineEngine, 11}) == std::string("NO WAVES") && engineFamilies(MorphineEngine).size() == 1, "and it says so"); check(trackerMorphineRecipe(11) == before, "a seed's recipe stays");
  Editor e; e.splash = false; e.project = blankProject(); e.page = Page::Track; e.trackField = 0; e.project.tracks[0].instrument = Jd990Engine; e.action(Action::Right);
  check(e.project.tracks[0].instrument == MorphineEngine && e.notice == "MORPHINE NEEDS ITS WAVES", "choosing it too: " + e.notice);
  morphineUseWaves(morphineTestWaves.all.data());
  check(a.stale(), "the waves have come"); check(a.submit(*p, true) && !a.stale(), "taken up"); check(heard(a, 1)[0] > .005, "and heard");
  Audio c(64); check(c.submit(blankProject(), true) && !c.stale(), "who does not play it is not asked");
}
int main() {
  slot(); session(); notes(); draws(); plays(); absent();
  if (failures) { std::printf("%d failed\n", failures); return 1; }
  std::printf("MORPHINE in TRACKER: all well\n"); return 0;
}
