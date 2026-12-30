#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// FIREFLIES, the fifteenth appliance (docs/FIREFLIES.md): a group of pulses, each at its own speed, that hear each other, fall
// into step or drift apart, and play trains of sound particles.
//
// Three parts that know nothing of one another's insides: the rhythm (fireflies_field.hpp), the sound (fireflies_sound.hpp) and
// the appliance around them (this, fireflies_editor.cpp, fireflies_ui.cpp, fireflies_dsp.hpp).
#include "fireflies_field.hpp"
#include "fireflies_stages.hpp"
#include "speakers.hpp"
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
namespace amalthea {
struct LifebloodState; struct LifebloodSession;
constexpr const char *FirefliesName = "FIREFLIES";
constexpr uint32_t FirefliesAccent = 0xffb347;      // amber
constexpr int FirefliesSnapshots = 64, FirefliesSessionSlots = 64, FirefliesRackTracks = 2;   // (PARLIAMENT seats two)

// ---- one pulse
struct PulseBody {
  int16_t voice = 0;                 // of the table (saved by its name)
  uint32_t seed = 1;
  int8_t note = 48;                  // its register: the MIDI note its own notes lie nearest
  float drift = 0;                   // octaves off the group's speed (PulseHalt: it stands still)
  float tone = 0, length = .5f;      // -1 .. 1, its formants; 0 .. 1, its own openness round .5
  // the performer's: the MIXER
  float level = .8f, pan = 0;
  uint8_t out = 0;                   // OUT (speakers.hpp)
  float delay = 1, reverb = 1;       // its sends to the master DELAY and REVERB: 1 whole, as sessions up to build 264 and seats have them; a new session's begin at 0
  PulseStages stages{};              // its voice's, and the performer's since
  bool own = false;                  // it keeps to `note`, moved into the scale; false: the group's chord gives it its notes
  bool operator==(const PulseBody &o) const { return voice == o.voice && seed == o.seed && note == o.note && drift == o.drift && tone == o.tone && length == o.length && level == o.level && pan == o.pan && out == o.out && delay == o.delay && reverb == o.reverb && stages == o.stages && own == o.own; }
};
// ---- the group
constexpr int PulseBeats = 9;                    // a round in CLOCK: 1/4 of a beat .. 64 beats
float pulseBeatsOf(int k);
const char *pulseBeatsName(int k);
constexpr int PulseBars[] = {2, 4, 6, 8, 12, 16, 24, 32}; constexpr int PulseBarsMany = 8;
struct FirefliesPatch {
  int recipe = 0; uint32_t seed = 1;
  bool hand = false;                             // built up by the performer, a pulse at a time, from no recipe
  int bodies = 5; std::array<PulseBody, FirefliesMost> body{};
  int net = PnAll, agreement = 0, stands = 1;   // stands: gathered in how many camps
  float pull = 0;                                // -1 apart .. 0 free .. 1 together
  float breath = .9f; int bars = 3;              // how far the pull lets go when it breathes out; a breath's length (PulseBars)
  float speed = 1; int beats = 3;                // a round: a second's part of them (free; 0: they stand still), or beats of the tempo (CLOCK)
  float colour = 0, open = .35f;                 // dark .. bright; tick .. tone
  float bloom = .8f;                             // how much agreement changes the sound
  int chords = 0;                                // the harmony (pulseChords)
  // the group as one instrument (fireflies_group.hpp)
  int object = 0;                                // string, glass, bell, plate
  float shape = .6f;                             // how far the group shapes the sound: 0 the plain trains .. 1
  float memory = .3f, share = .5f, third = .4f, air = .3f;
  // what keeps it alive (habits.hpp): each pulse's motif, growing by a rule; how often one takes the note that usually comes next in
  // the group; how far smooth noise moves how hard they strike. All nothing in sessions from before build 276.
  int growth = 0; float habit = 0, swell = 0;
};
bool firefliesSame(const FirefliesPatch &, const FirefliesPatch &);   // (to the last knob)

// ---- recipes and draws (deterministic for a seed)
int firefliesRecipes();
const char *firefliesRecipeName(int); 
int firefliesRecipeFamily(int);
float firefliesRecipeGain(int);                                                         // so that recipes come out about as loud (tools/fireflies_loudness.py)
int firefliesFamilies();
const char *firefliesFamilyName(int);
FirefliesPatch firefliesDraw(int &recipe, uint32_t seed);                                  // -1: any. A new system
void firefliesMixerKept(FirefliesPatch &, const FirefliesPatch &was);                         // a new system on the performer's LEVELs and OUTs
void firefliesVary(FirefliesPatch &, uint32_t seed);                                       // a variation in its recipe: the group stays
void firefliesDrawBody(FirefliesPatch &, int body, uint32_t seed);                         // one pulse anew
void firefliesDrawSound(FirefliesPatch &, uint32_t seed);                                  // the colours anew, the rhythm untouched
void firefliesDrawRhythm(FirefliesPatch &, uint32_t seed);                                 // the other way round
FirefliesPatch firefliesByHand(uint32_t seed, uint16_t mask, int root);                      // one pulse, free, sends at 0: what FIREFLIES opens with
void firefliesTune(FirefliesPatch &, int body, uint16_t mask, int root);                       // one that keeps to its own note: onto the ground chord, near where it was
const char *firefliesSystemName(const FirefliesPatch &);                                   // its recipe's, or BY HAND
bool firefliesAdd(FirefliesPatch &, uint32_t seed);
uint32_t firefliesLight(int body);                                                           // its colour on every page
bool firefliesRemove(FirefliesPatch &, int body);
void firefliesCheck(FirefliesPatch &);                                                     // everything in its range
std::vector<std::string> firefliesFaults();                                             // (tests) what recipes name that is not there
// How the group behaves over `seconds`: the part of the time it is one, and the part it is not. A draw that is locked for good or
// never meets is drawn again.
struct PulseLife { float together = 0, apart = 0, strikes = 0, even = 0, strums = 0; };   // strums: how many of its strikes are the third in a row 25 to 83 ms apart
PulseLife firefliesLife(const FirefliesPatch &, float seconds = 72);
bool firefliesAlive(const PulseLife &);
constexpr int PulseChordSets = 16;
struct PulseChords { int many = 1; int8_t root[8]{}; int rounds = 8; };              // scale degrees, one after another, each so many rounds
const PulseChords &pulseChords(int);
std::string firefliesChordsText(int);                                                // "I  VI  IV"
int pulseStep(int note, int steps, uint16_t mask, int root);                           // `note` moved into the scale, and so many of its steps up
int pulseNote(int near, int degree, uint16_t mask, int root);                        // the scale's degree, in the octave nearest `near`
PulseFieldSet firefliesField(const FirefliesPatch &, bool clock, float bpm);
constexpr float FirefliesSlowest = .004f;                                              // rounds a second; slower than this they stand still
bool firefliesSpeedBy(FirefliesPatch &, float octaves);                                // free: quicker or slower, down to a halt and up from it, as quick as the group may strike; false: at its end
void firefliesVoice(PulseBody &, int voice);                                           // another voice, with its stages
float firefliesSpeedOf(const FirefliesPatch &, bool clock, float bpm);                     // rounds a second

// ---- the appliance
struct FirefliesReverb { int level = 0, mix = 50, decay = 45, predelay = 15, width = 100, low = 80, high = 65; };   // the shared masters. No draw touches them
struct FirefliesDelay { int mix = 0, time = 55, feedback = 40, tone = 40; };
constexpr int FirefliesReverbFields = 7, FirefliesFxFields = 11;
const char *firefliesFxName(int field);
int &firefliesFxField(FirefliesReverb &, FirefliesDelay &, int field);
std::string firefliesFxText(const FirefliesReverb &, const FirefliesDelay &, int field);
struct FirefliesState {
  FirefliesPatch patch;
  uint32_t seed = 1;
  bool clock = false;                      // CLOCK: held to the tempo (a PARLIAMENT seat begins so)
  int tempo = 100, root = 0, scale = 2;
  float level = .8f, pan = 0, delaySend = 0, reverbSend = 0;   // (the last three a seat's)
  FirefliesReverb reverb; FirefliesDelay delay;
  bool midiOut = false;                    // its strikes go out as MIDI notes, a channel a pulse
  bool playing = false;
  bool frozen = false; uint32_t freezes = 0;   // FREEZE: what plays goes round; one more each time it is asked for
  std::shared_ptr<const PulseLoop> loop;       // what it is (the audio finds it; a snapshot and a session keep it)
  uint32_t scatters = 0, scatterSeed = 1;  // one more: thrown about
  uint64_t revision = 0, born = 0;
  bool lifeblood = false;                  // standalone: Y was pressed, it plays through LIFEBLOOD (a seat has PARLIAMENT's)
  std::shared_ptr<const LifebloodState> network; bool bypass = false;   // a snapshot's
  std::array<std::shared_ptr<const FirefliesState>, FirefliesSnapshots> snap{};
  int snapSlot = 0, activeSnap = -1;
  // the editor's. Not saved.
  int selected = 0, settingsTab = 0, settingsField = 0, fxField = 0, outboxField = 0, mixerField = 0;
  int sessionSlot = 0, activeSession = -1, sessionRequest = 0; bool sessionNew = false;
  std::array<uint8_t, FirefliesSessionSlots> sessionState{};
  SpeakerSettings speakers;
  int externalBpm = 0;                     // a MIDI clock followed (the main loop's), 0 none
  bool midiHeld = false;                   // notes held on a keyboard are its chord now
  int bpm() const { return externalBpm > 0 ? externalBpm : tempo; }
  struct View {                            // what the audio reports
    std::array<float, FirefliesMost> phase{}, agree{}, flash{}, meter{}, rate{};
    std::array<uint32_t, FirefliesMost> hits{};
    float whole = 0, pull = 0, left = 0, right = 0; bool holds = false; int held = 0, frozen = 0; float loopAt = 0; uint32_t serial = 0, events = 0;
    std::array<std::array<float, 16>, FirefliesMost> petal{}; std::array<int8_t, FirefliesMost> from{}; std::array<float, FirefliesMost> took{}, air{}; uint32_t thirds = 0; int thirdA = 0, thirdB = 0;   // (GroupSeen)
  } view;
  // the screen's
  struct Seen { std::array<float, FirefliesMost> phase{}, light{}, rate{}; std::array<uint32_t, FirefliesMost> hits{}; uint32_t serial = 0; double at = 0; float whole = 0; std::array<std::array<float, 16>, FirefliesMost> petal{}; std::array<float, FirefliesMost> took{}; uint32_t thirds = 0; float born = 0; } seen;
  int touched = 0; double touchedAt = -9;  // the control last moved (FirefliesTouch), shown large for a while
};
enum FirefliesTouch : int { PtNone, PtPull, PtAgreement, PtColour, PtOpen, PtShape, PtStand, PtObject, PtSpeed };
enum FirefliesSetting : int { PsClock, PsTempo, PsRound, PsRoot, PsScale, PsBreath, PsBars, PsNet, PsBloom, PsLevel, PsPan, PsDelay, PsReverb, PsMidi, PsEcho, PsVerb, PsChords, PsVoice, PsStand, PsObject, PsColour, PsShape, PsMemory, PsShare, PsThird, PsAir, PsNote, PsSpeed, PsTone, PsLength, PsPulseLevel, PsPulsePan, PsPulseDelay, PsPulseReverb, PsFilter, PsCutoff, PsReso, PsSweep, PsDrive, PsAmount, PsBits, PsRate, PsChorus, PsGrowth, PsHabit, PsSwell, FirefliesSettings };
enum FirefliesTab : int { PtabPulse, PtabStages, PtabPlay, PtabGroup, PtabSound, PtabFx, PtabSpeakers, FirefliesTabs };
const char *firefliesStageName(const PulseStages &, int setting);                       // (a comb's knobs have names of their own)
std::string firefliesStageText(const PulseStages &, int setting);
std::string firefliesRoundText(float speed);                                           // "1.25 s", HALT
int firefliesSettingFields(int tab, bool hosted, bool clock, int *fields);
void firefliesBlank(FirefliesState &, uint32_t seed, bool hosted = false);          // one pulse, to build on by hand (a seat: a system drawn from any recipe); nothing playing
void firefliesTake(FirefliesState &, const FirefliesState &);                          // the machine of one into the other (cursors, banks stay)
std::shared_ptr<FirefliesState> firefliesKeep(const FirefliesState &);                 // a copy of the machine alone
std::string firefliesSessionPath(const std::string &root, int slot);
bool saveFireflies(const FirefliesState &, const std::string &root, int slot, std::string &error);
bool loadFireflies(FirefliesState &, const std::string &root, int slot, std::string &error);
std::array<uint8_t, FirefliesSessionSlots> scanFireflies(const std::string &root);
bool saveFirefliesNetwork(const LifebloodSession &, const std::string &root, int slot, std::string &error);
bool loadFirefliesNetwork(LifebloodSession &, const std::string &root, int slot, std::string &error);
} // namespace amalthea
