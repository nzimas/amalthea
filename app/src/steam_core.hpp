#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// STEAMPIPE's sound (docs/STEAMPIPE.md): a voice, its five slow oscillators, and the laws of its controls. Nothing of VAULT's here, so that it can
// be measured by itself beside what it was modeled after.
#include <array>
#include <cstdint>
#include <vector>
namespace amalthea {
constexpr int SteamLfos = 5, SteamSources = 4;
// What one voice is made of, each 0 .. 1 as its knob stands. An LFO may take any of them but the last two.
enum SteamControl : int {
  ScAttack, ScDecay, ScSustain, ScRelease, ScScaling, ScVelocity, ScLegato, ScNoise,
  ScCutoff, ScResonance, ScKeys, ScEnvelope, ScGain, ScGainBy, ScOnePole,
  ScPush, ScRing, ScDamp, ScSoft, ScSymmetry, ScAfter,
  ScTune, ScFine, ScPitchBy, ScOvertones, ScPoint, ScSplit, ScTurned,
  ScHigh, ScHighBy, ScLow, ScLowBy,
  ScHighTuned, ScLowTuned, SteamControls
};
constexpr int SteamDests = ScHighTuned;
// the laws
float steamSeconds(float v);            // ATTACK, DECAY, RELEASE: 1 ms to 100 s
float steamRing(float v);               // the pipe's DECAY and RELEASE at middle C: 1 ms to 100 s
float steamGain(float v);               // 0 to 8
float steamLfoHz(float v);              // 0 to 50
int steamLfoBeats(float v);             // with the music: 0 .. 6, a cycle in eight beats to eight in one
float steamLfoShape(float shape, float phase, float held);   // shape 0 .. 1, by way of seven; held: the last one's level
struct SteamSet {                       // the controls in the sound's own measures
  float attack = 1, decay = 1, sustain = 1, release = 1, scaling = 0, velocity = 0, steady = 1, noise = 0;
  float cutoff = 60, damping = 2, keys = 0, envelope = 0, gain = 1, gainBy = 0, push = 0, ring = 0, damp = 0, soft = 1, symmetry = 0, allpass = 0, tune = 0, pitchBy = 0;
  float overtones = 0, point = .5f, high = 0, highBy = 0, low = 127, lowBy = 0, highTuned = 1, lowTuned = 1;
  bool legato = false, onePole = false, after = false, split = false, turned = false;
};
void steamCook(const float *v, float rate, SteamSet &);
struct SteamHands { float bend = 0, drift = 0, gain = 0, pitch = 0, high = 0, low = 0; };   // semitones; then what each of the four controllers stands at, 0 .. 1
class SteamVoice {
 public:
  void setup(float rate, uint32_t seed = 1);   // (makes its pipe: not on the audio thread)
  void clear();
  void on(float note, float velocity, const SteamSet &, bool again);   // again: another note on a breath that goes on (LEGATO)
  void off();
  bool render(const SteamSet &, const SteamHands &, float *out, int n);   // n samples written; false: it has died away
  bool held() const { return gate; }
  bool sounding() const { return awake; }
  float breath() const { return env; }
  float level() const { return loud; }
  void shape(int8_t *at, int points) const;   // what is in the pipe, from its mouth to its end
  float note = 60;
 private:
  static constexpr int Pipe = 16384, Mask = Pipe - 1;
  struct Length { float target = -1, from = 0, now = 0, at = 1, step = 0, smooth = 0; };
  float grow(Length &, float target, float swift) const;
  static float read(const std::vector<float> &, int w, float n);
  std::vector<float> one, two;          // the pipe, and its second part when it is SPLIT
  Length first, second;
  float fs = 44100, env = 0, velocity = 1, pipe = 0, hold = 0, loud = 0, s1 = 0, s2 = 0, s3 = 0, hp = 0, lp = 0, a1 = 0, a2 = 0, dc = 0, gs = 0, highG = -1, lowG = -1;
  int w1 = 0, w2 = 0, still = 0; uint32_t rng = 1, seed = 1; bool gate = false, rising = false, awake = false, fresh = true;
};
} // namespace amalthea
