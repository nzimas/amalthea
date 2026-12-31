#pragma once
// HOLOS, a GRANOLA source (docs/GRANOLA.md): a whole synthesizer assembled on the spot from the pieces of every other
// engine in Amalthea, after the holos node of VASCULAR (vascular-ios Core/Sources/VascularCore/Holos.swift).
//
// A HOLOS is a two-row Eurorack-style rack. The top row is the sound, left to right:
//   SEQ      what plays it: a drone, a VASCULAR line, a Turing machine, a Euclidean pattern, or chance -- in the key
//   VOICE    one of eight oscillators made from the other engines' ideas (WEASEL's complex oscillator, the 4-OP pair,
//            HIVE's swarm, a FIBER string, a RINGS-like modal body, RUSSOLO's intonarumori, LILLIPUT's no-input
//            loop), or one of the SYNTH's own engines (HYBRID, RINGS, FIBER, ANIMA, RUSSOLO, OBRADOR) played live
//   PARTNER  a second, continuous oscillator crossing the voice (ring, amplitude, phase or filter) -- CROSSED only
//   VCA      the contour the SEQ's gates open
//   A B C    up to three processors: colour (filters, gates, folders, combs, the BODY), motion (delays, glitches, the
//            native effects) and a space last, wired as a CHAIN, a FEEDBACK loop or a SPLIT
//   OUT      the level, the loop or the balance, the width
// The bottom row is the control: four modulators (LFO, FUNCTION, UNCERTAIN, LORENZ, FOLLOWER, BOUNCE), each patched
// by a lead to any knob of the rack; the nine MACROS (GRANOLA's MOD MATRIX reaches them: each moves one knob over a
// window of its travel, as VASCULAR's holos sliders do); a SCOPE.
//
// Everything structural (which modules, the layout) is drawn from a recipe; X held redraws a module's values,
// ENTER swaps it for another of its kind, SHIFT + X held draws a whole new synthesizer. Structure is made into a
// HolosRack off the audio thread; values are written into the running rack.
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
namespace amalthea {

constexpr int HolosPMax = 1000;      // every parameter is 0 .. HolosPMax (stepped ones: an index)
constexpr int HolosValues = 12;      // stored per module
constexpr int HolosShownMax = 10;    // knobs a module shows (the track page's ten cells)
constexpr int HolosMacros = 9;       // GRANOLA's MOD MATRIX: its first nine destinations
constexpr int HolosMods = 4;
constexpr int HolosScope = 96;

// The rack's places. Row 0 (the sound): SEQ .. OUT; row 1 (the control): the modulators, then MACROS and SCOPE,
// which are panels without parameters of their own. (Saved by number: append only.)
enum HolosUnit : int { HuSeq, HuVoice, HuPartner, HuVca, HuStageA, HuStageB, HuStageC, HuOut, HuMod1, HuMod2, HuMod3, HuMod4, HolosUnits };
constexpr int HolosPanelMacros = HolosUnits, HolosPanelScope = HolosUnits + 1, HolosPanels = HolosUnits + 2;
enum HolosLayout : int { HlChain, HlCrossed, HlFeedback, HlSplit, HolosLayouts };
enum HolosCross : int { HxRing, HxAmp, HxPhase, HxFilter, HolosCrosses };
enum HolosRole : int { HrNone, HrSeq, HrVoice, HrVca, HrColour, HrMotion, HrSpace, HrOut, HrMod };

// The kinds of module. (Saved by number: append only.)
enum HolosKind : int {
  HkNone,
  HkDrone, HkLine, HkTuring, HkEuclid, HkChance,                                        // SEQ
  HkComplex, HkOperator, HkSwarm, HkString, HkModal, HkRumore, HkNoInput, HkEngine,     // VOICE (PARTNER: the continuous ones)
  HkVca,
  HkLpg, HkFilter, HkLadder, HkFolder, HkComb, HkBody, HkDecimate, HkTape, HkDiffuse, HkEnsemble,   // processors
  HkNative,                                                                             // a native effect (sub: which)
  HkOut,
  HkLfo, HkFunction, HkUncertain, HkLorenz, HkFollower, HkBounce,                      // modulators
  // DRUMATIC's (docs/DRUMATIC.md), appended:
  HkPattern, HkFollow,                                                                  // SEQ: a drum pattern; a row answering another
  HkKick, HkSnare, HkHats, HkClang, HkBurst, HkClap,                                    // VOICE: the drums
  HkLink,                                                                               // modulator: another row's signal
  HolosKinds
};
inline bool holosIsMod(int kind) { return (kind >= HkLfo && kind <= HkBounce) || kind == HkLink; }
inline bool holosIsDrum(int kind) { return kind >= HkKick && kind <= HkClap; }

struct HolosModule {
  int16_t kind = HkNone;
  int16_t sub = 0, sub2 = 0;   // ENGINE: the engine and its recipe; NATIVE: which effect; LINE: its style
  uint32_t seed = 0;           // its own draws (a LINE's melody, a string's grain, a TURING's register)
  std::array<int16_t, HolosValues> v{};
};
// A macro: which knob it moves, over which window (lo may be above hi: the knob moves the other way).
struct HolosRoute { int8_t unit = -1, param = 0; int16_t lo = 0, hi = HolosPMax; };
struct HolosPatch {
  std::array<HolosModule, HolosUnits> unit{};
  int16_t layout = HlChain, recipe = 0;
  int16_t space = 300;   // the recipe's space (0 .. 1000): GRANOLA's REVERB send
  std::array<HolosRoute, HolosMacros> macro{};
  int16_t family = 0;    // whose recipes: 0 HOLOS's (GRANOLA), 1 DRUMATIC's drums
};

// ---- what a module is (the screen, the editor and the draws ask)
const char *holosKindName(int kind, int sub = 0);   // "COMPLEX", a native effect's label, an engine's name
int holosKindRole(int kind);
const char *holosUnitName(int unit);                 // "SEQ", "VOICE", .. "MOD 1"; MACROS, SCOPE
int holosModuleHp(const HolosModule &);              // its width on the rack, in HP
int holosShown(const HolosModule &, int *list);      // the parameters its knobs show, in order (up to 10)
const char *holosParamName(const HolosModule &, int param);
int holosParamSteps(const HolosModule &, int param); // 0: continuous; else how many choices
bool holosParamCentred(const HolosModule &, int param);
bool holosParamMovable(const HolosModule &, int param);   // a modulator or a macro may move it
std::string holosParamText(const HolosModule &, int param, int value, bool synced = false);   // synced: DRUMATIC (rates as divisions)
void holosStep(HolosModule &, int param, int dir);   // one click of LEFT / RIGHT
float holosBar(const HolosModule &, int param);      // 0 .. 1
uint32_t holosColour(int kind);                      // the panel's colour
// A modulator's TARGET (its last parameter): the knob it moves, as unit * 16 + parameter; the targets it may take.
constexpr int HolosTargetParam = 11;
int holosTargets(const HolosPatch &, int self, int *list, int max);
std::string holosTargetText(const HolosPatch &, int target);
std::string holosMacroName(const HolosPatch &, int macro);   // "FOLD COMPLEX"

// ---- the recipes and the draws (deterministic for a seed)
int holosRecipes();
const char *holosRecipeName(int recipe);
void holosDraw(HolosPatch &, uint32_t seed, int recipe);          // a new synthesizer (-1: any recipe)
// DRUMATIC's drum recipes: a row drawn whole (-1: any recipe); a recipe's role (DrumKick .. DrumTexture), its name.
enum HolosDrumRole : int { DrumKick, DrumSnare, DrumHats, DrumMetal, DrumNoise, DrumPerc, DrumTexture, DrumPulse, DrumRoles };
const char *holosDrumRoleName(int role);
int holosDrumRecipes();
const char *holosDrumRecipeName(int recipe);
int holosDrumRecipeRole(int recipe);
int holosDrumRecipeOfRole(int role, uint32_t seed);              // one of the recipes of a role
// A whole row drawn from a drum recipe. `row`: which of DRUMATIC's rows it is (a FOLLOW or a LINK listens to another).
void holosDrawDrum(HolosPatch &, uint32_t seed, int recipe, int row = -1);
// DRUMATIC's FEEL of a row's rhythm (ROW SETTINGS, RHYTHM): DENSITY, the share of a PATTERN's steps that play (a
// FOLLOW: how often it answers), slow at first (rhythm_shape.hpp); COMPLEXITY, how often the rhythm plays up (a flipped step, a fill, a skip ahead, a
// stop and start, a little loop, a rush or a drag: a PATTERN's CHAOS); RATCHETS, whether hits repeat at all, and how
// often (a PATTERN's RATCHET). Every new rhythm is drawn within it; changed, it moves the rhythm playing.
struct HolosFeel {
  int16_t density = 400, complexity = 0, ratchet = 250;   // 0 .. 1000
  bool ratchets = false;
  int16_t swell = 500;                                    // how far smooth noise moves how hard its hits are (habits.hpp); 0 in sessions from before it
  bool operator==(const HolosFeel &o) const { return swell == o.swell && density == o.density && complexity == o.complexity && ratchet == o.ratchet && ratchets == o.ratchets; }
};
void holosApplyFeel(HolosPatch &, const HolosFeel &);
// The DENSITY a PATTERN needs for `share` of its steps (at least one), as near as its weights allow.
int holosDensityFor(const HolosModule &seq, float share);
void holosDrawRhythm(HolosPatch &, uint32_t seed, int row = -1, const HolosFeel *feel = nullptr);  // the SEQ alone anew: a new rhythmic structure
void holosFixRows(HolosPatch &, int row);                         // no FOLLOW or LINK listening to its own row
bool holosEchoes(const HolosPatch &);                             // a delay among its processors (TAPE, or a native that repeats)
const char *holosNameOf(const HolosPatch &);                      // its recipe's name, whichever family
// A drum voice's TUNE (0 .. 1) in Hz; a pattern's DIVISION in sixteenths (1/4 = 4).
float holosDrumHz(int kind, float tune);
float holosDivisionSteps(int division);
// STYLES: ten loose shapes, then the structured figures of rhythm_shape.hpp (append only: sessions keep a STYLE's number).
constexpr int HolosLooseStyles = 10, HolosPatternStyles = 15, HolosDivisions = 6, HolosPatternMax = 32;
const char *holosPatternStyleName(int style);
// A PATTERN's steps for its seed, STYLE and length: each a weight (it plays where DENSITY reaches it) and an accent's.
// beat: the steps in a beat (holosPatternBeat of its division), for the structured figures.
void holosDrumWeights(uint32_t seed, int style, int len, float *weight, float *accent, int beat = 4);
int holosPatternBeat(int division);
// The steps a PATTERN plays at its DENSITY (bit i: step i), its length and division: what makes two rhythms the same.
uint32_t holosPatternHits(const HolosModule &seq, int *len = nullptr);
// DRUMATIC's clock divisions for anything that cycles (LFOs, UNCERTAIN): slowest (4 BARS) first. A cycle's length in
// beats; a knob (0 .. 1) as a division; a rate in Hz (at 120 BPM) as the nearest division.
constexpr int HolosSyncDivisions = 12;
float holosSyncBeats(int division);
const char *holosSyncName(int division);
int holosSyncOfKnob(float knob);
int holosSyncOfHz(float hz);
void holosDrawValues(HolosPatch &, int unit, uint32_t seed);      // one module's values anew (its kind kept)
void holosSwap(HolosPatch &, int unit, uint32_t seed);            // another module of its kind in its place
void holosDrawMacros(HolosPatch &, uint32_t seed);
// After a draw: these knobs (unit, parameter) as they were in `was`; a module that left comes back with its locked knob.
void holosKeep(HolosPatch &, const HolosPatch &was, const std::vector<std::pair<int, int>> &knobs);
// A variation within the patch's recipe: `amount` 0 (the same) .. 1 (as far as a new draw of the recipe); the
// sharper, the likelier the shape itself changes.
void holosVary(HolosPatch &, uint32_t seed, float amount);
void holosCheck(HolosPatch &);                                    // every value in its range (a session read)
// Whether two patches need different racks (anything but values differs).
bool holosSameStructure(const HolosPatch &, const HolosPatch &);

// ---- the sound
// What a row of DRUMATIC tells the others (HkFollow, HkLink): its hits in the last render (frames from its start)
// and its level.
struct HolosRowSignal {
  std::array<double, 16> at{};std::array<float, 16> velocity{};int hits = 0;   // each hit's place on the transport (frames)
  float level = 0;   // the output's envelope, 0 .. 1
  float env = 0;     // the voice's contour, 0 .. 1
};
constexpr int HolosRowsMax = 8;
// The SEQ's memory, what it has made up while playing: a TURING's register, EUCLID's walk, CHANCE's last degree.
// (DRUMATIC's snapshots keep it.)
struct HolosSeqMemory {
  std::array<int8_t, 16> reg{};
  int16_t walk = 0, degree = 0;
  bool operator==(const HolosSeqMemory &o) const { return reg == o.reg && walk == o.walk && degree == o.degree; }
};
struct HolosCtx {
  int root = 0, scale = 0;          // the session key (scale: core's scale index)
  // DRUMATIC: the shared clock (frame >= 0: the SEQ follows `bpm` and the transport's frame, so every row steps
  // together; SWING delays the off sixteenths), and the rows' signals (the ones rendered before this one, this
  // render's; the rest, the last render's).
  double frame = -1;float bpm = 0, swing = 0;
  float swell = 0;                  // the FEEL's: how hard hits are, by smooth noise
  int direction = 0;                // the order a PATTERN walks its steps (the TRACKER's directions: 0 FORWARD)
  const HolosRowSignal *rows = nullptr;int self = -1;
  int transpose = 0;                // semitones (TUNE, OCTAVE)
  std::array<float, HolosMacros> macro{};   // GRANOLA's LFOs on the macros, -1 .. 1
  bool running = false;             // the track plays (stopped, nothing is rendered; started, the SEQ starts again)
  uint32_t trim = 0;                // a serial: changed, the level is found again quickly
  // DRUMATIC's PERFORMANCE (drumatic_perf.hpp): a PATTERN whose steps this row plays instead of its own (SHUFFLE),
  // and a jump back on the transport (a STUTTER or REPEAT: the steps from here on play again).
  const HolosModule *seqFrom = nullptr;
  bool rewind = false;
  bool hush = false;                // GATE: the SEQ steps on, but its hits do not sound (what rings rings on)
  const HolosSeqMemory *restore = nullptr;   // given once: the SEQ takes this memory back (a snapshot recalled)
};
struct HolosView {
  std::array<float, HolosUnits> act{};                                 // each module's activity, 0 .. 1
  std::array<std::array<float, HolosValues>, HolosUnits> knob{};      // each knob as it is now (moved), 0 .. 1
  std::array<float, HolosMods> mod{};                                  // each modulator's output, -1 .. 1
  std::array<float, HolosMacros> macro{};                              // each macro's offset, -1 .. 1
  std::array<float, HolosScope> scope{};                               // the output, -1 .. 1
  std::array<int8_t, 16> pattern{};int patternLength = 0, step = 0;   // the SEQ's steps (degrees, -1 a rest)
  std::array<int8_t, HolosPatternMax> drum{};int drumLength = 0, drumStep = -1;   // a PATTERN's or FOLLOW's steps: 0 rest, 1 hit, 2 accent
  float gate = 0, env = 0, out = 0;
  int note = -1;
  uint64_t serial = 0;              // the rack's (0: none)
  HolosSeqMemory memory{};          // the SEQ's memory now
};
// One rack: the structure of a patch made into running modules. Made off the audio thread (it allocates); render
// and view on it only.
class HolosRack {
public:
  static std::shared_ptr<HolosRack> make(const HolosPatch &, int root, int scale, uint64_t serial);
  ~HolosRack();
  // n frames (a multiple of 32), stereo interleaved, written. `live`: the patch as it is now (its values are used
  // where its structure matches the rack's).
  void render(const HolosPatch &live, const HolosCtx &, float *out, int n);
  const HolosView &view() const;
  const HolosRowSignal &signal() const;   // this render's hits and level (DRUMATIC)
  const HolosPatch &built() const;
  int root() const;
  int scale() const;
  uint64_t serial() const;
  size_t bytes() const;             // memory it holds
  struct Impl;
private:
  HolosRack();
  std::unique_ptr<Impl> impl;
};
} // namespace amalthea
