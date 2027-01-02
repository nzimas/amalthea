#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// STEAMPIPE played (docs/STEAMPIPE.md): eight voices, five slow oscillators, what the hands do, and its recipes. As steam_core.hpp, it knows nothing of
// VAULT: tools/steam_render.cpp plays it alone.
#include "steam_core.hpp"
#include <algorithm>
#include <string>
namespace amalthea {
constexpr int SteamVoices = 8, SteamLfoKeys = 8, SteamTos = 21, SteamFroms = 3;
// The controls: a voice's (SteamControl) first, so that they go to it as they are; then whose hand moves it, the oscillators, the keys.
enum : int { StGainFrom = SteamControls, StPitchFrom, StHighFrom, StLowFrom, StLfo, StVoices = StLfo + SteamLfos * SteamLfoKeys, StSpread, StDrift, StVolume, SteamParams };
enum : int { SlTo, SlAmount, SlSpeed, SlShape, SlSync, SlDelay, SlBy, SlFrom };
enum : int { SfWheel, SfTouch, SfSlide };
enum : int { SvPoly, SvMono, SvUnison };
constexpr int stLfo(int n, int key) { return StLfo + n * SteamLfoKeys + key; }
struct SteamKnob { const char *id, *name, *label; float def; int steps; const char *const *words; };   // steps: a switch's places, 0 a knob
const SteamKnob &steamKnob(int k);
int steamPlace(int k, float v);
float steamAt(int k, int place);
int steamTo(int place);                           // what an oscillator moves: a SteamControl (-1: nothing)
inline float steamLfoDelay(float v) { return 4 * v; }   // seconds: silent for half of them, then in

struct SteamRecipe { const char *name, *family, *text; uint8_t phrase; };
enum : uint8_t { SpHeld, SpLead, SpBass, SpSeq, SpHit, SpDrone, SpChord, SpKeys, SpSlow, SpSparse, SteamPhrases };
int steamRecipes();
const SteamRecipe &steamRecipe(int n);
void steamRead(int n, float *v);                  // a recipe's values over the table's
const std::vector<std::string> &steamFaults();    // what was wrong in those read so far
float steamWorst(const float *v);                 // semitones the pitch is carried away by what moves slowly: a siren, above a few tenths

// Another PUSH, another SPLIT, and a held note is up to a semitone off, or only a rumble. A sound put together anew is listened to, on one note, and
// TUNE, FINE and if need be LOW CUT are set so that it speaks in tune: with the keys, or as `was` did, if the player had it elsewhere. Not for what is struck (its parts stay as their recipe has them) nor for
// wind alone. false: left as it was. Takes a few milliseconds of a Mac; never on the audio thread.
bool steamTune(float *v, const float *was = nullptr);

class SteamSynth {
 public:
  SteamSynth();
  void set(int k, float v, bool now);
  void on(int key, float note, float velocity);
  void off(int key);
  void touch(int key, float v);
  void slide(int key, float v);
  void bend(int key, float semis);
  void wheel(float v) { wheelTo = v; }
  void expression(float v) { expressTo = v; }
  void sustain(bool);
  void sostenuto(bool);
  void tempo(float bpm) { beats = bpm / 60; }
  void most(int voices);                          // before it is played: no more than so many
  void letGo();
  void quiet();
  void clear();
  bool render(float *l, float *r, int n);         // n: a multiple of 16
  // to be seen
  float loud(int voice) const { return v[size_t(voice)].shown; }
  int noteOf(int voice) const { return v[size_t(voice)].sound.sounding() ? int(v[size_t(voice)].sound.note + .5f) : -1; }
  float moving(int lfo) const { return lfos[size_t(lfo)].y; }
  float breath() const { return v[size_t(newest)].sound.breath(); }
  void shape(int8_t *at, int points) const { v[size_t(newest)].sound.shape(at, points); }
  float touched() const { return touchNow; }
 private:
  struct Voice { SteamVoice sound; int key = -1; bool down = false, kept = false, sost = false; uint32_t age = 0; float touch = 0, slide = 0, bend = 0, touchTo = 0, slideTo = 0, since = 0, velocity = 0, drift = 0, shown = 0; };
  struct Lfo { float phase = 0, held = 0, y = 0; };
  struct Under { int key; float note, velocity; };
  void begin(Voice &, int key, float note, float velocity, bool again);
  void end(Voice &);
  int width() const { return std::min(limit, SteamVoices); }
  float chance();
  std::array<float, SteamParams> want{}, now{}; std::array<Voice, SteamVoices> v; std::array<Lfo, SteamLfos> lfos; std::array<Under, 12> under{}; SteamSet all;
  int unders = 0, newest = 0, limit = SteamVoices, mode = SvPoly; uint32_t ages = 0, rnd = 0x2545F491; bool dirty = true, moves = false, pedal = false; float wheelTo = 0, wheelNow = 0, expressTo = 1, expressNow = 1, beats = 100 / 60.f, touchNow = 0, gain = 0;
};
} // namespace amalthea
