// SPDX-License-Identifier: GPL-3.0-only
// BRICKLAYER (granola_bricks.hpp; docs/GRANOLA.md): the notes, the steps they are spread over, and the SYNTH played
// live. The odds and amounts are those of TONITOR's firmware/src/bricks.c.
#include "granola_bricks.hpp"
#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <utility>
namespace amalthea {
namespace {
float unit(uint32_t &seed) { return float(randomNext(seed) >> 8) / float(1u << 24); }
int floorDiv(int a, int b) { return a >= 0 ? a / b : -((b - 1 - a) / b); }
constexpr double AuditionSeconds = .4;
constexpr int KeyOctavesDown = 2, KeyOctavesUp = 4;   // how far the keyboard goes either side of the key's root
} // namespace

// ---------------------------------------------------------------- the notes
int granolaBricksSteps(int p) {
  switch (p) {
  case BrLength: return BricksMax;
  case BrSpeed: return FugitiveSpeeds;
  case BrRate: return FugitiveRates;
  case BrDirection: return FugitiveDirections;
  case BrClimb: return 3;
  default: return 0;
  }
}
int granolaBrickAt(int count, int length, int step) {   // (the first note on the first step: 3 in 8 at 0, 3, 6)
  if (count < 1 || length < 1 || step < 0 || step >= length || step * count % length >= count) return -1;
  return step * count / length;
}
int granolaBrickDegree(BrickNote n, int scaleSize) { return n.octave * std::max(1, scaleSize) + n.step; }
int granolaBrickSemitones(int degree, int scale) {
  const uint16_t mask = scaleMask(scale);int steps[12], n = 0;
  for (int i = 0; i < 12; ++i) if (mask >> i & 1) steps[n++] = i;
  if (!n) steps[n++] = 0;
  const int o = floorDiv(degree, n);
  return 12 * o + steps[degree - o * n];
}
int granolaScaleSize(int scale) { const uint16_t mask = scaleMask(scale);int n = 0;for (int i = 0; i < 12; ++i) n += mask >> i & 1;return std::max(1, n); }
int granolaBrickLength(const GranolaSound &s) { return std::max(int(s.brickCount), 1 + granolaFugitiveStep(s.at(BrLength), BricksMax)); }
bool granolaBrickAdd(GranolaSound &s, BrickNote n) {
  if (s.brickCount >= BricksMax) return false;
  s.brickNote[size_t(s.brickCount++)] = n;
  s.at(BrLength) = granolaFugitiveValue(granolaBrickLength(s) - 1, BricksMax);
  return true;
}
void granolaBrickRemove(GranolaSound &s, int k) {
  if (k < 0 || k >= s.brickCount) return;
  std::copy(s.brickNote.begin() + k + 1, s.brickNote.begin() + s.brickCount, s.brickNote.begin() + k);
  s.brickNote[size_t(--s.brickCount)] = BrickNote{};
}
void granolaBrickClear(GranolaSound &s) { s.brickNote = {}; s.brickCount = 0; }

// ---------------------------------------------------------------- the page: where the hand is
int granolaBrickArea(const GranolaState &g, int track) {
  const int area = g.brickArea[size_t(track)];
  return area == BaNotes && !g.track[size_t(track)].brickCount ? int(BaKeys) : area;
}
int granolaBrickKey(const GranolaState &g, int track) {
  const int n = granolaScaleSize(g.scale);
  return std::clamp(int(g.brickKey[size_t(track)]), -KeyOctavesDown * n, KeyOctavesUp * n);
}
int granolaBrickLow(const GranolaState &g, int track) {   // the octave the keyboard starts at: the chosen key always on it
  const int n = granolaScaleSize(g.scale), key = granolaBrickKey(g, track);
  int low = std::clamp(int(g.brickLow[size_t(track)]), -KeyOctavesDown, KeyOctavesUp - BricksKeyOctaves);
  while (key < low * n) --low;
  while (key > (low + BricksKeyOctaves) * n) ++low;
  return low;
}
BrickNote granolaBrickOfKey(int key, int scaleSize) { const int o = floorDiv(key, scaleSize);return {int8_t(key - o * scaleSize), int8_t(o)}; }

// X held on a BRICKLAYER track: a new sequence. A phrase of three to nine notes that mostly moves by step and comes home
// now and then, over eight or sixteen steps (sometimes twelve), at the session's pace. The chances come in now and then,
// low. LEVEL stays.
void granolaRandomizeBricks(GranolaSound &t, uint32_t &seed, int scaleSize) {
  scaleSize = std::max(1, scaleSize);
  auto pick = [&](std::initializer_list<std::pair<int, float>> w) {
    float total = 0;for (auto &e : w) total += e.second;
    float r = unit(seed) * total;
    for (auto &e : w) { if ((r -= e.second) < 0) return e.first; }
    return w.begin()->first;
  };
  auto set = [&](int p, int step) { t.at(p) = granolaFugitiveValue(step, granolaBricksSteps(p)); };
  granolaBrickClear(t);
  const int count = 3 + int(unit(seed) * 7);
  int at = pick({{0, 4}, {2, 1.5f}, {4, 1.5f}});
  for (int k = 0; k < count; ++k) {
    t.brickNote[size_t(k)] = granolaBrickOfKey(at, scaleSize);
    at = unit(seed) < .15f ? 0 : at + pick({{1, 3}, {-1, 3}, {2, 2}, {-2, 2}, {3, 1}, {-3, 1}, {4, .8f}, {-4, .8f}, {0, 1}});
    while (at < -scaleSize / 2) at += scaleSize;
    while (at > scaleSize * 3 / 2) at -= scaleSize;
  }
  t.brickCount = uint8_t(count);
  const int length = pick({{8, 2}, {16, 3}, {12, 1}});
  set(BrLength, std::max(length, count) - 1);
  set(BrSpeed, FugitiveUnison);
  set(BrRate, pick({{1, 2}, {3, 4}, {2, .7f}, {4, .5f}}));
  set(BrDirection, pick({{0, 5}, {1, 1}, {2, 2}, {3, .7f}}));
  set(BrClimb, pick({{1, 6}, {0, 1}, {2, 1}}));
  auto chance = [&](float often, float most) { return unit(seed) < often ? .1f + unit(seed) * (most - .1f) : 0.f; };
  t.at(BrHarmony) = chance(.4f, .5f); t.at(BrVariation) = chance(.55f, .6f); t.at(BrStutter) = chance(.2f, .4f);
  t.at(BrGate) = (.3f + unit(seed) * .6f - .1f) / .9f;
  t.brickSeed = randomNext(seed) | 1u;
}

// ---------------------------------------------------------------- the sequence, played
BricksControls granolaBricksControls(const float *v) {
  auto value = [&](int p) { return std::clamp(v[p - BrLength], 0.f, 1.f); };
  auto step = [&](int p) { return granolaFugitiveStep(value(p), granolaBricksSteps(p)); };
  BricksControls c;
  c.length = step(BrLength) + 1; c.speed = step(BrSpeed); c.rate = step(BrRate); c.direction = step(BrDirection); c.climb = step(BrClimb) - 1;
  c.harmony = value(BrHarmony); c.variation = value(BrVariation); c.stutter = value(BrStutter); c.gate = granolaFugitiveGate(value(BrGate));
  return c;
}
float Bricks::rand() { return unit(rng); }
int Bricks::in(int lo, int hi) { return lo + std::min(hi - lo, int(rand() * float(hi - lo + 1))); }
void Bricks::place(int64_t at, int degree, double velocity, double length) {
  if (queued >= int(queue.size())) return;
  Event e;
  e.at = at; e.degree = degree; e.velocity = std::clamp(int(std::lround(velocity)), 1, 127);
  e.length = int(std::clamp(length, .02 * GranolaRate, 30. * GranolaRate));
  int i = queued++;
  for (; i > 0 && queue[size_t(i - 1)].at > e.at; --i) queue[size_t(i)] = queue[size_t(i - 1)];
  queue[size_t(i)] = e;
}
// A step: its note and what HARMONY and VARIATION make of it, or a ghost.
void Bricks::strike(const BricksControls &c, int64_t at, double frames) {
  const float u = c.variation;
  double gate = frames * c.gate, velocity = 110;
  if (u > 0) {   // the level (down to -12 dB) and the length (x 1/4 .. 2)
    velocity = 126 - 86 * double(rand() * u);
    gate *= std::exp2(double((rand() * 3 - 2) * u));
  }
  auto degree = [&](int k, int above) { return granolaBrickDegree(c.note[size_t(k)], c.scaleSize) + climbed + above; };
  const int k = granolaBrickAt(c.count, std::max(c.count, c.length), now);
  picture.note = k;
  if (k < 0) {   // an empty step: now and then a ghost
    if (odds(u / 6)) place(at, degree(in(0, c.count - 1), 0), in(25, 50), gate);
    return;
  }
  if (odds(u / 12)) {   // a stutter: two to four within the step
    const int m = in(2, 4);
    for (int j = 0; j < m; ++j) place(at + int64_t(j * frames / m), degree(k, 0), velocity - j * 10, frames / m * .7);
  } else place(at, degree(k, 0), velocity, gate);
  if (odds(c.harmony)) {   // a diad (a third or a fifth above), or a triad
    const bool triad = odds(.3f);
    place(at, degree(k, triad || odds(.5f) ? 2 : 4), velocity * .8, gate);
    if (triad) place(at, degree(k, 4), velocity * .8, gate);
  }
  if (odds(u / 8)) {   // echoes, quieter each
    const int m = in(1, 3);const double d = frames * in(1, 3) * .5;
    double v = velocity;
    for (int j = 1; j <= m; ++j) { v *= .6; place(at + int64_t(j * d), degree(k, 0), std::max(10., v), gate); }
  }
}
// The next step: forwards, backwards, to and fro, or one drawn at random.
void Bricks::advance(const BricksControls &c, int length) {
  if (!c.climb) climbed = 0;
  if (++passed >= length) {   // CLIMB: a run of the steps played, a step of the scale on (round the octave)
    passed = 0;
    climbed += c.climb;
    if (std::abs(climbed) >= c.scaleSize) climbed = 0;
  }
  if (length <= 1) { pos = 0; return; }
  if (c.direction != 3 && c.stutter > 0 && odds(c.stutter)) {   // STUTTER: it wanders: the same step again, the one before, the next (twice as likely) or the one after it
    static constexpr int walk[5] = {-1, 0, 1, 1, 2};
    int d = walk[in(0, 4)];
    if (c.direction == 1 || (c.direction == 2 && way < 0)) d = -d;
    pos = (pos + d + length * 2) % length;
    return;
  }
  switch (c.direction) {
  case 1: pos = pos ? pos - 1 : length - 1; break;
  case 2:
    if ((way > 0 && pos + 1 >= length) || (way < 0 && pos == 0)) way = -way;
    pos += way;
    break;
  case 3: pos = in(0, length - 1); break;
  default: pos = pos + 1 >= length ? 0 : pos + 1; break;
  }
}
double Bricks::step(const BricksControls &c, int64_t at, double frames) {
  if (c.count < 1) {   // nothing laid yet: the beat goes on, and the first note starts on it
    pos = passed = climbed = repeat = rest = rush = drag = known = 0; way = 1;
    picture.step = picture.note = -1;
    return frames;
  }
  const int length = std::max(c.count, c.length);
  if (pos >= length) pos = 0;
  if (rest > 0) { --rest; return frames; }
  double lasts = frames;
  if (rush > 0) { --rush; lasts = frames / 2; } else if (drag > 0) { --drag; lasts = frames * 2; }
  const float u = c.variation;
  const bool again = repeat > 0;
  if (again) now = std::min(length - 1, history[size_t(4 - repeat--)]);   // a beat repeat: the last steps again, oldest first
  else { now = pos; std::rotate(history.begin(), history.begin() + 1, history.end());history[3] = pos;known = std::min(4, known + 1); }
  picture.step = now;
  strike(c, at, lasts);
  if (!again) {   // (after its note: the last step of a run still sounds where the run did, not where CLIMB goes next)
    advance(c, length);
    if (length > 2 && known == 4 && odds(u / 16)) repeat = in(2, std::min(4, length));
  }
  if (!rush && !drag) {   // the pace: a rest, a rush at twice or a drag at half the speed, always whole steps long
    if (odds(u / 20)) rest = in(1, 4);
    else if (odds(u / 20)) rush = 2 << in(0, 2);
    else if (odds(u / 20)) drag = in(1, 2);
  }
  return lasts;
}
void Bricks::render(float *out, int n, const BricksControls &c, GranolaInstrument *instrument) {
  if (instrument) instrument->tempo(c.tempo);
  if (c.playing != wasRunning) {
    if (!c.playing) { queued = 0; if (instrument) instrument->release(); }
    else fresh = true;   // PLAY: from the first step
    wasRunning = c.playing;
  }
  if (fresh) {
    fresh = false; queued = 0; until = 0;
    pos = now = passed = climbed = repeat = rest = rush = drag = known = 0; way = 1;history = {};
    rng = c.seed ? c.seed : 1;
    picture.step = picture.note = -1;
  }
  if (c.press.serial != seen) {   // a note heard by hand, playing or not
    seen = c.press.serial;
    if (seen) place(clock, c.press.degree, 104, AuditionSeconds * GranolaRate);
  }
  if (c.playing) {
    const double beat = double(GranolaRate) * 60 / std::clamp(c.tempo, double(GranolaTempoMin), double(GranolaTempoMax));
    const double frames = beat * granolaFugitiveRateTicks(c.rate) / GranolaTicksPerBeat / granolaFugitiveSpeed(c.speed);
    while (until < n) until += step(c, clock + int64_t(until), frames);
    until -= n;
  } else picture.step = picture.note = -1;
  // The notes due in this block go to the instrument, at their frame (its 32-frame blocks place them).
  int used = 0;
  while (used < queued && queue[size_t(used)].at < clock + n) {
    const Event &e = queue[size_t(used++)];
    const int o = floorDiv(e.degree, c.scaleSize), midi = c.lowest + 12 * o + c.scale[size_t(e.degree - o * c.scaleSize)];
    const int delay = int(std::clamp<int64_t>(e.at - clock, 0, n - 1));
    if (instrument && instrument->note(delay, e.length, midi, e.velocity)) ++played;
    ++heard[size_t(std::clamp(midi, 0, 127))];
    auto &v = picture.notes[size_t(picture.noteAt)];
    picture.noteAt = (picture.noteAt + 1) % int(picture.notes.size());
    v.at = float(double(e.at) / GranolaRate); v.length = float(e.length) / GranolaRate; v.degree = int8_t(std::clamp(e.degree, -127, 127));
  }
  if (used) { std::move(queue.begin() + used, queue.begin() + queued, queue.begin()); queued -= used; }
  if (instrument) {
    float b[512];
    std::fill(b, b + n * 2, 0.f);
    instrument->render(b, n);
    // A slow ceiling brings a crowd of chords, stutters and echoes back to a track's level, then a soft one keeps the
    // peaks round (as FUGITIVE's).
    double sq = 0;for (int i = 0; i < n * 2; ++i) sq += double(b[i]) * b[i];
    power += (float(sq / (n * 2)) * trim * trim - power) * .015f;
    constexpr float Ceiling = .13f * .13f;
    const float from = trim;
    trim = power > Ceiling ? std::max(.15f, trim * .996f) : std::min(1.f, trim * 1.002f);
    for (int i = 0; i < n * 2; ++i) {
      const float x = b[i] * (from + (trim - from) * float(i / 2 + 1) / float(n));
      out[i] += x / (1 + std::fabs(x) * .35f);
    }
  }
  clock += n;
  picture.now = float(double(clock) / GranolaRate); picture.running = c.playing;
}
} // namespace amalthea
