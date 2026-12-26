// SPDX-License-Identifier: GPL-3.0-or-later
// FIREFLIES' stages (fireflies_stages.hpp).
//
// From the Digitone II's audio program (OS 1.11), read by its owner for DigiRust: the cutoff's law (5 Hz x 4400^v), the
// resonance of its state-variable filter (Q = (1 + 40 v^2) / 2) and of its ladder (feedback 3.5 v^2), the combs' feedback and
// the low-pass in their loop, bit reduction's depths and how it lies between two of them, sample-rate reduction's two holds
// and their rate, the overdrive's curve (u (2 - |u|), three times over), the chorus' speeds, depth and high-pass.
// From DigiRust for the FM-1: VALVE (two stages, the highs lifted before and lowered after), the ladder's soft clip, the
// chorus' two taps a quarter of a turn apart.
// Ours: how far DRIVE's knob goes, the fold, everything in stereo, driving at twice the rate, a crusher that follows the
// sound's level (there it sits before the amplifier's envelope, and a pulse has none to sit before), combs tuned to the
// pulse's note, one knob for the chorus, and the levels.
#include "fireflies_stages.hpp"
#include "fireflies_sound.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
namespace amalthea {
namespace {
constexpr float Pi = 3.14159265f, Tau = 2 * Pi; constexpr int Part = 8, Line = 4096, Wash = 1024, Chans = 2;
constexpr float bitsAt[128] = {
  31, 15.6938f, 15.3922f, 15.0952f, 14.8027f, 14.5147f, 14.2312f, 13.9521f, 13.6774f, 13.4071f, 13.1411f, 12.8793f, 12.6219f, 12.3686f, 12.1195f, 11.8745f,
  11.6337f, 11.3969f, 11.1641f, 10.9354f, 10.7106f, 10.4897f, 10.2727f, 10.0595f, 9.8502f, 9.6446f, 9.4428f, 9.2447f, 9.0502f, 8.8594f, 8.6721f, 8.4885f,
  8.3083f, 8.1317f, 7.9584f, 7.7886f, 7.6222f, 7.4591f, 7.2993f, 7.1428f, 6.9895f, 6.8394f, 6.6925f, 6.5487f, 6.408f, 6.2703f, 6.1357f, 6.004f,
  5.8752f, 5.7494f, 5.6264f, 5.5063f, 5.3889f, 5.2744f, 5.1625f, 5.0533f, 4.9468f, 4.8429f, 4.7416f, 4.6428f, 4.5465f, 4.4527f, 4.3613f, 4.2723f,
  4.1857f, 4.1014f, 4.0194f, 3.9396f, 3.8621f, 3.7867f, 3.7135f, 3.6423f, 3.5733f, 3.5063f, 3.4413f, 3.3782f, 3.317f, 3.2578f, 3.2004f, 3.1448f,
  3.091f, 3.039f, 2.9886f, 2.9399f, 2.8929f, 2.8474f, 2.8035f, 2.7611f, 2.7203f, 2.6808f, 2.6428f, 2.6062f, 2.5709f, 2.5369f, 2.5042f, 2.4727f,
  2.4425f, 2.4133f, 2.3853f, 2.3584f, 2.3326f, 2.3078f, 2.2839f, 2.261f, 2.239f, 2.2179f, 2.1976f, 2.1781f, 2.1593f, 2.1413f, 2.124f, 2.1074f,
  2.0913f, 2.0759f, 2.0609f, 2.0465f, 2.0326f, 2.0191f, 2.006f, 1.9932f, 1.9808f, 1.9687f, 1.9568f, 1.9452f, 1.9337f, 1.9224f, 1.9111f, 1.9f};
float table(const float *t, float v) { v = std::clamp(v, 0.f, 1.f) * 127; const int i = std::min(126, int(v)); return t[i] + (t[i + 1] - t[i]) * (v - float(i)); }
float soft(float x) { const float a = std::fabs(x); if (a <= .7f) return x; const float y = .7f + .3f * std::tanh((a - .7f) / .3f); return x < 0 ? -y : y; }   // (level: straight to .7, never past 1)
float tanhFast(float x) { x = std::clamp(x, -4.97f, 4.97f); const float q = x * x; return x * (135135 + q * (17325 + q * (378 + q))) / (135135 + q * (62370 + q * (3150 + q * 28))); }
// Twice the rate and back: two chains of allpasses, half a sample apart
constexpr float halfA[2] = {.07711507983241622f, .7968204713315797f}, halfB[2] = {.4820706250610472f, .9412514277740471f};
struct Half { float x[4]{}, y[4]{}; float pass(int first, const float *c, float v) { for (int k = 0; k < 2; ++k) { const int i = first + k; const float o = x[i] + (v - y[i]) * c[k]; x[i] = v; y[i] = o; v = o; } return v; } void up(float v, float &a, float &b) { a = pass(0, halfA, v); b = pass(2, halfB, v); } float down(float a, float b) { const float p = pass(0, halfA, b), q = pass(2, halfB, a); return .5f * (p + q); } };
// What a stage does on and off: it comes in over 10 ms, and where its kind changes the old one goes first
struct Fade { float wet = 0; float to(bool on) const { return std::clamp(wet + (on ? 1.f : -1.f) * float(PulseBlock) / (.01f * PulseRate), 0.f, 1.f); } };
// DRIVE as loud as it came: how much louder each kind makes a sound at 0, .1 .. 1 (fireflies_render drives)
constexpr float driveMake[PulseDrives][11] = {{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
  {1.010f, 1.157f, 1.582f, 2.076f, 2.612f, 3.166f, 3.720f, 4.262f, 4.782f, 5.273f, 5.721f},
  {.665f, .781f, 1.100f, 1.428f, 1.727f, 1.974f, 2.163f, 2.296f, 2.386f, 2.435f, 2.443f},
  {1.255f, 1.425f, 1.728f, 1.929f, 2.080f, 2.202f, 2.299f, 2.375f, 2.436f, 2.490f, 2.531f}};
float makeOf(int kind, float a) { const float v = std::clamp(a, 0.f, 1.f) * 10; const int i = std::min(9, int(v)); return driveMake[kind][i] + (driveMake[kind][i + 1] - driveMake[kind][i]) * (v - float(i)); }
} // namespace
const char *pulseFilterName(int k) { static const char *const n[] = {"OFF", "LADDER", "LOW", "BAND", "HIGH", "COMB +", "COMB -"}; return n[std::clamp(k, 0, PulseFilters - 1)]; }
const char *pulseDriveName(int k) { static const char *const n[] = {"OFF", "CLIP", "VALVE", "FOLD"}; return n[std::clamp(k, 0, PulseDrives - 1)]; }
int pulseCombSteps(float v) { static const int s[] = {-24, -17, -12, -5, 0, 7, 12, 19, 24}; return s[std::clamp(int(std::lround((std::clamp(v, -1.f, 1.f) + 1) * 4)), 0, 8)]; }
float pulseBits(float v) { return v <= 0 ? 31.f : table(bitsAt, v); }
float pulseRateHz(float v) { return 48000 / (1 + 100 * v * v); }
float pulseCutoffHz(float v) { return 5 * std::exp2(12.10329f * std::clamp(v, 0.f, 1.f)); }
void pulseStagesCheck(PulseStages &s) {
  auto in = [](float &v, float lo, float hi, float other) { v = std::isfinite(v) ? std::clamp(v, lo, hi) : other; }; if (s.filter >= PulseFilters) s.filter = PfOff; if (s.drive >= PulseDrives) s.drive = PdOff;
  in(s.cutoff, 0, 1, .75f); in(s.reso, 0, 1, .2f); in(s.sweep, -1, 1, 0); in(s.fall, .02f, 30, .3f); in(s.amount, 0, 1, .4f); in(s.bits, 0, 1, 0); in(s.rate, 0, 1, 0); in(s.chorus, 0, 1, 0);
}
struct PulseChain::Impl {
  PulseStages s; float gain = 1, loud = 1; bool fresh = true, awake = false; int still = 0;
  struct Due { bool on = false; int at = 0; float hz = 110, attack = .002f, open = .35f; } due;
  float hz = 110, env = 0, up = 1, down = 0; bool rising = false;                    // the strike, and how far it opens the filter
  // each stage as it stands
  Fade fRate, fDrive, fFilter, fBits, fChorus; int drive = 0, filter = 0; bool after = false;
  float cutoff = .75f, reso = .2f, sweep = 0, amount = .4f, bits = 0, rate = 0, chorus = 0;      // (following the knobs)
  float held[Chans][2]{}, count[2]{};
  Half hup[Chans], hdown[Chans]; float pre[Chans]{}, post[Chans]{}, dcx[Chans]{}, dcy[Chans]{}, tone[Chans]{}, peak[Chans]{};
  float ic[Chans][4]{};
  std::array<std::array<float, Line>, Chans> line{}; int at = 0; float loop[Chans]{}, now = 200, then = 200, cross = 1;
  float level = 0;
  std::array<float, Wash> wash{}; int washAt = 0; float turn = 0, hp = 0;

  void clearFilter() { std::memset(ic, 0, sizeof ic); for (auto &l : line) l.fill(0); loop[0] = loop[1] = 0; now = then = period(); cross = 1; }
  void clearDrive() { for (int c = 0; c < Chans; ++c) { hup[c] = hdown[c] = Half(); pre[c] = post[c] = dcx[c] = dcy[c] = tone[c] = peak[c] = 0; } }
  void snap() { drive = s.drive; filter = s.filter; after = s.after; fRate.wet = s.rate > 0; fDrive.wet = s.drive != 0; fFilter.wet = s.filter != 0; fBits.wet = s.bits > 0; fChorus.wet = s.chorus > 0; cutoff = s.cutoff; reso = s.reso; sweep = s.sweep; amount = s.amount; bits = s.bits; rate = s.rate; chorus = s.chorus; loud = gain; clearFilter(); clearDrive(); std::memset(held, 0, sizeof held); count[0] = count[1] = 0; level = 0; wash.fill(0); hp = 0; env = 0; rising = false; }
  bool dry() const { return !s.any() && fRate.wet <= 0 && fDrive.wet <= 0 && fFilter.wet <= 0 && fBits.wet <= 0 && fChorus.wet <= 0 && loud == gain; }
  float period() const { const float f = hz * std::exp2(float(pulseCombSteps(sweep)) / 12); return std::clamp(PulseRate / std::max(8.f, filter == PfCombMinus ? 2 * f : f), 3.f, float(Line - 8)); }

  void runRate(float *x[Chans], float w0, float w1) {   // two holds, one step longer than the other, and between them
    const float hold = std::max(1.f, (1 + 100 * rate * rate) * PulseRate / 48000); const int n = int(hold); const float f = hold - float(n);
    for (int i = 0; i < PulseBlock; ++i) {
      for (int k = 0; k < 2; ++k) if (--count[k] <= 0) { count[k] += float(n + k); if (count[k] < 1) count[k] = 1; for (int c = 0; c < Chans; ++c) held[c][k] = x[c][i]; }
      const float w = w0 + (w1 - w0) * float(i + 1) / PulseBlock; for (int c = 0; c < Chans; ++c) x[c][i] += (held[c][0] + (held[c][1] - held[c][0]) * f - x[c][i]) * w;
    }
  }
  void runDrive(float *x[Chans], float w0, float w1) {
    const float a = amount, blend = std::min(1.f, a / .06f), make = 1 / makeOf(drive, a); w0 *= blend; w1 *= blend;
    const float g = drive == PdClip ? .125f * std::exp2(6.5f * a) : drive == PdValve ? .5f * std::exp2(6 * a) : 1 + 7 * a;
    const float bias = drive == PdClip ? .12f * a : drive == PdValve ? .1f + .2f * a : .3f * a, second = 1 + 1.5f * a, beta = .15f + .2f * a, dark = 1 - std::exp(-Tau * (16000 - 9500 * a) / PulseRate); constexpr float lift = .0949f;   // 700 Hz
    auto lop = [](float u) { return u >= 0 ? tanhFast(u) : .625f * tanhFast(1.6f * u); }; const float rest = lop(bias);
    auto shape = [&](float v) {
      if (drive == PdClip) { float u = std::clamp(g * v + bias * .125f * std::min(1.f, g * 8), -1.f, 1.f); for (int k = 0; k < 3; ++k) u *= 2 - std::fabs(u); return u; }
      if (drive == PdValve) return lop(second * tanhFast(g * v) + bias) - rest;
      const float u = g * v + bias; const float q = u * .25f + .25f; return 4 * std::fabs(q - std::floor(q) - .5f) - 1;                                              // back down at full scale, as often as it gets there
    };
    for (int c = 0; c < Chans; ++c) for (int i = 0; i < PulseBlock; ++i) {
      const float in = x[c][i]; float v = in; if (drive == PdValve) { pre[c] += lift * (in - pre[c]); v = 2 * in - pre[c]; peak[c] = std::max(std::fabs(v), peak[c] * .99976f); v += beta * peak[c]; }
      float p, q; hup[c].up(v, p, q); float o = hdown[c].down(shape(p), shape(q)); if (drive == PdFold) o = -o;
      if (drive == PdValve) { post[c] += lift * (o - post[c]); o = .5f * (o + post[c]); }
      const float d = o - dcx[c] + .9985f * dcy[c]; dcx[c] = o; dcy[c] = d; tone[c] += dark * (d - tone[c]); x[c][i] = in + (tone[c] * make - in) * (w0 + (w1 - w0) * float(i + 1) / PulseBlock);
    }
  }
  void runFilter(float *x[Chans], float w0, float w1, float from) {
    if (filter >= PfCombPlus) {
      const float want = period(); if (cross >= 1 && std::fabs(want - then) > .01f) { now = then; then = want; cross = 0; }   // (another note: the line read anew, the old one fading; its pitch never slides)
      const float f = std::clamp((69 + 12 * std::log2(hz / 220)) / 127, 0.f, 1.f), damp = std::min(20000.f, 22000 * std::min(1.f, cutoff * cutoff + .2f * f * f)), t = std::tan(Pi * damp / PulseRate), lp = t / (1 + t), u = 1 - reso, fb = std::min({.985f, 1 - u * u * u, std::exp2(-9.966f * then / (6 * PulseRate))}), back = filter == PfCombMinus ? -fb : fb, out = std::sqrt(1 - fb * fb * .97f), late = .5f * (1 - lp) / lp;
      auto read = [&](const std::array<float, Line> &l, float d) { d = std::max(2.f, d - std::min(late, d * .4f)); const float p = float(at) - d + float(Line); const int i = int(p); const float q = p - float(i); auto s_ = [&](int k) { return l[size_t((i + k) & (Line - 1))]; }; const float y0 = s_(-1), y1 = s_(0), y2 = s_(1), y3 = s_(2), c1 = .5f * (y2 - y0), c2 = y0 - 2.5f * y1 + 2 * y2 - .5f * y3, c3 = .5f * (y3 - y0) + 1.5f * (y1 - y2); return ((c3 * q + c2) * q + c1) * q + y1; };
      for (int i = 0; i < PulseBlock; ++i) {
        const float w = w0 + (w1 - w0) * float(i + 1) / PulseBlock; for (int c = 0; c < Chans; ++c) { auto &l = line[size_t(c)]; float d = read(l, then); if (cross < 1) d = d * cross + read(l, now) * (1 - cross); loop[c] += lp * (d - loop[c]); const float y = soft(x[c][i] + back * loop[c]); l[size_t(at)] = y; x[c][i] += (y * out - x[c][i]) * w; }
        at = (at + 1) & (Line - 1); if (cross < 1) cross = std::min(1.f, cross + 1 / (.012f * PulseRate));
      } return;
    }
    const float key = .5f * std::log2(hz / 130.813f) / 12.10329f;   // (half of the way with the note)
    for (int part = 0; part < PulseBlock; part += Part) {
      const float open = from + (env - from) * float(part + Part) / PulseBlock, fc = std::clamp(pulseCutoffHz(cutoff + key + .5f * sweep * open), 20.f, 18500.f), g = std::tan(Pi * fc / PulseRate);
      if (filter == PfLadder) {
        const float G = g / (1 + g), G2 = G * G, k = 3.5f * reso * reso, under = 1 / (1 + k * G2 * G2), in = 1 + .5f * k, h = 1 - G;
        for (int c = 0; c < Chans; ++c) { float *z = ic[c]; for (int i = part; i < part + Part; ++i) {
          const float S = h * (z[3] + G * (z[2] + G * (z[1] + G * z[0]))); float v = tanhFast((x[c][i] * in - k * S) * under); for (int q = 0; q < 4; ++q) { const float d = (v - z[q]) * G; v = d + z[q]; z[q] = v + d; }
          x[c][i] += (v - x[c][i]) * (w0 + (w1 - w0) * float(i + 1) / PulseBlock); } }
      } else {
        const float R = 1 / (1 + 40 * reso * reso), k = 2 * R, a1 = 1 / (1 + g * (g + k)), a2 = g * a1, a3 = g * a2, in = std::pow(R, .25f), bp = 1.f;
        for (int c = 0; c < Chans; ++c) { float *z = ic[c]; for (int i = part; i < part + Part; ++i) {
          const float v0 = x[c][i] * in, v3 = v0 - z[1], v1 = a1 * z[0] + a2 * v3, v2 = z[1] + a2 * z[0] + a3 * v3; z[0] = 2 * v1 - z[0]; z[1] = 2 * v2 - z[1]; const float o = soft(filter == PfLow ? v2 : filter == PfBand ? v1 * bp : v0 - k * v1 - v2);
          x[c][i] += (o - x[c][i]) * (w0 + (w1 - w0) * float(i + 1) / PulseBlock); } }
      }
    }
  }
  void runBits(float *x[Chans], float w0, float w1) {   // (x + 1) / 2 in so many steps, between two depths
    const float b = std::min(16.f, pulseBits(bits)), n = std::floor(b), f = b - n, lo = std::exp2(n) - 1, hi = std::exp2(n + 1) - 1, ilo = 2 / lo, ihi = 2 / hi;
    for (int i = 0; i < PulseBlock; ++i) {
      level = std::max(std::max(std::fabs(x[0][i]), std::fabs(x[1][i])), level * .99985f); if (level < 1e-6f) continue; const float w = w0 + (w1 - w0) * float(i + 1) / PulseBlock, to = 1 / level;
      for (int c = 0; c < Chans; ++c) { const float u = (x[c][i] * to + 1) * .5f, y = (std::floor(u * lo + .5f) * ilo * (1 - f) + std::floor(u * hi + .5f) * ihi * f - 1) * level; x[c][i] += (y - x[c][i]) * w; }
    }
  }
  void runChorus(float *x[Chans], float w0, float w1) {
    const float a = chorus, speed = .28f + 2.82f * .22f * (1 - .6f * a), depth = .00469f * (.2f + .6f * a) * .5f * PulseRate, base = .0054f * PulseRate + depth, thin = 1 - std::exp(-Tau * 90 / PulseRate), dry = 1 - .35f * a, wet = .85f * a;
    auto tap = [&](float d) { const float p = float(washAt) - d + float(Wash); const int i = int(p); const float f = p - float(i), y = wash[size_t(i & (Wash - 1))]; return y + (wash[size_t((i + 1) & (Wash - 1))] - y) * f; };
    const float s0 = std::sin(Tau * turn), c0 = std::cos(Tau * turn); turn += speed * PulseBlock / PulseRate; turn -= std::floor(turn); const float s1 = std::sin(Tau * turn), c1 = std::cos(Tau * turn);
    for (int i = 0; i < PulseBlock; ++i) {
      const float t = float(i + 1) / PulseBlock, m = .5f * (x[0][i] + x[1][i]); hp += thin * (m - hp); wash[size_t(washAt)] = m - hp; const float w = w0 + (w1 - w0) * t, a_ = tap(base + depth * (s0 + (s1 - s0) * t)), b_ = tap(base + depth * (c0 + (c1 - c0) * t)); washAt = (washAt + 1) & (Wash - 1);
      x[0][i] += (x[0][i] * dry + a_ * wet - x[0][i]) * w; x[1][i] += (x[1][i] * dry + b_ * wet - x[1][i]) * w;
    }
  }
  bool run(float *l, float *r, bool sounding) {
    if (fresh || (!awake && !sounding)) { snap(); fresh = false; }
    if (due.on) { const float was = hz; hz = due.hz; up = std::max(.0015f, due.attack) * PulseRate; down = std::max(.02f, s.fall * (.55f + 1.1f * due.open)) * PulseRate; rising = true; due.on = false; if (!awake && was != hz) { now = then = period(); cross = 1; } }
    if (!sounding && !awake) return false;
    if (dry()) { awake = false; return sounding; }
    float *x[Chans] = {l, r}; const float from = env; if (rising) { env += float(PulseBlock) / up; if (env >= 1) { env = 1; rising = false; } } else env *= std::pow(10.f, -3 * PulseBlock / std::max(1.f, down));
    auto follow = [](float &v, float to) { v += (to - v) * .12f; if (std::fabs(to - v) < 1e-5f) v = to; }; auto near_ = [&](float &v, float to, float wet) { if (to > 0 && wet <= 0) v = to; else if (to > 0) follow(v, to); };
    follow(cutoff, s.cutoff); follow(reso, s.reso); if (s.filter >= PfCombPlus && filter == s.filter) sweep = s.sweep; else follow(sweep, s.sweep); follow(amount, s.amount); near_(bits, s.bits, fBits.wet); near_(rate, s.rate, fRate.wet); near_(chorus, s.chorus, fChorus.wet);
    if (fDrive.wet <= 0 && (drive != s.drive || after != s.after)) { drive = s.drive; after = s.after; clearDrive(); amount = s.amount; } if (fFilter.wet <= 0 && filter != s.filter) { filter = s.filter; clearFilter(); cutoff = s.cutoff; reso = s.reso; sweep = s.sweep; }
    auto stage = [&](Fade &f, bool on, auto &&go) { const float w = f.to(on); if (f.wet > 0 || w > 0) go(f.wet, w); f.wet = w; };
    auto driven = [&] { stage(fDrive, drive && drive == s.drive && after == s.after, [&](float a, float b) { runDrive(x, a, b); }); };
    stage(fRate, s.rate > 0, [&](float a, float b) { runRate(x, a, b); }); if (!after) driven(); stage(fFilter, filter && filter == s.filter, [&](float a, float b) { runFilter(x, a, b, from); }); if (after) driven();
    stage(fBits, s.bits > 0, [&](float a, float b) { runBits(x, a, b); }); stage(fChorus, s.chorus > 0, [&](float a, float b) { runChorus(x, a, b); });
    const float g0 = loud; follow(loud, gain); float most = 0; for (int i = 0; i < PulseBlock; ++i) { const float g = g0 + (loud - g0) * float(i + 1) / PulseBlock; l[i] *= g; r[i] *= g; most = std::max(most, std::max(std::fabs(l[i]), std::fabs(r[i]))); }
    still = sounding || most > 2e-5f ? 0 : still + 1; awake = still < 2 * Line / PulseBlock; if (!awake) { still = 0; return false; } return true;
  }
};
PulseChain::PulseChain() : m(new Impl) {}
PulseChain::~PulseChain() = default; PulseChain::PulseChain(PulseChain &&) noexcept = default; PulseChain &PulseChain::operator=(PulseChain &&) noexcept = default;
void PulseChain::set(const PulseStages &s, float gain) { m->s = s; m->gain = s.any() ? gain : 1.f; }
void PulseChain::strike(int at, float hz, float attack, float open) { m->due = {true, at, hz, attack, open}; }
bool PulseChain::run(float *l, float *r, bool sounding) { return m->run(l, r, sounding); }
void PulseChain::quiet() { m->awake = false; m->fresh = true; m->due.on = false; }
} // namespace amalthea
