#pragma once
// CHOWN (docs/CHOWN.md): our recreation of apeSoft's Stria (Eugenio Giordani's tribute to John Chowning) as a GRANOLA
// source. Two pads emit clouds of short FM notes. PAD 1 builds each note from up to eight partials picked from a pitch
// grid (geometric, harmonic, Fibonacci, scalar or tempered), each partial an FM pair or a wavetable oscillator; PAD 2
// plays one FM pair a note at a free pitch, its Y scaling how wild the note's ratios, index and spread are. A chain
// of effects follows (CHOPPER, OUT OF RANGE, SYNC GRAIN, SPECTRAL ARP, REVERB, DYNAMICS); DOPPLER works inside the notes.
// The patch holds Stria's own values in Stria's own units, so a factory preset is a patch as it is. The engine runs
// its controls once every 1024 samples, as Stria's orchestra does: the timing and the stepped movement are its sound.
#include <array>
#include <cstdint>
#include <string>
namespace amalthea {

// Stria's values, in its units (Hz, seconds, ratios, semitones; choices as their number).
enum ChownValue : int {
  // PAD 1: its position, its events, its mixture
  CvPad1X, CvPad1Y, CvVolume1, CvRate1, CvLength1, CvSpread1, CvIndex1, CvMorph1, CvAttack1, CvRelease1,
  CvJitter1, CvJitterDelta1, CvJitterHz1, CvVoices, CvStep, CvShape, CvFmWs,
  // PAD 2
  CvPad2X, CvPad2Y, CvVolume2, CvRate2, CvLength2, CvSpread2, CvIndex2, CvMorph2, CvAttack2, CvRelease2,
  CvJitter2, CvJitterDelta2, CvJitterHz2, CvOctaves, CvBase, CvAutoGen, CvAutoX, CvAutoY,
  // FM SETUP (both pads)
  CvCarMin, CvCarMax, CvModMin, CvModMax, CvIntFloat,
  // the pitch GRID (PAD 1)
  CvGrid, CvGeoFund, CvGeoRatio, CvHarmFund, CvHarmInharm, CvHarmNum, CvFibFund, CvFibFirst, CvScalMin, CvScalMax, CvScalNum, CvTempBase,
  // the pads' balance, which pads sound, how many notes each holds at once
  CvXFade, CvHold1, CvHold2, CvPolyphony, CvYTarget,
  // the effects, in chain order (DOPPLER works inside the notes)
  CvDoppler, CvDopSpeed,
  CvChopper, CvChopAmtL, CvChopAmtR, CvChopSpdL, CvChopSpdR,
  CvOor, CvOorThresh, CvOorHz, CvOorWet,
  CvSync, CvSyncDur, CvSyncOver, CvSyncPitch,
  CvArp, CvArpLfo, CvArpRange, CvArpDepth,
  CvReverb, CvRevFb, CvRevCut, CvRevWet,
  CvDyn, CvDynThresh, CvDynLow, CvDynHigh, CvDynRatio, CvDynAtt, CvDynRel,
  ChownValues
};
enum ChownGrid : int { CgGeometric, CgHarmonic, CgFibonacci, CgScalar, CgTempered, ChownGrids };
constexpr int ChownShapes = 9, ChownLfoShapes = 7, ChownLfos = 8, ChownMaxPolyphony = 40;
struct ChownRange { float lo, hi, def; int steps; };   // steps: the choices (0: continuous)
const ChownRange &chownRange(int value);
const char *chownValueName(int value);
std::string chownValueText(const struct ChownPatch &, int value);   // as Stria shows it ("4.2 HZ", "1.5 S", "GEOMETRIC")
float chownBar(const struct ChownPatch &, int value);               // 0 .. 1
void chownStep(struct ChownPatch &, int value, int dir, bool coarse);   // one click of LEFT / RIGHT
const char *chownGridName(int grid);
const char *chownShapeName(int shape);
const char *chownLfoShapeName(int shape);
int chownYTarget(int choice);   // Y MOVES' value (-1: nothing)

// One of Stria's Control Manager LFOs: it sweeps its value between lo and hi (0 .. 1 of the value's range).
struct ChownLfo {
  int8_t value = -1;   // ChownValue (-1: free)
  uint8_t shape = 0;   // sine, square, triangle, ramp up, ramp down, random, random smooth
  float hz = 2, lo = 0, hi = 1;
  bool operator==(const ChownLfo &o) const { return value == o.value && shape == o.shape && hz == o.hz && lo == o.lo && hi == o.hi; }
};
struct ChownPatch {
  std::array<float, ChownValues> v{};
  std::array<ChownLfo, ChownLfos> lfo{};
  int16_t recipe = -1;   // the recipe it was drawn from (-1: none)
  bool operator==(const ChownPatch &o) const { return v == o.v && lfo == o.lfo && recipe == o.recipe; }
  bool operator!=(const ChownPatch &o) const { return !(*this == o); }
};
void chownDefaults(ChownPatch &);   // Stria's INIT
void chownCheck(ChownPatch &);      // every value into its range, every choice whole

// The pitch grid a patch builds (Stria's spectral compilers): its frequencies and the top index PAD 1's X reaches.
int chownGridBuild(const ChownPatch &, float *out, int capacity, int *top);   // returns the entries written
constexpr int ChownGridMax = 2048;
// PAD 2's frequency for X (0 .. 1): X spans OCTAVES above BASE, held to the key's notes (scaleMask bit k: semitone k).
float chownPad2Hz(float x, int octaves, float base, int root, uint16_t scaleMask);

// Stria's factory presets as they are (the reference tools/chown_ref.py compares against; recipe -1).
int chownFactoryCount();
void chownFactory(ChownPatch &, int raw);
// The RECIPEs, ours, in our FAMILIES (chown_recipes.inc, written by tools/chown_recipes.py): some begun from a factory
// preset, the rest made here. Every one holds both channels; balanced: the channels' VOLUMEs as measured
// (chown_levels.inc) so neither is buried.
int chownRecipes();
void chownRecipe(ChownPatch &, int k, bool balanced = true);
std::string chownRecipeName(int k);   // "GLASS / THIN ICE" ("CHOWN": none)
int chownFamilies();
const char *chownFamilyName(int family);
int chownFamilyOf(const ChownPatch &);  // -1: none
int chownFamilySize(int family);
int chownFamilyMember(int family, int i);
// A whole patch from a recipe of `family` (-1: any), its continuous values moved by up to `move` (0 .. 1) of their range,
// its tone moved by `wild` (0 .. 1): another recipe's grid or mixture, another register, MORPH, index, partials, now and
// then another recipe's movement or one colouring effect. The level's settings stay the recipe's.
void chownDraw(ChownPatch &, int family, uint32_t seed, float move, float wild = 0);
// CHOWN on a GRANOLA track plays one channel (PAD 1, called CH1 nowhere now): PAD 2's HOLD off, X-FADE at PAD 1, no LFO
// on PAD 2's values. Recipes, draws, variations and sessions read go through it; Stria's factory presets do not.
void chownSingle(ChownPatch &);
// FUNC + X: a draw of the same family, its tone moved, the patch moved part of the way towards it.
void chownVary(ChownPatch &, uint32_t seed, float amount);
// X held: the cursor placed anew, in the reach of the recipe; its Y scrubs.
void chownPlacePads(ChownPatch &, uint32_t seed);
// PAD 1's Y moved (a stick, a placing): Stria's SCRUB Y writes the value Y MOVES names across its range (top: its
// top). Nothing when Y MOVES is NOTHING.
void chownScrubY(ChownPatch &);
// The gain that brings a recipe near -20 dB RMS as it plays (measured: chown_levels.inc); 1 for a patch made here.
float chownTrim(const ChownPatch &);

// CHOWN's level into a GRANOLA lane. Draws and variations move the tone far from the recipe a trim was measured on,
// so the level follows what plays: the power of the output (above -70 dB; silence leaves it) over about three
// seconds, the gain towards -20 dB RMS (down in a quarter second, up in two; -30 .. +40 dB), and a guard that holds
// the peaks under -1 dB at once and lets go over 150 ms. It starts at the recipe's trim.
class ChownLeveller {
public:
  void reset(float trim);
  // n stereo frames, interleaved, in place; follow: false while stopped (the tails keep the gain they had)
  void process(float *io, int n, bool follow);
  float gain() const { return g; }
private:
  double env = 0;float g = 1, guard = 1;
};

// What the screen draws: the grid, where each cursor is, the notes sounding.
struct ChownView {
  int gridCount = 0, gridTop = 0;
  std::array<float, 8> partial{};   // PAD 1's notes' partials now (Hz; 0: none)
  float pad2Hz = 0;
  std::array<uint8_t, 2> notes{};   // notes sounding on each pad
  std::array<float, 2> level{};     // each pad's output now
  std::array<float, 4> pos{};       // the cursors as they sound (PAD 1 X, Y, PAD 2 X, Y), LFOs and macros in them
  uint32_t serial = 0, fired = 0;   // fired: notes started so far (a flash on each)
};

struct ChownCtx {
  bool running = false;        // stopped: no new notes; what sounds rings out
  std::array<bool, 2> touch{}; // a pad touched (the Brick Pro's sticks): it plays while touched, HOLD or not
  int transpose = 0;           // semitones (OCTAVE and TUNE): every pitch
  int root = 0;uint16_t scaleMask = 0xfff;   // the key PAD 2 is held to
  std::array<float, 9> macro{};   // the MOD MATRIX's first nine, -1 .. 1 (chownMacroName)
};
constexpr int ChownMacros = 9;
const char *chownMacroName(int m);
constexpr int ChownRate = 44100, ChownBlock = 1024;   // Stria's sample rate and control period
void chownWarm();   // builds the shared tables (once; never on the audio thread)
struct ChownVoiceImpl;
class ChownVoice {
public:
  ChownVoice();
  ~ChownVoice();
  ChownVoice(const ChownVoice &) = delete;
  ChownVoice &operator=(const ChownVoice &) = delete;
  // From silence. stagger (frames, 0 .. ChownBlock - 1): the first period comes that much later, so voices of
  // several tracks compute their periods in different blocks.
  void reset(uint32_t seed, int stagger = 0);
  // n stereo frames, interleaved, at Stria's own output level (after its master stage).
  void render(const ChownPatch &, const ChownCtx &, float *out, int n);
  const ChownView &view() const;
  bool quiet() const;   // nothing sounding and every tail gone
private:
  ChownVoiceImpl *impl;
};
} // namespace amalthea
