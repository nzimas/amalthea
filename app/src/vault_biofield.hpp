#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// The Biofield's controls by number and its choices (docs/VAULT.md). Table, recipes: vault_biofield.cpp; its sound, the instrument's own
// program translated: vault_biofield_core*.cpp, played by vault_biofield_dsp.cpp; its wavetables: vault_biofield_waves.cpp; panel:
// vault_biofield_ui.cpp. A control goes by the instrument's own steps: each has its number in its list of sound parameters.
#include "vault.hpp"
#include <string>
#include <vector>
namespace amalthea {
enum BloOsc : int { BoShape, BoSemitone, BoDetune, BoLevel, BoOctave, BoBalance, BoWidth, BoPwm, BoPwmSource, BoBright, BoFmSource, BoFm, BoKey, BoCount };
enum BloFilter : int { BfCut, BfRes, BfType, BfEnv, BfKey, BfVelocity, BfModSource, BfMod, BfFmSource, BfFm, BfDrive, BfCurve, BfPan, BfPanSource, BfPanMod, BfCount };
enum BloEnv : int { BeAttack, BeDecay, BeSustain, BeRelease, BeMode, BeAttackLevel, BeDecay2, BeSustain2, BeCount };
enum BloLfo : int { BlShape, BlSpeed, BlSync, BlPhase, BlKey, BlDelay, BlFade, BlCount };
enum BloMatrix : int { BmSource, BmAmount, BmDestination, BmCount };
enum BloModifier : int { BdA, BdB, BdOp, BdConstant, BdCount };
constexpr int BloSlots = 16, BloModifiers = 4, BloFx1 = 6, BloFx2 = 7;   // (an effect's parameters: what each is depends on its type)
enum BloCommon : int {
  BloOscBase = 0,
  BbSync = 3 * BoCount, BbPitchSource, BbPitchMod, BbMono, BbUnison, BbUniDetune, BbGlide, BbGlideRate, BbGlideMode, BbRing, BbRingBalance, BbNoise, BbNoiseBalance, BbColour,
  BloFilterBase, BloFilter2Base = BloFilterBase + BfCount, BbRouting = BloFilter2Base + BfCount,
  BloEnvBase, BloLfoBase = BloEnvBase + 4 * BeCount, BloMatrixBase = BloLfoBase + 3 * BlCount,
  BloModifierBase = BloMatrixBase + BloSlots * BmCount, BbAmp = BloModifierBase + BloModifiers * BdCount, BbAmpVelocity, BbAmpSource, BbAmpMod,
  BbFx1, BbFx1Mix, BbFx1First, BbFx2 = BbFx1First + BloFx1, BbFx2Mix, BbFx2First, BbVolume = BbFx2First + BloFx2, BiofieldParams
};
static_assert(BiofieldParams <= VaultParamsMax);
constexpr int bloOsc(int i, int p) { return BloOscBase + i * BoCount + p; }
constexpr int bloFilter(int i, int p) { return (i ? int(BloFilter2Base) : int(BloFilterBase)) + p; }
constexpr int bloEnv(int i, int p) { return BloEnvBase + i * BeCount + p; }
constexpr int bloLfo(int i, int p) { return BloLfoBase + i * BlCount + p; }
constexpr int bloMatrix(int i, int p) { return BloMatrixBase + i * BmCount + p; }
constexpr int bloModifier(int i, int p) { return BloModifierBase + i * BdCount + p; }
// The choices. A session has their numbers as places of a switch, so each list stays as it is.
constexpr int BloMade = 68, BloTables = 119, BloFrames = 60;   // wavetables: made by formula, then those of vault_biofield_tables.inc; the waves a table is played over
enum BloShape : int { BsOff, BsPulse, BsSaw, BsTriangle, BsSine, BsTable, BsShapes = BsTable + BloTables };
enum BloFilterType : int { BftOff, BftLP24, BftLP12, BftBP24, BftBP12, BftHP24, BftHP12, BftNotch24, BftNotch12, BftCombPlus, BftCombMinus, BftPPG, BftTypes };
enum BloFx : int { BxOff, BxChorus, BxFlanger, BxPhaser, BxOverdrive, BxTriple, BxDelay, BxReverb, BxTypes };   // (the first effect: up to BxTriple)
constexpr int BloSources = 31, BloDestinations = 54, BloCurves = 13;
struct BloFxPart { const char *name; int offset; uint8_t kind; };   // offset: from the effect's first number in its list; kind 0 a number, 1 a drive curve, 2 a polarity
const BloFxPart *biofieldFxPart(int type, int slot);                  // null: that effect has none there
unsigned biofieldSkipped();                                           // how often its program went where the translation has nothing: never, or something is missing
int biofieldNative(int param);                                        // its number in its list (-1: put together from several, or VAULT's)
int biofieldValue(int param, float v);                                // what the instrument's display counts it as: 0 .. 127, or a switch's place
const char *biofieldTableName(int table);
void biofieldFrame(int table, float at, float *out128);               // one wave of a table, as the display draws it
struct BloPage { const char *name; int page, of, left, right; int row, led; int four[4]; };   // where a control is on the instrument: a page of the display (its two dials; right -1: one), or a row of the matrix (0 .. 5, else -1), its LED and its four dials
BloPage biofieldPage(int param);
constexpr float BloPanelX[4] = {652, 754, 856, 958}, BloPanelY[6] = {128, 244, 350, 402, 440, 504};   // the matrix of parameters on its panel
int biofieldRow(int param, int d);                                     // the row above or below
void biofieldPlace(int param, float &x, float &y);                   // where that is on the screen
const std::vector<std::string> &biofieldRecipeFaults();               // what could not be read in the recipes (none)
} // namespace amalthea
