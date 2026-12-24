// SPDX-License-Identifier: GPL-3.0-or-later
// UNIVERSE: every recipe says only what there is, every draw is whole and within its part of the CPU and is heard; the
// cable gestures, undo and redo, snapshots, sessions, the master REVERB, the seats.
#include "../src/core.hpp"
#include "../src/parliament.hpp"
#include "../src/ui.hpp"
#include "../src/universe_dsp.hpp"
#include <cmath>
#include <unistd.h>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <set>
#include <string>
using namespace amalthea;
static int failed = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED %s:%d  %s\n", __FILE__, __LINE__, #x); ++failed; } } while (0)
static bool whole(const UniPatch &p) {
  int outs = 0; std::set<std::array<int, 4>> seen; for (auto &m : p.mod) { if (m.kind < 1 || m.kind >= UniKinds) return false; outs += m.kind == UkOut; for (float v : m.v) if (!(v >= 0 && v <= 1)) return false; }
  for (auto &q : p.cable) { if (q.from < 0 || q.to < 0 || q.from >= int(p.mod.size()) || q.to >= int(p.mod.size()) || q.from == q.to) return false; const auto &a = uniKind(p.mod[size_t(q.from)].kind), &b = uniKind(p.mod[size_t(q.to)].kind); if (q.out < 0 || q.out >= a.outs) return false; if (q.in >= UniKnob ? q.in - UniKnob >= b.params : q.in >= b.ins) return false; if (!seen.insert({q.from, q.out, q.to, q.in}).second) return false; }
  int row = 0; for (auto &m : p.mod) { if (m.row < row) return false; row = m.row; } return outs == 1 && p.mod.size() <= size_t(UniModulesMax) && p.cable.size() <= size_t(UniCablesMax);
}
static bool same(const UniPatch &a, const UniPatch &b) { if (!uniSameShape(a, b)) return false; for (size_t k = 0; k < a.mod.size(); ++k) if (a.mod[k].v != b.mod[k].v) return false; return true; }
static Editor fresh() { Editor e; e.splash = false; e.page = Page::Appliances; e.openUniverse(); return e; }

int main() {
  CHECK(uniRecipes() >= 200); std::set<std::string> names; for (int k = 0; k < uniRecipes(); ++k) { const auto why = uniRecipeCheck(k); if (!why.empty()) std::printf("%s:%s\n", uniRecipeName(k), why.c_str()); CHECK(why.empty()); CHECK(names.insert(uniRecipeName(k)).second); }
  std::set<int> used; for (int k = 0; k < uniRecipes(); ++k) for (uint32_t s = 1; s < 5; ++s) { int r = k; const auto p = uniDraw(r, s * 977 + uint32_t(k), {}); CHECK(whole(p)); CHECK(uniPatchCost(p) <= .5f); for (auto &m : p.mod) used.insert(m.kind); int q = k; const auto h = uniDraw(q, s, uniSeatLimits); CHECK(whole(h) && uniPatchCost(h) <= .27f); CHECK(whole(uniVary(p, s * 31, {}))); }
  for (int k = 1; k < UniKinds; ++k) if (!used.count(k)) std::printf("(never drawn: %s)\n", uniKind(k).name);
  CHECK(used.size() >= size_t(UniKinds - 3));
  for (int k = 0; k < uniRecipes(); k += 9) { int r = k; const auto h = uniRenderOffline(uniDraw(r, uint32_t(k) + 5, {}), 6, nullptr); CHECK(!h.bad); CHECK(h.peak < 1); }
  {   // STOP: the tails ring, then silence
    int r = 3; std::vector<float> x; uniRenderOffline(uniDraw(r, 9, {}), 30, &x, 0, 2, 5.); float end = 0, mid = 0; for (size_t k = x.size() - 44100; k < x.size(); ++k) end = std::max(end, std::fabs(x[k])); for (size_t k = size_t(44100 * 2 * 5.2); k < size_t(44100 * 2 * 6); ++k) mid = std::max(mid, std::fabs(x[k])); CHECK(mid > 1e-3f); CHECK(end < 1e-4f);
  }
  {   // CABLE BY CABLE: cables only, modules only
    int hand = 0, hands = 0;
    auto kinds = [](const UniPatch &p) { std::vector<int> k; for (auto &m : p.mod) k.push_back(m.kind); return k; };
    for (uint32_t s = 1; s < 60; ++s) {
      const UniLimits l = s & 1 ? UniLimits{} : uniSeatLimits; int r = -1; auto p = uniBare(r, s * 7919, l); CHECK(p.mod.size() > 3 && p.cable.empty()); const auto mods = kinds(p); UniCable c;
      for (int k = 0; k < 24; ++k) { const size_t was = p.cable.size(); const bool ok = uniCableAdd(p, s * 100 + uint32_t(k), l, c); CHECK(ok || k > 10); CHECK(kinds(p) == mods); if (!ok) break; CHECK(p.cable.size() == was + 1); CHECK(whole(p)); if (k == 0) { const auto h = uniRenderOffline(p, 3, nullptr); CHECK(h.rms > 1e-4f); } }
      // modules: one more, with no cable; one less, with its own and no other
      for (int k = 0; k < 4; ++k) { const auto was = p; int at = 0; if (!uniAdd(p, k, s * 31 + uint32_t(k), l, at)) break; CHECK(whole(p)); CHECK(p.mod.size() == was.mod.size() + 1 && p.cable.size() == was.cable.size()); for (auto &q : p.cable) CHECK(q.from != at && q.to != at); CHECK(uniPatchCost(p) <= l.cost * 1.02f); const size_t n = p.mod.size(); for (int j = 0; j < 12 && uniCableAdd(p, s * 77 + uint32_t(j), l, c); ++j) CHECK(p.mod.size() == n && whole(p)); bool wired = false; for (auto &q : p.cable) wired |= q.from == at || q.to == at; hand += wired; ++hands; }
      while (p.mod.size() > 3) { int k = int(p.mod.size()) / 2; if (p.mod[size_t(k)].kind == UkOut) --k; size_t own = 0; for (auto &q : p.cable) own += q.from == k || q.to == k; const size_t m = p.mod.size(), q = p.cable.size(); CHECK(uniPull(p, k)); CHECK(p.mod.size() == m - 1 && p.cable.size() == q - own); CHECK(whole(p)); }
      p = uniBare(r, s * 7919, l); for (int k = 0; k < 12; ++k) uniCableAdd(p, s + uint32_t(k), l, c); const auto same = kinds(p);
      while (!p.cable.empty()) { const size_t was = p.cable.size(); CHECK(uniCableRemove(p, uint32_t(was) * 13 + s)); CHECK(p.cable.size() == was - 1); CHECK(kinds(p) == same); CHECK(whole(p)); } CHECK(!uniCableRemove(p, 1));
    }
    std::printf("put in by hand and then patched: %d of %d\n", hand, hands); CHECK(hand > hands * 3 / 4);
  }
  {   // a variation of a rack worked by hand: its modules stay, its cables change in some rounds and not in others
    auto kinds = [](const UniPatch &p) { std::vector<int> k; for (auto &m : p.mod) k.push_back(m.kind); return k; }; int moved = 0, rounds = 0, quiet = 0, heardN = 0;
    for (uint32_t s = 1; s < 80; ++s) {
      const UniLimits l = s & 1 ? UniLimits{} : uniSeatLimits; int r = -1, at = 0; UniCable c; UniPatch p;
      if (s % 3) { p = uniEmpty(r, s * 7919, l); for (uint32_t j = 0; j < 4 + s % 5; ++j) { uniAdd(p, 0, s * 31 + j, l, at); uniCableAdd(p, s * 7 + j, l, c); uniCableAdd(p, s * 9 + j, l, c); } } else { p = uniDraw(r, s * 7919, l); uniCableRemove(p, s); }
      const auto first = p; for (uint32_t j = 0; j < 8; ++j) { const auto v = uniVary(p, s * 131 + j, l); CHECK(whole(v)); CHECK(kinds(v) == kinds(p)); CHECK(v.cable.size() == p.cable.size()); ++rounds; moved += !uniSameShape(v, p); bool knobs = false; for (size_t k = 0; k < p.mod.size(); ++k) knobs |= v.mod[k].v != p.mod[k].v; CHECK(knobs); p = v; }
      if (s % 4 == 0) { const auto a = uniRenderOffline(first, 4, nullptr), b = uniRenderOffline(p, 4, nullptr); CHECK(!b.bad); if (a.rms > 1e-4f) { ++heardN; quiet += b.rms < 1e-4f; } }
    }
    std::printf("variations by hand: cables moved in %d of %d, silent after eight %d of %d\n", moved, rounds, quiet, heardN); CHECK(moved > rounds * 2 / 5 && moved < rounds * 2 / 3); CHECK(quiet <= 1);
    // through the gestures: a drawn patch is drawn again, time after time; one built by hand keeps its modules
    Editor e = fresh(); auto &g = *e.universe; int redrawn = 0, repatched = 0; auto vary = [&] { e.shift2 = true; e.action(Action::RandomizeColumn); e.shift2 = false; };
    for (int k = 0; k < 20; ++k) { if (k % 4 == 0) { e.shift = true; e.action(Action::RandomizeColumn); e.shift = false; } const auto was = kinds(g.patch); vary(); redrawn += kinds(g.patch) != was; } CHECK(redrawn > 14);
    e.shift = true; e.action(Action::TrackSettings); e.shift = false; e.shift2 = true; for (int k = 0; k < 6; ++k) { e.action(Action::Up); e.action(Action::Right); e.action(Action::Right); } e.shift2 = false;
    const auto mine = kinds(g.patch); for (int k = 0; k < 40; ++k) { const auto was = g.patch; vary(); CHECK(kinds(g.patch) == mine); repatched += !uniSameShape(was, g.patch); if (k == 0) { e.action(Action::PrevTrack); CHECK(same(g.patch, was)); e.action(Action::NextTrack); } } CHECK(repatched > 10 && repatched < 32);
    std::printf("by FUNC + X: drawn again %d of 20, repatched by hand %d of 40\n", redrawn, repatched);
    int r = -1; const auto bare = uniBare(r, 77, {}); CHECK(uniVary(bare, 5, {}).cable.empty());
  }
  {   // VARIATION: some knobs of some modules, a little; nothing else, and no voice lost
    int mods = 0, all = 0; float far = 0;
    for (uint32_t s = 1; s < 260; ++s) {
      int r = -1; const auto p = uniDraw(r, s * 7919, s & 1 ? UniLimits{} : uniSeatLimits); const auto v = uniNudge(p, s * 131); CHECK(whole(v)); CHECK(uniSameShape(p, v)); CHECK(uniVoices(v) >= uniVoices(p)); CHECK(v.cable.size() == p.cable.size());
      for (size_t k = 0; k < p.cable.size(); ++k) CHECK(v.cable[k].depth == p.cable[k].depth); int moved = 0;
      for (size_t k = 0; k < p.mod.size(); ++k) { const auto &a = p.mod[k], &b = v.mod[k]; CHECK(a.uid == b.uid && a.kind == b.kind && a.source == b.source); if (a.v == b.v) continue; ++moved; CHECK(a.kind != UkOut); const auto &d = uniKind(a.kind); for (int j = 0; j < d.params; ++j) if (a.v[size_t(j)] != b.v[size_t(j)]) { CHECK(d.p[size_t(j)].unit != UuWords && d.p[size_t(j)].law != UlStep); far = std::max(far, std::abs(a.v[size_t(j)] - b.v[size_t(j)])); } }
      CHECK(moved >= 1 && moved <= int(p.mod.size() + 1) / 2 + 1); mods += moved; all += int(p.mod.size());
    }
    std::printf("VARIATION: %d of %d modules, a knob at most %.2f\n", mods, all, double(far)); CHECK(far < .2f);
    Editor e = fresh(); auto &g = *e.universe; const auto was = g.patch; e.shift2 = true; e.action(Action::LockFxLfos); e.shift2 = false; CHECK(e.notice == "VARIATION"); CHECK(!same(g.patch, was) && uniSameShape(g.patch, was)); e.action(Action::PrevTrack); CHECK(same(g.patch, was)); e.action(Action::LockFxLfos); CHECK(same(g.patch, was));
  }
  {   // a cable never takes away a voice that is heard, nor a variation, nor a module's knobs drawn anew
    int lost = 0, draws = 0;
    for (uint32_t s = 1; s < 150; ++s) {
      const UniLimits l = s & 1 ? UniLimits{} : uniSeatLimits; int r = -1, at = 0; UniCable c; auto p = uniEmpty(r, s * 4001, l);
      for (uint32_t j = 0; j < 16; ++j) { if (j % 2 == 0) uniAdd(p, at, s * 37 + j, l, at); const int was = uniVoices(p); uniCableAdd(p, s * 211 + j, l, c); CHECK(uniVoices(p) >= was); if (j == 0) CHECK(uniVoices(p) == 1); }
      const int was = uniVoices(p); const auto v = uniVary(p, s * 17, l); CHECK(uniVoices(v) >= was); for (int k = 0; k < int(p.mod.size()); ++k) { auto q = p; uniDrawModule(q, k, s + uint32_t(k)); CHECK(whole(q)); if (uniVoices(q) < was) ++lost; ++draws; }
    }
    std::printf("knobs drawn anew: a voice lost in %d of %d\n", lost, draws); CHECK(lost * 50 < draws);
    // a trigger that never comes is no trigger: a coin nobody tosses, then a clock to toss it
    UniPatch p; auto put = [&](int kind) { UniModule m; m.kind = int16_t(kind); for (int j = 0; j < uniKind(kind).params; ++j) m.v[size_t(j)] = uniNorm(uniKind(kind).p[size_t(j)], uniKind(kind).p[size_t(j)].def); p.mod.push_back(m); return int8_t(p.mod.size() - 1); };
    const int8_t op = put(UkOperator), coin = put(UkCoin), clock = put(UkClock), out = put(UkOut); p.cable.push_back({op, 0, out, 0, 1}); CHECK(uniVoices(p) == 1); p.cable.push_back({coin, 0, op, 2, 1}); CHECK(uniVoices(p) == 0); CHECK(uniRenderOffline(p, 6, nullptr).rms < 1e-3f); p.cable.push_back({clock, 0, coin, 0, 1}); CHECK(uniVoices(p) == 1); CHECK(uniRenderOffline(p, 6, nullptr).rms > 1e-3f);
  }
  {   // a patch put together by hand finds its way: what went bare to OUTPUT goes through what comes after it
    auto put = [](UniPatch &p, int kind) { UniModule m; m.kind = int16_t(kind); m.uid = uint32_t(p.mod.size() + 1); for (int j = 0; j < uniKind(kind).params; ++j) m.v[size_t(j)] = uniNorm(uniKind(kind).p[size_t(j)], uniKind(kind).p[size_t(j)].def); p.mod.insert(p.mod.end() - (p.mod.empty() ? 0 : 1), m); for (auto &q : p.cable) { if (q.from >= int(p.mod.size()) - 2) ++q.from; if (q.to >= int(p.mod.size()) - 2) ++q.to; } };
    int direct = 0, tamed = 0, gated = 0; const int racks = 60; UniCable c; std::vector<UniCable> went;
    for (uint32_t s = 1; s <= uint32_t(racks); ++s) {
      int r = int(s * 37 % uint32_t(uniRecipes())); UniPatch p = uniEmpty(r, s * 991, {}); put(p, s % 3 ? UkVco : UkSwarm); CHECK(uniCableAdd(p, s, {}, c, &went)); CHECK(uniVoices(p) == 1 && uniBareness(p) > .9f); direct += p.cable.size() == 1 && went.empty();
      for (int kind : {UkLadder, UkLfo, UkVca, UkFunction, UkClock}) { put(p, kind); for (uint32_t j = 0; j < 2; ++j) { const auto was = p; if (!uniCableAdd(p, s * 71 + uint32_t(kind) * 5 + j, {}, c, &went)) break; CHECK(whole(p) && p.cable.size() == was.cable.size() + 1 && uniVoices(p) >= 1); size_t other = 0; for (size_t k = 0; k < was.cable.size(); ++k) { const auto &a = was.cable[k], &b = p.cable[k]; other += a.from != b.from || a.out != b.out || a.to != b.to || a.in != b.in; } CHECK((other > 0) == !went.empty() && other <= 5); } if (kind == UkLfo) tamed += uniBareness(p) < .1f; }
      bool opens = false; for (auto &q : p.cable) opens |= p.mod[size_t(q.to)].kind == UkVca && q.in == 1; gated += opens && uniBareness(p) < .1f; if (s % 6 == 0) CHECK(uniRenderOffline(p, 5, nullptr).rms > 1e-3f);
    }
    std::printf("by hand: straight to OUTPUT at first %d, shaped after four cables %d, opened and closed in the end %d of %d\n", direct, tamed, gated, racks); CHECK(direct == racks); CHECK(tamed > racks * 3 / 4); CHECK(gated > racks / 3);
    float before = 0, after = 0; int cables = 0, rerouted = 0, n = 0; for (uint32_t s = 1; s < 120; ++s) { const UniLimits l = s & 1 ? UniLimits{} : uniSeatLimits; int r = -1, at = 0; auto p = uniEmpty(r, s * 7001, l); for (uint32_t j = 0; j < 18; ++j) { if (j < 2 || j % 2 == 0) uniAdd(p, at, s * 37 + j, l, at); if (!uniCableAdd(p, s * 211 + j, l, c, &went)) continue; ++cables; rerouted += !went.empty(); if (j == 1) before += uniBareness(p); } after += uniBareness(p); ++n; }
    std::printf("by hand, any recipe: bare %.2f after two cables, %.2f in the end; cables that moved others %d of %d\n", double(before / float(n)), double(after / float(n)), rerouted, cables); CHECK(after / float(n) < .45f); CHECK(rerouted > cables / 8 && rerouted < cables * 3 / 4);
  }
  {   // not every patch stands in a hall
    int deep = 0, draws = 0; for (int k = 0; k < uniRecipes(); ++k) for (uint32_t s = 1; s < 3; ++s) { int r = k; const auto p = uniDraw(r, s * 977 + uint32_t(k), {}); bool hall = false; for (auto &m : p.mod) hall |= m.kind == UkPlate && m.v[6] > .3f && m.v[0] > .6f; deep += hall; ++draws; } std::printf("deep plates: %d of %d draws\n", deep, draws); CHECK(deep * 4 < draws);
  }
  {   // OUTPUT and the speakers: a cable to one of them is heard there and nowhere else; gone, it is heard in LEFT or RIGHT
    UniPatch p; auto put = [&](int kind) { UniModule m; m.kind = int16_t(kind); m.uid = uint32_t(p.mod.size() + 1); for (int j = 0; j < uniKind(kind).params; ++j) m.v[size_t(j)] = uniNorm(uniKind(kind).p[size_t(j)], uniKind(kind).p[size_t(j)].def); p.mod.push_back(m); return int8_t(p.mod.size() - 1); };
    const int8_t vco = put(UkVco), out = put(UkOut); p.evolve = 0;
    auto play = [&](uint16_t present, std::array<double, 8> &r, double &stereo) { SpeakerRoute m{}; m.present = present; speakerPublish(m); UniverseAudio a; UniverseState s; s.patch = p; s.fade = .02f; a.activate(true); a.setKey(0, 0xfff); a.submit(s); a.transport(true, .8f); r.fill(0); stereo = 0; std::vector<float> o(512), ch(256 * SpeakerChannels); bool many = false; for (int b = 0; b < 500; ++b) { many = a.render(o.data(), 256, ch.data()); for (int i = 0; i < 256; ++i) { stereo += double(o[size_t(i) * 2]) * o[size_t(i) * 2]; if (many) for (int c = 0; c < 8; ++c) { const double x = ch[size_t(i) * SpeakerChannels + size_t(c)]; CHECK(std::fabs(x) < 1); r[size_t(c)] += x * x; } } } return many; };
    std::array<double, 8> r; double st; p.cable = {{vco, 0, out, 4, 1}};   // (the third speaker)
    CHECK(play(0x0f, r, st)); CHECK(r[2] > 1 && r[0] < 1e-6 && r[1] < 1e-6 && r[3] < 1e-6); CHECK(st > 1);
    CHECK(play(0x33, r, st)); CHECK(r[4] > 1 && r[0] < 1e-6 && r[2] < 1e-6); CHECK(!play(0x03, r, st)); CHECK(st > 1);
    p.cable = {{vco, 0, out, 0, 1}}; CHECK(play(0x0f, r, st)); CHECK(r[0] > 1 && r[1] > 1 && r[2] > 1 && r[3] > 1);
    { SpeakerRoute m{}; m.present = 3; speakerPublish(m); }
    // the draws and the cables put in by hand use the speakers there are and no others; two: none
    auto placed = [](const UniPatch &p) { int n = 0, most = 0; for (auto &q : p.cable) if (p.mod[size_t(q.to)].kind == UkOut && q.in >= 2 && q.in < UniKnob) { ++n; most = std::max(most, q.in - 1); } return std::pair<int, int>{n, most}; };
    UniLimits four; four.speakers = 4; int drawn = 0, hand = 0; for (uint32_t s = 1; s < 80; ++s) { int k = -1, at = 0; int k2 = -1; const auto a = uniDraw(k, s * 77, {}), b = uniDraw(k2, s * 77, four); CHECK(whole(b)); CHECK(placed(a).first == 0 && placed(b).second <= 4); drawn += placed(b).first; CHECK(uniVoices(b) >= uniVoices(a)); auto v = uniVary(a, s, four); CHECK(whole(v) && placed(v).second <= 4); auto h = uniEmpty(k, s, four); UniCable c; for (uint32_t j = 0; j < 16; ++j) { if (j % 2 == 0) uniAdd(h, at, s * 3 + j, four, at); uniCableAdd(h, s * 5 + j, four, c); } CHECK(placed(h).second <= 4); hand += placed(h).first; }
    std::printf("four speakers: %.1f cables to one of them in a draw, %.1f by hand\n", drawn / 79., hand / 79.); CHECK(drawn > 79 && hand > 40);
    Editor e = fresh(); e.speakerMap.present = 0x0f; Canvas c(1024, 768); AudioStats as; e.shift = true; e.action(Action::RandomizeColumn); e.shift = false; drawUI(c, e, as); e.speakerMap.present = 0xff; drawUI(c, e, as); e.speakerMap.present = 3; drawUI(c, e, as);
  }
  {   // the master REVERB, heard: at 0 the sound is what it was; up, it is on the mix, it rings after STOP, and it stops
    UniPatch p; auto put = [&](int kind) { UniModule m; m.kind = int16_t(kind); m.uid = uint32_t(p.mod.size() + 1); for (int j = 0; j < uniKind(kind).params; ++j) m.v[size_t(j)] = uniNorm(uniKind(kind).p[size_t(j)], uniKind(kind).p[size_t(j)].def); p.mod.push_back(m); return int8_t(p.mod.size() - 1); };
    const int8_t vco = put(UkVco), out = put(UkOut); p.evolve = 0; p.cable = {{vco, 0, out, 0, 1}};
    // two seconds of it, then STOP; from `turn` on, the LEVEL goes to `then`
    auto play = [&](int level, double turn, int then, bool hosted) { UniverseAudio a; a.setHosted(hosted); UniverseState s; s.patch = p; s.fade = .02f; s.reverb.level = level; s.reverb.decay = 80; a.activate(true); a.setKey(0, 0xfff); a.submit(s); a.transport(true, .8f); std::vector<float> o(size_t(5 * 172 * 512)); bool turned = false; for (int b = 0; b < 5 * 172; ++b) { if (b == 2 * 172) a.transport(false, .8f); if (!turned && b >= turn * 172) { s.reverb.level = then; turned = a.submit(s); } a.render(&o[size_t(b) * 512], 256); } return o; };
    auto loud = [](const std::vector<float> &o, double from, double to) { double t = 0; size_t n = 0; for (size_t i = size_t(from * 88064); i < size_t(to * 88064); ++i, ++n) t += double(o[i]) * o[i]; return std::sqrt(t / double(n)); };
    const auto dry = play(0, 9, 0, false), wet = play(60, 9, 0, false), off = play(60, 2.5, 0, false), seat = play(60, 9, 0, true);
    for (const auto *o : {&dry, &wet, &off, &seat}) for (float x : *o) CHECK(std::isfinite(x) && std::fabs(x) < 1);
    CHECK(loud(dry, .5, 1.9) > .01 && dry != wet); CHECK(loud(wet, 2.4, 3) > 10 * (loud(dry, 2.4, 3) + 1e-5)); CHECK(loud(off, 3.5, 5) < 1e-4); CHECK(seat == play(0, 9, 0, true));   // (a seat has none of its own)
  }
  {   // the master REVERB's settings: B, its row; the VERB tab; 0 in a new session and after any draw; undo, snapshots, sessions
    Editor e = fresh(); auto &g = *e.universe; CHECK(g.reverb.level == 0); int f[8]; const int n = uniSettingFields(false, f); int row = -1; for (int k = 0; k < n; ++k) if (f[k] == UsfMaster) row = k; CHECK(row > 0); { const int h = uniSettingFields(true, f); for (int k = 0; k < h; ++k) CHECK(f[k] != UsfMaster); }
    e.action(Action::TrackSettings); CHECK(e.page == Page::UniverseSettings && g.settingsTab == UstSetup); g.settingsField = 0; for (int k = 0; k < row; ++k) e.action(Action::Down); for (int k = 0; k < 3; ++k) e.action(Action::Right); CHECK(g.reverb.level == 3 && e.notice == "REVERB" && e.noticeDetail == "3%"); e.shift = true; e.action(Action::Right); e.shift = false; CHECK(g.reverb.level == 13); e.shift = true; e.action(Action::Left); e.action(Action::Left); e.shift = false; CHECK(g.reverb.level == 0); e.action(Action::Right);
    e.action(Action::NextTrack); CHECK(g.settingsTab == UstReverb); Canvas c(1024, 768); AudioStats st; drawUI(c, e, st); e.action(Action::Down); e.action(Action::Right); CHECK(e.notice == "DECAY" && g.reverb.decay == UniReverb().decay + 1); e.action(Action::NextTrack); CHECK(g.settingsTab == UstSpeakers); drawUI(c, e, st); e.action(Action::NextTrack); CHECK(g.settingsTab == UstSetup); e.action(Action::TrackSettings); CHECK(e.page == Page::UniverseRack);
    g.reverb.level = 42; g.reverb.low = 7; e.shift = true; e.action(Action::RandomizeColumn); e.shift = false; CHECK(g.reverb.level == 42); e.shift2 = true; e.action(Action::RandomizeColumn); e.shift2 = false; CHECK(g.reverb.level == 42 && g.reverb.low == 7);
    e.action(Action::Patterns); e.action(Action::SavePattern); e.action(Action::Back); e.action(Action::TrackSettings); g.settingsField = row; e.action(Action::Right); CHECK(g.reverb.level == 43); e.action(Action::TrackSettings); e.action(Action::PrevTrack); CHECK(g.reverb.level == 42); e.action(Action::NextTrack); CHECK(g.reverb.level == 43); e.action(Action::Patterns); e.action(Action::Enter); CHECK(g.reverb.level == 42); e.action(Action::Back);
    const auto dir = (std::filesystem::temp_directory_path() / (std::to_string(getpid()) + "-amalthea-universe-verb")).string(); std::filesystem::remove_all(dir); std::string why; CHECK(saveUniverse(g, dir, 0, why)); UniverseState o; CHECK(loadUniverse(o, dir, 0, why)); CHECK(o.reverb.level == 42 && o.reverb.low == 7 && o.reverb.decay == g.reverb.decay && o.snap[0] && o.snap[0]->reverb.level == 42);
    { std::ifstream in(universeSessionPath(dir, 0)); std::ofstream old(universeSessionPath(dir, 1)); std::string l; while (std::getline(in, l)) if (l.rfind("reverb ", 0) != 0) old << l << '\n'; } CHECK(loadUniverse(o, dir, 1, why)); CHECK(o.reverb.level == 0 && o.reverb.decay == UniReverb().decay); std::filesystem::remove_all(dir);   // (a session from before it: dry)
    uniBlank(g, 99); CHECK(g.reverb.level == 0);
  }
  {   // the gestures, and thirty steps back and forward on F1 and F2
    Editor e = fresh(); auto &g = *e.universe; CHECK(!g.playing); CHECK(whole(g.patch)); CHECK(e.universeKeysLit()); std::vector<UniPatch> was;
    for (int k = 0; k < 34; ++k) { was.push_back(g.patch); e.shift2 = true; e.action(k % 5 == 4 ? Action::Left : Action::Right); e.shift2 = false; if (same(was.back(), g.patch)) was.pop_back(); CHECK(whole(g.patch)); }
    const auto last = g.patch; const int n = int(was.size()), steps = std::min(30, n); for (int k = 0; k < steps; ++k) { e.action(Action::PrevTrack); CHECK(same(g.patch, was[size_t(n - 1 - k)])); } if (n > 30) { const auto at = g.patch; e.action(Action::PrevTrack); CHECK(same(at, g.patch)); }
    for (int k = 0; k < steps; ++k) e.action(Action::NextTrack); CHECK(same(g.patch, last));
    e.shift = true; e.action(Action::RandomizeColumn); e.shift = false; CHECK(!same(g.patch, last)); e.action(Action::PrevTrack); CHECK(same(g.patch, last));
    e.shift2 = true; e.action(Action::RandomizeColumn); e.shift2 = false; CHECK(whole(g.patch)); e.action(Action::RandomizeColumn); CHECK(whole(g.patch));
    for (int k = 0; k < 60; ++k) { e.shift = true; e.action(k % 3 ? Action::Right : Action::Down); e.shift = false; e.action(Action::Enter); e.action(k & 1 ? Action::Right : Action::Down); e.shift2 = true; e.action(k % 4 ? Action::Up : Action::Down); e.shift2 = false; if (g.confirmRemove) e.action(Action::Enter); CHECK(whole(g.patch)); CHECK(uniPatchCost(g.patch) <= .56f); std::set<uint32_t> ids; for (auto &m : g.patch.mod) CHECK(m.uid && ids.insert(m.uid).second); }
    // snapshots: the whole machine, PLAY too
    e.action(Action::Play); CHECK(g.playing); e.action(Action::Patterns); CHECK(e.page == Page::UniverseSnapshots); e.action(Action::SavePattern); const auto kept = g.patch; e.action(Action::Back); e.action(Action::Play); e.shift = true; e.action(Action::RandomizeColumn); e.shift = false; e.action(Action::Patterns); e.action(Action::Enter); CHECK(same(g.patch, kept)); CHECK(g.playing); e.action(Action::Back);
    // a session there and back
    const auto dir = (std::filesystem::temp_directory_path() / (std::to_string(getpid()) + "-amalthea-universe-test")).string(); std::filesystem::remove_all(dir); std::string why; CHECK(saveUniverse(g, dir, 2, why)); UniverseState o; o.nextUid = 500; CHECK(loadUniverse(o, dir, 2, why)); CHECK(!o.playing); CHECK(o.snap[0] && whole(o.patch)); CHECK(o.patch.mod.size() == g.patch.mod.size() && o.patch.cable.size() == g.patch.cable.size()); for (size_t k = 0; k < o.patch.mod.size() && k < g.patch.mod.size(); ++k) for (size_t j = 0; j < UniParams; ++j) CHECK(std::fabs(o.patch.mod[k].v[j] - g.patch.mod[k].v[j]) < 1e-4f); CHECK(!loadUniverse(o, dir, 3, why)); std::filesystem::remove_all(dir);
    // every page draws; the setting empties the rack
    Canvas c(1024, 768); AudioStats st; for (auto pg : {Page::UniverseRack, Page::UniverseSnapshots, Page::UniverseSessions, Page::UniverseSettings}) { e.page = pg; drawUI(c, e, st); } e.page = Page::UniverseSettings; g.settingsTab = g.settingsField = 0; e.action(Action::Enter); CHECK(g.building && g.patch.cable.empty() && e.page == Page::UniverseRack); drawUI(c, e, st); e.action(Action::PrevTrack); CHECK(!g.patch.cable.empty());
  }
  {   // SHIFT + B: nothing left but OUTPUT; a patch from scratch; undo back to what there was
    Editor e = fresh(); auto &g = *e.universe; Canvas c(1024, 768); AudioStats st;
    for (int k = 0; k < 30; ++k) {
      e.shift = true; e.action(Action::RandomizeColumn); const auto was = g.patch; e.action(Action::TrackSettings); e.shift = false; CHECK(e.page == Page::UniverseRack); CHECK(g.patch.mod.size() == 1 && g.patch.cable.empty() && g.patch.mod[0].kind == UkOut); drawUI(c, e, st);
      e.shift2 = true; e.action(Action::Right); CHECK(g.patch.cable.empty() && g.patch.mod.size() == 1); e.action(Action::Left); e.action(Action::Up); CHECK(g.patch.mod.size() == 2 && g.patch.cable.empty()); e.action(Action::Right); CHECK(g.patch.mod.size() == 2 && g.patch.cable.size() == 1); const auto h = uniRenderOffline(g.patch, 3, nullptr); CHECK(h.rms > 1e-4f);
      for (int j = 0; j < 5; ++j) { e.action(Action::Up); e.action(Action::Right); e.action(Action::Right); } CHECK(g.patch.mod.size() == 7); CHECK(g.patch.cable.size() > 5); CHECK(whole(g.patch)); drawUI(c, e, st); e.shift2 = false;
      for (int j = 0; j < 18 && !same(g.patch, was); ++j) e.action(Action::PrevTrack); CHECK(same(g.patch, was));
    }
  }
  {   // the audio through changes of every sort: always finite, never a jump over the limiter
    Editor e = fresh(); auto &g = *e.universe; UniverseAudio a; a.activate(true); std::vector<float> b(512); g.playing = true; g.fade = .4f; uint64_t sent = ~0ull; float top = 0; bool fine = true;
    for (int k = 0; k < 2400; ++k) { if (k % 150 == 149) { switch (k / 150 % 6) { case 0: e.shift = true; e.action(Action::RandomizeColumn); e.shift = false; break; case 1: case 2: e.shift2 = true; e.action(Action::Right); e.shift2 = false; break; case 3: e.action(Action::Enter); break; case 4: e.action(Action::PrevTrack); break; default: e.shift2 = true; e.action(Action::Left); e.shift2 = false; } } if (g.revision != sent && a.submit(g)) sent = g.revision; a.transport(g.playing, g.level); a.render(b.data(), 256); for (float x : b) { fine &= std::isfinite(x); top = std::max(top, std::fabs(x)); } }
    CHECK(fine); CHECK(top > .02f && top <= .981f);
  }
  {   // the right stick: 5 to 20 knobs no cable goes into, some up and some down, back where they were, and nothing heard is lost
    auto apart = [](const UniPatch &p) { for (size_t k = 0; k < p.stick.size(); ++k) { const auto &t = p.stick[k]; if (t.mod < 0 || t.mod >= int(p.mod.size()) || t.knob < 0 || t.knob >= uniKind(p.mod[size_t(t.mod)].kind).params || p.mod[size_t(t.mod)].kind == UkOut) return false; for (auto &q : p.cable) if (q.to == t.mod && q.in == UniKnob + t.knob) return false; for (size_t j = 0; j < k; ++j) if (p.stick[j].mod == t.mod && p.stick[j].knob == t.knob) return false; } return true; };
    auto at = [](const UniPatch &p, const UniStick &t) { return p.mod[size_t(t.mod)].v[size_t(t.knob)]; }; int least = 99, most = 0, quiet = 0, ends = 0;
    for (int k = 0; k < uniRecipes(); ++k) {
      int r = k; UniPatch p = uniDraw(r, uint32_t(k) * 31 + 7, k & 1 ? UniLimits{} : uniSeatLimits); const auto plain = p; const int n = uniStickDraw(p, uint32_t(k) + 1); CHECK(n == int(p.stick.size()) && n >= UniStickLeast && n <= UniStickMost); CHECK(apart(p)); CHECK(same(p, plain)); least = std::min(least, n); most = std::max(most, n);
      int up = 0; for (auto &t : p.stick) up += t.depth > 0; CHECK(up > 0 && up < n); int rose = 0, fell = 0;
      for (float end : {1.f, -1.f}) { CHECK(uniStickTo(p, end)); CHECK(uniVoices(p) >= uniVoices(plain)); for (auto &t : p.stick) { const float d = at(p, t) - at(plain, t); rose += d > 0; fell += d < 0; } if (k % 5 == 0) { const auto h = uniRenderOffline(p, 8, nullptr), was = uniRenderOffline(plain, 8, nullptr); CHECK(!h.bad && h.peak < 1); ++ends; if (was.rms > .01f && h.rms < .002f) { ++quiet; std::printf("(stick at %.0f, nearly silent: %s)\n", double(end), uniRecipeName(k)); } } } CHECK(rose > 0 && fell > 0);
      uniStickTo(p, 0); for (auto &t : p.stick) CHECK(std::fabs(at(p, t) - at(plain, t)) < 1e-4f);
      // turned by hand meanwhile: on from there
      uniStickTo(p, .5f); { auto &t = p.stick[0]; float &v = p.mod[size_t(t.mod)].v[size_t(t.knob)]; v = .5f; uniStickTo(p, .6f); CHECK(std::fabs(v - (.5f + .1f * t.depth)) < 1e-4f); }
      // what else changes the rack keeps its targets to their modules
      const auto v = uniVary(p, uint32_t(k) + 3, {}); CHECK(apart(v)); CHECK(apart(uniNudge(p, 5))); auto s = p; uniSwap(s, p.stick[0].mod, 9, {}); CHECK(apart(s)); auto gone = p; const int out = p.stick[0].mod; size_t left = 0; for (auto &t : p.stick) left += t.mod != out; uniPull(gone, out); CHECK(gone.stick.size() == left && apart(gone)); int put = 0; auto more = p; if (uniAdd(more, 0, 5, {}, put)) { CHECK(apart(more) && more.stick.size() == p.stick.size()); for (size_t j = 0; j < p.stick.size(); ++j) CHECK(more.mod[size_t(more.stick[j].mod)].uid == p.mod[size_t(p.stick[j].mod)].uid && at(more, more.stick[j]) == at(p, p.stick[j])); }
    }
    std::printf("stick: %d to %d knobs, nearly silent at an end %d of %d\n", least, most, quiet, ends); CHECK(quiet <= ends / 25);
    Editor e = fresh(); auto &g = *e.universe; const auto plain = g.patch; CHECK(!e.universeStickTurn(.2f)); e.universeStickClick(); const size_t n = g.patch.stick.size(); CHECK(n >= 5 && e.notice == "STICK" && e.noticeDetail == std::to_string(n) + " KNOBS"); CHECK(same(g.patch, plain)); CHECK(e.universeStickTurn(.4f) && e.universeStickTurn(9) && g.patch.stickTurn == 1 && !e.universeStickTurn(1)); const auto turned = g.patch; CHECK(!same(turned, plain));
    const auto dir = (std::filesystem::temp_directory_path() / (std::to_string(getpid()) + "-amalthea-universe-stick")).string(); std::filesystem::remove_all(dir); std::string why; CHECK(saveUniverse(g, dir, 0, why)); UniverseState o; CHECK(loadUniverse(o, dir, 0, why)); CHECK(o.patch.stick.size() == n && o.patch.stickTurn == 1); for (size_t k = 0; k < n && k < o.patch.stick.size(); ++k) CHECK(o.patch.stick[k].mod == turned.stick[k].mod && o.patch.stick[k].knob == turned.stick[k].knob && std::fabs(o.patch.stick[k].base - turned.stick[k].base) < 1e-4f);
    uniStickTo(o.patch, 0); for (auto &t : plain.stick) (void)t; for (auto &t : o.patch.stick) CHECK(std::fabs(at(o.patch, t) - at(plain, t)) < 1e-3f); std::filesystem::remove_all(dir);
    e.action(Action::ShiftDown); e.universeStickClick(); e.action(Action::ShiftUp); CHECK(g.patch.stick.empty() && same(g.patch, turned) && !e.universeStickTurn(-.5f)); e.action(Action::PrevTrack); CHECK(g.patch.stick.size() == n && g.patch.stickTurn == 1);
    for (int k = 0; k < 40; ++k) { e.shift2 = true; e.action(k % 3 ? Action::Right : Action::Left); e.shift2 = false; CHECK(apart(g.patch) && g.patch.stick.size() == n); } Canvas c(1024, 768); AudioStats st; e.universeStickBig = true; drawUI(c, e, st); e.page = Page::Appliances; CHECK(!e.universeStickHere());
  }
  {   // PARLIAMENT: two seats of it, never a third
    Editor e; e.splash = false; e.page = Page::Appliances; e.openParliament(); CHECK(parliamentCapacity(PkUniverse) == 2); CHECK(parliamentAddSeat(e, 0, PkUniverse, 11)); CHECK(parliamentAddSeat(e, 1, PkUniverse, 12)); CHECK(!parliamentAddSeat(e, 2, PkUniverse, 13)); for (auto &a : e.parliament->universe) { CHECK(a && whole(a->patch)); CHECK(uniPatchCost(a->patch) <= .27f); }
    e.parliamentFocus(0); CHECK(e.page == Page::UniverseRack && e.inUniverse()); CHECK(!e.universeKeysLit()); const auto was = e.universe->patch; e.shift2 = true; e.action(Action::Right); e.shift2 = false; CHECK(!same(was, e.universe->patch)); e.shift = e.shift2 = true; e.action(Action::PrevTrack); e.shift = e.shift2 = false; CHECK(same(was, e.universe->patch)); e.action(Action::NextTrack); CHECK(e.parliament->focus == 1);
    e.universeStickClick(); CHECK(e.universe->patch.stick.size() >= 5 && e.universe == e.parliament->universe[1] && e.parliament->universe[0]->patch.stick.empty()); CHECK(e.universeStickTurn(.5f)); e.shift = e.shift2 = true; e.action(Action::PrevTrack); e.shift = e.shift2 = false; CHECK(e.parliament->universe[1]->patch.stick.empty());   // (the stick in a seat, and undone there)
    Canvas c(1024, 768); AudioStats st; drawUI(c, e, st); parliamentEmptySeat(e, 0); CHECK(parliamentAddSeat(e, 3, PkUniverse, 14));
  }
  std::printf(failed ? "%d FAILED\n" : "universe: all passed\n", failed); return failed != 0;
}
