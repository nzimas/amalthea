#pragma once
// GARDEN (docs/GARDEN.md): a string garden as a GRANOLA source, our own version of the idea behind Folktek's Resonant
// Garden. Four sprouts of five short metal strings, a contact microphone under each, played by two hands that pluck,
// strum, tap, rub, bow, scrape or knock. What the microphones hear goes through a preamplifier into three small
// effect processors (LEFT, MIDDLE, RIGHT), seven programs each, chained or side by side. Each processor runs on its own
// CLOCK: slowed, its delays grow and its sound grows coarse. The strings are a model solved sample by sample
// (garden_dsp.cpp), the processors our own programs: nothing here is a recording.
#include <array>
#include <cstdint>
#include <string>
namespace amalthea {

constexpr int GardenSprouts = 4, GardenStringsPer = 5, GardenStrings = GardenSprouts * GardenStringsPer;
constexpr int GardenHands = 2, GardenEffects = 3, GardenPrograms = 7;

// A hand's values, in this order, from GvHand + hand * GardenHandValues.
enum GardenHandValue : int { GhSprout, GhGesture, GhForce, GhPlace, GhSpread, GhRate, GhSync, GhChance, GardenHandValues };
// An effect's, from GvEffect + effect * GardenEffectValues.
enum GardenEffectValue : int { GeProgram, GeX, GeY, GeSift, GeMix, GeClock, GeLevel, GardenEffectValues };
enum GardenValue : int {
  GvHand = 0,
  // STRINGS
  GvTuning = GvHand + GardenHands * GardenHandValues, GvTension, GvScatter, GvDamp, GvMetal, GvSympathy, GvBody, GvMic,
  // LEFT, MIDDLE, RIGHT
  GvEffect,
  // ROUTING
  GvRoute = GvEffect + GardenEffects * GardenEffectValues, GvFollow, GvDepth, GvInput,
  GardenValues
};
constexpr int gardenHand(int hand, int value) { return GvHand + hand * GardenHandValues + value; }
constexpr int gardenEffect(int effect, int value) { return GvEffect + effect * GardenEffectValues + value; }
enum GardenGesture : int { GgPluck, GgStrum, GgTap, GgRub, GgBow, GgScrape, GgKnock, GardenGestures };
enum GardenRoute : int { GrParallel, GrTwoOne, GrOneTwo, GrSeries, GardenRoutes };   // L>M + R, L + M>R, L>M>R
enum GardenFollow : int { GfwOff, GfwX, GfwY, GfwSift, GfwMix, GardenFollows };
constexpr int GardenSyncs = 14;

struct GardenPatch {
  std::array<float, GardenValues> v{};
  int16_t recipe = -1;   // the recipe it was drawn from (-1: none)
  int choice(int value) const { return int(v[size_t(value)] + .5f); }
  int sprout(int hand) const { return choice(gardenHand(hand, GhSprout)) - 1; }   // -1 lifted, 0 .. 3
  int program(int effect) const { return choice(gardenEffect(effect, GeProgram)); }
  bool operator==(const GardenPatch &o) const { return v == o.v && recipe == o.recipe; }
  bool operator!=(const GardenPatch &o) const { return !(*this == o); }
};
void gardenDefaults(GardenPatch &);
void gardenCheck(GardenPatch &);       // every value into its range, every choice whole

int gardenSteps(int value);            // its choices (0: continuous)
std::string gardenValueName(int value);
std::string gardenValueText(const GardenPatch &, int value);
float gardenBar(const GardenPatch &, int value);   // 0 .. 1
void gardenStep(GardenPatch &, int value, int dir, bool coarse);
const char *gardenGestureName(int gesture);
const char *gardenProgramName(int effect, int program);   // LEFT and RIGHT share their seven, MIDDLE has its own
const char *gardenEffectName(int effect);                 // "LEFT", "MIDDLE", "RIGHT"
const char *gardenRouteName(int route);
float gardenRateHz(float v);           // SYNC off: .1 .. 20 Hz
double gardenSyncBars(float v);        // SYNC on: a cycle's length in bars
float gardenClockHz(float v);          // an effect's CLOCK: about 5 to 46 kHz (32768 at .85)

// The RECIPEs, in families named for how they sound (garden_recipes.inc).
int gardenRecipes();
void gardenRecipe(GardenPatch &, int k);
std::string gardenRecipeName(int k);   // "CHOIR / ..." ("GARDEN": none)
int gardenFamilies();
const char *gardenFamilyName(int family);
int gardenFamilyOf(const GardenPatch &);   // -1: none
int gardenFamilyNext(int family, int dir);
constexpr float GardenMove = .03f;     // how far a draw moves its recipe's knobs
void gardenDraw(GardenPatch &, int family, uint32_t seed, float move);
void gardenVary(GardenPatch &, uint32_t seed, float amount);   // FUNC + X: a variation in its family (INPUT kept)
// X held on a panel: that part from its family's recipes (GardenPanel's order: the hands, the strings, an effect, the routing).
void gardenDrawPart(GardenPatch &, int part, uint32_t seed);
enum GardenPanel : int { GpHand1, GpHand2, GpStrings, GpLeft, GpMiddle, GpRight, GpRouting, GardenPanels };

constexpr int GardenMacros = 9;        // the MOD MATRIX's first nine
const char *gardenMacroName(int m);
int gardenMacroOf(int value);          // the macro that moves a value (-1: none)

// The Brick Pro's left stick with SHIFT: a third hand, the player's. X across the twenty strings (each one crossed is
// plucked, as hard as the hand moves), pushed up a bow on the string under it, down the palm damping its sprout. The
// click knocks the box.
struct GardenStick {
  bool on = false;
  float x = 0, y = 0;     // -1 .. 1
  uint32_t knocks = 0;    // counts the clicks
  bool operator==(const GardenStick &o) const { return on == o.on && x == o.x && y == o.y && knocks == o.knocks; }
  bool operator!=(const GardenStick &o) const { return !(*this == o); }
};

constexpr int GardenScope = 96;
struct GardenView {
  std::array<float, GardenStrings> string{};   // each string's motion now, 0 .. 1
  std::array<float, GardenSprouts> mic{};      // each microphone's level, 0 .. 1
  std::array<float, GardenEffects> effect{};   // each processor's output level, 0 .. 1
  std::array<float, GardenEffects> clip{};     // its input near clipping (the peak light), 0 .. 1
  std::array<float, GardenHands + 1> hand{};   // each hand's force now (the third: the stick's)
  std::array<int8_t, GardenHands + 1> at{};    // the string each hand is on (-1: lifted)
  std::array<float, GardenScope> left{}, right{};
  uint32_t serial = 0;
};
struct GardenCtx {
  const float *in = nullptr;   // stereo, interleaved: into the first processor (null: nothing fed)
  double tempo = 120, seconds = 0;
  bool running = true;         // stopped: the hands lift; what rings rings out
  float transpose = 0;         // semitones
  int root = 0;uint16_t scaleMask = 0;   // TUNING KEY's key
  std::array<float, GardenMacros> macro{};
  GardenStick stick{};
};

class GardenVoice {
public:
  GardenVoice();
  ~GardenVoice();
  GardenVoice(const GardenVoice &) = delete;
  GardenVoice &operator=(const GardenVoice &) = delete;
  void reset(uint32_t seed);
  void render(const GardenPatch &, const GardenCtx &, float *out, int n);   // n stereo frames at 44.1 kHz (written)
  const GardenView &view() const;
private:
  struct Impl;
  Impl *impl;
};
} // namespace amalthea
