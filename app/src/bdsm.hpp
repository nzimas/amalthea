#pragma once
// BDSM, DRUMATIC's second engine (docs/DRUMATIC.md): every row is a whole percussion synthesizer after the Body Synths
// Metal Fetishist (reference manual v2.0, settings quick-reference, Preset Book #1). A monophonic digital voice:
//
//   NOISE ─┐                                   RANDOM STEP MOD ─► PITCH / NOISE / CUTOFF (or the MOD ASSIGN)
//   OSC ───┴─ MIXER ─ FILTER (driven LP/HP) ─ RUST/CORROSION (or an effect) ─ VOLUME (asymmetric clip) ─ out
//    │PITCH ENV           │CUTOFF ENV                                           │VOLUME ENV
//    └───────────── every envelope decay-only: a 1 ms rise, an exponential fall of up to 3 s ─────────────┘
//
// The sequencer has no steps to write: a clock (TEMPO, a division of the session's sixteenths: /8 .. X8), a RANDOM
// SKIPS generator (the chance a step is skipped) and a RANDOM STEP-MODULATION generator (a value each step, scaled by
// its knob), and the STEPS looper that locks their random values into a loop of 2 .. 32 steps (OFF: they run free;
// a shorter loop throws the rest away; a longer one locks new steps as it reaches them). A skipped step holds the
// last modulation, so a cable from CLOCK to TRIGGER repeats it there instead of resting.
//
// The values are plain integers (knobs 0 .. 1000, switches an index); the voice is a fixed-size struct with no
// allocation, its coefficients worked out every 16 frames.
#include "holos.hpp"
#include "walk.h"
#include "rhythm_feel.hpp"
#include <array>
#include <cstdint>
#include <string>
namespace amalthea {

constexpr int BdsmKnob = 1000;
// The controls, in the panel's order. (Saved by number: append only.)
enum BdsmParam : int {
  BpWave,          // SAW / SQUARE
  BpPitch,         // 30 .. 1500 Hz, the lowest the oscillator plays (every modulation adds)
  BpPitchDecay,    // the pitch envelope's fall, up to 3 s
  BpPitchAmount,   // up to +600 Hz
  BpNoise,         // the mixer: OSC .. NOISE (or the INPUT a cable feeds)
  BpFilter,        // LP / HP
  BpCutoff, BpResonance,
  BpCutoffDecay, BpCutoffAmount,
  BpDecay,         // the volume envelope, up to 3 s
  BpVolume,        // the level, and how hard it clips
  BpEffect,        // MENU 1: DISTORTION, 2ND OSC, PHASER, FLANGER, CHORUS
  BpFxMode,        // CORROSION / RUST (each effect's two modes)
  BpFxAmount,      // the effect's knob
  BpFxMix,         // TRIGGER + the knob: dry .. wet
  BpSteps,         // the STEPS knob's position: OFF, 2, 4, 8, 10, 16, 32 (ALT: OFF, 3, 5, 7, 12, 18, 24)
  BpAltSteps,      // MENU 4: the alternative lengths
  BpSkips,         // RANDOM SKIPS: the chance a step is skipped
  BpModDest,       // PITCH / NOISE / CUTOFF (CUTOFF: the MOD ASSIGN's destination)
  BpModAmount,     // RANDOM STEP MOD
  BpModAssign,     // MENU 2: CUTOFF, VOLUME DECAY, PITCH AMOUNT, CUTOFF AMOUNT, VOLUME, EFFECT
  BpTempo,         // the clock: /8, /4, /2, X1, X2, X4, X8 of the session's sixteenths
  BpCable1, BpCable2,   // the patch bay: two cables
  BdsmParams
};
enum BdsmEffect : int { BeDistortion, BeSecondOsc, BePhaser, BeFlanger, BeChorus, BdsmEffects };
enum BdsmAssign : int { BaCutoff, BaDecay, BaPitchAmount, BaCutoffAmount, BaVolume, BaEffect, BdsmAssigns };
// The cables of the patch bay (outputs TRIGGER, CLOCK, STEPMOD; inputs TRIGGER, PITCH, NOISE, CUTOFF and the line
// INPUT that takes the noise's place). (Saved by number: append only.)
enum BdsmCable : int {
  BcNone, BcClockTrigger, BcClockPitch, BcClockNoise, BcClockCutoff, BcModPitch, BcModNoise, BcModCutoff,
  BcTriggerPitch, BcTriggerNoise, BcTriggerCutoff, BcClockInput, BcDeadInput, BdsmCables
};
constexpr int BdsmStepPositions = 7, BdsmTempos = 7, BdsmLoopMax = 32;
constexpr int BdsmMacros = 9;   // the MOD MATRIX's first nine destinations

struct BdsmPatch {
  std::array<int16_t, BdsmParams> v{};
  int16_t recipe = 0;
  uint32_t seed = 0;                        // the random generators' (0: never drawn)
  std::array<uint8_t, BdsmLoopMax> gen{};   // each looped step's generation: a step thrown away comes back new
};

// ---- the controls (the editor, the screens and the sessions ask)
const char *bdsmParamName(int param);
int bdsmParamSteps(int param);                  // 0: a knob (0 .. 1000); else how many choices
std::string bdsmParamText(const BdsmPatch &, int param);
float bdsmBar(const BdsmPatch &, int param);    // 0 .. 1
// One click of LEFT / RIGHT (coarse: ten). STEPS and ALT STEPS throw away the steps a shorter loop leaves out.
void bdsmStep(BdsmPatch &, int param, int dir, bool coarse = false);
void bdsmSet(BdsmPatch &, int param, int value);
int bdsmLoopLength(const BdsmPatch &);          // 0: OFF
int bdsmLength(int position, bool alt);
const char *bdsmTempoName(int tempo);
float bdsmTempoRatio(int tempo);                // steps per sixteenth: 1/8 .. 8
const char *bdsmCableName(int cable);
const char *bdsmMacroName(int macro);           // the MOD MATRIX's rows
int bdsmMacroParam(int macro);
void bdsmCheck(BdsmPatch &);                    // every value in its range (a session read)
// The panel: its sections (OSC, FILTER, VOLUME, EFFECT, SEQUENCER, PATCH), each a list of controls.
constexpr int BdsmSections = 6;
const char *bdsmSectionName(int section);
int bdsmSectionControls(int section, int *list);
int bdsmSectionOf(int param);

// ---- the recipes (after the Preset Book and the manual's suggestions) and the draws (deterministic for a seed)
int bdsmRecipes();
const char *bdsmRecipeName(int recipe);
int bdsmRecipeRole(int recipe);                 // HolosDrumRole: KICK .. PULSE
int bdsmRecipeOfRole(int role, uint32_t seed);
void bdsmDraw(BdsmPatch &, uint32_t seed, int recipe);    // a whole voice (-1: any recipe)
void bdsmDrawRhythm(BdsmPatch &, uint32_t seed, const HolosFeel * = nullptr);   // the generators anew: another rhythm, always
// DRUMATIC's FEEL: DENSITY sets SKIPS so its share of the loop's steps trigger (and no CLOCK -> TRIGGER cable);
// COMPLEXITY and RATCHETS are the player's (BdsmCtx).
void bdsmApplyFeel(BdsmPatch &, const HolosFeel &);
void bdsmVary(BdsmPatch &, uint32_t seed, float amount);  // the tone moved, the rhythm kept
// One section of the panel drawn anew (SHIFT + B held), the rest kept, within ranges that always sound; the SEQUENCER
// always another rhythm.
void bdsmDrawSection(BdsmPatch &, int section, uint32_t seed);
// The loop's steps as they stand (bit i: step i triggers), for its length (0 when OFF): what makes two rhythms the same.
uint32_t bdsmHits(const BdsmPatch &, int *length = nullptr);
// A looped step's two random values (skip, modulation), 0 .. 1.
void bdsmStepValues(const BdsmPatch &, int slot, float &skip, float &mod);

// ---- the voice
struct BdsmCtx {
  double frame = -1;                // the transport's frame at the render's start (< 0: no clock)
  float bpm = 120, swing = 0;
  int direction = 0;                // the TRACKER's walks over the loop (0 FORWARD)
  bool running = false;             // PLAY: the clock steps
  uint32_t trigger = 0;             // the TRIGGER button's serial: changed, the voice is struck
  int transpose = 0;                // TUNE, semitones
  std::array<float, BdsmMacros> macro{};   // the LFOs through the MOD MATRIX, -1 .. 1
  bool rewind = false;              // PERFORMANCE: the transport jumped back (a STUTTER, a REPEAT): its steps play again
  bool hush = false;                // GATE: the clock steps on, but no hit sounds
  float swell = 0;                  // the FEEL's: how hard hits are, by smooth noise (habits.hpp)
  float complexity = 0;             // DRUMATIC's FEEL: how often a bar plays up (rhythm_feel.hpp)
  float ratchet = 0;                // ... and how often a hit repeats (0: never; the Metal Fetishist has no ratchets)
};
struct BdsmView {
  std::array<int8_t, BdsmLoopMax> steps{};   // 0 skipped, 1 a hit, 2 a hit with the modulation high
  std::array<float, BdsmLoopMax> mod{};
  int length = 0, step = -1;
  float volume = 0, pitch = 0, cutoff = 0;   // the envelopes, 0 .. 1
  float modNow = 0, out = 0;
  float trigLed = 0, clockLed = 0;           // the two lamps
};
struct BdsmVoice {
  // n frames (any count up to 512) of mono into `out`.
  void render(const BdsmPatch &, const BdsmCtx &, float *out, int n);
  BdsmView view;
  HolosRowSignal sig;               // this render's hits and level
  // ---- state
  float envV = 0, envP = 0, envC = 0;bool rising = false;
  double phase = 0, phase2 = 0;
  float ic1 = 0, ic2 = 0;           // the filter
  float held = 0, holdPhase = 1;    // the downsampler
  float dcX = 0, dcY = 0, hard = 1, hardTo = 1;   // (hard: the swell's share of this hit)
  float ms = 0, allMs = 0, highMs = 0, lowTone = 0, trim = 1, trimNow = 1;   // the level trim
  float modRaw = 0;                 // the step modulation, held through skipped steps
  int clockPulse = 0, trigPulse = 0;
  long long lastStep = -(1LL << 62);double lastStepLen = 0;
  struct Pending { double at;float sk, md;bool repeat, led; };
  Pending pending[16];int pendingN = 0;   // a ratchet's repeats, a rush's later half
  FeelTurns turns;                        // COMPLEXITY's turn this bar
  uint32_t seenTrigger = 0;bool triggerSeen = false;
  uint32_t noise = 0x1234567u;
  float apZ[8]{};                   // the phaser
  float dl[2048]{};int dlAt = 0;    // the flanger's and chorus's line
  float fb = 0;
  AmaltheaWalk walk{};int walkDirection = -1;
  std::array<int8_t, 16> history{};std::array<float, 16> historyMod{};int historyAt = 0;   // OFF: the last steps
};
} // namespace amalthea
