#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// The Kodamo MASK1's sound (docs/MASK1.md, docs/research/MASK1.md), after its firmware 3.7, at its own rate: 64 frames at a time, 38,010 a second.
// A sine of 512 steps is read at (mask AND phase): which bits of the counter get through decides the wave. Sixteen reads for each frame.
// VAULT's engine over it: vault_mask1_dsp.cpp. tools/mask1_check.cpp holds it against the instrument's own code.
#include <array>
#include <cstdint>
namespace amalthea {
constexpr int M1Block = 64, M1Voices = 12;
constexpr double M1Rate = 16e6 / 16 * 343 / 3 / 64 / 47;   // (its clocks: 38,010.2 Hz, where 38,000 is asked for)
enum M1Filter : int { MfLow, MfHigh, MfBand, MfNotch };
enum M1Loop : int { MoOnce, MoAgain, MoBothWays };
enum M1Velocity : int { MvCutoff, MvFilterEnv, MvVolume, MvMask, MvPitch, MvAttack };
enum M1Wave : int { MwSine, MwSquare, MwUp, MwDown, MwSaws, MwStep, MwHalf, MwRandom, M1Waves };
// What an LFO, the wheel or the touch moves. The instrument's own numbers; the last five are the wheel's and the touch's alone
enum M1Target : int { MtPitch, MtVolume, MtFilter, MtMask, MtPan, MtPitch1, MtVolume1, MtMask1, MtPitch2, MtVolume2, MtMask2, MtNoiseRate, MtNoise, MtEffect, MtDirtKind, MtDirt, MtLfo1, MtRate1, MtLfo2, MtRate2, MtSend, M1Targets };
enum M1Effect : int { MeChorus, MeCrush, MeBits, MeRing };   // FX 1's, sixteen settings each

struct M1Osc { int mask = 31, semis = 0, fine = 0, start = 0, time = 12, loop = MoOnce; };      // mask 0 .. 511; fine in thousandths; start: masks away, walked back at `time`
struct M1Env { int attack = 0, decay = 6, sustain = 15, release = 6, level = 0; bool loop = false; };   // 0 .. 15; level -63 .. 63
struct M1Lfo { int speed = 10, wave = MwSine, depth = 0, target = MtPitch, delay = 0, decay = 0; };
struct M1Patch {
  std::array<M1Osc, 2> osc; std::array<M1Env, 4> env; std::array<M1Lfo, 2> lfo;   // env: oscillator 1, 2, filter, noise
  int filter = MfLow, cutoff = 127, resonance = 0, track = 0, extra = 0;          // 0 .. 127, 31, 20, 15
  int pitchFrom = 0, pitchTime = 12, pitchTo = 0, noiseEvery = 1, noiseTrack = 0, transpose = 0, volume = 20, spread = 0;
  int velocity = MvVolume, velocityBy = 8, keyRate = 0, effect = 0, send = 0, dirt = 32, dirtMix = 0;
  int touch = MtFilter, touchBy = 0, wheel = MtFilter, wheelBy = 0;
};
float mask1Extra(int extra);                       // the extra filter's own cutoff, 2 .. 15, in Hz (0: as the filter)
void mask1Read(M1Patch &, const uint8_t *voice);   // one of its own voices, 64 bytes (the check's)

class Mask1Core {
 public:
  Mask1Core();
  void clear();                                          // silent, and as just switched on
  void patch(const M1Patch &);                           // at any time; what sounds goes on with it
  void on(int voice, int note, float velocity, float cents = 0);   // (cents: a note between two keys)
  void off(int voice);
  void stop(int voice);
  void bend(int voice, float ratio) { voices_[size_t(voice)].bendTo = ratio; }
  void touch(int voice, float x) { voices_[size_t(voice)].touchTo = x; }
  void wheel(float x) { wheelTo = x; }
  bool sounds(int voice) const { return voices_[size_t(voice)].on; }
  bool down(int voice) const { return voices_[size_t(voice)].down; }
  float loud(int voice) const;                           // its envelopes now
  int maskNow(int voice, int osc) const { return int(voices_[size_t(voice)].word[size_t(osc)] >> 4); }
  float envelope(int voice, int n) const { return voices_[size_t(voice)].env[size_t(n)].x; }
  int noteOf(int voice) const { return voices_[size_t(voice)].note; }
  float lfo(int n) const { return lfo_[size_t(n)].shown; }
  void render(float *l, float *r);                       // M1Block frames, 1.0 the converter's most
  // for the check: what chance and the order of the voices decide, fixed
  void exact(uint32_t phase2) { drifts = false; secondPhase = phase2; }
  void spreadOf(int voice, int pan) { panOf[size_t(voice)] = int16_t(pan); }
 private:
  struct Env { int stage = 0; float x = 0, base = 0, level = 0, attack = 1, decay = 1, sustain = 1, release = 1, high = 1; };
  struct Voice {
    bool on = false, down = false; int note = 60; float velocity = 1, cents = 0; uint32_t age = 0;
    std::array<Env, 4> env; std::array<float, 2> pos{}, goal{}, from{}, freq{}, glide{}; std::array<bool, 2> back{}; std::array<uint32_t, 2> phase{}, step{}, word{};
    float gainTo = 0, gain = 0, cutTo = 0, cut = 0, envTo = 1, envBy = 1, pitchBy = 1, pitch = 1, pitchGoal = 1, pitchRate = 1, drift = 1, driftOf = 1, bendTo = 1, bend = 1, touchTo = 0, touch = 0;
    float lo = 0, band = 0, lo2 = 0, band2 = 0, noise = 0, left = 0, right = 0; int count = 0, pan = 64, panTo = 64;
  };
  struct Lfo { uint32_t phase = 0, step = 0; int count = 0; float fade = 0, depth = 0, mul = 1, add = 0, shown = 0; int8_t was = 0; };
  struct Line { std::array<float, 512> x{}; };
  void tune(Voice &, int index); void shape(Voice &); void begin(Voice &, bool fresh); void move(Voice &, int target, float mul, float square, bool hand); void turn(int n); void voice(Voice &, int index); void effect(int index); void dirt(int index);
  float sine(uint32_t i) const { return float(wave_[i & 8191]); }
  M1Patch p; std::array<Voice, M1Voices> voices_; std::array<Lfo, 2> lfo_; std::array<int16_t, M1Voices> panOf{};
  std::array<int8_t, 8192> wave_{}; std::array<float, 512> mean_{};
  std::array<float, 2 * M1Block> dry{}, sent{}, wet{};
  float cutBase = 1, comp = .0625f, q = 1, tracking = 0, wheelTo = 0, wheel_ = 0, sendNow = 0, dryNow = 1, dirtNow = 0, cleanNow = 1, side = 1; int effectNow = 0, dirtKind = 32; uint32_t ages = 0, blocks = 0, rnd = 0x1234567; bool drifts = true, fresh = true, played = false; uint32_t secondPhase = 0;
  // the effects' memory, and the last stage's
  std::array<Line, 2> line; int at = 0, effectWas = -1; uint32_t chorusL = 0, chorusR = 0, bitPhase = 0; float chorusDeep = 0, chorusLong = 0; std::array<float, 2> back{}, crush{}, crushV{}, held{}, held2{}, hard{}, hardV{}, low{}, lowV{}, last{}; std::array<int, 2> wait{};
};
} // namespace amalthea
