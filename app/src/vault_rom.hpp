// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// ROMs of VAULT's machines that their owners bring: none is in this repository or in the app. Files are known by what is in them, never by
// their names. The memory an instrument wakes in is made from its own ROM and from what its program adds to it after the switch
// (vault_rom_*.inc: copies told by place, and what is nowhere in the ROM). Every file and every result is checked (sha256).
#include <cstdint>
#include <string>
#include <vector>
namespace amalthea {
std::string vaultRomFolder(const char *name, const char *environment);   // AMALTHEA / name on the SD card (mounted when first asked for), or where the environment says
std::vector<uint8_t> virusFromUpdate(const std::string &folder);   // first_c_650x352.mid of OS 6.5 -> its memory after the switch; empty: not there
struct WavestationRom { std::vector<uint8_t> rom, wave[4], first, ram, start; };   // wave: WS3P7, WS3P8, WS3P9, WS4P0
bool wavestationFromRoms(const std::string &folder, WavestationRom &);
struct FizmoFiles { std::vector<uint8_t> system, wave; bool own = false; };   // Ensoniq's update of OS 1.10 as it was given out, a MIDI file; 4 MB of waves, words with the high byte first (own: read out of an instrument)
bool fizmoFromFiles(const std::string &folder, FizmoFiles &);      // false: one is missing (what is there is filled in)
struct Jd990Files { std::vector<uint8_t> program, wave; };       // system 1.05, low byte first as it was read out; waves A, B and C, 2 MB each, as they lie in their chips
bool jd990FromFiles(const std::string &folder, Jd990Files &);
} // namespace amalthea
