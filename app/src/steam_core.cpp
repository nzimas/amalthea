// SPDX-License-Identifier: GPL-3.0-or-later
// STEAMPIPE's sound (docs/STEAMPIPE.md). Steam, a breath of pressure or of noise through a filter, is blown into a pipe. The pipe is a delay one turn of the
// note long, with an allpass in it that moves the overtones and filters whose own delay is taken off its length, so that it stays in tune. What is in
// the pipe bends, and it multiplies the steam that comes in next (PUSH), as air already moving in a flute steers the jet.
#include "steam_core.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
namespace amalthea {
namespace {
constexpr float Pi = 3.14159265f, Nothing = 8.17579937f, Steep = 1.50845f;   // MIDI note 0; where the filters' tangent stops
float pow2(float x) {   // 2^x
  const int n = int(x); const float d = x - float(n); const int e = std::clamp(n + 127, 1, 254); const uint32_t bits = uint32_t(e) << 23; float p; std::memcpy(&p, &bits, 4);
  return (1 + d * (.693147182f + d * (.240226492f + d * (.055504106f + d * .00961812865f)))) * p;
}
float hz(float semis) { return Nothing * pow2(semis * (1 / 12.f)); }
float bent(float w) { w = std::clamp(w, 0.f, Steep); const float q = w * w; return w * (1 + q * (.333333f + q * .133333f)); }
float share(float f, float fs) { const float t = bent(Pi * f / fs); return t / (1 + t); }   // one pole's, from its frequency
float turn(float x) { return x > 1 ? Pi / 2 - x / (.28f + x * x) : x / (1 + .28f * x * x); }   // an arc tangent
float press(float x) { const float q = x * x; return x * (27 + q) / (27 + 9 * q); }
float soften(float x, float limit, float soft) {   // straight as far as the knee, then round to the limit
  const float a = std::fabs(x), knee = limit * soft; if (a <= knee) return x; const float room = std::max(limit - knee, 1e-9f), d = std::min(a - knee, 2 * room), y = knee + d * (1 - .25f * d / room); return x < 0 ? -y : y;
}
float eased(float v, float fs) { return 1 / std::max(1.f, steamSeconds(v) * fs); }
bool far(float v) { return v >= .5f; }
} // namespace
float steamSeconds(float v) { return .001f * std::pow(10.f, v * 5); }
float steamRing(float v) { return .001f * std::pow(10.f, v * 5); }
float steamGain(float v) { return 8 * v * v * v; }
float steamLfoHz(float v) { return std::max(0.f, std::pow(10.f, -1.69914496f + 3.39828992f * v) - .0199915f); }
int steamLfoBeats(float v) { return std::clamp(int(v * 6.9f), 0, 6); }
static float figure(int k, float p, float held) {
  switch (k) {
    case 0: return std::sin(2 * Pi * p);
    case 1: return p < .5f ? 2 * p : 2 * p - 2;
    case 2: return p < .25f ? 4 * p : p < .75f ? 2 - 4 * p : 4 * p - 4;
    case 3: return p < .5f ? 1.f : -1.f;
    case 4: { const float q = 3 * p; const int s = std::min(2, int(q)); constexpr float High[] = {1, .6f, .3f}; return High[s] * (1 - (q - float(s))); }   // a fall that comes back twice, weaker
    case 5: return p < .5f ? -2 * p : 2 - 2 * p;
    default: return held;
  }
}
float steamLfoShape(float shape, float p, float held) {
  const float x = std::clamp(shape, 0.f, 1.f) * 6; const int k = std::min(6, int(x)); const float a = figure(k, p, held), b = figure(std::min(6, k + 1), p, held); return a + (b - a) * (x - float(k));
}
void steamCook(const float *v, float fs, SteamSet &s) {
  s.attack = eased(v[ScAttack], fs); s.decay = eased(v[ScDecay], fs); s.sustain = v[ScSustain]; s.release = eased(v[ScRelease], fs); s.scaling = v[ScScaling]; s.velocity = v[ScVelocity]; s.legato = far(v[ScLegato]);
  { const float x = v[ScNoise]; s.steady = (1 - x) * (1 + x); s.noise = x * (2 - x); }
  s.cutoff = 120 * v[ScCutoff]; s.damping = 2 - 2 * v[ScResonance]; s.keys = v[ScKeys]; s.envelope = 120 * v[ScEnvelope]; s.gain = steamGain(v[ScGain]); s.gainBy = 4 * v[ScGainBy] - 2; s.onePole = far(v[ScOnePole]);
  s.push = 3 * v[ScPush]; s.ring = 100 * v[ScRing]; s.damp = 100 * v[ScDamp]; s.soft = v[ScSoft]; s.symmetry = v[ScSymmetry]; s.after = far(v[ScAfter]); { const float q = 2.5f * s.symmetry; s.allpass = 261.625565f * q * q; }
  s.tune = 72 * v[ScTune] - 36 + 1.2f * v[ScFine] - .6f; s.pitchBy = 4 * v[ScPitchBy] - 2; s.overtones = 1.96f * v[ScOvertones] - .98f; s.point = v[ScPoint]; s.split = far(v[ScSplit]); s.turned = far(v[ScTurned]);
  s.high = 127 * v[ScHigh]; s.highBy = 120 * v[ScHighBy] - 60; s.low = 127 * v[ScLow]; s.lowBy = 120 * v[ScLowBy] - 60; s.highTuned = v[ScHighTuned]; s.lowTuned = v[ScLowTuned];
}
void SteamVoice::setup(float rate, uint32_t from) { fs = rate; seed = from; one.assign(size_t(Pipe), 0.f); two.assign(size_t(Pipe), 0.f); clear(); }
void SteamVoice::clear() {
  std::fill(one.begin(), one.end(), 0.f); std::fill(two.begin(), two.end(), 0.f); first = second = {}; env = pipe = hold = loud = s1 = s2 = s3 = hp = lp = a1 = a2 = dc = gs = 0; highG = lowG = -1; w1 = w2 = still = 0; gate = rising = awake = false; fresh = true; velocity = 1; rng = seed;
}
void SteamVoice::on(float n, float v, const SteamSet &s, bool again) {
  note = n; if (!again || !gate) { velocity = 1 - s.velocity + s.velocity * v; rising = true; } if (!awake) fresh = true; gate = awake = true; still = 0;
}
void SteamVoice::off() { gate = rising = false; }
float SteamVoice::grow(Length &l, float target, float swift) const {   // to another length in the time that length takes: no slide
  if (l.target != target) { l.from = l.now; l.target = target; l.at = 0; l.step = 1 / std::max(1.f, target); }
  l.now = l.from + (target - l.from) * l.at; l.at = std::min(1.f, l.at + l.step); l.smooth += (l.now - l.smooth) * swift; return std::clamp(l.smooth, 1.f, float(Pipe - 4));
}
float SteamVoice::read(const std::vector<float> &b, int w, float n) {
  const int i = int(n); const float f = n - float(i), y0 = b[size_t((w - i) & Mask)], y1 = b[size_t((w - i - 1) & Mask)], y2 = b[size_t((w - i - 2) & Mask)], back = i < 2 ? y0 : b[size_t((w - i + 1) & Mask)];
  const float m0 = (y1 - back) * .5f, m1 = (y2 - y0) * .5f, d = y0 - y1; return y0 + f * (m0 + f * (-(3 * d + 2 * m0 + m1) + f * (2 * d + m0 + m1)));
}
void SteamVoice::shape(int8_t *at, int points) const {
  const float a = std::max(1.f, first.smooth), all = a + (second.at > 0 && second.smooth > 1 ? second.smooth : 0); for (int k = 0; k < points; ++k) { const float n = all * float(k) / float(points); const float y = n < a ? one[size_t((w1 - 1 - int(n)) & Mask)] : two[size_t((w2 - 1 - int(n - a)) & Mask)]; at[k] = int8_t(std::clamp(y * 80, -127.f, 127.f)); }
}
bool SteamVoice::render(const SteamSet &s, const SteamHands &h, float *out, int n) {
  if (!awake) { std::fill(out, out + n, 0.f); return false; }
  // what goes by the block
  const float pitch = note + s.tune + h.bend + h.drift, key = pitch - 60, scale = pow2((note - 60) * s.scaling * (1 / 12.f)), up = s.attack * scale, down = s.decay * scale, away = s.release * scale, top = velocity * s.sustain;
  // a controller on the pitch moves the length of a turn alone: the filters and the ring stay with the note
  const float f1 = hz(pitch), f = hz(pitch + (s.turned ? 12 : 0) + s.pitchBy * h.pitch), sign = s.turned ? -1.f : 1.f, over = sign * s.overtones, last = s.overtones;
  const float high = hz(s.high + s.highBy * h.high + key), low = hz(s.low + s.lowBy * h.low + key), hg = share(high, fs), lg = share(low, fs); if (highG < 0) { highG = hg; lowG = lg; } const float hs = (hg - highG) / float(n), ls = (lg - lowG) / float(n);
  const float turns = fs * (1 / f - 1 / fs + (turn(high / f1) * s.highTuned + (turn(low / f1) - Pi / 2) * s.lowTuned) / (2 * Pi * f1)), swift = std::min(1.f, 2 * Pi * hz(127) / fs);
  const float lasts = pow2(((gate ? s.ring : s.damp) - 60 - key * .5f) * .166096404f), keep = 1 - 1 / std::max(1.f, lasts * f), ease = gate ? 1.f : std::min(1.f, 2 * Pi * 200 / fs);
  const float gain = std::max(0.f, s.gain + s.gainBy * h.gain * h.gain * h.gain), gentle = 2 * Pi * 12 / fs; if (fresh) { gs = gain; fresh = false; }
  const float tail = share(32.7031957f, fs), base = s.cutoff + key * s.keys, above = s.after ? 1.f : 1 + s.symmetry, below = s.after ? 1.f : 1 - s.symmetry; const bool moving = s.envelope > 1e-4f;   // (every sample: any less is heard as another sound)
  float g = 0, k = 0, root = 1, unroot = 1, part = 0, most = 0; auto filter = [&](float e) { const float fc = hz(base + e * s.envelope); if (s.onePole) part = share(fc, fs); else { g = std::min(Pi * fc / fs, Steep); k = s.damping + g; root = std::sqrt(g); unroot = 1 / root; part = 1 / (1 + g * k); } };
  for (int i = 0; i < n; ++i) {
    if (rising && env >= velocity) rising = false;
    if (rising) env += up; else env += gate ? down * (top - env) : away * -env;
    rng = rng * 69069u + 1234567u; const float in = env * (s.steady + s.noise * float(int32_t(rng)) * 4.656612873e-10f); if (!i || moving) filter(env);
    float y; if (s.onePole) { const float d = (in - s1) * part; y = s1 + d; s1 = y + d; } else { const float a = (in - (s3 + s2 * k)) * part * g, b = press(root * (s2 + a)) * unroot, c = press(root * (s3 + g * b)) * unroot; s2 = b + a; s3 = c + g * b; y = c; }
    gs += (gain - gs) * gentle; float steam = std::clamp(y * gs, -2.f, 2.f); steam *= 1 - .25f * std::fabs(steam);
    hold += (keep - hold) * ease; const float x = sign * (steam * (sign + s.push * pipe) + hold * pipe);
    // the pipe
    const float length = grow(first, s.split ? turns * (1 - s.point) : turns, swift); float o = read(one, w1, length) - over * x; one[size_t(w1)] = x + over * o; w1 = (w1 + 1) & Mask;
    if (!s.split) second.smooth = 0; else { const float l2 = grow(second, turns * s.point, swift), o2 = read(two, w2, l2) + last * o; two[size_t(w2)] = o - last * o2; w2 = (w2 + 1) & Mask; o = o2; }
    highG += hs; lowG += ls; float d = (o - hp) * highG, r = hp + d; hp = r + d; o -= r; d = (o - lp) * lowG; r = lp + d; lp = r + d; o = r;
    const float z = soften(o, o < 0 ? below : above, s.soft); pipe = s.turned ? soften(o, 1, s.soft) : z;
    float q = z; if (s.after) { const float a = share(std::max(0.f, s.allpass * (1 + z)), fs); d = (q - a1) * a; r = a1 + d; a1 = r + d; q = 2 * r - q; d = (q - a2) * a; r = a2 + d; a2 = r + d; q = 2 * r - q; }
    d = (q - dc) * tail; r = dc + d; dc = r + d; q -= r; out[i] = q; most = std::max(most, std::fabs(q));
  }
  highG = hg; lowG = lg; loud = most;
  if (!(std::fabs(pipe) < 8) || !(std::fabs(s2) < 64) || !(std::fabs(s1) < 64)) { const bool g0 = gate; clear(); std::fill(out, out + n, 0.f); gate = g0; return false; }   // (never seen: a number that is none)
  if (most < 6e-5f && !gate && env < 1e-4f) still += n; else still = 0;
  if (still > Pipe / 4) { awake = false; env = 0; } return true;
}
} // namespace amalthea
