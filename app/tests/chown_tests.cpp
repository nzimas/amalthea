// CHOWN's engine (chown.hpp), our recreation of Stria: its pitch grids, its channels' clocks, its polyphony, every factory
// preset playing, the same output for the same seed, the channels touched, the recipes (both channels each) and draws.
// (Against Stria's own orchestra: tools/chown_ref.py, on the Mac, with Csound as the reference.)
#include "chown.hpp"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
using namespace amalthea;

static int failures = 0;
#define CHECK(c, m) do { if (!(c)) { std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, m); ++failures; } } while (0)

static ChownPatch init() { ChownPatch p;chownDefaults(p);return p; }
// n seconds of a voice: its output, and the notes it started
static std::vector<float> play(const ChownPatch &p, double seconds, uint32_t seed, uint32_t *fired = nullptr, ChownCtx ctx = {}, int *most = nullptr) {
  ChownVoice v;v.reset(seed);
  ctx.running = true;
  std::vector<float> out(size_t(seconds * ChownRate) * 2);
  for (size_t at = 0; at < out.size() / 2; at += 256) {
    v.render(p, ctx, out.data() + at * 2, int(std::min<size_t>(256, out.size() / 2 - at)));
    if (most) *most = std::max(*most, int(v.view().notes[0]));
  }
  if (fired) *fired = v.view().fired;
  return out;
}
static double rms(const std::vector<float> &v, size_t from = 0) {
  double s = 0;for (size_t i = from * 2; i < v.size(); ++i) s += double(v[i]) * v[i];
  return std::sqrt(s / double(std::max<size_t>(1, v.size() - from * 2)));
}

int main() {
  chownWarm();
  // ---- the pitch grids (Stria's spectral compilers)
  {
    float g[ChownGridMax];int top = 0;
    ChownPatch p = init();p.v[CvGrid] = CgGeometric;p.v[CvGeoFund] = 55;p.v[CvGeoRatio] = 1.6f;
    int n = chownGridBuild(p, g, ChownGridMax, &top);
    CHECK(n == 13 && std::fabs(g[0] - 55) < 1e-3f && std::fabs(g[1] - 88) < 1e-3f && g[12] < 22050, "geometric: 55 Hz up by 1.6 to Nyquist, 13 entries");
    p.v[CvGrid] = CgHarmonic;p.v[CvHarmFund] = 100;p.v[CvHarmInharm] = 0;p.v[CvHarmNum] = 10;
    n = chownGridBuild(p, g, ChownGridMax, &top);
    CHECK(n == 10 && std::fabs(g[0] - 100) < 1e-3f && std::fabs(g[9] - 1000) < 1e-2f, "harmonic: ten harmonics of 100 Hz");
    p.v[CvGrid] = CgFibonacci;p.v[CvFibFund] = 27;p.v[CvFibFirst] = 3;
    chownGridBuild(p, g, ChownGridMax, &top);
    CHECK(std::fabs(g[0] - 54) < 1e-2f && std::fabs(g[1] - 81) < 1e-2f && std::fabs(g[2] - 135) < 1e-2f && std::fabs(g[3] - 216) < 1e-2f, "fibonacci: 27 Hz from the third, 54 81 135 216");
    p.v[CvGrid] = CgScalar;p.v[CvScalMin] = 100;p.v[CvScalMax] = 200;p.v[CvScalNum] = 4;
    n = chownGridBuild(p, g, ChownGridMax, &top);
    CHECK(n == 5 && std::fabs(g[4] - 200) < 1e-2f, "scalar: 100 to 200 Hz in four steps, both ends");
    p.v[CvGrid] = CgTempered;p.v[CvTempBase] = 60;
    chownGridBuild(p, g, ChownGridMax, &top);
    CHECK(std::fabs(g[0] - 261.626f) < .01f && std::fabs(g[12] - 523.251f) < .02f, "tempered: from middle C, a semitone each");
  }
  // ---- CH2 is held to the key
  {
    const float c = chownPad2Hz(0, 2, 48, 0, 0xfff);
    CHECK(std::fabs(c - 130.81f) < .05f, "CH2 at the left: its BASE");
    const uint16_t major = 0xab5;   // C D E F G A B
    const float h = chownPad2Hz(1.f / 24 * 1.5f, 2, 48, 0, major);   // (C#: no; held down to C)
    CHECK(std::fabs(h - 130.81f) < .05f, "a note out of the key: held to the key's note below");
  }
  // ---- the pads' clocks: a note at once, then one every round(kr / RATE) + 1 periods
  {
    ChownPatch p = init();p.v[CvHold1] = 1;p.v[CvHold2] = 0;p.v[CvAutoGen] = 0;p.v[CvRate1] = 10;p.v[CvLength1] = .1f;p.v[CvPolyphony] = 40;
    uint32_t fired = 0;play(p, 10, 1, &fired);
    const double kr = double(ChownRate) / ChownBlock, rate = kr / (std::lround(kr / 10) + 1);
    CHECK(std::fabs(fired - 10 * rate) <= 2, "RATE 10: about 8.6 notes a second, as Stria's clock gives");
  }
  // ---- the polyphony: a full pad loses its new notes, never cuts one short
  {
    ChownPatch p = init();p.v[CvHold1] = 1;p.v[CvRate1] = 10;p.v[CvLength1] = 4;p.v[CvPolyphony] = 3;
    int most = 0;play(p, 6, 1, nullptr, {}, &most);
    CHECK(most == 3, "POLYPHONY 3: three notes at most");
  }
  // ---- the same seed, the same sound; another seed, another
  {
    ChownPatch p;chownRecipe(p, 5);
    const auto a = play(p, 3, 7), b = play(p, 3, 7), c = play(p, 3, 8);
    CHECK(a == b, "the same seed: the same output");
    CHECK(a != c, "another seed: another");
  }
  // ---- touched, a pad plays without HOLD; stopped, nothing new starts and the tails die
  {
    ChownPatch p = init();p.v[CvHold1] = 0;p.v[CvHold2] = 0;p.v[CvAutoGen] = 0;p.v[CvReverb] = 0;
    uint32_t fired = 0;play(p, 2, 1, &fired);CHECK(fired == 0, "neither held nor touched: silent");
    ChownCtx ctx;ctx.touch[0] = true;play(p, 2, 1, &fired, ctx);CHECK(fired > 0, "CH1 touched: it plays");
    ChownVoice v;v.reset(1);p.v[CvHold1] = 1;ctx = {};ctx.running = true;
    std::vector<float> buf(512);
    for (int i = 0; i < 200; ++i) v.render(p, ctx, buf.data(), 256);
    ctx.running = false;const uint32_t before = v.view().fired;
    for (int i = 0; i < 2000 && !v.quiet(); ++i) v.render(p, ctx, buf.data(), 256);
    CHECK(v.view().fired == before && v.quiet(), "stopped: no new notes, and it falls quiet");
  }
  // ---- the stagger: the first period later by that much, the sound the same after it
  {
    ChownPatch p;chownRecipe(p, 5);ChownCtx ctx;ctx.running = true;
    ChownVoice a, b;a.reset(3);b.reset(3, 300);
    std::vector<float> x(2 * 4096), y(2 * (4096 + 300));
    a.render(p, ctx, x.data(), 4096);b.render(p, ctx, y.data(), 4096 + 300);
    bool silent = true;for (int i = 0; i < 600; ++i) silent &= y[size_t(i)] == 0;
    bool same = true;for (int i = 0; i < 2 * 4096; ++i) same &= x[size_t(i)] == y[size_t(i + 600)];
    CHECK(silent && same, "a staggered voice: silent at first, then the same");
  }
  // ---- every factory preset (Stria's, the reference): numbers only, never runaway, and it sounds
  {
    for (int r = 0; r < chownFactoryCount(); ++r) {
      ChownPatch p;chownFactory(p, r);
      const auto out = play(p, 8, 1);
      bool fin = true;float peak = 0;for (float x : out) { fin &= std::isfinite(x); peak = std::max(peak, std::fabs(x)); }
      CHECK(fin && peak < 16 && p.recipe == -1, ("factory preset plays sane: " + std::to_string(r)).c_str());
    }
  }
  // ---- every recipe: its one channel held and sounding (PAD 2 off), no AUTO, a trim, in one family, a name of its own
  {
    std::vector<std::string> names;
    for (int r = 0; r < chownRecipes(); ++r) {
      ChownPatch p;chownRecipe(p, r);
      const std::string name = chownRecipeName(r);
      CHECK(p.v[CvHold1] == 1 && p.v[CvHold2] == 0 && p.v[CvXFade] == 0 && p.v[CvAutoGen] == 0 && p.recipe == r, ("one channel held, no AUTO: " + name).c_str());
      bool second = false;for (const auto &l : p.lfo) second |= (l.value >= CvPad2X && l.value <= CvAutoY) || l.value == CvXFade;
      CHECK(!second, ("no LFO on the channel it no longer has: " + name).c_str());
      CHECK(chownFamilyOf(p) >= 0 && chownFamilyOf(p) < chownFamilies() && name.find(chownFamilyName(chownFamilyOf(p))) == 0, ("in its family: " + name).c_str());
      const float trim = chownTrim(p);
      CHECK(trim > .03f && trim < 101, ("a trim: " + name).c_str());
      const auto out = play(p, 6, 1);
      bool fin = true;for (float x : out) fin &= std::isfinite(x);
      CHECK(fin, ("numbers only: " + name).c_str());
      CHECK(20 * std::log10(rms(out, ChownRate * 2) + 1e-12) > -75, ("it sounds: " + name).c_str());
      for (const auto &n : names) CHECK(n.substr(n.find(" / ")) != name.substr(name.find(" / ")), ("a name once: " + name).c_str());
      names.push_back(name);
    }
    CHECK(chownRecipes() >= 200, "two hundred recipes and more");
    int all = 0;for (int f = 0; f < chownFamilies(); ++f) { all += chownFamilySize(f); CHECK(chownFamilySize(f) >= 18, "every family well filled"); }
    CHECK(all == chownRecipes(), "every recipe in one family");
    ChownPatch a;chownDefaults(a);a.v[CvAutoGen] = 1;chownCheck(a);CHECK(a.v[CvAutoGen] == 0, "AUTO never on");
  }
  // ---- draws: from a recipe, its tone moved, kept in range, one channel; a variation stays in the family; placing scrubs Y
  {
    ChownPatch a, b;chownDraw(a, 3, 11, .1f, .7f);chownDraw(b, 3, 11, .1f, .7f);
    CHECK(a == b && chownFamilyOf(a) == 3 && a.v[CvHold2] == 0 && a.v[CvXFade] == 0, "a draw: the same for a seed, from the family asked for, one channel");
    ChownPatch c = a;chownVary(c, 5, .6f);CHECK(c != a && chownFamilyOf(c) == 3 && c.v[CvHold1] == a.v[CvHold1] && c.v[CvHold2] == 0, "a variation: in the family, HOLD kept");
    { // two draws of one recipe differ in tone, not only in a little of each value
      int apart = 0;
      for (uint32_t s = 1; s <= 40; ++s) {
        ChownPatch x, y;chownDraw(x, 0, s * 977, .1f, .7f);chownDraw(y, 0, s * 977 + 1, .1f, .7f);
        apart += x.v[CvGrid] != y.v[CvGrid] || std::fabs(x.v[CvMorph1] - y.v[CvMorph1]) > 1 || x.v[CvShape] != y.v[CvShape] || x.v[CvCarMax] != y.v[CvCarMax];
      }
      CHECK(apart >= 30, "draws far apart in tone");
    }
    { // the leveller: a draw near -20 dB RMS whatever its tone, its peaks under 0 dB
      int off = 0;
      for (uint32_t s = 1; s <= 12; ++s) {
        ChownPatch x;chownDraw(x, -1, s * 7919, .1f, .7f);
        ChownVoice v;v.reset(1);ChownLeveller lv;lv.reset(chownTrim(x));ChownCtx ctx;ctx.running = true;
        float buf[512];double sum = 0;long n = 0;float top = 0;
        for (int f = 0; f < 10 * ChownRate; f += 256) { v.render(x, ctx, buf, 256);lv.process(buf, 256, true);
          if (f >= 5 * ChownRate) for (float y : buf) { sum += double(y) * y; ++n; top = std::max(top, std::fabs(y)); } }
        const double db = 10 * std::log10(sum / double(n) + 1e-20);
        off += db < -32 || db > -14 || top >= 1;
      }
      CHECK(off <= 1, "drawn patches levelled near -20 dB, peaks held");
    }
    ChownPatch d = a;d.v[CvYTarget] = 1;chownPlacePads(d, 9);
    const auto &r = chownRange(CvLength1);
    CHECK(std::fabs(d.v[CvLength1] - (r.lo + d.v[CvPad1Y] * (r.hi - r.lo))) < 1e-4f, "placing the cursor scrubs Y MOVES (LENGTH)");
    ChownPatch e = a;e.v[CvRate1] = 1e6f;e.v[CvGrid] = 99;chownCheck(e);
    CHECK(e.v[CvRate1] <= chownRange(CvRate1).hi && e.v[CvGrid] < ChownGrids, "values kept in range, choices whole");
  }
  if (failures) { std::printf("chown: %d failed\n", failures); return 1; }
  std::puts("chown ok");
  return 0;
}
