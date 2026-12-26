#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// What VAULT's circuit models share (ARP 2600, VCS3): fast curves, an edge inside a sample, halving the rate, a spring.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>
namespace amalthea::vault_parts {
inline float exp2f_(float x) {           // within 0.02 cents
  x = std::clamp(x, -30.f, 30.f); const float f = std::floor(x), r = x - f; const int32_t i = (int32_t(f) + 127) << 23; float b; std::memcpy(&b, &i, 4);
  return b * (1.f + r * (.693147182f + r * (.240226462f + r * (.0555032f + r * (.0096820f + r * .0012416f + r * r * .0001995f)))));
}
inline float tanh_(float x) { x = std::clamp(x, -4.97f, 4.97f); const float q = x * x; return x * (135135 + q * (17325 + q * (378 + q))) / (135135 + q * (62370 + q * (3150 + q * 28))); }
inline float bent(float x) { const float q = std::min(x * x, 24.7f); return (135135 + q * (17325 + q * (378 + q))) / (135135 + q * (62370 + q * (3150 + q * 28))); }   // tanh(x) / x
inline float tan_(float x) { const float q = x * x; return x * (15 - q) / (15 - 6 * q); }

// An edge inside a sample, told to the one before it and the one after (held back by one).
struct Edge { float hold = 0, add = 0;
  void jump(float h, float ago) { ago = std::clamp(ago, 0.f, 1.f); hold += h * ago * ago * .5f; add -= h * (1 - ago) * (1 - ago) * .5f; }
  void bend(float s, float ago) { ago = std::clamp(ago, 0.f, 1.f); const float b = 1 - ago; hold += s * ago * ago * ago * (1 / 6.f); add += s * b * b * b * (1 / 6.f); }   // a corner: s, how much steeper a sample
  float next(float v) { const float o = hold; hold = v + add; add = 0; return o; } };
struct Half {   // half the rate again: 31 taps
  std::array<float, 64> z{}; int at = 0;
  float put(float a, float b) {
    static const std::array<float, 8> h = [] { std::array<float, 8> q{}; float s = .5f; for (int k = 0; k < 8; ++k) { const float n = float(2 * k + 1), w = .42f + .5f * std::cos(3.14159265f * n / 16) + .08f * std::cos(2 * 3.14159265f * n / 16); q[size_t(k)] = (k & 1 ? -1.f : 1.f) / (3.14159265f * n) * w; s += 2 * q[size_t(k)]; } for (float &v : q) v /= s; return q; }();
    at = (at + 2) & 31; z[size_t(at)] = z[size_t(at + 32)] = a; z[size_t(at + 1)] = z[size_t(at + 33)] = b; const float *c = &z[size_t(at + 1 + 32 - 15)]; float o = c[0] * .5f; for (int k = 0; k < 8; ++k) o += h[size_t(k)] * (c[-(2 * k + 1)] + c[2 * k + 1]); return o;
  }
  void clear() { z.fill(0); }
};
// A pair of springs: a chirp (low sounds run ahead of high ones) going back and forth, darker each way.
struct Spring {
  static constexpr int Size = 4096, Stages = 24; std::vector<float> line = std::vector<float>(Size); std::array<std::array<float, 4>, Stages> z{}; int at = 0, length = 1900, slot = 0; float lp = 0, hp = 0, lfo = 0, coef = .62f, back = .74f;
  void clear() { std::fill(line.begin(), line.end(), 0.f); for (auto &q : z) q.fill(0); lp = hp = 0; }
  float run(float x, float turn) {
    const float far = float(length) + 2.2f * turn; const int k = int(far); const float f = far - float(k), a = line[size_t((at - k) & (Size - 1))], b = line[size_t((at - k - 1) & (Size - 1))]; float e = a + (b - a) * f;
    lp += (e - lp) * .42f; hp += (lp - hp) * .011f; e = lp - hp; const float o = e; float y = x - e * back; slot = (slot + 1) & 3; const size_t s = size_t(slot);
    for (auto &q : z) { const float d = q[s], v = y + coef * d; y = d - coef * v; q[s] = v; }   // (stretched all-passes: the chirp under about 5 kHz)
    at = (at + 1) & (Size - 1); line[size_t(at)] = y; return o;
  }
};
} // namespace amalthea::vault_parts
