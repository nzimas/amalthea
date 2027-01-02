#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// LUNA's sound (docs/LUNA.md): a homage to the homage, after Neutral Labs' Luna of 2026, itself after Stanley Lunetta's machines of the seventies.
// Five square oscillators, gates, counters, shift registers and a multiplexer with every input and output on the front, three low-pass
// gate channels, two effects in series. It knows nothing of its host: settings, pads, a note, a clock in; sound and lamps out.
//
//   OSC 1, 2 (scales, CV, sequence, note) ─┐
//   OSC 3, 4, 5 (three ranges) ────────────┤── any output into any input ── NOT x2, XOR x2, AND x2, BIN, RING, SR x2, MUX
//   PAD 1, 2, 3 ───────────────────────────┘                  │
//   MIX (osc 3, 4, 5 with nothing in them) ── TILT ── low-pass gate (LPG: the pads) ── VOL ─┐ x3
//   sum ──┬──────────────────────────────── dry ── MIX ── out
//         └─ 12 bits, 33,333 Hz ── FX A ── FX B ── wet ──┘
//
// LunaFx is whole numbers throughout and was compared with the instrument's firmware (v1.1a), sample by sample, as scripts outside this
// repository: docs/LUNA.md says how, and what is documented, read from the firmware, or inferred.
#include "vault_parts.hpp"
#include <array>
#include <cstdint>
#include <vector>
namespace amalthea {
// Inputs and outputs, as they stand on the front: 34 and 32, the 66 sockets of the instrument.
enum LunaIn : int {
  LiNot1, LiNot2, LiXor1A, LiXor1B, LiXor2A, LiXor2B, LiAnd1A, LiAnd1B, LiAnd2A, LiAnd2B, LiBinClock, LiBinReset, LiRingClock, LiRingReset,
  LiSr1Clock, LiSr1Reset, LiSr1Data, LiSr2Clock, LiSr2Reset, LiSr2Data, LiMuxS0, LiMuxS1, LiMuxD0, LiMuxD1, LiMuxD2, LiMuxD3,
  LiCv1, LiCv2, LiMix1, LiMix2, LiMix3, LiLpg1, LiLpg2, LiLpg3, LunaIns
};
enum LunaOut : int {
  LoOsc1, LoOsc2, LoOsc3, LoOsc4, LoOsc5, LoPad1, LoPad2, LoPad3, LoNot1, LoNot2, LoXor1, LoXor2, LoAnd1, LoAnd2,
  LoBin, LoRing = LoBin + 4, LoSr1 = LoRing + 5, LoSr2 = LoSr1 + 4, LoMux = LoSr2 + 4, LunaOuts
};
static_assert(LunaOuts == 32 && LunaIns == 34);
enum LunaEffect : int { LxNone, LxDrive, LxDelay, LxReverb, LxLadderLow, LxLadderBand, LxLadderHigh, LxLow, LxBand, LxHigh, LxComb, LxCrush, LxChorus, LxPhaser, LunaEffects };
enum LunaScale : int { LsEdo12, LsMajor, LsMinor, LsMajor5, LsMinor5, LsEdo7, LsEdo9, LsEdo15, LsEdo17, LsNone, LunaScales };
enum LunaLpgFrom : int { LgPad, LgDrone, LgSeq1, LgSeq2, LgClock, LgNote, LgNone, LunaLpgFroms };
enum LunaPitchFrom : int { LpKnob, LpSeq, LpNote, LunaPitchFroms };
enum LunaPadFrom : int { LtTouch, LtClock, LtNote, LunaPadFroms };
enum LunaCvTo : int { LcPitch, LcSeq, LcCtl1A, LcCtl2A, LcCtl1B, LcCtl2B, LunaCvTos };
constexpr int LunaSteps = 64, LunaKnob = 4095;   // (a knob as the instrument reads it: twelve bits)

struct LunaSettings {
  std::array<int8_t, LunaIns> from{};              // the output plugged into each input, -1 none
  std::array<int16_t, 5> osc{};                    // 0 .. LunaKnob
  std::array<uint8_t, 3> range{};                  // DIV of OSC 3, 4, 5: low, middle, high
  std::array<uint8_t, 3> trigger{};                // TRIG: 0 stays open while the gate is high, 1 opens on its edge and closes at once
  std::array<float, 3> release{}, tilt{}, volume{}, pan{};   // 0 .. 1 (tilt and pan: .5 the middle)
  std::array<uint8_t, 2> effect{}, wet{};          // wet: 0 .. 10, the effect's own share
  std::array<std::array<int16_t, 2>, 2> ctl{};     // CTL1, CTL2 of each slot, 0 .. LunaKnob
  float mix = 0;                                   // FX MIX: dry to wet
  std::array<uint8_t, 3> lpgFrom{}, padFrom{};
  std::array<uint8_t, 2> pitchFrom{}, cvTo{};
  uint8_t scale = LsEdo12, root = 0;               // root: 0 is A
  std::array<uint8_t, 2> steps{{16, 16}};          // 1 .. 64
  std::array<std::array<int16_t, LunaSteps>, 2> step{};   // a sequence's knob positions (the scale makes them notes)
  bool locked = false;                             // ours: an oscillator in its low range goes by the host's tempo
  LunaSettings() { from.fill(-1); }
};
uint32_t lunaOscMilli(int knob, int scale, int root);            // OSC 1, 2: thousandths of a hertz (a knob past its end: the CV)
uint32_t lunaWideMilli(int knob, int range);                     // OSC 3, 4, 5, as they come out
int lunaLocked(int knob);                                        // which of LunaLocks an oscillator keeps to
constexpr int LunaLocks = 9;
float lunaLockSixteenths(int place);                             // how long a whole turn lasts, in sixteenths
const char *lunaLockName(int place);

// ---- the effects, in whole numbers
namespace luna {
struct Line { std::vector<int16_t> b; int p = 0; explicit Line(int n) : b(size_t(n)) {} int read(int ago) const; void write(int v); void clear(); };   // (a length that is a power of two)
struct Filter {
  int kind = 3, low = 0, high = 0, g = 0, h = 0, res = 0, q = 0, f = 0, r = 0, gain = 0x400, damp = 0, ago = 5;
  int a[4]{}, c[4]{}, y[4]{}, x = 0, s1 = 0, s2 = 0, back = 0, dc = 0;
  void set(int k, int ctl1, int ctl2); int ladder(int in); int run(int in, Line *comb = nullptr); void clear();
};
struct Allpass { Line in{2048}, out{2048}; int ago = 0, gain = 0; int run(int x); void clear() { in.clear(); out.clear(); } };
}
class LunaFx {
 public:
  LunaFx();
  void set(int slot, int effect, int ctl1, int ctl2, int wet);   // between blocks of thirty, as the instrument does (another effect: it starts blank, and hears its controls a block later)
  int run(int adc);                                              // 0 .. 4095 in, 0 .. 2047 out (LunaFxRest: silence)
  void clear();
 private:
  struct Slot {
    int effect = 0, wet = 10;
    luna::Filter filter; luna::Line comb{2048};
    // DELAY
    std::vector<int16_t> tape = std::vector<int16_t>(32768); luna::Filter in, back; int feed = 0, want = 1, now = 1, count = 0, every = 0, readAt = 0, writeAt = 0;
    // RVERB
    luna::Allpass pass[2]; std::vector<luna::Line> tank = std::vector<luna::Line>(10, luna::Line(2048)); int tankBack[10]{}, tankDamp = 0x200, tankFeed = 0x6a4;
    // CHORS
    std::vector<luna::Line> voice = std::vector<luna::Line>(3, luna::Line(8192)); uint32_t turn[3]{}, rate[3]{32, 32, 32}; int depth = 0;
    // PHASR
    luna::Allpass stage[4]; uint32_t sweep = 0, sweepRate = 4; int sweepDepth = 0;
  };
  int drive(int x); int crush(int x); int delay(Slot &, int x); int reverb(Slot &, int x); int chorus(Slot &, int x); int phaser(Slot &, int x);
  void clearSlot(Slot &, int effect);
  std::array<Slot, 2> slot;
  // DRIVE and CRUSH: one state for both slots, as in the instrument
  luna::Filter block; int toned = 0, mangle = 0, hold = 0, held = 0, reduce = 0, tone = 0; float knee = 1.3f;
};
constexpr int LunaFxRest = 819, LunaFxLate = 200, LunaFxBlock = 30;
constexpr double LunaFxRate = 1e6 / 30;

// ---- the whole
class LunaCore {
 public:
  explicit LunaCore(float rate = 44100);
  void set(const LunaSettings &, bool now = false);
  void pad(int k, bool down) { if (k >= 0 && k < 3) touched[size_t(k)] = down; }
  void note(int key, bool down);                                 // for what listens to NOTE
  void beat(double sixteenth, float bpm);                        // where the music is (under 0: stopped), before a block
  void render(float *l, float *r, int n);
  void clear();
  bool quiet() const { return loud < 2e-5f; }
  // the lamps: every output as it stood, how much of the last moment it was high, each channel's gate
  float lamp(int out) const { return glow[size_t(out)]; }
  float gate(int k) const { return env[size_t(k)]; }
  int step(int k) const { return at[size_t(k)]; }
 private:
  struct Glide { float x = 0, to = 0; float next() { return x += (to - x) * .003f; } };
  struct Osc { double left = 0, up = 1e-3, down = 1e-3, nextUp = 1e-3, nextDown = 1e-3; bool high = false; };   // seconds; a new pitch is taken where a turn begins
  bool level(int in) const { const int o = s.from[size_t(in)]; return o >= 0 && (out >> o & 1); }
  uint32_t gates();                                              // one gate's delay: every output from what stood before
  void settle(float ago);                                        // the logic until nothing moves; ago: how long since, in half samples
  void go(double seconds);                                       // time goes on
  void control();
  void advance(int k);
  void retune();
  bool lockedTo(int k) const { return s.locked && k >= 2 && s.range[size_t(k - 2)] == 0; }
  int smooth(int k, int v);
  LunaSettings s;
  float rate; double dt;                                         // (dt: of a half sample)
  LunaFx fx;
  uint32_t out = 0, source = 0; std::array<Osc, 5> osc; std::array<uint32_t, 2> milli{{440000, 440000}};
  uint32_t clocks = 0; int bin = 0, ring = 0, sr1 = 0, sr2 = 0; double restless = -1;
  std::array<bool, 3> touched{}; int key = -1; bool keyDown = false;
  struct Smooth { int mode = 2, value = 0, slot = 0, calm = 0; std::array<int, 8> was{}; };
  std::array<Smooth, 2> knob; std::array<int, 2> cv{}, at{}, seqPulse{}; std::array<bool, 2> cvHigh{}, first{{true, true}};
  int clockPulse = 0; double music = -1; float tempo = 120; long long quarter = -1;
  std::array<uint8_t, 3> mixLast{}; std::array<vault_parts::Edge, 3> edge; std::array<float, 3> ac{}, lowPart{}, env{}, lp1{}, lp2{}, rel{}; std::array<bool, 3> struck{}, gateNow{}, inside{};
  std::array<Glide, 3> gainLow, gainHigh, panL, panR; Glide mix;
  vault_parts::Half half[3]; vault_parts::Edge dac; float held = 0, adcPole = 0, dacPole = 0, dcWet = 0; double adcPhase = 0;
  int inCount = 0; std::array<int16_t, 256> late{}; unsigned lateIn = 0, lateOut = 0;
  int ticks = 0, tickEvery = 44; std::array<float, LunaOuts> glow{}; float loud = 0;
};
} // namespace amalthea
