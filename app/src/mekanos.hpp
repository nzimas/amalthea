#pragma once
// MEKANOS, DRUMATIC's sixth engine (docs/DRUMATIC.md): every row is a whole generative groove box after the idea of
// the Spherical Sound Society's ONO-SENDAI (one voice of Mutable Instruments' macro oscillator, 47 models, and a
// sequencer whose every step can carry its own model, decay, pitch decay, TIMBRE and COLOR), grown into a machine for
// the music Autechre made from Confield on, and Richard Devine's:
//
//   STEPS (a rank each, a lock each) ── POINTER (CHAIN: Markov jumps by each step's EXITS) ── ROLLS (bouncing, pitched) ─┐
//        ▲ RULE: another row's hits counted, an action fired          ▲ YIELD: one hit at a time    │
//   CROSS 1, 2: another row's contour into PITCH, TIMBRE, COLOR, DECAY, MODEL, ADDRESS, LEVEL, CRUSH  ▼
//   KIT (up to six SOUNDS: a model each, its note, TIMBRE, COLOR, envelopes, crush) ── each step plays one of them
//   (VOICES: KIT or ALL let a hit take another, by CHANCE) on two voices, so a long sound rings under the hits ──
//   TIMBRE (+ LFO A) ── COLOR (+ LFO B) ── × AMP (ATTACK, DECAY) ── PITCH ENV ── BITS, RATE ── LEVEL ── BENT ── out
//
// Nothing in it is dice at play time: the rows' rules decide, and every decision comes from a chaos (a logistic map)
// seeded by the pattern, so a pattern plays the same each time its transport starts, and snapshots and undo keep it.
// The patterns themselves are drawn anew each time (X held, SHIFT + X): never one of a fixed set.
//
// The values are plain integers (knobs 0 .. 1000; switches an index); a step's locks are -1 when the row's knob plays.
#include "bent_dsp.hpp"
#include "holos.hpp"
#include "mekanos_osc.hpp"
#include "rhythm_feel.hpp"
#include <array>
#include <cstdint>
#include <memory>
#include <string>
namespace amalthea {

constexpr int MekanosKnob = 1000, MekanosLoopMax = 32;
enum MekanosParam : int {
  // VOICE
  MpModel, MpNote, MpFine, MpTimbre, MpColor, MpLevel,
  // ENVELOPE
  MpAttack, MpDecay, MpPitchAmt, MpPitchTime, MpBits, MpRate,
  // LFO: A moves TIMBRE, B moves COLOR (each OFF or a shape), at a division of the tempo
  MpLfoA, MpRateA, MpDepthA, MpLfoB, MpRateB, MpDepthB,
  // CROSS: two lanes, each another row's contour (FROM) into a destination (TO), by DEPTH (either way)
  MpX1From, MpX1To, MpX1Depth, MpX2From, MpX2To, MpX2Depth,
  // RHYTHM
  MpSteps, MpHits, MpRotate, MpClock, MpNudge, MpYield,
  // ROLLS
  MpRoll, MpRollCurve, MpRollPitch, MpRollSpeed,
  // LOGIC
  MpChain, MpMutate, MpChaos, MpRuleWhen, MpRuleCount, MpRuleDo,
  // (appended: saved by place) the KIT's sound the VOICE and ENVELOPE knobs show; the ENGINE tab's VOICES and CHANCE
  MpSound, MpVoices, MpChance,
  MekanosParams
};
constexpr int MekanosClocks = 8, MekanosBits = 7, MekanosRates = 7, MekanosLfoShapes = 6;
enum MekanosCrossTo : int { MxPitch, MxTimbre, MxColor, MxDecay, MxModel, MxAddress, MxLevel, MxCrush, MekanosCrossTos };
enum MekanosRuleDo : int { MrSwap, MrMute, MrRestart, MrReverse, MrShort, MrOctave, MrRoll, MekanosRuleDos };
// The KIT: a row holds up to six sounds; the VOICE and ENVELOPE knobs are each sound's own (MpSound picks which shows).
constexpr int MekanosSounds = 6, MekanosSoundParams = 12;
int mekanosSoundSlot(int param);   // its place in a sound (MODEL .. RATE), -1: not a sound's
// VOICES (the ENGINE tab): OFF, every step its own sound; KIT, a hit takes another of the kit by CHANCE; ALL, by CHANCE
// a hit takes another of the kit and any of the 47 models (the ONO-SENDAI's voices randomised).
enum MekanosVoicesMode : int { MvOff, MvKit, MvAll, MekanosVoicesModes };
// A step: its RANK (the hits play the lowest ranks first: DENSITY thins a pattern from the top, its bones stay), an
// accent, its EXITS (bit j: CHAIN may jump from here to step j; none: anywhere; a network of permissions, after
// Emiliano Pennisi's AE Machine and the Autechre matrix it learned from), a ROLL (0: none, else its hits), a nudge off
// the grid, and its locks (-1: the row's knob).
struct MekanosStep {
  int8_t rank = 0, model = -1, note = 0, roll = 0, nudge = 0;
  bool accent = false;
  uint32_t exits = 0;
  int16_t decay = -1, pitch = -1, timbre = -1, color = -1;
  int8_t sound = 0;   // the KIT's sound it plays
  bool operator==(const MekanosStep &o) const {
    return rank == o.rank && model == o.model && note == o.note && exits == o.exits && roll == o.roll && nudge == o.nudge && accent == o.accent
        && decay == o.decay && pitch == o.pitch && timbre == o.timbre && color == o.color && sound == o.sound;
  }
  bool operator!=(const MekanosStep &o) const { return !(*this == o); }
};
struct MekanosPatch {
  std::array<int16_t, MekanosParams> v{};   // (a sound's knobs here mirror kit[MpSound]: the kit is what plays)
  std::array<MekanosStep, MekanosLoopMax> step{};
  int16_t recipe = 0;
  uint32_t seed = 0;   // the pattern's chaos (0: never drawn)
  std::array<std::array<int16_t, MekanosSoundParams>, MekanosSounds> kit{};
  int8_t sounds = 1;      // how many of the kit play
  int8_t bentPreset = 0;  // BENT: 0 off, else the preset it was drawn from + 1 (its values: `bent`, turned since)
  BentPatch bent{};
  bool operator==(const MekanosPatch &o) const {
    return v == o.v && step == o.step && recipe == o.recipe && seed == o.seed && kit == o.kit && sounds == o.sounds && bentPreset == o.bentPreset && bent == o.bent;
  }
  bool operator!=(const MekanosPatch &o) const { return !(*this == o); }
};
void mekanosShowSound(MekanosPatch &, int sound);   // the VOICE and ENVELOPE knobs show (and turn) that sound
int mekanosSoundValue(const MekanosPatch &, int sound, int param);   // a sound's knob

// ---- the controls
const char *mekanosParamName(int param);         // its whole name
const char *mekanosParamLabel(int param);        // its name on the panel
int mekanosParamSteps(int param);                // 0: a knob (0 .. 1000); else how many choices
bool mekanosParamCentred(int param);             // a knob whose middle is its rest
std::string mekanosParamText(const MekanosPatch &, int param, int row = -1);   // (row: CROSS and RULE name it SELF)
float mekanosBar(const MekanosPatch &, int param);
void mekanosStep(MekanosPatch &, int param, int dir, bool coarse = false);
void mekanosSet(MekanosPatch &, int param, int value);
void mekanosCheck(MekanosPatch &);
const char *mekanosModelName(int model);
const char *mekanosClockName(int clock);
float mekanosClockRatio(int clock);               // steps per sixteenth: 1/2 .. 2
int mekanosLength(const MekanosPatch &);
int mekanosHits(const MekanosPatch &);            // how many steps play
// The locks a step can carry, and REC: a control turned with FUNC held writes its value into the step playing.
bool mekanosLockable(int param);
void mekanosLock(MekanosPatch &, int slot, int param, int value);   // `value` of `param` into the step at `slot` (NOTE: as an interval from the row's)
int mekanosLockValue(const MekanosPatch &, int slot, int param);   // the value the step at `slot` plays (its lock, or the row's)
int mekanosClearLocks(MekanosPatch &, int param);            // every step's lock of `param` off; how many there were
constexpr int MekanosMacros = 9;
const char *mekanosMacroName(int macro);
// The ENGINE tab (TRACK SETTINGS, MEKANOS only): the row's voices randomised, and BENT.
enum MekanosEngineField : int { MeVoices, MeChance, MeBent, MeMode, MeBend, MeResonance, MeCutoff, MeMix, MekanosEngineFields };
const char *mekanosEngineName(int field);
std::string mekanosEngineText(const MekanosPatch &, int field);
float mekanosEngineBar(const MekanosPatch &, int field);   // 0 .. 1, -1: none
void mekanosEngineStep(MekanosPatch &, int field, int dir, bool coarse);
bool mekanosEngineQuiet(const MekanosPatch &, int field);  // shown dim (BENT off, or VOICES off)
constexpr int MekanosSections = 7;
enum MekanosSection : int { MsecVoice, MsecEnv, MsecLfo, MsecCross, MsecRhythm, MsecRolls, MsecLogic };
const char *mekanosSectionName(int section);
int mekanosSectionControls(int section, int *list);   // at most 6
int mekanosSectionOf(int param);
// the knobs in their units
float mekanosDecayMs(int knob);       // 6 ms .. 4 s
float mekanosAttackMs(int knob);      // 0 .. 60 ms
float mekanosPitchTimeMs(int knob);   // 2 ms .. 1.2 s
float mekanosPitchSemis(int knob);    // -30 .. +30
float mekanosRollSpeed(int knob);     // hits a second: 16 .. 48

// ---- recipes and draws (deterministic for a seed; the editor's seeds carry the machine's entropy)
int mekanosRecipes();
const char *mekanosRecipeName(int recipe);
int mekanosRecipeRole(int recipe);
int mekanosRecipeOfRole(int role, uint32_t seed);
// A whole row (-1: any recipe). `row`: which row it is (its CROSS and RULE listen to the rows next to it).
void mekanosDraw(MekanosPatch &, uint32_t seed, int recipe, int row = -1);
void mekanosDrawRhythm(MekanosPatch &, uint32_t seed, const HolosFeel * = nullptr);   // another rhythm, always
void mekanosCalm(MekanosPatch &);   // no CHAIN, MUTATE, RULE, NUDGE or YIELD, on the row's own clock: a structured row as it is drawn
void mekanosApplyFeel(MekanosPatch &, const HolosFeel &);   // DENSITY: HITS; RATCHETS: ROLL (off: none)
void mekanosVary(MekanosPatch &, uint32_t seed, float amount);   // the tone moved, the rhythm kept
void mekanosDrawSection(MekanosPatch &, int section, uint32_t seed, int row = -1);
// The loop as it stands (bit i: step i plays / rolls / is accented), for "the same rhythm".
struct MekanosHits { int length = 0;uint32_t hits = 0, rolls = 0, accents = 0;
  bool operator==(const MekanosHits &o) const { return length == o.length && hits == o.hits && rolls == o.rolls && accents == o.accents; } };
MekanosHits mekanosHitsOf(const MekanosPatch &);
bool mekanosPlays(const MekanosPatch &, int slot);   // the step at `slot` (ROTATE applied) is one of the hits
uint32_t mekanosListensTo(const MekanosPatch &, int row);   // the rows its CROSS and RULE read (a mask)

// ---- the voice
struct MekanosCtx {
  double frame = -1;                // the transport's frame at the render's start (< 0: no clock)
  float bpm = 120, swing = 0;
  bool running = false;
  uint32_t trigger = 0;             // the TRIGGER button's serial: changed, the voice is struck
  int transpose = 0;
  std::array<float, MekanosMacros> macro{};
  float swell = 0;                  // the FEEL's: how hard hits are, by smooth noise (habits.hpp)
  float complexity = 0;bool noRatchets = false;
  int direction = 0;                // the row's DIRECTION: anything but forward starts the pointer reversed
  bool rewind = false, hush = false;
  const HolosRowSignal *rows = nullptr;int self = 0;   // every row's last signal (CROSS, RULE, YIELD read them)
};
struct MekanosView {
  std::array<int8_t, MekanosLoopMax> steps{};   // 0 rest, 1 a hit, 2 an accent or a roll
  std::array<int8_t, MekanosLoopMax> model{};   // the model each step plays
  int length = 0, step = -1;
  std::array<int8_t, MekanosLoopMax> sound{};   // the kit's sound each step plays
  float amp = 0, pitch = 0, lfoA = 0, lfoB = 0, cross1 = 0, cross2 = 0, trigLed = 0, rule = 0;
  int heard = -1;                   // the sound last struck
  int count = 0;                    // the RULE's count so far
};
struct MekanosVoice {
  MekanosVoice();
  void render(const MekanosPatch &, const MekanosCtx &, float *out, int n);   // n frames (up to 512), mono
  MekanosView view;
  HolosRowSignal sig;
  // ---- state
  struct Hit { double at = 0;int8_t slot = -1, j = 0, of = 1;float velocity = 1, rollPitch = 0, rollTimbre = 0; };
  Hit pending[48];int pendingN = 0;
  // two voices: a hit takes the quiet one, so a long sound rings on under the next
  static constexpr int Parts = 2;
  struct Part {
    MekanosOsc osc;
    float fifo[MekanosTick]{};int fifoAt = MekanosTick;   // the oscillator's last twelve frames, being handed out
    int model = 0;float note = 48, velocity = 0, amp = 0, gain = 0, attackInc = 1, decayMul = .999f, pitchEnv = 0, pitchMul = .99f, pitchAmt = 0;
    float timbre = .5f, color = .5f, level = 1;
    int bits = 0, rate = 0;
    bool attacking = false, sounding = false, strikeNext = false;
    int heldFor = 0;float held = 0;   // RATE's hold
  };
  Part part[Parts];
  BentDsp bent;bool bentOn = false;   // BENT, on the row's sum
  // the clock and the pointer
  long long lastStep = -(1LL << 62);double lastStepLen = 0;
  int pos = -1;bool reverse = false;
  double chaos = .5;uint32_t chaosSeed = 0, chaosPattern = 0;
  FeelTurns turns;
  uint32_t mutMask = 0;std::array<int8_t, MekanosLoopMax> mutModel{};   // MUTATE's moved hits and changed models
  std::array<uint32_t, MekanosLoopMax> mutExits{};   // MUTATE's rewritten exits (the matrix rewriting itself), XORed
  // the rules and the rows heard
  int count = 0;long long muteUntil = -1, shortUntil = -1, octaveUntil = -1;bool rollNext = false;int swap = 0;
  double lastOther = -1e18;         // the last block another row struck in (on this row's transport)
  float env1 = 0, env2 = 0;         // the CROSS lanes' sources, smoothed
  uint32_t seenTrigger = 0;bool triggerSeen = false;
};
} // namespace amalthea
