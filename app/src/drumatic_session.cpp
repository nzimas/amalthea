// DRUMATIC's session files (drumatic.hpp). Plain text, one fact a line, written to a temporary file and renamed into
// place, so a session on the card is always whole. LIFEBLOOD's network goes beside it in its own format.
#include "drumatic.hpp"
#include "core.hpp"
#include "lifeblood.hpp"
#include <algorithm>
#include <cstdio>
#include "rhythm_shape.hpp"
#include <filesystem>
#include <fstream>
#include <sstream>
namespace amalthea {
namespace {
constexpr const char *Magic = "AMALTHEA DRUMATIC 1";
void writeFx(std::ostream &o, const GranolaFx &x) {
  for (int v : {x.delayTime, x.delayFeedback, x.delayTone, x.delayLevel, x.reverbDecay, x.reverbPredelay, x.reverbWidth, x.reverbLow, x.reverbHigh, x.reverbLevel,
                x.compThreshold, x.compRatio, x.compAttack, x.compRelease, int(x.compOn), x.compMakeup}) o << ' ' << v;
}
bool readFx(std::istream &l, GranolaFx &x) {
  GranolaFx r;
  for (int *v : {&r.delayTime, &r.delayFeedback, &r.delayTone, &r.delayLevel, &r.reverbDecay, &r.reverbPredelay, &r.reverbWidth, &r.reverbLow, &r.reverbHigh, &r.reverbLevel,
                 &r.compThreshold, &r.compRatio, &r.compAttack, &r.compRelease}) { l >> *v; *v = std::clamp(*v, 0, 100); }
  if (!l) return false;
  { int on = 0, makeup = 0; if (l >> on >> makeup) { r.compOn = on == 1; r.compMakeup = std::clamp(makeup, 0, 100); } else { r.compOn = true; r.compMakeup = 0; } }   // (before build 274: always on)
  x = r;
  return true;
}
// A row's mix and LFOs: LEVEL, TUNE, PAN, WIDTH, the filter, the sends, MUTE, SOLO, the LFOs off, the seed; then
// the four LFOs (shape, rate, phase) and the MOD MATRIX.
void writeMix(std::ostream &o, const DrumaticRow &r) {
  o << ' ' << r.value[GLevel] << ' ' << r.tune << ' ' << r.pan << ' ' << r.width << ' ' << r.filter << ' ' << r.cutoff << ' ' << r.resonance << ' ' << r.delay << ' ' << r.reverb
    << ' ' << int(r.mute) << ' ' << int(r.solo) << ' ' << int(r.lfoOff) << ' ' << r.seed;
  for (const auto &l : r.lfo) o << ' ' << int(l.shape) << ' ' << l.rate << ' ' << l.phase;
  for (const auto &row : r.mod) for (auto a : row) o << ' ' << int(a);
  o << ' ' << r.clock << ' ' << r.direction << ' ' << r.swing;   // RHYTHM
  for (auto dv : r.lfoDiv) o << ' ' << int(dv);                  // the LFOs' divisions (from build 130)
  o << ' ' << r.feel.density << ' ' << r.feel.complexity << ' ' << int(r.feel.ratchets) << ' ' << r.feel.ratchet;   // the FEEL (from build 140)
  o << " 2 " << r.feel.swell;   // its curves (from build 274: rhythm_shape.hpp; without it the values are straight shares), its swell (from build 276)
}
// The FEEL of a session from before the curves, by the row's engine: the values that play as the old ones did. (The
// patches keep their own steps and knobs; only what is read as it plays, and the next turn of a knob, go through these.)
void feelFromBefore(DrumaticRow &r) {
  const float d = r.feel.density / 1000.f;
  r.feel.density = int16_t(r.engine == DeByteme ? feelBreakDensityOf(d) : feelDensityOf(r.engine == DeMekanos ? std::pow(.2f + .8f * d, 1 / .75f) : d));
  r.feel.complexity = int16_t(feelComplexityOf(r.feel.complexity / 1000.f));
}
bool readMix(std::istream &l, DrumaticRow &r, bool &before) {
  int mute = 0, solo = 0, off = 0;
  l >> r.value[GLevel] >> r.tune >> r.pan >> r.width >> r.filter >> r.cutoff >> r.resonance >> r.delay >> r.reverb >> mute >> solo >> off >> r.seed;
  for (auto &f : r.lfo) { int shape = 0; l >> shape >> f.rate >> f.phase; f.shape = uint8_t(std::clamp(shape, 0, GranolaLfoShapes - 1)); f.rate = std::clamp(f.rate, GranolaRateMin, GranolaRateMax); f.phase = std::clamp(f.phase, 0.f, 1.f); }
  for (auto &row : r.mod) for (auto &a : row) { int v = 0; l >> v; a = int8_t(std::clamp(v, -100, 100)); }
  l >> r.clock >> r.direction >> r.swing;
  if (!l) return false;
  { std::array<int, GranolaLfos> dv{};bool ok = true;for (auto &v : dv) if (!(l >> v)) ok = false;
    if (ok) for (int k = 0; k < GranolaLfos; ++k) r.lfoDiv[size_t(k)] = uint8_t(std::clamp(dv[size_t(k)], 0, HolosSyncDivisions - 1));
    else { l.clear(); drumaticSyncLfos(r); } }   // (build 129: from the rates)
  { int d = 0, c = 0, on = 0, rt = 0;   // (before build 140: none)
    if (l >> d >> c >> on >> rt) { r.feel.density = int16_t(std::clamp(d, 0, HolosPMax)); r.feel.complexity = int16_t(std::clamp(c, 0, HolosPMax)); r.feel.ratchets = on == 1; r.feel.ratchet = int16_t(std::clamp(rt, 0, HolosPMax)); }
    else { l.clear(); r.feel = HolosFeel{}; r.feel.density = 300; r.feel.complexity = 0; r.feel.ratchets = true; r.feel.ratchet = 0; } }   // (a session from before: the engines play as they did)
  { int curves = 0; before = !(l >> curves) || curves < 2; int sw = 0; r.feel.swell = !before && l >> sw ? int16_t(std::clamp(sw, 0, HolosPMax)) : int16_t(0); l.clear(); }   // (none before: every hit as hard as it was)
  r.clock = std::clamp(r.clock, 0, DrumaticClocks - 1); r.direction = std::clamp(r.direction, 0, DrumaticDirections - 1); r.swing = std::clamp(r.swing, -1, 100);
  r.mute = mute == 1; r.solo = solo == 1; r.lfoOff = off == 1;
  r.tune = std::clamp(r.tune, -24, 24); r.pan = std::clamp(r.pan, -1.f, 1.f); r.filter = std::clamp(r.filter, 0, GranolaFilterModes - 1);
  for (float *v : {&r.value[GLevel], &r.width, &r.cutoff, &r.resonance, &r.delay, &r.reverb}) *v = std::clamp(*v, 0.f, 1.f);
  return true;
}
// The rack: family, layout, recipe and space; how many units, each its kind, sub, sub2, seed and values; the macros.
void writeHol(std::ostream &o, const HolosPatch &p) {
  o << ' ' << p.family << ' ' << p.layout << ' ' << p.recipe << ' ' << p.space << ' ' << HolosUnits;
  for (const auto &m : p.unit) { o << ' ' << m.kind << ' ' << m.sub << ' ' << m.sub2 << ' ' << m.seed << ' ' << HolosValues; for (int v : m.v) o << ' ' << v; }
  o << ' ' << HolosMacros;
  for (const auto &r : p.macro) o << ' ' << int(r.unit) << ' ' << int(r.param) << ' ' << r.lo << ' ' << r.hi;
}
bool readHol(std::istream &l, HolosPatch &out) {
  HolosPatch p{};
  int family = 0, layout = 0, recipe = 0, space = 0, units = 0;
  l >> family >> layout >> recipe >> space >> units;
  if (!l || units < 0 || units > 256) return false;
  p.family = int16_t(family); p.layout = int16_t(layout); p.recipe = int16_t(recipe); p.space = int16_t(space);
  for (int u = 0; u < units; ++u) {
    int kind = 0, sub = 0, sub2 = 0, nv = 0;uint32_t seed = 0;
    l >> kind >> sub >> sub2 >> seed >> nv;
    if (!l || nv < 0 || nv > 256) return false;
    HolosModule m;m.kind = int16_t(kind); m.sub = int16_t(sub); m.sub2 = int16_t(sub2); m.seed = seed;
    for (int k = 0; k < nv; ++k) { int x = 0; l >> x; if (k < HolosValues) m.v[size_t(k)] = int16_t(std::clamp(x, -32768, 32767)); }
    if (u < HolosUnits) p.unit[size_t(u)] = m;
  }
  int macros = 0;l >> macros;
  if (!l || macros < 0 || macros > 256) return false;
  for (int i = 0; i < macros; ++i) {
    int unit = -1, param = 0, lo = 0, hi = 0;l >> unit >> param >> lo >> hi;
    if (i < HolosMacros) p.macro[size_t(i)] = HolosRoute{int8_t(std::clamp(unit, -1, 127)), int8_t(std::clamp(param, 0, 127)), int16_t(std::clamp(lo, 0, HolosPMax)), int16_t(std::clamp(hi, 0, HolosPMax))};
  }
  if (!l) return false;
  holosCheck(p);
  out = p;
  return true;
}
// BDSM's voice (from build 132): recipe, seed, how many controls and each, how many looped steps and each generation.
void writeBd(std::ostream &o, const BdsmPatch &p) {
  o << ' ' << p.recipe << ' ' << p.seed << ' ' << BdsmParams;
  for (int v : p.v) o << ' ' << v;
  o << ' ' << BdsmLoopMax;
  for (int g : p.gen) o << ' ' << g;
}
bool readBd(std::istream &l, BdsmPatch &out) {
  BdsmPatch p{};int recipe = 0, count = 0;
  l >> recipe >> p.seed >> count;
  if (!l || count < 0 || count > 256) return false;
  for (int k = 0; k < count; ++k) { int x = 0; l >> x; if (k < BdsmParams) p.v[size_t(k)] = int16_t(std::clamp(x, -32768, 32767)); }
  l >> count;
  if (!l || count < 0 || count > 256) return false;
  for (int k = 0; k < count; ++k) { int x = 0; l >> x; if (k < BdsmLoopMax) p.gen[size_t(k)] = uint8_t(x); }
  if (!l) return false;
  p.recipe = int16_t(recipe);
  bdsmCheck(p);
  out = p;
  return true;
}
// GLEETCH's part (from build 135): recipe, seed, how many controls, each, then each one's RANDOM range.
void writeGl(std::ostream &o, const GleetchPatch &p) {
  o << ' ' << p.recipe << ' ' << p.seed << ' ' << GleetchParams;
  for (int v : p.v) o << ' ' << v;
  for (int v : p.range) o << ' ' << v;
}
bool readGl(std::istream &l, GleetchPatch &out) {
  GleetchPatch p{};int recipe = 0, count = 0;
  l >> recipe >> p.seed >> count;
  if (!l || count < 0 || count > 256) return false;
  for (int k = 0; k < count; ++k) { int x = 0; l >> x; if (k < GleetchParams) p.v[size_t(k)] = int16_t(std::clamp(x, -32768, 32767)); }
  for (int k = 0; k < count; ++k) { int x = 0; l >> x; if (k < GleetchParams) p.range[size_t(k)] = int16_t(std::clamp(x, -32768, 32767)); }
  if (!l) return false;
  p.recipe = int16_t(recipe);
  gleetchCheck(p);
  out = p;
  return true;
}
// NEURAL's row (from build 137): recipe, seed, reset, shift; then per neuron its role, its connections (a mask), how
// many voice controls and each, how many neuron controls and each.
void writeNe(std::ostream &o, const NeuralPatch &p) {
  o << ' ' << p.recipe << ' ' << p.seed << ' ' << p.reset << ' ' << p.shift << ' ' << NeuralNeurons;
  for (int i = 0; i < NeuralNeurons; ++i) {
    o << ' ' << int(p.role[size_t(i)]) << ' ' << int(p.to[size_t(i)]) << ' ' << NeuralVoiceParams;
    for (int v : p.v[size_t(i)]) o << ' ' << v;
    o << ' ' << NeuralNeuronParams;
    for (int v : p.n[size_t(i)]) o << ' ' << v;
  }
}
bool readNe(std::istream &l, NeuralPatch &out) {
  NeuralPatch p{};int recipe = 0, reset = 0, shift = 0, neurons = 0;
  l >> recipe >> p.seed >> reset >> shift >> neurons;
  if (!l || neurons < 0 || neurons > 64) return false;
  for (int i = 0; i < neurons; ++i) {
    int role = 0, to = 0, count = 0;
    l >> role >> to >> count;
    if (!l || count < 0 || count > 256) return false;
    for (int k = 0; k < count; ++k) { int x = 0; l >> x; if (i < NeuralNeurons && k < NeuralVoiceParams) p.v[size_t(i)][size_t(k)] = int16_t(std::clamp(x, -32768, 32767)); }
    l >> count;
    if (!l || count < 0 || count > 256) return false;
    for (int k = 0; k < count; ++k) { int x = 0; l >> x; if (i < NeuralNeurons && k < NeuralNeuronParams) p.n[size_t(i)][size_t(k)] = int16_t(std::clamp(x, -32768, 32767)); }
    if (i < NeuralNeurons) { p.role[size_t(i)] = int8_t(std::clamp(role, 0, 127)); p.to[size_t(i)] = uint8_t(to & 0x7f); }
  }
  if (!l) return false;
  p.recipe = int16_t(recipe); p.reset = int16_t(reset); p.shift = int16_t(shift);
  neuralCheck(p);
  out = p;
  return true;
}
// BYTEME's row (from build 142): recipe, seed, code, the locked pads (a mask) and their codes; how many controls and
// each; how many STATES, how many values in each and each; how many steps and each (STATE, LOCK, GLIDE); how many CHAIN
// rows, how many weights in each and each.
void writeBt(std::ostream &o, const BytePatch &p) {
  o << ' ' << p.recipe << ' ' << p.seed << ' ' << p.code << ' ' << p.locked << ' ' << BytePads;
  for (auto c : p.lockCode) o << ' ' << c;
  o << ' ' << ByteParams;
  for (int v : p.v) o << ' ' << v;
  o << ' ' << ByteStates << ' ' << ByteStateParams;
  for (const auto &st : p.st) for (int v : st) o << ' ' << v;
  o << ' ' << ByteLoopMax;
  for (const auto &st : p.step) o << ' ' << int(st.state) << ' ' << int(st.lock) << ' ' << int(st.glide);
  o << ' ' << ByteStates << ' ' << ByteStates;
  for (const auto &row : p.chain) for (int v : row) o << ' ' << v;
}
bool readBt(std::istream &l, BytePatch &out) {
  BytePatch p{};int recipe = 0, locked = 0, n = 0, m = 0;
  l >> recipe >> p.seed >> p.code >> locked >> n;
  if (!l || n < 0 || n > 256) return false;
  for (int i = 0; i < n; ++i) { uint32_t c = 0; l >> c; if (i < BytePads) p.lockCode[size_t(i)] = c; }
  l >> n;
  if (!l || n < 0 || n > 256) return false;
  for (int i = 0; i < n; ++i) { int x = 0; l >> x; if (i < ByteParams) p.v[size_t(i)] = int16_t(std::clamp(x, -32768, 32767)); }
  l >> n >> m;
  if (!l || n < 0 || n > 64 || m < 0 || m > 256) return false;
  for (int i = 0; i < n; ++i) for (int k = 0; k < m; ++k) { int x = 0; l >> x; if (i < ByteStates && k < ByteStateParams) p.st[size_t(i)][size_t(k)] = int16_t(std::clamp(x, -32768, 32767)); }
  l >> n;
  if (!l || n < 0 || n > 256) return false;
  for (int i = 0; i < n; ++i) {
    int st = 0, lock = 0, glide = 0; l >> st >> lock >> glide;
    if (i < ByteLoopMax) p.step[size_t(i)] = ByteStep{int8_t(std::clamp(st, 0, ByteStates - 1)), lock == 1, glide == 1};
  }
  l >> n >> m;
  if (!l || n < 0 || n > 64 || m < 0 || m > 64) return false;
  for (int i = 0; i < n; ++i) for (int k = 0; k < m; ++k) { int x = 0; l >> x; if (i < ByteStates && k < ByteStates) p.chain[size_t(i)][size_t(k)] = uint8_t(std::clamp(x, 0, 255)); }
  if (!l) return false;
  p.recipe = int16_t(recipe); p.locked = uint16_t(locked & 0xfff);
  byteCheck(p);
  out = p;
  return true;
}
// MEKANOS's row (from build 197): recipe, seed; how many controls and each; how many steps and each step's eleven
// values (RANK, MODEL, NOTE, ROLL, NUDGE, ACCENT, EXITS, DECAY, PITCH, TIMBRE, COLOR).
void writeMk(std::ostream &o, const MekanosPatch &p) {
  o << ' ' << p.recipe << ' ' << p.seed << ' ' << MekanosParams;
  for (int v : p.v) o << ' ' << v;
  o << ' ' << MekanosLoopMax;
  for (const auto &st : p.step)
    o << ' ' << int(st.rank) << ' ' << int(st.model) << ' ' << int(st.note) << ' ' << int(st.roll) << ' ' << int(st.nudge) << ' ' << int(st.accent)
      << ' ' << st.exits << ' ' << st.decay << ' ' << st.pitch << ' ' << st.timbre << ' ' << st.color;
  // (build 198) the KIT, each step's sound, BENT
  o << " kit " << int(p.sounds) << ' ' << MekanosSoundParams;
  for (const auto &snd : p.kit) for (int v : snd) o << ' ' << v;
  o << " sounds";
  for (const auto &st : p.step) o << ' ' << int(st.sound);
  const auto &b = p.bent;
  auto f = [&](float x) { char t[32]; std::snprintf(t, sizeof t, " %.9g", double(x)); o << t; };
  auto lfo = [&](const BentLfo &l) { f(l.depthPercent); f(l.frequencyHz); f(l.stereoDegrees); o << ' ' << l.numerator << ' ' << l.denominator << ' ' << l.waveform << ' ' << int(l.sync); };
  o << " bent " << int(p.bentPreset);
  f(b.bendHz); f(b.bendResonancePercent); f(b.gateDb); f(b.levelPercent); o << ' ' << int(b.bendB);
  f(b.filterHz); f(b.filterResonancePercent); o << ' ' << int(b.filter) << ' ' << b.stages; f(b.mixPercent);
  lfo(b.bendLfo); lfo(b.filterLfo);
}
bool readMk(std::istream &l, MekanosPatch &out) {
  MekanosPatch p{};int recipe = 0, n = 0;
  l >> recipe >> p.seed >> n;
  if (!l || n < 0 || n > 256) return false;
  for (int i = 0; i < n; ++i) { int x = 0; l >> x; if (i < MekanosParams) p.v[size_t(i)] = int16_t(std::clamp(x, -32768, 32767)); }
  l >> n;
  if (!l || n < 0 || n > 256) return false;
  for (int i = 0; i < n; ++i) {
    int rank = 0, model = -1, note = 0, roll = 0, nudge = 0, accent = 0, decay = -1, pitch = -1, timbre = -1, color = -1;uint32_t exits = 0;
    l >> rank >> model >> note >> roll >> nudge >> accent >> exits >> decay >> pitch >> timbre >> color;
    if (i >= MekanosLoopMax) continue;
    auto &st = p.step[size_t(i)];
    st.rank = int8_t(std::clamp(rank, 0, MekanosLoopMax - 1)); st.model = int8_t(std::clamp(model, -1, MekanosModels - 1));
    st.note = int8_t(std::clamp(note, -36, 36)); st.roll = int8_t(std::clamp(roll, 0, 12)); st.nudge = int8_t(std::clamp(nudge, -100, 100));
    st.accent = accent == 1; st.exits = exits;
    st.decay = int16_t(std::clamp(decay, -1, MekanosKnob)); st.pitch = int16_t(std::clamp(pitch, -1, MekanosKnob));
    st.timbre = int16_t(std::clamp(timbre, -1, MekanosKnob)); st.color = int16_t(std::clamp(color, -1, MekanosKnob));
  }
  if (!l) return false;
  // the KIT (before build 198: one sound, the row's knobs), each step's sound, BENT
  p.sounds = 1;
  for (auto &snd : p.kit) for (int k = 0; k < MekanosParams; ++k) if (mekanosSoundSlot(k) >= 0) snd[size_t(mekanosSoundSlot(k))] = p.v[size_t(k)];
  std::string word;
  if (l >> word && word == "kit") {
    int sounds = 1, per = 0;l >> sounds >> per;
    if (!l || per < 0 || per > 64) return false;
    for (int k = 0; k < MekanosSounds; ++k) for (int i = 0; i < per; ++i) { int x = 0; l >> x; if (i < MekanosSoundParams) p.kit[size_t(k)][size_t(i)] = int16_t(std::clamp(x, -32768, 32767)); }
    p.sounds = int8_t(std::clamp(sounds, 1, MekanosSounds));
    if (l >> word && word == "sounds") for (auto &st : p.step) { int x = 0; l >> x; st.sound = int8_t(std::clamp(x, 0, MekanosSounds - 1)); }
    if (l >> word && word == "bent") {
      int preset = 0, bendB = 0, filter = 1;auto &b = p.bent;
      auto lfo = [&](BentLfo &x) { int sync = 1; l >> x.depthPercent >> x.frequencyHz >> x.stereoDegrees >> x.numerator >> x.denominator >> x.waveform >> sync; x.sync = sync != 0; };
      l >> preset >> b.bendHz >> b.bendResonancePercent >> b.gateDb >> b.levelPercent >> bendB >> b.filterHz >> b.filterResonancePercent >> filter >> b.stages >> b.mixPercent;
      lfo(b.bendLfo); lfo(b.filterLfo);
      if (!l) return false;
      b.bendB = bendB != 0; b.filter = BentFilter(std::clamp(filter, 0, 5));
      p.bentPreset = int8_t(preset);
    }
  }
  p.recipe = int16_t(recipe);
  mekanosCheck(p);
  out = p;
  return true;
}
// MORPHINE's row (from build 285): recipe, seed; how many values and each; how many steps, each its RANK, NOTE, accent.
void writeMo(std::ostream &o, const MorphinePatch &p) {
  o << ' ' << p.recipe << ' ' << p.seed << ' ' << MorphineParams;
  for (int v : p.v) o << ' ' << v;
  o << ' ' << MorphineLoopMax;
  for (const auto &st : p.step) o << ' ' << int(st.rank) << ' ' << int(st.note) << ' ' << int(st.accent);
}
bool readMo(std::istream &l, MorphinePatch &out) {
  MorphinePatch p; int recipe = 0, n = 0;
  l >> recipe >> p.seed >> n;
  if (!l || n < 0 || n > 256) return false;
  for (int i = 0; i < n; ++i) { int x = 0; l >> x; if (i < MorphineParams) p.v[size_t(i)] = int16_t(std::clamp(x, -32768, 32767)); }
  l >> n;
  if (!l || n < 0 || n > 256) return false;
  for (int i = 0; i < n; ++i) {
    int rank = 0, note = 0, accent = 0; l >> rank >> note >> accent;
    if (i < MorphineLoopMax) p.step[size_t(i)] = {int8_t(std::clamp(rank, 0, MorphineLoopMax - 1)), int8_t(std::clamp(note, -36, 36)), accent == 1};
  }
  if (!l) return false;
  p.recipe = int16_t(std::clamp(recipe, 0, 32767));
  morphineCheck(p);
  out = p;
  return true;
}
} // namespace

std::string drumaticSessionPath(const std::string &root, int slot) { char b[32]; std::snprintf(b, sizeof b, "/slot-%02d.drumatic", slot + 1); return root + b; }
std::string drumaticNetworkPath(const std::string &root, int slot) { char b[32]; std::snprintf(b, sizeof b, "/slot-%02d.lifeblood", slot + 1); return root + b; }

bool saveDrumatic(const DrumaticState &g, const LifebloodSession &network, const std::string &root, int slot, std::string &error) {
  std::error_code ec;
  std::filesystem::create_directories(root, ec);
  if (!saveLifeblood(network, drumaticNetworkPath(root, slot), error)) return false;
  const auto path = drumaticSessionPath(root, slot), next = path + ".next";
  {
    std::ofstream o(next, std::ios::trunc);
    o.precision(7);
    o << Magic << '\n';
    o << "clock " << g.tempo << ' ' << g.swing << ' ' << g.root << ' ' << g.scale << ' ' << int(g.lifeblood) << '\n';
    o << "fx";writeFx(o, g.fx);o << '\n';
    o << "rows " << g.rows << '\n';   // (from build 139: the rows shown)
    o << speakerSettingsLine(g.speakers) << '\n';   // SPEAKERS (build 189; older builds pass the line over)
    o << "outs";for (const auto &r : g.row) o << ' ' << int(r.out);o << '\n';   // each row's OUT (build 189)
    for (int k = 0; k < DrumaticRows; ++k) {
      const auto &r = g.row[size_t(k)];
      o << "row " << k;writeMix(o, r);o << '\n';
      o << "rowengine " << k << ' ' << r.engine << '\n';   // (from build 137: each row its own; before, "engine" for all)
      if (r.ne.seed) { o << "neural " << k;writeNe(o, r.ne);o << '\n'; }
      o << "rack " << k;writeHol(o, r.hol);o << '\n';
      o << "bdsm " << k;writeBd(o, r.bd);o << '\n';
      if (r.gl.seed) { o << "gleetch " << k;writeGl(o, r.gl);o << '\n'; }
      if (r.bt.seed) { o << "byteme " << k;writeBt(o, r.bt);o << '\n'; }
      if (r.mk.seed) { o << "mekanos " << k;writeMk(o, r.mk);o << '\n'; }
      if (r.mo.seed) { o << "morphine " << k;writeMo(o, r.mo);o << '\n'; }
      if (r.th.seed) { o << "thrifty " << k;thriftyWrite(o, r.th);o << '\n'; }
    }
    for (int s = 0; s < DrumaticSnapshots; ++s) {
      if (!g.stored[size_t(s)]) continue;
      const auto &n = g.snapshots[size_t(s)];
      o << "snapclock " << s << ' ' << n.tempo << ' ' << n.swing << ' ' << n.root << ' ' << n.scale << ' ' << int(n.lifeblood) << '\n';
      o << "snapfx " << s;writeFx(o, n.fx);o << '\n';
      for (int k = 0; k < DrumaticRows; ++k) {
        o << "snaprow " << s << ' ' << k;writeMix(o, n.row[size_t(k)]);o << '\n';
        o << "snaprack " << s << ' ' << k;writeHol(o, n.row[size_t(k)].hol);o << '\n';
        o << "snapbdsm " << s << ' ' << k;writeBd(o, n.row[size_t(k)].bd);o << '\n';
        if (n.row[size_t(k)].gl.seed) { o << "snapgleetch " << s << ' ' << k;writeGl(o, n.row[size_t(k)].gl);o << '\n'; }
        if (n.row[size_t(k)].ne.seed) { o << "snapneural " << s << ' ' << k;writeNe(o, n.row[size_t(k)].ne);o << '\n'; }
        if (n.row[size_t(k)].bt.seed) { o << "snapbyteme " << s << ' ' << k;writeBt(o, n.row[size_t(k)].bt);o << '\n'; }
        if (n.row[size_t(k)].mk.seed) { o << "snapmekanos " << s << ' ' << k;writeMk(o, n.row[size_t(k)].mk);o << '\n'; }
        if (n.row[size_t(k)].mo.seed) { o << "snapmorphine " << s << ' ' << k;writeMo(o, n.row[size_t(k)].mo);o << '\n'; }
        if (n.row[size_t(k)].th.seed) { o << "snapthrifty " << s << ' ' << k;thriftyWrite(o, n.row[size_t(k)].th);o << '\n'; }
        o << "snaprowengine " << s << ' ' << k << ' ' << n.row[size_t(k)].engine << '\n';
      }
      o << "snaprows " << s << ' ' << n.rows << ' ' << int(n.bypass) << '\n';   // (build 139)
      o << "snapouts " << s;for (const auto &r : n.row) o << ' ' << int(r.out);o << '\n';   // (build 189)
      for (int k = 0; k < DrumaticRows; ++k) {   // each HOLOS rack's SEQ memory (build 139)
        const auto &r = n.row[size_t(k)];
        if (!r.seqHeld) continue;
        o << "snapseq " << s << ' ' << k << ' ' << r.seqMemory.walk << ' ' << r.seqMemory.degree;
        for (auto v : r.seqMemory.reg) o << ' ' << int(v);
        o << '\n';
      }
      o << "snapplay " << s;for (int k = 0; k < DrumaticRows; ++k) o << ' ' << int(n.row[size_t(k)].playing);o << '\n';   // (build 131)
      if (n.network) o << "snapnet " << s << ' ' << lifebloodStateText(*n.network) << '\n';
    }
    o << "end\n";
    o.flush();
    if (!o) { error = "CANNOT WRITE THE SESSION"; return false; }
  }
  std::filesystem::rename(next, path, ec);
  if (ec) { error = "CANNOT WRITE THE SESSION"; return false; }
  return true;
}

bool loadDrumatic(DrumaticState &g, LifebloodSession &network, const std::string &root, int slot, std::string &error) {
  std::ifstream in(drumaticSessionPath(root, slot));
  if (!in) { error = "EMPTY SESSION SLOT"; return false; }
  std::string line;
  if (!std::getline(in, line) || line != Magic) { error = "DAMAGED SESSION"; return false; }
  DrumaticState r;bool ended = false;
  // the engines: each row's (from build 137), else the whole session's (before it), likewise in each snapshot
  int sessionEngine = DeHolos;std::array<int, DrumaticRows> rowEngine;rowEngine.fill(-1);
  std::array<int, DrumaticSnapshots> snapEngine;snapEngine.fill(DeHolos);
  std::array<std::array<int, DrumaticRows>, DrumaticSnapshots> snapRowEngine;for (auto &a : snapRowEngine) a.fill(-1);
  std::array<bool, DrumaticRows> rowBefore{};std::array<std::array<bool, DrumaticRows>, DrumaticSnapshots> snapBefore{};   // (a FEEL from before its curves)
  auto engineOf = [](std::istream &l) { int e = 0; l >> e; return std::clamp(e, 0, DrumaticEngines - 1); };
  auto damaged = [&] { error = "DAMAGED SESSION"; return false; };
  while (std::getline(in, line)) {
    std::istringstream l(line);std::string word;l >> word;
    if (word == "end") { ended = true; break; }
    if (word == "clock") { int on = 0; l >> r.tempo >> r.swing >> r.root >> r.scale >> on; r.lifeblood = on == 1; }
    else if (word == "engine") sessionEngine = engineOf(l);
    else if (word == "rows") { int n = 0; l >> n; r.rows = std::clamp(n, 1, DrumaticRows); }
    else if (word == "speakers") { std::string rest; std::getline(l, rest); speakerSettingsParse(rest, r.speakers); }
    else if (word == "outs") { for (auto &row : r.row) { int v = 0; if (l >> v) row.out = uint8_t(std::clamp(v, 0, TrackOutValues - 1)); } }
    else if (word == "rowengine") { int k = -1; l >> k; if (k < 0 || k >= DrumaticRows) return damaged(); rowEngine[size_t(k)] = engineOf(l); }
    else if (word == "byteme") { int k = -1; l >> k; if (k < 0 || k >= DrumaticRows || !readBt(l, r.row[size_t(k)].bt)) return damaged(); }
    else if (word == "mekanos") { int k = -1; l >> k; if (k < 0 || k >= DrumaticRows || !readMk(l, r.row[size_t(k)].mk)) return damaged(); }
    else if (word == "morphine") { int k = -1; l >> k; if (k < 0 || k >= DrumaticRows || !readMo(l, r.row[size_t(k)].mo)) return damaged(); }
    else if (word == "thrifty") { int k = -1; l >> k; if (k < 0 || k >= DrumaticRows || !thriftyRead(l, r.row[size_t(k)].th)) return damaged(); }
    else if (word == "neural") { int k = -1; l >> k; if (k < 0 || k >= DrumaticRows || !readNe(l, r.row[size_t(k)].ne)) return damaged(); }
    else if (word == "gleetch") { int k = -1; l >> k; if (k < 0 || k >= DrumaticRows || !readGl(l, r.row[size_t(k)].gl)) return damaged(); }
    else if (word == "bdsm") { int k = -1; l >> k; if (k < 0 || k >= DrumaticRows || !readBd(l, r.row[size_t(k)].bd)) return damaged(); }
    else if (word == "fx") { if (!readFx(l, r.fx)) return damaged(); }
    else if (word == "row" || word == "rack") {
      int k = -1; l >> k;
      if (k < 0 || k >= DrumaticRows) return damaged();
      auto &row = r.row[size_t(k)];
      if (word == "row" ? !readMix(l, row, rowBefore[size_t(k)]) : !readHol(l, row.hol)) return damaged();
    }
    else if (word.rfind("snap", 0) == 0) {
      int s = -1; l >> s;
      if (s < 0 || s >= DrumaticSnapshots) return damaged();
      const bool fresh = !r.snapshots.has(size_t(s));
      auto &n = r.snapshots[size_t(s)];
      if (fresh) n.play = false;   // (a snapplay line, from build 131, gives it)
      r.stored[size_t(s)] = true;
      if (word == "snapclock") { int on = 0; l >> n.tempo >> n.swing >> n.root >> n.scale >> on; n.lifeblood = on == 1; }
      else if (word == "snapengine") snapEngine[size_t(s)] = engineOf(l);
      else if (word == "snaprowengine") { int k = -1; l >> k; if (k < 0 || k >= DrumaticRows) return damaged(); snapRowEngine[size_t(s)][size_t(k)] = engineOf(l); }
      else if (word == "snapbyteme") { int k = -1; l >> k; if (k < 0 || k >= DrumaticRows || !readBt(l, n.row[size_t(k)].bt)) return damaged(); }
      else if (word == "snapmekanos") { int k = -1; l >> k; if (k < 0 || k >= DrumaticRows || !readMk(l, n.row[size_t(k)].mk)) return damaged(); }
      else if (word == "snapmorphine") { int k = -1; l >> k; if (k < 0 || k >= DrumaticRows || !readMo(l, n.row[size_t(k)].mo)) return damaged(); }
      else if (word == "snapthrifty") { int k = -1; l >> k; if (k < 0 || k >= DrumaticRows || !thriftyRead(l, n.row[size_t(k)].th)) return damaged(); }
      else if (word == "snapneural") { int k = -1; l >> k; if (k < 0 || k >= DrumaticRows || !readNe(l, n.row[size_t(k)].ne)) return damaged(); }
      else if (word == "snapgleetch") { int k = -1; l >> k; if (k < 0 || k >= DrumaticRows || !readGl(l, n.row[size_t(k)].gl)) return damaged(); }
      else if (word == "snapbdsm") { int k = -1; l >> k; if (k < 0 || k >= DrumaticRows || !readBd(l, n.row[size_t(k)].bd)) return damaged(); }
      else if (word == "snapplay") { for (auto &row : n.row) { int on = 0; if (!(l >> on)) return damaged(); row.playing = on == 1; } n.play = true; }
      else if (word == "snapfx") { if (!readFx(l, n.fx)) return damaged(); }
      else if (word == "snapouts") { for (auto &row : n.row) { int v = 0; if (l >> v) row.out = uint8_t(std::clamp(v, 0, TrackOutValues - 1)); } }
      else if (word == "snaprows") { int rows = DrumaticRows, bypass = 0; l >> rows >> bypass; n.rows = std::clamp(rows, 1, DrumaticRows); n.bypass = bypass == 1; }
      else if (word == "snapseq") {
        int k = -1, walk = 0, degree = 0; l >> k >> walk >> degree;
        if (k < 0 || k >= DrumaticRows) return damaged();
        auto &row = n.row[size_t(k)];
        for (auto &v : row.seqMemory.reg) { int x = 0; l >> x; v = int8_t(std::clamp(x, -128, 127)); }
        if (!l) return damaged();
        row.seqMemory.walk = int16_t(walk); row.seqMemory.degree = int16_t(degree); row.seqHeld = true;
      }
      else if (word == "snaprow" || word == "snaprack") {
        int k = -1; l >> k;
        if (k < 0 || k >= DrumaticRows) return damaged();
        auto &row = n.row[size_t(k)];
        if (word == "snaprow" ? !readMix(l, row, snapBefore[size_t(s)][size_t(k)]) : !readHol(l, row.hol)) return damaged();
      }
      else if (word == "snapnet") { std::string text; l >> text; LifebloodState st; if (!lifebloodStateFromText(text, st)) return damaged(); n.network = std::make_shared<const LifebloodState>(std::move(st)); }
    }
  }
  if (!ended) return damaged();
  for (int k = 0; k < DrumaticRows; ++k) r.row[size_t(k)].engine = rowEngine[size_t(k)] >= 0 ? rowEngine[size_t(k)] : sessionEngine;
  for (int s = 0; s < DrumaticSnapshots; ++s) if (r.snapshots.has(size_t(s)))
    for (int k = 0; k < DrumaticRows; ++k) r.snapshots[size_t(s)].row[size_t(k)].engine = snapRowEngine[size_t(s)][size_t(k)] >= 0 ? snapRowEngine[size_t(s)][size_t(k)] : snapEngine[size_t(s)];
  for (int k = 0; k < DrumaticRows; ++k) if (rowBefore[size_t(k)]) feelFromBefore(r.row[size_t(k)]);
  for (int s = 0; s < DrumaticSnapshots; ++s) if (r.snapshots.has(size_t(s)))
    for (int k = 0; k < DrumaticRows; ++k) if (snapBefore[size_t(s)][size_t(k)]) feelFromBefore(r.snapshots[size_t(s)].row[size_t(k)]);
  auto tidy = [](int &tempo, int &swing, int &root, int &scale) {
    tempo = std::clamp(tempo, DrumaticTempoMin, DrumaticTempoMax); swing = std::clamp(swing, 0, 100);
    root = ((root % 12) + 12) % 12; scale = std::clamp(scale, 0, Scales - 1);
  };
  tidy(r.tempo, r.swing, r.root, r.scale);
  for (int s = 0; s < DrumaticSnapshots; ++s) if (r.snapshots.has(size_t(s))) { auto &n = r.snapshots[size_t(s)]; tidy(n.tempo, n.swing, n.root, n.scale); for (int k = 0; k < DrumaticRows; ++k) { holosFixRows(n.row[size_t(k)].hol, k); n.row[size_t(k)].name = holosNameOf(n.row[size_t(k)].hol); } }
  LifebloodSession net;
  if (std::filesystem::exists(drumaticNetworkPath(root, slot)) && !loadLifeblood(net, drumaticNetworkPath(root, slot), error)) return false;
  // What the session holds replaces the work; loading never starts or stops a row.
  for (int k = 0; k < DrumaticRows; ++k) {
    auto &d = g.row[size_t(k)];const auto &s = r.row[size_t(k)];
    const bool playing = d.playing;const uint32_t trim = d.trim, trigger = d.bdTrigger;const uint64_t build = d.build;
    d = s;
    holosFixRows(d.hol, k);
    d.name = holosNameOf(d.hol);
    d.playing = playing; d.trim = trim + 1; d.build = build + 1; d.bdTrigger = trigger;
  }
  g.tempo = r.tempo; g.swing = r.swing; g.root = r.root; g.scale = r.scale; g.fx = r.fx; g.lifeblood = r.lifeblood; g.speakers = r.speakers;
  g.rows = r.rows; g.plus = false; g.selected = std::min(g.selected, g.rows - 1);
  for (int k = g.rows; k < DrumaticRows; ++k) g.row[size_t(k)].playing = false;
  g.snapshots = r.snapshots; g.stored = r.stored; g.activeSnapshot = -1;
  g.kit = true;
  network = net;
  ++g.revision;
  return true;
}

std::array<uint8_t, DrumaticSessionSlots> scanDrumatic(const std::string &root) {
  std::array<uint8_t, DrumaticSessionSlots> state{};
  for (int k = 0; k < DrumaticSessionSlots; ++k) {
    std::ifstream in(drumaticSessionPath(root, k));
    if (!in) continue;
    std::string line;
    state[size_t(k)] = std::getline(in, line) && line == Magic ? 1 : 2;
  }
  return state;
}
} // namespace amalthea
