// SPDX-License-Identifier: GPL-3.0-or-later
// LUNA's sound alone (docs/LUNA.md): its effects against what the instrument's own firmware gave for the same input, to the last bit
// (figures taken from it outside this repository; nothing of the firmware is here), then its logic, pitches, sequences and channels.
#include "luna_core.hpp"
#include <cstdio>
#include <string>
using namespace amalthea;
static int failed = 0;
static void check(bool ok, const std::string &what) { if (!ok) { std::printf("FAILED: %s\n", what.c_str()); ++failed; } }
struct Case { int loud; int a[3], b[3]; int samples; uint32_t sum; };   // effect, CTL1, CTL2 of each slot; a sum over all that came out
static const Case Cases[] = {
  {0, {0, 0, 0}, {0, 0, 0}, 60, 0x079d484fu},
  {0, {0, 0, 0}, {2, 20, 3500}, 1500, 0x13617152u},
  {0, {0, 0, 0}, {3, 4095, 4095}, 1500, 0x58639e4du},
  {0, {0, 0, 0}, {4, 3900, 3500}, 1500, 0xabf35c6du},
  {0, {10, 0, 0}, {0, 0, 0}, 1500, 0x7ca0166eu},
  {0, {10, 1000, 300}, {0, 0, 0}, 1500, 0xe6a9cc60u},
  {0, {10, 4095, 4095}, {0, 0, 0}, 1500, 0x12000032u},
  {0, {11, 1500, 700}, {0, 0, 0}, 1500, 0x5777502cu},
  {0, {11, 4095, 4095}, {1, 700, 3500}, 1500, 0xa2753cc2u},
  {0, {12, 0, 0}, {2, 0, 0}, 3000, 0x4e7d4f71u},
  {0, {12, 3000, 4000}, {0, 0, 0}, 1500, 0x8e770fb1u},
  {0, {13, 4000, 3000}, {0, 0, 0}, 1500, 0x63928968u},
  {0, {13, 4095, 4095}, {12, 4095, 4095}, 3000, 0x48f58691u},
  {0, {1, 0, 2000}, {0, 0, 0}, 1500, 0x80dd7e23u},
  {0, {1, 1500, 3000}, {11, 900, 300}, 1500, 0x6d9364e9u},
  {0, {1, 3000, 500}, {0, 0, 0}, 1500, 0x78c43e7bu},
  {0, {1, 4095, 4095}, {0, 0, 0}, 1500, 0x511a4150u},
  {0, {2, 15, 3000}, {0, 0, 0}, 1500, 0x54b57c1fu},
  {0, {2, 40, 4095}, {3, 0, 4095}, 3000, 0x1cdd1714u},
  {0, {3, 2000, 3500}, {0, 0, 0}, 1500, 0xd3141daeu},
  {0, {4, 3000, 2500}, {0, 0, 0}, 1500, 0xf7ac6dceu},
  {0, {4, 4095, 4095}, {0, 0, 0}, 1500, 0x61b2fb90u},
  {0, {5, 2000, 3000}, {0, 0, 0}, 1500, 0x82c17f19u},
  {0, {5, 4095, 200}, {0, 0, 0}, 1500, 0xe4a48c85u},
  {0, {6, 1000, 1500}, {0, 0, 0}, 1500, 0x36bfd6e6u},
  {0, {6, 4095, 4095}, {7, 4095, 4095}, 1500, 0x1dcadca2u},
  {0, {7, 0, 0}, {8, 4095, 4095}, 1500, 0xcf41f2d1u},
  {0, {7, 3500, 2000}, {0, 0, 0}, 1500, 0x0ab13e24u},
  {0, {8, 3000, 3000}, {0, 0, 0}, 1500, 0x4ebadf30u},
  {0, {9, 1000, 3500}, {0, 0, 0}, 1500, 0x9e3c8c91u},
  {0, {9, 4095, 4095}, {0, 0, 0}, 1500, 0x5b831584u},
  {1, {10, 4095, 4095}, {0, 0, 0}, 1500, 0x0e9e1f50u},
  {1, {3, 4095, 4095}, {0, 0, 0}, 1500, 0xa6671182u},
  {1, {4, 4095, 4095}, {0, 0, 0}, 1500, 0xa943aa5eu},
  {1, {7, 4095, 3000}, {0, 0, 0}, 1500, 0x18669210u},
  {1, {8, 4095, 4095}, {0, 0, 0}, 1500, 0x36472eedu},
  {1, {9, 4095, 4000}, {0, 0, 0}, 1500, 0x94518a90u},
};
static void effects() {
  for (const auto &c : Cases) {
    LunaFx fx; const auto wet = [](int slot, int e) { return slot && (e == LxDelay || e == LxReverb) ? 5 : 10; };
    fx.set(0, c.a[0], 0, 0, wet(0, c.a[0])); fx.set(1, c.b[0], 0, 0, wet(1, c.b[0]));
    uint32_t sum = 2166136261u, rng = 12345; int level = 0;
    for (int i = 0; i < c.samples; ++i) {
      rng = (rng * 1103515245u + 12345u) & 0x7fffffffu; if ((rng >> 16 & 31) == 0) level = int(rng >> 8 & 0xfff);
      const int x = i < 30 ? 2048 : c.loud ? (rng >> 20 & 1 ? 4095 : 0) : std::clamp((level + 2048) / 2 + (i / 37 % 2 ? -600 : 600), 0, 4095);
      sum = (sum ^ uint32_t(fx.run(x))) * 16777619u;
      if (i % LunaFxBlock == LunaFxBlock - 1) { fx.set(0, c.a[0], c.a[1], c.a[2], wet(0, c.a[0])); fx.set(1, c.b[0], c.b[1], c.b[2], wet(1, c.b[0])); }
    }
    check(sum == c.sum, "effects " + std::to_string(c.a[0]) + "/" + std::to_string(c.a[1]) + "/" + std::to_string(c.a[2]) + " into " + std::to_string(c.b[0]) + "/" + std::to_string(c.b[1]) + "/" + std::to_string(c.b[2]) + (c.loud ? " at full scale" : "") + ": as the instrument's");
  }
}
static void run(LunaCore &c, double seconds, float *most = nullptr) { float l[64], r[64]; for (int n = int(seconds * 44100); n > 0; n -= 64) { c.render(l, r, 64); for (int i = 0; i < 64; ++i) { if (!std::isfinite(l[i]) || !std::isfinite(r[i])) { check(false, "a sample is a number"); return; } if (most) *most = std::max(*most, std::max(std::fabs(l[i]), std::fabs(r[i]))); } } }
static bool lit(const LunaCore &c, int o) { return c.lamp(o) > .5f; }
static void logic() {
  LunaSettings s; s.from[LiBinClock] = LoPad1; s.from[LiRingClock] = LoPad1; s.from[LiSr1Clock] = LoPad1; s.from[LiSr1Data] = LoPad2; s.from[LiSr2Clock] = LoPad1; s.from[LiSr2Data] = LoSr1 + 3; s.from[LiBinReset] = LoPad3; s.from[LiRingReset] = LoPad3; s.from[LiSr1Reset] = LoPad3;
  s.from[LiMuxS0] = LoBin; s.from[LiMuxS1] = LoBin + 1; s.from[LiMuxD2] = LoNot1; s.from[LiXor1A] = LoBin; s.from[LiXor1B] = LoBin + 1; s.from[LiAnd1A] = LoBin; s.from[LiAnd1B] = LoBin + 1; s.from[LiNot2] = LoBin;
  LunaCore c; c.set(s, true); run(c, .2); const auto press = [&](int k) { c.pad(k, true); run(c, .2); c.pad(k, false); run(c, .2); };
  check(lit(c, LoRing) && !lit(c, LoBin) && lit(c, LoNot1) && lit(c, LoNot2), "as switched on: RING at its first step, BIN at nothing, NOT of nothing high");
  const bool data[8] = {true, false, true, true, false, false, true, false}; int sr = 0;
  for (int n = 1; n <= 21; ++n) {
    const bool d = data[n & 7]; c.pad(1, d); run(c, .05); press(0); c.pad(1, false); sr = (sr << 1 | (d ? 1 : 0)) & 255; const std::string at = " after " + std::to_string(n);
    for (int b = 0; b < 4; ++b) { check(lit(c, LoBin + b) == ((n & 15) >> b & 1), "BIN" + at); check(lit(c, LoSr1 + b) == (sr >> b & 1), "SR 1" + at); check(lit(c, LoSr2 + b) == (sr >> (b + 4) & 1), "SR 2, fed by SR 1 on the same clock" + at); }
    for (int b = 0; b < 5; ++b) check(lit(c, LoRing + b) == (n % 5 == b), "RING" + at);
    check(lit(c, LoMux) == ((n & 3) == 2), "MUX" + at); check(lit(c, LoXor1) == ((n & 1) != (n >> 1 & 1)), "XOR" + at); check(lit(c, LoAnd1) == ((n & 3) == 3), "AND" + at); check(lit(c, LoNot2) == !(n & 1), "NOT" + at);
  }
  press(2); check(lit(c, LoRing) && !lit(c, LoBin) && !lit(c, LoBin + 2) && !lit(c, LoSr1) && !lit(c, LoSr1 + 1), "RST");
  // a counter reset by its own output: three steps
  LunaSettings q; q.from[LiRingClock] = LoPad1; q.from[LiRingReset] = LoRing + 3; LunaCore e; e.set(q, true); run(e, .1);
  for (int n = 1; n < 8; ++n) { e.pad(0, true); run(e, .15); e.pad(0, false); run(e, .15); check(lit(e, LoRing + n % 3), "RING of three after " + std::to_string(n)); }
  // a gate fed by itself never settles, and does no harm
  LunaSettings w; w.from[LiNot1] = LoNot1; w.from[LiMix1] = LoNot1; w.lpgFrom[0] = LgDrone; w.volume[0] = 1; w.tilt = {{.5f, .5f, .5f}}; w.pan = w.tilt; LunaCore f; f.set(w, true); run(f, .2); check(f.lamp(LoNot1) > .1f && f.lamp(LoNot1) < .9f, "a NOT into itself is neither high nor low");
}
static double heard(const LunaSettings &s, int out, double seconds = 2) {   // turns a second, counted by listening to one channel
  LunaSettings q = s; q.from[LiMix1] = int8_t(out); q.lpgFrom[0] = LgDrone; q.volume[0] = 1; q.tilt = {{.5f, .5f, .5f}}; q.pan = q.tilt; LunaCore c; c.set(q, true); run(c, .2); float l[32], r[32], was = 0; int n = 0, turns = 0; const int all = int(seconds * 44100);
  while (n < all) { c.render(l, r, 32); for (float x : l) { if (x > .02f && was <= 0) { ++turns; was = 1; } else if (x < -.02f) was = 0; ++n; } } return turns / (n / 44100.);
}
static void pitch() {
  check(lunaOscMilli(0, LsEdo12, 0) == 55000 && lunaOscMilli(4095, LsEdo12, 0) == 440000, "EDO12 from A1, three octaves");
  check(lunaOscMilli(0, LsNone, 0) == 55000 && lunaOscMilli(4095, LsNone, 0) == 440000, "unquantised: the same ends");
  for (int k = 0; k < LunaScales; ++k) for (int r = 0; r < 12; ++r) { uint32_t was = 0; bool up = true, in = true; for (int p = 0; p <= LunaKnob; p += 7) { const uint32_t m = lunaOscMilli(p, k, r); up = up && m >= was; in = in && m >= 27500 && m <= 900000; was = m; } check(up && in, "scale " + std::to_string(k) + " root " + std::to_string(r) + " only rises, within reach"); }
  check(lunaWideMilli(0, 0) == 2500 && lunaWideMilli(4095, 2) == 1798000, "OSC 3 .. 5: 2.5 Hz to 1,798 Hz");
  LunaSettings s; s.osc = {{2000, 1000, 1000, 2000, 0}}; s.range = {{1, 2, 1}}; for (int k = 0; k < 5; ++k) { const double want = (k < 2 ? lunaOscMilli(s.osc[size_t(k)], s.scale, s.root) : lunaWideMilli(s.osc[size_t(k)], s.range[size_t(k - 2)])) / 1000., got = heard(s, LoOsc1 + k); check(std::fabs(got - want) < 1 + want * .002, "OSC " + std::to_string(k + 1) + ": " + std::to_string(got) + " where " + std::to_string(want) + " was meant"); }
  LunaSettings d = s; d.from[LiBinClock] = LoOsc1; const double one = lunaOscMilli(2000, LsEdo12, 0) / 1000.; check(std::fabs(heard(d, LoBin + 1) - one / 4) < 1, "BIN divides: two octaves down");
}
static void sequence() {
  LunaSettings s; s.cvTo[0] = LcSeq; s.pitchFrom[0] = LpSeq; s.from[LiCv1] = LoPad1; s.steps[0] = 3; LunaCore c; c.set(s, true); run(c, .1);
  int want[5] = {0, 1, 2, 0, 1}; for (int w : want) { c.pad(0, true); run(c, .03); c.pad(0, false); run(c, .03); check(c.step(0) == w, "a sequence of three goes round, from its first"); }
  LunaSettings q; q.pitchFrom = {{LpSeq, LpSeq}}; q.steps = {{4, 5}}; LunaCore e; e.set(q, true); float l[32], r[32]; double at = 0; for (int i = 0; i < 44100 * 4 / 32; ++i) { e.beat(at, 120); e.render(l, r, 32); at += 32 / 44100. * 8; } const int quarter = int((at - .01) / 4); check(e.step(0) == quarter % 4 && e.step(1) == quarter % 5, "with the music: a step a quarter");
  LunaSettings k; k.locked = true; k.osc[2] = int16_t(LunaKnob * 3 / LunaLocks + 200); k.from[LiBinClock] = LoOsc3; LunaCore f; f.set(k, true); check(lunaLockSixteenths(lunaLocked(k.osc[2])) == 4, "a quarter"); f.beat(-1, 120); f.clear(); at = 0;
  int turns = 0; for (int i = 0; i < 44100 * 4 / 32; ++i) { f.beat(at, 120); f.render(l, r, 32); at += 32 / 44100. * 8; } for (int b = 0; b < 4; ++b) turns += f.lamp(LoBin + b) > .5f ? 1 << b : 0; check(turns >= 7 && turns <= 9, "eight quarters in four seconds at 120: " + std::to_string(turns));
}
static void channels() {
  LunaSettings s; s.tilt = {{.5f, .5f, .5f}}; s.pan = s.tilt; s.volume = {{.8f, .8f, .8f}}; s.osc[2] = 1500; s.range[0] = 1; s.release[0] = .5f; float most = 0;
  LunaCore c; c.set(s, true); run(c, .5, &most); check(most < 1e-4f, "nothing opens, nothing is heard"); c.pad(0, true); most = 0; run(c, .5, &most); check(most > .05f && most < 1.5f, "a pad opens its channel: " + std::to_string(most)); check(c.gate(0) > .95f, "and holds it"); c.pad(0, false); run(c, 3); check(c.quiet(), "and lets it go");
  s.trigger[0] = 1; c.set(s, true); c.pad(0, true); run(c, 2); check(c.gate(0) < .01f, "TRIG: it closes though the pad is held");
  for (int e = 1; e < LunaEffects; ++e) { LunaSettings q = s; q.trigger[0] = 0; q.effect = {{uint8_t(e), 0}}; q.wet = {{10, 10}}; q.ctl[0] = {{2000, 2600}}; q.mix = 1; LunaCore f; f.set(q, true); f.pad(0, true); most = 0; run(f, 1, &most); check(most > .005f && most < 3, "effect " + std::to_string(e) + " is heard: " + std::to_string(most)); }
}
int main(int argc, char **argv) {
  const std::string part = argc > 1 ? argv[1] : ""; const auto wanted = [&](const char *p) { return part.empty() || part == p; };
  if (wanted("effects")) effects(); if (wanted("logic")) logic(); if (wanted("pitch")) pitch(); if (wanted("sequence")) sequence(); if (wanted("channels")) channels();
  if (!failed) std::printf("LUNA: all well\n"); return failed ? 1 : 0;
}
