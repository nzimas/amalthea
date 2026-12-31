#pragma once
// DRUMATIC's audio (docs/DRUMATIC.md): eight HOLOS racks on one transport. The rows that listen to no other row are
// rendered first, then the ones that do (a FOLLOW or a LINK hears this block's hits of a row rendered before it, the
// last block's of the rest). Each row: its rack, WIDTH, the filter, LEVEL and PAN, the sends; the mix through the
// COMPRESSOR, the master DELAY and REVERB, and the limiter, or the rows handed to LIFEBLOOD as its eight inputs.
#include "drumatic.hpp"
#include "fx_audio.hpp"
#include <atomic>
#include <memory>
namespace amalthea {
class StudioRecorder;

class DrumaticAudio : public FxTrackSource {
public:
  DrumaticAudio();
  ~DrumaticAudio() override;
  // Main thread, with the audio thread kept out (audio_door.hpp): all it holds is let go; and made again, blank.
  void rest();
  void wake();
  void activate(bool);
  bool active() const { return enabled.load(std::memory_order_acquire); }
  // UI thread: what to play, with each row's rack (made off the audio thread). Racks are kept alive here until the
  // audio has let go of them.
  void submit(const DrumaticState &, const std::array<std::shared_ptr<HolosRack>, DrumaticRows> &racks);
  uint64_t hits() const;   // every hit begun, all rows
  double lastHit() const;  // frames from its row's start to the last of them
  bool making() const;   // main thread: a BYTEME kit is being made (submitted again once it is, the rows play it)
  void report(DrumaticState &);
  // Audio thread: the whole mix, limited. chans (SPEAKERS, else null): when a row plays off 1-2, every channel as the
  // rows' OUTs place them (speakers.hpp), and true.
  bool render(float *out, int frames, float *chans = nullptr);
  void setLifeblood(FxAudio *);
  void setRecorder(StudioRecorder *);
  void tracks(float (*lanes)[512], int frames) override;
  void sends(float *delay, float *reverb, int frames) override;
  void sendLevels(float *delay, float *reverb) override;
  void hold(uint32_t mask) override;
  void trim(const float *gain) override;
  int inputs() const override { return DrumaticRows; }
  struct Impl;
private:
  std::unique_ptr<Impl> impl;
  StudioRecorder *recorder = nullptr;   // (kept while it rests)
  std::atomic<bool> enabled{false};
};
} // namespace amalthea
