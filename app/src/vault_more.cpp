// SPDX-License-Identifier: GPL-3.0-or-later
// VAULT's machines from the fifth on, in the order of the shelf.
#include "vault_acxel.hpp"
#include "vault_fizmo.hpp"
#include "vault_fs1r.hpp"
#include "vault_gendyn.hpp"
#include "vault_jd990.hpp"
#include "vault_k5000.hpp"
#include "vault_luna.hpp"
#include "vault_mask1.hpp"
#include "vault_pliant.hpp"
#include "vault_steam.hpp"
#include "vault_vcs3.hpp"
#include "vault_virus.hpp"
#include "vault_wavestation.hpp"
namespace amalthea {
const VaultMore &vaultWavestationMore();
static const VaultMore &virusMore() { static const VaultMore m{vaultVirus, vaultVirusEngine, vaultVirusPhrase, &vaultVirusLook, virusThere, virusRecipeFaults}; return m; }
static const VaultMore &fs1rMore() { static const VaultMore m{vaultFs1r, vaultFs1rEngine, vaultFs1rPhrase, &vaultFs1rLook, fs1rThere, fs1rRecipeFaults}; return m; }
static const VaultMore &k5000More() { static const VaultMore m{vaultK5000, vaultK5000Engine, vaultK5000Phrase, &vaultK5000Look, k5000There, k5000RecipeFaults}; return m; }
static const VaultMore &vcs3More() { static const VaultMore m{vaultVcs3, vaultVcs3Engine, vaultVcs3Phrase, &vaultVcs3Look, vcs3There, vcs3RecipeFaults}; return m; }
static const VaultMore &pliantMore() { static const VaultMore m{vaultPliant, vaultPliantEngine, vaultPliantPhrase, &vaultPliantLook, pliantThere, pliantRecipeFaults}; return m; }
static const VaultMore &fizmoMore() { static const VaultMore m{vaultFizmo, vaultFizmoEngine, vaultFizmoPhrase, &vaultFizmoLook, fizmoThere, fizmoRecipeFaults}; return m; }
static const VaultMore &jd990More() { static const VaultMore m{vaultJd990, vaultJd990Engine, vaultJd990Phrase, &vaultJd990Look, jd990There, jd990RecipeFaults}; return m; }
static const VaultMore &acxelMore() { static const VaultMore m{vaultAcxel, vaultAcxelEngine, vaultAcxelPhrase, &vaultAcxelLook, acxelThere, acxelRecipeFaults}; return m; }
static const VaultMore &gendynMore() { static const VaultMore m{vaultGendyn, vaultGendynEngine, vaultGendynPhrase, &vaultGendynLook, gendynThere, gendynRecipeFaults}; return m; }
static const VaultMore &lunaMore() { static const VaultMore m{vaultLuna, vaultLunaEngine, vaultLunaPhrase, &vaultLunaLook, lunaThere, lunaRecipeFaults}; return m; }
static const VaultMore &steamMore() { static const VaultMore m{vaultSteam, vaultSteamEngine, vaultSteamPhrase, &vaultSteamLook, steamThere, steamRecipeFaults}; return m; }
static const VaultMore &mask1More() { static const VaultMore m{vaultMask1, vaultMask1Engine, vaultMask1Phrase, &vaultMask1Look, mask1There, mask1RecipeFaults}; return m; }
const VaultMore *vaultMore(int k) { return k == VmWavestation - VmMore ? &vaultWavestationMore() : k == VmVirus - VmMore ? &virusMore() : k == VmFs1r - VmMore ? &fs1rMore() : k == VmK5000 - VmMore ? &k5000More() : k == VmVcs3 - VmMore ? &vcs3More() : k == VmPliant - VmMore ? &pliantMore() : k == VmFizmo - VmMore ? &fizmoMore() : k == VmJd990 - VmMore ? &jd990More() : k == VmAcxel - VmMore ? &acxelMore() : k == VmGendyn - VmMore ? &gendynMore() : k == VmLuna - VmMore ? &lunaMore() : k == VmSteam - VmMore ? &steamMore() : k == VmMask1 - VmMore ? &mask1More() : nullptr; }
} // namespace amalthea
