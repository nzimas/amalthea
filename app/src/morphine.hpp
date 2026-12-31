#pragma once
// MORPHINE, DRUMATIC's seventh engine (docs/DRUMATIC.md): one wavetable drum voice a row. A STRUCTURE (twenty-two:
// kicks, snares, hats, cymbals, rim, clap, synth, bass, tom, percussion, cowbell, accent) decides how its parts are
// joined; the parts are the same for all:
//
//   WAVE 1, WAVE 2 (64 tables of 256 waves, scanned from START to END at a SPEED, along a CURVE, in 16 DIRECTIONS)
//     ── BODY (the structure's own: pitch sweeps, FM, ring, metal, clap strokes, filters) ── + NOISE + TICK
//     ── AMP (attack, decay, release, curve, DIST) ── FILTER (six kinds) with an envelope of its own ── VOLUME ── out
//   Two velocities and an envelope each move any one value.
//
// The voice is src/morphine/ (32 kHz, blocks of 64 samples), kept to the last bit of the arithmetic it was taken from.
// The waves are not in the app: AMALTHEA / MORPHINE / SystemCore.bin on the SD card, brought by the player.
// A patch is the voice's 113 values in the voice's own order, then the row's sequencer.
#include "holos.hpp"
#include "rhythm_feel.hpp"
#include <array>
#include <cstdint>
#include <memory>
#include <string>
namespace amalthea {
constexpr int MorphineLoopMax = 32, MorphineValues = 113;
enum MorphineParam : int {
  MqStructure = 1, MqBalance = 2, MqBell, MqToneType, MqVelocity = 6, MqTail = 8, MqHpF, MqLpQ, MqLpF, MqMetallic, MqTone, MqModType, MqOscDecay, MqTune, MqNote,
  MqWave1 = 20, MqCurve1, MqStart1, MqSpeed1, MqEnd1, MqDirection1, MqRetrigger1, MqRatio1, MqLevel1,
  MqWave2 = 30, MqCurve2, MqStart2, MqSpeed2, MqEnd2, MqDirection2, MqRetrigger2, MqRatio2, MqLevel2,
  MqNoiseType = 40, MqNoise, MqNoiseTime, MqNoiseTone, MqNoiseLpF, MqNoiseLpQ, MqResoFreq,
  MqTickType = 48, MqTick, MqTickTime,
  MqSweep = 52, MqSweepTime, MqSweepCurve, MqSweep2, MqSweep2Time, MqSweep2Curve,
  MqClapRate = 58, MqClaps, MqClapRandom, MqClapTail, MqClapAttack,
  MqFilter = 63, MqCutoff, MqResonance, MqGain, MqFilterEnv = 68, MqFilterDelay, MqFilterAttack, MqFilterDecay, MqFilterInvert, MqFilterLoop,
  MqVelTo1 = 74, MqVelAmount1, MqVelFrom1, MqVelTo2, MqVelAmount2, MqVelFrom2,
  MqEnvTo = 86, MqEnvAttack, MqEnvDecay, MqEnvDepth, MqEnvDelay, MqEnvLoop,
  MqVolume = 92, MqAttack = 94, MqDecay, MqBreak, MqRelease, MqShape, MqDist = 100,
  // the row's sequencer (appended: saved by place)
  MqSteps = MorphineValues, MqHits, MqRotate, MqClock, MqGate,
  MorphineParams
};
constexpr int MorphineClocks = 8, MorphineGates = 13, MorphineStructures = 22, MorphineWaves = 64, MorphineTargets = 72;
struct MorphineStep {
  int8_t rank = 0, note = 0;   // (RANK: the HITS lowest play; NOTE: semitones from the row's)
  bool accent = false;
  bool operator==(const MorphineStep &o) const { return rank == o.rank && note == o.note && accent == o.accent; }
  bool operator!=(const MorphineStep &o) const { return !(*this == o); }
};
struct MorphinePatch {
  std::array<int16_t, MorphineParams> v{};
  std::array<MorphineStep, MorphineLoopMax> step{};
  int16_t recipe = 0;
  uint32_t seed = 0;   // (0: never drawn)
  bool operator==(const MorphinePatch &o) const { return v == o.v && step == o.step && recipe == o.recipe && seed == o.seed; }
  bool operator!=(const MorphinePatch &o) const { return !(*this == o); }
};

// ---- the controls
const char *morphineParamName(int param);
const char *morphineParamLabel(int param);
int morphineParamMin(int param);
int morphineParamMax(int param);
bool morphineParamListed(int param);    // a choice among names (a chip), not a knob
bool morphineParamCentred(int param);
std::string morphineParamText(const MorphinePatch &, int param);
float morphineBar(const MorphinePatch &, int param);
void morphineStep(MorphinePatch &, int param, int dir, bool coarse = false);
void morphineSet(MorphinePatch &, int param, int value);
void morphineCheck(MorphinePatch &);
int morphineStructures(int place);              // its number in a patch
int morphineStructureAt(const MorphinePatch &); // its place, 0 .. 21
const char *morphineStructureName(int place);
const char *morphineWaveName(int wave);
const char *morphineClockName(int clock);
float morphineClockRatio(int clock);
float morphineGateSteps(int gate);              // 0: open
bool morphineTonal(const MorphinePatch &);      // SYNTH, BASS: it holds a note, and plays in the session's key
int morphineLength(const MorphinePatch &);
int morphineHits(const MorphinePatch &);
constexpr int MorphineMacros = 9;
const char *morphineMacroName(int macro);
void morphineMacro(MorphinePatch &, const std::array<float, MorphineMacros> &);   // the MOD MATRIX's pushes, on a copy
constexpr int MorphineCells = 10;
enum MorphineSection : int { MsWave1, MsWave2, MsBody, MsHit, MsAmp, MsFilter, MsFilterEnv, MsVelocity, MsModEnv, MsRhythm, MorphineSections };   // the panel's tiles, five to a line
const char *morphineSectionName(int section);
int morphineSectionControls(const MorphinePatch &, int section, int *list);   // at most MorphineCells; 0: this structure has no such part
int morphineSectionGo(const MorphinePatch &, int section, int dir);           // the next part it has
int morphineSectionOver(const MorphinePatch &, int section, int dir);         // the one above or below it
bool morphineQuiet(const MorphinePatch &, int param);                         // it does nothing as the patch stands

// ---- recipes and draws (deterministic for a seed)
int morphineRecipes();
const char *morphineRecipeName(int recipe);
int morphineRecipeRole(int recipe);
bool morphineRecipeTonal(int recipe);           // SYNTH or BASS
int morphineRecipeOfRole(int role, uint32_t seed);
void morphineDraw(MorphinePatch &, uint32_t seed, int recipe);
void morphineDrawRhythm(MorphinePatch &, uint32_t seed, const HolosFeel * = nullptr);   // another rhythm, always; the sound kept
void morphineCalm(MorphinePatch &);
void morphineApplyFeel(MorphinePatch &, const HolosFeel &);
void morphineVary(MorphinePatch &, uint32_t seed, float amount);
void morphineDrawSection(MorphinePatch &, int section, uint32_t seed);
struct MorphineHits { int length = 0; uint32_t hits = 0, accents = 0; float step = 1;
  bool operator==(const MorphineHits &o) const { return length == o.length && hits == o.hits && accents == o.accents && step == o.step; } };
MorphineHits morphineHitsOf(const MorphinePatch &);
bool morphinePlays(const MorphinePatch &, int slot);
const MorphineStep &morphineStepAt(const MorphinePatch &, int slot);   // (ROTATE applied)

// ---- the waves: read once from the card by a thread of their own, then shared by every row
enum MorphineWavesState : int { MwLoading, MwMissing, MwReady };
int morphineWaves();                                  // (starts reading them when first asked; never from the audio)
bool morphineRest();                                 // the waves are let go, 64 MB: nothing may play them any more. false: they are being read, ask again
bool morphineThere();                                 // the file is on the card
void morphineUseWaves(const int16_t *);               // (the tests: 64 tables of 256 waves of 2048 samples)
bool morphineLoudness(const MorphinePatch &, float &loud, float &peak);   // one hit of it, played to itself; false: no waves (yet)
bool morphineReady();                                 // they are read, and every voice has them (asks for nothing)
const int16_t *morphineWave(int wave, int frame);     // 2048 samples; null: not there (yet)

// ---- the voice
struct MorphineCtx {
  double frame = -1;                // the transport's frame at the render's start (< 0: no clock)
  float bpm = 120, swing = 0;
  bool running = false;
  uint32_t trigger = 0;
  int transpose = 0, root = 0, scale = 0;
  std::array<float, MorphineMacros> macro{};
  float swell = 0, complexity = 0, ratchet = 0;   // the FEEL's (ratchet 0: off)
  int direction = 0;
  bool rewind = false, hush = false;
};
struct MorphineView {
  std::array<int8_t, MorphineLoopMax> steps{};   // 0 rest, 1 a hit, 2 an accent
  int length = 0, step = -1;
  float amp = 0, trigLed = 0, since = 0;         // since: seconds from the last hit
};
struct MorphineCore;
struct MorphineVoice {
  MorphineVoice();
  ~MorphineVoice();
  void render(const MorphinePatch &, const MorphineCtx &, float *out, int n);   // n frames (up to 512), stereo
  MorphineView view;
  HolosRowSignal sig;
private:
  std::unique_ptr<MorphineCore> core;
};
// One voice of it for a host that plays notes (TRACKER): no loop, no clock, 44.1 kHz. It lives in MorphineNoteBytes of the host's, aligned to
// sixteen, and owns nothing else: reset makes it, and nothing need end it. Everything but reset's place may be the audio's.
constexpr size_t MorphineNoteBytes = 5120;
void morphineNoteReset(void *voice);                    // silent; the next note begins as on a machine just switched on
void morphineNoteTurn(void *voice, uint32_t turn);      // after a reset: noise of its own, so that two hits are not one sample twice
void morphineNoteOn(void *voice, const std::array<int16_t, MorphineValues> &, uint32_t seed, int key, int velocity);   // silent without the waves
void morphineNoteOff(void *voice);                      // the amp's release (a drum may ignore it: it is the host's to call)
bool morphineNoteRender(void *voice, float *left, float *right, int frames);   // written, not added; false: it has died away
} // namespace amalthea
