#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// The VCS3's controls by number, its pin matrix, and the laws its knobs follow (docs/VCS3.md: where each comes from).
// Table, draws, recipes: vault_vcs3.cpp; sound: vault_vcs3_dsp.cpp; panel, on two pages: vault_vcs3_ui.cpp.
#include "vault.hpp"
#include "vault_dsp.hpp"
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>
namespace amalthea {
constexpr int VmVcs3 = VmMore + 4;
const VaultMachine &vaultVcs3();
std::unique_ptr<VaultEngine> vaultVcs3Engine();
const VaultPhrase &vaultVcs3Phrase(int recipe);
extern const VaultLook vaultVcs3Look;
bool vcs3There();
const std::vector<std::string> &vcs3RecipeFaults();
enum : int {
  EmF1, EmKey1, EmShape1, EmSine, EmRamp,
  EmF2, EmKey2, EmShape2, EmSquare2, EmTri2,
  EmF3, EmKey3, EmShape3, EmSquare3, EmTri3,
  EmColour, EmNoise, EmIn1, EmFrom1, EmIn2, EmFrom2,
  EmRing, EmCut, EmKeyCut, EmResponse, EmFilter,
  EmAttack, EmOn, EmDecay, EmOff, EmTrap, EmSignal, EmMix, EmReverb,
  EmTone1, EmTone2, EmMute1, EmMute2,
  EmPins,                                                                 // 256 of them, a row after another
  EmStickX = EmPins + 256, EmStickY, EmRangeX, EmRangeY, EmButton, EmLevel1, EmLevel2, EmPan1, EmPan2,
  EmVelocity, EmGate, EmPriority, EmVolume, Vcs3Params
};
enum EmRow : int { ErSine, ErRamp, ErSquare2, ErTri2, ErSquare3, ErTri3, ErNoise, ErIn1, ErIn2, ErFilter, ErTrap, ErSignal, ErRing, ErReverb, ErStickX, ErStickY, EmRows };
enum EmColumn : int { EcMeter, EcOut1, EcOut2, EcShaper, EcRingA, EcRingB, EcReverb, EcFilter, EcF1, EcF2, EcF3, EcDecay, EcMix, EcCut, EcLevel1, EcLevel2, EmColumns };
enum EmPin : int { EpNone, EpWhite, EpRed, EpGreen, EmPinKinds };         // 2.7K 5%, 2.7K 1%, 68K
enum EmFrom : int { EfKeys, EfVelocity, EfTouch, EfWheel, EfOut1, EfOut2, EmFroms };   // what is plugged into an input
constexpr int emPin(int row, int column) { return EmPins + row * EmColumns + column; }
constexpr bool emIsPin(int k) { return k >= EmPins && k < EmPins + 256; }
inline int emPinAt(const float *v, int row, int column) { return std::clamp(int(v[emPin(row, column)] * float(EmPinKinds)), 0, EmPinKinds - 1); }
extern const char *const emRowName[EmRows], *const emColumnName[EmColumns];
void emPlace(int param, float &x, float &y);                              // its middle, on a plate two screens high
int emAcross(int param, int d);
int emDown(int param, int d);
// the laws
constexpr float EmOct1 = .32f, EmOct3 = .26f, EmOctCut = .2f, EmOctDecay = .4f;   // volts an octave; less of them is higher
constexpr int EmDial = 1800;                                             // a dial's steps: ten cents each
inline float emLog(float x) { return (std::pow(50.f, x) - 1) / 49; }      // a log pot
inline float emUnlog(float y) { return std::log(1 + 49 * std::clamp(y, 0.f, 1.f)) / std::log(50.f); }
inline float emHz(float x) { return 261.6256f * std::exp2(15 * (x - .6f)); }       // oscillators 1 and 2: an octave and a half a division, middle C at 6
inline float emHz3(float x) { return 500.f * std::exp2(15 * (x - 1)); }
inline float emCutHz(float x) { return 261.6256f * std::exp2(11 * (x - .5f)); }
inline float emAttack(float x) { return .002f + .998f * emLog(x); }
inline float emDecay(float x) { return .003f * std::pow(5000.f, x); }
// ON and OFF: a capacitor of 2.5 uF filled through each pot, 1 M across it; the switch turns over at two voltages
constexpr float EmTurnUp = 2.2f, EmTurnDown = -.87f, EmPressed = 3.3f, EmDiode = .3f;
inline float emOhms(float x) { return 1e3f + 1e6f * emLog(x); }
float emOffTime(float x);                                                // -1: it waits for a key
float emOnTime(float x);
bool emHeard(const float *v, uint32_t &rows, uint32_t &columns);          // what reaches the outputs, however far round; false: nothing does
void emWrite(const char *text, float *v, std::string *faults);             // a patch out of a recipe's text
float emSlides(const float *v, int row, int column);                        // semitones a slow slope moves a pitch that is heard; 0: none
bool emGated(const float *v);                                             // all of it by way of the envelope shaper
} // namespace amalthea
