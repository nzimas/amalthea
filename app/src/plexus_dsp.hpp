#pragma once
// PLEXUS's audio: the engine (plexus_engine.hpp) with its input, its LEVEL and PAN, the screens' report and the commands
// of the main loop. PlexusAudio stands alone, fed by what is plugged into the USB port; PlexusRackAudio is PARLIAMENT's
// PLEXUS seats, fed by the seats each one listens to.
#include "fx_source.hpp"
#include "plexus_engine.hpp"
#include "speakers.hpp"
#include <algorithm>
#include <atomic>
#include <deque>
#include <memory>
#include <mutex>
namespace amalthea {
class FxAudio; class StudioRecorder; struct MidiPort;

class PlexusUnit {
 public:
  PlexusUnit();
  ~PlexusUnit();
  // ---- main thread
  void rest();                                           // with the audio thread kept out (audio_door.hpp): the engine and every loop let go
  void wake();                                           // .. and made again, blank
  void restart();                                        // a new PLEXUS: no loop, no UNDO, stopped
  void submit(PlexusState &);                            // the setup when it changed, and the commands it holds
  void report(PlexusState &);
  // The loop as it is now: asked for, then (true) given. Null data with true: there is no loop.
  void ask();
  bool given(std::shared_ptr<const PlexusLoop> &);
  // ---- audio thread
  // in: what it hears (null: nothing). dry: its DRY goes out too (a seat's does not: the seat it hears sounds already).
  void run(const float *in, float *dryOut, float *loopOut, int frames, bool dry);
  void gate(bool open) { gateOpen.store(open, std::memory_order_relaxed); }
  PlexusEngine &engine() { return *eng; }
  float levelTo() const { return level.load(std::memory_order_relaxed); }
  double barLeft = 0;                                    // frames to the host's next bar line (0: no host)
  int pulses = 0;                                        // SYNC OUT: pulses in the block just run
 private:
  struct Command { uint8_t kind = 0; int16_t a = 0; const PlexusLoop *loop = nullptr; const PlexusScene *scene = nullptr; uint32_t serial = 0; };
  static constexpr int Ring = 256;
  std::unique_ptr<PlexusEngine> eng;
  std::array<Command, Ring> ring{};
  std::atomic<uint32_t> head{0}, tail{0}, freshAt{0};     // (freshAt: the commands before it belong to the PLEXUS before)
  std::mutex setupMutex; PlexusSetup setupNext; bool setupFresh = false;
  std::mutex reportMutex; PlexusReport rep;
  std::atomic<bool> gateOpen{true}, fresh{false}, busy{false};
  std::atomic<float> level{.8f};
  bool playing = false, wasOpen = false;                 // (audio) PLAY as it was asked for
  uint64_t sent = ~0ull; const void *sentOf = nullptr;
  std::deque<std::pair<uint32_t, PlexusCommand>> kept;   // what the audio may still be reading
  bool asked = false;
  std::vector<float> scratchDry;
};

class PlexusAudio {
 public:
  PlexusAudio() = default;
  void rest() { enabled.store(false); one.rest(); }      // (audio_door.hpp)
  void wake() { one.wake(); }
  void activate(bool);
  bool active() const { return enabled.load(std::memory_order_acquire); }
  void setInput(FxAudio *f) { input.store(f, std::memory_order_release); }
  void setRecorder(StudioRecorder *r) { recorder.store(r, std::memory_order_release); }
  void setMidiPort(MidiPort *p) { midi.store(p, std::memory_order_release); }   // SYNC: its pulses go out as MIDI clock
  PlexusUnit &unit() { return one; }
  // the input's tracks let in, its gain (main thread)
  void listen(const PlexusScene &);
  void meters(std::array<float, 16> &) const;
  bool render(float *out, int frames, float *chans = nullptr);
 private:
  PlexusUnit one;
  std::atomic<bool> enabled{false}, freshGain{false};
  std::atomic<FxAudio *> input{nullptr};
  std::atomic<StudioRecorder *> recorder{nullptr};
  std::atomic<MidiPort *> midi{nullptr};
  std::atomic<uint16_t> mask{0xffff}; std::atomic<float> gain{1.f}, pan{0.f}; std::atomic<bool> mono{false};
  std::array<std::atomic<uint8_t>, 2> outs{};
  std::array<std::atomic<float>, 16> meter{};
  float lanes[16][512]; float inBuf[512], dryBuf[512], loopBuf[512];
  float gIn = 1, gLevel = 0, limitGain = 1;
  std::array<float, 16> laneGain{};
  SpeakerTracks spread;
};

class PlexusRackAudio : public FxTrackSource {
 public:
  PlexusUnit &unit(int t) { return rack[size_t(t)]; }
  void rest() { enabled.store(false); for (auto &u : rack) u.rest(); std::fill(&ring[0][0], &ring[0][0] + PlexusRackTracks * Late * 2, 0.f); gNow = {}; lastLanes = nullptr; lastFrames = 0; }   // (audio_door.hpp)
  void wake() { for (auto &u : rack) u.wake(); }
  void activate(bool on) { enabled.store(on, std::memory_order_release); }
  bool active() const { return enabled.load(std::memory_order_acquire); }
  void mix(int t, const PlexusScene &);                  // main thread: the seat's input, PAN and sends
  void tracks(float (*lanes)[512], int frames) override;
  int inputs() const override { return PlexusRackTracks; }
  void hold(uint32_t mask) override { for (int t = 0; t < PlexusRackTracks; ++t) rack[size_t(t)].gate(!(mask >> t & 1)); }
  void trim(const float *g) override { for (int t = 0; t < PlexusRackTracks; ++t) trims[size_t(t)] = g[t]; }
  void sends(float *delay, float *reverb, int frames) override;
  void sendLevels(float *delay, float *reverb) override { for (int t = 0; t < PlexusRackTracks; ++t) { delay[t] = delays[size_t(t)].load(std::memory_order_relaxed); reverb[t] = reverbs[size_t(t)].load(std::memory_order_relaxed); } }
  uint32_t listens(int t) const override { return masks[size_t(t)].load(std::memory_order_relaxed); }
  void hear(int t, const float *in, int frames) override;
  void late(int t, float gain, float *to, int frames) override;
  void clock(double barFrames, double at) override { barLen = barFrames; barAt = at; }
 private:
  static constexpr int Late = 1024;                      // frames of each track kept, for the other to hear 256 later
  std::array<PlexusUnit, PlexusRackTracks> rack;
  std::atomic<bool> enabled{false};
  std::array<std::atomic<float>, PlexusRackTracks> pans{}, delays{}, reverbs{}, gains{}, levels{};
  std::array<std::atomic<uint32_t>, PlexusRackTracks> masks{};
  std::array<float, PlexusRackTracks> trims{}, gNow{};
  float in[PlexusRackTracks][512]{}; std::array<bool, PlexusRackTracks> heard{};
  float ring[PlexusRackTracks][Late * 2]{}; int ringAt = 0;
  double barLen = 0, barAt = 0;
  float (*lastLanes)[512] = nullptr; int lastFrames = 0;
};
} // namespace amalthea
