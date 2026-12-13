#pragma once
// CIRCUITS (docs/CIRCUITS.md): a touch-plate instrument as a GRANOLA source, our own version of the idea behind
// Landscape's Stereo Field. Two stereo preamplifiers lie open: their connection points are plates, and fingers on the
// plates join them through the skin. An output joined to an input howls; a second loop chokes the first. What is fed
// in (another track, a sample) goes through the same circuit and is bent, gated and broken by it. The sound is a
// circuit solved sample by sample (circuits_dsp.cpp), not a set of oscillators: nothing in it is tuned to a note.
#include <array>
#include <cstdint>
#include <string>
namespace amalthea {

constexpr int CircuitsFingers = 6;       // the first three are the left hand's
constexpr int CircuitsChannels = 4;      // circuit 1: left, right; circuit 2: right, left (mirrored)
constexpr int CircuitsPerChannel = 9;    // plates: IN, BRIGHT IN .. JACK (circuitsPlateName)
constexpr int CircuitsPlates = CircuitsChannels * CircuitsPerChannel, CircuitsGround = CircuitsPlates;

enum CircuitsValue : int {
  // FINGERS: where each is (0 lifted, 1 + a plate, the last the GROUND)
  CiFinger, CiPress = CiFinger + CircuitsFingers,   // PRESSURE: how hard
  // HANDS
  CiSkin = CiPress + CircuitsFingers, CiApart, CiMotion, CiAmount, CiRate, CiSync,
  // CIRCUIT
  CiGain1, CiGain2, CiVolume1, CiVolume2, CiInput,
  CircuitsValues
};
enum CircuitsMotion : int { CmStill, CmTremble, CmTap, CmStroke, CmBreath, CircuitsMotions };
constexpr int CircuitsSyncs = 14;

struct CircuitsPatch {
  std::array<float, CircuitsValues> v{};
  int16_t recipe = -1;   // the recipe it was drawn from (-1: none)
  int choice(int value) const { return int(v[size_t(value)] + .5f); }
  int plate(int finger) const { return choice(CiFinger + finger) - 1; }   // -1 lifted, 0 .. 35 a plate, 36 the GROUND
  bool operator==(const CircuitsPatch &o) const { return v == o.v && recipe == o.recipe; }
  bool operator!=(const CircuitsPatch &o) const { return !(*this == o); }
};
void circuitsDefaults(CircuitsPatch &);
void circuitsCheck(CircuitsPatch &);      // every value into its range, every choice whole

int circuitsSteps(int value);             // its choices (0: continuous)
std::string circuitsValueName(int value);
std::string circuitsValueText(const CircuitsPatch &, int value);
float circuitsBar(const CircuitsPatch &, int value);   // 0 .. 1
void circuitsStep(CircuitsPatch &, int value, int dir, bool coarse);
std::string circuitsPlateName(int plate);  // "1L IN", "2R JACK", "GROUND"
float circuitsRateHz(float v);             // SYNC off: .1 .. 20 Hz
double circuitsSyncBars(float v);          // SYNC on: a cycle's length in bars

// The RECIPEs, in families named for how they sound (circuits_recipes.inc). `fed`: something goes in. Drawn from any
// family, a patch that suits: unfed, one that plays by itself; fed, one that lets what goes in be heard.
int circuitsRecipes();
void circuitsRecipe(CircuitsPatch &, int k);
std::string circuitsRecipeName(int k);    // "VOICE / ..." ("CIRCUITS": none)
bool circuitsAlone(int k);                 // it plays with nothing fed
bool circuitsLets(int k);                  // what is fed is heard through it
float circuitsTrim(const CircuitsPatch &, bool fed);       // its recipe's level, so that all play near the same
int circuitsFamilies();
const char *circuitsFamilyName(int family);
int circuitsFamilyOf(const CircuitsPatch &);               // -1: none
int circuitsFamilyNext(int family, int dir, bool fed);
constexpr float CircuitsMove = .025f;      // how far a draw moves its recipe's knobs: every recipe still speaks there
void circuitsDraw(CircuitsPatch &, int family, uint32_t seed, float move, bool fed);
void circuitsVary(CircuitsPatch &, uint32_t seed, float amount, bool fed);   // FUNC + X: a variation in its family
// X held on a panel: that part from its family's recipes (0 the fingers, 1 their pressure, 2 the hands, 3 the circuit).
void circuitsDrawPart(CircuitsPatch &, int part, uint32_t seed, bool fed);

constexpr int CircuitsMacros = 9;          // the MOD MATRIX's first nine
const char *circuitsMacroName(int m);
int circuitsMacroValue(int m);             // the value it moves (PRESS, the first, moves all six: -1)

constexpr int CircuitsScope = 96;
struct CircuitsView {
  std::array<float, CircuitsFingers> press{};       // now, the motion in it
  std::array<float, CircuitsChannels> level{};      // each preamplifier, 0 .. 1
  std::array<float, CircuitsScope> left{}, right{}; // the output's last, -1 .. 1
  uint32_t serial = 0;
};
struct CircuitsCtx {
  const float *a = nullptr, *b = nullptr;   // stereo, interleaved: into circuit 1 and circuit 2 (a null: nothing there)
  double tempo = 120, seconds = 0;          // the clock a synced motion is locked to
  bool running = true;                      // stopped: the fingers lift
  float transpose = 0;                      // semitones: every capacitor scaled
  std::array<float, CircuitsMacros> macro{};
};
class CircuitsVoice {
public:
  void reset(uint32_t seed);   // from silence, the supply up
  void render(const CircuitsPatch &, const CircuitsCtx &, float *out, int n);   // n stereo frames at 44.1 kHz (written, not added)
  const CircuitsView &view() const { return seen; }
private:
  static constexpr int Nodes = 12, Shared = 3, Caps = 12;   // the shared: the left hand, the right, the supply rail
  struct Touch { int channel = -1, node = -1;double g = 0, c = 0, dg = 0; };   // channel -1: the GROUND; dg: what g moved by since the last look
  static constexpr int Slide = 64;   // the steps between two looks: a finger's conductance glides over them
  struct Cap { int a = 0, b = -1;double y = 0; };
  struct Finger { int plate = -1;float level = 0; };
  struct Lead { int node = 0, hand = 0;double c = 0; };   // a finger's capacitor, from its plate to its hand
  float random();
  void motion(const CircuitsPatch &, const CircuitsCtx &, float seconds);
  void build(const std::array<Touch, CircuitsFingers> &);
  double residual(const double *d0, double *f, double *dp, double *dr);
  void step(const double *in, double *out);
  std::array<Finger, CircuitsFingers> finger{};
  std::array<float, CircuitsFingers> press{};float skin = 0, apart = 0, gain[2]{}, volume[2]{}, input = 0, tune = 1;
  std::array<float, 2 * CircuitsFingers + 7> built{};bool ready = false;bool fed[2]{};
  std::array<Touch, CircuitsFingers> touched{};std::array<int, CircuitsFingers> wasPlate{{-1, -1, -1, -1, -1, -1}};std::array<double, CircuitsFingers> wasG{};int sliding = 0;
  double h = 0;
  // the circuit, in volts: each channel's nodes, the shared ones, and what they were solved with
  double v[CircuitsChannels][Nodes]{}, shared[Shared]{}, u[CircuitsChannels][Nodes]{};
  double z[CircuitsChannels][Nodes * Nodes]{}, w[CircuitsChannels][Nodes * Shared]{}, y[CircuitsChannels][Nodes * Shared]{}, yc[CircuitsChannels][Nodes * Shared]{};
  double zt[CircuitsChannels][Nodes * Nodes]{}, yz[CircuitsChannels][Nodes * Shared]{};   // z by columns; y's transpose times z, by columns
  Lead lead[CircuitsChannels][Nodes * 2]{};int leads[CircuitsChannels]{};                   // yc's entries that are not 0
  Cap cap[CircuitsChannels][Caps]{};double capShared[Shared]{}, si[Shared * Shared]{};
  double kp[16]{}, kr[16]{}, sp[Shared * 4]{}, sr[Shared * 4]{};
  double x[4]{}, ip[4]{}, ir[4]{};         // each amplifier's input and its two currents
  uint32_t rng = 1;
  double phase = 0;int64_t stepNow = 0;float drift[CircuitsFingers]{}, driftTo[CircuitsFingers]{};float breath = 0;
  float last[4]{}, fade = 0;
  double hp[2][2]{};                        // the output's high-pass
  float half[2][48]{};int halfAt = 0;       // the half-band's memory (each sample twice: the taps read on without wrapping)
  CircuitsView seen;int scopeAt = 0, scopeSkip = 0;
};
} // namespace amalthea
