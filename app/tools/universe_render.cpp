// SPDX-License-Identifier: GPL-3.0-or-later
// UNIVERSE on the Mac. costs: every module's time for a second of sound. check [from to seconds draws]: recipes drawn,
// played and measured, a line each. wav RECIPE SEED SECONDS FILE: one to listen to.
#include "../src/core.hpp"
#include "../src/ui.hpp"
#include "../src/universe_dsp.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <string>
using namespace amalthea;
int main(int argc, char **argv) {
  const std::string what = argc > 1 ? argv[1] : "";
  if (what == "costs") { for (int k = 1; k < UniKinds; ++k) std::printf("%d %s %.6f\n", k, uniKind(k).name, uniMeasureKind(k)); return 0; }
  if (what == "names") { int bad = 0; for (int k = 0; k < uniRecipes(); ++k) { const auto why = uniRecipeCheck(k); if (!why.empty()) { std::printf("%d %s:%s\n", k, uniRecipeName(k), why.c_str()); ++bad; } } std::printf("%d recipes, %d with names not there\n", uniRecipes(), bad); return bad != 0; }
  if (what == "check") {
    const int from = argc > 2 ? std::atoi(argv[2]) : 0, to = argc > 3 ? std::min(uniRecipes(), std::atoi(argv[3])) : uniRecipes(); const double sec = argc > 4 ? std::atof(argv[4]) : 20; const int draws = argc > 5 ? std::atoi(argv[5]) : 2; const bool seat = argc > 6; int bad = 0;
    for (int k = from; k < to; ++k) for (int s = 0; s < draws; ++s) { int r = k; const auto p = uniDraw(r, uint32_t(k * 131 + s * 7 + 1), seat ? uniSeatLimits : UniLimits{}); const auto h = uniRenderOffline(p, sec, nullptr); const char *flag = h.bad ? "BAD" : h.rms < .01f ? "QUIET" : h.loudest < .03f ? "FAINT" : h.bright > .9f ? "HARSH" : h.change < .25f ? "STILL" : ""; bad += *flag != 0; std::printf("%3d.%d %-30.30s mods %2zu cables %2zu cost %.2f cpu %.4f rms %.3f peak %.2f low %.3f high %.3f move %.2f bright %.2f %s\n", k, s, uniRecipeName(k), p.mod.size(), p.cable.size(), double(uniPatchCost(p)), h.cpu, double(h.rms), double(h.peak), double(h.quietest), double(h.loudest), double(h.change), double(h.bright), flag); std::fflush(stdout); }
    std::printf("%d to look at\n", bad); return 0;
  }
  if (what == "grow") {   // a patch put together by hand, step by step: SEED STEPS
    const uint32_t seed = uint32_t(argc > 2 ? std::atoi(argv[2]) : 1); const int steps = argc > 3 ? std::atoi(argv[3]) : 16; int r = -1, at = 0; UniPatch p = uniEmpty(r, seed * 7001, {}); std::printf("behind it: %s\n", uniRecipeName(r)); double worst = 0;
    for (int j = 0; j < steps; ++j) { if (j < 2 || j % 2 == 0) { if (uniAdd(p, at, seed * 37 + uint32_t(j), {}, at)) std::printf("+ %s\n", uniKind(p.mod[size_t(at)].kind).name); } UniCable c; std::vector<UniCable> went; const auto t = std::clock(); const bool ok = uniCableAdd(p, seed * 211 + uint32_t(j), {}, c, &went); worst = std::max(worst, double(std::clock() - t) / CLOCKS_PER_SEC); if (!ok) { std::puts("  nothing to connect"); continue; } std::printf("  %2zu  %s", p.cable.size(), uniCableName(p, c).c_str()); for (auto &q : went) std::printf("   (now %s)", uniCableName(p, q).c_str()); std::printf("   bare %.1f voices %d\n", double(uniBareness(p)), uniVoices(p)); }
    std::printf("slowest step %.1f ms\n", worst * 1000); return 0;
  }
  if (what == "wav" && argc > 5) {
    int r = std::atoi(argv[2]); const auto p = uniDraw(r, uint32_t(std::atoi(argv[3])), {}); std::vector<float> x; uniRenderOffline(p, std::atof(argv[4]), &x); FILE *f = std::fopen(argv[5], "wb"); if (!f) return 1; const uint32_t n = uint32_t(x.size() * 2); auto u4 = [&](uint32_t v) { std::fwrite(&v, 4, 1, f); }; auto u2 = [&](uint16_t v) { std::fwrite(&v, 2, 1, f); };
    std::fwrite("RIFF", 4, 1, f); u4(36 + n); std::fwrite("WAVEfmt ", 8, 1, f); u4(16); u2(1); u2(2); u4(44100); u4(176400); u2(4); u2(16); std::fwrite("data", 4, 1, f); u4(n); for (float v : x) u2(uint16_t(int16_t(v * 32767))); std::fclose(f); for (auto &m : p.mod) std::printf("%s ", uniKind(m.kind).name); std::printf("\n"); return 0;
  }
  if (what == "screens" && argc > 2) {   // the rack as it looks: DIR [recipe seed [speakers]]
    Editor e; e.splash = false; e.page = Page::Appliances; const int there = argc > 5 ? std::clamp(std::atoi(argv[5]), 2, 8) : 2; e.speakerMap.present = uint16_t((1 << there) - 1); speakerPublish(speakerRoute(e.speakerMap)); UniLimits lim; lim.speakers = there; e.openUniverse(); auto &g = *e.universe; if (argc > 3) { int r = std::atoi(argv[3]); g.patch = uniDraw(r, uint32_t(argc > 4 ? std::atoi(argv[4]) : 1), lim); for (auto &m : g.patch.mod) m.uid = 0; uniNumber(g); }
    UniverseAudio a; a.activate(true); a.submit(g); a.transport(true, .8f); std::vector<float> b(512), ch(256 * SpeakerChannels); for (int k = 0; k < 1500; ++k) a.render(b.data(), 256, ch.data()); a.report(g); g.playing = true;
    Canvas c(1024, 768); AudioStats st; int shot = 0; auto snap = [&](const char *name) { for (int k = 0; k < 30; ++k) drawUI(c, e, st); const std::string path = std::string(argv[2]) + "/" + std::to_string(shot++) + "-" + name + ".ppm"; FILE *f = std::fopen(path.c_str(), "wb"); if (!f) return; std::fprintf(f, "P6\n1024 768\n255\n"); for (uint32_t q : c.pixels) { const uint8_t w[3] = {uint8_t(q >> 16), uint8_t(q >> 8), uint8_t(q)}; std::fwrite(w, 1, 3, f); } std::fclose(f); };
    snap("left"); for (int k = 0; k < 4; ++k) { e.shift = true; e.action(Action::Right); e.shift = false; } snap("along"); { const auto keep = g.patch; uniStickDraw(g.patch, 5); uniStickTo(g.patch, .45f); e.notice.clear(); snap("stick"); e.universeStickBig = true; snap("stick-turned"); e.universeStickBig = false; g.patch = keep; } e.shift = true; e.action(Action::Down); e.shift = false; e.notice.clear(); snap("below"); e.action(Action::Right); snap("turn"); e.notice.clear();
    e.shift2 = true; e.action(Action::Right); e.shift2 = false; a.submit(g); snap("cable"); e.notice.clear(); g.cables = 2; g.selected = int(g.patch.mod.size()) - 1; for (size_t k = 0; k < g.patch.mod.size(); ++k) if (g.patch.mod[k].kind == UkOut) g.selected = int(k); snap("out"); g.cables = 0;
    e.action(Action::Patterns); for (int k = 0; k < 5; ++k) { e.action(Action::SavePattern); e.action(Action::Right); } e.notice.clear(); snap("snapshots"); e.action(Action::Mixer); snap("settings"); e.action(Action::Session); snap("sessions"); Editor h; h.splash = false; h.page = Page::Appliances; h.applianceItem = 11; h.appliancesShown = ~0u; for (int k = 0; k < 60; ++k) drawUI(c, h, st); std::swap(e, h); snap("home"); e.openParliament(); e.action(Action::Enter); for (int k = 0; k < 6; ++k) e.action(Action::Right); snap("chooser"); return 0;
  }
  std::puts("universe_render screens DIR [recipe seed [speakers]] | costs | names | grow [seed steps] | check [from to seconds draws [seat]] | wav recipe seed seconds file"); return 2;
}
