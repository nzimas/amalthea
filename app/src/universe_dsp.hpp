#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// UNIVERSE's audio (docs/UNIVERSE.md): the patch run as a graph of modules, 32 frames at a time.
//   An engine is built off the audio thread and handed over by a pointer. A knob turned glides. A patch altered (a module
//   swapped, added, taken out) keeps every module it had, running: the sound dips for some milliseconds while the cables
//   are moved. Another patch altogether comes in over CROSSFADE: both run when the CPU has room for them, else the old one
//   sinks into a hall and the new one rises out of it.
//   EVOLVE: sections of some ten seconds to some minutes; at each, knobs set off for new places, a source leaves or comes
//   back, the whole system changes its ground note. Every patch is also brought to one loudness, slowly, so its own
//   swells stay.
//   STOP: the sources and clocks stop, what rings goes on ringing (18 s at most).
//   The master REVERB (SETTINGS, standalone): one MasterReverb over the whole mix, added to it before the limiter and the
//   speakers. At 0 it does not run. STOP lets it ring.
//   SPEAKERS: more than two channels are played as an acousmonium: left on the odd ones, right on the even, each at a
//   level that wanders.
#include "fx_source.hpp"
#include "universe.hpp"
#include <atomic>
#include <memory>
#include <mutex>
namespace amalthea {
class StudioRecorder;
namespace uni { struct Mod; }
class UniEngine;
class UniverseAudio {
 public:
  UniverseAudio();
  ~UniverseAudio();
  // ---- main thread
  // Main thread, with the audio thread kept out (audio_door.hpp): all it holds is let go; and made again, blank.
  void rest();
  void wake();
  void activate(bool);
  bool active() const { return enabled.load(std::memory_order_acquire); }
  void restart();                                     // another UNIVERSE: its first patch does not fade in over the last
  bool submit(const UniverseState &);                 // false: the last one is not in yet; ask again
  void transport(bool playing, float level);
  void report(UniverseState &);                       // what the panels show
  void setKey(int root, uint16_t mask);
  void setTempo(float bpm) { tempo.store(bpm, std::memory_order_relaxed); }
  void setHosted(bool h) { hosted = h; }
  void setRecorder(StudioRecorder *r) { recorder.store(r, std::memory_order_release); }
  // ---- audio thread
  void gate(bool open) { gateOpen.store(open, std::memory_order_relaxed); }
  bool render(float *out, int frames, float *chans = nullptr);
  float seatLevel() const { const float l = level.load(std::memory_order_relaxed); return l * l * 1.5625f; }   // (a seat's, put on after)
 private:
  struct Impl;
  std::unique_ptr<Impl> impl;
  std::atomic<bool> enabled{false}, gateOpen{true}, playing{false};
  std::atomic<float> level{.8f}, tempo{0};
  std::atomic<uint32_t> key{0xfffu << 8};
  std::atomic<StudioRecorder *> recorder{nullptr};
  bool hosted = false;
};
class UniverseRackAudio : public FxTrackSource {      // PARLIAMENT's two seats
 public:
  UniverseRackAudio() { for (auto &u : rack) u.setHosted(true); for (auto &t : trims) t = 1; }
  UniverseAudio &track(int t) { return rack[size_t(t)]; }
  void rest() { for (auto &u : rack) u.rest(); gl = {}; gr = {}; lastLanes = nullptr; lastFrames = 0; }
  void wake() { for (auto &u : rack) u.wake(); }
  void activate(bool on) { for (auto &u : rack) u.activate(on); }
  void mix(int t, float pan, float delay, float reverb) { pans[size_t(t)].store(pan, std::memory_order_relaxed); delays[size_t(t)].store(delay, std::memory_order_relaxed); reverbs[size_t(t)].store(reverb, std::memory_order_relaxed); }
  void tracks(float (*lanes)[512], int frames) override;
  int inputs() const override { return UniRackTracks; }
  void hold(uint32_t mask) override { for (int t = 0; t < UniRackTracks; ++t) rack[size_t(t)].gate(!(mask >> t & 1)); }
  void trim(const float *g) override { for (int t = 0; t < UniRackTracks; ++t) trims[size_t(t)] = g[t]; }
  void sends(float *delay, float *reverb, int frames) override;
  void sendLevels(float *delay, float *reverb) override { for (int t = 0; t < UniRackTracks; ++t) { delay[t] = delays[size_t(t)].load(std::memory_order_relaxed); reverb[t] = reverbs[size_t(t)].load(std::memory_order_relaxed); } }
 private:
  std::array<UniverseAudio, UniRackTracks> rack;
  std::array<std::atomic<float>, UniRackTracks> pans{}, delays{}, reverbs{};
  std::array<float, UniRackTracks> trims{}, gl{}, gr{};
  float (*lastLanes)[512] = nullptr; int lastFrames = 0;
};
// Offline (tests, tools): the patch played for `seconds` from PLAY (its tail with it when asked), stereo, interleaved.
struct UniHeard { float rms = 0, peak = 0, quietest = 0, loudest = 0, change = 0, bright = 0; double cpu = 0; bool bad = false; };
UniHeard uniRenderOffline(const UniPatch &, double seconds, std::vector<float> *stereo, int root = 0, int scale = 2, double stopAt = -1);
int uniBlownKind();                                     // (tests) the last module whose sound went out of all bounds (0: none), forgotten as it is told
double uniMeasureKind(int kind);                       // (tools) seconds of CPU for a second of it
} // namespace amalthea
