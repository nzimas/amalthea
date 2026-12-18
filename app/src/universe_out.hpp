#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// UNIVERSE's two modules the engine itself looks into: OUTPUT (what is heard) and SCOPE (what its screen shows).
#include "universe_mod.hpp"
namespace amalthea {
namespace uni {
struct Output final : Mod { alignas(16) float l[N]{}, r2[N]{}, d[UniSpeakers][N]{}; float z[2]{}, zd[UniSpeakers]{}, g = 0; uint8_t direct = 0;   // (direct: which speakers have a cable of their own)
  void run() override; };
struct Scope final : Mod { std::array<float, 96> now{}, shown{}; int at = 0, since = 0; float c = 0, was = 0; void run() override; };
} // namespace uni
} // namespace amalthea
