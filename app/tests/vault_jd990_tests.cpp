// SPDX-License-Identifier: GPL-3.0-or-later
// VAULT's JD-990: its table, its sound, its recipes and draws, its panel by hand, a seat of PARLIAMENT, long sessions beside an engine just
// switched on, and its instrument in TRACKER. Its system and its waves are not in the repository: with JD990_ROM set to a folder that
// holds the four files all of it runs, without it what needs no sound does. How near it is to the instrument is measured elsewhere
// (docs/JD-990.md). Parts by name; "recipes FROM EVERY", "fresh FROM EVERY", "spread FROM EVERY", "session SEED 1".
#include "audio.hpp"
#include "core.hpp"
#include "legacy_project.hpp"
#include "parliament.hpp"
#include "seance.hpp"
#include "tracker_vault.hpp"
#include "vault.hpp"
#include "vault_dsp.hpp"
#include "vault_jd990.hpp"
#include "vault_ui.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <memory>
#include <set>
#include <thread>
using namespace amalthea;
static int failures = 0, From = 0, Every = 1;
static void check(bool b, const std::string &m) { if (!b) { std::printf("FAIL %s\n", m.c_str()); ++failures; } }
static const VaultMachine &M = vaultJd990(); constexpr int K = VmJd990;
static int id(const char *s) { const int k = vaultParamOf(K, s); if (k < 0) { std::printf("FAIL no control %s\n", s); ++failures; return 0; } return k; }
static void put(VaultPatch &p, int k, int n) { p.v[size_t(k)] = jdFrom(k, n); }
static void put(VaultPatch &p, const char *s, int n) { put(p, id(s), n); }
// one tone, plain: the sawtooth, no filter, on and off at once, no effects
static VaultPatch bare() { VaultPatch p; vaultRecall(p, K, 0); for (int k = 0; k < M.params; ++k) p.v[size_t(k)] = M.param[k].def; put(p, "ch", 0); put(p, "rv", 0); put(p, "a.a.t4", 0); return p; }
static bool same(const VaultPatch &a, const VaultPatch &b) { bool s = a.machine == b.machine; for (int k = 0; k < M.params; ++k) s &= std::fabs(a.v[size_t(k)] - b.v[size_t(k)]) < 1e-5f; return s; }
static double tone(const std::vector<float> &x, double hz, double from, double to) { double a = 0, b = 0, w = 0; const size_t i0 = size_t(from * VaultRate), i1 = std::min(x.size() / 2, size_t(to * VaultRate)); for (size_t i = i0; i < i1; ++i) { const double h = .5 - .5 * std::cos(2 * M_PI * double(i - i0) / double(i1 - i0)), t = 2 * M_PI * hz * double(i) / VaultRate; a += h * x[2 * i] * std::cos(t); b += h * x[2 * i] * std::sin(t); w += h; } return 2 * std::hypot(a, b) / w; }
static double rms(const std::vector<float> &x, double from, double to, int side = -1) { double s = 0; size_t n = 0; for (size_t i = size_t(from * VaultRate) * 2; i < std::min(x.size(), size_t(to * VaultRate) * 2); ++i) if (side < 0 || int(i & 1) == side) { s += double(x[i]) * x[i]; ++n; } return std::sqrt(s / double(std::max<size_t>(1, n))); }
static void table() {
  std::set<std::string> ids, names; std::set<int> cc; int covered = 0; check(M.params == Jd990Params && M.params == 459 && std::string(M.name) == "JD-990", "JD-990: " + std::to_string(M.params) + " controls");
  for (int k = 0; k < M.params; ++k) { const auto &q = M.param[k]; check(ids.insert(q.id).second && vaultParamOf(K, q.id) == k, std::string("an id of its own: ") + q.id); if (q.cc >= 0) check(vaultCcFree(q.cc) && cc.insert(q.cc).second, std::string("a CC of its own: ") + q.id); check(q.def >= 0 && q.def <= 1, "a default in its range"); }
  for (int s = 0; s < M.sections; ++s) { check(M.section[s].first == covered, "sections follow each other"); covered += M.section[s].count; } check(covered == M.params, "every control in a section");
  for (int k = 0; k < M.params; ++k) for (int n = jdWhole(k, 0), last = jdWhole(k, 1); n <= last; ++n) check(jdWhole(k, jdFrom(k, n)) == n, std::string("its own numbers, there and back: ") + M.param[k].id);
  for (int r = 0; r < M.recipes; ++r) { check(names.insert(M.recipe[r].name).second, std::string("a recipe twice: ") + M.recipe[r].name); VaultPatch p; vaultRecall(p, K, r); bool on = false; for (int t = 0; t < JdTones; ++t) on |= jdOn(p.v.data(), t); check(!jdWhole(JpGlide, p.v[JpGlide]), std::string("nothing glides: ") + M.recipe[r].name); check(on, "a tone that sounds"); }
  check(M.recipes >= 226, "recipes: " + std::to_string(M.recipes)); for (auto &f : jd990RecipeFaults()) check(false, "a recipe's text: " + f);
  for (int o = 0; o < 24; ++o) { int seen = 0; for (int k = 0; k < 4; ++k) seen |= 1 << jdOrder(o)[k]; check(seen == 15, "an order of four has each once"); } for (int o = 0; o < 6; ++o) { int seen = 0; for (int k = 0; k < 3; ++k) seen |= 1 << jdOrderB(o)[k]; check(seen == 7, "an order of three too"); }
  { VaultPatch p = bare(); uint8_t b[JdPatch]; for (int k = 0; k < M.params; ++k) if (jdByte(k) >= 0) { auto q = p; q.v[size_t(k)] = jdFrom(k, jdWhole(k, p.v[size_t(k)]) == jdWhole(k, 1) ? jdWhole(k, 0) : jdWhole(k, 1)); uint8_t c[JdPatch]; jdPatch(p.v.data(), 120, b); jdPatch(q.v.data(), 120, c); check(std::memcmp(b, c, JdPatch) != 0, std::string("it is in the patch: ") + M.param[k].id); } }
}
static bool there() { if (jd990There()) return true; std::printf("no files: not played\n"); return false; }
static void absent() {   // no files on the card: nothing sounds and nothing breaks
  if (jd990There()) return; auto e = vaultEngine(K); float l[VaultBlock], r[VaultBlock]; for (int k = 0; k < M.params; ++k) e->set(k, .5f, true); e->settle(); e->on(1, 60, 1); e->touch(1, .5f); e->bend(-1, 2); e->wheel(1); check(!e->render(l, r), "silent without its files"); e->off(1, 0); e->quiet(); e->clear();
  std::array<float, JdShape> o; check(!jd990Shape(3, o), "no picture either"); check(!vaultThere(K), "and VAULT knows it");
}
static void sound() {
  if (!there()) return; auto p = bare(); auto say = [](double a) { return ": " + std::to_string(a); }; std::vector<float> x; auto hold = [&](int key = 57, double s = 1.4, double held = 1.2) { x = vaultRenderOffline(p, {{0, held, key, .8f}}, s); }; auto at = [](int key) { return 440 * std::exp2((key - 69) / 12.); };
  for (int key : {45, 57, 69, 81}) { hold(key); double best = 0, where = 0; for (int c = -40; c <= 40; c += 2) { const double q = tone(x, at(key) * std::exp2(c / 1200.), .3, 1.1); if (q > best) { best = q; where = c; } } check(std::fabs(where) <= 14 && best > .01, "in tune, " + std::to_string(key) + say(where)); }
  hold(57); check(tone(x, 220, .3, 1.1) > 5 * tone(x, 247, .3, 1.1), "a note and no other"); check(rms(x, 1.3, 1.4) < .1 * rms(x, .3, 1.1), "off at once" + say(rms(x, 1.3, 1.4) / rms(x, .3, 1.1)));
  put(p, "a.semi", 60); hold(57); check(tone(x, 440, .3, 1.1) > 3 * tone(x, 220, .3, 1.1), "SEMITONES +12"); p = bare();
  hold(57); const double open = rms(x, .3, 1.1), high = tone(x, 220 * 9, .3, 1.1); put(p, "a.cut", 40); put(p, "a.cut.key", 0); hold(57); check(tone(x, 220 * 9, .3, 1.1) < .3 * high, "a low pass shuts the top" + say(tone(x, 220 * 9, .3, 1.1) / high)); p = bare();
  put(p, "a.lvl", 50); hold(57); check(rms(x, .3, 1.1) < .8 * open && rms(x, .3, 1.1) > .02 * open, "LEVEL" + say(rms(x, .3, 1.1) / open)); p = bare();
  put(p, "trim", -24); hold(57); { const double d = 20 * std::log10(rms(x, .3, 1.1) / open); check(std::fabs(d + 12) < .3, "the recipe's own level, in half decibels" + say(d)); } p = bare();
  put(p, "a.pan", 0); hold(57); const double left = rms(x, .3, 1.1, 0) / rms(x, .3, 1.1, 1); put(p, "a.pan", 100); hold(57); const double right = rms(x, .3, 1.1, 0) / rms(x, .3, 1.1, 1); check(left > 4 && right < .25, "PAN: left, right" + say(left) + say(right)); p = bare();
  put(p, "rv", 1); put(p, "rv.s", 60); put(p, "rv.l", 100); hold(57, 2.6, .5); check(rms(x, 1, 1.6) > .001, "REVERB goes on" + say(rms(x, 1, 1.6))); p = bare(); hold(57, 2.6, .5); check(rms(x, 1, 1.6) < .0005, "and not where it is off" + say(rms(x, 1, 1.6)));
  put(p, "a.a.t1", 60); hold(57); check(rms(x, 0, .1) < .7 * rms(x, .9, 1.1), "LEVEL ENVELOPE TIME 1: it rises" + say(rms(x, 0, .1) / rms(x, .9, 1.1))); p = bare();
  put(p, "dl", 1); put(p, "dl.b", 49); hold(57, 5, .3); check(rms(x, 3.5, 5) < .0005, "echoes with no feedback end" + say(rms(x, 3.5, 5))); p = bare();   // (a pedal that is not there must not turn it up)
  { put(p, "fx1", 2); put(p, "fx1.to", 11); put(p, "fx1.by", 100); put(p, "dl", 1); put(p, "dl.b", 55); hold(57, 6, .3); check(rms(x, 4.5, 6) < .0005, "nor through EXPRESSION, at rest" + say(rms(x, 4.5, 6))); p = bare(); }
  // more notes than it has voices: whole, and silent at the end
  { std::vector<VaultPlayed> n; for (int k = 0; k < 90; ++k) n.push_back({k * .04, .6, 36 + (k * 7) % 60, 1}); x = vaultRenderOffline(p, n, 8); bool whole = true; for (float v : x) whole &= std::isfinite(v) && std::fabs(v) < 40; check(whole && rms(x, 7, 8) < .001, "ninety notes" + say(rms(x, 7, 8))); }
}
static void wild() {   // any values at all
  if (!there()) return; struct { uint32_t s = 7; uint32_t next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; } } rng; VaultPatch p; for (int t = 0; t < 24; ++t) { vaultRecall(p, K, int(rng.next() % uint32_t(M.recipes))); for (int k = 0; k < M.params; ++k) { const auto &q = M.param[k]; if (k != JpVolume && rng.next() % 2) p.v[size_t(k)] = q.steps ? vaultAt(q, int(rng.next() % q.steps)) : float(rng.next() % 1001) / 1000; } const auto x = vaultRenderOffline(p, {{0, .8, 40, 1}, {.1, .8, 60, .5f}, {.3, .5, 77, .9f}}, 1.5); bool whole = true; float most = 0; for (float v : x) { whole &= std::isfinite(v); most = std::max(most, std::fabs(v)); } check(whole && most < 24, "any values: whole, " + std::to_string(most)); }
}
static void recipes() {
  if (!there()) return;
  for (int r = From; r < M.recipes; r += Every) {
    VaultState s; vaultBlank(s, K, 1); vaultRecall(s.patch, K, r); if (r % 2) vaultSeqRoll(s, VaAll, uint32_t(r)); else s.seq.on = false; VaultAudio a; a.activate(true); a.submit(s, -1, 0); a.transport(true); std::vector<float> b(512); double sum = 0, peak = 0, late = 0, most = 0; bool whole = true;
    for (int k = 0; k < 900; ++k) { if (k == 700) a.transport(false); a.render(b.data(), 256); double q = 0; for (float v : b) { whole &= std::isfinite(v); q += v * v; peak = std::max(peak, double(std::fabs(v))); } sum += q; most = std::max(most, q); } a.submit(s, -1, 0); for (int k = 0; k < 4200; ++k) { a.render(b.data(), 256); if (k > 4100) for (float v : b) late = std::max(late, double(std::fabs(v))); }
    for (int more = 0; more < 4 && late >= .002; ++more) { late = 0; for (int k = 0; k < 1500; ++k) { a.render(b.data(), 256); if (k > 1400) for (float v : b) late = std::max(late, double(std::fabs(v))); } }   // (a long fall is a fall)
    const std::string n = M.recipe[r].name; check(whole && std::sqrt(most / 512) > .012 && peak < .995, n + ": heard, and whole: " + std::to_string(std::sqrt(most / 512)) + ", " + std::to_string(peak)); check(late < .002, n + ": silent in the end (" + std::to_string(late) + ")");
  }
}
static void spread() {   // new recipes: in some more draws than there are recipes most of them come up, as chance has it
  const uint32_t many = uint32_t(M.recipes) * 10 / 9; VaultPatch p; std::set<int> had; for (uint32_t s = uint32_t(1 + From) * many, n = 0; n < many; ++n, ++s) { vaultDraw(p, K, -1, s); had.insert(p.recipe); bool in = true; for (int k = 0; k < M.params; ++k) in &= p.v[size_t(k)] >= 0 && p.v[size_t(k)] <= 1; check(in, "values in their range"); } check(int(had.size()) > M.recipes * 11 / 20, "all kinds come up: " + std::to_string(had.size()));
}
static void draws() {
  VaultPatch p, q; vaultDraw(p, K, 5, 9); vaultDraw(q, K, 5, 9); check(same(p, q), "a draw is its seed's"); for (uint32_t s = 1; s < 60; ++s) { q = p; vaultVary(q, s); check(q.recipe == p.recipe && !same(p, q), "a variation: the same recipe, not the same sound"); }
  int moved = 0; for (int sec = 0; sec < M.sections; ++sec) { const auto &S = M.section[sec]; for (uint32_t s = 1; s < 8; ++s) { q = p; vaultDrawSection(q, sec, s); for (int k = 0; k < M.params; ++k) if (q.v[size_t(k)] != p.v[size_t(k)]) { check(k >= S.first && k < S.first + S.count, std::string("a section's draw stays in it: ") + S.name + ", " + M.param[k].id); ++moved; } } } check(moved > 100, "sections move: " + std::to_string(moved));
  for (int k = 0; k < jdTone(1, 0); ++k) { q = p; vaultDrawParam(q, k, 33); check(q.v[size_t(k)] != p.v[size_t(k)], std::string("X moves the control: ") + M.param[k].id); }
}
static void fresh() {   // SHIFT + X held: tones of their own, heard, no two alike
  if (!there()) return;
  const int many = 160; int quiet = 0, n = 0; std::vector<VaultPatch> made; double least = 9; auto apart = [&](const VaultPatch &a, const VaultPatch &b) { double d = 0; int m = 0; for (int k = 0; k < M.params; ++k) if (M.param[k].roam > 0) { d += std::fabs(a.v[size_t(k)] - b.v[size_t(k)]); ++m; } return d / m; }; std::string which;
  for (int s = From; s < many; s += Every, ++n) { VaultPatch p; vaultDraw(p, K, -1, uint32_t(s * 7919 + 3)); for (auto &q : made) least = std::min(least, apart(p, q)); check(p.made >= 1000 && vaultRecipeName(p) != vaultRecipeNameOf(K, p.recipe), "a name of its own"); made.push_back(p); const auto x = vaultRenderOffline(p, {{0, 1.6, 48, .9f}, {.4, 1.6, 60, .8f}}, 2); double most = 0; for (double t = 0; t < 1.9; t += .1) most = std::max(most, rms(x, t, t + .1)); if (most < .01) { ++quiet; which += " " + std::to_string(s); } }
  std::printf("new tones: %d of %d quiet%s, %.3f between the two most alike\n", quiet, n, which.c_str(), least); check(quiet <= std::max(1, n / 30), "new tones are heard"); check(least > .004, "no two alike");
}
static void editor() {
  Editor e; e.splash = false; e.entropy = 0x51c1a7u; e.page = Page::Appliances; e.openVault(); for (int k = 0; k < K; ++k) e.action(Action::Right); check(e.page == Page::VaultShelf && e.vault->shelf == K, "the shelf"); e.action(Action::Enter); auto *g = e.vault.get(); check(e.page == Page::VaultPanel && g->patch.machine == K && !g->playing && g->seq.on && g->reverb.level == 0, "ENTER: JD-990, stopped");
  for (int k = 0; k < M.params; ++k) { g->at = k; e.action(Action::Right); check(g->at == (k + 1) % M.params, "RIGHT: the next control"); } const int start = g->at = 0; std::set<int> seen; for (int k = 0; k < M.sections; ++k) { seen.insert(M.param[g->at].section); e.action(Action::NextTrack); } check(int(seen.size()) == M.sections && g->at == start, "F2: section by section, and round");
  for (const char *n : {"a.cut", "b.a.t2", "d.l1.r", "volume", "ph.m", "dl.b"}) { const int k = g->at = id(n); g->patch.v[size_t(k)] = .5f; e.action(Action::Up); check(g->patch.v[size_t(k)] > .5f, std::string("UP: more: ") + n); }
  { const int k = g->at = id("a.cut"); put(g->patch, k, 60); g->turned = 0; e.action(Action::Up); check(jdWhole(k, g->patch.v[size_t(k)]) == 61, "UP: one of its own steps, " + vaultValueText(g->patch, k)); }
  { const int k = g->at = id("a.cut"); e.action(Action::Enter); check(g->at != k && g->at >= 0 && g->at < M.params, std::string("ENTER leads on: ") + M.param[g->at].id); }
  g->at = id("a.cut"); e.action(Action::ColumnSettings); g->heardCc = 74; e.vaultHeard(); check(g->midi.cc[size_t(id("a.cut"))] == 74, "LEARN"); const auto before = g->patch; e.shift = true; e.action(Action::RandomizeColumn); e.shift = false; check(g->patch.recipe != before.recipe && g->patch.machine == K, "SHIFT + X"); e.action(Action::Undo); check(same(g->patch, before), "undone");
  vaultRecall(g->patch, K, 0); g->seq.targets = 6; g->patch.stick.clear(); e.vaultStickClick();   // (a known recipe: some use so few controls that fewer than five are free)
  check(g->patch.stick.size() >= 5, "the stick takes controls: " + std::to_string(g->patch.stick.size())); for (auto &t : g->patch.stick) check(!M.param[t.param].steps && t.param != JpVolume, "none a choice");
  e.shift = true; e.action(Action::Master); e.shift = false; check(e.page == Page::VaultRecipes, "RECIPES"); e.action(Action::Right); e.action(Action::Down); e.action(Action::Enter); check(e.page == Page::VaultPanel && g->patch.machine == K && !g->patch.made, "one taken"); int count = 0; for (auto &f : vaultFamilies(K)) count += int(f.recipe.size()); check(count == M.recipes, "every recipe in the browser once");
  ++g->revision; e.action(Action::Patterns); g->snapSlot = 3; e.action(Action::SavePattern); const auto kept = g->patch; vaultDraw(g->patch, K, -1, 4); e.action(Action::LoadPattern); check(same(g->patch, kept), "a snapshot holds it all");
  e.action(Action::Back); if (e.page != Page::VaultPanel) e.page = Page::VaultPanel; e.action(Action::TrackSettings); for (int t = 0; t < VaultSettingsTabs; ++t) { for (int k = 0; k < 14; ++k) { e.action(Action::Right); e.action(Action::Down); } e.action(Action::NextTrack); } check(e.page == Page::VaultSettings, "SETTINGS: round its tabs"); check(vaultSeqTargets(K) > 12, "MODULATION has controls to move: " + std::to_string(vaultSeqTargets(K)));
  // the panel draws for every control, and the notice never hides what is turned
  e.page = Page::VaultPanel; Canvas c(1024, 768); for (int k = 0; k < M.params; ++k) { g->at = k; float x, y; M.place(k, x, y); check(x > 0 && x < 1024 && y > 46 && y < 768, "a place on the panel"); vaultPanel(c, e, *g); }
}
static void seats() {
  Editor e; e.splash = false; e.entropy = 0x77aa56u; e.page = Page::Appliances; e.openParliament(); auto &p = *e.parliament; check(parliamentAddSeat(e, 0, PkVault, 5) && parliamentAddSeat(e, 1, PkVault, 6), "two seats"); e.parliamentFocus(0); auto &v = *p.vault[0]; const auto cs = v.patch; e.page = Page::VaultSettings; v.settingsTab = 0; v.settingsField = 0; for (int k = 0; k < K; ++k) e.action(Action::Right); check(v.patch.machine == K, "SYNTH: JD-990");
  vaultRecall(v.patch, v.patch.machine, 0);   // (a known recipe: now and then a draw is hardly heard, and the seat is what is tried here)
  VaultRackAudio rack; for (int k = 0; k < 2; ++k) { rack.track(k).activate(true); rack.track(k).submit(*p.vault[size_t(k)], -1, 0); rack.track(k).transport(true); rack.mix(k, 0, 0, 0); } static float lanes[VaultRackTracks][512]; double loud = 0; for (int n = 0; n < 900; ++n) { rack.tracks(lanes, 256); for (float s : lanes[0]) loud = std::max(loud, double(std::fabs(s))); } check(loud > .01 || !jd990There(), "heard in its seat: " + std::to_string(loud)); for (int k = 0; k < K; ++k) e.action(Action::Left); check(v.patch.machine == 0 && same(v.patch, cs), "SYNTH back: the CS-80, as it was left");
}
static void sway() {   // MODULATION, off in every draw; turned up by hand: few targets, each one heard, never what would undo the sound; the performer may go on
  static std::array<VaultSeqLane, VaultSeqLanesMax> l; std::set<int> never = {JpVolume, JpTrim, JpLevel, JpGlide, JpGlideTime, JpSolo, JpPairAB, JpPairCD}; for (int t = 0; t < JdTones; ++t) for (int k : {jdAt(t, JsWave, JwOn), jdAt(t, JsWave, JwCoarse), jdAt(t, JsWave, JwTrack), jdAt(t, JsWave, JwSync), jdAt(t, JsPitch, JiDepth), jdAt(t, JsLevel, JvLevel), jdAt(t, JsLfo1, JlPitch), jdAt(t, JsLfo2, JlPitch), jdAt(t, JsLevelEnv, JeT1), jdAt(t, JsKeys, JkLow), jdAt(t, JsKeys, JkHigh)}) never.insert(k);
  int most = 0, none = 0; double sum = 0, n = 0; VaultState g; vaultBlank(g, K, 5);
  for (int r = 0; r < M.recipes; ++r) {
    vaultDraw(g.patch, K, r, uint32_t(r * 31 + 7)); vaultSeqRoll(g, VaAll, uint32_t(r * 977 + 3)); check(g.seq.modVary == 0, "VARIATION starts at 0"); check(!g.seq.targets, "a new sequence: MODULATION off"); g.seq.targets = uint8_t(1 + r % 10);
    const int k = vaultSeqLanes(g.seq, K, 0, l, g.patch.v.data()); most = std::max(most, k); none += !k; sum += k; ++n; for (int i = 0; i < k; ++i) check(!never.count(l[size_t(i)].param), std::string("never moves ") + (l[size_t(i)].param < M.params ? M.param[l[size_t(i)].param].id : "?") + " in " + vaultRecipeName(g.patch));
    auto q = g.seq; q.targets = 10; q.modVary = 0; const int first = vaultSeqLanes(q, K, 0, l, g.patch.v.data()); std::set<int> a, b; for (int i = 0; i < first; ++i) a.insert(l[size_t(i)].param); const int later = vaultSeqLanes(q, K, 7, l, g.patch.v.data()); for (int i = 0; i < later; ++i) b.insert(l[size_t(i)].param); check(a == b, "VARIATION 0: the same targets");
    q.targets = 40; check(vaultSeqLanes(q, K, 0, l, g.patch.v.data()) == std::min(40, vaultSeqTargets(K)), "as many as the performer wants");
  }
  std::printf("targets: %.1f a recipe, %d at most, none in %d\n", sum / n, most, none); check(most <= 10 && most >= 5 && none == 0, "one to ten");
}
static void session() {   // hours of drawing in little: one engine through sound after sound, and beside it one just switched on with the same
  if (!there()) return;
  auto run = [](VaultAudio &a, double seconds) { static float b[512]; double q = 0; int n = 0; for (int k = 0; k < int(seconds * 44100 / 256); ++k) { a.render(b, 256); for (float x : b) { check(std::isfinite(x) && std::fabs(x) < 4, "a number, and no blast"); q += double(x) * x; ++n; } } return std::sqrt(q / n); };
  const int draws = 24; VaultState g; vaultBlank(g, K, uint32_t(From * 7717 + 1)); VaultAudio a; a.activate(true); a.submit(g, -1, 0); a.transport(true); run(a, .5); int off = 0, row = 0, worst = 0; std::string which;
  for (int i = 0; i < draws; ++i) {
    const auto d = uint32_t(From * 100003 + i * 7919 + 11); vaultDraw(g.patch, K, From % 4 == 3 ? -1 : int(d % uint32_t(M.recipes)), d); vaultSeqRoll(g, VaAll, d); a.submit(g, -1, 0); run(a, 2.5); a.transport(false); run(a, 1.5); a.transport(true);
    const double kept = run(a, 3); VaultAudio f; f.activate(true); f.submit(g, -1, 0); run(f, 1.5); f.transport(true); const double now = run(f, 3);
    if (std::max(kept, now) > .002 && (kept < now * .4 || kept > now * 2.5)) { ++off; worst = std::max(worst, ++row); which += " " + vaultRecipeName(g.patch); } else row = 0;   // (a sweep that never stops may stand elsewhere: now and then one differs)
  }
  std::printf("session %d: %d of %d off%s\n", From, off, draws, which.c_str()); check(off <= 3 && worst < 3, "as good after many sounds as when switched on");
}
static void long_() {   // one engine, an hour of notes in little: thousands on and off, controls moving, then a plain sound beside a fresh engine's
  if (!there()) return;
  auto old = vaultEngine(K), now = vaultEngine(K); VaultPatch p; uint32_t s = 0x9e3779b9u; auto dice = [&] { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }; float l[VaultBlock], r[VaultBlock]; bool whole = true; double most = 0;
  for (int turn = 0; turn < 24; ++turn) { vaultDraw(p, K, turn % 3 ? -1 : int(dice() % uint32_t(M.recipes)), dice()); for (int k = 0; k < M.params; ++k) old->set(k, p.v[size_t(k)], true); for (int b = 0; b < 2500; ++b) { if (dice() % 40 == 0) old->on(int(dice() % 50), float(24 + dice() % 80), float(dice() % 100 + 1) / 100); if (dice() % 40 == 0) old->off(int(dice() % 50), 0); if (dice() % 200 == 0) old->sustain(dice() & 1); if (dice() % 90 == 0) old->bend(-1, float(int(dice() % 25)) - 12); if (dice() % 30 == 0) { const int k = int(dice() % uint32_t(M.params)); old->set(k, float(dice() % 1001) / 1000, false); } if (old->render(l, r)) for (int i = 0; i < VaultBlock; ++i) { whole &= std::isfinite(l[i]) && std::isfinite(r[i]); most = std::max(most, double(std::fabs(l[i]))); } } }
  check(whole && most < 80, "whole after it all: " + std::to_string(most)); old->sustain(false); old->letGo(); int more = 0; while (old->render(l, r) && more < 700000) ++more; check(more < 700000, "every note ends"); old->bend(-1, 0); const auto plain = bare(); for (auto *e : {old.get(), now.get()}) for (int k = 0; k < M.params; ++k) e->set(k, plain.v[size_t(k)], true); old->clear(); now->clear(); old->settle(); now->settle(); double was = 0, all = 0; float a[VaultBlock], b[VaultBlock]; for (auto *e : {old.get(), now.get()}) for (int k = 0; k < 4; ++k) e->on(k, float(48 + 7 * k), .8f);
  for (int k = 0; k < 2000; ++k) { old->render(l, r); now->render(a, b); for (int i = 0; i < VaultBlock; ++i) { was += std::fabs(l[i]); all += std::fabs(a[i]); } } std::printf("after an hour in little: %.3f of the fresh engine's level\n", was / all); check(all > 1 && was > all * .8 && was < all * 1.25, "and as loud as when switched on");
}
static void seance() {   // SEANCE: behind all it had, and drawn only where it can sound
  const int all = seanceEngineChoices(), before = seanceEngineChoicesFirst(); check(all == before + 4 && seanceEngineName(seanceEngineAt(before + 1, 1)) == "JD-990" && seanceEngineName(seanceEngineAt(all - 2, 1)) == "LUNA" && seanceEngineName(seanceEngineAt(all - 1, 1)) == "STEAMPIPE" && seanceEngineName(seanceEngineAt(before, 1)) == "FIZMO", "the last choices"); check(seanceEngineName(seanceEngineAt(before - 3, 1)) == "METALBOX" && seanceEngineName(seanceEngineAt(before - 2, 1)) == "UNIVERSE" && seanceEngineName(seanceEngineAt(before - 1, 1)) == "FIREFLIES", "those before it where they were");
  std::set<std::string> names; for (int k = 0; k < all; ++k) { const auto e = seanceEngineAt(k, 7); check(seanceEngineChoice(e) == k && names.insert(seanceEngineName(e)).second, "there and back: " + seanceEngineName(e)); }
  int with = 0; for (uint32_t s = 1; s <= 1500; ++s) { const auto p = seanceDraw(s * 7919u, -1, -1); int n = 0; for (const auto &e : p.engines) n += seanceEngineName(e) == "JD-990"; check(n <= 1, "once at most"); with += n > 0; }
  std::printf("in %d of 1500 pieces\n", with); check(jd990There() ? with > 30 && with < 300 : with == 0, "now and then, and never without its files");
}
static void cost() { if (!there()) return; double worst = 0; int at = 0; for (int r = From; r < M.recipes; r += Every == 1 ? 16 : Every) { VaultPatch p; vaultRecall(p, K, r); double cpu = 0; std::vector<VaultPlayed> n; for (int k = 0; k < 8; ++k) n.push_back({0, 2, 40 + 5 * k, 1}); vaultRenderOffline(p, n, 2, &cpu); if (cpu > worst) { worst = cpu; at = r; } } std::printf("eight notes: at most %.2f%% of a core (%s)\n", worst * 100, M.recipe[at].name); check(worst < .09, "its cost"); }
// TRACKER's seventeenth instrument: a machine a track, two tracks at once between it and FIZMO
static std::unique_ptr<Project> song(std::initializer_list<int> tracks, uint32_t seed) { auto q = std::make_unique<Project>(blankProject()); q->patches[size_t(Jd990Engine)].seed = seed; for (int t : tracks) { auto &tr = q->tracks[size_t(t)]; tr.instrument = Jd990Engine; for (int r = 0; r < 16; r += 4) { tr.steps[size_t(r)].instrument = Jd990Engine; tr.steps[size_t(r)].note = int8_t(48 + r); tr.steps[size_t(r)].length = 3; } } return q; }
static void slot() {   // what needs no files: its place, its sounds, its sessions
  auto p = blankProject(); check(Instruments >= 17 && trackPatch(p, 3, 16).engine == Jd990Engine && std::string(instrumentName(Jd990Engine)) == "JD-990", "instrument 17"); std::set<int> r; for (uint32_t s = 0; s < 6000; ++s) { const int k = trackerVaultRecipe(K, s); check(k >= 0 && k < M.recipes && k == trackerVaultRecipe(K, s), "a recipe a seed"); r.insert(k); } check(int(r.size()) > 200, "nearly all of them come up: " + std::to_string(r.size()));
  editTrackPatch(p, 4, 16).seed = 77; p.patches[16].seed = 5; p.tracks[4].instrument = 16; p.tracks[4].steps[3].instrument = 16; Project q; std::string why; const auto b = encodeProject(p); check(b[4] >= 39 && decodeProject(q, b, why) && trackPatch(q, 4, 16).seed == 77 && trackPatch(q, 2, 16).seed == 5 && q.tracks[4].steps[3].instrument == 16 && encodeProject(q) == b, "saved whole: " + why);
  auto old = blankProject(); editTrackPatch(old, 7, 15).seed = 99; old.tracks[1].steps[2].instrument = 15; check(decodeProject(q, sixteenSlotBytes(encodeProject(old)), why) && trackPatch(q, 7, 15).seed == 99 && q.tracks[1].steps[2].instrument == 15 && trackPatch(q, 0, 16).engine == Jd990Engine, "a session from before loads: " + why);
  check(decodeProject(q, fifteenSlotBytes(encodeProject(blankProject())), why) && trackPatch(q, 0, 15).engine == FizmoEngine && trackPatch(q, 0, 16).engine == Jd990Engine, "and one from before FIZMO: " + why); check(!decodeProject(q, sixteenSlotBytes(encodeProject(p)), why), "which could not have held a seventeenth");
  Editor e; e.splash = false; e.project = blankProject(); e.page = Page::Pattern; e.column = 1; for (int k = 0; k < 40; ++k) { e.action(Action::ShiftDown); e.action(Action::RandomizeColumn); e.action(Action::ShiftUp); for (const auto &t : e.project.tracks) for (const auto &s : t.steps) check(s.instrument != Jd990Engine, "no draw brings it in"); }
  const auto two = song({1, 6}, 3); check(trackerVaultInUse(*two) == 2 && trackerVaultInUse(*two, 6) == 1, "how many tracks play it"); auto both = song({1}, 3); both->tracks[6].instrument = FizmoEngine; for (auto &x : both->tracks[6].steps) x.instrument = FizmoEngine; check(trackerVaultInUse(*both) == 2, "with FIZMO among them");
}
static void tracker() {   // heard, on its own tracks, bounded, and a new sound taken up while it plays
  if (!there()) return; auto heard = [](Audio &a, const Project &p, int track, double seconds) { Audio &b = a; static float lanes[Tracks][512]; double q = 0; (void)p; for (int n = 0; n < int(seconds * 44100 / 256); ++n) { b.tracks(lanes, 256); for (float v : lanes[track]) { check(std::isfinite(v) && std::fabs(v) < 8, "a number"); q = std::max(q, double(std::fabs(v))); } std::this_thread::sleep_for(std::chrono::microseconds(400)); } return q; };
  auto p = song({1, 6, 9}, 3); Audio a(64); check(a.submit(*p, true), "taken"); for (int k = 0; k < 40 && heard(a, *p, 1, .1) < .01; ++k) std::this_thread::sleep_for(std::chrono::milliseconds(50));
  check(heard(a, *p, 1, 2) > .01, "track 2 plays"); check(heard(a, *p, 6, 2) > .01, "track 7 too"); check(heard(a, *p, 9, 1) < 1e-6, "a third is silent"); editTrackPatch(*p, 1, 15).seed = 1234; a.submit(*p, true); check(heard(a, *p, 1, 3) > .005, "another sound, no silence for long"); a.submit(*p, false); heard(a, *p, 1, 20); check(heard(a, *p, 1, 1) < 1e-3, "stopped: it dies away");
}
int main(int argc, char **argv) {
  const std::string only = argc > 1 ? argv[1] : ""; if (argc > 3) { From = std::atoi(argv[2]); Every = std::max(1, std::atoi(argv[3])); } const std::pair<const char *, void (*)()> part[] = {{"table", table}, {"absent", absent}, {"sound", sound}, {"recipes", recipes}, {"draws", draws}, {"spread", spread}, {"fresh", fresh}, {"wild", wild}, {"sway", sway}, {"editor", editor}, {"seats", seats}, {"session", session}, {"long", long_}, {"slot", slot}, {"tracker", tracker}, {"seance", seance}, {"cost", cost}};
  bool any = false; for (auto &[n, f] : part) if (only.empty() || only == n) { f(); any = true; } if (!any) { std::printf("no such part\n"); return 2; } std::printf("%d failures\n", failures); return failures != 0;
}
