#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// The Wavestation A/D from the inside (docs/WAVESTATION.md). Its own program runs on an interpreter of its processor and decides all that
// a note does: envelopes, LFOs, the vector, wave sequences, modulation, which effect and with what numbers. Beneath it are the three
// chips it writes to, made again: TG88 (32 voices reading wave memory), DF88 (their filters, levels and buses), MDE (128 steps
// of effects a sample). 31250 samples a second, 320 cycles of the processor each. Program and waves come from the card, never from here.
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
namespace wavestation {
using u8 = uint8_t; using u16 = uint16_t; using u32 = uint32_t; using u64 = uint64_t; using s8 = int8_t; using s16 = int16_t; using s32 = int32_t; using s64 = int64_t;
constexpr int Rate = 31250, CyclesPerSample = 320, Voices = 32, Steps = 128;
constexpr u32 RamSize = 0x20000, RomSize = 0x80000, WaveWords = 0x180000, WaveAt = 0x280000;   // (wave memory: the expansion's three chips)

// What the card has: the program, the waves, and the instrument's memory some moments after its switch with a patch of ours selected.
struct Pack {
  std::vector<u8> rom, ram; std::vector<s16> wave, first; std::vector<u32> start;   // first: the silent directory where the missing chips would be; start: the processor and its ports
};

struct Tone {                       // a voice of the TG88 and of the DF88
  u16 tg[16]{}, df[16]{};
  double at = 0; u32 start = 0, loop = 0, end = 0; float step = 0; bool on = false;
  float bent = 1, louder = 1, open = 0, lift = 0;       // VAULT's own, over what the program asks: pitch, level, cutoff (its steps, + is lower)
  float mix = 0, amp = 0, cut = 0, pole = 1, z[4]{}, air = 0, low = 0; bool moving = true;           // moving: its level, cutoff or mix is on its way
};
struct Effects {                    // the MDE
  struct Op { u16 address = 0, turn = 0; u8 op = 0, add = 0, flags = 0, wave = 0; float gain = 0, sign = 1; };   // (wave: 0 a constant, else what a step of its low frequency oscillator gives)
  enum : u8 { Bent = 1, Hold = 2, Fraction = 4, Away = 8, Computed = 16, Write = 32, Constant = 64 };
  // The same steps without what nothing listens to: what each has to do, and where in memory counted from the sample's own place.
  struct Act { float gain = 0; u16 at = 0, two = 0; u8 op = 0, add = 0; u16 what = 0; const Op *from = nullptr; };
  enum : u16 { DoA = 1, DoS = 2, DoK = 4, DoAway = 8, DoRead = 16, DoWrite = 32, DoFar = 64, DoTurn = 128, DoRight = 256, ByK = 512, DoMore = 4096, NoK = 1024, First = 2048 };
  u8 word[Steps][6]{}, latch[8]{}; std::array<Op, Steps> op{}; std::array<Act, Steps> act; int acts = 0; bool changed = true;
  std::vector<float> memory = std::vector<float>(65536, 0.f); u16 base = 0; float phase[2]{};
  void put(int reg, u8 v) { latch[reg] = v; if (reg == 6 && v < Steps) { for (int i = 0; i < 6; ++i) word[v][i] = latch[i]; changed = true; } }
  void decode();
  void lean();                                          // op to act
  float swing(const Op &, int region);
  void run(const float in[4], float &left, float &right);
};
struct Board;
struct Machine {
  explicit Machine(std::shared_ptr<const Pack>);
  ~Machine();
  void again();                                         // as after its switch
  void midi(const u8 *, int n);
  void cpu(u32 cycles);
  void frame(float &left, float &right);                // one sample: the processor's share, then the chips
  u8 *ram(); Tone *tones(); Effects &effects(); bool stopped() const; int waiting() const;
  u64 cycles() const;
  struct Who { int osc = 0, key = 60; };
  Who who(int tone) const;                              // whose note a voice is, as the program has it
  std::vector<u32> state() const;                       // for the memory it wakes in
  std::unique_ptr<Board> board;
};
} // namespace wavestation
