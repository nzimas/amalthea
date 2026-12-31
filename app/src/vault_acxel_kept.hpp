#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// What every ACXEL there is shares while one of them is there: its preset waves, each in several sizes for higher and higher notes, and the sounds of its own.
#include "vault_acxel.hpp"
#include <array>
namespace amalthea {
constexpr int AxBitsWave = 10, AxPointsWave = 1 << AxBitsWave, AxLevels = 7;   // sizes: a harmonic number up to 64, 32, 16 .. 1
struct AxKept {
  std::vector<float> waves;                                             // AxWaves * AxLevels, a point more each (its first again)
  std::array<std::shared_ptr<const VaultSound>, AxModels> model;
  const float *wave(int w, int size) const { return waves.data() + size_t(w * AxLevels + size) * (AxPointsWave + 1); }
};
std::shared_ptr<const AxKept> axKept();                                 // made when first asked for: never on the audio thread
inline int axLevelFor(float hz) { int s = 0; for (float top = 64 * hz; s < AxLevels - 1 && top > 20000; top *= .5f) ++s; return s; }
void axDrawWave(const float *points, int size, float *out);             // the drawn wave, one size of it
void axPresetPoints(int wave, float *out32);                            // a preset as the Grapher shows it, 0 .. 1
const char *axWaveName(int wave);
} // namespace amalthea
