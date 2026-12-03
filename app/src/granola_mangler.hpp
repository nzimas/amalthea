#pragma once
// MANGLER: a SAMPLE track's other play mode (docs/GRANOLA.md). The sample is not granulated but
// played, the way VASCULAR's sample player plays a loop (vascular-ios SamplePlayerCore.h, the
// baseline): a stretch of it loops, cut into pieces and spliced back in another order; then
// broken, each piece as it comes round, by GLITCH (stutters, turned pieces, octave jumps, drop-outs,
// a skip like a scratched disc); up to three voices read it at once, each at its own interval in the
// key; CRUSH takes bits and rate away; and ECHO is Destroy FX TRANSVERB (src/native/transverb.cpp),
// two read heads at their own pitches feeding back into themselves.
//
// No tape in it, by the owner's wish: every change of pitch is sudden. A piece plays at one speed
// from its start to its end; a new pitch comes with the next piece (or at once, crossfaded over three
// milliseconds so it does not click: two pitches overlapping, never one sliding into another).
// LENGTH and ECHO TIME move in steps, and a new loop takes over at a piece's boundary.
#include "granola_dsp.hpp"
#include <array>
#include <cstdint>
#include <memory>
namespace amalthea {
class NativeFx;

struct ManglerControls {
  float position = 0, travel = .5f, length = 1, splice = 0, glitch = 0, direction = 0, crush = 0, echo = 0, echoTime = .5f;
  int voices = 1;
  double semis = 0;          // TUNE + FINE + PITCH
  float width = .6f;         // how far apart the voices sit
  uint32_t seed = 1;         // the design: splice order, the voices' intervals, the ECHO's heads
  bool playing = false;
  std::array<int8_t, 8> harmony{};int harmonyCount = 0;   // the key's consonant intervals (granolaHarmonyIntervals)
  float minLoop = .05f;      // MIN LOOP (seconds): nothing played is shorter (the track's TRACK SETTINGS)
};

class Mangler {
public:
  static constexpr int MaxVoices = 3, MaxPieces = 16;
  Mangler();
  ~Mangler();
  void reset(const GranolaSample *);   // a new sample (or none): everything starts again
  void restart();                      // POSITION set by hand: the loop starts where it now is
  // Adds n frames (stereo, interleaved) to `out`. n <= 256.
  void render(float *out, int n, const ManglerControls &);
  GranolaState::Mangle view() const;
  // The places (0 .. 1) where glitches happened since the last call, for the screen.
  int events(float *at, int most);
  // The shortest span played since reset (seconds): a stutter's, a stick's or a piece.
  double shortestLoop() const { return shortest; }
  struct Voice;
private:
  struct Layout { double start = 0, length = 0, piece = 0; int pieces = 1; std::array<int8_t, MaxPieces> order{}; long key = -1; };
  Layout makeLayout(const ManglerControls &) const;
  void apply(const Layout &);
  void beginPiece(Voice &, const ManglerControls &, bool lead);
  void tune(Voice &, const ManglerControls &);
  void sampleAt(double pos, int level, float &l, float &r) const;
  void configureEcho(const ManglerControls &);
  const GranolaSample *sample = nullptr;
  Layout layout, pending;bool waiting = false;int waited = 0;
  double travelled = 0;            // TRAVEL's offset of the loop, in frames
  bool idle = true, jump = false;int quiet = 0;
  std::unique_ptr<Voice[]> voices;
  float crushHold[2]{}, crushPhase = 0;
  std::unique_ptr<NativeFx> echo;bool echoOn = false;uint8_t echoValues[12]{};
  float eventAt[16]{};int eventCount = 0;
  double shortest = 1e9;
};
} // namespace amalthea
