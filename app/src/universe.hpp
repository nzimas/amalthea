#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// UNIVERSE, the twelfth appliance (docs/UNIVERSE.md): a modular system assembled anew for every patch, after VCV Rack.
//
// Unlike HOLOS (a fixed chain of places), a UNIVERSE is a free graph: up to UniModulesMax modules of any kind and the
// CABLES between them. Any output goes to any number of inputs; an input takes the sum of its cables, each with its own
// depth; every knob is an input too. A cable that closes a loop reads the block before (32 frames), so any feedback may be
// patched. Signals are Rack's: audio -1 .. 1 (Rack's 5 V is 1), control likewise, a gate high above .5, pitch .2 an octave
// (Rack's 1 V), 0 the middle C.
//
// The patches come from RECIPES (universe_recipes.cpp, universe_seeds.inc): small descriptions of a system, with choices and
// ranges, each draw of one another patch. Once PLAY is pressed a patch plays itself, and EVOLVE moves it through time.
#include "speakers.hpp"
#include <array>
#include <atomic>
#include <cstdint>
#include <memory>
#include <functional>
#include <string>
#include <thread>
#include <vector>
namespace amalthea {

constexpr int UniModulesMax = 28, UniCablesMax = 72, UniParams = 8, UniIns = 10, UniOuts = 6;
constexpr int UniSpeakers = 8;             // OUTPUT's jacks 2 .. 9: a speaker each, those the app finds (LEFT and RIGHT: all of them)
constexpr int UniKnob = 16;               // a cable's input: 0 .. UniIns - 1 a jack, UniKnob + p the knob p
constexpr int UniSnapshots = 64, UniSessionSlots = 64, UniRackTracks = 2;   // (PARLIAMENT seats two)
constexpr uint32_t UniverseAccent = 0x4fd8c4;

// The kinds of module. (Saved by number: append only.)
enum UniKind : int {
  UkNone,
  // sources
  UkVco, UkWave, UkComplex, UkOperator, UkHarmon, UkSwarm, UkNoise, UkDust, UkCrackle, UkRungler, UkChaos, UkAttract, UkMacro, UkRings, UkBody, UkString, UkChoir, UkNoInput,
  UkRadio, UkTape, UkGrains, UkPulses,
  // filters and shapers
  UkLadder, UkMulti, UkBank, UkVowel, UkLpg, UkFolder, UkRing, UkMeld, UkShifter, UkCrush, UkComb, UkPhaser, UkChorus, UkDrive, UkChord, UkVocoder,
  // time and space
  UkEcho, UkPlate, UkSpring, UkClouds, UkLoop, UkReverse, UkPitch,
  // modulation
  UkLfo, UkPhases, UkEnv, UkFunction, UkRandom, UkWalk, UkHold, UkSlew, UkFollow, UkBounce, UkConduct,
  // sequence, clock and logic
  UkClock, UkDivide, UkEuclid, UkTuring, UkMarbles, UkSeq, UkSwitch, UkLogic, UkQuant, UkBurst, UkCoin,
  // mixing
  UkMixer, UkStereo, UkVca, UkPan, UkMatrix, UkFade, UkOffset, UkScope, UkOut,
  // build 233: matter, places and time
  UkWavesets, UkDuffing, UkFriction, UkBreak, UkThroat, UkSeparate, UkTransmit, UkSpiral, UkMemory, UkChamber, UkField, UkForm,
  UniKinds
};
enum UniRole : int { UrNone, UrSource, UrColour, UrSpace, UrMod, UrSeq, UrMix, UrOut };
enum UniJackType : uint8_t { JtAudio, JtCv, JtPitch, JtGate };
// A knob's unit (how its value is written) and law.
enum UniUnit : uint8_t { UuPlain, UuPercent, UuBipolar, UuHz, UuSec, UuPitch, UuSemis, UuWords, UuCount, UuBpm, UuRatio };
enum UniLaw : uint8_t { UlLinear, UlExp, UlStep };
struct UniParam { const char *name = nullptr; float lo = 0, hi = 1, def = .5f; uint8_t unit = UuPercent, law = UlLinear; const char *const *words = nullptr; };
struct UniJack { const char *name = nullptr; uint8_t type = JtAudio; };
struct UniKindDef {
  const char *name = "", *after = "";      // its name on the panel; the Rack modules it follows (docs)
  uint8_t role = UrNone, look = 0;         // look: the maker's style its panel is drawn in (universe_ui.cpp)
  uint32_t colour = 0x808080;
  std::array<UniParam, UniParams> p{};
  std::array<UniJack, UniIns> in{};
  std::array<UniJack, UniOuts> out{};
  int params = 0, ins = 0, outs = 0;       // (counted)
};
const UniKindDef &uniKind(int kind);
float uniCost(int kind);                   // its part of the Brick's block (0 .. 1), measured (tools/universe_render.cpp)
float uniValue(const UniParam &, float norm);        // a knob's place (0 .. 1) as its value
float uniNorm(const UniParam &, float value);
std::string uniValueText(const UniParam &, float norm);
float uniStep(const UniParam &, float norm, int d, bool coarse);
int uniKindOf(const std::string &name);    // by its name, letters and digits only, any case (-1: none)
int uniJackOf(const UniKindDef &, const std::string &name, bool output);   // an input may be a knob: UniKnob + p

struct UniModule {
  int16_t kind = UkNone;
  uint8_t row = 0;                         // the rack's row it is screwed into (0 above)
  uint32_t uid = 0;                        // the same module in another patch of this machine (it runs on)
  uint32_t seed = 1;                       // its own chance
  std::array<float, UniParams> v{};        // its knobs, 0 .. 1
  std::string source;                      // TAPE, GRAINS: the sample's path
  int8_t part = -1;                        // which module of its recipe's drawing it is (CABLE BY CABLE; -1: none)
};
struct UniCable { int8_t from = -1, out = 0, to = -1, in = 0; float depth = 1; };
// What the Brick Pro's right stick moves (as ATTIC's): a knob, where it stands with the stick in the middle, how far and
// which way a whole turn takes it, and where the stick last left it (elsewhere since: on from there).
struct UniStick { int8_t mod = -1, knob = 0; float base = 0, depth = 0, last = 0; };
constexpr int UniStickLeast = 5, UniStickMost = 20;
struct UniPatch {
  std::vector<UniModule> mod;              // in the order they stand, row by row; OUT is among them
  std::vector<UniCable> cable;
  std::vector<UniStick> stick;             // never a knob a cable goes into
  float stickTurn = 0;                     // -1 .. 1
  int recipe = 0;
  float evolve = .5f;                      // how far the patch goes by itself
  uint32_t plan = 0;                       // the seed its recipe was drawn with: what CABLE BY CABLE builds towards
};
bool uniSameShape(const UniPatch &, const UniPatch &);   // the same modules and cables (values aside)
float uniPatchCost(const UniPatch &);
std::vector<uint8_t> uniSteady(const UniPatch &);        // the voices that go on being heard, by module (universe_steady.cpp)
int uniVoices(const UniPatch &);                         // how many
void uniCheck(UniPatch &);                 // everything in its range, every cable between jacks there are, one OUT
void uniArrange(UniPatch &);               // the rows and the order in them, from how the signal runs; the cables follow

// ---- the recipes and the draws (deterministic for a seed)
enum UniFamily : int { UfAbyss, UfDrone, UfAcousmatic, UfConcrete, UfElektronik, UfLaboratory, UfRitual, UfMachine, UfCosmos, UfOrganism, UfField, UfIdm, UniFamilies };
const char *uniFamilyName(int);
int uniRecipes();
const char *uniRecipeName(int recipe);
int uniRecipeFamily(int recipe);
int uniRecipeSeed(int recipe);             // the Patchstorage patch it grew from (0: our own)
struct UniLimits { float cost = .5f; bool samples = true; int speakers = 2; };   // (speakers: beyond two, some cables go to one speaker)
constexpr UniLimits uniSeatLimits{.27f, true, 2};
UniPatch uniDraw(int &recipe, uint32_t seed, const UniLimits &);             // -1: any recipe
UniPatch uniVary(const UniPatch &, uint32_t seed, const UniLimits &);        // MUTATE: drawn again inside its recipe
UniPatch uniNudge(const UniPatch &, uint32_t seed);                          // VARIATION: some knobs of some modules, nothing else
int uniStickDraw(UniPatch &, uint32_t seed);                                  // 5 to 20 free knobs for the right stick, each its own way; how many
bool uniStickTo(UniPatch &, float turn);                                      // -1 .. 1; false: nothing moved
void uniStickTidy(UniPatch &);                                                // lets go what a cable has taken or is not there
void uniDrawModule(UniPatch &, int module, uint32_t seed);                    // its knobs and its cables' depths anew
bool uniSwap(UniPatch &, int module, uint32_t seed, const UniLimits &);       // another of its role in its place
bool uniAdd(UniPatch &, int near, uint32_t seed, const UniLimits &, int &placed);   // a module more, no cables
bool uniPull(UniPatch &, int module);                                         // a module out, its cables with it
bool uniRemove(UniPatch &, int module);                                       // what went through it goes on past it
// CABLE BY CABLE (FUNC + RIGHT / LEFT): a cable more, a cable less, always drawn; modules are left alone. For one more the
// whole patch is weighed (universe_weave.inc), and cables that are there may go elsewhere for it (moved: where to). One
// less is any of them.
UniPatch uniEmpty(int &recipe, uint32_t seed, const UniLimits &);             // nothing but OUTPUT (SHIFT + B)
UniPatch uniBare(int &recipe, uint32_t seed, const UniLimits &);              // a recipe's modules, not a cable between them
bool uniCableAdd(UniPatch &, uint32_t seed, const UniLimits &, UniCable &placed, std::vector<UniCable> *moved = nullptr);
float uniBareness(const UniPatch &);                                          // the sources that never stop by themselves and go to OUTPUT past nothing that shapes them
bool uniCableRemove(UniPatch &, uint32_t seed);
std::string uniCableName(const UniPatch &, const UniCable &);                // "LFO > CUTOFF"
std::string uniRecipeCheck(int recipe);                                       // (tests) what it names that is not there
void uniSoundPicker(std::function<std::string(uint32_t)>);                               // a sample's path for a seed (none: what TAPE and GRAINS play is made up)

// ---- the appliance
// The master REVERB (SETTINGS; the Biofield's, as in every appliance), on everything that goes to OUTPUT: 0 .. 100 each. LEVEL is
// the performer's alone: 0 in every new session, and no draw touches it. At 0 it does not run. A PARLIAMENT seat has none:
// its REVERB send goes to PARLIAMENT's.
struct UniReverb { int level = 0, decay = 35, predelay = 10, width = 100, low = 80, high = 65; };
constexpr int UniReverbFields = 6;
const char *uniReverbName(int field);      // REVERB, DECAY, PREDELAY, WIDTH, LOW, HIGH
int &uniReverbField(UniReverb &, int field);
struct UniverseState {
  UniPatch patch;
  uint32_t seed = 1, nextUid = 1;
  float level = .8f, fade = 4.f;           // OUTPUT; CROSSFADE, the seconds from one patch to the next
  float pan = 0, delaySend = 0, reverbSend = 0;   // a PARLIAMENT seat's
  UniReverb reverb;                        // the master REVERB (standalone)
  int root = 0, scale = 2;                 // KEY (standalone; a seat is in PARLIAMENT's)
  bool playing = false;
  bool building = false;                   // CABLE BY CABLE: a new patch begins with no cables
  uint64_t revision = 0, born = 0;
  std::array<std::shared_ptr<const UniverseState>, UniSnapshots> snap{};
  int snapSlot = 0, activeSnap = -1;
  UniLimits limits;                        // not saved: the host's
  // the editor's (universe_editor.cpp). Not saved.
  int selected = 0, knob = 0;
  uint8_t cables = 0;                      // A: 0 every cable, 1 the chosen module's, 2 none
  bool confirmRemove = false;
  UniCable lastCable{}; uint64_t cableSerial = 0;   // the cable just patched, shown lit for a moment
  std::vector<UniCable> movedCables;                // and those that went elsewhere for it
  int settingsTab = 0, settingsField = 0, reverbField = 0, outboxField = 0;
  int sessionSlot = 0, activeSession = -1, sessionRequest = 0;
  bool sessionNew = false;
  std::array<uint8_t, UniSessionSlots> sessionState{};
  SpeakerSettings speakers;
  int turned = 0; double turnedAt = 0; int turns = 0;   // a knob held turning goes faster
  float scroll = -1, cableGlow = 0;        // the screen's: where the rack stands, the new cable's light
  uint64_t touched = 0;                    // moves with every turn of a knob (its value is shown large for a while)
  // what the audio reports: each knob as it is moved, each module's lamp, its picture (a pattern, a scope)
  struct View {
    std::array<std::array<float, UniParams>, UniModulesMax> knob{};
    std::array<float, UniModulesMax> lamp{};
    std::array<std::array<float, UniOuts>, UniModulesMax> out{};
    std::array<float, 96> scope{};
    std::array<uint32_t, UniModulesMax> uid{};
    std::array<uint8_t, UniModulesMax> step{};
    std::array<uint32_t, UniModulesMax> pattern{};
    float meter = 0, left = 0, right = 0, cost = 0;
    std::array<float, UniSpeakers> speaker{};   // each speaker's, in the order of their channels
    uint32_t section = 0;
  } view;
};
enum UniSetting : int { UsfBuild, UsfLevel, UsfEvolve, UsfFade, UsfRoot, UsfScale, UsfPan, UsfDelay, UsfReverb, UsfMaster };   // (UsfReverb: a seat's send; UsfMaster: the master REVERB's LEVEL)
enum UniSettingsTab : int { UstSetup, UstReverb, UstSpeakers, UniSettingsTabs };
int uniSettingFields(bool hosted, int *fields);
void uniBlank(UniverseState &, uint32_t seed, UniLimits = {});   // a patch drawn from any recipe, nothing playing
void uniTake(UniverseState &, const UniverseState &);              // the machine of one into the other (cursors, banks stay)
void uniNumber(UniverseState &);                                   // a number for every module that has none
std::shared_ptr<const UniverseState> uniKeep(const UniverseState &);   // a copy of the machine alone
std::string universeSessionPath(const std::string &root, int slot);
bool saveUniverse(const UniverseState &, const std::string &root, int slot, std::string &error);
bool loadUniverse(UniverseState &, const std::string &root, int slot, std::string &error);
std::array<uint8_t, UniSessionSlots> scanUniverse(const std::string &root);
} // namespace amalthea
