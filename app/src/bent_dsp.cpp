// BENT (bent_dsp.hpp). The translated processing is kept as it was matched; only its names are Amalthea's.
#include "bent_dsp.hpp"

#include <algorithm>
#include <cmath>

#if defined(__SSE__)
#include <xmmintrin.h>
#endif

namespace amalthea {
namespace {

constexpr double Pi = 3.141592653589793;
constexpr double TauExact = 6.283185307179586;
constexpr float Tau = float(TauExact);
constexpr double Bias = 1e-15;

// Preserve the host's floating-point controls outside this render.
class FlushSubnormals {
public:
#if defined(__aarch64__)
  FlushSubnormals() noexcept {
    asm volatile("mrs %0, fpcr" : "=r"(previous_));
    const auto enabled = previous_ | (1ul << 24);
    asm volatile("msr fpcr, %0" : : "r"(enabled) : "memory");
  }
  ~FlushSubnormals() { asm volatile("msr fpcr, %0" : : "r"(previous_) : "memory"); }
private:
  unsigned long previous_;
#elif defined(__SSE2__)
  FlushSubnormals() noexcept : previous_(_mm_getcsr()) { _mm_setcsr(previous_ | 0x8040u); }
  ~FlushSubnormals() { _mm_setcsr(previous_); }
private:
  unsigned previous_;
#endif
};


float clampUnit(float x) noexcept { return std::clamp(x, -1.f, 1.f); }
float wrap(float p) noexcept {
  if (p >= 1.f) return p - 1.f;
  return p < 0.f ? p + 1.f : p;
}
float bent_lag(float value, float target, float g) noexcept {
  return std::fma(target - value, g, value);
}
float triangle(float p) noexcept {
  if (p <= .25f) return 4.f * p;
  if (p <= .75f) return std::fma(-4.f, p, 2.f);
  return std::fma(4.f, p, -4.f);
}
float wave(int shape, float p) noexcept {
  if ((0x323u >> shape) & 1u) p = wrap(p + .25f);
  switch (shape) {
  case 0: return std::cos(float(TauExact * double(p)));
  case 1: return triangle(p);
  case 2: return std::fma(-2.f, p, 1.f);
  case 3: return p <= .5f ? 1.f : -1.f;
  case 4: return p <= .25f ? 1.f : -1.f;
  case 5:
    if (p <= .125f) return 8.f * p;
    if (p <= .375f) return 1.f;
    if (p <= .625f) return std::fma(-8.f, p, 4.f);
    if (p <= .875f) return -1.f;
    return std::fma(8.f, p, -8.f);
  case 6: return std::fma(p <= .5f ? std::fma(-2.f, p, 1.f) : std::fma(2.f, p, -2.f), .5f, .5f);
  case 7: {
    const float x = 4.f * p;
    if (p <= .5f) {
      const float y = std::fma(x, x - 1.f, -(x - 1.f));
      return std::fma(-y, y, 1.f);
    }
    const float y = (x - 3.f) * (x - 3.f);
    return std::fma(y, y, -1.f);
  }
  case 8: {
    const float y = triangle(p);
    return y * y * y;
  }
  case 9: return std::tanh(std::fma(6.f, p, -3.f));
  case 10: return std::fma(std::exp(-5.f * p), 1.0067836f, -.0067836544f);
  case 11:
    if (p <= .5f) return std::pow(2.f * p, 0x1.55553ep-2f);
    p = 2.f - 2.f * p;
    return p * p * p;
  case 12:
    if (p <= .375f || p > .625f) return 0.f;
    return std::fma(-.5f, p <= .5f ? std::fma(-16.f, p, 7.f) : std::fma(16.f, p, -9.f), .5f);
  case 13: return p <= .333333f ? 1.f : p <= .666666f ? .5f : 0.f;
  case 14: return p <= .25f ? 1.f : p <= .5f ? .6666665f : p <= .75f ? .3333335f : 0.f;
  }
  return 0.f;
}

} // namespace

std::array<float, 4> BentDsp::OversampleFilter::run(
    const std::array<float, 4> &input, float g) noexcept {
  std::array<float, 4> output{};
  for (int phase = 0; phase < 4; ++phase) {
    float x = input[phase];
    float high = 0.f;
    for (int i = 0; i < 3; ++i) {
      auto &s = stage[i];
      for (int pass = 0; pass < 2; ++pass) {
        s.low = std::fma(s.band, g, s.low);
        high = x - (s.band + s.low);
        s.band = std::fma(high, g, s.band);
      }
      x = s.low;
    }
    // The final section reads the extrapolated band from section three.
    const float extra = std::fma(high, g, stage[2].band);
    auto &s = stage[3];
    const float drive = extra + s.band;
    s.low = std::fma(drive, g, s.low);
    s.band = std::fma(x - (extra + s.low), g, extra);
    output[phase] = s.low;
  }
  return output;
}

float BentDsp::Channel::circuit(float input, float g, float k,
                                     float damping, bool modeB) noexcept {
  auto signal = up.run({input, 0.f, 0.f, 0.f}, g);
  const float retain = std::fma(-k, damping, 1.f);
  for (float &sample : signal) {
    const float xNext = std::fma(k, clampUnit(sample * 4.f), std::fma(retain, x, -(y * k)));
    const float yNext = std::fma(retain, y, -(xNext * k));
    const bool resetX = std::fabs(xNext) > 1.f;
    const bool resetY = std::fabs(yNext) > 1.f;
    x = resetX || (!modeB && resetY) ? 0.f : xNext;
    y = resetY || (!modeB && resetX) ? 0.f : yNext;
    sample = y;
  }
  return down.run(signal, g)[0];
}

float BentDsp::Channel::multimode(float input, float g, float r,
                                       BentFilter mode, int stages) noexcept {
  const float feedback = r + g;
  const float divisor = std::fma(g, feedback, 1.f);
  const float inverse = 1.f / divisor;
  for (int i = 0; i < stages; ++i) {
    auto &s = filter[i];
    const float band = float(s.band + Bias);
    const float low = float(s.low + Bias);
    const float difference = input - std::fma(band, feedback, low);
    const float high = i == 0 ? difference / divisor : difference * inverse;
    const float nextBand = std::fma(g, high, band);
    const float nextLow = std::fma(g, nextBand, low);
    s.band = float(std::fma(g, high, nextBand) - Bias);
    s.low = float(std::fma(g, nextBand, nextLow) - Bias);
    switch (mode) {
    case BentFilter::bypass: break;
    case BentFilter::lowPass: input = nextLow; break;
    case BentFilter::highPass: input = high; break;
    case BentFilter::bandPass: input = nextBand; break;
    case BentFilter::notch: input = nextLow + high; break;
    case BentFilter::peaking: input = nextLow - high; break;
    }
  }
  return input;
}

float BentDsp::Gate::step(float input, float threshold, float attack,
                                float hold, float release) noexcept {
  if (std::fabs(input) > threshold) state = 1;
  switch (state) {
  case 1:
    env += attack;
    if (env >= 1.f) {
      state = 2;
      env = 1.f;
      counter = 0.f;
    }
    break;
  case 2:
    if (++counter > hold) state = 3;
    break;
  case 3:
    env = std::fma(-.01f - env, release, env);
    if (env <= 0.f) {
      state = 0;
      env = 0.f;
    }
    break;
  default: env = 0.f; break;
  }
  return env;
}

std::array<float, 2> BentDsp::Lfo::step(int waveform, float frequency, float spread,
                                            float invRate, float smooth) noexcept {
  std::array<float, 2> result{wave(waveform, phase), wave(waveform, wrap(phase + spread))};
  phase = wrap(std::fma(invRate, frequency, phase));
  for (int c = 0; c < 2; ++c) {
    auto &s = lag[c];
    if (!initialized) s.band = s.low = result[c];
    s.band = bent_lag(s.band, result[c], smooth);
    s.low = bent_lag(s.low, s.band, smooth);
    result[c] = s.low;
  }
  initialized = true;
  return result;
}

void BentDsp::Parameters::approach(const Parameters &target, float g) noexcept {
  bend = bent_lag(bend, target.bend, g);
  resonance = bent_lag(resonance, target.resonance, g);
  gate = bent_lag(gate, target.gate, g);
  level = bent_lag(level, target.level, g);
  filter = bent_lag(filter, target.filter, g);
  filterResonance = bent_lag(filterResonance, target.filterResonance, g);
  mix = bent_lag(mix, target.mix, g);
  for (int i = 0; i < 2; ++i) {
    depth[i] = bent_lag(depth[i], target.depth[i], g);
    frequency[i] = bent_lag(frequency[i], target.frequency[i], g);
    spread[i] = bent_lag(spread[i], target.spread[i], g);
  }
}

bool BentDsp::prepare(double rate, int channels) noexcept {
  count_ = 0;
  if (!std::isfinite(rate) || rate < 44100. || rate > 384000. || channels < 1 || channels > 8) return false;
  count_ = channels;
  const auto fs = float(rate);
  sampleRate_ = fs;
  invRate_ = 1.f / fs;
  bendScale_ = float(TauExact / (4. * fs));
  resample_ = std::sin(float(1.5707963267948966 / (4. * fs)) * 17500.f);
  parameterLag_ = float(1. - std::exp(-TauExact / double(fs * .25f)));
  lfoLag_ = 1.f - std::exp(-Tau / (fs * .001f));
  hold_ = fs * .025f;
  for (int i = 0; i < TableSize; ++i) tangent_[i] = std::tan((Tau / TableSize) * float(i));
  channels_ = {};
  gates_ = {};
  lfos_ = {};
  parameters_ = {};
  snapParameters_ = false;
  return true;
}

void BentDsp::reset() noexcept {
  // The processor reset entry point retains the oversampling filter memories.
  for (auto &channel : channels_) {
    channel.filter = {};
    channel.x = channel.y = 0.f;
  }
  for (auto &gate : gates_) {
    gate.env = 0.f;
    gate.state = 0;
  }
  for (auto &lfo : lfos_) {
    lfo.phase = 0.f;
    lfo.initialized = false;
  }
  snapParameters_ = true;
}

void BentDsp::render(float *const *audio, int frames, const BentPatch &patch,
                           BentTransport transport) noexcept {
  if (count_ == 0 || frames <= 0) return;
  [[maybe_unused]] const FlushSubnormals flush;
  const std::array lfop{patch.bendLfo, patch.filterLfo};
  const std::array<int, 2> shape{std::clamp(lfop[0].waveform, 0, 14), std::clamp(lfop[1].waveform, 0, 14)};
  Parameters target{
      std::clamp(patch.bendHz, 20.f, 20000.f),
      std::clamp(patch.bendResonancePercent, 0.f, 100.f) * .01f,
      std::clamp(patch.gateDb, -96.f, -12.f),
      std::clamp(patch.levelPercent, 0.f, 100.f) * .01f,
      std::clamp(patch.filterHz, 20.f, 20000.f),
      std::clamp(patch.filterResonancePercent, 0.f, 100.f) * .01f,
      std::clamp(patch.mixPercent, 0.f, 100.f) * .01f,
      {}, {}, {}};
  const double bpm = std::isfinite(transport.bpm) ? std::max(1., transport.bpm) : 120.;

  for (int i = 0; i < 2; ++i) {
    const auto &p = lfop[i];
    const float ratio = float(std::clamp(p.numerator, 1, 32)) / float(std::clamp(p.denominator, 1, 32));
    target.depth[i] = std::clamp(p.depthPercent, -100.f, 100.f) * .01f;
    target.frequency[i] = p.sync ? float(bpm) / (ratio * 240.f) : std::clamp(p.frequencyHz, -20.f, 20.f);
    target.spread[i] = std::clamp(p.stereoDegrees, -180.f, 180.f) * .0027777778f;
    auto &lfo = lfos_[i];
    if (p.sync && std::isfinite(transport.quarterNote)) {
      // The AU's stored tempo comparator remains at zero, so a playing host
      // supplies a new phase anchor at every block.
      const double cycleSamples = (double(sampleRate_) * 240.) / bpm;
      double sample = (transport.quarterNote * .25) * cycleSamples;
      if (sample < 0.) {
        sample = std::fmod(sample, cycleSamples);
        if (sample < 0.) sample += cycleSamples;
      }
      const float firstRate = snapParameters_ ? target.frequency[i]
                                             : bent_lag(parameters_.frequency[i], target.frequency[i], parameterLag_);
      lfo.phase = firstRate > 0.f
          ? float(std::fmod(sample * double(invRate_), 1. / double(firstRate)) * double(firstRate))
          : 0.f;
    }
  }

  if (snapParameters_) parameters_ = target;
  snapParameters_ = false;
  const int stages = std::clamp(patch.stages, 1, 4);
  for (int frame = 0; frame < frames; ++frame) {
    parameters_.approach(target, parameterLag_);
    const auto bend = lfos_[0].step(shape[0], parameters_.frequency[0], parameters_.spread[0], invRate_, lfoLag_);
    const auto cutoff = lfos_[1].step(shape[1], parameters_.frequency[1], parameters_.spread[1], invRate_, lfoLag_);
#ifdef __APPLE__
    const float threshold = __exp10f(parameters_.gate * .1f);
#else
    const float threshold = std::pow(10.f, parameters_.gate * .1f);
#endif
    const float damping = std::fma(-parameters_.resonance, .9f, .9f);
    const float wetMix = std::min(parameters_.mix * 2.f, 1.f);
    const float dryMix = std::min(std::fma(-2.f, parameters_.mix, 2.f), 1.f);
    float r = parameters_.filterResonance;
    for (int i = 1; i < stages; ++i) r *= .735f;
    if (patch.filter == BentFilter::peaking) r *= .5f;
    r = 1.f / std::fma(r, 3.5f, .5f);
    for (int c = 0; c < count_; c += 2) {
      const bool pair = c + 1 < count_;
      const float right = pair ? audio[c + 1][frame] : 0.f;
      const float env = gates_[c / 2].step(audio[c][frame] + right, threshold,
                                          invRate_ * 999.99994f, hold_, invRate_ * 20.f);
      for (int lane = 0; lane < (pair ? 2 : 1); ++lane) {
        auto &sample = audio[c + lane][frame];
        auto &channel = channels_[c + lane];
        const float hz = std::clamp(parameters_.bend * std::exp2(parameters_.depth[0] * 8.f * bend[lane]), 20.f, 20000.f);
        float wet = channel.circuit(sample, resample_, bendScale_ * hz, damping, patch.bendB) * env;
        if (patch.filter != BentFilter::bypass) {
          const float fhz = std::clamp(parameters_.filter * std::exp2(parameters_.depth[1] * 8.f * cutoff[lane]), 20.f, 20000.f);
          const float angle = float(double(fhz) * (Pi * double(invRate_)));
          constexpr float TableScale = 0x1.45f306p+8f;
          const auto index = int(TableScale * angle);
          const float fraction = std::fma(TableScale, angle, -float(index));
          const float g = bent_lag(tangent_[index], tangent_[index + 1], fraction);
          wet = channel.multimode(wet, g, r, patch.filter, stages);
        }
        sample = std::fma(wet * wetMix, parameters_.level, sample * dryMix);
      }
    }
  }
}

namespace {
#include "bent_presets.inc"
} // namespace
int bentPresets() { return BentPresetCount; }
const char *bentPresetName(int k) { return BentPresets[std::clamp(k, 0, BentPresetCount - 1)].name; }
BentPatch bentPreset(int k) { return BentPresets[std::clamp(k, 0, BentPresetCount - 1)].patch; }

} // namespace amalthea
