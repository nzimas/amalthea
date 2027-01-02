// SPDX-License-Identifier: GPL-3.0-or-later
// Luna without its effects (luna_fx.cpp): oscillators, logic, scales, sequences, the three channels. docs/LUNA.md says what of this is
// documented, what was read from the firmware and what is inferred (all that is analogue).
#include "luna_core.hpp"
namespace amalthea {
using vault_parts::exp2f_;
namespace {
constexpr double Clock = 200e6;            // the processor's, which the oscillators count
constexpr int Ticks = 20;                  // a CLOCK or SEQ gate: 20 ms, at a thousand a second
constexpr double Ringing = 5e-6;           // a loop of gates that never settles goes round this often (the chips': far faster, unheard either way)
constexpr float Tau = 6.2831853f, TiltHz = 700, TiltDb = 12, BlockHz = 8, Volts = 1365;   // (Volts: three channels at their fullest fill the converter)
constexpr uint32_t Sources = 0xff;         // OSC 1 .. 5, PAD 1 .. 3: the outputs no gate makes
uint32_t noteMilli(int i) {                // 85 notes from A0; past them the instrument reads on, into its scale of nine
  i = std::max(0, i); return uint32_t(std::lround(i < 85 ? 27500. * std::pow(2., i / 12.) : 55000. * std::pow(2., (i - 85) / 9.)));
}
int wideRaw(int knob, int range) { return (std::clamp(knob, 0, LunaKnob) * 10 + 4000) << 3 * std::clamp(range, 0, 2); }
float knobDb(float db) { return std::pow(10.f, db / 20); }
}
uint32_t lunaOscMilli(int p, int scale, int root) {
  static const int seven[2][7] = {{0, 2, 4, 5, 7, 9, 11}, {0, 2, 3, 5, 7, 8, 10}}, five[2][5] = {{0, 2, 4, 7, 9}, {0, 3, 5, 7, 10}};
  p = std::max(0, p); root = std::clamp(root, 0, 11); const int r = root < 7 ? root + 12 : root;
  const auto equal = [&](int span, int k) { return uint32_t(std::lround(55000. * std::pow(2., double(p * span >> 12) / k)) * std::pow(2., (root < 7 ? root : root - 12) / 12.)); };
  switch (scale) {
    case LsEdo12: return noteMilli(r + (p * 37 >> 12));
    case LsMajor: case LsMinor: { const int d = p * 22 >> 12; return noteMilli(r + d / 7 * 12 + seven[scale - LsMajor][d % 7]); }
    case LsMajor5: case LsMinor5: { const int d = p * 16 >> 12; return noteMilli(r + d / 5 * 12 + five[scale - LsMajor5][d % 5]); }
    case LsEdo7: return equal(22, 7);
    case LsEdo9: return equal(28, 9);
    case LsEdo15: return equal(46, 15);
    case LsEdo17: return equal(52, 17);
    default: return uint32_t(55000. * std::pow(2., 3. * p / 4095));
  }
}
uint32_t lunaWideMilli(int knob, int range) { return uint32_t(wideRaw(knob, range)) * 5u / 8u; }
int lunaLocked(int knob) { return std::clamp(knob, 0, LunaKnob) * LunaLocks >> 12; }
float lunaLockSixteenths(int place) { static const float w[LunaLocks] = {32, 16, 8, 4, 3, 2, 4 / 3.f, 1, .5f}; return w[size_t(std::clamp(place, 0, LunaLocks - 1))]; }
const char *lunaLockName(int place) { static const char *const w[LunaLocks] = {"2 BARS", "1 BAR", "1/2", "1/4", "3/16", "1/8", "1/8 T", "1/16", "1/32"}; return w[size_t(std::clamp(place, 0, LunaLocks - 1))]; }

LunaCore::LunaCore(float r) : rate(r), dt(.5 / double(r)), tickEvery(std::max(1, int(r / 1000))) { clear(); }

void LunaCore::clear() {
  fx.clear(); out = source = clocks = 0; osc = {}; bin = ring = sr1 = sr2 = 0; restless = -1; touched = {}; key = -1; keyDown = false; knob = {}; cv = at = seqPulse = {}; cvHigh = {}; first = {{true, true}};
  clockPulse = 0; music = -1; quarter = -1; edge = {}; ac = lowPart = env = lp1 = lp2 = {}; struck = gateNow = inside = {}; for (auto &h : half) h.clear(); dac = {}; adcPole = dacPole = dcWet = 0; adcPhase = 0; inCount = 0;
  late.fill(int16_t(LunaFxRest)); held = LunaFxRest; lateIn = LunaFxLate; lateOut = 0; ticks = 0; glow = {}; loud = 0;
  set(s, true); settle(0); for (size_t k = 0; k < 3; ++k) { const int o = s.from[LiMix1 + k]; mixLast[k] = uint8_t(out >> (o < 0 ? LoOsc3 + int(k) : o) & 1); ac[k] = float(mixLast[k]) - .5f; } edge = {};
}

void LunaCore::set(const LunaSettings &q, bool now) {
  s = q; for (auto &f : s.from) if (f >= LunaOuts) f = -1; for (int &a : at) a = std::min(a, LunaSteps - 1);
  for (size_t k = 0; k < 3; ++k) {
    const float db = (2 * s.tilt[k] - 1) * TiltDb, pan = s.pan[k] * 1.5707963f;
    gainLow[k].to = s.volume[k] * knobDb(-db); gainHigh[k].to = s.volume[k] * knobDb(db); panL[k].to = 1.4142136f * std::cos(pan); panR[k].to = 1.4142136f * std::sin(pan);
    rel[k] = 1 - std::exp(-float(dt) / (.0025f * std::pow(400.f, s.release[k])));
    if (now) for (Glide *g : {&gainLow[k], &gainHigh[k], &panL[k], &panR[k]}) g->x = g->to;
  }
  mix.to = s.mix; if (now) mix.x = mix.to;
  retune();
}
void LunaCore::note(int k, bool down) { if (down) { key = k; keyDown = true; } else if (k == key) keyDown = false; }

// How long each half of a turn lasts. The counters' own loop: 64 (N + 1) ticks a half, and 2 and 7 more.
void LunaCore::retune() {
  for (int k = 0; k < 5; ++k) {
    auto &o = osc[size_t(k)];
    if (lockedTo(k)) { o.nextUp = o.nextDown = .5 * double(lunaLockSixteenths(lunaLocked(s.osc[size_t(k)]))) * 15 / double(tempo); continue; }
    const double n = std::floor(k < 2 ? 1.5625e9 / std::max(1u, milli[size_t(k)]) : 2.5e9 / wideRaw(s.osc[size_t(k)], s.range[size_t(k - 2)]));
    o.nextUp = (64 * (n + 1) + 2) / Clock; o.nextDown = (64 * (n + 1) + 7) / Clock;
  }
}
void LunaCore::advance(int k) { auto &a = at[size_t(k)]; a = a + 1 >= std::clamp<int>(s.steps[size_t(k)], 1, LunaSteps) ? 0 : a + 1; }

void LunaCore::beat(double sixteenth, float bpm) {
  const bool begun = music < 0 && sixteenth >= 0; music = sixteenth; if (bpm != tempo) { tempo = std::clamp(bpm, 20.f, 400.f); retune(); }
  if (begun) { at = {}; first = {{true, true}}; quarter = -1; }
  if (music < 0) { quarter = -1; return; }
  const long long q = (long long)(music / 4 + 1e-5);   // (a sequence with a clock of its own in CV leaves the quarters alone: the instrument has no clock until one is sent to it, we always have)
  if (q != quarter) { quarter = q; clockPulse = Ticks; for (int k = 0; k < 2; ++k) if (s.pitchFrom[size_t(k)] == LpSeq && s.cvTo[size_t(k)] != LcSeq) { if (first[size_t(k)]) first[size_t(k)] = false; else advance(k); seqPulse[size_t(k)] = Ticks; } }
  bool moved = false;
  for (int k = 2; k < 5; ++k) if (lockedTo(k)) {   // ours: where such an oscillator is in its turn is the music's to say
    auto &o = osc[size_t(k)]; const double turn = .5 * double(lunaLockSixteenths(lunaLocked(s.osc[size_t(k)]))), n = std::floor((music + 1e-4) / turn); const bool high = std::fmod(n, 2.) < .5;
    o.left = std::max(1e-7, ((n + 1) * turn - music) * 15 / double(tempo)); o.up = o.nextUp; o.down = o.nextDown; if (high != o.high) { o.high = high; moved = true; }
  }
  if (moved) settle(0);
}

// A knob as the instrument follows it: held while it only trembles, let go when it has moved.
int LunaCore::smooth(int k, int v) {
  auto &q = knob[size_t(k)]; const int was = q.value, d = std::abs(v - was); q.was[size_t(q.slot)] = d; q.slot = (q.slot + 1) & 7; int sum = 0; for (int x : q.was) sum += x; const int mean = sum >> 3;
  if (q.mode == 1) { v = was; if (mean > 6) { q.mode = 2; q.calm = 0; } }
  else if (q.mode == 2) { if (d > 6) v = (was * 0x2d3 + v * 0xd2c) >> 12; else { q.mode = 0; q.calm = 0; } }
  else if (mean <= 6) { if (++q.calm >= 16) { q.mode = 1; q.calm = 0; } }
  else q.calm = 0;
  return q.value = v;
}

// A thousand times a second: what the processor does between samples.
void LunaCore::control() {
  for (int k = 0; k < 2; ++k) {
    const size_t i = size_t(k); cv[i] = level(LiCv1 + k) ? LunaKnob : 0; const bool high = cv[i] > 1600;
    if (s.cvTo[i] == LcSeq && high && !cvHigh[i]) { if (first[i]) first[i] = false; else advance(k); seqPulse[i] = Ticks; }
    cvHigh[i] = high;
    const int p = smooth(k, s.osc[i] + (s.cvTo[i] == LcPitch ? int(float(cv[i]) * 1.118f) : 0));
    if (s.pitchFrom[i] == LpNote) { if (key >= 0) milli[i] = noteMilli(std::clamp(key - 21, 0, 72)); }
    else milli[i] = lunaOscMilli(s.pitchFrom[i] == LpSeq ? s.step[i][size_t(at[i])] : p, s.scale, s.root);
  }
  retune();
  source = 0;
  for (size_t k = 0; k < 3; ++k) {
    const bool pad = s.padFrom[k] == LtTouch ? touched[k] : s.padFrom[k] == LtClock ? clockPulse > 0 : keyDown; if (pad) source |= 1u << (LoPad1 + int(k));
    switch (s.lpgFrom[k]) { case LgPad: inside[k] = pad; break; case LgDrone: inside[k] = true; break; case LgSeq1: inside[k] = seqPulse[0] > 0; break; case LgSeq2: inside[k] = seqPulse[1] > 0; break; case LgClock: inside[k] = clockPulse > 0; break; case LgNote: inside[k] = keyDown; break; default: inside[k] = false; }
  }
  settle(0);
  if (clockPulse) --clockPulse; for (int &p : seqPulse) if (p) --p;
  for (size_t o = 0; o < glow.size(); ++o) glow[o] += (float(out >> o & 1) - glow[o]) * .04f;
}

uint32_t LunaCore::gates() {
  uint32_t o = out & Sources; const auto put = [&](int which, bool v) { if (v) o |= 1u << which; };
  put(LoNot1, !level(LiNot1)); put(LoNot2, !level(LiNot2)); put(LoXor1, level(LiXor1A) != level(LiXor1B)); put(LoXor2, level(LiXor2A) != level(LiXor2B)); put(LoAnd1, level(LiAnd1A) && level(LiAnd1B)); put(LoAnd2, level(LiAnd2A) && level(LiAnd2B));
  const uint32_t before = clocks; const auto rises = [&](int in) { const uint32_t bit = 1u << in; const bool v = level(in); clocks = v ? clocks | bit : clocks & ~bit; return v && !(before & bit); };   // (every one of these inputs is among the first 32)
  const bool bc = rises(LiBinClock), br = rises(LiBinReset), rc = rises(LiRingClock), rr = rises(LiRingReset), ac_ = rises(LiSr1Clock), ar = rises(LiSr1Reset), dc_ = rises(LiSr2Clock), dr = rises(LiSr2Reset);
  if (bc) bin = (bin + 1) & 15; if (br) bin = 0; if (rc) ring = ring >= 4 ? 0 : ring + 1; if (rr) ring = 0;
  if (ac_) sr1 = (sr1 << 1 | int(level(LiSr1Data))) & 15; if (ar) sr1 = 0; if (dc_) sr2 = (sr2 << 1 | int(level(LiSr2Data))) & 15; if (dr) sr2 = 0;
  o |= uint32_t(bin) << LoBin | 1u << (LoRing + ring) | uint32_t(sr1) << LoSr1 | uint32_t(sr2) << LoSr2;
  put(LoMux, level(LiMuxD0 + (level(LiMuxS0) ? 1 : 0) + (level(LiMuxS1) ? 2 : 0)));
  return o;
}
void LunaCore::settle(float ago) {
  uint32_t given = source; for (int k = 0; k < 5; ++k) if (osc[size_t(k)].high) given |= 1u << (LoOsc1 + k);
  out = (out & ~Sources) | given; const bool loose = restless >= 0; bool calm = false;
  for (int n = loose ? 1 : 24; n > 0 && !calm; --n) { const uint32_t next = gates(); calm = next == out; out = next; }
  restless = calm ? -1 : Ringing;
  for (size_t k = 0; k < 3; ++k) {
    const int m = s.from[LiMix1 + k]; const uint8_t v = uint8_t(out >> (m < 0 ? LoOsc3 + int(k) : m) & 1); if (v != mixLast[k]) { edge[k].jump(v ? 1.f : -1.f, ago); mixLast[k] = v; }
    const bool g = s.from[LiLpg1 + k] >= 0 ? level(LiLpg1 + int(k)) : inside[k]; if (g && !gateNow[k]) struck[k] = true; gateNow[k] = g;
  }
}
void LunaCore::go(double seconds) {
  for (;;) {
    double next = restless >= 0 ? restless : 1e9; for (auto &o : osc) next = std::min(next, o.left);
    if (next > seconds) { for (auto &o : osc) o.left -= seconds; if (restless >= 0) restless -= seconds; return; }
    next = std::max(next, 0.); seconds -= next; if (restless >= 0) restless = std::max(0., restless - next);
    for (auto &o : osc) { o.left -= next; if (o.left <= 1e-12) { o.high = !o.high; if (o.high) { o.up = o.nextUp; o.down = o.nextDown; } o.left += o.high ? o.up : o.down; if (o.left <= 1e-7) o.left = 1e-7; } }
    settle(float(seconds / dt));
  }
}

void LunaCore::render(float *l, float *r, int n) {
  const float h = float(dt), block = Tau * BlockHz * h, tilt = 1 - std::exp(-Tau * TiltHz * h), attack = 1 - std::exp(-h / .0012f), wayIn = 1 - std::exp(-Tau * 12000 / rate), dcWay = Tau * 5 / rate; const double perSample = LunaFxRate / double(rate);
  for (int i = 0; i < n; ++i) {
    if (--ticks <= 0) { ticks = tickEvery; control(); }
    std::array<float, 3> open, gl, gh, pl, pr;
    for (size_t k = 0; k < 3; ++k) { const float w = Tau * h * std::min(18000.f, 30 * exp2f_(env[k] * 9.3f)); open[k] = w / (1 + w); gl[k] = gainLow[k].next(); gh[k] = gainHigh[k].next(); pl[k] = panL[k].next(); pr[k] = panR[k].next(); }
    float a[2]{}, b[2]{}, m[2]{};
    for (int t = 0; t < 2; ++t) {
      go(dt);
      for (size_t k = 0; k < 3; ++k) {
        float x = edge[k].next(float(mixLast[k]) - .5f); ac[k] += (x - ac[k]) * block; x -= ac[k]; lowPart[k] += (x - lowPart[k]) * tilt;
        // the gate: a light that comes on at once and a resistor that forgets slowly, turning the level and the corner together
        bool lit = gateNow[k]; if (s.trigger[k]) { lit = struck[k]; if (env[k] > .93f) struck[k] = false; } else struck[k] = false;
        env[k] += lit ? (1 - env[k]) * attack : -env[k] * rel[k]; if (env[k] < 1e-6f) { env[k] = 0; lp1[k] = lp2[k] = 0; continue; }
        const float y = lowPart[k] * gl[k] + (x - lowPart[k]) * gh[k]; lp1[k] += (y - lp1[k]) * open[k]; lp2[k] += (lp1[k] - lp2[k]) * open[k]; const float o = lp2[k] * env[k]; a[t] += o * pl[k]; b[t] += o * pr[k]; m[t] += o;
      }
    }
    const float dryL = half[0].put(a[0], a[1]), dryR = half[1].put(b[0], b[1]), send = half[2].put(m[0], m[1]);
    // twelve bits at 33,333 a second, six thousandths late, and back
    const float was = adcPole; adcPole += (send - adcPole) * wayIn; adcPhase += perSample;
    while (adcPhase >= 1) {
      adcPhase -= 1; const float ago = float(adcPhase / perSample), x = adcPole - (adcPole - was) * std::min(1.f, ago);
      late[lateIn++ & 255] = int16_t(fx.run(std::clamp(2048 + int(std::lround(x * Volts)), 0, 4095)));
      if (++inCount >= LunaFxBlock) { inCount = 0; for (int q = 0; q < 2; ++q) { int c[2] = {s.ctl[size_t(q)][0], s.ctl[size_t(q)][1]}; for (size_t k = 0; k < 2; ++k) if (s.cvTo[k] >= LcCtl1A && (s.cvTo[k] - LcCtl1A) / 2 == q) c[(s.cvTo[k] - LcCtl1A) & 1] = cv[k]; fx.set(q, s.effect[size_t(q)], c[0], c[1], s.wet[size_t(q)]); } }
      const float v = float(late[lateOut++ & 255]); dac.jump(v - held, std::min(1.f, ago)); held = v;
    }
    const float stepped = (dac.next(held) - LunaFxRest) * (2.5f / Volts); dacPole += (stepped - dacPole) * wayIn; dcWet += (dacPole - dcWet) * dcWay;
    const float w = mix.next(), wet = (dacPole - dcWet) * w; l[i] = .62f * (dryL * (1 - w) + wet); r[i] = .62f * (dryR * (1 - w) + wet);
    loud = std::max(loud * .9997f, std::max(std::fabs(l[i]), std::fabs(r[i])));
  }
}
} // namespace amalthea
