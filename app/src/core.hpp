#pragma once
#include <algorithm>
#include <array>
#include <bitset>
#include "insert_settings.hpp"
#include "macro_settings.hpp"
#include "speakers.hpp"
#include <cstdint>
#include <functional>
#include <string>
#include <vector>
#include <memory>
namespace amalthea {
constexpr int Tracks = 12, MaxRows = 256, Instruments = 21, PatternRows = 16, Columns = 6;
// The event conditions a Project payload holds in place: INST, FX 1, FX 2, MOD 1 (MOD 2's come in
// its own AMAL32 section).
constexpr int EventConditionBytes=Tracks*MaxRows*4*2;
constexpr uint8_t NoInstrument = 255;
constexpr int Directions = 19;
enum class FxType : uint8_t {
  None,
  Reverb,
  Delay,
  Distortion,
  Saturation,
  Overdrive,
  Bitcrush,
  Redux,
  Wavefold,
  Fuzz,
  Rectify,
  Diode,
  Rat,
  Lowpass,
  Highpass,
  Tremolo,
  Stutter,
  Pan,
  Volume,
  Clouds,
  AmpSim,
  Biztortion,
  Rotor,
  Space,
  Abrasion,
  Corrosion,
  Modulation,
  Filter,
  QDelay,
  ChowMatrix,
  CrushClone,
  Frequalizer,
  Rings, Fracture2, CrazyIvan, Bitmurderer, LoFi,
  Random,   // each trigger loads a different effect with its own parameters (AMOUNT scales it)
  Flanger, Phaser,   // AMAL22: appended after RANDOM so stored effect numbers keep their meaning
  // AMAL23: native effects (native_fx.hpp), batch 1. Append only.
  Oops, BufferOverride, Livecut, SupaTrigga, BeatRepeat, TimeShaper, Jumblr, Scrubby, Glitchlets, Skidder,
  // Batch 3 follows batch 2. Append only.
  Choppr, GateShaper, TremoSquare, Beads, Softcut, Transverb, GlitchShifter, PitchNasty, Amalgam, Geometer, MultiBandDistortion, Disintegrate, BitGlitter, Pafnuty,
  Cyanide, Polarizer, Angr, Warps, FreqShifter, BrokenFft, Treemonster, RingMod, Combulator, Resonator, Vocoder, Smr, RezSynth, TalkBox, MdaVocoder, RePsycho,
  Count
};
constexpr int GlobalInsertCount=22+NativeCount;
constexpr int NoteParameters=7;
constexpr uint8_t Inherit=255;
constexpr int NoteLockBytes=Tracks*MaxRows*NoteParameters;
constexpr int FilterSettingsBytes=Tracks*2*5;
constexpr int PortSettingsBytes=Tracks*2*(128+6+8*14+11+32+7+4+20+19+5);
constexpr int ModulationSettingsBytes=Tracks*2*(11+11);   // AMAL22: FLANGER and PHASER profiles
enum NoteParameter { NotePan,NoteVolume,NoteDelay,NoteReverb,NoteAbrasion,NoteCorrosion,NoteModulation };
const std::array<FxType,GlobalInsertCount>& globalInsertTypes();
struct Project;
// Battery: the screen goes dark, then the Brick powers off, after so many minutes without a button.
constexpr int ScreenOffMin=5,ScreenOffMax=60,PowerOffMin=30,PowerOffMax=60,IdleStep=5;
struct DeviceSettings {
  uint8_t brightness=100;
  uint8_t screenMinutes=ScreenOffMin, powerMinutes=PowerOffMin;   // power off never comes before the screen goes dark
  // One bit per FxType (the native effects take the numbers past 63).
  std::bitset<128> disabledInserts{};
  // OUTBOX 8: the outputs with speakers (bit 0: OUT 1; never none). ATTIC plays as many channels as there are, and
  // routes to these only. The room's, not a session's: kept here.
  uint8_t outboxSpeakers=0xff;
  // USB AUDIO: the bottom port looks for USB gear (OUTBOX 8, LIFEBLOOD 12-STEP, DUELER). Off: it stays a plain
  // computer connection, and never turns host (the 5 V it gives as host disturbed Bluetooth speakers playing).
  bool usbAudio=false;
  bool insertEnabled(FxType type)const{return !disabledInserts[int(type)];}
  bool operator==(const DeviceSettings&o)const{return brightness==o.brightness&&screenMinutes==o.screenMinutes&&powerMinutes==o.powerMinutes&&disabledInserts==o.disabledInserts&&outboxSpeakers==o.outboxSpeakers&&usbAudio==o.usbAudio;}
  bool operator!=(const DeviceSettings&o)const{return !(*this==o);}
};
// A folder for a file about to be written. On the Brick /data/amalthea is a symlink to
// /mnt/UDISK/tracker-linux, and the device's libstdc++ reports an error from create_directories for
// it, which stopped the device, Bluetooth and Wi-Fi settings saving. A folder that is there (through
// a symlink or not) is fine; only one that is missing and cannot be made is an error.
bool ensureFolder(const std::string &dir);
bool saveDeviceSettings(const DeviceSettings &,const std::string &,std::string &);
// Bluetooth MIDI, device-wide (bluetooth.amalthea beside the device settings; never in a session).
struct BluetoothSettings {
  bool enabled=false, clockOut=true, notesOut=true, followClock=true;
  std::string remembered;      // the controller the Brick reconnects to (AA:BB:CC:DD:EE:FF)
  uint8_t rememberedType=1;
  // the speakers or headphones the stereo output plays to (BR/EDR), whenever they are there: up to two (build 158), each
  // playing the whole stereo output
  std::vector<std::string> speakers;
  bool operator==(const BluetoothSettings&o)const{return enabled==o.enabled&&clockOut==o.clockOut&&notesOut==o.notesOut&&followClock==o.followClock&&remembered==o.remembered&&rememberedType==o.rememberedType&&speakers==o.speakers;}
  bool operator!=(const BluetoothSettings&o)const{return !(*this==o);}
};
bool saveBluetoothSettings(const BluetoothSettings &,const std::string &,std::string &);
bool loadBluetoothSettings(BluetoothSettings &,const std::string &,std::string &);
// What the BLUETOOTH page shows, copied from the radio by the main loop.
struct BluetoothView {
  enum Power { Off, Starting, On, Failed } power=Off;
  std::string failure;
  struct Device { std::string name,address; uint8_t type=1; bool connected=false,connecting=false,host=false,audio=false,streaming=false,known=false; };   // known: paired before (listed first)
  std::vector<Device> devices;   // controllers and speakers found (or connected), then computers and phones connected to the Brick
  std::string audioFailure;      // why the speaker did not take the sound
  bool searching=false;          // SEARCH pressed and still looking
};
// Devices of one name (two pairs of the same speakers): each its number after the name, by its address, so a pair keeps
// its number from one listing to the next.
void numberTwins(std::vector<BluetoothView::Device> &);
// The BLUETOOTH tab's rows: BLUETOOTH on / off; MIDI | AUDIO (LEFT / RIGHT); then that side's own: SEARCH, its devices, and
// for MIDI its three switches (CLOCK OUT, NOTES OUT, FOLLOW CLOCK). Switched off, only the first.
constexpr int BluetoothMidi=0,BluetoothSound=1,BluetoothSideItem=1,BluetoothSearchItem=2,BluetoothRows=3,BluetoothToggles=3;
constexpr int SettingsTabs=4,SettingsScreen=0,SettingsBluetooth=1,SettingsUsb=2,SettingsWifi=3;
constexpr int WifiFindItem=1,WifiRows=2;   // the WI-FI tab: WI-FI, FIND UPDATE, then the networks
constexpr int BluetoothSearchSeconds=20;   // one press of SEARCH looks this long (nothing is scanned for otherwise)
// Wi-Fi, device-wide (wifi.amalthea beside the device settings, readable by root only; never in a
// session): on or off, and the one network the Brick joins whenever it is on.
struct WifiSettings {
  bool enabled=false;
  std::string ssid,passphrase;   // raw bytes; no passphrase: an open network
  bool operator==(const WifiSettings&o)const{return enabled==o.enabled&&ssid==o.ssid&&passphrase==o.passphrase;}
  bool operator!=(const WifiSettings&o)const{return !(*this==o);}
};
bool saveWifiSettings(const WifiSettings &,const std::string &,std::string &);
bool loadWifiSettings(WifiSettings &,const std::string &,std::string &);
// What the WI-FI page shows, copied from the radio by the main loop.
struct WifiView {
  enum Power { Off, Starting, On, Failed } power=Off;
  enum Link { Idle, Joining, Address, Connected, WrongPassword, NotFound } link=Idle;
  std::string failure,address;int signal=-100;
  struct Network { std::string ssid; int signal=-100; bool secured=false,supported=true; };
  std::vector<Network> networks;
};
// The WI-FI password keyboard: three pages of keys, then a row of wide keys.
constexpr int WifiKeyPages=3,WifiKeyRows=4;
const char *wifiKeyRow(int page,int row);   // the keys of a row (ASCII)
enum WifiWideKey { WifiKeyPage, WifiKeySpace, WifiKeyDelete, WifiKeyOk, WifiWideKeys };
bool loadDeviceSettings(DeviceSettings &,const std::string &,std::string &);
// A trigger condition: the OCCURRENCE-th of every EVERY cycles of its column (1:1 always).
struct Condition {
  uint8_t occurrence = 1, every = 1;
  bool always() const {return occurrence==1&&every==1;}
};
// FX LFO (the step editor's LFO tab): one oscillator moving 3 .. all of the effect's parameters for
// the effect's whole LENGTH. Never a parameter that shifts or glides pitch (delay times, tuning, speed,
// wow, vibrato ...), nor a level, feedback or switch (fx_lfo.cpp says which). OFF by default.
enum FxLfoShape : uint8_t { LfoOff, LfoSine, LfoTriangle, LfoRandom, LfoShapes };
constexpr uint8_t LfoAllTargets = 255;
struct FxLfo {
  uint8_t shape = LfoOff;
  uint8_t rate = 40;      // 0 .. 100: 0.05 .. 12 Hz
  uint8_t depth = 40;     // 0 .. 100: at 100 the parameter can go end to end, either way
  uint8_t targets = 3;    // how many parameters, 1 .. all (LfoAllTargets); the die draws 3 .. all
  uint32_t seed = 1;      // which ones, and the RANDOM shape's draws
  bool operator==(const FxLfo &o) const {return shape==o.shape&&rate==o.rate&&depth==o.depth&&targets==o.targets&&seed==o.seed;}
  bool operator!=(const FxLfo &o) const {return !(*this==o);}
};
struct Effect {
  FxType type = FxType::None;
  uint8_t value = 0;   // DRY/WET MIX: 0 dry .. 100 fully wet
  uint8_t length = 1;  // LENGTH in FX-column steps (1 .. MaxFxLength); tails then fade out
  // RANDOM (step editor): each time the step plays (its condition allows it), the chosen
  // effect gets a newly drawn parameter set; the step's DRY/WET MIX stays as set.
  bool random = false;
  bool randomEveryStep = false;   // RANDOM's EVERY: CYCLE (when the step loads) or STEP (each step of its LENGTH)
  // Each FX parameter's own condition, on the FX column's cycle. Not met: LENGTH plays as one
  // step, RANDOM as NO. (The effect itself, with its DRY/WET MIX, uses the cell's condition.)
  Condition lengthCondition{}, randomCondition{};
  FxLfo lfo{};Condition lfoCondition{};   // (not met: the LFO stays off)
};
constexpr int MaxFxLength = 64;
constexpr uint8_t DefaultFxMix = 50; // a newly chosen effect starts half wet
// FLANGER and PHASER blend their own dry path to form the notches, so they start fully wet.
inline uint8_t defaultFxMix(FxType t){return t==FxType::Flanger||t==FxType::Phaser?100:DefaultFxMix;}
// Effects with memory (reverb, delay, granular, resonator): their tail rings out when they end.
// Every insert's output is also held to a decaying memory of its input (see InsertEffect),
// so no effect can sustain itself: ringing ones fade within RingingTailSeconds, others
// within ShortTailSeconds of their input going quiet.
constexpr float RingingTailSeconds=6,ShortTailSeconds=1.5f;
constexpr bool ringingEffect(FxType t){return t==FxType::Space||t==FxType::Clouds||t==FxType::QDelay||t==FxType::ChowMatrix||t==FxType::Rings;}
// MOD column cell. OFFSET shifts its own row's note; TRANSPOSE shifts every note from its
// row to the end of the MOD column's cycle (or the next TRANSPOSE), offsets included.
// RANDOM redraws up to three of the NOTE column's parameters of its row's note each time
// it is applied (its condition met). Append only (sessions store the number).
// SHUFFLE (its condition met) holds from its row to the end of the MOD column's cycle (or the
// next SHUFFLE, which draws anew): the NOTE column's steps are replayed by its RECIPE, and each
// step played gets variations drawn by its DEPTHS (rhythm, note, tone, the NOTE locks).
// CHORD plays its row's note as a triad of the session scale (its FORM, on a DEGREE of the scale
// from the note). ARP plays its row's note (or the track's last) as an arpeggio for LENGTH NOTE
// steps; a note written inside that span moves the arpeggio to it, a note-off ends it.
enum class ModifierType : uint8_t { None, Offset, Transpose, Random, Shuffle, Chord, Arp };
constexpr int ModifierTypes = 7;
// Triad forms, as steps of the scale from the chord's root (in CHROMATIC, as semitones):
// after BIGORNA's and TONITOR's chord modes. Stored numbers: append only.
enum ChordForm : uint8_t { FormTriad, FormInv1, FormInv2, FormOpen, FormOpenInv1, FormOpenInv2, FormSus2, FormSus4, FormFourths, FormFifths, FormPower, FormCluster, FormLow, ChordForms };
const char *chordFormName(int);
const char *chordFormAbbreviation(int);
constexpr int ChordDegrees = 7;   // I .. VII: the chord's root, so many steps of the scale above the note
const char *chordDegreeName(int);
// The three notes of a triad on `note` (clamped to 0 .. 119).
std::array<int,3> chordNotes(int note,int form,int degree,const Project &);
// ARP modes (after BIGORNA's arpeggiator). Stored numbers: append only.
enum ArpMode : uint8_t { ArpUp, ArpDown, ArpUpDown, ArpDownUp, ArpUpDownInclusive, ArpRandom, ArpWalk, ArpConverge, ArpDiverge, ArpPinky, ArpThumb, ArpSkip, ArpStutter, ArpModes };
const char *arpModeName(int);
// ARP rates: notes per NOTE step.
constexpr int ArpRates = 9;
const char *arpRateName(int);
double arpRate(int);
// ARP settings, by stored number. FORM 0 is the note alone (spread over RANGE), else a chord form + 1.
enum ArpSetting : uint8_t { ArpSetRate, ArpSetLength, ArpSetRange, ArpSetGate, ArpSetForm, ArpSetDensity, ArpSetOctave, ArpSetBass, ArpSettings };
const char *arpSettingName(int);
std::string arpSettingText(int setting,int value);
int arpSettingMin(int),arpSettingMax(int);
// The ARP tabs after TYPE / MODE: ARP (RATE, LENGTH, RANGE, GATE), NOTES (FORM, DENSITY, OCT RND, BASS).
constexpr int ArpTabs = 2;
std::vector<int> arpTabSettings(int tab);
const char *arpTabName(int tab);
// The notes an arpeggio walks, low to high: its FORM over RANGE octaves from `note`.
// (Never more than MaxArpNotes; no allocation: the audio thread calls it.)
constexpr int MaxArpNotes = 12;
int arpPool(int note,const std::array<uint8_t,ArpSettings> &,const Project &,std::array<int,MaxArpNotes> &out);
struct Track;
// The NOTE rows an ARP spans: from each row with an ARP cell (MOD 1 or MOD 2), its LENGTH in NOTE
// steps (wrapping round the column). Their pan, volume and sends play under the arpeggio.
std::array<bool,PatternRows> arpRows(const Track &);
// The pool index the arpeggio plays at its `n`-th note (pool of `size`). seed: RANDOM / WALK.
int arpIndex(int mode,int n,int size,int previous,uint32_t &seed);
// SHUFFLE recipes: how the steps are replayed while it holds. ANY draws one of the others each
// time it starts (never the same twice running); AS WRITTEN keeps the steps and only varies them.
// REPEAT loops a window of 1..8 steps, HALF / DOUBLE play the steps at half / double speed,
// REVERSE plays windows of 4 or 8 backwards (each first step in place), CHOP swaps the beats of
// each 16 steps (the first in place), ROLL plays as written with more ratchets, TRADE plays
// another track's rhythm (its steps, lengths and locks) on this track's sound and notes -- with
// no other track holding notes, the track's own steps. Stored numbers: append only.
enum ShuffleRecipe : uint8_t { RecipeAny, RecipeAsWritten, RecipeRepeat, RecipeHalf, RecipeDouble, RecipeReverse, RecipeChop, RecipeRoll, RecipeTrade, ShuffleRecipes };
const char *shuffleRecipeName(int);
// SHUFFLE depths, 0 (off) .. 100: how likely (and how far) each step played is varied.
// The seven lock depths follow the NOTE parameters' order. Stored numbers: append only.
enum ShuffleDepth : uint8_t { DepthRatchet, DepthFlam, DepthGap, DepthLength, DepthNote, DepthTone, DepthLock, ShuffleDepths = DepthLock + 7 };
const char *shuffleDepthName(int);
// The depths each SHUFFLE tab after TYPE / RECIPE holds: RHYTHM, TONE, SENDS.
constexpr int ShuffleTabs = 3;
std::vector<int> shuffleTabDepths(int tab);
const char *shuffleTabName(int tab);
// TONE: each instrument a SHUFFLE track plays gets this many variations of its sound to draw from.
constexpr int ShuffleTones = 3;
uint32_t shuffleToneVariation(const Project &,int track,int slot,int k);
// RANDOM targets. ANY (first target only) draws one of the parameters each time and leaves
// the other two targets unused; otherwise every chosen target is drawn. NOTE draws a note
// of the session scale and root note within an octave of the row's note. Stored numbers.
enum RandomTarget : uint8_t { TargetNone, TargetAny, TargetNote, TargetLength, TargetLock, RandomTargets = TargetLock + NoteParameters };
constexpr int ModifierTargets = 3;
const char *randomTargetName(int);
struct Modifier {
  int8_t semitones = 0;
  ModifierType type = ModifierType::None;
  std::array<uint8_t,ModifierTargets> targets{{TargetAny,TargetNone,TargetNone}};
  // SHUFFLE: the recipe and the depths (kept, but unused, by the other types).
  uint8_t recipe = RecipeAny;
  std::array<uint8_t,ShuffleDepths> depth{{30,20,0,0,0,0, 0,30,0,0,0,0,0}};
  // CHORD: its form and degree (0: I).
  uint8_t form = FormTriad, degree = 0;
  // ARP: its mode and settings: RATE 2X, LENGTH 4, RANGE 1, GATE 50%, FORM TRIAD, DENSITY 100%,
  // OCT RND 0%, BASS OFF.
  uint8_t arpMode = ArpUp;
  std::array<uint8_t,ArpSettings> arp{{6,4,1,50,1,100,0,0}};
  // OFFSET and ARP: REPEATS, the column cycles in a row the cell plays once its condition is
  // met (1: just that cycle). Kept, but unused, by the other types.
  uint8_t repeats = 1;
  bool operator==(const Modifier &o) const {return semitones==o.semitones&&type==o.type&&targets==o.targets&&recipe==o.recipe&&depth==o.depth&&form==o.form&&degree==o.degree&&arpMode==o.arpMode&&arp==o.arp&&repeats==o.repeats;}
  bool operator!=(const Modifier &o) const {return !(*this==o);}
};
constexpr int MaxRepeats = 16;
constexpr bool repeatingModifier(ModifierType t){return t==ModifierType::Offset||t==ModifierType::Transpose||t==ModifierType::Arp;}
constexpr bool validTargets(const std::array<uint8_t,ModifierTargets> &t){
  if(t[0]==TargetNone||t[0]>=RandomTargets)return false;
  for(int i=1;i<ModifierTargets;i++){if(t[i]>=RandomTargets||t[i]==TargetAny)return false;if(t[0]==TargetAny&&t[i]!=TargetNone)return false;
    for(int j=0;j<i;j++)if(t[i]!=TargetNone&&t[i]==t[j])return false;}
  return true;
}
struct Step {
  int16_t note = -1;
  uint8_t instrument = NoInstrument;
  std::array<Effect, 2> fx{};
  Condition condition{}; // NOTE condition; retained in the original file payload
  std::array<Condition,Columns-1> eventConditions{};
  Modifier modifier{};    // MOD 1 (stored column 4)
  Modifier modifier2{};   // MOD 2 (stored column 5)
  std::array<uint8_t,NoteParameters> locks{{Inherit,Inherit,Inherit,Inherit,Inherit,Inherit,Inherit}};
  // NOTE LENGTH in steps (1 .. 64). Reaching the next note makes a click-free legato into it.
  uint8_t length = 1;
  // Each NOTE parameter's own condition, on the NOTE column's cycle, independent of the
  // others (the note itself uses `condition`). Not met: LENGTH plays as one step, a lock
  // as the track's value.
  Condition lengthCondition{};
  std::array<Condition,NoteParameters> lockConditions{};
  // INSTRUMENT column: a per-row variation of the row's instrument sound (0: the patch as
  // it is). The seed redraws the patch's non-pitch parameters; pitch and tuning never change.
  uint32_t variation = 0;
};
// FUNC + hold X on the INSTRUMENT column draws at most this many distinct variations per
// track; later rows of a longer column reuse earlier rows' variations of the same instrument.
constexpr int VariationsPerTrack = 16;
constexpr int MaxNoteLength = 64;
// On-screen / cursor order of the columns: NOTE, INST, MOD 1, MOD 2, FX 1, FX 2.
// Stored column numbers (sessions, settings, densities) are unchanged: MOD 2 is column 5.
constexpr int ColumnOrder[Columns]={0,1,4,5,2,3};
constexpr int columnPosition(int c){return c<=1?c:c==4?2:c==5?3:c+2;}
// The two MOD columns: each runs on its own length, clock and direction, with its own condition.
// On one row their OFFSETs (and the TRANSPOSEs in effect) add up and both RANDOMs draw; a track
// plays one CHORD, SHUFFLE and ARP at a time: where both columns start one, MOD 2's wins.
constexpr bool modColumn(int c){return c==4||c==5;}
inline Modifier &cellModifier(Step &s,int column){return column==5?s.modifier2:s.modifier;}
inline const Modifier &cellModifier(const Step &s,int column){return column==5?s.modifier2:s.modifier;}
struct ColumnSettings {
  uint8_t length=0,clock=255,direction=255; // inherit the corresponding track value
};
// Step volumes (locks, Volume FX) are written against the default fader: a step
// plays at its own value while the track sits at DefaultTrackLevel, and the
// fader scales every step proportionally (step x level / DefaultTrackLevel).
constexpr int DefaultTrackLevel = 90;
struct Track {
  std::array<Step, MaxRows> steps{};
  uint8_t level = DefaultTrackLevel;
  int8_t pan = 0;
  uint8_t out = 0;   // OUT: the channels it plays on (speakers.hpp's trackOut: 0 is 1-2)
  bool mute = false, solo = false;
  uint8_t length = PatternRows, clock = 3, direction = 0, instrument = 0;
  uint8_t delaySend = 0, reverbSend = 0;
  std::array<uint8_t,3> macroSend{};
  uint8_t macroOverride=0;
  std::array<MacroSettings,3> macros=defaultMacros();
  std::array<InsertSettings,2> inserts{};
  std::array<ColumnSettings,Columns> columns{};
};
constexpr int MasterModules = 11, MasterParameters = 4;
// Instrument slots retain their identity while the contained engine patch changes.
constexpr int SynthEngines = 21;
constexpr int FmDrumEngine = 11, ObradorEngine = 12, RingsEngine = 13, PlaitsEngine = 14, FizmoEngine = 15, Jd990Engine = 16, MorphineEngine = 17, AcxelEngine = 18, GendynEngine = 19, SteamEngine = 20;
constexpr bool wholeEngine(int e){return e==FizmoEngine||e==Jd990Engine||e==AcxelEngine||e==GendynEngine||e==SteamEngine;}
// FIZMO, JD-990, ACXEL, GENDYN and STEAMPIPE are a whole machine a track (tracker_vault.hpp): two tracks at once, and the first two need files on the card. So no draw brings them in: a random
// INSTRUMENT is one of those before it, as it always was; and MORPHINE (tracker_morphine.hpp), which any number of tracks play, once its waves are on the card.
constexpr int DrawnInstruments = 15;
constexpr int BankSlots = 15;   // the slots of a session's own layout, since AMAL26; the sixteenth follows at its end (AMAL38), the seventeenth after it (AMAL39), the eighteenth after that (AMAL40), the nineteenth (AMAL41), the twentieth (AMAL42), the twenty-first last (AMAL43)
// Vascular / Noisferatu engines, and the Mutable Instruments RINGS and PLAITS, run in their own
// native voice storage: one running instrument per track / slot / patch, retriggered by its notes.
constexpr bool nativeEngine(int e){return (e>=6&&e<=10)||e==RingsEngine||e==PlaitsEngine||wholeEngine(e);}
struct InstrumentPatch {
  uint8_t engine = 0;
  uint32_t seed = 0; // zero keeps the engine's original default patch
};
struct MasterSettings {
  // saturation, overdrive, distortion, crush, redux, flanger, phaser,
  // compressor, delay, reverb, output. Reverb is last in the DSP chain.
  // (build 166) REVERB RETURN 35 (was 100) and DECAY 25 (about 3 s, was 5.6 s); DELAY FEEDBACK 40 (was 50) and MIX 45
  // (was 100): a send of a few percent is a touch of space, not a wash (owner).
  std::array<uint8_t, MasterModules> amount{{0,0,0,0,0,0,0,70,0,35,100}};
  std::array<std::array<uint8_t,3>,MasterModules> extra{{
    {{40,100,100}}, {{50,100,100}}, {{80,100,100}}, {{0,100,100}},
    {{0,100,100}}, {{35,50,50}}, {{35,30,50}}, {{13,43,44}},
    {{55,40,100}}, {{25,80,65}}, {{50,100,50}}
  }};
  std::array<uint8_t,4> reverbSpace{{10,100,20,75}}; // predelay, width, low frequency, high frequency
  std::array<uint8_t,4> busMix{{100,45,100,100}}; // compressor, delay, reverb, output
  std::array<uint8_t,2> sidechain{{0,0}}; // compressor SIDECHAIN (0 off, 1 on), SOURCE track (0 .. 11)
  std::array<uint8_t,2> comp{{0,0}}; // the compressor's ON / OFF (off at every start) and MAKEUP (parameters 7 and 8)
  std::array<MacroSettings,3> macros=defaultMacros();
  uint8_t &value(int module,int parameter) { if(macroIndex(module)>=0)return macros[macroIndex(module)].value[parameter];if(module==7&&parameter>=7)return comp[parameter-7];if(module==7&&parameter>=5)return sidechain[parameter-5];return module>=7&&parameter==(module==9?8:4) ? busMix[module-7] : module==9&&parameter>=4 ? reverbSpace[parameter-4] : parameter ? extra[module][parameter-1] : amount[module]; }
  uint8_t value(int module,int parameter) const { if(macroIndex(module)>=0)return macros[macroIndex(module)].value[parameter];if(module==7&&parameter>=7)return comp[parameter-7];if(module==7&&parameter>=5)return sidechain[parameter-5];return module>=7&&parameter==(module==9?8:4) ? busMix[module-7] : module==9&&parameter>=4 ? reverbSpace[parameter-4] : parameter ? extra[module][parameter-1] : amount[module]; }
};
enum class Page { Pattern, Session, Master, Track, Randomizer, Sessions, Column, Macro, Patterns, PatternSettings, Mixer, Dashboard, GlobalInserts, Device, Appliances, FxAppliance, FxSequencer, FxParameters, FxPreferences, FxSessions, FxSessionSettings, FxRandomizer,
  LifebloodField, LifebloodNode, LifebloodSnapshots, LifebloodSessions, LifebloodSettings,
  StudioTakes, StudioSessions, StudioSessionSettings, StudioSettings, StudioProfile, StudioMaster, StudioMix, StudioExport, Bluetooth, Wifi, WifiPassword,
  HarvestGrid, HarvestSettings, HarvestLibrary, HarvestSources,
  GranolaTrack, GranolaSettings, GranolaPicker, GranolaSnapshots, GranolaSessions, GranolaSessionSettings, GranolaLfo, GranolaMixer,
  DrumaticRow, DrumaticSettings, DrumaticSnapshots, DrumaticSessions, DrumaticSessionSettings, DrumaticLfo, DrumaticMixer,
  ArsonistBand, ArsonistTrack, ArsonistSettings, ArsonistSong, ArsonistSnapshots, ArsonistSessions, ArsonistSessionSettings, ArsonistMixer, ArsonistCredits, ArsonistLfo,
  ParliamentChamber, ParliamentSnapshots, ParliamentSessions, ParliamentSettings, ParliamentMixer,
  AtticChain, AtticMods, AtticSnapshots, AtticSessions, AtticSettings,
  FxSnapshots, AtticPerf,
  PlexusPanel, PlexusGame, PlexusFx, PlexusSnapshots, PlexusSessions, PlexusSettings,
  UniverseRack, UniverseSnapshots, UniverseSessions, UniverseSettings,
  VaultShelf, VaultPanel, VaultRecipes, VaultSnapshots, VaultSessions, VaultSettings,
  OrchestraHall, OrchestraStrip, OrchestraMixer, OrchestraSnapshots, OrchestraSessions, OrchestraSettings,
  FirefliesRing, FirefliesMixer, FirefliesSnapshots, FirefliesSessions, FirefliesSettings,
  SeancePiece, SeanceSnapshots, SeanceSessions, SeanceSettings };
struct Project {
  uint32_t seed = 0x414d414c;
  uint16_t bpm = 120, length = PatternRows;
  std::array<Track, Tracks> tracks{};
  std::array<InstrumentPatch, Instruments> patches = [] {
    std::array<InstrumentPatch, Instruments> a{};
    for(int i=0;i<Instruments;i++) a[i].engine=i;
    return a;
  }();
  // Legacy bank supplies initial values; edits detach one track/slot.
  std::array<std::array<InstrumentPatch,Instruments>,Tracks> trackPatches{};
  std::array<uint32_t,Tracks> localPatchMask{};
  uint8_t root = 0, scale = 1;
  MasterSettings master{};
  // Runtime clear notifications; intentionally excluded from the session format.
  std::array<uint64_t,Tracks> trackReset{};
};
enum class Action {
  Up,
  Down,
  Left,
  Right,
  Enter,
  Cancel,
  Home,
  Dashboard,
  RandomizeColumn,
  RandomizerOptions,
  Reserved,
  TrackSettings,
  ColumnSettings,
  PowerPrompt,
  PowerConfirm,
  ShiftDown,
  ShiftUp,
  Shift2Down,
  Shift2Up,
  PrevTrack,
  NextTrack,
  Play,
  Mixer,
  Session,
  Master,
  Patterns,
  Rows,
  Undo,
  Redo,
  Save,
  Load,
  SavePattern,
  LoadPattern,
  SaveSession,
  LoadSession,
  Clear,
  Copy,
  Paste,
  TempoUp,
  TempoDown,
  Back,
  // GRANOLA: B held (PERF on / off) and A held (the LFOs cleared); LockEngineLfos is unused.
  LockParams,
  LockFxLfos,
  LockEngineLfos,
  // DRUMATIC's PERFORMANCE: X, A, B, Y pressed and let go while PERF is on (drumatic_perf.hpp)
  PerfXDown, PerfXUp, PerfADown, PerfAUp, PerfBDown, PerfBUp, PerfYDown, PerfYUp,
  // PLEXUS: ENTER let go (its presses hold the panel's switches)
  EnterUp
};
// SWITCH QUANTIZE: while playing, a pattern change waits for the end of the current loop
// of the longest (or the shortest) sounding track; every track then restarts together.
enum PatternQuantize : uint8_t { QuantizeLongest, QuantizeShortest, PatternQuantizeModes };
const char *patternQuantizeName(int);
constexpr int SessionFields=4;   // SESSION settings: TEMPO, SCALE, ROOT NOTE, SWITCH QUANTIZE
constexpr int SessionDie=4;      // the die beside SCALE and ROOT NOTE (a place on the page, not a value)
struct MusicalSettings { uint16_t bpm=120; uint8_t root=0,scale=1; uint8_t quantize=QuantizeLongest; };
struct PatternOverrides { uint16_t bpm=0; uint8_t root=255,scale=255; };
// Randomizer settings per track/column: density 0..100 in the low 7 bits, and the
// distribution MODE in bit 7 (set: EUCLIDEAN, clear: RANDOM). Older sessions hold
// plain percentages, so they load as RANDOM.
using DensitySettings=std::array<std::array<uint8_t,Columns>,Tracks>;
constexpr uint8_t EuclideanMode=0x80;
constexpr int densityPercent(uint8_t v){return v&0x7f;}
constexpr bool euclideanMode(uint8_t v){return v&EuclideanMode;}

constexpr int TrackerPatterns=64;   // the TRACKER's snapshots: its PATTERNS
struct PatternSlot { std::shared_ptr<const Project> state; PatternOverrides overrides{}; DensitySettings density{}; };
struct UndoState { Project project; MusicalSettings sessionDefaults; PatternOverrides overrides; DensitySettings density; };
bool trackAudible(const Project &,int);
struct FxRack;
struct FxBank;
struct LifebloodSession;
struct StudioState;
struct HarvestState;
struct GranolaState;
struct DrumaticState;
struct ArsonistState;
struct OrchestraState;struct ParliamentState;
struct AtticState;
struct PlexusState;
struct UniverseState;
struct VaultState;
struct FirefliesState;struct SeanceState;
constexpr int HomeAppliances=16;   // the home screen's appliances, six to a page
// appliances.amalthea (build 158, written by the installer): the ids installed, one a line (tracker, fx-rack,
// lifeblood, recorder, harvester, granola, drumatic, arsonist, parliament, attic, plexus, universe, vault, orchestra, fireflies, seance); the mask of HomeAppliances' bits, all when none is named.
uint32_t parseAppliances(const std::string &text);
// Where a session goes when nobody has named a slot (SAVE BEFORE EXIT): back to its own, or, for a new one, to an empty slot:
// the one the cursor is on, else the first. Never over another session; -1: all are full.
inline constexpr const char*SessionsFull="ALL SESSIONS ARE FULL";
template<size_t N> int sessionSlotFor(int active,int cursor,const std::array<uint8_t,N>&state){
  if(active>=0&&active<int(N))return active;
  if(cursor>=0&&cursor<int(N)&&!state[size_t(cursor)])return cursor;
  for(size_t k=0;k<N;++k)if(!state[k])return int(k);
  return -1;
}
struct Editor {
  Project project{};
  DeviceSettings device{};
  BluetoothSettings bluetooth{};
  BluetoothView bluetoothView{};
  // SETTINGS, in tabs (F1 / F2): SCREEN (deviceItem 0 BRIGHTNESS, 1 SCREEN OFF, 2 POWER OFF), BLUETOOTH (its page),
  // USB (USB AUDIO) and WI-FI (its page: WI-FI, FIND UPDATE, the networks).
  int deviceItem=0;
  int deviceTab=0;
  int usbItem=0,driveRequest=0;   // the USB tab: 0 USB AUDIO IN, 1 USB DRIVE; asked of the main loop: 1 the SD card to the computer, 2 back
  void settingsTab(int tab);   // to that tab, on its first row
  void leaveSettings();        // BACK from any tab: home, or the DASHBOARD it was opened from
  bool inSettings()const{return page==Page::Device||page==Page::Bluetooth||page==Page::Wifi;}
  bool homeSettings=false;
  // RECIPE (Shift + Right on the INST column): the family X draws the track instrument's sounds from.
  // Empty: ANY. Kept for the engine it was chosen on; an instrument now on another engine draws from any.
  struct RecipeChoice { int engine=-1; std::string family; };
  std::array<std::array<RecipeChoice,Instruments>,Tracks> recipeChoice{};
  bool recipeMenu=false;int recipeItem=0;   // the overlay, and its cursor (0: ANY, then the families)
  std::string recipeFamily(int track,int slot) const;   // DEVICE SETTINGS opened from the home screen (Bank): leaving returns home
  int bluetoothItem=0,bluetoothSide=BluetoothMidi;   // BLUETOOTH tab: the row, and MIDI or AUDIO
  std::vector<int> bluetoothListed()const;           // the devices of the side shown (places in bluetoothView.devices)
  int bluetoothCount()const{return !bluetooth.enabled?1:BluetoothRows+int(bluetoothListed().size())+(bluetoothSide==BluetoothMidi?BluetoothToggles:0);}
  void bluetoothFound(std::vector<BluetoothView::Device>);   // a new list from the radio: the cursor stays on what it was on
  uint64_t bluetoothSearch=0;   // presses of SEARCH
  // A connect (or disconnect) the main loop carries out, once per serial.
  struct BluetoothCommand { uint64_t serial=0; std::string address; uint8_t type=1; bool connect=true; } bluetoothCommand;
  // WI-FI: the settings, the radio's view, the page's cursor (0: WI-FI on / off, then the networks),
  // the password keyboard, and the last join / forget for the main loop (the serial changes).
  WifiSettings wifi{};
  WifiView wifiView{};
  int wifiItem=0;
  struct WifiKeyboard { std::string network,typed; int page=0,row=0,column=0; } wifiKeyboard;
  uint64_t wifiJoins=0;
  // UPDATE: offered on the home screen when a newer build is online (the main loop checks and
  // installs; the editor holds the dialog). YES installs and restarts; NO waits for the next start.
  struct UpdateOffer {
    enum State { None, Offered, NeedsInstaller, Downloading, Restarting, Failed } state=None;
    int available=0;std::string date,failure;float progress=0;
    bool yes=true;          // the button chosen
    uint64_t accepted=0;    // YES pressed (the main loop starts the download when it changes)
    // FIND UPDATE (DEVICE SETTINGS): ENTER asks the main loop to look now; it reports on the row.
    enum Find { Idle, Looking, UpToDate, NoWifi, NotFound } find=Idle;
    uint64_t finds=0;
  } update;
  // The update dialog shows over the home screen and over DEVICE SETTINGS (after FIND UPDATE).
  bool updateDialog()const{return update.state!=UpdateOffer::None&&!splash&&!powerPrompt&&(page==Page::Appliances||page==Page::Device||page==Page::Wifi);}
  int externalBpm=0;     // an incoming MIDI clock's tempo while the tracker follows it, else 0
  int dashboardItem=0,globalInsertItem=0;
  int applianceItem=0;
  // The appliances the installer put on the home screen (build 158; bit k: appliance k, HomeAppliances' order). Read
  // from appliances.amalthea beside the session (one name a line); none named, or no file: all of them.
  uint32_t appliancesShown=(1u<<HomeAppliances)-1;
  std::vector<int> homeList()const;
  std::shared_ptr<FxRack> fxRack;
  std::shared_ptr<FxBank> fxBank;   // its SNAPSHOTS
  // TRACKER's LIFEBLOOD (Y): a plug-in over the twelve tracks, as GRANOLA's is over its six. Once Y
  // has been pressed the tracks play through the network until the tracker is left (PLAY on its
  // pages bypasses it); it is saved beside the tracker session (slot-NN.lifeblood), its snapshots
  // with it. BACK (or HOME) returns from its pages to the field, from the field to the pattern.
  std::shared_ptr<LifebloodSession> trackerLifeblood;
  bool trackerNetwork=false;
  void openTrackerLifeblood();
  // LIFEBLOOD hosted by another appliance (GRANOLA, the TRACKER): no sessions or USB of its own.
  bool lbPlugin()const{return parliamentMode||granolaMode||drumaticMode||vaultMode||firefliesMode||seanceMode||trackerNetwork;}
  bool lbPulses()const{return firefliesMode&&!parliamentMode;}   // FIREFLIES' own LIFEBLOOD: its inputs are the pulses
  bool lbParts()const{return seanceMode&&!parliamentMode;}   // SEANCE's: SOUNDS and its engines
  // SPEAKERS: the network shown gives its OUT back in a lane an input, each on that track's OUT (the TRACKER, DRUMATIC,
  // PARLIAMENT, ORCHESTRA, FIREFLIES; GRANOLA has six lanes of its own). lifebloodOuts: lbLanes and lbLaneNames from them.
  bool lbTrackLanes()const{return lifeblood&&(lifeblood==trackerLifeblood||lifeblood==drumaticLifeblood||lifeblood==parliamentLifeblood||lifeblood==orchestraLifeblood||lifeblood==firefliesLifeblood||lifeblood==seanceLifeblood);}
  void lifebloodOuts();bool lifebloodTrackLanes(bool anew);
  int fxVisibleChannels=6;
  int fxChannel=0,fxRow=0,fxStep=0,fxParameter=0,fxPage=0,fxPreference=0;
  bool fxLevelEdit=false,fxDefaultEdit=false;int fxRandomizerField=0;
  int fxSnapshotSlot=0,fxSessionSlot=0,fxActiveSession=-1,fxSessionField=0,fxSessionRequest=0;   // (the request: 1 load, 2 save, 3 a snapshot stored: the loaded session saved)
  std::array<uint8_t,64> fxSessionState{};
  bool inFx()const{return page==Page::FxAppliance||page==Page::FxSequencer||page==Page::FxParameters||page==Page::FxPreferences||page==Page::FxSnapshots||page==Page::FxSessions||page==Page::FxSessionSettings||page==Page::FxRandomizer;}
  void fxAction(Action);
  // LIFEBLOOD appliance (lifeblood_editor.cpp). lbVertex: selected vertex (0 IN, 1 OUT, 2+ nodes).
  std::shared_ptr<LifebloodSession> lifeblood;
  int lbVertex=0,lbParameter=0,lbPage=0,lbSnapshotSlot=0,lbSessionSlot=0,lbActiveSession=-1,lbSettingsField=0,lbSettingsTab=0;
  // Requests the main loop carries out: 1 load / 2 save the selected session; 3 persist after a snapshot store.
  int lbSessionRequest=0;
  std::array<uint8_t,64> lbSessionState{};
  bool lbBypass=false;           // Play: the input passes dry (runtime only)
  int lbInputs=-1;               // inputs: -1 none yet, 0 stereo, 1..12 tracks (the USB layout, GRANOLA, the TRACKER)
  uint16_t lbHeard=0;             // tracks heard recently (bit per track; from the audio)
  int lbClockBpm=0;              // the FM1's MIDI clock tempo while it is locked (the TRACKER's tempo in it), else 0
  uint32_t lbGeneration=0;       // runtime topology counter
  float lbClock=0;               // animation time, seconds
  // OUTBOX 8 in GRANOLA: the network's OUT split into six lanes, lane k going where track k is
  // mapped. lbLanes: an Outbox is connected (the field draws the lanes); lbLaneMask: the lanes
  // mapped somewhere (drawn lanes land on them); lbLaneNames: each lane's destination.
  bool lbLanes=false;uint8_t lbLaneMask=0x3f;std::array<std::string,12> lbLaneNames{};   // (a lane an input)
  // SPEAKERS (speakers.hpp): the outputs there are, each with its channel as the shown appliance's session sets them
  // (the main loop resolves it). The tab, in every appliance's SESSION SETTINGS: UP / DOWN an output (then ALIGN),
  // LEFT / RIGHT its channel. True when the action was the tab's; changed when a value changed (said too).
  SpeakerMap speakerMap;
  std::string usbName,usbDetail;   // SETTINGS > USB: what is on the port, and what it sends (the main loop's)
  SpeakerSettings trackerSpeakers;   // the TRACKER's (saved with its session)
  bool sessionSpeakers=false;int trackerSpeakersField=0;   // SESSION: F1 / F2 show SPEAKERS (its row)
  bool speakersAction(SpeakerSettings &,int &field,Action,bool &changed);
  bool inLifeblood()const{return page==Page::LifebloodField||page==Page::LifebloodNode||page==Page::LifebloodSnapshots||page==Page::LifebloodSessions||page==Page::LifebloodSettings;}
  // STUDIO appliance (studio_editor.cpp). The state survives leaving an appliance: Route A
  // records the other appliances into the loaded STUDIO session (docs/STUDIO.md).
  std::shared_ptr<StudioState> studio;
  bool inStudio()const{return page==Page::StudioTakes||page==Page::StudioSessions||page==Page::StudioSessionSettings||page==Page::StudioSettings||page==Page::StudioProfile||page==Page::StudioMaster||page==Page::StudioMix||page==Page::StudioExport;}
  // A take's workspace: PROFILE, MASTER, MIX and EXPORT (F1 / F2 move between them).
  bool inTakeWorkspace()const{return page==Page::StudioProfile||page==Page::StudioMaster||page==Page::StudioMix||page==Page::StudioExport;}
  void studioAction(Action);
  void openStudio();
  // Shift + A in TRACKER, FX RACK or LIFEBLOOD: arm / disarm the recorder (the main loop
  // carries out each request). The recorder's state, as the main loop last read it:
  int recordRequests=0;
  int recordState=0;            // 0 off, 1 armed, 2 recording, 3 tail (StudioRecordState)
  double recordSeconds=0;
  bool recordDropout=false,recordFailed=false;
  // TAKES audition (from the player): playing, position and length in seconds.
  bool studioPlaying=false;double studioPosition=0,studioLength=0;
  // The appliance a Shift + A records: 0 TRACKER, 1 FX RACK, 2 LIFEBLOOD, 3 USB DIRECT (in STUDIO); -1 none (home).
  // (The TRACKER's LIFEBLOOD pages are the tracker's.)
  int recordSource()const{return page==Page::Appliances||homeSettings||inHarvest()?-1:orchestraMode?12:parliamentMode?7:seanceMode?14:firefliesMode?13:vaultMode?11:universeMode?10:plexusMode?9:atticMode?8:arsonistMode?6:drumaticMode?5:granolaMode?4:inStudio()?3:inFx()?1:inLifeblood()&&!trackerNetwork?2:0;}   // (StudioSource)
  bool inAppliance()const{return inFx()||(inLifeblood()&&!trackerNetwork)||inStudio()||inHarvest()||granolaMode||drumaticMode||arsonistMode||parliamentMode||atticMode||plexusMode||universeMode||vaultMode||firefliesMode||seanceMode;}
  // The TRACKER is open: not the home screen, nor the SETTINGS opened from it. (In PARLIAMENT it is a seat's.)
  bool inTracker()const{return !inAppliance()&&!atHome();}
  bool atHome()const{return page==Page::Appliances||homeSettings;}   // no appliance is open
  // HARVESTER appliance (harvest_editor.cpp): the state survives leaving it, like STUDIO's; the
  // main loop owns the engine, the card and the player (docs/HARVESTER.md).
  std::shared_ptr<HarvestState> harvest;
  bool inHarvest()const{return page==Page::HarvestGrid||page==Page::HarvestSettings||page==Page::HarvestLibrary||page==Page::HarvestSources;}
  void harvestAction(Action);
  void openHarvest();
  // GRANOLA appliance (granola_editor.cpp): six granular tracks. Its pages, and LIFEBLOOD's while
  // Y has it over the tracks (granolaMode stays set). The state survives leaving it, like STUDIO's.
  std::shared_ptr<GranolaState> granola;
  std::shared_ptr<LifebloodSession> granolaLifeblood;   // the LIFEBLOOD network Y opens
  bool granolaMode=false;
  bool inGranola()const{return granolaMode;}
  void granolaAction(Action);
  void openGranola();
  // The Brick Pro's left stick on a CHOWN track page with SHIFT held (granola_editor.cpp): it plays CHOWN's pad (the
  // DJ filter steps aside while SHIFT is held). granolaSticks: the sticks as they are (left x, y, right x, y; -1 .. 1,
  // y up) for dt seconds (the left pushed past its dead zone moves the cursor, faster the further, and plays the pad);
  // granolaStickClick(0): SHIFT + the left click HOLDs it. Returns true when something moved.
  bool granolaPadHere()const;     // a CHOWN track page
  bool granolaSticksHere()const;  // ... and SHIFT held: the left stick plays its pad
  // The Brick Pro's right stick in GRANOLA (every SOURCE, CHOWN too), granola_editor.cpp:
  // turned like a knob (`turns` since the last call, clockwise positive, 1 = from the middle to an end) it moves the
  // selected track's targets; its click draws 3 to 10 anew, SHIFT + click lets them go. True when something changed.
  bool granolaStickHere()const;
  bool granolaStickTurn(float turns);
  void granolaStickClick();
  bool granolaSticks(const std::array<float,4>&stick,double dt);
  void granolaStickClick(int stick);
  // DRUMATIC appliance (drumatic_editor.cpp): eight drum ROWS, each a HOLOS rack. Its pages, and LIFEBLOOD's while
  // Y has it over the rows (drumaticMode stays set). The state survives leaving it.
  std::shared_ptr<DrumaticState> drumatic;
  std::shared_ptr<LifebloodSession> drumaticLifeblood;
  bool drumaticMode=false;
  bool inDrumatic()const{return drumaticMode;}
  void drumaticAction(Action);
  void openDrumatic();
  // ARSONIST appliance (arsonist_editor.cpp): a black metal band of six TRACKS playing a song of RIFFS. Not kept:
  // entered again, it starts blank.
  std::shared_ptr<ArsonistState> arsonist;
  bool arsonistMode=false;
  bool inArsonist()const{return arsonistMode;}
  void arsonistAction(Action);
  void openArsonist();
  // ATTIC appliance (attic_editor.cpp): a chain of processors and its modulators, after GRM's Atelier. Not kept:
  // entered again, it starts blank (a patch drawn, nothing playing).
  std::shared_ptr<AtticState> attic;
  std::shared_ptr<const std::vector<struct AtticSoundEntry>> atticSounds;   // PLAY's SAMPLE row: the library, read when its panel opens
  std::shared_ptr<const std::vector<struct AtticShelf>> atticShelves;       // PLAY's LOAD: the card's samples by folder (NONE first), read when it opens
  bool atticMode=false;
  bool inAttic()const{return atticMode;}
  void atticAction(Action);
  void openAttic();
  // The X gestures' draws (each hears its patch for a few seconds: up to a second on the Brick). Async (the app):
  // drawn on a worker thread and applied by atticPoll() on the main loop; otherwise (tests, tools) at once.
  bool atticAsyncDraws=false;
  std::shared_ptr<struct AtticDrawJob> atticDrawing;
  bool atticPoll();   // true: a draw landed (a step of the undo history, as the press that asked for it)
  bool atticLand();
  // The Brick Pro's right stick in ATTIC (a PARLIAMENT seat's too), attic_editor.cpp: turned like a knob (`turns`: how far
  // since the last call, clockwise positive, 1 = from the middle to an end), its targets move; its click draws them
  // anew, SHIFT + click lets them go. True when something changed.
  // atticStickBig: the stick is being turned (main.cpp holds it a moment after the last turn): its knob is drawn big.
  bool atticStickBig=false;
  bool atticStickHere()const;
  // ATTIC's PERFORMANCE (Brick Pro, attic_perf.hpp, attic_editor.cpp): the side button held turns it on (its page
  // opens) and off (the machine as it was when it began; the undo history starts again); tapped while on, its page and
  // back to where it was. Not a PARLIAMENT seat's.
  std::shared_ptr<struct AtticPerf> atticPerf;
  Page atticPerfBack=Page::AtticChain;
  bool atticPerfHere()const;
  bool atticPerfOn()const;
  void atticPerfHold();
  void atticPerfTap();
  void atticPerfEnd();
  bool atticStickTurn(float turns);
  void atticStickClick();
  // PLEXUS appliance (plexus_editor.cpp): a performance looper after the Glou-Glou Loupe. Not kept: entered again, it
  // starts blank (no loop, Game 1, stopped).
  std::shared_ptr<PlexusState> plexus;
  bool plexusMode=false;
  bool inPlexus()const{return plexusMode;}
  void plexusAction(Action);
  void openPlexus();
  bool plexusStickHere()const;
  void plexusStick(float x,float y);   // the Brick Pro's right stick, -1 .. 1 (y down)
  void plexusStickClick();
  bool plexusHold(double now);         // A held long enough: PLEXUS's AUTO on or off (the main loop, every turn)
  void plexusSetAuto(bool on);
  // UNIVERSE appliance (universe_editor.cpp): a modular drawn on the spot that plays itself. Not kept: entered again, it
  // starts with a new patch, stopped.
  std::shared_ptr<UniverseState> universe;
  bool universeMode=false;
  bool inUniverse()const{return universeMode;}
  void universeAction(Action);
  void openUniverse();
  bool universeStickHere()const;       // the Brick Pro's right stick, as ATTIC's: its targets, its click
  bool universeStickTurn(float turns);
  void universeStickClick();
  bool universeStickBig=false;
  bool universeKeysLit()const;         // F1 / F2 are its undo and redo
  // VAULT appliance (vault_editor.cpp): classic synthesizers recreated, one a session, played over MIDI (docs/VAULT.md).
  // Not kept: entered again, it is a blank session at the shelf.
  std::shared_ptr<VaultState> vault;
  std::shared_ptr<LifebloodSession> vaultLifeblood;   // LIFEBLOOD over it (Y), standalone only: in a seat it is PARLIAMENT's
  void vaultNetwork();                                // it, made if need be, and in hand as `lifeblood`
  std::shared_ptr<const VaultState> vaultStore()const; // what a SNAPSHOT holds: the machine, and LIFEBLOOD with its BYPASS
  void vaultRecallSnapshot(const VaultState &);
  bool vaultMode=false;
  bool inVault()const{return vaultMode;}
  void vaultAction(Action);
  void openVault();
  bool vaultStickHere()const;          // the Brick Pro's right stick, as ATTIC's: its targets, its click
  bool vaultStickTurn(float turns);
  void vaultStickClick();
  bool vaultStickBig=false;
  std::string vaultUsb,vaultMidiPath;  // the MIDI device on the USB port; the file MIDI setups start from (the main loop's)
  void vaultHeard();                   // the main loop: what MIDI LEARN heard, the program asked for, the knobs moved by CC
  // FIREFLIES appliance (fireflies_editor.cpp): pulses that hear each other, playing trains of particles (docs/FIREFLIES.md).
  // Not kept: entered again, it starts with a new system, stopped.
  std::shared_ptr<FirefliesState> fireflies;
  std::shared_ptr<LifebloodSession> firefliesLifeblood;   // as VAULT's
  void firefliesNetwork();void firefliesInputs(int gone=-1);
  std::shared_ptr<const FirefliesState> firefliesStore()const;
  void firefliesRecallSnapshot(const FirefliesState &);
  bool firefliesMode=false;
  bool inFireflies()const{return firefliesMode;}
  void firefliesAction(Action);
  void openFireflies();
  bool firefliesSticksHere()const;     // the Brick Pro's sticks play it (with SHIFT the left one is the DJ filter)
  bool firefliesSticks(const std::array<float,4>&stick,double dt);   // as granolaSticks: true when something moved
  void firefliesStickClick(int stick); // 0 left: scatter; 1 right: new colours
  // SEANCE appliance (seance_editor.cpp): electroacoustic pieces that play themselves (docs/SEANCE.md). Not kept: entered again,
  // it has a new piece, stopped.
  std::shared_ptr<SeanceState> seance;
  bool seanceMode=false;
  bool inSeance()const{return seanceMode;}
  bool seanceDrawsHere()const;   // FUNC + A held draws a piece
  void seanceAction(Action);
  void openSeance();
  std::shared_ptr<LifebloodSession> seanceLifeblood;   // as FIREFLIES'
  void seanceNetwork();void seanceInputs();std::string seanceInputName(int input)const;
  // PARLIAMENT appliance (parliament_editor.cpp): eight SEATS, each a track of the TRACKER, DRUMATIC, GRANOLA or
  // ARSONIST, worked with that appliance's own pages. While a seat is open its appliance's mode is set too (the
  // TRACKER's is the editor's own pages) and the hosted states below are the appliances'; PARLIAMENT's controls
  // (parliamentAction) come first and pass on what is the appliance's. Not kept: entered again, it starts blank.
  std::shared_ptr<ParliamentState> parliament;
  std::shared_ptr<LifebloodSession> parliamentLifeblood;
  bool parliamentMode=false;
  bool inParliament()const{return parliamentMode;}
  int parliamentFocusKind()const;            // the open seat's appliance (ParliamentKind; 0: PARLIAMENT's own pages)
  int hostSeat()const{return parliamentMode&&parliamentFocusKind()&&!inLifeblood()?parliamentSeat():-1;}   // the seat open (its appliance's pages show that track alone), or -1
  int parliamentSeat()const;
  bool parliamentTracker()const{return parliamentMode&&parliamentFocusKind()==1&&!inLifeblood();}
  bool parliamentAction(Action);             // true: PARLIAMENT's; false: the open seat's appliance (or LIFEBLOOD) takes it
  void openParliament();
  void parliamentFocus(int seat);            // open a seat's pages (-1: the chamber)
  void parliamentAfterAction();              // after every action in PARLIAMENT (parliament_editor.cpp)
  int parliamentSeenFocus=-2;
  // ORCHESTRA appliance (orchestra_editor.cpp): seats of recorded loops. The appliances it opens over a seat are
  // hosted by a hidden PARLIAMENT, so parliamentMode is set as well: what asks for either asks inOrchestra() first.
  std::shared_ptr<OrchestraState> orchestra;
  std::shared_ptr<LifebloodSession> orchestraLifeblood;
  bool orchestraMode=false;
  bool inOrchestra()const{return orchestraMode;}
  bool orchestraOwnPage()const{return orchestraMode&&page>=Page::OrchestraHall&&page<=Page::OrchestraSettings;}
  void openOrchestra();
  bool orchestraAction(Action);              // true: ORCHESTRA's; false: the open appliance (or LIFEBLOOD) takes it
  bool orchestraOpen(int seat,int kind,uint32_t seed);   // an appliance (ParliamentKind) opened over a seat
  void orchestraLeave();                     // back to the hall
  void orchestraAfterAction();
  bool parliamentActing=false;
  void lifebloodAction(Action);
  // Advance animation and angiogenesis; true when the network changed.
  bool lifebloodTick(float seconds);
  void openLifeblood();
  enum class ExitStage { None, Confirm, Save, Saving };
  ExitStage exitStage=ExitStage::None;
  bool exitChoice=false,exitSaveRequested=false,splash=false;
  // Battery charge from the power supply (-1: unknown, not drawn). Runtime only.
  int battery=-1; bool charging=false;
  uint32_t eventRandomSeed=0;
  // Runtime entropy mixed into generated material (0 in tests: fully seeded).
  // Never stored in sessions; the project seed alone still drives undo/redo.
  uint32_t entropy=0;
  uint32_t freshSeed();
  void requestAudition();
  // The note an OFFSET (MOD column) acts on: the row's own, else the nearest earlier note.
  int modifierBaseNote() const;
  // Hold X while editing an FX row: a random effect for that row only.
  void randomizePendingEffect();
  // Hold X while editing an FX row: randomize the chosen effect's parameters only.
  void randomizePendingParameters();
  // The focused row of a settings page without its own slider: its name and its value
  // as the page shows it. False elsewhere.
  bool focusedSetting(std::string &name,std::string &value) const;
  bool pendingInsertSet=false;
  InsertSettings pendingInsert{};
  void randomizeBlankPatches();
  // FUNC + hold X on the INSTRUMENT column: every row holding an instrument gets its own
  // variation of that instrument's non-pitch parameters (editing: the edited row only).
  void varyInstrumentRows();
  void varyPendingInstrument();
  bool eventRandomized=false;
  void leaveAppliance();
  void randomizeEventParameter(bool wholeColumn);
  int track = 0, row = 0, column = 0, visibleRows = 16, fxPart = 0, eventTab=0;
  bool editing = false, mixer = false, playing = false, dirty = false;
  // ERASE mode (Shift+Enter on the spreadsheet): navigate freely; Enter clears the
  // selected cell. Shift+Enter or Cancel leaves it, as does leaving the page.
  bool erasing = false;
  void eraseCell();
  // Shift+F1 / F2 on the spreadsheet: rotate the whole track sequence one step
  // backward / forward. Every column wraps within its own active length.
  void rotateColumn(int direction);
  // FUNC+F1 / F2 on the spreadsheet: select rows up / down from the cursor in the
  // current column. Edits (and ERASE) then apply to every selected row: only the
  // fields that the edit changed are written to the other rows.
  int selectAnchor = -1;
  bool hasSelection() const {return selectAnchor>=0;}
  int selectionFirst() const {return hasSelection()?std::min(selectAnchor,row):row;}
  int selectionLast() const {return hasSelection()?std::max(selectAnchor,row):row;}
  bool rowSelected(int r) const {return hasSelection()&&r>=selectionFirst()&&r<=selectionLast();}
  Step editOrigin{};
  void applyToSelection();
  // The power menu (a long press of POWER): CANCEL, SHUT DOWN, REBOOT (powerChoice 0 .. 2); a short press does the one chosen.
  bool powerPrompt = false, poweringOff = false, rebooting = false;int powerChoice = 0;
  bool shift = false, shift2 = false, trackBanner = false;
  Page page = Page::Pattern;
  // Randomizer settings follow the active pattern, independently per track/column.
  DensitySettings density = [] {
    std::array<std::array<uint8_t,Columns>,Tracks> d{};
    for(auto &row:d)row.fill(45);
    return d;
  }();
  MusicalSettings sessionDefaults{};
  PatternOverrides patternOverrides{};
  std::array<PatternSlot,TrackerPatterns> patterns{};
  int patternSlot=0,activePattern=-1,mixerPage=0,mixerTrack=0,mixerField=0;
  void applyMusicalSettings();
  bool savePattern(int);
  bool loadPattern(int);
  // The project loading this slot makes (musical settings applied, every track restarted).
  Project patternProject(int slot) const;
  // While playing: queue the slot; the audio swaps it in at the quantized bar, then the
  // editor adopts it (adoptQueuedPattern). Stopped: loads at once. False for an empty slot.
  bool queuePattern(int slot);
  void adoptQueuedPattern();
  void cancelQueuedPattern(){queuedPattern=-1;queuedProject.reset();queueSubmitted=false;}
  int queuedPattern=-1;
  std::shared_ptr<const Project> queuedProject;
  bool queueSubmitted=false;
  // Pattern generations order the audio's swaps against the editor's messages (runtime only).
  uint32_t patternGeneration=0,queuedGeneration=0,generationCounter=0;
  // SESSION settings: the die rolls the session scale and root note together.
  void rollScaleAndRoot();
  bool sessionEdit=false;   // SESSION settings: LEFT / RIGHT change the selected value
  int sessionDieFrom=1;     // the row LEFT returns to from the die
  int sessionSlot=0, activeSession=-1, insertField=0, insertModule=0;
  bool sessionNew=false;   // SESSIONS: the cursor is on + (ENTER: a blank slate, as after a restart)
  std::array<uint8_t,64> sessionState{}; // 0 empty,1 saved,2 damaged
  int columnField=0,macroModule=0,macroField=0;
  int randomizerField=1; // 0 MODE, 1 DENSITY (opens on DENSITY)
  int trackField = 0, sessionField = 0, masterModule = 0, masterParameter = 0;
  std::string notice;
  // A plain message: never carries a stale large value from a setting popup.
  void say(std::string text){notice=std::move(text);noticeDetail.clear();}
  uint64_t noticeSerial = 0;
  int noticeMs = 1200; // display time for the next notice; reset after use
  std::string noticeDetail; uint64_t noticeDetailSerial = 0; // large value line, shown only with its own notice
  bool effectBanner = false, volumeBanner = false;
  int volume = 60;
  uint64_t effectAnnouncement = 0;
  uint64_t revision = 0;
  uint64_t auditionSerial = 0; // UI event only; never stored in a session
  bool auditionRoot = false;   // the next audition plays the track instrument on the root note, octave 4
  Step pending{};
  std::string status = "READY - START TO EDIT";
  std::vector<UndoState> undoStack, redoStack;
  std::array<Step, MaxRows> clipboard{};
  bool copied = false;
  Project previewProject() const;
  Step previewStep() const;
  // Event tabs. NOTE: VALUE, LENGTH, CONDITION, then its locks (PAN, VOLUME, sends).
  // FX: DRY/WET MIX, LENGTH, RANDOM. INST / MOD: VALUE.
  // Every tab holds its value field(s) and then the parameter's own CONDITION: FX DRY/WET MIX
  // holds EFFECT and DRY/WET, MOD holds TYPE and SEMITONES, every other tab one VALUE. LEFT /
  // RIGHT select a field, UP / DOWN change it, START commits the step, A cancels it.
  bool fxColumn() const {return column==2||column==3;}
  // The MOD cell being edited (MOD 1 or MOD 2).
  Modifier &pmod() {return cellModifier(pending,column);}
  const Modifier &pmod() const {return cellModifier(pending,column);}
  // MOD: the type's tabs, then CONDITION on a tab of its own (always the last).
  // OFFSET: TYPE / SEMITONES / REPEATS. TRANSPOSE, EMPTY: TYPE / SEMITONES. RANDOM: then TARGETS.
  // SHUFFLE: TYPE / RECIPE, then its depths in three tabs (RHYTHM, TONE, SENDS).
  // CHORD: TYPE, FORM, DEGREE. ARP: TYPE / MODE / REPEATS, then its two tabs.
  int modContentTabs() const {auto t=pmod().type;return t==ModifierType::Random?2:t==ModifierType::Shuffle?1+ShuffleTabs:t==ModifierType::Arp?1+ArpTabs:1;}
  bool modConditionTab() const {return modColumn(column)&&eventTab==modContentTabs();}
  // INST and FX: each parameter's tab is followed by its CONDITION's tab, so the two tabs
  // shown together are a parameter and its condition. NOTE keeps each tab's CONDITION beside
  // its value (it has too many parameters for tabs of their own).
  bool splitConditions() const {return column==1||fxColumn();}
  int paramTabs() const {return column==0?2+NoteParameters:fxColumn()?4:1;}   // (FX: EFFECT, LENGTH, RANDOM, LFO)
  int paramTab() const {return splitConditions()?eventTab/2:eventTab;}   // the parameter the tab belongs to
  int eventTabCount() const {return modColumn(column)?modContentTabs()+1:splitConditions()?2*paramTabs():paramTabs();}
  int fieldCount() const {
    if(modColumn(column)){
      if(modConditionTab())return 1;
      if(targetsTab())return ModifierTargets;
      if(shuffleTab()>=0)return int(shuffleTabDepths(shuffleTab()).size());
      if(arpTab()>=0)return int(arpTabSettings(arpTab()).size());
      auto t=pmod().type;return t==ModifierType::Chord||repeatingModifier(t)?3:2;
    }
    if(column==0)return 2;   // (the value, then its CONDITION)
    return eventTab%2?1:fxColumn()&&eventTab==0?3:lfoTab()?5:randomTab()?2:1;   // (RANDOM: YES / NO, then EVERY)   // (FX: EFFECT, DRY/WET, LENGTH; LFO: SHAPE, RATE, DEPTH, TARGETS, the die)
  }
  int arpTab() const {return modColumn(column)&&pmod().type==ModifierType::Arp&&eventTab>=1&&eventTab<=ArpTabs?eventTab-1:-1;}
  // The ARP setting the selected field holds (-1: none).
  int arpSetting() const {if(arpTab()<0)return -1;auto d=arpTabSettings(arpTab());return eventField<int(d.size())?d[eventField]:-1;}
  bool targetsTab() const {return modColumn(column)&&eventTab==1&&pmod().type==ModifierType::Random;}
  int shuffleTab() const {return modColumn(column)&&pmod().type==ModifierType::Shuffle&&eventTab>=1&&eventTab<=ShuffleTabs?eventTab-1:-1;}
  // The depth the selected SHUFFLE field holds (-1: none).
  int shuffleDepth() const {if(shuffleTab()<0)return -1;auto d=shuffleTabDepths(shuffleTab());return eventField<int(d.size())?d[eventField]:-1;}
  // The REPEATS field of an OFFSET or ARP cell's first tab.
  bool repeatsField() const {return modColumn(column)&&eventTab==0&&eventField==2&&repeatingModifier(pmod().type);}
  bool targetGreyed(int field) const {return targetsTab()&&field>0&&field<ModifierTargets&&pmod().targets[0]==TargetAny;}
  // A field LEFT / RIGHT skip: the greyed targets, and a RANDOM cell's SEMITONES.
  bool fieldGreyed(int field) const {return targetGreyed(field)||(modColumn(column)&&eventTab==0&&field==1&&pmod().type==ModifierType::Random);}
  bool randomTab() const {return fxColumn()&&eventTab==4;}
  bool lfoTab() const {return fxColumn()&&eventTab==6;}
  enum LfoField { LfoShapeField, LfoRateField, LfoDepthField, LfoTargetsField, LfoDieField };
  // NOTE's LENGTH tab; FX's LENGTH tab, and LENGTH beside EFFECT and DRY/WET on its first tab.
  bool lengthTab() const {return (column==0&&eventTab==1)||(fxColumn()&&(eventTab==2||(eventTab==0&&eventField==2)));}
  // A CONDITION is a tab of its own: after each INST and FX parameter, last for a MOD cell.
  // On NOTE every tab ends with its parameter's CONDITION.
  bool hasConditionField() const {return modColumn(column)?modConditionTab():column==0?true:eventTab%2==1;}
  bool conditionField() const {return hasConditionField()&&eventField==fieldCount()-1;}
  int lockTab() const {return column==0&&eventTab>=2?eventTab-2:-1;}
  int eventField=0;          // the selected field: value field(s), then CONDITION
  uint64_t lfoRolls=0;       // FX LFO: the die's rolls (the screen shakes it)
  void closeEdit();
  void action(Action);
  // UNDO / REDO (build 166; undo.cpp): SHIFT held, then FUNC held, then F1 undoes and F2 redoes, in every appliance and
  // every view (their LEDs light while both are held). The last twenty changes, whatever made them; PLAY pressed is never
  // a step (a snapshot recalled, which starts and stops tracks itself, is undone whole). The history is the appliance's: entering one, or a session loaded or new, starts it again.
  std::shared_ptr<struct UndoHistory> undoLog;
  uint64_t projectEdits=0;   // the TRACKER's project changed (checkpoints, a pattern, PARLIAMENT's writes): its undo stamp
  bool undoQuiet=false;      // what the action changed is not a step (an appliance opened for the first time in ORCHESTRA)
  bool undoForce=false;      // the action is a step even if nothing changed yet (PARLIAMENT's snapshot cued for the bar)
  int undoDepth=0;
  bool undoKeysLit()const;   // FUNC held where FUNC + F1 / F2 undo and redo (with SHIFT too, everywhere): F1 / F2 light
  bool undoStep(bool redo);  // false: nothing to undo / redo (nothing said)
  void forgetUndo();
  void actionInner(Action);
  // `change` run as `a` did it: what it moves is a step of the undo history (an action; a draw landing after its own).
  void recorded(Action a,const std::function<void()>&change);
  // Back (L2) returns to the previous page. History stays inside the current
  // appliance: entering or leaving one clears it, so Back never exits an appliance.
  struct Location { Page page; bool mixer; bool operator==(const Location&o)const{return page==o.page&&mixer==o.mixer;} };
  std::vector<Location> history;
  void dispatch(Action);
  void back();
  void checkpoint();
  void randomizeColumn();
  void soundThatSpeaks(int track);
  void undo(bool redo = false);
};
int columnLength(const Track &,int column);
int columnClock(const Track &,int column);
int columnDirection(const Track &,int column);
int trackDisplayLength(const Track &);
const char *columnName(int);
int insertParameterStep(FxType,int field,int module,const InsertSettings &);
int insertParameterCount(FxType,int module,const InsertSettings &);
const char *insertParameterName(FxType,int field,int module,const InsertSettings &);
uint8_t &insertParameter(Effect &,InsertSettings &,int field,int module);
bool steppedInsertParameter(FxType,int field,int module,const InsertSettings &);
// FX LFO (fx_lfo.cpp). A target: a parameter (module, field), or the step's DRY/WET (module -1), which
// only fills in for an effect with fewer than three parameters an LFO may move.
struct FxLfoTarget { int8_t module = 0; uint8_t field = 0; };
constexpr int MaxLfoTargets = 128;
int insertModules(FxType);
bool fxLfoMovable(FxType,int field,int module,const InsertSettings &);
int fxLfoEligible(FxType,const InsertSettings &,std::array<FxLfoTarget,MaxLfoTargets> *all=nullptr);
int fxLfoTargets(FxType,const InsertSettings &,const FxLfo &,std::array<FxLfoTarget,MaxLfoTargets> &);   // no allocation
float fxLfoHz(int rate);
float fxLfoValue(uint8_t shape,float phase,float held);   // -1 .. 1
void drawFxLfo(FxLfo &,uint32_t &seed,int eligible);      // the die: a shape (never OFF), rate, depth, targets
std::string fxLfoTargetName(FxType,const InsertSettings &,FxLfoTarget);
const char *fxLfoShapeName(int);
std::string insertParameterDescription(FxType,int field,int module,const InsertSettings &,int value);
uint32_t randomNext(uint32_t &);
uint64_t pressMoment();              // the clock at a press, for the draws that never retrace the same path
uint32_t chanceSeed();               // any number, for what sounds by chance (a noise, a wandering modulator)
void pressMomentsFrom(uint64_t);     // tests: the moments follow from this number, and a run can be repeated (0: the clock)
constexpr int TrackPatchBytes=Tracks*(2+BankSlots*5);
const InstrumentPatch &trackPatch(const Project &,int track,int slot);
InstrumentPatch &editTrackPatch(Project &,int track,int slot);
Project blankProject();
Project demoProject();
// Capture modifier/page intent at press; a save hold never also loads on release.
struct SessionButton {
  bool down=false, fired=false;
  uint64_t pressedAt=0;
  Action tap=Action::Session, hold=Action::Save;
  void press(uint64_t now) { if(!down) {down=true;fired=false;pressedAt=now;} }
  void press(uint64_t now,const Editor &e) {
    if(down)return;
    bool pattern=e.page==Page::Patterns||e.page==Page::PatternSettings||e.page==Page::FxSnapshots||e.page==Page::LifebloodSnapshots||e.page==Page::GranolaSnapshots||e.page==Page::DrumaticSnapshots||e.page==Page::ArsonistSnapshots||e.page==Page::ParliamentSnapshots||e.page==Page::AtticSnapshots||e.page==Page::PlexusSnapshots||e.page==Page::UniverseSnapshots||e.page==Page::VaultSnapshots||e.page==Page::OrchestraSnapshots||e.page==Page::FirefliesSnapshots||e.page==Page::SeanceSnapshots;
    bool session=e.page==Page::Sessions||e.page==Page::Session||e.page==Page::FxSessions||e.page==Page::FxSessionSettings||e.page==Page::LifebloodSessions||e.page==Page::StudioSessions||e.page==Page::GranolaSessions||e.page==Page::DrumaticSessions||e.page==Page::ArsonistSessions||e.page==Page::ParliamentSessions||e.page==Page::AtticSessions||e.page==Page::PlexusSessions||e.page==Page::UniverseSessions||e.page==Page::VaultSessions||e.page==Page::OrchestraSessions||e.page==Page::FirefliesSessions||e.page==Page::SeanceSessions;
    tap=e.shift2?Action::Mixer:e.shift?Action::Session:pattern?Action::LoadPattern:session?Action::LoadSession:Action::Patterns;
    hold=e.shift2||e.shift?Action::Reserved:pattern?Action::SavePattern:session?Action::SaveSession:Action::Reserved;
    press(now);
  }
  Action tick(uint64_t now) { if(down && !fired && now-pressedAt>=800) {fired=true;return hold;} return Action::Reserved; }
  Action release(uint64_t now) { if(!down)return Action::Reserved; auto a=tick(now); down=false; return a!=Action::Reserved?a:!fired?tap:Action::Reserved; }
};
// Tap opens options; holding executes exactly once, without an options tap on release.
struct RandomizerButton {
  bool down=false, fired=false;
  uint64_t pressedAt=0;
  void press(uint64_t now) {if(!down){down=true;fired=false;pressedAt=now;}}
  Action tick(uint64_t now) {
    if(down && !fired && now-pressedAt>=800){fired=true;return Action::RandomizeColumn;}
    return Action::Reserved;
  }
  Action release(uint64_t now) {
    if(!down)return Action::Reserved;
    auto a=tick(now);down=false;
    return a==Action::RandomizeColumn?a:!fired?Action::RandomizerOptions:Action::Reserved;
  }
};
// GRANOLA's A and B: a tap on release or, held 800 ms, the held action (fires while held).
struct PerfButton {
  bool down=false, fired=false, onlyHeld=false;int code=-1;   // onlyHeld: a tap of it is nothing
  Action tap=Action::Reserved;uint64_t pressedAt=0;
  static Action lockOf(Action a){return a==Action::TrackSettings?Action::LockParams:a==Action::ColumnSettings?Action::LockFxLfos:a==Action::Master?Action::LockEngineLfos:Action::Reserved;}
  void press(uint64_t now,Action a,int key,bool held=false) {if(!down){down=true;fired=false;onlyHeld=held;pressedAt=now;tap=a;code=key;}}
  Action tick(uint64_t now) {
    if(down && !fired && now-pressedAt>=800){fired=true;return lockOf(tap);}
    return Action::Reserved;
  }
  Action release(uint64_t now,int key) {
    if(!down||key!=code)return Action::Reserved;
    auto a=tick(now);down=false;
    return a!=Action::Reserved?a:!fired&&!onlyHeld?tap:Action::Reserved;
  }
};
// A long press opens the prompt. Its release never confirms it.
// Confirmation requires a separate short press/release.
// Idle time since the last button (any press, release or D-pad move). A press that wakes the dark
// screen only wakes it: it does nothing else.
// On outside power (a charger, a computer) neither comes: the counts only run on the battery, and
// plugging in or out starts them again (plugging in also lights a dark screen).
struct IdleWatch {
  uint64_t last=0, played=0; bool dark=false, powered=false;   // (played: MIDI last came in, VAULT's: it keeps the Brick on, not the screen)
  bool touch(uint64_t now){last=now;if(!dark)return false;dark=false;return true;}   // true: it woke the screen
  bool plugged(uint64_t now,bool on){if(on==powered)return false;powered=on;last=now;if(!on||!dark)return false;dark=false;return true;}   // true: it woke the screen
  bool screenDue(uint64_t now,const DeviceSettings&d)const{return !powered&&!dark&&now-last>=uint64_t(d.screenMinutes)*60000u;}
  bool powerDue(uint64_t now,const DeviceSettings&d)const{return !powered&&now-std::max(last,played)>=uint64_t(d.powerMinutes)*60000u;}
};
struct PowerButton {
  bool down=false, fired=false;
  uint64_t pressedAt=0;
  void press(uint64_t now) {if(!down){down=true;fired=false;pressedAt=now;}}
  Action tick(uint64_t now) {
    if(down && !fired && now-pressedAt>=800){fired=true;return Action::PowerPrompt;}
    return Action::Reserved;
  }
  Action release(uint64_t now) {
    if(!down)return Action::Reserved;
    auto action=tick(now);down=false;
    return action==Action::PowerPrompt?action:!fired?Action::PowerConfirm:Action::Reserved;
  }
};
std::vector<uint8_t> encodeProject(const Project &);
bool decodeProject(Project &,const std::vector<uint8_t> &,std::string &);
bool saveProject(const Project &, const std::string &, std::string &);
bool loadProject(Project &, const std::string &, std::string &);
std::string noteName(int);
std::string fxText(Effect);
const char *fxName(FxType);
std::string conditionText(Condition);
std::string modifierText(Modifier);
constexpr int CycleConditions=36;
Condition cycleCondition(int index);
int cycleConditionIndex(Condition);
bool conditionMatches(Condition, uint64_t cycle);
// A MOD cell plays on this cycle of its column: its condition is met; with REPEATS r of 2 or more
// (OFFSET, ARP), r cycles in a row from its occurrence, then n full cycles of rest (o:n).
bool modifierMet(const Step &,int column,uint64_t cycle);
Condition &eventCondition(Step &,int column);
Condition eventCondition(const Step &,int column);
// The condition of one parameter (step editor tab) of a cell.
Condition &parameterCondition(Step &,int column,int tab);
Condition parameterCondition(const Step &,int column,int tab);
// The effect an FX cell plays on its column's cycle: nothing if the cell's condition is not met,
// and LENGTH / RANDOM at their defaults where their own conditions are not met.
Effect playedEffect(const Step &,int slot,uint64_t cycle);
int triggeredNote(const Step &, uint64_t cycle, int transpose = 0);
// A RANDOM MOD cell applied to the note it plays with: draws its targets into `note`
// (already transposed and offset), `step.length` and `step.locks`.
void applyRandomModifier(const Modifier &, Step &step, int &note, const Project &, uint32_t &seed);
// The source position a SHUFFLE recipe plays for the k-th NOTE step since it started (window:
// REPEAT / REVERSE's; chop: CHOP's beat order).
int shuffleSource(int recipe,int k,int window,const std::array<uint8_t,4> &chop);
// A SHUFFLE cell's per-step variations, drawn into a step about to play (its `note` already
// transposed and offset). k: the NOTE step since the shuffle started. Returns false for a GAP
// (the step is silent). `hits` (1 .. 4) and `flam` say how the step strikes, `tone` the
// variation of its instrument to play (-1: as it is).
struct ShuffleHit { bool play=true; int hits=1; bool flam=false; int tone=-1; };
ShuffleHit applyShuffleVariation(const Modifier &, int recipe, int k, Step &step, int &note, const Track &, const Project &, uint32_t &seed);
const char *instrumentName(int);
const char *patchFamily(const InstrumentPatch &);
// Every recipe family an engine's seeds cook (found once by sampling seeds, then cached), by name.
const std::vector<std::string> &engineFamilies(int engine);
const char *masterName(int);
int masterParameterCount(int module);
// The rows MASTER EFFECTS shows: the parameters in their order, but for the COMPRESSOR's (ON / OFF, PROFILE, its knobs).
// Editor::masterParameter is a row.
constexpr int MasterCompProfile = 9;   // PROFILE: worked out from the knobs, no value of its own
int masterRows(int module);
int masterRowParameter(int module,int row);
std::string masterRowText(const MasterSettings &,int module,int row);
void masterRowStep(MasterSettings &,int module,int row,int d,bool coarse);
const char *masterParameterName(int module,int parameter);
// A master parameter's value as shown: a percentage, or ON/OFF, TRACK n.
std::string masterValueText(int module,int parameter,int value);
constexpr int Scales = 38;   // (new scales are appended: sessions store the number)
// The tempo's range (TRACKER, DRUMATIC), and a blank session's: anywhere in it (with a random root and scale; GRANOLA,
// which has no tempo of its own, a random key).
constexpr int TempoMin = 10, TempoMax = 300, BlankTempoMin = 10, BlankTempoMax = 300;
int blankTempo(uint32_t &seed);
const char *scaleName(int);
int scaleNote(int note, const Project &);
uint16_t scaleMask(int scale);
int effectiveInstrument(const Track &, const Step &);
double clockRate(int);
const char *clockName(int);
struct TrackMix { float level, pan, delay, reverb;std::array<float,3> macro{}; };
TrackMix resolveTrackMix(const Track &, const Step &);
int noteParameterDefault(const Track &,int);
const char *noteParameterName(int);
std::array<MacroSettings,3> effectiveMacros(const Project &,int track);
const std::vector<FxType>& selectableEffects();
} // namespace amalthea
