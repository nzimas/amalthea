// SPDX-License-Identifier: GPL-3.0-or-later
// ATTIC's recipe book (src/attic_recipe_book.inc): every recipe read, drawn, heard and in budget; draws that do not repeat
// themselves; variations that stay in time. Each recipe is listened to, so the work is shared out: attic_book_tests SHARD SHARDS.
#include "attic.hpp"
#include "attic_recipes.hpp"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <set>
#include <string>
#include <vector>
using namespace amalthea;
static void check(bool b, const std::string &m) { if (!b) { fprintf(stderr, "FAIL: %s\n", m.c_str()); exit(1); } }
int main(int argc, char **argv) {
  const int shards = argc > 2 ? std::max(1, std::atoi(argv[2])) : 1, shard = argc > 2 ? std::atoi(argv[1]) : 0;
  // ---- the recipe book: every recipe can be read, has a name of its own, and draws a patch that is heard, in budget
  {
    std::set<std::string> names;
    for (int k = 0; k < AtticRecipes; ++k) check(names.insert(atticRecipeName(k)).second, std::string("the book: a name twice, ") + atticRecipeName(k));
    int drawn = 0, heard = 0; std::string faint;
    for (int k = ArBook; k < AtticRecipes; ++k) {
      check(atticRecipeReads(k), std::string("the book: a score that cannot be read, ") + atticRecipeName(k));
      if (k % shards != shard || !atticRecipeReady(k)) continue;   // (sounds from the card)
      int kk = k; const AtticPatch p = atticDrawPatch(kk, uint32_t(k) * 2654435761u);
      check(kk == k && !p.chain.empty() && atticIsSource(p.chain[0].kind), std::string(atticRecipeName(k)) + ": starts from a source");
      check(atticCost(p, 8) <= atticCostBudget * 1.001f, std::string(atticRecipeName(k)) + ": in budget");
      check(int(p.mods.size()) <= AtticModsMax && int(p.wires.size()) <= AtticWiresMax && int(p.chain.size()) <= AtticChainMax, std::string(atticRecipeName(k)) + ": within the patch's bounds");
      for (const auto &w : p.wires) check(w.source >= 0 && size_t(w.source) < p.mods.size() && w.target >= 0 && size_t(w.target) < (w.toMod ? p.mods.size() : p.chain.size()), std::string(atticRecipeName(k)) + ": its wires lead somewhere");
      float rms, peak; atticMeasure(p, rms, peak, 6);
      if (rms <= -45 && peak <= -20) atticMeasure(p, rms, peak, 8);   // (its strikes fall by chance: heard out once more)
      ++drawn;
      if (rms > -45 || peak > -20) ++heard;   // (the last two seconds on the whole, or its strikes)
      else faint += std::string(" ") + atticRecipeName(k);
    }
    check(heard * 100 >= drawn * 97, "the book: heard (" + std::to_string(heard) + " of " + std::to_string(drawn) + "; faint:" + faint + ")");
  }
  if (shard == 0)
  // ---- SHIFT + X again and again: no recipe twice in a row of draws, few drones, every module within reach
  {
    AtticPast past; std::set<int> kinds; int drones = 0, same = 0, run = 0;
    const int draws = 60;
    for (int n = 0; n < draws; ++n) {
      int rec = -1; const AtticPatch p = atticDrawPatch(rec, uint32_t(n + 1) * 40503u, {}, past);
      for (int k : past.recipes) same += k == rec;
      drones += atticRecipeFamily(rec) == AfDrones;
      const auto was = past.kinds; past.kinds.clear();
      for (const auto &q : p.chain) { kinds.insert(q.kind); past.kinds.push_back(q.kind); }
      run += was == past.kinds;
      past.recipes.push_back(rec); if (past.recipes.size() > AtticPastRecipes) past.recipes.erase(past.recipes.begin());
    }
    check(same == 0, "SHIFT + X: a recipe of late came back (" + std::to_string(same) + ")");
    check(run <= 1, "SHIFT + X: the same modules twice running (" + std::to_string(run) + ")");
    check(drones <= draws / 6, "SHIFT + X: too many drones (" + std::to_string(drones) + ")");
    check(kinds.size() >= 18, "SHIFT + X: many modules (" + std::to_string(kinds.size()) + ")");
  }
  if (shard == shards - 1)
  // ---- a variation of a figure stays in time and in tune: its clocks and the depths of its notes as they were
  {
    int figures = 0;
    for (int k = ArBook; k < AtticRecipes && figures < 12; ++k) {
      if (atticRecipeFamily(k) != AfLines) continue;
      int kk = k; const AtticPatch p = atticDrawPatch(kk, uint32_t(k) * 31u), v = atticVary(p, kk, 77);
      const int rate = atticSlot(atticModKindDef(AmSteps), atticParamIndex(atticModKindDef(AmSteps), "rate"));
      for (size_t i = 0; i < p.wires.size() && i < v.wires.size(); ++i) {
        const auto &w = p.wires[i];
        if (w.toMod || p.mods[size_t(w.source)].kind != AmSteps || !atticIsSource(p.chain[size_t(w.target)].kind)) continue;
        const int kind = p.chain[size_t(w.target)].kind, at = atticSlot(atticKind(kind), atticParamIndex(atticKind(kind), kind == AkGen ? "freq_" : "pitch_"));
        if (w.slot < at || w.slot >= at + atticKind(kind).units) continue;
        check(v.wires[i].scale == w.scale && v.mods[size_t(w.source)].v[size_t(rate)] == p.mods[size_t(w.source)].v[size_t(rate)], std::string(atticRecipeName(k)) + ": varied, in time and in tune");
        ++figures; break;
      }
    }
    check(figures >= 8, "the book: figures of notes (" + std::to_string(figures) + ")");
  }
  std::puts("attic book: ok");
  return 0;
}
