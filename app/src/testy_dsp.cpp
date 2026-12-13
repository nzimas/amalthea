// TESTY's engine (testy.hpp, docs/TESTY.md).
#include "testy.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <vector>
namespace amalthea {
namespace {
constexpr double Tau = 6.283185307179586;
// A signal of -1 .. 1 as a voltage: a hair above 0 .. 1 (no logarithm or ratio ever meets a zero), and back.
constexpr float Floor = 1e-5f, Span = .99999f;
inline float volts(float x) { return (x + 1) * (.5f * Span) + Floor; }
inline float audio(float v) { return std::clamp(2 * (v - Floor) / Span - 1, -1.f, 1.f); }

// The GENERATOR's curved waves, a cycle each (the straight ones are computed).
constexpr int Steps = 2048;
// The half-band filter of a 2x stage: two chains of all-passes, their coefficients from the elliptic half-band design
// (Valenzuela and Constantinides 1983; Gaszi 1985), each chain every other one.
int halfband(double transition, double decibels, double *out) {
  const double ripple = std::pow(10., decibels / 20), t = std::tan((M_PI - Tau * transition) / 4), k = t * t;
  const double kk = std::sqrt(std::sqrt(1 - k * k)), e = .5 * (1 - kk) / (1 + kk), q = e + 2 * std::pow(e, 5) + 15 * std::pow(e, 9) + 150 * std::pow(e, 13);
  const double want = ripple * ripple / (1 - ripple * ripple);
  int order = int(std::ceil(std::log(want * want / 16) / std::log(q)));
  order = std::max(3, order | 1);
  const int count = (order - 1) / 2;
  for (int i = 1; i <= count; ++i) {
    double num = 0, den = 1;
    for (int m = 0; m < 12; ++m) num += (m & 1 ? -1 : 1) * std::pow(q, m * (m + 1)) * std::sin((2 * m + 1) * M_PI * i / order);
    for (int m = 1; m < 12; ++m) den += 2 * (m & 1 ? -1 : 1) * std::pow(q, m * m) * std::cos(2 * m * M_PI * i / order);
    const double w = 2 * std::pow(q, .25) * num / den, w2 = w * w, r = std::sqrt((1 - w2 * k) * (1 - w2 / k)) / (1 + w2);
    out[i - 1] = (1 - r) / (1 + r);
  }
  return count;
}
struct Tables {
  float wave[TestyWaves][Steps + 1]{}, cutoff[Steps + 1]{};
  float up[7]{}, down[6]{};int latency[TestyOversamples]{};float fraction[TestyOversamples]{};
  int ups = 0, downs = 0;
  Tables() {
    for (int i = 0; i <= Steps; ++i) {
      const double p = Tau * i / Steps, fall = std::pow(1 + p, -p);
      wave[TwSine][i] = float(std::sin(p)); wave[TwSineUp][i] = float(-std::cos(p / 2)); wave[TwSineDown][i] = float(std::cos(p / 2));
      wave[TwExpUp][i] = float(1 - 2 * fall); wave[TwExpDown][i] = float(2 * fall - 1);
      cutoff[i] = testyCutoffHz(float(i) / Steps);
    }
    double u[16]{}, d[16]{};
    ups = halfband(.05, -90, u);downs = halfband(.05, -75, d);
    for (int i = 0; i < 7; ++i) up[i] = float(u[i]);
    for (int i = 0; i < 6; ++i) down[i] = float(d[i]);
    // How late a stage is at low frequencies: an all-pass in z^-2 delays by 2 (1 - a) / (1 + a) of its samples. Both
    // chains agree there, so the first stands for them. The chain's fraction of a sample is made whole by one more all-pass.
    double late = 0;
    for (int i = 0; i < 7; i += 2) late += (1 - u[i]) / (1 + u[i]);
    for (int i = 0; i < 6; i += 2) late += (1 - d[i]) / (1 + d[i]);
    for (int s = 1; s < TestyOversamples; ++s) {
      double total = 0;for (int k = 0; k < s; ++k) total += late / double(1 << k);
      double rest = 1 - (total - std::floor(total));if (rest < .618) rest += 1;
      fraction[s] = float(rest);latency[s] = int(std::lround(total + rest));
    }
  }
};
const Tables &tables() { static const Tables t;return t; }
inline float look(const float *t, float at) { const int i = int(at);return t[i] + (t[i + 1] - t[i]) * (at - float(i)); }
inline float allpass(float x, float a, float &s) { const float y = x * a + s;s = x - y * a;return y; }
// x's root by the fast inverse square root (the plug-in's small ripple comes of it, and it is cheap).
inline float root(float x) {
  uint32_t i;std::memcpy(&i, &x, 4);i = 0x5f3759df - (i >> 1);
  float y;std::memcpy(&y, &i, 4);
  return x * y * (1.5f - .5f * x * y * y);
}
inline float argue(int argument, float a, float b) {
  float v = a;
  switch (argument) {
  case TaB: v = b;break;
  case TaSum: v = a + b;break;
  case TaAMinusB: v = a - b;break;
  case TaBMinusA: v = b - a;break;
  case TaProduct: v = a * b * .1f;break;
  case TaMagnitude: v = root(a * a + b * b);break;
  case TaRatio: if (b > 0) v = a / b;break;
  case TaRatio10: if (b > 0) v = 10 * a / b;break;
  default: break;
  }
  return std::clamp(v, Floor, 1.f);
}
} // namespace
void testyWarm() { (void)tables(); }

void TestyVoice::Svf::tune(float rate, float hz, float res) {   // a state-variable filter, trapezoidal (Zavalishin)
  g = std::tan(float(M_PI) * std::clamp(hz, 1.f, std::min(22000.f, rate * .5f - 1)) / rate);
  r = 2 * (1 - res);d = 1 / (1 + g * (g + r));
}
inline void TestyVoice::Svf::run(float x, int c, float &low, float &band, float &high) {
  high = (x - (g + r) * s1[c] - s2[c]) * d;
  band = g * high + s1[c];s1[c] = g * high + band;
  low = g * band + s2[c];s2[c] = g * band + low;
}
float TestyVoice::random() { rng ^= rng << 13;rng ^= rng >> 17;rng ^= rng << 5;return float(rng >> 8) / 16777216.f; }

void TestyVoice::reset(uint32_t seed, float hostRate) {
  *this = TestyVoice{};
  rate = hostRate;rng = seed * 0x9e3779b9u ^ 0x6b43a9b5u;if (!rng) rng = 1;
  fuzz.hz = 2.2f;fuzz.held = random() * 2 - 1;
  for (auto &source : drift) for (auto &w : source) { w.hz = 2 + std::floor(random() * 3) + random();w.held = random() * 2 - 1; }
  hz.now = hz.to = .01f;factor = -1;
}

// The GENERATOR's rate for this block; a synced LFO is locked to the clock.
void TestyVoice::frequency(const TestyPatch &p, const TestyCtx &ctx) {
  const float v = std::clamp(p.v[TvFreq] + ctx.macro[2], 0.f, 1.f);
  float f;
  if (p.choice(TvMode) == 0) f = std::min(testyOscHz(v) * std::pow(2.f, ctx.transpose / 12.f), 20000.f);
  else if (p.choice(TvSync) == 0) f = testyLfoHz(v);
  else {
    const double cycle = testySyncBars(int(v * (TestySyncs - 1))) * 4 * 60 / std::max(1., ctx.tempo);
    f = float(1 / cycle);
    if (ctx.clocked) { const double at = ctx.seconds / cycle + p.v[TvPhase];phase = at - std::floor(at); }
  }
  hz.aim(f, 2205);   // (a voice starts nearly still and glides to its rate)
}

// One sample of it, 0 .. 1 (FUZZY pushes it past).
float TestyVoice::generator(int wave) {
  if (still) return wave100 * .5f + .5f + fuzzSine * fuzzy.next();
  phaseStep = hz.next() / coreRate;
  float x;
  switch (wave) {
  case TwTriangle: { const double q = phase + .25 - (phase >= .75 ? 1 : 0);x = float(q < .5 ? 4 * q - 1 : 3 - 4 * q);break; }
  case TwRampUp: x = float(2 * phase - 1);break;
  case TwRampDown: x = float(1 - 2 * phase);break;
  case TwSquare: x = phase < .5 ? 1.f : -1.f;break;
  case TwHold: { const bool now = phase < .5;if (now != upper || held == 0) { upper = now;held = random() * 2 - 1; } x = held;break; }   // (a new value every half cycle)
  default: x = look(tables().wave[wave], float(phase) * Steps);break;
  }
  phase += phaseStep;if (phase >= 1) phase -= std::floor(phase);
  // every wave through a one-pole low-pass: at 100 Hz (S&H at 20 kHz). Its OSC is dark for it
  wave100 = x + (wave100 - x) * (wave == TwHold ? holdPole : pole);
  // FUZZY: a slow sine, its own rate wandering between 1 and 5 Hz
  fuzz.phase += fuzz.hz / coreRate;
  if (fuzz.phase >= .5f) { fuzz.phase -= .5f;fuzz.held = random() * 2 - 1; }
  fuzz.smooth = fuzz.held + (fuzz.smooth - fuzz.held) * pole;
  fuzzPhase += (3 + 2 * fuzz.smooth) / coreRate;if (fuzzPhase >= 1) fuzzPhase -= 1;
  const float s = look(tables().wave[TwSine], fuzzPhase * Steps);
  fuzzSine = s + (fuzzSine - s) * pole;
  return wave100 * .5f + .5f + fuzzSine * fuzzy.next();
}

// One sample at the oversampled rate, both channels: a in, the wet signal out.
void TestyVoice::core(const TestyPatch &p, bool sidechain, float *a, const float *b) {
  const float gen = generator(p.choice(TvWave));
  if (p.choice(TvRoulette) && !(coreAt++ & 15)) {   // ROULETTE: the generator turns both selectors
    argument = int(std::lround(std::clamp(1 - gen, 0.f, 1.f) * (TestyArguments - 1)));
    function = int(std::lround(std::clamp(gen, 0.f, 1.f) * (TestyFunctions - 1)));
  }
  seen.generator = gen;
  const float gB = gainB.next(), tr = trim.next(), sc = soft.next(), on = filterOn.next();
  const float mc = toCutoff.next(), mr = toResonance.next();
  // the filter follows the generator over 10 ms
  const int kind = p.choice(TvFilter), mode = kind / 2, ramp = int(coreRate * .01f);
  const float at = std::clamp(cutoffAim + mc * gen, 0.f, 1.f);
  cutoff.aim(look(tables().cutoff, at * (Steps - .01f)), ramp);
  resonance.aim(std::clamp(resonanceAim + mr * gen, 0.f, 1.f) * (mode >= 2 && mr == 0 ? .98f : 1.f), ramp);
  if (on > 0) {
    const float f = cutoff.next(), q = resonance.next();
    if (f != tunedHz || q != tunedRes) { poles[0].tune(coreRate, f, q);poles[1].g = poles[0].g;poles[1].r = poles[0].r;poles[1].d = poles[0].d;tunedHz = f;tunedRes = q; }
  }
  seen.cutoff = at;
  // each input's level wanders towards its sag, with a grain of noise on the way (a FUNCTION of slope hears that grain)
  for (int s = 0; s < 2; ++s) for (int c = 0; c < 2; ++c)
    level[s][c] += (sagTo[s][c] - random() * (s ? .1502f : .1505f) * (c ? .0088f : .0096f) - level[s][c]) * sagStep[s][c];
  const float own = gen * tr * gB * Span + Floor;
  for (int c = 0; c < 2; ++c) {
    float low, band, high;
    float x = volts(a[c]) * level[0][c], y = (sidechain ? volts(b[c]) * gB : own) * level[1][c];
    inA.run(x, c, low, band, high);x = low;
    inB.run(y, c, low, band, high);y = low;
    float v = argue(argument, x, y);
    switch (function) {
    case TfLog: v = volts(std::log(v) / 2.7182817f + 1);break;
    case TfRoot: v = root(v);break;
    case TfSquare: v *= v;break;
    case TfSlopeSoft: { const float was = slope[0][c];slope[0][c] = v;v = (was - v) * coreRate * .001f;break; }
    case TfSlope: { const float was = slope[1][c];slope[1][c] = v;v = (was - v) * coreRate;break; }
    default: break;
    }
    highpass.run(audio(v), c, low, band, high);
    float w = high;
    if (on > 0) for (int k = 0; k <= (kind & 1); ++k) {
      poles[k].run(w, c, low, band, high);
      const float r = poles[k].r, f = mode == 0 ? low : mode == 1 ? high : mode == 2 ? r * band : w - r * band;
      w += (f - w) * on;
    }
    if (sc > 0) w += (std::tanh(w) - w) * sc;
    a[c] = w;
  }
}

void TestyVoice::render(const TestyPatch &p, const TestyCtx &ctx, float *out, int n) {
  const auto &t = tables();
  const int stages = std::clamp(p.choice(TvOversample), 0, TestyOversamples - 1);
  const bool fresh = factor < 0;
  if (stages != factor) {   // another rate: its filters from silence, under a short fade
    factor = stages;coreRate = rate * float(1 << stages);
    pole = float(std::exp(-Tau * 100 / coreRate));holdPole = float(std::exp(-Tau * 20000 / coreRate));
    inA = inB = highpass = poles[0] = poles[1] = Svf{};tunedHz = tunedRes = -1;
    inA.tune(coreRate, 16000, .01f);inB.tune(coreRate, 15959, .01f);highpass.tune(coreRate, 19.9f, .01f);
    for (auto &h : stageA) h = Half{};
    for (auto &h : stageB) h = Half{};
    fraction[0] = fraction[1] = 0;
    fade.now = 0;fade.to = 0;fade.left = 0;
  }
  const int ramp = fresh ? 0 : int(rate * .01f);
  auto moved = [&](int value, int m) { return std::clamp(p.v[size_t(value)] + ctx.macro[size_t(m)], 0.f, 1.f); };
  fade.aim(1, int(rate * (fresh ? .15f : .03f)));
  gainA.aim(testyGain(moved(TvGainA, 0)), ramp);gainB.aim(testyGain(moved(TvGainB, 1)), ramp);
  trim.aim(testyTrim(p.v[TvTrim]), ramp);output.aim(testyGain(p.v[TvOutput]), ramp);
  mix.aim(moved(TvMix, 8), ramp);soft.aim(float(p.choice(TvSoftClip)), ramp);filterOn.aim(float(p.choice(TvFilterOn)), ramp);
  fuzzy.aim(moved(TvFuzzy, 3) * .125f, ramp);
  cutoffAim = moved(TvCutoff, 4);resonanceAim = moved(TvResonance, 5);
  toCutoff.aim(moved(TvToCutoff, 6) * 2 - 1, ramp);toResonance.aim(moved(TvToResonance, 7) * 2 - 1, ramp);
  if (!p.choice(TvRoulette)) { argument = p.choice(TvArgument);function = p.choice(TvFunction); }
  if (fresh) { cutoff.aim(testyCutoffHz(cutoffAim), 0);resonance.aim(resonanceAim, 0); }
  still = !ctx.running;
  if (!still) frequency(p, ctx);
  // the inputs' own small unsteadiness: each channel's voltage sags by about 1 %, wandering slowly
  for (int s = 0; s < 2; ++s) for (int c = 0; c < 2; ++c) {
    auto &w = drift[s][c];
    w.phase += w.hz * float(n) / rate;
    if (w.phase >= .5f) { w.phase = std::fmod(w.phase, .5f);w.held = random() * 2 - 1; }
    const float sag = (s ? .1502f : .1505f) * ((w.held * .5f + .5f) * (c ? .08976f : .0996f));
    sagTo[s][c] = 1 - sag;sagStep[s][c] = 1 / (coreRate * (c ? .5f : .5678f));
  }
  const float turn = (1 - t.fraction[stages]) / (1 + t.fraction[stages]);
  // the last high-pass: 15.9 Hz, two poles
  const double g = std::tan(M_PI * 15.9 / rate), q = 1 / .707, b0 = 1 / (1 + g * (g + q)), a1 = 2 * (g * g - 1) * b0, a2 = (1 - g * q + g * g) * b0;
  for (int f = 0; f < n; ++f) {
    const float in[2] = {ctx.a ? ctx.a[f * 2] : 0.f, ctx.a ? ctx.a[f * 2 + 1] : 0.f}, gA = gainA.next();
    float a[16][2], b[16][2];
    for (int c = 0; c < 2; ++c) { a[0][c] = in[c] * gA;b[0][c] = ctx.b ? ctx.b[f * 2 + c] : 0.f;dry[c][dryAt] = in[c]; }
    // up, a stage at a time: each sample becomes two (the last first, in place)
    for (int s = 0; s < stages; ++s) {
      const int count = 1 << s;
      float from[8][2];
      for (int pass = 0; pass < (ctx.sidechain ? 2 : 1); ++pass) {
        auto &line = pass ? b : a;auto &half = pass ? stageB[s] : stageA[s];
        std::memcpy(from, line, sizeof(float) * 2 * size_t(count));
        for (int i = 0; i < count; ++i) for (int c = 0; c < 2; ++c) {
          float x = from[i][c], y = x;
          for (int k = 0; k < 7; k += 2) x = allpass(x, t.up[k], half.up[c][k]);
          for (int k = 1; k < 7; k += 2) y = allpass(y, t.up[k], half.up[c][k]);
          line[2 * i][c] = x;line[2 * i + 1][c] = y;
        }
      }
    }
    for (int i = 0; i < 1 << stages; ++i) core(p, ctx.sidechain, a[i], b[i]);
    for (int s = stages - 1; s >= 0; --s) for (int i = 0; i < 1 << s; ++i) for (int c = 0; c < 2; ++c) {
      auto &half = stageA[s];
      float x = a[2 * i][c], y = a[2 * i + 1][c];
      for (int k = 0; k < 6; k += 2) x = allpass(x, t.down[k], half.down[c][k]);
      for (int k = 1; k < 6; k += 2) y = allpass(y, t.down[k], half.down[c][k]);
      a[i][c] = (x + half.late[c]) * .5f;half.late[c] = y;
    }
    const float m = mix.next(), o = output.next(), fd = fade.next();
    for (int c = 0; c < 2; ++c) {
      float w = stages ? allpass(a[0][c], turn, fraction[c]) : a[0][c];
      const double x = double(w) * o, y = b0 * x + dc[c][0];
      dc[c][0] = dc[c][1] - 2 * b0 * x - a1 * y;dc[c][1] = b0 * x - a2 * y;
      w = std::clamp(float(y), -2.f, 2.f);
      const float d = dry[c][(dryAt + 8 - t.latency[stages]) & 7];
      out[f * 2 + c] = (d + (w - d) * m) * fd;
      if (!std::isfinite(out[f * 2 + c])) { out[f * 2 + c] = 0;dc[c][0] = dc[c][1] = 0;inA = inB = highpass = poles[0] = poles[1] = Svf{};tunedHz = -1;factor = -1; }
    }
    dryAt = (dryAt + 1) & 7;
    if (++scopeSkip >= 8) {   // what the screen draws
      scopeSkip = 0;
      const size_t k = size_t(scopeAt);scopeAt = (scopeAt + 1) % TestyScope;
      seen.a[k] = in[0] * gA;seen.b[k] = ctx.sidechain ? b[0][0] : seen.generator * 2 - 1;seen.out[k] = out[f * 2];
    }
  }
  ++seen.serial;
}
} // namespace amalthea
