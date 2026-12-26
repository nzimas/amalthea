#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// FIREFLIES' sound, and nothing of its rhythm (docs/FIREFLIES.md).
//
// The boundary: a KIND of particle is a PulseVoice. The host gives each pulse one, tells it how it is to sound (`shape`), when
// it is struck and how (`strike`), and asks it for its sound (`render`). A new kind is a class and a line in the table of
// fireflies_sound.cpp; nothing else in FIREFLIES changes. What a kind must keep to:
//   - a strike's pitch is fixed: it never moves while it sounds. Another pitch comes in on its own strike, the old one fading;
//   - nothing repeats at 12 to 40 a second, and nothing drops out;
//   - no allocation and no waiting in strike or render.
#include "fireflies_stages.hpp"
#include <cstdint>
#include <memory>
#include <vector>
namespace amalthea {
constexpr int PulseBlock = 32;
constexpr float PulseRate = 44100.f;
struct PulseShape { int voice = 0; uint32_t seed = 1; float tone = 0, colour = 0, bloom = .8f; };
struct PulseHit {
  int at = 0;                       // the frame of the next block it falls on
  float hz = 110, second = 0;       // its pitch; another beside it when the group agrees (0: none)
  float open = .35f;                // tick 0 .. 1 steady tone
  float agree = 0;                  // 0 alone .. 1 in step with those it hears
  float strength = 1;
  int move = -1;                    // which of its places the voice's formants take (-1: its own choice)
};
class PulseVoice {
 public:
  virtual ~PulseVoice() = default;
  virtual void shape(const PulseShape &) = 0;       // every block it changes; heard at once where it can be, else from the next strike
  virtual void strike(const PulseHit &) = 0;
  virtual void rest() = 0;                          // STOP: what sounds rings out
  virtual void quiet() = 0;                         // all of it gone at once
  virtual int moves() const { return -1; }          // the choice its next strike will make
  virtual bool render(float *l, float *r) = 0;      // PulseBlock frames, written over; false: silent
};
int pulseKinds();
const char *pulseKindName(int);
std::unique_ptr<PulseVoice> pulseVoice(int kind);   // (not on the audio thread)

// ---- TRAINS, the first kind: pulsar synthesis. A train emits a particle for every formant at every period of its pitch.
enum PulseWindow : uint8_t { PwBell, PwPluck, PwDome, PwRise, PwTwin, PulseWindows };
enum PulseWave : uint8_t { PvSine, PvSoft, PvHollow, PvRough, PulseWaves };
struct PulseForm { bool fixed = false; float x = 0, amp = 0, cycles = 1; uint8_t window = PwBell, wave = PvSine; float spread = 0; };   // x: of the pitch, or in Hz when fixed
struct PulseTimbre {
  const char *name = ""; int low = 36, high = 84;   // the registers it is good in
  float length = .6f, attack = .002f, wide = .5f;
  PulseForm form[4]{}; float set[4]{1, 1, 1, 1};     // what a strike may move its fixed formants by
  PulseStages stages{};                              // what its sound goes through (fireflies_stages.hpp); none for the first 47
};
int pulseTimbres();
const PulseTimbre &pulseTimbre(int);
int pulseTimbreOf(const char *name);                // -1: none
float pulseTimbreMake(int);                         // and those with stages, after them
float pulseTimbreGain(int);                         // so that they come out about as loud (tools/fireflies_loudness.py)
} // namespace amalthea
