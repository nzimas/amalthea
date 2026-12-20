#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// The CS-80's controls by number, and the laws its levers follow (docs/VAULT.md: where each comes from). The table, the
// recipes: vault_cs80.cpp; the sound: vault_cs80_dsp.cpp; the panel: vault_cs80_ui.cpp.
#include "vault.hpp"
#include <algorithm>
#include <cmath>
namespace amalthea {
enum : int {   // (the controls)
  // the left-hand panel
  CsWah, CsSustain, CsPorta, CsSustainFoot, CsPortaFoot, CsSustainMode, CsGliss,
  CsEffectSpeed, CsEffectDepth, CsTremolo, CsChorus, CsEffectOn,
  // the programmable panel, a row: in the order it has from left to right
  CsRow1, CsRow2 = CsRow1 + 26,
  // the control row
  CsPitch = CsRow2 + 26, CsFine, CsDetune, CsRingAttack, CsRingDecay, CsRingDepth, CsRingSpeed, CsRingMod,
  CsSubWave, CsSubSpeed, CsSubVco, CsSubVcf, CsSubVca, CsFeet1, CsFeet2, CsTone1, CsTone2,
  CsMix, CsBrilliance, CsResonance, CsTouchPitch, CsTouchSpeed, CsTouchVco, CsTouchVcf, CsBrillLow, CsBrillHigh, CsLevelLow, CsLevelHigh, CsVolume, Cs80Params
};
constexpr int CrSpeed = 0, CrPwm = 1, CrPw = 2, CrSquare = 3, CrSaw = 4, CrNoise = 5, CrHpf = 6, CrHres = 7, CrLpf = 8, CrLres = 9, CrIl = 10, CrAl = 11, CrFa = 12, CrFd = 13, CrFr = 14, CrVcf = 15, CrSine = 16, CrA = 17, CrD = 18, CrS = 19, CrR = 20, CrLevel = 21, CrInitBrill = 22, CrInitLevel = 23, CrAfterBrill = 24, CrAfterLevel = 25, Cs80Rows = 26;   // (places in a row of the programmable panel)
constexpr int Cs80Tones = 12, Cs80Panel = Cs80Tones - 1;   // the TONE SELECTOR: eleven tones a row, and PANEL
const char *cs80ToneName(int row, int place);
int cs80Cents(int param, float x);   // PITCH, FINE, DETUNE
// the laws
inline float cs80Attack(float x) { return .001f * std::pow(1000.f, x); }        // seconds: 1 ms .. 1 s
inline float cs80Decay(float x) { return .01f * std::pow(1000.f, x); }          // 10 ms .. 10 s
inline float cs80PwmHz(float x) { return 6.67f * std::exp2(.981f * (10 * x - 5)); }    // 0.22 .. 200 Hz (the ring modulator's too)
inline float cs80SubHz(float x) { return 6.67f * std::exp2(.612f * (10 * x - 5)); }    // 0.8 .. 55.6 Hz
constexpr float Cs80Octaves = .87f, Cs80FilterLow = 49.f;                        // octaves a volt; hertz with the lever down, at the C an octave under middle C (1 kHz at 5 V)
inline float cs80FilterOct(float x) { return 10.6f * Cs80Octaves * x; }
inline float cs80Damp(float x) { return .2f + .18f * 10 * (1 - x); }             // 1 / Q: 2 .. 0.2
inline float cs80Glide(float x) { return x <= 0 ? 0 : .00204f * std::pow(941.f, x); }   // seconds an octave: 0.17 ms .. 0.16 s a semitone
inline float cs80ChorusHz(float x) { return .5f * std::pow(10.f, x); }            // 0.5 .. 5 Hz; the slow one a ninth of it
inline float cs80TremoloHz(float x) { return 5.f * std::pow(3.58f, x); }          // 5 .. 17.9 Hz
} // namespace amalthea
