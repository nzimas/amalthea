// ORCHESTRA's playhead: see orchestra_heads.hpp and docs/ORCHESTRA.md.
#include "orchestra_heads.hpp"
#include "granola.hpp"
#include <algorithm>
#include <cmath>
#include <numeric>
namespace amalthea {
namespace {
constexpr OrchestraRatio Ratio[OrchestraSpeeds] = {{1, 8}, {1, 6}, {1, 4}, {1, 3}, {1, 2}, {2, 3}, {3, 4}, {1, 1}, {4, 3}, {3, 2}, {2, 1}, {3, 1}, {4, 1}};
constexpr float Rise = 1.f / 88, Fall = 1.f / 220;   // a crossfade: in over 2 ms (a hit keeps its edge), out over 5
constexpr int BellSlices[] = {4, 8, 16, 32}, BellHold[] = {1, 2, 4, 8};
constexpr int CrawlSlice[] = {2, 4, 8, 16};  // of a bar
constexpr int WindowSize[] = {1, 2, 4, 8, 16, 32};
constexpr double WindowJump[] = {0, 4, 2, 1, .5, .25};   // bars
constexpr int BurstHeads[] = {2, 3, 4, 6, 8};constexpr double BurstLength[] = {.25, .5, 1};
constexpr int StepOf[] = {16, 8, 4}, SlipEvery[] = {1, 2, 4, 8}, RelayLength[] = {16, 8, 4, 2, 1};
struct Path { const char *name;int on, back; };
constexpr Path Paths[] = {{"FORWARD", 1, 0}, {"3 ON, 1 BACK", 3, 1}, {"2 ON, 1 BACK", 2, 1}, {"RANDOM", 0, 0}};

template <class T, size_t N> constexpr int count(const T (&)[N]) { return int(N); }
uint32_t hash(uint32_t a, uint64_t b, uint32_t c = 0, uint32_t d = 0) {
  uint64_t h = a * 0x9e3779b97f4a7c15ull ^ b * 0xc2b2ae3d27d4eb4full ^ (uint64_t(c) << 32 | d) * 0x165667b19e3779f9ull;
  h ^= h >> 32;h *= 0xd6e8feb86659fd93ull;h ^= h >> 32;h *= 0xd6e8feb86659fd93ull;h ^= h >> 32;return uint32_t(h);
}
float chance(uint32_t h) { return float(h >> 8) * (1.f / 16777216.f); }
int64_t wrap(int64_t x, int64_t n) { x %= n;return x < 0 ? x + n : x; }
int64_t begins(int64_t k, double len) { return int64_t(std::ceil(double(k) * len - 1e-6)); }   // the first frame of step k
int64_t stepAt(int64_t t, double len) { int64_t k = int64_t(double(t) / len);while (begins(k + 1, len) <= t) ++k;while (k > 0 && begins(k, len) > t) --k;return k; }

struct Settings { int count;const char *name; };
// the choices of each WANDER and COPIES setting (0: a percentage)
int wanderCount(int mode, int f) {
  if (mode == OwBells) return f == 0 ? count(BellSlices) : f == 1 ? 8 : count(BellHold);
  if (mode == OwCrawl) return f == 0 ? count(CrawlSlice) : f == 1 ? 16 : count(Paths);
  return f == 0 ? count(WindowSize) : f == 1 ? 0 : count(WindowJump);
}
int copiesFields(int mode) { return mode == OcOff ? 0 : mode == OcOutburst ? 4 : 3; }
int copiesCount(int mode, int f) {
  switch (mode) {
    case OcOutburst: return f == 0 ? count(BurstHeads) : f == 3 ? count(BurstLength) : 0;
    case OcSlip: return f == 0 ? count(StepOf) : f == 1 ? count(SlipEvery) : 0;
    case OcRelay: return f == 0 ? 65 : f == 2 ? count(RelayLength) : 0;
    default: return f == 0 ? 3 : f == 1 ? count(StepOf) : 0;
  }
}
std::string part(int of) { return of == 1 ? "1 BAR" : "1/" + std::to_string(of); }
std::string percent(int v) { return std::to_string(v) + "%"; }

// ---------------------------------------------------------------- one playhead: DIRECTION and WANDER
struct Lap { int64_t start = 0, length = 1;int64_t number = 0; };
double lapLength(const OrchestraRam &r) { const auto q = r.rate;return double(r.whole) * double(q.den) / double(q.num); }
Lap lapAt(const OrchestraRam &r, int64_t at) {
  const double len = lapLength(r);Lap l;l.number = stepAt(at, len);l.start = begins(l.number, len);
  l.length = std::min(r.frames, begins(l.number + 1, len) - l.start);return l;
}
struct Place { int64_t pos = 0;int dir = 1;int64_t until = 0; };

// The parts a loop is cut into, near `want`, so that each holds as many whole steps.
int evenly(int steps, int want) {
  if (steps % want == 0) return want;
  int best = 0;for (int k = 4; k <= 32; ++k) if (steps % k == 0 && (!best || std::abs(k - want) < std::abs(best - want))) best = k;
  return best ? best : want;
}

Place base(const OrchestraPlay &p, const OrchestraHeads::Scene &s, int64_t at) {
  const auto &r = *s.ram;const auto q = r.rate;const Lap lap = lapAt(r, at);
  const int64_t L = lap.length, i = at - lap.start;
  const double bar = double(s.rec()) * double(q.den) / double(q.num);   // a bar of the recording, at this SPEED
  Place o;o.until = lap.start + L;
  if (o.until <= at) o.until = at + 1;
  const bool turned = p.direction == OdBackward || (p.direction == OdPingPong && lap.number & 1);
  if (p.wander == OwCrawl) {
    const auto &w = p.w[OwCrawl];const double len = std::max(64., bar / CrawlSlice[w[0]]);
    const int64_t k = stepAt(at, len), slices = std::max<int64_t>(1, int64_t(std::lround(lapLength(r) / len))), g = k / (w[1] + 1);
    const auto &path = Paths[w[2]];int64_t c = g;
    if (!path.on || p.direction == OdRandom) c = hash(p.seed, uint64_t(g), 11) % uint32_t(slices);
    else if (path.back) { const int turn = path.on + path.back;const int64_t block = g / turn, in = g % turn;c = block * (path.on - path.back) + (in < path.on ? in : 2 * path.on - 2 - in); }
    if (p.direction == OdDrunk) c += int64_t(hash(p.seed, uint64_t(g), 12) % 3) - 1;
    const bool back = p.direction == OdBackward || (p.direction == OdPingPong && (g / slices) & 1);
    c = wrap(c, slices);if (back) c = slices - 1 - c;
    const int64_t a = begins(k, len), b = begins(k + 1, len), w0 = at - a;
    o.pos = wrap(begins(c, len) + (back ? b - a - 1 - w0 : w0), L);o.dir = back ? -1 : 1;o.until = b;
    return o;
  }
  if (p.wander == OwWindow) {
    const auto &w = p.w[OwWindow];const double len = double(s.bar) / WindowSize[w[0]];
    const int64_t k = stepAt(at, len), a = begins(k, len), b = begins(k + 1, len);
    const double grid = bar / 16;const int64_t slices = std::max<int64_t>(1, int64_t(std::lround(lapLength(r) / grid)));
    int64_t c = std::min<int64_t>(slices - 1, int64_t(std::lround(double(w[1]) * .01 * double(slices))));int64_t end = b;
    if (WindowJump[w[2]] > 0) {
      const double hop = WindowJump[w[2]] * double(s.bar);const int64_t h = stepAt(at, hop);end = std::min(end, begins(h + 1, hop));
      if (h) c = hash(p.seed, uint64_t(h), 13) % uint32_t(slices);
    }
    const bool back = p.direction == OdBackward || (p.direction == OdPingPong && k & 1);
    o.pos = wrap(begins(c, grid) + (back ? b - a - 1 - (at - a) : at - a), L);o.dir = back ? -1 : 1;o.until = end;
    return o;
  }
  if (p.direction == OdRandom || p.direction == OdDrunk) {   // beats out of order; or never more than two away from where they belong
    const int steps = std::max(1, s.bars * s.steps), per = s.bars > 2 && steps % 4 == 0 ? 4 : steps % 2 == 0 ? 2 : 1, units = steps / per;const double len = double(L) / units;
    const int64_t j = stepAt(i, len), a = begins(j, len);
    const uint32_t h = hash(p.seed, uint64_t(lap.number) * uint64_t(units) + uint64_t(j), 14);
    int64_t to = p.direction == OdRandom ? int64_t(h % uint32_t(units)) : wrap(j + int64_t(h % 5) - 2, units);
    if (!lap.number && !j) to = 0;   // (it starts where the loop starts)
    o.pos = std::min(L - 1, begins(to, len) + (i - a));o.until = std::min(o.until, lap.start + begins(j + 1, len));
  } else { o.pos = turned ? L - 1 - i : i;o.dir = turned ? -1 : 1; }
  if (p.wander == OwBells) {   // the slices as rung in this round: neighbours change places, and come all the way home
    const auto &w = p.w[OwBells];int slices = BellSlices[w[0]];
    while (slices > 4 && double(L) / slices < 1024) slices /= 2;
    if (s.measure) slices = evenly(s.bars * s.steps, slices);
    const int64_t round = lap.number / BellHold[w[2]];constexpr int Out = 8;
    const int in = int(round % (Out * 2)), rung = in <= Out ? in : Out * 2 - in;const uint64_t cycle = uint64_t(round / (Out * 2));
    uint8_t at_[32];for (int k = 0; k < slices; ++k) at_[k] = uint8_t(k);
    for (int n = 0; n < rung; ++n) for (int x = 0; x <= int(w[1]); ++x) {   // (the first slice stays: it is the one)
      const int a = 1 + int(hash(p.seed, cycle * 64 + uint64_t(n), 15, uint32_t(x)) % uint32_t(slices - 2));std::swap(at_[a], at_[a + 1]);
    }
    const double len = double(L) / slices;const int64_t j = std::min<int64_t>(slices - 1, stepAt(o.pos, len)), a = begins(j, len), b = begins(j + 1, len);
    const int64_t left = o.dir > 0 ? b - o.pos : o.pos - a + 1;
    o.pos = std::min(L - 1, begins(at_[j], len) + (o.pos - a));o.until = std::min(o.until, at + std::max<int64_t>(1, left));
  }
  return o;
}

// ---------------------------------------------------------------- GLITCH: what disturbs the bar, and where
enum Kind : int { GRoll, GTurn, GNear, GOdd, GGap, GRush, GFar, GCrowd, Kinds };
struct Event { bool on = false;int kind = GRoll;int64_t from = 0, to = 0;uint32_t h = 0; };
// INTENSITY: how much of the bar. COMPLEXITY: how varied, and how soon it is drawn anew. The first beat stays the loop's
// until INTENSITY is nearly full. A pattern of two bars comes back (1 to 4 times) before the next.
// (barFrames: the loop's own bar; grid: the session's, whose eighths they are.)
Event glitchAt(const OrchestraPlay &p, int64_t barFrames, int64_t grid, int64_t at) {
  static constexpr float Weight[8] = {0, .35f, .5f, .65f, .4f, .75f, .85f, 1};
  Event e;
  if (!p.glitch || !p.intensity) return e;
  const float in = p.intensity * .01f, cx = p.complexity * .01f;
  const int64_t bar = at / barFrames, origin = bar * barFrames;const double eighth = double(grid) / 8;const int eighths = std::max(1, int(std::ceil(double(barFrames) / eighth - 1e-3)));
  const int now = int(stepAt(at - origin, eighth)), again = cx < .35f ? 4 : cx < .7f ? 2 : 1;
  const uint64_t phrase = uint64_t(bar / (2 * again)) * 2 + uint64_t(bar & 1);
  for (int b = 0; b <= now;) {
    const uint32_t h = hash(p.seed, phrase, 21, uint32_t(b));
    const float w = b ? Weight[b < 8 ? b : 1 + b % 7] : std::max(0.f, in - .9f) * 5;
    if (chance(h) >= std::min(.9f, w * in * (.7f + .5f * in))) { ++b;continue; }
    const uint32_t g = hash(h, 1);
    const int most = in < .34f ? 1 : in < .67f ? 2 : 4, length = std::min(eighths - b, 1 + int(g % uint32_t(most)));
    if (b + length > now) {
      e.on = true;e.from = origin + begins(b, eighth);e.to = std::min(origin + barFrames, origin + begins(b + length, eighth));e.h = hash(h, 2);
      const float weight[Kinds] = {1, cx > .12f ? .2f + cx * .6f : 0, cx > .2f ? cx : 0, cx > .3f ? cx : 0, cx > .35f ? cx * .6f : 0, cx > .5f ? cx : 0, cx > .55f ? cx : 0, cx > .7f ? cx * .8f : 0};
      float all = 0;for (float x : weight) all += x;
      float pick = chance(hash(h, 3)) * all;for (e.kind = 0; e.kind < Kinds - 1 && pick >= weight[e.kind]; ++e.kind) pick -= weight[e.kind];
      return e;
    }
    b += length;
  }
  return e;
}
} // namespace

OrchestraRatio orchestraRatio(int speed) { return Ratio[std::clamp(speed, 0, OrchestraSpeeds - 1)]; }
OrchestraRatio orchestraRatio(int speed, int64_t recorded, int64_t session) {
  auto q = orchestraRatio(speed);
  if (recorded <= 0 || session <= 0 || recorded == session) return q;
  q.num *= recorded;q.den *= session;const int64_t by = std::gcd(q.num, q.den);q.num /= by;q.den /= by;return q;
}

int OrchestraHeads::plan(const OrchestraPlay &p, const Scene &s, int64_t at, Want *want, int64_t &until) {
  const auto &r = *s.ram;const auto ratio = r.rate;int n = 0;
  Place main = base(p, s, at);until = main.until;
  const Lap lap = lapAt(r, at);const int64_t L = lap.length;const double sixteenth = double(s.rec()) * double(ratio.den) / double(ratio.num) / 16;
  const int slices = std::max(1, int(std::lround(lapLength(r) / sixteenth)));
  const int64_t own = s.own(), bar = at / own, origin = bar * own;
  float gain = 1;Want extra[Desired];int extras = 0;
  const auto away = [&](const Place &q, int64_t steps) { return wrap(q.pos + q.dir * begins(std::abs(steps), sixteenth) * (steps < 0 ? -1 : 1), L); };

  // GLITCH moves the playhead itself; the copies follow it
  const Event e = glitchAt(p, own, s.bar, at);
  until = std::min({until, origin + own, origin + begins(stepAt(at - origin, double(s.bar) / 8) + 1, double(s.bar) / 8)});
  if (e.on) {
    until = std::min(until, e.to);
    const float cx = p.complexity * .01f;const int64_t in = at - e.from, D = e.to - e.from;const Place from = base(p, s, e.from);
    const uint32_t h = e.h;
    static constexpr int Even[] = {16, 8, 32, 16}, Wild[] = {24, 12, 32, 48, 16, 24};
    const int of = cx < .25f ? 16 : cx < .6f ? Even[h % 4] : Wild[h % 6];
    auto again = [&](int64_t a, int64_t b, int dir) { main.pos = wrap(from.pos + from.dir * dir * (at - e.from - a), L);main.dir = from.dir * dir;until = std::min(until, e.from + b); };
    switch (e.kind) {
      case GRoll: { const double g = double(s.bar) / of;const int64_t k = stepAt(in, g);again(begins(k, g), begins(k + 1, g), cx > .6f && k && hash(h, uint64_t(k)) % 4 == 0 ? -1 : 1);break; }
      case GTurn: main.pos = wrap(from.pos - from.dir * in, L);main.dir = -from.dir;break;
      case GNear: main.pos = away(main, (h & 1 ? 1 : -1) * int64_t(1 + h / 2 % 4));break;
      case GFar: main.pos = away(main, int64_t(1 + h % uint32_t(std::max(1, slices - 1))));break;
      case GOdd: {   // threes over the fours, the last cut filling what is left
        const double g = double(s.bar) / 16 * 3;const int64_t k = stepAt(in, g);again(begins(k, g), std::min(D, begins(k + 1, g)), 1);break;
      }
      case GGap: { const double g = double(s.bar) / (of > 16 ? 32 : 16);const int64_t k = stepAt(in, g);if (k & 1) gain = 0;until = std::min(until, e.from + begins(k + 1, g));break; }
      case GRush: {   // each repeat shorter than the last, or longer
        const int cuts = 5 + int(h % 5);const double q = .8, first = double(D) * (1 - q) / (1 - std::pow(q, cuts));const bool slows = h >> 8 & 1;
        double a = 0, b = 0;for (int k = 0; k < cuts; ++k) { a = b;b += first * std::pow(q, slows ? cuts - 1 - k : k);if (k == cuts - 1) b = double(D);if (double(in) < b) break; }
        const int64_t ia = int64_t(std::ceil(a)), ib = std::max(in + 1, int64_t(std::ceil(b)));again(std::min(in, ia), ib, 1);break;
      }
      default:   // a crowd, for a moment
        gain = .72f;
        for (int k = 0; k < 2; ++k) extra[extras++] = {&r, away(main, int64_t(1 + hash(h, uint64_t(k)) % uint32_t(std::max(1, slices - 1)))), main.dir, .5f, k ? .8f : -.8f};
    }
  }

  const auto &c = p.c[p.copies];float pan = 0;
  if (p.copies == OcOutburst) {   // it ends with the bar: the downbeat finds one playhead again
    const int64_t length = std::min(own, int64_t(std::lround(BurstLength[c[3]] * double(s.bar)))), from = origin + own - length;
    if (chance(hash(p.seed, uint64_t(bar), 31)) < c[2] * .01f) {
      if (at < from) until = std::min(until, from);
      else {
        const int most = BurstHeads[c[0]];const double third = double(length) / 3;const int stage = int(std::min<int64_t>(2, stepAt(at - from, third)));
        const int heads = stage == 0 ? std::min(2, most) : stage == 1 ? (most + 2) / 2 : most;
        const double cut = double(s.bar) / (stage == 2 ? 16 : 8);const int64_t k = stepAt(at - from, cut);
        until = std::min({until, from + begins(k + 1, cut), stage < 2 ? from + begins(stage + 1, third) : origin + own});
        const int reach = std::max(1, int(std::lround(double(slices - 1) * (.08 + .92 * c[1] * .01))));
        gain *= 1 / std::sqrt(1 + .5f * float(heads - 1));
        for (int x = 1; x < heads && extras < Desired - 1; ++x) {
          const float side = (x & 1 ? -1.f : 1.f) * (.45f + .55f * float(x) / float(heads));
          extra[extras++] = {&r, away(main, int64_t(1 + hash(p.seed, uint64_t(bar) * 64 + uint64_t(k), 32, uint32_t(x)) % uint32_t(reach))), main.dir, gain * .75f, side};
        }
      }
    }
  } else if (p.copies == OcSlip) {   // a step further every few bars, until both are together again
    const int64_t k = bar / SlipEvery[c[1]];const double steps = double(k) * 16 / StepOf[c[0]];
    until = std::min(until, (k + 1) * SlipEvery[c[1]] * own);
    const int64_t off = wrap(int64_t(std::llround(steps)), slices);
    if (off && c[2]) {
      const float v = c[2] * .01f, even = 1 / std::sqrt(1 + v * v);gain *= even;pan = -.3f;
      extra[extras++] = {&r, away(main, off), main.dir, gain * v, .3f};
    }
  } else if (p.copies == OcRelay) {   // another seat's loop, from where it is
    const double len = double(s.bar) / RelayLength[c[2]];const int64_t k = stepAt(at, len);until = std::min(until, begins(k + 1, len));
    if (k && chance(hash(p.seed, uint64_t(k), 33)) < c[1] * .01f) {
      const Other *o = nullptr;
      if (c[0]) { if (c[0] - 1 < s.others && c[0] - 1 != s.self && s.other[c[0] - 1].ram) o = &s.other[c[0] - 1]; }
      else { int have = 0;for (int x = 0; x < s.others; ++x) have += x != s.self && s.other[x].ram;if (have) { int pick = int(hash(p.seed, uint64_t(k), 34) % uint32_t(have));for (int x = 0; x < s.others && !o; ++x) if (x != s.self && s.other[x].ram && !pick--) o = &s.other[x]; } }
      if (o) { const Lap l = lapAt(*o->ram, o->at);const int64_t in = std::min(o->at - l.start, l.length - 1);until = std::min(until, at + std::max<int64_t>(1, l.length - in));if (gain > 0) want[n++] = {o->ram, in, 1, gain, 0};gain = 0; }
    }
  } else if (p.copies == OcHocket) {   // one voice at a time, passed between places in the loop
    const int heads = 2 + c[0];const double len = double(s.bar) / StepOf[c[1]];const int64_t k = stepAt(at, len);until = std::min(until, begins(k + 1, len));
    const uint32_t pattern = hash(p.seed, uint64_t(bar / 4), 35);const int who = int((uint32_t(k) + (pattern >> (k % 8) & 1)) % uint32_t(heads));
    if (who) {
      const int reach = std::max(1, int(std::lround(double(slices) * (.1 + .9 * c[2] * .01) / heads)));
      main.pos = away(main, int64_t(who) * reach);
    }
    pan = heads > 1 ? -.7f + 1.4f * float(who) / float(heads - 1) : 0;
  }
  if (gain > 0) want[n++] = {&r, main.pos, main.dir, gain, pan};
  for (int k = 0; k < extras && n < Desired; ++k) if (extra[k].gain > 0) want[n++] = extra[k];
  until = std::max(until, at + 1);
  return n;
}

void OrchestraHeads::reset() {
  for (auto &v : read) { if (v.ram) v.ram->users.fetch_sub(1, std::memory_order_release);v = Read{}; }
  live = 0;next = -1;shown = 0;ram = nullptr;
}

void OrchestraHeads::render(const OrchestraPlay &p, const Scene &s, int64_t at, int n, float *out, bool soft) {
  bool first = next < 0;
  if (at != next || !(p == seen) || s.ram != ram || s.bar != bar || s.measure != measure) until = at;   // (moved, or told otherwise: where to be is worked out again)
  seen = p;ram = s.ram;bar = s.bar;measure = s.measure;
  Want want[Desired];
  for (int done = 0; done < n;) {
    const int64_t t = at + done;
    if (t >= until) {
      Scene now = s;Other moved[64];
      if (s.other && p.copies == OcRelay) { const int k = std::min(s.others, 64);for (int x = 0; x < k; ++x) { moved[x] = s.other[x];moved[x].at += done; } now.other = moved;now.others = k; }
      const int count = s.ram && s.ram->frames > 0 ? plan(p, now, t, want, until) : (until = t + n, 0);
      for (auto &v : read) v.toL = v.toR = 0;
      shown = 0;
      for (int k = 0; k < count; ++k) {
        const auto &w = want[k];const float l = w.gain * std::min(1.f, 1 - w.pan), r = w.gain * std::min(1.f, 1 + w.pan);
        Read *to = nullptr;
        for (auto &v : read) if (v.ram == w.ram && v.pos == w.pos && v.dir == w.dir && v.toL == 0 && v.toR == 0) { to = &v;break; }   // (it is there already)
        if (!to) {
          for (auto &v : read) if (!v.ram) { to = &v;break; }
          if (!to) { to = &read[0];for (auto &v : read) if (v.toL + v.toR == 0 && (to->toL + to->toR > 0 || v.l + v.r < to->l + to->r)) to = &v;to->ram->users.fetch_sub(1, std::memory_order_release); }
          *to = Read{};to->ram = w.ram;to->pos = w.pos;to->dir = w.dir;w.ram->users.fetch_add(1, std::memory_order_acquire);
          if (first && !soft) { to->l = l;to->r = r; }   // (the loop begins: nothing to cross from)
        }
        to->toL = l;to->toR = r;
        if (shown < Shown && w.ram == s.ram) { const auto q = w.ram->rate;where[size_t(shown)] = float(double(w.pos) * double(q.num) / double(q.den) / double(std::max<int64_t>(1, w.ram->whole)));way[size_t(shown)] = w.dir;loud[size_t(shown++)] = w.gain; }
      }
    }
    first = false;const int m = int(std::min<int64_t>(n - done, until - t));float *o = out + done * 2;
    live = 0;
    for (auto &v : read) {
      if (!v.ram) continue;
      const int16_t *x = v.ram->pcm.data();const int64_t F = v.ram->frames;const float g = v.ram->gain * (1.f / 32767.f);
      if (v.pos >= F || v.pos < 0) v.pos = wrap(v.pos, F);
      for (int i = 0; i < m; ++i) {
        v.l += std::clamp(v.toL - v.l, -Fall, Rise);v.r += std::clamp(v.toR - v.r, -Fall, Rise);
        o[i * 2] += float(x[v.pos * 2]) * g * v.l;o[i * 2 + 1] += float(x[v.pos * 2 + 1]) * g * v.r;
        v.pos += v.dir;if (v.pos >= F) v.pos = 0;else if (v.pos < 0) v.pos = F - 1;
      }
      if (v.toL == 0 && v.toR == 0 && v.l <= 0 && v.r <= 0) { v.ram->users.fetch_sub(1, std::memory_order_release);v = Read{}; } else ++live;
    }
    if (s.ram && s.ram->whole > 0) { const auto q = s.ram->rate;const float by = float(double(m) * double(q.num) / double(q.den) / double(s.ram->whole));for (int k = 0; k < shown; ++k) { float &w = where[size_t(k)];w += by * float(way[size_t(k)]);w -= std::floor(w); } }   // (they move on, for the screen)
    done += m;
  }
  next = at + n;
}

// ---------------------------------------------------------------- the settings
const char *orchestraStripTabName(int t) { static const char *n[] = {"MIX", "PLAY", "WANDER", "COPIES", "GLITCH"};return n[std::clamp(t, 0, OrchestraStripTabs - 1)]; }
int orchestraPlayRows(const OrchestraPlay &p, int tab) { return tab == OpPlay ? OrchestraPlayRows : tab == OpWander ? (p.wander ? 4 : 1) : tab == OpCopies ? 1 + copiesFields(p.copies) : tab == OpGlitch ? 3 : 0; }
const char *orchestraPlayName(const OrchestraPlay &p, int tab, int f) {
  if (tab == OpPlay) { static const char *n[] = {"DIRECTION", "SPEED", "FIT", "STRETCH", "FADE IN", "FADE OUT"};return n[std::clamp(f, 0, OrchestraPlayRows - 1)]; }
  if (tab == OpGlitch) { static const char *n[] = {"GLITCH", "INTENSITY", "COMPLEXITY"};return n[std::clamp(f, 0, 2)]; }
  if (f <= 0) return tab == OpWander ? "WANDER" : "COPIES";
  if (tab == OpWander) { static const char *n[OrchestraWanders][3] = {{"", "", ""}, {"SLICES", "SWAPS", "HOLD"}, {"SLICE", "REPEATS", "PATH"}, {"SIZE", "PLACE", "JUMP"}};return n[p.wander][std::min(f - 1, 2)]; }
  static const char *n[OrchestraCopyModes][4] = {{"", "", "", ""}, {"HEADS", "SPREAD", "CHANCE", "LENGTH"}, {"STEP", "EVERY", "LEVEL", ""}, {"SEAT", "CHANCE", "LENGTH", ""}, {"HEADS", "STEP", "SPREAD", ""}};
  return n[p.copies][std::min(f - 1, 3)];
}
std::string orchestraPlayValue(const OrchestraPlay &p, int tab, int f) {
  if (tab == OpPlay) {
    static const char *d[] = {"FORWARD", "BACKWARD", "PING-PONG", "RANDOM", "DRUNK"};
    if (f == 0) return d[p.direction];
    if (f == 1) { const auto r = Ratio[p.speed];return r.den == 1 ? "X" + std::to_string(r.num) : std::to_string(r.num) + "/" + std::to_string(r.den); }
    if (f == OrFit || f == OrStretch) return (f == OrFit ? p.fit : p.stretch) ? "ON" : "OFF";
    return granolaFadeText(f == OrFadeIn ? p.fadeIn : p.fadeOut);
  }
  if (tab == OpGlitch) return f == 0 ? (p.glitch ? "ON" : "OFF") : percent(f == 1 ? p.intensity : p.complexity);
  if (tab == OpWander) {
    static const char *m[] = {"OFF", "BELLS", "CRAWL", "WINDOW"};if (f <= 0) return m[p.wander];
    const int v = p.w[p.wander][size_t(f - 1)];
    if (p.wander == OwBells) return f == 1 ? std::to_string(BellSlices[v]) : f == 2 ? std::to_string(v + 1) : BellHold[v] == 1 ? "1 LOOP" : std::to_string(BellHold[v]) + " LOOPS";
    if (p.wander == OwCrawl) return f == 1 ? part(CrawlSlice[v]) : f == 2 ? std::to_string(v + 1) : Paths[v].name;
    static const char *j[] = {"OFF", "4 BARS", "2 BARS", "1 BAR", "1/2", "1/4"};
    return f == 1 ? part(WindowSize[v]) : f == 2 ? percent(v) : j[v];
  }
  static const char *m[] = {"OFF", "OUTBURST", "SLIP", "RELAY", "HOCKET"};if (f <= 0) return m[p.copies];
  const int v = p.c[p.copies][size_t(f - 1)];
  switch (p.copies) {
    case OcOutburst: { static const char *l[] = {"1/4", "1/2", "1 BAR"};return f == 1 ? std::to_string(BurstHeads[v]) : f == 4 ? l[v] : percent(v); }
    case OcSlip: return f == 1 ? part(StepOf[v]) : f == 2 ? (SlipEvery[v] == 1 ? "1 BAR" : std::to_string(SlipEvery[v]) + " BARS") : percent(v);
    case OcRelay: return f == 1 ? (v ? std::to_string(v) : "ANY") : f == 2 ? percent(v) : part(RelayLength[v]);
    default: return f == 1 ? std::to_string(v + 2) : f == 2 ? part(StepOf[v]) : percent(v);
  }
}
float orchestraPlayBar(const OrchestraPlay &p, int tab, int f) {
  if (tab == OpPlay) return f == OrFadeIn ? float(p.fadeIn) / (GranolaFadeSteps - 1) : f == OrFadeOut ? float(p.fadeOut) / (GranolaFadeSteps - 1) : -1;
  if (tab == OpGlitch) return f == 0 ? -1 : (f == 1 ? p.intensity : p.complexity) * .01f;
  if (f <= 0) return -1;
  if (tab == OpWander) return wanderCount(p.wander, f - 1) ? -1 : p.w[p.wander][size_t(f - 1)] * .01f;
  return copiesCount(p.copies, f - 1) ? -1 : p.c[p.copies][size_t(f - 1)] * .01f;
}
void orchestraPlayStep(OrchestraPlay &p, int tab, int f, int d, bool coarse) {
  auto pick = [&](uint8_t &v, int n) { v = uint8_t(std::clamp(int(v) + d, 0, n - 1)); };
  auto share = [&](uint8_t &v) { v = uint8_t(std::clamp(int(v) + d * (coarse ? 10 : 1), 0, 100)); };
  if (tab == OpPlay) {
    if (f == 0) p.direction = uint8_t((p.direction + d + OrchestraDirections) % OrchestraDirections);
    else if (f == 1) pick(p.speed, OrchestraSpeeds);
    else if (f == OrFit) p.fit = !p.fit;
    else if (f == OrStretch) p.stretch = !p.stretch;
    else { auto &v = f == OrFadeIn ? p.fadeIn : p.fadeOut;v = uint8_t(std::clamp(int(v) + d * (coarse ? 4 : 1), 0, GranolaFadeSteps - 1)); }
  } else if (tab == OpGlitch) { if (f == 0) p.glitch = !p.glitch;else share(f == 1 ? p.intensity : p.complexity); }
  else if (tab == OpWander) {
    if (f <= 0) p.wander = uint8_t((p.wander + d + OrchestraWanders) % OrchestraWanders);
    else if (auto &v = p.w[p.wander][size_t(f - 1)]; const int n = wanderCount(p.wander, f - 1)) pick(v, n);else share(v);
  } else if (tab == OpCopies) {
    if (f <= 0) p.copies = uint8_t((p.copies + d + OrchestraCopyModes) % OrchestraCopyModes);
    else if (auto &v = p.c[p.copies][size_t(f - 1)]; const int n = copiesCount(p.copies, f - 1)) pick(v, n);else share(v);
  }
}
void orchestraPlayDraw(OrchestraPlay &p, int tab, uint32_t seed) {
  uint32_t n = 0;auto roll = [&](int of) { return int(hash(seed, ++n, 51) % uint32_t(of)); };
  p.seed = hash(seed, 0, 52) | 1u;
  if (tab == OpPlay) { const int was = p.direction;p.direction = uint8_t((was + 1 + roll(OrchestraDirections - 1)) % OrchestraDirections);
    static constexpr uint8_t Often[] = {7, 7, 7, 7, 4, 4, 10, 10, 2, 5, 6, 8, 9, 3, 11};p.speed = Often[roll(count(Often))]; }
  else if (tab == OpGlitch) { p.glitch = true;p.intensity = uint8_t(20 + roll(71));p.complexity = uint8_t(roll(101)); }
  else if (tab == OpWander) { p.wander = uint8_t(1 + roll(OrchestraWanders - 1));for (int f = 0; f < 3; ++f) { const int k = wanderCount(p.wander, f);p.w[p.wander][size_t(f)] = uint8_t(k ? roll(k) : roll(101)); } }
  else if (tab == OpCopies) {
    p.copies = uint8_t(1 + roll(OrchestraCopyModes - 1));
    for (int f = 0; f < copiesFields(p.copies); ++f) { const int k = copiesCount(p.copies, f);p.c[p.copies][size_t(f)] = uint8_t(p.copies == OcRelay && f == 0 ? 0 : k ? roll(k) : 25 + roll(66)); }
  }
}
void orchestraPlayDrawAll(OrchestraPlay &p, uint32_t seed) {
  const OrchestraPlay was = p;
  for (uint32_t turn = 0; turn < 32; ++turn) {
    auto roll = [&](uint32_t k, int of) { return int(hash(seed, turn * 16 + k, 53) % uint32_t(of)); };
    p = was;p.wander = OwOff;p.copies = OcOff;p.glitch = false;
    orchestraPlayDraw(p, OpPlay, hash(seed, turn, 54));
    if (roll(1, 2)) p.direction = OdForward;                     // (one or two ideas at a time: each stays clear)
    const int ideas = 1 + roll(2, 2);
    for (int k = 0, at = roll(3, 3); k < ideas; ++k) orchestraPlayDraw(p, OpWander + (at + k) % 3, hash(seed, turn, 55, uint32_t(k)));
    auto x = p;x.fit = false;if (!x.plain() && !(p == was)) return;
  }
}
void orchestraPlayCheck(OrchestraPlay &p) {
  auto to = [](uint8_t &v, int n) { v = uint8_t(std::min(int(v), n - 1)); };
  to(p.direction, OrchestraDirections);to(p.speed, OrchestraSpeeds);to(p.fadeIn, GranolaFadeSteps);to(p.fadeOut, GranolaFadeSteps);to(p.wander, OrchestraWanders);to(p.copies, OrchestraCopyModes);to(p.intensity, 101);to(p.complexity, 101);
  for (int m = 1; m < OrchestraWanders; ++m) for (int f = 0; f < 3; ++f) { const int k = wanderCount(m, f);to(p.w[size_t(m)][size_t(f)], k ? k : 101); }
  for (int m = 1; m < OrchestraCopyModes; ++m) for (int f = 0; f < copiesFields(m); ++f) { const int k = copiesCount(m, f);to(p.c[size_t(m)][size_t(f)], k ? k : 101); }
}
} // namespace amalthea
