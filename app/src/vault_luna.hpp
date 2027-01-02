#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// LUNA on VAULT's shelf (docs/LUNA.md): every knob, switch and socket of Neutral Labs' Luna, its menu, its two sequences, and what
// a synthesizer with a keyboard needs besides. The sound itself: luna_core.hpp.
#include "luna_core.hpp"
#include "vault.hpp"
#include "vault_dsp.hpp"
#include <memory>
#include <string>
#include <vector>
namespace amalthea {
constexpr int VmLuna = VmMore + 10;
// The controls, in the order of the panel. Sessions have them by name.
enum LunaParam : int {
  LnOsc, LnDiv = LnOsc + 5, LnCvJ = LnDiv + 3, LnGateJ = LnCvJ + 2 /* LiNot1 .. LiMuxD3, in LunaIn's order */, LnChannel = LnGateJ + 26,
  LnFx = LnChannel + 21, LnMix = LnFx + 8, LnScale, LnRoot, LnLpg, LnPad = LnLpg + 3, LnPitch = LnPad + 3, LnCvTo = LnPitch + 2, LnLength = LnCvTo + 2,
  LnLock = LnLength + 2, LnKeys, LnAfter, LnVelocity, LnVolume, LnStep, LunaParams = LnStep + 2 * LunaSteps
};
enum LunaChannelKey : int { LcMixJ, LcLpgJ, LcTrig, LcRelease, LcTilt, LcVolume, LcPanning, LunaChannelKeys };
enum LunaFxKey : int { LfKind, LfCtl1, LfCtl2, LfWet, LunaFxKeys };
enum LunaKeysTo : int { LkAll, LkSplit, LkTurn, LunaKeysTos };
constexpr int lnChannel(int c, int key) { return LnChannel + c * LunaChannelKeys + key; }
constexpr int lnFx(int slot, int key) { return LnFx + slot * LunaFxKeys + key; }
constexpr int lnStep(int q, int step) { return LnStep + q * LunaSteps + step; }
constexpr int lnJack(int in) { return in < LiCv1 ? LnGateJ + in : in <= LiCv2 ? LnCvJ + in - LiCv1 : in <= LiMix3 ? lnChannel(in - LiMix1, LcMixJ) : lnChannel(in - LiLpg1, LcLpgJ); }
constexpr int LunaPlaces = LunaOuts + 1;
int lnPlug(const float *v, int jack);                 // the output in a jack, -1 none
int lnNormal(int jack);                               // and what it is wired to with nothing in it, -1 nothing
int lnPlaceOf(const float *v, int k);                 // a switch's place
LunaSettings lunaSettings(const float *v);            // the panel as the core takes it
bool lunaMoves(const float *v, int out);              // an output that goes up and down, as far as the cables tell
int lunaScaleSteps(int scale);                        // how many notes an oscillator's knob goes through
// For a host that keeps no time (SEANCE): nothing in it goes by a clock, a sequence or an echo, and what sounds goes by the note played.
bool lunaStill(const float *v);
const std::vector<int> &lunaStillRecipes();           // the textures, noises and slow logic of which that is true
bool lunaStillDraw(VaultPatch &, int recipe, uint32_t seed);   // one of them (-1: any), a little moved and still so; false: it is none
float lunaAfter(int place);                           // AFTER in sixteenths
struct LnSpot { float x, y; };
LnSpot lnSpot(int k);                                 // its middle, in pixels of the panel
const char *lunaCtlName(int effect, int which);       // what CTL1 or CTL2 is there
constexpr int LunaLength = 2920, LunaMenuAt = 1440, LunaStepsAt = 1996;
const VaultMachine &vaultLuna();
std::unique_ptr<VaultEngine> vaultLunaEngine();
const VaultPhrase &vaultLunaPhrase(int recipe);
bool lunaThere();
const std::vector<std::string> &lunaRecipeFaults();
struct VaultLook; extern const VaultLook vaultLunaLook;
} // namespace amalthea
