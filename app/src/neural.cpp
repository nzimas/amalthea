// NEURAL's controls, network, sequencer and recipes (neural.hpp).
//
// The controls follow Axon 3's own parameters, in its own units and ranges (TUNE 20 Hz .. 1.5 kHz, FM RATIO 0.25 .. 6,
// FM AMOUNT 0 .. 10, the envelopes 10 ms .. 2 s with a SHAPE of -1 .. 1, the attacks to 25 ms, the filter 28 Hz ..
// 20 kHz, NOISE PITCH an octave each way, the busses 0 .. 100, THRESHOLD and OFFSET 0 .. 16, RATCHET SIZE 1/8 .. 4
// steps, eight repeats). The recipes are NEURAL's own: each draws seven voices inside the profiles of their kinds of
// drum, and a network in one of a handful of styles. The profiles take their shapes from where Axon's factory and
// designer sounds tend to sit by kind (numbers gathered over the whole set: how low a kick's oscillator is, how much
// noise a snare takes, how short a hat's noise is); no sound and no network of theirs is copied.
#include "neural.hpp"
#include "rhythm_distance.hpp"
#include "rhythm_shape.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
namespace amalthea {
namespace {
std::string fmt(const char *format, double v) { char b[32]; std::snprintf(b, sizeof b, format, v); return b; }
uint32_t mix32(uint32_t h) { h ^= h >> 16; h *= 0x85ebca6bu; h ^= h >> 13; h *= 0xc2b2ae35u; h ^= h >> 16; return h; }
uint32_t next(uint32_t &s) { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
float uni(uint32_t &s) { return float(next(s) >> 8) * (1.f / 16777216.f); }
float un(uint32_t &s, float lo, float hi) { return lo + (hi - lo) * uni(s); }
float lun(uint32_t &s, float lo, float hi) { return lo * std::pow(hi / lo, uni(s)); }   // log-uniform
int pick(uint32_t &s, int n) { return int((uint64_t(next(s)) * uint32_t(n)) >> 32); }
bool chance(uint32_t &s, float p) { return uni(s) < p; }

// ---- the controls' laws: their range, how a click moves them (fine, coarse), whether they step in ratio (Hz, ms)
enum Kind { Lin, Log, Sw };
struct Law { int lo, hi;Kind kind;float fine, coarse; };
Law voiceLaw(int k) {
  switch (k) {
  case NvTune: return {155, 902, Lin, 2, 50};
  case NvQuant: case NvWave: case NvRouting: case NvMute: case NvSolo: return {0, 1, Sw, 1, 1};
  case NvFmRatio: return {25, 600, Lin, 5, 50};
  case NvFmAmount: return {0, 1000, Lin, 10, 100};
  case NvBendAmount: case NvFilterModDepth: case NvPan: return {-100, 100, Lin, 2, 20};
  case NvBendDecay: case NvOscDecay: case NvModDecay: case NvNoiseDecay: return {10, 2000, Log, 1.04f, 1.25f};
  case NvBendShape: case NvOscShape: case NvModShape: case NvNoiseShape: return {-100, 100, Lin, 5, 25};
  case NvOscAttack: case NvNoiseAttack: return {0, 250, Lin, 2, 25};
  case NvShaperY: return {0, 95, Lin, 2, 10};
  case NvFilterFreq: return {28, 20000, Log, 1.03f, 1.25f};
  case NvFilterModSrc: return {0, NeuralModSrcs - 1, Sw, 1, 1};
  case NvFilterType: return {0, NeuralFilters - 1, Sw, 1, 1};
  case NvNoisePitch: return {-12, 12, Lin, 1, 12};
  default: return {0, 100, Lin, 2, 10};   // KLIK, SHAPER X, RES, NOISE MIX, the busses, OSC/NOISE, LEVEL, SEND
  }
}
Law neuronLaw(int k) {
  switch (k) {
  case NnThreshold: case NnOffset: return {0, NeuralMaxThreshold, Lin, 1, 4};
  case NnVelocity: return {0, 127, Lin, 4, 16};
  case NnRatchetSize: return {0, NeuralRatchetSizes - 1, Sw, 1, 1};
  case NnRatchets: return {0, 8, Lin, 1, 2};
  default: return {0, 100, Lin, 5, 25};   // LIKELIHOOD, VEL RAND, RATCHET chance
  }
}
int stepped(const Law &l, int v, int d, bool coarse) {
  if (l.kind == Sw) return ((v - l.lo + d) % (l.hi - l.lo + 1) + (l.hi - l.lo + 1)) % (l.hi - l.lo + 1) + l.lo;
  if (l.kind == Log) {
    const float f = coarse ? l.coarse : l.fine;
    int to = int(std::lround(std::max(1, v) * (d > 0 ? f : 1 / f)));
    if (to == v) to = v + d;
    return std::clamp(to, l.lo, l.hi);
  }
  return std::clamp(v + d * int(coarse ? l.coarse : l.fine), l.lo, l.hi);
}
float barOf(const Law &l, int v) {
  if (l.hi == l.lo) return 0;
  if (l.kind == Log) return std::clamp(std::log(float(std::max(v, l.lo)) / l.lo) / std::log(float(l.hi) / l.lo), 0.f, 1.f);
  return std::clamp(float(v - l.lo) / float(l.hi - l.lo), 0.f, 1.f);
}
int fromBar(const Law &l, float x) {
  x = std::clamp(x, 0.f, 1.f);
  if (l.kind == Log) return std::clamp(int(std::lround(l.lo * std::pow(float(l.hi) / l.lo, x))), l.lo, l.hi);
  return std::clamp(int(std::lround(l.lo + (l.hi - l.lo) * x)), l.lo, l.hi);
}

const char *const VoiceNames[NeuralVoiceParams] = {
  "TUNE", "PITCH QUANTIZE", "WAVE", "FM RATIO", "FM AMOUNT", "BEND AMOUNT", "BEND DECAY", "BEND SHAPE", "OSC ATTACK", "OSC DECAY", "OSC SHAPE",
  "FM DECAY", "FM SHAPE", "KLIK TONE", "KLIK LEVEL", "TIMBRE X", "TIMBRE Y", "FILTER FREQ", "FILTER RES", "FILTER MOD SOURCE", "FILTER MOD",
  "FILTER TYPE", "NOISE PITCH", "NOISE MIX", "NOISE ATTACK", "NOISE DECAY", "NOISE SHAPE", "FM BUSS OUT", "FM BUSS IN", "AM BUSS OUT",
  "AM BUSS IN", "OSC / NOISE", "FILTER ROUTING", "LEVEL", "PAN", "DELAY SEND", "MUTE", "SOLO"};
const char *const VoiceLabels[NeuralVoiceParams] = {
  "TUNE", "KEYS", "WAVE", "RATIO", "FM", "BEND", "DECAY", "SHAPE", "ATTACK", "DECAY", "SHAPE",
  "FM DEC", "FM SHP", "TONE", "KLIK", "TIMB X", "TIMB Y", "FREQ", "RES", "MOD SRC", "MOD",
  "TYPE", "PITCH", "MIX", "ATTACK", "DECAY", "SHAPE", "FM OUT", "FM IN", "AM OUT",
  "AM IN", "OSC/NZ", "ROUTE", "LEVEL", "PAN", "SEND", "MUTE", "SOLO"};
const char *const NeuronNames[NeuralNeuronParams] = {"THRESHOLD", "OFFSET", "LIKELIHOOD", "VELOCITY", "VEL RAND", "RATCHET", "RATCHET SIZE", "REPEATS"};
const char *const NeuronLabels[NeuralNeuronParams] = {"THRESH", "OFFSET", "LIKELY", "VELO", "V RAND", "RATCH", "SIZE", "REPEAT"};
const char *const RatchetSizes[NeuralRatchetSizes] = {"1/8", "1/4", "1/2", "1", "2", "4"};
const float RatchetSpacing[NeuralRatchetSizes] = {.125f, .25f, .5f, 1, 2, 4};
float tuneHz(int tenths) { return 440.f * std::exp2((tenths * .1f - 69.f) / 12.f); }
int tenthsOf(float hz) { return std::clamp(int(std::lround((69.f + 12.f * std::log2(std::max(hz, 1.f) / 440.f)) * 10.f)), 155, 902); }
std::string msText(int ms) { return ms >= 1000 ? fmt("%.2f S", ms / 1000.0) : std::to_string(ms) + " MS"; }
std::string pct(int v) { return std::to_string(v) + "%"; }
std::string signedPct(int v) { return (v > 0 ? "+" : "") + std::to_string(v) + "%"; }
} // namespace

const char *neuralRoleName(int r) {
  static const char *n[NeuralRoles] = {"KICK", "SNARE", "HAT", "OPEN HAT", "CLAP", "TOM", "BLIP", "ZAP", "BELL", "BASS", "CLICK", "METAL", "RIM"};
  return r >= 0 && r < NeuralRoles ? n[r] : "";
}
const char *neuralVoiceName(int k) { return k >= 0 && k < NeuralVoiceParams ? VoiceNames[k] : ""; }
const char *neuralVoiceLabel(int k) { return k >= 0 && k < NeuralVoiceParams ? VoiceLabels[k] : ""; }
const char *neuralNeuronName(int k) { return k >= 0 && k < NeuralNeuronParams ? NeuronNames[k] : ""; }
const char *neuralNeuronLabel(int k) { return k >= 0 && k < NeuralNeuronParams ? NeuronLabels[k] : ""; }
int neuralVoiceSteps(int k) { const Law l = voiceLaw(k); return l.kind == Sw ? l.hi - l.lo + 1 : 0; }
int neuralNeuronSteps(int k) { const Law l = neuronLaw(k); return l.kind == Sw ? l.hi - l.lo + 1 : k == NnThreshold || k == NnOffset || k == NnRatchets ? l.hi - l.lo + 1 : 0; }
bool neuralVoiceCentred(int k) { return k == NvBendAmount || k == NvFilterModDepth || k == NvPan || k == NvNoisePitch || k == NvBendShape || k == NvOscShape || k == NvModShape || k == NvNoiseShape; }
std::string neuralNoteName(int tenths) {
  static const char *s[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
  const int n = int(std::lround(tenths / 10.f));
  return std::string(s[((n % 12) + 12) % 12]) + std::to_string(n / 12 - 1);
}
std::string neuralVoiceText(const NeuralPatch &p, int i, int k) {
  if (i < 0 || i >= NeuralNeurons || k < 0 || k >= NeuralVoiceParams) return "";
  const int v = p.v[size_t(i)][size_t(k)];
  switch (k) {
  case NvTune: { if (p.v[size_t(i)][NvQuant]) return neuralNoteName(v); const float hz = tuneHz(v); return hz >= 1000 ? fmt("%.2f KHZ", hz / 1000) : fmt("%.0f HZ", hz); }
  case NvQuant: return v ? "NOTES" : "HZ";
  case NvWave: return v ? "TRIANGLE" : "SINE";
  case NvFmRatio: return fmt("%.2f", v / 100.0);
  case NvFmAmount: return fmt("%.1f", v / 100.0);
  case NvBendAmount: case NvFilterModDepth: return signedPct(v);
  case NvBendDecay: case NvOscDecay: case NvModDecay: case NvNoiseDecay: return msText(v);
  case NvBendShape: case NvOscShape: case NvModShape: case NvNoiseShape: return v == 0 ? std::string("LINEAR") : (v < 0 ? "FALL " : "HOLD ") + std::to_string(std::abs(v));
  case NvOscAttack: case NvNoiseAttack: return fmt("%.1f MS", v / 10.0);
  case NvFilterFreq: return v >= 1000 ? fmt("%.2f KHZ", v / 1000.0) : std::to_string(v) + " HZ";
  case NvFilterModSrc: { static const char *n[NeuralModSrcs] = {"NOISE ENV", "BEND ENV", "OSC"}; return n[std::clamp(v, 0, NeuralModSrcs - 1)]; }
  case NvFilterType: { static const char *n[NeuralFilters] = {"LP", "BP", "HP"}; return n[std::clamp(v, 0, NeuralFilters - 1)]; }
  case NvNoisePitch: return (v > 0 ? "+" : "") + std::to_string(v) + " ST";
  case NvNoiseMix: return v <= 0 ? std::string("METAL") : v >= 100 ? std::string("WHITE") : pct(v);
  case NvOscNoise: return v <= 0 ? std::string("OSC") : v >= 100 ? std::string("NOISE") : pct(v);
  case NvRouting: return v ? "OSC+NOISE" : "NOISE";
  case NvPan: return v == 0 ? std::string("C") : (v < 0 ? "L" : "R") + std::to_string(std::abs(v));
  case NvMute: case NvSolo: return v ? "ON" : "OFF";
  default: return pct(v);
  }
}
std::string neuralNeuronText(const NeuralPatch &p, int i, int k) {
  if (i < 0 || i >= NeuralNeurons || k < 0 || k >= NeuralNeuronParams) return "";
  const int v = p.n[size_t(i)][size_t(k)];
  switch (k) {
  case NnThreshold: case NnOffset: case NnVelocity: case NnRatchets: return std::to_string(v);
  case NnRatchetSize: return RatchetSizes[std::clamp(v, 0, NeuralRatchetSizes - 1)];
  default: return pct(v);
  }
}
float neuralVoiceBar(const NeuralPatch &p, int i, int k) { return i >= 0 && i < NeuralNeurons && k >= 0 && k < NeuralVoiceParams ? barOf(voiceLaw(k), p.v[size_t(i)][size_t(k)]) : 0.f; }
float neuralNeuronBar(const NeuralPatch &p, int i, int k) { return i >= 0 && i < NeuralNeurons && k >= 0 && k < NeuralNeuronParams ? barOf(neuronLaw(k), p.n[size_t(i)][size_t(k)]) : 0.f; }
void neuralVoiceStep(NeuralPatch &p, int i, int k, int d, bool coarse) {
  if (i < 0 || i >= NeuralNeurons || k < 0 || k >= NeuralVoiceParams || !d) return;
  auto &v = p.v[size_t(i)][size_t(k)];
  if (k == NvTune && p.v[size_t(i)][NvQuant]) {   // NOTES: a semitone a click (an octave coarse), on the semitone
    const int note = int(std::lround(v / 10.f)) + d * (coarse ? 12 : 1);
    v = int16_t(std::clamp(note * 10, 160, 900));
    return;
  }
  v = int16_t(stepped(voiceLaw(k), v, d, coarse));
  if (k == NvQuant && v) p.v[size_t(i)][NvTune] = int16_t(std::clamp(int(std::lround(p.v[size_t(i)][NvTune] / 10.f)) * 10, 160, 900));
}
void neuralNeuronStep(NeuralPatch &p, int i, int k, int d, bool coarse) {
  if (i < 0 || i >= NeuralNeurons || k < 0 || k >= NeuralNeuronParams || !d) return;
  p.n[size_t(i)][size_t(k)] = int16_t(stepped(neuronLaw(k), p.n[size_t(i)][size_t(k)], d, coarse));
}
const char *neuralResetName(int r) { static const char *n[NeuralResets] = {"NEVER", "1 BAR", "2 BARS", "4 BARS", "8 BARS"}; return n[std::clamp(r, 0, NeuralResets - 1)]; }
int neuralResetBars(int r) { static const int b[NeuralResets] = {0, 1, 2, 4, 8}; return b[std::clamp(r, 0, NeuralResets - 1)]; }
const char *neuralMacroName(int m) {
  static const char *n[NeuralMacros] = {"PITCH", "FM", "BEND", "DECAY", "NOISE", "CUTOFF", "RESONANCE", "TIMBRE", "LIKELIHOOD"};
  return m >= 0 && m < NeuralMacros ? n[m] : "";
}

// ---------------------------------------------------------------- the network
namespace {
// can `a` reach `b` along the connections?
bool reaches(const NeuralPatch &p, int a, int b) {
  uint8_t seen = uint8_t(1u << a), frontier = seen;
  while (frontier) {
    uint8_t nextF = 0;
    for (int i = 0; i < NeuralNeurons; ++i) if (frontier >> i & 1) nextF |= p.to[size_t(i)];
    nextF &= uint8_t(~seen); seen |= nextF; frontier = nextF;
  }
  return seen >> b & 1;
}
// the neurons in an order where every sender comes before its listeners (Kahn's), into `order`
void topo(const NeuralPatch &p, int8_t *order) {
  int in[NeuralNeurons] = {};
  for (int i = 0; i < NeuralNeurons; ++i) for (int j = 0; j < NeuralNeurons; ++j) if (p.to[size_t(i)] >> j & 1) ++in[j];
  int n = 0;uint8_t done = 0;
  while (n < NeuralNeurons) {
    int found = -1;
    for (int i = 0; i < NeuralNeurons && found < 0; ++i) if (!(done >> i & 1) && in[i] == 0) found = i;
    if (found < 0) { for (int i = 0; i < NeuralNeurons; ++i) if (!(done >> i & 1)) order[n++] = int8_t(i); return; }   // (a loop: never, but safe)
    done |= uint8_t(1u << found); order[n++] = int8_t(found);
    for (int j = 0; j < NeuralNeurons; ++j) if (p.to[size_t(found)] >> j & 1) --in[j];
  }
}
} // namespace
bool neuralCanConnect(const NeuralPatch &p, int from, int to) {
  if (from < 0 || to < 0 || from >= NeuralNeurons || to >= NeuralNeurons || from == to) return false;
  return !reaches(p, to, from);
}
bool neuralToggle(NeuralPatch &p, int from, int to) {
  if (from < 0 || to < 0 || from >= NeuralNeurons || to >= NeuralNeurons || from == to) return false;
  if (p.to[size_t(from)] >> to & 1) { p.to[size_t(from)] &= uint8_t(~(1u << to)); return true; }
  if (!neuralCanConnect(p, from, to)) return false;
  p.to[size_t(from)] |= uint8_t(1u << to);
  return true;
}
int neuralConnections(const NeuralPatch &p) { int c = 0; for (auto m : p.to) for (int j = 0; j < NeuralNeurons; ++j) c += m >> j & 1; return c; }
uint8_t neuralReached(const NeuralPatch &p) {
  uint8_t seen = 1, frontier = 1;
  while (frontier) {
    uint8_t nextF = 0;
    for (int i = 0; i < NeuralNeurons; ++i) if (frontier >> i & 1) nextF |= p.to[size_t(i)];
    nextF &= uint8_t(~seen); seen |= nextF; frontier = nextF;
  }
  return seen;
}
void neuralCheck(NeuralPatch &p) {
  for (int i = 0; i < NeuralNeurons; ++i) {
    for (int k = 0; k < NeuralVoiceParams; ++k) { const Law l = voiceLaw(k); auto &v = p.v[size_t(i)][size_t(k)]; v = int16_t(std::clamp(int(v), l.lo, l.hi)); }
    for (int k = 0; k < NeuralNeuronParams; ++k) { const Law l = neuronLaw(k); auto &v = p.n[size_t(i)][size_t(k)]; v = int16_t(std::clamp(int(v), l.lo, l.hi)); }
    p.role[size_t(i)] = int8_t(std::clamp(int(p.role[size_t(i)]), 0, NeuralRoles - 1));
  }
  // the network: no neuron sends to itself; a connection that would close a loop is dropped
  const auto was = p.to;
  p.to.fill(0);
  for (int i = 0; i < NeuralNeurons; ++i) for (int j = 0; j < NeuralNeurons; ++j) if ((was[size_t(i)] >> j & 1) && neuralCanConnect(p, i, j)) p.to[size_t(i)] |= uint8_t(1u << j);
  p.reset = int16_t(std::clamp(int(p.reset), 0, NeuralResets - 1));
  p.shift = int16_t(std::clamp(int(p.shift), 0, 63));
  p.recipe = int16_t(std::max(0, int(p.recipe)));
}

// ---------------------------------------------------------------- the panel
const char *neuralSectionName(int s) { static const char *n[NeuralSections] = {"NETWORK", "NEURON", "OSCILLATOR", "ENVELOPES", "KLIK + NOISE", "FILTER", "BUSS + MIX"}; return n[std::clamp(s, 0, NeuralSections - 1)]; }
const char *neuralSectionShort(int s) { static const char *n[NeuralSections] = {"NET", "TRIG", "OSC", "ENV", "KLIK", "VCF", "MIX"}; return n[std::clamp(s, 0, NeuralSections - 1)]; }
int neuralSectionControls(int s, int *list) {
  static const int neuron[] = {100 + NnThreshold, 100 + NnOffset, 100 + NnLikelihood, 100 + NnVelocity, 100 + NnVelRand, 100 + NnRatchetChance, 100 + NnRatchetSize, 100 + NnRatchets};
  static const int osc[] = {NvTune, NvQuant, NvWave, NvFmRatio, NvFmAmount, NvShaperX, NvShaperY, NvOscNoise};
  static const int env[] = {NvBendAmount, NvBendDecay, NvBendShape, NvModDecay, NvModShape, NvOscAttack, NvOscDecay, NvOscShape};
  static const int noise[] = {NvKlikTone, NvKlikLevel, NvNoisePitch, NvNoiseMix, NvNoiseAttack, NvNoiseDecay, NvNoiseShape};
  static const int filter[] = {NvFilterFreq, NvFilterRes, NvFilterType, NvFilterModSrc, NvFilterModDepth, NvRouting};
  static const int mixer[] = {NvFmOut, NvFmIn, NvAmOut, NvAmIn, NvLevel, NvPan, NvSend, NvMute, NvSolo};
  const int *src = nullptr;int n = 0;
  switch (s) {
  case NsecNeuron: src = neuron; n = 8; break;
  case NsecOsc: src = osc; n = 8; break;
  case NsecEnv: src = env; n = 8; break;
  case NsecNoise: src = noise; n = 7; break;
  case NsecFilter: src = filter; n = 6; break;
  case NsecMix: src = mixer; n = 9; break;
  default: return 0;
  }
  std::copy(src, src + n, list);
  return n;
}

// ---------------------------------------------------------------- the sequencer
void NeuralSeq::reset(const NeuralPatch &p) {
  for (int i = 0; i < NeuralNeurons; ++i) count[size_t(i)] = uint8_t(std::clamp(int(p.n[size_t(i)][NnOffset]), 0, NeuralMaxThreshold));
  for (int s = 0; s < p.shift; ++s) pulse(p);
}
uint8_t NeuralSeq::pulse(const NeuralPatch &p) {
  int8_t order[NeuralNeurons];topo(p, order);
  int heard[NeuralNeurons] = {};heard[0] = 1;
  uint8_t fired = 0;
  for (int o = 0; o < NeuralNeurons; ++o) {
    const int i = order[o];
    if (!heard[i]) continue;
    const int thr = std::clamp(int(p.n[size_t(i)][NnThreshold]), 0, NeuralMaxThreshold);
    int fires = 0;
    for (int h = 0; h < heard[i]; ++h) if (++count[size_t(i)] > thr) { count[size_t(i)] = 0; ++fires; }
    if (!fires) continue;
    fired |= uint8_t(1u << i);
    for (int j = 0; j < NeuralNeurons; ++j) if (p.to[size_t(i)] >> j & 1) heard[j] += fires;
  }
  return fired;
}
void neuralPattern(const NeuralPatch &p, uint8_t *fires, int pulses) {
  NeuralSeq s;s.reset(p);
  for (int k = 0; k < pulses; ++k) fires[k] = s.pulse(p);
}
NeuralHit neuralHitAt(const NeuralPatch &p, int i, long long place, float likelihoodScale) {
  NeuralHit h;
  if (i < 0 || i >= NeuralNeurons) return h;
  const auto &n = p.n[size_t(i)];
  uint32_t r = mix32(p.seed * 0x9e3779b9u ^ uint32_t(place) * 0x85ebca6bu ^ uint32_t(place >> 32) * 0x27d4eb2fu ^ uint32_t(i + 1) * 0xc2b2ae35u) | 1;
  auto u = [&] { r = mix32(r + 0x9e3779b9u); return float(r >> 8) * (1.f / 16777216.f); };
  h.sound = u() * 100.f < n[NnLikelihood] * likelihoodScale;
  h.velocity = n[NnVelocity] / 127.f * (1.f - u() * n[NnVelRand] * .01f);
  if (n[NnRatchets] > 0 && u() * 100.f < n[NnRatchetChance]) h.repeats = n[NnRatchets];
  h.spacing = RatchetSpacing[std::clamp(int(n[NnRatchetSize]), 0, NeuralRatchetSizes - 1)];
  return h;
}

// ---------------------------------------------------------------- the voices' profiles
namespace {
void defaults(NeuralPatch &p, int i) {
  auto &v = p.v[size_t(i)];
  v.fill(0);
  v[NvTune] = int16_t(tenthsOf(100)); v[NvFmRatio] = 100; v[NvBendDecay] = 50; v[NvBendShape] = -50; v[NvOscDecay] = 250; v[NvOscShape] = -50;
  v[NvModDecay] = 50; v[NvModShape] = -50; v[NvKlikTone] = 50; v[NvKlikLevel] = 70; v[NvFilterFreq] = 20000; v[NvNoiseMix] = 50;
  v[NvNoiseDecay] = 300; v[NvNoiseShape] = -50; v[NvRouting] = 1; v[NvLevel] = 100;
  auto &n = p.n[size_t(i)];
  n.fill(0);
  n[NnLikelihood] = 100; n[NnVelocity] = 112; n[NnRatchetSize] = 2;
}
void setHz(NeuralPatch &p, int i, float hz, bool quant) {
  int t = tenthsOf(hz);
  if (quant) t = std::clamp(int(std::lround(t / 10.f)) * 10, 160, 900);
  p.v[size_t(i)][NvTune] = int16_t(t); p.v[size_t(i)][NvQuant] = int16_t(quant);
}
inline int16_t I(float x) { return int16_t(std::lround(x)); }
// A voice of a kind, drawn inside its profile (Axon's sounds of that kind, by where their knobs sit).
void drawVoice(NeuralPatch &p, int i, int role, uint32_t &s) {
  defaults(p, i);
  p.role[size_t(i)] = int8_t(role);
  auto &v = p.v[size_t(i)];
  auto ratio = [&](std::initializer_list<float> l) { v[NvFmRatio] = I(100 * *(l.begin() + pick(s, int(l.size())))); };
  switch (role) {
  case NrKick:
    setHz(p, i, lun(s, 34, 72), chance(s, .5f)); v[NvWave] = chance(s, .2f);
    ratio({.25f, .5f, 1, 1.5f, 2}); v[NvFmAmount] = chance(s, .55f) ? 0 : I(un(s, 30, 250));
    v[NvBendAmount] = I(un(s, 28, 70)); v[NvBendDecay] = I(lun(s, 30, 200)); v[NvBendShape] = I(un(s, -90, -35));
    v[NvOscDecay] = I(lun(s, 200, 800)); v[NvOscShape] = I(un(s, -60, 10)); v[NvModDecay] = I(lun(s, 15, 90));
    v[NvKlikTone] = I(un(s, 8, 60)); v[NvKlikLevel] = I(un(s, 30, 100));
    if (chance(s, .25f)) v[NvShaperX] = I(un(s, 5, 32)); if (chance(s, .15f)) v[NvShaperY] = I(un(s, 5, 35));
    v[NvFilterFreq] = I(lun(s, 900, 20000)); v[NvFilterRes] = I(un(s, 0, 30));
    v[NvOscNoise] = I(un(s, 0, 12)); v[NvNoiseDecay] = I(lun(s, 10, 60)); v[NvLevel] = I(un(s, 92, 100));
    break;
  case NrSnare:
    setHz(p, i, lun(s, 140, 320), chance(s, .3f)); v[NvWave] = chance(s, .4f);
    ratio({1, 1.41f, 2.3f, 3.5f}); v[NvFmAmount] = I(un(s, 0, 300));
    v[NvBendAmount] = I(un(s, 10, 50)); v[NvBendDecay] = I(lun(s, 10, 60)); v[NvOscDecay] = I(lun(s, 60, 220));
    v[NvOscNoise] = I(un(s, 45, 75)); v[NvNoiseMix] = I(un(s, 55, 100)); v[NvNoiseDecay] = I(lun(s, 120, 380)); v[NvNoiseShape] = I(un(s, -100, -40));
    if (chance(s, .5f)) { v[NvFilterType] = NfBand; v[NvFilterFreq] = I(lun(s, 1500, 5000)); v[NvFilterRes] = I(un(s, 10, 50)); }
    else { v[NvFilterType] = NfHigh; v[NvFilterFreq] = I(lun(s, 300, 1200)); v[NvFilterRes] = I(un(s, 0, 30)); }
    v[NvRouting] = chance(s, .6f) ? 0 : 1; v[NvKlikLevel] = I(un(s, 30, 80)); v[NvKlikTone] = I(un(s, 50, 90)); v[NvLevel] = I(un(s, 58, 76));
    break;
  case NrHat: case NrOpenHat: {
    const bool open = role == NrOpenHat;
    v[NvOscNoise] = I(un(s, 90, 100)); v[NvNoiseMix] = chance(s, .5f) ? I(un(s, 0, 40)) : I(un(s, 60, 100)); v[NvNoisePitch] = I(un(s, -4, 7));
    v[NvNoiseDecay] = open ? I(lun(s, 250, 900)) : I(lun(s, 25, 110)); v[NvNoiseShape] = open ? I(un(s, -70, -25)) : I(un(s, -100, -60));
    if (open && chance(s, .4f)) { v[NvFilterType] = NfBand; v[NvFilterFreq] = I(lun(s, 6000, 10000)); }
    else { v[NvFilterType] = NfHigh; v[NvFilterFreq] = open ? I(lun(s, 3000, 7000)) : I(lun(s, 4000, 9000)); }
    v[NvFilterRes] = I(un(s, 0, 35)); v[NvRouting] = 0; v[NvKlikLevel] = I(un(s, 0, 30)); v[NvKlikTone] = I(un(s, 60, 100));
    v[NvOscDecay] = I(lun(s, 20, 80)); v[NvLevel] = open ? I(un(s, 32, 46)) : I(un(s, 34, 52)); v[NvPan] = I(un(s, -35, 35));
    break;
  }
  case NrClap:
    v[NvOscNoise] = 100; v[NvNoiseMix] = I(un(s, 70, 100)); v[NvNoiseDecay] = I(lun(s, 100, 260)); v[NvNoiseShape] = I(un(s, -90, -40));
    v[NvFilterType] = NfBand; v[NvFilterFreq] = I(lun(s, 900, 2600)); v[NvFilterRes] = I(un(s, 20, 60)); v[NvRouting] = 0;
    v[NvKlikLevel] = I(un(s, 0, 40)); v[NvLevel] = I(un(s, 52, 68));
    p.n[size_t(i)][NnRatchetChance] = I(un(s, 60, 100)); p.n[size_t(i)][NnRatchets] = int16_t(2 + pick(s, 2)); p.n[size_t(i)][NnRatchetSize] = int16_t(pick(s, 2));
    break;
  case NrTom:
    setHz(p, i, lun(s, 70, 260), chance(s, .5f));
    ratio({1, 1.5f, 2}); v[NvFmAmount] = I(un(s, 0, 150));
    v[NvBendAmount] = I(un(s, 10, 35)); v[NvBendDecay] = I(lun(s, 40, 200)); v[NvOscDecay] = I(lun(s, 150, 600));
    v[NvOscNoise] = I(un(s, 0, 15)); v[NvKlikLevel] = I(un(s, 20, 60)); v[NvFilterFreq] = I(lun(s, 1500, 20000));
    v[NvLevel] = I(un(s, 70, 92)); v[NvPan] = I(un(s, -50, 50));
    break;
  case NrBlip:
    setHz(p, i, lun(s, 400, 1400), true); v[NvWave] = chance(s, .5f);
    ratio({.5f, 1, 2, 3, 4}); v[NvFmAmount] = I(un(s, 0, 300)); v[NvModDecay] = I(lun(s, 10, 120));
    v[NvOscDecay] = I(lun(s, 20, 260)); v[NvOscShape] = I(un(s, -100, -30));
    if (chance(s, .3f)) { v[NvBendAmount] = I(un(s, -20, 20)); v[NvBendDecay] = I(lun(s, 10, 40)); }
    if (chance(s, .3f)) v[NvShaperY] = I(un(s, 10, 60));
    v[NvKlikLevel] = I(un(s, 0, 30)); v[NvLevel] = I(un(s, 40, 70)); v[NvPan] = I(un(s, -60, 60)); v[NvSend] = I(un(s, 0, 40));
    break;
  case NrZap:
    setHz(p, i, lun(s, 150, 900), chance(s, .3f));
    v[NvBendAmount] = chance(s, .7f) ? I(un(s, 60, 100)) : I(un(s, -100, -60)); v[NvBendDecay] = I(lun(s, 40, 400)); v[NvBendShape] = I(un(s, -80, 20));
    v[NvOscDecay] = I(lun(s, 80, 500)); v[NvFmAmount] = I(un(s, 100, 600)); v[NvFmRatio] = I(un(s, 25, 600)); v[NvModDecay] = I(lun(s, 30, 400));
    if (chance(s, .4f)) v[NvShaperY] = I(un(s, 20, 70));
    v[NvKlikLevel] = I(un(s, 0, 40)); v[NvLevel] = I(un(s, 50, 75)); v[NvPan] = I(un(s, -60, 60)); v[NvSend] = I(un(s, 0, 50));
    break;
  case NrBell:
    setHz(p, i, lun(s, 200, 1200), true);
    ratio({1.41f, 2.76f, 3.5f, 4.2f, 5.4f}); v[NvFmAmount] = I(un(s, 100, 400)); v[NvModDecay] = I(lun(s, 200, 1200));
    v[NvOscDecay] = I(lun(s, 500, 1800)); v[NvOscShape] = I(un(s, -50, 0)); v[NvKlikLevel] = I(un(s, 0, 25));
    v[NvLevel] = I(un(s, 38, 58)); v[NvPan] = I(un(s, -60, 60)); v[NvSend] = I(un(s, 10, 50));
    break;
  case NrBass:
    setHz(p, i, lun(s, 40, 110), true); v[NvWave] = chance(s, .5f);
    ratio({.5f, 1, 2}); v[NvFmAmount] = I(un(s, 50, 300)); v[NvModDecay] = I(lun(s, 40, 300));
    v[NvOscDecay] = I(lun(s, 150, 600)); v[NvOscShape] = I(un(s, -40, 0)); v[NvBendAmount] = I(un(s, 0, 12)); v[NvBendDecay] = I(lun(s, 10, 40));
    v[NvFilterFreq] = I(lun(s, 300, 1500)); v[NvFilterRes] = I(un(s, 20, 70)); v[NvFilterModSrc] = int16_t(chance(s, .5f) ? NmBendEnv : NmNoiseEnv);
    v[NvFilterModDepth] = I(un(s, 20, 80)); v[NvNoiseDecay] = I(lun(s, 80, 400)); v[NvKlikLevel] = I(un(s, 10, 50)); v[NvLevel] = I(un(s, 70, 90));
    break;
  case NrClick:
    setHz(p, i, lun(s, 800, 1500), chance(s, .3f));
    v[NvOscDecay] = I(lun(s, 10, 30)); v[NvOscShape] = -100; v[NvKlikLevel] = I(un(s, 70, 100)); v[NvKlikTone] = I(un(s, 30, 100));
    v[NvOscNoise] = I(un(s, 0, 50)); v[NvNoiseDecay] = I(lun(s, 10, 25)); v[NvFilterType] = NfHigh; v[NvFilterFreq] = I(lun(s, 800, 3000));
    v[NvLevel] = I(un(s, 42, 60)); v[NvPan] = I(un(s, -70, 70));
    break;
  case NrMetal:
    setHz(p, i, lun(s, 200, 800), false);
    v[NvOscNoise] = I(un(s, 70, 100)); v[NvNoiseMix] = I(un(s, 0, 25)); v[NvNoisePitch] = I(un(s, -12, 12));
    v[NvNoiseDecay] = I(lun(s, 120, 600)); v[NvFilterType] = NfBand; v[NvFilterFreq] = I(lun(s, 2000, 8000)); v[NvFilterRes] = I(un(s, 40, 80));
    v[NvRouting] = 0; v[NvAmIn] = I(un(s, 20, 60)); v[NvOscDecay] = I(lun(s, 60, 300)); v[NvLevel] = I(un(s, 38, 54)); v[NvPan] = I(un(s, -40, 40));
    break;
  case NrRim:
    setHz(p, i, lun(s, 400, 900), false);
    v[NvOscDecay] = I(lun(s, 15, 45)); v[NvOscShape] = -100; ratio({2.3f, 3.1f}); v[NvFmAmount] = I(un(s, 100, 300)); v[NvModDecay] = I(lun(s, 10, 40));
    v[NvOscNoise] = I(un(s, 10, 30)); v[NvNoiseDecay] = I(lun(s, 15, 40)); v[NvFilterType] = NfBand; v[NvFilterFreq] = I(lun(s, 1500, 3500));
    v[NvFilterRes] = I(un(s, 30, 60)); v[NvKlikLevel] = I(un(s, 60, 100)); v[NvKlikTone] = I(un(s, 60, 100)); v[NvLevel] = I(un(s, 60, 80));
    break;
  }
  for (int k = 0; k < NeuralVoiceParams; ++k) { const Law l = voiceLaw(k); v[size_t(k)] = int16_t(std::clamp(int(v[size_t(k)]), l.lo, l.hi)); }
}

// ---- the network's styles
enum Style { SGroove, SHouse, SPoly, SCascade, SWild, SSparse, SMelodic, SCrickets, SStorm, Styles };
// every neuron that the clock cannot reach is made to listen to one that it can (an earlier one in `order`)
void reachAll(NeuralPatch &p, const int *order, uint32_t &s) {
  for (int o = 1; o < NeuralNeurons; ++o) {
    const uint8_t reached = neuralReached(p);
    const int i = order[o];
    if (reached >> i & 1) continue;
    for (int tries = 0; tries < 12; ++tries) {
      const int from = order[pick(s, o)];
      if ((reached >> from & 1) && neuralToggle(p, from, i)) break;
    }
  }
}
void network(NeuralPatch &p, int style, uint32_t &s) {
  p.to.fill(0);
  for (int i = 0; i < NeuralNeurons; ++i) {
    auto &n = p.n[size_t(i)];
    n[NnThreshold] = 0; n[NnOffset] = 0; n[NnLikelihood] = 100; n[NnVelocity] = int16_t(96 + pick(s, 32)); n[NnVelRand] = int16_t(pick(s, 4) * 5);
    if (p.role[size_t(i)] != NrClap) { n[NnRatchetChance] = 0; n[NnRatchets] = 0; }
  }
  auto thr = [&](int i, int t, int off) { p.n[size_t(i)][NnThreshold] = int16_t(std::clamp(t, 0, 16)); p.n[size_t(i)][NnOffset] = int16_t(std::clamp(off, 0, 16)); };
  auto link = [&](int a, int b) { neuralToggle(p, a, b); };
  auto ratchets = [&](int i, float chanceOf, int most) {
    auto &n = p.n[size_t(i)];
    n[NnRatchetChance] = int16_t(std::lround(chanceOf)); n[NnRatchets] = int16_t(1 + pick(s, most)); n[NnRatchetSize] = int16_t(pick(s, 4));
  };
  int order[NeuralNeurons] = {0, 1, 2, 3, 4, 5, 6};
  for (int k = NeuralNeurons - 1; k > 1; --k) std::swap(order[k], order[1 + pick(s, k)]);   // neuron 1 first, the rest in any order
  switch (style) {
  case SGroove: case SHouse: {
    // 1: the hats, every sixteenth or every eighth; 2: the kick on the beat; 3: the backbeat, answering the kick
    // (now and then the kick and the backbeat move too: a dotted kick, half time, a late or a doubled snare)
    const bool eighths = style == SHouse || chance(s, .4f);
    thr(0, eighths ? 1 : 0, eighths ? 1 : 0);
    link(0, 1);
    if (style == SHouse || chance(s, .35f)) thr(1, eighths ? 1 : 3, eighths ? 1 : 3);   // four on the floor
    else {
      static const int kick16[][2] = {{2, 2}, {7, 7}, {5, 5}, {3, 1}, {2, 0}, {9, 9}}, kick8[][2] = {{2, 2}, {3, 3}, {0, 0}, {1, 0}, {4, 4}};
      const auto &k = eighths ? kick8[pick(s, 5)] : kick16[pick(s, 6)];
      thr(1, k[0], k[1]);
    }
    if (chance(s, .4f)) { link(1, 2); thr(2, 1, 0); }   // the backbeat: every other kick
    else {   // or counted off the hats: on 2 and 4, late, early, or doubled
      static const int snare16[][2] = {{7, 3}, {7, 1}, {5, 2}, {3, 1}, {11, 5}, {7, 0}}, snare8[][2] = {{3, 1}, {3, 0}, {2, 1}, {5, 2}};
      const auto &k = eighths ? snare8[pick(s, 4)] : snare16[pick(s, 6)];
      link(0, 2); thr(2, k[0], k[1]);
      if (chance(s, .3f)) link(1, 2);   // and the kick pushes it now and then
    }
    if (style == SHouse) { link(0, 3); thr(3, 1, 0); }   // the off-beat
    // the others answer the hats, the kick or each other on odd counts: the syncopations
    for (int o = style == SHouse ? 4 : 3; o < NeuralNeurons; ++o) {
      const int from = pick(s, o);
      link(from, o);
      static const int t[] = {2, 4, 5, 6, 7, 10, 12};
      const int tt = t[pick(s, 7)];
      thr(o, from == 0 ? tt : tt / 2, pick(s, tt + 1));
      if (chance(s, .3f)) p.n[size_t(o)][NnLikelihood] = int16_t(55 + pick(s, 9) * 5);
      if (chance(s, .2f)) ratchets(o, 30 + pick(s, 6) * 10, 3);
    }
    break;
  }
  case SPoly: {
    // a fast tick; the kick on the beat; the rest count 3, 5 and 7 of the tick or of the kick
    thr(0, 0, 0); link(0, 1); thr(1, 3, 3);
    static const int odd[] = {2, 4, 6, 8, 10};
    for (int o = 2; o < NeuralNeurons; ++o) {
      const int from = chance(s, .7f) ? 0 : pick(s, o);
      link(from, o);
      const int t = odd[pick(s, 5)];
      thr(o, from == 0 ? t : t / 2, pick(s, t + 1));
    }
    break;
  }
  case SCascade: {
    // a chain of dividers: each neuron listens to one before it, counting a little
    thr(0, pick(s, 2), 0);
    for (int o = 1; o < NeuralNeurons; ++o) {
      const int from = order[pick(s, o)], i = order[o];
      link(from, i);
      const int t = pick(s, 4);
      thr(i, t, pick(s, t + 1));
    }
    break;
  }
  case SWild: case SMelodic: {
    // Axon's NETWORK die: about a third of the connections, in some order; thresholds mostly low
    for (int a = 0; a < NeuralNeurons; ++a) for (int b = a + 1; b < NeuralNeurons; ++b) if (chance(s, .34f)) link(order[a], order[b]);
    for (int i = 0; i < NeuralNeurons; ++i) { const int t = std::min(16, pick(s, 4) + pick(s, 5)); thr(i, i == 0 ? pick(s, 3) : t, pick(s, t + 1)); }
    if (chance(s, .4f)) ratchets(order[1 + pick(s, NeuralNeurons - 1)], 20 + pick(s, 5) * 10, 4);
    break;
  }
  case SSparse: {
    thr(0, 1 + pick(s, 2), 0);
    for (int o = 1; o < NeuralNeurons; ++o) {
      const int from = order[pick(s, o)], i = order[o];
      link(from, i);
      if (chance(s, .25f)) link(order[pick(s, o)], i);
      const int t = 3 + pick(s, 9);
      thr(i, t, pick(s, t + 1));
      p.n[size_t(i)][NnLikelihood] = int16_t(50 + pick(s, 9) * 5);
    }
    break;
  }
  case SCrickets: case SStorm: {
    const bool storm = style == SStorm;
    thr(0, storm ? 0 : 1, 0);
    for (int o = 1; o < NeuralNeurons; ++o) {
      const int from = order[pick(s, o)], i = order[o];
      link(from, i);
      const int t = storm ? pick(s, 5) : 2 + pick(s, 8);
      thr(i, t, pick(s, t + 1));
      if (chance(s, storm ? .5f : .6f)) ratchets(i, 40 + pick(s, 7) * 10, storm ? 4 : 8);
      if (!storm) p.n[size_t(i)][NnLikelihood] = int16_t(45 + pick(s, 10) * 5);
    }
    break;
  }
  }
  reachAll(p, order, s);
}

// ---- the structured network: neuron 1 keeps the time and every other neuron counts it, each firing once every so many
// sixteenths (its PERIOD: a kick every beat, a snare every other one, the rest on 3, 4, 6, 8, 12 or 16), from a place of
// its own. The counts start again every bar, so what does not divide it leans against it and comes home on the one.
constexpr int Periods[] = {1, 2, 3, 4, 6, 8, 12, 16};
int periodOf(const NeuralPatch &p, int i) { return (p.n[size_t(i)][NnThreshold] + 1) * (i ? p.n[0][NnThreshold] + 1 : 1); }
bool halfway(int role) { return role == NrSnare || role == NrClap || role == NrOpenHat; }   // (they answer: half a period late)
bool periodFits(int role, int period, int rate) {   // whether a drum may take it, neuron 1 firing every `rate` sixteenths
  if (period % rate || period / rate > NeuralMaxThreshold + 1) return false;
  if (halfway(role)) return (period == 4 || period == 8 || period == 16) && (role == NrOpenHat || period >= 8) && (period / 2) % rate == 0;
  if (role == NrKick) return period != 1 && period != 12;
  return true;
}
void setPeriod(NeuralPatch &p, int i, int period, int late) {
  const int rate = i ? p.n[0][NnThreshold] + 1 : 1;
  const int threshold = std::clamp(period / rate - 1, 0, NeuralMaxThreshold);
  p.n[size_t(i)][NnThreshold] = int16_t(threshold);
  p.n[size_t(i)][NnOffset] = int16_t(std::clamp(threshold - late / rate, 0, threshold));
}
bool metric(const NeuralPatch &p) {   // whether a network is one of these, untouched in its bones
  const int rate = p.n[0][NnThreshold] + 1;
  if (p.reset != 1 || (p.to[0] & 0x7e) != 0x7e || (rate != 1 && rate != 2 && rate != 4 && rate != 6 && rate != 8)) return false;
  for (int i = 0; i < NeuralNeurons; ++i) {
    if ((i && p.to[size_t(i)]) || p.n[size_t(i)][NnLikelihood] != 100) return false;
    const int period = periodOf(p, i);
    if (std::find(std::begin(Periods), std::end(Periods), period) == std::end(Periods)) return false;
  }
  return true;
}
void meter(NeuralPatch &p, uint32_t &s, int avoid) {   // avoid: neuron 1's threshold until now
  p.to.fill(0);
  for (int i = 0; i < NeuralNeurons; ++i) {
    auto &n = p.n[size_t(i)];
    n[NnThreshold] = 0; n[NnOffset] = 0; n[NnLikelihood] = 100; n[NnVelocity] = int16_t(100 + pick(s, 28)); n[NnVelRand] = int16_t(pick(s, 3) * 5);
    if (p.role[size_t(i)] != NrClap) { n[NnRatchetChance] = 0; n[NnRatchets] = 0; }
    if (i) neuralToggle(p, 0, i);
  }
  p.reset = 1; p.shift = 0;
  // neuron 1's own rate: the eighths, else the beat (or, for a light sound, the sixteenths); a kick or a bass the beat
  const int lead = p.role[0];
  const bool heavy = lead == NrKick || lead == NrBass || lead == NrSnare || lead == NrZap;
  int rate = heavy ? 4 : 2;
  if (rate - 1 == avoid || chance(s, .2f)) { const int other = heavy ? (chance(s, .6f) ? 2 : 6) : chance(s, .7f) ? 4 : 1; if (other - 1 != avoid) rate = other; }
  p.n[0][NnThreshold] = int16_t(rate - 1); p.n[0][NnOffset] = int16_t(rate - 1);
  for (int i = 1; i < NeuralNeurons; ++i) {
    const int role = p.role[size_t(i)];
    static const int kick[] = {4, 4, 4, 8, 6, 3}, back[] = {8, 8, 8, 16}, open[] = {4, 4, 8}, hat[] = {2, 2, 4, 3}, other[] = {16, 8, 12, 6, 6, 3};
    int period = 0;
    for (int tries = 0; tries < 16 && !period; ++tries) {
      const int at = role == NrKick ? kick[pick(s, 6)] : role == NrSnare || role == NrClap ? back[pick(s, 4)] : role == NrOpenHat ? open[pick(s, 3)] : role == NrHat ? hat[pick(s, 4)] : other[pick(s, 6)];
      if (periodFits(role, at, rate)) period = at;
    }
    if (!period) period = rate * 2;
    const int places = std::max(1, std::min(period, 16) / rate);
    setPeriod(p, i, period, halfway(role) ? period / 2 : role == NrKick || role == NrBass ? 0 : rate * pick(s, places));
  }
}

// ---- the recipes: a name, its seven voices, a network style, the reset
struct Recipe { const char *name;int style;int role[NeuralNeurons];int reset;int kitRole; };
const Recipe Recipes[] = {
  {"BASIC NET",        SGroove,   {NrHat, NrKick, NrSnare, NrTom, NrClick, NrOpenHat, NrBlip}, 2, DrumKick},
  {"HOUSE SYNAPSE",    SHouse,    {NrHat, NrKick, NrClap, NrOpenHat, NrRim, NrTom, NrBell}, 1, DrumSnare},
  {"POLYRHYTHM MILL",  SPoly,     {NrClick, NrKick, NrMetal, NrTom, NrRim, NrSnare, NrHat}, 3, DrumMetal},
  {"CASCADE",          SCascade,  {NrHat, NrKick, NrTom, NrBlip, NrMetal, NrSnare, NrZap}, 3, DrumPerc},
  {"RANDOM CORTEX",    SWild,     {NrKick, NrSnare, NrHat, NrZap, NrBlip, NrMetal, NrClick}, 2, DrumNoise},
  {"CRICKETS",         SCrickets, {NrClick, NrBlip, NrBlip, NrClick, NrZap, NrBell, NrHat}, 0, DrumTexture},
  {"PENTATONIC NET",   SMelodic,  {NrBass, NrBlip, NrBell, NrBlip, NrBass, NrKick, NrHat}, 2, DrumPulse},
  {"DUB SYNAPSE",      SSparse,   {NrKick, NrRim, NrBell, NrOpenHat, NrZap, NrSnare, NrClick}, 4, DrumTexture},
  {"MACHINE TALK",     SWild,     {NrZap, NrBlip, NrMetal, NrClick, NrZap, NrBlip, NrKick}, 0, DrumNoise},
  {"BROKEN BEAT",      SGroove,   {NrHat, NrKick, NrSnare, NrRim, NrTom, NrClap, NrMetal}, 2, DrumSnare},
  {"IRON LATTICE",     SPoly,     {NrMetal, NrKick, NrMetal, NrClick, NrOpenHat, NrRim, NrSnare}, 3, DrumMetal},
  {"NERVE STORM",      SStorm,    {NrHat, NrKick, NrSnare, NrClap, NrClick, NrZap, NrMetal}, 1, DrumHats},
  {"TOM CIRCUIT",      SCascade,  {NrRim, NrKick, NrTom, NrTom, NrTom, NrClick, NrOpenHat}, 2, DrumPerc},
  {"ACID NEURON",      SMelodic,  {NrHat, NrBass, NrBass, NrKick, NrClap, NrBlip, NrClick}, 1, DrumPulse},
};
constexpr int RecipeCount = int(sizeof Recipes / sizeof *Recipes);
// the busses: a couple of voices send, a couple take (the voices modulate each other in the network's rhythm)
void busses(NeuralPatch &p, uint32_t &s, float amount) {
  for (int i = 0; i < NeuralNeurons; ++i) { auto &v = p.v[size_t(i)]; v[NvFmOut] = v[NvFmIn] = v[NvAmOut] = 0; if (p.role[size_t(i)] != NrMetal) v[NvAmIn] = 0; }
  if (!chance(s, .25f + .6f * amount)) return;
  const int senders = 1 + pick(s, 2), takers = 1 + pick(s, 3);
  for (int k = 0; k < senders; ++k) p.v[size_t(pick(s, NeuralNeurons))][NvFmOut] = int16_t(10 + pick(s, 9) * 5);
  for (int k = 0; k < takers; ++k) p.v[size_t(pick(s, NeuralNeurons))][NvFmIn] = int16_t(10 + pick(s, 11) * 5);
  if (chance(s, .45f * (.5f + amount))) {
    p.v[size_t(pick(s, NeuralNeurons))][NvAmOut] = int16_t(20 + pick(s, 9) * 5);
    p.v[size_t(pick(s, NeuralNeurons))][NvAmIn] = int16_t(20 + pick(s, 9) * 5);
  }
}
// the rhythm in a fingerprint: who fires on each of four bars of sixteenths
struct Print { uint8_t f[64]; bool operator==(const Print &o) const { return std::equal(f, f + 64, o.f); } };
Print print(const NeuralPatch &p) { Print r{}; neuralPattern(p, r.f, 64); return r; }
// how different two rhythms sound: each voice's hits compared, weighted by how loud and how sure it is (a kick, a
// snare, a clap or a bass counts half again)
float distance(const NeuralPatch &p, const Print &a, const Print &b) {
  RhythmCount c;
  for (int i = 0; i < NeuralNeurons; ++i) {
    const auto &v = p.v[size_t(i)];
    if (v[NvMute]) continue;
    const int role = p.role[size_t(i)];
    const float main = role == NrKick || role == NrSnare || role == NrClap || role == NrBass ? 1.5f : 1;
    const float w = main * std::max(0, int(v[NvLevel])) * (.3f + .7f * p.n[size_t(i)][NnLikelihood] / 100.f);
    for (int k = 0; k < 64; ++k) { const bool x = a.f[k] >> i & 1, y = b.f[k] >> i & 1; c.differ += w * float(x != y); c.either += w * float(x || y); }
  }
  return rhythmDistance(c);
}
} // namespace

int neuralRecipes() { return RecipeCount; }
const char *neuralRecipeName(int r) { return Recipes[std::clamp(r, 0, RecipeCount - 1)].name; }
int neuralRecipeRole(int r) { return Recipes[std::clamp(r, 0, RecipeCount - 1)].kitRole; }
int neuralRecipeOfRole(int role, uint32_t seed) {
  int list[RecipeCount];int n = 0;
  for (int k = 0; k < RecipeCount; ++k) if (Recipes[k].kitRole == role) list[n++] = k;
  if (!n) return int(mix32(seed) % RecipeCount);
  return list[mix32(seed ^ 0x5eed) % uint32_t(n)];
}
void neuralDraw(NeuralPatch &p, uint32_t seed, int recipe) {
  uint32_t s = mix32(seed ? seed : 1) | 1;
  if (recipe < 0 || recipe >= RecipeCount) recipe = pick(s, RecipeCount);
  const Recipe &r = Recipes[recipe];
  p = NeuralPatch{};
  p.recipe = int16_t(recipe); p.seed = seed ? seed : 1; p.reset = int16_t(r.reset); p.shift = 0;
  for (int i = 0; i < NeuralNeurons; ++i) drawVoice(p, i, r.role[i], s);
  network(p, r.style, s);
  busses(p, s, r.style == SWild || r.style == SStorm ? 1.f : r.style == SGroove || r.style == SHouse ? .2f : .5f);
}
namespace {
// what the voices play: each sounding neuron's share of the pulses in the long run (its fires: what it hears over its
// THRESHOLD + 1, at most every pulse; by its LIKELIHOOD), on average; muted neurons and those nothing reaches do not count
float playedShare(const NeuralPatch &p, float *each = nullptr) {
  int8_t order[NeuralNeurons];topo(p, order);
  double rate[NeuralNeurons] = {}, heard[NeuralNeurons] = {};heard[0] = 1;
  for (int o = 0; o < NeuralNeurons; ++o) {
    const int i = order[o];
    rate[i] = heard[i] / (std::clamp(int(p.n[size_t(i)][NnThreshold]), 0, NeuralMaxThreshold) + 1);
    for (int j = 0; j < NeuralNeurons; ++j) if (p.to[size_t(i)] >> j & 1) heard[j] += rate[i];
  }
  const uint8_t reached = neuralReached(p);
  float sum = 0;int voices = 0;
  for (int i = 0; i < NeuralNeurons; ++i) {
    float r = 0;
    if ((reached >> i & 1) && !p.v[size_t(i)][NvMute]) { r = float(std::min(1.0, rate[i])) * p.n[size_t(i)][NnLikelihood] * .01f; sum += r; ++voices; }
    if (each) each[i] = r;
  }
  return voices ? sum / float(voices) : 0.f;
}
}
void neuralApplyFeel(NeuralPatch &p, const HolosFeel &f, int avoid) {
  // a kit of seven: what each plays on average, a fifth of the sixteenths at 40 %
  const float share = feelShare(f.density), want = std::clamp(share * (.8f + .2f * share), .02f, 1.f), close = .25f / 16;
  if (metric(p)) {   // a structured network: the periods alone, each to another a drum may take, neuron 1 last
    for (int round = 0; round < 32; ++round) {
      const float off = std::fabs(playedShare(p) - want);
      if (off <= close) break;
      NeuralPatch best = p;float bestOff = off - 1e-4f;
      for (int i = 1; i < NeuralNeurons; ++i) {
        const int rate = p.n[0][NnThreshold] + 1, was = periodOf(p, i), late = (p.n[size_t(i)][NnThreshold] - p.n[size_t(i)][NnOffset]) * rate, role = p.role[size_t(i)];
        const int at = int(std::find(std::begin(Periods), std::end(Periods), was) - std::begin(Periods));
        for (int d : {-1, 1}) {
          int k = at + d;
          while (k >= 0 && k < int(std::size(Periods)) && !periodFits(role, Periods[k], rate)) k += d;
          if (k < 0 || k >= int(std::size(Periods))) continue;
          NeuralPatch q = p;setPeriod(q, i, Periods[k], halfway(role) ? Periods[k] / 2 : late % Periods[k]);
          const float x = std::fabs(playedShare(q) - want);
          if (x < bestOff) { bestOff = x; best = q; }
        }
      }
      if (bestOff >= off - 1e-4f) break;
      p = best;
    }
  }
  const bool settled = metric(p) && std::fabs(playedShare(p) - want) <= .08f;   // (near enough: its counts stay whole)
  // the thresholds, a click at a time, while it comes nearer (neuron 1 never back to `avoid`: a new rhythm's rate)
  float now = playedShare(p);
  for (int round = 0; round < 96 && !settled && std::fabs(now - want) > close; ++round) {
    int bi = -1, bd = 0;float best = std::fabs(now - want);
    for (int i = 0; i < NeuralNeurons; ++i) for (int d : {-1, 1}) {
      const int t = p.n[size_t(i)][NnThreshold] + d;
      if (t < 0 || t > NeuralMaxThreshold || (i == 0 && t == avoid)) continue;
      NeuralPatch q = p;q.n[size_t(i)][NnThreshold] = int16_t(t);
      const float x = std::fabs(playedShare(q) - want) + (i == 0 ? .004f : 0.f);   // (neuron 1 last: the others first)
      if (x < best - 1e-6f) { best = x; bi = i; bd = d; }
    }
    if (bi < 0) break;
    p.n[size_t(bi)][NnThreshold] = int16_t(p.n[size_t(bi)][NnThreshold] + bd);
    for (int i = 0; i < NeuralNeurons; ++i) p.n[size_t(i)][NnOffset] = int16_t(std::min(p.n[size_t(i)][NnOffset], p.n[size_t(i)][NnThreshold]));
    now = playedShare(p);
  }
  // then the LIKELIHOODs: the busiest voice heard less often, or the quietest more often
  for (int round = 0; round < 80 && !settled && std::fabs(now - want) > close; ++round) {
    float each[NeuralNeurons];playedShare(p, each);
    int pick = -1;
    for (int i = 0; i < NeuralNeurons; ++i) {
      if (each[i] <= 0) continue;
      const int l = p.n[size_t(i)][NnLikelihood];
      if (now > want ? l <= 20 : l >= 100) continue;
      if (pick < 0 || (now > want ? each[i] > each[pick] : each[i] < each[pick])) pick = i;
    }
    if (pick < 0) break;
    p.n[size_t(pick)][NnLikelihood] = int16_t(std::clamp(p.n[size_t(pick)][NnLikelihood] + (now > want ? -5 : 5), 20, 100));
    now = playedShare(p);
  }
  // RATCHETS: none at all, or each neuron's chance from their share (25 %: one hit in thirteen or so)
  const float r = f.ratchet / 1000.f;
  for (auto &n : p.n) {
    if (!f.ratchets) { n[NnRatchets] = 0; continue; }
    n[NnRatchetChance] = int16_t(std::clamp(int(std::lround(r * r * 120)), 0, 100));
    if (n[NnRatchets] <= 0 && r > 0) n[NnRatchets] = 1;
  }
}
float neuralPlayedShare(const NeuralPatch &p) { return playedShare(p); }
void neuralDrawRhythm(NeuralPatch &p, uint32_t seed, const HolosFeel *feel) {
  const Print was = print(p);
  uint32_t s = mix32(seed ? seed : 1) | 1;
  const int base = Recipes[std::clamp(int(p.recipe), 0, RecipeCount - 1)].style;
  const bool structured = feel && feelStructured(feel->complexity, seed);
  // drawn until at least half of what is heard moves (the most different of the tries otherwise): never a near copy
  NeuralPatch best = p;float bestD = -1;
  for (int tries = 0; tries < 32; ++tries) {
    const int style = chance(s, .2f) ? pick(s, Styles) : base;
    NeuralPatch q = p;
    if (structured) meter(q, s, p.n[0][NnThreshold]); else network(q, style, s);
    // neuron 1 hears the clock and drives the rest: it always takes another rate (its threshold differs), so the
    // whole network re-counts. A groove keeps it to a sixteenth, an eighth, a dotted eighth or a quarter.
    if (!structured) {
      const int old = p.n[0][NnThreshold], most = style == SGroove || style == SHouse ? 4 : 6;
      int t = pick(s, most - (old < most ? 1 : 0));
      if (old < most && t >= old) ++t;
      q.n[0][NnThreshold] = int16_t(t); q.n[0][NnOffset] = int16_t(pick(s, t + 1));
    }
    q.seed = mix32(s) | 1;
    if (!structured && chance(s, .25f)) q.reset = int16_t(pick(s, NeuralResets));
    if (feel) neuralApplyFeel(q, *feel, p.n[0][NnThreshold]);   // (the row's DENSITY and RATCHETS; neuron 1 still at another rate)
    const float d = distance(q, was, print(q));
    if (d >= RhythmNew) { p = q; return; }
    if (d > bestD) { bestD = d; best = q; }
  }
  p = best;
}
void neuralVary(NeuralPatch &p, uint32_t seed, float amount) {
  uint32_t s = mix32(seed ? seed : 1) | 1;
  amount = std::clamp(amount, 0.f, 1.f);
  for (int i = 0; i < NeuralNeurons; ++i) {
    auto &v = p.v[size_t(i)];
    for (int k = 0; k < NeuralVoiceParams; ++k) {
      const Law l = voiceLaw(k);
      if (l.kind == Sw || k == NvLevel || k == NvPan || k == NvSend || k == NvMute || k == NvSolo || k == NvQuant) continue;
      if (k == NvTune) {   // a kick stays low: the pitch moves by a few semitones at most
        const int d = int(std::lround((uni(s) * 2 - 1) * 5 * amount)) * 10;
        v[NvTune] = int16_t(std::clamp(int(v[NvTune]) + d, 160, 900));
        continue;
      }
      if (!chance(s, .55f)) continue;
      const float bar = barOf(l, v[size_t(k)]) + (uni(s) * 2 - 1) * .3f * amount;
      v[size_t(k)] = int16_t(fromBar(l, bar));
    }
    if (v[NvOscNoise] < 85 && p.role[size_t(i)] != NrHat && p.role[size_t(i)] != NrOpenHat && p.role[size_t(i)] != NrClap) v[NvOscDecay] = int16_t(std::max<int>(v[NvOscDecay], 15));
  }
  if (chance(s, .35f * amount)) busses(p, s, amount);
}
void neuralDrawSection(NeuralPatch &p, int neuron, int section, uint32_t seed) {
  uint32_t s = mix32(seed ? seed : 1) | 1;
  neuron = std::clamp(neuron, 0, NeuralNeurons - 1);
  if (section == NsecNetwork) {   // new wiring, the counts kept
    const Print was = print(p);
    for (int tries = 0; tries < 16; ++tries) {
      NeuralPatch q = p;q.to.fill(0);
      int order[NeuralNeurons] = {0, 1, 2, 3, 4, 5, 6};
      for (int k = NeuralNeurons - 1; k > 1; --k) std::swap(order[k], order[1 + pick(s, k)]);
      for (int a = 0; a < NeuralNeurons; ++a) for (int b = a + 1; b < NeuralNeurons; ++b) if (chance(s, .34f)) neuralToggle(q, order[a], order[b]);
      reachAll(q, order, s);
      if (!(print(q) == was)) { p = q; return; }
    }
    return;
  }
  if (section == NsecNeuron) {
    auto &n = p.n[size_t(neuron)];
    const int t = neuron == 0 ? pick(s, 3) : pick(s, 9);
    n[NnThreshold] = int16_t(t); n[NnOffset] = int16_t(pick(s, t + 1));
    n[NnLikelihood] = int16_t(chance(s, .6f) ? 100 : 50 + pick(s, 10) * 5);
    n[NnVelocity] = int16_t(80 + pick(s, 48)); n[NnVelRand] = int16_t(pick(s, 7) * 5);
    if (chance(s, .4f)) { n[NnRatchetChance] = int16_t(20 + pick(s, 9) * 10); n[NnRatchets] = int16_t(1 + pick(s, 5)); n[NnRatchetSize] = int16_t(pick(s, 5)); }
    else { n[NnRatchetChance] = 0; n[NnRatchets] = 0; }
    return;
  }
  // a voice's section: a new voice of its kind (now and then another kind), that section's controls taken from it
  NeuralPatch fresh = p;
  const int role = chance(s, .25f) ? pick(s, NeuralRoles) : p.role[size_t(neuron)];
  drawVoice(fresh, neuron, role, s);
  int list[12];const int count = neuralSectionControls(section, list);
  for (int c = 0; c < count; ++c) {
    const int k = list[c];
    if (k >= NeuralNeuronControl || k == NvMute || k == NvSolo || k == NvLevel) continue;
    p.v[size_t(neuron)][size_t(k)] = fresh.v[size_t(neuron)][size_t(k)];
  }
  if (section == NsecOsc) p.role[size_t(neuron)] = int8_t(role);
}
void neuralThresholds(NeuralPatch &p, int d) {
  for (int i = 1; i < NeuralNeurons; ++i) { auto &t = p.n[size_t(i)][NnThreshold]; t = int16_t(std::clamp(t + d, 0, NeuralMaxThreshold)); }
}
} // namespace amalthea
