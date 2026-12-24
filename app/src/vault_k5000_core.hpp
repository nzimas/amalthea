#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// Kawai's K5000 (1996), additive. Two halves (docs/K5000.md says what is known of each):
//   Machine: the memory and chip addresses Kawai's own voice program works on. That program (vault_k5000_program.cpp) is theirs, translated.
//   Chips:   the two sound chips it writes to, modelled from what is documented and what could be measured. K018 makes a cycle of 64
//            harmonics for every voice, K015 plays it: pitch, two filter sections, level, pan.
// Runs at the instrument's 44.1 kHz. No effects, no arpeggiator.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <memory>
#include <vector>
namespace k5000 {
constexpr int Voices = 32, Harmonics = 64, Sources = 6, Tick = 112, Quarter = Tick / 4;   // (its program goes round its voices about every 2.5 ms)
struct Chips;
struct Machine {
  uint32_t r[16]{}, rp = 0, mdl = 0, mdh = 0; std::vector<uint8_t> memory = std::vector<uint8_t>(0x80000); uint8_t *ram = memory.data(); const uint8_t *rom = nullptr;
  uint8_t k18[0x4000]{}, zero = 0; uint8_t t1[2][4]{}, vr[2][256]{}; uint32_t busy[2]{}; int owed[2]{}; Chips *chips = nullptr;   // k18: its first 16 KB, all the voices use
  uint8_t r8(uint32_t a) const {
    if (a - 0x300000 < 0x80000) return ram[a - 0x300000]; if (a - 0x100000 < 0x100000) return rom[a - 0x100000]; if (a - 0x800000 < sizeof k18) return k18[a - 0x800000];
    if (a - 0x900fc < 4) return uint8_t(busy[0] >> ((a - 0x900fc) * 8)); if (a - 0xb00fc < 4) return uint8_t(busy[1] >> ((a - 0xb00fc) * 8)); return 0;
  }
  uint32_t r16(uint32_t a) const { a &= ~1u; if (a - 0x300000 < 0x80000) return uint32_t(ram[a - 0x300000]) << 8 | ram[a - 0x2fffff]; return uint32_t(r8(a)) << 8 | r8(a + 1); }
  uint32_t r32(uint32_t a) const { a &= ~3u; return r16(a) << 16 | r16(a + 2); }
  void w8(uint32_t a, uint32_t v);
  void w16(uint32_t a, uint32_t v) { a &= ~1u; if (a - 0x300000 < 0x80000) { ram[a - 0x300000] = uint8_t(v >> 8); ram[a - 0x2fffff] = uint8_t(v); return; } w8(a, v >> 8 & 255); w8(a + 1, v & 255); }
  void w32(uint32_t a, uint32_t v) { a &= ~3u; w16(a, v >> 16); w16(a + 2, v & 65535); }
  static void div(Machine &m) { const int32_t d = int32_t(m.r[5]), n = int32_t(m.r[4]); if (!d) { m.r[4] = 0; return; } const int64_t q = int64_t(n) / d; m.mdl = uint32_t(q); m.mdh = uint32_t(int64_t(n) % d); m.r[4] = m.mdl; }
  static void rem(Machine &m) { div(m); m.r[4] = m.mdh; }
  void interrupts();         // the chips are done with what they were told: the program's own answer to that, which may send the next voice waiting to be ended
  void lost(uint32_t) {} void indirect(uint32_t) {}
  uint32_t call(void (*f)(Machine &), uint32_t a = 0, uint32_t b = 0, uint32_t c = 0) { r[15] = 0x37fe00; r[14] = 0x37ff00; r[4] = a; r[5] = b; r[6] = c; r[7] = 0; f(*this); return r[4]; }
};
// the program's ways in
void service(Machine &);           // a round for one group of four voices
void prepare(Machine &);           // (part, source, patch): a source's settings were written
void prepareAdditive(Machine &);
void key(Machine &);               // (part, note, velocity; velocity 0: up)
void patchChanged(Machine &);
void delayed(Machine &);           // begins what KEY ON DELAY kept waiting
void stragglers(Machine &);        // frees voices that have had their time
void answered(Machine &);          // (chip): its interrupt, when it has done what it was told; sends the next voice waiting to be ended

// What the recordings, the manual and the program's own tables do not settle is here, by itself, each with where it comes from.
struct Laws {
  double cutoff = 87.3;                               // Hz at register 0, 36 steps an octave. FITTED: 75 .. 88 in three notes, 88 in a fourth sound
  std::array<double, 4> q{.71, 2.5, 4.4, 9};          // a section's four resonances. The second is measured (2.5), the last fitted (5 .. 17), the others between
  std::array<double, 4> level{0, -6, -12, -24};       // dB, a section's four levels: 6 a step out of 58 recordings' loudness (-9 .. -3.5); 24 so that no two of its eight settings are the same
  double formant = 120;                               // semitones the formant filter goes at level 63, depth 63: its table's format (30720 / 256) says so, and four of five recordings that show it
  // the LFO is the chip's own: the program only tells it wave, speed, delay, fade and depths
  double lfo = 44100. / (1 << 23);                    // Hz a unit of its speed, (16 + low four bits) << high three: 13 recordings lie on it (2.1 .. 6.3 Hz); the manual says 0.1 .. 18
  double vibrato = 1.27;                              // cents each way a unit of its register: MEASURED in 9 recordings (1.1 .. 1.5)
  double growl = 2, tremolo = 1;                      // register steps each way a unit: INFERRED, the steps of cutoff and level themselves
  double wait = 2. / 127;                             // seconds a unit of delay: the manual's 2 s at 127. The fade by the same count: INFERRED
};
struct Live {   // where a source's controls stand: a note that sounds goes with them from where they stood when it began (ours: the instrument reads most of them at the key)
  float cut = 0, level = 1, pan = 0, tune = 0, bias = 0, depth = 0;
};
struct Curves {   // all that is looked up
  std::array<float, 128> amp{}; std::array<float, 64> env{}; std::array<float, 257> pan{}; std::array<float, 129> place{}; std::array<float, 256> swing{};
  explicit Curves(const uint8_t *rom);
};
const uint8_t *romImage(); const Curves &curves();

struct Voice {
  int wave = 1, growl = 0, slower = 0; float swing = 0, sweep = 0, held = 0, waits = 0, fades = 0, lived = 0; uint32_t dice = 1;   // its LFO: where it stands, and how far in its turn
  bool on = false, additive = false, modulates = false, ends = false; int key = -1, source = 0, modulator = -1, size = 1024; uint32_t age = 0;
  // the harmonics' envelopes. Stage 0 attack, 1 and 2 decays, 3 release, 4 at rest, 5 from the second decay back to the first at its own rate
  std::array<uint8_t, Harmonics> stage{}; std::array<float, Harmonics> from{}, now{}, was{}; std::array<uint32_t, Harmonics> phase{}; bool gate = false, still = false;
  int fStage = 0; float fNow = 0; bool fGate = false;
  Live born; float pan = 127, panned = 0;
  std::array<float, 1027> a{}, b{}; bool same = false, fresh = true; int cross = 0;   // two cycles of it (one place more before, two after), and how far from the one to the other
  double ph = 0; float step = 0, bend = 0, amp = 0, cut = 0, gl = 0, gr = 0, g = 0, own = 1, ownTo = 1, z[4]{}, outL = 0, outR = 0, loud = 0; uint8_t f1 = 0x20, f2 = 0x20;
};
struct Chips {
  Machine &m; Laws laws; std::array<Voice, Voices> v; int striking = -1, last = -1; uint32_t clock = 0, over = 0; float strikeBend = 0; std::array<int, 128> keyOf{}; std::array<float, 128> bendOf{}; float tailL = 0, tailR = 0; std::array<std::array<float, 4>, Sources> harm{};   // harm: low, high, even, odd, in level steps
  std::array<Live, Sources> live{}; std::array<std::array<float, Harmonics>, Sources> zone{}; std::array<bool, Sources> zoned{};   // ours: a harmonic's own gain on top
  explicit Chips(Machine &x) : m(x) { for (auto &z : zone) z.fill(1); }
  void trigger(int chip, int what);
  void envelopes(int i);          // a Tick of them
  float formant(int i);           // likewise: how far the formant filter stands from its place, in semitones
  bool spectrum(int i, float *amp);   // the harmonics' amplitudes now; false: as they were
  float lfo(int i, int n);        // n frames on: -1 .. 1, faded
  void cycles(uint32_t which);    // new cycles, a bit a voice, each a Tick after its last
  bool render(float *l, float *r, int n);   // n <= Quarter
};
struct Patch { std::vector<uint8_t> body; };           // as a .KA1 file has it
bool sound(const uint8_t *p, size_t n);                // it is one, and whole
struct Synth {
  Machine m; Chips chips{m}; uint32_t samples = 0, turn = 0; int left = 0, waits = 0; bool busy = false; std::array<uint8_t, 82 + 86 * Sources> work{}; std::array<std::array<uint8_t, 806>, Sources> kit{}; int most = Voices; std::array<int, 12> knobs{}; int wheelAt = 0, pressAt = 0;
  Synth(); Synth(const Synth &) = delete;
  void wake();                                          // as just switched on
  void load(const uint8_t *body, size_t n);             // a whole patch
  void apply(uint32_t sources);                         // `work` and `kit` as they stand, a bit for each source that changed
  void note(int n, int velocity, int key, float bend = 0);   // velocity 0: up. The voices it begins are `key`'s
  void wheel(int v); void pressure(int v); void knob(int k, int v);   // its front's knobs, 64 in the middle
  void quarter(); void harmonics(); void tell(void (*f)(Machine &), uint32_t a = 0, uint32_t b = 0, uint32_t c = 0);
  bool render(float *l, float *r, int n);               // added to l, r; any number of frames; false: nothing sounds
};
enum Knob : int { KnCutoff, KnResonance, KnVelocity, KnAttack, KnDecay, KnRelease, KnLow, KnHigh, KnEvenOdd, KnBias, KnDepth, KnSpeed, Knobs };
} // namespace k5000
