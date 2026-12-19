#pragma once
// AUDREY (docs/AUDREY.md): Infrasonic Audio and Synthux Academy's Audrey II feedback drone as a GRANOLA source, ported
// from its firmware (MIT; third_party/audrey). A Karplus-Strong string is fed a constant, inaudible noise; its output
// goes through a soft clipper, a low pass and a high pass, a reverb, and a short delay (BODY) back into the string.
// Nothing sounds until FEEDBACK lifts the loop past unity. After the loop, a tape echo whose REPEATS go past unity.
// audrey_dsp.cpp is the firmware's engine and the DaisySP pieces it uses, line for line; the values here are its
// knobs, as the panel's potentiometers read them (0 .. 1), mapped as its controls map them.
#include <array>
#include <cstdint>
#include <string>
namespace amalthea {

enum AudreyValue : int {
  AvFrequency, AvFeedback, AvBody, AvLowpass, AvHighpass,   // the loop
  AvDryWet, AvDecay,                                         // the reverb
  AvMix, AvTime, AvRepeats, AvHalf,                          // the delay (MIX: its send; HALF: the !! switch)
  AvVolume,                                                  // the output
  AvKey, AvInput,                                            // ours: FREQUENCY in GRANOLA's key; what is fed, how loud
  AudreyValues
};
enum AudreyPanel : int { ApLoop, ApReverb, ApDelay, ApOut, AudreyPanels };

struct AudreyPatch {
  std::array<float, AudreyValues> v{};
  int16_t recipe = -1;   // the recipe it was drawn from (-1: none)
  int choice(int value) const { return int(v[size_t(value)] + .5f); }
  bool operator==(const AudreyPatch &o) const { return v == o.v && recipe == o.recipe; }
  bool operator!=(const AudreyPatch &o) const { return !(*this == o); }
};
void audreyDefaults(AudreyPatch &);
void audreyCheck(AudreyPatch &);       // every value into its range, every choice whole

int audreySteps(int value);            // its choices (0: continuous)
std::string audreyValueName(int value);   // the panel's names: FREQUENCY, FEEDBACK, BODY, LOWPASS ...
std::string audreyValueText(const AudreyPatch &, int value);
float audreyBar(const AudreyPatch &, int value);   // 0 .. 1
void audreyStep(AudreyPatch &, int value, int dir, bool coarse);
const char *audreyPanelName(int panel);   // LOOP, REVERB, DELAY, OUT
int audreyPanelBeside(int panel, int dx, int dy);   // the one that way on the face (itself at an edge)
int audreyPanelCells(int panel, int *list);   // its values, in order (at most six)

// The firmware's mappings, from a knob's place (0 .. 1) to what the engine is set to.
float audreyNote(float v);             // FREQUENCY: MIDI note 16 .. 72
float audreyFeedbackDb(float v);       // -60 .. +12 dB
float audreyBodySeconds(float v);      // .001 .. .1 s (exponential)
float audreyLowpassHz(float v);        // 100 .. 18000 Hz (logarithmic)
float audreyHighpassHz(float v);       // 10 .. 4000 Hz (logarithmic)
float audreyDecay(float v);            // the reverb's feedback, .2 .. 1 (the anti-exponential curve)
float audreySend(float v);             // the delay's send, 0 .. 1 (exponential)
float audreyTimeSeconds(float v, bool half);   // .05 .. 5 s (exponential; !!: the knob halved)
float audreyRepeats(float v);          // the delay's feedback, 0 .. 1.5
float audreyVolume(float v);           // 0 .. 1 (exponential)

// The RECIPEs, in families named for how they sound (audrey_recipes.inc, from tools/audrey_recipes.py).
int audreyRecipes();
void audreyRecipe(AudreyPatch &, int k);
std::string audreyRecipeName(int k);   // "HUM / ..." ("AUDREY": none)
int audreyFamilies();
const char *audreyFamilyName(int family);
int audreyFamilyOf(const AudreyPatch &);   // -1: none
int audreyFamilyNext(int family, int dir);
constexpr float AudreyMove = .03f;     // how far a draw moves its recipe's knobs
void audreyDraw(AudreyPatch &, int family, uint32_t seed, float move);   // INPUT kept
void audreyVary(AudreyPatch &, uint32_t seed, float amount);            // FUNC + X: a variation in its family
void audreyDrawPart(AudreyPatch &, int panel, uint32_t seed);           // X held: that panel's knobs from its family

constexpr int AudreyMacros = 9;        // the MOD MATRIX's first nine
const char *audreyMacroName(int m);
int audreyMacroOf(int value);          // the macro that moves a value (-1: none)

// The Brick Pro's left stick with SHIFT: the player's hands on the two big knobs. Across, FREQUENCY bent up to an
// octave either way; up and down, FEEDBACK pushed or pulled up to 18 dB. Let go, they spring back.
struct AudreyStick {
  bool on = false;
  float x = 0, y = 0;     // -1 .. 1
  bool operator==(const AudreyStick &o) const { return on == o.on && x == o.x && y == o.y; }
  bool operator!=(const AudreyStick &o) const { return !(*this == o); }
};

struct AudreyView {
  std::array<float, AudreyValues> knob{};   // each knob where it is now (its macros, the stick and its glide in it)
  float loop = 0, echo = 0, out = 0;        // the loop's level, the delay's, what comes out (0 .. 1)
  uint32_t serial = 0;
};
struct AudreyCtx {
  const float *in = nullptr;   // stereo, interleaved: summed into the loop, as the firmware's inputs are (null: nothing fed)
  bool running = true;         // stopped: FEEDBACK falls away and what is fed closes; the reverb and the delay ring out
  float transpose = 0;         // semitones
  int root = 0;uint16_t scaleMask = 0;   // IN KEY's key
  std::array<float, AudreyMacros> macro{};
  AudreyStick stick{};
};

class AudreyVoice {
public:
  AudreyVoice();
  ~AudreyVoice();
  AudreyVoice(const AudreyVoice &) = delete;
  AudreyVoice &operator=(const AudreyVoice &) = delete;
  void reset(uint32_t seed);
  void render(const AudreyPatch &, const AudreyCtx &, float *out, int n);   // n stereo frames at 44.1 kHz (written)
  const AudreyView &view() const;
private:
  struct Impl;
  Impl *impl;
};
} // namespace amalthea
