#pragma once
// Waves for MORPHINE in the tests: 64 tables made here (two partials, the second coming in along the table), since its own are
// not in the repository. With MORPHINE_WAVES set to a folder that has them, those.
#include "morphine.hpp"
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <thread>
#include <vector>
struct MorphineTestWaves {
  std::vector<int16_t> all;
  MorphineTestWaves() {
    if (std::getenv("MORPHINE_WAVES")) {
      while (amalthea::morphineWaves() == amalthea::MwLoading) std::this_thread::sleep_for(std::chrono::milliseconds(10));
      if (amalthea::morphineWaves() == amalthea::MwReady) return;
    }
    std::vector<int> sine(2048);
    for (int i = 0; i < 2048; ++i) sine[size_t(i)] = int(std::lround(15000 * std::sin(i * 6.283185307179586 / 2048)));
    all.resize(size_t(64) << 19);
    size_t at = 0;
    for (int w = 0; w < 64; ++w) for (int f = 0; f < 256; ++f) for (int i = 0; i < 2048; ++i) all[at++] = int16_t(sine[size_t(i)] + sine[size_t(i * (2 + w % 11) & 2047)] * f / 256);
    amalthea::morphineUseWaves(all.data());
  }
};
static const MorphineTestWaves morphineTestWaves;
