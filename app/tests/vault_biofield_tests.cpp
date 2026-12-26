// SPDX-License-Identifier: GPL-3.0-or-later
// VAULT's Biofield: its table and pages, its sound, its recipes and draws, its panel by hand, a seat of PARLIAMENT. Parts by name,
// to run at once; "recipes FROM EVERY", "fresh FROM EVERY", "spread FROM EVERY", "session SEED 1".
#include "../src/core.hpp"
#include "../src/parliament.hpp"
#include "../src/vault.hpp"
#include "../src/vault_biofield.hpp"
#include "../src/vault_dsp.hpp"
#include "../src/vault_ui.hpp"
#include <algorithm>
#include <unistd.h>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <set>
using namespace amalthea;
static int failures = 0, From = 0, Every = 1;
static void check(bool b, const std::string &m) { if (!b) { std::printf("FAIL %s\n", m.c_str()); ++failures; } }
static const VaultMachine &M = vaultBiofield(); constexpr int K = VmBiofield;
static int id(const char *s) { const int k = vaultParamOf(K, s); if (k < 0) { std::printf("FAIL no control %s\n", s); ++failures; return 0; } return k; }
static VaultPatch bare() { VaultPatch p; vaultRecall(p, K, 0); for (int k = 0; k < M.params; ++k) p.v[size_t(k)] = M.param[k].def; return p; }
static void put(VaultPatch &p, const char *s, int n) { const int k = id(s); const auto &q = M.param[k]; p.v[size_t(k)] = q.steps ? vaultAt(q, n) : float(n) / float(q.notches ? q.notches : 100); }
static bool same(const VaultPatch &a, const VaultPatch &b) { bool s = a.machine == b.machine; for (int k = 0; k < M.params; ++k) s &= std::fabs(a.v[size_t(k)] - b.v[size_t(k)]) < 1e-5f; return s; }
static double tone(const std::vector<float> &x, double hz, double from, double to) { double a = 0, b = 0, w = 0; const size_t i0 = size_t(from * VaultRate), i1 = std::min(x.size() / 2, size_t(to * VaultRate)); for (size_t i = i0; i < i1; ++i) { const double h = .5 - .5 * std::cos(2 * M_PI * double(i - i0) / double(i1 - i0)), t = 2 * M_PI * hz * double(i) / VaultRate; a += h * x[2 * i] * std::cos(t); b += h * x[2 * i] * std::sin(t); w += h; } return 2 * std::hypot(a, b) / w; }
static double pitch(const std::vector<float> &x, double from, double to) { double first = -1, last = -1; int n = 0; for (size_t i = size_t(from * VaultRate); i + 1 < std::min(x.size() / 2, size_t(to * VaultRate)); ++i) { const double a = x[2 * i], b = x[2 * i + 2]; if (a < 0 && b >= 0) { const double t = double(i) - a / (b - a); if (first < 0) first = t; else ++n; last = t; } } return n ? n * VaultRate / (last - first) : 0; }
static double rms(const std::vector<float> &x, double from, double to, int side = -1) { double s = 0; size_t n = 0; for (size_t i = size_t(from * VaultRate) * 2; i < std::min(x.size(), size_t(to * VaultRate) * 2); ++i) if (side < 0 || int(i & 1) == side) { s += double(x[i]) * x[i]; ++n; } return std::sqrt(s / double(std::max<size_t>(1, n))); }

static void table() {
  std::set<std::string> ids, names, f; std::set<int> cc, native; int covered = 0; check(M.params == BiofieldParams && std::string(M.name) == "BIOFIELD" && M.params <= VaultParamsMax, "the Biofield: " + std::to_string(M.params) + " controls");
  for (int k = 0; k < M.params; ++k) { const auto &q = M.param[k]; check(ids.insert(q.id).second && vaultParamOf(K, q.id) == k, std::string("an id of its own: ") + q.id); if (q.cc >= 0) check(vaultCcFree(q.cc) && cc.insert(q.cc).second, std::string("a CC of its own: ") + q.id); check(q.def >= 0 && q.def <= 1, "a default in its range"); if (biofieldNative(k) >= 0) check(biofieldNative(k) < 383 && native.insert(biofieldNative(k)).second, std::string("a parameter of its own: ") + q.id); }
  check(int(cc.size()) >= 90, "CCs given: " + std::to_string(cc.size())); for (int s = 0; s < M.sections; ++s) { check(M.section[s].first == covered, "sections follow each other"); covered += M.section[s].count; } check(covered == M.params, "every control in a section");
  auto is = [](int k, const char *s) { check(std::string(M.param[k].id) == s, std::string("its place: ") + s + ", " + M.param[k].id); }; is(bloOsc(1, BoShape), "o2.shape"); is(bloOsc(2, BoKey), "o3.key"); is(BbSync, "sync"); is(BbGlideMode, "glide.mode"); is(BbColour, "noise.col"); is(bloFilter(0, BfCut), "f1.cut"); is(bloFilter(1, BfPanMod), "f2.pm"); is(BbRouting, "route"); is(bloEnv(1, BeRelease), "ae.r"); is(bloEnv(3, BeSustain2), "e4.s2"); is(bloLfo(2, BlFade), "l3.fade"); is(bloMatrix(15, BmDestination), "m16.d"); is(bloMatrix(3, BmAmount), "m4.a"); is(bloModifier(3, BdConstant), "x4.k"); is(BbAmpMod, "amp.mod"); is(BbFx1, "fx1"); is(BbFx2Mix, "fx2.mix"); is(BbVolume, "volume");
  std::set<std::string> listed; for (int k : vaultListOrder(K)) listed.insert(vaultListName(K, k)); check(int(listed.size()) == M.params, "no two lines alike");
  for (int r = 0; r < M.recipes; ++r) { check(names.insert(M.recipe[r].name).second, std::string("a recipe twice: ") + M.recipe[r].name); f.insert(M.recipe[r].family); VaultPatch p; vaultRecall(p, K, r); for (int k = 0; k < M.params; ++k) check(p.v[size_t(k)] >= 0 && p.v[size_t(k)] <= 1, "a recipe in range"); } check(M.recipes >= 300 && f.size() >= 18, "a wide spread of recipes"); for (auto &s : biofieldRecipeFaults()) check(false, "a recipe reads: " + s);
  // each control is on the page it opens, or on the dial it lights
  for (int k = 0; k < M.params; ++k) { const auto q = biofieldPage(k); int found = q.left == k || q.right == k; for (int d : q.four) found += d == k; check(found > 0 && q.name && *q.name, std::string("found on its page: ") + M.param[k].id); check(q.row < 0 || (q.led >= 0 && q.led < 4), "a lamp"); for (int d : {q.left, q.right}) check(d < M.params, "a page's dials"); }
  std::set<int> seen; std::vector<int> open = {0}; while (!open.empty()) { const int k = open.back(); open.pop_back(); if (!seen.insert(k).second) continue; for (int to : {(k + 1) % M.params, M.row(k, 1), M.row(k, -1)}) { check(to >= 0 && to < M.params, "a row on"); open.push_back(to); } } check(int(seen.size()) == M.params, "every control within reach");
  std::set<std::string> waves; for (int t = 0; t < BloTables; ++t) { waves.insert(biofieldTableName(t)); double most = 0; float w[128]; for (float at : {0.f, .3f, .6f, .97f}) { biofieldFrame(t, at, w); for (float v : w) { check(std::isfinite(v) && std::fabs(v) <= 1, "a wave in range"); most = std::max(most, double(std::fabs(v))); } } check(most > (t < BloMade ? .5 : .1), std::string("a wave to hear: ") + biofieldTableName(t)); } check(waves.size() >= 118, "tables by name: " + std::to_string(waves.size()));
}
static void sound() {
  auto p = bare(); auto play = [&](std::vector<VaultPlayed> n, double s) { return vaultRenderOffline(p, n, s); }; auto hold = [&](int key = 69, double s = 1.2) { return play({{0, s, key, .8f}}, s); }; auto start = [&] { p = bare(); put(p, "f1.type", 0); put(p, "o1.shape", BsSine); };
  start(); auto x = hold(); check(std::fabs(1200 * std::log2(pitch(x, .3, 1.1) / 440)) < 4, "A: 440 Hz, " + std::to_string(pitch(x, .3, 1.1))); const double sine = rms(x, .3, 1.1); check(sine > .02, "heard: " + std::to_string(sine)); check(tone(x, 880, .3, 1.1) < tone(x, 440, .3, 1.1) * .03, "a sine");
  for (int key : {33, 57, 81, 93}) check(std::fabs(1200 * std::log2(pitch(hold(key), .3, 1.1) / (440 * std::exp2((key - 69) / 12.)))) < 6, "in tune: " + std::to_string(key));
  put(p, "o1.oct", 3); check(std::fabs(pitch(hold(), .3, 1.1) / 220 - 1) < .004, "OCTAVE 16'"); start(); put(p, "o1.semi", 19); check(std::fabs(pitch(hold(), .3, 1.1) / 659.26 - 1) < .004, "SEMITONE +7"); start();
  put(p, "o1.shape", BsSaw); x = hold(); { bool falls = true; for (int h = 2; h < 9; ++h) falls &= std::fabs(tone(x, 440 * h, .3, 1.1) / tone(x, 440, .3, 1.1) * h - 1) < .3; check(falls, "SAW: every overtone in its measure"); }
  put(p, "o1.shape", BsPulse); put(p, "o1.pw", 127); x = hold(); check(tone(x, 880, .3, 1.1) < tone(x, 440, .3, 1.1) * .06 && tone(x, 1320, .3, 1.1) > tone(x, 440, .3, 1.1) * .2, "PULSE, 127: a square");
  // filters: a low pass is steep, a high pass takes the note, the envelope opens; self oscillation; the second one, and which side it is on
  start(); put(p, "o1.shape", BsSaw); put(p, "f1.type", BftLP24); put(p, "f1.cut", 60); put(p, "f1.key", 64); x = hold(45); const double open = tone(x, 110, .3, 1.1); check(tone(x, 1760, .3, 1.1) * 16 < open * .03, "LP 24 dB: steep"); put(p, "f1.type", BftHP24); check(tone(hold(45), 110, .3, 1.1) < open * .1, "HP 24 dB: the note gone");
  start(); put(p, "o1.shape", BsSaw); put(p, "f1.type", BftLP24); put(p, "f1.cut", 40); put(p, "f1.env", 124); put(p, "fe.d", 50); x = hold(57); check(tone(x, 880, 0, .05) > 5 * tone(x, 880, .8, 1.1), "FILTER ENV: open, then shut");
  start(); put(p, "o1.shape", 0); put(p, "noise", 40); put(p, "f1.type", BftLP24); put(p, "f1.cut", 59); put(p, "f1.res", 127); put(p, "f1.key", 96); x = hold(69, 2); check(rms(x, 1, 2) > .005, "RESONANCE: it sings");
  start(); put(p, "o1.bal", 127); put(p, "f1.pan", 0); put(p, "f2.pan", 127); x = hold(); check(rms(x, .3, 1.1, 1) > 8 * rms(x, .3, 1.1, 0), "BALANCE to filter 2, right"); put(p, "o1.bal", 0); x = hold(); check(rms(x, .3, 1.1, 0) > 8 * rms(x, .3, 1.1, 1), "BALANCE to filter 1, left");
  // envelopes, voices, FM, ring, matrix, wavetables, effects
  start(); put(p, "ae.a", 70); x = hold(); check(rms(x, 0, .03) < rms(x, .8, 1.1) * .4, "AMP ENV ATTACK"); start(); put(p, "ae.r", 10); x = play({{0, .5, 69, 1}}, 1.2); check(rms(x, .7, 1.1) < sine * .01, "let go: silence");
  x = play({{0, 1.2, 57, 1}, {0, 1.2, 64, 1}, {0, 1.2, 73, 1}}, 1.2); check(tone(x, 220, .3, 1.1) > .01 && tone(x, 329.63, .3, 1.1) > .01 && tone(x, 554.37, .3, 1.1) > .01, "POLY: a chord"); put(p, "mono", 1); x = play({{0, 1.4, 57, 1}, {.1, 1.4, 69, 1}}, 1.4); check(tone(x, 440, .5, 1.3) > 10 * tone(x, 220, .5, 1.3), "MONO: the last key");
  start(); put(p, "o2.shape", BsSine); put(p, "o2.lvl", 0); put(p, "o1.fms", 2); put(p, "o1.fm", 100); x = hold(); check(tone(x, 880, .3, 1.1) + tone(x, 1320, .3, 1.1) > tone(x, 440, .3, 1.1) * .1, "FM by osc 2: overtones"); start(); put(p, "o1.lvl", 0); put(p, "o2.shape", BsSine); put(p, "o2.semi", 19); put(p, "o2.lvl", 0); put(p, "ring", 127); x = hold(); check(tone(x, 1099.26, .3, 1.1) > .005 && tone(x, 219.26, .3, 1.1) > .005, "RING: sum and difference");
  start(); put(p, "m1.s", 30); put(p, "m1.a", 64 + 32); put(p, "m1.d", 0); const double bent = 12 * std::log2(pitch(hold(), .3, 1.1) / 440); check(bent > 2 && bent < 6, "MATRIX: maximum to PITCH, " + std::to_string(bent)); start(); put(p, "o1.shape", id("o1.shape") >= 0 ? BsTable + 34 : 0); put(p, "o1.pw", 0); auto dull = hold(); put(p, "o1.pw", 120); auto bright = hold(); auto high = [&](const std::vector<float> &y) { double s = 0; for (int h = 6; h < 20; ++h) s += tone(y, 440 * h, .3, 1.1); return s / tone(y, 440, .3, 1.1); }; check(high(bright) > high(dull) * 1.3, "a table: its waves by PULSEWIDTH");
  start(); put(p, "ae.r", 5); put(p, "fx2", BxDelay); put(p, "fx2.mix", 90); x = play({{0, .1, 69, 1}}, 2); check(rms(x, .5, 1.9) > sine * .02, "DELAY: heard after the note"); put(p, "fx2", BxReverb); x = play({{0, .1, 69, 1}}, 2); check(rms(x, .3, 1) > sine * .01, "REVERB: heard after the note"); for (int t = 1; t < BxTypes; ++t) { start(); put(p, "fx2", t); put(p, "fx2.mix", 127); check(rms(hold(), .3, 1.1) > sine * .02, "an effect passes: " + std::to_string(t)); if (t < 6) { start(); put(p, "fx1", t); put(p, "fx1.mix", 127); check(rms(hold(), .3, 1.1) > sine * .02, "effect 1 passes: " + std::to_string(t)); } }
  // everything anywhere: it stays whole, and a plain sound after it is as before
  struct { uint32_t s = 7; uint32_t next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; } } rng; for (int t = 0; t < 60; ++t) { vaultRecall(p, K, int(rng.next() % uint32_t(M.recipes))); for (int k = 0; k < M.params; ++k) { const auto &q = M.param[k]; if (k != BbVolume && rng.next() % 2) p.v[size_t(k)] = q.steps ? vaultAt(q, int(rng.next() % uint32_t(q.steps))) : float(rng.next() % 1001) / 1000; } bool whole = true; for (float v : play({{0, .4, 30 + int(rng.next() % 60), 1}, {.1, .5, 60, .5f}}, .7)) whole &= std::isfinite(v) && std::fabs(v) < 60; check(whole, "anything goes: " + std::to_string(t)); } start(); check(std::fabs(rms(hold(), .3, 1.1) / sine - 1) < .01, "and a plain one after it");
}
static void recipes() {
  for (int r = From; r < M.recipes; r += Every) {
    VaultState s; vaultBlank(s, K, 1); vaultRecall(s.patch, K, r); if (r % 2) vaultSeqRoll(s, VaAll, uint32_t(r)); else s.seq.on = false; VaultAudio a; a.activate(true); a.submit(s, -1, 0); a.transport(true); std::vector<float> b(512); double sum = 0, peak = 0, late = 0, most = 0; bool whole = true;
    for (int k = 0; k < 1300; ++k) { if (k == 1000) a.transport(false); a.render(b.data(), 256); double q = 0; for (float v : b) { whole &= std::isfinite(v); q += v * v; peak = std::max(peak, double(std::fabs(v))); } sum += q; most = std::max(most, q); } a.submit(s, -1, 0); for (int k = 0; k < 4200; ++k) { a.render(b.data(), 256); if (k > 4100) for (float v : b) late = std::max(late, double(std::fabs(v))); }
    for (int more = 0; more < 4 && late >= .002; ++more) { late = 0; for (int k = 0; k < 1500; ++k) { a.render(b.data(), 256); if (k > 1400) for (float v : b) late = std::max(late, double(std::fabs(v))); } }   // (a long fall is a fall)
    const std::string n = M.recipe[r].name; check(whole && std::sqrt(most / 512) > .02 && peak < .995, n + ": heard, and whole: " + std::to_string(std::sqrt(most / 512)) + ", " + std::to_string(peak)); check(late < .002, n + ": silent in the end (" + std::to_string(late) + ")");
  }
}
static void spread() {   // new recipes: in some more draws than there are recipes most of them come up, as chance has it
  const uint32_t many = uint32_t(M.recipes) * 10 / 9; VaultPatch p; std::set<int> had; for (uint32_t s = uint32_t(1 + From) * many, n = 0; n < many; ++n, ++s) { vaultDraw(p, K, -1, s); had.insert(p.recipe); bool in = true; for (int k = 0; k < M.params; ++k) in &= p.v[size_t(k)] >= 0 && p.v[size_t(k)] <= 1; check(in, "values in their range"); } check(int(had.size()) > M.recipes * 11 / 20, "all kinds come up: " + std::to_string(had.size()));
}
static void struck() {   // a bass speaks at once, and dies away when let go rather than stopping dead: never like a tape run backwards
  int n = 0, late = 0; std::string which; for (int r = From; r < M.recipes; r += Every) if (std::string(M.recipe[r].family).find("BASS") != std::string::npos) { VaultPatch p; vaultRecall(p, K, r); const auto x = vaultRenderOffline(p, {{0, .5, 41, .9f}}, .6); double most = 0; for (double t = 0; t < .5; t += .05) most = std::max(most, rms(x, t, t + .05)); ++n; if (std::max(rms(x, 0, .05), rms(x, .05, .1)) < most * .4) { ++late; which += std::string(" ") + M.recipe[r].name; } }
  std::printf("basses: %d of %d late%s\n", late, n, which.c_str()); check(n > 20 && late <= n / 12, "basses speak at once");
}
static void draws() {
  VaultPatch p, q;
  // delay and reverb are VAULT's own: no recipe has the instrument's, and no draw brings them back
  auto dry = [](const VaultPatch &a) { return vaultPlace(M.param[BbFx2], a.v[BbFx2]) < BxDelay; }; for (int r = 0; r < M.recipes; ++r) { vaultRecall(p, K, r); check(dry(p), std::string("no delay, no reverb: ") + M.recipe[r].name); }
  for (uint32_t s = 1; s < 60; ++s) { vaultRecall(p, K, int(s * 7)); vaultVary(p, s); check(dry(p), "a variation is dry"); vaultDrawSection(p, vaultSectionOf(K, BbFx2), s); check(dry(p), "a section's draw is dry"); if (s % 2) put(p, "fx2", BxReverb); vaultDrawParam(p, BbFx2, s); check(dry(p), "X on its type is dry"); if (s < 12) { vaultDraw(p, K, -1, s); check(dry(p), "a new tone is dry"); } }
  vaultDraw(p, K, 5, 9); vaultDraw(q, K, 5, 9); check(same(p, q), "a draw is its seed's"); for (uint32_t s = 1; s < 60; ++s) { q = p; vaultVary(q, s); check(q.recipe == p.recipe && !same(p, q), "a variation: the same recipe, not the same sound"); }
  int moved = 0; for (int sec = 0; sec < M.sections; ++sec) { const auto &S = M.section[sec]; for (uint32_t s = 1; s < 8; ++s) { q = p; vaultDrawSection(q, sec, s); for (int k = 0; k < M.params; ++k) if (q.v[size_t(k)] != p.v[size_t(k)]) { check(k >= S.first && k < S.first + S.count, std::string("a section's draw stays in it: ") + S.name + ", " + M.param[k].id); ++moved; } } } check(moved > 100, "sections move: " + std::to_string(moved));
  for (int k = 0; k < M.params; ++k) { q = p; vaultDrawParam(q, k, 33); check(q.v[size_t(k)] != p.v[size_t(k)], std::string("X moves the control: ") + M.param[k].id); }
}
static void fresh() {   // SHIFT + X held: tones of their own, heard, no two alike
  const int many = 240; int quiet = 0, n = 0; std::vector<VaultPatch> made; double least = 9; auto apart = [&](const VaultPatch &a, const VaultPatch &b) { double d = 0; int m = 0; for (int k = 0; k < M.params; ++k) if (M.param[k].roam > 0) { d += std::fabs(a.v[size_t(k)] - b.v[size_t(k)]); ++m; } return d / m; }; std::string which;
  for (int s = From; s < many; s += Every, ++n) { VaultPatch p; vaultDraw(p, K, -1, uint32_t(s * 7919 + 3)); for (auto &q : made) least = std::min(least, apart(p, q)); check(p.made >= 1000 && vaultRecipeName(p) != vaultRecipeNameOf(K, p.recipe), "a name of its own"); made.push_back(p); const auto x = vaultRenderOffline(p, {{0, 1.6, 48, .9f}, {.4, 1.6, 60, .8f}}, 2); double most = 0; for (double t = 0; t < 1.9; t += .1) most = std::max(most, rms(x, t, t + .1)); if (most < .01) { ++quiet; which += " " + std::to_string(s); } }
  std::printf("new tones: %d of %d quiet%s, %.3f between the two most alike\n", quiet, n, which.c_str(), least); check(quiet <= std::max(1, n / 30), "new tones are heard"); check(least > .004, "no two alike");
}
static void editor() {
  Editor e; e.splash = false; e.entropy = 0xb10f31du; e.page = Page::Appliances; e.openVault(); e.action(Action::Right); e.action(Action::Right); check(e.page == Page::VaultShelf && e.vault->shelf == K, "the shelf"); e.action(Action::Enter); auto *g = e.vault.get(); check(e.page == Page::VaultPanel && g->patch.machine == K && !g->playing && g->seq.on && g->reverb.level == 0, "ENTER: the Biofield, stopped");
  for (int k = 0; k < M.params; ++k) { g->at = k; e.action(Action::Right); check(g->at == (k + 1) % M.params, "RIGHT: the next control"); } const int start = g->at = 0; std::set<int> seen; for (int k = 0; k < M.sections; ++k) { seen.insert(M.param[g->at].section); e.action(Action::NextTrack); } check(int(seen.size()) == M.sections && g->at == start, "F2: section by section, and round");
  for (const char *n : {"f1.cut", "fe.d", "o1.semi", "o1.shape", "m3.d", "volume"}) { const int k = g->at = id(n); g->patch.v[size_t(k)] = .5f; e.action(Action::Up); check(g->patch.v[size_t(k)] > .5f, std::string("UP: more: ") + n); }
  { const int k = g->at = id("f1.cut"); put(g->patch, "f1.cut", 60); e.action(Action::Up); check(biofieldValue(k, g->patch.v[size_t(k)]) == 61 && vaultValueText(g->patch, k) == "61", "UP: one of the display's steps"); put(g->patch, "o1.bal", 64); check(vaultValueText(g->patch, id("o1.bal")) == "MID", "BALANCE in the middle"); put(g->patch, "f1.env", 64 - 20); check(vaultValueText(g->patch, id("f1.env")) == "-20", "signed, as on the display"); }
  g->at = id("o1.det"); e.shift2 = true; e.action(Action::Down); e.shift2 = false; check(g->at == id("o2.det"), std::string("FUNC + DOWN: oscillator 2: ") + M.param[g->at].id);
  g->at = id("f1.cut"); e.action(Action::ColumnSettings); g->heardCc = 74; e.vaultHeard(); check(g->midi.cc[size_t(id("f1.cut"))] == 74, "LEARN"); const auto before = g->patch; e.shift = true; e.action(Action::RandomizeColumn); e.shift = false; check(g->patch.recipe != before.recipe && g->patch.machine == K, "SHIFT + X"); e.action(Action::Undo); check(same(g->patch, before), "undone");
  g->seq.targets = 6; g->patch.stick.clear(); e.vaultStickClick(); check(g->patch.stick.size() >= 5, "the stick takes controls: " + std::to_string(g->patch.stick.size())); for (auto &t : g->patch.stick) check(!M.param[t.param].steps && t.param != BbVolume, "none a choice");
  e.shift = true; e.action(Action::Master); e.shift = false; check(e.page == Page::VaultRecipes, "RECIPES"); e.action(Action::Right); e.action(Action::Down); e.action(Action::Enter); check(e.page == Page::VaultPanel && g->patch.machine == K && !g->patch.made, "one taken"); int count = 0; for (auto &f : vaultFamilies(K)) count += int(f.recipe.size()); check(count == M.recipes, "every recipe in the browser once");
  ++g->revision; e.action(Action::Patterns); g->snapSlot = 3; e.action(Action::SavePattern); const auto kept = g->patch; vaultDraw(g->patch, K, -1, 4); e.action(Action::LoadPattern); check(same(g->patch, kept), "a snapshot holds it all");
  e.action(Action::Back); if (e.page != Page::VaultPanel) e.page = Page::VaultPanel; e.action(Action::TrackSettings); for (int t = 0; t < VaultSettingsTabs; ++t) { for (int k = 0; k < 14; ++k) { e.action(Action::Right); e.action(Action::Down); } e.action(Action::NextTrack); } check(e.page == Page::VaultSettings, "SETTINGS: round its tabs"); check(vaultSeqTargets(K) > 12, "MODULATION has controls to move: " + std::to_string(vaultSeqTargets(K)));
  // the panel draws for every control, and the notice never hides what is turned
  e.page = Page::VaultPanel; Canvas c(1024, 768); for (int k = 0; k < M.params; ++k) { g->at = k; float x, y; M.place(k, x, y); check(x > 0 && x < 1024 && y > 46 && y <= 400, "a place on the panel"); vaultPanel(c, e, *g); }
}
static void seats() {
  Editor e; e.splash = false; e.entropy = 0x77aa55u; e.page = Page::Appliances; e.openParliament(); auto &p = *e.parliament; check(parliamentAddSeat(e, 0, PkVault, 5) && parliamentAddSeat(e, 1, PkVault, 6), "two seats"); e.parliamentFocus(0); auto &v = *p.vault[0]; const auto cs = v.patch; e.page = Page::VaultSettings; v.settingsTab = 0; v.settingsField = 0; e.action(Action::Right); e.action(Action::Right); check(v.patch.machine == K, "SYNTH: the Biofield");
  vaultRecall(v.patch, v.patch.machine, 0);   // (a known recipe: now and then a draw is hardly heard, and the seat is what is tried here)
  VaultRackAudio rack; for (int k = 0; k < 2; ++k) { rack.track(k).activate(true); rack.track(k).submit(*p.vault[size_t(k)], -1, 0); rack.track(k).transport(true); rack.mix(k, 0, 0, 0); } static float lanes[VaultRackTracks][512]; double loud = 0; for (int n = 0; n < 900; ++n) { rack.tracks(lanes, 256); for (float s : lanes[0]) loud = std::max(loud, double(std::fabs(s))); } check(loud > .01, "heard in its seat: " + std::to_string(loud)); e.action(Action::Left); e.action(Action::Left); check(v.patch.machine == 0 && same(v.patch, cs), "SYNTH back: the CS-80, as it was left");
}
static void sway() {   // MODULATION, off in every draw; turned up by hand: few targets, each one heard, never what would undo the sound; the performer may go on
  static std::array<VaultSeqLane, VaultSeqLanesMax> l; std::set<int> never; for (const char *n : {"fe.a", "ae.a", "e3.a", "e4.a", "noise", "volume", "amp"}) never.insert(id(n)); for (int o = 1; o < 4; ++o) for (const char *n : {".semi", ".oct", ".det", ".lvl"}) never.insert(id(("o" + std::to_string(o) + n).c_str()));
  int most = 0, none = 0; double sum = 0, n = 0; VaultState g; vaultBlank(g, K, 5);
  for (int r = 0; r < M.recipes; ++r) {
    vaultDraw(g.patch, K, r, uint32_t(r * 31 + 7)); vaultSeqRoll(g, VaAll, uint32_t(r * 977 + 3)); check(g.seq.modVary == 0, "VARIATION starts at 0"); check(!g.seq.targets, "a new sequence: MODULATION off"); g.seq.targets = uint8_t(1 + r % 10);
    const int k = vaultSeqLanes(g.seq, K, 0, l, g.patch.v.data()); most = std::max(most, k); none += !k; sum += k; ++n; for (int i = 0; i < k; ++i) check(!never.count(l[size_t(i)].param), std::string("never moves ") + (l[size_t(i)].param < M.params ? M.param[l[size_t(i)].param].id : "?") + " in " + vaultRecipeName(g.patch));
    auto q = g.seq; q.targets = 10; q.modVary = 0; const int first = vaultSeqLanes(q, K, 0, l, g.patch.v.data()); std::set<int> a, b; for (int i = 0; i < first; ++i) a.insert(l[size_t(i)].param); const int later = vaultSeqLanes(q, K, 7, l, g.patch.v.data()); for (int i = 0; i < later; ++i) b.insert(l[size_t(i)].param); check(a == b, "VARIATION 0: the same targets");
    q.targets = 40; check(vaultSeqLanes(q, K, 0, l, g.patch.v.data()) == 40, "as many as the performer wants");
  }
  std::printf("targets: %.1f a recipe, %d at most, none in %d\n", sum / n, most, none); check(most <= 10 && most >= 8 && none == 0, "one to ten");
}
static void session() {   // hours of drawing in little: one engine through sound after sound, and beside it one just switched on with the same
  auto run = [](VaultAudio &a, double seconds) { static float b[512]; double q = 0; int n = 0; for (int k = 0; k < int(seconds * 44100 / 256); ++k) { a.render(b, 256); for (float x : b) { check(std::isfinite(x) && std::fabs(x) < 4, "a number, and no blast"); q += double(x) * x; ++n; } } return std::sqrt(q / n); };
  const int draws = 24; VaultState g; vaultBlank(g, K, uint32_t(From * 7717 + 1)); VaultAudio a; a.activate(true); a.submit(g, -1, 0); a.transport(true); run(a, .5); int off = 0, row = 0, worst = 0; std::string which;
  for (int i = 0; i < draws; ++i) {
    const auto d = uint32_t(From * 100003 + i * 7919 + 11); vaultDraw(g.patch, K, From % 4 == 3 ? -1 : int(d % uint32_t(M.recipes)), d); vaultSeqRoll(g, VaAll, d); a.submit(g, -1, 0); run(a, 2.5); a.transport(false); run(a, 1.5); a.transport(true);
    const double kept = run(a, 3); VaultAudio f; f.activate(true); f.submit(g, -1, 0); run(f, 1.5); f.transport(true); const double now = run(f, 3);
    if (std::max(kept, now) > .002 && (kept < now * .4 || kept > now * 2.5)) { ++off; worst = std::max(worst, ++row); which += " " + vaultRecipeName(g.patch); } else row = 0;   // (a sweep that never stops may stand elsewhere: now and then one differs)
  }
  std::printf("session %d: %d of %d off%s, %u jumps nowhere\n", From, off, draws, which.c_str(), biofieldSkipped()); check(biofieldSkipped() == 0, "never where there is no code"); check(off <= 3 && worst < 3, "as good after many sounds as when switched on");
}
static std::string slurp(const std::string &p) { std::ifstream f(p, std::ios::binary); std::ostringstream o; o << f.rdbuf(); return o.str(); }
static std::string formerly(std::string s) { for (size_t at; (at = s.find("BIOFIELD")) != std::string::npos;) s.replace(at, 8, "BLOFELD"); return s; }
static void former() {   // what was kept under the synthesizer's former name (up to build 255) loads whole
  const auto root = (std::filesystem::temp_directory_path() / (std::to_string(getpid()) + "-amalthea-biofield-former")).string(); std::filesystem::remove_all(root); std::filesystem::create_directories(root); const int solo = 7;
  VaultState g; vaultBlank(g, K, 5); vaultRecall(g.patch, K, solo); put(g.patch, "f1.cut", 33); vaultCcSet(g.midi, K, id("f1.cut"), 74); g.snap[2] = std::make_shared<const VaultState>(g); std::string err; check(saveVault(g, root, 1, err), "saved " + err);
  const auto path = vaultSessionPath(root, 1), old = formerly(slurp(path)); check(old.find("machine BLOFELD") != std::string::npos, "as it was written"); { std::ofstream f(path, std::ios::binary | std::ios::trunc); f << old; }
  VaultState b; check(loadVault(b, root, 1, err), "a former session loads: " + err); check(same(b.patch, g.patch) && b.patch.recipe == solo && b.midi.cc == g.midi.cc, "whole"); check(b.snap[2] && same(b.snap[2]->patch, g.patch) && b.snap[2]->patch.recipe == solo, "its snapshots too");
  const auto kept = root + "/midi"; check(saveVaultMidi(g.midi, K, kept), "KEEP"); { const auto was = formerly(slurp(kept)); std::ofstream f(kept, std::ios::binary | std::ios::trunc); f << was; } VaultMidi m; check(loadVaultMidi(m, K, kept) && m.cc == g.midi.cc, "its MIDI setup");
  check(saveVaultMidi(g.midi, K, kept), "KEEP again"); const auto now = slurp(kept); check(now.find("BLOFELD") == std::string::npos && now.find("machine BIOFIELD") == now.rfind("machine BIOFIELD"), "one setup, under its name now");
  GranolaSynth s, r; s.engine = GeVault; granolaSetTone(s, g.patch); std::ostringstream o; granolaWriteTone(o, s); std::istringstream l(formerly(o.str())); check(granolaReadTone(l, r) && r.tone && same(*r.tone, g.patch) && r.tone->recipe == solo, "a GRANOLA track"); std::filesystem::remove_all(root);
}
static void cost() { double worst = 0; int at = 0; for (int r = From; r < M.recipes; r += Every == 1 ? 16 : Every) { VaultPatch p; vaultRecall(p, K, r); double cpu = 0; std::vector<VaultPlayed> n; for (int k = 0; k < 8; ++k) n.push_back({0, 2, 40 + 5 * k, 1}); vaultRenderOffline(p, n, 2, &cpu); if (cpu > worst) { worst = cpu; at = r; } } std::printf("eight notes: at most %.2f%% of a core (%s)\n", worst * 100, M.recipe[at].name); check(worst < .12, "its cost"); }
int main(int argc, char **argv) {
  const std::string only = argc > 1 ? argv[1] : ""; if (argc > 3) { From = std::atoi(argv[2]); Every = std::max(1, std::atoi(argv[3])); } const std::pair<const char *, void (*)()> part[] = {{"sway", sway}, {"session", session}, {"table", table}, {"sound", sound}, {"recipes", recipes}, {"draws", draws}, {"struck", struck}, {"spread", spread}, {"fresh", fresh}, {"editor", editor}, {"seats", seats}, {"former", former}, {"cost", cost}};
  bool any = false; for (auto &[n, f] : part) if (only.empty() || only == n) { f(); any = true; } if (!any) { std::printf("no such part\n"); return 2; } check(biofieldSkipped() == 0, "the engine never went where there is no code: " + std::to_string(biofieldSkipped())); std::printf("%d failures\n", failures); return failures != 0;
}
