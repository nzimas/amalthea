#pragma once
// THRIFTY's five voices and the supply they share (thrifty.hpp). Needs nothing else of Amalthea.
//
// Each voice is a small circuit of oscillators that runs on a voltage of its own. The sequencer asks for that voltage
// (ten volts at most); the supply gives what it has. Every voice at work drains it, and it fills again at its own pace.
// An oscillator short of volts is quieter, and below a voltage of its own it stalls: the six of the hat stop one after
// another. Its pitch where it stalls is its pitch at ten volts, so that nothing slides.
//
// The oscillators are squares with their corners rounded (two-point polyBLEP) at twice the rate; volts are worked out
// every four frames.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
namespace amalthea {
constexpr int ThriftyVoices = 5;
enum ThriftyVoiceId : int { TkKick, TkHat, TkSnare, TkBlip, TkBass };
// The curve of one step, in eight-bit sums: `t` ticks after it began, 256 to a step. 0 .. 255.
// GATE: how long (eight ticks each). POKE: how high. TILT: falling (255), rising (0), flat (127). MELT: it breaks up. CHOP: on and off.
inline int thriftyCurve(int t, int gate, int poke, int tilt, int melt, int chop) {
  const int length = gate * 8;
  if (t < 0 || t >= length) return 0;
  const int rest = t % ((295 - melt) >> 2);
  int env = 255;
  if (tilt < 127) env = t * (255 - 2 * tilt) / length + 2 * tilt;
  else if (tilt > 127) env = 255 - t * (255 - 2 * (255 - tilt)) / length;
  if (chop && ((t / chop) & 1)) return 0;
  return ((((rest * melt) ^ poke) & 255) * env >> 8) * poke >> 8;
}
struct ThriftyKit {
  static constexpr int Frames = 4, Oscs = 17;
  static constexpr float Rate = 88200, Top = 10;
  // ---- what it is told
  struct Voice { float tune = 1, colour = .5f, thirst = 1, level = 1, pan = 0; };
  std::array<Voice, ThriftyVoices> voice{};
  float refill = .34f, hunger = 5;          // the supply: seconds to fill again; how small its tank is
  std::array<float, ThriftyVoices> ask{};   // volts the sequencer asks for
  // ---- what it does
  float tank = Top;
  std::array<float, ThriftyVoices> volts{};

  void clear() { const auto v = voice; const float r = refill, h = hunger; *this = ThriftyKit{}; voice = v; refill = r; hunger = h; }
  // Nothing to hear and nothing to come: the supply alone goes on filling.
  bool still() const {
    for (int i = 0; i < ThriftyVoices; ++i) if (volts[size_t(i)] > .02f || ask[size_t(i)] > 0) return false;
    return quiet > 4000;
  }
  // Four frames, stereo.
  void block(float *out) {
    if (still()) { std::fill(out, out + Frames * 2, 0.f); volts.fill(0); tank += (Top - tank) * std::min(1.f, Frames * 2 / (Rate * refill)); return; }
    std::array<float, ThriftyVoices> from = volts, slope{};
    supply();
    for (size_t i = 0; i < slope.size(); ++i) slope[i] = (volts[i] - from[i]) / (Frames * 2);
    tuned(from);
    const auto &h = half();
    for (int f = 0; f < Frames; ++f) {
      for (int o = 0; o < 2; ++o) {
        std::array<float, ThriftyVoices> v;
        for (size_t i = 0; i < v.size(); ++i) v[i] = from[i] + slope[i] * float(f * 2 + o + 1);
        float l = 0, r = 0; sound(v, slope, l, r);
        line[0][at] = line[0][at + Taps] = l; line[1][at] = line[1][at + Taps] = r;
        at = (at + 1) % Taps;
      }
      for (int c = 0; c < 2; ++c) {
        const float *z = line[c] + at; float y = h[Mid] * z[Mid];
        for (int k = Mid - 1; k >= 0; k -= 2) y += h[size_t(k)] * (z[k] + z[Taps - 1 - k]);
        dc[c] += .003f * (y - dc[c]); out[f * 2 + c] = y - dc[c];
      }
      quiet = std::fabs(out[f * 2]) + std::fabs(out[f * 2 + 1]) > 1e-5f ? 0 : quiet + 1;
    }
  }
private:
  static constexpr int Taps = 47, Mid = Taps / 2;   // (Mid odd: every second tap of a half-band filter is nought)
  enum { SKick, SHat, SSnare, SRattle, SBlip, SBass, Steps };
  struct Osc { float phase = 0, inc = 0; bool high = false, dead = true; float value() const { return dead ? 0.f : high ? .5f : -.5f; } };
  struct Step { float now = 0, next = 0, raw = 0; };   // a stepped signal, a sample late, its corners rounded
  struct Body { float a = 0, b = 0; float ring(float in, float w, float q) { b += w * (in - b / q - a); a += w * b; return b; } };
  std::array<Osc, Oscs> osc{};
  std::array<Step, Steps> step{};
  Body body[2]{};
  float lp[6]{}, dc[2]{}, line[2][Taps * 2]{};
  int at = 0, quiet = 4001;

  // the kick's one; the hat's six; the snare's tone and its rattle's four; the blip's voice, its gate, its second; the bass's two
  enum { OKick = 0, OHat = 1, OSnare = 7, ORattle = 8, OBlip = 12, OGate = 13, OSecond = 14, OBass = 15 };
  static int voiceOf(int o) { return o < OHat ? TkKick : o < OSnare ? TkHat : o < OBlip ? TkSnare : o < OBass ? TkBlip : TkBass; }
  struct Chip { float hz, die, slow, full; };   // at ten volts; the volts it stalls under; how it slows; its own sum at ten volts
  static float half(float x) { return .5f * std::log((1 + x) / (1 - x)); }   // (atanh)
  static const std::array<Chip, Oscs> &chips() {
    static const std::array<Chip, Oscs> all = [] {
      static const float hz[Oscs] = {46, 2110, 2890, 3670, 4730, 5610, 7190, 184, 1310, 1870, 2590, 3490, 392, 31, 587, 55, 55.4f};
      static const float die[Oscs] = {1.9f, 2.2f, 3.1f, 4.f, 4.9f, 5.8f, 6.6f, 1.8f, 3.f, 4.2f, 5.f, 5.9f, 2.4f, 3.6f, 5.2f, 1.8f, 4.6f};
      std::array<Chip, Oscs> c{};
      for (size_t i = 0; i < c.size(); ++i) {   // (a Schmitt trigger's thresholds close in as its supply falls: it stalls where they nearly meet)
        const float d = die[i] * .7f, top = half(.28f - .028f * d), stall = .28f * d / .18f, a = top / half(.1f), q = 1 / (stall - 1.2f) - a / 8.8f;
        const float k = std::clamp(q > .001f ? (a - 1) / q : 12.f, 0.f, 12.f);
        c[i] = {hz[i], d, k, top * (1 + k / 8.8f)};
      }
      return c;
    }();
    return all;
  }
  static const std::array<float, Taps> &half() {
    static const std::array<float, Taps> h = [] {
      std::array<float, Taps> t{}; float sum = 0;
      for (int i = 0; i < Taps; ++i) {
        const int m = i - Mid; const double w = (i + 1.) / (Taps + 1), x = 3.14159265358979 * m / 2;
        t[size_t(i)] = m && m % 2 == 0 ? 0.f : float((m ? std::sin(x) / (2 * x) : .5) * (.42 - .5 * std::cos(6.28318530718 * w) + .08 * std::cos(12.5663706144 * w))); sum += t[size_t(i)];
      }
      for (float &x : t) x /= sum;
      return t;
    }();
    return h;
  }
  void supply() {
    static constexpr float give[ThriftyVoices] = {900, 2500, 1500, 1800, 500}, size[ThriftyVoices] = {.10f, .03f, .07f, .04f, .12f},
                           load[ThriftyVoices] = {12, 10, 11, 9, 4}, leak[ThriftyVoices] = {9, 25, 16, 22, 5};
    constexpr float dt = Frames * 2 / Rate / 2;
    for (int half = 0; half < 2; ++half) {
      float drawn = 0;
      for (size_t i = 0; i < volts.size(); ++i) {
        float &v = volts[i]; const float want = std::min(tank, ask[i]), in = want > v ? give[i] * (want - v) : 0, u = std::max(0.f, v - 1.5f);
        v = std::max(0.f, v + dt * (in - load[i] * u * u * .12f - leak[i] * v));
        drawn += in * size[i] * voice[i].thirst;
      }
      tank = std::clamp(tank + dt * ((Top - tank) / refill - drawn * hunger), 0.f, Top);
    }
  }
  void tuned(const std::array<float, ThriftyVoices> &from) {
    const auto &chip = chips();
    for (int i = 0; i < Oscs; ++i) {
      const int w = voiceOf(i); const float v = .5f * (from[size_t(w)] + volts[size_t(w)]); auto &o = osc[size_t(i)]; const auto &c = chip[size_t(i)];
      const float h = .28f * (1 - c.die / std::max(v, .01f));
      if (v < .5f || h < .1f) { o.dead = true; o.phase = 0; o.high = true; continue; }
      float hz = c.hz * voice[size_t(w)].tune;
      if (w == TkHat) hz *= std::pow(c.hz / chip[OHat].hz, (voice[TkHat].colour - .5f) * 1.2f);   // COLOUR: how far apart the six are
      if (i == OGate) hz *= std::exp2((voice[TkBlip].colour - .5f) * 6);
      o.inc = std::min(.4f, hz * c.full / (half(h) * (1 + c.slow / std::max(v - 1.2f, .1f))) / Rate);
      o.dead = false;
    }
  }
  // One sample of a group of oscillators: each corner where it falls, whatever the group makes of them.
  template <class Of> float stepped(int s, int first, int many, Of of) {
    auto &q = step[size_t(s)];
    q.now = q.next; q.next = 0;
    auto corner = [&](float d) { const float to = of(), by = to - q.raw; if (by != 0) { q.now += by * d * d * .5f; q.next -= by * (1 - d) * (1 - d) * .5f; q.raw = to; } };
    corner(0);   // (one woke or stalled)
    for (int i = first; i < first + many; ++i) {
      auto &o = osc[size_t(i)]; if (o.dead) continue;
      o.phase += o.inc;
      if (o.high ? o.phase >= .5f : o.phase >= 1) { const float past = o.phase - (o.high ? .5f : 1.f); if (!o.high) o.phase -= 1; o.high = !o.high; corner(past / o.inc); }
    }
    q.next += q.raw;
    return q.now;
  }
  void sound(const std::array<float, ThriftyVoices> &v, const std::array<float, ThriftyVoices> &slope, float &l, float &r) {
    constexpr float w = 6.2831853f / Rate;
    auto put = [&](int i, float x) { const auto &q = voice[size_t(i)]; x *= q.level * .1f; l += x * (1 - std::max(0.f, q.pan)); r += x * (1 + std::min(0.f, q.pan)); };
    auto value = [&](int i) { return osc[size_t(i)].value(); };
    auto up = [&](int i) { return value(i) > 0; };
    {   // KICK: a ringing body struck by its own supply, and a low oscillator, through a stage that clips at its own volts
      const float c = voice[TkKick].colour * 2, x = std::max(0.f, slope[TkKick]) * Rate * .0045f * c, o = stepped(SKick, OKick, 1, [&] { return value(OKick); });
      const float y = body[0].ring(x + o * v[TkKick] * .3f * (2 - c), 50 * w * voice[TkKick].tune, 7), q = 1.4f * y / std::max(v[TkKick], .3f);
      put(TkKick, .55f * v[TkKick] * (std::fabs(q) > 4 ? std::copysign(1.f, q) : std::tanh(q)));
    }
    {   // HAT: six oscillators into exclusive-or gates
      float x = stepped(SHat, OHat, 6, [&] { bool b = false; float sum = 0; for (int i = OHat; i < OHat + 6; ++i) { b ^= up(i); sum += value(i); } return (b ? .5f : -.5f) + .25f * sum; });
      x = v[TkHat] < .3f ? 0 : x * v[TkHat];
      lp[0] += .335f * (x - lp[0]); lp[1] += .288f * (x - lp[0] - lp[1]);
      put(TkHat, .62f * (x - lp[0] - .5f * lp[1]));
    }
    {   // SNARE: a tone, and a rattle of four
      const float c = voice[TkSnare].colour * 2, x = std::max(0.f, slope[TkSnare]) * Rate * .0016f, o = stepped(SSnare, OSnare, 1, [&] { return value(OSnare); });
      const float n = stepped(SRattle, ORattle, 4, [&] { bool b = false; for (int i = ORattle; i < ORattle + 4; ++i) b ^= up(i); return b ? .5f : -.5f; }) * v[TkSnare];
      const float y = body[1].ring(x + o * v[TkSnare] * .3f, 186 * w * voice[TkSnare].tune, 5);
      lp[2] += .097f * (n - lp[2]);
      put(TkSnare, .42f * (2 - c) * y + .62f * c * (n - lp[2]));
    }
    {   // BLIP: one oscillator lets another through
      const float x = stepped(SBlip, OBlip, 3, [&] { const float a = value(OBlip), g = value(OGate), b = value(OSecond); return (g >= 0 ? a : 0.f) + (b != 0 ? .5f * (up(OBlip) != up(OSecond) ? .5f : -.5f) : 0.f); });
      lp[3] += .166f * (x * v[TkBlip] - lp[3]);
      put(TkBlip, .5f * lp[3]);
    }
    {   // BASS: two low squares through a soft stage that opens with its volts
      const float x = stepped(SBass, OBass, 2, [&] { return value(OBass) + .7f * value(OBass + 1); }) * v[TkBass], open = voice[TkBass].colour * voice[TkBass].colour * 4;
      lp[4] += std::min(.9f, (700 + 260 * v[TkBass]) * open / Rate) * (x - lp[4]); lp[5] += .029f * std::max(1.f, open) * (lp[4] - lp[5]);
      put(TkBass, .62f * lp[5]);
    }
  }
};
} // namespace amalthea
