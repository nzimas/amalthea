// SPDX-License-Identifier: GPL-3.0-or-later
// The JD-990's machine: its processor (H8/570), its sample player (MB87731A), its filters and amplifiers (MB87424A) and its two effects chips
// (TC6088AF), wired as on its board. Roland's own system 1.05 and its three wave ROMs run on it as they are; both come from the player's card.
// Translated from sound-carcass's emulation of the same parts, which is under the BSD licence in vault_jd990_core.cpp. docs/JD-990.md.
#pragma once
#include <array>
#include <cstdint>
#include <cstring>
#include <memory>
#include <vector>
namespace amalthea::jd990 {
using u8 = uint8_t; using u16 = uint16_t; using u32 = uint32_t; using u64 = uint64_t; using i8 = int8_t; using i16 = int16_t; using i32 = int32_t; using i64 = int64_t;

// ---- the processor, with what it has on its chip
struct Bus { virtual u16 busRead(u32 a, bool word) = 0; virtual void busWrite(u32 a, u16 d, bool word) = 0; virtual void port6(u8) = 0; virtual void ispWrite(int offset, u8 d) = 0; virtual void ispHeld(bool) = 0; protected: ~Bus() = default; };
struct Cpu {
  // plain memory by pages of 4 KB; what is not there goes by the slow way: its own RAM and registers, then the board
  const u8 *rd[256]; u8 *wr[256]; Bus *bus;
  u16 pc, sr; u8 cp, dp, ep, tp, br; u16 r[8]; bool sleeping, noIrq; u8 lines, req; u32 pend[3];
  std::array<u8, 0x100> io; std::array<u8, 0x800> ram;
  u32 wdtPre, adcBusy; u8 adcChannel; struct { u8 rx, shift, seen; bool pending, busy, fresh; u32 timer; } sci; u16 portOut[13]; u16 pwmCount; u8 pwmTemp, pwmPre;
  u64 cycles; u32 states; i32 held, due;   // held: cycles its timers have not been told of; due: how many they may wait
  void reset(); int run(int budget); void irq0(bool); bool rxFree() const { return !sci.pending; } void receive(u8);
  void ispRaise(int n); void ispFlag(int n, bool); u16 ispFlags() const { return u16(io[0x36] << 8 | io[0x37]); } u16 ispEnabled() const { return u16(io[0x38] << 8 | io[0x39]); } u8 ispData(int o) const { return io[size_t(0x40 + (o & 63))]; } void ispPut(int o, u8 d) { io[size_t(0x40 + (o & 63))] = d; }
  // within
  u16 read16(u32 a); u8 read8(u32 a); void write16(u32 a, u16 d); void write8(u32 a, u8 d); u8 ioRead(u32 o); void ioWrite(u32 o, u8 d); void watchdog16(u16 d); void tick(u32 n); u32 horizon(); void settle(); int step(); int exec(); int general(u8 ea, u16 start); void take(int vector, int level); void exception(int vector, u16 ret, int level); int select(int &level) const; void raise(int v) { pend[v >> 5] |= 1u << (v & 31); } void clear(int v) { pend[v >> 5] &= ~(1u << (v & 31)); } void isfUpdate(u16 before); void sendNext(); void ports(int n); int priority(int v) const; void icf(int n, bool); u32 pwmTicks() const; void adcStart();
};

// ---- the sample player: 32 voices over 6 MB of 8-bit differences with an exponent for every sixteen
constexpr int Voices = 24, Channels = 32;
struct Ep {
  struct Voice { std::array<u16, 64> reg; u32 address; u16 phase; i32 predictor; bool backward, running, wrapped; };
  const u8 *wave; std::array<u16, 64> reg; std::array<Voice, Channels> voice; u32 keys, pending; std::array<i32, Channels> out;
  std::array<u32, Channels> bend, born, made; u32 makes;                // ours: a voice's own pitch besides the system's (65536: none), how often it has begun, and when it was given its wave: of a note's tones in their order
  void reset(); u16 peek(int w) const; u16 read(int w); void write(int w, u16 d); void restart(int v, u16 high, u16 low); void run(); i32 play(Voice &, int n);
};
// ---- the filters and amplifiers: 32 channels in pairs, by structure
struct Tvf {
  struct Ramp { i32 value, start, target, elapsed, rate, shift; void go() { if (rate) step(); } void step(); void jump(u16); void set(u16, u16 command); };
  struct Voice { std::array<u16, 64> reg; Ramp cutoff, amplitude; i32 low, band; };
  std::array<u16, 64> reg; std::array<Voice, Channels> voice; i32 result, bus; u32 readback; std::array<i32, Channels> out;
  void reset(); u16 read(int w) const { return w & 1 ? u16(readback >> 16 & 0xff) : u16(readback); } void write(int w, u16 d); void run(const std::array<i32, Channels> &in); void pair(int n, i32 a, i32 b);
};
// ---- an effects chip: a program of 768 words a sample, 512 words within, up to 256 K words without
constexpr int CspWords = 768;
struct Csp;
// The programs Roland's system writes are translated, part by part, in vault_jd990_effects.cpp: a part is a run of words, a kind one form of it that
// the system has been seen to write. Words that match no kind are interpreted, with the same samples.
struct CspKind { const u32 *words; const i16 *coefficients; void (*run)(Csp &); };
struct CspPart { int from, to, kinds; const CspKind *kind; const u32 *free; };       // free: which coefficients are read as they play, a bit for each word
constexpr int CspLead = 10;                                                         // words before a part that its memory transactions reach back to
struct CspParts { int count; const CspPart *part; };
extern const CspParts cspParts[2];
struct Csp {
  std::array<u32, 1024> program; std::array<i16, 1024> coefficient; std::array<i32, 1024> iram; std::vector<i32> eram; i32 wordMask;
  i32 hist[2][3], multiplier[2], tap, tapLatch, eramRead, eramWrite, eramData; u16 gateOpen, gateNegative; i32 fader, faderFactor; u8 parallelAt; u16 at; u32 eramAt;
  std::array<i32, 32> serialIn, serialOut, parallel; u32 config, staged, hostRead, readback; u8 enable; bool loadWritten, scan, jumps, empty; std::array<bool, 1024> live;   // live: a coefficient changed since the last load
  std::array<u32, 1024> address;                                                    // of the memory transaction that begins at each word
  u64 changed; std::array<i8, 64> kind; bool translated = true; int chip = 0;
  void init(int chip, u32 words, int bits); void reset(); u8 read(u32 o) const; void write(u32 o, u8 d); void run();
  void interpret(int from, int to); void leap(); void match(int part); void touched(int word, bool structure); void slot(int pc); int jumpTo;
  i32 factor(int n) const;                                                          // of a word whose coefficient, changed as it plays, may name a register
  bool loading() const { return config & 1; } bool stopped() const { return config & 0x100; }
  u32 where(int start) const { const u32 w = program[size_t(start)] >> 22 & 3; return (w < 2 ? eramAt + address[size_t(start)] : ((u32(tapLatch) & 0xffffc00) >> 10) + (address[size_t(start)] & 1) + (w == 3 ? eramAt : 0)) & u32(eram.size() - 1); }
};

// ---- what the processor's second processor does (its program is inside the chip and is not known: this is after its effects)
struct Isp { bool running; u32 tickPhase, fxmPhase; u8 control, column, resume; bool scanHeld; std::array<u8, 8> scan, keys; u16 senseTicks; bool sensing; std::array<u8, Voices> fxmCount, fxmSide; u8 lfoTick, songTick; };

struct Roms { std::vector<u8> program, wave; };                         // the program in the processor's order; the waves in the player's
std::vector<u8> waveOrder(const std::vector<u8> &dump);                 // as they lie in a chip -> as the player sees them
constexpr int Rate = 44100, RamBytes = 0x10000;

class Board final : public Bus {
public:
  explicit Board(std::shared_ptr<const Roms>);
  Board(const Board &); Board &operator=(const Board &);
  void reset(); void midi(const u8 *, int n); int waiting() const { return int(queue.size() - head); }
  void frame(i32 *left, i32 *right);                                    // one sample: 24 bits, the last six empty
  u32 baud = 31250;                                                     // MIDI as fast as a cable
  Cpu cpu; Ep ep; Tvf tvf; Csp csp[2]; Isp isp; std::array<u8, RamBytes> ram; u64 frames;
private:
  std::shared_ptr<const Roms> roms; std::vector<u8> queue; size_t head = 0; u32 credit = 0, fraction = 0; i32 over = 0; bool ctrl5 = false, line = false;
  void map(); void control(); void ispFrame(); void ispTick(); void fxm(); void deliver(); void lineOf();
  u16 ram16(u32 a) const { return u16(ram[a & 0xffff] << 8 | ram[(a + 1) & 0xffff]); }
  u16 busRead(u32 a, bool word) override; void busWrite(u32 a, u16 d, bool word) override; void port6(u8) override; void ispWrite(int offset, u8 d) override; void ispHeld(bool) override;
};
}
