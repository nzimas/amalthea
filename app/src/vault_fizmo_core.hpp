#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// The mainboard of Ensoniq's Fizmo (docs/FIZMO.md): the MC68340 that runs its own operating system 1.10, the OTTO48 that reads the
// waves, filters and mixes 48 voices, and the ESP2 with its effects. Nothing here knows VAULT.
// After Gizmo, https://github.com/zerosize-audio/gizmo, commit 80c2bea, Copyright (c) 2026 Zerosize Audio, MIT licence (its text: docs/FIZMO.md),
// ported from Rust and made fit for a small processor. ~/tools/fizmo_re holds the proof that both give the same samples.
#include <array>
#include <cstdint>
#include <memory>
#include <vector>
namespace amalthea::fizmo {
using u8 = uint8_t; using u16 = uint16_t; using u32 = uint32_t; using u64 = uint64_t; using i16 = int16_t; using i32 = int32_t; using i64 = int64_t;
constexpr int Voices = 48, Rate = 44100;
constexpr u32 FlashSize = 0x100000, RamSize = 0x40000, WaveWords = 1u << 21, CpuHz = 16000000;

// ---- the wave chip
struct Otto {
  enum : u16 { Stop = 3, Stop0 = 1, Lei = 4, Lpe = 8, Ble = 0x10, Loop = Lpe | Ble, Irqe = 0x20, Dir = 0x40, Irq = 0x80, Lp3 = 0x100, Lp4 = 0x200, Res = 0x400 };
  static constexpr u32 Start = 1u << 19; static constexpr int Frac = 15, Nibble = Frac - 4, RampFrac = 11; static constexpr u64 AccMask = (u64(1) << (32 + Frac)) - 1;
  enum { Lvol, Rvol, K1, K2 };
  struct Voice { u16 cr = Stop; u8 bus = 0; u32 fc = 0; u16 rawRamp[4] = {}; u32 resReg = 0; u64 start = 0, end = 0, acc = 0, step = 0; };
  // what goes on in every sample, one array for each quantity, so that four voices go through at once
  struct Lanes {
    alignas(16) i32 level[4][Voices] = {}, ramp[4][Voices] = {}, count[Voices] = {};
    alignas(16) float o[6][Voices] = {}, near[Voices] = {}, far[Voices] = {}, frac[Voices] = {}, left[Voices] = {}, right[Voices] = {}, damp[Voices] = {}, resGain[Voices] = {};
    alignas(16) u32 run[Voices] = {}, resonant[Voices] = {}, lp3[Voices] = {}, lp4[Voices] = {};
  };
  std::array<Voice, Voices> v; Lanes a; u32 page = 0; u8 irqv = 0x80; u32 active = Voices, mode = 0; const i16 *rom = nullptr;
  alignas(16) float louder[Voices];                       // ours: a voice taken away fades (1: as the program has it)
  float bent[Voices];                                     // ours: a note's own bend, a factor on how fast it reads (1: as the program has it)
  bool dead[Voices] = {};                                 // ours: ended before its time; the program begins it anew as any other
  Otto() { for (int i = 0; i < Voices; ++i) louder[i] = bent[i] = 1; }
  void end(int i) { dead[i] = true; a.run[i] = 0; }
  void bend(int i, float by);
  bool irq() const { return !(irqv & 0x80); }
  u32 read(u32 off); void write(u32 off, u32 w); void raise(); void sample(float (*out)[2]);   // 16 stereo busses
  u64 quiet() const;                                      // samples until a voice may interrupt
  bool sounds(int i) const;                               // it runs, at a volume that is not zero
};

// ---- the effects chip
struct Esp;
using EspProgram = void (*)(Esp &);                       // one sample of a program, translated (vault_fizmo_effects.cpp)
EspProgram espTranslated(const u8 (*code)[12]);           // null: a program that is not one of the operating system's
struct Esp {
  enum : u16 { HostFace = 0x1c8, Minus1 = 0x1cb, One = 0x1cc, Half = 0x1cd, HostCntl = 0x1ce, HostGpr = 0x1cf, MacpLs = 0x1d0, Macl = 0x1d1, MacpHc = 0x1d2, Mach = 0x1d3, Macrl = 0x1d4, AluShift = 0x1d5, ReptCnt = 0x1d6, ReptEnd = 0x1d7, ReptSt = 0x1d8, Stack3 = 0x1d9, Stack0 = 0x1dc, Pc = 0x1dd, Cmr = 0x1de, Ccr = 0x1df, Dol0 = 0x1ef, Dil0 = 0x1ff,
    IndirG = 0x3c4, IndirF = 0x3c5, IndirE = 0x3c6, IndirD = 0x3c7, Base0 = 0x3df, Ser0L = 0x3ef, IndirDec = 0x3f0, Ref = 0x3f1, SerConf = 0x3f2, HardConf = 0x3f3, IndirInc = 0x3f8, Indirect = 0x3f9, IndirC = 0x3fa, IndirB = 0x3fb, IndirA = 0x3fc, Zero = 0x3ff, Trash = 1024 };
  enum : u16 { Fz = 1, Flt = 2, Fv = 4, Fc = 8, Fn = 0x10, Fna = 0x20, Fnb = 0x40, Fioz = 0x100, Fnot = 0x200 };
  enum : u8 { EspHaltEn = 1, EspHalt = 2, HostHalt = 4, Ioz = 8, IozEn = 0x10, Bioz = 0x20 };
  static constexpr int Lines = 300, LinesASample = 192;
  struct Line { u16 a, b, c, d, e, f, g; u8 alu, mac; int8_t shift; u8 agen; u16 base, latch, flags; };
  i32 regs[1040] = {}; Line code[1024]; u8 raw[Lines][12] = {}; std::array<i32, 0x10000> dram{}; i32 mix[32] = {};
  i64 mac = 0, macp = 0; u16 ccr = 0, cmr = 0, pc = 0, npc = 1, aluDst = Trash; i32 aluVal = 0; u16 rdDst = Trash; i32 rdVal = 0; u8 biozDelay = 0, haltDelay = 0, cntl = HostHalt;
  u8 instBuf[12] = {}; u16 instAddr = 0, gprAddr = 0; int8_t gprPend = -1; i32 serIn[8][2] = {}, serOut[8][2] = {};
  int settled = 0; EspProgram whole = nullptr;            // the program running, when it is one of the translated
  Esp(); u8 hostRead(u32 a); void hostWrite(u32 a, u8 v); void sample();
  bool halted() const { return (cntl & HostHalt) || ((cntl & (EspHalt | EspHaltEn)) == (EspHalt | EspHaltEn) && !haltDelay); }
  bool suspended() const { return (cntl & Bioz) && !biozDelay; }
  void serviceHost(); i32 readSpecial(u16 a, u16 ptr, bool step); u16 deref(u16 a, u16 ptr, bool step); void writeReg(u16 a, i32 v); void flush(); bool checkSuspend(); void line(const Line &); u16 alu(const Line &, u16 next, u16 after, bool skip); void macOp(const Line &, i32 d, i32 e, i64 seed); void interpret();
  bool skip() const { return ((((cntl & Ioz) ? ccr | Fioz : ccr) & cmr & 0x1ff) != 0) != ((cmr & Fnot) != 0); }
};

// ---- the processor
struct Cpu { u32 d[8] = {}, a[8] = {}, pc = 0; u16 sr = 0x2700; u32 otherSp = 0, vbr = 0, sfc = 0, dfc = 0; bool stopped = false; u64 cycles = 0, illegal = 0; u8 irqLevel = 0, irqVector = 0; u32 opPc = 0; bool recheck = true; };
struct Timer { u16 ir = 0, cr = 0, preload = 0, reg610 = 0; bool timeout = false; u64 deadline = 0; };
struct Channel { u8 mr1 = 0, mr2 = 0, csr = 0; bool rxOn = false, txOn = false; u8 fifo[3] = {}; int in = 0; std::array<u8, 4096> wire{}; u32 head = 0, tail = 0; u64 rxAt = 0, txUntil = 0; u8 sent[64] = {}; int out = 0; };
struct Duart { u8 mcr = 0, ilr = 0, ivr = 0, acr = 0, ier = 0, op = 0; Channel ch[2]; };   // channel 0: the panel, 1: MIDI
struct Panel { u8 digits[4] = {}, punctuation = 0, leds[32] = {}; u16 knobs[26]; u8 pending = 0; Panel() { for (auto &k : knobs) k = 512; knobs[24] = knobs[25] = 0; } };

struct Rom { std::vector<u8> flash; std::vector<i16> wave; };   // the operating system as an image of 1 MB, and 2 M words of waves
bool fizmoImage(const std::vector<u8> &midi, std::vector<u8> &flash);   // Ensoniq's update, a MIDI file, unpacked and every sum checked; our own code stands in for its boot sector

// ---- all of it
struct Machine {
  std::shared_ptr<const Rom> rom; Cpu cpu; std::array<u8, RamSize> ram{}; Otto otto; Esp esp; Duart duart; Timer timer; Panel panel; u16 dma[16] = {}; u8 sim[0x80] = {};
  u32 record[Voices] = {}, born[Voices] = {};             // where the program keeps what it knows of a voice, and how many it has begun
  u8 key(int voice) const { return record[voice] ? ram[record[voice]] : u8(0xff); }   // the key it plays
  u8 sound(int voice) const { return record[voice] ? ram[record[voice] - 0x1d] : u8(0); } u8 oscillator(int voice) const { return record[voice] ? ram[record[voice] - 0x1b] : u8(0); }   // whose voice it is: 0 .. 3, 0 or 1
  std::array<float, 128> tuned, lifted; bool stiff[8] = {};   // ours: a key's own tuning and its bend, factors, and the oscillators no bend is for
  float factor(int voice) const { const u8 k = key(voice) & 127; return tuned[k] * (stiff[(sound(voice) & 3) * 2 + (oscillator(voice) & 1)] ? 1.f : lifted[k]); }
  u64 now = 0, nextEvent = 0, phase = 0; u8 irqLevel = 0, irqVector = 0; bool wake = true; int due = 0, horizon = 1, done = 0; float (*block)[2] = nullptr; float busses[16][2] = {};
  explicit Machine(std::shared_ptr<const Rom>);
  bool boot();                                            // until it shows a preset; as the first sound of the first preset stands
  void render(float (*audio)[2], int n);                  // in: its audio input (or silence), out: its main output
  void run(int n);                                        // n samples nobody hears
  void midi(const u8 *b, int n); void turn(int knob, int position); void press(int button, bool down);
  int waiting() const { return int(duart.ch[1].head - duart.ch[1].tail) + int(duart.ch[0].head - duart.ch[0].tail); }
  bool takesEffects() const;
  // memory as the processor sees it
  u8 r8(u32 a); u16 r16(u32 a); u32 r32(u32 a); void w8(u32 a, u8 v); void w16(u32 a, u16 v); void w32(u32 a, u32 v); u16 fetch(u32 a);
  void catchUp(); void sync(); void period(); void events(); void updateIrq(); void step(); void until(u64 cycle); void panelTraffic(); void feed(int ch, const u8 *b, int n);
  u8 ioR8(u32 a); void ioW8(u32 a, u8 v); void ioW16(u32 a, u16 v); u16 timerRead(u32 off) const; void timerWrite(u32 off, u16 v); u8 isr() const; u8 duartRead(u32 off); void duartWrite(u32 off, u8 v); void take(Channel &);
};
} // namespace amalthea::fizmo
