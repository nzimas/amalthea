#pragma once
// PLEXUS (docs/PLEXUS.md): a performance looper after the Glou-Glou Loupe (V1.1.5): its functions, its two heads, its
// ReadFX with the hundred LFOs, its Games. The editor, the screens and the main loop share PlexusState; the audio has its
// own copy of what it plays by (PlexusSetup) and takes the switches as presses (plexus_engine.hpp).
#include "speakers.hpp"
#include "snapshot_bank.hpp"
#include <array>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <utility>
#include <vector>
namespace amalthea {

constexpr int PlexusRate = 44100;
constexpr int PlexusMaxSeconds = 300;                                  // the longest loop (the pedal's: 43)
constexpr int PlexusMaxFrames = PlexusMaxSeconds * PlexusRate;
constexpr int PlexusSwitches = 9;
constexpr int PlexusFactoryGames = 50, PlexusGames = 99;               // 1 .. 50 as they come, 51 .. 99 the player's
constexpr int PlexusSnapshots = 64, PlexusSessionSlots = 64;
constexpr int PlexusRackTracks = 2;                                    // the PLEXUSes a PARLIAMENT hosts
constexpr int PlexusPicture = 192;                                     // the loop's picture, columns

// The nine switches as the pedal numbers them: FSW1 .. 5, then TSW1 .. 4. The names are the ones printed on it.
enum PlexusSwitchId : int { PsMultiply, PsInsert, PsReplace, PsOverdub, PsRecord, PsReadFx, PsUndo, PsReset, PsMutrig };
const char *plexusSwitchPrint(int sw);        // MULTIPLY, INSERT, ...

// What a switch may do. Append only (sessions hold the numbers).
enum PlexusFunc : uint8_t {
  PfNone, PfRecord, PfOverdub, PfReplace, PfSubstitute, PfInsert, PfInstut, PfRevins, PfMultiply, PfStack, PfHalfDub,
  PfMute, PfPause, PfMutrig, PfUndo, PfTrig, PfStart, PfReset, PfReadFx, PlexusFuncs
};
// When it begins and ends: at once, on the bar, on the quant clock, rounded (begins at once, ends on a multiple of the
// loop); and RECORD's own: at a tempo.
enum PlexusWhen : uint8_t { PwNow, PwBar, PwQuant, PwRound, PwBpm, PlexusWhens };
const char *plexusFuncName(int func);         // RECORD ...
std::string plexusFuncText(int func, int when);   // MULTIPLY/B, RECORD/BPM
bool plexusFuncAllows(int func, int when);
bool plexusTwoStep(int func);                 // RECORD .. MUTRIG: pressed to begin, pressed again (or let go) to end
bool plexusCycling(int func);                 // the ones that change the loop's length

// A ReadFX: every effect at once, as the pedal has them.
struct PlexusFx {
  int8_t pitch = 0;        // semitones -24 .. 24; -25 STOP
  int8_t savarts = 0;      // -24 .. 24 (24: a semitone)
  uint8_t glide = 0;       // 0 .. 100
  uint8_t reverse = 0;     // OFF, ON, INF
  uint8_t stutter = 0;     // 0 OFF, then plexusStutters
  uint8_t drift = 0;       // 0 OFF, then plexusDrifts
  uint8_t follow = 0;      // 0 OFF, then the first PlexusFractions of the stutters
  uint8_t habit = 0;       // bars back in the memory, 0 .. 16
  uint8_t rabit = 0;       // 0 OFF, then plexusRabits
  uint8_t redux = 0;       // 0 OFF (1), 2 .. 255 (256)
  uint8_t wave = 0;        // LFO: 0 OFF, 1 .. 100
  uint8_t speed = 10;      // plexusSpeeds
  uint8_t depth = 7;       // 0 .. 48
  uint8_t length = 16;     // 1 .. 16 steps
  uint8_t start = 0;       // the first step, 0 .. 15
  bool operator==(const PlexusFx &) const;
  bool operator!=(const PlexusFx &o) const { return !(*this == o); }
};
enum PlexusFxParam : int { PxPitch, PxSavarts, PxGlide, PxReverse, PxStutter, PxDrift, PxFollow, PxHabit, PxRabit, PxRedux, PxWave, PxSpeed, PxDepth, PxLength, PxStart, PlexusFxParams };
const char *plexusFxParamName(int p);
int plexusFxGet(const PlexusFx &, int p);
void plexusFxSet(PlexusFx &, int p, int value);     // kept in range
int plexusFxLow(int p);
int plexusFxHigh(int p);
int plexusFxRest(int p);                            // the value that does nothing (OFF)
std::string plexusFxText(const PlexusFx &, int p);
std::string plexusFxSummary(const PlexusFx &);      // "Stt:16 Rev:On", as the LCD has it
bool plexusFxPlain(const PlexusFx &);               // does nothing at all

constexpr int PlexusFractions = 24;                 // .5 .. 64
constexpr int PlexusStutters = PlexusFractions + 37;   // then E1 .. E4
constexpr int PlexusDrifts = 21, PlexusRabits = 15, PlexusSpeeds = 81;
double plexusStutterBars(int index);                // 1 .. PlexusFractions: in loops; 0 for a pitch
double plexusStutterHz(int index);                  // a pitch's frequency, else 0
const char *plexusStutterName(int index);
double plexusDriftOf(int index);                    // the share of the stutter it moves by (minus: backwards)
const char *plexusDriftName(int index);
double plexusRabitOf(int index);
const char *plexusRabitName(int index);
// A speed: the time of one LFO step, in bars (hz 0) or as a frequency.
void plexusSpeedOf(int index, double &bars, double &hz);
std::string plexusSpeedName(int index);
struct PlexusStep { uint8_t from, to, curve, times; };   // 48ths of a step's length of delay
struct PlexusWave { char name[5]; std::array<PlexusStep, 16> step; };
const PlexusWave &plexusWave(int index);            // 1 .. 100
float plexusStepValue(const PlexusStep &, float x); // 0 .. 1 through the step: the head's delay, in steps (times the height)

struct PlexusSwitch {
  uint8_t func = PfNone, when = PwNow;
  bool sustain = false;                             // held, or pressed on and pressed off
  PlexusFx fx;
};

enum PlexusExp : uint8_t { PeOff, PeFeedback, PeSwell1, PeSwell2, PeTails, PlexusExps };
// A Game's parameters.
struct PlexusParams {
  uint8_t quantDiv = 6;     // index into 1 2 3 4 5 7 8 16
  uint8_t sync = 0;         // index into OFF 1 2 4 8 16 24 48 PPQ
  uint8_t scrollDiv = 0;    // 1 2 4 8 16
  uint8_t scrollQuant = 0;  // OFF /B /Q
  uint8_t lpf = 0, hpf = 0; // indices into their cutoffs
  bool forceDry = false, killDry = false;
  uint8_t exp = PeOff;
  uint8_t mix = 10;         // FX/ 0 .. 10, the dry head the rest
  uint8_t feedback = 0;     // FX/ 0 .. 10
  uint8_t fxGain = 7;       // RFXMIX 0 .. 10
  uint8_t bpm = 120;        // RECORD/BPM 30 .. 250
};
enum PlexusParam : int { PgMix, PgFeedback, PgFxGain, PgQuantDiv, PgScrollDiv, PgScrollQuant, PgBpm, PgSync, PgLpf, PgHpf, PgExp, PgForceDry, PgKillDry, PlexusParamCount };
const char *plexusParamName(int p);
int plexusParamGet(const PlexusParams &, int p);
void plexusParamSet(PlexusParams &, int p, int value);
int plexusParamLow(int p);
int plexusParamHigh(int p);
std::string plexusParamText(const PlexusParams &, int p);
int plexusQuantDivOf(int index);
int plexusSyncOf(int index);
int plexusScrollDivOf(int index);
float plexusLpfOf(int index);
float plexusHpfOf(int index);

struct PlexusGame {
  std::string name;                                 // the factory's, or the recipe it was drawn from
  std::array<PlexusSwitch, PlexusSwitches> sw;
  PlexusParams p;
  int16_t recipe = -1;                              // (the recipe it was drawn from: FUNC + X varies within it)
};
const PlexusGame &plexusFactory(int number);        // 1 .. 50
void plexusCheck(PlexusGame &);                     // every value in its range

// ---- recipes and draws (plexus_games.cpp)
constexpr int PlexusRecipes = 30;                   // append only
const char *plexusRecipeName(int recipe);
void plexusDrawGame(PlexusGame &, int recipe, uint32_t seed);          // a whole Game of a recipe
void plexusVaryGame(PlexusGame &, uint32_t seed);                      // the same recipe, some of it drawn again
void plexusDrawSwitch(PlexusGame &, int sw, uint32_t seed);            // one switch: its ReadFX anew, or another function in its family
void plexusDrawFx(PlexusFx &, uint32_t seed, int recipe = -1);
uint32_t plexusNext(uint32_t &seed);

// ---- a loop kept out of the looper's memory: a snapshot's, a session's, a sample from the library
struct PlexusLoop {
  std::vector<int16_t> audio;                       // stereo, at PlexusRate
  int64_t bar = 0;                                  // its bar (the cycle), frames
  int64_t trig = 0;                                 // its TRIG POINT
  std::string name;                                 // the sample's, or nothing
  uint64_t id = 0;                                  // the engine's number for it (the same id: it is playing already)
  int64_t frames() const { return int64_t(audio.size() / 2); }
};

// ---- the machine
enum PlexusKnob : int { PkDryLoop, PkDecay, PkPedal, PlexusKnobs };
// What can be heard by it: standing alone, the USB device's tracks; in PARLIAMENT, the seats chosen.
struct PlexusInput {
  uint16_t mask = 0xffff;                           // the tracks (or seats) let in
  float gain = 1.f;                                 // 0 .. 2
  bool mono = false;
};
// All a snapshot holds (PLAY and the loop itself too).
struct PlexusScene {
  PlexusGame game;
  int gameNumber = 1;                               // 1 .. 99: the one it came from; 0: drawn, none of them
  std::array<float, PlexusKnobs> knob{{.5f, 1.f, 0.f}};
  PlexusInput input;
  float level = .8f, pan = 0, delaySend = 0, reverbSend = 0;
  std::array<uint8_t, 2> out{{0, 0}};                // SPEAKERS: where the input and the loop play (trackOutName)
  bool playing = true;
  bool overdub = false;                             // OVERDUB on, as the default mode
  bool muted = false;
  float layerPan = 0;                               // PAN: where what is recorded goes, -1 .. 1; it stays there in the loop
  bool resample = false;                            // RESAMPLE: what is recorded has layers of the loop in it too
  bool autoOn = false;                              // AUTO: it plays itself
  float autoPace = .5f;                             // ... and how busily: 0 a move now and then, 1 never still
  uint16_t fxOn = 0;                                // the ReadFX switched on (toggles), a bit a switch
  int8_t fxTop = -1;                                // the one sounding
  std::shared_ptr<const PlexusLoop> loop;           // null: no loop
};

enum PlexusCommandKind : uint8_t { PcPress, PcRelease, PcScroll, PcScrollApply, PcPlay, PcScene, PcLoop, PcReset, PcUndo,
  PcMark, PcPressLate, PcAct, PcStop, PcFx, PcHand, PcTakePan, PcShake };       // (PcAct, PcStop: the function, when << 5, hundredths of a second ago << 8; PcFx: the switch, on << 8)
// What the audio plays by (sent whole whenever it changes).
struct PlexusSetup {
  std::array<PlexusSwitch, PlexusSwitches> sw;
  PlexusParams p;
  std::array<float, PlexusKnobs> knob{{.5f, 1.f, 0.f}};
  uint32_t decayMoves = 0;                          // the DECAY knob was turned (UNDO holds 100 % until it is)
  uint32_t gameSerial = 0;                          // another Game taken
  float layerPan = 0; bool resample = false;
  int preview = -1;                                 // FX EDIT's preview: the switch whose ReadFX is heard
};

// What the audio says back, for the panel.
enum PlexusMode : uint8_t { PmReset, PmSample, PmTails, PmOverdub, PmFunction, PmScroll, PmStopped, PmPaused };
struct PlexusLight { enum : uint8_t { Off, Green, Orange, Red }; };
struct PlexusReport {
  uint8_t mode = PmReset, func = PfNone, when = PwNow;
  std::array<uint8_t, 5> led{};                     // MULT INS REP DUB REC
  bool quantLed = false, barLed = false, trigLed = false;
  int64_t length = 0, bar = 0, phase = 0, trig = 0, recorded = 0;
  double fxPhase = -1;                              // the FX head (-1: no ReadFX)
  int cycles = 0, undo = 0, fxSwitch = -1;
  uint16_t fxOn = 0;
  bool overdub = false, muted = false, decayHeld = false, hosted = false;
  uint8_t hand = PfNone; bool byHand = false;       // what the player runs, AUTO's own not counted; begun by its name (PcHand)
  int layers = 0, feeding = 0;                      // RESAMPLE: the layers there are to take from, and how many it plays now
  float takePan = 0;                                // where the take SCROLL stands on is heard
  int scroll = 0, scrollMost = 0;                   // steps back, and how many there are
  bool scrolling = false;
  uint32_t messageSerial = 0;
  char message[2][20] = {{0}, {0}};                 // the LCD's two lines, shown for a moment
  uint64_t loopId = 0;                              // the loop as it is (a new number each change)
  float inPeak = 0, outPeak = 0;
  int64_t unwritten = 0;                            // bytes of the loop memory never used yet: the system has not given them
  std::array<uint8_t, PlexusPicture> picture{};
};

// The panel's controls, where the cursor stands.
enum PlexusSpot : int {
  SpGame, SpScroll,                                 // the encoders
  SpGameEdit, SpFxEdit,
  SpDryLoop, SpDecay,
  SpReadFx, SpUndo, SpReset, SpMutrig,
  SpLayerPan, SpResample, SpAuto,
  SpInsert, SpOverdub, SpMultiply, SpReplace, SpRecord,
  SpInput, SpPedal,                                 // the sockets on its edge: AUDIO IN, EXP IN
  PlexusSpots
};
int plexusSpotSwitch(int spot);                     // the switch there, -1 none
int plexusSwitchSpot(int sw);
int plexusSpotMove(int spot, int dx, int dy);       // the next control that way
const char *plexusSpotName(int spot);
void plexusSpotPlace(int spot, int &x, int &y);      // where it is on the screen (its middle)

enum PlexusSettingsTab { PstSession, PstInput, PstSpeakers, PlexusSettingsTabs };
enum PlexusSettingField { PlfLevel, PlfPan, PlfDelay, PlfReverb, PlfLoopOut, PlfDryOut, PlfPace };
enum PlexusInputRow { PirTracks, PirGain, PirMono, PlexusInputRows };
int plexusSettingFields(bool hosted, int *fields);

struct PlexusCommand { uint8_t kind = 0; int16_t a = 0; std::shared_ptr<const PlexusLoop> loop; std::shared_ptr<const PlexusScene> scene; };

// AUTO (plexus_auto.cpp): a second player at the pedal, who listens to what is played in. What it is doing.
enum PlexusMove : uint8_t { MvRest, MvRecord, MvLayer, MvStretch, MvCrop, MvInsert, MvInstut, MvRevins, MvReplace, MvScroll, MvFx, MvRetrig, MvMute, MvThin, MvFade, MvGame, MvParam, MvStack, MvHalf, MvPause, MvSwell, PlexusMoves };
const char *plexusMoveName(int move);
struct PlexusState;
const char *plexusAutoWord(const PlexusState &);    // what AUTO is at, for the display
std::string plexusPanText(float pan);               // C, L 40, R 100
struct PlexusAuto {
  uint32_t rng = 1;
  // the ear
  float env = 0, slow = 0, floor = 0, presence = 0;
  double quiet = 99, busy = 0, sinceOnset = 9; bool onset = false;
  float low = -1, lowBefore = -1; double lowFor = 0;   // the least heard lately: what hums along is no signal
  float quick = 0; double sung = 0, taken = 0;                       // of the recording being made: seconds with something in it, and all of it
  // the piece: sections of a few moves, each with its leaning and its ReadFX
  int section = 0, left = 0, motif = -1; uint32_t made = 0;
  int layers = 0, baseUndo = 0; double loopAge = 0, gameAge = 0;
  uint64_t moved = 0;                               // moves made so far
  // the move being made
  uint8_t move = MvRest, last = MvRest, before = MvRest, func = PfNone;
  int step = 0, count = 0, count2 = 0; double t = 0, at = 0, rest = 1; bool flag = false;
  bool dub = false; int fx = -1;                    // its own OVERDUB, its own ReadFX
  // knobs it turned and puts back
  float decayHome = -1, decaySet = -1; int feedbackHome = -1; bool swell = false;
  // where the layers go: the sum of the places taken, and the player's own PAN
  float side = 0, panHome = 0; bool panKnown = false, panSet = false, shaken = false;
  // the other hand, at work while a move is made: a ReadFX tapped, one bent while it sounds, a parameter, a TRIG
  std::array<uint8_t, PlexusMoves> ago{};           // moves since each was made: what has waited long comes sooner
  uint8_t theirs = PfNone; double since = 9; bool mixed = false;   // the player's function, the time since it ended; the loop has the player's own layers
  double hand = 4, tap = 0; int handFx = -1; uint32_t handed = 0, games = 0;
};
struct PlexusState;
void plexusAutoSet(PlexusState &, bool on, uint32_t seed = 0);   // on: it starts listening. Off: what sounds stays as it is
PlexusScene plexusAutoScene(const PlexusState &);    // the scene without what AUTO holds only for a moment (DECAY, the pedal, FEEDBACK): to be kept
bool plexusAutoTick(PlexusState &, double dt);      // the main loop, every turn, after the report. True: something to draw
void plexusAutoShake(PlexusState &);                // X held: whatever it is doing, it drops it and does something else
void plexusAutoHands(PlexusState &, int func = PfNone);   // the player touched the pedal: it lets go and waits

struct PlexusState {
  PlexusScene now;                                  // the machine as it stands (now.loop only in snapshots and on loading)
  std::array<std::shared_ptr<const PlexusGame>, PlexusGames - PlexusFactoryGames> user{};   // 51 .. 99; empty: a factory Game 1
  uint32_t seed = 1;
  uint64_t moves = 0;                               // as revision, for what is no edit (the stick as the pedal, the preview)
  float stick = 0;                                  // the right stick pushed up: the pedal while it is
  uint64_t revision = 0;                            // changed by every edit: the audio is sent the setup, the undo history takes it
  uint32_t decayMoves = 0, gameSerial = 0;
  SnapshotBank<PlexusScene, PlexusSnapshots> snapshots;
  std::array<bool, PlexusSnapshots> stored{};
  int snapSlot = 0, activeSnap = -1;
  uint32_t snapshotEdits = 0;
  // asked of the main loop
  std::vector<PlexusCommand> commands;              // for the audio, in order
  std::vector<int> store;                           // snapshots to store: their loop has to be read from the memory first
  // the editor's
  int spot = SpRecord;
  int turnGame = 0;                                 // GAME turned, not pressed yet: the number flashing (0: none)
  int editSwitch = PsReadFx;                        // GAME EDIT and FX EDIT: the switch
  bool grab = false;                                // ENTER took hold of the control under the cursor: the cross turns it
  int enterSwitch = -1;std::array<int8_t, 4> padSwitch{{-1, -1, -1, -1}};   // the switches held down
  int gameCol = 0;                                  // GAME EDIT: 0 the function, 1 when, 2 toggle / sustain, 3 its ReadFX
  bool fxFromGame = false, stickFlicked = false;
  bool gameParams = false;int gameParam = 0;        // ... or the parameters
  bool gameChanged = false;                         // edited in GAME EDIT or FX EDIT since it was taken or saved
  std::array<bool, PlexusSwitches> handDown{}; int handFx = -1;   // switches pressed by their printed names (AUTO), and the ReadFX held so
  bool editing = false;                             // GAME EDIT or FX EDIT is open: AUTO leaves the Game alone
  bool saving = false;int saveNumber = 51;          // "Overwrite?": which Game
  int fxParam = 0;
  int copyFrom = -1;                                // a ReadFX being copied: waiting for the switch it goes to
  bool preview = false;
  int settingsTab = 0, settingsField = 0, inputRow = 0, inputCol = 0, speakersField = 0;
  std::string problem;
  int sessionSlot = 0, activeSession = -1, sessionRequest = 0;
  bool sessionNew = false;
  std::array<uint8_t, PlexusSessionSlots> sessionState{};
  uint64_t born = 0;
  SpeakerSettings speakers;
  // what is plugged in (the main loop): its name, its tracks, each one's level
  std::string inputName;int inputTracks = 0;bool inputStereo = true;
  std::array<float, 16> inputMeter{};
  std::array<std::string, 16> inputNames{};
  PlexusAuto self;                                  // AUTO's mind
  bool aHeld = false, aLate = false; double aSince = 0;   // A down: RECORD once let go, AUTO if held
  PlexusReport report;
  double messageAt = -10;                           // when the display's message came (seconds of the steady clock)
};
const PlexusGame &plexusGameAt(const PlexusState &, int number);       // 1 .. 99
void plexusTakeGame(PlexusState &, int number);
// Recall: the scene in the state, its loop and switches sent to the audio (onBar: it waits for the host's bar line).
bool plexusRecall(PlexusState &, int slot, bool onBar = false);
// Store: the machine as it is, with its loop (read from the memory by the main loop). False: no room for it.
bool plexusStore(PlexusState &, int slot, std::shared_ptr<const PlexusLoop> loop);
std::shared_ptr<const PlexusLoop> plexusKept(const PlexusState &, uint64_t loopId);   // that loop, if a snapshot has it already
void plexusBlank(PlexusState &, uint32_t seed);     // Game 1, no loop, stopped (its identity and its revision go on)
void plexusSend(PlexusState &, int kind, int a = 0, std::shared_ptr<const PlexusLoop> loop = nullptr);
constexpr uint32_t PlexusAccent = 0x6fb7ff;         // the pedal's display
PlexusSetup plexusSetup(const PlexusState &);
size_t plexusSnapshotBytes(const PlexusState &);    // the loops its snapshots hold (each once)
constexpr size_t PlexusSnapshotRoom = size_t(160) << 20;
// Whether the machine can spare a snapshot's loop, what the loopers may still take counted (Linux; elsewhere always).
bool plexusRoomFor(int64_t unwritten);

// Sessions (plexus_session.cpp): a folder a slot: session.plexus (text) and its loops as WAV files.
std::string plexusSessionPath(const std::string &root, int slot);
bool savePlexus(const PlexusState &, const std::string &root, int slot, std::string &error);
bool loadPlexus(PlexusState &, const std::string &root, int slot, std::string &error);
std::array<uint8_t, PlexusSessionSlots> scanPlexus(const std::string &root);
} // namespace amalthea
