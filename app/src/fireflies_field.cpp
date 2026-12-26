// SPDX-License-Identifier: GPL-3.0-or-later
// FIREFLIES' rhythm (fireflies_field.hpp).
#include "fireflies_field.hpp"
#include <algorithm>
#include <atomic>
#include <cmath>
namespace amalthea {
namespace {
constexpr float Tau = 6.28318531f;
float wrapHalf(double d) { return float(d - std::floor(d + .5)); }   // -.5 .. .5
struct Agreement { const char *name; PulseRatio r[FirefliesMost]; };
// Body 0 is the slow, heavy one. A round has every body at its top at once, whatever the ratios.
constexpr Agreement agreements[PulseAgreements] = {
  {"1 : 1", {{1, 1}, {1, 1}, {1, 1}, {1, 1}, {1, 1}, {1, 1}, {1, 1}, {1, 1}}},
  {"2 : 1", {{1, 1}, {2, 1}, {1, 1}, {2, 1}, {1, 1}, {2, 1}, {1, 1}, {2, 1}}},
  {"3 : 1", {{1, 1}, {3, 1}, {1, 1}, {1, 1}, {3, 1}, {1, 1}, {1, 1}, {3, 1}}},
  {"3 : 2", {{2, 1}, {3, 1}, {2, 1}, {3, 1}, {1, 1}, {3, 1}, {2, 1}, {1, 1}}},
  {"4 : 3", {{3, 1}, {4, 1}, {1, 1}, {4, 1}, {3, 1}, {1, 1}, {4, 1}, {3, 1}}},
  {"5 : 4", {{4, 1}, {5, 1}, {1, 1}, {5, 1}, {2, 1}, {1, 1}, {4, 1}, {5, 1}}},
  {"4 : 3 : 2", {{2, 1}, {3, 1}, {4, 1}, {2, 1}, {3, 1}, {4, 1}, {1, 1}, {2, 1}}},
  {"5 : 3 : 2", {{2, 1}, {5, 1}, {3, 1}, {2, 1}, {5, 1}, {3, 1}, {1, 1}, {2, 1}}},
  {"7 : 5 : 4", {{4, 1}, {7, 1}, {5, 1}, {1, 1}, {4, 1}, {7, 1}, {5, 1}, {1, 1}}},
  {"1 : 2 : 3 : 4 : 5", {{1, 1}, {2, 1}, {3, 1}, {4, 1}, {5, 1}, {1, 1}, {2, 1}, {3, 1}}},
};
uint32_t next(uint32_t &s) { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
} // namespace
const char *pulseNetName(int n) { static const char *const w[] = {"EVERYONE", "NEIGHBOURS", "TWO CAMPS", "A LEADER", "UNEVEN RING", "A CHAIN"}; return w[std::clamp(n, 0, PulseNets - 1)]; }
const char *pulseStandName(int k) { static const char *const w[] = {"ONE PLACE", "TWO CAMPS", "THREE CAMPS", "FOUR CAMPS"}; return w[std::clamp(k, 1, PulseStands) - 1]; }
const char *pulseAgreementName(int a) { return agreements[std::clamp(a, 0, PulseAgreements - 1)].name; }
PulseRatio pulseRatio(int a, int b) { return agreements[std::clamp(a, 0, PulseAgreements - 1)].r[b & 7]; }
float pulseHears(int net, int n, int i, int j) {
  if (i == j || i >= n || j >= n) return 0;
  const int ahead = (j - i + n) % n, behind = (i - j + n) % n;
  switch (net) {
    case PnRing: return ahead == 1 || behind == 1 ? 1.f : 0.f;
    case PnCamps: return (i ^ j) & 1 ? (i & 1 ? .1f : 0.f) : 1.f;         // (the second leans on the first, and is too quick to stay)
    case PnLeader: return i == 0 ? 0.f : j == 0 ? 1.f : .12f;           // (who listens to nobody)
    case PnUneven: return ahead == 1 ? 1.f : behind == 1 ? .15f : ahead == 2 && i % 3 == 0 ? .5f : 0.f;
    case PnChain: return j == i - 1 ? 1.f : j == i + 1 ? .25f : 0.f;    // (word goes down the line)
    default: return 1;
  }
}
float PulseField::rateFor(const PulseFieldSet &s) {
  float strikes = 0; for (int b = 0; b < s.bodies; ++b) { const auto r = pulseRatio(s.agreement, b); strikes += float(r.up) / float(r.down); }
  float rate = s.rate; while (rate * strikes > PulseStrikesMost) rate *= .5f; return rate;
}
void PulseField::reset(uint32_t seed) { chance = seed ? seed : 1; for (int k = 0; k < 4; ++k) next(chance); had = -1; turns.fill(0); breathAt = 0; held = false; order = 0; agrees.fill(0); speed.fill(0); scatter(chance); }
void PulseField::scatter(uint32_t seed) {
  chance ^= seed; if (!chance) chance = 1; const float first = float(next(chance) >> 8) / 16777216.f;
  for (int b = 0; b < FirefliesMost; ++b) { const float to = first + float(b) * .381966f + .16f * float(next(chance) >> 8) / 16777216.f; at[size_t(b)] = to - std::floor(to); learnt[size_t(b)] = 0; sub[size_t(b)] = int(std::floor(at[size_t(b)] * ratio[size_t(b)].up)); }
  held = false; if (breathAt - std::floor(breathAt) < .5) breathAt = std::floor(breathAt);   // (and nothing pulls them straight back)
}
void PulseField::align() { at.fill(0); learnt.fill(0); sub.fill(-1); breathAt = .45; }
namespace { bool stands(const PulseFieldSet &s, int b) { return s.drift[size_t(b)] <= PulseHalt; } float ownSpeed(const PulseFieldSet &s, float rate, int b) { return stands(s, b) ? 0.f : rate * std::exp2(s.drift[size_t(b)]) * (s.net == PnCamps && (b & 1) ? 1.17f : 1.f); } }
int PulseField::step(const PulseFieldSet &s, float dt, double beat, PulseStrike *out, int room) {
  const int n = std::clamp(s.bodies, 1, FirefliesMost); const float rate = rateFor(s);
  if (had < 0) { for (int b = 0; b < FirefliesMost; ++b) { ratio[size_t(b)] = pulseRatio(s.agreement, b); sub[size_t(b)] = int(std::floor(at[size_t(b)] * ratio[size_t(b)].up)); } had = s.agreement; }
  // the breath: in, held, out, away. It takes hold above .6 of it and lets go under .25
  float want = s.pull;
  if (s.breath > 0) { if (!s.still) breathAt += double(dt * rate / std::max(2.f, s.breathRounds)); const float in = .5f - .5f * std::cos(Tau * float(breathAt - std::floor(breathAt))); if (held ? in < .25f : in > .6f) held = !held; want = held ? s.pull : s.pull * (1 - s.breath); } else held = true;
  pulled += (want - pulled) * std::min(1.f, dt * 3); const float p = pulled, toward = std::max(0.f, p), away = std::max(0.f, -p);
  // how each one hears the rest
  const int camps = away > .05f ? 1 : std::clamp(s.stands, 1, std::min(PulseStands, std::max(1, n - 1))); const float C = float(camps);   // (in camps they hear each other's place within one: the angle, that many times)
  std::array<float, FirefliesMost> pullOf{}; float cx = 0, cy = 0; std::array<float, FirefliesMost> c{}, sn{};
  for (int b = 0; b < n; ++b) { const float a = Tau * float(at[size_t(b)]) * C; c[size_t(b)] = std::cos(a); sn[size_t(b)] = std::sin(a); cx += c[size_t(b)]; cy += sn[size_t(b)]; }
  const float o = std::sqrt(cx * cx + cy * cy) / float(n); order += (o - order) * std::min(1.f, dt * 8);
  const float beatC = s.clock ? std::cos(Tau * C * float(beat - std::floor(beat))) : 0, beatS = s.clock ? std::sin(Tau * C * float(beat - std::floor(beat))) : 0;
  // and the camps keep even: a body is moved out of the places with too many (each lower moment of the group undone)
  std::array<float, FirefliesMost> even{}; for (int j = 1; j < camps && toward > 0; ++j) { float x = 0, y = 0; std::array<float, FirefliesMost> p1{}, p2{}; for (int b = 0; b < n; ++b) { const float a = Tau * float(at[size_t(b)]) * float(j); x += p1[size_t(b)] = std::cos(a); y += p2[size_t(b)] = std::sin(a); } const float crowd = std::max(0.f, std::sqrt(x * x + y * y) / float(n) - .45f); for (int b = 0; b < n; ++b) even[size_t(b)] += (1.4f * crowd * (float(b % camps) - .5f * float(camps - 1)) - 1.2f * (y * p1[size_t(b)] - x * p2[size_t(b)]) / float(n)) / float(j); }   // (crowd: exactly on top of one another nothing would part them)
  for (int b = 0; b < n; ++b) {
    const size_t i = size_t(b); float x = 0, y = 0, all = 0, clear = 0, lx = 0, ly = 0, lw = 0;   // (l: those it learns its speed from)
    for (int j = 0; j < n; ++j) if (const float h = stands(s, j) ? 0.f : pulseHears(s.net, n, b, j); h > 0) { const size_t k = size_t(j); x += h * c[k]; y += h * sn[k]; all += h; if (s.net != PnCamps || !((b ^ j) & 1)) { lx += h * c[k]; ly += h * sn[k]; lw += h; } }
    // (pushed: every body keeps clear of every other, whoever hears whom, hardest from the nearest: even spacing is where it rests)
    if (away > 0) for (int j = 0; j < n; ++j) if (j != b) { const float d = wrapHalf(at[size_t(j)] - at[i]); clear -= (d >= 0 ? .5f - d : -.5f - d); }
    const float near = all > 0 ? (x * c[i] + y * sn[i]) / all : c[i] * cx / float(n) + sn[i] * cy / float(n); const float close = n == 1 ? 0.f : std::clamp((near - .55f) / .4f, 0.f, 1.f);   // (one alone agrees with nobody)
    agrees[i] += (close - agrees[i]) * std::min(1.f, dt * 14);
    if (s.clock) { const float w = (s.net == PnCamps ? (b & 1 ? .08f : 1.2f) : b == 0 || s.net != PnLeader ? 1.2f : .3f) * std::max(1.f, all * .5f); x += w * beatC; y += w * beatS; all += w; if (s.net != PnCamps || !(b & 1)) { lx += w * beatC; ly += w * beatS; lw += w; } }
    const float off = all > 0 ? (y * c[i] - x * sn[i]) / all : 0, offL = lw > 0 ? (ly * c[i] - lx * sn[i]) / lw : 0;   // how far ahead of it they are (a sine)
    pullOf[i] = toward * (.6f + toward * (.8f + 1.4f * toward)) * (off / C + even[i]) + away * away * 2.2f * clear / float(std::max(1, n - 1)) * 2;
    // the speed it learns, and forgets
    const float firm = std::clamp((toward - .42f) * 3, 0.f, 1.f), learn = firm * 1.4f * offL / C;   // (a light pull is felt, not learnt: they linger near one another and slip)
    learnt[i] += dt * rate * (learn * rate - (1 - std::max(firm, away * away)) * .35f * learnt[i]);
  }
  if (away > .05f) { float mean = 0; for (int b = 0; b < n; ++b) mean += ownSpeed(s, rate, b); mean = s.clock ? rate : mean / float(n); for (int b = 0; b < n; ++b) learnt[size_t(b)] += dt * rate * away * 1.6f * (mean - ownSpeed(s, rate, b) - learnt[size_t(b)]); }
  int count = 0;
  for (int b = 0; b < n; ++b) {
    const size_t i = size_t(b); const float own = ownSpeed(s, rate, b); learnt[i] = std::clamp(learnt[i], -.85f * own - .001f, 2.f * rate); const float v = stands(s, b) ? 0.f : std::clamp(own + learnt[i] + pullOf[i] * rate, own * .12f, std::max(own * 1.02f, std::min(rate * 3, 9.f / float(ratio[i].up)))); speed[i] = v;   // (never backwards)
    double t = at[i], to = t + double(v * dt);
    for (int guard = 0; guard < 8; ++guard) {   // every strike in this step
      const int up = ratio[i].up; const int nextSub = sub[i] + 1; const double edge = double(nextSub) / up; if (edge > to) break;
      const float when = v > 0 ? float(std::clamp((edge - t) / double(v * dt), 0., 1.)) : 0;
      if (nextSub >= up) { to -= 1; t -= 1; sub[i] = 0; ++turns[i]; if (had != s.agreement || ratio[i].up != pulseRatio(s.agreement, b).up) ratio[i] = pulseRatio(s.agreement, b); }   // (a new agreement begins at the top of a round)
      else sub[i] = nextSub;
      if (count < room) out[count++] = PulseStrike{uint8_t(b), when, agrees[i], order, turns[i]};
    }
    at[i] = std::max(0., to);
  }
  std::sort(out, out + count, [](const PulseStrike &a, const PulseStrike &b) { return a.at < b.at; }); return count;
}
uint32_t pulseLoopId() { static std::atomic<uint32_t> last{0}; return last.fetch_add(1, std::memory_order_relaxed) + 1; }
void pulseLoopWithout(PulseLoop &l, int body) {
  int n = 0; for (int k = 0; k < l.many; ++k) { auto e = l.event[size_t(k)]; if (e.body == body) continue; if (e.body > body) --e.body; std::rotate(e.phase.begin() + body, e.phase.begin() + body + 1, e.phase.end()); l.event[size_t(n++)] = e; }
  l.many = n; l.mask = uint8_t((l.mask & ((1 << body) - 1)) | ((l.mask >> (body + 1)) << body)); l.id = pulseLoopId();
}
bool pulseLoopFind(const PulseEvent *e, int n, int bodies, bool whole, PulseLoop &out) {
  if (n < 3) return false; const auto &z = e[n - 1]; int best = -1; float least = 1e9f; double length = 0;
  for (int k = n - 2; k >= 0 && n - 1 - k <= PulseLoopMost; --k) {
    const auto &a = e[k]; double l = z.at - a.at; if (l > 16.5) break; if (a.body != z.body || l < 1.9) continue; float far = 0; for (int b = 0; b < bodies; ++b) { const float d = wrapHalf(a.phase[size_t(b)] - z.phase[size_t(b)]); far += d * d; } far = 4 * std::sqrt(far / float(std::max(1, bodies)));
    float cost = far + (l < 4 ? .05f * float(4 - l) : l > 8 ? .02f * float(l - 8) : 0.f) + (a.chord != z.chord || a.with != z.with ? .3f : 0.f); if (whole) { const double w = std::max(1., std::round(l)); cost += 5 * float(std::fabs(l - w)); l = w; } if (cost < least) { least = cost; best = k; length = l; }
  }
  if (best < 0) return false; out.length = length; out.many = 0; out.mask = uint8_t((1 << bodies) - 1); for (int k = best; k < n - 1; ++k) { auto q = e[k]; q.at -= e[best].at; if (q.at < length) out.event[size_t(out.many++)] = q; } return true;
}
} // namespace amalthea
