// SPDX-License-Identifier: GPL-3.0-only
// METALBOX's engine (metalbox.hpp, docs/METALBOX.md).
//
// A tine is six turning vectors, one a mode: `re` is how far it has swung, `im` against its speed. A force on the tine
// adds to `im`; a turn a sample moves it on and shortens it. All its strengths are for a full strike, where the
// fundamental swings to 1.
#include "metalbox.hpp"
#include <algorithm>
#include <cmath>
namespace amalthea {
namespace {
constexpr float Fs = 44100, Pi = 3.14159265358979f, Two = 2 * Pi;
float lerp(float a, float b, float t) { return a + (b - a) * t; }
float geo(float a, float b, float t) { return a * std::pow(b / a, t); }        // from a to b by equal ratios
float fallTo(float seconds) { return std::exp(-6.9078f / (seconds * Fs)); }    // a sample's share of a fall of 60 dB in so long
// The strike's force at frame i of n: up over `rise` of it (a mallet's head giving way; none for what is let go at once, as a
// thumb lets go of a tine), then down. (Lopsided, so it has no notes of its own: an even pulse would wipe some overtones out.)
float pull(int i, int n, float rise) { const float u = (float(i) + .5f) / float(n);if (u < rise) return .5f - .5f * std::cos(Pi * u / rise);const float d = (1 - u) / (1 - rise);return d * d; }
// A bar free at both ends, struck between a third of its length (0) and its middle (1): how strongly it answers with its
// second, third and fourth bend for a push that swings the first by 1. (Its exact shapes; struck in the middle, the second
// and the fourth are silent.)
float bend(int which, float place) {
  static const float at[12] = {1.508f, .928f, .449f, 0, .107f, -.63f, -1.037f, -1.17f, -1.464f, -1.346f, -.785f, 0};
  const float x = std::clamp(place, 0.f, 1.f) * 3;const int k = std::min(2, int(x));
  return lerp(at[which * 4 + k], at[which * 4 + k + 1], x - float(k));
}
} // namespace

float Metalbox::Tine::energy() const { float e = 0;for (int k = 0; k < Modes; ++k) e = std::max(e, std::fabs(re[size_t(k)]) + std::fabs(im[size_t(k)]));return e; }

// What the steel holds, each mode by how hard it is to move.
float Metalbox::Tine::store() const { float e = 0;for (size_t k = 0; k < Modes; ++k) if (std::fabs(w[k]) > 1e-4f) e += (re[k] * re[k] + im[k] * im[k]) * omega[k] / std::fabs(w[k]);return e; }

Metalbox::Metalbox(const MetalboxSound &sound, uint32_t s, int root, double tempo, int room) : seed(s ? s : 1), capacity(size_t(std::max(2, room))) {
  for (int k = 0; k < MetalboxValues; ++k) v[size_t(k)] = float(std::clamp(int(sound[size_t(k)]), 0, 100)) / 100.f;
  mod = std::clamp(int(sound[LmMod]), 0, MetalboxMods - 1);quant = sound[LmQuant] != 0;
  ratio = metalboxRatio(sound[LmRate], quant);
  rng = seed * 2654435761u;if (!rng) rng = 1;
  rand();
  this->tempo(tempo);
  queue.reserve(capacity);
  // The frame the tines are clamped to: two dull knocks. What lies loose on a tine: one bright one.
  const float body = .9f + .25f * rand();
  for (int k = 0; k < 2; ++k) {
    const float bar = v[LmBar], metal = lerp(geo(6000, 1500, v[LmShape]), 2000, v[LmBox]), matter = geo(metal, geo(2800, 900, v[LmShape]), v[LmWood]);   // (a bar's own knock: high on thin steel, low on thick wood)
    const float f = geo(k ? 447.f : 186.f, k ? matter : matter * .4f, bar) * body, r = fallTo(k ? lerp(.055f, .03f, bar) : lerp(.085f, .045f, bar));
    frameC[size_t(k)] = r * std::cos(Two * f / Fs);frameS[size_t(k)] = r * std::sin(Two * f / Fs);
  }
  { const float f = 2400 + 2600 * rand(), r = fallTo(.012f);rattleC = r * std::cos(Two * f / Fs);rattleS = r * std::sin(Two * f / Fs); }
  // ENVELOPE, as the manual's table has it: up to the middle a fast attack and a fall that slows; at the middle it holds,
  // and from there the attack and the release slow down together.
  const float e = v[LmEnvelope];
  sustains = e >= .5f;
  const float up = sustains ? (e - .5f) * 2 : 0;
  attackSeconds = sustains ? geo(.0012f, .9f, up) : .0012f;
  attackK = 1 - std::exp(-1.f / (attackSeconds * .45f * Fs));
  // (close under the middle it opens, and what is struck rings as long as it would by itself)
  const float fall = std::min(1.f, e * 2), open = fall < .8f ? geo(.14f, 6, fall) : geo(2.83f, 60, (fall - .8f) * 5);
  decayK = fallTo(open);
  releaseK = fallTo(sustains ? geo(.05f, 3, up) : open);
  travels = v[LmTurn] > 0 || v[LmSettle] > 0;
  for (int k = 0; k < 3; ++k) { tune(tine[size_t(k)], 48 + ((root % 12) + 12) % 12 + 12 * k); }   // (the rest are tuned by the notes)
}

// A tine cut to a note: where its modes are, how a strike reaches them, how long they last.
// Clamped, its overtones are a strip's (6.27 and 17.5 times the note), pulled by SHAPE towards those of one filed until they
// are in tune (4 and 10). BAR lets go of the clamp: 2.71, 5.15 and 8.43 times, as glockenspiel bars were measured, with one
// quiet twist; SHAPE then undercuts it, to 3 on the way (a xylophone's) and 4 and 10 (a vibraphone's, a marimba's). TUBE
// rolls it up: the ear hears a note that is hardly there, under partials at .65, 1.25, 1.99, 2.86 and 3.81 of it.
// How long each overtone lasts is the matter's: in steel bars the second bend is gone in a tenth of the note's time, in wood
// each lasts as its pitch is low, in a tube they last together. Sources: docs/METALBOX.md.
void Metalbox::tune(Tine &t, int note) {
  if (t.tuned) { ghostL += t.outL;ghostR += t.outR; }   // (what it was sounding fades in its place)
  t = Tine();
  t.tuned = true;t.note = note;
  t.f0 = 440.f * std::exp2((float(note) - 69.f) / 12.f);
  uint32_t h = (seed ^ uint32_t(note) * 0x9e3779b1u) * 2654435761u;
  auto own = [&] { h ^= h << 13; h ^= h >> 17; h ^= h << 5; return float(h >> 8) / 8388608.f - 1; };   // -1 .. 1, this tine's
  own();
  const float shape = v[LmShape], place = v[LmPlace], twist = v[LmTwist], felt = v[LmFelt], bar = v[LmBar], wood = v[LmWood], tube = v[LmTube], boxed = v[LmBox];
  const float blade = lerp(7.4f, 9.8f, .5f + .5f * own());
  const float pair = (.0011f + .0007f * own()) * (1 - .5f * bar), off2 = 1 + .012f * own() * (1 - .7f * bar), off3 = 1 + .015f * own() * (1 - .7f * bar);   // (a bar is cut truer than a tine)
  auto ratioOf = [&](int k, float cut) {
    if (k == 0) return 1.f;
    if (k == 1) return geo(1 + pair, .65f, tube);
    if (k == 2) return geo(geo(geo(6.267f, 2.71f, bar), 4, cut), 1.99f, tube) * off2;
    if (k == 3) return geo(geo(geo(17.55f, 5.15f, bar), 10, cut), 2.86f, tube) * off3;
    if (k == 4) return geo(geo(blade, 3.6f, bar), 1.25f, tube);
    return geo(geo(blade * 3.02f, 8.43f * geo(1, 2, cut), bar), 3.81f, tube);
  };
  auto secondsOf = [&](int k, float p, float matter) {
    static const float steel[Modes] = {1, .9f, .1f, .07f, .3f, .09f}, cut[Modes] = {1, .9f, .22f, .1f, .2f, .06f}, pipe[Modes] = {1, .6f, .9f, .7f, .8f, .5f};
    const size_t i = size_t(k);
    const float ring = geo(.7f, 18, v[LmRing]) * std::pow(220.f / t.f0, .5f + .3f * matter) * (1 - .8f * felt) * geo(1, .15f, matter);
    const float strip = (k == 1 ? .8f : 1.f) / (1 + .32f * std::max(0.f, p - 1) * (k >= 4 ? 1.7f : 1.f));
    const float free = geo(geo(steel[i], cut[i], shape), std::min(1.f, 1 / p), matter);
    const float tube2 = k < 2 ? 1 + 1.2f * boxed * bar : 1.f;   // (the tube under a bar takes the note from it, and so shortens it)
    return std::clamp(ring * geo(geo(strip, free, bar), pipe[i], tube) / (1 + 2.2f * felt * felt * std::max(0.f, p - 1)) / tube2, .02f, 16.f);
  };
  // Where it is struck. A tine: at the tip every mode answers; further in, the overtones go quiet and turn over, one by one.
  // (The phase8's plate lies under the strip towards the clamp, where the bends are large against the note: so they are louder
  // in it than a box lets through.) A bar: its own shapes. A tube: as tubular bells were measured.
  const float plate = lerp(1, 1.8f, (1 - bar) * (1 - boxed));
  auto reachOf = [&](int k) {
    if (k == 0) return lerp(1, .06f, tube);
    if (k == 1) return lerp(lerp(.22f, .05f, bar), .1f, tube);
    if (k == 2) return lerp(lerp(.8f * plate * std::cos(1.35f * place), .62f * bend(0, place), bar), .5f, tube);
    if (k == 3) return lerp(lerp(.62f * plate * std::cos(3.1f * place), .7f * bend(1, place), bar), 1, tube);
    if (k == 4) return lerp(lerp(.75f, .3f, bar) * twist * (1 - .4f * place), .13f, tube);
    return lerp(lerp(.5f * twist * std::cos(2.2f * place), .45f * bend(2, place), bar), .7f, tube);
  };
  // TURN and SETTLE: each mode has a place it goes to while it rings. The chord it settles into is octaves and fifths, so it
  // suits any key.
  const float turn = v[LmTurn], settle = v[LmSettle], woodTo = lerp(wood, 1 - wood, turn), shapeTo = lerp(shape, 1 - shape, turn);
  const float into = settle <= .5f ? settle * 2 : 0.f, out = settle > .5f ? settle * 2 - 1 : 0.f;
  auto chord = [&](float p) {
    static const float step[10] = {1, 1.5f, 2, 3, 4, 6, 8, 12, 16, 24};
    float best = 1;
    for (int j = 0; j < 10; ++j) if (std::fabs(std::log(step[j] / p)) < std::fabs(std::log(best / p))) best = step[j];
    return best;
  };
  const float dark = lerp(lerp(-.45f, -.15f, bar), 0, tube);   // (the plate hears how far a mode swings, not how fast; a bar, lying free, is brighter)
  for (int k = 0; k < Modes; ++k) {
    const size_t i = size_t(k);
    const float p = ratioOf(k, shape), first = k > 1 && out > 0 ? geo(p, chord(p), out) : p;
    float last = k > 1 && turn > 0 ? ratioOf(k, shapeTo) : p;
    if (k > 1 && into > 0) last = geo(last, chord(last), into);
    t.omega[i] = Two * t.f0 * first / Fs;
    t.omegaTo[i] = Two * std::min(t.f0 * last, 15000.f) / Fs;
    const bool heard = t.f0 * first < 15000;
    t.w[i] = heard ? reachOf(k) * std::pow(first, dark) : 0;
    t.tip[i] = heard ? 1.f : 0.f;
    t.keep[i] = fallTo(secondsOf(k, first, wood));
    t.keepTo[i] = fallTo(secondsOf(k, last, woodTo));
    t.c[i] = t.keep[i] * std::cos(t.omega[i]);t.s[i] = t.keep[i] * std::sin(t.omega[i]);
  }
  // The box: it swells after a low note and is there at once for a high one, as a vibraphone's tubes do.
  const float quick = fallTo(std::clamp(.35f * 175 / t.f0, .05f, .5f));
  t.boxC = quick * std::cos(t.omega[0]);t.boxS = quick * std::sin(t.omega[0]);t.boxFeed = 2 * (1 - quick);
  const float side = .5f + .5f * v[LmSpread] * own();   // (a kalimba's thumbs: each tine on a side of its own)
  t.left = std::cos(side * Pi / 2);t.right = std::sin(side * Pi / 2);
  t.phase = rand();
}

bool Metalbox::push(const Note &n) {
  if (queue.size() >= capacity) return false;
  auto at = queue.end();
  while (at != queue.begin() && (at - 1)->start > n.start) --at;
  queue.insert(at, n);
  return true;
}
bool Metalbox::note(int delay, int length, int note, int velocity) {
  Note n{clock + std::max(0, delay), std::max(1, length), std::clamp(note, 12, 120), float(std::clamp(velocity, 1, 127)) / 127.f};
  if (!push(n)) return false;
  const double beats = metalboxShiftBeats(int(std::lround(v[LmShift] * 100)));
  if (beats > 0) { n.start += int64_t(std::lround(beats * 60 / bpmNow * double(Fs)));n.velocity *= .72f;push(n); }
  return true;
}
void Metalbox::release() { queue.clear();for (auto &t : tine) if (t.held) t.end = std::min(t.end, clock); }
int Metalbox::active() const {
  int n = 0;
  for (const auto &t : tine) n += t.tuned && (t.held || t.pulse < t.pulseEnd || (t.energy() > 3e-4f && (t.stage != Tine::Off || v[LmAir] > 0)));
  return n + int(queue.size());
}

void Metalbox::strike(const Note &n) {
  Tine *t = nullptr;
  for (auto &x : tine) if (x.tuned && x.note == n.note) t = &x;
  if (!t) for (auto &x : tine) if (!x.tuned) { t = &x;break; }
  if (!t) {   // the quietest: one let go before one held, then the one heard least, then the oldest
    auto cost = [](const Tine &x) { return (x.held ? 100.f : 0.f) + x.env * x.energy() * 10 + x.energy(); };
    t = &tine[0];
    for (auto &x : tine) if (cost(x) < cost(*t) || (cost(x) == cost(*t) && x.age < t->age)) t = &x;
  }
  if (!t->tuned || t->note != n.note) tune(*t, n.note);
  t->age = ++ages;
  const float hard = std::clamp(v[LmHard] * (.6f + .5f * n.velocity), 0.f, 1.f);
  const float strength = (.3f + .7f * v[LmVelocity]) * (.3f + .7f * n.velocity);
  // The pulse: at once, then letting go; long when soft. Its push on the fundamental is measured, so a soft strike is no quieter.
  // (A mallet stays a little shorter the harder it comes, as a round head on a flat bar does.)
  const float bar = v[LmBar], seconds = std::min(geo(.0034f, .00011f, hard) * lerp(1, std::pow(std::max(n.velocity, .1f), -.2f), bar), .6f / t->f0);
  t->pulseFrames = std::max(4, int(seconds * Fs));t->pulse = 0;t->rise = .35f * bar;
  // UNFOLD: the highest first, the note last.
  static const int turnOf[Modes] = {5, 5, 3, 1, 2, 0};
  t->pulseEnd = t->pulseFrames;
  for (size_t k = 0; k < Modes; ++k) { t->wait[k] = int(v[LmUnfold] * .28f * Fs * float(turnOf[k]) / 5);t->pulseEnd = std::max(t->pulseEnd, t->wait[k] + t->pulseFrames); }
  float x = 0, y = 0;
  for (int i = 0; i < t->pulseFrames; ++i) { const float f = pull(i, t->pulseFrames, t->rise), a = t->omega[0] * float(i);x += f * std::cos(a);y += f * std::sin(a); }
  // A held sound with a slow attack is hardly struck: the coil brings it up.
  const float soft = sustains ? lerp(1, .04f, std::min(1.f, (v[LmEnvelope] - .5f) * 2.6f)) : 1.f;
  t->pulseGain = strength * soft / std::max(.5f, std::sqrt(x * x + y * y));
  t->drag = std::pow(sustains ? 1.f : lerp(.8f, .55f, bar), 1.f / float(t->pulseFrames));   // (a mallet also stops some of what the bar was doing, a thumb less; the coil touches nothing)
  t->struck = clock;
  t->target = strength * .85f;
  t->held = true;t->end = clock + n.length;
  t->stage = Tine::Attack;
  t->dive = 1;
  if (mod == LmDive) t->phase = 0;
  // HAND: the tine nearest in tune with it that nobody is playing: an octave, a fifth, a fourth, a third.
  t->partner = -1;t->woke = false;
  if (v[LmHand] > 0) {
    static const int close[12] = {1, 0, 0, 5, 4, 3, 0, 2, 0, 0, 0, 0};
    int best = 99;
    for (int k = 0; k < Tines; ++k) {
      const auto &o = tine[size_t(k)];
      if (!o.tuned || &o == t || o.held || o.note == t->note) continue;
      const int rank = close[std::abs(o.note - t->note) % 12];
      if (rank > 0 && rank < best) { best = rank;t->partner = k; }
    }
  }
  // The frame: a knock, a tick, and a shake for every other tine.
  const float knock = strength * soft;
  const float body = lerp(1, .55f, bar) + 1.1f * v[LmWood];   // (wood is half knock, steel hardly any)
  frameIm[0] += v[LmFrame] * .5f * knock * body;frameIm[1] += v[LmFrame] * .3f * knock * (.4f + hard) * body;
  tick = std::max(tick, knock * hard * (.1f + .25f * v[LmFrame]));
  if (v[LmSympathy] > 0)
    for (auto &o : tine) if (o.tuned && &o != t) {
      const float push = v[LmSympathy] * .1f * knock * (.6f + .4f * rand());
      o.im[0] += push;o.im[2] += push * .25f * o.w[2];o.im[3] += push * .2f * o.w[3];o.im[4] += push * .2f * o.w[4];
    }
}

// n frames with nothing new struck in them.
void Metalbox::segment(float *out, int n) {
  const float gap = .56f * v[LmGap], air = v[LmAir] * v[LmAir] * .95f, velocity = v[LmVelocity];
  const float bar = v[LmBar], middle = lerp(2.4f, 1.5f, bar);   // (a tine folds from VELOCITY's middle, as the phase8 does; a bar later, and stays clean)
  const float drive = velocity < .5f ? lerp(.75f, middle, velocity * 2) : geo(middle, 6.8f, (velocity - .5f) * 2);
  const float foldGain = 1 / std::sin(std::min(drive, Pi / 2));
  const float touch = v[LmBolt] > 0 ? lerp(.8f, .07f, v[LmBolt]) : 1e9f;
  const float depth = v[LmDepth];
  const float share = .1f + .35f * v[LmHard], round = .5f * (1 - .8f * bar);
  // (a vibraphone's motor turns lids in its tubes: the beat is on the box alone)
  const bool tremolo = mod == LmTremolo;
  const float onBox = tremolo ? v[LmBox] * bar : 0.f, pace = geo(.08f, 4, v[LmPace]);
  const float box = v[LmBox], bare = 1 - .7f * box, limber = .0028f * (1 - v[LmBar]);
  const float lowK = 1 - std::exp(-Two * 22 / Fs);
  float rattle[Block] = {};
  // ---- HAND: what a tine loses its partner gains, and no more
  if (v[LmHand] > 0)
    for (auto &t : tine) {
      if (!t.tuned || t.partner < 0 || t.pulse < t.pulseEnd) continue;
      auto &o = tine[size_t(t.partner)];
      if (!o.tuned || o.held) { t.partner = -1;continue; }
      const float has = t.re[0] * t.re[0] + t.im[0] * t.im[0], part = 1 - std::exp(-float(n) / (Fs * geo(2.5f, .2f, v[LmHand]))), give = has * part;
      if (has < 1e-7f) { t.partner = -1;continue; }
      const float less = std::sqrt(1 - part), had = o.re[0] * o.re[0] + o.im[0] * o.im[0];
      t.re[0] *= less;t.im[0] *= less;
      if (had > 1e-8f) { const float more = std::sqrt((had + give) / had);o.re[0] *= more;o.im[0] *= more; } else { o.re[0] = 0;o.im[0] = std::sqrt(had + give); }
      if (!t.woke) { t.woke = true;o.partner = -1;o.struck = clock;o.target = t.target;o.stage = Tine::Attack; }
    }
  for (auto &t : tine) {
    if (!t.tuned) continue;
    if (t.held && clock >= t.end) { t.held = false;if (sustains || t.stage == Tine::Attack) t.stage = Tine::Release; }
    const bool striking = t.pulse < t.pulseEnd;
    const float swing = t.energy();
    for (size_t k = 1; k < Modes; ++k) if (std::fabs(t.re[k]) + std::fabs(t.im[k]) < 1e-9f) t.re[k] = t.im[k] = 0;
    if (!striking && swing < 1e-5f) { t.stage = Tine::Off;t.env = 0;t.re.fill(0);t.im.fill(0);t.boxRe = t.boxIm = 0;t.outL = t.outR = 0;continue; }
    // ---- the fundamental: a far swing stiffens the steel (a few cents sharp), and the coil holds it where ENVELOPE wants it
    const float a = std::sqrt(t.re[0] * t.re[0] + t.im[0] * t.im[0]), stiff = 1 + limber * std::min(a * a, 2.f);
    const bool driven = t.held && sustains && !striking;
    // (the coil is fed by the tine's own pickup: it brings each mode to its share and keeps it there)
    const float hurry = 1 / (Fs * std::max(.012f, attackSeconds * .3f));
    const float age = float(clock - t.struck) / Fs;
    for (size_t k = 0; k < Modes; ++k) {
      if (!driven && !t.fed && !travels && k > 1) break;   // (once more after the coil lets go, or its push would stay)
      float w = t.omega[k], r = t.keep[k];
      if (travels) {   // each mode in its own time, the lowest first
        const float u = 1 - std::exp(-age / (pace * (.6f + .2f * float(k))));
        w = geo(w, t.omegaTo[k], u);r = geo(r, t.keepTo[k], u);
      }
      if (driven) {
        const float now = k == 0 ? a : std::sqrt(t.re[k] * t.re[k] + t.im[k] * t.im[k]), want = t.target * std::fabs(t.w[k]) * (k < 2 ? 1.f : lerp(share, .8f, v[LmTube]));
        if (want > 1e-5f) r *= std::exp(std::clamp(want / std::max(now, 1e-4f) - 1, -1.f, 1.f) * hurry * (k < 2 ? 1.f : .5f));
      }
      if (k < 2) w *= stiff;
      t.c[k] = r * std::cos(w);t.s[k] = r * std::sin(w);
    }
    t.fed = driven;
    // ---- the AM's oscillator
    float am = 0;
    if (depth > 0) {
      if (mod == LmTremolo) am = geo(.35f, 17, v[LmRate]);
      else if (mod == LmDive) { am = t.f0 * std::exp2(4.2f * t.dive);t.dive *= std::exp(-float(n) / (Fs * geo(.5f, .012f, v[LmRate]))); }
      else am = t.f0 * ratio;
      am = std::min(am, 15000.f) / Fs;
      if (tremolo) t.phase = motor;   // (one motor for all)
    }
    const float makeup = 1 + (tremolo ? .25f : .55f) * depth * (1 - onBox);
    for (int i = 0; i < n; ++i) {
      if (t.pulse < t.pulseEnd) {
        for (size_t k = 0; k < Modes; ++k) {
          const int q = t.pulse - t.wait[k];
          if (q < 0 || q >= t.pulseFrames) continue;
          t.re[k] *= t.drag;t.im[k] = t.im[k] * t.drag + t.w[k] * t.pulseGain * pull(q, t.pulseFrames, t.rise);
        }
        ++t.pulse;
      }
      // ---- the AM: a sine; TREMOLO's stays open and dips, as the phase8's is drawn
      float closed = 0;
      if (depth > 0) {
        t.phase += am;if (t.phase >= 1) t.phase -= 1;
        closed = .5f - .5f * std::sin(Two * t.phase);
        if (tremolo) closed *= closed;
        closed *= depth;
      }
      float x = 0;
      for (size_t k = 0; k < Modes; ++k) {
        const float re = t.c[k] * t.re[k] - t.s[k] * t.im[k], im = t.s[k] * t.re[k] + t.c[k] * t.im[k];
        t.re[k] = re;t.im[k] = im;x += re * t.tip[k];
      }
      // ---- the bolt: past `touch` the tine pushes it, and is pushed back, as hard all through one touch and the same
      // way for every mode. A touch begins and ends between samples, which would leave the steel a little more than it had, each
      // time, until a high bar rattled for ever: so what it has is measured, and it leaves with no more than it came with.
      if (x > touch) {
        if (!t.touching) { t.touching = true;t.had = t.store(); }
        const float push = std::min(x - touch, .5f) * t.grip;
        for (size_t k = 0; k < Modes; ++k) t.im[k] += .55f * push * std::fabs(t.w[k]);
        rattle[i] += push;
      } else if (t.touching) {
        t.touching = false;t.grip = .75f + .5f * rand();
        const float has = t.store();
        if (has > t.had && t.pulse >= t.pulseEnd) { const float less = std::sqrt(t.had / has);for (size_t k = 0; k < Modes; ++k) { t.re[k] *= less;t.im[k] *= less; } }
      }
      // ---- the box: it answers the note and little else
      if (box > 0) {
        const float re = t.boxC * t.boxRe - t.boxS * t.boxIm + x * t.boxFeed, im = t.boxS * t.boxRe + t.boxC * t.boxIm;
        t.boxRe = re;t.boxIm = im;x = x * bare + re * box * .85f * (1 - closed * onBox);
      }
      // ---- the pickup: a plate under the tine, and a condenser's rule
      const float near = x / std::sqrt(1 + round * x * x), plate = near / (1 - gap * near);
      t.low += (plate - t.low) * lowK;
      const float raw = plate - t.low;
      // ---- the envelope
      switch (t.stage) {
        case Tine::Attack: t.env += (1.03f - t.env) * attackK;if (t.env >= 1) { t.env = 1;t.stage = sustains ? (t.held ? Tine::Sustain : Tine::Release) : Tine::Decay; } break;
        case Tine::Decay: t.env *= decayK;break;
        case Tine::Release: t.env *= releaseK;break;
        default: break;
      }
      float voice = 0;
      // ---- the wavefolder: a sine's, its integral taken between samples so that the folds do not alias
      const float u = drive * raw, integral = -std::cos(u);
      if (t.env > 1e-5f) {
        const float step = u - t.foldAt;
        const float folded = std::fabs(step) > 2e-3f ? (integral - t.foldIntegral) / step : std::sin(.5f * (u + t.foldAt));
        voice = folded * foldGain * t.env;
        if (depth > 0) voice *= (1 - closed * (1 - onBox)) * makeup;
      }
      t.foldAt = u;t.foldIntegral = integral;
      const float y = voice * (.45f + .55f * std::min(1.f, velocity * 2)) + raw * air;
      t.outL = y * t.left;t.outR = y * t.right;
      out[i * 2] += t.outL;out[i * 2 + 1] += t.outR;
    }
    if (t.env < 1e-5f && t.stage != Tine::Attack) { t.env = 0;t.stage = Tine::Off; }
  }
  if (tremolo && depth > 0) { motor += float(n) * geo(.35f, 17, v[LmRate]) / Fs;motor -= std::floor(motor); }
  // ---- the bolt's own noise, the frame's knock and tick, and what a tine tuned anew left behind
  const float knock = lerp(.2f, .45f, bar) + .5f * v[LmAir];   // (a tine's frame is heard through AIR, a bar's knock with the bar)
  for (int i = 0; i < n; ++i) {
    const float re = rattleC * rattleRe - rattleS * rattleIm, im = rattleS * rattleRe + rattleC * rattleIm + rattle[i] * (rand() * 2 - 1);
    rattleRe = re;rattleIm = im;
    float y = re * 1.6f;
    for (size_t k = 0; k < 2; ++k) { const float fr = frameC[k] * frameRe[k] - frameS[k] * frameIm[k], fi = frameS[k] * frameRe[k] + frameC[k] * frameIm[k];frameRe[k] = fr;frameIm[k] = fi;y += fr * knock; }
    if (tick > 1e-5f) { const float w = (rand() * 2 - 1) * tick;y += w - tickLast;tickLast = w;tick *= .991f; } else tickLast = 0;
    ghostL *= .985f;ghostR *= .985f;
    out[i * 2] += y * .7f + ghostL;out[i * 2 + 1] += y * .7f + ghostR;
  }
  // (what has faded to nothing is nothing: no work on numbers too small to hear)
  if (std::fabs(rattleRe) + std::fabs(rattleIm) < 1e-9f) rattleRe = rattleIm = 0;
  for (size_t k = 0; k < 2; ++k) if (std::fabs(frameRe[k]) + std::fabs(frameIm[k]) < 1e-9f) frameRe[k] = frameIm[k] = 0;
  if (std::fabs(ghostL) + std::fabs(ghostR) < 1e-9f) ghostL = ghostR = 0;
  clock += n;
}

void Metalbox::block(float *out) {
  std::fill(out, out + Block * 2, 0.f);
  size_t used = 0;int at = 0;
  const int64_t end = clock + Block;
  while (used < queue.size() && queue[used].start < end) {
    const Note n = queue[used++];
    const int from = std::max(at, int(n.start - (end - Block)));
    if (from > at) { segment(out + at * 2, from - at);at = from; }
    strike(n);
  }
  queue.erase(queue.begin(), queue.begin() + long(used));
  if (at < Block) segment(out + at * 2, Block - at);
  for (int i = 0; i < Block * 2; ++i) { const float x = out[i] * .5f;out[i] = std::isfinite(x) ? std::clamp(x, -4.f, 4.f) : 0.f; }
}
} // namespace amalthea
