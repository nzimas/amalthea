#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// The ARP 2600's controls, jacks and outputs by number, what is wired behind its panel, and the laws its sliders follow
// (docs/VAULT.md: where each comes from). Table, recipes: vault_arp2600.cpp; sound: vault_arp2600_dsp.cpp; panel: vault_arp2600_ui.cpp.
#include "vault.hpp"
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>
namespace amalthea {
enum : int {   // controls; a J is a jack, an input
  ArPreGain, ArPreRange, ArPreJ,
  ArEf, ArEfJ,
  ArRingMode, ArRingA, ArRingB, ArRingAJ, ArRingBJ,
  Ar1Freq, Ar1Fine, Ar1Range, Ar1Sh, Ar1Adsr, Ar1Fm, Ar1KbdJ, Ar1ShJ, Ar1AdsrJ, Ar1FmJ,
  Ar2Freq, Ar2Fine, Ar2Pw, Ar2Range, Ar2Sh, Ar2Adsr, Ar2Fm, Ar2Pwm, Ar2KbdJ, Ar2ShJ, Ar2AdsrJ, Ar2FmJ, Ar2PwmJ,
  Ar3Freq, Ar3Fine, Ar3Pw, Ar3Range, Ar3Sh, Ar3Adsr, Ar3Fm, Ar3KbdJ, Ar3ShJ, Ar3AdsrJ, Ar3FmJ,
  ArCut, ArCutFine, ArRes, ArType, ArIn1, ArIn2, ArIn3, ArIn4, ArIn5, ArCutAdsr, ArCutFm, ArIn1J, ArIn2J, ArIn3J, ArIn4J, ArIn5J, ArCutKbdJ, ArCutAdsrJ, ArCutFmJ,
  ArA, ArD, ArS, ArR, ArArA, ArArR, ArGateFrom, ArManual, ArGateJ,
  ArGain, ArAmp1, ArAmp2, ArAmpLin, ArAmpExp, ArAmp1J, ArAmp2J, ArAmpLinJ, ArAmpExpJ,
  ArPan, ArMix1, ArMix2, ArRevL, ArRevR, ArLeftJ, ArPanJ, ArRightJ, ArMix1J, ArMix2J, ArRevJ,
  ArPorta, ArTrig, ArRepeat, ArLfo, ArVibDelay, ArVibDepth, ArVelVcf, ArVelVca, ArPriority, ArTune, ArVibJ,
  ArColour, ArNoise,
  ArVp2, ArVp4, ArVp6, ArLag, ArVp1J, ArVp2J, ArVp3J, ArVp4J, ArVp5J, ArVp6J, ArLagJ,
  ArShLevel, ArShRate, ArShJ, ArClockJ,
  ArSwAJ, ArSwBJ, ArSwCJ,
  ArVolume, Arp2600Params
};
enum ArpSource : int {   // outputs (a session has their numbers: only ever added to, at the end)
  AsPreamp, AsFollower, AsRing, As1Saw, As1Square, As2Saw, As2Tri, As2Sine, As2Pulse, As3Saw, As3Pulse, AsVcf, AsAdsr, AsGate, AsTrig, AsAr, AsVca, AsLeft, AsRight, AsReverb,
  AsKbd, AsUpper, AsLfoTri, AsLfoSquare, AsVibrato, AsVelocity, AsPressure, AsNoise, AsInv1, AsInv2, AsLag, AsClock, AsSh, AsSwA, AsSwB, AsSwC, AsPlug /* a plug with nothing behind it: it parts the wire */, ArpSources,
  AsNone = ArpSources, AsMinus, AsPlus, AsMix, ArpSignals   // behind the panel only
};
constexpr int ArpPlaces = ArpSources + 1;
int arpNormal(int jack);          // what a jack is wired to while nothing is in it
inline int arpPlug(const float *v, int jack) { return std::clamp(int(v[jack] * float(ArpPlaces)), 0, ArpPlaces - 1) - 1; }   // the source plugged in, -1 none
inline int arpFrom(const float *v, int jack) { const int s = arpPlug(v, jack); return s < 0 ? arpNormal(jack) : s == AsPlug ? int(AsNone) : s; }
struct ArpSpot { float x, y, length; int across; };   // a control's place on the panel, in thousandths of its width
const ArpSpot &arpSpot(int param);
const char *arpBrief(int source);                     // "VCO 2~": what stands in the box under a jack, its wave told apart by arpWave
int arpWave(int source);                              // 0 none, 1 saw, 2 square, 3 triangle, 4 sine, 5 pulse
const std::vector<std::string> &arpRecipeFaults();    // what could not be read in the recipes (none)
// the laws
constexpr int ArpNotches = 120, ArpUnison = 57;                                   // a VCO's slider goes by semitones over its ten octaves; at UNISON middle C is middle C
inline int arpNotch(float x) { return int(std::lround(std::clamp(x, 0.f, 1.f) * ArpNotches)); }
inline float arpTaper(float x) { return (std::pow(50.f, x) - 1) / 49; }           // an audio slider
inline float arpFine(float x) { const float u = (x - .5f) * 2, a = std::fabs(u); return a < .02f ? 0 : std::copysign((a - .02f) / .98f, u) * .45f; }   // octaves
inline float arpLowHz(float x) { return .03f * std::pow(1000.f, x); }              // a VCO at L F: 0.03 .. 30 Hz
inline float arpCutHz(float x) { return 10.f * std::exp2(10 * x); }
inline float arpAttack(float x) { return .002f + 2.6f * arpTaper(x); }            // time constants, seconds. ADSR's attack is cut off at 0.434 of one
inline float arpDecay(float x) { return .003f + 2.f * arpTaper(x); }
inline float arpArTime(float x) { return .002f + 1.2f * arpTaper(x); }
inline float arpClockHz(float x) { return .2f * std::pow(500.f, x); }
inline float arpLfoHz(float x) { return .25f * std::pow(100.f, x); }
inline float arpLagTime(float x) { return 1e-4f * std::pow(1000.f, x); }
inline float arpPorta(float x) { return x <= 0 ? 0 : .001f * std::pow(700.f, x); } // time constant (2 s to be there)
} // namespace amalthea
