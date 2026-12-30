// SPDX-License-Identifier: GPL-3.0-or-later
// Fizmo's board, its wave chip and what surrounds the processor (vault_fizmo_core.hpp; ported from Gizmo, MIT).
#include "vault_fizmo_core.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#if defined(__aarch64__)
#include <arm_neon.h>
#endif
namespace amalthea::fizmo {
namespace {
constexpr u32 RamBase = 0x0be00000, StackTop = 0x0be30000, OttoBase = 0x00400000, EspBase = 0x00800000, IoBase = 0x00f00000, OsStart = 0x4000, VoiceBegins = 0x1f522;
constexpr u64 ByteCycles = CpuHz / 3125, Never = ~u64(0); constexpr int MostBlock = 512, Mixed = 15, EffectLoaded = 0x7236, EffectCountdown = 0x7174;
constexpr float FullScale = 8388608, BusGain = 128;       // (the busses' level: measured by Gizmo's authors from the noise under recorded notes)
i32 rampStep(u16 v) { const i32 s = i16(v & ~1); return v & 1 ? s : s * 8; }   // bit 0: eight times slower
float resCoeff(u32 c) { const int s = int(c & 15), m = int(c >> 4 & 15); const float t = std::ldexp(1.f, -m); return std::ldexp(1.f, -s) * (c & 0x100 ? 1 - t : 1 + t); }
inline float gainOf(i32 level) { const u32 c = u32(level) >> (Otto::RampFrac + 4); if (c <= 255) return 0; const u32 b = (c + (111u << 8)) << 15; float f; std::memcpy(&f, &b, 4); return f; }
u32 mask(bool on) { return on ? ~0u : 0; }
i32 whole(float x) { return i32(std::clamp(x, -2147483648.f, 2147483520.f)); }
} // namespace

// ---------------------------------------------------------------- OTTO48
static void setStep(Otto::Voice &v, float bent) { u64 s = u64(v.fc) << (Otto::Frac - 11); if (bent != 1) s = u64(double(s) * double(bent)); v.step = v.cr & Otto::Dir ? 0 - s : s; }
void Otto::bend(int i, float by) { if (bent[i] == by) return; bent[i] = by; setStep(v[size_t(i)], by); }
static void wrap(Otto::Voice &v, float bent) {   // over the end of its region, either way
  if (v.cr & Otto::Irqe) v.cr |= Otto::Irq;
  const bool back = v.cr & Otto::Dir; const u64 from = back ? v.start : v.end, to = back ? v.end : v.start, over = back ? v.start - v.acc : v.acc - v.end;
  auto go = [&](u64 base, bool b) { return (b ? base - over : base + over) & Otto::AccMask; };
  switch (v.cr & Otto::Loop) {
    case 0: v.cr |= Otto::Stop0; break;
    case Otto::Lpe: v.acc = go(to, back); break;
    case Otto::Ble: v.acc = go(to, back); v.cr = u16((v.cr & ~Otto::Loop) | Otto::Lei); break;   // (a transwave: once more from the start, then on until the program gives it the next frame)
    default: v.acc = go(from, !back); v.cr ^= Otto::Dir; setStep(v, bent);
  }
}
u32 Otto::read(u32 off) {
  switch (off) { case 0x78: { const u8 was = irqv; irqv = 0x80; raise(); return was; } case 0x7c: return page; case 0x6c: return active - 1; case 0x70: return mode; default: break; }
  const u32 i = page & 0x3f; if (i >= u32(Voices)) return 0;
  const auto &q = v[i]; auto reg = [&](int n) { return u32(a.level[n][i] >> RampFrac); }; auto lo = [](u64 x) { return u32(x >> Nibble & 15); };
  switch (off) {
    case 0x00: return q.cr; case 0x04: return q.fc; case 0x08: return reg(Lvol); case 0x0c: return q.rawRamp[0]; case 0x10: return reg(Rvol); case 0x14: return q.rawRamp[1]; case 0x18: return u32(a.count[i]);
    case 0x1c: return reg(K2); case 0x20: return q.rawRamp[2]; case 0x24: return reg(K1); case 0x28: return q.rawRamp[3]; case 0x2c: return u32(q.start >> Frac); case 0x30: return u32(q.end >> Frac); case 0x34: return lo(q.end); case 0x38: return u32(q.acc >> Frac); case 0x3c: return lo(q.acc);
    case 0x40: case 0x44: case 0x48: case 0x4c: case 0x50: case 0x54: if (off == 0x48 && (q.cr & Res)) return q.resReg; return u32(whole(a.o[(off - 0x40) / 4][i])) & 0x3ffff;
    default: return 0;
  }
}
void Otto::write(u32 off, u32 w) {
  switch (off) { case 0x7c: page = w; return; case 0x6c: active = std::min<u32>((w & 0x3f) + 1, Voices); return; case 0x70: mode = w; return; default: break; }
  const u32 i = page & 0x3f; if (i >= u32(Voices)) return;
  auto &q = v[i]; const i32 reg = i32(w & 0xffff) << RampFrac, step = rampStep(u16(w));
  auto hi = [&](u64 old) { return u64(w) << Frac | (old & ((1u << Frac) - 1)); }; auto lo = [&](u64 old) { return old >> Frac << Frac | u64(w & 15) << Nibble; }; auto ramp = [&](int r, int n) { q.rawRamp[r] = u16(w); a.ramp[n][i] = step; };
  switch (off) {
    case 0x00: q.cr = u16(w); q.bus = u8(w >> 12 & 15); if (w & Start) q.cr &= u16(~Stop); setStep(q, bent[i]); a.run[i] = mask(!(q.cr & Stop) && !dead[i]); a.resonant[i] = mask(q.cr & Res); a.lp3[i] = mask(q.cr & Lp3); a.lp4[i] = mask(q.cr & Lp4); break;
    case 0x04: q.fc = w & 0x1fffff; setStep(q, bent[i]); break;
    case 0x08: a.level[Lvol][i] = reg; break; case 0x0c: ramp(0, Lvol); break; case 0x10: a.level[Rvol][i] = reg; break; case 0x14: ramp(1, Rvol); break; case 0x18: a.count[i] = i32(w & 0x1ff); break;
    case 0x1c: a.level[K2][i] = reg; break; case 0x20: ramp(2, K2); break; case 0x24: a.level[K1][i] = reg; break; case 0x28: ramp(3, K1); break;
    case 0x2c: q.start = hi(q.start); break; case 0x30: q.end = hi(q.end); break; case 0x34: q.end = lo(q.end); break; case 0x38: q.acc = hi(q.acc); break; case 0x3c: q.acc = lo(q.acc); break;
    case 0x40: case 0x44: case 0x48: case 0x4c: case 0x50: case 0x54:
      if (off == 0x48 && (q.cr & Res)) { q.resReg = w; a.damp[i] = resCoeff(w & 0x1ff); a.resGain[i] = resCoeff(w >> 9 & 0x1ff); } else a.o[(off - 0x40) / 4][i] = float(i32(w << 14) >> 14);
      break;
    default: break;
  }
}
void Otto::raise() { if (!(irqv & 0x80)) return; for (int i = 0; i < Voices; ++i) if (v[size_t(i)].cr & Irq) { v[size_t(i)].cr &= u16(~Irq); irqv = u8(i); return; } }
bool Otto::sounds(int i) const { return !(v[size_t(i)].cr & Stop) && gainOf(a.level[Lvol][i]) + gainOf(a.level[Rvol][i]) > 0; }
u64 Otto::quiet() const {
  u64 least = Never;
  for (u32 i = 0; i < active; ++i) {
    const auto &q = v[i]; if ((q.cr & (Irqe | Lei | Stop)) != Irqe || !q.fc) continue;
    const u64 left = q.cr & Dir ? (q.acc > q.start ? q.acc - q.start : 0) : (q.end > q.acc ? q.end - q.acc : 0), step = q.cr & Dir ? 0 - q.step : q.step; if (!step) continue;
    if (least < 4096 && left >= least * step) continue;   // (no division where it cannot be sooner)
    least = std::min(least, left / step);
  }
  return least == Never ? Never : least + 1;
}

// Ramps, the four poles and the volumes of four voices. Filter types are the seven the operating system names; both forms of a pole are worked out and one is taken.
static void four(Otto::Lanes &l, const float *louder, int i) {
#if defined(__aarch64__)
  const int32x4_t most = vdupq_n_s32((0x10000 << Otto::RampFrac) - 1), zero = vdupq_n_s32(0); const int32x4_t count = vld1q_s32(l.count + i); const int32x4_t on = vreinterpretq_s32_u32(vcgtq_s32(count, zero));
  int32x4_t level[4]; for (int n = 0; n < 4; ++n) { level[n] = vminq_s32(vmaxq_s32(vaddq_s32(vld1q_s32(l.level[n] + i), vandq_s32(vld1q_s32(l.ramp[n] + i), on)), zero), most); vst1q_s32(l.level[n] + i, level[n]); }
  vst1q_s32(l.count + i, vaddq_s32(count, on));
  const float32x4_t half = vdupq_n_f32(.5f), k1 = vmulq_n_f32(vcvtq_f32_s32(vshrq_n_s32(level[Otto::K1], 15)), 1.f / 4096), k2 = vmulq_n_f32(vcvtq_f32_s32(vshrq_n_s32(level[Otto::K2], 15)), 1.f / 4096);
  const float32x4_t near = vld1q_f32(l.near + i), far = vld1q_f32(l.far + i), x = vmulq_n_f32(vaddq_f32(near, vmulq_f32(vsubq_f32(far, near), vmulq_n_f32(vld1q_f32(l.frac + i), 1.f / 2048))), 2.f);
  const uint32x4_t run = vld1q_u32(l.run + i), resonant = vld1q_u32(l.resonant + i), lp3 = vld1q_u32(l.lp3 + i), lp4 = vld1q_u32(l.lp4 + i);
  float32x4_t o[6]; for (int n = 0; n < 6; ++n) o[n] = vld1q_f32(l.o[n] + i);
  const float32x4_t damp = vld1q_f32(l.damp + i), rg = vld1q_f32(l.resGain + i);
  auto mix = [](float32x4_t a, float32x4_t b, float32x4_t k) { return vaddq_f32(a, vmulq_f32(k, vsubq_f32(b, a))); };
  auto pair = [&](float32x4_t in, float32x4_t &band, float32x4_t &low, float32x4_t k) { low = vaddq_f32(low, vmulq_f32(k, band)); band = vaddq_f32(band, vmulq_f32(k, vsubq_f32(vsubq_f32(vmulq_f32(rg, in), low), vmulq_f32(damp, band)))); };
  // poles 1 and 2: low pass on K1, or a resonant pair
  const float32x4_t y1 = mix(o[5], x, k1), plain = mix(o[4], y1, k1); float32x4_t band = o[5], low = o[4]; pair(x, band, low, k1); const float32x4_t y2 = vbslq_f32(resonant, low, plain);
  const uint32x4_t both = vandq_u32(resonant, lp3), bandPass = vandq_u32(both, lp4), bypass = vbicq_u32(both, lp4); const float32x4_t hp = vaddq_f32(half, vmulq_f32(half, k2));
  // pole 3: low pass on K1 or K2, or high pass on K2; pole 4: either on K2; or both the second resonant pair
  const float32x4_t x3 = o[4], x4 = o[2]; float32x4_t y3 = vbslq_f32(vorrq_u32(lp3, lp4), mix(o[2], y2, vbslq_f32(lp3, k1, k2)), vaddq_f32(vsubq_f32(y2, x3), vmulq_f32(o[2], hp)));
  float32x4_t y4 = vbslq_f32(lp4, mix(o[0], y3, k2), vaddq_f32(vsubq_f32(y3, x4), vmulq_f32(o[0], hp)));
  float32x4_t band2 = vbslq_f32(bandPass, o[0], o[2]), low2 = vbslq_f32(bandPass, o[2], o[0]); pair(vbslq_f32(bandPass, band, low), band2, low2, k2);
  y3 = vbslq_f32(resonant, vbslq_f32(bandPass, low2, band2), y3); y4 = vbslq_f32(bypass, x, vbslq_f32(resonant, vbslq_f32(bandPass, band2, low2), y4));
  const float32x4_t to[6] = {y4, x4, y3, x3, y2, vbslq_f32(resonant, band, y1)}; for (int n = 0; n < 6; ++n) vst1q_f32(l.o[n] + i, vbslq_f32(run, to[n], o[n]));
  // a volume is a number with an exponent of its own: its bits are moved into place
  auto gain = [](int32x4_t q) { const uint32x4_t c = vshrq_n_u32(vreinterpretq_u32_s32(q), 15); return vreinterpretq_f32_u32(vandq_u32(vshlq_n_u32(vaddq_u32(c, vdupq_n_u32(111u << 8)), 15), vcgtq_u32(c, vdupq_n_u32(255)))); };
  const float32x4_t out = vmulq_f32(y4, vld1q_f32(louder + i)); vst1q_f32(l.left + i, vmulq_f32(out, gain(level[Otto::Lvol]))); vst1q_f32(l.right + i, vmulq_f32(out, gain(level[Otto::Rvol])));
#else
  for (const int e = i + 4; i < e; ++i) {
    for (int n = 0; n < 4; ++n) l.level[n][i] = std::clamp(l.level[n][i] + (l.count[i] > 0 ? l.ramp[n][i] : 0), 0, (0x10000 << Otto::RampFrac) - 1);
    l.count[i] -= l.count[i] > 0;
    const float k1 = float(l.level[Otto::K1][i] >> 15) * (1.f / 4096), k2 = float(l.level[Otto::K2][i] >> 15) * (1.f / 4096), x = 2 * (l.near[i] + (l.far[i] - l.near[i]) * (l.frac[i] * (1.f / 2048))); float o[6]; for (int n = 0; n < 6; ++n) o[n] = l.o[n][i];
    const bool resonant = l.resonant[i], lp3 = l.lp3[i], lp4 = l.lp4[i]; auto pair = [&](float in, float &band, float &low, float k) { low = low + k * band; band = band + k * (l.resGain[i] * in - low - l.damp[i] * band); };
    const float y1 = o[5] + k1 * (x - o[5]), plain = o[4] + k1 * (y1 - o[4]); float band = o[5], low = o[4]; pair(x, band, low, k1);
    const float y2 = resonant ? low : plain, hp = .5f + .5f * k2, x3 = o[4], x4 = o[2]; const bool bandPass = resonant && lp3 && lp4, bypass = resonant && lp3 && !lp4;
    float y3 = lp3 || lp4 ? o[2] + (lp3 ? k1 : k2) * (y2 - o[2]) : y2 - x3 + o[2] * hp, y4 = lp4 ? o[0] + k2 * (y3 - o[0]) : y3 - x4 + o[0] * hp;
    float band2 = bandPass ? o[0] : o[2], low2 = bandPass ? o[2] : o[0]; pair(bandPass ? band : low, band2, low2, k2); if (resonant) { y3 = bandPass ? low2 : band2; y4 = bandPass ? band2 : low2; } if (bypass) y4 = x;
    if (l.run[i]) { l.o[5][i] = resonant ? band : y1; l.o[4][i] = y2; l.o[3][i] = x3; l.o[2][i] = y3; l.o[1][i] = x4; l.o[0][i] = y4; }
    const float out = y4 * louder[i]; l.left[i] = out * gainOf(l.level[Otto::Lvol][i]); l.right[i] = out * gainOf(l.level[Otto::Rvol][i]);
  }
#endif
}
void Otto::sample(float (*out)[2]) {
  bool asks = false; u64 ended = 0, going = 0; const int n = int(active);
  for (int i = 0; i < n; ++i) {
    if (!a.run[i]) continue;
    going |= u64(1) << i; auto &q = v[size_t(i)]; const u64 word = q.acc >> Frac; const u32 at = u32(word & 0xfffffff);
    if (at + 1 < WaveWords && (word >> 28 & 3) == 2) { a.near[i] = float(rom[at]); a.far[i] = float(rom[at + 1]); } else a.near[i] = a.far[i] = 0;
    a.frac[i] = float(u32(q.acc >> 4) & 0x7ff); q.acc = (q.acc + q.step) & AccMask; const bool past = q.cr & Dir ? q.acc < q.start : q.acc > q.end;
    if (past && !(q.cr & Lei)) { wrap(q, bent[i]); asks |= (q.cr & Irq) != 0; if (q.cr & Stop) ended |= u64(1) << i; }
  }
  std::memset(out, 0, sizeof(float) * 32);
  for (int i = 0; i < Voices; i += 4) {   // (a voice at rest still has its ramps to finish)
    if (going >> i & 15) four(a, louder, i);
    else for (int k = i; k < i + 4; ++k) if (a.count[k] > 0) { --a.count[k]; for (auto n4 = 0; n4 < 4; ++n4) a.level[n4][k] = std::clamp(a.level[n4][k] + a.ramp[n4][k], 0, (0x10000 << RampFrac) - 1); }
  }
  for (u64 g = going; g; g &= g - 1) { const int k = __builtin_ctzll(g); auto &b = out[v[size_t(k)].bus]; b[0] += a.left[k]; b[1] += a.right[k]; }
  for (; ended; ended &= ended - 1) a.run[__builtin_ctzll(ended)] = 0;   // (a voice that ran off its end still played this sample)
  if (asks) raise();
}

// ---------------------------------------------------------------- around the processor
static bool timerRuns(const Timer &t) { return (t.cr & 0x8200) == 0x8200; }
static u64 timerPeriod(const Timer &t) { return 2 * u64(t.preload ? t.preload : 0x10000); }
static bool txReady(const Channel &c, u64 now) { return c.txOn && now >= c.txUntil; }
void Machine::updateIrq() {
  u8 level = 0, vector = 0; auto offer = [&](bool on, u8 l, u8 v) { if (on && l > level) { level = l; vector = v; } };
  offer(otto.irq(), 5, 29); offer(timer.timeout && (timer.cr & 0x4000), u8(timer.ir >> 8 & 7), u8(timer.ir)); offer((duart.ier & isr()) != 0, duart.ilr & 7, duart.ivr);
  wake |= level != irqLevel || vector != irqVector; irqLevel = level; irqVector = vector;
}
// Samples that have gone by since the last time. The processor sees the chips through their registers alone, and every access comes here first.
void Machine::catchUp() {
  for (; due > 0; --due, ++done) {
    float *f = block[done]; for (int c = 0; c < 2; ++c) esp.serIn[0][c] = i32(std::clamp(f[c] * FullScale, -FullScale, FullScale - 1));
    otto.sample(busses); for (int b = 0; b < Mixed; ++b) for (int c = 0; c < 2; ++c) esp.mix[2 * b + c] = i32(std::clamp(busses[b][c] * BusGain, -FullScale, FullScale - 1));
    esp.sample(); for (int c = 0; c < 2; ++c) f[c] = float(esp.serOut[1][c]) / FullScale;
  }
  if (otto.irq()) updateIrq();
}
void Machine::sync() { if (due) catchUp(); horizon = 1; }
void Machine::period() { if (++due >= horizon) { catchUp(); horizon = int(std::min<u64>(otto.quiet(), MostBlock)); } }
u16 Machine::timerRead(u32 off) const {
  switch (off) {
    case 4: return timer.ir; case 6: return timer.cr; case 8: return u16((timer.timeout ? 0x4000 : 0) | (timer.timeout && (timer.cr & 0x4000) ? 0x8000 : 0) | (timerRuns(timer) ? 0x400 : 0));
    case 0xa: return timerRuns(timer) ? u16((timer.deadline > now ? timer.deadline - now : 0) / 2) : u16(0); case 0xc: return timer.preload; case 0x10: return timer.reg610; default: return 0;
  }
}
void Machine::timerWrite(u32 off, u16 v) {
  switch (off) {
    case 4: timer.ir = v; break; case 6: { const bool was = timerRuns(timer); timer.cr = v; if (timerRuns(timer) && !was) timer.deadline = now + timerPeriod(timer); break; }
    case 8: if (v & 0x4000) timer.timeout = false; break; case 0xc: timer.preload = v; break; case 0x10: timer.reg610 = v; break; default: break;
  }
}
u8 Machine::isr() const { auto bits = [&](const Channel &c) { return u8(u8(txReady(c, now)) | u8(c.in > 0) << 1); }; return u8(bits(duart.ch[0]) | bits(duart.ch[1]) << 4); }
void Machine::take(Channel &c) { while (now >= c.rxAt && c.in < 3 && c.rxOn && c.head != c.tail) { c.fifo[c.in++] = c.wire[c.tail++ % c.wire.size()]; c.rxAt = std::max(c.rxAt, now) + ByteCycles; } }
u8 Machine::duartRead(u32 off) {
  auto &c = duart.ch[off & 8 ? 1 : 0];
  switch (off) {
    case 0x01: return duart.mcr; case 0x04: return duart.ilr; case 0x05: return duart.ivr; case 0x10: case 0x18: return c.mr1; case 0x11: case 0x19: return u8(u8(c.in > 0) | u8(c.in >= 3) << 1 | (txReady(c, now) ? 0xc : 0));
    case 0x13: case 0x1b: { if (!c.in) return 0; const u8 b = c.fifo[0]; c.fifo[0] = c.fifo[1]; c.fifo[1] = c.fifo[2]; --c.in; return b; }
    case 0x15: return isr(); case 0x20: case 0x21: return duart.ch[off & 1].mr2; default: return 0;
  }
}
void Machine::duartWrite(u32 off, u8 v) {
  auto &c = duart.ch[off & 8 ? 1 : 0];
  switch (off) {
    case 0x01: duart.mcr = v; break; case 0x04: duart.ilr = v; break; case 0x05: duart.ivr = v; break; case 0x10: case 0x18: c.mr1 = v; break; case 0x11: case 0x19: c.csr = v; break;
    case 0x12: case 0x1a:
      if ((v >> 4 & 7) == 2) { c.rxOn = false; c.in = 0; } else if ((v >> 4 & 7) == 3) c.txOn = false;
      if ((v & 3) == 1) c.rxOn = true; else if ((v & 3) == 2) c.rxOn = false;
      if ((v >> 2 & 3) == 1) c.txOn = true; else if ((v >> 2 & 3) == 2) c.txOn = false;
      break;
    case 0x13: case 0x1b: if (c.out < 64) c.sent[c.out++] = v; c.txUntil = now + ByteCycles; break;
    case 0x14: duart.acr = v; break; case 0x15: duart.ier = v; break; case 0x1e: duart.op |= v; break; case 0x1f: duart.op &= u8(~v); break; case 0x20: case 0x21: duart.ch[off & 1].mr2 = v; break; default: break;
  }
}
void Machine::events() {
  while (timerRuns(timer) && now >= timer.deadline) { timer.timeout = true; timer.deadline += timerPeriod(timer); }
  for (auto &c : duart.ch) take(c);
  updateIrq(); nextEvent = timerRuns(timer) ? timer.deadline : Never;
  for (auto &c : duart.ch) { if (c.head != c.tail && c.rxOn && c.in < 3) nextEvent = std::min(nextEvent, c.rxAt); if (c.txUntil > now) nextEvent = std::min(nextEvent, c.txUntil); }
  wake = true;
}
u8 Machine::ioR8(u32 a) {
  const u32 o = a & 0xfff; if (o < 0x80) return sim[o]; if (o >= 0x600 && o <= 0x613) return u8(timerRead((o - 0x600) & ~1u) >> (8 * (~o & 1)));
  if (o >= 0x700 && o <= 0x721) { const u8 v = duartRead(o - 0x700); events(); return v; } if (o >= 0x780 && o <= 0x79f) return u8(dma[(o - 0x780) / 2] >> (8 * (~o & 1))); return 0;
}
void Machine::ioW8(u32 a, u8 v) {
  const u32 o = a & 0xfff, sh = 8 * (~o & 1); if (o < 0x80) sim[o] = v; else if (o == 0x608) { timerWrite(8, u16(v << 8)); events(); }
  else if (o >= 0x600 && o <= 0x613) { const u32 r = (o - 0x600) & ~1u; timerWrite(r, u16((timerRead(r) & ~(0xffu << sh)) | u32(v) << sh)); events(); }
  else if (o >= 0x700 && o <= 0x721) { duartWrite(o - 0x700, v); events(); } else if (o >= 0x780 && o <= 0x79f) { auto &r = dma[(o - 0x780) / 2]; r = u16((r & ~(0xffu << sh)) | u32(v) << sh); }
}
void Machine::ioW16(u32 a, u16 v) {
  const u32 o = a & 0xfff; if (o >= 0x600 && o <= 0x613) { timerWrite(o - 0x600, v); events(); return; }
  if (o >= 0x780 && o <= 0x79f) {   // DMA: a transfer begins as its start bit is written, and is over at once
    dma[(o - 0x780) / 2] = v; if (!(dma[4] & 1)) return;
    auto at = [&](int i) { return u32(dma[i]) << 16 | dma[i + 1]; }; auto to = [&](int i, u32 x) { dma[i] = u16(x >> 16); dma[i + 1] = u16(x); };
    const u32 src = at(6), dst = at(8), n = at(10); to(6, src + n); to(8, dst + n); to(10, 0); dma[4] &= u16(~1); dma[5] |= 0x4000; for (u32 i = 0; i < n; ++i) w8(dst + i, r8(src + i)); return;
  }
  ioW8(a, u8(v >> 8)); ioW8(a + 1, u8(v));
}

// ---- memory
static inline u16 be16(const u8 *p) { return u16(p[0] << 8 | p[1]); }
static inline u32 be32(const u8 *p) { u32 x; std::memcpy(&x, p, 4); return __builtin_bswap32(x); }
inline u8 Machine::r8(u32 a) {
  const u32 i = a - RamBase; if (i < RamSize) return ram[i]; if (a < FlashSize) return rom->flash[a];
  if (a - EspBase < 0x20) { sync(); return esp.hostRead(a); } if (a - IoBase < 0x1000) return ioR8(a); return 0xff;
}
inline u16 Machine::r16(u32 a) { const u32 i = a - RamBase; if (i < RamSize - 1) return be16(ram.data() + i); if (a < FlashSize - 1) return be16(rom->flash.data() + a); const u8 h = r8(a); return u16(h << 8 | r8(a + 1)); }
inline u32 Machine::r32(u32 a) {
  const u32 i = a - RamBase; if (i < RamSize - 3) return be32(ram.data() + i); if ((a & ~0x7fu) == OttoBase) { sync(); const u32 v = otto.read(a & 0x7f); updateIrq(); return v; }
  const u16 h = r16(a); return u32(h) << 16 | r16(a + 2);
}
inline u16 Machine::fetch(u32 a) { if (a < FlashSize - 1) return be16(rom->flash.data() + a); return r16(a); }
inline void Machine::w8(u32 a, u8 v) { const u32 i = a - RamBase; if (i < RamSize) ram[i] = v; else if (a - EspBase < 0x20) { sync(); esp.hostWrite(a, v); } else if (a - IoBase < 0x1000) ioW8(a, v); }
inline void Machine::w16(u32 a, u16 v) {
  const u32 i = a - RamBase; if (i < RamSize - 1) { ram[i] = u8(v >> 8); ram[i + 1] = u8(v); return; } if (a < FlashSize) return;   // (its flash is never written: nothing is saved here)
  if (a - IoBase < 0x1000) { ioW16(a, v); return; } w8(a, u8(v >> 8)); w8(a + 1, u8(v));
}
inline void Machine::w32(u32 a, u32 v) {
  const u32 i = a - RamBase; if (i < RamSize - 3) { const u32 x = __builtin_bswap32(v); std::memcpy(ram.data() + i, &x, 4); return; }
  if ((a & ~0x7fu) == OttoBase) {   // (a voice begins at one place in the program, whose fifth address register is then at what it knows of it)
    sync(); const u32 q = otto.page & 0x3f; const bool begins = !(a & 0x7f) && cpu.opPc == VoiceBegins && q < u32(Voices); if (begins) { const u32 at = cpu.a[5] - RamBase + 0x46; record[q] = at < RamSize && at > 0x46 ? at : 0; ++born[q]; otto.dead[q] = false; otto.louder[q] = 1; otto.bend(int(q), factor(int(q))); }
    otto.write(a & 0x7f, v); return;
  } w16(a, u16(v >> 16)); w16(a + 2, u16(v));
}
#include "vault_fizmo_cpu.inc"

// ---- time
Machine::Machine(std::shared_ptr<const Rom> r) : rom(std::move(r)) { tuned.fill(1); lifted.fill(1); otto.rom = rom->wave.data(); cpu.a[7] = r32(0); cpu.pc = r32(4); }
void Machine::until(u64 to) {
  u64 limit = std::min(to, nextEvent);
  for (;;) {
    if (cpu.cycles >= limit) { if (cpu.cycles >= to) return; now = cpu.cycles; events(); }
    if (wake) { wake = false; if (irqLevel != cpu.irqLevel || irqVector != cpu.irqVector) { cpu.irqLevel = irqLevel; cpu.irqVector = irqVector; cpu.recheck = true; } limit = std::min(to, nextEvent); }
    now = cpu.cycles; step();
  }
}
void Machine::render(float (*audio)[2], int n) {
  while (n > 0) {
    const int part = std::min(n, MostBlock); block = audio; done = 0;
    for (int i = 0; i < part; ++i) { phase += CpuHz; until(phase / Rate); if (duart.ch[0].out) panelTraffic(); duart.ch[1].out = 0; period(); }
    catchUp(); horizon = 1; block = nullptr; audio += part; n -= part;   // (how far the chip is quiet was counted from before: count anew)
  }
}
void Machine::run(int n) { float none[64][2]; while (n > 0) { const int part = std::min(n, 64); std::memset(none, 0, sizeof none); render(none, part); n -= part; } }
void Machine::feed(int ch, const u8 *b, int n) { auto &c = duart.ch[ch]; for (int i = 0; i < n && c.head - c.tail < c.wire.size(); ++i) c.wire[c.head++ % c.wire.size()] = b[i]; nextEvent = 0; }
void Machine::midi(const u8 *b, int n) { feed(1, b, n); }
void Machine::turn(int k, int position) { const u16 v = u16(std::clamp(position, 0, 1023)); panel.knobs[k] = v; const u8 b[3] = {u8(0xb0 | v >> 7), u8(k), u8(v & 0x7f)}; feed(0, b, 3); }
void Machine::press(int k, bool down) { const u8 b[2] = {u8(0x80 | (down ? 1 : 0)), u8(k)}; feed(0, b, 2); }
void Machine::panelTraffic() {   // what the front panel's own processor makes of what it is sent
  auto &c = duart.ch[0]; u8 sent[64]; const int n = c.out; std::memcpy(sent, c.sent, size_t(n)); c.out = 0;
  for (int i = 0; i < n; ++i) {
    const u8 b = sent[i]; auto &p = panel; if (b >= 0x80) { p.pending = b; if (b == 0xf4) for (int k = 0; k < 26; ++k) turn(k, p.knobs[k]); continue; }
    if (p.pending == 0xf0 && b == 0x33) { const u8 hello[2] = {0xf0, 0x33}; feed(0, hello, 2); } else if (p.pending >= 0x90 && p.pending <= 0x92) { if (b < 32) p.leds[b] = u8(p.pending - 0x90); }
    else if (p.pending >= 0x93 && p.pending <= 0x96) p.digits[0x96 - p.pending] = b; else if (p.pending == 0x97) p.punctuation = b;
  }
}
bool Machine::takesEffects() const { const u32 c = be32(ram.data() + EffectCountdown); return ram[EffectLoaded] && (!c || c > 100); }
bool Machine::boot() {
  bool on = false; for (int i = 0; i < 8 * Rate / 64 && !on; ++i) { run(64); on = (panel.digits[0] == 0x67 || panel.digits[0] == 0x3d) && panel.digits[1] == 0; }
  run(Rate / 5); for (int i = 0; i < Rate / 64 && !takesEffects(); ++i) run(64);
  return on && !cpu.illegal;
}

// ---------------------------------------------------------------- Ensoniq's update
// What the operating system wants of the 16 KB below it, which were never in an update: a stack pointer, a way in, and two routines it calls only
// to write its flash, which here return at once.
static void bootSector(std::vector<u8> &f) {
  const u8 entry[4] = {f[0x4004], f[0x4005], f[0x4006], f[0x4007]}; std::fill(f.begin(), f.begin() + OsStart, u8(0xff)); auto put = [&](u32 at, u32 v) { for (u32 i = 0; i < 4; ++i) f[at + i] = u8(v >> (24 - 8 * i)); };
  for (u32 a = 0; a < 0x400; a += 4) put(a, 0x400);
  put(0, StackTop); std::copy(entry, entry + 4, f.begin() + 4); put(0x3ec, 0x402); put(0x3f8, 0x402); put(0x400, 0x60fe4e75);   // bra *, rts
}
bool fizmoImage(const std::vector<u8> &m, std::vector<u8> &flash) {
  flash.assign(FlashSize, 0xff); size_t p = 0; const size_t n = m.size(); int blocks = 0;
  auto varlen = [&](size_t end, u32 &v) { v = 0; for (int i = 0; i < 4 && p < end; ++i) { const u8 b = m[p++]; v = v << 7 | (b & 0x7f); if (b < 0x80) return true; } return false; };
  auto number = [&](size_t at) { u64 v = 0; for (int i = 4; i >= 0; --i) v = v << 7 | (m[at + size_t(i)] & 0x7f); return u32(v); };   // five groups of seven bits, the lowest first
  while (p + 8 <= n) {
    const bool track = !std::memcmp(m.data() + p, "MTrk", 4); const size_t len = be32(m.data() + p + 4); p += 8; if (len > n - p) return false;
    const size_t end = p + len; if (!track) { p = end; continue; } u8 running = 0; u32 x = 0;
    while (p < end) {
      if (!varlen(end, x) || p >= end) return false; if (m[p] & 0x80) running = m[p++];
      if (running == 0xff) { ++p; if (!varlen(end, x) || x > end - p) return false; p += x; continue; }
      if (running >= 0xc0 && running < 0xe0) { ++p; continue; } if (running != 0xf0 && running != 0xf7) { if (running < 0x80) return false; p += 2; continue; }
      if (!varlen(end, x) || x > end - p) return false;
      const size_t at = p; size_t stop = p + x; p = stop; if (x < 21 || std::memcmp(m.data() + at, "\x0f\x11\x01\x00\x17", 5)) continue; if (m[stop - 1] == 0xf7) --stop;
      const u32 to = number(at + 5), size = number(at + 10), sum = number(stop - 5); if (to < OsStart || to > FlashSize || size > FlashSize - to || (stop - 5 - (at + 15)) * 7 / 8 < size) return false;
      u32 acc = 0, total = 0; int bits = 0; size_t from = at + 15;
      for (u32 i = 0; i < size; ++i) { while (bits < 8) { acc |= (from < stop - 5 ? u32(m[from++] & 0x7f) : 0) << bits; bits += 7; } flash[to + i] = u8(acc); total += u8(acc); acc >>= 8; bits -= 8; }
      if (total != sum) return false; ++blocks;
    }
  }
  if (!blocks) return false; const u32 entry = be32(flash.data() + OsStart + 4); if (entry < OsStart || entry >= FlashSize || (entry & 1)) return false;
  bootSector(flash); return true;
}
} // namespace amalthea::fizmo
