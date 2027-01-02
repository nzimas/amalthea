#pragma once
// THRIFTY as a SOURCE of GRANOLA (docs/GRANOLA.md): the voice a track has. The kit is DRUMATIC's (thrifty.hpp), whole.
#include "granola.hpp"
#include "thrifty.hpp"
namespace amalthea {
struct GranolaThriftyCtx { double tempo = 120, beat = 0; bool running = true; int transpose = 0, root = 0, scale = 0; std::array<float, GranolaThriftyDests> macro{}; ThriftyStick stick{}; };
// It keeps GRANOLA's clock: a step of each loop is a sixteenth, by CLOCK.
class GranolaThriftyVoice {
 public:
  void reset(uint32_t strikes = 0);
  void render(const ThriftyPatch &, const GranolaThriftyCtx &, float *out, int n);   // n stereo frames at 44.1 kHz, up to 256
  const ThriftyView &view() const { return voice.view; }
 private:
  ThriftyVoice voice; double given = -1, tempo = 0; long long clock = 0;
};
} // namespace amalthea
