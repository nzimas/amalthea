#pragma once
// DRUMATIC, the seventh appliance (docs/DRUMATIC.md): an industrial drum machine of eight ROWS, each a HOLOS rack drawn
// from a drum recipe (kicks, snares, hats, metal, power noise, percussion, texture, pulse). The rows run on one clock;
// a row can answer another (a FOLLOW sequencer) or be moved by it (a LINK modulator). The editor, the screens and the
// main loop share DrumaticState; the audio has its own copy (drumatic_dsp.hpp), sent whenever the state changes.
#include "granola.hpp"
#include "holos.hpp"
#include "drumatic_perf.hpp"
#include "bdsm.hpp"
#include "gleetch.hpp"
#include "neural.hpp"
#include "byteme.hpp"
#include "mekanos.hpp"
#include "morphine.hpp"
#include "thrifty.hpp"
#include <array>
#include <cstdint>
#include <memory>
#include <string>
namespace amalthea {

constexpr int DrumaticRows = 8;
// The drum machines a row can be (ROW SETTINGS, SOUND, ENGINE): HOLOS (a HOLOS rack), BDSM (a Metal Fetishist, bdsm.hpp),
// GLEETCH (an Ephemere part, gleetch.hpp), NEURAL (a whole Axon 3: seven neurons, seven voices, neural.hpp) and BYTEME
// (a Relic Waves of twelve generated sounds on the BITSTREAM sequencer, byteme.hpp) and MEKANOS (a macro oscillator on
// a sequencer of rules, chains and rows heard, mekanos.hpp), MORPHINE (a wavetable drum voice, morphine.hpp) and THRIFTY
// (a kit of five voices on one weak supply, thrifty.hpp). Each row
// plays its own; it keeps a patch of each, so switching back and forth loses nothing. (Saved by number: append only.)
enum DrumaticEngine : int { DeHolos, DeBdsm, DeGleetch, DeNeural, DeByteme, DeMekanos, DeMorphine, DeThrifty, DrumaticEngines };
const char *drumaticEngineName(int engine);
// A row: its rack and its mix. GranolaSound gives it GRANOLA's mix and LFO parts: LEVEL (value[GLevel]), TUNE, PAN,
// WIDTH, the filter, the sends, four LFOs and the MOD MATRIX (its first nine destinations: the rack's MACROS).
struct DrumaticRow : GranolaSound {
  HolosPatch hol{};
  uint32_t seed = 0;      // the last whole draw's (0: never drawn)
  uint32_t trim = 0;      // changed when the patch is new: the audio finds its level again
  uint64_t build = 0;     // changed when its structure changes: the main loop makes a new rack
  std::string name;       // its recipe's
  bool playing = false;   // PLAY starts and stops this row; SHIFT + PLAY every row
  bool mute = false, solo = false;
  // The LFOs' RATE as a division of the session tempo (holosSyncName), each locked to the bar: DRUMATIC's rows keep
  // time together. (GranolaLfo's rate in Hz is not used here.)
  std::array<uint8_t, GranolaLfos> lfoDiv{{2, 2, 2, 2}};
  // RHYTHM (the TRACKER's track timing): CLOCK (1/8 .. 4X of the tempo, 3 = 1X), DIRECTION (the TRACKER's walks over
  // the steps), SWING (-1: the session's, else 0 .. 100).
  int clock = 3, direction = 0, swing = -1;
  // ... and the FEEL of the row's rhythm, in every engine (holos.hpp): DENSITY, COMPLEXITY, RATCHETS (off by default) and how many.
  // Every new rhythm (X held, a new row, a variation) is drawn within it; changed, it moves the rhythm playing.
  HolosFeel feel{};
  // BDSM: the row's voice (its TEMPO is its clock), and its TRIGGER button (ENTER), a serial the audio strikes on.
  BdsmPatch bd{};
  uint32_t bdTrigger = 0;   // (the TRIGGER button of BDSM and GLEETCH alike)
  // GLEETCH: the row's voice (its CLOCK, STEPS and ROTATE are the RHYTHM tab's CLOCK, LENGTH and SHIFT).
  GleetchPatch gl{};
  // NEURAL: the row's network and its seven voices (its RESET, THRESHOLDS and SHIFT are the RHYTHM tab's DIRECTION,
  // LENGTH and SHIFT); the TRIGGER button strikes the selected neuron's voice.
  NeuralPatch ne{};
  // BYTEME: the row's code, its twelve sounds' settings, BITSTREAM and its eight STATES (its STEPS and ROTATE are the
  // RHYTHM tab's LENGTH and SHIFT); the TRIGGER button strikes the selected pad.
  BytePatch bt{};
  // MEKANOS: the row's voice and its sequencer (its CLOCK, STEPS and ROTATE are the RHYTHM tab's CLOCK, LENGTH and
  // SHIFT); the TRIGGER button strikes it.
  MorphinePatch mo{};
  MekanosPatch mk{};
  // THRIFTY: the row's supply, its five voices and their steps (the RHYTHM tab's LENGTH and SHIFT move all five loops);
  // the TRIGGER button strikes the voice chosen on the panel.
  ThriftyPatch th{};
  int engine = DeHolos;     // the drum machine this row plays
  // A snapshot's HOLOS SEQ memory (a TURING's register, a walk, the last degree): taken from the audio when it is
  // stored, put back into the rack when it is recalled (seqRestore changes; seqHeld: there is one).
  HolosSeqMemory seqMemory{};
  bool seqHeld = false;
  uint32_t seqRestore = 0;
  uint8_t out = 0;   // OUT (MIX): the channels it plays on (speakers.hpp's trackOut: 0 is 1-2)
  DrumaticRow();
};
// ROW SETTINGS (B): three tabs (SHIFT + F1 / F2): SOUND, RHYTHM (CLOCK, DIRECTION, LENGTH and SHIFT of the SEQ's
// steps, SWING) and MIX.
// (BDSM: CLOCK is the voice's TEMPO, LENGTH its STEPS and SHIFT its RANDOM SKIPS; GLEETCH: CLOCK, STEPS and ROTATE;
// the names and values follow the engine.)
// RHYTHM goes on: DENSITY, COMPLEXITY, RATCHETS (the FEEL, every engine).
enum DrumaticSetting : int { DsEngine, DsRecipe, DsTune, DsFilter, DsCutoff, DsResonance, DsClock, DsDirection, DsLength, DsShift, DsSwing,
                             DsDensity, DsComplexity, DsRatchets, DsLevel, DsPan, DsWidth, DsDelay, DsReverb, DsOut, DrumaticSettings };
// ROW SETTINGS' tabs: SOUND, RHYTHM, MIX, and (a MEKANOS row) ENGINE, shown between SOUND and RHYTHM. ENGINE's fields
// follow the settings: DsEngineTab + a MekanosEngineField.
constexpr int DrumaticRowTabs = 4, DrumaticClocks = 6, DrumaticDirections = 19;
enum DrumaticRowTabId : int { DrtSound, DrtRhythm, DrtMix, DrtEngine };
constexpr int DsEngineTab = DrumaticSettings;
int drumaticRowTabsOf(int engine);              // how many tabs a row of that engine shows
int drumaticRowTabShown(int engine, int place); // the tab at a place, left to right
int drumaticRowTabPlace(int engine, int tab);   // where a tab shows (-1: not on that engine)
float drumaticClockRatio(int clock);   // 1/8 .. 4
const char *drumaticRowTabName(int tab);
int drumaticRowTab(int setting);
int drumaticRowTabFirst(int tab);
int drumaticRowTabCount(int tab, int engine = DeHolos);
const char *drumaticSettingName(int, int engine = DeHolos);
std::string drumaticSettingValue(const DrumaticRow &, int setting, int engine = DeHolos);
float drumaticSettingBar(const DrumaticRow &, int setting, int engine = DeHolos);   // 0 .. 1, -1: no bar
bool drumaticSettingCentred(int setting);
// One click (RECIPE: the next recipe's row drawn; the caller rebuilds). `row`: which row it is.
void drumaticSettingStep(DrumaticRow &, int setting, int d, bool coarse, int row, uint32_t seed, int engine = DeHolos);
// SESSION SETTINGS (ENTER on SESSIONS): TEMPO (TEMPO, SWING, ROOT, SCALE), DELAY, REVERB, COMP (GRANOLA's effects),
// SPEAKERS (speakers.hpp: the editor works it). (Each row's ENGINE is its own: ROW SETTINGS.)
enum DrumaticSettingsTab : int { DtTempo, DtDelay, DtReverb, DtComp, DtSpeakers, DrumaticSettingsTabs };
constexpr int DrumaticTempoMin = 10, DrumaticTempoMax = 300;
// A blank session never starts under 120 BPM (owner); a row turned to MEKANOS lifts the tempo to 140 at least (IDM).
constexpr int DrumaticBlankTempoMin = 120, DrumaticMekanosTempoMin = 140, DrumaticMekanosTempoDrawn = 180;
// A row turned to MEKANOS in DRUMATIC: a tempo under 140 drawn again, 140 .. 180 (PARLIAMENT's seats keep the house's)
void drumaticMekanosTempo(struct DrumaticState &, uint32_t seed);
int drumaticSettingsFields(int tab);
const char *drumaticSettingsTabName(int tab);
const char *drumaticSettingsFieldName(int tab, int field);
std::string drumaticSettingsValue(const struct DrumaticState &, int tab, int field);
float drumaticSettingsBar(const struct DrumaticState &, int tab, int field);
bool drumaticSettingsCentred(int tab, int field);
void drumaticSettingsStep(struct DrumaticState &, int tab, int field, int d, bool coarse);
const char *drumaticDestName(int dest);   // the MOD MATRIX's rows: MACRO 1 .. 9, PAN, WIDTH, CUTOFF, RESONANCE, the sends
std::string drumaticMacroName(const DrumaticRow &, int macro);   // a macro's knob, in the row's engine
std::string drumaticRowName(const DrumaticRow &);                // its recipe's, in the engine it plays
int drumaticRowRole(const DrumaticRow &);                        // the role it plays (HolosDrumRole): a kick, mostly

constexpr int DrumaticSnapshots = 64, DrumaticSessionSlots = 64;
struct LifebloodState;struct LifebloodSession;
// A SNAPSHOT: the whole machine (every row with its PLAY, MUTE and SOLO, the clock, the key, the effects, LIFEBLOOD's
// network). Recalling it starts and stops the rows as they were; the rows still playing keep their place on the clock.
struct DrumaticSnapshot {
  std::array<DrumaticRow, DrumaticRows> row{};
  int rows = DrumaticRows;   // the rows shown (before build 139: all eight)
  bool bypass = false;       // LIFEBLOOD's BYPASS
  bool play = true;   // the rows' PLAY was taken (false: a snapshot saved before build 131, which leaves PLAY alone)
  int tempo = 132, swing = 0, root = 0, scale = 2;
  GranolaFx fx;
  bool lifeblood = false;
  std::shared_ptr<const LifebloodState> network;
};

struct DrumaticState {
  std::array<DrumaticRow, DrumaticRows> row{};
  int tempo = 132;        // BPM
  int swing = 0;          // 0 .. 100 (the off sixteenths later)
  int root = 0, scale = 2;
  GranolaFx fx;
  bool kit = false;       // the first kit was drawn (the editor draws it on first open)
  // The rows shown: a blank session shows one (the editor's openDrumatic); the + at the end of the top line adds the
  // next, up to eight. The rows past them are drawn (the kit's) but never play. (A session saved before build 139:
  // all eight.)
  int rows = DrumaticRows;
  bool plus = false;      // F1 / F2 reached the + (ENTER adds a row)
  bool shown(int k) const { return k >= 0 && k < rows; }
  void playAll(bool on) { for (int k = 0; k < DrumaticRows; ++k) row[size_t(k)].playing = on && k < rows; }
  bool anyPlaying() const { for (auto &r : row) if (r.playing) return true; return false; }
  bool anySolo() const { for (auto &r : row) if (r.solo) return true; return false; }
  bool audible(int k) const { const auto &r = row[size_t(k)]; return !r.mute && (r.solo || !anySolo()); }
  int selected = 0;
  // The rack (the ROW page): the row of the rack shown and the panel chosen (per DRUMATIC row), the knob (per unit).
  std::array<uint8_t, DrumaticRows> holRow{}, holPanel{};
  std::array<std::array<uint8_t, HolosUnits>, DrumaticRows> holCell{};
  // BDSM's panel: the section chosen (per row), the control in each section.
  std::array<uint8_t, DrumaticRows> bdSection{};
  std::array<std::array<uint8_t, BdsmSections>, DrumaticRows> bdCell{};
  // GLEETCH's panel: the section chosen (per row), the control in each section.
  std::array<uint8_t, DrumaticRows> glSection{};
  std::array<std::array<uint8_t, GleetchSections>, DrumaticRows> glCell{};
  // NEURAL's panel: the section, the neuron chosen, the NETWORK's target (the neuron a connection goes to), the control
  // in each section (per row).
  std::array<uint8_t, DrumaticRows> neSection{}, neNeuron{}, neTarget{};
  std::array<std::array<uint8_t, NeuralSections>, DrumaticRows> neCell{};
  // BYTEME's panel: the section, the pad, the STATE and the step chosen, the control in each section (per row).
  std::array<uint8_t, DrumaticRows> btSection{}, btPad{}, btState{}, btStep{};
  std::array<std::array<uint8_t, ByteSections>, DrumaticRows> btCell{};
  // MEKANOS's panel: the section chosen (per row), the control in each section.
  std::array<uint8_t, DrumaticRows> mkSection{};
  std::array<std::array<uint8_t, MekanosSections>, DrumaticRows> mkCell{};
  std::array<uint8_t, DrumaticRows> moSection{};   // MORPHINE: each row's part, and its control in each
  std::array<std::array<uint8_t, MorphineSections>, DrumaticRows> moCell{};
  std::array<uint8_t, DrumaticRows> thSection{};   // THRIFTY: each row's part (the SUPPLY, then the voices), and its control in each
  std::array<std::array<uint8_t, ThriftySections>, DrumaticRows> thCell{};
  int setting = DsEngine;                     // ROW SETTINGS' row
  int lfoTab = 0, lfoRow = 0, lfoColumn = 0;bool lfoEdit = false;   // the LFO page (A), as GRANOLA's
  int mixerField = 0;bool mixerEdit = false;  // the MIXER (FUNC + bottom-middle)
  int settingsTab = 0, settingsField = 0;     // SESSION SETTINGS
  SnapshotBank<DrumaticSnapshot, DrumaticSnapshots> snapshots;
  std::array<bool, DrumaticSnapshots> stored{};
  int snapshotSlot = 0, activeSnapshot = -1;
  uint32_t snapshotEdits = 0;   // a snapshot stored (counted; the undo history's stamp)
  int sessionSlot = 0, activeSession = -1, sessionRequest = 0;   // the main loop does the file work (1 load, 2 save)
  bool sessionNew = false;   // SESSIONS: the cursor is on + (ENTER: a blank slate)
  uint64_t born = 0;         // which state this is: a new one (entered again, or +) is new to the main loop too
  std::array<uint8_t, DrumaticSessionSlots> sessionState{};
  bool lifeblood = false;   // Y was pressed: the rows play through LIFEBLOOD
  SpeakerSettings speakers;   // SPEAKERS: the outputs' channels (saved with the session)
  bool hostRun = false;     // PARLIAMENT (build 159): the clock runs while any seat plays, a row playing or not
  // PERFORMANCE (FUNC + B; drumatic_perf.hpp): the letter buttons held to play, nothing kept. Never saved.
  bool perf = false;
  std::array<bool, DrumaticPads> pad{};       // X, A, B, Y held
  uint32_t shuffleSeed = 1, wobbleSeed = 1, gateSeed = 1, freezeSeed = 1;   // drawn at each press
  std::array<int8_t, DrumaticRows> perfSource{};   // (the audio's report) whose steps each row plays now (-1 its own)
  uint32_t perfTwisted = 0, perfWobbling = 0;      // (the audio's report) the rows twisted / wobbling now
  int perfWarp = 0;                                // (the audio's report) the break playing
  uint32_t perfGated = 0;int perfFrozen = 0;       // (the audio's report) the rows GATE mutes now; FREEZE's loop in sixteenths
  // What the audio reports back (the main loop copies it).
  std::array<HolosView, DrumaticRows> view{};
  std::array<std::array<float, GranolaLfos>, DrumaticRows> lfoNow{};
  std::array<float, DrumaticRows> meter{};
  std::array<float, DrumaticRows> hit{};   // each row's last hit, fading (0 .. 1)
  std::array<BdsmView, DrumaticRows> bdView{};
  std::array<GleetchView, DrumaticRows> glView{};
  std::array<NeuralView, DrumaticRows> neView{};
  std::array<ByteView, DrumaticRows> btView{};
  std::array<ByteThumbs, DrumaticRows> btThumbs{};
  std::array<MorphineView, DrumaticRows> moView{};
  std::array<ThriftyView, DrumaticRows> thView{};
  std::array<MekanosView, DrumaticRows> mkView{};   // each BYTEME row's twelve sounds, pictured (serial: the kit)
  double beat = 0;                         // the transport, in beats (0 while stopped)
  uint64_t revision = 0;
};
// The first kit: a row of each role, in order (KICK .. PULSE), every one from `seed`, in the engine each row plays.
void drumaticDrawKit(DrumaticState &, uint32_t seed);
// ENGINE: a row plays another drum machine. Never drawn in it, it is drawn now (its role's recipe, from `seed`).
void drumaticSetRowEngine(DrumaticState &, int row, int engine, uint32_t seed);
void drumaticSetEngine(DrumaticState &, int engine, uint32_t seed);   // every row
// The gestures, in the row's engine: a whole row (any recipe, -1, or one), its rhythm, its tone varied. Each marks
// what the audio must do.
void drumaticDrawRow(DrumaticState &, int row, uint32_t seed, int recipe = -1);
void drumaticDrawRhythm(DrumaticState &, int row, uint32_t seed);
void drumaticVary(DrumaticState &, int row, uint32_t seed);
void drumaticSyncLfos(DrumaticRow &);   // after GRANOLA's die: each LFO's Hz as the nearest division
void drumaticHolChanged(DrumaticRow &, const HolosPatch &was);   // after an edit: a new rack when its structure changed
// The rows a row listens to (a FOLLOW's or a LINK's ROW), as a mask.
uint32_t drumaticListensTo(const DrumaticRow &);
void drumaticStoreSnapshot(DrumaticState &, int slot, const LifebloodSession *network);
void drumaticRecallSnapshot(DrumaticState &, int slot, LifebloodSession *network);
// UNDO (undo.cpp): the machine as a snapshot holds it (LIFEBLOOD's network is LIFEBLOOD's own), with the SNAPSHOTS bank
// (shared with `previous` while no snapshot was stored); put back as a snapshot is recalled, PLAY left as it is.
std::shared_ptr<const void> drumaticUndoTake(const DrumaticState &, const std::shared_ptr<const void> &previous);
void drumaticUndoPut(DrumaticState &, const void *taken, bool play);   // play: PLAY back too (a snapshot recall undone)
// The + : one row more (the next of the kit, its FOLLOW and LINK pointed at the rows shown). False at eight.
bool drumaticAddRow(DrumaticState &);
void drumaticApplyFeel(DrumaticRow &);   // the row's FEEL into every engine's patch it holds (holosApplyFeel, bdsmApplyFeel ..)
// A HOLOS row's FOLLOW and LINK listen only to the rows shown (alone, it plays a PATTERN of its own).
void drumaticFitRows(DrumaticState &, int row, uint32_t seed);
// Sessions (<bank>/slot-NN.drumatic, text; LIFEBLOOD's network beside it as slot-NN.lifeblood).
std::string drumaticSessionPath(const std::string &root, int slot);
std::string drumaticNetworkPath(const std::string &root, int slot);
bool saveDrumatic(const DrumaticState &, const LifebloodSession &, const std::string &root, int slot, std::string &error);
bool loadDrumatic(DrumaticState &, LifebloodSession &network, const std::string &root, int slot, std::string &error);
std::array<uint8_t, DrumaticSessionSlots> scanDrumatic(const std::string &root);
} // namespace amalthea
