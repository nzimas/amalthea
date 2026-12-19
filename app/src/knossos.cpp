// KNOSSOS's values, recipes, draws and the sequencers by hand (knossos.hpp, docs/KNOSSOS.md).
#include "knossos.hpp"
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <iterator>
namespace amalthea {
namespace {
struct Rng { uint32_t s;explicit Rng(uint32_t seed) : s(seed ? seed : 1) { for (int i = 0; i < 4; ++i) next(); }
             uint32_t next() { s ^= s << 13;s ^= s >> 17;s ^= s << 5;return s; }float u() { return float(next() >> 8) / 16777216.f; }float b() { return u() * 2 - 1; }int pick(int n) { return int(next() % uint32_t(std::max(1, n))); } };
std::string number(const char *f, double x) { char b[32];std::snprintf(b, sizeof b, f, x);return b; }
float clamp01(float v) { return std::clamp(v, 0.f, 1.f); }
const char *stepNames[KnossosSteps] = {"1 BAR", "1/2", "1/4 D", "1/4", "1/8 D", "1/4 T", "1/8", "1/16 D", "1/8 T", "1/16", "1/16 T", "1/32"};
constexpr double stepBeats[KnossosSteps] = {4, 2, 1.5, 1, .75, 2. / 3, .5, .375, 1. / 3, .25, 1. / 6, .125};
const char *noteNames[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
const char *quantizers[KnossosQuantizers] = {"SESSION KEY", "UNQUANTIZED", "CHROMATIC", "MAJOR", "PENTATONIC", "MELODIC MINOR", "HARMONIC MINOR", "DIMINISHED", "WHOLE TONE",
                                             "HIRAJOSHI", "7 SUS 4", "MAJOR 7", "MAJOR 13", "MINOR 7", "MINOR 11", "HANG DRUM", "QUADS"};
constexpr uint16_t bits(std::initializer_list<int> n) { uint16_t m = 0;for (int k : n) m = uint16_t(m | 1u << k);return m; }
constexpr uint16_t scales[KnossosQuantizers] = {4095, 4095, 4095, bits({0, 2, 4, 5, 7, 9, 11}), bits({0, 2, 4, 7, 9}), bits({0, 2, 3, 5, 7, 9, 11}), bits({0, 2, 3, 5, 7, 8, 11}), bits({0, 2, 3, 5, 6, 8, 9, 11}),
  bits({0, 2, 4, 6, 8, 10}), bits({0, 4, 6, 7, 11}), bits({0, 5, 7, 10}), bits({0, 4, 7, 11}), bits({0, 2, 4, 7, 9, 11}), bits({0, 3, 7, 10}), bits({0, 2, 3, 5, 7, 10}), bits({0, 2, 3, 7, 8, 10}), bits({0, 3, 6, 9})};

struct Recipe { int family;const char *name;float v[KnossosValues];int8_t cable[KnossosIns];uint8_t bit[2]; };
#include "knossos_recipes.inc"
constexpr int Families = int(sizeof familyNames / sizeof *familyNames);
constexpr int Count = int(sizeof recipes / sizeof *recipes);
static_assert(Count > 0, "KNOSSOS has recipes");

int stepAt(float v) { return std::clamp(int(v * (KnossosSteps - .001f)), 0, KnossosSteps - 1); }
int count(uint8_t b, int n) { int c = 0;for (int k = 0; k < n; ++k) c += b >> k & 1;return c; }
uint8_t turn(uint8_t b, int n, int by) { uint8_t o = uint8_t(b >> n << n);for (int k = 0; k < n; ++k) if (b >> k & 1) o = uint8_t(o | 1u << ((k + by) % n + n) % n);return o; }
uint8_t spread(int hits, int n, int by) { uint8_t b = 0;for (int k = 0; k < n; ++k) if (k * hits % n < hits) b = uint8_t(b | 1u << k);return turn(b, n, by); }
// Voltages for a strip: each its own, as the instrument draws them.
void voltages(KnossosPatch &p, int s, Rng &r) { for (auto &c : p.seq.cv[size_t(s)]) c = r.b(); }
// A continuous knob a draw may move. Not the level, nor the ones whose ends mean something (SEQ AMT at QTZ, a level at
// nothing, a bipolar one at its middle, CORRUPT at zero), nor TEMPO's choices.
void nudge(KnossosPatch &p, Rng &r, float by) {
  for (int k = 0; k < KnossosKnobs; ++k) {
    if (k == KnVolume || k == KnTempo || k == KnVcoSeq || k == KnModSeq) continue;
    auto &x = p.v[size_t(k)];const float m = (r.u() * 2 - 1) * by;
    if (x <= .001f || x >= .999f || (knossosCentred(k) && std::fabs(x - .5f) < .001f)) continue;
    const bool low = x < .5f;x = clamp01(x + m * (k == KnVco || k == KnMod ? .4f : 1.f));
    if ((k == KnCorrupt1 || k == KnCorrupt2) && low) x = std::min(x, .5f);   // (a rhythm that was kept stays kept)
  }
}
// A sequencer that EG TRIG MIX can hear has something to say.
void heard(KnossosPatch &p, Rng &r) {
  for (int s = 0; s < 2; ++s) {
    const int n = p.length(s);const float mix = p.v[KnTrig];
    if ((s ? mix : 1 - mix) < .1f) continue;
    if (!count(p.seq.bits[size_t(s)], n) && p.v[size_t(KnCorrupt1 + s)] <= .5f) p.seq.bits[size_t(s)] = uint8_t(p.seq.bits[size_t(s)] | 1u << r.pick(n));
  }
}
// One more cable, or one in another's place, that can only add: never into a VCA, an audio input or a clock.
struct Extra { int in, out;int knob;float at; };   // (knob: the one that lets it through, opened if it is shut)
constexpr Extra extras[] = {{KiFold, KjMod, KnFoldEg, .72f}, {KiFold, KjCv2, KnFoldEg, .75f}, {KiFold, KjClock, KnFoldEg, .7f}, {KiCut, KjMod, KnCutEg, .72f}, {KiCut, KjCv1, KnCutEg, .75f}, {KiCut, KjEg2, KnCutEg, .7f},
  {KiBlend, KjEg1, -1, 0}, {KiBlend, KjMod, -1, 0}, {KiBlend, KjCv2, -1, 0}, {KiBlend, KjCv1, -1, 0}, {KiFlip1, KjTrig2, -1, 0}, {KiFlip2, KjTrig1, -1, 0}, {KiFlip1, KjEg2, -1, 0}, {KiFlip2, KjEg1, -1, 0},
  {KiReset, KjNoise, -1, 0}, {KiSync, KjTrig1, -1, 0}, {KiSync, KjMod, -1, 0}, {KiFold, KjNoise, KnFoldEg, .58f}, {KiCut, KjNoise, KnCutEg, .58f}};
void extra(KnossosPatch &p, Rng &r, int from, int to) {
  for (int i = 0; i < 24; ++i) {
    const auto &e = extras[size_t(r.pick(int(std::size(extras))))];
    if (e.in < from || e.in >= to || p.cable[size_t(e.in)] == e.out || e.in == KiReset) continue;
    p.cable[size_t(e.in)] = int8_t(e.out);
    if (e.knob >= 0 && std::fabs(p.v[size_t(e.knob)] - .5f) < .08f) p.v[size_t(e.knob)] = r.u() < .5f ? e.at : 1 - e.at;
    return;
  }
}
std::array<uint8_t, 7> settings(const KnossosPatch &p) { return {uint8_t(p.choice(KnQtz)), uint8_t(p.choice(KnChain)), uint8_t(p.choice(KnLength1)), uint8_t(p.choice(KnLength2)), uint8_t(p.choice(KnWrite1)), uint8_t(p.choice(KnWrite2)), uint8_t(p.choice(KnOffset))}; }
constexpr int settingOf[7] = {KnQtz, KnChain, KnLength1, KnLength2, KnWrite1, KnWrite2, KnOffset};
void stamped(KnossosPatch &p) { p.stamp = knossosStamp(); }
} // namespace

uint32_t knossosStamp() { static std::atomic<uint32_t> n{1};uint32_t s;do s = ++n; while (!s);return s; }
uint16_t knossosScale(int q) { return scales[std::clamp(q, 0, KnossosQuantizers - 1)]; }
const char *knossosQuantizerName(int q) { return quantizers[std::clamp(q, 0, KnossosQuantizers - 1)]; }
float knossosVcoHz(float v) { return 16 * std::exp2(8.134f * clamp01(v)); }
float knossosModHz(float v) { v = clamp01(v);return .75f * std::exp2(v * (5.76f + 4.94f * v)); }
// The envelopes, from an owner's recordings of them: short over the first half, then long (2.4 s is ten to silence).
float knossosDecay(float v) {
  static const float at[] = {0, .2f, .5f, .8f, 1}, s[] = {.0025f, .048f, .105f, 1.8f, 2.4f};
  v = clamp01(v);int k = 0;while (k < 3 && v > at[k + 1]) ++k;
  return s[k] * std::pow(s[k + 1] / s[k], (v - at[k]) / (at[k + 1] - at[k]));
}
double knossosStepBeats(float v) { return stepBeats[stepAt(v)]; }
float knossosFreeHz(float v) { return .25f * std::pow(128.f, clamp01(v)); }

int knossosSteps(int c) {
  if (c >= KnossosCellBit) return 2;
  if (c >= KnossosCellButton) return 0;
  if (c >= KnossosCellIn) return KnossosOuts + 1;
  switch (c) {
  case KnOrder: return KnossosOrders;
  case KnSync: case KnChain: return 2;
  case KnQtz: return KnossosQuantizers;
  case KnLength1: case KnLength2: case KnWrite1: case KnWrite2: return KnossosBits;
  case KnOffset: return 2 * KnossosBits;
  default: return 0;
  }
}
bool knossosCentred(int c) { return c == KnVcoEg || c == KnModEg || c == KnFoldEg || c == KnCutEg || c == KnBias || c == KnBlend || c == KnTrig; }
const char *knossosOutName(int o) {
  static const char *n[KnossosOuts] = {"VCA", "M VCO", "NOISE", "MIXER", "EG1", "EG2", "U MIX", "SEQ1 CV", "SEQ1 TRIG", "SEQ2 CV", "SEQ2 TRIG", "CLOCK"};
  return o >= 0 && o < KnossosOuts ? n[o] : "NONE";
}
std::string knossosCellName(int c) {
  static const char *v[KnossosValues] = {"VCO", "VCO EG1", "VCO SEQ1", "M>VCO FM", "MOD VCO", "MOD EG1", "MOD SEQ2", "VCO LVL", "RING LVL", "MOD LVL", "NOISE LVL", "NOISE TONE", "FOLD", "FOLD EG1", "FOLD SEQ1", "BIAS",
    "CUTOFF", "CUTOFF EG1", "CUTOFF SEQ2", "RESONANCE", "LP > BP", "BLEND", "U MIX 1", "VOLUME", "SPREAD", "TRIG MIX", "EG1 DECAY", "EG2 DECAY", "TEMPO", "CORRUPT 1", "CORRUPT 2", "RANGE 1", "RANGE 2",
    "ORDER", "SYNC", "QUANTIZE", "CHAIN", "LENGTH 1", "LENGTH 2", "WRITE 1", "WRITE 2", "SEQ2 HEAD"};
  static const char *in[KnossosIns] = {"VCO 1V", "M VCO SYNC", "M VCO 1V", "BLEND", "VCW IN", "FOLD", "VCW VCA", "VCF IN", "CUTOFF", "VCF VCA", "U MIX 1", "U MIX 2", "EG2 TRIG", "CLOCK 1", "BIT FLIP 1", "CLOCK 2", "BIT FLIP 2", "TRIGGER", "RESET"};
  static const char *b[KnossosButtons] = {"BUFFER", "RESET", "TRIGGER", "BIT SHIFT 1", "BIT FLIP 1", "BIT SHIFT 2", "BIT FLIP 2"};
  if (c >= 0 && c < KnossosValues) return v[c];
  if (c >= KnossosCellIn && c < KnossosCellIn + KnossosIns) return in[c - KnossosCellIn];
  if (c >= KnossosCellButton && c < KnossosCellButton + KnossosButtons) return b[c - KnossosCellButton];
  if (c >= KnossosCellBit && c < KnossosCellBit + 16) return "SEQ" + std::to_string((c - KnossosCellBit) / 8 + 1) + " BIT " + std::to_string((c - KnossosCellBit) % 8 + 1);
  return "";
}
std::string knossosCellText(const KnossosPatch &p, int c) {
  auto hz = [](float f) { return f >= 1000 ? number("%.2f KHZ", f / 1000) : f >= 100 ? number("%.0f HZ", f) : f >= 10 ? number("%.1f HZ", f) : number("%.2f HZ", f); };
  if (c >= KnossosCellBit && c < KnossosCellBit + 16) {
    const int s = (c - KnossosCellBit) / 8, b = (c - KnossosCellBit) % 8;
    if (!p.seq.on(s, b)) return "OFF";
    const float r = p.v[size_t(KnRange1 + s)];return number("%+.1f V", p.seq.cv[size_t(s)][size_t(b)] * 5 * r * (.4f + .6f * r));
  }
  if (c >= KnossosCellButton) {
    switch (c - KnossosCellButton) {
    case KbBuffer: return p.buffer.used ? "SAVED" : "EMPTY";
    case KbShift1: case KbShift2: { const int s = c - KnossosCellButton == KbShift2;return "BY " + std::to_string(int(p.seq.turned[size_t(s)])); }
    default: return "ENTER";
    }
  }
  if (c >= KnossosCellIn) {
    const int in = c - KnossosCellIn;if (in >= KnossosIns) return "";
    if (p.cable[size_t(in)] >= 0) return knossosOutName(p.cable[size_t(in)]);
    switch (in) { case KiFold: case KiCut: return "(EG1)";case KiVcwVca: case KiVcfVca: return "(EG2)";case KiVcw: case KiVcf: return p.choice(KnOrder) == (in == KiVcf ? KoVcwVcf : KoVcfVcw) ? (in == KiVcf ? "(VCW)" : "(VCF)") : "(MIXER)";
                  case KiUmix1: return "(RING)";case KiClock1: return "(CLOCK)";case KiClock2: return "(CLOCK 1)";default: return "NONE"; }
  }
  const float v = p.v[size_t(c)];
  const std::string percent = std::to_string(int(std::lround(v * 100))) + "%", both = number("%+.0f", (v - .5f) * 200);
  switch (c) {
  case KnVco: { const float f = knossosVcoHz(v);const int n = int(std::lround(69 + 12 * std::log2(f / 440)));return hz(f) + "  " + noteNames[(n % 12 + 12) % 12] + std::to_string((n + 120) / 12 - 11); }
  case KnMod: return hz(knossosModHz(v));
  case KnVcoSeq: case KnModSeq: return v > .995f ? "QTZ" : percent;
  case KnVcoEg: case KnModEg: case KnFoldEg: case KnCutEg: case KnBias: return std::fabs(v - .5f) < .004f ? "0" : both;
  case KnBlend: { const int x = int(std::lround(v * 100));return x <= 0 ? "VCW" : x >= 100 ? "VCF" : std::to_string(100 - x) + " : " + std::to_string(x); }
  case KnTrig: { const int x = int(std::lround(v * 100));return x <= 0 ? "SEQ1" : x >= 100 ? "SEQ2" : std::to_string(100 - x) + " : " + std::to_string(x); }
  case KnMode: return v < .005f ? "LOW PASS" : v > .995f ? "BAND PASS" : percent;
  case KnCut: return hz(std::min(20000.f, 20 * std::exp2(9.97f * v)));
  case KnEg1: case KnEg2: { const float s = 4.6f * knossosDecay(v);return s < 1 ? number("%.0f MS", s * 1000) : number("%.1f S", s); }
  case KnTempo: return p.choice(KnSync) ? stepNames[stepAt(v)] : hz(knossosFreeHz(v));
  case KnOrder: { static const char *n[KnossosOrders] = {"PARALLEL", "VCW > VCF", "VCF > VCW"};return n[std::clamp(p.choice(c), 0, KnossosOrders - 1)]; }
  case KnSync: case KnChain: return p.choice(c) ? "ON" : "OFF";
  case KnQtz: return quantizers[std::clamp(p.choice(c), 0, KnossosQuantizers - 1)];
  case KnLength1: case KnLength2: return std::to_string(p.choice(c) + 1);
  case KnWrite1: case KnWrite2: case KnOffset: return p.choice(c) ? "+" + std::to_string(p.choice(c)) : "TOGETHER";
  default: return percent;
  }
}
float knossosBar(const KnossosPatch &p, int c) {
  if (c >= KnossosCellBit) return p.seq.on((c - KnossosCellBit) / 8, (c - KnossosCellBit) % 8);
  if (c >= KnossosCellButton) return 0;
  if (c >= KnossosCellIn) return float(p.cable[size_t(c - KnossosCellIn)] + 1) / KnossosOuts;
  const int n = knossosSteps(c);return n ? float(p.choice(c)) / float(n - 1) : p.v[size_t(c)];
}
void knossosStep(KnossosPatch &p, int c, int dir, bool coarse) {
  if (c >= KnossosCellIn && c < KnossosCellIn + KnossosIns) { auto &x = p.cable[size_t(c - KnossosCellIn)];x = int8_t((x + 1 + dir + KnossosOuts + 1) % (KnossosOuts + 1) - 1);return; }
  if (c < 0 || c >= KnossosValues) return;
  float &v = p.v[size_t(c)];
  if (const int n = knossosSteps(c)) { v = float((p.choice(c) + dir + n) % n);return; }
  if (c == KnTempo && p.choice(KnSync)) { v = (float(std::clamp(stepAt(v) + dir, 0, KnossosSteps - 1)) + .5f) / KnossosSteps;return; }
  if (c == KnVco) { v = clamp01(v + float(dir) * (coarse ? 12.f : 1.f) / 97.61f);return; }   // a semitone, SHIFT an octave
  v = std::clamp(std::round((v + float(dir) * (coarse ? .1f : .01f)) * 100) / 100, 0.f, 1.f);
}

const char *knossosPanelName(int panel) {
  static const char *n[KnossosPanels] = {"OSCILLATORS", "MIXER", "WAVEFOLDER", "FILTER", "OUTPUT", "CLOCK", "BUTTONS", "SEQUENCERS", "BITS", "ENVELOPES", "PATCH 1", "PATCH 2", "PATCH 3"};
  return n[std::clamp(panel, 0, KnossosPanels - 1)];
}
int knossosPanelCells(int panel, int *list) {
  int n = 0;
  auto put = [&](std::initializer_list<int> l) { for (int c : l) list[n++] = c; };
  auto ins = [&](int from, int to) { for (int c = from; c < to; ++c) list[n++] = KnossosCellIn + c; };
  switch (panel) {
  case KpOsc: put({KnVco, KnVcoEg, KnVcoSeq, KnFm, KnMod, KnModEg, KnModSeq});break;   // (each in the order the eye takes, top to bottom)
  case KpMixer: put({KnVcoLvl, KnNoiseLvl, KnRingLvl, KnTone, KnModLvl});break;
  case KpFolder: put({KnFold, KnFoldEg, KnFoldSeq, KnBias, KnOrder});break;
  case KpFilter: put({KnCut, KnCutEg, KnCutSeq, KnRes, KnMode});break;
  case KpOut: put({KnBlend, KnVolume, KnSpread, KnUmix});break;
  case KpClock: put({KnossosCellButton + KbTrigger, KnTempo, KnSync});break;
  case KpSeq: put({KnCorrupt1, KnWrite1, KnRange1, KnCorrupt2, KnWrite2, KnRange2, KnQtz});break;
  case KpEnv: put({KnTrig, KnEg1, KnEg2});break;
  case KpBits: for (int b = 0; b < 16; ++b) list[n++] = KnossosCellBit + b;break;
  case KpButtons: put({KnossosCellButton + KbBuffer, KnLength1, KnossosCellButton + KbShift1, KnossosCellButton + KbFlip1, KnossosCellButton + KbReset, KnChain, KnLength2, KnossosCellButton + KbShift2, KnossosCellButton + KbFlip2});break;
  case KpPatch1: ins(KiVco, KiVcf);break;
  case KpPatch2: ins(KiVcf, KiClock1);break;
  default: ins(KiClock1, KnossosIns);break;
  }
  return n;
}
int knossosPanelOf(int c) {
  if (c == KnOffset) return KpButtons;
  for (int p = 0; p < KnossosPanels; ++p) { int list[16];const int n = knossosPanelCells(p, list);if (std::find(list, list + n, c) != list + n) return p; }
  return 0;
}
int knossosPanelBeside(int panel, int dx, int dy) {
  static const int8_t to[KnossosPanels][4] = {   // left, right, up, down
    {-1, KpMixer, -1, KpClock}, {KpOsc, KpFolder, -1, KpButtons}, {KpMixer, KpOut, -1, KpFilter}, {KpMixer, KpOut, KpFolder, KpSeq}, {KpFolder, KpPatch1, -1, KpEnv},
    {-1, KpButtons, KpOsc, -1}, {KpClock, KpSeq, KpMixer, -1}, {KpButtons, KpBits, KpFilter, -1}, {KpSeq, KpEnv, KpFilter, -1}, {KpBits, KpPatch3, KpOut, -1},
    {KpOut, -1, -1, KpPatch2}, {KpOut, -1, KpPatch1, KpPatch3}, {KpEnv, -1, KpPatch2, -1}};
  panel = std::clamp(panel, 0, KnossosPanels - 1);
  const int k = dx ? to[panel][dx > 0] : dy ? to[panel][dy > 0 ? 3 : 2] : -1;
  return k < 0 ? panel : k;
}

// ---- the sequencers by hand
void knossosFlip(KnossosPatch &p, int s, int b, uint32_t seed) {
  if (s < 0 || s > 1 || b < 0 || b >= KnossosBits) return;
  p.seq.bits[size_t(s)] ^= uint8_t(1 << b);
  if (p.seq.on(s, b)) { Rng r(seed ^ 0x51ed270bu);p.seq.cv[size_t(s)][size_t(b)] = r.b(); }
  stamped(p);
}
void knossosShift(KnossosPatch &p, int s, int dir) {
  if (p.choice(KnChain) && s == 1) { const int n = p.length(0) + p.length(1);p.v[KnOffset] = float(((p.choice(KnOffset) + dir) % n + n) % n);return; }
  struct Step { bool on;float cv; } strip[16];
  const int a = p.choice(KnChain) ? 0 : s, n0 = p.length(a), n = p.choice(KnChain) ? n0 + p.length(1) : n0;
  auto at = [&](int k, int &st, int &b) { st = k >= n0 ? 1 : a;b = k >= n0 ? k - n0 : k; };
  for (int k = 0; k < n; ++k) { int st, b;at(k, st, b);strip[k] = {p.seq.on(st, b), p.seq.cv[size_t(st)][size_t(b)]}; }
  for (int k = 0; k < n; ++k) {
    int st, b;at(((k + dir) % n + n) % n, st, b);auto &bits = p.seq.bits[size_t(st)];
    bits = uint8_t((bits & ~(1u << b)) | unsigned(strip[k].on) << b);p.seq.cv[size_t(st)][size_t(b)] = strip[k].cv;
  }
  p.seq.turned[size_t(a)] = uint8_t(((p.seq.turned[size_t(a)] + dir) % n + n) % n);
  stamped(p);
}
void knossosUnshift(KnossosPatch &p, int s) {
  if (p.choice(KnChain) && s == 1) { p.v[KnOffset] = 0;return; }
  const int by = p.seq.turned[size_t(s)];for (int k = 0; k < by; ++k) knossosShift(p, s, -1);
  p.seq.turned[size_t(s)] = 0;stamped(p);
}
void knossosSave(KnossosPatch &p) { p.buffer.seq = p.seq;p.buffer.set = settings(p);p.buffer.used = true; }
bool knossosRecall(KnossosPatch &p) {
  if (!p.buffer.used) return false;
  p.seq = p.buffer.seq;for (int k = 0; k < 7; ++k) p.v[size_t(settingOf[k])] = float(p.buffer.set[size_t(k)]);
  knossosCheck(p);stamped(p);return true;
}
void knossosClear(KnossosPatch &p) { p.seq = KnossosSeq{};p.v[KnWrite1] = p.v[KnWrite2] = p.v[KnOffset] = 0;stamped(p); }
void knossosFold(KnossosPatch &p, const KnossosView &v) { if (v.serial && v.stamp == p.stamp) p.seq = v.seq; }

void knossosDefaults(KnossosPatch &p) {
  p = KnossosPatch{};
  for (int k : {KnVcoEg, KnModEg, KnFoldEg, KnCutEg, KnBias, KnTrig}) p.v[size_t(k)] = .5f;
  p.v[KnVco] = .5f;p.v[KnMod] = .62f;p.v[KnVcoSeq] = p.v[KnModSeq] = 1;p.v[KnVcoLvl] = .5f;p.v[KnTone] = .5f;p.v[KnCut] = 1;
  p.v[KnVolume] = .6f;p.v[KnEg1] = p.v[KnEg2] = .3f;p.v[KnRange1] = p.v[KnRange2] = .3f;
  p.v[KnTempo] = 9.5f / KnossosSteps;p.v[KnSync] = 1;p.v[KnLength1] = p.v[KnLength2] = KnossosBits - 1;
  stamped(p);
}
void knossosCheck(KnossosPatch &p) {
  KnossosPatch d;knossosDefaults(d);
  for (int k = 0; k < KnossosValues; ++k) {
    auto &v = p.v[size_t(k)];const int n = knossosSteps(k);
    if (!std::isfinite(v)) v = d.v[size_t(k)];
    v = n ? float(std::clamp(int(std::lround(std::clamp(v, 0.f, 64.f))), 0, n - 1)) : clamp01(v);
  }
  for (auto &c : p.cable) if (c < -1 || c >= KnossosOuts) c = -1;
  for (auto *q : {&p.seq, &p.buffer.seq}) { for (auto &s : q->cv) for (auto &c : s) c = std::isfinite(c) ? std::clamp(c, -1.f, 1.f) : 0.f;for (auto &t : q->turned) t = uint8_t(t % 16); }
  if (p.recipe < -1 || p.recipe >= Count) p.recipe = -1;
  if (!p.stamp) stamped(p);
}

int knossosRecipes() { return Count; }
void knossosRecipe(KnossosPatch &p, int k, uint32_t seed) {
  k = std::clamp(k, 0, Count - 1);const auto &r = recipes[k];Rng rng(seed ^ 0x2545f491u);
  std::copy(std::begin(r.v), std::end(r.v), p.v.begin());std::copy(std::begin(r.cable), std::end(r.cable), p.cable.begin());
  p.seq = KnossosSeq{};for (int s = 0; s < 2; ++s) { p.seq.bits[size_t(s)] = r.bit[s];voltages(p, s, rng); }
  p.recipe = int16_t(k);knossosCheck(p);stamped(p);
}
std::string knossosRecipeName(int k) { return k < 0 || k >= Count ? "KNOSSOS" : std::string(familyNames[recipes[k].family]) + " / " + recipes[k].name; }
int knossosFamilies() { return Families; }
const char *knossosFamilyName(int f) { return f >= 0 && f < Families ? familyNames[f] : ""; }
int knossosFamilyOf(const KnossosPatch &p) { return p.recipe >= 0 && p.recipe < Count ? recipes[p.recipe].family : -1; }
int knossosFamilyNext(int family, int dir) { return ((family + dir) % Families + Families) % Families; }

// A new patch: a recipe of the family (any family first, so a large one is not drawn more), its knobs a little moved,
// every voltage new, and now and then its rhythms turned. The BUFFER holds it as it was drawn, so CORRUPT can be let
// loose and the start called back.
void knossosDraw(KnossosPatch &p, int family, uint32_t seed, float move) {
  Rng r(seed ^ 0x3c6ef372u);
  if (family < 0 || family >= Families) family = r.pick(Families);
  int list[Count], n = 0;for (int k = 0; k < Count; ++k) if (recipes[k].family == family) list[n++] = k;
  if (!n) { list[n++] = r.pick(Count); }
  int k = list[r.pick(n)];
  if (n > 1 && k == p.recipe) k = list[(int(std::find(list, list + n, k) - list) + 1) % n];
  knossosRecipe(p, k, r.next());
  nudge(p, r, move);
  for (int s = 0; s < 2; ++s) if (r.u() < .35f) p.seq.bits[size_t(s)] = turn(p.seq.bits[size_t(s)], p.length(s), r.pick(p.length(s)));
  heard(p, r);knossosCheck(p);stamped(p);
  knossosSave(p);
}
void knossosDrawSequence(KnossosPatch &p, uint32_t seed) {
  Rng r(seed ^ 0x7f4a7c15u);
  for (int s = 0; s < 2; ++s) {
    if (r.u() < .5f) p.v[size_t(KnLength1 + s)] = float(r.u() < .4f ? 7 : 2 + r.pick(6));
    const int n = p.length(s), was = std::max(1, count(p.seq.bits[size_t(s)], KnossosBits) * n / KnossosBits);
    const int hits = std::clamp(was + r.pick(5) - 2, 1, n);
    uint8_t b = spread(hits, n, r.pick(n));
    if (r.u() < .5f) { b = 0;int left = hits;for (int k = 0; k < n; ++k) if (r.pick(n - k) < left) { b = uint8_t(b | 1u << k);--left; } }
    for (int k = n; k < KnossosBits; ++k) if (r.u() < .4f) b = uint8_t(b | 1u << k);   // (what LENGTH hides)
    p.seq.bits[size_t(s)] = b;p.seq.turned[size_t(s)] = 0;voltages(p, s, r);
  }
  heard(p, r);knossosCheck(p);stamped(p);knossosSave(p);
}
// A variation: the same patch with other notes, another rhythm, a panel as a relative has it, or one more cable; a sharp
// one is another recipe of the family.
void knossosVary(KnossosPatch &p, uint32_t seed, float amount) {
  Rng r(seed ^ 0x9e3779b9u);
  if (p.recipe >= 0 && r.u() < amount * .5f) { knossosDraw(p, knossosFamilyOf(p), seed, KnossosMove);return; }
  nudge(p, r, .02f + .1f * amount);
  for (int s = 0; s < 2; ++s) {
    for (auto &c : p.seq.cv[size_t(s)]) if (r.u() < .3f + .6f * amount) c = r.b();
    if (r.u() < .3f + .5f * amount) p.seq.bits[size_t(s)] = turn(p.seq.bits[size_t(s)], p.length(s), 1 + r.pick(std::max(1, p.length(s) - 1)));
    for (int b = 0; b < p.length(s); ++b) if (r.u() < .15f * amount) p.seq.bits[size_t(s)] ^= uint8_t(1 << b);
    if (r.u() < .4f * amount) p.v[size_t(KnLength1 + s)] = float(2 + r.pick(6));
  }
  if (r.u() < .35f * amount) knossosDrawPart(p, r.pick(2) ? KpFolder : KpFilter, seed);
  if (r.u() < .35f * amount) extra(p, r, 0, KiTrigger);
  heard(p, r);knossosCheck(p);stamped(p);knossosSave(p);
}
// X held: the panel shown, anew. A knob panel as another recipe of the family has it (any recipe's when it has none);
// the sequencers, the bits and the buttons get a new pattern; a patch panel gets one more cable that can only add.
void knossosDrawPart(KnossosPatch &p, int panel, uint32_t seed) {
  Rng r(seed ^ 0x165667b1u);
  if (panel == KpBits || panel == KpButtons) { knossosDrawSequence(p, seed);return; }
  if (panel == KpPatch1) { extra(p, r, KiVco, KiVcf);return; }
  if (panel == KpPatch2) { extra(p, r, KiVcf, KiClock1);return; }
  if (panel == KpPatch3) { extra(p, r, KiClock1, KnossosIns);return; }
  KnossosPatch best = p;float far = -1;
  int list[16], n = knossosPanelCells(panel, list);
  n = int(std::remove_if(list, list + n, [](int c) { return c >= KnossosValues; }) - list);   // (a button holds nothing)
  for (int i = 0; i < 5; ++i) {   // the furthest of five, so the press is heard
    KnossosPatch to;to.recipe = p.recipe;knossosDraw(to, r.u() < .7f ? knossosFamilyOf(p) : -1, r.next(), .08f);
    float d = 0;for (int c = 0; c < n; ++c) if (list[c] != KnVolume) d += std::fabs(to.v[size_t(list[c])] - p.v[size_t(list[c])]) / float(std::max(1, knossosSteps(list[c]) - 1));
    if (d > far) { far = d;best = to; }
  }
  for (int c = 0; c < n; ++c) if (list[c] != KnVolume && list[c] != KnQtz && list[c] != KnSync) p.v[size_t(list[c])] = best.v[size_t(list[c])];
  if (panel == KpMixer) {   // something has to come in
    float &a = p.v[KnVcoLvl];if (a + p.v[KnRingLvl] + p.v[KnModLvl] + p.v[KnNoiseLvl] < .3f && p.cable[KiVcw] < 0) a = .5f;
  }
  heard(p, r);knossosCheck(p);stamped(p);
}

const char *knossosMacroName(int m) {
  static const char *n[KnossosMacros] = {"MOD VCO", "FM", "FOLD", "BIAS", "CUTOFF", "RESONANCE", "BLEND", "DECAY", "CORRUPT"};
  return m >= 0 && m < KnossosMacros ? n[m] : "";
}
int knossosMacroOf(int c) {
  switch (c) {
  case KnMod: return 0;case KnFm: return 1;case KnFold: return 2;case KnBias: return 3;case KnCut: return 4;case KnRes: return 5;case KnBlend: return 6;
  case KnEg1: case KnEg2: return 7;case KnCorrupt1: case KnCorrupt2: return 8;
  default: return -1;
  }
}
} // namespace amalthea
