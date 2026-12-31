#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// The Wavestation's controls by number and its choices (docs/WAVESTATION.md). Table, draws, recipes: vault_wavestation.cpp; its sound, the
// A/D's own program on an interpreter with its three chips beneath: vault_wavestation_core.*, played by vault_wavestation_dsp.cpp;
// panel: vault_wavestation_ui.cpp. Program and waves are ROMs that the player brings (vault_rom.hpp).
#include "vault.hpp"
#include "vault_dsp.hpp"
#include <string>
#include <vector>
namespace amalthea {
enum WsWave : int {   // one WAVE; A, B, C, D one after another
  WwWave, WwSemi, WwFine, WwLevel, WwBus, WwPitchSource, WwPitchAmount, WwRamp, WwRampTime,
  WwCut, WwExcite, WwTrack, WwCutSource1, WwCutAmount1, WwCutSource2, WwCutAmount2,
  WwE0, WwT1, WwE1, WwT2, WwE2, WwT3, WwE3, WwT4, WwEVelocity,
  WwA1, WwAL1, WwA2, WwAL2, WwA3, WwAL3, WwA4, WwAVelocity, WwAmpSource, WwAmpAmount, WwPan,
  WwRate1, WwDepth1, WwDelay1, WwShape1, WwRate2, WwDepth2, WwShape2,
  WwSteps, WwSeries, WwTunes, WwRhythm, WwTime, WwFade, WwDice, WsWaveControls
};
constexpr int WsWaves = 4, WsFxDials = 5, WsPoints = 4;
enum WsCommon : int {
  WcWaves = WsWaves * WsWaveControls, WcMode, WcTune, WcVolume, WcCut, WcTimes,
  WcX, WcY = WcX + WsPoints, WcT = WcY + WsPoints, WcLoop = WcT + 4, WcSourceAC, WcAmountAC, WcSourceBD, WcAmountBD, WcStickX, WcStickY,
  WcPlace, WcMixC, WcMixD, WcFx1, WcFx1First, WcFx2 = WcFx1First + WsFxDials, WcFx2First, WavestationParams = WcFx2First + WsFxDials
};
static_assert(WavestationParams <= VaultParamsMax);
constexpr int wsWave(int w, int k) { return w * WsWaveControls + k; }
constexpr int WsSounds = 119, WsSources = 10, WsStepPlaces = 25, WsSeriesCount = 16, WsTuneCount = 16, WsRhythms = 12, WsStepsMost = 16;
struct WsSound { const char *name; uint8_t kind; };                   // kind: 0 it goes on, 1 it is struck and dies, 2 one turn of a wave
const WsSound &wavestationSound(int wave);
// Its effects: the numbers they have in the instrument (0: none), and the five dials each shows.
struct WsDial { const char *name; int param; int16_t least, most; };  // param: its place in the effect's own list
struct WsFx { const char *name; uint8_t number; WsDial dial[WsFxDials]; int16_t at[WsFxDials]; };   // at: as the instrument has it at first
constexpr int WsEffects = 45;
const WsFx &wavestationFx(int place);
int wavestationFxValue(const WsFx &, int dial, float v);
struct WsSeqStep { int wave, semis, fine, level, time, fade; };
// A wave sequence from its controls: how many steps, and whether it goes round (0), stays on its last (1) or goes to and fro (2).
int wavestationSequence(const float *v, int wave, WsSeqStep *out16, int &how);
int wavestationWhole(int param, float v);                             // its own number for it
bool wavestationSounds(const float *v, int wave);
constexpr int VmWavestation = VmMore;
const VaultMachine &vaultWavestation();
std::unique_ptr<VaultEngine> vaultWavestationEngine();
const VaultPhrase &vaultWavestationPhrase(int recipe);
extern const VaultLook vaultWavestationLook;
int wavestationCount(const float *v);                                 // 1, 2 or 4 waves
int wavestationRow(int param, int d);
int wavestationPress(int param);
void wavestationPlace(int param, float &x, float &y);
constexpr int WsShape = 120;
const float *wavestationShape(int wave);                              // WsShape points of it, -1 .. 1 (null: no file)
void wavestationRest();   // what was read of them is let go once nobody plays it (read again when next asked for)
bool wavestationThere();                                              // its ROMs are on the card
const std::vector<std::string> &wavestationRecipeFaults();
} // namespace amalthea
