// SPDX-License-Identifier: GPL-3.0-or-later
// Fizmo's processor, a Motorola CPU32 (68010 and what the MC68340 adds), one instruction at a time. Ported from Gizmo (MIT), whose tests against
// Motorola's manual it passes. Included by vault_fizmo_core.cpp alone. Cycles are counted from accesses and a few fixed costs, not by overlap tables.
// An instruction it does not know takes the exception the manual gives it, and is counted.
namespace {
constexpr u64 BusCycle = 3;   // clocks for 16 bits: the MC68340's normal cycle with no wait (assumed: what would tell was never in an update)
enum : u16 { FC = 1, FV = 2, FZ = 4, FN = 8, FX = 16, FS = 0x2000, FT = 0xc000 };
enum Size { SB = 1, SW = 2, SL = 4 };
constexpr u32 bitsOf(Size z) { return u32(z) * 8; }
constexpr u32 maskOf(Size z) { return z == SB ? 0xff : z == SW ? 0xffff : 0xffffffff; }
constexpr u32 signOf(Size z) { return 1u << (bitsOf(z) - 1); }
constexpr u32 widen(Size z, u32 v) { return z == SB ? u32(i32(int8_t(v))) : z == SW ? u32(i32(i16(v))) : v; }
constexpr Size sizeOf(u32 b) { return Size(1 << (b & 3)); }   // (3 is none: asked before)
struct Ea { enum { D, A, M, I, None } kind; u32 v; };
constexpr std::array<u16, 16> conditions() {   // for each condition, the sets of flags that satisfy it
  std::array<u16, 16> t{};
  for (u32 f = 0; f < 16; ++f) {
    const bool c = f & FC, v = f & FV, z = f & FZ, n = f & FN; const bool holds[16] = {true, false, !c && !z, c || z, !c, c, !z, z, !v, v, !n, n, n == v, n != v, !z && n == v, z || n != v};
    for (u32 k = 0; k < 16; ++k) t[k] = u16(t[k] | u32(holds[k]) << f);
  }
  return t;
}
constexpr auto Conditions = conditions();
#define FZ_IN [[gnu::always_inline]] inline

struct Run {   // the processor and its board, while an instruction goes through
  Machine &b; Cpu &c;
  explicit Run(Machine &m) : b(m), c(m.cpu) {}
  FZ_IN u16 ext() { const u16 w = b.fetch(c.pc); c.pc += 2; c.cycles += BusCycle; return w; }
  FZ_IN u32 ext32() { const u32 h = ext(); return h << 16 | ext(); }
  FZ_IN u32 read(u32 a, Size z) { if (z == SL) { c.cycles += 2 * BusCycle; return b.r32(a); } c.cycles += BusCycle; return z == SB ? b.r8(a) : b.r16(a); }
  FZ_IN void write(u32 a, Size z, u32 v) { if (z == SL) { c.cycles += 2 * BusCycle; b.w32(a, v); return; } c.cycles += BusCycle; if (z == SB) b.w8(a, u8(v)); else b.w16(a, u16(v)); }
  void push32(u32 v) { c.a[7] -= 4; write(c.a[7], SL, v); }
  void push16(u16 v) { c.a[7] -= 2; write(c.a[7], SW, v); }
  u32 pop32() { const u32 v = read(c.a[7], SL); c.a[7] += 4; return v; }
  void setSr(u16 v) { v &= 0xf71f; if ((v ^ c.sr) & FS) std::swap(c.a[7], c.otherSp); c.sr = v; c.recheck = true; }
  u32 index(u32 base) {
    const u16 w = ext(); const u32 r = w >> 12 & 7, reg = w & 0x8000 ? c.a[r] : c.d[r]; u32 idx = (w & 0x800 ? reg : widen(SW, reg)) << (w >> 9 & 3); c.cycles += 2; if (!(w & 0x100)) return base + idx + widen(SB, w);
    if (w & 0x80) base = 0; if (w & 0x40) idx = 0; const u32 bd = (w >> 4 & 3) == 2 ? widen(SW, ext()) : (w >> 4 & 3) == 3 ? ext32() : 0; return base + bd + idx;
  }
  FZ_IN Ea ea(u32 mode, u32 r, Size z) {
    r &= 7; const u32 by = r == 7 && z == SB ? 2 : u32(z);
    switch (mode & 7) {
      case 0: return {Ea::D, r}; case 1: return {Ea::A, r}; case 2: return {Ea::M, c.a[r]}; case 3: { const u32 a = c.a[r]; c.a[r] = a + by; return {Ea::M, a}; } case 4: c.a[r] -= by; return {Ea::M, c.a[r]};
      case 5: { const u32 d = widen(SW, ext()); return {Ea::M, c.a[r] + d}; } case 6: return {Ea::M, index(c.a[r])};
      default: switch (r) {
        case 0: return {Ea::M, widen(SW, ext())}; case 1: return {Ea::M, ext32()}; case 2: { const u32 at = c.pc; return {Ea::M, at + widen(SW, ext())}; } case 3: { const u32 at = c.pc; return {Ea::M, index(at)}; }
        case 4: return {Ea::I, z == SL ? ext32() : ext() & maskOf(z)}; default: return {Ea::None, 0}; }
    }
  }
  FZ_IN bool control(u32 op, u32 &a) { const u32 m = op >> 3 & 7; if (m == 0 || m == 1 || m == 3 || m == 4) return false; const Ea e = ea(m, op, SL); a = e.v; return e.kind == Ea::M; }   // an address alone
  FZ_IN u32 get(Ea e, Size z) { switch (e.kind) { case Ea::D: return c.d[e.v] & maskOf(z); case Ea::A: return c.a[e.v] & maskOf(z); case Ea::M: return read(e.v, z); default: return e.v; } }
  FZ_IN void put(Ea e, Size z, u32 v) { switch (e.kind) { case Ea::D: c.d[e.v] = (c.d[e.v] & ~maskOf(z)) | (v & maskOf(z)); break; case Ea::A: c.a[e.v] = widen(z, v); break; case Ea::M: write(e.v, z, v & maskOf(z)); break; default: break; } }
  FZ_IN void flag(u16 f, bool on) { c.sr = u16(on ? c.sr | f : c.sr & ~f); }
  FZ_IN void nz(u32 v, Size z) { u32 s = c.sr & ~u32(FN | FZ | FV | FC); if (!(v & maskOf(z))) s |= FZ; if (v & signOf(z)) s |= FN; c.sr = u16(s); }
  FZ_IN u32 add(u32 x, u32 y, u32 carry, Size z) { x &= maskOf(z); y &= maskOf(z); const u64 full = u64(x) + y + carry; const u32 r = u32(full) & maskOf(z); nz(r, z); flag(FV, ((x ^ r) & (y ^ r) & signOf(z)) != 0); flag(FC | FX, (full >> bitsOf(z)) != 0); return r; }
  FZ_IN u32 cmp(u32 d, u32 s, u32 x, Size z) { d &= maskOf(z); s &= maskOf(z); const u32 r = (d - s - x) & maskOf(z); nz(r, z); flag(FV, ((d ^ s) & (d ^ r) & signOf(z)) != 0); flag(FC, u64(d) < u64(s) + x); return r; }
  FZ_IN u32 sub(u32 d, u32 s, u32 x, Size z) { const u32 r = cmp(d, s, x, z); flag(FX, c.sr & FC); return r; }
  FZ_IN bool cond(u32 k) const { return Conditions[k & 15] >> (c.sr & 15) & 1; }
  [[gnu::noinline]] void exception(u32 vector, u32 ret, bool two) {
    const u16 old = c.sr; setSr(u16((c.sr | FS) & ~FT)); if (two) push32(c.opPc); push16(u16((two ? 0x2000 : 0) | vector * 4)); push32(ret); push16(old); c.pc = read(c.vbr + vector * 4, SL); c.cycles += 12;
  }
  bool privileged() { if (c.sr & FS) return true; exception(8, c.opPc, false); return false; }
  bool arbitrate() {   // false: it sleeps on
    const u32 level = c.irqLevel; if (level && (level == 7 || level > u32(c.sr >> 8 & 7))) { c.stopped = false; c.opPc = c.pc; exception(c.irqVector, c.pc, false); setSr(u16((c.sr & ~0x700) | level << 8)); }
    c.recheck = c.stopped; return !c.stopped;
  }

  // ---- instructions; false: there is no such one
  FZ_IN bool mov(u32 op, Size z) {
    const Ea s = ea(op >> 3, op, z); if (s.kind == Ea::None) return false; const u32 v = get(s, z); const Ea d = ea(op >> 6, op >> 9, z); if (d.kind == Ea::None || d.kind == Ea::I) return false;
    if (d.kind == Ea::A) c.a[d.v] = widen(z, v); else { nz(v, z); put(d, z, v); } return true;
  }
  FZ_IN bool bitop(u32 op, u32 bit) {
    const Size z = op & 0x38 ? SB : SL; const Ea e = ea(op >> 3, op, z); if (e.kind == Ea::A || e.kind == Ea::None) return false; const u32 v = get(e, z), m = 1u << (bit & (bitsOf(z) - 1)); flag(FZ, !(v & m));
    switch (op >> 6 & 3) { case 0: return true; case 1: put(e, z, v ^ m); break; case 2: put(e, z, v & ~m); break; default: put(e, z, v | m); } return true;
  }
  bool group0(u32 op) {
    const u32 dn = op >> 9 & 7;
    if ((op & 0x138) == 0x108) {   // MOVEP
      const u32 at = c.a[op & 7] + widen(SW, ext()), n = op & 0x40 ? 4 : 2; if (op & 0x80) { for (u32 i = 0; i < n; ++i) write(at + i * 2, SB, c.d[dn] >> (8 * (n - 1 - i)) & 0xff); return true; }
      u32 v = 0; for (u32 i = 0; i < n; ++i) v = v << 8 | read(at + i * 2, SB); c.d[dn] = n == 4 ? v : (c.d[dn] & 0xffff0000) | v; return true;
    }
    if (op & 0x100) return bitop(op, c.d[dn]); if ((op & 0xf00) == 0x800) { const u32 bit = ext(); return bitop(op, bit); }
    if ((op & 0xf9c0) == 0x00c0) {   // CHK2, CMP2
      if ((op >> 9 & 3) == 3) return false; const Size z = sizeOf(op >> 9); const u16 w = ext(); u32 at; if (!control(op, at)) return false; const u32 r = w >> 12 & 7, lo = widen(z, read(at, z)), hi = widen(z, read(at + u32(z), z)), v = w & 0x8000 ? c.a[r] : widen(z, c.d[r]);
      const bool out = v - lo > hi - lo; flag(FZ, v == lo || v == hi); flag(FC, out); if ((w & 0x800) && out) exception(6, c.pc, true); return true;
    }
    if ((op >> 6 & 3) == 3) return false; const Size z = sizeOf(op >> 6);
    if ((op & 0xf00) == 0xe00) {   // MOVES
      if (!privileged()) return true; const u16 w = ext(); const Ea e = ea(op >> 3, op, z); if (e.kind != Ea::M) return false; const u32 r = w >> 12 & 7;
      if (w & 0x800) write(e.v, z, (w & 0x8000 ? c.a[r] : c.d[r]) & maskOf(z)); else { const u32 v = read(e.v, z); put({w & 0x8000 ? Ea::A : Ea::D, r}, z, v); } return true;
    }
    const u32 imm = z == SL ? ext32() : ext() & maskOf(z), kind = op >> 9 & 7;
    if ((op & 0x3f) == 0x3c) {   // to the flags or the status register
      if (z == SW && !privileged()) return true; const u32 cur = z == SB ? c.sr & 0xff : c.sr; if (kind != 0 && kind != 1 && kind != 5) return false; const u32 v = kind == 0 ? cur | imm : kind == 1 ? cur & imm : cur ^ imm; setSr(u16(z == SB ? (c.sr & 0xff00) | (v & 0xff) : v)); return true;
    }
    const Ea e = ea(op >> 3, op, z); if (e.kind == Ea::A || e.kind == Ea::I || e.kind == Ea::None) return false; const u32 v = get(e, z); u32 r = 0;
    switch (kind) { case 0: r = v | imm; nz(r, z); break; case 1: r = v & imm; nz(r, z); break; case 5: r = v ^ imm; nz(r, z); break; case 2: r = sub(v, imm, 0, z); break; case 3: r = add(v, imm, 0, z); break; case 6: cmp(v, imm, 0, z); return true; default: return false; }
    put(e, z, r); return true;
  }
  FZ_IN bool lea(u32 op) { u32 a; if (!control(op, a)) return false; c.a[op >> 9 & 7] = a; return true; }
  FZ_IN bool group4Hot(u32 op) {
    if ((op & 0x1c0) == 0x1c0 && (op & 0x38)) return lea(op);
    if ((op & 0x1c0) <= 0x80 && (op & 0xe00) == 0xa00 && (op & 0x3f) < 0x3a) { const Size z = sizeOf(op >> 6); const Ea e = ea(op >> 3, op, z); nz(get(e, z), z); return true; }
    if (op == 0x4e75) { c.pc = pop32(); return true; } return group4(op);
  }
  [[gnu::noinline]] bool group4(u32 op) {
    const u32 r = op & 7;
    switch (op) {
      case 0x4afc: return false; case 0x4e70: case 0x4e71: return true; case 0x4e72: if (privileged()) { setSr(ext()); c.stopped = true; } return true;
      case 0x4e73: if (privileged()) { const u16 sr = u16(read(c.a[7], SW)); const u32 pc = read(c.a[7] + 2, SL), fmt = read(c.a[7] + 6, SW) >> 12; c.a[7] += fmt == 2 ? 12 : 8; c.pc = pc; setSr(sr); } return true;
      case 0x4e74: { const u32 d = widen(SW, ext()); c.pc = pop32(); c.a[7] += d; return true; } case 0x4e75: c.pc = pop32(); return true; case 0x4e76: if (c.sr & FV) exception(7, c.pc, true); return true;
      case 0x4e77: { const u16 f = u16(read(c.a[7], SW)); c.a[7] += 2; c.sr = u16((c.sr & 0xff00) | (f & 0x1f)); c.pc = pop32(); return true; }
      case 0x4e7a: case 0x4e7b: if (privileged()) { const u16 w = ext(); const u32 g = w >> 12 & 7; u32 *slot = (w & 0xfff) == 0 ? &c.sfc : (w & 0xfff) == 1 ? &c.dfc : (w & 0xfff) == 0x800 ? &c.otherSp : (w & 0xfff) == 0x801 ? &c.vbr : nullptr; if (!slot) return false; u32 &q = w & 0x8000 ? c.a[g] : c.d[g]; if (op & 1) *slot = q; else q = *slot; } return true;
      default: break;
    }
    switch (op >> 3) {
      case 0x9c8: case 0x9c9: exception(32 + (op & 15), c.pc, false); return true; case 0x9ca: case 0x901: { const u32 d = op >> 3 == 0x901 ? ext32() : widen(SW, ext()); push32(c.a[r]); c.a[r] = c.a[7]; c.a[7] += d; return true; }
      case 0x9cb: c.a[7] = c.a[r]; c.a[r] = pop32(); return true; case 0x9cc: if (privileged()) c.otherSp = c.a[r]; return true; case 0x9cd: if (privileged()) c.a[r] = c.otherSp; return true;
      case 0x908: c.d[r] = c.d[r] << 16 | c.d[r] >> 16; nz(c.d[r], SL); return true; case 0x909: exception(4, c.opPc, false); return true; case 0x910: { const u32 v = widen(SB, c.d[r]); c.d[r] = (c.d[r] & 0xffff0000) | (v & 0xffff); nz(v, SW); return true; }
      case 0x918: c.d[r] = widen(SW, c.d[r]); nz(c.d[r], SL); return true; case 0x938: c.d[r] = widen(SB, c.d[r]); nz(c.d[r], SL); return true; default: break;
    }
    switch (op & 0xfc0) {
      case 0x0c0: case 0x2c0: case 0x4c0: case 0x6c0: return moveSr(op);
      case 0x800: { const Ea e = ea(op >> 3, op, SB); if (e.kind == Ea::None) return false; const u32 v = get(e, SB); put(e, SB, sbcd(0, v)); return true; }
      case 0x840: { u32 a; if (!control(op, a)) return false; push32(a); return true; } case 0x880: case 0x8c0: case 0xc80: case 0xcc0: return movem(op); case 0xc00: return mull(op); case 0xc40: return divl(op);
      case 0xac0: { const Ea e = ea(op >> 3, op, SB); if (e.kind == Ea::None) return false; const u32 v = get(e, SB); nz(v, SB); put(e, SB, v | 0x80); return true; }
      case 0xe80: { u32 a; if (!control(op, a)) return false; push32(c.pc); c.pc = a; return true; } case 0xec0: { u32 a; if (!control(op, a)) return false; c.pc = a; return true; } default: break;
    }
    if ((op & 0x1c0) == 0x1c0) return lea(op);
    if ((op & 0x140) == 0x100) { const Size z = op & 0x80 ? SW : SL; const Ea e = ea(op >> 3, op, z); if (e.kind == Ea::None) return false; const i32 most = i32(widen(z, get(e, z))), v = i32(widen(z, c.d[op >> 9 & 7])); if (v < 0 || v > most) { flag(FN, v < 0); exception(6, c.pc, true); } return true; }   // CHK
    if ((op >> 6 & 3) == 3) return false; const Size z = sizeOf(op >> 6); const Ea e = ea(op >> 3, op, z); if (e.kind == Ea::None) return false;
    switch (op >> 8 & 15) {
      case 0x0: { const u32 v = get(e, z), x = c.sr & FX ? 1 : 0; const u16 was = c.sr & FZ; const u32 q = sub(0, v, x, z); if (!q) c.sr = u16((c.sr & ~FZ) | was); put(e, z, q); return true; }
      case 0x2: nz(0, z); put(e, z, 0); return true; case 0x4: { const u32 v = get(e, z); put(e, z, sub(0, v, 0, z)); return true; } case 0x6: { const u32 v = ~get(e, z); nz(v, z); put(e, z, v); return true; } case 0xa: nz(get(e, z), z); return true; default: return false;
    }
  }
  [[gnu::noinline]] bool moveSr(u32 op) {
    const Ea e = ea(op >> 3, op, SW); if (e.kind == Ea::None) return false;
    switch (op & 0xfc0) { case 0x0c0: if (privileged()) put(e, SW, c.sr); break; case 0x2c0: put(e, SW, c.sr & 0x1f); break; case 0x4c0: c.sr = u16((c.sr & 0xff00) | (get(e, SW) & 0x1f)); break; default: if (privileged()) setSr(u16(get(e, SW))); } return true;
  }
  [[gnu::noinline]] bool movem(u32 op) {
    const Size z = op & 0x40 ? SL : SW; const u32 list = ext(), r = op & 7; auto reg = [&](u32 i) -> u32 & { return i < 8 ? c.d[i] : c.a[i - 8]; }; u32 a;
    if (!(op & 0x400)) {
      if ((op >> 3 & 7) == 4) { a = c.a[r]; for (u32 l = list; l; l &= l - 1) { a -= u32(z); write(a, z, reg(15 - u32(__builtin_ctz(l))) & maskOf(z)); } c.a[r] = a; return true; }
      if (!control(op, a)) return false; for (u32 l = list; l; l &= l - 1) { write(a, z, reg(u32(__builtin_ctz(l))) & maskOf(z)); a += u32(z); } return true;
    }
    const bool post = (op >> 3 & 7) == 3; if (post) a = c.a[r]; else if (!control(op, a)) return false; for (u32 l = list; l; l &= l - 1) { reg(u32(__builtin_ctz(l))) = widen(z, read(a, z)); a += u32(z); } if (post) c.a[r] = a; return true;
  }
  [[gnu::noinline]] bool mull(u32 op) {
    const u16 w = ext(); const Ea e = ea(op >> 3, op, SL); if (e.kind == Ea::None) return false; const u32 s = get(e, SL), dl = w >> 12 & 7, dh = w & 7; const bool sign = w & 0x800; const u64 p = sign ? u64(i64(i32(c.d[dl])) * i32(s)) : u64(c.d[dl]) * s; c.cycles += 40;
    if (w & 0x400) { c.d[dh] = u32(p >> 32); c.d[dl] = u32(p); c.sr &= u16(~(FN | FZ | FV | FC)); flag(FN, p >> 63); flag(FZ, !p); } else { c.d[dl] = u32(p); nz(u32(p), SL); flag(FV, !(sign ? i64(p) == i32(p) : p >> 32 == 0)); } return true;
  }
  [[gnu::noinline]] bool divl(u32 op) {
    const u16 w = ext(); const Ea e = ea(op >> 3, op, SL); if (e.kind == Ea::None) return false; const u32 s = get(e, SL), dq = w >> 12 & 7, dr = w & 7; c.cycles += 40; if (!s) { exception(5, c.pc, true); return true; }
    const bool wide = w & 0x400; u32 q, r; bool fits;
    if (w & 0x800) { const i64 n = wide ? i64(u64(c.d[dr]) << 32 | c.d[dq]) : i64(i32(c.d[dq])), by = i32(s); const i64 x = by == -1 ? i64(0 - u64(n)) : n / by; q = u32(x); r = u32(by == -1 ? 0 : n % by); fits = x == i32(x); }
    else { const u64 n = (wide ? u64(c.d[dr]) << 32 : 0) | c.d[dq], x = n / s; q = u32(x); r = u32(n % s); fits = x >> 32 == 0; }
    if (fits) { c.d[dr] = r; c.d[dq] = q; nz(q, SL); } else { flag(FV, true); flag(FC, false); } return true;
  }
  FZ_IN bool group5(u32 op) {
    if ((op & 0xc0) == 0xc0) {
      const u32 r = op & 7, m = op >> 3 & 7; const bool hit = cond(op >> 8);
      if (m == 1) { const u32 at = c.pc, d = widen(SW, ext()); if (!hit) { const u16 n = u16(c.d[r] - 1); c.d[r] = (c.d[r] & 0xffff0000) | n; if (n != 0xffff) c.pc = at + d; } return true; }
      if (m == 7 && r >= 2 && r <= 4) { if (r == 2) ext(); else if (r == 3) ext32(); if (hit) exception(7, c.pc, true); return true; }
      const Ea e = ea(m, op, SB); if (e.kind == Ea::None) return false; put(e, SB, hit ? 0xff : 0); return true;
    }
    const Size z = sizeOf(op >> 6); const u32 q = op >> 9 & 7 ? op >> 9 & 7 : 8; const Ea e = ea(op >> 3, op, z); if (e.kind == Ea::None) return false; const bool less = op & 0x100; if (e.kind == Ea::A) { c.a[e.v] += less ? 0 - q : q; return true; }
    const u32 v = get(e, z); put(e, z, less ? sub(v, q, 0, z) : add(v, q, 0, z)); return true;
  }
  FZ_IN bool branch(u32 op) {
    const u32 at = c.pc, low = op & 0xff, d = !low ? widen(SW, ext()) : low == 0xff ? ext32() : widen(SB, low), k = op >> 8 & 15; if (k == 1) push32(c.pc); else if (!cond(k)) return true; c.pc = at + d; c.cycles += 4; return true;
  }
  template <class F> FZ_IN bool logic(u32 op, F f) { const Size z = sizeOf(op >> 6); const u32 dn = op >> 9 & 7; const Ea e = ea(op >> 3, op, z); if (e.kind == Ea::None) return false; const u32 v = get(e, z), r = f(c.d[dn], v) & maskOf(z); nz(r, z); if (op & 0x100) put(e, z, r); else put({Ea::D, dn}, z, r); return true; }
  FZ_IN bool group8(u32 op) {
    const u32 dn = op >> 9 & 7;
    if ((op & 0xc0) == 0xc0) {
      const Ea e = ea(op >> 3, op, SW); if (e.kind == Ea::None) return false; const u32 s = get(e, SW); c.cycles += 30; if (!s) { exception(5, c.pc, true); return true; } const u32 n = c.d[dn]; u32 q, r; bool fits;
      if (op & 0x100) { const i64 by = i32(widen(SW, s)), x = i64(i32(n)) / by; q = u32(x); r = u32(i64(i32(n)) % by); fits = i32(q) == i16(q); } else { q = n / s; r = n % s; fits = q <= 0xffff; }
      if (fits) { c.d[dn] = r << 16 | (q & 0xffff); nz(q, SW); } else { flag(FV, true); flag(FC, false); } return true;
    }
    if ((op & 0x1f0) == 0x100) return bcd(op, false); return logic(op, [](u32 x, u32 y) { return x | y; });
  }
  [[gnu::noinline]] bool bcd(u32 op, bool sum) { const u32 mode = op & 8 ? 4 : 0; const Ea f = ea(mode, op, SB); const u32 s = get(f, SB); const Ea t = ea(mode, op >> 9, SB); const u32 d = get(t, SB); put(t, SB, sum ? abcd(d, s) : sbcd(d, s)); return true; }
  u32 abcd(u32 d, u32 s) { u32 r = (d & 15) + (s & 15) + (c.sr & FX ? 1 : 0); if (r > 9) r += 6; r += (d & 0xf0) + (s & 0xf0); const bool carry = r > 0x9f; if (carry) r += 0x60; flag(FC | FX, carry); if (r & 0xff) flag(FZ, false); return r & 0xff; }
  u32 sbcd(u32 d, u32 s) { i32 r = i32(d & 15) - i32(s & 15) - (c.sr & FX ? 1 : 0); if (r < 0) r -= 6; r += i32(d & 0xf0) - i32(s & 0xf0); const bool less = r < 0; if (less) r -= 0x60; flag(FC | FX, less); if (r & 0xff) flag(FZ, false); return u32(r) & 0xff; }
  FZ_IN bool addsub(u32 op) {
    const u32 dn = op >> 9 & 7; const bool sum = op & 0x4000;
    if ((op & 0xc0) == 0xc0) { const Size z = op & 0x100 ? SL : SW; const Ea e = ea(op >> 3, op, z); if (e.kind == Ea::None) return false; const u32 v = widen(z, get(e, z)); c.a[dn] += sum ? v : 0 - v; return true; }
    const Size z = sizeOf(op >> 6);
    if ((op & 0x130) == 0x100) { const u32 mode = op & 8 ? 4 : 0; const Ea f = ea(mode, op, z); const u32 s = get(f, z); const Ea t = ea(mode, op >> 9, z); const u32 d = get(t, z), x = c.sr & FX ? 1 : 0; const u16 was = c.sr & FZ; const u32 r = sum ? add(d, s, x, z) : sub(d, s, x, z); if (!r) c.sr = u16((c.sr & ~FZ) | was); put(t, z, r); return true; }
    const Ea e = ea(op >> 3, op, z); if (e.kind == Ea::None) return false; const u32 v = get(e, z); const bool out = op & 0x100; const u32 d = out ? v : c.d[dn], s = out ? c.d[dn] : v, r = sum ? add(d, s, 0, z) : sub(d, s, 0, z); if (out) put(e, z, r); else put({Ea::D, dn}, z, r); return true;
  }
  FZ_IN bool groupB(u32 op) {
    const u32 dn = op >> 9 & 7; if ((op & 0xc0) == 0xc0) { const Size z = op & 0x100 ? SL : SW; const Ea e = ea(op >> 3, op, z); if (e.kind == Ea::None) return false; cmp(c.a[dn], widen(z, get(e, z)), 0, SL); return true; }
    const Size z = sizeOf(op >> 6); if (!(op & 0x100)) { const Ea e = ea(op >> 3, op, z); if (e.kind == Ea::None) return false; cmp(c.d[dn], get(e, z), 0, z); return true; }
    if ((op & 0x38) == 8) { const Ea f = ea(3, op, z); const u32 s = get(f, z); const Ea t = ea(3, op >> 9, z); cmp(get(t, z), s, 0, z); return true; } return logic(op, [](u32 x, u32 y) { return x ^ y; });
  }
  FZ_IN bool groupC(u32 op) {
    const u32 dn = op >> 9 & 7, r = op & 7;
    if ((op & 0xc0) == 0xc0) { const Ea e = ea(op >> 3, op, SW); if (e.kind == Ea::None) return false; const u32 v = get(e, SW); c.d[dn] = op & 0x100 ? widen(SW, v) * widen(SW, c.d[dn]) : v * (c.d[dn] & 0xffff); nz(c.d[dn], SL); c.cycles += 24; return true; }
    switch (op & 0x1f8) { case 0x100: case 0x108: return bcd(op, true); case 0x140: std::swap(c.d[dn], c.d[r]); return true; case 0x148: std::swap(c.a[dn], c.a[r]); return true; case 0x188: std::swap(c.d[dn], c.a[r]); return true; default: return logic(op, [](u32 x, u32 y) { return x & y; }); }
  }
  bool shift(u32 op) {
    const bool left = op & 0x100;
    if ((op & 0xc0) == 0xc0) { if (op & 0x800) return false; const Ea e = ea(op >> 3, op, SW); if (e.kind == Ea::None) return false; const u32 v = get(e, SW); put(e, SW, shifted(op >> 9 & 3, left, v, 1, SW)); return true; }
    const Size z = sizeOf(op >> 6); const u32 k = op >> 9 & 7, n = op & 0x20 ? c.d[k] & 63 : k ? k : 8, dr = op & 7; put({Ea::D, dr}, z, shifted(op >> 3 & 3, left, c.d[dr], n, z)); c.cycles += 4; return true;
  }
  u32 shifted(u32 kind, bool left, u32 v, u32 n, Size z) {
    const u32 bits = bitsOf(z); v &= maskOf(z); const bool xin = c.sr & FX; if (!n) { nz(v, z); flag(FC, kind == 2 && xin); return v; } const u64 w = v; u32 r; bool carry, over = false;
    if (kind <= 1 && left) { const u64 full = n > 32 ? 0 : w << n; carry = full >> bits & 1; r = u32(full); if (!kind) { const i64 sv = i32(widen(z, v)); over = n >= bits ? v != 0 : sv * (i64(1) << n) != i32(widen(z, u32(full))); } }
    else if (kind == 0) { const i64 s = i32(widen(z, v)); const u32 k = std::min(n, 40u); r = u32(s >> k); carry = s >> (k - 1) & 1; }
    else if (kind == 1) { r = u32(w >> std::min(n, 40u)); carry = w >> std::min(n - 1, 40u) & 1; }
    else if (kind == 2) { const u32 m = bits + 1, k = n % m; const u64 ring = w | u64(xin) << bits, all = (u64(1) << m) - 1, q = !k ? ring : left ? (ring << k | ring >> (m - k)) & all : (ring >> k | ring << (m - k)) & all; r = u32(q); carry = q >> bits & 1; }
    else { const u32 k = n % bits; r = u32(!k ? w : left ? w << k | w >> (bits - k) : w >> k | w << (bits - k)) & maskOf(z); carry = left ? r & 1 : (r & signOf(z)) != 0; }
    r &= maskOf(z); nz(r, z); flag(FV, over); flag(FC, carry); if (kind != 3) flag(FX, carry); return r;
  }
  [[gnu::noinline]] bool groupF(u32 op) {   // LPSTOP, and a table looked up and drawn between two of its places
    if ((op & 0xffc0) != 0xf800) return false; const u16 w = ext(); if (op == 0xf800 && w == 0x01c0) { if (privileged()) { setSr(ext()); c.stopped = true; } return true; } if (op == 0xf800) return false; if ((w >> 6 & 3) == 3) return false;
    const Size z = sizeOf(w >> 6); const u32 dx = w >> 12 & 7; const bool sign = w & 0x800; auto sx = [&](u32 v) { return sign ? i64(i32(widen(z, v))) : i64(v & maskOf(z)); }; i64 lo, hi;
    if (!(op & 0x38)) { lo = sx(c.d[op & 7]); hi = sx(c.d[w & 7]); } else { u32 a; if (!control(op, a)) return false; a += (c.d[dx] >> 8 & 0xff) * u32(z); lo = sx(read(a, z)); hi = sx(read(a + u32(z), z)); }
    const i64 full = lo * 256 + (hi - lo) * i64(c.d[dx] & 0xff); c.cycles += 20;
    if (!(w & 0x400)) { const i64 frac = full & 0xff, base = full >> 8; const u32 r = u32(base + (frac > 0x80 || (frac == 0x80 && (base & 1)))); nz(r, z); put({Ea::D, dx}, z, r); } else { nz(u32(full), SL); c.d[dx] = u32(full); } return true;
  }
};

// One routine for each class of instructions, its size, direction and way of addressing known: hardly anything is left to find out.
template <u32 Group, u32 I> bool handler(Machine &m, u32 op) {
  Run r(m); op = (op & ~0x1f8u) | I << 3;
  if constexpr (Group == 1) return r.mov(op, SB); else if constexpr (Group == 2) return r.mov(op, SL); else if constexpr (Group == 3) return r.mov(op, SW); else if constexpr (Group == 4) return r.group4Hot(op); else if constexpr (Group == 5) return r.group5(op);
  else if constexpr (Group == 8) return r.group8(op); else if constexpr (Group == 9 || Group == 13) return r.addsub(op); else if constexpr (Group == 11) return r.groupB(op); else return r.groupC(op);
}
bool handler0(Machine &m, u32 op) { return Run(m).group0(op); }
bool handler6(Machine &m, u32 op) { return Run(m).branch(op); }
bool handler7(Machine &m, u32 op) { if (op & 0x100) return false; Run r(m); const u32 v = widen(SB, op); m.cpu.d[op >> 9 & 7] = v; r.nz(v, SL); return true; }
bool handlerE(Machine &m, u32 op) { return Run(m).shift(op); }
bool handlerF(Machine &m, u32 op) { return Run(m).groupF(op); }
bool handlerNone(Machine &, u32) { return false; }
using Handler = bool (*)(Machine &, u32);
template <u32 K> constexpr Handler handlerOf() { constexpr u32 g = K >> 6; if constexpr (g == 0) return handler0; else if constexpr (g == 6) return handler6; else if constexpr (g == 7) return handler7; else if constexpr (g == 10) return handlerNone; else if constexpr (g == 14) return handlerE; else if constexpr (g == 15) return handlerF; else return handler<g, K & 63>; }
template <size_t... K> constexpr std::array<Handler, sizeof...(K)> handlers(std::index_sequence<K...>) { return {{handlerOf<u32(K)>()...}}; }
constexpr auto Handlers = handlers(std::make_index_sequence<1024>{});
#undef FZ_IN
} // namespace
inline void Machine::step() {
  auto &c = cpu; if (c.recheck && !Run(*this).arbitrate()) { c.cycles += 8; return; }
  c.opPc = c.pc; const u32 op = fetch(c.pc); c.pc += 2; c.cycles += BusCycle;
  if (!Handlers[(op >> 6 & 0x3c0) | (op >> 3 & 0x3f)](*this, op)) { ++c.illegal; Run(*this).exception(op >> 12 == 10 ? 10 : op >> 12 == 15 ? 11 : 4, c.opPc, false); }
}
