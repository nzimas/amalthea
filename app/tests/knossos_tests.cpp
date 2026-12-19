// KNOSSOS's engine (knossos.hpp): the sequencers as the Labyrinth's manual tells them (bits, voltages, LENGTH, BIT SHIFT,
// BIT FLIP, CORRUPT's two halves, CHAIN, the write head, RESET, BUFFER, the sequencer's clock), the pitches in the session's
// key, the pattern coming back to the patch, the voice (an envelope's fall, the folder, the filter, every cable), STOP,
// every recipe, draw, variation and panel heard, finite and near the others' level, the same output for the same seed, its cost.
#include "knossos.hpp"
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
struct Run { Sound s;std::vector<KnossosView> views; };   // (a view every 64 frames)
static Run play(const KnossosPatch &p, double seconds, uint32_t seed = 1, double stop = -1, double tempo = 120, float transpose = 0) {
  KnossosVoice v;v.reset(seed);
  Run r;const int frames = int(seconds * Second);r.s.resize(size_t(frames) * 2);
  for (int at = 0; at < frames; at += 64) {
    KnossosCtx ctx;ctx.tempo = tempo;ctx.beat = double(at) / Second * tempo / 60;ctx.running = stop < 0 || at < stop * Second;
    ctx.transpose = transpose;ctx.root = 0;ctx.scaleMask = 0xab5;   // (C major)
    v.render(p, ctx, r.s.data() + at * 2, std::min(64, frames - at));
    r.views.push_back(v.view());
  }
  return r;
}
static double rms(const Sound &s, double from = 0, double to = -1) {
  double t = 0;size_t n = 0;const size_t end = to < 0 ? s.size() : size_t(to * Second) * 2;
  for (size_t i = size_t(from * Second) * 2; i < end; ++i, ++n) t += double(s[i]) * s[i];
  return std::sqrt(t / double(std::max<size_t>(1, n)));
}
static bool finite(const Sound &s) { return std::all_of(s.begin(), s.end(), [](float x) { return std::isfinite(x) && std::fabs(x) < 4; }); }
static std::vector<int> heads(const Run &r, int s) { std::vector<int> o;for (auto &v : r.views) if (o.empty() || o.back() != v.play[size_t(s)]) o.push_back(v.play[size_t(s)]);return o; }
static KnossosPatch base() { KnossosPatch p;knossosDefaults(p);p.seq.bits = {{0x55, 0x0f}};for (int s = 0; s < 2; ++s) for (int b = 0; b < 8; ++b) p.seq.cv[size_t(s)][size_t(b)] = float(b) / 8;p.stamp = knossosStamp();return p; }

static void sequencers() {
  { KnossosPatch p = base();p.v[KnLength1] = 4;p.v[KnLength2] = 2;   // five steps against three
    auto r = play(p, 4);const auto a = heads(r, 0), b = heads(r, 1);
    bool ok = a.size() > 10 && b.size() > 10;for (size_t k = 1; k < a.size(); ++k) ok &= a[k] == (std::max(a[k - 1], -1) + 1) % 5 || a[k - 1] < 0;
    for (size_t k = 1; k < b.size(); ++k) ok &= b[k] == (b[k - 1] + 1) % 3 || b[k - 1] < 0;
    CHECK(ok, "LENGTH: each sequencer goes round its own steps, in order");
    CHECK(r.views.back().seq == p.seq, "CORRUPT at nothing: the pattern stays"); }
  { KnossosPatch p = base();p.v[KnCorrupt1] = .5f;auto r = play(p, 30);
    CHECK(r.views.back().seq.bits[0] == p.seq.bits[0] && r.views.back().seq.cv[0] != p.seq.cv[0], "CORRUPT at noon: other notes, the same rhythm");
    CHECK(r.views.back().seq.cv[1] == p.seq.cv[1] && r.views.back().seq.bits[1] == p.seq.bits[1], "the other sequencer left alone");
    p.v[KnCorrupt1] = 1;r = play(p, 30);CHECK(r.views.back().seq.bits[0] != p.seq.bits[0], "past noon: the rhythm too");
    bool one = true;for (size_t k = 1; k < r.views.size(); ++k) { const unsigned x = r.views[k].seq.bits[0] ^ r.views[k - 1].seq.bits[0];one &= !(x & (x - 1)); }CHECK(one, "a bit at a time");
    KnossosPatch q = p;knossosFold(q, r.views.back());CHECK(q.seq == r.views.back().seq && q.stamp == p.stamp, "what it became comes back into the patch, no edit");
    q.stamp = knossosStamp();const auto kept = q.seq;knossosFold(q, r.views.back());CHECK(q.seq == kept, "never over an edit the voice has not seen"); }
  { KnossosPatch p = base();const auto was = p.seq;knossosShift(p, 0, 1);
    CHECK(p.seq.on(0, 1) && !p.seq.on(0, 0) && p.seq.cv[0][1] == was.cv[0][0], "BIT SHIFT: a step to the right, its voltage with it");
    knossosShift(p, 0, 1);knossosShift(p, 0, -1);knossosUnshift(p, 0);CHECK(p.seq == was, "BIT SHIFT + RESET: as it stood");
    p.v[KnLength1] = 3;for (int k = 0; k < 4; ++k) knossosShift(p, 0, 1);CHECK(p.seq.bits[0] == was.bits[0], "round LENGTH's steps, not eight");
    CHECK(p.seq.bits[1] == was.bits[1], "one sequencer at a time"); }
  { KnossosPatch p = base();const uint32_t st = p.stamp;knossosFlip(p, 0, 1, 99);
    CHECK(p.seq.on(0, 1) && p.seq.cv[0][1] != .125f && p.stamp != st, "BIT FLIP on: a new voltage");
    const float cv = p.seq.cv[0][1];knossosFlip(p, 0, 1, 100);CHECK(!p.seq.on(0, 1) && p.seq.cv[0][1] == cv, "off: the voltage it held stays"); }
  { KnossosPatch p = base();p.v[KnChain] = 1;p.v[KnLength2] = 3;auto r = play(p, 8);const auto a = heads(r, 0);
    CHECK(*std::max_element(a.begin(), a.end()) == 11, "CHAIN: one strip of both lengths, twelve steps");
    p.v[KnOffset] = 5;r = play(p, 4);const auto &v = r.views.back();CHECK((v.play[1] - v.play[0] + 24) % 12 == 5 || (v.play[0] - v.play[1] + 24) % 12 == 5, "CHAIN: the second head its offset away"); }
  { KnossosPatch p = base();knossosSave(p);const auto was = p.seq;p.seq.bits = {{1, 1}};p.v[KnLength1] = 2;
    CHECK(knossosRecall(p) && p.seq == was && p.length(0) == 8, "BUFFER: the pattern and its lengths back");
    KnossosPatch none = base();CHECK(!knossosRecall(none), "an empty BUFFER recalls nothing"); }
  { KnossosPatch p = base();auto r = play(p, 2.5);   // (SYNC: the session's beats)
    auto q = play(p, 2.5, 1, -1, 60);CHECK(heads(r, 0).size() > heads(q, 0).size() * 3 / 2, "SYNC: the session's tempo moves it"); }
  { KnossosPatch p = base();p.cable[KiReset] = KjTrig2;p.seq.bits[1] = 1;p.v[KnLength2] = 2;   // reset by SEQ2 every three steps
    const auto a = heads(play(p, 4), 0);CHECK(*std::max_element(a.begin(), a.end()) < 4, "a cable into RESET: back to the first step"); }
}
static double pitch(const Sound &s, double from, double to) {   // by its upward crossings
  int n = 0;double first = 0, last = 0;for (size_t i = size_t(from * Second); i + 1 < size_t(to * Second); ++i) if (s[i * 2] <= 0 && s[i * 2 + 2] > 0) { const double x = double(i) + s[i * 2] / (s[i * 2] - s[i * 2 + 2]);if (!n++) first = x;last = x; }
  return n > 1 ? (n - 1) * Second / (last - first) : 0;
}
static void sound() {
  { KnossosPatch p = base();p.v[KnSpread] = 0;p.v[KnEg2] = .8f;p.seq.bits = {{1, 0}};p.v[KnTrig] = 0;p.v[KnTempo] = 0;p.v[KnBlend] = 1;p.v[KnVcoSeq] = 0;p.v[KnQtz] = 1;
    auto r = play(p, 2);const double a = rms(r.s, .05, .15), b = rms(r.s, .5, .6);CHECK(a > .01 && b < a, "a struck note falls");
    const double hz = pitch(r.s, .05, .3);if (std::fabs(hz / knossosVcoHz(.5f) - 1) > .004) std::printf("  %.2f for %.2f\n", hz, knossosVcoHz(.5f));
    CHECK(std::fabs(hz / knossosVcoHz(.5f) - 1) < .004, "FREQUENCY's pitch");
    const double up = pitch(play(p, 1, 1, -1, 120, 12).s, .05, .3);CHECK(std::fabs(up / hz - 2) < .01, "TUNE: an octave up"); }
  { // QTZ at the session's key: every note it plays lies in C major
    KnossosPatch p = base();p.v[KnVcoSeq] = 1;p.v[KnQtz] = 0;p.v[KnEg2] = 1;p.v[KnBlend] = 1;p.v[KnTrig] = 0;p.v[KnRange1] = .8f;p.v[KnSpread] = 0;p.v[KnTempo] = .3f;int good = 0, all = 0;
    for (int b = 0; b < 8; ++b) { p.seq.bits = {{1, 0}};p.v[KnLength1] = 0;p.seq.cv[0][0] = -.6f + .15f * float(b);p.stamp = knossosStamp();
      const double hz = pitch(play(p, .4).s, .04, .2);if (hz < 10) continue;const double n = 69 + 12 * std::log2(hz / 440);const int k = int(std::lround(n));++all;
      const bool in = (0xab5 >> ((k % 12 + 12) % 12) & 1) && std::fabs(n - k) < .12;good += in;if (!in) std::printf("  note %.2f\n", n); }
    CHECK(all >= 6 && good == all, "QTZ at the session's key: every note in it"); }
  { KnossosPatch p = base();p.v[KnBlend] = 0;p.v[KnTrig] = 0;p.v[KnEg2] = .8f;auto a = play(p, 2);p.v[KnFold] = .7f;auto b = play(p, 2);
    auto bright = [](const Sound &s) { double d = 0, t = 0;for (size_t i = 2; i < s.size(); i += 2) { d += (s[i] - s[i - 2]) * (s[i] - s[i - 2]);t += s[i] * s[i]; }return d / (t + 1e-9); };
    CHECK(bright(b.s) > bright(a.s) * 4, "FOLD brightens"); }
  for (int i = 0; i < KnossosIns; ++i) for (int o = 0; o < KnossosOuts; ++o) {   // every cable there is, with the knobs up
    KnossosPatch p = base();p.cable[size_t(i)] = int8_t(o);p.v[KnFm] = p.v[KnRes] = p.v[KnModLvl] = p.v[KnRingLvl] = p.v[KnNoiseLvl] = p.v[KnUmix] = 1;p.v[KnCutEg] = p.v[KnFoldEg] = 1;p.v[KnFold] = .9f;
    if (!finite(play(p, .25).s)) { std::printf("  %d into %d\n", o, i);CHECK(false, "a cable breaks it"); }
  }
  { KnossosPatch p = base();auto r = play(p, 8, 1, 1);CHECK(rms(r.s, .2, 1) > .01 && rms(r.s, 7, 8) < 1e-3, "STOP: it rings out");
    const auto h = r.views.back().play[0];CHECK(r.views[size_t(1.2 * Second / 64)].play[0] == h, "and the sequencers stand"); }
  { KnossosPatch p;knossosDefaults(p);KnossosVoice v;v.reset(1);float b[512];double before = 0, after = 0;   // TRIGGER by hand, nothing sequenced
    for (int k = 0; k < 80; ++k) { KnossosCtx ctx;ctx.beat = k * 256. / Second * 2;ctx.scaleMask = 0xab5;ctx.press.trigger = k >= 40;v.render(p, ctx, b, 256);for (float x : b) (k < 40 ? before : after) += x * x; }
    CHECK(before < 1e-3 && after > 1, "TRIGGER strikes the voice"); }
  { KnossosPatch p;knossosRecipe(p, 3, 5);CHECK(play(p, 1, 7).s == play(p, 1, 7).s, "the same seed, the same sound"); }
}
static void recipes() {
  CHECK(knossosRecipes() >= 120 && knossosFamilies() >= 15, "its recipes");
  double lo = 9, hi = 0;std::vector<std::string> names;
  for (int k = 0; k < knossosRecipes(); ++k) {
    KnossosPatch p;knossosRecipe(p, k, uint32_t(k * 77 + 5));names.push_back(knossosRecipeName(k));
    auto r = play(p, 10);const double x = rms(r.s);lo = std::min(lo, x);hi = std::max(hi, x);
    if (x < .025 || x > .5 || !finite(r.s)) { std::printf("  %s %.4f\n", knossosRecipeName(k).c_str(), x);CHECK(false, "a recipe's level"); }
    CHECK(p.choice(KnQtz) == 0, "a recipe plays in the session's key");
  }
  std::sort(names.begin(), names.end());CHECK(std::unique(names.begin(), names.end()) == names.end(), "no two of one name");
  int quiet = 0;
  for (uint32_t k = 0; k < 160; ++k) {   // a draw, a sharp variation of it, a panel anew
    KnossosPatch p;knossosDraw(p, -1, k * 2654435761u + 1, KnossosMove);const int f = knossosFamilyOf(p);
    if (k % 4) { knossosVary(p, k * 40503u + 9, .75f);CHECK(knossosFamilyOf(p) == f, "a variation stays in its recipe"); }
    if (k % 4 > 1) knossosDrawPart(p, int(k / 4 % KnossosPanels), k * 977u + 3);
    auto r = play(p, 12);CHECK(finite(r.s), "a draw is bounded");
    const double x = rms(r.s);if (x < .006) { ++quiet;std::printf("  draw %u (%s, part %d) %.4f\n", k, knossosRecipeName(p.recipe).c_str(), k % 4 > 1 ? int(k / 4 % KnossosPanels) : -1, x); }
  }
  CHECK(quiet == 0, "no draw, variation or panel is silent");
  for (int pn = 0; pn < KnossosPanels; ++pn) { int list[16];const int n = knossosPanelCells(pn, list);
    for (int i = 0; i < n; ++i) { KnossosPatch p = base();if (list[i] != KnOffset) CHECK(knossosPanelOf(list[i]) == pn, "a cell knows its panel");CHECK(!knossosCellName(list[i]).empty() && !knossosCellText(p, list[i]).empty(), "and has its name and value"); } }
  for (int c = 0; c < KnossosValues; ++c) if (c != KnOffset) { int n = 0;for (int pn = 0; pn < KnossosPanels; ++pn) { int list[16];const int k = knossosPanelCells(pn, list);n += int(std::count(list, list + k, c)); }CHECK(n == 1, "every value stands once on the panel"); }
  for (int b = 0; b < KnossosButtons; ++b) { const int c = KnossosCellButton + b, pn = knossosPanelOf(c);int list[16];const int k = knossosPanelCells(pn, list);CHECK(std::count(list, list + k, c) == 1, "and every button"); }
  for (int from = 0; from < KnossosPanels; ++from) {   // SHIFT + the cross reaches every section from every other
    std::vector<int> seen{from};
    for (size_t i = 0; i < seen.size(); ++i) for (int k = 0; k < 4; ++k) { const int to = knossosPanelBeside(seen[i], k == 0 ? -1 : k == 1, k == 2 ? -1 : k == 3);if (std::find(seen.begin(), seen.end(), to) == seen.end()) seen.push_back(to); }
    CHECK(int(seen.size()) == KnossosPanels, "every section within reach");
  }
}
int main() {
  knossosWarm();
  sequencers();sound();recipes();
  { KnossosPatch p;knossosRecipe(p, 4, 1);const auto t = std::chrono::steady_clock::now();play(p, 20);
    std::printf("cost: %.2f%% of a core here\n", std::chrono::duration<double>(std::chrono::steady_clock::now() - t).count() / 20 * 100); }
  if (!failures) std::printf("knossos: all good\n");
  return failures ? 1 : 0;
}
