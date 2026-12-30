// The master COMPRESSOR of every appliance that has one (GRANOLA, DRUMATIC, PARLIAMENT, ORCHESTRA, ARSONIST, TRACKER, SEANCE):
// ON / OFF (off at every start), a PROFILE, and its five knobs. A profile is only a place for the knobs: turn one and
// PROFILE reads CUSTOM, so nothing but the knobs is stored. Six profiles are every appliance's (what the compressor is
// for), the rest are its own (what the music is).
#pragma once
#include <algorithm>
#include <cmath>
#include <string>
namespace amalthea {   // (Mc: LIFEBLOOD has a compressor of its own, its names Comp)
enum McHost : int { ChGranola, ChDrumatic, ChParliament, ChOrchestra, ChArsonist, ChTracker, ChSeance, McHosts };
struct McValues {   // 0 .. 100 each, on the TRACKER's curves; MAKEUP 0 .. 18 dB
  int threshold = 36, ratio = 6, attack = 83, release = 51, makeup = 15;
  bool operator==(const McValues &o) const { return threshold == o.threshold && ratio == o.ratio && attack == o.attack && release == o.release && makeup == o.makeup; }
};
inline float mcThresholdOf(int v) { return .02f + .93f * v / 100.f; }
inline float mcRatioOf(int v) { return 1 + 19 * v / 100.f; }
inline float mcAttackOf(int v) { return .0001f * std::pow(1000.f, v / 100.f); }   // seconds
inline float mcReleaseOf(int v) { return .01f * std::pow(200.f, v / 100.f); }
inline float mcMakeupDb(int v) { return .18f * v; }

struct McProfile { const char *name;McValues v; };
constexpr int McGeneral = 6, McOwn = 6, McProfiles = McGeneral + McOwn;
inline const McProfile &mcProfile(int host, int k) {
  // threshold (36: -9 dB, 25: -12, 17: -15, 11: -18), ratio (6: 2:1, 11: 3:1, 16: 4:1, 37: 8:1, 100: 20:1),
  // attack (33: 1 ms, 57: 5, 67: 10, 83: 30), release (30: 50 ms, 43: 100, 61: 250, 77: 600), makeup
  static const McProfile general[McGeneral] = {
    {"GLUE", {36, 6, 83, 51, 15}},      // holds the mix together, its peaks let through
    {"CLEAN", {60, 11, 60, 48, 6}},     // the loudest moments alone
    {"PUNCH", {25, 16, 83, 36, 25}},    // the attack through, the body held
    {"TIGHT", {25, 26, 40, 34, 28}},    // quick, short
    {"LEVEL", {14, 5, 77, 80, 28}},     // slow: loud and quiet parts nearer to each other
    {"LOUD", {12, 26, 33, 38, 52}},     // dense, up against the limiter
  };
  static const McProfile own[McHosts][McOwn] = {
    // GRANOLA: clouds, drones, slow swells
    {{"BREATH", {10, 26, 77, 87, 40}}, {"TAPE BED", {20, 8, 67, 70, 24}}, {"DRONE", {8, 11, 90, 95, 44}}, {"HAZE", {5, 6, 57, 77, 46}}, {"SPARKS", {25, 37, 20, 30, 28}}, {"CRUSHED", {5, 58, 25, 36, 78}}},
    // DRUMATIC
    {{"TECHNO", {17, 26, 80, 45, 36}}, {"DUB", {17, 11, 90, 72, 30}}, {"BREAKS", {17, 37, 67, 30, 40}}, {"INDUSTRIAL", {8, 58, 49, 38, 66}}, {"GABBER", {6, 100, 33, 33, 80}}, {"ROOM", {11, 16, 33, 61, 40}}},
    // PARLIAMENT: several appliances at once
    {{"DESK", {30, 6, 77, 48, 14}}, {"CLUB", {17, 16, 80, 43, 34}}, {"SOUND SYSTEM", {14, 11, 90, 61, 34}}, {"RADIO", {11, 37, 49, 57, 54}}, {"CHAMBER", {25, 4, 83, 77, 12}}, {"WALL", {7, 26, 57, 64, 62}}},
    // ORCHESTRA: loops laid over each other
    {{"CHAMBER", {25, 4, 83, 77, 12}}, {"HALL", {20, 6, 90, 87, 18}}, {"FILM", {12, 8, 77, 80, 34}}, {"TAPE LOOP", {17, 11, 67, 64, 30}}, {"MINIMAL", {25, 11, 57, 48, 22}}, {"TUTTI", {9, 16, 72, 70, 52}}},
    // ARSONIST: a band (BAND: what it always had)
    {{"BAND", {52, 11, 67, 61, 0}}, {"GARAGE", {17, 26, 49, 43, 40}}, {"STAGE", {25, 11, 80, 51, 22}}, {"COLD WAVE", {20, 16, 57, 57, 30}}, {"DOOM", {12, 11, 90, 80, 38}}, {"WALL", {7, 37, 57, 57, 66}}},
    // TRACKER (CLASSIC: what it always had)
    {{"CLASSIC", {70, 13, 43, 44, 0}}, {"CLUB", {17, 16, 80, 43, 34}}, {"JUNGLE", {14, 37, 57, 30, 46}}, {"HOUSE", {20, 11, 83, 45, 26}}, {"LO-FI", {9, 26, 33, 61, 56}}, {"AMBIENT", {14, 5, 90, 87, 26}}},
    // SEANCE: from near silence to masses, and the way between them kept
    {{"ACOUSMATIC", {25, 4, 90, 90, 14}}, {"CONCERT", {20, 7, 83, 87, 20}}, {"CLOSE", {11, 16, 67, 70, 44}}, {"TAPE", {17, 9, 60, 66, 28}}, {"UNDER GLASS", {6, 26, 45, 60, 60}}, {"NOISE FLOOR", {4, 58, 30, 45, 82}}},
  };
  host = std::clamp(host, 0, McHosts - 1); k = std::clamp(k, 0, McProfiles - 1);
  return k < McGeneral ? general[k] : own[host][k - McGeneral];
}
inline int mcProfileOf(int host, const McValues &v) { for (int k = 0; k < McProfiles; ++k) if (mcProfile(host, k).v == v) return k; return -1; }   // -1: CUSTOM
inline const char *mcProfileName(int host, int k) { return k < 0 ? "CUSTOM" : mcProfile(host, k).name; }
inline int mcProfileStep(int host, const McValues &v, int d) { const int at = mcProfileOf(host, v); return at < 0 ? (d > 0 ? 0 : McProfiles - 1) : (at + (d > 0 ? 1 : McProfiles - 1)) % McProfiles; }

// ---- the processor: a stereo-linked peak follower with a hard knee. OFF is the mix untouched; ON and OFF fade over
// 20 ms, and the follower goes on listening, so it comes in where it should be.
struct McUnits {
  float threshold = 1, slope = 0, attack = 1, release = 1, makeup = 1, turn = 1;bool on = false;
  McUnits() = default;
  McUnits(const McValues &v, bool on, float rate) : on(on) {
    auto smoothing = [&](float seconds) { return 1 - std::exp(-1 / (rate * seconds)); };
    threshold = mcThresholdOf(v.threshold); slope = 1 - 1 / mcRatioOf(v.ratio);
    attack = smoothing(mcAttackOf(v.attack)); release = smoothing(mcReleaseOf(v.release));
    makeup = std::pow(10.f, mcMakeupDb(v.makeup) / 20.f); turn = 1 / (.02f * rate);
  }
};
struct MasterCompressor {
  float envelope = 0, fade = -1, makeup = 1;   // (fade < 0: nothing played yet, no fade in)
  void clear() { envelope = 0; }
  float gain(float peak, const McUnits &u) {   // this frame's, from its peak
    if (fade < 0) { fade = u.on ? 1.f : 0.f; makeup = u.makeup; }
    envelope += (peak > envelope ? u.attack : u.release) * (peak - envelope);
    fade = u.on ? std::min(1.f, fade + u.turn) : std::max(0.f, fade - u.turn);
    makeup += (u.makeup - makeup) * std::min(1.f, u.turn * 2);   // (a new PROFILE never clicks)
    if (fade <= 0) return 1;
    const float g = (envelope > u.threshold ? std::pow(u.threshold / std::max(envelope, 1e-12f), u.slope) : 1.f) * makeup;
    return 1 + (g - 1) * fade;
  }
};
} // namespace amalthea
