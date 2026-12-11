#pragma once
// ATTIC's audio (docs/ATTIC.md): the engine (attic_engine.hpp) run on the audio thread, fed by the main thread.
//   A new value (an edit): glided to in ~15 ms, in normalised space, a 64-sample block at a time (engine.setValues).
//   A snapshot recalled (the same shape): every value glides to its own over MORPH (smoothstep, normalised space;
//     a switch turning on does so at the start, one turning off at the end).
//   Another shape (a new patch, a processor drawn anew): a fresh engine is built and prepared on the main thread and
//     handed over; the two crossfade over 50 ms; the old one goes back to the main thread to be deleted.
//   STOP lets the tails ring: the output fades over a few seconds, then the engine rests.
//   Channels: two on the jack (or Bluetooth); with an OUTBOX 8 streaming, one for each output with a speaker (SETTINGS'
//   OUTBOX tab), channel k on the k-th of them, folded to stereo for the jack.
//   After the engine: OUTPUT and a gentle peak limiter (Atelier has none).
//   The master REVERB (standalone, attic.hpp AtticReverb): one TAL reverb fed by the sources' SENDs, folded to stereo as
//   the channels are; on an OUTBOX 8 its return goes to each output in the share of the sends it carried (held while
//   the tail rings), so the reverb comes back where it was sent. Nothing run twice. A PARLIAMENT seat has none: its
//   sends go to PARLIAMENT's reverb (AtticRackAudio::sends).
#include "attic.hpp"
#include "fx_source.hpp"
#include <atomic>
#include <memory>
#include <mutex>
namespace amalthea {
class StudioRecorder;

constexpr double AtticRate = 44100;

class AtticAudio {
 public:
  AtticAudio();
  ~AtticAudio();
  void activate(bool);
  bool active() const { return enabled.load(std::memory_order_acquire); }
  // Main thread: the patch to play (call when revision, morphSerial or the channels change). morph: glide to it over
  // the state's MORPH (a snapshot recalled). A shape the engine does not have is built here.
  void submit(const AtticState &, int channels, bool morph);
  // Main thread: the next submit builds a fresh engine (a new ATTIC).
  void restart();
  // Main thread, every loop: PLAY and OUTPUT, the processor the field shows.
  void transport(bool playing, float level);
  // PARLIAMENT: every pitch in its key (root 0..11; mask bit k = k semitones above the root; 0 free). Any thread.
  void setKey(int root, uint16_t mask);
  // PARLIAMENT: its tempo for CLONE (BPM; 0: CLONE's own). Any thread.
  void setTempo(float bpm);
  // OUTBOX 8: the outputs with speakers (bit 0: OUT 1). The engine's channels go to them in order (as many channels
  // as there are). Any thread.
  void setOutputs(uint8_t mask) { outputs.store(mask ? mask : 0xff, std::memory_order_relaxed); }
  // A PARLIAMENT seat (before the first submit): no reverb of its own; its sends are kept for the rack (hostSends).
  void setHosted(bool h) { hosted = h; }
  // A seat's sends from the last render (stereo interleaved, after OUTPUT and the STOP fade), frames as rendered.
  const float *hostSends(int &frames) const;
  // Audio thread (PARLIAMENT's hold): a closed gate stops it as STOP does (the tails ring) and keeps a stopped one from
  // starting; PLAY sounds only with the gate open.
  void gate(bool open) { gateOpen.store(open, std::memory_order_relaxed); }
  void watch(int processor);
  // Main thread: what the audio is doing (the field's units, the modulators, the meter) into the state; and the
  // engines and patches the audio is done with, deleted.
  void report(AtticState &);
  int channels() const { return builtChannels; }
  // Audio thread: stereo interleaved, limited. out8 (an OUTBOX 8 streaming, else null): the eight outputs,
  // interleaved; true when it was written.
  bool render(float *out, int frames, float *out8 = nullptr);
  void setRecorder(StudioRecorder *);
  bool running() const;   // the engine sounds (playing, or its tail)
  struct Impl;
  struct Packet;
 private:
  std::unique_ptr<Impl> impl;
  std::atomic<bool> enabled{false}, gateOpen{true};
  std::atomic<uint8_t> outputs{0xff};
  int builtChannels = 2;
  bool hosted = false;
};

// PARLIAMENT's ATTIC seats: AtticRackTracks ATTICs, each its own engine, as the tracks of one source. The main loop
// sends each its patch and PLAY (track(t).submit / transport); PARLIAMENT holds a seat waiting for its bar (the gate
// stays shut: silent and not started) and closes the gate of a seat it stops (its tails ring).
class AtticRackAudio : public FxTrackSource {
 public:
  AtticRackAudio() { for (auto &a : rack) a.setHosted(true); }
  AtticAudio &track(int t) { return rack[size_t(t)]; }
  void activate(bool on) { for (auto &a : rack) a.activate(on); }
  void tracks(float (*lanes)[512], int frames) override;
  int inputs() const override { return AtticRackTracks; }
  void hold(uint32_t mask) override { for (int t = 0; t < AtticRackTracks; ++t) rack[size_t(t)].gate(!(mask >> t & 1)); }
  void trim(const float *gain) override { for (int t = 0; t < AtticRackTracks; ++t) trims[size_t(t)].store(gain[t], std::memory_order_relaxed); }
  void sends(float *delay, float *reverb, int frames) override;
  // Any thread: track t's PAN (-1..1) and its master DELAY / REVERB sends (0..1, after its level and pan)
  void mix(int t, float pan, float delay, float reverb) {
    pans[size_t(t)].store(pan, std::memory_order_relaxed); delays[size_t(t)].store(delay, std::memory_order_relaxed); reverbs[size_t(t)].store(reverb, std::memory_order_relaxed);
  }
 private:
  std::array<AtticAudio, AtticRackTracks> rack;
  std::array<std::atomic<float>, AtticRackTracks> trims{}, pans{}, delays{}, reverbs{};
  float (*lastLanes)[512] = nullptr;   // (the lanes the last tracks() call rendered: sends() reads them)
  int lastFrames = 0;
};

// Offline (tests, tools): a state rendered for `seconds` (playing), stereo at AtticRate.
void atticRenderOffline(const AtticState &, double seconds, std::vector<float> &stereo);
} // namespace amalthea
