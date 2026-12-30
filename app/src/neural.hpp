#pragma once
// NEURAL, DRUMATIC's fourth engine (docs/DRUMATIC.md): one row is a whole Axon 3 (Audio Damage, release 3.0; its user
// guide, and the parameter set its plug-in exposes): seven neurons wired into a network, each with its own percussion
// voice. A row of NEURAL is a whole kit, not one drum.
//
// The neuron sequencer. Neuron 1 hears the row's clock (its CLOCK: 1/16 at 1X). Every neuron counts the pulses it
// hears; when the count passes its THRESHOLD (0 .. 16) it fires: it sends a pulse to each neuron that listens to it,
// strikes its voice (by its LIKELIHOOD, at its VELOCITY less a share drawn by VEL RAND, with RATCHET repeats now and
// then), and its count goes back to 0. OFFSET is where the count starts when the sequencer is reset: when the row
// starts, and every RESET bars (NEVER, 1, 2, 4, 8). A network has no loops. Nothing runs free: the pulses are the
// clock's, and the draws (likelihood, velocity, ratchets) are keyed to the pulse's place since the last reset, so a
// reset loop repeats as it is.
//
// The voice (one per neuron, monophonic):
//
//   MOD (sine) ─FM─► OSC (sine / triangle) ─ TIMBRE (fold X, crush Y) ─┐          ┌─ KLIK (a click, low-passed)
//    ▲FM ENV        ▲BEND ENV  ▲FM BUSS IN   ×OSC AMP ENV  ×AM BUSS IN ├─ MIX ─ FILTER (LP / BP / HP) ─┴─ LEVEL, PAN ─ out
//   NOISE: six square oscillators (the 606/808 cymbal) + white ────────┘  (or the noise alone through the filter)
//          × NOISE AMP ENV                                                 FREQ moved by the noise env, the bend env
//                                                                          or the oscillator's own signal
//
// Each voice adds its output to the FM BUSS and the AM BUSS by its OUT knobs and takes them back by its IN knobs, so
// the voices modulate each other in the rhythm of the network. Envelopes fall to nothing in their DECAY (10 ms .. 2 s),
// bent by their SHAPE (-1 a fast fall .. +1 a held one); the amp envelopes rise in their ATTACK (0 .. 25 ms).
//
// Plain integers in their own units (Hz, ms, percent, tenths of a semitone); the voice is a fixed-size struct with no
// allocation.
#include "holos.hpp"
#include "rhythm_feel.hpp"
#include <array>
#include <cstdint>
#include <string>
namespace amalthea {

constexpr int NeuralNeurons = 7, NeuralMaxThreshold = 16;
// A voice's controls, in its panel's order (saved by number: append only).
enum NeuralVoiceParam : int {
  NvTune,          // tenths of a semitone (MIDI note x 10): 20 Hz .. 1500 Hz
  NvQuant,         // the keyboard button: TUNE in semitones, and the session's key on top
  NvWave,          // SINE / TRIANGLE
  NvFmRatio,       // x 100: 0.25 .. 6 (the FM pad's X)
  NvFmAmount,      // x 100: 0 .. 10 (its Y: the modulator's depth, radians)
  NvBendAmount,    // -100 .. 100 (up to four octaves above or below, falling to the note)
  NvBendDecay, NvBendShape,
  NvOscAttack,     // tenths of a ms: 0 .. 25 ms
  NvOscDecay, NvOscShape,
  NvModDecay, NvModShape,   // the FM ENV
  NvKlikTone, NvKlikLevel,  // 0 .. 100
  NvShaperX, NvShaperY,     // the TIMBRE pad: X a fold (a resonant tone), Y a bit crusher: 0 .. 100 (Y to 95)
  NvFilterFreq,    // Hz: 28 .. 20000
  NvFilterRes,     // 0 .. 100
  NvFilterModSrc,  // NOISE ENV / BEND ENV / OSC
  NvFilterModDepth,// -100 .. 100
  NvFilterType,    // LP / BP / HP
  NvNoisePitch,    // semitones: -12 .. 12
  NvNoiseMix,      // the metal stack (0) .. white (100)
  NvNoiseAttack, NvNoiseDecay, NvNoiseShape,
  NvFmOut, NvFmIn, NvAmOut, NvAmIn,   // 0 .. 100
  NvOscNoise,      // the oscillator (0) .. the noise (100)
  NvRouting,       // NOISE (only the noise through the filter) / OSC+NOISE
  NvLevel,         // 0 .. 100
  NvPan,           // -100 .. 100
  NvSend,          // 0 .. 100: to the DELAY (post fader)
  NvMute, NvSolo,
  NeuralVoiceParams
};
// A neuron's controls (saved by number: append only).
enum NeuralNeuronParam : int {
  NnThreshold, NnOffset,      // 0 .. 16
  NnLikelihood,               // 0 .. 100 %
  NnVelocity,                 // 0 .. 127
  NnVelRand,                  // 0 .. 100 %
  NnRatchetChance,            // 0 .. 100 %
  NnRatchetSize,              // 1/8, 1/4, 1/2, 1, 2, 4 clock steps
  NnRatchets,                 // repeats, 0 .. 8
  NeuralNeuronParams
};
enum NeuralFilter : int { NfLow, NfBand, NfHigh, NeuralFilters };
enum NeuralModSrc : int { NmNoiseEnv, NmBendEnv, NmOsc, NeuralModSrcs };
constexpr int NeuralResets = 5;       // NEVER, 1, 2, 4, 8 bars
constexpr int NeuralRatchetSizes = 6;
constexpr int NeuralMacros = 9;       // the MOD MATRIX's first nine destinations
// The kinds of drum a voice is drawn as (saved by number: append only).
enum NeuralRole : int { NrKick, NrSnare, NrHat, NrOpenHat, NrClap, NrTom, NrBlip, NrZap, NrBell, NrBass, NrClick, NrMetal, NrRim, NeuralRoles };
const char *neuralRoleName(int role);

struct NeuralPatch {
  std::array<std::array<int16_t, NeuralVoiceParams>, NeuralNeurons> v{};
  std::array<std::array<int16_t, NeuralNeuronParams>, NeuralNeurons> n{};
  std::array<uint8_t, NeuralNeurons> to{};   // neuron i sends its pulses to the neurons in to[i] (a mask; no loops)
  std::array<int8_t, NeuralNeurons> role{};  // the kind of drum each voice was drawn as (NeuralRole), for redraws
  int16_t reset = 2;                         // NEVER, 1, 2, 4, 8 bars
  int16_t shift = 0;                         // pulses already counted at each reset (the pattern turned)
  int16_t recipe = 0;
  uint32_t seed = 0;                         // the last whole draw's (0: never drawn)
};

// ---- the controls (the editor, the screens and the sessions ask)
const char *neuralVoiceName(int param);         // its whole name
const char *neuralVoiceLabel(int param);        // its name on the panel
const char *neuralNeuronName(int param);
const char *neuralNeuronLabel(int param);
int neuralVoiceSteps(int param);                // 0: continuous; else how many choices
int neuralNeuronSteps(int param);
bool neuralVoiceCentred(int param);
std::string neuralVoiceText(const NeuralPatch &, int neuron, int param);
std::string neuralNeuronText(const NeuralPatch &, int neuron, int param);
float neuralVoiceBar(const NeuralPatch &, int neuron, int param);   // 0 .. 1
float neuralNeuronBar(const NeuralPatch &, int neuron, int param);
void neuralVoiceStep(NeuralPatch &, int neuron, int param, int dir, bool coarse = false);
void neuralNeuronStep(NeuralPatch &, int neuron, int param, int dir, bool coarse = false);
void neuralCheck(NeuralPatch &);                // every value in its range, the network without loops (a session read)
const char *neuralResetName(int reset);
int neuralResetBars(int reset);                 // 0: NEVER
const char *neuralMacroName(int macro);
std::string neuralNoteName(int tenths);         // C4, F#2 ...
// The network: may `from` send to `to` (no loop, not itself)? Toggle it (false: it would make a loop).
bool neuralCanConnect(const NeuralPatch &, int from, int to);
bool neuralToggle(NeuralPatch &, int from, int to);
int neuralConnections(const NeuralPatch &);
uint8_t neuralReached(const NeuralPatch &);     // the neurons a pulse from the clock can reach (neuron 1's included)

// The panel: the network, then the selected neuron's sections.
constexpr int NeuralSections = 7;
enum NeuralSection : int { NsecNetwork, NsecNeuron, NsecOsc, NsecEnv, NsecNoise, NsecFilter, NsecMix };
const char *neuralSectionName(int section);
const char *neuralSectionShort(int section);
// A section's controls: values < 100 a voice's param, >= 100 a neuron's (100 + param). NETWORK has none.
int neuralSectionControls(int section, int *list);
constexpr int NeuralNeuronControl = 100;

// ---- the recipes and the draws (deterministic for a seed)
int neuralRecipes();
const char *neuralRecipeName(int recipe);
int neuralRecipeOfRole(int role, uint32_t seed);    // a recipe for a row of that role (HolosDrumRole)
int neuralRecipeRole(int recipe);                   // the role it stands in for (its first voice's: a kick, mostly)
void neuralDraw(NeuralPatch &, uint32_t seed, int recipe);   // a whole row (-1: any recipe)
void neuralDrawRhythm(NeuralPatch &, uint32_t seed, const HolosFeel * = nullptr);   // a new network and thresholds, never the same rhythm
// DRUMATIC's FEEL: DENSITY moves the thresholds (neuron 1's last) and then the LIKELIHOODs until the voices play its
// share of the pulses on average; RATCHETS off: no repeats; on: each neuron's chance from their share. COMPLEXITY is the
// player's (NeuralCtx).
void neuralApplyFeel(NeuralPatch &, const HolosFeel &, int avoid = -1);   // avoid: a threshold neuron 1 must not take
float neuralPlayedShare(const NeuralPatch &);   // the voices' share of the pulses, on average
void neuralVary(NeuralPatch &, uint32_t seed, float amount); // the voices moved, the network kept
void neuralDrawSection(NeuralPatch &, int neuron, int section, uint32_t seed);   // SHIFT + B held
void neuralThresholds(NeuralPatch &, int d);        // every threshold one more (sparser) or one less (denser)

// ---- the sequencer, off the audio thread too (the tests, "the same rhythm")
struct NeuralSeq {
  std::array<uint8_t, NeuralNeurons> count{};
  // One pulse of the clock into neuron 1: the mask of the neurons that fire.
  uint8_t pulse(const NeuralPatch &);
  void reset(const NeuralPatch &);                  // the counts at their OFFSETs (then SHIFT pulses counted)
};
// The rhythm as it stands: which neurons fire on each of the first `pulses` pulses after a reset.
void neuralPattern(const NeuralPatch &, uint8_t *fires, int pulses);
// A pulse's draws: does it sound, at what velocity, ratcheted how (keyed to the pulse's place since the reset).
struct NeuralHit { bool sound = false;float velocity = 0;int repeats = 0;float spacing = 1; };
NeuralHit neuralHitAt(const NeuralPatch &, int neuron, long long place, float likelihoodScale = 1);

// ---- the voices
struct NeuralCtx {
  double frame = -1;                // the transport's frame at the render's start (< 0: no clock)
  float bpm = 120, swing = 0;
  float clock = 1;                  // the row's CLOCK: steps per sixteenth (1/8 .. 4)
  bool running = false;             // PLAY: the clock steps
  uint32_t trigger = 0;int triggerNeuron = 0;   // the TRIGGER button's serial: changed, that neuron's voice is struck
  int transpose = 0;                // TUNE, semitones
  int root = 0, scale = 0;          // the session's key (QUANT voices)
  std::array<float, NeuralMacros> macro{};   // the LFOs through the MOD MATRIX, -1 .. 1
  bool rewind = false;              // PERFORMANCE: the transport jumped back
  bool hush = false;                // GATE: the clock steps on, but no hit sounds
  float swell = 0;                  // the FEEL's: how hard hits are, by smooth noise (habits.hpp)
  float complexity = 0;             // DRUMATIC's FEEL: how often a bar plays up (rhythm_feel.hpp)
  bool noRatchets = false;          // ... and RATCHETS off: never a repeat
};
struct NeuralView {
  std::array<uint8_t, NeuralNeurons> count{};   // each neuron's count now
  std::array<float, NeuralNeurons> fire{};      // each neuron's last firing, fading (0 .. 1)
  std::array<float, NeuralNeurons> ratchet{};   // its last ratchet repeat, fading
  std::array<float, NeuralNeurons> env{};       // its voice's loudness, 0 .. 1
  float out = 0;
  long long pulse = -1;                          // the pulse heard last (-1: stopped)
};
struct NeuralVoices {
  // n frames (up to 512) of stereo into `out`, the DELAY sends (stereo, post fader) into `send`.
  void render(const NeuralPatch &, const NeuralCtx &, float *out, float *send, int n);
  NeuralView view;
  HolosRowSignal sig;               // this render's hits and level
  // ---- state
  struct Voice {
    bool on = false;int quiet = 0;
    uint32_t n = 0;                 // frames since the hit
    float velocity = 1;
    float pc = 0, pm = 0;           // phases (0 .. 1)
    float s1 = 0, s2 = 0;           // the filter
    float klikLp = 0;
    float metal[6] = {};            // the noise stack's phases
    uint32_t white = 1;
    float last = 0;                 // its output, for the busses
    // the envelopes at control rate: their values, their slopes, frames to the next update
    float bend = 0, dBend = 0, mod = 0, dMod = 0, amp = 0, dAmp = 0, namp = 0, dNamp = 0, inc = 0, dInc = 0;
    int ctl = 0;
  };
  Voice voice[NeuralNeurons];
  NeuralSeq seq;long long seqAt = -(1LL << 62);   // the pulse the counts stand after
  long long startStep = 0;                        // NEVER: the row's first pulse (its counts start there)
  struct Memo { long long at = -1;uint8_t fired = 0; };
  std::array<Memo, 64> memo{};                    // the last pulses' fires (COMPLEXITY's turns play some again)
  FeelTurns turns;
  struct Pending { double at;int8_t neuron;bool repeat;float velocity; };
  Pending pending[48];int pendingN = 0;          // ratchet repeats still to come
  long long lastStep = -(1LL << 62);double lastStepLen = 0;
  uint32_t seenTrigger = 0;bool triggerSeen = false;
  float fmBus = 0, amBus = 0;
  float ms = 0, lowTone = 0, trim = 1, trimNow = 1;
  uint32_t seenSeed = 0;
};
} // namespace amalthea
