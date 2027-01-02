#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// GENDYN, VAULT's fourteenth machine, after Iannis Xenakis's dynamic stochastic synthesis (1991). docs/GENDYN.md: what is his, what is ours.
// A wave is a few points joined by lines. Each time round, every point's height and length take a random step, thrown back by elastic barriers.
// Up to four such waves, STRANDS, make a note. Own code, written from the published method.
// Table, draws, recipes: vault_gendyn.cpp; sound: vault_gendyn_dsp.cpp; the panel: vault_gendyn_ui.cpp.
#include "vault.hpp"
#include "vault_dsp.hpp"
#include <algorithm>
#include <cmath>
#include <memory>
#include <string>
#include <vector>
namespace amalthea {
constexpr int VmGendyn = VmMore + 9;
const VaultMachine &vaultGendyn();
std::unique_ptr<VaultEngine> vaultGendynEngine();
const VaultPhrase &vaultGendynPhrase(int recipe);
extern const VaultLook vaultGendynLook;
bool gendynThere();
const std::vector<std::string> &gendynRecipeFaults();

constexpr int GyStrands = 4, GyMost = 24, GyVoices = 8, GyNamed = 8, GyShapes = 32;   // points a wave may have; shapes with a name, and with those drawn by chance
// A strand's controls, the same for each of the four
enum : int { GyLevel, GyPitch, GyFine, GyPan, GyPoints, GyShape, GyLaw, GyStep, GyWalls, GyJoin, GyTurn, GyOrder, GyTimeLaw, GyTimeStep, GySpread, GyTear, GyPace, GyClock, GyKeys };
// and for its time fields
enum : int { GfLength, GfSilence, GfLeap, GfKeys };
constexpr int gy(int strand, int k) { return strand * GyKeys + k; }
enum : int {
  GyFields = GyStrands * GyKeys, GyPulse = GyFields + GyStrands * GfKeys,
  // VOICE: how the strands make one sound
  GyHow, GyRing, GyFold, GyTwin, GyHeat, GyCool, GyMemory, GyTune,
  // BODY
  GyAttack, GyDecay, GySustain, GyRelease, GyVelocity, GyKind, GyCut, GyRes, GyDepth, GyKeysTo,
  // MOTION: two slow shapes, the hand
  GyMotion, GyMotionKeys = 4, GyTouch = GyMotion + 2 * GyMotionKeys, GyTouchTo, GyWheel, GyWheelTo, GyVolume, GyVoiceMost, GendynParams
};
constexpr int gyField(int strand, int k) { return GyFields + strand * GfKeys + k; }
enum : int { GmRate, GmDepth, GmShape, GmTo };
constexpr int gyMotion(int n, int k) { return GyMotion + n * GyMotionKeys + k; }
static_assert(GendynParams <= VaultParamsMax);
enum GySection : int { GyInA, GyInB, GyInC, GyInD, GyInFields, GyInVoice, GyInBody, GyInMotion, GySections };
enum GyShapeOf : int { ShSine, ShSaw, ShSquare, ShPulse, ShPeaks, ShTeeth, ShRamps, ShFlat };
enum GyLawOf : int { LwUniform, LwCauchy, LwLogistic, LwHyperbolic, LwArcsine, LwExponential, LwGauss, LwCoin, GyLaws };
enum GyJoinOf : int { JnLine, JnHold, JnArc, JnSpike, GyJoins };
enum GyTurnOf : int { TnWhole, TnHollow, TnMirror, GyTurns };
enum GyHowOf : int { HwTogether, HwSeries, HwChance, HwWalk, HwMarkov, GyHows };
enum GyMemoryOf : int { MmAnew, MmSame, MmOn, GyMemories };
enum GyFilterOf : int { GkLow, GkBand, GkHigh, GkOff, GyKinds };
enum GyTarget : int { GtSteps, GtWalls, GtSpread, GtTear, GtVolume, GtFilter, GtFold, GtRing, GyTargets };
enum GyMotionOf : int { GsSine, GsFall, GsClimb, GsSquare, GsSteps, GyMotions };
constexpr int GyPaces = 7, GyClocks = 6, GyPulses = 4;

// ---- the laws of its controls
constexpr float GyTopPitch = 7000.f, GyLowPitch = 16.f;
inline float gyLevel(float x) { return x * x; }
inline float gySemis(float x) { return std::round((x - .5f) * 48); }                  // two octaves either way
inline float gyCents(float x) { const float c = 2 * x - 1; return 50 * c * std::fabs(c); }
inline int gyPoints(float x) { return 2 + int(std::lround(x * (GyMost - 2))); }
inline float gyStep(float x) { return x < .005f ? 0.f : .0008f * std::pow(1500.f, x); }   // of the way between two barriers one apart, a period: next to nothing to all of it
inline float gySpread(float x) { return 2.5f * x; }                                   // octaves a point's length goes, up and down: 32 to 1 at most
inline float gyTear(float x) { return 24 * x * x; }                                   // semitones a period may be off, either way
inline int gyPace(int place) { return 1 << place; }                                   // the walks go on every so many periods
inline float gyClock(int place) { return place ? float(1 << (place - 1)) : 0.f; }     // samples a point must fall on (0: anywhere)
inline float gyLength(float x) { return x < .01f ? 0.f : .03f * std::pow(270.f, x); } // a field's, on the average: 30 ms to 8 s (0: none)
inline int gyLeap(float x) { return int(std::lround(x * 9)); }                        // steps of the scale, up or down
inline float gyFold(float x) { return 1 + 11 * x * x; }
inline float gyCool(float x) { return .01f * std::pow(800.f, x); }                    // 10 ms to 8 s
inline float gyAttack(float x) { return .001f * std::pow(8000.f, x); }                // 1 ms to 8 s
inline float gyDecay(float x) { return .005f * std::pow(4000.f, x); }                 // 5 ms to 20 s
inline float gyCut(float x) { return 30 * std::exp2(9.2f * x); }
inline float gyRate(float x) { return .03f * std::pow(1000.f, x); }                   // 0.03 to 30 Hz
inline float gyTune(float x) { return std::round((x - .5f) * 24); }

// ---- what engine and panel share
float gyHome(int shape, float x, int point);                                          // where a point begins: x its place in the period, 0 .. 1
float gyHomeLength(int shape, int point);                                             // and how long it is then, -1 .. 1 of SPREAD
inline int gyWhole(int points, int turn) { return turn == TnWhole ? points : std::max(4, points & ~1); }   // (HOLLOW and MIRROR: two halves)
struct GyKept { float law[GyLaws][1025]; };                                           // each distribution turned round: chance in, a step out, about -1 .. 1
std::shared_ptr<const GyKept> gyKept();                                               // (gone with the last engine that has it)
// A picture of a strand in VaultState::View::wave: how many points, then for each its place in the period, 0 .. 127, and its height, -127 .. 127
constexpr int GyPicture = 1 + 2 * GyMost;
static_assert(GyPicture * GyStrands <= VaultViewWave);
} // namespace amalthea
