#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// Fizmo's controls and its choices (docs/FIZMO.md). Table, draws, recipes: vault_fizmo.cpp; its sound, the instrument's own operating system on an
// interpreter with its wave chip and its effects chip beneath: vault_fizmo_core.*, played by vault_fizmo_dsp.cpp; panel: vault_fizmo_ui.cpp.
// Its operating system and its waves are files that the player brings (vault_rom.hpp).
// A control is one of the instrument's own numbers. Eight oscillators, as a preset of four sounds has them, 1 and 2 the first sound's.
#include "vault.hpp"
#include "vault_dsp.hpp"
#include <array>
#include <string>
#include <vector>
namespace amalthea {
constexpr int VmFizmo = VmMore + 6;
const VaultMachine &vaultFizmo();
std::unique_ptr<VaultEngine> vaultFizmoEngine();
const VaultPhrase &vaultFizmoPhrase(int recipe);
extern const VaultLook vaultFizmoLook;
void fizmoRest();   // what was read of them is let go once nobody plays it (read again when next asked for)
bool fizmoThere();                                    // its two files are on the card
const std::vector<std::string> &fizmoRecipeFaults();
constexpr int FzOscs = 8, FzShape = 96;
bool fizmoShape(int wave, float at, std::array<float, FzShape> &);   // one turn of a wave, `at` of the way through it (0 .. 1), for the screen; false: there is none
// The sections, in the order of the table: PLAY, then eight for each oscillator.
enum FzSection : int { ZsPlay, ZsWave, ZsMotion, ZsFilter, ZsPitchEnv, ZsFilterEnv, ZsAmpEnv, ZsLfo, ZsKeys, ZsEach = ZsKeys, FzSections = 1 + ZsEach * FzOscs };
enum FzPlayControl : int { ZpVolume, ZpF, ZpI, ZpZ, ZpM, ZpO, ZpEffect, ZpSetting, ZpMix, ZpReverb, ZpReverbMix, ZpClock, ZpTempo, ZpLevel, FzPlayControls };
enum FzWaveControl : int { ZwOn, ZwWave, ZwStart, ZwSource, ZwAmount, ZwShift, ZwShiftMode, ZwPlay, ZwSemi, ZwFine, ZwTrack, ZwVolume, ZwPan, ZwBus, FzWaveControls };
enum FzMotionControl : int { ZmEnv, ZmLfo, ZmSource, ZmAmount, ZmRange, ZmVolSource, ZmVolAmount, ZmPanSource, ZmPanAmount, ZmGlide, ZmGlideTime, FzMotionControls };
enum FzFilterControl : int { ZfMode, ZfLink, ZfCut, ZfReso, ZfEnv, ZfSource, ZfAmount, ZfTrack, ZfBreak, ZfCut2, ZfReso2, ZfEnv2, ZfSource2, ZfAmount2, ZfTrack2, ZfBreak2, FzFilterControls };
enum FzEnvControl : int { ZeT1, ZeL1, ZeT2, ZeL2, ZeT3, ZeL3, ZeT4, ZeSustain, ZeRelease, ZeVelLevels, ZeVelAttack, ZeVelRelease, ZeKeys, ZeMode, ZeCurve, FzEnvControls };
enum FzLfoControl : int { ZlShape, ZlRate, ZlSync, ZlDepth, ZlDelay, ZlPhase, ZlRestart, ZlDepthSource, ZlDepthAmount, ZlRateSource, ZlRateAmount, ZlNoiseRate, ZlNoiseSync, FzLfoControls };
enum FzKeysControl : int { ZkLow, ZkHigh, ZkVelLow, ZkVelHigh, ZkDelayLow, ZkDelayHigh, ZkTrigger, ZkTriggerLow, ZkTriggerHigh, ZkMono, ZkGroup, ZkBend, ZkSustain, ZkRolloff, ZkRolloffKey, ZkRolloffSlope, FzKeysControls };
constexpr int FzCounts[ZsEach + 1] = {FzPlayControls, FzWaveControls, FzMotionControls, FzFilterControls, FzEnvControls, FzEnvControls, FzEnvControls, FzLfoControls, FzKeysControls};
constexpr int fzFirst(int section) { int n = 0; for (int s = ZsWave; s < section; ++s) n += FzCounts[s]; return n; }   // where a section of an oscillator begins in it
constexpr int FzOscControls = fzFirst(ZsEach + 1);        // 115
constexpr int FizmoParams = FzPlayControls + int(FzOscs) * FzOscControls;
static_assert(FizmoParams <= VaultParamsMax);
constexpr int fzOsc(int osc, int inIt) { return FzPlayControls + osc * FzOscControls + inIt; }   // its place in the table, of the inIt-th control of an oscillator
constexpr int fzAt(int osc, int section, int control) { return fzOsc(osc, fzFirst(section) + control); }   // (section: ZsWave .. ZsKeys)
int fzNumber(int param);                              // the instrument's own number for it (its NRPN; 51: the wave; -1: one of PLAY's)
int fzLeast(int param);
int fzWhole(int param, float v);                      // the instrument's own value
float fzFrom(int param, int whole);
bool fzOn(const float *v, int osc);                   // it sounds
// The waves, 0 .. 57, and the effects, 0 .. 40, as the panel of the instrument has them.
constexpr int FzWaves = 58, FzEffects = 41, FzSources = 25, FzPresets = 64;
const char *fzWaveName(int wave);
struct FzEffect { const char *name; uint16_t code; uint8_t variations; };   // (variations: the last one's number)
const FzEffect &fzEffect(int effect);
// SETTING: an effect's variations, then how each preset sets it that uses it.
int fzSettings(int effect);
int fzSettingPreset(int effect, int setting);         // the preset it comes from (-1: it is a variation)
int fzSettingOf(int preset);                          // and the other way: where a preset's own is among its effect's
int fzEffectOf(int preset);
float fzSeconds(int time);                            // an envelope's time, 0 .. 99 (measured)
int fzPress(int param);
int fzRow(int param, int d);
void fzPlace(int param, float &x, float &y);
} // namespace amalthea
