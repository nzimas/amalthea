// SPDX-License-Identifier: GPL-3.0-or-later
// The MASK1's voices, LFOs, FX 1 and FX 2's distortion, statement by statement after its firmware 3.7 (mask1_core.hpp). Where a comment says "as it does", the
// instrument does something one would not expect, and so does this. Left out: delay, reverb, arpeggiator, portamento, layers, its temperaments.
#include "mask1_core.hpp"
#include <algorithm>
#include <cmath>
#include <tuple>
#include <utility>
namespace amalthea {
namespace {
#include "mask1_tables.inc"
constexpr float Per127 = 0.007874016f, Per15 = 0.06666667f, Top = 8191;
constexpr int Sides[M1Waves] = {1, 2, 2, 2, 1, 1, 1, 1}, Ways[M1Waves] = {1, 1, 1, -1, 1, 1, 1, 1}; constexpr uint32_t WaveMask[M1Waves] = {511, 128, 127, 127, 383, 384, 1023, 0};
constexpr float Full = 330.2393f / 8388608.f;   // its master at 40 of 63, and the converter's most
int within(int x, int n) { return x < 0 ? 0 : x > n ? n : x; }
float held01(float x, float lo, float hi) { return x > hi ? hi : x < lo ? lo : x; }
uint32_t next(uint32_t &r) { return r = r * 0x343fdu + 0x269ec3u; }
int signed8(uint8_t x) { return x > 127 ? int(x) - 256 : int(x); }
} // namespace

float mask1Extra(int k) { return k < 2 ? 0.f : float(Thin[std::min(k, 15) - 2] * 3 * M1Rate / 6.2831853); }
void mask1Read(M1Patch &p, const uint8_t *b) {
  static constexpr uint8_t map[16] = {2, 16, 17, 18, 19, 1, 3, 0, 6, 7, 9, 10, 11, 12, 20, 15};
  p.filter = b[0] & 3; p.cutoff = b[9] & 127; p.resonance = b[10] & 31; p.extra = b[0x3f] >> 4; p.keyRate = b[0x3f] & 15; p.track = std::min(b[0x39] & 31, 20);
  for (int i = 0; i < 2; ++i) { const uint8_t *o = b + 0x17 + 5 * i; auto &q = p.osc[size_t(i)]; q.mask = o[0] | (o[4] & 0x40) << 2; q.semis = signed8(o[1]); q.fine = signed8(o[2]); q.start = signed8(o[3]); q.time = o[4] & 63; q.loop = i ? b[0x3d] >> 6 : b[0x3d] >> 4 & 3; }
  for (int i = 0; i < 4; ++i) { const uint8_t *e = b + 0xb + 3 * i; auto &q = p.env[size_t(i)]; q.attack = e[0] & 15; q.decay = e[0] >> 4; q.sustain = e[1] & 15; q.release = e[1] >> 4; q.level = (e[2] & 63) - (e[2] & 64 ? 64 : 0); q.loop = e[2] >> 7; }
  for (int i = 0; i < 2; ++i) { const uint8_t *l = b + 0x21 + 3 * i; auto &q = p.lfo[size_t(i)]; q.speed = l[0] & 15; q.wave = l[0] >> 4 & 7; q.depth = l[1] & 15; q.target = l[1] >> 4; q.delay = l[2] & 15; q.decay = l[2] >> 4; }
  p.pitchFrom = signed8(b[0x27]); p.pitchTime = b[0x28]; p.pitchTo = signed8(b[0x34]); p.noiseEvery = b[0x2a]; p.transpose = signed8(b[0x2b]); p.volume = b[0x2c] & 31; p.noiseTrack = std::min(b[0x2d] & 31, 20); p.spread = b[0x33] >> 4;
  p.send = b[0x2e] & 31; p.effect = b[0x2f] & 63; p.dirtMix = b[0x31] >= 32 ? b[0x30] & 31 : 0; p.dirt = b[0x31]; p.touch = map[b[0x37] & 15]; p.touchBy = b[0x37] >> 4; p.wheel = map[b[0x38] & 15]; p.wheelBy = b[0x38] >> 4; p.velocity = b[0x3e] & 15; p.velocityBy = b[0x3e] >> 4;
}

Mask1Core::Mask1Core() {
  for (int k = 0; k < 512; ++k) wave_[size_t(k)] = int8_t(std::lround(127 * std::sin(2 * 3.14159265358979323846 * k / 512)));   // (the other fifteen sixteenths stay silent)
  // What a mask's wave has on one side is taken away. Its table repeats the first 256: of those above, the ones without bit 5 get twice what they need, as it does
  for (int m = 0; m < 512; ++m) { int sum = 0; for (int k = 0; k < 8192; ++k) sum += wave_[size_t(k & (m << 4 | 15))]; mean_[size_t(m)] = float(sum) / 8192 * 16 * (m > 255 ? 2 : 1); }
  patch(p); clear();
}
void Mask1Core::clear() {
  for (auto &v : voices_) { v = Voice(); v.left = v.right = 90; } for (auto &l : lfo_) { l.phase = 0; l.count = 0; l.fade = 0; l.mul = 1; l.add = l.shown = 0; l.was = 0; }
  for (auto &l : line) l.x.fill(0); back = crush = crushV = held = held2 = hard = hardV = low = lowV = last = {}; wait = {}; at = 0; chorusL = chorusR = bitPhase = 0; chorusDeep = chorusLong = 0; effectWas = -1; wheelTo = wheel_ = 0; ages = blocks = 0; fresh = true; played = false; side = 1;
}
void Mask1Core::patch(const M1Patch &n) {
  const bool other[2] = {n.osc[0].mask != p.osc[0].mask, n.osc[1].mask != p.osc[1].mask}; p = n; const auto part = [&](int send) { const int k = int(float(send) * 6.35f); return std::pair<float, float>{sine(uint32_t(k)) * Per127, sine(uint32_t(k + 128)) * Per127}; };
  std::tie(sendNow, dryNow) = part(p.send); dirtNow = std::min(1.f, float(p.dirtMix) * .05f); cleanNow = 1 - dirtNow; effectNow = within(p.effect, 63); dirtKind = p.dirt; const float r = 1 - float(p.resonance) * 0.03225806f, s = 1.032258f - r; q = r * r; tracking = float(p.track) * .05f;
  for (int i = 0; i < 2; ++i) { const auto &l = p.lfo[size_t(i)]; lfo_[size_t(i)].step = uint32_t(float(LfoRates[l.speed]) * WaveRate[l.wave]); lfo_[size_t(i)].depth = Depths[l.depth]; }
  if (fresh) { const float c = float(p.cutoff + 12) * Per127; cutBase = c * c * c; comp = (1 - s * s * s * .8f) * .0625f; }
  for (int k = 0; k < M1Voices; ++k) { auto &v = voices_[size_t(k)]; if (!v.on) continue; tune(v, k); shape(v); begin(v, false); for (size_t i = 0; i < 2; ++i) if (other[i]) v.pos[i] = v.goal[i]; }
}
void Mask1Core::tune(Voice &v, int index) {
  for (int i = 0; i < 2; ++i) { const int n = within(v.note + 60 + p.transpose + p.osc[size_t(i)].semis, 247); const float by = Apart[(index + 6 * i) % 12] * (v.cents != 0 ? std::exp2(v.cents / 1200) : 1.f); v.freq[size_t(i)] = float(uint32_t(float(Notes[n]) * by)); }
}
void Mask1Core::shape(Voice &v) {   // its envelopes' rates: shorter or longer up the keyboard, shorter the harder it is struck
  const int faster = int(float(p.keyRate) * .015f * float(v.note - 60));
  for (int i = 0; i < 4; ++i) {
    const auto &e = p.env[size_t(i)]; auto &z = v.env[size_t(i)]; z.attack = Rates[within(e.attack - faster, 15)]; if (p.velocity == MvAttack) z.attack = Rates[within(int(std::max(0.f, float(e.attack) - float(p.velocityBy) * v.velocity * v.velocity - float(faster))), 15)];
    z.decay = Rates[within(e.decay - faster, 15)]; z.sustain = Sustains[e.sustain]; z.release = Rates[within(e.release - faster, 15)];
  }
}
void Mask1Core::begin(Voice &v, bool anew) {   // what the velocity does, and where the masks set out
  const float x = v.velocity, by = float(p.velocityBy); float loud = 1, mask = 0; v.cutTo = 0; v.envTo = 1; v.pitchBy = 1;
  switch (p.velocity) {
    case MvCutoff: { float t = by * x * x * Per15; t *= t; v.cutTo = t * t; break; } case MvFilterEnv: { float t = -by * Per15 + 1 + x * x * by * Per15; t *= t; v.envTo = t * t; break; } case MvVolume: { const float t = (1 - by * Per15) + by * Per15 * x; loud = t * t; break; }
    case MvMask: { const float t = x * x * x * 32 * (by - 7); mask = float(int(t < 0 ? t - .5f : t + .5f)); break; } case MvPitch: { float t = -by * Per15 + 1 + by * x * Per15; t *= t; v.pitchBy = t * t; break; } default: break;
  }
  v.gainTo = 0.003048006f * float(p.volume) * loud; for (size_t i = 0; i < 2; ++i) { const auto &o = p.osc[i]; v.goal[i] = held01(mask + float(o.mask * 16 + 15), 15, Top); v.from[i] = held01(float(o.start * 16) + v.goal[i], 1, Top); }
  if (!anew) return; v.gain = v.gainTo; v.cut = v.cutTo; v.envBy = v.envTo; const auto cents = [](int k) { return k < 0 ? float(k) * .02f : float(k * k) * .01f; }; v.pitch = v.pitchBy * cents(p.pitchFrom) + 1; v.pitchGoal = 1;
}
void Mask1Core::on(int index, int note, float velocity, float cents) {
  auto &v = voices_[size_t(index)]; const auto phase = v.phase; bool any = false; for (const auto &o : voices_) any |= o.on && o.down; const float bent = v.bendTo; const uint32_t seed = next(rnd); const float hiss = v.noise, left = v.left, right = v.right; v = Voice(); v.left = left; v.right = right; played = v.on = v.down = true; v.note = note; v.cents = cents; v.velocity = held01(velocity, 0, 1); v.age = ++ages; v.noise = hiss; v.bendTo = v.bend = bent;
  v.phase = phase; if (!drifts) v.phase = {0, secondPhase}; if (v.driftOf == 1 && drifts) v.drift = v.driftOf = float(int(seed >> 16)) * 7e-8f + 1; begin(v, true); shape(v); tune(v, index); v.pos = v.from; for (size_t i = 0; i < 2; ++i) v.glide[i] = v.freq[i] * (float(p.osc[i].fine) * .001f + 1) * .0625f * v.bend;
  side = -side; v.pan = v.panTo = within(int(float(64) + float(p.spread) * side * 4 + float(panOf[size_t(index)])), 127);
  for (size_t i = 0; i < 4; ++i) {
    auto &e = v.env[i]; e.stage = 1; e.x = 0; e.high = 1; if (i > 1) continue; float up = 60; for (int k = 0; k < 9; ++k) if ((p.osc[i].mask & 255) <= 1 << k) { up = 60 - 12 * float(k); break; }   // (a mask that raises the octave counts as one; of the large ones, the low eight bits, as it does)
    if (const float high = float(p.osc[i].semis) + up + float(p.transpose) + float(note); high > 90) e.high = std::max(.5f, -(high - 90) * .04f + 1);
  }
  for (size_t i = 0; i < 2; ++i) { const auto &l = p.lfo[i]; auto &z = lfo_[i]; if (l.delay && (!any || l.target == MtPitch || l.target == MtPitch1)) { z.count = 0; z.fade = 0; } if (l.decay && !any) z.count = 0; }
}
void Mask1Core::off(int index) { auto &v = voices_[size_t(index)]; if (!v.on || !v.down) return; v.down = false; for (auto &e : v.env) e.stage = 0; const int k = p.pitchTo; v.pitchGoal = (k < 0 ? float(k) * .02f : float(k * k) * .01f) + 1; }
void Mask1Core::stop(int index) { voices_[size_t(index)].on = voices_[size_t(index)].down = false; }
float Mask1Core::loud(int index) const { const auto &v = voices_[size_t(index)]; if (!v.on) return 0; float x = 0; for (size_t i : {0, 1, 3}) if (p.env[i].level) x = std::max(x, v.env[i].x * std::min(1.f, std::fabs(float(p.env[i].level)) * .04f)); return x; }

void Mask1Core::move(Voice &v, int target, float mul, float square, bool hand) {
  const float by = mul - 1; const auto volume = [&](size_t i) { auto &e = v.env[i]; if (hand) { e.base += by; e.level = e.x * e.base; } else e.level = e.base = held01(mul * e.level, 0, 2); };   // (an LFO on a volume keeps it between 0 and 2, even standing still, as it does)
  const auto mask = [&](size_t i) { v.word[i] = uint32_t(held01(float(v.word[i]) - mul * 1000 + 1000.5f, 1, Top)); }; const auto pitch = [&](size_t i) { v.step[i] = uint32_t(float(v.step[i]) * mul + .5f); };
  switch (target) {
    case MtPitch: pitch(0); pitch(1); break; case MtPitch1: pitch(0); break; case MtPitch2: pitch(1); break; case MtVolume: volume(0); volume(1); break; case MtVolume1: volume(0); break; case MtVolume2: volume(1); break; case MtNoise: volume(3); break;
    case MtFilter: if (hand) v.env[2].base = by * by * by; else v.env[2].high += square; break;   // (`base`, `high` of the filter's envelope: what is added to the cutoff, and to its square; begun anew every block)
    case MtMask: mask(0); mask(1); break; case MtMask1: mask(0); break; case MtMask2: mask(1); break; case MtPan: v.panTo = int(held01(float(v.pan) + by * 63.5f + .5f, 0, 127)); break;
    case MtNoiseRate: v.count = int(held01(float(v.count) - by * .5f * 80 + .5f, 1, 127)); break;   // (`count` holds the rate while it is worked out)
    case MtLfo1: case MtLfo2: { const size_t n = target == MtLfo2; lfo_[n].depth += 2 * by * float(Ways[p.lfo[n].wave]); break; }
    case MtRate1: case MtRate2: { const size_t n = target == MtRate2; const auto &l = p.lfo[n]; const float t = 2 * by; lfo_[n].step = uint32_t(t * t * 26214.4f + float(LfoRates[l.speed]) * WaveRate[l.wave]); break; }
    case MtSend: { const float s = held01(by + float(p.send) * .05f, 0, 1); const int k = int(s * 127); sendNow = sine(uint32_t(k)) * Per127; dryNow = sine(uint32_t(k + 128)) * Per127; break; }
    case MtDirt: dirtNow = held01(by + float(p.dirtMix) * .05f, 0, 1); cleanNow = 1 - dirtNow; break; case MtEffect: effectNow = within(int(float(p.effect) + by * 8), 63); break; case MtDirtKind: dirtKind = std::max(32, within(int(float(p.dirt) + by * 8), 47)); break;   // (never on to the delay or the reverb below 32)
    default: break;
  }
}
void Mask1Core::turn(int n) {   // an LFO goes on by a block: all voices hear the same one
  const auto &l = p.lfo[size_t(n)]; auto &z = lfo_[size_t(n)]; ++z.count; z.phase += z.step; const int delay = 4 * l.delay * l.delay, decay = l.decay * l.decay;
  if (!decay || z.count < delay + decay) { if (z.count >= delay) z.fade -= (z.fade - 1) * (1 / float((delay >> 1) + 1)); } else z.fade -= z.fade * .1f;
  if (l.wave == MwRandom && l.speed) {
    const int8_t now = wave_[z.phase >> 10 & 128]; if (now == z.was) return; z.was = now; const float r = float(next(rnd) >> 24), x = r * .0078125f - 1, s = r * .00390625f; z.mul = x * z.depth * z.fade + 1; z.add = z.depth * (s * s * 2 - 1) * z.fade; z.shown = x * z.fade; return;
  }   // (RANDOM at the slowest speed does not move, as it does)
  const float raw = (Sides[l.wave] == 1 ? 0.f : -.5f) + sine(WaveMask[l.wave] & z.phase >> 10) * Per127, x = raw * float(Sides[l.wave] * Ways[l.wave]), s = (x + 1) * .5f; z.mul = z.fade * x * z.depth + 1; z.add = z.depth * (s * s * 2 - 1) * z.fade; z.shown = x * z.fade;
}

void Mask1Core::voice(Voice &v, int index) {
  for (size_t i = 0; i < 2; ++i) {   // the masks walk
    const auto &o = p.osc[i]; const float t = float(o.time) * .125f, by = t * t * t, to = v.back[i] ? v.from[i] : v.goal[i]; bool there = false; if (v.pos[i] < to) { v.pos[i] += by; there = v.pos[i] >= to; } else if (v.pos[i] > to) { v.pos[i] -= by; there = v.pos[i] <= to; } if (!there) continue;
    if (v.back[i]) { v.back[i] = false; v.pos[i] = to; } else if (o.loop == MoAgain) v.pos[i] = v.from[i]; else { v.pos[i] = to; if (o.loop == MoBothWays) v.back[i] = true; }
  }
  v.word = {uint32_t(v.pos[0]), uint32_t(v.pos[1])};
  for (size_t i = 0; i < 4; ++i) {
    auto &e = v.env[i]; const auto &s = p.env[i]; if (e.stage == 1) { e.x += e.attack; if (!(e.x < 1)) { e.x = 1; e.stage = 2; } } else if (e.stage == 2) { e.x -= (e.x - e.sustain) * e.decay; if (s.loop && e.x <= e.sustain + .1f) e.stage = 1; } else e.x -= e.x * e.release;
    if (i == 2) { e.level = e.x * float(s.level) * .05f; continue; } e.base = float(s.level) * .05f * e.high; e.level = e.x * e.base;
  }
  // the filter's envelope opens with its square, and closes by multiplying
  auto &f = v.env[2]; v.envBy = (v.envTo + v.envBy * 9) * .1f; float open = f.level * f.level * v.envBy, shut = 1; if (f.level < 0) { open = 0; shut = (f.level + 1) * (f.level + 1) * v.envBy; } f.base = 0; f.high = open;
  if ((blocks & 63) == (drifts ? 0 : 15)) { const float by = float(int(next(rnd) >> 16)) * 7e-8f; if (drifts) v.driftOf = by + 1; } v.drift = (v.driftOf + v.drift * 119) * 0.008333334f; v.cut = (v.cutTo + v.cut * 9) * .1f; v.gain = (v.gainTo + v.gain * 9) * .1f; v.bend = (v.bendTo + v.bend * 9) * .1f; v.touch = (v.touchTo + v.touch * 9) * .1f;
  for (size_t i = 0; i < 2; ++i) { v.glide[i] = float(uint32_t(v.freq[i] * v.drift)) * (float(p.osc[i].fine) * .001f + 1) * .0625f * v.bend; v.step[i] = uint32_t(v.glide[i] * v.pitch); }
  const int counted = v.count; { const float every = std::fma(-(float(p.noiseTrack) * .05f * (float(v.note) / 60)), 100.f, float(std::clamp(p.noiseEvery, 1, 127))); v.count = every < 1 ? 1 : int(every); } v.panTo = v.pan;
  for (auto &l : lfo_) l.depth = Depths[p.lfo[size_t(&l - &lfo_[0])].depth];
  move(v, p.touch, Depths[p.touchBy] * v.touch + 1, 0, true); move(v, p.wheel, wheel_ * Depths[p.wheelBy] + 1, 0, true); for (size_t i = 0; i < 2; ++i) move(v, p.lfo[i].target, lfo_[i].mul, lfo_[i].add, false);
  const int every = v.count; v.count = counted; const float leftTo = sine(uint32_t(v.panTo + 128)), rightTo = sine(uint32_t(v.panTo)), leftBy = (leftTo - v.left) * .015625f, rightBy = (rightTo - v.right) * .015625f;
  float cut = v.cut + (cutBase + f.high) * shut * ((1 - tracking) + tracking * (16 / float(Notes[120])) * float(v.step[0])) + f.base; cut = cut > 1 ? 1 : cut < .0015f ? .0015f : cut; v.pitch -= (v.pitch - v.pitchGoal) * v.pitchRate;
  const float a = v.env[0].level, b = v.env[1].level, n = v.env[3].level, dcA = mean_[v.word[0] >> 4], dcB = mean_[v.word[1] >> 4]; const uint32_t wa = v.word[0], wb = v.word[1], sa = v.step[0], sb = v.step[1]; uint32_t pa = v.phase[0], pb = v.phase[1]; const int8_t *const w = wave_.data();
  const bool thin = p.extra > 0; const float g2 = p.extra > 1 ? Thin[p.extra - 2] : cut; const int kind = p.filter; float lo = v.lo, band = v.band, lo2 = v.lo2, band2 = v.band2, left = v.left, right = v.right; const float gain = comp * v.gain;
  for (int i = 0; i < M1Block; ++i) {
    int x = 0, y = 0; for (int k = 0; k < 16; ++k) { pa += sa; pb += sb; x += w[wa & pa >> 15]; y += w[wb & pb >> 15]; }
    if (++v.count % every == 0) v.noise = (float(int(next(rnd) >> 21)) - 1024) * n; const float in = v.noise + a * (float(x) - dcA) + b * (float(y) - dcB);
    lo += cut * band; band += cut * ((in - lo) - q * band); lo += band * cut; band += cut * ((in - lo) - q * band); lo += band * cut; const float hi = (in - lo) - q * band; band += cut * hi; float u = kind == MfLow ? lo : kind == MfHigh ? hi : kind == MfBand ? band : hi + lo;
    if (thin) { lo2 += band2 * g2; band2 += g2 * ((u - lo2) - band2); lo2 += band2 * g2; band2 += g2 * ((u - lo2) - band2); lo2 += band2 * g2; const float h = (u - lo2) - band2; band2 += g2 * h; u = p.extra == 1 ? (kind == MfHigh ? h : kind == MfBand ? band2 : kind == MfLow ? lo2 : h + lo2) : p.extra < 9 ? lo2 : h; }
    left += leftBy; right += rightBy; const float l = left * gain * u, r = right * gain * u; sent[size_t(2 * i)] += l * sendNow; sent[size_t(2 * i + 1)] += r * sendNow; dry[size_t(2 * i)] += l * dryNow; dry[size_t(2 * i + 1)] += r * dryNow;
  }
  if (!std::isfinite(lo + band + lo2 + band2)) lo = band = lo2 = band2 = 0; v.lo = lo; v.band = band; v.lo2 = lo2; v.band2 = band2; v.left = left; v.right = right; v.phase = {pa, pb};
  if (!v.down && loud(index) < 1e-5f && std::fabs(lo) + std::fabs(band) + std::fabs(lo2) + std::fabs(band2) < .02f) v.on = false;
}

// ---- FX 1: sent in, added to what is dry
void Mask1Core::effect(int index) {
  const auto *s = Settings1[index]; const int kind = index >> 4; const auto wave = [&](uint32_t i) { return float(wave_[i & 511]) + 128; }; if (kind != effectWas) { if (kind == MeRing) chorusR = chorusL + 0x2000; effectWas = kind; }
  if (kind == MeChorus) {
    const float deep = float(s[0]) * 0.006666667f, fed = float(s[2]) * -0.007874016f, off = float(s[3]); const uint32_t right = uint32_t(float(s[1]) * 1.13f + 1); uint32_t a = chorusL + s[1], b = chorusR + right;
    const auto read = [&](const Line &l, float d) { const int k = int(d); const float f = d - float(k); return f * l.x[size_t((at - int(d + 1)) & 511)] + l.x[size_t((at - k) & 511)] * (1 - f); }; const auto shape = [&](uint32_t t) { const float f = float(t & 1023) * 0.0009765625f; return wave((t >> 10) + 1) * f + wave(t >> 10) * (1 - f); };
    for (size_t i = 0; i < 2 * M1Block; i += 2) { line[0].x[size_t(at)] = back[0] + sent[i]; line[1].x[size_t(at)] = back[1] + sent[i + 1]; chorusLong = (off + chorusLong * 1999) * .0005f; chorusDeep = (deep + chorusDeep * 1999) * .0005f; wet[i] = read(line[0], chorusLong + chorusDeep * shape(a)); wet[i + 1] = read(line[1], chorusLong + chorusDeep * shape(b)); back[0] = wet[i] * fed; back[1] = wet[i + 1] * fed; at = (at + 1) & 511; a += s[1]; b += right; }
    chorusL = a - s[1]; chorusR = b - right;
  } else if (kind == MeCrush) {
    const bool both = s[2] == 35 || s[2] == 80; const float top = s[0], gain = float(s[1]) * .1f, c = float(s[2]) * Per127, cube = c * c * c, e = held01(c, .02f, 1);
    for (size_t i = 0; i < 2 * M1Block; ++i) { const size_t k = i & 1; float x = sent[i]; if (x < -top && both) x = -top + (top + x) * (-top / x); else if (top < x) x = top + (x - top) * (top / x); x = -crush[k] + gain * x; crushV[k] += cube * x; crush[k] += crushV[k] + e * x; wet[i] = crush[k]; }
  } else if (kind == MeBits) {
    static constexpr int step[4] = {0, 1, 2, 1}; const int l = step[bitPhase >> 9 & 3] * (s[2] == 1) + s[0], r = step[(bitPhase + 256) >> 9 & 3] * (s[2] == 1) + s[0] + 1; bitPhase += s[1]; const float c = float(s[3]) * 0.003921569f;
    for (size_t i = 0; i < 2 * M1Block; i += 2) { if (++wait[0] > l) { wait[0] = 0; held[0] = sent[i]; } if (wait[1] + 1 > r) { wait[1] = 0; held[1] = sent[i + 1]; } else ++wait[1]; for (size_t k = 0; k < 2; ++k) { held2[k] += c * (held[k] - held2[k]); wet[i + k] = float(int(held2[k])); } }
  } else {
    const float deep = float(s[0]) * 0.003149606f; uint32_t t = bitPhase, a = chorusL, b = chorusR; const auto at64 = [&](uint32_t k) { const float f = float(k & 63) * .015625f; return (wave((k >> 6) + 1) * f + wave(k >> 6) * (1 - f)) * .00390625f; };
    for (size_t i = 0; i < 2 * M1Block; i += 2) { const float f = float(t & 255); const uint32_t by = uint32_t((wave((t >> 8) + 1) * f * .00390625f + wave(t >> 8) * (1 - f * .00390625f)) * deep); t += s[1]; a += s[2] + by; b += by + s[3]; wet[i] = at64(a) * sent[i]; wet[i + 1] = at64(b) * sent[i + 1]; } bitPhase = t; chorusL = a; chorusR = b;
  }
}
// ---- FX 2's distortion, all of the sound through it
void Mask1Core::dirt(int index) {
  const auto *s = Settings2[index]; const float top = s[0], gain = float(s[1]) * .1f, c = float(s[2]) * Per127, cube = c * c * c, e = held01(c, .02f, 1);
  for (size_t i = 0; i < 2 * M1Block; ++i) { const size_t k = i & 1; float x = wet[i]; if (x < -top) x = -top + (x + top) * (-top / x); else if (top < x) x = top + (x - top) * (top / x); x = -hard[k] + x * gain; hardV[k] += cube * x; hard[k] += hardV[k] + e * x; wet[i] = wet[i] * cleanNow + hard[k] * dirtNow; }
}
void Mask1Core::render(float *l, float *r) {
  dry.fill(0); sent.fill(0); wheel_ = (wheelTo + wheel_ * 9) * .1f; const float c = float(p.cutoff + 12) * Per127, rr = 1 - float(p.resonance) * 0.03225806f, s = 1.032258f - rr; fresh = false;
  if (!drifts) rnd = blocks * 2654435769u;   // (the check's)
  for (int k = 0; k < M1Voices; ++k) {
    auto &v = voices_[size_t(k)]; if (v.on) { v.pitchRate = float(p.pitchTime) * .025f; v.pitchRate *= v.pitchRate; voice(v, k); } if (k) continue;
    if (played) { turn(0); turn(1); } cutBase = (c * c * c + cutBase * 9) * .1f; comp = ((1 - s * s * s * .8f) * .0625f + comp * 9) * .1f;   // (after the first voice, as it does: the LFOs stand until a note has been played)
  }
  for (size_t i = 0; i < 2; ++i) if (const int t = p.lfo[i].target; t == MtEffect || t == MtDirt || t == MtDirtKind) move(voices_[0], t, lfo_[i].mul, 0, false);   // (its other voices ask for the same again, once the LFOs have turned)
  ++blocks;
  effect(effectNow); for (size_t i = 0; i < wet.size(); ++i) wet[i] += dry[i]; if (p.dirt >= 32 && p.dirt < 48) dirt(dirtKind - 32);
  for (size_t i = 0; i < wet.size(); ++i) { const size_t k = i & 1; const float x = wet[i], e = x - low[k]; lowV[k] += e * 4.5e-5f; low[k] += lowV[k] + e * .009f; last[k] = (last[k] + (x + low[k] * 1.5f) * 4) * .2f; (k ? r : l)[i >> 1] = last[k] * Full; }   // its own lift under 60 Hz
  for (auto *z : {&low, &lowV, &last, &crush, &crushV, &hard, &hardV}) for (float &x : *z) if (!std::isfinite(x) || std::fabs(x) < 1e-12f) x = 0;
}
} // namespace amalthea
