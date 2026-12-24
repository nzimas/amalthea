// SPDX-License-Identifier: GPL-3.0-or-later
// FIREFLIES' group as one instrument (fireflies_group.hpp). After the sketches in tools/fireflies/hybrid (s1b.py, s7.py).
#include "fireflies_group.hpp"
#include "fireflies_field.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
namespace amalthea {
namespace {
constexpr float Tau = 6.28318531f;
constexpr float LowBand = 80, HighBand = 13000;
inline uint32_t next(uint32_t &s) { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
inline float uni(uint32_t &s) { return float(next(s) >> 8) / 16777216.f; }
// Partials of the four objects
struct Objects {
  float ratio[PulseObjects][32];
  Objects() {
    static const float bell[32] = {1, 2, 2.4f, 3, 4, 5.04f, 6, 6.72f, 8, 9.6f, 10.7f, 12, 13.4f, 16, 17.1f, 19.2f, 20, 21.6f, 24, 25.3f, 27, 28.8f, 30, 32, 33.9f, 36, 38, 40, 43, 45, 48, 50};
    for (int k = 0; k < 32; ++k) { const float m = float(k + 1); ratio[PoString][k] = m; ratio[PoGlass][k] = std::pow(m, 1.62f); ratio[PoBell][k] = bell[k]; ratio[PoPlate][k] = 1 + .83f * std::pow(m - 1, 1.18f); }
  }
};
const Objects &objects() { static const Objects o; return o; }
float ear(float f) { return f < 500 ? std::max(.55f, std::sqrt(f / 500)) : f < 3000 ? 1 + .3f * std::log2(f / 500) / 2.585f : std::max(.8f, 1.3f - .25f * std::log2(f / 3000)); }   // how loud a frequency is heard, roughly
float inScale(float hz, uint16_t mask, int root) {   // the scale's nearest note
  const float n = 69 + 12 * std::log2(hz / 440); int best = int(std::lround(n)); float off = 99; for (int k = best - 3; k <= best + 3; ++k) if (mask >> (((k - root) % 12 + 12) % 12) & 1) if (std::fabs(float(k) - n) < off) { off = std::fabs(float(k) - n); best = k; } return 440 * std::exp2(float(best - 69) / 12);
}
} // namespace
const char *pulseObjectName(int k) { static const char *const n[] = {"STRING", "GLASS", "BELL", "PLATE"}; return n[std::clamp(k, 0, PulseObjects - 1)]; }
void groupShares(float shape, float &first, float &second) { const float w = std::clamp(shape / .6f, 0.f, 1.f) * Tau / 4; first = w > 1.55f ? 0 : std::cos(w); second = std::sin(w); }
void groupMoments(const float *phase, int n, float *o, int many) {
  float zr[GroupBodies], zi[GroupBodies], cr[GroupBodies], ci[GroupBodies]; n = std::clamp(n, 1, GroupBodies); for (int b = 0; b < n; ++b) { zr[b] = cr[b] = std::cos(Tau * phase[b]); zi[b] = ci[b] = std::sin(Tau * phase[b]); }
  for (int m = 0; m < many; ++m) { float x = 0, y = 0; for (int b = 0; b < n; ++b) { x += zr[b]; y += zi[b]; const float t = zr[b] * cr[b] - zi[b] * ci[b]; zi[b] = zr[b] * ci[b] + zi[b] * cr[b]; zr[b] = t; } o[m] = std::sqrt(x * x + y * y) / float(n); }
}
PulseGroup::PulseGroup() { objects(); }
void PulseGroup::set(const GroupSet &n) { for (int b = 0; b < GroupBodies; ++b) if (n.body[size_t(b)].voice != s.body[size_t(b)].voice || n.body[size_t(b)].seed != s.body[size_t(b)].seed) known[size_t(b)] = false; s = n; }
void PulseGroup::quiet() { for (auto &n : notes) n.on = false; taken.fill(false); used = 0; held.fill(0); known.fill(false); for (auto &h : last) h.at = -9; thirdAt = -9; clock = 0; }
void PulseGroup::move(int from, int to) {
  std::array<int, GroupBodies> was, now_{}; for (int b = 0; b < GroupBodies; ++b) was[size_t(b)] = b; pulseMoved(was, from, to); for (int b = 0; b < GroupBodies; ++b) now_[size_t(was[size_t(b)])] = b; auto to_ = [&](int b) { return b < 0 ? b : now_[size_t(b)]; };
  for (auto &n : notes) { n.body = uint8_t(to_(n.body)); n.with = int8_t(to_(n.with)); } for (auto &h : last) h.body = to_(h.body); pulseMoved(now, from, to); pulseMoved(known, from, to); pulseMoved(s.body, from, to); pulseMoved(see.petal, from, to); pulseMoved(see.from, from, to); for (auto &f : see.from) f = int8_t(to_(f)); pulseMoved(see.took, from, to); pulseMoved(see.air, from, to); see.thirdA = int8_t(to_(see.thirdA)); see.thirdB = int8_t(to_(see.thirdB));
}
// A voice of the first sound as a spectrum: its formants, in bands
PulseGroup::Colour PulseGroup::colourOf(const GroupBody &b, float hz) const {
  Colour o; const auto &t = pulseTimbre(b.voice); std::array<float, Bands> sum{}; const float step = std::log2(HighBand / LowBand) / float(Bands - 1);
  for (const auto &f : t.form) { if (f.amp <= 0) continue; const float at = std::log2(f.x * (f.fixed ? std::exp2(b.tone * .8f) : hz) / LowBand), w = std::clamp(1.7f / f.cycles, .22f, 1.4f); for (int k = 0; k < Bands; ++k) { const float d = (float(k) * step - at) / w; sum[size_t(k)] += f.amp * std::exp(-d * d); } }
  for (int k = 0; k < Bands; ++k) o.band[size_t(k)] = std::log(sum[size_t(k)] + .012f); o.decay = .35f * std::log(std::clamp(t.length, .1f, 4.f) / .6f) + (b.length - .5f) * 1.2f; return o;
}
float PulseGroup::level(const Note &n) const { float e = 0; for (int k = 0; k < n.many; ++k) { const F4 g = quads[n.quad[size_t(k)]].gain; e += g[0] * g[0] + g[1] * g[1] + g[2] * g[2] + g[3] * g[3]; } return std::sqrt(e) * n.out; }
void PulseGroup::drop(Note &n) { for (int k = 0; k < n.many; ++k) { taken[n.quad[size_t(k)]] = false; --used; } n.many = 0; n.on = false; }
// A note: n partials (f, a), each falling by itself. breath: that much of it as noise, `band` of its frequency wide.
void PulseGroup::sound(int body, int at, float *f, float *a, int n, float decay, float bend, float attack, float loud, float wide, float breath, float band, int with) {
  if (n <= 0 || loud < .002f) return;
  const int airs = breath > .04f ? std::min(8, n) : 0, tones = breath > .96f ? 0 : n; int need = (tones + 3) / 4 + (airs + 3) / 4;
  // room: the quietest notes give way, gently, while there is still room to spare
  for (int go = 0; go < 6 && used + need > GroupQuadsWanted; ++go) { Note *q = nullptr; float least = 1e9f; int going = 0; for (auto &m : notes) if (m.on) { if (m.outStep > 0) { going += m.many; continue; } const float e = level(m); if (m.since > .05 && e < least) { least = e; q = &m; } } if (used - going + need <= GroupQuadsWanted || !q) break; q->outStep = float(PulseBlock) / (.06f * PulseRate); }
  if (need > GroupQuads - used) { missed += need > 2 * (GroupQuads - used); need = GroupQuads - used; } if (need <= 0) return;
  Note *y = nullptr; for (auto &m : notes) if (!m.on) { y = &m; break; } if (!y) { ++missed; return; }
  *y = Note(); y->on = true; y->body = uint8_t(body); y->with = int8_t(with); y->wait = at; y->attack = attack;
  uint32_t fixed = 0x9e3779b9u * uint32_t(body + 1); const float f0 = f[0]; int slot = 0;
  auto quad = [&]() -> Quad & { while (taken[size_t(slot)]) ++slot; taken[size_t(slot)] = true; ++used; y->quad[size_t(y->many++)] = uint8_t(slot); return quads[size_t(slot)]; };
  auto fill = [&](int first, int count, const int *who, bool noise, float part) {
    for (int k = first; k < count && y->many < need && y->many < 12; k += 4) {
      Quad &q = quad(); q.noise = noise;
      for (int j = 0; j < 4; ++j) {
        const int i = k + j < count ? who ? who[k + j] : k + j : -1; const float hz = i < 0 ? 100 : f[i], w = Tau * hz / PulseRate, ph = uni(fixed) * Tau, side = std::clamp((uni(fixed) * 2 - 1) * wide, -1.f, 1.f), fall = decay * std::pow(std::max(1.f, hz / f0), -bend); float g = i < 0 ? 0 : a[i] * loud * part, keep = 1;
        if (noise) { const float bw = std::max(60.f, hz * band); keep = std::exp(-Tau * .5f * bw / PulseRate); g *= std::sqrt((1 - keep * keep) * 3); q.zr[j] = q.zi[j] = 0; } else { q.zr[j] = std::cos(ph); q.zi[j] = std::sin(ph); }   // (noise -1 .. 1 through a resonator, as strong as the sine it stands for)
        q.cr[j] = std::cos(w) * keep; q.ci[j] = std::sin(w) * keep; q.gain[j] = g; q.fall[j] = std::exp(-float(PulseBlock) / (std::max(.01f, fall) * PulseRate)); q.l[j] = std::sqrt(.5f * (1 - side)) * 1.41421356f; q.r[j] = std::sqrt(.5f * (1 + side)) * 1.41421356f;
      }
    }
  };
  if (airs) { int who[Most]; for (int k = 0; k < n; ++k) who[k] = k; std::partial_sort(who, who + airs, who + n, [&](int p, int q) { return a[p] > a[q]; }); std::sort(who, who + airs); fill(0, airs, who, true, breath); }
  if (tones) fill(0, tones, nullptr, false, std::sqrt(1 - breath * breath));
}
void PulseGroup::strike(const GroupStrike &h) {
  float first, second; groupShares(s.shape, first, second); const size_t b = size_t(std::clamp(h.body, 0, GroupBodies - 1)); const double at = clock + double(h.at) / PulseRate;
  // 1. the place: the group's own shape, and 2. what the ring still holds of it
  std::array<float, Most> m; groupMoments(h.phase.data(), h.bodies, m.data(), Most); for (int k = 0; k < Most; ++k) { held[size_t(k)] = s.memory * held[size_t(k)] + (1 - s.memory) * m[size_t(k)]; m[size_t(k)] = (1 - s.memory) * m[size_t(k)] + s.memory * held[size_t(k)]; }
  const bool anchor = b == 0; const int object = anchor && (s.object == PoGlass || s.object == PoPlate) ? int(PoString) : s.object;   // (the lowest keeps the ground, and the tuning)
  const float place = std::clamp(s.shape * 1.35f, 0.f, 1.f) * (anchor ? .35f : 1.f), sharp = 1.2f + .5f * s.shape, floor = h.apart ? .32f : .1f;
  float weight[Most]; for (int k = 0; k < Most; ++k) { float w = std::pow(m[size_t(k)], sharp) + .012f; if (k == 0) w = std::max(w, floor); if (k == 1) w = std::max(w, floor * .4f); weight[k] = 1 - place + place * w; }
  for (int k = 0; k < GroupPetals; ++k) see.petal[b][size_t(k)] = std::min(1.f, weight[k]) * second;
  // 3. colour: its own, or its neighbour's on the ring, a step at each strike
  const auto &o = s.body[b]; const Colour own = colourOf(o, h.hz); int from = -1; for (int j = 0; j < int(b) && j < h.bodies; ++j) if (std::cos(Tau * (h.phase[size_t(j)] - h.phase[b])) > .93f && known[size_t(j)]) { from = j; break; }
  const float share = from >= 0 && !h.apart ? s.share : 0; Colour &c = now[b]; if (!known[b]) { c = own; known[b] = true; }
  auto step = [&](float &v, float mine, float theirs) { v += .7f * (mine + (theirs - mine) * share - v); }; for (int k = 0; k < Bands; ++k) step(c.band[size_t(k)], own.band[size_t(k)], from >= 0 ? now[size_t(from)].band[size_t(k)] : 0); step(c.decay, own.decay, from >= 0 ? now[size_t(from)].decay : 0);
  see.from[b] = int8_t(share > 0 ? from : -1); see.took[b] += .7f * (share - see.took[b]);
  if (second <= .01f) return;
  const auto &t = pulseTimbre(o.voice); const float open = std::clamp(s.open, 0.f, 1.f), slow = std::max(t.attack > .05f ? t.attack : 0.f, open > .6f ? (open - .6f) * 2.2f : 0.f);
  static const float rings[] = {1, 1.45f, 1.25f, .42f}, bends[] = {.3f, .4f, .45f, .5f}; const float decay = std::clamp(.1f * std::exp2(open * 6.2f) * std::exp(c.decay) * rings[object], .09f, 7.f);
  const float *ratio = objects().ratio[object]; const float bandStep = std::log2(HighBand / LowBand) / float(Bands - 1), flat = .7f * s.shape;
  auto spectrum = [&](float hz, float *f, float *a, int most) {
    int n = 0; float top = 0; for (int k = 0; k < Most; ++k) {
      const float x = hz * ratio[k]; if (x > 12500) break; const float where = std::clamp(std::log2(x / LowBand) / bandStep, 0.f, float(Bands) - 1.001f); const int i = int(where); const float e = c.band[size_t(i)] + (c.band[size_t(i + 1)] - c.band[size_t(i)]) * (where - float(i)), m1 = std::log(float(k + 1));
      f[n] = x; a[n] = weight[k] * std::exp(e * (1 - flat) - m1 * (.25f + .8f * flat)) * std::exp2(std::clamp(s.colour * (.62f - .3f * s.shape) * std::log2(std::max(x, 60.f) / 520), -5.f, 2.2f)); top = std::max(top, a[n]); ++n;
    }
    float edge = top * .006f; for (int go = 0; go < 20; ++go) { int many = 0; for (int k = 0; k < n; ++k) many += a[k] >= edge; if (many <= most) break; edge *= 1.35f; }
    int to = 0; float e = 0; for (int k = 0; k < n; ++k) if (a[k] >= edge && to < most) { f[to] = f[k]; a[to] = a[k]; e += a[k] * a[k] * ear(f[k]) * ear(f[k]); ++to; } const float g = 1 / std::sqrt(std::max(1e-12f, e)); for (int k = 0; k < to; ++k) a[k] *= g; return to;
  };
  // 5. air: the less they agree, the more of it is breath, and the wider, in steps
  const float loose = std::max(0.f, 1 - h.gathered * 1.1f), breath = std::clamp(s.air * loose * (anchor ? .4f : 1.f) * 1.25f, 0.f, 1.f), band = h.gathered < .35f ? .3f : h.gathered < .6f ? .15f : .06f; see.air[b] = breath * second;
  // its earlier notes: three at most
  int mine = 0; for (auto &n : notes) mine += n.on && n.body == b && n.outStep == 0; while (mine >= 3) { Note *old = nullptr; for (auto &n : notes) if (n.on && n.body == b && n.outStep == 0 && (!old || n.since > old->since)) old = &n; old->outStep = float(PulseBlock) / ((slow > .05f ? .9f : .2f) * PulseRate); --mine; }
  float f[Most], a[Most]; const float loud = .32f * (1 + .7f * std::clamp((open - .42f) / .4f, 0.f, 1.f)) * second * h.strength; int n = spectrum(h.hz, f, a, h.bodies > 6 ? 16 : 20); const float attack = std::max(.002f, slow);
  Heard me; me.at = at; me.body = int(b); { int who[Most]; for (int k = 0; k < n; ++k) who[k] = k; const int q = std::min(5, n); std::partial_sort(who, who + q, who + n, [&](int p, int r) { return a[p] > a[r]; }); me.many = q; for (int k = 0; k < q; ++k) { me.f[size_t(k)] = f[who[k]]; me.a[size_t(k)] = a[who[k]]; } }
  sound(int(b), h.at, f, a, n, decay, bends[object], attack, loud * (h.second > 0 ? .85f : 1.f), .7f, breath, band);
  if (h.second > 0) { n = spectrum(h.second, f, a, 8); sound(int(b), h.at, f, a, n, decay, bends[object], attack, loud * .45f, .9f, 0, 0); }
  // 4. a third sound, of two that land together: the richer and the longer, the closer they land. Now and then, not at each
  if (s.third > .01f && at - thirdAt > .45) {
    const Heard *with = nullptr; for (const auto &q : last) if (q.body != int(b) && at - q.at >= 0 && at - q.at < .045 && (!with || q.at > with->at)) with = &q;
    if (with) {
      const float close = 1 - float(at - with->at) / .045f; float tf[25], ta[25]; int k = 0;
      for (int i = 0; i < me.many; ++i) for (int j = 0; j < with->many; ++j) { float x = me.f[size_t(i)] + with->f[size_t(j)]; const float w = me.a[size_t(i)] * with->a[size_t(j)] * (i + j < 9 * close ? 1.f : .12f); if (x > 11000) continue; if (x < 2200) x = inScale(x, s.mask, s.root); int same = -1; for (int q = 0; q < k; ++q) if (std::fabs(tf[q] - x) < x * .004f) same = q; if (same >= 0) ta[same] += w; else { tf[k] = x; ta[k++] = w; } }
      std::array<int, 25> who; for (int i = 0; i < k; ++i) who[size_t(i)] = i; std::sort(who.begin(), who.begin() + k, [&](int p, int q) { return ta[p] > ta[q]; }); const int q = std::min(k, 16); std::sort(who.begin(), who.begin() + q, [&](int p, int r) { return tf[p] < tf[r]; }); float e = 0; for (int i = 0; i < q; ++i) { f[i] = tf[who[size_t(i)]]; a[i] = ta[who[size_t(i)]]; e += a[i] * a[i] * ear(f[i]) * ear(f[i]); } for (int i = 0; i < q; ++i) a[i] /= std::sqrt(std::max(1e-12f, e));
      if (close > .08f && q) { thirdAt = at; sound(int(b), h.at, f, a, q, .35f + 2.2f * close, .3f, .02f + .03f * (1 - close), loud * s.third * (.35f + .65f * close), 1, 0, 0, with->body); ++see.thirds; see.thirdA = int8_t(with->body); see.thirdB = int8_t(b); }
    }
  }
  last[size_t(lastAt)] = me; lastAt = (lastAt + 1) % int(last.size());
}
bool PulseGroup::render(float (*L)[PulseBlock], float (*R)[PulseBlock]) {
  bool any = false; const F4 perFrame = {1.f / PulseBlock, 1.f / PulseBlock, 1.f / PulseBlock, 1.f / PulseBlock};
  for (auto &n : notes) {
    if (!n.on) continue; any = true; float l[PulseBlock], r[PulseBlock]; std::memset(l, 0, sizeof l); std::memset(r, 0, sizeof r); const int from = n.wait; n.wait = 0; int kept = 0;
    for (int k = 0; k < n.many; ++k) {
      const uint8_t id = n.quad[size_t(k)]; Quad &q = quads[id]; F4 zr = q.zr, zi = q.zi, g = q.gain; const F4 cr = q.cr, ci = q.ci, to = g * q.fall, step = (to - g) * perFrame, pl = q.l, pr = q.r;
      if (q.noise) for (int i = from; i < PulseBlock; ++i) { F4 e; for (int j = 0; j < 4; ++j) e[j] = float(int32_t(hiss[j] = hiss[j] * 1664525u + 1013904223u)) * 4.6566e-10f; const F4 x = zr * cr - zi * ci + e; zi = zr * ci + zi * cr; zr = x; g += step; const F4 v = zr * g, a = v * pl, b = v * pr; l[i] += a[0] + a[1] + a[2] + a[3]; r[i] += b[0] + b[1] + b[2] + b[3]; }
      else { for (int i = from; i < PulseBlock; ++i) { const F4 x = zr * cr - zi * ci; zi = zr * ci + zi * cr; zr = x; g += step; const F4 v = zi * g, a = v * pl, b = v * pr; l[i] += a[0] + a[1] + a[2] + a[3]; r[i] += b[0] + b[1] + b[2] + b[3]; }
        const F4 fix = (F4{3, 3, 3, 3} - (zr * zr + zi * zi)) * F4{.5f, .5f, .5f, .5f}; zr *= fix; zi *= fix; }   // (kept on its circle)
      q.zr = zr; q.zi = zi; q.gain = to; const float most = std::max(std::max(to[0], to[1]), std::max(to[2], to[3])); if (most < 1e-4f) { taken[id] = false; --used; } else n.quad[size_t(kept++)] = id;
    }
    n.many = kept; float *lo = L[n.body], *ro = R[n.body], *const lw = n.with >= 0 ? L[n.with] : nullptr, *const rw = n.with >= 0 ? R[n.with] : nullptr; float out = n.out; const float down = n.outStep / PulseBlock;
    for (int i = from; i < PulseBlock; ++i) { float e = out; const float t = float(n.since) + float(i - from) / PulseRate; if (t < n.attack) { const float x = std::sin(std::min(1.f, t / n.attack) * Tau / 4); e *= x * x; } out = std::max(0.f, out - down); if (lw) { e *= .5f; lw[i] += l[i] * e; rw[i] += r[i] * e; } lo[i] += l[i] * e; ro[i] += r[i] * e; }   // (a third sound: half in each of the two it came of)
    n.out = out; n.since += double(PulseBlock - from) / PulseRate; if (!n.many || n.out <= 0) drop(n);
  }
  clock += double(PulseBlock) / PulseRate; return any;
}
} // namespace amalthea
