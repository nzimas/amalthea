#pragma once
// STUDIO profiler (docs/STUDIO.md, docs/reference/STUDIO-PROFILER.md): measures a recorded
// take and places it among broad families, from evidence only. Written for this firmware:
// two streaming passes over the WAV, no libraries, bounded memory.
#include <array>
#include <atomic>
#include <cstdint>
#include <string>
#include <vector>
namespace amalthea {
constexpr int ProfileBands = 31;      // 1/3 octaves, 20 Hz .. 20 kHz
constexpr int ProfileOctaves = 10;    // 31.5 Hz .. 16 kHz
constexpr int ProfileNamed = 7;       // SUB, BASS, MUD, BOX, PRESENCE, HARSH, AIR
constexpr int ProfileFamilies = 4;    // DENSE, POP/ROCK, ACOUSTIC, SPARSE
float profileBandCentre(int band);
float profileOctaveCentre(int octave);
const char *profileNamedBand(int named);          // "SUB" ..
const char *profileFamilyName(int family);        // "DENSE" ..
struct ProfileFinding {
  std::string label, detail;   // "MUD", "+2.8 DB AT 315 HZ"
  int severity = 1;            // 1 note, 2 worth acting on, 3 problem
};
struct StudioProfile {
  // duration and hygiene
  double seconds = 0, silenceStart = 0, silenceEnd = 0;
  float dcLeft = 0, dcRight = 0;
  int clipRuns = 0;
  float noiseFloor = -120;              // dBFS, 5th percentile of 50 ms RMS over the sounding part
  // loudness (ITU-R BS.1770-5, EBU Tech 3342)
  float integrated = -70, momentaryMax = -70, shortTermMax = -70, lra = 0;
  bool lraValid = false;                // programmes under 60 s have no meaningful LRA
  float truePeak = -120, samplePeak = -120, plr = 0, psrMin = 0, psr10 = 0, crest = 0;
  // spectrum (dB, relative; gated blocks only)
  std::array<float, ProfileBands> total{}, mid{}, side{};   // band power per 1/3 octave
  std::array<float, ProfileBands> target{}, deviation{};    // the blended family target, and measured - target
  float centroid = 0, rolloff = 0, tilt = 0, slope = 0;     // Hz, Hz, dB/oct (band power), Pestana's slope exponent
  float bandLimit = 0;                                      // Hz where the top falls away, 0 if full range
  std::array<float, ProfileNamed> share{}, variation{};     // band energy vs total (dB); p95 - median over time (dB)
  // rhythm
  float onsets = 0, tempo = 0;          // per second; BPM (0: no clear pulse)
  // stereo
  float correlation = 1, sideToMid = -60;
  std::array<float, ProfileOctaves> octaveCorrelation{};
  float lowCorrelation = 1, lowSideToMid = -60, lowCancel = 0;   // below 120 Hz; lowCancel: mono sum vs channels, dB
  // evidence-based placement
  std::array<float, ProfileFamilies> family{};   // weights, sum 1
  bool neutral = true;                            // no family clearly wins: neutral target
  float targetLoudness = -13, plrFloor = 10;
  std::vector<ProfileFinding> findings;
};
// A streaming BS.1770-5 meter (the mastering loudness search measures every pass with it).
class LoudnessMeter {
public:
  LoudnessMeter();
  void add(const float *stereo, size_t frames);
  float integrated() const;     // LUFS, both gates
  float truePeak() const;       // dBTP (ITU 4x interpolator)
  float shortTermMax() const;   // LUFS
private:
  double shelf[2][4] = {}, high[2][4] = {}, acc = 0;
  float hist[2][24] = {}, peak = 0; int w = 0, n = 0;
  std::vector<double> energy;
};
// Analyses a stereo WAV (a take: 32-bit float; a master: 24/16-bit). progress: 0..1; cancel stops it.
bool analyseTake(const std::string &wav, StudioProfile &, std::atomic<float> *progress, const std::atomic<bool> *cancel, std::string &err);
// Families, targets and findings from the measurements (analyseTake calls it).
void placeProfile(StudioProfile &);
// profile.txt beside the take's files: human-readable, and read back by the PROFILE page.
std::string profileText(const StudioProfile &);
bool parseProfile(const std::string &text, StudioProfile &);
} // namespace amalthea
