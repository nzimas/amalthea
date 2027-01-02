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
#include "plaits/dsp/engine2/chiptune_engine.h"
#include <cctype>
#include <cstring>
#include <new>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include "vault.hpp"
#include <set>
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
    check(e.homeList().size() == HomeAppliances && e.homeList()[9] == 9, "ATTIC: the tenth appliance");
    check(parseAppliances("tracker\nattic\n") == ((1u << 0) | (1u << 8) | (1u << 9) | (1u << 10) | (1u << 11) | (1u << 12) | (1u << 13) | (1u << 14) | (1u << 15)), "the installer's id");
    check(parseAppliances("tracker\ngranola\n") == ((1u << 0) | (1u << 5) | (1u << 8) | (1u << 9) | (1u << 10) | (1u << 11) | (1u << 12) | (1u << 13) | (1u << 14) | (1u << 15)), "a file from before ATTIC: it shows");
    check(parseAppliances("tracker\n!attic\n!parliament\n!plexus\n!universe\n!vault\n!orchestra\n!fireflies\n!seance\n") == (1u << 0), "declined: hidden");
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
    check(g.morphSerial >= 3 && g.morphWhat == AmtRandom, "the X gestures go over MORPH's RANDOMIZATION time");
    const uint32_t morphs = g.morphSerial;g.morph = 4;g.randomMorph = 2;
    e.action(Action::Patterns);g.snapSlot = 3;e.action(Action::LoadPattern);
    check(samePatch(kept, g.patch) && g.recipe == keptRecipe && g.playing && g.activeSnap == 3, "tap: recalled, PLAY with it");
    check(g.morphSerial == morphs + 1 && g.morphWhat == AmtSnapshots, "a snapshot goes over MORPH's SNAPSHOTS time, whatever its modules");
    check(g.morphToSnap == 3, "and SNAPSHOTS knows where it goes");
    check(g.morph == 4 && g.randomMorph == 2, "the MORPH times stay as they are set");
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
  // ---- the module picker: GENS, FX and HYBRID, a tab each
  {
    Editor e;e.entropy = 0x4141u;e.openAttic();
    auto &g = *e.attic;
    int list[AtticKinds + AtticModKinds]; const int n = atticPickerKinds(false, list);
    std::set<int> seen; int last = 0; bool sorted = true; for (int k = 0; k < n; ++k) { seen.insert(list[k]); sorted = sorted && atticKindGroup(list[k]) >= last; last = atticKindGroup(list[k]); }
    check(int(seen.size()) == n && n == AtticKinds - !atticSpaceAvailable() && sorted, "picker: every module once, by its tab");
    check(atticKindGroup(AkGen) == AgGens && atticKindGroup(AkPlaits) == AgGens && atticKindGroup(AkSyncla) == AgGens && atticKindGroup(AkGendyn) == AgGens && atticKindGroup(AkComb) == AgFx && atticKindGroup(AkMince) == AgHybrid && atticKindGroup(AkPlay) == AgHybrid, "picker: GENS, FX, HYBRID");
    e.action(Action::Shift2Down);e.action(Action::Up);e.action(Action::Shift2Up);
    if (!g.picking) { g.picking = g.pickAdd = true;g.pickItem = AkComb; }
    e.action(Action::NextTrack);check(atticKindGroup(g.pickItem) == AgHybrid, "F2: HYBRID");
    e.action(Action::NextTrack);check(g.pickItem == AkGen, "F2 again: round to GENS, its first");
    e.action(Action::Down);check(atticKindGroup(g.pickItem) == AgGens, "DOWN stays in the tab");
    e.action(Action::PrevTrack);check(atticKindGroup(g.pickItem) == AgHybrid, "F1: back");
    e.action(Action::PrevTrack);check(g.pickItem == AkComb, "F1: FX, its first");
    e.action(Action::Up);check(g.pickItem == AkComb, "UP at the top stays");
    e.action(Action::Left);check(g.pickItem == AkGendyn, "LEFT goes on into the tab before");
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
    check(!e.undoKeysLit(), "F1 and F2 stay dark");
    e.action(Action::NextTrack);check(g.selected == 1 && g.patch.chain[0].v == first.v, "F2 alone: the next module, nothing undone");
    e.action(Action::PrevTrack);check(g.selected == 0 && g.patch.chain[0].v == first.v, "F1 alone: the module before");
    e.action(Action::Shift2Down);check(e.undoKeysLit(), "FUNC held: F1 and F2 light, undo and redo");
    e.action(Action::PrevTrack);check(g.patch.chain[1].v == first.v, "FUNC + F1: undo, back one move");
    e.action(Action::NextTrack);check(g.patch.chain[0].v == first.v, "FUNC + F2: redo");
    e.action(Action::Shift2Up);
    undo(e);check(g.patch.chain[1].v == first.v, "SHIFT + FUNC + F1 as before");
    e.shift2 = true;e.page = Page::AtticSettings;check(e.undoKeysLit(), "in SETTINGS too");e.page = Page::AtticChain;
    g.loading = true;check(!e.undoKeysLit(), "not while a sound is chosen");g.loading = false;e.shift2 = false;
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
    const bool level = k == AkGen || k == AkPlay || k == AkPlaits || atticIsVault(k) || k == AkGain || k == AkClone || k == AkPhase || k == AkSpace;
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
      check(std::string(word) == ((q.kind == AkGen || q.kind == AkPlay || q.kind == AkPlaits || atticIsVault(q.kind) || q.kind == AkGain || q.kind == AkClone || q.kind == AkPhase || q.kind == AkSpace) ? "LEVEL" : "MIX"), "LEVEL for sources, GAIN, CLONE and PHASE; MIX for effects");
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
    { int f[8];check(atticSettingFields(false, f) == 2 && f[0] == AsfOutput && f[1] == AsfRouting, "SETTINGS: OUTPUT and ROUTING"); }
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
    undo(e);check(samePatch(first, g.patch), "async: undo takes back what landed after the press");
    auto land = [&] { for (int i = 0; i < 2000 && e.atticDrawing && !e.atticPoll(); ++i) std::this_thread::sleep_for(std::chrono::milliseconds(5)); };
    e.action(Action::RandomizeColumn);land();
    check(!samePatch(first, g.patch), "async: X held draws the module");
    undo(e);check(samePatch(first, g.patch), "async: and undo puts it back");
    e.action(Action::RandomizeColumn);undo(e);land();
    check(!e.atticDrawing && samePatch(first, g.patch), "async: undo while it draws drops the draw");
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
  // ---- the right stick: 5 to 20 values no modulator moves, both ways at once; the modulators' draws keep off them in turn
  {
    auto apart = [](const AtticPatch &p) {
      for (size_t k = 0; k < p.stick.size(); ++k) {
        const auto &t = p.stick[k];
        if (t.target < 0 || size_t(t.target) >= p.chain.size()) return false;
        for (const auto &w : p.wires) if (!w.toMod && w.target == t.target && w.slot == t.slot) return false;
        for (size_t j = 0; j < k; ++j) if (p.stick[j].target == t.target && p.stick[j].slot == t.slot) return false;
      }
      return true;
    };
    auto at = [](const AtticPatch &p, const AtticStickTarget &t) { return p.chain[size_t(t.target)].v[size_t(t.slot)]; };
    AtticPatch plain;plain.chain.push_back(atticDefaultProcessor(AkGen));plain.chain.push_back(atticDefaultProcessor(AkTime));
    for (int i = 0; i < 2; ++i) {
      auto &q = plain.chain[size_t(i)];const auto &d = atticKind(q.kind);
      for (int u = 0; u < 8; ++u) q.v[size_t(atticSlot(d, atticFieldParams(q.kind).active, u))] = 1;
    }
    int least = 99, most = 0;
    for (uint32_t seed = 1; seed <= 200; ++seed) {
      AtticPatch p = plain;const int n = atticDrawStick(p, seed);
      least = std::min(least, n);most = std::max(most, n);
      check(n == int(p.stick.size()) && n >= AtticStickLeast && n <= AtticStickMost && apart(p), "5 to 20 targets, each once");
      int up = 0;for (const auto &t : p.stick) up += t.depth > 0;
      check(up > 0 && up < n, "some up and some down");
      const AtticPatch before = p;
      check(atticStickTo(p, 1) && p.stickTurn == 1, "turned");
      int rose = 0, fell = 0;
      for (const auto &t : p.stick) { rose += at(p, t) > at(before, t);fell += at(p, t) < at(before, t); }
      check(rose + fell > 0, "the values move");
      atticStickTo(p, -1);atticStickTo(p, 0);
      for (const auto &t : p.stick) check(std::fabs(at(p, t) - at(before, t)) <= 1e-3f * (1 + std::fabs(at(before, t))), "and come back, past the ends of their ranges too");
    }
    check(least <= 6 && most >= 19, "the whole span of counts is drawn");
    // a value edited meanwhile: the stick goes on from there
    { AtticPatch p = plain;p.stick.push_back({0, int16_t(atticSlot(atticKind(AkGen), atticParamIndex(atticKind(AkGen), "freq_"), 0)), 0, .1f, 69});
      p.stick[0].base = atticToNorm(atticKind(AkGen).params[atticParamIndex(atticKind(AkGen), "freq_")], 69);
      float &v = p.chain[0].v[size_t(p.stick[0].slot)];v = 69;
      atticStickTo(p, .5f);check(std::fabs(v - 74.4f) < .01f, "half a turn: half its depth");
      v = 40;atticStickTo(p, 1);check(std::fabs(v - 45.4f) < .01f, "on from an edit");
      atticClearStick(p);check(std::fabs(v - 45.4f) < .01f && p.stick.empty() && p.stickTurn == 0, "cleared: the value stays"); }
    for (uint32_t seed = 1; seed <= 4; ++seed) {
      AtticState s;atticBlank(s, seed * 977);AtticPatch &p = s.patch;
      atticDrawStick(p, seed);check(apart(p), "off what the modulators move");
      atticStickTo(p, .4f);
      const size_t held = p.stick.size();
      for (int m = 0; m < int(p.mods.size()); ++m) { atticRedrawModulator(p, s.recipe, m, seed + 50 + uint32_t(m));check(apart(p), "a modulator drawn anew keeps off the stick's"); }
      check(atticAddModulator(p, s.recipe, AmAgitation, 0, seed + 70) && apart(p), "one added too");
      p = atticVaryModulators(p, s.recipe, seed + 80);check(apart(p) && p.stick.size() == held, "a variation too");
      p = atticVary(p, s.recipe, seed + 90);check(apart(p) && p.stick.size() == held, "of the patch too");
      atticAddUnit(p, s.recipe, 0, seed + 95);check(apart(p), "a unit added too");
      atticRedrawProcessor(p, s.recipe, 0, seed + 100);check(apart(p), "a module drawn anew too");
      for (const auto &t : p.stick) if (t.target == 0) { const auto &q = p.chain[0];check(t.slot < atticKind(q.kind).slots, "its targets are its own"); }
      atticDrawStick(p, seed + 5);check(apart(p), "the click again: off the modulators as they are now");
      if (p.chain.size() > 1) {
        const AtticPatch was = p;
        atticMoveProcessor(p, 0, 1);check(p.stick.size() == was.stick.size() && apart(p), "the targets go with a module moved");
        for (size_t k = 0; k < p.stick.size(); ++k) check(at(p, p.stick[k]) == at(was, was.stick[k]), "the same values");
        atticRemoveProcessor(p, 0);size_t left = 0;for (const auto &t : was.stick) left += t.target != 1;
        check(p.stick.size() == left && apart(p), "a module removed takes its own with it");
      }
    }
    // everything held: a modulator has nothing to take, and does not take it
    { AtticPatch p;p.chain.push_back(atticDefaultProcessor(AkGain));const auto &d = atticKind(AkGain);
      for (int i = 0; i < d.count; ++i) p.stick.push_back({0, int16_t(atticSlot(d, i)), 0, .2f, 0});
      p.mods.push_back(atticDefaultModulator(AmAgitation));
      for (uint32_t k = 1; k < 6; ++k) { atticRedrawModulator(p, ArSwarm, 0, k);check(p.wires.empty(), "all held: no thread"); } }
    // the editor: click, turn, SHIFT + click, undo; saved with the session
    Editor e;e.openAttic();auto &g = *e.attic;g.patch = plain;
    e.atticStickClick();const size_t n = g.patch.stick.size();
    check(n >= size_t(AtticStickLeast) && e.notice == "STICK" && e.noticeDetail == std::to_string(n) + " TARGETS", "the click draws them");
    const uint64_t rev = g.revision;check(e.atticStickTurn(.3f) && g.revision != rev && std::fabs(g.patch.stickTurn - .3f) < 1e-6f, "the stick turns them");
    check(e.atticStickTurn(9) && g.patch.stickTurn == 1 && !e.atticStickTurn(1), "to its end");
    { const auto dir = std::filesystem::temp_directory_path() / ("attic-stick-" + std::to_string(::getpid()));std::string why;AtticState b;
      check(saveAttic(g, dir.string(), 0, why) && loadAttic(b, dir.string(), 0, why), "saved and loaded: " + why);
      bool same = b.patch.stickTurn == 1 && b.patch.stick.size() == n;
      for (size_t k = 0; same && k < n; ++k) { const auto &x = g.patch.stick[k], &y = b.patch.stick[k];same = x.target == y.target && x.slot == y.slot && x.base == y.base && x.depth == y.depth && x.last == y.last; }
      check(same, "the targets come back exactly");std::filesystem::remove_all(dir); }
    const AtticPatch turned = g.patch;
    e.action(Action::ShiftDown);e.atticStickClick();e.action(Action::ShiftUp);
    check(g.patch.stick.empty() && samePatch(g.patch, turned) && !e.atticStickTurn(-.5f), "SHIFT + click: let go, the sound as it was");
    undo(e);check(g.patch.stick.size() == n && g.patch.stickTurn == 1, "undo brings them back");
    e.page = Page::Appliances;check(!e.atticStickHere(), "only in ATTIC");
  }
  // ---- sessions round-trip (and their snapshots)
  {
    const auto dir = std::filesystem::temp_directory_path() / ("attic-tests-" + std::to_string(::getpid()));
    std::filesystem::remove_all(dir);
    AtticState a;atticBlank(a, 4242);a.morph = 3.5f;a.randomMorph = 12.25f;a.pitchGlide = true;a.level = 0.61f;
    a.patch.chain[0].bypass = true;
    auto sn = std::make_shared<AtticState>();atticBlank(*sn, 99);sn->playing = true;a.snap[63] = sn;
    std::string why;
    check(saveAttic(a, dir.string(), 2, why), "saved: " + why);
    check(scanAttic(dir.string())[2] == 1 && scanAttic(dir.string())[1] == 0, "the slot is full");
    AtticState b;
    check(loadAttic(b, dir.string(), 2, why), "loaded: " + why);
    check(samePatch(a.patch, b.patch), "the patch comes back exactly");
    check(b.recipe == a.recipe && b.seed == a.seed && b.morph == a.morph && b.randomMorph == a.randomMorph && b.pitchGlide && b.level == a.level, "its settings too");
    check(b.snap[63] && samePatch(b.snap[63]->patch, sn->patch) && b.snap[63]->playing && !b.snap[0], "and its snapshots");
    check(!loadAttic(b, dir.string(), 3, why) && why == "EMPTY SESSION", "an empty slot");
    std::filesystem::remove_all(dir);
  }
  // ---- the audio: sound after PLAY, quiet before, finite; 8 channels; a morph and a new shape without trouble
  {
    AtticState s;atticBlank(s, 17);s.level = 0.8f;
    AtticAudio audio;audio.activate(true);
    audio.submit(s, 2, false);
    std::vector<float> out(512), out8(256 * SpeakerChannels);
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
    bool routed = false;float l8 = 0, beyond = 0;
    audio.setOutputs(0x3fc);   // SPEAKERS: channels 3 .. 10 (an OUTBOX 8 with defaults)
    for (int k = 0; k < 200; ++k) {
      routed = audio.render(out.data(), 256, out8.data());
      for (int i = 0; i < 256; ++i) for (int c = 0; c < SpeakerChannels; ++c) {
        const float v = out8[size_t(i * SpeakerChannels + c)];finite &= std::isfinite(v);
        if (c >= 2 && c < 10) l8 = std::max(l8, std::fabs(v)); else beyond = std::max(beyond, std::fabs(v));
      }
    }
    audio.report(t);
    check(routed && finite && t.channels == 8 && l8 > 1e-5f, "eight channels onto the channels SPEAKERS gives");
    check(beyond == 0, "nothing on the channels it was not given");
    audio.setOutputs(0x3);
    check(!audio.render(out.data(), 256, out8.data()), "channels 1-2 only: the stereo mix is all");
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
        if (!dp.chain.empty()) atticAddProcessor(dp, kk, sd % 4 == 0 ? AkGen : sd % 4 == 1 ? AkPlaits : sd % 4 == 2 ? AkSyncla : AkGendyn, sd * 7);
        for (size_t i = 0; i < dp.chain.size(); ++i) if (i > 0 && (dp.chain[i].kind == AkGen || dp.chain[i].kind == AkPlaits || atticIsVault(dp.chain[i].kind))) atticRedrawProcessor(dp, kk, int(i), sd * 13);
        for (size_t i = 1; i < dp.chain.size(); ++i) {
          const auto &x = dp.chain[i]; const auto &dd = atticKind(x.kind);
          if (x.kind == AkGen) ok = ok && x.v[size_t(atticSlot(dd, atticParamIndex(dd, "drywet")))] < 0.8f;
          if (x.kind == AkPlay || x.kind == AkPlaits || atticIsVault(x.kind)) ok = ok && x.v[size_t(atticSlot(dd, atticParamIndex(dd, "mix")))] < 0.8f;
        }
      }
      check(ok, "a GEN, PLAY, PLAITS, SYNCLA or GENDYN after the start keeps what reaches it");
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
    check(AkFilter == 13 && AkShift == 14 && AkFreeze == 15 && AkRings == 16 && AkWarps == 17 && AkXr == 18 && AkMelt == 19 && AkMince == 20 && AkVibra == 21 && Ak914 == 22 && AkGong == 23 && AkPlaits == 24 && AkSyncla == 25 && AkGendyn == 26 && AtticKinds == 27, "the six, MELT, MINCE, VIBRA, 914, GONG, PLAITS, SYNCLA and GENDYN: appended");
    const char *names[] = {"FILTER", "SHIFT", "FREEZE", "RINGS", "WARPS", "XR", "MELT", "MINCE", "VIBRA"};
    for (int k = 0; k < 9; ++k) check(std::string(atticKindName(AkFilter + k)) == names[k], std::string(names[k]) + ": named");
    auto pd = [&](int kind, const char *id) -> const AtticParamDef & { const auto &d = atticKind(kind); return d.params[atticParamIndex(d, id)]; };
    check(atticValueText(pd(AkFilter, "mode_"), 1) == "BAND PASS" && atticValueText(pd(AkFilter, "res_"), 4) == "Q 4.00"
          && atticValueText(pd(AkShift, "side_"), 0) == "RING" && atticValueText(pd(AkShift, "side_"), 1) == "UP" && atticValueText(pd(AkShift, "side_"), -1) == "DOWN"
          && atticValueText(pd(AkFreeze, "shift_"), 7) == "+7.0 ST" && atticValueText(pd(AkRings, "model"), 1) == "STRING"
          && atticValueText(pd(AkWarps, "algo_"), 0.5f) == "DIODE>RING" && atticValueText(pd(AkWarps, "algo_"), 0.4f) == "DIODE"
          && atticValueText(pd(AkWarps, "partner_"), 3) == "+3 CH" && atticValueText(pd(AkXr, "time_"), 0.8f) == "800 MS" && atticValueText(pd(AkXr, "time_"), 16) == "16.00 S" && atticValueText(pd(AkXr, "out"), 0) == "+0.0 DB"
          && atticValueText(pd(AkWarps, "drive"), 0.5f).find("DB") == std::string::npos, "the six: their values on screen");
    check(atticFieldParams(AkShift).x == atticParamIndex(atticKind(AkShift), "hz_") && atticFieldParams(AkWarps).size == atticParamIndex(atticKind(AkWarps), "timbre_")
          && atticFieldParams(AkFilter).size == atticParamIndex(atticKind(AkFilter), "res_"), "the six: the field");
    for (int kind = AkFilter; kind <= AkVibra; ++kind) check(atticUnitsUsed(atticDefaultProcessor(kind)) == 1, std::string(atticKindName(kind)) + ": one unit at birth");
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
    for (int kind = AkFilter; kind <= AkVibra; ++kind) {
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
    check(atticValueText(pd(AkMelt, "size"), 2) == "1024" && atticValueText(pd(AkMelt, "size"), 9) == "131072" && atticValueText(pd(AkMelt, "freq_"), 0.1506f) == "500 HZ"
          && atticValueText(pd(AkMelt, "freq_"), 1) == "22.1 KHZ" && atticValueText(pd(AkMelt, "angle_"), -45) == "-45 DEG" && atticValueText(pd(AkMelt, "delay_"), 1) == "1.00 S"
          && atticValueText(pd(AkMince, "size_"), 0) == "4" && atticValueText(pd(AkMince, "size_"), 11) == "8192" && atticValueText(pd(AkMince, "freq_"), 0.5f) == "50%"
          && atticValueText(pd(AkMince, "aux_"), 2) == "CHANNEL" && atticValueText(pd(AkMince, "next_"), 2) == "+2 CH" && atticParamName(pd(AkMince, "freq_")) == "FREQUENCY"
          && atticParamName(pd(AkMince, "amp_")) == "AMPLITUDE" && atticParamName(pd(AkMelt, "freq_")) == "FREQUENCY", "MELT, MINCE: their values and names on screen");
    { const auto m = atticFieldParams(AkMelt), g = atticFieldParams(AkMince); const auto &md = atticKind(AkMelt), &gd = atticKind(AkMince);
      check(m.x == atticParamIndex(md, "delay_") && m.y == atticParamIndex(md, "freq_") && g.x == atticParamIndex(gd, "freq_") && g.y == atticParamIndex(gd, "amp_") && md.units == 8 && gd.units == 4, "MELT, MINCE: the plug-ins' planes"); }
    // one module alone, blocks of `size` samples, its input made by `make`
    auto alone = [&](const AtticProcessor &q, int total, int size, auto make) {
      AtticPatch p; p.chain.push_back(q);
      AtticEngine e; e.prepare(44100, 2); e.setPatch(p);
      std::vector<float> out, l, r;
      l.resize(size_t(size)); r.resize(size_t(size));
      for (int at = 0; at < total; at += size) {
        for (int i = 0; i < size; ++i) l[size_t(i)] = r[size_t(i)] = make(at + i);
        float *io[2] = {l.data(), r.data()};
        e.process(io, size);
        out.insert(out.end(), l.begin(), l.end());
      }
      return out;
    };
    { // VIBRA: its names and values; the pitch asked for, DECAY its seconds; every model bounded; a model changed as it plays
      const auto &d = atticKind(AkVibra);
      const char *models[] = {"KARPLUS", "STRING", "BAR", "TUNED BAR", "GLASS", "BOWL", "MEMBRANE", "BELL", "PLATE", "CLAMPED", "TUBE"};
      for (int m = 0; m < 11; ++m) check(atticValueText(pd(AkVibra, "model_"), float(m)) == models[m], std::string("VIBRA: ") + models[m]);
      check(atticValueText(pd(AkVibra, "decay_"), 2) == "2.00 S" && atticValueText(pd(AkVibra, "bandwidth"), 20) == "20 HZ" && atticValueText(pd(AkVibra, "pitch_"), 48) == "C3"
            && atticValueText(pd(AkVibra, "input"), 6) == "+6.0 DB", "VIBRA: its values on screen");
      const auto f = atticFieldParams(AkVibra);
      check(d.units == 8 && f.x == atticParamIndex(d, "pitch_") && f.y == atticParamIndex(d, "gain_") && f.size == atticParamIndex(d, "decay_"), "VIBRA: the field");
      auto vibra = [&](int model, float note, float decay) {
        AtticProcessor q = atticDefaultProcessor(AkVibra);
        auto at = [&](const char *id) -> float & { return q.v[size_t(atticSlot(d, atticParamIndex(d, id), 0))]; };
        at("model_") = float(model); at("pitch_") = note; at("decay_") = decay; at("damping_") = 0.1f;
        return q;
      };
      auto holds = [&](int model, const char *id) {
        const AtticProcessor q = vibra(model, 60, 2);
        int ps[64]; const int n = atticGlobalParams(AkVibra, ps, &q);
        for (int i = 0; i < n; ++i) if (std::string(d.params[ps[i]].id) == id) return true;
        return false;
      };
      check(holds(1, "position") && holds(1, "stiffness") && !holds(1, "bandwidth") && !holds(0, "position") && holds(6, "bandwidth") && !holds(6, "stiffness") && holds(6, "diffusion"), "VIBRA: only what its models use is shown");
      uint32_t g = 1;
      auto burst = [&g](int n) { g = g * 1664525u + 1013904223u; return n < 1500 ? 0.4f * (float(g >> 8) / 8388608.f - 1) : 0.f; };
      auto power = [](const std::vector<float> &y, size_t from, double hz) {   // at one frequency, over 8192 samples, windowed
        double re = 0, im = 0;
        for (int i = 0; i < 8192; ++i) { const double h = 0.5 - 0.5 * std::cos(6.283185307 * i / 8192), a = 6.283185307 * hz * i / 44100; re += h * y[from + size_t(i)] * std::cos(a); im += h * y[from + size_t(i)] * std::sin(a); }
        return re * re + im * im;
      };
      for (int m = 0; m < 11; ++m) for (float note : {48.f, 72.f}) {
        const auto y = alone(vibra(m, note, 2), 2 * 44100, 256, burst);
        const double hz = 440 * std::exp2((note - 69) / 12.0);
        int best = -99; double most = -1;
        for (int c = -40; c <= 40; c += 4) { const double v = power(y, 13000, hz * std::exp2(c / 1200.0)); if (v > most) { most = v; best = c; } }
        const double t60 = 60 / std::max(1e-9, 10 * std::log10(power(y, 13000, hz) / (power(y, 13000 + 44100, hz) + 1e-30)));
        check(std::abs(best) <= 8, std::string("VIBRA ") + models[m] + ": in tune (" + std::to_string(best) + " cents)");
        check(t60 > 1.6 && t60 < 2.4, std::string("VIBRA ") + models[m] + ": DECAY in seconds (" + std::to_string(t60) + ")");
      }
      for (int m = 0; m < 11; ++m) {   // hit hard: noise at full level, and a tone on its own pitch, INPUT and DECAY at their most
        AtticProcessor q = vibra(m, 60, 20);
        q.v[size_t(atticSlot(d, atticParamIndex(d, "input")))] = 24;
        q.v[size_t(atticSlot(d, atticParamIndex(d, "diffusion")))] = 1;
        q.v[size_t(atticSlot(d, atticParamIndex(d, "stiffness")))] = 1;
        float peak = 0; bool finite = true;
        for (float v : alone(q, 2 * 44100, 256, [](int n) { return 0.9f * std::sin(6.283185307f * 261.6256f * float(n) / 44100); })) { peak = std::max(peak, std::fabs(v)); finite = finite && std::isfinite(v); }
        uint32_t s = 7;
        for (float v : alone(q, 44100, 256, [&s](int) { s = s * 1664525u + 1013904223u; return float(s >> 8) / 8388608.f - 1; })) { peak = std::max(peak, std::fabs(v)); finite = finite && std::isfinite(v); }
        check(finite && peak < 4, std::string("VIBRA ") + models[m] + ": never runs away (" + std::to_string(peak) + ")");
      }
      { // MODEL, PITCH and DIFFUSION changed as it plays: finite, no jump louder than the sound, still sounding
        AtticPatch p; p.chain.push_back(vibra(0, 48, 3));
        AtticEngine e; e.prepare(44100, 2); e.setPatch(p);
        std::vector<float> l(64), r(64); float *io[2] = {l.data(), r.data()};
        bool finite = true; float last = 0, jump = 0; double late = 0; uint32_t s = 3;
        for (int k = 0; k < 44 * 60; ++k) {
          if (k % 60 == 59) {
            const int m = (k / 60 * 7 + 3) % 11;
            p.chain[0] = vibra(m, 36 + float((k / 60 * 5) % 48), 3);
            p.chain[0].v[size_t(atticSlot(d, atticParamIndex(d, "diffusion")))] = (k / 60) % 3 * 0.4f;
            e.setValues(p);
          }
          for (int i = 0; i < 64; ++i) { s = s * 1664525u + 1013904223u; l[size_t(i)] = r[size_t(i)] = k % 20 ? 0.f : 0.3f * (float(s >> 8) / 8388608.f - 1); }
          e.process(io, 64);
          for (float v : l) { finite = finite && std::isfinite(v); jump = std::max(jump, std::fabs(v - last)); last = v; if (k > 40 * 60) late += double(v) * v; }
        }
        check(finite && late > 1e-4 && jump < 1.5f, "VIBRA: its models changed as it plays (" + std::to_string(jump) + ")");
      }
      { AtticProcessor q = vibra(6, 60, 2); AtticPatch p, v; p.chain = {atticDefaultProcessor(AkGen), q};
        p.chain[0].v[size_t(atticSlot(atticKind(AkGen), atticParamIndex(atticKind(AkGen), "active_")))] = 1;
        v = atticVary(p, ArVibra, 5);
        check(v.chain[1].v[size_t(atticSlot(d, atticParamIndex(d, "model_")))] == 6, "VIBRA: a variation keeps its models"); }
    }
    { // MELT: ANGLE 0, the whole band: what went in comes back at DELAY; FEEDBACK brings it again
      const auto &d = atticKind(AkMelt);
      AtticProcessor q = atticDefaultProcessor(AkMelt);
      auto at = [&](const char *id, int u = 0) -> float & { return q.v[size_t(atticSlot(d, atticParamIndex(d, id), u))]; };
      at("delay_") = 0.5f; at("length_") = 1; at("freq_") = 0.5f; at("gain_") = 0; at("feedback_") = 0.5f;
      auto burst = [](int n) { const int k = n - 44100; return k >= 0 && k < 2000 ? 0.4f * std::sin(0.09f * float(k)) : 0.f; };
      const auto y = alone(q, 3 * 44100, 256, burst);
      auto energy = [&](double from, double to) { double s = 0; for (size_t i = size_t(from * 44100); i < size_t(to * 44100); ++i) s += double(y[i]) * y[i]; return s; };
      const double first = energy(1.45, 1.62), between = energy(1.1, 1.4) + energy(1.68, 1.9), second = energy(1.95, 2.15);
      check(first > 0.1 && between < first * 0.01 && second > first * 0.05 && second < first, "MELT: an echo at DELAY, and FEEDBACK's after it");
      at("size") = 9; at("feedback_") = 0;
      const auto big = alone(q, 8 * 44100, 256, [&](int n) { return burst(n - 2 * 44100); });   // (3 s in: 3.3 s later it is out)
      double late = 0; bool finite = true;
      for (size_t i = 0; i < big.size(); ++i) { if (i > 6 * 44100) late += double(big[i]) * big[i]; finite = finite && std::isfinite(big[i]); }
      check(finite && late > 1e-3, "MELT: frames of 131072 come out");
    }
    { // MINCE: both halves free, the sound itself, the frame later; held, one spectrum after the sound has gone
      const auto &d = atticKind(AkMince);
      AtticProcessor q = atticDefaultProcessor(AkMince);
      auto at = [&](const char *id, int u = 0) -> float & { return q.v[size_t(atticSlot(d, atticParamIndex(d, id), u))]; };
      auto tone = [](int n) { return 0.3f * std::sin(0.05f * float(n)) + 0.2f * std::sin(0.31f * float(n)); };
      at("amp_") = 0; at("freq_") = 0;
      for (int log : {0, 2, 4, 5, 6, 8, 9, 11}) {
        at("size_") = float(log);
        const int N = 4 << log, late = (N >= 256 ? N - 64 : N == 128 ? 128 : 64) + (N >= 2048 ? N / 8 : 0);
        for (int size : {256, 100}) {   // (blocks that are no whole number of 64: a tick later)
          const auto y = alone(q, 88200, size, tone);
          double least = 1e9;
          for (int more = 0; more <= 64; more += 64) {
            double yx = 0, xx = 0, yy = 0;   // (its gain fitted: 1.06, the windows' 1.5 at -3 dB; less in the shortest frames)
            for (int i = 44100; i < 80000; ++i) { const double x = tone(i - late - more), v = y[size_t(i)]; yx += v * x; xx += x * x; yy += v * v; }
            const double gain = yx / xx;
            if (gain > 0.7 && gain < 1.1) least = std::min(least, 1 - yx * yx / (xx * yy));
          }
          check(least < 1e-2, "MINCE: both at 0, the sound itself at " + std::to_string(N) + " in blocks of " + std::to_string(size) + " (" + std::to_string(least) + ")");
        }
      }
      at("size_") = 8; at("amp_") = 0.97f; at("freq_") = 0.97f;
      const auto held = alone(q, 4 * 44100, 256, [&](int n) { return n < 44100 ? tone(n) : 0.f; });
      double tail = 0; for (int i = 60000; i < 70000; ++i) tail += double(held[size_t(i)]) * held[size_t(i)];
      at("amp_") = 0;
      const auto loose = alone(q, 4 * 44100, 256, [&](int n) { return n < 44100 ? tone(n) : 0.f; });
      double gone = 0; for (int i = 60000; i < 70000; ++i) gone += double(loose[size_t(i)]) * loose[size_t(i)];
      check(tail > 1e-3 && gone < tail * 1e-3, "MINCE: the amplitudes held ring on; let go, they stop with the sound");
    }
    { // a new SIZE while playing: nothing but finite sound, and the sound back after it
      for (int kind : {int(AkMelt), int(AkMince)}) {
        AtticPatch p; p.chain.push_back(atticDefaultProcessor(kind));
        const auto &d = atticKind(kind);
        const char *id = kind == AkMelt ? "size" : "size_";
        AtticEngine e; e.prepare(44100, 2); e.setPatch(p);
        std::vector<float> l(256), r(256); float *io[2] = {l.data(), r.data()};
        bool finite = true; double late = 0;
        for (int k = 0; k < 8 * 172; ++k) {
          if (k % 172 == 100 && k < 5 * 172) { p.chain[0].v[size_t(atticSlot(d, atticParamIndex(d, id)))] = float((k / 172) * 2 % 7); e.setValues(p); }
          for (int i = 0; i < 256; ++i) l[size_t(i)] = r[size_t(i)] = 0.3f * std::sin(0.03f * float(k * 256 + i));
          e.process(io, 256);
          for (float v : l) { finite = finite && std::isfinite(v); if (k > 7 * 172) late += double(v) * v; }
        }
        check(finite && late > 1e-3, std::string(atticKindName(kind)) + ": SIZE changed while it plays");
      }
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
    { // 914: fourteen bands in their places, all open at birth; level on average; a band alone; its bands on the channels
      const auto &d = atticKind(Ak914);
      auto at = [&](AtticProcessor &q, const char *id, int u = 0) -> float & { return q.v[size_t(atticSlot(d, atticParamIndex(d, id), u))]; };
      const AtticProcessor full = atticDefaultProcessor(Ak914);
      const auto f = atticFieldParams(Ak914);
      check(std::string(atticKindName(Ak914)) == "914" && std::string(atticKindTag(Ak914)) == "Amalthea914" && d.units == 14 && atticUnitsUsed(full) == 14, "914: fourteen bands, all open");
      check(f.x < 0 && f.y == atticParamIndex(d, "gain_") && f.active == atticParamIndex(d, "active_") && atti914Hz(0) == 80 && atti914Hz(7) == 1000 && atti914Hz(13) == 8000, "914: a fader a band");
      check(atticValueText(pd(Ak914, "bandwidth"), 0.5f) == "0.50 OCT" && atticValueText(pd(Ak914, "gain_"), -40) == "-INF" && atticValueText(pd(Ak914, "drive"), 6) == "+6.0 DB"
            && atticValueText(pd(Ak914, "transpose"), -7) == "-7.0 ST", "914: its values on screen");
      { const char *w = nullptr; atticModuleSetting(Ak914, &w); check(std::string(w) == "MIX", "914: B is MIX"); }
      { int pk[64]; const int np = atticPickerKinds(false, pk); bool has = false; for (int k = 0; k < np; ++k) has |= pk[k] == Ak914; check(has, "914: in the picker"); }
      // how loud a tone comes out, against how loud it went in
      auto tone = [&](const AtticProcessor &q, double hz, double amp = 0.1) {
        const auto y = alone(q, 2 * 44100, 256, [&](int n) { return float(amp * std::sin(6.283185307179586 * hz * n / 44100)); });
        double e = 0; for (size_t i = 44100; i < y.size(); ++i) e += double(y[i]) * y[i];
        return 10 * std::log10(e / double(y.size() - 44100) / (amp * amp / 2) + 1e-12);
      };
      double sum = 0; int n = 0;
      for (double hz = 40; hz < 15000; hz *= std::exp2(1.0 / 6)) { const double db = tone(full, hz); sum += db; ++n; check(db > -9 && db < 7, "914: the whole bank at " + std::to_string(hz) + " (" + std::to_string(db) + " dB)"); }
      check(std::fabs(sum / n) < 3, "914: level on average (" + std::to_string(sum / n) + " dB)");
      auto only = [&](int band) { AtticProcessor q = full; for (int u = 0; u < 14; ++u) at(q, "active_", u) = u == band; return q; };
      for (int u = 1; u < 13; ++u) {
        const double hz = atti914Hz(u), in = tone(only(u), hz), below = tone(only(u), hz / 2), above = tone(only(u), hz * 2);
        check(std::fabs(in) < 0.2 && below < -9 && above < -9 && below > -20 && above > -25, "914: band " + std::to_string(u + 1) + " alone (" + std::to_string(in) + ", " + std::to_string(below) + ", " + std::to_string(above) + ")");
      }
      check(std::fabs(tone(only(0), 30)) < 0.5 && tone(only(0), 320) < -40 && std::fabs(tone(only(13), 15000)) < 0.5 && tone(only(13), 2000) < -40, "914: its ends, four poles each");
      { AtticProcessor q = only(7); at(q, "transpose") = 12; check(std::fabs(tone(q, 2000)) < 0.2 && tone(q, 1000) < -9, "914: TRANSPOSE moves a band");
        q = only(7); at(q, "bandwidth") = 0.03f; check(tone(q, 1000) > 3 && tone(q, 1000) < 9 && tone(q, 1100) < -8, "914: BANDWIDTH, down to a ringing line");
        q = only(0); at(q, "transpose") = 24; check(std::fabs(tone(q, 30)) < 0.5 && tone(q, 320) < -40, "914: the ends stay where they are");
        q = only(7); at(q, "drive") = 24; const double loud = tone(q, 1000, 0.9), low = tone(q, 1000, 0.001);
        check(loud < 3 && low > 10 && low < 13, "914: DRIVE (" + std::to_string(loud) + ", " + std::to_string(low) + ")"); }
      { // SPREAD: up, all of it on every channel, each channel its own sound; down, the bands shared out
        AtticProcessor split = full; at(split, "spread") = 0;
        std::vector<std::vector<float>> a, b, none, quiet;
        AtticProcessor off = full; for (int u = 0; u < 14; ++u) at(off, "active_", u) = 0;
        render(full, 8, false, a); render(split, 8, false, b); render(off, 8, false, none); render(full, 2, true, quiet);
        bool every = true, apart = true, finite = true;
        for (int c = 0; c < 8; ++c) { every = every && diff(a, none, c) > 1 && diff(b, none, c) > 0.5; apart = apart && diff(a, b, c) > 0.5; for (float v : a[size_t(c)]) finite = finite && std::isfinite(v); }
        check(every && apart && finite, "914: on every one of eight channels, whole or shared out");
        double q = 0; for (auto &ch : quiet) for (float v : ch) q += std::fabs(v);
        check(q < 1e-3, "914: silence in, silence out"); }
      { // everything thrown about as it plays, and hit hard: finite, bounded
        AtticPatch p; p.chain.push_back(full);
        AtticEngine e; e.prepare(44100, 2); e.setPatch(p);
        std::vector<float> l(64), r(64); float *io[2] = {l.data(), r.data()};
        uint32_t s = 5; auto uni = [&s] { s = s * 1664525u + 1013904223u; return float(s >> 8) / 16777216.f; };
        bool finite = true; float peak = 0;
        for (int k = 0; k < 4000; ++k) {
          if (k % 4 == 0) {
            auto &q = p.chain[0];
            at(q, "transpose") = -24 + 48 * uni(); at(q, "bandwidth") = k % 8 ? 0.03f : 1.f; at(q, "drive") = 24 * uni(); at(q, "spread") = uni();
            for (int u = 0; u < 14; ++u) { at(q, "active_", u) = uni() > 0.3f; at(q, "gain_", u) = -40 + 46 * uni(); }
            e.setValues(p);
          }
          for (int i = 0; i < 64; ++i) l[size_t(i)] = r[size_t(i)] = 2 * uni() - 1;
          e.process(io, 64);
          for (float v : l) { finite = finite && std::isfinite(v); peak = std::max(peak, std::fabs(v)); }
        }
        check(finite && peak < 24, "914: never runs away (" + std::to_string(peak) + ")"); }
      {   // (a sound "on the card" for 914 SAMPLE: two seconds of struck, decaying tones and noise)
        auto smp = std::make_shared<AtticSample>();
        smp->frames = 96000; smp->data.resize(96000);
        uint32_t s = 9;
        for (int i = 0; i < 96000; ++i) { s = s * 1664525u + 1013904223u; const float t = float(i % 12000) / 48000; smp->data[size_t(i)] = std::exp(-8 * t) * (0.4f * std::sin(6.2831853f * (110 + 55 * float(i / 12000)) * t) + 0.2f * (float(s >> 8) / 8388608.f - 1)); }
        atticSetSoundPicker([](uint32_t) { return std::string("test"); });
        atticSetSoundLoader([smp](const std::string &) -> std::shared_ptr<const AtticSample> { return smp; });
      }
      for (int rec : {int(Ar914), int(Ar914Sample), int(Ar914Chase)}) {
        int here = 0, settled = 0, shapes = 0;
        for (uint32_t sd = 1; sd <= 10; ++sd) {
          int kk = rec; const AtticPatch dp = atticDrawPatch(kk, sd * 389);
          bool has = false;
          for (const auto &x : dp.chain) if (x.kind == Ak914) { has = true; shapes |= 1 << atticUnitsUsed(x); }
          here += has; settled += kk == rec && dp.level > -12 && atticCost(dp, 8) <= atticCostBudget;
        }
        check(here == 10 && settled >= 8 && __builtin_popcount(unsigned(shapes)) >= 2, std::string(atticRecipeName(rec)) + ": drawn, heard, settled, in budget (" + std::to_string(here) + ", " + std::to_string(settled) + ")");
      }
      atticSetSoundPicker(nullptr); atticSetSoundLoader(nullptr);
      { // the older recipes reach for it too, and not every time
        int with = 0, drawn = 0;
        for (int rec : {int(ArCascade), int(ArCloud), int(ArTape), int(ArHole), int(ArHoleDrone), int(ArDist), int(ArCrush), int(ArPhase)})
          for (uint32_t sd = 1; sd <= 6; ++sd) { int kk = rec; const AtticPatch dp = atticDrawPatch(kk, sd * 977); bool has = false; for (const auto &x : dp.chain) has = has || x.kind == Ak914; with += has; ++drawn; }
        check(with >= 2 && with < drawn / 2, "914: in some of the older recipes' patches (" + std::to_string(with) + " of " + std::to_string(drawn) + ")"); }
      { int kk = ArCloud; AtticPatch dp = atticDrawPatch(kk, 5); const size_t last = dp.chain.size() - 1;
        check(atticReplaceProcessor(dp, kk, int(last), 33, {}, Ak914) && dp.chain[last].kind == Ak914, "914: replaced in from the picker");
        const int was = atticUnitsUsed(dp.chain[last]);
        if (was > 1) check(atticRemoveUnit(dp, int(last), 3) && atticUnitsUsed(dp.chain[last]) == was - 1 && atticAddUnit(dp, kk, int(last), 4, {}) && atticUnitsUsed(dp.chain[last]) == was, "914: a band closed, a band opened"); }
    }
    { // GONG: Gong Amp's controls; four Gong Amps on pairs; its responses from the card (here none: it passes its input)
      const auto &d = atticKind(AkGong);
      auto at = [&](AtticProcessor &q, const char *id, int u = 0) -> float & { return q.v[size_t(atticSlot(d, atticParamIndex(d, id), u))]; };
      const AtticProcessor one = atticDefaultProcessor(AkGong);
      const auto f = atticFieldParams(AkGong);
      check(std::string(atticKindName(AkGong)) == "GONG" && std::string(atticKindTag(AkGong)) == "AmaltheaGong" && d.units == 4 && atticUnitsUsed(one) == 1, "GONG: four units, one on");
      check(f.x == atticParamIndex(d, "drive_") && f.y == atticParamIndex(d, "wet_") && f.active == atticParamIndex(d, "active_"), "GONG: across DRIVE, up WET");
      check(atticValueText(pd(AkGong, "pitch"), 0) == "LOW" && atticValueText(pd(AkGong, "pitch"), 2) == "HIGH" && atticValueText(pd(AkGong, "dynamic"), 1) == "HI"
            && atticValueText(pd(AkGong, "wet_"), 0.5f) == "+0.0 DB" && atticValueText(pd(AkGong, "dry"), 0) == "-INF" && atticValueText(pd(AkGong, "tail"), 64) == "FULL"
            && atticParamName(pd(AkGong, "chain1_")) == "CHAIN 1" && atticParamName(pd(AkGong, "mono_on")) == "MONO"
            && atticParamName(pd(AkGong, "stereo_on")) == "STEREO" && atticParamName(pd(AkGong, "resonate_on")) == "RESONATE", "GONG: its values and names on screen");
      { int pk[64]; const int np = atticPickerKinds(false, pk); bool has = false; for (int k = 0; k < np; ++k) has |= pk[k] == AkGong; check(has, "GONG: in the picker"); }
      { AtticProcessor a = one, b = one; at(b, "drive_") = 0.7f; at(b, "wet_") = 0.3f;
        AtticProcessor c = one; at(c, "pitch") = 0; AtticProcessor m = one; at(m, "stereo_on") = 1; AtticProcessor u = one; at(u, "active_", 2) = 1;
        check(atticSameProcessor(a, b) && !atticSameProcessor(a, c) && !atticSameProcessor(a, m) && !atticSameProcessor(a, u), "GONG: its responses and units are its shape, its knobs glide"); }
      setenv("GONG_RESPONSES", "/nonexistent/gong-responses", 1);
      auto noise = [](int n) { uint32_t s = uint32_t(n) * 2654435761u + 12345u; s ^= s >> 13; return float(s & 0xffff) / 65536.f - 0.5f; };
      AtticProcessor dry = one; at(dry, "mix") = 0;
      const auto ref = alone(dry, 8192, 256, noise);
      bool same = true;
      const auto y0 = alone(one, 8192, 256, noise);   // (asked for, not there yet: untouched)
      for (size_t i = 0; i < ref.size(); ++i) same = same && y0[i] == ref[i];
      AtticPatch hp; hp.chain.push_back(one); AtticEngine held; held.prepare(44100, 2); held.setPatch(hp);   // (a GONG still there: the field says why it is silent)
      for (int k = 0; k < 200 && !(atticGongStatus() && std::string(atticGongStatus()) == "NO GONG FILES"); ++k) std::this_thread::sleep_for(std::chrono::milliseconds(10));
      check(atticGongStatus() && std::string(atticGongStatus()) == "NO GONG FILES", "GONG: no files on the card, said so");
      const auto y1 = alone(one, 8192, 256, noise);
      for (size_t i = 0; i < ref.size(); ++i) same = same && y1[i] == ref[i];
      check(same, "GONG: without its responses, its input untouched");
      unsetenv("GONG_RESPONSES");
      { AtticPatch a, b; AtticProcessor q = one; at(q, "pitch") = 1; a.chain.push_back(q); at(q, "stereo_on") = 1; at(q, "resonate_on") = 1; b.chain.push_back(q);
        AtticPatch c = a; at(c.chain[0], "active_", 1) = 1;
        check(atticCost(a, 2) > 0.1f && atticCost(b, 2) > atticCost(a, 2) * 1.5f && atticCost(c, 2) > atticCost(a, 2) * 1.8f, "GONG: a microphone and a Gong Amp more cost more"); }
      for (int rec : {int(ArGong), int(ArGongFactory)}) {
        int here = 0, settled = 0, factory = 0;
        for (uint32_t sd = 1; sd <= 10; ++sd) {
          int kk = rec; const AtticPatch dp = atticDrawPatch(kk, sd * 389);
          bool has = false;
          for (auto x : dp.chain) if (x.kind == AkGong) { has = true; factory += atticUnitsUsed(x) == 1 && at(x, "tail") == 64 && at(x, "mix") == 1; }
          here += has; settled += kk == rec && atticCost(dp, 8) <= atticCostBudget;
        }
        check(here == 10 && settled >= 8 && (rec != ArGongFactory || factory == 10), std::string(atticRecipeName(rec)) + ": drawn, settled, in budget (" + std::to_string(here) + ", " + std::to_string(settled) + ")");
      }
      { int kk = ArGong; AtticPatch dp = atticDrawPatch(kk, 3); AtticProcessor q = one; at(q, "pitch") = 0;
        for (int u = 0; u < 4; ++u) at(q, "active_", u) = 1;
        at(q, "stereo_on") = 1; at(q, "resonate_on") = 1; dp.chain.push_back(q);
        check(atticCost(dp, 8) > atticCostBudget, "GONG: four Gong Amps of three microphones, over the budget"); }
    }
    { // CHIPTUNE set up on memory that was not clear: it sounds, and its fifth voice does not loop for ever
      alignas(plaits::ChiptuneEngine) static unsigned char dirt[sizeof(plaits::ChiptuneEngine)]; static char room[16384];
      std::memset(dirt, 0x7f, sizeof dirt); std::memset(room, 0x7f, sizeof room); vascular_stmlib::BufferAllocator a(room, sizeof room);
      auto *e = new (dirt) plaits::ChiptuneEngine(); e->Init(&a); e->Reset(); e->set_envelope_shape(plaits::ChiptuneEngine::NO_ENVELOPE);
      plaits::EngineParameters p{}; p.trigger = plaits::TRIGGER_UNPATCHED; p.note = 48; p.timbre = p.morph = p.harmonics = .5f; float o[12], x[12]; bool env = false, ok = true;
      for (int k = 0; k < 4000; ++k) { e->Render(p, o, x, 12, &env); for (float v : o) ok &= std::isfinite(v) && std::fabs(v) < 8; }
      check(ok, "PLAITS: CHIPTUNE sounds whatever the memory held before it");
    }
    { // PLAITS: a source, a whole Plaits a unit, each of its own model
      const auto &d = atticKind(AkPlaits);
      auto at = [&](AtticProcessor &q, const char *id, int u = 0) -> float & { return q.v[size_t(atticSlot(d, atticParamIndex(d, id), u))]; };
      const AtticProcessor one = atticDefaultProcessor(AkPlaits);
      const auto f = atticFieldParams(AkPlaits);
      check(std::string(atticKindName(AkPlaits)) == "PLAITS" && std::string(atticKindTag(AkPlaits)) == "AmaltheaPlaits" && d.units == 8 && atticUnitsUsed(one) == 1, "PLAITS: eight units, one on");
      check(f.x == atticParamIndex(d, "pitch_") && f.y == atticParamIndex(d, "gain_") && f.size == atticParamIndex(d, "decay_") && f.active == atticParamIndex(d, "active_"), "PLAITS: across PITCH, up GAIN");
      check(atticValueText(pd(AkPlaits, "model_"), 0) == "VA VCF" && atticValueText(pd(AkPlaits, "model_"), 23) == "HI-HAT" && atticValueText(pd(AkVibra, "model_"), 0) == "KARPLUS"
            && atticValueText(pd(AkPlaits, "decay_"), 0.5f) == "50%" && atticValueText(pd(AkPlaits, "output_"), 0) == "OUT" && atticValueText(pd(AkPlaits, "output_"), 1) == "AUX"
            && atticValueText(pd(AkPlaits, "pitch_"), 48) == "C3" && atticValueText(pd(AkPlaits, "every_"), 0.5f) == "500 MS", "PLAITS: its values on screen");
      for (int strike = 0; strike < 2; ++strike)   // every model, sounding on and struck, both outputs: heard, and near one level
        for (int m = 0; m < 24; ++m) {
          if (!strike && m >= 21) continue;   // (the drums are always struck)
          AtticProcessor q = one; at(q, "model_") = float(m); at(q, "strike_") = float(strike); at(q, "every_") = 0.5f; at(q, "output_") = 0.5f;
          std::vector<std::vector<float>> y; render(q, 2, true, y, 2);
          double sum = 0; float peak = 0; bool finite = true;
          for (const auto &c : y) for (float v : c) { finite = finite && std::isfinite(v); sum += double(v) * v; peak = std::max(peak, std::fabs(v)); }
          const double rms = std::sqrt(sum / double(y[0].size() * 2));
          check(finite && rms > 0.005 && peak < 2, "PLAITS: " + atticValueText(pd(AkPlaits, "model_"), float(m)) + (strike ? " struck" : " sounding on") + " (" + std::to_string(rms) + ", peak " + std::to_string(peak) + ")");
        }
      { AtticProcessor off = one, dry = one; at(off, "active_") = 0; at(dry, "mix") = 0;
        std::vector<std::vector<float>> a, b, in; render(off, 2, true, a); render(dry, 2, false, b); AtticProcessor pass = one; pass.bypass = true; render(pass, 2, false, in);
        double quiet = 0; for (float v : a[0]) quiet += std::fabs(v);
        check(quiet == 0 && diff(b, in, 0) < 1e-2, "PLAITS: no unit, silence; MIX at 0, its input"); }
      { AtticProcessor a = one, b = one; at(b, "timbre_") = 0.9f; check(atticSameProcessor(a, b), "PLAITS: its knobs glide"); }
      { AtticPatch full; AtticProcessor q = one; for (int u = 0; u < 8; ++u) at(q, "active_", u) = 1; full.chain.push_back(q);
        check(atticCost(full, 8) < AtticBudget{}.cost, "PLAITS: eight units on eight speakers, in the budget"); }
      { // a channel added comes with a model of its own, whatever model
        int k = ArPlaits, grown = 0; unsigned models = 0;
        for (uint32_t sd = 1; sd <= 12; ++sd) {
          k = ArPlaits; AtticPatch dp = atticDrawPatch(k, sd * 71); int w = -1;
          for (size_t i = 0; i < dp.chain.size(); ++i) if (dp.chain[i].kind == AkPlaits) w = int(i);
          if (w < 0) continue;
          for (int more = 0; more < 3; ++more) {
            const AtticProcessor before = dp.chain[size_t(w)];
            if (!atticAddUnit(dp, k, w, sd * 101 + uint32_t(more))) continue;
            ++grown;
            for (int u = 0; u < 8; ++u) if (atticUnitOn(dp.chain[size_t(w)], u) && !atticUnitOn(before, u)) models |= 1u << int(at(dp.chain[size_t(w)], "model_", u));
          }
        }
        check(grown == 36 && __builtin_popcount(models) >= 10, "PLAITS: channels added, their models drawn (" + std::to_string(__builtin_popcount(models)) + " of 24 in " + std::to_string(grown) + ")"); }
      for (int rec : {int(ArPlaits), int(ArPlaitsChain)}) {
        int here = 0, settled = 0; bool calm = true;
        for (uint32_t sd = 1; sd <= 10; ++sd) {
          int kk = rec; const AtticPatch dp = atticDrawPatch(kk, sd * 389);
          bool has = false;
          for (auto x : dp.chain) if (x.kind == AkPlaits) {
            has = true; float strikes = 0;
            for (int u = 0; u < 8; ++u) if (atticUnitOn(x, u) && at(x, "strike_", u) > 0) strikes += 1 / at(x, "every_", u);
            calm = calm && strikes < 4;
          }
          here += has; settled += kk == rec && atticCost(dp, 8) <= atticCostBudget;
        }
        check(here == 10 && settled >= 8 && calm, std::string(atticRecipeName(rec)) + ": drawn, settled, in budget, no swarm of strikes (" + std::to_string(here) + ", " + std::to_string(settled) + ")");
      }
    }
    { // SYNCLA: a source, a whole Synclavier a unit, each with a patch of its own
      const auto &d = atticKind(AkSyncla);
      auto at = [&](AtticProcessor &q, const char *id, int u = 0) -> float & { return q.v[size_t(atticSlot(d, atticParamIndex(d, id), u))]; };
      const AtticProcessor one = atticDefaultProcessor(AkSyncla);
      const auto f = atticFieldParams(AkSyncla);
      check(std::string(atticKindName(AkSyncla)) == "SYNCLA" && std::string(atticKindTag(AkSyncla)) == "AmaltheaSyncla" && d.units == 8 && atticUnitsUsed(one) == 1, "SYNCLA: eight units, one on");
      check(f.x == atticParamIndex(d, "pitch_") && f.y == atticParamIndex(d, "gain_") && f.size == atticParamIndex(d, "decay_") && f.active == atticParamIndex(d, "active_"), "SYNCLA: across PITCH, up GAIN");
      check(vaultMachine(VmSynclavier).recipes == AtticSynclaPatches, "SYNCLA: every one of VAULT's recipes, and no other");
      check(atticValueText(pd(AkSyncla, "patch_"), 0) == "BRONZE" && atticValueText(pd(AkSyncla, "variant_"), 0) == "OFF" && atticValueText(pd(AkSyncla, "variant_"), 12) == "12" && atticValueText(pd(AkSyncla, "length_"), 0.5f) == "500 MS"
            && atticValueText(pd(AkSyncla, "fm_"), 0.5f) == "50%", "SYNCLA: its values on screen");
      auto level = [](const std::vector<std::vector<float>> &y, bool &finite) { double sum = 0; for (const auto &c : y) for (float v : c) { finite = finite && std::isfinite(v) && std::fabs(v) < 3; sum += double(v) * v; } return std::sqrt(sum / double(y[0].size() * y.size())); };
      for (int k = 0; k < AtticSynclaPatches; k += 9) {   // struck as it is; a variant of it held down
        for (int held = 0; held < 2; ++held) {
          AtticProcessor q = one; at(q, "patch_") = float(k); at(q, "variant_") = held ? float(k + 1) : 0.f; at(q, "strike_") = held ? 0.f : 1.f; at(q, "every_") = 1; at(q, "length_") = 0.9f;
          std::vector<std::vector<float>> y; render(q, 2, true, y, 3); bool finite = true; const double rms = level(y, finite);
          check(finite && rms > 0.004, std::string("SYNCLA: ") + atticVaultPatch(AkSyncla, k) + (held ? " held" : " struck") + " (" + std::to_string(rms) + ")");
        }
      }
      { // several patches at once: eight channels, each its own, and none of them the same sound
        AtticProcessor q = one; for (int u = 0; u < 8; ++u) { at(q, "active_", u) = 1; at(q, "patch_", u) = float(u * 31); at(q, "every_", u) = 0.5f; }
        std::vector<std::vector<float>> y; render(q, 8, true, y, 3);
        bool all = true, apart = true;
        for (int a = 0; a < 8; ++a) { double e = 0; for (float v : y[size_t(a)]) e += double(v) * v; all = all && e > 0.1;
          for (int b = a + 1; b < 8; ++b) { double xy = 0, xx = 0, yy = 0; for (size_t i = 0; i < y[0].size(); ++i) { xy += double(y[size_t(a)][i]) * y[size_t(b)][i]; xx += double(y[size_t(a)][i]) * y[size_t(a)][i]; yy += double(y[size_t(b)][i]) * y[size_t(b)][i]; } apart = apart && std::fabs(xy) < 0.9 * std::sqrt(xx * yy); } }
        check(all && apart, "SYNCLA: eight patches at once, one a channel"); }
      { AtticProcessor off = one, dry = one; at(off, "active_") = 0; at(dry, "mix") = 0;
        std::vector<std::vector<float>> a, b, in; render(off, 2, true, a); render(dry, 2, false, b); AtticProcessor pass = one; pass.bypass = true; render(pass, 2, false, in);
        double quiet = 0; for (float v : a[0]) quiet += std::fabs(v);
        check(quiet == 0 && diff(b, in, 0) < 1e-2, "SYNCLA: no unit, silence; MIX at 0, its input"); }
      { // PATCH turned while it plays: the same module goes on, the new patch comes, nothing jumps
        AtticPatch p; AtticProcessor q = one; at(q, "patch_") = 40; at(q, "strike_") = 0; p.chain.push_back(q);
        AtticPatch to = p; at(to.chain[0], "patch_") = 200; check(atticSameShape(p, to), "SYNCLA: PATCH turned, its module stays");
        AtticEngine e, whole; e.prepare(44100, 2); e.setPatch(p); whole.prepare(44100, 2); whole.setPatch(to);
        float l[256], r[256], *io[2] = {l, r}; double after = 0; bool finite = true;
        auto run = [&](AtticEngine &x, int blocks) { double s = 0; for (int k = 0; k < blocks; ++k) { std::fill(l, l + 256, 0.f); std::fill(r, r + 256, 0.f); x.process(io, 256); for (float v : l) { s += double(v) * v; finite = finite && std::isfinite(v); } } return s; };
        run(e, 60); e.setValues(to); for (int k = 0; k < 40; ++k) { run(e, 2); std::this_thread::sleep_for(std::chrono::milliseconds(5)); }
        after = run(e, 200); check(finite && after > 0.01, "SYNCLA: the patch asked for is heard"); }
      { AtticPatch full; AtticProcessor q = one; for (int u = 0; u < 8; ++u) at(q, "active_", u) = 1; full.chain.push_back(q);
        check(atticCost(full, 8) < AtticBudget{}.cost, "SYNCLA: eight units on eight speakers, in the budget"); }
      { // a channel added comes with a patch of its own, whatever patch, and never one that is there
        int grown = 0, twice = 0; std::set<int> patches;
        for (uint32_t sd = 1; sd <= 10; ++sd) {
          int k = ArSyncla; AtticPatch dp = atticDrawPatch(k, sd * 71); int w = -1;
          for (size_t i = 0; i < dp.chain.size(); ++i) if (dp.chain[i].kind == AkSyncla) w = int(i);
          if (w < 0) continue;
          for (int more = 0; more < 2; ++more) grown += atticAddUnit(dp, k, w, sd * 101 + uint32_t(more));
          std::set<int> here; for (int u = 0; u < 8; ++u) if (atticUnitOn(dp.chain[size_t(w)], u)) { const int m = int(at(dp.chain[size_t(w)], "patch_", u)); twice += !here.insert(m).second; patches.insert(m); }
        }
        check(grown == 20 && patches.size() >= 35 && twice <= 1, "SYNCLA: channels added, their patches drawn (" + std::to_string(patches.size()) + " patches, " + std::to_string(twice) + " twice in a module, " + std::to_string(grown) + " added)"); }
      for (int rec : {int(ArSyncla), int(ArSynclaChain)}) {
        int here = 0, settled = 0; bool calm = true, several = true;
        for (uint32_t sd = 1; sd <= 10; ++sd) {
          int kk = rec; const AtticPatch dp = atticDrawPatch(kk, sd * 389);
          bool has = false;
          for (auto x : dp.chain) if (x.kind == AkSyncla) {
            has = true; float strikes = 0; several = several && atticUnitsUsed(x) >= 2;
            for (int u = 0; u < 8; ++u) if (atticUnitOn(x, u) && at(x, "strike_", u) > 0) strikes += 1 / at(x, "every_", u);
            calm = calm && strikes < 4;
          }
          here += has; settled += kk == rec && atticCost(dp, 8) <= atticCostBudget;
        }
        check(here == 10 && settled >= 8 && calm && several, std::string(atticRecipeName(rec)) + ": drawn, several patches, in budget, no swarm (" + std::to_string(here) + ", " + std::to_string(settled) + ")");
      }
    }
    { // GENDYN: as SYNCLA, a whole GENDYN a unit
      const auto &d = atticKind(AkGendyn);
      auto at = [&](AtticProcessor &q, const char *id, int u = 0) -> float & { return q.v[size_t(atticSlot(d, atticParamIndex(d, id), u))]; };
      const AtticProcessor one = atticDefaultProcessor(AkGendyn);
      const auto f = atticFieldParams(AkGendyn);
      check(std::string(atticKindName(AkGendyn)) == "GENDYN" && std::string(atticKindTag(AkGendyn)) == "AmaltheaGendyn" && d.units == 8 && atticUnitsUsed(one) == 1, "GENDYN: eight units, one on");
      check(f.x == atticParamIndex(d, "pitch_") && f.y == atticParamIndex(d, "gain_") && f.size == atticParamIndex(d, "decay_") && f.active == atticParamIndex(d, "active_"), "GENDYN: across PITCH, up GAIN");
      const auto &m = vaultMachine(vaultMachineOf("GENDYN"));
      check(m.recipes == AtticGendynPatches, "GENDYN: every one of VAULT's recipes, and no other");
      check(atticValueText(pd(AkGendyn, "patch_"), 0) == "ANVIL ROOT" && atticValueText(pd(AkSyncla, "patch_"), 0) == "BRONZE" && atticValueText(pd(AkGendyn, "variant_"), 0) == "OFF" && atticValueText(pd(AkGendyn, "steps_"), 0.5f) == "50%"
            && atticValueText(pd(AkGendyn, "decay_"), 0.5f) == "50%", "GENDYN: its values on screen");
      auto level = [](const std::vector<float> &y, bool &finite, size_t from = 0) { double sum = 0; for (size_t i = from; i < y.size(); ++i) { finite = finite && std::isfinite(y[i]) && std::fabs(y[i]) < 4; sum += double(y[i]) * y[i]; } return std::sqrt(sum / double(std::max<size_t>(1, y.size() - from))); };
      bool finite = true;
      for (int k = 0; k < AtticGendynPatches; k += 9)   // struck as it is; a variant of it held down
        for (int held = 0; held < 2; ++held) {
          AtticProcessor q = one; at(q, "patch_") = float(k); at(q, "variant_") = held ? float(k + 1) : 0.f; at(q, "strike_") = held ? 0.f : 1.f; at(q, "every_") = 1; at(q, "length_") = 0.9f;
          std::vector<std::vector<float>> y; render(q, 2, true, y, 3); finite = true; const double rms = std::max(level(y[0], finite), level(y[1], finite));
          check(finite && rms > 0.004, std::string("GENDYN: ") + atticVaultPatch(AkGendyn, k) + (held ? " held" : " struck") + " (" + std::to_string(rms) + ")");
        }
      { // a pluck under a key held down: it is played again once it is gone
        int pluck = -1; for (int k = 0; k < AtticGendynPatches && pluck < 0; ++k) if (std::string(atticVaultFamily(AkGendyn, k)) == "PERCUSSION" && !atticVaultHolds(AkGendyn, k)) pluck = k;
        AtticProcessor q = one; at(q, "patch_") = float(std::max(0, pluck)); at(q, "strike_") = 0;
        std::vector<std::vector<float>> y; render(q, 2, true, y, 12); finite = true; const double late = std::max(level(y[0], finite, y[0].size() * 2 / 3), level(y[1], finite, y[1].size() * 2 / 3));
        check(pluck >= 0 && finite && late > 0.001, "GENDYN: STRIKE off, what died away comes again (" + std::to_string(late) + ")"); }
      { // STEPS and TEAR are heard, whatever the patch does with its wheel and its touch: each changes the wave, none silences it. (A key's
        // velocity is by chance, so shapes are compared and not levels: the same one twice is the same shape)
        auto alike = [](const std::vector<float> &x, const std::vector<float> &y) { double xy = 0, xx = 0, yy = 0; for (size_t i = 0; i < x.size() && i < y.size(); ++i) { xy += double(x[i]) * y[i]; xx += double(x[i]) * x[i]; yy += double(y[i]) * y[i]; } return xy / std::sqrt(std::max(xx * yy, 1e-30)); };
        int differ = 0; bool there = true, same = true;
        for (int k : {5, 70, 140}) for (const char *id : {"", "steps_", "tear_"}) {
          AtticProcessor a = one, b = one; at(a, "patch_") = at(b, "patch_") = float(k); at(a, "every_") = at(b, "every_") = 20; at(a, "length_") = at(b, "length_") = 2; if (id[0]) at(b, id) = std::strcmp(id, "tear_") == 0 ? 0.8f : 1.f;
          std::vector<std::vector<float>> x, y; render(a, 2, true, x, 2); render(b, 2, true, y, 2); finite = true;
          there = there && level(y[0], finite) + level(y[1], finite) > 0.002 && finite;
          const double like = alike(x[0], y[0]); if (id[0]) differ += like < 0.95; else same = same && like > 0.995;
        }
        check(there && same && differ >= 5, "GENDYN: STEPS and TEAR heard (" + std::to_string(differ) + " of 6)"); }
      { AtticProcessor off = one, dry = one; at(off, "active_") = 0; at(dry, "mix") = 0;
        std::vector<std::vector<float>> a, b, in; render(off, 2, true, a); render(dry, 2, false, b); AtticProcessor pass = one; pass.bypass = true; render(pass, 2, false, in);
        double quiet = 0; for (float v : a[0]) quiet += std::fabs(v);
        check(quiet == 0 && diff(b, in, 0) < 1e-2, "GENDYN: no unit, silence; MIX at 0, its input"); }
      { AtticPatch full; AtticProcessor q = one; for (int u = 0; u < 8; ++u) at(q, "active_", u) = 1; full.chain.push_back(q);
        check(atticCost(full, 8) < AtticBudget{}.cost, "GENDYN: eight units on eight speakers, in the budget"); }
      for (int rec : {int(ArGendyn), int(ArGendynChain)}) {
        int here = 0, settled = 0; bool calm = true, several = true, kept = true; std::set<int> patches;
        for (uint32_t sd = 1; sd <= 10; ++sd) {
          int kk = rec; const AtticPatch dp = atticDrawPatch(kk, sd * 389), moved = atticVary(dp, kk, sd * 17);
          bool has = false;
          for (size_t i = 0; i < dp.chain.size(); ++i) if (dp.chain[i].kind == AkGendyn) {
            auto x = dp.chain[i]; has = true; float strikes = 0; several = several && atticUnitsUsed(x) >= 2;
            for (int u = 0; u < 8; ++u) if (atticUnitOn(x, u)) {
              patches.insert(int(at(x, "patch_", u))); if (at(x, "strike_", u) > 0) strikes += 1 / at(x, "every_", u);
              if (i < moved.chain.size() && moved.chain[i].kind == AkGendyn) { auto z = moved.chain[i]; kept = kept && at(z, "patch_", u) == at(x, "patch_", u) && (at(x, "tear_", u) > 0 || at(z, "tear_", u) == 0); }
            }
            calm = calm && strikes < 4;
          }
          here += has; settled += kk == rec && atticCost(dp, 8) <= atticCostBudget;
        }
        check(here == 10 && settled >= 8 && calm && several && patches.size() >= 15, std::string(atticRecipeName(rec)) + ": drawn, several patches, in budget, no swarm (" + std::to_string(here) + ", " + std::to_string(settled) + ", " + std::to_string(patches.size()) + " patches)");
        check(kept, std::string(atticRecipeName(rec)) + ": a variation keeps the patches, and what holds its note");
      }
    }
    for (int rec = ArFilter; rec <= ArVibra; rec += 2) {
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
      for (int kind = AkFilter; kind <= AkVibra; ++kind) check(atticReplaceProcessor(dp, kk, int(n - 1), 11 + kind, {}, kind) && dp.chain[n - 1].kind == kind, std::string(atticKindName(kind)) + ": replaced in from the picker"); }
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
    check(atticModuleSend(AkGen) >= 0 && atticModuleSend(AkPlay) >= 0 && atticModuleSend(AkPlaits) >= 0 && atticModuleSend(AkSyncla) >= 0 && atticModuleSend(AkGendyn) >= 0 && atticModuleSend(AkComb) < 0 && atticModuleSend(AkTime) < 0, "SEND: on GEN, PLAY, PLAITS, SYNCLA and GENDYN only");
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
    { // the session keeps the REVERB; nothing drawn sends to it, and a SEND set stays
      AtticState a; int kk = ArCloud; a.patch = atticDrawPatch(kk, 5); a.reverb.decay = 77; a.reverb.level = 12;
      const auto dir = std::filesystem::temp_directory_path() / ("attic-reverb-" + std::to_string(::getpid()));
      std::string why; AtticState b;
      check(saveAttic(a, dir.string(), 0, why) && loadAttic(b, dir.string(), 0, why) && b.reverb == a.reverb, "REVERB: saved with the session");
      std::filesystem::remove_all(dir);
      int sending = 0, sources = 0, kept = 0, asked = 0;
      auto sendOf = [](AtticProcessor &x) -> float & { return x.v[size_t(atticSlot(atticKind(x.kind), atticModuleSend(x.kind)))]; };
      for (uint32_t sd = 1; sd <= 30; ++sd) { int k = -1; auto p = atticDrawPatch(k, sd);
        for (const auto &v : {atticVary(p, k, sd + 100)}) for (auto x : v.chain) if (atticModuleSend(x.kind) >= 0) sending += sendOf(x) > 0;
        if (sd <= 8) for (size_t i = 0; i < p.chain.size(); ++i) if (atticModuleSend(p.chain[i].kind) >= 0) {   // (set by hand, then drawn again and varied)
          AtticPatch q = p; sendOf(q.chain[i]) = 0.25f; atticRedrawProcessor(q, k, int(i), sd + 7); asked += 2; kept += sendOf(q.chain[i]) == 0.25f;
          q = atticVary(q, k, sd + 9); kept += sendOf(q.chain[i]) == 0.25f;
        }
        for (const auto &x : p.chain) if (atticIsSource(x.kind)) { ++sources; sending += x.v[size_t(atticSlot(atticKind(x.kind), atticModuleSend(x.kind)))] > 0; } }
      check(sources > 10 && sending == 0, "SEND: no recipe or variation sends to the master REVERB");
      check(asked > 4 && kept == asked, "SEND: set by hand, it stays as the module is drawn again or varied");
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
  // ---- MORPH: a machine goes to another over its time, with the same modules or others; an edit does not end it
  {
    const auto &d = atticKind(AkGen);
    AtticPatch loud; loud.chain.push_back(atticDefaultProcessor(AkGen));
    loud.chain[0].v[size_t(atticSlot(d, atticParamIndex(d, "active_"), 0))] = 1;
    AtticPatch faint = loud; faint.level = -60;                                  // the same modules
    AtticPatch other = faint; other.chain.push_back(atticDefaultProcessor(AkGain));   // other modules
    auto level = [](AtticAudio &a, double seconds) {   // rendered that long; the RMS of its last 100 ms
      const int blocks = int(seconds * AtticRate / 256), last = std::max(0, blocks - 17);
      std::vector<float> out(512); double sum = 0; int n = 0;
      for (int k = 0; k < blocks; ++k) { a.render(out.data(), 256); if (k >= last) for (float v : out) { sum += double(v) * v; ++n; } }
      return std::sqrt(sum / std::max(1, n));
    };
    for (int what = 0; what < AtticMorphs; ++what)
      for (const AtticPatch *to : {&faint, &other}) {
        const std::string name = std::string("MORPH ") + atticMorphName(what) + (to == &faint ? ", the same modules: " : ", other modules: ");
        auto begin = [&](AtticAudio &a, AtticState &s) { s.patch = loud; a.submit(s, 2, false); a.activate(true); a.transport(true, s.level); return level(a, 1); };
        AtticAudio slow, off; AtticState s, t;
        const double full = begin(slow, s); check(full > 1e-3, name + "it sounds");
        s.patch = *to; atticMorphTime(s, what) = 2; atticMorphTime(s, 1 - what) = 0; atticMorphTo(s, what);
        slow.submit(s, 2, true);
        check(level(slow, 0.5) > full * 0.2, name + "a quarter of the way, still there");
        s.level = 0.7f; slow.submit(s, 2, false); slow.transport(true, s.level);   // (OUTPUT edited meanwhile)
        check(level(slow, 0.25) > full * 0.05, name + "an edit does not end it");
        check(level(slow, 1.8) < full * 0.01, name + "there at the end");
        begin(off, t); t.patch = *to; atticMorphTime(t, what) = 0; atticMorphTime(t, 1 - what) = 30; atticMorphTo(t, what);
        off.submit(t, 2, true);
        check(level(off, 0.6) < full * 0.01, name + "OFF: at once (the other's time is not used)");
      }
    {   // one recalled in the middle of another: no silence, and the last one is where it ends
      AtticAudio a; AtticState s; s.patch = loud; a.submit(s, 2, false); a.activate(true); a.transport(true, s.level);
      const double full = level(a, 1);
      s.morph = 2; s.patch = other; atticMorphTo(s, AmtSnapshots); a.submit(s, 2, true); level(a, 0.5);
      s.patch = loud; atticMorphTo(s, AmtSnapshots); a.submit(s, 2, true);
      check(level(a, 0.3) > full * 0.2, "MORPH: turned back half way, it goes on sounding");
      check(level(a, 2.5) > full * 0.5, "MORPH: and arrives");
    }
    {   // a seat's heavy patches: the module both have goes on, so it never falls silent
      const auto &c = atticKind(AkComb);
      AtticPatch heavy = loud; heavy.chain.push_back(atticDefaultProcessor(AkComb));
      for (int u = 0; u < c.units; ++u) heavy.chain[1].v[size_t(atticSlot(c, atticParamIndex(c, "active_"), u))] = 1;
      AtticPatch heavier = heavy; heavier.chain.push_back(atticDefaultProcessor(AkGain));
      AtticAudio a; a.setHosted(true); AtticState s; s.patch = heavy; a.submit(s, 2, false); a.activate(true); a.transport(true, s.level);
      const double full = level(a, 1);
      s.morph = 2; s.patch = heavier; atticMorphTo(s, AmtSnapshots); a.submit(s, 2, true);
      for (int k = 0; k < 5; ++k) check(level(a, 0.4) > full * 0.2, "MORPH: a seat goes on sounding all the way");
    }
    {   // recalls on recalls, landed and not (report: the main loop's), an edit and an added module among them
      AtticAudio a; AtticState s; s.patch = loud; a.submit(s, 2, false); a.activate(true); a.transport(true, s.level); level(a, 0.5);
      std::vector<AtticPatch> all = {loud, other};
      for (uint32_t seed = 1; seed < 5; ++seed) { AtticState b; atticBlank(b, seed * 977u); all.push_back(b.patch); }
      for (int k = 0; k < 40; ++k) {
        s.morph = k % 3 == 0 ? 0.4f : 3.f; s.patch = all[size_t(k * 7 % int(all.size()))]; atticMorphTo(s, AmtSnapshots); a.submit(s, 2, k % 5 != 4);
        level(a, k % 4 == 0 ? 1.2 : 0.1); a.report(s);
        if (int(s.patch.chain.size()) < AtticChainMax) { s.patch.chain.push_back(atticDefaultProcessor(AkGain)); a.submit(s, 2, false); level(a, 0.1); a.report(s); }
        s.level = k & 1 ? 0.6f : 0.8f; a.submit(s, 2, false); level(a, 0.05); a.report(s);
      }
      s.patch = loud; s.morph = 0.5f; atticMorphTo(s, AmtSnapshots); a.submit(s, 2, true); level(a, 1); a.report(s);
      check(level(a, 0.5) > 1e-3, "MORPH: forty recalls on recalls, and it arrives at the last one");
    }
    {   // PITCH GLIDE: an octave up over two seconds. On, notes between the two are heard; off, never one
      const int freq = atticSlot(d, atticParamIndex(d, "freq_"), 0);
      for (int how = 0; how < 4; ++how) {   // (the second pair: the pitch moved by a CONTROL whose AMP changes)
        const bool glide = how & 1, wired = how & 2;
        AtticPatch low = loud, high;
        low.chain[0].v[size_t(freq)] = 57;
        if (wired) {
          low.mods.push_back(atticDefaultModulator(AmControl)); low.mods[0].id = 1;
          AtticWire w; w.source = 0; w.target = 0; w.slot = int16_t(freq); w.scale = 2; low.wires.push_back(w);
        }
        high = low;
        if (wired) high.mods[0].v[size_t(atticSlot(atticModKindDef(AmControl), atticParamIndex(atticModKindDef(AmControl), "amp")))] = 12.f / 108;
        else high.chain[0].v[size_t(freq)] = 69;
        AtticAudio a; AtticState s; s.patch = low; s.pitchGlide = glide; a.submit(s, 2, false); a.activate(true); a.transport(true, s.level); level(a, 1);
        std::vector<float> out(512);
        auto tone = [&](const std::vector<float> &x, double hz) {   // how much of that frequency (Hann)
          double re = 0, im = 0; const double n = double(x.size());
          for (size_t i = 0; i < x.size(); ++i) { const double h = .5 - .5 * std::cos(2 * M_PI * double(i) / n), p = 2 * M_PI * hz * double(i) / AtticRate; re += x[i] * h * std::cos(p); im += x[i] * h * std::sin(p); }
          return std::sqrt(re * re + im * im) / n;
        };
        auto take = [&](int blocks) { std::vector<float> x; for (int k = 0; k < blocks; ++k) { a.render(out.data(), 256); for (int f = 0; f < 256; ++f) x.push_back(out[size_t(f * 2)] + out[size_t(f * 2 + 1)]); } return x; };
        const double before = tone(take(32), 220);
        s.patch = high; s.morph = 2; atticMorphTo(s, AmtSnapshots); a.submit(s, 2, true);
        double between = 0;
        for (int k = 0; k < 11; ++k) { const auto x = take(32); for (double hz = 262; hz < 372; hz += 5) between = std::max(between, tone(x, hz)); }
        level(a, 0.5); a.report(s); level(a, 0.5);
        const std::string name = std::string("PITCH GLIDE ") + (glide ? "ON" : "OFF") + (wired ? ", through a modulator" : "");
        check(before > 1e-3 && tone(take(32), 440) > before * 0.3, name + ": it arrives an octave up");
        check(glide ? between > before * 0.1 : between < before * 0.02, name + (glide ? ": the notes between are heard" : ": no note between is heard"));
      }
    }
    {   // SNAPSHOTS' overlay: how far the audio is, for a snapshot only
      AtticAudio a; AtticState s; s.patch = loud; a.submit(s, 2, false); a.activate(true); a.transport(true, s.level); level(a, 0.5);
      a.report(s); check(s.morphProgress < 0, "the overlay: none without a morph");
      s.patch = other; s.morph = 2; atticMorphTo(s, AmtSnapshots); a.submit(s, 2, true); a.report(s);
      check(s.morphProgress == 0, "the overlay: there at once, at the start");
      level(a, 1); a.report(s); check(s.morphProgress > 0.4f && s.morphProgress < 0.6f, "the overlay: half way");
      s.level = 0.7f; a.submit(s, 2, false); level(a, 0.5); a.report(s); check(s.morphProgress > 0.65f && s.morphProgress < 0.85f, "the overlay: an edit does not end it");
      level(a, 0.7); a.report(s); check(s.morphProgress < 0, "the overlay: gone when it has arrived");
      s.patch = loud; s.randomMorph = 2; atticMorphTo(s, AmtRandom); a.submit(s, 2, true); level(a, 0.3); a.report(s); check(s.morphProgress < 0, "the overlay: not for a draw");
      s.patch = other; s.morph = 0; atticMorphTo(s, AmtSnapshots); a.submit(s, 2, true); a.report(s); check(s.morphProgress < 0, "the overlay: not with a time of OFF");
    }
    {   // the plan: one in, one out; the CPU kept to; a source there all along
      auto move = [](bool stays, bool running, bool source, float cost) { AtticMove m; m.stays = stays; m.running = running; m.source = source; m.cost = cost; return m; };
      const std::vector<AtticMove> moves = {move(true, true, true, .05f), move(false, true, true, .1f), move(true, false, true, .1f), move(false, true, false, .25f),
                                            move(true, false, false, .25f), move(false, true, false, .1f), move(true, false, false, .1f)};
      for (float limit : {.52f, .6f, .7f, 2.f})
        for (float seconds : {.2f, 10.f}) {
          const auto f = atticMorphPlan(moves, 0.01f, limit, seconds);
          float most = 0; bool sounding = true, inside = true;
          for (int at = 0; at <= 1000; ++at) {
            const float t = seconds * (float(at) + 0.5f) / 1001; float cost = 0.01f; bool source = false;
            for (size_t k = 0; k < moves.size(); ++k) {
              const bool on = moves[k].running ? f[k].to > 0 || t < f[k].end : t >= f[k].start;
              if (on) { cost += moves[k].cost; source |= moves[k].source; }
            }
            most = std::max(most, cost); sounding &= source;
          }
          for (size_t k = 0; k < moves.size(); ++k) inside &= f[k].start >= 0 && f[k].end <= seconds * 1.001f && f[k].end > f[k].start && f[k].to == (moves[k].stays ? 1.f : 0.f);
          check(most <= limit + 1e-3f, "MORPH's plan: within the CPU");
          check(sounding && inside, "MORPH's plan: a source all along, everything there in time");
        }
    }
    check(atticMorphStep(0, 1, false) > 0 && atticMorphStep(0.05f, -1, false) == 0 && atticMorphText(0) == "OFF" && atticMorphStep(AtticMorphMax, 1, true) == AtticMorphMax, "MORPH: OFF .. 60 s");
  }
  // ---- the SETTINGS tabs: SESSION, MORPH, REVERB, SPEAKERS
  {
    Editor e; e.entropy = 0x51u; e.openAttic();
    SpeakerPresence there; there.outbox = true; e.speakerMap = speakerResolve(e.attic->speakers, there);
    e.action(Action::Session); e.action(Action::Enter);
    check(e.page == Page::AtticSettings, "SPEAKERS: SETTINGS");
    e.action(Action::NextTrack); check(e.attic->settingsTab == AtbMorph, "MORPH: the second tab");
    { const float snaps = e.attic->morph;
      e.action(Action::Right); check(e.attic->morph > snaps && e.attic->randomMorph == 0, "MORPH: SNAPSHOTS first");
      e.action(Action::Down); e.action(Action::Right); check(e.attic->randomMorph > 0 && e.notice == "RANDOMIZATION", "MORPH: then RANDOMIZATION");
      check(!e.attic->pitchGlide, "PITCH GLIDE: off at first");
      e.action(Action::Down); e.action(Action::Right); check(e.attic->pitchGlide && e.notice == "PITCH GLIDE" && e.noticeDetail == "ON", "PITCH GLIDE: the third row, on");
      e.action(Action::Left); check(!e.attic->pitchGlide, "PITCH GLIDE: off"); e.action(Action::Down); check(e.attic->morphField == 0, "MORPH: round"); }
    e.action(Action::NextTrack); check(e.attic->settingsTab == AtbReverb, "REVERB: the third tab");
    e.action(Action::NextTrack); check(e.attic->settingsTab == AtbSpeakers, "SPEAKERS: its tab");
    e.action(Action::Down); e.action(Action::Right);   // BRICK R: from 2 to 3
    check(e.attic->speakers.find("BRICK R") == 3, "SPEAKERS: BRICK R on channel 3");
    check(e.attic->speakers.find("OUTBOX 1") == 3, "SPEAKERS: the outputs kept their channels as one moved");
    e.action(Action::NextTrack); check(e.attic->settingsTab == 0, "SPEAKERS: round to SESSION");
    // REVERB: UP / DOWN its fields, LEFT / RIGHT their values (SHIFT by ten), saved with the session and snapshots
    e.attic->settingsTab = AtbReverb; e.attic->reverbField = 0;
    const int decay = e.attic->reverb.decay;
    e.action(Action::Right); check(e.attic->reverb.decay == decay + 1, "REVERB: DECAY up");
    e.action(Action::Down); e.action(Action::Down); e.action(Action::Down); e.action(Action::Down); e.action(Action::Down);
    check(e.attic->reverbField == 5, "REVERB: LEVEL, the sixth"); e.action(Action::Down); check(e.attic->reverbField == 0, "REVERB: round");
    check(std::string(atticReverbFieldName(1)) == "PREDELAY" && std::string(atticReverbFieldName(5)) == "LEVEL", "REVERB: its names");
  }
  // ---- the modulators by Attic for iOS's names, its own four, and PLAY's LOAD
  {
    check(AtticModKinds == 7 && std::string(atticModName(AmAgitation)) == "DRIFT" && std::string(atticModName(AmPeak)) == "STRIKE" &&
          std::string(atticModName(AmControl)) == "MACRO" && std::string(atticModName(AmLfo)) == "LFO" && std::string(atticModName(AmFollow)) == "FOLLOW" &&
          std::string(atticModName(AmSteps)) == "STEPS" && std::string(atticModName(AmChaos)) == "CHAOS", "the modulators: DRIFT, STRIKE, MACRO, LFO, FOLLOW, STEPS, CHAOS");
    check(std::string(atticModTag(AmAgitation)) == "GRMAgitation", "the old ones saved as before");
    int list[AtticKinds + AtticModKinds];
    check(atticPickerKinds(true, list) == AtticModKinds, "the picker offers all seven");
    for (int k : {int(AmLfo), int(AmFollow), int(AmSteps), int(AmChaos)}) {   // each added by hand, threads and all, plays finite
      AtticPatch p; p.chain.push_back(atticDefaultProcessor(AkGen));
      check(atticAddModulator(p, 0, k, 0, uint32_t(77 + k)) && p.mods.size() == 1 && p.mods[0].kind == k, std::string(atticModName(k)) + ": added");
      AtticEngine en; en.prepare(44100, 2); en.setPatch(p);
      std::vector<float> L(256), R(256); float *io[2] = {L.data(), R.data()};
      bool finite = true;
      for (int b = 0; b < 200; ++b) { std::fill(L.begin(), L.end(), 0.f); std::fill(R.begin(), R.end(), 0.f); en.process(io, 256); for (int i = 0; i < 256; ++i) finite = finite && std::isfinite(L[size_t(i)]) && std::isfinite(R[size_t(i)]); }
      check(finite, std::string(atticModName(k)) + ": plays finite");
    }
    atticSetShelfLister([] {
      std::vector<AtticShelf> v;
      v.push_back({"RAIN", "FIELD", {{"/x/FIELD/RAIN/a.wav", "A", {}}, {"/x/FIELD/RAIN/b.wav", "B", {}}}});
      v.push_back({"WIND", "FIELD", {{"/x/FIELD/WIND/c.wav", "C", {}}}});
      return v;
    });
    Editor e; e.entropy = 0x10adu; e.openAttic();
    auto &g = *e.attic;
    e.action(Action::Play); e.action(Action::Play);   // (an action: the undo history knows this ATTIC)
    g.patch = AtticPatch{}; { auto q = atticDefaultProcessor(AkPlay); q.source = "/x/FIELD/RAIN/b.wav"; g.patch.chain.push_back(q); } ++g.revision;
    g.selected = 0; g.row = 0; g.focus = 0;
    int params[64];
    const int n = atticGlobalParams(AkPlay, params, &g.patch.chain[0]);
    check(n > 0 && std::string(atticKind(AkPlay).params[params[0]].id) == "global_play", "LOAD in GLOBAL PLAY's place, PLAY's first value");
    e.action(Action::Enter);
    check(g.loading && !g.loadFolder && g.loadShelf == 1 && g.loadEntry == 1, "LOAD opens on the module's own sample");
    { AudioStats st; Canvas c(1024, 768); drawUI(c, e, st); g.loadFolder = true; drawUI(c, e, st); g.loadFolder = false; }
    const uint64_t rev = g.revision, heard = g.audition;
    e.action(Action::Up);
    check(g.patch.chain[0].source == "/x/FIELD/RAIN/a.wav" && g.revision == rev && g.audition != heard, "the sample under the cursor heard, no step of the undo history");
    e.action(Action::Home);
    check(g.loading && g.loadFolder && g.patch.chain[0].source == "/x/FIELD/RAIN/b.wav", "R2: the folders, its own sample again");
    e.action(Action::Left);
    check(g.loadShelf == 0, "LEFT: the group before, NONE");
    e.action(Action::Enter);
    check(!g.loading && g.patch.chain[0].source.empty() && g.revision != rev && e.noticeDetail == "NO SAMPLE", "NONE: no sample, kept");
    undo(e);
    check(g.patch.chain[0].source == "/x/FIELD/RAIN/b.wav", "undo: the sample back");
    g.row = 0; g.focus = 0;
    e.action(Action::Enter); e.action(Action::Right);
    check(g.loading && g.patch.chain[0].source == "/x/FIELD/WIND/c.wav", "RIGHT among the samples: the next folder's first");
    e.action(Action::RandomizeColumn);
    check(g.loading && !e.atticDrawing, "X held while LOAD is open: nothing drawn");
    e.action(Action::Back);
    check(!g.loading && g.patch.chain[0].source == "/x/FIELD/RAIN/b.wav", "L2 closes LOAD: the sample it had");
    e.action(Action::Enter); e.action(Action::Down); e.action(Action::Enter);
    check(!g.loading && g.patch.chain[0].source == "/x/FIELD/RAIN/b.wav", "ENTER on the last: kept");
    atticSetShelfLister(nullptr);
    // RECORD: a button (ENTER on and off), one PLAY at a time; the take what reaches PLAY
    {
      const auto &pd = atticKind(AkPlay);
      const int ri = atticParamIndex(pd, "record"), rs = atticSlot(pd, ri);
      g.patch.chain.push_back(atticDefaultProcessor(AkPlay)); ++g.revision;
      int f = -1;
      { int ps[64]; const int pn = atticGlobalParams(AkPlay, ps, &g.patch.chain[0]); for (int k = 0; k < pn; ++k) if (ps[k] == ri) f = k; }
      check(f >= 0, "RECORD in PLAY's strip");
      g.patch.chain[1].v[size_t(rs)] = 1;
      g.selected = 0; g.row = 0; g.focus = f;
      const uint64_t asked = g.takeAsk;
      e.action(Action::Enter);
      check(g.patch.chain[0].v[size_t(rs)] > 0.5f && g.patch.chain[1].v[size_t(rs)] < 0.5f && g.takeAsk == asked + 1 && g.takeIndex == 0 && e.noticeDetail == "RECORDING", "ENTER on RECORD: a take, the other PLAY's ended");
      { AudioStats st; Canvas c(1024, 768); drawUI(c, e, st); }
      e.action(Action::Enter);
      check(g.patch.chain[0].v[size_t(rs)] < 0.5f && g.takeAsk == asked + 1 && e.noticeDetail == "STOPPED", "again: stopped");
      AtticPatch p; p.chain.push_back(atticDefaultProcessor(AkGen)); p.chain.push_back(atticDefaultProcessor(AkPlay));
      p.chain[1].v[size_t(rs)] = 1;
      AtticEngine en; en.prepare(44100, 2); en.setPatch(p);
      atticTakeArm(1);
      check(atticTakeArmed() && !atticTakeFull(), "a take armed");
      std::vector<float> L(256), R(256); float *io[2] = {L.data(), R.data()};
      for (int b = 0; b < 60; ++b) { std::fill(L.begin(), L.end(), 0.f); std::fill(R.begin(), R.end(), 0.f); en.process(io, 256); }
      check(atticTakeSeconds() > 0.3f, "PLAY with RECORD on writes the take");
      for (int b = 0; b < 400; ++b) en.process(io, 256);
      check(atticTakeFull(), "a take stops when it is full");
      int rate = 0; const auto take = atticTakeCollect(rate);
      check(rate == 44100 && take.size() % 2 == 0 && take.size() >= size_t(44100) * 2 && !atticTakeArmed(), "collected: stereo, at the engine's rate, the take disarmed");
      bool finite = true; for (float x : take) finite = finite && std::isfinite(x);
      check(finite, "the take is finite");
    }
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
    e.attic->morphFromSnap = 2;e.attic->morphToSnap = 6;e.attic->morphProgress = .4f;shot("snapshots-morph");e.attic->morphProgress = -1;
    e.action(Action::Session);check(e.page == Page::AtticSessions, "SHIFT + bottom-middle: SESSIONS");shot("sessions");
    e.action(Action::Enter);check(e.page == Page::AtticSettings, "ENTER: SETTINGS");shot("settings");
    e.attic->settingsTab = AtbMorph;e.attic->morph = 8;e.notice.clear();shot("settings-morph");
    e.attic->morphField = AtticMorphGlideRow;e.attic->pitchGlide = true;shot("settings-glide");e.attic->morphField = 0;e.attic->pitchGlide = false;
    { SpeakerPresence there; there.outbox = true; e.speakerMap = speakerResolve(e.attic->speakers, there); }
    e.attic->settingsTab = AtbSpeakers;e.attic->outboxField = 2;e.notice.clear();shot("settings-speakers");
    e.attic->settingsTab = AtbReverb;e.attic->reverbField = 0;e.notice.clear();shot("settings-reverb");
    e.attic->settingsTab = AtbSession;e.attic->settingsField = 1;e.notice.clear();shot("settings-routing");e.speakerMap = SpeakerMap{};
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
    for (int rec : {int(ArDist), int(ArCrush), int(ArFilter), int(ArShift), int(ArFreeze), int(ArRings), int(ArWarps), int(ArXr), int(ArMelt), int(ArMince), int(ArVibra), int(Ar914), int(ArPlaits), int(ArSyncla), int(ArGendyn)}) {
      const AtticPatch keep = e.attic->patch; int kk = rec; AtticPatch cp = atticDrawPatch(kk, 23);
      const int want = rec == ArPlaits ? AkPlaits : rec == ArSyncla ? AkSyncla : rec == ArGendyn ? AkGendyn : rec == Ar914 ? Ak914 : rec == ArDist ? AkDist : rec == ArCrush ? AkCrush : AkFilter + (rec - ArFilter) / 2;
      std::string nm = atticKindName(want); for (auto &ch : nm) ch = char(std::tolower(ch));
      for (size_t i = 0; i < cp.chain.size(); ++i) if (cp.chain[i].kind == want) { e.attic->patch = cp; e.attic->selected = int(i); e.attic->focus = int(i); }
      e.attic->row = 0; shot((nm + "-global").c_str()); e.attic->row = 1; shot((nm + "-unit").c_str()); e.attic->row = -1; shot((nm + "-chain").c_str());
      e.attic->picking = true; e.attic->pickAdd = true; e.attic->pickItem = want; shot((nm + "-picker").c_str()); e.attic->picking = false;
      e.attic->patch = keep;
    }
    { const AtticPatch keep = e.attic->patch; atticDrawStick(e.attic->patch, 7); atticStickTo(e.attic->patch, .5f); e.notice.clear();
      for (int k = 0; k < int(keep.chain.size()); ++k) { e.attic->selected = k; shot(("stick-" + std::to_string(k + 1)).c_str()); } e.attic->patch = keep; }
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
