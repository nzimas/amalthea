#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// VAULT's sequencer (docs/VAULT.md, SEQ): a generator every machine of VAULT plays from. Three sides, each drawn by a die
// of its own: PITCH (what the line is), RHYTHM (when it falls) and MODULATION (what it moves on the panel meanwhile).
//
// A sequence is not a list of notes but the few numbers below. Any cycle of it is worked out from them alone, the same each
// time it is asked for: a snapshot brings back the whole of it, with every variation to come, and the screen draws the very
// cycle that is heard. Nothing here allocates or waits (the audio thread works out each cycle as it begins).
#include <array>
#include <cstdint>
#include <string>
namespace amalthea {
struct VaultMachine;
enum VaultSeqScope : uint8_t { VqLead, VqBass, VqChords, VqArp, VqOstinato, VqPercussion, VqDrone, VqHands, VaultSeqScopes };
enum VaultSeqHow : uint8_t { VhMutate, VhAnswer, VhMove, VhOctave, VhTurn, VhMirror, VhFree, VhLearn, VaultSeqHows };   // what a pitch variation does
enum VaultSeqMotion : uint8_t { VoSteps, VoGlides, VoWaves, VoRamps, VoPulses, VoBlocks, VoMixed, VaultSeqMotions };
constexpr int VaultSeqSteps = 64, VaultSeqNotes = 256, VaultSeqLanesMax = 128, VaultSeqTouch = 0xffff;   // (TOUCH: a lane's target beside the controls)

struct VaultSeq {
  bool on = false;          // PLAY plays this (off: the phrase of the recipe)
  uint8_t want = 0;         // SCOPE as chosen: 0 ANY, else one more than the scope
  // PITCH
  uint8_t scope = VqLead, line = 0, harmony = 0, change = 1;
  int8_t octave = 0; uint8_t range = 2, how = VhAnswer, pitchVary = 30, pitchEvery = 1;
  uint32_t pitchSeed = 1;
  uint8_t scale = 1, root = 0;   // its key where the session has none (SCALE OFF)
  // RHYTHM
  uint8_t rhythm = 0, length = 16, clock = 5, density = 50, swing = 50, gate = 60, accent = 50, rhythmVary = 20, rhythmEvery = 1;
  uint32_t rhythmSeed = 1;
  uint8_t swell = 0;        // 1: how hard notes are rises and falls smoothly, as far as ACCENT goes (habits.hpp). 0 in sessions from before build 276; every draw sets it
  // MODULATION
  uint8_t motion = VoMixed, targets = 0, depth = 40, pace = 2, smooth = 40, modVary = 30, modEvery = 1;
  uint32_t modSeed = 1;
  bool operator==(const VaultSeq &o) const;
  bool operator!=(const VaultSeq &o) const { return !(*this == o); }
};
struct VaultSeqNote { float at = 0, length = 1; int8_t note = 60; uint8_t velocity = 90, press = 0; };   // (steps)
struct VaultSeqPart { std::array<VaultSeqNote, VaultSeqNotes> note{}; int notes = 0, length = 16; };

// ---- names and choices
constexpr int VaultSeqClocks = 8, VaultSeqEveries = 8, VaultSeqChanges = 6, VaultSeqPaces = 5;
const char *vaultSeqScopeName(int);
const char *vaultSeqHowName(int);
const char *vaultSeqMotionName(int);
const char *vaultSeqClockName(int);        // "1/16"
const char *vaultSeqPaceName(int);
const char *vaultSeqChangeName(int);       // how long a chord stands
double vaultSeqStepsPerBeat(int clock);
int vaultSeqEvery(int k);                  // in cycles, the place k of EVERY
int vaultSeqLines();                       // all of them; each belongs to one scope
const char *vaultSeqLineName(int);
int vaultSeqLineScope(int);
int vaultSeqNextLine(const VaultSeq &, int d);      // the next one in its scope
int vaultSeqRhythms();
const char *vaultSeqRhythmName(int);
bool vaultSeqRhythmFits(int rhythm, int scope);
int vaultSeqNextRhythm(const VaultSeq &, int d);    // likewise
int vaultSeqHarmonies();
const char *vaultSeqHarmonyName(int);      // "I IV"
std::string vaultSeqHarmonyText(const VaultSeq &);  // the same, and for FREE the chords its seed has
std::string vaultSeqTitle(const VaultSeq &);        // "ACID, ROLLING"

// ---- draws. Aspects: which sides are drawn; what is the performer's (SCOPE when chosen, the key, TEMPO) stays.
enum VaultSeqAspect : int { VaPitch = 1, VaRhythm = 2, VaModulation = 4, VaAll = 7 };
void vaultSeqDraw(VaultSeq &, int machine, int recipe, int aspects, uint32_t seed);
void vaultSeqScopeSet(VaultSeq &, int machine, int recipe, int want, uint32_t seed);   // another SCOPE: a line and a rhythm of it
void vaultSeqKeyDraw(VaultSeq &, uint32_t seed);
void vaultSeqCheck(VaultSeq &, int machine);        // every number in its place (a session read)

// ---- what is heard
void vaultSeqPart(const VaultSeq &, int scale, int root, int64_t cycle, VaultSeqPart &);

// ---- MODULATION: lanes over the controls. A lane answers -1 .. 1 at any moment; `depth` is how far that moves its control.
struct VaultSeqLane { uint8_t shape = 0, steps = 0, place = 0; uint16_t param = 0, grid = 1, slots = 16; float depth = 0, smooth = 0, phase = 0; uint32_t seed = 1; };   // (steps: a switch's places; place: the one it goes to)
int vaultSeqTargets(int machine);                   // how many there can be
int vaultSeqLanes(const VaultSeq &, int machine, int64_t epoch, std::array<VaultSeqLane, VaultSeqLanesMax> &, const float *panel);   // panel: the patch's values (a machine with `modulate` chooses by them)
int64_t vaultSeqModEpoch(const VaultSeq &, double step);
float vaultSeqAt(const VaultSeqLane &, double step);
float vaultSeqMoved(const VaultSeqLane &, float panel, double step);   // the control, as the lane has it
} // namespace amalthea
