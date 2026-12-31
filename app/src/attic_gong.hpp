#pragma once
// GONG (docs/GONG.md): AudioThing's Gong Amp 1.2.0, a gong used as a resonant amplifier with three microphones on it,
// as ATTIC's 24th kind. The DSP is the Gong Amp handoff's (gongamp-dsp-research/module: its drive, drifts, delays,
// Howl, Chains, pre-convolution biquads, Trip and gain laws, kept as they are); the convolution runs the 36 responses
// measured from the running plug-in (pitch x pillow x Dynamic x microphone, 44.1 kHz stereo), read from the card.
//   attic_gong_core.cpp        a unit (one Gong Amp on one or two lanes), the partitioned convolution, the response bank
//   attic_gong_excitation.cpp  Howl and the Chains
//   attic_gong_dsp.cpp         the ATTIC module: units on channel pairs, DRY and SOFT CLIP over them, the card folder
// tools/gong_check.cpp renders a unit against the plug-in's settled impulse renders.
#include "attic_engine.hpp"
#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
namespace amalthea {
namespace attic {

constexpr int GongRate = 44100;
constexpr int GongMics = 3;                // MONO, STEREO, RESONATE
constexpr int GongLoopFrames = 167574;     // Chain 1's loop (chain-loop.f32, the plug-in's own recording)
enum class GongPitch : uint8_t { Low, Normal, High };

// A unit's controls in the AU's normalised values (each 0..1), as the handoff names them.
struct GongPatch {
  float drive = 0.f, modulation = 0.f;
  float mic[GongMics] = {1.f, 1.f, 1.f};
  bool micEnabled[GongMics] = {true, false, false};
  float tripSpeed = .111111112f, tripSpread = .961843729f;
  bool trip = false, tripSync = false;
  float wet = .5f, dry = .500824392f;
  bool softClip = true;
  GongPitch pitch = GongPitch::Normal;
  bool dynamicHigh = false, pillow = false, chain1 = false, chain2 = false, howl = false;
};
float gongGain(float x);   // DRY and WET: 4 x^2 up to 0.5 (unity there), then 1 + 6 (x - 0.5)
float gongSoft(float x);   // SOFT CLIP: the rational curve after the mix

// Howl and the Chains (0x9387c's procedural stages), one per pair of lanes.
class GongExcitation {
public:
  void prepare(uint64_t seed, std::size_t sampleFrames, bool high, bool pillow);
  void howl(float *left, float *right, int frames);
  void chains(float *left, float *right, int frames, bool chain1, bool chain2, bool pillow, const std::vector<float> &loop);

private:
  struct Noise {
    uint32_t first = 0, second = 0;
    float next();
  };
  struct Hold {
    uint64_t seed = 0;
    float phase = 0.f, frequency = 1.f, values[2] = {};
    double filtered = 0.;
    void renew();
    float next();
  };
  struct Filter {
    double z1 = 0., z2 = 0.;
    double f = 0., q = 0., targetF = 0., targetQ = 0., df = 0., dq = 0.;
    int fLeft = 0, qLeft = 0;
    void prepare(double initialF, double initialQ);
    void tune(double hz, double resonance);
    float next(float value);
  };
  static float pitch(const float *signal, int frames);
  static float envelope(float x, double &state, double attack, double release);
  static float squareTable(float &phase, float rate, double &state);
  static float random(uint64_t &seed);

  Noise chainNoise_, howlNoise_;
  Hold chainHold_[2], howlHold_;
  Filter chainFilter_[3], howlFilter_;
  double chainEnvelope_ = 0., howlEnvelope_ = 0., chainRelease_ = 0.;
  float chainPhase_[2] = {};
  double chainWave_[2] = {};
  std::size_t loopPosition_ = 0;
  uint64_t howlRand_ = 0;
  double howlPhase_ = 0., howlWave_ = 0., howlFrequency_ = .01;
  float howlGain_ = 1.f, howlGainTarget_ = 1.f, howlGainStep_ = 0.f;
  int howlGainLeft_ = 0;
  float delay_ = .01f, delayTarget_ = .01f, delayStep_ = 0.f;
  int delayLeft_ = 0;
  std::array<float, 512> howlDelay_[2] = {};
  unsigned cursor_ = 0;
};

// ---- the responses
// The partitions (non-uniform; begin = 2 P for the sliced ones): direct taps 0..64, then P 64 (64..256), 256 (..1024),
// 1024 (..8192), worked at their block's end as the handoff does; then 4096 (..32768), 16384 (..131072) and 65536 (the
// rest), whose transforms and products are worked out a slice every 64 samples over the block after.
constexpr int GongHead = 64, GongLevels = 6;
constexpr int GongLevelP[GongLevels] = {64, 256, 1024, 4096, 16384, 65536};
constexpr int GongLevelFrom[GongLevels] = {64, 256, 1024, 8192, 32768, 131072};
constexpr int GongLevelTo[GongLevels] = {256, 1024, 8192, 32768, 131072, 1 << 30};
int gongPartitions(int level, int frames);   // a response of `frames`: its partitions at that level

// One microphone's response (one pitch, pillow and Dynamic), cut to its TAIL: both channels' first taps and every
// partition's spectrum (P + 1 bins, interleaved), partition after partition. Read-only once made.
struct GongResponse {
  int frames = 0;
  float head[2][GongHead] = {};
  std::vector<float> spectra[2][GongLevels];
  int count[GongLevels] = {};
  std::size_t bytes() const;
};
// What a module asks the bank for: a response (mic 0..2), or Chain 1's loop (mic GongMics).
struct GongKey {
  int pitch = 1, mic = 0, frames = 0;
  bool pillow = false, high = false;
  bool operator==(const GongKey &o) const { return pitch == o.pitch && mic == o.mic && frames == o.frames && pillow == o.pillow && high == o.high; }
};
struct GongAsset {
  enum : int { Waiting, Ready, Missing };
  std::atomic<int> state{Waiting};   // written last by the loader (release); the audio thread reads it (acquire)
  GongKey key;
  std::unique_ptr<GongResponse> response;   // (a microphone's)
  std::vector<float> loop;                  // (Chain 1's)
};
// The shipped set's lengths in frames (0: no such file), the trailing silence trimmed.
int gongFileFrames(int pitch, bool pillow, bool high, int mic);
std::string gongFileName(const GongKey &);   // p1-h0-d0-m0.f32 ... chain-loop.f32
// The bank (main and draw threads, never the audio thread): an asset shared by every module asking for it, made by its
// own loader thread from the files in the folder `folder()` names (resolved there: it may mount the card). load false:
// only one already there (the draws' level checks). Idle assets are kept while they fit in GongIdleBytes.
constexpr std::size_t GongIdleBytes = std::size_t(48) << 20;
void gongSetFolder(std::string (*folder)());
std::shared_ptr<GongAsset> gongAsset(const GongKey &, bool load);
void gongRest();       // the responses no module holds are let go
int gongBankState();   // 0 idle or ready, 1 loading, 2 a file a module asked for is missing
// Synchronous (tools): the asset made from `folder` on this thread. False: missing or malformed.
bool gongLoad(GongAsset &, const std::string &folder);

// ---- a unit: one Gong Amp on one or two lanes (a channel pair)
class GongUnit {
public:
  GongUnit();
  ~GongUnit();
  // Off the audio thread: its state for `lanes` (1, 2), its seed, the patch it starts from, and partition memory for
  // responses of up to frames[m] (0: that microphone unused). place: the unit's among the module's (0..3), so the
  // units' lanes work their block-end transforms at different samples.
  void prepare(int lanes, uint64_t seed, const GongPatch &, const int (&frames)[GongMics], int place = 0);
  // Audio thread: a microphone's response, ready; heard from each partition's next block. Chain 1's loop.
  void attach(int mic, const GongResponse *);
  void setLoop(const std::vector<float> *);
  bool attached(int mic) const;
  // The values for the next frames (the AU's 441-sample ramps; smooth 0: at once). Pitch, pillow and Dynamic are the
  // prepared ones whatever this says.
  void set(const GongPatch &, int smooth = 441);
  // in: the lanes' input (left as it is); wet: Wet x the gong's output, per lane (no Dry, no soft clip). bpm: Trip's sync
  // (<= 0: 120).
  void render(const float *const *in, float *const *wet, int frames, double bpm);

private:
  struct Impl;
  std::unique_ptr<Impl> impl_;
};

} // namespace attic
} // namespace amalthea
