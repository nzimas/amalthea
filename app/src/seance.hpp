#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// SEANCE (docs/SEANCE.md): electroacoustic pieces, planned and played by themselves. A piece has one FORM, one to four sets of recordings and
// one to three of Amalthea's own engines. Every sound is made as it is heard, and a section is composed
// only when the one before it is about to end, from the plan. How dense, far off, treated and complex it is, the piece decides.
//
// Sections grow out of each other: level, brightness, distance and density begin where the section before left them; what the next one
// lies on comes in under the end of this one, and what sounds rings on into the next. Layers answer each other: a stroke may set off
// grain, a ringing, an engine's gesture or a held sound a moment later. Nothing keeps time: no two distances alike in a row, no
// outline twice. All of it, recordings and engines, is tuned to one chord of the key. Effects belong to single sounds.
#include "granola.hpp"   // (GranolaFx: the master REVERB, DELAY and COMPRESSOR, as the other appliances have them)
#include "speakers.hpp"
#include <array>
#include <cstdint>
#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <vector>
namespace amalthea {
namespace seance_make { struct Found; }
struct LifebloodState; struct LifebloodSession;
constexpr int SeanceSessionSlots = 64, SeanceSnapshots = 64, SeanceMostEngines = 3, SeanceMostSets = 4, SeanceOuts = 1 + SeanceMostEngines, SeanceVoices = 12, SeanceLanes = 8;   // SeanceOuts: SOUNDS, then the engines: each has its own OUT (speakers.hpp). SeanceLanes: what is kept apart while it plays: SOUNDS, an engine each, and SOUNDS again in all that no engine has, so that more speakers than parts each have something

// ---- the recordings: VSCO 2 Community Edition's, inside the application (tools/seance/pack.py); and electronic sounds, made from a seed (seance_electron.hpp)
struct SeancePartial { float hz = 0, level = 0; };
struct SeanceSound {   // never changed once made
  std::string set, name; int frames = 0; std::vector<int16_t> pcm;   // stereo, interleaved, 44.1 kHz
  float attack = 0;                                                  // seconds until it is loud: struck, or held
  float loud = .1f;                                                  // rms of its loudest third
  float peak = .5f;
  float make() const { return .1f / loud < .7f / peak ? .1f / loud : .7f / peak; }   // what brings it to the level of the others: by what is heard of it, but no stroke past its share
  std::vector<SeancePartial> partials;                              // its strongest, what RING is tuned to
  float pitch = 0;                                                  // Hz; 0: none to speak of
  bool electronic = false; const char *engine = nullptr, *recipe = nullptr;   // engine, recipe: which of Amalthea's made it, if one did (seanceWord: they stay)
  std::shared_ptr<const seance_make::Found> found;                  // what it was cut out of, if it was found (seance_found.hpp)
  int key = 0, layer = 0; float raised = 0;                         // of a pack: the note it is, how hard it was played (0 the softest), and by how many dB it was raised
  bool held() const { return attack > .12f; }
};
int seanceSets();                                                      // the recordings inside the application
int seanceFirstPack();                                                 // .. after them the electronic ones, a process each, up to here; then the packs on the card (tools/seance/pack_notes.py)
int seanceAllSets();                                                   // all of them
inline bool seanceElectronic(int set) { return set >= seanceSets() && set < seanceFirstPack(); }
inline bool seancePack(int set) { return set >= seanceFirstPack(); }
const char *seanceSetName(int set);
int seanceSetSounds(int set);
struct SeanceItem { std::string name; int key = 0, layer = 0; float seconds = 0, raised = 0; };
bool seanceSetItem(int set, int sound, SeanceItem &);                  // a pack's list, without decoding anything; false: past its end
constexpr int SeancePackSounds = 13;                                   // a pack may have a hundred sounds, a piece takes this many of one at most: memory
std::shared_ptr<const SeanceSound> seanceDecode(int set, int sound);   // (not on the audio thread)
void seanceMeasure(SeanceSound &);                                     // attack, loud, partials and pitch, from its pcm

// ---- the engines. A synth is any ENGINE of GRANOLA's SYNTH, METALBOX and VAULT's machines among them, or FIREFLIES' synth
// without its pulses. UNIVERSE plays by itself, so it is never heard as it plays: it is material for grains and held sounds.
enum SeanceKind : int { KkSynth, KkUniverse, KkFireflies, SeanceKinds };
struct SeanceEngine { int kind = KkSynth, engine = 0; uint32_t seed = 1; bool operator==(const SeanceEngine &o) const { return kind == o.kind && engine == o.engine && seed == o.seed; } };
int seanceEngineChoices();                       // synths first, then UNIVERSE and FIREFLIES, then what VAULT has had since
int seanceEngineChoicesFirst();                  // those a plan's dice have always chosen from
struct SeancePlan;
int seanceSteam();                               // STEAMPIPE's, one of GRANOLA's ENGINEs
int seanceLuna();                                // LUNA's engine number: GRANOLA has it as a SOURCE, so it is none of its ENGINEs
void seanceLater(SeancePlan &);                  // the others, now and then, in a synth's place
SeanceEngine seanceEngineAt(int choice, uint32_t seed);
int seanceEngineChoice(const SeanceEngine &);
bool seanceEngineThere(const SeanceEngine &);   // it can sound: VIRUS C and WAVESTATION need their files
std::string seanceEngineName(const SeanceEngine &);

// ---- the plan
enum SeanceForm : int { KfArch, KfLoss, KfBlocks, KfRitual, KfTalk, KfSpare, KfFlood, KfPlace, KfFurnace, KfErosion,   // (the first ten: up to build 278. Only ever added to: sessions keep the number)
  KfMicroscope, KfTectonic, KfAntiphon, KfCathedral, KfShatter, KfUndertow, KfGlasshouse, KfTransmission, KfFracture, KfLaboratory, KfPalimpsest, KfInterior, KfStorm, KfVigil, KfAbyss, KfPrism, KfCollision, KfGhosts, KfMirage, KfMonolith,
  KfConstellation, KfDebris, KfThreshold, KfRelic, KfMigration, KfArchive, KfVacuum, KfEclipse, KfOracle, KfTwoRooms, KfAftermath, KfRadio, KfManuscript, KfFoundry, KfThaw, KfLabyrinth, KfEmbers, KfSolitude, KfAnatomy, KfWeather,
  // from build 281, seance_more.cpp: a process runs through the piece. Then those without recordings
  KfHiddenCanon, KfOneTone, KfSums, KfWornAway, KfOneNote, KfCrossing, KfShadows, KfNumbers, KfSheaves, KfHourglass, KfNeverArrives, KfEightStates, KfWindows, KfFirstWords, KfKnots, KfPopulations, KfOneChord, KfCause, KfRoomInRoom, KfModules, KfTwoWorlds,
  KfRestless, KfGolden, KfIslands, KfSparks, KfSlits, KfOrbits, KfSelf, KfMutations, KfSwitchboard, KfCreatures, KfFamilyTree, KfNerves, KfGenerations, KfFieldOfStates, KfCrowds, KfWear, KfMachineRooms, KfDriven, KfUnits, KfOtherBody,
  // written (seance_score.cpp): every note composed, for the instruments of the packs. From FILLING on with a pulse
  KfLongShadows, KfTwoMirrors, KfUnspoken, KfCallAndLight, KfLongSong, KfThreeChorales, KfDaybreak, KfBoxes, KfVeil, KfPlainAnswer, KfFarAndNear, KfTears, KfFilling, KfBreaths, KfSelves, KfCellAndTag, KfCadence, KfHeldNotes,
  // the second round; from DRIFT on with a pulse
  KfOneTree, KfBreathAndStone, KfStations, KfShrinkingSilence, KfTurningWheel, KfStillPoints, KfBrokenArch, KfTravellerAndStars, KfSongAndMachine, KfWhiteGround, KfSquare, KfFourStates, KfLitany, KfCloud, KfThreeDressings, KfComingToRest, KfDrift, KfStep, KfLongChord, KfSlowerBusier, KfSentences, KfOneMoreNote, KfMirrors, KfWheels, KfGroundPiece, KfTwoKeys, KfCalmAndTorrent,
  // studies (seance_studies.inc): lines, tapes and laws thought out for the whole of a piece. The last twelve are for the notes of FIZMO and JD-990
  KfHeardAgain, KfDoors, KfScatteredChoirs, KfBeforeItself, KfHardClimb, KfLatch, KfHalts, KfLeaning, KfCutTails, KfCarrier, KfJunction, KfTenPasses, KfGreatRoom, KfOtherMode, KfDeafCompany,
  KfStandingTone, KfTurnedTape, KfNineHands, KfTwentyMetres, KfLateGuest, KfRoughWeather, KfReturnPoint, KfOtherEar, KfLastFirst, KfTwelveLengths, KfSeatedEcho, KfOneFurther, KfHandOn,
  KfFiveSeven, KfWrittenEcho, KfSteadyKey, KfAbsentHand, KfSamePhrase, KfThreeBoxes, KfFarSeconds, KfOnlyOpenings, KfUnmoved, KfNobodyPlaying, KfMissingSteps, KfSoftRoom, KfOneFinger,
  KfTwoHands, KfLongerRounds, KfOuterNotes, KfBellUndone, KfEvenedOut, KfSameWave, KfStretto, KfEveryNoteKept, KfLastTheTheme, KfOneThird, KfFourteenTimes, KfSixteenSteps, KfThreeCoats,
  KfFewThings,
  KfSecondSkin, KfTransplant, KfExchange, KfOtherHands, KfOtherLight, KfStrata, KfPeals, KfPlaces, KfFallingKeys, KfOneKey, KfLowKeys, KfTwoMachines,
  // one-bit sounds, prepared strings, and throws made before the first sound (seance_onebit.inc); then hybrids (seance_hybrids.inc), in the order of their table
  KfTwoAndRest, KfLeftOn, KfNotches, KfCarved, KfOneWire, KfFilledInterval, KfTakenOver, KfSameInside, KfBoltAndFelt, KfEightByEight, KfHybrids, KfLastHybrid = KfHybrids + 31,
  // made of found sounds (seance_finds.inc), in the order of their table
  KfFound, KfLastFound = KfFound + 20, SeanceForms };
constexpr int SeanceFirstForms = KfMicroscope, SeanceTableForms = KfHiddenCanon, SeanceElectronicForms = KfRestless, SeanceWrittenForms = KfLongShadows, SeanceStudyForms = KfHeardAgain, SeanceKeyedForms = KfSecondSkin;   // (up to build 278; those that are a table of sections; those that need no recordings and no engines; those that are written, which have no engines either; the studies; those for two of the engines)
inline bool seanceWrittenForm(int f) { return f >= SeanceWrittenForms && f < SeanceStudyForms; }
inline bool seanceStudyForm(int f) { return f >= SeanceStudyForms; }
inline bool seanceKeyedForm(int f) { return f >= SeanceKeyedForms && f <= KfTwoMachines; }
inline bool seancePulseForm(int f) { return f == KfDeafCompany || f == KfReturnPoint || f == KfOtherEar || f == KfSteadyKey || f == KfMissingSteps || f == KfEvenedOut || f == KfStretto || f == KfTwoAndRest || f == KfNotches || f == KfTakenOver || (f >= KfHybrids && f <= KfLastHybrid && f != KfHybrids + 12 && f != KfHybrids + 25); }   // something keeps time in it
inline bool seanceElectronicForm(int f) { return (f >= SeanceElectronicForms && f < SeanceWrittenForms) || f == KfLatch || f == KfCarrier || f == KfStandingTone || f == KfSixteenSteps || (f >= KfOtherLight && f <= KfTwoMachines) || f == KfCarved || f == KfOneWire || f == KfFilledInterval; }
inline bool seanceFoundForm(int f) { return f >= KfFound && f <= KfLastFound; }   // places, voices and things out of the store (seance_found.hpp)
bool seanceGuestForm(int f);      // among its recordings a found sound may now and then be
bool seanceFormThere(int form);   // what it is for is here; of a found form: every sound it cannot do without
const char *seanceFormName(int);
enum SeancePart : int { KpSource, KpDrift, KpCalls, KpGather, KpCrest, KpBare, KpTalk, KpGrain, KpToll, KpPlace, KpMass, KpDust,
  KpInside, KpCluster, KpChorale, KpShards, KpVoid, KpHalo, KpTides, KpMirror, KpSignals, KpStatic, KpRupture, KpSolo, KpDepths, KpAir,
  // processes (seance_more.cpp): any piece can have them
  KpCanon, KpBreaths, KpSums, KpWearing, KpOneNote, KpCrossing, KpShadows, KpTable, KpSheaves, KpGlass, KpPush, KpStates, KpWindows, KpField, KpCuts, KpCreature, KpGolden,
  // .. and those that go on with what the piece has had: its first words, its walkers, its generations
  KpWords, KpTurning, KpWordsAgain, KpApart, KpMeeting, KpCrowds, KpNearlyNone, KpMost, KpLine, KpBell, KpDissolved, KpLowTone, KpStrokes, KpUndone, KpNoCause, KpRang, KpRoom, KpKin, KpSibling, KpNerves, KpMatter, KpMatterAgain,
  // of written pieces; those from KpFills to KpWeave and from KpFigure to KpTorrent have a pulse, and last a whole number of its rounds (SeanceSection::dark says how long one is)
  KpVoices, KpHome, KpAlone, KpTogether, KpSpoken, KpCall, KpAnswer, KpLight, KpSong, KpOwnTime, KpAfar, KpNear, KpPlain, KpUneasy, KpBirds, KpFloor, KpQuestion, KpDrops, KpLeaving,
  KpFills, KpInsideIt, KpOtherHands, KpFewer, KpWaves, KpArch, KpFast, KpSlow, KpGathers, KpTag, KpRows, KpWeave,
  KpRefrain, KpStars, KpMachine, KpMiddle,
  KpFigure, KpShift, KpLonger, KpSentence, KpWheel, KpGround, KpCalm, KpTorrent,
  KpStudied, SeanceParts = KpStudied + 427 };   // (likewise only added to. From KpStudied on the sections of studies, by name: seance_studies.inc)
const char *seancePartName(int);
inline bool seanceProcess(int part) { return part >= KpCanon; }
// It has much presence: only these four play one, a section or two each, and nothing else draws one. By hand it may be chosen anywhere
inline bool seanceHarpsichordForm(int f) { return f == KfCellAndTag || f == KfCadence || f == KfMirrors || f == KfGroundPiece; }
bool seanceHarpsichord(int set);   // a pack of harpsichords
bool seanceNoted(int set);         // recordings of notes, or a pack of them: a study's lines can be played by it
inline bool seancePulsed(int part) { return (part >= KpFills && part <= KpWeave) || (part >= KpFigure && part <= KpTorrent); }
enum SeanceJoin : int { KjOver, KjStrike, KjCut, KjSilence };   // how a section gives way to the next. All of them overlap:
                                                                  // OVER: the next one's bed comes up slowly as this one's goes. STRIKE: it gathers, and one stroke sends it into the next.
                                                                  // CUT: a cover ends, and what lay under it is the next. SILENCE: it thins to a thread, out of which the next one comes
struct SeanceSection {
  int part = KpDrift, join = KjOver; float seconds = 45, near = 0, far = 1, from = -6, to = -6, dark = 2000, light = 2000; int lead = 0; uint32_t seed = 1;   // near .. far: distance from the source; from .. to: dB; dark .. light: Hz; lead: which engine
  bool operator==(const SeanceSection &o) const { return part == o.part && join == o.join && seconds == o.seconds && near == o.near && far == o.far && from == o.from && to == o.to && dark == o.dark && light == o.light && lead == o.lead && seed == o.seed; }
};
// How a whole piece is handled, whatever its form: what it does with a recording, how much is played by engines, how near, how loud.
enum SeanceManner : int { MnAcousmatic, MnConcrete, MnSpectral, MnStudio, MnLowercase, MnNoise, MnChamber, MnDeep, MnTape, SeanceManners };   // ACOUSMATIC: all pieces up to build 278
const char *seanceMannerName(int);
// What a piece does once and nobody expects: a HOLE (all of it stops), a FREEZE (one instant held, alone), a FLASH (close, dry, over at once),
// an INTRUDER (another part of the piece breaks in), a FALL (what sounds next is an octave down and dark), a CLEARING (one source alone), a RUSH into nothing
enum SeanceTurnKind : int { TnHole, TnFreeze, TnFlash, TnIntruder, TnFall, TnClearing, TnRush, SeanceTurnKinds };
struct SeanceTurn { int kind = TnHole, section = 1; float at = .5f; uint32_t seed = 1; bool operator==(const SeanceTurn &o) const { return kind == o.kind && section == o.section && at == o.at && seed == o.seed; } };
struct SeanceFoundRef { std::string id, slot, title, who; bool operator==(const SeanceFoundRef &o) const { return id == o.id && slot == o.slot; } };   // a sound of the store, and what the piece has it for
struct SeancePlan {
  int manner = MnAcousmatic; std::vector<SeanceTurn> turns;
  int form = KfArch; std::vector<int> sets; uint32_t seed = 1; std::vector<SeanceEngine> engines;   // sets: its instruments; they take turns, section by section
  std::vector<SeanceSection> sections;
  std::vector<SeanceEngine> voices;   // from build 287, in the forms with a process: the engines whose notes are its tones and passages (seance_voice.hpp), the first four its timbres at the beginning. None: a piece from before, or of another kind: plain tones and processes, as it always was
  bool shared = false;   // a written piece whose instruments were asked for by hand: its parts go round them, so that each is heard
  std::vector<SeanceFoundRef> found;   // a found form's sounds, or a guest. They may have gone since: then the page says which
  bool operator==(const SeancePlan &o) const { return found == o.found && shared == o.shared && voices == o.voices && manner == o.manner && turns == o.turns && form == o.form && sets == o.sets && seed == o.seed && engines == o.engines && sections == o.sections; }
  bool operator!=(const SeancePlan &o) const { return !(*this == o); }
};
SeancePlan seanceDraw(uint32_t seed, int form = -1, int set = -1, const std::vector<int> &lately = {});    // -1: any; a set given: that one alone; lately: engines (choices) that others are taken before
constexpr int SeanceMostVoices = 8, SeanceVoiceSets = 1 << 16, SeanceFoundSets = 1 << 17;           // a SeancePick's set from SeanceVoiceSets on: sounds of voice n; SeanceFoundSets: of the store, the plan's `found` in order
std::vector<std::string> seanceFoundMissing(const SeancePlan &);   // what a plan names and the store does not have; empty as long as the store has not been read
std::string seanceSetNames(const SeancePlan &, const char *between = " + ");
struct SeancePick { int set = 0, sound = 0; uint32_t seed = 0; bool operator==(const SeancePick &o) const { return set == o.set && sound == o.sound && seed == o.seed; } };   // seed: an electronic one's
std::vector<SeancePick> seancePicks(const SeancePlan &, int root = 0, int scale = 2);   // the sounds it is made of: all of one set, or some of each of several; a written piece's: those its notes need, in its key (seed: how many seconds of it)
std::shared_ptr<const SeanceSound> seanceLoad(const SeancePlan &, const SeancePick &, int root, int scale);   // decoded, or made: an electronic one takes its pitches from the piece (not on the audio thread)
uint16_t seanceChord(uint32_t seed, int scale);                       // a few notes of the key, the whole piece's; bit 0 the root
void seanceRedraw(SeancePlan &, int section, uint32_t seed);          // that section otherwise, its place in the form kept
struct SeanceSteer { float length = 1, density = .5f, distance = .5f, room = .35f, effects = .5f, complexity = .5f; bool operator==(const SeanceSteer &o) const { return length == o.length && density == o.density && distance == o.distance && room == o.room && effects == o.effects && complexity == o.complexity; } };   // only room is the hand's: the others are what a form is composed with (steered(), seance_more.cpp). complexity: how many layers at once; room: how much of the common ROOM is heard; effects: how often a sound is given one
float seanceSeconds(const SeanceSection &, const SeanceSteer &);

// ---- what a section is made of: the voices' orders, in time
enum SeanceEffect : int { SxNone, SxComb, SxFold, SxValve, SxCrush, SxShift, SxScatter, SxRing, SxTear, SxMirror, SeanceEffects };   // SCATTER: a few echoes at unequal distances. RING: multiplied by a tone. TEAR: holes torn in it, no two alike. MIRROR: its last moments, backwards
enum SeanceShape : int { ShScatter, ShGather, ShDisperse };   // how a gesture's events lie in time
enum SeanceVoice : int { KvTake, KvCloud, KvHold, KvRing, KvPhrase, KvWorld };
struct SeanceEvent {
  double at = 0; float seconds = 1; int voice = KvTake;
  int sound = 0, other = 0;                  // a recording of the set (from SeanceHeard on: what engine n has just played); RING: `other`'s partials
  int engine = 0;                            // PHRASE and WORLD
  float start = 0, end = 1;                  // where in the sound, 0 .. 1 (CLOUD and HOLD move from one to the other)
  float rate = 1;                            // fixed for the whole of it: nothing glides
  float gain = 0, pan = 0, in = .01f, out = .1f, curve = 1; // dB; fades in seconds; curve: over 1 the way in is late (a swell)
  float dark = 18000, light = 18000, thin = 20;    // its low-pass from one to the other; its high-pass
  float grain = .1f, many = 8;               // CLOUD, RING: a grain's seconds, grains a second
  float tones = 0, breath = 0;               // HOLD: only its strongest partials; only what is between them
  bool back = false, plain = false; uint32_t seed = 1; const char *say = "";   // plain: `rate` is what it is to be, whatever the piece's chord
  int shape = ShScatter;                     // PHRASE
  int fx = SxNone; float much = .5f;         // its effect
  float room = .15f;                         // what it sends to the ROOM
  bool bed = false, struck = false;          // what a section lies on; what the others answer
};
constexpr int SeanceHeard = 1000, SeanceMadeFrom = 500;   // sound: under SeanceMadeFrom one of the piece's, from there on one of the section's own
// A sound a section makes for itself: how long it is is known at once, the rest when it is wanted (not on the audio thread)
struct SeanceOwn { int frames = 0; const char *by = nullptr; float pitch = 0; std::function<std::shared_ptr<const SeanceSound>()> how; std::shared_ptr<const SeanceSound> get() { std::lock_guard<std::mutex> l(m); if (!got) got = how(); return got; } private: std::mutex m; std::shared_ptr<const SeanceSound> got; };
using SeanceOwns = std::vector<std::shared_ptr<SeanceOwn>>;
struct SeanceEntry { bool cold = false; int root = 0, scale = 2; };   // cold: nothing sounds that leads into the section, so it brings its own bed; root, scale: the key
std::vector<SeanceEvent> seanceCompose(const SeancePlan &, int section, const SeanceSteer &, const std::vector<std::shared_ptr<const SeanceSound>> &, SeanceEntry = {}, SeanceOwns *own = nullptr);   // in order of `at`, from the section's start; what begins in it may end in the next
std::vector<std::array<double, 2>> seanceHoles(const SeancePlan &, int section, const SeanceSteer &);   // where a section's surprises leave nothing sounding: from, to

// ---- the appliance
inline GranolaFx seanceFx() { GranolaFx x; x.delayLevel = x.reverbLevel = 0; return x; }   // the master effects, over the whole piece: nothing of them until the performer asks
inline bool seanceFxHeard(const GranolaFx &x) { return x.compOn || x.delayLevel > 0 || x.reverbLevel > 0; }
enum SeanceStage : int { SgNone, SgSounds, SgEngines };   // from PLAY to the first sound: what it is at
// What the hand asks of the next piece: FUNC + A held draws one within it, and CONTINUOUS does. ANY is left to the dice; NONE: that engine or
// instrument, and those after it, are not to be. A wish whose row is not shown (seanceRows) asks nothing.
enum SeanceFormKind : int { FkGestures, FkProcesses, FkElectronic, FkPulse, FkWritten, FkFound, SeanceFormKinds };
int seanceFormKind(int form); const char *seanceFormKindName(int);
struct SeanceWish {
  static constexpr int Any = -1, None = -2; int kind = Any, form = Any, manner = Any; std::array<int, SeanceMostEngines> engine{Any, Any, Any}; std::array<int, SeanceMostSets> sounds{Any, Any, Any, Any};   // engine: choices (seanceEngineAt); sounds: sets
  bool operator==(const SeanceWish &o) const { return kind == o.kind && form == o.form && manner == o.manner && engine == o.engine && sounds == o.sounds; }
};
// What is being collected for pieces to come (seance_harvest.hpp). what, why: words that stay
struct SeanceCollecting { int forms = 0, sounds = 0; bool busy = false; float done = 0; const char *what = nullptr, *why = nullptr; };   // forms: so many of the found ones can be made; busy: it is fetching; what: for which slot; why: it is not (NO WI-FI, NO SD CARD ..)
struct SeanceState {
  SeancePlan plan; SeanceSteer steer; int root = 0, scale = 2; std::array<uint8_t, SeanceOuts> out{};   // out: each part's OUT, when the hand sets them
  bool dealt = true; uint32_t deal = 0;       // the parts share themselves out among the speakers there are; deal: which begins
  bool goesOn = false; std::shared_ptr<const SeancePlan> next;   // CONTINUOUS: when a piece has ended another one follows; next: which, drawn beforehand so that its sounds are there
  GranolaFx fx = seanceFx(); bool fxInFile = true;   // fxInFile: what is kept as a file has them in it
  SpeakerSettings speakers;                   // the session's: no snapshot holds it
  bool playing = false; SeanceWish wish;
  bool lifeblood = false;                     // Y was pressed: it plays through LIFEBLOOD (a seat has ORCHESTRA's)
  std::shared_ptr<const LifebloodState> network; bool bypass = false;   // a snapshot's
  float level = .8f; int section = 0;         // section: where the cursor is
  uint64_t revision = 1, born = 0; uint32_t skips = 0; int skipTo = 0;
  struct View { int section = 0; float at = 0, seconds = 1; bool ready = false, ended = false; int keeping = 0; std::array<const char *, 6> say{}, by{}, recipe{}; std::array<float, 6> meter{}; const char *engine = nullptr, *sounds = nullptr; std::array<float, 96> wave{}; float left = 0, right = 0;
    bool waiting = false; int stage = SgNone, loaded = 0, toLoad = 0; float waited = 0; } view;   // by, recipe: the engine and its recipe, of what is an engine's; engine, sounds: the one of them to be named; ended: it has just come to its end by itself; waiting: PLAY was pressed and nothing is heard yet; keeping: the performance: 1 it will be saved, 2 it is
  int settingsTab = 0, settingsField = 0, speakersField = 0;
  std::array<std::shared_ptr<const SeanceState>, SeanceSnapshots> snap{}; int snapSlot = 0, activeSnap = -1;
  int sessionSlot = 0, activeSession = -1, sessionRequest = 0; bool sessionNew = false; std::array<uint8_t, SeanceSessionSlots> sessionState{};
  std::vector<std::vector<int>> lately;       // the engines of the last three pieces drawn: the next has others, while there are any
  SeanceCollecting collecting; bool foundAsked = false;   // foundAsked: a found piece was asked for and could not be made: the page shows how far it is
  int keepRequest = 0;                        // 1: the performance as a file
};
constexpr uint32_t SeanceAccent = 0xd7c4ff; constexpr const char *SeanceName = "SEANCE";   // the only place its name is written for the screen
enum SeanceField : int { SnKind, SnForm, SnManner, SnEngine1, SnEngine2, SnEngine3, SnSounds1, SnSounds2, SnSounds3, SnSounds4, SnRoom, SnLevel, SnRoot, SnScale, SnGoesOn, SnFx, SnInFile = SnFx + 17, SeanceFields };
enum SeanceTab : int { StPiece, StSounds, StPlay, StFx, StSpeakers, SeanceTabs };
constexpr int SeanceTabFrom[SeanceTabs + 1] = {SnKind, SnSounds1, SnLevel, SnFx, SeanceFields, SeanceFields};
struct SeanceFxPlace { int tab, field; };   // FX: REVERB, DELAY, COMPRESSOR, each with its LEVEL or ON first, as GranolaFx knows them
constexpr SeanceFxPlace seanceFxPlace(int f) { const int k = f - SnFx; return k < 6 ? SeanceFxPlace{GtReverb, k ? k - 1 : 5} : k < 10 ? SeanceFxPlace{GtDelay, k > 6 ? k - 7 : 3} : SeanceFxPlace{GtCompressor, k - 10}; }
// SPEAKERS is all there is about where things come out: first AUTO, then an OUT each for SOUNDS and the engines there are, then every appliance's own page (speakers.hpp)
// In a seat of ORCHESTRA it is in the session's key, and comes out where its strip says: ROOT, SCALE, CONTINUOUS, FX and SPEAKERS are not shown.
inline int seanceTabs(bool seated) { return seated ? StFx : SeanceTabs; }
inline bool seanceWished(int field) { return field >= SnKind && field <= SnSounds4; }   // asked of the next piece; every other one is heard in this one
bool seanceFormUses(int form, int field);            // that setting changes something in such a piece (seance_uses.inc; tests/seance_tests.cpp hears whether it is so)
bool seanceFormGestures(int form);                   // engines play gestures in it; else only its tones and passages
bool seanceWishShown(const SeanceWish &, int field);
std::vector<int> seanceRows(const SeanceState &, int tab, bool seated = false);   // the fields a tab shows, from the top: none that does nothing
bool seanceWishStep(SeanceWish &, int field, int dx, bool far); void seanceWishAgree(SeanceWish &);
SeancePlan seanceWithin(const SeanceWish &, uint32_t seed, const std::vector<int> &lately = {});   // no sections: a found piece was asked for, and what it needs is not there
const char *seanceFieldName(int); std::string seanceFieldText(const SeanceState &, int field); float seanceFieldBar(const SeanceState &, int field);   // -1: no bar
SeancePlan seanceFresh(SeanceState &, uint32_t seed, bool within = false);   // another piece, with other engines than the last ones; within: what is asked of it (no sections, as above: nothing was drawn)
void seanceBlank(SeanceState &, uint32_t seed);      // a new piece, stopped
void seanceVary(SeancePlan &, uint32_t seed);        // its engines' sounds and some of its sections otherwise
// The speakers there are, as OUTs: every pair both of whose channels some output plays, and every single channel without its other half. One at least
std::vector<int> seancePlaces(uint16_t present);
inline int seanceSpeakerOutputs(const SpeakerMap &m) { return int(m.outputs.size()) + m.bluetooth; }   // the outputs' fields: ALIGN only where a Bluetooth speaker plays
inline int seanceSpeakerParts(const SeanceState &s, uint16_t present) { return seancePlaces(present).size() < 2 ? 0 : 2 + int(s.plan.engines.size()); }   // SPEAKERS: AUTO, SOUNDS and the engines, where there is a choice of places at all
uint8_t seancePartOut(const SeanceState &, int part, uint16_t present);   // where a part comes out now: 0 SOUNDS, 1 .. the engines
std::array<uint8_t, SeanceLanes> seanceLaneOuts(const SeanceState &, uint16_t present);
bool seanceNext(SeanceState &);                      // CONTINUOUS: the next piece in place of this one, from its beginning, everything else as the hand left it
void seanceTake(SeanceState &, const SeanceState &); // all that a snapshot or an undo brings back
std::shared_ptr<SeanceState> seanceStore(const SeanceState &);
bool saveSeance(const SeanceState &, const std::string &root, int slot, std::string &why);
bool loadSeance(SeanceState &, const std::string &root, int slot, std::string &why);
bool saveSeanceNetwork(const LifebloodSession &, const std::string &root, int slot, std::string &why);   // its LIFEBLOOD, beside the session
bool loadSeanceNetwork(LifebloodSession &, const std::string &root, int slot, std::string &why);          // (none there: a blank one)
std::array<uint8_t, SeanceSessionSlots> scanSeance(const std::string &root);
} // namespace amalthea
