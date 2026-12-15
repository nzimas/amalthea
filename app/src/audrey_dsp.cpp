// AUDREY's engine (audrey.hpp): the Audrey II firmware's FeedbackSynth::Engine and Controls, with the DaisySP pieces
// they use, transcribed.
//
//   Audrey II firmware: Copyright (c) 2026 Synthux Academy, MIT License (Nick Donaldson, Infrasonic Audio).
//   DaisySP: Copyright (c) 2020 Electrosmith, Corp, MIT License (KarplusString, DelayLine, DcBlock, CrossFade,
//   Overdrive, WhiteNoise, Limiter, the utilities). DaisySP-LGPL: Copyright (c) 2023 Electrosmith, Corp, Sean
//   Costello, Istvan Varga, Paul Batchelor, LGPL 2.1 (ReverbSc, Tone). The licences: third_party/audrey.
//
// What changed, none of it in what is heard: the delay lines are rings of a power of two read through a mask instead of
// a modulo (the same samples come out); a knob's setter runs only when its smoothed value moved; ReverbSc's lines sit
// in one buffer by their length in samples (the original adds byte counts to a float pointer, which only spreads them
// wider); the noise's multiply wraps as unsigned (the original overflows a signed integer, which is the same bits on
// the Daisy and undefined here). The firmware runs at 48 kHz in blocks of 4; this runs at GRANOLA's 44.1 kHz in blocks
// of 4, every time constant in seconds as the firmware states it.
//
// Ours, around it: the macros, the stick, IN KEY, TUNE and the input level move the knobs before the controls read
// them; STOP turns FEEDBACK down and closes the input.
#include "audrey.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <new>
namespace amalthea {
namespace {
constexpr float Rate = 44100;
constexpr int Block = 4;                              // the firmware's audio block: its controls are read once a block
constexpr float ControlRate = Rate / float(Block);
constexpr float PiF = 3.14159265358979323846f;

// ---- DaisySP's utilities (Utility/dsp.h) and infrasonic's (DSPUtils.h)
inline float SoftLimit(float x) { return x * (27.f + x * x) / (27.f + 9.f * x * x); }
inline float SoftClip(float x) { return x < -3.f ? -1.f : x > 3.f ? 1.f : SoftLimit(x); }
inline void fonepole(float &out, float in, float coeff) { out += coeff * (in - out); }
inline float mtof(float m) { return std::pow(2.f, (m - 69.f) / 12.f) * 440.f; }
inline float dbfs2lin(float db) { return std::exp(2.302585092994046f * (db * .05f)); }
inline float onepole_coef(float time_s, float sr) { return time_s <= 0 || sr <= 0 ? 1.f : std::fmin(1.f / (time_s * sr), 1.f); }
inline float onepole_coef_t60(float time_s, float sr) { return onepole_coef(time_s * .1447597f, sr); }

// ---- DaisySP's DelayLine, a ring of Size (a power of two) samples
template <int Size> struct Line {
  static_assert((Size & (Size - 1)) == 0, "a power of two");
  static constexpr uint32_t Mask = Size - 1;
  float line[Size];uint32_t w;float frac;uint32_t delay;
  void reset() { std::memset(line, 0, sizeof line);w = 0;delay = 1;frac = 0; }
  void write(float s) { line[w] = s;w = (w - 1) & Mask; }
  void setDelay(float d) { const int32_t i = int32_t(d);frac = d - float(i);delay = uint32_t(i) < uint32_t(Size) ? uint32_t(i) : uint32_t(Size - 1); }
  float read() const { const float a = line[(w + delay) & Mask], b = line[(w + delay + 1) & Mask];return a + (b - a) * frac; }
  float read(float d) const {
    const int32_t i = int32_t(d);const float f = d - float(i);
    const float a = line[(w + uint32_t(i)) & Mask], b = line[(w + uint32_t(i) + 1) & Mask];return a + (b - a) * f;
  }
  float readHermite(float d) const {
    const int32_t i = int32_t(d);const float f = d - float(i);const uint32_t t = w + uint32_t(i) + Size;
    const float xm1 = line[(t - 1) & Mask], x0 = line[t & Mask], x1 = line[(t + 1) & Mask], x2 = line[(t + 2) & Mask];
    const float c = (x1 - xm1) * .5f, v = x0 - x1, ww = c + v, a = ww + v + (x2 - x0) * .5f, bNeg = ww + a;
    return (((a * f) - bNeg) * f + c) * f + x0;
  }
};

// ---- DaisySP-LGPL's Tone (one-pole low pass) and DaisySP's DcBlock
struct Tone {
  float prev, freq, c1, c2;
  void init() { prev = 0;freq = 100;c1 = c2 = .5f; }
  void setFreq(float f) { freq = f;const float b = 2.f - std::cos(2 * PiF * freq / Rate);c2 = b - std::sqrt(b * b - 1.f);c1 = 1.f - c2; }
  float process(float in) { const float out = c1 * in + c2 * prev;prev = out;return out; }
};
struct DcBlock {
  float in, out, gain;
  void init() { in = out = 0;gain = 1.f - 10.f / Rate; }
  float process(float x) { const float y = x - in + gain * out;out = y;in = x;return y; }
};

// ---- the firmware's KarplusString (DaisySP's, its nonlinearity removed, its line lengthened)
struct KarplusString {
  static constexpr int Size = 8192;
  Line<Size> string;
  float frequency;Tone damping;DcBlock dc;float srcPhase, out[2];float fadePos;
  void reset() { string.reset();damping.init();damping.setFreq(8000);dc.init();out[0] = out[1] = 0;srcPhase = 0; }
  void init() { setFreq(440);reset();setFreq(440);fadePos = .5f; }
  void setFreq(float f) { frequency = std::clamp(f / Rate, 0.f, .25f); }
  float process(float in) {
    float delay = 1.f / frequency;
    delay = std::clamp(delay, 4.f, float(Size) - 4.f);
    // below the line's lowest note: played at it, upsampled on the fly (rarely: under 5.4 Hz)
    float ratio = delay * frequency;
    if (ratio >= .9999f) { srcPhase = 1;ratio = 1; }
    srcPhase += ratio;
    if (srcPhase > 1.f) {
      srcPhase -= 1.f;
      float s = string.readHermite(delay);
      s += in;
      s = std::clamp(s, -20.f, 20.f);
      s = dc.process(s);
      s *= .8f;
      s = damping.process(s);
      string.write(s);
      out[1] = out[0];out[0] = s;
    }
    fadePos = srcPhase;   // (a linear CrossFade between the last two)
    return out[1] * (1.f - fadePos) + out[0] * fadePos;
  }
};

// ---- the firmware's biquads (BiquadFilters): transposed direct form 2, two channels
enum class Kind { LowPass, HighPass, BandPass };
struct Biquad {
  Kind kind;float cutoff, q, b0, b1, b2, a1, a2, s1[2], s2[2];
  void coefficients() {
    const float K = std::tan(PiF * cutoff * (1.f / Rate)), Ksq = K * K, norm = 1.f / (1.f + K / q + Ksq);
    switch (kind) {
    case Kind::HighPass: b0 = norm;b1 = -2.f * b0;b2 = b0;break;
    case Kind::BandPass: b0 = (K / q) * norm;b1 = 0;b2 = -b0;break;
    default: b0 = Ksq * norm;b1 = 2.f * b0;b2 = b0;break;
    }
    a1 = 2.f * (Ksq - 1.f) * norm;a2 = (1.f - K / q + Ksq) * norm;
  }
  void init(Kind k) { kind = k;cutoff = Rate * .25f;s1[0] = s1[1] = s2[0] = s2[1] = 0;q = 1.f / (2.f * std::cos(PiF * .25f));coefficients(); }   // (SetFlatResponse, one section)
  void setCutoff(float hz) { cutoff = std::clamp(hz, 1.f, Rate * .5f);coefficients(); }
  void setQ(float v) { q = std::fmax(v, .1f);coefficients(); }
  void setParams(float hz, float v) { cutoff = std::clamp(hz, 1.f, Rate * .5f);q = std::fmax(v, .1f);coefficients(); }
  float process(float in, int ch) { const float y = b0 * in + s1[ch];s1[ch] = s2[ch] + in * b1 - a1 * y;s2[ch] = b2 * in - a2 * y;return y; }
};

// ---- DaisySP's Overdrive (the firmware sets its drive once, to .4)
struct Overdrive {
  float pre, post;
  void setDrive(float drive) {
    drive = std::clamp(drive, 0.f, 1.f);const float d = 2.f * drive, d2 = d * d;
    const float a = d * .5f, b = d2 * d2 * d * 24.f;pre = a + (b - a) * d2;
    const float squashed = d * (2.f - d);post = 1.f / SoftClip(.33f + squashed * (pre - .33f));
  }
  float process(float in) { return SoftClip(pre * in) * post; }
};

// ---- DaisySP-LGPL's ReverbSc (Sean Costello's, after Csound)
struct ReverbSc {
  static constexpr double DefaultRate = 48000;
  static constexpr int Shift = 28, Scale = 0x10000000, MaskFrac = 0x0FFFFFFF;
  static constexpr float Params[8][4] = {{float(2473.0 / DefaultRate), .0010f, 3.100f, 1966.f}, {float(2767.0 / DefaultRate), .0011f, 3.500f, 29491.f},
    {float(3217.0 / DefaultRate), .0017f, 1.110f, 22937.f}, {float(3557.0 / DefaultRate), .0006f, 3.973f, 9830.f}, {float(3907.0 / DefaultRate), .0010f, 2.341f, 20643.f},
    {float(4127.0 / DefaultRate), .0011f, 1.897f, 22937.f}, {float(2143.0 / DefaultRate), .0017f, .891f, 29491.f}, {float(1933.0 / DefaultRate), .0006f, 3.221f, 14417.f}};
  static constexpr float OutputGain = .35f, JpScale = .25f;
  struct Dl { int writePos, size, readPos, readFrac, readFracInc, seed, randCount;float filter;float *buf; };
  static int maxSamples(int n) { float d = Params[n][0];d += Params[n][1] * 1.f * 1.125f;return int(d * Rate + 16.5f); }
  static constexpr int Total = 25000;   // (the eight lines at 44.1 kHz: 22300 samples)
  float feedback, lpfreq, prvLpfreq, damp;Dl lines[8];float aux[Total];
  void nextSegment(Dl &lp, int n) {
    if (lp.seed < 0) lp.seed += 0x10000;
    lp.seed = (lp.seed * 15625 + 1) & 0xFFFF;
    if (lp.seed >= 0x8000) lp.seed -= 0x10000;
    lp.randCount = int((Rate / Params[n][2]) + .5f);
    float prv = float(lp.writePos);
    prv -= (float(lp.readPos) + (float(lp.readFrac) / float(Scale)));
    while (prv < 0) prv += float(lp.size);
    prv = prv / Rate;
    float nxt = float(lp.seed) * Params[n][1] / 32768.f;
    nxt = Params[n][0] + nxt * 1.f;
    float inc = (prv - nxt) / float(lp.randCount);
    inc = inc * Rate + 1.f;
    lp.readFracInc = int(inc * float(Scale) + .5f);
  }
  void initLine(Dl &lp, int n) {
    lp.size = maxSamples(n);lp.writePos = 0;lp.seed = int(Params[n][3] + .5f);
    float rp = float(lp.seed) * Params[n][1] / 32768;
    rp = Params[n][0] + rp * 1.f;
    rp = float(lp.size) - rp * Rate;
    lp.readPos = int(rp);
    rp = (rp - float(lp.readPos)) * float(Scale);
    lp.readFrac = int(rp + .5f);
    nextSegment(lp, n);
    lp.filter = 0;
    std::memset(lp.buf, 0, size_t(lp.size) * sizeof(float));
  }
  void init() {
    feedback = .97f;lpfreq = 10000;prvLpfreq = 0;damp = 1;
    int at = 0;
    for (int i = 0; i < 8; ++i) { lines[i].buf = aux + at;initLine(lines[i], i);at += maxSamples(i); }
  }
  void process(float in1, float in2, float &out1, float &out2) {
    float dampFact = damp;
    if (lpfreq != prvLpfreq) {
      prvLpfreq = lpfreq;
      dampFact = 2.f - std::cos(prvLpfreq * (2.f * PiF) / Rate);
      dampFact = damp = dampFact - std::sqrt(dampFact * dampFact - 1.f);
    }
    float inL = 0, outL = 0, outR = 0;
    for (auto &l : lines) inL += l.filter;
    inL *= JpScale;
    const float inR = inL + in2;inL = inL + in1;
    for (int n = 0; n < 8; ++n) {
      Dl &lp = lines[n];const int size = lp.size;
      lp.buf[lp.writePos] = (n & 1 ? inR : inL) - lp.filter;
      if (++lp.writePos >= size) lp.writePos -= size;
      if (lp.readFrac >= Scale) { lp.readPos += lp.readFrac >> Shift;lp.readFrac &= MaskFrac; }
      if (lp.readPos >= size) lp.readPos -= size;
      int rp = lp.readPos;
      const float frac = float(lp.readFrac) * (1.f / float(Scale));
      float a2 = frac * frac;a2 -= 1.f;a2 *= (1.f / 6.f);
      float a1 = frac;a1 += 1.f;a1 *= .5f;
      float am1 = a1 - 1.f;float a0 = 3.f * a2;a1 -= a0;am1 -= a2;a0 -= frac;
      float vm1, v0, v1, v2;
      if (rp > 0 && rp < size - 2) { vm1 = lp.buf[rp - 1];v0 = lp.buf[rp];v1 = lp.buf[rp + 1];v2 = lp.buf[rp + 2]; }
      else {
        if (--rp < 0) rp += size;
        vm1 = lp.buf[rp];if (++rp >= size) rp -= size;
        v0 = lp.buf[rp];if (++rp >= size) rp -= size;
        v1 = lp.buf[rp];if (++rp >= size) rp -= size;
        v2 = lp.buf[rp];
      }
      v0 = (am1 * vm1 + a0 * v0 + a1 * v1 + a2 * v2) * frac + v0;
      lp.readFrac += lp.readFracInc;
      v0 *= feedback;
      v0 = (lp.filter - v0) * dampFact + v0;
      lp.filter = v0;
      if (n & 1) outR += v0;else outL += v0;
      if (--lp.randCount <= 0) nextSegment(lp, n);
    }
    out1 = outL * OutputGain;out2 = outR * OutputGain;
  }
};

// ---- the firmware's EchoDelay: tape-ish, its feedback unbounded but soft-clipped, full wet
struct EchoDelay {
  static constexpr int Size = 262144;   // (5 s at 44.1 kHz: 220500)
  Line<Size> line;Biquad bpf;float current, target, smooth, feedback;
  void init() { line.reset();bpf.init(Kind::BandPass);bpf.setParams(800, 1); }
  void setLag(float t) { smooth = onepole_coef(t, Rate); }
  void setTime(float t, bool now = false) { target = t;if (now) current = t; }
  float process(float in) {
    fonepole(current, target, smooth);
    line.setDelay(current * Rate);
    float out = line.read();
    out = bpf.process(out, 0);
    out = SoftClip(out);
    line.write(out * feedback + in);
    return out;
  }
};

// ---- DaisySP's Limiter (the firmware's output, pre-gain .7)
struct Limiter {
  float peak;
  void init() { peak = .5f; }
  float process(float x) {
    const float pre = x * .7f, p = std::fabs(pre), err = p - peak;
    peak += (err > 0 ? .05f : .00002f) * err;
    const float gain = peak <= 1.f ? 1.f : 1.f / peak;
    return SoftLimit(pre * gain * .7f);
  }
};

// ---- the firmware's ParameterRegistry: a smoothed value per knob, its setter called once a block
struct Param {
  float value, target, coef;bool started;float applied;
  void init(float initial, float smoothTime) { value = target = initial;coef = onepole_coef_t60(smoothTime, ControlRate);started = false;applied = NAN; }
  float get() { if (!started) { started = true;value = target; } else fonepole(value, target, coef);return value; }
};
enum ParamId { PFrequency, PFeedbackGain, PFeedbackBody, PLowpass, PHighpass, PReverbMix, PReverbDecay, PEchoSend, PEchoTime, PEchoFeedback, POutput, Params };
float clamp01(float v) { return std::clamp(v, 0.f, 1.f); }
} // namespace

struct AudreyVoice::Impl {
  // the engine (FeedbackSynth::Engine)
  static constexpr int FeedbackSize = 16384;   // (the firmware's 12000: 250 ms at 48 kHz)
  float fbGain, echoSend, verbMix, outputLevel, fbDelaySmooth, fbDelaySamp, fbDelayTarget;
  KarplusString strings[2];
  uint32_t noiseSeed;float noiseAmp;
  Line<FeedbackSize> fbLine[2];
  Overdrive overdrive[2];
  Biquad lpf, hpf;
  ReverbSc verb;
  EchoDelay echo[2];
  Limiter limiter[2];
  // the controls
  Param param[Params];
  int phase;   // where in the block of four
  // what the screen draws
  AudreyView seen;float loopEnv, echoEnv, outEnv;
  uint32_t serial;

  void init(uint32_t seed) {
    // Engine::Init
    fbGain = 0;echoSend = 0;verbMix = 0;outputLevel = .5f;fbDelaySamp = 1000;fbDelayTarget = 64;
    fbDelaySmooth = onepole_coef(.2f, Rate);
    noiseSeed = seed ? seed : 1;noiseAmp = dbfs2lin(-90);
    for (int i = 0; i < 2; ++i) {
      strings[i].init();strings[i].setFreq(mtof(40));
      fbLine[i].reset();
      echo[i].init();echo[i].setTime(5, true);echo[i].feedback = .5f;echo[i].setLag(.5f);
      overdrive[i].setDrive(.4f);
    }
    verb.init();verb.feedback = .85f;verb.lpfreq = 12000;
    lpf.init(Kind::LowPass);lpf.setQ(.9f);lpf.setCutoff(18000);
    hpf.init(Kind::HighPass);hpf.setQ(.9f);hpf.setCutoff(60);
    for (auto &l : limiter) l.init();
    // Controls::registerParams: the initial values and the smoothing times
    param[PFrequency].init(40, .2f);param[PFeedbackGain].init(-60, .05f);param[PFeedbackBody].init(.001f, 1);
    param[PLowpass].init(18000, .05f);param[PHighpass].init(250, .05f);param[PReverbMix].init(0, .05f);
    param[PReverbDecay].init(.2f, .05f);param[PEchoSend].init(0, .05f);param[PEchoTime].init(.5f, .1f);
    param[PEchoFeedback].init(0, .05f);param[POutput].init(.5f, .05f);
    phase = 0;seen = AudreyView{};loopEnv = echoEnv = outEnv = 0;
  }
  float noise() { noiseSeed *= 16807u;return float(int32_t(noiseSeed)) * 4.6566129e-010f * noiseAmp; }

  // Controls::Update and Process: the knobs read (ours moved first), smoothed, applied
  void controls(const AudreyPatch &p, const AudreyCtx &ctx) {
    auto knob = [&](int v) {
      const int m = audreyMacroOf(v);
      return clamp01(p.v[size_t(v)] + (m >= 0 ? .5f * std::clamp(ctx.macro[size_t(m)], -1.f, 1.f) : 0.f));
    };
    float k[AudreyValues];
    for (int v = 0; v < AudreyValues; ++v) k[v] = knob(v);
    // FREQUENCY: the note, in the key if asked, then TUNE and the stick
    float note = audreyNote(k[AvFrequency]);
    if (p.choice(AvKey) && ctx.scaleMask) {
      int best = int(std::lround(note)), gap = 99;
      for (int d = -6; d <= 6; ++d) { const int n = int(std::lround(note)) + d;if (ctx.scaleMask >> (((n - ctx.root) % 12 + 12) % 12) & 1u && std::abs(d) < gap) { gap = std::abs(d);best = n; } }
      note = float(best);
    }
    note += ctx.transpose + (ctx.stick.on ? 12 * ctx.stick.x : 0.f);
    float fb = audreyFeedbackDb(k[AvFeedback]) + (ctx.stick.on ? 18 * ctx.stick.y : 0.f);
    if (!ctx.running) fb = -60;   // (STOP: the big knob turned down)
    const float tgt[Params] = {std::clamp(note, -20.f, 110.f), std::clamp(fb, -60.f, 12.f), audreyBodySeconds(k[AvBody]), audreyLowpassHz(k[AvLowpass]),
      audreyHighpassHz(k[AvHighpass]), k[AvDryWet], audreyDecay(k[AvDecay]), audreySend(k[AvMix]), audreyTimeSeconds(k[AvTime], p.choice(AvHalf)),
      audreyRepeats(k[AvRepeats]), audreyVolume(k[AvVolume])};
    for (int i = 0; i < Params; ++i) {
      auto &q = param[i];q.target = tgt[i];
      const float x = q.get();
      if (x == q.applied) continue;   // (its setter would change nothing)
      q.applied = x;
      switch (i) {
      case PFrequency: { const float f = mtof(x);strings[0].setFreq(f);strings[1].setFreq(f);break; }
      case PFeedbackGain: fbGain = dbfs2lin(x);break;
      case PFeedbackBody: fbDelayTarget = std::clamp(x * Rate, 1.f, float(FeedbackSize - 1));break;   // (the firmware's ceiling: 12000 - 1)
      case PLowpass: lpf.setCutoff(x);break;
      case PHighpass: hpf.setCutoff(x);break;
      case PReverbMix: verbMix = clamp01(x);break;
      case PReverbDecay: verb.feedback = x;break;
      case PEchoSend: echoSend = x;break;
      case PEchoTime: echo[0].setTime(x);echo[1].setTime(x);break;
      case PEchoFeedback: echo[0].feedback = echo[1].feedback = x;break;
      default: outputLevel = x;break;
      }
    }
    seen.knob = p.v;   // (where the knobs are now, for the screen)
    for (int v = 0; v < AudreyValues; ++v) seen.knob[size_t(v)] = k[v];
    seen.knob[AvFrequency] = clamp01((param[PFrequency].value - 16) / 56);
    seen.knob[AvFeedback] = clamp01((param[PFeedbackGain].value + 60) / 72);
  }

  // Engine::Process: one sample
  void sample(float in, float &outL, float &outR) {
    fonepole(fbDelaySamp, fbDelayTarget, fbDelaySmooth);
    const float n = noise();
    float inL = fbLine[0].read(fbDelaySamp) + n + in;
    float inR = fbLine[1].read(std::fmax(1.f, fbDelaySamp - 4.f)) + n + in;
    float l = strings[0].process(inL), r = strings[1].process(inR);
    l = overdrive[0].process(l);r = overdrive[1].process(r);
    l = lpf.process(l, 0);r = lpf.process(r, 1);
    l = hpf.process(l, 0);r = hpf.process(r, 1);
    float vl, vr;verb.process(l, r, vl, vr);
    l -= (l - vl) * verbMix;r -= (r - vr) * verbMix;
    fbLine[0].write(l * fbGain);fbLine[1].write(r * fbGain);
    const float el = echo[0].process(l * echoSend), er = echo[1].process(r * echoSend);
    loopEnv = std::max(loopEnv * .9997f, std::fabs(l));echoEnv = std::max(echoEnv * .9997f, std::fabs(el));
    l = .5f * (l + el);r = .5f * (r + er);
    outL = limiter[0].process(l * outputLevel);outR = limiter[1].process(r * outputLevel);
    outEnv = std::max(outEnv * .9997f, std::fabs(outL));
  }
};

AudreyVoice::AudreyVoice() {
  // calloc: the pages stay untouched (and take no memory) until the track plays AUDREY
  void *m = std::calloc(1, sizeof(Impl));
  if (!m) throw std::bad_alloc();
  impl = static_cast<Impl *>(m);
  impl->serial = 0;
}
AudreyVoice::~AudreyVoice() { std::free(impl); }
void AudreyVoice::reset(uint32_t seed) { impl->init(seed); }
const AudreyView &AudreyVoice::view() const { return impl->seen; }
void AudreyVoice::render(const AudreyPatch &p, const AudreyCtx &ctx, float *out, int n) {
  auto &m = *impl;
  const float inGain = ctx.running ? 2 * clamp01(p.v[AvInput]) : 0.f;
  for (int f = 0; f < n; ++f) {
    if (m.phase == 0) m.controls(p, ctx);
    m.phase = (m.phase + 1) % Block;
    // the firmware sums its two inputs into the loop
    const float in = ctx.in ? (ctx.in[f * 2] + ctx.in[f * 2 + 1]) * inGain : 0.f;
    float l, r;m.sample(in, l, r);
    if (!std::isfinite(l) || !std::isfinite(r)) { m.init(m.noiseSeed);l = r = 0; }
    out[f * 2] = l;out[f * 2 + 1] = r;
  }
  m.seen.loop = std::min(1.f, m.loopEnv * 2);m.seen.echo = std::min(1.f, m.echoEnv * 2);m.seen.out = std::min(1.f, m.outEnv * 2);
  m.seen.serial = ++m.serial;
}
} // namespace amalthea
