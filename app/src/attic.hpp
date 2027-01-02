#pragma once
// ATTIC (docs/ATTIC.md): a chain of multichannel processors brought to life by modulators, after INA GRM's Atelier.
// The CHAIN layout: the chain as tiles across the top, the selected processor's units as discs on a field below, the
// modulators in a column at the right with their threads into the discs they move.
// The editor, the screens and the main loop share AtticState; the audio has its own copies (attic_dsp.hpp).
#include "speakers.hpp"
#include "attic_engine.hpp"
#include "attic_recipes.hpp"
#include <atomic>
#include <thread>
#include <utility>
#include <vector>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
namespace amalthea {

constexpr int AtticSnapshots = 64, AtticSessionSlots = 64;
constexpr int AtticRackTracks = 4;     // the ATTICs a PARLIAMENT hosts (its ATTIC seats)
constexpr int AtticUnitsMax = 32;      // the most units a kind may hold (the field's report)
constexpr int AtticTrace = 96;         // a modulator's trace on the MODULATORS page (main-loop frames)
constexpr float AtticMorphMax = 60.f;  // MORPH: 0 (OFF) .. 60 s (skew 0.25)
// SETTINGS' MORPH tab, a time each: SNAPSHOTS (a snapshot recalled; 1 s by default, Atelier's) and RANDOMIZATION (the X
// gestures: a modulator or a module drawn anew, a variation, a whole new patch; OFF by default). Append only.
enum AtticMorph { AmtSnapshots, AmtRandom, AtticMorphs };
// The MORPH tab's rows: a time each, then PITCH GLIDE (on: the pitches slide to their new notes; off: they never do).
constexpr int AtticMorphGlideRow = AtticMorphs, AtticMorphRows = AtticMorphs + 1;

// The field's picture of a kind: which unit parameters place a unit's disc (parameter indices, -1 none).
//   x: pitch / frequency / delay / start;  y: level (gain);  size: decay or width;  spread: its halo;  active: on / off.
struct AtticFieldParams { int x = -1, y = -1, size = -1, spread = -1, active = -1; };
AtticFieldParams atticFieldParams(int kind);
bool atticUnitOn(const AtticProcessor &, int unit);   // (an active_ switch counts as on for any value > 0)
int atticUnitsUsed(const AtticProcessor &);           // the units switched on
// The rows a cursor walks through: a processor's global values, or a unit's own (active_ left out: ENTER switches it).
// parameter indices, at most 64; with the processor, only those its settings use (HOLE: its algorithm's)
int atticGlobalParams(int kind, int *params, const AtticProcessor *p = nullptr);
int atticUnitParams(int kind, int *params, const AtticProcessor *p = nullptr);
std::string atticValueText(const AtticParamDef &, float value);
// B on CHAIN: a processor's one setting: LEVEL (GEN, PLAY: global gain; GAIN: gain) or MIX (the effects' dry / wet).
// The parameter's index in its kind, and the word shown.
int atticModuleSetting(int kind, const char **name);
// A source's (GEN, PLAY) REVERB SEND, the B panel's second row (UP / DOWN between them); -1 for the others.
int atticModuleSend(int kind);
// The kind picker's tiles in order: the modulator kinds, or the processor kinds offered, GENS first, then FX, then HYBRID (SPACE only
// where it is available). Returns how many; the picker's pickItem is a kind, its place found here.
int atticPickerKinds(bool mods, int *kinds);
enum AtticGroup { AgGens, AgFx, AgHybrid, AtticGroups };   // the picker's tabs: what makes sound, what works on it, what does either
int atticKindGroup(int kind);
const char *atticGroupName(int group);
// SETTINGS' fields: standalone OUTPUT, ROUTING (the MORPH times have a tab of their own); a PARLIAMENT seat its track:
// LEVEL, PAN, DELAY, REVERB, its two MORPH times, PITCH GLIDE, ROUTING. With an OUTBOX 8 streaming (standalone) a second tab, OUTBOX: its eight outputs, the ones with speakers lit.
enum AtticSettingField { AsfMorph, AsfOutput, AsfPan, AsfDelay, AsfReverb, AsfRouting, AsfRandomMorph, AsfPitchGlide };
enum AtticSettingsTab { AtbSession, AtbMorph, AtbReverb, AtbSpeakers, AtticSettingsTabs };   // (a seat: its one page)
int atticSettingFields(bool hosted, int *fields);
std::string atticParamName(const AtticParamDef &);    // "freq_" -> "FREQ", "global_gain" -> "GLOBAL GAIN"
float atticStepValue(const AtticParamDef &, float value, int d, bool coarse);
// MORPH's own curve (normalised, skew 0.25) and its text.
float atticMorphStep(float seconds, int d, bool coarse);
std::string atticMorphText(float seconds);     // OFF, 1.00 S, 12.5 S
float atticMorphNorm(float seconds);           // its bar, 0 .. 1

// The master REVERB (SETTINGS' REVERB tab; the Biofield's, docs/REVERB.md, as in every appliance): 0 .. 100 each. Fed by the sources'
// SENDs (GEN, PLAY), its return on the speakers they were sent from. A PARLIAMENT seat has none: its sends go to
// PARLIAMENT's reverb.
struct AtticReverb {
  int decay = 35, predelay = 10, width = 100, low = 80, high = 65, level = 80;
  bool operator==(const AtticReverb &o) const { return decay == o.decay && predelay == o.predelay && width == o.width && low == o.low && high == o.high && level == o.level; }
  bool operator!=(const AtticReverb &o) const { return !(*this == o); }
};
constexpr int AtticReverbFields = 6;
const char *atticReverbFieldName(int f);     // DECAY, PREDELAY, WIDTH, LOW, HIGH, LEVEL
int &atticReverbField(AtticReverb &, int f);
float atticReverbTail(const AtticReverb &);  // seconds its tail rings (the return's shares are held that long)

struct AtticState {
  AtticPatch patch;
  int recipe = 0;
  uint32_t seed = 1;
  float morph = 1.f;          // MORPH, SNAPSHOTS: seconds (SETTINGS' MORPH tab)
  float randomMorph = 0.f;    // MORPH, RANDOMIZATION: seconds
  bool pitchGlide = false;    // MORPH, PITCH GLIDE: the pitches slide; off, a module whose pitches change fades over to itself anew
  float level = 0.8f;         // OUTPUT
  float pan = 0, delaySend = 0, reverbSend = 0;   // a PARLIAMENT seat's track: PAN (-1..1), its master DELAY / REVERB sends
  int routing = AtrRandom;    // ROUTING (attic_recipes.hpp): how a processor drawn sends its channels to the speakers
  int routeChannels = 2;      // the speakers the routes were drawn for (another count: drawn again)
  AtticReverb reverb;         // the master REVERB (standalone; saved with the session and in every snapshot)
  bool playing = false;
  uint64_t revision = 0;      // changed by every edit: the audio is sent the patch
  uint32_t morphSerial = 0;   // changed by a snapshot recalled or an X gesture: the audio goes to the patch over its MORPH
  int morphWhat = AmtSnapshots;   // which of the two it was (AtticMorph). Not saved
  // SNAPSHOTS: the whole machine (the patch, its recipe, OUTPUT, PLAY). Saved with the session.
  std::array<std::shared_ptr<const AtticState>, AtticSnapshots> snap{};
  int snapSlot = 0, activeSnap = -1;
  // The snapshot morph under way, for SNAPSHOTS' overlay: from which slot (-1: from no snapshot) to which (-1: none), and
  // how far the audio is (0 .. 1; -1: no morph). Not saved.
  int morphFromSnap = -1, morphToSnap = -1;
  float morphProgress = -1;
  // The editor's (attic_editor.cpp): the cursors. Not saved.
  int selected = 0;           // the processor shown
  int row = 0;                // -1 the chain, 0 its GLOBAL values, k + 1 unit k
  int focus = 0;              // the value chosen in the strip
  int modSelected = 0, modFocus = 0;   // the MODULATORS page
  int settingsField = 0;
  int settingsTab = 0;        // SETTINGS: AtticSettingsTab (standalone)
  int morphField = 0;         // the MORPH tab's row (AtticMorph, then PITCH GLIDE)
  int reverbField = 0;        // the REVERB tab's field
  int outboxField = 0;        // the SPEAKERS tab's field
  bool picking = false, pickAdd = false;   // the kind picker (a + tile, or SHIFT + B held): open, and for which
  bool pickMods = false;
  bool confirmRemove = false;              // FUNC + DOWN on CHAIN: "remove this module?" (ENTER yes, anything else no)
  bool moduleOpen = false;                 // B on CHAIN: the selected module's LEVEL / MIX panel
  int moduleRow = 0;                       // its row: 0 LEVEL / MIX, 1 SEND (a source)                   // (the picker of modulator kinds: MODULATORS' + tile)
  int pickItem = 0;
  // the - tiles: the processor or modulator they remove (the one the cursor last stood on)
  int removeTarget = 0, modRemoveTarget = 0;
  // PLAY's LOAD (GLOBAL PLAY's place in the strip; ENTER, LEFT or RIGHT on it): the card's samples, as GRANOLA's picker
  // shows them (the folders by group, then a folder's samples), NONE first. The sample under the cursor is heard in the
  // module at once; that is an audition (`audition` changes, not `revision`), so it is no step of the undo history.
  // ENTER keeps it (one step), BACK puts back the one it had.
  bool loading = false, loadFolder = true;
  int loadIndex = 0, loadShelf = 0, loadEntry = 0;
  std::string loadWas;
  uint64_t audition = 0;
  // PLAY's RECORD (build 219): ENTER (or LEFT / RIGHT) on it starts a take of what reaches the module, again ends it; the
  // main loop writes it to the card (AMALTHEA/SAMPLES/ATTIC) and the module plays it. One PLAY records at a time.
  int takeIndex = 0;
  uint64_t takeAsk = 0;   // (a take asked for: the main loop arms it)
  int sessionSlot = 0, activeSession = -1, sessionRequest = 0;   // the main loop does the file work (1 load, 2 save)
  bool sessionNew = false;
  std::array<uint8_t, AtticSessionSlots> sessionState{};
  uint64_t born = 0;
  std::vector<int> drawn;     // the recipes SHIFT + X drew of late: the next keeps off them. Not saved
  AtticBudget budget;         // the CPU its draws may take (a PARLIAMENT seat: atticSeatBudget). Not saved: the host's
  // What the audio reports (the processor shown: each unit's x, y, size and spread as they move; the modulators).
  int channels = 2;
  int liveProcessor = -1;
  std::array<std::array<float, 4>, AtticUnitsMax> live{};
  std::array<float, AtticModsMax> modNow{};
  std::array<std::array<float, AtticTrace>, AtticModsMax> trace{};
  int traceAt = 0;
  float meter = 0;
  std::array<float, 8> outboxMeter{};   // each channel's level (from the audio)
  SpeakerSettings speakers;   // SPEAKERS: the outputs' channels (saved with the session; ATTIC plays its units over them)
};

const char *atticMorphName(int what);          // SNAPSHOTS, RANDOMIZATION
std::string atticSoundShown(const std::string &path);
void atticLoadCancel(AtticState &);   // LOAD closed without ENTER: the module has its sample again   // PLAY's sample as LOAD names it (NO SAMPLE: none)
// LOAD's groups: each one's name and its first shelf, in shelf order (shelves of one group lie together).
std::vector<std::pair<std::string, int>> atticShelfGroups(const std::vector<AtticShelf> &);
float &atticMorphTime(AtticState &, int what);
// The patch just put in the state is to be reached over that MORPH (the caller bumps the revision).
void atticMorphTo(AtticState &, int what);

// Sessions (attic_session.cpp): plain text, one fact a line, written whole.
std::string atticSessionPath(const std::string &root, int slot);
bool saveAttic(const AtticState &, const std::string &root, int slot, std::string &error);
bool loadAttic(AtticState &, const std::string &root, int slot, std::string &error);
std::array<uint8_t, AtticSessionSlots> scanAttic(const std::string &root);
// A blank ATTIC: a patch drawn from any recipe (there is sound at PLAY), nothing playing.
void atticBlank(AtticState &, uint32_t seed, AtticBudget = {});
// A draw in flight: what it was asked (a copy of the patch, the recipe, a seed), what it gives back.
enum AtticDrawKind { AdNew, AdVary, AdModulator, AdProcessor, AdModulators, AdReplace, AdAdd, AdRemove, AdAddMod, AdRemoveMod, AdAddUnit, AdRemoveUnit };   // (AdModulators: FUNC + X on MODULATORS; AdReplace: SHIFT + B held; AdAdd / AdRemove: FUNC + UP / DOWN; AdAddUnit / AdRemoveUnit: FUNC + RIGHT / LEFT)
struct AtticDrawJob {
  AtticDrawKind kind = AdNew;
  AtticPatch patch;
  int recipe = 0, index = 0;
  int choice = -1;            // AdReplace / AdAdd: the kind chosen, -1 a pick in the same role
  std::vector<int> kinds;     // AdNew: kinds to keep (none: a whole new chain)
  std::vector<int> drawn;     // AdNew: the recipes drawn of late
  AtticBudget budget;
  uint32_t seed = 1;
  int routing = AtrRandom, channels = 2;   // (the processors drawn get their routes)
  uint64_t born = 0;
  std::atomic<bool> done{false};
  bool dropped = false;       // undone while it drew: not applied (the main thread's)
  std::thread thread;
  ~AtticDrawJob() { if (thread.joinable()) thread.join(); }
  void run();   // (attic_editor.cpp)
};

} // namespace amalthea
