#pragma once
// ORCHESTRA, the fourteenth appliance (docs/ORCHESTRA.md): a loop player for the stage. Each SEAT is a channel strip
// holding one recorded loop. A seat is filled by opening another appliance over it, playing it there as usual and
// recording a number of bars at ORCHESTRA's tempo; from then on the seat plays the recording, streamed from the SD
// card, and the appliance costs nothing. What rings past the loop's end is kept and laid over its next pass.
//
// The appliances it opens (the BOOTH) are PARLIAMENT's hosting: one hidden ParliamentState, a seat of it for each
// kind, so each appliance is found again as it was left. While ORCHESTRA is open both modes are set; the ones asking
// for PARLIAMENT itself ask inOrchestra() first.
#include "granola.hpp"
#include "orchestra_heads.hpp"
#include "parliament.hpp"
#include <array>
#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <vector>
namespace amalthea {
struct Editor;struct LifebloodState;

constexpr int OrchestraSeatsMax = 64, OrchestraSeatsBlank = 4, OrchestraLanes = 12;   // (LIFEBLOOD's inputs: seat 13 shares the first)
constexpr int OrchestraSnapshots = 64, OrchestraSessionSlots = 64;
constexpr int OrchestraWave = 96;            // the donut's segments
constexpr double OrchestraTakeSeconds = 120; // the longest loop
constexpr double OrchestraTailSeconds = 20;  // the longest tail kept
constexpr uint32_t OrchestraAccent = 0xffc46b;   // brass

// Frames in a bar of four: every loop is a whole number of them, so loops never drift apart.
int64_t orchestraBarFrames(int tempo);
// A bar as LOOP RECORDER counts it: the session's, of sixteen steps, or, where the sequence recorded does not fit those,
// one round of that sequence (or a bar of its metre). `whole`: how many of them the sequence takes to come round.
struct OrchestraMeasure { int steps = 16;double sixteenths = 16;int whole = 1; };
OrchestraMeasure orchestraMeasureOf(double cycle, int steps, double part = 0, int partSteps = 0);   // (cycle, part: in sixteenths; 0: no sequence)
OrchestraMeasure orchestraMeasure(const Editor &, int kind);   // what the appliance open over a seat plays
int64_t orchestraTakeFrames(int tempo, const OrchestraMeasure &, int bars);
int orchestraBarsMax(int tempo, const OrchestraMeasure &m = {});

// A loop recorded: never changed once made (a seat, a snapshot, a session and undo all name it by its id).
struct OrchestraLoop {
  uint64_t id = 0;
  int bars = 0, tempo = 120, kind = PkEmpty;
  int steps = 16;                 // a bar's, as its sequence counts them (a bar is frames / bars long)
  int64_t frames = 0, tail = 0;   // the loop, and what rings past its end
  std::string name;               // the sound's, in the appliance it came from
  float gain = 1;                 // the file's full scale, as the seat plays it
  float low = 0, mid = 0, all = 0;   // its mean power below 120 Hz, 200 to 500 Hz, and in all (for CLARITY)
  std::array<uint8_t, OrchestraWave> wave{};
  bool onCard = false;            // its files are written
};

struct OrchestraSeat {
  uint64_t loop = 0;       // 0: empty
  bool playing = false;    // PLAY: the seat starts and stops on the bar
  float level = .8f;       // the MIXER's fader (.8 is unity)
  float pan = 0;           // -1 .. +1
  float delay = 0, reverb = 0;
  uint8_t out = 0;         // SPEAKERS: trackOut
  OrchestraPlay play;      // how it goes round its loop
  bool operator==(const OrchestraSeat &o) const { return loop == o.loop && playing == o.playing && level == o.level && pan == o.pan && delay == o.delay && reverb == o.reverb && out == o.out && play == o.play; }
};

struct OrchestraSnapshot {
  std::vector<OrchestraSeat> seat;
  int tempo = 120, root = 0, scale = 2, clarity = 60;
  GranolaFx fx;
  bool lifeblood = false;
  std::shared_ptr<const LifebloodState> network;
};

// The loop recorder. Off: PLAY is the appliance's. Armed: PLAY records. Recording; Looping (the take is the seat's).
enum OrchestraRecorder : int { OrOff, OrArmed, OrWaiting, OrRecording, OrLooping };

struct OrchestraState {
  std::vector<OrchestraSeat> seat = std::vector<OrchestraSeat>(size_t(OrchestraSeatsBlank));
  int tempo = 120, root = 0, scale = 2;
  int clarity = 60;        // 0 .. 100
  GranolaFx fx;
  bool lifeblood = false;
  SpeakerSettings speakers;
  std::map<uint64_t, OrchestraLoop> library;   // every loop recorded or loaded in this sitting

  // The hall: the seat chosen (bar: 0 the seats, 1 the - above them, 2 the +); the seat whose appliance is open (-1).
  int selected = 0, bar = 2, focus = -1, scroll = 0;
  bool onBar = false;
  bool choosing = false;int chooseItem = 0;
  int ask = 0;bool askYes = false;             // 1 EMPTY the seat, 2 remove the last one with its loop
  int stripTab = OpMix, stripField = 0;        // B: MIX, PLAY, WANDER, COPIES, GLITCH, and the row
  SnapshotBank<OrchestraSnapshot, OrchestraSnapshots> snapshots;
  std::array<bool, OrchestraSnapshots> stored{};
  int snapshotSlot = 0, activeSnapshot = -1, cuedSnapshot = -1;
  int sessionSlot = 0, activeSession = -1, sessionRequest = 0;   // (1 load, 2 save: the main loop's)
  bool sessionNew = false;
  std::array<uint8_t, OrchestraSessionSlots> sessionState{};
  int settingsTab = 0, settingsField = 0;
  uint64_t born = 0, revision = 0;

  // The booth: which seat each kind of appliance plays into (-1: none), whether it plays, and each start's number.
  struct Client { int seat = -1;bool on = false;uint32_t serial = 0; };
  std::array<Client, ParliamentKinds> client{};
  // The recorder.
  int recorder = OrOff, recordSeat = -1, recordKind = PkEmpty, bars = 4, takeBars = 4;
  OrchestraMeasure measure, takeMeasure;       // the bar offered, and the one being recorded
  uint32_t armSerial = 0;                      // each take asked for
  bool panelUp = false;                        // the overlay is raised

  // What the audio reports.
  double beat = 0;bool running = false;        // beats since the transport started (below 0: about to)
  float recordAt = 0;                          // 0 .. 1 of the take
  std::array<uint8_t, OrchestraWave> recordWave{};
  bool tailRinging = false;
  std::array<float, OrchestraSeatsMax> meter{}, position{};   // position: 0 .. 1 round the donut
  std::array<uint8_t, OrchestraSeatsMax> heard{};   // 0 silent, 1 sounding, 2 ringing out
  struct Head { float at = 0, loud = 0; };
  std::array<std::array<Head, OrchestraHeads::Shown>, OrchestraSeatsMax> heads{};   // where each playhead is (loud 0: none)
  std::array<float, OrchestraSeatsMax> making = [] { std::array<float, OrchestraSeatsMax> a{};a.fill(-1);return a; }();   // its loop at that SPEED: 0 .. 1 as it is made, below 0 ready
  std::array<bool, OrchestraSeatsMax> drafted{};     // it is heard at that SPEED already, simply stretched
  std::array<uint8_t, OrchestraSeatsMax> refused{};   // (1: no memory for it, 2: it cannot be read)
  uint32_t dropouts = 0;                       // blocks a stream was late for
  std::string storage;                         // why loops cannot be written (empty: they can)

  int seats() const { return int(seat.size()); }
  bool anyLoop() const { for (auto &s : seat) if (s.loop) return true; return false; }
  bool anyPlaying() const { for (auto &s : seat) if (s.loop && s.playing) return true; return false; }
  bool recording() const { return recorder == OrWaiting || recorder == OrRecording; }
  bool locked() const { return anyLoop() || recording(); }   // ROOT and SCALE: loops were played in them. TEMPO is free but while a take is recorded
  const OrchestraLoop *loopOf(int k) const { if (k < 0 || k >= seats()) return nullptr; auto i = library.find(seat[size_t(k)].loop); return i == library.end() ? nullptr : &i->second; }
};

enum OrchestraSettingsTab : int { OtTempo, OtDelay, OtReverb, OtComp, OtMix, OtSpeakers, OrchestraSettingsTabs };
int orchestraSettingsFields(int tab);
const char *orchestraSettingsTabName(int tab);
const char *orchestraSettingsFieldName(int tab, int field);
bool orchestraSettingsLocked(const OrchestraState &, int tab, int field);
bool orchestraFits(const OrchestraState &, int seat);   // FIT is on, and the loop's own tempo is another
std::string orchestraSettingsValue(const OrchestraState &, int tab, int field);
float orchestraSettingsBar(const OrchestraState &, int tab, int field);   // (below 0: no bar)
bool orchestraSettingsStep(OrchestraState &, int tab, int field, int d, bool coarse);   // false: locked
enum OrchestraStripField : int { OsLevel, OsPan, OsDelay, OsReverb, OsOut, OrchestraStripFields };
const char *orchestraStripName(int field);
std::string orchestraStripValue(const OrchestraSeat &, int field);

// CLARITY: what each seat's strip takes away so the others are heard (dB, 0 or below), from the loops playing.
struct OrchestraRoom { float low = 0, mid = 0; };
void orchestraClear(const OrchestraState &, std::array<OrchestraRoom, OrchestraSeatsMax> &);

void orchestraStoreSnapshot(Editor &, int slot);
bool orchestraRecallSnapshot(Editor &, int slot);
// The main loop: a cued snapshot recalled just before its bar. True when anything changed.
bool orchestraTick(Editor &);
// The session written into the booth (its tempo and key, which appliance plays).
void orchestraSync(Editor &);

// SESSIONS (orchestra_session.cpp), on the card beside the loops they name: AMALTHEA/ORCHESTRA/SESSIONS/slot-NN.
std::string orchestraFolder(const std::string &card);
std::string orchestraLoopPath(const std::string &card, uint64_t id, bool start);
std::array<uint8_t, OrchestraSessionSlots> scanOrchestra(const std::string &card);
bool saveOrchestra(const Editor &, const std::string &card, int slot, std::string &error);
bool loadOrchestra(Editor &, const std::string &card, int slot, std::string &error);
// Loops on the card no session there names, and none of `keep`, are let go. Nothing is touched unless every session
// could be read. Returns how many.
int orchestraTidy(const std::string &card, const std::vector<uint64_t> &keep);
} // namespace amalthea
