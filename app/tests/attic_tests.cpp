// SPDX-License-Identifier: GPL-3.0-or-later
// ATTIC: the appliance around the engine. A blank state draws a patch; snapshots keep and recall the whole machine;
// sessions round-trip; undo puts a drawn processor back; the audio plays (2 and 8 channels), morphs and crossfades
// without crashing; every page draws.
#include <thread>
#include <chrono>
#include "attic.hpp"
#include "attic_dsp.hpp"
#include "attic_internal.hpp"
#include "attic_recipes.hpp"
#include "core.hpp"
#include "ui.hpp"
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <string>
#include <unistd.h>
#include <vector>
using namespace amalthea;

static void check(bool b, const std::string &m) { if (!b) { fprintf(stderr, "FAIL: %s\n", m.c_str()); exit(1); } }

static bool samePatch(const AtticPatch &a, const AtticPatch &b) {
  if (!atticSameShape(a, b)) return false;
  for (size_t k = 0; k < a.chain.size(); ++k) if (a.chain[k].v != b.chain[k].v || a.chain[k].bypass != b.chain[k].bypass) return false;
  for (size_t k = 0; k < a.mods.size(); ++k) if (a.mods[k].v != b.mods[k].v || a.mods[k].id != b.mods[k].id) return false;
  for (size_t k = 0; k < a.wires.size(); ++k) if (a.wires[k].scale != b.wires[k].scale) return false;
  return a.inputGain == b.inputGain && a.outputGain == b.outputGain;
}
static void undo(Editor &e) { e.action(Action::ShiftDown); e.action(Action::Shift2Down); e.action(Action::PrevTrack); e.action(Action::Shift2Up); e.action(Action::ShiftUp); }

int main() {
#ifndef AMALTHEA_SPACE
  // ---- SPACE is retired (docs/SPACE.md): never offered, and a saved patch holding it passes its sound untouched
  {
    check(!atticSpaceAvailable(), "SPACE retired: not offered, even with SpaceFields' data here");
    AtticPatch p, none; auto q = atticDefaultProcessor(AkSpace); p.chain.push_back(q);
    AtticEngine e, ref; e.prepare(44100, 2); e.setPatch(p); ref.prepare(44100, 2); ref.setPatch(none);
    std::vector<float> L(256), R(256), L2(256), R2(256); bool same = true;
    for (int b = 0; b < 40; ++b) {
      for (int i = 0; i < 256; ++i) { L[i] = L2[i] = std::sin(0.01f * float(b * 256 + i)) * 0.5f; R[i] = R2[i] = -L[i]; }
      float *io[2] = {L.data(), R.data()}, *io2[2] = {L2.data(), R2.data()};
      e.process(io, 256); ref.process(io2, 256);
      for (int i = 0; i < 256; ++i) same = same && L[i] == L2[i] && R[i] == R2[i];
    }
    check(same, "a retired SPACE passes its sound");
  }
#endif
  // ---- home: the tenth appliance, below the first page; the installer's id and its "no"
  {
    Editor e;
    check(e.homeList().size() == HomeAppliances && e.homeList().back() == 9, "ATTIC: the tenth appliance");
    check(parseAppliances("tracker\nattic\n") == ((1u << 0) | (1u << 8) | (1u << 9)), "the installer's id");
    check(parseAppliances("tracker\ngranola\n") == ((1u << 0) | (1u << 5) | (1u << 8) | (1u << 9)), "a file from before ATTIC: it shows");
    check(parseAppliances("tracker\n!attic\n!parliament\n") == (1u << 0), "declined: hidden");
  }
  // ---- a blank state draws a patch; entered again, blank again
  {
    Editor e;e.entropy = 0x5eedu;e.page = Page::Appliances;e.applianceItem = 9;e.action(Action::Enter);
    check(e.atticMode && e.attic && e.page == Page::AtticChain, "ENTER opens ATTIC");
    check(!e.attic->patch.chain.empty() && !e.attic->playing, "a blank ATTIC has a patch, nothing playing");
    for (const auto &p : e.attic->patch.chain) check(p.kind >= 0 && p.kind < AtticKinds, "its processors are kinds");
    const auto born = e.attic->born;
    e.action(Action::Play);check(e.attic->playing, "PLAY starts");
    e.leaveAppliance();check(!e.attic && !e.atticMode, "leaving forgets it");
    e.page = Page::Appliances;e.applianceItem = 9;e.action(Action::Enter);
    check(e.attic && e.attic->born != born && !e.attic->playing && !e.attic->patch.chain.empty(), "entered again: a new blank ATTIC");
  }
  // ---- the gestures: X held, SHIFT + X held, FUNC + X held; snapshots store and recall the whole machine
  {
    Editor e;e.entropy = 0x1234u;e.openAttic();
    auto &g = *e.attic;
    const AtticPatch first = g.patch;
    e.action(Action::ShiftDown);e.action(Action::RandomizeColumn);e.action(Action::ShiftUp);
    check(!samePatch(first, g.patch), "SHIFT + X held: a new patch");
    e.action(Action::Patterns);check(e.page == Page::AtticSnapshots, "bottom-middle: SNAPSHOTS");
    g.snapSlot = 3;g.playing = true;e.action(Action::SavePattern);
    check(g.snap[3] && samePatch(g.snap[3]->patch, g.patch) && g.snap[3]->playing, "hold: the whole machine kept (PLAY too)");
    const AtticPatch kept = g.patch;const int keptRecipe = g.recipe;
    e.action(Action::Patterns);
    e.action(Action::Shift2Down);e.action(Action::RandomizeColumn);e.action(Action::Shift2Up);   // FUNC + X held
    e.action(Action::RandomizeColumn);                                                       // X held
    check(!samePatch(kept, g.patch), "X held: the processor drawn anew");
    g.playing = false;
    const uint32_t morphs = g.morphSerial;const bool shapeSame = atticSameShape(kept, g.patch);
    e.action(Action::Patterns);g.snapSlot = 3;e.action(Action::LoadPattern);
    check(samePatch(kept, g.patch) && g.recipe == keptRecipe && g.playing && g.activeSnap == 3, "tap: recalled, PLAY with it");
    check((g.morphSerial != morphs) == shapeSame, "the same shape morphs; another crossfades");
    g.snapSlot = 5;e.action(Action::LoadPattern);check(e.notice == "EMPTY SNAPSHOT", "an empty slot says so");
  }
  // ---- FUNC + X on MODULATORS: the modulators only; SHIFT + B held: another kind in the same role
  {
    Editor e;e.entropy = 0x5151u;e.openAttic();
    auto &g = *e.attic;
    for (int t = 0; t < 20 && g.patch.mods.empty(); ++t) { e.action(Action::ShiftDown);e.action(Action::RandomizeColumn);e.action(Action::ShiftUp); }
    check(!g.patch.mods.empty(), "a patch with modulators");
    e.action(Action::ColumnSettings);check(e.page == Page::AtticMods, "MODULATORS");
    const AtticPatch before = g.patch;
    bool moved = false;
    for (int t = 0; t < 6 && !moved; ++t) {
      e.action(Action::Shift2Down);e.action(Action::RandomizeColumn);e.action(Action::Shift2Up);
      bool procsSame = g.patch.chain.size() == before.chain.size();
      for (size_t k = 0; procsSame && k < before.chain.size(); ++k) procsSame = g.patch.chain[k].v == before.chain[k].v && g.patch.chain[k].kind == before.chain[k].kind;
      check(procsSame, "FUNC + X on MODULATORS: the processors untouched");
      for (size_t k = 0; k < g.patch.mods.size(); ++k) moved |= g.patch.mods[k].v != before.mods[k].v;
    }
    check(moved, "FUNC + X on MODULATORS: the modulators moved");
    e.action(Action::ColumnSettings);check(e.page == Page::AtticChain, "CHAIN");
    // SHIFT + B held: the kind picker on the module's kind; another kind chosen replaces it
    g.selected = 0;g.row = -1;
    e.action(Action::LockParams);check(g.picking && !g.pickAdd && g.pickItem == g.patch.chain[0].kind, "SHIFT + B held: the picker on its kind");
    const int to = (g.pickItem + 1) % AtticKinds;
    for (int z = 0; z < 50 && g.pickItem != to; ++z) e.action(Action::Right);check(g.pickItem == to, "picker reaches the kind");
    e.action(Action::Enter);check(!g.picking && g.patch.chain[0].kind == to, "replaced by the kind chosen");
    check(atticCost(g.patch, 8) <= g.budget.cost * 1.001f, "within the CPU");
  }
  // ---- SHIFT + F1 / F2: the selected module moved along the chain, its wires with it
  {
    Editor e;e.entropy = 0x3131u;e.openAttic();
    auto &g = *e.attic;
    for (int t = 0; t < 30 && g.patch.chain.size() < 3; ++t) { e.action(Action::ShiftDown);e.action(Action::RandomizeColumn);e.action(Action::ShiftUp); }
    check(g.patch.chain.size() >= 3, "a chain of three or more");
    g.selected = 0;g.row = -1;
    const AtticProcessor first = g.patch.chain[0];
    int wiresInto = 0;for (const auto &w : g.patch.wires) wiresInto += !w.toMod && w.target == 0;
    e.action(Action::ShiftDown);e.action(Action::NextTrack);e.action(Action::ShiftUp);
    check(g.selected == 1 && g.patch.chain[1].kind == first.kind && g.patch.chain[1].v == first.v, "SHIFT + F2: moved one place right, selected with it");
    int wiresNow = 0;for (const auto &w : g.patch.wires) wiresNow += !w.toMod && w.target == 1;
    check(wiresNow == wiresInto, "its wires followed it");
    e.action(Action::ShiftDown);e.action(Action::PrevTrack);e.action(Action::PrevTrack);e.action(Action::ShiftUp);
    check(g.selected == 0 && g.patch.chain[0].v == first.v && e.notice == "FIRST", "SHIFT + F1: back, and no further than the first");
    e.action(Action::NextTrack);check(g.selected == 1, "F2 alone still selects");
    undo(e);check(g.patch.chain[1].v == first.v, "undo: back one move");
  }
  // ---- X held on a modulator: its values and its threads drawn anew (between one and every node of a module)
  {
    Editor e;e.entropy = 0x6161u;e.openAttic();
    auto &g = *e.attic;
    for (int t = 0; t < 20 && g.patch.mods.empty(); ++t) { e.action(Action::ShiftDown);e.action(Action::RandomizeColumn);e.action(Action::ShiftUp); }
    e.action(Action::ColumnSettings);g.modSelected = 0;
    auto threadsOf = [&] { std::vector<std::pair<int, int>> t;for (const auto &w : g.patch.wires) if (w.source == 0 && !w.toMod) t.push_back({w.target, w.slot});return t; };
    const auto before = threadsOf();
    bool moved = false;
    for (int t = 0; t < 6 && !moved; ++t) {
      e.action(Action::RandomizeColumn);
      const auto now = threadsOf();
      check(!now.empty(), "X held: at least one thread");
      int target = now[0].first;for (const auto &x : now) check(x.first == target, "its threads into one module");
      moved = now != before;
    }
    check(moved, "X held on a modulator: its threads drawn anew");
  }
  // ---- SHIFT + X held: a whole new patch, its chain never the one it replaces (also after building one by hand)
  {
    Editor e;e.entropy = 0x8181u;e.openAttic();
    auto &g = *e.attic;
    g.selected = 0;g.row = -1;
    if (int(g.patch.chain.size()) < AtticManualMax) { e.action(Action::Shift2Down);e.action(Action::Up);e.action(Action::Shift2Up);for (int z = 0; z < 50 && g.pickItem != AkPitch; ++z) e.action(Action::Right);check(g.pickItem == AkPitch, "picker reaches PITCH");e.action(Action::Enter); }
    std::vector<int> built;for (const auto &q : g.patch.chain) built.push_back(q.kind);
    int differ = 0;
    e.atticAsyncDraws = true;   // (as the app draws: on the worker thread)
    for (int t = 0; t < 6; ++t) {
      e.action(Action::ShiftDown);e.action(Action::RandomizeColumn);e.action(Action::ShiftUp);
      for (int w = 0; w < 400 && !e.atticPoll(); ++w) std::this_thread::sleep_for(std::chrono::milliseconds(25));
      std::vector<int> now;for (const auto &q : g.patch.chain) now.push_back(q.kind);
      differ += now != built;
      built = now;
    }
    check(differ == 6, "every new patch: new modules");
  }
  // ---- B on CHAIN: the module's LEVEL (sources) or MIX (effects)
  for (int k = 0; k < AtticKinds; ++k) {   // (every kind, whatever a draw holds)
    const char *word = ""; const int pi = atticModuleSetting(k, &word);
    const bool level = k == AkGen || k == AkPlay || k == AkGain || k == AkClone || k == AkPhase || k == AkSpace;
    check(pi >= 0 && std::string(word) == (level ? "LEVEL" : "MIX"), std::string(atticKindName(k)) + ": its one setting");
  }
  {
    Editor e;e.entropy = 0x7171u;e.openAttic();
    auto &g = *e.attic;
    for (int k = 0; k < int(g.patch.chain.size()); ++k) {
      g.selected = k;g.row = -1;
      auto &q = g.patch.chain[size_t(k)];
      const char *word = "";const int pi = atticModuleSetting(q.kind, &word);
      check(pi >= 0, "every kind has its one setting");
      check(std::string(word) == ((q.kind == AkGen || q.kind == AkPlay || q.kind == AkGain || q.kind == AkClone || q.kind == AkPhase || q.kind == AkSpace) ? "LEVEL" : "MIX"), "LEVEL for sources, GAIN, CLONE and PHASE; MIX for effects");
      e.action(Action::TrackSettings);check(g.moduleOpen, "B: the panel");
      const float v0 = q.v[size_t(atticSlot(atticKind(q.kind), pi))];
      e.action(Action::Left);e.action(Action::Left);
      check(q.v[size_t(atticSlot(atticKind(q.kind), pi))] != v0 || v0 <= atticKind(q.kind).params[pi].min, "LEFT turns it down");
      e.action(Action::TrackSettings);check(!g.moduleOpen, "B again: closed");
    }
  }
  // ---- FUNC + UP adds a module (the picker), FUNC + DOWN removes one after a question, FUNC + RIGHT / LEFT add and
  //      remove units; CLEAR (the one tile after the chain) empties it; MODULATORS keep their - + tiles
  {
    Editor e;e.entropy = 0x7a7au;e.openAttic();
    auto &g = *e.attic;
    auto func = [&](Action a) { e.action(Action::Shift2Down);e.action(a);e.action(Action::Shift2Up); };
    e.action(Action::Mixer);check(e.page == Page::AtticSettings, "SETTINGS");
    { int f[8];check(atticSettingFields(false, f) == 3 && f[2] == AsfRouting, "SETTINGS: MORPH, OUTPUT and ROUTING, no MODE"); }
    e.action(Action::Mixer);check(e.page == Page::AtticChain, "the chain");
    while (int(g.patch.chain.size()) > 2) { g.selected = int(g.patch.chain.size()) - 1;g.row = -1;func(Action::Down);check(g.confirmRemove, "FUNC + DOWN: the question");e.action(Action::Enter); }
    check(g.patch.chain.size() == 2 && !g.confirmRemove, "FUNC + DOWN, ENTER: removed down to two");
    for (const auto &w : g.patch.wires) check(w.toMod || w.target < 2, "no wire into a removed module");
    g.selected = 1;g.row = 0;func(Action::Down);e.action(Action::Cancel);
    check(g.patch.chain.size() == 2 && !g.confirmRemove, "the question answered no: kept");
    g.row = -1;g.selected = 1;e.action(Action::Right);check(g.selected == 2, "RIGHT: CLEAR right after the chain");
    g.selected = 1;func(Action::Up);check(g.picking && g.pickAdd, "FUNC + UP: the kind picker");
    while (g.pickItem != AkTime) e.action(Action::Right);
    e.action(Action::Enter);
    check(!g.picking && g.patch.chain.size() == 3 && g.patch.chain[2].kind == AkTime && g.selected == 2, "TIME added at the end");
    // FUNC + RIGHT / LEFT: a unit more, a unit less (on the tile and on the field)
    { const int u0 = atticUnitsUsed(g.patch.chain[2]);
      g.row = -1;func(Action::Right);check(atticUnitsUsed(g.patch.chain[2]) == u0 + 1, "FUNC + RIGHT: a unit added");
      g.row = 0;func(Action::Left);check(atticUnitsUsed(g.patch.chain[2]) == u0, "FUNC + LEFT on the field: a unit removed");
      for (int z = 0; z < 40; ++z) func(Action::Left);
      check(atticUnitsUsed(g.patch.chain[2]) == 1 && e.noticeDetail == "LAST ONE", "never below one unit"); }
    // SHIFT + B held: the picker for the selected one
    g.selected = 2;e.action(Action::LockParams);check(g.picking && !g.pickAdd && g.pickItem == AkTime, "SHIFT + B held: the picker on its kind");
    for (int z = 0; z < 50 && g.pickItem != AkComb; ++z) e.action(Action::Right);check(g.pickItem == AkComb, "picker reaches COMB");
    e.action(Action::Enter);check(g.patch.chain[2].kind == AkComb, "replaced by the kind chosen");
    while (int(g.patch.chain.size()) < AtticManualMax) { g.selected = 0;g.row = -1;func(Action::Up);e.action(Action::Enter); }
    g.selected = 0;func(Action::Up);check(!g.picking && e.notice == "CHAIN FULL", "six: FUNC + UP says full");
    // MODULATORS: + adds one of a chosen kind with threads into the module chosen; - removes the one left
    g.selected = 0;e.action(Action::ColumnSettings);check(e.page == Page::AtticMods, "MODULATORS");
    const int mods0 = int(g.patch.mods.size());
    g.modSelected = mods0 + 1;e.action(Action::Enter);check(g.picking && g.pickMods, "+: the modulator kinds");
    while (g.pickItem != AmPeak) e.action(Action::Right);
    e.action(Action::Enter);
    check(int(g.patch.mods.size()) == mods0 + 1 && g.patch.mods.back().kind == AmPeak && g.modSelected == mods0, "a PEAK added, selected");
    int threads = 0;for (const auto &w : g.patch.wires) if (w.source == mods0) { check(!w.toMod && w.target == 0, "its threads into the module chosen");++threads; }
    check(threads >= 1, "and at least one thread");
    e.action(Action::Down);check(g.modSelected == mods0 + 1 && g.modRemoveTarget == mods0, "DOWN: -, the PEAK framed");
    e.action(Action::Enter);check(int(g.patch.mods.size()) == mods0, "ENTER on -: removed");
    for (const auto &w : g.patch.wires) check(w.source < mods0 && (!w.toMod || w.target < mods0), "no wire from a removed modulator");
    e.action(Action::ColumnSettings);
    // CLEAR: everything goes; FUNC + UP builds it again
    check(e.page == Page::AtticChain, "back on CHAIN");
    g.row = -1;g.selected = int(g.patch.chain.size());
    e.action(Action::Enter);
    check(g.patch.chain.empty() && g.patch.mods.empty() && g.patch.wires.empty() && e.notice == "CHAIN", "CLEAR: an empty chain");
    check(g.selected == 0, "the cursor on CLEAR");
    func(Action::Up);for (int z = 0; z < 50 && g.pickItem != AkGen; ++z) e.action(Action::Right);check(g.pickItem == AkGen, "picker reaches GEN");e.action(Action::Enter);
    check(g.patch.chain.size() == 1 && g.patch.chain[0].kind == AkGen, "FUNC + UP after CLEAR: a GEN");
    func(Action::Up);for (int z = 0; z < 50 && g.pickItem != AkComb; ++z) e.action(Action::Right);check(g.pickItem == AkComb, "picker reaches COMB");e.action(Action::Enter);
    check(g.patch.chain.size() == 2 && g.patch.chain[1].kind == AkComb, "and a COMB after it");
    g.selected = 0;g.row = -1;e.action(Action::ShiftDown);e.action(Action::Enter);e.action(Action::ShiftUp);
    g.selected = 0;g.row = -1;e.action(Action::ShiftDown);e.action(Action::Enter);e.action(Action::ShiftUp);
    check(g.patch.chain.empty(), "removed down to none");
    e.action(Action::ShiftDown);e.action(Action::RandomizeColumn);e.action(Action::ShiftUp);
    check(!g.patch.chain.empty(), "SHIFT + X held from nothing: a whole patch");
  }
  // ---- L2 (Back) to CHAIN from anywhere; R2 (Home) one step back: the picker, the question, the panel, a page, a row
  {
    Editor e;e.entropy = 0x5151u;e.openAttic();
    auto &g = *e.attic;
    g.selected = 0;g.row = -1;
    e.action(Action::Shift2Down);e.action(Action::Up);e.action(Action::Shift2Up);
    check(g.picking, "the picker open");
    e.action(Action::Home);check(!g.picking && e.page == Page::AtticChain, "R2: the picker closed");
    e.action(Action::Shift2Down);e.action(Action::Up);e.action(Action::Shift2Up);
    e.action(Action::Back);check(!g.picking && e.page == Page::AtticChain && g.row == -1, "L2: the chain, the picker closed");
    e.action(Action::Shift2Down);e.action(Action::Down);e.action(Action::Shift2Up);
    e.action(Action::Home);check(!g.confirmRemove && !g.patch.chain.empty(), "R2: the question dismissed, nothing removed");
    g.row = 2;e.action(Action::Home);check(g.row == 0, "R2: a unit's row back to GLOBAL");
    e.action(Action::Home);check(g.row == -1, "R2: GLOBAL back to the chain row");
    e.action(Action::ColumnSettings);check(e.page == Page::AtticMods, "MODULATORS");
    e.action(Action::Home);check(e.page == Page::AtticChain, "R2: MODULATORS back to CHAIN");
    e.action(Action::Patterns);g.row = 1;e.action(Action::Back);check(e.page == Page::AtticChain && g.row == -1, "L2: SNAPSHOTS to the chain row");
  }
  // ---- a unit added: threaded like its neighbours, clear of them across the field, heard (or gated like them)
  {
    int threaded = 0, apart = 0, heard = 0, tries = 0;
    for (uint32_t sd = 1; sd <= 30; ++sd) {
      int rec = -1; AtticPatch p = atticDrawPatch(rec, sd * 7919);
      for (size_t i = 0; i < p.chain.size(); ++i) {
        const auto &q0 = p.chain[i]; const auto &D = atticKind(q0.kind); const auto fp = atticFieldParams(q0.kind);
        if (D.units <= 0 || fp.x < 0 || atticUnitsUsed(q0) >= D.units) continue;
        const bool wired = !p.mods.empty();
        int u = -1; for (int k = 0; k < D.units; ++k) if (!atticUnitOn(q0, k)) { u = k; break; }
        AtticPatch a = p; if (!atticAddUnit(a, rec, int(i), sd)) continue;
        ++tries;
        const auto &q = a.chain[i];
        bool mine = false; for (const auto &w : a.wires) for (int pi = 0; pi < D.count; ++pi) if ((D.params[pi].flags & ApfUnit) && !w.toMod && w.target == int(i) && w.slot == atticSlot(D, pi, u)) mine = true;
        threaded += !wired || mine;
        bool clear = true; const float nx = atticToNorm(D.params[fp.x], q.v[size_t(atticSlot(D, fp.x, u))]);
        for (int k = 0; k < D.units; ++k) if (k != u && atticUnitOn(q, k) && std::fabs(atticToNorm(D.params[fp.x], q.v[size_t(atticSlot(D, fp.x, k))]) - nx) < 0.039f) clear = false;
        apart += clear;
        if (fp.y >= 0) { float top = -1e9f; for (int k = 0; k < D.units; ++k) if (k != u && atticUnitOn(q, k)) top = std::max(top, q.v[size_t(atticSlot(D, fp.y, k))]);
          heard += q.v[size_t(atticSlot(D, fp.y, u))] >= std::min(top, -60.f) - 1e-3f; } else ++heard;
      }
    }
    check(tries > 10, "units added");
    check(threaded == tries, "a unit added: its neighbours' modulators move it too");
    check(apart == tries, "a unit added: clear of the others across the field");
    check(heard == tries, "a unit added: as loud as its neighbours (or gated like them)");
  }
  // ---- the key (PARLIAMENT): notes and shifts snapped into it
  {
    struct Src : attic::ParamSource { float value(int, int) override { return 0; } bool on(int, int) override { return false; } } P;
    P.keyRoot = 2;P.keyMask = 0b101010110101;   // D major
    check(attic::keyNote(P, 63.4f) == 64.f && attic::keyNote(P, 62.6f) == 62.f && attic::keyNote(P, 65.f) == 64.f, "notes into D major");
    check(attic::keyNote(P, 66.f) == 66.f && attic::keyNote(P, 70.f) == 69.f, "F# stays; A# down to A");
    check(attic::keyShift(P, 1.f) == 0.f && attic::keyShift(P, 6.f) == 5.f && attic::keyShift(P, 7.f) == 7.f && attic::keyShift(P, -1.f) == -1.f, "shifts by the scale's intervals");
    check(std::fabs(attic::keyRatio(P, 1.5f) - std::exp2(7.f / 12)) < 1e-5f && attic::keyRatio(P, -1.f) == -1.f, "speeds too (the sign kept)");
    P.keyMask = 0;check(attic::keyNote(P, 63.4f) == 63.4f, "no key: free");
    // an engine in a key: a GEN's units on the key's notes (their pitch read back from the rendered sound would need an
    // analysis; the snapping itself is what is checked above), and it still sounds
    AtticState s;int r = ArSwarm;s.patch = atticDrawPatch(r, 7);s.playing = true;
    AtticAudio au;au.setKey(2, 0b101010110101);au.submit(s, 2, false);au.transport(true, s.level);au.activate(true);
    std::vector<float> out(512);double peak = 0;
    for (int k = 0; k < 44100 * 2 / 256; ++k) { au.render(out.data(), 256);for (float v : out) { check(std::isfinite(v), "finite");peak = std::max(peak, double(std::fabs(v))); } }
    check(peak > 1e-3, "in a key, it sounds");
  }
  // ---- the app's draws: on a worker thread, landed by atticPoll; one at a time; dropped when ATTIC is left
  {
    Editor e;e.entropy = 0x4242u;e.openAttic();e.atticAsyncDraws = true;
    auto &g = *e.attic;
    const AtticPatch first = g.patch;const uint64_t rev = g.revision;
    e.action(Action::ShiftDown);e.action(Action::RandomizeColumn);
    check(e.atticDrawing != nullptr && g.revision == rev, "async: drawing, nothing changed yet");
    e.action(Action::RandomizeColumn);check(e.notice == "DRAWING", "a second draw waits its turn");
    e.action(Action::ShiftUp);
    for (int i = 0; i < 2000 && !e.atticPoll(); ++i) std::this_thread::sleep_for(std::chrono::milliseconds(5));
    check(!e.atticDrawing && g.revision != rev && !samePatch(first, g.patch) && e.notice == "NEW PATCH", "async: the draw lands");
    e.action(Action::RandomizeColumn);
    e.leaveAppliance();
    for (int i = 0; i < 2000 && e.atticDrawing && !e.atticDrawing->done; ++i) std::this_thread::sleep_for(std::chrono::milliseconds(5));
    check(!e.atticPoll() && !e.attic, "a draw finishing after ATTIC was left is dropped");
  }
  // ---- undo after X held puts the processor back
  {
    Editor e;e.entropy = 0x777u;e.openAttic();
    auto &g = *e.attic;
    e.action(Action::Right);   // (an action: the history begins)
    const AtticPatch before = g.patch;
    e.action(Action::RandomizeColumn);
    check(!samePatch(before, g.patch), "X held changes the patch");
    const AtticPatch drawn = g.patch;
    undo(e);check(samePatch(before, g.patch), "undo puts it back");
    e.action(Action::ShiftDown);e.action(Action::Shift2Down);e.action(Action::NextTrack);e.action(Action::Shift2Up);e.action(Action::ShiftUp);
    check(samePatch(drawn, g.patch), "redo draws it again");
    // an edited value, undone
    g.row = 0;g.focus = 0;const AtticPatch unedited = g.patch;
    e.action(Action::Right);check(!samePatch(unedited, g.patch), "RIGHT on GLOBAL changes a value");
    undo(e);check(samePatch(unedited, g.patch), "and undo restores it");
  }
  // ---- sessions round-trip (and their snapshots)
  {
    const auto dir = std::filesystem::temp_directory_path() / ("attic-tests-" + std::to_string(::getpid()));
    std::filesystem::remove_all(dir);
    AtticState a;atticBlank(a, 4242);a.morph = 3.5f;a.level = 0.61f;
    a.patch.chain[0].bypass = true;
    auto sn = std::make_shared<AtticState>();atticBlank(*sn, 99);sn->playing = true;a.snap[7] = sn;
    std::string why;
    check(saveAttic(a, dir.string(), 2, why), "saved: " + why);
    check(scanAttic(dir.string())[2] == 1 && scanAttic(dir.string())[1] == 0, "the slot is full");
    AtticState b;
    check(loadAttic(b, dir.string(), 2, why), "loaded: " + why);
    check(samePatch(a.patch, b.patch), "the patch comes back exactly");
    check(b.recipe == a.recipe && b.seed == a.seed && b.morph == a.morph && b.level == a.level, "its settings too");
    check(b.snap[7] && samePatch(b.snap[7]->patch, sn->patch) && b.snap[7]->playing && !b.snap[0], "and its snapshots");
    check(!loadAttic(b, dir.string(), 3, why) && why == "EMPTY SESSION", "an empty slot");
    std::filesystem::remove_all(dir);
  }
  // ---- the audio: sound after PLAY, quiet before, finite; 8 channels; a morph and a new shape without trouble
  {
    AtticState s;atticBlank(s, 17);s.level = 0.8f;
    AtticAudio audio;audio.activate(true);
    audio.submit(s, 2, false);
    std::vector<float> out(512), out8(256 * 8);
    audio.transport(false, s.level);
    float quiet = 0;for (int k = 0; k < 20; ++k) { audio.render(out.data(), 256); for (float v : out) quiet = std::max(quiet, std::fabs(v)); }
    check(quiet == 0, "nothing before PLAY");
    audio.transport(true, s.level);
    float loud = 0;bool finite = true;
    for (int k = 0; k < 400; ++k) { audio.render(out.data(), 256); for (float v : out) { loud = std::max(loud, std::fabs(v)); finite &= std::isfinite(v); } }
    check(finite && loud > 1e-4f && loud <= 0.98f, "PLAY sounds, limited (peak " + std::to_string(loud) + ")");
    audio.report(s);
    check(s.channels == 2, "two channels on the jack");
    // a morph to a variation of the same shape (if the recipe keeps it), an edit's glide, then another shape
    AtticState t = s;t.patch = atticVary(s.patch, s.recipe, 5);++t.morphSerial;t.morph = 0.2f;
    audio.submit(t, 2, true);
    for (int k = 0; k < 100; ++k) { audio.render(out.data(), 256); for (float v : out) finite &= std::isfinite(v); }
    int r = -1;t.patch = atticDrawPatch(r, 31337);
    audio.submit(t, 8, false);
    bool routed = false;float l8 = 0;
    for (int k = 0; k < 200; ++k) { routed = audio.render(out.data(), 256, out8.data()); for (float v : out8) { l8 = std::max(l8, std::fabs(v)); finite &= std::isfinite(v); } }
    audio.report(t);
    check(routed && finite && t.channels == 8 && l8 > 1e-5f, "eight channels to an OUTBOX 8");
    // STOP: the tail fades (and the master REVERB's after it) and the engine rests
    audio.transport(false, s.level);
    for (int k = 0; k < 44100 * 12 / 256; ++k) audio.render(out.data(), 256);
    float after = 0;for (float v : out) after = std::max(after, std::fabs(v));
    check(after == 0 && !audio.running(), "STOP: the tail rings out, then silence");
  }
  // ---- HOLE (Other Desert Cities): its kind, its algorithm's controls only, every algorithm sounds and settles
  {
    check(std::string(atticKindName(AkHole)) == "HOLE" && AkHole == 7, "HOLE: the eighth kind, appended");
    AtticProcessor q = atticDefaultProcessor(AkHole);
    const auto &d = atticKind(AkHole);
    auto setv = [&](const char *id, float v, int u = 0) { q.v[size_t(atticSlot(d, atticParamIndex(d, id), u))] = v; };
    auto shows = [&](const char *id, bool unit) {
      int ps[64]; const int n = unit ? atticUnitParams(AkHole, ps, &q) : atticGlobalParams(AkHole, ps, &q);
      for (int i = 0; i < n; ++i) if (std::string(d.params[ps[i]].id) == id) return true;
      return false;
    };
    setv("algorithm", 0);
    check(shows("saturation", false) && !shows("grain_pitch", false) && !shows("speed_", true) && !shows("taps_", true), "SHORES: its controls");
    setv("algorithm", 3); setv("taps_", 3, 0); setv("taps_", 5, 1);
    check(shows("taps_", true) && shows("tap5_", true) && !shows("tap6_", true) && !shows("saturation", false), "THERMAL: taps up to the longer line's count");
    setv("algorithm", 5);
    check(shows("grain_pitch", false) && shows("scatter", false) && !shows("crossfeed", false), "SKY VALLEY: grains");
    check(atticValueText(d.params[atticParamIndex(d, "algorithm")], 5) == "SKY VALLEY" && atticValueText(d.params[atticParamIndex(d, "quantize")], 2) == "FIFTH", "names on screen");
    for (int a = 0; a < 6; ++a)
      for (int C : {2, 8}) {
        AtticPatch p; AtticProcessor h = atticDefaultProcessor(AkHole);
        auto hv = [&](const char *id, float v, int u = 0) { h.v[size_t(atticSlot(d, atticParamIndex(d, id), u))] = v; };
        hv("algorithm", float(a)); hv("regen", 0.95f); hv("mix", 1); hv("delay_", 0.05f, 0); hv("delay_", 0.07f, 1); hv("diffuse_mix", 0.5f);
        p.chain.push_back(h);
        AtticEngine e; e.prepare(48000, C); e.setPatch(p);
        std::vector<std::vector<float>> b(size_t(C), std::vector<float>(256)); float *io[8];
        double early = 0, late = 0; bool finite = true;
        for (int k = 0; k < 48000 * 4 / 256; ++k) {
          for (int c = 0; c < C; ++c) { for (int i = 0; i < 256; ++i) b[size_t(c)][size_t(i)] = k < 8 ? 0.5f * std::sin(0.05f * float(k * 256 + i)) : 0.f; io[c] = b[size_t(c)].data(); }
          e.process(io, 256);
          for (int c = 0; c < C; ++c) for (float x : b[size_t(c)]) { finite = finite && std::isfinite(x) && std::fabs(x) < 8; if (k > 10 && k < 120) early += double(x) * x; if (k > 600) late += double(x) * x; }
        }
        check(finite, "HOLE " + std::to_string(a) + ": finite and bounded at regen 95 % (" + std::to_string(C) + " ch)");
        check(early > 1e-3, "HOLE " + std::to_string(a) + ": echoes (" + std::to_string(C) + " ch)");
      }
    // eight lines on eight channels: a line hears and plays its own channel (spread 0), reaches others with spread
    for (float sp : {0.f, 1.f}) {
      AtticPatch p; AtticProcessor h = atticDefaultProcessor(AkHole);
      auto hv = [&](const char *id, float v, int u = 0) { h.v[size_t(atticSlot(d, atticParamIndex(d, id), u))] = v; };
      hv("mix", 1); hv("regen", 0);
      for (int u = 0; u < 8; ++u) { hv("active_", 1, u); hv("delay_", 0.05f + 0.01f * float(u), u); hv("spread_", sp, u); }
      p.chain.push_back(h);
      AtticEngine e; e.prepare(48000, 8); e.setPatch(p);
      std::vector<std::vector<float>> b(8, std::vector<float>(256)); float *io[8]; double en[8] = {};
      for (int k = 0; k < 40; ++k) {
        for (int c = 0; c < 8; ++c) { for (int i = 0; i < 256; ++i) b[size_t(c)][size_t(i)] = (k < 2 && c == 3) ? 0.5f * std::sin(0.05f * float(k * 256 + i)) : 0.f; io[c] = b[size_t(c)].data(); }
        e.process(io, 256);
        for (int c = 0; c < 8; ++c) for (float x : b[size_t(c)]) en[c] += double(x) * x;
      }
      double others = 0; for (int c = 0; c < 8; ++c) if (c != 3) others += en[c];
      if (sp == 0) check(en[3] > 1e-3 && others < en[3] * 1e-3, "HOLE: eight lines, each on its own channel");
      else check(others > en[3], "HOLE: SPREAD reaches the other channels");
    }
    { int lines[9] = {}; for (uint32_t sd = 1; sd < 60; ++sd) { int kk = ArHole; const AtticPatch dp = atticDrawPatch(kk, sd);
        for (const auto &x : dp.chain) if (x.kind == AkHole) ++lines[atticUnitsUsed(x)]; }
      int kinds = 0; for (int i = 1; i <= 8; ++i) kinds += lines[i] > 0;
      check(kinds >= 5, "HOLE draws: from one to eight lines"); }
    // a later GEN never cuts off what comes before it: drawn, added or redrawn, its dry stays in
    {
      bool ok = true;
      for (uint32_t sd = 1; sd < 40 && ok; ++sd) {
        int kk = -1; AtticPatch dp = atticDrawPatch(kk, sd);
        if (!dp.chain.empty()) atticAddProcessor(dp, kk, AkGen, sd * 7);
        for (size_t i = 0; i < dp.chain.size(); ++i) if (i > 0 && dp.chain[i].kind == AkGen) atticRedrawProcessor(dp, kk, int(i), sd * 13);
        for (size_t i = 1; i < dp.chain.size(); ++i) {
          const auto &x = dp.chain[i]; const auto &dd = atticKind(x.kind);
          if (x.kind == AkGen) ok = ok && x.v[size_t(atticSlot(dd, atticParamIndex(dd, "drywet")))] < 0.8f;
          if (x.kind == AkPlay) ok = ok && x.v[size_t(atticSlot(dd, atticParamIndex(dd, "mix")))] < 0.8f;
        }
      }
      check(ok, "a GEN or PLAY after the start keeps what reaches it");
    }
    // HOLE's recipes: each draws a HOLE (or two), heard and settled; the drawn ones differ (presets, algorithms)
    for (int rec : {int(ArHoleDrone), int(ArHoleHits), int(ArHolePair)}) {
      int algs = 0, holes = 0, settled = 0;
      for (uint32_t sd = 1; sd <= 12; ++sd) {
        int kk = rec; const AtticPatch dp = atticDrawPatch(kk, sd * 977);
        int here = 0;
        for (const auto &x : dp.chain) if (x.kind == AkHole) { ++here; algs |= 1 << int(x.v[size_t(atticSlot(d, atticParamIndex(d, "algorithm")))]); }
        holes += here >= (rec == ArHolePair ? 2 : 1);
        settled += kk == rec && dp.level > -12;
      }
      check(holes == 12, std::string(atticRecipeName(rec)) + ": its HOLEs");
      check(settled >= 10, std::string(atticRecipeName(rec)) + ": heard and settled");
      check(__builtin_popcount(unsigned(algs)) >= 2, std::string(atticRecipeName(rec)) + ": more than one algorithm");
    }
    // a draw of the HOLE recipe: a HOLE in it, heard
    int k = ArHole; const AtticPatch drawn = atticDrawPatch(k, 77);
    bool has = false; for (const auto &x : drawn.chain) has = has || x.kind == AkHole;
    check(k == ArHole && has && std::string(atticRecipeName(ArHole)) == "HOLE", "the HOLE recipe draws a HOLE");
  }
  // ---- CLONE (Replicant 3): its kind, its names, one repeater a channel pair, PARLIAMENT's tempo, its recipes
  {
    check(std::string(atticKindName(AkClone)) == "CLONE" && AkClone == 8, "CLONE: the ninth kind, appended");
    const auto &d = atticKind(AkClone);
    auto pd = [&](const char *id) -> const AtticParamDef & { return d.params[atticParamIndex(d, id)]; };
    check(atticValueText(pd("size_"), 3) == "1/16" && atticValueText(pd("delay_time"), 12) == "1/2" && atticValueText(pd("mode"), 1) == "DUCK"
          && atticValueText(pd("size_mode_"), 2) == "TRIPLET" && atticValueText(pd("delay_chance"), 20.4f) == "20%", "CLONE: Replicant's names on screen");
    check(atticFieldParams(AkClone).x == atticParamIndex(d, "size_") && atticUnitsUsed(atticDefaultProcessor(AkClone)) == 1, "CLONE: the field across its slices; one repeater at birth");
    { const auto &f = pd("lp_freq"); check(std::fabs(atticFromNorm(f, atticToNorm(f, 1540)) - 1540) < 0.5f && std::fabs(atticFromNorm(f, 0.5f) - std::sqrt(40.f * 18000)) < 1, "CLONE: frequencies on a log taper"); }
    // units on their channel pairs: on eight channels, four repeaters (SEND: only what they play) fill all eight
    auto render = [&](int C, int units, float bpm, int seconds, std::vector<double> &en, int &onsets) {
      AtticPatch p; AtticProcessor q = atticDefaultProcessor(AkClone);
      auto qv = [&](const char *id, float v, int u = 0) { q.v[size_t(atticSlot(d, atticParamIndex(d, id), u))] = v; };
      qv("mode", 2); qv("repeats_", 0); qv("pan_width", 0);
      for (const char *id : {"stutter_chance", "delay_chance", "redukt_chance", "ring_chance", "seq_random_", "repeats_random_", "dir_random_", "size_random_"}) for (int u = 0; u < 8; ++u) qv(id, 0, u);
      for (int u = 0; u < 8; ++u) { qv("active_", u < units, u); qv("repeats_", 0, u); qv("selected_", 100, u); qv("pan_width", 0); qv("size_", 3, u); qv("filter_static", 1);
        for (int k = 2; k <= 16; ++k) qv(("step" + std::to_string(k) + "_").c_str(), 0, u); qv("lp_freq", 18000); qv("hp_freq", 10); }
      p.chain.push_back(q);
      AtticEngine e; e.prepare(48000, C); e.setPatch(p); e.setTempo(bpm);
      std::vector<std::vector<float>> b(size_t(C), std::vector<float>(256)); float *io[8];
      en.assign(size_t(C), 0); onsets = 0; bool was = false;
      for (int k = 0; k < 48000 * seconds / 256; ++k) {
        for (int c = 0; c < C; ++c) { for (int i = 0; i < 256; ++i) b[size_t(c)][size_t(i)] = 0.3f * std::sin(0.03f * float(k * 256 + i) + float(c)); io[c] = b[size_t(c)].data(); }
        e.process(io, 256);
        double blk = 0;
        for (int c = 0; c < C; ++c) for (float x : b[size_t(c)]) { en[size_t(c)] += double(x) * x; blk += double(x) * x; }
        const bool loud = blk > 1e-4; if (loud && !was) ++onsets; was = loud;
      }
    };
    std::vector<double> en; int on = 0;
    render(8, 4, 120, 3, en, on);
    bool all = true; for (double x : en) all = all && x > 1e-2;
    check(all, "CLONE: four repeaters on eight channels, a pair each");
    render(8, 1, 120, 3, en, on);
    check(en[0] > 1e-2 && en[1] > 1e-2 && en[2] + en[5] < 1e-6, "CLONE: one repeater plays its own pair");
    // a slice a bar (step 1 lit, 1/16, no repeats): PARLIAMENT's tempo decides how often it captures
    int slow = 0, fast = 0;
    render(2, 1, 60, 8, en, slow); render(2, 1, 240, 8, en, fast);
    check(slow == 2 && fast == 8, "CLONE: it follows the tempo it is given (" + std::to_string(slow) + ", " + std::to_string(fast) + " slices)");
    // its recipes: each draws CLONEs, heard; the presets vary them
    for (int rec : {int(ArClone), int(ArClonePair)}) {
      int clones = 0, settled = 0, units = 0;
      for (uint32_t sd = 1; sd <= 10; ++sd) {
        int kk = rec; const AtticPatch dp = atticDrawPatch(kk, sd * 613);
        int here = 0;
        for (const auto &x : dp.chain) if (x.kind == AkClone) { ++here; units |= 1 << atticUnitsUsed(x); }
        clones += here >= (rec == ArClonePair ? 2 : 1);
        settled += kk == rec && dp.level > -12 && atticCost(dp, 2) <= atticCostBudget;
      }
      check(clones == 10, std::string(atticRecipeName(rec)) + ": its CLONEs");
      check(settled >= 8, std::string(atticRecipeName(rec)) + ": heard, settled and in budget");
      check(__builtin_popcount(unsigned(units)) >= 2, std::string(atticRecipeName(rec)) + ": repeaters vary");
    }
    // added from the picker: a CLONE after a source
    { int kk = ArStrike; AtticPatch dp = atticDrawPatch(kk, 5);
      const size_t n = dp.chain.size();
      check(atticAddProcessor(dp, kk, AkClone, 9) && dp.chain.size() == n + 1 && dp.chain.back().kind == AkClone, "CLONE: added from the picker"); }
  }
  // ---- PHASE (PhaseThree): its kind, its names, one PhaseThree a channel pair, its recipes
  {
    check(std::string(atticKindName(AkPhase)) == "PHASE" && AkPhase == 9, "PHASE: the tenth kind, appended");
    const auto &d = atticKind(AkPhase);
    auto pd = [&](const char *id) -> const AtticParamDef & { return d.params[atticParamIndex(d, id)]; };
    check(atticValueText(pd("b_input"), 2) == "IN B" && atticValueText(pd("gen1_shape"), 1) == "SINE" && atticValueText(pd("a_stages"), 1) == "TWELVE"
          && atticValueText(pd("b_sweep"), 0) == "GEN 1" && atticValueText(pd("gen1_ctrl"), 0) == "MOD", "PHASE: PhaseThree's names on screen");
    check(atticFieldParams(AkPhase).x == atticParamIndex(d, "gen1_rate_") && atticUnitsUsed(atticDefaultProcessor(AkPhase)) == 1, "PHASE: the field across Gen1's rate; one at birth");
    // four units on eight channels each phase their own pair; one leaves the others as they came
    auto render = [&](int units, std::vector<std::vector<float>> &out) {
      AtticPatch p; AtticProcessor q = atticDefaultProcessor(AkPhase);
      for (int u = 0; u < 8; ++u) q.v[size_t(atticSlot(d, atticParamIndex(d, "active_"), u))] = u < units;
      p.chain.push_back(q);
      AtticEngine e; e.prepare(48000, 8); e.setPatch(p);
      std::vector<std::vector<float>> b(8, std::vector<float>(256)); float *io[8];
      out.assign(8, {});
      for (int k = 0; k < 48000 * 2 / 256; ++k) {
        for (int c = 0; c < 8; ++c) { for (int i = 0; i < 256; ++i) b[size_t(c)][size_t(i)] = 0.3f * std::sin(0.02f * float(k * 256 + i) * float(c + 1)); io[c] = b[size_t(c)].data(); }
        e.process(io, 256);
        for (int c = 0; c < 8; ++c) out[size_t(c)].insert(out[size_t(c)].end(), b[size_t(c)].begin(), b[size_t(c)].end());
      }
    };
    std::vector<std::vector<float>> none, one, four;
    render(0, none); render(1, one); render(4, four);
    auto dist = [&](const std::vector<std::vector<float>> &x, int c) { double s = 0; for (size_t i = 0; i < x[size_t(c)].size(); ++i) s += std::fabs(double(x[size_t(c)][i]) - none[size_t(c)][i]); return s; };
    bool all = true, finite = true;
    for (int c = 0; c < 8; ++c) { all = all && dist(four, c) > 1; for (float v : four[size_t(c)]) finite = finite && std::isfinite(v); }
    check(finite && all, "PHASE: four on eight channels, a pair each");
    check(dist(one, 0) > 1 && dist(one, 1) > 1 && dist(one, 4) + dist(one, 7) < 1e-6 * (dist(one, 0) + dist(one, 1)), "PHASE: one plays its own pair, the rest pass");
    for (int rec : {int(ArPhase)}) {
      int here = 0, settled = 0, units = 0;
      for (uint32_t sd = 1; sd <= 10; ++sd) {
        int kk = rec; const AtticPatch dp = atticDrawPatch(kk, sd * 389);
        bool has = false;
        for (const auto &x : dp.chain) if (x.kind == AkPhase) { has = true; units |= 1 << atticUnitsUsed(x); }
        here += has;
        settled += kk == rec && dp.level > -12 && atticCost(dp, 2) <= atticCostBudget;
      }
      check(here == 10, "PHASE: its recipe draws it");
      check(settled >= 8, "PHASE: heard, settled and in budget");
      check(__builtin_popcount(unsigned(units)) >= 2, "PHASE: units vary");
    }
    { int kk = ArCloud; AtticPatch dp = atticDrawPatch(kk, 5); const size_t n = dp.chain.size();
      check(atticAddProcessor(dp, kk, AkPhase, 9) && dp.chain.size() == n + 1 && dp.chain.back().kind == AkPhase, "PHASE: added from the picker"); }
  }
  // ---- DIST (Biztortion) and CRUSH (CORROSION + BITGLITTER): kinds, names, the field, channels, silence, recipes
  {
    check(std::string(atticKindName(AkDist)) == "DIST" && AkDist == 11 && std::string(atticKindName(AkCrush)) == "CRUSH" && AkCrush == 12, "DIST, CRUSH: appended");
    const auto &dd = atticKind(AkDist), &cd = atticKind(AkCrush);
    auto pd = [&](const AtticKindDef &d, const char *id) -> const AtticParamDef & { return d.params[atticParamIndex(d, id)]; };
    check(atticValueText(pd(dd, "slope"), 3) == "48 DB" && atticValueText(pd(dd, "width_"), 24) == "24 ST" && atticValueText(pd(dd, "drive_"), 18) == "+18.0 DB"
          && atticValueText(pd(cd, "bits_"), 6) == "6.0 BITS" && atticValueText(pd(cd, "rate_"), 6000) == "6.0 KHZ", "DIST, CRUSH: their values on screen");
    check(atticFieldParams(AkDist).x == atticParamIndex(dd, "pitch_") && atticFieldParams(AkDist).size == atticParamIndex(dd, "drive_")
          && atticFieldParams(AkCrush).x == atticParamIndex(cd, "rate_") && atticFieldParams(AkCrush).size == atticParamIndex(cd, "bits_"), "DIST, CRUSH: the field");
    check(atticUnitsUsed(atticDefaultProcessor(AkDist)) == 1 && atticUnitsUsed(atticDefaultProcessor(AkCrush)) == 1, "DIST, CRUSH: one unit at birth");
    { const char *w = nullptr; atticModuleSetting(AkDist, &w); check(std::string(w) == "MIX", "DIST: B is MIX"); }
    int pk[AtticKinds]; const int np = atticPickerKinds(false, pk); bool hasD = false, hasC = false, hasS = false;
    for (int k = 0; k < np; ++k) { hasD |= pk[k] == AkDist; hasC |= pk[k] == AkCrush; hasS |= pk[k] == AkSpace; }
    check(hasD && hasC && hasS == atticSpaceAvailable(), "the picker offers DIST and CRUSH (SPACE only where available)");
    for (int kind : {int(AkDist), int(AkCrush)}) {
      const auto &d = atticKind(kind);
      const char *name = atticKindName(kind);
      auto render = [&](int units, int C, bool silent, std::vector<std::vector<float>> &out) {
        AtticPatch p; AtticProcessor q = atticDefaultProcessor(kind);
        for (int u = 0; u < 8; ++u) q.v[size_t(atticSlot(d, atticParamIndex(d, "active_"), u))] = u < units;
        p.chain.push_back(q);
        AtticEngine e; e.prepare(44100, C); e.setPatch(p);
        std::vector<std::vector<float>> b(size_t(C), std::vector<float>(256)); float *io[8];
        out.assign(size_t(C), {});
        for (int k = 0; k < 44100 / 256; ++k) {
          for (int c = 0; c < C; ++c) { for (int i = 0; i < 256; ++i) b[size_t(c)][size_t(i)] = silent ? 0.f : 0.3f * std::sin(0.01f * float(k * 256 + i) * float(c + 1)); io[c] = b[size_t(c)].data(); }
          e.process(io, 256);
          for (int c = 0; c < C; ++c) out[size_t(c)].insert(out[size_t(c)].end(), b[size_t(c)].begin(), b[size_t(c)].end());
        }
      };
      std::vector<std::vector<float>> none8, four8, one2, quiet;
      render(0, 8, false, none8); render(4, 8, false, four8); render(1, 2, false, one2); render(3, 2, true, quiet);
      auto dist = [&](const std::vector<std::vector<float>> &x, const std::vector<std::vector<float>> &y, int c) { double s = 0; for (size_t i = 0; i < x[size_t(c)].size(); ++i) s += std::fabs(double(x[size_t(c)][i]) - y[size_t(c)][i]); return s; };
      bool all = true, finite = true;
      for (int c = 0; c < 8; ++c) { all = all && dist(four8, none8, c) > 1; for (float v : four8[size_t(c)]) finite = finite && std::isfinite(v); }
      check(finite && all, std::string(name) + ": four units on eight channels reach every channel");
      double lr = 0; for (size_t i = 0; i < one2[0].size(); ++i) lr += std::fabs(double(one2[0][i]) - one2[1][i]);
      check(lr > 1, std::string(name) + ": one unit in stereo keeps the channels apart (a stereo unit, not mono)");
      double q = 0; for (auto &ch : quiet) for (float v : ch) q += std::fabs(v);
      check(q == 0, std::string(name) + ": silence in, silence out");
    }
    for (int rec : {int(ArDist), int(ArCrush)}) {
      const int want = rec == ArDist ? AkDist : AkCrush;
      int here = 0, settled = 0, units = 0;
      for (uint32_t sd = 1; sd <= 10; ++sd) {
        int kk = rec; const AtticPatch dp = atticDrawPatch(kk, sd * 389);
        bool has = false;
        for (const auto &x : dp.chain) if (x.kind == want) { has = true; units |= 1 << atticUnitsUsed(x); }
        here += has;
        settled += kk == rec && dp.level > -12 && atticCost(dp, 8) <= atticCostBudget;
      }
      check(here == 10, std::string(atticRecipeName(rec)) + ": its recipe draws it");
      check(settled >= 8, std::string(atticRecipeName(rec)) + ": heard, settled and in budget");
      check(__builtin_popcount(unsigned(units)) >= 2, std::string(atticRecipeName(rec)) + ": units vary");
    }
    for (int kind : {int(AkDist), int(AkCrush)}) {
      int kk = ArCloud; AtticPatch dp = atticDrawPatch(kk, 5); const size_t n = dp.chain.size();
      check(atticAddProcessor(dp, kk, kind, 9) && dp.chain.size() == n + 1 && dp.chain.back().kind == kind, std::string(atticKindName(kind)) + ": added from the picker");
      check(atticReplaceProcessor(dp, kk, int(n), 11, {}, kind == AkDist ? AkCrush : AkDist) && dp.chain[n].kind == (kind == AkDist ? AkCrush : AkDist), "DIST <-> CRUSH replaced from the picker");
    }
  }
  // ---- FILTER, SHIFT, FREEZE, RINGS, WARPS, XR: kinds, names, the field, channels, silence, recipes
  {
    check(AkFilter == 13 && AkShift == 14 && AkFreeze == 15 && AkRings == 16 && AkWarps == 17 && AkXr == 18 && AtticKinds == 19, "the six: appended");
    const char *names[] = {"FILTER", "SHIFT", "FREEZE", "RINGS", "WARPS", "XR"};
    for (int k = 0; k < 6; ++k) check(std::string(atticKindName(AkFilter + k)) == names[k], std::string(names[k]) + ": named");
    auto pd = [&](int kind, const char *id) -> const AtticParamDef & { const auto &d = atticKind(kind); return d.params[atticParamIndex(d, id)]; };
    check(atticValueText(pd(AkFilter, "mode_"), 1) == "BAND PASS" && atticValueText(pd(AkFilter, "res_"), 4) == "Q 4.00"
          && atticValueText(pd(AkShift, "side_"), 0) == "RING" && atticValueText(pd(AkShift, "side_"), 1) == "UP" && atticValueText(pd(AkShift, "side_"), -1) == "DOWN"
          && atticValueText(pd(AkFreeze, "shift_"), 7) == "+7.0 ST" && atticValueText(pd(AkRings, "model"), 1) == "STRING"
          && atticValueText(pd(AkWarps, "algo_"), 0.5f) == "DIODE>RING" && atticValueText(pd(AkWarps, "algo_"), 0.4f) == "DIODE"
          && atticValueText(pd(AkWarps, "partner_"), 3) == "+3 CH" && atticValueText(pd(AkXr, "time_"), 0.8f) == "800 MS" && atticValueText(pd(AkXr, "time_"), 16) == "16.00 S" && atticValueText(pd(AkXr, "out"), 0) == "+0.0 DB"
          && atticValueText(pd(AkWarps, "drive"), 0.5f).find("DB") == std::string::npos, "the six: their values on screen");
    check(atticFieldParams(AkShift).x == atticParamIndex(atticKind(AkShift), "hz_") && atticFieldParams(AkWarps).size == atticParamIndex(atticKind(AkWarps), "timbre_")
          && atticFieldParams(AkFilter).size == atticParamIndex(atticKind(AkFilter), "res_"), "the six: the field");
    for (int kind = AkFilter; kind <= AkXr; ++kind) check(atticUnitsUsed(atticDefaultProcessor(kind)) == 1, std::string(atticKindName(kind)) + ": one unit at birth");
    { const char *w = nullptr; atticModuleSetting(AkXr, &w); check(std::string(w) == "MIX", "XR: B is MIX"); }
    check(atticKind(AkXr).units == 4 && atticFieldParams(AkXr).x == atticParamIndex(atticKind(AkXr), "time_"), "XR: four units, across its TIME");
    auto render = [&](const AtticProcessor &q, int C, bool silent, std::vector<std::vector<float>> &out, int seconds = 1) {
      AtticPatch p; p.chain.push_back(q);
      AtticEngine e; e.prepare(44100, C); e.setPatch(p);
      std::vector<std::vector<float>> b(size_t(C), std::vector<float>(256)); float *io[8];
      out.assign(size_t(C), {});
      for (int k = 0; k < seconds * 44100 / 256; ++k) {
        for (int c = 0; c < C; ++c) { for (int i = 0; i < 256; ++i) b[size_t(c)][size_t(i)] = silent ? 0.f : 0.3f * std::sin(0.01f * float(k * 256 + i) * float(c + 1)); io[c] = b[size_t(c)].data(); }
        e.process(io, 256);
        for (int c = 0; c < C; ++c) out[size_t(c)].insert(out[size_t(c)].end(), b[size_t(c)].begin(), b[size_t(c)].end());
      }
    };
    auto diff = [&](const std::vector<std::vector<float>> &x, const std::vector<std::vector<float>> &y, int c) { double s = 0; for (size_t i = 0; i < x[size_t(c)].size(); ++i) s += std::fabs(double(x[size_t(c)][i]) - y[size_t(c)][i]); return s; };
    for (int kind = AkFilter; kind <= AkXr; ++kind) {
      const auto &d = atticKind(kind);
      const std::string name = atticKindName(kind);
      auto with = [&](int units) { AtticProcessor q = atticDefaultProcessor(kind); for (int u = 0; u < d.units; ++u) q.v[size_t(atticSlot(d, atticParamIndex(d, "active_"), u))] = u < units; return q; };
      std::vector<std::vector<float>> none8, four8, one2, quiet;
      render(with(0), 8, false, none8); render(with(4), 8, false, four8); render(with(1), 2, false, one2); render(with(3), 2, true, quiet);
      bool all = true, finite = true;
      for (int c = 0; c < 8; ++c) { all = all && diff(four8, none8, c) > 1; for (float v : four8[size_t(c)]) finite = finite && std::isfinite(v); }
      check(finite && all, name + ": four units on eight channels reach every channel");
      double lr = 0; for (size_t i = 0; i < one2[0].size(); ++i) lr += std::fabs(double(one2[0][i]) - one2[1][i]);
      check(lr > 1, name + ": one unit in stereo keeps the channels apart");
      double q = 0; for (auto &ch : quiet) for (float v : ch) q += std::fabs(v);
      check(q < 1e-3, name + ": silence in, silence out");
    }
    { // RINGS' two models come out about as loud
      const auto &d = atticKind(AkRings);
      AtticProcessor m = atticDefaultProcessor(AkRings), s = m; s.v[size_t(atticSlot(d, atticParamIndex(d, "model")))] = 1;
      std::vector<std::vector<float>> a, b; render(m, 2, false, a); render(s, 2, false, b);
      double ea = 0, eb = 0; for (float v : a[0]) ea += double(v) * v; for (float v : b[0]) eb += double(v) * v;
      const double db = 10 * std::log10((eb + 1e-12) / (ea + 1e-12));
      check(std::fabs(db) < 12, "RINGS: MODAL and STRING within 12 dB (" + std::to_string(db) + ")");
    }
    { // XR: a 16 s unit still answers after 16 s; a unit switched off stops listening and rings on
      const auto &d = atticKind(AkXr);
      AtticProcessor q = atticDefaultProcessor(AkXr);
      auto at = [&](const char *id, int u) { return size_t(atticSlot(d, atticParamIndex(d, id), u)); };
      q.v[at("time_", 0)] = 16; q.v[at("regen_", 0)] = 0.5f; q.v[at("density_", 0)] = 0; q.v[at("mix_", 0)] = 1;
      AtticPatch p; p.chain.push_back(q);
      AtticEngine e; e.prepare(44100, 2); e.setPatch(p);
      std::vector<float> l(256), r(256); float *io[2] = {l.data(), r.data()};
      double late = 0, early = 0;
      for (int k = 0; k < 20 * 44100 / 256; ++k) {
        for (int i = 0; i < 256; ++i) { const bool click = k < 40 && i % 64 == 0; l[size_t(i)] = r[size_t(i)] = click ? 0.5f : 0.f; }
        e.process(io, 256);
        const double t = double(k) * 256 / 44100;
        for (int i = 0; i < 256; ++i) { const double a = std::fabs(l[size_t(i)]); if (t > 1 && t < 9) early += a; if (t > 9.5 && t < 11) late += a; }
      }
      check(late > 1e-3 && early < late * 0.1, "XR: 16 s lines (the first echo at 0.618 T, nothing before it)");
      AtticPatch off = p; off.chain[0].v[at("active_", 0)] = 0; e.setValues(off);
      double tail = 0;
      for (int k = 0; k < 12 * 44100 / 256; ++k) { std::fill(l.begin(), l.end(), 0.f); std::fill(r.begin(), r.end(), 0.f); e.process(io, 256); for (float v : l) tail += std::fabs(v); }
      check(tail > 1e-3, "XR: a unit switched off rings on");
    }
    for (int rec = ArFilter; rec <= ArXr; rec += 2) {
      const int want = AkFilter + (rec - ArFilter) / 2;
      int here = 0, settled = 0, units = 0, pairs = 0;
      for (uint32_t sd = 1; sd <= 10; ++sd) {
        int kk = rec; const AtticPatch dp = atticDrawPatch(kk, sd * 389);
        bool has = false;
        for (const auto &x : dp.chain) if (x.kind == want) {
          has = true; units |= 1 << atticUnitsUsed(x);
          if (want == AkXr) pairs |= 1 << std::min(15, int(std::log2(x.v[size_t(atticSlot(atticKind(AkXr), atticParamIndex(atticKind(AkXr), "time_")))] / 0.2f) * 2));
        }
        here += has;
        settled += kk == rec && dp.level > -12 && atticCost(dp, 8) <= atticCostBudget;
      }
      check(here == 10, std::string(atticRecipeName(rec)) + ": its recipe draws it");
      check(settled >= 8, std::string(atticRecipeName(rec)) + ": heard, settled and in budget (" + std::to_string(settled) + ")");
      check(__builtin_popcount(unsigned(units)) >= 2, std::string(atticRecipeName(rec)) + ": units vary");
      if (want == AkXr) check(__builtin_popcount(unsigned(pairs)) >= 4, "XR: its times drawn far apart");
    }
    { int kk = ArCloud; AtticPatch dp = atticDrawPatch(kk, 5); const size_t n = dp.chain.size();
      for (int kind = AkFilter; kind <= AkXr; ++kind) check(atticReplaceProcessor(dp, kk, int(n - 1), 11 + kind, {}, kind) && dp.chain[n - 1].kind == kind, std::string(atticKindName(kind)) + ": replaced in from the picker"); }
  }
  // ---- ROUTING: each module's channels relocated onto the speakers there are
  {
    for (int C = 1; C <= 8; ++C) for (int mode = 0; mode < AtticRoutings; ++mode) for (uint32_t sd = 1; sd < 20; ++sd) {
      AtticProcessor q = atticDefaultProcessor(AkGain);
      atticDrawRoute(q, mode, C, sd);
      uint8_t lanes[8]; atticRouteLanes(q.route, C, lanes);
      unsigned seen = 0; for (int c = 0; c < C; ++c) seen |= 1u << lanes[c];
      check(seen == (1u << C) - 1, "ROUTING: a permutation of the channels there are");
      if (mode == AtrFixed) { bool id = true; for (int c = 0; c < C; ++c) id = id && lanes[c] == c; check(id, "FIXED: each channel its own"); }
      if (mode == AtrRotate && C > 1) { bool rot = true; const int s = (lanes[0] + C) % C; for (int c = 0; c < C; ++c) rot = rot && lanes[c] == (c + s) % C; check(rot && s != 0, "ROTATE: shifted"); }
    }
    { int moved = 0; for (uint32_t sd = 1; sd <= 20; ++sd) { AtticProcessor q = atticDefaultProcessor(AkGain); atticDrawRoute(q, AtrRandom, 2, sd); uint8_t l[8]; atticRouteLanes(q.route, 2, l); moved += l[0] == 1; }
      check(moved > 3 && moved < 17, "RANDOM in stereo: left and right swapped about half the time"); }
    { // the engine moves a module's channel 1 onto lane 2
      AtticPatch p; AtticProcessor g = atticDefaultProcessor(AkGain); g.route = {{1, 0, 2, 3, 4, 5, 6, 7}}; p.chain.push_back(g);
      AtticEngine e; e.prepare(44100, 2); e.setPatch(p);
      std::vector<float> l(256), r(256); float *io[2] = {l.data(), r.data()};
      for (int k = 0; k < 40; ++k) { std::fill(l.begin(), l.end(), 0.5f); std::fill(r.begin(), r.end(), 0.f); e.process(io, 256); }
      check(std::fabs(l[255]) < 1e-3 && std::fabs(r[255]) > 0.1f, "the engine: channel 1 heard on lane 2");
    }
    { // a session keeps its routing and each module's route
      AtticState a; int kk = ArCloud; a.patch = atticDrawPatch(kk, 3); a.routing = AtrNear; a.routeChannels = 6;
      atticDrawRoutes(a.patch, AtrRandom, 6, 77);
      const auto dir = std::filesystem::temp_directory_path() / ("attic-route-" + std::to_string(::getpid()));
      std::string why; AtticState b;
      check(saveAttic(a, dir.string(), 0, why) && loadAttic(b, dir.string(), 0, why), "ROUTING: saved and loaded");
      bool same = b.routing == AtrNear && b.routeChannels == 6 && b.patch.chain.size() == a.patch.chain.size();
      for (size_t i = 0; same && i < a.patch.chain.size(); ++i) same = a.patch.chain[i].route == b.patch.chain[i].route;
      check(same, "ROUTING: the session's mode and every module's route come back");
      std::filesystem::remove_all(dir);
    }
  }
  // ---- the master REVERB: a SEND on every source, the return where it was sent
  {
    check(atticModuleSend(AkGen) >= 0 && atticModuleSend(AkPlay) >= 0 && atticModuleSend(AkComb) < 0 && atticModuleSend(AkTime) < 0, "SEND: on GEN and PLAY only");
    { // the engine's sends: a GEN's output times its SEND, after its route; the effects send nothing
      AtticPatch p; AtticProcessor g = atticDefaultProcessor(AkGen);
      const auto &d = atticKind(AkGen);
      g.v[size_t(atticSlot(d, atticParamIndex(d, "active_"), 0))] = 1;
      g.v[size_t(atticSlot(d, atticParamIndex(d, "spread_"), 0))] = -1;   // (hard to one side)
      g.v[size_t(atticSlot(d, atticParamIndex(d, "send")))] = 0.5f;
      g.route = {{1, 0, 2, 3, 4, 5, 6, 7}};
      p.chain.push_back(g);
      AtticEngine e; e.prepare(44100, 2); e.setPatch(p);
      std::vector<float> l(256), r(256), sl(256), sr(256); float *io[2] = {l.data(), r.data()}, *sd[2] = {sl.data(), sr.data()};
      double out[2] = {}, snd[2] = {};
      for (int k = 0; k < 60; ++k) { std::fill(l.begin(), l.end(), 0.f); std::fill(r.begin(), r.end(), 0.f); e.process(io, 256, sd);
        if (k > 30) for (int i = 0; i < 256; ++i) { out[0] += l[i] * l[i]; out[1] += r[i] * r[i]; snd[0] += sl[i] * sl[i]; snd[1] += sr[i] * sr[i]; } }
      bool half = out[0] + out[1] > 1e-3;
      for (int c = 0; c < 2; ++c) if (out[c] > 1e-6) half &= std::fabs(std::sqrt(snd[c] / out[c]) - 0.5) < 0.02;
      check(half, "SEND: half the GEN's output, lane by lane (after its route)");
      AtticPatch q = p; q.chain[0].v[size_t(atticSlot(d, atticParamIndex(d, "send")))] = 0; e.setValues(q);
      e.process(io, 256, sd);   // (the send glides to 0 over one block)
      double after = 0; for (int k = 0; k < 4; ++k) { e.process(io, 256, sd); for (int i = 0; i < 256; ++i) after += sl[i] * sl[i] + sr[i] * sr[i]; }
      check(after < 1e-9, "SEND: none at 0");
    }
    { // B on a source: LEVEL, then (DOWN) SEND
      Editor e; e.entropy = 0x5eu; e.openAttic();
      auto &g = *e.attic; g.patch.chain.clear(); g.patch.chain.push_back(atticDefaultProcessor(AkGen)); g.selected = 0; g.row = -1;
      e.action(Action::TrackSettings); check(g.moduleOpen && g.moduleRow == 0, "SEND: B opens on LEVEL");
      e.action(Action::Down); check(g.moduleRow == 1, "SEND: DOWN to SEND");
      const auto &d = atticKind(AkGen); const int sl = atticSlot(d, atticParamIndex(d, "send"));
      const float was = g.patch.chain[0].v[size_t(sl)]; e.action(Action::Right);
      check(g.patch.chain[0].v[size_t(sl)] > was, "SEND: RIGHT raises it");
    }
    { // the session keeps the REVERB; recipes draw sends
      AtticState a; int kk = ArCloud; a.patch = atticDrawPatch(kk, 5); a.reverb.decay = 77; a.reverb.level = 12;
      const auto dir = std::filesystem::temp_directory_path() / ("attic-reverb-" + std::to_string(::getpid()));
      std::string why; AtticState b;
      check(saveAttic(a, dir.string(), 0, why) && loadAttic(b, dir.string(), 0, why) && b.reverb == a.reverb, "REVERB: saved with the session");
      std::filesystem::remove_all(dir);
      int sending = 0, sources = 0;
      for (uint32_t sd = 1; sd <= 30; ++sd) { int k = -1; const auto p = atticDrawPatch(k, sd);
        for (const auto &x : p.chain) if (x.kind == AkGen || x.kind == AkPlay) { ++sources; sending += x.v[size_t(atticSlot(atticKind(x.kind), atticModuleSend(x.kind)))] > 0; } }
      check(sources > 10 && sending > sources / 2 && sending < sources, "SEND: recipes draw it (mostly some, now and then none)");
    }
    { // the audio: the reverb heard; on an OUTBOX its return on the speaker the send came from
      AtticState s; s.patch = AtticPatch{};
      AtticProcessor g = atticDefaultProcessor(AkGen);
      const auto &d = atticKind(AkGen);
      g.v[size_t(atticSlot(d, atticParamIndex(d, "active_"), 0))] = 1;
      g.v[size_t(atticSlot(d, atticParamIndex(d, "send")))] = 1;
      s.patch.chain.push_back(g);
      AtticPatch dry = s.patch; dry.chain[0].v[size_t(atticSlot(d, atticParamIndex(d, "send")))] = 0;
      auto tailOf = [&](const AtticPatch &p) {
        AtticAudio audio; AtticState t = s; t.patch = p; audio.submit(t, 2, false); audio.activate(true); audio.transport(true, 0.8f);
        std::vector<float> out(512); for (int k = 0; k < 200; ++k) audio.render(out.data(), 256);
        audio.transport(false, 0.8f); for (int k = 0; k < 44100 * 4 / 256 + 10; ++k) audio.render(out.data(), 256);   // (the dry tail gone)
        float pk = 0; for (int k = 0; k < 20; ++k) { audio.render(out.data(), 256); for (float v : out) pk = std::max(pk, std::fabs(v)); }
        return pk;
      };
      // (STOP's own fade is -60 dB at 4 s: the reverb fed then still rings above it)
      check(tailOf(s.patch) > 2 * tailOf(dry), "REVERB: a send rings on in the reverb after STOP");
    }
  }
  // ---- the OUTBOX tab: which outputs have speakers, kept in the device settings
  {
    Editor e; e.entropy = 0x51u; e.openAttic();
    e.attic->outboxPresent = true;
    e.action(Action::Session); e.action(Action::Enter);
    check(e.page == Page::AtticSettings, "OUTBOX: SETTINGS");
    e.action(Action::NextTrack); check(e.attic->settingsTab == 1, "REVERB: the second tab");
    e.action(Action::NextTrack); check(e.attic->settingsTab == 2, "OUTBOX: its tab");
    e.action(Action::Down); e.action(Action::Left);
    check(e.device.outboxSpeakers == 0xfd, "OUTBOX: OUT 2 off");
    e.device.outboxSpeakers = 0x02; e.action(Action::Left);
    check(e.device.outboxSpeakers == 0x02, "OUTBOX: the last speaker stays on");
    e.action(Action::Right); e.action(Action::Up); e.action(Action::Right);
    check(e.device.outboxSpeakers == 0x03, "OUTBOX: OUT 1 on");
    e.action(Action::PrevTrack); e.action(Action::PrevTrack); check(e.attic->settingsTab == 0, "OUTBOX: back to SESSION");
    e.attic->outboxPresent = false; e.attic->settingsTab = 2; e.action(Action::Down); check(e.attic->settingsTab == 0, "OUTBOX: no tab without one");
    // REVERB: UP / DOWN its fields, LEFT / RIGHT their values (SHIFT by ten), saved with the session and snapshots
    e.attic->settingsTab = 1; e.attic->reverbField = 0;
    const int decay = e.attic->reverb.decay;
    e.action(Action::Right); check(e.attic->reverb.decay == decay + 1, "REVERB: DECAY up");
    e.action(Action::Down); e.action(Action::Down); e.action(Action::Down); e.action(Action::Down); e.action(Action::Down);
    check(e.attic->reverbField == 5, "REVERB: LEVEL, the sixth"); e.action(Action::Down); check(e.attic->reverbField == 0, "REVERB: round");
    check(std::string(atticReverbFieldName(1)) == "PREDELAY" && std::string(atticReverbFieldName(5)) == "LEVEL", "REVERB: its names");
    const auto file = (std::filesystem::temp_directory_path() / ("attic-device-" + std::to_string(::getpid()))).string();
    DeviceSettings d; d.outboxSpeakers = 0x0d; DeviceSettings back; std::string why;
    check(saveDeviceSettings(d, file, why) && loadDeviceSettings(back, file, why) && back.outboxSpeakers == 0x0d && back == d, "OUTBOX: the speakers saved with the device");
    d.outboxSpeakers = 0; check(!saveDeviceSettings(d, file, why), "OUTBOX: no speakers is refused");
    std::filesystem::remove(file);
  }
  // ---- every page draws
  {
    AudioStats st;
    Editor e;e.entropy = 0x99u;e.openAttic();
    Canvas c(1024, 768);
    const char *dir = getenv("ATTIC_SCREENSHOTS");
    auto shot = [&](const char *name) { drawUI(c, e, st); if (dir) writePPM(c, std::string(dir) + "/" + name + ".ppm"); };
    e.attic->playing = true;shot("chain");
    e.attic->row = 1;shot("chain-unit");
    e.attic->row = -1;shot("chain-row");
    e.action(Action::ColumnSettings);check(e.page == Page::AtticMods, "A: MODULATORS");shot("modulators");
    e.action(Action::ColumnSettings);check(e.page == Page::AtticChain, "A again: the chain");
    e.action(Action::Patterns);shot("snapshots");
    e.action(Action::Session);check(e.page == Page::AtticSessions, "SHIFT + bottom-middle: SESSIONS");shot("sessions");
    e.action(Action::Enter);check(e.page == Page::AtticSettings, "ENTER: SETTINGS");shot("settings");
    e.action(Action::Right);check(e.attic->morph > 1.f, "MORPH up");
    e.attic->outboxPresent = true;e.attic->settingsTab = 2;e.device.outboxSpeakers = 0x0d;e.attic->outboxField = 2;e.notice.clear();shot("settings-outbox");
    e.attic->settingsTab = 1;e.attic->reverbField = 0;e.notice.clear();shot("settings-reverb");
    e.attic->settingsTab = 0;e.attic->settingsField = 2;e.notice.clear();shot("settings-routing");e.attic->outboxPresent = false;e.device.outboxSpeakers = 0xff;
    e.action(Action::Mixer);e.attic->selected = int(e.attic->patch.chain.size());e.attic->row = -1;e.notice.clear();shot("chain-clear");
    e.attic->picking = true;e.attic->pickAdd = true;e.attic->pickItem = AkHole;shot("picker");e.attic->picking = false;
    { const AtticPatch keep = e.attic->patch; AtticProcessor h = atticDefaultProcessor(AkHole);
      const auto &hd = atticKind(AkHole); h.v[size_t(atticSlot(hd, atticParamIndex(hd, "algorithm")))] = 2;
      e.attic->patch.chain[0] = h; e.attic->selected = 0; e.attic->row = 0; e.attic->focus = 0; shot("hole-global");
      e.attic->row = 1; shot("hole-unit"); e.attic->row = -1; shot("hole-chain"); e.attic->patch = keep; }
    { const AtticPatch keep = e.attic->patch; int kk = ArClone; AtticPatch cp = atticDrawPatch(kk, 31);
      for (size_t i = 0; i < cp.chain.size(); ++i) if (cp.chain[i].kind == AkClone) { e.attic->patch = cp; e.attic->selected = int(i); e.attic->focus = int(i); }
      e.attic->row = 0; shot("clone-global"); e.attic->row = 1; shot("clone-unit"); e.attic->row = -1; shot("clone-chain");
      e.attic->picking = true;e.attic->pickAdd = true;e.attic->pickItem = AkClone;shot("clone-picker");
      e.attic->pickItem = AkPhase;shot("phase-picker");e.attic->picking = false;
      e.attic->patch = keep; }
    { const AtticPatch keep = e.attic->patch; int kk = ArPhase; AtticPatch cp = atticDrawPatch(kk, 17);
      for (size_t i = 0; i < cp.chain.size(); ++i) if (cp.chain[i].kind == AkPhase) { e.attic->patch = cp; e.attic->selected = int(i); e.attic->focus = int(i); }
      e.attic->row = 0; shot("phase-global"); e.attic->row = 1; shot("phase-unit"); e.attic->row = -1;
      e.attic->patch = keep; }
    for (int rec : {int(ArDist), int(ArCrush), int(ArFilter), int(ArShift), int(ArFreeze), int(ArRings), int(ArWarps), int(ArXr)}) {
      const AtticPatch keep = e.attic->patch; int kk = rec; AtticPatch cp = atticDrawPatch(kk, 23);
      const int want = rec == ArDist ? AkDist : rec == ArCrush ? AkCrush : AkFilter + (rec - ArFilter) / 2;
      std::string nm = atticKindName(want); for (auto &ch : nm) ch = char(std::tolower(ch));
      for (size_t i = 0; i < cp.chain.size(); ++i) if (cp.chain[i].kind == want) { e.attic->patch = cp; e.attic->selected = int(i); e.attic->focus = int(i); }
      e.attic->row = 0; shot((nm + "-global").c_str()); e.attic->row = 1; shot((nm + "-unit").c_str()); e.attic->row = -1; shot((nm + "-chain").c_str());
      e.attic->picking = true; e.attic->pickAdd = true; e.attic->pickItem = want; shot((nm + "-picker").c_str()); e.attic->picking = false;
      e.attic->patch = keep;
    }
    e.attic->selected = 0;e.attic->confirmRemove = true;shot("chain-remove");e.attic->confirmRemove = false;
    e.attic->selected = 0;e.attic->moduleOpen = true;shot("module-level");
    { auto keep = e.attic->patch; e.attic->patch.chain.insert(e.attic->patch.chain.begin(), atticDefaultProcessor(AkGen)); e.attic->moduleRow = 1; e.notice.clear(); shot("module-send"); e.attic->patch = keep; e.attic->moduleRow = 0; }
    e.attic->moduleOpen = false;
    e.action(Action::ColumnSettings);e.attic->modSelected = int(e.attic->patch.mods.size());e.attic->modRemoveTarget = 0;shot("mods-minus");
    e.attic->picking = true;e.attic->pickMods = true;e.attic->pickItem = 1;shot("mods-picker");e.attic->picking = false;e.attic->pickMods = false;e.action(Action::ColumnSettings);
    e.notice.clear();
    Editor h;h.page = Page::Appliances;h.applianceItem = 9;drawUI(c, h, st);if (dir) writePPM(c, std::string(dir) + "/home.ppm");
  }
  std::puts("attic: ok");
  return 0;
}
