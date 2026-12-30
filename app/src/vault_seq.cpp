// SPDX-License-Identifier: GPL-3.0-or-later
// VAULT's sequencer (vault_seq.hpp, docs/VAULT.md): our own code; what it knows of music is in the tables.
//
// Every choice is a hash of where it stands (the seed, what is being decided, which note, which cycle), never the next number
// of a running generator: cycle 37 can be asked for alone, and asking twice gives the same.
//
// A line is made whole first, its HOME, against the tonic: a motif and its repeats, a run, a walk, a cell. Then the cycle's
// variation is laid over it, then the harmony of that moment bends it: a strong note goes to the nearest chord tone, a bass
// follows the root. So a line stays itself through changes of chord, and home always comes back.
//
// A name is a frame, never a piece. A rhythm's bar says how dense it is, where it leans, how close its notes may come; the seed
// strikes its own (cast). A line says how it moves; its cells, loops, voicings and turns are the seed's. Two seeds of one name
// share a manner and hardly ever a bar.
#include "vault_seq.hpp"
#include "habits.hpp"
#include "core.hpp"
#include "vault.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
namespace amalthea {
namespace {
// ---- chance
inline uint32_t stir(uint32_t x) { x ^= x >> 16; x *= 0x7feb352du; x ^= x >> 15; x *= 0x846ca68bu; return x ^ (x >> 16); }
inline uint32_t bits(uint32_t seed, uint32_t what, uint32_t i = 0, uint32_t e = 0) { return stir(stir(stir(seed + what * 0x9e3779b9u) + i * 0x85ebca6bu) + e * 0xc2b2ae35u); }
inline float chance(uint32_t seed, uint32_t what, uint32_t i = 0, uint32_t e = 0) { return float(bits(seed, what, i, e) >> 8) / 16777216.f; }
inline int among(int n, uint32_t seed, uint32_t what, uint32_t i = 0, uint32_t e = 0) { return n > 1 ? int(chance(seed, what, i, e) * float(n)) % n : 0; }
struct Dice { uint32_t s, n = 0; float f() { return chance(s, 0xd1ceu, n++); } int of(int k) { return k > 1 ? int(f() * float(k)) % k : 0; } int in(int a, int b) { return a + of(b - a + 1); } bool odds(float p) { return f() < p; } };
int wrap(int x, int n) { return ((x % n) + n) % n; }
int below(int x, int n) { return (x - wrap(x, n)) / n; }

// ---- the key: a ladder of notes. A scale of five to eight keeps its own; a longer one (CHROMATIC) lends its nearest minor.
struct Key {
  int n = 7, root = 0; std::array<int, 12> semi{{0, 2, 3, 5, 7, 8, 10}}; std::array<int, 7> seven{{0, 1, 2, 3, 4, 5, 6}};   // seven: the seven degrees as rungs
  int at(int p) const { return root + 12 * below(p, n) + semi[size_t(wrap(p, n))]; }
  int rung(int semis) const { const int o = below(semis, 12), s = wrap(semis, 12); int best = 0, d = 99; for (int k = 0; k <= n; ++k) { const int v = k == n ? 12 : semi[size_t(k)], a = std::abs(v - s); if (a < d) { d = a; best = k; } } return o * n + best; }
  int degree(int z) const { return below(z, 7) * n + seven[size_t(wrap(z, 7))]; }                      // a degree, 0 the tonic, as a rung
  // z degrees above the rung r, as chords count them: a third, a fifth, whatever the scale
  int above(int r, int z) const {
    const int o = below(z, 7), k = wrap(z, 7); if (n == 7) return r + z; if (k == 0) return r + o * n;
    static const int want[7] = {0, 2, 4, 5, 7, 9, 10}; const int from = at(r); int best = r, d = 99;
    for (int q = r + 1; q < r + n; ++q) { const int s = at(q) - from; int a = std::abs(s - want[k]) * 2; if (k == 2 && s == 3) a = 0; if (a < d) { d = a; best = q; } } return best + o * n;
  }
};
Key keyOf(int scale, int root) {
  Key k; k.root = root; const uint16_t m = scaleMask(scale < 0 ? 2 : scale); int n = 0; std::array<int, 12> s{}; for (int d = 0; d < 12; ++d) if (m >> d & 1) s[size_t(n++)] = d; if (n >= 5 && n <= 8) { k.n = n; k.semi = s; }
  bool minor = false, major = false; for (int i = 0; i < k.n; ++i) { minor |= k.semi[size_t(i)] == 3; major |= k.semi[size_t(i)] == 4; } static const int ma[7] = {0, 2, 4, 5, 7, 9, 11}, mi[7] = {0, 2, 3, 5, 7, 8, 10};
  if (k.n != 7) for (int z = 0; z < 7; ++z) k.seven[size_t(z)] = std::min(k.n - 1, k.rung((major && !minor ? ma : mi)[z])); return k;
}

// ---- harmony: degrees, a chord each CHANGE
struct Harmony { const char *name; int8_t d[8]; int n; uint32_t weight; };
const Harmony Harmonies[] = {
  {"I", {1}, 1, 0}, {"I IV", {1, 4}, 2, 4}, {"I VII", {1, 7}, 2, 4}, {"I II", {1, 2}, 2, 3}, {"I VI", {1, 6}, 2, 3}, {"I III", {1, 3}, 2, 2}, {"I VII VI VII", {1, 7, 6, 7}, 4, 3}, {"I VII VI V", {1, 7, 6, 5}, 4, 3}, {"VI VII I I", {6, 7, 1, 1}, 4, 3},
  {"VII IV I I", {7, 4, 1, 1}, 4, 2}, {"IV III II I", {4, 3, 2, 1}, 4, 3}, {"II IV I I", {2, 4, 1, 1}, 4, 2}, {"I IV I V", {1, 4, 1, 5}, 4, 2}, {"I III VI IV", {1, 3, 6, 4}, 4, 3}, {"I VI IV II", {1, 6, 4, 2}, 4, 3}, {"I VI III VII", {1, 6, 3, 7}, 4, 1},
  {"I V VI IV", {1, 5, 6, 4}, 4, 1}, {"II V I I", {2, 5, 1, 1}, 4, 3}, {"III VI II V", {3, 6, 2, 5}, 4, 2}, {"I II III II", {1, 2, 3, 2}, 4, 3}, {"I II I VII", {1, 2, 1, 7}, 4, 3}, {"I IV VII III", {1, 4, 7, 3}, 4, 3}, {"I I IV I", {1, 1, 4, 1}, 4, 2}, {"I III IV VI", {1, 3, 4, 6}, 4, 2},
  {"I IV VII III VI II V I", {1, 4, 7, 3, 6, 2, 5, 1}, 8, 2}, {"I I VI VI IV IV V V", {1, 1, 6, 6, 4, 4, 5, 5}, 8, 1}, {"I VII IV VI I III II VII", {1, 7, 4, 6, 1, 3, 2, 7}, 8, 2}, {"I V II VI III VII IV I", {1, 5, 2, 6, 3, 7, 4, 1}, 8, 1},
  {"FREE", {1}, 1, 60},   // (the seed's own: see harmonyOf. The last one)
};
constexpr int HarmonyCount = int(sizeof Harmonies / sizeof *Harmonies);
// FREE: two, four or eight chords, each one that may follow the last; not back where it began before the cycle closes.
Harmony harmonyOf(const VaultSeq &q) {
  Harmony h = Harmonies[std::min<int>(q.harmony, HarmonyCount - 1)]; if (q.harmony != HarmonyCount - 1) return h; static const int many[] = {2, 4, 4, 4, 4, 4, 8, 3}; const uint32_t z = q.pitchSeed; h.n = many[among(8, z, 0x4a0)];
  static const int8_t next[7][6] = {{4, 6, 2, 7, 3, 5}, {5, 7, 4, 1, 3, 6}, {6, 4, 2, 7, 1, 6}, {1, 2, 7, 5, 6, 3}, {6, 1, 4, 3, 2, 7}, {4, 2, 7, 3, 5, 4}, {1, 6, 3, 4, 5, 6}}; static const int8_t start[] = {1, 1, 1, 1, 1, 6, 4, 2}; int at = start[among(8, z, 0x4a1)];
  for (int k = 0; k < h.n; ++k) { h.d[k] = int8_t(at); for (int t = 0; t < 4; ++t) { const float u = chance(z, 0x4a2, uint32_t(k), uint32_t(t)); const int to = next[at - 1][std::min(5, int(u * u * 4.f + u * 2.2f))]; if (k == h.n - 2 && to == h.d[0] && t < 3) continue; at = to; break; } } return h;
}
const double ChangeBeats[VaultSeqChanges] = {2, 4, 8, 16, 32, 0};   // (0: a cycle each)

// ---- rhythms. X accented, x struck, o a ghost; a bar of any length, repeated along LENGTH. Null: made by rule.
constexpr uint16_t L = 1 << VqLead, B = 1 << VqBass, C = 1 << VqChords, A = 1 << VqArp, O = 1 << VqOstinato, P = 1 << VqPercussion, D = 1 << VqDrone, H = 1 << VqHands;
enum Rule : uint8_t { RrTable, RrEuclid, RrMetric, RrSieve, RrScatter };
struct Rhythm { const char *name, *bar; int grid; uint16_t fits; uint8_t gateLo, gateHi, swingLo, swingHi, clocks, bars, hold; bool fixed; uint8_t rule; };   // clocks, bars: bits; hold: steps a note is at most measured by (GATE 95 and over: to the next)
constexpr uint8_t C2 = 1, C4 = 2, C4T = 4, C8 = 8, C8T = 16, C16 = 32, C16T = 64, C32 = 128, One = 1, Two = 2, Four = 4;
const Rhythm Rhythms[] = {
  // lines
  {"SINGING", "X.....x...x.....", 16, L | H, 85, 100, 50, 58, C16 | C8, Two | Four, 16, false, RrTable},
  {"LONG NOTES", "X.......x.......", 16, L | D | C, 95, 110, 50, 50, C16 | C8, Two | Four, 16, false, RrTable},
  {"QUESTION", "X..x..x.x.......", 16, L | H, 55, 90, 50, 60, C16, Two | Four, 4, false, RrTable},
  {"RIFF", "X..xx.X...x.x...", 16, L | B | O, 35, 75, 50, 58, C16, One | Two, 3, false, RrTable},
  {"DOTTED", "X..x..x..x..x.x.", 16, L | O | A, 40, 90, 50, 50, C16, One | Two, 3, false, RrTable},
  {"REEL", "X.xxx.x.X.xxx...", 16, L | O, 45, 75, 50, 62, C16, Two | Four, 2, false, RrTable},
  {"SLOW AIR", "X..xx.......x...", 16, L, 95, 110, 50, 50, C16 | C8, Two | Four, 16, false, RrTable},
  {"FLOWING", "x.X.x.x.x.x.X.x.", 16, L | B, 70, 98, 54, 66, C16, Two | Four, 2, false, RrTable},
  {"BROKEN", "X..x...x.x....x.", 16, L | O | H, 25, 100, 50, 58, C16, One | Two, 4, false, RrTable},
  {"TURNING", "X.xx..x.X.xx....", 16, L | O, 60, 100, 50, 56, C16, Two, 3, false, RrTable},
  {"LATE ENTRY", "....X..x..x.X...", 16, L | H, 60, 100, 50, 60, C16, Two | Four, 4, false, RrTable},
  {"TRIPLETS", "X.xx.xX.xx..", 12, L | B | O | A, 45, 90, 50, 50, C8T | C16T, Two | Four, 2, false, RrTable},
  // basses
  {"ROLLING", "X.xxx.xXx.xxx.Xx", 16, B | O, 35, 65, 50, 56, C16, One | Two, 1, false, RrTable},
  {"EIGHTHS", "X.x.x.x.X.x.x.x.", 16, B | O | A | H, 40, 85, 50, 58, C16, One | Two, 2, false, RrTable},
  {"OFFBEAT", "..X...X...X...X.", 16, B | C, 45, 90, 50, 58, C16, One | Two, 2, false, RrTable},
  {"GALLOP", "X.xxX.xxX.xxX.xx", 16, B | O | P, 35, 65, 50, 56, C16, One | Two, 1, false, RrTable},
  {"DUB", "X.....x.X.....x.", 16, B, 60, 95, 50, 60, C16, Two | Four, 4, false, RrTable},
  {"ONE DROP", "...xx.x.X..x..x.", 16, B, 60, 95, 54, 62, C16, Two, 3, false, RrTable},
  {"WALKING", "X...x...X...x...", 16, B, 75, 95, 50, 50, C16, Two | Four, 4, false, RrTable},
  {"FUNK", "X..o..xo..xX..x.", 16, B | O, 25, 55, 52, 60, C16, One | Two, 2, false, RrTable},
  {"ELECTRO", "X..x..X...xX..x.", 16, B | O | P, 30, 60, 50, 54, C16, One | Two, 2, false, RrTable},
  {"SUB", "X.........x.....", 16, B, 85, 100, 50, 50, C16, Two | Four, 12, false, RrTable},
  {"RUMBLE", ".oxo.oxo.oxo.oxo", 16, B | O, 70, 95, 50, 56, C16, One, 1, true, RrTable},
  {"TUMBAO", "......X.....X...", 16, B, 85, 100, 50, 50, C16, Two, 6, true, RrTable},
  {"DRIVING", "X.xxX.x.X.xxX.x.", 16, B | O, 55, 85, 50, 50, C16, One | Two, 2, false, RrTable},
  // streams
  {"SIXTEENTHS", "XxxxXxxxXxxxXxxx", 16, A | O | B, 25, 80, 50, 60, C16 | C16T, One | Two, 1, false, RrTable},
  {"THREE THREE TWO", "XxxXxxXxXxxXxxXx", 16, A | O, 30, 75, 50, 54, C16, One | Two, 1, false, RrTable},
  {"GAPS", "X.xxx.xx.xxX.xx.", 16, A | O, 25, 70, 50, 58, C16, One | Two, 1, false, RrTable},
  {"CLAPPING", "XXx.Xx.x.Xx.", 12, A | O | P, 25, 65, 50, 50, C16 | C8T, Two | Four, 1, true, RrTable},
  {"PHASES", "XXx.xX.x.xx.", 12, A | O, 30, 70, 50, 50, C16 | C16T, Two | Four, 1, true, RrTable},
  {"FIVES", "X.xx.", 5, A | O | P, 30, 80, 50, 50, C16, Two | Four, 2, false, RrTable},
  {"SEVENS", "X.xxX.x", 7, A | O | L, 30, 85, 50, 50, C16, Two | Four, 2, false, RrTable},
  {"SLOW STREAM", "X.x.x.x.", 8, A | H, 60, 110, 50, 50, C8 | C16, Two | Four, 4, false, RrTable},
  // chords
  {"HELD", "X...............", 16, C | D | H, 98, 110, 50, 50, C16 | C8, Two | Four, 64, true, RrTable},
  {"TWO A BAR", "X.......x.......", 16, C | H, 60, 105, 50, 50, C16, Two | Four, 8, false, RrTable},
  {"CHARLESTON", "X.....x.........", 16, C | H, 35, 85, 50, 64, C16, Two, 4, false, RrTable},
  {"BEHIND", "..x.....X.......", 16, C | H, 35, 90, 50, 62, C16, Two, 4, false, RrTable},
  {"SKANK", "....X.......X...", 16, C, 20, 45, 50, 62, C16, One | Two, 2, false, RrTable},
  {"STABS", "..X..x..X..x..X.", 16, C | P, 25, 55, 50, 58, C16, One | Two, 2, false, RrTable},
  {"TRESILLO", "X..x..x.X..x..x.", 16, C | B | P | H | O, 35, 80, 50, 54, C16, One | Two, 3, false, RrTable},
  {"BOSSA", "X..x..x...x..x..", 16, C | B | P | H, 35, 80, 50, 54, C16, One | Two, 3, true, RrTable},
  {"MONTUNO", "X.xx.X.x.X.x.X.x", 16, C | O | A, 30, 60, 50, 54, C16, One | Two, 2, false, RrTable},
  {"PUSHED", "X.............X.", 16, C | H, 90, 110, 50, 50, C16, Two | Four, 16, false, RrTable},
  {"PULSES", "X.x.x.x.x.x.x.x.", 16, C | H, 25, 65, 50, 50, C16, One | Two, 2, false, RrTable},
  {"WALTZ", "X...x...x...", 12, C | H | L, 45, 95, 50, 50, C16 | C8T, Two | Four, 4, false, RrTable},
  // percussion: timelines stay as they are
  {"SON CLAVE", "X..x..x...x.x...", 16, P | O | C, 25, 60, 50, 54, C16, One | Two, 2, true, RrTable},
  {"RUMBA CLAVE", "X..x...x..x.x...", 16, P | O | C, 25, 60, 50, 54, C16, One | Two, 2, true, RrTable},
  {"STANDARD BELL", "X.x.xx.x.x.x", 12, P | O | A, 25, 60, 50, 50, C8T | C16T, Two | Four, 1, true, RrTable},
  {"BELL IN FOUR", "X..x..xX..x.x..x", 16, P | O | A, 25, 60, 50, 54, C16, One | Two, 1, true, RrTable},
  {"VENDA", "X..x.x..x.x.", 12, P | O, 25, 60, 50, 50, C8T | C16T, Two | Four, 2, true, RrTable},
  {"SHIKO", "X...x.x...x.x...", 16, P | O | B, 25, 65, 50, 54, C16, One | Two, 2, true, RrTable},
  {"SOUKOUS", "X..x..x...xx....", 16, P | O | B, 25, 60, 50, 54, C16, One | Two, 2, true, RrTable},
  {"GAHU", "X..x..x...x...x.", 16, P | O, 25, 60, 50, 54, C16, One | Two, 2, true, RrTable},
  {"CUMBIA", "X.xx", 4, P | O, 25, 55, 50, 58, C16 | C8, Four, 1, true, RrTable},
  {"SAMBA", "x.x..x.X.x..X.x.", 16, P | O | C, 25, 60, 50, 56, C16, One | Two, 2, false, RrTable},
  {"AKA", "X..x.x.x.x.X..x.x.x.x.x.", 24, P | O | A, 25, 60, 50, 50, C16 | C16T, One | Two, 1, true, RrTable},
  {"TOMS", "...X..x....X..x.", 16, P | B, 25, 60, 50, 56, C16, One | Two, 2, false, RrTable},
  {"RACHENITSA", "X.x.X..", 7, P | O | L | A, 30, 75, 50, 50, C16, Two | Four, 2, false, RrTable},
  {"DAYCHOVO", "X.x.x.X..", 9, P | O | L | A, 30, 75, 50, 50, C16, Two | Four, 2, false, RrTable},
  {"KOPANITSA", "X.x.X..x.x.", 11, P | O | L, 30, 75, 50, 50, C16, Two | Four, 2, false, RrTable},
  // slow
  {"BREATHS", "X...........x...........x.......", 32, D | L, 105, 125, 50, 50, C8 | C4, One | Two, 64, false, RrTable},
  {"TIDES", "X.......x.....x.", 16, D, 105, 130, 50, 50, C4 | C8, One | Two, 64, false, RrTable},
  {"FAR BELLS", "x.....x....x.......x..x.....x...", 32, D | L | P, 60, 120, 50, 50, C8 | C16, One | Two, 8, false, RrTable},
  // by rule
  {"EUCLID", nullptr, 16, A | O | P | B | L | C, 30, 85, 50, 56, C16, One | Two | Four, 3, false, RrEuclid},
  {"SYNCOPATED", nullptr, 16, L | B | C | O | H, 35, 90, 50, 60, C16, One | Two | Four, 3, false, RrMetric},
  {"SIEVE", nullptr, 32, O | P | A | L, 25, 75, 50, 50, C16, One | Two, 2, false, RrSieve},
  {"SCATTER", nullptr, 32, L | P | D | A, 30, 110, 50, 50, C16, One | Two, 4, false, RrScatter},
};
constexpr int RhythmCount = int(sizeof Rhythms / sizeof *Rhythms);
int rhythmOf(const char *n) { for (int r = 0; r < RhythmCount; ++r) if (!std::strcmp(n, Rhythms[r].name)) return r; return -1; }

// ---- lines
enum LineKind : uint8_t {
  LkSong, LkCall, LkArch, LkFive, LkRuns, LkAngular, LkFalling, LkTurns, LkHymn, LkSequence,
  LkRoots, LkOctaves, LkAcid, LkWalk, LkFunk, LkBerlin, LkPedal, LkHigh, LkFifths, LkCreep,
  LkTriads, LkSevenths, LkOpen, LkSus, LkQuartal, LkClusters, LkShells, LkPlaning, LkNinths, LkPower,
  LkUp, LkDown, LkUpDown, LkConverge, LkWave, LkBroken, LkSkips, LkThumb, LkScattered,
  LkCell, LkTwoLoops, LkAdding, LkCanon, LkInterlock, LkChanges, LkPulse, LkBuild,
  LkOne, LkTwo, LkThree, LkTumble, LkTalk, LkWander,
  LkFifthsHeld, LkRootHeld, LkStagger, LkBells, LkCloud, LkSlow,
  LkStride, LkLeft, LkUnder, LkArpOver, LineKinds
};
constexpr uint8_t Mu = 1 << VhMutate, An = 1 << VhAnswer, Mo = 1 << VhMove, Oc = 1 << VhOctave, Tu = 1 << VhTurn, Mi = 1 << VhMirror, Fr = 1 << VhFree;
struct Line { const char *name; uint8_t scope, kind; uint8_t rangeLo, rangeHi, hows, varyLo, varyHi; float still; const char *rhythm[6]; };   // still: how often it stays on one chord
const Line Lines[] = {
  {"SONG", VqLead, LkSong, 1, 2, An | Mo | Fr, 25, 60, .25f, {"SINGING", "QUESTION", "LATE ENTRY", "RIFF", "SYNCOPATED", "WALTZ"}},
  {"CALL, ANSWER", VqLead, LkCall, 1, 2, An | Fr | Mo, 25, 60, .35f, {"QUESTION", "RIFF", "LATE ENTRY", "SYNCOPATED", "SINGING"}},
  {"ARCH", VqLead, LkArch, 2, 3, An | Mo, 20, 50, .2f, {"LONG NOTES", "SINGING", "BREATHS", "SLOW AIR"}},
  {"FIVE NOTES", VqLead, LkFive, 1, 2, An | Mu | Fr, 25, 55, .5f, {"RIFF", "SYNCOPATED", "QUESTION", "DOTTED", "BROKEN"}},
  {"RUNS", VqLead, LkRuns, 2, 3, An | Mi | Fr, 35, 75, .2f, {"FLOWING", "REEL", "TRIPLETS", "KOPANITSA"}},
  {"ANGULAR", VqLead, LkAngular, 2, 3, Mi | Oc | Tu | Mu, 30, 70, .5f, {"BROKEN", "SIEVE", "SCATTER", "SEVENS"}},
  {"FALLING", VqLead, LkFalling, 1, 2, An | Mo, 20, 50, .4f, {"SLOW AIR", "SINGING", "LONG NOTES"}},
  {"TURNS", VqLead, LkTurns, 1, 1, Mu | Mo | An, 25, 60, .75f, {"TURNING", "DAYCHOVO", "RACHENITSA", "REEL"}},
  {"HYMN", VqLead, LkHymn, 1, 1, An | Mo, 15, 45, .1f, {"WALTZ", "LONG NOTES", "SINGING"}},
  {"CLIMBING", VqLead, LkSequence, 1, 2, Mo | An | Mi, 20, 55, .3f, {"DOTTED", "REEL", "FLOWING", "RIFF", "TRIPLETS"}},

  {"ROOTS", VqBass, LkRoots, 1, 1, An | Oc, 15, 45, .1f, {"EIGHTHS", "DRIVING", "SUB", "GALLOP", "OFFBEAT", "TRESILLO"}},
  {"OCTAVES", VqBass, LkOctaves, 1, 1, An | Fr, 15, 45, .15f, {"EIGHTHS", "GALLOP", "OFFBEAT", "SIXTEENTHS"}},
  {"ACID", VqBass, LkAcid, 1, 2, Mu | Tu | Oc, 20, 60, .75f, {"ROLLING", "SIXTEENTHS", "SYNCOPATED", "EUCLID"}},
  {"WALKING", VqBass, LkWalk, 1, 2, An | Mi, 60, 100, 0, {"WALKING", "WALKING", "FLOWING"}},
  {"FUNK", VqBass, LkFunk, 1, 2, An | Fr, 25, 60, .5f, {"FUNK", "ELECTRO", "SYNCOPATED", "RIFF"}},
  {"BERLIN", VqBass, LkBerlin, 1, 2, Mo | Mu | Tu, 20, 50, .45f, {"SIXTEENTHS", "EIGHTHS", "ROLLING"}},
  {"PEDAL", VqBass, LkPedal, 1, 1, Oc | An, 10, 35, .8f, {"RUMBLE", "SIXTEENTHS", "DRIVING", "OFFBEAT"}},
  {"HIGH LINE", VqBass, LkHigh, 1, 2, Oc | An | Mo, 20, 50, .1f, {"DRIVING", "EIGHTHS", "GALLOP"}},
  {"ROOT AND FIFTH", VqBass, LkFifths, 1, 1, An | Fr, 15, 45, .2f, {"DUB", "ONE DROP", "TUMBAO", "BOSSA", "TRESILLO"}},
  {"CREEPING", VqBass, LkCreep, 1, 1, Mo | An | Mi, 20, 55, .5f, {"SUB", "DUB", "SHIKO", "TRIPLETS", "RIFF"}},

  {"TRIADS", VqChords, LkTriads, 1, 2, An | Mu | Fr, 15, 50, 0, {"STABS", "TRESILLO", "HELD", "PULSES", "TWO A BAR", "WALTZ"}},
  {"SEVENTHS", VqChords, LkSevenths, 1, 2, An | Mu | Fr, 20, 55, 0, {"CHARLESTON", "BEHIND", "HELD", "BOSSA", "PUSHED"}},
  {"OPEN", VqChords, LkOpen, 2, 3, An | Mu, 15, 45, 0, {"HELD", "PUSHED", "TWO A BAR", "LONG NOTES"}},
  {"SUSPENDED", VqChords, LkSus, 1, 2, An | Mu, 20, 55, 0, {"HELD", "PULSES", "TRESILLO", "SYNCOPATED"}},
  {"FOURTHS", VqChords, LkQuartal, 1, 2, Mo | Mu, 20, 60, .1f, {"CHARLESTON", "STABS", "HELD", "SYNCOPATED", "BEHIND"}},
  {"CLUSTERS", VqChords, LkClusters, 1, 1, Mu | Mo, 20, 60, .15f, {"HELD", "LONG NOTES", "TWO A BAR", "PULSES"}},
  {"SHELLS", VqChords, LkShells, 1, 2, An | Mu, 20, 55, 0, {"CHARLESTON", "SKANK", "BEHIND", "OFFBEAT", "BOSSA"}},
  {"PLANING", VqChords, LkPlaning, 1, 2, Mo | Mi | Tu, 25, 60, .1f, {"STABS", "EUCLID", "SAMBA", "SON CLAVE", "MONTUNO"}},
  {"NINTHS", VqChords, LkNinths, 1, 2, An | Mu, 15, 50, 0, {"HELD", "PUSHED", "CHARLESTON", "OFFBEAT", "TWO A BAR"}},
  {"OCTAVES, FIFTHS", VqChords, LkPower, 1, 2, An | Oc, 15, 45, 0, {"PULSES", "STABS", "TRESILLO", "SKANK"}},

  {"UP", VqArp, LkUp, 1, 3, Oc | Tu | Mu, 15, 45, 0, {"SIXTEENTHS", "THREE THREE TWO", "GAPS", "EIGHTHS", "CLAPPING"}},
  {"DOWN", VqArp, LkDown, 1, 3, Oc | Tu | Mu, 15, 45, 0, {"SIXTEENTHS", "THREE THREE TWO", "GAPS", "BELL IN FOUR"}},
  {"UP AND DOWN", VqArp, LkUpDown, 1, 3, Oc | Tu | Mi, 15, 45, 0, {"SIXTEENTHS", "SLOW STREAM", "EIGHTHS", "TRIPLETS", "PHASES"}},
  {"CONVERGING", VqArp, LkConverge, 1, 3, Tu | Mi | Mu, 15, 50, 0, {"SIXTEENTHS", "GAPS", "SEVENS", "AKA"}},
  {"WAVE", VqArp, LkWave, 2, 3, Mu | An, 15, 45, 0, {"SLOW STREAM", "EIGHTHS", "TRIPLETS", "SIXTEENTHS"}},
  {"BROKEN CHORD", VqArp, LkBroken, 1, 2, Mu | An | Oc, 15, 45, 0, {"EIGHTHS", "SLOW STREAM", "SIXTEENTHS", "MONTUNO"}},
  {"SKIPPING", VqArp, LkSkips, 1, 3, Tu | Oc | Mu, 15, 50, 0, {"DOTTED", "GAPS", "FIVES", "EUCLID", "RACHENITSA"}},
  {"THUMB", VqArp, LkThumb, 2, 3, Mu | Tu | Oc, 15, 50, 0, {"SIXTEENTHS", "THREE THREE TWO", "EIGHTHS", "BELL IN FOUR"}},
  {"SCATTERED", VqArp, LkScattered, 2, 3, Mu | Fr, 25, 70, 0, {"GAPS", "SCATTER", "SIEVE", "EUCLID", "SIXTEENTHS"}},

  {"CELL", VqOstinato, LkCell, 1, 2, Mu | Mo | Tu, 15, 50, .5f, {"SIXTEENTHS", "EIGHTHS", "ROLLING", "SEVENS", "FIVES", "DOTTED"}},
  {"TWO LOOPS", VqOstinato, LkTwoLoops, 1, 2, Mu | Mo, 15, 45, .6f, {"EIGHTHS", "SIXTEENTHS", "GAPS", "DRIVING"}},
  {"ADDING UP", VqOstinato, LkAdding, 1, 2, Mo | Mu | Mi, 15, 45, .6f, {"EIGHTHS", "SIXTEENTHS", "THREE THREE TWO"}},
  {"IN CANON", VqOstinato, LkCanon, 1, 2, Tu | Mu, 15, 60, .6f, {"PHASES", "CLAPPING", "GAPS", "STANDARD BELL"}},
  {"INTERLOCKED", VqOstinato, LkInterlock, 1, 1, Mo | Mu | Tu, 15, 45, .7f, {"SIXTEENTHS", "THREE THREE TWO"}},
  {"CHANGES", VqOstinato, LkChanges, 1, 1, Mi | Mo, 15, 40, .6f, {"EIGHTHS", "SIXTEENTHS", "SEVENS"}},
  {"PULSE", VqOstinato, LkPulse, 1, 2, An | Oc | Mo, 15, 50, .2f, {"DRIVING", "GALLOP", "MONTUNO", "BELL IN FOUR", "THREE THREE TWO"}},
  {"BUILDING", VqOstinato, LkBuild, 1, 2, Mo | Mu, 15, 45, .5f, {"GAPS", "SIXTEENTHS", "AKA", "SYNCOPATED"}},

  {"ONE DRUM", VqPercussion, LkOne, 1, 1, An | Oc, 10, 40, .9f, {"SON CLAVE", "RUMBA CLAVE", "STANDARD BELL", "GAHU", "EUCLID", "SHIKO"}},
  {"TWO DRUMS", VqPercussion, LkTwo, 1, 1, An | Tu, 15, 50, .9f, {"BELL IN FOUR", "CLAPPING", "SAMBA", "SOUKOUS", "KOPANITSA", "AKA"}},
  {"THREE DRUMS", VqPercussion, LkThree, 1, 2, Tu | An | Mu, 20, 60, .85f, {"TOMS", "STABS", "TRESILLO", "VENDA", "SAMBA", "DAYCHOVO"}},
  {"TUMBLING", VqPercussion, LkTumble, 1, 2, An | Mi | Tu, 25, 70, .85f, {"ELECTRO", "GALLOP", "TOMS", "FIVES", "SIEVE"}},
  {"TALKING", VqPercussion, LkTalk, 1, 2, Fr | Tu | Mi, 30, 75, .85f, {"SAMBA", "EUCLID", "SCATTER", "SIEVE", "AKA"}},
  {"GAMELAN", VqPercussion, LkWander, 1, 2, Mu | Mo, 15, 50, .8f, {"BELL IN FOUR", "CUMBIA", "CLAPPING", "FAR BELLS", "VENDA"}},

  {"FIFTHS", VqDrone, LkFifthsHeld, 1, 2, An | Oc | Mu, 15, 50, .6f, {"BREATHS", "HELD", "TIDES"}},
  {"ROOT", VqDrone, LkRootHeld, 1, 2, Oc | An, 10, 45, .8f, {"HELD", "BREATHS", "TIDES"}},
  {"STAGGERED", VqDrone, LkStagger, 1, 2, Mu | Tu, 20, 60, .5f, {"TIDES", "BREATHS", "LONG NOTES"}},
  {"DISTANT BELLS", VqDrone, LkBells, 2, 3, Mu | Fr, 30, 80, .5f, {"FAR BELLS", "SCATTER", "BREATHS"}},
  {"CLOUD", VqDrone, LkCloud, 1, 1, Mu | Mo, 20, 60, .4f, {"BREATHS", "HELD", "TIDES"}},
  {"SLOW CHORALE", VqDrone, LkSlow, 1, 2, An | Mu, 20, 60, 0, {"HELD", "LONG NOTES", "TIDES"}},

  {"STRIDE", VqHands, LkStride, 1, 2, An | Mu, 20, 55, 0, {"CHARLESTON", "BOSSA", "WALTZ", "BEHIND", "SYNCOPATED"}},
  {"SONG AND BASS", VqHands, LkLeft, 1, 2, An | Fr, 25, 60, .1f, {"SINGING", "QUESTION", "LATE ENTRY", "BROKEN", "SYNCOPATED"}},
  {"SONG OVER CHORDS", VqHands, LkUnder, 1, 2, An | Fr, 25, 60, 0, {"SINGING", "LATE ENTRY", "QUESTION", "WALTZ"}},
  {"ARPEGGIO AND BASS", VqHands, LkArpOver, 2, 3, Mu | Oc | Tu, 15, 50, 0, {"EIGHTHS", "SLOW STREAM", "TRESILLO", "PULSES"}},
};
constexpr int LineCount = int(sizeof Lines / sizeof *Lines);

const double StepsABeat[VaultSeqClocks] = {.5, 1, 1.5, 2, 3, 4, 6, 8};
const int Everies[VaultSeqEveries] = {1, 2, 3, 4, 6, 8, 12, 16};
const int Centre[VaultSeqScopes] = {64, 38, 57, 57, 50, 48, 43, 64};   // where a scope lies at OCTAVE 0
const int Lowest[VaultSeqScopes] = {52, 26, 41, 40, 36, 36, 28, 28}, Highest[VaultSeqScopes] = {88, 62, 84, 96, 86, 86, 84, 88};   // and what it keeps to
constexpr int Voices = 8;                                                      // held at once, at most

// ---- when: the hits of one cycle
struct Hit { int16_t step = 0, id = 0; char how = 'x'; float length = 1; };   // id: the note's number at home (-1: a guest of this cycle)
int weight(int step, double perBeat) {   // how strong a place in the bar is, 0 .. 5
  const int beat = std::max(1, int(std::lround(perBeat))), s = wrap(step, beat * 4); if (s == 0) return 5; if (s == beat * 2) return 4; if (s % beat == 0) return 3; if (beat % 2 == 0 && s % (beat / 2) == 0) return 2; return beat == 3 && s % beat == 2 ? 2 : 1;
}
// The seed's own bar in a written one's manner. A timeline keeps its long and its short steps and puts them in another order, as
// its relatives do; any other bar keeps about as many notes, leaning where the written one leans and no closer together.
void cast(const Rhythm &r, uint32_t z, char *c, int grid) {
  int at[32], n = 0; for (int s = 0; s < grid; ++s) { c[s] = r.bar[s]; if (c[s] != '.') at[n++] = s; }
  auto accents = [&](uint32_t what) { int big = 0, small = 0, have = 0; for (int k = 0; k < n; ++k) { big += r.bar[at[k]] == 'X'; small += r.bar[at[k]] == 'o'; } for (int s = 0; s < grid; ++s) have += c[s] != '.'; if (!have) return; const float b = float(big) / float(n), o = float(small) / float(n); for (int s = 0; s < grid; ++s) if (c[s] != '.') { const float u = chance(z, what, uint32_t(s)); c[s] = s == 0 && b > 0 ? 'X' : u < b * (weight(s, 4) >= 3 ? 1.3f : .8f) ? 'X' : u > 1 - o ? 'o' : 'x'; } };
  if (r.fixed) {
    if (n < 4) {   // too few to reorder: one leans, or a guest comes
      for (int k = 1; k < n; ++k) if (chance(z, 300, uint32_t(k)) < .55f) { const int to = at[k] + (chance(z, 301, uint32_t(k)) < .5f ? -1 : 1) * (1 + among(2, z, 302, uint32_t(k))); if (to > 0 && to < grid && c[to] == '.') { c[to] = c[at[k]]; c[at[k]] = '.'; } }
      if (chance(z, 303) < .6f) { const int s = grid / 2 + among(grid / 2, z, 304); if (c[s] == '.') c[s] = chance(z, 305) < .4f ? 'o' : 'x'; } return;
    }
    int gap[32]; bool even = true; for (int k = 0; k < n; ++k) { gap[k] = (k + 1 < n ? at[k + 1] : at[0] + grid) - at[k]; even &= gap[k] == gap[0]; }
    if (even || grid < 5) { for (int t = 0, m = 1 + among(2, z, 306); t < m; ++t) { const int s = 1 + among(grid - 1, z, 307, uint32_t(t)); c[s] = c[s] == '.' ? 'o' : c[s] == 'o' ? '.' : 'o'; } accents(308); return; }
    for (int t = 0, m = 1 + among(4, z, 309); t < m; ++t) { const int a = among(n, z, 310, uint32_t(t)); for (int i = 0; i < n; ++i) { const int b = (a + 1 + among(n - 1, z, 311, uint32_t(t)) + i) % n; if (gap[b] != gap[a] && b != a) { std::swap(gap[a], gap[b]); break; } } }
    std::fill(c, c + grid, '.'); for (int k = 0, s = at[0]; k < n; s += gap[k++]) c[s % grid] = 'x'; accents(312); return;
  }
  // how it leans, and how close its notes come
  const int beat = grid % 4 ? (grid % 3 ? 2 : 3) : grid == 12 && r.bar[4] == '.' && r.bar[8] == '.' ? 3 : 4; float lean[6]{}; int places[6]{}, nearest = grid; for (int s = 0; s < grid; ++s) { const int w = weight(s, beat); ++places[w]; lean[w] += r.bar[s] != '.'; } for (int w = 0; w < 6; ++w) if (places[w]) lean[w] /= float(places[w]); for (int k = 1; k < n; ++k) nearest = std::min(nearest, at[k] - at[k - 1]);
  static const int more[] = {-1, -1, 0, 0, 0, 1, 1, 2}; int want = n + more[among(8, z, 313)] * std::max(1, n / 6); if (n >= grid - 1) want = grid - among(std::max(2, grid / 3), z, 314); want = std::clamp(want, std::min(n, 2), grid); const bool first = r.bar[0] != '.'; std::fill(c, c + grid, '.'); if (first) c[0] = 'x';
  for (int k = first; k < want; ++k) {
    int best = -1; float high = -1e9f; for (int s = 0; s < grid; ++s) if (c[s] == '.') { float v = (r.bar[s] != '.' ? .45f : 0.f) + lean[weight(s, beat)] + 1.5f * chance(z, 315, uint32_t(s)); for (int d = 1; d < nearest; ++d) if (c[(s + d) % grid] != '.' || c[(s + grid - d) % grid] != '.') v -= d == nearest - 1 ? .5f : 1.5f; if (v > high) { high = v; best = s; } }
    if (best < 0) break; c[best] = 'x';
  } accents(316);
}
void bar(const VaultSeq &q, const Rhythm &r, char *c, int grid) {   // the pattern of one bar
  if (r.rule == RrTable) { cast(r, q.rhythmSeed, c, grid); return; }
  for (int s = 0; s < grid; ++s) c[s] = '.'; const uint32_t z = q.rhythmSeed;
  if (r.rule == RrEuclid) { static const int ks[] = {3, 5, 7, 9, 11, 5, 7, 6}; const int k = ks[among(8, z, 11)], turn = chance(z, 12) < .5f ? 0 : among(grid, z, 13); for (int s = 0; s < grid; ++s) if (wrap((s + turn) * k, grid) < k) c[s] = s == 0 || chance(z, 14, uint32_t(s)) < .25f ? 'X' : 'x'; }
  else if (r.rule == RrMetric) { const float lean = chance(z, 11); static const float p[6] = {.1f, .22f, .5f, .62f, .6f, .85f}; for (int s = 0; s < grid; ++s) { const int w = weight(s, 4); const float off = w == 1 ? lean * .3f : w == 2 ? lean * .25f : -lean * .25f; if (chance(z, 12, uint32_t(s)) < p[w] + off) c[s] = w >= 4 || chance(z, 13, uint32_t(s)) < .2f ? 'X' : 'x'; } }
  else if (r.rule == RrSieve) { static const int ms[] = {3, 4, 5, 7, 6, 8, 9}; const int a = ms[among(4, z, 11)], b = ms[1 + among(6, z, 12)], ao = among(a, z, 13), bo = among(b, z, 14), d = 11 + among(5, z, 15); for (int s = 0; s < grid; ++s) { const bool u = s % a == ao, v = s % b == bo; if ((u || v) && s % d != 10) c[s] = u && v ? 'X' : u ? 'x' : chance(z, 16, uint32_t(s)) < .4f ? 'o' : 'x'; } }
  else { float t = chance(z, 11) * 3; for (int k = 0; t < float(grid) && k < 24; ++k) { c[int(t)] = chance(z, 12, uint32_t(k)) < .3f ? 'X' : 'x'; t += 1.2f + 5.f * chance(z, 13, uint32_t(k)) * chance(z, 14, uint32_t(k)) + (chance(z, 15, uint32_t(k)) < .25f ? 3 : 0); } }
  bool any = false; for (int s = 0; s < grid; ++s) any |= c[s] != '.'; if (!any) c[0] = 'X';
}
void nudge(char *c, int n, int grid, bool tail, uint32_t z, uint32_t what, int times) {   // a few small changes; the first of the bar stays
  for (int t = 0; t < times; ++t) {
    const int from = tail ? n / 2 : 1, s = from + among(std::max(1, n - from), z, what, uint32_t(t)); const float p = chance(z, what + 1, uint32_t(t)); if (s % grid == 0) continue;
    if (c[s] != '.' && p < .35f) { const int to = s + (chance(z, what + 2, uint32_t(t)) < .5f ? -1 : 1); if (to > 0 && to < n && c[to] == '.') std::swap(c[s], c[to]); }
    else if (c[s] == '.' && p < .75f) c[s] = p < .4f ? 'x' : 'o'; else if (c[s] == 'x' && p >= .6f) c[s] = p < .8f ? 'X' : 'o'; else if (c[s] == 'X') c[s] = 'x';
  }
}
int cycleEpoch(int64_t cycle, int every) { return int((cycle / every) % 8); }   // eight of them, then home again
bool varies(int64_t cycle, int every) { return every == 1 ? cycle % 8 != 0 : cycle % every == every - 1; }
int hitsOf(const VaultSeq &q, int64_t cycle, std::array<Hit, VaultSeqSteps> &hit) {
  const Rhythm &r = Rhythms[std::min<int>(q.rhythm, RhythmCount - 1)]; const int n = std::clamp<int>(q.length, 1, VaultSeqSteps), grid = r.grid; const uint32_t z = q.rhythmSeed; char one[32], home[VaultSeqSteps], now[VaultSeqSteps];
  bar(q, r, one, grid);
  static const uint8_t forms[9][4] = {{0, 0, 0, 1}, {0, 1, 0, 1}, {0, 1, 0, 2}, {0, 0, 1, 0}, {0, 0, 1, 2}, {0, 1, 1, 0}, {0, 1, 2, 0}, {0, 1, 1, 2}, {0, 0, 0, 0}};
  const int bars = (n + grid - 1) / grid, form = among(bars == 2 ? 8 : 9, z, 25);   // the bars' form: A A A B, A B A B and so on
  for (int b = 0; b < bars; ++b) {
    char c[32]; std::copy(one, one + grid, c); int other = 0; if (bars == 2) other = b && form < 6; else if (bars > 1) other = b == bars - 1 && form < 8 ? std::max<int>(forms[form][3], form == 0) : forms[form][b % 4];
    if (r.fixed && grid > 2) for (int t = 0, m = other ? 1 + among(2, z, 28, uint32_t(other)) : chance(z, 29) < .5f; t < m; ++t) { const int at = 1 + among(grid - 1, z, 26, uint32_t(other), uint32_t(t)); c[at] = c[at] == '.' ? 'o' : c[at] == 'o' ? '.' : c[at] == 'X' ? 'x' : chance(z, 27, uint32_t(other), uint32_t(t)) < .5f ? '.' : 'X'; }   // (a timeline: a ghost between its strokes, one left out)
    if (other && !r.fixed) nudge(c, grid, grid, true, z, 30u + uint32_t(other) * 5, 1 + grid / 8);
    for (int s = 0; s < grid && b * grid + s < n; ++s) home[b * grid + s] = c[s];
  }
  // DENSITY: 50 is the rhythm as written. Under it the weakest go first, over it the strongest empty places fill first.
  int count = 0; for (int s = 0; s < n; ++s) count += home[s] != '.'; if (!count) { home[0] = 'X'; count = 1; } const double per = vaultSeqStepsPerBeat(q.clock);
  const int want = q.density < 50 ? std::max(1, int(std::lround(double(count) * q.density / 50.))) : count + int(std::lround(double(n - count) * (q.density - 50) / 50.));
  for (; count > want; --count) { int worst = -1; float low = 1e9f; for (int s = 0; s < n; ++s) if (home[s] != '.') { const float v = float(weight(s, per)) + (home[s] == 'X' ? 2.5f : home[s] == 'o' ? -2.f : 0.f) + chance(z, 60, uint32_t(s)) * 1.5f; if (v < low) { low = v; worst = s; } } home[worst] = '.'; }
  for (; count < want; ++count) { int best = -1; float high = -1; for (int s = 0; s < n; ++s) if (home[s] == '.') { const float v = float(weight(s, per)) + chance(z, 61, uint32_t(s)) * 2.5f; if (v > high) { high = v; best = s; } } home[best] = chance(z, 62, uint32_t(best)) < .35f ? 'o' : 'x'; }
  std::copy(home, home + n, now);
  // the cycle's own
  const int every = vaultSeqEvery(q.rhythmEvery); if (q.rhythmVary && varies(cycle, every)) {
    const uint32_t e = uint32_t(cycleEpoch(cycle, every)) + 1, y = bits(z, 70, e); const float amount = float(q.rhythmVary) * .01f; const int from = n - std::max(2, int(float(n) * (.15f + .5f * amount)));
    switch (among(5, y, 1)) {
      case 0: for (int s = from; s < n; ++s) if (now[s] == '.' && chance(y, 2, uint32_t(s)) < .25f + amount * .5f) now[s] = chance(y, 3, uint32_t(s)) < .5f ? 'o' : 'x'; break;          // it fills towards the end
      case 1: for (int s = from; s < n; ++s) if (now[s] != '.' && s && weight(s, per) < 4 && chance(y, 2, uint32_t(s)) < .3f + amount * .4f) now[s] = '.'; break;                       // it leaves room
      case 2: for (int s = n - 1; s > from; --s) now[s] = home[s - 1]; if (from > 0) now[from] = '.'; break;                                                                       // its end falls a step later
      case 3: for (int s = 1; s < n; ++s) if (now[s] == '.' && chance(y, 2, uint32_t(s)) < amount * .35f) now[s] = 'o'; break;                                                    // ghosts
      default: nudge(now, n, 1 << 20, chance(y, 4) < .6f, y, 5, 1 + int(amount * float(n) * .15f));                                                                               // small moves
    }
    if (chance(y, 9) < .5f) for (int s = 1; s < n; ++s) if ((now[s] == 'x' || now[s] == 'X') && chance(y, 10, uint32_t(s)) < amount * .4f) now[s] = now[s] == 'x' ? 'X' : 'x';
  }
  int m = 0, id = 0; for (int s = 0; s < n; ++s) { const bool mine = home[s] != '.'; if (now[s] != '.') { hit[size_t(m)] = {int16_t(s), int16_t(mine ? id : -1), now[s], 1}; ++m; } id += mine; }
  if (!m) { hit[0] = {0, 0, 'x', 1}; m = 1; }
  const float g = float(q.gate) * .01f; for (int k = 0; k < m; ++k) { const int d = (k + 1 < m ? hit[size_t(k + 1)].step : n + hit[0].step) - hit[size_t(k)].step; const int s = hit[size_t(k)].step % grid; const float u = chance(z, 91, uint32_t(s)), live = .4f * chance(z, 90); float touch = q.gate >= 95 ? (u < live * .4f ? .6f : 1.f) : u < live * .6f ? .5f : u > 1 - live ? 1.7f : 1.f; if (hit[size_t(k)].how == 'o') touch = std::min(touch, .8f);   // (some short, some leaning on the next, the same each bar)
    hit[size_t(k)].length = std::max(.1f, std::min(g * touch * float(q.gate >= 95 ? d : std::min<int>(d, r.hold)), std::max(1.f, g) * float(d))); }
  return m;
}
int homeCount(const VaultSeq &q) { std::array<Hit, VaultSeqSteps> h; VaultSeq s = q; s.rhythmVary = 0; return hitsOf(s, 0, h); }

// ---- what: a melody walking. One interval after another, weighed: mostly steps, a leap answered the other way, near the middle.
struct Walker {
  uint32_t seed; int lo, hi; float steps = .6f, leaps = .12f, repeats = .2f;
  int next(int at, int before, uint32_t what, int i, bool strong) const {
    float w[15], sum = 0; const float mid = float(lo + hi) * .5f, half = std::max(1.f, float(hi - lo) * .5f);
    for (int d = -7; d <= 7; ++d) {
      const int to = at + d, a = std::abs(d); float v = a == 0 ? repeats : a == 1 ? steps * .5f : a == 2 ? .09f : leaps * (a <= 4 ? .2f : a == 7 ? .12f : .05f);
      const float off = (float(to) - mid) / half; v *= std::exp(-.8f * off * off); if (to < lo || to > hi) v = 0;
      if (std::abs(before) >= 3) v *= d * before < 0 && a <= 2 ? 2.5f : d * before > 0 ? .25f : 1.f;   // after a leap, back by step
      if (before * d > 0 && a == 1) v *= 1.35f; if (before == 0 && d == 0) v *= .3f; if (strong && (wrap(to, 7) == 0 || wrap(to, 7) == 2 || wrap(to, 7) == 4)) v *= 1.8f; w[d + 7] = v; sum += v;
    }
    float x = chance(seed, what, uint32_t(i)) * sum; for (int d = -7; d <= 7; ++d) if ((x -= w[d + 7]) <= 0 && w[d + 7] > 0) return d; return 0;
  }
};

struct Cycle {   // all that a line has to go by
  const VaultSeq &q; const Key &key; const Line &line; int64_t cycle; int n, homes; double per; std::array<Hit, VaultSeqSteps> hit{}; int hits = 0; int span; VaultSeqPart &out; int base; std::array<int, VaultSeqSteps> rel{}; std::array<int, VaultSeqSteps> where{}; Harmony har = harmonyOf(q);   // where[id]: the step it has at home
  // the chord standing at a step
  int chordAt(float step) const {
    const Harmony &h = har; if (h.n < 2) return h.d[0] - 1; const double beats = ChangeBeats[std::min<int>(q.change, VaultSeqChanges - 1)];
    const int64_t k = beats <= 0 ? cycle : int64_t(std::floor((double(cycle) * n + double(step) + 1e-6) / per / beats)); return int(h.d[size_t(((k % h.n) + h.n) % h.n)]) - 1;
  }
  int rootAt(float step, bool low) const { int d = chordAt(step); if (low ? d > 4 : d > 3) d -= 7; return key.degree(d); }   // its root, as a rung near the tonic
  void put(float at, float length, int semis, int velocity, int press = 0) {
    if (out.notes >= VaultSeqNotes) return; const int by = 12 * q.octave, lo = std::max(21, Lowest[line.scope] + by), hi = std::min(105, Highest[line.scope] + by); int note = base + semis; while (note < lo) note += 12; while (note > hi) note -= 12; auto &v = out.note[size_t(out.notes++)]; v.at = at; v.length = std::max(.08f, length); v.note = int8_t(note); v.velocity = uint8_t(std::clamp(velocity, 1, 127)); v.press = uint8_t(std::clamp(press, 0, 127));
  }
  int loud(int k) const { const auto &h = hit[size_t(k)]; const float a = float(q.accent) * .01f, w = h.how == 'X' ? 84 + 42 * a : h.how == 'o' ? 80 - 44 * a : 84 - 10 * a; return int(w + (chance(q.rhythmSeed, 80, uint32_t(h.step)) - .5f) * 10 + (weight(h.step, per) >= 3 ? 2 : 0) + (q.swell && h.step ? (3 + 12 * a) * swell(q.rhythmSeed ^ 0x51e11u, (double(cycle % 8) * n + h.step) / (per * 1.5), std::max(1, int(std::lround(8 * n / (per * 1.5))))) : 0.f)); }   // (comes round with the eight cycles)
  int lean(int k) const { const auto &h = hit[size_t(k)]; const double beats = double(h.length) / per; return beats < 1.4 ? 0 : int((35 + 60 * chance(q.rhythmSeed, 81, uint32_t(h.step))) * std::min(1., beats / 3)); }
  float at(int k) const { const int s = hit[size_t(k)].step; return float(s) + ((s & 1) && (per == 2 || per == 4 || per == 8) ? float(q.swing - 50) / 50.f : 0.f); }
};

// The five notes everybody's riffs are made of, as rungs of this key.
int fiveOf(const Key &k, int p) { static const int mi[5] = {0, 3, 5, 7, 10}, ma[5] = {0, 2, 4, 7, 9}; bool minor = false; for (int i = 0; i < k.n; ++i) minor |= k.semi[size_t(i)] == 3; return k.rung((minor ? mi : ma)[wrap(p, 5)] + 12 * below(p, 5)); }

// ---- home: a line's rungs, note by note, against the tonic (a bass: degrees over the root)
void homeOf(Cycle &c) {
  const uint32_t z = c.q.pitchSeed; auto &v = c.rel; const int m = c.homes, n = c.key.n, span = std::max(3, c.span); auto u = [&](uint32_t what, int i = 0) { return chance(z, what, uint32_t(i)); }; auto pick = [&](int k, uint32_t what, int i = 0) { return among(k, z, what, uint32_t(i)); };
  const int segs = std::max(1, std::min(4, m >= 12 ? 4 : m >= 5 ? 2 : 1)), in = (m + segs - 1) / segs; auto strong = [&](int i) { return weight(c.where[size_t(i)], c.per) >= 3; };
  Walker w{z, -span / 3, span - span / 3}; auto cadence = [&](int i, bool home) { static const int open[] = {1, 4, 3}, shut[] = {0, 0, 2}; const int t = home ? shut[pick(3, 40, i)] : open[pick(3, 41, i)]; const int d = c.key.degree(t), o = int(std::lround(float(v[size_t(i)] - d) / float(n))); v[size_t(i)] = d + o * n; };
  // a cell of the seed's own: places drawn by weight, never three alike in a row unless it is the root
  auto drawn = [&](std::initializer_list<std::pair<int, int>> from, uint32_t what, int i) { int sum = 0; for (auto &f : from) sum += f.second; int at = pick(sum, what, i); for (auto &f : from) if ((at -= f.second) < 0) return f.first; return 0; };
  switch (c.line.kind) {
    case LkSong: case LkCall: case LkUnder: case LkLeft: {   // a motif, its repeats as the form says, closing on the tonic
      static const int forms[8][4] = {{0, 0, 0, 1}, {0, 0, 1, 0}, {0, 1, 0, 2}, {0, 2, 1, 0}, {0, 0, 1, 2}, {0, 1, 1, 2}, {0, 1, 1, 0}, {0, 1, 2, 0}}; const int *f = forms[c.line.kind == LkCall ? 2 : pick(8, 1)]; int had[3] = {-1, -1, -1};
      for (int s = 0; s < segs; ++s) {
        const int from = s * in, to = std::min(m, from + in), k = c.line.kind == LkCall ? (segs == 4 ? f[s] : 0) : f[segs == 4 ? s : s * 3]; const bool again = had[k] >= 0 && c.line.kind != LkCall ? true : had[k] >= 0; int at = k == 0 ? c.key.degree(pick(2, 2) * 2 + (u(3) < .25f ? 4 : 0)) : c.key.degree(2 + pick(4, 4, k)), before = 0; const int move = again && u(5, s) < .35f ? pick(3, 6, s) - 1 : 0;
        for (int i = from; i < to; ++i) { if (again && had[k] + i - from < m && i - from < in) v[size_t(i)] = v[size_t(had[k] + i - from)] + move; else { if (i > from) { before = w.next(at, before, 10u + uint32_t(k), i - from, strong(i)); at += before; } v[size_t(i)] = at; } }
        if (again && to - from > 2 && u(7, s) < .6f) v[size_t(to - 2)] = v[size_t(to - 2)] + (u(8, s) < .5f ? 1 : -1); if (had[k] < 0) had[k] = from; if (s & 1 || s == segs - 1) cadence(to - 1, s == segs - 1); else if (c.line.kind == LkCall) cadence(to - 1, false);
      } break;
    }
    case LkArch: { const float top = .3f + .5f * u(1), bend = .6f + .8f * u(5); const int low = -pick(4, 2); int lilt = 0; for (int i = 0; i < m; ++i) { const float x = m > 1 ? float(i) / float(m - 1) : 0, y = x < top ? std::pow(x / top, bend) : std::pow((1 - x) / (1 - top), bend) * .9f; lilt = u(3, i) < .4f ? pick(3, 4, i) - 1 : 0; v[size_t(i)] = low + int(std::lround(y * float(span - 1))) + lilt; } cadence(m - 1, true); break; }
    case LkFive: { const int k = 3 + pick(3, 1); int cell[6]; int at = pick(3, 2); for (int i = 0; i < k; ++i) { cell[i] = at; at += (u(3, i) < .5f ? 1 : -1) * (u(4, i) < .75f ? 1 : 2); at = std::clamp(at, -2, 2 + span * 5 / std::max(5, n * 2)); } const int quarter = std::max(1, m * 3 / 4); for (int i = 0; i < m; ++i) v[size_t(i)] = fiveOf(c.key, cell[i % k] + (i >= quarter ? pick(3, 5, i) - 1 : 0)); v[size_t(m - 1)] = fiveOf(c.key, u(6) < .6f ? 0 : 3); break; }
    case LkRuns: { int at = pick(std::max(3, span / 2), 1), d = u(2) < .5f ? 1 : -1; for (int i = 0; i < m; ++i) { v[size_t(i)] = at; if (u(3, i) < (strong(i) ? .3f : .08f)) d = -d; const int by = u(4, i) < .14f ? 2 : u(4, i) > .93f ? 4 : 1; if (at + d * by > span) d = -1; if (at + d * by < -span / 3) d = 1; at += d * by; } break; }
    case LkAngular: { int at = pick(4, 1), d = 1; int last[4] = {99, 99, 99, 99}; for (int i = 0; i < m; ++i) { for (int t = 0; t < 3 && (at == last[0] || at == last[1] || at == last[2] || at == last[3]); ++t) at += u(5, i) < .5f ? 1 : -1; v[size_t(i)] = at; last[i & 3] = at; static const int leap[] = {3, 4, 6, 5, 3, 8, 1, 2}; const int by = leap[pick(8, 2, i)]; d = u(3, i) < .72f ? -d : d; if (at + d * by > span) d = -1; if (at + d * by < -span / 2) d = 1; at = std::clamp(at + d * by, -span / 2, span); } break; }
    case LkFalling: { int at = std::min(span, n + pick(4, 1) - 1); const float often = .2f + .25f * u(4); for (int i = 0; i < m; ++i) { v[size_t(i)] = at; const int left = m - 1 - i; if (left <= 0) break; at += u(2, i) < often ? pick(2, 3, i) : -std::max(1, int(std::lround(float(at) / float(left) * (.5f + 1.2f * u(5, i))))); at = std::max(at, -1); } v[size_t(m - 1)] = 0; break; }
    case LkTurns: { int cell[2][6]; const int len = 3 + pick(3, 4); for (int k = 0; k < 2; ++k) { int at = pick(3, 2, k); for (int i = 0; i < len; ++i) { cell[k][i] = at; const int d = (u(3, k * 8 + i) < .5f ? 1 : -1) * (u(5, k * 8 + i) < .72f ? 1 : 2); at = at + d > 3 || at + d < -2 ? at - d : at + d; } } static const int rests[] = {0, 3, 4, 1, 0, -1, 2, 0}; for (int i = 0; i < m; ++i) { const int g = i / len; v[size_t(i)] = (g % 4 ? c.key.degree(rests[pick(8, 1, g % 4)]) : 0) + cell[g % 4 ? pick(2, 6, g % 4) : 0][i % len]; } v[size_t(m - 1)] = 0; break; }
    case LkHymn: { Walker h{z, -2, std::min(span, n)}; h.leaps = .03f; h.repeats = .12f; h.steps = .85f; int at = pick(2, 1) * 2, b = 0; for (int i = 0; i < m; ++i) { v[size_t(i)] = at; b = h.next(at, b, 2, i, true); at += b; if (m >= 8 && i == m / 2 - 1) cadence(i, false); } cadence(m - 1, true); break; }
    case LkSequence: { const int k = 3 + pick(3, 1); int cell[6]; int at = 0; for (int i = 0; i < k; ++i) { cell[i] = at; const int d = (u(2, i) < .62f ? 1 : -1) * drawn({{1, 5}, {2, 4}, {3, 2}, {4, 1}}, 4, i); at = at + d > 5 || at + d < -2 ? at - d : at + d; } const int d = u(3) < .6f ? 1 : -1, by = u(5) < .75f ? 1 : 2, turn = std::max(2, span / 2 / by); for (int i = 0; i < m; ++i) { const int g = i / k, t = g % (turn * 2), up = t < turn ? t : turn * 2 - t; v[size_t(i)] = (d > 0 ? up : turn - up) * by + cell[i % k]; } break; }

    // basses: degrees over the root (0 root, 4 its fifth, 7 its octave, 6 its seventh)
    case LkRoots: { const int len = 4 + 4 * pick(2, 4) - (u(5) < .2f); int habit[8]{}; for (int i = 1; i < 8; ++i) if (u(3, i) < .24f) habit[i] = drawn({{7, 5}, {4, 4}, {-3, 2}, {6, 2}, {-1, 1}, {2, 1}}, 6, i); for (int i = 0; i < m; ++i) v[size_t(i)] = strong(i) && u(8, i) < .7f ? 0 : habit[i % len]; if (u(1) < .6f) v[size_t(m - 1)] = drawn({{-1, 3}, {4, 3}, {6, 2}, {1, 2}, {-3, 1}}, 2, 0); if (m > 5 && u(9) < .35f) v[size_t(m - 2)] = drawn({{0, 2}, {7, 2}, {4, 2}, {2, 1}}, 7, 0); break; }
    case LkOctaves: { const float how = u(1); const int len = 3 + pick(6, 4); int other[8]{}; for (int i = 0; i < 8; ++i) other[i] = u(5, i) < .22f ? drawn({{4, 3}, {6, 3}, {2, 1}, {3, 1}}, 6, i) : -1; for (int i = 0; i < m; ++i) { const bool up = how < .5f ? weight(c.where[size_t(i)], c.per) < 3 : how < .75f ? (i & 1) != 0 : u(7, i % len) < .5f; v[size_t(i)] = i && other[i % len] >= 0 && !strong(i) ? other[i % len] : up ? 7 : 0; } v[0] = 0; if (m > 4 && u(2) < .5f) { v[size_t(m - 1)] = drawn({{6, 3}, {4, 2}, {1, 1}, {-1, 1}}, 3, 0); if (u(3) < .5f) v[size_t(m - 2)] = drawn({{4, 2}, {7, 2}, {2, 1}}, 8, 0); } break; }
    case LkAcid: { int p[8]; for (int i = 0; i < 8; ++i) p[i] = i < 3 ? 0 : i == 3 ? 7 : drawn({{7, 4}, {2, 3}, {6, 3}, {4, 2}, {3, 2}, {9, 1}, {1, 2}, {-1, 2}}, 1, i); const float stay = .1f + .25f * u(4); const int len = u(5) < .4f ? m : 5 + pick(8, 6); for (int i = 0; i < m; ++i) v[size_t(i)] = i % len && u(2, i % len) < stay ? v[size_t(i - 1)] : p[pick(8, 3, i % len)]; v[0] = 0; break; }
    case LkWalk: { int at = 0, d = 1; for (int i = 0; i < m; ++i) { v[size_t(i)] = at; if (u(1, i) < .25f) d = -d; at += d * (u(2, i) < .3f ? 2 : 1); if (at > (span > 8 ? 9 : 7)) d = -1; if (at < -3) d = 1; } v[0] = 0; break; }
    case LkFunk: { static const int p[] = {7, 6, 4, 0, 7, 2, 0, 6}; for (int i = 0; i < m; ++i) v[size_t(i)] = i == 0 ? 0 : strong(i) && u(1, i) < .5f ? 0 : p[pick(8, 2, i)]; break; }
    case LkBerlin: { static const int lens[] = {8, 8, 8, 6, 7, 5, 8, 12}; const int len = lens[pick(8, 2)]; int p[12]; p[0] = 0; for (int i = 1; i < len; ++i) { p[i] = drawn({{0, 6}, {7, 4}, {4, 4}, {2, 3}, {6, 3}, {3, 2}, {9, 1}, {-1, 1}, {1, 1}}, 1, i); if (p[i] == p[i - 1] && p[i]) p[i] = p[i] == 4 ? 7 : 4; } for (int i = 0; i < m; ++i) v[size_t(i)] = p[i % len]; if (u(3) < .6f) v[size_t(pick(m, 4))] = p[pick(len, 5)]; break; }
    case LkPedal: { const float often = .08f + .22f * u(3); const int len = 5 + pick(12, 4); for (int i = 0; i < m; ++i) v[size_t(i)] = i && u(1, i % len) < often ? drawn({{1, 4}, {7, 3}, {-1, 2}, {4, 2}, {2, 1}, {6, 1}}, 2, i % len) : 0; break; }
    case LkHigh: { static const int from[] = {4, 2, 6, 7, 3, 5}; int tail[6], at = from[pick(6, 1)]; for (int i = 0; i < 6; ++i) { tail[i] = at; at = std::clamp(at + (u(3, i) < .65f ? -1 : 1) * (u(4, i) < .75f ? 1 : 2), 0, 8); } const int hold = std::max(1, int(float(m) * (.35f + .4f * u(5)))), by = 1 + pick(2, 6), guest = drawn({{2, 3}, {1, 2}, {4, 2}, {-1, 1}}, 7, 0); for (int i = 0; i < m; ++i) v[size_t(i)] = 7 + (i < hold ? (u(2, i % 8) < .2f ? guest : 0) : tail[((i - hold) / by) % 6]); break; }
    case LkFifths: { static const int p[] = {4, -3, 4, 6, 7, -3}; for (int i = 0; i < m; ++i) v[size_t(i)] = i == 0 || (strong(i) && u(1, i) < .55f) ? 0 : p[pick(6, 2, i)]; if (m > 3) v[size_t(m - 1)] = u(3) < .5f ? -1 : 4; break; }
    case LkCreep: { int at = 0; for (int i = 0; i < m; ++i) { v[size_t(i)] = at; at += u(1, i) < .45f ? 1 : u(1, i) < .85f ? -1 : 0; at = std::clamp(at, -2, 4); } v[size_t(m - 1)] = v[0]; break; }

    // ostinati
    case LkCell: { const int k = 3 + pick(5, 1); int cell[8]; int at = 0; for (int i = 0; i < k; ++i) { cell[i] = at; static const int d[] = {2, 4, -1, 1, 3, -2, 5, 2}; at = wrap(at + d[pick(8, 2, i)], std::max(4, span)); } for (int i = 0; i < m; ++i) v[size_t(i)] = cell[i % k]; break; }
    case LkTwoLoops: { const int a = 4 + pick(4, 1), b = a == 7 ? 5 : a + 1 + pick(2, 2); static const int p[] = {0, 0, 2, 4, 1, 0, 2, 3}; for (int i = 0; i < m; ++i) v[size_t(i)] = p[pick(8, 3, i % a)] + (p[pick(8, 4, i % b)]); break; }
    case LkAdding: { int i = 0, len = 1 + pick(2, 5), dir = 1; const int most = 4 + pick(4, 1); int cell[8]; int at = pick(3, 2); for (int k = 0; k < 8; ++k) { cell[k] = at; const int d = (u(3, k) < .68f ? 1 : -1) * drawn({{1, 5}, {2, 4}, {3, 1}}, 4, k); at = at + d > 8 || at + d < -2 ? at - d : at + d; } while (i < m) { for (int k = 0; k < len && i < m; ++k) v[size_t(i++)] = cell[k]; len += dir; if (len >= most) dir = -1; if (len <= 1) dir = 1; } break; }
    case LkCanon: { int p[5] = {0}; for (int i = 1; i < 5; ++i) p[i] = p[i - 1] + drawn({{1, 4}, {2, 4}, {3, 1}}, 1, i); const int len = 5 + pick(4, 3); for (int i = 0; i < m; ++i) v[size_t(i)] = p[pick(5, 2, i % len)]; break; }
    case LkInterlock: { int p[8]; for (int i = 0; i < 8; ++i) { p[i] = pick(4, 1, i); if (i && p[i] == p[i - 1]) p[i] = (p[i] + 1 + pick(3, 3, i)) % 4; } const int up = pick(3, 2), turn = pick(4, 4); for (int i = 0; i < m; ++i) v[size_t(i)] = fiveOf(c.key, p[i % 8] + (i / 8 % 4 == 3 ? 1 : 0) + (i % 8 == 7 ? (i / 8 + turn) % 2 : 0) + up); break; }
    case LkChanges: { const int b = 4 + pick(4, 1); int row[8]; int at = 0; for (int k = b - 1; k >= 0; --k) { row[k] = at; at += u(2, k) < .72f ? 1 : 2; } if (u(3) < .45f) for (int k = b - 1; k > 0; --k) std::swap(row[k], row[pick(k + 1, 4, k)]); const int lag = pick(2, 5); for (int i = 0, w = 0; i < m; ++w) { for (int k = 0; k < b && i < m; ++k) v[size_t(i++)] = row[k]; for (int k = (w + lag) & 1; k + 1 < b; k += 2) if (u(6, w % 5 * 8 + k) < .88f) std::swap(row[k], row[k + 1]); } break; }   // (as bells are rung, with a pair staying now and then)
    case LkPulse: { const int len = 5 + pick(8, 4); const float home = .25f + .35f * u(3); for (int i = 0; i < m; ++i) v[size_t(i)] = (strong(i) && u(5, i % len) < .8f) || u(1, i % len) < home ? 0 : drawn({{4, 4}, {2, 3}, {7, 3}, {5, 2}, {3, 2}, {1, 1}, {6, 2}, {-3, 1}}, 2, i % len); break; }
    case LkBuild: { static const int p[] = {0, 4, 2, 7, 0, 5, 1, 4}; for (int i = 0; i < m; ++i) v[size_t(i)] = p[pick(8, 1, i % 8)]; break; }

    // drums: pitches few and far apart
    case LkOne: for (int i = 0; i < m; ++i) v[size_t(i)] = 0; break;
    case LkTwo: { const int gap = u(1) < .5f ? 4 : u(1) < .8f ? 3 : 7; for (int i = 0; i < m; ++i) v[size_t(i)] = u(2, i) < .5f ? gap : 0; v[0] = 0; break; }
    case LkThree: { static const int p[3][3] = {{4, 2, 0}, {7, 4, 0}, {6, 3, 0}}; const int a = pick(3, 1); int k = pick(3, 2); for (int i = 0; i < m; ++i) { v[size_t(i)] = p[a][k]; if (u(3, i) < .7f) k = (k + 1) % 3; } break; }
    case LkTumble: { const int k = 3 + pick(4, 1); int drop[8], at = 0; for (int i = k - 1; i >= 0; --i) { drop[i] = at; at += 1 + pick(3, 2, i); } for (int i = 0; i < m; ++i) { const int g = i / k % 4; v[size_t(i)] = drop[i % k] + (g ? pick(4, 3, g) - 1 : 0); } break; }
    case LkTalk: { static const int p[] = {0, 1, 4, 5, 7, 2, 8, 0}; for (int i = 0; i < m; ++i) { const bool high = (i / 3) & 1; v[size_t(i)] = (high ? 5 : 0) + p[pick(high ? 4 : 3, 1, i % 6)]; } break; }
    case LkWander: { Walker k{z, 0, std::max(5, span)}; k.repeats = .12f; int at = 0, b = 0; for (int i = 0; i < m; ++i) { v[size_t(i)] = fiveOf(c.key, at / 2 + (i & 1)); b = k.next(at, b, 1, i % 8, false); at += b; } break; }
    case LkUp: case LkDown: case LkUpDown: case LkConverge: case LkWave: case LkBroken: case LkSkips: case LkThumb: case LkScattered: case LkArpOver: {   // the order's numbers: where it begins, when it starts over, where it skips
      const int from = u(1) < .5f ? 0 : pick(8, 2), loop = u(3) < .3f ? m : 5 + pick(12, 4); const float skips = .06f + .2f * u(5); int jump = 0; for (int i = 0; i < m; ++i) { if (i % loop == 0) jump = 0; else if (u(6, i % loop) < skips) jump += drawn({{1, 4}, {-1, 3}, {2, 2}, {3, 1}}, 7, i % loop); v[size_t(i)] = std::max(0, from + i % loop + jump); } break;
    }
    case LkFifthsHeld: case LkRootHeld: case LkStagger: case LkBells: case LkCloud: { const int len = 2 + pick(6, 1); for (int i = 0; i < m; ++i) v[size_t(i)] = pick(12, 2, i % len); break; }
    default: for (int i = 0; i < m; ++i) v[size_t(i)] = i; break;   // (chords, arpeggios, drones number their notes: what they play is the chord's)
  }
}
int stepOf(const VaultSeq &q, int e) {   // MOVES: the whole line, so many rungs up or down
  static const int to[6][4] = {{0, 2, 0, -2}, {0, 1, 2, 1}, {0, -1, -2, -1}, {0, 3, 4, 3}, {0, 0, 3, 2}, {0, -2, -3, 0}}, near[3][4] = {{0, 1, 0, -1}, {0, 0, 1, 0}, {0, 0, -1, 0}}; const uint32_t z = bits(q.pitchSeed, 90); return q.pitchVary < 25 ? near[among(3, z, 7)][e % 4] : to[among(6, z, 7)][e % 4];
}
// The cycle's variation, laid over home. `shift` is for the whole; what turns, turns back after eight.
void vary(Cycle &c, int &shift) {
  const VaultSeq &q = c.q; if (!q.pitchVary) return; const int every = vaultSeqEvery(q.pitchEvery), e = cycleEpoch(c.cycle, every), m = c.homes; const float amount = float(q.pitchVary) * .01f; const uint32_t z = bits(q.pitchSeed, 90); auto &v = c.rel; int how = q.how; const bool turn = varies(c.cycle, every);
  if (how == VhFree) { if (!turn) return; static const int some[] = {VhAnswer, VhOctave, VhMirror, VhAnswer, VhTurn}; how = some[among(5, z, 1, uint32_t(e))]; }
  switch (how) {
    case VhMutate: { const int each = std::max(1, int(std::lround(float(m) * amount * .18f))); for (int k = 0; k < e * each; ++k) { const int i = m > 1 ? 1 + among(m - 1, z, 2, uint32_t(k)) : 0; static const int d[] = {1, -1, 2, -2, 1, -1, 4, -3}; v[size_t(i)] += d[among(8, z, 3, uint32_t(k))]; } break; }   // it drifts, a note or two each time, and comes home
    case VhAnswer: { if (!turn) return; const int from = std::max(1, m - std::max(1, int(std::lround(float(m) * (.15f + .45f * amount))))); for (int i = from; i < m; ++i) { const int d = among(5, z, 4, uint32_t(i), uint32_t(e)) - 2; v[size_t(i)] += d ? d : 1; } if (m > 2 && chance(z, 5, uint32_t(e)) < .6f) v[size_t(m - 1)] = v[0] + (chance(z, 6, uint32_t(e)) < .5f ? 0 : c.key.degree(4)); break; }
    case VhMove: shift += stepOf(q, e); break;
    case VhOctave: if (turn) for (int i = 0; i < m; ++i) if (chance(z, 8, uint32_t(i), uint32_t(e)) < amount * .5f) v[size_t(i)] += 1000 * (chance(z, 9, uint32_t(i), uint32_t(e)) < .75f ? 1 : -1); break;   // (1000: an octave, whatever a line counts in)
    case VhTurn: { const int by = e * std::max(1, int(std::lround(amount * 3))); std::array<int, VaultSeqSteps> w = v; for (int i = 0; i < m; ++i) v[size_t(i)] = w[size_t((i + by) % m)]; break; }
    case VhMirror: { if (!turn) return; const int from = int(std::lround(float(m) * (1 - std::min(1.f, .3f + amount)))); std::array<int, VaultSeqSteps> w = v; const bool back = e & 1; for (int i = from; i < m; ++i) v[size_t(i)] = back ? w[size_t(m - 1 - (i - from))] : 2 * w[size_t(from)] - w[size_t(i)]; break; }
    // LEARNS: a chain of what usually follows what, from the line itself. A cycle now and then is another way through it: the same
    // steps from note to note, in another order. It keeps its first note and its last.
    case VhLearn: {
      if (!turn || m < 4) return; const std::array<int, VaultSeqSteps> home = v; const float way = .25f + .65f * amount;
      for (int i = 1; i + 1 < m; ++i) {
        if (chance(z, 20, uint32_t(i), uint32_t(e)) >= way) continue; int from[VaultSeqSteps], n = 0; for (int near = 0; near < 2 && n < 2; ++near) { n = 0; for (int j = 0; j < m; ++j) if (std::abs(home[size_t(j)] - v[size_t(i - 1)]) <= near) from[n++] = (j + 1) % m; }
        if (n) v[size_t(i)] = home[size_t(from[among(n, z, 21, uint32_t(i), uint32_t(e))])];
      } break;
    }
    default: break;
  }
}
int octaves(int &v) { int o = 0; while (v > 500) { v -= 1000; o += 12; } while (v < -500) { v += 1000; o -= 12; } return o; }

// ---- chords: which degrees a kind stands on, then the nearest way there from the chord before
int voicesOf(int kind, int colour, int *z) {
  static const int table[][6] = {{3, 0, 2, 4}, {4, 0, 2, 4, 6}, {3, 0, 4, 9}, {3, 0, 3, 4}, {4, 0, 3, 6, 9}, {4, 0, 1, 2, 4}, {3, 0, 2, 6}, {3, 0, 2, 4}, {4, 2, 4, 6, 8}, {3, 0, 4, 7}};
  static const int other[][6] = {{4, 0, 2, 4, 7}, {4, 0, 4, 6, 9}, {4, 0, 4, 9, 11}, {3, 0, 1, 4}, {3, 0, 3, 6}, {3, 0, 1, 4}, {3, 0, 6, 9}, {4, 0, 2, 4, 6}, {4, 0, 2, 6, 8}, {2, 0, 4}}; const int k = std::clamp(kind - LkTriads, 0, 9); const int *t = (colour & 1 ? other : table)[k]; for (int i = 0; i < t[0]; ++i) z[i] = t[i + 1]; return t[0];
}
int chord(const Key &k, int degree, int kind, int colour, int *rung) {   // low to high
  int z[6]; const int n = voicesOf(kind, colour, z), r = k.degree(degree > 3 ? degree - 7 : degree); for (int i = 0; i < n; ++i) rung[i] = kind == LkQuartal || kind == LkClusters ? r + z[i] * k.n / 7 : k.above(r, z[i]); for (int i = 1; i < n; ++i) if (rung[i] <= rung[i - 1]) rung[i] = rung[i - 1] + 1; return n;
}
void lead(const Key &k, const int *from, int n, int *to, int m) {   // the inversion nearest to the chord before it
  int best[6], held[6]; long cost = 1 << 30; std::copy(to, to + m, held);
  for (int inv = -m; inv <= m; ++inv) { int t[6]; std::copy(held, held + m, t); for (int j = 0; j < std::abs(inv); ++j) { if (inv > 0) { t[0] += k.n * (1 + (t[m - 1] - t[0]) / k.n); std::sort(t, t + m); } else { t[m - 1] -= k.n * (1 + (t[m - 1] - t[0]) / k.n); std::sort(t, t + m); } } long d = 0; for (int i = 0; i < m; ++i) { int a = 99; for (int j = 0; j < n; ++j) a = std::min(a, std::abs(k.at(t[i]) - k.at(from[j]))); d += a; } long mid = 0; for (int i = 0; i < m; ++i) mid += k.at(t[i]) - k.root; d = d * 4 + std::labs(mid / m - 5); if (d < cost) { cost = d; std::copy(t, t + m, best); } }
  std::copy(best, best + m, to);
}
int voiced(const Cycle &c, int degree, int kind, int colour, int *rung) {   // led from the tonic's own place: the same chord always lands the same
  int m = chord(c.key, degree, kind, colour, rung); if (kind == LkPlaning || kind == LkQuartal || kind == LkPower || degree == 0) return m; int home[6]; const int n = chord(c.key, 0, kind, colour, home); lead(c.key, home, n, rung, m); return m;
}

void mono(Cycle &c, bool follow, int from) {   // a line of single notes
  int shift = 0; homeOf(c); vary(c, shift); int last = 0;
  for (int k = from; k < c.hits; ++k) {
    const auto &h = c.hit[size_t(k)]; int v = h.id >= 0 ? c.rel[size_t(h.id)] : last + (chance(c.q.pitchSeed, 120, uint32_t(h.step)) < .5f ? 0 : 1); const int o = octaves(v); last = v; int p;
    if (follow) { const int r = c.rootAt(h.step, true); p = c.key.above(r + shift, v); if (c.line.kind == LkWalk && k == c.hits - 1) { const int next = c.rootAt(float(c.n), true); p = next + (chance(c.q.pitchSeed, 121, c.q.pitchVary ? uint32_t(cycleEpoch(c.cycle, 1)) : 0u) < .5f ? 1 : -1); } }   // (a walk steps into the next root)
    else {
      p = v + shift; const bool snap = c.line.scope == VqLead || c.line.scope == VqHands;
      if (snap && h.id >= 0 && (weight(h.step, c.per) >= 3 || h.length > 3) && chance(c.q.pitchSeed, 122, uint32_t(h.id)) < .85f) { const int r = c.rootAt(h.step, false); int best = p, d = 99; for (int q = p - 3; q <= p + 3; ++q) { const int z = wrap(q - r, c.key.n); const bool in = z == 0 || z == wrap(c.key.above(r, 2) - r, c.key.n) || z == wrap(c.key.above(r, 4) - r, c.key.n); const int a = std::abs(q - p) * 2 + (q < p); if (in && a < d) { d = a; best = q; } } p = best; }
      else if (!snap) p += c.rootAt(h.step, false);
    }
    c.put(c.at(k), h.length, c.key.at(p) - c.key.root + o, c.loud(k), c.lean(k));
  }
}
void chords(Cycle &c, int kind, int lower) {
  const VaultSeq &q = c.q; const int every = vaultSeqEvery(q.pitchEvery), e = cycleEpoch(c.cycle, every); const float amount = float(q.pitchVary) * .01f; const bool turn = q.pitchVary && varies(c.cycle, every); const uint32_t z = bits(q.pitchSeed, 91);
  const int shift = q.pitchVary && (q.how == VhMove || q.how == VhTurn) ? stepOf(q, e) : 0;
  const int cell = 3 + among(6, q.pitchSeed, 96); const float moves = .15f + .35f * chance(q.pitchSeed, 97); const int turned = among(3, q.pitchSeed, 98), reach = c.span > c.key.n ? 1 : 0;
  for (int k = 0; k < c.hits; ++k) {
    const auto &h = c.hit[size_t(k)]; int rung[6]; int degree = c.chordAt(h.step), tint = int(bits(q.pitchSeed, 92, uint32_t(degree)) & 1); const float p = float(h.step) / float(c.n);
    // varied: near its end another colour, a chord a third away, or its top moving
    const bool here = turn && p >= 1 - (.25f + .5f * amount); const int what = among(4, z, 2, uint32_t(e)); if (here && what == 0) tint ^= 1; if (here && what == 1) degree = (degree + (chance(z, 3, uint32_t(e)) < .5f ? 2 : 5)) % 7;
    int m = voiced(c, degree, kind, tint, rung); if (reach && m < 5 && chance(q.pitchSeed, 93) < .5f) { rung[m] = rung[0] + c.key.n * (1 + (rung[m - 1] - rung[0]) / c.key.n); ++m; }
    if (here && what >= 2) rung[m - 1] += what == 2 ? 1 : h.id % 2 ? 2 : -1; if (kind == LkPlaning) { const int ride[] = {0, 1, 2, 1, 0, -1, 1, 3}; const int r = ride[among(8, q.pitchSeed, 94, uint32_t(std::max<int>(0, h.id) % 4))]; for (int i = 0; i < m; ++i) rung[i] += r; }
    // the seed's own: which inversion it lies in, and an upper voice with something to say on the weaker hits
    for (int t = 0; t < turned && kind != LkPower && m > 2; ++t) { const int up = rung[0] + c.key.n * (1 + (rung[m - 1] - rung[0]) / c.key.n); if (up - rung[1] > c.key.n * 2) break; for (int i = 0; i + 1 < m; ++i) rung[i] = rung[i + 1]; rung[m - 1] = up; }
    if (!here && h.id > 0 && h.id % cell && chance(q.pitchSeed, 99, uint32_t(h.id % cell)) < moves) { static const int to[] = {1, -1, 1, 2, 3, -2}; const int i = chance(q.pitchSeed, 88, uint32_t(h.id % cell)) < .7f ? m - 1 : m / 2; rung[i] += to[among(6, q.pitchSeed, 89, uint32_t(h.id % cell))]; std::sort(rung, rung + m); }
    const int vel = c.loud(k) - 2 * m, press = c.lean(k); const float spread = h.length > 3 && chance(q.pitchSeed, 95) < .3f ? .12f : 0;   // (now and then rolled, as by a hand)
    for (int i = 0; i < m; ++i) { int s = c.key.at(rung[i] + shift) - c.key.root; while (s < lower) s += 12; if (q.how == VhOctave && turn && i == m - 1 && chance(z, 4, uint32_t(h.step), uint32_t(e)) < amount) s += 12; bool twice = false; for (int j = 0; j < i; ++j) twice |= c.key.at(rung[j] + shift) == c.key.at(rung[i] + shift); if (!twice) c.put(c.at(k) + spread * float(i), h.length - spread * float(i), s, vel - (i && i < m - 1 ? 5 : 0), press); }
  }
}
void arpeggio(Cycle &c, int kind, int from) {
  int shift = 0; homeOf(c); vary(c, shift); const uint32_t z = c.q.pitchSeed; const int colour = among(12, z, 100), notes = colour < 6 ? 3 : 4; int last = 0;
  static const int tones[12][4] = {{0, 2, 4, 7}, {0, 2, 4, 7}, {0, 4, 7, 9}, {0, 1, 4, 7}, {0, 3, 4, 7}, {0, 2, 6, 7}, {0, 2, 4, 6}, {0, 2, 4, 6}, {0, 4, 6, 8}, {0, 1, 2, 4}, {0, 2, 4, 5}, {0, 3, 4, 6}};
  for (int k = from; k < c.hits; ++k) {
    const auto &h = c.hit[size_t(k)]; int i = h.id >= 0 ? c.rel[size_t(h.id)] : last; const int o = octaves(i); last = i; i = std::abs(i); const int size = std::max(2, notes * std::clamp<int>(c.q.range, 1, 4)), turn = std::max(1, 2 * (size - 1)); int j;
    switch (kind) {
      case LkDown: j = size - 1 - i % size; break; case LkUpDown: case LkWave: { const int t = i % turn; j = t < size ? t : turn - t; break; }
      case LkConverge: { const int t = i % size; j = t & 1 ? size - 1 - t / 2 : t / 2; break; } case LkBroken: { static const int b[4] = {0, 2, 1, 2}; j = b[i % 4] + (i / 4 % std::max<int>(1, c.q.range)) * notes; break; }
      case LkSkips: { const int t = (i * 2) % turn; j = t < size ? t : turn - t; break; } case LkThumb: j = i & 1 ? 1 + (i / 2) % (size - 1) : 0; break; case LkScattered: j = among(size, z, 101, uint32_t(i % 24)); break; default: j = i % size;
    }
    const int r = c.rootAt(h.step, false), p = c.key.above(r + shift, tones[colour][j % notes]) + c.key.n * (j / notes);
    c.put(c.at(k), h.length, c.key.at(p) - c.key.root + o, c.loud(k), c.lean(k));
  }
}
void drone(Cycle &c) {
  int shift = 0; homeOf(c); vary(c, shift); const int kind = c.line.kind; const uint32_t z = c.q.pitchSeed; static const int cloud[5] = {0, 1, 4, 8, 9}, stag[6] = {0, 4, 7, 8, 11, 2}, bells[8] = {4, 7, 8, 11, 14, 9, 2, 12};
  if (kind == LkSlow) { chords(c, LkOpen, -12); return; }
  for (int k = 0; k < c.hits; ++k) {
    const auto &h = c.hit[size_t(k)]; int i = h.id >= 0 ? c.rel[size_t(h.id)] : k; const int o = octaves(i); i = std::abs(i); const int r = c.rootAt(h.step, true) + shift, vel = c.loud(k) - 8, press = std::max(30, c.lean(k)); const float len = h.length, at = c.at(k); auto tone = [&](int d, int oct, float late, int v) { c.put(at + late, len - late, c.key.at(c.key.above(r, d)) - c.key.root + 12 * oct + o, v, press); };
    switch (kind) {
      case LkFifthsHeld: tone(0, 0, 0, vel); if (k == 0 || i % 2 == 0) tone(4, 0, 0, vel - 6); if (c.q.range > 1 && i % 3 != 1) tone(i % 2 ? 8 : 7, 0, 0, vel - 12); break;
      case LkRootHeld: if (i % 3 == 0 || k == 0) tone(0, 0, 0, vel); tone(0, i % 3 == 1 ? -1 : 1, 0, vel - 8); if (i % 3 == 2) tone(4, 0, 0, vel - 12); break;
      case LkStagger: tone(stag[among(c.q.range > 1 ? 6 : 4, z, 110, uint32_t(i))], 0, 0, vel); if (k == 0) tone(0, -1, 0, vel - 4); break;
      case LkBells: tone(bells[among(8, z, 111, uint32_t(i))], 1 + (c.q.range > 2 && i % 3 == 2), 0, vel + 6); break;
      default: { const int off = i % 3; for (int j = 0; j < 4; ++j) tone(cloud[(j + off) % 5], (j + off) % 5 < 2 ? 1 : 0, 0, vel - 6 - j * 2); }
    }
  }
}
void hands(Cycle &c) {   // the left hand where chords change and bars begin, the right hand over it
  const int kind = c.line.kind, bar = std::max(1, int(std::lround(c.per * 4))), half = std::max(1, bar / 2); const uint32_t z = c.q.pitchSeed; const bool twice = chance(z, 130) < .5f && kind != LkUnder;
  for (int s = 0; s < c.n; s += half) {
    const bool first = s % bar == 0; if (!first && !twice && c.chordAt(float(s)) == c.chordAt(float(s - half))) continue; const int r = c.rootAt(float(s), true); int d = first || c.chordAt(float(s)) != c.chordAt(float(std::max(0, s - half))) ? 0 : chance(z, 131, uint32_t(s)) < .6f ? 4 : 7; if (d == 4 && r > 0) d = -3;
    const float len = float(twice ? half : bar) * (kind == LkStride ? .55f : .94f); c.put(float(s), std::min(len, float(c.n - s)), c.key.at(c.key.above(r, d)) - c.key.root - 24, 88, kind == LkStride ? 0 : 24);
    if (kind == LkUnder && first) { int rung[6]; const int m = voiced(c, c.chordAt(float(s)), LkShells, 0, rung); for (int i = 1; i < m; ++i) c.put(float(s), len, c.key.at(rung[i]) - c.key.root - 12, 64, 20); }
  }
  if (kind == LkStride) { std::array<Hit, VaultSeqSteps> all = c.hit; const int n = c.hits; int m = 0; for (int k = 0; k < n; ++k) if (all[size_t(k)].step % bar != 0) c.hit[size_t(m++)] = all[size_t(k)]; if (m) { c.hits = m; chords(c, chance(z, 132) < .5f ? LkSevenths : LkNinths, -7); } c.hits = n; c.hit = all; }
  else if (kind == LkArpOver) arpeggio(c, among(2, z, 133) ? LkUpDown : LkBroken, 0); else mono(c, false, 0);
}
} // namespace

bool VaultSeq::operator==(const VaultSeq &o) const {
  return on == o.on && want == o.want && scope == o.scope && line == o.line && harmony == o.harmony && change == o.change && octave == o.octave && range == o.range && how == o.how && pitchVary == o.pitchVary && pitchEvery == o.pitchEvery && pitchSeed == o.pitchSeed && scale == o.scale && root == o.root && rhythm == o.rhythm && length == o.length && clock == o.clock && density == o.density && swing == o.swing && gate == o.gate && accent == o.accent && rhythmVary == o.rhythmVary && rhythmEvery == o.rhythmEvery && rhythmSeed == o.rhythmSeed && swell == o.swell && motion == o.motion && targets == o.targets && depth == o.depth && pace == o.pace && smooth == o.smooth && modVary == o.modVary && modEvery == o.modEvery && modSeed == o.modSeed;
}
const char *vaultSeqScopeName(int k) { static const char *const n[] = {"LEAD", "BASSLINE", "CHORDS", "ARPEGGIO", "OSTINATO", "PERCUSSION", "DRONE", "TWO HANDS"}; return n[std::clamp(k, 0, int(VaultSeqScopes) - 1)]; }
const char *vaultSeqHowName(int k) { static const char *const n[] = {"DRIFTS", "ANSWERS", "MOVES", "OCTAVES", "TURNS", "MIRRORS", "FREE", "LEARNS"}; return n[std::clamp(k, 0, int(VaultSeqHows) - 1)]; }
const char *vaultSeqMotionName(int k) { static const char *const n[] = {"STEPS", "GLIDES", "WAVES", "RAMPS", "PULSES", "BLOCKS", "MIXED"}; return n[std::clamp(k, 0, int(VaultSeqMotions) - 1)]; }
const char *vaultSeqClockName(int k) { static const char *const n[] = {"1/2", "1/4", "1/4 T", "1/8", "1/8 T", "1/16", "1/16 T", "1/32"}; return n[std::clamp(k, 0, VaultSeqClocks - 1)]; }
const char *vaultSeqPaceName(int k) { static const char *const n[] = {"STEP", "HALF BEAT", "BEAT", "HALF BAR", "BAR"}; return n[std::clamp(k, 0, VaultSeqPaces - 1)]; }
const char *vaultSeqChangeName(int k) { static const char *const n[] = {"HALF BAR", "BAR", "2 BARS", "4 BARS", "8 BARS", "CYCLE"}; return n[std::clamp(k, 0, VaultSeqChanges - 1)]; }
double vaultSeqStepsPerBeat(int k) { return StepsABeat[std::clamp(k, 0, VaultSeqClocks - 1)]; }
int vaultSeqEvery(int k) { return Everies[std::clamp(k, 0, VaultSeqEveries - 1)]; }
int vaultSeqLines() { return LineCount; }
const char *vaultSeqLineName(int k) { return Lines[std::clamp(k, 0, LineCount - 1)].name; }
int vaultSeqLineScope(int k) { return Lines[std::clamp(k, 0, LineCount - 1)].scope; }
int vaultSeqNextLine(const VaultSeq &q, int d) { int k = q.line; do k = wrap(k + (d < 0 ? -1 : 1), LineCount); while (Lines[k].scope != q.scope && k != q.line); return k; }
int vaultSeqRhythms() { return RhythmCount; }
const char *vaultSeqRhythmName(int k) { return Rhythms[std::clamp(k, 0, RhythmCount - 1)].name; }
bool vaultSeqRhythmFits(int r, int scope) { return r >= 0 && r < RhythmCount && Rhythms[r].fits >> scope & 1; }
int vaultSeqNextRhythm(const VaultSeq &q, int d) { int k = q.rhythm; do k = wrap(k + (d < 0 ? -1 : 1), RhythmCount); while (!vaultSeqRhythmFits(k, q.scope) && k != q.rhythm); return k; }
int vaultSeqHarmonies() { return HarmonyCount; }
std::string vaultSeqHarmonyText(const VaultSeq &q) { if (q.harmony != HarmonyCount - 1) return vaultSeqHarmonyName(q.harmony); static const char *const n[] = {"I", "II", "III", "IV", "V", "VI", "VII"}; const auto h = harmonyOf(q); std::string t = "FREE:"; for (int k = 0; k < std::min(4, h.n); ++k) t += std::string(" ") + n[h.d[k] - 1]; return h.n > 4 ? t + "..." : t; }
const char *vaultSeqHarmonyName(int k) { return Harmonies[std::clamp(k, 0, HarmonyCount - 1)].name; }
std::string vaultSeqTitle(const VaultSeq &q) { return std::string(vaultSeqLineName(q.line)) + " / " + vaultSeqRhythmName(q.rhythm); }

// ---- draws
namespace {
int bitOf(uint32_t m, Dice &d) { int n = 0; for (int k = 0; k < 32; ++k) n += m >> k & 1; if (!n) return 0; int at = d.of(n); for (int k = 0; k < 32; ++k) if (m >> k & 1 && at-- == 0) return k; return 0; }
void drawLine(VaultSeq &q, Dice &d, bool other = true) { int in[LineCount], n = 0; for (int k = 0; k < LineCount; ++k) if (Lines[k].scope == q.scope && !(other && k == q.line)) in[n++] = k; if (n) q.line = uint8_t(in[d.of(n)]); }
// A line stays where it began: one octave (two, one time in five, where the line may), its variations drifting or
// answering in place, its chord mostly the one it stands on. One draw in eight TRAVELS: the line's whole range, and the
// variations that move it, turn it upside down or throw notes an octave away. (By hand every one of them is a knob.)
void drawPitch(VaultSeq &q, Dice &d) {
  const Line &l = Lines[q.line]; const bool travels = d.odds(.125f); const uint32_t stays = l.hows & uint32_t(Mu | An | (q.scope == VqChords ? 0 : Tu)); const float still = travels || l.still <= 0 ? l.still : l.still + (1 - l.still) * (q.scope == VqBass ? .35f : .5f);
  q.pitchSeed = bits(d.s, 0x91u) | 1u; q.range = uint8_t(travels ? d.in(l.rangeLo, l.rangeHi) : l.rangeHi > 1 && d.odds(.2f) ? 2 : 1); q.how = uint8_t(travels ? bitOf(l.hows, d) : bitOf(stays ? stays : uint32_t(An), d)); q.pitchVary = uint8_t(d.in(l.varyLo / 5, l.varyHi / 5) * 5); static const uint8_t e[] = {0, 1, 1, 1, 3, 3, 3, 5}; q.pitchEvery = e[d.of(8)]; if (q.how == VhMove && d.odds(.6f)) q.pitchEvery = uint8_t(std::max<int>(1, q.pitchEvery)); q.octave = int8_t(d.odds(.85f) ? 0 : d.odds(.5f) ? 1 : -1); if (q.scope == VqBass) q.octave = int8_t(d.odds(.85f) ? 0 : 1); if (q.scope == VqChords) q.octave = int8_t(d.odds(.8f) ? 0 : 1); if (q.scope == VqHands) q.octave = 0;
  if (!travels && q.scope != VqChords && q.scope != VqDrone && d.odds(.3f)) q.how = VhLearn;
  if (d.odds(still)) q.harmony = 0; else { uint32_t sum = 0; for (auto &h : Harmonies) sum += h.weight; int at = d.of(int(sum)); for (int k = 0; k < HarmonyCount; ++k) if ((at -= int(Harmonies[k].weight)) < 0) { q.harmony = uint8_t(k); break; } }
  static const uint8_t slow[] = {1, 2, 2, 3, 5}, quick[] = {0, 1, 1, 1, 2, 2, 5}; q.change = q.scope == VqDrone ? uint8_t(d.in(2, 3)) : q.scope == VqOstinato || q.scope == VqPercussion ? slow[d.of(5)] : quick[d.of(7)]; if (harmonyOf(q).n > 4 && q.change > 2) q.change = 1;
}
void drawRhythm(VaultSeq &q, Dice &d, bool any) {
  const Line &l = Lines[q.line]; int r = -1; if (!any || d.odds(.5f)) { int n = 0; while (n < 6 && l.rhythm[n]) ++n; for (int t = 0; t < 6 && (r < 0 || (any && r == q.rhythm)); ++t) r = rhythmOf(l.rhythm[d.of(n)]); }
  if (r < 0 || (any && r == q.rhythm)) { int in[RhythmCount], n = 0; for (int k = 0; k < RhythmCount; ++k) if (vaultSeqRhythmFits(k, q.scope) && k != q.rhythm) in[n++] = k; r = in[d.of(n)]; }
  const Rhythm &b = Rhythms[r]; q.swell = 1; q.rhythm = uint8_t(r); q.rhythmSeed = bits(d.s, 0x92u) | 1u; q.clock = uint8_t(bitOf(b.clocks, d)); if (q.scope == VqDrone) q.clock = std::min<uint8_t>(q.clock, 3); int bars = 1 << bitOf(b.bars, d); while (bars > 1 && bars * b.grid > VaultSeqSteps) bars /= 2; q.length = uint8_t(bars * b.grid);
  if (b.grid == 16 && d.odds(q.scope == VqOstinato || q.scope == VqArp || q.scope == VqPercussion ? .22f : .05f)) { static const uint8_t odd[] = {12, 14, 20, 24, 15, 13}; q.length = odd[d.of(6)]; }
  q.density = uint8_t(d.odds(.55f) ? 50 : d.in(7, 12) * 5); q.gate = uint8_t(d.in(b.gateLo / 5, b.gateHi / 5) * 5); q.swing = uint8_t(d.in(b.swingLo, b.swingHi)); if (q.swing < 53) q.swing = 50; q.accent = uint8_t(d.in(6, 18) * 5); q.rhythmVary = uint8_t(b.fixed && d.odds(.6f) ? 0 : d.in(2, 10) * 5); static const uint8_t e[] = {1, 1, 3, 3, 3, 5, 0}; q.rhythmEvery = e[d.of(7)];
}
void drawModulation(VaultSeq &q, int machine, Dice &d) {
  const int reach = vaultMachine(machine).reach; q.modSeed = bits(d.s, 0x93u) | 1u; q.motion = uint8_t(d.odds(.4f) ? VoMixed : d.of(VaultSeqMotions));   // (how many TARGETS is the performer's: never drawn)
  q.depth = uint8_t(d.in(5, 15) * 5); q.smooth = uint8_t(d.in(0, 20) * 5); static const uint8_t p[] = {0, 1, 1, 2, 2, 2, 3, 3, 4}; q.pace = p[d.of(9)]; if (q.scope == VqDrone) q.pace = std::max<uint8_t>(q.pace, 2); q.modVary = uint8_t(d.in(0, 14) * 5); if (reach) q.modVary = 0;   // (what is chosen stays chosen, until the performer turns VARIATION up)
  static const uint8_t e[] = {0, 1, 1, 3, 3, 5}; q.modEvery = e[d.of(6)];
}
void often(const VaultSeq &q, uint8_t &every) {   // a variation is worth waiting eight bars for, not more
  const double bars = q.length / vaultSeqStepsPerBeat(q.clock) / 4; while (every > 0 && bars * vaultSeqEvery(every) > 8.01) --every;
}
void drawScope(VaultSeq &q, int machine, int recipe, Dice &d) {
  if (q.want) { q.scope = uint8_t(q.want - 1); return; } const auto &k = vaultMachine(machine); const uint32_t fit = k.scopes && recipe >= 0 ? k.scopes(recipe) : 0, all = (1u << VaultSeqScopes) - 1; q.scope = uint8_t(bitOf(fit && d.odds(.8f) ? fit : all, d));
}
} // namespace
void vaultSeqDraw(VaultSeq &q, int machine, int recipe, int aspects, uint32_t seed) {
  Dice d{stir(seed ^ 0x5e90u)}; const bool had = q.on; q.on = true; if (aspects == VaAll) drawScope(q, machine, recipe, d); if (vaultSeqLineScope(q.line) != q.scope && !(aspects & VaPitch)) drawLine(q, d);
  if (aspects & VaPitch) { drawLine(q, d, had); drawPitch(q, d); } if (aspects & VaRhythm) drawRhythm(q, d, aspects != VaAll); if (aspects & VaModulation) drawModulation(q, machine, d); if (aspects == VaAll) q.targets = 0;   // (a new sequence arrives with MODULATION off)
  if (aspects & VaPitch) often(q, q.pitchEvery); if (aspects & VaRhythm) often(q, q.rhythmEvery); if (aspects & VaModulation) often(q, q.modEvery);
}
void vaultSeqScopeSet(VaultSeq &q, int machine, int recipe, int want, uint32_t seed) {
  q.want = uint8_t(std::clamp(want, 0, int(VaultSeqScopes))); Dice d{stir(seed ^ 0x5c09eu)}; q.on = true; if (!q.want) return; (void)machine; (void)recipe; q.scope = uint8_t(q.want - 1); drawLine(q, d); drawPitch(q, d); drawRhythm(q, d, false); often(q, q.pitchEvery); often(q, q.rhythmEvery);
}
void vaultSeqKeyDraw(VaultSeq &q, uint32_t seed) { Dice d{stir(seed ^ 0x4e15u)}; static const uint8_t s[] = {1, 1, 2, 2, 3, 4, 5, 6, 7, 8, 9, 11, 12, 15, 17, 18, 31, 33, 36, 37}; q.scale = s[d.of(int(sizeof s))]; q.root = uint8_t(d.of(12)); }
void vaultSeqCheck(VaultSeq &q, int machine) {
  auto in = [](uint8_t &v, int lo, int hi) { v = uint8_t(std::clamp<int>(v, lo, hi)); }; in(q.want, 0, VaultSeqScopes); in(q.scope, 0, VaultSeqScopes - 1); in(q.line, 0, LineCount - 1); if (Lines[q.line].scope != q.scope) for (int k = 0; k < LineCount; ++k) if (Lines[k].scope == q.scope) { q.line = uint8_t(k); break; } in(q.harmony, 0, HarmonyCount - 1); in(q.change, 0, VaultSeqChanges - 1); q.octave = int8_t(std::clamp<int>(q.octave, -3, 3)); in(q.range, 1, 4); in(q.how, 0, VaultSeqHows - 1); in(q.pitchVary, 0, 100); in(q.pitchEvery, 0, VaultSeqEveries - 1); in(q.scale, 0, Scales - 1); in(q.root, 0, 11);
  in(q.rhythm, 0, RhythmCount - 1); in(q.length, 1, VaultSeqSteps); in(q.clock, 0, VaultSeqClocks - 1); in(q.density, 0, 100); in(q.swing, 50, 75); in(q.gate, 5, 150); in(q.accent, 0, 100); in(q.swell, 0, 1); in(q.rhythmVary, 0, 100); in(q.rhythmEvery, 0, VaultSeqEveries - 1); in(q.motion, 0, VaultSeqMotions - 1); in(q.targets, 0, vaultSeqTargets(machine)); in(q.depth, 0, 100); in(q.pace, 0, VaultSeqPaces - 1); in(q.smooth, 0, 100); in(q.modVary, 0, 100); in(q.modEvery, 0, VaultSeqEveries - 1);
}

void vaultSeqPart(const VaultSeq &q, int scale, int root, int64_t cycle, VaultSeqPart &out) {
  out.notes = 0; out.length = std::clamp<int>(q.length, 1, VaultSeqSteps); const Key key = keyOf(scale, root); const Line &line = Lines[std::min<int>(q.line, LineCount - 1)]; const int centre = Centre[line.scope], low = centre - wrap(centre - root + 5, 12) + 5;   // the tonic nearest to where the scope lies
  Cycle c{q, key, line, std::max<int64_t>(0, cycle), out.length, 0, vaultSeqStepsPerBeat(q.clock), {}, 0, key.n * std::clamp<int>(q.range, 1, 4), out, low + 12 * q.octave};
  { std::array<Hit, VaultSeqSteps> h; VaultSeq s = q; s.rhythmVary = 0; c.homes = std::max(1, hitsOf(s, 0, h)); for (int k = 0; k < c.homes; ++k) c.where[size_t(k)] = h[size_t(k)].step; } c.hits = hitsOf(q, c.cycle, c.hit);
  if (line.kind == LkBuild) {   // a note more each cycle or so, until it is whole, then again from few
    const int grown = std::max(1, c.homes), phase = int(c.cycle % 12), want = phase >= 8 ? grown : std::max(1, grown * (phase + 2) / 9); int m = 0; std::array<Hit, VaultSeqSteps> all = c.hit; for (int k = 0; k < c.hits; ++k) { const int id = all[size_t(k)].id; int before = 0; if (id >= 0) { const float mine = chance(q.rhythmSeed, 140, uint32_t(id)); for (int j = 0; j < grown; ++j) before += j != id && chance(q.rhythmSeed, 140, uint32_t(j)) < mine; if (id == 0) before = 0; } if (id < 0 ? phase >= 8 : before < want) c.hit[size_t(m++)] = all[size_t(k)]; } c.hits = std::max(1, m);
  }
  switch (line.scope) {
    case VqBass: mono(c, true, 0); break; case VqChords: chords(c, line.kind, -14); break; case VqArp: arpeggio(c, line.kind, 0); break; case VqDrone: drone(c); break; case VqHands: hands(c); break;
    default:
      mono(c, false, 0);
      if (line.kind == LkCanon) {   // a second voice, the same a little later, the distance growing as it goes round
        const int n = out.notes, by = 1 + (q.pitchVary ? 1 : 0) * int((c.cycle / vaultSeqEvery(q.pitchEvery)) % std::max(1, out.length - 1)); for (int k = 0; k < n && out.notes < VaultSeqNotes; ++k) { VaultSeqNote v = out.note[size_t(k)]; v.at = std::fmod(v.at + float(by), float(out.length)); v.velocity = uint8_t(v.velocity * 4 / 5); if (q.range > 1) v.note = int8_t(std::min(103, v.note + 12)); out.note[size_t(out.notes++)] = v; }
      }
  }
  std::sort(out.note.begin(), out.note.begin() + out.notes, [](const VaultSeqNote &a, const VaultSeqNote &b) { return a.at < b.at || (a.at == b.at && a.note < b.note); });
  // the same note once at a time; and never more held than a synthesizer has voices: the one held longest lets go
  int m = 0; for (int k = 0; k < out.notes; ++k) { const auto v = out.note[size_t(k)]; if (m && out.note[size_t(m - 1)].at == v.at && out.note[size_t(m - 1)].note == v.note) continue; out.note[size_t(m++)] = v; } out.notes = m;
  for (int k = 0; k < m; ++k) {
    auto &v = out.note[size_t(k)]; int held = 1, oldest = -1; float before = 1e9f; for (int j = 0; j < k; ++j) { auto &o = out.note[size_t(j)]; if (o.at + o.length <= v.at) continue; if (o.note == v.note) { o.length = std::max(.05f, v.at - o.at); continue; } ++held; if (o.at < before) { before = o.at; oldest = j; } }
    if (held > Voices && oldest >= 0) { auto &o = out.note[size_t(oldest)]; o.length = std::max(.05f, v.at - o.at); --k; }
  }
  // what is still held as the cycle ends leaves room for the first of the next
  for (int k = 0; k < m; ++k) { auto &v = out.note[size_t(k)]; const float over = v.at + v.length - float(out.length); if (over > .5f && line.scope != VqLead && line.scope != VqBass) v.length = float(out.length) - v.at + .25f; }
}

// ---- MODULATION
namespace {
struct Targets { std::array<VaultSway, VaultParamsMax> sway{}; std::array<uint16_t, VaultSeqLanesMax> list{}; int n = 0; };
uint32_t numbered(uint16_t p) { return p == VaultSeqTouch ? 255 : p; }   // (what chance knows a target by: TOUCH as it always was)
const Targets &targetsOf(int machine) {
  static const std::array<Targets, VaultMachinesMost> all = [] { std::array<Targets, VaultMachinesMost> a; for (int m = 0; m < vaultMachines(); ++m) { auto &t = a[size_t(m)]; const auto &k = vaultMachine(m); for (int p = 0; p < k.params; ++p) { const auto &q = k.param[p]; VaultSway s = k.sway ? k.sway(p) : VaultSway{q.roam * (q.steps ? .25f : 1.f), q.steps ? 1.f : .2f, 0}; if (q.roam <= 0) s.weight = 0; t.sway[size_t(p)] = s; if (s.weight > 0 && t.n < VaultSeqLanesMax - 1) t.list[size_t(t.n++)] = uint16_t(p); } t.list[size_t(t.n++)] = VaultSeqTouch; } return a; }();
  static const Targets none; return machine >= 0 && machine < vaultMachines() ? all[size_t(machine)] : none;
}
}
int vaultSeqTargets(int machine) { return targetsOf(machine).n; }
int64_t vaultSeqModEpoch(const VaultSeq &q, double step) { return cycleEpoch(int64_t(std::max(0., step) / std::max<int>(1, q.length)), vaultSeqEvery(q.modEvery)); }
int vaultSeqLanes(const VaultSeq &q, int machine, int64_t epoch, std::array<VaultSeqLane, VaultSeqLanesMax> &lane, const float *panel) {
  // a machine with a list of its own for the patch: up to `reach`, only that; past it, by the performer's hand, the others after it,
  // what the patch does not hear last of all
  const auto &all = targetsOf(machine); Targets own; const auto &chosen = vaultMachine(machine); std::array<float, VaultSeqLanesMax> rank{}; const bool beyond = q.targets > chosen.reach;
  if (chosen.modulate) for (int i = 0; i < all.n; ++i) {
    const uint16_t p = all.list[size_t(i)]; const bool touch = p == VaultSeqTouch; VaultSway s = chosen.modulate(panel, p); const bool first = s.weight > 0; if (!first && !beyond) continue;
    if (!first && !touch) s = all.sway[p]; if (!touch) own.sway[p] = s; rank[size_t(own.n)] = first ? 2.f : touch || !chosen.idle || !chosen.idle(panel, p) ? 1.f : 0.f; own.list[size_t(own.n++)] = p;
  }
  const auto &t = chosen.modulate ? own : all; const int n = std::min<int>(q.targets, t.n); if (!n || !q.depth) return 0; const auto &k = vaultMachine(machine); const float vary = float(q.modVary) * .01f; const uint32_t e = uint32_t(epoch); struct Pick { float key; uint16_t p; }; std::array<Pick, VaultSeqLanesMax> pick;
  for (int i = 0; i < t.n; ++i) { const uint16_t p = t.list[size_t(i)]; const float w = p == VaultSeqTouch ? 2.2f : t.sway[p].weight; const bool other = e && chance(q.modSeed, 200, numbered(p), e) < vary * .25f; const float u = std::max(1e-6f, chance(q.modSeed, 201, numbered(p), other ? e : 0)); pick[size_t(i)] = {std::log(u) / w + 1e4f * rank[size_t(i)], p}; }   // (weighted, without putting back: the first few stay the first few as TARGETS grows)
  std::sort(pick.begin(), pick.begin() + t.n, [](const Pick &a, const Pick &b) { return a.key > b.key || (a.key == b.key && a.p < b.p); });
  const int sources = std::clamp(int(std::lround(1 + std::log2(double(n)) / 1.4)), 1, 6); const double per = vaultSeqStepsPerBeat(q.clock); const double paces[VaultSeqPaces] = {1, std::max(1., per / 2), std::max(1., per), std::max(1., per * 2), std::max(1., per * 4)}; const float amount = float(q.depth) * .01f;
  for (int i = 0; i < n; ++i) {
    VaultSeqLane &l = lane[size_t(i)]; l = {}; l.param = pick[size_t(i)].p; const bool touch = l.param == VaultSeqTouch; const int src = i < sources ? i : among(sources, q.modSeed, 202, numbered(l.param)); const uint32_t s = uint32_t(src); const bool anew = e && chance(q.modSeed, 203, s, e) < vary;
    l.seed = bits(q.modSeed, 204, s, anew ? e : 0); l.shape = q.motion == VoMixed ? uint8_t(among(VoMixed, q.modSeed, 205, s)) : q.motion; static const double by[] = {1, 1, 2, .5, 1, 2}; l.grid = uint16_t(std::clamp(std::lround(paces[std::min<int>(q.pace, VaultSeqPaces - 1)] * by[among(6, q.modSeed, 206, s)]), 1l, 64l)); static const uint8_t slots[] = {8, 4, 16, 6, 8, 5, 7, 12}; l.slots = slots[among(8, q.modSeed, 207, s)]; l.smooth = q.motion == VoGlides || l.shape == VoGlides ? std::max(.6f, float(q.smooth) * .01f) : float(q.smooth) * .01f; l.phase = i < sources ? 0.f : float(among(4, q.modSeed, 208, numbered(l.param))) * .25f;
    const VaultSway sway = touch ? VaultSway{1, .5f, 0} : t.sway[l.param]; const float share = i < 2 ? 1.f : 1.f / (1.f + .04f * float(n - 2)), way = chance(q.modSeed, 209, numbered(l.param)) < .65f ? 1.f : -1.f; l.depth = sway.depth * amount * 2 * share * (touch ? 1.f : way) * (.65f + .35f * chance(q.modSeed, 210, numbered(l.param)));
    if (!touch && k.param[l.param].steps) { const int places = k.param[l.param].steps; l.steps = uint8_t(places); int at = among(places, q.modSeed, 211, numbered(l.param), anew ? e : 0); for (int tries = 0; sway.places && !(sway.places >> at & 1) && tries < 32; ++tries) at = (at + 1) % places; l.place = uint8_t(at); l.shape = VoBlocks; l.grid = uint16_t(std::max<int>(l.grid, int(std::lround(per * 2)))); l.depth = .12f + .3f * amount * share; }   // (a switch turns on the half bar at the soonest; depth: how much of the time)
  }
  return n;
}
float vaultSeqAt(const VaultSeqLane &l, double step) {
  const double t = step / double(std::max<int>(1, l.grid)) + double(l.phase); const int64_t i = int64_t(std::floor(t)); const float f = float(t - double(i)); const uint32_t a = uint32_t(i % l.slots), b = uint32_t((i + 1) % l.slots); auto v = [&](uint32_t k) { return chance(l.seed, 1, k) * 2 - 1; };
  switch (l.shape) {
    case VoWaves: { const float turns = float(1 + among(3, l.seed, 2)) / float(l.slots), x = float(std::fmod(t * double(turns), 1.)), s = std::sin(6.2831853f * x); return .8f * s + .2f * std::sin(6.2831853f * (x * 2 + .21f)); }
    case VoRamps: { const float len = float(2 + 2 * among(3, l.seed, 2)), x = float(std::fmod(t, double(len))) / len, back = std::min(.5f, .02f + l.smooth * .3f); const float up = x < 1 - back ? x / (1 - back) : (1 - x) / back; return (chance(l.seed, 3) < .5f ? up : 1 - up) * 2 - 1; }
    case VoPulses: { float e = -1; for (int back = 0; back < 3; ++back) { const uint32_t k = uint32_t(((i - back) % l.slots + l.slots) % l.slots); if (k == l.seed % l.slots || chance(l.seed, 4, k) < .4f) { const float age = f + float(back), rise = l.smooth * .3f, x = age < rise ? age / rise : std::exp(-(age - rise) * (3.6f - 2.2f * l.smooth)); e = -1 + 2 * x * (.55f + .45f * chance(l.seed, 5, k)); break; } } return e; }
    case VoBlocks: { if (l.steps) return chance(l.seed, 6, a) < l.depth ? 1.f : -1.f; const float x = chance(l.seed, 6, a) < .5f ? -1.f : 1.f, y = chance(l.seed, 6, uint32_t((i - 1 + l.slots) % l.slots)) < .5f ? -1.f : 1.f, g = l.smooth * .25f; return g > .001f && f < g ? y + (x - y) * f / g : x; }
    default: { const float w = l.smooth, x = v(a), y = v(b); if (w <= .01f || f < 1 - w) return x; float g = (f - (1 - w)) / w; g = g * g * (3 - 2 * g); return x + (y - x) * g; }   // STEPS and GLIDES: one value, then the way to the next, as long as SMOOTH says
  }
}
float vaultSeqMoved(const VaultSeqLane &l, float panel, double step) {
  const float x = vaultSeqAt(l, step); if (l.steps) return x > 0 ? (float(l.place) + .5f) / float(l.steps) : panel; if (l.param == VaultSeqTouch) return std::clamp(std::fabs(l.depth) * (x + 1), 0.f, 1.f);
  if (l.shape == VoPulses) { const float far = l.depth * (x + 1), to = panel + (panel + 2 * l.depth > 1.05f || panel + 2 * l.depth < -.05f ? -far : far); return std::clamp(to, 0.f, 1.f); }   // (a pulse rests where the panel stands)
  const float d = std::min(.5f, std::fabs(l.depth)), mid = std::clamp(panel, d, 1 - d); return std::clamp(mid + l.depth * x, 0.f, 1.f);   // (around the panel; at either end of its travel, away from it)
}
} // namespace amalthea
