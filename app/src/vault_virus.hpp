#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// The Virus C's controls and its choices (docs/VIRUS-C.md). Table, draws, recipes: vault_virus.cpp; its sound, its own synthesis program
// translated instruction by instruction (vault_virus_core*), played by vault_virus_dsp.cpp; panel: vault_virus_ui.cpp. The memory
// the program starts from is made from Access's own update file, which the player brings (vault_rom.hpp).
// A control is known by the instrument's own number for it: 0 .. 127 its page A, 128 .. 255 its page B; the table's order is the panel's.
#include "vault.hpp"
#include "vault_dsp.hpp"
#include <string>
#include <vector>
namespace amalthea {
constexpr int VmVirus = VmMore + 1;
constexpr int ViNone = -1, ViVolume = 256;   // (VAULT's own VOLUME, after the instrument)
const VaultMachine &vaultVirus();
std::unique_ptr<VaultEngine> vaultVirusEngine();
const VaultPhrase &vaultVirusPhrase(int recipe);
extern const VaultLook vaultVirusLook;
const std::vector<std::string> &virusRecipeFaults();
int virusOf(int number);                       // the control of that number (-1: none)
int virusNumber(int param);                    // and back
int virusWhole(int param, float v);            // the instrument's own value for it
float virusFrom(int param, int whole);
extern const uint8_t VirusStart[256];          // a sound with nothing in it, as the instrument's own "- Init -" has it: what is no control stays so
// The panel's units: controls that share a place on it, one unit shown at a time.
struct ViUnit { const char *name; int first, count; uint8_t row, group; };   // group: those that share a place (its SELECT)
constexpr int ViUnits = 20, ViGroups = 7;
const ViUnit &virusUnit(int k);
int virusUnitOf(int param);
bool virusDest(const float *v, int number);    // the matrix moves that control
void virusPlace(int param, float &x, float &y);
int virusRow(int param, int d);
int virusPress(int param);
void virusRest();   // what was read of them is let go once nobody plays it (read again when next asked for)
bool virusThere();                             // its ROM is on the card
unsigned virusSkipped();                       // how often the program went where no translation is (0, always)
void virusSound(const float *v, uint8_t *out256);   // the whole sound as the instrument is sent it
const float *virusWave(int wave);              // 0 .. 63: ViShape points of it, -1 .. 1 (null: no file)
constexpr int ViShape = 128;
} // namespace amalthea
