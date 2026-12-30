// SPDX-License-Identifier: GPL-3.0-or-later
// Fizmo's effects chip: how its host talks to it, and its programs run line by line. All that the operating system brings are translated ahead of
// time; what runs here is a program while it is being loaded, and any that would not be one of them. Ported from Gizmo (MIT, see vault_fizmo_core.hpp).
#include "vault_fizmo_esp.hpp"
#include <cstring>
#include <utility>
namespace amalthea::fizmo {
using namespace esp;
namespace {
enum : u16 { AluSkip = 1, MacSkip = 2, AgenSkip = 4, SpA = 8, SpB = 0x10, SpC = 0x20, SpD = 0x40, SpE = 0x80, SpF = 0x100, SpG = 0x200, MacNop = 0x400, AluNop = 0x800, Skips = 7 };
constexpr int Settle = 64;   // samples to wait after a line has changed before looking whether the whole is known
bool indirect(u16 a) { return a == Esp::Indirect || a == Esp::IndirInc || a == Esp::IndirDec; }
bool specialRead(u16 a) { switch (a) { case Esp::Macl: case Esp::Mach: case Esp::Pc: case Esp::Cmr: case Esp::Ccr: case Esp::HostCntl: case Esp::Ref: return true; default: return indirect(a); } }
bool specialWrite(u16 a) { return (a >= Esp::MacpLs && a <= Esp::Mach) || a == Esp::Pc || a == Esp::Cmr || a == Esp::Ccr || a == Esp::HostCntl || indirect(a); }
u16 sink(u16 a) { switch (a) { case Esp::Zero: case Esp::Ref: case Esp::One: case Esp::Half: case Esp::Minus1: case Esp::Macrl: return Esp::Trash; default: return a; } }
Esp::Line decode(const u8 *w) {
  auto f = [&](int lo, int n) { u32 v = 0; for (int i = lo + n - 1; i >= lo; --i) v = v << 1 | (u32(w[11 - i / 8]) >> (i % 8) & 1); return u16(v); };
  Esp::Line l{}; l.a = f(86, 10); l.b = f(76, 10); l.c = f(66, 10); l.d = f(50, 10); l.e = f(40, 10); l.f = f(30, 10); l.g = u16(f(11, 9) | 0x200); l.alu = u8(f(61, 5)); l.mac = u8(f(25, 5)); l.agen = u8(f(8, 3));
  u16 g = 0; auto set = [&](bool on, u16 b) { if (on) g = u16(g | b); };
  set(f(60, 1), AluSkip); set(f(20, 1), MacSkip); set(f(0, 1), AgenSkip); set(l.alu < 0x1b && specialRead(l.a), SpA); set(specialRead(l.b), SpB); set(specialWrite(l.c), SpC); set(specialRead(l.d), SpD); set(specialRead(l.e), SpE); set(specialWrite(l.f), SpF); set(specialRead(l.g), SpG);
  set(l.d == Esp::Macrl && l.e == Esp::One && l.f == Esp::Zero && l.mac == 2, MacNop); set(l.alu == 0x0b && (l.c == Esp::Zero || (l.c == Esp::Ref && l.b == Esp::Ref)), AluNop);
  l.c = sink(l.c); l.f = sink(l.f); l.shift = int8_t(f(21, 4) - 7); l.base = u16(Esp::Base0 - 3 * f(5, 3)); l.latch = u16((l.agen == 1 || l.agen == 3 || l.agen == 5 ? Esp::Dol0 : Esp::Dil0) - f(1, 4)); l.flags = g; return l;
}
} // namespace
Esp::Esp() { const u8 none[12] = {}; const Line l = decode(none); for (auto &c : code) c = l; regs[Half] = 0x400000; regs[One] = 1; regs[Minus1] = Min24; regs[SerConf] = 0xffff; }

// ---- its host, one byte at a time
u8 Esp::hostRead(u32 a) {
  a &= 0x1f; auto byte = [&](i32 v, u32 i) { return u8(v >> (16 - 8 * i)); };
  if (a < 12) return instBuf[a]; if (a >= 0x11 && a <= 0x13) return byte(regs[HostGpr], a - 0x11); if (a >= 0x1b && a <= 0x1d) return byte(regs[HostFace], a - 0x1b);
  switch (a) { case 0xc: return u8(instAddr >> 8); case 0xd: return u8(instAddr); case 0xf: return 4; case 0x14: return u8(gprAddr >> 8); case 0x15: return u8(gprAddr); case 0x17: return gprPend < 0 ? u8(0) : u8(0x80 | gprPend); case 0x19: return cntl; default: return 0; }
}
void Esp::hostWrite(u32 a, u8 v) {
  a &= 0x1f; auto set = [&](i32 &r, u32 i) { const u32 sh = 16 - 8 * i; r = sx24(i32((u32(r) & ~(0xffu << sh)) | u32(v) << sh)); };
  if (a < 12) { instBuf[a] = v; return; } if (a >= 0x11 && a <= 0x13) { set(regs[HostGpr], a - 0x11); return; } if (a >= 0x1b && a <= 0x1d) { set(regs[HostFace], a - 0x1b); return; }
  switch (a) {
    case 0xc: instAddr = u16((instAddr & 0xff) | (v & 3) << 8); break; case 0xd: instAddr = u16((instAddr & 0x300) | v); break;
    case 0xf:
      if (!(v & 0x80) || instAddr >= Lines) break;
      if (v & 1) std::memcpy(instBuf, raw[instAddr], 12); else { std::memcpy(raw[instAddr], instBuf, 12); code[instAddr] = decode(instBuf); settled = 0; whole = nullptr; }
      break;
    case 0x14: gprAddr = u16((gprAddr & 0xff) | (v & 3) << 8); break; case 0x15: gprAddr = u16((gprAddr & 0x300) | v); break;
    case 0x17: if (v & 0x80) { gprPend = v & 1; if (halted() || suspended()) serviceHost(); } break;
    case 0x19: cntl = v & 0x7f; if ((cntl & (Ioz | Bioz)) == (Ioz | Bioz)) cntl &= u8(~(Ioz | Bioz)); if (halted()) { flush(); serviceHost(); } break;
    default: break;
  }
}
void Esp::serviceHost() {
  if (gprPend < 0) return;
  const bool reads = gprPend; gprPend = -1;
  if (reads) { regs[HostGpr] = specialRead(gprAddr) ? readSpecial(gprAddr, IndirB, false) : regs[gprAddr]; return; }
  const i32 v = regs[HostGpr]; if (gprAddr == Pc) { pc = v & 0x3ff; npc = (pc + 1) & 0x3ff; } else writeReg(gprAddr, v);
}

// ---- registers that are more than a place
i32 Esp::readSpecial(u16 a, u16 ptr, bool step) {
  switch (a) {
    case Mach: return sx24(i32(mac >> 24)); case Macl: return sx24(i32(mac)); case Pc: return pc; case Cmr: return cmr; case Ccr: return ccr | (cntl & Ioz) << 5; case HostCntl: return cntl;
    case Indirect: case IndirInc: case IndirDec: { const u16 t = deref(a, ptr, step); return specialRead(t) && !indirect(t) ? readSpecial(t, ptr, false) : regs[t]; }
    default: return 0;
  }
}
u16 Esp::deref(u16 a, u16 ptr, bool step) { const u16 t = regs[ptr] & 0x3ff; if (step && a == IndirInc) regs[ptr] = (t + 1) & 0x3ff; else if (step && a == IndirDec) regs[ptr] = (t - 1) & 0x3ff; return t; }
void Esp::writeReg(u16 a, i32 v) {
  if (a >= MacpLs && a <= Mach) { macp = preload(macp, a, v); return; }
  switch (a) {
    case Ccr: ccr = v & 0x7f; break; case Cmr: cmr = v & 0x3ff; break; case Pc: npc = v & 0x3ff; break;
    case HostCntl: { const u8 w = u8(v); if (w & ~cntl & EspHalt) haltDelay = 1; cntl = u8((cntl & ~(EspHalt | Ioz)) | (w & (EspHalt | Ioz))); break; }
    default: regs[sink(a)] = v;
  }
}
void Esp::flush() { const u16 to = std::exchange(aluDst, u16(Trash)); if (to != Trash) writeReg(to, aluVal); regs[rdDst] = rdVal; rdDst = Trash; }

// ---- one sample
void Esp::sample() {
  const u32 conf = u32(regs[SerConf]);
  for (int i = 0; i < 8; ++i) {
    const int l = Ser0L - 2 * i;
    if (!(conf >> (8 + i) & 1)) { serOut[i][0] = regs[l]; serOut[i][1] = regs[l - 1]; } else { serOut[i][0] = serOut[i][1] = 0; regs[l] = serIn[i][0]; regs[l - 1] = serIn[i][1]; }
  }
  if (cntl & IozEn) cntl |= Ioz;
  if (halted()) { serviceHost(); return; }
  if (suspended()) { if (!(cntl & Ioz)) return; cntl &= u8(~(Ioz | Bioz)); }
  if (settled < Settle && ++settled == Settle) whole = espTranslated(raw);
  if (whole && pc == 285 && !npc && aluDst == Trash && rdDst == Trash && !regs[ReptCnt] && !(cntl & (Ioz | Bioz)) && !haltDelay && !biozDelay) whole(*this); else interpret();
}
void Esp::interpret() { for (int n = 0; n < LinesASample; ++n) { line(code[pc & 0x3ff]); if ((haltDelay | biozDelay) && checkSuspend()) break; } }
bool Esp::checkSuspend() {   // both take effect a line late
  if (haltDelay && !--haltDelay && halted()) { flush(); serviceHost(); return true; }
  if (biozDelay && !--biozDelay) { if (cntl & Ioz) cntl &= u8(~(Ioz | Bioz)); else if (cntl & Bioz) { flush(); serviceHost(); return true; } }
  return false;
}
void Esp::line(const Line &l) {
  const u16 here = pc, next = npc; u16 after = (next + 1) & 0x3ff; auto has = [&](u16 b) { return (l.flags & b) != 0; }; if (l.alu >= 0x1b && l.alu != 0x1f) cmr = l.a;
  // what the multiplier and the addresses take is read before the last line's result has landed
  i32 d = 0, e = 0; if (!has(MacNop)) { const bool go = !(has(MacSkip) && skip()); d = has(SpD) ? readSpecial(l.d, IndirD, go) : regs[l.d]; e = has(SpE) ? readSpecial(l.e, IndirE, go) : regs[l.e]; }
  const i64 seed = macp; const i32 offset = l.agen == 6 ? 0 : has(SpG) ? readSpecial(l.g, IndirG, !(has(AgenSkip) && skip())) : regs[l.g];
  if (aluDst != Trash) { const u16 to = std::exchange(aluDst, u16(Trash)); if (specialWrite(to)) writeReg(to, aluVal); else regs[to] = aluVal; }
  const bool no = has(Skips) && skip(); if (!has(AluNop)) after = alu(l, next, after, no && has(AluSkip));
  if (!has(MacNop) && !(no && has(MacSkip))) macOp(l, d, e, seed);
  // what is read outside lands two lines later
  const u16 to = std::exchange(rdDst, u16(Trash)); const i32 got = rdVal;
  if (l.agen != 6 && !(no && has(AgenSkip))) {
    const u32 at = address(regs, l.base, l.agen == 4 || l.agen == 5, offset);
    if (l.agen == 0 || l.agen == 2 || l.agen == 4) { rdDst = l.latch; rdVal = external(*this, at); } else if (l.agen != 7) store(*this, at, rounded(regs[l.latch], regs[HardConf]));
    if (l.agen == 2 || l.agen == 3 || l.agen == 7) regs[l.base] = sx24(i32(at));
  }
  regs[to] = got; const i32 left = regs[ReptCnt];
  if (left && here == regs[ReptEnd]) { regs[ReptCnt] = sx24(left - 1); pc = regs[ReptSt] & 0x3ff; npc = (pc + 1) & 0x3ff; } else { pc = next; npc = after; }
}
void Esp::macOp(const Line &l, i32 d, i32 e, i64 seed) {
  i64 sum = 0, out = 0; if (!multiply(l.mac, l.shift, d, e, mac, seed, sum, out)) return;
  if (!(l.mac & 2)) mac = sum;
  regs[Macrl] = sx24(i32(out)); const i32 hi = i32(out >> 24);
  if (l.flags & SpF) writeReg(indirect(l.f) ? deref(l.f, IndirF, true) : l.f, hi); else regs[l.f] = hi;
}
u16 Esp::alu(const Line &l, u16 next, u16 after, bool skipped) {
  const i32 a = l.flags & SpA ? readSpecial(l.a, IndirA, !skipped) : regs[l.a], b = l.flags & SpB ? readSpecial(l.b, IndirB, !skipped) : regs[l.b]; if (skipped) return after;
  u16 to = after;
  if (l.alu < 0x18 || l.alu == 0x1a) aluVal = compute(l.alu, a, b, ccr, regs[AluShift]);
  else {
    aluVal = b;
    switch (l.alu) {
      case 0x18: serviceHost(); break; case 0x19: if (cntl & Ioz) cntl &= u8(~Ioz); else cntl |= Bioz; biozDelay = 2; break; case 0x1c: to = l.b; break;
      case 0x1d: to = l.b; for (int i = Stack3; i < Stack0; ++i) regs[i] = regs[i + 1]; regs[Stack0] = after; break;
      case 0x1e: to = regs[Stack0] & 0x3ff; for (int i = Stack0; i > Stack3; --i) regs[i] = regs[i - 1]; break;
      case 0x1f: regs[ReptEnd] = l.a; regs[ReptSt] = next; regs[ReptCnt] = l.b; break; default: break;
    }
  }
  aluDst = (l.flags & SpC) && indirect(l.c) ? sink(deref(l.c, IndirC, true)) : l.c; return to;
}
} // namespace amalthea::fizmo
