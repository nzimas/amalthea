#pragma once
// ATTIC's sound engine (docs/ATTIC.md): a chain of multichannel processors brought to life by modulators, after
// INA GRM's Atelier. Every algorithm, constant and parameter range here follows our study of Atelier
// (~/tools/atelier_re/spec/*.md): written anew, nothing of theirs copied. The engine knows nothing of the
// appliance around it: tools/attic_render.cpp runs it on the Mac against the real plug-in's renders.
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
namespace amalthea {

// The processors (saved by number: append only) and the modulators.
enum AtticKind : int { AkGen, AkComb, AkBand, AkPitch, AkTime, AkPlay, AkGain, AkHole, AkClone, AkPhase, AkSpace, AkDist, AkCrush, AkFilter, AkShift, AkFreeze, AkRings, AkWarps, AkXr, AkMelt, AkMince, AkVibra, Ak914, AkGong, AkPlaits, AkSyncla, AkGendyn, AtticKinds };   // AkHole: HOLE (docs/HOLE.md); AkDist: DIST (docs/DIST.md); AkCrush: CRUSH (docs/CRUSH.md); FILTER, SHIFT, FREEZE, RINGS, WARPS, XR, MELT, MINCE, VIBRA, 914, GONG: docs/<NAME>.md; AkPlaits, AkSyncla, AkGendyn: PLAITS, SYNCLA, GENDYN (docs/ATTIC.md)
inline bool atticIsVault(int kind) { return kind == AkSyncla || kind == AkGendyn; }   // (a unit: one of VAULT's machines, with a patch of its own)
inline bool atticIsSource(int kind) { return kind == AkGen || kind == AkPlay || kind == AkPlaits || atticIsVault(kind); }   // (the modules that make sound: a REVERB send, a LEVEL)
// After Atelier's three (DRIFT, STRIKE, MACRO: AGITATION, PEAK, CONTROL by plainer names), Attic for iOS's own: LFO,
// FOLLOW, STEPS, CHAOS (attic_mod.cpp). Saved by number: append only. (Attic for iOS's TILT, eighth there, needs a device
// that leans.)
enum AtticModKind : int { AmAgitation, AmPeak, AmControl, AmLfo, AmFollow, AmSteps, AmChaos, AtticModKinds };
// 914 (docs/914.md): its bands are its units, each in its place: a low pass, twelve band passes, a high pass.
constexpr int Atti914Bands = 14;
float atti914Hz(int band);                // 80, 125, 175 ... 5600, 8000
const char *atticKindName(int kind);      // GEN, COMB ...
bool atticSpaceAvailable();               // SPACE: offered (retired: only with AMALTHEA_SPACE, and SpaceFields' data here)
// SYNCLA and GENDYN: their patches (VAULT's recipes, by their numbers there) and how far VARIANT goes. Whether a patch sounds on
// under a held key, and the seconds it takes to rise.
constexpr int AtticSynclaPatches = 252, AtticGendynPatches = 224, AtticVaultVariants = 999;
constexpr int atticVaultPatches(int kind) { return kind == AkGendyn ? AtticGendynPatches : AtticSynclaPatches; }
const char *atticVaultPatch(int kind, int patch);
const char *atticVaultFamily(int kind, int patch);
bool atticVaultHolds(int kind, int patch);
float atticVaultRise(int kind, int patch);
// GONG (docs/GONG.md): its recorded responses, read from the card on a thread of their own. nullptr: ready (or none asked
// for); "LOADING GONG" while they are read; "NO GONG FILES" when one is missing (the module then passes its input).
const char *atticGongStatus();
void atticGongQuiet(bool);                // (this thread's engines ask for no response, using only those made: the level checks)
int atticGongFrames(int pitch, bool pillow, bool high, int mic);   // a shipped response's length (GONG's cost)
const char *atticKindTag(int kind);       // GRMGen, GRMComb ... (Atelier's element names)
const char *atticModName(int kind);       // DRIFT, STRIKE, MACRO, LFO, FOLLOW, STEPS, CHAOS
const char *atticModTag(int kind);        // GRMAgitation ...
// PLAY's RECORD (build 219): one take at a time, whichever ATTIC. The main thread arms it (making the buffer, a minute);
// the PLAY whose RECORD is on writes what reaches it into it, stereo, until it is collected or full. Collected: the
// take (stereo interleaved, at `rate`), the buffer freed.
void atticTakeArm(double seconds);
bool atticTakeArmed();
bool atticTakeFull();
float atticTakeSeconds();
std::vector<float> atticTakeCollect(int &rate);

// A parameter: Atelier's id, its range (value = min + (max - min) * p^(1/skew) for the normalised p in 0..1:
// juce's NormalisableRange with no interval) and whether there is one a unit (its id then ends in _<unit>).
enum AtticParamFlag : uint8_t { ApfUnit = 1, ApfBool = 2, ApfInt = 4, ApfSym = 8, ApfHz = 16, ApfSec = 32, ApfLog = 64 };   // ApfSym: JUCE's symmetric skew about the middle; ApfHz / ApfSec: shown as a frequency / a time; ApfLog: a logarithmic taper (CLONE's frequencies, as Replicant's)
struct AtticParamDef { const char *id; float min, max, def, skew; uint8_t flags; };
struct AtticKindDef {
  const AtticParamDef *params; int count;   // the kind's parameters
  int units;                                // the most units (cursors) it holds; 0: none (GAIN)
  int slots;                                // values a processor of the kind keeps: a unit parameter takes `units`
};
const AtticKindDef &atticKind(int kind);
const AtticKindDef &atticModKindDef(int kind);
int atticParamIndex(const AtticKindDef &, const std::string &id);        // the parameter (its base id), or -1
int atticSlot(const AtticKindDef &, int param, int unit = 0);           // its value's place in the processor's array
float atticToNorm(const AtticParamDef &, float value);
float atticFromNorm(const AtticParamDef &, float norm);

constexpr int AtticChainMax = 8, AtticModsMax = 12, AtticWiresMax = 160, AtticSlotsMax = 360;
// A wire: a modulator's output onto one parameter value (of a processor, or of another modulator), with its
// depth (-2 .. 2: -200 % .. 200 %), in the parameter's normalised range.
struct AtticWire {
  int8_t source = -1;      // the modulator
  int8_t target = -1;      // the processor in the chain, or (with toMod) the modulator
  bool toMod = false;
  int16_t slot = 0;        // the value's slot
  float scale = 0;
};
struct AtticProcessor {
  int kind = AkGen;
  bool bypass = false;
  std::array<float, AtticSlotsMax> v{};   // real values (Atelier's units), slots as atticSlot lays them out
  std::string source;                     // PLAY: the file
  // ROUTING (docs/ATTIC.md): where the processor's channels go when it has run. Channel c leaves on lane route[c]
  // (a lane is a speaker: OUTBOX output, or L / R). Drawn for the channels there are, a permutation of 0..C-1 in
  // the first C places; identity is Atelier's own (FIXED).
  std::array<uint8_t, 8> route{{0, 1, 2, 3, 4, 5, 6, 7}};
};
// The lanes a route sends C channels to: its first C places by rank (a route drawn for C is itself; one drawn for
// another count still gives a permutation of 0..C-1, in its order).
void atticRouteLanes(const std::array<uint8_t, 8> &route, int C, uint8_t *lanes);
struct AtticModulator {
  int kind = AmAgitation;
  int id = 0;                              // Atelier's id (wires name their source by it)
  std::array<float, 16> v{};
  std::string name;
};
// A sound for PLAY: interleaved frames at its own rate (loaded off the audio thread).
struct AtticSample {
  int frames = 0, channels = 1;
  double rate = 48000;
  std::vector<float> data;
};
// The Brick Pro's right stick (docs/ATTIC.md, "The right stick"): a value it moves. `v` in the chain is always what is
// heard; base is where the value stands with the stick's turn at 0 and depth how far a full turn takes it (signed: some
// go the other way), both in the parameter's normalised range. last: the value the stick left there (another one now: it
// was edited or drawn since, and the stick goes on from there).
struct AtticStickTarget {
  int8_t target = -1;      // the processor in the chain
  int16_t slot = 0;        // the value's slot
  float base = 0, depth = 0, last = 0;
};
constexpr int AtticStickLeast = 5, AtticStickMost = 20;
struct AtticPatch {
  std::vector<AtticProcessor> chain;       // in series, left to right
  std::vector<AtticModulator> mods;
  std::vector<AtticWire> wires;
  std::vector<AtticStickTarget> stick;     // what the right stick moves: never a value a wire goes into, nor a wire into one of these
  float stickTurn = 0;                     // where it is turned to, -1 .. 1
  float inputGain = 0, outputGain = 0;     // dB
  float level = 0;                         // dB: ATTIC's own trim after the output (the draws' level check)
};
AtticProcessor atticDefaultProcessor(int kind);
AtticModulator atticDefaultModulator(int kind);
// Atelier's patch format (.grmtools XML): read for the Mac comparisons; unknown elements ignored.
// Same chain, modulators and wires (kinds and places): one may take the other's values without a rebuild.
bool atticSameShape(const AtticPatch &, const AtticPatch &);
bool atticReadGrmtools(const std::string &xml, AtticPatch &, std::string &why);

// Two processors one module can serve in turn, its state kept: the same kind, PLAY's same sound, CLONE's same repeaters
// on (its memory is theirs).
bool atticSameProcessor(const AtticProcessor &, const AtticProcessor &);
// Where each module, modulator and wire of a patch comes from in the engine before (its place there, -1: a new one).
struct AtticJoin { std::vector<int> chain, mods, wires; };

// The engine: prepare once, give it a patch, process blocks of non-interleaved channels in place
// (the input in, the output out). Not thread-safe: the appliance hands it patches on the audio thread.
class AtticEngine {
public:
  AtticEngine();
  ~AtticEngine();
  void prepare(double sampleRate, int channels);
  // A new patch: every module and modulator instance built afresh (allocates; tails cut).
  void setPatch(const AtticPatch &);
  // MORPH, module by module: a patch some of whose modules, modulators and wires are another engine's, still running.
  // setPatch (main thread) builds only what is new; inherit (audio thread, before any process()) takes the rest over
  // from that engine with its state, by swapping pointers: nothing is allocated, copied twice or run twice, and the
  // other engine is then only to be deleted. The channels must be the same.
  void setPatch(const AtticPatch &, AtticJoin);
  void inherit(AtticEngine &before);
  // How much of a module is in the chain: 0, its input goes on and it does not run at all; 1, all of it (a source: its
  // own sound; a processor: its output in place of its input). Ramped over the next block.
  void setPresence(int processor, float);
  float presence(int processor) const;
  // Each processor's place in the patch the user sees, -1 one that is leaving (none given: its own).
  void setPlaces(std::vector<int>);
  // The same shape (atticSameShape) with new values and depths: no allocation, every state kept (MORPH, edits).
  void setValues(const AtticPatch &);
  // How long a bypass or a route changed from now on takes to cross over (MORPH); 0: their own 20 and 30 ms.
  void setBlendTime(float seconds);
  // The screen's view, read after process(): a parameter's value as last evaluated, modulation in (unit: whose
  // copy; a unit's own parameter is its slot already), and a modulator's latest output (-0.5 .. 1).
  float liveValue(int processor, int slot, int unit = 0) const;
  float liveModulator(int mod) const;
  // PLAY's sound, by its processor's `source` (kept across patches; the engine holds a reference).
  void setSample(const std::string &source, std::shared_ptr<const AtticSample>);
  // Every pitch snapped into a key (PARLIAMENT): root 0..11, mask bit k = k semitones above it; mask 0 = free.
  void setKey(int root, uint16_t mask);
  // The tempo CLONE follows (PARLIAMENT, BPM); 0: CLONE's own TEMPO.
  void setTempo(float bpm);
  // io: `channels` pointers of `frames` samples each, any frames count. send (optional, `channels` pointers too):
  // the master REVERB's sends, written (not added): every source's (GEN, PLAY) output after its routing times its
  // SEND, then the same OUTPUT, level and start-up gains as the chain's output (docs/ATTIC.md, Build 183).
  void process(float *const *io, int frames, float *const *send = nullptr);
  // The Brick Pro's DJ filter may lock to one of this engine's modules (ATTIC itself; a PARLIAMENT seat's engine no).
  void setDjLockable(bool);
  struct Impl;
private:
  std::unique_ptr<Impl> impl;
};
} // namespace amalthea
