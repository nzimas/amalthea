#pragma once
#include "core.hpp"
#include "midi_port.hpp"
#include "fx_source.hpp"
#include <atomic>
#include <memory>
namespace amalthea {
class StudioRecorder;
class FxAudio;
// Orders pattern swaps: a deferred message holds the next pattern until the quantized bar;
// messages older than the pattern the audio swapped in are dropped until the editor takes it.
struct PatternSync { uint32_t generation=0; bool deferred=false, keepPending=false; uint8_t quantize=QuantizeLongest; };
struct AudioStats {
 std::atomic<uint32_t> patternGeneration{0};   // the last queued pattern the audio swapped in
 std::atomic<int> usbChannels{0},usbFirmware{0},usbState{0},usbPort{0};
 std::atomic<float> usbBpm{0};std::atomic<bool> usbClock{false},usbRunning{false};
 // Each FM1 track's pan as its CC 10 value (0 .. 127), -1 not heard yet (centred).
 std::array<std::atomic<int>,8> usbPan{{-1,-1,-1,-1,-1,-1,-1,-1}};   // (a track without a pan heard: -1, centred)
 std::array<std::atomic<int>,12> fxStep{};
 std::array<std::atomic<float>,6> fxMeters{};
 // LIFEBLOOD: decaying peak of each vertex's output (0 IN, 1 OUT, 2..8 nodes, 9..20 input tracks),
 // and the input tracks heard in the last 30 seconds (bit per track).
 std::array<std::atomic<float>,21> lifebloodLevels{};
 std::atomic<uint16_t> lifebloodHeard{0};
 std::atomic<float> lifebloodPresence{1};   // how far LIFEBLOOD's effects have come in: FADE IN, FADE OUT
 std::atomic<float> lifebloodReduction{0};   // the mastering compressor's gain reduction, dB
 std::atomic<bool> lifebloodMirror{false};   // BIGORNA's effects run after the network (its state received)
 std::atomic<uint64_t> usbOverruns{0},usbUnderruns{0},usbCaptureXruns{0},usbFrames{0},usbCaptureMaxGapUs{0},fxRenderMaxUs{0};
 std::atomic<int> usbFill{0};
  std::array<std::array<std::atomic<int>,Columns>,Tracks> columnRow{};
  std::array<std::array<std::atomic<uint64_t>,Columns>,Tracks> columnCycle{},columnAdvances{};
  AudioStats(){for(auto &track:columnRow)for(auto &row:track)row.store(-1);}
  std::atomic<uint64_t> cycle{0};
  std::atomic<uint64_t> auditions{0};
  std::atomic<int> auditionNote{-1};
  std::atomic<int> row{-1}, voices{0};
  std::atomic<uint64_t> steals{0}, blocks{0}, overruns{0};
  std::array<std::atomic<float>, Tracks> meters{};
  std::array<std::atomic<uint64_t>, Tracks> triggers{};
  std::array<std::atomic<int>, Tracks> lastNote{}, lastInstrument{}, trackRow{};
  std::array<std::atomic<uint64_t>, Tracks> trackCycle{}, advances{};
};
class Audio : public FxTrackSource {
public:
  explicit Audio(size_t voiceBudget = 128);
  ~Audio() override;
  // Main thread, with the audio thread kept out (audio_door.hpp): all it holds is let go; and made again, blank.
  void rest();
  void wake();
  bool made() const { return there.load(std::memory_order_acquire); }   // (else it is silent, and takes no project)
  bool submit(const Project &, bool playing, int auditionTrack=-1, const Step *auditionStep=nullptr,const DeviceSettings *device=nullptr,bool endAudition=false,PatternSync sync={});
  // MORPHINE's waves have come since the last submit: its sounds want another. (The same thread's; false while no track plays it.)
  bool stale() const;
  bool settled(int milliseconds);   // tests: until FIZMO's, JD-990's, ACXEL's, GENDYN's and STEAMPIPE's machines that the last submit asked for are there (they are made on a thread of their own)
  // chans (SPEAKERS, else null): when a track plays off 1-2, every channel as the tracks' OUTs place them
  // (speakers.hpp), and true. (LIFEBLOOD on: its mix plays on 1-2.)
  bool render(float *stereo, int frames, float *chans = nullptr);
  // LIFEBLOOD (Y in the TRACKER): the FxAudio running the network over the twelve tracks (nullptr: off).
  // render() then runs the network itself (it pulls the tracks through tracks()), and the master
  // effects, the ceiling, the recorder and the meters follow it. The UI thread sets it.
  void setLifeblood(FxAudio *);
  bool lifebloodOn() const;
  // Audio thread (LIFEBLOOD): each track's stereo lane, its FX, level and pan applied (silent while muted).
  void tracks(float (*lanes)[512], int frames) override;
  int inputs() const override { return Tracks; }
  void sends(float *delay, float *reverb, int frames) override;
  void sendLevels(float *delay, float *reverb) override;
  void hold(uint32_t mask) override;
  uint32_t struck() const override;
  void trim(const float *gain) override;
  // STUDIO: every rendered block goes to the recorder (mix, and each track holding notes).
  void setRecorder(StudioRecorder *);
  // Bluetooth MIDI: incoming notes play the port's live track; each track's notes go out on
  // channels 1..12, with clock, start and stop while playing (as the port's settings allow).
  void setMidi(MidiPort *);
  AudioStats stats;

private:
  struct Impl;
  std::unique_ptr<Impl> impl;
  size_t budget;StudioRecorder *recorder = nullptr;MidiPort *port = nullptr;   // (kept while it rests)
  std::atomic<bool> there{false};
};
void writeWav(const std::string &, const float *, size_t frames);
} // namespace amalthea
