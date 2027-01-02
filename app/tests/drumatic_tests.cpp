// DRUMATIC: every drum recipe plays (audible, bounded, on the beat), the draws are the same for a seed, the rows
// step together and answer each other, the gestures do what they say, sessions and snapshots keep the machine, the
// home screen pages down to it, and the screens (DRUMATIC_SCREENSHOTS=<dir> writes them).
#include "morphine_waves.hpp"
#include "core.hpp"
#include "drumatic.hpp"
#include "drumatic_dsp.hpp"
#include "rhythm_shape.hpp"
#include "lifeblood.hpp"
#include "ui.hpp"
#include "studio_recorder.hpp"
#include <thread>
#include <unistd.h>
#include <set>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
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

// BYTEME's kits are made off the audio thread: report, send again when one is ready, until every BYTEME row has its sounds
static void kitsReady(DrumaticAudio &a, DrumaticState &g, const std::array<std::shared_ptr<HolosRack>, DrumaticRows> &racks) {
  for (int i = 0; i < 400; ++i) {
    const uint64_t r0 = g.revision;a.report(g);
    if (g.revision != r0) { a.submit(g, racks); continue; }
    bool all = true;for (int k = 0; k < DrumaticRows; ++k) if (g.row[size_t(k)].engine == DeByteme && g.row[size_t(k)].bt.seed && g.btThumbs[size_t(k)].serial == 0) all = false;
    if (all) return;
    std::this_thread::sleep_for(std::chrono::milliseconds(5));
  }
}
static bool near(float a, float b, float tol) { return std::fabs(a - b) <= tol; }
// every field of a row a snapshot or a session must hold (tol: a session's text keeps 7 digits)
static std::string rowDiff(const DrumaticRow &a, const DrumaticRow &b, float tol) {
  if (a.engine != b.engine) return "ENGINE";
  if (!holEq(a.hol, b.hol)) return "the HOLOS rack";
  if (a.bd.v != b.bd.v || a.bd.recipe != b.bd.recipe || a.bd.seed != b.bd.seed || a.bd.gen != b.bd.gen) return "the BDSM voice";
  if (a.gl.v != b.gl.v || a.gl.range != b.gl.range || a.gl.recipe != b.gl.recipe || a.gl.seed != b.gl.seed) return "the GLEETCH part";
  if (a.ne.v != b.ne.v || a.ne.n != b.ne.n || a.ne.to != b.ne.to || a.ne.role != b.ne.role || a.ne.reset != b.ne.reset || a.ne.shift != b.ne.shift || a.ne.recipe != b.ne.recipe || a.ne.seed != b.ne.seed) return "the NEURAL network";
  if (a.bt.code != b.bt.code || a.bt.locked != b.bt.locked || a.bt.lockCode != b.bt.lockCode || a.bt.v != b.bt.v || a.bt.st != b.bt.st || a.bt.chain != b.bt.chain || a.bt.recipe != b.bt.recipe || a.bt.seed != b.bt.seed) return "the BYTEME row";
  for (int i = 0; i < ByteLoopMax; ++i) { const auto &x = a.bt.step[size_t(i)], &y = b.bt.step[size_t(i)]; if (x.state != y.state || x.lock != y.lock || x.glide != y.glide) return "BYTEME's steps"; }
  if (a.mk != b.mk) return "the MEKANOS row (its kit, steps, BENT)";
  if (!(a.mo == b.mo)) return "the MORPHINE row";
  if (!(a.th == b.th)) return "the THRIFTY row";
  if (!near(a.value[GLevel], b.value[GLevel], tol) || a.tune != b.tune || !near(a.pan, b.pan, tol) || !near(a.width, b.width, tol)) return "LEVEL, TUNE, PAN, WIDTH";
  if (a.filter != b.filter || !near(a.cutoff, b.cutoff, tol) || !near(a.resonance, b.resonance, tol)) return "the filter";
  if (!near(a.delay, b.delay, tol) || !near(a.reverb, b.reverb, tol)) return "the sends";
  if (a.mute != b.mute || a.solo != b.solo || a.playing != b.playing) return "PLAY, MUTE, SOLO";
  if (a.lfoOff != b.lfoOff || a.mod != b.mod || a.lfoDiv != b.lfoDiv) return "the LFOs and the MATRIX";
  for (int l = 0; l < GranolaLfos; ++l) if (a.lfo[size_t(l)].shape != b.lfo[size_t(l)].shape || !near(a.lfo[size_t(l)].rate, b.lfo[size_t(l)].rate, tol * 50) || !near(a.lfo[size_t(l)].phase, b.lfo[size_t(l)].phase, tol)) return "an LFO";
  if (a.clock != b.clock || a.direction != b.direction || a.swing != b.swing) return "RHYTHM";
  if (!(a.feel == b.feel)) return "the FEEL";
  if (a.seed != b.seed || a.name != b.name) return "the seed or the name";
  if (a.seqHeld != b.seqHeld || !(a.seqMemory == b.seqMemory)) return "the SEQ's memory";
  return "";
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
  {   // blocks of any length (ORCHESTRA cuts them at its bar line) sound as whole ones do, to the bit: no hit passed over, and no gap in a tail either
    for (int r = 0; r < holosDrumRecipes(); ++r) {
      HolosPatch p;holosDrawDrum(p, 700 + uint32_t(r), r, -1);
      constexpr int Bar = 80182, All = 256 * 1300;   // (a bar at 132, rounded: its fourth quarter falls just before)
      std::vector<float> a(size_t(All) * 2), b(size_t(All) * 2);
      for (int way = 0; way < 2; ++way) {
        auto rack = HolosRack::make(p, 0, 2, 1);HolosCtx c;c.trim = 1;c.bpm = 132;auto &o = way ? b : a;
        for (int at = 0, n = 0; at < All; at += n) {
          n = std::min(256 - at % 256, All - at);if (way) n = std::min(n, Bar - at % Bar);
          c.running = at < 256 * 1100;c.frame = std::min(at, 256 * 1100);rack->render(p, c, o.data() + at * 2, n);   // (stopped, the transport stands and the tail rings)
        }
      }
      int64_t where = -1, gap = -1;int still = 0;float loud = 0;const size_t stop = 512 * 1100;
      for (size_t i = 0; i < stop && where < 0; ++i) if (a[i] != b[i]) where = int64_t(i / 2);
      check(where < 0, std::string(holosDrumRecipeName(r)) + ": cut at the bar line, another sound from frame " + std::to_string(where));
      for (size_t i = stop; i < a.size() && gap < 0; ++i) { if (b[i] != 0) { still = 0;loud = 0; } else { ++still;loud = std::max(loud, std::fabs(a[i]));if (still >= 8 && loud > 1e-3f) gap = int64_t(i / 2); } }
      check(gap < 0, std::string(holosDrumRecipeName(r)) + ": cut at the bar line, a gap in its tail at " + std::to_string(gap));
    }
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
  {   // a delay inside a patch is the exception: the row's DELAY send is the place for it
    int echo = 0, swapped = 0;const int n = 2000;
    for (int i = 0; i < n; ++i) {
      HolosPatch p;holosDrawDrum(p, 31 + uint32_t(i) * 7919u, -1, -1);echo += holosEchoes(p);
      p.unit[HuStageA] = HolosModule{};p.unit[HuStageB] = HolosModule{};p.unit[HuStageC] = HolosModule{};
      holosSwap(p, HuStageA, 77 + uint32_t(i) * 104729u);swapped += holosEchoes(p);
    }
    printf("DRUMATIC: %d of %d HOLOS draws and %d of %d swaps hold a delay\n", echo, n, swapped, n);
    check(echo > n / 25 && echo < n / 5, "a HOLOS row seldom has a delay of its own, but sometimes");
    check(swapped > 0 && swapped < n / 5, "nor does a module swapped in");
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
  // ---- structured rhythms (build 274): a figure orders every step of any length once; the curves; what a blank row plays
  {
    bool whole = true, first = true, turned = true;
    for (int figure = 0; figure < RhythmFigures; ++figure) for (int len = 1; len <= RhythmShapeMax; ++len) for (int beat : {3, 4}) for (uint32_t sd = 1; sd <= 20; ++sd) {
      const auto z = rhythmShape(sd * 7919, figure, len, beat);std::set<int> seen;for (int i = 0; i < len; ++i) { seen.insert(z.order[i]);whole &= z.order[i] >= 0 && z.order[i] < len && z.accent[i] >= 0 && z.accent[i] <= 1; }
      whole &= int(seen.size()) == len;if (figure == RfGround) first &= z.order[0] == 0;
      const auto y = rhythmShape(sd * 7919, figure, len, beat);for (int i = 0; i < len; ++i) turned &= y.order[i] == z.order[i];
    }
    check(whole, "a figure orders every step of any length, once");check(first, "a kick's figure starts on the one");check(turned, "the same for the same seed");
    bool rises = true, back = true;for (int f = 0; f < RhythmFigures; ++f) for (int v = 10; v <= 1000; v += 10) rises &= feelShareOf(v, f) >= feelShareOf(v - 10, f) && feelShareOf(v, f, 2) <= feelShareOf(v, f) + 1e-6f;
    for (int v = 0; v <= 1000; v += 25) back &= std::fabs(feelBreakShare(feelBreakDensityOf(v / 1000.f)) - v / 1000.f) < .003f && std::fabs(feelShare(feelDensityOf(v / 1000.f)) - v / 1000.f) < .003f && std::fabs(feelTurns(feelComplexityOf(v / 1000.f)) - v / 1000.f) < .003f;
    check(rises && feelShareOf(1000, RfAnswer, 2) > .999f && feelShareOf(1000, RfGround) > .999f, "DENSITY rises all the way, a fast clock never denser, all of the steps at 100 %");
    check(back, "a session from before: the settings that play as its own did");
    const HolosFeel blank;check(blank.complexity == 0 && !blank.ratchets && std::fabs(feelShare(blank.density) - .25f) < .01f, "a blank row: a quarter of the steps, COMPLEXITY and RATCHETS off");
    // a kit as it comes: no row a swarm, in any engine (hits for each sixteenth; NEURAL: its seven voices on average)
    for (int e = 0; e < DrumaticEngines; ++e) {
      double most = 0, sum = 0;int n = 0;
      for (uint32_t sd = 1; sd <= 25; ++sd) { DrumaticState g;drumaticSetEngine(g, e, sd * 101);drumaticDrawKit(g, sd * 977);
        for (const auto &r : g.row) {
          double x = 0;int l = 0;
          if (e == DeHolos) { const auto &q = r.hol.unit[HuSeq];if (q.kind != HkPattern) continue;x = __builtin_popcount(holosPatternHits(q, &l)) / double(l) / holosDivisionSteps(q.v[0]); }
          else if (e == DeBdsm) { x = __builtin_popcount(bdsmHits(r.bd, &l));x = l ? x / l * std::max(1.f, bdsmTempoRatio(r.bd.v[BpTempo])) : 0; }
          else if (e == DeGleetch) { const auto h = gleetchHits(r.gl);x = __builtin_popcount(h.hits) / double(h.length) * std::max(1.f, gleetchClockRatio(r.gl.v[GpClock])); }
          else if (e == DeNeural) x = neuralPlayedShare(r.ne);
          else if (e == DeByteme) x = __builtin_popcount(byteHits(r.bt, feelBreakShare(r.feel.density))) / double(byteLength(r.bt));
          else if (e == DeMorphine) { const auto h = morphineHitsOf(r.mo);x = __builtin_popcount(h.hits) / double(h.length) * std::max(1.f, morphineClockRatio(r.mo.v[MqClock])); }
          else if (e == DeThrifty) x = thriftyPlayedShare(r.th);
          else { const auto h = mekanosHitsOf(r.mk);x = __builtin_popcount(h.hits) / double(h.length) * std::max(1.f, mekanosClockRatio(r.mk.v[MpClock])); }
          most = std::max(most, x);sum += x;++n;
        } }
      printf("BLANK KIT %s: %.2f hits a sixteenth on average, %.2f at most\n", drumaticEngineName(e), sum / std::max(1, n), most);
      check(sum / std::max(1, n) < .5 && most <= .8, std::string("no swarm in a kit as it comes: ") + drumaticEngineName(e));
    }
  }
  // ---- the FEEL (build 140): DENSITY is the share of the steps that play; RATCHETS off: no hit ever repeats;
  // COMPLEXITY 0: strictly the pattern, more: it plays up (skips, stops, loops, rushes, drags), never busier
  {
    int draws = 0, exact = 0, far = 0;double share = 0;
    for (uint32_t sd = 1; sd <= 300; ++sd) {
      HolosPatch p;holosDrawDrum(p, sd, -1, -1);HolosFeel f;f.density = int16_t(150 + sd % 6 * 100);holosApplyFeel(p, f);
      if (p.unit[HuSeq].kind != HkPattern) continue;
      int len = 0;const int n = __builtin_popcount(holosPatternHits(p.unit[HuSeq], &len));const int role = holosDrumRecipeRole(p.recipe);
      const float asked = feelShareOf(f.density, role == DrumKick ? RfGround : role == DrumSnare ? RfAnswer : role == DrumHats ? RfSteady : role == DrumTexture ? RfLong : RfMotif, 1.f / holosDivisionSteps(p.unit[HuSeq].v[0]));
      const int want = std::max(1, int(std::lround(asked * len)));
      ++draws; exact += n == want; share += double(n) / len - asked;
      far += std::abs(n - want) > std::max(2, len / 8);   // (steps of equal weight come in together: with few asked for, a loose pattern may bring four beats at once)
    }
    printf("DENSITY: %d of %d draws exact, off by %.3f on average\n", exact, draws, share / draws);
    { int all = 0, right = 0;   // a structured draw has no two steps of one weight: always the number asked for
      for (uint32_t sd = 1; sd <= 300; ++sd) { HolosPatch p;holosDrawDrum(p, sd, -1, -1);HolosFeel f;f.density = int16_t(150 + sd % 8 * 100);holosDrawRhythm(p, sd * 31, -1, &f);
        const auto &q = p.unit[HuSeq];if (q.kind != HkPattern || q.v[2] < HolosLooseStyles) continue;
        int len = 0;const int n = __builtin_popcount(holosPatternHits(q, &len));++all;right += std::abs(n - std::max(1, int(std::lround(feelShareOf(f.density, q.v[2] - HolosLooseStyles, 1.f / holosDivisionSteps(q.v[0])) * len)))) <= (n > 16 ? 1 : 0); }
      check(all > 250 && right == all, "DENSITY: a structured rhythm plays the steps asked for (" + std::to_string(right) + " of " + std::to_string(all) + ")"); }
    check(far * 100 <= draws * 3, "DENSITY: near the share asked for (" + std::to_string(far) + " of " + std::to_string(draws) + " far off)");
    check(exact * 10 >= draws * 8, "DENSITY: the number of hits asked for, nearly always exactly");
    // X held keeps the row's FEEL
    { DrumaticState g;drumaticDrawKit(g, 77);auto &r = g.row[0];r.feel.density = 350;int sum = 0, all = 0;
      for (int t = 0; t < 30; ++t) { drumaticDrawRhythm(g, 0, 900 + uint32_t(t));const auto &q = r.hol.unit[HuSeq];
        if (q.kind == HkPattern) { int len = 0;sum += __builtin_popcount(holosPatternHits(q, &len));all += len;
          check(q.v[5] == 0 && q.v[6] == int(std::lround(feelTurns(r.feel.complexity) * HolosPMax)), "X held: RATCHETS off and the row's COMPLEXITY"); } }
      check(all > 0 && std::fabs(double(sum) / all - feelShareOf(350, RfGround)) < .05, "X held: new rhythms at the row's DENSITY (" + std::to_string(sum) + " of " + std::to_string(all) + ")");
      // the RHYTHM tab moves the rhythm playing
      if (r.hol.unit[HuSeq].kind == HkPattern) { int len = 0;const int before = __builtin_popcount(holosPatternHits(r.hol.unit[HuSeq], &len));
        for (int i = 0; i < 4; ++i) drumaticSettingStep(r, DsDensity, 1, false, 0, 1);
        check(r.feel.density == 550 && __builtin_popcount(holosPatternHits(r.hol.unit[HuSeq], &len)) > before, "RIGHT on DENSITY: more hits now");
        drumaticSettingStep(r, DsRatchets, 1, false, 0, 1);check(r.feel.ratchets && r.hol.unit[HuSeq].v[5] == r.feel.ratchet, "RIGHT on RATCHETS (OFF): on, at their share");
        drumaticSettingStep(r, DsRatchets, 1, false, 0, 1);check(r.feel.ratchet == 300 && r.hol.unit[HuSeq].v[5] == 300, "and RIGHT again: more of them");
        check(drumaticSettingValue(r, DsRatchets) == "30%" && drumaticRowTabCount(1, DeHolos) == 8 && drumaticRowTabCount(1, DeBdsm) == 8 && drumaticRowTabCount(1, DeNeural) == 8, "shown: 30 %; eight RHYTHM rows in every engine"); } }
    // played: every hit on its step, once (COMPLEXITY 0, RATCHETS off); then with ratchets; then COMPLEXITY full
    auto play = [&](const HolosFeel &f, int &hits, int &pattern, double &closest, int &offStep) {
      HolosPatch p;holosDrawDrum(p, 11, holosDrumRecipeOfRole(DrumKick, 11), -1);
      for (int u = HuMod1; u <= HuMod4; ++u) p.unit[size_t(u)] = HolosModule{};
      auto &q = p.unit[HuSeq];q = HolosModule{};q.kind = HkPattern;q.seed = 12345;q.v[0] = 3;q.v[1] = 13;q.v[2] = 0;q.v[4] = 450;q.v[9] = 300;
      holosApplyFeel(p, f);
      pattern = __builtin_popcount(holosPatternHits(q));
      auto rack = HolosRack::make(p, 0, 2, 1);
      HolosCtx c;c.running = true;c.trim = 1;c.bpm = 120;c.swing = 0;
      std::vector<float> o(512);hits = 0;offStep = 0;closest = 1e9;double last = -1e9;
      const double step = 60.0 / 120 / 4 * 44100;
      for (int i = 0; i < 44100 * 16 / 256; ++i) {   // 16 s: 8 turns of 16 steps
        c.frame = double(i) * 256;rack->render(p, c, o.data(), 256);
        const auto &sg = rack->signal();
        for (int h = 0; h < sg.hits; ++h) { const double a = sg.at[size_t(h)];++hits;closest = std::min(closest, a - last);last = a;
          const double qq = a / step;if (std::fabs(qq - std::round(qq)) * step > 1.5) ++offStep; }
      }
    };
    int hits = 0, pattern = 0, off = 0;double closest = 0;
    HolosFeel strict;strict.complexity = 0;strict.density = 300;
    play(strict, hits, pattern, closest, off);
    check(off == 0 && std::abs(hits - pattern * 8) <= pattern, "COMPLEXITY 0, RATCHETS off: the pattern and nothing else (" + std::to_string(hits) + " hits, " + std::to_string(pattern) + " a turn)");
    HolosFeel ratch = strict;ratch.ratchets = true;ratch.ratchet = 1000;
    int hitsR = 0;play(ratch, hitsR, pattern, closest, off);
    check(hitsR > hits + 4 && closest < 60.0 / 120 / 4 * 44100 * .4, "RATCHETS on: hits repeat (" + std::to_string(hitsR) + " hits)");
    HolosFeel wild = strict;wild.complexity = 1000;
    int hitsW = 0;play(wild, hitsW, pattern, closest, off);
    check(closest > 60.0 / 120 / 4 * 44100 * .45 && hitsW <= hits * 13 / 10 + 2, "COMPLEXITY full, RATCHETS off: it plays up, never a ratchet, not much busier (" + std::to_string(hitsW) + " hits, closest " + std::to_string(int(closest)) + ")");
    printf("FEEL: strict %d hits, ratchets %d, complexity %d\n", hits, hitsR, hitsW);
  }
  // ---- the FEEL in BDSM, GLEETCH and NEURAL: X held draws at the row's DENSITY; RATCHETS off silences every repeat
  // (the engine's own included); COMPLEXITY moves the hits about, never much busier
  for (int e : {DeBdsm, DeGleetch, DeNeural}) {
    const std::string name = drumaticEngineName(e);
    DrumaticState g;drumaticDrawKit(g, 4040);drumaticSetEngine(g, e, 41);
    double share = 0;int n = 0;
    for (int k = 0; k < DrumaticRows; ++k) {
      auto &r = g.row[size_t(k)];r.feel.density = int16_t(k % 2 ? 400 : 600);r.feel.complexity = int16_t(k % 3 * 400);
      for (int t = 0; t < 6; ++t) {
        drumaticDrawRhythm(g, k, 700 + uint32_t(k * 31 + t));
        double got = 0;
        if (e == DeBdsm) { int len = 0;const uint32_t h = bdsmHits(r.bd, &len);got = len ? __builtin_popcount(h) / double(len) : 0;
          check(r.bd.v[BpCable1] != BcClockTrigger && r.bd.v[BpCable2] != BcClockTrigger, "BDSM: no CLOCK -> TRIGGER under a DENSITY"); }
        else if (e == DeGleetch) { got = r.gl.v[GpPulses] / double(gleetchLength(r.gl));check(r.gl.v[GpRatchet] == 0, "GLEETCH: RATCHETS off, RATCHET 0"); }
        else { got = neuralPlayedShare(r.ne);for (auto &q : r.ne.n) check(q[NnRatchets] == 0, "NEURAL: RATCHETS off, no repeats"); }
        const int role = e == DeBdsm ? bdsmRecipeRole(r.bd.recipe) : e == DeGleetch ? gleetchRecipeRole(r.gl.recipe) : 0;
        const int figure = role == DrumKick ? RfGround : role == DrumSnare ? RfAnswer : role == DrumHats ? RfSteady : role == DrumTexture ? RfLong : RfMotif;
        const float played = feelShare(r.feel.density);
        const double asked = e == DeNeural ? played * (.8f + .2f * played) : feelShareOf(r.feel.density, figure, e == DeBdsm ? bdsmTempoRatio(r.bd.v[BpTempo]) : gleetchClockRatio(r.gl.v[GpClock]));
        share += std::fabs(got - asked);++n;
      }
    }
    printf("FEEL %s: DENSITY off by %.3f on average\n", name.c_str(), share / n);
    check(share / n < .07, name + ": X held draws at the row's DENSITY");
    // played: hits over 16 s
    auto play = [&](const DrumaticRow &r, float complexity, int ratchetMode, std::vector<double> *times) {   // 0 off, 1 on (engine's own / BDSM's)
      int hits = 0;std::vector<float> o(1024), send(1024);
      BdsmVoice bv;GleetchVoice gv;NeuralVoices nv;
      for (int i = 0; i < 44100 * 16 / 256; ++i) {
        const double f = double(i) * 256;const HolosRowSignal *sg = nullptr;
        if (e == DeBdsm) { BdsmCtx c;c.running = true;c.bpm = 120;c.frame = f;c.complexity = complexity;c.ratchet = ratchetMode ? 1.f : 0.f;bv.render(r.bd, c, o.data(), 256);sg = &bv.sig; }
        else if (e == DeGleetch) { GleetchCtx c;c.running = true;c.bpm = 120;c.frame = f;c.complexity = complexity;c.noRatchets = !ratchetMode;gv.render(r.gl, c, o.data(), 256);sg = &gv.sig; }
        else { NeuralCtx c;c.running = true;c.bpm = 120;c.frame = f;c.complexity = complexity;c.noRatchets = !ratchetMode;nv.render(r.ne, c, o.data(), send.data(), 256);sg = &nv.sig;
          for (float x : nv.view.ratchet) if (x > .79f) ++hits; }   // (NEURAL's repeats: its ratchet lamps, not hits)
        hits += sg->hits;
        if (times) for (int h = 0; h < sg->hits; ++h) times->push_back(sg->at[size_t(h)]);
      }
      return hits;
    };
    auto r = g.row[2];   // DENSITY 60 % (with a hit or two a bar, one loop of COMPLEXITY doubles the count)
    if (e == DeGleetch) { r.gl.v[GpRatchet] = 1000;r.gl.v[GpGhost] = 0;r.gl.v[GpMutate] = 0; }
    if (e == DeNeural) for (auto &q : r.ne.n) { q[NnRatchets] = 2;q[NnRatchetChance] = 100; }
    std::vector<double> plain, wild;
    const int off = play(r, 0, 0, &plain), on = play(r, 0, 1, nullptr), turned = play(r, 1, 0, &wild);
    int base = off;
    if (e != DeBdsm) { auto q = r;if (e == DeGleetch) q.gl.v[GpRatchet] = 0;else for (auto &x : q.ne.n) x[NnRatchets] = 0;base = play(q, 0, 1, nullptr); }
    printf("FEEL %s: %d hits, %d with ratchets, %d at full COMPLEXITY\n", name.c_str(), off, on, turned);
    check(off == base, name + ": RATCHETS off plays as if there were none, whatever the knobs say");
    check(on > off + 4, name + ": RATCHETS on: hits repeat");
    check(off > 8 && turned <= off * 13 / 10 + 2 && turned >= off / 2 && plain != wild, name + ": COMPLEXITY moves the hits, not much busier");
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
    holosDrawDrum(lead.hol, 3, holosDrumRecipeOfRole(DrumKick, 3), -1);   // (a PATTERN: the lead itself follows nobody)
    holosDrawDrum(f.hol, 5, holosDrumRecipeOfRole(DrumHats, 5), 1);
    f.hol.unit[HuSeq] = HolosModule{};f.hol.unit[HuSeq].kind = HkFollow;
    { auto &m = f.hol.unit[HuSeq];m.v[0] = 0;m.v[1] = 2;m.v[2] = 3;m.v[3] = 1000;m.v[4] = 0;m.v[5] = 0;m.v[6] = 450;m.v[7] = 400;m.v[8] = 0; }
    holosCheck(f.hol);
    check((drumaticListensTo(f) & 1u) != 0, "the FOLLOW listens to row 1");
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
    // a blank session shows one row; F2 reaches the + at the end of the top line, ENTER adds the next row
    check(g.rows == 1 && g.selected == 0 && !g.plus, "a blank session: one row");
    check(g.row[0].hol.unit[HuSeq].kind != HkFollow, "alone, the row plays a PATTERN of its own");
    e.action(Action::NextTrack);check(g.plus && g.selected == 0, "F2: the +");
    e.action(Action::NextTrack);check(!g.plus && g.selected == 0, "F2 again: round to row 1");
    e.action(Action::PrevTrack);check(g.plus, "F1 from row 1: the +");
    g.playAll(true);check(g.row[0].playing && !g.row[1].playing, "SHIFT + PLAY plays only the rows shown");
    g.playAll(false);
    e.action(Action::Enter);check(g.rows == 2 && g.selected == 1 && !g.plus && e.notice == "ROW 2", "ENTER on +: row 2, selected");
    { auto st = g;st.row[0].playing = st.row[5].playing = true;DrumaticAudio a;a.submit(st, racksOf(st));a.activate(true);run(a, 1.5);a.report(st);
      check(st.meter[0] > 0 && st.meter[5] == 0 && st.hit[5] == 0, "a row past the + never plays"); }
    while (g.rows < DrumaticRows) { e.action(Action::NextTrack);check(g.plus, "F2 from the last row: the +");e.action(Action::Enter); }
    check(g.rows == DrumaticRows && g.selected == DrumaticRows - 1, "up to eight rows");
    e.action(Action::NextTrack);check(!g.plus && g.selected == 0, "eight rows: no + (F2 goes round)");
    for (int k = 0; k < DrumaticRows; ++k) { const auto &q = g.row[size_t(k)].hol.unit[HuSeq];check(q.kind != HkFollow || (q.v[0] != k && q.v[0] < g.rows), "a FOLLOW answers a row shown"); }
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
    g.selected = 0;e.action(Action::NextTrack);check(g.selected == 1, "F2: the next row");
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
    const auto dir = std::filesystem::temp_directory_path() / (std::to_string(getpid()) + "-drumatic-tests");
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
  // ================= a SNAPSHOT holds every parameter of every engine of every row, and so does its session
  {
    DrumaticState g;drumaticDrawKit(g, 4242);
    uint32_t z = 99;auto u = [&] { z = z * 1664525u + 1013904223u; return float(z >> 8) / 16777216.f; };
    for (int k = 0; k < DrumaticRows; ++k) {
      drumaticSetRowEngine(g, k, k % DrumaticEngines, 70 + uint32_t(k));
      for (int e2 = 0; e2 < DrumaticEngines; ++e2) if (e2 != k % DrumaticEngines) { auto t = g;drumaticSetRowEngine(t, k, e2, 80 + uint32_t(k));   // a patch of every engine in every row
        g.row[size_t(k)].hol = t.row[size_t(k)].hol;g.row[size_t(k)].bd = t.row[size_t(k)].bd;g.row[size_t(k)].gl = t.row[size_t(k)].gl;g.row[size_t(k)].ne = t.row[size_t(k)].ne;g.row[size_t(k)].bt = t.row[size_t(k)].bt;g.row[size_t(k)].mk = t.row[size_t(k)].mk;g.row[size_t(k)].mo = t.row[size_t(k)].mo;g.row[size_t(k)].th = t.row[size_t(k)].th; }
      auto &r = g.row[size_t(k)];
      r.value[GLevel] = u();r.tune = int(u() * 48) - 24;r.pan = u() * 2 - 1;r.width = u();r.filter = int(u() * GranolaFilterModes);r.cutoff = u();r.resonance = u();
      r.delay = u();r.reverb = u();r.mute = u() < .5f;r.solo = u() < .3f;r.playing = u() < .6f;r.lfoOff = u() < .5f;
      for (auto &l : r.lfo) { l.shape = uint8_t(u() * GranolaLfoShapes);l.rate = .05f + u() * 4;l.phase = u(); }
      for (auto &row : r.mod) for (auto &a : row) a = int8_t(int(u() * 200) - 100);
      for (auto &d : r.lfoDiv) d = uint8_t(u() * HolosSyncDivisions);
      r.clock = int(u() * DrumaticClocks);r.direction = int(u() * DrumaticDirections);r.swing = int(u() * 101) - 1;
      r.feel.density = int16_t(u() * 1000);r.feel.complexity = int16_t(u() * 1000);r.feel.ratchets = u() < .5f;r.feel.ratchet = int16_t(u() * 1000);
      r.bd.v[3] = int16_t(r.bd.v[3] + 1);r.gl.range[2] = int16_t(-300);r.ne.n[2][NnThreshold] = 5;r.ne.v[4][NvLevel] = 33;
      r.bt.st[3][SpPitch] = -7;r.bt.step[5] = ByteStep{6, true, true};r.bt.locked = 0x41;r.bt.lockCode[6] = 0xdeadbeefu;r.bt.chain[2][7] = 200;
      g.view[size_t(k)].serial = uint64_t(k + 1);for (int q = 0; q < 16; ++q) g.view[size_t(k)].memory.reg[size_t(q)] = int8_t(int(u() * 14) - 1);
      g.view[size_t(k)].memory.walk = int16_t(k - 2);g.view[size_t(k)].memory.degree = int16_t(3 * k);
    }
    g.tempo = 97;g.swing = 41;g.root = 5;g.scale = 3;g.fx.delayTime = 17;g.fx.reverbHigh = 83;g.fx.compRatio = 61;g.fx.compOn = true;g.fx.compMakeup = 44;g.lifeblood = true;g.rows = 6;
    drumaticStoreSnapshot(g, 63, nullptr);g.snapshots[63].bypass = true;
    const DrumaticState then = g;
    // everything moves
    for (int k = 0; k < DrumaticRows; ++k) { drumaticSetRowEngine(g, k, (k + 1) % DrumaticEngines, 5);drumaticDrawRow(g, k, 500 + uint32_t(k), -1);
      auto &r = g.row[size_t(k)];r.feel = HolosFeel{};r.feel.density = 999;r.value[GLevel] = .1f;r.pan = .9f;r.mute = !r.mute;r.playing = !r.playing;r.clock = 1;r.lfoDiv.fill(0);r.mod[0][0] = 77; }
    g.tempo = 150;g.swing = 0;g.root = 0;g.scale = 0;g.fx = GranolaFx{};g.lifeblood = false;g.rows = 2;
    drumaticRecallSnapshot(g, 63, nullptr);
    auto fxSame = [](const GranolaFx &a, const GranolaFx &b) { return a == b; };
    check(g.tempo == 97 && g.swing == 41 && g.root == 5 && g.scale == 3 && fxSame(g.fx, then.fx) && g.lifeblood && g.rows == 6, "a snapshot: the clock, the key, the effects, LIFEBLOOD, the rows shown");
    for (int k = 0; k < DrumaticRows; ++k) {
      auto want = then.row[size_t(k)];want.seqHeld = true;want.seqMemory = then.view[size_t(k)].memory;want.playing = want.playing && k < 6;
      const auto d = rowDiff(g.row[size_t(k)], want, 0);
      check(d.empty(), "a snapshot holds every parameter: row " + std::to_string(k + 1) + ", " + d);
    }
    check(g.row[0].seqRestore != then.row[0].seqRestore, "recalled: the SEQ's memory goes back into the racks");
    // the session file: the same snapshot, every parameter
    const auto dir = std::filesystem::temp_directory_path() / (std::to_string(getpid()) + "-drumatic-snap-tests");
    std::filesystem::remove_all(dir);std::string err;LifebloodSession net;
    check(saveDrumatic(g, net, dir.string(), 0, err), "saved: " + err);
    DrumaticState back;LifebloodSession net2;
    check(loadDrumatic(back, net2, dir.string(), 0, err), "loaded: " + err);
    check(back.rows == 6, "the session: the rows shown");
    const auto &n0 = g.snapshots[63], &n1 = back.snapshots[63];
    check(back.stored[63] && n1.rows == 6 && n1.bypass && n1.tempo == 97 && n1.swing == 41 && n1.root == 5 && n1.scale == 3 && fxSame(n1.fx, n0.fx) && n1.lifeblood, "the session's snapshot: clock, key, effects, LIFEBLOOD, BYPASS, rows");
    for (int k = 0; k < DrumaticRows; ++k) {
      const auto d = rowDiff(n1.row[size_t(k)], n0.row[size_t(k)], 1e-5f);
      check(d.empty(), "the session's snapshot holds every parameter: row " + std::to_string(k + 1) + ", " + d);
    }
    { DrumaticAudio a;auto st = g;st.row[0].engine = DeHolos;for (auto &r : st.row) r.playing = false;st.row[0].playing = true;
      auto racks = racksOf(st);a.submit(st, racks);a.activate(true);run(a, .2);
      ++st.row[0].seqRestore;st.row[0].seqHeld = true;for (auto &v : st.row[0].seqMemory.reg) v = 4;st.row[0].seqMemory.walk = 6;
      a.submit(st, racks);run(a, .05);a.report(st);
      check(st.view[0].memory.reg[0] == 4 && st.view[0].memory.walk == 6, "the rack takes the SEQ's memory back"); }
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
      e.action(Action::TrackSettings);check(e.page == Page::DrumaticSettings, "ROW SETTINGS");
      g.setting = DsEngine;e.action(Action::Right);check(g.row[0].engine == DeBdsm && g.row[0].bd.seed && g.row[1].engine == DeHolos, "ENGINE: row 1 plays BDSM, a voice drawn; row 2 still HOLOS");
      e.action(Action::TrackSettings);check(e.page == Page::DrumaticRow, "back to the row");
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
      e.shift = true;e.action(Action::RandomizeColumn);e.shift = false;check(e.noticeDetail == drumaticRowName(r), "SHIFT + X: a whole voice");
      e.action(Action::TrackSettings);g.setting = DsClock;check(drumaticSettingName(DsClock, r.engine) == std::string("TEMPO"), "RHYTHM: CLOCK is the TEMPO");
      { const int t0 = r.bd.v[BpTempo];e.action(e.page == Page::DrumaticSettings ? Action::Right : Action::Right);check(r.bd.v[BpTempo] == std::min(t0 + 1, BdsmTempos - 1), "TEMPO from ROW SETTINGS"); }
      e.action(Action::TrackSettings);
      g.snapshotSlot = 2;drumaticStoreSnapshot(g, 2, nullptr);
      const BdsmPatch kept = r.bd;
      drumaticSetEngine(g, DeHolos, 3);drumaticDrawRow(g, 0, 5, -1);
      drumaticRecallSnapshot(g, 2, nullptr);check(r.engine == DeBdsm && r.bd.v == kept.v && r.bd.seed == kept.seed, "a snapshot holds the engine and the voices");
      const auto dir = std::filesystem::temp_directory_path() / (std::to_string(getpid()) + "-drumatic-bdsm-tests");
      std::filesystem::remove_all(dir);std::string err;
      r.bd.gen[3] = 7;
      check(saveDrumatic(g, *e.drumaticLifeblood, dir.string(), 1, err), "a BDSM session saves: " + err);
      DrumaticState back;LifebloodSession net;
      check(loadDrumatic(back, net, dir.string(), 1, err), "and loads: " + err);
      bool same = back.row[0].engine == DeBdsm && back.snapshots[2].row[0].engine == DeBdsm && back.row[1].engine == g.row[1].engine;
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
      // (the second bar: the leveller weighs how bright the drum is, and has settled by then)
      double spread = 0, rep = 0;for (int i = 2; i < 16; ++i) { spread += std::fabs(moved[size_t(i + 16)] - moved[size_t(i + 15)]); rep += std::fabs(moved[size_t(i)] - moved[size_t(i + 16)]); }
      double flatSpread = 0;for (int i = 2; i < 16; ++i) flatSpread += std::fabs(flat[size_t(i + 16)] - flat[size_t(i + 15)]);
      check(spread > flatSpread * 2 + 1e-6, "CUTOFF's range: the hits differ from each other");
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
      e.action(Action::TrackSettings);check(e.page == Page::DrumaticSettings, "ROW SETTINGS");
      g.setting = DsEngine;e.action(Action::Right);e.action(Action::Right);check(g.row[0].engine == DeGleetch && g.row[0].gl.seed, "ENGINE: GLEETCH, a part drawn");
      e.action(Action::TrackSettings);check(e.page == Page::DrumaticRow, "back to the row");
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
      e.shift = true;e.action(Action::RandomizeColumn);e.shift = false;check(e.noticeDetail == drumaticRowName(r), "SHIFT + X: a whole part");
      e.action(Action::TrackSettings);g.setting = DsLength;check(drumaticSettingName(DsLength, r.engine) == std::string("STEPS"), "RHYTHM: LENGTH is the STEPS");
      e.action(Action::TrackSettings);
      g.snapshotSlot = 2;drumaticStoreSnapshot(g, 2, nullptr);
      const GleetchPatch kept = r.gl;
      drumaticSetEngine(g, DeHolos, 3);drumaticDrawRow(g, 0, 5, -1);
      drumaticRecallSnapshot(g, 2, nullptr);check(r.engine == DeGleetch && r.gl.v == kept.v && r.gl.range == kept.range && r.gl.seed == kept.seed, "a snapshot holds the engine and the parts");
      const auto dir = std::filesystem::temp_directory_path() / (std::to_string(getpid()) + "-drumatic-gleetch-tests");
      std::filesystem::remove_all(dir);std::string err;
      r.gl.range[GpPitchRelease] = -350;
      check(saveDrumatic(g, *e.drumaticLifeblood, dir.string(), 1, err), "a GLEETCH session saves: " + err);
      DrumaticState back;LifebloodSession net;
      check(loadDrumatic(back, net, dir.string(), 1, err), "and loads: " + err);
      bool same = back.row[0].engine == DeGleetch && back.snapshots[2].row[0].engine == DeGleetch;
      for (int k = 0; k < DrumaticRows; ++k) { const auto &x = back.row[size_t(k)].gl, &y = g.row[size_t(k)].gl; same &= x.v == y.v && x.range == y.range && x.seed == y.seed && x.recipe == y.recipe; }
      check(same, "the session holds the engine, every part, its ranges and its loop");
      std::filesystem::remove_all(dir);
    }
  }
  // ================= NEURAL: a whole Axon 3 in a row: seven neurons, seven voices
  {
    check(neuralRecipes() >= 12, "a dozen NEURAL recipes");
    { std::set<std::string> names;for (int r = 0; r < neuralRecipes(); ++r) names.insert(neuralRecipeName(r));check(int(names.size()) == neuralRecipes(), "every NEURAL recipe its own name"); }
    // the manual's SIMPLE BEAT: 1 (the hat) fires on every pulse; 2 (the kick) hears 1, THRESHOLD 3, OFFSET 3: the
    // beats; 3 (the snare) hears the kick, THRESHOLD 1, OFFSET 0: the backbeat
    {
      NeuralPatch p;
      p.n[0][NnThreshold] = 0;p.n[1][NnThreshold] = 3;p.n[1][NnOffset] = 3;p.n[2][NnThreshold] = 1;p.n[2][NnOffset] = 0;
      for (int i = 3; i < NeuralNeurons; ++i) p.n[size_t(i)][NnThreshold] = 4;
      check(neuralToggle(p, 0, 1) && neuralToggle(p, 1, 2), "wired: 1 > 2 > 3");
      uint8_t f[16];neuralPattern(p, f, 16);
      bool ok = true;
      for (int k = 0; k < 16; ++k) ok &= (f[k] & 1) && bool(f[k] >> 1 & 1) == (k % 4 == 0) && bool(f[k] >> 2 & 1) == (k % 8 == 4) && !(f[k] >> 3);
      check(ok, "SIMPLE BEAT: hats on every sixteenth, the kick on the beats, the snare on 2 and 4");
      check(!neuralToggle(p, 2, 0) && !(p.to[2] & 1), "no loops: 3 cannot send back to 1");
      check(!neuralCanConnect(p, 1, 1), "nor to itself");
      check(neuralToggle(p, 0, 1) && !(p.to[0] >> 1 & 1), "a second toggle cuts it");
      // one pulse heard twice counts twice: 3 hears 1 and 2
      NeuralPatch q;q.n[0][NnThreshold] = 0;q.n[1][NnThreshold] = 0;q.n[2][NnThreshold] = 1;
      neuralToggle(q, 0, 1);neuralToggle(q, 0, 2);neuralToggle(q, 1, 2);
      neuralPattern(q, f, 4);check((f[0] >> 2 & 1) && (f[1] >> 2 & 1), "two pulses at once: both counted");
    }
    // the draws: the same for a seed, every neuron reachable, no loops, and X held never the same rhythm
    for (int r = 0; r < neuralRecipes(); ++r) {
      NeuralPatch a, b;neuralDraw(a, 300 + uint32_t(r), r);neuralDraw(b, 300 + uint32_t(r), r);
      check(a.v == b.v && a.n == b.n && a.to == b.to && a.recipe == r, std::string("a NEURAL draw is the same for a seed: ") + neuralRecipeName(r));
      check(neuralReached(a) == 0x7f, std::string("every neuron hears the clock: ") + neuralRecipeName(r));
      NeuralSeq sq;sq.reset(a);for (int k = 0; k < 64; ++k) sq.pulse(a);   // (a loop would never finish its order)
      uint8_t f0[64], f1[64];neuralPattern(a, f0, 64);
      NeuralPatch c = a;neuralDrawRhythm(c, 9 + uint32_t(r));neuralPattern(c, f1, 64);
      check(std::memcmp(f0, f1, 64) || c.seed != a.seed, std::string("X held: a new rhythm: ") + neuralRecipeName(r));
      { NeuralPatch d = a;bool always = true;
        for (int k = 0; k < 40; ++k) { const int t = d.n[0][NnThreshold];neuralDrawRhythm(d, 77 + uint32_t(k * 13 + r));always &= d.n[0][NnThreshold] != t; }
        check(always, std::string("X held: neuron 1 always takes another rate: ") + neuralRecipeName(r)); }
      check(c.v == a.v, "and the voices kept");
      int any = 0;for (int k = 0; k < 64; ++k) any |= f0[k];
      check(any & 1, "the clock's neuron fires");
    }
    { NeuralPatch a;neuralDraw(a, 55, 0);const auto was = a.v;neuralVary(a, 3, .8f);check(a.v != was, "a variation moves the voices");
      const auto net = a.to;neuralDrawSection(a, 2, NsecFilter, 8);check(a.to == net, "SHIFT + B on FILTER: the network kept");
      neuralDrawSection(a, 0, NsecNetwork, 9);check(neuralReached(a) == 0x7f, "SHIFT + B on NETWORK: a new one, every neuron heard"); }
    // a kit of NEURAL rows plays: audible, bounded, finite, cheap
    {
      DrumaticState g;drumaticDrawKit(g, 2026);
      drumaticSetEngine(g, DeNeural, 91);
      for (int k = 0; k < DrumaticRows; ++k) check(g.row[size_t(k)].engine == DeNeural && g.row[size_t(k)].ne.seed, "ENGINE NEURAL: every row a network");
      g.playAll(true);
      DrumaticAudio a;auto racks = racksOf(g);a.submit(g, racks);
      const auto t0 = std::chrono::steady_clock::now();
      auto out = run(a, 6);
      const double cpu = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count() / 6;
      double sum = 0;float peak = 0;bool finite = true;
      for (size_t i = 44100 * 2; i < out.size(); ++i) { finite &= std::isfinite(out[i]);sum += double(out[i]) * out[i];peak = std::max(peak, std::fabs(out[i])); }
      const double rms = std::sqrt(sum / double(out.size() - 44100 * 2));
      printf("NEURAL kit (8 rows, 56 voices): rms %.3f, peak %.3f, cpu %.2f%%\n", rms, peak, cpu * 100);
      check(finite && peak <= .98f && rms > .02, "eight NEURAL rows play, limited");
      DrumaticState s;a.report(s);
      float fired = 0;for (int i = 0; i < NeuralNeurons; ++i) fired = std::max(fired, s.neView[0].fire[size_t(i)]);
      check(s.neView[0].pulse > 0 && s.beat > 10, "the plates read NEURAL's network");
      // every recipe alone: audible and bounded
      for (int r = 0; r < neuralRecipes(); ++r) {
        DrumaticState one;drumaticDrawKit(one, 7);
        for (int k = 0; k < DrumaticRows; ++k) one.row[size_t(k)].playing = false;
        drumaticSetRowEngine(one, 0, DeNeural, 11);neuralDraw(one.row[0].ne, 400 + uint32_t(r), r);one.row[0].playing = true;
        DrumaticAudio b;b.submit(one, racks);auto o = run(b, 4);
        float pk = 0;bool fin = true;for (float x : o) { fin &= std::isfinite(x);pk = std::max(pk, std::fabs(x)); }
        check(fin && pk > .02f && pk <= .98f, std::string("NEURAL recipe plays: ") + neuralRecipeName(r) + " peak " + std::to_string(pk));
      }
      // mixed: a row of each engine side by side
      drumaticSetRowEngine(g, 1, DeHolos, 1);drumaticSetRowEngine(g, 2, DeBdsm, 2);drumaticSetRowEngine(g, 3, DeGleetch, 3);
      a.submit(g, racks);auto mixed = run(a, 2);
      float p2 = 0;bool f2 = true;for (float x : mixed) { f2 &= std::isfinite(x);p2 = std::max(p2, std::fabs(x)); }
      check(f2 && p2 > .01f && p2 <= .98f, "four engines in one session, a row each");
    }
    // the controls, the session and the snapshots
    {
      Editor e;e.openDrumatic();auto &g = *e.drumatic;
      e.action(Action::TrackSettings);g.setting = DsEngine;
      for (int k = 0; k < 3; ++k) e.action(Action::Right);
      check(g.row[0].engine == DeNeural && g.row[0].ne.seed && e.noticeDetail == "NEURAL", "ENGINE: NEURAL, a network drawn");
      check(drumaticSettingName(DsDirection, DeNeural) == std::string("RESET") && drumaticSettingName(DsLength, DeNeural) == std::string("THRESHOLDS"), "RHYTHM: RESET and THRESHOLDS");
      e.action(Action::TrackSettings);check(e.page == Page::DrumaticRow, "back to the row");
      auto &r = g.row[0];
      g.neSection[0] = NsecNetwork;g.neNeuron[0] = 0;g.neTarget[0] = 1;
      e.shift = true;e.action(Action::Down);e.shift = false;check(g.neNeuron[0] == 1, "SHIFT + DOWN: the next neuron");
      g.neNeuron[0] = 0;g.neTarget[0] = 1;
      for (int k = 0; k < NeuralNeurons; ++k) r.ne.to[size_t(k)] = 0;
      r.ne.to[0] = 1 << 1;
      e.action(Action::Down);check(g.neTarget[0] == 2, "DOWN on NETWORK: the target");
      e.action(Action::Right);check(r.ne.to[0] >> 2 & 1, "RIGHT: 3 listens to 1");
      e.action(Action::Left);check(!(r.ne.to[0] >> 2 & 1), "LEFT: cut");
      e.action(Action::Enter);check(r.ne.to[0] >> 2 & 1, "ENTER toggles");
      g.neNeuron[0] = 2;g.neTarget[0] = 0;e.action(Action::Right);check(!(r.ne.to[2] & 1) && e.notice == "NO LOOPS", "a loop refused");
      e.shift = true;e.action(Action::Right);e.shift = false;check(g.neSection[0] == NsecNeuron, "SHIFT + RIGHT: the next section");
      g.neNeuron[0] = 1;g.neCell[0][NsecNeuron] = 0;
      { const int t = r.ne.n[1][NnThreshold];e.action(Action::Right);check(r.ne.n[1][NnThreshold] == std::min(t + 1, NeuralMaxThreshold) && e.notice == neuralNeuronName(NnThreshold), "RIGHT turns THRESHOLD"); }
      g.neSection[0] = NsecOsc;g.neCell[0][NsecOsc] = 0;
      { const int t = r.ne.v[1][NvTune];e.action(Action::Right);check(r.ne.v[1][NvTune] != t && e.notice == neuralVoiceName(NvTune), "RIGHT turns the voice's TUNE"); }
      const uint32_t t = r.bdTrigger;e.action(Action::Enter);check(r.bdTrigger == t + 1, "ENTER: the neuron's voice struck");
      { const NeuralPatch w = r.ne;g.neSection[0] = NsecFilter;e.action(Action::LockParams);
        check(r.ne.to == w.to && r.ne.v[0] == w.v[0] && r.ne.v[1] != w.v[1] && e.notice == "FILTER" && e.noticeDetail == "RANDOM", "SHIFT + B held: neuron 2's FILTER drawn anew, the rest kept"); }
      const NeuralPatch was = r.ne;
      e.action(Action::RandomizeColumn);check((r.ne.to != was.to || r.ne.seed != was.seed) && e.noticeDetail == "NEW RHYTHM", "X held: a new rhythm");
      e.shift = true;e.action(Action::RandomizeColumn);e.shift = false;check(e.noticeDetail == drumaticRowName(r), "SHIFT + X: a whole network");
      g.snapshotSlot = 2;drumaticStoreSnapshot(g, 2, nullptr);
      const NeuralPatch kept = r.ne;
      drumaticSetEngine(g, DeHolos, 3);drumaticDrawRow(g, 0, 5, -1);
      drumaticRecallSnapshot(g, 2, nullptr);check(r.engine == DeNeural && r.ne.v == kept.v && r.ne.to == kept.to && r.ne.n == kept.n, "a snapshot holds the engine and the network");
      const auto dir = std::filesystem::temp_directory_path() / (std::to_string(getpid()) + "-drumatic-neural-tests");
      std::filesystem::remove_all(dir);std::string err;
      r.ne.shift = 5;r.ne.reset = 3;
      drumaticSetRowEngine(g, 4, DeGleetch, 4);
      check(saveDrumatic(g, *e.drumaticLifeblood, dir.string(), 1, err), "a NEURAL session saves: " + err);
      DrumaticState back;LifebloodSession net;
      check(loadDrumatic(back, net, dir.string(), 1, err), "and loads: " + err);
      bool same = back.snapshots[2].row[0].engine == DeNeural && back.snapshots[2].row[0].ne.to == kept.to;
      for (int k = 0; k < DrumaticRows; ++k) { const auto &x = back.row[size_t(k)], &y = g.row[size_t(k)];
        same &= x.engine == y.engine && x.ne.v == y.ne.v && x.ne.n == y.ne.n && x.ne.to == y.ne.to && x.ne.role == y.ne.role && x.ne.seed == y.ne.seed && x.ne.recipe == y.ne.recipe && x.ne.reset == y.ne.reset && x.ne.shift == y.ne.shift; }
      check(same, "the session holds each row's engine, every neuron and voice");
      std::filesystem::remove_all(dir);
    }
  }
  // ================= BYTEME: a Relic Waves in a row, on BITSTREAM; one RELIC FX bus for every BYTEME row
  {
    check(byteRecipes() >= 16, "sixteen BYTEME recipes");
    { std::set<std::string> names;for (int r = 0; r < byteRecipes(); ++r) names.insert(byteRecipeName(r));check(int(names.size()) == byteRecipes(), "every BYTEME recipe its own name"); }
    {
      DrumaticState g;drumaticDrawKit(g, 2026);
      drumaticSetEngine(g, DeByteme, 91);
      for (int k = 0; k < DrumaticRows; ++k) check(g.row[size_t(k)].engine == DeByteme && g.row[size_t(k)].bt.seed, "ENGINE BYTEME: every row a Relic");
      g.playAll(true);
      DrumaticAudio a;auto racks = racksOf(g);a.submit(g, racks);kitsReady(a, g, racks);
      bool thumbs = true;for (int k = 0; k < DrumaticRows; ++k) { int sum = 0; for (auto &pk : g.btThumbs[size_t(k)].peak) for (auto v : pk) sum += v; thumbs &= sum > 0; }
      check(thumbs, "every BYTEME row's twelve sounds, made and pictured");
      const auto t0 = std::chrono::steady_clock::now();
      auto out = run(a, 6);
      const double cpu = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count() / 6;
      double sum = 0;float peak = 0;bool finite = true;
      for (size_t i = 44100 * 2; i < out.size(); ++i) { finite &= std::isfinite(out[i]);sum += double(out[i]) * out[i];peak = std::max(peak, std::fabs(out[i])); }
      const double rms = std::sqrt(sum / double(out.size() - 44100 * 2));
      printf("BYTEME kit (8 rows, 96 sounds): rms %.3f, peak %.3f, cpu %.2f%%\n", rms, peak, cpu * 100);
      check(finite && peak <= .98f && rms > .02, "eight BYTEME rows play, limited");
      DrumaticState s = g;a.report(s);
      int steps = 0;for (int i = 0; i < ByteLoopMax; ++i) steps += s.btView[0].steps[size_t(i)] >= 0;
      check(steps > 0 && s.view[0].drumLength == byteLength(g.row[0].bt), "the plates read BITSTREAM's pass");
      // every recipe alone: audible and bounded, its return through the RELIC bus
      for (int r = 0; r < byteRecipes(); ++r) {
        DrumaticState one;drumaticDrawKit(one, 7);
        for (int k = 0; k < DrumaticRows; ++k) one.row[size_t(k)].playing = false;
        drumaticSetRowEngine(one, 0, DeByteme, 11);byteDraw(one.row[0].bt, 400 + uint32_t(r), r);one.row[0].playing = true;one.row[0].feel.density = 400;
        DrumaticAudio b;b.submit(one, racks);kitsReady(b, one, racks);auto o = run(b, 4);
        float pk = 0;bool fin = true;for (float x : o) { fin &= std::isfinite(x);pk = std::max(pk, std::fabs(x)); }
        check(fin && pk > .02f && pk <= .98f, std::string("BYTEME recipe plays: ") + byteRecipeName(r) + " peak " + std::to_string(pk));
      }
      // the RELIC FX bus: a row that sends to it hears its return in its own lane, and the tail rings after STOP
      {
        DrumaticState one;drumaticDrawKit(one, 9);
        for (int k = 0; k < DrumaticRows; ++k) one.row[size_t(k)].playing = false;
        drumaticSetRowEngine(one, 2, DeByteme, 12);auto &r = one.row[2];
        for (auto &st : r.bt.st) { st[SpReverb] = 100; st[SpEcho] = 80; st[SpGate] = 20; }
        r.playing = true;r.feel.density = 500;
        DrumaticAudio b;b.submit(one, racks);kitsReady(b, one, racks);run(b, 3);
        r.playing = false;++one.revision;b.submit(one, racks);
        auto tail = run(b, .8);
        float late = 0;for (size_t i = size_t(.3 * 44100) * 2; i < tail.size(); ++i) late = std::max(late, std::fabs(tail[i]));
        check(late > .003f, "STOP: the RELIC bus's tail rings on (" + std::to_string(late) + ")");
      }
      // mixed: a row of each engine side by side
      drumaticSetRowEngine(g, 1, DeHolos, 1);drumaticSetRowEngine(g, 2, DeBdsm, 2);drumaticSetRowEngine(g, 3, DeGleetch, 3);drumaticSetRowEngine(g, 4, DeNeural, 4);
      a.submit(g, racks);auto mixed = run(a, 2);
      float p2 = 0;bool f2 = true;for (float x : mixed) { f2 &= std::isfinite(x);p2 = std::max(p2, std::fabs(x)); }
      check(f2 && p2 > .01f && p2 <= .98f, "five engines in one session, a row each");
    }
    // the controls, the session and the snapshots
    {
      Editor e;e.openDrumatic();auto &g = *e.drumatic;
      e.action(Action::TrackSettings);g.setting = DsEngine;
      for (int k = 0; k < 4; ++k) e.action(Action::Right);
      check(g.row[0].engine == DeByteme && g.row[0].bt.seed && e.noticeDetail == "BYTEME", "ENGINE: BYTEME, a Relic drawn");
      check(drumaticSettingName(DsLength, DeByteme) == std::string("STEPS") && drumaticSettingName(DsShift, DeByteme) == std::string("ROTATE"), "RHYTHM: STEPS and ROTATE");
      { auto &r = g.row[0];const int len = byteLength(r.bt);g.setting = DsShift;r.bt.v[YpRotate] = int16_t(len - 1);e.action(Action::Right);check(r.bt.v[YpRotate] == 0, "ROTATE wraps round the loop"); }
      e.action(Action::TrackSettings);check(e.page == Page::DrumaticRow, "back to the row");
      auto &r = g.row[0];
      g.btSection[0] = BsecCode;g.btCell[0][BsecCode] = 0;
      const uint32_t c0 = r.bt.code;
      e.action(Action::Right);check(r.bt.code != c0 && e.notice == "CODE" && e.noticeDetail == byteCodeText(r.bt.code), "RIGHT on CODE: the next code");
      const uint32_t c1 = r.bt.code;e.action(Action::Right);
      e.action(Action::Left);check(r.bt.code == c1, "LEFT: back through the codes played");
      e.action(Action::Left);check(r.bt.code == c0, "and back again");
      e.action(Action::Down);e.action(Action::Right);e.action(Action::Right);check(g.btPad[0] == 2, "PAD: the cursor");
      e.action(Action::Down);e.action(Action::Right);check(r.bt.locked == 1u << 2 && r.bt.lockCode[2] == r.bt.code, "LOCK: the pad keeps its code");
      e.action(Action::Up);e.action(Action::Up);e.action(Action::Right);check(bytePadCode(r.bt, 2) == c0 && bytePadCode(r.bt, 3) == r.bt.code && r.bt.code != c0, "a new code: the locked pad stays");
      e.shift = true;e.action(Action::Down);e.shift = false;check(g.btPad[0] == 3, "SHIFT + DOWN: the next pad");
      const uint32_t t = r.bdTrigger;e.action(Action::Enter);check(r.bdTrigger == t + 1, "ENTER: the pad struck");
      e.shift = true;e.action(Action::Right);e.shift = false;check(g.btSection[0] == BsecSound, "SHIFT + RIGHT: SOUND");
      g.btCell[0][BsecSound] = 1;{ const int v = r.bt.v[YpVolume];e.action(Action::Left);check(r.bt.v[YpVolume] == v - 1 && e.notice == byteParamName(YpVolume), "LEFT turns VOLUME"); }
      g.btSection[0] = BsecStates;g.btCell[0][BsecStates] = 0;e.action(Action::Right);check(g.btState[0] == 1, "STATES: the STATE chosen");
      g.btCell[0][BsecStates] = 1 + SpPitch;{ const int v = r.bt.st[1][SpPitch];e.action(Action::Right);check(r.bt.st[1][SpPitch] == std::min(v + 1, 24) && e.notice == "PITCH", "RIGHT turns STATE 2's PITCH"); }
      g.btSection[0] = BsecSteps;r.bt.v[YpSource] = BsBits;g.btCell[0][BsecSteps] = 2;e.action(Action::Right);check(g.btStep[0] == 1, "STEPS: the step chosen");
      g.btCell[0][BsecSteps] = 3;{ const int v = r.bt.step[1].state;e.action(Action::Right);check(r.bt.step[1].state == (v + 1) % ByteStates && r.bt.step[1].lock, "STEP STATE: set, and held on the step"); }
      g.btCell[0][BsecSteps] = 5;e.action(Action::Right);check(r.bt.step[1].glide, "GLIDE on");
      { const BytePatch w = r.bt;g.btSection[0] = BsecStates;e.action(Action::LockParams);
        check(r.bt.st != w.st && r.bt.code == w.code && r.bt.v == w.v && e.notice == "STATES" && e.noticeDetail == "RANDOM", "SHIFT + B held: the STATES drawn anew, the rest kept"); }
      { const uint32_t h0 = byteHits(r.bt, feelBreakShare(r.feel.density));e.action(Action::RandomizeColumn);check(byteHits(r.bt, feelBreakShare(r.feel.density)) != h0 && e.noticeDetail == "NEW RHYTHM", "X held: a new rhythm"); }
      e.shift = true;e.action(Action::RandomizeColumn);e.shift = false;check(e.noticeDetail == drumaticRowName(r), "SHIFT + X: a whole Relic");
      g.snapshotSlot = 2;drumaticStoreSnapshot(g, 2, nullptr);
      const BytePatch kept = r.bt;
      drumaticSetEngine(g, DeHolos, 3);drumaticDrawRow(g, 0, 5, -1);
      drumaticRecallSnapshot(g, 2, nullptr);check(r.engine == DeByteme && r.bt.code == kept.code && r.bt.st == kept.st && r.bt.v == kept.v, "a snapshot holds the engine and the Relic");
      const auto dir = std::filesystem::temp_directory_path() / (std::to_string(getpid()) + "-drumatic-byteme-tests");
      std::filesystem::remove_all(dir);std::string err;
      check(saveDrumatic(g, *e.drumaticLifeblood, dir.string(), 1, err), "a BYTEME session saves: " + err);
      DrumaticState back;LifebloodSession net;
      check(loadDrumatic(back, net, dir.string(), 1, err), "and loads: " + err);
      bool same = back.snapshots[2].row[0].engine == DeByteme && back.snapshots[2].row[0].bt.code == kept.code;
      for (int k = 0; k < DrumaticRows; ++k) { const auto &x = back.row[size_t(k)], &y = g.row[size_t(k)];
        same &= x.engine == y.engine && x.bt.code == y.bt.code && x.bt.st == y.bt.st && x.bt.v == y.bt.v && x.bt.locked == y.bt.locked && x.bt.seed == y.bt.seed && x.bt.chain == y.bt.chain;
        for (int i = 0; i < ByteLoopMax; ++i) same &= x.bt.step[size_t(i)].state == y.bt.step[size_t(i)].state && x.bt.step[size_t(i)].glide == y.bt.step[size_t(i)].glide && x.bt.step[size_t(i)].lock == y.bt.step[size_t(i)].lock; }
      check(same, "the session holds each row's engine, its code, STATES and steps");
      std::filesystem::remove_all(dir);
    }
  }
  // ================= MEKANOS: a macro oscillator on a sequencer of rules, chains and rows heard
  {
    check(mekanosRecipes() >= 64, "sixty-four MEKANOS recipes");
    { bool kits = true;int bent = 0, voices = 0, many = 0;std::set<int> models;
      for (int r = 0; r < mekanosRecipes(); ++r) for (uint32_t t = 0; t < 6; ++t) {
        MekanosPatch p;mekanosDraw(p, 3000 + uint32_t(r) * 31 + t, r, 1);
        kits &= p.sounds >= 3 && p.sounds <= MekanosSounds;
        std::set<int> heard;for (int i = 0; i < mekanosLength(p); ++i) heard.insert(p.step[size_t(i)].sound);
        many += heard.size() >= 3;bent += p.bentPreset > 0;voices += p.v[MpVoices] != MvOff;
        for (int k = 0; k < p.sounds; ++k) models.insert(mekanosSoundValue(p, k, MpModel));
      }
      const int n = mekanosRecipes() * 6;
      printf("MEKANOS draws: %d of %d with 3+ sounds on the loop, BENT %d, VOICES %d, %zu models\n", many, n, bent, voices, models.size());
      check(kits && many > n * 3 / 4, "a MEKANOS recipe is a kit, its sounds spread over the loop");
      check(bent > n / 5 && bent < n * 4 / 5 && voices > n / 5 && voices < n * 4 / 5, "recipes draw BENT and VOICES, not always");
      check(int(models.size()) >= 40, "the kits reach most of the models"); }
    { check(bentPresets() == 24 && std::string(bentPresetName(0)) == "LOW WOBBLE", "BENT's 24 presets");
      MekanosPatch p;mekanosDraw(p, 4242, 0, 0);
      p.bentPreset = 0;mekanosEngineStep(p, MeBent, 1, false);check(p.bentPreset == 1 && p.bent == bentPreset(0), "ENGINE: BENT turned on loads its first preset");
      check(mekanosEngineText(p, MeBent) == std::string("LOW WOBBLE") && !mekanosEngineQuiet(p, MeMix), "ENGINE: BENT named, its knobs awake");
      mekanosEngineStep(p, MeBent, -1, false);check(p.bentPreset == 0 && mekanosEngineQuiet(p, MeMix), "ENGINE: BENT OFF, its knobs asleep");
      p.v[MpVoices] = MvOff;mekanosEngineStep(p, MeVoices, 1, false);check(p.v[MpVoices] == MvKit && mekanosEngineText(p, MeVoices) == std::string("KIT"), "ENGINE: VOICES KIT");
      // BENT on a row: the sound changed, bounded
      auto render = [](const MekanosPatch &q) {
        MekanosVoice v;MekanosCtx c;c.running = true;c.bpm = 160;std::vector<float> o;float buf[512];
        for (int b = 0; b < 400; ++b) { c.frame = b * 256.0;v.render(q, c, buf, 256);o.insert(o.end(), buf, buf + 256); }
        return o;
      };
      MekanosPatch dry = p;dry.bentPreset = 0;MekanosPatch wet = p;wet.bentPreset = 8;wet.bent = bentPreset(7);   // CRUNCH
      const auto a = render(dry), b = render(wet);double diff = 0;float pk = 0;bool fin = true;
      for (size_t i = 0; i < a.size(); ++i) { diff += std::fabs(a[i] - b[i]); pk = std::max(pk, std::fabs(b[i])); fin &= std::isfinite(b[i]); }
      check(fin && pk <= .98f && diff / double(a.size()) > 1e-3, "BENT changes the row's sound, bounded"); }
    { // VOICES: KIT plays other sounds of the kit on the steps (the pattern's chaos, the same each time)
      MekanosPatch p;mekanosDraw(p, 515, 0, 0);p.sounds = 3;for (auto &st : p.step) st.sound = 0;p.v[MpChance] = 900;p.v[MpHits] = int16_t(mekanosLength(p));
      p.v[MpChain] = p.v[MpMutate] = 0;
      auto heard = [&](int mode) {
        p.v[MpVoices] = int16_t(mode);MekanosVoice v;MekanosCtx c;c.running = true;c.bpm = 160;float buf[512];std::set<int> h;
        for (int b = 0; b < 300; ++b) { c.frame = b * 256.0;v.render(p, c, buf, 256);if (v.sig.hits) h.insert(v.view.heard); }
        return h;
      };
      check(heard(MvOff).size() == 1 && heard(MvKit).size() >= 2, "VOICES OFF: each step its own sound; KIT: others of the kit"); }
    { // the tempo: DRUMATIC never opens below 120; a row turned MEKANOS lifts it to 140 or more
      bool fast = true;for (int k = 0; k < 20; ++k) { Editor e;e.openDrumatic();fast &= e.drumatic->tempo >= DrumaticBlankTempoMin; }
      check(fast, "a blank DRUMATIC session: 120 BPM or more");
      Editor e;e.openDrumatic();auto &g = *e.drumatic;g.tempo = 100;
      e.action(Action::TrackSettings);g.setting = DsEngine;while (g.row[0].engine != DeMekanos) e.action(Action::Right);
      check(g.tempo >= DrumaticMekanosTempoMin && g.tempo <= DrumaticMekanosTempoDrawn, "MEKANOS: the tempo lifted to 140 or more");
      g.tempo = 250;e.action(Action::Right);e.action(Action::Left);check(g.row[0].engine == DeMekanos && g.tempo == 250, "MEKANOS: a faster tempo kept");
      DrumaticState d;drumaticDrawKit(d, 5);d.tempo = 100;drumaticSetRowEngine(d, 0, DeMekanos, 9);check(d.tempo == 100, "the row alone (PARLIAMENT's seats): the tempo kept"); }
    { std::set<std::string> names;for (int r = 0; r < mekanosRecipes(); ++r) names.insert(mekanosRecipeName(r));check(int(names.size()) == mekanosRecipes(), "every MEKANOS recipe its own name"); }
    { bool roles = true;for (int role = 0; role < DrumRoles; ++role) roles &= mekanosRecipeRole(mekanosRecipeOfRole(role, 77)) == role;check(roles, "a MEKANOS recipe for every role"); }
    { MekanosPatch a, b;mekanosDraw(a, 1234, -1, 2);mekanosDraw(b, 1234, -1, 2);check(a.v == b.v && a.step == b.step && a.seed == b.seed, "a MEKANOS draw: the same for the same seed"); }
    { std::set<uint32_t> hits;std::set<int> lengths;
      for (uint32_t t = 0; t < 200; ++t) { MekanosPatch p;mekanosDraw(p, 9000 + t * 7919, 3, 1);HolosFeel f;mekanosApplyFeel(p, f);hits.insert(mekanosHitsOf(p).hits);lengths.insert(mekanosLength(p)); }
      check(hits.size() > 150 && lengths.size() >= 5, "MEKANOS's patterns are drawn, not picked from a set (" + std::to_string(hits.size()) + " of 200 apart, " + std::to_string(lengths.size()) + " lengths)"); }
    { MekanosPatch p;mekanosDraw(p, 55, 0, 0);HolosFeel f;f.ratchets = false;mekanosApplyFeel(p, f);check(p.v[MpRoll] == 0, "RATCHETS off: no rolls");
      f.ratchets = true;mekanosApplyFeel(p, f);check(p.v[MpRoll] > 0, "RATCHETS on: rolls"); }
    { MekanosPatch p;mekanosDraw(p, 66, 7, 3);const int len = mekanosLength(p);
      const int snd = p.step[2].sound, note = mekanosSoundValue(p, snd, MpNote);
      mekanosLock(p, 2, MpTimbre, 900);mekanosLock(p, 2, MpNote, note + 7);
      check(mekanosLockValue(p, 2, MpTimbre) == 900 && mekanosLockValue(p, 2, MpNote) == note + 7 && p.step[2].note == 7, "a step's locks: TIMBRE, and NOTE as an interval on its sound");
      check(mekanosClearLocks(p, MpTimbre) >= 1 && mekanosLockValue(p, 2, MpTimbre) == mekanosSoundValue(p, snd, MpTimbre), "FUNC + ENTER: the locks gone");
      (void)len; }
    { MekanosPatch p;mekanosDraw(p, 77, -1, 4);check((mekanosListensTo(p, 4) & (1u << 4)) == 0, "a row's CROSS and RULE: never itself in the cables"); }
    {
      DrumaticState g;drumaticDrawKit(g, 2026);
      drumaticSetEngine(g, DeMekanos, 91);
      for (int k = 0; k < DrumaticRows; ++k) check(g.row[size_t(k)].engine == DeMekanos && g.row[size_t(k)].mk.seed, "ENGINE MEKANOS: every row drawn");
      g.playAll(true);
      DrumaticAudio a;auto racks = racksOf(g);a.submit(g, racks);
      const auto t0 = std::chrono::steady_clock::now();
      auto out = run(a, 6);
      const double cpu = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count() / 6;
      double sum = 0;float peak = 0;bool finite = true;
      for (size_t i = 44100 * 2; i < out.size(); ++i) { finite &= std::isfinite(out[i]);sum += double(out[i]) * out[i];peak = std::max(peak, std::fabs(out[i])); }
      const double rms = std::sqrt(sum / double(out.size() - 44100 * 2));
      printf("MEKANOS kit (8 rows): rms %.3f, peak %.3f, cpu %.2f%%\n", rms, peak, cpu * 100);
      check(finite && peak <= .98f && rms > .02, "eight MEKANOS rows play, limited");
      DrumaticState s = g;a.report(s);
      check(s.view[0].drumLength == mekanosLength(g.row[0].mk) && s.mkView[0].length == mekanosLength(g.row[0].mk), "the plates read MEKANOS's loop");
      // the same pattern plays the same each time the transport starts (the chaos seeded by the pattern; the noise
      // inside the models aside, so the hits are compared, not the sound)
      {
        MekanosPatch p;mekanosDraw(p, 13, -1, 0);p.v[MpChain] = 700;p.v[MpMutate] = 600;p.v[MpHits] = 6;
        auto hitsOf = [&] {
          MekanosVoice v;MekanosCtx c;c.running = true;c.bpm = 140;std::vector<double> at;float buf[512];
          for (int b = 0; b < 300; ++b) { c.frame = b * 256.0;v.render(p, c, buf, 256);for (int i = 0; i < v.sig.hits; ++i) at.push_back(v.sig.at[size_t(i)]); }
          return at;
        };
        const auto h1 = hitsOf(), h2 = hitsOf();
        check(!h1.empty() && h1 == h2, "MEKANOS plays the same pattern the same way each time (" + std::to_string(h1.size()) + " hits)");
      }
      // every recipe alone: audible and bounded
      for (int r = 0; r < mekanosRecipes(); ++r) {
        DrumaticState one;drumaticDrawKit(one, 7);
        for (int k = 0; k < DrumaticRows; ++k) one.row[size_t(k)].playing = false;
        drumaticSetRowEngine(one, 0, DeMekanos, 11);mekanosDraw(one.row[0].mk, 400 + uint32_t(r), r, 0);one.row[0].feel.density = 500;mekanosApplyFeel(one.row[0].mk, one.row[0].feel);one.row[0].playing = true;
        DrumaticAudio b;b.submit(one, racks);auto o = run(b, 4);
        float pk = 0;bool fin = true;for (float x : o) { fin &= std::isfinite(x);pk = std::max(pk, std::fabs(x)); }
        check(fin && pk > .02f && pk <= .98f, std::string("MEKANOS recipe plays: ") + mekanosRecipeName(r) + " peak " + std::to_string(pk));
      }
      // every model struck once: audible, finite
      {
        bool all = true;std::string quiet;
        for (int m = 0; m < MekanosModels; ++m) {
          MekanosVoice v;MekanosPatch p;mekanosDraw(p, 3, 0, -1);p.sounds = 1;p.bentPreset = 0;p.v[MpVoices] = MvOff;mekanosShowSound(p, 0);
          mekanosSet(p, MpModel, m);mekanosSet(p, MpDecay, 600);mekanosSet(p, MpLevel, 800);mekanosSet(p, MpBits, 0);mekanosSet(p, MpRate, 0);mekanosSet(p, MpAttack, 0);
          p.v[MpLfoA] = p.v[MpLfoB] = 0;for (auto &st : p.step) { st.model = -1; st.sound = 0; }
          MekanosCtx c;c.trigger = 0;float buf[512];v.render(p, c, buf, 256);c.trigger = 1;
          // (PARTICLE's grains come at random, now and then none in half a second: it is listened to for longer)
          float pk = 0;bool fin = true;for (int b = 0; b < 40 || (b < 2000 && pk < .005f); ++b) { if (b && b % 40 == 0) { c.trigger = 0;v.render(p, c, buf, 256);c.trigger = 1; } v.render(p, c, buf, 512);for (int i = 0; i < 512; ++i) { fin &= std::isfinite(buf[i]);pk = std::max(pk, std::fabs(buf[i])); } }
          if (!fin || pk < .005f) { all = false; quiet += std::string(" ") + mekanosModelName(m); }
        }
        check(all, "every MEKANOS model sounds when struck:" + quiet);
      }
      // mixed: a row of each engine side by side
      drumaticSetRowEngine(g, 1, DeHolos, 1);drumaticSetRowEngine(g, 2, DeBdsm, 2);drumaticSetRowEngine(g, 3, DeGleetch, 3);drumaticSetRowEngine(g, 4, DeNeural, 4);drumaticSetRowEngine(g, 5, DeByteme, 5);
      a.submit(g, racks);kitsReady(a, g, racks);auto mixed = run(a, 2);
      float p2 = 0;bool f2 = true;for (float x : mixed) { f2 &= std::isfinite(x);p2 = std::max(p2, std::fabs(x)); }
      check(f2 && p2 > .01f && p2 <= .98f, "six engines in one session, a row each");
    }
    // the controls, the session and the snapshots
    {
      Editor e;e.openDrumatic();auto &g = *e.drumatic;
      e.action(Action::TrackSettings);g.setting = DsEngine;
      for (int k = 0; k < 5; ++k) e.action(Action::Right);
      check(g.row[0].engine == DeMekanos && g.row[0].mk.seed && e.noticeDetail == "MEKANOS", "ENGINE: MEKANOS, drawn");
      check(drumaticSettingName(DsLength, DeMekanos) == std::string("STEPS") && drumaticSettingName(DsShift, DeMekanos) == std::string("ROTATE"), "RHYTHM: STEPS and ROTATE");
      { auto &r = g.row[0];const int len = mekanosLength(r.mk);g.setting = DsShift;r.mk.v[MpRotate] = int16_t(len - 1);e.action(Action::Right);check(r.mk.v[MpRotate] == 0, "ROTATE wraps round the loop"); }
      { g.setting = DsEngine;e.shift = true;e.action(Action::NextTrack);e.shift = false;
        check(drumaticRowTab(g.setting) == DrtEngine && g.setting == DsEngineTab, "MEKANOS: SHIFT + R1 from SOUND opens ENGINE");
        e.shift = true;e.action(Action::NextTrack);e.shift = false;check(drumaticRowTab(g.setting) == DrtRhythm, "and RHYTHM after it");
        g.setting = DsEngineTab + MeVoices;const int v0 = g.row[0].mk.v[MpVoices];e.action(Action::Right);
        check(g.row[0].mk.v[MpVoices] == std::min(v0 + 1, MekanosVoicesModes - 1) || v0 == MekanosVoicesModes - 1, "ENGINE: RIGHT turns VOICES");
        check(drumaticRowTabsOf(DeHolos) == 3 && drumaticRowTabPlace(DeHolos, DrtEngine) < 0 && drumaticRowTabsOf(DeMekanos) == 4, "ENGINE: a MEKANOS row's tab alone"); }
      e.action(Action::TrackSettings);check(e.page == Page::DrumaticRow, "back to the row");
      auto &r = g.row[0];
      g.mkSection[0] = MsecVoice;g.mkCell[0][MsecVoice] = 3;
      { const int v = r.mk.v[MpTimbre];e.action(Action::Right);check(r.mk.v[MpTimbre] == std::min(v + 20, MekanosKnob) && e.notice == "TIMBRE", "RIGHT turns TIMBRE"); }
      e.shift = true;e.action(Action::Right);e.shift = false;check(g.mkSection[0] == MsecEnv, "SHIFT + RIGHT: ENVELOPE");
      e.shift = true;e.action(Action::Down);e.shift = false;check(g.mkSection[0] == MsecRolls, "SHIFT + DOWN: the row below");
      const uint32_t t = r.bdTrigger;e.action(Action::Enter);check(r.bdTrigger == t + 1, "ENTER: TRIGGER");
      { g.mkSection[0] = MsecVoice;g.mkCell[0][MsecVoice] = 3;g.mkView[0].step = 2;mekanosShowSound(r.mk, r.mk.step[2].sound);for (auto &st : r.mk.step) st.timbre = -1;const int base = r.mk.v[MpTimbre];
        e.shift2 = true;e.action(Action::Right);e.shift2 = false;
        check(r.mk.v[MpTimbre] == base && mekanosLockValue(r.mk, 2, MpTimbre) != base, "FUNC + RIGHT: REC into the step playing, the knob kept");
        e.shift2 = true;e.action(Action::Enter);e.shift2 = false;check(e.noticeDetail == "LOCKS CLEARED" && mekanosLockValue(r.mk, 2, MpTimbre) == base, "FUNC + ENTER: TIMBRE's locks cleared"); }
      { const MekanosPatch w = r.mk;g.mkSection[0] = MsecCross;e.action(Action::LockParams);
        check(r.mk.v[MpModel] == w.v[MpModel] && r.mk.step == w.step && e.notice == "CROSS" && e.noticeDetail == "RANDOM", "SHIFT + B held: CROSS drawn anew, the rest kept"); }
      { const auto h0 = mekanosHitsOf(r.mk);e.action(Action::RandomizeColumn);check(!(mekanosHitsOf(r.mk) == h0) && e.noticeDetail == "NEW RHYTHM", "X held: a new rhythm"); }
      e.shift = true;e.action(Action::RandomizeColumn);e.shift = false;check(e.noticeDetail == drumaticRowName(r), "SHIFT + X: a whole MEKANOS row");
      g.snapshotSlot = 2;drumaticStoreSnapshot(g, 2, nullptr);
      const MekanosPatch kept = r.mk;
      drumaticSetEngine(g, DeHolos, 3);drumaticDrawRow(g, 0, 5, -1);
      drumaticRecallSnapshot(g, 2, nullptr);check(r.engine == DeMekanos && r.mk == kept, "a snapshot holds the engine and the MEKANOS row");
      const auto dir = std::filesystem::temp_directory_path() / (std::to_string(getpid()) + "-drumatic-mekanos-tests");
      std::filesystem::remove_all(dir);std::string err;
      check(saveDrumatic(g, *e.drumaticLifeblood, dir.string(), 1, err), "a MEKANOS session saves: " + err);
      DrumaticState back;LifebloodSession net;
      check(loadDrumatic(back, net, dir.string(), 1, err), "and loads: " + err);
      bool same = back.snapshots[2].row[0].engine == DeMekanos && back.snapshots[2].row[0].mk == kept;
      for (int k = 0; k < DrumaticRows; ++k) { const auto &x = back.row[size_t(k)], &y = g.row[size_t(k)]; same &= x.engine == y.engine && x.mk == y.mk; }
      check(same, "the session holds each MEKANOS row: its kit, steps, locks and BENT");
      std::filesystem::remove_all(dir);
    }
  }
  // ================= MORPHINE (its voice by itself: morphine_tests)
  {
    Editor e;e.openDrumatic();auto &g = *e.drumatic;auto &r = g.row[0];
    e.action(Action::TrackSettings);g.setting = DsEngine;
    for (int k = 0; k < 6; ++k) e.action(Action::Right);
    check(r.engine == DeMorphine && r.mo.seed && e.noticeDetail == "MORPHINE", "ENGINE: MORPHINE, drawn");
    check(drumaticSettingName(DsLength, DeMorphine) == std::string("STEPS") && drumaticSettingName(DsShift, DeMorphine) == std::string("ROTATE"), "RHYTHM: STEPS and ROTATE");
    e.page = Page::DrumaticRow;g.moSection[0] = MsAmp;g.moCell[0][MsAmp] = 0;
    { int l[MorphineCells];const int n = morphineSectionControls(r.mo, MsAmp, l);const int k = l[1];r.mo.v[size_t(k)] = 40;e.action(Action::Down);e.action(Action::Right);
      check(n > 1 && g.moCell[0][MsAmp] == 1 && r.mo.v[size_t(k)] == 42 && e.notice == morphineParamName(k), "DOWN: the next control; RIGHT turns it"); }
    { const auto hit = r.bdTrigger;e.action(Action::Enter);check(r.bdTrigger == hit + 1, "ENTER: TRIGGER"); }
    { const int was = g.moSection[0];e.action(Action::ShiftDown);e.action(Action::Right);const bool right = g.moSection[0] != was;e.action(Action::Left);e.action(Action::ShiftUp);check(right && g.moSection[0] == was, "SHIFT + LEFT / RIGHT: the parts"); }
    // every part drawn, every notice: no control falls outside the panel's lists
    for (int s = 0; s < MorphineSections; ++s) { g.moSection[0] = uint8_t(s);Canvas c(1024, 768);drawUI(c, e, AudioStats{}); }
    // sound, a snapshot, a session
    drumaticSetEngine(g, DeMorphine, 2026);g.playAll(true);
    { DrumaticAudio a;a.activate(true);auto racks = racksOf(g);a.submit(g, racks);const auto o = run(a, 2);float p = 0;bool fine = true;for (float x : o) { fine &= std::isfinite(x);p = std::max(p, std::fabs(x)); }
      printf("MORPHINE: a kit's peak %.3f\n", p);check(fine && p > .01f && p <= .98f, "a kit of MORPHINE rows: heard, bounded"); }
    drumaticStoreSnapshot(g, 2, nullptr);const MorphinePatch kept = r.mo;
    drumaticSetEngine(g, DeHolos, 3);drumaticDrawRow(g, 0, 5, -1);drumaticRecallSnapshot(g, 2, nullptr);
    check(r.engine == DeMorphine && r.mo == kept, "a snapshot holds the engine and the MORPHINE row");
    const auto dir = std::filesystem::temp_directory_path() / (std::to_string(getpid()) + "-drumatic-morphine-tests");
    std::filesystem::remove_all(dir);std::string err;DrumaticState back;LifebloodSession net;
    check(saveDrumatic(g, *e.drumaticLifeblood, dir.string(), 1, err) && loadDrumatic(back, net, dir.string(), 1, err), "a MORPHINE session saves and loads: " + err);
    bool same = back.snapshots[2].row[0].engine == DeMorphine && back.snapshots[2].row[0].mo == kept;
    for (int k = 0; k < DrumaticRows; ++k) same &= back.row[size_t(k)].engine == g.row[size_t(k)].engine && back.row[size_t(k)].mo == g.row[size_t(k)].mo;
    check(same, "the session holds each MORPHINE row");
    std::filesystem::remove_all(dir);
  }
  // ================= THRIFTY (its curves, supply and voices by themselves: thrifty_tests)
  {
    Editor e;e.openDrumatic();auto &g = *e.drumatic;auto &r = g.row[0];
    e.action(Action::TrackSettings);g.setting = DsEngine;
    for (int k = 0; k < 7; ++k) e.action(Action::Right);
    check(r.engine == DeThrifty && r.th.seed && e.noticeDetail == "THRIFTY", "ENGINE: THRIFTY, drawn");
    { int on = 0;for (int v = 0; v < ThriftyVoices; ++v) on += r.th.of(v, TvOn) != 0;check(on >= 3, "the first row: a whole kit"); }
    check(drumaticSettingName(DsLength, DeThrifty) == std::string("STEPS") && drumaticSettingName(DsShift, DeThrifty) == std::string("ROTATE"), "THRIFTY, RHYTHM: STEPS and ROTATE");
    e.page = Page::DrumaticRow;g.thSection[0] = 0;g.thCell[0][0] = 0;
    { r.th.v[TqTank] = 40;e.action(Action::Down);e.action(Action::Right);check(g.thCell[0][0] == 1 && r.th.v[TqTank] == 42 && e.notice == "TANK", "THRIFTY: DOWN, the next control; RIGHT turns it"); }
    e.action(Action::ShiftDown);e.action(Action::Right);e.action(Action::Right);e.action(Action::Down);e.action(Action::ShiftUp);
    check(g.thSection[0] == 2 && g.thCell[0][2] == 5, "THRIFTY: SHIFT + RIGHT, the next voice; SHIFT + DOWN, the next line");
    { const auto hit = r.bdTrigger;e.action(Action::Enter);check(r.bdTrigger == hit + 1, "THRIFTY: ENTER, TRIGGER"); }
    { const auto was = r.th;e.action(Action::LockParams);check(r.th != was && r.th.step == was.step && e.notice == "HAT", "THRIFTY: SHIFT + B held, the voice anew"); }
    for (int s = 0; s < ThriftySections; ++s) { g.thSection[0] = uint8_t(s);Canvas c(1024, 768);drawUI(c, e, AudioStats{}); }
    drumaticSetEngine(g, DeThrifty, 2026);g.playAll(true);
    { DrumaticAudio a;a.activate(true);auto racks = racksOf(g);a.submit(g, racks);const auto o = run(a, 2);a.report(g);float p = 0;bool fine = true;for (float x : o) { fine &= std::isfinite(x);p = std::max(p, std::fabs(x)); }
      printf("THRIFTY: a kit's peak %.3f, its first supply down to %.1f V\n", p, g.thView[0].lowest);check(fine && p > .01f && p <= .98f, "THRIFTY rows: heard, bounded");check(g.thView[0].longest > 0 && g.view[0].drumLength > 0, "THRIFTY: its panel and its plate are told"); }
    drumaticStoreSnapshot(g, 2, nullptr);const ThriftyPatch kept = r.th;
    drumaticSetEngine(g, DeHolos, 3);r.th = ThriftyPatch{};drumaticRecallSnapshot(g, 2, nullptr);
    check(r.engine == DeThrifty && r.th == kept, "a snapshot holds the engine and the THRIFTY row");
    const auto dir = std::filesystem::temp_directory_path() / (std::to_string(getpid()) + "-drumatic-thrifty-tests");
    std::filesystem::remove_all(dir);std::string err;DrumaticState back;LifebloodSession net;
    check(saveDrumatic(g, *e.drumaticLifeblood, dir.string(), 1, err) && loadDrumatic(back, net, dir.string(), 1, err), "a THRIFTY session saves and loads: " + err);
    bool same = back.snapshots[2].row[0].engine == DeThrifty && back.snapshots[2].row[0].th == kept;
    for (int k = 0; k < DrumaticRows; ++k) same &= back.row[size_t(k)].engine == g.row[size_t(k)].engine && back.row[size_t(k)].th == g.row[size_t(k)].th;
    check(same, "the session holds each THRIFTY row");
    std::filesystem::remove_all(dir);
  }
  // ================= X held: NEW RHYTHM is always a new rhythm, in every engine (at least half the hits moved; the
  // owner heard one press in five come out nearly the same before build 137)
  {
    typedef std::vector<uint8_t> V;   // 64 steps (x 7 voices on a NEURAL row); 2: a FOLLOW
    auto unroll = [](uint32_t m, int len) { V v(64); if (len > 0) for (int i = 0; i < 64; ++i) v[size_t(i)] = m >> (i % len) & 1; return v; };
    auto hits = [&](const DrumaticRow &r) -> V {
      if (r.engine == DeBdsm) { int l = 0; const uint32_t m = bdsmHits(r.bd, &l); return unroll(m, l); }
      if (r.engine == DeGleetch) { const auto h = gleetchHits(r.gl); return unroll(h.hits, h.length); }
      if (r.engine == DeByteme) return unroll(byteHits(r.bt, feelBreakShare(r.feel.density)), byteLength(r.bt));
      if (r.engine == DeMekanos) { const auto h = mekanosHitsOf(r.mk); return unroll(h.hits, h.length); }
      if (r.engine == DeMorphine) { const auto h = morphineHitsOf(r.mo); return unroll(h.hits, h.length); }
      if (r.engine == DeThrifty) { V v; for (int q = 0; q < ThriftyVoices; ++q) { int l = 0; const uint32_t m = thriftyVoiceHits(r.th, q, &l); const V u = unroll(m, l); v.insert(v.end(), u.begin(), u.end()); } return v; }
      if (r.engine == DeNeural) { uint8_t f[64]; neuralPattern(r.ne, f, 64); V v(64 * 7); for (int i = 0; i < 64; ++i) for (int n = 0; n < 7; ++n) v[size_t(n * 64 + i)] = f[i] >> n & 1; return v; }
      const auto &q = r.hol.unit[HuSeq]; if (q.kind != HkPattern) return V(64, 2); int l = 0; const uint32_t m = holosPatternHits(q, &l); return unroll(m, l);
    };
    for (int e = 0; e < DrumaticEngines; ++e) {
      DrumaticState g;drumaticDrawKit(g, 2026);drumaticSetEngine(g, e, 99);
      int n = 0, weak = 0;double sum = 0;
      for (int k = 0; k < DrumaticRows; ++k) for (int t = 0; t < 40; ++t) {
        const V a = hits(g.row[size_t(k)]);drumaticDrawRhythm(g, k, 5000 + uint32_t(k * 977 + t * 31337));const V b = hits(g.row[size_t(k)]);
        if (a[0] == 2 || b[0] == 2) continue;   // (a FOLLOW answers another row: judged by HOLOS itself)
        int x = 0, o = 0;for (size_t i = 0; i < a.size(); ++i) { x += a[i] != b[i]; o += a[i] || b[i]; }
        const float d = o ? float(x) / float(o) : 0;
        ++n; sum += d; weak += d < .35f;
      }
      printf("NEW RHYTHM %s: %.0f%% of the hits moved on average, %d of %d presses weak\n", drumaticEngineName(e), 100 * sum / std::max(1, n), weak, n);
      check(sum / std::max(1, n) >= .6 && weak * 100 <= n * (e == DeHolos ? 4 : 0), std::string("X held: a really new rhythm in ") + drumaticEngineName(e));
    }
  }
  // ---- the home screen: six to a page, DOWN past the last row to the next page
  {
    Editor e;e.page = Page::Appliances;e.applianceItem = 4;
    e.action(Action::Down);check(e.applianceItem == 7, "DOWN from the second row: ARSONIST, below");
    e.action(Action::Left);check(e.applianceItem == 6, "LEFT: DRUMATIC beside it");
    e.action(Action::Down);check(e.applianceItem == 9, "DOWN again: ATTIC, the row below");
    e.action(Action::Down);check(e.applianceItem == 12, "DOWN again: VAULT, the page below");
    e.action(Action::Down);check(e.applianceItem == 15, "DOWN again: SEANCE, the last row");
    e.action(Action::Down);check(e.applianceItem == 0, "DOWN again: back to the top");
    e.action(Action::Up);check(e.applianceItem == 15, "UP from the top: the last row");
    e.action(Action::Up);check(e.applianceItem == 12, "UP: VAULT");
    e.action(Action::Up);check(e.applianceItem == 9, "UP: ATTIC");
    e.action(Action::Up);check(e.applianceItem == 6, "UP: the row above it");
    e.action(Action::Up);check(e.applianceItem == 3, "UP: the row above");
    e.applianceItem = 5;e.action(Action::Down);check(e.applianceItem == 8, "DOWN from the right column: PARLIAMENT, below");
    e.applianceItem = 6;e.action(Action::Enter);check(e.drumaticMode && e.page == Page::DrumaticRow, "ENTER opens DRUMATIC");
  }
  // ---- (build 158) only the appliances installed: appliances.amalthea names them
  {
    check(parseAppliances("tracker\n  GRANOLA \r\narsonist\nnonsense\n") == (1u | 1u << 5 | 1u << 7 | 1u << 8 | 1u << 9 | 1u << 10 | 1u << 11 | 1u << 12 | 1u << 13 | 1u << 14 | 1u << 15), "appliances.amalthea: the names, any case (PARLIAMENT, ATTIC, PLEXUS, UNIVERSE, VAULT, ORCHESTRA, FIREFLIES and SEANCE, newer than the file, too)");
    check(parseAppliances("") == (1u << HomeAppliances) - 1 && parseAppliances("x\n") == (1u << HomeAppliances) - 1, "none named: all of them");
    Editor e;e.page = Page::Appliances;e.appliancesShown = parseAppliances("granola\narsonist\nlifeblood\nharvester\n");e.applianceItem = 0;
    e.action(Action::Right);check(e.applianceItem == 4, "TRACKER not installed: RIGHT from the first shown lands on the second (HARVESTER)");
    e.action(Action::Right);check(e.applianceItem == 5, "then GRANOLA");
    e.action(Action::Right);check(e.applianceItem == 2, "the row wraps to LIFEBLOOD");
    e.action(Action::Down);check(e.applianceItem == 7, "DOWN: ARSONIST, the second row");
    e.action(Action::Enter);check(e.arsonistMode, "ENTER opens ARSONIST");
    if (const char *dir = getenv("DRUMATIC_SCREENSHOTS")) { Editor h;h.page = Page::Appliances;h.appliancesShown = e.appliancesShown;h.applianceItem = 5;Canvas c(1024, 768);drawUI(c, h, AudioStats{});writePPM(c, std::string(dir) + "/home-chosen.ppm"); }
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
    { const int keep = g.rows, sel0 = g.selected;g.rows = 1;g.selected = 0;shot("rows-one");g.plus = true;shot("rows-plus");g.rows = 5;g.plus = false;g.selected = 4;shot("rows-five");g.rows = keep;g.selected = sel0; }
    g.selected = 2;g.holRow[2] = 1;g.holPanel[2] = HuMod1;shot("row-mods");g.holRow[2] = 0;g.holPanel[2] = HuVoice;
    e.action(Action::Right);shot("popup");e.notice.clear();
    e.page = Page::DrumaticSettings;g.setting = DsRecipe;shot("settings");g.setting = DsClock;g.row[2].clock = 4;g.row[2].direction = 2;shot("settings-rhythm");g.row[2].clock = 3;g.row[2].direction = 0;
    g.row[2].engine = DeHolos;g.setting = DsDensity;shot("settings-feel");g.row[2].feel.ratchets = true;g.setting = DsRatchets;shot("settings-ratchets");g.row[2].feel.ratchets = false;
    g.setting = DsLevel;shot("settings-mix");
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
    e.page = Page::DrumaticSettings;g.selected = 0;g.setting = DsEngine;shot("bdsm-engine");
    // GLEETCH
    drumaticSetEngine(g, DeGleetch, 2026);g.playAll(true);g.row[3].playing = false;a.submit(g, racks);run(a, 2.3);a.report(g);
    e.page = Page::DrumaticRow;g.selected = 0;g.glSection[0] = GsecFilter;g.glCell[0][GsecFilter] = 0;shot("gleetch-row");
    g.selected = 4;g.glSection[4] = GsecRhythm;g.glCell[4][GsecRhythm] = 1;run(a, .4);a.report(g);shot("gleetch-row-rhythm");
    g.selected = 7;g.row[7].gl.v[GpTuned] = 1;g.glSection[7] = GsecOsc;g.glCell[7][GsecOsc] = 0;run(a, .3);a.report(g);shot("gleetch-row-tuned");
    g.selected = 0;e.action(Action::Right);shot("gleetch-popup");e.notice.clear();
    e.shift2 = true;e.action(Action::Right);e.shift2 = false;shot("gleetch-popup-range");e.notice.clear();
    e.page = Page::DrumaticSettings;g.selected = 0;g.setting = DsEngine;shot("gleetch-engine");
    // NEURAL: rows 1 and 2 a whole Axon each, the rest mixed
    drumaticSetRowEngine(g, 0, DeNeural, 2026);drumaticSetRowEngine(g, 1, DeNeural, 77);drumaticSetRowEngine(g, 2, DeBdsm, 5);
    g.playAll(true);g.row[3].playing = false;a.submit(g, racks);run(a, 2.3);a.report(g);
    e.page = Page::DrumaticRow;g.selected = 0;g.neSection[0] = NsecNetwork;g.neNeuron[0] = 0;g.neTarget[0] = 3;shot("neural-row");
    g.neSection[0] = NsecOsc;g.neNeuron[0] = 1;g.neCell[0][NsecOsc] = 3;run(a, .2);a.report(g);shot("neural-row-osc");
    g.neSection[0] = NsecNeuron;g.neCell[0][NsecNeuron] = 0;run(a, .3);a.report(g);shot("neural-row-neuron");
    g.selected = 1;g.neSection[1] = NsecFilter;g.neNeuron[1] = 2;run(a, .2);a.report(g);shot("neural-row-filter");
    g.selected = 0;g.neSection[0] = NsecOsc;e.action(Action::Right);shot("neural-popup");e.notice.clear();
    e.page = Page::DrumaticSettings;g.setting = DsEngine;shot("neural-engine");g.setting = DsDirection;shot("neural-settings-rhythm");
    // BYTEME
    drumaticSetEngine(g, DeByteme, 2026);g.playAll(true);g.row[3].playing = false;a.submit(g, racks);kitsReady(a, g, racks);run(a, 2.3);a.report(g);
    e.page = Page::DrumaticRow;g.selected = 0;g.btSection[0] = BsecCode;g.btCell[0][BsecCode] = 1;g.btPad[0] = 4;g.row[0].bt.locked = 1u << 9;shot("byteme-row");
    g.btSection[0] = BsecStates;g.btCell[0][BsecStates] = 1 + SpPitch;g.btState[0] = 2;run(a, .3);a.report(g);shot("byteme-row-states");
    g.selected = 6;g.row[6].bt.v[YpSteps] = 32;g.row[6].bt.step[3].glide = true;g.row[6].bt.step[7].lock = true;g.btSection[6] = BsecSteps;g.btCell[6][BsecSteps] = 3;g.btStep[6] = 7;
    a.submit(g, racks);run(a, .5);a.report(g);shot("byteme-row-steps");
    g.selected = 0;g.btSection[0] = BsecSound;g.btCell[0][BsecSound] = 1;e.action(Action::Right);shot("byteme-popup");e.notice.clear();
    g.btSection[0] = BsecBits;shot("byteme-row-bits");
    e.page = Page::DrumaticSettings;g.setting = DsEngine;shot("byteme-engine");g.setting = DsLength;shot("byteme-settings-rhythm");
    // MEKANOS
    drumaticSetEngine(g, DeMekanos, 2026);g.playAll(true);g.row[3].playing = false;a.submit(g, racks);run(a, 2.3);a.report(g);
    e.page = Page::DrumaticRow;g.selected = 0;g.mkSection[0] = MsecVoice;g.mkCell[0][MsecVoice] = 0;shot("mekanos-row");
    g.selected = 1;g.mkSection[1] = MsecRhythm;g.mkCell[1][MsecRhythm] = 1;run(a, .3);a.report(g);shot("mekanos-row-rhythm");
    g.selected = 2;g.mkSection[2] = MsecCross;g.mkCell[2][MsecCross] = 2;run(a, .3);a.report(g);shot("mekanos-row-cross");
    g.selected = 3;g.mkSection[3] = MsecLogic;g.mkCell[3][MsecLogic] = 5;shot("mekanos-row-logic");
    g.selected = 0;g.mkSection[0] = MsecVoice;g.mkCell[0][MsecVoice] = 0;e.action(Action::Right);shot("mekanos-popup");e.notice.clear();
    e.page = Page::DrumaticSettings;g.selected = 0;g.row[0].mk.bentPreset = 8;g.row[0].mk.bent = bentPreset(7);g.row[0].mk.v[MpVoices] = MvKit;
    g.setting = DsEngineTab + MeBent;shot("mekanos-engine-tab");e.page = Page::DrumaticRow;
    e.page = Page::DrumaticSettings;g.setting = DsEngine;shot("mekanos-engine");
    // MORPHINE
    drumaticSetEngine(g, DeMorphine, 2026);g.playAll(true);a.submit(g, racks);run(a, 2.3);a.report(g);
    e.page = Page::DrumaticRow;g.selected = 0;
    for (int s = 0; s < MorphineSections; ++s) { g.moSection[0] = uint8_t(s);g.moCell[0][size_t(s)] = 0;shot(std::string("morphine-") + std::to_string(s)); }
    g.moSection[0] = MsAmp;e.action(Action::Right);shot("morphine-popup");e.notice.clear();
    e.page = Page::DrumaticSettings;g.setting = DsEngine;shot("morphine-engine");
    // THRIFTY
    drumaticSetEngine(g, DeThrifty, 2026);g.playAll(true);a.submit(g, racks);run(a, 2.3);a.report(g);
    e.page = Page::DrumaticRow;g.selected = 0;
    for (int s = 0; s < ThriftySections; ++s) { g.thSection[0] = uint8_t(s);g.thCell[0][size_t(s)] = 0;shot(std::string("thrifty-") + std::to_string(s)); }
    g.thSection[0] = 1;e.action(Action::Right);shot("thrifty-popup");e.notice.clear();
  }
  // ================= RECORDING: SHIFT + A arms the STUDIO recorder; a take holds the mix and a stem per row
  {
    Editor e;e.openDrumatic();
    const int before = e.recordRequests;const Page was = e.page;
    e.action(Action::ShiftDown);e.action(Action::ColumnSettings);e.action(Action::ShiftUp);
    check(e.recordRequests == before + 1 && e.page == was && e.recordSource() == int(StudioSource::Drumatic), "SHIFT + A: the recorder, from DRUMATIC");
    const auto dir = std::filesystem::temp_directory_path() / (std::to_string(getpid()) + "-drumatic-take");std::filesystem::remove_all(dir);std::filesystem::create_directories(dir);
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
