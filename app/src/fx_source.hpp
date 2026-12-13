#pragma once
// A local source of stereo track lanes for LIFEBLOOD in place of the FM1's USB audio: GRANOLA's six
// tracks, the TRACKER's twelve (inputs()). Called on the audio thread, from FxAudio's render, for at
// most 256 frames; lanes holds LifebloodTracks lanes, each placed already (level and pan applied).
#include <cstdint>
namespace amalthea {
struct FxTrackSource {
  virtual ~FxTrackSource() = default;
  virtual void tracks(float (*lanes)[512], int frames) = 0;
  virtual int inputs() const { return 6; }
  // PARLIAMENT (build 159): the master DELAY and REVERB sends of the tracks the last tracks() call rendered, added
  // into delay and reverb (stereo, interleaved, `frames` frames), at the level the appliance's own master reads them.
  virtual void sends(float *delay, float *reverb, int frames) { (void)delay; (void)reverb; (void)frames; }
  // SPEAKERS (build 189): each track's DELAY and REVERB send as the last tracks() call played it (0 .. 1, by track),
  // so PARLIAMENT shares the master returns out among the seats.
  virtual void sendLevels(float *delay, float *reverb) { (void)delay; (void)reverb; }
  // PARLIAMENT (build 160), audio thread, before tracks(): the tracks in `mask` are held, silent and not started
  // although they are set playing (a seat waiting for its bar). A track leaving the mask starts from its first step
  // at the first frame the next tracks() call renders, at the tempo it is clocked at.
  virtual void hold(uint32_t mask) { (void)mask; }
  // PARLIAMENT, audio thread, before tracks(): each track's seat LEVEL (gain[track], 1: as in its own appliance),
  // applied with the track's own LEVEL, so it moves the track's sends as well as its lane.
  virtual void trim(const float *gain) { (void)gain; }
};
}
