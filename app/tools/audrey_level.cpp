// AUDREY's recipe levels: renders every recipe (src/audrey_recipes.inc) for twelve seconds and prints the VOLUME knob
// that brings its last eight to -17 dB RMS, one a line, for tools/audrey_recipes.py to read (tools/audrey_volumes.txt).
// Run it, regenerate, run it again: the limiter bends the louder ones, so the second pass lands them.
//
//   c++ -std=c++17 -O2 -Isrc tools/audrey_level.cpp src/audrey.cpp src/audrey_dsp.cpp -o /tmp/audrey_level
//   /tmp/audrey_level > tools/audrey_volumes.txt && python3 tools/audrey_recipes.py > src/audrey_recipes.inc
#include "audrey.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
using namespace amalthea;
int main() {
  AudreyVoice voice;float buf[512];
  for (int k = 0; k < audreyRecipes(); ++k) {
    AudreyPatch p;audreyRecipe(p, k);voice.reset(1);AudreyCtx c;c.scaleMask = 0xAB5;
    double sum = 0;long n = 0;
    for (int b = 0; b < 44100 * 12 / 256; ++b) {
      voice.render(p, c, buf, 256);
      if (b > 44100 * 4 / 256) for (float x : buf) { sum += double(x) * x;++n; }
    }
    const double rms = 10 * std::log10(sum / double(n) + 1e-20);
    const double level = audreyVolume(p.v[AvVolume]) * std::pow(10., (-17 - rms) / 20);
    std::printf("%.4f\n", std::sqrt(std::clamp(level, .02, 1.)));
  }
}
