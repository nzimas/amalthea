// SPDX-License-Identifier: GPL-3.0-or-later
// VAULT: the machines' tables read, and the draws, the same for every machine (vault.hpp, docs/VAULT.md).
//
// A draw never invents a sound out of nothing: the recipes are sounds set by hand, and every draw starts from one. A NEW
// RECIPE is one of them a little moved; a VARIATION moves the sound there is; a section is another recipe's section put in
// its place; a control takes the place another recipe gives it.
#include "vault.hpp"
#include "vault_dsp.hpp"
#include "vault_fizmo.hpp"
#include "vault_jd990.hpp"
#include "vault_acxel.hpp"
#include "vault_virus.hpp"
#include "vault_wavestation.hpp"
#include "core.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <unordered_map>
namespace amalthea {
namespace {
const VaultMachine Nothing;
struct Dice {
  uint32_t s; explicit Dice(uint32_t seed) : s(seed * 2654435769u ^ 0x7a3d91c5u) { if (!s) s = 1; next(); next(); }
  uint32_t next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
  float f() { return float(next() >> 8) / 16777216.f; }
  int of(int n) { return n > 0 ? int(next() % uint32_t(n)) : 0; }
  float bell() { return (f() + f() + f()) * 2.f / 3.f - 1.f; }   // -1 .. 1, mostly near 0
};
using Values = std::array<float, VaultParamsMax>;
const std::vector<std::vector<float>> &parsed(int machine) {   // every recipe whole, read once
  static std::array<std::vector<std::vector<float>>, VaultMachinesMost> all; static std::array<std::once_flag, VaultMachinesMost> once;
  const size_t m = size_t(std::clamp(machine, 0, int(VaultMachinesMost) - 1));
  std::call_once(once[m], [&] {
    const auto &k = vaultMachine(int(m)); Values base{}; for (int p = 0; p < k.params; ++p) base[size_t(p)] = k.param[p].def;
    for (int r = 0; r < k.recipes; ++r) {
      Values v = base; if (k.read) k.read(r, v.data()); const char *c = k.recipe[r].values;
      while (*c) { while (*c == ' ' || *c == ',') ++c; const char *b = c; while (*c && *c != ' ') ++c; const int p = vaultParamOf(int(m), std::string(b, c)); char *e = nullptr; const float x = std::strtof(c, &e); if (p >= 0 && e != c) { const auto &q = k.param[p]; v[size_t(p)] = q.steps ? vaultAt(q, int(x)) : std::clamp(x, 0.f, 1.f); } if (e == c) break; c = e; while (*c && *c != ',') ++c; }   // (a switch: its place)
      all[m].emplace_back(v.begin(), v.begin() + k.params);   // (no longer than its controls: there are hundreds)
    }
  });
  return all[m];
}
// How far a control may wander and stay the sound it is: a filter or a level a little, a pitch hardly at all.
void wander(const VaultMachine &k, Values &v, Dice &d, float amount, float often) {
  for (int p = 0; p < k.params; ++p) { const auto &q = k.param[p]; if (q.steps || q.roam <= 0 || (k.fixed && k.fixed(v.data(), p)) || d.f() > often) continue; float &x = v[size_t(p)]; if (x <= 0 && q.unit != VuBipolar) continue; x = std::clamp(x + d.bell() * amount * q.roam, q.unit == VuBipolar ? 0.f : .005f, 1.f); }   // (what is all the way down stays there)
}
} // namespace

const VaultMachine &vaultMachine(int m) { switch (m) { case VmCs80: return vaultCs80(); case VmArp2600: return vaultArp2600(); case VmBiofield: return vaultBiofield(); case VmSynclavier: return vaultSynclavier(); default: { const auto *q = m >= VmMore ? vaultMore(m - VmMore) : nullptr; return q ? q->machine() : Nothing; } } }
int vaultMachines() { static const int n = [] { int k = VmMore; while (k < VaultMachinesMost && vaultMore(k - VmMore)) ++k; return k; }(); return n; }
bool vaultThere(int m) { if (m < VmMore) return true; const auto *q = vaultMore(m - VmMore); return q && q->there(); }
const char *vaultMachineName(int m) { return vaultMachine(m).name; }
int vaultMachineOf(const std::string &n) { if (n == "BLOFELD") return VmBiofield;   // (sessions up to build 255)
  for (int m = 0; m < vaultMachines(); ++m) if (n == vaultMachine(m).name) return m; return -1; }
int vaultParamOf(int machine, const std::string &id) {   // (by a list made once: a session names every control of every snapshot)
  static std::array<std::unordered_map<std::string, int>, VaultMachinesMost> all; static std::array<std::once_flag, VaultMachinesMost> once; if (machine < 0 || machine >= VaultMachinesMost) return -1; auto &m = all[size_t(machine)];
  std::call_once(once[size_t(machine)], [&] { const auto &k = vaultMachine(machine); for (int p = k.params - 1; p >= 0; --p) m[k.param[p].id] = p; }); const auto at = m.find(id); return at == m.end() ? -1 : at->second;
}
int vaultSectionOf(int machine, int param) { const auto &k = vaultMachine(machine); return param >= 0 && param < k.params ? k.param[param].section : 0; }
int vaultPlace(const VaultParam &q, float v) { return q.steps > 1 ? std::clamp(int(v * float(q.steps)), 0, int(q.steps) - 1) : 0; }
float vaultAt(const VaultParam &q, int place) { return q.steps > 1 ? (float(std::clamp(place, 0, int(q.steps) - 1)) + .5f) / float(q.steps) : 0.f; }   // (the middle of its zone: a CC's equal parts)
float vaultStep(const VaultParam &q, float v, int d, bool coarse) {
  if (q.steps) return vaultAt(q, vaultPlace(q, v) + d); if (q.notches) return std::clamp((std::round(v * float(q.notches)) + float(d * (coarse ? q.notches > 400 ? 25 : q.notches > 120 ? 5 : 3 : 1))) / float(q.notches), 0.f, 1.f); const float by = coarse ? .04f : .01f; return std::clamp(std::round((v + float(d) * by) * 100.f) / 100.f, 0.f, 1.f);
}
void vaultMoved(VaultPatch &p, int param) { const auto &k = vaultMachine(p.machine); if (k.moved && param >= 0 && param < k.params) k.moved(p, param); }
std::string vaultValueText(const VaultPatch &p, int param) {
  const auto &k = vaultMachine(p.machine); if (param < 0 || param >= k.params) return ""; const auto &q = k.param[param]; const float v = p.v[size_t(param)];
  if (q.steps && q.words) return q.words[vaultPlace(q, v)]; if (k.text) { const auto t = k.text(p, param); if (!t.empty()) return t; }
  if (q.unit == VuBipolar) { const int x = int(std::lround((v - .5f) * 200)); return x > 0 ? "+" + std::to_string(x) : std::to_string(x); } return std::to_string(int(std::lround(v * 100))) + "%";
}

std::string vaultListName(int machine, int param) {
  const std::string n = vaultMachine(machine).param[param].name; for (const char *row : {"II ", "I "}) { const size_t k = std::string(row).size(); if (n.compare(0, k, row) == 0) return n.substr(k) + " " + std::string(row, k - 1); } return n;
}
const std::vector<int> &vaultListOrder(int machine) {
  static std::array<std::vector<int>, VaultMachinesMost> all; auto &o = all[size_t(std::clamp(machine, 0, int(VaultMachinesMost) - 1))];
  if (o.empty()) { for (int p = 0; p < vaultMachine(machine).params; ++p) if (!vaultMachine(machine).listed || vaultMachine(machine).listed(p)) o.push_back(p); std::sort(o.begin(), o.end(), [&](int a, int b) { return vaultListName(machine, a) < vaultListName(machine, b); }); } return o;
}

const std::vector<VaultFamily> &vaultFamilies(int machine) {
  static std::array<std::vector<VaultFamily>, VaultMachinesMost> all; auto &f = all[size_t(std::clamp(machine, 0, int(VaultMachinesMost) - 1))]; const auto &k = vaultMachine(machine);
  if (f.empty()) for (int r = 0; r < k.recipes; ++r) { auto at = std::find_if(f.begin(), f.end(), [&](const VaultFamily &q) { return q.name == k.recipe[r].family; }); if (at == f.end()) { f.push_back({k.recipe[r].family, {}}); at = f.end() - 1; } at->recipe.push_back(r); } return f;
}
int vaultRecipeNext(int machine, int recipe, int d, bool family) {
  const auto &f = vaultFamilies(machine); if (f.empty()) return recipe; const int n = int(f.size()); for (int a = 0; a < n; ++a) for (int k = 0, m = int(f[size_t(a)].recipe.size()); k < m; ++k) if (f[size_t(a)].recipe[size_t(k)] == recipe) {
    if (!family && k + d >= 0 && k + d < m) return f[size_t(a)].recipe[size_t(k + d)]; const auto &o = f[size_t((a + (d < 0 ? n - 1 : 1)) % n)].recipe; return family || d > 0 ? o.front() : o.back(); } return recipe;
}
const char *vaultRecipeNameOf(int m, int r) { const auto &k = vaultMachine(m); return r >= 0 && r < k.recipes ? k.recipe[r].name : ""; }
int vaultRecipeOf(int m, const std::string &n) { if (m == VmBiofield && n == "BLOFELD SOLO") return vaultRecipeOf(m, "BIOFIELD SOLO"); const auto &k = vaultMachine(m); for (int r = k.recipes - 1; r >= 0; --r) if (n == k.recipe[r].name) return r; return -1; }
const char *vaultRecipeFamily(int m, int r) { const auto &k = vaultMachine(m); return r >= 0 && r < k.recipes ? k.recipe[r].family : ""; }
std::string vaultRecipeName(const VaultPatch &p) { if (p.made) return std::string(vaultRecipeFamily(p.machine, p.recipe)) + " " + std::to_string(p.made); return vaultRecipeNameOf(p.machine, p.recipe); }
void vaultRecall(VaultPatch &p, int machine, int recipe) { const auto &k = vaultMachine(machine); if (!k.recipes) return; p.machine = machine; p.made = 0; p.recipe = std::clamp(recipe, 0, k.recipes - 1); p.v.fill(0); const auto &v = parsed(machine)[size_t(p.recipe)]; std::copy(v.begin(), v.end(), p.v.begin()); }
namespace {
double loudness(const VaultPatch &p, double *body = nullptr) {   // its loudest 200 ms, on three notes (or its peak, where that is what stands in the way); `body`: what is left after the first instant, before the third
  static const std::vector<VaultPlayed> notes = {{0, .9, 43, .8f}, {0, .9, 62, .8f}, {.45, .5, 74, .9f}}; const auto x = vaultRenderOffline(p, notes, 1.1); double most = 0, peak = 0; const size_t w = 8820 * 2;
  for (size_t i = 0; i + w <= x.size(); i += w / 2) { double q = 0; for (size_t k = i; k < i + w; ++k) { if (!std::isfinite(x[k])) return 0; q += double(x[k]) * x[k]; peak = std::max(peak, double(std::fabs(x[k]))); } most = std::max(most, std::sqrt(q / double(w))); } if (body) { double q = 0; for (size_t k = 4410; k < 38800 && k < x.size(); ++k) q += double(x[k]) * x[k]; *body = std::sqrt(q / 34390); } return std::max(most, peak * .2);
}
// On a pin matrix one pin or one knob can take the sound away altogether, so there a draw is listened to against what it began from
// (`want`, its loudness; next to nothing asks for nothing). The other machines' panels cannot do that, and are left alone.
bool matrix(const VaultMachine &k) { for (int q = 0; q < k.params; ++q) if (k.param[q].control == VcPin) return true; return false; }
bool heard(const VaultPatch &p, double want) { return loudness(p) >= want * .35; }
// A new tone: a recipe, others of its family and from anywhere crossed with it, then moved well away from all of them; its VOLUME
// set so that it is as loud as the one it began from. What comes out next to silent is put together again.
void breed(VaultPatch &p, const VaultMachine &k, int r, uint32_t seed, Dice &d) {
  const int volume = vaultParamOf(p.machine, "volume"); VaultPatch from = p; vaultRecall(from, p.machine, r); const double want = loudness(from); std::vector<int> near; for (int i = 0; i < k.recipes; ++i) if (i != r && std::string(k.recipe[i].family) == k.recipe[r].family) near.push_back(i);
  VaultParents all; all.chance = [&d] { return d.f(); }; all.other = [&](bool family) { const int i = family && !near.empty() ? near[size_t(d.of(int(near.size())))] : d.of(k.recipes); return parsed(p.machine)[size_t(i)].data(); };
  const bool pins = matrix(k); for (int tries = 0; tries < (pins ? 8 : 4); ++tries) {
    p = from; k.cross(p.v.data(), all); wander(k, p.v, d, .3f + .4f * d.f(), .7f); if (volume >= 0) p.v[size_t(volume)] = from.v[size_t(volume)]; p.made = 1000 + (seed ^ seed >> 15) % 9000; const double is = loudness(p); if (is < want * (k.redraw ? .3 : pins ? .25 : .12) || (k.fine && !k.fine(p.v.data()))) continue;
    if (volume >= 0) p.v[size_t(volume)] = std::clamp(from.v[size_t(volume)] * float(std::sqrt(want / is)), .2f, 1.f); return;
  }
  p = from; wander(k, p.v, d, .3f, .6f); if ((k.fine && !k.fine(p.v.data())) || (pins && !heard(p, want))) { p.v = from.v; wander(k, p.v, d, .08f, .4f); if ((k.fine && !k.fine(p.v.data())) || (pins && !heard(p, want))) p.v = from.v; } p.made = 1000 + (seed ^ seed >> 15) % 9000;
}
}
static void plainDraw(VaultPatch &p, int machine, int recipe, uint32_t seed) {
  const auto &k = vaultMachine(machine); if (!k.recipes) return; Dice d(seed); int r = recipe;
  if (r < 0) {   // a family first, so that the large ones do not drown the small
    std::vector<const char *> f; for (int i = 0; i < k.recipes; ++i) { bool had = false; for (auto *n : f) had |= std::string(n) == k.recipe[i].family; if (!had) f.push_back(k.recipe[i].family); }
    const std::string want = f[size_t(d.of(int(f.size())))]; std::vector<int> in; for (int i = 0; i < k.recipes; ++i) if (want == k.recipe[i].family && !(p.machine == machine && i == p.recipe)) in.push_back(i); r = in.empty() ? d.of(k.recipes) : in[size_t(d.of(int(in.size())))];
  }
  vaultRecall(p, machine, r); if (recipe < 0 && k.cross) { breed(p, k, r, seed, d); p.seed = seed; return; } p.seed = seed; const auto was = p.v; wander(k, p.v, d, .12f, .5f); if (k.fine && !k.fine(p.v.data())) p.v = was;
  if (matrix(k)) { VaultPatch plain = p; plain.v = was; const double want = loudness(plain); for (int tries = 0; tries < 3 && !heard(p, want); ++tries) { p.v = was; if (tries < 2) wander(k, p.v, d, .06f, .4f); if (k.fine && !k.fine(p.v.data())) p.v = was; } }
}
static void plainVary(VaultPatch &p, uint32_t seed) {
  const auto &k = vaultMachine(p.machine); if (!k.params) return; Dice d(seed); p.seed = seed; const auto was = p.v; wander(k, p.v, d, .34f, .45f); if (k.fine && !k.fine(p.v.data())) p.v = was;
  if (d.f() < .4f && k.recipes) {   // at times a switch as a neighbour of its family has it
    std::vector<int> near; for (int i = 0; i < k.recipes; ++i) if (i != p.recipe && std::string(k.recipe[i].family) == k.recipe[std::clamp(p.recipe, 0, k.recipes - 1)].family) near.push_back(i);
    if (!near.empty()) { const auto &o = parsed(p.machine)[size_t(near[size_t(d.of(int(near.size())))])]; std::vector<int> sw; for (int q = 0; q < k.params; ++q) if (k.param[q].steps && k.param[q].roam > 0 && vaultPlace(k.param[q], o[size_t(q)]) != vaultPlace(k.param[q], p.v[size_t(q)])) sw.push_back(q); if (!sw.empty()) { const int q = sw[size_t(d.of(int(sw.size())))]; const float had = p.v[size_t(q)]; p.v[size_t(q)] = o[size_t(q)]; if (k.param[q].control == VcJack || k.param[q].control == VcPin) { VaultPatch before = p; before.v = was; if ((k.fine && !k.fine(p.v.data())) || loudness(p) < loudness(before) * .3) p.v[size_t(q)] = had; } } }
  }
  if (matrix(k)) { VaultPatch before = p; before.v = was; const double want = loudness(before); for (int tries = 0; tries < 4 && !heard(p, want); ++tries) { p.v = was; if (tries < 3) wander(k, p.v, d, .24f - .07f * float(tries), .4f); if (k.fine && !k.fine(p.v.data())) p.v = was; } }
  if (p.v == was) for (int q = 0; q < k.params; ++q) if (!k.param[q].steps && k.param[q].roam > 0 && p.v[size_t(q)] > 0) { p.v[size_t(q)] = std::clamp(p.v[size_t(q)] + (p.v[size_t(q)] > .5f ? -.1f : .1f), 0.f, 1.f); break; }
}
static void plainDrawSection(VaultPatch &p, int section, uint32_t seed) {
  const auto &k = vaultMachine(p.machine); if (!k.recipes || section < 0 || section >= k.sections) return; Dice d(seed); const auto &s = k.section[section]; const auto was = p.v;
  if (k.redraw) {   // (its own way, as long as something is heard of it)
    const double want = loudness(p) * .3; VaultParents all; all.chance = [&d] { return d.f(); }; all.other = [&](bool family) { std::vector<int> near; if (family) for (int i = 0; i < k.recipes; ++i) if (i != p.recipe && std::string(k.recipe[i].family) == k.recipe[std::clamp(p.recipe, 0, k.recipes - 1)].family) near.push_back(i); return parsed(p.machine)[size_t(near.empty() ? d.of(k.recipes) : near[size_t(d.of(int(near.size())))])].data(); };
    for (int tries = 0; tries < 10; ++tries) { p.v = was; if (!k.redraw(p.v.data(), section, all)) break; if (p.v != was && (!k.fine || k.fine(p.v.data())) && loudness(p) >= want) return; } p.v = was; if (k.redraw(p.v.data(), section, all)) { p.v = was; return; }
  }
  if (k.param[s.first].control == VcPin) {   // a matrix: another recipe's, as long as this patch's knobs make a sound of it; else a pin or two of it
    const double want = loudness(p) * .3; for (int tries = 0; tries < 10; ++tries) { p.v = was; const auto &o = parsed(p.machine)[size_t(d.of(k.recipes))]; const float share = tries < 5 ? 1.f : .4f; for (int q = s.first; q < s.first + s.count; ++q) if (o[size_t(q)] != was[size_t(q)] && (share == 1 || d.f() < share)) p.v[size_t(q)] = o[size_t(q)]; if (p.v != was && (!k.fine || k.fine(p.v.data())) && loudness(p) >= want) return; }
    p.v = was; for (int tries = 0; tries < 24; ++tries) { const int q = s.first + d.of(s.count); if (vaultPlace(k.param[q], p.v[size_t(q)])) continue; p.v[size_t(q)] = vaultAt(k.param[q], 1 + d.of(k.param[q].steps - 1)); if ((!k.fine || k.fine(p.v.data())) && loudness(p) >= want) return; p.v = was; }
    return;
  }
  const bool pins = matrix(k); const double want = pins ? loudness(p) : 0; int soft = 0;
  for (int tries = 0; tries < 24; ++tries) {
    Values v{}; { const auto &o = parsed(p.machine)[size_t(d.of(k.recipes))]; std::copy(o.begin(), o.end(), v.begin()); } wander(k, v, d, .2f, .6f); bool other = false;
    for (int q = s.first; q < s.first + s.count; ++q) { if (k.param[q].roam > 0) { p.v[size_t(q)] = v[size_t(q)]; vaultMoved(p, q); } other |= std::fabs(p.v[size_t(q)] - was[size_t(q)]) > .03f; } if (!other) continue; if (!pins || heard(p, want)) break; if (++soft > 5) { p.v = was; break; } p.v = was;
  }
}
static void plainDrawParam(VaultPatch &p, int param, uint32_t seed) {
  const auto &k = vaultMachine(p.machine); if (!k.recipes || param < 0 || param >= k.params) return; Dice d(seed); const auto &q = k.param[param]; float &x = p.v[size_t(param)]; const float was = x;
  if (k.redrawPin) { const auto had = p.v; VaultParents all; all.chance = [&d] { return d.f(); }; for (int tries = 0; tries < 16; ++tries) { p.v = had; if (!k.redrawPin(p.v.data(), param, all)) break; if (p.v != had && (!k.fine || k.fine(p.v.data()))) return; } p.v = had; }
  if (q.control == VcJack) { std::vector<float> f; for (auto &o : parsed(p.machine)) if (vaultPlace(q, o[size_t(param)]) != vaultPlace(q, x)) f.push_back(o[size_t(param)]); if (!f.empty() && d.f() < .65f) { x = f[size_t(d.of(int(f.size())))]; return; } }   // (a cable some recipe has there, or any)
  if (q.control == VcPin) { const double want = loudness(p); float spare = x; for (int tries = 0, at = vaultPlace(q, x), by = d.of(q.steps - 1); tries < q.steps - 1; ++tries) { x = vaultAt(q, (at + 1 + (by + tries) % (q.steps - 1)) % q.steps); if (k.fine && !k.fine(p.v.data())) continue; if (heard(p, want)) return; spare = x; } x = spare; return; }
  if (q.steps) { const int n = k.drawn ? k.drawn(param) : q.steps, at = vaultPlace(q, x); x = vaultAt(q, at >= n ? d.of(n) : (at + 1 + d.of(n - 1)) % n); vaultMoved(p, param); return; }
  for (int tries = 0; tries < 16 && std::fabs(x - was) < .04f; ++tries) x = std::clamp(parsed(p.machine)[size_t(d.of(k.recipes))][size_t(param)] + d.bell() * .25f, 0.f, 1.f);
  if (matrix(k)) { const double was2 = [&] { VaultPatch before = p; before.v[size_t(param)] = was; return loudness(before); }(); for (int tries = 0; tries < 5 && !heard(p, was2); ++tries) x = was + (x - was) * .6f; }   // (nearer to where it was, until it is heard)
  vaultMoved(p, param);
}
// A draw, then whatever the machine sets again after one
static void tuned(VaultPatch &p, const float *was) { const auto &k = vaultMachine(p.machine); if (k.tuned) k.tuned(p.v.data(), was); }
void vaultDraw(VaultPatch &p, int machine, int recipe, uint32_t seed) { plainDraw(p, machine, recipe, seed); tuned(p, nullptr); }
void vaultVary(VaultPatch &p, uint32_t seed) { const auto was = p.v; plainVary(p, seed); tuned(p, was.data()); }
void vaultDrawSection(VaultPatch &p, int section, uint32_t seed) { const auto was = p.v; plainDrawSection(p, section, seed); tuned(p, was.data()); }
void vaultDrawParam(VaultPatch &p, int param, uint32_t seed) { const auto was = p.v; plainDrawParam(p, param, seed); const auto &k = vaultMachine(p.machine); if (param >= 0 && param < k.params && k.param[param].roam > 0) tuned(p, was.data()); }   // (not after the tuning itself)

const char *vaultReverbName(int f) { static const char *const n[] = {"REVERB", "MIX", "DECAY", "PREDELAY", "WIDTH", "LOW", "HIGH"}; return n[std::clamp(f, 0, VaultReverbFields - 1)]; }
int &vaultReverbField(VaultReverb &r, int f) { int *const v[] = {&r.level, &r.mix, &r.decay, &r.predelay, &r.width, &r.low, &r.high}; return *v[std::clamp(f, 0, VaultReverbFields - 1)]; }
int &vaultDelayField(VaultDelay &d, int f) { int *const v[] = {&d.mix, &d.time, &d.feedback, &d.tone}; return *v[std::clamp(f, 0, VaultDelayFields - 1)]; }
const char *vaultFxName(int f) { static const char *const n[] = {"MIX", "TIME", "FEEDBACK", "TONE"}; return f < VaultReverbFields ? vaultReverbName(f) : n[std::min(f - VaultReverbFields, VaultDelayFields - 1)]; }
int &vaultFxField(VaultState &s, int f) { return f < VaultReverbFields ? vaultReverbField(s.reverb, f) : vaultDelayField(s.delay, f - VaultReverbFields); }
std::string vaultFxText(const VaultState &s, int f) {
  const int v = vaultFxField(const_cast<VaultState &>(s), f); if (f < VaultReverbFields) return std::to_string(v) + "%"; char b[16];
  switch (f - VaultReverbFields) { case VdTime: { const double t = .02 * std::pow(100., v / 100.); std::snprintf(b, sizeof b, t < 1 ? "%.0f ms" : "%.2f s", t < 1 ? t * 1000 : t); return b; } case VdTone: return v < 50 ? "DARK " + std::to_string((50 - v) * 2) : v > 50 ? "BRIGHT " + std::to_string((v - 50) * 2) : "FLAT"; default: return std::to_string(v) + "%"; }
}
int vaultSettingFields(bool hosted, int *f) {
  int n = 0; if (hosted) f[n++] = VsSynth; f[n++] = VsRecipe; f[n++] = VsLevel; f[n++] = VsScale; if (hosted) { f[n++] = VsPan; f[n++] = VsDelay; f[n++] = VsSend; } else { f[n++] = VsRoot; f[n++] = VsTempo; f[n++] = VsEcho; f[n++] = VsReverb; } return n;
}

// ---- SETTINGS, SEQ
int vaultSeqFields(int side, bool hosted, int *f) {
  int n = 0; f[n++] = VfSide; f[n++] = VfDie; auto add = [&](std::initializer_list<int> l) { for (int k : l) f[n++] = k; };
  if (side == VsPitch) { add({VfScope, VfLine, VfHarmony, VfChange}); if (!hosted) add({VfKey, VfScale}); add({VfOctave, VfRange, VfHow, VfPitchVary, VfPitchEvery}); }
  else if (side == VsRhythm) { if (!hosted) add({VfTempo}); add({VfRhythm, VfLength, VfClock, VfDensity, VfSwing, VfGate, VfAccent, VfRhythmVary, VfRhythmEvery}); }
  else add({VfMotion, VfTargets, VfDepth, VfPace, VfSmooth, VfModVary, VfModEvery}); return n;
}
const char *vaultSeqFieldName(int f) { static const char *const n[] = {"", "ROLL", "SCOPE", "LINE", "HARMONY", "CHANGE", "KEY", "SCALE", "OCTAVE", "RANGE", "CYCLES", "VARIATION", "EVERY", "TEMPO", "RHYTHM", "LENGTH", "CLOCK", "DENSITY", "SWING", "GATE", "ACCENT", "VARIATION", "EVERY", "MOTION", "TARGETS", "DEPTH", "PACE", "SMOOTH", "VARIATION", "EVERY"}; return n[std::clamp(f, 0, int(VfModEvery))]; }
static void hold(VaultState &s) {   // a sound that swells is hardly heard in short notes: they join, and then the CLOCK slows, until most of them last long enough
  const auto &m = vaultMachine(s.patch.machine); if (!m.rise) return; const float want = std::min(4.f, m.rise(s.patch.v.data())); auto lasts = [&] {
    static thread_local VaultSeqPart p; vaultSeqPart(s.seq, s.seq.scale, s.seq.root, 0, p); if (!p.notes) return 99.; std::array<float, VaultSeqNotes> l; for (int k = 0; k < p.notes; ++k) l[size_t(k)] = p.note[size_t(k)].length; std::nth_element(l.begin(), l.begin() + p.notes / 3, l.begin() + p.notes);
    return double(l[size_t(p.notes / 3)]) * 60 / std::max(10, s.tempo) / vaultSeqStepsPerBeat(s.seq.clock); };
  while (s.seq.gate < 100 && lasts() < want) s.seq.gate = uint8_t(std::min(100, s.seq.gate + 10)); while (s.seq.clock > 0 && lasts() < want) --s.seq.clock;
}
std::string vaultSeqFieldText(const VaultState &s, int f) {
  const auto &q = s.seq; auto pc = [](int v) { return std::to_string(v) + "%"; }; auto every = [](int k) { const int n = vaultSeqEvery(k); return std::to_string(n) + (n == 1 ? " CYCLE" : " CYCLES"); };
  switch (f) {
    case VfScope: return !q.on ? "PHRASE" : q.want ? vaultSeqScopeName(q.scope) : std::string("ANY: ") + vaultSeqScopeName(q.scope); case VfLine: return vaultSeqLineName(q.line); case VfHarmony: return vaultSeqHarmonyText(q); case VfChange: return vaultSeqChangeName(q.change);
    case VfKey: { const bool own = s.scale < 0; std::string n = noteName(60 + (own ? int(q.root) : s.root)).substr(0, 2); if (n[1] == '-') n.pop_back(); return n; } case VfScale: return scaleName(s.scale < 0 ? int(q.scale) : s.scale);
    case VfOctave: return q.octave > 0 ? "+" + std::to_string(int(q.octave)) : std::to_string(int(q.octave)); case VfRange: return std::to_string(int(q.range)) + (q.range == 1 ? " OCTAVE" : " OCTAVES"); case VfHow: return vaultSeqHowName(q.how); case VfPitchVary: return pc(q.pitchVary); case VfPitchEvery: return every(q.pitchEvery);
    case VfTempo: return std::to_string(s.tempo); case VfRhythm: return vaultSeqRhythmName(q.rhythm); case VfLength: return std::to_string(int(q.length)) + (q.length == 1 ? " STEP" : " STEPS"); case VfClock: return vaultSeqClockName(q.clock); case VfDensity: return pc(q.density); case VfSwing: return pc(q.swing); case VfGate: return pc(q.gate); case VfAccent: return pc(q.accent); case VfRhythmVary: return pc(q.rhythmVary); case VfRhythmEvery: return every(q.rhythmEvery);
    case VfMotion: return vaultSeqMotionName(q.motion); case VfTargets: return !q.targets ? "OFF" : q.targets >= vaultSeqTargets(s.patch.machine) ? "ALL " + std::to_string(int(q.targets)) : std::to_string(int(q.targets)); case VfDepth: return pc(q.depth); case VfPace: return vaultSeqPaceName(q.pace); case VfSmooth: return pc(q.smooth); case VfModVary: return pc(q.modVary); case VfModEvery: return every(q.modEvery); default: return "";
  }
}
void vaultSeqTurn(VaultState &s, int f, int d, bool far, uint32_t seed) {
  auto &q = s.seq; auto to = [&](uint8_t &v, int by, int lo, int hi) { v = uint8_t(std::clamp(int(v) + d * by, lo, hi)); }; auto round = [&](uint8_t &v, int n) { v = uint8_t((int(v) + d + n) % n); }; const int by = far ? 20 : 5;
  switch (f) {
    case VfScope: { constexpr int n = VaultSeqScopes + 2; const int at = !q.on ? n - 1 : q.want, next = (at + d + n) % n; if (next == n - 1) q.on = false; else { vaultSeqScopeSet(q, s.patch.machine, s.patch.recipe, next, seed); hold(s); } return; }   // ANY, the scopes, and the recipe's own phrase
    case VfLine: q.line = uint8_t(vaultSeqNextLine(q, d)); break; case VfHarmony: round(q.harmony, vaultSeqHarmonies()); break; case VfChange: round(q.change, VaultSeqChanges); break;
    case VfKey: if (s.scale < 0) round(q.root, 12); else s.root = (s.root + d + 12) % 12; break;   // (SETUP's, when its SCALE is on)
    case VfScale: if (s.scale < 0) round(q.scale, Scales); else s.scale = (s.scale + d + Scales) % Scales; break;
    case VfOctave: q.octave = int8_t(std::clamp(int(q.octave) + d, -3, 3)); break; case VfRange: to(q.range, 1, 1, 4); break; case VfHow: round(q.how, VaultSeqHows); break; case VfPitchVary: to(q.pitchVary, by, 0, 100); break; case VfPitchEvery: to(q.pitchEvery, 1, 0, VaultSeqEveries - 1); break;
    case VfTempo: s.tempo = std::clamp(s.tempo + d * (far ? 10 : 1), 20, 300); break; case VfRhythm: q.rhythm = uint8_t(vaultSeqNextRhythm(q, d)); break; case VfLength: to(q.length, far ? 4 : 1, 1, VaultSeqSteps); break; case VfClock: to(q.clock, 1, 0, VaultSeqClocks - 1); break; case VfDensity: to(q.density, by, 0, 100); break; case VfSwing: to(q.swing, far ? 5 : 1, 50, 75); break; case VfGate: to(q.gate, by, 5, 150); break; case VfAccent: to(q.accent, by, 0, 100); break; case VfRhythmVary: to(q.rhythmVary, by, 0, 100); break; case VfRhythmEvery: to(q.rhythmEvery, 1, 0, VaultSeqEveries - 1); break;
    case VfMotion: round(q.motion, VaultSeqMotions); break; case VfTargets: { const int most = vaultSeqTargets(s.patch.machine); q.targets = uint8_t(std::clamp(int(q.targets) + d * (far ? 10 : 1), 0, most)); break; } case VfDepth: to(q.depth, by, 0, 100); break; case VfPace: to(q.pace, 1, 0, VaultSeqPaces - 1); break; case VfSmooth: to(q.smooth, by, 0, 100); break; case VfModVary: to(q.modVary, by, 0, 100); break; case VfModEvery: to(q.modEvery, 1, 0, VaultSeqEveries - 1); break;
  }
  if (f != VfTempo) q.on = true;
}
// ---- the right stick
namespace {
std::array<bool, VaultParamsMax> modulated(const VaultState &s) {   // every control the sequencer's MODULATION moves, now or in a later variation
  std::array<bool, VaultParamsMax> t{}; if (!s.seq.on) return t; std::array<VaultSeqLane, VaultSeqLanesMax> l; for (int e = 0; e < (s.seq.modVary ? 8 : 1); ++e) { const int n = vaultSeqLanes(s.seq, s.patch.machine, e, l, s.patch.v.data()); for (int k = 0; k < n; ++k) if (l[size_t(k)].param < VaultParamsMax) t[l[size_t(k)].param] = true; } return t;
}
}
void vaultStickTidy(VaultState &s) {
  auto &t = s.patch.stick; if (t.empty()) return; const auto taken = modulated(s); const int n = vaultMachine(s.patch.machine).params; t.erase(std::remove_if(t.begin(), t.end(), [&](const VaultStick &q) { return q.param < 0 || q.param >= n || taken[size_t(q.param)]; }), t.end()); if (t.empty()) s.patch.stickTurn = 0;
}
bool vaultStickTo(VaultPatch &p, float turn) {
  turn = std::clamp(turn, -1.f, 1.f); if (p.stick.empty() || turn == p.stickTurn) return false;
  for (auto &t : p.stick) { float &v = p.v[size_t(t.param)]; if (v != t.last) t.base = v - p.stickTurn * t.depth; v = t.last = std::clamp(t.base + turn * t.depth, 0.f, 1.f); vaultMoved(p, t.param); } p.stickTurn = turn; return true;
}
int vaultStickDraw(VaultState &s, uint32_t seed) {
  auto &p = s.patch; const auto &k = vaultMachine(p.machine); p.stick.clear(); p.stickTurn = 0; Dice d(seed); const auto taken = modulated(s); struct Free { int param; float depth; }; std::vector<Free> can;
  for (int q = 0; q < k.params; ++q) { const auto &c = k.param[q]; const VaultSway w = k.stick ? k.stick(p.v.data(), q) : k.sway ? k.sway(q) : VaultSway{c.roam, .2f, 0}; if (c.steps || c.roam <= 0 || w.weight <= 0 || taken[size_t(q)] || (k.idle && k.idle(p.v.data(), q))) continue; can.push_back({q, std::min(.75f, w.depth * (1.f + 1.6f * d.f()))}); }
  for (size_t i = can.size(); i > 1; --i) std::swap(can[i - 1], can[size_t(d.of(int(i)))]);
  const int most = std::min(int(can.size()), VaultStickLeast + d.of(VaultStickMost - VaultStickLeast + 1)); int up = 0; for (int i = 0; i < most; ++i) { const float v = p.v[size_t(can[size_t(i)].param)], room = can[size_t(i)].depth; bool way = d.f() < .5f; if (v < .02f || v > .98f) way = (v > .5f) != (d.f() < .5f); up += way; p.stick.push_back({can[size_t(i)].param, v, way ? room : -room, v}); }
  if (most > 1 && (up == 0 || up == most)) p.stick[size_t(d.of(most))].depth *= -1;   // (never all the same way)
  // at neither end is the sound gone, or down to a click: less far, until it is there
  if (most) { double body = 0; const double here = loudness(p, &body); for (int tries = 0; tries < 6; ++tries) { bool heard = true; for (float end : {-1.f, 1.f}) { VaultPatch q = p; vaultStickTo(q, end); double left = 0; heard = heard && loudness(q, &left) > here * .15 && left > body * .1; } if (heard) break; for (auto &t : p.stick) t.depth *= .6f; } }
  return most;
}
void vaultSeqRoll(VaultState &s, int aspects, uint32_t seed) { vaultSeqDraw(s.seq, s.patch.machine, s.patch.recipe, aspects, seed); if (aspects & VaRhythm) hold(s); }

void vaultBlank(VaultState &s, int machine, uint32_t seed, int channel) {
  const uint64_t born = s.born, rev = s.revision; const auto speakers = s.speakers; s = VaultState(); s.born = born; s.revision = rev + 1; s.speakers = speakers; s.seed = seed ? seed : 1;
  vaultDraw(s.patch, machine, -1, s.seed); vaultSeqKeyDraw(s.seq, s.seed); vaultSeqDraw(s.seq, machine, s.patch.recipe, VaAll, s.seed * 0x9e3779b1u + 7); if (const auto &k = vaultMidiKept(machine)) s.midi = *k; else vaultCcDefaults(s.midi, machine); if (channel) s.midi.channel = uint8_t(std::clamp(channel, 0, 16)); s.shelf = std::max(0, machine);
}
std::shared_ptr<const VaultMidi> &vaultMidiKept(int machine) { static std::array<std::shared_ptr<const VaultMidi>, VaultMachinesMost> k; return k[size_t(std::clamp(machine, 0, int(VaultMachinesMost) - 1))]; }
void vaultTake(VaultState &s, const VaultState &o) {
  const bool other = s.patch.machine != o.patch.machine; s.patch = o.patch; s.seed = o.seed; s.level = o.level; s.pan = o.pan; s.delaySend = o.delaySend; s.reverbSend = o.reverbSend; s.reverb = o.reverb; s.delay = o.delay; s.root = o.root; s.scale = o.scale; s.octave = o.octave; s.tempo = o.tempo; s.playing = o.playing; s.seq = o.seq; s.lifeblood = o.lifeblood;
  s.came.clear(); s.learning = false; s.cable = -1; if (other) vaultCcDefaults(s.midi, s.patch.machine); s.at = std::clamp(s.at, 0, std::max(0, vaultMachine(s.patch.machine).params - 1));
}
void vaultSwap(VaultState &s, int machine, uint32_t seed) {
  const int was = s.patch.machine; if (machine == was || machine < 0 || machine >= vaultMachines()) return; if (was >= 0) { auto k = std::make_shared<VaultState>(); vaultTake(*k, s); k->midi = s.midi; s.aside[size_t(was)] = k; }
  const VaultMidi midi = s.midi; if (const auto k = s.aside[size_t(machine)]) { s.patch = k->patch; s.seq = k->seq; s.midi = k->midi; }
  else { s.patch = VaultPatch(); s.patch.stick.clear(); vaultDraw(s.patch, machine, -1, seed); const auto on = s.seq; vaultSeqDraw(s.seq, machine, s.patch.recipe, VaAll, seed * 0x9e3779b1u + 7); s.seq.scale = on.scale; s.seq.root = on.root; if (const auto &m = vaultMidiKept(machine)) s.midi = *m; else vaultCcDefaults(s.midi, machine); }
  s.midi.channel = midi.channel; s.midi.mpe = midi.mpe; s.midi.bend = midi.bend; s.midi.mpeBend = midi.mpeBend; s.midi.pressure = midi.pressure; s.midi.program = midi.program; s.midi.pickup = midi.pickup;
  s.shelf = machine; s.at = vaultMachine(machine).start; s.learning = false; s.cable = -1; s.came.clear(); s.hear.reset(); s.lit.fill(0);
}
std::shared_ptr<const VaultState> vaultKeep(const VaultState &s) { auto k = std::make_shared<VaultState>(); vaultTake(*k, s); return k; }
void vaultRest() { axRest(); fizmoRest(); jd990Rest(); virusRest(); wavestationRest(); }
} // namespace amalthea
