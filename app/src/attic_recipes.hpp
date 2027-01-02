#pragma once
#include <vector>
// ATTIC's recipes (attic_recipes.cpp): whole patches drawn after the families of Atelier's factory patches, a
// variation inside a recipe, and one processor or modulator drawn anew. Every draw is bounded in CPU (a cost
// model, atticCost) and made playable.
#include "attic_engine.hpp"
#include <array>
#include <cstdint>
#include <functional>
#include <string>
namespace amalthea {
constexpr int AtticBookSize = 266;
// Saved by number: append only.
enum AtticRecipe : int { ArSwarm, ArCascade, ArStrike, ArCloud, ArSequence, ArTape, ArResonantSample, ArHole,
                         ArHoleDrone, ArHoleHits, ArHolePair, ArHoleSample, ArClone, ArCloneSample, ArClonePair, ArPhase, ArPhaseSample,
                         ArSpace, ArSpaceSample, ArDist, ArDistSample, ArCrush, ArCrushSample,
                         ArFilter, ArFilterSample, ArShift, ArShiftSample, ArFreeze, ArFreezeSample, ArRings, ArRingsSample,
                         ArWarps, ArWarpsSample, ArXr, ArXrSample, ArMelt, ArMeltSample, ArMince, ArMinceSample, ArVibra, ArVibraSample, Ar914, Ar914Sample, Ar914Chase,
                         ArGong, ArGongSample, ArGongFactory, ArPlaits, ArPlaitsChain, ArSyncla, ArSynclaChain, ArGendyn, ArGendynChain,
                         ArBook, AtticRecipes = ArBook + AtticBookSize };   // (ArBook on: attic_recipe_book.inc, in its order. Sessions keep the index)
// What a patch is about. A draw picks a family first: STRUCK .. DUETS are the book's; STUDIES (one module at work) and most DRONES came before it.
enum AtticFamily : int { AfStruck, AfRhythm, AfLines, AfBroken, AfGesture, AfVoices, AfMetals, AfGrains, AfSounds, AfDuets, AfStudies, AfDrones, AtticFamilies };
const char *atticRecipeName(int recipe);   // SWARM, CASCADE ...
bool atticRecipeReady(int recipe);         // its processors are built (the others are skipped by "any")
int atticRecipeFamily(int recipe);         // AtticFamily
const char *atticFamilyName(int family);
bool atticRecipeReads(int recipe);         // the book's: every word of its score is known

// ROUTING (SESSION SETTINGS; saved by number: append only): how each processor's channels are sent to the speakers
// when it is drawn. FIXED: channel c on speaker c (Atelier's own); NEAR: channels trade places with a neighbouring
// speaker; ROTATE: the whole picture turned round the speakers; RANDOM: any channel to any speaker.
enum AtticRouting : int { AtrFixed, AtrNear, AtrRotate, AtrRandom, AtticRoutings };
const char *atticRoutingName(int routing);
// A processor's route drawn for `channels` speakers; every processor's (a new routing, the speakers changed).
void atticDrawRoute(AtticProcessor &, int routing, int channels, uint32_t seed);
void atticDrawRoutes(AtticPatch &, int routing, int channels, uint32_t seed);

// The CPU a patch may take: atticCost over `channels` stays under `cost` (standalone: the Brick's block at 8 channels
// with room for the rest; a PARLIAMENT seat: a share of it at 2 channels).
// Standalone: 0.55 of the block less the master REVERB's (1.3 times TAL's 0.043 of build 183 on the Mac).
struct AtticBudget { float cost = 0.494f; int channels = 8; int speakers = 2; };   // speakers: there now (the draws cover them)
constexpr AtticBudget atticSeatBudget{0.15f, 2};
// SHIFT + X held: a whole new patch (recipe -1: any ready recipe; `recipe` receives the one drawn).
// `past`: the recipes drawn of late, the last one last, and the kinds of the patch there is: a draw by chance keeps off them.
struct AtticPast { std::vector<int> recipes, kinds; };
constexpr size_t AtticPastRecipes = 24;
AtticPatch atticDrawPatch(int &recipe, uint32_t seed, AtticBudget = {}, const AtticPast &past = {});
// FUNC + X held: the same recipe and chain, its values, modulators and wires drawn again around what they are.
AtticPatch atticVary(const AtticPatch &, int recipe, uint32_t seed);
// The modulators only (their values and their wires' depths); the processors as they are. Loudness kept as atticVary.
AtticPatch atticVaryModulators(const AtticPatch &, int recipe, uint32_t seed);
// X held: processor `index` of the chain drawn anew in its kind (units, values, and the wires into it).
void atticRedrawProcessor(AtticPatch &, int recipe, int index, uint32_t seed, AtticBudget = {});
// SHIFT + B held: processor `index` replaced by one of another kind in the same role (source for source, effect for
// effect), drawn as its recipe would, its wires drawn anew; false when nothing else would sound (the patch kept).
// `kind` >= 0: that kind (the picker), else one of another kind in the same role.
bool atticReplaceProcessor(AtticPatch &, int recipe, int index, uint32_t seed, AtticBudget = {}, int kind = -1);
// The + and - tiles: up to AtticManualMax processors (a new one at the end; one removed, down to none).
constexpr int AtticManualMax = 6;
bool atticAddProcessor(AtticPatch &, int recipe, int kind, uint32_t seed, AtticBudget = {});
bool atticRemoveProcessor(AtticPatch &, int index);
// FUNC + RIGHT / LEFT on a module: a unit (channel) switched on and drawn as the recipe would draw one of this kind
// (the first one off), or a unit at random switched off (never the last). False: none to add / remove.
bool atticAddUnit(AtticPatch &, int recipe, int index, uint32_t seed, AtticBudget = {});
// More than two speakers (two Bluetooth speakers, an OUTBOX 8): each module's units switched on until every speaker
// has one of its own (CLONE, PHASE and XR: a unit a pair of channels), as far as the kind holds units and the CPU budget
// allows. A new unit takes a neighbour's values with its place moved a little, and its modulation (threadUnit). In
// stereo nothing changes. only: that processor alone (-1: all). Sources (GEN, PLAY, PLAITS) given more units are trimmed to
// keep their loudness. Every draw does it (b.speakers); the main loop too when speakers are added.
void atticCoverSpeakers(AtticPatch &, int speakers, uint32_t seed, AtticBudget = {}, int only = -1);
bool atticRemoveUnit(AtticPatch &, int index, uint32_t seed);
// SHIFT + F1 / F2: processor `from` swapped with its neighbour `to` (one place along); the wires follow them.
void atticMoveProcessor(AtticPatch &, int from, int to);
// MODULATORS' + and -: one of `kind` added, its threads into processor `target` (between one and all its nodes);
// one removed with its wires.
bool atticAddModulator(AtticPatch &, int recipe, int kind, int target, uint32_t seed);
bool atticRemoveModulator(AtticPatch &, int index);
// A new patch of `kinds`, in order, from `recipe` (-1: any ready one).
AtticPatch atticDrawPatchKinds(int &recipe, uint32_t seed, const std::vector<int> &kinds, AtticBudget = {});
bool atticSoundsAvailable();   // HARVESTER sounds on the card (PLAY can be drawn)
// X held on a modulator: drawn anew in its kind, its wires out redrawn.
void atticRedrawModulator(AtticPatch &, int recipe, int index, uint32_t seed);
// The Brick Pro's right stick. Its targets drawn anew (the old ones let go where they are): 5 to 20 values of the
// modules that sound, none of them one a modulator moves, some going up and some down as it turns. Fewer when fewer are
// free. Returns how many. Every draw of a modulator's wires keeps off them in turn (atticStickHolds).
int atticDrawStick(AtticPatch &, uint32_t seed);
bool atticStickHolds(const AtticPatch &, int processor, int slot);
// The stick turned to `turn` (-1 .. 1): its targets moved. False: nothing to move, or it is there.
bool atticStickTo(AtticPatch &, float turn);
void atticClearStick(AtticPatch &);   // (the values stay where they are)
// Where PLAY's sounds come from (the appliance sets it: a sound file from the card for a seed). Without one,
// RESONANT SAMPLE is not drawn and TAPE plays GEN.
void atticSetSoundPicker(std::function<std::string(uint32_t seed)>);
// PLAY's SAMPLE row (the module panel, B on CHAIN): every sound a PLAY may play, in order (the appliance's lister:
// the card's HARVESTER library). A draw still picks one at random; the row lets the performer choose another.
struct AtticSoundEntry { std::string path, name; std::array<uint8_t, 48> peaks{}; };
void atticSetSoundLister(std::function<std::vector<AtticSoundEntry>()>);
std::vector<AtticSoundEntry> atticSoundList();
// PLAY's LOAD (the strip's first value, in GLOBAL PLAY's place): the card's samples as GRANOLA's picker shelves them, a
// folder a shelf (the HARVESTER's characters and topics under AMALTHEA/SAMPLES), grouped by the top folder they sit in.
struct AtticShelf { std::string name, group; std::vector<AtticSoundEntry> entries; };
void atticSetShelfLister(std::function<std::vector<AtticShelf>()>);
std::vector<AtticShelf> atticShelfList();
// How PLAY's sounds are loaded for the level check every draw makes (the appliance's loader).
void atticSetSoundLoader(std::function<std::shared_ptr<const AtticSample>(const std::string &path)>);
// A sound by path through that loader, kept (the last few) so engines built again share it.
void atticSoundsRest();   // the samples kept at hand are let go
std::shared_ptr<const AtticSample> atticSound(const std::string &path);
// The rate draws are heard at for their level check (the appliance's).
void atticSetDrawRate(double sampleRate);
// The patch rendered for a moment (silence in, two channels): its level (dB RMS over the last 2 s) and peak
// (dB); growthDb: the last half of that window against the first (a level still climbing). Draws use it to set the output gain and to refuse runaways.
void atticMeasure(const AtticPatch &, float &rmsDb, float &peakDb, double seconds = 4, float *growthDb = nullptr);
// The patch's CPU cost in the Brick's units (1.0: the whole block); draws stay under atticCostBudget.
float atticCost(const AtticPatch &, int channels);
constexpr float atticCostBudget = 0.55f;
} // namespace amalthea
