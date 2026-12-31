// SPDX-License-Identifier: GPL-3.0-only
// FUGITIVE (granola_fugitive.hpp; docs/GRANOLA.md): the subject, the heads walking it and the SYNTH played live.
// The heads' ways and ornaments are VASCULAR's Fugue (Melody/Fugue.swift), played as it goes instead of written out.
#include "granola_fugitive.hpp"
#include <algorithm>
#include <cmath>
namespace amalthea {

FugitiveControls granolaFugitiveControls(const FugitiveHeadValues &heads, const FugitiveSubjectValues &subject, const float *off) {
  auto moved = [&](int param, float v) {   // a value with the LFOs' move on it
    if (off) for (int d = 0; d < 9; ++d) if (granolaFugitiveDest(d) == param) v += off[d];
    return std::clamp(v, 0.f, 1.f);
  };
  auto sub = [&](int p) { return subject[size_t(p - FgHead)]; };
  auto step = [&](int p, float v) { return granolaFugitiveStep(v, granolaFugitiveSteps(p)); };
  FugitiveControls c;
  c.chord = step(FgChord, sub(FgChord)); c.pattern = step(FgPattern, sub(FgPattern)); c.rate = step(FgRate, sub(FgRate));
  c.root = step(FgRoot, sub(FgRoot)); c.span = step(FgSpan, sub(FgSpan)) + 1; c.registerShift = step(FgRegister, sub(FgRegister)) - 1;
  c.heads = step(FgHeads, sub(FgHeads)) + 1; c.gate = granolaFugitiveGate(moved(FgGate, sub(FgGate)));
  for (int h = 0; h < FugitiveHeads; ++h) {
    const auto &v = heads[size_t(h)];auto &o = c.head[size_t(h)];
    auto at = [&](int p) { return moved(p, v[size_t(p - FgDirection)]); };
    o.direction = step(FgDirection, at(FgDirection)); o.speed = step(FgSpeed, at(FgSpeed));
    o.transpose = step(FgTranspose, at(FgTranspose)) - 7; o.octave = step(FgOctave, at(FgOctave)) - 2;
    o.ratchet = at(FgRatchet); o.loop = at(FgLoop); o.ornament = at(FgOrnament); o.echo = at(FgEcho);
  }
  return c;
}

void Fugitive::reset() { fresh = true; }

float Fugitive::rand(Voice &v) {
  v.rng ^= v.rng << 13; v.rng ^= v.rng >> 17; v.rng ^= v.rng << 5;
  return float(v.rng >> 8) * (1.f / 16777216.f);
}

// Eight bars, or as many times that as the slowest head playing needs for the steps x1/4 has in them.
double Fugitive::cycleOf(const FugitiveControls &c) {
  double slowest = .25;
  for (int h = 0; h < c.heads; ++h) slowest = std::min(slowest, granolaFugitiveSpeed(c.head[size_t(h)].speed));
  return Total * .25 / slowest;
}

void Fugitive::restart(const FugitiveControls &c) {
  tick = 0;
  for (int h = 0; h < FugitiveHeads; ++h) {
    auto &v = voice[size_t(h)];
    v = Voice{};
    v.taken.fill(-1);
    // Its own stream, the same every cycle: a head plays its ornaments the same way each time round.
    uint32_t s = (c.seed ? c.seed : 1) ^ (uint32_t(h + 1) * 0x2545F491u);
    s ^= s >> 16; s *= 0x7feb352du; s ^= s >> 15; s *= 0x846ca68bu; s ^= s >> 16;
    v.rng = s ? s : 1;
  }
}

int Fugitive::position(Voice &v, int direction) {
  const int n = std::max(1, count);
  switch (direction) {
  case 1: return n - 1 - v.i % n;
  case 2: { if (n < 2) return 0; const int period = 2 * n - 2, k = v.i % period; return k < n ? k : period - k; }
  case 3: return std::min(n - 1, int(rand(v) * float(n)));
  default: return v.i % n;
  }
}

void Fugitive::place(int h, const FugitiveControls &c, double t, int k, int degree, double velocity, double length, double startTick, double base, double fpt) {
  if (h >= c.heads || t >= end || t < 0) return;
  auto &v = voice[size_t(h)];
  const int at = int(std::lround(t * 4));
  for (int x : v.taken) if (x == at) return;   // never two notes of one head at once: a 1/32 at x4 is three quarters of a tick
  v.taken[size_t(v.takenAt++ % int(v.taken.size()))] = at;
  if (queued >= int(queue.size())) return;
  const auto &hd = c.head[size_t(h)];
  // The degree answered in the key (TRANSPOSE), then the head's OCTAVE and the register.
  const int per = std::max(1, c.scaleSize), shifted = degree + hd.transpose;
  const int octave = int(std::floor(double(shifted) / per)), within = shifted - octave * per;
  int note = c.lowest + 12 * c.registerShift + 12 * octave + c.scale[size_t(within)] + 12 * hd.octave;
  while (note > 108) note -= 12;
  while (note < 24) note += 12;
  Event e;
  e.at = int64_t(std::llround(base + (t - startTick) * fpt));
  e.note = note; e.velocity = std::clamp(int(std::lround(velocity)), 24, 127);
  e.length = std::max(32, int(length * fpt)); e.k = int8_t(k); e.head = int8_t(h);
  int i = queued++;   // in time order
  while (i > 0 && queue[size_t(i - 1)].at > e.at) { queue[size_t(i)] = queue[size_t(i - 1)]; --i; }
  queue[size_t(i)] = e;
}

void Fugitive::stepVoice(int h, const FugitiveControls &c, double startTick, double base, double fpt) {
  auto &v = voice[size_t(h)];
  const auto &hd = c.head[size_t(h)];
  const double step = double(granolaFugitiveRateTicks(c.rate)) / granolaFugitiveSpeed(hd.speed);
  const double gate = c.gate;
  auto put = [&](double t, int k, double velocity, double length) { place(h, c, t, k, notes[size_t(k)], velocity, length, startTick, base, fpt); };
  int k = position(v, hd.direction);
  // LOOP: the last two or three notes again, now and then.
  if (hd.loop > 0 && v.cooled > 4 && v.count >= 3 && rand(v) < hd.loop * .22f) {
    const int length = rand(v) < .5f ? 2 : 3;
    for (int b = std::min(v.count, 8) - length; b < std::min(v.count, 8) && v.t < end; ++b) {
      put(v.t, v.history[size_t(b)] % std::max(1, count), 84, step * gate);
      v.t += step;
    }
    v.cooled = 0;
    k = position(v, hd.direction);
  }
  if (h < c.heads && v.t < end) {   // the picture: the head on its note
    auto &ph = picture.head[size_t(h)];
    if (ph.at != k) { ph.from = ph.at; ph.at = k; ph.moved = float((base + (v.t - startTick) * fpt) / GranolaRate); }
  }
  const double accent = k == 0 ? 14 : 0;
  const double velocity = 92 + accent + (rand(v) - .5) * 16;
  const double held = step * gate;
  if (hd.ratchet > 0 && rand(v) < hd.ratchet * .35f) {   // RATCHET: struck two to four times inside the step
    const int strikes = 2 + int(rand(v) * 2.99f);
    const double sub = step / strikes;
    for (int r = 0; r < strikes; ++r) put(v.t + sub * r, k, velocity - r * 10, sub * .8);
  } else if (hd.ornament > 0 && step >= 6 && rand(v) < hd.ornament * .3f) {   // ORNAMENT: a grace note, then the note
    const int neighbour = notes[size_t(k)] + (rand(v) < .5f ? 1 : -1);
    place(h, c, v.t, k, neighbour, velocity - 22, step * .3, startTick, base, fpt);
    put(v.t + step * .33, k, velocity, held * .67);
  } else put(v.t, k, velocity, held);
  if (hd.echo > 0 && rand(v) < hd.echo * .4f) {   // ECHO: dotted, once or twice, softer each time
    const int repeats = rand(v) < .5f ? 1 : 2;
    for (int e = 1; e <= repeats; ++e) put(v.t + step * 1.5 * e, k, velocity * std::pow(.62, e), held);
  }
  if (v.count < 8) v.history[size_t(v.count++)] = k;
  else { std::move(v.history.begin() + 1, v.history.end(), v.history.begin()); v.history[7] = k; }
  ++v.cooled;
  v.t += step;
  ++v.i;
}

void Fugitive::render(float *out, int n, const FugitiveControls &c, GranolaInstrument *instrument) {
  if (instrument) instrument->tempo(c.tempo);
  count = std::max(1, granolaFugitiveSubject(c.chord, c.pattern, c.root, c.span, c.scaleSize, notes.data()));
  const int heads = std::clamp(c.heads, 1, FugitiveHeads);
  FugitiveControls k = c;k.heads = heads;
  if (c.playing != wasRunning) {
    if (!c.playing) { queued = 0; if (instrument) instrument->release(); }
    else fresh = true;   // PLAY: from the top of the subject
    wasRunning = c.playing;
  }
  if (fresh) { fresh = false; queued = 0; restart(k); }
  if (c.playing) {
    const double fpt = double(GranolaRate) * 60.0 / (std::clamp(c.tempo, double(GranolaTempoMin), double(GranolaTempoMax)) * GranolaTicksPerBeat);   // frames a tick
    double startTick = tick, endTick = tick + double(n) / fpt, base = double(clock);
    const double cycle = cycleOf(k);
    while (true) {
      // The cycle ends on an eight-bar line, also when a slow head was made faster half way through a long one.
      end = std::max(cycle, std::ceil(startTick / Total) * Total);
      const double stop = std::min(endTick, end);
      for (int h = 0; h < FugitiveHeads; ++h) {   // (the resting heads walk too, silent: one let in joins in step)
        auto &v = voice[size_t(h)];
        for (int guard = 0; v.t < stop && guard < 64; ++guard) stepVoice(h, k, startTick, base, fpt);
      }
      if (endTick < end) { tick = endTick; break; }
      // The cycle is over: the heads meet at the top again.
      base += (end - startTick) * fpt; endTick -= end; startTick = 0;
      restart(k);
    }
  }
  // The notes due in this block go to the instrument, at their frame (its 32-frame blocks place them).
  int used = 0;
  while (used < queued && queue[size_t(used)].at < clock + n) {
    const Event &e = queue[size_t(used++)];
    const int delay = int(std::clamp<int64_t>(e.at - clock, 0, n - 1));
    if (instrument && instrument->note(delay, e.length, e.note, e.velocity)) ++played;
    ++heard[size_t(e.note & 127)];
    auto &v = picture.notes[size_t(picture.noteAt)];
    picture.noteAt = (picture.noteAt + 1) % int(picture.notes.size());
    v.at = float(double(e.at) / GranolaRate); v.length = float(e.length) / GranolaRate; v.k = e.k; v.head = e.head; v.velocity = uint8_t(e.velocity);
  }
  if (used) { std::move(queue.begin() + used, queue.begin() + queued, queue.begin()); queued -= used; }
  if (instrument) {
    float b[512];
    std::fill(b, b + n * 2, 0.f);
    instrument->render(b, n);
    // The level: each head added is a little quieter (the sum about as loud as one), and a slow ceiling brings a
    // crowd of ratchets and echoes back to a track's level (never above what the heads ask for). Then a soft
    // ceiling: the peaks stay round instead of clipping.
    double sq = 0;for (int i = 0; i < n * 2; ++i) sq += double(b[i]) * b[i];
    const float heard = float(sq / (n * 2)) * trim * trim;
    power += (heard - power) * .015f;
    constexpr float Ceiling = .13f * .13f;
    const float from = trim, want = std::min(1.f, 1.f / std::sqrt(float(heads)) / .75f);
    trim = power > Ceiling ? std::max(.15f, trim * .996f) : std::min(want, trim * 1.002f);
    if (trim > want) trim = std::max(want, trim * .99f);
    for (int i = 0; i < n * 2; ++i) {
      const float g = from + (trim - from) * float(i / 2 + 1) / float(n), x = b[i] * g;
      out[i] += x / (1 + std::fabs(x) * .35f);
    }
  }
  clock += n;
  picture.now = float(double(clock) / GranolaRate); picture.running = c.playing; picture.heads = heads; picture.count = count;
  std::copy(notes.begin(), notes.end(), picture.degree.begin());
}
} // namespace amalthea
