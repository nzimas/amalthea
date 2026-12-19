// KNOSSOS: GRANOLA's fourteenth SOURCE, after Moog's Labyrinth (docs/KNOSSOS.md): a sine VCO and a wide triangle MOD VCO,
// their ring and a noise in a mixer that saturates, a wavefolder and a state-variable filter side by side or one into the
// other, two decay envelopes, two eight-bit generative sequencers and the whole patch bay.
#pragma once
#include <array>
#include <cstdint>
#include <string>
namespace amalthea {

constexpr int KnossosSeqs = 2, KnossosBits = 8, KnossosMaxCells = 8;
enum KnossosValue : int {
  KnVco, KnVcoEg, KnVcoSeq, KnFm, KnMod, KnModEg, KnModSeq,                   // the oscillators
  KnVcoLvl, KnRingLvl, KnModLvl, KnNoiseLvl, KnTone,                          // the mixer
  KnFold, KnFoldEg, KnFoldSeq, KnBias,                                        // the wavefolder
  KnCut, KnCutEg, KnCutSeq, KnRes, KnMode,                                    // the filter
  KnBlend, KnUmix, KnVolume, KnSpread,                                        // what comes out (SPREAD ours)
  KnTrig, KnEg1, KnEg2,                                                       // the envelopes
  KnTempo, KnCorrupt1, KnCorrupt2, KnRange1, KnRange2,                        // the sequencers' knobs
  KnOrder, KnSync, KnQtz, KnChain, KnLength1, KnLength2, KnWrite1, KnWrite2, KnOffset,   // choices
  KnossosValues
};
constexpr int KnossosKnobs = KnOrder;   // the continuous ones come first
enum KnossosOrder : int { KoParallel, KoVcwVcf, KoVcfVcw, KnossosOrders };
constexpr int KnossosQuantizers = 17;   // 0: the session's key; 1 .. 16 the machine's own, in its order
constexpr int KnossosSteps = 12;        // TEMPO's choices with SYNC on

// the patch bay, as it stands on the panel (its MIDI left out)
enum KnossosIn : int { KiVco, KiSync, KiMod, KiBlend, KiVcw, KiFold, KiVcwVca, KiVcf, KiCut, KiVcfVca, KiUmix1, KiUmix2, KiEg2, KiClock1, KiFlip1, KiClock2, KiFlip2, KiTrigger, KiReset, KnossosIns };
enum KnossosOut : int { KjVca, KjMod, KjNoise, KjMixer, KjEg1, KjEg2, KjUmix, KjCv1, KjTrig1, KjCv2, KjTrig2, KjClock, KnossosOuts };

// Both sequencers: each bit on or off, the voltage it holds (-1 .. 1: -5 to +5 V), how far BIT SHIFT has turned it.
struct KnossosSeq {
  std::array<uint8_t, KnossosSeqs> bits{};
  std::array<std::array<float, KnossosBits>, KnossosSeqs> cv{};
  std::array<uint8_t, KnossosSeqs> turned{};
  bool on(int s, int b) const { return bits[size_t(s)] >> b & 1; }
  bool operator==(const KnossosSeq &o) const { return bits == o.bits && cv == o.cv && turned == o.turned; }
};
// BUFFER's one place: the bits with their voltages, the quantizer, the write heads, the lengths and CHAIN.
struct KnossosBuffer {
  KnossosSeq seq{};
  std::array<uint8_t, 7> set{};   // QTZ, CHAIN, LENGTH 1, 2, WRITE 1, 2, OFFSET
  bool used = false;
  bool operator==(const KnossosBuffer &o) const { return seq == o.seq && set == o.set && used == o.used; }
};
struct KnossosPatch {
  std::array<float, KnossosValues> v{};
  std::array<int8_t, KnossosIns> cable{{-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1}};   // the output patched into each input (-1: none)
  KnossosSeq seq{};         // as it is now: CORRUPT's changes come back here from the voice (knossosFold)
  KnossosBuffer buffer{};
  uint32_t stamp = 1;       // a new one whenever seq is written here: the voice then takes it up
  int16_t recipe = -1;
  int choice(int value) const { return int(v[size_t(value)] + .5f); }
  int length(int s) const { return choice(KnLength1 + s) + 1; }
  bool operator==(const KnossosPatch &o) const { return v == o.v && cable == o.cable && seq == o.seq && buffer == o.buffer && recipe == o.recipe; }
  bool operator!=(const KnossosPatch &o) const { return !(*this == o); }
};
uint32_t knossosStamp();               // never the same twice
void knossosDefaults(KnossosPatch &);  // the manual's home base: a sine, nothing folded or filtered, empty sequencers
void knossosCheck(KnossosPatch &);

// The panel's sections, each a stretch of it as it stands.
enum KnossosPanel : int { KpOsc, KpMixer, KpFolder, KpFilter, KpOut, KpClock, KpButtons, KpSeq, KpBits, KpEnv, KpPatch1, KpPatch2, KpPatch3, KnossosPanels };
// A cell: a value, then an input of the patch bay, then a button.
enum KnossosButton : int { KbBuffer, KbReset, KbTrigger, KbShift1, KbFlip1, KbShift2, KbFlip2, KnossosButtons };
constexpr int KnossosCellIn = 100, KnossosCellButton = 200, KnossosCellBit = 300;   // (BITS: 16 cells, SEQ1's then SEQ2's)
const char *knossosPanelName(int panel);
int knossosPanelCells(int panel, int *list);   // at most 16 (BITS)
int knossosPanelOf(int cell);
int knossosPanelBeside(int panel, int dx, int dy);   // the section that way on the panel (itself at an edge)
int knossosSteps(int cell);                    // its choices (0: continuous)
bool knossosCentred(int cell);
std::string knossosCellName(int cell);
std::string knossosCellText(const KnossosPatch &, int cell);
float knossosBar(const KnossosPatch &, int cell);
void knossosStep(KnossosPatch &, int cell, int dir, bool coarse);
const char *knossosOutName(int out);
const char *knossosQuantizerName(int q);
uint16_t knossosScale(int q);                  // a mode's notes above its root (1 .. 16)

// the sequencers by hand
void knossosFlip(KnossosPatch &, int s, int bit, uint32_t seed);   // on: a new voltage
void knossosShift(KnossosPatch &, int s, int dir);                 // within LENGTH; CHAIN: SEQ1's turns all sixteen, SEQ2's its play head
void knossosUnshift(KnossosPatch &, int s);                        // BIT SHIFT + RESET
void knossosSave(KnossosPatch &);
bool knossosRecall(KnossosPatch &);
void knossosClear(KnossosPatch &);

float knossosVcoHz(float v);       // 16 .. 4494 Hz
float knossosModHz(float v);       // .75 .. 1250 Hz
float knossosDecay(float v);       // an envelope's time constant, seconds
double knossosStepBeats(float v);  // SYNC on
float knossosFreeHz(float v);      // SYNC off
float knossosFoldCurve(float x);   // the wavefolder's curve

int knossosRecipes();
void knossosRecipe(KnossosPatch &, int k, uint32_t seed);   // its voltages drawn from the seed
std::string knossosRecipeName(int k);
int knossosFamilies();
const char *knossosFamilyName(int family);
int knossosFamilyOf(const KnossosPatch &);
int knossosFamilyNext(int family, int dir);
constexpr float KnossosMove = .03f;
void knossosDraw(KnossosPatch &, int family, uint32_t seed, float move);
void knossosVary(KnossosPatch &, uint32_t seed, float amount);
void knossosDrawPart(KnossosPatch &, int panel, uint32_t seed);
void knossosDrawSequence(KnossosPatch &, uint32_t seed);    // both sequencers anew, the sound kept

constexpr int KnossosMacros = 9;
const char *knossosMacroName(int m);
int knossosMacroOf(int cell);

struct KnossosPress { uint32_t trigger = 0, reset = 0; };   // counts; live, never saved
struct KnossosStick {
  bool on = false; float x = 0, y = 0;                      // x: BLEND, y: FOLD and CUTOFF
  bool operator==(const KnossosStick &o) const { return on == o.on && x == o.x && y == o.y; }
  bool operator!=(const KnossosStick &o) const { return !(*this == o); }
};
struct KnossosView {
  KnossosSeq seq{}; uint32_t stamp = 0;      // the sequencers as the voice has them, and the patch's stamp they came from
  std::array<int8_t, KnossosSeqs> play{{-1, -1}}, write{{-1, -1}};   // 0 .. 7, or 0 .. 15 with CHAIN
  std::array<float, 2> eg{};
  std::array<float, KnossosKnobs> knob{};
  float out = 0;
  uint32_t serial = 0;
};
void knossosFold(KnossosPatch &, const KnossosView &);      // CORRUPT's changes into the patch

struct KnossosCtx {
  double tempo = 120, beat = 0;
  bool running = true;
  float transpose = 0;
  int root = 0; uint16_t scaleMask = 0;
  std::array<float, KnossosMacros> macro{};
  KnossosStick stick{};
  KnossosPress press{};
};
class KnossosVoice {
public:
  KnossosVoice(); ~KnossosVoice();
  KnossosVoice(const KnossosVoice &) = delete; KnossosVoice &operator=(const KnossosVoice &) = delete;
  void reset(uint32_t seed);
  void render(const KnossosPatch &, const KnossosCtx &, float *out, int n);   // n stereo frames at 44.1 kHz
  const KnossosView &view() const;
private: struct Impl; Impl *impl;
};
void knossosWarm();   // its tables, off the audio thread
} // namespace amalthea
