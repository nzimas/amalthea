// SPDX-License-Identifier: GPL-3.0-or-later
// The Virus C's recipes and how they are written (vault_virus.cpp): its factory sounds, what differs from VirusStart.
enum : uint8_t { PhBass, PhLead, PhSeq, PhHit, PhDrone, PhArp, PhPad, PhStab, PhSlow, PhHold, PhFunk, PhMelody, Phrases };
struct ViRecipe { const char *name, *family, *text; uint8_t phrase; };
#include "vault_virus_recipes.inc"
constexpr int Count = int(sizeof Recipes / sizeof *Recipes);
#include "vault_virus_loudness.inc"
std::vector<std::string> faults;
void read(int r, float *v) {
  const auto &q = Recipes[r]; const int out = T().of[ViVolume]; v[out] = r < int(sizeof VirusLoudness) ? float(VirusLoudness[r]) * .01f : .5f;
  auto digit = [](char c) { return c >= 'a' ? c - 'a' + 10 : c - '0'; };
  for (const char *c = q.text; *c; c += 4) { const int n = digit(c[0]) * 16 + digit(c[1]), x = digit(c[2]) * 16 + digit(c[3]), k = T().of[size_t(n)]; if (k < 0) { faults.push_back(std::string(q.name) + ": no control " + std::to_string(n)); continue; } v[k] = virusFrom(k, x); if (virusWhole(k, v[k]) != x) faults.push_back(std::string(q.name) + ": " + P(k).id + " " + std::to_string(x)); }
}

// ---- what a recipe is heard with when PLAY is on: sixteenths, in C
const VaultPhraseNote nBass[] = {{0,6,36,108,0},{7,1,36,78,0},{10,2,48,96,0},{13,3,43,90,0},{16,5,34,106,0},{22,2,46,88,0},{24,4,41,98,0},{29,3,39,90,0},{32,7,36,110,40},{40,1,51,84,0},{42,2,48,96,0},{45,3,46,90,0},{48,6,32,108,0},{55,1,44,80,0},{57,3,39,94,0},{61,3,35,100,0}};
const VaultPhraseNote nLead[] = {{0,6,60,96,20},{6,5,67,92,0},{12,11,65,104,70},{24,3,63,86,0},{27,8,58,94,40},{36,4,62,90,0},{40,15,55,106,90},{56,3,60,84,0},{59,4,63,90,0},{64,9,68,100,30},{74,5,65,90,0},{80,14,67,108,100}};
const VaultPhraseNote nSeq[] = {{0,1,36,110,0},{1,1,48,74,0},{3,1,55,92,0},{4,1,36,86,0},{6,1,58,104,0},{7,1,48,72,0},{9,1,51,96,0},{10,1,36,84,0},{12,2,60,106,0},{14,1,43,82,0},{15,1,55,76,0},{16,1,32,110,0},{17,1,44,74,0},{19,1,51,92,0},{20,1,32,86,0},{22,1,56,104,0},{23,1,44,72,0},{25,1,48,96,0},{26,1,32,84,0},{28,2,63,106,0},{30,1,39,82,0},{31,1,51,76,0}};
const VaultPhraseNote nHit[] = {{0,1,48,118,0},{3,1,60,84,0},{4,2,41,104,0},{7,1,67,78,0},{8,1,48,96,0},{10,2,55,112,0},{13,1,72,82,0},{14,1,48,70,0},{16,2,36,118,0},{19,1,58,88,0},{20,1,63,100,0},{23,1,48,74,0},{24,2,44,108,0},{27,1,70,86,0},{29,1,55,94,0},{31,1,48,72,0}};
const VaultPhraseNote nDrone[] = {{0,92,36,84,40},{4,86,43,72,60},{96,60,32,86,80},{100,54,46,72,40}};
const VaultPhraseNote nArp[] = {{0,1,48,104,0},{2,1,55,84,0},{4,1,63,92,0},{5,1,60,76,0},{7,1,67,98,0},{9,1,55,82,0},{10,1,70,94,0},{12,1,63,88,0},{14,1,60,80,0},{16,1,44,104,0},{18,1,51,84,0},{20,1,60,92,0},{21,1,56,76,0},{23,1,63,98,0},{25,1,51,82,0},{26,1,67,94,0},{28,1,60,88,0},{30,1,56,80,0}};
const VaultPhraseNote nPad[] = {{0,29,48,80,30},{0,29,55,76,30},{1,28,63,78,30},{2,27,70,74,50},{32,29,44,82,30},{32,29,55,74,30},{33,28,60,78,40},{34,27,67,74,60},{64,29,41,82,30},{64,29,53,74,40},{65,28,60,76,40},{66,27,68,78,70},{96,29,43,80,40},{96,29,53,74,40},{97,28,58,76,50},{98,27,65,74,80}};
const VaultPhraseNote nStab[] = {{0,2,48,112,0},{0,2,55,104,0},{0,2,63,106,0},{6,1,48,88,0},{6,1,55,84,0},{6,1,63,86,0},{11,2,46,104,0},{11,2,53,96,0},{11,2,62,100,0},{16,3,44,112,0},{16,3,51,104,0},{16,3,60,106,0},{22,1,44,84,0},{22,1,51,80,0},{22,1,60,84,0},{26,1,43,104,0},{26,1,53,96,0},{26,1,58,100,0},{29,2,43,92,0},{29,2,50,86,0},{29,2,58,90,0}};
const VaultPhraseNote nSlow[] = {{0,30,48,80,40},{16,30,60,84,60},{48,28,55,80,50},{64,30,67,90,90},{80,28,44,82,30},{96,30,63,86,70},{112,15,58,82,60}};
const VaultPhraseNote nHold[] = {{0,26,48,108,40},{32,22,60,100,60},{64,18,43,112,0},{88,6,55,92,0}};
const VaultPhraseNote nFunk[] = {{0,2,36,118,0},{3,1,36,76,0},{5,1,48,102,0},{8,1,34,92,0},{10,2,46,110,0},{14,1,41,84,0},{16,2,36,116,0},{19,1,39,90,0},{21,1,48,78,0},{22,2,51,108,0},{25,1,48,88,0},{27,1,53,104,0},{29,1,41,80,0},{30,2,54,112,0}};
const VaultPhraseNote nMelody[] = {{0,4,60,98,0},{4,3,67,84,0},{8,2,63,92,0},{11,5,70,100,20},{18,2,65,82,0},{20,4,62,94,0},{26,5,55,88,0},{32,4,58,98,0},{36,2,65,84,0},{39,4,68,102,30},{45,2,63,82,0},{48,3,60,94,0},{52,2,56,84,0},{55,8,67,104,50}};
#define PH(n, l) {n, int(sizeof n / sizeof *n), l}
const VaultPhrase PhraseTable[Phrases] = {PH(nBass, 64), PH(nLead, 96), PH(nSeq, 32), PH(nHit, 32), PH(nDrone, 160), PH(nArp, 32), PH(nPad, 128), PH(nStab, 32), PH(nSlow, 128), PH(nHold, 96), PH(nFunk, 32), PH(nMelody, 64)};
#undef PH
uint32_t scopes(int r) {
  auto b = [](std::initializer_list<int> l) { uint32_t m = 0; for (int k : l) m |= 1u << k; return m; };
  switch (Recipes[std::clamp(r, 0, Count - 1)].phrase) {
    case PhBass: case PhFunk: return b({VqBass, VqOstinato}); case PhLead: return b({VqLead, VqOstinato}); case PhSeq: return b({VqOstinato, VqBass, VqArp}); case PhHit: return b({VqPercussion, VqOstinato}); case PhArp: return b({VqArp, VqOstinato, VqLead}); case PhStab: return b({VqChords, VqArp, VqOstinato}); case PhPad: return b({VqChords, VqDrone, VqHands}); case PhSlow: return b({VqLead, VqDrone, VqChords}); case PhMelody: return b({VqLead, VqArp, VqOstinato}); case PhHold: return b({VqPercussion, VqLead, VqDrone}); default: return b({VqDrone});
  }
}
