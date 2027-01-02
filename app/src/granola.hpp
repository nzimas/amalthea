#pragma once
// GRANOLA, the sixth appliance (docs/GRANOLA.md): six granular tracks, each a cloud of grains drawn
// from a sample, with a tuned BODY (sympathetic strings in the session's key) that the cloud plays.
// The editor, the screens and the main loop share GranolaState; the audio has its own copy
// (granola_dsp.hpp), sent whenever the state changes.
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
#include "corpus.hpp"
#include "lilliput.h"
#include "weasel.h"
#include "holos.hpp"
#include "compressor.hpp"
#include "speakers.hpp"
#include "snapshot_bank.hpp"
#include "atomsmash.hpp"
#include "chown.hpp"
#include "testy.hpp"
#include "circuits.hpp"
#include "garden.hpp"
#include "audrey.hpp"
#include "lyra.hpp"
#include "humus.hpp"
#include "knossos.hpp"
#include "thrifty.hpp"
namespace amalthea {

constexpr int GranolaTracks = 6;
constexpr int GranolaLfos = 4;
// The track's parameters. Values are 0 .. 1. PITCH is last so older sessions' LFO targets keep
// their numbers.
enum GranolaParam : int { GPosition, GScan, GSize, GDensity, GSpray, GShape, GHarmony, GBody, GTone, GLevel, GPitch, GranolaParams };
// The track page shows ten cells (two rows of five). Two of them have a second parameter under
// SHIFT: SPRAY / WIDTH, BODY / TONE and LEVEL / PAN (PAN and WIDTH are track settings; the two
// constants stand for them).
// MANGLER (a SAMPLE track's other play mode, docs/GRANOLA.md): the sample cut, looped, turned and
// broken instead of granulated. Its parameters are numbered after the cloud's (one numbering for both,
// so a cell, a popup and an LFO destination can name either); PITCH and LEVEL are shared.
enum ManglerParam : int { MgPosition = GranolaParams, MgTravel, MgLength, MgSplice, MgGlitch, MgDirection, MgCrush, MgEcho, MgEchoTime, MgVoices, ManglerEnd };
constexpr int ManglerParams = int(ManglerEnd) - int(GranolaParams);
constexpr bool granolaIsMangler(int p) { return p >= MgPosition && p < ManglerEnd; }
// BALLSY (a SYNTH track's other play mode, docs/GRANOLA.md): a physics sequencer. Balls fly in a box whose
// walls are the key's notes; each hit plays the track's SYNTH live, through ECHO, HARMONY and SCATTER. The
// first nine are what an LFO may move (the MOD MATRIX's first nine on a BALLSY track); the rest are stepped.
enum BallsyParam : int { BySpeed = ManglerEnd, ByGravity, BySpin, ByChaos, ByLength, ByEcho, ByHarmony, ByScatter, ByBounce,
                         ByBalls, ByWalls, ByEchoTime, ByRange, BallsyEnd };
constexpr int BallsyParams = int(BallsyEnd) - int(ManglerEnd);
constexpr bool granolaIsBallsy(int p) { return p >= BySpeed && p < BallsyEnd; }
// FUGITIVE (a SYNTH track's third play mode, docs/GRANOLA.md): VASCULAR's fugue machine on one track. A subject (an
// arpeggio of a chord of the key, broken in a pattern) walked by up to four playheads at once, each its own way
// (DIRECTION, SPEED, an answer TRANSPOSEd in the key, OCTAVE) with its own ornaments (RATCHET, LOOP, ORNAMENT, ECHO).
// The first eight are the selected head's (HEAD: at() reaches that head's), the rest the subject's.
enum FugitiveParam : int { FgDirection = BallsyEnd, FgSpeed, FgTranspose, FgOctave, FgRatchet, FgLoop, FgOrnament, FgEcho,
                           FgHead, FgHeads, FgChord, FgPattern, FgRate, FgRoot, FgSpan, FgRegister, FgGate, FugitiveEnd };
constexpr int FugitiveHeads = 4, FugitiveHeadParams = int(FgHead) - int(FgDirection), FugitiveSubjectParams = int(FugitiveEnd) - int(FgHead);
constexpr bool granolaIsFugitive(int p) { return p >= FgDirection && p < FugitiveEnd; }
constexpr bool granolaIsFugitiveHead(int p) { return p >= FgDirection && p < FgHead; }
constexpr int FugitiveDirections = 4, FugitiveSpeeds = 8, FugitiveTransposes = 15, FugitiveOctaves = 5, FugitiveChords = 8,
              FugitivePatterns = 8, FugitiveRates = 6, FugitiveRoots = 7, FugitiveSpans = 3, FugitiveRegisters = 4;
constexpr int FugitiveSubjectMax = 32;   // the most notes a subject has (a ninth over three octaves, up and down)
// A stepped parameter's choice (0 .. count-1) and back: how many choices each has (0: continuous).
int granolaFugitiveSteps(int param);
constexpr int granolaFugitiveStep(float v, int count) { return count > 1 ? (int(v * float(count - 1) + .5f) < 0 ? 0 : int(v * float(count - 1) + .5f) > count - 1 ? count - 1 : int(v * float(count - 1) + .5f)) : 0; }
constexpr float granolaFugitiveValue(int step, int count) { return count > 1 ? float(step) / float(count - 1) : 0.f; }
constexpr int FugitiveUnison = 5;   // SPEED's step that is the subject's own pace
double granolaFugitiveSpeed(int step);          // x1/32 .. x4, halves and doubles only
int granolaFugitiveRateTicks(int step);         // RESOLUTION: 1/4 .. 1/32, in ticks (24 a beat)
float granolaFugitiveGate(float v);             // a note's share of its step: .1 .. 1
// The subject's notes as degrees of the key above its root, in the order they are played (their count returned).
int granolaFugitiveSubject(int chord, int pattern, int root, int span, int scaleSize, int8_t *out);
uint32_t granolaFugitiveColour(int head);
// BRICKLAYER (a SYNTH track's fourth play mode, docs/GRANOLA.md): a sequence laid a note at a time on a keyboard of the
// key's notes, spread over LENGTH steps as evenly as can be. All nine are what an LFO may move.
enum BricksParam : int { BrLength = FugitiveEnd, BrSpeed, BrRate, BrDirection, BrClimb, BrHarmony, BrVariation, BrStutter, BrGate, GranolaAllParams };
constexpr int BricksParams = int(GranolaAllParams) - int(FugitiveEnd), BricksMax = 32;   // (the most notes, and steps)
constexpr bool granolaIsBricks(int p) { return p >= BrLength && p < GranolaAllParams; }
struct BrickNote {   // a step of the scale and its octave: it follows the key
  int8_t step = 0, octave = 0;
  bool operator==(const BrickNote &o) const { return step == o.step && octave == o.octave; }
};
struct BrickPress { uint32_t serial = 0;int8_t degree = 0; };   // a note heard by hand (X): live, never saved
int granolaBricksSteps(int param);                               // a stepped one's choices (0: continuous)
int granolaBrickAt(int count, int length, int step);             // the note on a step (-1: none)
int granolaBrickDegree(BrickNote, int scaleSize);                // degrees above the key's root
int granolaBrickSemitones(int degree, int scale);                // and semitones
BrickNote granolaBrickOfKey(int degree, int scaleSize);
int granolaScaleSize(int scale);
// The page: the notes laid, the keyboard (two octaves and the root above them), the cells. UP and DOWN go round them.
enum BricksArea : uint8_t { BaKeys, BaCells, BaNotes };
constexpr int BricksKeyOctaves = 2;
// A track's play mode: the cloud, MANGLER (a SAMPLE track's), BALLSY, FUGITIVE or BRICKLAYER (a SYNTH track's), LILLIPUT, WEASEL, HOLOS or
// ATOMSMASH (their own SOURCEs).
// (A bool `mangler` passed where a mode is asked for reads as GRAINS or MANGLER.)
// (sessions keep locks by these numbers: append only)
enum GranolaPlay : int { PlayGrains, PlayMangler, PlayBallsy, PlayLilliput, PlayWeasel, PlayFugitive, PlayHolos, PlayAtom, PlayChown, PlayTesty, PlayCircuits, PlayGarden, PlayAudrey, PlayLyra, PlayHumus, PlayKnossos, PlayBricks, PlayLuna, PlayThrifty };
constexpr int BallsyMaxBalls = 8, BallsyWallShapes = 7, BallsyRanges = 4;   // WALLS: 3 .. 8 sides, then a circle
constexpr int granolaBallsyBalls(float v) { return 1 + int(v * (BallsyMaxBalls - 1) + .5f); }
constexpr int granolaBallsySides(float v) { return 3 + int(v * (BallsyWallShapes - 1) + .5f); }   // 9: the circle
constexpr int granolaBallsyRange(float v) { return 1 + int(v * (BallsyRanges - 1) + .5f); }        // octaves
constexpr int BallsyEchoTimes = 10;   // ECHO TIME: 1/16 .. 1 bar at the recipe's tempo
int granolaBallsyEchoStep(float v);
const char *granolaBallsyEchoName(int step);
double granolaBallsyEchoBeats(int step);
float granolaBallsySpeed(float v);     // boxes a second (the box: its circumradius 1)
float granolaBallsyGravity(float v);   // boxes a second, squared
float granolaBallsySpin(float v);      // turns a second, either way (0 at the centre)
float granolaBallsyBounce(float v);    // what a hit keeps of the ball's speed across the wall: 0.4 .. 1
float granolaBallsyLength(float v);    // a hit's note, seconds
enum ManglerDirection : int { MdForward, MdReverse, MdPingPong, MdScatter, ManglerDirections };
constexpr int granolaMangleDirection(float v) { return v < .167f ? MdForward : v < .5f ? MdReverse : v < .833f ? MdPingPong : MdScatter; }
constexpr int granolaMangleVoices(float v) { return v < .25f ? 1 : v < .75f ? 2 : 3; }
constexpr int granolaManglePieces(float v) { return v < .02f ? 1 : 1 + int(v * 15 + .5f); }
float granolaMangleLengthSeconds(float v);   // 5 ms .. 20 s (never more than the sample), in steps
float granolaMangleTravel(float v);          // the loop's move each pass, in loop lengths: -1 .. 1
float granolaMangleEchoSeconds(float v);     // 20 ms .. 2 s, in steps
constexpr int GranolaCells = 10, GranolaPanCell = -1, GranolaWidthCell = -3;
// OCTAVE (SHIFT + UP / DOWN on the track page, any mode): the whole track an octave up or down, at once.
constexpr int GranolaOctaveCell = -4, GranolaOctaves = 3;   // (the popup's) and the reach, -3 .. +3
constexpr int granolaCellParam(int cell, int play = PlayGrains) {
  constexpr int order[GranolaCells] = {GPosition, GScan, GSize, GDensity, GSpray, GShape, GHarmony, GBody, GPitch, GLevel};
  constexpr int mangle[GranolaCells] = {MgPosition, MgTravel, MgLength, MgSplice, MgGlitch, MgDirection, MgCrush, MgEcho, GPitch, GLevel};
  // BALLSY: the box above (BALLS, SPEED, GRAVITY, SPIN, CHAOS), the notes below (LENGTH, ECHO, HARMONY, SCATTER, LEVEL)
  constexpr int balls[GranolaCells] = {ByBalls, BySpeed, ByGravity, BySpin, ByChaos, ByLength, ByEcho, ByHarmony, ByScatter, GLevel};
  // FUGITIVE: the selected head (HEAD) and how it walks (DIRECTION, SPEED, TRANSPOSE, OCTAVE), what it adds (RATCHET,
  // LOOP, ORNAMENT, ECHO), LEVEL. SHIFT on them: the subject (HEADS, CHORD, RESOLUTION, BROKEN, ROOT, SPAN, REGISTER, GATE).
  constexpr int fugue[GranolaCells] = {FgHead, FgDirection, FgSpeed, FgTranspose, FgOctave, FgRatchet, FgLoop, FgOrnament, FgEcho, GLevel};
  // BRICKLAYER: the steps above, what each note becomes below
  constexpr int brick[GranolaCells] = {BrLength, BrSpeed, BrRate, BrDirection, BrClimb, BrHarmony, BrVariation, BrStutter, BrGate, GLevel};
  if (cell < 0 || cell >= GranolaCells) cell = 0;
  return play == PlayBricks ? brick[cell] : play == PlayFugitive ? fugue[cell] : play == PlayBallsy ? balls[cell] : play == PlayMangler ? mangle[cell] : order[cell];
}
// The cell a parameter sits in (in any mode's order: a track of another mode keeps the place).
constexpr int granolaCellOf(int param) {
  for (int k = 0; k < GranolaCells; ++k)
    if (granolaCellParam(k) == param || granolaCellParam(k, PlayMangler) == param || granolaCellParam(k, PlayBallsy) == param || granolaCellParam(k, PlayFugitive) == param || granolaCellParam(k, PlayBricks) == param) return k;
  return 0;
}
// What a cell edits and shows with SHIFT held (`param` is the cell's own parameter).
constexpr int granolaShifted(int param, bool shift, int play = PlayGrains) {
  return !shift ? param : param == GBody ? int(GTone) : param == GLevel ? GranolaPanCell : param == GSpray ? GranolaWidthCell
       : param == MgEcho ? int(MgEchoTime) : (play == PlayMangler && param == GPitch) ? int(MgVoices)
       : param == ByBalls ? int(ByWalls) : param == ByGravity ? int(ByBounce) : param == ByEcho ? int(ByEchoTime) : param == ByScatter ? int(ByRange)
       : param == FgHead ? int(FgHeads) : param == FgDirection ? int(FgChord) : param == FgSpeed ? int(FgRate) : param == FgTranspose ? int(FgPattern)
       : param == FgOctave ? int(FgRoot) : param == FgRatchet ? int(FgSpan) : param == FgLoop ? int(FgRegister) : param == FgOrnament ? int(FgGate) : param;
}
int granolaPitchSemitones(float value);   // PITCH: -24 .. 24 semitones, 0 at the centre
constexpr float granolaPitchStep = 1.f / 48;
const char *granolaParamName(int);
std::string granolaParamValue(int param, float value);   // as the popup shows it ("120 MS", "x0.5 >")
float granolaParamDefault(int);
// What an LFO may move: every parameter but LEVEL and PITCH (and MANGLER's VOICES).
constexpr bool granolaLfoTarget(int p) { return (p >= 0 && p < GLevel) || (p >= MgPosition && p <= MgEchoTime) || (p >= BySpeed && p <= ByBounce) || (p >= FgDirection && p <= FgEcho) || p == FgGate || granolaIsBricks(p); }

// TRACK SETTINGS (B): the rows, top to bottom. SOURCE: SAMPLE or SYNTH; the next row opens the picker
// or the SYNTH page.
// MODE: GRAINS or MANGLER (only for a SAMPLE track; a SYNTH track skips the row).
// MANGLER's ranges (a MANGLER track's TRACK SETTINGS), per track. MIN LOOP: nothing MANGLER
// repeats or splices is shorter (a GLITCH stutter or stick, a SPLICE piece, the loop itself), so micro loops
// never shrink to a buzz. A step of the table below; 6 (50 ms) unless set.
constexpr int GranolaMinLoopSteps = 17, GranolaMinLoopDefault = 6;
float granolaMinLoopSeconds(int step);
// What MANGLER plays with MIN LOOP applied: the loop's seconds (LENGTH, never under MIN LOOP, never over
// the sample: 0 for none) and its pieces (SPLICE's, never shorter than MIN LOOP).
double granolaMangleLoopSeconds(float length, float minLoop, double sampleSeconds);
int granolaManglePiecesFit(float splice, float length, float minLoop, double sampleSeconds);
enum GranolaSetting : int { GsSource, GsSample, GsMode, GsTune, GsFine, GsPan, GsWidth, GsRing, GsFilter, GsCutoff, GsResonance, GsDelay, GsReverb, GsMinLoop, GsEngine, GsFadeIn, GsFadeOut, GsTape, GsOut, GsInputA, GsInputB, GsLevel, GsTape2, GsFamily, GsCreature, GsCurate, GsPartA, GsPartB, GsPartC, GranolaSettings };   // (GsTape2: a HUMUS track's SAMPLE 2; GsCreature on: CORPUS's)
// TRACK SETTINGS' tabs (SHIFT + F1 / F2): SOURCE (SOURCE, ENGINE, SAMPLE or SYNTH, MODE, MIN LOOP), TONE
// (TUNE, FINE, RING, the filter), MIX (PAN, WIDTH, the sends, OUT), FADE (FADE IN, FADE OUT).
// CORPUS has one more, PARENTS (what each part came from, and its lock).
enum GranolaTrackTab : int { TtSource, TtTone, TtMix, TtFade, TtParents, GranolaTrackTabs };
bool granolaHasTab(const struct GranolaTrackState &, int tab);
void granolaFitSetting(struct GranolaState &);   // the row chosen is CORPUS's and the track shown has it not: the first of its own
int granolaSettingTab(int setting);
const char *granolaTrackTabName(int tab);
// FADE IN / FADE OUT: how long a track takes to rise when PLAY starts it and to fall when PLAY stops it
// (a step of this table: 0, the old immediate start and stop, up to a minute).
constexpr int GranolaFadeSteps = 23;
float granolaFadeSeconds(int step);
std::string granolaFadeText(int step);
// The rows a track's TRACK SETTINGS shows, in order (its count returned): a SYNTH track has its ENGINE
// (HYBRID or RINGS) in place of MODE, before the recipe; a MANGLER track has its ranges (MIN LOOP)
// after MODE and no RING (the cloud's BODY).
int granolaSettingRows(const struct GranolaTrackState &, std::array<int, GranolaSettings> &rows);
int granolaSettingRows(const struct GranolaTrackState &, int tab, std::array<int, GranolaSettings> &rows);   // one tab's
const char *granolaSettingName(int);
// The track's multimode resonant filter (after TONE, before LEVEL).
enum GranolaFilterMode : int { GfOff, GfLowPass, GfHighPass, GfBandPass, GfNotch, GranolaFilterModes };
const char *granolaFilterName(int);
float granolaCutoffHz(float v);           // 20 Hz .. 20 kHz
std::string granolaCutoffText(float v);

// LFO shapes; OFF is a cleared LFO.
enum GranolaLfoShape : uint8_t { GLfoOff, GLfoSine, GLfoTriangle, GLfoRampUp, GLfoRampDown, GLfoSquare, GLfoHold, GLfoDrift, GranolaLfoShapes };
const char *granolaLfoShapeName(int);
struct GranolaLfo {
  uint8_t shape = GLfoOff;
  float rate = 0.2f;     // Hz
  float phase = 0;       // starting phase (0 .. 1)
};
// The MOD MATRIX's destinations: the cloud's parameters (never LEVEL or PITCH), then PAN, WIDTH, the
// filter and the sends. The first nine are the GranolaParam of the same number; on a MANGLER track they
// are MANGLER's first nine (POSITION .. ECHO TIME) instead.
enum GranolaDest : int { GdPosition, GdScan, GdSize, GdDensity, GdSpray, GdShape, GdHarmony, GdBody, GdTone,
                         GdPan, GdWidth, GdCutoff, GdResonance, GdDelay, GdReverb, GranolaDests };
const char *granolaDestName(int, int play = PlayGrains);
// On a FUGITIVE track the first nine move every head at once: GATE, RATCHET, LOOP, ORNAMENT, ECHO, SPEED, TRANSPOSE,
// OCTAVE, DIRECTION (the stepped ones a step at a time).
constexpr int granolaFugitiveDest(int d) {
  constexpr int p[9] = {FgGate, FgRatchet, FgLoop, FgOrnament, FgEcho, FgSpeed, FgTranspose, FgOctave, FgDirection};
  return d >= 0 && d < 9 ? p[d] : -1;
}
constexpr int granolaDestOfParam(int p) {
  if (p >= GPosition && p <= GTone) return p;
  if (p >= MgPosition && p <= MgEchoTime) return p - MgPosition;
  if (p >= BySpeed && p <= ByBounce) return p - BySpeed;
  if (granolaIsBricks(p)) return p - BrLength;
  for (int d = 0; d < 9; ++d) if (granolaFugitiveDest(d) == p) return d;
  return -1;
}
constexpr int granolaParamOfDest(int d, int play) {
  return d >= 0 && d <= GdTone && play != PlayLilliput && play != PlayWeasel && play != PlayHolos && play != PlayAtom && play != PlayChown && play != PlayTesty && play != PlayCircuits && play != PlayGarden && play != PlayAudrey && play != PlayLyra && play != PlayHumus && play != PlayKnossos && play != PlayLuna && play != PlayThrifty
       ? (play == PlayBricks ? BrLength + d : play == PlayFugitive ? granolaFugitiveDest(d) : play == PlayBallsy ? BySpeed + d : play == PlayMangler ? MgPosition + d : d) : -1;
}
// Each cell: how far an LFO moves a destination, -100 .. 100 (% of half its travel, each way).
using GranolaMatrix = std::array<std::array<int8_t, GranolaLfos>, GranolaDests>;
std::string granolaRateText(float hz);
constexpr float GranolaRateMin = 0.03f, GranolaRateMax = 4.5f;

// ---- the LILLIPUT source (granola_lilliput.cpp; the engine: lilliput.h): Lilliput's no-input mixer, eight
// channels in one track. Its track page: a rack of four channels each side (SHIFT + the cross chooses one), the
// selected channel's ten cells beneath. X held draws the channel anew, SHIFT + X held the whole patch. On a
// LILLIPUT track the MOD MATRIX's first nine destinations move every channel at once (Lilliput's MACRO ALL).
enum GranolaLilCell : int { LcInput, LcGain, LcLimit, LcFreq, LcMid, LcProtect, LcSend1, LcSend2, LcLevel, LcPan, GranolaLilCells };
constexpr int GranolaLilShown = -5;   // the value popup's: the selected channel's cell (g.lilCell)
const char *granolaLilCellName(int cell);
std::string granolaLilCellValue(const lil_ch_t &, int cell);
float granolaLilCellBar(const lil_ch_t &, int cell);       // 0 .. 1 (PAN: .5 the centre)
bool granolaLilCellCentred(const lil_ch_t &, int cell);   // its bar grows from the middle (PAN; MID on a peak)
// One click of LEFT / RIGHT on a cell of channel c (INPUT never feeds a channel itself).
void granolaLilCellStep(lil_ch_t &, int cell, int dir, int channel);
// The MOD MATRIX destination that moves a cell on every channel (-1: none).
int granolaLilDestOfCell(int cell);
constexpr int GranolaLilDests = LIL_MACROS;   // GdPosition .. GdTone: LIL_MAC_GAIN .. LIL_MAC_FOLD

// ---- the WEASEL source (granola_weasel.cpp; the engine: weasel.h): a West Coast voice, eight modules always
// connected, and a pin matrix. Its track page: the modules (SHIFT + the cross chooses one), the chosen module's
// cells beneath (UP / DOWN, LEFT / RIGHT). ENTER: the PATCH, one source at a time (SHIFT + LEFT / RIGHT) and its
// twelve destinations (UP / DOWN, LEFT / RIGHT the amount). X held draws the module (in the PATCH: the pins)
// anew, SHIFT + X held the whole patch. TAPE (TRACK SETTINGS) is the sample its REELS read. On a WEASEL track
// the MOD MATRIX's first nine destinations are its macros (TIMBRE .. SMEAR).
constexpr int GranolaWslShown = -6;      // the value popup's: the chosen module's cell (or the PATCH's pin)
constexpr int GranolaWslDests = WSL_MACROS;
void granolaWslStep(wsl_patch_t &, int param, int dir);   // one click of LEFT / RIGHT on a parameter
float granolaWslBar(const wsl_patch_t &, int param);     // 0 .. 1
std::string granolaWslValue(const wsl_patch_t &, int param);
int granolaWslDestOfParam(int param);                     // the MOD MATRIX destination that moves it (-1: none)
uint32_t granolaWslColour(int module);

// ---- the HOLOS source (granola_holos.cpp; the engine: holos.hpp): a whole synthesizer drawn from the pieces of
// every engine, as a two-row rack. Its track page: one row of the rack (SHIFT + UP / DOWN the other), the chosen
// module (SHIFT + LEFT / RIGHT), its knobs as cells beneath (UP / DOWN, LEFT / RIGHT). X held: the module's values
// drawn anew; ENTER: another module of its kind in its place; SHIFT + X held: a whole new synthesizer. On a HOLOS
// track the MOD MATRIX's first nine destinations are its MACROS.
constexpr int GranolaHolosShown = -7;   // the value popup's: the chosen module's knob
constexpr int GranolaHolosDests = HolosMacros;
int granolaHolosRowUnits(const HolosPatch &, int row, int *list);   // the panels of a row, left to right (units, MACROS, SCOPE)
int granolaHolosRow(int panel);                                      // the row a panel sits in
std::string granolaHolosValue(const HolosPatch &, int unit, int param);
int granolaHolosDestOfParam(const HolosPatch &, int unit, int param);   // the MOD MATRIX destination that moves it (-1: none)

// ---- the ATOMSMASH source (granola_atomsmash.cpp; the engine: atomsmash.hpp): our recreation of one channel of IMAL's
// GlitchScaper. Its track page: four panels (SHIFT + LEFT / RIGHT): SEQUENCE, SOUND, GLITCH and MAKE; UP / DOWN a cell,
// LEFT / RIGHT change it; on an envelope's cell LEFT / RIGHT move its change point and ENTER steps its shape. X held:
// a MAKE as the panel's (SEQUENCE: a sequence; SOUND and GLITCH: a tone; MAKE: both), GUIDED by the MAKE options;
// SHIFT + X held: both made RANDOM (a whole new patch); FUNC + X held: both made MINIMAL. RECIPE (TRACK SETTINGS): a
// factory preset's channel; TAPE: the sample LOOP and STREAM read. Every ATOMSMASH track runs on one clock at the
// session's TEMPO (PARLIAMENT's, in PARLIAMENT). On an ATOMSMASH track the MOD MATRIX's first nine are its macros.
enum GranolaAtomPanel : int { ApnSequence, ApnSound, ApnGlitch, ApnMake, GranolaAtomPanels };
constexpr int GranolaAtomEnv = 100, GranolaAtomOption = 200;   // a cell: an AtomValue, GranolaAtomEnv + envelope, GranolaAtomOption + option
constexpr int GranolaAtomShown = -8;    // the value popup's: the panel's cell
constexpr int GranolaAtomDests = AtomMacros;
const char *granolaAtomPanelName(int panel);
int granolaAtomCells(int panel, int *list);   // the panel's cells, in order (at most ten: two rows of five)
const char *granolaAtomCellName(int cell);
std::string granolaAtomCellText(const AtomPatch &, int cell);
float granolaAtomCellBar(const AtomPatch &, int cell);   // 0 .. 1
void granolaAtomStep(AtomPatch &, int cell, int dir);    // LEFT / RIGHT (an envelope: its change point)
bool granolaAtomShape(AtomPatch &, int cell, int dir);   // ENTER on an envelope's cell: its next shape (false: not an envelope)
int granolaAtomDestOfCell(int cell);                     // the MOD MATRIX destination that moves it (-1: none)
constexpr int GranolaBlankTempo = 76;   // a blank session's TEMPO
constexpr int GranolaTempoMin = 10, GranolaTempoMax = 300;   // (the TRACKER's reach)
// What ATOMSMASH plays at: PARLIAMENT's tempo when it hosts GRANOLA, else the session's TEMPO.
int granolaAtomTempo(const struct GranolaState &);

// ---- the CHOWN source (granola_chown.cpp; the engine: chown.hpp): our recreation of Stria's engine, one pad of grains
// (Stria's PAD 1). Its track page: the pad on top over its pitch grid (its cursor), the panel's cells beneath (SHIFT +
// LEFT / RIGHT a panel; UP / DOWN a cell, LEFT / RIGHT change it). X held: the cursor placed anew; SHIFT + X held: a
// whole new patch from any recipe; FUNC + X held: a variation in its recipe. RECIPE (TRACK SETTINGS): LEFT / RIGHT
// another family, ENTER another of the same. On the Brick Pro the left stick is the DJ filter and the right the
// modulator, as on every track; SHIFT + the left stick moves the cursor (the pad plays while it is pushed), SHIFT +
// its click HOLDs the pad. On a CHOWN track the MOD MATRIX's first nine are its macros.
enum GranolaChownPanel : int { CpnPad1, CpnGrid, CpnMotion, CpnPlay, CpnChop, CpnSync, CpnReverb, CpnDyn, GranolaChownPanels };
constexpr int GranolaChownShown = -9;   // the value popup's: the panel's cell
constexpr int GranolaChownDests = ChownMacros;
const char *granolaChownPanelName(int panel);
int granolaChownCells(const ChownPatch &, int panel, int *list);   // the panel's values, in order (at most ten)
int granolaChownDestOfValue(int value);   // the MOD MATRIX destination that moves it (-1: none)
bool granolaChownSwept(const ChownPatch &, int value);   // one of its own LFOs sweeps it

// ---- the TESTY source (granola_testy.cpp; the engine: testy.hpp): our recreation of Arguments. INPUT A (TRACK SETTINGS):
// OFF (TESTY is a generator), the track's SAMPLE, looped, or another TRACK as it plays, before its LEVEL (so the
// other may be turned down to nothing and still feed it). INPUT B: its own GENERATOR, the SAMPLE or a TRACK. Its track page: A, B and the
// result on top, the panel's cells beneath (SHIFT + LEFT / RIGHT a panel). X held: the panel drawn anew; SHIFT + X held: a
// whole new patch from any recipe that suits the inputs; FUNC + X held: a variation. On a TESTY track the MOD MATRIX's
// first nine are its macros. A track that feeds one that feeds it back does so a block (6 ms) late.
struct Editor;
enum GranolaTestyPanel : int { TpnArgument, TpnGenerator, TpnFilter, GranolaTestyPanels };
enum GranolaTestyInput : int { TinOff, TinSample, TinTrack, GranolaTestyInputs = TinTrack + GranolaTracks };   // TinTrack + k: track k
constexpr int GranolaTestyShown = -10;   // the value popup's: the panel's cell
constexpr int GranolaTestyDests = TestyMacros;
const char *granolaTestyPanelName(int panel);
int granolaTestyCells(const TestyPatch &, int panel, int *list);   // the panel's values, in order (at most eight)
int granolaTestyDestOfValue(int value);   // the MOD MATRIX destination that moves it (-1: none)
int granolaTestyInputs(const struct GranolaTrackState &);   // what is fed: 0 nothing, 1 A, 2 B too
int granolaTestyInputStep(const Editor &, int track, int input, int dir);   // the next that can be chosen (never itself)
std::string granolaTestyInputName(const Editor &, int input, bool b);       // "OFF", "GENERATOR", "SAMPLE", "TRACK 3"

// ---- the CIRCUITS source (granola_circuits.cpp; the engine: circuits.hpp): a touch-plate instrument. INPUT A feeds
// circuit 1 and INPUT B circuit 2 (AS A: the same into both); with nothing fed it howls by itself. Its track page: the
// plates with the fingers on them, the panel's cells beneath (SHIFT + LEFT / RIGHT a panel). X held: the panel drawn
// anew; SHIFT + X held: a whole new touch from any recipe that suits the inputs; FUNC + X held: a variation. The MOD MATRIX's first nine are its macros.
enum GranolaCircuitsPanel : int { CrnFingers, CrnPressure, CrnHands, CrnCircuit, GranolaCircuitsPanels };
constexpr int GranolaCircuitsShown = -11;   // the value popup's: the panel's cell
constexpr int GranolaCircuitsDests = CircuitsMacros;
const char *granolaCircuitsPanelName(int panel);
int granolaCircuitsCells(int panel, int *list);   // the panel's values, in order (at most six)
int granolaCircuitsDestOfValue(int value);        // the MOD MATRIX destination that moves it (-1: none)
bool granolaCircuitsFed(const struct GranolaTrackState &);
std::string granolaCircuitsInputName(const Editor &, int input, bool b);   // "OFF", "AS A", "SAMPLE", "TRACK 3"

// ---- the GARDEN source (granola_garden.cpp; the engine: garden.hpp): twenty strings on four sprouts, two hands playing
// them, three processors after the microphones. INPUT (TRACK SETTINGS, INPUT A's row) feeds the processors beside the
// strings. Its track page: the sprouts, the hands on them, the processors; the panel's cells beneath (SHIFT + LEFT / RIGHT a
// panel). X held: the panel drawn anew; SHIFT + X held: a whole new garden; FUNC + X held: a variation. The MOD MATRIX's
// first nine are its macros. On the Brick Pro, SHIFT + the left stick is a third hand (garden.hpp's GardenStick).
constexpr int GranolaGardenShown = -12;   // the value popup's: the panel's cell
constexpr int GranolaGardenDests = GardenMacros;
const char *granolaGardenPanelName(int panel);
int granolaGardenCells(int panel, int *list);     // the panel's values, in order (at most eight)
int granolaGardenDestOfValue(int value);          // the MOD MATRIX destination that moves it (-1: none)
bool granolaGardenFed(const struct GranolaTrackState &);

// ---- the AUDREY source (granola_audrey.cpp; the engine: audrey.hpp): the Audrey II feedback drone. INPUT (TRACK
// SETTINGS, INPUT A's row) is summed into its loop, as the firmware's inputs are. Its track page: the panel's knobs as
// the instrument has them; the panel's cells beneath (SHIFT + LEFT / RIGHT a panel). X held: the panel drawn anew;
// SHIFT + X held: a whole new drone; FUNC + X held: a variation. The MOD MATRIX's first nine are its macros. On the
// Brick Pro, SHIFT + the left stick bends FREQUENCY and FEEDBACK (audrey.hpp's AudreyStick).
constexpr int GranolaAudreyShown = -13;   // the value popup's: the panel's cell
constexpr int GranolaAudreyDests = AudreyMacros;
int granolaAudreyDestOfValue(int value);          // the MOD MATRIX destination that moves it (-1: none)
bool granolaAudreyFed(const struct GranolaTrackState &);

// ---- the KNOSSOS source (granola_knossos.cpp; the engine: knossos.hpp): Moog's Labyrinth, its two generative
// sequencers, its voice and its patch bay. The TRACK page shows its panel and, beneath, a panel's cells.
constexpr int GranolaLunaShown = -17;
constexpr int GranolaThriftyShown = -18;
constexpr int GranolaKnossosShown = -16;   // the value popup's: the panel's cell
constexpr int GranolaKnossosDests = KnossosMacros;
int granolaKnossosDestOfValue(int cell);         // the MOD MATRIX destination that moves it (-1: none)
// ---- the LYRA source (granola_lyra.cpp; the engine: lyra.hpp): SOMA's LYRA-8 organismic synthesizer, eight voices in
// four pairs on two sides played through their touch sensors. INPUT (TRACK SETTINGS, INPUT A's row) goes into the delay
// and the distortion, as the instrument's input does. Its track page: the panel as the instrument has it, the eight
// plates under the fingers; the panel's cells beneath (SHIFT + LEFT / RIGHT a panel). X held: the panel drawn anew;
// SHIFT + X held: a whole new patch; FUNC + X held: a variation. The MOD MATRIX's first nine are its macros. On the
// Brick Pro, SHIFT + the left stick is the player's own finger on the plates (lyra.hpp's LyraStick).
constexpr int GranolaLyraShown = -14;   // the value popup's: the panel's cell
constexpr int GranolaLyraDests = LyraMacros;
int granolaLyraDestOfValue(int value);            // the MOD MATRIX destination that moves it (-1: none)
bool granolaLyraFed(const struct GranolaTrackState &);

// ---- the HUMUS source (granola_humus.cpp; the engine: humus.hpp): drolo FX's Kanopi dual granular looper. Two loopers,
// each recording what its INPUT plays (TRACK SETTINGS: INPUT 1, another track; INPUT 2, another or AS 1) or holding a
// SAMPLE (SAMPLE 1 is the track's own, SAMPLE 2 the second looper's). Its track page: the two loops with their heads and
// slices, the pedal's controls; the panel's cells beneath (SHIFT + LEFT / RIGHT a panel). ENTER is the LOOP footswitch
// of the panel's looper (record, close, overdub, play), SHIFT + ENTER its STOP, FUNC + ENTER clears it. X held: the
// panel drawn anew; SHIFT + X held: a whole new patch; FUNC + X held: a variation. The MOD MATRIX's first nine are its
// macros. Its loops live on the audio side and are never saved: sessions and snapshots keep the patch and the samples.
constexpr int GranolaHumusShown = -15;   // the value popup's: the panel's cell
constexpr int GranolaHumusDests = HumusMacros;
int granolaHumusDestOfValue(int value);           // the MOD MATRIX destination that moves it (-1: none)
bool granolaHumusFed(const struct GranolaTrackState &);
int granolaHumusInputStep(const Editor &, int track, int input, int dir);   // OFF (INPUT 2: AS 1) or another track
std::string granolaHumusInputName(const Editor &, int input, bool second);

// ---- the SYNTH source (granola_line.cpp, granola_synth.cpp; the engine: granola_synth.h)
// Its line: VASCULAR's melody controller. Ticks: 24 a beat, four beats a bar, one to four bars.
constexpr int GranolaTicksPerBeat = 24, GranolaTicksPerBar = 96;
enum GranolaPitchEngine : int { GlWeave, GlMarkov, GlLsystem, GlWalk, GlRecaman, GlFibonacci, GlLorenz, GlAutomaton, GranolaPitchEngines };
enum GranolaRhythmEngine : int { GrEuclid, GrStream, GrClave, GrAutomaton, GrThueMorse, GrGolden, GrBroken, GranolaRhythmEngines };
const char *granolaPitchEngineName(int);
const char *granolaRhythmEngineName(int);
struct GranolaLineDesign {
  uint8_t pitch = GlWeave, rhythm = GrEuclid;
  // 0 .. 100 each, as VASCULAR's controls (0 .. 1)
  uint8_t density = 50, complexity = 35, range = 40, leap = 35, form = 40, swing = 0, accent = 50, legato = 60;
  uint8_t bars = 2;
  int8_t octave = 0;   // from the recipe's own register, -2 .. 2
  bool operator==(const GranolaLineDesign &o) const;
};
struct GranolaNote { int tick, semitones, velocity, duration; };   // semitones above the key's root
// The melodic recipes, one per kind of sound (granola_synth.h's GsyDrone .. GsyMetal): a design drawn in
// the style's ranges and engines, and the tempo its line plays at (drawn in the style's range from the line's
// seed: never set by hand). `style` -1 in granolaLine: no ceiling on notes a bar.
GranolaLineDesign granolaDrawLine(uint32_t seed, int style);
const char *granolaStyleName(int style);
int granolaStyleTempo(int style, uint32_t lineSeed);
std::vector<GranolaNote> granolaLine(const GranolaLineDesign &, uint32_t seed, uint16_t scaleMask, int &ticks, int style = -1);
constexpr int GranolaSynthValues = 23;   // granola_synth.h's GranolaSynthParams
constexpr int GranolaSynthMore = 5;      // METALBOX has more than the hybrid
// The SYNTH's ENGINE: the HYBRID (4-OP + HIVE), or one of the TRACKER's (RINGS, FIBER, ANIMA, RUSSOLO,
// their families the recipes; OBRADOR). Saved by number: append only.
// PULL and TURN (granola_heart.hpp): from build 276.
// METALBOX (metalbox.hpp) and CORPUS (corpus.hpp) are played as they are, but each is a SOURCE of its own: the ENGINE row offers
// the first GranolaSynthChoices, then VAULT's machines. (An engine after GeCorpus: granolaChoiceEngine and granolaEngineOf pass it over too.)
enum GranolaSynthEngine : int { GeHybrid, GeRings, GeFiber, GeAnima, GeRussolo, GeObrador, GeMetalbox, GePull, GeTurn, GeCorpus, GranolaSynthEngines };
constexpr int GranolaSynthChoices = GranolaSynthEngines - 2;   // (all of them but METALBOX and CORPUS, in their order)
inline int granolaChoiceEngine(int choice) { return choice < GeMetalbox ? choice : choice + 1; }
// VAULT's machines (granola_vault.hpp): ENGINEs of the SYNTH like the others; which one is in the tone. Past those, so that more of
// them may be appended (saved by number).
constexpr int GeVault = 100;
struct VaultPatch;struct GranolaSynth;
bool granolaSameTone(const GranolaSynth &, const GranolaSynth &);
const char *granolaSynthEngineName(int);
bool granolaEngineThere(int choice);   // an ENGINE of the list that can sound (VIRUS C, WAVESTATION: with their files)
struct GranolaSynth {
  int engine = GeHybrid;
  int recipe = 0;   // the engine's
  uint32_t seed = 0, lineSeed = 0;   // 0: never drawn
  std::array<int16_t, GranolaSynthValues> value{};   // the hybrid's exposed parameters (granola_synth.h); METALBOX's first (metalbox.hpp's MetalboxValue)
  std::array<int16_t, GranolaSynthMore> more{};       // and the rest of METALBOX's (the others': 0)
  GranolaLineDesign line;
  CorpusWish wish;                          // CORPUS: the creature asked for (corpus.hpp); its locks and CURATION for the next draw
  uint8_t partLocks = 0;bool curate = true;
  std::shared_ptr<const VaultPatch> tone;   // one of VAULT's machines: its recipe and every control (the others': none)
  bool operator==(const GranolaSynth &o) const { return engine == o.engine && recipe == o.recipe && seed == o.seed && lineSeed == o.lineSeed && value == o.value && more == o.more && line == o.line && wish == o.wish && partLocks == o.partLocks && curate == o.curate && granolaSameTone(*this, o); }
  bool operator!=(const GranolaSynth &o) const { return !(*this == o); }
};
// New draws, deterministic for a seed: the sound (in `recipe`, or any when it is -1), the line (in the
// recipe's melodic style). granolaSynthTempo: the line's tempo, from its recipe's style and its seed.
void granolaDrawSynthSound(GranolaSynth &, int recipe, uint32_t seed);
void granolaDrawSynthLine(GranolaSynth &, uint32_t seed);
int granolaSynthTempo(const GranolaSynth &);
int granolaSynthStyle(const GranolaSynth &);
std::string granolaSynthRecipeName(int);              // a HYBRID recipe's
std::string granolaSynthRecipeName(const GranolaSynth &);   // the synth's recipe, in its engine
int granolaSynthRecipes(int engine = GeHybrid);
// ENGINE changed: a recipe of the new engine drawn from the sound's seed, and a line of its kind
// when the kind differs (as stepping the recipe does).
void granolaSetSynthEngine(GranolaSynth &, int engine);
// The SYNTH page: SOUND (the recipe, then the hybrid's parameters) and LINE.
// The SYNTH row in TRACK SETTINGS: the next or previous recipe, its sound from the same seed and, when its
// kind of line differs, a line of the new kind. (Everything else is drawn, never shown.)
void granolaStepSynthRecipe(GranolaSynth &, int dir);
// The track's synth made one of another kind (granolaSynthKind's), with the patch it had; true: it never had one (draw it).
struct GranolaTrackState;
bool granolaTakeSynth(GranolaTrackState &, int kind);
constexpr int GranolaCorpusKind = 1000;
int granolaSynthKind(const GranolaSynth &);           // 0: the SYNTH's own engines, 1: METALBOX, 2 + m: VAULT's machine m, GranolaCorpusKind: CORPUS
// CORPUS: another creature (recipe -1: any; with parts locked, of the same way), or one part of the one heard drawn anew.
void granolaDrawCorpus(GranolaTrackState &, int recipe, uint32_t seed);
void granolaBreedCorpus(GranolaTrackState &, uint32_t seed, int role = -1);   // role -1: any that is free
std::vector<uint64_t> granolaCorpusKeys(const struct GranolaState &);   // every creature the state and its snapshots name
bool granolaToSynth(GranolaTrackState &);             // SOURCE: SYNTH, with the ENGINE it had last; true as above
// ENGINE's choices in their order: HYBRID .. OBRADOR, then VAULT's machines, as many as there are.
int granolaEngines();
int granolaEngineMachine(int engine);                 // VAULT's machine behind an ENGINE (-1: none)
int granolaMachineEngine(int machine);                // and the other way (-1: LUNA, a SOURCE)
int granolaEngineOf(const GranolaSynth &);
const char *granolaEngineName(int engine);
void granolaTakeEngine(GranolaTrackState &, int engine, uint32_t seed);   // seed: for a machine never drawn
int granolaVaultMachine(const GranolaSynth &);        // -1: none of VAULT's
void granolaSetTone(GranolaSynth &, VaultPatch);
void granolaStepVaultFamily(GranolaSynth &, int dir, uint32_t seed);   // FAMILY: 1, -1 the next, the one before; 0 another recipe of it
std::string granolaVaultFamily(const GranolaSynth &);
void granolaWriteTone(std::ostream &, const GranolaSynth &);
bool granolaReadTone(std::istream &, GranolaSynth &);
// ---- the LUNA source (granola_luna.hpp; docs/LUNA.md): VAULT's LUNA on a track, whole, with its panel as the page and its cables by hand. VAULT's other
// machines are ENGINEs of the SYNTH; this one is a SOURCE and no ENGINE (the owner's). A cell is a control of its table.
constexpr int GranolaLunaDests = 9;
const char *granolaLunaMacroName(int);
int granolaLunaDestOfValue(int cell);            // the MOD MATRIX destination that moves it (-1: none)
std::string granolaLunaName(const GranolaTrackState &);
bool granolaSameLuna(const GranolaTrackState &, const GranolaTrackState &);
void granolaLunaDraw(GranolaTrackState &, int family, uint32_t seed);   // -1: any
void granolaLunaStep(GranolaTrackState &, int dir, uint32_t seed);      // RECIPE: one of the next family, the one before, or (0) another of this one
void granolaLunaPart(GranolaTrackState &, int section, uint32_t seed);
void granolaLunaVary(GranolaTrackState &, uint32_t seed);
void granolaLunaTurn(GranolaTrackState &, int cell, int d, int times);
void granolaLunaPlug(GranolaTrackState &, int jack, int out);
void granolaLunaKeep(GranolaTrackState &, const GranolaTrackState &was, const std::vector<int> &cells);
bool granolaLunaSocket(int cell);
int granolaLunaCells();
int granolaLunaWithin(int cell, int d);          // the next control of its section
int granolaLunaBeside(int cell, int dx, int dy); // the nearest of another section that way
int granolaLunaNearest(const GranolaTrackState &, int jack);   // where a cable taken there begins: its own output, or the nearest
int granolaLunaCarry(int out, int dx, int dy);
int granolaLunaSection(int cell);
std::string granolaLunaSectionName(int cell);
std::string granolaLunaCellName(int cell);
std::string granolaLunaCellText(const GranolaTrackState &, int cell);
std::string granolaLunaOutName(int out);
float granolaLunaBar(const GranolaTrackState &, int cell);     // -1: no knob
void granolaWriteLuna(std::ostream &, const GranolaTrackState &);
bool granolaReadLuna(std::istream &, GranolaTrackState &);
struct LunaStick { bool on = false; float x = 0, y = 0; bool operator==(const LunaStick &o) const { return on == o.on && x == o.x && y == o.y; } bool operator!=(const LunaStick &o) const { return !(*this == o); } };   // SHIFT + the left stick: CTL1 and CTL2 of effect A
struct LunaGlance { std::array<float, 3> gate{}; std::array<int8_t, 64> form{}; uint32_t serial = 0; };   // its gates, its lamps and where its sequences stand (VaultState::View::form)
// ---- the THRIFTY source (granola_thrifty.cpp): DRUMATIC's eighth engine on a track, a kit of five voices on one weak supply, with
// its panel as the page (SHIFT + LEFT / RIGHT the SUPPLY or a voice). X held: that part anew, its rhythm too; SHIFT + X held: any
// recipe; FUNC + X held: a variation. The MOD MATRIX's first nine are its macros, no pitch among them.
constexpr int GranolaThriftyDests = 9;
const char *granolaThriftyMacroName(int);
int granolaThriftyDestOfValue(int param);          // the MOD MATRIX destination that moves it (-1: none)
std::string granolaThriftyFamily(int family);      // its recipes by role: KITS, SNARE, HATS ..
std::string granolaThriftyName(const GranolaTrackState &);
void granolaThriftyDraw(GranolaTrackState &, int family, uint32_t seed);   // -1: any
void granolaThriftyStep(GranolaTrackState &, int dir, uint32_t seed);      // RECIPE: one of the next family, the one before, or (0) another of this one
void granolaThriftyPart(GranolaTrackState &, int section, uint32_t seed);
void granolaThriftyVary(GranolaTrackState &, uint32_t seed, float amount);
void granolaThriftyKeep(GranolaTrackState &, const GranolaTrackState &was, const std::vector<int> &cells);
// The SOURCEs in SOURCE's order: SAMPLE, SYNTH, .. METALBOX, CORPUS, LUNA, THRIFTY.
constexpr int GranolaSources = 18;
int granolaSourceOf(const GranolaTrackState &);
const char *granolaSourceName(int source);
// FUNC + X held: a variation in the synth's recipe, `amount` 0 (the same) .. 1 (as far as a new draw of it).
void granolaVarySynth(GranolaSynth &, uint32_t seed, float amount);

// A track's sound (a SNAPSHOT holds it, with the rest of the track: GranolaSnapshot).
struct GranolaSound {
  std::array<float, GranolaParams> value{};
  std::array<float, ManglerParams> mangle{};   // MANGLER's values (at() reaches both kinds)
  uint32_t mangleSeed = 0;   // MANGLER's design: the splice order, the voices' intervals, the ECHO's heads (0: never drawn)
  std::array<float, BallsyParams> balls{};   // BALLSY's values (at() reaches them too)
  uint32_t ballsySeed = 0;   // BALLSY's design: how ECHO walks the key, which way HARMONY strums, the balls' throws (0: never drawn)
  std::array<std::array<float, FugitiveHeadParams>, FugitiveHeads> fugHead{};   // FUGITIVE's heads (at(): the selected one's)
  std::array<float, FugitiveSubjectParams> fugSubject{};                        // FUGITIVE's subject, HEAD and HEADS
  uint32_t fugitiveSeed = 0;   // FUGITIVE's ornaments (each head's own stream; 0: never drawn)
  std::array<float, BricksParams> brick{};   // BRICKLAYER's values
  std::array<BrickNote, BricksMax> brickNote{};uint8_t brickCount = 0;   // its notes, in the order they were laid
  uint32_t brickSeed = 0;   // its chances (0: never opened)
  int fugSelected() const { return granolaFugitiveStep(fugSubject[0], FugitiveHeads); }
  int tune = 0;          // semitones, -24 .. 24 (tuning a sample to the others, by ear)
  int fine = 0;          // cents, -50 .. 50
  float pan = 0;         // -1 .. 1
  float width = 0.6f;    // each grain's place in the stereo field
  float ring = 0.55f;    // BODY decay
  int filter = GfOff;    // the multimode filter: mode, cutoff and resonance (0 .. 1)
  float cutoff = 0.7f, resonance = 0.3f;
  float delay = 0;        // sends to the master DELAY and REVERB (post LEVEL and PAN). The performer's alone: a track
  float reverb = 0;       // starts with none, and no draw writes them (owner, build 204)
  std::array<GranolaLfo, GranolaLfos> lfo{};
  GranolaMatrix mod{};
  bool lfoOff = false;   // A held: the LFOs and the MATRIX switched off, kept as they are (the die replaces them)
  // The Brick Pro's right stick (docs/GRANOLA.md, "The right stick"): a fifth modulator, turned by hand. stick[d]: how
  // far a full turn moves destination d, -100 .. 100 as a MATRIX cell (0: not one of its targets); stickTurn: where it
  // is turned to, -1 .. 1. Never a destination an LFO moves.
  std::array<int8_t, GranolaDests> stick{};
  float stickTurn = 0;
  bool hasLfos() const;              // an LFO that runs and a route from it, switched on or not
  bool modulates(int dest) const;   // an LFO that runs reaches it (never while switched off)
  bool routed(int dest) const;      // an LFO that runs reaches it, switched on or not (the stick keeps off it)
  int stickTargets() const;         // how many destinations the stick moves
  float &at(int p) {
    return granolaIsBricks(p) ? brick[size_t(p - BrLength)] : granolaIsFugitiveHead(p) ? fugHead[size_t(fugSelected())][size_t(p - FgDirection)] : granolaIsFugitive(p) ? fugSubject[size_t(p - FgHead)]
         : granolaIsBallsy(p) ? balls[size_t(p - BySpeed)] : granolaIsMangler(p) ? mangle[size_t(p - MgPosition)] : value[size_t(p)];
  }
  float at(int p) const {
    return granolaIsBricks(p) ? brick[size_t(p - BrLength)] : granolaIsFugitiveHead(p) ? fugHead[size_t(fugSelected())][size_t(p - FgDirection)] : granolaIsFugitive(p) ? fugSubject[size_t(p - FgHead)]
         : granolaIsBallsy(p) ? balls[size_t(p - BySpeed)] : granolaIsMangler(p) ? mangle[size_t(p - MgPosition)] : value[size_t(p)];
  }
  GranolaSound();
};
struct GranolaTrackState : GranolaSound {
  std::string path, name; // the sample (empty: none); name: the recipe's in SYNTH
  bool synth = false;     // SOURCE: the SYNTH (its line rendered by the hybrid, then granulated)
  bool mangler = false;   // MODE: the sample through MANGLER instead of the cloud (a SAMPLE track only)
  bool mangling() const { return mangler && !synth && !lilliput && !weasel && !holos && !atom && !chown && !testy && !circuits && !garden && !audrey && !lyra && !humus && !knossos && !luna && !thrifty; }
  bool ballsy = false;    // MODE on a SYNTH track: BALLSY, the SYNTH played live by the balls instead of granulated
  bool bouncing() const { return ballsy && synth && !fugitive && !bricks; }
  bool fugitive = false;  // MODE on a SYNTH track: FUGITIVE, the SYNTH played live by the fugue's heads (never with `ballsy`)
  bool fleeing() const { return fugitive && synth && !bricks; }
  bool bricks = false;    // MODE on a SYNTH track: BRICKLAYER, the SYNTH played live by the sequence laid (never with the others)
  bool laying() const { return bricks && synth; }
  bool lilliput = false;  // SOURCE: LILLIPUT, the no-input mixer (never with `synth`)
  lil_patch_t lil{};      // its patch (all zero until first drawn)
  uint32_t lilSeed = 0;   // the last draw's (0: never drawn)
  uint32_t lilTrim = 0;   // changed when the patch is new (drawn, loaded, recalled): the audio plays into it
  bool weasel = false;    // SOURCE: WEASEL, the West Coast voice (never with `synth` or `lilliput`; its REELS read `path`)
  wsl_patch_t wsl{};      // its patch (all zero until first drawn)
  uint32_t wslSeed = 0;   // the last draw's (0: never drawn)
  uint32_t wslTrim = 0;   // changed when the patch is new: the audio plays into it (its level found)
  bool holos = false;     // SOURCE: HOLOS, a synthesizer drawn from every engine's pieces (never with the others)
  HolosPatch hol{};       // its patch (no modules until first drawn)
  uint32_t holSeed = 0;   // the last whole draw's (0: never drawn)
  uint32_t holTrim = 0;   // changed when the patch is new: the audio finds its level again
  uint64_t holBuild = 0;  // changed when its structure changes: the main loop makes a new rack
  bool atom = false;      // SOURCE: ATOMSMASH, our GlitchScaper channel (never with the others; LOOP and STREAM read `path`)
  AtomPatch atm{};        // its patch (all zero until first made)
  uint32_t atmSeed = 0;   // the last make's or recipe's (0: never made)
  bool chown = false;     // SOURCE: CHOWN, our recreation of Stria (never with the others)
  ChownPatch chw{};       // its patch (empty until first drawn)
  uint32_t chwSeed = 0;   // the last draw's (0: never drawn)
  bool testy = false;     // SOURCE: TESTY, our recreation of Arguments (never with the others)
  TestyPatch tst{};       // its patch (empty until first drawn)
  uint32_t tstSeed = 0;   // the last draw's (0: never drawn)
  uint8_t tstA = 0, tstB = 0;   // INPUT A and INPUT B (GranolaTestyInput): no recipe changes them
  bool circuits = false;  // SOURCE: CIRCUITS, two open preamplifiers joined by fingers (never with the others)
  CircuitsPatch crc{};    // its patch (empty until first drawn)
  uint32_t crcSeed = 0;   // the last draw's (0: never drawn)
  uint8_t crcA = 0, crcB = 0;   // INPUT A and INPUT B (GranolaTestyInput; B's TinOff: as A): no recipe changes them
  bool garden = false;    // SOURCE: GARDEN, strings played by hands into three processors (never with the others)
  GardenPatch gdn{};      // its patch (empty until first drawn)
  uint32_t gdnSeed = 0;   // the last draw's (0: never drawn)
  uint8_t gdnIn = 0;      // INPUT (GranolaTestyInput): no recipe changes it
  bool audrey = false;    // SOURCE: AUDREY, the Audrey II feedback drone (never with the others)
  AudreyPatch aud{};      // its patch (empty until first drawn)
  uint32_t audSeed = 0;   // the last draw's (0: never drawn)
  uint8_t audIn = 0;      // INPUT (GranolaTestyInput): no recipe changes it
  bool knossos = false;   // SOURCE: KNOSSOS, the Labyrinth (never with the others)
  KnossosPatch kno{};     // its patch and its sequencers as they are now (the voice's CORRUPT comes back into them)
  uint32_t knoSeed = 0;   // the last draw's (0: never drawn)
  bool luna = false;      // SOURCE: LUNA, VAULT's (never with the others)
  std::shared_ptr<const VaultPatch> lun;   // its patch (none until first drawn): never changed once made, so a snapshot and an undo share it
  uint32_t lunSeed = 0;   // the last draw's (0: never drawn)
  bool thrifty = false;   // SOURCE: THRIFTY, DRUMATIC's kit on a weak supply (never with the others)
  ThriftyPatch thr{};     // its patch (empty until first drawn)
  uint32_t thrSeed = 0;   // the last draw's (0: never drawn)
  bool lyra = false;      // SOURCE: LYRA, the LYRA-8 (never with the others)
  LyraPatch lyr{};        // its patch (empty until first drawn)
  uint32_t lyrSeed = 0;   // the last draw's (0: never drawn)
  uint8_t lyrIn = 0;      // INPUT (GranolaTestyInput): no recipe changes it
  bool humus = false;     // SOURCE: HUMUS, the two loopers (never with the others)
  HumusPatch hum{};       // its patch (empty until first drawn)
  uint32_t humSeed = 0;   // the last draw's (0: never drawn)
  uint8_t humA = 0, humB = 0;   // INPUT 1 and INPUT 2 (TinOff or TinTrack + k; INPUT 2's TinOff: as INPUT 1): no recipe changes them
  std::string path2;      // SAMPLE 2: the second looper's (SAMPLE 1 is `path`)
  // it has something to play: a sample, the SYNTH or one of the engines (FUNC + the right stick moves these)
  bool sourced() const { return synth || lilliput || weasel || holos || atom || chown || testy || circuits || garden || audrey || lyra || humus || knossos || luna || thrifty || !path.empty(); }
  int play() const { return thrifty ? PlayThrifty : luna ? PlayLuna : knossos ? PlayKnossos : humus ? PlayHumus : lyra ? PlayLyra : audrey ? PlayAudrey : garden ? PlayGarden : circuits ? PlayCircuits : testy ? PlayTesty : chown ? PlayChown : atom ? PlayAtom : holos ? PlayHolos : weasel ? PlayWeasel : lilliput ? PlayLilliput : laying() ? PlayBricks : fleeing() ? PlayFugitive : bouncing() ? PlayBallsy : mangling() ? PlayMangler : PlayGrains; }
  int octave = 0;   // OCTAVE, -3 .. 3
  int minLoop = GranolaMinLoopDefault;   // MANGLER's MIN LOOP (a step of granolaMinLoopSeconds)
  int fadeIn = 0, fadeOut = 0;   // FADE IN and FADE OUT (steps of granolaFadeSeconds)
  GranolaSynth syn;
  // METALBOX, the fifteenth SOURCE, and VAULT's machines among the SYNTH's ENGINEs: a synth of theirs. The patches of those not
  // playing wait in synAside (one a kind, granolaSynthKind's order), for a return to them.
  std::vector<GranolaSynth> synAside;
  int synthKind = 0;   // while METALBOX or CORPUS plays: the kind the SYNTH had
  const GranolaSynth *aside(int kind) const;   // (null: none waits)
  void setAside(const GranolaSynth &);
  bool metalbox() const { return synth && syn.engine == GeMetalbox; }
  bool vault() const { return synth && syn.engine == GeVault; }
  bool corpus() const { return synth && syn.engine == GeCorpus; }   // CORPUS, the sixteenth SOURCE
  // CORPUS: the creature heard now (its key and recipe; 0: none yet) and its parents' names, by part. The main loop's.
  uint64_t heard = 0;int heardRecipe = 0;std::array<std::string, CorpusRoles> parents;
  uint64_t synthSerial = 0;   // the SYNTH changed: render it again
  std::vector<GranolaNote> steps;int stepTicks = 0;   // the rendered line, for the screen
  bool filled() const { return synth || lilliput || weasel || holos || atom || chown || testy || circuits || garden || audrey || lyra || humus || knossos || luna || thrifty || !path.empty(); }
  bool playing = false;   // PLAY starts and stops this track; SHIFT + PLAY every track
  bool mute = false, solo = false;   // PARLIAMENT's (its seats' silence): GRANOLA has no control for them, and its sessions load without
  uint8_t out = 0;   // OUT: the channels it plays on (speakers.hpp's trackOut: 0 is 1-2)
  // LOCKS (ENTER on a parameter): what no draw touches, in order (granolaLockOfParam, granolaLockOfCell). By hand it still turns.
  std::vector<uint16_t> locks;
  bool locked(int lock) const;
  double seconds = 0;
  std::vector<float> peaks;   // the waveform, 0 .. 1, a column each
};

// The master DELAY, REVERB and COMPRESSOR (the TRACKER's), 0 .. 100 each.
struct GranolaFx {
  int delayTime = 55, delayFeedback = 50, delayTone = 50, delayLevel = 80;   // TONE: 0 dark .. 50 flat .. 100 bright (build 115)
  int reverbDecay = 35, reverbPredelay = 10, reverbWidth = 100, reverbLow = 80, reverbHigh = 65, reverbLevel = 80;
  // The master COMPRESSOR (compressor.hpp): off until the performer turns it on, then on GLUE.
  int compThreshold = 36, compRatio = 6, compAttack = 83, compRelease = 51, compMakeup = 15;
  bool compOn = false;
  McValues comp() const { return {compThreshold, compRatio, compAttack, compRelease, compMakeup}; }
  void setComp(const McValues &v) { compThreshold = v.threshold; compRatio = v.ratio; compAttack = v.attack; compRelease = v.release; compMakeup = v.makeup; }
  bool operator==(const GranolaFx &o) const;
  bool operator!=(const GranolaFx &o) const { return !(*this == o); }
};
// SESSION SETTINGS (Enter on SESSIONS): the tabs, F1 / F2 between them; SPEAKERS last (speakers.hpp: the editor
// works it, with the outputs there are).
enum GranolaSettingsTab : int { GtKey, GtDelay, GtReverb, GtCompressor, GtSpeakers, GranolaSettingsTabs };
int granolaSettingsTabCount(const struct GranolaState &);
// The COMPRESSOR's units (the TRACKER's curves): linear threshold, ratio, smoothing times in seconds.
float granolaCompThreshold(int v);
float granolaCompRatio(int v);
float granolaCompAttackSeconds(int v);
float granolaCompReleaseSeconds(int v);
// How long the DELAY's and the REVERB's tails take to fall by 1/e (seconds), from their settings: SPEAKERS
// shares their return among the tracks that fed them for that long.
float granolaDelayTail(const GranolaFx &);
float granolaReverbTail(const GranolaFx &);
int granolaSettingsFields(int tab);
const char *granolaSettingsTabName(int tab);
const char *granolaSettingsFieldName(int tab, int field);
std::string granolaSettingsValue(const struct GranolaState &, int tab, int field);
float granolaSettingsBar(const struct GranolaState &, int tab, int field);   // 0 .. 1, -1: no bar
bool granolaSettingsCentred(int tab, int field);   // its bar grows from the middle (the DELAY's TONE)
void granolaSettingsStep(struct GranolaState &, int tab, int field, int d, bool coarse);
// The master effects' fields alone (tab GtDelay, GtReverb or GtCompressor): DRUMATIC shares them.
// host: whose COMPRESSOR profiles (compressor.hpp).
std::string granolaFxValue(const GranolaFx &, int tab, int field, int host = ChGranola);
float granolaFxBar(const GranolaFx &, int tab, int field);
void granolaFxStep(GranolaFx &, int tab, int field, int d, bool coarse, int host = ChGranola);
constexpr int GranolaSnapshots = 64, GranolaSessionSlots = 64;
struct LifebloodState;struct LifebloodSession;
// A SNAPSHOT: the whole machine as it was stored. Every track as it was set (its sound, its sample or
// SYNTH, MODE, MIN LOOP, OCTAVE, LEVEL, MUTE and SOLO), the key, the master DELAY, REVERB and
// COMPRESSOR, the OUTBOX routing, LIFEBLOOD on or off and its network with its settings. Not the
// transport: recalling one never starts or stops a track. A session saved before build 111 holds
// only the sounds (`whole` false): such a snapshot recalls those and leaves the rest as it is.
struct GranolaSnapshot {
  std::array<GranolaTrackState, GranolaTracks> track{};   // (the runtime parts left empty)
  bool whole = false;
  bool play = true;   // the tracks' PLAY was taken (false: saved before build 131; recalling leaves PLAY alone)
  int root = 0, scale = 2;bool keySet = false;
  int tempo = 0;   // ATOMSMASH's TEMPO (0: taken before build 179; recalling leaves it alone)
  int tracks = 0;  // the tracks shown (0: taken before build 217; recalling shows every track with a sound)
  GranolaFx fx;
  bool lifeblood = false;
  std::shared_ptr<const LifebloodState> network;   // LIFEBLOOD's (null: none was taken)
};

// A sample the picker offers: its shelf (a folder under the card's AMALTHEA/SAMPLES) and its file.
struct GranolaEntry { std::string path, name; };
// A folder of samples. group: the top folder under SAMPLES it sits in (MUSIC, VOICES, or one of the
// owner's own; the folder's own loose files are a shelf named for it, in its own group).
struct GranolaShelf { std::string name, group; std::vector<GranolaEntry> entries; };
// The picker's groups, in shelf order, and the first shelf of each.
std::vector<std::pair<std::string, int>> granolaShelfGroups(const std::vector<GranolaShelf> &);

struct GranolaState {
  std::array<GranolaTrackState, GranolaTracks> track{};
  int root = 0, scale = 2;    // the session's key (scale numbers as the TRACKER's: 2 MINOR, 3 MAJOR)
  bool keySet = false;        // the key was chosen (by hand; samples are tuned to it with PITCH)
  int tempo = 120;            // TEMPO (SESSION SETTINGS' KEY): what ATOMSMASH's sequences and FUGITIVE's heads run at (a blank session: GranolaBlankTempo)
  // The tracks shown (build 217, as DRUMATIC's rows): a blank session shows one (the editor's openGranola); the + after
  // the last adds the next, up to six. The tracks past them are empty and never play. (A session saved before build
  // 217 shows every track with a sound.)
  int tracks = GranolaTracks;
  bool plus = false;   // F1 / F2 rest on the + (ENTER: one track more)
  bool visible(int k) const { return k >= 0 && k < tracks; }
  void playAll(bool on) { for (int k = 0; k < GranolaTracks; ++k) track[size_t(k)].playing = on && k < tracks; }
  bool anyPlaying() const { for (auto &t : track) if (t.playing) return true; return false; }
  bool anySolo() const { for (auto &t : track) if (t.solo) return true; return false; }
  // Heard: not muted and, while any track is soloed, soloed itself (the TRACKER's rule).
  bool audible(int k) const { const auto &t = track[size_t(k)]; return !t.mute && (t.solo || !anySolo()); }
  int selected = 0;           // the track shown
  int param = GPosition;      // the cell's parameter the cross changes (granolaCellParam)
  // The value popup's bar: the parameter it shows (or GranolaPanCell, GranolaWidthCell), for notice `shownSerial`.
  int shown = -2;uint64_t shownSerial = 0;
  // The right stick's popup (bipolar bars, not numbers), for notice `stickSerial`; `stickAll`: every track's, as FUNC moved them.
  uint64_t stickSerial = 0;bool stickAll = false;
  int octaveMove = 0;         // the last OCTAVE move: 1 up, -1 down, 0 at its limit (the popup's arrow)
  int setting = GsSource;     // TRACK SETTINGS' row
  bool rendering = false;     // a SYNTH render is under way (the main loop sets it)
  // CORPUS: the samples counted and measured, the tracks waiting for a creature (a bit each), nothing to breed from. The main loop's.
  // progress: how far the one each track waits for has come, 0 .. 100.
  struct Corpus { int files = 0, measured = 0;uint8_t waiting = 0;bool barren = false;std::array<uint8_t, GranolaTracks> progress{};bool operator==(const Corpus &o) const { return files == o.files && measured == o.measured && waiting == o.waiting && barren == o.barren && progress == o.progress; } } corpus;
  // The LFO page (A): tab 0 LFOS (rows: an LFO's SHAPE, RATE, PHASE, four times), tab 1 MATRIX
  // (rows: destinations, columns: LFOs; ENTER edits the cell). Row -1 is the die.
  int lfoTab = 0, lfoRow = 0, lfoColumn = 0;bool lfoEdit = false;
  GranolaFx fx;
  int settingsTab = 0, settingsField = 0;   // SESSION SETTINGS' tab and row
  // SNAPSHOTS: the whole machine (GranolaSnapshot), stored and recalled in the session.
  SnapshotBank<GranolaSnapshot, GranolaSnapshots> snapshots;
  std::array<bool, GranolaSnapshots> stored{};
  int snapshotSlot = 0, activeSnapshot = -1;
  uint32_t snapshotEdits = 0;   // a snapshot stored (counted; the undo history's stamp)
  // PERFORMANCE (B held): the machine as it was when PERF began. Anything may change meanwhile; B held
  // again returns to it (the transport and the SNAPSHOTS bank excepted). Never saved: a session saved
  // during PERF is saved as it was before.
  bool perf = false;GranolaSnapshot perfBase;int perfSnapshot = -1;
  // SESSIONS: the main loop reads and writes the files (1 load, 2 save the selected slot).
  int sessionSlot = 0, activeSession = -1, sessionRequest = 0;
  bool sessionNew = false;   // SESSIONS: the cursor is on + (ENTER: a blank slate)
  uint64_t born = 0;         // which state this is: a new one (entered again, or +) is new to the main loop too
  std::array<uint8_t, GranolaSessionSlots> sessionState{};   // 0 empty, 1 saved, 2 damaged
  // The picker: shelves of samples and the cursor. The main loop fills the shelves and plays the
  // highlighted sample (the audition) whenever the cursor rests on one.
  std::vector<GranolaShelf> shelves;
  int shelf = 0, entry = 0;
  bool pickFolder = true;     // the picker shows the folders (a group's), not a folder's samples
  std::string problem;        // why there is nothing to pick ("NO SD CARD")
  bool lifeblood = false;     // Y was pressed: the tracks play through the LIFEBLOOD network
  int hostTempo = 0;          // PARLIAMENT (build 159): the session's tempo, which the SYNTH tracks' players follow (0: their recipe's)
  SpeakerSettings speakers;   // SPEAKERS: the outputs' channels (saved with the session)
  // What the audio reports back (the main loop copies it): each track's playhead (0 .. 1), its
  // parameters as the LFOs move them, recent grains for the screen, and its level.
  std::array<float, GranolaTracks> head{};
  std::array<std::array<float, GranolaAllParams>, GranolaTracks> live{};
  // MANGLER's picture: the loop (start and length, 0 .. 1 of the sample), its pieces, the voices' places.
  struct Mangle { float start = 0, length = 1; int pieces = 1, voices = 1; std::array<float, 3> head{}; };
  std::array<Mangle, GranolaTracks> mangle{};
  // BALLSY's picture: the box (its turn, sides, the segments its walls are cut into), the balls, and the
  // notes played lately (each: when, on the audio's clock in seconds, where on the walls (0 .. 1 round them,
  // -1 off them), its degree above the lowest wall note, velocity, length, and what made it).
  struct Ballsy {
    float angle = 0, now = 0;int sides = 4, segments = 14, balls = 0;bool running = false;
    std::array<float, 8> x{}, y{};   // in the box's units: centre 0, circumradius 1, y down
    enum Kind : uint8_t { Hit, Echo, Harmony, Scattered };
    struct Note { float at = -100, where = -1, length = 0, hx = 0, hy = 0;int degree = 0;uint8_t velocity = 0, kind = Hit; };
    std::array<Note, 48> notes{};int noteAt = 0;   // a ring: noteAt is the next to be written
    struct Spark { float at = -100, x = 0, y = 0; };
    std::array<Spark, 8> sparks{};int sparkAt = 0;   // balls meeting
  };
  std::array<Ballsy, GranolaTracks> ballsy{};
  // FUGITIVE's picture: the subject (its degrees in playing order), where each head is on it and when it moved there,
  // and the notes played lately (each: when, on the audio's clock in seconds, the subject's note, the head, velocity, length).
  struct Fugitive {
    float now = 0;bool running = false;int heads = 1, count = 0;
    std::array<int8_t, FugitiveSubjectMax> degree{};
    struct Head { int at = -1, from = -1;float moved = -100; };
    std::array<Head, FugitiveHeads> head{};
    struct Note { float at = -100, length = 0;int8_t k = 0, head = 0;uint8_t velocity = 0; };
    std::array<Note, 64> notes{};int noteAt = 0;
  };
  std::array<Fugitive, GranolaTracks> fugitive{};
  // BRICKLAYER: the page's area and cursors (the key: a degree, the note: which one, brickCount: CLEAR; the keyboard's
  // lowest octave), the note heard by hand; its picture: the step playing, the note on it, and the notes played lately.
  std::array<uint8_t, GranolaTracks> brickArea{}, brickAt{};std::array<int8_t, GranolaTracks> brickKey{}, brickLow{};
  std::array<BrickPress, GranolaTracks> brickPress{};
  struct Bricks {
    float now = 0;bool running = false;int step = -1, note = -1;
    struct Note { float at = -100, length = 0;int8_t degree = 0; };
    std::array<Note, 32> notes{};int noteAt = 0;
  };
  std::array<Bricks, GranolaTracks> bricks{};
  // LILLIPUT: the channel the cells show (per track; 0 .. 3 the left rack, 4 .. 7 the right) and the cell; what
  // the audio reports: each channel's level, whether it is in the patch, its parameters as moved now, the output.
  std::array<uint8_t, GranolaTracks> lilChannel{};int lilCell = LcGain;
  struct Lil { std::array<float, LIL_NCH> meter{};std::array<uint8_t, LIL_NCH> alive{};std::array<lil_ch_t, LIL_NCH> now{};float out = 0; };
  std::array<Lil, GranolaTracks> lil{};
  // WEASEL: the module the cells show (per track), the cell (per module); the PATCH open, its source and
  // destination; what the audio reports (the modules as they move).
  std::array<uint8_t, GranolaTracks> wslModule{};std::array<uint8_t, WSL_MODULES> wslCell{};
  bool wslPatch = false;int wslSrc = WS_ENV1, wslDst = WD_GATE1;
  std::array<wsl_view_t, GranolaTracks> wsl{};
  // HOLOS: the row shown and the panel chosen (per track), the knob (per track and unit); what the rack reports.
  std::array<uint8_t, GranolaTracks> holRow{}, holPanel{};std::array<std::array<uint8_t, HolosUnits>, GranolaTracks> holCell{};
  std::array<HolosView, GranolaTracks> hol{};
  // ATOMSMASH: the panel shown and its cell (per track and panel); what each voice reports (its sequence, envelopes).
  std::array<uint8_t, GranolaTracks> atomPanel{};std::array<std::array<uint8_t, GranolaAtomPanels>, GranolaTracks> atomCell{};
  std::array<AtomView, GranolaTracks> atom{};
  // CHOWN: the panel shown and its cell (per track and panel); what each voice reports (the grid, the notes); the pads
  // touched now (the Brick Pro's sticks pushed: never saved, never in a snapshot).
  std::array<uint8_t, GranolaTracks> chwPanel{};std::array<std::array<uint8_t, GranolaChownPanels>, GranolaTracks> chwCell{};
  std::array<ChownView, GranolaTracks> chw{};
  std::array<std::array<bool, 2>, GranolaTracks> chwTouch{};
  // TESTY: the panel shown and its cell (per track and panel); what each voice reports (its scopes).
  std::array<uint8_t, GranolaTracks> tstPanel{};std::array<std::array<uint8_t, GranolaTestyPanels>, GranolaTracks> tstCell{};
  std::array<TestyView, GranolaTracks> tst{};
  // CIRCUITS: the panel shown and its cell (per track and panel); what each voice reports (the fingers, the levels).
  std::array<uint8_t, GranolaTracks> crcPanel{};std::array<std::array<uint8_t, GranolaCircuitsPanels>, GranolaTracks> crcCell{};
  std::array<CircuitsView, GranolaTracks> crc{};
  // GARDEN: the panel shown and its cell (per track and panel); what each voice reports (the strings, the hands); the
  // player's hand on the Brick Pro's left stick (SHIFT held: never saved, never in a snapshot).
  std::array<uint8_t, GranolaTracks> gdnPanel{};std::array<std::array<uint8_t, GardenPanels>, GranolaTracks> gdnCell{};
  std::array<GardenView, GranolaTracks> gdn{};
  std::array<GardenStick, GranolaTracks> gdnStick{};
  // AUDREY: likewise (the panel, its cell, what each voice reports, the stick's hands on the two big knobs).
  std::array<uint8_t, GranolaTracks> audPanel{};std::array<std::array<uint8_t, AudreyPanels>, GranolaTracks> audCell{};
  std::array<AudreyView, GranolaTracks> audView{};
  std::array<AudreyStick, GranolaTracks> audStick{};
  // LYRA: likewise (the panel, its cell, what each voice reports, the player's finger on the stick).
  std::array<uint8_t, GranolaTracks> knoPanel{};std::array<std::array<uint8_t, KnossosPanels>, GranolaTracks> knoCell{};
  std::array<int16_t, GranolaTracks> lunAt{};int lunCable = -1, lunCableAt = 0;   // LUNA's: the control chosen, a cable in hand (the socket it goes to, the output it is over)
  std::array<LunaGlance, GranolaTracks> lunView{};std::array<LunaStick, GranolaTracks> lunStick{};
  // THRIFTY: the part chosen and its control (per track and part), what its supply and voices do, the stick
  std::array<uint8_t, GranolaTracks> thrSection{};std::array<std::array<uint8_t, ThriftySections>, GranolaTracks> thrCell{};
  std::array<ThriftyView, GranolaTracks> thrView{};std::array<ThriftyStick, GranolaTracks> thrStick{};
  std::array<KnossosView, GranolaTracks> knoView{};
  std::array<KnossosStick, GranolaTracks> knoStick{};
  std::array<KnossosPress, GranolaTracks> knoPress{};   // TRIGGER and RESET by hand
  float knoScroll = -1;int knoScrolled = -1;            // where its panel stands on the screen, and whose it is
  int turned = 0, turns = 0;double turnedAt = 0;        // KNOSSOS, AUDREY: a knob held turning goes faster
  std::array<uint8_t, GranolaTracks> lyrPanel{};std::array<std::array<uint8_t, LyraPanels>, GranolaTracks> lyrCell{};
  std::array<LyraView, GranolaTracks> lyrView{};
  std::array<LyraStick, GranolaTracks> lyrStick{};
  // HUMUS: likewise (the panel, its cell, what the loopers report, the footswitches pressed: never in a snapshot or undo).
  std::array<uint8_t, GranolaTracks> humPanel{};std::array<std::array<uint8_t, HumusPanels>, GranolaTracks> humCell{};
  std::array<HumusView, GranolaTracks> humView{};
  std::array<HumusFeet, GranolaTracks> humFeet{};
  std::array<std::array<float, GranolaLfos>, GranolaTracks> lfoNow{};   // each LFO's value now, -1 .. 1
  struct Grain { float at = 0, age = 0; };   // position 0 .. 1, age 0 (new) .. 1 (gone)
  std::array<std::array<Grain, 24>, GranolaTracks> grains{};
  std::array<float, GranolaTracks> meter{};
  // Requests for the main loop (the file work and the audio): serials that change per request.
  uint64_t revision = 0;      // anything the audio plays changed
  uint64_t browse = 0;        // rescan the shelves
  uint64_t audition = 0;      // play the highlighted entry (or stop: auditionPath empty)
  std::string auditionPath;
  uint64_t load = 0;          // load `loadPath` into track `loadTrack`
  bool pickSecond = false;    // the picker chooses a HUMUS track's SAMPLE 2
  std::string loadPath;int loadTrack = 0;   // (loadTrack + GranolaTracks: the track's SAMPLE 2, a HUMUS track's second looper)
  bool loading = false;       // a load is in progress (the main loop sets and clears it)
  std::array<uint64_t, GranolaTracks> heads{};   // POSITION set by hand (the playhead jumps there)
  std::array<uint64_t, GranolaTracks> reload{};  // a snapshot set the track's sample: load `path` (or none)
};
// SNAPSHOTS: store the machine in `slot` (LIFEBLOOD's network from `network`, when given) and recall it
// (`network` takes LIFEBLOOD's part; the caller bumps its generation). Recall asks the main loop for
// the samples that differ and the SYNTH renders the change needs.
void granolaStoreSnapshot(GranolaState &, int slot, const LifebloodSession *network);
void granolaRecallSnapshot(GranolaState &, int slot, LifebloodSession *network);
// The + : one track more (empty, selected). False at six.
bool granolaAddTrack(GranolaState &);
// The tracks shown set to `tracks` (0: enough for every track with a sound, never fewer than one); the selection and
// PLAY kept within them.
void granolaShowTracks(GranolaState &, int tracks);
// UNDO (undo.cpp): the machine as a snapshot holds it (LIFEBLOOD's network is LIFEBLOOD's own), with the SNAPSHOTS bank
// (shared with `previous` while no snapshot was stored); put back as a snapshot is recalled, PLAY left as it is.
std::shared_ptr<const void> granolaUndoTake(const GranolaState &, const std::shared_ptr<const void> &previous);
void granolaUndoPut(GranolaState &, const void *taken, bool play);   // play: PLAY back too (a snapshot recall undone)
void granolaPerfStart(GranolaState &, const LifebloodSession *network);   // PERF on: the machine kept
void granolaPerfEnd(GranolaState &, LifebloodSession *network);           // PERF off: back as it was kept
void granolaPerfDrop(GranolaState &);                                     // PERF off, nothing restored (a session loaded)
// A copy of the state to save: during PERF, the machine as it was before it (and `network` likewise).
void granolaPerfUndone(GranolaState &copy, LifebloodSession *network);

// A parameter's value as the track plays it: MANGLER's LENGTH and SPLICE with MIN LOOP applied.
std::string granolaParamValue(const GranolaState &, int track, int param, float value);
// The draws behind X and A. Deterministic for a given seed.
void granolaRandomize(GranolaSound &, uint32_t &seed);
void granolaRandomizeMangler(GranolaSound &, uint32_t &seed);   // X on a MANGLER track
void granolaRandomizeBallsy(GranolaSound &, uint32_t &seed);    // X on a BALLSY track
void granolaRandomizeFugitive(GranolaSound &, uint32_t &seed);  // X on a FUGITIVE track: a new subject and new heads
void granolaRandomizeBricks(GranolaSound &, uint32_t &seed, int scaleSize);   // X on a BRICKLAYER track: a new sequence
int granolaBrickLength(const GranolaSound &);                   // LENGTH as played: never fewer steps than notes
bool granolaBrickAdd(GranolaSound &, BrickNote);                // at the end (false: full)
void granolaBrickRemove(GranolaSound &, int which);
void granolaBrickClear(GranolaSound &);
int granolaBrickArea(const struct GranolaState &, int track);   // the area the hand is in (no notes: never on them)
int granolaBrickKey(const struct GranolaState &, int track);    // the chosen key, as a degree of the key
int granolaBrickLow(const struct GranolaState &, int track);    // the octave the keyboard starts at
void granolaVaryCloud(GranolaSound &, uint32_t &seed, float amount);     // FUNC + X on a SAMPLE track: the cloud varied
void granolaVaryMangler(GranolaSound &, uint32_t &seed, float amount);   // FUNC + X on a MANGLER track: the mangle varied
// LILLIPUT's draws: a whole patch from recipe `fam` (-1: any; its SPACE becomes the REVERB send), one channel.
void granolaLilDraw(GranolaTrackState &, uint32_t seed, int fam);
void granolaLilDrawChannel(GranolaTrackState &, int channel, uint32_t seed);
// WEASEL's: a whole patch from recipe `fam` (-1: any; its SPACE becomes the REVERB send), one module, the pins.
void granolaWslDraw(GranolaTrackState &, uint32_t seed, int fam);
void granolaWslDrawModule(GranolaTrackState &, int module, uint32_t seed);
void granolaWslDrawPins(GranolaTrackState &, uint32_t seed);
// HOLOS's: a whole synthesizer from recipe `recipe` (-1: any; its space becomes the REVERB send), a module's values,
// a module swapped. Each marks what the audio must do (a new rack for a new structure; the level found again).
void granolaHolDraw(GranolaTrackState &, uint32_t seed, int recipe);
void granolaHolDrawValues(GranolaTrackState &, int unit, uint32_t seed);
void granolaHolSwap(GranolaTrackState &, int unit, uint32_t seed);
// ATOMSMASH's: a MAKE (what: 1 the sequence, 2 the tone, 3 both; mode: AtomMakeMode), its sequence never the same as
// another ATOMSMASH track's of `g`; a factory channel (RECIPE). Each sets the track's DELAY and REVERB sends from the
// echo and the space GlitchScaper would give it.
void granolaAtomMake(GranolaTrackState &, const GranolaState &g, int what, int mode, uint32_t seed);
void granolaAtomRecipe(GranolaTrackState &, int recipe);   // a recipe as it is (k: atomRecipes())
// SHIFT + X, the SOURCE chosen, RECIPE: a whole patch from a recipe of `family` (-1: any), a little moved.
void granolaAtomDraw(GranolaTrackState &, int family, uint32_t seed);
// X held on a panel: its part from the family's recipes (1 the sequence, 2 the sound, 4 the glitch).
void granolaAtomPart(GranolaTrackState &, int parts, uint32_t seed);
std::string granolaAtomName(const GranolaTrackState &);
// CHOWN's: SHIFT + X, the SOURCE chosen, RECIPE: a whole patch from a recipe of `family` (-1: any), a little moved;
// X held: the pads' cursors placed anew; a stick: a cursor moved by (dx, dy) (PAD 1's Y scrubs its target).
void granolaChownDraw(GranolaTrackState &, int family, uint32_t seed);
void granolaChownPlace(GranolaTrackState &, uint32_t seed);
void granolaChownMove(GranolaTrackState &, int pad, float dx, float dy);
std::string granolaChownName(const GranolaTrackState &);
// TESTY's: SHIFT + X, the SOURCE chosen, RECIPE: a whole patch from a recipe of `family` (-1: any) that suits its inputs, a
// little moved, its pitches in the key; X held: the panel's part alone.
void granolaTestyDraw(GranolaTrackState &, int family, uint32_t seed, int root, int scale);
void granolaTestyPart(GranolaTrackState &, int panel, uint32_t seed, int root, int scale);
std::string granolaTestyName(const GranolaTrackState &);
// CIRCUITS's: likewise (a whole touch that suits what is fed; X held: the panel's part alone).
void granolaCircuitsDraw(GranolaTrackState &, int family, uint32_t seed);
void granolaCircuitsPart(GranolaTrackState &, int panel, uint32_t seed);
std::string granolaCircuitsName(const GranolaTrackState &);
// GARDEN's: likewise (a whole garden from a recipe of `family`, -1: any, a little moved; X held: the panel's part alone).
void granolaGardenDraw(GranolaTrackState &, int family, uint32_t seed);
void granolaGardenPart(GranolaTrackState &, int panel, uint32_t seed);
std::string granolaGardenName(const GranolaTrackState &);
// AUDREY's: likewise.
void granolaAudreyDraw(GranolaTrackState &, int family, uint32_t seed);
void granolaAudreyPart(GranolaTrackState &, int panel, uint32_t seed);
std::string granolaAudreyName(const GranolaTrackState &);
// LYRA's: likewise.
void granolaKnossosDraw(GranolaTrackState &, int family, uint32_t seed);
void granolaKnossosPart(GranolaTrackState &, int panel, uint32_t seed);
std::string granolaKnossosName(const GranolaTrackState &);
void granolaLyraDraw(GranolaTrackState &, int family, uint32_t seed);
void granolaLyraPart(GranolaTrackState &, int panel, uint32_t seed);
std::string granolaLyraName(const GranolaTrackState &);
// HUMUS's: likewise.
void granolaHumusDraw(GranolaTrackState &, int family, uint32_t seed);
void granolaHumusPart(GranolaTrackState &, int panel, uint32_t seed);
std::string granolaHumusName(const GranolaTrackState &);
// FUNC + X held (granola_vary.cpp): what the track plays varied inside its recipe -- HUMUS, LYRA, AUDREY, GARDEN, CIRCUITS, TESTY, CHOWN, ATOMSMASH, HOLOS, WEASEL, LILLIPUT, the
// SYNTH (in any MODE), or a SAMPLE track's cloud or mangle. Returns how far it went (0 .. 1): on HOLOS always
// sharp; elsewhere mostly a nudge, sometimes a turn, now and then nearly a new draw.
float granolaVary(GranolaTrackState &, uint32_t seed, int tempo = 120);   // (tempo: ATOMSMASH's, granolaAtomTempo)
float granolaVariationAmount(uint32_t seed);
// LOCKS (granola_locks.cpp). A lock's number: of a parameter of the cloud, MANGLER, BALLSY or FUGITIVE (GranolaPanCell and
// GranolaWidthCell too; a head's parameter: the selected head's); of a cell of another page (`play`: whose); -1: none.
int granolaLockOfParam(const GranolaTrackState &, int param);
int granolaLockOfCell(int play, int cell);
int granolaLockOfNotes();                                 // a BRICKLAYER track's notes, all together
int granolaLockOfLil(int channel, int cell);
int granolaLockOfPin(int source, int dest);            // WEASEL's PATCH
int granolaLockOfHolos(int unit, int param);
bool granolaLockable(int lock);                        // one there is
int granolaLockHere(const GranolaState &, bool shift); // the track page's chosen parameter's (-1: nothing to lock there)
bool granolaEnterPlays(const GranolaState &);          // ENTER plays there (HUMUS's footswitch, KNOSSOS's lights): FUNC + ENTER locks
void granolaToggleLock(GranolaTrackState &, int lock);
void granolaUnlockModule(GranolaTrackState &, int unit);   // a HOLOS module taken out by hand
// After any draw: what is locked as it was in `was`, with the LFO routes and the stick that move it.
void granolaKeepLocked(GranolaTrackState &, const GranolaTrackState &was);
void granolaRandomizeLfos(GranolaSound &, uint32_t &seed);   // the die: the four LFOs and the matrix
// X held on the LFO page: its tab alone (the LFOs, keeping every routed LFO running; or the matrix, from the running LFOs).
void granolaRandomizeLfoShapes(GranolaSound &, uint32_t &seed);
void granolaRandomizeMatrix(GranolaSound &, uint32_t &seed);
void granolaClearLfos(GranolaSound &);
// The right stick: its targets drawn anew, 3 to 10 MATRIX destinations no running LFO reaches (fewer when fewer are
// free), each its own distance and way, the turn back in the middle. Returns how many.
constexpr int GranolaStickLeast = 3, GranolaStickMost = 10;
int granolaDrawStick(GranolaSound &, uint32_t seed);
void granolaClearStick(GranolaSound &);
bool granolaStickTo(GranolaSound &, float turn);   // turned to `turn` (-1 .. 1); false: no targets, or already there
// The stick lets go of what a running LFO now reaches (an LFO switched on, a route set by hand). Returns how many.
int granolaStickYield(GranolaSound &);
inline bool granolaStickMoves(const GranolaSound &t, int dest) { return dest >= 0 && dest < GranolaDests && t.stick[size_t(dest)] != 0; }
// The LFO's value at `phase` (0 .. 1 cycles since it started): -1 .. 1. `held` is the sample and
// hold's current value, `drift` the smooth random's.
float granolaLfoValue(int shape, double phase, float held, float drift);
// The session key a recording suggests: its root (0 = C) and the scale (2 MINOR or 3 MAJOR), from
// the chroma of its tonal content (Krumhansl-Schmuckler). False when it has no clear pitch.
const char *granolaRootName(int);
// The BODY's six strings for a key: MIDI notes (root, fifth and octaves, the scale's third).
std::array<int, 6> granolaBodyNotes(int root, int scale);
// The consonant intervals HARMONY scatters grains over (semitones), for a key.
std::vector<int> granolaHarmonyIntervals(int scale);
} // namespace amalthea
namespace amalthea {
struct LifebloodSession;
// GRANOLA sessions (<bank>/slot-NN.granola, a text file): the key, the master effects, every track's
// sample and sound, the snapshots, and whether LIFEBLOOD is on. LIFEBLOOD's own network, snapshots
// and settings go beside it (slot-NN.lifeblood, LIFEBLOOD's format).
std::string granolaSessionPath(const std::string &root, int slot);
std::string granolaNetworkPath(const std::string &root, int slot);
bool saveGranola(const GranolaState &, const LifebloodSession &, const std::string &root, int slot, std::string &error);
// Reads a session into `g` (its samples' paths; the main loop loads them) and `network`.
bool loadGranola(GranolaState &g, LifebloodSession &network, const std::string &root, int slot, std::string &error);
std::array<uint8_t, GranolaSessionSlots> scanGranola(const std::string &root);
} // namespace amalthea
