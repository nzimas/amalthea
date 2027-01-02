// ATTIC's engine core: the chain in 64-sample control blocks, parameter evaluation with modulation, the shared
// spread and dry/wet laws, and Atelier's patch format.
#include "dj_filter.hpp"
#include "attic_internal.hpp"
#include "attic_mod.hpp"
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <map>
namespace amalthea {
namespace attic {

void spreadTargets(int k, int A, int C, float s, float *t) {
  float sum = 0;
  for (int c = 0; c < C; ++c) {
    t[c] = (k % C) == (c % std::max(1, A)) ? 1.f : s * s;
    sum += t[c] * t[c];
  }
  const float norm = sum > 0 ? std::sqrt(2.f / sum) : 0.f;
  for (int c = 0; c < C; ++c) t[c] *= norm;
}

void mixDryWet(const Bus &dry, Bus &wet, float from, float to) {
  for (int i = 0; i < wet.n; ++i) {
    const float m = from + float(i + 1) * (to - from) / float(wet.n);
    const float s = m * m * (3 - 2 * m);
    const float gd = 1 - s * s, gw = 1 - (1 - s) * (1 - s);
    for (int c = 0; c < wet.channels; ++c) wet.ch[c][i] = dry.ch[c][i] * gd + wet.ch[c][i] * gw;
  }
}
} // namespace attic

using namespace attic;

struct AtticEngine::Impl final : ParamSource {
  // The Brick Pro's DJ filter locked to a module: a source's own sound (what it adds), a processor's output.
  bool djLockable = false;
  DjPartFilter dj;
  float djBefore[MaxChannels][Block];
  double fs = 48000;
  int C = 2;
  AtticPatch patch;
  std::vector<std::unique_ptr<Module>> modules;
  ModSystem mods;
  // Per processor: its parameters' normalised bases, and a view (its own modulator instances) for every wired
  // parameter at every unit: a unit evaluates even a global parameter itself (polyadic).
  struct Slots {
    const AtticKindDef *def = nullptr;
    int U = 1;
    std::vector<float> norm;
    std::vector<float> plain;   // an unwired value as Atelier reads it back (normalised, then JUCE's float conversion)
    std::vector<const AtticParamDef *> param;
    std::vector<uint8_t> wired;
    std::vector<ModSystem::View> views;   // slot * U + unit
  };
  std::vector<Slots> slots;
  int current = 0;                 // the processor being rendered
  // infra §2.2, §2.3, §2.5: the input and output gains (smoothed in their normalised range by a critically damped
  // two-pole, 20 ms), the start-up fade, and each processor's 20 ms bypass crossfade.
  struct GainSmooth { float z1 = -1, z2 = -1, g = -1; };
  GainSmooth gIn, gOut;
  float startFade = 0, startC = 0, gLevel = -1;
  int toTick = 0;   // frames until the modulators' next step
  std::vector<float> bypassMix;   // 0: the processor's output, 1: its input
  std::vector<float> presNow, presTo;   // each module's presence (MORPH): at the end of the last block, at this one's
  AtticJoin join;                 // what comes from the engine before (inherit); empty: nothing
  std::vector<int> places;        // each processor's place as the user sees it (empty: its own)
  std::vector<float> sendLast;    // each source's REVERB send at the end of the last block (-1: none yet)
  // ROUTING: each processor's lanes now (and those it is leaving, x going 0 -> 1 over 30 ms, constant power)
  struct Route { uint8_t cur[MaxChannels] = {}, prev[MaxChannels] = {}; float x = 1; bool set = false, hurry = false; };
  float blend = 0;   // (MORPH: the seconds a bypass or a route takes to cross over; 0: 20 and 30 ms)
  std::vector<Route> routes;
  void route(size_t k, Bus &bus) {
    if (routes.size() != modules.size()) routes.assign(modules.size(), Route{});
    Route &r = routes[k];
    uint8_t want[MaxChannels];
    atticRouteLanes(patch.chain[k].route, C, want);
    if (!r.set) { std::copy(want, want + C, r.cur); r.x = 1; r.set = true; }
    else if (!std::equal(want, want + C, r.cur)) {
      if (r.x < 1) r.hurry = true;   // (a change while one is still fading: that one ends in 30 ms, then this one starts)
      else { std::copy(r.cur, r.cur + C, r.prev); std::copy(want, want + C, r.cur); r.x = 0; r.hurry = false; }
    }
    bool ident = r.x >= 1;
    for (int c = 0; ident && c < C; ++c) ident = r.cur[c] == c;
    if (ident) return;
    const int n = bus.n;
    float tmp[MaxChannels][Block];
    for (int c = 0; c < C; ++c) std::copy(bus.ch[c], bus.ch[c] + n, tmp[c]);
    if (r.x >= 1) { for (int c = 0; c < C; ++c) std::copy(tmp[c], tmp[c] + n, bus.ch[r.cur[c]]); return; }
    for (int c = 0; c < C; ++c) std::fill(bus.ch[c], bus.ch[c] + n, 0.f);
    const float step = 1.f / ((r.hurry ? 0.03f : std::max(0.03f, blend)) * float(fs));
    float x = r.x;
    for (int i = 0; i < n; ++i) {
      x = std::min(1.f, x + step);
      const float a = std::sin(x * 1.5707963f), b = std::cos(x * 1.5707963f);
      for (int c = 0; c < C; ++c) { bus.ch[r.cur[c]][i] += tmp[c][i] * a; bus.ch[r.prev[c]][i] += tmp[c][i] * b; }
    }
    r.x = x;
  }
  std::map<std::string, std::shared_ptr<const AtticSample>> samples;
  const AtticSample *sample() override {
    const auto &src = patch.chain[size_t(current)].source;
    if (src.empty()) return nullptr;
    auto it = samples.find(src);
    return it == samples.end() ? nullptr : it->second.get();
  }

  std::unique_ptr<Module> make(int kind) {
    switch (kind) {
      case AkGen: return makeGen();
      case AkComb: return makeComb();
      case AkGain: return makeGain();
      case AkTime: return makeTime();
      case AkHole: return makeHole();
      case AkPlay: return makePlay();
      case AkBand: return makeBand();
      case AkPitch: return makePitch();
      case AkClone: return makeClone();
      case AkPhase: return makePhase();
      case AkSpace: return makeSpace();
      case AkDist: return makeDist();
      case AkCrush: return makeCrush();
      case AkFilter: return makeFilter();
      case AkShift: return makeShift();
      case AkFreeze: return makeFreeze();
      case AkRings: return makeRings();
      case AkWarps: return makeWarps();
      case AkXr: return makeXr();
      case AkMelt: return makeMelt();
      case AkMince: return makeMince();
      case AkVibra: return makeVibra();
      case Ak914: return make914();
      case AkGong: return makeGong();
      case AkPlaits: return makePlaits();
      case AkSyncla: return makeSyncla();
      case AkGendyn: return makeGendyn();
      default: return nullptr;
    }
  }
  void build() {
    modules.clear();
    slots.clear();
    mods.rebuild(patch, fs);
    places.clear();
    presNow.assign(patch.chain.size(), 1.f);
    presTo = presNow;
    routes.assign(patch.chain.size(), Route{});
    sendLast.assign(patch.chain.size(), -1.f);
    bypassMix.assign(patch.chain.size(), 0.f);
    for (size_t k = 0; k < patch.chain.size(); ++k) {
      const auto &p = patch.chain[k];
      bypassMix[k] = p.bypass ? 1.f : 0.f;
      std::unique_ptr<Module> m;
      if (k >= join.chain.size() || join.chain[k] < 0) {   // (else the engine before has it: inherit)
        m = make(p.kind);
        if (m) { m->prepare(fs, C); m->configure(p); }
        if (!join.chain.empty()) presNow[k] = presTo[k] = 0;   // (it comes into a chain that is sounding: setPresence)
      }
      modules.push_back(std::move(m));
      Slots s;
      s.def = &atticKind(p.kind);
      s.U = std::max(1, s.def->units);
      s.norm.assign(size_t(s.def->slots), 0.f);
      s.plain.assign(size_t(s.def->slots), 0.f);
      s.param.assign(size_t(s.def->slots), nullptr);
      s.wired.assign(size_t(s.def->slots), 0);
      for (int i = 0; i < s.def->count; ++i)
        for (int u = 0; u < ((s.def->params[i].flags & ApfUnit) ? s.def->units : 1); ++u) {
          const int sl = atticSlot(*s.def, i, u);
          s.norm[size_t(sl)] = atticToNorm(s.def->params[i], p.v[size_t(sl)]);
          s.plain[size_t(sl)] = atticFromNorm(s.def->params[i], s.norm[size_t(sl)]);
          s.param[size_t(sl)] = &s.def->params[i];
        }
      for (const auto &w : patch.wires)
        if (!w.toMod && w.target == int(k) && w.slot >= 0 && w.slot < s.def->slots) s.wired[size_t(w.slot)] = 1;
      s.views.resize(size_t(s.def->slots * s.U));
      for (int sl = 0; sl < s.def->slots; ++sl)
        if (s.wired[size_t(sl)])
          for (int u = 0; u < s.U; ++u) s.views[size_t(sl * s.U + u)] = mods.makeView(int(k), sl);
      slots.push_back(std::move(s));
    }
  }
  // spec/modulation.md §1.4: the wires summed in the normalised range onto the base, clamped, mapped back; once a
  // block per view.
  float value(int slot, int unit) override {
    auto &s = slots[size_t(current)];
    if (slot < 0 || slot >= int(s.norm.size()) || !s.param[size_t(slot)]) return 0;
    if (!s.wired[size_t(slot)]) return s.plain[size_t(slot)];
    const auto &p = *s.param[size_t(slot)];
    return s.views[size_t(slot * s.U + std::clamp(unit, 0, s.U - 1))].eval(mods, p, s.norm[size_t(slot)], p.flags & ApfBool);
  }
  // §1.5: a positive modulation sum flips a button. (GEN's active switches are the exception: modulating them did
  // nothing in Atelier, so they read as set.)
  // infra §3.3: an active switch is on for any value above 0 and is not modulated; other switches at 0.5.
  bool on(int slot, int unit) override {
    auto &s = slots[size_t(current)];
    if (slot < 0 || slot >= int(s.norm.size()) || !s.param[size_t(slot)]) return false;
    if (std::strncmp(s.param[size_t(slot)]->id, "active_", 7) == 0) return patch.chain[size_t(current)].v[size_t(slot)] > 0;
    return value(slot, unit) >= 0.5f;
  }
};

void atticRouteLanes(const std::array<uint8_t, 8> &route, int C, uint8_t *lanes) {
  C = std::clamp(C, 1, 8);
  for (int c = 0; c < C; ++c) {
    int rank = 0;
    for (int j = 0; j < C; ++j) rank += route[size_t(j)] < route[size_t(c)] || (route[size_t(j)] == route[size_t(c)] && j < c);
    lanes[c] = uint8_t(rank);   // (ties broken by place: any array gives a permutation)
  }
}

bool atticSameProcessor(const AtticProcessor &a, const AtticProcessor &b) {
  if (a.kind != b.kind || a.source != b.source) return false;
  if (a.kind == AkClone) {   // (a repeater switched on needs its memory)
    const auto &d = atticKind(AkClone);
    const int act = atticParamIndex(d, "active_");
    for (int u = 0; u < d.units; ++u) {
      const size_t sl = size_t(atticSlot(d, act, u));
      if ((a.v[sl] > 0) != (b.v[sl] > 0)) return false;
    }
  }
  if (a.kind == AkGong) {   // (its units on, and the responses it reads: PITCH, DYNAMIC, PILLOW, the microphones, TAIL)
    const auto &d = atticKind(AkGong);
    const int act = atticParamIndex(d, "active_");
    for (int u = 0; u < d.units; ++u) {
      const size_t sl = size_t(atticSlot(d, act, u));
      if ((a.v[sl] > 0) != (b.v[sl] > 0)) return false;
    }
    for (const char *id : {"pitch", "dynamic", "pillow", "mono_on", "stereo_on", "resonate_on"}) {
      const size_t sl = size_t(atticSlot(d, atticParamIndex(d, id)));
      if (std::lround(a.v[sl]) != std::lround(b.v[sl])) return false;
    }
    const size_t tl = size_t(atticSlot(d, atticParamIndex(d, "tail")));
    if (std::fabs(a.v[tl] - b.v[tl]) > 0.01f) return false;
  }
  return true;
}
bool atticSameShape(const AtticPatch &a, const AtticPatch &b) {
  if (a.chain.size() != b.chain.size() || a.mods.size() != b.mods.size() || a.wires.size() != b.wires.size()) return false;
  for (size_t k = 0; k < a.chain.size(); ++k) if (!atticSameProcessor(a.chain[k], b.chain[k])) return false;
  for (size_t k = 0; k < a.mods.size(); ++k) if (a.mods[k].kind != b.mods[k].kind) return false;
  for (size_t k = 0; k < a.wires.size(); ++k) {
    const auto &x = a.wires[k], &y = b.wires[k];
    if (x.source != y.source || x.target != y.target || x.toMod != y.toMod || x.slot != y.slot) return false;
  }
  return true;
}

AtticEngine::AtticEngine() : impl(std::make_unique<Impl>()) {}
void AtticEngine::setKey(int root, uint16_t mask) { impl->keyRoot = ((root % 12) + 12) % 12; impl->keyMask = mask & 0xfff; }
void AtticEngine::setTempo(float bpm) { impl->bpm = bpm > 0 ? bpm : 0; }
AtticEngine::~AtticEngine() = default;
void AtticEngine::prepare(double rate, int channels) {
  impl->fs = rate;
  impl->C = std::clamp(channels, 1, MaxChannels);
  impl->startFade = 0;
  impl->startC = 1 - std::exp2(-1.f / (rate > 64000 ? 8192.f : 4096.f));
  impl->build();
}
void AtticEngine::setPatch(const AtticPatch &p) { setPatch(p, AtticJoin{}); }
void AtticEngine::setPatch(const AtticPatch &p, AtticJoin join) {
  impl->patch = p;
  impl->join = std::move(join);
  impl->build();
}
void AtticEngine::inherit(AtticEngine &before) {
  auto &I = *impl; auto &O = *before.impl;
  const auto &J = I.join;
  if (J.chain.size() != I.modules.size() || J.mods.size() != I.patch.mods.size() || J.wires.size() != I.patch.wires.size()) return;
  for (size_t k = 0; k < I.modules.size(); ++k) {
    const int from = J.chain[k];
    if (from < 0) continue;
    const size_t j = size_t(from);
    std::swap(I.modules[k], O.modules[j]);
    I.bypassMix[k] = O.bypassMix[j]; I.routes[k] = O.routes[j]; I.sendLast[k] = O.sendLast[j];
    I.presNow[k] = O.presNow[j]; I.presTo[k] = O.presTo[j];
    auto &a = I.slots[k].views; auto &b = O.slots[j].views;
    for (size_t v = 0; v < a.size() && v < b.size(); ++v) a[v].take(b[v], J.wires);
  }
  I.mods.inherit(O.mods, J.mods, J.wires);
  I.gIn = O.gIn; I.gOut = O.gOut; I.gLevel = O.gLevel;
  I.startFade = O.startFade;I.toTick = O.toTick;
  I.dj = O.dj;
}
void AtticEngine::setPresence(int k, float p) { if (k >= 0 && size_t(k) < impl->presTo.size()) impl->presTo[size_t(k)] = std::clamp(p, 0.f, 1.f); }
float AtticEngine::presence(int k) const { return k >= 0 && size_t(k) < impl->presTo.size() ? impl->presTo[size_t(k)] : 0.f; }
void AtticEngine::setPlaces(std::vector<int> places) { impl->places = std::move(places); }
void AtticEngine::setBlendTime(float seconds) { impl->blend = std::max(0.f, seconds); }
void AtticEngine::setValues(const AtticPatch &p) {
  auto &I = *impl;
  if (!atticSameShape(I.patch, p)) { setPatch(p); return; }
  for (size_t k = 0; k < p.chain.size(); ++k) {
    auto &d = I.patch.chain[k];
    d.bypass = p.chain[k].bypass;
    d.route = p.chain[k].route;
    auto &s = I.slots[k];
    for (int sl = 0; sl < s.def->slots; ++sl)   // (only what moved: a long MORPH comes here every block)
      if (s.param[size_t(sl)] && d.v[size_t(sl)] != p.chain[k].v[size_t(sl)]) {
        d.v[size_t(sl)] = p.chain[k].v[size_t(sl)];
        s.norm[size_t(sl)] = atticToNorm(*s.param[size_t(sl)], d.v[size_t(sl)]);
        s.plain[size_t(sl)] = atticFromNorm(*s.param[size_t(sl)], s.norm[size_t(sl)]);
      }
  }
  for (size_t k = 0; k < p.mods.size(); ++k) I.patch.mods[k].v = p.mods[k].v;
  for (size_t k = 0; k < p.wires.size(); ++k) I.patch.wires[k].scale = p.wires[k].scale;
  I.patch.inputGain = p.inputGain;
  I.patch.outputGain = p.outputGain;
  I.patch.level = p.level;
}
float AtticEngine::liveValue(int processor, int slot, int unit) const {
  const auto &I = *impl;
  if (processor < 0 || size_t(processor) >= I.slots.size()) return 0;
  const auto &s = I.slots[size_t(processor)];
  if (slot < 0 || slot >= s.def->slots) return 0;
  if (!s.wired[size_t(slot)]) return I.patch.chain[size_t(processor)].v[size_t(slot)];
  return s.views[size_t(slot * s.U + std::clamp(unit, 0, s.U - 1))].cached;
}
void AtticEngine::setSample(const std::string &source, std::shared_ptr<const AtticSample> s) {
  if (s) impl->samples[source] = std::move(s); else impl->samples.erase(source);
}
float AtticEngine::liveModulator(int m) const {
  const auto &o = impl->mods.lastOut;
  return m >= 0 && size_t(m) < o.size() ? o[size_t(m)] : 0.f;
}
void AtticEngine::setDjLockable(bool on) { impl->djLockable = on; }
void AtticEngine::process(float *const *io, int frames, float *const *send) {
  auto &I = *impl;
  static const AtticParamDef ioGain{"gain", -120, 6, 0, 4, 0};
  const float tau = float(I.fs) * 0.02f, c1 = 1 - std::exp(-1 / tau);
  const float bypassStep = 1 / (std::max(0.02f, I.blend) * float(I.fs));
  for (int at = 0; at < frames; at += Block) {
    Bus bus;
    bus.channels = I.C;
    bus.n = std::min(Block, frames - at);
    const int n = bus.n;
    for (int c = 0; c < I.C; ++c) bus.ch[c] = io[c] + at;
    const int djModule = I.djLockable ? I.dj.follow(DjTarget::Attic) : -1;
    float *sb[MaxChannels] = {};   // the REVERB sends (this block's part of `send`)
    if (send) for (int c = 0; c < I.C; ++c) { sb[c] = send[c] + at; std::fill(sb[c], sb[c] + n, 0.f); }
    if (I.toTick <= 0) { I.mods.beginBlock();I.toTick += Block; }   // (every 64 frames, however a host cuts its blocks)
    I.toTick -= n;
    bool scaleSends = false;   // (the input gain is before every source: the sends take the gains after the chain)
    auto gain = [&](Impl::GainSmooth &s, float db) {
      const float t = atticToNorm(ioGain, db);
      if (s.g < 0) { s.z1 = s.z2 = t; s.g = dbToGain(atticFromNorm(ioGain, t)); }
      for (int i = 0; i < n; ++i) { s.z1 += c1 * (t - s.z1); s.z2 += c1 * (s.z1 - s.z2); }
      float to = atticFromNorm(ioGain, s.z2) <= -120 ? 0.f : dbToGain(atticFromNorm(ioGain, s.z2));
      const float inc = (to - s.g) / float(n);
      for (int c = 0; c < I.C; ++c) { float g = s.g; for (int i = 0; i < n; ++i) { g += inc; bus.ch[c][i] *= g; } }
      if (scaleSends) for (int c = 0; c < I.C; ++c) { float g = s.g; for (int i = 0; i < n; ++i) { g += inc; sb[c][i] *= g; } }
      s.g = to;
    };
    gain(I.gIn, I.patch.inputGain);
    float dry[MaxChannels][Block];
    for (size_t k = 0; k < I.modules.size(); ++k) {
      if (!I.modules[k]) continue;
      const float p0 = I.presNow[k], p1 = I.presTo[k], pInc = (p1 - p0) / float(n);
      I.presNow[k] = p1;
      if (p0 <= 0 && p1 <= 0) continue;   // (MORPH: gone, or not there yet: it costs nothing)
      const bool partly = p0 < 1 || p1 < 1;
      float &b = I.bypassMix[k];
      const bool by = I.patch.chain[k].bypass;
      if (by && b >= 1) continue;   // bypassed: its input goes on
      I.current = int(k);
      const bool fading = b > 0 || by;
      if (fading || partly) for (int c = 0; c < I.C; ++c) std::copy(bus.ch[c], bus.ch[c] + n, dry[c]);
      const bool djHere = djModule >= 0 && (k < I.places.size() ? I.places[k] : int(k)) == djModule, djSource = djHere && atticIsSource(I.patch.chain[k].kind);
      if (djSource) for (int c = 0; c < I.C; ++c) std::copy(bus.ch[c], bus.ch[c] + n, I.djBefore[c]);
      I.modules[k]->block(I, bus);
      I.route(k, bus);
      const float b0 = b;
      if (fading) {
        const float inc = by ? bypassStep : -bypassStep;
        for (int c = 0; c < I.C; ++c) {
          float x = b0;
          for (int i = 0; i < n; ++i) { x = std::clamp(x + inc, 0.f, 1.f); bus.ch[c][i] += x * (dry[c][i] - bus.ch[c][i]); }
          b = x;
        }
      }
      if (djHere) {   // (a source: only what it added is filtered; a processor: all that leaves it)
        if (djSource) for (int c = 0; c < I.C; ++c) for (int i = 0; i < n; ++i) bus.ch[c][i] -= I.djBefore[c][i];
        I.dj.f.process(bus.ch, n, I.C, I.dj.value(), float(I.fs));
        if (djSource) for (int c = 0; c < I.C; ++c) for (int i = 0; i < n; ++i) bus.ch[c][i] += I.djBefore[c][i];
      }
      if (partly)   // MORPH: as much of it as there is now
        for (int c = 0; c < I.C; ++c) {
          float x = p0;
          for (int i = 0; i < n; ++i) { x += pInc; bus.ch[c][i] = dry[c][i] + x * (bus.ch[c][i] - dry[c][i]); }
        }
      // A source's REVERB send: what leaves it (after its routing: the send goes with each channel to its speaker),
      // ramped across the block from its last value, faded with its bypass.
      const int kind = I.patch.chain[k].kind;
      if (send && atticIsSource(kind)) {
        const auto &def = atticKind(kind);
        static const std::array<int, AtticKinds> sends = [] { std::array<int, AtticKinds> a{}; for (int s = 0; s < AtticKinds; ++s) a[size_t(s)] = atticIsSource(s) ? atticParamIndex(atticKind(s), "send") : 0; return a; }();
        const float to = std::clamp(I.value(atticSlot(def, sends[size_t(kind)]), 0), 0.f, 1.f);
        float &last = I.sendLast[k];
        const float from = last < 0 ? to : last;
        last = to;
        if (from > 0 || to > 0) {
          const float inc = (to - from) / float(n), bInc = fading ? (by ? bypassStep : -bypassStep) : 0.f;
          for (int c = 0; c < I.C; ++c) {
            float g = from, x = b0, p = p0;
            for (int i = 0; i < n; ++i) { g += inc; p += pInc; x = std::clamp(x + bInc, 0.f, 1.f); sb[c][i] += bus.ch[c][i] * g * p * (fading ? 1 - x : 1.f); }
          }
        }
      }
    }
    scaleSends = send != nullptr;
    gain(I.gOut, I.patch.outputGain);
    {   // the level trim (ramped across the block)
      const float to = dbToGain(I.patch.level), inc = (to - (I.gLevel < 0 ? to : I.gLevel)) / float(n);
      float g0 = I.gLevel < 0 ? to : I.gLevel;
      for (int c = 0; c < I.C; ++c) { float g = g0; for (int i = 0; i < n; ++i) { g += inc; bus.ch[c][i] *= g; } }
      if (send) for (int c = 0; c < I.C; ++c) { float g = g0; for (int i = 0; i < n; ++i) { g += inc; sb[c][i] *= g; } }
      I.gLevel = to;
    }
    // The start-up fade (a one-pole toward 1, half way in 4096 samples).
    if (I.startFade < 0.99999f) {
      const float f0 = I.startFade;
      for (int c = 0; c < I.C; ++c) {
        float f = f0;
        for (int i = 0; i < n; ++i) { f += I.startC * (1 - f); bus.ch[c][i] *= f; if (send) sb[c][i] *= f; }
        I.startFade = f;
      }
    }
    {   // FOLLOW's ear: the block as it leaves, every channel
      float s = 0;
      for (int c = 0; c < I.C; ++c) for (int i = 0; i < n; ++i) s += bus.ch[c][i] * bus.ch[c][i];
      I.mods.level = std::sqrt(s / float(std::max(1, n * I.C)));
    }
  }
}

// ---- Atelier's patch format --------------------------------------------------------------------------------
namespace {
struct XmlNode {
  std::string tag;
  std::map<std::string, std::string> attr;
  std::vector<XmlNode> kids;
  const XmlNode *child(const std::string &t) const { for (auto &k : kids) if (k.tag == t) return &k; return nullptr; }
};
std::string unescape(std::string s) {
  const std::pair<const char *, const char *> ents[] = {{"&amp;", "&"}, {"&lt;", "<"}, {"&gt;", ">"}, {"&quot;", "\""}, {"&apos;", "'"}};
  for (auto &[e, r] : ents)
    for (size_t at; (at = s.find(e)) != std::string::npos;) s.replace(at, std::strlen(e), r);
  return s;
}
bool parseXml(const std::string &x, XmlNode &root) {
  std::vector<XmlNode *> stack{&root};
  size_t i = 0;
  while ((i = x.find('<', i)) != std::string::npos) {
    if (x.compare(i, 2, "<?") == 0 || x.compare(i, 4, "<!--") == 0) { i = x.find('>', i); if (i == std::string::npos) return false; ++i; continue; }
    if (x.compare(i, 2, "</") == 0) { if (stack.size() > 1) stack.pop_back(); i = x.find('>', i); if (i == std::string::npos) return false; ++i; continue; }
    size_t j = i + 1;
    while (j < x.size() && !std::isspace(uint8_t(x[j])) && x[j] != '>' && x[j] != '/') ++j;
    XmlNode n;
    n.tag = x.substr(i + 1, j - i - 1);
    bool selfClose = false;
    while (j < x.size()) {
      while (j < x.size() && std::isspace(uint8_t(x[j]))) ++j;
      if (x[j] == '/') { selfClose = true; ++j; continue; }
      if (x[j] == '>') { ++j; break; }
      size_t eq = x.find('=', j);
      if (eq == std::string::npos) return false;
      std::string key = x.substr(j, eq - j);
      while (!key.empty() && std::isspace(uint8_t(key.back()))) key.pop_back();
      size_t q = x.find_first_of("\"'", eq);
      if (q == std::string::npos) return false;
      size_t qe = x.find(x[q], q + 1);
      if (qe == std::string::npos) return false;
      n.attr[key] = unescape(x.substr(q + 1, qe - q - 1));
      j = qe + 1;
    }
    stack.back()->kids.push_back(std::move(n));
    if (!selfClose) stack.push_back(&stack.back()->kids.back());
    i = j;
  }
  return true;
}
float num(const XmlNode &n, const char *a, float def = 0) {
  auto it = n.attr.find(a);
  return it == n.attr.end() ? def : std::strtof(it->second.c_str(), nullptr);
}
// "freq_12" -> ("freq_", 12); "ratio" -> ("ratio", -1)
std::pair<std::string, int> splitId(const std::string &id) {
  size_t u = id.find_last_of('_');
  if (u != std::string::npos && u + 1 < id.size() && id.find_first_not_of("0123456789", u + 1) == std::string::npos)
    return {id.substr(0, u + 1), std::atoi(id.c_str() + u + 1)};
  return {id, -1};
}
} // namespace

bool atticReadGrmtools(const std::string &xml, AtticPatch &out, std::string &why) {
  XmlNode root;
  if (!parseXml(xml, root)) { why = "BAD XML"; return false; }
  const XmlNode *top = root.child("GRMTools");
  if (!top) { why = "NOT AN ATELIER PATCH"; return false; }
  AtticPatch p;
  std::map<int, int> modIndex;   // Atelier id -> our index
  struct Pending { int source; bool toMod; int target; int slot; float scale; };
  std::vector<Pending> pending;
  auto readParams = [&](const XmlNode &n, const AtticKindDef &def, float *v, bool toMod, int target) {
    for (auto &k : n.kids) {
      if (k.tag != "PARAM") continue;
      auto [base, unit] = splitId(k.attr.count("id") ? k.attr.at("id") : "");
      if (toMod && (base == "multiplicity" || base == "free")) base = "polyadic";   // Atelier's file names for it
      int idx = atticParamIndex(def, unit >= 0 ? base : base);
      if (idx < 0 && unit >= 0) idx = atticParamIndex(def, base);
      if (idx < 0) continue;
      const bool perUnit = def.params[idx].flags & ApfUnit;
      if (perUnit != (unit >= 0)) continue;
      if (perUnit && unit >= def.units) continue;
      const int slot = atticSlot(def, idx, std::max(0, unit));
      v[slot] = num(k, "value", def.params[idx].def);
      for (auto &m : k.kids)
        if (m.tag == "MODULATION") pending.push_back({int(num(m, "source", -1)), toMod, target, slot, num(m, "scale", 0)});
    }
  };
  if (const XmlNode *mods = top->child("modulations"))
    for (auto &m : mods->kids) {
      int kind = -1;
      for (int k = 0; k < AtticModKinds; ++k) if (m.tag == atticModTag(k)) kind = k;
      if (kind < 0) continue;
      AtticModulator mod = atticDefaultModulator(kind);
      mod.id = int(num(m, "id", 0));
      for (auto &d : m.kids) if (d.tag == "DATA" && d.attr.count("id") && d.attr.at("id") == "name") mod.name = d.attr.count("value") ? d.attr.at("value") : "";
      modIndex[mod.id] = int(p.mods.size());
      p.mods.push_back(mod);
      readParams(m, atticModKindDef(kind), p.mods.back().v.data(), true, int(p.mods.size()) - 1);
    }
  if (const XmlNode *in = top->child("input")) if (const XmlNode *g = in->child("PARAM")) p.inputGain = num(*g, "value");
  if (const XmlNode *o = top->child("output")) if (const XmlNode *g = o->child("PARAM")) p.outputGain = num(*g, "value");
  if (const XmlNode *units = top->child("units"))
    for (auto &u : units->kids) {
      int kind = -1;
      for (int k = 0; k < AtticKinds; ++k) if (u.tag == atticKindTag(k)) kind = k;
      if (kind < 0) continue;   // GRMViz and the like: no sound
      AtticProcessor proc = atticDefaultProcessor(kind);
      for (auto &k : u.kids) {
        if (k.tag == "PARAM" && k.attr.count("id") && k.attr.at("id") == "bypass") proc.bypass = num(k, "value") > 0.5f;
        if (k.tag == "DATA" && k.attr.count("id") && k.attr.at("id") == "source") proc.source = k.attr.count("value") ? k.attr.at("value") : "";
      }
      p.chain.push_back(proc);
      readParams(u, atticKind(kind), p.chain.back().v.data(), false, int(p.chain.size()) - 1);
    }
  for (auto &w : pending) {
    auto it = modIndex.find(w.source);
    if (it == modIndex.end()) continue;
    AtticWire x;
    x.source = int8_t(it->second);
    x.toMod = w.toMod;
    x.target = int8_t(w.target);
    x.slot = int16_t(w.slot);
    x.scale = w.scale;
    p.wires.push_back(x);
  }
  out = std::move(p);
  return true;
}
} // namespace amalthea
