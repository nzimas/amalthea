#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// SEANCE's engine (docs/SEANCE.md): a section's orders played by voices, on the audio thread, with few of them and its HOLDs (FFTs) worked
// out ahead by a helper thread. A passage a section makes for itself (seance_more.cpp, heard()) is worked out off it, with many voices and a longer window.
#include "seance.hpp"
#include <atomic>
#include <memory>
#include <vector>
namespace amalthea {
class GranolaInstrument; class UniverseAudio; class MasterReverb; class PulseVoice; class PulseChain;
struct SeanceLimits { int voices = 16, light = 12, holds = 4, grains = 14, effects = 4; bool ahead = true, deep = false; };   // light: voices more, for a process's own notes: a sound played from one place to another, which costs little. ahead: HOLDs are filled by another thread (tend)
constexpr SeanceLimits SeanceLive{}, SeanceWorkedOut{128, 0, 22, 40, 16, false, true};
constexpr int SeanceHeardFrames = 12 * 44100;

// All a piece plays with: made off the audio thread, played on it. What each engine has just played is kept, twelve seconds round and
// round, as material like the recordings.
struct SeanceCast {
  std::vector<std::shared_ptr<const SeanceSound>> sound; std::vector<float> tune; int root = 0, scale = 2; uint16_t chord = 0xfff;   // chord: a few notes of the key, the whole piece's; tune: the rate that brings a recording onto the nearest of them
  struct Player {
    const char *name = nullptr, *recipe = nullptr; int kind = KkSynth, low = 48; std::shared_ptr<GranolaInstrument> synth; std::unique_ptr<UniverseAudio> universe; std::vector<std::unique_ptr<PulseVoice>> pulse; int turn = 0, spare = 0, longest = 0; float left[32]{}, right[32]{};   // pulse: FIREFLIES' synth, struck from here
    std::vector<std::atomic<int16_t>> heard; std::atomic<int64_t> written{0}; float make = 1, power = 0; bool busy = false; std::vector<int> scale;   // make: what brings it to the level of the recordings
    Player(); ~Player(); bool plays() const { return kind != KkUniverse; }
    void note(int frames, int key, int velocity); void release(); void sound(float *stereo, int frames);
  };
  std::vector<std::unique_ptr<Player>> player;
  static std::shared_ptr<SeanceCast> make(const SeancePlan &, int root, int scale, const std::vector<std::shared_ptr<const SeanceSound>> &);
};
struct SeanceScore { std::shared_ptr<SeanceCast> cast; int section = 0, join = KjOver; float seconds = 1; std::vector<SeanceEvent> events; uint32_t seed = 1; int leads = -1;
  // the sounds the section makes for itself. Whoever makes them says when each is there; an order for one that is not waits a little
  void bring(SeanceOwns o); int owns() const { return int(own.size()); } void make(int k) const; const SeanceSound *of(int sound) const { const int k = sound - SeanceMadeFrom; return k >= 0 && k < int(own.size()) ? there[size_t(k)].load(std::memory_order_acquire) : nullptr; }
  std::vector<int> wanted() const;   // in the order they are heard
  mutable std::atomic<int> firstLeft{0};   // .. of those heard in its first seconds, how many are still to be made
 private:
  SeanceOwns own; mutable std::vector<std::atomic<const SeanceSound *>> there; mutable std::vector<char> early;
};   // leads: the section whose bed comes in under this one
constexpr float SeanceEarly = 6;

class SeancePlayer {
 public:
  explicit SeancePlayer(const SeanceLimits & = SeanceLive);
  ~SeancePlayer();
  // audio thread (or a section's maker's)
  void begin(std::shared_ptr<const SeanceScore> &);   // from now; the one before comes back in its place, its voices ringing on
  void letGo(float seconds);                          // every voice fades
  void quiet();
  bool render(float *stereo, int frames, bool running, float *const *lanes = nullptr, float *sends = nullptr);   // lanes: SeanceLanes of them, stereo: SOUNDS in 0 and in all no engine has, engine n in 1 + n, each with its share of the ROOM; they add up to the whole. sends: what goes to the ROOM, for one that is elsewhere. running: orders are carried out; false: only what sounds rings. Returns: something sounds
  double at() const { return double(clock) / 44100; }
  bool ended() const { return score && clock >= int64_t(double(score->seconds) * 44100); }
  const SeanceScore *playing() const { return score.get(); }
  void space(float amount) { roomWant = amount; }     // how much of the ROOM is heard, 0 .. 1
  void strain(float s) { strained = s; }              // how much of its time the audio thread takes, 0 .. 1: fewer grains, then fewer voices
  int missed() const { return lost; }                 // (tests: orders that found no voice, engine or HOLD free)
  int sounding(const char **say, float *meter, int room, const char **by = nullptr, const char **recipe = nullptr) const;   // by, recipe: null where no engine made it
  // the helper thread (ahead): keeps the HOLDs filled
  void tend();
 private:
  struct Voice; struct Hold; struct Work; struct Effect;
  enum { Started, Refused, NotYet }; int start(const SeanceEvent &); void block(float (*part)[128], float *away, float *sent, int n);
  SeanceLimits limit; std::vector<Voice> voice; std::vector<std::unique_ptr<Hold>> hold; std::unique_ptr<Work> work; std::vector<std::unique_ptr<Effect>> effect; std::unique_ptr<MasterReverb> room; float roomWant = .35f, roomNow = 0, roomPeak = 0; std::array<float, SeanceLanes> roomHeld{}, roomShare{{1}}; struct Late { SeanceEvent e; int left = 0; }; std::array<Late, 48> late;   // whose the ROOM's sound is, by what each has sent of late
  std::shared_ptr<const SeanceScore> score; int64_t clock = 0; size_t next = 0; float strained = 0; int lost = 0;
};
} // namespace amalthea
