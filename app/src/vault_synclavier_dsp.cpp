// SPDX-License-Identifier: GPL-3.0-or-later AND MIT
// The Synclavier II's sound, in two layers as on the instrument (docs/VAULT.md).
//
// THE VOICE CARD, by its registers: a carrier reading one of its wave memories (256 points of 8 bits), a modulator reading a sine
// ROM of the same size, whose sample times the harmonic envelope pushes the carrier's address, in whole points. Both step by
// point: a cycle is always 256 steps, so each note has a sample rate of its own. Two interpolators count up or down one step
// at a time, 8 bits each: volume envelope and harmonic envelope.
//
// THE CONTROL PROGRAM, which feeds it, translated from New England Digital's own source (Release M and after): rates of the
// interpolators (COMPUTE.INTERP.NUMBERS), exponential decays (382-EXP), harmonic and decay adjust (138-PRE1), vibrato (381-VIB),
// panning and tremolo (351-DPAN, COMPUTE.STEREO), portamento (380-GLID), timbre frame splicing (352-SPLC), waves (198-SYN2),
// pitches (S-STAB0). That source is Copyright (c) 2017 Synclavier Digital, under the MIT licence (third_party/synclavier/LICENSE).
//
// Ours: MIDI, pedals, what touch does, who gives up a voice, and how the staircase is brought to 44.1 kHz.
#include "vault_synclavier.hpp"
#include "vault_dsp.hpp"
#include <array>
#include <cstring>
namespace amalthea {
int synWhole(float v, int notches) { return int(std::lround(std::clamp(v, 0.f, 1.f) * float(notches))); }

// ---- its tables
namespace {
constexpr double Pi = 3.14159265358979323846;
#include "vault_synclavier_tables.inc"
constexpr int Points = 2048; constexpr int PointShift = 21;   // of a wave as it is played: 32 bits of phase, eleven of them say where
struct Tables {
  std::array<int, 256> sine{}; std::array<float, 64> left{}, right{};   // sine: 0 .. 2047 about 1024
  std::array<float, Points + 1> smooth{};   // the voice card's, in full precision
  std::array<float, 20> sharp{}; std::array<float, 6> soft{};   // half-band filters, their odd taps
  Tables() {
    for (int i = 0; i < 256; ++i) { sine[size_t(i)] = Sine[i]; }
    for (int i = 0; i <= Points; ++i) smooth[size_t(i)] = float(std::sin(2 * Pi * (i % Points) / Points));
    for (int i = 0; i < 64; ++i) { left[size_t(i)] = float(std::cos(Pi / 2 * i * 4 / 256)); right[size_t(i)] = float(std::sin(Pi / 2 * i * 4 / 256)); }
    auto bessel = [](double x) { double s = 1, t = 1; for (int k = 1; k < 30; ++k) { t *= x / 2 / k; s += t * t; } return s; };
    auto half = [&](auto &h, double beta) { const int n = int(h.size()); const double reach = 2 * n; double sum = 0; for (int k = 0; k < n; ++k) { const double at = 2 * k + 1, u = at / reach; h[size_t(k)] = float(std::sin(Pi * at / 2) / (Pi * at) * bessel(beta * std::sqrt(1 - u * u)) / bessel(beta)); sum += 2 * h[size_t(k)]; } for (auto &x : h) x = float(x * .5 / sum); };
    half(sharp, 7.0); half(soft, 7.2);
  }
};
const Tables &T() { static const Tables t; return t; }
double hertz(int log, int key) {   // COMPUTE.OSYN.FREQ: which table a key uses, the octave divider, the ratio
  uint16_t pair; int l = log;
  if (l < -4096) return 162.760416667 * 5 / 199;
  if (key < 72) pair = Ratios[l & 1023]; else if (key < 84) { l -= 1024; pair = Ratios[1024 + ((l & 1023) >> 1)]; } else { l -= 2048; pair = Ratios[1536 + ((l & 1023) >> 1)]; }
  int inc = pair >> 8, div = pair & 255; if (!div) div = 256; if (!inc) inc = 256; int onu = (l >> 10) - 1;
  if (onu < 0) { int i = -onu; onu = 0; while (i && !(inc & 1)) { --i; inc >>= 1; } while (i && div < 128) { --i; div <<= 1; } if (i) { const int keep = inc & ~((1 << i) - 1); if (keep) { div = std::max(1, div * keep / inc); inc >>= i; } else { inc = 1; div = 255; } } }   // (lower than the divider goes: out of the ratio)
  return 32000000. / 6 / 32768 * double(1 << std::min(onu, 7)) * inc / div;
}
}
double synHertz(int log, int key) { return hertz(log, key); }
SynNumbers synInterp(double msec, int range, int full) {
  int64_t t = int64_t(msec + .5) * full; t = t >= int64_t(range) * 65536 ? 40000 : t / range; int divider = int(t - (t >> 2)), adder = 256; if (!divider) divider = 1;
  while (divider > 257) { divider >>= 1; adder >>= 1; } if (divider == 257) divider = 256; if (t > 32767) t = 30000; t = std::max<int64_t>(t, 150);
  return {256 - divider, adder ? adder - 1 : 0, uint32_t((65536 - 819200 / t) & 0xffff)};
}
void synWave(const int *coefficient, const int *phase, uint8_t *out, bool first) {
  const auto &t = T(); std::array<int, 256> sum{}; int offset = 0;
  for (int h = 0; h < SynHarmonics; ++h) { const int c = std::clamp(coefficient[h], 0, 1000); if (!c) continue; int j = first && !h ? 0 : (phase[h] & 63) << 2; offset += c * 1024 / 2000; for (int i = 0; i < 256; ++i) { sum[size_t(i)] += c * t.sine[size_t(j)] / 2000; j = (j + h + 1) & 255; } }
  int least = sum[0], most = sum[0]; for (int x : sum) { least = std::min(least, x); most = std::max(most, x); } const int peak = std::max(most - offset, offset - least); most = std::max(most, offset + peak); least = std::min(least, offset - peak); most -= least;
  if (most <= 0) { std::fill(out, out + 256, uint8_t(128)); return; } const int round = most / 512; for (int i = 0; i < 256; ++i) out[i] = uint8_t(std::clamp((sum[size_t(i)] - least + round) * 255 / most, 0, 255));
}

namespace {
constexpr int Over = 8, Glide = int(.01 * VaultRate / VaultBlock + .5), Slots = 44, KeySlots = 40;   // (more slots than voices: those that are fading out)
struct Interp {   // an 8-bit up/down counter; the fraction is where its rate generator stands
  int32_t at = 0, limit = 0, step = 0; static constexpr int F = 22;
  void rate(int div, int add) { step = int32_t(333333.333 * (add + 1) / (256. * (256 - div)) / VaultRate * double(1 << F)); }
  void to(int l) { limit = std::clamp(l, 0, 255) << F; }
  bool there() const { return at == limit; }
  void run() { if (at < limit) at = std::min(limit, at + step); else if (at > limit) at = std::max(limit, at - step); }
  int value() const { return at >> F; }
  float level() const { return float(at) * (1.f / float(1 << F)); }   // (between its counts too: the instrument's 250 steps crackle under a tail)
};
struct Partial {   // one partial timbre, its controls read once
  int peak = 0, sustain = 0, hpeak = 0, hsustain = 0, shift = 0, volume = 0, track = 0, tuning = 0, chorus = 0, ratio = 0, hadjust = 0, dadjust = 0; bool fm = false, sounds = false, round = false; int frames = 1;
  float vdelay = 0, hdelay = 0, splice = 1000; SynNumbers va, vi, vf, ha, hi, hf;
  int vibWave = 0, vibRate = 0, vibDepth = 0; float vibAttack = 0; int stereo = 0, centre = 128, panRate = 0, panDepth = 0;
};
struct Key { int id = -1; float note = 60, velocity = 1, press = 0, bend = 0; bool down = false, held = false, sost = false; uint32_t age = 0; };
enum Stage : uint8_t { Idle, Waiting, Attack, Splicing, Decay, Release };
struct Voice {
  Stage stage = Idle; int partial = 0, key = 0, midi = 60, units = 1, chorus = 0; uint32_t age = 0; float left = 0, right = 0, bent = 0; bool fresh = true, dropped = false;
  Interp env[2], index; int on = 0, frame = 0, frameOf[2] = {0, 0};   // the two channels a partial with timbre frames has, and which one is up
  double start = 0, indexStart = 0, spliceAt = 0; uint8_t indexStage = 0;   // 0 waits, 1 attack, 2 decay, 3 final
  uint32_t edat = 0, edown = 0, idat = 0, etmc = 0xffff, itmc = 0xffff; uint8_t epass = 0, ipass = 0; int vdiv = 0, hdiv = 0;
  SynNumbers va, vi, vf, ha, hi, hf; int hadj = 0, shift = 0; uint32_t car = 0, mod = 0, carStep = 0, modStep = 0, carTo = 0, modTo = 0; int bend = 0; bool struck = false; int carLog = -99999, modLog = -99999;
  int current = 0, wanted = 0, slope = 0; uint8_t glide = 0;
  int vibPass = 0, vibPhase = 0, vibValue = 0, vibMod = 0, vibLevel = 0, vibClock = 0; bool vibBegun = false; int panPhase = 0;
};
int scaled(int x, int by) { return x * by / 1000; }

struct Synclavier final : VaultEngine {
  std::array<float, SynclavierParams> v{}; std::array<Partial, SynPartials> part; std::array<Voice, Slots> voice; std::array<Key, KeySlots> key;
  // the wave memories: every frame's wave of every partial, made when first asked for
  float memory[SynPartials][SynFrames][Points + 1]{}; float reach[SynPartials][SynFrames]{}; bool ready[SynPartials][SynFrames]{};   // (reach: the highest harmonic that matters)
  float eight[2][8 * VaultBlock + 24]{}, four[2][4 * VaultBlock + 24]{}, two[2][2 * VaultBlock + 80]{}; float express = 1, gain = 0, gainTo = 0, wheeled = 0, sliding = .5f, dcL = 0, dcR = 0, lastL = 0, lastR = 0; bool sus = false, port = true; uint32_t ages = 0, rnd = 0x1f3a77c5u; int quietFor = 1 << 20, last = 0, side = 0, tail = 0;
  double now = 0, passAt = 0; std::array<int, SynPartials> panClock{};
  int most;   // voices
  explicit Synclavier(int voices) : most(std::clamp(voices, 1, SynVoices)) { (void)T(); for (int k = 0; k < SynclavierParams; ++k) v[size_t(k)] = vaultSynclavier().param[k].def; for (int p = 0; p < SynPartials; ++p) read(p); give(); gain = gainTo; }
  uint32_t dice() { rnd ^= rnd << 13; rnd ^= rnd >> 17; rnd ^= rnd << 5; return rnd; }
  int whole(int k, int n) const { return synWhole(v[size_t(k)], n); }
  int place(int k) const { return vaultPlace(vaultSynclavier().param[k], v[size_t(k)]); }
  void give() { gainTo = v[ScVolume] * v[ScVolume] * .5f * express; }

  void read(int p) {   // COMPUTE.ENV.PARAMS, as far as it concerns one partial
    Partial &q = part[size_t(p)]; auto at = [&](int k) { return synPart(p, k); }; auto x = [&](int k) { return v[size_t(synPart(p, k))]; };
    q.peak = whole(at(SpVPeak), 100) * 10; q.sustain = whole(at(SpVSustain), 100) * 10; q.volume = whole(at(SpVolume), 100) * 255 / 100; q.sounds = synSounds(v.data(), p); q.frames = synFrameCount(v.data(), p, &q.round);
    const bool linear = !place(ScDecay); auto shape = [&](SynNumbers n) { if (linear) n.tmc = 0xffff; return n; };
    int j = std::max(160, q.frames > 1 ? q.peak : std::max(q.peak, q.sustain)); q.va = synInterp(double(synAttackMs(x(SpVAttack))) / .5625, j, 1000); q.vi = shape(synInterp(double(synDecayMs(x(SpVInitial))), j, 1000)); q.vf = shape(synInterp(double(synDecayMs(x(SpVFinal))), j, 1000)); q.vdelay = synDelayMs(x(SpVDelay)); q.hdelay = synDelayMs(x(SpHDelay));
    q.hpeak = whole(at(SpHPeak), 200) * 5; q.hsustain = whole(at(SpHSustain), 200) * 5; q.fm = q.hpeak > 0 || q.hsustain > 0; j = std::max(q.hpeak, q.hsustain);
    const int adjust = whole(at(SpHarmonicAdjust), 60) - 30; q.hadjust = adjust ? 10 * (60 + (adjust > 0 ? 2 * adjust : adjust)) : 0; if (adjust) j = std::min(1023, j * (std::abs(adjust) > 18 ? 4 : 2)); q.shift = 0; while (j >= 128) { ++q.shift; j >>= 1; } j = std::max(j, 20);
    q.ha = synInterp(double(synAttackMs(x(SpHAttack))) / .5625, j, 128); q.hi = shape(synInterp(double(synDecayMs(x(SpHInitial))), j, 128)); q.hf = shape(synInterp(double(synDecayMs(x(SpHFinal))), j, 128)); q.dadjust = whole(at(SpDecayAdjust), 100) * 10;
    auto log = [](double r) { return int(std::lround(1024 * std::log2(r))); }; q.track = place(at(SpTrack)); q.tuning = int(std::lround(1024 / 12. * (whole(at(SpTune), 96) - 48) + 1024 / 1200. * (whole(at(SpFine), 100) - 50))); q.ratio = log(double(synRatio(v.data(), p))); q.chorus = log(std::exp2(double(synChorusCents(x(SpChorus))) / 1200)); if (x(SpChorus) > 0) q.chorus = std::max(1, q.chorus);
    q.splice = synSpliceMs(x(SpSplice)); q.vibWave = place(at(SpVibWave)); q.vibRate = int(synVibHz(x(SpVibRate)) * 100); q.vibDepth = int(synVibSemis(x(SpVibDepth)) * 100); q.vibAttack = synDelayMs(x(SpVibAttack));
    q.stereo = place(at(SpStereo)); q.centre = whole(at(SpPan), 100) * 256 / 100; q.panRate = whole(at(SpPanRate), 60); q.panDepth = whole(at(SpPanDepth), 50);
  }
  void set(int k, float x, bool now) override {
    if (k < 0 || k >= SynclavierParams || (v[size_t(k)] == x && !now)) return; v[size_t(k)] = x; if (k == ScVolume) { give(); if (now) gain = gainTo; return; }
    if (k < ScVelVolume) { const int p = k / SpCount, q = k % SpCount; read(p); if (q >= SpHarmonic || q == SpSeries || q == SpFrames) for (int f = 0; f < SynFrames; ++f) ready[p][f] = false; if (q >= SpHarmonic) for (int o = 0; o < SynPartials; ++o) if (o != p) for (int f = 1; f < SynFrames; ++f) ready[o][f] = false; return; }   // (a frame may come from another partial's harmonics)
    if (k == ScDecay) for (int p = 0; p < SynPartials; ++p) read(p); if (k == ScPhases) std::memset(ready, 0, sizeof ready);
  }
  const float *wave(int p, int f) {
    float *m = memory[p][f]; if (ready[p][f]) return m; int c[SynHarmonics], h[SynHarmonics]; synFrame(v.data(), p, f, c, h);
    // COMPUTE.WAVE's sum and its bringing up to full range (synWave), without the rounding to 256 points of 8 bits
    std::fill(m, m + Points, 0.f); const float *sine = T().smooth.data(); for (int k = 0; k < SynHarmonics; ++k) { const float a = float(std::clamp(c[k], 0, 1000)); if (a <= 0) continue; int j = !f && !k ? 0 : (h[k] & 63) * (Points / 64); for (int i = 0; i < Points; ++i) { m[i] += a * sine[j]; j = (j + k + 1) & (Points - 1); } }
    float peak = 0; for (int i = 0; i < Points; ++i) peak = std::max(peak, std::fabs(m[i])); if (peak > 0) for (int i = 0; i < Points; ++i) m[i] *= 127.5f / peak; m[Points] = m[0]; double all = 0, above = 0; for (int x : c) all += double(x) * x; int top = SynHarmonics; while (top > 1) { above += double(c[top - 1]) * c[top - 1]; if (above > .001 * all) break; --top; } reach[p][f] = float(top); ready[p][f] = true; return m;
  }

  // ---- keys
  static int logOf(float note) { return 2816 + int(std::lround(1024 / 12. * (double(note) - 69))); }
  int used() const { int n = 0; for (auto &o : voice) if (o.stage != Idle && !o.dropped) n += o.units; return n; }
  void drop(Voice &o) { o.stage = Release; o.dropped = true; for (auto &e : o.env) { e.to(0); e.rate(253, 71); } o.epass = o.ipass = 0; }   // (gives up its voice: down in eight milliseconds)
  void room(int units) {
    while (used() + units > most) { Voice *w = nullptr; for (auto &o : voice) if (o.stage != Idle && !o.dropped) if (!w || (o.stage == Release) > (w->stage == Release) || ((o.stage == Release) == (w->stage == Release) && o.age < w->age)) w = &o; if (!w) return; const uint32_t age = w->age; for (auto &o : voice) if (o.stage != Idle && o.age == age) drop(o); }
  }
  void on(int id, float note, float velocity) override {
    Key *e = nullptr; for (auto &o : key) if (o.id == id) e = &o; if (e) release(*e); if (!e) for (auto &o : key) if (o.id < 0) { e = &o; break; } if (!e) { e = &key[0]; for (auto &o : key) if (o.age < e->age) e = &o; release(*e); }
    *e = Key{}; e->id = id; e->note = note; e->velocity = std::clamp(velocity, .01f, 1.f); e->down = true; e->age = ++ages; quietFor = 0; side ^= 1;
    if (place(ScPolyphony)) for (auto &o : voice) if (o.stage != Idle) drop(o);
    int units = 0; const bool twice = v[ScChorus] > 0; for (auto &q : part) if (q.sounds) units += (q.frames > 1 ? 2 : 1) * (q.chorus ? 2 : 1) * (twice ? 2 : 1); room(std::min(units, SynVoices));
    const int all = int(std::lround(1024 * double(synChorusCents(v[ScChorus])) / 1200)); const int was = last; last = logOf(note);
    for (int p = 0; p < SynPartials; ++p) if (part[size_t(p)].sounds) for (int a = 0; a < (part[size_t(p)].chorus ? 2 : 1); ++a) for (int b = 0; b < (twice ? 2 : 1); ++b) strike(*e, p, (a ? part[size_t(p)].chorus : 0) + (b ? std::max(1, all) : 0), was);
  }
  void strike(const Key &e, int p, int chorus, int from) {
    Voice *w = nullptr; for (auto &o : voice) if (o.stage == Idle) { w = &o; break; } if (!w) for (auto &o : voice) if (o.dropped && (!w || o.env[o.on].at < w->env[w->on].at)) w = &o; if (!w) return;
    const Partial &q = part[size_t(p)]; Voice &o = *w; o = Voice{}; lastVelocity[size_t(w - &voice[0])] = e.velocity; o.stage = Waiting; o.partial = p; o.key = int(&e - &key[0]); o.midi = std::clamp(int(std::lround(e.note)), 0, 127); o.units = q.frames > 1 ? 2 : 1; o.chorus = chorus; o.age = e.age; o.start = now + double(q.vdelay); o.indexStart = now + double(q.hdelay); o.car = o.mod = 0;   // (a note starts at the beginning of both waves: NED writes a large increment "to zero theta")
    o.va = q.va; o.vi = q.vi; o.vf = q.vf; o.ha = q.ha; o.hi = q.hi; o.hf = q.hf; o.shift = q.shift;
    if (q.dadjust) {   // longer decays toward the bottom, octave by octave
      int row[6]; int k = 1000 + q.dadjust; row[5] = 1000; for (int j = 0; j < 5; ++j) { row[4 - j] = k; k = std::min(30000, k * (q.dadjust + 1000) / 1000); } static const int tab[12] = {16, 14, 12, 10, 8, 7, 6, 5, 4, 3, 2, 1};
      const int n = o.midi - 24, octave = std::clamp(n < 0 ? 0 : n / 12, 0, 5), semi = n < 0 ? 0 : n % 12; int by = row[octave]; if (octave < 5) { const int next = row[octave + 1]; by = int(int64_t(next) * (16000 + int64_t(row[octave] - next) * 16000 / next * tab[semi] / 16) / 16000); } by = std::clamp(by, 1000, 30000);
      for (auto *z : {&o.vi, &o.vf, &o.hi, &o.hf}) { z->add = z->add * 1000 / by; if (z->tmc != 0xffff) { const int t = int(65536 - z->tmc) * 1000 / by; z->tmc = t ? uint32_t(65536 - t) : 0xffffu; } }
    }
    if (q.hadjust) {   // brighter one way of middle C, duller the other
      int row[9]; row[3] = 1000; for (int j = 2; j >= 0; --j) row[j] = row[j + 1] * 600 / q.hadjust; for (int j = 4; j < 9; ++j) row[j] = std::min(30000, row[j - 1] * q.hadjust / 600);
      const int n = std::clamp(o.midi - 24, 0, 95), oct = n / 12, semi = n % 12; o.hadj = row[oct] + (row[std::min(8, oct + 1)] - row[oct]) * semi / 12;
      for (auto *z : {&o.ha, &o.hi, &o.hf}) { z->add = scaled(z->add, o.hadj); while (z->add > 255) { z->div = 256 - ((256 - z->div) >> 1); if (z->div == 256) z->div = 255; z->add = (z->add + 1) >> 1; if (z->add) --z->add; } }
    }
    const bool fixed = q.track == StCarrierFixed || q.track == StBothFixed; o.wanted = fixed ? 2816 : logOf(e.note); o.current = o.wanted; const int mode = port ? place(ScGlide) : 0;
    if (mode && !fixed && from) { const int rate = std::max(1, whole(ScGlideRate, 100) * 10), by = rate * rate / 1000; o.current = from; o.glide = uint8_t(mode); o.slope = mode == 1 ? by : by * (o.wanted - from) / 1000; if (mode == 2 && !o.slope) o.slope = o.wanted < from ? -1 : 1; if (mode == 1 && !o.slope) o.slope = 1; if (o.current == o.wanted) o.glide = 0; }
    if (q.stereo == SsRandom) o.panPhase = int(dice() % 1000) + 1; else if (q.stereo == SsSine || q.stereo == SsSquare || q.stereo == SsTremolo) o.panPhase = panClock[size_t(p)]; else if (q.stereo == SsPing || q.stereo == SsPong) o.panPhase = side; o.vibPass = int(o.age % 3); wave(p, 0);
  }
  void release(Key &e) {
    const uint32_t age = e.age; e = Key{}; for (auto &o : voice) if (o.age == age && o.stage != Idle && o.stage != Release) {
      if (o.stage == Waiting) { o.stage = Idle; continue; } SynNumbers f = o.vf; int down = f.add, up = f.add;
      if (o.stage == Splicing) { const double all = double(part[size_t(o.partial)].splice), done = std::clamp((now - o.spliceAt) / std::max(1., all), 0., 1.); if (all > 200) { const int r = std::max(16, int(256 * done)), q = std::max(16, 256 - int(256 * done)); up = up * r / 256; down = down * q / 256; } }   // (let go in the middle of a splice: both channels reach the end together)
      o.stage = Release; o.env[o.on].to(0); o.env[o.on ^ 1].to(0); o.env[o.on].rate(f.div, up); o.env[o.on ^ 1].rate(f.div, down); o.vdiv = f.div; o.edat = uint32_t(up) << 8; o.edown = uint32_t(down) << 8; o.etmc = f.tmc; o.epass = f.tmc == 0xffff ? 0 : 1;
      o.index.to(0); o.index.rate(o.hf.div, o.hf.add); o.hdiv = o.hf.div; o.idat = uint32_t(o.hf.add) << 8; o.itmc = o.hf.tmc; o.ipass = o.hf.tmc == 0xffff ? 0 : 1; o.indexStage = 3;
    }
  }
  void off(int id, float) override { for (auto &e : key) if (e.id == id && e.down) { e.down = false; if (sus || e.sost) e.held = true; else release(e); } }
  void sustain(bool b) override { sus = b; if (!b) for (auto &e : key) if (e.held && !e.sost) release(e); }
  void sostenuto(bool b) override { for (auto &e : key) { const bool was = e.sost; e.sost = b && e.down; if (!b && was && e.held && !sus) release(e); } }
  void portamento(bool b) override { port = b; }
  void touch(int id, float p) override { for (auto &e : key) if (e.id >= 0 && (id < 0 || e.id == id)) e.press = p; }
  void bend(int id, float s) override { for (auto &e : key) if (e.id >= 0 && (id < 0 || e.id == id)) e.bend = s; }
  void slide(int, float x) override { sliding = x; }
  void wheel(float x) override { wheeled = x; }
  void expression(float x) override { express = x; give(); }
  void letGo() override { sus = false; for (auto &e : key) if (e.id >= 0) release(e); }
  void quiet() override { for (auto &o : voice) o = Voice{}; key.fill(Key{}); sus = false; std::memset(eight, 0, sizeof eight); std::memset(four, 0, sizeof four); std::memset(two, 0, sizeof two); dcL = dcR = lastL = lastR = 0; quietFor = 1 << 20; }
  void clear() override { quiet(); port = true; express = 1; wheeled = 0; sliding = .5f; ages = 0; rnd = 0x1f3a77c5u; last = side = tail = 0; now = passAt = 0; panClock.fill(0); give(); gain = gainTo; }

  // ---- the control program: what its interrupts do (here every block, three quarters of a millisecond) and its main loop, every 10 ms
  int indexLimit(const Voice &o, const Partial &q, bool sustain) const {
    int l = sustain ? q.hsustain : q.hpeak; l = o.shift == 0 ? l << 1 : o.shift == 1 ? l : l >> (o.shift - 1); if (o.hadj) l = scaled(l, o.hadj);
    const Key &e = key[size_t(o.key)]; const bool mine = e.age == o.age; const float vel = mine ? e.velocity : lastVelocity[size_t(&o - &voice[0])], press = mine ? e.press : 0; float by = 1 - v[ScVelHarmonic] * (1 - vel); by *= 1 + 1.5f * v[ScPressHarmonic] * press; by *= std::exp2(2 * (sliding - .5f)); return std::clamp(int(float(l) * by + .5f), 0, 255);
  }
  std::array<float, Slots> lastVelocity{};
  void beginDecay(Voice &o, const Partial &q) {
    o.stage = Decay; Interp &e = o.env[o.on]; e.to(q.sustain >> 2); e.rate(o.vi.div, o.vi.add); o.vdiv = o.vi.div; o.edat = uint32_t(o.vi.add) << 8; o.etmc = o.vi.tmc; o.epass = o.vi.tmc == 0xffff ? 0 : 1;
  }
  void beginSplice(Voice &o, const Partial &q, int frame) {
    const int off = o.on ^ 1; o.frame = frame; o.frameOf[off] = frame; wave(o.partial, frame); const SynNumbers n = synInterp(double(q.splice) / .5625, std::max(160, q.peak), 1000); o.env[o.on].to(0); o.env[o.on].rate(n.div, n.add); o.env[off].to(q.peak >> 2); o.env[off].rate(n.div, n.add); o.on = off; o.stage = Splicing; o.spliceAt = now; o.epass = 0;
  }
  void interrupt(Voice &o) {
    const Partial &q = part[size_t(o.partial)]; const size_t at = size_t(&o - &voice[0]); if (const Key &e = key[size_t(o.key)]; e.age == o.age) lastVelocity[at] = e.velocity;
    if (o.stage == Waiting && now >= o.start) { o.stage = Attack; o.env[0].to(q.peak >> 2); o.env[0].rate(o.va.div, o.va.add); }
    if (o.stage == Attack && o.env[0].there()) { if (q.frames > 1) beginSplice(o, q, 1); else beginDecay(o, q); }
    else if (o.stage == Splicing && o.env[0].there() && o.env[1].there()) { int next = o.frame + 1; if (next >= q.frames) next = q.round && q.frames > 2 ? 1 : q.round ? 0 : -1; if (q.frames < 2 || next < 0) beginDecay(o, q); else beginSplice(o, q, next); }
    else if (o.stage == Decay) { const int l = q.sustain >> 2; if (o.env[o.on].limit != l << Interp::F) { o.env[o.on].to(l); if (l > o.env[o.on].value()) o.env[o.on].rate(o.va.div, std::max(8, o.va.add)); } if (!l && o.env[o.on].there()) o.stage = Idle; }
    else if (o.stage == Release && !o.env[0].at && !o.env[1].at) o.stage = Idle;
    if (o.stage == Idle || !q.fm) return;
    if (!o.indexStage && now >= o.indexStart) { o.indexStage = 1; o.index.to(indexLimit(o, q, false)); o.index.rate(o.ha.div, o.ha.add); }
    else if (o.indexStage == 1) { if (o.index.there()) { o.indexStage = 2; o.index.to(indexLimit(o, q, true)); o.index.rate(o.hi.div, o.hi.add); o.hdiv = o.hi.div; o.idat = uint32_t(o.hi.add) << 8; o.itmc = o.hi.tmc; o.ipass = o.hi.tmc == 0xffff ? 0 : 1; } }
    else if (o.indexStage == 2) { const int l = indexLimit(o, q, true); if (o.index.limit != l << Interp::F) { o.index.to(l); if (std::abs(l - o.index.value()) < 90) { o.index.rate(236, 40); o.ipass = 0; } } }   // (moved by hand or by touch: there in a tenth of a second)
  }
  void vibrato(Voice &o, const Partial &q) {   // 381-VIB
    const Key &e = key[size_t(o.key)]; const float press = e.age == o.age ? e.press : 0; const int extra = int(100 * (.5f * wheeled + 1.f * v[ScPressVibrato] * press)), depth = q.vibDepth + extra; if (!depth) { o.vibValue = o.vibMod = 0; return; } const int rate = q.vibDepth || q.vibRate ? q.vibRate : 550;
    if (!(rate > 800 || depth > 50)) { if (++o.vibPass < 3) { o.vibClock += 10; return; } o.vibPass = 0; } o.vibClock += 10;
    const int most = std::max(1, int(q.vibAttack / 2)); if (!o.vibBegun) { o.vibBegun = true; o.vibPhase = 0; o.vibLevel = q.vibAttack < 2 ? 1 : 0; o.vibValue = 0; if (q.vibAttack < 2) o.vibLevel = most; }
    if (o.vibLevel < most) o.vibLevel = std::min(most, o.vibLevel + o.vibClock / 2); bool round = false; for (; o.vibClock >= 10; o.vibClock -= 10) { o.vibPhase += rate; if (o.vibPhase >= 10000) { o.vibPhase -= 10000; round = true; } }
    int shape = q.vibWave, i = 0; const bool both = shape > 5; if (both) shape -= 6; const int p = o.vibPhase;
    switch (shape) {
      case 0: i = T().sine[size_t(p * 256 / 10000)] * 10000 / 2048; break; case 1: i = (p + 2500) % 10000; if (i >= 5000) i = 10000 - i; i *= 2; break; case 2: i = (p + 5000) % 10000; break; case 3: i = 5000 - p; if (i < 0) i += 10000; break; case 4: i = p > 5000 ? 9999 : 0; break;
      default: if (!round && o.vibValue) return; i = int(dice() % 10000);
    }
    i = int(int64_t(i - 5000) * o.vibLevel / most); o.vibValue = i * depth / 5859; o.vibMod = both ? o.vibValue : 0;
  }
  void mainLoop(Voice &o) {   // every 10 ms
    const Partial &q = part[size_t(o.partial)];
    if (o.epass == 1) o.epass = 2; else if (o.epass == 2) { o.edat = uint32_t(uint64_t(o.edat) * o.etmc >> 16); o.env[o.on].rate(o.vdiv, int(o.edat >> 8)); if (o.stage == Release) { o.edown = uint32_t(uint64_t(o.edown) * o.etmc >> 16); o.env[o.on ^ 1].rate(o.vdiv, int(o.edown >> 8)); } }
    if (o.ipass == 1) o.ipass = 2; else if (o.ipass == 2) { o.idat = uint32_t(uint64_t(o.idat) * o.itmc >> 16); o.index.rate(o.hdiv, int(o.idat >> 8)); }
    if (o.glide) { if (o.glide == 1) { const int d = o.wanted - o.current; if (!d) o.glide = 0; else { int j = d * o.slope / 1000; if (!j) j = d < 0 ? -1 : 1; o.current += j; } } else { o.current += o.slope; if ((o.slope < 0 && o.current <= o.wanted) || (o.slope >= 0 && o.current >= o.wanted)) { o.current = o.wanted; o.glide = 0; } } }
    vibrato(o, q); if (q.stereo == SsFreeSine || q.stereo == SsFreeSquare || q.stereo == SsFreeTremolo || q.stereo == SsSine || q.stereo == SsSquare || q.stereo == SsTremolo) { o.panPhase += q.panRate * 10; if (o.panPhase >= 10000) o.panPhase -= 10000; panClock[size_t(o.partial)] = o.panPhase; }
  }
  int pan(const Voice &o, const Partial &q) const {   // COMPUTE.STEREO: 0 left .. 256 right
    const int depth = 128 * q.panDepth / 50; int x = 0; switch (q.stereo) {
      case SsKeys: case SsKeysBack: x = (o.midi - 24 + (q.centre >> 2) - (36 + 32)) * depth / 2 * (q.stereo == SsKeys ? 1 : -1); break; case SsPing: case SsPong: x = (o.panPhase ^ (q.stereo == SsPong)) ? depth : -depth; break;
      case SsSine: case SsFreeSine: { int i = (o.panPhase + 2500) % 10000; if (i >= 5000) i = 10000 - i; x = i * 2 * depth / 5000 - depth; break; } case SsSquare: case SsFreeSquare: x = o.panPhase < 5000 ? -depth : depth; break; case SsRandom: x = depth * o.panPhase / 500 - depth; break; default: break;
    }
    return std::clamp(q.centre + x, 0, 255);
  }
  void aim(Voice &o) {   // pitch, level and place, for the block to come
    const Partial &q = part[size_t(o.partial)]; const Key &e = key[size_t(o.key)]; const bool mine = e.age == o.age; if (mine) o.bent = e.bend; const int bent = int(std::lround(1024 / 12. * double(o.bent))), tune = int(std::lround(1024 / 12. * (double(v[ScTune]) - .5) * 2)), base = o.current + q.tuning + o.chorus + bent + tune;
    const bool still = q.track == StModulatorFixed || q.track == StBothFixed; const int c = base + o.vibValue, m = (still ? 2816 + q.ratio : base + q.ratio) + o.vibMod; auto step = [](double f) { return uint32_t(std::min(4e9, 256 * f / (VaultRate * Over) * 16777216)); };
    // a pitch that moves gets there in the ten milliseconds until the control program looks again: vibrato, bend and portamento glide and do not step
    const bool moved = c != o.carLog || m != o.modLog; if (c != o.carLog) { o.carLog = c; o.carTo = step(hertz(c, o.midi)); } if (m != o.modLog) { o.modLog = m; o.modTo = step(hertz(m, o.midi)); }
    if (!o.struck) { o.struck = true; o.carStep = o.carTo; o.modStep = o.modTo; o.bend = 0; } else if (moved) o.bend = Glide;
    if (o.bend) { o.carStep = uint32_t(int64_t(o.carStep) + (int64_t(o.carTo) - int64_t(o.carStep)) / o.bend); o.modStep = uint32_t(int64_t(o.modStep) + (int64_t(o.modTo) - int64_t(o.modStep)) / o.bend); --o.bend; }
  }
  void place(Voice &o) {
    const Partial &q = part[size_t(o.partial)]; const Key &e = key[size_t(o.key)]; const bool mine = e.age == o.age; const float vel = lastVelocity[size_t(&o - &voice[0])], press = mine ? e.press : 0; float loud = 1 - v[ScVelVolume] * (1 - vel * vel); loud *= 1 - .6f * v[ScPressVolume] * (1 - press);
    int vol = int(float(q.volume) * loud + .5f); if (q.stereo >= SsTremolo) { const int i = (o.panPhase + 2500) % 10000, s = T().sine[size_t(i * 256 / 10000)]; vol -= vol * s / 2047 * q.panDepth / 50; } const int p = pan(o, q) >> 2; const float a = float(vol) * (1.f / (127 * 250 * 255.f)); panL = a * T().left[size_t(p)]; panR = a * T().right[size_t(p)];
  }
  float panL = 0, panR = 0;

  // ---- the voice card
  template <int R> void sound(Voice &o, float *l, float *r, float most) {   // R steps a frame
    // The instrument steps through 256 points of 8 bits, and pushes the carrier by whole points: noise 25 to 45 dB under the tone, all around it.
    // Here wave, modulator, index and envelopes have no steps.
    const float *sine = T().smooth.data(), *a = memory[o.partial][o.frameOf[0]], *b = memory[o.partial][o.frameOf[1]]; const uint32_t cs = o.carStep * (Over / R), ms = o.modStep * (Over / R);
    float gl = o.left, gr = o.right; const float dl = (panL - gl) / VaultBlock, dr = (panR - gr) / VaultBlock; uint32_t car = o.car, mod = o.mod; constexpr uint32_t Rest = (1u << PointShift) - 1; constexpr float F = 1.f / float(1u << PointShift);
    const float push = 127.5f / float(1 << (8 - o.shift)) * 16777216.f; const bool pair = o.env[1].at || o.env[1].limit;   // (points of the 256, as phase)
    float x = std::min(most, o.index.level()), ea = o.env[0].level(), eb = o.env[1].level();
    for (int i = 0; i < VaultBlock; ++i) {
      o.env[0].run(); o.env[1].run(); o.index.run(); gl += dl; gr += dr; const float dx = (std::min(most, o.index.level()) - x) / R, da = (o.env[0].level() - ea) / R, db = (o.env[1].level() - eb) / R;
      for (int s = 0; s < R; ++s) {
        car += cs; mod += ms; x += dx; ea += da; uint32_t at = car;
        if (x > 0) { const float *m = sine + (mod >> PointShift); at += uint32_t(int64_t((m[0] + (m[1] - m[0]) * (float(mod & Rest) * F)) * x * push)); }
        const uint32_t k = at >> PointShift; const float f = float(at & Rest) * F; float w = (a[k] + (a[k + 1] - a[k]) * f) * ea; if (pair) { eb += db; w += (b[k] + (b[k + 1] - b[k]) * f) * eb; } *l++ += w * gl; *r++ += w * gr;
      }
      x = std::min(most, o.index.level()); ea = o.env[0].level(); eb = o.env[1].level();
    }
    o.car = car; o.mod = mod; o.left = gl; o.right = gr;
  }
  bool render(float *l, float *r) override {
    bool any = false; now += 1000. * VaultBlock / VaultRate; passAt += 1000. * VaultBlock / VaultRate; const bool pass = passAt >= 10; if (pass) passAt -= 10;
    for (auto &o : voice) if (o.stage != Idle) any = true; if (!any) quietFor += VaultBlock; else quietFor = 0; if (quietFor > int(VaultRate)) { gain = gainTo; return false; }
    float *const l8 = eight[0] + 24, *const r8 = eight[1] + 24, *const l4 = four[0] + 24, *const r4 = four[1] + 24, *const l2 = two[0] + 80, *const r2 = two[1] + 80; std::fill(l8, l8 + 8 * VaultBlock, 0.f); std::fill(r8, r8 + 8 * VaultBlock, 0.f); float mid[2][4 * VaultBlock]{}, add[2][2 * VaultBlock]{}; bool bright = false;
    for (auto &o : voice) {
      if (o.stage == Idle) continue; interrupt(o); if (o.stage == Idle) continue; if (pass) mainLoop(o); aim(o); place(o); if (o.fresh) { o.fresh = false; o.left = panL; o.right = panR; } if (o.stage == Waiting) { continue; }
      const Partial &q = part[size_t(o.partial)]; for (int c = 0; c < 2; ++c) if (o.env[c].at || o.env[c].limit) wave(o.partial, o.frameOf[c]);
      // how far up it reaches: what lies past the rate it is worked out at, less what is heard, would come back down among the tones
      constexpr double Hz = VaultRate * Over / 256 / 16777216; const double top = double(std::max(reach[o.partial][o.frameOf[0]], o.env[1].at || o.env[1].limit ? reach[o.partial][o.frameOf[1]] : 1.f)), beta = q.fm ? .01227 * std::max(o.index.value(), o.index.limit >> Interp::F) * (1 << o.shift) : 0, far = top * double(o.carStep) * Hz + (beta > 0 ? double(o.modStep) * Hz * (beta * top + 2 + 2 * std::cbrt(beta * top)) : 0);
      if (far < 55000) sound<2>(o, add[0], add[1], 1e9f); else if (far < 140000) sound<4>(o, mid[0], mid[1], 1e9f); else { const double fm = double(o.modStep) * Hz, wide = std::max(1., (330000 - top * double(o.carStep) * Hz) / std::max(1., fm)), room = std::max(.5, wide - 2 - 2 * std::cbrt(wide));   // (deeper than this, on the highest notes, nothing could keep it from folding back)
        sound<8>(o, l8, r8, float(room / top / (.01227 * (1 << o.shift)))); bright = true; }
    }
    if (bright) tail = 3; else if (tail) --tail; const bool top = bright || tail;
    const auto &t = T();
    for (int c = 0; c < 2; ++c) {
      float *z = c ? r8 : l8, *x = c ? r4 : l4, *y = c ? r2 : l2, *out = c ? r : l; for (int i = 0; i < 4 * VaultBlock; ++i) { float s = 0; if (top) { const float *m = z + 2 * i - 11; s = .5f * m[0]; for (int k = 0; k < 6; ++k) s += t.soft[size_t(k)] * (m[-(2 * k + 1)] + m[2 * k + 1]); } x[i] = s + mid[c][i]; }
      for (int i = 0; i < 2 * VaultBlock; ++i) { const float *m = x + 2 * i - 11; float s = .5f * m[0]; for (int k = 0; k < 6; ++k) s += t.soft[size_t(k)] * (m[-(2 * k + 1)] + m[2 * k + 1]); y[i] = s + add[c][i]; }
      for (int i = 0; i < VaultBlock; ++i) { const float *m = y + 2 * i - 39; float s = .5f * m[0]; for (int k = 0; k < 20; ++k) s += t.sharp[size_t(k)] * (m[-(2 * k + 1)] + m[2 * k + 1]); out[i] = s; }
      std::memmove(eight[c], eight[c] + 8 * VaultBlock, 24 * sizeof(float)); std::memmove(four[c], four[c] + 4 * VaultBlock, 24 * sizeof(float)); std::memmove(two[c], two[c] + 2 * VaultBlock, 80 * sizeof(float));
    }
    for (int i = 0; i < VaultBlock; ++i) { gain += (gainTo - gain) * .004f; dcL = l[i] - lastL + .9988f * dcL; lastL = l[i]; dcR = r[i] - lastR + .9988f * dcR; lastR = r[i]; l[i] = dcL * gain; r[i] = dcR * gain; } return true;
  }
  void view(VaultState::View &q) const override {
    q.voice.fill(0); q.note.fill(-1); int n = 0; for (auto &e : key) { if (e.id < 0 || n >= 16) continue; float x = .05f; for (auto &o : voice) if (o.stage != Idle && o.age == e.age) x = std::max(x, float(std::max(o.env[0].value(), o.env[1].value())) / 250.f); q.voice[size_t(n)] = x; q.note[size_t(n++)] = int8_t(std::clamp(int(std::lround(e.note)), 0, 127)); }
    for (auto &o : voice) { if (n >= 16) break; if (o.stage != Release || o.dropped) continue; bool had = false; for (int i = 0; i < n; ++i) had |= q.note[size_t(i)] == o.midi; if (had) continue; q.voice[size_t(n)] = float(o.env[o.on].value()) / 250.f; q.note[size_t(n++)] = int8_t(o.midi); }
  }
};
} // namespace
std::unique_ptr<VaultEngine> vaultSynclavierEngine(int voices) { return std::make_unique<Synclavier>(voices); }
} // namespace amalthea
