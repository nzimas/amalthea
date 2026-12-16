#pragma once
// LYRA (docs/LYRA.md): SOMA Laboratory's LYRA-8 organismic synthesizer as a GRANOLA source. Eight voices in four pairs
// (12, 34, 56, 78) on two sides (1234, 5678), each voice a relaxation oscillator whose envelope is part of it: the
// envelope opens its level, bends its pitch a little and shapes its wave. Each voice has a sensor of two contacts; a
// finger between them closes the circuit through the skin, and the skin's conductance charges the envelope: a light
// touch opens it slowly and only partly, a firm one at once. Every finger on the instrument is joined through the body,
// so what one finger touches changes what the others give. The pairs frequency-modulate one another (or are moved by
// the HYPER LFO, or by the whole output with TOTAL FB); after them the MOD DELAY's two lines with cross-feedback, then
// the DISTORTION. All of it in lyra_dsp.cpp, solved sample by sample: nothing here is a recording.
//
// The values are the panel's knobs and switches as they turn (0 .. 1, switches whole), the two hands that play the
// sensors (as GARDEN's hands play its strings), and ours: SKIN, IN KEY and INPUT.
#include <array>
#include <cstdint>
#include <string>
namespace amalthea {

constexpr int LyraVoices = 8, LyraPairs = 4, LyraSides = 2, LyraHands = 2, LyraFingers = 4;   // fingers: each hand's at most
constexpr int LyraMaxCells = 8;   // a panel's cells at most

// A hand's values, from LvHand + hand * LyraHandValues.
enum LyraHandValue : int { LhPlate, LhReach, LhGesture, LhPressure, LhPlace, LhRate, LhSync, LhChance, LyraHandValues };
// A pair's, from LvPair + pair * LyraPairValues.
enum LyraPairValue : int { LpMod, LpSharp, LpSource, LpFast, LyraPairValues };
enum LyraValue : int {
  LvHand = 0,
  LvTune = LvHand + LyraHands * LyraHandValues,        // TUNE 1 .. 8
  LvPair = LvTune + LyraVoices,                         // MOD, SHARP, the FM source switch, FAST of 12, 34, 56, 78
  LvPitch = LvPair + LyraPairs * LyraPairValues,        // PITCH 1234, 5678
  LvHold = LvPitch + LyraSides,                         // HOLD 1234, 5678
  LvStructure = LvHold + LyraSides, LvTotalFb, LvVibrato,   // the 34>56 78>12 switch, TOTAL FB, VIBRATO
  LvFreqA, LvFreqB, LvAndOr, LvLink,                    // the HYPER LFO
  LvTime1, LvTime2, LvMod1, LvMod2, LvSelf, LvWave, LvFeedback, LvDelayMix,   // the MOD DELAY
  LvDrive, LvDistMix, LvVolume,                         // the DISTORTION
  LvSkin, LvKey, LvInput,                               // ours: how moist the skin, TUNE in GRANOLA's key, what is fed
  LyraValues
};
constexpr int lyraHand(int hand, int value) { return LvHand + hand * LyraHandValues + value; }
constexpr int lyraPair(int pair, int value) { return LvPair + pair * LyraPairValues + value; }
// The FM source switch: up the partner pair, centre off, down the LFO (or the output, TOTAL FB up).
enum LyraSource : int { LsVoices, LsOff, LsLfo, LyraSources };
// How a hand plays: fingers resting and breathing, fast light strokes, taps, a roll across its plates, a slow swell, a
// finger sliding from plate to plate, chords, a graze that barely touches.
enum LyraGesture : int { LgRest, LgStroke, LgTap, LgRoll, LgSwell, LgSlide, LgChord, LgGraze, LyraGestures };
constexpr int LyraSyncs = 14;

// The panels of the track page, in order.
enum LyraPanel : int { LyHand1, LyHand2, LyVoicesL, LyPairsL, LyVoicesR, LyPairsR, LyLfo, LyDelay, LyOut, LyraPanels };

struct LyraPatch {
  std::array<float, LyraValues> v{};
  int16_t recipe = -1;   // the recipe it was drawn from (-1: none)
  int choice(int value) const { return int(v[size_t(value)] + .5f); }
  int plate(int hand) const { return choice(lyraHand(hand, LhPlate)) - 1; }   // the hand's first plate: -1 lifted, 0 .. 7
  bool operator==(const LyraPatch &o) const { return v == o.v && recipe == o.recipe; }
  bool operator!=(const LyraPatch &o) const { return !(*this == o); }
};
void lyraDefaults(LyraPatch &);
void lyraCheck(LyraPatch &);           // every value into its range, every choice whole

int lyraSteps(int value);              // its choices (0: continuous)
std::string lyraValueName(int value);  // the panel's names: TUNE 1, MOD 12, SHARP 34, FAST 56, HOLD 1234 ...
std::string lyraValueText(const LyraPatch &, int value);
float lyraBar(const LyraPatch &, int value);   // 0 .. 1
void lyraStep(LyraPatch &, int value, int dir, bool coarse);
const char *lyraPanelName(int panel);
int lyraPanelCells(int panel, int *list);   // its values, in order (at most LyraMaxCells)
int lyraPanelOf(int value);
const char *lyraGestureName(int gesture);

// The panel's mappings.
float lyraVoiceHz(int voice, float tune, float pitch);   // TUNE (seven octaves) and PITCH (-3.4 .. +.6 octaves, .85 as tuned)
float lyraLfoHz(float v);              // FREQ A / B: .03 .. 60 Hz
float lyraDelaySeconds(float v);       // TIME: 5 ms .. 1.2 s
float lyraRateHz(float v);             // a hand's RATE, SYNC off: .05 .. 12 Hz
double lyraSyncBars(float v);          // SYNC on: a cycle's length in bars

// The RECIPEs, in families named for how they sound (lyra_recipes.inc, from tools/lyra_recipes.py).
int lyraRecipes();
void lyraRecipe(LyraPatch &, int k);
std::string lyraRecipeName(int k);     // "ORGAN / ..." ("LYRA": none)
int lyraFamilies();
const char *lyraFamilyName(int family);
int lyraFamilyOf(const LyraPatch &);   // -1: none
int lyraFamilyNext(int family, int dir);
constexpr float LyraMove = .03f;       // how far a draw moves its recipe's knobs
void lyraDraw(LyraPatch &, int family, uint32_t seed, float move);   // INPUT kept
void lyraVary(LyraPatch &, uint32_t seed, float amount);            // FUNC + X: a variation in its family
void lyraDrawPart(LyraPatch &, int panel, uint32_t seed);           // X held: that panel from its family

constexpr int LyraMacros = 9;          // the MOD MATRIX's first nine
const char *lyraMacroName(int m);
int lyraMacroOf(int value);            // the macro that moves a value (-1: none)

// The Brick Pro's left stick with SHIFT: the player's own finger over the eight plates. Across, the plate under it (in
// the gap between two, the edges of both); pushed up, how much of the finger presses on it; let go, it lifts. The click
// latches the finger where it is, pressing as it pressed (a weight left on the plate), and the next click lifts it.
struct LyraStick {
  bool on = false;
  float x = 0, y = 0;       // -1 .. 1
  uint32_t latches = 0;     // counts the clicks
  bool operator==(const LyraStick &o) const { return on == o.on && x == o.x && y == o.y && latches == o.latches; }
  bool operator!=(const LyraStick &o) const { return !(*this == o); }
};

struct LyraView {
  std::array<float, LyraVoices> env{};     // each voice's envelope now, 0 .. 1
  std::array<float, LyraVoices> skin{};    // how much skin is on each sensor now, 0 .. 1
  std::array<float, LyraValues> knob{};    // each value where it is now (its macros in it)
  std::array<float, LyraHands + 1> at{};   // where each hand's busiest finger is, in plates (-1: lifted; the third: the stick's)
  float lfo = 0, delay = 0, out = 0;       // the HYPER LFO's light (-1 .. 1), the delay's level, the output's (0 .. 1)
  uint32_t serial = 0;
};
struct LyraCtx {
  const float *in = nullptr;   // stereo, interleaved: EXT IN, mixed with the voices into the delay and distortion (null: nothing fed)
  double tempo = 120, seconds = 0;   // the clock a synced hand keeps
  bool running = true;         // stopped: the hands lift and HOLD lets go; the envelopes and the delay ring out
  float transpose = 0;         // semitones
  int root = 0;uint16_t scaleMask = 0;   // IN KEY's key
  std::array<float, LyraMacros> macro{};
  LyraStick stick{};
};

class LyraVoice {
public:
  LyraVoice();
  ~LyraVoice();
  LyraVoice(const LyraVoice &) = delete;
  LyraVoice &operator=(const LyraVoice &) = delete;
  void reset(uint32_t seed);
  void render(const LyraPatch &, const LyraCtx &, float *out, int n);   // n stereo frames at 44.1 kHz (written)
  const LyraView &view() const;
private:
  struct Impl;
  Impl *impl;
};
} // namespace amalthea
