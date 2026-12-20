#pragma once
// PARLIAMENT's audio (docs/PARLIAMENT.md). It plays no sound of its own: each block it has the four engines it hosts
// (the TRACKER's, DRUMATIC's, GRANOLA's and ARSONIST's) render their tracks, takes each seat's track, brings it to the
// level it has in its own appliance, opens a seat that has just started on the next bar, and mixes the eight seats:
// through LIFEBLOOD when it is on, then the master COMPRESSOR, DELAY and REVERB (fed by the tracks' own sends) and the
// limiter. Every engine renders every block, so all their clocks run together from the moment the transport starts.
#include "fx_source.hpp"
#include "parliament.hpp"
#include <atomic>
#include <memory>
namespace amalthea {
class FxAudio;class StudioRecorder;

class ParliamentAudio : public FxTrackSource {
public:
  // The hosted engines, by kind (ParliamentKind): they outlive this.
  ParliamentAudio(FxTrackSource &tracker, FxTrackSource &drumatic, FxTrackSource &granola, FxTrackSource &arsonist, FxTrackSource *attic = nullptr, FxTrackSource *plexus = nullptr, FxTrackSource *universe = nullptr, FxTrackSource *vault = nullptr);
  ~ParliamentAudio() override;
  void activate(bool);
  bool active() const { return enabled.load(std::memory_order_acquire); }
  // UI thread: the seats, the tempo and the master effects.
  void submit(const ParliamentState &);
  void report(ParliamentState &);
  // Audio thread: the whole mix, limited. chans (SPEAKERS, else null): when a seat plays off 1-2, every channel as the
  // seats' OUTs place them (speakers.hpp), and true. (LIFEBLOOD on: its mix plays on 1-2.)
  bool render(float *out, int frames, float *chans = nullptr);
  void setLifeblood(FxAudio *);
  void setRecorder(StudioRecorder *);
  // Audio thread (LIFEBLOOD): the eight seats' lanes, each at its level (silent while empty, muted or waiting for its bar).
  void tracks(float (*lanes)[512], int frames) override;
  int inputs() const override { return ParliamentSeats; }
  // The gain a hosted engine's lanes take, so a seat sounds as loud as the track does in its own appliance.
  static float engineGain(int kind);
  struct Impl;
private:
  std::unique_ptr<Impl> impl;
  std::atomic<bool> enabled{false};
};
} // namespace amalthea
