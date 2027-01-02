// SPDX-License-Identifier: GPL-3.0-or-later
// The MASK1's core alone (src/mask1_core.hpp), to hold against the instrument's own program (docs/MASK1.md).
// usage: mask1_check VOICE64 NOTE VELOCITY HOLD_BLOCKS BLOCKS VOICE SETTLE PHASE2 OUT.f32 [WHEEL]   -> stereo floats, 1.0 the converter's most
#include "../src/mask1_core.hpp"
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <vector>
using namespace amalthea;
int main(int n, char **a) {
  if (n < 10) return 2;
  uint8_t b[64]; FILE *f = std::fopen(a[1], "rb"); if (!f || std::fread(b, 1, 64, f) != 64) return 1; std::fclose(f);
  auto m = std::make_unique<Mask1Core>(); M1Patch p; mask1Read(p, b); m->patch(p); m->exact(uint32_t(std::strtoul(a[8], nullptr, 0)));
  const int hold = std::atoi(a[4]), blocks = std::atoi(a[5]), voice = std::atoi(a[6]), settle = std::atoi(a[7]); float l[M1Block], r[M1Block]; std::vector<float> out; if (n > 10) m->wheel(float(std::atof(a[10])));
  for (int k = 0; k < settle; ++k) m->render(l, r);
  m->on(voice, std::atoi(a[2]), float(std::atoi(a[3])) / 127);
  for (int k = 0; k < blocks; ++k) { if (k == hold) m->off(voice); m->render(l, r); for (int i = 0; i < M1Block; ++i) { out.push_back(l[i]); out.push_back(r[i]); } }
  f = std::fopen(a[9], "wb"); std::fwrite(out.data(), 4, out.size(), f); std::fclose(f); return 0;
}
