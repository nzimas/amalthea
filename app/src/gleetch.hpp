#pragma once
// GLEETCH, DRUMATIC's third engine (docs/DRUMATIC.md): every row is one part of Inear Display's Ephemere (v1.6, its
// user guide and the plug-in's own code), its engine as Ephemere's is, on DRUMATIC's clock:
//
//   MOD (sine) ──FM──► CARRIER (sine) ── FILTER (LP / HP / BP / NOTCH, resonant) ── × AMP ENV ── DRIVE ── LEVEL ── out
//    ▲ └ FEED: MODE 1 the carrier's sine, MODE 2 the modulator's      ▲ PITCH ENV (DEPTH, LOOP)   ▲ ENV: the pitch
//      fed back into the modulator's pitch                            │                               envelope (+) or
//                                                                     └────────── the cutoff ─────── the amp's (-)
//
// Ephemere's RANDOM ranges: under every knob that has one, a range (-100 .. +100 %) that moves the knob on each hit,
// upward or downward by a share of the way to its end, drawn anew per hit. TRIG PROB lets a share of the hits pass,
// RANDOM VELOCITY takes some of each hit away, VELOCITY TRACK lets the accents and ghosts be heard. Ephemere has no
// sequencer; GLEETCH's is Euclidean: PULSES spread over STEPS, ROTATE, ACCENTS over the pulses, and a GLITCH layer
// (RATCHET rolls, GHOST notes, pitch JUMPs). Nothing is free: every draw of a loop's hit is keyed to the hit's place
// in the loop, so the loop (its ranges, its TRIG PROB, its glitches) repeats as it is, unless MUTATE lets each pass of
// it roll that share again. CLOCK is a note value of the session tempo.
//
// The values are plain integers (knobs 0 .. 1000, along Ephemere's own skews; switches an index); the voice is a
// fixed-size struct with no allocation.
#include "holos.hpp"
#include "walk.h"
#include "rhythm_feel.hpp"
#include <array>
#include <cstdint>
#include <string>
namespace amalthea {

constexpr int GleetchKnob = 1000;
enum GleetchFilter : int { GfltLow, GfltHigh, GfltBand, GfltNotch, GleetchFilters };
// The controls, in the panel's order (saved by number: append only).
enum GleetchParam : int {
  // OSC
  GpCarrier, GpMod,          // Hz (20 .. 3000)
  GpCarrierNote, GpModNote,  // TUNED: notes (0 .. 127)
  GpCarrierCents, GpModCents,
  GpTuned,                   // HZ / NOTE
  GpFm,                      // how far the modulator swings the carrier (up to 3 kHz)
  GpFeedback,                // the sine fed back into the modulator's pitch
  GpFeedMode,                // MODE 1: the carrier's sine; MODE 2: the modulator's
  // FILTER
  GpCutoff, GpResonance,
  GpFilterEnv,               // Ephemere's A<ENV>P: -100 (the amp envelope) .. +100 (the pitch envelope), always upward
  GpFilter,                  // LP / HP / BP / NOTCH
  // AMP ENV
  GpAttack, GpRelease, GpAttackSnap, GpReleaseSnap,
  // PITCH ENV
  GpPitchRelease, GpPitchSnap, GpPitchDepth, GpPitchLoop,
  // OUT
  GpDrive, GpLevel, GpTrigProb, GpRandomVel, GpVelTrack, GpPoly,
  // RHYTHM
  GpSteps, GpPulses, GpRotate, GpClock, GpAccents,
  // GLITCH
  GpRatchet, GpRoll, GpGhost, GpJump, GpMutate,
  GleetchParams
};
constexpr int GleetchClocks = 7, GleetchStepsMin = 2, GleetchLoopMax = 32, GleetchRolls = 4;
constexpr int GleetchMacros = 9;   // the MOD MATRIX's first nine destinations
constexpr int GleetchVoices = 4;   // POLY (MONO: one, each hit cutting the last)
// The knobs with a RANDOM range (Ephemere's, in the order it draws them).
constexpr int GleetchRanged = 16;
extern const int GleetchRangedParams[GleetchRanged];
bool gleetchHasRange(int param);

struct GleetchPatch {
  std::array<int16_t, GleetchParams> v{};
  std::array<int16_t, GleetchParams> range{};   // -1000 .. 1000 (the knobs that have one)
  int16_t recipe = 0;
  uint32_t seed = 0;   // the loop's draws (0: never drawn)
};

// ---- the controls (the editor, the screens and the sessions ask)
const char *gleetchParamName(int param);        // its whole name (CARRIER .. MUTATE)
const char *gleetchParamLabel(int param);       // its name on the panel
int gleetchParamSteps(int param);               // 0: a knob (0 .. 1000); else how many choices
bool gleetchParamCentred(int param);            // a knob whose middle is its rest (CENTS, ENV)
std::string gleetchParamText(const GleetchPatch &, int param);
std::string gleetchRangeText(const GleetchPatch &, int param);
float gleetchBar(const GleetchPatch &, int param);   // 0 .. 1
void gleetchStep(GleetchPatch &, int param, int dir, bool coarse = false);   // one click of LEFT / RIGHT (coarse: five)
void gleetchStepRange(GleetchPatch &, int param, int dir, bool coarse = false);
void gleetchSet(GleetchPatch &, int param, int value);
void gleetchCheck(GleetchPatch &);                   // every value in its range (a session read)
const char *gleetchClockName(int clock);
float gleetchClockRatio(int clock);             // steps per sixteenth: 1/4 .. 4
int gleetchLength(const GleetchPatch &);        // the loop's steps
const char *gleetchMacroName(int macro);
float gleetchLevelDb(int knob);                 // LEVEL: -70 .. +12 dB (Ephemere's range and skew)
// The panel: seven sections, Ephemere's five (OSC, FILTER, AMP ENV, PITCH ENV, OUT), RHYTHM and GLITCH.
constexpr int GleetchSections = 7;
enum GleetchSection : int { GsecOsc, GsecFilter, GsecAmp, GsecPitch, GsecOut, GsecRhythm, GsecGlitch };
const char *gleetchSectionName(int section);
int gleetchSectionControls(const GleetchPatch &, int section, int *list);   // OSC shows HZ or NOTE knobs (at most 8)
int gleetchSectionOf(int param);

// ---- what a part plays (the values in their units)
struct GleetchValues {
  float carrier = 220, mod = 220;      // Hz (TUNED: from the notes and cents)
  float carrierNote = 36, modNote = 36, carrierCents = 0, modCents = 0;bool tuned = false;
  float fm = 0, feedback = 0;int feedMode = 0;   // 0 .. 1, 0 .. .99
  float cutoff = 11000, resonance = 0, filterEnv = 0;int filter = GfltLow;   // Hz, 0 .. 1, -1 .. 1
  float attack = 10, release = 200, attackSnap = 1, releaseSnap = 1;           // ms, exponents
  float pitchRelease = 200, pitchSnap = 1, pitchDepth = 0;bool pitchLoop = false;
  float drive = 1, level = .5f, trigProb = 1, randomVel = 0;bool velTrack = false, mono = false;   // drive: 1 .. 100
};
void gleetchValues(const GleetchPatch &, GleetchValues &out);
// a ranged knob's value, its range's two ends (Ephemere's limits: past the knob's for the snaps and the pitch release)
float gleetchRealOf(int param, int knob);
void gleetchRangeLimits(int param, float &lo, float &hi);

// ---- the recipes and the draws (deterministic for a seed)
int gleetchRecipes();
const char *gleetchRecipeName(int recipe);
int gleetchRecipeRole(int recipe);              // HolosDrumRole: KICK .. PULSE
int gleetchRecipeOfRole(int role, uint32_t seed);
void gleetchDraw(GleetchPatch &, uint32_t seed, int recipe);   // a whole part (-1: any recipe)
void gleetchDrawRhythm(GleetchPatch &, uint32_t seed, const HolosFeel * = nullptr);   // another rhythm, always
// DRUMATIC's FEEL: DENSITY sets PULSES (its share of the STEPS); RATCHETS sets RATCHET (off: 0); GHOST kept under half
// the COMPLEXITY. COMPLEXITY's turns are the player's (GleetchCtx).
void gleetchApplyFeel(GleetchPatch &, const HolosFeel &);
void gleetchCalm(GleetchPatch &);   // every hit passes, nothing mutates, no ghosts: a structured row as it is drawn
void gleetchVary(GleetchPatch &, uint32_t seed, float amount); // the tone moved, the rhythm kept
// One section drawn anew (SHIFT + B held), the rest kept: Ephemere's die on its five (each knob anywhere along its own
// law; the ranges kept); RHYTHM: always another rhythm; GLITCH: new glitches.
void gleetchDrawSection(GleetchPatch &, int section, uint32_t seed);

// ---- the loop: what each step plays on a pass (pass 0: the loop as it stands)
enum GleetchStepKind : int8_t { GkRest, GkHit, GkAccent, GkGhost, GkRoll };
struct GleetchStep {
  int8_t kind = GkRest;
  int8_t roll = 1;        // hits in the step (a RATCHET: 2 .. 8)
  int8_t jump = 0;        // semitones
  bool rampUp = false;    // a roll's hits grow (else they fall)
  float velocity = 0;     // 0 .. 1
  uint32_t key = 0;       // the hit's own draws (its ranges, its RANDOM VELOCITY)
};
bool gleetchEuclid(int steps, int pulses, int rotate, int at);   // is `at` one of the pulses
GleetchStep gleetchStepAt(const GleetchPatch &, int slot, long long pass);
// The loop as it stands, for "the same rhythm": a hit mask, a roll mask, an accent mask (bit i: step i).
struct GleetchHits { int length = 0;uint32_t hits = 0, rolls = 0, accents = 0;
  bool operator==(const GleetchHits &o) const { return length == o.length && hits == o.hits && rolls == o.rolls && accents == o.accents; } };
GleetchHits gleetchHits(const GleetchPatch &);

// ---- the voice
struct GleetchCtx {
  double frame = -1;                // the transport's frame at the render's start (< 0: no clock)
  float bpm = 120, swing = 0;
  int direction = 0;                // the TRACKER's walks over the loop (0 FORWARD)
  bool running = false;             // PLAY: the clock steps
  uint32_t trigger = 0;             // the TRIGGER button's serial: changed, the voice is struck
  int transpose = 0;                // TUNE, semitones
  std::array<float, GleetchMacros> macro{};   // the LFOs through the MOD MATRIX, -1 .. 1
  float swell = 0;                  // the FEEL's: how hard hits are, by smooth noise (habits.hpp)
  float complexity = 0;             // DRUMATIC's FEEL: how often a bar plays up (rhythm_feel.hpp)
  bool noRatchets = false;          // ... and RATCHETS off: never a roll, whatever moves the RATCHET knob
  bool rewind = false;              // PERFORMANCE: the transport jumped back (a STUTTER, a REPEAT): its steps play again
  bool hush = false;                // GATE: the clock steps on, but no hit sounds
};
struct GleetchView {
  std::array<int8_t, GleetchLoopMax> steps{};   // GleetchStepKind, this pass
  int length = 0, step = -1;
  float amp = 0, pitch = 0, out = 0, trigLed = 0;   // the envelopes, 0 .. 1
};
struct GleetchVoice {
  // n frames (any count up to 512) of mono into `out`.
  void render(const GleetchPatch &, const GleetchCtx &, float *out, int n);
  GleetchView view;
  HolosRowSignal sig;               // this render's hits and level
  // ---- state: four voices (POLY), each one of Ephemere's: its sines, its filter, its two envelopes
  struct Hit {
    float off[GleetchRanged] = {};  // this hit's RANDOM offsets, in the knobs' units
    float pc = 0, pm = 0, fb = 0;   // the phases (0 .. 1) and the sine fed back (kept from hit to hit, as Ephemere's)
    float s1 = 0, s2 = 0;           // the filter (kept too)
    float dcX = 0, dcY = 0;         // its DC block
    float cut = -1, res = 0;        // the cutoff and resonance, gliding
    float velocity = 0, velGain = 1, pitch = 1;
    float att = 0, rel = 0, attSnap = 1, relSnap = 1, prel = 0, pSnap = 1;   // frames, exponents (set by the hit)
    int n = 0, pn = 0;bool release = false, pitchOn = false, on = false;uint32_t age = 0;
  };
  Hit hit[GleetchVoices];uint32_t hitsStarted = 0;
  struct Pending { double at;float velocity;int8_t jump;uint32_t key; };
  Pending pending[16];int pendingN = 0;     // a roll's hits still to come
  FeelTurns turns;                          // COMPLEXITY's turn this bar
  float level = -1;                          // LEVEL, gliding (-1: not yet)
  float ms = 0, allMs = 0, highMs = 0, lowTone = 0, trim = 1, trimNow = 1;
  long long lastStep = -(1LL << 62);double lastStepLen = 0;
  uint32_t seenTrigger = 0;bool triggerSeen = false;
  AmaltheaWalk walk{};int walkDirection = -1;uint32_t walkSeed = 0;
};
} // namespace amalthea
