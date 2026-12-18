#pragma once
// HUMUS (docs/HUMUS.md): drolo FX's Kanopi dual granular looper as a GRANOLA source. Two loopers, each up to a minute
// of stereo, each with its own LOOP and STOP footswitch, overdub FADE, DIRECT and LOOP levels, SPEED (eight steps from
// four times backwards to four times forwards), a SLICE (LENGTH and START within the loop) and one of five effects
// (STRETCH, FILTER, LOFI, REVERB, PITCH) on the loop, on the direct signal or on both. Either looper can record the
// other's output. LINK joins the footswitches, the controls or both (looper 1 leads); WAIT holds a footswitch press
// until the loop comes round, so the two lock together; SYNC snaps a recording to GRANOLA's beats and counts the slice
// in beats. In GRANOLA each looper hears an INPUT (another track) and may hold a SAMPLE in place of a recording.
//
// The values are the pedal's knobs and buttons (0 .. 1, choices whole), a looper's from KvLooper + looper * values.
#include <array>
#include <cstdint>
#include <string>
namespace amalthea {

constexpr int HumusLoopers = 2;
constexpr int HumusMaxCells = 8;                 // a panel's cells at most
constexpr int HumusSeconds = 60;                 // a loop's longest
constexpr int HumusRate = 44100;
constexpr int HumusFrames = HumusSeconds * HumusRate;
constexpr int HumusPeaks = 96;                   // a loop's picture, columns

enum HumusLooperValue : int {
  KlFade, KlDirect, KlLoop, KlSpeed, KlSpeedOn, KlLength, KlStart, KlSliceOn,   // the knobs and the SPEED and SLICE buttons
  KlFxOn, KlEffect, KlFx1, KlFx2, KlLoopFx, KlDirectFx, KlDryStretch,           // the effect, its two controls and where it is
  KlOther, KlOut,                                                                // records the other looper; its outputs
  HumusLooperValues
};
enum HumusValue : int {
  KvLooper = 0,
  KvLink = KvLooper + HumusLoopers * HumusLooperValues, KvWait, KvSync, KvSpread, KvTails,
  HumusValues
};
constexpr int humusLooper(int looper, int value) { return KvLooper + looper * HumusLooperValues + value; }
constexpr int humusLooperOf(int value) { return value >= KvLooper && value < KvLink ? (value - KvLooper) / HumusLooperValues : -1; }
constexpr int humusRole(int value) { return value >= KvLooper && value < KvLink ? (value - KvLooper) % HumusLooperValues : -1; }

constexpr int HumusSpeeds = 8;                   // -4, -2, -1, -1/2, 1/2, 1, 2, 4 (the knob from left to right)
constexpr int HumusSpeedOne = 5;
enum HumusEffect : int { KeStretch, KeFilter, KeLofi, KeReverb, KePitch, HumusEffects };
enum HumusOut : int { KoBoth, KoOne, KoTwo, HumusOuts };
enum HumusLink : int { KkOff, KkFeet, KkControls, KkBoth, HumusLinks };
constexpr int HumusPitches = 7;                  // -2 oct, -1 oct, -5th, detune, +5th, +1 oct, +2 oct

// The panels of the track page, in order.
enum HumusPanel : int { KpLooper1, KpEffect1, KpLooper2, KpEffect2, KpRouting, KpSetup, HumusPanels };

struct HumusPatch {
  std::array<float, HumusValues> v{};
  int16_t recipe = -1;   // the recipe it was drawn from (-1: none)
  int choice(int value) const { return int(v[size_t(value)] + .5f); }
  bool operator==(const HumusPatch &o) const { return v == o.v && recipe == o.recipe; }
  bool operator!=(const HumusPatch &o) const { return !(*this == o); }
};
void humusDefaults(HumusPatch &);
void humusCheck(HumusPatch &);

int humusSteps(int value);              // its choices (0: continuous)
std::string humusValueName(const HumusPatch &, int value);   // the panel's names (an effect's controls by the effect)
std::string humusValueText(const HumusPatch &, int value);
float humusBar(const HumusPatch &, int value);
void humusStep(HumusPatch &, int value, int dir, bool coarse);
const char *humusPanelName(int panel);
int humusPanelCells(int panel, int *list);
int humusPanelOf(int value);
int humusPanelLooper(int panel);        // the looper a panel's footswitches play (ROUTING and SETUP: looper 1)
const char *humusEffectName(int effect);

// The mappings.
float humusSpeed(int step);             // -4 .. 4
float humusLevel(float v);              // DIRECT and LOOP: unity at noon, +6 dB at the top
float humusFade(float v);               // what an overdub pass keeps of the loop under it
float humusStretchRate(float v);        // STRETCH: noon 1x, slower to the left (a standstill at the end), faster to the right
int humusPitchStep(float v);
float humusPitchSemis(int step);

// The RECIPEs, in families named for what they do (humus_recipes.inc). A draw keeps LINK, WAIT and SYNC: they are how
// the performer plays it.
int humusRecipes();
void humusRecipe(HumusPatch &, int k);
std::string humusRecipeName(int k);     // "MIRROR / ..." ("HUMUS": none)
int humusFamilies();
const char *humusFamilyName(int family);
int humusFamilyOf(const HumusPatch &);
int humusFamilyNext(int family, int dir);
constexpr float HumusMove = .03f;
void humusDraw(HumusPatch &, int family, uint32_t seed, float move);
void humusVary(HumusPatch &, uint32_t seed, float amount);
void humusDrawPart(HumusPatch &, int panel, uint32_t seed);

constexpr int HumusMacros = 9;          // the MOD MATRIX's first nine
const char *humusMacroName(int m);
int humusMacroOf(int value);            // the macro that moves a value (-1: none)

// The footswitches: each press counts (the audio acts on a count that changed). LOOP records, closes the loop, overdubs
// and plays again; STOP stops; CLEAR (STOP held on the pedal) empties the looper.
struct HumusFeet {
  std::array<uint16_t, HumusLoopers> loop{}, stop{}, clear{};
  bool operator==(const HumusFeet &o) const { return loop == o.loop && stop == o.stop && clear == o.clear; }
  bool operator!=(const HumusFeet &o) const { return !(*this == o); }
};
enum HumusState : uint8_t { KsEmpty, KsRecording, KsPlaying, KsOverdub, KsStopped };
struct HumusLooperView {
  uint8_t state = KsEmpty;
  bool pending = false, sample = false, fx = false;   // a press waiting for the loop's start; the loop is a SAMPLE; its effect heard
  float seconds = 0, at = 0, start = 0, slice = 1;    // the loop's length; the head, the slice's start and length (0 .. 1 of it)
  float level = 0;                                    // what comes out, 0 .. 1
  std::array<float, HumusPeaks> peaks{};
};
struct HumusView {
  std::array<HumusLooperView, HumusLoopers> looper{};
  std::array<float, HumusValues> knob{};   // each value where it is now (its macros in it)
  uint32_t serial = 0;
};
struct HumusCtx {
  std::array<const float *, HumusLoopers> in{};   // what each looper hears, stereo interleaved (null: nothing)
  std::array<const int16_t *, HumusLoopers> sample{};std::array<int, HumusLoopers> sampleFrames{};   // a SAMPLE for each (44.1 kHz stereo)
  bool running = true;          // stopped: the loopers wait where they are; a reverb rings out
  double tempo = 120;           // SYNC's beat
  float ratio = 1;              // TUNE, FINE and OCTAVE on both speeds
  std::array<float, HumusMacros> macro{};
  HumusFeet feet{};
};

// The loops' memory: two minutes of stereo and the direct signal's rings, made off the audio thread (granola_dsp.cpp) and only touched by the voice.
struct HumusTape {
  int16_t *buf[HumusLoopers]{};   // each looper's loop, a minute of stereo
  float *ring[HumusLoopers]{};     // each looper's direct signal, the last 1.5 s (STRETCH on it)
  HumusTape();
  ~HumusTape();
  HumusTape(const HumusTape &) = delete;
  HumusTape &operator=(const HumusTape &) = delete;
};

class HumusVoice {
public:
  HumusVoice();
  ~HumusVoice();
  HumusVoice(const HumusVoice &) = delete;
  HumusVoice &operator=(const HumusVoice &) = delete;
  void reset(HumusTape *);            // the loopers empty, on this tape (null: silent)
  HumusTape *tape() const;
  void render(const HumusPatch &, const HumusCtx &, float *out, int n);   // n stereo frames at 44.1 kHz (written)
  const HumusView &view() const;
private:
  struct Impl;
  Impl *impl;
};
} // namespace amalthea
