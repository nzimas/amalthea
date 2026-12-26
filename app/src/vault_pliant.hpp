#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// PLIANT: the VCS3's chassis with another heart (docs/PLIANT.md). A body of 128 masses on springs, three readers that go round it at the note's pitch, and
// a matrix of pins made of different things. Its controls by number, and the laws they follow.
// Table, draws, recipes: vault_pliant.cpp; sound: vault_pliant_dsp.cpp; panel, on three pages: vault_pliant_ui.cpp.
#include "vault.hpp"
#include "vault_dsp.hpp"
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>
namespace amalthea {
constexpr int VmPliant = VmMore + 5;
const VaultMachine &vaultPliant();
std::unique_ptr<VaultEngine> vaultPliantEngine();
const VaultPhrase &vaultPliantPhrase(int recipe);
extern const VaultLook vaultPliantLook;
bool pliantThere();
const std::vector<std::string> &pliantRecipeFaults();
constexpr int PlSide = 16, PlHoles = PlSide * PlSide;
enum : int {
  // the first page: readers, body, what strikes it, what else moves
  PlTune1, PlKeys1, PlRoute1, PlBend1, PlWave1, PlSlope1,
  PlTune2, PlKeys2, PlRoute2, PlBend2, PlWave2, PlSlope2,
  PlTune3, PlKeys3, PlRoute3, PlBend3, PlWave3, PlWidth,
  PlWeave, PlTension, PlStiff, PlHarden, PlWeb, PlFriction, PlReturn,
  PlWhere, PlSpread, PlForce, PlScatter, PlEdge,
  PlColour, PlNoise, PlRate, PlShape, PlTide, PlFrom, PlInput, PlRing,
  // the third: contour, bend, filter, effects, outputs, keys
  PlAttack, PlDecay, PlSustain, PlRelease, PlEnvelope,
  PlDrive, PlFold, PlCut, PlKeyCut, PlResponse, PlKind, PlFilter,
  PlTime, PlDepth, PlBack, PlShiver, PlLength, PlDark, PlFreeze, PlSmear,
  PlLevel1, PlLevel2, PlPan1, PlPan2, PlVelocity, PlVoices, PlVolume,
  // the second: the stick, then the holes, and for each what its pin is
  PlStickX, PlStickY, PlStick,
  PlHole, PlMade = PlHole + PlHoles, PlDeepA = PlMade + PlHoles, PlDeepB = PlDeepA + PlHoles, PlWait = PlDeepB + PlHoles, PlVia = PlWait + PlHoles, PlBeat = PlVia + PlHoles,
  PliantParams = PlBeat + PlHoles
};
static_assert(PliantParams <= VaultParamsMax);
enum PlRow : int { PrWave1, PrSlope1, PrWave2, PrSlope2, PrWave3, PrNoise, PrTide, PrInput, PrBodyA, PrBodyB, PrEnvelope, PrRing, PrFilter, PrShiver, PrSmear, PrStick, PlRows };
enum PlColumn : int { PcOut1, PcOut2, PcPushA, PcPushB, PcRingA, PcRingB, PcFilter, PcShiver, PcSmear, PcPhase1, PcPhase2, PcPhase3, PcRoute, PcTension, PcFriction, PcCut, PlColumns };
enum PlMaterial : int { PmNone, PmWire, PmDiode, PmFold, PmDelay, PmTimes, PlMaterials };
enum PlSource : int { PiVelocity, PiTouch, PiWheel, PiHeight, PiInterval, PiChance, PiSince, PiOutput, PlSources };
enum PlRoute : int { PwRound, PwTwice, PwThrice, PwFive, PwBack, PwLeap, PwArc, PwKnot, PlRoutes };
enum PlTideShape : int { PtSine, PtRamp, PtSquare, PtSteps, PtWander, PlTideShapes };
enum PlFilterKind : int { PfLow, PfBand, PfHigh, PfTwin, PlFilterKinds };
constexpr int PlFields = 7, PlBeats = 16;                                  // a hole, its MADE OF, A, B, TIME, BY, RHYTHM; no rhythm and fifteen
constexpr bool plIsPin(int k) { return k >= PlHole && k < PliantParams; }
constexpr bool plIsHole(int k) { return k >= PlHole && k < PlMade; }
constexpr int plHoleOf(int k) { return (k - PlHole) % PlHoles; }           // which of the 256
constexpr int plFieldOf(int k) { return (k - PlHole) / PlHoles; }
constexpr int plPin(int row, int column, int field = 0) { return PlHole + field * PlHoles + row * PlSide + column; }
inline int plMade(const float *v, int hole) { return v[PlHole + hole] < .5f ? 0 : std::clamp(int(v[PlMade + hole] * float(PlMaterials)), 0, PlMaterials - 1); }
inline float plDeep(const float *v, int hole) { const float x = std::clamp(v[PlStickX], 0.f, 1.f); return 2 * (v[PlDeepA + hole] + (v[PlDeepB + hole] - v[PlDeepA + hole]) * x) - 1; }   // -1 .. 1, as the stick stands between A and B
inline int plBy(const float *v, int hole) { return std::clamp(int(v[PlVia + hole] * float(PlRows + 1)), 0, int(PlRows)); }   // 0 nothing, else a row and one
inline int plBeat(const float *v, int hole) { return std::clamp(int(v[PlBeat + hole] * float(PlBeats)), 0, PlBeats - 1); }
extern const uint16_t plBeatSteps[PlBeats];                               // sixteen sixteenths, the first the highest bit
extern const char *const plRowName[PlRows], *const plColumnName[PlColumns], *const plMaterialName[PlMaterials];
void plPlace(int param, float &x, float &y);                              // its middle, on a plate three screens high
int plPage(int param);
int plAcross(int param, int d);
int plDown(int param, int d);
// the laws
constexpr int PlTuneSteps = 960;                                          // four octaves either way, ten cents a step
inline float plSemis(float x) { return 96 * (x - .5f); }
inline float plFree(float x) { return .02f * std::pow(1e5f, x); }           // Hz, KEYS off: 0.02 to 2000
inline float plCut(float x) { return 20 * std::exp2(10 * x); }
inline float plTide(float x) { return .02f * std::pow(2000.f, x); }        // 0.02 to 40 Hz
inline float plAttack(float x) { return .001f * std::pow(6000.f, x); }     // 1 ms to 6 s
inline float plFall(float x) { return .005f * std::pow(3000.f, x); }       // 5 ms to 15 s
inline float plShiver(float x) { return .0004f * std::pow(100.f, x); }     // 0.4 to 40 ms
inline float plSmear(float x) { return .15f * std::pow(80.f, x); }         // 0.15 to 12 s
inline float plWait(float x) { return .00002f * std::pow(4500.f, x); }     // DELAY: 0.02 to 90 ms
inline float plLag(float x) { return x < .01f ? 0 : .001f * std::pow(500.f, x); }   // others: none, then 1 ms to half a second
bool plHeard(const float *v, uint32_t &rows, uint32_t &columns);           // what reaches the outputs, however far round; false: nothing does
float plSlides(const float *v);                                           // how far, in cents, slow signals bend a reader's pitch by way of its phase
} // namespace amalthea
