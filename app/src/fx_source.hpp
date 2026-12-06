#pragma once
// A local source of stereo track lanes for LIFEBLOOD in place of the FM1's USB audio: GRANOLA's six
// tracks, the TRACKER's twelve (inputs()). Called on the audio thread, from FxAudio's render, for at
// most 256 frames; lanes holds LifebloodTracks lanes, each placed already (level and pan applied).
namespace amalthea {
struct FxTrackSource {
  virtual ~FxTrackSource() = default;
  virtual void tracks(float (*lanes)[512], int frames) = 0;
  virtual int inputs() const { return 6; }
};
}
