#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// Fizmo's effects chip, Ensoniq's ESP2 (ES5511): the arithmetic of its three units, used by the interpreter (vault_fizmo_esp.cpp) and by the
// translated programs (vault_fizmo_effects.cpp). After Gizmo (MIT, see vault_fizmo_core.hpp), written from Ensoniq's programmer's specification.
#include "vault_fizmo_core.hpp"
#include <algorithm>
namespace amalthea::fizmo::esp {
constexpr i32 M24 = 0xffffff, Max24 = 0x7fffff, Min24 = -0x800000;
#define ESP_IN [[gnu::always_inline]] inline
ESP_IN i32 sx24(i32 v) { return i32(u32(v) << 8) >> 8; }
ESP_IN i64 sx52(i64 v) { return i64(u64(v) << 12) >> 12; }
ESP_IN i32 sat24(i32 v) { return std::clamp(v, Min24, Max24); }
ESP_IN i64 sat48(i64 v) { return std::clamp(v, -(i64(1) << 47), (i64(1) << 47) - 1); }
ESP_IN i64 shifted(i64 v, int by) { return by >= 0 ? i64(u64(v) << by) : v >> -by; }
// multiplier and accumulator: the sum, and what comes out after its shift; false: there is no such operation
ESP_IN bool multiply(u8 code, int by, i32 d, i32 e, i64 mac, i64 macp, i64 &sum, i64 &out) {
  i64 p = (i64(d) * i64(e)) * 2; if (code & 1) p = -p;
  switch (code >> 2) {
    case 0: sum = sx52(p); break; case 1: sum = sx52(macp + p); break; case 2: sum = sx52(mac + p); break;
    case 5: sum = sx52(sx52(shifted(macp, by)) + p); out = sat48(sum); return true;
    case 6: sum = sx52(sx52(shifted(mac, by)) + p); out = sat48(sum); return true;
    default: return false;
  }
  out = sat48(shifted(sum, by)); return true;
}
ESP_IN i64 preload(i64 macp, u16 reg, i32 v) {
  const i64 hi = i64(u64(i64(v)) << 24);
  switch (reg) { case Esp::Mach: return hi | (macp & M24); case Esp::MacpHc: return hi; case Esp::Macl: return (macp & ~i64(M24)) | (v & M24); default: return v; }
}
// memory outside: 64 K words for delays at $600000, the busses from the wave chip at $C00000
ESP_IN u32 address(const i32 *r, u16 base, u32 plus, i32 offset) {
  auto u = [&](u16 a) { return u32(r[a] & M24); }; const u32 at = u32(offset & M24) + u(base) + plus;
  return (at > u(u16(base - 2)) ? at - (u(u16(base - 1)) + 1) : at) & u32(M24);
}
ESP_IN i32 external(const Esp &e, u32 a) { return a >> 16 == 0x60 ? e.dram[a & 0xffff] : a >> 16 == 0xc0 ? e.mix[a & 31] : 0; }
ESP_IN void store(Esp &e, u32 a, i32 v) { if (a >> 16 == 0x60) e.dram[a & 0xffff] = v; else if (a >> 16 == 0xc0) e.mix[a & 31] = v; }
ESP_IN i32 rounded(i32 v, i32 conf) { switch (conf >> 11 & 3) { case 1: return (v < 0 ? v + 0x100 : v) & ~0xff; case 3: return v + (v < 0); default: return v; } }
// the ALU: its result, and the condition codes
ESP_IN i32 compute(u8 op, i32 a, i32 b, u16 &ccr, i32 shift) {
  const u16 old = ccr; auto bit = [](bool on, u32 f) { return on ? f : 0u; }; auto uns = [](i32 v) { return u32(v) & u32(M24); };
  const u32 sign = bit(a < 0, Esp::Fna) | bit(b < 0, Esp::Fnb), carry = old & Esp::Fc ? 1 : 0;
  auto nz = [&](i32 r) { return bit(r < 0, Esp::Fn) | bit(r == 0, Esp::Fz); }; auto vlt = [&](i32 s) { return bit(s != sx24(s), Esp::Fv) | bit(s < 0, Esp::Flt); }; auto cy = [&](bool c) { return bit(c, Esp::Fc); };
  auto amount = [](i32 v) { return std::clamp(i32(u32(v) << 27) >> 27, -8, 8); };
  switch (op) {
    case 0x00: case 0x01: case 0x02: { const u32 ci = op == 2 ? carry : 0; const i32 s = a + b + i32(ci), r = op == 1 ? sx24(s) : sat24(s); ccr = u16(sign | nz(r) | vlt(s) | cy(uns(a) + uns(b) + ci > u32(M24))); return r; }
    case 0x03: case 0x04: case 0x05: case 0x1a: {
      const i32 x = op == 0x1a ? a : b, y = op == 0x1a ? b : a; const u32 bi = op == 5 ? carry : 0; const i32 s = x - y - i32(bi), r = op == 4 ? sx24(s) : sat24(s);
      ccr = u16(sign | nz(r) | vlt(s) | cy(uns(x) < uns(y) + bi)); return r;
    }
    case 0x06: case 0x07: case 0x17: {
      const i32 s = a - b; const bool least = op == 0x17 ? !(old & Esp::Fna) : op == 7; const i32 r = least ? std::min(a, b) : std::max(a, b);
      ccr = u16((op == 0x17 ? u32(old & (Esp::Fna | Esp::Fnb)) : sign) | vlt(s) | cy(uns(a) < uns(b)) | bit(s == 0, Esp::Fz) | bit(r < 0, Esp::Fn)); return r;
    }
    case 0x08: case 0x09: case 0x0a: { const i32 r = op == 8 ? a & b : op == 9 ? a | b : a ^ b; ccr = u16((old & (Esp::Fc | Esp::Fv | Esp::Flt)) | sign | nz(r)); return r; }
    case 0x0c: { const i32 s = a - b, r = b < 0 ? sat24(s) : b; ccr = u16((old & Esp::Fc) | sign | nz(r) | (b < 0 ? vlt(s) : 0)); return r; }
    case 0x0d: { const i32 s = a + b, r = s >> 1; ccr = u16((old & (Esp::Fc | Esp::Flt)) | sign | nz(r) | (vlt(s) & Esp::Fv)); return r; }
    case 0x0e: { const i32 s = b - a, t = sat24(s), r = t < 0 ? ~t : t; ccr = u16(sign | bit(sx24(s) < 0, Esp::Fn) | (nz(r) & Esp::Fz) | vlt(s) | cy(uns(b) < uns(a))); return r; }
    case 0x0f: case 0x11: {
      const bool twice = op == 0x11; const int n = amount(twice ? shift : a); const i64 wide = i64(u64(i64(b)) << 24) | (twice ? i64(uns(a)) : 0), w = shifted(wide, n), out = sat48(w); const i32 r = i32(out >> 24);
      const bool c = n == 0 ? b < 0 : n > 0 ? b >> (24 - n) & 1 : b >> (-n - 1) & 1; ccr = u16((old & Esp::Flt) | sign | nz(r) | cy(c) | bit(out != w, Esp::Fv)); return r;
    }
    case 0x10: case 0x12: case 0x13: case 0x14: {
      const bool twice = op != 0x10, high = op == 0x10 || op == 0x13; const int n = amount(twice ? shift : a); i64 wide = i64(u64(uns(b)) << 24 | (twice ? uns(a) : 0)); if (op == 0x12) wide = i64(u64(wide) << 16) >> 16;
      const i64 w = shifted(wide, n); i32 r = sx24(i32(high ? w >> 24 : w)); const i32 src = high ? b : a; const bool c = n == 0 ? !high && (b & 1) : n > 0 ? src >> (24 - n) & 1 : src >> (-n - 1) & 1;
      if (op == 0x12 && (old & Esp::Fv)) r = old & Esp::Fn ? 0 : -1;
      ccr = u16((old & (Esp::Fv | Esp::Flt)) | sign | nz(r) | cy(c)); return r;
    }
    case 0x15: case 0x16: {
      u32 v = uns(b), q = 0; for (int i = 0; i < 24; ++i) q |= (v >> i & 1) << (23 - i);
      if (op == 0x16) q = (q >> 1 & 0x555555) | (q << 1 & 0xaaaaaa);
      const i32 r = sx24(i32(q)); ccr = u16((old & (Esp::Fc | Esp::Fv | Esp::Flt)) | sign | nz(r)); return r;
    }
    default: return b;   // (moving changes no condition)
  }
}
} // namespace amalthea::fizmo::esp
