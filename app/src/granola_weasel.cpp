// WEASEL on a GRANOLA track (granola.hpp, weasel.h): a parameter's steps, its bar and text, the draws.
#include "granola.hpp"
#include <algorithm>
namespace amalthea {

void granolaWslStep(wsl_patch_t &p, int param, int dir) {
  if (param < 0 || param >= WSL_NPARAM) return;
  const int steps = wsl_param_steps(param);
  // a stepped choice one at a time (to its ends); a continuous one 2% a click
  p.v[param] = int16_t(std::clamp(int(p.v[param]) + dir * (steps ? 1 : 20), 0, wsl_param_max(param)));
}
float granolaWslBar(const wsl_patch_t &p, int param) {
  if (param < 0 || param >= WSL_NPARAM) return 0;
  const int max = wsl_param_max(param);
  return max > 0 ? std::clamp(float(p.v[param]) / float(max), 0.f, 1.f) : 0.f;
}
std::string granolaWslValue(const wsl_patch_t &p, int param) {
  char b[40];
  wsl_param_text(&p, param, param >= 0 && param < WSL_NPARAM ? p.v[param] : 0, b, int(sizeof b));
  return b;
}
int granolaWslDestOfParam(int param) {
  for (int m = 0; m < WSL_MACROS; ++m) {
    int moved = -1;
    switch (wsl_macro_dst(m)) {
    case WD_TIMBRE: moved = WP_TIMBRE; break;
    case WD_FM: moved = WP_FM; break;
    case WD_SYMMETRY: moved = WP_SYMMETRY; break;
    case WD_MODRATE: moved = WP_MRATE; break;
    case WD_GATE1: moved = WP_G1OPEN; break;
    case WD_GATE2: moved = WP_G2OPEN; break;
    case WD_SPEED: moved = WP_SPEED; break;
    case WD_POSITION: moved = WP_POSITION; break;
    case WD_SMEAR: moved = WP_SMEAR; break;
    }
    if (moved == param) return GdPosition + m;
  }
  return -1;
}
uint32_t granolaWslColour(int module) {
  // PRINCIPAL, MODULATOR, GATES, REELS, ENVELOPES, RANDOM, SEQUENCER, SPACE
  static const uint32_t col[WSL_MODULES] = {0xf2b25c, 0xe0784c, 0xf0d070, 0x8fc9a8, 0xd9a0c8, 0xb48cf0, 0x7fb0e0, 0x5cd0c8};
  return col[std::clamp(module, 0, WSL_MODULES - 1)];
}

void granolaWslDraw(GranolaTrackState &t, uint32_t seed, int fam) {
  wsl_draw(&t.wsl, seed, fam);
  t.wslSeed = seed ? seed : 1;
  ++t.wslTrim;
  t.name = wsl_family_name(t.wsl.family);
  t.reverb = std::clamp(t.wsl.space / 1000.f, 0.f, 1.f);   // the recipe's SPACE: GRANOLA's REVERB
}
// (a module or the pins drawn anew is a new patch too: its level is found again)
void granolaWslDrawModule(GranolaTrackState &t, int module, uint32_t seed) {
  wsl_draw_module(&t.wsl, std::clamp(module, 0, WSL_MODULES - 1), seed);
  ++t.wslTrim;
}
void granolaWslDrawPins(GranolaTrackState &t, uint32_t seed) {
  wsl_draw_pins(&t.wsl, seed);
  ++t.wslTrim;
}
} // namespace amalthea
