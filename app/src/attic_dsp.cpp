// SPDX-License-Identifier: GPL-3.0-or-later
// ATTIC's audio (attic_dsp.hpp). The main thread builds; the audio thread only copies values, runs the engines and
// hands back what it is done with. Nothing is allocated or freed on the audio thread.
#include "attic_dsp.hpp"
#include "attic_recipes.hpp"
#include "outbox.hpp"
#include "studio_recorder.hpp"
#include "core.hpp"
#include "biofield_reverb.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <initializer_list>
#include <string>
#include <vector>
namespace amalthea {
namespace {
constexpr int Chunk = 64;                       // the engine's control block: values move once a block
constexpr float SmoothSeconds = 0.015f;         // an edit glides this long (one pole)
constexpr float QuickSeconds = 0.2f;            // modules, modulators and wires changed without a MORPH: over this long
constexpr float ShedSeconds = 0.05f;            // what must leave at once for the CPU (a recall in the middle of another)
constexpr float MorphCost = 0.7f;               // a MORPH's modules running together: up to this much of the block
constexpr float SeatMorphCost = 0.2f;           // (a PARLIAMENT seat: four of them may morph at once)
constexpr int PlacesMax = 32;                   // the modules of a MORPH, those leaving and those coming (a bit each)
constexpr double IdleAhead = 2;                 // a module not due for this long can still be given up
constexpr double PrerollSeconds = 0.35;          // another machine replacing one sounding is run this long first
constexpr float TurnSeconds = 0.05f;            // ... which sinks, and it rises, over this long each
constexpr float TailSeconds = 4.f;              // STOP: -60 dB over this long
constexpr float StartSeconds = 0.01f;           // PLAY: up over this long
constexpr float Fold8 = 0.7f;                   // eight channels folded to two

// Denormals in resonators' tails cost hundreds of cycles each on the A53: flush them.
struct FlushDenormals {
#if defined(__aarch64__)
  uint64_t previous = 0;
  FlushDenormals() { asm volatile("mrs %0, fpcr" : "=r"(previous)); uint64_t v = previous | (uint64_t(1) << 24); asm volatile("msr fpcr, %0" ::"r"(v)); }
  ~FlushDenormals() { asm volatile("msr fpcr, %0" ::"r"(previous)); }
#endif
};
} // namespace

// One continuous (or switch) value of the patch, as the audio moves it: a processor's slot (what 0), a modulator's (1), a
// wire's depth (2), the patch's gains (3: input, output, level; dB).
struct AtticEntry { int8_t what = 0; int16_t index = 0, slot = 0; const AtticParamDef *def = nullptr; bool sw = false, active = false, list = false; };   // list: VIBRA's and PLAITS' MODEL, SYNCLA's and GENDYN's PATCH and VARIANT, a choice with nothing between two of them

struct AtticAudio::Packet {
  AtticPatch target, work;               // the patch asked for, laid out as the engine is; what the engine has now
  std::vector<AtticEntry> entries;
  std::vector<float> n1, cur, n0;        // normalised: the target, now, the morph's start
  std::vector<uint8_t> direct;           // edited while a morph goes on: there at once
  std::unique_ptr<AtticEngine> engine;   // set: other modules, modulators or wires
  bool joined = false;                   // the engine takes what they share from the one sounding (AtticEngine::inherit)
  bool restart = false;                  // a new ATTIC: nothing of the one before goes on
  std::vector<int> entryFrom;            // joined: each value's place among the last packet's, -1 a new one (it starts at n0)
  std::vector<AtticFade> fades;          // joined: each module's way in or out (none: the modules are all there)
  std::vector<int> at;                   // each module as the user sees them: its place in the engine
  int mods = 0;                          // the modulators the user sees (the engine's first)
  int channels = 2;
  bool morph = false;
  uint32_t serial = 0;                   // the packets in their order (the report's: which one the audio is at)
  float seconds = 0;                     // the MORPH's time, or joined: how long the change takes
  uint32_t shape = 0, fromShape = 0;     // the engine's number (a new one each); joined: the one it takes over from
  std::array<float, 4> lane{};           // OUTPUT, and a seat's PAN, DELAY and REVERB (what an edit changed)
  AtticReverb reverb;                    // the master REVERB's settings
};

namespace {
float normOf(const AtticEntry &e, float v) {
  if (!e.def) return v;   // a wire's depth: as it is
  if (e.sw) return (e.active ? v > 0 : v > 0.5f) ? 1.f : 0.f;
  return atticToNorm(*e.def, v);
}
float &valueOf(AtticPatch &p, const AtticEntry &e) {
  if (e.what == 0) return p.chain[size_t(e.index)].v[size_t(e.slot)];
  if (e.what == 1) return p.mods[size_t(e.index)].v[size_t(e.slot)];
  if (e.what == 3) return e.index == 0 ? p.inputGain : e.index == 1 ? p.outputGain : p.level;
  return p.wires[size_t(e.index)].scale;
}
void buildEntries(AtticAudio::Packet &p) {
  const auto &q = p.target;
  for (size_t k = 0; k < q.chain.size(); ++k) {
    const auto &d = atticKind(q.chain[k].kind);
    for (int i = 0; i < d.count; ++i)
      for (int u = 0; u < ((d.params[i].flags & ApfUnit) ? d.units : 1); ++u) {
        AtticEntry e;
        e.what = 0; e.index = int16_t(k); e.slot = int16_t(atticSlot(d, i, u)); e.def = &d.params[i];
        e.sw = d.params[i].flags & ApfBool; e.active = std::string(d.params[i].id).rfind("active", 0) == 0;
        e.list = (q.chain[k].kind == AkVibra || q.chain[k].kind == AkPlaits) && std::string(d.params[i].id) == "model_";
        if (atticIsVault(q.chain[k].kind)) e.list = std::string(d.params[i].id) == "patch_" || std::string(d.params[i].id) == "variant_";
        p.entries.push_back(e);
      }
  }
  for (size_t k = 0; k < q.mods.size(); ++k) {
    const auto &d = atticModKindDef(q.mods[k].kind);
    for (int i = 0; i < d.count; ++i) {
      AtticEntry e;
      e.what = 1; e.index = int16_t(k); e.slot = int16_t(atticSlot(d, i)); e.def = &d.params[i]; e.sw = d.params[i].flags & ApfBool;
      p.entries.push_back(e);
    }
  }
  for (int k = 0; k < 3; ++k) { AtticEntry e; e.what = 3; e.index = int16_t(k); p.entries.push_back(e); }
  for (size_t k = 0; k < q.wires.size(); ++k) { AtticEntry e; e.what = 2; e.index = int16_t(k); p.entries.push_back(e); }
  p.n1.resize(p.entries.size());
  for (size_t i = 0; i < p.entries.size(); ++i) p.n1[i] = normOf(p.entries[i], valueOf(p.target, p.entries[i]));
  p.cur = p.n1;
  p.n0 = p.n1;
  p.direct.assign(p.entries.size(), 0);
}
// ---- MORPH, module by module: the patch the engine runs on the way from one to another.
// What the engine has: everything (`all`, the user's modulators and wires first, in their order, what is leaving after
// them) and the patch the user sees (`asked`). at: each of its modules' place in `all`.
struct Shape {
  AtticPatch all, asked;
  std::vector<int> at;
  int channels = 2;
  uint32_t serial = 0;
  std::array<float, 4> lane{};
  AtticReverb reverb;
  bool clean() const { return all.chain.size() == asked.chain.size() && all.mods.size() == asked.mods.size() && all.wires.size() == asked.wires.size(); }
};
// Where each part's values begin among buildEntries'.
struct Starts { std::vector<int> chain, mods; int gains = 0, wires = 0; };
Starts entryStarts(const AtticPatch &p) {
  Starts s;
  int n = 0;
  auto count = [](const AtticKindDef &d) { int c = 0; for (int i = 0; i < d.count; ++i) c += (d.params[i].flags & ApfUnit) ? d.units : 1; return c; };
  for (const auto &q : p.chain) { s.chain.push_back(n); n += count(atticKind(q.kind)); }
  for (const auto &m : p.mods) { s.mods.push_back(n); n += atticModKindDef(m.kind).count; }
  s.gains = n; s.wires = n + 3;
  return s;
}
// Each value's place in the patch before, by where its module, modulator or wire was (-1: it was not there).
std::vector<int> entryPlaces(const AtticPatch &before, const AtticPatch &now, const AtticJoin &j) {
  const Starts a = entryStarts(before), b = entryStarts(now);
  std::vector<int> from(size_t(b.wires) + now.wires.size(), -1);
  auto run = [&](int to, int end, int was) { for (int k = to; was >= 0 && k < end; ++k) from[size_t(k)] = was + k - to; };
  for (size_t k = 0; k < now.chain.size(); ++k) {
    const int end = k + 1 < now.chain.size() ? b.chain[k + 1] : b.mods.empty() ? b.gains : b.mods[0];
    run(b.chain[k], end, j.chain[k] >= 0 ? a.chain[size_t(j.chain[k])] : -1);
  }
  for (size_t k = 0; k < now.mods.size(); ++k) run(b.mods[k], k + 1 < now.mods.size() ? b.mods[k + 1] : b.gains, j.mods[k] >= 0 ? a.mods[size_t(j.mods[k])] : -1);
  run(b.gains, b.wires, a.gains);
  for (size_t k = 0; k < now.wires.size(); ++k) if (j.wires[k] >= 0) from[size_t(b.wires) + k] = a.wires + j.wires[k];
  return from;
}
// One module's part of the CPU.
float moduleCost(const AtticProcessor &q, int channels) {
  AtticPatch one;
  const float none = atticCost(one, channels);
  one.chain.push_back(q);
  return atticCost(one, channels) - none;
}
bool isSource(int kind) { return atticIsSource(kind); }
// ---- MORPH with PITCH GLIDE off. A value that, moved slowly, slides a pitch: a note, a transposition, a playing rate, a
// frequency shift, the tuning of a resonator's partials, a delay read like tape. (Filters' cutoffs are not among them:
// they sweep the colour, not the notes.)
bool slidesPitch(int kind, const std::string &id) {
  auto any = [&](std::initializer_list<const char *> ids) { for (const char *x : ids) if (id == x) return true; return false; };
  switch (kind) {
    case AkGen: return any({"freq_", "ratio"});
    case AkComb: return any({"pitch_", "transpose", "inharmonicity", "predelay"});
    case AkPitch: return any({"pitch_", "rate", "delay_", "delay_ratio"});
    case AkTime: return any({"delay_", "delay_scale", "transposition", "transport_speed"});
    case AkPlay: return any({"pitch_", "rate"});
    case AkGain: return any({"echo"});
    case AkHole: return any({"delay_", "speed_", "grain_pitch"});
    case AkClone: return any({"stutter_pitch", "ring_freq"});
    case AkCrush: return any({"rate_"});
    case AkShift: return any({"hz_", "time"});
    case AkFreeze: return any({"shift_"});
    case AkRings: return any({"pitch_", "transpose", "structure"});
    case AkVibra: return any({"pitch_", "transpose", "stiffness"});
    case AkPlaits: return any({"pitch_", "transpose", "harmonics_"});   // (HARMONICS: a ratio, a detune, a chord in some models)
    case AkSyncla: case AkGendyn: return any({"pitch_", "transpose"});
    case Ak914: return any({"transpose"});
    case AkXr: return any({"time_"});
    case AkSpace: return any({"pitch1_", "pitch2_", "pitch3_", "rate1", "rate2", "rate3", "reverb_pitch"});
    default: return false;
  }
}
// The kind's slots that do: 255 a value of the whole module's, n a value of unit n - 1's, 0 no such value (worked out once).
const std::vector<uint8_t> &pitchSlots(int kind) {
  static const std::vector<std::vector<uint8_t>> all = [] {
    std::vector<std::vector<uint8_t>> a;
    for (int k = 0; k < AtticKinds; ++k) {
      const auto &d = atticKind(k);
      std::vector<uint8_t> s(size_t(d.slots), 0);
      for (int i = 0; i < d.count; ++i)
        if (slidesPitch(k, d.params[i].id))
          for (int u = 0; u < ((d.params[i].flags & ApfUnit) ? d.units : 1); ++u) s[size_t(atticSlot(d, i, u))] = (d.params[i].flags & ApfUnit) ? uint8_t(u + 1) : uint8_t(255);
      a.push_back(std::move(s));
    }
    return a;
  }();
  return all[size_t(std::clamp(kind, 0, AtticKinds - 1))];
}
// A wire that moves a pitch of a module.
bool intoPitch(const AtticPatch &p, const AtticWire &w) {
  if (w.toMod || w.scale == 0 || w.source < 0 || size_t(w.source) >= p.mods.size() || w.target < 0 || size_t(w.target) >= p.chain.size()) return false;
  const auto &s = pitchSlots(p.chain[size_t(w.target)].kind);
  return w.slot >= 0 && size_t(w.slot) < s.size() && s[size_t(w.slot)];
}
// The modulators that reach a pitch, straight or through others.
std::vector<uint8_t> pitchMods(const AtticPatch &p) {
  std::vector<uint8_t> m(p.mods.size(), 0);
  for (const auto &w : p.wires) if (intoPitch(p, w)) m[size_t(w.source)] = 1;
  for (bool more = true; more;) {
    more = false;
    for (const auto &w : p.wires)
      if (w.toMod && w.scale != 0 && w.source >= 0 && size_t(w.source) < m.size() && w.target >= 0 && size_t(w.target) < m.size() && m[size_t(w.target)] && !m[size_t(w.source)]) { m[size_t(w.source)] = 1; more = true; }
  }
  return m;
}
// Whether the wires `mine` picks of the two patches are the same ones (modFrom: want's modulators' places in have).
template <class H, class W> bool sameWires(const AtticPatch &have, const AtticPatch &want, const std::vector<int> &modFrom, H ofHave, W ofWant) {
  std::vector<uint8_t> used(have.wires.size(), 0);
  size_t left = 0;
  for (const auto &w : have.wires) left += ofHave(w);
  for (const auto &w : want.wires) {
    if (!ofWant(w)) continue;
    bool found = false;
    for (size_t j = 0; !found && j < have.wires.size(); ++j)
      if (!used[j] && ofHave(have.wires[j]) && have.wires[j].slot == w.slot && have.wires[j].scale == w.scale && modFrom[size_t(w.source)] == int(have.wires[j].source)) { used[j] = 1; found = true; --left; }
    if (!found) return false;
  }
  return left == 0;
}
// The modulators that go on (modFrom), but those that reach a pitch and would move it: they come and go instead.
void steadyMods(const AtticPatch &have, const AtticPatch &want, std::vector<int> &modFrom) {
  const auto a = pitchMods(have), b = pitchMods(want);
  for (bool more = true; more;) {   // (one that no longer goes on takes those it moves with it)
    more = false;
    for (size_t k = 0; k < modFrom.size(); ++k) {
      const int j = modFrom[k];
      if (j < 0 || (!a[size_t(j)] && !b[k])) continue;
      const bool same = have.mods[size_t(j)].v == want.mods[k].v &&
        sameWires(have, want, modFrom, [&](const AtticWire &w) { return w.toMod && w.scale != 0 && w.source >= 0 && size_t(w.source) < have.mods.size() && w.target == j; },
                  [&](const AtticWire &w) { return w.toMod && w.scale != 0 && w.source >= 0 && size_t(w.source) < want.mods.size() && w.target == int(k); });
      if (!same) { modFrom[k] = -1; more = true; }
    }
  }
}
// A unit that sounds, or that a modulator may switch on.
bool unitHeard(const AtticPatch &p, size_t k, int u) {
  if (atticUnitOn(p.chain[k], u)) return true;
  const auto &d = atticKind(p.chain[k].kind);
  const int act = atticParamIndex(d, "active_");
  if (act < 0) return true;
  for (const auto &w : p.wires) if (!w.toMod && w.scale != 0 && size_t(w.target) == k && w.slot == atticSlot(d, act, u)) return true;
  return false;
}
// Whether have's module h can go on as want's w with no pitch of it sliding (a unit off in both has none).
bool steady(const AtticPatch &have, size_t h, const AtticPatch &want, size_t w, const std::vector<int> &modFrom) {
  const auto &s = pitchSlots(want.chain[w].kind);
  for (size_t i = 0; i < s.size(); ++i)
    if (s[i] && have.chain[h].v[i] != want.chain[w].v[i] && (s[i] == 255 || unitHeard(have, h, s[i] - 1) || unitHeard(want, w, s[i] - 1))) return false;
  return sameWires(have, want, modFrom, [&](const AtticWire &x) { return intoPitch(have, x) && size_t(x.target) == h; },
                   [&](const AtticWire &x) { return intoPitch(want, x) && size_t(x.target) == w; });
}
// The modules of `have` that go on as modules of `want` (want's place -> have's, -1 a new one), both in their order: as
// many as can be, then those with the same values, then those already running (idle: a bit a module that is not). may:
// whether two of a kind may be one at all.
template <class F> std::vector<int> pairModules(const std::vector<AtticProcessor> &have, const std::vector<AtticProcessor> &want, uint32_t idle, F may) {
  const size_t H = have.size(), W = want.size();
  std::vector<int> best((H + 1) * (W + 1), 0);
  auto cell = [&](size_t h, size_t w) -> int & { return best[h * (W + 1) + w]; };
  auto worth = [&](size_t h, size_t w) {
    return atticSameProcessor(have[h], want[w]) && may(h, w) ? 1000 + (have[h].v == want[w].v ? 10 : 0) + (idle >> h & 1 ? 0 : 1) : 0;
  };
  for (size_t h = H; h-- > 0;)
    for (size_t w = W; w-- > 0;) {
      cell(h, w) = std::max(cell(h + 1, w), cell(h, w + 1));
      if (const int v = worth(h, w)) cell(h, w) = std::max(cell(h, w), v + cell(h + 1, w + 1));
    }
  std::vector<int> from(W, -1);
  for (size_t h = 0, w = 0; h < H && w < W;) {
    const int v = worth(h, w);
    if (v && cell(h, w) == v + cell(h + 1, w + 1)) from[w++] = int(h++);
    else if (cell(h, w) == cell(h + 1, w)) ++h;
    else ++w;
  }
  return from;
}
// The modulators likewise, whatever their order: the same one (its place and id), the same id, then any of the kind.
std::vector<int> pairModulators(const std::vector<AtticModulator> &have, const std::vector<AtticModulator> &want) {
  std::vector<int> from(want.size(), -1);
  std::vector<uint8_t> used(have.size(), 0);
  for (int pass = 0; pass < 3; ++pass)
    for (size_t k = 0; k < want.size(); ++k)
      for (size_t j = 0; from[k] < 0 && j < have.size(); ++j)
        if (!used[j] && have[j].kind == want[k].kind && (pass == 2 || (have[j].id == want[k].id && (pass == 1 || j == k)))) { from[k] = int(j); used[j] = 1; }
  return from;
}
// Whether modulators move each other in a circle.
bool circular(const AtticPatch &p) {
  const size_t n = p.mods.size();
  std::vector<int> into(n, 0);
  auto wire = [&](const AtticWire &w) { return w.toMod && w.source >= 0 && size_t(w.source) < n && w.target >= 0 && size_t(w.target) < n; };
  for (const auto &w : p.wires) if (wire(w)) ++into[size_t(w.target)];
  std::vector<size_t> free;
  for (size_t m = 0; m < n; ++m) if (!into[m]) free.push_back(m);
  size_t seen = 0;
  while (!free.empty()) {
    const size_t m = free.back(); free.pop_back(); ++seen;
    for (const auto &w : p.wires) if (wire(w) && size_t(w.source) == m && --into[size_t(w.target)] == 0) free.push_back(size_t(w.target));
  }
  return seen < n;
}
// The patch that goes from what the engine has to `want`: want's modules, with those leaving still among them.
struct Union { AtticPatch all; std::vector<int> at; AtticJoin from; std::vector<uint8_t> rising; };   // (rising: a wire that starts at nothing)
// glide false (PITCH GLIDE off): a module or a modulator whose going on would slide a pitch leaves, and comes anew.
Union unite(const Shape &now, const AtticPatch &want, uint32_t idle, bool pairMods, bool glide) {
  const AtticPatch &have = now.all;
  Union u;
  auto modFrom = pairMods ? pairModulators(have.mods, want.mods) : std::vector<int>(want.mods.size(), -1);
  if (!glide) steadyMods(have, want, modFrom);
  const auto chainFrom = pairModules(have.chain, want.chain, idle, [&](size_t h, size_t w) { return glide || steady(have, h, want, w, modFrom); });
  std::vector<int> chainTo(have.chain.size(), -1), modTo(have.mods.size(), -1);   // have's places -> the union's
  std::vector<uint8_t> chainStays(have.chain.size(), 0), modStays(have.mods.size(), 0);
  for (int h : chainFrom) if (h >= 0) chainStays[size_t(h)] = 1;
  for (int h : modFrom) if (h >= 0) modStays[size_t(h)] = 1;
  // the chain: between two that stay, the ones leaving and then the ones coming (an idle one leaving is gone already)
  size_t h = 0;
  auto leave = [&](size_t end) {
    for (; h < end; ++h)
      if (!chainStays[h] && !(idle >> h & 1) && u.all.chain.size() + (want.chain.size() - u.at.size()) < size_t(PlacesMax)) {
        chainTo[h] = int(u.all.chain.size()); u.all.chain.push_back(have.chain[h]); u.from.chain.push_back(int(h));
      }
  };
  for (size_t w = 0; w < want.chain.size(); ++w) {
    const int was = chainFrom[w];
    if (was >= 0) { leave(size_t(was)); chainTo[size_t(was)] = int(u.all.chain.size()); h = size_t(was) + 1; }
    u.at.push_back(int(u.all.chain.size()));
    u.all.chain.push_back(want.chain[w]);
    u.from.chain.push_back(was);
  }
  leave(have.chain.size());
  // the modulators: want's, then the others of have's still moving something that is there
  u.all.mods = want.mods; u.from.mods = modFrom;
  for (size_t m = 0; m < modFrom.size(); ++m) if (modFrom[m] >= 0) modTo[size_t(modFrom[m])] = int(m);
  std::vector<uint8_t> needed = modStays;
  for (bool more = true; more;) {
    more = false;
    for (const auto &w : have.wires) {
      if (w.source < 0 || size_t(w.source) >= have.mods.size() || w.target < 0 || needed[size_t(w.source)]) continue;
      if (w.toMod ? size_t(w.target) < have.mods.size() && needed[size_t(w.target)] : size_t(w.target) < have.chain.size() && chainTo[size_t(w.target)] >= 0) { needed[size_t(w.source)] = 1; more = true; }
    }
  }
  for (size_t m = 0; m < have.mods.size(); ++m)
    if (needed[m] && !modStays[m] && u.all.mods.size() < 100) { modTo[m] = int(u.all.mods.size()); u.all.mods.push_back(have.mods[m]); u.from.mods.push_back(int(m)); }
  // the wires: want's (one that was there goes on from its depth; a new one rises, or is there with a part that is new),
  // then have's: into what leaves as they are, into what stays sinking to nothing
  std::vector<uint8_t> used(have.wires.size(), 0);
  auto placed = [&](const AtticWire &w) {   // have's wire in the union's places (source -1: one end is gone)
    AtticWire x = w;
    const bool ends = w.source >= 0 && size_t(w.source) < modTo.size() && w.target >= 0 && size_t(w.target) < (w.toMod ? modTo.size() : chainTo.size());
    const int s = ends ? modTo[size_t(w.source)] : -1, t = !ends ? -1 : w.toMod ? modTo[size_t(w.target)] : chainTo[size_t(w.target)];
    x.source = int8_t(t < 0 ? -1 : s); x.target = int8_t(t);
    return x;
  };
  for (AtticWire w : want.wires) {
    if (!w.toMod && w.target >= 0 && size_t(w.target) < u.at.size()) w.target = int8_t(u.at[size_t(w.target)]);
    int was = -1;
    for (size_t j = 0; was < 0 && j < have.wires.size(); ++j) {
      if (used[j]) continue;
      const AtticWire x = placed(have.wires[j]);
      if (x.source >= 0 && x.source == w.source && x.target == w.target && x.toMod == w.toMod && x.slot == w.slot) { was = int(j); used[j] = 1; }
    }
    const auto &there = w.toMod ? u.from.mods : u.from.chain;
    const bool kept = w.target >= 0 && size_t(w.target) < there.size() && there[size_t(w.target)] >= 0;
    u.all.wires.push_back(w); u.from.wires.push_back(was); u.rising.push_back(was < 0 && kept);
  }
  for (size_t j = 0; j < have.wires.size(); ++j) {
    if (used[j] || u.all.wires.size() >= size_t(2 * AtticWiresMax)) continue;
    AtticWire x = placed(have.wires[j]);
    if (x.source < 0) continue;
    const bool stays = x.toMod ? bool(modStays[size_t(have.wires[j].target)]) : bool(chainStays[size_t(have.wires[j].target)]);
    if (stays) x.scale = 0;
    u.all.wires.push_back(x); u.from.wires.push_back(int(j)); u.rising.push_back(0);
  }
  u.all.inputGain = want.inputGain; u.all.outputGain = want.outputGain; u.all.level = want.level;
  return u;
}
// `want` (the same shape as the one asked for last) laid out as the engine has it.
AtticPatch layOut(const Shape &now, const AtticPatch &want) {
  AtticPatch all = now.all;
  for (size_t k = 0; k < want.chain.size(); ++k) all.chain[size_t(now.at[k])] = want.chain[k];
  for (size_t k = 0; k < want.mods.size(); ++k) all.mods[k] = want.mods[k];
  for (size_t k = 0; k < want.wires.size(); ++k) all.wires[k].scale = want.wires[k].scale;
  all.inputGain = want.inputGain; all.outputGain = want.outputGain; all.level = want.level;
  return all;
}
} // namespace

std::vector<AtticFade> atticMorphPlan(const std::vector<AtticMove> &moves, float engine, float limit, float seconds) {
  std::vector<AtticFade> fades(moves.size());
  float running = engine, coming = 0;
  int sources = 0;   // (sounding and not leaving, or not left yet)
  std::vector<int> in, out;
  for (size_t k = 0; k < moves.size(); ++k) {
    const auto &m = moves[k];
    auto &f = fades[k];
    f.to = m.stays ? 1.f : 0.f; f.start = 0; f.end = std::min(seconds, QuickSeconds);
    if (m.running) { running += m.cost; sources += m.source; }
    if (m.atOnce) { if (m.stays && !m.running) { running += m.cost; sources += m.source; } if (!m.stays && m.running) sources -= m.source; continue; }
    if (m.stays && m.running) { f.end = std::max(f.end, seconds * 0.5f); continue; }   // (one that was on its way comes back)
    if (m.stays) { in.push_back(int(k)); coming += m.cost; }
    else if (m.running) out.push_back(int(k));
  }
  const float eps = 1e-4f;
  if (seconds <= QuickSeconds && running + coming <= limit + eps) {   // (a short one: all together)
    for (int k : in) fades[size_t(k)].end = seconds;
    for (int k : out) fades[size_t(k)].end = seconds;
    return fades;
  }
  auto cost = [&](int k) { return moves[size_t(k)].cost; };
  auto source = [&](int k) { return moves[size_t(k)].source; };
  // the sources come first and leave last, the dearest processor leaves first: there is always something sounding
  std::stable_sort(in.begin(), in.end(), [&](int a, int b) { return source(a) > source(b); });
  std::stable_sort(out.begin(), out.end(), [&](int a, int b) { return source(a) != source(b) ? source(a) < source(b) : cost(a) > cost(b); });
  while (running > limit + eps && !out.empty()) {   // (more than the CPU has already: a recall in the middle of another)
    const int k = out.front(); out.erase(out.begin());
    fades[size_t(k)].end = std::min(seconds, ShedSeconds); running -= cost(k); sources -= source(k);
  }
  // one in, one out, as the CPU allows; each takes two turns, the next one begins half way through it
  struct Turn { int k; bool in; bool waits; };
  std::vector<Turn> turns;
  bool lastIn = false;
  while (!in.empty() || !out.empty()) {
    int pick = -1;
    for (size_t i = 0; pick < 0 && i < in.size(); ++i) if (running + cost(in[i]) <= limit + eps) pick = int(i);
    bool comingSource = false;
    for (int k : in) comingSource |= source(k);
    const bool lastSource = !out.empty() && source(out.front()) && sources <= 1 && comingSource;
    const bool enter = out.empty() || (pick >= 0 && (!lastIn || lastSource));
    if (enter) {
      if (pick < 0) pick = 0;   // (nothing left to leave: it has to fit)
      const int k = in[size_t(pick)]; in.erase(in.begin() + pick);
      // while the one leaving before it still sounds, the two must fit; else it waits until that one is gone
      const float before = !turns.empty() && !turns.back().in ? cost(turns.back().k) : 0.f;
      turns.push_back({k, true, running + before + cost(k) > limit + eps && before > 0});
      running += cost(k); sources += source(k);
    } else {
      const int k = out.front(); out.erase(out.begin());
      turns.push_back({k, false, false});
      running -= cost(k); sources -= source(k);
    }
    lastIn = enter;
  }
  const float slot = seconds / float(turns.size() + 1);
  for (size_t i = 0; i < turns.size(); ++i) {
    auto &f = fades[size_t(turns[i].k)];
    f.start = slot * float(i + (turns[i].waits ? 1 : 0)); f.end = slot * float(i + 2);
  }
  return fades;
}

struct AtticAudio::Impl {
  std::atomic<uint32_t> key{0};   // (root << 16) | mask: every engine run in it (PARLIAMENT's key); 0 free
  std::atomic<float> tempo{0.f};   // PARLIAMENT's tempo for CLONE (0: its own)
  // ---- the hand-over
  std::atomic<Packet *> pending{nullptr};
  struct Retired { Packet *packet = nullptr; AtticEngine *engine = nullptr; };
  static constexpr int Ring = 64;
  std::array<Retired, Ring> ring{};
  std::atomic<int> head{0}, tail{0};   // audio writes head, main reads tail
  std::array<Retired, 8> stash{};int stashed = 0;   // (the ring full: kept until there is room)
  // ---- the main thread's
  Shape last, heard;                    // the last packet's engine; the one the audio has (the last it took)
  bool haveLast = false, haveHeard = false, fresh = true;uint32_t shapeSerial = 0;
  bool hosted = false;   // (a PARLIAMENT seat)
  // ---- transport (main -> audio)
  std::atomic<bool> playing{false}, restartGain{false}, sounding{false};
  std::atomic<float> level{0.8f};
  std::atomic<int> watchProc{-1}, watchKind{-1};
  std::array<std::atomic<int>, 4> watchParam{};
  std::atomic<StudioRecorder *> recorder{nullptr};
  // ---- the audio thread's
  AtticGates gates;                     // PERFORMANCE's, one a lane (attic_perf.hpp)
  Packet *cur = nullptr, *next = nullptr;   // (next: another machine, waiting for this one to sink)
  AtticEngine *engine = nullptr;int engineChannels = 2;
  float turn = 1;                       // ... which is where it is
  std::array<AtticFade, PlacesMax> fades{};std::array<float, PlacesMax> fadeFrom{};   // the modules' ways in and out
  int places = 0;bool changing = false;double changePos = 0, changeLen = 0;
  // (audio -> main) the shape that has arrived: what was leaving can go; the modules not running and not due soon, for
  // that shape; how long what goes on still takes
  std::atomic<uint32_t> landed{0}, idleShape{0}, idleMask{0};std::atomic<float> left{0};
  std::atomic<uint32_t> told{0};        // (audio -> main) the packet `left` speaks of
  uint32_t packetSerial = 0, snapSerial = 0, morphSeen = 0;float snapSeconds = 0;std::chrono::steady_clock::time_point snapBegan{};   // (main) the snapshot morph under way: its packet, its time (0: none)
  bool settled = true, morphing = false;double morphPos = 0, morphLen = 0;
  std::array<bool, AtticLanes> slow{};  // the track settings going with the MORPH (one edited meanwhile: not)
  float levelNow = -1;
  std::array<float, AtticReverbFields> revNow{};
  float gain = 0, limitGain = 1;
  std::array<float, SpeakerChannels> outGain{}, outPeak{}, repOut{};   // (outPeak: the audio's; repOut: the report's)
  float buf[8][Chunk]{};
  // ---- the master REVERB (standalone): built on the main thread at the first submit
  std::unique_ptr<MasterReverb> reverb;
  AtticReverb revWant, revSeen;bool revConfigured = false;
  float sendBuf[8][Chunk]{};
  std::array<float, 8> held{}, share{};   // each channel's send, held over the tail; its share of the return
  long revRing = 0;                       // frames the reverb still rings after its last send
  float hostSend[2 * 512]{};int hostFrames = 0;   // a seat's sends (stereo), for PARLIAMENT's reverb
  float peak = 0;
  // ---- the report (audio -> main)
  std::mutex reportMutex;
  int repProc = -1, repChannels = 2;
  std::array<std::array<float, 4>, AtticUnitsMax> repLive{};
  std::array<float, AtticModsMax> repMod{};
  float repMeter = 0;
  std::chrono::steady_clock::time_point traced{};   // (the main thread's: the traces move ~30 times a second)

  Impl() { for (auto &w : watchParam) w.store(-1); outGain.fill(1.f); }
  ~Impl() {
    delete pending.exchange(nullptr);
    delete cur;delete next;delete engine;
    collect();
    for (int i = 0; i < stashed; ++i) { delete stash[size_t(i)].packet;delete stash[size_t(i)].engine; }
  }
  // audio thread
  void retire(Packet *p, AtticEngine *e) {
    if (!p && !e) return;
    auto push = [&](Retired r) {
      const int h = head.load(std::memory_order_relaxed), next = (h + 1) % Ring;
      if (next == tail.load(std::memory_order_acquire)) return false;
      ring[size_t(h)] = r;head.store(next, std::memory_order_release);return true;
    };
    while (stashed > 0 && push(stash[size_t(stashed - 1)])) --stashed;
    if (!push({p, e})) { if (stashed < int(stash.size())) stash[size_t(stashed++)] = {p, e}; }   // (else lost: never happens in practice)
  }
  // main thread: the packet for `to` on its way to the audio (nothing is waiting there: the caller took it)
  void send(std::unique_ptr<Packet> p, Shape to) {
    p->at = to.at;p->mods = int(to.asked.mods.size());p->channels = to.channels;p->shape = to.serial;
    p->lane = to.lane;p->reverb = to.reverb;p->serial = ++packetSerial;
    last = std::move(to);haveLast = true;
    pending.store(p.release(), std::memory_order_release);
  }
  // main thread: a change that has arrived: an engine of only what the user sees, every module of it handed over; what
  // left is deleted
  void land() {
    if (!haveLast || last.clean() || landed.load(std::memory_order_acquire) != last.serial || pending.load(std::memory_order_acquire)) return;
    heard = last;haveHeard = true;   // (nothing waiting: the audio has it)
    Shape to;
    to.all = to.asked = last.asked;to.channels = last.channels;to.lane = last.lane;to.reverb = last.reverb;to.serial = ++shapeSerial;
    AtticJoin from;
    from.chain = last.at;   // (the user's modulators and wires are the first ones, in their order)
    for (size_t k = 0; k < to.all.chain.size(); ++k) to.at.push_back(int(k));
    for (size_t k = 0; k < to.all.mods.size(); ++k) from.mods.push_back(int(k));
    for (size_t k = 0; k < to.all.wires.size(); ++k) from.wires.push_back(int(k));
    auto p = std::make_unique<Packet>();
    p->entryFrom = entryPlaces(last.all, to.all, from);
    p->engine = std::make_unique<AtticEngine>();
    p->engine->prepare(AtticRate, to.channels);
    p->engine->setDjLockable(!hosted);
    p->engine->setPatch(to.all, from);
    for (const auto &x : to.all.chain) if (auto smp = atticSound(x.source)) p->engine->setSample(x.source, smp);
    p->joined = true;p->fromShape = last.serial;
    p->target = to.all;p->work = to.all;
    buildEntries(*p);
    send(std::move(p), std::move(to));
  }
  // main thread
  void collect() {
    int t = tail.load(std::memory_order_relaxed);
    while (t != head.load(std::memory_order_acquire)) {
      delete ring[size_t(t)].packet;delete ring[size_t(t)].engine;ring[size_t(t)] = {};
      t = (t + 1) % Ring;tail.store(t, std::memory_order_release);
    }
  }
  void startMorph(double seconds, bool tracks) { morphing = true;morphPos = 0;morphLen = seconds * AtticRate;if (tracks) slow.fill(true); }
  // audio thread: another machine altogether (the first one, other channels, a new ATTIC)
  void replace(Packet *p) {
    retire(cur, engine);
    cur = p;engine = p->engine.release();engineChannels = p->channels;
    morphing = changing = false;slow.fill(false);settled = true;places = 0;
    revWant = p->reverb;
    engine->setBlendTime(0);
  }
  // audio thread: a packet from the main thread taken over
  void adopt() {
    if (next) return;   // (one at a time: what comes after it waits)
    Packet *p = pending.exchange(nullptr, std::memory_order_acq_rel);
    if (!p) return;
    Packet &q = *p;
    const bool silent = gain <= 0;
    if (q.engine && !q.joined) {
      if (silent || !cur || !engine) { turn = 1;replace(p); }
      else next = p;   // (it sinks first: the two never run together)
      return;
    }
    if (!cur || !engine || (q.joined ? q.fromShape : q.shape) != cur->shape) { retire(p, nullptr);return; }   // (never: the main thread knows what there is)
    const bool morph = q.morph && q.seconds > 0 && !silent;
    // a setting edited while a morph goes on is there at once
    if (!morph) {
      for (size_t k = 0; k < q.lane.size(); ++k) if (q.lane[k] != cur->lane[k]) slow[k] = false;
      if (q.reverb != cur->reverb) slow[AtlMaster] = false;
    }
    revWant = q.reverb;
    if (silent) morphing = false;
    if (q.joined) {
      // what is shared moves over with its state; the one before, left with what is gone, goes back to be deleted
      AtticEngine *e = q.engine.release();
      e->inherit(*engine);
      retire(nullptr, engine);engine = e;
      places = std::min(int(q.fades.size()), PlacesMax);
      changePos = 0;changeLen = 0;changing = false;
      for (int k = 0; k < places; ++k) {
        const auto &f = fades[size_t(k)] = q.fades[size_t(k)];
        fadeFrom[size_t(k)] = engine->presence(k);
        if (silent) { fadeFrom[size_t(k)] = f.to;engine->setPresence(k, f.to); }
        else if (fadeFrom[size_t(k)] != f.to) { changing = true;changeLen = std::max(changeLen, double(f.end) * AtticRate); }
      }
      // every value from where it is now (a wire that was not there from nothing, a module that was not as it is)
      for (size_t i = 0; i < q.entries.size(); ++i) {
        const int from = q.entryFrom[i];
        if (from < 0 || size_t(from) >= cur->cur.size()) continue;   // (n0, as the main thread left it)
        const auto &e0 = cur->entries[size_t(from)];
        q.n0[i] = cur->cur[size_t(from)];
        valueOf(q.work, q.entries[i]) = valueOf(cur->work, e0);
      }
      std::copy(q.n0.begin(), q.n0.end(), q.cur.begin());
      if (morph) startMorph(q.seconds, true);
      else if (!silent && q.seconds > 0) startMorph(q.seconds, false);
      else morphing = false;
      engine->setBlendTime(morph ? q.seconds : morphing ? float(std::max(0.0, morphLen / AtticRate)) : 0.f);
      engine->setValues(q.work);
      settled = false;
      retire(cur, nullptr);cur = p;
      return;
    }
    // the same modules: the values take over from where the engine is
    if (q.cur.size() == cur->cur.size()) {
      bool crossed = false;   // (a bypass or a route changed)
      for (size_t k = 0; k < q.work.chain.size(); ++k) {
        q.work.chain[k].v = cur->work.chain[k].v;
        crossed |= q.target.chain[k].bypass != cur->target.chain[k].bypass || q.target.chain[k].route != cur->target.chain[k].route;
      }
      for (size_t k = 0; k < q.work.mods.size(); ++k) q.work.mods[k].v = cur->work.mods[k].v;
      for (size_t k = 0; k < q.work.wires.size(); ++k) q.work.wires[k].scale = cur->work.wires[k].scale;
      q.work.inputGain = cur->work.inputGain;q.work.outputGain = cur->work.outputGain;q.work.level = cur->work.level;
      std::copy(cur->cur.begin(), cur->cur.end(), q.cur.begin());
      if (morph) {
        std::copy(q.cur.begin(), q.cur.end(), q.n0.begin());
        startMorph(q.seconds, true);
        engine->setBlendTime(q.seconds);
      } else {
        if (q.morph) morphing = false;   // (a recall with nothing sounding)
        if (morphing)   // an edit while a morph goes on: what it changed is there at once, the rest goes on
          for (size_t i = 0; i < q.n1.size(); ++i) { q.n0[i] = cur->n0[i];q.direct[i] = cur->direct[i] || q.n1[i] != cur->n1[i]; }
        if (crossed || !morphing) engine->setBlendTime(0);
      }
    }
    retire(cur, nullptr);cur = p;
    settled = false;
  }
  // audio thread, once a block: the modules on their way in or out
  void change(int n) {
    if (!changing) return;
    changePos += n;
    const float t = float(changePos / AtticRate);
    for (int k = 0; k < places; ++k) {
      const auto &f = fades[size_t(k)];
      const float x = std::clamp((t - f.start) / std::max(1e-3f, f.end - f.start), 0.f, 1.f), s = x * x * (3 - 2 * x);
      engine->setPresence(k, x >= 1 ? f.to : fadeFrom[size_t(k)] + (f.to - fadeFrom[size_t(k)]) * s);
    }
    if (changePos >= changeLen) {
      changing = false;
      for (int k = 0; k < places; ++k) engine->setPresence(k, fades[size_t(k)].to);
    }
  }
  // audio thread, once a render: what the main thread needs to know for the next change
  void tell() {
    if (!cur || !engine) return;
    const uint32_t s = cur->shape;
    uint32_t mask = 0;
    const double t = changePos / AtticRate;
    for (int k = 0; k < places; ++k)
      if (engine->presence(k) <= 0 && (fades[size_t(k)].to <= 0 || (changing && fades[size_t(k)].start > t + IdleAhead))) mask |= 1u << k;
    if (idleShape.load(std::memory_order_relaxed) != s) idleShape.store(0, std::memory_order_release);
    idleMask.store(mask, std::memory_order_release);
    idleShape.store(s, std::memory_order_release);
    left.store(float(std::max(changing ? changeLen - changePos : 0.0, morphing ? morphLen - morphPos : 0.0) / AtticRate), std::memory_order_relaxed);
    told.store(cur->serial, std::memory_order_release);
    if (settled && !morphing && !changing) landed.store(s, std::memory_order_release);
  }
  // audio thread, once a 64-sample block: the values moved (MORPH, or an edit's glide) and given to the engine
  void advance(int n) {
    if (!cur || !engine) return;
    change(n);
    Packet &p = *cur;
    float x = 1, s = 1;
    if (morphing) { morphPos += n;x = float(std::min(1.0, morphPos / std::max(1.0, morphLen)));s = x * x * (3 - 2 * x); }
    if (!settled) {
      bool done = true;
      const float k = 1 - std::exp(-float(n) / (SmoothSeconds * float(AtticRate)));
      for (size_t i = 0; i < p.entries.size(); ++i) {
        const auto &e = p.entries[i];float &c = p.cur[i];const float b = p.n1[i];
        if (morphing && !p.direct[i]) {
          const float a = p.n0[i];
          if (a == b) continue;
          if (x >= 1) { c = b;valueOf(p.work, e) = valueOf(p.target, e);continue; }
          done = false;
          const float v = e.sw ? (b > a ? b : a) : e.list ? (s < 0.5f ? a : b) : a + (b - a) * s;   // (a switch: on at the start, off at the end; a choice: half way)
          if (v == c) continue;
          c = v;
          valueOf(p.work, e) = e.def && !e.sw ? atticFromNorm(*e.def, v) : v;
        } else {
          if (c == b) continue;
          if (e.sw || e.list || std::fabs(b - c) < 1e-5f) { c = b;valueOf(p.work, e) = valueOf(p.target, e);continue; }
          c += (b - c) * k;done = false;
          valueOf(p.work, e) = e.def ? atticFromNorm(*e.def, c) : c;
        }
      }
      engine->setValues(p.work);
      settled = done;
    }
    if (morphing && x >= 1) { morphing = false;slow.fill(false);engine->setBlendTime(0); }
  }
  // audio thread, after the `n` frames advance() has counted
  float toward(int lane, float now, float target, int n) const {
    if (!morphing || !slow[size_t(lane)]) return target;
    const double left = std::max(0.0, morphLen - morphPos) + n;
    return now + (target - now) * float(double(n) / left);
  }
  void runEngine(AtticEngine *e, int channels, float (*buf)[Chunk], float (*send)[Chunk], int n) {
    float *io[8], *sd[8];
    for (int c = 0; c < channels; ++c) { std::fill(buf[c], buf[c] + n, 0.f);io[c] = buf[c];sd[c] = send[c]; }
    const uint32_t k = key.load(std::memory_order_relaxed);
    e->setKey(int(k >> 16), uint16_t(k & 0xfff));
    e->setTempo(tempo.load(std::memory_order_relaxed));
    e->process(io, n, sd);
    for (int c = 0; c < channels; ++c) for (int f = 0; f < n; ++f) { if (!std::isfinite(buf[c][f])) buf[c][f] = 0; if (!std::isfinite(send[c][f])) send[c][f] = 0; }
  }
  void report() {
    if (!reportMutex.try_lock()) return;
    repChannels = engineChannels;repMeter = std::max(peak, repMeter);
    for (int c = 0; c < SpeakerChannels; ++c) { repOut[size_t(c)] = std::max(repOut[size_t(c)], outPeak[size_t(c)]);outPeak[size_t(c)] = 0; }
    const int proc = watchProc.load(std::memory_order_relaxed), kind = watchKind.load(std::memory_order_relaxed);
    const int at = cur && proc >= 0 && size_t(proc) < cur->at.size() ? cur->at[size_t(proc)] : -1;   // (its place in the engine)
    if (engine && at >= 0 && cur->work.chain[size_t(at)].kind == kind) {
      const auto &d = atticKind(kind);
      repProc = proc;
      for (int u = 0; u < std::min(d.units, AtticUnitsMax); ++u)
        for (int j = 0; j < 4; ++j) {
          const int param = watchParam[size_t(j)].load(std::memory_order_relaxed);
          repLive[size_t(u)][size_t(j)] = param >= 0 && param < d.count ? engine->liveValue(at, atticSlot(d, param, u), u) : 0.f;
        }
    } else repProc = -1;
    const int mods = cur ? cur->mods : 0;
    for (int m = 0; m < AtticModsMax; ++m) repMod[size_t(m)] = m < mods && engine ? engine->liveModulator(m) : 0.f;
    reportMutex.unlock();
  }
};

AtticAudio::AtticAudio() : impl(std::make_unique<Impl>()) {}
AtticAudio::~AtticAudio() = default;
void AtticAudio::rest() { enabled.store(false);impl.reset();builtChannels = 2;gateOpen.store(true);gateReport.store(~0ull); }
void AtticAudio::wake() { if (impl) return;impl = std::make_unique<Impl>();impl->recorder.store(recorder); }
void AtticAudio::activate(bool on) {
  if (on && !enabled.load()) impl->restartGain.store(true);
  enabled.store(on, std::memory_order_release);
}
void AtticAudio::restart() { impl->fresh = true; }
void AtticAudio::setKey(int root, uint16_t mask) { impl->key.store(mask ? (uint32_t(((root % 12) + 12) % 12) << 16) | (mask & 0xfff) : 0u, std::memory_order_relaxed); }
void AtticAudio::setTempo(float bpm) { impl->tempo.store(bpm > 0 ? bpm : 0.f, std::memory_order_relaxed); }
void AtticAudio::setRecorder(StudioRecorder *r) { recorder = r;if (impl) impl->recorder.store(r, std::memory_order_release); }
bool AtticAudio::running() const { return impl->sounding.load(std::memory_order_relaxed); }
void AtticAudio::transport(bool playing, float level) {
  impl->playing.store(playing, std::memory_order_relaxed);
  impl->level.store(std::clamp(level, 0.f, 1.f), std::memory_order_relaxed);
}

float AtticAudio::toward(int lane, float now, float target, int frames) const { return impl->toward(lane, now, target, frames); }

void AtticAudio::submit(const AtticState &s, int channels, bool morph) {
  auto &m = *impl;
  m.collect();
  m.hosted = hosted;
  channels = std::clamp(channels, 1, 8);   // (as many as there are speakers: 2, a Bluetooth pair's 4, the OUTBOX's lit ones)
  float seconds = s.morphWhat == AmtRandom ? s.randomMorph : s.morph;
  const bool sounding = running();
  morph = morph && seconds > 0 && sounding;   // (nothing sounding: the new one at once)
  if (!hosted && !m.reverb) m.reverb = std::make_unique<MasterReverb>();   // (built here, never on the audio thread)
  // what the audio has: the last packet's, unless it is still here: then that one is dropped and this one goes from the
  // engine before it (with its MORPH, if it was one)
  if (Packet *was = m.pending.exchange(nullptr, std::memory_order_acq_rel)) {
    if (!morph && was->morph && sounding) { morph = true;seconds = was->seconds; }
    m.fresh |= was->restart;
    delete was;
  } else { m.heard = m.last;m.haveHeard = m.haveLast; }
  const AtticPatch &want = s.patch;
  auto p = std::make_unique<Packet>();
  Shape to;
  to.asked = want;to.channels = channels;to.lane = {{s.level, s.pan, s.delaySend, s.reverbSend}};to.reverb = s.reverb;
  const bool goesOn = m.haveHeard && !m.fresh && channels == m.heard.channels;
  const bool same = goesOn && atticSameShape(m.heard.asked, want);
  const bool glide = !morph || s.pitchGlide;   // (an edit's 15 ms are no glide)
  bool still = glide;                          // the same modules, and none of them would slide a pitch
  if (same && !glide) {
    std::vector<int> mods(want.mods.size());
    for (size_t k = 0; k < mods.size(); ++k) mods[k] = int(k);
    steadyMods(m.heard.asked, want, mods);
    still = true;
    for (size_t k = 0; k < mods.size(); ++k) still &= mods[k] == int(k);
    for (size_t k = 0; still && k < want.chain.size(); ++k) still = steady(m.heard.asked, k, want, k, mods);
  }
  auto sounds = [&](AtticEngine &e, const AtticPatch &q) { for (const auto &x : q.chain) if (auto smp = atticSound(x.source)) e.setSample(x.source, smp); };   // (PLAY's)
  if (same && still && (!morph || m.heard.clean())) {   // ---- the same modules, modulators and wires: their values
    to.all = layOut(m.heard, want);to.at = m.heard.at;to.serial = m.heard.serial;
    p->seconds = morph ? seconds : 0;
  } else if (goesOn && sounding) {   // ---- MORPH (or a change at once, in 200 ms): what they share goes on, the rest comes and goes
    uint32_t idle = 0;
    if (m.idleShape.load(std::memory_order_acquire) == m.heard.serial) {
      idle = m.idleMask.load(std::memory_order_acquire);
      if (m.idleShape.load(std::memory_order_acquire) != m.heard.serial) idle = 0;
    }
    Union u = unite(m.heard, want, idle, true, glide);
    if (circular(u.all)) u = unite(m.heard, want, idle, false, glide);   // (two patches' modulators of modulators, in a circle)
    const float left = m.left.load(std::memory_order_relaxed);
    const bool edit = !morph && left > QuickSeconds;   // (a module added or removed while a MORPH goes on: it is there at once, the rest keeps its time)
    if (!morph) seconds = std::max(QuickSeconds, left);
    std::vector<uint8_t> stays(u.all.chain.size(), 0), seen(m.heard.all.chain.size(), 0);
    for (int k : u.at) stays[size_t(k)] = 1;
    for (int k : m.heard.at) seen[size_t(k)] = 1;
    std::vector<AtticMove> moves;
    for (size_t k = 0; k < u.all.chain.size(); ++k) {
      const int from = u.from.chain[k];
      AtticMove v;
      v.stays = stays[k];v.source = isSource(u.all.chain[k].kind);v.running = from >= 0 && !(idle >> from & 1);
      v.cost = moduleCost(u.all.chain[k], channels);
      if (from >= 0) v.cost = std::max(v.cost, moduleCost(m.heard.all.chain[size_t(from)], channels));
      v.atOnce = edit && (from < 0 || (!v.stays && seen[size_t(from)]));
      moves.push_back(v);
    }
    AtticPatch none;none.wires = u.all.wires;
    const float limit = std::max({hosted ? SeatMorphCost : MorphCost, atticCost(want, channels), atticCost(m.heard.asked, channels)});
    p->fades = atticMorphPlan(moves, atticCost(none, channels), limit, seconds);
    p->engine = std::make_unique<AtticEngine>();
    p->engine->prepare(AtticRate, channels);
    p->engine->setDjLockable(!hosted);
    p->engine->setPatch(u.all, u.from);
    sounds(*p->engine, u.all);
    std::vector<int> seenAs(u.all.chain.size(), -1);
    for (size_t k = 0; k < u.at.size(); ++k) seenAs[size_t(u.at[k])] = int(k);
    p->engine->setPlaces(std::move(seenAs));
    p->joined = true;p->fromShape = m.heard.serial;p->seconds = seconds;
    p->entryFrom = entryPlaces(m.heard.all, u.all, u.from);
    to.all = std::move(u.all);to.at = std::move(u.at);to.serial = ++m.shapeSerial;
    p->target = to.all;p->work = to.all;
    buildEntries(*p);
    const size_t wires = p->entries.size() - to.all.wires.size();
    for (size_t k = 0; k < u.rising.size(); ++k) if (u.rising[k]) { p->n0[wires + k] = p->cur[wires + k] = 0;p->work.wires[k].scale = 0; }
  } else {   // ---- another machine: the first, nothing sounding, other channels, a new ATTIC
    to.all = want;to.serial = ++m.shapeSerial;
    for (size_t k = 0; k < want.chain.size(); ++k) to.at.push_back(int(k));
    p->engine = std::make_unique<AtticEngine>();
    p->engine->prepare(AtticRate, channels);
    p->engine->setDjLockable(!hosted);   // (the Brick Pro's DJ filter locks to a module of ATTIC itself, not of a seat)
    p->engine->setPatch(want);
    sounds(*p->engine, want);
    if (sounding) {   // past its start-up fade, its delays and resonators filled
      std::vector<float> scratch(size_t(channels) * 256);
      float *io[8];
      for (int c = 0; c < channels; ++c) io[c] = scratch.data() + size_t(c) * 256;
      { const uint32_t k = m.key.load(std::memory_order_relaxed); p->engine->setKey(int(k >> 16), uint16_t(k & 0xfff)); }
      p->engine->setTempo(m.tempo.load(std::memory_order_relaxed));
      for (int done = 0; done < int(PrerollSeconds * AtticRate); done += 256) {
        std::fill(scratch.begin(), scratch.end(), 0.f);
        p->engine->process(io, 256);
      }
    }
    p->restart = m.fresh;m.fresh = false;
  }
  if (!p->joined) { p->target = to.all;p->work = to.all;buildEntries(*p); }
  builtChannels = channels;
  p->morph = morph;
  const bool asked = s.morphSerial != m.morphSeen;m.morphSeen = s.morphSerial;   // (a recall or a draw, not an edit meanwhile)
  m.send(std::move(p), std::move(to));
  if (asked) {   // the snapshot's way there, as SNAPSHOTS shows it; a draw, or one there at once, has none
    m.snapSeconds = morph && s.morphWhat == AmtSnapshots ? seconds : 0;
    m.snapSerial = m.packetSerial;m.snapBegan = std::chrono::steady_clock::now();
  }
}

void AtticAudio::watch(int processor) { impl->watchProc.store(processor, std::memory_order_relaxed); }

void AtticAudio::report(AtticState &s) {
  auto &m = *impl;
  m.collect();
  m.land();
  s.morphProgress = -1;
  if (m.snapSeconds > 0) {
    const bool there = int32_t(m.told.load(std::memory_order_acquire) - m.snapSerial) >= 0;   // (else the audio has not taken it up yet)
    const float left = there ? m.left.load(std::memory_order_relaxed) : m.snapSeconds;
    const float age = std::chrono::duration<float>(std::chrono::steady_clock::now() - m.snapBegan).count();
    if (left <= 0 || age > m.snapSeconds + 2) m.snapSeconds = 0;   // (arrived; or the audio is not running)
    else s.morphProgress = std::clamp(1 - left / m.snapSeconds, 0.f, 1.f);
  }
  // what the field watches: the processor shown, its kind's x, y, size and spread
  const int proc = std::clamp(s.selected, 0, std::max(0, int(s.patch.chain.size()) - 1));
  if (!s.patch.chain.empty()) {
    const int kind = s.patch.chain[size_t(proc)].kind;
    if (m.watchKind.load() != kind || m.watchProc.load() != proc) {
      const auto f = atticFieldParams(kind);
      m.watchParam[0].store(f.x);m.watchParam[1].store(f.y);m.watchParam[2].store(f.size);m.watchParam[3].store(f.spread);
      m.watchKind.store(kind);m.watchProc.store(proc);
    }
  }
  std::lock_guard<std::mutex> lock(m.reportMutex);
  s.channels = m.repChannels;
  s.liveProcessor = m.repProc;
  s.live = m.repLive;
  s.modNow = m.repMod;
  s.meter = m.repMeter;m.repMeter = 0;
  for (int k = 0; k < 8; ++k) s.outboxMeter[size_t(k)] = m.repOut[size_t(k)];m.repOut.fill(0.f);
  const auto now = std::chrono::steady_clock::now();
  if (now - m.traced < std::chrono::milliseconds(30)) return;
  m.traced = now;
  s.traceAt = (s.traceAt + 1) % AtticTrace;
  for (int k = 0; k < AtticModsMax; ++k) s.trace[size_t(k)][size_t(s.traceAt)] = s.modNow[size_t(k)];
}

bool AtticAudio::render(float *out, int frames, float *out8) {
  if (out8 && outputs.load(std::memory_order_relaxed) == 0x3) out8 = nullptr;   // (channels 1 and 2 only: the stereo mix is all)
  FlushDenormals ftz;
  auto &m = *impl;
  if (m.restartGain.exchange(false)) { m.gain = 0;m.levelNow = -1; }
  m.adopt();
  const bool playing = m.playing.load(std::memory_order_relaxed) && gateOpen.load(std::memory_order_relaxed);
  const float level = m.level.load(std::memory_order_relaxed);
  const float tail = std::exp(std::log(0.001f) / (TailSeconds * float(AtticRate))), rise = 1.f / (StartSeconds * float(AtticRate)), turnStep = 1.f / (TurnSeconds * float(AtticRate));
  bool any = false;
  m.peak = 0;
  const int gMode = gateMode.load(std::memory_order_relaxed);const float gPace = gatePace.load(std::memory_order_relaxed);
  const uint32_t gSerial = gateSerial.load(std::memory_order_relaxed);const uint16_t gHeld = gateHeld.load(std::memory_order_relaxed);
  float lastGate[AtticPerfLanes] = {1, 1, 1, 1, 1, 1, 1, 1};
  AtticReverb rev = m.revWant;   // (with a MORPH: on their way, but PREDELAY, whose steps would tick)
  for (int f = 0; f < AtticReverbFields; ++f) {
    int &v = atticReverbField(rev, f);
    float &now = m.revNow[size_t(f)];
    now = m.revConfigured && f != 1 ? m.toward(AtlMaster, now, float(v), frames) : float(v);
    v = int(std::lround(now));
  }
  if (m.reverb && (!m.revConfigured || rev != m.revSeen)) {   // the REVERB tab's settings, as GRANOLA gives them
    m.revSeen = rev;m.revConfigured = true;
    MasterSettings ms;
    ms.extra[9] = {{uint8_t(m.revSeen.decay), uint8_t(m.revSeen.low), uint8_t(m.revSeen.high)}};
    ms.reverbSpace = {{uint8_t(m.revSeen.predelay), uint8_t(m.revSeen.width), 20, 75}};
    m.reverb->configure(ms);
  }
  m.tell();
  const float revLevel = m.revNow[5] * .01f;
  const float revKeep = std::exp(-float(Chunk) / (atticReverbTail(m.revSeen) * float(AtticRate)));
  if (hosted) { m.hostFrames = std::min(frames, 512);std::fill(m.hostSend, m.hostSend + m.hostFrames * 2, 0.f); }
  for (int at = 0; at < frames; at += Chunk) {
    const int n = std::min(Chunk, frames - at);
    float *o = out + at * 2;
    float *d8 = out8 ? out8 + at * SpeakerChannels : nullptr;
    std::fill(o, o + n * 2, 0.f);
    if (d8) std::fill(d8, d8 + n * SpeakerChannels, 0.f);
    m.advance(n);
    m.levelNow = m.levelNow < 0 ? level : m.toward(AtlLevel, m.levelNow, level, n);   // OUTPUT
    if (m.next && (m.turn <= 0 || m.gain <= 0)) { if (m.gain <= 0) m.turn = 1; Packet *p = m.next;m.next = nullptr;m.replace(p); }
    const bool idle = !playing && m.gain <= 0;
    int outIdx[SpeakerChannels], outCount = 0;   // the channels it plays on, in order
    { const uint16_t mask = outputs.load(std::memory_order_relaxed); for (int k = 0; k < SpeakerChannels; ++k) if (mask >> k & 1) outIdx[outCount++] = k; }
    if (!outCount) { outIdx[outCount++] = 0; outIdx[outCount++] = 1; }
    // PERFORMANCE's gates: lane k (the k-th channel played) from gf[k] to gt[k] over the block; the whole speaker,
    // the reverb's return on it too
    float gf[AtticPerfLanes], gt[AtticPerfLanes];
    m.gates.control(gMode, gPace, gSerial, gHeld, std::min(outCount, AtticPerfLanes));
    m.gates.step(n, AtticRate, gf, gt);
    auto gl = [&](int lane, int f) { lane %= AtticPerfLanes; return gf[lane] + (gt[lane] - gf[lane]) * float(f + 1) / float(n); };
    for (int k = 0; k < AtticPerfLanes; ++k) lastGate[k] = gt[k];
    float rin[2 * Chunk] = {};                       // the REVERB's input (stereo, the sends folded as the channels are)
    std::array<float, 8> sent{};                     // each channel's send this block
    const int C = m.engine ? m.engineChannels : 2;
    if (!m.engine || idle) {
      if (!m.reverb || m.revRing <= 0) continue;     // (STOPped: the reverb rings on until its tail is gone)
    } else {
    any = true;
    m.runEngine(m.engine, C, m.buf, m.sendBuf, n);
    const float fold = C > 2 ? std::min(1.f, Fold8 * std::sqrt(8.f / float(C))) : 1.f;
    for (int f = 0; f < n; ++f) {
      // PLAY up in 10 ms; STOP down -60 dB over four seconds (the tails ring), then rest
      if (playing) m.gain = std::min(1.f, m.gain + rise);
      else { m.gain *= tail;if (m.gain < 1e-4f) m.gain = 0; }
      m.turn = m.next ? std::max(0.f, m.turn - turnStep) : std::min(1.f, m.turn + turnStep);
      const float g = m.gain * m.levelNow * m.turn;
      for (int c = 0; c < C; ++c) {
        const float x = m.buf[c][f] * g * gl(c % outCount, f);
        if (C == 1) { o[f * 2] += x; o[f * 2 + 1] += x; }
        else o[f * 2 + (c & 1)] += x * fold;
        if (d8) d8[f * SpeakerChannels + outIdx[c % outCount]] += x;
        // its send, likewise: folded into the reverb's two sides (a seat's: kept for PARLIAMENT's reverb)
        const float y = m.sendBuf[c][f] * g;
        if (y == 0) continue;
        sent[size_t(c)] += std::fabs(y);
        if (C == 1) { rin[f * 2] += y; rin[f * 2 + 1] += y; } else rin[f * 2 + (c & 1)] += y * fold;
      }
    }
    }
    // ---- the master REVERB: one, its return shared out to where it was sent
    if (hosted) {
      for (int f = 0; f < n && at + f < m.hostFrames; ++f) { m.hostSend[(at + f) * 2] = rin[f * 2];m.hostSend[(at + f) * 2 + 1] = rin[f * 2 + 1]; }
    } else if (m.reverb) {
      bool fed = false;
      for (int c = 0; c < 8; ++c) { m.held[size_t(c)] = std::max(sent[size_t(c)], m.held[size_t(c)] * revKeep);fed |= sent[size_t(c)] > 1e-5f * float(n); }
      if (fed) m.revRing = long((masterReverbSeconds(m.revSeen.decay) * 1.7f + 1) * AtticRate);   // (heard: -100 dB and up)
      else m.revRing -= n;
      // each channel's share of its side's return (a side with nothing held takes the other side's shares)
      std::array<float, 8> to{};
      float side[2] = {};
      for (int c = 0; c < C; ++c) side[C == 1 ? 0 : c & 1] += m.held[size_t(c)];
      for (int c = 0; c < C; ++c) {
        const int s = C == 1 ? 0 : c & 1;
        to[size_t(c)] = side[s] > 1e-9f ? m.held[size_t(c)] / side[s] : 0.f;
      }
      float ret[2 * Chunk];
      for (int f = 0; f < n; ++f) {
        float l = 0, r = 0;
        m.reverb->process(rin[f * 2] * .7f, rin[f * 2 + 1] * .7f, l, r);
        ret[f * 2] = std::isfinite(l) ? l * revLevel : 0.f;ret[f * 2 + 1] = std::isfinite(r) ? r * revLevel : 0.f;
        // (gated as its speakers are: stereo, lane 0 left and 1 right; with more, each side as its lanes are on average)
        float gL = gl(0, f), gR = gl(outCount > 1 ? 1 : 0, f);
        if (d8 && outCount > 2) {
          gL = gR = 0; int nL = 0, nR = 0;
          for (int k = 0; k < outCount; ++k) { if (k & 1) { gR += gl(k, f); ++nR; } else { gL += gl(k, f); ++nL; } }
          gL /= float(std::max(1, nL)); gR /= float(std::max(1, nR));
        }
        o[f * 2] += ret[f * 2] * gL;o[f * 2 + 1] += ret[f * 2 + 1] * gR;
      }
      if (m.revRing > 0) any = true;
      if (d8)   // (a side nothing was sent from: the reverb's WIDTH spills into it; that part goes with the other side's)
        for (int c = 0; c < C; ++c) {
          const int s = C == 1 ? 0 : c & 1;
          const bool spill = C > 1 && side[1 - s] <= 1e-9f;
          const float from = m.share[size_t(c)], want = to[size_t(c)];
          m.share[size_t(c)] = want;
          for (int f = 0; f < n; ++f) {
            const float q = from + (want - from) * float(f + 1) / float(n);
            const float w = C == 1 ? 0.5f * (ret[f * 2] + ret[f * 2 + 1]) : ret[f * 2 + s] + (spill ? ret[f * 2 + 1 - s] : 0.f);
            d8[f * SpeakerChannels + outIdx[c % outCount]] += w * q * gl(c % outCount, f);
          }
        }
    }
    // the limiter: peaks above -1 dBFS pull the gain down at once, it recovers over ~200 ms (below it, nothing changes)
    for (int f = 0; f < n; ++f) {
      const float pk = std::max(std::fabs(o[f * 2]), std::fabs(o[f * 2 + 1]));
      const float need = pk * m.limitGain > .89f ? .89f / pk : 1.f;
      if (need < m.limitGain) m.limitGain = need; else m.limitGain += (1 - m.limitGain) * .00012f;
      for (int c = 0; c < 2; ++c) { const float y = o[f * 2 + c] * m.limitGain; o[f * 2 + c] = std::isfinite(y) ? std::clamp(y, -.98f, .98f) : 0.f; }
      m.peak = std::max(m.peak, std::max(std::fabs(o[f * 2]), std::fabs(o[f * 2 + 1])));
    }
    if (d8)
      for (int c = 0; c < SpeakerChannels; ++c) {
        float &gc = m.outGain[size_t(c)];
        for (int f = 0; f < n; ++f) {
          float &x = d8[f * SpeakerChannels + c];const float a = std::fabs(x);
          const float need = a * gc > .89f ? .89f / a : 1.f;
          if (need < gc) gc = need; else gc += (1 - gc) * .00012f;
          x = std::isfinite(x) ? std::clamp(x * gc, -.98f, .98f) : 0.f;
          m.outPeak[size_t(c)] = std::max(m.outPeak[size_t(c)], std::fabs(x));
        }
      }
  }
  m.sounding.store(any, std::memory_order_relaxed);
  { uint64_t r = 0; for (int k = 0; k < AtticPerfLanes; ++k) r |= uint64_t(std::lround(std::clamp(lastGate[k], 0.f, 1.f) * 255.f)) << (8 * k); gateReport.store(r, std::memory_order_relaxed); }
  if (any) m.report();
  if (auto *rec = m.recorder.load(std::memory_order_acquire)) {
    const float *stems[StudioStemSlots]{};
    rec->block(out, frames, stems, playing);
  }
  return out8 != nullptr;
}

void AtticRackAudio::tracks(float (*lanes)[512], int frames) {
  for (int t = 0; t < AtticRackTracks; ++t) {
    float *lane = lanes[t];
    auto &a = rack[size_t(t)];
    if (!a.active()) { std::fill(lane, lane + frames * 2, 0.f); continue; }
    a.render(lane, frames);
    auto &w = now[size_t(t)];   // (PAN and the sends: with the seat's MORPH)
    w.pan = a.toward(AtticAudio::AtlPan, w.pan, std::clamp(pans[size_t(t)].load(std::memory_order_relaxed), -1.f, 1.f), frames);
    w.delay = a.toward(AtticAudio::AtlDelay, w.delay, delays[size_t(t)].load(std::memory_order_relaxed), frames);
    w.reverb = a.toward(AtticAudio::AtlReverb, w.reverb, reverbs[size_t(t)].load(std::memory_order_relaxed), frames);
    // its seat LEVEL, then PAN (constant power, centre unity)
    const float g = trims[size_t(t)].load(std::memory_order_relaxed), pan = w.pan;
    const float th = (pan + 1) * 0.78539816f, gl = g * std::cos(th) * 1.41421356f, gr = g * std::sin(th) * 1.41421356f;
    if (gl != 1.f || gr != 1.f) for (int i = 0; i < frames; ++i) { lane[2 * i] *= gl; lane[2 * i + 1] *= gr; }
  }
  lastLanes = lanes; lastFrames = frames;
}
void AtticRackAudio::sends(float *delay, float *reverb, int frames) {
  if (!lastLanes) return;
  const int n = std::min(frames, lastFrames);
  for (int t = 0; t < AtticRackTracks; ++t) {
    if (!rack[size_t(t)].active()) continue;
    const float d = now[size_t(t)].delay, r = now[size_t(t)].reverb;
    // its modules' own SENDs (GEN, PLAY) into PARLIAMENT's reverb, with the seat's LEVEL and PAN as its track has them
    int hf = 0;
    if (const float *hs = rack[size_t(t)].hostSends(hf)) {
      const float g = trims[size_t(t)].load(std::memory_order_relaxed), pan = now[size_t(t)].pan;
      const float th = (pan + 1) * 0.78539816f, gl = g * std::cos(th) * 1.41421356f, gr = g * std::sin(th) * 1.41421356f;
      for (int i = 0; i < std::min(n, hf); ++i) { reverb[2 * i] += hs[2 * i] * gl; reverb[2 * i + 1] += hs[2 * i + 1] * gr; }
    }
    if (d <= 0 && r <= 0) continue;
    const float *lane = lastLanes[t];
    for (int i = 0; i < n * 2; ++i) { delay[i] += lane[i] * d; reverb[i] += lane[i] * r; }
  }
}
const float *AtticAudio::hostSends(int &frames) const { frames = impl->hostFrames; return hosted && frames > 0 ? impl->hostSend : nullptr; }

void atticRenderOffline(const AtticState &s, double seconds, std::vector<float> &stereo) {
  AtticAudio a;
  a.submit(s, 2, false);
  a.transport(true, s.level);
  a.activate(true);
  const int total = int(seconds * AtticRate);
  stereo.assign(size_t(total) * 2, 0.f);
  for (int at = 0; at < total; at += 256) a.render(stereo.data() + at * 2, std::min(256, total - at));
}
} // namespace amalthea
