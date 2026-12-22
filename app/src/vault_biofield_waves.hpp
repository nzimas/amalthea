#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// The Biofield's wavetables in memory: 4 MB, made once, shared by every one of its engines.
#include "vault_biofield.hpp"
#include <cstdint>
namespace amalthea {
constexpr int BloWave = 254;   // 128 samples, 64, 32, 16, 8, 4, 2
struct BiofieldWaves { int16_t wave[BloTables][64][BloWave]; BiofieldWaves(); };
const BiofieldWaves &biofieldWaves();
} // namespace amalthea
