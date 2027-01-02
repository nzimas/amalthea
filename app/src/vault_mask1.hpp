#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// MASK1, VAULT's seventeenth machine, after the Kodamo MASK1 (2022). docs/MASK1.md: what is the instrument's, what is ours.
// A sine is read through a bit mask: one number from 0 to 511 is the wave. Two such oscillators, noise, a filter, four envelopes, two LFOs, its effects.
// The sound itself: mask1_core.hpp. Table, draws, recipes: vault_mask1.cpp; round the core: vault_mask1_dsp.cpp; the panel: vault_mask1_ui.cpp.
#include "mask1_core.hpp"
#include "vault.hpp"
#include "vault_dsp.hpp"
#include <algorithm>
#include <cmath>
#include <memory>
#include <string>
#include <vector>
namespace amalthea {
constexpr int VmMask1 = VmMore + 12;
const VaultMachine &vaultMask1();
std::unique_ptr<VaultEngine> vaultMask1Engine();
const VaultPhrase &vaultMask1Phrase(int recipe);
extern const VaultLook vaultMask1Look;
bool mask1There();
const std::vector<std::string> &mask1RecipeFaults();

// An oscillator's controls; an envelope's; an LFO's
enum : int { MkMask, MkLevel, MkSemis, MkFine, MkStart, MkWalk, MkLoop, MkOscKeys };
enum : int { MkAttack, MkDecay, MkSustain, MkRelease, MkAgain, MkEnvKeys };
enum : int { MkSpeed, MkWave, MkDepth, MkTo, MkDelay, MkFade, MkLfoKeys };
constexpr int mkOsc(int n, int k) { return n * MkOscKeys + k; }
enum : int {
  MkFilter = 2 * MkOscKeys, MkCutoff, MkResonance, MkTrack, MkExtra, MkFilterEnv, MkNoise, MkNoiseRate, MkNoiseKeys,
  MkEnvs, MkLfos = MkEnvs + 4 * MkEnvKeys, MkPitchFrom = MkLfos + 2 * MkLfoKeys, MkPitchTime, MkPitchTo,
  MkEffect, MkSetting, MkSend, MkDrive, MkDirt, MkDirtMix,
  MkVelocityTo, MkVelocity, MkWheelTo, MkWheel, MkTouchTo, MkTouch, MkKeyRate, MkSpread, MkVoices, MkTune, MkVolume, Mask1Params
};
constexpr int mkEnv(int n, int k) { return MkEnvs + n * MkEnvKeys + k; }      // oscillator 1, 2, filter, noise
constexpr int mkLfo(int n, int k) { return MkLfos + n * MkLfoKeys + k; }
enum MkSection : int { MkInOne, MkInTwo, MkInFilter, MkInEnvs, MkInLfos, MkInEffects, MkInHand, MkSections };
constexpr int MkHandTo[16] = {MtFilter, MtLfo1, MtRate1, MtLfo2, MtRate2, MtVolume, MtMask, MtPitch, MtVolume1, MtMask1, MtVolume2, MtMask2, MtNoiseRate, MtNoise, MtSend, MtDirt};   // what the wheel and the touch may move, in the instrument's order

int mkNative(int k, float x);                                                    // a control in the instrument's own numbers
float mkFrom(int k, int native);                                                 // and back
void mkPatch(const float *v, M1Patch &);
// How many octaves above (below) the note a mask's wave goes round: 16 .. 31, the whole sine, 0; each bit higher, one down
inline int mkOctave(int mask) { int top = -1; for (int k = 0; k < 9; ++k) if (mask >> k & 1) top = k; return 4 - top; }
inline float mkSine(int place) { return place < 512 ? std::sin(2 * 3.14159265f * float(place) / 512) : 0.f; }
inline int mkRound(int mask) { const int top = 4 - mkOctave(mask); return top < 0 ? 16 : 32 << top; }   // its counter's places in one turn of its wave
inline float mkAt(int mask, float x) { const int n = mkRound(mask); return mkSine(std::clamp(int(x * float(n)), 0, n - 1) & (mask << 4 | 15)); }   // the wave, once round: x 0 .. 1
float mkPower(int mask);                                                         // how much of it there is, 0 .. 1 (the sine: .5)
inline float mkAttackMs(int k) { return 1.685f * std::pow(1.851f, float(k)); }
} // namespace amalthea
