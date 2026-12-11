#pragma once
// ATOMSMASH (docs/ATOMSMASH.md): our recreation of one generator of IMAL's GlitchScaper, as a GRANOLA source. A two-layer
// Euclidean sequencer fires five envelopes per pulse; they gate a tone, noise or tape source, bend its pitch and drive
// a glitch, a comb and a filter; a chorus and a phaser follow. Its echo and reverb are left out (the track's DELAY and
// REVERB sends stand for them). The patch holds GlitchScaper's own values (0 .. 127, or a choice), in its own order,
// so a factory preset's generator is a patch as it is.
#include <array>
#include <cstdint>
#include <string>
namespace amalthea {

// GlitchScaper's 38 values for a generator, in its order. MUTE, ECHO, ECHO TIME, SPACE and REFLECTIONS are kept (a
// factory channel holds them; the make draws them) but not played: ECHO and SPACE set the track's sends instead.
enum AtomValue : int {
  AvMute, AvLevel, AvPan, AvPlay, AvBeats, AvSteps, AvPulses, AvShift, AvOver, AvOverPulses, AvOverShift, AvAutoshift,
  AvSource, AvType, AvFreq, AvRange, AvFreqMod, AvGlitch, AvComb, AvFilter, AvFilterRange, AvResonance,
  AvEcho, AvEchoTime, AvSpace, AvReflections, AvPhaser, AvChorus,
  AvGateAt, AvGateShape, AvPitchAt, AvPitchShape, AvGlitchAt, AvGlitchShape, AvCombAt, AvCombShape, AvFilterAt, AvFilterShape,
  AtomValues
};
enum AtomSourceKind : int { AsrTone, AsrNoise, AsrLoop, AsrStream, AtomSources };   // LOOP and STREAM read the track's TAPE
enum AtomPlayMode : int { AtpSequence, AtpStep, AtpLock, AtomPlayModes };
constexpr int AtomEnvelopes = 5, AtomShapes = 12, AtomWaves = 12, AtomNoises = 12;
// How a value is shown and stepped: its choices (0: continuous 0 .. 127).
int atomSteps(int value);
const char *atomValueName(int value);
std::string atomValueText(const struct AtomPatch &, int value);   // as GlitchScaper counts it ("16", "1/2", "+30", "C")
float atomBar(const struct AtomPatch &, int value);               // 0 .. 1
bool atomCentred(int value);   // its bar grows from the middle (LEVEL, PAN, the shifts)
void atomStep(struct AtomPatch &, int value, int dir);           // one click of LEFT / RIGHT: the next count it plays
const char *atomSourceName(int source);
const char *atomShapeName(int shape);
// An envelope's level at phase p (0 .. 1) of its step, for change point c (0 .. 1): GlitchScaper's twelve shapes.
float atomShape(int shape, float c, float p);

// The MAKE options (GlitchScaper's buttons under MAKE SEQUENCE and MAKE TONE), three choices each.
enum AtomOption : int { AoRate, AoLength, AoCount, AoPitch, AoTone, AoEffects, AtomOptions };
const char *atomOptionName(int option);
const char *atomOptionText(int option, int choice);
// The modes of a make: GUIDED (by the options), MINIMAL (a small change of what is there), RANDOM (anything).
enum AtomMakeMode : int { AmGuided, AmMinimal, AmRandom };

struct AtomPatch {
  std::array<uint8_t, AtomValues> v{};
  std::array<uint8_t, AtomOptions> option{{1, 1, 0, 1, 1, 0}};   // REGULAR MEDIUM POWER, MIDDLE ROUGH FLAT
  int16_t recipe = -1;   // the factory channel it was taken from (-1: made here)
  bool operator==(const AtomPatch &o) const { return v == o.v && option == o.option && recipe == o.recipe; }
  bool operator!=(const AtomPatch &o) const { return !(*this == o); }
};
void atomCheck(AtomPatch &);   // every value into its range

// MAKE SEQUENCE and MAKE TONE, as GlitchScaper makes them (deterministic for a seed). A tone is made for the
// sequence the patch holds, at `tempo`. `others` (optional): the other ATOMSMASH tracks, so no two sequences are the same.
void atomMakeSequence(AtomPatch &, int mode, uint32_t seed, const AtomPatch *const *others = nullptr, int count = 0);
void atomMakeTone(AtomPatch &, int mode, uint32_t seed, double tempo);
// The track's sends GlitchScaper's ECHO and SPACE stand for (0 .. 1).
float atomDelaySend(const AtomPatch &);
float atomReverbSend(const AtomPatch &);

// GlitchScaper's factory channels, every one (`raw`: its place among them; a patch's `recipe` holds it).
int atomFactoryCount();
void atomFactory(AtomPatch &, int raw);
std::string atomRecipeName(int raw);   // "CLASSIC BEATS 01 / 3" ("ATOMSMASH": none)
// The RECIPEs: the factory channels that play on their own as one channel (k: 0 .. atomRecipes() - 1), in FAMILIES (a
// factory preset's channels; CLASSIC BEATS one family).
int atomRecipes();
int atomRecipeRaw(int k);
int atomRecipeOf(int raw);           // -1: not a recipe
std::string atomRecipeTitle(int k);
void atomRecipe(AtomPatch &, int k);   // as it is (its LEVEL raised where it was only ever a quiet layer)
int atomFamilies();
const char *atomFamilyName(int family);
int atomFamilyOf(const AtomPatch &);   // -1: none
int atomFamilySize(int family);
int atomFamilyMember(int family, int i);   // its i-th recipe (k)
// A whole patch from a recipe of `family` (-1: any), its continuous values moved by up to `move` (0 .. 1) of their range:
// a little for a new patch (SHIFT + X), more for a variation's target. The sequence counts, choices and shapes stay.
void atomDraw(AtomPatch &, int family, uint32_t seed, float move);
// Part of a patch drawn anew from its family's recipes (X held on a panel): 1 the sequence, 2 the sound, 4 the glitch.
void atomDrawPart(AtomPatch &, int parts, uint32_t seed);
// FUNC + X: a variation inside the family. A draw of the same family, the patch moved part of the way towards it
// (`amount` 0 .. 1: values by that share, each choice taken over with that chance).
void atomVary(AtomPatch &, uint32_t seed, float amount);

// The sequencer as the screen draws it: the first layer's steps and pulses, the second's, where it is.
struct AtomView {
  int steps = 1, over = 1, step = -1, overStep = -1;
  uint64_t pulses = 0, overPulses = 0;   // bit k: step k is a pulse (the second layer as the current first step plays it)
  std::array<float, AtomEnvelopes> env{};   // each envelope now, 0 .. 1
  float freq = 0;       // the tone's frequency now (Hz; the speed for noise and tape)
  float level = 0;      // its output
  uint32_t serial = 0;  // 0: never played
};

// One generator's sound. render() writes n (at most 512) stereo frames, interleaved, at GlitchScaper's level.
// `beat` is the shared clock at the first frame (beats since the ATOMSMASH tracks started), `tempo` its pace.
// Stopped (running false), the step that sounds plays to its end; then it is silent.
struct AtomCtx {
  double beat = 0, tempo = 120;
  bool running = false;        // stopped: no new pulses; what sounds rings out
  int transpose = 0;           // semitones (OCTAVE and TUNE)
  std::array<float, 9> macro{};   // the MOD MATRIX's first nine, -1 .. 1 (atomMacroName)
  const int16_t *tape = nullptr;int tapeFrames = 0;   // the track's sample (interleaved stereo, 44.1 kHz), for LOOP and STREAM
};
AtomView atomPattern(const AtomPatch &);   // the sequence as the patch holds it (no step playing; the first step's second layer)
const char *atomMacroName(int m);
constexpr int AtomMacros = 9;
constexpr int AtomRate = 44100;   // GlitchScaper's engine rate, and GRANOLA's
void atomWarm();                  // builds the shared noises (once; never on the audio thread)
struct AtomVoiceImpl;
class AtomVoice {
public:
  AtomVoice();
  ~AtomVoice();
  AtomVoice(const AtomVoice &) = delete;
  AtomVoice &operator=(const AtomVoice &) = delete;
  void reset(uint32_t seed);
  void render(const AtomPatch &, const AtomCtx &, float *out, int n);
  const AtomView &view() const;
private:
  AtomVoiceImpl *impl;
};
} // namespace amalthea
