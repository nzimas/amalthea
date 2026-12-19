// KNOSSOS's voice (knossos.hpp, docs/KNOSSOS.md). Volts are fifths: 1 is 5 V, so an envelope's 8 V is 1.6 and a sequencer's
// +-5 V +-1. Pitches, envelopes, sequencers and cables run at 44.1 kHz, the audio path at twice that; the mixer's
// saturation and the folder are smoothed further by the integral of their curves (ADAA).
#include "knossos.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
namespace amalthea {
namespace {
constexpr float Rate = 44100;
constexpr float EgVolts = 1.6f, High = .3f;   // (an input reads high from 1.5 V)

// ---- a curve with its integral: lines between points, the integral exactly theirs
struct Curve {
  static constexpr int N = 4096;
  float lo = -24, step = 48.f / N, inv = N / 48.f;
  std::array<float, N + 1> f{};
  std::array<double, N + 1> i{};
  void integrate() { i[0] = 0;for (int k = 0; k < N; ++k) i[size_t(k + 1)] = i[size_t(k)] + .5 * step * (double(f[size_t(k)]) + f[size_t(k + 1)]); }
  float at(float x) const { const float p = std::clamp((x - lo) * inv, 0.f, float(N) - .001f);const int k = int(p);const float t = p - float(k);return f[size_t(k)] + (f[size_t(k + 1)] - f[size_t(k)]) * t; }
  double sum(float x) const {
    const float p = std::clamp((x - lo) * inv, 0.f, float(N) - .001f);const int k = int(p);const double t = p - float(k);
    return i[size_t(k)] + step * (f[size_t(k)] * t + .5 * (double(f[size_t(k + 1)]) - f[size_t(k)]) * t * t);
  }
};
struct Shaper {   // the mean of the curve between this sample and the last
  float x = 0;double s = 0;
  float run(const Curve &c, float in) {
    in = std::clamp(in, -23.9f, 23.9f);
    const double now = c.sum(in);const float d = in - x;
    const float y = std::fabs(d) < 1e-3f ? c.at((in + x) * .5f) : float((now - s) / d);
    x = in;s = now;return y;
  }
};

// The folder's curve, from owners' oscilloscope traces of the instrument: straight for a small signal; a crest at .6 of
// the plateaus; down in treads (the first fold), through zero (where the fundamental all but vanishes) and on to the
// other polarity's plateau, flat, drooping a little where the gain is greatest. FOLD is the gain into it, BIAS the
// offset before that gain. The smoothing takes the corners off the treads, as the circuit's is said to.
float rawFold(float x) {
  static const float px[] = {0, .45f, .95f, 1.3f, 1.75f, 2.1f, 2.6f, 3.0f, 3.5f, 3.9f, 4.6f, 5.6f, 7.5f, 11, 15, 19, 24};
  static const float py[] = {0, .44f, .64f, .52f, .34f, .31f, .02f, -.05f, -.34f, -.40f, -.80f, -.96f, -1, -.97f, -.88f, -.94f, -.95f};
  constexpr int n = int(sizeof px / sizeof *px);
  const float a = std::fabs(x), sign = x < 0 ? -1.f : 1.f;
  if (a >= px[n - 1]) return sign * py[n - 1];
  int k = 0;while (k < n - 2 && a >= px[k + 1]) ++k;
  auto slope = [&](int j) { return j == 0 ? 1.f : j == n - 1 ? 0.f : (py[j + 1] - py[j - 1]) / (px[j + 1] - px[j - 1]); };
  const float h = px[k + 1] - px[k], t = (a - px[k]) / h, t2 = t * t, t3 = t2 * t;
  return sign * ((2 * t3 - 3 * t2 + 1) * py[k] + (t3 - 2 * t2 + t) * h * slope(k) + (3 * t2 - 2 * t3) * py[k + 1] + (t3 - t2) * h * slope(k + 1));
}
struct Tables {
  Curve fold, sat;
  std::array<float, 1025> sine{};
  std::array<float, 513> exp{};
  Tables() {
    for (int k = 0; k <= Curve::N; ++k) {
      const float x = fold.lo + fold.step * float(k);
      float y = 0, w = 0;for (int j = -8; j <= 8; ++j) { const float g = std::exp(-float(j * j) / 18.f);y += g * rawFold(x + float(j) * .012f);w += g; }
      fold.f[size_t(k)] = y / w;
      // the mixer: straight to about .6, then round; a shade lopsided (the second harmonic owners measure 38 dB down)
      const float z = x + .025f, u = std::pow(std::fabs(z), 2.6f);
      sat.f[size_t(k)] = z / std::pow(1 + u, 1 / 2.6f) - .025f;
    }
    fold.integrate();sat.integrate();
    for (int k = 0; k <= 1024; ++k) sine[size_t(k)] = float(std::sin(2 * M_PI * k / 1024));
    for (int k = 0; k <= 512; ++k) exp[size_t(k)] = float(std::exp2(k / 512.));
  }
};
const Tables &tables() { static const Tables t;return t; }
float exp2f_(const Tables &t, float x) {   // within a hundredth of a cent
  x = std::clamp(x, -30.f, 30.f);const float fl = std::floor(x);const float p = (x - fl) * 512;const int k = int(p);
  return std::ldexp(t.exp[size_t(k)] + (t.exp[size_t(k + 1)] - t.exp[size_t(k)]) * (p - float(k)), int(fl));
}
struct Edge { bool was = false;bool rise(float v) { const bool now = was ? v > High * .6f : v > High;const bool r = now && !was;was = now;return r; } };
struct Rng { uint32_t s = 1;uint32_t next() { s ^= s << 13;s ^= s >> 17;s ^= s << 5;return s; }float u() { return float(next() >> 8) / 16777216.f; }float b() { return u() * 2 - 1; } };
struct DcBlock { float x = 0, y = 0;float run(float in, float r) { y = in - x + r * y;x = in;return y; } };
// down to 44.1 kHz: a halfband FIR of 31 taps
struct Half {
  std::array<float, 32> z{};int at = 0;
  void put(float v) { z[size_t(at)] = v;at = at + 1 & 31; }
  float get() const {
    static const std::array<float, 8> h = [] { std::array<float, 8> c{};float sum = 0;
      for (int k = 0; k < 8; ++k) { const float m = float(2 * k + 1);c[size_t(k)] = float(std::sin(M_PI * m / 2) / (M_PI * m)) * (.42f + .5f * std::cos(float(M_PI) * m / 16) + .08f * std::cos(2 * float(M_PI) * m / 16));sum += 2 * c[size_t(k)]; }
      for (auto &v : c) v *= .5f / sum;return c; }();
    const int mid = at + 16;   // (the newest is at - 1; fifteen either side)
    float y = .5f * z[size_t(mid & 31)];
    for (int k = 0; k < 8; ++k) y += h[size_t(k)] * (z[size_t(mid + 2 * k + 1 & 31)] + z[size_t(mid - 2 * k - 1 & 31)]);
    return y;
  }
};
// the mixer's knobs: one oscillator reaches the saturation at noon, two at about nine o'clock; beyond noon they overdrive
float level(float v) { return 1.7f * v + (v > .5f ? 9 * (v - .5f) * (v - .5f) : 0.f); }
float snapKey(float note, int root, uint16_t mask) {
  if (!(mask & 4095)) return note;
  const int n = int(std::floor(note + .5f));
  for (int d = 0; d < 12; ++d) {
    const bool up = note >= float(n);
    for (int k = 0; k < 2; ++k) { const int c = n + ((k == 0) == up ? d : -d);if (mask >> (((c - root) % 12 + 12) % 12) & 1) return float(c); }
  }
  return note;
}
} // namespace
void knossosWarm() { tables(); }
float knossosFoldCurve(float x) { return tables().fold.at(x); }

struct KnossosVoice::Impl {
  Rng rng, hiss;
  std::array<float, KnossosKnobs> k{};bool fresh = true;
  // the sequencers
  KnossosSeq seq{};uint32_t stamp = 0;
  int pos[2] = {-1, -1};bool chained = false;
  float held[2] = {0, 0};             // the voltage of each play head's last lit bit
  int pulse[2] = {0, 0};
  long long tick = -1;double freeAt = 1, stepWas = 0;bool clockHigh = false;
  Edge eClock[2], eFlip[2], eTrigger, eReset, eEg2, eSync;
  uint32_t pressTrigger = 0, pressReset = 0;bool pressKnown = false;
  // the voice
  float eg[2] = {0, 0}, peak[2] = {0, 0};int rise[2] = {0, 0};
  double ph1 = 0, ph2 = .25;
  float drift = 0, driftTo = 0;int driftIn = 0;
  Shaper mixSat, folder, outSat[2];
  float s1 = 0, s2 = 0, n1 = 0, n2 = 0, vcwOut = 0, vcfOut = 0;
  DcBlock dcFold, dcOut[2];
  Half half[2];
  float jack[KnossosOuts] = {};
  KnossosView view{};

  // ---- the sequencers: where a head stands (chained: both strips end to end, LENGTH 1 then LENGTH 2)
  static int span(const KnossosPatch &p, int s) { return p.choice(KnChain) ? p.length(0) + p.length(1) : p.length(s); }
  static void place(const KnossosPatch &p, int s, int at, int &strip, int &bit) {
    if (!p.choice(KnChain)) { strip = s;bit = at;return; }
    strip = at >= p.length(0);bit = strip ? at - p.length(0) : at;
  }
  int playAt(const KnossosPatch &p, int s) const { const int n = span(p, s), o = p.choice(KnChain) && s == 1 ? p.choice(KnOffset) : 0;return (std::max(0, pos[s]) + o) % n; }
  int writeAt(const KnossosPatch &p, int s) const { return (playAt(p, s) + p.choice(KnWrite1 + s)) % span(p, s); }
  void flip(const KnossosPatch &p, int s) {
    int st, b;place(p, s, writeAt(p, s), st, b);
    seq.bits[size_t(st)] ^= uint8_t(1 << b);
    if (seq.on(st, b)) seq.cv[size_t(st)][size_t(b)] = rng.b();   // (a bit turned on draws a new voltage)
  }
  // One clock: the heads move on, CORRUPT rolls under the write head, the play head's bit fires or not.
  bool step(const KnossosPatch &p, int s) {
    pos[s] = (pos[s] + 1) % span(p, s);
    if (!(p.choice(KnChain) && s == 1)) {   // (chained, the two share their bits: the first head writes)
      int st, b;place(p, s, writeAt(p, s), st, b);
      const float c = k[size_t(KnCorrupt1 + st)];
      const float note = .5f * c, turn = c > .5f ? c - .5f : 0.f;   // 25% at noon, 50% at the end; bits from noon, 50% at the end
      if (rng.u() < note && seq.on(st, b)) seq.cv[size_t(st)][size_t(b)] = rng.b();
      if (rng.u() < turn) { seq.bits[size_t(st)] ^= uint8_t(1 << b);if (seq.on(st, b)) seq.cv[size_t(st)][size_t(b)] = rng.b(); }
    }
    int st, b;place(p, s, playAt(p, s), st, b);
    if (!seq.on(st, b)) return false;
    held[s] = seq.cv[size_t(st)][size_t(b)];pulse[s] = int(Rate * .004f);
    return true;
  }
  void fire(int e, float vel) { if (vel > .02f) { peak[e] = std::min(1.f, vel);rise[e] = 12; } }

  void render(const KnossosPatch &p, const KnossosCtx &ctx, float *out, int n) {
    const Tables &t = tables();
    if (p.stamp != stamp) { seq = p.seq;stamp = p.stamp; }
    // the knobs where they go this block: the MOD MATRIX's macros and the stick over them
    std::array<float, KnossosKnobs> to{};
    for (int i = 0; i < KnossosKnobs; ++i) {
      const int m = knossosMacroOf(i);
      to[size_t(i)] = std::clamp(p.v[size_t(i)] + (m >= 0 ? ctx.macro[size_t(m)] * (i == KnMod ? .5f : 1.f) : 0.f), 0.f, 1.f);
    }
    if (ctx.stick.on) {
      to[KnBlend] = std::clamp(to[KnBlend] + ctx.stick.x * .5f, 0.f, 1.f);
      to[KnFold] = std::clamp(to[KnFold] + ctx.stick.y * .5f, 0.f, 1.f);to[KnCut] = std::clamp(to[KnCut] + ctx.stick.y * .4f, 0.f, 1.f);
    }
    if (fresh) { k = to;fresh = false; }
    if (!pressKnown) { pressTrigger = ctx.press.trigger;pressReset = ctx.press.reset;pressKnown = true; }
    const bool handTrigger = ctx.press.trigger != pressTrigger, handReset = ctx.press.reset != pressReset;
    pressTrigger = ctx.press.trigger;pressReset = ctx.press.reset;
    if (handReset) pos[0] = pos[1] = -1;
    if (handTrigger) { fire(0, 1);fire(1, 1); }
    const bool chain = p.choice(KnChain);
    if (chain != chained) { chained = chain;for (int s = 0; s < 2; ++s) if (pos[s] >= 0) pos[s] %= span(p, s);if (chain) pos[1] = pos[0]; }   // (in phase, no beat missed)

    const int q = p.choice(KnQtz), order = p.choice(KnOrder);
    const bool key = q == 0, sync = p.choice(KnSync) != 0;
    const bool qtz1 = p.v[KnVcoSeq] > .995f, qtz2 = p.v[KnModSeq] > .995f;
    const uint16_t own = key ? 0 : knossosScale(q);
    const double beats = knossosStepBeats(p.v[KnTempo]), perSample = ctx.tempo / (60. * Rate);
    if (sync && beats != stepWas) { if (stepWas > 0 && tick >= 0) tick = (long long)(std::floor(ctx.beat / beats + 1e-9));stepWas = beats; }
    const double freeStep = knossosFreeHz(p.v[KnTempo]) / Rate;
    float decay[2];for (int e = 0; e < 2; ++e) { const float m = ctx.macro[7];decay[e] = std::exp(-1.f / (Rate * knossosDecay(std::clamp(p.v[size_t(KnEg1 + e)] + m * .5f, 0.f, 1.f)))); }
    auto patched = [&](int in) { return p.cable[size_t(in)] >= 0; };
    auto input = [&](int in) { return jack[size_t(p.cable[size_t(in)])]; };
    float loud = 0;
    constexpr float Slew = .0045f;   // (a knob's smoothing: 5 ms)

    for (int f = 0; f < n; ++f) {
      for (int i = 0; i < KnossosKnobs; ++i) k[size_t(i)] += (to[size_t(i)] - k[size_t(i)]) * Slew;
      // ---- the clocks and the sequencers
      bool hit[2] = {false, false};
      if (ctx.running) {
        bool clock = false;
        if (sync) {
          const double at = (ctx.beat + perSample * f) / beats;const long long now = (long long)(std::floor(at + 1e-9));
          clock = now != tick;tick = now;clockHigh = at - std::floor(at) < .5;
        } else { freeAt += freeStep;if (freeAt >= 1) { freeAt -= std::floor(freeAt);clock = true; }clockHigh = freeAt < .5;tick = -1; }
        jack[KjClock] = clockHigh ? 1.f : 0.f;
        if (patched(KiReset) && eReset.rise(input(KiReset))) pos[0] = pos[1] = -1;
        for (int s = 0; s < 2; ++s) if (patched(KiFlip1 + 2 * s) && eFlip[s].rise(input(KiFlip1 + 2 * s))) flip(p, s);
        const bool c1 = patched(KiClock1) ? eClock[0].rise(input(KiClock1)) : clock;
        const bool c2 = patched(KiClock2) ? eClock[1].rise(input(KiClock2)) : c1;
        if (c1) hit[0] = step(p, 0);
        if (c2) hit[1] = step(p, 1);
      } else jack[KjClock] = 0;
      for (int s = 0; s < 2; ++s) { jack[s ? KjTrig2 : KjTrig1] = pulse[s] > 0 ? 1.f : 0.f;if (pulse[s] > 0) --pulse[s]; }
      if (hit[0] || hit[1]) {   // EG TRIG MIX: each sequencer's share is its velocity; together they add up
        const float vel = (hit[0] ? 1 - k[KnTrig] : 0.f) + (hit[1] ? k[KnTrig] : 0.f);
        fire(0, vel);if (!patched(KiEg2)) fire(1, vel);
      }
      if (patched(KiTrigger) && eTrigger.rise(input(KiTrigger))) { fire(0, 1);if (!patched(KiEg2)) fire(1, 1); }
      if (patched(KiEg2) && eEg2.rise(input(KiEg2))) fire(1, 1);
      for (int e = 0; e < 2; ++e) {   // up at once (a quarter of a millisecond), then a plain exponential down
        if (rise[e] > 0) { eg[e] += (peak[e] - eg[e]) * .35f;if (--rise[e] == 0) eg[e] = peak[e]; }
        else eg[e] = eg[e] * decay[e] + 1e-20f;
        jack[KjEg1 + e] = eg[e] * EgVolts;
      }
      // ---- the pitches
      if (--driftIn < 0) { driftIn = int(Rate * .4f);driftTo = rng.b() * .02f; }
      drift += (driftTo - drift) * .00004f;
      if (hit[0] || hit[1] || !(f & 15)) {   // the knobs' notes and the quantizer: every sixteenth sample, and on a step
        const float tr = std::floor(ctx.transpose + .5f), fine = ctx.transpose - tr;
        note1 = 11.623f + 97.61f * k[KnVco] + tr;                                         // 16 Hz .. 4.49 kHz, C4 at noon
        note2 = -41.366f + 12 * k[KnMod] * (5.76f + 4.94f * k[KnMod]) + tr;             // .75 Hz .. 1.25 kHz, 13 Hz at noon
        if (key) { note1 = snapKey(note1, ctx.root, ctx.scaleMask);if (qtz2) note2 = snapKey(note2, ctx.root, ctx.scaleMask); }
        for (int s = 0; s < 2; ++s) {
          const float r = k[size_t(KnRange1 + s)], volts = held[s] * 5 * r * (.4f + .6f * r);   // (nine o'clock: about an octave in all)
          const float b = s ? note2 : note1;
          cv[s] = key ? (snapKey(b + 12 * volts, ctx.root, ctx.scaleMask) - (s && !qtz2 ? snapKey(b, ctx.root, ctx.scaleMask) : b)) / 12 : q == 1 ? volts : snapKey(12 * volts, 0, own) / 12;
        }
        jack[KjCv1] = cv[0] / 5;jack[KjCv2] = cv[1] / 5;
        note1 += fine;note2 += fine;
      }
      const float pitch1 = (note1 - 69) / 12 + (k[KnVcoEg] - .5f) * 16 * eg[0] + cv[0] * (qtz1 ? 1.f : k[KnVcoSeq]) + (patched(KiVco) ? 5 * input(KiVco) : 0.f) + drift / 12;
      const float pitch2 = (note2 - 69) / 12 + (k[KnModEg] - .5f) * 16 * eg[0] + cv[1] * (qtz2 ? 1.f : k[KnModSeq]) + (patched(KiMod) ? 5 * input(KiMod) : 0.f) - drift / 12;
      const float hz1 = std::min(440 * exp2f_(t, pitch1), 16000.f), hz2 = std::min(440 * exp2f_(t, pitch2), 12000.f);
      const float inc1 = hz1 / (2 * Rate), inc2 = hz2 / (2 * Rate);
      if (patched(KiSync) && eSync.rise(input(KiSync))) ph2 = 0;
      const float fm = k[KnFm] * k[KnFm] * 10;                     // through zero: the pitch keeps its centre
      // ---- folder, filter, levels
      const float foldCv = patched(KiFold) ? input(KiFold) : jack[KjEg1];
      const float foldAt = std::clamp(k[KnFold] + (k[KnFoldEg] - .5f) * 2 * foldCv * .8f + k[KnFoldSeq] * cv[0] * .2f, 0.f, 1.05f);
      const float gain = .42f * exp2f_(t, 6.2f * foldAt), bias = (k[KnBias] - .5f) * 2 * .9f;
      const float cutCv = patched(KiCut) ? input(KiCut) : jack[KjEg1];
      const float cutOct = k[KnCut] * 9.97f + (k[KnCutEg] - .5f) * 2 * 5 * cutCv + k[KnCutSeq] * cv[1];
      const float fc = std::clamp(20 * exp2f_(t, cutOct), 12.f, 20000.f);
      const float w = float(M_PI) * fc / (2 * Rate), g = w * (1 + w * w * (.3333f + w * w * .1333f));   // (tan, to 20 kHz at 88.2)
      const float rs = 1 - k[KnRes], damp = .055f + 1.36f * rs * rs + .25f * rs;                      // (rings, never sings by itself)
      const float lv = level(k[KnVcoLvl]), lr = level(k[KnRingLvl]), lm = level(k[KnModLvl]), ln = level(k[KnNoiseLvl]) * .9f;
      auto vca = [&](int in) { return patched(in) ? std::clamp(input(in) / EgVolts, 0.f, 1.2f) : eg[1]; };
      const float aw = vca(KiVcwVca), af = vca(KiVcfVca);
      const float bl = std::clamp(k[KnBlend] + (patched(KiBlend) ? input(KiBlend) * .5f : 0.f), 0.f, 1.f);
      const float vw = std::min(1.f, 2 * (1 - bl)) * (.5f + .5f * (1 - bl)), vf = std::min(1.f, 2 * bl) * (.5f + .5f * bl);
      const float side = 1 - k[KnSpread], vol = k[KnVolume] * k[KnVolume] * 3;
      const float toneHz = 180 * exp2f_(t, k[KnTone] * 5.4f), tw = float(M_PI) * toneHz / (2 * Rate);
      for (int o = 0; o < 2; ++o) {
        // the oscillators: a triangle, the sine it bends
        ph2 += inc2;if (ph2 >= 1) ph2 -= 1;
        const float tri = ph2 < .5 ? float(4 * ph2 - 1) : float(3 - 4 * ph2);
        ph1 += inc1 * (1 + fm * tri);ph1 -= std::floor(ph1);
        const float sp = float(ph1) * 1024;const int si = std::min(int(sp), 1023);
        const float sine = t.sine[size_t(si)] + (t.sine[size_t(si + 1)] - t.sine[size_t(si)]) * (sp - float(si));
        const float ring = sine * tri;
        // the noise: band-passed at every TONE
        const float white = hiss.b() * 2.6f, nh = (white - (1.5f + tw) * n1 - n2) / (1 + tw * (1.5f + tw));
        const float nb = n1 + tw * nh;n1 = nb + tw * nh;const float nl = n2 + tw * nb;n2 = nl + tw * nb;
        const float noise = nb * 1.5f;
        // the mixer: one saturation for all of them
        const float mix = mixSat.run(t.sat, sine * lv + ring * lr + tri * lm + noise * ln);
        const float umix = (patched(KiUmix1) ? input(KiUmix1) : ring) * k[KnUmix] + (patched(KiUmix2) ? input(KiUmix2) : 0.f);
        jack[KjMod] = tri;jack[KjNoise] = noise;jack[KjMixer] = mix;jack[KjUmix] = std::clamp(umix, -2.f, 2.f);
        // the two paths
        auto fold = [&](float in) { vcwOut = dcFold.run(folder.run(t.fold, gain * (in + bias)), .9996f) * 1.5f; };   // (folded, louder: as owners find)
        auto filter = [&](float in) {
          const float d = damp + .05f * s1 * s1;   // (the louder it rings, the more it is held back)
          const float hp = (in - (d + g) * s1 - s2) / (1 + g * (g + d));
          const float bp = s1 + g * hp, lp = s2 + g * bp;
          s1 = std::clamp(bp + g * hp, -12.f, 12.f);s2 = std::clamp(lp + g * bp, -12.f, 12.f);
          vcfOut = lp + (bp * (.75f + .5f * rs) - lp) * k[KnMode];
        };
        if (order == KoVcfVcw) { filter(patched(KiVcf) ? input(KiVcf) : mix);fold(patched(KiVcw) ? input(KiVcw) : vcfOut); }
        else { fold(patched(KiVcw) ? input(KiVcw) : mix);filter(patched(KiVcf) ? input(KiVcf) : order == KoVcwVcf ? vcwOut : mix); }
        const float a = vcwOut * aw * vw, b = vcfOut * af * vf;
        half[0].put(outSat[0].run(t.sat, (a + b * side) * .8f));half[1].put(outSat[1].run(t.sat, (a * side + b) * .8f));
        jack[KjVca] = a + b;
      }
      for (int c = 0; c < 2; ++c) { const float y = dcOut[c].run(half[c].get(), .9993f) * vol;out[f * 2 + c] = y;loud = std::max(loud, std::fabs(y)); }
    }
    // ---- the view
    view.seq = seq;view.stamp = stamp;view.knob = k;
    for (int s = 0; s < 2; ++s) { view.play[size_t(s)] = pos[s] < 0 ? -1 : int8_t(playAt(p, s));view.write[size_t(s)] = pos[s] < 0 ? -1 : int8_t(writeAt(p, s));view.eg[size_t(s)] = eg[s]; }
    view.out = std::min(1.f, loud);++view.serial;if (!view.serial) view.serial = 1;
  }
  float note1 = 69, note2 = 69, cv[2] = {0, 0};
};
KnossosVoice::KnossosVoice() : impl(new Impl) { reset(1); }
KnossosVoice::~KnossosVoice() { delete impl; }
void KnossosVoice::reset(uint32_t seed) {
  *impl = Impl{};
  impl->mixSat.s = impl->outSat[0].s = impl->outSat[1].s = tables().sat.sum(0);impl->folder.s = tables().fold.sum(0);   // (the integrals from where they stand: no click)
  impl->rng.s = seed * 2654435761u | 1;impl->hiss.s = (seed + 77) * 2246822519u | 1;for (int i = 0; i < 8; ++i) { impl->rng.next();impl->hiss.next(); }
}
void KnossosVoice::render(const KnossosPatch &p, const KnossosCtx &c, float *out, int n) { impl->render(p, c, out, n); }
const KnossosView &KnossosVoice::view() const { return impl->view; }
} // namespace amalthea
