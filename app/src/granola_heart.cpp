// SPDX-License-Identifier: GPL-3.0-or-later
// PULL and TURN (granola_heart.hpp). TURN: after Miller Puckette's rotations (DAFx 2022), written from the equations.
#include "granola_heart.hpp"
#include "granola.hpp"
#include "granola_synth.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <vector>
namespace amalthea {
namespace {
constexpr float Rate = 44100, Pi = 3.14159265f, Tau = 2 * Pi;
inline float clampf(float x, float a, float b) { return x < a ? a : x > b ? b : x; }
inline float soft(float x) { x = clampf(x, -3, 3); return x * (27 + x * x) / (27 + 9 * x * x); }
inline float wrap(float x) { return x - std::floor(x); }
inline float sine(float p) { p -= std::floor(p + .5f); const float a = std::fabs(p); return p * (8 - 16 * a) * (.775f + .225f * a * (8 - 16 * a)); }   // sin(2 pi p)
inline float toward(float seconds) { return 1 - std::exp(-1 / (std::max(1e-4f, seconds) * Rate)); }
struct Dice {
  uint32_t s; explicit Dice(uint32_t seed) : s((seed ? seed : 1) * 2654435761u ^ 0x5bd1e995u) { if (!s) s = 1; for (int k = 0; k < 4; ++k) next(); }
  uint32_t next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
  float u(float a = 0, float b = 1) { return a + (b - a) * float(next() >> 8) / 16777216.f; }
  int below(int n) { return int((next() >> 8) % uint32_t(std::max(1, n))); }
  bool chance(float p) { return u() < p; }
};
struct Shape { float a = .005f, d = .5f, s = .6f, r = .4f; };
struct Env {
  float v = 0, ka = 0, kd = 0, kr = 0, s = 0; bool on = false, up = false;
  void set(const Shape &q) { ka = toward(q.a); kd = toward(q.d); kr = toward(q.r); s = q.s; }
  void gate(bool g) { on = g; if (g) up = true; }
  float run() { if (!on) v -= v * kr; else if (up) { v += (1.2f - v) * ka; if (v >= 1) { v = 1; up = false; } } else v += (s - v) * kd; return v; }
};
struct Svf {   // low pass; its coefficients once every eight frames
  float a = 0, b = 0, g = 0, k = 1, h = 1;
  void set(float f, float q) { g = std::tan(Pi * clampf(f / Rate, 1e-5f, .45f)); k = 1 / q; h = 1 / (1 + g * (g + k)); }
  float run(float x) { const float hi = (x - (g + k) * a - b) * h, bp = g * hi + a, lo = g * bp + b; a = clampf(g * hi + bp, -8, 8); b = clampf(g * bp + lo, -8, 8); return lo; }
};
// what both have after the heart: more or less of what is over 700 Hz, a low pass, a drive
struct Tone { Shape env, mod{.002f, .3f, 0, .2f}; float cut = 6000, cutEnv = 0, q = .9f, drive = 1.2f, air = 1, lfo = .2f; };

// ---------------------------------------------------------------- PULL
constexpr size_t N = 16;
enum { Unison, Harmonics, Odd, Metal, Fifths };
struct Set { int kind = Unison; float level = 1, spread = .004f, lead = 0, ring = 0, lag = 0, tilt = 1, bend = 0, octave = 0; };   // lead, ring: Hz
struct Pull { Tone t; Set set[3]; float ab = 0, bc = 0, ca = 0, leadEnv = 0, leadLfo = 0, shake = 0, cross = 0, ringMod = 0, cutOrder = 0; bool redraw = false; };
struct Swarm {
  std::array<float, N> p{}, n{}, d{}, g{}, l{}, r{}, near{}, cj{}, sj{}, s{}, c{}; float leader = 0, order = 0, sum = 0;
  void set(const Set &q, Dice &h) {
    static const float metal[N] = {1, 1.41f, 1.88f, 2.31f, 2.76f, 3.23f, 3.89f, 4.41f, 5.12f, 5.83f, 6.41f, 7.3f, 8.17f, 9.4f, 10.6f, 12.1f}, stack[N] = {1, 1, 1.5f, 2, 1, 3, 2, 1.5f, 4, 1, 3, 6, 2, 8, 4, 1};
    float e = 0, mean = 0;
    for (size_t j = 0; j < N; ++j) {
      const float k = float(j); n[j] = (q.kind == Unison ? 1 : q.kind == Harmonics ? k + 1 : q.kind == Odd ? 2 * k + 1 : q.kind == Metal ? metal[j] : stack[j]) * std::exp2(q.octave);
      d[j] = q.spread * h.u(-1, 1); mean += d[j]; g[j] = q.kind == Unison ? 1.f : std::pow(1 / n[j], q.tilt); e += g[j] * g[j]; p[j] = h.u();
      const float a = h.u() * Pi / 2; l[j] = std::cos(a); r[j] = std::sin(a); cj[j] = std::cos(Tau * k / N); sj[j] = std::sin(Tau * k / N);
    }
    for (size_t j = 0; j < N; ++j) { d[j] -= mean / N; g[j] *= .9f / std::sqrt(e); s[j] = sine(p[j]); c[j] = sine(p[j] + .25f); }   // (as much over the note as under it)
  }
  void run(float f0, float lead, float ring, float la, float lb, const Swarm *other, float from, float bend, float shake, float &ol, float &orr) {
    leader = wrap(leader + f0 / Rate); float zc = 0, zs = 0, cc = 0, cs = 0, sc = 0, ss = 0;
    for (size_t j = 0; j < N; ++j) { zc += c[j]; zs += s[j]; cc += cj[j] * c[j]; cs += cj[j] * s[j]; sc += sj[j] * c[j]; ss += sj[j] * s[j]; }
    zc /= N; zs /= N; cc /= N; cs /= N; sc /= N; ss /= N; order = std::sqrt(zc * zc + zs * zs); float mean = 0;
    for (size_t j = 0; j < N; ++j) { const float mc = zc + .99f * (cj[j] * cc + sj[j] * sc), ms = zs + .99f * (cj[j] * cs + sj[j] * ss); near[j] = (ms * c[j] - mc * s[j]) * la - (mc * c[j] + ms * s[j]) * lb; mean += near[j]; }
    mean /= N; const float step = 1 / Rate;   // (what they do to each other moves none of them off the note together)
    for (size_t j = 0; j < N; ++j) { float f = f0 * n[j] * (1 + d[j]) + lead * sine(leader * n[j] - p[j]) + ring * (near[j] - mean) + shake * n[j]; if (other) f += from * (other->s[j] * c[j] - other->c[j] * s[j]); p[j] += clampf(f, -12000, 12000) * step; p[j] -= std::floor(p[j]); }
    for (size_t j = 0; j < N; ++j) { s[j] = sine(p[j]); c[j] = sine(p[j] + .25f); }
    float a = 0, b = 0, m = 0; for (size_t j = 0; j < N; ++j) { const float o = sine(p[j] + bend * s[j] * .16f) * g[j]; a += o * l[j]; b += o * r[j]; m += o; } sum = m; ol = a; orr = b;
  }
};
using PullMake = void (*)(Pull &, Dice &);
struct PullRecipe { const char *name; int style, octave; PullMake make; };
// (a set: kind, level, spread, lead, ring, lag, tilt, bend, octave)
const PullRecipe pulls[] = {
  {"GROWL", GsyBass, -2, [](Pull &p, Dice &d) { p.set[0] = {Harmonics, 1, d.u(.008f, .014f), d.u(7, 11), 0, 0, 1.6f, .3f, 0}; p.set[1] = {Odd, .7f, .02f, d.u(4, 7), 0, 0, 1.4f, .35f, 0}; p.set[2] = {Unison, .45f, .006f, 3, d.u(4, 8), .2f, 1.5f, 1, -1}; p.leadLfo = .7f; p.t.lfo = d.u(.2f, .6f); p.ab = 6; p.cutOrder = 1.5f; p.t.cut = d.u(2800, 5000); p.t.cutEnv = 1.4f; p.t.q = 1.6f; p.t.drive = 1.8f; p.t.env = {.004f, .9f, .6f, .22f}; }},
  {"CONGREGATION", GsyPad, 0, [](Pull &p, Dice &d) { p.set[0] = {Fifths, 1, .005f, .6f, d.u(3, 7), .23f, .5f, .5f, 0}; p.set[1] = {Harmonics, .7f, .004f, 1.2f, 0, 0, .8f, .5f, 1}; p.set[2] = {Unison, .5f, .008f, 0, d.u(6, 12), .235f, 1, .7f, 0}; p.leadLfo = .95f; p.t.lfo = d.u(.08f, .2f); p.bc = 2; p.ca = 1; p.cutOrder = 2; p.t.cut = d.u(3500, 6000); p.t.env = {d.u(.5f, 1.1f), 1, 1, 1.1f}; p.t.air = 1.3f; }},
  {"FOUNDRY", GsyMetal, 0, [](Pull &p, Dice &d) { p.set[0] = {Metal, 1, .01f, 0, 0, 0, .7f, .4f, 1}; p.set[1] = {Harmonics, .6f, .03f, d.u(40, 80), 0, 0, .6f, .4f, 1}; p.set[2] = {Odd, .4f, .02f, d.u(120, 240), 0, 0, .8f, 0, 0}; p.leadEnv = 5; p.ab = d.u(50, 110); p.ringMod = .5f; p.t.cut = 6500; p.t.cutEnv = 1; p.redraw = true; p.t.env = {.002f, .7f, .05f, .8f}; p.t.mod = {.15f, .5f, 0, .3f}; p.t.air = .4f; }},
  {"TEETH", GsyBass, -1, [](Pull &p, Dice &d) { p.set[0] = {Harmonics, 1, .02f, d.u(25, 45), 0, 0, 1.6f, .4f, 0}; p.set[1] = {Unison, .7f, .02f, 10, d.u(30, 70), .24f, 1, 2.6f, 1}; p.set[2] = {Odd, .5f, .03f, 20, 0, 0, 1, .6f, 0}; p.shake = d.u(.06f, .16f); p.cross = d.u(.8f, 1.5f); p.leadLfo = .8f; p.t.lfo = d.u(1, 2.2f); p.t.cut = d.u(1800, 3000); p.t.cutEnv = 2.2f; p.t.q = 2.6f; p.t.drive = 2; p.t.env = {.002f, .25f, .25f, .12f}; }},
  {"HALF ASLEEP", GsyDrone, -1, [](Pull &p, Dice &d) { p.set[0] = {Unison, 1, .003f, 2, d.u(3, 6), .235f, 1, .8f, 0}; p.set[1] = {Harmonics, .6f, .003f, .8f, 0, 0, 1.2f, .2f, 0}; p.set[2] = {Fifths, .5f, .003f, .8f, 2, .22f, .8f, .4f, 1}; p.leadLfo = .6f; p.t.lfo = d.u(.04f, .1f); p.ab = 1.5f; p.cutOrder = 2.5f; p.t.cut = d.u(1600, 3000); p.t.env = {1.2f, 1, 1, 1.2f}; }},
  {"REED ROW", GsyLead, 0, [](Pull &p, Dice &d) { p.set[0] = {Odd, 1, .006f, d.u(8, 16), 0, 0, .9f, .5f, 0}; p.set[1] = {Harmonics, .5f, .01f, d.u(5, 10), 0, 0, 1.2f, .6f, 0}; p.set[2] = {Unison, .3f, .004f, 2, d.u(4, 9), .2f, 1, 1.4f, 1}; p.ab = d.u(4, 12); p.leadEnv = 1; p.t.cut = d.u(2600, 4500); p.t.cutEnv = .8f; p.t.q = 1.5f; p.t.drive = 1.6f; p.t.env = {.03f, .6f, .75f, .15f}; }},
  {"LANTERNS", GsyBell, 1, [](Pull &p, Dice &d) { p.set[0] = {Fifths, 1, .002f, 3, 0, 0, 1.3f, .2f, 0}; p.set[1] = {Harmonics, .5f, .004f, d.u(10, 30), 0, 0, 1.6f, .3f, 1}; p.set[2] = {Unison, .4f, .003f, 1, 5, .23f, 1, .4f, 1}; p.leadEnv = 4; p.redraw = true; p.t.cut = 7000; p.t.cutEnv = .8f; p.t.env = {.003f, d.u(.7f, 1.3f), 0, 1}; p.t.mod = {.002f, .25f, 0, .2f}; }},
  {"CLOTH", GsyPad, 0, [](Pull &p, Dice &d) { p.set[0] = {Harmonics, 1, d.u(.004f, .008f), 1, d.u(2, 5), .24f, 1.1f, .2f, 0}; p.set[1] = {Harmonics, .7f, .006f, .7f, 3, .22f, 1.3f, .1f, 1}; p.set[2] = {Unison, .5f, .004f, .5f, 4, .235f, 1, .3f, -1}; p.leadLfo = .8f; p.t.lfo = d.u(.1f, .25f); p.cutOrder = 1; p.t.cut = d.u(2200, 4200); p.t.env = {.6f, 1, .9f, .9f}; p.t.air = 1.5f; }},
  {"PLUCKED WIRE", GsyPluck, 0, [](Pull &p, Dice &d) { p.set[0] = {Harmonics, 1, .003f, d.u(4, 9), 0, 0, 1, .2f, 0}; p.set[1] = {Odd, .5f, .006f, 8, 0, 0, 1.1f, .4f, 1}; p.set[2] = {Unison, .4f, .003f, 3, 3, .2f, 1, .5f, 0}; p.leadEnv = 3; p.redraw = true; p.t.cut = d.u(900, 1800); p.t.cutEnv = 3; p.t.q = 1.3f; p.t.env = {.002f, d.u(.3f, .7f), 0, .3f}; p.t.mod = {.001f, .12f, 0, .1f}; p.t.air = 1.2f; }},
  {"WET STRING", GsyPluck, 0, [](Pull &p, Dice &d) { p.set[0] = {Harmonics, 1, .008f, 1, d.u(6, 14), .21f, .9f, .1f, 0}; p.set[1] = {Fifths, .6f, .004f, 2, 0, 0, 1, .3f, 0}; p.set[2] = {Harmonics, .4f, .01f, 6, 0, 0, 1.4f, 0, -1}; p.leadEnv = 6; p.t.cut = d.u(1500, 2600); p.t.cutEnv = 2; p.t.q = 1.8f; p.t.env = {.003f, .8f, .1f, .5f}; p.t.mod = {.001f, .3f, 0, .2f}; }},
  {"OLD PIPES", GsyKeys, 0, [](Pull &p, Dice &d) { p.set[0] = {Fifths, 1, .003f, d.u(2, 4), 0, 0, .9f, 0, 0}; p.set[1] = {Odd, .5f, .004f, 3, 0, 0, 1.4f, .1f, 0}; p.set[2] = {Unison, .4f, .003f, 1.5f, 0, 0, 1, .2f, 1}; p.leadLfo = .4f; p.t.lfo = d.u(.3f, .8f); p.t.cut = d.u(3500, 6000); p.t.env = {.02f, .5f, .9f, .12f}; p.t.air = 1.2f; }},
  {"BUZZ BOX", GsyKeys, 0, [](Pull &p, Dice &d) { p.set[0] = {Harmonics, 1, .006f, d.u(8, 20), 0, 0, .8f, .8f, 0}; p.set[1] = {Unison, .6f, .006f, 4, 8, .2f, 1, 1.8f, 0}; p.set[2] = {Odd, .4f, .01f, 10, 0, 0, 1, .4f, 1}; p.cross = d.u(.3f, .8f); p.leadEnv = 2; p.t.cut = d.u(1400, 2600); p.t.cutEnv = 1.8f; p.t.q = 1.8f; p.t.drive = 1.7f; p.t.env = {.003f, .5f, .35f, .2f}; }},
  {"DRIFT ICE", GsyTexture, 1, [](Pull &p, Dice &d) { p.set[0] = {Metal, 1, .02f, 0, d.u(10, 30), .24f, .6f, .3f, 0}; p.set[1] = {Unison, .6f, .02f, 0, d.u(8, 20), .235f, 1, 1, 0}; p.set[2] = {Fifths, .5f, .01f, 0, 6, .23f, .7f, .2f, 1}; p.bc = d.u(2, 12); p.ca = d.u(1, 6); p.t.lfo = .15f; p.cutOrder = 3; p.t.cut = d.u(2500, 5000); p.t.env = {.4f, 1, .8f, 1}; p.t.air = 1.4f; }},
  {"FALLING IN STEP", GsyLead, 0, [](Pull &p, Dice &d) { p.set[0] = {Harmonics, 1, d.u(.015f, .03f), d.u(20, 40), 0, 0, 1.1f, .4f, 0}; p.set[1] = {Harmonics, .6f, .02f, 20, 0, 0, 1.2f, .5f, 0}; p.set[2] = {Unison, .4f, .01f, 8, 0, 0, 1, 1.2f, -1}; p.leadEnv = -.8f; p.ab = 8; p.t.mod = {.001f, d.u(.3f, .7f), 0, .2f}; p.t.cut = d.u(3000, 5000); p.t.cutEnv = 1; p.t.drive = 1.6f; p.t.env = {.004f, .8f, .7f, .2f}; }},
  {"SUB CHOIR", GsyBass, -1, [](Pull &p, Dice &d) { p.set[0] = {Unison, 1, .003f, 2, d.u(2, 4), .2f, 1, d.u(.6f, 1.2f), 0}; p.set[1] = {Harmonics, .4f, .005f, 4, 0, 0, 1.6f, .2f, 0}; p.set[2] = {Unison, .7f, .001f, 2, 0, 0, 1, .2f, -1}; p.leadLfo = .5f; p.t.lfo = .2f; p.t.cut = d.u(900, 1600); p.t.cutEnv = 1; p.t.q = 1.2f; p.t.drive = 1.5f; p.t.env = {.006f, .7f, .8f, .15f}; }},
  {"CROWD", GsyTexture, 0, [](Pull &p, Dice &d) { p.set[0] = {Harmonics, 1, .04f, 1, d.u(20, 50), .245f, .8f, .3f, 0}; p.set[1] = {Odd, .7f, .03f, 0, d.u(10, 40), .24f, .9f, .4f, 1}; p.set[2] = {Unison, .5f, .03f, 0, 20, .235f, 1, 1.5f, 0}; p.leadLfo = 1; p.t.lfo = d.u(.2f, .5f); p.ab = d.u(5, 30); p.shake = .02f; p.t.cut = d.u(2000, 4000); p.t.env = {.15f, 1, .8f, .7f}; }},
  {"HAMMERED GLASS", GsyMetal, 1, [](Pull &p, Dice &d) { p.set[0] = {Metal, 1, .003f, 0, 0, 0, d.u(.5f, .9f), 0, 0}; p.set[1] = {Metal, .5f, .006f, 0, 0, 0, .9f, .3f, 1}; p.set[2] = {Unison, .4f, .003f, 6, 0, 0, 1, .2f, 0}; p.ab = d.u(10, 60); p.leadEnv = 3; p.redraw = true; p.ringMod = d.u(0, .3f); p.t.cut = 9000; p.t.env = {.002f, d.u(.4f, 1.1f), 0, .7f}; p.t.air = .8f; }},
  {"ENGINE ROOM", GsyDrone, -2, [](Pull &p, Dice &d) { p.set[0] = {Harmonics, 1, .012f, d.u(3, 6), 0, 0, 1.2f, .5f, 0}; p.set[1] = {Odd, .6f, .01f, 2, d.u(4, 10), .22f, 1.1f, .4f, 1}; p.set[2] = {Fifths, .4f, .01f, 2, 0, 0, .8f, .3f, 1}; p.leadLfo = 1; p.t.lfo = d.u(.1f, .3f); p.ab = 4; p.bc = 4; p.cross = .4f; p.cutOrder = 2; p.t.cut = d.u(1400, 2600); p.t.q = 1.5f; p.t.drive = 1.7f; p.t.env = {.5f, 1, 1, .9f}; }},
};

// ---------------------------------------------------------------- TURN
constexpr int Dim = 8, Over = 2, Long = 8192;
struct Pin { int from = 0, a = 0, b = 1; float x = 0, y = 0; };   // source 0 .. 7 the state, 8, 9 the note's own circle, 10 noise, 11 a slow wave; the plane a-b; how far, at MORPH 0 and 1
struct Turn { Tone t; float ratio[4] = {1, 2, 3, 1}; int pins = 5; Pin pin[6]; float hold = 1200, holdLfo = 0, holdEnv = 0, deep = 1, deepEnv = 0, bend = .6f, bendEnv = 0, raw = .3f, morph = 0, morphLfo = 0, stepped = 0; bool fresh = false; };
using TurnMake = void (*)(Turn &, Dice &);
struct TurnRecipe { const char *name; int style, octave; TurnMake make; };
void pinsOf(Turn &p, Dice &d, int n, float most, float noise = 0) {   // state to state mostly, the note's circle always in one, a slow wave now and then
  p.pins = n;
  for (int k = 0; k < n; ++k) { auto &q = p.pin[k]; q.from = !k ? 8 + d.below(2) : d.chance(.12f) ? 11 : d.below(8); q.a = d.below(Dim); q.b = (q.a + 1 + 2 * d.below(4)) % Dim; if (q.b / 2 == q.a / 2) q.b = (q.b + 2) % Dim; q.x = d.u(.1f, 1) * most; q.y = d.u(.1f, 1) * most; }
  if (noise > 0) { auto &q = p.pin[n - 1]; q.from = 10; q.x = noise * .5f; q.y = noise; }
}
void ratios(Turn &p, float a, float b, float c, float e) { p.ratio[0] = a; p.ratio[1] = b; p.ratio[2] = c; p.ratio[3] = e; }
const TurnRecipe turns[] = {
  {"REED", GsyLead, -1, [](Turn &p, Dice &d) { pinsOf(p, d, 5, 4); p.hold = d.u(800, 1300); p.holdLfo = .8f; p.t.lfo = d.u(.2f, .5f); p.morphLfo = 1; p.bend = .62f; p.bendEnv = .2f; p.deepEnv = .6f; p.t.cut = d.u(3800, 6000); p.t.cutEnv = 1.4f; p.t.q = 1.4f; p.t.drive = 1.7f; p.t.air = 1.6f; p.t.env = {.006f, .9f, .65f, .2f}; }},
  {"THROAT", GsyPad, 0, [](Turn &p, Dice &d) { ratios(p, 1, 1, 2, 1); pinsOf(p, d, 5, 3.5f); p.deep = d.u(1.1f, 1.6f); p.hold = 800; p.holdLfo = .9f; p.t.lfo = d.u(.07f, .16f); p.morphLfo = 1; p.bend = .78f; p.t.cut = d.u(4000, 6500); p.t.air = 2.4f; p.t.env = {.8f, 1, 1, 1.1f}; }},
  {"STRUCK SPHERE", GsyMetal, 0, [](Turn &p, Dice &d) { ratios(p, 1, 2.76f, 5.4f, 3.5f); pinsOf(p, d, 4, 7); p.fresh = true; p.stepped = 1; p.hold = 3000; p.holdEnv = -3; p.deepEnv = 1.5f; p.bend = .35f; p.bendEnv = .4f; p.t.cut = 8500; p.t.env = {.002f, .7f, .04f, .9f}; p.t.mod = {.001f, .22f, 0, .2f}; }},
  {"WILD", GsyBass, -1, [](Turn &p, Dice &d) { pinsOf(p, d, 5, 6, .8f); p.fresh = true; p.hold = 700; p.holdEnv = -2.5f; p.stepped = 1; p.deepEnv = 1.8f; p.bend = .7f; p.bendEnv = .2f; p.t.cut = d.u(3500, 5500); p.t.cutEnv = 2; p.t.q = 2; p.t.drive = 2; p.t.air = 1.8f; p.t.env = {.002f, .22f, .25f, .08f}; p.t.mod = {.001f, .12f, 0, .1f}; }},
  {"SLOW ORBIT", GsyDrone, -1, [](Turn &p, Dice &d) { ratios(p, 1, 2, 3, 4); pinsOf(p, d, 4, 3); p.hold = d.u(300, 600); p.holdLfo = 1; p.t.lfo = d.u(.03f, .08f); p.morphLfo = 1; p.bend = .6f; p.raw = .5f; p.t.cut = d.u(1800, 3500); p.t.env = {1.2f, 1, 1, 1.2f}; }},
  {"GLASS KEY", GsyKeys, 0, [](Turn &p, Dice &d) { ratios(p, 1, 2, 4, 3); pinsOf(p, d, 3, 2.5f); p.fresh = false; p.hold = 1800; p.deepEnv = 2; p.bend = .3f; p.bendEnv = .5f; p.raw = .5f; p.t.cut = d.u(3500, 6500); p.t.cutEnv = 1; p.t.env = {.003f, .7f, .15f, .3f}; p.t.mod = {.001f, .2f, 0, .15f}; }},
  {"CORK", GsyPluck, 0, [](Turn &p, Dice &d) { pinsOf(p, d, 4, 4); p.fresh = true; p.hold = d.u(1800, 2800); p.holdEnv = -1; p.deepEnv = 1; p.stepped = .7f; p.bend = .5f; p.bendEnv = .3f; p.t.cut = d.u(900, 1800); p.t.cutEnv = 2.6f; p.t.q = 1.6f; p.t.env = {.002f, d.u(.25f, .5f), 0, .25f}; p.t.mod = {.001f, .1f, 0, .1f}; }},
  {"SINGING SAW", GsyLead, 0, [](Turn &p, Dice &d) { ratios(p, 1, 2, 1, 3); pinsOf(p, d, 4, 2.5f); p.hold = 1300; p.holdLfo = .6f; p.t.lfo = d.u(.3f, .7f); p.morphLfo = .6f; p.bend = d.u(.7f, .88f); p.t.cut = d.u(2600, 4800); p.t.q = 1.6f; p.t.drive = 1.5f; p.t.env = {.05f, .8f, .8f, .25f}; }},
  {"TIN CHAPEL", GsyBell, 1, [](Turn &p, Dice &d) { ratios(p, 1, 2, 3.01f, 4.2f); pinsOf(p, d, 3, 3); p.fresh = true; p.hold = 2200; p.deepEnv = 1.5f; p.bend = .3f; p.bendEnv = .35f; p.raw = .5f; p.t.cut = 7000; p.t.env = {.002f, d.u(.6f, 1.2f), 0, 1}; p.t.mod = {.001f, .3f, 0, .2f}; }},
  {"STATIC FLOCK", GsyTexture, 0, [](Turn &p, Dice &d) { ratios(p, 1, 1.5f, 2.5f, 3); pinsOf(p, d, 5, 8, 4); p.hold = d.u(120, 300); p.holdLfo = 2; p.t.lfo = d.u(.1f, .4f); p.morphLfo = 1; p.bend = .7f; p.t.cut = d.u(3000, 6000); p.t.air = 1.8f; p.t.env = {.2f, 1, .8f, .8f}; }},
  {"BOWED COIN", GsyMetal, 0, [](Turn &p, Dice &d) { ratios(p, 1, 2.4f, 3.6f, 5.1f); pinsOf(p, d, 5, 4); p.hold = 700; p.holdLfo = 1; p.t.lfo = .2f; p.morphLfo = .8f; p.bend = d.u(.6f, .8f); p.t.cut = d.u(3500, 6000); p.t.env = {.25f, 1, .8f, .8f}; p.t.air = 1.4f; }},
  {"LOW GEAR", GsyBass, -2, [](Turn &p, Dice &d) { ratios(p, 1, 2, 3, 2); pinsOf(p, d, 4, 4); p.hold = d.u(500, 900); p.holdEnv = -1; p.deepEnv = 1; p.bend = .7f; p.t.cut = d.u(1000, 2000); p.t.cutEnv = 2; p.t.q = 1.8f; p.t.drive = 1.9f; p.t.env = {.003f, .5f, .5f, .12f}; p.t.air = 1.3f; }},
  {"SOFT MACHINE", GsyKeys, -1, [](Turn &p, Dice &d) { ratios(p, 1, 1, 2, 2); pinsOf(p, d, 4, 3); p.hold = 900; p.stepped = 1; p.bend = .55f; p.deepEnv = .8f; p.raw = .4f; p.t.cut = d.u(1600, 3000); p.t.cutEnv = 1.2f; p.t.env = {.006f, .8f, .4f, .3f}; }},
  {"BREATH", GsyPad, 0, [](Turn &p, Dice &d) { ratios(p, 1, 2, 3, 1); pinsOf(p, d, 4, 2.5f, 3); p.hold = d.u(500, 1000); p.holdLfo = 1; p.t.lfo = d.u(.08f, .2f); p.morphLfo = .8f; p.bend = .5f; p.raw = .4f; p.t.cut = d.u(2200, 4000); p.t.air = 1.8f; p.t.env = {.7f, 1, .9f, 1}; }},
  {"HOLLOW LOG", GsyPluck, 0, [](Turn &p, Dice &d) { ratios(p, 1, 2.6f, 1, 4); pinsOf(p, d, 3, 3); p.fresh = true; p.hold = 2600; p.deepEnv = .8f; p.bend = .4f; p.raw = .5f; p.t.cut = d.u(1200, 2200); p.t.cutEnv = 1.6f; p.t.env = {.002f, d.u(.15f, .35f), 0, .2f}; p.t.mod = {.001f, .08f, 0, .1f}; }},
  {"TWO MINDS", GsyTexture, -1, [](Turn &p, Dice &d) { pinsOf(p, d, 6, 6); p.hold = d.u(300, 600); p.holdEnv = -2; p.morphLfo = 1; p.t.lfo = d.u(.8f, 2.5f); p.stepped = .5f; p.bend = .75f; p.t.cut = d.u(2500, 4500); p.t.q = 1.6f; p.t.env = {.02f, .8f, .6f, .4f}; p.t.mod = {.05f, .6f, 0, .3f}; }},
  {"DEEP FIELD", GsyDrone, -2, [](Turn &p, Dice &d) { ratios(p, 1, 2, 3, 5); pinsOf(p, d, 5, 4); p.hold = d.u(250, 500); p.holdLfo = 1.5f; p.t.lfo = d.u(.05f, .12f); p.morphLfo = 1; p.bend = .72f; p.t.cut = d.u(1500, 3000); p.t.q = 1.3f; p.t.drive = 1.5f; p.t.env = {.9f, 1, 1, 1.1f}; p.t.air = 1.7f; }},
  {"BRASS KNOT", GsyLead, -1, [](Turn &p, Dice &d) { ratios(p, 1, 2, 3, 4); pinsOf(p, d, 4, 3.5f); p.hold = d.u(600, 1100); p.holdEnv = 1; p.deepEnv = .8f; p.bend = .82f; p.bendEnv = -.3f; p.t.cut = d.u(1400, 2400); p.t.cutEnv = 1.8f; p.t.drive = 1.8f; p.t.env = {.03f, .5f, .75f, .15f}; p.t.mod = {.05f, .4f, .4f, .2f}; }},
};
inline void rot(float &u, float &v, float t) { t = clampf(t, -1.4f, 1.4f); const float t2 = t * t, s = t * (1 - t2 / 6 * (1 - t2 / 20)), c = 1 - t2 / 2 * (1 - t2 / 12 * (1 - t2 / 30)), a = u; u = c * a - s * v; v = s * a + c * v; }

struct Voice {
  bool live = false; int64_t off = 0; float note = 48, vel = 1, velTo = 1, lfo = 0, cut = 1000, order = 0, l700 = 0, r700 = 0, dcL = 0, dcR = 0; Env env, mod; Svf fl, fr;
  Swarm w[3];
  std::array<float, Dim> x{}; std::vector<std::array<float, Dim>> past; int at = 0, since = 0; float lead = 0, step = 0, l1 = 0, l2 = 0, r1 = 0, r2 = 0, spin[6]{};
  void scatter(Dice &d) { float n = 0; for (float &q : x) { q = d.u(-1, 1); n += q * q; } n = 1 / std::sqrt(n + 1e-9f); for (float &q : x) q *= n; }
};
} // namespace
int granolaHeartRecipes(int engine) { return engine == GePull ? int(sizeof pulls / sizeof pulls[0]) : int(sizeof turns / sizeof turns[0]); }
const char *granolaHeartName(int e, int r) { r = std::clamp(r, 0, granolaHeartRecipes(e) - 1); return e == GePull ? pulls[r].name : turns[r].name; }
int granolaHeartStyle(int e, int r) { r = std::clamp(r, 0, granolaHeartRecipes(e) - 1); return e == GePull ? pulls[r].style : turns[r].style; }
int granolaHeartOctave(int e, int r) { r = std::clamp(r, 0, granolaHeartRecipes(e) - 1); return e == GePull ? pulls[r].octave : turns[r].octave; }

struct GranolaHeart::Impl {
  struct Waiting { int64_t at; int length, note; float velocity; };
  bool pull; Pull a; Turn b; Dice dice; Voice v[Voices]; std::vector<Waiting> queue; size_t most; int64_t clock = 0;
  Impl(int engine, int recipe, uint32_t seed, int capacity) : pull(engine == GePull), dice(seed ^ 0x2f6b1u), most(size_t(std::max(1, capacity))) {
    Dice d(seed * 40503u + uint32_t(recipe) * 7919u + 1); recipe = std::clamp(recipe, 0, granolaHeartRecipes(engine) - 1); if (pull) pulls[recipe].make(a, d); else turns[recipe].make(b, d); queue.reserve(most);
    const Tone &t = pull ? a.t : b.t; for (auto &q : v) { q.env.set(t.env); q.mod.set(t.mod); q.lfo = dice.u(); q.cut = t.cut; if (pull) for (int s = 0; s < 3; ++s) q.w[s].set(a.set[s], dice); else { q.past.resize(Long); q.scatter(dice); } }
  }
  void start(const Waiting &n) {
    Voice *to = nullptr; for (auto &q : v) if (!q.live) { to = &q; break; }
    if (!to) { to = &v[0]; for (auto &q : v) if ((q.env.on ? 1 : 0) + q.env.v < (to->env.on ? 1 : 0) + to->env.v) to = &q; }
    auto &q = *to; if (!q.live) { q.env.v = q.mod.v = 0; q.vel = n.velocity; q.fl.a = q.fl.b = q.fr.a = q.fr.b = 0; }
    q.live = true; q.note = float(n.note); q.velTo = n.velocity; q.off = n.at + n.length; q.env.gate(true); q.mod.gate(true); q.since = 0; q.step = dice.u();
    if (pull && a.redraw) for (auto &w : q.w) for (size_t j = 0; j < N; ++j) { w.p[j] = dice.u(); w.s[j] = sine(w.p[j]); w.c[j] = sine(w.p[j] + .25f); }
    if (!pull && b.fresh) q.scatter(dice);
  }
  void render(Voice &q, float *out, int from, int to) {
    const Tone &t = pull ? a.t : b.t; const float f0 = 440 * std::exp2((q.note - 69) / 12), high = 1 - std::exp(-Tau * 700 / Rate), low = 1 - std::exp(-Tau * 24 / Rate);
    float la[3], lb[3]; if (pull) for (int s = 0; s < 3; ++s) { la[s] = std::cos(Tau * a.set[s].lag); lb[s] = std::sin(Tau * a.set[s].lag); }
    const float Fs = Rate * Over, w0 = Tau * f0 / Fs, T = Fs / f0, level = pull ? .5f : .8f; const int Ti = std::min(int(T), Long - 3); const float fq = T - float(int(T)); float K = 0;
    for (int i = from; i < to; ++i) {
      if (q.env.on && clock + i >= q.off) { q.env.gate(false); q.mod.gate(false); }
      const float e = q.env.run(), m = q.mod.run(); q.lfo = wrap(q.lfo + t.lfo / Rate); const float slow = sine(q.lfo); q.vel += (q.velTo - q.vel) * .005f; float l = 0, r = 0;
      if (i == from || !(i & 7)) {
        q.cut += (t.cut * std::exp2(t.cutEnv * m + (pull ? a.cutOrder * (q.order - .5f) : 0) + (q.note - 48) / 30) - q.cut) * .15f; q.fl.set(std::min(q.cut, 16000.f), t.q); q.fr.set(std::min(q.cut * 1.05f, 16000.f), t.q);
        if (!pull) K = 1 - std::exp(-Tau * b.hold * std::exp2(b.holdLfo * slow + b.holdEnv * m) / Fs);
      }
      if (pull) {
        const float along = std::max(0.f, 1 + a.leadEnv * m + a.leadLfo * slow), kick[3] = {a.ca, a.ab, a.bc};
        for (int s = 0; s < 3; ++s) { const Set &z = a.set[s]; const Swarm &o = q.w[(s + 2) % 3]; float x, y; q.w[s].run(f0, z.lead * along, z.ring * along, la[s], lb[s], kick[s] != 0 ? &o : nullptr, kick[s] * along, z.bend + a.cross * o.sum, a.shake * f0 * q.w[(s + 1) % 3].sum, x, y); l += x * z.level; r += y * z.level; }
        const float rm = a.ringMod * 1.5f * q.w[0].sum * q.w[1].sum; l += rm; r -= rm; q.order += (q.w[0].order - q.order) * .001f;
      } else {
        const float w = clampf(b.morph + b.morphLfo * (.5f + .5f * slow) + b.stepped * q.step, 0, 1), deep = b.deep * (1 + b.deepEnv * m) * (.6f + .4f * q.vel), rd = clampf(b.bend + b.bendEnv * m, 0, .93f), still = clampf(w0 * .35f, 0, .2f); auto &x = q.x;
        for (int o = 0; o < Over; ++o) {
          q.lead = wrap(q.lead + f0 / Fs); const float c = sine(q.lead + .25f), s = sine(q.lead), in[12] = {x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], c * .5f, s * .5f, dice.u(-.7f, .7f), slow * .5f};
          for (int j = 0; j < 4; ++j) rot(x[size_t(2 * j)], x[size_t(2 * j + 1)], w0 * b.ratio[j]);
          // a pin's turn, less what it turns on average: that would be a detuning
          for (int k = 0; k < b.pins; ++k) { const Pin &z = b.pin[k]; const float g = w0 * deep * 2 * (z.x + (z.y - z.x) * w) * in[z.from]; q.spin[k] += (g - q.spin[k]) * still; rot(x[size_t(z.a)], x[size_t(z.b)], g - q.spin[k]); }
          if (q.since > Ti + 1) { const auto &p = q.past[size_t((q.at - Ti) & (Long - 1))], &u = q.past[size_t((q.at - Ti - 1) & (Long - 1))]; float nn = 0; for (size_t j = 0; j < Dim; ++j) { x[j] += K * (p[j] + (u[j] - p[j]) * fq - x[j]); nn += x[j] * x[j]; } nn = 1 / std::sqrt(nn + 1e-12f); for (float &z : x) z *= nn; }
          q.past[size_t(q.at)] = x; q.at = (q.at + 1) & (Long - 1); ++q.since; float two[2];
          for (int side = 0; side < 2; ++side) {
            float zr = c, zi = s, sum = 0;
            for (int j = 0; j < 4; ++j) { const size_t k = size_t((side ? 3 - j : j) * 2); float br = x[k] * 1.8f, bi = x[k + 1] * 1.8f; const float g = rd / std::sqrt(1 + br * br + bi * bi); br *= g; bi *= g; const float nr = br + zr, ni = bi + zi, dr = 1 + br * zr + bi * zi, di = br * zi - bi * zr, dd = 1 / (dr * dr + di * di); zr = (nr * dr + ni * di) * dd; zi = (ni * dr - nr * di) * dd; sum += j == 3 ? zr : .35f * zi; }
            two[side] = sum * .6f + b.raw * (side ? x[3] - x[6] + x[1] : x[0] + x[5] - x[2]);
          }
          q.l1 += (two[0] - q.l1) * .62f; q.l2 += (q.l1 - q.l2) * .62f; q.r1 += (two[1] - q.r1) * .62f; q.r2 += (q.r1 - q.r2) * .62f;
        }
        l = q.l2; r = q.r2;
      }
      q.l700 += (l - q.l700) * high; q.r700 += (r - q.r700) * high; l = l * .6f + t.air * (l - q.l700); r = r * .6f + t.air * (r - q.r700);
      const float g = e * (.4f + .6f * q.vel) * level; l = soft(q.fl.run(l) * t.drive) * g; r = soft(q.fr.run(r) * t.drive) * g; q.dcL += (l - q.dcL) * low; q.dcR += (r - q.dcR) * low; out[i * 2] += l - q.dcL; out[i * 2 + 1] += r - q.dcR;
    }
    if (!q.env.on && q.env.v < 5e-4f) q.live = false;
  }
};
GranolaHeart::GranolaHeart(int engine, int recipe, uint32_t seed, int capacity) : impl(std::make_unique<Impl>(engine, recipe, seed ? seed : 1, capacity)) {}
GranolaHeart::~GranolaHeart() = default;
bool GranolaHeart::note(int delay, int length, int note, int velocity) { auto &m = *impl; if (m.queue.size() >= m.most) return false; m.queue.push_back({m.clock + std::max(0, delay), std::max(1, length), std::clamp(note, 12, 120), float(std::clamp(velocity, 1, 127)) / 127}); return true; }
void GranolaHeart::release() { auto &m = *impl; m.queue.clear(); for (auto &q : m.v) { q.env.gate(false); q.mod.gate(false); } }
int GranolaHeart::active() const { int n = 0; for (const auto &q : impl->v) n += q.live; return n; }
void GranolaHeart::block(float *out) {
  auto &m = *impl; std::fill_n(out, Block * 2, 0.f); int at = 0;
  while (at < Block) {   // up to the next note that begins, then that note
    int to = Block; for (const auto &w : m.queue) to = std::min(to, std::max(at, int(std::min<int64_t>(Block, w.at - m.clock))));
    if (to > at) for (auto &q : m.v) if (q.live) m.render(q, out, at, to);
    at = to; if (at >= Block) break;
    for (size_t k = 0; k < m.queue.size();) if (m.queue[k].at <= m.clock + at) { const auto w = m.queue[k]; m.queue.erase(m.queue.begin() + std::ptrdiff_t(k)); m.start(w); } else ++k;
  }
  m.clock += Block;
}
} // namespace amalthea
