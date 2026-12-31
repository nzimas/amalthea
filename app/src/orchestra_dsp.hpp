#pragma once
// ORCHESTRA's audio (docs/ORCHESTRA.md): the clock, the loops started and stopped on its bars, the appliance open over
// a seat (rendered alone, by PARLIAMENT's engines), the take recorded from it, each seat's strip, CLARITY, LIFEBLOOD,
// and the master (GRANOLA's COMPRESSOR, DELAY, REVERB and limiter).
#include "fx_source.hpp"
#include "orchestra.hpp"
#include "orchestra_loops.hpp"
#include <atomic>
#include <memory>
#include <string>
namespace amalthea {
class FxAudio;class StudioRecorder;class ParliamentAudio;

class OrchestraAudio : public FxTrackSource {
public:
  explicit OrchestraAudio(ParliamentAudio &booth);
  ~OrchestraAudio() override;
  // Main thread, with the audio thread kept out (audio_door.hpp): all it holds is let go; and made again, blank.
  void rest();
  void wake();
  void activate(bool);   // off: every take and stream let go
  bool active() const { return enabled.load(std::memory_order_acquire); }
  // Main thread, every turn of its loop: takes begun and landed, loops written and made ready, the state sent to the
  // audio and the audio's report back. card: the SD card's root (empty: none; why says so). True: the screen changed.
  bool work(Editor &, const std::string &card, const std::string &why);
  bool busy() const;     // a take is being recorded, made or written
  // Audio thread: the whole mix; chans as PARLIAMENT's.
  bool render(float *out, int frames, float *chans = nullptr);
  void setLifeblood(FxAudio *);
  void setRecorder(StudioRecorder *);
  void tracks(float (*lanes)[512], int frames) override;   // (LIFEBLOOD's: the seats over twelve lanes)
  int inputs() const override { return OrchestraLanes; }
  OrchestraDeck &deck();
  struct Impl;
private:
  std::unique_ptr<Impl> impl;
  ParliamentAudio &hall;StudioRecorder *recorder = nullptr;   // (kept while it rests)
  std::atomic<bool> enabled{false}, inside{false};
};
} // namespace amalthea
