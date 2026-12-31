#pragma once
// ATTIC's audio (docs/ATTIC.md): the engine (attic_engine.hpp) run on the audio thread, fed by the main thread.
//   A new value (an edit): glided to in ~15 ms, in normalised space, a 64-sample block at a time (engine.setValues).
//   MORPH (a snapshot recalled, an X gesture; SETTINGS' MORPH tab has a time for each): the machine goes to the new one
//     over that time, from wherever it is (a morph under way included):
//     One engine, module by module (as Vascular and Wild Rider do): a module both have goes on running and its values
//       glide (smoothstep, normalised space; a switch turning on does so at the start, one turning off at the end); one
//       only the old has fades out of the chain at its own moment, one only the new has fades in (atticMorphPlan): the
//       CPU has the modules of one patch and the one or two changing. The modulators and wires likewise: the old wires
//       sink to nothing, the new ones rise from it. The gains, OUTPUT, a seat's PAN and sends and the master REVERB
//       glide with them; a bypass and a route cross over as long.
//     How: the main thread builds an AtticEngine holding only what is new; the audio takes the rest over from the one
//       sounding by swapping pointers (AtticEngine::inherit), and goes on. When all has arrived, an engine of only the
//       new patch's modules takes over in the same way, and what left is deleted on the main thread.
//     PITCH GLIDE off: a module whose pitches would slide (its own notes, delays read like tape, or what modulates them)
//       does not go on: it leaves as it is and comes anew, as a module only one of the two has. So do those modulators.
//     A value edited meanwhile is heard at once; the rest go on morphing. Another recall goes on from what is sounding.
//       Nothing sounding: no morph.
//   A change without a MORPH (a module added, a thread cut, a time of OFF) goes the same way, in 200 ms.
//   Another machine altogether (other channels, a new ATTIC): the one sounding sinks in 50 ms, then the new one rises.
//   STOP lets the tails ring: the output fades over a few seconds, then the engine rests.
//   Channels: two on the jack (or Bluetooth); with an OUTBOX 8 streaming, one for each output with a speaker (SETTINGS'
//   OUTBOX tab), channel k on the k-th of them, folded to stereo for the jack.
//   After the engine: OUTPUT and a gentle peak limiter (Atelier has none).
//   The master REVERB (standalone, attic.hpp AtticReverb): one MasterReverb fed by the sources' SENDs, folded to stereo as
//   the channels are; on an OUTBOX 8 its return goes to each output in the share of the sends it carried (held while
//   the tail rings), so the reverb comes back where it was sent. Nothing run twice. A PARLIAMENT seat has none: its
//   sends go to PARLIAMENT's reverb (AtticRackAudio::sends).
#include "speakers.hpp"
#include "attic.hpp"
#include "attic_perf.hpp"
#include "fx_source.hpp"
#include <atomic>
#include <memory>
#include <mutex>
#include <vector>
namespace amalthea {
class StudioRecorder;

constexpr double AtticRate = 44100;

// MORPH: when each module comes in or goes out. A module of the two patches together:
struct AtticMove {
  bool stays = false;     // the new patch has it (else it is leaving)
  bool running = false;   // it is sounding now
  bool source = false;    // GEN, PLAY
  bool atOnce = false;    // an edit in the middle of a MORPH: in 200 ms, whatever the rest does
  float cost = 0;         // its part of the block (atticCost)
};
struct AtticFade { float to = 1, start = 0, end = 0; };   // its presence goes to `to` between these seconds
// One in, one out, each overlapping the next by half, over `seconds`; never more than `limit` of the block running
// (engine: what runs whatever the modules), a source there as long as there can be. Short ones that fit go together.
std::vector<AtticFade> atticMorphPlan(const std::vector<AtticMove> &, float engine, float limit, float seconds);

class AtticAudio {
 public:
  AtticAudio();
  ~AtticAudio();
  // Main thread, with the audio thread kept out (audio_door.hpp): all it holds is let go; and made again, blank.
  void rest();
  void wake();
  void activate(bool);
  bool active() const { return enabled.load(std::memory_order_acquire); }
  // Main thread: the patch to play (call when revision, morphSerial or the channels change). morph: glide to it over
  // the state's MORPH (atticMorphTo: its SNAPSHOTS or RANDOMIZATION time). A shape the engine does not have is built here.
  void submit(const AtticState &, int channels, bool morph);
  // Main thread: the next submit builds a fresh engine (a new ATTIC).
  void restart();
  // Main thread, every loop: PLAY and OUTPUT, the processor the field shows.
  void transport(bool playing, float level);
  // PARLIAMENT: every pitch in its key (root 0..11; mask bit k = k semitones above the root; 0 free). Any thread.
  void setKey(int root, uint16_t mask);
  // PARLIAMENT: its tempo for CLONE (BPM; 0: CLONE's own). Any thread.
  void setTempo(float bpm);
  // SPEAKERS: the channels it plays on (bit 0: channel 1; the lowest eight some output plays). The engine's channels go
  // as there are). Any thread.
  void setOutputs(uint16_t mask) { outputs.store(mask ? mask : 0x3, std::memory_order_relaxed); }
  // A PARLIAMENT seat (before the first submit): no reverb of its own; its sends are kept for the rack (hostSends).
  void setHosted(bool h) { hosted = h; }
  // A seat's sends from the last render (stereo interleaved, after OUTPUT and the STOP fade), frames as rendered.
  const float *hostSends(int &frames) const;
  // Audio thread (PARLIAMENT's hold): a closed gate stops it as STOP does (the tails ring) and keeps a stopped one from
  // starting; PLAY sounds only with the gate open.
  void gate(bool open) { gateOpen.store(open, std::memory_order_relaxed); }
  // PERFORMANCE's channel gates (attic_perf.hpp; the standalone ATTIC's): MODE (-1 none), PACE, a serial that draws the
  // MODE anew, the lanes muted by hand. Any thread. gateLevels: each lane's gate now, a byte each (lane 0 the lowest).
  void gates(int mode, float pace, uint32_t serial, uint16_t held) {
    gateMode.store(mode, std::memory_order_relaxed); gatePace.store(pace, std::memory_order_relaxed);
    gateSerial.store(serial, std::memory_order_relaxed); gateHeld.store(held, std::memory_order_relaxed);
  }
  uint64_t gateLevels() const { return gateReport.load(std::memory_order_relaxed); }
  void watch(int processor);
  // Main thread: what the audio is doing (the field's units, the modulators, the meter) into the state; and the
  // engines and patches the audio is done with, deleted.
  void report(AtticState &);
  int channels() const { return builtChannels; }
  // Audio thread: stereo interleaved, limited. chans (SPEAKERS, else null): every channel (SpeakerChannels a frame),
  // written (and true) when it plays on more than channels 1 and 2.
  bool render(float *out, int frames, float *chans = nullptr);
  void setRecorder(StudioRecorder *);
  bool running() const;   // the engine sounds (playing, or its tail)
  // Audio thread, after render(frames): a track setting (AtlLevel ..) on its way from `now` to `target`: with the MORPH
  // under way, else there at once.
  enum Lane { AtlLevel, AtlPan, AtlDelay, AtlReverb, AtlMaster, AtticLanes };   // (AtlMaster: the master REVERB's settings)
  float toward(int lane, float now, float target, int frames) const;
  struct Impl;
  struct Packet;
 private:
  std::unique_ptr<Impl> impl;
  StudioRecorder *recorder = nullptr;   // (kept while it rests)
  std::atomic<bool> enabled{false}, gateOpen{true};
  std::atomic<uint16_t> outputs{0x3};
  std::atomic<int> gateMode{-1};std::atomic<float> gatePace{.5f};std::atomic<uint32_t> gateSerial{0};std::atomic<uint16_t> gateHeld{0};
  std::atomic<uint64_t> gateReport{~0ull};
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
  void rest() { for (auto &a : rack) a.rest(); now = {}; lastLanes = nullptr; lastFrames = 0; }
  void wake() { for (auto &a : rack) a.wake(); }
  void activate(bool on) { for (auto &a : rack) a.activate(on); }
  void tracks(float (*lanes)[512], int frames) override;
  int inputs() const override { return AtticRackTracks; }
  void hold(uint32_t mask) override { for (int t = 0; t < AtticRackTracks; ++t) rack[size_t(t)].gate(!(mask >> t & 1)); }
  void trim(const float *gain) override { for (int t = 0; t < AtticRackTracks; ++t) trims[size_t(t)].store(gain[t], std::memory_order_relaxed); }
  void sends(float *delay, float *reverb, int frames) override;
  void sendLevels(float *delay, float *reverb) override {
    for (int t = 0; t < AtticRackTracks; ++t) { delay[t] = now[size_t(t)].delay; reverb[t] = now[size_t(t)].reverb; }
  }
  // Any thread: track t's PAN (-1..1) and its master DELAY / REVERB sends (0..1, after its level and pan)
  void mix(int t, float pan, float delay, float reverb) {
    pans[size_t(t)].store(pan, std::memory_order_relaxed); delays[size_t(t)].store(delay, std::memory_order_relaxed); reverbs[size_t(t)].store(reverb, std::memory_order_relaxed);
  }
 private:
  std::array<AtticAudio, AtticRackTracks> rack;
  std::array<std::atomic<float>, AtticRackTracks> trims{}, pans{}, delays{}, reverbs{};
  struct Now { float pan = 0, delay = 0, reverb = 0; };   // (the audio's: where a MORPH has them)
  std::array<Now, AtticRackTracks> now{};
  float (*lastLanes)[512] = nullptr;   // (the lanes the last tracks() call rendered: sends() reads them)
  int lastFrames = 0;
};

// Offline (tests, tools): a state rendered for `seconds` (playing), stereo at AtticRate.
void atticRenderOffline(const AtticState &, double seconds, std::vector<float> &stereo);
} // namespace amalthea
