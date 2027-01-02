#pragma once
// THRIFTY, DRUMATIC's eighth engine (docs/DRUMATIC.md): a kit of five voices in one row, all fed by one weak supply.
//
//   KICK HAT SNARE BLIP BASS ── each asks the SUPPLY for volts with every step ── it gives what it has left
//
// A heavy hit leaves less for the next: a hat after the kick thins out or never speaks, and comes back after a gap. So
// the rhythm shapes the sound of the kit, by rule and not by chance. THRIFT is how slowly the supply fills again, TANK
// how much it holds, a voice's THIRST how much it takes.
//
// The curve of a step (GATE, POKE, TILT, MELT, CHOP) is that of Neutral Labs' Scrooge, in its own eight-bit sums
// (docs/research/SCROOGE.md); TIME and CHANCE are its TIME and PROB. The voices and the supply are Amalthea's own
// (thrifty_kit.hpp).
#include "holos.hpp"
#include "rhythm_feel.hpp"
#include "thrifty_kit.hpp"
#include <array>
#include <cstdint>
#include <iosfwd>
#include <memory>
#include <string>
namespace amalthea {
constexpr int ThriftyLoopMax = 32;
// A patch's values: the row's, then each voice's (thriftyParam). Saved by place within each: append only.
enum ThriftyRowParam : int { TqThrift, TqTank, TqSpread, TqClock, TqVolume, ThriftyRowParams };
enum ThriftyVoiceParam : int { TvOn, TvTune, TvColour, TvGate, TvTilt, TvPoke, TvMelt, TvChop, TvLevel, TvThirst, TvSteps, TvHits, TvRotate, TvTime, TvChance, ThriftyVoiceParams };
constexpr int ThriftyParams = ThriftyRowParams + ThriftyVoices * ThriftyVoiceParams;
constexpr int thriftyParam(int voice, int param) { return ThriftyRowParams + voice * ThriftyVoiceParams + param; }
constexpr int thriftyParamVoice(int k) { return k < ThriftyRowParams ? -1 : (k - ThriftyRowParams) / ThriftyVoiceParams; }   // -1: the row's
constexpr int thriftyParamKind(int k) { return k < ThriftyRowParams ? k : (k - ThriftyRowParams) % ThriftyVoiceParams; }
struct ThriftyStep {
  int8_t rank = 0, note = 0;             // (RANK: the HITS lowest play; NOTE: semitones from the voice's)
  int8_t gate = 0, tilt = 0, melt = 0;   // how this step differs from the others (-64 .. 63), as far as SPREAD lets it
  bool accent = false;
  bool operator==(const ThriftyStep &o) const { return rank == o.rank && note == o.note && gate == o.gate && tilt == o.tilt && melt == o.melt && accent == o.accent; }
  bool operator!=(const ThriftyStep &o) const { return !(*this == o); }
};
struct ThriftyPatch {
  std::array<int16_t, ThriftyParams> v{};
  std::array<std::array<ThriftyStep, ThriftyLoopMax>, ThriftyVoices> step{};
  int16_t recipe = 0;
  uint32_t seed = 0;   // (0: never drawn)
  int of(int voice, int param) const { return v[size_t(thriftyParam(voice, param))]; }
  int16_t &of(int voice, int param) { return v[size_t(thriftyParam(voice, param))]; }
  bool operator==(const ThriftyPatch &o) const { return v == o.v && step == o.step && recipe == o.recipe && seed == o.seed; }
  bool operator!=(const ThriftyPatch &o) const { return !(*this == o); }
};

// ---- the controls
constexpr int ThriftyClocks = 8;
const char *thriftyVoiceName(int voice);
std::string thriftyParamName(int param);        // with its voice: HAT GATE
const char *thriftyParamLabel(int param);
int thriftyParamMin(int param);
int thriftyParamMax(int param);
bool thriftyParamListed(int param);             // a choice among names, not a knob
bool thriftyParamCentred(int param);
std::string thriftyParamText(const ThriftyPatch &, int param);
float thriftyBar(const ThriftyPatch &, int param);
void thriftyStep(ThriftyPatch &, int param, int dir, bool coarse = false);
void thriftySet(ThriftyPatch &, int param, int value);
void thriftyCheck(ThriftyPatch &);
float thriftyClockRatio(int clock);
int thriftyLength(const ThriftyPatch &, int voice);
int thriftyHits(const ThriftyPatch &, int voice);
int thriftyLongest(const ThriftyPatch &);       // the longest loop of the voices that play
int thriftyWhole(const ThriftyPatch &);         // steps until they all begin together again (past 64: the longest)
// The RHYTHM tab's LENGTH and SHIFT: every voice's loop at once.
void thriftyLengthen(ThriftyPatch &, int dir, bool coarse);
void thriftyTurn(ThriftyPatch &, int dir);
constexpr int ThriftyMacros = 9;
const char *thriftyMacroName(int macro);
void thriftyMacro(ThriftyPatch &, const std::array<float, ThriftyMacros> &);   // the MOD MATRIX's pushes, on a copy
constexpr int ThriftyCells = 15, ThriftySections = 1 + ThriftyVoices;          // the panel: the SUPPLY, then each voice
const char *thriftySectionName(int section);
int thriftySectionControls(int section, int *list);                            // at most ThriftyCells
void thriftyTell(const ThriftyPatch &, ThriftyKit &);                          // the patch's supply and voices, for the circuit
// A step's curve values as they are played: SPREAD, and how hard it is struck (1: an accent).
struct ThriftyPlay { int gate = 0, poke = 0, tilt = 127, melt = 0, chop = 0; };
ThriftyPlay thriftyPlay(const ThriftyPatch &, int voice, int slot, float velocity);   // slot -1: the voice's own

// ---- recipes and draws (deterministic for a seed)
int thriftyRecipes();
const char *thriftyRecipeName(int recipe);
int thriftyRecipeRole(int recipe);
int thriftyRecipeOfRole(int role, uint32_t seed);   // (a KICK's: a whole kit)
void thriftyDraw(ThriftyPatch &, uint32_t seed, int recipe);
void thriftyDrawRhythm(ThriftyPatch &, uint32_t seed, const HolosFeel * = nullptr);   // another rhythm, always; the sounds kept
void thriftyCalm(ThriftyPatch &);
void thriftyApplyFeel(ThriftyPatch &, const HolosFeel &);
void thriftyVary(ThriftyPatch &, uint32_t seed, float amount);
void thriftyDrawSection(ThriftyPatch &, int section, uint32_t seed);
const ThriftyStep &thriftyStepAt(const ThriftyPatch &, int voice, int slot);   // (ROTATE applied)
bool thriftyPlays(const ThriftyPatch &, int voice, int slot);
uint32_t thriftyVoiceHits(const ThriftyPatch &, int voice, int *length = nullptr);
struct ThriftyHits { int length = 0; uint32_t hits = 0, accents = 0; float step = 1; };
ThriftyHits thriftyHitsOf(const ThriftyPatch &);        // all voices together, over the longest loop
float thriftyPlayedShare(const ThriftyPatch &);         // of the steps, by the voices that play, on average
float thriftyNew(const ThriftyPatch &was, const ThriftyPatch &now);   // how different two rhythms are (rhythm_distance.hpp), voice by voice

// In a session's line (DRUMATIC's and GRANOLA's): recipe, seed; how many of the row's values and each; how many voices,
// how many values each, how many steps each; then each voice's values and its steps (RANK, NOTE, GATE, TILT, MELT, accent).
void thriftyWrite(std::ostream &, const ThriftyPatch &);
bool thriftyRead(std::istream &, ThriftyPatch &);

// ---- the row
struct ThriftyCtx {
  double frame = -1;                // the transport's frame at the render's start (< 0: no clock)
  float bpm = 120, swing = 0;
  bool running = false;
  uint32_t trigger = 0; int triggerVoice = 0;
  int transpose = 0, root = 0, scale = 0;
  std::array<float, ThriftyMacros> macro{};
  float swell = 0, complexity = 0, ratchet = 0;   // the FEEL's (ratchet 0: off)
  int direction = 0;
  bool rewind = false, hush = false;
};
struct ThriftyView {
  std::array<std::array<int8_t, ThriftyLoopMax>, ThriftyVoices> steps{};   // 0 rest, 1 a hit, 2 an accent
  std::array<int8_t, ThriftyVoices> length{}, at{{-1, -1, -1, -1, -1}};
  std::array<float, ThriftyVoices> volts{}, led{};   // (volts: 0 .. 10)
  float tank = ThriftyKit::Top, lowest = ThriftyKit::Top;   // the supply now, and its lowest of late
  int longest = 0, step = -1;
  float amp = 0;
};
// GRANOLA, SHIFT + the left stick: across THRIFT, up and down GATE, from where they stand; its click strikes the voice chosen.
struct ThriftyStick {
  bool on = false; float x = 0, y = 0; uint32_t strikes = 0; int voice = 0;
  bool operator!=(const ThriftyStick &o) const { return on != o.on || x != o.x || y != o.y || strikes != o.strikes || voice != o.voice; }
};
struct ThriftyCore;
struct ThriftyVoice {
  ThriftyVoice();
  ~ThriftyVoice();
  void reset(uint32_t trigger = 0);   // from silence, the supply full; `trigger`: where the button stands
  void render(const ThriftyPatch &, const ThriftyCtx &, float *out, int n);   // n frames (up to 512), stereo
  ThriftyView view;
  HolosRowSignal sig;
private:
  std::unique_ptr<ThriftyCore> core;
};
} // namespace amalthea
