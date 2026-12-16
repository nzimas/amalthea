// LYRA's recipe levels: renders every recipe (src/lyra_recipes.inc) for twelve seconds and prints the VOLUME knob
// that brings its last eight to -17 dB RMS, one a line, for tools/lyra_recipes.py to read (tools/lyra_volumes.txt).
// Run it, regenerate, run it again: the limiter bends the louder ones, so the second pass lands them.
//
//   c++ -std=c++17 -O2 -Isrc tools/lyra_level.cpp src/lyra.cpp src/lyra_dsp.cpp -o /tmp/lyra_level
//   /tmp/lyra_level > tools/lyra_volumes.txt && python3 tools/lyra_recipes.py > src/lyra_recipes.inc
#include "lyra.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
using namespace amalthea;
int main() {
  LyraVoice voice;float buf[512];
  for (int k = 0; k < lyraRecipes(); ++k) {
    LyraPatch p;lyraRecipe(p, k);voice.reset(1);
    double sum = 0;long n = 0;
    for (int b = 0; b < 44100 * 12 / 256; ++b) {
      LyraCtx c;c.scaleMask = 0xAB5;c.tempo = 120;
      voice.render(p, c, buf, 256);
      if (b > 44100 * 4 / 256) for (float x : buf) { sum += double(x) * x;++n; }
    }
    const double rms = 10 * std::log10(sum / double(n) + 1e-20);
    const double gain = double(p.v[LvVolume]) * p.v[LvVolume] * std::pow(10., (-17 - rms) / 20);   // (VOLUME is its knob squared)
    std::printf("%.4f\n", std::sqrt(std::clamp(gain, .0004, 1.)));
  }
}
