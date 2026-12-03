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
enum ManglerParam : int { MgPosition = GranolaParams, MgTravel, MgLength, MgSplice, MgGlitch, MgDirection, MgCrush, MgEcho, MgEchoTime, MgVoices, GranolaAllParams };
constexpr int ManglerParams = GranolaAllParams - GranolaParams;
constexpr bool granolaIsMangler(int p) { return p >= MgPosition && p < GranolaAllParams; }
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
constexpr int granolaCellParam(int cell, bool mangler = false) {
  constexpr int order[GranolaCells] = {GPosition, GScan, GSize, GDensity, GSpray, GShape, GHarmony, GBody, GPitch, GLevel};
  constexpr int mangle[GranolaCells] = {MgPosition, MgTravel, MgLength, MgSplice, MgGlitch, MgDirection, MgCrush, MgEcho, GPitch, GLevel};
  return cell >= 0 && cell < GranolaCells ? (mangler ? mangle[cell] : order[cell]) : (mangler ? int(MgPosition) : int(GPosition));
}
// The cell a parameter sits in (in either mode's order: a track of the other mode keeps the place).
constexpr int granolaCellOf(int param) {
  for (int k = 0; k < GranolaCells; ++k) if (granolaCellParam(k) == param || granolaCellParam(k, true) == param) return k;
  return 0;
}
// What a cell edits and shows with SHIFT held (`param` is the cell's own parameter).
constexpr int granolaShifted(int param, bool shift, bool mangler = false) {
  return !shift ? param : param == GBody ? int(GTone) : param == GLevel ? GranolaPanCell : param == GSpray ? GranolaWidthCell
       : param == MgEcho ? int(MgEchoTime) : (mangler && param == GPitch) ? int(MgVoices) : param;
}
int granolaPitchSemitones(float value);   // PITCH: -24 .. 24 semitones, 0 at the centre
constexpr float granolaPitchStep = 1.f / 48;
const char *granolaParamName(int);
std::string granolaParamValue(int param, float value);   // as the popup shows it ("120 MS", "x0.5 >")
float granolaParamDefault(int);
// What an LFO may move: every parameter but LEVEL and PITCH (and MANGLER's VOICES).
constexpr bool granolaLfoTarget(int p) { return (p >= 0 && p < GLevel) || (p >= MgPosition && p <= MgEchoTime); }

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
enum GranolaSetting : int { GsSource, GsSample, GsMode, GsTune, GsFine, GsPan, GsWidth, GsRing, GsFilter, GsCutoff, GsResonance, GsDelay, GsReverb, GsMinLoop, GsEngine, GsFadeIn, GsFadeOut, GranolaSettings };
// TRACK SETTINGS' tabs (SHIFT + F1 / F2): SOURCE (SOURCE, ENGINE, SAMPLE or SYNTH, MODE, MIN LOOP), TONE
// (TUNE, FINE, RING, the filter), MIX (PAN, WIDTH, the sends), FADE (FADE IN, FADE OUT).
enum GranolaTrackTab : int { TtSource, TtTone, TtMix, TtFade, GranolaTrackTabs };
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
const char *granolaDestName(int, bool mangler = false);
constexpr int granolaDestOfParam(int p) { return p >= GPosition && p <= GTone ? p : p >= MgPosition && p <= MgEchoTime ? p - MgPosition : -1; }
constexpr int granolaParamOfDest(int d, bool mangler) { return d >= 0 && d <= GdTone ? (mangler ? MgPosition + d : d) : -1; }
// Each cell: how far an LFO moves a destination, -100 .. 100 (% of half its travel, each way).
using GranolaMatrix = std::array<std::array<int8_t, GranolaLfos>, GranolaDests>;
std::string granolaRateText(float hz);
constexpr float GranolaRateMin = 0.03f, GranolaRateMax = 4.5f;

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
// The SYNTH's ENGINE: the HYBRID (4-OP + HIVE), or one of the TRACKER's (RINGS, FIBER, ANIMA, RUSSOLO,
// their families the recipes; OBRADOR). Saved by number: append only.
enum GranolaSynthEngine : int { GeHybrid, GeRings, GeFiber, GeAnima, GeRussolo, GeObrador, GranolaSynthEngines };
const char *granolaSynthEngineName(int);
struct GranolaSynth {
  int engine = GeHybrid;
  int recipe = 0;   // the engine's
  uint32_t seed = 0, lineSeed = 0;   // 0: never drawn
  std::array<int16_t, GranolaSynthValues> value{};   // the hybrid's exposed parameters (granola_synth.h)
  GranolaLineDesign line;
  bool operator==(const GranolaSynth &o) const { return engine == o.engine && recipe == o.recipe && seed == o.seed && lineSeed == o.lineSeed && value == o.value && line == o.line; }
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

// A track's sound (a SNAPSHOT holds it, with the rest of the track: GranolaSnapshot).
struct GranolaSound {
  std::array<float, GranolaParams> value{};
  std::array<float, ManglerParams> mangle{};   // MANGLER's values (at() reaches both kinds)
  uint32_t mangleSeed = 0;   // MANGLER's design: the splice order, the voices' intervals, the ECHO's heads (0: never drawn)
  int tune = 0;          // semitones, -24 .. 24 (tuning a sample to the others, by ear)
  int fine = 0;          // cents, -50 .. 50
  float pan = 0;         // -1 .. 1
  float width = 0.6f;    // each grain's place in the stereo field
  float ring = 0.55f;    // BODY decay
  int filter = GfOff;    // the multimode filter: mode, cutoff and resonance (0 .. 1)
  float cutoff = 0.7f, resonance = 0.3f;
  float delay = 0;        // sends to the master DELAY and REVERB (post LEVEL and PAN)
  float reverb = 0.25f;
  std::array<GranolaLfo, GranolaLfos> lfo{};
  GranolaMatrix mod{};
  bool lfoOff = false;   // A held: the LFOs and the MATRIX switched off, kept as they are (the die replaces them)
  bool hasLfos() const;              // an LFO that runs and a route from it, switched on or not
  bool modulates(int dest) const;   // an LFO that runs reaches it (never while switched off)
  float &at(int p) { return granolaIsMangler(p) ? mangle[size_t(p - MgPosition)] : value[size_t(p)]; }
  float at(int p) const { return granolaIsMangler(p) ? mangle[size_t(p - MgPosition)] : value[size_t(p)]; }
  GranolaSound();
};
struct GranolaTrackState : GranolaSound {
  std::string path, name; // the sample (empty: none); name: the recipe's in SYNTH
  bool synth = false;     // SOURCE: the SYNTH (its line rendered by the hybrid, then granulated)
  bool mangler = false;   // MODE: the sample through MANGLER instead of the cloud (a SAMPLE track only)
  bool mangling() const { return mangler && !synth; }
  int octave = 0;   // OCTAVE, -3 .. 3
  int minLoop = GranolaMinLoopDefault;   // MANGLER's MIN LOOP (a step of granolaMinLoopSeconds)
  int fadeIn = 0, fadeOut = 0;   // FADE IN and FADE OUT (steps of granolaFadeSeconds)
  GranolaSynth syn;
  uint64_t synthSerial = 0;   // the SYNTH changed: render it again
  std::vector<GranolaNote> steps;int stepTicks = 0;   // the rendered line, for the screen
  bool filled() const { return synth || !path.empty(); }
  bool playing = false;   // PLAY starts and stops this track; SHIFT + PLAY every track
  bool mute = false, solo = false;   // the MIXER's
  double seconds = 0;
  std::vector<float> peaks;   // the waveform, 0 .. 1, a column each
};

// The master DELAY, REVERB and COMPRESSOR (the TRACKER's), 0 .. 100 each.
struct GranolaFx {
  int delayTime = 55, delayFeedback = 50, delayTone = 50, delayLevel = 80;   // TONE: 0 dark .. 50 flat .. 100 bright (build 115)
  int reverbDecay = 35, reverbPredelay = 10, reverbWidth = 100, reverbLow = 80, reverbHigh = 65, reverbLevel = 80;
  // The master COMPRESSOR, the TRACKER's (same curves). THRESHOLD 100 barely touches the mix.
  int compThreshold = 100, compRatio = 13, compAttack = 43, compRelease = 44;
  bool operator==(const GranolaFx &o) const;
  bool operator!=(const GranolaFx &o) const { return !(*this == o); }
};
// SESSION SETTINGS (Enter on SESSIONS): three tabs, F1 / F2 between them.
// OUTBOX is shown only while an OUTBOX 8 is connected (granolaSettingsTabCount).
enum GranolaSettingsTab : int { GtKey, GtDelay, GtReverb, GtCompressor, GtOutbox, GranolaSettingsTabs };
int granolaSettingsTabCount(const struct GranolaState &);
// OUTBOX 8 (docs/OUTBOX8.md): what goes to its outputs. The six tracks (with LIFEBLOOD on, lane k of
// its network, which carries track k where it passes straight) and the whole MIX; each to OFF, one
// output (1..8) or a pair (outbox.hpp's destinations). Every destination a track goes to carries its
// own DELAY, REVERB and COMPRESSOR, fed by the sends of the tracks there. GoDelay and GoReverb: before
// build 112 the returns had outputs of their own; their places stay (sessions keep nine), unused.
enum GranolaOutboxSource : int { GoTrack1, GoDelay = 6, GoReverb, GoMix, GranolaOutboxSources };
using GranolaOutboxRoutes = std::array<uint8_t, GranolaOutboxSources>;
constexpr GranolaOutboxRoutes granolaOutboxDefault() { return {1, 2, 3, 4, 5, 6, 0, 0, 0}; }   // the tracks on 1..6
constexpr int GranolaOutboxRows = GranolaTracks + 1;   // the OUTBOX tab: the six tracks, then the MIX
constexpr int granolaOutboxSourceOfRow(int row) { return row < GranolaTracks ? row : GoMix; }
// The COMPRESSOR's units (the TRACKER's curves): linear threshold, ratio, smoothing times in seconds.
float granolaCompThreshold(int v);
float granolaCompRatio(int v);
float granolaCompAttackSeconds(int v);
float granolaCompReleaseSeconds(int v);
// How long the DELAY's and the REVERB's tails take to fall by 1/e (seconds), from their settings: the
// OUTBOX 8 shares their return among the tracks that fed them for that long.
float granolaDelayTail(const GranolaFx &);
float granolaReverbTail(const GranolaFx &);
int granolaSettingsFields(int tab);
const char *granolaSettingsTabName(int tab);
const char *granolaSettingsFieldName(int tab, int field);
std::string granolaSettingsValue(const struct GranolaState &, int tab, int field);
float granolaSettingsBar(const struct GranolaState &, int tab, int field);   // 0 .. 1, -1: no bar
bool granolaSettingsCentred(int tab, int field);   // its bar grows from the middle (the DELAY's TONE)
void granolaSettingsStep(struct GranolaState &, int tab, int field, int d, bool coarse);
constexpr int GranolaSnapshots = 32, GranolaSessionSlots = 64;
struct LifebloodState;struct LifebloodSession;
// A SNAPSHOT: the whole machine as it was stored. Every track as it was set (its sound, its sample or
// SYNTH, MODE, MIN LOOP, OCTAVE, LEVEL, MUTE and SOLO), the key, the master DELAY, REVERB and
// COMPRESSOR, the OUTBOX routing, LIFEBLOOD on or off and its network with its settings. Not the
// transport: recalling one never starts or stops a track. A session saved before build 111 holds
// only the sounds (`whole` false): such a snapshot recalls those and leaves the rest as it is.
struct GranolaSnapshot {
  std::array<GranolaTrackState, GranolaTracks> track{};   // (the runtime parts left empty)
  bool whole = false;
  int root = 0, scale = 2;bool keySet = false;
  GranolaFx fx;
  GranolaOutboxRoutes outbox = granolaOutboxDefault();
  bool lifeblood = false;
  std::shared_ptr<const LifebloodState> network;   // LIFEBLOOD's (null: none was taken)
};

// A sample the picker offers: its shelf (a folder under the card's AMALTHEA/SAMPLES) and its file.
struct GranolaEntry { std::string path, name; };
struct GranolaShelf { std::string name; std::vector<GranolaEntry> entries; };

struct GranolaState {
  std::array<GranolaTrackState, GranolaTracks> track{};
  int root = 0, scale = 2;    // the session's key (scale numbers as the TRACKER's: 2 MINOR, 3 MAJOR)
  bool keySet = false;        // the key was chosen (by hand; samples are tuned to it with PITCH)
  void playAll(bool on) { for (auto &t : track) t.playing = on; }
  bool anyPlaying() const { for (auto &t : track) if (t.playing) return true; return false; }
  bool anySolo() const { for (auto &t : track) if (t.solo) return true; return false; }
  // Heard: not muted and, while any track is soloed, soloed itself (the TRACKER's rule).
  bool audible(int k) const { const auto &t = track[size_t(k)]; return !t.mute && (t.solo || !anySolo()); }
  // The MIXER (FUNC + bottom-middle): the selected track's row (0 LEVEL, 1 MUTE, 2 SOLO) and ENTER's edit.
  int mixerField = 0;bool mixerEdit = false;
  int selected = 0;           // the track shown
  int param = GPosition;      // the cell's parameter the cross changes (granolaCellParam)
  // The value popup's bar: the parameter it shows (or GranolaPanCell, GranolaWidthCell), for notice `shownSerial`.
  int shown = -2;uint64_t shownSerial = 0;
  int octaveMove = 0;         // the last OCTAVE move: 1 up, -1 down, 0 at its limit (the popup's arrow)
  int setting = GsSource;     // TRACK SETTINGS' row
  bool rendering = false;     // a SYNTH render is under way (the main loop sets it)
  // The LFO page (A): tab 0 LFOS (rows: an LFO's SHAPE, RATE, PHASE, four times), tab 1 MATRIX
  // (rows: destinations, columns: LFOs; ENTER edits the cell). Row -1 is the die.
  int lfoTab = 0, lfoRow = 0, lfoColumn = 0;bool lfoEdit = false;
  GranolaFx fx;
  int settingsTab = 0, settingsField = 0;   // SESSION SETTINGS' tab and row
  // SNAPSHOTS: the whole machine (GranolaSnapshot), stored and recalled in the session.
  std::array<GranolaSnapshot, GranolaSnapshots> snapshots{};
  std::array<bool, GranolaSnapshots> stored{};
  int snapshotSlot = 0, activeSnapshot = -1;
  // SESSIONS: the main loop reads and writes the files (1 load, 2 save the selected slot).
  int sessionSlot = 0, activeSession = -1, sessionRequest = 0;
  std::array<uint8_t, GranolaSessionSlots> sessionState{};   // 0 empty, 1 saved, 2 damaged
  // The picker: shelves of samples and the cursor. The main loop fills the shelves and plays the
  // highlighted sample (the audition) whenever the cursor rests on one.
  std::vector<GranolaShelf> shelves;
  int shelf = 0, entry = 0;
  std::string problem;        // why there is nothing to pick ("NO SD CARD")
  bool lifeblood = false;     // Y was pressed: the tracks play through the LIFEBLOOD network
  GranolaOutboxRoutes outbox = granolaOutboxDefault();   // OUTBOX 8 routing (saved with the session)
  bool outboxPresent = false;  // an OUTBOX 8 is streaming (the main loop sets it)
  std::string outboxStatus;    // "OS 1.00E" or what its profile does to the outputs
  std::array<float, 8> outboxMeter{};   // each output's level (from the audio)
  // What the audio reports back (the main loop copies it): each track's playhead (0 .. 1), its
  // parameters as the LFOs move them, recent grains for the screen, and its level.
  std::array<float, GranolaTracks> head{};
  std::array<std::array<float, GranolaAllParams>, GranolaTracks> live{};
  // MANGLER's picture: the loop (start and length, 0 .. 1 of the sample), its pieces, the voices' places.
  struct Mangle { float start = 0, length = 1; int pieces = 1, voices = 1; std::array<float, 3> head{}; };
  std::array<Mangle, GranolaTracks> mangle{};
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
  std::string loadPath;int loadTrack = 0;
  bool loading = false;       // a load is in progress (the main loop sets and clears it)
  std::array<uint64_t, GranolaTracks> heads{};   // POSITION set by hand (the playhead jumps there)
  std::array<uint64_t, GranolaTracks> reload{};  // a snapshot set the track's sample: load `path` (or none)
};
// SNAPSHOTS: store the machine in `slot` (LIFEBLOOD's network from `network`, when given) and recall it
// (`network` takes LIFEBLOOD's part; the caller bumps its generation). Recall asks the main loop for
// the samples that differ and the SYNTH renders the change needs.
void granolaStoreSnapshot(GranolaState &, int slot, const LifebloodSession *network);
void granolaRecallSnapshot(GranolaState &, int slot, LifebloodSession *network);

// A parameter's value as the track plays it: MANGLER's LENGTH and SPLICE with MIN LOOP applied.
std::string granolaParamValue(const GranolaState &, int track, int param, float value);
// The draws behind X and A. Deterministic for a given seed.
void granolaRandomize(GranolaSound &, uint32_t &seed);
void granolaRandomizeMangler(GranolaSound &, uint32_t &seed);   // X on a MANGLER track
void granolaRandomizeLfos(GranolaSound &, uint32_t &seed);   // the die: the four LFOs and the matrix
void granolaClearLfos(GranolaSound &);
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
