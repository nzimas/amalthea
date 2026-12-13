// CIRCUITS's engine (circuits.hpp, docs/CIRCUITS.md): four preamplifiers as a circuit of 12 nodes each, joined by two
// hands and the supply rail, solved twice a sample (backward Euler; Newton for the four amplifiers).
//
// A channel: IN > the GAIN pot > a coupling capacitor > BASE, the amplifier's input, held at half the supply through a
// resistor. The amplifier compares BASE with NF, its output divided down by the feedback chain (MID, LEG). Two plates
// reach BASE through small capacitors (BRIGHT IN, MID IN), one leaves the output through another (BRIGHT OUT): those howl
// high, the direct ones (DEEP IN, DEEP OUT) low. An amplifier driven hard pulls its own BASE down and sags the rail; it chokes until its
// capacitor recovers, and that is the slow pulse which breaks the howl up.
//
// The parts' values are our own, found by search: the sounds of many random touches were brought as near as they would
// go, in brightness, noisiness, pitch strength and stereo, to recordings of the instrument that gave the idea.
#include "circuits.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
namespace amalthea {
namespace {
constexpr double Rate = 44100, Half = 4.4;   // the host's rate; half the supply, where every amplifier rests
constexpr int Block = 32;                    // frames between two looks at the fingers (two steps each: Slide)
enum Node : int { In, Wiper, Base, BrightIn, MidIn, Nf, Leg, Mid, Out, BrightOut, Jack, Pole };
constexpr int plateNode[CircuitsPerChannel] = {In, BrightIn, MidIn, Base, Nf, Mid, BrightOut, Out, Jack};

// The four channels are never quite alike: that is what spreads and drifts the stereo.
constexpr double Couple[4] = {46.79056e-9, 13.83677e-9, 35.96638e-9, 12.99525e-9};
constexpr double CBrightIn[4] = {155.26588e-12, 99.54889e-12, 179.06432e-12, 308.97890e-12};
constexpr double CMidIn[4] = {3.1944443e-9, 1.1993489e-9, 1.8829185e-9, 3.1451030e-9};
constexpr double CLeg[4] = {6.3978164e-6, 4.9397014e-6, 2.0365147e-6, 3.5776131e-6};
constexpr double CJack[4] = {890.96997e-9, 408.93543e-9, 181.72883e-9, 1154.30113e-9};
constexpr double CBrightOut[4] = {345.04257e-12, 561.45632e-12, 218.31100e-12, 420.78855e-12};
constexpr double EqHigh = 423.76687e-12, EqLow = 198.71773e-12, CIn = 3.4181253e-12, CBase = 56.626036e-12, CNf = 33e-12;
constexpr double RBase = 72549.304, RBrightIn = 857621.56, RMidIn = 64007.465, RBrightOut = 2689790.;
constexpr double Open = 3527.2563, Corner = 4124.2848;   // the amplifier alone: its gain, and the pole that limits it
constexpr double Choke = 27.391323e-6, Sag = 18.572156e-6;   // amperes: out of its own BASE, out of the rail
constexpr double Hiss = 6e-9, Body = 120e-12, CRail = 2.1299179e-6, RRail = 2192.3243;
constexpr double RPole = 1e6, Gm = Open / RPole, Full = 3.7 / RPole, Steep = Gm / Full, RSource = 2.2e3;

constexpr double syncBars[CircuitsSyncs] = {4, 2, 1, .75, .5, .375, .25, .1875, 1. / 6, .125, 1. / 12, .0625, 1. / 24, .03125};

// The half-band that brings two samples back to one (23 taps, windowed).
struct HalfBand {
  float tap[23]{};
  HalfBand() {
    double sum = 0, t[23];
    for (int i = 0; i < 23; ++i) {
      const int k = i - 11;
      const double w = .42 + .5 * std::cos(M_PI * k / 12) + .08 * std::cos(2 * M_PI * k / 12);
      t[i] = (k == 0 ? .5 : std::sin(M_PI * k / 2) / (M_PI * k)) * w;sum += t[i];
    }
    for (int i = 0; i < 23; ++i) tap[i] = float(t[i] / sum);
  }
};
const HalfBand halfBand;

// a's inverse into z (n x n). Every diagonal here outweighs its row, so no pivoting is needed.
template <int N> void inverse(const double *a, double *z) {
  double m[N * N];std::memcpy(m, a, sizeof m);
  std::fill(z, z + N * N, 0.);for (int i = 0; i < N; ++i) z[i * N + i] = 1;
  for (int i = 0; i < N; ++i) {
    const double d = 1 / m[i * N + i];
    for (int j = 0; j < N; ++j) { m[i * N + j] *= d;z[i * N + j] *= d; }
    for (int k = 0; k < N; ++k) {
      const double f = m[k * N + i];
      if (k == i || f == 0) continue;
      for (int j = 0; j < N; ++j) { m[k * N + j] -= f * m[i * N + j];z[k * N + j] -= f * z[i * N + j]; }
    }
  }
}
// j s = f, four unknowns, the largest pivot first (j and f are used up).
void solve(double *j, double *f, double *s) {
  for (int i = 0; i < 4; ++i) {
    int p = i;for (int k = i + 1; k < 4; ++k) if (std::fabs(j[k * 4 + i]) > std::fabs(j[p * 4 + i])) p = k;
    if (p != i) { for (int k = 0; k < 4; ++k) std::swap(j[i * 4 + k], j[p * 4 + k]);std::swap(f[i], f[p]); }
    double d = j[i * 4 + i];if (std::fabs(d) < 1e-9) d = d < 0 ? -1e-9 : 1e-9;
    for (int k = i + 1; k < 4; ++k) { const double q = j[k * 4 + i] / d;for (int l = i; l < 4; ++l) j[k * 4 + l] -= q * j[i * 4 + l];f[k] -= q * f[i]; }
    j[i * 4 + i] = d;
  }
  for (int i = 3; i >= 0; --i) { double a = f[i];for (int k = i + 1; k < 4; ++k) a -= j[i * 4 + k] * s[k];s[i] = a / j[i * 4 + i]; }
}
// One number of 0 .. 1 for a step and a finger: TAP's pattern, the same each time the clock passes there.
float chance(int64_t step, int finger) {
  uint32_t x = uint32_t(step) * 0x9e3779b1u ^ uint32_t(finger + 1) * 0x85ebca6bu;
  x ^= x >> 15;x *= 0x2c1b3c6du;x ^= x >> 12;
  return float(x >> 8) / 16777216.f;
}
float clamp01(float x) { return std::clamp(x, 0.f, 1.f); }
} // namespace

float circuitsRateHz(float v) { return .1f * std::pow(200.f, clamp01(v)); }
double circuitsSyncBars(float v) { return syncBars[std::min(CircuitsSyncs - 1, int(clamp01(v) * (CircuitsSyncs - .001f)))]; }

float CircuitsVoice::random() { rng ^= rng << 13;rng ^= rng >> 17;rng ^= rng << 5;return float(rng >> 8) / 16777216.f; }

void CircuitsVoice::reset(uint32_t seed) {
  *this = CircuitsVoice{};
  rng = seed * 0x9e3779b9u ^ 0x51f15e73u;if (!rng) rng = 1;
  for (auto &c : v) for (int n : {int(Base), int(Nf), int(Leg), int(Mid), int(Out), int(Pole)}) c[n] = Half;
  shared[2] = Half;
}

// The fingers now: the MOTION on the hands' pressure and skin, a small unsteadiness always, and the circuit solved
// again when anything moved.
void CircuitsVoice::motion(const CircuitsPatch &p, const CircuitsCtx &ctx, float dt) {
  auto moved = [&](int value, int m, float by = 1) { return clamp01(p.v[size_t(value)] + by * ctx.macro[size_t(m)]); };
  const float amount = moved(CiAmount, 7), rate = moved(CiRate, 6);
  double cycle;
  if (p.choice(CiSync)) cycle = ctx.seconds * ctx.tempo / (240 * circuitsSyncBars(rate));
  else { phase += double(circuitsRateHz(rate)) * dt;cycle = phase; }
  stepNow = int64_t(std::floor(cycle));
  const float at = float(cycle - double(stepNow)), tau = 6.2831853f;
  const int kind = p.choice(CiMotion);
  breath = kind != CmBreath ? 0 : at < .12f ? at / .12f : std::exp(-(at - .12f) * 4);
  const float down = 1 - std::exp(-dt / .008f), up = 1 - std::exp(-dt / .003f), wander = 1 - std::exp(-dt / .15f);
  for (int i = 0; i < CircuitsFingers; ++i) {
    if (random() < dt * 2.5f) driftTo[i] = random() * 2 - 1;
    drift[i] += (driftTo[i] - drift[i]) * wander;
    float m = 1 + .03f * drift[i];
    switch (kind) {
    case CmTremble: m *= 1 - amount * (.5f - .5f * float(std::sin(double(tau) * (cycle * (1 + .07 * i) + i * .37))));break;   // (each finger at its own rate)
    case CmTap: m *= chance(stepNow, i) < amount * .75f && at < .85f ? 0 : 1 - amount * .6f * at;break;
    case CmStroke: m *= 1 - amount * (.5f - .5f * std::cos(tau * (at + float(i) / CircuitsFingers)));break;
    case CmBreath: m *= 1 - amount * .5f * (1 - breath);break;
    default: break;
    }
    float to = moved(CiPress + i, 0, .5f) * m;
    auto &f = finger[size_t(i)];
    if (const int want = p.plate(i); want != f.plate) { if (f.level < .004f) { f.plate = want;f.level = 0; } to = 0; }   // (it lifts before it lands elsewhere)
    if (f.plate < 0 || !ctx.running) to = 0;
    f.level += (to - f.level) * (to > f.level ? up : down);
    if (f.level < .002f && to == 0) f.level = 0;
    press[size_t(i)] = f.level;
  }
  const float go = ready ? 1 - std::exp(-dt / .012f) : 1;
  auto glide = [&](float &x, float to) { x += (to - x) * go; };
  glide(skin, clamp01(p.v[CiSkin] + .5f * ctx.macro[1] + (kind == CmBreath ? amount * .35f * (breath - .5f) : 0)));
  glide(apart, p.v[CiApart]);glide(input, moved(CiInput, 8));
  for (int k = 0; k < 2; ++k) { glide(gain[k], moved(CiGain1 + k, 2 + k));glide(volume[k], moved(CiVolume1 + k, 4 + k)); }
  tune = std::exp2(std::clamp(ctx.transpose, -36.f, 36.f) / 12);
  std::array<float, 2 * CircuitsFingers + 7> now{};size_t n = 0;
  for (const auto &f : finger) now[n++] = float(f.plate);
  for (float x : press) now[n++] = x;
  for (float x : {skin, apart, gain[0], gain[1], volume[0], volume[1], tune}) now[n++] = x;
  const bool in[2] = {ctx.a != nullptr, ctx.b != nullptr};
  bool same = ready && in[0] == fed[0] && in[1] == fed[1];
  for (size_t i = 0; i < n && same; ++i) same = std::fabs(now[i] - built[i]) < 1e-5f;
  if (same) return;
  built = now;fed[0] = in[0];fed[1] = in[1];ready = true;
  // a finger: skin, a resistor and a capacitor side by side, wider the harder it presses
  std::array<Touch, CircuitsFingers> touch{};
  for (int i = 0; i < CircuitsFingers; ++i) {
    const auto &f = finger[size_t(i)];const double pr = press[size_t(i)];
    if (f.plate < 0 || pr <= 0) continue;
    auto &t = touch[size_t(i)];
    const double contact = std::min(1., pr * 8);
    t.g = std::pow(10., -6.6 + 2.2 * skin + 1.4 * pr) * contact;
    if (f.plate >= CircuitsGround) continue;
    t.c = std::pow(10., -11.5 + 1.6 * skin + 1.1 * pr) * contact;
    t.channel = f.plate / CircuitsPerChannel;t.node = plateNode[f.plate % CircuitsPerChannel];
    t.dg = std::clamp(t.g - (wasPlate[size_t(i)] == f.plate ? wasG[size_t(i)] : 0.), -.5 * t.g, .5 * t.g);
  }
  for (int i = 0; i < CircuitsFingers; ++i) { const auto &t = touch[size_t(i)];wasPlate[size_t(i)] = t.channel < 0 ? -1 : finger[size_t(i)].plate;wasG[size_t(i)] = t.channel < 0 ? 0 : t.g; }
  touched = touch;sliding = Slide;
  build(touch);
}

// The circuit's matrices for the fingers, the knobs and the time step as they are.
void CircuitsVoice::build(const std::array<Touch, CircuitsFingers> &touch) {
  h = double(tune) / (2 * Rate);   // (TUNE: every capacitor charges faster or slower)
  const double hands = 1 / std::pow(10., 3 + 3 * double(apart)), leak = 1 / 22e6;
  double s[9]{};
  capShared[0] = capShared[1] = Body / h;capShared[2] = CRail / h;
  s[0] = s[4] = leak + Body / h + hands;s[1] = s[3] = -hands;s[8] = 1 / RRail + CRail / h;
  for (int k = 0; k < CircuitsChannels; ++k) {
    double g[Nodes * Nodes]{};int caps = 0;
    auto join = [&](int a, int b, double c) { g[a * Nodes + a] += c;if (b >= 0) { g[b * Nodes + b] += c;g[a * Nodes + b] -= c;g[b * Nodes + a] -= c; } };
    auto charge = [&](int a, int b, double farads) { cap[k][caps++] = {a, b, farads / h};join(a, b, farads / h); };
    const double gn = .05 + .95 * gain[k / 2], vl = volume[k / 2];
    join(In, -1, fed[k / 2] ? 1 / RSource : 1 / 470e3);charge(In, -1, CIn);
    join(In, Wiper, 1 / (47e3 * (1 - gn) + 470));join(Wiper, -1, 1 / (47e3 * gn + 470));charge(Wiper, Base, Couple[k]);
    join(Base, -1, 1 / RBase);charge(Base, -1, CBase);
    charge(BrightIn, Base, CBrightIn[k]);join(BrightIn, -1, 1 / RBrightIn);charge(MidIn, Base, CMidIn[k]);join(MidIn, -1, 1 / RMidIn);
    join(Nf, Leg, 1 / 220.);charge(Leg, -1, CLeg[k]);charge(Nf, -1, CNf);
    join(Nf, Mid, 1 / 12e3);charge(Nf, Mid, EqHigh);join(Mid, Out, 1 / 150e3);charge(Mid, Out, EqLow);
    join(Pole, -1, 1 / RPole);charge(Pole, -1, 1 / (2 * M_PI * Corner * RPole));
    g[Out * Nodes + Out] += 1 / 220.;g[Out * Nodes + Pole] -= 1 / 220.;
    charge(Out, BrightOut, CBrightOut[k]);join(BrightOut, -1, 1 / RBrightOut);
    charge(Out, Jack, CJack[k]);join(Jack, -1, 1 / (10e3 * vl + 200));
    auto *yk = y[k], *yck = yc[k];
    std::fill(yk, yk + Nodes * Shared, 0.);std::fill(yck, yck + Nodes * Shared, 0.);
    yk[Base * Shared + 2] = 1 / RBase;   // (BASE's resistor goes to the rail)
    s[8] += 1 / RBase;
    for (int i = 0; i < CircuitsFingers; ++i) {
      const auto &t = touch[size_t(i)];
      if (t.channel != k) continue;
      const int hand = i < CircuitsFingers / 2 ? 0 : 1;const double c = t.g + t.c / h;
      g[t.node * Nodes + t.node] += c;yk[t.node * Shared + hand] += c;yck[t.node * Shared + hand] += t.c / h;s[hand * 4] += c;
    }
    inverse<Nodes>(g, z[k]);
    // what step() reads, laid out for it: z by columns, the hands' and the rail's share of every node's current by
    // columns too, and only the finger capacitors that are there
    for (int i = 0; i < Nodes; ++i) for (int j = 0; j < Nodes; ++j) zt[k][j * Nodes + i] = z[k][i * Nodes + j];
    for (int j = 0; j < Nodes; ++j) for (int q = 0; q < Shared; ++q) {
      double a = 0;for (int i = 0; i < Nodes; ++i) a += yk[i * Shared + q] * z[k][i * Nodes + j];
      yz[k][j * Shared + q] = a;
    }
    leads[k] = 0;
    for (int i = 0; i < Nodes; ++i) for (int q = 0; q < 2; ++q) if (const double c = yck[i * Shared + q]; c != 0) lead[k][leads[k]++] = {i, q, c};
    for (int i = 0; i < Nodes; ++i) for (int q = 0; q < Shared; ++q) {
      double a = 0;for (int j = 0; j < Nodes; ++j) a += z[k][i * Nodes + j] * yk[j * Shared + q];
      w[k][i * Shared + q] = a;
    }
    for (int i = 0; i < Shared; ++i) for (int q = 0; q < Shared; ++q) {
      double a = 0;for (int j = 0; j < Nodes; ++j) a += yk[j * Shared + i] * w[k][j * Shared + q];
      s[i * Shared + q] -= a;
    }
  }
  for (int i = 0; i < CircuitsFingers; ++i) if (touch[size_t(i)].channel < 0) s[(i < CircuitsFingers / 2 ? 0 : 1) * 4] += touch[size_t(i)].g;   // the GROUND
  inverse<Shared>(s, si);
  // How each amplifier's two currents (into its pole; out of its BASE and the rail) move every amplifier's input.
  for (int j = 0; j < 4; ++j) {
    double a[Shared] = {0, 0, 0}, b[Shared] = {0, 0, Sag / Choke};
    for (int q = 0; q < Shared; ++q) for (int i = 0; i < Nodes; ++i) { a[q] += y[j][i * Shared + q] * z[j][i * Nodes + Pole];b[q] += y[j][i * Shared + q] * z[j][i * Nodes + Base]; }
    for (int q = 0; q < Shared; ++q) {
      double c = 0, d = 0;for (int l = 0; l < Shared; ++l) { c += si[q * Shared + l] * a[l];d += si[q * Shared + l] * b[l]; }
      sp[q * 4 + j] = c;sr[q * 4 + j] = d;
    }
    for (int i = 0; i < 4; ++i) {
      double c = 0, d = 0;
      for (int q = 0; q < Shared; ++q) { const double e = w[i][Base * Shared + q] - w[i][Nf * Shared + q];c += e * sp[q * 4 + j];d += e * sr[q * 4 + j]; }
      if (i == j) { c += z[j][Base * Nodes + Pole] - z[j][Nf * Nodes + Pole];d += z[j][Base * Nodes + Base] - z[j][Nf * Nodes + Base]; }
      kp[i * 4 + j] = c;kr[i * 4 + j] = d;
    }
  }
}

// How far the amplifiers' inputs x are from what their own currents make of them; the currents' slopes too.
double CircuitsVoice::residual(const double *d0, double *f, double *dp, double *dr) {
  for (int i = 0; i < 4; ++i) {
    // (from 19.1 on, tanh is 1 to the last bit: the call would only say so; a NaN still goes through it)
    const double at = Steep * x[i], t = std::fabs(at) >= 19.1 ? std::copysign(1., at) : std::tanh(at), slope = 1 - t * t;
    ip[i] = Full * t;dp[i] = Gm * slope;
    ir[i] = t > 0 ? -Choke * t * t : 0;dr[i] = t > 0 ? -Choke * 2 * t * slope * Steep : 0;
  }
  double worst = 0;
  for (int i = 0; i < 4; ++i) {
    double a = x[i] - d0[i];
    for (int j = 0; j < 4; ++j) a -= kp[i * 4 + j] * ip[j] + kr[i * 4 + j] * ir[j];
    f[i] = a;worst = std::max(worst, std::fabs(a));
  }
  return worst;
}

// One step of the circuit: `in` the volts behind each IN (when fed), `out` the four JACKs.
void CircuitsVoice::step(const double *in, double *out) {
  double st[Shared] = {capShared[0] * shared[0] + (random() - .5) * Hiss, capShared[1] * shared[1] + (random() - .5) * Hiss, capShared[2] * shared[2] + Half / RRail};
  for (int k = 0; k < CircuitsChannels; ++k) {
    double r[Nodes]{};
    const double *vk = v[k];
    for (const auto &c : cap[k]) { const double q = c.y * (vk[c.a] - (c.b >= 0 ? vk[c.b] : 0));r[c.a] += q;if (c.b >= 0) r[c.b] -= q; }
    for (int l = 0; l < leads[k]; ++l) { const Lead &e = lead[k][l];const double a = e.c * (vk[e.node] - shared[e.hand]);r[e.node] += a;st[e.hand] -= a; }
    if (sliding > 0) {   // (a moving finger: from where it was to where the matrices have it, without a stair)
      const double at = double(sliding) / Slide;
      for (int i = 0; i < CircuitsFingers; ++i) if (const auto &t = touched[size_t(i)]; t.channel == k) {
        const int hand = i < CircuitsFingers / 2 ? 0 : 1;const double q = t.dg * at * (vk[t.node] - shared[hand]);
        r[t.node] += q;st[hand] -= q;
      }
    }
    r[Pole] += Half / RPole;
    if (fed[k / 2]) r[In] += in[k] / RSource;
    r[Base] += (random() - .5) * Hiss * .1;
    // u = z r, and what it sends to the hands and the rail, y' z r: column by column, so that the fifteen sums run side
    // by side and none waits on another (the Brick's cores do one thing after another)
    double a[Nodes]{}, b[Shared]{};
    const double *ztk = zt[k], *yzk = yz[k];
    for (int j = 0; j < Nodes; ++j) {
      const double rj = r[j], *zj = ztk + j * Nodes, *yj = yzk + j * Shared;
      for (int i = 0; i < Nodes; ++i) a[i] += zj[i] * rj;
      for (int q = 0; q < Shared; ++q) b[q] += yj[q] * rj;
    }
    for (int i = 0; i < Nodes; ++i) u[k][i] = a[i];
    for (int q = 0; q < Shared; ++q) st[q] += b[q];
  }
  if (sliding > 0) --sliding;
  double s0[Shared], d0[4], f[4], dp[4], dr[4];
  for (int q = 0; q < Shared; ++q) s0[q] = si[q * Shared] * st[0] + si[q * Shared + 1] * st[1] + si[q * Shared + 2] * st[2];
  for (int k = 0; k < 4; ++k) { double a = u[k][Base] - u[k][Nf];for (int q = 0; q < Shared; ++q) a += (w[k][Base * Shared + q] - w[k][Nf * Shared + q]) * s0[q];d0[k] = a; }
  // Newton from where the last step ended, shortened when it overshoots; an amplifier that flips from one end to the
  // other within a step may have no near answer, then it is walked there.
  double error = residual(d0, f, dp, dr);
  for (int turn = 0; turn < 24 && error > 1e-6; ++turn) {
    double jac[16], g[4], dx[4], was[4], fWas[4];
    for (int i = 0; i < 4; ++i) { g[i] = fWas[i] = f[i];was[i] = x[i];for (int j = 0; j < 4; ++j) jac[i * 4 + j] = (i == j) - kp[i * 4 + j] * dp[j] - kr[i * 4 + j] * dr[j]; }
    solve(jac, g, dx);
    double now = error;
    for (double l = 1;; l *= .4) {
      for (int i = 0; i < 4; ++i) x[i] = was[i] - l * dx[i];
      now = residual(d0, f, dp, dr);
      if (now < error || l < .05) break;
    }
    if (!(now < error)) {
      for (int i = 0; i < 4; ++i) x[i] = was[i] - fWas[i] * .9;   // (from where the turn began: its residual is known)
      now = residual(d0, f, dp, dr);
    }
    error = now;
  }
  for (int q = 0; q < Shared; ++q) { double a = s0[q];for (int j = 0; j < 4; ++j) a += sp[q * 4 + j] * ip[j] + sr[q * 4 + j] * ir[j];shared[q] = a; }
  for (int k = 0; k < CircuitsChannels; ++k) {
    const double *zk = z[k], *wk = w[k];
    for (int i = 0; i < Nodes; ++i)
      v[k][i] = u[k][i] + zk[i * Nodes + Pole] * ip[k] + zk[i * Nodes + Base] * ir[k] + wk[i * Shared] * shared[0] + wk[i * Shared + 1] * shared[1] + wk[i * Shared + 2] * shared[2];
    out[k] = v[k][Jack];
  }
}

void CircuitsVoice::render(const CircuitsPatch &p, const CircuitsCtx &ctx, float *out, int n) {
  CircuitsCtx now = ctx;
  for (int f = 0; f < n; ++f) {
    if (f % Block == 0) { now.seconds = ctx.seconds + f / Rate;motion(p, now, float(std::min(Block, n - f)) / float(Rate)); }
    const float amp = 2 * input * input * input * input;   // (fine at the bottom: there the howl and what is fed wrestle)
    // circuit 2 is circuit 1 in a mirror: its first channel is the right one
    const float to[4] = {ctx.a ? ctx.a[f * 2] * amp : 0, ctx.a ? ctx.a[f * 2 + 1] * amp : 0, ctx.b ? ctx.b[f * 2 + 1] * amp : 0, ctx.b ? ctx.b[f * 2] * amp : 0};
    double jack[4]{};
    for (int half2 = 1; half2 <= 2; ++half2) {
      double in[4];for (int k = 0; k < 4; ++k) in[k] = last[k] + (to[k] - last[k]) * (half2 * .5f);
      step(in, jack);
      half[0][halfAt] = half[0][halfAt + 24] = float(jack[0] * volume[0] + jack[3] * volume[1]);
      half[1][halfAt] = half[1][halfAt + 24] = float(jack[1] * volume[0] + jack[2] * volume[1]);
      halfAt = (halfAt + 1) % 24;
    }
    for (int k = 0; k < 4; ++k) last[k] = to[k];
    fade = std::min(1.f, fade + 1.f / 1323);   // (30 ms: the supply comes up)
    bool lost = false;
    for (int c = 0; c < 2; ++c) {
      // (the taps are even about the middle, and every other one is 0 but for rounding: seven products, not 23)
      const float *hc = half[c] + halfAt + 23;
      float a = halfBand.tap[11] * hc[-11];
      for (int t = 0; t < 11; t += 2) a += halfBand.tap[t] * (hc[-t] + hc[t - 22]);
      const double q = double(a) - hp[c][0];hp[c][0] += q * .0031;   // (what the jacks' capacitors let by)
      out[f * 2 + c] = float(q) * fade;
      lost |= !std::isfinite(out[f * 2 + c]);
    }
    if (lost) { const uint32_t s = rng;const auto was = seen;reset(s);seen = was;motion(p, now, Block / float(Rate));out[f * 2] = out[f * 2 + 1] = 0; }
    if (++scopeSkip >= 8) {   // what the screen draws
      scopeSkip = 0;
      const size_t k = size_t(scopeAt);scopeAt = (scopeAt + 1) % CircuitsScope;
      seen.left[k] = out[f * 2];seen.right[k] = out[f * 2 + 1];
      for (int c = 0; c < 4; ++c) { auto &l = seen.level[size_t(c)];l = std::max(l * .985f, std::min(1.f, float(std::fabs(jack[c])) / 3)); }
    }
  }
  seen.press = press;
  ++seen.serial;
}
} // namespace amalthea
