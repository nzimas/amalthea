#pragma once
// Offline time-stretcher for seamless loops: SELEBI (Akaishi, Holighaus, Yatabe, arXiv:2602.16421),
// a phase vocoder that finds the hits, shortens its windows around them and integrates the phase
// gradient in order of level ("Phase Vocoder Done Right", Prusa and Holighaus, arXiv:2202.07382).
#include <atomic>
#include <cstdint>

namespace amalthea {

// in: frames stereo interleaved, a loop whose end meets its start. out: exactly outFrames stereo
// interleaved, also a seamless loop, same pitch. in and out must not overlap.
// False if cancelled (or if the work memory cannot be had); out is then unfinished.
bool stretchLoop(const float *in, int64_t frames, float *out, int64_t outFrames,
                 const std::atomic<bool> *cancel = nullptr, std::atomic<float> *progress = nullptr);

// For tests and tuning: the same engine with parts of it changed.
struct LoopStretchTuning {
  enum Hits {
    Off,        // plain PVDR: no hits, one window length
    Paper,      // the paper's: short windows at hits, the stretch the same everywhere
    Anchored    // stretchLoop's: also keeps each attack at its own speed and phase
  };
  Hits hits = Anchored;
  bool close = true;    // turn the phases so that the lap's end meets its start
  int window = 0;       // longest window in samples, 0 = own choice
  int overlap = 0;      // frames per long window, 0 = own choice
  int shortest = 0;     // shortest window at a hit, 0 = own choice
  int longest = 0;      // longest window at a hit, 0 = own choice
};
struct LoopStretchInfo {
  int hits = 0;             // hits kept
  int window = 0;           // longest window used
  int64_t start = 0;        // where the lap starts in the source
  int64_t workBytes = 0;    // memory taken besides in and out
  float gain = 1.f;         // mean level correction
  int64_t *onsets = nullptr; float *ratios = nullptr; int room = 0;   // filled up to room, source order
};
bool stretchLoopTuned(const float *in, int64_t frames, float *out, int64_t outFrames, const LoopStretchTuning &tuning,
                      LoopStretchInfo *info = nullptr, const std::atomic<bool> *cancel = nullptr,
                      std::atomic<float> *progress = nullptr);

} // namespace amalthea
