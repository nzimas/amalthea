// ATTIC's PERFORMANCE: the channel gates (audio thread) and the machine kept and given back (attic_perf.hpp).
#include "attic_perf.hpp"
#include <cmath>
namespace amalthea {

const char *atticGateModeName(int mode) {
  static const char *n[] = {"SCATTER", "VORTEX", "PAIRS", "SOLO", "SWARM", "BUILD", "FLICKER", "DROPS", "OPEN"};
  return n[std::clamp(mode, 0, int(AtticGateModes))];
}

// ---------------------------------------------------------------------------------------------- the gates
void AtticGates::control(int m, float p, uint32_t s, uint16_t h, int n) {
  n = std::clamp(n, 1, AtticPerfLanes);
  m = m >= 0 && m < AtticGateModes ? m : -1;
  if (m != mode || s != serial || n != lanes) started = false;
  mode = m; serial = s; lanes = n; held = h;
  pace = std::clamp(p, 0.f, 1.f);
}

float AtticGates::mean() const { return 3.f * std::pow(0.025f, pace); }   // 3 s (PACE 0) .. 75 ms (PACE 1)

double AtticGates::interval(float sigma) {
  const float g = (uni() + uni() + uni() - 1.5f) * 2.f;   // (about a normal one)
  double x = double(mean()) / double(wander) * std::exp(double(sigma * g));
  if (rush > 0) { --rush; x *= 0.25; }
  else if (uni() < .1f) rush = 2 + pick(5);
  if (uni() < .12f) x *= double(uni(3, 7));   // a stall
  return std::clamp(x, 0.02, 30.0);
}

void AtticGates::regroup() {   // PAIRS: two groups of the channels (each with one at least)
  const uint16_t all = uint16_t((1u << lanes) - 1);
  for (int tries = 0; tries < 8; ++tries) {
    const int kinds = lanes >= 4 ? 3 : 1, k = (part + 1 + pick(kinds)) % kinds;
    uint16_t a = 0;
    for (int c = 0; c < lanes; ++c) {
      const bool inA = k == 0 ? c % 2 == 0 : k == 1 ? c < lanes / 2 : (c % 4 == 0 || c % 4 == 3);
      if (inA) a |= uint16_t(1u << c);
    }
    part = k;
    if (a && (a & all) != all) { groupA = a; return; }
  }
  groupA = 1;
}

void AtticGates::draw() {
  rng = serial * 0x9e3779b1u ^ uint32_t(mode + 1) * 0x85ebca6bu ^ uint32_t(lanes) * 0xc2b2ae35u;
  if (!rng) rng = 1;
  for (int k = 0; k < 4; ++k) uni();
  const uint16_t all = uint16_t((1u << lanes) - 1);
  // the softness: how fast a gate opens and closes, drawn with each X in the MODE's own range
  static const float lo[] = {.05f, .3f, .1f, .1f, .2f, .2f, 0.f, 0.f}, hi[] = {.6f, .8f, .6f, .6f, .8f, .7f, .15f, .2f};
  const float shape = uni(lo[mode], hi[mode]);
  openSec = .003f + shape * .02f; closeSec = .008f + shape * .15f;
  rush = 0; wander = wanderTo = 1; wanderUntil = 0;
  switch (mode) {
    case AgmScatter: mask = 0; for (int c = 0; c < lanes; ++c) if (uni() < .5f) mask |= uint16_t(1u << c); break;
    case AgmVortex:
      pos = pick(lanes); dir = uni() < .5f ? 1 : -1; width = lanes >= 5 && uni() < .35f ? 2 : 1;
      mask = 0; for (int w = 0; w < width; ++w) mask |= uint16_t(1u << ((pos + w) % lanes));
      break;
    case AgmPairs: part = pick(3); regroup(); side = 0; mask = groupA; break;
    case AgmSolo: pos = pick(lanes); mask = uint16_t(1u << pos); break;
    case AgmSwarm:
      mask = 0;
      for (int c = 0; c < lanes; ++c) {
        if (uni() < .6f) mask |= uint16_t(1u << c);
        laneScale[size_t(c)] = uni(.5f, 2.f);
        laneUntil[size_t(c)] = double(mean() * laneScale[size_t(c)] * uni(.2f, 1.f));
      }
      break;
    case AgmBuild: up = true; mask = uint16_t(1u << pick(lanes)); break;
    case AgmFlicker: rest = true; burst = 0; mask = all; break;
    case AgmDrops: rest = true; mask = all; break;
    default: mask = all; break;
  }
  if (!(mask & all)) mask |= uint16_t(1u << pick(lanes));
  until = mode == AgmFlicker || mode == AgmDrops ? interval(.5f) * double(uni(1, 3)) : interval(.4f);
}

void AtticGates::move() {
  const uint16_t all = uint16_t((1u << lanes) - 1);
  auto count = [&] { return __builtin_popcount(unsigned(mask & all)); };
  auto randomIn = [&](uint16_t set) { int n = __builtin_popcount(unsigned(set)), k = pick(std::max(1, n)); for (int c = 0; c < lanes; ++c) if (set >> c & 1) { if (!k--) return c; } return 0; };
  double next = -1;
  switch (mode) {
    case AgmScatter: {
      const float r = uni();
      const int flips = r < .65f ? 1 : r < .9f ? 2 : 3;
      for (int f = 0; f < flips; ++f) {
        const float full = float(count()) / float(lanes);
        uint16_t from = all;
        if (full > .75f) from = mask & all;            // (mostly open: one closes)
        else if (full < .3f) from = uint16_t(~mask & all);   // (mostly shut: one opens)
        if (!from) from = all;
        mask ^= uint16_t(1u << randomIn(from));
      }
      next = interval(.7f);
      break;
    }
    case AgmVortex:
      if (uni() < .06f) dir = -dir;
      pos = ((pos + dir * (uni() < .04f ? 2 : 1)) % lanes + lanes) % lanes;
      mask = 0; for (int w = 0; w < width; ++w) mask |= uint16_t(1u << ((pos + w) % lanes));
      next = interval(.25f);
      break;
    case AgmPairs:
      if (uni() < .08f) regroup();
      if (uni() < .1f) mask = all;
      else { side ^= 1; mask = side ? uint16_t(~groupA & all) : groupA; }
      next = interval(.5f);
      break;
    case AgmSolo:
      if (lanes > 1) { int p = pick(lanes - 1); if (p >= pos) ++p; pos = p; }
      mask = uint16_t(1u << pos);
      next = interval(.6f);
      break;
    case AgmBuild:
      if (up) {
        const uint16_t shut = uint16_t(~mask & all);
        if (!shut) { up = false; slowFall = uni() < .35f; next = interval(.5f) * double(uni(2, 4)); break; }   // (all open: a while)
        mask |= uint16_t(1u << randomIn(shut));
      } else if (slowFall && count() > 1) mask &= uint16_t(~(1u << randomIn(mask & all)));
      else { mask = uint16_t(1u << pick(lanes)); up = true; }
      if (!up && slowFall && count() <= 1) up = true;
      next = interval(.5f);
      break;
    case AgmFlicker:
      if (rest) {
        mask = all;
        if (uni() < .4f) { rest = false; burst = 4 + pick(11); next = double(mean() * .12f * uni(.5f, 1.5f)); }
        else next = interval(.5f) * double(uni(1.5f, 4));
      } else {
        mask = 0; for (int c = 0; c < lanes; ++c) if (uni() < .5f) mask |= uint16_t(1u << c);
        if (--burst <= 0) { rest = true; mask = all; next = interval(.5f) * double(uni(1.5f, 4)); }
        else next = double(mean() * .12f * uni(.5f, 1.5f));
      }
      break;
    case AgmDrops:
      if (rest) { mask = 0; rest = false; next = double(mean() * uni(.1f, .5f)); }   // (everything stops)
      else { mask = all; rest = true; next = uni() < .1f ? double(mean() * uni(.2f, .5f)) : interval(.5f) * double(uni(1, 4)); }
      break;
    default: mask = all; next = 1; break;
  }
  if (mode != AgmDrops && !(mask & all)) mask |= uint16_t(1u << pick(lanes));
  until += std::clamp(next, 0.015, 30.0);
}

void AtticGates::step(int n, double rate, float *from, float *to) {
  const double dt = double(n) / rate;
  const uint16_t all = uint16_t((1u << lanes) - 1);
  if (mode < 0) mask = all;
  else {
    if (!started) { draw(); started = true; }
    if ((wanderUntil -= dt) <= 0) { wanderTo = std::clamp(std::exp(uni(-1, 1) * .9f), .4f, 2.2f); wanderUntil = double(uni(2, 9)); }   // (the pace drifts)
    wander += (wanderTo - wander) * float(std::min(1.0, dt / 2.5));
    if (mode == AgmSwarm) {
      for (int c = 0; c < lanes; ++c) {
        if ((laneUntil[size_t(c)] -= dt) > 0) continue;
        const uint16_t bit = uint16_t(1u << c);
        if (!(mask & bit) || __builtin_popcount(unsigned(mask & all)) > 1) mask ^= bit;   // (never the last one shut)
        const float g = (uni() + uni() + uni() - 1.5f) * 2.f;
        laneUntil[size_t(c)] = std::clamp(double(mean() / wander * laneScale[size_t(c)]) * std::exp(double(.8f * g)), 0.02, 30.0);
      }
    } else {
      until -= dt;
      for (int guard = 0; until <= 0 && guard < 64; ++guard) move();
      if (until <= 0) until = 0.02;
    }
  }
  // each lane toward its gate: opening and closing at their own speeds (closing never slower than the moves allow)
  const float closeAt = std::min(closeSec, std::max(.006f, .35f * mean() / std::max(.4f, wander)));
  for (int k = 0; k < AtticPerfLanes; ++k) {
    from[k] = gain[size_t(k)];
    const float want = k >= lanes ? 1.f : (mask >> k & 1) && !(held >> k & 1) ? 1.f : 0.f;
    const float tau = (want > gain[size_t(k)] ? openSec : closeAt) / 3.f;
    float &g = gain[size_t(k)];
    g += (want - g) * float(1.0 - std::exp(-dt / double(tau)));
    if (std::fabs(want - g) < 1e-4f) g = want;
    to[k] = g;
  }
}

// ---------------------------------------------------------------------------------------------- the machine kept
int atticPerfLanes(const AtticPerf &p) { return std::clamp(__builtin_popcount(unsigned(p.channels)), 1, AtticPerfLanes); }
int atticPerfLaneChannel(const AtticPerf &p, int lane) {
  for (int c = 0, k = 0; c < 16; ++c) if (p.channels >> c & 1) { if (k++ == lane) return c + 1; }
  return lane + 1;
}

void atticPerfStart(AtticPerf &p, const AtticState &g) {
  p.base = std::make_shared<AtticState>(g);
  p.on = true; p.mode = -1; p.held = 0; ++p.serial;
  p.row = 1; p.col = 0;
}

void atticPerfRestore(AtticState &g, const AtticState &b) {
  g.patch = b.patch; g.recipe = b.recipe; g.seed = b.seed;
  g.morph = b.morph; g.randomMorph = b.randomMorph; g.pitchGlide = b.pitchGlide;
  g.level = b.level; g.pan = b.pan; g.delaySend = b.delaySend; g.reverbSend = b.reverbSend;
  g.routing = b.routing; g.routeChannels = b.routeChannels; g.reverb = b.reverb;
  g.snap = b.snap; g.snapSlot = b.snapSlot; g.activeSnap = b.activeSnap;
  g.speakers = b.speakers;
  g.morphFromSnap = g.morphToSnap = -1; g.morphProgress = -1;
  g.picking = g.confirmRemove = g.moduleOpen = false;
  g.selected = std::clamp(g.selected, 0, std::max(0, int(g.patch.chain.size()) - 1));
  g.modSelected = std::clamp(g.modSelected, 0, std::max(0, int(g.patch.mods.size()) - 1));
  g.row = std::min(g.row, 0);
}
} // namespace amalthea
