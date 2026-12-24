// SPDX-License-Identifier: GPL-3.0-or-later
// The FS1R's recipes and how they are written (vault_fs1r.cpp): what differs from fs1rStart, "place:values" by place in the voice (0),
// the part (260) and what parts share (294), all in hexadecimal; and the sequence, one of ninety (0: none).
enum : uint8_t { PhBass, PhLead, PhSeq, PhHit, PhDrone, PhArp, PhPad, PhStab, PhSlow, PhTalk, PhChant, PhMelody, Phrases };
struct FsRecipe { const char *name, *family, *text; uint8_t sequence, phrase; };
#include "vault_fs1r_recipes.inc"
constexpr int Count = int(sizeof Recipes / sizeof *Recipes);
#include "vault_fs1r_loudness.inc"
std::vector<std::string> faults;
void read(int r, float *v) {
  const auto &q = Recipes[r]; FsMemory m = fs1rStart(); uint8_t *const all[] = {m.voice, m.part, m.common}; const int from[] = {0, 608, 660, 740}; auto digit = [](char c) { return c >= 'a' ? c - 'a' + 10 : c - '0'; };
  for (const char *c = q.text; *c;) { int at = digit(c[0]) * 256 + digit(c[1]) * 16 + digit(c[2]); c += 4; for (; *c && *c != ' '; c += 2, ++at) { if (at >= from[3]) { faults.push_back(std::string(q.name) + ": a place too far"); break; } const int h = at >= from[2] ? 2 : at >= from[1] ? 1 : 0; all[h][at - from[h]] = uint8_t(digit(c[0]) * 16 + digit(c[1])); } if (*c) ++c; }
  FsMemory back = fs1rStart(); for (int k = 0; k < int(T().q.size()); ++k) { if (T().f[size_t(k)].home == HmOwn) continue; const int x = fs1rRead(m, k); v[k] = fs1rFrom(k, x); if (fs1rWhole(k, v[k]) != x) faults.push_back(std::string(q.name) + ": " + P(k).id + " " + std::to_string(x)); fs1rWrite(back, k, x); }
  for (int h = 0; h < 3; ++h) { const uint8_t *a[] = {back.voice, back.part, back.common}; for (int i = 0; i < from[h + 1] - from[h]; ++i) if (all[h][i] != a[h][i]) { faults.push_back(std::string(q.name) + ": no control holds " + std::to_string(from[h] + i) + ", " + std::to_string(all[h][i]) + " " + std::to_string(a[h][i])); break; } }
  v[fs1rAt(FsPlay, FpVolume)] = r < int(sizeof Fs1rLoudness) ? float(Fs1rLoudness[r]) * .01f : .5f; v[fs1rAt(FsSequence, FqWhich)] = fs1rFrom(fs1rAt(FsSequence, FqWhich), q.sequence); v[fs1rAt(FsSequence, FqScratch)] = 128.f / 255;
}

// ---- what a recipe is heard with when PLAY is on: sixteenths, in C
const VaultPhraseNote nBass[] = {{0,3,36,110,0},{4,1,36,82,0},{7,2,48,96,0},{10,3,39,100,0},{14,1,43,84,0},{16,5,34,108,0},{23,1,46,80,0},{25,3,41,98,0},{30,2,36,88,0},{32,3,36,110,0},{38,1,48,90,0},{40,4,44,102,20},{46,1,43,84,0},{48,6,31,108,0},{56,2,43,86,0},{59,1,46,92,0},{61,3,35,98,0}};
const VaultPhraseNote nLead[] = {{0,5,60,98,10},{6,3,63,86,0},{10,9,68,104,60},{22,2,67,84,0},{25,6,62,96,30},{34,3,58,88,0},{38,16,65,106,90},{56,2,63,82,0},{59,4,60,92,0},{64,7,70,102,40},{73,4,68,90,0},{79,14,63,104,100}};
const VaultPhraseNote nSeq[] = {{0,1,36,112,0},{2,1,60,88,0},{3,1,48,74,0},{5,1,55,96,0},{7,1,63,80,0},{8,1,36,104,0},{10,2,58,100,0},{13,1,48,82,0},{14,1,67,90,0},{16,1,33,112,0},{18,1,57,88,0},{19,1,45,74,0},{21,1,52,96,0},{23,1,60,80,0},{24,1,33,104,0},{26,2,64,102,0},{29,1,45,82,0},{31,1,55,90,0}};
const VaultPhraseNote nHit[] = {{0,1,48,116,0},{2,1,64,82,0},{5,2,43,102,0},{6,1,70,76,0},{8,1,48,98,0},{11,2,57,112,0},{12,1,75,80,0},{15,1,50,86,0},{16,2,36,118,0},{18,1,60,84,0},{21,1,65,100,0},{22,1,48,72,0},{24,2,41,108,0},{28,1,72,88,0},{29,1,55,92,0},{31,1,46,74,0}};
const VaultPhraseNote nDrone[] = {{0,94,36,86,40},{6,86,43,74,60},{96,62,34,88,80},{102,54,41,74,40}};
const VaultPhraseNote nArp[] = {{0,1,48,104,0},{1,1,55,80,0},{3,1,62,92,0},{4,1,67,76,0},{6,1,58,98,0},{8,1,50,84,0},{9,1,65,94,0},{11,1,70,86,0},{12,1,55,82,0},{14,1,62,90,0},{16,1,44,104,0},{17,1,51,80,0},{19,1,60,92,0},{20,1,67,76,0},{22,1,55,98,0},{24,1,48,84,0},{25,1,63,94,0},{27,1,70,86,0},{28,1,56,82,0},{30,1,60,90,0}};
const VaultPhraseNote nPad[] = {{0,30,48,82,30},{0,30,55,78,30},{1,29,62,80,30},{2,28,67,76,50},{32,30,44,84,30},{32,30,51,76,30},{33,29,60,80,40},{34,28,67,76,60},{64,30,46,84,30},{64,30,53,76,40},{65,29,62,78,40},{66,28,69,80,70},{96,30,41,82,40},{96,30,56,76,40},{97,29,60,78,50},{98,28,68,76,80}};
const VaultPhraseNote nStab[] = {{0,2,48,112,0},{0,2,55,104,0},{0,2,62,106,0},{3,1,48,84,0},{3,1,55,80,0},{3,1,62,82,0},{10,2,44,106,0},{10,2,51,98,0},{10,2,60,102,0},{16,3,46,112,0},{16,3,53,104,0},{16,3,62,106,0},{20,1,46,82,0},{20,1,53,78,0},{20,1,62,82,0},{27,2,41,104,0},{27,2,56,96,0},{27,2,60,100,0}};
const VaultPhraseNote nSlow[] = {{0,31,48,82,40},{20,26,62,84,60},{48,30,53,82,50},{66,28,69,90,90},{80,30,46,84,30},{100,26,65,86,70},{116,12,60,82,60}};
const VaultPhraseNote nTalk[] = {{0,58,48,100,20},{64,28,53,98,0},{96,28,44,102,0},{128,58,51,100,40},{192,28,55,98,0},{224,30,46,102,0}};          // (a sequence says all it has to)
const VaultPhraseNote nChant[] = {{0,60,48,92,20},{0,60,55,84,20},{0,60,60,88,20},{64,60,44,92,30},{64,60,56,84,30},{64,60,60,88,30},{128,60,46,92,20},{128,60,53,84,20},{128,60,62,88,40},{192,60,41,92,20},{192,60,56,84,20},{192,60,60,88,60}};
const VaultPhraseNote nMelody[] = {{0,3,60,98,0},{3,4,65,86,0},{8,2,67,92,0},{12,5,72,100,20},{19,2,63,82,0},{22,4,65,94,0},{28,3,58,88,0},{32,5,60,98,0},{38,2,68,84,0},{41,4,67,100,30},{47,2,62,82,0},{50,3,63,94,0},{54,8,70,102,50}};
#define PH(n, l) {n, int(sizeof n / sizeof *n), l}
const VaultPhrase PhraseTable[Phrases] = {PH(nBass, 64), PH(nLead, 96), PH(nSeq, 32), PH(nHit, 32), PH(nDrone, 160), PH(nArp, 32), PH(nPad, 128), PH(nStab, 32), PH(nSlow, 128), PH(nTalk, 256), PH(nChant, 256), PH(nMelody, 64)};
#undef PH
uint32_t scopes(int r) {
  auto b = [](std::initializer_list<int> l) { uint32_t m = 0; for (int k : l) m |= 1u << k; return m; };
  switch (Recipes[std::clamp(r, 0, Count - 1)].phrase) {
    case PhBass: return b({VqBass, VqOstinato}); case PhLead: return b({VqLead, VqOstinato}); case PhSeq: return b({VqOstinato, VqBass, VqArp}); case PhHit: return b({VqPercussion, VqOstinato}); case PhArp: return b({VqArp, VqOstinato, VqLead}); case PhStab: return b({VqChords, VqArp, VqOstinato}); case PhPad: case PhChant: return b({VqChords, VqDrone, VqHands}); case PhSlow: return b({VqLead, VqDrone, VqChords}); case PhMelody: return b({VqLead, VqArp, VqOstinato}); case PhTalk: return b({VqLead, VqDrone, VqBass}); default: return b({VqDrone});
  }
}
