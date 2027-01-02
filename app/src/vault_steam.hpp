#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// STEAMPIPE as a machine of VAULT's (docs/STEAMPIPE.md): a breath of steam blown into a pipe that bends what goes round in it and pushes the steam back.
// Its sound: steam_core.*, steam_synth.*. Table and draws: vault_steam.cpp; the way to VAULT: vault_steam_dsp.cpp; panel: vault_steam_ui.cpp.
#include "steam_synth.hpp"
#include "vault.hpp"
#include "vault_dsp.hpp"
namespace amalthea {
constexpr int VmSteam = VmMore + 11;
const VaultMachine &vaultSteam();
std::unique_ptr<VaultEngine> vaultSteamEngine();
const VaultPhrase &vaultSteamPhrase(int recipe);
extern const VaultLook vaultSteamLook;
bool steamThere();
const std::vector<std::string> &steamRecipeFaults();
bool steamStill(const float *v);                     // no oscillator of it keeps time
const std::vector<int> &steamStillRecipes();
bool steamStillDraw(VaultPatch &, int recipe, uint32_t seed);   // one of them (-1: any), a little moved and still so; false: it is none
constexpr int SteamPage = 722;              // the second page is so much lower than the first
int steamPage(int k);
void steamSpot(int k, float &x, float &y);  // as if both pages were one sheet
bool steamIdle(const float *v, int k);      // nothing would be heard of it
} // namespace amalthea
