#pragma once
// PARLIAMENT, the ninth appliance (docs/PARLIAMENT.md): eight SEATS, each holding a track of another appliance: a
// TRACKER track, a DRUMATIC row, a GRANOLA track, an ARSONIST member or an ATTIC (a whole patch, its own engine). A seat is worked with its own appliance's pages
// and gestures; PARLIAMENT keeps the session around them: TEMPO, ROOT and SCALE, the master DELAY, REVERB and
// COMPRESSOR, LIFEBLOOD over the eight seats, SNAPSHOTS and SESSIONS. Each seat starts and stops on its own and joins
// the others on the next bar.
//
// The appliances it hosts keep their own states (the editor's TRACKER project, and the GRANOLA, DRUMATIC and ARSONIST
// states below); a seat names its appliance and the track in it. PARLIAMENT writes its session (tempo, key, which
// seats play, mute and solo) into them; the engines render the tracks and PARLIAMENT mixes the seats.
#include "granola.hpp"
#include <array>
#include <cstdint>
#include <memory>
#include <string>
namespace amalthea {
struct LifebloodState;struct LifebloodSession;struct DrumaticState;struct ArsonistState;struct AtticState;struct PlexusState;struct UniverseState;struct VaultState;struct FirefliesState;struct SeanceState;struct Editor;

constexpr int ParliamentSeats = 8, ParliamentSnapshots = 64, ParliamentSessionSlots = 64;
// ORCHESTRA's booth keeps a place for every kind of appliance, two more than PARLIAMENT has seats: what plays there is PARLIAMENT's
// state with that place besides. PARLIAMENT itself never fills it, shows it or saves it.
constexpr int ParliamentPlaces = 10;
constexpr int ParliamentTempoMin = 40, ParliamentTempoMax = 290;   // (ARSONIST's parts play from 40 to 290)
// What a seat holds. (Saved by number: append only.)
enum ParliamentKind : int { PkEmpty, PkTracker, PkDrumatic, PkGranola, PkArsonist, PkAttic, PkPlexus, PkUniverse, PkVault, PkFireflies, PkSeance, ParliamentKinds };
constexpr int ParliamentChoices = PkFireflies;   // what PARLIAMENT offers a seat: all but SEANCE, which keeps no bar and is ORCHESTRA's to record
const char *parliamentKindName(int kind);
int parliamentCapacity(int kind);   // the tracks each appliance offers: 12, 8, 6, 8, 4, 2, 2, 4
uint32_t parliamentKindAccent(int kind);

struct ParliamentSeat {
  int kind = PkEmpty;
  int index = 0;            // the track in its appliance
  bool playing = false;     // PLAY starts and stops the seat (it joins on the next bar)
  bool mute = false, solo = false;
  float level = .8f;        // the MIXER's LEVEL (the seat's gain in PARLIAMENT's mix; .8 is unity)
  uint8_t out = 0;          // the MIXER's OUT (build 189): the channels the seat plays on (speakers.hpp's trackOut: 0 is 1-2)
  bool operator==(const ParliamentSeat &o) const { return kind == o.kind && index == o.index && playing == o.playing && mute == o.mute && solo == o.solo && level == o.level && out == o.out; }
};

// A SNAPSHOT: the whole machine. PARLIAMENT's part (the seats, the session, LIFEBLOOD) is kept here; each appliance's
// tracks are kept in that appliance's own snapshot of the same number. Recalling one is the machine as it was stored: every seat's PLAY too.
struct ParliamentSnapshot {
  std::array<ParliamentSeat, ParliamentSeats> seat{};
  int tempo = 120, root = 0, scale = 2;
  GranolaFx fx;
  bool lifeblood = false;
  std::shared_ptr<const LifebloodState> network;
};

struct ParliamentState {
  std::array<ParliamentSeat, ParliamentPlaces> seat{};
  int tempo = 120, root = 0, scale = 2;
  GranolaFx fx;
  bool lifeblood = false;   // Y was pressed: the seats play through LIFEBLOOD
  // The chamber: the seat chosen; the seat whose appliance's pages are open (-1: PARLIAMENT's own pages).
  int selected = 0, focus = -1;
  // ENTER on an empty seat: the appliances to choose from (chooseItem: TRACKER, DRUMATIC, GRANOLA, ARSONIST, ATTIC, PLEXUS).
  bool choosing = false;int chooseItem = 0;
  // SHIFT + ENTER on a seat: EMPTY it? (KEEP / EMPTY)
  bool emptyAsk = false, emptyYes = false;
  SnapshotBank<ParliamentSnapshot, ParliamentSnapshots> snapshots;
  std::array<bool, ParliamentSnapshots> stored{};
  int snapshotSlot = 0, activeSnapshot = -1;
  int sessionSlot = 0, activeSession = -1, sessionRequest = 0;   // the main loop does the file work (1 load, 2 save)
  bool sessionNew = false;   // SESSIONS: the cursor is on + (ENTER: a blank slate)
  std::array<uint8_t, ParliamentSessionSlots> sessionState{};
  int settingsTab = 0, settingsField = 0;   // SESSION SETTINGS: TEMPO (TEMPO, ROOT, SCALE), DELAY, REVERB, COMP
  int mixerField = 0;bool mixerEdit = false;
  SpeakerSettings speakers;   // SPEAKERS: the outputs' channels (saved with the session)
  uint64_t born = 0, revision = 0;
  // The appliances hosted (the TRACKER's is the editor's own project). Made when PARLIAMENT opens; never null in it.
  std::shared_ptr<GranolaState> granola;
  std::shared_ptr<DrumaticState> drumatic;
  std::shared_ptr<ArsonistState> arsonist;
  // ATTIC: a rack of whole ATTICs (AtticRackTracks), one a seat; each keeps PARLIAMENT's snapshots in its own.
  std::array<std::shared_ptr<AtticState>, 4> attic{};
  // PLEXUS: two loopers; each hears the seats its INPUT names.
  std::array<std::shared_ptr<PlexusState>, 2> plexus{};
  // UNIVERSE: two systems at most (the owner's), each with its own share of the CPU; each keeps PARLIAMENT's snapshots.
  std::array<std::shared_ptr<UniverseState>, 2> universe{};
  // VAULT: four synthesizers, each on its own MIDI channel; each keeps PARLIAMENT's snapshots.
  std::array<std::shared_ptr<VaultState>, 4> vault{};
  // FIREFLIES: two groups, in PARLIAMENT's key and tempo; each keeps PARLIAMENT's snapshots.
  std::array<std::shared_ptr<FirefliesState>, 2> fireflies{};
  // SEANCE: one, in ORCHESTRA only, LIVE, in its key.
  std::shared_ptr<SeanceState> seance;
  // The transport: running while any seat plays (every engine's clock runs from the same moment).
  bool running = false;
  uint32_t starts = 0;      // changed each time the transport starts (the audio's bar count begins again)
  // What the audio reports back.
  std::array<float, ParliamentSeats> meter{};
  std::array<bool, ParliamentSeats> heard{};   // the seat is in the mix (it plays and its bar has come)
  double beat = 0;          // beats since the transport started
  // A snapshot tapped while playing waits for the next bar (cuedSnapshot), recalled just before it. The seats it stops
  // (leaving) play on to that bar line (leaveBar, in beats), stop exactly on it, and their tails ring.
  int cuedSnapshot = -1;
  uint8_t leaving = 0;double leaveBar = 0;
  bool anyPlaying() const { for (auto &s : seat) if (s.kind != PkEmpty && s.playing) return true; return false; }
  bool sounding(int k) const { return seat[size_t(k)].kind != PkEmpty && (seat[size_t(k)].playing || (leaving >> k & 1)); }
  bool audible(int k) const {   // the MIXER's MUTE and SOLO
    // No MUTE or SOLO in PARLIAMENT (owner, build 165): a seated seat is heard; its fader sets how loud
    return seat[size_t(k)].kind != PkEmpty;
  }
  int seatOf(int kind, int index) const { for (int k = 0; k < ParliamentPlaces; ++k) if (seat[size_t(k)].kind == kind && seat[size_t(k)].index == index) return k; return -1; }
  int count(int kind) const { int n = 0;for (auto &s : seat) n += s.kind == kind;return n; }
};

// SESSION SETTINGS: the tabs and their fields (TEMPO: TEMPO, ROOT, SCALE; then the master effects, GRANOLA's).
// SPEAKERS (build 189): every appliance's (speakers.hpp; the editor works it).
enum ParliamentSettingsTab : int { PtTempo, PtDelay, PtReverb, PtComp, PtSpeakers, ParliamentSettingsTabs };
int parliamentSettingsFields(int tab);
const char *parliamentSettingsTabName(int tab);
const char *parliamentSettingsFieldName(int tab, int field);
std::string parliamentSettingsValue(const ParliamentState &, int tab, int field);
float parliamentSettingsBar(const ParliamentState &, int tab, int field);
void parliamentSettingsStep(ParliamentState &, int tab, int field, int d, bool coarse);

// The seat's name as the chamber shows it (its sound or recipe), and a short kind of part ("HOLOS", "SYNTH" ...).
std::string parliamentSeatName(const Editor &, int seat);
std::string parliamentSeatDetail(const Editor &, int seat);

// The editor's side (parliament.cpp): a new seat of an appliance, drawn as that appliance's SHIFT + X would draw it;
// an emptied seat; the session written into the hosted appliances (true when anything there changed).
bool parliamentAddSeat(Editor &, int seat, int kind, uint32_t seed);
void parliamentEmptySeat(Editor &, int seat);
void parliamentDrawSeat(Editor &, int seat, uint32_t seed);
// The Seats view's SHIFT + A held (sound false: a new sequence, the sound kept) and SHIFT + X held (sound true: a new
// sound, the sequence kept), in the seat's own appliance. False when the seat has nothing of the kind (LILLIPUT plays
// no sequence).
bool parliamentDrawSeatPart(Editor &, int seat, bool sound, uint32_t seed);
bool parliamentSync(Editor &);
// SNAPSHOTS: PARLIAMENT's part and every hosted appliance's snapshot of the same number.
void parliamentStoreSnapshot(Editor &, int slot);
bool parliamentRecallSnapshot(Editor &, int slot, double leaveBar = -1);
// The main loop, after each report: a cued snapshot recalled just before its bar; the seats it stopped let go once the
// bar has passed. True when anything changed.
bool parliamentTick(Editor &);

// SESSIONS (parliament_session.cpp): a folder per slot, `slot-NN`, holding parliament.txt and each hosted appliance's
// own session file (with its snapshots) and LIFEBLOOD's network.
std::string parliamentSessionDir(const std::string &root, int slot);
std::array<uint8_t, ParliamentSessionSlots> scanParliament(const std::string &root);
bool saveParliament(const Editor &, const std::string &root, int slot, std::string &error);
bool loadParliament(Editor &, const std::string &root, int slot, std::string &error);
} // namespace amalthea
