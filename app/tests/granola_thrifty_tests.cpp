// SPDX-License-Identifier: GPL-3.0-or-later
// THRIFTY as GRANOLA's eighteenth SOURCE (src/granola_thrifty.hpp): its place, its page, draws and locks, snapshots, undo and
// sessions, its voice in the track at the session's tempo, a PARLIAMENT seat. The kit itself: thrifty_tests. GRANOLA_SCREENSHOTS=<dir> writes its pages.
#include "core.hpp"
#include "granola.hpp"
#include "granola_dsp.hpp"
#include "granola_thrifty.hpp"
#include "lifeblood.hpp"
#include "parliament.hpp"
#include "rhythm_distance.hpp"
#include "ui.hpp"
#include <unistd.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <set>
using namespace amalthea;
static int failures = 0;
static void check(bool b, const std::string &m) { if (!b) { std::printf("FAIL %s\n", m.c_str()); ++failures; } }
static void open(Editor &e) { e.splash = false; e.entropy = 0x51a7u; e.openGranola(); e.granola->tracks = GranolaTracks; e.action(Action::TrackSettings); e.granola->setting = GsSource; e.action(Action::Left); }
static void with(Editor &e, Action down, Action a, Action up) { e.action(down); e.action(a); e.action(up); }
static const std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> none{};
static std::vector<float> run(GranolaAudio &a, double s) { std::vector<float> o; float b[512]; for (int k = 0; k < int(s * GranolaRate / 256); ++k) { std::fill(b, b + 512, 0.f); a.render(b, 256); o.insert(o.end(), b, b + 512); } return o; }
static double rms(const std::vector<float> &o) { double q = 0; for (float x : o) q += double(x) * x; return std::sqrt(q / double(std::max<size_t>(1, o.size()))); }

static void source() {
  check(GranolaSources == 18 && std::string(granolaSourceName(17)) == "THRIFTY", "the eighteenth, at the end");
  Editor e; open(e); auto &g = *e.granola; auto &t = g.track[0];
  check(t.thrifty && !t.luna && !t.synth && t.thrSeed && t.play() == PlayThrifty && granolaSourceOf(t) == 17 && e.noticeDetail == "THRIFTY" && t.name == granolaThriftyName(t) && !t.mangling() && t.sourced() && t.filled(), "LEFT of SAMPLE: THRIFTY, drawn");
  check(thriftyRecipeRole(t.thr.recipe) == DrumKick, "the first is a whole kit");
  const auto kept = t.thr; e.action(Action::Left); check(!t.thrifty && t.luna, "LUNA before it"); e.action(Action::Right); check(t.thrifty && !t.luna && t.thr == kept, "and back to it, as it was"); e.action(Action::Right); check(!t.thrifty && t.play() == PlayGrains, "SAMPLE after it"); e.action(Action::Left); check(t.thrifty && t.thr == kept, "and back");
  std::array<int, GranolaSettings> rows{}; const int n = granolaSettingRows(t, rows); auto has = [&](int r) { return std::find(rows.begin(), rows.begin() + n, r) != rows.begin() + n; };
  check(has(GsSample) && has(GsTune) && has(GsLevel) && has(GsWidth) && has(GsOut) && !has(GsFine) && !has(GsMode) && !has(GsEngine) && !has(GsTape), "its rows, and none that would do nothing");
  g.setting = GsSample; std::set<int> families; for (int k = 0; k < DrumRoles; ++k) { e.action(Action::Right); families.insert(thriftyRecipeRole(t.thr.recipe)); } check(int(families.size()) == DrumRoles, "RIGHT: every family");
  { const int f = thriftyRecipeRole(t.thr.recipe), r = t.thr.recipe; e.action(Action::Enter); check(thriftyRecipeRole(t.thr.recipe) == f && t.thr.recipe != r, "ENTER: another of this one"); }
  std::set<int> moved; for (int k = 0; k < ThriftyParams; ++k) if (const int d = granolaThriftyDestOfValue(k); d >= 0) { moved.insert(d); check(thriftyParamVoice(k) < 0 || thriftyParamKind(k) != TvTune, "no pitch is modulated"); }
  check(int(moved.size()) == GranolaThriftyDests && *moved.begin() == GdPosition && *moved.rbegin() == GdTone && granolaDestName(GdPosition, PlayThrifty) == std::string("THRIFT"), "nine macros, each on a control, named in the MOD MATRIX");
}
static void hands() {
  Editor e; open(e); auto &g = *e.granola; auto &t = g.track[0]; e.page = Page::GranolaTrack; std::set<int> reached;
  for (int q = 0; q < ThriftySections; ++q) {
    check(g.thrSection[0] == q, "SHIFT + RIGHT: the next part"); int list[ThriftyCells]; const int count = thriftySectionControls(q, list);
    for (int i = 0; i < count; ++i) { const int k = list[g.thrCell[0][size_t(q)]]; t.thr.of(TkKick, TvOn) = t.thr.of(TkSnare, TvOn) = 1;   // (the last voice on stays on)
      reached.insert(k); const auto was = t.thr; e.action(thriftyBar(t.thr, k) > .5f ? Action::Left : Action::Right); check(t.thr != was && e.notice == thriftyParamName(k), "turned: " + thriftyParamName(k)); e.action(Action::Down); }
    with(e, Action::ShiftDown, Action::Right, Action::ShiftUp);
  }
  check(int(reached.size()) == ThriftyParams && g.thrSection[0] == 0, "every control is reached, and round again");
  check(e.granolaPadHere(), "SHIFT + the left stick is THRIFTY's"); e.action(Action::ShiftDown); e.granolaSticks({.6f, -.5f, 0, 0}, .02); check(g.thrStick[0].on && g.thrStick[0].x > .5f && g.thrStick[0].y > .4f, "THRIFT and GATE"); const auto before = t.thr; g.thrSection[0] = 3; e.granolaStickClick(0); check(t.thr == before && g.thrStick[0].strikes == 1 && g.thrStick[0].voice == TkSnare, "its click strikes the voice chosen"); e.action(Action::ShiftUp); e.granolaSticks({.6f, -.5f, 0, 0}, .02); check(!g.thrStick[0].on && g.thrStick[0].x == 0, "let go: back to the patch");
}
static void draws() {
  Editor e; open(e); auto &g = *e.granola; auto &t = g.track[0]; e.page = Page::GranolaTrack; t.delay = .31f; t.reverb = .42f; float least = 1; int weak = 0, parts = 0;
  const auto draw = [&](int how) { if (how == 0) e.action(Action::RandomizeColumn); else if (how == 1) with(e, Action::ShiftDown, Action::RandomizeColumn, Action::ShiftUp); else with(e, Action::Shift2Down, Action::RandomizeColumn, Action::Shift2Up); };
  for (int k = 0; k < 180; ++k) {
    const auto was = t.thr; const int q = k / 3 % ThriftySections; g.thrSection[0] = uint8_t(q); draw(k % 3); check(t.thr != was, "a draw changes it");
    if (k % 3 == 1) { check(t.thr.recipe != was.recipe && e.notice == "THRIFTY" && e.noticeDetail == t.name, "SHIFT + X: another recipe"); continue; }
    check(t.thr.recipe == was.recipe, "X and FUNC + X stay in the recipe"); if (k % 3) { check(e.noticeDetail == "VARIATION", "FUNC + X"); continue; }
    check(e.notice == thriftySectionName(q) && e.noticeDetail == "ANEW", "X held: the part anew"); ++parts;
    if (!q) { least = std::min(least, thriftyNew(was, t.thr)); for (int v = 0; v < ThriftyVoices; ++v) check(t.thr.of(v, TvColour) == was.of(v, TvColour) && t.thr.of(v, TvGate) == was.of(v, TvGate), "SUPPLY: the sounds kept"); }
    else for (int v = 0; v < ThriftyVoices; ++v) {
      int a = 0, b = 0; const uint32_t x = thriftyVoiceHits(was, v, &a), y = thriftyVoiceHits(t.thr, v, &b); const float d = rhythmDistance(x, a, y, b);
      if (v == q - 1) weak += d < .3f; else check(d == 0 && t.thr.of(v, TvColour) == was.of(v, TvColour) && t.thr.of(v, TvGate) == was.of(v, TvGate), "a voice: the others kept");
    }
  }
  std::printf("SUPPLY anew: at least %.0f%% of the hits move; a voice anew: %d of %d nearly the same loop\n", 100 * least, weak, parts); check(least >= .45f && weak * 5 <= parts, "X held: another rhythm");
  check(t.delay == .31f && t.reverb == .42f, "the sends are the performer's");
  for (int k = 0; k < ThriftyParams; ++k) { t.locks.clear(); granolaToggleLock(t, granolaLockOfCell(PlayThrifty, k)); check(t.locks.size() == 1, "a lock"); const auto was = t.thr; g.thrSection[0] = uint8_t(thriftyParamVoice(k) + 1); for (int n = 0; n < 9; ++n) draw(n % 3); check(t.thr.v[size_t(k)] == was.v[size_t(k)], "locked: " + thriftyParamName(k)); if (thriftyParamVoice(k) >= 0 && thriftyParamKind(k) == TvHits) check(thriftyVoiceHits(t.thr, thriftyParamVoice(k)) == thriftyVoiceHits(was, thriftyParamVoice(k)), "HITS locked: the hits themselves stay"); }
  t.locks.clear(); g.thrSection[0] = 0; g.thrCell[0][0] = 0; e.action(Action::Enter); check(t.locks.size() == 1 && t.locked(granolaLockOfCell(PlayThrifty, TqThrift)), "ENTER locks it"); e.action(Action::Enter); check(t.locks.empty(), "and frees it");
}
static void kept() {
  Editor e; open(e); auto &g = *e.granola; auto &t = g.track[0]; e.page = Page::GranolaTrack; granolaToggleLock(t, granolaLockOfCell(PlayThrifty, TqTank)); const auto was = t.thr; const auto name = t.name; granolaStoreSnapshot(g, 4, nullptr); auto undo = granolaUndoTake(g, nullptr);
  granolaThriftyDraw(t, -1, 99); t.thrifty = false; granolaRecallSnapshot(g, 4, nullptr); check(t.thrifty && t.thr == was, "a snapshot holds it"); granolaThriftyDraw(t, -1, 98); granolaUndoPut(g, undo.get(), false); check(t.thrifty && t.thr == was, "undo too");
  const auto dir = std::filesystem::temp_directory_path() / ("granola-thrifty-test-" + std::to_string(getpid())); std::filesystem::remove_all(dir); std::string error; LifebloodSession net, nb; check(saveGranola(g, net, dir.string(), 0, error), "saved: " + error); GranolaState back; check(loadGranola(back, nb, dir.string(), 0, error), "loaded: " + error); const auto &b = back.track[0];
  check(b.thrifty && b.thr == was && b.name == name && b.locks == t.locks && !b.synth && !b.luna, "it comes back"); check(back.stored[4] && back.snapshots[4].track[0].thrifty && back.snapshots[4].track[0].thr == was, "and its snapshot's"); std::filesystem::remove_all(dir);
}
static void voice() {
  GranolaAudio a; a.activate(true); GranolaState g; auto &t = g.track[0]; t.thrifty = true; t.delay = t.reverb = 0; float least = 1e9f, most = 0, peak = 0;
  for (int r = 0; r < thriftyRecipes(); ++r) { thriftyDraw(t.thr, 77 + uint32_t(r), r); t.thrSeed = 1; t.playing = true; a.submit(g, none); run(a, .3); const auto o = run(a, 4); const float v = float(rms(o)); float top = 0; for (float x : o) { check(std::isfinite(x), "a number"); top = std::max(top, std::fabs(x)); } least = std::min(least, v); most = std::max(most, v); peak = std::max(peak, top); if (v < .03f || v > .3f) std::printf("%s: rms %.4f\n", thriftyRecipeName(r), v); check(v > .015f && top <= 1.1f, std::string("heard in a track: ") + thriftyRecipeName(r)); }
  std::printf("in a track: rms %.3f .. %.3f, peak %.2f\n", least, most, peak);
  a.report(g); check(g.thrView[0].longest == thriftyLongest(t.thr), "its supply and loops come to the page");
  t.playing = false; a.submit(g, none); run(a, 6); check(rms(run(a, .5)) < 1e-4, "stopped, it falls silent"); ++g.thrStick[0].strikes; g.thrStick[0].voice = TkSnare; a.submit(g, none); check(rms(run(a, .2)) > .002, "struck by hand while stopped"); run(a, 6); t.thrifty = false; t.playing = true; a.submit(g, none); run(a, .5); check(rms(run(a, .5)) < 1e-4, "another SOURCE: it is gone");
  // the voice alone: the session's tempo, every hit in its place, none lost between blocks, the same twice
  ThriftyPatch p; thriftyDraw(p, 5, 0); p.v[TqThrift] = 20; p.v[TqSpread] = 0; for (int v = 0; v < ThriftyVoices; ++v) { p.of(v, TvOn) = v == TkKick; p.of(v, TvChance) = 255; p.of(v, TvTime) = 0; } p.v[TqClock] = 3; p.of(TkKick, TvSteps) = 3; p.of(TkKick, TvHits) = 1; p.of(TkKick, TvGate) = 20; p.of(TkKick, TvMelt) = p.of(TkKick, TvChop) = 0; thriftyCheck(p);   // one kick a beat
  const auto take = [&](double tempo, int block, double seconds, float still = -1) { GranolaThriftyVoice q; q.reset(); GranolaThriftyCtx x; x.tempo = tempo; std::vector<float> o; double beat = 0; for (int at = 0; at < int(seconds * 44100); at += block) { std::vector<float> b(size_t(block) * 2); x.beat = beat; q.render(p, x, b.data(), block); if (still < 0 || at < still * 44100) beat += block * tempo / 60 / 44100; o.insert(o.end(), b.begin(), b.end()); } return o; };
  const auto beats = [](const std::vector<float> &o) { int n = 0, since = 1 << 20; for (size_t i = 0; i + 1 < o.size(); i += 2) { if (std::fabs(o[i]) > .01f) { if (since > 4000) ++n; since = 0; } else ++since; } return n; };
  for (const double tempo : {76., 120., 133.7}) { const int want = int(std::ceil(20 * tempo / 60)), got = beats(take(tempo, 256, 20)); check(std::abs(got - want) <= 1, "a kick a beat at " + std::to_string(tempo) + ": " + std::to_string(got) + " of " + std::to_string(want)); }
  check(take(120, 256, 3) == take(120, 256, 3), "the same twice"); check(std::abs(beats(take(120, 256, 20, 5)) - 40) <= 1, "a clock that stands still (FADE OUT): the rhythm goes on by itself");
}
static void seat() {
  Editor e; e.splash = false; e.entropy = 0x77aa57u; e.page = Page::Appliances; e.openParliament(); auto &p = *e.parliament; check(parliamentAddSeat(e, 2, PkGranola, 5), "a seat"); bool found = false; for (uint32_t k = 0; k < 600 && !found; ++k) { parliamentDrawSeat(e, 2, 700 + k); found = p.granola->track[0].thrifty; } auto &t = p.granola->track[0]; check(found && !t.synth && !t.luna && parliamentSeatName(e, 2) == t.name, "THRIFTY among what a seat draws"); if (!found) return;
  for (bool sound : {false, true}) { const auto was = t.thr; check(parliamentDrawSeatPart(e, 2, sound, 90) && t.thrifty && t.thr != was && t.thr.recipe == was.recipe && (sound ? t.thr.step == was.step : thriftyNew(was, t.thr) >= .45f), "X held and FUNC + X held: its rhythm, its sounds"); }
}
static void screens() {
  Editor e; open(e); auto &g = *e.granola; auto &t = g.track[0]; e.page = Page::GranolaTrack; GranolaAudio a; a.activate(true); t.playing = true; a.submit(g, none); run(a, 2.3); a.report(g); Canvas c(1024, 768); const char *dir = std::getenv("GRANOLA_SCREENSHOTS");
  const auto shot = [&](const std::string &n) { drawUI(c, e, AudioStats(), false); uint32_t ink = 0; for (auto p : c.pixels) ink |= p & 0xffffff; check(ink != 0, "drawn"); if (dir) writePPM(c, std::string(dir) + "/granola-thrifty-" + n + ".ppm"); };
  t.stick[GdPosition + 3] = 40; granolaToggleLock(t, granolaLockOfCell(PlayThrifty, thriftyParam(TkKick, TvColour))); e.notice.clear(); for (int q = 0; q < ThriftySections; ++q) { g.thrSection[0] = uint8_t(q); shot(std::to_string(q)); } g.thrSection[0] = 1; g.thrCell[0][1] = 5; e.action(Action::Right); shot("popup"); e.notice.clear(); e.page = Page::GranolaSettings; g.setting = GsSource; shot("settings");
}
int main() { source(); hands(); draws(); kept(); voice(); seat(); screens(); if (!failures) std::printf("granola_thrifty: all passed\n"); return failures ? 1 : 0; }
