// SPDX-License-Identifier: GPL-3.0-or-later
// The K5000's sound chips and what drives them (vault_k5000_core.hpp).
#include "vault_k5000_core.hpp"
namespace k5000 {
#include "vault_k5000_tables.inc"
const uint8_t *romImage() { static const std::vector<uint8_t> all = [] { std::vector<uint8_t> x(0x100000); for (auto &p : k5Rom) std::memcpy(x.data() + p.at, p.d, size_t(p.n)); return x; }(); return all.data(); }
const Curves &curves() { static const Curves c(romImage()); return c; }
Curves::Curves(const uint8_t *rom) {
  for (int i = 0; i < 128; ++i) amp[size_t(i)] = i ? float(std::exp2((i - 127) / 8.)) : 0;                       // 0.75 dB a step: measured (Groh)
  for (int i = 0; i < 64; ++i) env[size_t(i)] = float(rom[0x999fc + 2 * i] << 8 | rom[0x999fd + 2 * i]);          // a harmonic envelope's levels: Kawai's table
  for (int i = 0; i < 129; ++i) place[size_t(i)] = i ? float(12 * std::log2(double(i))) : 0;
  for (int i = 0; i < 257; ++i) pan[size_t(i)] = std::sqrt(float(std::min(i, 254)) / 254);                       // (Kawai's pan table is near a squared sine: so its register is taken as power)
  for (int i = 0; i < 256; ++i) { const int e = i >> 4 & 7, q = i & 15, a = q >= 8 ? 16 - q : q; swing[size_t(i)] = float((q >= 8 ? -1 : 1) * (e ? (8 + a) << (e - 1) : a) * 32) / 30720; }   // a formant level: octave, sign, eight steps; the numbers of its table at 0x199c7c
}
static uint32_t bits(float x) { uint32_t b; std::memcpy(&b, &x, 4); return b; }
static float real(uint32_t b) { float x; std::memcpy(&x, &b, 4); return x; }
void Machine::w8(uint32_t a, uint32_t v) {
  v &= 255; if (a - 0x300000 < 0x80000) { ram[a - 0x300000] = uint8_t(v); return; } if (a - 0x800000 < sizeof k18) { k18[a - 0x800000] = uint8_t(v); return; } if (a < 0x80000 || a >= 0xc0000) return;
  const int c = a >= 0xa0000; const uint32_t b = a - uint32_t(c) * 0x20000; if (b - 0x90000 < 256) { vr[c][b & 255] = uint8_t(v); return; }
  if (b - 0x80000 < 4) { t1[c][b & 3] = uint8_t(v); if ((b & 3) == 3) { ram[c ? 0x4ea3c : 0x4ea3b] &= 127; ++owed[c]; if (chips) chips->trigger(c, int(v)); } }
}
void Chips::trigger(int chip, int what) {
  const int i = what & 31; const uint32_t bit = 1u << i; auto &x = v[size_t(i)]; if (what >= 0x80) { m.busy[chip] &= ~bit; if (!chip) { x.ends = true; x.ownTo = 0; } return; }
  if (chip) return;   // (the second chip plays samples alone, and there are none here: its voice is over at once)
  if (x.on) { tailL += x.outL; tailR += x.outR; } const uint8_t *k = m.vr[0] + 0xe0; x = Voice(); over &= ~bit; m.busy[0] |= bit; x.on = true; const size_t note = m.ram[0x4a4b0 + 0x104 * i] & 127; x.key = striking >= 0 ? striking : keyOf[note]; x.bend = striking >= 0 ? strikeBend : bendOf[note]; x.age = ++clock; x.additive = k[0] & 0x40; x.f1 = k[9]; x.f2 = k[10];
  const int p = std::min<int>(k[0x1a], 254); x.gr = curves().pan[size_t(p)]; x.gl = curves().pan[size_t(254 - p)]; x.pan = float(p); x.modulates = k[0] & 8; if (k[0] & 16) x.modulator = last; last = i; x.cut = k[0x0f]; x.source = std::clamp((int(m.r16(0x800080 + uint32_t(i) * 2) & 255) - 0x0b) / 8, 0, Sources - 1); x.born = live[size_t(x.source)]; x.panned = x.born.pan;
  x.wave = k[0x15] & 7; x.growl = k[0x10] & 63; x.waits = float((k[0x16] & 127) * laws.wait); x.fades = float((k[0x17] & 127) * laws.wait); x.slower = k[0x18] & 127; x.dice = x.age * 2654435761u | 1;
  if (!x.additive) { x.on = false; over |= bit; }   // (a sample)
}
void Chips::envelopes(int i) {   // from one level to the next what is left of the way halves octave after octave, 2^26 of phase each. MEASURED: it falls so in Quartz-5, rises so in Engage
  auto &x = v[size_t(i)]; const uint32_t w = m.r16(0x8000c0 + uint32_t(i) * 2); const size_t block = size_t(w & 127) * 0x200; if (block + 0x200 > sizeof m.k18) return; const bool gate = w & 0x80; if (x.still && gate == x.gate) return;
  if (!gate && x.gate) for (int h = 0; h < Harmonics; ++h) { x.stage[size_t(h)] = 3; x.from[size_t(h)] = x.now[size_t(h)]; x.phase[size_t(h)] = 0; } x.gate = gate; const auto &c = curves(); bool still = true;
  for (int hi = 0; hi < Harmonics; ++hi) {
    const size_t h = size_t(hi); int s = x.stage[h]; if (s == 4) continue; still = false; const uint8_t *q = m.k18 + block + h * 8; const auto word = [&](int k) { return uint32_t(q[2 * k]) << 8 | q[2 * k + 1]; }; double left = Tick;
    for (int turns = 0; turns < 8 && left > 0 && s != 4; ++turns) {
      const uint32_t goal = word(s == 5 ? 1 : s), code = word(s == 5 ? 2 : s) & 511, inc = (32 + (code & 31)) << (code >> 5); const float to = c.env[goal >> 9 & 63], d = std::fabs(to - x.from[h]);
      if (d >= 1) { const uint64_t end = uint64_t(bits(d) - (127u << 23)) << 3, p = x.phase[h] + uint64_t(double(inc) * left); if (p < end) { x.phase[h] = uint32_t(p); const float at = real(uint32_t((end - p) >> 3) + (127u << 23)); x.now[h] = to > x.from[h] ? to - at : to + at; break; } left -= std::max(0., double(end - std::min<uint64_t>(end, x.phase[h])) / inc); }
      x.now[h] = x.from[h] = to; x.phase[h] = 0;   // there
      if (s < 2) ++s; else if (s == 2) { const uint32_t one = word(1), two = word(2); s = two & 0x8000 && (one ^ two) >> 9 & 63 ? (one & 0x8000 ? 5 : 1) : 4; } else if (s == 5) s = 2; else s = 4;
    }
    x.stage[h] = uint8_t(s);
  }
  x.still = still;
}
float Chips::formant(int i) {
  auto &x = v[size_t(i)]; const auto reg = [&](uint32_t r) { return m.r16(0x800000 + r * 0x40 + uint32_t(i) * 2); }; const auto &c = curves(); const bool gate = reg(3) & 0x80; if (!gate && x.fGate) x.fStage = 3; x.fGate = gate; int s = x.fStage; double left = Tick;
  for (int turns = 0; turns < 16 && left > 0; ++turns) {
    const uint32_t goal = reg(6 + uint32_t(s == 5 ? 1 : s == 4 ? 2 : s)), code = reg(6 + uint32_t(s == 5 ? 2 : s == 4 ? 2 : s)) & 255; const float to = c.swing[goal >> 8], rate = float((16 + (code & 15)) << (code >> 4)) / (512.f * 30720), d = std::fabs(to - x.fNow);
    if (d > rate * float(left)) { x.fNow += to > x.fNow ? rate * float(left) : -rate * float(left); break; } x.fNow = to; left -= std::max(1.f, d / rate);
    if (s < 2) ++s; else if (s == 2) { const uint32_t one = reg(7), two = reg(8); if (!(two & 0x8000)) break; s = one & 0x8000 ? 5 : 1; } else if (s == 5) s = 2; else break;
  }
  x.fStage = s; return x.fNow * (c.swing[reg(4) >> 8] + live[size_t(x.source)].depth - x.born.depth) * float(laws.formant);
}
bool Chips::spectrum(int i, float *amp) {
  auto &x = v[size_t(i)]; const auto &c = curves(); const auto reg = [&](uint32_t r) { return m.r16(0x800000 + r * 0x40 + uint32_t(i) * 2); }; envelopes(i); const float shift = formant(i); const uint32_t pages = reg(0), mix = reg(1); const bool own = (reg(3) & 0x300) == 0x300;   // (a source made by MORF: its levels are all in its envelopes)
  const size_t soft = size_t(pages & 255) * 0x80, hard = size_t(pages >> 8) * 0x80, fp = size_t(reg(2) & 255) * 0x80; const float t = float(mix & 127) / 127, gain = c.amp[size_t(std::min<uint32_t>(127, 64 + (mix >> 8 & 63)))] * c.amp[size_t((reg(4) & 255) >> 1)] / c.env[63];
  const int first = mix & 0x4000 ? 64 : 0; int32_t where = int32_t(reg(5)); if (where >= 0xc000) where -= 0x10000; const float bias = float(where) / 256 + shift + x.bend + live[size_t(x.source)].tune - x.born.tune + live[size_t(x.source)].bias - x.born.bias; const auto level = [&](size_t page, int h) { return page + 0x80 <= sizeof m.k18 ? c.amp[size_t(m.r16(0x800000 + uint32_t(page) + uint32_t(h) * 2) >> 9 & 127)] : 0.f; };
  const auto band = [&](int b) { return fp + 0x80 <= sizeof m.k18 ? c.amp[size_t((b & 1 ? m.k18[fp + size_t(b & ~1)] >> 1 : (m.k18[fp + size_t(b & ~1)] << 8 | m.k18[fp + size_t(b | 1)]) >> 1) & 127)] : 1.f; }; const auto &tone = harm[size_t(x.source)]; const bool toned = tone[0] != 0 || tone[1] != 0 || tone[2] != 0 || tone[3] != 0;
  bool moved = x.fresh;
  for (int h = 0; h < Harmonics; ++h) {
    const int n = first + h + 1; float a = 0; if (x.now[size_t(h)] > 0) {   // (however high: what is above half the rate comes back down, as in the instrument)
     
      const float p = std::clamp(bias + c.place[size_t(n)], 0.f, 126.999f); const int b = int(p); const float lo = band(b), f = lo + (band(b + 1) - lo) * (p - float(b)); a = (own ? 1.f : level(soft, h) * (1 - t) + level(hard, h) * t) * x.now[size_t(h)] * f * gain;
      if (toned) { const float w = c.place[size_t(h + 1)] / 72; a *= std::exp2((tone[0] * (1 - w) + tone[1] * w + tone[n % 2 ? 3 : 2]) / 8); } if (zoned[size_t(x.source)]) a *= zone[size_t(x.source)][size_t(h)]; }
    amp[h] = a; moved |= std::fabs(a - x.was[size_t(h)]) > 1e-7f + 1e-4f * a; }
  if (moved) std::copy(amp, amp + Harmonics, x.was.begin()); return moved;
}
// Cycles out of harmonics, all sines from nought: two voices to a transform.
struct Turner {
  int n, log; std::vector<float> c, s; std::vector<uint16_t> back;
  explicit Turner(int size) : n(size), log(0), c(size_t(size)), s(size_t(size)), back(size_t(size)) { while (1 << log < n) ++log; for (int half = 1; half < n; half *= 2) for (int k = 0; k < half; ++k) { c[size_t(half + k)] = float(std::cos(M_PI * k / half)); s[size_t(half + k)] = float(std::sin(M_PI * k / half)); } for (int i = 0; i < n; ++i) { int r = 0; for (int b = 0; b < log; ++b) if (i >> b & 1) r |= 1 << (log - 1 - b); back[size_t(i)] = uint16_t(r); } }
  void go(float *__restrict re, float *__restrict im) const { for (int half = 1; half < n; half *= 2) { const float *__restrict wc = c.data() + half, *__restrict ws = s.data() + half; for (int at = 0; at < n; at += 2 * half) { float *__restrict ar = re + at, *__restrict ai = im + at, *__restrict br = ar + half, *__restrict bi = ai + half; for (int k = 0; k < half; ++k) { const float x = br[k] * wc[k] - bi[k] * ws[k], y = br[k] * ws[k] + bi[k] * wc[k]; br[k] = ar[k] - x; bi[k] = ai[k] - y; ar[k] += x; ai[k] += y; } } } }
};
static const Turner &turner(int size) { static const Turner a(512), b(1024); return size == 512 ? a : b; }
void Chips::cycles(uint32_t which) {
  int waiting[2] = {-1, -1}; float amps[2][Harmonics]; const auto make = [&](int i, const float *p, int j, const float *q) {
    auto &x = v[size_t(i)]; const int n = x.size; const auto &t = turner(n); alignas(16) float re[1024]{}, im[1024]{}; const int f = m.r16(0x800040 + uint32_t(i) * 2) & 0x4000 ? 64 : 0, g = j >= 0 && m.r16(0x800040 + uint32_t(j) * 2) & 0x4000 ? 64 : 0;
    const auto put = [&](int h, float a, float b) { const size_t u = t.back[size_t(h)], w = t.back[size_t(n - h)]; re[u] += b / 2; im[u] -= a / 2; re[w] -= b / 2; im[w] += a / 2; }; for (int h = 0; h < Harmonics; ++h) { if (p[h] != 0) put(f + h + 1, p[h], 0); if (j >= 0 && q[h] != 0) put(g + h + 1, 0, q[h]); }
    t.go(re, im); const auto keep = [&](Voice &y, const float *from) { y.a.swap(y.b); std::copy(from, from + n, y.b.begin() + 1); y.b[0] = from[n - 1]; y.b[size_t(n + 1)] = from[0]; y.b[size_t(n + 2)] = from[1]; if (y.fresh) { y.a = y.b; y.fresh = false; } y.same = false; y.cross = 0; }; keep(x, re); if (j >= 0) keep(v[size_t(j)], im); };
  for (int i = 0; i < Voices; ++i) { auto &x = v[size_t(i)]; if (!(which >> i & 1) || !x.on) continue; const uint8_t *r = m.vr[0] + i * 7; x.step = float(440 * std::exp2((r[1] + r[0] / 256. - 0x3d / 256. - 5 - 69 + x.bend + live[size_t(x.source)].tune - x.born.tune) / 12) / 44100); if (x.fresh) x.size = m.r16(0x800040 + uint32_t(i) * 2) & 0x4000 ? 1024 : 512;
    const int k = x.size == 1024; float now[Harmonics]; if (!spectrum(i, now)) { if (!x.same) { x.a = x.b; x.same = true; } continue; } if (waiting[k] < 0) { waiting[k] = i; std::copy(now, now + Harmonics, amps[k]); } else { make(waiting[k], amps[k], i, now); waiting[k] = -1; } }
  for (int k = 0; k < 2; ++k) if (waiting[k] >= 0) make(waiting[k], amps[k], -1, nullptr);
}
float Chips::lfo(int i, int n) {
  auto &x = v[size_t(i)]; const uint8_t *r = m.vr[0] + i * 7; if (!(r[2] | r[6] | x.growl)) return 0; x.lived += float(n) / 44100; if (x.lived < x.waits) return 0; const float in = x.fades > 0 ? std::min(1.f, (x.lived - x.waits) / x.fades) : 1;
  const float code = std::max(0.f, float(r[4] & 127) - float(x.slower) * (1 - in)); const int c = int(code); const auto speed = [](int k) { k = std::min(k, 127); return float((16 + (k & 15)) << (k >> 4)); }; x.sweep += float(laws.lfo) * (speed(c) + (speed(c + 1) - speed(c)) * (code - float(c))) * float(n) / 44100;
  const bool turned = x.sweep >= 1; if (turned) x.sweep -= std::floor(x.sweep); if (turned || x.held == 0) { x.dice ^= x.dice << 13; x.dice ^= x.dice >> 17; x.dice ^= x.dice << 5; x.held = float(int(x.dice >> 8 & 0xffff) - 32768) / 32768 + 1e-6f; } const float p = x.sweep; float y = 0;
  switch (x.wave) { case 0: y = x.held; break; case 3: y = p < .5f ? 1.f : -1.f; break; case 4: y = 1 - 2 * p; break; case 5: y = std::sin(float(2 * M_PI) * p); break; default: y = p < .25f ? 4 * p : p < .75f ? 2 - 4 * p : 4 * p - 4; }
  const float to = y * in; if (x.wave == 0 || x.wave == 3 || x.wave == 4) x.swing += (to - x.swing) * std::min(1.f, float(n) / 88); else x.swing = to; return x.swing;   // (its jumps take 2 ms: they do not click)
}
bool Chips::render(float *l, float *r, int n) {
  float lane[Voices][Quarter]; bool any = false; const auto &c = curves();
  for (int pass = 0; pass < 3; ++pass) for (int i = 0; i < Voices; ++i) {
    auto &x = v[size_t(i)]; if (!x.on || (x.modulates ? (x.modulator >= 0 ? 1 : 0) : 2) != pass) continue; any = true; const uint8_t *reg = m.vr[0] + i * 7; const float *other = x.modulator >= 0 && v[size_t(x.modulator)].on && v[size_t(x.modulator)].modulates ? lane[x.modulator] : nullptr;
    // pitch, cutoff and level move from where they are to where the registers say, about as long as the program takes to say it again
    const Live &at0 = x.born, &to0 = live[size_t(x.source)]; const float turn = lfo(i, n), step = float(440 * std::exp2((reg[1] + reg[0] / 256. - 0x3d / 256. - 5 - 69 + double(x.bend) + to0.tune - at0.tune + turn * reg[2] * laws.vibrato / 100) / 12) / 44100); x.step = step; const float level = reg[5] & 127 ? std::min(1.f, c.amp[reg[5] & 127] * std::exp2(turn * float(reg[6] * laws.tremolo) / 8) * to0.level / at0.level) : 0.f, glide = x.amp == 0 && x.g == 0 ? 1.f : float(n) / 80; const float amp = x.amp + (level - x.amp) * std::min(1.f, float(n) / 80); x.cut += (std::clamp(float(reg[3]) + to0.cut - at0.cut, 0.f, 255.f) - x.cut) * glide; if (to0.pan != x.panned) { x.panned = to0.pan; const float w = std::clamp(x.pan + to0.pan - at0.pan, 0.f, 254.f); const int k = int(w); const auto curve = [&](int z) { return c.pan[size_t(std::clamp(z, 0, 254))]; }; x.gr = curve(k) + (curve(k + 1) - curve(k)) * (w - float(k)); x.gl = curve(254 - k) + (curve(253 - k) - curve(254 - k)) * (w - float(k)); }
    const bool open = x.f1 & 0x20 && x.f2 & 0x20; const float g1 = open ? 0 : float(std::tan(M_PI * std::min(.47, laws.cutoff * std::exp2(std::clamp(x.cut + turn * float(x.growl * laws.growl), 0.f, 255.f) / 36) / 44100))), g0 = x.g > 0 ? x.g : g1, dg = (g1 - g0) / float(n), da = (amp - x.amp) / float(n), own = x.ownTo - x.own, slip = std::clamp(own, -float(n) / 128, float(n) / 128) / float(n);
    float *y = lane[i]; const int size = x.size, mask = size - 1; const double inc = double(step) * size; double ph = x.ph * size; const float *a = x.a.data(), *b = x.b.data(); const float mix = 1.f / Tick;
    if (x.same) for (int k = 0; k < n; ++k) { const int at = int(ph); const float f = float(ph - at); const float *p = b + (at & mask); const float s1 = .5f * (p[2] - p[0]), s2 = p[0] - 2.5f * p[1] + 2 * p[2] - .5f * p[3], s3 = .5f * (p[3] - p[0]) + 1.5f * (p[1] - p[2]); y[k] = ((s3 * f + s2) * f + s1) * f + p[1]; ph += inc; if (ph >= size) ph -= size; }
    else { for (int k = 0; k < n; ++k) { const int at = int(ph); const float f = float(ph - at), w = std::min(1.f, float(x.cross + k) * mix); const float *p = a + (at & mask), *q = b + (at & mask); const float p0 = p[0] + (q[0] - p[0]) * w, p1 = p[1] + (q[1] - p[1]) * w, p2 = p[2] + (q[2] - p[2]) * w, p3 = p[3] + (q[3] - p[3]) * w; const float s1 = .5f * (p2 - p0), s2 = p0 - 2.5f * p1 + 2 * p2 - .5f * p3, s3 = .5f * (p3 - p0) + 1.5f * (p1 - p2); y[k] = ((s3 * f + s2) * f + s1) * f + p1; ph += inc; if (ph >= size) ph -= size; } x.cross += n; }
    x.ph = ph / size;
    if (!open) for (int s = 0; s < 2; ++s) { const int how = s ? x.f2 : x.f1; if (how & 0x20) continue; const float res = float(1 / laws.q[size_t(how & 3)]), gain = float(std::pow(10., laws.level[size_t(how >> 2 & 3)] / 20)); float g = g0, z1 = x.z[2 * s], z2 = x.z[2 * s + 1]; const bool hp = how & 0x80; for (int k = 0; k < n; ++k) { g += dg; const float hi = (y[k] - (res + g) * z1 - z2) / (1 + g * (g + res)), bp = g * hi + z1, lo = g * bp + z2; z1 = g * hi + bp; z2 = g * bp + lo; y[k] = (hp ? hi : lo) * gain; } x.z[2 * s] = z1; x.z[2 * s + 1] = z2; }
    x.g = g1; float o = x.own, e = x.amp, most = 0; if (other) for (int k = 0; k < n; ++k) { o += slip; e += da; y[k] *= (e + other[k]) * o; } else for (int k = 0; k < n; ++k) { o += slip; e += da; y[k] *= e * o; }   // (AM: their product, and the second by its own level: measured by Groh)
    x.own = o; x.amp = amp; for (int k = 0; k < n; ++k) most = std::max(most, std::fabs(y[k])); x.loud += (most - x.loud) * .2f; if (!x.modulates) { for (int k = 0; k < n; ++k) { l[k] += y[k] * x.gl; r[k] += y[k] * x.gr; } x.outL = y[n - 1] * x.gl; x.outR = y[n - 1] * x.gr; } if ((x.ends && x.own < .002f) || (x.amp < 1e-5f && !(reg[5] & 127) && !(m.r16(0x8000c0 + uint32_t(i) * 2) & 0x80))) {   // (let go and at nought: nothing more comes of it. The program goes on writing noughts there)
      x.on = false; x.outL = x.outR = 0; }
  }
  if (std::fabs(tailL) + std::fabs(tailR) > 1e-6f) { any = true; for (int k = 0; k < n; ++k) { tailL *= .985f; tailR *= .985f; l[k] += tailL; r[k] += tailR; } } else tailL = tailR = 0;   // (a voice taken for another note does not break off)
  return any;
}
bool sound(const uint8_t *p, size_t n) {
  if (n < 82) return false; const int s = p[51]; if (s < 1 || s > Sources) return false; size_t need = 82 + 86 * size_t(s); if (n < need) return false; for (int i = 0; i < s; ++i) { const uint8_t *q = p + 82 + 86 * i; if (((q[28] & 7) << 7 | (q[29] & 127)) == 512) need += 806; } return n >= need;
}
Synth::Synth() { wake(); }
void Machine::interrupts() {
  if (!(owed[0] | owed[1])) return; uint32_t was[sizeof r / sizeof *r]; std::memcpy(was, r, sizeof r); const uint32_t low = mdl, high = mdh, back = rp;
  for (int turns = 0; turns < 64 && (owed[0] | owed[1]); ++turns) for (uint32_t k = 0; k < 2; ++k) if (owed[k]) { owed[k] = 0; r[15] = was[15] - 64; r[4] = k; answered(*this); }
  std::memcpy(r, was, sizeof r); mdl = low; mdh = high; rp = back;
}
void Synth::tell(void (*f)(Machine &), uint32_t a, uint32_t b, uint32_t c) { m.call(f, a, b, c); m.interrupts(); }
void Synth::wake() {
  const Laws laws = chips.laws; std::fill(m.memory.begin(), m.memory.end(), uint8_t(0)); for (auto &p : k5Ram) std::memcpy(m.ram + p.at, p.d, size_t(p.n)); std::memset(m.k18, 0, sizeof m.k18); std::memset(m.vr, 0, sizeof m.vr); std::memset(m.t1, 0, sizeof m.t1); m.busy[0] = m.busy[1] = 0; m.owed[0] = m.owed[1] = 0; std::memset(m.r, 0, sizeof m.r); m.rp = m.mdl = m.mdh = 0; m.rom = romImage(); m.chips = &chips;
  chips.v.fill(Voice()); chips.striking = chips.last = -1; chips.clock = chips.over = 0; chips.tailL = chips.tailR = 0; chips.harm = {}; chips.live = {}; for (auto &z : chips.zone) z.fill(1); chips.zoned = {}; chips.laws = laws; samples = turn = 0; left = waits = 0; busy = false; knobs.fill(64); wheelAt = pressAt = 0;
  // a plain patch until one is loaded: one source, a sawtooth
  work.fill(0); for (auto &k : kit) k.fill(0); work[51] = 1; work[52] = 0;
}
void Synth::load(const uint8_t *p, size_t n) {
  if (!sound(p, n)) return; const int s = p[51]; work.fill(0); std::memcpy(work.data(), p, size_t(82 + 86 * s)); size_t at = size_t(82 + 86 * s); for (int i = 0; i < s; ++i) { const uint8_t *q = p + 82 + 86 * i; if (((q[28] & 7) << 7 | (q[29] & 127)) == 512) { std::memcpy(kit[size_t(i)].data(), p + at, 806); at += 806; } } apply(63);
}
void Synth::apply(uint32_t which) {
  std::memcpy(m.ram + 0x524bc, work.data(), work.size()); uint8_t have = 0; const int n = std::clamp<int>(work[51], 1, Sources);
  for (int i = 0; i < n; ++i) {
    const uint8_t *q = work.data() + 82 + 86 * i; if (((q[28] & 7) << 7 | (q[29] & 127)) != 512) continue; have |= uint8_t(1u << i); if (!(which >> i & 1)) continue; const uint8_t *k = kit[size_t(i)].data() + 1; std::memcpy(m.ram + 0x8008 + 36 * i, k, 36); k += 36; uint8_t *to = m.k18 + 0x480 + 0x400 * i; const auto put = [&](uint32_t w) { *to++ = uint8_t(w >> 8); *to++ = uint8_t(w); };
    for (int h = 0; h < 128; ++h) put(uint32_t(*k++) << 9); for (int b = 0; b < 64; ++b, k += 2) put((uint32_t(k[1]) << 9) + (uint32_t(k[0]) << 1)); for (int w = 0; w < 256; ++w, k += 2) put((w % 4 ? 0 : 0x8000) | ((uint32_t(k[1]) << 9) + (uint32_t(k[0]) << 2))); for (auto &x : chips.v) if (x.on && x.source == i) x.still = false;
  }
  m.ram[0x735ce] = have; tell(patchChanged); for (uint32_t i = 0; i < Sources; ++i) if (which >> i & 1) { tell(prepare, 0, i, 0x3524bc); tell(prepareAdditive, 0, i, 0x3524bc); } for (int k = 0; k < Knobs; ++k) if (knobs[size_t(k)] != 64) knob(k, knobs[size_t(k)]); harmonics();
}
void Synth::note(int n, int velocity, int key, float bend) {
  n = std::clamp(n, 0, 127); chips.striking = key; chips.strikeBend = bend; chips.last = -1; if (velocity) { chips.keyOf[size_t(n)] = key; chips.bendOf[size_t(n)] = bend; } tell(k5000::key, 0, uint32_t(n), uint32_t(std::clamp(velocity, 0, 127))); chips.striking = -1; busy = true; for (int i = 0; i < Sources && velocity; ++i) waits = std::max(waits, work[size_t(82 + 86 * i + 25)] * 26 + 8); if (!velocity || most >= Voices) return;
  for (int k = 0; k < Voices; ++k) { int count = 0; const Voice *old = nullptr; for (auto &x : chips.v) if (x.on && !x.ends) { ++count; if (x.key != key && (!old || x.age < old->age)) old = &x; } if (count <= most || !old) break; for (int i = 0; i < Voices; ++i) if (&chips.v[size_t(i)] == old) chips.trigger(0, 0x80 | i); }
}
void Synth::wheel(int v) { wheelAt = v; m.ram[0x735f8] = uint8_t(v); m.ram[0x735e8] |= 0x10; m.ram[0x46027] = 1; harmonics(); }
void Synth::pressure(int v) { pressAt = v; m.ram[0x735f6] = uint8_t(v); m.ram[0x735e8] |= 0x80; m.ram[0x46027] = 1; harmonics(); }
void Synth::knob(int k, int v) {   // as its own handlers of these controllers write them
  if (k < 0 || k >= Knobs) return; v = std::clamp(v, 1, 127); knobs[size_t(k)] = v; m.ram[0x52222 + k] = uint8_t(v); if (k == KnCutoff) m.ram[0x79ed4] = uint8_t(v); if (k == KnResonance) m.ram[0x79ec4] = uint8_t(v); if (k == KnVelocity) m.ram[0x79eb4] = uint8_t(v); m.ram[0x46006] = m.ram[0x46007] = 0; if (k >= KnLow && k <= KnEvenOdd) harmonics();
}
void Synth::harmonics() {   // LOW, HIGH, EVEN, ODD: the knobs, and wheel or touch where a source sends them there. Where in the instrument this is done was not found: by the manual's words
  for (int s = 0; s < Sources; ++s) { auto &t = chips.harm[size_t(s)]; const float eo = float(knobs[KnEvenOdd] - 64); t = {float(knobs[KnLow] - 64), float(knobs[KnHigh] - 64), std::min(0.f, eo), std::min(0.f, -eo)}; const uint8_t *q = work.data() + 82 + 86 * s; for (int k = 0; k < 4; ++k) { const int to = q[7 + 2 * k] - 16; if (to >= 0 && to < 4) t[size_t(to)] += float(q[8 + 2 * k] - 64) * float(k < 2 ? pressAt : wheelAt) / 127 * 2; } }
}
void Synth::quarter() {   // a fourth of its round: four groups of voices served, eight voices given their next cycle
  // its clock: a timer of 5001 counts of a 20 MHz clock's eighth, 2.0004 ms (from the program's own setting of its timers; the 20 MHz from its MIDI rate)
  constexpr uint32_t Clock = 20000000, Beat = 44100 * 5001 * 8; samples += Clock * Quarter; const uint32_t gone = samples >= Beat; if (gone) samples -= Beat; m.w16(0x34e9fc, m.r16(0x34e9fc) + gone); m.busy[0] &= ~chips.over; chips.over = 0; if (waits > 0) --waits; tell(delayed); tell(stragglers); for (int i = 0; i < 4; ++i) tell(service); turn = (turn + 1) & 3; uint32_t which = 0; for (int i = 0; i < Voices; ++i) { const auto &x = chips.v[size_t(i)]; if (x.on && (uint32_t(i & 3) == turn || x.fresh)) which |= 1u << i; } chips.cycles(which);
}
bool Synth::render(float *l, float *r, int n) {
  if (!busy) return false; bool any = false; while (n > 0) { if (!left) { quarter(); left = Quarter; } const int k = std::min(n, left); any |= chips.render(l, r, k); l += k; r += k; n -= k; left -= k; } if (!any && !m.busy[0] && waits <= 0) busy = false; return any || waits > 0;
}
} // namespace k5000
