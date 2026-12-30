// SPDX-License-Identifier: GPL-3.0-or-later AND BSD-3-Clause
// The JD-990's processor, a Hitachi H8/570: its instructions with the time each takes, its interrupts and what its system uses of what is on the chip.
// After sound-carcass (vault_jd990_core.cpp has its licence), cut to this one part and made quicker: plain memory is reached by pages, and its
// timers are told of the time passed only when something of theirs is due or looked at. The same cycles come out, which ~/tools/jd990_re proves.
#include "vault_jd990_core.hpp"
#include <algorithm>
namespace amalthea::jd990 {
namespace {
enum : u16 { C = 1, V = 2, Z = 4, N = 8, SrMask = 0x870f };
enum { Reg, Ind, D8, D16, PreDec, PostInc, Abs8, Abs16, Imm8, Imm16 };
enum { WdtCsr = 0x0a, WdtCount = 0x0b, SciBase = 0x18, SciMode = 0x18, SciRate, SciControl, SciOut, SciStatus, SciIn, PwmControl = 0x20, PwmStatus, PwmOut, PwmNext, PwmCompare = 0x26, PwmHigh = 0x2c, PwmLow, IsfH = 0x30, IcfH = 0x36, IcfL, IefH, ClearH = 0x3c, Every = 0x3f, Data = 0x40, IspControl = 0x99, Priority = 0xc0, SysRam = 0xc9, SysMode = 0xca, SysStandby = 0xcb, Sys1 = 0xcc, SysResetH = 0xce, SysResetL = 0xcf, AdcControl = 8 };
constexpr int PortData[13] = {-1, 0x0c, -1, -1, -1, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17}, PortDir[13] = {-1, 0xac, -1, -1, -1, 0xb0, 0xb1, -1, 0xb3, 0xb4, 0xb5, 0xb6, 0xb7};
constexpr i8 Slot[32] = {0, -1, 0, -1, 1, 1, 1, -1, 3, 3, 3, 3, 2, 2, 2, 2, 5, 5, 5, 5, 4, 4, 4, 4, 6, 6, 6, -1, 7, -1, -1, -1};
constexpr u8 WdtShift[8] = {1, 5, 6, 7, 8, 9, 11, 12}, PwmShift[4] = {0, 2, 3, 4};
constexpr u8 Src[10] = {2, 5, 5, 6, 5, 6, 5, 6, 3, 4}, Rmw[10] = {2, 7, 7, 8, 7, 8, 7, 8, 3, 4};
constexpr u8 Adjust[3][2][10] = {{{0, 1, 0, 1, 1, 1, 0, 1, 0, 0}, {0, 0, 1, 0, 0, 0, 1, 0, 0, 0}}, {{0, 1, 1, 1, 1, 1, 1, 1, 0, 0}, {0, 1, 1, 1, 1, 1, 1, 1, 0, 0}}, {{0, 2, 0, 2, 2, 2, 0, 2, 0, 0}, {0, 0, 2, 0, 0, 0, 2, 0, 0, 0}}};
int portOf(u32 o) { for (int n = 1; n < 13; ++n) if (int(o) == PortData[n]) return n; return 0; }
int dirOf(u32 o) { for (int n = 1; n < 13; ++n) if (int(o) == PortDir[n]) return n; return 0; }
int generalStates(u8 op, int mode, bool word) {   // the hardware manual's table A-7
  const int src = Src[mode], rmw = Rmw[mode]; const bool reg = mode == Reg;
  switch (op) { case 0x04: return src + 1; case 0x05: case 0x06: return src + 2; case 0x07: return src + 3; case 0x08: case 0x09: case 0x0c: case 0x0d: case 0x14: case 0x15: return rmw; case 0x10: case 0x11: case 0x12: return 3; case 0x13: case 0x16: return src; case 0x17: return reg ? 4 : rmw; default: break; }
  if (op >= 0x18 && op <= 0x1f) return rmw;
  switch (op & 0xf8) {
    case 0x28: case 0x38: case 0x78: return reg ? 3 : src;
    case 0x48: case 0x58: case 0x68: return mode == Imm8 ? 5 : mode == Imm16 ? 9 : reg ? 4 : rmw;
    case 0x88: return src + 1 + word; case 0x90: return reg ? 4 : src; case 0x98: return reg ? 4 : rmw;
    case 0xa8: return word ? (reg ? 23 : src + 20 + (mode == Imm16)) : reg ? 16 : src + 14 + (mode == Imm8);
    case 0xb8: return src + (word ? 24 : 18); default: break; }
  switch (op & 0xf0) { case 0xc0: case 0xd0: case 0xe0: return reg ? 4 : rmw; case 0xf0: return reg ? 3 : src; default: return src; }
}
struct States { u8 of[256][10][2]; States() { for (int op = 0; op < 256; ++op) for (int m = 0; m < 10; ++m) for (int w = 0; w < 2; ++w) of[op][m][w] = u8(generalStates(u8(op), m, w)); } };
const States Table;
inline void nz8(u16 &sr, u8 r) { sr = u16((sr & ~(N | Z)) | (r & 0x80 ? N : 0) | (r ? 0 : Z)); }
inline void nz16(u16 &sr, u16 r) { sr = u16((sr & ~(N | Z)) | (r & 0x8000 ? N : 0) | (r ? 0 : Z)); }
template <class T> inline T add(u16 &sr, T d, T s, u32 c = 0, bool keep = false) {
  constexpr u32 top = sizeof(T) == 1 ? 0x80 : 0x8000; const u32 t = u32(d) + s + c; const T r = T(t); const u16 z = sr & Z;
  sr = u16((sr & ~(N | Z | V | C)) | (r & top ? N : 0) | (!r && (!keep || z) ? Z : 0) | ((~(d ^ s) & (d ^ r)) & top ? V : 0) | (t & (top << 1) ? C : 0)); return r;
}
template <class T> inline T sub(u16 &sr, T d, T s, u32 c = 0, bool keep = false) {
  constexpr u32 top = sizeof(T) == 1 ? 0x80 : 0x8000; const u32 t = u32(d) - s - c; const T r = T(t); const u16 z = sr & Z;
  sr = u16((sr & ~(N | Z | V | C)) | (r & top ? N : 0) | (!r && (!keep || z) ? Z : 0) | (((d ^ s) & (d ^ r)) & top ? V : 0) | (t & (top << 1) ? C : 0)); return r;
}
inline bool holds(u16 sr, int cc) {
  const bool c = sr & C, z = sr & Z, v = sr & V, n = sr & N; bool r; switch (cc >> 1) { case 0: r = true; break; case 1: r = !(c || z); break; case 2: r = !c; break; case 3: r = !z; break; case 4: r = !v; break; case 5: r = !n; break; case 6: r = n == v; break; default: r = !z && n == v; } return r != bool(cc & 1);
}
}

// ---- memory
inline u8 Cpu::read8(u32 a) {
  a &= 0xfffff; if (const u8 *p = rd[a >> 12]) return p[a]; const u32 o = (a & 0x0ffff) - 0xf680;
  if (o < 0x900 && (a < 0x10000 || a >= 0xf0000)) { if (o < 0x800) return ram[o]; states += 1; return ioRead(o - 0x800); } return u8(bus->busRead(a, false));
}
inline u16 Cpu::read16(u32 a) {
  a &= 0xfffff; if (a & 1) { const u8 h = read8(a); return u16(h << 8 | read8(a + 1)); } if (const u8 *p = rd[a >> 12]) return u16(p[a] << 8 | p[a + 1]); const u32 o = (a & 0x0ffff) - 0xf680;
  if (o < 0x900 && (a < 0x10000 || a >= 0xf0000)) { if (o < 0x800) return u16(ram[o] << 8 | ram[o + 1]); states += 4; const u8 h = ioRead(o - 0x800); return u16(h << 8 | ioRead(o - 0x7ff)); } return bus->busRead(a, true);
}
inline void Cpu::write8(u32 a, u8 d) {
  a &= 0xfffff; if (u8 *p = wr[a >> 12]) { p[a] = d; return; } const u32 o = (a & 0x0ffff) - 0xf680;
  if (o < 0x900 && (a < 0x10000 || a >= 0xf0000)) { if (o < 0x800) ram[o] = d; else { states += 1; ioWrite(o - 0x800, d); } return; } bus->busWrite(a, d, false);
}
inline void Cpu::write16(u32 a, u16 d) {
  a &= 0xfffff; if (a & 1) { write8(a, u8(d >> 8)); write8(a + 1, u8(d)); return; } if (u8 *p = wr[a >> 12]) { p[a] = u8(d >> 8); p[a + 1] = u8(d); return; } const u32 o = (a & 0x0ffff) - 0xf680;
  if (o < 0x900 && (a < 0x10000 || a >= 0xf0000)) { if (o < 0x800) { ram[o] = u8(d >> 8); ram[o + 1] = u8(d); return; } states += 4; o - 0x800 == WdtCsr ? watchdog16(d) : (ioWrite(o - 0x800, u8(d >> 8)), ioWrite(o - 0x7ff, u8(d))); return; } bus->busWrite(a, d, true);
}

// ---- what is on the chip
void Cpu::icf(int n, bool on) { u8 &b = io[size_t(n & 8 ? IcfH : IcfL)]; const u8 m = u8(1 << (n & 7)); b = on ? b | m : b & ~m; }
void Cpu::ispFlag(int n, bool on) { icf(n & 15, on); }
void Cpu::isfUpdate(u16 before) { const u16 rising = u16((io[IsfH] << 8 | io[IsfH + 1]) & ispEnabled() & ~before); for (int n = 0; n < 16; ++n) if (rising >> n & 1) raise(40 + n); }
void Cpu::ispRaise(int n) { const u16 before = u16((io[IsfH] << 8 | io[IsfH + 1]) & ispEnabled()); io[size_t(n & 8 ? IsfH : IsfH + 1)] |= u8(1 << (n & 7)); isfUpdate(before); }
u32 Cpu::pwmTicks() const { u32 t = 0x10000; for (int n = 0; n < 3; ++n) t = std::min(t, u32(u16((io[size_t(PwmCompare + 2 * n)] << 8 | io[size_t(PwmCompare + 2 * n + 1)]) - pwmCount)) + 1); return t; }
void Cpu::tick(u32 n) {
  if (!n) return;
  // the PWM timer
  { const u8 c = io[PwmControl]; const u32 p = pwmPre; pwmPre = (p + n) & 15; if (c & 0x80) { const u32 sh = PwmShift[c >> 4 & 3]; u32 left = ((p + n) >> sh) - (p >> sh); while (left) { const u32 t = pwmTicks(); if (left < t) { pwmCount = u16(pwmCount + left); break; } const u16 at = u16(pwmCount + t - 1); pwmCount = u16(at + 1); left -= t;
    for (int k = 0; k < 3; ++k) if (u16(io[size_t(PwmCompare + 2 * k)] << 8 | io[size_t(PwmCompare + 2 * k + 1)]) == at) { io[PwmOut] = c & 8 ? io[size_t(PwmNext + k)] & 0x3f : u8((io[PwmOut] & ~(1 << k)) | (io[size_t(PwmNext + k)] & (1 << k))); if (!(io[PwmStatus] >> k & 1)) { io[PwmStatus] |= u8(1 << k); if (io[PwmStatus] & (8 << k)) raise(36 + k); } if (k == 0 && io[PwmStatus] & 0x40) icf(14, true); if (k == 2 && io[PwmStatus] & 0x80) icf(15, true); }
    if (c & 0x40 && u16(io[PwmCompare] << 8 | io[PwmCompare + 1]) == at) pwmCount = 0; } } }
  // the watchdog
  if (!(io[WdtCsr] & 0x20)) io[WdtCount] = 0; else { const u32 sh = WdtShift[io[WdtCsr] & 7]; wdtPre += n; u32 left = wdtPre >> sh; wdtPre &= (1u << sh) - 1; while (left--) if (++io[WdtCount] == 0) { if (io[WdtCsr] & 0x40) { reset(); return; } if (!(io[WdtCsr] & 0x80)) { io[WdtCsr] |= 0x80; raise(34); } } }
  // the converter: the batteries are full
  if (adcBusy > n) adcBusy -= n; else if (adcBusy) {
    const u8 c = io[AdcControl]; const u16 v = adcChannel == 0 ? 0x266 : 0; io[size_t((adcChannel & 3) << 1)] = u8(v >> 2); io[size_t((adcChannel & 3) << 1) + 1] = u8(v << 6); adcBusy = 0;
    if (!(c & 0x10)) { io[AdcControl] = u8((c | 0x80) & ~0x20); if (c & 0x40) raise(60); }
    else { if (adcChannel == (c & 7)) { io[AdcControl] |= 0x80; if (c & 0x40) raise(60); adcChannel = c & 4; } else adcChannel = (adcChannel + 1) & 7; adcBusy = c & 8 ? 128 : 256; }
  }
  // MIDI
  const u8 sc = io[SciControl];
  if (sci.busy) { if (sci.timer <= n) { sci.timer = 0; sci.busy = false; if (!(io[SciStatus] & 0x80)) sendNext(); else { io[SciStatus] |= 4; if (sc & 4) raise(59); } } else sci.timer -= n; }
  if (sci.pending && sc & 0x10) { sci.pending = false; if (io[SciStatus] & 0x40) { io[SciStatus] |= 0x20; if (sc & 0x40) raise(56); } else { io[SciIn] = sci.rx; io[SciStatus] |= 0x40; if (sc & 0x40) raise(57); } }
}
u32 Cpu::horizon() {
  u32 h = 0x40000000; const u8 c = io[PwmControl]; if (c & 0x80) { const u32 sh = PwmShift[c >> 4 & 3]; h = std::min(h, (pwmTicks() << sh) - (pwmPre & ((1u << sh) - 1))); }
  if (io[WdtCsr] & 0x20) h = std::min(h, ((256u - io[WdtCount]) << WdtShift[io[WdtCsr] & 7]) - wdtPre); if (adcBusy) h = std::min(h, adcBusy); if (sci.pending && io[SciControl] & 0x10) return 1; if (sci.busy) h = std::min(h, std::max<u32>(1, sci.timer)); return std::max<u32>(h, 1);
}
void Cpu::settle() { if (held) { const u32 n = u32(held); held = 0; due -= i32(n); tick(n); } }
void Cpu::sendNext() {
  if (sci.busy || !(io[SciControl] & 0x20) || io[SciStatus] & 0x80 || !sci.fresh) return; const u8 m = io[SciMode]; const u32 d = 32u * (io[SciRate] + 1u) << (2 * (m & 3)); sci.shift = io[SciOut]; sci.fresh = false; sci.busy = true;
  sci.timer = m & 0x80 ? d : d * u32(10 - (m >> 6 & 1) + (m >> 5 & 1) + (m >> 3 & 1)); io[SciStatus] |= 0x80; if (io[SciControl] & 0x80) raise(58);
}
void Cpu::ports(int n) { const u8 dir = PortDir[n] < 0 ? 0 : io[size_t(PortDir[n])], d = u8(io[size_t(PortData[n])] | u8(~dir)); const u16 o = u16(dir << 8 | d); if (portOut[n] != o) { portOut[n] = o; if (n == 6) bus->port6(d); } }
void Cpu::adcStart() { const u8 c = io[AdcControl]; adcChannel = c & 0x10 ? c & 4 : c & 7; adcBusy = c & 8 ? 134 : 266; }
u8 Cpu::ioRead(u32 o) {
  settle(); if (o >= 0x100) return 0xff; if (dirOf(o)) return 0xff;
  if (const int n = portOf(o)) { const u8 dir = PortDir[n] < 0 ? 0 : io[size_t(PortDir[n])]; u8 r = io[o] & dir; if (dir != 0xff) r |= (n == 9 || n == 11 ? 0x7f : 0xff) & u8(~dir); return r; }   // (9 and 11: no wave card, no expansion)
  switch (o) { case SciStatus: return sci.seen = io[o]; case WdtCsr: return io[o] | 0x18; case Sys1: return 0x87 | io[o]; case PwmOut: case PwmNext: case PwmNext + 1: case PwmNext + 2: return io[o] | 0xc0; case PwmHigh: pwmTemp = u8(pwmCount); return u8(pwmCount >> 8); case PwmLow: return pwmTemp; case IcfH: case IcfL: { const u8 v = io[o]; io[o] = v & u8(~io[o + 6]); return v; } case 0x3e: return 0xff; default: return io[o]; }
}
void Cpu::ioWrite(u32 o, u8 d) {
  settle(); due = 0; if (o >= 0x100) return; if (const int n = dirOf(o)) { io[o] = d; ports(n); return; } if (const int n = portOf(o)) { io[o] = d; ports(n); return; }
  switch (o) {
    case SciStatus: { const u8 old = io[o], seen = sci.seen; u8 v = old; if (io[SciControl] & 0x20 && seen & 0x80 && !(d & 0x80)) v &= u8(~0x84); for (u8 b : {u8(0x40), u8(0x20), u8(0x10), u8(8)}) if (seen & b && !(d & b)) v &= u8(~b); v = (v & 0xfe) | (d & 1); io[o] = v; sci.seen &= v; if (!(v & 0x38)) clear(56); if (!(v & 0x40)) clear(57); if (!(v & 0x80)) clear(58); if (!(v & 4)) clear(59); if (!(v & 0x80)) sendNext(); return; }
    case SciControl: { const u8 old = io[o], s = io[SciStatus]; io[o] = d; if (d & 0x80 && !(old & 0x80) && s & 0x80) raise(58); if (d & 4 && !(old & 4) && s & 4) raise(59); if (d & 0x40 && !(old & 0x40)) { if (s & 0x40) raise(57); if (s & 0x38) raise(56); } if (!(d & 0x40)) { clear(56); clear(57); } if (!(d & 0x80)) clear(58); if (!(d & 4)) clear(59); return; }
    case SciOut: io[o] = d; sci.fresh = true; if (!(io[SciStatus] & 0x80)) sendNext(); return; case SciIn: return;
    case AdcControl: { const u8 old = io[o], v = u8((d & 0x7f) | (old & d & 0x80)); io[o] = v; if (v & 0x20 && !(old & 0x20)) adcStart(); else if (!(v & 0x20)) adcBusy = 0; return; }
    case WdtCsr: case WdtCount: return; case Priority: case Priority + 1: case Priority + 2: case Priority + 3: io[o] = d & 0x77; return;
    case Sys1: io[o] = d & 0x38; if (!(io[o] & 0x20)) { req &= 0xfe; clear(32); } if (io[o] & 0x20 && lines & 1) { req |= 1; raise(32); } else if (!(lines & 1)) { req &= 0xfe; clear(32); } return;
    case PwmStatus: io[o] = u8((d & ~7u) | (io[o] & d & 7u)); return; case PwmOut: case PwmNext: case PwmNext + 1: case PwmNext + 2: io[o] = d & 0x3f; return; case PwmCompare: case PwmCompare + 2: case PwmCompare + 4: case PwmHigh: pwmTemp = d; return; case PwmCompare + 1: case PwmCompare + 3: case PwmCompare + 5: io[o - 1] = pwmTemp; io[o] = d; return; case PwmLow: pwmCount = u16(pwmTemp << 8 | d); return;
    case IsfH: case IsfH + 1: case IefH: case IefH + 1: { const u16 before = u16((io[IsfH] << 8 | io[IsfH + 1]) & ispEnabled()); io[o] = d; isfUpdate(before); return; }
    case IcfH: case IcfL: case 0x3a: case 0x3b: case 0x3c: case 0x3d: io[o] = d; return; case Every: io[o] = d & 7; return; case 0x32: case 0x33: case 0x34: case 0x35: case 0x3e: return;
    case IspControl: { const bool was = io[o] & 0x20, now = d & 0x20; io[o] = d & 0x3f; if (was != now) bus->ispHeld(now); return; }
    case SysRam: io[o] = d | 0x3f; return; case SysMode: case SysResetH: case SysResetL: return; default: break;
  }
  io[o] = d; if (o >= Data && o < Data + 64) bus->ispWrite(int(o - Data), d);
}
void Cpu::watchdog16(u16 d) { settle(); due = 0; if (d >> 8 == 0xa5) { const u8 old = io[WdtCsr]; io[WdtCsr] = u8((old & d & 0x80) | (d & 0x7f)); if (!(old & 0x20) && io[WdtCsr] & 0x20) wdtPre = 0; } else if (d >> 8 == 0x5a && io[WdtCsr] & 0x20) { io[WdtCount] = u8(d); wdtPre = 0; } }
void Cpu::irq0(bool on) { on ? lines |= 1 : lines &= 0xfe; if (on && io[Sys1] & 0x20) { req |= 1; raise(32); } else { req &= 0xfe; clear(32); } }
void Cpu::receive(u8 b) { if (!(io[SciControl] & 0x10)) return; sci.rx = b; sci.pending = true; due = 0; }

// ---- interrupts
int Cpu::priority(int v) const { if (v < 32 || v >= 64) return 0; const int s = Slot[v - 32]; return s < 0 ? 0 : io[size_t(Priority + (s >> 1))] >> (s & 1 ? 0 : 4) & 7; }
int Cpu::select(int &level) const { const int mask = sr >> 8 & 7; int best = -1; level = -1; for (int i = 1; i < 3; ++i) for (u32 p = pend[i]; p; p &= p - 1) { const int v = i * 32 + __builtin_ctz(p), l = priority(v); if (l > mask && l > level) { best = v; level = l; } } return best; }
void Cpu::exception(int v, u16 ret, int level) { const u32 t = u32(tp) << 16; r[7] = u16(r[7] - 2); write16(t | r[7], ret); r[7] = u16(r[7] - 2); write16(t | r[7], cp); r[7] = u16(r[7] - 2); write16(t | r[7], sr); sr &= 0x7fff; if (level >= 0) sr = u16((sr & ~0x700) | std::min(level, 7) << 8); const u32 a = u32(v) * 4; cp = u8(read16(a)); pc = read16(a + 2); }
void Cpu::take(int v, int level) { if (v != 32 || !(req & 1)) clear(v); sleeping = false; exception(v, pc, level); noIrq = true; }
void Cpu::reset() {
  sr = 0x0700; cp = dp = ep = tp = br = 0; sleeping = noIrq = false; req = 0; pend[0] = pend[1] = pend[2] = 0; io = {}; io[size_t(PortDir[10])] = 1; std::fill_n(&io[PwmCompare], 6, u8(0xff)); io[IspControl] = 0x20; io[SysRam] = 0xff; io[SysMode] = 0xc3; io[SysStandby] = 0x7f; io[SysResetL] = 0x3f; io[SciStatus] = 0x84; io[SciRate] = io[SciOut] = 0xff;
  wdtPre = adcBusy = 0; adcChannel = 0; sci = {}; pwmCount = 0; pwmTemp = pwmPre = 0; held = due = 0; for (int n = 1; n < 13; ++n) if (PortData[n] >= 0) { portOut[n] = 0xffff; ports(n); } bus->ispHeld(true); cp = u8(read16(0)); pc = read16(2); states = 0;
}

// ---- the instructions
struct Ea { int mode, reg, step; bool word, twoByte, done; u8 x0, x1; u32 at; };
int Cpu::general(u8 ea, u16 start) {
  Ea e{0, ea & 7, ea >> 3 & 1 ? 2 : 1, bool(ea >> 3 & 1), false, false, 0, 0, 0}; const u32 code = u32(cp) << 16;
  const auto next = [&] { const u8 b = read8(code | pc); ++pc; return b; }; const auto page = [&](int n) { return u32(n < 4 ? dp : n < 6 ? ep : tp) << 16; };
  switch (ea) {
    case 0x04: e.mode = Imm8; e.x0 = next(); break; case 0x0c: e.mode = Imm16; e.x0 = next(); e.x1 = next(); break; case 0x05: case 0x0d: e.mode = Abs8; e.x0 = next(); e.at = u32(br) << 8 | e.x0; break; case 0x15: case 0x1d: e.mode = Abs16; e.x0 = next(); e.x1 = next(); e.at = u32(dp) << 16 | u32(e.x0) << 8 | e.x1; break;
    default: switch (ea >> 4) {
      case 0xa: e.mode = Reg; break; case 0xb: e.mode = PreDec; if (ea == 0xb7) { e.step = 2; e.twoByte = true; } e.at = page(e.reg) | u16(r[e.reg] - e.step); break; case 0xc: e.mode = PostInc; if (ea == 0xc7) { e.step = 2; e.twoByte = true; } e.at = page(e.reg) | r[e.reg]; break;
      case 0xd: e.mode = Ind; e.at = page(e.reg) | r[e.reg]; break; case 0xe: e.mode = D8; e.x0 = next(); e.at = page(e.reg) | u16(r[e.reg] + i8(e.x0)); break; case 0xf: e.mode = D16; e.x0 = next(); e.x1 = next(); e.at = page(e.reg) | u16(r[e.reg] + (e.x0 << 8 | e.x1)); break; default: return -1; } }
  const auto commit = [&] { if (!e.done) { e.done = true; if (e.mode == PreDec) r[e.reg] = u16(r[e.reg] - e.step); else if (e.mode == PostInc) r[e.reg] = u16(r[e.reg] + e.step); } };
  const auto get8 = [&]() -> u8 { switch (e.mode) { case Imm8: return e.x0; case Imm16: return e.x1; case Reg: return u8(r[e.reg]); default: { const u8 v = e.twoByte ? u8(read16(e.at)) : read8(e.at); commit(); return v; } } };
  const auto get16 = [&]() -> u16 { switch (e.mode) { case Imm16: return u16(e.x0 << 8 | e.x1); case Imm8: return u16(i16(i8(e.x0))); case Reg: return r[e.reg]; default: { const u16 v = read16(e.at); commit(); return v; } } };
  const auto put8 = [&](u8 v) { if (e.mode == Reg) { r[e.reg] = u16((r[e.reg] & 0xff00) | v); return; } e.twoByte ? write16(e.at, v) : write8(e.at, v); commit(); };
  const auto put16 = [&](u16 v) { if (e.mode == Reg) { r[e.reg] = v; return; } write16(e.at, v); commit(); };
  const auto low = [&](int d, u8 v) { r[d] = u16((r[d] & 0xff00) | v); };
  const auto crGet = [&](int c) -> u16 { switch (c) { case 0: return sr & SrMask; case 1: return sr & 15; case 3: return br; case 4: return ep; case 5: return dp; case 7: return tp; default: return 0; } };
  const auto crPut = [&](int c, u16 v) { switch (c) { case 0: sr = v & SrMask; break; case 1: sr = u16((sr & 0xfff0) | (v & 15)); break; case 3: br = u8(v); break; case 4: ep = u8(v); break; case 5: dp = u8(v); break; case 7: tp = u8(v); break; default: break; } };
  const auto bits = [&](int op, int bit, int from) { u32 d = e.word ? get16() : get8(); if (from >= 0) bit = r[from]; const u32 m = 1u << (bit & 15); sr = u16(d & m ? sr & ~Z : sr | Z); switch (op) { case 0: d |= m; break; case 1: d &= ~m; break; case 2: d ^= m; break; default: return; } e.word ? put16(u16(d)) : put8(u8(d)); };
  const u8 op = next(); int cyc = Table.of[op][e.mode][e.word]; const int extra = Adjust[op == 6 ? 1 : op == 7 ? 2 : 0][start & 1][e.mode];
  // (table A-8: all others the first row, MOV:G #xx:8 the second, #xx:16 the third)
  const int d = op & 7;
  switch (op) {
    case 0x00: {
      const u8 o2 = next(); if ((o2 & 0xf8) == 0x80) { low(o2 & 7, get8()); return Src[e.mode] + 8 + extra; } if ((o2 & 0xf8) == 0x90) { put8(u8(r[o2 & 7])); return Src[e.mode] + 8 + extra; }
      if ((o2 & 0xe0) == 0xa0) { const int n = o2 & 7; const u8 s = get8(), dd = u8(r[n]); const u32 c = sr & C; const bool z = sr & Z; u32 res;
        if ((o2 & 0xf0) == 0xa0) { res = (dd & 15u) + (s & 15u) + c; if (res >= 10) res += 6; res += (dd & 0xf0u) + (s & 0xf0u); if (res >= 0xa0) res += 0x60; } else { int t = (dd & 15) - (s & 15) - int(c); if (t < 0) t -= 6; t += (dd & 0xf0) - (s & 0xf0); if (t < 0) t -= 0x60; res = u32(t) & 0x1ff; }
        sr = u16((sr & ~(C | Z)) | (res & 0x100 ? C : 0) | (!(res & 0xff) && z ? Z : 0)); low(n, u8(res)); return 4 + extra; } return -1; }
    case 0x04: case 0x06: { const u8 i = next(); if (e.word) { const u16 s = u16(i16(i8(i))); if (op == 4) sub<u16>(sr, get16(), s); else { put16(s); nz16(sr, s); sr &= ~V; } } else if (op == 4) sub<u8>(sr, get8(), i); else { put8(i); nz8(sr, i); sr &= ~V; } return cyc + extra; }
    case 0x05: case 0x07: { const u8 h = next(); const u16 i = u16(h << 8 | next()); if (e.word) { if (op == 5) sub<u16>(sr, get16(), i); else { put16(i); nz16(sr, i); sr &= ~V; } } else if (op == 5) sub<u8>(sr, get8(), u8(i)); else { put8(u8(i)); nz8(sr, u8(i)); sr &= ~V; } return cyc + extra; }
    case 0x08: case 0x09: case 0x0c: case 0x0d: { const int a = op == 8 ? 1 : op == 9 ? 2 : op == 12 ? -1 : -2; if (e.word) put16(add<u16>(sr, get16(), u16(a))); else put8(add<u8>(sr, get8(), u8(a))); return cyc + extra; }
    case 0x10: if (e.mode != Reg) return -1; { const u16 v = u16(r[e.reg] >> 8 | r[e.reg] << 8); r[e.reg] = v; nz16(sr, v); sr &= ~V; } return cyc + extra;
    case 0x11: if (e.mode != Reg) return -1; { const u16 v = u16(i16(i8(r[e.reg]))); r[e.reg] = v; nz16(sr, v); sr &= u16(~(V | C)); } return cyc + extra;
    case 0x12: if (e.mode != Reg) return -1; { const u16 v = r[e.reg] & 0xff; r[e.reg] = v; nz16(sr, v); sr &= u16(~(N | V | C)); } return cyc + extra;
    case 0x13: e.word ? put16(0) : put8(0); sr = u16((sr & ~(N | V | C)) | Z); return cyc + extra;
    case 0x14: if (e.word) put16(sub<u16>(sr, 0, get16())); else put8(sub<u8>(sr, 0, get8())); return cyc + extra;
    case 0x15: if (e.word) { const u16 v = u16(~get16()); put16(v); nz16(sr, v); } else { const u8 v = u8(~get8()); put8(v); nz8(sr, v); } sr &= ~V; return cyc + extra;
    case 0x16: if (e.word) nz16(sr, get16()); else nz8(sr, get8()); sr &= u16(~(V | C)); return cyc + extra;
    case 0x17: { const u8 v = get8(); nz8(sr, v); sr &= u16(~(V | C)); put8(v | 0x80); return cyc + extra; }
    case 0x18: case 0x19: case 0x1a: case 0x1b: case 0x1c: case 0x1d: case 0x1e: case 0x1f: {
      const u32 in = sr & C, top = e.word ? 15 : 7; const u32 x = e.word ? get16() : get8(); u32 y, c; bool v = false;
      switch (op) { case 0x18: y = x << 1; c = x >> top & 1; v = ((x ^ y) >> top) & 1; break; case 0x19: y = e.word ? u32(i16(x) >> 1) : u32(i8(x) >> 1); c = x & 1; break; case 0x1a: y = x << 1; c = x >> top & 1; break; case 0x1b: y = x >> 1; c = x & 1; break; case 0x1c: c = x >> top & 1; y = x << 1 | c; break; case 0x1d: c = x & 1; y = x >> 1 | c << top; break; case 0x1e: c = x >> top & 1; y = x << 1 | in; break; default: c = x & 1; y = x >> 1 | in << top; }
      if (e.word) { put16(u16(y)); nz16(sr, u16(y)); } else { put8(u8(y)); nz8(sr, u8(y)); } if (op == 0x1b) sr &= ~N; sr = u16((sr & ~(V | C)) | (v ? V : 0) | (c ? C : 0)); return cyc + extra; }
    default: break;
  }
  switch (op & 0xf8) {
    case 0x20: if (e.word) { const u16 s = get16(); r[d] = add<u16>(sr, r[d], s); } else { const u8 s = get8(); low(d, add<u8>(sr, u8(r[d]), s)); } return cyc + extra;
    case 0x28: { const u16 s = e.word ? get16() : u16(i16(i8(get8()))); r[d] = u16(r[d] + s); return cyc + extra; }
    case 0x30: if (e.word) { const u16 s = get16(); r[d] = sub<u16>(sr, r[d], s); } else { const u8 s = get8(); low(d, sub<u8>(sr, u8(r[d]), s)); } return cyc + extra;
    case 0x38: { const u16 s = e.word ? get16() : u16(i16(i8(get8()))); r[d] = u16(r[d] - s); return cyc + extra; }
    case 0x40: case 0x50: case 0x60: { const int k = op & 0xf8; if (e.word) { const u16 s = get16(), v = k == 0x40 ? r[d] | s : k == 0x50 ? r[d] & s : r[d] ^ s; r[d] = v; nz16(sr, v); } else { const u8 s = get8(), a = u8(r[d]), v = k == 0x40 ? a | s : k == 0x50 ? a & s : a ^ s; low(d, v); nz8(sr, v); } sr &= ~V; return cyc + extra; }
    case 0x70: if (e.word) { const u16 a = r[d]; sub<u16>(sr, a, get16()); } else { const u8 a = u8(r[d]); sub<u8>(sr, a, get8()); } return cyc + extra;
    case 0x48: case 0x58: case 0x68: { const int k = op & 0xf8;
      if (e.mode == Imm8 || e.mode == Imm16) { const u16 i = e.mode == Imm16 ? u16(e.x0 << 8 | e.x1) : e.x0; noIrq = true; if (d == 2 || d == 6 || (e.word && d)) return cyc + extra; const u16 cur = crGet(d); crPut(d, k == 0x48 ? cur | i : k == 0x58 ? cur & i : cur ^ i); if (d > 1) { nz8(sr, u8(crGet(d))); sr &= ~V; } return cyc + extra; }
      bits(k == 0x48 ? 0 : k == 0x58 ? 1 : 2, r[d], -1); return cyc + extra; }
    case 0x78: bits(3, 0, d); return cyc + extra;
    case 0x80: if (e.word) { const u16 v = get16(); r[d] = v; nz16(sr, v); } else { const u8 v = get8(); low(d, v); nz8(sr, v); } sr &= ~V; return cyc + extra;
    case 0x88: noIrq = true;
      if (e.word) { if (d != 0 && d != 3 && d != 4 && d != 5) return cyc + extra; const u16 v = get16(); if (d == 0) sr = v & SrMask; else if (d == 4) { ep = u8(v >> 8); dp = u8(v); } else crPut(d, v & 0xff); }
      else if (d == 4 && e.twoByte) { const u16 v = read16(e.at); commit(); ep = u8(v >> 8); dp = u8(v); } else { const u8 v = get8(); if (d != 0 && d != 2 && d != 6) crPut(d, v); } return cyc + extra;
    case 0x90: if (e.mode == Reg) { std::swap(r[e.reg], r[d]); return cyc + extra; } { u16 v = r[d]; if (e.word && e.mode == PreDec && e.reg == d) v = u16(v - e.step); if (e.word) { put16(v); nz16(sr, v); } else { put8(u8(v)); nz8(sr, u8(v)); } } sr &= ~V; return cyc + extra;
    case 0x98: if (e.word) { if (d == 0) put16(sr & SrMask); else if (d == 4) put16(u16(ep << 8 | dp)); else if (d == 3 || d == 5) { const u8 v = u8(crGet(d)); put16(u16(v << 8 | v)); } } else if (d == 4 && e.twoByte) { write16(e.at, u16(ep << 8 | dp)); commit(); } else put8(u8(crGet(d))); return cyc + extra;
    case 0xa0: if (e.word) { const u16 s = get16(); r[d] = add<u16>(sr, r[d], s, sr & C, true); } else { const u8 s = get8(); low(d, add<u8>(sr, u8(r[d]), s, sr & C, true)); } return cyc + extra;
    case 0xb0: if (e.word) { const u16 s = get16(); r[d] = sub<u16>(sr, r[d], s, sr & C, true); } else { const u8 s = get8(); low(d, sub<u8>(sr, u8(r[d]), s, sr & C, true)); } return cyc + extra;
    case 0xa8: if (e.word) { const u16 s = get16(); const u32 v = u32(r[d]) * s; r[d] = u16(v >> 16); r[(d + 1) & 7] = u16(v); sr = u16((sr & ~(N | Z | V | C)) | (v >> 31 ? N : 0) | (v ? 0 : Z)); } else { const u8 s = get8(); const u16 v = u16((r[d] & 0xff) * s); r[d] = v; nz16(sr, v); sr &= u16(~(V | C)); } return cyc + extra;
    case 0xb8: {
      const u32 num = e.word ? u32(r[d]) << 16 | r[(d + 1) & 7] : r[d], s = e.word ? get16() : get8();
      if (!s) { sr = u16((sr & ~(N | V | C)) | Z); exception(3, start, -1); return (e.mode >= Imm8 ? e.word ? 27 : 21 : Src[e.mode] + 23) + extra; }
      if (num >> (e.word ? 16 : 8) >= s) { sr = u16((sr & ~(N | Z | C)) | V); return Src[e.mode] + 6 + extra; }
      const u32 q = num / s, m = num % s; if (e.word) { r[d] = u16(m); r[(d + 1) & 7] = u16(q); nz16(sr, u16(q)); } else { r[d] = u16(m << 8 | q); nz8(sr, u8(q)); } sr &= u16(~(C | V)); return cyc + extra; }
    default: break;
  }
  if (op >= 0xc0) { bits((op >> 4) - 12, op & 15, -1); return cyc + extra; } return -1;
}
int Cpu::exec() {
  const u16 start = pc; const u32 code = u32(cp) << 16, t = u32(tp) << 16; const u8 b = read8(code | pc); ++pc;
  const auto next = [&] { const u8 x = read8(code | pc); ++pc; return x; }; const auto next16 = [&] { const u8 h = next(); return u16(h << 8 | next()); };
  const auto push = [&](u16 v) { r[7] = u16(r[7] - 2); write16(t | r[7], v); }; const auto pop = [&] { const u16 v = read16(t | r[7]); r[7] = u16(r[7] + 2); return v; }; const auto low = [&](int d, u8 v) { r[d] = u16((r[d] & 0xff00) | v); };
  const auto went = [&](int cyc) { return cyc + (pc & 1); };
  if (b >= 0xa0) { const int c = general(b, start); if (c >= 0) return c; }
  else if (b >= 0x60) {   // MOV by a page register, or by the frame
    const int n = b & 7; const bool word = b & 8; const u8 disp = next(); const bool frame = b >= 0x80; const u32 a = frame ? t | u16(r[6] + i8(disp)) : u32(br) << 8 | disp;
    if (!(b & 0x10) == !frame ? (b < 0x70 || (b >= 0x80 && b < 0x90)) : (b < 0x70 || (b >= 0x80 && b < 0x90))) { if (word) { const u16 v = read16(a); r[n] = v; nz16(sr, v); } else { const u8 v = read8(a); low(n, v); nz8(sr, v); } }
    else if (word) { const u16 v = r[n]; write16(a, v); nz16(sr, v); } else { const u8 v = u8(r[n]); write8(a, v); nz8(sr, v); }
    sr &= ~V; return 5 + Adjust[0][start & 1][frame ? D8 : Abs8];
  }
  else if (b >= 0x40) { const int n = b & 7; switch (b & 0xf8) { case 0x40: sub<u8>(sr, u8(r[n]), next()); return 2; case 0x48: sub<u16>(sr, r[n], next16()); return 3; case 0x50: { const u8 v = next(); low(n, v); nz8(sr, v); sr &= ~V; return 2; } default: { const u16 v = next16(); r[n] = v; nz16(sr, v); sr &= ~V; return 3; } } }
  else if (b >= 0x30) { const i16 disp = i16(next16()); if (!holds(sr, b & 15)) return 3; pc = u16(pc + disp); return went(7); }
  else if (b >= 0x20) { const i8 disp = i8(next()); if (!holds(sr, b & 15)) return 3; pc = u16(pc + disp); return went(7); }
  else switch (b) {
    case 0x00: return 2;
    case 0x01: case 0x06: case 0x07: { const u8 b1 = next(); if ((b1 & 0xf8) != 0xb8) break; const int n = b1 & 7; const i8 disp = i8(next()); if ((b == 6 && !(sr & Z)) || (b == 7 && sr & Z)) return 3; if (--r[n] == 0xffff) return 4; pc = u16(pc + disp); return went(8); }
    case 0x02: { const u8 list = next(); u16 sp = r[7]; int k = 0; for (int n = 0; n < 8; ++n) if (list >> n & 1) { ++k; const u16 v = read16(t | sp); if (n != 7) r[n] = v; sp = u16(sp + 2); } r[7] = sp; return 6 + 4 * k; }
    case 0x12: { const u8 list = next(); u16 sp = r[7]; int k = 0; for (int n = 7; n >= 0; --n) if (list >> n & 1) { ++k; sp = u16(sp - 2); write16(t | sp, n == 7 ? u16(r[7] - 2) : r[n]); } r[7] = sp; return 6 + 3 * k; }
    case 0x03: case 0x13: { const u8 page = next(); const u16 a = next16(); if (b == 3) { push(pc); push(cp); } cp = page; pc = a; return went(b == 3 ? 15 : 9); }
    case 0x04: case 0x05: case 0x0c: case 0x0d: case 0x15: case 0x1d: { const int c = general(b, start); if (c >= 0) return c; break; }
    case 0x08: { const u8 b1 = next(); if ((b1 & 0xf0) != 0x10) break; exception(16 + (b1 & 15), pc, -1); return went(22); }
    case 0x09: if (sr & V) { exception(4, pc, -1); return went(23); } return 3;
    case 0x0a: sr = pop() & SrMask; cp = u8(pop()); pc = pop(); noIrq = true; return went(15);
    case 0x0e: { const i8 disp = i8(next()); push(pc); pc = u16(pc + disp); return went(9); } case 0x1e: { const i16 disp = i16(next16()); push(pc); pc = u16(pc + disp); return went(9); }
    case 0x0f: r[7] = r[6]; r[6] = pop(); return 5; case 0x10: pc = next16(); return went(7); case 0x18: { const u16 a = next16(); push(pc); pc = a; return went(9); }
    case 0x11: { const u8 b1 = next(); const int n = b1 & 7; u16 a;
      switch (b1) { case 0x14: { const i8 i = i8(next()); cp = u8(pop()); pc = pop(); r[7] = u16(r[7] + i); return went(13); } case 0x1c: { const i16 i = i16(next16()); cp = u8(pop()); pc = pop(); r[7] = u16(r[7] + i); return went(13); } case 0x19: cp = u8(pop()); pc = pop(); return went(12); default: break; }
      switch (b1 & 0xf8) { case 0xc0: cp = u8(r[n]); pc = r[(n + 1) & 7]; return went(8); case 0xc8: { const u8 np = u8(r[n]); a = r[(n + 1) & 7]; push(pc); push(cp); cp = np; pc = a; return went(13); } case 0xd0: pc = r[n]; return went(6); case 0xd8: a = r[n]; push(pc); pc = a; return went(9);
        case 0xe0: a = u16(r[n] + i8(next())); pc = a; return went(7); case 0xe8: a = u16(r[n] + i8(next())); push(pc); pc = a; return went(9); case 0xf0: a = u16(r[n] + next16()); pc = a; return went(8); case 0xf8: a = u16(r[n] + next16()); push(pc); pc = a; return went(10); default: break; } break; }
    case 0x14: { const i8 i = i8(next()); pc = pop(); r[7] = u16(r[7] + i); return went(9); } case 0x1c: { const i16 i = i16(next16()); pc = pop(); r[7] = u16(r[7] + i); return went(9); }
    case 0x17: { const i8 i = i8(next()); push(r[6]); r[6] = r[7]; r[7] = u16(r[7] + i); return 6; } case 0x1f: { const i16 i = i16(next16()); push(r[6]); r[6] = r[7]; r[7] = u16(r[7] + i); return 7; }
    case 0x19: pc = pop(); return went(8); case 0x1a: sleeping = true; return 2; default: break;
  }
  pc = start; exception(2, start, -1); return went(22);
}
int Cpu::run(int budget) {
  int ran = 0;
  while (ran < budget) {
    int took;
    if (!noIrq && (pend[1] | pend[2])) { int level; if (const int v = select(level); v >= 0) { states = 0; take(v, level); took = 23 + int(states); goto passed; } }
    noIrq = false;
    if (sleeping) { took = std::max(1, std::min(due - held, budget - ran)); goto passed; }
    states = 0; took = exec(); took = std::max(1, took + int(states));
  passed:
    states = 0; cycles += u64(took); ran += took; held += took; if (held >= due) { const u32 n = u32(held); held = 0; tick(n); due = i32(horizon()); }
  }
  return ran;
}
}
