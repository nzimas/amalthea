// SPDX-License-Identifier: GPL-3.0-only
// BALLSY (granola_ballsy.hpp; docs/GRANOLA.md): the box, the balls, the note FX and the SYNTH played live.
#include "granola_ballsy.hpp"
#include "granola_synth.h"
#include <algorithm>
#include <cmath>
#include <cstring>
namespace amalthea {
namespace {
constexpr float Pi = 3.14159265358979f;
constexpr float Radius = .065f;            // a ball's, in the box's units (circumradius 1)
constexpr double MinGap = .03;             // a ball's hits closer than this play no note (a corner's double hit)
constexpr int Chunk = 32;
// The walls' notes: RANGE octaves of the key, a whole number of them on each side of a polygon (all round the circle).
int segmentsOf(const BallsyControls &c) {
  const int n = std::max(1, c.scaleSize);
  return c.sides > 8 ? c.range * n : c.sides * std::max(1, int(std::lround(float(c.range * n) / float(c.sides))));
}
} // namespace

// ---------------------------------------------------------------- the instrument
std::shared_ptr<GranolaInstrument> GranolaInstrument::make(const GranolaSynth &s, int root, float gain, int scale) {
  std::shared_ptr<GranolaInstrument> i(new GranolaInstrument);
  i->engine = s.engine;
  i->gain = gain * .75f;   // (many notes overlap where the line has one or two: about as loud as its cloud)
  constexpr int Capacity = 96;
  if (s.engine == GeHybrid) i->hybrid = granola_hybrid_new(s.recipe, s.seed ? s.seed : 1, s.value.data(), Capacity);
  else if (s.engine == GeRings) i->rings = granola_rings_new(s.recipe, s.seed ? s.seed : 1, root, Capacity);
  else if (s.engine == GeMetalbox) {
    i->tines = std::make_unique<Metalbox>(granolaMetalboxSound(s), s.seed ? s.seed : 1, root, granolaSynthTempo(s), Capacity * 2);
  }
  else if (s.engine == GePull || s.engine == GeTurn) i->heart = std::make_unique<GranolaHeart>(s.engine, s.recipe, s.seed ? s.seed : 1, Capacity);
  else if (s.engine == GeCorpus) { if (auto c = CorpusStore::get().find(s.wish.key())) i->creature = std::make_unique<CorpusVoices>(c, Capacity); }
  else if (s.engine == GeVault) i->vault = std::make_unique<GranolaVaultVoice>(s, root, scale);
  else i->other = granola_engine_new(s.engine, s.recipe, s.seed ? s.seed : 1, Capacity);
  return i;
}
GranolaInstrument::~GranolaInstrument() {
  if (hybrid) granola_hybrid_free(static_cast<granola_hybrid *>(hybrid));
  if (rings) granola_rings_free(static_cast<granola_rings *>(rings));
  if (other) granola_engine_free(static_cast<granola_engine *>(other));
}
bool GranolaInstrument::note(int delay, int length, int note, int velocity) {
  note = std::clamp(note, 12, 120);velocity = std::clamp(velocity, 1, 127);length = std::max(1, length);
  released = -1;
  delay = std::max(0, delay - spareN);   // (so far ahead of what has been heard is the engine)
  if (hybrid) { auto *h = static_cast<granola_hybrid *>(hybrid); return granola_hybrid_note(h, granola_hybrid_clock(h) + delay, length, note, velocity); }
  if (rings) { auto *h = static_cast<granola_rings *>(rings); return granola_rings_note(h, granola_rings_clock(h) + delay, length, note, velocity); }
  if (tines) return tines->note(delay, length, note, velocity);
  if (heart) return heart->note(delay, length, note, velocity);
  if (vault) return vault->note(delay, length, note, velocity);
  if (creature) return creature->note(delay, length, note, velocity);
  if (other) { auto *h = static_cast<granola_engine *>(other); return granola_engine_note(h, granola_engine_clock(h) + delay, length, note, velocity); }
  return false;
}
void GranolaInstrument::render(float *out, int n) {
  constexpr int Ring = 3 * GranolaRate, Fade = 2 * GranolaRate;
  float b[Chunk * 2];
  // A host's block is any length (ORCHESTRA and PARLIAMENT cut theirs at the bar line): what the engine's 32 frames
  // make beyond it begins the next one.
  const int had = std::min(spareN, n);
  for (int i = 0; i < had * 2; ++i) out[i] += spare[size_t(i)];
  std::copy(spare.begin() + had * 2, spare.begin() + spareN * 2, spare.begin());spareN -= had;
  for (int at = had; at < n; at += Chunk) {
    // Released: three seconds to ring, two to fade; played again, back up within a few milliseconds.
    float to = 1;
    if (released >= 0) { released = std::min(released + Chunk, Ring + Fade); to = 1 - float(std::max(0, released - Ring)) / float(Fade); }
    if (fade <= 0 && to <= 0) { if (vault) vault->quiet(); return; }
    const float from = fade;fade = released >= 0 ? to : std::min(1.f, fade + .2f);
    if (hybrid) {
      float m[Chunk];
      granola_hybrid_block(static_cast<granola_hybrid *>(hybrid), m);
      for (int i = 0; i < Chunk; ++i) b[i * 2] = b[i * 2 + 1] = m[i];
    } else if (rings) granola_rings_chunk(static_cast<granola_rings *>(rings), b, Chunk);
    else if (tines) tines->block(b);
    else if (heart) heart->block(b);
    else if (vault) vault->block(b);
    else if (creature) creature->block(b);
    else if (other) granola_engine_block(static_cast<granola_engine *>(other), b);
    else return;
    const int fit = std::min(Chunk, n - at);
    for (int i = 0; i < Chunk * 2; ++i) { const float x = b[i] * gain * (from + (fade - from) * float(i / 2) / float(Chunk));if (i < fit * 2) out[at * 2 + i] += x; else spare[size_t(i - fit * 2)] = x; }
    spareN = Chunk - fit;
  }
}
void GranolaInstrument::release() {
  if (released < 0) released = 0;
  if (hybrid) granola_hybrid_release(static_cast<granola_hybrid *>(hybrid));
  if (rings) granola_rings_release(static_cast<granola_rings *>(rings));
  if (tines) tines->release();
  if (heart) heart->release();
  if (vault) vault->release();
  if (creature) creature->release();
  if (other) granola_engine_release(static_cast<granola_engine *>(other));
}
void GranolaInstrument::tempo(double bpm) { if (tines) tines->tempo(bpm); if (vault) vault->tempo(bpm); }
int GranolaInstrument::active() const {
  if (released >= 0 && fade <= 0) return 0;
  if (hybrid) return granola_hybrid_active(static_cast<const granola_hybrid *>(hybrid));
  if (rings) return granola_rings_active(static_cast<const granola_rings *>(rings));
  if (tines) return tines->active();
  if (heart) return heart->active();
  if (vault) return vault->active();
  if (creature) return creature->active();
  if (other) return granola_engine_active(static_cast<const granola_engine *>(other));
  return 0;
}

// ---------------------------------------------------------------- the box
Ballsy::Ballsy() { reset(1); }
float Ballsy::rand() { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return float(rng >> 8) * (1.f / 16777216.f); }
void Ballsy::reset(uint32_t seed) {
  rng = (seed ? seed : 1) ^ 0xb0b5u;
  for (int k = 0; k < 4; ++k) rand();
  design = seed ? seed : 1;
  thrown = 0;   // thrown again at the next render, at the speed it asks for
  queued = 0;
}
// From near the middle in a direction away from the walls' axes; `up`: against gravity (a ball at rest kicked).
void Ballsy::throwBall(Ball &b, const BallsyControls &c, bool up) {
  const float speed = granolaBallsySpeed(c.speed);
  float a;
  if (up) a = -Pi / 2 + bi() * .9f;
  else { a = (.35f + rand() * .8f) + Pi / 2 * float(int(rand() * 4)); }
  if (!up) { b.x = bi() * .25f; b.y = bi() * .25f; }
  b.vx = std::cos(a) * speed; b.vy = std::sin(a) * speed;
  b.ws = b.wa = b.ts = b.ta = 0; b.slow = 0;
}
void Ballsy::push(const Event &e) {
  if (queued >= int(queue.size())) return;   // (a flood: the newest given up)
  int i = queued++;
  while (i > 0 && queue[size_t(i - 1)].at > e.at) { queue[size_t(i)] = queue[size_t(i - 1)]; --i; }
  queue[size_t(i)] = e;
}

// A hit of segment `degree` (the walls' run of the key, from the lowest note) with `strength` (0 .. ~1: the
// ball's speed across the wall against what the controls make usual): the note, then what the FX add.
void Ballsy::hit(const BallsyControls &c, int64_t at, int degree, float strength, float hx, float hy) {
  const int n = std::max(1, c.scaleSize), segments = std::max(1, segmentsOf(c));
  // The design: drawn once from the seed, so a box keeps its character.
  uint32_t d = design * 2654435761u;d ^= d >> 15;
  static const int walks[8] = {1, -1, 2, -2, 4, 0, 3, -3};          // ECHO: each repeat this far along the key
  const int walk = walks[d % 8], alternate = (d >> 3) & 1;          // (some walk back and forth)
  static const int chords[4][2] = {{2, 4}, {4, 7}, {2, 7}, {-3, 2}};   // HARMONY: degrees added (a triad, fifth + octave ..)
  const int *chord = chords[(d >> 5) % 4];
  const bool down = (d >> 7) & 1;                                    // the strum's way
  const float strum = .018f + float((d >> 8) % 32) * .0012f;         // 18 .. 55 ms between its notes
  auto fold = [&](int g) {   // into the walls' run, an octave at a time (a note thrown off it comes back in)
    while (g >= segments + n) g -= n;
    while (g < -n) g += n;
    return g;
  };
  const float s = std::clamp(strength, 0.f, 1.2f);
  int velocity = std::clamp(int(26 + 101 * std::pow(std::min(1.f, s), .75f) + bi() * 5), 12, 127);
  const int length = int(granolaBallsyLength(c.length) * (.8f + .45f * rand()) * GranolaRate);
  uint8_t kind = GranolaState::Ballsy::Hit;
  // SCATTER: the note thrown a step or two along the key, or an octave.
  if (c.scatter > 0 && rand() < c.scatter) {
    const float r = rand();
    const int by = r < .35f ? 1 : r < .65f ? 2 : n;
    degree = fold(degree + (rand() < .5f ? -by : by));
    kind = GranolaState::Ballsy::Scattered;
  }
  push({at, degree, velocity, length, kind, hx, hy});
  // HARMONY: the chance of a chord of the key over it (two notes past half way), strummed.
  if (c.harmony > 0 && rand() < c.harmony) {
    const int added = c.harmony > .5f && rand() < (c.harmony - .5f) * 2 ? 2 : 1;
    for (int k = 0; k < added; ++k) {
      const int order = down ? added - k : k + 1;
      push({at + int64_t(order * strum * GranolaRate), fold(degree + chord[k]), velocity * 4 / 5, length, GranolaState::Ballsy::Harmony, hx, hy});
    }
  }
  // ECHO: repeats at ECHO TIME, each a step further along the key (the walk in the feedback), each softer.
  if (c.echo > .005f) {
    const int repeats = std::max(1, int(std::ceil(c.echo * 6)));
    const double gap = std::max(.09, granolaBallsyEchoBeats(c.echoStep) * 60.0 / std::max(20.0, c.tempo));
    const float keep = .45f + .4f * c.echo;
    int g = degree;float v = float(velocity);
    for (int k = 1; k <= repeats; ++k) {
      g = fold(g + (alternate && k % 2 == 0 ? -walk : walk));
      v *= keep;
      if (v < 6) break;
      push({at + int64_t(k * gap * GranolaRate), g, int(v), int(length * std::pow(.9f, float(k))), GranolaState::Ballsy::Echo, hx, hy});
    }
  }
}

// One step of the physics, dt seconds, at frame `at` of the track's clock.
void Ballsy::step(const BallsyControls &c, float dt, int64_t at) {
  const int sides = c.sides;
  const bool circle = sides > 8;
  const int segments = segmentsOf(c);
  picture.segments = segments; picture.sides = sides;
  const float omega = granolaBallsySpin(c.spin) * 2 * Pi, g = granolaBallsyGravity(c.gravity), e = granolaBallsyBounce(c.bounce);
  const float target = granolaBallsySpeed(c.speed), chaos = c.chaos;
  // The usual speed across a wall: the throw, or what a fall from the middle gives.
  const float usual = std::max(target, std::sqrt(2 * g));
  // Without gravity and with all the bounce kept, each ball keeps to its speed (as Tonitor's do); gravity and a
  // lossy BOUNCE hand it to the physics.
  const float keepPace = (1 - std::min(1.f, g / 2)) * std::pow((e - .4f) / .6f, 4.f);
  angle += omega * dt;
  if (angle > 2 * Pi) angle -= 2 * Pi;
  if (angle < 0) angle += 2 * Pi;
  const float inner = circle ? 1.f : std::cos(Pi / float(sides));
  const double now = double(at) / GranolaRate;
  for (int k = 0; k < c.balls; ++k) {
    Ball &b = balls[size_t(k)];
    // CHAOS: each ball's own wind (Tonitor's INSTABILITY): its pace and its turn wander, and now and then a gust.
    float pace = target;
    if (chaos > 0) {
      if (rand() < dt * 2) { b.ts = bi(); b.ta = bi(); }
      b.ws += (b.ts - b.ws) * std::min(1.f, dt / .3f);
      b.wa += (b.ta - b.wa) * std::min(1.f, dt / .3f);
      pace *= std::exp2(b.ws * chaos * 3);
      const float turn = b.wa * chaos * Pi * dt, cs = std::cos(turn), sn = std::sin(turn);
      const float vx = b.vx * cs - b.vy * sn, vy = b.vx * sn + b.vy * cs;b.vx = vx; b.vy = vy;
      if (rand() < chaos * dt * .8f) { const float gust = bi() * Pi / 3, c2 = std::cos(gust), s2 = std::sin(gust); const float x = b.vx * c2 - b.vy * s2, y = b.vx * s2 + b.vy * c2; b.vx = x; b.vy = y; }
    }
    b.vy += g * dt;
    float speed = std::hypot(b.vx, b.vy);
    if (keepPace > 0 && speed > 1e-4f) { const float to = 1 + (pace / speed - 1) * std::min(1.f, dt * 4 * keepPace); b.vx *= to; b.vy *= to; speed *= to; }
    if (speed > 9) { b.vx *= 9 / speed; b.vy *= 9 / speed; }
    b.x += b.vx * dt; b.y += b.vy * dt;
    // At rest (its energy, motion and height, near none) for a moment: thrown up again.
    const float energy = .5f * speed * speed + g * std::max(0.f, inner - b.y);
    if (energy < .5f * (.2f * usual) * (.2f * usual)) { b.slow += dt; if (b.slow > .3f) throwBall(b, c, true); } else b.slow = 0;
    // The walls: each turns with the box; a hit is the ball's speed across the wall, the wall's own motion counted.
    auto bounce = [&](float nx, float ny, float depth, float u) {   // (nx, ny): the wall's normal, inwards
      const float cx = b.x - nx * (Radius - depth), cy = b.y - ny * (Radius - depth);
      const float wx = -omega * cy, wy = omega * cx;
      float rx = b.vx - wx, ry = b.vy - wy;
      const float vn = rx * nx + ry * ny;
      b.x += nx * depth; b.y += ny * depth;
      if (vn >= 0) return;
      float tx = rx - vn * nx, ty = ry - vn * ny;
      tx *= .94f; ty *= .94f;   // (a little friction: a turning box drags the balls along)
      rx = tx - e * vn * nx; ry = ty - e * vn * ny;
      // CHAOS also bends each bounce a little (up to 15 degrees); none at all leaves pure geometry, loops.
      if (chaos > 0) { const float bend = bi() * chaos * .26f, cs = std::cos(bend), sn = std::sin(bend); const float x = rx * cs - ry * sn, y = rx * sn + ry * cs; rx = x; ry = y; }
      b.vx = rx + wx; b.vy = ry + wy;
      if (c.playing && now - b.lastHit >= MinGap) {
        b.lastHit = now;
        const int degree = std::clamp(int(u * float(segments)), 0, segments - 1);
        hit(c, at, degree, -vn / usual, cx, cy);
      }
    };
    if (circle) {
      const float r = std::hypot(b.x, b.y), depth = r - (1 - Radius);
      if (depth > 0 && r > 1e-6f) {
        float u = (std::atan2(b.y, b.x) - angle - Pi / 2) / (2 * Pi);
        u -= std::floor(u);
        bounce(-b.x / r, -b.y / r, depth, u);
      }
    } else
      for (int w = 0; w < sides; ++w) {
        const float mid = angle + Pi / 2 + float(w) * 2 * Pi / float(sides);
        const float ox = std::cos(mid), oy = std::sin(mid);   // outwards
        const float depth = b.x * ox + b.y * oy - (inner - Radius);
        if (depth <= 0) continue;
        // where along the wall: from its first corner (clockwise), 0 .. 1
        const float half = std::sin(Pi / float(sides));
        const float along = (b.x * -oy + b.y * ox) / half;   // -1 .. 1, clockwise
        const float u = (float(w) + std::clamp((along + 1) * .5f, 0.f, .999f)) / float(sides);
        bounce(-ox, -oy, depth, u);
      }
  }
  // The balls knock into each other (equal weights; BOUNCE kept), and a spark shows where.
  for (int a = 0; a < c.balls; ++a)
    for (int z = a + 1; z < c.balls; ++z) {
      Ball &p = balls[size_t(a)], &q = balls[size_t(z)];
      float dx = q.x - p.x, dy = q.y - p.y, dist = std::hypot(dx, dy);
      if (dist >= 2 * Radius || dist < 1e-6f) continue;
      dx /= dist; dy /= dist;
      const float push = (2 * Radius - dist) * .5f;
      p.x -= dx * push; p.y -= dy * push; q.x += dx * push; q.y += dy * push;
      const float rel = (q.vx - p.vx) * dx + (q.vy - p.vy) * dy;
      if (rel >= 0) continue;
      const float j = -(1 + e) * rel * .5f;
      p.vx -= j * dx; p.vy -= j * dy; q.vx += j * dx; q.vy += j * dy;
      auto &s = picture.sparks[size_t(picture.sparkAt++ % int(picture.sparks.size()))];
      s.at = float(now); s.x = (p.x + q.x) * .5f; s.y = (p.y + q.y) * .5f;
    }
}

void Ballsy::render(float *out, int n, const BallsyControls &c, GranolaInstrument *instrument) {
  if (instrument) instrument->tempo(c.tempo);
  const int balls = std::clamp(c.balls, 1, BallsyMaxBalls);
  BallsyControls k = c;k.balls = balls;
  if (thrown < balls) {   // (new balls, or all of them after a reset)
    for (int i = thrown; i < balls; ++i) throwBall(this->balls[size_t(i)], k, false);
    thrown = balls;
  }
  if (c.playing != wasRunning) {
    if (!c.playing) { queued = 0; if (instrument) instrument->release(); }
    wasRunning = c.playing;
  }
  // The physics in steps of about a millisecond (a ball never passes through a wall), while the track plays.
  if (c.playing) {
    const int steps = std::max(1, n / 48);
    const float dt = float(n) / float(GranolaRate) / float(steps);
    for (int s = 0; s < steps; ++s) step(k, dt, clock + int64_t(s) * n / steps);
  } else {
    picture.segments = segmentsOf(k);
    picture.sides = k.sides;
  }
  // The notes due in this block go to the instrument, at their frame (its 32-frame blocks place them).
  const int size = std::max(1, k.scaleSize);
  int used = 0;
  while (used < queued && queue[size_t(used)].at < clock + n) {
    const Event &e = queue[size_t(used++)];
    const int delay = int(std::clamp<int64_t>(e.at - clock, 0, n - 1));
    const int octave = int(std::floor(float(e.degree) / float(size))), step = e.degree - octave * size;
    const int note = k.lowest + 12 * octave + k.scale[size_t(step)];
    if (instrument && instrument->note(delay, e.length, note, e.velocity)) ++played;
    auto &v = picture.notes[size_t(picture.noteAt)];
    picture.noteAt = (picture.noteAt + 1) % int(picture.notes.size());
    const int segments = std::max(1, picture.segments);
    v.at = float(double(e.at) / GranolaRate); v.degree = e.degree; v.velocity = uint8_t(e.velocity); v.kind = e.kind;
    v.length = float(e.length) / GranolaRate; v.hx = e.hx; v.hy = e.hy;
    v.where = e.degree >= 0 && e.degree < segments ? (float(e.degree) + .5f) / float(segments) : -1;
  }
  if (used) { std::move(queue.begin() + used, queue.begin() + queued, queue.begin()); queued -= used; }
  if (instrument) {
    float b[512];
    std::fill(b, b + n * 2, 0.f);
    instrument->render(b, n);
    // A soft ceiling: a chord over echoes over eight balls stays round instead of clipping.
    for (int i = 0; i < n * 2; ++i) { const float x = b[i]; out[i] += x / (1 + std::fabs(x) * .35f); }
  }
  clock += n;
  picture.angle = angle; picture.now = float(double(clock) / GranolaRate); picture.balls = balls; picture.running = c.playing;
  for (int i = 0; i < BallsyMaxBalls; ++i) { picture.x[size_t(i)] = this->balls[size_t(i)].x; picture.y[size_t(i)] = this->balls[size_t(i)].y; }
}
} // namespace amalthea
