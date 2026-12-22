#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// The Synclavier II's controls by number and the laws its numbers follow (docs/VAULT.md: where each comes from, and what is not
// known). Table, recipes: vault_synclavier.cpp; sound: vault_synclavier_dsp.cpp; panel: vault_synclavier_ui.cpp.
#include "vault.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>
namespace amalthea {
constexpr int SynPartials = 4, SynHarmonics = 24, SynVoices = 32;
enum SynPart : int {   // one PARTIAL TIMBRE; four of them, one after another
  SpVDelay, SpVAttack, SpVInitial, SpVFinal, SpVPeak, SpVSustain, SpHDelay, SpHAttack, SpHInitial, SpHFinal, SpHPeak, SpHSustain,
  SpRatio, SpRatioFine, SpTrack, SpTune, SpFine, SpChorus, SpVolume, SpDecayAdjust, SpHarmonicAdjust, SpVibWave, SpVibRate, SpVibDepth, SpVibAttack,
  SpStereo, SpPan, SpPanRate, SpPanDepth, SpFrames, SpSeries, SpSplice, SpHarmonic, SpCount = SpHarmonic + SynHarmonics
};
enum SynCommon : int { ScVelVolume = SynPartials * SpCount, ScVelHarmonic, ScPressVolume, ScPressHarmonic, ScPressVibrato, ScDecay, ScPhases, ScPolyphony, ScGlide, ScGlideRate, ScChorus, ScTune, ScVolume, SynclavierParams };
static_assert(SynclavierParams <= VaultParamsMax);
constexpr int synPart(int p, int k) { return p * SpCount + k; }
enum SynTrack : int { StKey, StCarrierFixed, StModulatorFixed, StBothFixed, StTracks };
enum SynStereo : int { SsCentre, SsKeys, SsKeysBack, SsPing, SsPong, SsSine, SsSquare, SsFreeSine, SsFreeSquare, SsRandom, SsTremolo, SsFreeTremolo, SsModes };
constexpr int SynFrames = 8, SynFramePlaces = 2 * SynFrames - 1, SynSeriesCount = 18, SynVibWaves = 12, SynPhaseModes = 5;   // FRAMES: none, 1 .. 7 after the first, the same going round

// A control 0 .. 1 in the instrument's own measure.
inline float synAttackMs(float v) { return 15000 * v * v * v; }      // 0 .. 15 s
inline float synDecayMs(float v) { return 30000 * v * v * v; }       // 0 .. 30 s
inline float synDelayMs(float v) { return 10000 * v * v * v; }
inline float synSpliceMs(float v) { return 10 + 9990 * v * v * v; }
inline float synVibHz(float v) { return 50 * v * v; }
inline float synVibSemis(float v) { return 24 * v * v * v; }
inline float synChorusCents(float v) { return 100 * v * v; }
inline float synRatio(const float *v, int p) { return std::max(.004f, std::round(v[synPart(p, SpRatio)] * 31) + std::round(v[synPart(p, SpRatioFine)] * 1000) * .001f); }
int synWhole(float v, int notches);                                  // its step
// What a frame's wave is made of: coefficients 0 .. 1000 and phases 0 .. 63 of its harmonics. Frame 0 is the panel's.
void synFrame(const float *v, int partial, int frame, int *coefficient, int *phase);
int synFrameCount(const float *v, int partial, bool *round = nullptr);   // 1: no timbre frames
void synWave(const int *coefficient, const int *phase, uint8_t *out256, bool first = true);   // NED's COMPUTE.WAVE, whole number by whole number
// NED's pitch: 1024 steps an octave, 2816 is A at 440 Hz. The step rates the oscillators can have make the frequency.
double synHertz(int log, int key);
struct SynNumbers { int div = 255, add = 255; uint32_t tmc = 0xffff; };
SynNumbers synInterp(double msec, int range, int full);              // NED's COMPUTE.INTERP.NUMBERS
bool synSounds(const float *v, int partial);                         // it has a level and a wave
int synRow(int param, int d);
int synPress(int param);
void synPlace(int param, float &x, float &y);
const char *synSeriesName(int);
const std::vector<std::string> &synRecipeFaults();                    // what could not be read in the recipes (none)
} // namespace amalthea
