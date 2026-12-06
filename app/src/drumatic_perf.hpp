#pragma once
// DRUMATIC's PERFORMANCE (docs/DRUMATIC.md). FUNC + B turns it on and off. While it is on, the four letter buttons
// are held to play the machine, and nothing they do is kept: let go, and the rows play as they were. The audio works
// out what to do from a seed (drawn at each press) and the transport, so it is always on the grid, and the same
// press and place always give the same thing.
//
//   X held: SHUFFLE. The rows trade their steps in pieces of the bar (each plays another row's steps on its own sound),
//           a piece now and then breaks (a stutter, a repeat, half or double time), and a row now and then twists for
//           a piece (a jump in pitch, a filter, a throw into the delay or reverb, an accent, a gap). After DigiRust's
//           BREAK and SHUFFLE (Digitone II) and Bigorna's SHUFFLER.
//   A held: WOBBLE. Three to eight rows take LFOs of their own, on the tempo, on anything: pan, width, the filter,
//           the pitch, the level, the sends, the engine's macros. They fade in, and out when A is let go.
//   Y held: GATE. The rows playing are muted and opened in rhythm, in slices of a step, half a beat or a beat
//           shared by every row (never across a beat): each slice keeps one row open and mutes another. A muted
//           row's hits do not sound; what rings already rings on. The gating repeats every bar. After DigiRust's GATE.
//   B held: FREEZE. The last beat, half beat or step (on the grid) is caught and played over and over, in time; the
//           sequencers go on underneath, so letting go lands back on the beat.
// Any of them may be held together, or in turn; each press draws anew.
#include <array>
#include <cstdint>
namespace amalthea {
enum DrumaticPad : int { DpX, DpA, DpB, DpY, DrumaticPads };
constexpr int DrumaticPerfRows = 8, DrumaticPerfMacros = 9;

// ---- X held: SHUFFLE
enum DrumaticWarp : int { DwNone, DwStutter, DwRepeat, DwHalf, DwDouble };
const char *drumaticWarpName(int warp);
struct DrumaticTwist {
  int source = -1;                                   // whose steps the row plays (-1: its own)
  int transpose = 0;                                 // semitones
  std::array<float, DrumaticPerfMacros> macro{};     // offsets, -1 .. 1
  int filter = -1;float cutoff = 0, resonance = 0;   // a filter for the piece (-1: none; else a GranolaFilterMode)
  float delay = 0, reverb = 0;                       // added to the sends
  float level = 1;                                   // 0: a gap
};
struct DrumaticShufflePiece {
  int warp = DwNone;float window = 0;                // STUTTER, REPEAT: the window played over, in sixteenths
  std::array<DrumaticTwist, DrumaticPerfRows> row{};
};
struct DrumaticShuffleRows {
  uint32_t playing = 0;   // the rows playing
  uint32_t sources = 0;   // the ones with steps of their own to lend (a HOLOS PATTERN; every BDSM row)
  uint32_t kicks = 0;     // the kicks: each keeps the bar's first piece
};
int drumaticShufflePieceSteps(uint32_t seed);   // a press's piece: 2, 4 or 8 sixteenths
// The piece numbered `piece` (pieces of `steps` sixteenths from the transport's start).
void drumaticShufflePiece(uint32_t seed, long long piece, int steps, const DrumaticShuffleRows &, DrumaticShufflePiece &);

// ---- Y held: GATE
struct DrumaticGate {
  int feel = 0;float density = .5f;                  // sixteenths; sixteenths and eighths; broken, up to quarters
  std::array<uint8_t, 16> slice{};                   // each sixteenth of the bar: the slice it belongs to
  std::array<uint8_t, 16> open{};                    // each sixteenth of the bar: the rows open (a mask)
};
// The bar's gating, drawn at a press over the rows playing (the kicks open on the bar's first slice). The rows not
// playing are left open.
void drumaticDrawGate(uint32_t seed, uint32_t playing, uint32_t kicks, DrumaticGate &);

// ---- B held: FREEZE
int drumaticFreezeSteps(uint32_t seed);   // a press's loop: 4 (a beat), 2 or 1 sixteenths

// ---- A held: WOBBLE
enum DrumaticWobbleDest : int { WdPan, WdWidth, WdCutoff, WdResonance, WdTune, WdLevel, WdDelay, WdReverb, WdMacro, DrumaticWobbleDests = WdMacro + DrumaticPerfMacros };
enum DrumaticWobbleShape : int { WsSine, WsTriangle, WsSquare, WsRampUp, WsRampDown, WsStep, WsDrift, DrumaticWobbleShapes };
struct DrumaticWobbleLfo {
  int8_t row = 0, dest = 0, shape = 0;
  float beats = 1;   // one cycle, in beats (a division of the tempo)
  float depth = 0;   // WdTune: semitones; the rest: of the control's travel
  float phase = 0;
  uint32_t salt = 1;
};
constexpr int DrumaticWobbleMax = 24;
struct DrumaticWobble {
  int count = 0;uint32_t rows = 0;
  std::array<DrumaticWobbleLfo, DrumaticWobbleMax> lfo{};
};
// Three to eight rows (the playing ones first), one to three LFOs each, each on its own destination.
void drumaticDrawWobble(uint32_t seed, uint32_t playing, DrumaticWobble &);
float drumaticWobbleValue(const DrumaticWobbleLfo &, double beats);   // -1 .. 1 where the transport is (in beats)
} // namespace amalthea
