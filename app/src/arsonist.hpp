#pragma once
// ARSONIST (docs/ARSONIST.md): a metal (and krautrock) band in an appliance. Eight TRACKS, each a band member playing
// an ENGINE (RHYTHM and LEAD guitar, BASS, DRUMS, OBRADOR, HIVE, ORCHESTRA, VAP, FM DRUMS, or OFF). The SONG is a few RIFFS in an ARRANGEMENT;
// every riff holds each track's PART (its notes), all drawn from one harmonic skeleton in the session's STYLE.
// The editor, the screens and the main loop share ArsonistState; the audio has its own copy (arsonist_dsp.hpp).
#include "arsonist_rig.hpp"
#include "granola.hpp"   // (GranolaFx: the master DELAY and REVERB, as GRANOLA and DRUMATIC have them)
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
namespace amalthea {

// The styles (named by us, docs/ARSONIST.md; saved by number: append only).
// HUNGER .. MARCH: black metal's; MIRE sludge, VOID psychedelic black metal, MIST atmospheric, FUNERAL doom,
// FOUNDRY, PISTON and RUST industrial, MOTOR krautrock, ORBIT space rock, PYRE doom.
// (build 154) Post-metal: TIDE (oceanic builds), MONOLITH (crushing, tribal), PRISM (odd metres), FRACTURE (polymetres
// and polyrhythms). Post-punk: GREY (driving, the bass up high), CRYPT (gothic toms, flanged guitars), STATIC (cold
// wave and dark wave: the machine, sequences), SPLINTER (angular, scratched chords).
enum ArsonistStyle : int { AsHunger, AsFrost, AsNightside, AsAshen, AsMarch, AsMire, AsVoid, AsMist, AsFuneral, AsFoundry,
                           AsPiston, AsRust, AsMotor, AsOrbit, AsPyre, AsTide, AsMonolith, AsPrism, AsFracture,
                           AsGrey, AsCrypt, AsStatic, AsSplinter, ArsonistStyles };
const char *arsonistStyleName(int style);
// The genres the styles belong to (SESSION SETTINGS: GENRE, then STYLE within it).
enum ArsonistGenre : int { AgBlack, AgDoom, AgSludge, AgIndustrial, AgKraut, AgPostMetal, AgPostPunk, ArsonistGenres };
const char *arsonistGenreName(int genre);
int arsonistGenreOf(int style);
int arsonistGenreStyles(int genre);              // how many styles it has
int arsonistGenreStyle(int genre, int k);        // its k-th style
int arsonistStyleInGenre(int style);             // the style's place in its genre
// The engines a track can play (saved by number: append only).
// FM DRUMS: the TRACKER's FM drum machine as a member of its own. OFF: a member the band does without.
enum ArsonistEngine : int { AeRhythm, AeLead, AeBass, AeDrums, AeObrador, AeHive, AeOrchestra, AeVap, AeFmDrums, AeOff, ArsonistEngines };
bool arsDrumEngine(int engine);   // DRUMS, FM DRUMS: notes are drum pieces
const char *arsonistEngineName(int engine);
// The guitars' tuning: E, E flat, D, C or B standard (the bass follows).
enum ArsonistTuning : int { AtE, AtEb, AtD, AtC, AtB, ArsonistTunings };
const char *arsonistTuningName(int tuning);
int arsonistTuningShift(int tuning);   // 0, -1, -2, -4, -5 semitones
// The open strings of a six-string guitar in E standard, low to high (MIDI), and of a five-string bass (B E A D G).
constexpr int ArsGuitarOpen[6] = {40, 45, 50, 55, 59, 64};
constexpr int ArsBassOpen[5] = {23, 28, 33, 38, 43};
constexpr int ArsFrets = 22;

// The drum pieces a DRUMS part strikes (a note's `note`); each kit maps them to its own instruments.
enum ArsDrum : uint8_t { AdKick, AdSnare, AdRim, AdHatClosed, AdHatOpen, AdHatPedal, AdRide, AdBell, AdCrash, AdCrash2, AdChina,
                         AdSplash, AdTom1, AdTom2, AdTom3, AdTom4, ArsDrums };
const char *arsonistDrumName(int piece);
// A guitar note's articulation (ArsNote::artic) and its flags.
enum ArsArtic : uint8_t { AaPick, AaPalm, AaLegato, AaSlide, AaHarmonic, AaDead };
enum ArsFlag : uint8_t { AfUp = 1, AfAccent = 2, AfRing = 4, AfVibrato = 8, AfBend = 16, AfChoke = 32 };
// A note of a part. Time in sixteenths from the riff's start. Guitars and bass carry their string (0 = lowest) and
// fret, so the sound comes from that string's samples and a new note on a string stops the last; -1: any string.
struct ArsNote {
  float start = 0, length = 1;
  uint8_t note = 60, vel = 100;
  int8_t string = -1, fret = 0;
  uint8_t artic = AaPick, flags = 0;
  int8_t bend = 0;      // AfBend: the pitch it bends to, in semitones (a slide: the fret it slides from)
  uint8_t strum = 0;    // the notes struck together: this one's place, low to high (its delay is the performer's)
};
bool operator==(const ArsNote &, const ArsNote &);

// What a part does (shown on its plate; drawn per style).
enum ArsPartKind : uint8_t {
  ApTacet, ApTremoloChords, ApTremoloMelody, ApPedal, ApDrone, ApGallop, ApArpeggio, ApStrum, ApDissonant, ApSkankChords,
  ApLeadMelody, ApLeadHarmony, ApLeadOctave, ApLeadBends, ApBassRoots, ApBassFollow, ApBassMelody,
  ApBlast, ApHammerBlast, ApSkank, ApPunk, ApDoubleBass, ApHalfTime, ApDoom, ApWaltz, ApGallopDrums, ApIntroDrums,
  ApPad, ApArp, ApMelody, ApSynthDrone, ApStabs,
  // (build 147) sludge and industrial guitars; the synths' twirling arpeggio, acid line and pulse; the new feels' drums
  ApSludgeRiff, ApChug, ApTwirl, ApAcid, ApPulse,
  ApSludgeDrums, ApDirgeDrums, ApSpiralDrums, ApMotorikDrums, ApSwellDrums, ApStompDrums, ApMachineDrums,
  // (build 148) industrial's machine-locked guitar, krautrock's ostinato, space rock's drift
  ApStaccato, ApOstinato, ApDriftDrums,
  // (build 149) industrial's quirky noises
  ApNoise,
  // (build 154) post-metal's odd-metre riff and its wall; post-punk's chiming line and scratched chords, its bass up
  // high and in octaves, cold wave's sequence; the new feels' drums
  ApMathRiff, ApWall, ApChime, ApScratch, ApBassHigh, ApBassOctaves, ApSequence,
  ApMathDrums, ApPolyDrums, ApCrestDrums, ApTribalDrums, ApBuildDrums, ApDriveDrums, ApTomDrums, ApColdDrums,
  // (build 155) post-punk's own: a sparse single-note guitar line, chords struck and left ringing, the dub bass, the
  // synth's one-finger melody
  ApLine, ApRinging, ApBassDub, ApOneFinger, ArsPartKinds };
const char *arsonistPartName(int kind);
struct ArsPart {
  uint8_t kind = ApTacet;
  std::vector<ArsNote> notes;   // sorted by start
  // Its pace against the part's (build 151): a drum feel drawn on its own (TRACK: SHIFT + A held) plays at 0.5, 1, 2
  // or 4 times the part's tempo, its notes written on the part's grid (a blast at 2x over a slow intro).
  float speed = 1;
};
bool operator==(const ArsPart &, const ArsPart &);

constexpr int ArsonistTracks = 8, ArsonistRiffs = 16, ArsonistArrangement = 32, ArsonistSnapshots = 64;
// A chord of the riff's skeleton: its root (MIDI, the guitar's register), its quality and where it starts.
enum ArsChordQuality : uint8_t { AcPower, AcMinor, AcMajor, AcAdd9, AcSus2, AcFlat6, AcFlat9, AcDim, AcOctave, AcTritone, ArsChordQualities };
struct ArsChord { float start = 0, length = 16; uint8_t root = 40, quality = AcMinor; };
// A riff: its bars, metre, tempo and feel, the skeleton, and every track's part (index: the track).
struct ArsRiff {
  bool drawn = false;
  uint32_t seed = 0;
  int bars = 4, beats = 4;      // beats a bar: 4 (4/4), 3 (3/4), or the odd metres (5/4, 7/8, 11/8 ...); a sixteenth grid
  int unit = 4;                 // sixteenths a beat: 4 (a metre in quarters) or 2 (in eighths: 7/8 is 7 beats of 2)
  int tempo = 180;              // BPM
  int feel = 0;                 // ArsFeel (arsonist_gen.hpp)
  int root = 40, scale = 2;     // the key: root (MIDI, as written in E standard, low E's octave) and scale (core.hpp's)
  std::vector<ArsChord> chords;
  std::array<ArsPart, ArsonistTracks> part{};
  uint8_t lineup = 0xff;        // the tracks playing in it (a bit each): the others wait
  int8_t style = -1;            // ANY (build 154): the style its skeleton was drawn in (-1: the session's)
  int bar() const { return beats * unit; }   // sixteenths a bar
  int steps() const { return bars * bar(); }
};
// The arrangement: riffs in order, each repeated, ended by a transition into the next.
enum ArsTransition : uint8_t { AxNone, AxFill, AxBreak, AxAlone, AxCrash, ArsTransitions };
struct ArsSection { int8_t riff = -1; uint8_t repeats = 4, transition = AxFill; };

// LFOS (build 163; A on the TRACK page): four LFOs a member, GRANOLA's shapes, their RATE a division of the tempo,
// through a MOD MATRIX onto the member's EFFECTS (the mix's PAN, WIDTH and sends, the rig's amp, cabinet and pedals,
// a drum kit's ROOM, the cloud of GRANULAR) and a synth's own sound -- never its pitch (no TUNE, DETUNE, GLIDE, FM
// RATIOS, SYNC, KEY TRACKING, SPREAD or grain PITCH), never a sample, never LEVEL. Each engine shows only the
// destinations it has. The destinations' ids are saved: append only.
constexpr int ArsLfos = GranolaLfos;
enum ArsLfoDest : int {
  AlPan, AlWidth, AlDelay, AlReverb,                                                          // every engine
  AlRoom,                                                                                     // DRUMS
  AlAmpGain, AlAmpDrive, AlAmpBass, AlAmpMiddle, AlAmpTreble, AlAmpPresence, AlCabMix, AlLowCut, AlHighCut,   // guitars, bass
  AlPedal1, AlPedal6 = AlPedal1 + RigPedals - 1,                                              // a pedal's movable knobs
  AlHvFeedback, AlHvModA, AlHvModB, AlHvModDecay, AlHvXY, AlHvWave, AlHvAnimate, AlHvNoise, AlHvBlend,      // HIVE
  AlHvCutoff, AlHvResonance, AlHvFilterEnv, AlHvDecay, AlHvRelease, AlHvDrive,
  AlObCutoff, AlObResonance, AlObMorph, AlObFilterEnv, AlObPw1, AlObPw2, AlObPwm, AlObNoise, AlObDrive,     // OBRADOR
  AlVpCutoff, AlVpShape1, AlVpShape2, AlVpPw1, AlVpPw2, AlVpMix, AlVpNoise,                    // VAP
  AlGrPosition, AlGrSize, AlGrDensity, AlGrSpray, AlGrShape, AlGrHarmony, AlGrDry,            // GRANULAR (OBRADOR, HIVE)
  ArsLfoDests };
using ArsLfoMatrix = std::array<std::array<int8_t, ArsLfos>, ArsLfoDests>;   // [destination][LFO]: -100 .. 100

// A track: its engine and the sound it makes in each (switching back and forth loses nothing), its mix, its rig.
struct ArsTrack {
  int engine = AeRhythm;
  uint32_t seed = 0;            // the last whole draw's
  RigPatch rig;                 // guitars, bass (and a synth's pedals)
  bool doubled = true;          // RHYTHM: two guitarists, left and right
  float tightness = 0.7f;       // the performer: 0 loose .. 1 machine
  float dynamics = 0.5f;        // how much the picking's strength moves
  float mute = 0.5f;            // palm mutes: how muted
  int kit = 0;                  // DRUMS: the kit (CROCELL, NAKED, MULDJORD)
  float room = 0.55f;           // DRUMS: CLOSE (0) .. ROOM (1)
  int recipe = 0;               // OBRADOR / HIVE / VAP: the family; ORCHESTRA: the section (ArsOrchestra)
  // (FM DRUMS: its kit is drawn from synthSeed)
  uint32_t synthSeed = 1;
  float level = 0.75f, pan = 0, width = 1, delay = 0, reverb = 0;   // DELAY SEND, REVERB SEND (seeds leave them at 0)
  uint8_t out = 0;              // OUT (build 189): the channels it plays on (speakers.hpp's trackOut: 0 is 1-2)
  // PLAY MODE (OBRADOR, HIVE; build 153): LINEAR (the engine as it plays) or GRANULAR: GRANOLA's cloud of grains read
  // from the last seconds the engine played, its GRAINS panel (ArsGrain: GRANOLA's curves) on the TRACK page.
  bool granular = false;
  std::array<float, 8> grain{{0.3f, 0.6f, 0.55f, 0.3f, 0.2f, 0.3f, 0.5f, 0.f}};
  int style = -1;               // ANY (build 154): the style the member plays (-1: the session's)
  bool own = false;             // the session has one STYLE and this member another: `style` (its GENRE and STYLE knobs)
  int clock = 4;                // CLOCK (build 155): its part's pace against the part's tempo, ArsClockOne = as written
  bool mute_ = false, solo = false, playing = true;
  // LFOS (build 163): GRANOLA's LFOs (their `rate` unused: RATE is lfoDiv, holosSyncName's divisions of the tempo,
  // locked to the bar), the matrix by destination id, and A held: all of it switched off, kept as it is.
  std::array<GranolaLfo, ArsLfos> lfo{};
  std::array<uint8_t, ArsLfos> lfoDiv{{2, 2, 2, 2}};
  ArsLfoMatrix mod{};
  bool lfoOff = false;
  bool hasLfos() const;            // an LFO that runs and a route from it (switched on or not)
  bool modulates(int dest) const;  // an LFO that runs reaches it (never while switched off)
};
// CLOCK: a member's division or multiple of the part's tempo: /4 /3 /2 2/3 x1 3/2 x2 x3 x4. Its part runs on its own
// clock (a /2 part takes two passes of the riff, an x2 part plays twice in one), restarting with each new part.
constexpr int ArsClocks = 9, ArsClockOne = 4;
double arsClockFactor(int clock);
const char *arsClockName(int clock);
bool operator==(const ArsTrack &, const ArsTrack &);
enum ArsOrchestra : int { AoChoir, AoStrings, AoTremoloStrings, AoOrgan, AoBrass, AoChoirStrings, ArsOrchestras };
const char *arsonistOrchestraName(int section);
constexpr int ArsonistKits = 3;
const char *arsonistKitName(int kit);

// The TRACK page's units: six pedals, the amp, the cabinet (guitars, bass, a synth's pedals), or the engine's own
// panel (drums: KIT; OBRADOR / HIVE / ORCHESTRA: VOICE) in unit 0.
enum ArsRigUnit : int { AuPedal1, AuPedal6 = AuPedal1 + RigPedals - 1, AuAmp, AuCab, ArsRigUnits };

struct ArsonistState {
  int style = AsHunger, tuning = AtE;
  // ANY (build 154): 0 the STYLE alone; 1 any style of its genre; 2 any style of any genre. Each member then plays a
  // style of its own and each part's skeleton is drawn in one; the KEY holds them together.
  int any = 0;
  // The song's KEY as it sounds: root (0 C .. 11 B) and scale (core.hpp's list). Every part is drawn in it; the
  // tuning only moves where the riffs sit on the neck.
  int keyRoot = 4, keyScale = 2;
  std::array<ArsTrack, ArsonistTracks> track{};
  std::array<ArsRiff, ArsonistRiffs> riff{};
  std::array<ArsSection, ArsonistArrangement> song{};   // riff -1: the end
  int sections() const { int n = 0; while (n < ArsonistArrangement && song[size_t(n)].riff >= 0) ++n; return n; }
  bool loop = true;          // the song starts again at its end (else it stops)
  // MODE (build 155; SESSION SETTINGS, SONG): AUTOMATIC, the song drawn and arranged as before; MANUAL, the song an
  // arrangement of SNAPSHOTS (the plan: each row a snapshot, its TIMES and THEN), each row playing its snapshot's
  // whole machine (its sounds and its own part, at its tempo).
  int mode = 0;
  std::array<ArsSection, ArsonistArrangement> plan{};   // MANUAL: riff = the snapshot (-1: the end)
  int planSections() const { int n = 0; while (n < ArsonistArrangement && plan[size_t(n)].riff >= 0) ++n; return n; }
  bool manual() const { return mode == 1; }
  // (the audio's: a state carrying the sound of this row of the song waits until the song gets there; -1 at once)
  int trackSection = -1;
  uint32_t cueSeen = 0;      // the audio's report: the last cue it went to
  bool loopRiff = false;     // the riff playing repeats (the arrangement waits)
  int selected = 0;          // the track chosen
  int riffSelected = 0;      // the riff shown / edited
  float master = 0.8f;
  // The master DELAY and REVERB (GRANOLA's and DRUMATIC's, build 150), fed by each member's DELAY SEND and REVERB
  // SEND, and the COMPRESSOR over the band. Seeds leave the sends at 0.
  GranolaFx fx;
  uint32_t seed = 1;
  uint64_t revision = 0;     // changed by every edit: the audio is sent a new copy
  uint32_t cue = 0;          // changed to send the transport to cueSection's start (the SONG's ENTER, a snapshot)
  int cueSection = 0;
  bool cueAtBar = false;     // the cue waits for the bar playing to end (a snapshot), else it jumps at once
  // What the audio reports back.
  int nowSection = -1, nowRepeat = 0;
  uint32_t ended = 0;        // counts the times the song ran out (SONG END: STOP): the main loop stops PLAY
  double nowStep = 0;        // the step playing in the riff
  bool playing = false;
  std::array<float, ArsonistTracks> meter{};
  std::array<uint32_t, ArsonistTracks> strings{};   // the strings sounding (a bit each), for the fretboard
  std::array<std::array<int8_t, 6>, ArsonistTracks> frets{};
  std::array<float, ArsonistTracks> gate{};
  // The editor's (arsonist_editor.cpp): where each page's cursor is. Not sent to anyone, not saved.
  std::array<uint8_t, ArsonistTracks> unit{};       // TRACK page: the panel chosen (arsPanelUnit: its unit, ArsRigUnit)
  std::array<std::array<uint8_t, ArsRigUnits + 1>, ArsonistTracks> knob{};   // and its knob
  int setting = 0;                 // TRACK SETTINGS' row (ArsSetting)
  int songRow = 0, songColumn = 0; // the SONG page: the part, and TYPE / TIMES / THEN / TEMPO
  bool songPlus = false;           // SONG: the cursor is on + (top right)
  bool songMinus = false;          // SONG: the cursor is on - (beside the +)
  bool songCopy = false, songPaste = false;   // SONG: the cursor is on COPY or PASTE (left of the -; build 155)
  bool songClear = false;          // SONG: the cursor is on CLEAR ALL (the eraser, leftmost)
  int songClearAsk = 0;            // SONG: CLEAR ALL asked CLEAR or KEEP (1 CLEAR, 2 KEEP chosen; 0 not asked)
  int songPasteAsk = 0;            // SONG: PASTE asked OVERWRITE or KEEP (1 OVERWRITE, 2 KEEP chosen; 0 not asked)
  // SONG's clipboard: the part copied (its riff as it was then, its TIMES and THEN), pasted over the part chosen.
  std::shared_ptr<const ArsRiff> clip;ArsSection clipSection;std::string clipName;
  // MANUAL: the SONG page is the ARRANGER (the song of snapshots) or, after A, PARTS (the machine's parts, which
  // loop); the arranger's row and column, and its own clipboard (a row).
  bool arranger = true;int planRow = 0, planColumn = 0;
  ArsSection planClip;bool planClipped = false;
  bool arranging() const { return manual() && arranger; }
  bool songIcon() const { return songPlus || songMinus || songCopy || songPaste || songClear; }   // (the cursor up on the bar)
  void songIconsOff() { songPlus = songMinus = songCopy = songPaste = songClear = false; }
  int songDeleteAsk = 0;           // SONG: - asked DELETE or KEEP (1 DELETE, 2 KEEP chosen; 0 not asked)
  int songAsk = 0;                 // SONG: the + asked NEW or DUPLICATE (1 NEW, 2 DUPLICATE chosen; 0 not asked)
  bool lineupOpen = false;int lineupTile = 0;   // SONG: the overlay choosing the tracks a part plays with
  // SNAPSHOTS: the whole machine, kept with the part chosen then (its songRow), which loops when recalled. Saved
  // with the session.
  std::array<std::shared_ptr<const ArsonistState>, ArsonistSnapshots> snap{};
  int snapSlot = 0, activeSnap = -1;
  int mixerField = 0;bool mixerEdit = false;
  // The LFO page (A on the TRACK page), as DRUMATIC's: the tab (LFOS, MATRIX), the row (-1: the die; LFOS: an LFO's
  // SHAPE, RATE, PHASE; MATRIX: the member's destinations, in arsLfoDests' order), the LFO column, a cell edited.
  int lfoTab = 0, lfoRow = 0, lfoColumn = 0;bool lfoEdit = false;
  std::array<std::array<float, ArsLfos>, ArsonistTracks> lfoNow{};   // (the audio's report: each LFO's value, -1 .. 1)
  int settingsTab = 0, settingsField = 0;   // SESSION SETTINGS' tab (ArsSettingsTab) and row
  int speakersField = 0;                   // SPEAKERS' row (its own: the tab's rows are the outputs')
  SpeakerSettings speakers;                // SPEAKERS: the outputs' channels (saved with the session)
  int sessionSlot = 0, activeSession = -1, sessionRequest = 0;   // the main loop does the file work (1 load, 2 save)
  bool sessionNew = false;         // SESSIONS: the cursor is on + (ENTER: a blank slate)
  std::array<uint8_t, 64> sessionState{};
  uint64_t born = 0;               // which state this is (a new one: entered again, or +)
  bool packsMissing = false;       // (the main loop's) no pack on the card: the band has nothing to play
  std::string missing;             // (the main loop's) the packs not found
};

// ------------------------------------------------------------------------------------------------ the editor's helpers
constexpr int ArsonistSessionSlots = 64;
int arsUnits(const ArsTrack &);                                  // how many units its page shows
int arsUnitKnobs(const ArsTrack &, int unit);                    // and each one's knobs
const char *arsUnitName(const ArsTrack &, int unit);
std::string arsKnobName(const ArsTrack &, int unit, int knob);
std::string arsKnobText(const ArsTrack &, int unit, int knob);
float arsKnobBar(const ArsTrack &, int unit, int knob);          // 0 .. 1 (-1: a choice, no bar)
void arsKnobStep(ArsTrack &, int unit, int knob, int d, bool coarse);
void arsUnitDraw(ArsonistState &, int track, int unit, uint32_t seed);   // SHIFT + B held: the unit drawn anew
// LFOS: the destinations a member's engine (and its rig, its PLAY MODE) has, in the page's order; a destination's
// name (a pedal's row is named by its pedal); the die (two to four LFOs, two to six routes onto the member's own
// destinations), each tab alone (X held), cleared.
int arsLfoDests(const ArsTrack &, std::array<int, ArsLfoDests> &dests);
bool arsLfoDestValid(const ArsTrack &, int dest);
std::string arsLfoDestName(const ArsTrack &, int dest);
uint8_t arsPedalMovable(int kind);   // the pedal's knobs an LFO moves (a bit each): never LEVEL, VOLUME, OUTPUT, RATE, THRESHOLD, RELEASE
void arsRandomizeLfos(ArsTrack &, uint32_t &seed);
void arsRandomizeLfoShapes(ArsTrack &, uint32_t &seed);
void arsRandomizeLfoRoutes(ArsTrack &, uint32_t &seed);
void arsClearLfos(ArsTrack &);
// TRACK SETTINGS (B): ENGINE, the performer, the mix.
// The GRAINS panel: POSITION (how far back, 0 now .. 4 s), SIZE, DENSITY, SPRAY, SHAPE, HARMONY, PITCH (GRANOLA's
// curves), DRY (the engine heard as well).
enum ArsGrain : int { AgrPosition, AgrSize, AgrDensity, AgrSpray, AgrShape, AgrHarmony, AgrPitch, AgrDry, ArsGrains };
constexpr float ArsGrainSeconds = 4;
enum ArsSetting : int { AsEngine, AsPlay, AsClock, AsTight, AsDynamics, AsMute, AsDouble, AsLevel, AsPan, AsWidth, AsDelay, AsReverb, AsOut, ArsSettings };   // (DELAY SEND, REVERB SEND; OUT: speakers.hpp)
const char *arsSettingName(int);
std::string arsSettingText(const ArsTrack &, int);
float arsSettingBar(const ArsTrack &, int);
bool arsSettingShown(const ArsTrack &, int);   // (MUTE and DOUBLE are the guitars')
// TRACK SETTINGS in tabs (SHIFT + F1 / F2), as GRANOLA's: PLAY (how it plays) and MIX (where it sits)
enum ArsTrackTab : int { AttPlay, AttMix, ArsTrackTabs };
inline int arsSettingTab(int setting) { return setting >= AsLevel ? AttMix : AttPlay; }
const char *arsTrackTabName(int tab);
int arsSettingRows(const ArsTrack &, int tab, int *rows);   // the tab's rows shown for this member (at most ArsSettings)
void arsSettingStep(ArsTrack &, int, int d, bool coarse);
// SESSION SETTINGS, in tabs: STYLE (GENRE, STYLE), KEY (ROOT, SCALE), SONG (TUNING, TEMPO: every riff's, SONG END),
// MIX (MASTER, REVERB, DELAY), CREDITS.
// SPEAKERS (build 189): every appliance's (speakers.hpp; the editor works it).
enum ArsSettingsTab : int { AstStyle, AstKey, AstSong, AstDelay, AstReverb, AstComp, AstSpeakers, AstCredits, ArsSettingsTabs };
enum ArsSessionSetting : int { AxsGenre, AxsStyle, AxsRoot, AxsScale, AxsTuning, AxsTempo, AxsLoop, AxsMaster, AxsCredits,
                             AxsDelayTime, AxsDelayFeedback, AxsDelayTone, AxsDelayLevel,
                             AxsReverbDecay, AxsReverbPredelay, AxsReverbWidth, AxsReverbLow, AxsReverbHigh, AxsReverbLevel,
                             AxsMode,   // (build 155)
                             AxsCompOn, AxsCompProfile, AxsCompThreshold, AxsCompRatio, AxsCompAttack, AxsCompRelease, AxsCompMakeup, ArsSessionSettings };   // (the COMPRESSOR: build 274)
const char *arsSettingsTabName(int tab);
int arsSettingsTabFields(int tab);
int arsSettingsTabField(int tab, int row);       // the ArsSessionSetting of a tab's row
const char *arsSessionSettingName(int);
std::string arsSessionSettingText(const ArsonistState &, int);
// A setting stepped. GENRE and STYLE re-voice the band (lineup, sounds, the parts redrawn in their types); ROOT and
// SCALE move every part into the new key; TUNING keeps the fingering (the key follows it).
void arsSessionSettingStep(ArsonistState &, int, int d, bool coarse);
const char *arsonistRootName(int root);
const char *arsonistTransitionName(int);
// The kits' and libraries' credits (CC-BY: shown on the CREDITS screen).
extern const char *const ArsonistCredits[];
extern const int ArsonistCreditLines;

// Sessions (arsonist_session.cpp): plain text, one fact a line, written whole.
std::string arsonistSessionPath(const std::string &root, int slot);
bool saveArsonist(const ArsonistState &, const std::string &root, int slot, std::string &error);
bool loadArsonist(ArsonistState &, const std::string &root, int slot, std::string &error);
std::array<uint8_t, ArsonistSessionSlots> scanArsonist(const std::string &root);
} // namespace amalthea
