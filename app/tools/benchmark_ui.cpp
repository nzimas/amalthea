// SPDX-License-Identifier: GPL-3.0-or-later
// What ATTIC's screens cost to draw (docs/LOOK.md): each page over and over, its middle time in milliseconds. It uses
// only what builds before the REFINED look had too, so the same file times the old drawing in an old checkout.
// benchmark_ui [folder]: writes each page there as a PPM. For a computer, not the Brick.
#include "core.hpp"
#include "attic.hpp"
#include "speakers.hpp"
#include "ui.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>
using namespace amalthea;
int main(int argc, char **argv) {
  Editor e;
  e.openAttic();
  auto &g = *e.attic;
  e.notice.clear();
  SpeakerPresence there;
  there.btAddress[0] = "A"; there.btName[0] = "ONE";
  e.speakerMap = speakerResolve(g.speakers, there);
  Canvas c(1024, 768);
  double worst = 0;
  auto time = [&](const char *name) {
    drawAtticUI(c, e);   // (the glyphs worked out: once a run, not a frame)
    std::vector<double> t;
    for (int i = 0; i < 300; ++i) {
      for (size_t u = 0; u < g.live.size(); ++u) for (size_t k = 0; k < 2; ++k) g.live[u][k] += .01f * std::sin(float(i) + float(u));
      const auto a = std::chrono::steady_clock::now();
      drawAtticUI(c, e);
      t.push_back(std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - a).count());
    }
    std::sort(t.begin(), t.end());
    worst = std::max(worst, t[t.size() / 2]);
    std::printf("%-14s %7.3f ms\n", name, t[t.size() / 2]);
    if (argc > 1) writePPM(c, std::string(argv[1]) + "/" + name + ".ppm");
  };
  // the fullest patch of a hundred
  size_t most = 0;
  for (uint32_t sd = 1; sd <= 100; ++sd) {
    int recipe = -1;
    const auto p = atticDrawPatch(recipe, sd);
    const size_t n = p.chain.size() * 20 + p.mods.size() * 10 + p.wires.size();
    if (n > most) { most = n; g.patch = p; g.recipe = recipe; }
  }
  for (size_t m = 0; m < g.modNow.size(); ++m) { g.modNow[m] = .5f; for (size_t i = 0; i < g.trace[m].size(); ++i) g.trace[m][i] = .5f + .5f * std::sin(float(i) * .3f + float(m)); }
  g.playing = true;
  e.page = Page::AtticChain; g.selected = 0;
  g.row = -1; time("chain");
  g.row = 1; time("unit");
  g.moduleOpen = true; time("level"); g.moduleOpen = false;
  g.picking = true; time("picker"); g.picking = false;
  e.page = Page::AtticMods; time("modulators");
  for (auto &s : g.snap) s = std::make_shared<AtticState>(g);
  e.page = Page::AtticSnapshots; time("snapshots");
  g.morphFromSnap = 2; g.morphToSnap = 13; g.morphProgress = .4f; time("morphing"); g.morphProgress = -1;
  e.page = Page::AtticSessions; time("sessions");
  e.page = Page::AtticSettings;
  const char *tabs[] = {"setup", "morph", "reverb", "speakers"};
  for (int t = 0; t < int(AtticSettingsTabs); ++t) { g.settingsTab = t; time(t < 4 ? tabs[t] : "tab"); }
  std::printf("the slowest    %7.3f ms\n", worst);
}
