// THRIFTY's row (thrifty.hpp): its clock, each voice's steps, and the circuit they feed (thrifty_kit.hpp).
//
// The sequencer's curves move 2500 times a second, 256 ticks to a step, as Scrooge's do. A new hit takes its voice over;
// without one, a GATE longer than a step goes on through the next.
#include "thrifty.hpp"
#include "core.hpp"
#include "habits.hpp"
#include "walk.h"
#include <algorithm>
#include <cmath>
namespace amalthea {
namespace {
constexpr double Sr = 44100, CurveEvery = Sr / 2500;
uint32_t mix32(uint32_t h) { h ^= h >> 16; h *= 0x85ebca6bu; h ^= h >> 13; h *= 0xc2b2ae35u; h ^= h >> 16; return h; }
}
struct ThriftyCore {
  struct Hit { double at = 0; int8_t voice = 0, slot = -1; float velocity = 1; };
  struct Playing { bool on = false; int8_t slot = -1; float velocity = 1; double ticks = 0; };
  ThriftyKit kit;
  std::array<Playing, ThriftyVoices> playing{};
  std::array<AmaltheaWalk, ThriftyVoices> walk{};
  Hit pending[48]; int pendingN = 0;
  float made[ThriftyKit::Frames * 2]{}; int left = 0;   // the circuit's last block, what of it has not been played
  double curve = 0;                                     // frames until the curves move again
  long long lastStep = -(1LL << 62); double lastStepLen = 0;
  uint32_t seenTrigger = 0, chance = 0x2545f491u; bool triggerSeen = false;
  FeelTurns turns; uint32_t turnsOf = 0;
  int walkDirection = -1; uint32_t walkSeed = 0;
};
ThriftyVoice::ThriftyVoice() : core(std::make_unique<ThriftyCore>()) { float warm[ThriftyKit::Frames * 2]; core->kit.ask[0] = 1; core->kit.block(warm); core->kit.clear(); }   // (its tables made here, never by the audio)
ThriftyVoice::~ThriftyVoice() = default;
void ThriftyVoice::reset(uint32_t trigger) { *core = ThriftyCore{}; core->seenTrigger = trigger; core->triggerSeen = true; view = ThriftyView{}; sig = HolosRowSignal{}; }

void ThriftyVoice::render(const ThriftyPatch &p0, const ThriftyCtx &c, float *out, int n) {
  auto &m = *core;
  n = std::min(n, 512); sig.hits = 0;
  ThriftyPatch p = p0;
  thriftyMacro(p, c.macro);
  thriftyTell(p, m.kit);
  const int longest = thriftyLongest(p);

  // ---- the clock: this render's hits (a later one, TIME's or a ratchet's, waits in `pending`)
  using Hit = ThriftyCore::Hit;
  struct Ev { int at; Hit h; } ev[64]; int evN = 0;
  auto add = [&](double t, double from, const Hit &h) {
    if (t < from + n) { if (evN < 62) ev[evN++] = {std::clamp(int(t - from), 0, n - 1), h}; }
    else if (m.pendingN < 48) { m.pending[m.pendingN] = h; m.pending[m.pendingN++].at = t; }
  };
  const bool clocked = c.running && c.frame >= 0;
  double stepLen = 60.0 / std::max(1.f, c.bpm) / 4.0 * Sr / thriftyClockRatio(p.v[TqClock]);
  if (m.turnsOf != p.seed) { m.turnsOf = p.seed; m.turns = FeelTurns{}; m.turns.r = mix32(p.seed) | 1; m.chance = mix32(p.seed ^ 0x7f4a7c15u) | 1; }
  if (c.direction != m.walkDirection || m.walkSeed != p.seed || !clocked) { for (auto &w : m.walk) amalthea_walk_start(&w, p.seed ^ 0x51ed27u); m.walkDirection = c.direction; m.walkSeed = p.seed; }   // (the same walk for each: loops of a length stay together)
  if (clocked) {
    const double from = c.frame, to = from + n;
    const float ratio = thriftyClockRatio(p.v[TqClock]);
    const double swing = ratio == 1 || ratio == .5f ? std::clamp(c.swing, 0.f, .9f) * .5 * stepLen : 0;
    const long long never = -(1LL << 62), some = -(1LL << 61);
    if (c.rewind) { m.lastStep = never; m.pendingN = 0; }
    if (m.lastStep > some && m.lastStepLen > 0 && stepLen != m.lastStepLen) m.lastStep = (long long)std::floor(double(m.lastStep) * m.lastStepLen / stepLen + 1e-6);
    m.lastStepLen = stepLen;
    if (m.lastStep > some && double(m.lastStep) * stepLen > to + stepLen) { m.lastStep = never; m.pendingN = 0; }   // (the transport went back)
    for (int i = 0; i < m.pendingN;) {
      if (m.pending[i].at < to) { const Hit q = m.pending[i]; m.pending[i] = m.pending[--m.pendingN]; if (q.at >= from - 1 && evN < 62) ev[evN++] = {std::clamp(int(q.at - from), 0, n - 1), q}; }
      else ++i;
    }
    for (long long st = (long long)std::floor((from - swing) / stepLen) - 1; double(st) * stepLen < to; ++st) {
      const double t = double(st) * stepLen + ((st & 1) ? swing : 0.0);
      if (t < from || t >= to || st <= m.lastStep) continue;
      m.lastStep = st;
      long long play[2]; double later[2];
      const int plays = m.turns.map(st, longest, c.complexity, play, later);   // (the whole kit plays up together)
      for (int v = 0; v < ThriftyVoices; ++v) {
        const int len = thriftyLength(p, v);
        const int at = c.direction == 0 ? int(((st % len) + len) % len) : std::clamp(amalthea_walk_next(&m.walk[size_t(v)], c.direction, len), 0, len - 1);
        view.at[size_t(v)] = int8_t(at);
        if (len == longest) view.step = at;
        if (!p.of(v, TvOn)) continue;
        for (int k = 0; k < plays; ++k) {
          const int slot = int(((at + (play[k] - st)) % len + len) % len);
          bool on = thriftyPlays(p, v, slot), fill = false; float vel = thriftyStepAt(p, v, slot).accent ? 1.f : .72f;
          if (c.complexity > 0) {
            const bool now = m.turns.flip(on, c.complexity, v); fill = !k && (v == TkHat || v == TkSnare) && m.turns.fill(st, len, slot, c.complexity);
            if (!on && (now || fill)) vel = fill ? .8f : .5f;
            on = now || fill;
          }
          if (!on) continue;
          const int chance = p.of(v, TvChance);
          if (chance < 255) { m.chance ^= m.chance << 13; m.chance ^= m.chance >> 17; m.chance ^= m.chance << 5; if (!chance || int(m.chance >> 16 & 255) > chance) continue; }
          Hit h; h.voice = int8_t(v); h.slot = int8_t(slot); h.velocity = swellHit(p.seed + uint32_t(v) * 0x9e3779b9u, double(st) + later[k], vel, c.swell);
          const double tk = t + (later[k] + p.of(v, TvTime) / 256.0) * stepLen; const int times = m.turns.repeats(c.ratchet, fill);
          for (int j = 0; j < times; ++j) { Hit q = h; if (j) q.velocity *= .8f; add(tk + j * stepLen / times, from, q); }
        }
      }
    }
  } else { m.lastStep = -(1LL << 62); m.pendingN = 0; view.step = -1; view.at.fill(-1); }   // (stopped: what sounds ends its curve)
  if (!m.triggerSeen) { m.triggerSeen = true; m.seenTrigger = c.trigger; }
  else if (c.trigger != m.seenTrigger) { m.seenTrigger = c.trigger; Hit h; h.voice = int8_t(std::clamp(c.triggerVoice, 0, ThriftyVoices - 1)); ev[evN++] = {0, h}; }
  std::stable_sort(ev, ev + evN, [](const Ev &a, const Ev &b) { return a.at < b.at; });
  if (c.hush) evN = 0;   // (GATE)

  // ---- BASS and BLIP hold a note, in the session's key; the drums are only tuned
  const float moved = std::exp2(float(c.transpose) / 12);
  auto tuned = [&](int v) {
    auto &to = m.kit.voice[size_t(v)];
    if (v != TkBass && v != TkBlip) { to.tune *= moved; return; }
    const int slot = m.playing[size_t(v)].slot, ground = v == TkBass ? 33 : 67;   // (55 Hz, an A; 392 Hz, a G)
    int key = ground + p.of(v, TvTune) + c.transpose + (slot >= 0 ? thriftyStepAt(p, v, slot).note : 0);
    const uint16_t mask = scaleMask(c.scale);
    for (int d = 0; d < 12; ++d) {
      if (mask & (1 << (((key - c.root - d) % 12 + 12) % 12))) { key -= d; break; }
      if (mask & (1 << (((key - c.root + d) % 12 + 12) % 12))) { key += d; break; }
    }
    to.tune = std::exp2(float(key - ground) / 12);
  };
  for (int v = 0; v < ThriftyVoices; ++v) tuned(v);

  // ---- the sound, four frames at a time
  const double perFrame = 256 / stepLen;
  ThriftyPlay now[ThriftyVoices];
  for (int v = 0; v < ThriftyVoices; ++v) if (m.playing[size_t(v)].on) now[v] = thriftyPlay(p, v, m.playing[size_t(v)].slot, m.playing[size_t(v)].velocity);   // (a knob turned is heard in the step it is in)
  float peak = 0, low = m.kit.tank; int e = 0;
  for (int f = 0; f < n;) {
    if (!m.left) {
      while (e < evN && ev[e].at < f + ThriftyKit::Frames) {
        const Hit &h = ev[e].h; const int v = h.voice; auto &q = m.playing[size_t(v)];
        q = {true, h.slot, h.velocity, 0}; now[v] = thriftyPlay(p, v, h.slot, h.velocity); if (v == TkBass || v == TkBlip) tuned(v);
        view.led[size_t(v)] = 1;
        if (sig.hits < 16) { sig.at[size_t(sig.hits)] = std::max(0.0, c.frame) + ev[e].at; sig.velocity[size_t(sig.hits)] = h.velocity; ++sig.hits; }
        ++e; m.curve = 0;
      }
      if (m.curve <= 0) {
        m.curve += CurveEvery;
        for (int v = 0; v < ThriftyVoices; ++v) {
          auto &q = m.playing[size_t(v)]; const int t = int(q.ticks);
          if (q.on && t >= now[v].gate * 8) q.on = false;
          m.kit.ask[size_t(v)] = q.on ? float(thriftyCurve(t, now[v].gate, now[v].poke, now[v].tilt, now[v].melt, now[v].chop)) * (ThriftyKit::Top / 255) : 0;
        }
      }
      m.kit.block(m.made); m.left = ThriftyKit::Frames; low = std::min(low, m.kit.tank);
      m.curve -= ThriftyKit::Frames;
      for (auto &q : m.playing) if (q.on) q.ticks += perFrame * ThriftyKit::Frames;
    }
    for (; m.left && f < n; ++f, --m.left) {
      const float *x = m.made + (ThriftyKit::Frames - m.left) * 2;
      out[f * 2] = x[0]; out[f * 2 + 1] = x[1]; peak = std::max(peak, std::max(std::fabs(x[0]), std::fabs(x[1])));
    }
  }
  for (; e < evN; ++e) if (m.pendingN < 48) { m.pending[m.pendingN] = ev[e].h; m.pending[m.pendingN++].at = c.frame + n; }   // (a render shorter than a block: the next one's)
  if (!std::isfinite(peak) || peak > 64) { m.kit.clear(); m.left = 0; std::fill(out, out + n * 2, 0.f); peak = 0; low = ThriftyKit::Top; }   // (gone astray: made anew, silent)

  // ---- what the panel sees
  view.amp = std::max(peak, view.amp * .9f);
  view.tank = m.kit.tank; view.lowest = std::min(low, view.lowest + (ThriftyKit::Top - view.lowest) * float(n) / 30000);
  view.volts = m.kit.volts; for (float &x : view.led) x *= .85f;
  view.longest = longest;
  for (int v = 0; v < ThriftyVoices; ++v) {
    const int len = thriftyLength(p, v); view.length[size_t(v)] = int8_t(len);
    for (int i = 0; i < ThriftyLoopMax; ++i) view.steps[size_t(v)][size_t(i)] = int8_t(i < len && thriftyPlays(p, v, i) ? 1 + thriftyStepAt(p, v, i).accent : 0);
    if (view.at[size_t(v)] >= len) view.at[size_t(v)] = -1;
  }
  if (view.step >= longest) view.step = -1;
  sig.level = std::max(peak, sig.level * .9f); sig.env = std::min(1.f, view.amp * 1.5f);
}
} // namespace amalthea
