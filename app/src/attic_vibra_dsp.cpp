// SPDX-License-Identifier: GPL-3.0-or-later
// VIBRA (docs/VIBRA.md): eleven resonators, the sound coming in as the exciter, after a study of Audio Damage's Tessera.
// The models are the published ones; everything here is written for ATTIC, nothing of the plug-in's copied.
//   KARPLUS, STRING       a string as a delay line one period long that feeds itself through a filter (Karplus and
//                         Strong; Jaffe and Smith). STRING adds a stiff string's dispersion (four allpasses, STIFFNESS)
//                         and is picked up at POSITION.
//   the nine bodies       banded waveguides (Essl and Cook): each partial has a delay line of its own, one period long,
//                         closed through a band-pass on its frequency (BANDWIDTH).
//   a unit (up to eight)  one resonator: PITCH (in a key it snaps to it), MODEL, DECAY, DAMPING, BRIGHTNESS, GAIN, SPREAD.
//   the module            STIFFNESS, POSITION, BANDWIDTH, DIFFUSION (allpasses before and after), INPUT, TRANSPOSE;
//                         LEVEL, MIX.
// What the loops' filters add to their length and take from their gain is worked out and given back, so a pitch is the
// pitch asked for and DECAY the seconds to fall by 60 dB. Every loop saturates softly: a tone on a resonance cannot run
// away.
#include "attic_units.hpp"
#include <array>
#include <cstring>
#include <memory>
namespace amalthea {
namespace attic {
namespace {
enum VibraParam { VActive, VPitch, VModel, VDecay, VDamping, VBrightness, VGain, VSpread, VStiffness, VPosition, VBandwidth, VDiffusion, VInput, VTranspose, VLevel, VMix };
enum VibraModel { MKarplus, MString, MBodies, Models = 11 };
constexpr int Partials = 6, Ring = 4096, Mask = Ring - 1, Stages = 4;
constexpr float Pi = 3.14159265f, Fall60 = 6.9077553f;   // (ln 1000)

struct Body { int count; float ratio[Partials]; };
const Body bodies[Models - MBodies] = {
  {4, {1, 2.756f, 5.404f, 8.933f}},                    // BAR: a uniform bar, its ends free
  {4, {1, 4.02f, 10.719f, 18.07f}},                    // TUNED BAR: undercut, as a marimba's
  {6, {1, 2.32f, 4.25f, 6.63f, 9.38f, 12.22f}},        // GLASS
  {4, {1, 2.83f, 5.4f, 8.97f}},                        // BOWL
  {6, {1, 1.594f, 2.136f, 2.296f, 2.653f, 2.918f}},    // MEMBRANE
  {6, {0.5f, 1, 1.189f, 1.5f, 2, 2.514f}},             // BELL: hum, prime, tierce, quint, nominal
  {6, {1, 2.5f, 4, 5, 6.5f, 9}},                       // PLATE
  {4, {1, 6.267f, 17.548f, 34.387f}},                  // CLAMPED: a bar held at one end
  {6, {1, 3, 5, 7, 9, 11}},                            // TUBE: closed at one end, the odd partials
};

// One below +-1.5, level above; no division (the A53's are dear).
inline float soft(float x) { x = std::clamp(x, -1.5f, 1.5f); return x - (4.f / 27) * x * x * x; }

// A partial's loop: its delay, what goes in, what comes back, its place in the sum, and its band-pass.
struct Partial { float delay = 0, in = 0, back = 0, weight = 0, a1 = 0, a2 = 0, a3 = 0, k = 0; };
struct String { float delay = 0, pick = 0, in = 0, back = 0, loss = 0, stiff = 0, tone = 0; bool stages = false; };
struct Coefs { std::array<Partial, Partials> partial; String string; };

struct Cell {
  float ring[Partials][Ring];
  float s1[Partials], s2[Partials];
  float low, dc, tone, apIn[Stages], apOut[Stages];
  int at;
  uint32_t block, epoch;   // the last block it played, the model's turn it belongs to
  bool dirty;
  void clear() { std::memset(static_cast<void *>(this), 0, sizeof *this); }
};

// An allpass: y = stored - g (x + g stored); the line as long as it needs.
struct Allpass {
  std::vector<float> line;
  size_t at = 0;
  void prepare(float samples) { line.assign(size_t(std::max(1.f, samples)), 0.f); at = 0; }
  void clear() { std::fill(line.begin(), line.end(), 0.f); }
  float run(float x, float g) {
    const float held = line[at], in = x + g * held;
    line[at] = in;
    if (++at == line.size()) at = 0;
    return held - g * in;
  }
};

class VibraModule final : public UnitEffect {
public:
  VibraModule() : UnitEffect(AkVibra) {}

private:
  struct Unit {
    int model = -1;          // the one sounding
    uint32_t epoch = 1;      // moved on with every change of model: the cells start empty
    float fade0 = 1, fade1 = 1;
    bool known = false;      // `now` holds the block before's
    Coefs was, now;
    std::array<float, 10> asked{};   // what `now` was worked out from
  };

  void prepared() override {
    cells.reset(new Cell[size_t(EffectUnits * C)]());
    for (auto &u : units) u = Unit{};
    tick = 1;
    // (the reverb diffusers' published lengths, at 29761 Hz; every pair of channels a little longer than the one before)
    for (int c = 0; c < C; ++c) {
      const float m = sr / 29761.f * (1 + 0.07f * float(c / 2));
      before[c][0].prepare(142 * m); before[c][1].prepare(107 * m);
      after[c].prepare((c & 1 ? 277 : 379) * m);
    }
    diff0 = diff1 = 0;
    diffusing = false;
  }

  void begin(ParamSource &P, int n) override {
    if (++tick == 0) tick = 1;
    diff0 = diff1;
    diff1 = std::clamp(P.value(slot(VDiffusion), 0), 0.f, 1.f);
    if (diff1 < 1e-3f) diff1 = 0;
    const bool was = diffusing;
    diffusing = diff0 > 0 || diff1 > 0;
    if (!diffusing) return;
    if (!was) for (int c = 0; c < C; ++c) { before[c][0].clear(); before[c][1].clear(); after[c].clear(); }
    for (int c = 0; c < C; ++c)
      for (int k = 0; k < n; ++k) {
        const float d = amount(k, n), g = 0.75f * d, x = dry[c][k];
        excite[c][k] = x + through(d) * (before[c][1].run(before[c][0].run(x, g), g) - x);
      }
  }
  // DIFFUSION at sample k; and how much of the sound goes through the allpasses (all of it from a quarter up: below,
  // they come in without the sound jumping back by their length).
  float amount(int k, int n) const { return diff0 + (diff1 - diff0) * float(k + 1) / float(n); }
  static float through(float d) { return std::min(1.f, 4 * d); }
  const float *input(int c) override { return diffusing ? excite[c] : dry[c]; }
  void end(float (*wet)[Block], int n) override {
    if (!diffusing) return;
    for (int c = 0; c < C; ++c)
      for (int k = 0; k < n; ++k) { const float d = amount(k, n), x = wet[c][k]; wet[c][k] = x + through(d) * (after[c].run(x, 0.75f * d) - x); }
  }

  void unit(ParamSource &P, int u, bool fresh) override {
    Unit &z = units[u];
    const int want = std::clamp(int(std::lround(P.value(slot(VModel, u), u))), 0, Models - 1);
    if (fresh || z.model < 0 || (z.model != want && z.fade1 <= 0)) {   // a resonator of another kind: empty, struck from here on
      z.model = want; z.known = false; z.fade1 = 1;
      if (++z.epoch == 0) z.epoch = 1;
    }
    z.fade0 = z.fade1;
    z.fade1 = std::clamp(z.fade1 + (z.model == want ? 0.25f : -0.25f), 0.f, 1.f);   // (the old one gone in four blocks, 6 ms)
    const float note = keyNote(P, P.value(slot(VPitch, u), u) + P.value(slot(VTranspose), u));
    const std::array<float, 10> ask{{
      float(z.model), std::clamp(440.f * std::exp2((note - 69) / 12), 20.f, 0.2f * sr),
      std::clamp(P.value(slot(VDecay, u), u), 0.01f, 60.f), std::clamp(P.value(slot(VDamping, u), u), 0.f, 1.f),
      std::clamp(P.value(slot(VBrightness, u), u), 0.f, 1.f), std::clamp(P.value(slot(VStiffness), u), 0.f, 1.f),
      std::clamp(P.value(slot(VPosition), u), 0.f, 1.f), std::clamp(P.value(slot(VBandwidth), u), 4.f, 400.f),
      P.value(slot(VInput), u), 0.f}};
    z.was = z.now;
    if (!z.known || ask != z.asked) {
      z.asked = ask;
      const float drive = dbToGain(ask[8]);
      if (z.model < MBodies) tuneString(z.now.string, z.model == MString, ask, drive); else tuneBody(z.now.partial, bodies[z.model - MBodies], ask, drive);
    }
    if (!z.known) { z.was = z.now; z.known = true; }
  }

  // A string's loop. The filter's and the allpasses' delay at its pitch come off the line; the filter's loss there is
  // made up (never past a loop of one: a heavily damped string dies sooner than DECAY).
  void tuneString(String &s, bool wave, const std::array<float, 10> &v, float drive) const {
    const float hz = v[1], seconds = v[2], damping = v[3], w = 2 * Pi * hz / sr, period = sr / hz;
    // the filter: its memory straight from DAMPING (KARPLUS), or a cutoff from 0.4 of the rate down to 80 Hz (STRING)
    const float p = wave ? std::exp(-2 * Pi * std::exp(std::log(0.4f * sr) * (1 - damping) + std::log(80.f) * damping) / sr) : 0.98f * damping;
    const float kept = (1 - p) / std::sqrt(1 + p * p - 2 * p * std::cos(w));
    const float late = std::atan2(p * std::sin(w), 1 - p * std::cos(w)) / w;
    float spread = 0;
    s.stages = wave && 0.3f * period >= Stages;   // (no room for them in a line this short)
    s.stiff = 0;
    if (s.stages) {
      const float slow = std::min(0.3f * period / Stages, 1 + 11 * v[5]);   // a stage's delay at the bottom, samples
      s.stiff = (1 - slow) / (1 + slow);
      spread = Stages * (1 - 2 / w * std::atan2(s.stiff * std::sin(w), 1 + s.stiff * std::cos(w)));
    }
    const float turn = std::exp(-Fall60 * period / (seconds * sr));
    s.back = std::min(0.99995f, turn / kept);
    s.delay = std::clamp(period - late - spread, 2.f, float(Ring * 5 / 8));
    s.pick = period * (0.02f + 0.48f * v[6]);
    s.in = drive * std::sqrt(2 * (1 - std::min(turn, s.back * kept)));   // (noise in comes out about as loud whatever DECAY is)
    s.loss = 1 - p;
    s.tone = 2 * v[4] - 1;
  }
  // A body's loops. Once round is the period and the band-pass's own delay, 1 / (pi BANDWIDTH); reading between two
  // samples loses some treble, given back at the partial's frequency.
  void tuneBody(std::array<Partial, Partials> &ps, const Body &b, const std::array<float, 10> &v, float drive) const {
    const float hz = v[1], seconds = v[2], damping = v[3], tilt = -1.5f + 2 * v[4], band = v[7];
    float power = 0;
    for (int i = 0; i < Partials; ++i) {
      Partial &p = ps[size_t(i)];
      p.weight = 0;
      const float ratio = b.ratio[i], f = hz * ratio;
      if (i >= b.count) continue;
      const float room = std::min((f - 20) / 5, (0.45f * sr - f) / (0.1f * sr));   // (partials leave at the ends of hearing, no click)
      if (room <= 0) continue;
      const float period = sr / f, round = period + sr / (Pi * band), w = 2 * Pi / period;
      const float time = seconds / (1 + 2 * damping * std::max(0.f, ratio - 1));
      const float turn = std::min(0.9999f, std::exp(-Fall60 * round / (time * sr)));
      const float x = period - std::floor(period);
      p.back = turn / std::sqrt((1 - x) * (1 - x) + x * x + 2 * x * (1 - x) * std::cos(w));
      p.in = drive * std::sqrt((1 - turn) * round);
      p.delay = period;
      const float g = std::tan(Pi * f / sr);
      p.k = band / f;
      p.a1 = 1 / (1 + g * (g + p.k)); p.a2 = g * p.a1; p.a3 = g * p.a2;
      p.weight = std::pow(ratio, tilt) * std::min(1.f, room);
      power += p.weight * p.weight;
    }
    const float even = power > 0 ? 1 / std::sqrt(power) : 0.f;
    for (auto &p : ps) p.weight *= even;
  }

  void cell(int u, int c, const float *in, float *out, int n) override {
    Cell &z = cells[size_t(u * C + c)];
    const Unit &q = units[u];
    const uint32_t before1 = tick == 1 ? 0xffffffffu : tick - 1;
    if (z.epoch != q.epoch || z.block != before1) {   // another model, or it has not been playing: nothing of then rings now
      if (z.dirty) z.clear();
      z.epoch = q.epoch;
    }
    z.block = tick; z.dirty = true;
    if (q.model < MBodies) string(z, q.was.string, q.now.string, q.model == MString, in, out, n);
    else body(z, q.was.partial, q.now.partial, in, out, n);
    if (!std::isfinite(out[n - 1])) { z.clear(); std::fill(out, out + n, 0.f); return; }
    if (q.fade0 < 1 || q.fade1 < 1)
      for (int k = 0; k < n; ++k) out[k] *= q.fade0 + (q.fade1 - q.fade0) * float(k + 1) / float(n);
  }

  static void body(Cell &z, const std::array<Partial, Partials> &was, const std::array<Partial, Partials> &now, const float *in, float *out, int n) {
    std::fill(out, out + n, 0.f);
    const float step = 1.f / float(n);
    for (int i = 0; i < Partials; ++i) {
      const Partial &a = was[size_t(i)], &b = now[size_t(i)];
      if (a.weight <= 0 && b.weight <= 0) continue;
      // (a partial coming or going keeps the tuning of the side it exists on)
      const Partial &from = a.weight > 0 ? a : b, &p = b.weight > 0 ? b : a;
      float delay = from.delay, level = a.weight, gain = from.in;
      const float dDelay = (p.delay - from.delay) * step, dLevel = (b.weight - a.weight) * step, dGain = (p.in - from.in) * step;
      const float a1 = p.a1, a2 = p.a2, a3 = p.a3, kk = p.k, back = p.back;
      float s1 = z.s1[i], s2 = z.s2[i];
      float *ring = z.ring[i];
      for (int k = 0; k < n; ++k) {
        delay += dDelay; level += dLevel; gain += dGain;
        const int at = z.at + k, whole = int(delay);
        const float x = delay - float(whole);
        const float held = ring[(at - whole) & Mask] * (1 - x) + ring[(at - whole - 1) & Mask] * x;
        const float v3 = in[k] * gain + back * held - s2;   // (a trapezoidal state-variable filter, its band-pass 1 at the peak)
        const float v1 = a1 * s1 + a2 * v3, v2 = s2 + a2 * s1 + a3 * v3;
        s1 = 2 * v1 - s1; s2 = 2 * v2 - s2;
        const float y = soft(kk * v1);
        ring[at & Mask] = y;
        out[k] += level * y;
      }
      z.s1[i] = s1; z.s2[i] = s2;
    }
    z.at = (z.at + n) & Mask;
  }

  // Four points' Lagrange weights, x between the second and the third.
  static void between(float x, float *c) {
    c[0] = -x * (x - 1) * (x - 2) * (1.f / 6); c[1] = (x + 1) * (x - 1) * (x - 2) * 0.5f;
    c[2] = -(x + 1) * x * (x - 2) * 0.5f; c[3] = (x + 1) * x * (x - 1) * (1.f / 6);
  }
  static void string(Cell &z, const String &was, const String &s, bool wave, const float *in, float *out, int n) {
    const float step = 1.f / float(n), dDelay = (s.delay - was.delay) * step, dPick = (s.pick - was.pick) * step;
    const float dGain = (s.in - was.in) * step, dTone = (s.tone - was.tone) * step;
    const float room = wave ? 2.f : 1.f, inv = 1 / room;   // (KARPLUS saturates an octave of level sooner)
    float delay = was.delay, pick = was.pick, gain = was.in, tone = was.tone, *ring = z.ring[0];
    float c[4];
    int whole = int(delay);
    const bool moves = dDelay != 0;
    between(delay - float(whole), c);
    for (int k = 0; k < n; ++k) {
      pick += dPick; gain += dGain; tone += dTone;
      if (moves) { delay += dDelay; whole = int(delay); between(delay - float(whole), c); }
      const int at = z.at + k;
      const float y = c[0] * ring[(at - whole + 1) & Mask] + c[1] * ring[(at - whole) & Mask] + c[2] * ring[(at - whole - 1) & Mask] + c[3] * ring[(at - whole - 2) & Mask];
      z.low += s.loss * (y - z.low);
      float v = z.low;
      if (s.stages)
        for (int i = 0; i < Stages; ++i) { const float o = z.apIn[i] + s.stiff * (v - z.apOut[i]); z.apIn[i] = v; z.apOut[i] = o; v = o; }
      z.dc += 0.003f * (in[k] - z.dc);   // (a string holds a steady push for ever: none goes in)
      ring[at & Mask] = room * soft(((in[k] - z.dc) * gain + s.back * v) * inv);
      float o = y;
      if (wave) {   // the pickup: the string less itself, POSITION of a period ago
        const float d = delay + pick;
        const int w = int(d);
        const float x = d - float(w);
        o -= ring[(at - w) & Mask] * (1 - x) + ring[(at - w - 1) & Mask] * x;
      }
      // BRIGHTNESS: above the middle the treble lifted, below it taken away
      z.tone += 0.1f * (o - z.tone);
      o += tone * (o - z.tone);
      out[k] = 4 * soft(0.35f * o);   // (1.4: as loud as the bodies; under a ceiling of +12 dB)
    }
    z.at = (z.at + n) & Mask;
  }

  std::unique_ptr<Cell[]> cells;   // unit by unit, a channel after another
  Unit units[EffectUnits];
  uint32_t tick = 1;
  Allpass before[MaxChannels][2], after[MaxChannels];
  float excite[MaxChannels][Block] = {};
  float diff0 = 0, diff1 = 0;
  bool diffusing = false;
};
} // namespace
std::unique_ptr<Module> makeVibra() { return std::make_unique<VibraModule>(); }
} // namespace attic
} // namespace amalthea
