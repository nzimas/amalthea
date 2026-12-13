#pragma once
// TESTY (docs/TESTY.md): our recreation of AudioThing's Arguments as a GRANOLA source. Two signals, A and B, are turned
// into voltages, joined by an ARGUMENT (A + B, A x B, A / |B| ...), bent by a FUNCTION (a logarithm, a root, a slope
// ...) and filtered. A is a sample or another track (or nothing: TESTY is then a generator); B is its own GENERATOR,
// which also sweeps the filter, or a sample or another track. The values are Arguments' own controls, 0 .. 1 in their
// own laws, so a setting of the plug-in is a patch as it is (tools/testy_check.cpp compares the two).
#include <array>
#include <cstdint>
#include <string>
namespace amalthea {

enum TestyValue : int {
  // ARGUMENT
  TvArgument, TvFunction, TvGainA, TvGainB, TvMix, TvOutput, TvSoftClip, TvOversample,
  // GENERATOR
  TvWave, TvMode, TvFreq, TvSync, TvPhase, TvFuzzy, TvTrim, TvRoulette,
  // FILTER
  TvFilterOn, TvFilter, TvCutoff, TvResonance, TvToCutoff, TvToResonance,
  TestyValues
};
enum TestyArgument : int { TaA, TaB, TaSum, TaAMinusB, TaBMinusA, TaProduct, TaMagnitude, TaRatio, TaRatio10, TestyArguments };
enum TestyFunction : int { TfLog, TfRoot, TfLine, TfSquare, TfSlopeSoft, TfSlope, TestyFunctions };
enum TestyWave : int { TwSine, TwTriangle, TwRampUp, TwRampDown, TwSquare, TwSineUp, TwSineDown, TwExpUp, TwExpDown, TwHold, TestyWaves };
constexpr int TestyFilters = 8, TestySyncs = 26, TestyOversamples = 5;   // filters: LOW, HIGH, BAND, NOTCH, each of 2 then 4 poles

int testySteps(int value);              // its choices (0: continuous)
const char *testyValueName(int value);
std::string testyValueText(const struct TestyPatch &, int value);
float testyBar(const struct TestyPatch &, int value);   // 0 .. 1
bool testyCentred(int value);                           // its bar grows from the middle
void testyStep(struct TestyPatch &, int value, int dir, bool coarse);
const char *testyArgumentName(int argument);
const char *testyFunctionName(int function);

struct TestyPatch {
  std::array<float, TestyValues> v{};
  int16_t recipe = -1;   // the recipe it was drawn from (-1: none)
  int choice(int value) const { return int(v[size_t(value)] + .5f); }
  bool operator==(const TestyPatch &o) const { return v == o.v && recipe == o.recipe; }
  bool operator!=(const TestyPatch &o) const { return !(*this == o); }
};
void testyDefaults(TestyPatch &);   // the plug-in's own
void testyCheck(TestyPatch &);      // every value into its range, every choice whole

// The controls' laws.
float testyGain(float v);           // 0 .. 4, 1 at the middle
float testyTrim(float v);           // .063 .. 1
float testyCutoffHz(float v);       // 20 Hz .. 20 kHz
float testyOscHz(float v);          // OSC: .1 Hz .. 20 kHz
float testyLfoHz(float v);          // LFO, SYNC off: .01 .. 50 Hz
float testyOscValue(float hz);      // the control that gives an OSC frequency
double testySyncBars(int step);     // LFO, SYNC on: a cycle's length in bars

// The RECIPEs, in families named for what they do (tools/testy_recipes.py): each began as a factory setting of the
// plug-in's. `inputs`: what is fed (0 nothing, 1 A, 2 A and B): with nothing only those that play by themselves are
// drawn; with an input those that use it; the DUETs, made for two, only when both are.
int testyRecipes();
void testyRecipe(TestyPatch &, int k);
std::string testyRecipeName(int k);   // "DRUMS / HOLLOW BODY" ("TESTY": none)
bool testyAlone(int k);
bool testyDuet(int k);
int testyFamilies();
const char *testyFamilyName(int family);
int testyFamilyOf(const TestyPatch &);                    // -1: none
int testyFamilyNext(int family, int dir, int inputs);     // the next family with a recipe for that
// A patch from a recipe of `family` (-1: any), its continuous values moved by up to `move` of their range.
void testyDraw(TestyPatch &, int family, uint32_t seed, float move, int inputs);
void testyVary(TestyPatch &, uint32_t seed, float amount, int inputs);   // FUNC + X: a variation in its family
// X held on a panel: that part from its family's recipes (0 the argument, 1 the generator, 2 the filter).
void testyDrawPart(TestyPatch &, int part, uint32_t seed, int inputs);

constexpr int TestyMacros = 9;   // the MOD MATRIX's first nine
const char *testyMacroName(int m);
int testyMacroValue(int m);      // the value it moves

constexpr int TestyScope = 96;
struct TestyView {
  std::array<float, TestyScope> a{}, b{}, out{};   // the last of each, -1 .. 1
  float generator = 0, cutoff = 0;                  // now: the generator (0 .. 1), the filter (0 .. 1 of its travel)
  uint32_t serial = 0;
};
struct TestyCtx {
  const float *a = nullptr, *b = nullptr;   // stereo, interleaved (a null: silence; b null: the GENERATOR is B)
  bool sidechain = false;                   // B is b (silence when it is null), not the GENERATOR
  double tempo = 120, seconds = 0;          // the clock a synced LFO is locked to
  bool clocked = false;
  bool running = true;                      // stopped: the GENERATOR stands still
  int transpose = 0;                        // semitones: the GENERATOR as OSC
  std::array<float, TestyMacros> macro{};
};
void testyWarm();   // builds the shared tables (once; never on the audio thread)
class TestyVoice {
public:
  void reset(uint32_t seed, float rate = 44100);   // from silence
  void render(const TestyPatch &, const TestyCtx &, float *out, int n);   // n stereo frames (written, not added)
  const TestyView &view() const { return seen; }
private:
  struct Glide { float now = 0, to = 0, step = 0;int left = 0;void aim(float v, int n) { if (v == to && n > 0) return;to = v;left = n;if (n > 0) step = (to - now) / float(n); else now = to; }
                 float next() { if (left > 0) now = --left ? now + step : to;return now; } };
  struct Svf { float s1[2]{}, s2[2]{};float g = 1, r = 1, d = 1;
               void tune(float rate, float hz, float res);
               void run(float x, int c, float &low, float &band, float &high); };
  struct Half { float up[2][7]{}, down[2][6]{}, late[2]{}; };   // a 2x stage's all-pass chains
  struct Wander { float phase = 0, hz = 3, held = 0, smooth = 0; };
  float random();
  void frequency(const TestyPatch &, const TestyCtx &);
  float generator(int wave);
  void core(const TestyPatch &, bool sidechain, float *a, const float *b);
  float rate = 44100, coreRate = 44100;
  int factor = -1;            // the oversampling running (stages)
  uint32_t rng = 1;
  double phase = 0, phaseStep = 0;
  float held = 0, wave100 = 0, pole = 0, holdPole = 0;bool upper = false;
  Wander fuzz, drift[2][2];float fuzzPhase = 0, fuzzSine = 0, level[2][2] = {{1, 1}, {1, 1}}, sagTo[2][2]{}, sagStep[2][2]{};
  Glide gainA, gainB, trim, output, mix, soft, filterOn, hz, fuzzy, toCutoff, toResonance, cutoff, resonance, fade;
  Svf inA, inB, highpass, poles[2];float tunedHz = -1, tunedRes = -1;
  float slope[2][2]{};
  Half stageA[4], stageB[4];
  float fraction[2]{}, dry[2][8]{};int dryAt = 0;
  double dc[2][2]{};
  bool still = false;
  float cutoffAim = 1, resonanceAim = 0;int argument = 0, function = 2, coreAt = 0;
  TestyView seen;int scopeAt = 0, scopeSkip = 0;
};
} // namespace amalthea
