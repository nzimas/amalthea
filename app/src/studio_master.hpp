#pragma once
// STUDIO mastering (docs/STUDIO.md, docs/reference/STUDIO-DSP.md): an offline chain whose
// every move comes from the take's profile. Written for this firmware; no libraries.
#include "studio_profile.hpp"
#include <array>
#include <atomic>
#include <string>
#include <vector>
namespace amalthea {
enum MasterStage : int { StageSubsonic, StageMonoBass, StageEq, StageMud, StageDeess, StageAir, StageWidth, StageGlue, StageClip, StageLimiter, MasterStages };
const char *masterStageName(int stage);
struct EqBand { float freq = 1000, gain = 0, q = 1.4f; };
struct MasterPlan {
  std::array<bool, MasterStages> on{};
  std::array<float, MasterStages> amount{};        // 1: as proposed; 0 .. 2
  std::array<std::string, MasterStages> why{};     // the evidence for each stage
  float subsonic = 5;                 // Hz: DC removal, or a 25 Hz high-pass against rumble
  float monoBelow = 0;                // Hz: side high-pass (mono low end)
  std::vector<EqBand> eq;             // corrective bands fitted to the target curve
  float mudFreq = 0, mudCut = 0;      // dynamic cut while the low mids swell
  float deessFreq = 0, deessCut = 0;  // dynamic cut on the mid's sibilance / harshness
  float exciterMix = 0, sideAir = 0;  // harmonics above 3.5 kHz; side shelf above 8 kHz (dB)
  float width = 0;                    // side shelf above 300 Hz (dB)
  float glueRatio = 1;                // bus compression
  float clipDb = 1.5f;                // the soft clipper's level above the ceiling
  int target = 0;                     // 0 AUTO (from the profile), 1 STREAMING -14, 2 LOUD -10
  float autoLoudness = -12, plrFloor = 9;
  float character = 0;                // WARMER (-) .. BRIGHTER (+): tilt, dB per octave
  int source = 0;                     // 0 the take's mix, 1 its latest remix
};
// The moves the evidence calls for.
void proposeMaster(const StudioProfile &, MasterPlan &);
float masterTarget(const MasterPlan &);    // LUFS the master aims at
float masterCeiling(const MasterPlan &);   // dBTP
std::string masterStageSummary(const MasterPlan &, int stage);
// The loudness a target can actually reach: the target, or lower where the PLR floor
// (with the true peak at the ceiling) holds it back. target: 0 AUTO, 1 STREAMING, 2 LOUD.
float masterReach(const MasterPlan &, int target);
// The settings a master was made with, as one line: a master is stale when they differ.
std::string masterSignature(const MasterPlan &);
struct MasterReport {
  float integrated = 0, truePeak = 0, plr = 0, gain = 0, limiterPeak = 0, limiterAverage = 0, shortTermMax = 0;
  std::string boundBy;   // what set the loudness: TARGET, PLR FLOOR or LIMITER
  int passes = 0;
};
// Renders `in` (a take's mix or remix) to `out` as 24-bit PCM. `work` is a temporary file
// for the shaped audio (deleted afterwards).
bool renderMaster(const std::string &in, const std::string &out, const std::string &work, const MasterPlan &, MasterReport &,
                  std::atomic<float> *progress, const std::atomic<bool> *cancel, std::string &err);
// master-N.txt: what was done, and what came out.
std::string masterText(const MasterPlan &, const MasterReport &);
} // namespace amalthea
