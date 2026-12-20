// SPDX-License-Identifier: GPL-3.0-or-later
// UNIVERSE's recipes and draws (universe.hpp): a recipe read (universe_recipes.inc, universe_seeds.inc) and made a patch,
// and what X, ENTER and the cable gestures do to one. Everything follows its seed.
#include "universe.hpp"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <sstream>
namespace amalthea {
int uniPanelWidth(int kind);
namespace {
struct Recipe { const char *name; int family, seed; const char *text; };
const Recipe recipes[] = {
#include "universe_recipes.inc"
#include "universe_seeds.inc"
#include "universe_idm.inc"   // (new recipes only after the old: sessions and snapshots keep a recipe by its number)
#include "universe_cosmic.inc"
#include "universe_grm.inc"
#include "universe_more.inc"
#include "universe_patches.inc"
#include "universe_exotic.inc"
#include "universe_dry.inc"
};
constexpr int Count = int(sizeof recipes / sizeof *recipes);
std::function<std::string(uint32_t)> soundPicker;

struct Rand {
  uint32_t s; explicit Rand(uint32_t x) : s((x * 2654435761u) ^ 0x5bd1e995u) { if (!s) s = 1; for (int k = 0; k < 4; ++k) next(); }
  uint32_t next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
  float uni() { return float(next() >> 8) / 16777216.f; }
  float in(float a, float b) { return a + (b - a) * uni(); }
  int below(int n) { return n > 0 ? int((next() >> 4) % uint32_t(n)) : 0; }
};
bool playsSound(int kind) { return kind == UkTape || kind == UkGrains; }
bool movable(const UniKindDef &d, int p) { const auto &q = d.p[size_t(p)]; return q.unit != UuWords && q.law != UlStep; }
bool audible(int kind) { const int r = uniKind(kind).role; return r == UrSource || r == UrColour || r == UrSpace || r == UrMix || r == UrOut; }
UniModule make(int kind, Rand &r, const UniLimits &l) {
  UniModule m; m.kind = int16_t(kind); m.seed = r.next() | 1; const auto &d = uniKind(kind);
  for (int k = 0; k < d.params; ++k) {
    const auto &q = d.p[size_t(k)]; float n = uniNorm(q, q.def);
    if (kind != UkOut && kind != UkMixer && kind != UkMatrix && movable(d, k)) { if (q.unit == UuPitch) n = uniNorm(q, q.def + float(r.below(13) - 6) / 12); else if (std::strcmp(q.name, "FINE")) n = std::clamp(n + r.in(-.1f, .1f), 0.f, 1.f); }
    m.v[size_t(k)] = n;
  }
  if (kind == UkVca) m.v[0] = 0; if (kind == UkLpg) m.v[0] = 0; if (kind == UkVco) m.v[4] = 0; if (kind == UkPlate) { m.v[0] = r.in(.2f, .65f); m.v[6] = r.in(.1f, .35f); }   // (a hall only where a recipe asks for one)
  if (playsSound(kind) && l.samples && soundPicker) m.source = soundPicker(m.seed);
  return m;
}
// the input a cable with no jack named goes to, and the output one comes from
int firstIn(const UniKindDef &d, int type) {
  if (type == JtPitch) for (int k = 0; k < d.ins; ++k) if (d.in[size_t(k)].type == JtPitch) return k;
  if (type == JtGate) for (int k = 0; k < d.ins; ++k) if (d.in[size_t(k)].type == JtGate) return k;
  if (type == JtAudio || type == JtCv) { for (int k = 0; k < d.ins; ++k) if (d.in[size_t(k)].type == JtAudio) return k; for (int k = 0; k < d.ins; ++k) if (d.in[size_t(k)].type == JtCv) return k; }
  return d.ins ? 0 : -1;
}
bool stereoOut(const UniKindDef &d) { return d.outs >= 2 && !std::strcmp(d.out[0].name, "LEFT") && !std::strcmp(d.out[1].name, "RIGHT"); }
int inNamed(const UniKindDef &d, const char *n) { for (int k = 0; k < d.ins; ++k) if (!std::strcmp(d.in[size_t(k)].name, n)) return k; return -1; }
bool has(const UniPatch &p, const UniCable &q) { for (auto &c : p.cable) if (c.from == q.from && c.out == q.out && c.to == q.to && c.in == q.in) return true; return false; }
bool join(UniPatch &p, int from, int out, int to, int in, float depth) {
  UniCable q; q.from = int8_t(from); q.out = int8_t(out); q.to = int8_t(to); q.in = int8_t(in); q.depth = depth;
  if (from < 0 || to < 0 || in < 0 || out < 0 || from == to || has(p, q) || int(p.cable.size()) >= UniCablesMax) return false; for (auto &t : p.stick) if (t.mod == to && UniKnob + t.knob == in) return false;   // (the right stick's)
  p.cable.push_back(q); return true;
}
// what is heard from one module to the next: both sides of it where there are two
void chainAudio(UniPatch &p, int from, int to, float depth) {
  const auto &a = uniKind(p.mod[size_t(from)].kind), &b = uniKind(p.mod[size_t(to)].kind); const int l = inNamed(b, "LEFT"), rr = inNamed(b, "RIGHT");
  if (stereoOut(a) && l >= 0 && rr >= 0) { join(p, from, 0, to, l, depth); join(p, from, 1, to, rr, depth); }
  else if (stereoOut(a)) { const int in = firstIn(b, JtAudio); join(p, from, 0, to, in, depth * .75f); join(p, from, 1, to, in, depth * .75f); }
  else join(p, from, 0, to, l >= 0 ? l : firstIn(b, JtAudio), depth);
}

struct Proto { std::string id; std::vector<std::string> kinds; bool maybe = false; std::vector<std::array<std::string, 2>> knobs; };
struct Chain { std::vector<std::string> at; float lo = 1, hi = 1; };
void read(const char *text, std::vector<Proto> &mods, std::vector<Chain> &chains) {
  std::istringstream in(text); std::string w;
  while (in >> w) {
    if (w.find('>') != std::string::npos) {
      Chain c; const size_t star = w.find('*'); if (star != std::string::npos) { const std::string d = w.substr(star + 1); const size_t colon = d.find(':'); c.lo = std::strtof(d.c_str(), nullptr); c.hi = colon == std::string::npos ? c.lo : std::strtof(d.c_str() + colon + 1, nullptr); w.resize(star); }
      size_t b = 0; while (b <= w.size()) { size_t e = w.find('>', b); if (e == std::string::npos) e = w.size(); c.at.push_back(w.substr(b, e - b)); b = e + 1; } chains.push_back(std::move(c)); continue;
    }
    const size_t eq = w.find('='); if (eq == std::string::npos) continue; const bool maybe = w[0] == '?'; const char first = w[maybe ? 1 : 0];
    if (std::islower((unsigned char)first)) { Proto m; m.maybe = maybe; m.id = w.substr(maybe ? 1 : 0, eq - (maybe ? 1 : 0)); std::istringstream k(w.substr(eq + 1)); std::string one; while (std::getline(k, one, '|')) m.kinds.push_back(one); mods.push_back(std::move(m)); }
    else if (!mods.empty()) mods.back().knobs.push_back({w.substr(0, eq), w.substr(eq + 1)});
  }
}
UniPatch grow(int recipe, Rand &r, const UniLimits &l, std::string *why) {
  std::vector<Proto> protos; std::vector<Chain> chains; read(recipes[recipe].text, protos, chains); UniPatch p; p.recipe = recipe; std::vector<int> at(protos.size(), -1);
  for (size_t k = 0; k < protos.size(); ++k) {
    auto &q = protos[k]; if (q.maybe && r.uni() < .5f && !why) continue; const int kind = uniKindOf(q.kinds[size_t(r.below(int(q.kinds.size())))]); if (why) for (auto &s : q.kinds) if (uniKindOf(s) < 0) *why += " kind:" + s; if (kind < 0 || p.mod.size() >= size_t(UniModulesMax - 1)) continue;
    UniModule m = make(kind, r, l); const auto &d = uniKind(kind);
    for (auto &kv : q.knobs) {
      int j = -1; UniKindDef only = d; only.ins = 0; j = uniJackOf(only, kv[0], false); if (j < UniKnob) { if (why && q.kinds.size() == 1) *why += " " + std::string(d.name) + "." + kv[0]; continue; } j -= UniKnob; const auto &u = d.p[size_t(j)]; const size_t c = kv[1].find(':'); const float lo = std::strtof(kv[1].c_str(), nullptr), hi = c == std::string::npos ? lo : std::strtof(kv[1].c_str() + c + 1, nullptr);
      m.v[size_t(j)] = u.law == UlStep ? uniNorm(u, float(int(lo) + r.below(int(hi) - int(lo) + 1))) : r.in(uniNorm(u, lo), uniNorm(u, hi));
    }
    at[k] = int(p.mod.size()); p.mod.push_back(std::move(m));
  }
  const int out = int(p.mod.size()); p.mod.push_back(make(UkOut, r, l));
  for (auto &c : chains) {
    int from = -1, fo = -1; std::string fromJack; const float depth = r.in(c.lo, c.hi);
    for (size_t k = 0; k < c.at.size(); ++k) {
      const size_t dot = c.at[k].find('.'); const std::string id = c.at[k].substr(0, dot), jack = dot == std::string::npos ? "" : c.at[k].substr(dot + 1); int m = -1; bool known = id == "o"; if (id == "o") m = out; for (size_t j = 0; j < protos.size(); ++j) if (protos[j].id == id) { m = at[j]; known = true; }
      if (why && !known) *why += " id:" + id; if (m < 0) continue; const auto &d = uniKind(p.mod[size_t(m)].kind);
      if (from >= 0) {
        const auto &a = uniKind(p.mod[size_t(from)].kind); const int o = fo >= 0 ? fo : 0, type = a.out[size_t(o)].type;
        if (jack.empty() && fromJack.empty() && type == JtAudio && audible(p.mod[size_t(m)].kind)) chainAudio(p, from, m, k + 1 == c.at.size() ? depth : 1);
        else {
          int i = -1; if (!jack.empty()) { if (type == JtCv || type == JtPitch) { UniKindDef only = d; only.ins = 0; const int j = uniJackOf(only, jack, false); const int real = uniJackOf(d, jack, false); i = j >= 0 && !(real >= 0 && real < UniKnob && d.in[size_t(real)].type != JtAudio && d.in[size_t(real)].type != JtCv) ? j : real; } else i = uniJackOf(d, jack, false); if (i < 0 && why) *why += " " + std::string(d.name) + "<" + jack; }
          if (i < 0) i = firstIn(d, type); const float g = k + 1 == c.at.size() ? depth : 1;
          if (jack.empty() && type == JtAudio && fromJack.empty() && stereoOut(a)) { join(p, from, 0, m, i, g * .75f); join(p, from, 1, m, i, g * .75f); } else join(p, from, o, m, i, g);
        }
      }
      from = m; fromJack = k == 0 || k + 1 < c.at.size() ? jack : ""; fo = -1; if (k == 0 && !jack.empty()) { fo = uniJackOf(d, jack, true); if (fo < 0) { if (why) *why += " " + std::string(d.name) + ">" + jack; fo = 0; } } if (k > 0) fromJack.clear();
    }
  }
  { const int there = l.speakers > 2 ? l.speakers : 0; std::vector<UniCable> was; was.swap(p.cable);   // a speaker the recipe names and that is not there: LEFT or RIGHT
    for (auto q : was) { if (q.to == out && q.in >= 2 && q.in < UniKnob && q.in - 2 >= there) q.in = int8_t(q.in & 1); if (!has(p, q)) p.cable.push_back(q); } }
  return p;
}
std::vector<std::pair<int, int>> freeKnobs(const UniPatch &p) {   // knobs nothing moves yet
  std::vector<std::pair<int, int>> o; for (int k = 0; k < int(p.mod.size()); ++k) { const auto &m = p.mod[size_t(k)]; if (m.kind == UkOut || m.kind == UkScope || m.kind == UkConduct || m.kind == UkSeq) continue; const auto &d = uniKind(m.kind); for (int j = 0; j < d.params; ++j) { if (!movable(d, j)) continue; bool taken = false; for (auto &q : p.cable) taken |= q.to == k && q.in == UniKnob + j; for (auto &t : p.stick) taken |= t.mod == k && t.knob == j; if (!taken) o.push_back({k, j}); } } return o;
}
float depthFor(const UniParam &q, Rand &r) { const float s = r.uni() < .3f ? -1.f : 1.f; if (q.unit == UuPitch) return s * r.in(.03f, .3f); if (q.unit == UuBpm) return s * r.in(.03f, .2f); if (!std::strcmp(q.name, "MIX") || !std::strcmp(q.name, "LEVEL") || !std::strcmp(q.name, "FEEDBACK")) return s * r.in(.15f, .4f); return s * r.in(.25f, .8f); }
// does it come to OUTPUT?
std::vector<bool> heard(const UniPatch &p) { std::vector<bool> h(p.mod.size()); for (size_t k = 0; k < p.mod.size(); ++k) h[k] = p.mod[k].kind == UkOut; for (bool more = true; more;) { more = false; for (auto &q : p.cable) if (h[size_t(q.to)] && !h[size_t(q.from)]) h[size_t(q.from)] = more = true; } return h; }
// What is heard and comes back to itself (an echo into the reverb that feeds it): held down, or it only grows.
void calm(UniPatch &p) {
  const int n = int(p.mod.size()); std::vector<uint8_t> on(p.cable.size()); std::vector<int> back(size_t(n), 0); std::vector<int> late;
  auto heardBy = [&](const UniCable &q) { const auto &a = uniKind(p.mod[size_t(q.from)].kind), &b = uniKind(p.mod[size_t(q.to)].kind); return a.out[size_t(q.out)].type == JtAudio && q.in < UniKnob && b.in[size_t(q.in)].type == JtAudio && audible(p.mod[size_t(q.from)].kind) && audible(p.mod[size_t(q.to)].kind); };
  for (int k = 0; k < int(p.cable.size()); ++k) {
    const auto &q = p.cable[size_t(k)]; if (!heardBy(q)) continue;
    std::vector<uint8_t> far(size_t(n), 0); far[size_t(q.to)] = 1;
    for (bool more = true; more;) { more = false; for (int j = 0; j < k; ++j) { const auto &c = p.cable[size_t(j)]; if (on[size_t(j)] && far[size_t(c.from)] && !far[size_t(c.to)]) far[size_t(c.to)] = more = true; } }
    if (far[size_t(q.from)]) { late.push_back(k); ++back[size_t(q.to)]; } else on[size_t(k)] = 1;
  }
  for (int k : late) { auto &q = p.cable[size_t(k)]; const float most = .4f / float(back[size_t(q.to)]); q.depth = std::clamp(q.depth, -most, most); }
}
// A module put into the rack beside another: what is heard above, what moves it below, unless that row is much the longer.
int place(UniPatch &p, UniModule m, int near) {
  int w[2] = {0, 0}, x = 0, centre = 0; for (int k = 0; k < int(p.mod.size()); ++k) { const auto &q = p.mod[size_t(k)]; const int pw = uniPanelWidth(q.kind); if (k == near) centre = w[q.row] + pw / 2; w[q.row] += pw; }
  int row = audible(m.kind) ? 0 : 1; if (w[row] > w[row ^ 1] + 700) row ^= 1; m.row = uint8_t(row); int at = 0; for (int k = 0; k < int(p.mod.size()); ++k) { const auto &q = p.mod[size_t(k)]; if (row == 1 && q.row == 0) { at = k + 1; continue; } if (q.row != row) break; if (q.kind == UkOut) break; const int pw = uniPanelWidth(q.kind); if (x + pw / 2 > centre && near >= 0) break; x += pw; at = k + 1; }
  p.mod.insert(p.mod.begin() + at, std::move(m)); for (auto &q : p.cable) { if (q.from >= at) ++q.from; if (q.to >= at) ++q.to; } for (auto &t : p.stick) if (t.mod >= at) ++t.mod; return at;
}
void erase(UniPatch &p, int k) { p.stick.erase(std::remove_if(p.stick.begin(), p.stick.end(), [&](const UniStick &t) { return t.mod == k; }), p.stick.end()); for (auto &t : p.stick) if (t.mod > k) --t.mod; p.mod.erase(p.mod.begin() + k); p.cable.erase(std::remove_if(p.cable.begin(), p.cable.end(), [&](const UniCable &q) { return q.from == k || q.to == k; }), p.cable.end()); for (auto &q : p.cable) { if (q.from > k) --q.from; if (q.to > k) --q.to; } }
void bridge(UniPatch &p, int k) {   // what went into it goes where it went
  std::vector<UniCable> in, out; for (auto &q : p.cable) { if (q.to == k && q.in < UniKnob && uniKind(p.mod[size_t(k)].kind).in[size_t(q.in)].type == JtAudio && uniKind(p.mod[size_t(q.from)].kind).out[size_t(q.out)].type == JtAudio) in.push_back(q); if (q.from == k && uniKind(p.mod[size_t(k)].kind).out[size_t(q.out)].type == JtAudio && q.in < UniKnob) out.push_back(q); }
  for (size_t a = 0; a < in.size() && a < 4; ++a) for (size_t b = 0; b < out.size(); ++b) { if (in.size() > 1 && out.size() > 1 && (a & 1) != (b & 1)) continue; join(p, in[a].from, in[a].out, out[b].to, out[b].in, in[a].depth * out[b].depth); }
}
const int moverKinds[] = {UkLfo, UkPhases, UkWalk, UkRandom, UkAttract, UkConduct, UkFunction, UkWalk};
bool freeCable(UniPatch &p, Rand &r, const UniLimits &l, UniCable *placed, bool modules = true) {
  auto done = [&] { if (placed) *placed = p.cable.back(); return true; };
  for (int go = 0; go < 24; ++go) {
    const float u = r.uni(); const auto knobs = freeKnobs(p); std::vector<int> movers, sounds; const auto h = heard(p); for (int k = 0; k < int(p.mod.size()); ++k) { const int role = uniKind(p.mod[size_t(k)].kind).role, kd = p.mod[size_t(k)].kind; if (role == UrMod || kd == UkAttract || kd == UkTuring || kd == UkMarbles) movers.push_back(k); if (role == UrSource && kd != UkAttract) sounds.push_back(k); }
    std::vector<std::pair<int, int>> good; for (auto &q : knobs) if (h[size_t(q.first)]) good.push_back(q);
    if (u < .62f && !movers.empty() && !good.empty()) { const auto to = good[size_t(r.below(int(good.size())))]; const int from = movers[size_t(r.below(int(movers.size())))]; const auto &d = uniKind(p.mod[size_t(from)].kind); int o = r.below(d.outs); for (int t = 0; t < 6 && d.out[size_t(o)].type == JtGate; ++t) o = r.below(d.outs); if (d.out[size_t(o)].type == JtGate) continue; if (join(p, from, o, to.first, UniKnob + to.second, depthFor(uniKind(p.mod[size_t(to.first)].kind).p[size_t(to.second)], r))) return done(); }
    else if (modules && u < .86f && !good.empty() && int(p.mod.size()) < UniModulesMax) { const int kind = moverKinds[r.below(8)]; if (uniPatchCost(p) + uniCost(kind) > l.cost) continue; auto to = good[size_t(r.below(int(good.size())))]; auto m = make(kind, r, l); if (kind == UkFunction) m.v[3] = 1; const int at = place(p, std::move(m), to.first); if (at <= to.first) ++to.first; if (join(p, at, kind == UkAttract || kind == UkPhases || kind == UkConduct ? r.below(3) : 0, to.first, UniKnob + to.second, depthFor(uniKind(p.mod[size_t(to.first)].kind).p[size_t(to.second)], r))) return done(); }
    else if (u < .95f && sounds.size() > 1) { const int from = sounds[size_t(r.below(int(sounds.size())))], to = sounds[size_t(r.below(int(sounds.size())))]; const auto &d = uniKind(p.mod[size_t(to)].kind); int in = -1; for (int k = 0; k < d.ins; ++k) if (d.in[size_t(k)].type == JtAudio) in = k; if (from != to && in >= 0 && uniKind(p.mod[size_t(from)].kind).out[0].type == JtAudio && join(p, from, 0, to, in, r.in(.15f, .6f))) return done(); }
    else { std::vector<int> sp; for (int k = 0; k < int(p.mod.size()); ++k) if (uniKind(p.mod[size_t(k)].kind).role == UrSpace) sp.push_back(k); if (sp.empty()) continue; const int from = sp[size_t(r.below(int(sp.size())))], to = r.below(int(p.mod.size())); if (uniKind(p.mod[size_t(to)].kind).role == UrColour && join(p, from, 0, to, firstIn(uniKind(p.mod[size_t(to)].kind), JtAudio), r.in(.08f, .25f))) return done(); }
  }
  return false;
}
void trim(UniPatch &p);
// Another recipe's system put into the rack: what it says goes where this one's goes, and the extra cables that follow
// may join the two anywhere.
void graft(UniPatch &p, int recipe, Rand &r, const UniLimits &l) {
  int other = r.below(Count); for (int t = 0; t < 40 && (other == recipe || (r.uni() < .6f && recipes[other].family != recipes[recipe].family)); ++t) other = r.below(Count);
  UniPatch q = grow(other, r, l, nullptr); trim(q); if (p.mod.size() + q.mod.size() > size_t(UniModulesMax - 1) || uniPatchCost(p) + uniPatchCost(q) > l.cost * .92f) return;
  const int base = int(p.mod.size()); int out = -1, to = -1, theirs = -1; for (int k = 0; k < base; ++k) { if (p.mod[size_t(k)].kind == UkOut) out = k; else if (uniKind(p.mod[size_t(k)].kind).role == UrSpace && r.uni() < .15f) to = k; } for (int k = 0; k < int(q.mod.size()); ++k) if (q.mod[size_t(k)].kind == UkOut) theirs = k; if (out < 0 || theirs < 0) return; if (to < 0) to = out; const float g = r.in(.4f, .9f);
  for (auto &m : q.mod) p.mod.push_back(m); for (auto c : q.cable) { if (c.to == theirs) { if (c.in >= UniKnob) continue; const auto &d = uniKind(p.mod[size_t(to)].kind); const int rr = inNamed(d, "RIGHT"); join(p, base + c.from, c.out, to, c.in == 1 && rr >= 0 ? rr : firstIn(d, JtAudio), c.depth * g); } else join(p, base + c.from, c.out, base + c.to, c.in, c.depth); }
  erase(p, base + theirs);
}
int soundsIn(const UniPatch &p) { int n = 0; for (auto &m : p.mod) n += uniKind(m.kind).role == UrSource && m.kind != UkAttract; return n; }
void fit(UniPatch &p, const UniLimits &l) {   // lighter until it fits: the dearest thing the sound can do without, then a source
  for (int go = 0; go < 16 && uniPatchCost(p) > l.cost; ++go) {
    int worst = -1; float dear = 0; const int sounds = soundsIn(p); for (int k = 0; k < int(p.mod.size()); ++k) { const auto &d = uniKind(p.mod[size_t(k)].kind); float c = uniCost(p.mod[size_t(k)].kind); if (d.role == UrOut || (d.role == UrSource && sounds < 2)) continue; if (d.role == UrSource) c *= .6f; if (c > dear) { dear = c; worst = k; } }
    if (worst < 0) break; uniRemove(p, worst);
  }
}
void trim(UniPatch &p) {   // (what leads nowhere goes)
  for (bool more = true; more;) { more = false; const auto h = heard(p); for (int k = int(p.mod.size()) - 1; k >= 0; --k) if (!h[size_t(k)] && p.mod[size_t(k)].kind != UkScope) { erase(p, k); more = true; break; } }
}
} // namespace

const char *uniFamilyName(int f) { static const char *n[] = {"ABYSS", "DRONE", "ACOUSMATIC", "CONCRETE", "ELEKTRONIK", "LABORATORY", "RITUAL", "MACHINE", "COSMOS", "ORGANISM", "FIELD", "IDM"}; return n[std::clamp(f, 0, UniFamilies - 1)]; }
int uniRecipes() { return Count; }
const char *uniRecipeName(int k) { return k >= 0 && k < Count ? recipes[k].name : ""; }
int uniRecipeFamily(int k) { return k >= 0 && k < Count ? recipes[k].family : 0; }
int uniRecipeSeed(int k) { return k >= 0 && k < Count ? recipes[k].seed : 0; }
void uniSoundPicker(std::function<std::string(uint32_t)> f) { soundPicker = std::move(f); }
std::string uniRecipeCheck(int k) { Rand r(1); std::string why; grow(k, r, UniLimits{}, &why); return why; }

namespace {
// Something heard sent to one speaker as well: what has the fewest of its own so far, both sides of it to two.
float bareOf(int kind);
bool toSpeaker(UniPatch &p, int speaker, Rand &r) {
  const auto h = heard(p); int out = -1; for (int k = 0; k < int(p.mod.size()); ++k) if (p.mod[size_t(k)].kind == UkOut) out = k; if (out < 0) return false;
  bool shaped = false; for (int k = 0; k < int(p.mod.size()); ++k) { const int role = uniKind(p.mod[size_t(k)].kind).role; shaped |= h[size_t(k)] && (role == UrColour || role == UrSpace); }   // (a bare tone only where there is nothing else)
  std::vector<int> can; int least = 99; for (int k = 0; k < int(p.mod.size()); ++k) { const int kd = p.mod[size_t(k)].kind, role = uniKind(kd).role; if (k == out || !h[size_t(k)] || kd == UkAttract || (shaped && bareOf(kd) > .5f) || (role != UrSource && role != UrColour && role != UrSpace && kd != UkPan && kd != UkVca) || !uniKind(kd).outs || uniKind(kd).out[0].type != JtAudio) continue; int has = 0; bool fed = role == UrSource; for (auto &q : p.cable) { has += q.from == k && q.to == out && q.in >= 2 && q.in < UniKnob; fed |= q.to == k && q.in < UniKnob; } if (!fed) continue; if (has < least) { least = has; can.clear(); } if (has == least) can.push_back(k); }
  if (can.empty()) return false; const int k = can[size_t(r.below(int(can.size())))]; return join(p, k, stereoOut(uniKind(p.mod[size_t(k)].kind)) && (speaker & 1) ? 1 : 0, out, 2 + speaker, r.in(.45f, .9f));
}
}
UniPatch uniDraw(int &recipe, uint32_t seed, const UniLimits &l) {
  Rand r(seed); if (recipe < 0 || recipe >= Count) recipe = r.below(Count); UniPatch p = grow(recipe, r, l, nullptr); trim(p);
  bool space = false; for (auto &m : p.mod) space |= uniKind(m.kind).role == UrSpace;
  if (!space && p.mod.size() < size_t(UniModulesMax) && r.uni() < .12f) {   // now and then a room to stand in, a small one
    const int out = int(p.mod.size()) - 1; std::vector<UniCable> was; for (auto &q : p.cable) if (q.to == out) was.push_back(q); p.cable.erase(std::remove_if(p.cable.begin(), p.cable.end(), [&](const UniCable &q) { return q.to == out && q.in < 2; }), p.cable.end()); { static const int rooms[] = {UkChamber, UkSpring, UkEcho, UkPlate}; auto m = make(rooms[r.below(4)], r, l); const auto &d = uniKind(m.kind); for (int j = 0; j < d.params; ++j) { if (!std::strcmp(d.p[size_t(j)].name, "MIX")) m.v[size_t(j)] = r.in(.08f, .25f); if (!std::strcmp(d.p[size_t(j)].name, "DECAY")) m.v[size_t(j)] = r.in(.1f, .45f); if (m.kind == UkPlate && j == 1) m.v[size_t(j)] = r.in(.05f, .35f); } p.mod.push_back(std::move(m)); } const int s = out + 1; for (auto q : was) join(p, q.from, q.out, s, uniKind(p.mod[size_t(s)].kind).in[1].type == JtAudio && uniKind(p.mod[size_t(s)].kind).ins > 1 ? q.in & 1 : 0, q.in < 2 ? q.depth : q.depth * .6f);   /* (what has a loudspeaker of its own stays there, and feeds the room too) */ join(p, s, 0, out, 0, 1); join(p, s, 1, out, 1, 1);
  }
  fit(p, l); if (r.uni() < (l.cost > .4f ? .5f : .25f)) graft(p, recipe, r, l); int extra = 2 + r.below(2 + int(p.mod.size()) / 4); while (extra-- > 0 && freeCable(p, r, l, nullptr)) {} trim(p); calm(p); uniCheck(p); uniArrange(p); p.recipe = recipe; p.plan = seed; p.evolve = r.in(.4f, .8f);
  for (size_t k = 0; k < p.mod.size(); ++k) { p.mod[k].part = int8_t(k); p.mod[k].uid = 0; }
  if (l.speakers > 2) { Rand q(seed ^ 0x5bd1e995u); for (int k = 0; k < std::min(l.speakers, UniSpeakers); ++k) if (q.uni() < .7f) toSpeaker(p, k, q); }
  return p;
}
namespace {
// a VCA or a gate nothing opens any more stays open
void openGates(UniPatch &p) { for (int j = 0; j < int(p.mod.size()); ++j) { auto &m = p.mod[size_t(j)]; if (m.kind != UkVca && m.kind != UkLpg) continue; bool cv = false; for (auto &q : p.cable) cv |= q.to == j && (m.kind == UkVca ? q.in == 1 || q.in == UniKnob : q.in >= 1); if (!cv && m.v[0] < .5f) m.v[0] = .7f; } }
bool cableAdd(UniPatch &p, uint32_t seed, const UniLimits &l, UniCable &placed, bool light, std::vector<UniCable> *moved);
// Some of the cables go elsewhere: as many as there were, the modules as they are, and what was heard is still heard.
void recable(UniPatch &p, Rand &r, const UniLimits &l) {
  const UniPatch was = p; const int n = int(p.cable.size()); if (!n) return; const int most = std::clamp(n / 4, 1, 5); int left = 1 + r.below(most);
  auto sources = [](const UniPatch &q) { const auto h = heard(q); int c = 0; for (size_t k = 0; k < q.mod.size(); ++k) c += h[k] && uniKind(q.mod[k].kind).role == UrSource; return c; };
  for (int go = 0; go < 60 && left > 0; ++go) {
    UniPatch q = p; const int k = r.below(n); const UniCable c = q.cable[size_t(k)]; if (!has(was, c)) continue;   // (one that has moved already stays)
    q.cable.erase(q.cable.begin() + k); bool ok = false;
    if (c.in >= UniKnob && r.uni() < .6f) {   // what moves a knob moves another one
      const auto h = heard(q); std::vector<std::pair<int, int>> to; for (auto &x : freeKnobs(q)) if (x.first != c.from && h[size_t(x.first)]) to.push_back(x);
      if (!to.empty()) { const auto x = to[size_t(r.below(int(to.size())))]; ok = join(q, c.from, c.out, x.first, UniKnob + x.second, depthFor(uniKind(q.mod[size_t(x.first)].kind).p[size_t(x.second)], r)); }
    } else { UniCable placed; ok = cableAdd(q, r.next(), l, placed, true, nullptr); }
    if (!ok || has(was, q.cable.back())) continue;
    openGates(q); if (sources(q) < sources(p) || uniVoices(q) < uniVoices(p)) continue; p = std::move(q); --left;
  }
}
}
namespace {
// as its recipe drew it: the same modules and cables, whatever their numbers and samples
bool asDrawn(const UniPatch &a, const UniPatch &b) {
  if (a.mod.size() != b.mod.size()) return false; for (size_t k = 0; k < a.mod.size(); ++k) if (a.mod[k].kind != b.mod[k].kind) return false;
  auto room = [](const UniPatch &p) { std::vector<UniCable> o; for (auto &q : p.cable) if (p.mod[size_t(q.to)].kind != UkOut || q.in < 2 || q.in >= UniKnob) o.push_back(q); return o; };   // (the speakers there were may not be those there are)
  const auto i = room(a), j = room(b); if (i.size() != j.size()) return false; for (size_t k = 0; k < i.size(); ++k) { const auto &x = i[k], &y = j[k]; if (x.from != y.from || x.out != y.out || x.to != y.to || x.in != y.in) return false; }
  return true;
}
}
UniPatch uniVary(const UniPatch &was, uint32_t seed, const UniLimits &l) {
  Rand r(seed); int recipe = was.recipe; UniPatch whole = uniDraw(recipe, was.plan, l);
  if (!asDrawn(was, whole)) {   // (a rack worked by hand: its modules stay, the knobs go elsewhere, and about every other time some cables too)
    const int voices = uniVoices(was); UniPatch p = was; for (int go = 0; go < 12; ++go) { p = was; for (auto &m : p.mod) { if (m.kind == UkOut) continue; const auto &d = uniKind(m.kind); for (int k = 0; k < d.params; ++k) if (movable(d, k) && r.uni() < .6f) m.v[size_t(k)] = std::clamp(m.v[size_t(k)] + (d.p[size_t(k)].unit == UuPitch ? float(r.below(15) - 7) / 120 : r.in(-.25f, .25f)), 0.f, 1.f); } for (auto &q : p.cable) if (q.in >= UniKnob) q.depth = std::clamp(q.depth * r.in(.6f, 1.5f), -1.f, 1.f); if (uniVoices(p) >= voices) break; if (go == 11) p = was; }
    if (r.uni() < .55f) recable(p, r, l); uniStickTidy(p); return p;
  }
  UniPatch p = uniDraw(recipe, r.next(), l); p.evolve = was.evolve; std::vector<bool> used(was.mod.size()); const float a = r.in(.35f, .85f);
  for (auto &m : p.mod) for (size_t k = 0; k < was.mod.size(); ++k) if (!used[k] && was.mod[k].kind == m.kind) { const auto &o = was.mod[k]; used[k] = true; for (auto t : was.stick) if (t.mod == int(k)) { t.mod = int8_t(&m - p.mod.data()); p.stick.push_back(t); } m.uid = o.uid; m.seed = o.seed; if (r.uni() < .6f) m.source = o.source; else m.uid = playsSound(m.kind) ? 0 : m.uid; const auto &d = uniKind(m.kind); for (int j = 0; j < d.params; ++j) m.v[size_t(j)] = movable(d, j) ? o.v[size_t(j)] + (m.v[size_t(j)] - o.v[size_t(j)]) * a : r.uni() < .5f ? o.v[size_t(j)] : m.v[size_t(j)]; break; }
  if (!p.stick.empty()) p.stickTurn = was.stickTurn; uniStickTidy(p); return p;
}
// VARIATION: some knobs of about a third of the modules, a little. The modules, the cables and how far they reach, the
// switches and the sounds stay, and no voice that was heard goes.
UniPatch uniNudge(const UniPatch &was, uint32_t seed) {
  const int voices = uniVoices(was);
  for (uint32_t go = 0; go < 16; ++go) {
    Rand r(seed + go * 7919); UniPatch p = was; std::vector<int> can;
    for (int k = 0; k < int(p.mod.size()); ++k) { const auto &d = uniKind(p.mod[size_t(k)].kind); bool any = false; for (int j = 0; j < d.params; ++j) any |= movable(d, j); if (any && p.mod[size_t(k)].kind != UkOut) can.push_back(k); }
    if (can.empty()) return was;
    bool moved = false; const int modules = std::min(int(can.size()), std::max(2, int(std::lround(float(can.size()) * r.in(.25f, .5f)))));
    for (int n = 0; n < modules; ++n) {
      const int at = r.below(int(can.size())); auto &m = p.mod[size_t(can[size_t(at)])]; can.erase(can.begin() + at);
      const auto &d = uniKind(m.kind); std::vector<int> knob; for (int j = 0; j < d.params; ++j) if (movable(d, j)) knob.push_back(j);
      for (int left = 1 + r.below(3); left > 0 && !knob.empty(); --left) {
        const int w = r.below(int(knob.size())), j = knob[size_t(w)]; knob.erase(knob.begin() + w); const auto &u = d.p[size_t(j)]; float &v = m.v[size_t(j)]; const float old = v;
        float by = r.in(.05f, .16f); if (r.uni() < .5f) by = -by; if (v + by < 0 || v + by > 1) by = -by;   // (at the end of its travel: the other way)
        if (u.unit == UuPitch) { float semis = float(1 + r.below(5)); if (by < 0) semis = -semis; v = std::clamp(uniNorm(u, uniValue(u, v) + semis / 12), 0.f, 1.f); } else v = std::clamp(v + by, 0.f, 1.f);
        moved |= v != old;
      }
    }
    if (moved && uniVoices(p) >= voices) return p;
  }
  return was;
}
// ---- the right stick
void uniStickTidy(UniPatch &p) {
  std::vector<UniStick> keep;
  for (auto &t : p.stick) {
    if (t.mod < 0 || t.mod >= int(p.mod.size()) || int(keep.size()) >= UniStickMost) continue; const auto &d = uniKind(p.mod[size_t(t.mod)].kind);
    if (t.knob < 0 || t.knob >= d.params || !movable(d, t.knob)) continue; bool taken = false;
    for (auto &q : p.cable) taken |= q.to == t.mod && q.in == UniKnob + t.knob; for (auto &o : keep) taken |= o.mod == t.mod && o.knob == t.knob; if (!taken) keep.push_back(t);
  }
  p.stick = std::move(keep); if (p.stick.empty()) p.stickTurn = 0;
}
bool uniStickTo(UniPatch &p, float turn) {
  turn = std::clamp(turn, -1.f, 1.f); if (p.stick.empty() || turn == p.stickTurn) return false;
  for (auto &t : p.stick) { if (t.mod < 0 || t.mod >= int(p.mod.size())) continue; float &v = p.mod[size_t(t.mod)].v[size_t(t.knob)]; if (v != t.last) t.base = v - p.stickTurn * t.depth; v = t.last = std::clamp(t.base + turn * t.depth, 0.f, 1.f); }
  p.stickTurn = turn; return true;
}
// What it may move: knobs no cable goes into, of the modules that are heard or move what is. Never a switch or a stepped
// one, a level, a feedback or a fader of a mixer. And at neither end of its turn is a voice gone that was heard.
int uniStickDraw(UniPatch &p, uint32_t seed) {
  p.stick.clear(); p.stickTurn = 0; Rand r(seed); const auto h = heard(p); struct Free { int mod, knob; float depth; }; std::vector<Free> can;
  for (auto &f : freeKnobs(p)) {
    const auto &m = p.mod[size_t(f.first)]; const auto &u = uniKind(m.kind).p[size_t(f.second)]; const std::string name = u.name;
    if (!h[size_t(f.first)] || !movable(uniKind(m.kind), f.second) || m.kind == UkOut || m.kind == UkVca || m.kind == UkMatrix || m.kind == UkScope || ((m.kind == UkMixer || m.kind == UkStereo) && name.size() == 1)) continue;
    if (name.rfind("LEVEL", 0) == 0 || name == "MASTER" || name == "FEEDBACK" || name == "SUSTAIN" || name == "GAIN") continue;
    can.push_back({f.first, f.second, u.unit == UuPitch ? r.in(2, 19) / 12 / (u.hi - u.lo) : u.unit == UuBpm ? r.in(.06f, .2f) : name == "FINE" ? r.in(.05f, .2f) : r.in(.25f, .6f)});
  }
  for (size_t k = can.size(); k > 1; --k) std::swap(can[k - 1], can[size_t(r.below(int(k)))]);
  const int most = UniStickLeast + r.below(UniStickMost - UniStickLeast + 1), voices = uniVoices(p);
  auto sounds = [&] { for (float end : {-1.f, 1.f}) { UniPatch q = p; uniStickTo(q, end); if (uniVoices(q) < voices) return false; } return true; };
  for (auto &f : can) {
    if (int(p.stick.size()) >= most) break; const float v = p.mod[size_t(f.mod)].v[size_t(f.knob)];
    p.stick.push_back({int8_t(f.mod), int8_t(f.knob), v, r.uni() < .5f ? f.depth : -f.depth, v}); if (sounds()) continue;
    p.stick.back().depth *= -1; if (!sounds()) p.stick.pop_back();
  }
  int up = 0; for (auto &t : p.stick) up += t.depth > 0; const int n = int(p.stick.size());
  if (n > 1 && (up == 0 || up == n)) for (auto &t : p.stick) { t.depth *= -1; if (sounds()) break; t.depth *= -1; }   // (never all the same way)
  return n;
}
static void drawModule(UniPatch &p, int k, uint32_t seed) {
  if (k < 0 || k >= int(p.mod.size())) return; Rand r(seed); auto &m = p.mod[size_t(k)]; const auto &d = uniKind(m.kind); int recipe = p.recipe; UniLimits any; any.cost = 9; const UniPatch q = uniDraw(recipe, r.next(), any); const UniModule *like = nullptr; for (auto &o : q.mod) if (o.kind == m.kind) like = &o;
  for (int j = 0; j < d.params; ++j) { const auto &u = d.p[size_t(j)]; if (m.kind == UkOut && j != 1) continue; float x = like && r.uni() < .6f ? like->v[size_t(j)] : u.law == UlStep ? uniNorm(u, u.lo + float(r.below(int(u.hi - u.lo) + 1))) : r.in(.04f, .96f); if (u.unit == UuPitch) x = uniNorm(u, float(r.below(49) - 36) / 12); if (!std::strcmp(u.name, "FINE")) x = r.in(.42f, .58f); if (!std::strcmp(u.name, "LEVEL") || !std::strcmp(u.name, "MASTER")) x = r.in(.55f, .9f); if (!std::strcmp(u.name, "MIX")) x = r.in(.2f, .85f); m.v[size_t(j)] = x; }
  if (m.kind == UkVca && r.uni() < .7f) m.v[0] = 0; if (m.kind == UkForm) m.v[6] = r.uni() < .3f ? .5f : 0;   /* (a draw never ends in silence for good) */ for (auto &c : p.cable) if (c.to == k && c.in >= UniKnob) c.depth = depthFor(d.p[size_t(c.in - UniKnob)], r); if (playsSound(m.kind) && soundPicker && r.uni() < .6f) { m.source = soundPicker(r.next()); m.uid = 0; }
}
void uniDrawModule(UniPatch &p, int k, uint32_t seed) {   // (anew, and nothing that was heard is gone for it)
  const int was = uniVoices(p); UniPatch q; for (uint32_t go = 0; go < 12; ++go) { q = p; drawModule(q, k, seed + go * 7919); if (uniVoices(q) >= was) break; } p = std::move(q);
}
bool uniSwap(UniPatch &p, int k, uint32_t seed, const UniLimits &l) {
  if (k < 0 || k >= int(p.mod.size()) || p.mod[size_t(k)].kind == UkOut) return false; Rand r(seed); const int was = p.mod[size_t(k)].kind; const auto &a = uniKind(was); std::vector<int> can; const float rest = uniPatchCost(p) - uniCost(was); bool gates = false; for (auto &q : p.cable) gates |= q.from == k && a.out[size_t(q.out)].type == JtGate;
  for (int x = 1; x < UniKinds; ++x) { const auto &d = uniKind(x); if (x == was || d.role != a.role || x == UkScope || rest + uniCost(x) > l.cost) continue; if (a.role == UrSeq || a.role == UrMix) { if (d.out[0].type != a.out[0].type || d.ins < 1) continue; } if (gates) { bool g = false; for (int j = 0; j < d.outs; ++j) g |= d.out[size_t(j)].type == JtGate; if (!g) continue; } can.push_back(x); }
  if (can.empty()) return false; auto m = make(can[size_t(r.below(int(can.size())))], r, l); const auto &d = uniKind(m.kind); m.row = p.mod[size_t(k)].row;
  for (int i = 0; i < a.params; ++i) for (int j = 0; j < d.params; ++j) if (!std::strcmp(a.p[size_t(i)].name, d.p[size_t(j)].name) && a.p[size_t(i)].unit == d.p[size_t(j)].unit) m.v[size_t(j)] = uniNorm(d.p[size_t(j)], uniValue(a.p[size_t(i)], p.mod[size_t(k)].v[size_t(i)]));
  std::vector<UniCable> keep; for (auto q : p.cable) {
    if (q.to == k) { if (q.in >= UniKnob) { int to = -1; for (int j = 0; j < d.params; ++j) if (!std::strcmp(d.p[size_t(j)].name, a.p[size_t(q.in - UniKnob)].name)) to = j; for (int t = 0; t < 8 && to < 0; ++t) { const int j = r.below(d.params); if (movable(d, j)) to = j; } if (to < 0) continue; q.in = int8_t(UniKnob + to); } else { const int t = a.in[size_t(q.in)].type; int nth = 0; for (int j = 0; j < q.in; ++j) nth += a.in[size_t(j)].type == t; int to = -1; for (int j = 0; j < d.ins; ++j) if (d.in[size_t(j)].type == t) { to = j; if (nth-- == 0) break; } if (to < 0) continue; q.in = int8_t(to); } }
    if (q.from == k) { const int t = a.out[size_t(q.out)].type; int to = -1, nth = q.out; for (int j = 0; j < d.outs; ++j) if (d.out[size_t(j)].type == t) { to = j; if (nth-- == 0) break; } if (to < 0) { if (t == JtGate) continue; to = 0; } q.out = int8_t(to); }
    keep.push_back(q);
  }
  p.cable = keep; p.mod[size_t(k)] = std::move(m); p.stick.erase(std::remove_if(p.stick.begin(), p.stick.end(), [&](const UniStick &t) { return t.mod == k; }), p.stick.end()); uniCheck(p); return true;
}
// A module more, with nothing patched into it: cables are the other gesture's.
bool uniAdd(UniPatch &p, int near, uint32_t seed, const UniLimits &l, int &placed) {
  if (int(p.mod.size()) >= UniModulesMax) return false; Rand r(seed); near = std::clamp(near, 0, int(p.mod.size()) - 1);
  // the first is one that sounds by itself; then mostly what the recipe has and the rack has not
  auto own = [](int kind) { return uniKind(kind).role == UrSource && uniKind(kind).out[0].type == JtAudio && kind != UkAttract && kind != UkRings && kind != UkBody && kind != UkString && kind != UkDust && kind != UkPulses; };
  auto stands = [](const UniModule &m) { UniPatch q; UniModule o; o.kind = UkOut; o.v.fill(.5f); q.mod = {m, o}; q.cable = {UniCable{0, 0, 1, 0, 1}}; return uniVoices(q) == 1; };   // (its knobs where they are)
  bool sound = false; for (auto &m : p.mod) sound |= own(m.kind);
  int recipe = p.recipe; const UniPatch plan = uniDraw(recipe, p.plan, l); std::vector<int> missing;
  for (int j = 0; j < int(plan.mod.size()); ++j) { const auto &m = plan.mod[size_t(j)]; if (m.kind == UkOut || uniPatchCost(p) + uniCost(m.kind) > l.cost || (!sound && (!own(m.kind) || !stands(m)))) continue; bool here = false; for (auto &q : p.mod) here |= q.part == j && q.kind == m.kind; if (!here) missing.push_back(j); }
  if (!missing.empty() && (!sound || r.uni() < .8f)) { const int j = missing[size_t(r.below(int(missing.size())))]; UniModule m = plan.mod[size_t(j)]; m.part = int8_t(j); m.uid = 0; placed = place(p, std::move(m), near); openGates(p); return true; }
  for (int go = 0; go < 24; ++go) {
    const float u = sound ? r.uni() : 0; const int role = u < .25f ? UrSource : u < .5f ? UrMod : u < .7f ? UrColour : u < .82f ? UrSpace : u < .92f ? UrSeq : UrMix;
    std::vector<int> can; for (int x = 1; x < UniKinds; ++x) if (uniKind(x).role == role && x != UkScope && (sound || own(x)) && uniPatchCost(p) + uniCost(x) <= l.cost) can.push_back(x); if (can.empty()) continue;
    auto m = make(can[size_t(r.below(int(can.size())))], r, l); if (!sound && go < 20 && !stands(m)) continue; if (m.kind == UkFunction) m.v[3] = 1; placed = place(p, std::move(m), near); openGates(p); return true;
  }
  return false;
}
bool uniRemove(UniPatch &p, int k) {
  if (k < 0 || k >= int(p.mod.size()) || p.mod[size_t(k)].kind == UkOut) return false; const int role = uniKind(p.mod[size_t(k)].kind).role; if (role == UrColour || role == UrSpace || role == UrMix) bridge(p, k); erase(p, k);
  openGates(p); return true;
}

// Pulled out of the rack, and its cables with it; nothing else is patched instead.
bool uniPull(UniPatch &p, int k) { if (k < 0 || k >= int(p.mod.size()) || p.mod[size_t(k)].kind == UkOut) return false; erase(p, k); openGates(p); return true; }

// ---------------------------------------------------------------- CABLE BY CABLE
// Nothing but OUTPUT, and a recipe behind it: most of what is put in comes from there, so that it belongs together.
UniPatch uniEmpty(int &recipe, uint32_t seed, const UniLimits &l) { UniPatch whole = uniDraw(recipe, seed, l), p; p.recipe = recipe; p.plan = seed; p.evolve = whole.evolve; for (auto &m : whole.mod) if (m.kind == UkOut) { m.row = 0; p.mod.push_back(m); } return p; }
UniPatch uniBare(int &recipe, uint32_t seed, const UniLimits &l) { UniPatch p = uniDraw(recipe, seed, l); p.cable.clear(); openGates(p); Rand r(seed ^ 0x3d1u); for (auto &m : p.mod) if (m.kind == UkPulses && m.v[0] < .15f) m.v[0] = r.in(.21f, .34f);   // (IMPULSES that waited for a HIT tick by themselves, 1 to 4 a second)
  return p; }
namespace {
// what sounds: the sources, and what is heard going through
std::vector<bool> live(const UniPatch &p) {
  std::vector<bool> h(p.mod.size()); for (size_t k = 0; k < p.mod.size(); ++k) h[k] = uniKind(p.mod[k].kind).role == UrSource;
  for (bool more = true; more;) { more = false; for (auto &q : p.cable) if (h[size_t(q.from)] && !h[size_t(q.to)] && q.in < UniKnob && audible(p.mod[size_t(q.to)].kind) && uniKind(p.mod[size_t(q.from)].kind).out[size_t(q.out)].type == JtAudio && uniKind(p.mod[size_t(q.to)].kind).in[size_t(q.in)].type == JtAudio) h[size_t(q.to)] = more = true; } return h;
}
// The first cable of a module no recipe speaks for: a source to where the others go, an effect fed, what moves things to
// a knob, a sequencer to its clock or to what it plays.
bool wire(UniPatch &p, int k, Rand &r) {
  const auto &d = uniKind(p.mod[size_t(k)].kind); const int n = int(p.mod.size()); const auto h = heard(p), s = live(p); auto pick = [&](const std::vector<int> &v) { return v[size_t(r.below(int(v.size())))]; };
  auto taken = [&](int m, int in) { for (auto &q : p.cable) if (q.to == m && q.in == in) return true; return false; };
  if (d.role == UrSource) {
    if (d.out[0].type != JtAudio) return false;
    for (int m = 0; m < n; ++m) if (h[size_t(m)] && (p.mod[size_t(m)].kind == UkMixer || p.mod[size_t(m)].kind == UkStereo)) for (int j = 0; j < 4; ++j) if (!taken(m, j)) return join(p, k, 0, m, j, 1);
    std::vector<int> to; for (int m = 0; m < n; ++m) if (h[size_t(m)] && m != k && (uniKind(p.mod[size_t(m)].kind).role == UrSpace || p.mod[size_t(m)].kind == UkOut)) to.push_back(m); return !to.empty() && join(p, k, 0, pick(to), 0, 1);
  }
  if (d.role == UrColour || d.role == UrSpace || d.role == UrMix) {
    const int in = firstIn(d, JtAudio); if (in < 0 || d.in[size_t(in)].type != JtAudio) return false; std::vector<int> from; for (int m = 0; m < n; ++m) if (m != k && s[size_t(m)] && uniKind(p.mod[size_t(m)].kind).outs && uniKind(p.mod[size_t(m)].kind).out[0].type == JtAudio) from.push_back(m); return !from.empty() && join(p, pick(from), 0, k, in, 1);
  }
  if (d.role == UrSeq) {
    const int clock = firstIn(d, JtGate); if (clock >= 0 && d.in[size_t(clock)].type == JtGate && !taken(k, clock)) { std::vector<int> from; for (int m = 0; m < n; ++m) if (m != k && p.mod[size_t(m)].kind == UkClock) from.push_back(m); if (!from.empty()) return join(p, pick(from), 0, k, clock, 1); }
    std::vector<std::array<int, 3>> to; for (int o = 0; o < d.outs; ++o) if (d.out[size_t(o)].type == JtGate || d.out[size_t(o)].type == JtPitch) for (int m = 0; m < n; ++m) if (m != k && h[size_t(m)]) { const auto &b = uniKind(p.mod[size_t(m)].kind); for (int j = 0; j < b.ins; ++j) if (b.in[size_t(j)].type == d.out[size_t(o)].type && !taken(m, j)) to.push_back({o, m, j}); } if (!to.empty()) { const auto x = to[size_t(r.below(int(to.size())))]; return join(p, k, x[0], x[1], x[2], 1); }
  }
  std::vector<int> outs; for (int o = 0; o < d.outs; ++o) if (d.out[size_t(o)].type == JtCv) outs.push_back(o); std::vector<std::pair<int, int>> to; for (auto &q : freeKnobs(p)) if (q.first != k && h[size_t(q.first)]) to.push_back(q); if (outs.empty() || to.empty()) return false;
  const auto x = to[size_t(r.below(int(to.size())))]; return join(p, k, pick(outs), x.first, UniKnob + x.second, depthFor(uniKind(p.mod[size_t(x.first)].kind).p[size_t(x.second)], r));
}
}
namespace {
#include "universe_weave.inc"
// Where the weighing has nothing to go by: the first sound, and what is left over.
bool oneCable(UniPatch &p, Rand &r, const UniPatch &plan, const UniLimits &l, UniCable &placed) {
  const int n = int(p.mod.size()); std::vector<int> at(plan.mod.size(), -1); std::vector<bool> known(size_t(n), false); int out = 0;
  for (int k = 0; k < n; ++k) { const int q = p.mod[size_t(k)].part; if (p.mod[size_t(k)].kind == UkOut) { out = k; known[size_t(k)] = true; for (size_t j = 0; j < plan.mod.size(); ++j) if (plan.mod[j].kind == UkOut) at[j] = k; } else if (q >= 0 && q < int(plan.mod.size()) && plan.mod[size_t(q)].kind == p.mod[size_t(k)].kind && at[size_t(q)] < 0) { at[size_t(q)] = k; known[size_t(k)] = true; } }
  auto done = [&] { placed = p.cable.back(); calm(p); placed = p.cable.back(); return true; };
  const auto h = heard(p), s = live(p); std::vector<int> cables(size_t(n), 0); for (auto &q : p.cable) { ++cables[size_t(q.from)]; ++cables[size_t(q.to)]; }
  auto onward = [&](int k) { for (auto &q : plan.cable) if (at[size_t(q.from)] == k && at[size_t(q.to)] >= 0 && q.in < UniKnob && h[size_t(at[size_t(q.to)])] && join(p, k, q.out, at[size_t(q.to)], q.in, q.depth)) return true; return uniKind(p.mod[size_t(k)].kind).out[0].type == JtAudio && join(p, k, 0, out, 0, 1); };
  // what is fed and comes to nothing yet
  std::vector<int> ends; for (int k = 0; k < n; ++k) if (s[size_t(k)] && !h[size_t(k)] && cables[size_t(k)] && uniKind(p.mod[size_t(k)].kind).outs) { bool on = false; for (auto &q : p.cable) on |= q.from == k && s[size_t(q.to)] && q.in < UniKnob; if (!on) ends.push_back(k); }
  bool sound = false; for (int k = 0; k < n; ++k) sound |= h[size_t(k)] && uniKind(p.mod[size_t(k)].kind).role == UrSource;
  if (!ends.empty() && (!sound || r.uni() < .85f) && onward(ends[size_t(r.below(int(ends.size())))])) return done();
  if (!sound) {   // nothing heard yet: a source straight to OUTPUT, one that sounds by itself if there is one
    std::vector<int> own, any; for (int k = 0; k < n; ++k) { const int kd = p.mod[size_t(k)].kind; if (uniKind(kd).role != UrSource || uniKind(kd).out[0].type != JtAudio) continue; any.push_back(k); if (kd != UkAttract && kd != UkRings && kd != UkBody && kd != UkString) own.push_back(k); }
    const auto &from = own.empty() ? any : own; if (!from.empty() && join(p, from[size_t(r.below(int(from.size())))], 0, out, 0, 1)) return done();
  }
  // a speaker nothing goes to by itself yet
  if (sound && l.speakers > 2 && p.cable.size() > 2 && r.uni() < .22f) { std::vector<int> free; for (int k = 0; k < std::min(l.speakers, UniSpeakers); ++k) { bool taken = false; for (auto &q : p.cable) taken |= q.to == out && q.in == 2 + k; if (!taken) free.push_back(k); } if (!free.empty() && toSpeaker(p, free[size_t(r.below(int(free.size())))], r)) return done(); }
  // a module put in by hand, not patched yet
  std::vector<int> idle; for (int k = 0; k < n; ++k) if (!known[size_t(k)] && !cables[size_t(k)]) idle.push_back(k);
  if (!idle.empty() && r.uni() < .75f && wire(p, idle[size_t(r.below(int(idle.size())))], r)) return done();
  // what the recipe says, from what is heard outwards
  struct Way { int q; float w; }; std::vector<Way> ways; float all = 0;
  for (int j = 0; j < int(plan.cable.size()); ++j) {
    const auto &q = plan.cable[size_t(j)]; const int a = at[size_t(q.from)], b = at[size_t(q.to)]; if (a < 0 || b < 0) continue; UniCable c = q; c.from = int8_t(a); c.to = int8_t(b); if (has(p, c)) continue;
    const bool sounds = q.in < UniKnob && audible(p.mod[size_t(a)].kind) && audible(p.mod[size_t(b)].kind) && uniKind(p.mod[size_t(a)].kind).out[size_t(q.out)].type == JtAudio; const float w = sounds ? (!s[size_t(a)] ? 0 : h[size_t(b)] ? 3.f : 2.f) : h[size_t(b)] ? 1.6f : uniKind(p.mod[size_t(b)].kind).role == UrSeq || uniKind(p.mod[size_t(b)].kind).role == UrMod ? 1.f : .15f; if (w > 0) { ways.push_back({j, w}); all += w; }
  }
  if (!ways.empty() && r.uni() < .92f) { float u = r.uni() * all; size_t k = 0; while (k + 1 < ways.size() && (u -= ways[k].w) > 0) ++k; const auto &q = plan.cable[size_t(ways[k].q)]; if (join(p, at[size_t(q.from)], q.out, at[size_t(q.to)], q.in, q.depth)) return done(); }
  for (int k : idle) if (wire(p, k, r)) return done();
  if (freeCable(p, r, l, nullptr, false)) return done();
  for (auto &x : ways) { const auto &q = plan.cable[size_t(x.q)]; if (join(p, at[size_t(q.from)], q.out, at[size_t(q.to)], q.in, q.depth)) return done(); }
  for (int k = 0; k < n; ++k) if (p.mod[size_t(k)].kind != UkOut && wire(p, k, r)) return done();
  return false;
}
}
// One cable more between the modules that are there; never a module, and never one that silences a voice: with nothing
// to be heard yet, one that makes something heard if there is one. Cables that were there may go elsewhere for it (moved:
// where to), as many as there were.
namespace {
bool cableAdd(UniPatch &p, uint32_t seed, const UniLimits &l, UniCable &placed, bool light, std::vector<UniCable> *moved) {
  if (int(p.cable.size()) >= UniCablesMax) return false; Rand r(seed); int recipe = p.recipe; const UniPatch plan = uniDraw(recipe, p.plan, l); const int was = uniVoices(p); UniPatch spare; UniCable at; bool any = false;
  if (was > 0 && l.speakers > 2 && p.cable.size() > 2 && r.uni() < .22f) { int out = 0; for (int k = 0; k < int(p.mod.size()); ++k) if (p.mod[size_t(k)].kind == UkOut) out = k; std::vector<int> free; for (int k = 0; k < std::min(l.speakers, UniSpeakers); ++k) { bool taken = false; for (auto &q : p.cable) taken |= q.to == out && q.in == 2 + k; if (!taken) free.push_back(k); } if (!free.empty() && toSpeaker(p, free[size_t(r.below(int(free.size())))], r)) { placed = p.cable.back(); return true; } }   // (a speaker nothing goes to by itself yet)
  if (r.uni() > .06f && weave(p, r, plan, light, placed, moved)) return true;   // (seldom: anything that fits)
  for (int go = 0; go < 40; ++go) {
    UniPatch q = p; UniCable c; if (!oneCable(q, r, plan, l, c)) continue; const int now = uniVoices(q); if (now < was) continue;
    if (was > 0 || now > 0) { p = std::move(q); placed = c; return true; } if (!any) { any = true; spare = std::move(q); at = c; }
  }
  if (any) { p = std::move(spare); placed = at; } return any;
}
}
bool uniCableAdd(UniPatch &p, uint32_t seed, const UniLimits &l, UniCable &placed, std::vector<UniCable> *moved) { if (moved) moved->clear(); return cableAdd(p, seed, l, placed, false, moved); }
float uniBareness(const UniPatch &p) { const Sight s(p); float x = 0; for (int k = 0; k < s.n; ++k) if (uniKind(p.mod[size_t(k)].kind).role == UrSource && (s.heard & bit(k)) && (s.onward(k, 1) & bit(s.out))) { const int kd = p.mod[size_t(k)].kind; bool struck = false; for (auto &q : p.cable) struck |= q.to == k && q.in < UniKnob && uniKind(kd).in[size_t(q.in)].type == JtGate && (s.tick & bit(q.from)); if (!(struck && struckItself(kd))) x += bareOf(kd); } return x; }
// One cable out; the modules stay where they are.
bool uniCableRemove(UniPatch &p, uint32_t seed) { if (p.cable.empty()) return false; Rand r(seed); p.cable.erase(p.cable.begin() + r.below(int(p.cable.size()))); openGates(p); return true; }
std::string uniCableName(const UniPatch &p, const UniCable &q) { if (q.from < 0 || q.to < 0 || q.from >= int(p.mod.size()) || q.to >= int(p.mod.size())) return ""; const auto &a = uniKind(p.mod[size_t(q.from)].kind), &b = uniKind(p.mod[size_t(q.to)].kind); return std::string(a.name) + " > " + b.name + (q.in >= UniKnob ? std::string(" ") + b.p[size_t(q.in - UniKnob)].name : ""); }
} // namespace amalthea
