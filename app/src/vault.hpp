#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// VAULT, the thirteenth appliance (docs/VAULT.md): classic synthesizers recreated, one a session, played over MIDI.
//
// The SHELF holds the MACHINES. A machine is its table of controls (VaultParam, in the order of its panel), its recipes,
// its panel (a drawing) and its engine (vault_dsp.hpp). All the rest is shared by every machine there is and will be:
// the values, MIDI and its CONTROL CHANGES, MIDI LEARN, the key filter, snapshots, sessions, undo, PARLIAMENT's seats.
//
// Every control is a number 0 .. 1 from its least to its most, as MIDI moves it; a switch takes one of `steps` places.
#include "speakers.hpp"
#include "vault_seq.hpp"
#include <array>
#include <atomic>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>
namespace amalthea {
struct LifebloodState; struct LifebloodSession;
constexpr int VaultParamsMax = 1864, VaultSnapshots = 64, VaultSessionSlots = 64, VaultRackTracks = 4;   // (PARLIAMENT seats four)
constexpr int VaultOctaves = 3, VaultViewWave = 200;
constexpr uint32_t VaultAccent = 0x9cc4e4;   // steel

enum VaultMachineId : int { VmCs80, VmArp2600, VmBiofield, VmSynclavier, VmMore, VaultMachinesMost = VmMore + 13 };   // (saved by name: vaultMachineName)
enum VaultControl : uint8_t { VcLever, VcSwitch, VcButton, VcKnob, VcPaddle, VcJack, VcPin };   // (a PIN is a place on a matrix: UP and DOWN go on to the next, ENTER puts one in; a JACK is an input: its places are what is plugged into it, 0 nothing, else one more than the SOURCE)
enum VaultUnit : uint8_t { VuPercent, VuBipolar, VuHz, VuSeconds, VuCents, VuWords, VuSemis };
struct VaultParam {
  const char *id = "";            // in sessions, and never changed
  const char *name = "";          // in full, as the notices and the MIDI list say it
  const char *label = "";         // on the panel
  uint8_t section = 0, control = VcLever;
  bool down = false;              // its most is at the bottom (the CS-80's paddles): UP and DOWN move the cap, not the number
  uint8_t steps = 0;              // a switch's places (0: a lever or knob, gliding)
  uint8_t unit = VuPercent;
  float def = 0;
  uint32_t colour = 0xc8ccd0;     // its cap's
  int16_t cc = -1;                // the control change it has at first (-1: none)
  const char *const *words = nullptr;
  float roam = 1;                 // how freely the draws move it (0: the performer's alone)
  uint16_t notches = 0;           // a lever that goes by so many equal steps (an oscillator's, by semitones)
};
struct VaultSection { const char *name = ""; int first = 0, count = 0; };
// What the Brick Pro's right stick moves, as in ATTIC and UNIVERSE: a control, where it stands with the stick in the middle, how
// far and which way a whole turn takes it, and where the stick last left it (elsewhere since: on from there).
struct VaultStick { int param = -1; float base = 0, depth = 0, last = 0; };
constexpr int VaultStickLeast = 5, VaultStickMost = 20;
// What a machine made out of a sample of the player's (ACXEL): cells by frames, never changed once made, so that a patch, its snapshots and its undo share it.
struct VaultSound {
  std::string name; int cells = 0, frames = 0; float seconds = 0;
  std::vector<uint8_t> level;     // [cell * frames + frame], 0 silent
  std::vector<int16_t> pitch;     // 256 a semitone, from the note it plays as it was
  uint64_t key = 0;               // which it is, by all that is in it
};
constexpr int VaultSounds = 2;
struct VaultPatch {
  int machine = -1;               // -1: none (the shelf; an empty seat)
  int recipe = 0;
  uint32_t seed = 1;
  uint32_t made = 0;              // a tone of its own, put together from several recipes: its number (0: the recipe itself)
  std::array<float, VaultParamsMax> v{};
  std::vector<VaultStick> stick;  // never a control MODULATION moves
  float stickTurn = 0;            // -1 .. 1
  std::array<std::shared_ptr<const VaultSound>, VaultSounds> sound;   // the player's own, on a machine that takes them
};
// What a new tone is put together from: other recipes' values, of its own family or of any, and chance.
struct VaultParents { std::function<const float *(bool family)> other; std::function<float()> chance; };
struct VaultRecipe {               // a sound: what differs from the table's `def`s, "id value, id value"
  const char *name = "", *family = "", *values = "";
  uint8_t phrase = 0;             // what it is heard with
};
// How a control takes to being moved by the SEQUENCER: how often it is chosen (0: never), how far it goes each way, and for a
// switch the places it may take (a bit each, 0: any).
struct VaultSway { float weight = 0, depth = 0; uint32_t places = 0; };
// An output a cable may come from, on a machine with jacks.
struct VaultSource { const char *name = ""; float x = 0, y = 0; uint32_t colour = 0xc8ccd0; };
struct VaultMachine {
  const char *name = "", *maker = "", *years = "", *voices = "";
  const VaultParam *param = nullptr; int params = 0;
  const VaultSection *section = nullptr; int sections = 0;
  const VaultRecipe *recipe = nullptr; int recipes = 0;
  int start = 0;                  // where the cursor is put at first
  void (*read)(int recipe, float *v) = nullptr;                   // a recipe's values in the machine's own shorthand (else `values`)
  void (*moved)(VaultPatch &, int param) = nullptr;               // a control that sets others was moved (a tone selector)
  void (*place)(int param, float &x, float &y) = nullptr;         // where it is on the panel (for SHIFT + UP / DOWN)
  std::string (*text)(const VaultPatch &, int param) = nullptr;   // a value in its own measure ("" : as a percentage)
  VaultSway (*sway)(int param) = nullptr;                         // (null: by the table's `roam`)
  bool (*idle)(const float *v, int param) = nullptr;              // moving it would not be heard (null: none is)
  void (*cross)(float *v, const VaultParents &) = nullptr;        // a new tone out of several: what belongs together stays together
  uint32_t (*scopes)(int recipe) = nullptr;                       // the SCOPES a recipe is made for, a bit each (null: all)
  bool (*fixed)(const float *v, int param) = nullptr;             // it would go out of tune: a draw takes it from a recipe or leaves it
  int (*row)(int param, int d) = nullptr;                         // the control a row above or below (null: by `place`)
  int (*across)(int param, int d) = nullptr;                      // and the one to its left or right (null: by the table)
  int (*press)(int param) = nullptr;                              // where ENTER takes the hand from a control that is no switch (null: nowhere)
  const VaultSource *source = nullptr; int sources = 0;           // its outputs, for cables
  VaultSway (*modulate)(const float *v, int param) = nullptr;     // MODULATION for the patch as it stands: only what it uses, as far as it bears (VaultSeqTouch too; null: `sway`, any control)
  int reach = 0;                                                  // a draw takes at most so many of them (with `modulate`); the performer may go on
  float (*rise)(const float *v) = nullptr;                        // seconds until a note is heard: drawn rhythms hold their notes that long (null: they are not asked to)
  bool (*fine)(const float *v) = nullptr;                          // whether a draw may leave it so (null: always)
  int (*drawn)(int param) = nullptr;                              // how many of a switch's places, from the first, a draw may choose (null: all)
  // a machine whose pins have settings of their own (PLIANT)
  bool (*spare)(const float *v, int param) = nullptr;             // it belongs to a pin that is not there, as the table has it: not written in a session, not sent to a new engine (null: none is)
  bool (*listed)(int param) = nullptr;                            // it stands in the CC list (null: all do)
  bool (*redraw)(float *v, int section, const VaultParents &) = nullptr;   // X held on a section, its own way (false: as any other)
  bool (*redrawPin)(float *v, int param, const VaultParents &) = nullptr;  // and on one control
  VaultSway (*stick)(const float *v, int param) = nullptr;        // how far the right stick may take it (null: `sway`)
  int (*skip)(const float *v, int param, int d) = nullptr;        // SHIFT + LEFT / RIGHT there (-1: the next section, as ever)
  int (*back)(int param) = nullptr;                               // where BACK takes the hand (-1: off the panel, as ever)
  void (*taken)(float *v, int param) = nullptr;                   // and once it is that control's: what else is set so that it is heard as it is
  void (*tuned)(float *v, const float *was) = nullptr;            // after every draw: what has to be set again so that it is in tune, as it `was` if it is a variation (STEAMPIPE's pipe). Main thread's, some milliseconds
  int (*takes)(int param) = nullptr;                              // a sample of the player's may be made into this control's sound: which of the patch's (-1: none). ENTER opens the list
};
const VaultMachine &vaultMachine(int machine);            // (out of range: one with nothing in it)
const VaultMachine &vaultCs80();
const VaultMachine &vaultArp2600();
const VaultMachine &vaultBiofield();
const VaultMachine &vaultSynclavier();
int vaultMachines();                                                  // how many there are: VmMore, and those an app has of its own (vault_dsp.hpp)
bool vaultThere(int machine);                                         // it has all it needs to sound
const char *vaultMachineName(int machine);
int vaultParamOf(int machine, const std::string &id);       // -1: none
int vaultSectionOf(int machine, int param);
int vaultMachineOf(const std::string &name);              // -1: not on this shelf
struct VaultFamily { std::string name; std::vector<int> recipe; };
const std::vector<VaultFamily> &vaultFamilies(int machine);   // its recipes by what they are, wherever in the table they stand
int vaultRecipeNext(int machine, int recipe, int d, bool family);   // the next one in that order, or the first of the next family
std::string vaultValueText(const VaultPatch &, int param);
std::string vaultListName(int machine, int param);         // as the CC list has it: "LPF I", a row's number last
const std::vector<int> &vaultListOrder(int machine);      // the controls by that name, A to Z
float vaultStep(const VaultParam &, float v, int d, bool coarse);
void vaultMoved(VaultPatch &, int param);                 // after a hand, a CC or a draw has moved it
int vaultPlace(const VaultParam &, float v);              // a switch's place
float vaultAt(const VaultParam &, int place);             // and the value of one

// ---- the draws (deterministic for a seed)
const char *vaultRecipeNameOf(int machine, int recipe);
int vaultRecipeOf(int machine, const std::string &name);              // -1: none. As vaultMachineOf, it knows former names
const char *vaultRecipeFamily(int machine, int recipe);
std::string vaultRecipeName(const VaultPatch &);
void vaultDraw(VaultPatch &, int machine, int recipe, uint32_t seed);     // -1: a new tone, crossed from several recipes. Else that one, a little moved
void vaultRecall(VaultPatch &, int machine, int recipe);                  // the recipe to the letter
void vaultVary(VaultPatch &, uint32_t seed);                              // inside its recipe
void vaultDrawSection(VaultPatch &, int section, uint32_t seed);
void vaultDrawParam(VaultPatch &, int param, uint32_t seed);

// ---- MIDI: what a session listens to. Kept with the session (and by VAULT, for the next one), not in snapshots: the
// sequencer stays connected as it is while the sound is another.
enum VaultProgram : uint8_t { VpOff, VpSnapshots, VpRecipes, VaultPrograms };
enum VaultPressure : uint8_t { VrAll, VrLast, VrPoly, VaultPressures };   // polyphonic pressure is always each note's; a channel's goes to ALL its notes, to the LAST one, or nowhere
struct VaultMidi {
  uint8_t channel = 0;            // 0: every channel; 1 .. 16
  bool mpe = false;               // MPE: channel 1 the zone's master, 2 .. 16 a note each, with their own bend and pressure
  uint8_t bend = 2;               // semitones the pitch wheel goes each way (RPN 0 sets it too)
  uint8_t mpeBend = 48;           // and a note's own in MPE
  uint8_t pressure = VrAll;
  int8_t touchCc = -1;            // a control change that is the touch (a sequencer with no aftertouch); -1 none
  uint8_t program = VpSnapshots;  // what a PROGRAM CHANGE recalls
  bool pickup = false;            // a CC takes hold of a control only where it stands
  std::array<int8_t, VaultParamsMax> cc{};   // the control change of each control (-1: none); one control a number
  VaultMidi() { cc.fill(-1); }
  bool operator==(const VaultMidi &o) const { return channel == o.channel && mpe == o.mpe && bend == o.bend && mpeBend == o.mpeBend && pressure == o.pressure && touchCc == o.touchCc && program == o.program && pickup == o.pickup && cc == o.cc; }
};
bool vaultCcFree(int cc);                                 // a control change a control may have (not one that has a meaning of its own)
void vaultCcDefaults(VaultMidi &, int machine);
int vaultCcSet(VaultMidi &, int machine, int param, int cc);   // the control that had it and has it no more (-1: none)
int vaultNrpn(int param);                                 // a control's NRPN, 14 bits: MSB 16, LSB its place in the table; from the 128th on MSB 17, and so on up
std::string vaultCcName(int cc);                          // "CC 74", "NONE"

struct VaultReverb { int level = 0, decay = 45, predelay = 15, width = 100, low = 80, high = 65, mix = 50; };   // LEVEL and MIX are the performer's alone. MIX: 0 dry alone, 50 both whole, 100 wet alone
constexpr int VaultReverbFields = 7;
enum VaultReverbPlace : int { VrLevel, VrMix, VrDecay, VrPredelay, VrWidth, VrLow, VrHigh };
const char *vaultReverbName(int field);
int &vaultReverbField(VaultReverb &, int field);
struct VaultDelay { int mix = 0, time = 55, feedback = 40, tone = 40; };   // the shared master DELAY (EffectBuses). MIX, the performer's alone: 0 off, 50 both whole, 100 echoes alone. TONE: 0 dark, 50 flat, 100 thin
constexpr int VaultDelayFields = 4, VaultFxFields = VaultReverbFields + VaultDelayFields;   // the FX tab: REVERB's, then DELAY's
enum VaultDelayPlace : int { VdMix, VdTime, VdFeedback, VdTone };
const char *vaultFxName(int field);
int &vaultDelayField(VaultDelay &, int field);

struct VaultState {
  VaultPatch patch;
  VaultMidi midi;
  uint32_t seed = 1;
  float level = .8f;
  float pan = 0, delaySend = 0, reverbSend = 0;   // a PARLIAMENT seat's
  VaultReverb reverb;                             // the master REVERB (standalone)
  VaultDelay delay;                               // and the master DELAY, before it
  int root = 0, scale = -1;                       // the key the notes coming in are held to (-1 OFF; a seat: ON is PARLIAMENT's)
  int octave = 0;                                 // all it plays, octaves up or down: what comes over MIDI, the sequence, the phrase
  int tempo = 100;                                // the sequence's (a seat's is PARLIAMENT's)
  bool playing = false;                           // PLAY: the sequence, or the phrase the recipe is heard with
  VaultSeq seq;                                   // the SEQUENCER
  bool lifeblood = false;                         // standalone: Y was pressed, it plays through LIFEBLOOD (a seat has PARLIAMENT's)
  bool bypass = false; std::shared_ptr<const LifebloodState> network;   // a SNAPSHOT's: LIFEBLOOD as it stood (live, it is Editor::vaultLifeblood)
  uint64_t revision = 0, born = 0;
  std::array<std::shared_ptr<const VaultState>, VaultSnapshots> snap{};
  int snapSlot = 0, activeSnap = -1;
  // the editor's. Not saved.
  int shelf = 0;                                  // the machine shown on the SHELF
  int at = 0;                                     // the control under the cursor
  int browseFamily = 0, browseAt = 0; std::shared_ptr<VaultPatch> hear;   // RECIPES: where the hand is, and what is heard there (null: `patch`)
  int settingsTab = 0, settingsField = 0, midiField = 0, ccField = 0 /* its place in vaultListOrder */, seqSide = 0, seqField = 1, fxField = 0, outboxField = 0;
  int cable = -1, cableAt = 0;                    // a cable in hand: the jack it goes to, the source it is over
  std::array<std::shared_ptr<const VaultState>, VaultMachinesMost> aside{};   // a seat: the synthesizers it had before this one, as they were left
  bool learning = false;                          // LEARN: the next control change is this control's
  int learnFor = -1;                              // (VaultParamsMax: the touch's)
  std::array<float, VaultParamsMax> lit{};        // a control a CC just moved, glowing on the panel, 1 .. 0
  int sessionSlot = 0, activeSession = -1, sessionRequest = 0;
  bool sessionNew = false;
  std::array<uint8_t, VaultSessionSlots> sessionState{};
  SpeakerSettings speakers;
  int turned = 0; double turnedAt = 0; int turns = 0;
  int taking = -1, takeParam = 0, takeShelf = 0, takeAt = 0; std::shared_ptr<const std::vector<struct VaultShelf>> shelves;   // the list of samples open, for which of the patch's sounds; where the hand is in it
  uint64_t takeId = 0; int takeFor = 0;           // a sample being taken apart (0: none), and for which
  uint64_t touched = 0;                           // the controls moved by hand (shown large for a while)
  // from the audio (VaultAudio::report)
  std::vector<std::pair<uint16_t, float>> came;    // controls a CC or NRPN moved
  int heardCc = -1, heardProgram = -1;            // for LEARN; a PROGRAM CHANGE
  bool moved = false;                             // the panel has something new to show
  struct View {
    std::array<float, 16> voice{};                // how loud each voice is, and its note
    std::array<int8_t, 16> note{};
    float left = 0, right = 0, bend = 0, touch = 0;
    uint32_t events = 0;                          // MIDI messages heard
    int lastChannel = 0, lastNote = -1;
    double step = -1;                             // where the sequence is, in its steps since it began (-1: stopped)
    std::array<int8_t, 64> form{};                // the shape of what sounds, on a machine that has one (PLIANT's body)
    std::array<int8_t, VaultViewWave> wave{};     // and its waves, point by point (GENDYN's four strands)
  } view;
};
// The player's samples, by folder, and one of them made into a sound: read and taken apart on a thread of its own (vault_takes.cpp)
struct VaultShelf { struct Entry { std::string path, name; }; std::string name; std::vector<Entry> entries; };
struct VaultTaken { uint64_t id = 0; std::shared_ptr<const VaultSound> sound; std::string fault; };
void vaultSetShelfLister(std::function<std::vector<VaultShelf>()>);
std::vector<VaultShelf> vaultShelves();
uint64_t vaultTakeStart(const std::string &path, const std::string &name);
bool vaultTakeDone(uint64_t id, VaultTaken &);
enum VaultSetting : int { VsRecipe, VsLevel, VsScale, VsRoot, VsTempo, VsReverb, VsPan, VsDelay, VsSend, VsEcho, VsSynth };
enum VaultMidiSetting : int { VmChannel, VmBend, VmPressure, VmTouch, VmProgram, VmMpe, VmPickup, VmUsb, VmKeep, VaultMidiSettings };
enum VaultSettingsTab : int { VtSetup, VtSeq, VtMidi, VtCc, VtFx, VtSpeakers, VaultSettingsTabs };
int vaultSettingFields(bool hosted, int *fields);
int &vaultFxField(VaultState &, int field);
std::string vaultFxText(const VaultState &, int field);
// SETTINGS, SEQ: three sides, each its die and its settings (0 is the choice of side, 1 the die).
enum VaultSeqSide : int { VsPitch, VsRhythm, VsModulation, VaultSeqSides };
enum VaultSeqField : int { VfSide, VfDie, VfScope, VfLine, VfHarmony, VfChange, VfKey, VfScale, VfOctave, VfRange, VfHow, VfPitchVary, VfPitchEvery, VfTempo, VfRhythm, VfLength, VfClock, VfDensity, VfSwing, VfGate, VfAccent, VfRhythmVary, VfRhythmEvery, VfMotion, VfTargets, VfDepth, VfPace, VfSmooth, VfModVary, VfModEvery };
int vaultSeqFields(int side, bool hosted, int *fields);
const char *vaultSeqFieldName(int field);
std::string vaultSeqFieldText(const VaultState &, int field);
void vaultSeqTurn(VaultState &, int field, int d, bool far, uint32_t seed);   // LEFT / RIGHT on one
int vaultStickDraw(VaultState &, uint32_t seed);                             // 5 to 20 controls MODULATION leaves alone, each its own way; how many
bool vaultStickTo(VaultPatch &, float turn);                                 // -1 .. 1; false: nothing moved
void vaultStickTidy(VaultState &);                                           // lets go what MODULATION has taken since
void vaultSeqRoll(VaultState &, int aspects, uint32_t seed);                  // the dice
void vaultBlank(VaultState &, int machine, uint32_t seed, int channel = 0);   // a machine fresh from the shelf, a recipe drawn, nothing playing
void vaultSwap(VaultState &, int machine, uint32_t seed);  // another synthesizer in the same seat, as it was left there, or fresh
void vaultTake(VaultState &, const VaultState &);         // the machine of one into the other (MIDI, cursors, banks stay)
std::shared_ptr<const VaultState> vaultKeep(const VaultState &);              // a copy of the machine alone
std::string vaultSessionPath(const std::string &root, int slot);
bool saveVault(const VaultState &, const std::string &root, int slot, std::string &error);
bool loadVault(VaultState &, const std::string &root, int slot, std::string &error);
// LIFEBLOOD beside a session, slot-NN.lifeblood in its own format (none there: a blank one).
bool saveVaultNetwork(const LifebloodSession &, const std::string &root, int slot, std::string &error);
bool loadVaultNetwork(LifebloodSession &, const std::string &root, int slot, std::string &error);
std::array<uint8_t, VaultSessionSlots> scanVault(const std::string &root);
bool saveVaultMidi(const VaultMidi &, int machine, const std::string &path);  // KEEP: what the next sessions start from
bool loadVaultMidi(VaultMidi &, int machine, const std::string &path);
std::shared_ptr<const VaultMidi> &vaultMidiKept(int machine);   // the setup KEPT, in hand (null: the machine's own); the main thread's
void vaultRest();   // nobody plays any machine: what was read of the ROMs is let go (read again when next asked for)
} // namespace amalthea
