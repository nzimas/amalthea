// SPDX-License-Identifier: GPL-3.0-or-later AND BSD-3-Clause
// The JD-990's sample player, filters, effects chips and board. docs/JD-990.md.
// After sound-carcass, https://github.com/superctr/sound-carcass, commit c8d5a4a, of which this and vault_jd990_cpu.cpp keep the arithmetic:
//   Copyright (c) 2026, Ian Karlsson. All rights reserved.
//   Redistribution and use in source and binary forms, with or without modification, are permitted provided that the following conditions are met:
//   1. Redistributions of source code must retain the above copyright notice, this list of conditions and the following disclaimer.
//   2. Redistributions in binary form must reproduce the above copyright notice, this list of conditions and the following disclaimer in the
//      documentation and/or other materials provided with the distribution.
//   3. Neither the name of the copyright holder nor the names of its contributors may be used to endorse or promote products derived from this
//      software without specific prior written permission.
//   THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED
//   TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR
//   CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
//   PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
//   LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
//   SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
#include "vault_jd990_core.hpp"
#include <algorithm>
#include <cmath>
namespace amalthea::jd990 {
namespace {
constexpr u32 WaveBytes = 0x600000;
// ---- the sample player's interpolation: three weights on the differences between samples, at 128 places
struct Weights { i16 w[128][3]; Weights() {
  const double pi = 3.14159265358979323846; const auto h = [&](double x) { x = std::fabs(x); if (x >= 2) return 0.0; const double u = pi * x / 2; return (x == 0 ? 1.0 : std::sin(u) / u) * (0.4668 + 0.4832 * std::cos(u) + 0.05 * std::cos(pi * x)); };
  const double one = h(0) + 2 * h(1); for (int p = 0; p < 128; ++p) { const double t = p / 128.0, a[4] = {h(1 + t), h(t), h(1 - t), h(2 - t)}; for (int j = 0; j < 3; ++j) { double sum = 0; for (int k = j + 1; k < 4; ++k) sum += a[k]; w[p][j] = i16(std::floor(4096.0 * sum / one)); } } } };
const Weights weights;
struct Cell { i32 mantissa; int exponent; };
inline Cell cell(const u8 *wave, u32 a) {
  if (a >= WaveBytes) return {0, 15}; const u8 e = wave[(a & 0xf00000) | (a & 0xfffff) >> 5]; const int x = a & 16 ? e >> 4 : e & 15; return {x > 10 ? 0 : i8(wave[a]), x};
}
inline u32 pairAt(const Ep::Voice &v, int high) { return u32(v.reg[0x1d] >> 4 & 15) << 20 | u32(v.reg[size_t(high + 1)]) << 4 | v.reg[size_t(high)] >> 12; }
inline bool forward(const Ep::Voice &v, const u8 *wave, u32 &a, bool &back, Cell &c, u32 end, u32 loop) {
  if (back && a <= loop) back = false;
  if (back) { a = (a - 1) & 0xffffff; c = cell(wave, a); return false; }
  c = cell(wave, a); a = (a + 1) & 0xffffff; if (a <= end) return false; if (v.reg[0x1d] & 4) back = true; else a = loop; return true;
}
}
std::vector<u8> waveOrder(const std::vector<u8> &in) {   // the lines of the wave chips are crossed on the board: 19 of address, 8 of data
  static constexpr u8 line[19] = {2, 0, 3, 4, 1, 9, 13, 10, 18, 17, 6, 15, 11, 16, 8, 5, 12, 7, 14}, bit[8] = {2, 0, 4, 5, 7, 6, 3, 1};
  u8 data[256]; for (int v = 0; v < 256; ++v) { int d = 0; for (int b = 0; b < 8; ++b) if (v >> bit[b] & 1) d |= 1 << b; data[v] = u8(d); }
  std::vector<u32> low(1024), high(512); for (u32 v = 0; v < 1024; ++v) for (int b = 0; b < 10; ++b) if (v >> b & 1) low[v] |= 1u << line[b]; for (u32 v = 0; v < 512; ++v) for (int b = 0; b < 9; ++b) if (v >> b & 1) high[v] |= 1u << line[10 + b];
  std::vector<u8> out(in.size()); for (size_t i = 0; i < in.size(); ++i) out[i] = data[in[(i & ~size_t(0x7ffff)) | low[i & 1023] | high[i >> 10 & 511]]]; return out;
}

// ---- the sample player
void Ep::reset() { reg = {}; voice = {}; keys = pending = 0; out = {}; bend.fill(65536); born = made = {}; makes = 0; }
u16 Ep::peek(int w) const { w &= 63; if (w == 2) { const u32 a = (u32(reg[0x1f]) << 16 | reg[0x1e]) >> 8; return a < WaveBytes ? wave[a] : 0xff; } return w == 4 && pending ? u16(__builtin_ctz(pending)) : 0; }
u16 Ep::read(int w) { const u16 d = peek(w); if ((w & 63) == 4 && pending) pending &= ~(1u << d); return d; }
void Ep::write(int w, u16 d) {
  w &= 63; switch (w) {
    case 0x1e: case 0x1f: case 0x3e: case 0: case 1: case 0x2f: reg[size_t(w)] = d; return;
    case 0x0e: case 0x0f: { reg[size_t(w)] = d; const u32 now = u32(reg[0x0f]) << 16 | reg[0x0e], rising = now & ~keys; keys = now;
      for (int n = 0; n < Channels; ++n) { Voice &v = voice[size_t(n)]; if (rising >> n & 1) { ++born[size_t(n)]; v.address = pairAt(v, 0x0c); v.phase = u16((v.reg[0x0c] & 0xfff) << 4); v.predictor = 0; v.backward = v.wrapped = false; v.running = true; pending &= ~(1u << n); } else if (!(now >> n & 1)) v.running = false; } return; }
    case 0x0c: made[reg[0x3e] & 31] = ++makes; [[fallthrough]];
    default: voice[reg[0x3e] & 31].reg[size_t(w)] = d; }
}
void Ep::restart(int n, u16 high, u16 low) { Voice &v = voice[size_t(n)]; v.address = u32(v.reg[0x1d] >> 4 & 15) << 20 | u32(low) << 4 | high >> 12; v.phase = u16((high & 0xfff) << 4); v.predictor = 0; v.backward = false; }
i32 Ep::play(Voice &v, int n) {
  const u16 gate = v.reg[0x19]; const u32 end = pairAt(v, 8), loop = pairAt(v, 0x0a); u32 a = v.address; bool back = v.backward; const i16 *w = weights.w[v.phase >> 9]; Cell c; i32 sum = 4 * v.predictor;
  for (int i = 0; i < 3; ++i) { forward(v, wave, a, back, c, end, loop); if (c.exponent <= 10) sum += ((w[i] * c.mantissa) & ~3) >> (10 - c.exponent); }
  const i32 sample = i32(u32((sum * (gate >> 12 & 3)) >> 3) << 12) >> 12; const u32 phase = u32(v.phase) + u32(u64(u32(v.reg[0x17]) << 2) * bend[size_t(n)] >> 16); v.phase = u16(phase);
  for (u32 k = phase >> 16; k; --k) { if (forward(v, wave, v.address, v.backward, c, end, loop) && !v.wrapped) { v.wrapped = true; pending |= 1u << n; } v.predictor = std::clamp(v.predictor + i32(u32(c.mantissa) << c.exponent), -0x10000, 0xffff); }
  return sample;
}
void Ep::run() { for (int n = 0; n < Channels; ++n) { Voice &v = voice[size_t(n)]; out[size_t(n)] = v.running && v.reg[0x19] & 0x8000 ? play(v, n) : 0; } }

// ---- the filters and amplifiers
namespace {
constexpr i32 Full = 1 << 28;
inline i64 round(i64 v, int bits) { return (v + (i64(1) << (bits - 1)) - (v < 0)) >> bits; }
inline i32 full(i64 v) { return v < -i64(Full) ? -Full : v > Full ? Full : i32(v); }
inline i32 amplify(const Tvf::Voice &v, i64 s) { return full(round(s * v.amplitude.value, 28)); }
inline i32 filter(Tvf::Voice &v, i64 s) {
  const i32 f = v.cutoff.value, low = full(v.low + round(i64(f) * v.band, 28)), high = full(s - low - round(i64(v.reg[4]) * v.band, 12)); v.low = low; v.band = full(v.band + round(i64(f) * high, 28));
  switch (v.reg[5] >> 9 & 3) { case 1: return high; case 2: return v.band; default: return low; }
}
inline bool keeps(int sum, int n) { switch (sum) { case 0: return false; case 1: return n & 1; case 2: return n & 3; case 3: return n & 7; case 4: return n != 0; default: return true; } }
inline bool emits(int sum, int n) { switch (sum) { case 0: return true; case 1: return n & 1; case 2: return (n & 3) == 3; case 3: return (n & 7) == 7; case 4: return n == Channels - 1; default: return false; } }
}
void Tvf::Ramp::step() { const i64 p = i64(++elapsed) * rate; if (p >> shift) { value = target; rate = 0; } else { const i64 d = i64(target - start) * p; value = i32(start + ((d + (d >> 63 & ((i64(1) << shift) - 1))) >> shift)); } }
void Tvf::Ramp::jump(u16 d) { target = value = i32(d) << 14; rate = 0; }
void Tvf::Ramp::set(u16 d, u16 command) { static constexpr i32 M[4] = {16, 13, 11, 9}; target = i32(d) << 14; start = value; elapsed = 0; switch (command & 31) { case 0: rate = 128; shift = 7; break; case 31: rate = 1; shift = 11; break; default: rate = M[command & 3]; shift = 7 + (command >> 2 & 7); } if (value == target) rate = 0; }
void Tvf::reset() { reg = {}; voice = {}; result = bus = 0; readback = 0; out = {}; }
void Tvf::write(int w, u16 d) {
  w &= 63; if (w >= 8 && w <= 12) { reg[size_t(w)] = d; return; }
  if (w >= 0x20) { reg[size_t(w)] = d; const Voice &v = voice[d & 31]; if (w < 0x30) { if ((w >> 1 & 3) == 2) readback = u32(v.reg[4] & 0xff) << 8 | (v.reg[5] >> 8 & 6) | u32(v.reg[4] >> 8 & 31) << 16; return; }
    switch (w >> 1 & 7) { case 0: readback = u32(v.cutoff.value) >> 10; break; case 1: readback = u32(v.amplitude.value) >> 10; break; case 4: readback = u32(v.cutoff.target) >> 10; break; case 5: readback = u32(v.amplitude.target) >> 10; break; case 6: case 7: readback = 0xfffff; break; default: break; } return; }
  Voice &v = voice[reg[0x20] & 31]; v.reg[size_t(w)] = d;
  switch (w) { case 0: case 1: case 2: case 3: case 6: case 7: case 0x13: v.low = v.band = 0; break; case 0x12: v.low = v.band = 0; v.amplitude.jump(d); break; case 0x10: v.cutoff.jump(d); break;
    case 0x18: d & 0x8000 ? v.cutoff.jump(d & 0x7fff) : v.cutoff.set(d, reg[12]); break; case 0x1a: d & 0x8000 ? v.amplitude.jump(d & 0x7fff) : v.amplitude.set(d, reg[12]); break; default: break; }
}
void Tvf::pair(int n, i32 first, i32 second) {
  Voice &a = voice[size_t(n)], &b = voice[size_t(n + 1)]; a.cutoff.go(); a.amplitude.go(); b.cutoff.go(); b.amplitude.go(); const i32 before = result; const bool dry = a.reg[5] >> 8 & 1; const int form = a.reg[5] >> 11 & 3, sum = reg[11] & 7; i32 ra = 0, rb;
  switch (form) {
    case 1: rb = amplify(b, filter(b, filter(a, i64(first) + second))); break;
    case 2: rb = amplify(b, filter(b, filter(a, round(8 * i64(amplify(a, first)) * second, 28) + (dry ? second : 0)))); break;
    case 3: { const i32 s = filter(b, second); rb = amplify(b, round(8 * i64(amplify(a, filter(a, first))) * s, 28) + (dry ? s : 0)); break; }
    default: ra = amplify(a, filter(a, first)); if (keeps(sum, n)) ra = full(i64(ra) + before); rb = amplify(b, filter(b, second)); }
  rb = full(i64(rb) + (form == 0 ? (keeps(sum, n + 1) ? ra : 0) : (sum == 0 ? n == 0 : keeps(sum, n)) ? before : 0)); result = rb;
  if (form == 0 && emits(sum, n)) bus = ra; out[size_t(n)] = bus; if (emits(sum, n + 1)) bus = rb; out[size_t(n + 1)] = bus;
}
void Tvf::run(const std::array<i32, Channels> &in) { const int last = reg[10] & 31; const auto scaled = [](i32 v) { return std::clamp(v, -0x20000, 0x20000) * 2048; }; for (int n = 0; n < Channels; n += 2) if (n <= last) pair(n, scaled(in[size_t(n)]), scaled(in[size_t(n + 1)])); else out[size_t(n)] = out[size_t(n + 1)] = 0; }

// ---- an effects chip
namespace {
inline i32 narrow(i32 v) { return i32(u32(v) << 8) >> 8; }
inline i32 wrap(i64 v) { return i32(u32(v) << 2) >> 2; }
inline i32 clamp24(i32 v) { return std::clamp(v, -0x800000, 0x7fffff); }
}
void Csp::init(int c, u32 words, int bits) { chip = c; eram.assign(words, 0); wordMask = i32(~0u << (24 - bits)); program = {}; coefficient = {}; iram = {}; reset(); }
void Csp::reset() {
  std::memset(hist, 0, sizeof hist); multiplier[0] = multiplier[1] = 0; tap = tapLatch = eramRead = eramWrite = eramData = 0; gateOpen = gateNegative = 0; fader = 0x7ff; faderFactor = 0x7ff << 4; parallelAt = 0; at = 0; eramAt = 0; serialIn = {}; serialOut = {}; parallel.fill(-0x800000);
  config = staged = hostRead = readback = 0; enable = 0; loadWritten = jumps = false; live = {}; empty = false; jumpTo = -1; address = {}; changed = ~u64(0); kind.fill(-1); for (int n = 0; n < 1024; ++n) touched(n, true);
}
void Csp::touched(int n, bool structure) {
  if (structure) { scan = true; for (int s = std::max(0, n - 5); s < n; ++s) { u32 a = 0; for (int k = 1; k <= 5 && s + k < 1024; ++k) a |= (program[size_t(s + k)] >> 20 & 15) << (4 * (k - 1)); address[size_t(s)] = a & 0x3ffff; } }
  const CspParts &p = cspParts[chip]; for (int i = 0; i < p.count; ++i) if (n >= p.part[i].from - (structure ? CspLead : 0) && n < p.part[i].to) changed |= u64(1) << i;
}
u8 Csp::read(u32 o) const { o &= 0x3fff; return o == 0 ? (enable & 0x80) && !fader : o <= 3 ? u8(hostRead >> ((3 - o) * 8)) : 0; }
void Csp::write(u32 o, u8 d) {
  o &= 0x3fff;
  if (o < 0x800) { const size_t n = o >> 1; const int sh = o & 1 ? 0 : 8; const i16 v = i16((u16(coefficient[n]) & ~(0xff << sh)) | d << sh); const bool was = live[n]; live[n] = !loading() && (was || v != coefficient[n]); if (loading() && was) loadWritten = true; if (v == coefficient[n]) return; coefficient[n] = v; scan |= empty; if (loading()) loadWritten = true;
    const CspParts &p = cspParts[chip]; for (int i = 0; i < p.count; ++i) if (int(n) >= p.part[i].from && int(n) < p.part[i].to) { const int k = int(n) - p.part[i].from; if (!(p.part[i].free[k >> 5] >> (k & 31) & 1)) changed |= u64(1) << i; } }
  else if (o >= 0x805 && o <= 0x807) { const u32 sh = (o - 0x805) * 8; staged = (staged & ~(0xffu << sh)) | u32(d) << sh; if (o == 0x807) config = staged; }
  else if (o == 0x80b) enable = d;
  else if (o >= 0x1000 && o < 0x2000 && o & 3) { const size_t n = (o - 0x1000) >> 2; const u32 sh = (3 - (o & 3)) * 8, before = program[n], v = (before & ~(0xffu << sh)) | u32(d) << sh; if (v == before) return; program[n] = v; if (loading()) loadWritten = true; const bool address = !((v ^ before) & 0xfffff) && !(v & 0x80000);
    if (address) { for (int s = std::max(0, int(n) - 5); s < int(n); ++s) { const int k = 4 * (int(n) - s - 1); this->address[size_t(s)] = ((this->address[size_t(s)] & ~(15u << k)) | (v >> 20 & 15) << k) & 0x3ffff; } } else touched(int(n), true); }
  else if (o >= 0x2000 && o < 0x2800) hostRead = u16(coefficient[(o - 0x2000) >> 1]); else if (o >= 0x2800 && o < 0x3000) hostRead = readback; else if (o >= 0x3000) hostRead = program[(o - 0x3000) >> 2];
}
i32 Csp::factor(int n) const {
  const i32 co = coefficient[size_t(n)], mu = multiplier[co & 1]; switch (co & 7) { case 0: return co; case 1: return faderFactor; case 2: case 3: { const i32 f = 0x8000 + (~(mu < 0 ? ~mu : mu) >> 8) + (mu < 0); return mu < 0 ? -f : f; } case 4: case 5: return ~(mu >> 8); default: return mu >> 8; }
}
void Csp::slot(int pc) {
  const u32 w = program[size_t(pc)]; i32 *const m = &iram[at]; const int o = w & 511, st = w >> 9 & 7, op = w >> 12 & 15; static constexpr u8 Shift[4] = {15, 14, 13, 11}; const i32 co = coefficient[size_t(pc)];
  const auto starts = [&](int k) { return pc >= k && program[size_t(pc - k)] & 0x80000; }; const auto writes = [&](int k) { return (program[size_t(pc - k)] >> 22 & 3) == 1; };
  if (starts(5)) tapLatch = tap; if (starts(8)) eramData = eramWrite; const bool wr = starts(10) && writes(10);
  if (starts(9) && !writes(9)) { const u32 a = where(pc - 9); if (wr) eram[a] = eramData & wordMask; eramRead = eram[a]; } else if (wr) eram[where(pc - 10)] = eramData & wordMask;
  const bool sat = st == 3 || st >= 6; i32 operand = 0, stored = 0; bool has = false; const auto value = [&](int s, bool saturate) { return saturate ? clamp24(hist[s][2]) : narrow(hist[s][2]); };
  if (st == 0) operand = m[o]; else if (st == 1) { operand = parallel[parallelAt]; parallelAt = (parallelAt + 1) & 31; m[o] = operand; } else if (st >= 4) { operand = stored = value(st & 1, sat); m[o] = operand; has = true; }
  else {
    const int s = (o >= 0x178 && o <= 0x17f) || (o >= 0x188 && o <= 0x18f) || (o >= 0x1d0 && o <= 0x1ef); stored = value(s, sat); has = true; operand = stored;
    if (o >= 0x180 && o <= 0x18f) switch (o & 7) { case 2: readback = hostRead = u32(stored) & 0xffffff; break; case 3: eramWrite = stored; break; case 5: tap = (hist[s][2] & ~0xffffff) | (stored & 0xffffff); multiplier[0] = (stored & 0x3ff) << 13; multiplier[1] = stored; break; case 6: multiplier[0] = stored; break; case 7: multiplier[1] = stored; break; default: break; }
    else if (o >= 0x1b0 && o <= 0x1ef) serialOut[size_t((o - 0x1b0) & 31)] = stored;
    if (o < 0x170) operand = m[o]; else if (o >= 0x190 && o <= 0x1af) operand = serialIn[size_t(o - 0x190)]; else if (o >= 0x1f0) m[o] = operand = eramRead;
    const int t = o >= 0x172 && o < 0x178 ? 0 : o >= 0x17a && o < 0x180 ? 1 : -1;
    if (t >= 0) { const i32 raw = hist[t][2], v = sat ? raw : narrow(raw); bool go; switch (o - (t ? 0x17a : 0x172)) { case 0: go = true; break; case 1: go = v > 0; break; case 2: go = raw != clamp24(raw); if (sat) operand = narrow(raw); break; case 3: go = v < 0; break; case 4: go = v == 0; break; default: go = v >= 0; } if (go) jumpTo = co & 0x3ff; }
  }
  if (o == 1) operand = 0x8000; else if (o == 2) operand = 0x400000;
  if (has && gateOpen & 4) gateNegative = u16((gateNegative & ~4) | (stored < 0 ? 4 : 0));
  const bool blank = (gateNegative ^ 0x0c) & gateOpen & 0xfc, abs = op == 4 || op == 5 || op == 8 || op == 9, neg = op == 6 || op == 7; i64 p;
  const i64 f = op >= 12 ? factor(pc) : co;
  if (blank) p = abs ? i64(operand >> 31) : neg ? i64(operand >> 31) ^ 0x3fffffffff : 0;
  else { p = operand * f; if (abs) { if ((operand ^ f) < 0) p = ~p; } else if (neg) p = p ? (p < 0 ? p : ~p) & 0x3fffffffff : i64((operand ^ f) >> 63) ^ 0x3fffffffff; }
  p >>= Shift[w >> 16 & 3] + (op == 10 || op == 11 ? 15 : 0); const int d = op == 1 || op == 3 || op == 11 || op == 13 || op == 15; const bool fresh = op == 2 || op == 3 || op == 4 || op == 6 || op == 8 || op == 12 || op == 13; const i32 r = wrap((fresh ? 0 : hist[d][0]) + p); const bool opens = op == 4 || op == 5;
  gateOpen = u16((gateOpen << 1 | opens) & 0xff); gateNegative = u16((gateNegative << 1 | (opens && r < 0)) & 0xff);
  for (auto &h : hist) { h[2] = h[1]; h[1] = h[0]; } hist[d][0] = r;
}
void Csp::interpret(int from, int to) { for (int pc = from; pc < to; ++pc) slot(pc); }
void Csp::leap() { int fetch[2] = {1, 2}, pc = 0; for (int n = 0; n < CspWords && pc < 1024; ++n) { jumpTo = -1; slot(pc); const int next = jumpTo >= 0 ? jumpTo : fetch[1] + 1; pc = fetch[0]; fetch[0] = fetch[1]; fetch[1] = std::min(next, 1024); } jumpTo = -1; }
void Csp::match(int n) {
  const CspPart &p = cspParts[chip].part[n]; kind[size_t(n)] = -1;
  for (int k = 0; k < p.kinds; ++k) { const CspKind &c = p.kind[k]; bool same = true;
    for (int i = -CspLead; same && i < 0; ++i) { const int at = p.from + i; const u32 w = at < 0 ? 0 : program[size_t(at)]; same = (w & 0x80000 ? w & 0xc80000 : 0) == c.words[i + CspLead]; }
    for (int i = 0; same && i < p.to - p.from; ++i) { const u32 w = program[size_t(p.from + i)]; same = (w & 0x80000 ? w & 0xcfffff : w & 0xfffff) == c.words[i + CspLead] && (p.free[i >> 5] >> (i & 31) & 1 || coefficient[size_t(p.from + i)] == c.coefficients[i]); }
    if (same) { kind[size_t(n)] = i8(k); return; } }
}
void Csp::run() {
  const bool written = loadWritten; loadWritten = false; if (stopped()) return; fader = std::clamp(fader + (enable & 0x7f) - (enable & 0x80), 0, 0x7ff); faderFactor = fader << 4; if (loading() && written) { serialOut = {}; return; }
  if (scan) { scan = jumps = false; empty = true; for (int n = 0; n < CspWords; ++n) { if (program[size_t(n)] || coefficient[size_t(n)]) empty = false; const u32 w = program[size_t(n)], s = w >> 9 & 7, o = w & 511; if ((s == 2 || s == 3) && ((o >= 0x172 && o < 0x178) || (o >= 0x17a && o < 0x180))) jumps = true; } }
  if (changed) { for (int i = 0; i < cspParts[chip].count; ++i) if (changed >> i & 1) match(i); changed = 0; }
  if (empty && !gateOpen) { for (auto &h : hist) h[1] = h[2] = h[0]; } else if (jumps) leap(); else if (!translated) interpret(0, CspWords); else { const CspParts &p = cspParts[chip]; int at = 0; for (int i = 0; i < p.count; ++i) { const CspPart &q = p.part[i]; const int k = kind[size_t(i)]; k < 0 || gateOpen ? interpret(q.from, q.to) : q.kind[k].run(*this); at = q.to; } if (at < CspWords) interpret(at, CspWords); }
  if (loading()) serialOut = {}; if (at) iram[size_t(at - 1)] = iram[size_t(at - 1 + 512)]; else std::copy_n(&iram[0], 511, &iram[512]); at = (at - 1) & 511; eramAt = (eramAt - 1) & 0x3ffff; parallelAt = 0;
}

// ---- the board
Board::Board(std::shared_ptr<const Roms> r) : roms(std::move(r)) { ram = {}; csp[0].init(0, 0x20000, 24); csp[1].init(1, 0x40000, 18); isp.keys = {}; map(); reset(); }
Board::Board(const Board &o) : baud(o.baud), cpu(o.cpu), ep(o.ep), tvf(o.tvf), csp{o.csp[0], o.csp[1]}, isp(o.isp), ram(o.ram), frames(o.frames), roms(o.roms), queue(o.queue), head(o.head), credit(o.credit), fraction(o.fraction), over(o.over), ctrl5(o.ctrl5), line(o.line) { map(); }
Board &Board::operator=(const Board &o) { baud = o.baud; cpu = o.cpu; ep = o.ep; tvf = o.tvf; csp[0] = o.csp[0]; csp[1] = o.csp[1]; isp = o.isp; ram = o.ram; frames = o.frames; roms = o.roms; queue = o.queue; head = o.head; credit = o.credit; fraction = o.fraction; over = o.over; ctrl5 = o.ctrl5; line = o.line; map(); return *this; }
void Board::map() {
  cpu.bus = this; ep.wave = roms->wave.data(); for (u32 p = 0; p < 256; ++p) { cpu.rd[p] = nullptr; cpu.wr[p] = nullptr; const u32 a = p << 12;
    if (a < 0x8000 || (a >= 0x10000 && a < 0x80000)) cpu.rd[p] = roms->program.data(); else if (a < 0xf000) cpu.rd[p] = cpu.wr[p] = ram.data(); else if (a >= 0x80000 && a < 0x90000) cpu.rd[p] = cpu.wr[p] = ram.data() - 0x80000; else if (a >= 0xe8000 && a < 0xf0000) cpu.rd[p] = cpu.wr[p] = ram.data() - 0xe0000; }
}
void Board::reset() {
  fraction = 0; over = 0; ctrl5 = line = false; frames = 0; queue.clear(); head = 0; credit = 0; ep.reset(); tvf.reset(); csp[0].reset(); csp[1].reset(); const auto keys = isp.keys; isp = {}; isp.keys = keys; cpu.lines = 0; cpu.cycles = 0; cpu.ram = {}; cpu.pc = 0; std::memset(cpu.r, 0, sizeof cpu.r); cpu.reset();
}
void Board::midi(const u8 *d, int n) { if (head == queue.size()) { queue.clear(); head = 0; } queue.insert(queue.end(), d, d + n); }
void Board::lineOf() { const bool now = ep.pending != 0; if (now != line) { line = now; cpu.irq0(now); } }
void Board::deliver() {
  constexpr u32 Byte = 10 * Rate;
  if (credit < Byte) credit += baud; while (head < queue.size() && credit >= Byte) { if (!cpu.rxFree()) break; cpu.receive(queue[head++]); credit -= Byte; }
}
void Board::control() { deliver(); ispFrame(); fraction += 10000000; const i32 n = i32(fraction / Rate) - over; fraction %= Rate; if (n > 0) over = cpu.run(n) - n; else over = -n; ++frames; }
void Board::frame(i32 *left, i32 *right) {
  ep.run(); lineOf(); tvf.run(ep.out); for (size_t n = 0; n < 24; ++n) csp[0].parallel[(n + 4) % 24] = i32(float(tvf.out[n]) * 0.015625f);
  csp[0].run(); csp[1].serialIn = csp[0].serialOut; csp[1].run(); *left = csp[1].serialOut[4] & ~0x3f; *right = csp[1].serialOut[7] & ~0x3f; control();
}
u16 Board::busRead(u32 a, bool word) {
  const auto both = [&](u16 v) { return word ? v : u16(a & 1 ? v & 0xff : v >> 8); }; if (a >= 0xf000 && a < 0x10000) return word ? ram16(a) : ram[a];
  if (a >= 0xe0000 && a < 0xe0080) { const u16 v = both(ep.read(int(a >> 1 & 63))); lineOf(); return v; } if (a >= 0xe4000 && a < 0xe4080) return both(tvf.read(int(a >> 1 & 63)));
  if (a >= 0xf0000 && a < 0xf8000 && !ctrl5) { const Csp &c = csp[a >= 0xf4000]; return word ? u16(c.read(a) << 8 | c.read(a + 1)) : c.read(a); } if (a == 0xfa002) return word ? 0x4000 : 0x40; return 0;
}
void Board::busWrite(u32 a, u16 d, bool word) {
  if (a >= 0xf000 && a < 0x10000) { if (word) { ram[a] = u8(d >> 8); ram[(a + 1) & 0xffff] = u8(d); } else ram[a] = u8(d); return; } const auto merge = [&](u16 was) { return word ? d : a & 1 ? u16((was & 0xff00) | (d & 0xff)) : u16((was & 0xff) | d << 8); }; const int w = int(a >> 1 & 63);
  if (a >= 0xe0000 && a < 0xe0080) { ep.write(w, merge(word ? 0 : ep.peek(w))); lineOf(); } else if (a >= 0xe4000 && a < 0xe4080) tvf.write(w, merge(tvf.read(w)));
  else if (a >= 0xf0000 && a < 0xf8000 && !ctrl5) { Csp &c = csp[a >= 0xf4000]; if (word) { c.write(a, u8(d >> 8)); c.write(a + 1, u8(d)); } else c.write(a, u8(d)); }
}
void Board::port6(u8 d) { const bool high = d & 1; ctrl5 = high; if (isp.scanHeld && !high) { cpu.ispPut(0x18, 1); isp.resume = 2; } isp.scanHeld = high; }
void Board::ispWrite(int o, u8 d) { if (o != 0x0c) return; isp.control = d; isp.sensing = !(d & 0x10); isp.senseTicks = 0; }
void Board::ispHeld(bool on) { isp.running = !on; isp.tickPhase = isp.fxmPhase = 0; }
void Board::fxm() {
  if (cpu.ispFlags() & 1) return; const u32 keyed = u32(cpu.ispData(0x36) << 8 | cpu.ispData(0x37)) << 16 | u32(cpu.ispData(0x34) << 8 | cpu.ispData(0x35));
  for (u32 v = 0; v < u32(Voices); ++v) { const u8 code = ram[0xfb78 + 2 * v]; if (!code || !(keyed >> v & 1) || ++isp.fxmCount[v] < code) continue; isp.fxmCount[v] = 0; isp.fxmSide[v] ^= 1; ep.voice[v].reg[0x17] = ram16((isp.fxmSide[v] ? 0xffa0 : 0xffd0) + 2 * v); }
}
void Board::ispTick() {
  cpu.ispRaise(9); if (++isp.songTick == 5) { isp.songTick = 0; if (cpu.ispEnabled() & 16) cpu.ispRaise(4); } if (ram[0x7e85]) cpu.ispRaise(0);
  if (++isp.lfoTick == 10) { isp.lfoTick = 0; for (u32 v = 0; v < u32(Voices); ++v) for (u32 t : {0xfbc0u, 0xfbf0u}) { const u32 a = t + 2 * v; const u16 p = ram16(a); const u32 s = (p & 0x7fffu) + ram16(a + 0x1e0); const u16 n = u16((s & 0x7fff) | (p & 0x8000) | (s >= 0x8000 ? 0x8000 : 0)); ram[a] = u8(n >> 8); ram[a + 1] = u8(n); } }
  if (isp.resume && !--isp.resume) cpu.ispPut(0x18, 0); const u8 c = isp.column; isp.column = (c + 1) & 7;
  if (const u8 k = isp.keys[c]; !isp.scanHeld && k != isp.scan[c]) { ram[0xff98u + c] = isp.scan[c]; isp.scan[c] = k; ram[0xff90u + c] = k; cpu.ispPut(0x0a, c); cpu.ispRaise(3); }
  if (isp.sensing) { ++isp.senseTicks; cpu.ispPut(8, u8(isp.senseTicks >> 1)); if (isp.senseTicks == 300) { isp.sensing = false; cpu.ispRaise(8); } }
}
void Board::ispFrame() {
  if (!isp.running) return;
  if (cpu.ispFlags() >> 14 & 1) { cpu.ispFlag(14, false); const u32 slaves = u32(cpu.ispData(0x32) << 8 | cpu.ispData(0x33)) << 16 | u32(cpu.ispData(0x30) << 8 | cpu.ispData(0x31)); for (u32 n = 0; n < cpu.ispData(0x0d) && n < 4; ++n) { const u32 a = 0xfba8 + 6 * n; const u16 v = ram16(a); if (v < Voices && slaves >> v & 1) ep.restart(v, ram16(a + 2), ram16(a + 4)); } }
  isp.fxmPhase += 10000; while (isp.fxmPhase >= u32(Rate)) { isp.fxmPhase -= u32(Rate); fxm(); } isp.tickPhase += 1000; while (isp.tickPhase >= u32(Rate)) { isp.tickPhase -= u32(Rate); ispTick(); }
}
}
