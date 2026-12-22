#pragma once
// The DJ filter (docs/DJ-FILTER.md): the Brick Pro's left stick turned like a knob. One value, -1 .. +1:
// 0 is neutral (the sound untouched), counter-clockwise is a low pass that closes to ~50 Hz, clockwise a band
// pass that turns into a high pass; resonance rises with the depth either way. Unlocked it filters the whole
// output; the stick's click locks it to the part chosen (a TRACKER or GRANOLA track, an ARSONIST member, an
// ATTIC module, a PARLIAMENT seat) and filters only that part.
#include <atomic>

namespace amalthea {

enum class DjTarget : int { Mix = 0, Tracker, Granola, Arsonist, Attic, Parliament, Orchestra };

// What the controls set and the audio reads (lock free).
struct DjFilterControl {
  std::atomic<float> value{0};   // -1 .. +1
  std::atomic<int> target{0};    // DjTarget
  std::atomic<int> part{-1};     // the track, member, module or seat
  bool on(DjTarget t, int p) const {
    return target.load(std::memory_order_relaxed) == int(t) && part.load(std::memory_order_relaxed) == p;
  }
  bool locked() const { return target.load(std::memory_order_relaxed) != int(DjTarget::Mix); }
  int partFor(DjTarget t) const { return target.load(std::memory_order_relaxed) == int(t) ? part.load(std::memory_order_relaxed) : -1; }
  void unlock() { target.store(int(DjTarget::Mix)); part.store(-1); }
};
DjFilterControl &djFilter();

// The stick as a knob: angles in, the value out. A turn and a half from neutral to either end, with a neutral
// detent of about 30 degrees so it is easy to find the middle again.
struct DjKnob {
  float x = 0, y = 0;            // the stick, -1 .. +1 (y up)
  float acc = 0;                 // turned so far (-1 - detent .. 1 + detent, before the detent is taken out)
  float last = 0; bool valid = false;
  // a new position; returns true when the value moved
  bool move(float nx, float ny);
  float value() const;
  void reset() { acc = 0; valid = false; }
};

// One place's filter: up to 8 channels. The value is smoothed (~25 ms) and the coefficients follow it every
// 16 frames, so turning never zips.
class DjFilter {
 public:
  static constexpr int MaxChannels = 16;
  // interleaved (n frames of `channels`)
  void process(float *io, int frames, int channels, float value, float rate = 44100);
  // planar
  void process(float *const *ch, int frames, int channels, float value, float rate = 44100);
  // planar, one channel pair given apart
  void process(float *l, float *r, int frames, float value, float rate = 44100) { float *c[2] = {l, r}; process(c, frames, 2, value, rate); }
  void reset();
  bool idle() const { return v == 0 && wet == 0; }

 private:
  struct Svf { float ic1 = 0, ic2 = 0; };
  Svf a[MaxChannels], b[MaxChannels];
  float v = 0, wet = 0;
  // the current coefficients: stage A (LP or HP), stage B (LP, the band's upper edge)
  float ga = 0, ka = 1.41f, gb = 0, kb = 1.41f;
  bool lowSide = true, stageB = false;
  int count = 0;
  void coefficients(float rate);
  template <class Get> void run(int frames, int channels, float target, float rate, Get get);
};

// A place that filters one of its parts: its filter, and the part it filtered last (another part: a fresh filter).
struct DjPartFilter {
  DjFilter f;
  int part = -1;
  // the part locked here (-1: none), the filter set for it
  int follow(DjTarget t) {
    const int p = djFilter().partFor(t);
    if (p != part) { f.reset(); part = p; }
    return p;
  }
  float value() const { return djFilter().value.load(std::memory_order_relaxed); }
};

} // namespace amalthea
