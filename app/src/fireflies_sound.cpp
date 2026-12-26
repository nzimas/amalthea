// SPDX-License-Identifier: GPL-3.0-or-later
// FIREFLIES' sound: TRAINS (fireflies_sound.hpp). After Curtis Roads' pulsar synthesis; the envelopes, the restriking and the
// crossfades are tools/fireflies/render.py's, the sketch the owner chose.
#include "fireflies_sound.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
namespace amalthea {
namespace {
constexpr float Pi = 3.14159265f, Tau = 2 * Pi;
constexpr float cyclesOf[] = {1, 1.5f, 2, 3, 4, 5, 6, 7, 8, 10, 12, 16}; constexpr int CycleKinds = 12;
constexpr int TableSize = 1024;
int cycleKind(float c) { int best = 0; for (int k = 0; k < CycleKinds; ++k) if (std::fabs(cyclesOf[k] - c) < std::fabs(cyclesOf[best] - c)) best = k; return best; }
// Every particle there is, drawn once: a waveform under a window.
struct Tables {
  std::vector<float> data; int size[CycleKinds]{}; int offset[PulseWindows][PulseWaves][CycleKinds]{};
  Tables() {
    int at = 0; for (int w = 0; w < PulseWindows; ++w) for (int v = 0; v < PulseWaves; ++v) for (int c = 0; c < CycleKinds; ++c) { size[c] = cyclesOf[c] > 5 ? 2 * TableSize : TableSize; offset[w][v][c] = at; at += size[c] + 2; }
    data.assign(size_t(at), 0.f);
    for (int w = 0; w < PulseWindows; ++w) for (int v = 0; v < PulseWaves; ++v) for (int c = 0; c < CycleKinds; ++c) {
      float *o = &data[size_t(offset[w][v][c])]; const int n = size[c]; double mean = 0, weight = 0;
      auto window = [&](float x) { switch (w) { case PwPluck: { const float a = std::min(x / .06f, 1.f); return a * a * std::exp(-5 * x) * (1 - x); } case PwDome: return std::sin(Pi * x); case PwRise: { const float y = 1 - x, a = std::min(y / .05f, 1.f); return a * a * std::exp(-4 * y) * x * 1.2f; } case PwTwin: { const float s = std::sin(Tau * x); return s * s * (x < .5f ? 1.f : .6f); } default: { const float s = std::sin(Pi * x); return s * s; } } };
      for (int k = 0; k <= n; ++k) {
        const float x = float(k) / float(n), a = Tau * cyclesOf[c] * x; float s;
        switch (v) { case PvSoft: s = .72f * std::sin(a) + .3f * std::sin(2 * a) + .16f * std::sin(3 * a); break; case PvHollow: s = .85f * std::sin(a) + .28f * std::sin(3 * a) + .14f * std::sin(5 * a); break; case PvRough: s = .55f * std::sin(a) + .4f * std::sin(1.31f * a + .4f) + .34f * std::sin(.77f * a + 1.3f) + .26f * std::sin(1.93f * a + 2.2f); break; default: s = std::sin(a); }
        o[k] = s * window(x); mean += o[k]; weight += window(x);
      }
      const float off = float(mean / std::max(1e-9, weight)); for (int k = 0; k <= n; ++k) o[k] -= off * window(float(k) / float(n)); o[n + 1] = o[n];   // (a particle leaves nothing standing)
    }
  }
};
const Tables &tables() { static const Tables t; return t; }
inline uint32_t next(uint32_t &s) { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }

constexpr PulseForm R(float x, float amp, float cyc, uint8_t win = PwBell, uint8_t wave = PvSine, float spread = 0) { return {false, x, amp, cyc, win, wave, spread}; }
constexpr PulseForm H(float hz, float amp, float cyc, uint8_t win = PwPluck, uint8_t wave = PvSine, float spread = 0) { return {true, hz, amp, cyc, win, wave, spread}; }
constexpr PulseStages Fx(uint8_t filter, float cutoff, float reso, float sweep, float fall = .3f, uint8_t drive = PdOff, float amount = 0, float bits = 0, float rate = 0, float chorus = 0) { PulseStages s; s.filter = filter; s.cutoff = cutoff; s.reso = reso; s.sweep = sweep; s.fall = fall; s.drive = drive; if (drive) s.amount = amount; s.bits = bits; s.rate = rate; s.chorus = chorus; return s; }
constexpr PulseStages Fx(uint8_t filter, float cutoff, float reso, float sweep, float fall, uint8_t drive, float amount, bool after) { auto s = Fx(filter, cutoff, reso, sweep, fall, drive, amount); s.after = after; return s; }
constexpr PulseTimbre timbres[] = {
#include "fireflies_timbres.inc"
};
constexpr int Timbres = int(sizeof timbres / sizeof *timbres);
constexpr float gains[] = {
#include "fireflies_loudness.inc"
};
constexpr float makes[] = {
#include "fireflies_makes.inc"
};

struct Particle { const float *table; float pos, inc, end, l, r; int wait; };
class Trains : public PulseVoice {
  // A layer: one train at one pitch. Another pitch is another layer.
  struct Layer {
    bool on = false, going = false; float hz = 0, gain = 1; double next = 0;                     // next: frames until its next particle
    float env = 0, from = 0, attack = .002f, fall = .1f, floor = 0, bright = 1; double since = 0; // seconds since it was struck
    float in = 1, inStep = 0, out = 1, outStep = 0;                                              // crossfades, a block each step
    float amp = 1, agree = 0, open = 0, move = 1; bool side = false; uint32_t age = 0;
    std::array<float, 4> inc{}, end{}, a{}, sp{}, air{}; std::array<const float *, 4> table{}; std::array<bool, 4> high{}; float colourWas = 99;
  };
  static constexpr int Layers = 6, Particles = 220;
  std::array<Layer, Layers> layer{}; std::array<Particle, Particles> p{}; int flying = 0; uint32_t ages = 0, chance = 1;
  PulseShape s; const PulseTimbre *t = &timbres[0]; float gain = 1;
  struct Due { PulseHit hit; bool on = false; }; std::array<Due, 4> due{}; 

  void dress(Layer &y) {   // its formants as they now stand
    const auto &tb = tables(); y.colourWas = s.colour;
    for (int k = 0; k < 4; ++k) {
      const auto &f = t->form[k]; const size_t i = size_t(k); y.a[i] = 0; if (f.amp <= 0) continue; float hz = f.x, c = s.colour, up = 1;
      if (f.fixed) { hz *= y.move * std::exp2(s.tone * .8f + s.bloom * (y.agree - .5f) * .7f); hz = std::clamp(hz, 90.f, 9000.f); }
      else hz *= y.hz;
      if (hz > 15000) continue;
      // brightness: each formant leans by where it lies. Alone a pulse is darker and thinner; in step it opens
      const float lie = std::log2(std::max(hz, 60.f) / 520.f); up = std::exp2(std::clamp((c * .62f + s.bloom * (y.agree - .55f) * .5f) * lie, -5.f, 2.2f));
      if (!f.fixed && k == 0) up = std::max(up, .5f) * (1 + s.bloom * std::max(0.f, y.agree - .5f) * .9f);   // (and it has weight)
      const int ck = cycleKind(f.cycles); y.table[i] = &tb.data[size_t(tb.offset[f.window][f.wave][ck])]; y.end[i] = float(tb.size[ck]); y.inc[i] = float(tb.size[ck]) / (cyclesOf[ck] * PulseRate / hz);
      y.high[i] = f.fixed; y.a[i] = f.amp * up * (f.fixed ? 1.5f + std::min(1.4f, std::max(0.f, hz - 1000) / 2500) : 1.f); y.sp[i] = f.spread;
    }
  }
  void begin(const PulseHit &h, float hz, float amp) {
    Layer *y = nullptr; for (auto &l : layer) if (l.on && l.going && std::fabs(l.hz - hz) < .01f * hz && l.amp > 0) y = &l;
    const float o = std::clamp(h.open + s.bloom * (h.agree * .24f - .1f), 0.f, 1.f), slow = t->attack > .05f ? 1.f : 0.f;
    if (!y) {
      const float xf = slow ? std::clamp(t->attack * 1.6f, .1f, 2.4f) : .05f; 
      y = &layer[0]; for (auto &l : layer) if (!l.on) { y = &l; break; } else if (l.env * l.out < y->env * y->out) y = &l;
      *y = Layer(); y->on = y->going = true; y->hz = hz; y->age = ++ages; y->next = h.at; y->in = slow ? 0.f : 1.f; y->inStep = slow ? float(PulseBlock) / (xf * PulseRate) : 0; 
    }
    y->from = y->env; if (y->env < .05f) y->next = h.at;          
    y->since = -double(h.at) / PulseRate; y->agree = h.agree; y->open = o;
    y->attack = slow ? t->attack : .002f + .12f * std::max(0.f, o - .5f) * 2; y->fall = (.35f / hz) * std::pow(std::max(1.5f, t->length * 900 * hz / 110), std::min(o / .75f, 1.f)); y->fall = std::clamp(y->fall, .004f, 14.f);
    y->floor = std::max(0.f, (o - .6f) / .4f) * .75f;   // (in step it is longer, brighter and doubled, so it is struck softer: agreement is not merely loud)
    y->amp = amp * h.strength * std::exp2(-s.bloom * (h.agree - .5f) * .75f);
    { const uint32_t mine = next(chance) & 3; y->move = t->set[h.move >= 0 ? uint32_t(h.move) & 3 : mine]; } dress(*y);
  }
  void strikeNow(const PulseHit &h) {
    const float slow = t->attack > .05f ? t->attack * 1.6f : .05f;
    for (auto &l : layer) if (l.on && l.going && std::fabs(l.hz - h.hz) >= .01f * h.hz && (h.second <= 0 || std::fabs(l.hz - h.second) >= .01f * h.second)) { l.going = false; l.outStep = float(PulseBlock) / (std::clamp(slow, .05f, 2.4f) * PulseRate); }
    begin(h, h.hz, h.second > 0 ? .8f : 1.f); if (h.second > 0) begin(h, h.second, .5f);
  }
 public:
  Trains() { tables(); }
  void shape(const PulseShape &n) override { if (n.voice != s.voice || n.seed != s.seed || t == &timbres[0]) { t = &timbres[std::clamp(n.voice, 0, Timbres - 1)]; gain = pulseTimbreGain(n.voice); chance = n.seed | 1; for (auto &l : layer) if (l.on && l.going && n.voice != s.voice) { l.going = false; l.outStep = float(PulseBlock) / (.3f * PulseRate); } } s = n; }
  void strike(const PulseHit &h) override { for (auto &d : due) if (!d.on) { d.hit = h; d.on = true; return; } }
  int moves() const override { auto c = chance; return int(next(c) & 3); }
  void rest() override { for (auto &l : layer) if (l.on && l.going) { l.going = false; l.floor = 0; l.from = l.env; l.since = l.attack; l.fall = std::min(l.fall, 2.2f); if (l.env > 0) l.amp *= l.env; l.env = 1; l.outStep = float(PulseBlock) / (7 * PulseRate); } }
  void quiet() override { for (auto &l : layer) l.on = false; flying = 0; for (auto &d : due) d.on = false; }
  bool render(float *L, float *Rr) override {
    std::memset(L, 0, sizeof(float) * PulseBlock); std::memset(Rr, 0, sizeof(float) * PulseBlock); for (auto &d : due) if (d.on) { d.on = false; strikeNow(d.hit); }
    bool any = false;
    for (auto &y : layer) {
      if (!y.on) continue; any = true; if (y.colourWas != s.colour) dress(y); const double period = PulseRate / double(y.hz);
      while (y.next < PulseBlock) {
        const int at = std::max(0, int(y.next)); const float frac = float(y.next - std::floor(y.next)); const float e = float(std::max(0., y.since + y.next / PulseRate));
        const float body = y.floor + (1 - y.floor) * std::exp(-e / y.fall), up = y.from > .05f || y.attack > .01f ? std::min(1.f, (e + 1e-4f) / y.attack) : 1.f; y.env = up < 1 ? y.from + (body - y.from) * up : body;
        const float br = std::exp(-e / (.5f * std::max(y.fall, .02f) + (t->attack > .05f ? t->attack * 2 : 0))), g = y.env * std::min(1.f, y.in) * y.out * y.amp * gain; y.side = !y.side;
        if (g > .0004f) for (int k = 0; k < 4; ++k) {
          const size_t i = size_t(k); if (y.a[i] <= 0 || flying >= Particles) continue; const float a = y.a[i] * g * (y.high[i] ? .25f + .75f * br : 1.f); if (a < 1e-5f) continue;
          // alone, a pulse is a point; in step it takes up room: its formants go to either side, turn about (never under 100 Hz, where it would be heard as a tremble)
          float place = y.sp[i]; if (y.hz > 100 && k) place += (y.side ? 1.f : -1.f) * t->wide * (.12f + .88f * y.agree) * .8f; place = std::clamp(place, -1.f, 1.f);
          auto &q = p[size_t(flying++)]; q.table = y.table[i]; q.inc = y.inc[i]; q.end = y.end[i]; q.pos = (1 - frac) * q.inc; q.wait = at + 1; q.l = a * std::sqrt(.5f * (1 - place)) * 1.41421356f; q.r = a * std::sqrt(.5f * (1 + place)) * 1.41421356f;
        }
        y.next += period;
      }
      y.next -= PulseBlock; y.since += double(PulseBlock) / PulseRate; if (y.in < 1) y.in = std::min(1.f, y.in + y.inStep); if (y.outStep > 0) y.out -= y.outStep;
      const float now = float(std::max(0., y.since)); if (y.out <= 0 || (y.floor <= 0 && now > y.attack && std::exp(-now / y.fall) < 2e-4f)) y.on = false;
    }
    for (int k = 0; k < flying;) {
      auto &q = p[size_t(k)]; int i = q.wait; q.wait = 0; float pos = q.pos; const float inc = q.inc, end = q.end, gl = q.l, gr = q.r; const float *tb = q.table; const int n = std::min(PulseBlock, i + int((end - pos) / inc) + 1);
      for (; i < n; ++i) { const int j = int(pos); const float x = tb[j] + (tb[j + 1] - tb[j]) * (pos - float(j)); L[i] += x * gl; Rr[i] += x * gr; pos += inc; if (pos >= end) break; }
      if (pos >= end) { q = p[size_t(--flying)]; continue; } q.pos = pos; ++k;
    }
    return any || flying > 0;
  }
};
struct Kind { const char *name; std::unique_ptr<PulseVoice> (*make)(); };
const Kind kinds[] = {{"TRAINS", [] { return std::unique_ptr<PulseVoice>(new Trains); }}};
} // namespace
int pulseKinds() { return int(sizeof kinds / sizeof *kinds); }
const char *pulseKindName(int k) { return kinds[std::clamp(k, 0, pulseKinds() - 1)].name; }
std::unique_ptr<PulseVoice> pulseVoice(int k) { return kinds[std::clamp(k, 0, pulseKinds() - 1)].make(); }
int pulseTimbres() { return Timbres; }
const PulseTimbre &pulseTimbre(int k) { return timbres[std::clamp(k, 0, Timbres - 1)]; }
int pulseTimbreOf(const char *n) { for (int k = 0; k < Timbres; ++k) if (!std::strcmp(timbres[k].name, n)) return k; return -1; }
float pulseTimbreMake(int k) { return k >= 0 && k < int(sizeof makes / sizeof *makes) ? makes[k] : 1.f; }
float pulseTimbreGain(int k) { return k >= 0 && k < int(sizeof gains / sizeof *gains) ? gains[k] : 1.f; }
} // namespace amalthea
