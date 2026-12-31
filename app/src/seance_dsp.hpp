#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// SEANCE's audio (docs/SEANCE.md). LIVE: a helper thread loads the recordings, makes the engines, composes each section while the one
// before it plays and fills the HOLDs; the audio thread plays. RENDERED: another thread works the whole piece out into a file, which
// is played from its beginning while the rest of it is still being made.
#include "fx_source.hpp"
#include "seance.hpp"
#include <atomic>
#include <memory>
#include <string>
#include <vector>
namespace amalthea {
class StudioRecorder; class FxAudio;
enum SeanceKeep : int { SkNothing, SkWhenOver, SkNow, SkSaved };   // nothing played yet; once it is over; at once; it was already
class SeanceAudio {
 public:
  SeanceAudio();
  ~SeanceAudio();
  // ---- main thread
  void setHosted(bool h) { hosted = h; }           // a seat of ORCHESTRA: LIVE, its next beginning made ready so that it starts with the bar, round and round, its ROOM the session's REVERB. Before activate
  void activate(bool);                             // off: its helpers end, everything it held is let go
  bool active() const { return enabled.load(std::memory_order_acquire); }
  void restart();                                  // another piece altogether: silent, from its beginning
  void folder(const std::string &path);            // where rendered pieces and saved performances go
  void submit(const SeanceState &);
  void report(SeanceState &);
  int keep();                                      // LIVE: the performance, from PLAY until it has died away, as a file: a SeanceKeep. What came of it: news()
  void save();                                     // RENDERED: the finished piece, a file of its own from now on; with the master effects, if they are heard and wanted in it, it is written anew by another thread. Until then it is a hidden one, gone with the next piece
  std::string news();                              // once: what was written, or why not
  void setLifeblood(FxAudio *n) { network.store(n, std::memory_order_release); }   // LIVE: what it plays through (null: nothing), whose source is
  FxTrackSource *source() { return &alone; }       // .. SOUNDS and each engine, a lane each
  void setRecorder(StudioRecorder *r) { recorder.store(r, std::memory_order_release); }
  // ---- audio thread
  void gate(bool open) { gateOpen.store(open, std::memory_order_relaxed); }
  bool render(float *out, int frames, float *chans = nullptr, float *sends = nullptr);   // true: each part on its OUT, in chans. sends, in a seat: what goes to the REVERB
 private:
  struct Alone : FxTrackSource { SeanceAudio &a; explicit Alone(SeanceAudio &q) : a(q) {} void tracks(float (*lanes)[512], int frames) override { a.apart(lanes, frames); } int inputs() const override { return SeanceOuts; } bool parts() const override { return true; } } alone{*this};
  void apart(float (*lanes)[512], int frames); std::atomic<FxAudio *> network{nullptr};
  struct Saver; std::unique_ptr<Saver> saver; struct Impl; std::unique_ptr<Impl> impl;   // saver: goes on writing when SEANCE has been left
  bool hosted = false; std::atomic<bool> enabled{false}, gateOpen{true}, busy{false}; std::atomic<StudioRecorder *> recorder{nullptr};
};
class SeanceRackAudio : public FxTrackSource {       // ORCHESTRA's
 public:
  SeanceRackAudio() { one.setHosted(true); }
  SeanceAudio &audio() { return one; }
  void tracks(float (*lanes)[512], int frames) override { trimmed = trimNow; if (one.active()) one.render(lanes[0], frames, nullptr, away); else { for (int i = 0; i < frames * 2; ++i) lanes[0][i] = away[i] = 0; } for (int i = 0; i < frames * 2; ++i) { lanes[0][i] *= trimmed; away[i] *= trimmed; } }
  int inputs() const override { return 1; }
  void hold(uint32_t mask) override { one.gate(!(mask & 1)); }
  void trim(const float *g) override { trimNow = g[0]; }
  void sends(float *, float *reverb, int frames) override { for (int i = 0; i < frames * 2; ++i) reverb[i] += away[i]; }
 private:
  SeanceAudio one; float away[512]{}, trimNow = 1, trimmed = 1;
};
std::vector<SeanceEvent> seanceLayers(const SeancePlan &, int section, const SeanceSteer &, const std::vector<std::shared_ptr<const SeanceSound>> &, const SeanceEntry & = {}, SeanceOwns *own = nullptr);   // a section with what RENDERED adds
std::vector<SeanceEvent> seanceComplexly(const SeancePlan &, int section, const SeanceSteer &, const std::vector<std::shared_ptr<const SeanceSound>> &, const SeanceEntry &, SeanceOwns *own, bool rendered);   // .. as COMPLEXITY has it
} // namespace amalthea
