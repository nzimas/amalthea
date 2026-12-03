#pragma once
// HARVESTER analysis and rendering (docs/HARVESTER.md), ported from the macOS Sample Harvester:
// one STFT pass gives every frame plane; regions are aggregations over those planes; regions are
// gated (pulse, silence, level, speech) before one is drawn at random, weighted by score, by
// distance from what this harvest already holds, and by SURPRISE. Key and scale are not analysed.
// VOICES cuts phrases at pauses, so no word is ever cut.
#include <array>
#include <cstdint>
#include <string>
#include <vector>
namespace amalthea::harvest {

// A small deterministic generator (splitmix64).
struct Rng {
  uint64_t state;
  explicit Rng(uint64_t seed = 0x9e3779b97f4a7c15ull) : state(seed) {}
  uint64_t next() { uint64_t z = (state += 0x9e3779b97f4a7c15ull); z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ull; z = (z ^ (z >> 27)) * 0x94d049bb133111ebull; return z ^ (z >> 31); }
  double uniform() { return double(next() >> 11) * (1.0 / 9007199254740992.0); }
  double range(double a, double b) { return a + (b - a) * uniform(); }
  int below(int n) { return n > 0 ? int(next() % uint64_t(n)) : 0; }
  int weighted(const std::vector<double> &w);   // -1 when every weight is zero
};

// Decoded audio: interleaved 16-bit at the source's rate.
struct Pcm {
  int rate = 0, channels = 0;
  std::vector<int16_t> data;
  size_t frames() const { return channels ? data.size() / size_t(channels) : 0; }
  double seconds() const { return rate ? double(frames()) / rate : 0; }
};
// Windowed-sinc resampling of one channel (or a mono mix with channel = -1) to `rate`.
std::vector<float> resample(const Pcm &, int channel, int rate, size_t fromFrame = 0, size_t frames = SIZE_MAX);

constexpr int AnalysisRate = 22050, FrameSize = 2048, HopSize = 512;
constexpr int Bands = 8;   // log-spaced energy bands: 50, 150, 300, 600, 1000, 1800, 3400, 6000, 10000 Hz
struct Frames {
  double hop = double(HopSize) / AnalysisRate;
  std::vector<float> rms, centroid, bandwidth, flatness, flux, harmonicity, pitchHz, salience,
                     grain;   // crest (peak / RMS) of the frame's first difference: ~3.5 for steady noise, more for crackle
  std::vector<std::array<float, Bands>> bands;
  int count() const { return int(rms.size()); }
  int index(double seconds) const;
};
Frames analyseFrames(const std::vector<float> &mono);      // mono at AnalysisRate
std::vector<double> detectOnsets(const std::vector<float> &flux, double hop);
// 0: no pulse, 1: a metronome. Periodicity decides, never transient count.
double rhythmicity(const float *flux, int n, double hop, const std::vector<double> &onsets, double duration);
double speechLikelihood(const Frames &, int from, int to);
double pitchStability(const Frames &, int from, int to);

struct Descriptors {
  double duration = 0, rmsDB = -120, centroid = 0, bandwidth = 0, flatness = 0, harmonicity = 0,
         silence = 0, dynamicRange = 0, noisiness = 0, pitchStability = 0, timbralChange = 0,
         transientDensity = 0, onsetRegularity = 0, rhythmicity = 0,
         drift = 0,     // dB: how far the spectrum's balance wanders from second to second (0: one sound throughout)
         flicker = 0,   // dB: how much the level jumps about around its own one-second average (0: a held tone)
         grain = 0,     // the sounding frames' mean crest of the first difference: crackle, drops, grit
         voiced = 0,    // share of sounding frames with a clear pitch
         lull = 0,      // share of frames 15 dB or more under the loud moments (silence or a quieter floor)
         pitchHold = 0; // share of pitched frames on one pitch class (+-1/2 semitone, any octave): 1 for a drone note
  std::array<double, 10> vector() const;   // each 0 .. 1, for diversity distances
};
Descriptors aggregate(const Frames &, int from, int to, const std::vector<double> &onsets, double duration);

// ---- MUSIC
// CHARACTER is a test the sound must pass, not a preference: a region that fails its character's
// test is never cut, and a source with no region that passes is dropped for the next one.
//   ANY      any sound that passes the common gates (no beat, not silent, not speech)
//   DRONE    one held sound: continuous, almost no attacks, steady level, steady spectrum
//   TEXTURE  a dense surface of many small events (rain, fire, swarms, granular clouds):
//            continuous, busy in detail, no tune and no beat, the same kind of sound throughout
//   NOISE    broadband, unpitched sound (static, wind, hiss, harsh noise)
//   SPARSE   sounds separated by silence: a third to three quarters of it is quiet
//   PITCHED  clear notes: harmonic, with a pitch that holds
enum class Character : uint8_t { Any, Drone, Texture, Noise, Sparse, Pitched, Count };
const char *characterName(Character);
bool characterFits(Character, const Descriptors &);      // the test
std::string characterMisses(Character, const Descriptors &);   // the parts of the test it fails, for logs
double characterScore(Character, const Descriptors &);   // 0 .. 1: how squarely it fits (weighs the draw)
// A sample's length, in seconds, chosen from these steps (MIN and MAX on the SETTINGS page).
constexpr double MusicLengthSteps[] = {0.25, 0.5, 0.75, 1, 1.5, 2, 3, 4, 5, 6, 8, 10, 12, 15, 20, 25, 30, 40, 50, 60};
constexpr int MusicLengthStepCount = int(sizeof MusicLengthSteps / sizeof MusicLengthSteps[0]);
struct MusicSettings {
  Character character = Character::Any;
  double minSeconds = 3, maxSeconds = 30;   // the desktop's defaults
};
struct Region {
  double start = 0, end = 0, score = 0;
  Descriptors d;
  bool qualified = false;
};
std::vector<Region> musicRegions(const Frames &, const std::vector<double> &onsets, double duration,
                                 const MusicSettings &, Rng &, int maximum = 96);
// Index of the region drawn, or -1. `chosen`: descriptor vectors already in this harvest.
int drawRegion(const std::vector<Region> &, const std::vector<std::array<double, 10>> &chosen, Rng &);

// ONE-SHOTS: isolated attacks and their decay. Each region starts just before a clean attack (the
// level before it well below the hit), located to the sample, and ends where the sound has died
// away (or at maxSeconds). Qualified regions are drawn with drawRegion like any other.
std::vector<Region> oneShotRegions(const std::vector<float> &mono, const Frames &, const std::vector<double> &onsets,
                                   double minSeconds, double maxSeconds);

// ---- VOICES
enum class VoiceLength : uint8_t { Words, Sentence, Passage, Mixed, Count };
const char *voiceLengthName(VoiceLength);
struct Phrase { double start = 0, end = 0, speechStart = 0, speechEnd = 0, score = 0; };
// Phrases bounded by pauses on both sides (cut points sit inside the pauses), from mono at
// AnalysisRate. Empty when the excerpt is not speech, or has no clear pauses.
std::vector<Phrase> speechPhrases(const std::vector<float> &mono, const Frames &, VoiceLength, Rng &);
// The speech-activity mask behind it (10 ms steps): for tests and the sidecar.
std::vector<uint8_t> voiceActivity(const std::vector<float> &mono, double &stepSeconds);

// ---- rendering: [start, end) of the source as 44.1 kHz stereo float, DC removed, a gentle 20 Hz
// high-pass, one static gain to -1 dBFS peak (at most +24 dB), then fades.
constexpr int OutputRate = 44100;
std::vector<float> renderRegion(const Pcm &, double start, double end, double fadeInSeconds, double fadeOutSeconds);
bool writeWav24(const std::string &path, const std::vector<float> &stereo, std::string &err);
bool readWav(const std::string &path, std::vector<float> &stereo, int &rate, std::string &err);   // 16/24/32f
std::array<uint8_t, 48> peaks(const std::vector<float> &stereo);   // a waveform thumbnail
} // namespace amalthea::harvest
