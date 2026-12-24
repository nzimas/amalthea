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
  // FIREFLIES: the lanes are parts of one group. Where several of them flow into an effect they count as the one IN they
  // add up to; other tracks, each a sound of its own, are averaged there.
  virtual bool parts() const { return false; }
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
  // PARLIAMENT, audio thread, before tracks(): an appliance that plays what it hears (PLEXUS). listens: the seats track
  // `track` hears (a bit a seat); hear: their sum (stereo, interleaved, null: nothing), `frames` frames; late: what its
  // own track played a moment ago, added to `to`, for another of its tracks to hear; clock: PARLIAMENT's bar (frames, 0
  // while it is stopped) and where in it this block begins.
  virtual uint32_t listens(int track) const { (void)track; return 0; }
  virtual void hear(int track, const float *in, int frames) { (void)track; (void)in; (void)frames; }
  virtual void late(int track, float gain, float *to, int frames) { (void)track; (void)gain; (void)to; (void)frames; }
  // ORCHESTRA, audio thread, after tracks(): how many notes have come in by MIDI so far (one struck ends a take's tail).
  virtual uint32_t struck() const { return 0; }
  virtual void clock(double barFrames, double at) { (void)barFrames; (void)at; }
};
}
