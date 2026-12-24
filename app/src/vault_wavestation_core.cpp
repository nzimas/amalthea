// SPDX-License-Identifier: GPL-3.0-or-later
// The Wavestation's board, its processor and its three chips. Where each fact comes from (proven, documented, inferred): docs/WAVESTATION.md.
#include "vault_wavestation_core.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
namespace wavestation {
#include "vault_wavestation_cpu.inc"

constexpr u32 Idle = 0xc17cfb;                          // the loop its program waits in: skipped to whatever comes next
constexpr float Room = .25f;                            // (the effects saturate at 1: the voices stay well below it)
constexpr u32 VoiceAt = 0xd94, VoiceEach = 0x130, FirstWave = 0x4982, WaveEach = 168;   // (its 32 voices in memory; the four waves of our patch)
constexpr u64 SerialByte = 3200, PanelEvery = 50000;
struct Board {
  std::shared_ptr<const Pack> pack; std::vector<u8> ram = std::vector<u8>(RamSize, 0); u8 io[256]{}; Cpu c; u64 now = 0;
  std::array<u8, 65536> wire{}; u32 head = 0, tail = 0; u64 wireAt = 0, sentAt = 0, timer = 0, second = 0, dma = 0, panelAt = 10000000;
  bool sending = false, tick = false, secondDue = false, dmaDue = false; u16 asked = 0;
  std::array<Tone, Voices> tone; Effects fx; u32 beat = 0;
  const s16 *word(u32 a) const {
    static const s16 none[4]{};
    if (a >= WaveAt && a + 3 < WaveAt + WaveWords) return pack->wave.data() + (a - WaveAt);
    if (a >= 0x100000 && a + 3 < 0x100000 + u32(pack->first.size())) return pack->first.data() + (a - 0x100000);
    return none;
  }
  int io16(int a) const { return io[a] << 8 | io[a + 1]; }

  // ---- memory
  u8 r8(u32 a) {
    a &= 0xffffff;
    if (a >= 0xc00000 && a < 0xc80000) return pack->rom[a - 0xc00000];
    if (a < RamSize) return ram[a];
    if (a >= 0x400000 && a < 0x400400) return u8(c.gb[15 - (a >> 6 & 15)][a >> 2 & 15] >> (8 * (3 - (a & 3))));   // (the register banks, the last first)
    if (a >= 0xffff00) return port(int(a & 255));
    if (a >= 0x80000 && a < 0x80400) { const u16 v = tgRead(int(a - 0x80000) >> 5, a >> 1 & 15); return a & 1 ? u8(v) : u8(v >> 8); }
    if (a >= 0xc0000 && a < 0xc0400) { const u16 v = dfRead(a & ~1u); return a & 1 ? u8(v) : u8(v >> 8); }
    if (a == 0x104000) return 0x2f;                       // (the display is ready)
    return a >= 0x100000 && a < 0x140100 ? 0 : 0xff;
  }
  u16 r16(u32 a) {
    a &= 0xffffff;
    if (a >= 0xc00000 && a < 0xc7ffff) { const u8 *p = pack->rom.data() + (a - 0xc00000); return u16(p[0] << 8 | p[1]); }
    if (a < RamSize - 1) return u16(ram[a] << 8 | ram[a + 1]);
    if (a >= 0x80000 && a < 0x80400) return tgRead(int(a - 0x80000) >> 5, a >> 1 & 15);
    if (a >= 0xc0000 && a < 0xc0400) return dfRead(a);
    return u16(r8(a) << 8 | r8(a + 1));
  }
  void w8(u32 a, u8 v) {
    a &= 0xffffff;
    if (a < RamSize) { ram[a] = v; return; }
    if (a >= 0x400000 && a < 0x400400) { u32 &r = c.gb[15 - (a >> 6 & 15)][a >> 2 & 15]; const int h = 8 * (3 - int(a & 3)); r = (r & ~(0xffu << h)) | u32(v) << h; return; }
    if (a >= 0xffff00) setPort(int(a & 255), v);
    else if (a >= 0x140000 && a < 0x140010) fx.put(int(a & 15) >> 1, v);
  }
  void w16(u32 a, u16 v) {
    a &= 0xffffff;
    if (a < RamSize - 1) { ram[a] = u8(v >> 8); ram[a + 1] = u8(v); return; }
    if (a >= 0x80000 && a < 0x80400) { tgWrite(tone[(a - 0x80000) >> 5], int(a >> 1 & 15), v); return; }
    if (a >= 0xc0000 && a < 0xc0400) { if (a == 0xc0300) asked = v; else dfWrite(tone[a >> 1 & 31], int(a - 0xc0000) >> 6, v); return; }
    w8(a, u8(v >> 8)); w8(a + 1, u8(v));
  }

  // ---- the processor's own ports: a serial line (MIDI), another (the front panel, which has no keys here), timers, a DMA (the display's)
  u8 port(int a) {
    switch (a) {
      case 0x58: io[0x59] &= 0xfe; return io[0x58];
      case 0x59: return io[0x59] | 2;
      case 0x5c: case 0x70: case 0x74: return 0;
      case 0x71: return 3;
      default: return io[a];
    }
  }
  void setPort(int a, u8 v) {
    if (a == 0x58) { sentAt = now + SerialByte; return; }
    if (a == 0x70) return;
    if (a == 0x62) { if (v == 2) sending = true; else if (v == 3 || v == 0x21) sending = false; return; }
    io[a] = v;
    if (a == 0x95) timer = now;
    if (a == 0x9f) {
      const int k = io16(0x9e); second = dma = 0; if ((k & 2) || !(k & 4)) return;
      if ((k >> 8) == 0x85) dma = now + u64(io16(0xd8)) * 80 + 100; else second = now + u64(std::min(io16(0x9c), io16(0x9a))) * ((k & 0x3800) ? 64 : 8) + 8;
    }
  }
  bool ticking() const { const int k = io16(0x94); return (k & 4) && !(k & 2) && io16(0x90); }
  void interrupts() {
    if (head != tail && now >= wireAt && !(io[0x59] & 1)) { io[0x58] = wire[tail]; tail = (tail + 1) & 65535; io[0x59] |= 1; wireAt = now + SerialByte; }
    if (ticking()) { const u64 every = u64(io16(0x90)) * 8; if (now - timer >= every) { timer += every; tick = true; } }
    if (second && now >= second) { second = 0; secondDue = true; }
    if (dma && now >= dma) { dma = 0; dmaDue = true; }
    const int serial = io[0x40] >> 4 & 3;
    if ((io[0x59] & 1) && (io[0x5e] & 1) && c.irq(serial, 0x53)) return;
    if (sending && now >= sentAt && (io[0x5e] & 2) && c.irq(serial, 0x54)) return;
    if (now >= panelAt && c.irq(io[0x45] >> 4 & 3, 0x1e)) { panelAt = now + PanelEvery; return; }
    if (secondDue && c.irq(io[0x42] >> 4 & 3, 0x45)) { secondDue = false; return; }
    if (dmaDue && c.irq(io[0x44] >> 4 & 3, 0x50)) { dmaDue = false; return; }
    if (tick && c.irq(io[0x41] & 3, 0x42)) tick = false;
  }
  u64 next() const {                                     // when the next of them is due
    if (tick || secondDue || dmaDue || (io[0x59] & 1)) return now;
    u64 t = panelAt; if (head != tail) t = std::min(t, wireAt); if (ticking()) t = std::min(t, timer + u64(io16(0x90)) * 8);
    if (second) t = std::min(t, second);
    if (dma) t = std::min(t, dma);
    if (sending) t = std::min(t, sentAt);
    return std::max(t, now);
  }
  void run(u32 cycles) {
    const u64 to = now + cycles;
    while (now < to && !c.dead) {
      interrupts();
      if (c.asleep || c.pc == Idle) { const u64 t = std::min(to, next()); if (t > now + 20) { now = t; continue; } if (c.asleep) { now += 20; continue; } }
      for (int k = 0; k < 4; ++k) { c.step(); now += 7; }
    }
  }

  // ---- the TG88: wave memory read at a pace, its loop, a level of its own (what fades one wave of a sequence into the next)
  u16 tgRead(int v, int r) {                             // (the program reads the waves' directory through voice 0, turned by one bit)
    if (v || r != 3) return 0;
    const u16 *q = tone[0].tg; const u16 w = u16(*word(u32(q[1] & 15) << 20 | u32(q[3] & 15) << 16 | q[2])); return u16(w >> 1 | w << 15);
  }
  static void tgWrite(Tone &t, int r, u16 v) {
    t.tg[r] = v; t.moving = true; if (r == 0) { t.step = float(v) * (1.f / 8192); return; }
    if (r < 3 || r > 7) return;
    // The third register sets a voice off; where it loops and ends may come before that or after it.
    const u32 bank = u32(t.tg[1] & 15) << 20; if (r == 3) { t.start = bank | u32(v & 15) << 16 | t.tg[2]; t.at = 0; }
    t.loop = bank | u32(t.tg[5] & 15) << 16 | t.tg[4]; t.end = u32(-s32(u32(t.tg[7]) << 16 | t.tg[6])) & 0xffffff;
    if (t.tg[5] & 0x60) t.on = false; else if (t.at == 0) t.on = t.end > t.start;
  }
  // ---- the DF88: a level and a cutoff, each on its way at a pace; what the program asks for is where they are
  u16 dfRead(u32 a) const { if (a >= 0xc0040) return 0; const Tone &t = tone[asked & 31]; return u16(asked & 0x80 ? t.cut : t.amp); }
  static void dfWrite(Tone &t, int g, u16 v) { t.df[g] = v; t.moving = true; if (g == 3) t.air = float(v >> 8) * (1 / 254.f); }
  static void toward(float &x, u16 to, u16 pace) { const float goal = float(to & 0x7fff), d = goal - x, p = float(std::abs(int(s16(pace)))); x = std::fabs(d) <= p ? goal : d > 0 ? x + p : x - p; }
  void frame(float &left, float &right) {
    float bus[4]{}; const bool pace = (beat & 1) == 0, poles = (beat & 15) == 0; ++beat;
    for (auto &t : tone) {
      if (pace && t.moving) { toward(t.amp, t.df[1], t.df[0]); toward(t.cut, t.df[5], t.df[4]); toward(t.mix, t.tg[8], t.tg[9]); t.moving = t.amp != float(t.df[1] & 0x7fff) || t.cut != float(t.df[5] & 0x7fff) || t.mix != float(t.tg[8] & 0x7fff); }
      if (!t.on) continue;
      if (poles) t.pole = pole(t.cut + t.open);
      const u32 whole = u32(t.at), at = t.start + whole; const float f = float(t.at - whole);
      t.at += double(t.step * t.bent);
      if (t.start + u32(t.at) >= t.end) { if (t.loop >= t.end || t.loop < t.start) { t.on = false; continue; } const u32 round = t.end - t.loop; while (t.start + u32(t.at) >= t.end) t.at -= round; }
      const float level = t.amp * t.mix * t.louder * (1.f / (32767.f * 32767.f)); const s16 *p = word(at); const float a = p[0], b = p[1], d = p[2];
      float x = (a + f * (b - a) + .5f * f * (f - 1) * (d - 2 * b + a)) * level;   // (three points: a loop has two samples more than it goes round)
      for (float &z : t.z) { z += t.pole * (x - z) + 1e-20f; x = z; }
      if (t.air > 0) { t.low += .39f * (x - t.low); x += 3 * t.air * (x - t.low); }
      bus[0] += x * float(t.df[7] & 255); bus[1] += x * float(t.df[7] >> 8);
      if (t.df[3] & 0x22) bus[2] += x * 255;
      if (t.df[3] & 0x80) bus[3] += x * 255;
    }
    for (float &b : bus) b *= Room / (255 * 32768.f);
    fx.run(bus, left, right); left *= 1 / Room; right *= 1 / Room;
  }
  // Four poles in a row, 3 dB down together at the cutoff: 4752 of its steps an octave, from half the sample rate.
  static float pole(float cut) {
    static const auto table = [] {
      std::array<float, 1025> q{};
      for (int i = 0; i <= 1024; ++i) {
        const double hz = 15625 * std::exp2(-i * 32 / 4752.) / std::sqrt(std::exp2(.25) - 1), k = 2 - std::cos(6.283185307 * std::min(hz, 15600.) / Rate);
        const double g = std::sqrt(k * k - 1) - (k - 1); q[size_t(i)] = float(hz < 15600 ? g : g + (1 - g) * std::min(1., (hz - 15600) / 20000));
      }
      return q;
    }();
    const float x = std::clamp(cut * (1 / 32.f), 0.f, 1023.99f); const int i = int(x); return table[size_t(i)] + (x - float(i)) * (table[size_t(i) + 1] - table[size_t(i)]);
  }
  void begin();
};
u32 Cpu::rd(u32 a, int s) { if (s == 0) return b->r8(a); if (s == 1) return b->r16(a); const u32 h = b->r16(a); return h << 16 | b->r16(a + 2); }
void Cpu::wr(u32 a, u32 v, int s) { if (s == 0) b->w8(a, u8(v)); else if (s == 1) b->w16(a, u16(v)); else { b->w16(a, u16(v >> 16)); b->w16(a + 2, u16(v)); } }
u8 Cpu::f8() { return b->r8(pc++); }
u16 Cpu::f16() { const u16 v = b->r16(pc); pc += 2; return v; }
#include "vault_wavestation_cpu_step.inc"

// ---- the MDE. A step multiplies what the step before it read (or A, or S, or a bus) by its number; the NEXT step's word says what
// that is added to, and whether this one writes A to memory instead of reading.
constexpr int Second = 0x3c;                            // (the steps of EFFECT 1 begin here; before them those of EFFECT 2)
enum : u8 { Steady, Sweep, Bend, Gain, GainBend, Ramp, RampOver, Cross };
void Effects::decode() {
  changed = false;
  for (int n = 0; n < Steps; ++n) {
    const u8 *w = word[n], *next = word[(n + 1) % Steps], *last = word[(n + Steps - 1) % Steps]; Op &o = op[size_t(n)];
    o.address = u16(w[0] | w[1] << 8); o.op = w[3] >> 3 & 7; o.add = next[3] >> 6; o.sign = w[3] & 2 ? -1.f : 1.f;
    o.gain = float(w[2] | (w[3] & 1) << 8) * (1 / 512.f); if (o.gain > .997f) o.gain = 1;
    o.gain *= o.sign; o.flags = u8((w[3] & 4 ? Bent : 0) | (w[4] & 8 ? Hold : 0) | (w[4] & 16 ? Fraction : 0) | (w[4] & 32 ? Away : 0) | ((w[5] & 3) == 1 ? Computed : 0) | (next[5] & 64 ? Write : 0) | (w[5] & 2 ? Constant : 0));
    o.wave = Steady; o.turn = 0; if (o.op != 3 && !(w[5] & 3)) o.gain *= float(1 << (w[5] >> 2 & 7)), o.sign *= float(1 << (w[5] >> 2 & 7));   // (a product may be doubled up to seven times: what overdrives)
    if (o.op != 3 || !(last[5] & 2)) continue;   // (2 or 3: a number instead of a place; which of the two oscillators it turns, EFFECT 2's or EFFECT 1's)
    // Its low frequency oscillator: a table of 128, 0x2000 of the phase to each, read twice and joined by a straight line. Here the line
    // itself is worked out. The two low bits say where in the turn it starts, the next two which table.
    const u16 by = u16(last[0] | last[1] << 8); o.turn = by == 0x2000 ? u16(0) : by; const int code = w[5] >> 2 & 15; bool moves = false; for (int k = n + 1; k <= n + 8 && k < Steps; ++k) moves |= (word[k][4] & 32) && (word[k][3] >> 3 & 7) != 3;
    if (code == 13) o.wave = Ramp; else if (code == 15) o.wave = RampOver; else if (last[0] == 0 && !moves && code == 11 && (n % Second) > 32) o.wave = Cross; else o.wave = moves ? (code >> 2 & 1 ? Bend : Sweep) : (code >> 2 & 1 ? GainBend : Gain);
    o.wave |= u8((code & 3) << 4); if (code & 8) o.wave |= 64;
  }
}
float Effects::swing(const Op &o, int region) {
  static const float from[4] = {.25f, .5f, .75f, 0};    // (quadrature, inverted, between, together)
  float &p = phase[region]; if (o.turn) { p += float(o.turn) * (1 / 1048576.f); if (p >= 1) p -= 1; }
  if (o.wave == Steady) return 1;
  const int kind = o.wave & 15; if (kind == Ramp || kind == RampOver) { float q = p + (kind == Ramp ? 0 : .5f); if (q >= 1) q -= 1; return (q - .5f) * .5f; }
  float q = p + from[o.wave >> 4 & 3]; if (q >= 1) q -= 1;
  float t = q < .5f ? 2 * q : 2 - 2 * q; if (kind == Cross) return 1 - t;
  if (o.wave & 64) t = t * t * (3 - 2 * t);             // (a sine, near enough: 1 % away at most)
  const float most = kind == Sweep || kind == Bend ? 1 / 256.f : 1; return most * (kind == Bend || kind == GainBend ? 4 * t * (1 - t) : t);
}
void Effects::lean() {
  // From the last step back to the first: which of A, S, K, the memory's word D and the way into a table are still asked for later on.
  enum : int { A = 1, S = 2, K = 4, D = 8, W = 16 }; int asked = A; acts = 0; std::array<Act, Steps> q; int n = 0;
  for (int k = Steps - 1; k >= 0; --k) {
    const Op &o = op[size_t(k)]; Act a; a.from = &o; a.op = o.op; a.add = o.add; a.at = u16(o.address - (k >= 0x7e ? 1 : 0)); a.two = k > 1 ? op[size_t(k - 2)].address : u16(0); a.gain = o.flags & Bent ? o.sign : o.gain; if (o.flags & Bent) a.what |= ByK;
    if (k == 0x7a) { a.what |= DoRight; asked |= A; }
    const bool wasD = asked & D; asked &= ~D; int also = 0;      // also: A as it was before this step
    if (o.flags & Write) { a.what |= DoWrite; also = A; if (wasD) a.what |= DoRead; } else if (wasD) { a.what |= DoRead; if (o.flags & Constant) a.what |= First; }
    if ((o.flags & Computed) && (a.what & (DoWrite | DoRead)) && !(a.what & First)) { a.what |= DoFar; asked |= W; }
    if (o.op == 3) { if (o.flags & (Fraction | Away)) { if (asked & K) a.what |= NoK; asked &= ~K; } }
    else if (o.flags & Away) { if (asked & (W | K)) { a.what |= DoAway; also = A; } asked &= ~(W | K); }
    else if (o.flags & Fraction) { if (asked & K) { a.what |= DoK; also = A; } asked &= ~K; }
    if (o.flags & Hold) { if (asked & S) { a.what |= DoS; also = A; } asked &= ~S; }
    const bool wantA = asked & A; asked &= ~A;
    if (wantA) {
      a.what |= DoA; const bool nothing = !(o.flags & Bent) && a.gain == 0; if (nothing && a.add != 1) a.op = 8;   // (times nothing: whatever it was)
      if (a.op == 1) also = A; else if (a.op == 2) asked |= S; else if (a.op == 0) asked |= D;
      if (o.flags & Bent) asked |= K;
      if (a.add == 2) also = A; else if (a.add == 3) asked |= S;
      if (a.op == 8 && a.add == 2) { a.what &= u16(~DoA); asked |= A; }   // (A stays as it is)
      a.add = a.add == 0 ? 8 : a.add == 1 ? a.op : a.add == 2 ? 1 : 2;      // now where in run's reg
    } else a.op = 8;
    if (o.op == 3 && o.turn && a.op != 3) a.what |= DoTurn;
    if (a.what & (DoS | DoK | NoK | DoAway | DoTurn | DoRight)) a.what |= DoMore;
    asked |= also; if (a.what & ~(ByK)) q[size_t(n++)] = a;
  }
  for (int k = 0; k < n; ++k) act[size_t(k)] = q[size_t(n - 1 - k)];
  acts = n;
}
void Effects::run(const float in[4], float &left, float &right) {
  if (changed) { decode(); lean(); }
  // reg: D, A, S, the LFO, the four buses in the order the steps name them, and nothing at all.
  float *const m = memory.data(); const u16 at = base; float reg[9] = {0, 0, 0, 0, in[0], in[2], in[1], in[3], 0}; float &D = reg[0], &S = reg[2], A = 0, K = 0;   // (reg's A is not kept: where it is asked for, A itself is taken)
  int away = 0; right = 0;
  for (const Act *o = act.data(), *end = o + acts; o != end; ++o) {
    const float a = A; const u16 what = o->what;
    if (what & DoA) {
      if (o->op == 3) reg[3] = swing(*o->from, o->from - op.data() < Second);
      const float x = o->op == 1 ? a : reg[o->op], plus = o->add == 1 ? a : reg[o->add];
      A = __builtin_fminf(__builtin_fmaxf(plus + x * (what & ByK ? K * o->gain : o->gain), -1.f), .999999f);   // (it saturates, and counts on it: 8 A + a little, over and over, is how a program makes itself a 1)
    }
    if (what & DoMore) {
      if (what & DoTurn) (void)swing(*o->from, o->from - op.data() < Second);
      if (what & DoS) S = a;
      if (what & DoK) K = a; else if (what & NoK) K = 0;    // (between two places of the table: swing has seen to it)
      if (what & DoAway) { const float q = a * 32768; away = int(std::floor(q)); K = q - float(away); away += o->two; }
      if (what & DoRight) right = A;
    }
    if (what & (DoRead | DoWrite)) { float &cell = m[u16(at + o->at + (what & DoFar ? away : 0))]; if (what & DoWrite) { cell = a; D = a; } else D = what & First ? 0 : cell; }
  }
  --base; left = A;                                        // (the memory moves on by one: the last two steps are the next sample's already)
}

void Board::begin() {
  c = Cpu{}; c.b = this; std::fill(std::begin(io), std::end(io), u8(0)); tone.fill(Tone{}); fx = Effects{}; now = 0; head = tail = 0; wireAt = sentAt = timer = second = dma = 0; panelAt = 10000000;
  sending = tick = secondDue = dmaDue = false; asked = 0; beat = 0;
  if (pack->start.empty()) { std::fill(ram.begin(), ram.end(), u8(0)); c.setsr(0x2700); c.ssp = c.rd(0xc00000, 2); c.pc = c.rd(0xc00004, 2) & 0xffffff; return; }
  ram = pack->ram; const u32 *p = pack->start.data();
  for (auto &bank : c.gb) for (u32 &r : bank) r = *p++;
  for (u32 &r : c.cb) r = *p++;
  for (u32 &r : c.pb) r = *p++;
  c.ssp = *p++; c.usp = *p++; c.pc = *p++; c.gbn = u8(*p++); c.bmr = u8(*p++); c.vbn = u8(*p++); c.cbn = u8(*p++); c.ebr = *p++; c.rbr = *p++; c.ibr = *p++; c.bsp = *p++; c.setsr(u16(*p++)); c.asleep = *p++;
  for (u8 &x : io) x = u8(*p++);
  now = u64(*p++) << 32; now |= *p++;
  auto when = [&] { const u32 d = *p++; return d == 0x80000000u ? u64(0) : now + u64(s64(s32(d))); };
  wireAt = when(); sentAt = when(); timer = when(); second = when(); dma = when(); panelAt = when(); sending = *p++; tick = *p++; secondDue = *p++; dmaDue = *p++; asked = u16(*p++);
  for (auto &t : tone) { for (u16 &r : t.tg) r = u16(*p++); for (u16 &r : t.df) r = u16(*p++); }
  for (int n = 0; n < Steps; ++n) for (int i = 0; i < 6; ++i) fx.word[n][i] = u8(*p++);
}
Machine::Machine(std::shared_ptr<const Pack> p) : board(std::make_unique<Board>()) { board->pack = std::move(p); board->begin(); }
Machine::~Machine() = default;
void Machine::again() { board->begin(); }
void Machine::midi(const u8 *m, int n) { Board &b = *board; if (((b.head - b.tail) & 65535) + u32(n) > 65500) return; while (n-- > 0) { b.wire[b.head] = *m++; b.head = (b.head + 1) & 65535; } }
void Machine::cpu(u32 cycles) { board->run(cycles); }
void Machine::frame(float &l, float &r) { if ((board->beat & 7) == 0) board->run(8 * CyclesPerSample); board->frame(l, r); }
u8 *Machine::ram() { return board->ram.data(); }
Tone *Machine::tones() { return board->tone.data(); }
Effects &Machine::effects() { return board->fx; }
bool Machine::stopped() const { return board->c.dead; }
int Machine::waiting() const { return int((board->head - board->tail) & 65535); }
u64 Machine::cycles() const { return board->now; }
Machine::Who Machine::who(int t) const { const u8 *r = board->ram.data() + VoiceAt + u32(t & 31) * VoiceEach; return {std::clamp((int(r[34] << 8 | r[35]) - int(FirstWave)) / int(WaveEach), 0, 3), r[70] & 127}; }
std::vector<u32> Machine::state() const {
  Board &b = *board; Cpu &c = b.c; std::vector<u32> q; for (auto &bank : c.gb) for (u32 r : bank) q.push_back(r);
  for (u32 r : c.cb) q.push_back(r);
  for (u32 r : c.pb) q.push_back(r);
  for (u32 r : {c.ssp, c.usp, c.pc, u32(c.gbn), u32(c.bmr), u32(c.vbn), u32(c.cbn), c.ebr, c.rbr, c.ibr, c.bsp, u32(c.getsr()), u32(c.asleep)}) q.push_back(r);
  for (u8 x : b.io) q.push_back(x);
  q.push_back(u32(b.now >> 32)); q.push_back(u32(b.now));
  auto when = [&](u64 t) { q.push_back(t ? u32(s32(std::clamp<s64>(s64(t - b.now), -2000000000, 2000000000))) : 0x80000000u); };
  for (u64 t : {b.wireAt, b.sentAt, b.timer, b.second, b.dma, b.panelAt}) when(t);
  for (u32 r : {u32(b.sending), u32(b.tick), u32(b.secondDue), u32(b.dmaDue), u32(b.asked)}) q.push_back(r);
  for (auto &t : b.tone) { for (u16 r : t.tg) q.push_back(r); for (u16 r : t.df) q.push_back(r); }
  for (int n = 0; n < Steps; ++n) for (int i = 0; i < 6; ++i) q.push_back(b.fx.word[n][i]);
  return q;
}

} // namespace wavestation
