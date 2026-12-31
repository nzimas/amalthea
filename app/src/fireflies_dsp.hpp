#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// FIREFLIES' audio (docs/FIREFLIES.md): the group (fireflies_engine.hpp) and all around it: PLAY and STOP, a keyboard's chord,
// its strikes sent out as MIDI, LIFEBLOOD, the master DELAY and REVERB, the pulses on their speakers, the limiter.
#include "fireflies_engine.hpp"
#include "fx_source.hpp"
#include "midi_port.hpp"
#include "vault_dsp.hpp"   // (VaultInbox: what came in, each with its place in the block)
#include <array>
#include <atomic>
#include <memory>
namespace amalthea {
class StudioRecorder; class FxAudio;
class FirefliesAudio {
 public:
  FirefliesAudio();
  ~FirefliesAudio();
  // ---- main thread
  // Main thread, with the audio thread kept out (audio_door.hpp): all it holds is let go; and made again, blank.
  void rest();
  void wake();
  void activate(bool on) { enabled.store(on, std::memory_order_release); }
  bool active() const { return enabled.load(std::memory_order_acquire); }
  void restart();                                     // a new session: all silent
  void submit(const FirefliesState &, int root, int scale, int bpm);   // what is to be; only what changed travels
  void transport(bool playing) { playingWant.store(playing, std::memory_order_relaxed); }
  void report(FirefliesState &);
  void setHosted(bool h) { hosted = h; }
  void setMidiPort(MidiPort *p) { port.store(p, std::memory_order_release); }
  void setRecorder(StudioRecorder *r) { recorder.store(r, std::memory_order_release); }
  void setLifeblood(FxAudio *);                       // standalone: the network it plays through (null: none), whose source is
  FxTrackSource *source();                            // the pulses, a lane each, before DELAY and REVERB
  // ---- audio thread
  void gate(bool open) { gateOpen.store(open, std::memory_order_relaxed); }
  bool render(float *out, int frames, float *chans = nullptr);   // true: each pulse on its speakers, in chans
  float seatLevel() const { const float l = level.load(std::memory_order_relaxed); return l * l * 1.5625f; }
  // a seat, audio thread, after render(): its pulses' own sends
  bool whole() const;                                 // every pulse sends all of itself
  void sent(float *delay, float *reverb, int frames, float d, float r, const float *from, const float *to) const;   // d, r: the seat's; from, to: how it is placed, left and right, over the block
  void sharing(float &delay, float &reverb) const;    // how much of the group they send
 private:
  struct Impl;
  std::unique_ptr<Impl> impl;
  std::atomic<bool> enabled{false}, gateOpen{true}, playingWant{false};
  std::atomic<float> level{.8f};
  std::atomic<StudioRecorder *> recorder{nullptr};
  std::atomic<MidiPort *> port{nullptr};
  bool hosted = false;
};
class FirefliesRackAudio : public FxTrackSource {     // PARLIAMENT's seats, two at most
 public:
  FirefliesRackAudio() { for (auto &u : rack) u.setHosted(true); for (auto &t : trims) t = 1; }
  FirefliesAudio &track(int t) { return rack[size_t(t)]; }
  void rest() { for (auto &u : rack) u.rest(); gl = {}; gr = {}; lastLanes = nullptr; lastFrames = 0; }
  void wake() { for (auto &u : rack) u.wake(); }
  void activate(bool on) { for (auto &u : rack) u.activate(on); }
  void mix(int t, float pan, float delay, float reverb) { pans[size_t(t)].store(pan, std::memory_order_relaxed); delays[size_t(t)].store(delay, std::memory_order_relaxed); reverbs[size_t(t)].store(reverb, std::memory_order_relaxed); }
  void tracks(float (*lanes)[512], int frames) override;
  int inputs() const override { return FirefliesRackTracks; }
  void hold(uint32_t mask) override { for (int t = 0; t < FirefliesRackTracks; ++t) rack[size_t(t)].gate(!(mask >> t & 1)); }
  void trim(const float *g) override { for (int t = 0; t < FirefliesRackTracks; ++t) trims[size_t(t)] = g[t]; }
  void sends(float *delay, float *reverb, int frames) override;
  void sendLevels(float *delay, float *reverb) override;
 private:
  std::array<FirefliesAudio, FirefliesRackTracks> rack;
  std::array<std::atomic<float>, FirefliesRackTracks> pans{}, delays{}, reverbs{};
  std::array<float, FirefliesRackTracks> trims{}, gl{}, gr{}, fl{}, fr{};
  float (*lastLanes)[512] = nullptr; int lastFrames = 0;
};
} // namespace amalthea
