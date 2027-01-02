// SPDX-License-Identifier: GPL-3.0-or-later
// VAULT's STEAMPIPE: its table and recipes, pitch and what tunes it again after a draw, what each part of the pipe does, hands and oscillators, every recipe
// heard and ended, draws, any values at all, MODULATION, the panel by hand, PARLIAMENT, TRACKER's twenty-first instrument, SEANCE. Parts by name;
// "recipes FROM EVERY", "session SEED 1". The sound alone, without Amalthea: tools/steam_render.cpp.
#include "core.hpp"
#include "legacy_project.hpp"
#include "parliament.hpp"
#include "seance.hpp"
#include "seance_voice.hpp"
#include "granola.hpp"
#include "granola_vault.hpp"
#include "tracker_vault.hpp"
#include "vault.hpp"
#include "vault_dsp.hpp"
#include "vault_steam.hpp"
#include "vault_ui.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <memory>
#include <set>
#include <thread>
using namespace amalthea;
static int failures = 0, From = 0, Every = 1;
static void check(bool b, const std::string &m) { if (!b) { std::printf("FAIL %s\n", m.c_str()); ++failures; } }
static const VaultMachine &M = vaultSteam(); constexpr int K = VmSteam;
static bool same(const VaultPatch &a, const VaultPatch &b) { for (int k = 0; k < M.params; ++k) if (a.v[size_t(k)] != b.v[size_t(k)]) return false; return a.machine == b.machine; }
static std::string say(double v) { return " (" + std::to_string(v) + ")"; }
static double key(int n) { return 440 * std::exp2((n - 69) / 12.); }
static double cents(double a, double b) { return 1200 * std::log2(a / b); }
static double peak(const std::vector<float> &x, double a, double b) { double p = 0; for (size_t i = size_t(a * 44100); i < size_t(b * 44100) && i < x.size(); ++i) p = std::max(p, double(std::fabs(x[i]))); return p; }
static double power(const std::vector<float> &x, double a, double b) { double p = 0; size_t n = 0; for (size_t i = size_t(a * 44100); i < size_t(b * 44100) && i < x.size(); ++i, ++n) p += double(x[i]) * x[i]; return std::sqrt(p / double(std::max<size_t>(1, n))); }
static double tone(const std::vector<float> &x, double hz, double a, double b) { double c = 0, s = 0, w = 0; const size_t f = size_t(a * 44100), n = size_t((b - a) * 44100); for (size_t i = 0; i < n && f + i < x.size(); ++i) { const double h = .5 - .5 * std::cos(6.283185307 * double(i) / double(n)), t = 6.283185307 * hz * double(i) / 44100; c += h * x[f + i] * std::cos(t); s += h * x[f + i] * std::sin(t); w += h; } return 2 * std::hypot(c, s) / w; }
static double around(const std::vector<float> &x, double hz, double a, double b) { double best = 0, at = 0; for (double f = hz * .97; f <= hz * 1.03; f += hz * .0004) { const double t = tone(x, f, a, b); if (t > best) { best = t; at = f; } } return at; }
// a plain pipe: held, in tune, no filter to speak of, no velocity, one voice
struct Rig {
  std::unique_ptr<VaultEngine> e = vaultSteamEngine(); std::vector<float> v; VaultState::View view; std::vector<float> right;
  Rig() { for (int k = 0; k < M.params; ++k) v.push_back(M.param[k].def); to(ScAttack, .1f).to(ScSustain, 1).to(ScRelease, .2f).to(ScVelocity, 0).to(StDrift, 0).to(StSpread, 0).to(ScNoise, .1f).to(ScHigh, 30 / 127.f); steamTune(v.data()); }
  Rig &to(int k, float x) { v[size_t(k)] = x; return *this; } Rig &place(int k, int n) { return to(k, vaultAt(M.param[k], n)); }
  void ready() { for (size_t k = 0; k < v.size(); ++k) e->set(int(k), v[k], true); e->clear(); e->settle(); }
  std::vector<float> more(int note, double on, double all) { e->on(note, float(note), .8f); std::vector<float> x; right.clear(); float l[VaultBlock], r[VaultBlock]; bool off = false; while (double(x.size()) < all * 44100) { if (!off && double(x.size()) >= on * 44100) { e->off(note, 0); off = true; } if (!e->render(l, r)) { std::fill(l, l + VaultBlock, 0.f); std::fill(r, r + VaultBlock, 0.f); } x.insert(x.end(), l, l + VaultBlock); right.insert(right.end(), r, r + VaultBlock); } e->view(view); return x; }
  std::vector<float> run(int note, double on, double all) { ready(); return more(note, on, all); }
};
static bool whole(const std::vector<float> &x) { for (float v : x) if (!std::isfinite(v) || std::fabs(v) > 12) return false; return true; }
static void table() {
  check(M.params == SteamParams && M.params <= VaultParamsMax && std::string(M.name) == "STEAMPIPE" && vaultMachines() > K && vaultMachineOf("STEAMPIPE") == K, "the sixteenth on the shelf: " + std::to_string(M.params)); std::set<std::string> ids, names, looks; std::set<int> cc;
  for (int k = 0; k < M.params; ++k) { const auto &q = M.param[k]; check(ids.insert(q.id).second, std::string("an id once: ") + q.id); if (q.cc >= 0) check(cc.insert(q.cc).second && vaultCcFree(q.cc) && q.cc != 1, std::string("a controller of its own: ") + q.id); check(q.def >= 0 && q.def <= 1 && q.section < M.sections && k >= M.section[q.section].first && k < M.section[q.section].first + M.section[q.section].count, std::string("in its section: ") + q.id); }
  int next = 0; for (int s = 0; s < M.sections; ++s) { check(M.section[s].first == next, "sections follow one another"); next += M.section[s].count; } check(next == M.params, "and hold everything");
  for (auto &[k, id] : {std::pair{int(ScAttack), 0}, {int(ScLowTuned), 33}, {int(StGainFrom), 34}, {int(StLfo), 38}, {int(StVoices), 78}, {int(StVolume), 81}}) check(k == id, "places a session may rely on"); check(std::string(M.param[StVolume].id) == "volume", "VOLUME by its name");
  check(M.recipes == 138 && M.recipes == steamRecipes() && vaultFamilies(K).size() == 15, "recipes in families: " + std::to_string(M.recipes) + ", " + std::to_string(vaultFamilies(K).size()));
  for (int r = 0; r < M.recipes; ++r) { VaultPatch p; vaultRecall(p, K, r); const std::string n = M.recipe[r].name; check(names.insert(n).second, "a name once: " + n); std::string look; for (int k = 0; k < M.params; ++k) if (k != StVolume) look += std::to_string(int(p.v[size_t(k)] * 500)) + ","; check(looks.insert(look).second, "a sound once: " + n); for (int k = 0; k < M.params; ++k) check(p.v[size_t(k)] == 0 || (p.v[size_t(k)] >= 1e-30f && p.v[size_t(k)] <= 1), n + ": a number a session can hold, " + M.param[k].id); check(M.fine(p.v.data()), n + ": no slow slide"); }
  for (auto &f : steamRecipeFaults()) check(false, "recipe: " + f);
  VaultPatch p; vaultRecall(p, K, 0); for (int k = 0; k < M.params; ++k) for (float x : {0.f, .3f, .5f, .77f, 1.f}) { p.v[size_t(k)] = x; const auto t = vaultValueText(p, k); check(!t.empty() && t.size() < 20, std::string("a value to read: ") + M.param[k].id + ", " + t); }
}
static void pitch() {
  for (int n : {36, 48, 60, 72, 84}) { const auto x = Rig().run(n, 1.6, 1.6); const double c = cents(around(x, key(n), .5, 1.5), key(n)); check(whole(x) && std::fabs(c) < 12, "in tune: " + std::to_string(n) + say(c)); }
  { Rig r; r.ready(); r.e->bend(-1, 2); const auto x = r.more(60, 1.4, 1.4); check(std::fabs(cents(around(x, key(62), .5, 1.3), key(62))) < 12, "bent two semitones"); }
}
static void tuned() {   // draws put it in tune again, and where the player had put it
  int off = 0, n = 0; for (uint32_t s = 1; s <= 40; ++s) { VaultPatch p; vaultDraw(p, K, -1, s); if (p.v[ScSustain] < .3f || p.v[ScNoise] > .6f) continue; auto v = p.v; if (!steamTune(v.data())) continue; ++n; const float was = 72 * p.v[ScTune] + 1.2f * p.v[ScFine], is = 72 * v[ScTune] + 1.2f * v[ScFine]; off += std::fabs(was - is) > .1f; } std::printf("%d of %d held draws off by 10 cents\n", off, n); check(n > 8 && off * 8 <= n, "a draw is in tune");
  Rig r; auto up = r.v; up[ScTune] += 7 / 72.f; auto v = up; v[ScPush] = std::min(1.f, v[ScPush] * 1.15f); check(steamTune(v.data(), up.data()), "tuned again"); Rig q; q.v = v; const auto x = q.run(60, 1.6, 1.6); check(std::fabs(cents(around(x, key(67), .5, 1.5), key(67))) < 15, "a fifth up stays a fifth up");
}
static void sound() {
  { const auto x = Rig().run(60, .6, 6); check(power(x, .3, .6) > .01 && peak(x, 5.5, 6) < 1e-3, "over after the key is" + say(power(x, .3, .6)) + say(peak(x, 5.5, 6))); }
  { const auto x = Rig().to(ScRing, .2f).run(60, .5, 2), y = Rig().to(ScRing, .75f).to(ScDamp, .75f).run(60, .5, 2); check(power(y, 1, 1.5) > 2 * power(x, 1, 1.5), "RING and TAIL: it rings on" + say(power(x, 1, 1.5)) + say(power(y, 1, 1.5))); }
  { const auto x = Rig().run(60, 1.2, 1.2), y = Rig().place(ScTurned, 1).run(60, 1.2, 1.2); double a = 0; for (size_t i = 20000; i < 50000; ++i) a += std::fabs(x[i] - y[i]); check(whole(y) && a > 1, "END: another sound"); }
  for (int k : {ScNoise, ScCutoff, ScResonance, ScEnvelope, ScGain, ScPush, ScSoft, ScSymmetry, ScOvertones, ScHigh, ScLow}) { const float was = Rig().v[size_t(k)]; Rig q; q.to(k, was > .5f ? was - .35f : was + .35f); const auto x = Rig().run(48, .8, .8), y = q.run(48, .8, .8); double a = 0, b = 0; for (size_t i = 0; i < x.size(); ++i) { a += std::fabs(x[i] - y[i]); b += std::fabs(x[i]); } check(whole(y) && a > .02 * b, std::string("heard: ") + M.param[k].id + say(a / b)); }
  { auto e = vaultSteamEngine(); float l[VaultBlock], r[VaultBlock]; Rig a; for (size_t k = 0; k < a.v.size(); ++k) e->set(int(k), a.v[k], true); e->clear(); check(!e->render(l, r), "silent until a key"); for (int k = 0; k < 40; ++k) e->on(k, float(30 + k), 1); bool good = true; for (int k = 0; k < 400; ++k) { e->render(l, r); for (float f : l) good &= std::isfinite(f); } e->letGo(); int more = 0; while (e->render(l, r) && more < 60000) ++more; check(good && more < 60000, "forty keys, then none"); e->on(1, 60, 1); e->render(l, r); e->quiet(); check(!e->render(l, r), "quiet at once"); }
}
static void hands() {   // oscillators, wheel, pressure, modes
  for (int to = 1; to < M.param[stLfo(0, SlTo)].steps; ++to) { Rig q; q.place(stLfo(0, SlTo), to).to(stLfo(0, SlAmount), .5f).to(stLfo(0, SlSpeed), .6f); const auto x = q.run(48, .8, .8); check(whole(x) && peak(x, 0, .8) > 1e-3, std::string("LFO to ") + M.param[stLfo(0, SlTo)].words[to]); }
  { Rig q; q.place(stLfo(0, SlTo), 1).to(stLfo(0, SlAmount), 0).to(stLfo(0, SlBy), 1).to(stLfo(0, SlSpeed), .6f).place(stLfo(0, SlFrom), 0); q.ready(); const auto x = q.more(48, .8, .8); q.ready(); q.e->wheel(1); const auto y = q.more(48, .8, .8); double a = 0; for (size_t i = 0; i < x.size(); ++i) a += std::fabs(x[i] - y[i]); check(a > 1, "BY HAND: the wheel brings an oscillator in"); }
  { Rig q; q.to(ScLowBy, 0).place(StLowFrom, 0).to(ScLow, .8f); q.ready(); const auto x = q.more(48, .8, .8); q.ready(); q.e->wheel(1); const auto y = q.more(48, .8, .8); check(tone(y, key(48) * 8, .3, .7) < .7 * tone(x, key(48) * 8, .3, .7), "HIGH CUT by hand"); }
  for (int m = 0; m < M.param[StVoices].steps; ++m) { Rig q; q.place(StVoices, m).to(StSpread, 1); q.ready(); q.e->on(1, 48, .8f); q.more(60, .5, .6); int on = 0; for (int k = 0; k < SteamVoices; ++k) on += q.view.note[size_t(k)] >= 0; check(m == SvPoly ? on == 2 : m == SvMono ? on == 1 : on == 8, std::string("VOICES ") + M.param[StVoices].words[m] + ": " + std::to_string(on)); }
}
static void recipes() {
  for (int r = From; r < M.recipes; r += Every) {
    VaultState s; vaultBlank(s, K, 1); vaultRecall(s.patch, K, r); if (r % 2) vaultSeqRoll(s, VaAll, uint32_t(r)); else s.seq.on = false; VaultAudio a; a.activate(true); a.submit(s, -1, 0); a.transport(true); std::vector<float> b(512); double sum = 0, peak = 0, late = 0, most = 0; bool whole = true;
    for (int k = 0; k < 2300; ++k) { if (k == 2000) a.transport(false); a.render(b.data(), 256); double q = 0; for (float v : b) { whole &= std::isfinite(v); q += v * v; peak = std::max(peak, double(std::fabs(v))); } sum += q; most = std::max(most, q); } a.submit(s, -1, 0); for (int k = 0; k < 4200; ++k) { a.render(b.data(), 256); if (k > 4100) for (float v : b) late = std::max(late, double(std::fabs(v))); }
    for (int more = 0; more < 4 && late >= .002; ++more) { late = 0; for (int k = 0; k < 1500; ++k) { a.render(b.data(), 256); if (k > 1400) for (float v : b) late = std::max(late, double(std::fabs(v))); } }   // (a long fall is a fall)
    const std::string n = M.recipe[r].name; check(whole && std::sqrt(most / 512) > .02 && peak < .995, n + ": heard, and whole: " + std::to_string(std::sqrt(most / 512)) + ", " + std::to_string(peak)); check(late < .002, n + ": silent in the end (" + std::to_string(late) + ")");
  }
}
static void draws() {
  VaultPatch p, q; vaultDraw(p, K, 5, 9); vaultDraw(q, K, 5, 9); check(same(p, q), "a draw is its seed's"); for (uint32_t s = 1; s < 40; ++s) { q = p; vaultVary(q, s); check(q.recipe == p.recipe && !same(p, q) && M.fine(q.v.data()), "a variation: the same recipe, not the same sound"); vaultDraw(q, K, -1, s); check(M.fine(q.v.data()), "a new tone: no slide in it"); }
  const std::set<int> tuning{ScTune, ScFine, ScHigh, ScGainBy, ScPitchBy, ScHighBy, ScLowBy}; int moved = 0; for (int sec = 0; sec < M.sections; ++sec) for (uint32_t s = 1; s < 8; ++s) { q = p; vaultDrawSection(q, sec, s); check(q.v[StVolume] == p.v[StVolume], "VOLUME stays"); for (int k = 0; k < M.params; ++k) if (q.v[size_t(k)] != p.v[size_t(k)]) { check(M.param[k].section == sec || tuning.count(k), std::string("a section's draw stays in it, but for what tunes the pipe: ") + M.section[sec].name + ", " + M.param[k].id); ++moved; } } check(moved > 60, "sections move: " + std::to_string(moved));
  for (int k = 0; k < M.params; ++k) if (M.param[k].roam > 0) { q = p; vaultDrawParam(q, k, 33); check(!same(p, q), std::string("X moves the control: ") + M.param[k].id); }
}
static void wild() {   // any values at all
  struct { uint32_t s = 7; uint32_t next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; } } rng; VaultPatch p; for (int t = 0; t < 60; ++t) { vaultRecall(p, K, int(rng.next() % uint32_t(M.recipes))); for (int k = 0; k < M.params; ++k) { const auto &q = M.param[k]; if (k == StVolume || rng.next() % 2) continue; p.v[size_t(k)] = q.steps ? vaultAt(q, int(rng.next() % q.steps)) : float(rng.next() % 1001) / 1000; vaultMoved(p, k); } const auto x = vaultRenderOffline(p, {{0, .8, 40, 1}, {.1, .8, 60, .5f}, {.3, .5, 77, .9f}}, 1.5); bool whole = true; float most = 0; for (float v : x) { whole &= std::isfinite(v); most = std::max(most, std::fabs(v)); } check(whole && most < 12, "any values: whole, " + std::to_string(most)); }
}
static void sway() {   // MODULATION, off in every draw; turned up by hand: few targets, each one heard, never what would undo the sound; the performer may go on
  static std::array<VaultSeqLane, VaultSeqLanesMax> l; std::set<int> never{StVolume, ScVelocity, ScTune, ScFine, ScPitchBy}; for (int k = 0; k < M.params; ++k) if (M.param[k].steps) never.insert(k);
  int most = 0, none = 0; double sum = 0, n = 0; VaultState g; vaultBlank(g, K, 5);
  for (int r = 0; r < M.recipes; ++r) {
    vaultDraw(g.patch, K, r, uint32_t(r * 31 + 7)); vaultSeqRoll(g, VaAll, uint32_t(r * 977 + 3)); check(g.seq.modVary == 0, "VARIATION starts at 0"); check(!g.seq.targets, "a new sequence: MODULATION off"); g.seq.targets = uint8_t(1 + r % 10);
    const int k = vaultSeqLanes(g.seq, K, 0, l, g.patch.v.data()); most = std::max(most, k); none += !k; sum += k; ++n; for (int i = 0; i < k; ++i) { const int q = l[size_t(i)].param; check(!never.count(q), std::string("never moves ") + (q < M.params ? M.param[q].id : "?") + " in " + vaultRecipeName(g.patch)); }
    auto q = g.seq; q.targets = 10; q.modVary = 0; const int first = vaultSeqLanes(q, K, 0, l, g.patch.v.data()); std::set<int> a, b; for (int i = 0; i < first; ++i) a.insert(l[size_t(i)].param); const int later = vaultSeqLanes(q, K, 7, l, g.patch.v.data()); for (int i = 0; i < later; ++i) b.insert(l[size_t(i)].param); check(a == b, "VARIATION 0: the same targets");
    q.targets = 40; check(vaultSeqLanes(q, K, 0, l, g.patch.v.data()) == std::min(40, vaultSeqTargets(K)), "as many as the performer wants");
  }
  std::printf("targets: %.1f a recipe, %d at most, none in %d\n", sum / n, most, none); check(most <= 10 && most >= 6 && none == 0, "one to ten");
}
static void editor() {
  Editor e; e.splash = false; e.entropy = 0x51c1a7u; e.page = Page::Appliances; e.openVault(); for (int k = 0; k < K; ++k) e.action(Action::Right); check(e.page == Page::VaultShelf && e.vault->shelf == K, "the shelf"); e.action(Action::Enter); auto *g = e.vault.get(); check(e.page == Page::VaultPanel && g->patch.machine == K && !g->playing && g->reverb.level == 0, "ENTER: STEAMPIPE, stopped"); vaultRecall(g->patch, K, 3);
  std::set<int> got{0}, edge{0}; while (!edge.empty()) { std::set<int> next; for (int k : edge) for (int way = 0; way < 6; ++way) { g->at = k; if (way == 5) e.action(Action::NextTrack); else if (way == 4) { if (M.param[k].steps) continue; e.action(Action::Enter); } else { e.shift2 = way > 1; e.action(way == 0 ? Action::Left : way == 1 ? Action::Right : way == 2 ? Action::Up : Action::Down); e.shift2 = false; } check(g->at >= 0 && g->at < M.params, "a control"); if (got.insert(g->at).second) next.insert(g->at); } edge = next; } check(int(got.size()) == M.params, "every control can be reached: " + std::to_string(got.size()));
  vaultRecall(g->patch, K, 3); ++g->revision; g->at = ScPush; g->patch.v[ScPush] = .5f; const auto before = g->patch; e.action(Action::Up); check(g->patch.v[size_t(g->at)] > before.v[size_t(g->at)], "UP: more push"); e.action(Action::Undo); check(same(g->patch, before), "undone");
  g->at = ScCutoff; const auto was = g->patch; e.shift = true; e.action(Action::RandomizeColumn); e.shift = false; check(g->patch.machine == K && !same(g->patch, was), "SHIFT + X"); e.action(Action::Undo); check(same(g->patch, was), "undone");
  for (int n = 0; n < 6; ++n) { g->patch.stick.clear(); e.vaultStickClick(); check(g->patch.stick.size() >= 3, "the stick takes controls: " + std::to_string(g->patch.stick.size())); for (auto &t : g->patch.stick) check(!M.param[t.param].steps && t.param != StVolume, "no choice, no level"); }
  ++g->revision; e.action(Action::Patterns); g->snapSlot = 3; e.action(Action::SavePattern); const auto now = g->patch; vaultDraw(g->patch, K, -1, 4); e.action(Action::LoadPattern); check(same(g->patch, now), "a snapshot holds it all");
  e.page = Page::VaultPanel; Canvas c(1024, 768); for (int k = 0; k < M.params; ++k) { g->at = k; float x, y; M.place(k, x, y); y -= float(SteamPage * steamPage(k)); check(x > 0 && x < 1024 && y > 46 && y < 722, std::string("a place on the page: ") + M.param[k].id); vaultPanel(c, e, *g); }
  { VaultAudio a; a.activate(true); a.submit(*g, -1, 0); a.transport(true); static float b[512]; const auto still = c.pixels; for (int k = 0; k < 200; ++k) a.render(b, 256); a.report(*g); g->at = ScPush; vaultPanel(c, e, *g); const auto one = c.pixels; for (int k = 0; k < 60; ++k) a.render(b, 256); a.report(*g); vaultPanel(c, e, *g); check(one != c.pixels && still != one, "what is in the pipe on the page is what sounds, and it moves"); }
  for (int r = 0; r < M.recipes; ++r) { vaultRecall(g->patch, K, r); g->at = (r * 7) % M.params; vaultPanel(c, e, *g); vaultThumb(c, g->patch, 40, 100, 138, 58); }
}
static void seats() {
  Editor e; e.splash = false; e.entropy = 0x77aa56u; e.page = Page::Appliances; e.openParliament(); auto &p = *e.parliament; check(parliamentAddSeat(e, 0, PkVault, 5) && parliamentAddSeat(e, 1, PkVault, 6), "two seats"); e.parliamentFocus(0); auto &v = *p.vault[0]; const auto cs = v.patch; e.page = Page::VaultSettings; v.settingsTab = 0; v.settingsField = 0; for (int k = 0; k < K; ++k) e.action(Action::Right); check(v.patch.machine == K, "SYNTH: STEAMPIPE");
  vaultRecall(v.patch, v.patch.machine, 0);   // (a known recipe: now and then a draw is hardly heard, and the seat is what is tried here)
  VaultRackAudio rack; for (int k = 0; k < 2; ++k) { rack.track(k).activate(true); rack.track(k).submit(*p.vault[size_t(k)], -1, 0); rack.track(k).transport(true); rack.mix(k, 0, 0, 0); } static float lanes[VaultRackTracks][512]; double loud = 0; for (int n = 0; n < 900; ++n) { rack.tracks(lanes, 256); for (float s : lanes[0]) loud = std::max(loud, double(std::fabs(s))); } check(loud > .01, "heard in its seat: " + std::to_string(loud)); for (int k = 0; k < K; ++k) e.action(Action::Left); check(v.patch.machine == 0 && same(v.patch, cs), "SYNTH back: the CS-80, as it was left");
}
static void session() {   // hours of drawing in little: one engine through sound after sound, and beside it one just switched on with the same
  auto run = [](VaultAudio &a, double seconds) { static float b[512]; double q = 0; int n = 0; for (int k = 0; k < int(seconds * 44100 / 256); ++k) { a.render(b, 256); for (float x : b) { check(std::isfinite(x) && std::fabs(x) < 4, "a number, and no blast"); q += double(x) * x; ++n; } } return std::sqrt(q / n); };
  const int draws = 24; VaultState g; vaultBlank(g, K, uint32_t(From * 7717 + 1)); VaultAudio a; a.activate(true); a.submit(g, -1, 0); a.transport(true); run(a, .5); int off = 0, row = 0, worst = 0; std::string which;
  for (int i = 0; i < draws; ++i) {
    const auto d = uint32_t(From * 100003 + i * 7919 + 11); vaultDraw(g.patch, K, From % 4 == 3 ? -1 : int(d % uint32_t(M.recipes)), d); vaultSeqRoll(g, VaAll, d); a.submit(g, -1, 0); run(a, 2.5); a.transport(false); run(a, 1.5); a.transport(true);
    const double kept = run(a, 3); VaultAudio f; f.activate(true); f.submit(g, -1, 0); run(f, 1.5); f.transport(true); const double now = run(f, 3);
    if (std::max(kept, now) > .002 && (kept < now * .4 || kept > now * 2.5)) { ++off; worst = std::max(worst, ++row); which += " " + vaultRecipeName(g.patch); } else row = 0;   // (chance is what it plays: now and then one differs)
  }
  std::printf("session %d: %d of %d off%s\n", From, off, draws, which.c_str()); check(off <= 4 && worst < 3, "as good after many sounds as when switched on");
}
static void long_() {   // one engine, an hour of notes in little: thousands on and off, controls moving, then a plain sound beside a fresh engine's
  auto old = vaultEngine(K), now = vaultEngine(K); VaultPatch p; uint32_t s = 0x9e3779b9u; auto dice = [&] { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }; float l[VaultBlock], r[VaultBlock]; bool whole = true; double most = 0;
  for (int turn = 0; turn < 24; ++turn) { vaultDraw(p, K, turn % 3 ? -1 : int(dice() % uint32_t(M.recipes)), dice()); for (int k = 0; k < M.params; ++k) old->set(k, p.v[size_t(k)], true); for (int b = 0; b < 2500; ++b) { if (dice() % 40 == 0) old->on(int(dice() % 50), float(24 + dice() % 80), float(dice() % 100 + 1) / 100); if (dice() % 40 == 0) old->off(int(dice() % 50), 0); if (dice() % 200 == 0) old->sustain(dice() & 1); if (dice() % 90 == 0) old->bend(-1, float(int(dice() % 25)) - 12); if (dice() % 30 == 0) { const int k = int(dice() % uint32_t(M.params)); old->set(k, float(dice() % 1001) / 1000, false); } if (old->render(l, r)) for (int i = 0; i < VaultBlock; ++i) { whole &= std::isfinite(l[i]) && std::isfinite(r[i]); most = std::max(most, double(std::fabs(l[i]))); } } }
  check(whole && most < 80, "whole after it all: " + std::to_string(most)); old->sustain(false); old->letGo(); int more = 0; while (old->render(l, r) && more < 700000) ++more; check(more < 700000, "every note ends"); old->bend(-1, 0); VaultPatch plain; vaultRecall(plain, K, 1); for (auto *e : {old.get(), now.get()}) for (int k = 0; k < M.params; ++k) e->set(k, plain.v[size_t(k)], true); old->clear(); now->clear(); old->settle(); now->settle(); double was = 0, all = 0; float a[VaultBlock], b[VaultBlock]; for (auto *e : {old.get(), now.get()}) for (int k = 0; k < 4; ++k) e->on(k, float(48 + 7 * k), .8f);
  for (int k = 0; k < 2000; ++k) { old->render(l, r); now->render(a, b); for (int i = 0; i < VaultBlock; ++i) { was += std::fabs(l[i]); all += std::fabs(a[i]); } } std::printf("after an hour in little: %.3f of the fresh engine's level\n", was / all); check(all > 1 && was > all * .8 && was < all * 1.25, "and as loud as when switched on");
}
static std::unique_ptr<Project> song(std::initializer_list<int> tracks, uint32_t seed) { auto q = std::make_unique<Project>(blankProject()); q->patches[size_t(SteamEngine)].seed = seed; for (int t : tracks) { auto &tr = q->tracks[size_t(t)]; tr.instrument = SteamEngine; for (int r = 0; r < 16; r += 4) { tr.steps[size_t(r)].instrument = SteamEngine; tr.steps[size_t(r)].note = int8_t(48 + r); tr.steps[size_t(r)].length = 3; } } return q; }
static void slot() {   // TRACKER's twenty-first: its place, its sounds, its sessions
  auto p = blankProject(); check(Instruments >= 21 && trackPatch(p, 3, 20).engine == SteamEngine && std::string(instrumentName(SteamEngine)) == "STEAMPIPE", "instrument 21"); std::set<int> r; for (uint32_t s = 0; s < 6000; ++s) { const int k = trackerVaultRecipe(K, s); check(k >= 0 && k < M.recipes && k == trackerVaultRecipe(K, s), "a recipe a seed"); r.insert(k); } check(int(r.size()) > 130, "nearly all of them come up: " + std::to_string(r.size()));
  editTrackPatch(p, 4, 20).seed = 77; p.patches[20].seed = 5; p.tracks[4].instrument = 20; p.tracks[4].steps[3].instrument = 20; Project q; std::string why; const auto b = encodeProject(p); check(b[4] >= 43 && decodeProject(q, b, why) && trackPatch(q, 4, 20).seed == 77 && trackPatch(q, 2, 20).seed == 5 && q.tracks[4].steps[3].instrument == 20 && encodeProject(q) == b, "saved whole: " + why);
  auto old = blankProject(); editTrackPatch(old, 7, 19).seed = 99; old.patches[16].seed = 97; old.tracks[1].steps[2].instrument = 19; check(decodeProject(q, twentySlotBytes(encodeProject(old)), why) && trackPatch(q, 7, 19).seed == 99 && trackPatch(q, 0, 16).seed == 97 && q.tracks[1].steps[2].instrument == 19 && trackPatch(q, 0, 20).engine == SteamEngine && encodeProject(q) == encodeProject(old), "a session of build 295 loads as it was: " + why);
  for (const auto &x : {nineteenSlotBytes(encodeProject(blankProject())), eighteenSlotBytes(encodeProject(blankProject())), seventeenSlotBytes(encodeProject(blankProject())), sixteenSlotBytes(encodeProject(blankProject())), fifteenSlotBytes(encodeProject(blankProject()))}) check(decodeProject(q, x, why) && trackPatch(q, 0, 20).engine == SteamEngine, "and older ones: " + why); check(!decodeProject(q, twentySlotBytes(encodeProject(p)), why), "which could not have held a twenty-first");
  Editor e; e.splash = false; e.project = blankProject(); e.page = Page::Pattern; e.column = 1; for (int k = 0; k < 40; ++k) { e.action(Action::ShiftDown); e.action(Action::RandomizeColumn); e.action(Action::ShiftUp); for (const auto &t : e.project.tracks) for (const auto &s : t.steps) check(s.instrument != SteamEngine, "no draw brings it in"); }
  const auto two = song({1, 6}, 3); check(trackerVaultInUse(*two) == 2 && trackerVaultInUse(*two, 6) == 1, "how many tracks play it");
}
static void seance() {   // an engine of a piece, by what keeps no time; its notes as the listening tool heard them
  const auto me = seanceEngineAt(seanceEngineChoices() - 1, 5); check(me.engine == seanceSteam() && seanceEngineName(me) == "STEAMPIPE" && granolaEngineMachine(me.engine) == K, "the last choice"); for (int k = 0; k < seanceEngineChoices(); ++k) check(seanceEngineChoice(seanceEngineAt(k, 7)) == k, "each choice is itself");
  const auto &still = steamStillRecipes(); std::printf("%d recipes keep no time\n", int(still.size())); check(int(still.size()) > M.recipes / 2, "most recipes keep no time"); for (uint32_t s = 1; s <= 60; ++s) { const auto v = seance_make::voiceMade(me, -1, s * 7919); check(v.synth && v.synth->tone && v.synth->tone->machine == K && steamStill(v.synth->tone->v.data()), "a tone that keeps no time"); }
  check(seance_make::playsNotes(me), "it plays notes"); for (int kind : {int(seance_make::VkLong), int(seance_make::VkStruck), int(seance_make::VkLow), int(seance_make::VkPitched)}) { check(seance_make::hasKind(me, kind), "some of each kind"); for (uint32_t s = 1; s <= 12; ++s) { const auto v = seance_make::voiceOf(seanceEngineAt(seanceEngineChoices() - 1, s), kind); check(v.synth && (v.kinds & kind) && steamStill(v.synth->tone->v.data()), "a voice of that kind, keeping no time"); } }
  int came = 0, pieces = 0; for (uint32_t s = 1; s <= 900; ++s) { const auto p = seanceDraw(s); if (p.engines.empty()) continue; ++pieces; for (const auto &e : p.engines) came += e.kind == KkSynth && e.engine == seanceSteam(); for (const auto &e : p.voices) check(seance_make::playsNotes(e), "a voice that has been listened to"); } std::printf("in %d of %d pieces\n", came, pieces); check(came > pieces / 60 && came < pieces / 3, "now and then");
}
static void tracker() {   // heard, on its own tracks, bounded, and a new sound taken up while it plays
  auto heard = [](Audio &a, const Project &p, int track, double seconds) { Audio &b = a; static float lanes[Tracks][512]; double q = 0; (void)p; for (int n = 0; n < int(seconds * 44100 / 256); ++n) { b.tracks(lanes, 256); for (float v : lanes[track]) { check(std::isfinite(v) && std::fabs(v) < 8, "a number"); q = std::max(q, double(std::fabs(v))); } std::this_thread::sleep_for(std::chrono::microseconds(400)); } return q; };
  auto p = song({1, 6, 9}, 3); Audio a(64); check(a.submit(*p, true) && a.settled(60000), "taken, and its machines made"); for (int k = 0; k < 40 && heard(a, *p, 1, .1) < .01; ++k) std::this_thread::sleep_for(std::chrono::milliseconds(50));
  check(heard(a, *p, 1, 2) > .01, "track 2 plays"); check(heard(a, *p, 6, 2) > .01, "track 7 too"); check(heard(a, *p, 9, 1) < 1e-6, "a third is silent"); editTrackPatch(*p, 1, 20).seed = 1234; a.submit(*p, true); check(heard(a, *p, 1, 3) > .005, "another sound, no silence for long"); a.submit(*p, false); heard(a, *p, 1, 20); check(heard(a, *p, 1, 1) < 1e-3, "stopped: it dies away");
}
static void cost() { double worst = 0; int at = 0; for (int r = From; r < M.recipes; r += Every == 1 ? 16 : Every) { VaultPatch p; vaultRecall(p, K, r); double cpu = 0; std::vector<VaultPlayed> n; for (int k = 0; k < 8; ++k) n.push_back({0, 2, 40 + 5 * k, 1}); vaultRenderOffline(p, n, 2, &cpu); if (cpu > worst) { worst = cpu; at = r; } } std::printf("eight notes: at most %.2f%% of a core (%s)\n", worst * 100, M.recipe[at].name); check(worst < .08, "its cost"); }
int main(int argc, char **argv) {
  const std::string only = argc > 1 ? argv[1] : ""; if (argc > 3) { From = std::atoi(argv[2]); Every = std::max(1, std::atoi(argv[3])); } const std::pair<const char *, void (*)()> part[] = {{"table", table}, {"pitch", pitch}, {"tuned", tuned}, {"sound", sound}, {"hands", hands}, {"recipes", recipes}, {"draws", draws}, {"wild", wild}, {"sway", sway}, {"editor", editor}, {"seats", seats}, {"session", session}, {"long", long_}, {"slot", slot}, {"tracker", tracker}, {"seance", seance}, {"cost", cost}};
  bool any = false; for (auto &[n, f] : part) if (only.empty() || only == n) { f(); any = true; } if (!any) { std::printf("no such part\n"); return 2; } std::printf("%d failures\n", failures); return failures != 0;
}
