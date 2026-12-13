// SPDX-License-Identifier: GPL-3.0-or-later
// GONG's Howl and Chains (docs/GONG.md): the Gong Amp handoff's procedural stages (gongamp_excitation.cpp, recovered
// from 0x9387c), kept as they are. Howl: the pair's envelope to the fourth power opens filtered noise into a short
// delay swung by a slow wave. Chains: the envelope gates filtered noise tuned by the input's pitch (autocorrelation),
// two square-table oscillators, and for Chain 1 the plug-in's looping recording.
#include "attic_gong.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>

namespace amalthea {
namespace attic {
namespace {
constexpr int Rate = GongRate;
constexpr double Pi = 3.141592653589793;
constexpr double Tau = 2. * Pi;
constexpr double Pole = 0.9858534308027079;
} // namespace

float GongExcitation::random(uint64_t &seed) {
  seed = (0x5deece66dull * seed + 0xb) & 0xffffffffffffull;
  return std::min(float(uint32_t(seed >> 16)) * 0x1p-32f, .9999999f);
}

float GongExcitation::Noise::next() {
  const uint32_t now = second;
  first ^= second;
  second += first;
  int32_t signedValue;
  std::memcpy(&signedValue, &now, sizeof now);
  return float(signedValue) * 0x1p-31f;
}

void GongExcitation::Hold::renew() {
  values[0] = 2.f * random(seed) - 1.f;
  values[1] = 2.f * random(seed) - 1.f;
}

float GongExcitation::Hold::next() {
  if (phase >= 1.f) { phase -= 1.f; renew(); }
  const float value = values[phase >= .5f];
  phase += frequency / float(Rate);
  filtered = std::fma(Pole, filtered, (1. - Pole) * value);
  return float(filtered);
}

void GongExcitation::Filter::prepare(double initialF, double initialQ) {
  f = targetF = initialF;
  q = targetQ = initialQ;
}

void GongExcitation::Filter::tune(double hz, double resonance) {
  hz = std::clamp(hz, 1., 22000.);
  resonance = std::clamp(resonance, .1, 10.);
  if (hz != targetF) { targetF = hz; fLeft = Rate; df = (hz - f) / Rate; }
  if (resonance != targetQ) { targetQ = resonance; qLeft = Rate; dq = (resonance - q) / Rate; }
}

float GongExcitation::Filter::next(float value) {
  if (fLeft > 0) f = --fLeft == 0 ? targetF : f + df;
  if (qLeft > 0) q = --qLeft == 0 ? targetQ : q + dq;
  const double k = std::tan(Pi * f / Rate);
  const double k2 = k * k, damp = k / q;
  const double norm = 1. / (damp + 1. + k2);
  const double b0 = damp * norm, a1 = 2. * (k2 - 1.) * norm, a2 = (1. - damp + k2) * norm;
  const double output = std::fma(b0, double(value), z1);
  z1 = std::fma(-a1, output, z2);
  z2 = std::fma(-a2, output, -b0 * value);
  return float(output);
}

float GongExcitation::pitch(const float *signal, int frames) {
  // 0xa6368 autocorrelates through a zero-padded FFT; over 64 frames the direct sum leaves the same positive-lobe search
  std::array<float, 128> r{};
  for (int lag = 0; lag < frames; ++lag)
    for (int i = 0; i + lag < frames; ++i)
      r[size_t(lag)] += signal[i] * signal[i + lag];
  int i = 0;
  while (i < 42 && r[size_t(i)] > 0.f) ++i;
  while (i < 127 && r[size_t(i)] <= 0.f) ++i;
  std::array<float, 128> interpolated{}, strength{};
  int count = 0;
  int peak = -1;
  float strongest = 0.f;
  for (; i < 127; ++i) {
    if (r[size_t(i - 1)] < r[size_t(i)] && r[size_t(i)] >= r[size_t(i + 1)] && (peak < 0 || r[size_t(peak)] < r[size_t(i)])) peak = i;
    if (r[size_t(i + 1)] > 0.f || peak < 0) continue;
    if (r[size_t(peak)] > .5f) {
      const float slope = r[size_t(peak - 1)] - r[size_t(peak + 1)];
      const float curvature = r[size_t(peak - 1)] + r[size_t(peak + 1)] - 2.f * r[size_t(peak)];
      const float height = curvature == 0.f ? r[size_t(peak)] : r[size_t(peak)] - slope * slope / (8.f * curvature);
      const float position = curvature == 0.f ? float(peak) : float(peak) + slope / (2.f * curvature);
      interpolated[size_t(count)] = position;
      strength[size_t(count++)] = height;
      strongest = std::max(strongest, height);
    }
    peak = -1;
  }
  for (int k = 0; k < count; ++k)
    if (strength[size_t(k)] >= .93f * strongest) return float(Rate) / interpolated[size_t(k)];
  return -1.f;
}

float GongExcitation::envelope(float input, double &state, double attack, double release) {
  const double magnitude = std::abs(input);
  state = std::fma(state - magnitude, magnitude > state ? attack : release, magnitude);
  return float(state);
}

float GongExcitation::squareTable(float &phase, float rate, double &state) {
  const int index = int(phase);
  const auto value = [](int i) { return i < 512 ? 1.f : (i < 1024 ? -1.f : 0.f); };
  const float fraction = phase - float(index);
  const float input = std::fma(fraction, value(index + 1), (1.f - fraction) * value(index));
  phase += std::max(.01f, rate) * (1024.f / Rate);
  if (phase >= 1024.f) phase -= 1024.f;
  state = std::fma(Pole, state, (1. - Pole) * input);
  return float(state);
}

void GongExcitation::prepare(uint64_t seed, std::size_t sampleFrames, bool high, bool pillow) {
  howlRand_ = seed;
  howlNoise_ = {uint32_t(seed) | 1u, uint32_t(seed >> 16) ^ 1u};
  chainNoise_ = {uint32_t(seed >> 8) | 1u, uint32_t(seed >> 24) ^ 1u};
  howlHold_.seed = seed + 1;
  howlHold_.frequency = 1.5f;
  howlHold_.renew();
  for (int i = 0; i < 2; ++i) {
    chainHold_[i].seed = seed + 2 + uint64_t(i);
    chainHold_[i].frequency = i == 0 ? 1.f : 1.5f;
    chainHold_[i].renew();
  }
  if (sampleFrames > 100) loopPosition_ = std::size_t(random(howlRand_) * float(sampleFrames - 100)) + 1;
  chainRelease_ = std::pow(.01, 1. / ((pillow ? 700. : 1600.) + (high ? 500. : 0.)) / 44.1);
  chainFilter_[0].prepare(500., 1.);
  chainFilter_[1].prepare(1500., 1.);
  chainFilter_[2].prepare(5000., .707);
  howlFilter_.prepare(2500., .707);
}

void GongExcitation::chains(float *left, float *right, int frames, bool chain1, bool chain2, bool pillow, const std::vector<float> &loop) {
  const float detected = pitch(left, frames);
  const float pitchPosition = detected <= 0.f ? .001f : (std::log(detected) - 2.9957323f) / 6.907755f;
  const double center[] = {1200. + 500. * pitchPosition, 2000. + 1500. * pitchPosition, 4200. + 2000. * pitchPosition};
  for (int i = 0; i < frames; ++i) {
    const float level = 3.f * envelope(left[i] + right[i], chainEnvelope_, .999791170552305, chainRelease_);
    const float energy = level * level;
    if (energy <= .015f) continue;
    const float slow = (chainHold_[0].next() + 1.f) * .5f;
    const float wave = squareTable(chainPhase_[0], 6.f * pitchPosition + .5f + 4.f * slow, chainWave_[0]);
    const float envelopeGain = energy > .15f ? .15f : energy - .015f;
    float recorded = 0.f;
    if (!loop.empty()) {
      if (loopPosition_ >= loop.size()) loopPosition_ = 0;   // (a loop of another length than the one prepared for)
      recorded = loop[loopPosition_];
      if (++loopPosition_ == loop.size()) loopPosition_ = 0;
    }
    const float noise = chainNoise_.next() * envelopeGain;
    chainFilter_[0].tune(center[0], double(.5f - energy) + .5);
    chainFilter_[1].tune(center[1], double(.7f - 3.f * energy) + .5);
    chainFilter_[2].tune(center[2], double(.5f - energy) + .5);
    const float noiseSum = chainFilter_[0].next(noise) + chainFilter_[1].next(noise);
    const float slow2 = (chainHold_[1].next() + 1.f) * .5f;
    const float wave2 = squareTable(chainPhase_[1], 9.f * pitchPosition + 3.f + 4.f * slow2, chainWave_[1]);
    const float secondNoise = chainFilter_[2].next(chainNoise_.next() * envelopeGain);
    const float sample = energy * recorded * 3.f;
    const float first = wave * sample * .8f + sample * .2f + noiseSum * .65f + wave * noiseSum * .37f;
    const float second = (wave2 * secondNoise * .37f + secondNoise * .82f) * .45f;
    const float extra = (.907f * (float(chain1) * first + float(chain2) * second)) * (pillow ? .845f : 1.f);
    left[i] += extra;
    if (left != right) right[i] += extra;
  }
}

void GongExcitation::howl(float *left, float *right, int frames) {
  for (int i = 0; i < frames; ++i) {
    const float e = 3.f * envelope(left[i] + right[i], howlEnvelope_, .999582384714348, .999825972431554);
    const float hold = howlHold_.next();
    const float amplitude = std::max(0.f, std::pow(e, 4.f) * .15f - .33f);
    const float spread = 1.f - .93f * random(howlRand_);
    const float noise = howlNoise_.next();
    howlFilter_.tune(1000.f + amplitude * random(howlRand_) * 1500.f, .808f - amplitude * amplitude);
    const float generated = howlFilter_.next(std::min(.15f, amplitude) * noise * spread) * .5f;
    float delayTarget = 0.f;
    if (e > .25f) {
      const double frequencyTarget = std::max(.01, .5 * double(e));
      howlFrequency_ += (frequencyTarget - howlFrequency_) / 2205.0;
      if (hold != howlGainTarget_) {
        howlGainTarget_ = hold;
        howlGainLeft_ = 2205;
        howlGainStep_ = (hold - howlGain_) / 2205.f;
      }
      if (howlGainLeft_ > 0) howlGain_ = --howlGainLeft_ ? howlGain_ + howlGainStep_ : howlGainTarget_;
      const double wave = std::pow(howlPhase_ + 1., -howlPhase_) * 2. - 1.;
      howlPhase_ += Tau * howlFrequency_ / Rate;
      if (howlPhase_ >= Tau) howlPhase_ -= Tau;
      howlWave_ = std::fma(Pole, howlWave_, (1. - Pole) * wave * howlGain_);
      delayTarget = float((howlWave_ * .5 + .5) * .0055 * Rate);
    }
    if (delayTarget != delayTarget_) {
      delayTarget_ = delayTarget;
      delayLeft_ = 4410;
      delayStep_ = (delayTarget_ - delay_) / 4410.f;
    }
    if (delayLeft_ > 0) delay_ = --delayLeft_ ? delay_ + delayStep_ : delayTarget_;
    const unsigned delaySamples = unsigned(delay_);
    const float fraction = delay_ - float(delaySamples);
    float *pair[] = {left, right};
    for (unsigned c = 0; c < (left == right ? 1u : 2u); ++c) {
      auto &ring = howlDelay_[c];
      ring[cursor_] = pair[c][i] + generated;
      const float direct = ring[(cursor_ - delaySamples) & 511u];
      pair[c][i] = std::fma(fraction, ring[(cursor_ - delaySamples - 1) & 511u] - direct, direct);
    }
    cursor_ = (cursor_ + 1) & 511u;
  }
}

} // namespace attic
} // namespace amalthea
