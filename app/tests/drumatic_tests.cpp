// DRUMATIC: every drum recipe plays (audible, bounded, on the beat), the draws are the same for a seed, the rows
// step together and answer each other, the gestures do what they say, sessions and snapshots keep the machine, the
// home screen pages down to it, and the screens (DRUMATIC_SCREENSHOTS=<dir> writes them).
#include "core.hpp"
#include "drumatic.hpp"
#include "drumatic_dsp.hpp"
#include "lifeblood.hpp"
#include "ui.hpp"
#include "studio_recorder.hpp"
#include <thread>
#include <set>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <string>
#include <vector>
using namespace amalthea;
static void check(bool b, const std::string &m) { if (!b) { fprintf(stderr, "FAIL: %s\n", m.c_str()); exit(1); } }
static bool lfoEq(const std::array<GranolaLfo, GranolaLfos> &a, const std::array<GranolaLfo, GranolaLfos> &b) {
  for (int i = 0; i < GranolaLfos; ++i) if (a[size_t(i)].shape != b[size_t(i)].shape || a[size_t(i)].rate != b[size_t(i)].rate || a[size_t(i)].phase != b[size_t(i)].phase) return false;
  return true;
}
static bool holEq(const HolosPatch &a, const HolosPatch &b) {
  if (a.family != b.family || a.layout != b.layout || a.recipe != b.recipe || a.space != b.space) return false;
  for (int u = 0; u < HolosUnits; ++u) { const auto &x = a.unit[size_t(u)], &y = b.unit[size_t(u)];
    if (x.kind != y.kind || x.sub != y.sub || x.sub2 != y.sub2 || x.seed != y.seed || x.v != y.v) return false; }
  for (int m = 0; m < HolosMacros; ++m) { const auto &x = a.macro[size_t(m)], &y = b.macro[size_t(m)];
    if (x.unit != y.unit || x.param != y.param || x.lo != y.lo || x.hi != y.hi) return false; }
  return true;
}
static std::vector<float> run(DrumaticAudio &a, double seconds) {
  std::vector<float> out(size_t(seconds * 44100) * 2);
  for (size_t at = 0; at < out.size() / 2; at += 256) a.render(out.data() + at * 2, int(std::min<size_t>(256, out.size() / 2 - at)));
  return out;
}
static std::array<std::shared_ptr<HolosRack>, DrumaticRows> racksOf(const DrumaticState &g) {
  std::array<std::shared_ptr<HolosRack>, DrumaticRows> r{};
  for (int k = 0; k < DrumaticRows; ++k) r[size_t(k)] = HolosRack::make(g.row[size_t(k)].hol, g.root, g.scale, uint64_t(k + 1));
  return r;
}

int main() {
  // ---- every recipe: the same for a seed, audible, bounded, hitting, cheap
  check(holosDrumRecipes() >= 24, "two dozen drum recipes and more");
  {
    std::array<int, DrumRoles> roles{};
    for (int r = 0; r < holosDrumRecipes(); ++r) ++roles[size_t(holosDrumRecipeRole(r))];
    for (int k = 0; k < DrumRoles; ++k) check(roles[size_t(k)] >= 3, std::string("three recipes of ") + holosDrumRoleName(k));
    HolosPatch a, b;holosDrawDrum(a, 4711, -1, 2);holosDrawDrum(b, 4711, -1, 2);check(holEq(a, b) && a.family == 1, "a drum draw is the same for a seed");
    holosDrawRhythm(a, 9, 2);holosDrawRhythm(b, 9, 2);check(holEq(a, b), "and a rhythm");
    HolosPatch c = a, d = a;holosVary(c, 5, .9f);holosVary(d, 5, .9f);check(holEq(c, d) && c.recipe == a.recipe, "and a variation, in its recipe");
  }
  {
    double lo = 9, hi = 0, cpuMax = 0;int worst = 0;
    for (int r = 0; r < holosDrumRecipes(); ++r)
      for (int k = 0; k < 2; ++k) {
        HolosPatch p;holosDrawDrum(p, 900 + uint32_t(r * 13 + k), r, -1);   // (no row: a PATTERN, never a FOLLOW)
        check(p.recipe == r && p.family == 1, "a drum recipe draws its own");
        check(p.unit[HuSeq].kind == HkPattern, std::string(holosDrumRecipeName(r)) + ": a PATTERN where it has no rows to follow");
        auto rack = HolosRack::make(p, 0, 2, 1);
        HolosCtx c;c.running = true;c.trim = 1;c.bpm = 132;c.frame = 0;
        std::vector<float> o(512);double sum = 0;long n = 0;float peak = 0;bool finite = true;int hits = 0;
        const auto t0 = std::chrono::steady_clock::now();
        for (int i = 0; i < 44100 * 5 / 256; ++i) {
          c.frame = double(i) * 256;
          rack->render(p, c, o.data(), 256);
          hits += rack->signal().hits;
          if (i > 44100 / 256) for (float x : o) { finite &= std::isfinite(x);sum += double(x) * x;++n;peak = std::max(peak, std::fabs(x)); }
        }
        const double cpu = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count() / 5;
        if (cpu > cpuMax) { cpuMax = cpu;worst = r; }
        const double rr = std::sqrt(sum / double(n));lo = std::min(lo, rr);hi = std::max(hi, rr);
        const std::string name = std::string(holosDrumRecipeName(r)) + " " + std::to_string(k);
        check(finite && peak <= 1.f, name + ": bounded");
        check(rr > .004 || peak > .05, name + ": audible (rms " + std::to_string(rr) + ")");
        if (getenv("DRUMATIC_HITS")) printf("%s: %d hits, div %d len %d dens %d\n", name.c_str(), hits, p.unit[HuSeq].v[0], 3 + p.unit[HuSeq].v[1], p.unit[HuSeq].v[3]);
        if (!getenv("DRUMATIC_HITS")) check(hits >= (p.unit[HuSeq].v[0] == 0 ? 2 : 4), name + ": it hits (" + std::to_string(hits) + ")");
      }
    printf("DRUMATIC recipes: rms %.3f .. %.3f; worst cpu %.2f%% (%s)\n", lo, hi, cpuMax * 100, holosDrumRecipeName(worst));
  }
  // ---- STOP: no more hits, every tail rings out as it would, then the rack falls quiet (and starts again)
  {
    int echoes = 0, rang = 0, hitsAfter = 0, loud = 0, quietBy = 0, woke = 0, all = 0;
    for (int r = 0; r < holosDrumRecipes(); ++r)
      for (int k = 0; k < 2; ++k) {
        HolosPatch p;holosDrawDrum(p, 7100 + uint32_t(r * 17 + k), r, -1);
        bool echo = false;for (int u = HuStageA; u <= HuStageC; ++u) echo |= p.unit[size_t(u)].kind == HkTape || p.unit[size_t(u)].kind == HkDiffuse;
        auto rack = HolosRack::make(p, 0, 2, 1);
        HolosCtx c;c.running = true;c.trim = 1;c.bpm = 132;
        std::vector<float> o(512);
        long i = 0;
        for (; i < 44100 * 3 / 256; ++i) { c.frame = double(i) * 256; rack->render(p, c, o.data(), 256); }
        c.running = false;
        double tail = 0;float last = 1;
        for (long j = 0; j < 44100L * 26 / 256; ++j, ++i) {
          c.frame = double(i) * 256; rack->render(p, c, o.data(), 256);
          hitsAfter += rack->signal().hits;
          const double t = double(j) * 256 / 44100;
          float pk = 0;for (float x : o) pk = std::max(pk, std::fabs(x));
          if (t > .6 && t < 1.2) tail += pk;
          if (t > 25) last = std::max(j == 44100L * 25 / 256 + 1 ? 0.f : last, pk);
          if (pk > 1.f) ++loud;
        }
        ++all;
        if (echo) { ++echoes; rang += tail > 1e-3; }
        quietBy += last == 0;
        c.running = true;int hits = 0;
        for (long j = 0; j < 44100L * 2 / 256; ++j, ++i) { c.frame = double(i) * 256; rack->render(p, c, o.data(), 256); hits += rack->signal().hits; }
        woke += hits > 0;
      }
    printf("stop: %d of %d echoing racks rang on, %d of %d quiet by 25 s\n", rang, echoes, quietBy, all);
    check(hitsAfter == 0, "stopped: no more hits");
    check(echoes >= 4 && rang * 10 >= echoes * 7, "stopped: an echo or a room rings on past the old cut (" + std::to_string(rang) + " of " + std::to_string(echoes) + ")");
    check(loud == 0 && quietBy == all, "and falls quiet in the end (" + std::to_string(quietBy) + " of " + std::to_string(all) + ")");
    check(woke == all, "and starts again");
  }
  // ---- on the clock: every hit of a straight pattern falls on a sixteenth
  {
    HolosPatch p;holosDrawDrum(p, 3, holosDrumRecipeOfRole(DrumKick, 3), -1);
    p.unit[HuSeq].v[7] = 0;   // (CHAOS off: nothing pushed off the grid... a ratchet still divides a sixteenth)
    auto rack = HolosRack::make(p, 0, 2, 1);
    HolosCtx c;c.running = true;c.trim = 1;c.bpm = 120;c.swing = 0;
    std::vector<float> o(512);int hits = 0, off = 0;
    const double sixteenth = 60.0 / 120 / 4 * 44100;
    for (int i = 0; i < 44100 * 4 / 256; ++i) {
      c.frame = double(i) * 256;rack->render(p, c, o.data(), 256);
      const auto &s = rack->signal();
      for (int h = 0; h < s.hits; ++h) { ++hits; const double q = std::fmod(s.at[size_t(h)], sixteenth / 4); if (q > 40 && q < sixteenth / 4 - 40) ++off; }
    }
    check(hits >= 3 && off == 0, "the hits fall on the grid (" + std::to_string(off) + " of " + std::to_string(hits) + " off)");
  }
  // ---- CLOCK and DIRECTION: 2X plays twice the steps; REVERSE walks them backwards (the same hits, another order)
  {
    DrumaticState g;drumaticDrawKit(g, 31);
    for (auto &r : g.row) r.playing = false;
    auto &r = g.row[0];
    auto count = [&](int clock, int direction) {
      r.clock = clock; r.direction = direction; r.playing = true;
      DrumaticAudio a;auto racks = racksOf(g);a.submit(g, racks);
      std::vector<float> o(512);int hits = 0;float last = 0;
      for (int i = 0; i < 44100 * 4 / 256; ++i) { a.render(o.data(), 256); DrumaticState s; a.report(s); if (s.hit[0] > last + .2f) ++hits; last = s.hit[0]; }
      return hits;
    };
    const int one = count(3, 0), two = count(4, 0), back = count(3, 1);
    printf("CLOCK 1X %d hits, 2X %d, REVERSE %d\n", one, two, back);
    check(one > 2 && two > one * 3 / 2, "CLOCK 2X: about twice the hits");
    check(back > 0, "REVERSE plays");
  }
  // ---- a FOLLOW answers its row
  {
    DrumaticState g;drumaticDrawKit(g, 77);
    for (auto &r : g.row) { r.playing = false; r.reverb = 0; r.delay = 0; }
    auto &lead = g.row[0], &f = g.row[1];
    holosDrawDrum(f.hol, 5, holosDrumRecipeOfRole(DrumHats, 5), 1);
    f.hol.unit[HuSeq] = HolosModule{};f.hol.unit[HuSeq].kind = HkFollow;
    { auto &m = f.hol.unit[HuSeq];m.v[0] = 0;m.v[1] = 2;m.v[2] = 3;m.v[3] = 1000;m.v[4] = 0;m.v[5] = 0;m.v[6] = 450;m.v[7] = 400;m.v[8] = 0; }
    holosCheck(f.hol);
    check(drumaticListensTo(f) == 1u, "the FOLLOW listens to row 1");
    lead.playing = f.playing = true;
    DrumaticAudio a;auto racks = racksOf(g);a.submit(g, racks);
    int heard = 0;std::vector<float> o(512);
    for (int i = 0; i < 44100 * 3 / 256; ++i) { a.render(o.data(), 256); DrumaticState s; a.report(s); if (s.hit[1] > .5f) ++heard; }
    check(heard > 0, "row 2 answers row 1's hits");
  }
  // ---- the whole machine: eight rows on one clock, bounded, ringing out when stopped
  {
    DrumaticState g;drumaticDrawKit(g, 2026);
    g.playAll(true);
    DrumaticAudio a;auto racks = racksOf(g);a.submit(g, racks);
    const auto t0 = std::chrono::steady_clock::now();
    auto out = run(a, 6);
    const double cpu = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count() / 6;
    double sum = 0;float peak = 0;bool finite = true;
    for (size_t i = 44100 * 2; i < out.size(); ++i) { finite &= std::isfinite(out[i]);sum += double(out[i]) * out[i];peak = std::max(peak, std::fabs(out[i])); }
    const double rms = std::sqrt(sum / double(out.size() - 44100 * 2));
    printf("DRUMATIC kit: rms %.3f, peak %.3f, cpu %.2f%%\n", rms, peak, cpu * 100);
    check(finite && peak <= .98f && rms > .02, "eight rows play, limited");
    DrumaticState s;a.report(s);check(s.beat > 10 && s.view[0].serial == 1, "the transport runs; the racks report");
    g.playAll(false);a.submit(g, racks);
    auto tail = run(a, 3);
    float late = 0;for (size_t i = size_t(44100 * 2.5) * 2; i < tail.size(); ++i) late = std::max(late, std::fabs(tail[i]));
    a.report(s);
    check(late < .02f && s.beat == 0, "stopped: it rings out and the transport goes back to the top");
  }
  // ---- X held: every new rhythm is another (other steps, length or division), and the lengths meet the bar
  {
    int same = 0, bar = 0, draws = 0, tripletOff = 0;
    for (int role = 0; role < DrumRoles; ++role) {
      HolosPatch p;holosDrawDrum(p, 100 + role, holosDrumRecipeOfRole(role, 9), role);
      std::set<std::string> seen;
      for (int k = 0; k < 40; ++k) {
        const HolosModule was = p.unit[HuSeq];
        holosDrawRhythm(p, 7000 + k * 31 + role, role);
        const auto &s = p.unit[HuSeq];
        int la = 0, lb = 0;const uint32_t ha = holosPatternHits(was, &la), hb = holosPatternHits(s, &lb);
        if (s.kind == HkPattern && was.kind == HkPattern && la == lb && ha == hb && s.v[0] == was.v[0]) ++same;
        if (s.kind == HkPattern) {
          ++draws;const int len = 3 + s.v[1];
          if (len % 4 == 0 || len % 3 == 0) ++bar;
          if ((s.v[0] == 2 || s.v[0] == 4) && len % 3) ++tripletOff;
          seen.insert(std::to_string(len) + "/" + std::to_string(s.v[0]) + "/" + std::to_string(hb));
        }
      }
      check(seen.size() >= 15, std::string(holosDrumRoleName(role)) + ": forty new rhythms, many different (" + std::to_string(seen.size()) + ")");
    }
    printf("rhythms: %d of %d meet the bar, %d triplets off it, %d repeated\n", bar, draws, tripletOff, same);
    check(same == 0, "X held never gives the same rhythm again");
    check(bar * 100 >= draws * 80, "most lengths meet the bar (polymeters now and then)");
  }
  // ---- the LFOs keep time: locked to the transport, a row started late in step with the others
  {
    DrumaticState g;drumaticDrawKit(g, 31);g.tempo = 120;
    for (int k : {0, 1}) { auto &r = g.row[size_t(k)];r.lfo[0].shape = GLfoSine;r.lfo[0].phase = 0;r.lfoDiv[0] = 6; }   // 1/4
    g.row[0].playing = true;
    DrumaticAudio a;auto racks = racksOf(g);a.submit(g, racks);
    std::vector<float> o(512);DrumaticState s;float worst = 0, apart = 0;
    for (int i = 1; i <= 400; ++i) {
      if (i == 150) { g.row[1].playing = true;a.submit(g, racks); }
      a.render(o.data(), 256);a.report(s);
      const float want = granolaLfoValue(GLfoSine, double(i - 1) * 256 / 22050.0, 0, 0);
      worst = std::max(worst, std::fabs(s.lfoNow[0][0] - want));
      if (i > 152) apart = std::max(apart, std::fabs(s.lfoNow[1][0] - s.lfoNow[0][0]));
    }
    check(worst < .01f, "an LFO of 1/4 cycles on the beat (" + std::to_string(worst) + ")");
    check(apart < .01f, "a row started late: its LFO in step with the first's");
    check(holosSyncName(holosSyncOfKnob(1)) == std::string("1/16") && holosSyncName(holosSyncOfHz(.5f)) == std::string("1 BAR"), "the divisions");
    HolosModule lfo;lfo.kind = HkLfo;check(holosParamText(lfo, 0, 1000, true) == "1/16", "a rack's LFO RATE reads as a division in DRUMATIC");
  }
  // ---- the controls
  {
    Editor e;e.openDrumatic();auto &g = *e.drumatic;
    check(e.drumaticMode && e.page == Page::DrumaticRow && g.kit, "DRUMATIC opens on its first kit");
    for (int k = 0; k < DrumaticRows; ++k) check(holosDrumRecipeRole(g.row[size_t(k)].hol.recipe) == k % DrumRoles && !g.row[size_t(k)].name.empty(), "the kit: a row of each role, in order");
    for (int k = 0; k < DrumaticRows; ++k) check(!(drumaticListensTo(g.row[size_t(k)]) >> k & 1), "no row listens to itself");
    for (const auto &row : g.row) check(row.reverb == 0, "every row's REVERB send starts at 0");
    auto &r = g.row[0];
    const HolosPatch was = r.hol;
    e.action(Action::RandomizeColumn);
    check(r.hol.unit[HuVoice].kind == was.unit[HuVoice].kind && r.hol.unit[HuVoice].v == was.unit[HuVoice].v && !holEq(r.hol, was) && e.noticeDetail == "NEW RHYTHM", "X held: a new rhythm, the voice kept");
    const HolosPatch rhythm = r.hol;const uint64_t b0 = r.build;
    e.shift2 = true;e.action(Action::RandomizeColumn);e.shift2 = false;
    check(r.hol.unit[HuSeq].kind == rhythm.unit[HuSeq].kind && r.hol.unit[HuSeq].v == rhythm.unit[HuSeq].v && r.hol.recipe == rhythm.recipe && !holEq(r.hol, rhythm) && e.noticeDetail == "VARIATION",
          "FUNC + X held: a variation of the tone, the rhythm and the recipe kept");
    (void)b0;
    r.reverb = .3f;   // the performer's REVERB send
    const uint64_t b1 = r.build;
    e.shift = true;e.action(Action::RandomizeColumn);e.shift = false;
    check(r.build != b1 && r.hol.family == 1 && e.noticeDetail == r.name, "SHIFT + X held: a whole new row");
    check(r.reverb == .3f, "a new draw keeps the REVERB send");
    e.action(Action::Play);check(r.playing, "PLAY: the row");
    e.shift = true;e.action(Action::Play);e.shift = false;check(!g.anyPlaying(), "SHIFT + PLAY: every row (any playing: all stop)");
    e.action(Action::NextTrack);check(g.selected == 1, "F2: the next row");
    e.action(Action::TrackSettings);check(e.page == Page::DrumaticSettings, "B: ROW SETTINGS");
    { const int rec = g.row[1].hol.recipe;g.setting = DsRecipe;e.action(Action::Right);check(g.row[1].hol.recipe == (rec + 1) % holosDrumRecipes(), "RECIPE: the next recipe's row"); }
    g.setting = DsTune;e.action(Action::Right);check(g.row[1].tune == 1, "TUNE");
    e.shift = true;e.action(Action::NextTrack);e.shift = false;check(drumaticRowTab(g.setting) == 1 && g.setting == DsClock, "SHIFT + F2: the RHYTHM tab");
    e.action(Action::Right);check(g.row[1].clock == 4, "CLOCK: 2X");
    g.setting = DsDirection;e.action(Action::Right);check(g.row[1].direction == 1 && e.noticeDetail == "REVERSE", "DIRECTION: the TRACKER's walks");
    if (g.row[1].hol.unit[HuSeq].kind == HkPattern) { const int v = g.row[1].hol.unit[HuSeq].v[1];g.setting = DsLength;e.action(Action::Left);check(g.row[1].hol.unit[HuSeq].v[1] == std::max(0, v - 1), "LENGTH: the SEQ's steps"); }
    g.setting = DsSwing;e.action(Action::Right);check(g.row[1].swing == 0, "SWING: from the session's to its own");
    g.row[1].clock = 3;g.row[1].direction = 0;g.row[1].swing = -1;
    e.shift = true;e.action(Action::NextTrack);e.shift = false;check(drumaticRowTab(g.setting) == 2, "and the MIX tab");
    e.action(Action::TrackSettings);check(e.page == Page::DrumaticRow, "B again: back to the row");
    e.action(Action::ColumnSettings);check(e.page == Page::DrumaticLfo, "A: the LFOs");
    g.lfoRow = -1;e.action(Action::Enter);check(g.row[1].hasLfos(), "the die rolls them");
    e.action(Action::ColumnSettings);
    e.action(Action::Master);check(e.page == Page::LifebloodField && g.lifeblood && e.lbInputs == DrumaticRows, "Y: LIFEBLOOD over the eight rows");
    e.action(Action::Back);check(e.page == Page::DrumaticRow, "BACK: the row");
    e.action(Action::Mixer);check(e.page == Page::DrumaticMixer, "FUNC + bottom-middle: the MIXER");
    e.action(Action::Mixer);
    // the rack: SHIFT + LEFT / RIGHT a module, UP / DOWN a knob, RIGHT turns it
    { g.holRow[1] = 0;g.holPanel[1] = HuVoice;auto &m = g.row[1].hol.unit[HuVoice];int kn[16];holosShown(m, kn);
      g.holCell[1][HuVoice] = 0;const int p = kn[0];m.v[size_t(p)] = 500;e.action(Action::Right);
      check(m.v[size_t(p)] > 500 && e.notice == holosParamName(m, p), "RIGHT turns the knob");
      e.shift = true;e.action(Action::Left);e.shift = false;check(g.holPanel[1] == HuSeq, "SHIFT + LEFT: the module before"); }
    { g.holPanel[1] = HuVoice;const HolosPatch w = g.row[1].hol;e.action(Action::LockParams);const auto &h = g.row[1].hol;
      bool kept = h.unit[HuVoice].kind == w.unit[HuVoice].kind && h.unit[HuVoice].v != w.unit[HuVoice].v && e.noticeDetail == "RANDOM";
      for (int u = 0; u < HolosUnits; ++u) if (u != HuVoice && u < HuMod1) kept &= h.unit[size_t(u)].v == w.unit[size_t(u)].v;
      check(kept, "SHIFT + B held: the VOICE's values drawn anew, its kind and the other modules kept");
      e.page = Page::DrumaticSettings;const HolosPatch w2 = g.row[1].hol;e.action(Action::LockParams);
      check(g.row[1].hol.unit[HuVoice].v == w2.unit[HuVoice].v, "only on the ROW page");e.page = Page::DrumaticRow; }
    // snapshots
    e.action(Action::Patterns);check(e.page == Page::DrumaticSnapshots, "bottom-middle: SNAPSHOTS");
    g.playAll(false);g.row[0].playing = g.row[3].playing = g.row[6].playing = true;g.row[4].mute = true;g.row[5].solo = true;
    g.snapshotSlot = 3;e.action(Action::SavePattern);check(g.stored[3], "hold: stored");
    const auto playedThen = [&](const DrumaticState &s) { for (int k = 0; k < DrumaticRows; ++k) if (s.row[size_t(k)].playing != (k == 0 || k == 3 || k == 6)) return false; return s.row[4].mute && s.row[5].solo; };
    const HolosPatch kept = g.row[0].hol;const int tempo = g.tempo;
    drumaticDrawRow(g, 0, 999, -1);g.tempo = 180;g.playAll(true);g.row[0].playing = false;g.row[4].mute = false;g.row[5].solo = false;
    e.action(Action::LoadPattern);check(holEq(g.row[0].hol, kept) && g.tempo == tempo, "tap: the machine as it was stored");
    check(playedThen(g), "its PLAY, MUTE and SOLO too: rows start and stop as they were");
    g.playAll(false);e.action(Action::LoadPattern);check(playedThen(g), "from a stopped machine as well");
    g.playAll(false);
    e.action(Action::Enter);check(e.page == Page::DrumaticSessionSettings, "ENTER: SESSION SETTINGS");
    g.settingsField = 0;e.action(Action::Right);check(g.tempo == tempo + 1, "TEMPO");
    // sessions
    const auto dir = std::filesystem::temp_directory_path() / "drumatic-tests";
    std::filesystem::remove_all(dir);
    std::string err;
    g.row[2].mute = true;g.row[5].pan = -.4f;g.swing = 30;
    check(saveDrumatic(g, *e.drumaticLifeblood, dir.string(), 4, err), "a session saves: " + err);
    check(scanDrumatic(dir.string())[4] == 1, "and is found");
    DrumaticState back;LifebloodSession net;
    check(loadDrumatic(back, net, dir.string(), 4, err), "and loads: " + err);
    bool same = back.tempo == g.tempo && back.swing == 30 && back.row[2].mute && std::fabs(back.row[5].pan + .4f) < 1e-5f && back.stored[3] && back.lifeblood == g.lifeblood;
    for (int k = 0; k < DrumaticRows; ++k) same &= holEq(back.row[size_t(k)].hol, g.row[size_t(k)].hol) && back.row[size_t(k)].name == g.row[size_t(k)].name && back.row[size_t(k)].mod == g.row[size_t(k)].mod;
    same &= holEq(back.snapshots[3].row[0].hol, kept);
    same &= back.snapshots[3].play && !back.anyPlaying();
    for (int k = 0; k < DrumaticRows; ++k) same &= back.snapshots[3].row[size_t(k)].playing == (k == 0 || k == 3 || k == 6);
    { auto t = back;drumaticRecallSnapshot(t, 3, nullptr);same &= playedThen(t);
      t = back;t.snapshots[3].play = false;t.row[1].playing = true;drumaticRecallSnapshot(t, 3, nullptr);same &= t.row[1].playing && !t.row[0].playing; }
    check(same, "the session holds the machine and its snapshots");
    std::filesystem::remove_all(dir);
  }
  // ================= BDSM: every row a Metal Fetishist
  {
    check(bdsmRecipes() >= 48, "four dozen BDSM recipes");
    { std::set<std::string> names;for (int r = 0; r < bdsmRecipes(); ++r) names.insert(bdsmRecipeName(r));check(int(names.size()) == bdsmRecipes(), "every BDSM recipe its own name"); }
    std::array<int, DrumRoles> roles{};
    for (int r = 0; r < bdsmRecipes(); ++r) ++roles[size_t(bdsmRecipeRole(r))];
    for (int k = 0; k < DrumRoles; ++k) check(roles[size_t(k)] >= 6, std::string("six BDSM recipes of ") + holosDrumRoleName(k));
    BdsmPatch a, b;bdsmDraw(a, 77, -1);bdsmDraw(b, 77, -1);check(a.v == b.v && a.seed == b.seed && a.recipe == b.recipe, "a BDSM draw is the same for a seed");
    // every recipe: audible, bounded, hitting on the clock, cheap
    double cpuMax = 0;
    for (int r = 0; r < bdsmRecipes(); ++r) {
      BdsmPatch p;bdsmDraw(p, 300 + uint32_t(r), r);
      check(p.recipe == r, "a recipe draws its own");
      BdsmVoice v;BdsmCtx c;c.running = true;c.bpm = 132;
      std::vector<float> o(256);double sum = 0;float peak = 0;bool finite = true;int hits = 0;long n = 0, zc = 0;float last = 0;
      const auto t0 = std::chrono::steady_clock::now();
      for (int i = 0; i < 44100 * 4 / 256; ++i) {
        c.frame = double(i) * 256;
        v.render(p, c, o.data(), 256);hits += v.sig.hits;
        for (float x : o) { finite &= std::isfinite(x); sum += double(x) * x; peak = std::max(peak, std::fabs(x)); ++n; if (std::fabs(x) > .01f) { zc += (x > 0) != (last > 0); last = x; } }
      }
      const double us = std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t0).count() / (44100 * 4 / 256);
      cpuMax = std::max(cpuMax, us);
      const double rms = std::sqrt(sum / double(n));
      const std::string name = bdsmRecipeName(r);
      if (getenv("BDSM_LEVELS")) printf("%-14s %-8s rms %.3f peak %.3f hits %3d zc/s %6ld %.1f us\n", name.c_str(), holosDrumRoleName(bdsmRecipeRole(r)), rms, peak, hits, zc / 4, us);
      check(finite && peak <= 1.f, name + ": bounded");
      check(rms > .01, name + ": audible (" + std::to_string(rms) + ")");
      check(hits >= 2, name + ": it hits");
    }
    printf("BDSM: costliest voice %.1f us a 256-frame block\n", cpuMax);
    check(cpuMax < 120, "a BDSM voice is cheap");
    // the clock: every hit on a step of its TEMPO (X1: the sixteenths)
    {
      BdsmPatch p;bdsmDraw(p, 5, 0);bdsmSet(p, BpTempo, 3);bdsmSet(p, BpSkips, 0);bdsmSet(p, BpSteps, 3);
      BdsmVoice v;BdsmCtx c;c.running = true;c.bpm = 120;std::vector<float> o(256);
      const double sixteenth = 44100 * 60.0 / 120 / 4;int hits = 0;bool onGrid = true;
      for (int i = 0; i < 44100 * 2 / 256; ++i) { c.frame = double(i) * 256; v.render(p, c, o.data(), 256);
        for (int h = 0; h < v.sig.hits; ++h) { ++hits; const double q = v.sig.at[size_t(h)] / sixteenth; onGrid &= std::fabs(q - std::round(q)) * sixteenth < 1.5; } }
      check(onGrid && hits == 16, "SKIPS 0: a hit on every sixteenth (" + std::to_string(hits) + ")");
      bdsmSet(p, BpTempo, 5);BdsmVoice w;hits = 0;
      for (int i = 0; i < 44100 * 2 / 256; ++i) { c.frame = double(i) * 256; w.render(p, c, o.data(), 256); hits += w.sig.hits; }
      check(hits == 64, "X4: four times the steps (" + std::to_string(hits) + ")");
      bdsmSet(p, BpSkips, BdsmKnob);BdsmVoice z;hits = 0;
      for (int i = 0; i < 44100 * 2 / 256; ++i) { c.frame = double(i) * 256; z.render(p, c, o.data(), 256); hits += z.sig.hits; }
      check(hits == 0, "SKIPS full: silence");
      bdsmSet(p, BpCable1, BcClockTrigger);BdsmVoice t;hits = 0;
      for (int i = 0; i < 44100 * 2 / 256; ++i) { c.frame = double(i) * 256; t.render(p, c, o.data(), 256); hits += t.sig.hits; }
      check(hits == 64, "CLOCK > TRIG: every step struck, skips or not");
    }
    // the looper: a loop repeats; a shorter one keeps its head and throws the rest away; OFF runs free
    {
      BdsmPatch p;bdsmDraw(p, 11, 4);bdsmSet(p, BpTempo, 3);bdsmSet(p, BpSkips, 500);bdsmSet(p, BpSteps, 3);   // 8 steps
      BdsmVoice v;BdsmCtx c;c.running = true;c.bpm = 120;std::vector<float> o(256);
      const double sixteenth = 44100 * 60.0 / 120 / 4;std::vector<int> steps;
      for (int i = 0; i < 44100 * 4 / 256; ++i) { c.frame = double(i) * 256; v.render(p, c, o.data(), 256);
        for (int h = 0; h < v.sig.hits; ++h) steps.push_back(int(std::lround(v.sig.at[size_t(h)] / sixteenth))); }
      uint32_t first = 0, second = 0;
      for (int s : steps) { if (s < 8) first |= 1u << s; else if (s < 16) second |= 1u << (s - 8); }
      check(first && first == second && first == bdsmHits(p), "STEPS 8: the loop repeats, as its steps say");
      bdsmSet(p, BpSteps, 5);const uint32_t sixteen = bdsmHits(p);
      bdsmSet(p, BpSteps, 2);const uint32_t four = bdsmHits(p);
      check(four == (sixteen & 0xf), "a shorter loop keeps its head");
      bdsmSet(p, BpSteps, 5);const uint32_t again = bdsmHits(p);
      check((again & 0xf) == (sixteen & 0xf) && again != sixteen, "and a longer one again: new steps after it");
      bdsmSet(p, BpSteps, 0);check(bdsmLoopLength(p) == 0 && bdsmParamText(p, BpSteps) == "OFF", "OFF");
      bdsmSet(p, BpAltSteps, 1);bdsmSet(p, BpSteps, 1);check(bdsmLoopLength(p) == 3, "ALT STEPS: 3, 5, 7 ..");
    }
    // the TRIGGER button strikes it stopped; STOP lets it ring out
    {
      BdsmPatch p;bdsmDraw(p, 9, 2);bdsmSet(p, BpDecay, 700);
      BdsmVoice v;BdsmCtx c;std::vector<float> o(256);float peak = 0;
      for (int i = 0; i < 40; ++i) { if (i == 2) c.trigger = 1; v.render(p, c, o.data(), 256); for (float x : o) peak = std::max(peak, std::fabs(x)); }
      check(peak > .05f, "TRIGGER: struck while stopped");
      c.running = true;
      for (int i = 0; i < 20; ++i) { c.frame = i * 256.0; v.render(p, c, o.data(), 256); }
      c.running = false;float soon = 0, late = 0;
      for (int i = 0; i < 44100 * 4 / 256; ++i) { v.render(p, c, o.data(), 256); for (float x : o) (i < 8 ? soon : late) = std::max(i < 8 ? soon : late, std::fabs(x)); if (i < 300) late = 0; }
      check(soon > .01f && late < .001f, "STOP: the decay rings out, then silence");
    }
    // X held: always another rhythm
    {
      BdsmPatch p;bdsmDraw(p, 21, 0);int repeats = 0;
      for (int i = 0; i < 200; ++i) { int l0 = 0, l1 = 0;const uint32_t h0 = bdsmHits(p, &l0);bdsmDrawRhythm(p, 1000 + uint32_t(i));const uint32_t h1 = bdsmHits(p, &l1);
        repeats += h0 == h1 && l0 == l1;check(h1 != 0 && l1 > 0, "a new rhythm hits, in a loop"); }
      check(repeats == 0, "X held never repeats a rhythm");
      BdsmPatch q = p;bdsmVary(q, 3, .9f);int l = 0, lq = 0;
      check(bdsmHits(q, &lq) == bdsmHits(p, &l) && l == lq && q.v != p.v && q.recipe == p.recipe, "FUNC + X: the tone varied, the rhythm kept");
    }
    // SHIFT + B held: one section drawn anew, the rest kept; every draw sounds; the SEQUENCER another rhythm
    {
      int silent = 0, loud = 0, sameRhythm = 0, outside = 0;
      for (int i = 0; i < 240; ++i) {
        const int section = i % BdsmSections;
        BdsmPatch p;bdsmDraw(p, 500 + uint32_t(i), -1);
        const BdsmPatch was = p;int l0 = 0;const uint32_t h0 = bdsmHits(p, &l0);
        bdsmDrawSection(p, section, 9000 + uint32_t(i));
        int in[8];const int n = bdsmSectionControls(section, in);
        for (int k = 0; k < BdsmParams; ++k) if (p.v[size_t(k)] != was.v[size_t(k)] && std::find(in, in + n, k) == in + n) ++outside;
        if (section == 4) { int l1 = 0;const uint32_t h1 = bdsmHits(p, &l1);sameRhythm += l0 && l1 == l0 && h1 == h0; }
        if (section != 4 && section != 5 && p.seed != was.seed) ++outside;
        BdsmVoice v;BdsmCtx c;c.running = true;c.bpm = 132;std::vector<float> o(256);double sum = 0;float peak = 0;long m = 0;
        for (int b = 0; b < 44100 * 3 / 256; ++b) { c.frame = double(b) * 256;v.render(p, c, o.data(), 256);for (float x : o) { sum += double(x) * x;peak = std::max(peak, std::fabs(x));++m; } }
        const double rms = std::sqrt(sum / double(m));
        silent += rms < .005;loud += !(peak <= 1.f);
        if (getenv("BDSM_LEVELS") && rms < .01) printf("quiet section draw %d (%s, %s): rms %.4f\n", i, bdsmSectionName(section), bdsmRecipeName(was.recipe), rms);
      }
      check(outside == 0, "SHIFT + B held: only the section's controls change");
      check(sameRhythm == 0, "SHIFT + B held on the SEQUENCER: another rhythm");
      check(loud == 0, "a section draw stays bounded");
      check(silent <= 2, "a section draw sounds (" + std::to_string(silent) + " silent of 240)");
    }
    // the whole machine as BDSM: eight voices on one clock
    {
      DrumaticState g;drumaticDrawKit(g, 2026);
      drumaticSetEngine(g, DeBdsm, 77);
      for (int k = 0; k < DrumaticRows; ++k) check(g.row[size_t(k)].bd.seed && bdsmRecipeRole(g.row[size_t(k)].bd.recipe) == k % DrumRoles, "ENGINE BDSM: a kit of a row of each role");
      g.playAll(true);
      DrumaticAudio a;auto racks = racksOf(g);a.submit(g, racks);
      const auto t0 = std::chrono::steady_clock::now();
      auto out = run(a, 6);
      const double cpu = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count() / 6;
      double sum = 0;float peak = 0;bool finite = true;
      for (size_t i = 44100 * 2; i < out.size(); ++i) { finite &= std::isfinite(out[i]);sum += double(out[i]) * out[i];peak = std::max(peak, std::fabs(out[i])); }
      const double rms = std::sqrt(sum / double(out.size() - 44100 * 2));
      printf("BDSM kit: rms %.3f, peak %.3f, cpu %.2f%%\n", rms, peak, cpu * 100);
      check(finite && peak <= .98f && rms > .02, "eight BDSM rows play, limited");
      DrumaticState s;a.report(s);check(s.view[0].drumLength > 0 && s.beat > 10, "the plates read BDSM's loops");
      drumaticSetEngine(g, DeHolos, 1);a.submit(g, racks);auto back = run(a, 1);
      float p2 = 0;for (float x : back) p2 = std::max(p2, std::fabs(x));check(p2 > .01f && p2 <= .98f, "and back to HOLOS, its rows kept");
    }
    // the controls, the session and the snapshots
    {
      Editor e;e.openDrumatic();auto &g = *e.drumatic;
      e.action(Action::Patterns);e.action(Action::Enter);check(e.page == Page::DrumaticSessionSettings, "SESSION SETTINGS");
      g.settingsTab = DtEngine;e.action(Action::Right);check(g.engine == DeBdsm && g.row[0].bd.seed, "ENGINE: BDSM, a kit drawn");
      e.action(Action::Cancel);check(e.page == Page::DrumaticRow, "back to the row");
      auto &r = g.row[0];
      g.bdSection[0] = 0;g.bdCell[0][0] = 1;r.bd.v[BpPitch] = 500;e.action(Action::Right);check(r.bd.v[BpPitch] > 500 && e.notice == "PITCH", "RIGHT turns PITCH");
      e.shift = true;e.action(Action::Right);e.shift = false;check(g.bdSection[0] == 1, "SHIFT + RIGHT: the next section");
      e.shift = true;e.action(Action::Down);e.shift = false;check(g.bdSection[0] == 4, "SHIFT + DOWN: the row of sections below");
      const uint32_t t = r.bdTrigger;e.action(Action::Enter);check(r.bdTrigger == t + 1, "ENTER: the TRIGGER button");
      { const BdsmPatch w = r.bd;g.bdSection[0] = 1;e.action(Action::LockParams);
        bool kept = true;for (int k = 0; k < BdsmParams; ++k) if (bdsmSectionOf(k) != 1) kept &= r.bd.v[size_t(k)] == w.v[size_t(k)];
        check(kept && r.bd.v != w.v && e.notice == "FILTER" && e.noticeDetail == "RANDOM", "SHIFT + B held: the FILTER drawn anew, the rest kept");
        g.bdSection[0] = 4; }
      const BdsmPatch was = r.bd;
      e.action(Action::RandomizeColumn);check(r.bd.seed != was.seed && e.noticeDetail == "NEW RHYTHM", "X held: a new rhythm");
      e.shift = true;e.action(Action::RandomizeColumn);e.shift = false;check(e.noticeDetail == drumaticRowName(r, DeBdsm), "SHIFT + X: a whole voice");
      e.action(Action::TrackSettings);g.setting = DsClock;check(drumaticSettingName(DsClock, g.engine) == std::string("TEMPO"), "RHYTHM: CLOCK is the TEMPO");
      { const int t0 = r.bd.v[BpTempo];e.action(e.page == Page::DrumaticSettings ? Action::Right : Action::Right);check(r.bd.v[BpTempo] == std::min(t0 + 1, BdsmTempos - 1), "TEMPO from ROW SETTINGS"); }
      e.action(Action::TrackSettings);
      g.snapshotSlot = 2;drumaticStoreSnapshot(g, 2, nullptr);
      const BdsmPatch kept = r.bd;
      drumaticSetEngine(g, DeHolos, 3);drumaticDrawRow(g, 0, 5, -1);
      drumaticRecallSnapshot(g, 2, nullptr);check(g.engine == DeBdsm && r.bd.v == kept.v && r.bd.seed == kept.seed, "a snapshot holds the engine and the voices");
      const auto dir = std::filesystem::temp_directory_path() / "drumatic-bdsm-tests";
      std::filesystem::remove_all(dir);std::string err;
      r.bd.gen[3] = 7;
      check(saveDrumatic(g, *e.drumaticLifeblood, dir.string(), 1, err), "a BDSM session saves: " + err);
      DrumaticState back;LifebloodSession net;
      check(loadDrumatic(back, net, dir.string(), 1, err), "and loads: " + err);
      bool same = back.engine == DeBdsm && back.snapshots[2].engine == DeBdsm;
      for (int k = 0; k < DrumaticRows; ++k) { const auto &x = back.row[size_t(k)].bd, &y = g.row[size_t(k)].bd; same &= x.v == y.v && x.seed == y.seed && x.gen == y.gen && x.recipe == y.recipe; }
      check(same, "the session holds the engine, every voice and its loop");
      std::filesystem::remove_all(dir);
    }
  }
  // ================= GLEETCH: every row an Ephemere part
  {
    check(gleetchRecipes() >= 48, "four dozen GLEETCH recipes");
    { std::set<std::string> names;for (int r = 0; r < gleetchRecipes(); ++r) names.insert(gleetchRecipeName(r));check(int(names.size()) == gleetchRecipes(), "every GLEETCH recipe its own name"); }
    std::array<int, DrumRoles> roles{};
    for (int r = 0; r < gleetchRecipes(); ++r) ++roles[size_t(gleetchRecipeRole(r))];
    for (int k = 0; k < DrumRoles; ++k) check(roles[size_t(k)] >= 6, std::string("six GLEETCH recipes of ") + holosDrumRoleName(k));
    GleetchPatch a, b;gleetchDraw(a, 77, -1);gleetchDraw(b, 77, -1);check(a.v == b.v && a.range == b.range && a.seed == b.seed && a.recipe == b.recipe, "a GLEETCH draw is the same for a seed");
    // the knobs stand on Ephemere's laws
    { GleetchPatch p;gleetchSet(p, GpCarrier, 1000);check(std::fabs(gleetchRealOf(GpCarrier, 1000) - 3000) < 1 && std::fabs(gleetchRealOf(GpCutoff, 0) - 40) < .1f, "CARRIER to 3 kHz, CUTOFF from 40 Hz");
      check(gleetchParamText(p, GpCarrier) == "3.00 KHZ" && std::fabs(gleetchLevelDb(1000) - 12) < .01f, "the knobs read in their units"); }
    // every recipe: audible, bounded, hitting on the clock, cheap
    double cpuMax = 0;int ranged = 0;
    for (int r = 0; r < gleetchRecipes(); ++r) {
      GleetchPatch p;gleetchDraw(p, 300 + uint32_t(r), r);
      check(p.recipe == r, "a recipe draws its own");
      for (int k : GleetchRangedParams) ranged += p.range[size_t(k)] != 0;
      GleetchVoice v;GleetchCtx c;c.running = true;c.bpm = 132;
      std::vector<float> o(256);double sum = 0;float peak = 0;bool finite = true;int hits = 0;long n = 0;
      const auto t0 = std::chrono::steady_clock::now();
      for (int i = 0; i < 44100 * 4 / 256; ++i) {
        c.frame = double(i) * 256;
        v.render(p, c, o.data(), 256);hits += v.sig.hits;
        for (float x : o) { finite &= std::isfinite(x); sum += double(x) * x; peak = std::max(peak, std::fabs(x)); ++n; }
      }
      const double us = std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t0).count() / (44100 * 4 / 256);
      cpuMax = std::max(cpuMax, us);
      const double rms = std::sqrt(sum / double(n));
      const std::string name = gleetchRecipeName(r);
      if (getenv("GLEETCH_LEVELS")) printf("%-14s %-8s rms %.3f peak %.3f hits %3d %.1f us\n", name.c_str(), holosDrumRoleName(gleetchRecipeRole(r)), rms, peak, hits, us);
      check(finite && peak <= 1.f, name + ": bounded");
      check(rms > .01, name + ": audible (" + std::to_string(rms) + ")");
      check(hits >= 2, name + ": it hits");
    }
    printf("GLEETCH: costliest voice %.1f us a 256-frame block\n", cpuMax);
    check(cpuMax < 120, "a GLEETCH voice is cheap");
    check(ranged >= gleetchRecipes(), "the recipes carry RANDOM ranges (" + std::to_string(ranged) + ")");
    // the Euclidean loop: PULSES spread over STEPS, on the clock's grid
    {
      check(gleetchEuclid(16, 4, 0, 0) && gleetchEuclid(16, 4, 0, 4) && !gleetchEuclid(16, 4, 0, 2) && gleetchEuclid(16, 4, 1, 1), "PULSES 4 of 16: the four on the beat; ROTATE turns them");
      GleetchPatch p;gleetchDraw(p, 5, 0);gleetchSet(p, GpSteps, 14);gleetchSet(p, GpPulses, 16);gleetchSet(p, GpRotate, 0);gleetchSet(p, GpClock, 2);
      gleetchSet(p, GpTrigProb, 1000);gleetchSet(p, GpRatchet, 0);gleetchSet(p, GpGhost, 0);
      GleetchVoice v;GleetchCtx c;c.running = true;c.bpm = 120;std::vector<float> o(256);
      const double sixteenth = 44100 * 60.0 / 120 / 4;int hits = 0;bool onGrid = true;
      for (int i = 0; i < 44100 * 2 / 256; ++i) { c.frame = double(i) * 256; v.render(p, c, o.data(), 256);
        for (int h = 0; h < v.sig.hits; ++h) { ++hits; const double q = v.sig.at[size_t(h)] / sixteenth; onGrid &= std::fabs(q - std::round(q)) * sixteenth < 1.5; } }
      check(onGrid && hits == 16, "16 of 16 at 1/16: a hit on every sixteenth (" + std::to_string(hits) + ")");
      gleetchSet(p, GpClock, 4);GleetchVoice w;hits = 0;
      for (int i = 0; i < 44100 * 2 / 256; ++i) { c.frame = double(i) * 256; w.render(p, c, o.data(), 256); hits += w.sig.hits; }
      check(hits == 32, "1/32: twice the steps (" + std::to_string(hits) + ")");
      gleetchSet(p, GpTrigProb, 0);GleetchVoice z;hits = 0;
      for (int i = 0; i < 44100 * 2 / 256; ++i) { c.frame = double(i) * 256; z.render(p, c, o.data(), 256); hits += z.sig.hits; }
      check(hits == 0, "TRIG PROB 0: no hit passes");
      gleetchSet(p, GpTrigProb, 500);gleetchSet(p, GpMutate, 0);
      const GleetchHits h0 = gleetchHits(p);int passed = 0;for (int i = 0; i < 16; ++i) passed += h0.hits >> i & 1;
      bool repeats = true;for (int pass = 1; pass < 6; ++pass) for (int i = 0; i < 16; ++i) repeats &= (gleetchStepAt(p, i, pass).kind != GkRest) == bool(h0.hits >> i & 1);
      check(passed > 2 && passed < 14 && repeats, "TRIG PROB 50%: about half pass, the same ones every pass");
      gleetchSet(p, GpMutate, 1000);int moved = 0;for (int pass = 1; pass < 6; ++pass) for (int i = 0; i < 16; ++i) moved += (gleetchStepAt(p, i, pass).kind != GkRest) != bool(h0.hits >> i & 1);
      check(moved > 4, "MUTATE: each pass rolls them again");
    }
    // RANDOM: a ranged knob moves per hit, one way, and the loop repeats its moves
    {
      GleetchPatch p;gleetchDraw(p, 8, 0);for (auto &x : p.range) x = 0;
      gleetchSet(p, GpSteps, 14);gleetchSet(p, GpPulses, 16);gleetchSet(p, GpTrigProb, 1000);gleetchSet(p, GpRatchet, 0);gleetchSet(p, GpMutate, 0);gleetchSet(p, GpPoly, 0);
      gleetchSet(p, GpRelease, 300);gleetchSet(p, GpFilter, GfltLow);gleetchSet(p, GpCutoff, 300);gleetchSet(p, GpFilterEnv, 500);gleetchSet(p, GpFm, 0);gleetchSet(p, GpPitchDepth, 0);
      gleetchSet(p, GpTuned, 0);gleetchSet(p, GpCarrier, 1000);gleetchSet(p, GpDrive, 0);gleetchSet(p, GpFeedback, 0);
      auto loudness = [&](const GleetchPatch &q) {   // each sixteenth's energy over two bars
        GleetchVoice v;GleetchCtx c;c.running = true;c.bpm = 120;std::vector<float> o(256);std::vector<double> e(32);
        const double sixteenth = 44100 * 60.0 / 120 / 4;
        for (int i = 0; i < int(sixteenth * 32 / 256); ++i) { c.frame = double(i) * 256; v.render(q, c, o.data(), 256);
          for (int f = 0; f < 256; ++f) { const int s = int((c.frame + f) / sixteenth); if (s < 32) e[size_t(s)] += double(o[size_t(f)]) * o[size_t(f)]; } }
        return e; };
      const auto flat = loudness(p);
      p.range[GpCutoff] = 1000;const auto moved = loudness(p);
      double spread = 0, rep = 0;for (int i = 2; i < 16; ++i) { spread += std::fabs(moved[size_t(i)] - moved[size_t(i - 1)]); rep += std::fabs(moved[size_t(i)] - moved[size_t(i + 16)]); }
      double flatSpread = 0;for (int i = 2; i < 16; ++i) flatSpread += std::fabs(flat[size_t(i)] - flat[size_t(i - 1)]);
      check(spread > flatSpread * 4 + 1e-6, "CUTOFF's range: the hits differ from each other");
      check(rep < spread * .25, "and the loop's second pass plays the first's moves");
      GleetchPatch t = p;gleetchStepRange(t, GpCutoff, 1);check(t.range[GpCutoff] == 1000, "a range ends at +100%");
      gleetchStepRange(t, GpLevel, 1);check(t.range[GpLevel] == 0 && gleetchRangeText(t, GpCutoff) == "+100%", "LEVEL has none");
    }
    // the TRIGGER button strikes it stopped; STOP lets it ring out
    {
      GleetchPatch p;gleetchDraw(p, 9, 6);gleetchSet(p, GpRelease, 700);gleetchSet(p, GpReleaseSnap, 0);
      GleetchVoice v;GleetchCtx c;std::vector<float> o(256);float peak = 0;
      for (int i = 0; i < 40; ++i) { if (i == 2) c.trigger = 1; v.render(p, c, o.data(), 256); for (float x : o) peak = std::max(peak, std::fabs(x)); }
      check(peak > .05f, "TRIGGER: struck while stopped");
      c.running = true;
      for (int i = 0; i < 20; ++i) { c.frame = i * 256.0; v.render(p, c, o.data(), 256); }
      c.running = false;float soon = 0, late = 0;
      for (int i = 0; i < 44100 * 4 / 256; ++i) { v.render(p, c, o.data(), 256); for (float x : o) (i < 8 ? soon : late) = std::max(i < 8 ? soon : late, std::fabs(x)); if (i < 400) late = 0; }
      check(soon > .01f && late < .001f, "STOP: the release rings out, then silence");
    }
    // X held: always another rhythm; FUNC + X: the tone varied, the rhythm kept
    {
      GleetchPatch p;gleetchDraw(p, 21, 0);int repeats = 0;
      for (int i = 0; i < 200; ++i) { const GleetchHits h0 = gleetchHits(p);gleetchDrawRhythm(p, 1000 + uint32_t(i));const GleetchHits h1 = gleetchHits(p);
        repeats += h0 == h1;check(h1.hits != 0, "a new rhythm hits"); }
      check(repeats == 0, "X held never repeats a rhythm");
      GleetchPatch q = p;gleetchVary(q, 3, .9f);
      check(gleetchHits(q) == gleetchHits(p) && q.v != p.v && q.recipe == p.recipe, "FUNC + X: the tone varied, the rhythm kept");
    }
    // SHIFT + B held: one section drawn anew, the rest kept; every draw sounds; RHYTHM another rhythm
    {
      int silent = 0, loud = 0, sameRhythm = 0, outside = 0;
      for (int i = 0; i < 210; ++i) {
        const int section = i % GleetchSections;
        GleetchPatch p;gleetchDraw(p, 500 + uint32_t(i), -1);
        const GleetchPatch was = p;const GleetchHits h0 = gleetchHits(p);
        gleetchDrawSection(p, section, 9000 + uint32_t(i));
        for (int k = 0; k < GleetchParams; ++k) if (p.v[size_t(k)] != was.v[size_t(k)] && gleetchSectionOf(k) != section) ++outside;
        if (p.range != was.range) ++outside;
        if (section == GsecRhythm) sameRhythm += gleetchHits(p) == h0;
        if (section < GsecRhythm && p.seed != was.seed) ++outside;
        GleetchVoice v;GleetchCtx c;c.running = true;c.bpm = 132;std::vector<float> o(256);double sum = 0;float peak = 0;long m = 0;
        for (int b2 = 0; b2 < 44100 * 3 / 256; ++b2) { c.frame = double(b2) * 256;v.render(p, c, o.data(), 256);for (float x : o) { sum += double(x) * x;peak = std::max(peak, std::fabs(x));++m; } }
        const double rms = std::sqrt(sum / double(m));
        silent += rms < .005;loud += !(peak <= 1.f);
        if (getenv("GLEETCH_LEVELS") && rms < .01) printf("quiet section draw %d (%s, %s): rms %.4f\n", i, gleetchSectionName(section), gleetchRecipeName(was.recipe), rms);
      }
      check(outside == 0, "SHIFT + B held: only the section's controls change");
      check(sameRhythm == 0, "SHIFT + B held on RHYTHM: another rhythm");
      check(loud == 0, "a section draw stays bounded");
      check(silent <= 4, "a section draw sounds (" + std::to_string(silent) + " silent of 210)");
    }
    // the whole machine as GLEETCH: eight parts on one clock
    {
      DrumaticState g;drumaticDrawKit(g, 2026);
      drumaticSetEngine(g, DeGleetch, 77);
      for (int k = 0; k < DrumaticRows; ++k) check(g.row[size_t(k)].gl.seed && gleetchRecipeRole(g.row[size_t(k)].gl.recipe) == k % DrumRoles, "ENGINE GLEETCH: a kit of a row of each role");
      g.playAll(true);
      DrumaticAudio a;auto racks = racksOf(g);a.submit(g, racks);
      const auto t0 = std::chrono::steady_clock::now();
      auto out = run(a, 6);
      const double cpu = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count() / 6;
      double sum = 0;float peak = 0;bool finite = true;
      for (size_t i = 44100 * 2; i < out.size(); ++i) { finite &= std::isfinite(out[i]);sum += double(out[i]) * out[i];peak = std::max(peak, std::fabs(out[i])); }
      const double rms = std::sqrt(sum / double(out.size() - 44100 * 2));
      printf("GLEETCH kit: rms %.3f, peak %.3f, cpu %.2f%%\n", rms, peak, cpu * 100);
      check(finite && peak <= .98f && rms > .02, "eight GLEETCH rows play, limited");
      DrumaticState s;a.report(s);check(s.view[0].drumLength > 0 && s.beat > 10, "the plates read GLEETCH's loops");
      drumaticSetEngine(g, DeBdsm, 1);a.submit(g, racks);auto back = run(a, 1);
      float p2 = 0;for (float x : back) p2 = std::max(p2, std::fabs(x));check(p2 > .01f && p2 <= .98f, "and on to BDSM");
    }
    // the controls, the session and the snapshots
    {
      Editor e;e.openDrumatic();auto &g = *e.drumatic;
      e.action(Action::Patterns);e.action(Action::Enter);check(e.page == Page::DrumaticSessionSettings, "SESSION SETTINGS");
      g.settingsTab = DtEngine;e.action(Action::Right);e.action(Action::Right);check(g.engine == DeGleetch && g.row[0].gl.seed, "ENGINE: GLEETCH, a kit drawn");
      e.action(Action::Cancel);check(e.page == Page::DrumaticRow, "back to the row");
      auto &r = g.row[0];
      g.glSection[0] = GsecFilter;g.glCell[0][GsecFilter] = 0;r.gl.v[GpCutoff] = 500;e.action(Action::Right);check(r.gl.v[GpCutoff] > 500 && e.notice == "CUTOFF", "RIGHT turns CUTOFF");
      { const int was = r.gl.range[GpCutoff];e.shift2 = true;e.action(Action::Right);e.shift2 = false;
        check(r.gl.range[GpCutoff] == std::min(1000, was + 50) && e.notice == "CUTOFF RANGE", "FUNC + RIGHT: CUTOFF's RANDOM range"); }
      e.shift = true;e.action(Action::Right);e.shift = false;check(g.glSection[0] == GsecAmp, "SHIFT + RIGHT: the next section");
      e.shift = true;e.action(Action::Down);e.shift = false;check(g.glSection[0] == GsecGlitch, "SHIFT + DOWN: the row of sections below");
      g.glSection[0] = GsecOsc;r.gl.v[GpTuned] = 0;g.glCell[0][GsecOsc] = 5;e.action(Action::Right);
      { int l[8];const int n = gleetchSectionControls(r.gl, GsecOsc, l);check(r.gl.v[GpTuned] == 1 && n == 8 && l[g.glCell[0][GsecOsc]] == GpTuned, "TUNED: NOTE shows the notes and cents, the cursor kept"); }
      const uint32_t t = r.bdTrigger;e.action(Action::Enter);check(r.bdTrigger == t + 1, "ENTER: the TRIGGER button");
      { const GleetchPatch w = r.gl;g.glSection[0] = GsecPitch;e.action(Action::LockParams);
        bool kept = true;for (int k = 0; k < GleetchParams; ++k) if (gleetchSectionOf(k) != GsecPitch) kept &= r.gl.v[size_t(k)] == w.v[size_t(k)];
        check(kept && r.gl.v != w.v && e.notice == "PITCH ENV" && e.noticeDetail == "RANDOM", "SHIFT + B held: the PITCH ENV drawn anew, the rest kept"); }
      const GleetchPatch was = r.gl;
      e.action(Action::RandomizeColumn);check(r.gl.seed != was.seed && e.noticeDetail == "NEW RHYTHM", "X held: a new rhythm");
      e.shift = true;e.action(Action::RandomizeColumn);e.shift = false;check(e.noticeDetail == drumaticRowName(r, DeGleetch), "SHIFT + X: a whole part");
      e.action(Action::TrackSettings);g.setting = DsLength;check(drumaticSettingName(DsLength, g.engine) == std::string("STEPS"), "RHYTHM: LENGTH is the STEPS");
      e.action(Action::TrackSettings);
      g.snapshotSlot = 2;drumaticStoreSnapshot(g, 2, nullptr);
      const GleetchPatch kept = r.gl;
      drumaticSetEngine(g, DeHolos, 3);drumaticDrawRow(g, 0, 5, -1);
      drumaticRecallSnapshot(g, 2, nullptr);check(g.engine == DeGleetch && r.gl.v == kept.v && r.gl.range == kept.range && r.gl.seed == kept.seed, "a snapshot holds the engine and the parts");
      const auto dir = std::filesystem::temp_directory_path() / "drumatic-gleetch-tests";
      std::filesystem::remove_all(dir);std::string err;
      r.gl.range[GpPitchRelease] = -350;
      check(saveDrumatic(g, *e.drumaticLifeblood, dir.string(), 1, err), "a GLEETCH session saves: " + err);
      DrumaticState back;LifebloodSession net;
      check(loadDrumatic(back, net, dir.string(), 1, err), "and loads: " + err);
      bool same = back.engine == DeGleetch && back.snapshots[2].engine == DeGleetch;
      for (int k = 0; k < DrumaticRows; ++k) { const auto &x = back.row[size_t(k)].gl, &y = g.row[size_t(k)].gl; same &= x.v == y.v && x.range == y.range && x.seed == y.seed && x.recipe == y.recipe; }
      check(same, "the session holds the engine, every part, its ranges and its loop");
      std::filesystem::remove_all(dir);
    }
  }
  // ---- the home screen: six to a page, DOWN past the last row to the next page
  {
    Editor e;e.page = Page::Appliances;e.applianceItem = 4;
    e.action(Action::Down);check(e.applianceItem == 6, "DOWN from the second row: DRUMATIC, below");
    e.action(Action::Right);check(e.applianceItem == 6, "alone on its row");
    e.action(Action::Down);check(e.applianceItem == 0, "DOWN again: back to the top");
    e.action(Action::Up);check(e.applianceItem == 6, "UP from the top: the last page");
    e.action(Action::Up);check(e.applianceItem == 3, "UP: the row above");
    e.applianceItem = 6;e.action(Action::Enter);check(e.drumaticMode && e.page == Page::DrumaticRow, "ENTER opens DRUMATIC");
  }
  if (const char *dir = getenv("DRUMATIC_SCREENSHOTS")) {
    AudioStats st;
    { Editor e;e.page = Page::Appliances;
      auto shot = [&](const std::string &name) { Canvas c(1024, 768); drawUI(c, e, st); writePPM(c, std::string(dir) + "/drumatic-" + name + ".ppm"); };
      e.applianceItem = 0;shot("home-1");e.applianceItem = 6;shot("home-2"); }
    Editor e;e.openDrumatic();auto &g = *e.drumatic;
    g.playAll(true);g.row[3].playing = false;
    DrumaticAudio a;auto racks = racksOf(g);a.submit(g, racks);run(a, 2.3);a.report(g);
    auto shot = [&](const std::string &name) { Canvas c(1024, 768); drawUI(c, e, st); writePPM(c, std::string(dir) + "/drumatic-" + name + ".ppm"); };
    shot("row");
    g.selected = 2;g.holRow[2] = 1;g.holPanel[2] = HuMod1;shot("row-mods");g.holRow[2] = 0;g.holPanel[2] = HuVoice;
    e.action(Action::Right);shot("popup");e.notice.clear();
    e.page = Page::DrumaticSettings;g.setting = DsRecipe;shot("settings");g.setting = DsClock;g.row[2].clock = 4;g.row[2].direction = 2;shot("settings-rhythm");g.row[2].clock = 3;g.row[2].direction = 0;g.setting = DsLevel;shot("settings-mix");
    { uint32_t seed = 7;granolaRandomizeLfos(g.row[2], seed);g.lfoNow[2] = {.5f, -.4f, .8f, 0}; }
    e.page = Page::DrumaticLfo;g.lfoTab = 0;g.lfoRow = 1;shot("lfos");g.lfoTab = 1;g.lfoRow = 0;shot("matrix");
    e.page = Page::DrumaticMixer;shot("mixer");
    g.stored[0] = g.stored[5] = true;g.activeSnapshot = 5;e.page = Page::DrumaticSnapshots;shot("snapshots");
    e.page = Page::DrumaticSessionSettings;shot("session-settings");
    e.page = Page::DrumaticRow;e.exitStage = Editor::ExitStage::Confirm;shot("exit");e.exitStage = Editor::ExitStage::None;
    // PERFORMANCE: X and A held
    { e.page = Page::DrumaticRow;g.selected = 0;g.perf = true;g.pad[DpX] = g.pad[DpA] = true;g.shuffleSeed = 12;g.wobbleSeed = 34;
      a.submit(g, racks);run(a, 1.1);a.report(g);shot("perf");
      g.pad[DpA] = false;a.submit(g, racks);run(a, .4);a.report(g);shot("perf-shuffle");
      g.perf = false;g.pad.fill(false);a.submit(g, racks);run(a, .3);a.report(g); }
    // BDSM
    drumaticSetEngine(g, DeBdsm, 2026);g.playAll(true);g.row[3].playing = false;a.submit(g, racks);run(a, 2.3);a.report(g);
    e.page = Page::DrumaticRow;g.selected = 0;g.bdSection[0] = 1;g.bdCell[0][1] = 2;shot("bdsm-row");
    g.selected = 6;g.bdSection[6] = 4;run(a, .4);a.report(g);shot("bdsm-row-seq");
    e.action(Action::Right);shot("bdsm-popup");e.notice.clear();
    e.page = Page::DrumaticSettings;g.setting = DsClock;shot("bdsm-settings-rhythm");
    e.page = Page::DrumaticSessionSettings;g.settingsTab = DtEngine;shot("bdsm-engine");
    // GLEETCH
    drumaticSetEngine(g, DeGleetch, 2026);g.playAll(true);g.row[3].playing = false;a.submit(g, racks);run(a, 2.3);a.report(g);
    e.page = Page::DrumaticRow;g.selected = 0;g.glSection[0] = GsecFilter;g.glCell[0][GsecFilter] = 0;shot("gleetch-row");
    g.selected = 4;g.glSection[4] = GsecRhythm;g.glCell[4][GsecRhythm] = 1;run(a, .4);a.report(g);shot("gleetch-row-rhythm");
    g.selected = 7;g.row[7].gl.v[GpTuned] = 1;g.glSection[7] = GsecOsc;g.glCell[7][GsecOsc] = 0;run(a, .3);a.report(g);shot("gleetch-row-tuned");
    g.selected = 0;e.action(Action::Right);shot("gleetch-popup");e.notice.clear();
    e.shift2 = true;e.action(Action::Right);e.shift2 = false;shot("gleetch-popup-range");e.notice.clear();
    e.page = Page::DrumaticSessionSettings;g.settingsTab = DtEngine;shot("gleetch-engine");
  }
  // ================= RECORDING: SHIFT + A arms the STUDIO recorder; a take holds the mix and a stem per row
  {
    Editor e;e.openDrumatic();
    const int before = e.recordRequests;const Page was = e.page;
    e.action(Action::ShiftDown);e.action(Action::ColumnSettings);e.action(Action::ShiftUp);
    check(e.recordRequests == before + 1 && e.page == was && e.recordSource() == int(StudioSource::Drumatic), "SHIFT + A: the recorder, from DRUMATIC");
    const auto dir = std::filesystem::temp_directory_path() / "drumatic-take";std::filesystem::remove_all(dir);std::filesystem::create_directories(dir);
    StudioRecorder rec;std::string err;
    check(rec.arm(dir.string(), StudioSource::Drumatic, true, 5, err), "armed");
    DrumaticState g;drumaticDrawKit(g, 99);g.playAll(true);
    DrumaticAudio a;a.activate(true);a.setRecorder(&rec);auto racks = racksOf(g);a.submit(g, racks);
    run(a, 2);
    g.playAll(false);a.submit(g, racks);run(a, 1);
    rec.disarm();run(a, .1);   // (disarmed in the tail: the take ends, kept)
    StudioTakeResult t;bool got = false;
    for (int i = 0; i < 500 && !(got = rec.poll(t)); ++i) std::this_thread::sleep_for(std::chrono::milliseconds(10));
    check(got && !t.failed && t.stems == DrumaticRows && t.frames > 44100 * 2, "a take of DRUMATIC: the mix and eight stems (" + std::to_string(t.stems) + ")");
    check(std::filesystem::exists(std::filesystem::path(t.folder) / "stem-01-row-01.wav") && std::filesystem::exists(std::filesystem::path(t.folder) / "mix.wav"), "row-01 .. and the mix written");
    std::filesystem::remove_all(dir);
  }
  // ================= the LFO page: X held draws its own tab alone; the die draws both
  {
    Editor e;e.openDrumatic();auto &g = *e.drumatic;auto &r = g.row[0];
    e.action(Action::ColumnSettings);check(e.page == Page::DrumaticLfo, "A: the LFO page");
    uint32_t sd = 5;granolaRandomizeLfos(r, sd);
    auto lfos = r.lfo;auto mod = r.mod;
    g.lfoTab = 0;e.action(Action::RandomizeColumn);
    check(r.mod == mod && !lfoEq(r.lfo, lfos) && e.notice == "NEW LFOS", "X held on LFOS: the LFOs alone");
    bool alive = true;for (int d = 0; d < GranolaDests; ++d) for (int l = 0; l < GranolaLfos; ++l) if (r.mod[size_t(d)][size_t(l)]) alive &= r.lfo[size_t(l)].shape != GLfoOff;
    check(alive, "every routed LFO still runs");
    lfos = r.lfo;mod = r.mod;
    g.lfoTab = 1;e.action(Action::RandomizeColumn);
    check(lfoEq(r.lfo, lfos) && r.mod != mod && e.notice == "NEW MATRIX", "X held on MATRIX: the matrix alone");
    lfos = r.lfo;mod = r.mod;
    g.lfoRow = -1;e.action(Action::Enter);
    check(!lfoEq(r.lfo, lfos) && r.mod != mod, "the die: both");
    // every row its own four LFOs and its own matrix
    DrumaticState k;drumaticDrawKit(k, 3);uint32_t s1 = 1, s2 = 2;granolaRandomizeLfos(k.row[0], s1);granolaRandomizeLfos(k.row[1], s2);
    check(k.row[0].mod != k.row[1].mod && k.row[2].mod == GranolaMatrix{}, "each row has its own LFOs and matrix");
  }
  // ================= PERFORMANCE: FUNC + B; X held SHUFFLE, A held WOBBLE; nothing kept
  {
    Editor e;e.openDrumatic();auto &g = *e.drumatic;
    const auto rowsBefore = g.row[3].hol;
    e.action(Action::Shift2Down);e.action(Action::TrackSettings);e.action(Action::Shift2Up);
    check(g.perf && e.page == Page::DrumaticRow && e.notice == "PERFORMANCE ON", "FUNC + B: PERFORMANCE on");
    const uint32_t s0 = g.shuffleSeed;e.action(Action::PerfXDown);check(g.pad[DpX] && g.shuffleSeed != s0, "X pressed: SHUFFLE, a new draw");
    e.action(Action::PerfADown);check(g.pad[DpA] && g.pad[DpX], "A pressed with it: both held");
    e.action(Action::PerfXUp);e.action(Action::PerfAUp);check(!g.pad[DpX] && !g.pad[DpA], "let go");
    check(holEq(g.row[3].hol, rowsBefore), "nothing kept");
    e.action(Action::PerfXDown);e.action(Action::Shift2Down);e.action(Action::TrackSettings);e.action(Action::Shift2Up);
    check(!g.perf && !g.pad[DpX], "FUNC + B again: off, the pads let go");
    e.action(Action::PerfXDown);check(!g.pad[DpX], "PERF off: X is no pad");
    e.action(Action::Shift2Down);e.action(Action::TrackSettings);e.action(Action::Shift2Up);e.action(Action::PerfADown);
    e.leaveAppliance();check(!e.drumatic && !e.drumaticLifeblood, "leaving DRUMATIC drops it, PERF and all");
    e.openDrumatic();check(e.drumatic && !e.drumatic->perf && e.drumatic->activeSession < 0, "entered again: a blank slate");
    for (auto &r : e.drumatic->row) check(!r.playing, "nothing plays");
    // SESSIONS: + above the slots, ENTER a blank slate
    e.drumatic->row[2].playing = true;e.drumatic->activeSession = 5;const uint64_t was = e.drumatic->born;
    e.page = Page::DrumaticSessions;e.drumatic->sessionSlot = 3;e.action(Action::Up);
    check(e.drumatic->sessionNew && e.drumatic->sessionSlot == 3, "UP from the top row: onto +");
    e.action(Action::Down);check(!e.drumatic->sessionNew, "DOWN: back to the slots");
    e.action(Action::Up);e.action(Action::SaveSession);check(e.drumatic->sessionRequest == 0, "on +, nothing is saved");
    { Canvas c(1024, 768);AudioStats st;drawUI(c, e, st); }
    e.action(Action::Enter);
    check(e.drumatic && e.drumatic->born != was && e.drumatic->activeSession < 0 && !e.drumatic->row[2].playing && e.page == Page::DrumaticRow, "ENTER on +: a blank slate, on the ROW page");
    check(e.drumaticLifeblood && e.lifeblood == e.drumaticLifeblood, "with a blank LIFEBLOOD");
  }
  {
    // the pieces: the same for a seed and place; every piece trades at least one row; a kick keeps the bar's first piece
    DrumaticShuffleRows rows;rows.playing = 0xff;rows.sources = 0xff;rows.kicks = 1;
    int traded = 0, warps = 0, twists = 0, kickMoved = 0;
    for (uint32_t seed = 1; seed <= 40; ++seed) {
      const int steps = drumaticShufflePieceSteps(seed);
      check(steps == 2 || steps == 4 || steps == 8, "a piece of 2, 4 or 8 sixteenths");
      for (long long p = 0; p < 32; ++p) {
        DrumaticShufflePiece a, b;drumaticShufflePiece(seed, p, steps, rows, a);drumaticShufflePiece(seed, p, steps, rows, b);
        bool same = a.warp == b.warp;int moved = 0;
        for (int k = 0; k < 8; ++k) { same &= a.row[size_t(k)].source == b.row[size_t(k)].source && a.row[size_t(k)].transpose == b.row[size_t(k)].transpose; moved += a.row[size_t(k)].source >= 0;
          check(a.row[size_t(k)].source != k, "a row never borrows from itself"); twists += a.row[size_t(k)].transpose || a.row[size_t(k)].filter >= 0 || a.row[size_t(k)].level != 1; }
        check(same, "a piece is the same for a seed and place");
        traded += moved > 0;warps += a.warp != DwNone;
        if ((p * steps) % 16 == 0) kickMoved += a.row[0].source >= 0;
      }
    }
    check(traded == 40 * 32, "every piece trades a row");
    check(kickMoved == 0, "the kick keeps the bar's first piece");
    check(warps > 100 && warps < 700 && twists > 200, "breaks and twists now and then (" + std::to_string(warps) + ", " + std::to_string(twists) + ")");
    // the wobble: three to eight rows, LFOs on the tempo, bounded
    for (uint32_t seed = 1; seed < 60; ++seed) {
      DrumaticWobble w;drumaticDrawWobble(seed, 0xff, w);
      int n = 0;for (int k = 0; k < 8; ++k) n += w.rows >> k & 1;
      check(n >= 3 && n <= 8 && w.count >= n && w.count <= DrumaticWobbleMax, "WOBBLE: three to eight rows, an LFO or more each");
      for (int i = 0; i < w.count; ++i) for (double b = 0; b < 8; b += .37) { const float v = drumaticWobbleValue(w.lfo[size_t(i)], b); check(v >= -1.001f && v <= 1.001f, "an LFO stays in -1 .. 1"); }
      DrumaticWobble one;drumaticDrawWobble(seed, 0x03, one);check((one.rows & 0x03) == 0x03, "the rows playing come first");
    }
    // a rack playing another row's steps: exactly that row's hits; let go, its own again, in place; a rewind replays
    {
      HolosPatch own, from;holosDrawDrum(own, 41, 0, -1);holosDrawDrum(from, 77, 1, -1);
      for (auto *h : {&own, &from}) { h->unit[HuSeq].v[5] = 0; h->unit[HuSeq].v[6] = 0; for (int u = HuMod1; u < HolosUnits; ++u) h->unit[size_t(u)] = HolosModule{}; }   // (no ratchets, no chaos, no modulators: nothing moves the steps)
      const int bar = int(44100 * 60.0 / 132 * 4 / 256);
      auto hits = [&](const HolosPatch &p, const HolosModule *seq, int fromBlock, int toBlock, int rewindAt = -1) {
        auto rack = HolosRack::make(p, 0, 2, 1);std::vector<double> at;std::vector<float> o(512);
        double fr = 0;
        for (int i = 0; i < toBlock; ++i) {
          HolosCtx c;c.running = true;c.trim = 1;c.bpm = 132;c.frame = fr;c.seqFrom = i >= fromBlock && i < toBlock / 2 ? seq : nullptr;
          if (i == rewindAt) { c.rewind = true; fr -= 256.0 * bar; c.frame = fr; }
          rack->render(p, c, o.data(), 256);
          for (int h = 0; h < rack->signal().hits; ++h) at.push_back(rack->signal().at[size_t(h)]);
          fr += 256;
        }
        return at;
      };
      auto window = [](const std::vector<double> &v, double a, double b) { std::vector<double> w; for (double x : v) if (x >= a && x < b) w.push_back(x); return w; };
      const auto borrowed = hits(own, &from.unit[HuSeq], 0, bar * 4), theirs = hits(from, nullptr, 0, bar * 4), mine = hits(own, nullptr, 0, bar * 4);
      check(!window(theirs, 0, bar * 256.0 * 2).empty() && window(borrowed, 0, bar * 256.0 * 2) == window(theirs, 0, bar * 256.0 * 2), "SHUFFLE: a row plays exactly the other row's steps");
      check(window(borrowed, bar * 256.0 * 2.5, bar * 256.0 * 4) == window(mine, bar * 256.0 * 2.5, bar * 256.0 * 4), "let go: its own steps again, in place");
      const auto rewound = hits(own, nullptr, 9999, bar * 2, bar);
      int again = 0;for (double x : rewound) again += std::count(rewound.begin(), rewound.end(), x) > 1;
      check(again > 0, "a rewind plays the steps again");
      // BDSM: the same, its generators borrowed
      BdsmPatch bo, bf;bdsmDraw(bo, 3, 0);bdsmDraw(bf, 8, 4);bdsmSet(bo, BpTempo, 3);bdsmSet(bf, BpTempo, 4);
      auto bh = [&](const BdsmPatch &p, int blocks) { BdsmVoice v;BdsmCtx c;c.running = true;c.bpm = 132;std::vector<float> o(256);std::vector<double> at;
        for (int i = 0; i < blocks; ++i) { c.frame = i * 256.0; v.render(p, c, o.data(), 256); for (int h = 0; h < v.sig.hits; ++h) at.push_back(v.sig.at[size_t(h)]); } return at; };
      BdsmPatch b = bo;b.seed = bf.seed;b.gen = bf.gen;for (int q : {BpSteps, BpAltSteps, BpSkips, BpTempo}) b.v[size_t(q)] = bf.v[size_t(q)];
      check(bh(b, bar * 2) == bh(bf, bar * 2), "BDSM: a row plays exactly the other row's steps");
    }
    // the sound: X held changes what the rows play, A held moves them; both bounded and cheap; let go, nothing stays
    for (int engine : {int(DeHolos), int(DeBdsm)}) {
      DrumaticState g;drumaticDrawKit(g, 2027);if (engine == DeBdsm) drumaticSetEngine(g, DeBdsm, 31);
      g.playAll(true);auto racks = racksOf(g);
      auto render = [&](bool x, bool a, double seconds, double &us) {
        DrumaticAudio au;au.submit(g, racks);
        DrumaticState h = g;h.perf = true;h.pad[DpX] = x;h.pad[DpA] = a;h.shuffleSeed = 77;h.wobbleSeed = 91;
        au.submit(h, racks);
        float lanes[DrumaticRows][512];std::vector<float> out;
        const auto t0 = std::chrono::steady_clock::now();
        for (int i = 0; i < int(seconds * 44100 / 256); ++i) { au.tracks(lanes, 256); for (int k = 0; k < DrumaticRows; ++k) for (int f = 0; f < 512; ++f) out.push_back(lanes[k][f]); }
        us = std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t0).count() / (seconds * 44100 / 256);
        return out;
      };
      double uPlain, uX, uA, uBoth;
      const auto plain = render(false, false, 4, uPlain), xs = render(true, false, 4, uX), as = render(false, true, 4, uA), both = render(true, true, 4, uBoth);
      auto differs = [&](const std::vector<float> &v) { double d = 0, e = 0; for (size_t i = 0; i < v.size(); ++i) { d += std::fabs(v[i] - plain[i]); e += std::fabs(plain[i]); } return d > e * .2; };
      auto bounded = [&](const std::vector<float> &v) { for (float x : v) if (!std::isfinite(x) || std::fabs(x) > 4) return false; return true; };
      const std::string name = engine == DeBdsm ? "BDSM" : "HOLOS";
      check(differs(xs) && bounded(xs), name + ": X held, the rows play otherwise");
      check(differs(as) && bounded(as), name + ": A held, the rows move");
      check(bounded(both), name + ": both held");
      printf("PERF %s: %.0f us a block plain, %.0f X, %.0f A, %.0f both\n", name.c_str(), uPlain, uX, uA, uBoth);
      check(uBoth < uPlain * 1.6 + 60, name + ": the performance costs little");
    }
  }
  { // ---- Y held: GATE. The bar's gating: slices of 1, 2 or 4 sixteenths inside a beat, shared; one row open, one muted
    int feels[3] = {};
    for (uint32_t seed = 1; seed <= 600; ++seed) {
      const uint32_t playing = (seed * 37u) % 255u + 1u, kicks = playing & (seed % 3 ? 1u : 0u);
      DrumaticGate gt;drumaticDrawGate(seed, playing, kicks, gt);
      ++feels[gt.feel];
      int rows = 0;for (int k = 0; k < 8; ++k) rows += playing >> k & 1;
      bool ok = gt.density >= .4f && gt.density <= .65f;
      for (int s = 0; s < 16; ++s) {
        if (s && gt.slice[size_t(s)] != gt.slice[size_t(s - 1)] && gt.slice[size_t(s)] != gt.slice[size_t(s - 1)] + 1) ok = false;
        if (s % 4 == 0 && s && gt.slice[size_t(s)] == gt.slice[size_t(s - 1)]) ok = false;               // never across a beat
        if (s && gt.slice[size_t(s)] == gt.slice[size_t(s - 1)] && gt.open[size_t(s)] != gt.open[size_t(s - 1)]) ok = false;
        if ((gt.open[size_t(s)] | playing) != 0xff) ok = false;                                        // the others left open
        const uint32_t o = gt.open[size_t(s)] & playing;
        if (rows >= 2 && (!o || o == playing)) ok = false;
        if (gt.feel == 0 && s && gt.slice[size_t(s)] == gt.slice[size_t(s - 1)]) ok = false;           // sixteenths: every step its own
      }
      int len = 1;for (int s = 1; s <= 16; ++s) { if (s < 16 && gt.slice[size_t(s)] == gt.slice[size_t(s - 1)]) ++len; else { if (len == 3) ok = false; len = 1; } }
      if ((gt.open[0] & kicks) != kicks) ok = false;
      if (!ok) { check(false, "GATE: a gating breaks the rules (seed " + std::to_string(seed) + ")"); break; }
    }
    check(feels[0] && feels[1] && feels[2], "GATE: every feel is drawn");
    { int n[5] = {};for (uint32_t seed = 1; seed < 300; ++seed) ++n[drumaticFreezeSteps(seed)];check(n[1] && n[2] && n[4] && !n[3], "FREEZE: a beat, half a beat or a step"); }
    { DrumaticGate a, b;drumaticDrawGate(5, 0xff, 1, a);drumaticDrawGate(6, 0xff, 1, b);check(a.open != b.open || a.slice != b.slice, "GATE: each press its own gating");
      DrumaticGate c;drumaticDrawGate(5, 0xff, 1, c);check(a.open == c.open && a.slice == c.slice, "and the same press, the same"); }
    { int muted = 0;for (uint32_t seed = 1; seed < 50; ++seed) { DrumaticGate g1;drumaticDrawGate(seed, 4, 0, g1);
        check(g1.open[0] & 4, "GATE: a row alone opens the bar");for (int s = 0; s < 16; ++s) muted += !(g1.open[size_t(s)] & 4); }
      check(muted > 0, "and is chopped"); }
    // hushed: the sequencers step on, but no hit sounds (HOLOS, BDSM, GLEETCH)
    { DrumaticState g;drumaticDrawKit(g, 4242);auto racks = racksOf(g);
      for (int k = 0; k < DrumaticRows; ++k) {
        HolosCtx c;c.running = true;c.bpm = 132;c.self = k;std::vector<float> o(512);int heard = 0, hushed = 0;
        for (int i = 0; i < 200; ++i) { c.frame = i * 256.0;c.hush = false;racks[size_t(k)]->render(g.row[size_t(k)].hol, c, o.data(), 256);heard += racks[size_t(k)]->signal().hits; }
        for (int i = 200; i < 400; ++i) { c.frame = i * 256.0;c.hush = true;racks[size_t(k)]->render(g.row[size_t(k)].hol, c, o.data(), 256);hushed += racks[size_t(k)]->signal().hits; }
        if (heard) check(hushed == 0, "HOLOS: hushed, no hit");
      }
      BdsmPatch bp;bdsmDraw(bp, 9, 0);BdsmVoice bv;BdsmCtx bc;bc.running = true;bc.bpm = 132;bc.hush = true;std::vector<float> o(256);int bh = 0;
      for (int i = 0; i < 300; ++i) { bc.frame = i * 256.0;bv.render(bp, bc, o.data(), 256);bh += bv.sig.hits; }
      check(bh == 0, "BDSM: hushed, no hit");
      GleetchPatch gp;gleetchDraw(gp, 9, -1);GleetchVoice gv;GleetchCtx gc;gc.running = true;gc.bpm = 132;gc.hush = true;int gh = 0;
      for (int i = 0; i < 300; ++i) { gc.frame = i * 256.0;gv.render(gp, gc, o.data(), 256);gh += gv.sig.hits; }
      check(gh == 0, "GLEETCH: hushed, no hit"); }
    // in the machine: Y held, some rows shut, never all; B held, a loop on the grid; let go, both gone
    for (int engine : {int(DeHolos), int(DeBdsm), int(DeGleetch)}) {
      DrumaticState g;drumaticDrawKit(g, 2029);if (engine != DeHolos) drumaticSetEngine(g, engine, 33);
      g.playAll(true);auto racks = racksOf(g);
      const std::string name = engine == DeBdsm ? "BDSM" : engine == DeGleetch ? "GLEETCH" : "HOLOS";
      uint32_t playing = 0;for (int k = 0; k < DrumaticRows; ++k) if (g.row[size_t(k)].playing) playing |= 1u << k;
      float lanes[DrumaticRows][512];
      auto mix = [&](std::vector<float> &out) { for (int f = 0; f < 256; ++f) { float l = 0, r = 0; for (int k = 0; k < DrumaticRows; ++k) { l += lanes[k][f * 2]; r += lanes[k][f * 2 + 1]; } out.push_back(l); out.push_back(r); } };
      DrumaticAudio au;au.submit(g, racks);
      std::vector<float> out;
      for (int i = 0; i < 250; ++i) { au.tracks(lanes, 256); mix(out); }
      DrumaticState h = g;h.perf = true;h.pad[DpY] = true;h.gateSeed = 123;au.submit(h, racks);
      uint32_t seen = 0;bool someOpen = true, bounded = true;
      for (int i = 0; i < 400; ++i) { au.tracks(lanes, 256); mix(out); au.report(h); seen |= h.perfGated; if ((h.perfGated & playing) == playing && __builtin_popcount(playing) >= 2) someOpen = false; }
      for (float x : out) bounded &= std::isfinite(x) && std::fabs(x) < 8;
      check(seen != 0 && someOpen && bounded, name + ": Y held, rows shut in turn, never all");
      h.pad[DpY] = false;au.submit(h, racks);for (int i = 0; i < 4; ++i) au.tracks(lanes, 256);au.report(h);check(h.perfGated == 0, name + ": let go, the GATE is gone");
      // FREEZE
      h.pad[DpB] = true;h.freezeSeed = engine == DeHolos ? 77 : engine == DeBdsm ? 78 : 79;au.submit(h, racks);
      std::vector<float> fz;
      for (int i = 0; i < 400; ++i) { au.tracks(lanes, 256); mix(fz); }
      au.report(h);
      check(h.perfFrozen == 1 || h.perfFrozen == 2 || h.perfFrozen == 4, name + ": B held, FREEZE loops a beat, half or a step");
      const double six = 60.0 / g.tempo / 4 * 44100;const int L = int(std::lround(six * std::max(1, h.perfFrozen)));
      double diff = 0, energy = 0;
      for (size_t f = 44100; f + size_t(L) < fz.size() / 2; ++f) { if (f % size_t(L) < 64 || f % size_t(L) > size_t(L) - 64) continue; diff += std::fabs(fz[f * 2] - fz[(f + size_t(L)) * 2]); energy += std::fabs(fz[f * 2]); }
      check(energy > 10 && diff < energy * .05, name + ": frozen, it repeats itself in time");printf("FREEZE %s: %d sixteenths, %.4f\n", name.c_str(), h.perfFrozen, diff / std::max(1e-9, energy));
      h.pad[DpB] = false;au.submit(h, racks);for (int i = 0; i < 4; ++i) au.tracks(lanes, 256);au.report(h);check(h.perfFrozen == 0, name + ": let go, the rows come back");
      if (engine == DeHolos) {   // the screen, with all four held
        h.pad.fill(true);au.submit(h, racks);for (int i = 0; i < 20; ++i) au.tracks(lanes, 256);au.report(h);
        Editor e;e.openDrumatic();*e.drumatic = h;e.drumatic->pad.fill(true);e.page = Page::DrumaticRow;
        Canvas c(1024, 768);AudioStats st;drawUI(c, e, st);
        if (const char *dir = std::getenv("DRUMATIC_SCREENSHOTS")) writePPM(c, std::string(dir) + "/drumatic-perf-all.ppm");
      }
    }
  }
  printf("drumatic ok\n");
  return 0;
}
