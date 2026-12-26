// SPDX-License-Identifier: GPL-3.0-or-later
// PLIANT's sound (docs/PLIANT.md). Our own code. Its heart carries on from scanned synthesis (Verplank, Mathews and Shaw, 2000).
//
// The BODY is a ring of 128 masses, each tied to its neighbours by a spring that hardens as it stretches, and across the ring by a web. It moves 2756 times a second.
// A READER goes round it once in a cycle of its note and gives the height it finds there, so the body's shape is its waveform: the body may do what it likes, pitch is the
// reader's own. SLOPE is how steep the body is at that place, which is brighter. Strikes, noise, readers and all else that is pinned push the body.
//
// Everything else runs at twice the sample rate. A row holds what its module gave a sample ago, a column is the sum of its pins, so any loop closes 11 microseconds late.
#include "vault_pliant.hpp"
#include "vault_parts.hpp"
#include <array>
#include <cmath>
#include <cstring>
#include <vector>
namespace amalthea {
using namespace vault_parts;
const uint16_t plBeatSteps[PlBeats] = {0xffff, 0x8888, 0x2222, 0xaaaa, 0x9292, 0x9248, 0x8080, 0x0808, 0xb6da, 0xa4a4, 0x8a28, 0x1111, 0xe0e0, 0x9999, 0xd5b5, 0x8421};
namespace {
constexpr int N = VaultBlock, Masses = 128, Voices = 4, Every = N, Past = 16384;   // Every: samples, at twice the rate, from one step of the body to the next
constexpr float Sr = VaultRate, Fs = Sr * 2, T = 1 / Fs, Dt = 1 / VaultControlRate, Pi = 3.14159265f;
constexpr float PlaceA = .125f, PlaceB = .625f, HearA = .31f, HearB = .81f;           // where the pins push the body, where BODY A and B hear it
constexpr int LevelOf[PlRows] = {PlWave1, PlSlope1, PlWave2, PlSlope2, PlWave3, PlNoise, PlTide, PlInput, -1, -1, PlEnvelope, PlRing, PlFilter, PlShiver, PlSmear, PlStick};
constexpr float Full[PlRows] = {1.25f, 1.1f, 1.25f, 1.1f, 1.25f, .8f, 1, 1, 1, 1, 1, 1, 1.25f, 1.1f, 1.1f, 1};
inline float sin_(float p) { p -= std::floor(p + .5f); const float a = std::fabs(p), y = p * (8 - 16 * a); return y * (.775f + .225f * std::fabs(y)); }   // of a turn
inline float unit(float p) { return p - std::floor(p); }
struct Tap {   // a place on a delay line that is left for another without sliding there
  float now = 100, to = 100, f = 0; void want(float d, bool at) { if (at) { now = to = d; f = 0; } else if (f <= 0 && std::fabs(d - now) > .5f + now * .002f) { to = d; f = 1e-4f; } }
  void next() { if (f > 0 && (f += 1.f / 1800) >= 1) { now = to; f = 0; } }
};
struct Body {
  std::array<float, Masses> y{}, v{}, force{}; std::array<uint8_t, Masses> a{}, b{}; using Table = std::array<std::array<float, Masses + 3>, 2>; Table shape{}, half{}, quarter{}; int side = 0; float lift = 1; int weave = -1;   // (shapes: as they were and as they are, from the mass before the first on; `half` and `quarter`: smoothed, for high notes)
  void tie(int kind) {
    if (kind == weave) return; weave = kind; uint32_t s = 0x2545F491; auto next = [&] { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return int(s >> 9) & 127; };
    for (int i = 0; i < Masses; ++i) { int p = i, q = i; if (kind == 1) { p = i + 16; q = i - 16; } else if (kind == 2) p = q = Masses - i; else if (kind == 3) { p = next(); q = next(); } a[size_t(i)] = uint8_t(p & 127); b[size_t(i)] = uint8_t(q & 127); }
  }
  void clear() { y.fill(0); v.fill(0); force.fill(0); for (auto *t : {&shape, &half, &quarter}) for (auto &q : *t) q.fill(0); lift = 1; }
  void bump(std::array<float, Masses> &on, float place, float width, float much) {
    const float w = std::max(1.6f, width * Masses), at = unit(place) * Masses; for (int i = int(std::ceil(at - w)); float(i) < at + w; ++i) on[size_t(i & 127)] += much * (.5f + .5f * std::cos(Pi * (float(i) - at) / w));
  }
  struct Stuff { float tension, stiff, hard, web, back, damp, rub; };
  void step(const Stuff &m) {
    std::array<float, Masses> lap, slip; for (int i = 0; i < Masses; ++i) { const size_t k = size_t(i), p = size_t((i + 1) & 127), q = size_t((i - 1) & 127); lap[k] = y[p] + y[q] - 2 * y[k]; slip[k] = v[p] + v[q] - 2 * v[k]; }
    const float all = 4 * m.tension + 8 * m.web + 16 * m.stiff + m.back, k = all > 1.8f ? 1.8f / all : 1.f, te = m.tension * k, st = m.stiff * k, we = m.web * k, ba = m.back * k, keep = 1 - m.damp;
    for (int i = 0; i < Masses; ++i) {
      const size_t j = size_t(i), p = size_t((i + 1) & 127), q = size_t((i - 1) & 127); const float d1 = std::clamp(y[p] - y[j], -.8f, .8f), d2 = std::clamp(y[q] - y[j], -.8f, .8f);
      const float f = te * lap[j] + m.hard * te * (d1 * d1 * d1 + d2 * d2 * d2) - st * (lap[p] + lap[q] - 2 * lap[j]) + we * (y[a[j]] + y[b[j]] - 2 * y[j]) - ba * y[j] + m.rub * slip[j] + force[j]; v[j] = std::clamp((v[j] + f) * keep, -.6f, .6f);
    }
    float mean = 0, e = 0; for (size_t i = 0; i < Masses; ++i) { y[i] += v[i]; mean += y[i]; } mean *= 1.f / Masses; for (float &q : y) { q -= mean; e += q * q; } e = std::sqrt(e / Masses); force.fill(0);
    if (!(e < 1e6f)) { clear(); return; } if (e > .9f) { const float g = .9f / e; for (float &q : y) q *= g; for (float &q : v) q *= g; e = .9f; }
    const float want = .5f / (e + .012f); lift += (want - lift) * (want < lift ? .5f : .06f);   // (a body at rest is not blown up out of nothing)
    side ^= 1; auto &s = shape[size_t(side)]; for (int i = 0; i < Masses + 3; ++i) s[size_t(i)] = 1.6f * tanh_(y[size_t((i - 1) & 127)] * lift * .625f); auto smooth = [&](const std::array<float, Masses + 3> &from, std::array<float, Masses + 3> &to, int by) { for (int i = 0; i < Masses; ++i) { auto at = [&](int n) { return from[size_t(((i + n) & 127) + 1)]; }; to[size_t(i + 1)] = .375f * at(0) + .25f * (at(by) + at(-by)) + .0625f * (at(2 * by) + at(-2 * by)); } to[0] = to[Masses]; to[Masses + 1] = to[1]; to[Masses + 2] = to[2]; }; smooth(s, half[size_t(side)], 1); smooth(half[size_t(side)], quarter[size_t(side)], 2);
  }
  float height(float p) const { return shape[size_t(side)][size_t(int(unit(p) * Masses) & 127) + 1]; }
};
// Four voices side by side, or a left and a right: the same sums on them all
typedef float Four __attribute__((vector_size(16))); typedef int32_t Four_ __attribute__((vector_size(16))); typedef float Two __attribute__((vector_size(8))); typedef int32_t Two_ __attribute__((vector_size(8)));
// (GCC 9, the Brick's, has one word for it and Clang another)
template <int A, int B, int C, int D> inline Four weave(Four a, Four b) {
#if defined(__clang__)
  return __builtin_shufflevector(a, b, A, B, C, D);
#else
  return __builtin_shuffle(a, b, Four_{A, B, C, D});
#endif
}
inline Four both4(Two a, Two b) { Four v; std::memcpy(&v, &a, 8); std::memcpy(reinterpret_cast<char *>(&v) + 8, &b, 8); return v; }
template <class V> struct Ints; template <> struct Ints<Four> { using type = Four_; }; template <> struct Ints<Two> { using type = Two_; };
template <class V> inline V pick(typename Ints<V>::type m, V a, V b) { using I = typename Ints<V>::type; return V((m & I(a)) | (~m & I(b))); }
template <class V> inline V floors(V x) { using I = typename Ints<V>::type; const V t = __builtin_convertvector(__builtin_convertvector(x, I), V); return t - pick<V>(t > x, V{} + 1, V{}); }
template <class V> inline V kept(V x, float a, float b) { const V lo = V{} + a, hi = V{} + b; x = pick<V>(x < lo, lo, x); return pick<V>(x > hi, hi, x); }
template <class V> inline V size(V x) { return pick<V>(x < V{}, -x, x); }
template <class V> inline V sines(V p) { p -= floors<V>(p + .5f); const V a = size<V>(p), y = p * (8 - 16 * a); return y * (.775f + .225f * size<V>(y)); }
template <class V> inline V soft(V x) { x = kept<V>(x, -4.97f, 4.97f); const V q = x * x; return x * (135135 + q * (17325 + q * (378 + q))) / (135135 + q * (62370 + q * (3150 + q * 28))); }
inline Two both(float x) { return Two{x, x}; }
// Where on the body a reader is, `q` of its way round. LEAP goes over from one half to the other; ARC keeps to a quarter, there and back; KNOT is a figure that crosses itself
inline Four way(int route, Four q) {
  switch (route) { case PwTwice: return 2 * q; case PwThrice: return 3 * q; case PwFive: return 5 * q; case PwBack: return .5f - size<Four>(q - .5f); case PwLeap: return pick<Four>(q < Four{} + .5f, q, 1.75f - q); case PwArc: return .05f + .25f * (1 - size<Four>(2 * q - 1)); case PwKnot: return .5f + .21f * sines<Four>(q) + .13f * sines<Four>(3 * q + .1f); default: return q; }
}
constexpr float Turns[PlRoutes] = {1, 2, 3, 5, 1, 1, .5f, 2};                  // how many times round, about: how high its overtones lie
struct Contour { float v = 0; int stage = 0; void begin() { stage = 1; } void end() { if (stage) stage = 3; } float run(float up, float down, float hold, float out) { if (stage == 1) { v += up * 1.25f; if (v >= 1) { v = 1; stage = 2; } } else if (stage == 2) v += (hold - v) * down; else { v -= v * out; if (v < 1e-5f) { v = 0; stage = 0; } } return v; } };
struct Voice { int key = -1; float note = 60, bend = 0, velocity = .8f, pressure = 0, loud = 0, was = 0; bool down = false, held = false, sost = false; uint32_t age = 0; Contour env; float e = 0, de = 0, left = .7f, right = .7f; std::array<float, 3> p{}, d{}; std::array<float, 5> out{}; };
struct Filter { Two a{}, b{}, c{}, d{}; Two run(Two x, float g, float k, float g2, int kind) {
    const float h = 1 / (1 + g * (g + k)); const Two hi = (x - (g + k) * a - b) * h, bp = g * hi + a, lo = g * bp + b; a = 2.4f * soft<Two>((g * hi + bp) * (1 / 2.4f)); b = g * bp + lo; if (kind == PfBand) return bp * (.4f + k) * 1.2f; if (kind == PfHigh) return hi;
    if (kind == PfTwin) { const float h2 = 1 / (1 + g2 * (g2 + k)); const Two hi2 = (x - (g2 + k) * c - d) * h2, bp2 = g2 * hi2 + c, lo2 = g2 * bp2 + d; c = 2.4f * soft<Two>((g2 * hi2 + bp2) * (1 / 2.4f)); d = g2 * bp2 + lo2; return (bp + .8f * bp2) * (.35f + k); }
    const float k2 = 1.1f, h2 = 1 / (1 + g * (g + k2)); const Two hi2 = (lo - (g + k2) * c - d) * h2, bp2 = g * hi2 + c, lo2 = g * bp2 + d; c = g * hi2 + bp2; d = g * bp2 + lo2; return lo2 * (1 + .5f * (2 - k)); } };
struct Smear {   // four all-passes, then four lines that feed one another
  std::array<std::vector<float>, 4> pass, line; std::array<int, 4> pa{}, la{}; std::array<float, 4> low{};
  Smear() { const int p[4] = {211, 337, 521, 787}, l[4] = {1723, 2251, 2999, 3761}; for (size_t k = 0; k < 4; ++k) { pass[k].assign(size_t(p[k]), 0); line[k].assign(size_t(l[k]), 0); } }
  void clear() { for (auto &q : pass) std::fill(q.begin(), q.end(), 0.f); for (auto &q : line) std::fill(q.begin(), q.end(), 0.f); low.fill(0); }
  void run(float x, float y, float back, float dark, float &l, float &r) {
    float in[2] = {x, y}; for (size_t k = 0; k < 4; ++k) { float &z = pass[k][size_t(pa[k])]; const float u = in[k & 1] - .62f * z, o = z + .62f * u; z = u; in[k & 1] = o; if (++pa[k] == int(pass[k].size())) pa[k] = 0; }
    float w[4]; for (size_t k = 0; k < 4; ++k) { low[k] += (line[k][size_t(la[k])] - low[k]) * dark; w[k] = low[k]; } l = w[0] - w[2]; r = w[1] - w[3]; const float s = .5f * (w[0] + w[1] + w[2] + w[3]);
    for (size_t k = 0; k < 4; ++k) { line[k][size_t(la[k])] = (k < 2 ? in[0] : in[1]) * .5f + (s - w[k]) * back; if (++la[k] == int(line[k].size())) la[k] = 0; }
  }
};
struct Pliant final : VaultEngine {
  std::array<float, PliantParams> want{}; std::array<float, PlHole> v{};
  // the pins there are. A column's sum is taken over them, left and right; what goes from a reader straight to a reader's phase stays within its voice
  struct Pin { uint8_t row, col, made, by, beat; bool own, bright; float g, dg, k, gate; Two z; Tap tap; int hole; }; std::array<Pin, PlHoles> pin; int pins = 0, owns = 0, fast = 0;   // (a voice's own; then the quick ones; then those of the body's columns and BEND, once a sample)
  std::array<uint8_t, PlRows> row{}; int rowsUsed = 0; bool outs[2] = {}; bool wired = false, moving = false;
  std::array<Two, PlRows> x{}; std::array<float, PlRows> level{}, dlevel{}; std::array<bool, PlRows> used{}; std::array<std::vector<float>, PlRows> past; uint32_t waits = 0; int at = 0;
  Body body; float pushA = 0, pushB = 0, tense = 0, rubbed = 0; int since = 0; struct Strike { float place, much, vel; }; std::array<Strike, 8> strike{}; int strikes = 0;
  std::array<Voice, Voices> voice; std::array<float, 3> freeP{}; uint32_t ages = 0; bool sus = false; float mod = 0, express = 1, expressed = 1, lastNote = 60, interval = 0, chance = 0, quietSince = 0, press = 0, velocity = .8f; int newest = 0;
  float tideP = 0, tideWas = 0, tideTo = .3f, tide = 0, noiseLow = 0, in = 0, inTo = 0; Filter filter; std::array<float, 4096> shiver{}; int shAt = 0; Tap shTap; float shTurn = 0, shLow = 0; Smear smear; Two sm{}, sh{};
  std::array<Half, 2> half; float dcL = 0, dcR = 0, open = 0, idle = 99, loud = 0; int quietFor = 1 << 20; uint32_t rnd = 0x51A3C77; bool fresh = true, dirty = true; double sixteenth = 0; bool told = false; float bpm = 120;
  struct Slew { float x = 0, d = 0; void to(float w, bool now) { if (now) { x = w; d = 0; } else d = (w - x) / float(2 * N); } float next() { return x += d; } }; Slew out1l, out1r, out2l, out2r, vol, cut, res, drive, fold, b1, b2, b3;

  Pliant() { for (int k = 0; k < PliantParams; ++k) want[size_t(k)] = vaultPliant().param[k].def; for (auto &q : past) q.assign(Past, 0); clear(); }
  float random() { rnd ^= rnd << 13; rnd ^= rnd >> 17; rnd ^= rnd << 5; return float(int32_t(rnd)) * 4.6566129e-10f; }
  int place(int k) const { return vaultPlace(vaultPliant().param[k], v[size_t(k)]); }
  void set(int k, float x, bool now) override { if (k < 0 || k >= PliantParams) return; want[size_t(k)] = x; if (k >= PlHole) wired = false; else if (now || vaultPliant().param[k].steps) v[size_t(k)] = x; dirty = true; }

  // ---- keys
  bool playing() const { for (auto &q : voice) if (q.down || q.held) return true; return false; }
  void begin(Voice &q, int k, float n, float vel) {
    const bool quiet = q.env.stage == 0; const float b = 0; q.key = k; q.note = n; q.bend = b; q.velocity = velocity = vel; q.pressure = press = 0; q.down = true; q.held = q.sost = false; q.age = ++ages; q.env.begin(); newest = int(&q - voice.data()); if (quiet) { q.out.fill(0); }
    interval = std::clamp((n - lastNote) / 12, -1.f, 1.f); lastNote = n; chance = random(); quietSince = 0; if (strikes < int(strike.size())) strike[size_t(strikes++)] = {v[PlWhere] + v[PlScatter] * .5f * random(), v[PlForce], vel};
  }
  struct Under { int key; float note, velocity; }; std::array<Under, 12> under{}; int unders = 0;   // (one voice: the keys still down beneath the last)
  void on(int k, float n, float vel) override {
    const int most = place(PlVoices) + 1; Voice *q = nullptr; for (auto &e : voice) if (e.key == k && (e.down || e.held)) q = &e;
    if (!q && most == 1) { q = &voice[0]; if (q->down && unders < int(under.size())) under[size_t(unders++)] = {q->key, q->note, q->velocity}; }
    if (!q) for (int i = 0; i < most; ++i) if (voice[size_t(i)].env.stage == 0) { q = &voice[size_t(i)]; break; }
    if (!q) for (int pass = 0; pass < 2 && !q; ++pass) for (int i = 0; i < most; ++i) { auto &e = voice[size_t(i)]; if (pass == 0 && (e.down || e.held)) continue; if (!q || e.age < q->age) q = &e; }
    begin(*q, k, n, vel);
  }
  void drop(Voice &q) { q.down = q.held = q.sost = false; q.env.end(); }
  void off(int k, float) override {
    for (int i = 0; i < unders; ++i) if (under[size_t(i)].key == k) { for (int j = i + 1; j < unders; ++j) under[size_t(j - 1)] = under[size_t(j)]; --unders; return; }
    for (auto &q : voice) if (q.key == k && q.down) { if (unders && !sus) { const Under u = under[size_t(--unders)]; q.key = u.key; q.note = u.note; q.velocity = u.velocity; lastNote = u.note; return; } q.down = false; if (sus || q.sost) q.held = true; else drop(q); }
  }
  void sustain(bool b) override { sus = b; if (!b) for (auto &q : voice) if (q.held && !q.sost) drop(q); }
  void sostenuto(bool b) override { for (auto &q : voice) { const bool had = q.sost; q.sost = b && q.down; if (!b && had && q.held && !sus) drop(q); } }
  void portamento(bool) override {}
  void touch(int k, float p) override { for (auto &q : voice) if (k < 0 || q.key == k) q.pressure = p; press = p; }
  void bend(int k, float s) override { for (auto &q : voice) if (k < 0 || q.key == k) q.bend = s; }
  void wheel(float x) override { mod = x; }
  void expression(float x) override { express = x; }
  void letGo() override { sus = false; unders = 0; for (auto &q : voice) drop(q); }
  void quiet() override {
    sus = false; unders = strikes = 0; for (auto &q : voice) q = Voice{}; body.clear(); pushA = pushB = tense = rubbed = 0; since = 0; x.fill(Two{}); for (auto &q : past) std::fill(q.begin(), q.end(), 0.f); for (int k = 0; k < pins; ++k) pin[size_t(k)].z = Two{}; filter = Filter{}; shiver.fill(0); shLow = 0; sh = sm = Two{}; smear.clear(); for (auto &h : half) h.clear(); noiseLow = dcL = dcR = open = tide = 0; idle = 99; quietFor = 1 << 20;
  }
  void clear() override { quiet(); rnd = 0x51A3C77; ages = 0; mod = press = interval = chance = quietSince = in = inTo = loud = 0; express = expressed = 1; lastNote = 60; velocity = .8f; freeP = {.1f, .4f, .7f}; tideP = tideWas = 0; tideTo = .3f; shTurn = 0; at = shAt = 0; sixteenth = 0; told = false; std::copy(want.begin(), want.begin() + PlHole, v.begin()); wired = false; fresh = dirty = true; }
  void beat(double s, float b) override { bpm = std::clamp(b, 20.f, 400.f); told = s >= 0; if (told) sixteenth = s; }

  // ---- the pins as they stand: those that lead somewhere
  void wire() {
    uint32_t rows, columns; const float *w = want.data(); plHeard(w, rows, columns); std::array<Pin, PlHoles> old; const int had = pins; std::copy(pin.begin(), pin.begin() + had, old.begin()); pins = 0; waits = 0; owns = fast = 0; used.fill(false);
    for (int pass = 0; pass < 3; ++pass) for (int h = 0; h < PlHoles; ++h) {
      const int made = plMade(w, h); if (!made) continue; const int row = h / PlSide, c = h % PlSide, by = plBy(w, h); if (!(columns >> c & 1)) continue; const float lag = made == PmDelay ? 0 : plLag(w[PlWait + h]);
      const bool own = row <= PrWave3 && c >= PcPhase1 && c <= PcPhase3 && made != PmDelay && lag == 0 && (!by || by - 1 <= PrWave3 || made != PmTimes) && vaultPlace(vaultPliant().param[row < PrWave2 ? PlKeys1 : row < PrWave3 ? PlKeys2 : PlKeys3], w[row < PrWave2 ? PlKeys1 : row < PrWave3 ? PlKeys2 : PlKeys3]) && vaultPlace(vaultPliant().param[c == PcPhase1 ? PlKeys1 : c == PcPhase2 ? PlKeys2 : PlKeys3], w[c == PcPhase1 ? PlKeys1 : c == PcPhase2 ? PlKeys2 : PlKeys3]);
      if ((own ? 0 : (c >= PcPushA && c <= PcPushB) || (c >= PcRoute && c <= PcFriction) ? 2 : 1) != pass) continue; Pin q{}; q.gate = 1; for (int k = 0; k < had; ++k) if (old[size_t(k)].hole == h) { q = old[size_t(k)]; break; } else if (k == had - 1) q.hole = -1; if (!had) q.hole = -1; const bool anew = q.hole != h;
      q.hole = h; q.row = uint8_t(row); q.col = uint8_t(c); q.made = uint8_t(made); q.by = uint8_t(by); q.beat = uint8_t(plBeat(w, h)); q.own = own; q.bright = c <= PcOut2 || (c >= PcFilter && c <= PcSmear); q.k = lag > 0 ? 1 - std::exp(-(pass == 2 ? 2 : 1) * T / lag) : 1;
      if (made == PmDelay) { q.tap.want(std::clamp(plWait(w[PlWait + h]) * Fs, 1.f, float(Past - 700)), anew); waits |= 1u << row; } used[size_t(row)] = true; if (by) used[size_t(by - 1)] = true; if (made == PmTimes && !by) used[size_t(row)] = true;
      pin[size_t(pins++)] = q; owns += own; fast = pass == 2 ? fast : pins;
    }
    rowsUsed = 0; for (int k = 0; k < PlRows; ++k) if (used[size_t(k)]) row[size_t(rowsUsed++)] = uint8_t(k); outs[0] = columns & 1; outs[1] = columns >> 1 & 1;
    wired = true;
  }
  void depths() { for (int k = 0; k < pins; ++k) { auto &q = pin[size_t(k)]; const float x = v[PlStickX], d = std::clamp(2 * (want[size_t(PlDeepA + q.hole)] + (want[size_t(PlDeepB + q.hole)] - want[size_t(PlDeepA + q.hole)]) * x) - 1, -1.f, 1.f), to = d * std::fabs(d); if (fresh) q.g = to; q.dg = (to - q.g) / float(2 * N); if (q.made == PmDelay) q.tap.want(std::clamp(plWait(want[size_t(PlWait + q.hole)]) * Fs, 1.f, float(Past - 700)), false); } }

  void coefficients() {
    const float *p = v.data(); const bool now = fresh; if (!wired) wire(); depths();
    for (int k = 0; k < PlRows; ++k) { const float x = LevelOf[k] < 0 ? 1.f : p[LevelOf[k]], to = x * x * Full[k]; if (now) level[size_t(k)] = to; dlevel[size_t(k)] = (to - level[size_t(k)]) / float(2 * N); }
    b1.to(p[PlBend1] - .5f, now); b2.to(p[PlBend2] - .5f, now); b3.to(p[PlBend3] - .5f, now); cut.to(std::log2(plCut(p[PlCut])) + (place(PlKeyCut) ? (voice[size_t(newest)].note - 60) / 12 : 0.f), now); res.to(1.98f - 1.93f * std::sqrt(p[PlResponse]), now); drive.to(1 + 11 * p[PlDrive] * p[PlDrive], now); fold.to(p[PlFold], now);
    auto pan = [&](float x, float lv, Slew &a, Slew &b) { const float g = lv * lv * 2; a.to(g * std::min(1.f, 2 - 2 * x), now); b.to(g * std::min(1.f, 2 * x), now); }; pan(p[PlPan1], p[PlLevel1], out1l, out1r); pan(p[PlPan2], p[PlLevel2], out2l, out2r); vol.to(p[PlVolume] * p[PlVolume] * 1.5625f * expressed, now);
    dirty = false; fresh = false;
  }
  float input() const { switch (place(PlFrom)) { case PiVelocity: return velocity; case PiTouch: return press; case PiWheel: return mod; case PiHeight: return std::clamp((lastNote - 60) / 24, -1.5f, 1.5f); case PiInterval: return interval; case PiChance: return chance; case PiSince: return 1 - std::exp(-quietSince * .7f); default: return 0; } }
  Two material(const Pin &q, const std::array<Two, PlRows> &x) const {
    const Two s = x[q.row]; switch (q.made) { case PmDiode: return pick<Two>(s > Two{}, 1.5f * s, Two{}); case PmFold: return sines<Two>(s * .8f); case PmDelay: { const auto &d = past[q.row]; auto tap = [&](float t) { const int i = int(t); const float a = d[size_t((at - i) & (Past - 1))], b = d[size_t((at - i - 1) & (Past - 1))]; return a + (b - a) * (t - float(i)); }; auto from = [&](float more) { const float a = tap(q.tap.now * more); return q.tap.f > 0 ? a + (tap(q.tap.to * more) - a) * q.tap.f : a; }; const float a = from(1); return Two{a, q.bright ? from(.93f) : a}; } case PmTimes: return 1.8f * s * (q.by ? x[size_t(q.by - 1)] : s); default: return s; }
  }
  static float opened(const Pin &q, const std::array<Two, PlRows> &x) { if (!q.by || q.made == PmTimes) return 1; const int b = q.by - 1; const float s = x[size_t(b)][0]; return b == PrEnvelope ? std::clamp(s, 0.f, 1.2f) : std::clamp(.5f + .5f * s, 0.f, 1.2f); }

  void bodyStep() {
    const float *p = v.data(); auto cube = [](float x) { return x * x * x; }; Body::Stuff m; const float more = std::exp2(std::clamp(tense, -1.f, 1.f) * 5), rub = std::exp2(std::clamp(rubbed, -1.f, 1.f) * 5); m.tension = std::min(.4f, 1e-4f * std::pow(2500.f, p[PlTension]) * more); m.stiff = .04f * cube(p[PlStiff]); m.hard = 14 * p[PlHarden] * p[PlHarden]; m.web = .1f * p[PlWeb] * p[PlWeb] * std::sqrt(m.tension * 4); m.back = .03f * cube(p[PlReturn]); m.damp = std::min(.3f, 2e-5f * std::pow(3000.f, p[PlFriction]) * rub); m.rub = std::min(.14f, .0015f + .12f * p[PlFriction] * p[PlFriction] * rub);
    body.tie(place(PlWeave));
    for (int k = 0; k < strikes; ++k) { const auto &s = strike[size_t(k)]; const float much = s.much * s.much * 1.4f * (.3f + .7f * s.vel), w = (.012f + .45f * p[PlSpread] * p[PlSpread]) * (1.25f - .4f * s.vel); body.bump(body.y, s.place, w, much); if (p[PlEdge] > .01f) body.bump(body.y, s.place + .37f, w * .3f + .01f, -much * p[PlEdge] * 1.2f); } strikes = 0;
    const float scale = .035f * std::sqrt(m.tension) + .0008f; if (pushA != 0) body.bump(body.force, PlaceA, .09f, std::clamp(pushA * (1.f / Every), -2.f, 2.f) * scale * 6); if (pushB != 0) body.bump(body.force, PlaceB, .09f, std::clamp(pushB * (1.f / Every), -2.f, 2.f) * scale * 6); pushA = pushB = 0;
    body.step(m); since = 0;
  }

  bool render(float *ol, float *orr) override {
    const bool keys = playing(); if (!keys && strikes == 0 && quietFor > 8192) { body.clear(); pushA = pushB = tense = rubbed = 0; std::copy(want.begin(), want.begin() + PlHole, v.begin()); fresh = dirty = true; return false; }
    bool still = true; if (dirty) for (size_t k = 0; k < PlHole; ++k) if (v[k] != want[k]) { v[k] += (want[k] - v[k]) * (std::fabs(want[k] - v[k]) < 1e-4f ? 1.f : .14f); still &= v[k] == want[k]; }
    expressed += (express - expressed) * .1f; quietSince += Dt; if (!told) sixteenth += double(bpm) / 15 * Dt; inTo = input(); const bool loops = place(PlFrom) == PiOutput; coefficients(); if (!still) dirty = true;
    const float *p = v.data(); const int most = place(PlVoices) + 1; for (int k = most; k < Voices; ++k) if (voice[size_t(k)].down || voice[size_t(k)].held) drop(voice[size_t(k)]);
    // each voice: its contour over the block, its readers' speeds
    float newE = voice[size_t(newest)].e;
    const float up = Dt / plAttack(p[PlAttack]), down = 1 - std::exp(-Dt * 4 / plFall(p[PlDecay])), release = 1 - std::exp(-Dt * 5 / plFall(p[PlRelease])), sharp = std::min(1.f, up); static constexpr int Tunes[3] = {PlTune1, PlTune2, PlTune3}, Keys[3] = {PlKeys1, PlKeys2, PlKeys3}, Routes[3] = {PlRoute1, PlRoute2, PlRoute3}; static constexpr float Off[3] = {0, 1.2f, -1.7f};
    bool any = false; int route[3]; bool keyed[3]; float freeD[3]; const bool heard[3] = {used[PrWave1] || used[PrSlope1], used[PrWave2] || used[PrSlope2], bool(used[PrWave3])}; for (int k = 0; k < 3; ++k) { route[k] = place(Routes[k]); keyed[k] = place(Keys[k]) != 0; freeD[k] = std::min(.2f, plFree(p[Tunes[k]]) * T); }
    struct alignas(16) Lanes { float f[4]; }; Lanes e0{}, de{}, left{}, right{}, ph[3]{}, pd[3]{}, o[5]{}; const Voice *who[Voices] = {}; int lives = 0;
    for (int i = 0; i < Voices; ++i) {
      auto &q = voice[size_t(i)]; const float was = q.e; if (q.env.stage) { q.env.run(sharp, down, p[PlSustain], release); any = true; } const float e1 = q.env.v * (1 - p[PlVelocity] * (1 - q.velocity * q.velocity)); if (was <= 0 && e1 <= 0) { q.e = 0; continue; } any = true;
      const size_t n = size_t(lives); who[lives++] = &q; e0.f[n] = was; de.f[n] = (e1 - was) / float(2 * N); const float spread = most > 1 ? .22f * (float(i) - 1.5f) / 1.5f : 0; left.f[n] = std::min(1.f, 1 - spread); right.f[n] = std::min(1.f, 1 + spread);
      for (size_t k = 0; k < 3; ++k) { ph[k].f[n] = q.p[k]; pd[k].f[n] = std::min(.24f, 440 * exp2f_((q.note + q.bend - 69 + plSemis(p[Tunes[k]]) + .01f * Off[k]) * (1 / 12.f)) * T); } for (size_t k = 0; k < 5; ++k) o[k].f[n] = q.out[k];
    }
    auto load = [](const Lanes &a) { Four v; std::memcpy(&v, a.f, 16); return v; }; Four E = load(e0), P[3], O[5]; const Four dE = load(de), Le = load(left), Ri = load(right), D[3] = {load(pd[0]), load(pd[1]), load(pd[2])}; for (size_t k = 0; k < 3; ++k) P[k] = load(ph[k]); for (size_t k = 0; k < 5; ++k) O[k] = load(o[k]);
    const Body::Table *of[3][4]; const Body::Table *freeOf[3]; { auto table = [&](int k, float d) { const float high = d * Turns[route[k]]; return high < .012f ? &body.shape : high < .03f ? &body.half : &body.quarter; }; for (int k = 0; k < 3; ++k) { for (size_t n = 0; n < 4; ++n) of[k][n] = table(k, pd[k].f[n]); freeOf[k] = table(k, freeD[k]); } }
    if (keys || any) idle = 0; else idle += Dt; const float tail = used[PrSmear] ? (place(PlFreeze) ? 1.2f : .4f + plSmear(p[PlLength])) : .35f, openTo = idle < tail ? 1.f : 0.f;
    const float newD = (voice[size_t(newest)].env.v * (1 - p[PlVelocity] * (1 - velocity * velocity)) - newE) / float(2 * N);
    // what goes at one speed for the block
    const float tideD = plTide(p[PlRate]) * T; const int shape = place(PlShape), kind = place(PlKind); const float colour = 2 * p[PlColour] - 1, nk = colour < 0 ? .5f * std::pow(.006f, -colour) : .5f, thin = std::max(0.f, colour), shD = 1.7f * p[PlDepth] * p[PlDepth], shB = 1.9f * (p[PlBack] - .5f), width = .13f * p[PlWidth] * p[PlWidth]; const bool frozen = place(PlFreeze), wide = width > 1e-4f, shaken = used[PrShiver], smeared = used[PrSmear];
    const float smB = frozen ? 1.f : std::pow(.001f, .061f / plSmear(p[PlLength])), smK = frozen ? 1.f : .06f + .94f * (1 - p[PlDark]) * (1 - p[PlDark]); shTap.want(std::clamp(plShiver(p[PlTime]) * Sr, 8.f, 1800.f), quietFor > 4096); const uint16_t bit = uint16_t(0x8000 >> (int64_t(sixteenth) & 15)); const float stickY = std::clamp(2 * p[PlStickY] - 1 + mod * (place(PlFrom) == PiWheel ? 0.f : 1.f), -1.f, 1.f);
    float energy = 0, peak = 0, turned = 0, cutG = 0, cutG2 = 0; std::array<Two, PlRows> raw{}; const float gates = .006f; auto beat = [&](Pin &q, float by) { q.gate += ((plBeatSteps[q.beat] & bit ? 1.f : 0.f) - q.gate) * by; };
    for (int i = 0; i < N; ++i) {
      Two wide2[2]; Two toSh{}, toSm{};
      for (int s = 0; s < 2; ++s) {
        if (since >= Every || strikes) bodyStep(); const float mixed = float(++since) * (1.f / Every); const size_t is = size_t(body.side), was = is ^ 1;
        // the columns: every pin that is not a voice's own
        std::array<Two, PlColumns> c{}; for (int k = owns, end = s ? fast : pins; k < end; ++k) {
          auto &q = pin[size_t(k)]; const bool quick = k < fast; q.g += quick ? q.dg : 2 * q.dg; float g = q.g; if (q.beat) { beat(q, quick ? gates : 2 * gates); g *= q.gate; } if (q.by && q.made != PmTimes) g *= opened(q, x); if (q.made == PmDelay) { q.tap.next(); if (!quick) q.tap.next(); }
          Two y = material(q, x); if (q.k < 1) y = q.z += (y - q.z) * q.k; c[q.col] += y * g;
        }
        if (!s) { pushA += 2 * c[PcPushA][0]; pushB += 2 * c[PcPushB][0]; tense += (c[PcTension][0] - tense) * .04f; rubbed += (c[PcFriction][0] - rubbed) * .04f; turned = .45f * c[PcRoute][0]; }
        // the readers: four voices at once
        const float knee[3] = {b1.next(), b2.next(), b3.next()}; for (size_t k = PrWave1; k <= PrWave3; ++k) raw[k] = Two{};
        auto one = [&](int k, Four q, const Body::Table *const *t, int lanes, bool steep, Four &a, Four &u) {   // heights and slopes there: a cubic through four masses
          q = way(route[k], q); q = (q - floors<Four>(q)) * float(Masses); const Four_ at = __builtin_convertvector(q, Four_); const Four f = q - __builtin_convertvector(at, Four), g = 1 - f; Four y[4] = {}; for (int n = 0; n < lanes; ++n) { const int j = at[n] & (Masses - 1); Four A, B; std::memcpy(&A, (*t[n])[was].data() + j, 16); std::memcpy(&B, (*t[n])[is].data() + j, 16); y[n] = A + (B - A) * mixed; }
          const Four ab = weave<0, 4, 1, 5>(y[0], y[1]), cd = weave<0, 4, 1, 5>(y[2], y[3]), ef = weave<2, 6, 3, 7>(y[0], y[1]), gh = weave<2, 6, 3, 7>(y[2], y[3]), p0 = weave<0, 1, 4, 5>(ab, cd), p1 = weave<2, 3, 6, 7>(ab, cd), p2 = weave<0, 1, 4, 5>(ef, gh), p3 = weave<2, 3, 6, 7>(ef, gh);
          a = p0 * (-.5f * f * g * g) + p1 * (1 + f * f * (1.5f * f - 2.5f)) + p2 * (f * (.5f + f * (2 - 1.5f * f))) + p3 * (-.5f * f * f * g); if (steep) u = soft<Four>(9 * (p0 * (-.5f * g * (1 - 3 * f)) + p1 * (f * (4.5f * f - 5)) + p2 * (.5f + f * (4 - 4.5f * f)) + p3 * (f * (1.5f * f - 1))));
        };
        auto turn = [&](int k, Four q) { q -= floors<Four>(q); const float at = std::clamp(.5f + .92f * knee[k] + turned, .03f, .97f); return pick<Four>(q < Four{} + at, q * (.5f / at), .5f + (q - at) * (.5f / (1 - at))); };
        E += dE; Four own[3] = {}; for (int k = 0; k < owns; ++k) { auto &w = pin[size_t(k)]; w.g += w.dg; if (w.beat) beat(w, gates); const Four z = O[w.row]; Four y = w.made == PmDiode ? pick<Four>(z > Four{}, 1.5f * z, Four{}) : w.made == PmFold ? sines<Four>(z * .8f) : w.made == PmTimes ? 1.8f * z * (w.by ? O[size_t(w.by - 1)] : z) : z; own[size_t(w.col - PcPhase1)] += y * (w.g * w.gate * opened(w, x)); }
        const Four El = E * Le, Er = E * Ri; auto sum = [](Four a, Four b) { const Four t = weave<0, 1, 4, 5>(a, b) + weave<2, 3, 6, 7>(a, b); return Two{t[0] + t[1], t[2] + t[3]}; };
        for (int k = 0; k < 3; ++k) {
          if (!heard[k]) continue; const size_t j = size_t(k), w = 2 * j; const bool steep = k < 2 && used[w + 1]; const float shift = c[size_t(PcPhase1 + k)][0];
          if (keyed[k]) { if (!lives) continue; P[j] += D[j]; P[j] -= floors<Four>(P[j]); const Four q = turn(k, P[j] + kept<Four>(shift + own[j], -3, 3)); Four a, u{}, b, z{}; one(k, q, of[k], lives, steep, a, u); if (wide) one(k, q + width, of[k], lives, steep, b, z); else { b = a; z = u; } raw[w] = sum(a * El, b * Er); O[w] = a * E * level[w]; if (steep) { raw[w + 1] = sum(u * El, z * Er); O[w + 1] = u * E * level[w + 1]; } }
          else { freeP[j] = unit(freeP[j] + freeD[k]); const Four q = turn(k, Four{} + (freeP[j] + std::clamp(shift, -3.f, 3.f))) + Four{0, width, 0, 0}; const Body::Table *const t[2] = {freeOf[k], freeOf[k]}; Four a, u{}; one(k, q, t, 2, steep, a, u); raw[w] = Two{a[0], a[1]}; if (steep) raw[w + 1] = Two{u[0], u[1]}; }
        }
        // noise, tide, input, body, contour, stick
        if (used[PrNoise]) { const float w = random(); noiseLow += (w - noiseLow) * nk; raw[PrNoise] = both(noiseLow * (colour < 0 ? 1 - 3.2f * colour : 1.f) + (w - noiseLow) * thin * 1.2f); }
        if (used[PrTide]) { tideP += tideD; if (tideP >= 1) { tideP -= 1; tideWas = tideTo; tideTo = random(); } const float t = tideP; float y = 0; switch (shape) { case PtRamp: y = 1 - 2 * t; break; case PtSquare: y = t < .5f ? 1.f : -1.f; break; case PtSteps: y = tideTo; break; case PtWander: y = tideWas + (tideTo - tideWas) * t * t * (3 - 2 * t); break; default: y = sin_(t); break; } tide += (y - tide) * .02f; raw[PrTide] = both(tide); }
        in += ((loops ? .5f * (out1 + out2) : inTo) - in) * (loops ? 1.f : .01f); raw[PrInput] = both(in); auto height = [&](float at) { const auto &t = body.shape; const size_t k = size_t(at * Masses) + 1; return both(t[was][k] + (t[is][k] - t[was][k]) * mixed); }; if (used[PrBodyA]) raw[PrBodyA] = height(HearA); if (used[PrBodyB]) raw[PrBodyB] = height(HearB);
        newE += newD; raw[PrEnvelope] = both(newE); raw[PrStick] = both(stickY); if (used[PrRing]) raw[PrRing] = 4.5f * soft<Two>(c[PcRingA] * 1.2f) * soft<Two>(c[PcRingB] * 1.2f);
        // bend, then the filter
        { const float c0 = cut.next(), k = res.next(), dv = drive.next(), fo = fold.next(); if (used[PrFilter]) {
          if (!s) { const float f = std::clamp(exp2f_(c0 + std::clamp(c[PcCut][0], -2.f, 2.f) * 5), 16.f, 17000.f); cutG = tan_(Pi * f * T); cutG2 = kind == PfTwin ? tan_(Pi * std::min(17000.f, f * 2.6f) * T) : 0; } Two y = c[PcFilter] * dv; if (fo > .005f) y += (sines<Two>(y * (.16f + .9f * fo)) * 1.2f - y) * std::min(1.f, fo * 5); raw[PrFilter] = filter.run(soft<Two>(y), cutG, k, cutG2, kind); } }
        raw[PrShiver] = sh; raw[PrSmear] = sm; toSh += c[PcShiver] * .5f; toSm += c[PcSmear] * .5f;
        for (int n = 0; n < rowsUsed; ++n) { const size_t k = row[size_t(n)]; level[k] += dlevel[k]; x[k] = raw[k] * level[k]; } at = (at + 1) & (Past - 1); if (waits) for (int k = 0; k < PlRows; ++k) if (waits >> k & 1) past[size_t(k)][size_t(at)] = x[size_t(k)][0];
        // the output channels
        const float g = vol.next(); const Four o4 = 1.5f * soft<Four>(both4(c[PcOut1], c[PcOut2]) * .67f); out1 = o4[0]; out2 = o4[2]; const Two l1 = {out1l.next(), out1r.next()}, l2 = {out2l.next(), out2r.next()}; wide2[s] = (Two{o4[0], o4[1]} * l1 + Two{o4[2], o4[3]} * l2) * g;
      }
      if (shaken) {   // SHIVER: a short line heard at four moving places
        shTurn = unit(shTurn + .31f / Sr); shTap.next(); auto from = [&](float t) { const float deep = .5f * shD * std::min(1.f, 180 / t); Four d = t * Four{1, 1 + .19f * shD, 1, 1 + .23f * shD} * (1 + deep * sines<Four>(shTurn + Four{0, .37f, .25f, .62f})); d = kept<Four>(d, 2, 4000); const Four_ k = __builtin_convertvector(d, Four_); const Four f = d - __builtin_convertvector(k, Four); Four a, b; for (int n = 0; n < 4; ++n) { a[n] = shiver[size_t((shAt - k[n]) & 4095)]; b[n] = shiver[size_t((shAt - k[n] - 1) & 4095)]; } return a + (b - a) * f; };
        Four y = from(shTap.now); if (shTap.f > 0) y += (from(shTap.to) - y) * shTap.f; const float m = .5f * (toSh[0] + toSh[1]), apart = .35f * (toSh[0] - toSh[1]); shLow += ((y[0] + y[2]) * .5f - shLow) * .6f; shAt = (shAt + 1) & 4095; shiver[size_t(shAt)] = tanh_(m + shLow * shB); sh = Two{.7f * (y[0] + y[1]) + apart, .7f * (y[2] + y[3]) - apart};
      }
      if (smeared) { float l, r; smear.run(frozen ? 0 : toSm[0], frozen ? 0 : toSm[1], smB, smK, l, r); sm = Two{l, r}; }
      float a = half[0].put(wide2[0][0], wide2[1][0]), b = half[1].put(wide2[0][1], wide2[1][1]); dcL += (a - dcL) * .0022f; dcR += (b - dcR) * .0022f; a -= dcL; b -= dcR; open += (openTo - open) * (openTo > open ? .02f : .0006f); a *= open; b *= open;
      if (!std::isfinite(a + b)) { quiet(); std::fill(ol, ol + N, 0.f); std::fill(orr, orr + N, 0.f); return true; } ol[i] = a; orr[i] = b; energy += a * a + b * b; peak = std::max(peak, std::fabs(a) + std::fabs(b));
    }
    for (int n = 0; n < lives; ++n) { auto &q = *const_cast<Voice *>(who[n]); q.e = E[n] < 1e-7f ? 0 : E[n]; for (size_t k = 0; k < 3; ++k) q.p[k] = P[k][n]; for (size_t k = 0; k < 5; ++k) q.out[k] = O[k][n]; }
    loud += (std::min(1.f, std::sqrt(energy / N) * 3) - loud) * .2f; quietFor = keys || any || peak > 1e-5f || openTo > 0 ? 0 : quietFor + N; return true;
  }
  float out1 = 0, out2 = 0;
  void view(VaultState::View &q) const override {   // the notes, the contour, the stick between A and B, and the body
    q.voice.fill(0); q.note.fill(-1); for (size_t k = 0; k < Voices; ++k) if (voice[k].e > 1e-4f) { q.voice[k] = std::max(.05f, voice[k].e); q.note[k] = int8_t(std::clamp(int(std::lround(voice[k].note)), 0, 127)); } q.voice[8] = loud; q.voice[9] = voice[size_t(newest)].e; q.voice[10] = .5f + .5f * tide; q.voice[11] = float(int64_t(sixteenth) & 15) / 16;
    for (size_t k = 0; k < 64; ++k) q.form[k] = int8_t(std::clamp(int(body.shape[size_t(body.side)][2 * k + 1] * 72), -127, 127)); q.bend = 0; q.touch = press;
  }
};
} // namespace
std::unique_ptr<VaultEngine> vaultPliantEngine() { return std::make_unique<Pliant>(); }
} // namespace amalthea
