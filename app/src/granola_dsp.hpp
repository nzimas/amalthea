#pragma once
// GRANOLA's audio (docs/GRANOLA.md). Six tracks, each a cloud of grains read from its sample:
//   - grains start at a jittered rate (never a fixed pulse, so no buzz at the grain rate),
//   - each grain has its own place in the stereo field, fixed for its life (no swinging image),
//   - a grain pitched up reads a band-limited copy of the sample an octave or two down (no aliasing),
//   - read with 4-point Hermite interpolation, shaped by a window that morphs SMOOTH .. SHARP,
// then the BODY (six sympathetic strings tuned to the session key, played by the cloud), the
// TONE filter, LEVEL and PAN. The tracks are mixed and limited, or handed to LIFEBLOOD as its six
// inputs (FxAudio's track source).
#include "granola.hpp"
#include "fx_audio.hpp"
#include <atomic>
#include <memory>
#include <mutex>
#include <string>
#include <vector>
namespace amalthea {
class StudioRecorder;

constexpr int GranolaRate = 44100;
constexpr double GranolaMaxSeconds = 40;   // longer files keep their first 40 seconds

// A loaded sample, never changed once made: 16-bit stereo at 44.1 kHz, with band-limited copies
// at half and a quarter of the rate for grains pitched up.
struct GranolaSample {
  std::string path, name;
  int frames = 0;                                // at level 0
  std::array<std::vector<int16_t>, 3> level;    // interleaved stereo; level k has frames >> k frames
  std::vector<float> peaks;                      // the waveform: GranolaPeaks columns, 0 .. 1
  double seconds() const { return double(frames) / GranolaRate; }
};
constexpr int GranolaPeaks = 480;
// Reads a WAV (PCM 8 .. 32-bit or float, any channel count and rate) into a sample.
std::shared_ptr<GranolaSample> granolaLoad(const std::string &path, std::string &error);
// The same from frames already in memory (tests).
std::shared_ptr<GranolaSample> granolaFromFrames(const std::vector<float> &stereo, int rate, const std::string &name);

// A SYNTH track's source: its line (filled in `steps`, `ticks` long) at its recipe's tempo in the key, played by the
// hybrid and made a sample (mono, looping: what rings past the end comes round to the start).
// `level` (when given): the gain that brought it to its level (BALLSY's live instrument plays at it).
std::shared_ptr<GranolaSample> granolaRenderSynth(const GranolaSynth &, int root, int scale, std::vector<GranolaNote> &steps, int &ticks, float *level = nullptr);
int granolaSynthOctave(const GranolaSynth &);   // the recipe's register, octaves from C3
class GranolaInstrument;

class GranolaAudio : public FxTrackSource {
public:
  GranolaAudio();
  ~GranolaAudio() override;
  // Main thread, with the audio thread kept out (audio_door.hpp): all it holds is let go; and made again, blank.
  void rest();
  void wake();
  void activate(bool);
  bool active() const { return enabled.load(std::memory_order_acquire); }
  // UI thread: what to play. The samples are kept alive here until the audio has let go of them.
  // BALLSY's tracks: their SYNTH played live (`instruments`; the audio plays them, nothing else touches them).
  void submit(const GranolaState &, const std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> &,
              const std::array<std::shared_ptr<GranolaInstrument>, GranolaTracks> &instruments = {},
              const std::array<std::shared_ptr<HolosRack>, GranolaTracks> &racks = {},
              const std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> &samples2 = {});   // (HUMUS's SAMPLE 2)
  // The picker's audition (nullptr stops it).
  void audition(std::shared_ptr<const GranolaSample>);
  bool auditioning() const { return auditionOn.load(std::memory_order_relaxed); }
  // Copies the playheads, the live parameter values, recent grains and levels into the state.
  void report(GranolaState &);
  // Audio thread: the whole mix, limited. chans (SPEAKERS, else null): when a track plays off 1-2, every
  // channel as the tracks' OUTs place them (speakers.hpp), and true.
  bool render(float *out, int frames, float *chans = nullptr);
  // LIFEBLOOD on (the FxAudio rendering the network over tracks()) or off (nullptr). render() then
  // runs the network itself, and the master DELAY and REVERB follow it.
  void setLifeblood(FxAudio *);
  // The STUDIO recorder (UI sets it once): the mix as heard, after the master effects, and a stem for
  // each track (its lane: level, pan, filter and fades, before LIFEBLOOD and the master effects). A
  // take runs while any track plays (docs/GRANOLA.md).
  void setRecorder(StudioRecorder *);
  // Audio thread (LIFEBLOOD): each track's stereo lane, level and pan applied.
  void tracks(float (*lanes)[512], int frames) override;
  void sendLevels(float *delay, float *reverb) override;
  void sends(float *delay, float *reverb, int frames) override;
  void hold(uint32_t mask) override;
  void trim(const float *gain) override;
  struct Impl;
private:
  std::unique_ptr<Impl> impl;
  StudioRecorder *recorder = nullptr;   // (kept while it rests)
  std::atomic<bool> enabled{false}, auditionOn{false};
};
} // namespace amalthea
