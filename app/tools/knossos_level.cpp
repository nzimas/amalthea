// KNOSSOS's recipe levels: renders every recipe (src/knossos_recipes.inc) for sixteen seconds with three sets of voltages
// and prints its name and the VOLUME knob that brings it to -17 dB RMS, its peaks kept under -1 dB (a sparse kick is all
// peak), for tools/knossos_recipes.py to read. -v: what each measures instead.
//
//   c++ -std=c++17 -O2 -Isrc tools/knossos_level.cpp src/knossos.cpp src/knossos_dsp.cpp -o /tmp/knossos_level
//   /tmp/knossos_level > /tmp/v.txt && mv /tmp/v.txt tools/knossos_volumes.txt && python3 tools/knossos_recipes.py
#include "knossos.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <thread>
#include <vector>
using namespace amalthea;
static void some(bool tell, int from, int by, std::vector<std::string> &lines) {
  KnossosVoice voice;float buf[512];
  for (int k = from; k < knossosRecipes(); k += by) {
    double sum = 0, hf = 0, quiet = 0, worst = 1e9;long n = 0, hits = 0;std::vector<float> peaks;float last = 0;double vol = 0;
    for (uint32_t seed = 1; seed <= 3; ++seed) {
      KnossosPatch p;knossosRecipe(p, k, seed * 7919);vol = p.v[KnVolume];voice.reset(seed);
      double mine = 0, run = 0;float eg = 0;
      for (int b = 0; b < 44100 * 16 / 256; ++b) {
        KnossosCtx c;c.scaleMask = 0xAB5;c.tempo = 120;c.beat = b * 256. * 2 / 44100;
        voice.render(p, c, buf, 256);float top = 0;
        for (int f = 0; f < 512; f += 2) { const double l = buf[f], r = buf[f + 1], e = (l * l + r * r) / 2;sum += e;mine += e;++n;hf += (l - last) * (l - last);last = float(l);top = std::max({top, std::fabs(buf[f]), std::fabs(buf[f + 1])}); }
        peaks.push_back(top);run = top < .003f ? run + 256 / 44100. : 0;quiet = std::max(quiet, run);
        if (voice.view().eg[1] > eg + .05f) ++hits;
        eg = voice.view().eg[1];
      }
      worst = std::min(worst, 10 * std::log10(mine / (44100 * 16.) + 1e-20));
    }
    std::sort(peaks.begin(), peaks.end());
    const double rms = 10 * std::log10(sum / double(n) + 1e-20), peak = 20 * std::log10(peaks[peaks.size() * 995 / 1000] + 1e-9);
    const double gain = vol * vol * std::pow(10., std::min(-17 - rms, -1 - peak) / 20);
    char line[300];
    if (tell) std::snprintf(line, sizeof line, "%-44s rms %6.1f worst %6.1f peak %5.1f  hits/s %5.1f  centre %6.0f  silence %4.1f  vol %.2f\n", knossosRecipeName(k).c_str(), rms, worst, peak, double(hits) / 48, std::sqrt(hf / sum) * 44100 / 6.2832, quiet, std::sqrt(std::clamp(gain, .0004, 1.)));
    else std::snprintf(line, sizeof line, "%s %.4f\n", knossosRecipeName(k).c_str(), std::sqrt(std::clamp(gain, .0004, 1.)));
    lines[size_t(k)] = line;
  }
}
int main(int argc, char **argv) {
  const bool tell = argc > 1 && !std::strcmp(argv[1], "-v");
  knossosWarm();
  constexpr int Threads = 4;std::vector<std::string> lines(size_t(knossosRecipes()) + 0);std::vector<std::thread> t;
  for (int i = 0; i < Threads; ++i) t.emplace_back(some, tell, i, Threads, std::ref(lines));
  for (auto &x : t) x.join();
  for (auto &l : lines) std::fputs(l.c_str(), stdout);
}
