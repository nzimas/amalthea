#pragma once
// ARSONIST's generators (docs/ARSONIST.md, "Genre rules"): the song, its riffs and every track's part, drawn per
// STYLE. A riff's skeleton (key, mode, chords, feel, tempo) comes first; each track then realises it in its engine:
// guitars fingered on a real six-string (playable shapes, open-string drones), bass on a five-string, drums by feel,
// the synths as pads, arpeggios, melodies, drones or stabs. Everything is drawn from seeds: the same seed, the same
// music.
#include "arsonist.hpp"
#include <string>
#include <vector>
namespace amalthea {

// How the drums carry a riff (and what the guitars do with it).
// (Saved by number: append only.) SLUDGE a swung crawl, DIRGE funeral doom, SPIRAL psychedelic black metal's
// rolling toms, MOTORIK the krautrock pulse, SWELL atmospheric black metal's lift, STOMP and MACHINE industrial.
// DRIFT (build 148): space rock's floating groove.
// (build 154) Post-metal: MATH (an odd metre, its groups accented), POLY (a riff cycling against the bar: a polymetre,
// the drums' polyrhythm over it), CREST (the crushing peak), TRIBAL (the toms' groove), BUILD (the crescendo).
// Post-punk: DRIVE (the hats' sixteenths, the kick on the beats), TOMS (the floor toms for the snare), COLD (the drum
// machine's eighths).
enum ArsFeel : int { AfBlast, AfHammer, AfSkank, AfPunk, AfDoubleBass, AfHalf, AfDoom, AfWaltz, AfGallop, AfIntro,
                     AfSludge, AfDirge, AfSpiral, AfMotorik, AfSwell, AfStomp, AfMachine, AfDrift,
                     AfMath, AfPoly, AfCrest, AfTribal, AfBuild, AfDrive, AfToms, AfCold, ArsFeels };
const char *arsonistFeelName(int feel);
// The TYPE list as the SONG shows it, grouped by genre (black metal, atmospheric and psychedelic, sludge and doom,
// industrial, the intro): the type d places after `feel`.
int arsNextFeel(int feel, int d);
bool arsIndustrial(int feel);   // STOMP, MACHINE: the machine's feels
// VAP's recipes (arsonist_synth.cpp): a name and a role (what part it plays).
enum ArsVapRole : int { AvBass, AvArp, AvLead, AvPad, AvNoise };   // (NOISE: industrial's quirks, build 149)
int arsVapRecipes();
const char *arsVapRecipeName(int recipe);
int arsVapRecipeRole(int recipe);
bool arsInScale(int root, int scale, int pitch);   // pitch's class in the key (scale: core.hpp's)
// The written root (MIDI, E standard, 40 .. 51) that sounds as the key's root in the session's tuning.
int arsWrittenRoot(const ArsonistState &);
// The KEY set (ROOT, SCALE): every drawn part moved into it, the riffs kept (notes moved by the root's step and
// snapped onto the scale, guitars and bass refingered).
void arsSetKey(ArsonistState &, int root, int scale);
// A random KEY that suits the style's genre (X held on the KEY tab; a blank session).
void arsRandomKey(ArsonistState &, uint32_t seed);
// The band for the style: eight members drawn from its genre's lineups (some OFF), their sounds and mix (GENRE,
// STYLE; a blank session; SHIFT + X held on the SONG).
void arsDrawBand(ArsonistState &, uint32_t seed);
// The style changed: the band re-voiced for it and every part redrawn in its type (the song's parts, their order,
// tempi and lineups kept).
void arsRestyle(ArsonistState &, uint32_t seed);

// The whole song: a key, three to seven riffs, the arrangement, every part (the tracks' engines are kept; their
// sounds are drawn too when `sounds`).
void arsDrawSong(ArsonistState &, uint32_t seed, bool sounds = true);
// A riff anew (its skeleton and every part), or only its parts over the skeleton it has (keepSkeleton).
void arsDrawRiff(ArsonistState &, int riff, uint32_t seed, bool keepSkeleton = false);
// One track's part in a riff anew, in its engine, over the riff's skeleton (X held). Never the same notes twice.
void arsDrawPart(ArsonistState &, int riff, int track, uint32_t seed);
// A variation of a track's part: the same kind of part, moved (FUNC + X): for guitars a few chords re-voiced, picks
// turned to mutes or rests, a fill; for drums cymbals and kicks moved and a new fill.
void arsVaryPart(ArsonistState &, int riff, int track, uint32_t seed);
// A track's part anew as ANY kind it can play, whatever the part's type (BAND: SHIFT + B held): drums any feel, at
// the speed nearest that feel's own tempo (a blast at 2x over a slow intro: the drums' tempo, the rest kept);
// guitars, bass and synths any of their kinds over the part's chords. The member is brought in to the part.
void arsDrawAnyPart(ArsonistState &, int riff, int track, uint32_t seed);
// A member, whatever its engine, in ARSONIST by itself or in a seat: a GENRE and STYLE of its own, and its PART (drums: a
// feel, ArsFeel; the others: a kind of part, ArsPartKind). One set of controls for them all.
int arsMemberPart(const ArsonistState &, int riff, int track);
std::vector<int> arsMemberParts(const ArsonistState &, int riff, int track);   // what PART steps through (a part that answers a rhythm guitar only when one plays)
// Its part drawn in a style and a PART (the member's style set). False: nothing to play there, all left as it was.
bool arsMemberIn(ArsonistState &, int riff, int track, int style, int part, uint32_t seed);
// X held: any genre and style, a part from that style's recipe, a sound for it (`sound` false: the sound it has).
bool arsMemberAnew(ArsonistState &, int riff, int track, uint32_t seed, bool sound = true);
bool arsMemberAnyPart(ArsonistState &, int riff, int track, uint32_t seed);   // SHIFT + A held: another PART, its genre and style kept
bool arsMemberPattern(ArsonistState &, int riff, int track, uint32_t seed);   // SHIFT + X held: new notes in its genre, style and PART
constexpr int ArsMemberKnobs = 3;   // GENRE, STYLE, PART (LEFT / RIGHT: the next, the part drawn anew in it)
const char *arsMemberKnobName(int k);
std::string arsMemberKnobText(const ArsonistState &, int riff, int track, int k);
bool arsMemberKnobStep(ArsonistState &, int riff, int track, int k, int d, uint32_t seed);
// The TRACK page's panels: the first starts with those knobs. A guitar's or bass's are a panel of their own,
// RIFF, before the pedals (unit -1 of its rig); the others' come before the KIT's, the VOICE's or the SECTION's.
int arsPanelUnit(const ArsTrack &, int panel);   // the rig unit (arsUnits) a panel is, -1 RIFF
int arsPanels(const ArsTrack &);
inline int arsPanelLead(const ArsTrack &t, int panel) { return panel == 0 && t.engine != AeOff ? ArsMemberKnobs : 0; }
std::string arsPartText(const ArsPart &);   // its name, and its speed when not the part's (BLAST 2X, DOOM HALF)
// A track's sound anew in its engine (SHIFT + X): a rig for a guitar or bass, a kit and its mix for drums, a family
// for OBRADOR and HIVE, a section for ORCHESTRA.
void arsDrawSound(ArsonistState &, int track, uint32_t seed);
void arsDrawGrains(ArsonistState &, int track, uint32_t seed);   // GRANULAR: the GRAINS panel drawn as the genre likes it
// A track's engine changed: its parts in every riff drawn in the new engine.
void arsSetEngine(ArsonistState &, int track, int engine, uint32_t seed);
// The arrangement anew over the riffs there are.
void arsDrawArrangement(ArsonistState &, uint32_t seed);
// A part's TYPE (its feel) chosen: the riff drawn anew in that feel, at the tempo proposed for it (SHIFT + UP / DOWN,
// X held on the SONG page). The tracks playing in it are kept (an intro: the drums and bass wait).
void arsDrawPartType(ArsonistState &, int riff, int feel, uint32_t seed);
int arsProposedTempo(const ArsonistState &, int feel, uint32_t seed);   // the song's pace, as the type plays
uint8_t arsDefaultLineup(const ArsonistState &, int feel, uint32_t seed = 0);   // every track; an intro without drums and bass (with a seed: now and then the drums, and the bass, in)
// The SONG's +: a NEW part (of `feel`, -1 one the style plays) inserted at row `at`, or a DUPLICATE of a row after it
// (its own riff, a copy). Both return the new row (-1: no room).
int arsAddPart(ArsonistState &, int at, int feel, uint32_t seed);
int arsDuplicatePart(ArsonistState &, int row);
// PASTE (build 155): the part at `row` becomes the one copied (its riff, TIMES and THEN); a riff other rows also play
// is left to them (the row gets a riff of its own). False: no free riff.
bool arsPastePart(ArsonistState &, int row, const ArsRiff &, const ArsSection &);
// CLEAR ALL (build 155): every part gone, the song one INTRO anew (as a blank session's); the band, sounds, key kept.
void arsClearSong(ArsonistState &, uint32_t seed);
void arsRemovePart(ArsonistState &, int row);   // (its riff freed when no other row plays it; never the last row)
std::string arsPartLabel(const ArsonistState &, int row);   // INTRO, BLAST, INTRO B ...
// The riff the screens and the gestures are about: the one playing (the loop's, looping), else the SONG's part chosen.
int arsRiffShown(const ArsonistState &);
// ANY (build 154): the style a member plays, and the styles ANY draws from (the genre's, or all).
int arsTrackStyle(const ArsonistState &, int track);
bool arsHasOwnStyle(const ArsonistState &, int track);   // (the session's STYLE ANY, or a GENRE or STYLE chosen for the member)
std::vector<int> arsStylePool(const ArsonistState &);
// SHIFT + X on a member under ANY: a new style for it (its sound then drawn in it).
void arsNewMemberStyle(ArsonistState &, int track, uint32_t seed);
std::string arsStyleTitle(const ArsonistState &);   // the style, or ANY (the genre's name when it is ANY within it)
std::string arsMeterName(const ArsRiff &);           // 4/4, 7/8 ...
// MANUAL (build 155): a snapshot's own part (the riff it loops); and what the audio plays for the song of snapshots
// at row `section`: every snapshot's own part in riff slot = its number, the plan as the song, the sound (members,
// style, tuning, key, DELAY and REVERB) of the row's snapshot. `held`: the row the sound waits for (-1 at once).
int arsSnapshotRiff(const ArsonistState &snapshot);
ArsonistState arsPerformance(const ArsonistState &, int section, int held);
bool arsManualSong(const ArsonistState &);   // MANUAL, on the arranger, with rows: the song of snapshots plays
// A blank session: a random style, its band, a random key, and a song of one part, an INTRO.
void arsBlank(ArsonistState &, uint32_t seed);
} // namespace amalthea
