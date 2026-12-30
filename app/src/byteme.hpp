#pragma once
// BYTEME, DRUMATIC's fifth engine (docs/DRUMATIC.md#byteme): every row is one NightRadio Relic Waves, decoded from the
// app's own bytecode (docs/BYTEME-DECODE.md), on a sequencer of its own, BITSTREAM.
//
//   CODE ─► 12 sounds generated (fractal / spectrum / FM, bit-exact) ─► 12 SunVox-style samplers (spline, loops, the
//   instrument's envelope, vibrato, fadeout) ─► DC block ─► VOLUME ─► sin() saturator ─► the row
//                                         └─► REVERB and ECHO sends ─► one RELIC FX bus for every BYTEME row
//                                              (Relic's reverb branch and XEcho, shared: never one per row)
//
// Relic Waves has no sequencer. BITSTREAM's GENERATOR (SHIFT register, a cellular-automaton RULE, or a BYTE formula)
// scores every step of the loop; the row's DENSITY plays the best of them; and each step recalls one of eight STATES
// (which of the twelve sounds, its pitch, level, envelope, gate, pan and sends), snapping or gliding to it. The STATE a
// step plays comes from the step itself, from the generator's own bits, from a Markov CHAIN or from a GRAY counter.
// Every draw is keyed to the step's place in the loop and the loop's pass, and the loop starts over every LOOP passes:
// nothing runs free.
#include "holos.hpp"
#include "walk.h"
#include "rhythm_feel.hpp"
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
namespace amalthea {

constexpr int BytePads = 12, ByteStates = 8, ByteLoopMax = 32, ByteVoices = 8, ByteHistory = 32;
constexpr int ByteMacros = 9;   // the MOD MATRIX's first nine destinations
enum ByteAlg : int { BaFractal, BaSpectrum, BaFm, BaRandom, ByteAlgs };
enum ByteGen : int { BgShift, BgRule, BgByte, ByteGens };
enum ByteSource : int { BsSteps, BsBits, BsChain, BsGray, BsRole, ByteSources };   // ROLE: kick, snare, hats by the STATES' pitch
// The row's controls (saved by number: append only).
enum ByteParam : int {
  YpAlg, YpVolume, YpTranspose, YpStereo,                // SOUND (Relic's own)
  YpGen, YpForm, YpA, YpB, YpEvolve, YpLoop,             // BITS (FORM: the GROOVE; A: SPLIT; B: CUT)
  YpSource, YpWander, YpSteps, YpRotate,                 // STATES' source; the loop (RHYTHM's LENGTH and SHIFT)
  ByteParams
};
// A STATE: what a step recalls (saved by number: append only).
enum ByteStateParam : int { SpPad, SpPitch, SpLevel, SpEnvelope, SpGate, SpPan, SpReverb, SpEcho, ByteStateParams };
struct ByteStep { int8_t state = 0; bool lock = false, glide = false; };   // lock: the step's own STATE, whatever SOURCE says
struct BytePatch {
  uint32_t code = 0;                           // Relic's code: the twelve sounds (0 with seed 0: never drawn)
  uint16_t locked = 0;                         // pads held on their own code (Relic's lock mode)
  std::array<uint32_t, BytePads> lockCode{};
  std::array<int16_t, ByteParams> v{};
  std::array<std::array<int16_t, ByteStateParams>, ByteStates> st{};
  std::array<ByteStep, ByteLoopMax> step{};
  std::array<std::array<uint8_t, ByteStates>, ByteStates> chain{};   // CHAIN's weights, from state to state
  int16_t recipe = 0;
  uint32_t seed = 0;                           // BITSTREAM's (0: never drawn)
  // NEXT / PREV CODE (not saved): the codes played, newest last
  std::array<uint32_t, ByteHistory> hist{};int histN = 0, histAt = -1;
};

// ---- the generator (byteme_gen.cpp): Relic Waves' smpgen_make_sample, bit for bit
struct ByteSound {
  std::vector<int16_t> pcm;
  int rate = 8000, loopType = 2, loopStart = 0, loopLen = 0, alg = 0;   // loopType 1 forward, 2 ping-pong
  uint32_t seedCode = 0;int algSetting = 0;                             // what made it
};
void byteGenerate(ByteSound &, uint32_t code, int algSetting, int pad);   // code: the pad's (its lock code if locked)
uint32_t bytePadCode(const BytePatch &, int pad);
// The kit: one sound per pad (shared between kits while a pad's code and ALG stay).
struct ByteKit { std::array<std::shared_ptr<const ByteSound>, BytePads> pad{}; };
// Makes kits off the audio thread, one at a time, newest request per row first.
class ByteKitWorker {
public:
  ByteKitWorker();
  ~ByteKitWorker();
  // The kit for this patch: the one ready now (nullptr: none yet), asking for it to be made if it is not.
  std::shared_ptr<const ByteKit> kit(int row, const BytePatch &);
  bool busy() const;
  struct Impl;
private:
  std::unique_ptr<Impl> impl;
};
// The pads' pictures (their waveform's peaks), for the screens.
constexpr int ByteThumb = 24;
struct ByteThumbs { std::array<std::array<uint8_t, ByteThumb>, BytePads> peak{};std::array<int8_t, BytePads> alg{{-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1}};uint64_t serial = 0; };   // (alg -1: no sound yet)
void byteThumbs(const ByteKit &, ByteThumbs &);

// ---- the controls (the editor, the screens and the sessions ask)
const char *byteParamName(int k);
const char *byteParamLabel(int k);
int byteParamMin(int k);
int byteParamMax(int k);
std::string byteParamText(const BytePatch &, int k);
float byteParamBar(const BytePatch &, int k);
void byteStep(BytePatch &, int k, int d, bool coarse = false);
const char *byteStateName(int s);
const char *byteStateLabel(int s);
int byteStateMin(int s);
int byteStateMax(int s);
std::string byteStateText(const BytePatch &, int state, int s);
float byteStateBar(const BytePatch &, int state, int s);
void byteStateStep(BytePatch &, int state, int s, int d, bool coarse = false);
void byteCheck(BytePatch &);                  // every value in its range (a session read)
std::string byteCodeText(uint32_t code);      // 8 hex digits
const char *byteAlgName(int alg);
const char *byteGenName(int gen);
const char *byteSourceName(int source);
const char *byteMacroName(int macro);
int byteLength(const BytePatch &);
int byteLoopPasses(const BytePatch &);
void byteNextCode(BytePatch &, uint32_t salt);   // Relic's NEXT: mostly the next code, now and then a leap
bool bytePrevCode(BytePatch &);                  // Relic's PREV: back through the codes played
void byteToggleLock(BytePatch &, int pad);       // Relic's lock: the pad keeps the code it has now
// The panel: five sections.
constexpr int ByteSections = 5;
enum ByteSection : int { BsecCode, BsecSound, BsecBits, BsecStates, BsecSteps };
const char *byteSectionName(int section);
// A section's controls: ByteParam numbers, or one of these (the cursors and the step's own fields).
enum ByteControl : int { BcPad = 100, BcLock, BcCode, BcState, BcStep, BcStepState, BcStepLock, BcStepGlide, BcStateParam = 200 };
int byteSectionControls(int section, int *list);   // at most 12
std::string byteControlName(int control);

// ---- the recipes and the draws (deterministic for a seed)
int byteRecipes();
const char *byteRecipeName(int recipe);
int byteRecipeRole(int recipe);
int byteRecipeOfRole(int role, uint32_t seed);
void byteDraw(BytePatch &, uint32_t seed, int recipe);                         // a whole row (-1: any recipe)
void byteDrawRhythm(BytePatch &, uint32_t seed, const HolosFeel * = nullptr);  // another rhythm, always (>= half the hits move)
void byteDrawStates(BytePatch &, uint32_t seed);                               // the eight STATES as a cube of three features
void byteVary(BytePatch &, uint32_t seed, float amount);                       // the tone moved, the rhythm kept
void byteDrawSection(BytePatch &, int section, uint32_t seed);
void byteCalm(BytePatch &);   // little EVOLVE, no WANDER: a structured row as it is drawn
void byteApplyFeel(BytePatch &, const HolosFeel &);

// ---- BITSTREAM: one pass of the loop. A GROOVE's skeleton (kicks and snares where a break puts them) cut into cells
// of one to four steps; each cell a rest, one hit, an off-beat, dotted, straight, triplets, quintuplets, 32nds or an
// accelerando (SPLIT: how often off the grid); CUT edits the cells (copied, reversed, displaced, doubled). The
// GENERATOR's bits make every choice; EVOLVE edits each pass of the phrase, the last one a fill. The STATES play roles.
constexpr int ByteGrooves = 16, ByteHitsMax = 128;
enum ByteRole : uint8_t { BrKick, BrSnare, BrGhostKick, BrGhostSnare, BrHat, BrGhost, BrGlitch, BrFill, BrRoll };
struct ByteHit { float pos = 0, dur = 1, vel = 1;int8_t state = 0;uint8_t role = BrHat; };   // pos, dur: in steps
struct BytePass {
  int length = 0;
  uint32_t hits = 0, accents = 0;   // bit i: a hit starts in step i (accents: a kick's or a snare's)
  std::array<int8_t, ByteLoopMax> state{};   // the STATE each step recalls (its first hit's, else its SOURCE's)
  std::array<ByteHit, ByteHitsMax> hit{};int count = 0;   // in time order
  std::array<uint8_t, ByteLoopMax + 1> first{};           // step i's hits: hit[first[i]] .. hit[first[i + 1] - 1]
};
// pass: the pass's number on the clock (it starts over every LOOP passes); density: how busy (the FEEL's DENSITY);
// rolls: drill rolls (0: none; RATCHETS off)
BytePass bytePassAt(const BytePatch &, long long pass, float density, float rolls = 0);
uint32_t byteHits(const BytePatch &, float density);   // pass 0's hits
const char *byteGrooveName(int groove);

// ---- the voice
struct ByteCtx {
  double frame = -1;                // the transport's frame at the render's start (< 0: no clock)
  float bpm = 120, clock = 1, swing = 0;
  int direction = 0;
  bool running = false;
  uint32_t trigger = 0;             // the TRIGGER button's serial: changed, the selected pad sounds
  int triggerPad = 0;
  int transpose = 0;                // TUNE, semitones
  float density = .3f;              // the share the FEEL's DENSITY asks for (feelBreakShare)
  float swell = 0;
  float complexity = 0;bool noRatchets = true;float ratchet = 0;
  std::array<float, ByteMacros> macro{};
  bool rewind = false, hush = false;
  const ByteKit *kit = nullptr;
};
struct ByteView {
  std::array<int8_t, ByteLoopMax> steps{};    // this pass: -1 rest, else the STATE (accents +8)
  int length = 0, step = -1, state = -1;
  std::array<float, BytePads> padLed{};
  float out = 0, trigLed = 0;
};
// One sampler voice: SunVox's Sampler as Relic Waves sets it up (smp.sunsynth).
struct ByteSampler {
  const ByteSound *snd = nullptr;
  double pos = 0;bool back = false;           // the play head; ping-pong going backwards
  float note = 60, pitchBase = 0;             // the note struck, the STATE's pitch it was struck at
  float lvl = 1, pan = 0, rev = 0, echo = 0, vel = 1;
  int tickScale = 40, tickLen = 275, tickPos = 0, tick = 0;
  float gFrom = 0, gTo = 0;                   // this tick's gain ramp
  int fade = 65536;bool on = false, keyDown = false;
  int gateLeft = 0;                           // frames until the key is let go
  int vibPos = 0;float vib = 0;               // the instrument's vibrato (pitch units of 1/256 semitone, x4)
  int click = 0, clickLen = 32;bool stopping = false;   // the anticlick: in at the start, out when stolen
  int pad = 0;uint32_t age = 0;
  bool follow = false;float base[3] = {};     // following a GLIDE: the STATE's PITCH, LEVEL and PAN it started from
};
struct ByteVoice {
  // n frames (up to 512): `out` the dry row (stereo); rev / echo the RELIC FX sends (stereo).
  void render(const BytePatch &, const ByteCtx &, float *out, float *rev, float *echo, int n);
  ByteView view;
  HolosRowSignal sig;
  ByteSampler v[ByteVoices + 2];uint32_t started = 0;   // (the last two: voices stolen, fading out)
  std::array<const ByteSound *, BytePads> seen{};   // the kit's sounds: a pad swapped fades out what plays it
  // the STATE playing (glided), and the glide under way
  std::array<float, ByteStateParams> cur{}, from{}, to{};
  bool curSet = false;int glideLeft = 0, glideLen = 0, stateNow = 0, chainPrev = 0;
  // the pass worked out (once a pass)
  BytePass pass;long long passNo = LLONG_MIN;uint32_t passKey = 0;
  float dcX[2]{}, dcY[2]{};
  FeelTurns turns;
  long long lastStep = -(1LL << 62);double lastStepLen = 0;
  uint32_t seenTrigger = 0;bool triggerSeen = false;
  AmaltheaWalk walk{};int walkDirection = -1;uint32_t walkSeed = 0;
  // hits due inside a step but after this render (a triplet's or a 32nd's): kept for the next ones
  struct Pending { double at;float vel;int state;bool glide, hit;double len; };
  std::array<Pending, 64> pend{};int pendN = 0;
};

// ---- the RELIC FX bus (byteme_dsp.cpp): Relic Waves' reverb branch and XEcho, one for every BYTEME row
struct ByteFx {
  ByteFx();
  ~ByteFx();
  // rev / echo: the sends of every row, summed (stereo, n frames); out: the returns (stereo, added)
  // reverb, echo: Relic's REVERB and ECHO (0 .. 100) that set the space's feedback and damping
  void render(const float *rev, const float *echo, float *out, int n, float reverb, float echo2);
  bool quiet() const;
  struct Impl;
  std::unique_ptr<Impl> impl;
};
} // namespace amalthea
