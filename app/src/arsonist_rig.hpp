#pragma once
// ARSONIST's RIG (docs/ARSONIST.md): a track's pedal board, amp and cabinet, the Guitarix units (third_party/guitarix,
// GPL-2+) behind one plain interface, plus a noise gate and an EQ of our own. Mono in, mono out, 44.1 kHz.
// A RigPatch is plain data (saved, drawn, varied); a Rig is the running chain made from it (off the audio thread:
// it allocates), whose knobs follow the patch without being rebuilt.
#include <array>
#include <cstdint>
#include <memory>
#include <string>
namespace amalthea {

// The pedals (saved by number: append only).
enum RigPedalKind : uint8_t {
  RpNone, RpGate, RpBoost /*TS9*/, RpDs1, RpDistPlus, RpMuff, RpFuzz /*HORNET*/, RpTreble /*RANGEMASTER*/,
  RpScream /*SCREAMING BIRD*/, RpOverdrive, RpEq, RpTight /*a high-pass before the amp*/,
  RpChorus, RpFlanger /*(build 154: post-punk's; our own modulated delays)*/, RigPedalKinds };
constexpr int RigPedals = 6, RigKnobs = 4;
struct RigPedal {
  uint8_t kind = RpNone;
  bool on = true;
  std::array<float, RigKnobs> knob{{0.5f, 0.5f, 0.5f, 0.5f}};   // 0 .. 1
};
const char *rigPedalName(int kind);            // "DS-1"
const char *rigPedalShort(int kind);           // three letters, for the board
int rigPedalKnobs(int kind);                   // how many knobs it has
const char *rigPedalKnobName(int kind, int k);
uint32_t rigPedalColour(int kind);             // its enclosure's colour (0xRRGGBB)
// The amp: a Guitarix tube preamp (one of 18 tube pairings) with a tone stack (27 amps' voicings), or the METAL AMP
// or METAL HEAD (saved by number: append only).
enum RigAmpKind : uint8_t { RaTube, RaMetalAmp, RaMetalHead, RaNone, RigAmpKinds };
enum RigAmpKnob : uint8_t { RkGain, RkDrive, RkBass, RkMiddle, RkTreble, RkPresence, RkMaster, RigAmpKnobs };
constexpr int RigTubes = 18, RigStacks = 27, RigCabs = 18;
const char *rigAmpName(int kind);
const char *rigTubeName(int tube);             // "12AX7 > 6V6"
const char *rigStackName(int stack);           // "PEAVEY"
const char *rigCabName(int cab);               // "4X12"
const char *rigAmpKnobName(int knob);
struct RigPatch {
  std::array<RigPedal, RigPedals> pedal{};
  uint8_t amp = RaTube, tube = 0, stack = 13 /*PEAVEY*/, cab = 0;
  std::array<float, RigAmpKnobs> ampKnob{{0.6f, 0.6f, 0.4f, 0.4f, 0.7f, 0.6f, 0.5f}};
  float cabMix = 1;     // 0 .. 1: the cabinet's share (the rest is the amp's DI, dark)
  float lowCut = 0.4f;  // 0 .. 1: 40 .. 400 Hz after the cabinet (black metal is thin)
  float highCut = 0.6f; // 0 .. 1: 3 .. 14 kHz after the cabinet (the fizz)
  float level = 0.7f;   // the rig's output, 0 .. 1
};
bool operator==(const RigPedal &, const RigPedal &);
bool operator==(const RigPatch &, const RigPatch &);
inline bool operator!=(const RigPatch &a, const RigPatch &b) { return !(a == b); }

// What a rig is drawn for: the instrument it serves and the aesthetic. A guitar rig is high gain; a bass rig is a
// tube amp with an Ampeg-ish stack and a little grit; a SYNTH rig is a pedal or two and no cabinet.
enum RigRole : uint8_t { RrRhythm, RrLead, RrBass, RrSynth };
// A whole rig for `role` in `style` (ArsonistStyle), from `seed`.
RigPatch rigDraw(int role, int style, uint32_t seed);
// A variation: knobs moved, a pedal turned on or off now and then, the amp and cabinet kept.
void rigVary(RigPatch &, int role, uint32_t seed);
// One pedal's knobs drawn anew (its kind kept).
void rigDrawPedal(RigPedal &, int role, int style, uint32_t seed);

struct RigImpl;
class Rig {
 public:
  Rig();
  ~Rig();
  Rig(const Rig &) = delete;
  Rig &operator=(const Rig &) = delete;
  // Follows the patch: knobs at once; a pedal kind, the amp or the cabinet changed makes that unit anew (call off the
  // audio thread when `structural(p)` says so).
  void set(const RigPatch &);
  bool structural(const RigPatch &) const;   // set(p) would allocate
  void process(const float *in, float *out, int n);   // n <= 256; in == out allowed
  void reset();
  float gateOpen() const;   // 0 .. 1, for the board's LED
 private:
  std::unique_ptr<RigImpl> d;
};
} // namespace amalthea
