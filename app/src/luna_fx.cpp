// SPDX-License-Identifier: GPL-3.0-or-later
// Luna's thirteen effects, in whole numbers as its processor has them: 32 bits that wrap round (-fwrapv), no fused or reordered
// floats in DRIVE (CMakeLists.txt). Written from our reading of firmware v1.1a and checked against it: docs/LUNA.md.
#include "luna_core.hpp"
namespace amalthea {
using namespace luna;
namespace {
constexpr int Sweep = 0x411a80;   // a whole turn of an LFO
const std::array<int, 258> &sine() { static const auto t = [] { std::array<int, 258> q{}; for (int i = 0; i < 256; ++i) q[size_t(i)] = int(std::floor(32766.5 * std::sin(2 * 3.14159265358979323846 * i / 256) - 1)); return q; }(); return t; }
int lfo(uint32_t p) {   // (the falling half leans on 32 bits wrapping, as it does there)
  p *= 256; const uint32_t i = p / uint32_t(Sweep); const int a = sine()[i], d = sine()[i + 1] - a; return a + int((p - uint32_t(Sweep) * i) * uint32_t(d) / uint32_t(Sweep));
}
// The saturation: a table of 1278 steps, none of them over one. Here, which steps rise.
const std::array<int16_t, 1278> &bend() {
  static const uint32_t rises[40] = {
    0x7defbdf6u, 0xf7defbefu, 0xefbdf7beu, 0xdf7bef7du, 0xbef7defbu, 0x7defbdf7u, 0xfbdf7befu, 0xf7bef7deu, 0xef7defbdu, 0xdf7bef7du,
    0xdefbdf7bu, 0xbef7def7u, 0xbef7bef7u, 0xbdf7bdf7u, 0xbdf7bdf7u, 0xbef7bdf7u, 0xdef7bef7u, 0xdefbdef7u, 0xef7bef7bu, 0xf7bdefbdu,
    0x7bdef7deu, 0xbdf7bdefu, 0xef7bdef7u, 0x7bdef7bdu, 0xdef7bdefu, 0xf7bdef7bu, 0xdef77bdeu, 0x7bbdef7bu, 0xef77bdefu, 0xbdef77bdu,
    0x7bddef7bu, 0xf7bbdeefu, 0xef7bbdeeu, 0xef77bddeu, 0xef77bbdeu, 0xf77bbddeu, 0x77bbddeeu, 0xbbddeeefu, 0xdeeef777u, 0x377bbbddu};
  static const auto t = [] { std::array<int16_t, 1278> q{}; for (size_t i = 1; i < q.size(); ++i) q[i] = int16_t(q[i - 1] + int(rises[i >> 5] >> (i & 31) & 1)); return q; }(); return t;
}
int saturated(int x) { return x < 0 ? -bend()[size_t(std::min(-x, 1277))] : bend()[size_t(std::min(x, 1277))]; }
int four(int *st, int c, int x) { for (int i = 0; i < 4; ++i) x = st[i] = (st[i] * (4096 - c) + x * c) >> 12; return x; }
constexpr int TankLength[10] = {661, 797, 919, 1039, 1171, 1297, 1447, 1567, 1697, 1847}, VoiceLength[3] = {0x3d54, 0x571c, 0x71ac}, StageLength[4] = {5296, 8224, 15856, 21488};
constexpr int Wet[11] = {0, 3, 6, 9, 11, 12, 13, 14, 15, 16, 16};
enum { FkLadderLow, FkLadderBand, FkLadderHigh, FkLow, FkBand, FkHigh, FkPair, FkComb = 10, FkBlock = 11 };
int kindOf(int effect) { return effect == LxComb ? int(FkComb) : effect - LxLadderLow; }
bool filters(int effect) { return effect >= LxLadderLow && effect <= LxComb; }
}
namespace luna {
int Line::read(int ago) const { return b[size_t(p - ago) & (b.size() - 1)]; }
void Line::write(int v) { b[size_t(p)] = int16_t(v); p = int(size_t(p + 1) & (b.size() - 1)); }
void Line::clear() { std::fill(b.begin(), b.end(), int16_t(0)); p = 0; }

void Filter::clear() { for (int i = 0; i < 4; ++i) a[i] = c[i] = y[i] = 0; x = s1 = s2 = back = dc = 0; }
void Filter::set(int k, int ctl1, int ctl2) {
  kind = k;
  if (k <= FkLadderHigh) {
    low = ctl2; const int w = (k == FkLadderLow ? 0xb54 : 0xe74) * (ctl2 * ctl2 >> 12) >> 12, n = 0xfff - w;
    g = w + (n * (w * 0xccd >> 12) >> 12); h = g * 2 - 0xfff; res = ctl1 * 4000 >> 12;
    q = res * (((n >> 1) * (w + (n * (n * 0x5994 >> 12) >> 12)) >> 12) + 0xfff) >> 12;
  } else if (k <= FkHigh) {
    const int c2 = ctl2 * ctl2 >> 12, e = ctl1 * 0xfdc >> 11; f = c2 * 0xfdc >> 11; r = e + e * 8192 / (0x2000 - f);
    gain = k == FkLow && ctl1 >= 0x898 ? 0x513 - (ctl1 >> 3) - (ctl1 * (0x1000 - c2) >> 17) : 0x400;
  } else if (k == FkPair) { high = ctl1; low = ctl2; }
  else if (k == FkComb) { damp = (ctl1 >> 1) + 0x800; ago = (ctl2 >> 2) + 5; }
  else high = ctl2;
}
int Filter::ladder(int in) {
  in = std::clamp(in, -2048, 2047); in -= y[3] * q >> 12;
  const int a0 = (g * (x + in) >> 12) - (h * y[0] >> 12), a1 = (g * (y[0] + a0) >> 12) - (h * y[1] >> 12), a2 = (g * (y[1] + a1) >> 12) - (h * y[2] >> 12);
  int a3 = (g * (y[2] + a2) >> 12) - (h * y[3] >> 12); a3 -= (a3 * 0x2ab >> 12) * (a3 * a3 >> 12) >> 12;
  y[0] = a0; y[1] = a1; y[2] = a2; y[3] = a3; x = in;
  return kind == FkLadderLow ? a3 : kind == FkLadderBand ? (a2 - a3) * 0x2fff >> 12 : in - a3;
}
int Filter::run(int in, Line *comb) {
  if (kind == FkLadderLow) { const int o = ladder(in); return (o * 0x564 + four(a, low, in) * (res >> 2)) >> 11; }
  if (kind <= FkLadderHigh) return ladder(in) * 0x564 >> 11;
  if (kind <= FkHigh) {
    s1 += f * ((in * 8 - s1) + (r * (s1 - s2) >> 13)) >> 13; s2 += f * (s1 - s2) >> 13;
    return (kind == FkLow ? s2 : kind == FkBand ? s1 - s2 : in * 8 - s2) * gain >> 14;
  }
  if (kind == FkPair) { in = four(a, low, in); return in - four(c, high, in); }
  if (kind == FkBlock) return in - four(c, high, in);
  const int o = comb->read(ago); back = (back * (4096 - damp) >> 12) + (damp * (o * 4000 >> 12) >> 12);
  const int v = back + in; comb->write(v); dc = (v * 2 >> 12) + (dc * 4094 >> 12); return (v - dc) >> 1;
}
int Allpass::run(int x) { const int v = 2 * ((in.read(ago) >> 1) + (x * -gain >> 13) + (out.read(ago) * gain >> 13)); in.write(x); out.write(v); return v; }
} // namespace luna

LunaFx::LunaFx() { clear(); }
void LunaFx::clear() { for (auto &q : slot) { q.wet = 10; clearSlot(q, LxNone); } block.clear(); block.set(FkBlock, 0, 10); toned = mangle = hold = held = reduce = tone = 0; knee = 1.3f; }
void LunaFx::clearSlot(Slot &q, int effect) {
  q.effect = effect;
  if (filters(effect)) { q.filter.clear(); q.filter.set(kindOf(effect), 0, 0); if (effect == LxComb) q.comb.clear(); }
  else if (effect == LxDelay) { std::fill(q.tape.begin(), q.tape.end(), int16_t(0)); q.in.clear(); q.back.clear(); q.in.set(FkPair, 500, 2000); q.back.set(FkPair, 500, 2000); q.feed = 0; q.want = q.now = 1; q.count = q.every = q.readAt = q.writeAt = 0; }
  else if (effect == LxReverb) { for (int i = 0; i < 2; ++i) { q.pass[i].clear(); q.pass[i].ago = i ? 877 : 127; q.pass[i].gain = 2700; } for (auto &l : q.tank) l.clear(); for (int &v : q.tankBack) v = 0; q.tankDamp = 0x200; q.tankFeed = 0x6a4; }
  else if (effect == LxChorus) { for (auto &l : q.voice) l.clear(); for (int i = 0; i < 3; ++i) { q.turn[i] = 0; q.rate[i] = 32; } q.depth = 0; }
  else if (effect == LxPhaser) { for (auto &p : q.stage) { p.clear(); p.ago = 0; p.gain = 1300; } q.sweep = 0; q.sweepRate = 4; q.sweepDepth = 0; }
}
void LunaFx::set(int n, int effect, int ctl1, int ctl2, int wet) {
  auto &q = slot[size_t(n & 1)]; q.wet = std::clamp(wet, 0, 10); effect = std::clamp(effect, 0, LunaEffects - 1); ctl1 = std::clamp(ctl1, 0, LunaKnob); ctl2 = std::clamp(ctl2, 0, LunaKnob);
  if (effect != q.effect) { clearSlot(q, effect); return; }
  if (filters(effect)) q.filter.set(kindOf(effect), ctl1, ctl2);
  else if (effect == LxDrive || effect == LxCrush) { mangle = ctl1; knee = float(ctl1) / 770.f; knee = knee + 1.3f; reduce = ctl2; tone = ctl2 * 8 / 7 + 0x200; }
  else if (effect == LxDelay) {
    q.want = ctl1 * 8;
    if (q.want != q.now) { q.want = std::clamp(q.want, 1, 32767); q.readAt = (q.writeAt - q.now) & 32767; if (q.want != q.now) q.every = 2500 / std::abs(q.want - q.now); }
    q.feed = (ctl2 * 15 >> 4) + 0x100;
  }
  else if (effect == LxReverb) { q.tankDamp = (ctl1 * 7 >> 3) + 0x200; q.tankFeed = (ctl2 >> 1) + 0x6a4; }
  else if (effect == LxChorus) { const uint32_t r = uint32_t(ctl1 * 0xe0 >> 12) + 0x20; q.rate[0] = r; q.rate[1] = r * 0x89 >> 7; q.rate[2] = r * 0xb3 >> 7; q.depth = ctl2; }
  else if (effect == LxPhaser) { q.sweepRate = uint32_t(ctl1 * 0x1fc >> 12) + 4; q.sweepDepth = ctl2; }
}
int LunaFx::drive(int x) {
  const float v = float(block.run(x)) / 2048.f, most = 1.f / knee; float y;
  if (v > most) y = 1; else if (v < -most) y = -1;
  else {
    const float k = float(double(v) * 3.14159265358979323846), vk = v * k, a = float(std::sin(double(vk))), b = float(std::sin(double(k)));
    if (b == 0) y = 0; else { const float u = 1.f / b, p = u * a, m = std::fabs(v), d = m - knee, e = m + 1.f, n = p * d; y = n / e; }
  }
  toned = (toned * (0xfff - tone) >> 12) + (tone * int(y * 2048.f) >> 12); return toned;
}
int LunaFx::crush(int x) { if (hold++ >= reduce >> 6) { hold = 0; held = x; } return held ^ (mangle >> 1); }
int LunaFx::delay(Slot &q, int x) {
  if (q.want != q.now && q.count++ >= q.every) { q.count = 0; q.now += q.want > q.now ? 1 : -1; if (q.now != q.want) q.every = 2500 / std::abs(q.want - q.now); }
  const int y = q.back.run(q.tape[size_t(q.readAt)]); q.readAt = (q.readAt + 1) & 32767;
  q.tape[size_t(q.writeAt)] = int16_t(saturated(q.in.run(x) + (q.feed * y >> 11))); q.writeAt = (q.writeAt + 1) & 32767; return y;
}
int LunaFx::reverb(Slot &q, int x) {
  x = saturated(x); for (auto &p : q.pass) x = p.run(x); x >>= 2; int o = 0;
  for (int i = 0; i < 10; ++i) { int &b = q.tankBack[i]; b = (b * (4096 - q.tankDamp) >> 12) + (q.tankDamp * (q.tank[size_t(i)].read(TankLength[i]) * q.tankFeed >> 12) >> 12); const int v = x + b; q.tank[size_t(i)].write(v); o += i & 1 ? -v : v; }
  return o;
}
int LunaFx::chorus(Slot &q, int x) {
  int o = 0; for (int i = 0; i < 3; ++i) { q.turn[i] += q.rate[i]; while (q.turn[i] > uint32_t(Sweep)) q.turn[i] -= uint32_t(Sweep); const int v = q.voice[size_t(i)].read(((q.depth * lfo(q.turn[i]) >> 16) + VoiceLength[i]) >> 4); q.voice[size_t(i)].write(x + (v * q.depth >> 13)); o += v; }
  return o * 2 / 3;
}
int LunaFx::phaser(Slot &q, int x) {
  q.sweep += q.sweepRate; while (q.sweep > uint32_t(Sweep)) q.sweep -= uint32_t(Sweep); const int m = q.sweepDepth * lfo(q.sweep) >> 16; x += x * q.sweepDepth >> 12;
  for (int i = 0; i < 4; ++i) { q.stage[i].ago = (StageLength[i] + m) >> 4; x = q.stage[i].run(x); } return x;
}
int LunaFx::run(int adc) {
  int x = adc - 2048;
  for (auto &q : slot) if (q.effect != LxNone) {
    int y = 0; switch (q.effect) { case LxDrive: y = drive(x); break; case LxCrush: y = crush(x); break; case LxDelay: y = delay(q, x); break; case LxReverb: y = reverb(q, x); break; case LxChorus: y = chorus(q, x); break; case LxPhaser: y = phaser(q, x); break; default: y = q.filter.run(x, &q.comb); }
    x = (Wet[10 - q.wet] * x + Wet[q.wet] * y) >> 4;
  }
  const int v = (x + 2048) * 8; return v < -0x13 ? 0 : v >= 0xa000 ? 0x7ff : v / 20;
}
} // namespace amalthea
