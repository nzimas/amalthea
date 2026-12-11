#include "dj_filter.hpp"
#include <algorithm>
#include <cmath>

namespace amalthea {

DjFilterControl &djFilter() {
  static DjFilterControl c;
  return c;
}

namespace {
constexpr float Pi = 3.14159265f;
constexpr float Detent = 0.06f;            // the neutral zone, in value units (~30 degrees of turn)
constexpr float PerRadian = 1.f / (3 * Pi);   // a turn and a half from neutral to an end
}

bool DjKnob::move(float nx, float ny) {
  x = nx; y = ny;
  const float r = std::sqrt(x * x + y * y);
  if (r < 0.6f) { valid = false; return false; }   // (near the middle the angle means nothing: the knob rests)
  const float angle = std::atan2(y, x);
  bool moved = false;
  if (valid) {
    float d = angle - last;
    if (d > Pi) d -= 2 * Pi; else if (d < -Pi) d += 2 * Pi;
    // counter-clockwise (the angle grows) goes towards the low pass
    const float before = acc;
    acc = std::clamp(acc - d * PerRadian, -1 - Detent, 1 + Detent);
    moved = acc != before;
  }
  last = angle; valid = true;
  return moved;
}

float DjKnob::value() const {
  const float m = std::fabs(acc) - Detent;
  if (m <= 0) return 0;
  return std::copysign(m > 0.9999f ? 1.f : m, acc);
}

void DjFilter::reset() {
  for (auto &s : a) s = Svf{};
  for (auto &s : b) s = Svf{};
  v = 0; wet = 0; count = 0;
}

void DjFilter::coefficients(float rate) {
  const float t = std::fabs(v), top = 0.45f * rate;
  auto g = [&](float hz) { return std::tan(Pi * std::min(hz, top) / rate); };
  auto k = [](float q) { return 1.f / q; };
  if (v <= 0) {   // low pass: 20 kHz down to 50 Hz, resonance rising to Q 3
    lowSide = true; stageB = false;
    ga = g(20000.f * std::pow(50.f / 20000.f, t));
    ka = k(0.707f + 2.3f * std::pow(t, 1.5f));
  } else {        // a high-pass edge rising from 20 Hz to 8 kHz; a low-pass edge closing to 1.5 kHz at half way
                  // (the band pass), then opening again (the high pass)
    lowSide = false; stageB = true;
    ga = g(20.f * std::pow(8000.f / 20.f, t));
    ka = k(0.707f + 2.0f * std::pow(t, 1.5f));
    const float hi = t < 0.5f ? 20000.f * std::pow(1500.f / 20000.f, t / 0.5f) : 1500.f * std::pow(20000.f / 1500.f, (t - 0.5f) / 0.5f);
    gb = g(hi);
    kb = k(0.707f + 1.0f * std::sin(Pi * t));
  }
}

template <class Get> void DjFilter::run(int frames, int channels, float target, float rate, Get get) {
  channels = std::min(channels, MaxChannels);
  target = std::clamp(target, -1.f, 1.f);
  if (v == 0 && wet == 0 && target == 0) return;   // neutral and settled: untouched (a true bypass)
  const float vc = 1 - std::exp(-1 / (rate * 0.025f));
  for (int f = 0; f < frames; ++f) {
    // (crossing neutral the smoothed value passes 0, where the wet share is 0: the stages switch unheard)
    v += vc * (target - v);
    if (std::fabs(v - target) < 1e-5f) v = target;
    const float wantWet = std::min(1.f, std::fabs(v) * 25.f);
    wet += vc * (wantWet - wet);
    if (wet < 1e-5f && wantWet == 0) wet = 0;
    if (count-- <= 0) { coefficients(rate); count = 15; }
    const float a1 = 1 / (1 + ga * (ga + ka)), a2 = ga * a1, a3 = ga * a2;
    const float b1 = 1 / (1 + gb * (gb + kb)), b2 = gb * b1, b3 = gb * b2;
    for (int c = 0; c < channels; ++c) {
      float &x = get(c, f);
      const float dry = x;
      // stage A (Simper's state-variable filter)
      Svf &s = a[c];
      const float v3 = dry - s.ic2, v1 = a1 * s.ic1 + a2 * v3, v2 = s.ic2 + a2 * s.ic1 + a3 * v3;
      s.ic1 = 2 * v1 - s.ic1; s.ic2 = 2 * v2 - s.ic2;
      float y = lowSide ? v2 : dry - ka * v1 - v2;
      if (stageB) {
        Svf &u = b[c];
        const float w3 = y - u.ic2, w1 = b1 * u.ic1 + b2 * w3, w2 = u.ic2 + b2 * u.ic1 + b3 * w3;
        u.ic1 = 2 * w1 - u.ic1; u.ic2 = 2 * w2 - u.ic2;
        y = w2;
      }
      x = dry + wet * (y - dry);
    }
  }
  if (v == 0 && wet == 0) reset();   // back at neutral: the next turn starts from silence in the stages
}

void DjFilter::process(float *io, int frames, int channels, float value, float rate) {
  run(frames, channels, value, rate, [&](int c, int f) -> float & { return io[f * channels + c]; });
}
void DjFilter::process(float *const *ch, int frames, int channels, float value, float rate) {
  run(frames, channels, value, rate, [&](int c, int f) -> float & { return ch[c][f]; });
}

} // namespace amalthea
