// SPDX-License-Identifier: GPL-3.0-or-later
// The Wavestation's recipes and how they are written (vault_wavestation.cpp). Letters A to D open a wave; B, C and D begin as A is.
//   w its wave (89 up: single turns)  t semitones  c cents  l level  b bus
//   f cutoff/tracking/exciter   m source/amount[/source/amount] of the cutoff   e L0/T1/L1/T2/L2/T3/L3/T4/velocity (ENVELOPE 1)
//   a T1/L1/T2/L2/T3/L3/T4/velocity (AMPLIFIER)   x source/amount of the level   k key to pan   p source/amount of the pitch   r ramp/time
//   o rate/amount/delay/shape (LFO 1)   q rate/amount/shape (LFO 2)   s steps/waves/tuning/rhythm/time/crossfade/dice (WAVE SEQUENCE)
// then "." and what is common: vx, vy the four points of the MIX ENVELOPE  vt its times  vl loop  ja, jb source/amount
//   u, v an effect by its number in the instrument, then its dials   ser  c, d buses' mixes  uni  leg
enum : uint8_t { PhPad, PhMotion, PhWave, PhBell, PhStruck, PhBass, PhLead, PhArp, PhKeys, PhDrone, PhSlow, Phrases };
struct WsRecipe { const char *name, *family, *text; uint8_t phrase; };
#include "vault_wavestation_recipes.inc"
constexpr int Count = int(sizeof Recipes / sizeof *Recipes);
#include "vault_wavestation_loudness.inc"
std::vector<std::string> faults;
void read(int r, float *v) {
  const auto &q = Recipes[r]; v[WcVolume] = r < int(sizeof WavestationLoudness) ? float(WavestationLoudness[r]) * .01f : .5f; auto fault = [&](const std::string &s) { faults.push_back(std::string(q.name) + ": " + s); };
  int w = -1; bool common = false; int waves = 1; const char *c = q.text;
  while (*c) {
    while (*c == ' ') ++c; const char *b = c; while (*c && *c != ' ') ++c; const std::string t(b, c); if (t.empty()) break; if (t == ".") { common = true; continue; }
    if (!common && t.size() == 1 && t[0] >= 'A' && t[0] <= 'D') { w = t[0] - 'A'; if (w) { std::copy(v, v + WsWaveControls, v + wsWave(w, 0)); waves = std::max(waves, w == 2 && waves == 1 ? 2 : 4); } continue; }
    size_t n = 0; while (n < t.size() && std::isalpha(static_cast<unsigned char>(t[n]))) ++n; const std::string id = t.substr(0, n); std::vector<double> x; const char *d = t.c_str() + n; while (*d) { char *e = nullptr; const double a = std::strtod(d, &e); if (e == d) { fault("what is " + t); break; } x.push_back(a); d = e; if (*d == '/') ++d; }
    auto put = [&](int k, size_t i) { if (i < x.size()) v[k] = from(k, x[i]); }; auto run = [&](std::initializer_list<int> l) { size_t i = 0; for (int k : l) put(common ? k : wsWave(w, k), i++); if (x.size() > l.size()) fault("too many in " + t); };
    if (common) {
      if (id == "vx") run({WcX, WcX + 1, WcX + 2, WcX + 3}); else if (id == "vy") run({WcY, WcY + 1, WcY + 2, WcY + 3}); else if (id == "vt") run({WcT, WcT + 1, WcT + 2, WcT + 3}); else if (id == "vl") run({WcLoop}); else if (id == "ja") run({WcSourceAC, WcAmountAC}); else if (id == "jb") run({WcSourceBD, WcAmountBD});
      else if (id == "u" || id == "v") { int k = -1; for (int i = 0; i < WsEffects; ++i) if (!x.empty() && Fx[i].number == int(x[0])) k = i; if (k < 0) { fault("no effect " + t); continue; } const int u = id == "v"; fxAt(v, u, k); for (size_t i = 1; i < x.size() && i <= size_t(WsFxDials); ++i) { const auto &dial = Fx[k].dial[i - 1]; if (dial.param < 0 || x[i] < dial.least || x[i] > dial.most) fault("out of range: " + t); v[(u ? int(WcFx2) : int(WcFx1)) + int(i)] = dialFrom(Fx[k], int(i) - 1, x[i]); } }
      else if (id == "ser") v[WcPlace] = vaultAt(P(WcPlace), 1); else if (id == "c") run({WcMixC}); else if (id == "d") run({WcMixD}); else if (id == "uni") v[WcMode] = vaultAt(P(WcMode), 1); else if (id == "leg") v[WcMode] = vaultAt(P(WcMode), 2); else fault("no " + t); continue;
    }
    if (w < 0) { fault("whose is " + t); continue; }
    if (id == "w") run({WwWave}); else if (id == "t") run({WwSemi}); else if (id == "c") run({WwFine}); else if (id == "l") run({WwLevel}); else if (id == "b") run({WwBus}); else if (id == "f") run({WwCut, WwTrack, WwExcite}); else if (id == "m") run({WwCutSource1, WwCutAmount1, WwCutSource2, WwCutAmount2}); else if (id == "e") run({WwE0, WwT1, WwE1, WwT2, WwE2, WwT3, WwE3, WwT4, WwEVelocity});
    else if (id == "a") { run({WwA1, WwAL1, WwA2, WwAL2, WwA3, WwAL3, WwA4, WwAVelocity}); if (x.size() < 7) fault("seven numbers in " + t); } else if (id == "x") run({WwAmpSource, WwAmpAmount}); else if (id == "k") run({WwPan}); else if (id == "p") run({WwPitchSource, WwPitchAmount}); else if (id == "r") run({WwRamp, WwRampTime}); else if (id == "o") run({WwRate1, WwDepth1, WwDelay1, WwShape1}); else if (id == "q") run({WwRate2, WwDepth2, WwShape2}); else if (id == "s") run({WwSteps, WwSeries, WwTunes, WwRhythm, WwTime, WwFade, WwDice}); else fault("no " + t);
  }
  v[WcWaves] = vaultAt(P(WcWaves), waves == 1 ? 0 : waves == 2 ? 1 : 2);
}

// ---- what a recipe is heard with when PLAY is on: sixteenths, in C
const VaultPhraseNote nPad[] = {{0,29,48,84,20},{0,29,55,78,20},{1,28,62,80,20},{2,27,67,78,40},{32,29,44,84,20},{32,29,55,76,20},{33,28,60,80,30},{34,27,67,76,50},{64,29,41,84,20},{64,29,53,76,30},{65,28,60,78,30},{66,27,67,80,60},{96,29,43,82,30},{96,29,53,76,30},{97,28,58,78,40},{98,27,65,76,70}};
const VaultPhraseNote nMotion[] = {{0,60,48,88,20},{0,60,60,80,20},{4,56,67,80,30},{64,60,44,88,20},{64,60,60,78,20},{68,56,63,80,40}};
const VaultPhraseNote nWave[] = {{0,46,36,96,0},{0,46,48,88,0},{8,38,55,84,0},{48,46,39,94,0},{48,46,51,86,0},{56,38,58,84,0}};
const VaultPhraseNote nBell[] = {{0,6,72,100,0},{6,6,79,84,0},{12,8,67,92,0},{20,4,74,76,0},{24,12,63,96,0},{36,6,70,86,0},{42,6,82,72,0},{48,10,60,100,0},{58,6,75,80,0},{64,8,65,94,0},{72,4,77,78,0},{76,20,72,90,0}};
const VaultPhraseNote nStruck[] = {{0,2,60,108,0},{3,2,67,80,0},{6,2,70,92,0},{8,2,63,84,0},{11,3,72,104,0},{16,2,58,100,0},{19,2,65,78,0},{22,2,74,96,0},{24,2,62,84,0},{27,4,70,102,0}};
const VaultPhraseNote nBass[] = {{0,6,36,108,0},{7,1,36,78,0},{10,2,48,96,0},{13,3,43,90,0},{16,5,34,106,0},{22,2,46,88,0},{24,4,41,98,0},{29,3,39,90,0},{32,7,36,110,40},{40,1,51,84,0},{42,2,48,96,0},{45,3,46,90,0},{48,6,32,108,0},{55,1,44,80,0},{57,3,39,94,0},{61,3,35,100,0}};
const VaultPhraseNote nLead[] = {{0,6,60,96,20},{6,5,67,92,0},{12,11,65,104,70},{24,3,63,86,0},{27,8,58,94,40},{36,4,62,90,0},{40,15,55,106,90},{56,3,60,84,0},{59,4,63,90,0},{64,9,68,100,30},{74,5,65,90,0},{80,14,67,108,100}};
const VaultPhraseNote nArp[] = {{0,1,60,104,0},{2,1,67,84,0},{4,1,75,92,0},{5,1,72,76,0},{7,1,79,98,0},{9,1,67,82,0},{10,1,82,94,0},{12,1,75,88,0},{14,1,72,80,0},{16,1,56,104,0},{18,1,63,84,0},{20,1,72,92,0},{21,1,68,76,0},{23,1,75,98,0},{25,1,63,82,0},{26,1,79,94,0},{28,1,72,88,0},{30,1,68,80,0}};
const VaultPhraseNote nKeys[] = {{0,7,48,100,0},{0,7,63,92,0},{0,7,67,90,0},{0,7,70,94,0},{10,3,72,84,0},{14,2,70,78,0},{16,7,44,98,0},{16,7,60,90,0},{16,7,63,88,0},{16,7,67,94,0},{26,5,75,86,0},{32,7,41,100,0},{32,7,60,90,0},{32,7,63,88,0},{32,7,68,94,0},{42,5,72,84,0},{48,12,43,98,0},{48,12,58,90,0},{48,12,62,88,0},{48,12,65,96,0}};
const VaultPhraseNote nDrone[] = {{0,92,36,88,40},{4,86,43,76,60},{96,60,32,90,80},{100,54,46,76,40}};
const VaultPhraseNote nSlow[] = {{0,30,48,84,40},{16,30,60,86,60},{48,28,55,82,50},{64,30,67,90,90},{80,28,44,84,30},{96,30,63,86,70},{112,15,58,84,60}};
#define PH(n, l) {n, int(sizeof n / sizeof *n), l}
const VaultPhrase PhraseTable[Phrases] = {PH(nPad, 128), PH(nMotion, 128), PH(nWave, 96), PH(nBell, 96), PH(nStruck, 32), PH(nBass, 64), PH(nLead, 96), PH(nArp, 32), PH(nKeys, 64), PH(nDrone, 160), PH(nSlow, 128)};
#undef PH
uint32_t scopes(int r) {
  auto b = [](std::initializer_list<int> l) { uint32_t m = 0; for (int k : l) m |= 1u << k; return m; };
  switch (Recipes[std::clamp(r, 0, Count - 1)].phrase) {
    case PhPad: return b({VqChords, VqDrone, VqHands}); case PhMotion: case PhWave: return b({VqDrone, VqChords}); case PhBell: return b({VqLead, VqArp, VqHands, VqOstinato}); case PhStruck: return b({VqOstinato, VqArp, VqLead, VqPercussion}); case PhBass: return b({VqBass, VqOstinato}); case PhLead: return b({VqLead, VqOstinato}); case PhArp: return b({VqArp, VqOstinato, VqLead}); case PhKeys: return b({VqChords, VqHands, VqArp}); case PhSlow: return b({VqLead, VqDrone, VqChords}); default: return b({VqDrone});
  }
}
