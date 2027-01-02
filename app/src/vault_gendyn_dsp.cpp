// SPDX-License-Identifier: GPL-3.0-or-later
// GENDYN's sound (vault_gendyn.hpp, docs/GENDYN.md). A reader goes along a strand's wave from point to point, at any place between two samples, and
// rounds off the corner it turns (vault_parts.hpp's edges), so that a line stays a line up the keyboard. As it sets out for a point, that point takes
// its step. The lengths take theirs at the start of a period, and are then made to fill the note's period to the end: the wave changes, the pitch does not.
#include "vault_gendyn.hpp"
#include "vault_parts.hpp"
#include <array>
#include <initializer_list>
#include <mutex>
namespace amalthea {
using vault_parts::exp2f_; using vault_parts::tan_;
namespace {
constexpr float Pi = 3.14159265f, BlockTime = 1 / VaultControlRate;
constexpr int Slots = GyVoices + 3;   // (three more: those that make room)
uint32_t mixed(uint32_t x) { x ^= x >> 16; x *= 0x7feb352du; x ^= x >> 15; x *= 0x846ca68bu; return x ^ x >> 16; }
float chanceOf(uint32_t a, uint32_t b) { return float(mixed(a * 2654435769u ^ mixed(b + 0x51ed27u)) >> 8) / 16777216.f; }
struct Chance { uint32_t s = 1; uint32_t next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; } float f() { return float(next() >> 8) / 16777216.f; } };
// An elastic barrier: what goes past it comes back by as much, however far it went
float mirror(float x, float lo, float hi) {
  const float w = hi - lo; if (w < 1e-6f) return lo; if (x >= lo && x <= hi) return x; float q = (x - lo) / w; q -= 2 * std::floor(q * .5f); return lo + w * (q > 1 ? 2 - q : q);
}
float drawn(const float *law, Chance &c) { const uint32_t r = c.next(); const uint32_t i = r >> 22; return law[i] + (law[i + 1] - law[i]) * float(r & 0x3fffff) * (1 / 4194304.f); }
// The same barrier for sound: a triangle, four from fold to fold, and the area under it (what is folded between two samples is averaged, not missed)
float folded(float x) { const float u = x + 1 - 4 * std::floor((x + 1) * .25f); return u < 2 ? u - 1 : 3 - u; }
float area(float x) { const float u = x + 1 - 4 * std::floor((x + 1) * .25f); return u < 2 ? u * (u * .5f - 1) : u * (3 - u * .5f) - 4; }

struct Strand {   // one of the four as the panel has it
  float level = 0, semis = 0, cents = 0, left = 1, right = 1, step = 0, walls = 1, timeStep = 0, spread = 0, tear = 0, clock = 0, length = 0, silence = 0; int points = 8, shape = 0, law = 0, join = 0, turn = 0, order = 0, timeLaw = 0, pace = 1, leap = 0;
};
struct Shape {    // a wave on its walk
  std::array<float, GyMost + 1> y{}, up{}, home{}; std::array<float, GyMost> d{}, dup{}, share{};
  int whole = 0, own = 0, lengths = 0, turn = 0, look = -1; float total = 1, spread = -1, torn = 0, mean = 0, power = .15f, fit = 1; uint32_t turns = 0;
  float at(int k) const { return turn == TnHollow ? k < own ? y[size_t(k)] : -y[size_t(k - own)] : turn == TnMirror && k >= own ? y[size_t(whole - k)] : y[size_t(k)]; }
  int lengthOf(int k) const { return turn == TnHollow ? k % lengths : turn == TnMirror ? k < lengths ? k : whole - 1 - k : k; }
};
struct Reader {   // where in it the sound is
  int strand = 0, next = 0, at = -1, points = 0, cycles = 0; float a = 0, b = 0, c = 0, t = 0, len = 0, wait = 0, owed = 0, carry = 0; std::array<float, GyMost> part{};
};
struct Field { float left = 0; bool on = true; int degree = 0; float gain = 0; };
struct Voice {
  int key = -1; float note = 60, velocity = 1, press = 0, bend = 0; bool on = false, down = false, held = false, sost = false, dying = false; uint32_t age = 0; float time = 0, fade = 1;
  std::array<std::array<Shape, 2>, GyStrands> shape; std::array<std::array<Reader, 2>, GyStrands> reader; std::array<Field, GyStrands> field; Chance chance, fieldChance;
  int stage = 0; float env = 0, level = 0, heat = 1; std::array<float, 2> turn{}, held2{}; std::array<uint32_t, 2> round{}; std::array<float, GyTargets> to{};
  std::array<std::array<float, 4>, 2> filter{}; std::array<float, 2> block{}, fold{}, side{1.f, 1.f}; float drive = 1, walk = .5f, walkUp = 0; std::array<std::array<float, GyStrands>, GyStrands> table{};
};

struct Gendyn final : VaultEngine {
  std::array<float, GendynParams> v{}; std::shared_ptr<const GyKept> kept = gyKept(); std::array<Strand, GyStrands> strand; std::array<Voice, Slots> voice; std::array<std::array<Shape, 2>, GyStrands> last{}; bool dirty = true, went = false; float norm = 1, most = 1;
  uint32_t ages = 0; int cap = GyVoices; float wheeled = 0, sliding = .5f, express = 1, bpm = 120; bool sus = false; uint16_t scaleMask_ = 0xfff; int root = 0;
  Gendyn() { for (int k = 0; k < GendynParams; ++k) v[size_t(k)] = vaultGendyn().param[k].def; }
  int place(int k) const { const auto &q = vaultGendyn().param[k]; return q.steps > 1 ? std::clamp(int(v[size_t(k)] * float(q.steps)), 0, int(q.steps) - 1) : 0; }
  void set(int k, float x, bool) override { if (k < 0 || k >= GendynParams || v[size_t(k)] == x) return; v[size_t(k)] = x; if (k < GyPulse) dirty = true; }
  void key(int mask, int r) override { scaleMask_ = uint16_t(mask & 0xfff) ? uint16_t(mask & 0xfff) : uint16_t(0xfff); root = ((r % 12) + 12) % 12; }
  void voices(int n) override { cap = std::clamp(n, 1, GyVoices); }
  void beat(double, float b) override { bpm = std::clamp(b, 20.f, 400.f); }
  void settle() override { read(); }
  void read() {
    dirty = false; float sum = 0; most = 0;
    for (int s = 0; s < GyStrands; ++s) {
      Strand &q = strand[size_t(s)]; auto x = [&](int k) { return v[size_t(gy(s, k))]; }; auto p = [&](int k) { return place(gy(s, k)); }; q.level = x(GyLevel) < .01f ? 0 : gyLevel(x(GyLevel)); q.semis = gySemis(x(GyPitch)); q.cents = gyCents(x(GyFine)); const float pan = 2 * x(GyPan) - 1; q.left = std::min(1.f, 1 - pan); q.right = std::min(1.f, 1 + pan);
      q.points = gyPoints(x(GyPoints)); q.shape = p(GyShape); q.law = p(GyLaw); q.step = gyStep(x(GyStep)); q.walls = x(GyWalls); q.join = p(GyJoin); q.turn = p(GyTurn); q.order = p(GyOrder); q.timeLaw = p(GyTimeLaw); q.timeStep = gyStep(x(GyTimeStep)); q.spread = x(GySpread); q.tear = x(GyTear); q.pace = gyPace(p(GyPace)); q.clock = gyClock(p(GyClock));
      q.length = gyLength(v[size_t(gyField(s, GfLength))]); q.silence = v[size_t(gyField(s, GfSilence))]; q.leap = gyLeap(v[size_t(gyField(s, GfLeap))]); sum += q.level * q.level; most = std::max(most, q.level);
    }
    norm = .62f / std::sqrt(std::max(sum, .01f)); most = std::max(most, .01f);
  }

  // ---- keys
  void strike(int key, float note, float velocity) {
    if (dirty) read(); const int want = std::min(cap, 1 + int(v[GyVoiceMost] * (GyVoices - .01f))); int used = 0; for (auto &o : voice) used += o.on && !o.dying;
    while (used >= want) { Voice *w = nullptr; for (auto &o : voice) if (o.on && !o.dying && (!w || (w->down && !o.down) || (w->down == o.down && o.age < w->age))) w = &o; if (!w) break; w->dying = true; --used; }
    Voice *o = nullptr; for (auto &q : voice) if (!q.on) { o = &q; break; } if (!o) for (auto &q : voice) if (q.dying && (!o || q.fade < o->fade)) o = &q; if (!o) return;
    const int memory = place(GyMemory); if (memory == MmOn) { const Voice *n = nullptr; for (auto &q : voice) if (q.on && (!n || q.age > n->age)) n = &q; if (n) { last = n->shape; went = true; } }
    *o = Voice(); o->on = o->down = true; o->key = key; o->note = note; o->velocity = std::clamp(velocity, .01f, 1.f); o->age = ++ages; const uint32_t seed = memory == MmSame ? 7u : ages; o->chance.s = mixed(seed * 2654435769u ^ 0x9d3f5u) | 1u; o->fieldChance.s = mixed(seed * 2246822519u ^ 0x31b7u) | 1u;
    if (memory == MmOn && went) o->shape = last;
    int loud = 0; for (int s = 1; s < GyStrands; ++s) if (strand[size_t(s)].level > strand[size_t(loud)].level) loud = s;
    for (int s = 0; s < GyStrands; ++s) { Field &f = o->field[size_t(s)]; const Strand &q = strand[size_t(s)]; f.on = s == loud || q.length <= 0 || o->fieldChance.f() >= q.silence; f.left = lasts(q, o->fieldChance); f.gain = f.on ? 1.f : 0.f; for (auto &r : o->reader[size_t(s)]) r.strand = r.next = s; }
    for (auto &r : o->table) for (float &p : r) { p = o->chance.f(); p = p * p * p + .02f; }   // (MARKOV: which wave follows which, drawn anew for a note)
    const int first = loud; for (auto &r : o->reader[0]) if (place(GyHow) != HwTogether) r.strand = r.next = first;
  }
  Voice *of(int key) { for (auto &o : voice) if (o.on && o.key == key && !o.dying) return &o; return nullptr; }
  void lift(Voice &o) { o.down = o.held = false; }
  void on(int key, float note, float velocity) override { for (auto &o : voice) if (o.on && o.key == key && o.down) { lift(o); o.key = -1; } strike(key, note, velocity); }
  void off(int key, float) override { for (auto &o : voice) if (o.on && o.key == key && o.down && !o.held) { if (sus || o.sost) o.held = true; else lift(o); } }
  void sustain(bool b) override { sus = b; if (!b) for (auto &o : voice) if (o.on && o.held && !o.sost) lift(o); }
  void sostenuto(bool b) override { for (auto &o : voice) if (o.on) { const bool was = o.sost; o.sost = b && o.down && !o.held; if (!b && was && o.held && !sus) lift(o); } }
  void portamento(bool) override {}   // (it never glides)
  void touch(int key, float p) override { for (auto &o : voice) if (o.on && (key < 0 || o.key == key)) o.press = p; }
  void bend(int key, float s) override { for (auto &o : voice) if (o.on && (key < 0 || o.key == key)) o.bend = s; }
  void slide(int, float x) override { sliding = x; }
  void wheel(float x) override { wheeled = x; }
  void expression(float x) override { express = x; }
  void letGo() override { sus = false; for (auto &o : voice) if (o.on) lift(o); }
  void quiet() override { for (auto &o : voice) o.on = false; sus = false; }
  void clear() override { quiet(); ages = 0; wheeled = 0; sliding = .5f; express = 1; went = false; last = {}; }

  // ---- time fields: each as long as chance has it, sounding or silent by another chance, on a step of the scale near the note
  float lasts(const Strand &q, Chance &c) const {
    if (q.length <= 0) return 1e9f; const float one = q.length * std::clamp(-std::log(1 - .9999f * c.f()), .25f, 4.f); const int p = place(GyPulse); if (!p) return std::max(.012f, one); const float beat = 60 / bpm / float(p == 1 ? 8 : p == 2 ? 4 : 2); return beat * std::max(1.f, std::round(one / beat));
  }
  float stepped(float note, int by) const {   // so many steps of the key's scale away (no key: of a pentatonic on the note itself)
    if (!by) return note; const int n = int(std::lround(note)), way = by > 0 ? 1 : -1; const bool none = scaleMask_ == 0xfff; const uint32_t mask = none ? 0x4a9u : scaleMask_; int k = n, more = std::abs(by); for (int turns = 0; more && turns < 96; ++turns) { k += way; const int pc = (((k - (none ? n : root)) % 12) + 12) % 12; more -= int(mask >> pc & 1); } return float(k) + note - float(n);
  }
  float keyed(float note, float semis) const {   // a strand's own interval: octaves as they are, others on the nearest note of the key
    const int by = int(std::lround(semis)), n = int(std::lround(note)); if (by % 12 == 0 || scaleMask_ == 0xfff) return note + semis; for (int far = 0; far < 7; ++far) for (int way : {-1, 1}) { const int k = n + by + far * way; if (scaleMask_ >> ((((k - root) % 12) + 12) % 12) & 1) return float(k) + note - float(n); } return note + semis;
  }
  float length(const Voice &o, int s, bool chain) const {   // of a period, in samples
    const Strand &q = strand[size_t(s)]; float n = stepped(o.note, o.field[size_t(s)].degree); if (!chain) n = keyed(n, q.semis) + q.cents * .01f; const float hz = 440 * exp2f_((n + o.bend + gyTune(v[GyTune]) - 69) / 12); return VaultRate / std::clamp(hz, GyLowPitch, GyTopPitch);
  }
  int cyclesOf(int s) const { return std::clamp(int(std::lround(exp2f_(strand[size_t(s)].semis / 12))), 1, 4); }   // (one after another: how often it goes round before the next)

  // ---- the walks
  float stepsNow(const Voice &o) const { return exp2f_(std::clamp(5 * (2 * v[GyHeat] - 1) * o.heat + 6 * o.to[GtSteps], -9.f, 6.f)); }
  void walked(float &x, float &up, float lo, float hi, float step, int law, bool second, Chance &c) const {
    const float r = drawn(kept->law[law], c), room = .5f * (hi - lo); if (room < 1e-5f) { x = lo; up = 0; return; } if (second) { const float b = std::min(1.f, step) * room; up = mirror(up + r * b * .35f, -b, b); x = mirror(x + up, lo, hi); } else { up = 0; x = mirror(x + r * step * room, lo, hi); }   // (second order: the walk of a step, and the step of a walk)
  }
  void dress(Shape &s, const Strand &q, int whole) const {   // its points where they begin; one that was there goes on from where it is
    const bool first = !s.whole, other = q.shape != s.look; const int was = s.own, had = s.lengths; s.whole = whole; s.turn = q.turn; s.look = q.shape; s.own = q.turn == TnWhole ? whole : q.turn == TnHollow ? whole / 2 : whole / 2 + 1; s.lengths = q.turn == TnWhole ? whole : whole / 2; s.spread = -1;
    for (int k = 0; k < s.own; ++k) { s.home[size_t(k)] = gyHome(q.shape, float(k) / float(whole), k); if (first || other || k >= was) { s.y[size_t(k)] = s.home[size_t(k)]; s.up[size_t(k)] = 0; } } for (int k = 0; k < s.lengths; ++k) if (first || other || k >= had) { s.d[size_t(k)] = gyHomeLength(q.shape, k); s.dup[size_t(k)] = 0; }
  }
  // A period begins: the lengths take their steps, and share out what there is
  void period(Voice &o, Reader &r, Shape &s, bool chain) {
    const Strand &q = strand[size_t(r.strand)]; float len = length(o, r.strand, chain); const int whole = std::clamp(gyWhole(std::min(q.points, std::max(2, int(len / 5))), q.turn), 2, GyMost); if (whole != s.whole || q.turn != s.turn || q.shape != s.look) dress(s, q, whole);
    const bool goes = s.turns % uint32_t(q.pace) == 0; ++s.turns; const float steps = stepsNow(o), wide = gySpread(std::clamp(q.spread + o.to[GtSpread], 0.f, 1.f));
    if (goes && q.timeStep > 0) for (int k = 0; k < s.lengths; ++k) walked(s.d[size_t(k)], s.dup[size_t(k)], -1, 1, std::min(1.5f, q.timeStep * steps), q.timeLaw, q.order, o.chance);
    if (goes || s.spread != wide) { s.spread = wide; for (int k = 0; k < s.lengths; ++k) s.share[size_t(k)] = exp2f_(s.d[size_t(k)] * wide); s.total = 0; for (int k = 0; k < whole; ++k) s.total += s.share[size_t(s.lengthOf(k))]; }
    // TEAR: a period longer or shorter than the note's. What would drift is taken away, so it tears and never slides
    const float hot = std::max(0.f, 2 * v[GyHeat] - 1) * o.heat, tear = std::clamp(q.tear + o.to[GtTear] + .35f * hot * hot, 0.f, 1.f);
    if (tear > .01f) { s.torn = mirror(s.torn + .8f * drawn(kept->law[q.timeLaw], o.chance), -1, 1); s.mean += (s.torn - s.mean) * std::min(.5f, len / (.025f * VaultRate)); len *= exp2f_(gyTear(tear) * .5f * (s.torn - s.mean) / 12); } else s.mean = s.torn = 0;
    len = std::max(len, float(whole) * 1.2f); const float spare = len - float(whole); float sum = 0, square = 0; for (int k = 0; k < whole; ++k) { const float p = s.share[size_t(s.lengthOf(k))] / s.total; r.part[size_t(k)] = 1 + spare * p; const float a = s.at(k), b = s.at((k + 1) % whole); if (q.join == JnHold) { sum += p * a; square += p * a * a; } else if (q.join == JnSpike) { sum += p * a * .3333f; square += p * a * a * .2f; } else { sum += p * (a + b) * .5f; square += p * (a * a + a * b + b * b) * .3333f; } }
    const float is = std::max(square - sum * sum, .002f); s.power += (is - s.power) * (s.turns == 1 ? 1.f : std::min(.3f, len / (.25f * VaultRate))); const float up = std::sqrt(.34f / std::sqrt(s.power)); s.fit = std::clamp(up * std::sqrt(up), .5f, 2.6f);   // (a thin wave about as loud as a fat one: slowly, so that it still breathes)
    r.points = whole;
  }
  void point(Voice &o, Shape &s, const Strand &q, int k) {   // the one being set out for takes its step
    if (k >= s.own || q.step <= 0 || s.turns % uint32_t(q.pace)) return; const float w = 2 * std::clamp(q.walls + o.to[GtWalls], 0.f, 1.f), h = s.home[size_t(k)]; walked(s.y[size_t(k)], s.up[size_t(k)], std::max(-1.f, h - w), std::min(1.f, h + w), std::min(1.5f, q.step * stepsNow(o)), q.law, q.order, o.chance);
  }
  int following(Voice &o, int now) {   // one after another: which wave comes next
    int there[GyStrands], n = 0; for (int s = 0; s < GyStrands; ++s) if (strand[size_t(s)].level > 0 && o.field[size_t(s)].on) there[n++] = s; if (!n) return now;
    switch (place(GyHow)) {
      case HwSeries: for (int k = 0; k < n; ++k) if (there[k] > now) return there[k]; return there[0];
      case HwWalk: { o.walkUp = mirror(o.walkUp + .05f * drawn(kept->law[LwUniform], o.chance), -.18f, .18f); o.walk = mirror(o.walk + o.walkUp, 0, 1); return there[std::min(n - 1, int(o.walk * float(n)))]; }
      case HwMarkov: { float all = 0; for (int k = 0; k < n; ++k) all += o.table[size_t(now)][size_t(there[k])]; float x = o.chance.f() * all; for (int k = 0; k < n; ++k) if ((x -= o.table[size_t(now)][size_t(there[k])]) <= 0) return there[k]; return there[n - 1]; }
      default: return there[o.chance.next() % uint32_t(n)];
    }
  }
  float chained(const Voice &o, int s) const { return strand[size_t(s)].level / most * (o.field[size_t(s)].on ? 1.f : 0.f); }
  // ---- along the wave
  void read(Voice &o, int ear, int which, bool chain, float *out) {
    Reader &r = o.reader[size_t(which)][size_t(ear)]; float z[VaultBlock + 1]; z[0] = r.carry; float add = 0; int i = 0;
    while (i < VaultBlock) {
      for (int guard = 0; r.wait <= 0; ++guard) {
        if (guard > 96) { r.wait = 1; break; } const float ago = std::min(-r.wait, 1.f);
        if (++r.at >= r.points) { r.at = 0; r.strand = chain ? r.next : which; period(o, r, o.shape[size_t(r.strand)][size_t(ear)], chain); r.next = -1; }
        Shape &s = o.shape[size_t(r.strand)][size_t(ear)]; const Strand &q = strand[size_t(r.strand)]; float from = s.at(r.at), to; if (chain) from *= s.fit * chained(o, r.strand);
        if (r.at + 1 >= r.points) {   // the last line goes to the first point of the period after it
          if (chain) { if (++r.cycles >= cyclesOf(r.strand)) { r.cycles = 0; r.next = following(o, r.strand); } else r.next = r.strand; } else r.next = which; Shape &n = o.shape[size_t(r.next)][size_t(ear)]; const Strand &m = strand[size_t(r.next)]; if (!n.whole) dress(n, m, gyWhole(std::clamp(m.points, 2, std::max(2, int(length(o, r.next, chain) / 5))), m.turn)); point(o, n, m, 0); to = n.at(0); if (chain) to *= n.fit * chained(o, r.next);
        } else { point(o, s, q, r.at + 1); to = s.at(r.at + 1); if (chain) to *= s.fit * chained(o, r.strand); }
        float len = r.part[size_t(r.at)]; if (q.clock > 0) { const float whole = q.clock * std::round((len + r.owed) / q.clock); r.owed += len - whole; len = whole; if (len <= 0) continue; } else r.owed = 0;
        const float v0 = r.a + r.len * (r.b + r.len * r.c), slope = r.b + 2 * r.len * r.c, k = 1 / len;
        switch (q.join) { case JnHold: r.a = from; r.b = r.c = 0; break; case JnArc: { const float bow = 2.4f * from * k; r.a = from; r.b = (to - from) * k + bow; r.c = -bow * k; break; } case JnSpike: r.a = from; r.b = -2 * from * k; r.c = from * k * k; break; default: r.a = from; r.b = (to - from) * k; r.c = 0; }
        if (q.clock <= 0) { const float h = r.a - v0, s1 = r.b - slope, after = 1 - ago; z[i] += h * ago * ago * .5f + s1 * ago * ago * ago * (1 / 6.f); add += s1 * after * after * after * (1 / 6.f) - h * after * after * .5f; }   // (on a clock the corners fall on samples, as they did in 1991: nothing is rounded)
        r.len = len; r.t = -r.wait; r.wait += len;
      }
      const int n = std::min(VaultBlock - i, std::max(1, int(std::ceil(r.wait)))); const float t0 = r.t, a = r.a, b = r.b, c = r.c; for (int k = 0; k < n; ++k) { const float t = t0 + float(k); z[i + k + 1] = a + t * (b + t * c); } z[i + 1] += add; add = 0; r.t += float(n); r.wait -= float(n); i += n;
    }
    r.carry = z[VaultBlock]; std::copy(z, z + VaultBlock, out);
  }

  // ---- a look at a voice
  float motion(Voice &o, int n) {
    float &t = o.turn[size_t(n)]; t += BlockTime * gyRate(v[size_t(gyMotion(n, GmRate))]); if (t >= 1) { t -= std::floor(t); ++o.round[size_t(n)]; }
    switch (place(gyMotion(n, GmShape))) { case GsFall: return 1 - 2 * t; case GsClimb: return 2 * t - 1; case GsSquare: return t < .5f ? 1.f : -1.f; case GsSteps: return 2 * chanceOf(o.round[size_t(n)] + 97u * uint32_t(n), o.age) - 1; default: return std::sin(2 * Pi * t); }
  }
  void look(Voice &o) {
    o.time += BlockTime; o.heat *= std::exp(-BlockTime / gyCool(v[GyCool])); o.to.fill(0); for (int n = 0; n < 2; ++n) { const float d = v[size_t(gyMotion(n, GmDepth))]; const float m = motion(o, n); if (d > .01f) o.to[size_t(place(gyMotion(n, GmTo)))] += m * d * d; } o.to[size_t(place(GyTouchTo))] += o.press * (2 * v[GyTouch] - 1); o.to[size_t(place(GyWheelTo))] += wheeled * (2 * v[GyWheel] - 1);
    if (o.down) { if (!o.stage) { o.env += BlockTime / gyAttack(v[GyAttack]); if (o.env >= 1) { o.env = 1; o.stage = 1; } } else { const float to = v[GySustain] * v[GySustain]; o.env = to + (o.env - to) * std::exp(-BlockTime * 4 / gyDecay(v[GyDecay])); } } else o.env *= std::exp(-BlockTime * 5 / gyDecay(v[GyRelease]));
    if (o.dying) { o.fade -= BlockTime / .006f; if (o.fade <= 0) { o.on = false; return; } } if (!o.down && o.env < 5e-5f && o.level < 5e-5f) { if (place(GyMemory) == MmOn && o.age == ages) { last = o.shape; went = true; } o.on = false; return; }
    for (int s = 0; s < GyStrands; ++s) { Field &f = o.field[size_t(s)]; const Strand &q = strand[size_t(s)]; if (q.length <= 0) { f.on = true; f.degree = 0; f.left = 0; continue; } if (f.left > 1e8f) f.left = 0; f.left -= BlockTime; if (f.left > 0) continue; f.left += lasts(q, o.fieldChance); f.on = o.fieldChance.f() >= q.silence; f.degree = q.leap ? int(std::lround(mirror(float(f.degree) + drawn(kept->law[LwGauss], o.fieldChance) * float(q.leap), -float(q.leap), float(q.leap)))) : 0; }
  }

  static void filtered(std::array<float, 4> &z, float *x, float g, float k, int kind) {
    if (kind == GkOff) return; const float h = 1 / (1 + g * (g + k)); const float narrow = 1.19f * std::sqrt(k);   // (a narrow band lets little through: some of it given back)
    auto part = [&](float in, float &p, float &q, int out) { const float hp = (in - (k + g) * p - q) * h, bp = hp * g + p, lp = bp * g + q; p = bp + hp * g; q = lp + bp * g; return out == 0 ? lp : out == 1 ? bp * narrow : hp; };
    if (kind == GkLow) for (int i = 0; i < VaultBlock; ++i) x[i] = part(part(x[i], z[0], z[1], 0), z[2], z[3], 0); else for (int i = 0; i < VaultBlock; ++i) x[i] = part(x[i], z[0], z[1], kind == GkBand ? 1 : 2); for (float &q : z) if (!std::isfinite(q)) q = 0;
  }
  bool render(float *l, float *r) override {
    if (dirty) read(); std::fill(l, l + VaultBlock, 0.f); std::fill(r, r + VaultBlock, 0.f); const bool chain = place(GyHow) != HwTogether; const float twin = v[GyTwin]; bool wide = twin > .01f; for (const auto &q : strand) wide |= q.level > 0 && q.left != q.right; const int kind = place(GyKind); const float res = kind == GkLow ? 1.42f - 1.1f * v[GyRes] : 1.42f - 1.22f * v[GyRes], keep = std::sqrt(std::max(0.f, 1 - twin)), other = std::sqrt(twin); bool any = false;
    for (auto &o : voice) {
      if (!o.on) continue; look(o); if (!o.on) continue; any = true; float x[2][VaultBlock]{}, one[GyStrands][2][VaultBlock]; bool there[GyStrands]{}; const float ring = std::clamp(v[GyRing] + o.to[GtRing], 0.f, 1.f);
      auto pair = [&](int s) { read(o, 0, s, chain, one[s][0]); if (twin > .01f) { read(o, 1, s, chain, one[s][1]); for (int i = 0; i < VaultBlock; ++i) one[s][1][i] = keep * one[s][0][i] + other * one[s][1][i]; } else std::copy(one[s][0], one[s][0] + VaultBlock, one[s][1]); };
      if (chain) { pair(0); const Strand &q = strand[size_t(o.reader[0][0].strand)]; for (int e = 0; e < 2; ++e) { float &p = o.side[size_t(e)]; const float to = e ? q.right : q.left, by = (to - p) / VaultBlock; for (int i = 0; i < VaultBlock; ++i) x[e][i] = one[0][e][i] * .62f * (p + by * float(i + 1)); p = to; } }
      else {
        for (int s = 0; s < GyStrands; ++s) { const Strand &q = strand[size_t(s)]; Field &f = o.field[size_t(s)]; if (q.level <= 0) { f.gain = 0; continue; } there[s] = true; pair(s); const float fit = o.shape[size_t(s)][0].fit, to = f.gain + ((f.on ? 1.f : 0.f) - f.gain) * .4f, by = (to - f.gain) / VaultBlock * q.level * norm * fit; float g = f.gain * q.level * norm * fit; for (int i = 0; i < VaultBlock; ++i) { g += by; one[s][0][i] *= g; one[s][1][i] *= g; } f.gain = to; }
        const float plain = 1 - ring; for (int p = 0; p < GyStrands; p += 2) {   // RING: A times B, C times D, in place of their sum
          const bool both = there[p] && there[p + 1] && ring > .003f; for (int s = p; s < p + 2; ++s) if (there[s]) for (int e = 0; e < 2; ++e) { const float g = (e ? strand[size_t(s)].right : strand[size_t(s)].left) * (both ? plain : 1.f); for (int i = 0; i < VaultBlock; ++i) x[e][i] += one[s][e][i] * g; }
          if (both) for (int e = 0; e < 2; ++e) { const float g = ring * 3.2f * .5f * (e ? strand[size_t(p)].right + strand[size_t(p + 1)].right : strand[size_t(p)].left + strand[size_t(p + 1)].left); for (int i = 0; i < VaultBlock; ++i) x[e][i] += one[p][e][i] * one[p + 1][e][i] * g; }
        }
      }
      // what is not sound goes: a wave whose points lean one way stands off the middle, and wanders
      const float hz = 440 * exp2f_((o.note - 69) / 12), low = std::min(.02f, 2 * Pi * std::clamp(hz * .25f, 12.f, 60.f) / VaultRate); const float drive = gyFold(std::clamp(v[GyFold] + o.to[GtFold], 0.f, 1.f)), calm = 1 / (1 + .06f * (drive - 1)); if (o.time <= BlockTime * 1.5f) o.drive = drive;
      const float vel = 1 - v[GyVelocity] * (1 - o.velocity), to = o.env * vel * std::clamp(1 + o.to[GtVolume], 0.f, 2.f) * o.fade, cut = std::clamp(gyCut(v[GyCut]) * exp2f_((o.note - 60) / 12 * (2 * v[GyKeysTo] - 1) + 8 * (2 * v[GyDepth] - 1) * o.env + 4 * o.to[GtFilter] + 2 * (sliding - .5f)), 20.f, 18000.f), g = tan_(std::min(Pi * cut / VaultRate, 1.3f));
      for (int e = 0; e < (wide ? 2 : 1); ++e) {
        float &b = o.block[size_t(e)], &was = o.fold[size_t(e)]; float d = o.drive; const float by = (drive - o.drive) / VaultBlock; const bool folds = drive > 1.001f || o.drive > 1.001f;
        for (int i = 0; i < VaultBlock; ++i) { b += (x[e][i] - b) * low; d += by; const float in = (x[e][i] - b) * d; if (folds) { const float gap = in - was; x[e][i] = (std::fabs(gap) > 2e-3f ? (area(in) - area(was)) / gap : folded((in + was) * .5f)) * calm; } else x[e][i] = in; was = in; }
        filtered(o.filter[size_t(e)], x[e], g, res, kind); float a = o.level; const float up = (to - o.level) / VaultBlock; float *out = e ? r : l; for (int i = 0; i < VaultBlock; ++i) { a += up; out[i] += x[e][i] * a; } if (!std::isfinite(b)) b = 0; if (!std::isfinite(was)) was = 0;
      }
      if (!wide) { for (int i = 0; i < VaultBlock; ++i) r[i] += x[0][i] * (o.level + (to - o.level) * float(i + 1) / VaultBlock); o.block[1] = o.block[0]; o.fold[1] = o.fold[0]; o.filter[1] = o.filter[0]; } o.level = to; o.drive = drive;
    }
    const float out = v[GyVolume] * v[GyVolume] * 2.2f * express; for (int i = 0; i < VaultBlock; ++i) { l[i] *= out; r[i] *= out; } return any;
  }
  // voices in the first eight; then, of the newest note: which strands sound, its heat, its envelope, both MOTIONs; the steps they stand on in `form`; their waves in `wave`
  void view(VaultState::View &w) const override {
    w.voice.fill(0); w.note.fill(-1); int n = 0; const Voice *o = nullptr; for (const auto &q : voice) if (q.on) { if (n < 8 && !q.dying) { w.voice[size_t(n)] = std::clamp(q.level, 0.f, 1.f); w.note[size_t(n++)] = int8_t(std::clamp(int(std::lround(q.note)), 0, 127)); } if (!o || q.age > o->age) o = &q; }
    if (!o) { for (size_t k = 8; k < 16; ++k) w.voice[k] = -1; w.form.fill(0); return; }
    for (int s = 0; s < GyStrands; ++s) {
      const Strand &q = strand[size_t(s)]; w.voice[size_t(8 + s)] = q.level > 0 && o->field[size_t(s)].on ? 1.f : 0.f; w.form[size_t(s)] = int8_t(o->field[size_t(s)].degree); const Shape &z = o->shape[size_t(s)][0]; int8_t *p = &w.wave[size_t(s * GyPicture)]; p[0] = int8_t(z.whole); float at = 0;
      for (int k = 0; k < z.whole; ++k) { p[1 + 2 * k] = int8_t(std::clamp(int(at / std::max(z.total, 1e-6f) * 127), 0, 127)); p[2 + 2 * k] = int8_t(std::clamp(int(z.at(k) * 127), -127, 127)); at += z.share[size_t(z.lengthOf(k))]; }
    }
    w.voice[12] = o->heat; w.voice[13] = o->env; w.voice[14] = o->turn[0]; w.voice[15] = o->turn[1];
  }
};
} // namespace

float gyHome(int shape, float x, int point) {
  switch (shape) { case ShSine: return std::sin(2 * Pi * x + .3f); case ShSaw: return 1 - 2 * x; case ShSquare: return x < .4999f ? 1.f : -1.f; case ShPulse: return x < .18f ? 1.f : -.25f; case ShPeaks: return point & 1 ? -.3f : 1.f; case ShTeeth: return point & 1 ? -1.f : 1.f; case ShRamps: return 2 * (3 * x - std::floor(3 * x + 1e-4f)) - 1; case ShFlat: return 0; default: { const float r = 2 * chanceOf(uint32_t(shape) * 131u, uint32_t(point) + 7) - 1; return r < 0 ? -std::sqrt(-r) : std::sqrt(r); } }
}
float gyHomeLength(int shape, int point) { return shape < GyNamed ? 0.f : 2 * chanceOf(uint32_t(shape) * 131u, uint32_t(point) + 900) - 1; }
std::shared_ptr<const GyKept> gyKept() {
  static std::mutex mutex; static std::weak_ptr<const GyKept> there; std::lock_guard<std::mutex> l(mutex); if (auto k = there.lock()) return k; auto k = std::make_shared<GyKept>();
  for (int i = 0; i <= 1024; ++i) {
    const double u = std::clamp(i / 1024., .0008, .9992), pi = 3.14159265358979; float *const at[] = {&k->law[0][i], &k->law[1][i], &k->law[2][i], &k->law[3][i], &k->law[4][i], &k->law[5][i], &k->law[6][i], &k->law[7][i]};
    *at[LwUniform] = float(2 * i / 1024. - 1); *at[LwCauchy] = float(std::clamp(.22 * std::tan(pi * (u - .5)), -8., 8.)); *at[LwLogistic] = float(.32 * std::log(u / (1 - u))); *at[LwHyperbolic] = float(.4 * std::log(std::tan(pi * u / 2))); *at[LwArcsine] = float(std::sin(pi * (i / 1024. - .5))); *at[LwExponential] = float(.6 * (-std::log(1 - u) - 1)); *at[LwCoin] = i < 512 ? -1.f : 1.f;
    double lo = -4, hi = 4; for (int n = 0; n < 40; ++n) { const double m = (lo + hi) / 2; (.5 * std::erfc(-m / std::sqrt(2.)) < u ? lo : hi) = m; } *at[LwGauss] = float(.55 * lo);
  }
  there = k; return k;
}
std::unique_ptr<VaultEngine> vaultGendynEngine() { return std::make_unique<Gendyn>(); }
} // namespace amalthea
