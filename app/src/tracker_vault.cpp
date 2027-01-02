// SPDX-License-Identifier: GPL-3.0-or-later
// FIZMO, JD-990, ACXEL, GENDYN and STEAMPIPE as TRACKER instruments (tracker_vault.hpp).
#include "tracker_vault.hpp"
#include "granola_vault.hpp"
#include "vault_acxel.hpp"
#include "vault_fizmo.hpp"
#include "vault_gendyn.hpp"
#include "vault_jd990.hpp"
#include "vault_steam.hpp"
extern "C" {
#include "eng.h"
}
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstring>
#include <mutex>
#include <thread>
#include <vector>
namespace amalthea {
static_assert(ENG_BLK == VaultBlock, "a voice's block is the machine's");
namespace {
// What an instrument is made with. known: recipes a seed chooses from, never more, or saved seeds would mean other sounds.
struct Behind { int engine, machine, known; uint32_t salt; bool (*there)(); };
constexpr Behind Machines[] = {{FizmoEngine, VmFizmo, 228, 0x46495a4du, fizmoThere}, {Jd990Engine, VmJd990, 226, 0x4a443939u, jd990There}, {AcxelEngine, VmAcxel, 285, 0x4143584cu, acxelThere}, {GendynEngine, VmGendyn, 224, 0x47454e44u, gendynThere}, {SteamEngine, VmSteam, 138, 0x53544541u, steamThere}};
const Behind &behind(int machine) { for (const auto &b : Machines) if (b.machine == machine) return b; return Machines[0]; }
constexpr int Fade = 8;         // blocks a machine takes to fall silent before it is thrown away
constexpr int Patience = 4000;  // blocks an auditioned note waits for its machine
constexpr int LongestHold = 2 * 44100;
struct Cooked { uint32_t seed; int32_t vault; };
uint32_t stir(uint32_t x) { x ^= x >> 16; x *= 0x7feb352du; x ^= x >> 15; x *= 0x846ca68bu; return x ^ x >> 16; }
struct Families { std::vector<std::vector<int>> recipe; std::vector<std::string> name; };
const Families &families(int machine) {
  static const auto all = [] { std::array<Families, std::size(Machines)> a; for (size_t i = 0; i < a.size(); ++i) { Families &o = a[i]; for (const auto &v : vaultFamilies(Machines[i].machine)) { std::vector<int> r; for (int k : v.recipe) if (k < Machines[i].known) r.push_back(k); std::sort(r.begin(), r.end()); if (!r.empty()) { o.recipe.push_back(r); o.name.push_back(v.name); } } } return a; }();
  return all[size_t(&behind(machine) - Machines)];
}
int familyOf(int machine, uint32_t seed) { return int(stir(seed ^ behind(machine).salt) % uint32_t(families(machine).recipe.size())); }
enum State : int { Free, Making, Ready, Leaving, Gone };   // Leaving: the callback lets go of it; Gone: it has
}
int trackerVaultMachine(int engine) { for (const auto &b : Machines) if (b.engine == engine) return b.machine; return -1; }
int trackerVaultRecipe(int machine, uint32_t seed) { const auto &r = families(machine).recipe[size_t(familyOf(machine, seed))]; return r[stir(seed ^ 0x9e3779b9u) % r.size()]; }
struct TrackerVaultVoice {   // in a voice's own storage: plain bytes
  TrackerVault *pool; uint32_t token, seed; int track, vault, machine, patience, note, velocity; bool chord, audition, held;
};
static_assert(sizeof(TrackerVaultVoice) <= ENG_V_MAX);

struct TrackerVault::Impl {
  struct Machine {
    std::atomic<int> state{Free}; int track = -1, vault = -1; uint32_t seed = 0;   // (written while Making, read once Ready)
    std::unique_ptr<GranolaVaultVoice> voice;
    uint32_t token = 0; int64_t heard = -9; int fade = 0, held = 0, due = -1;   // the callback's: who plays it, when last, how long its notes have been on, when they go off
  };
  struct Want { int track, vault; uint32_t seed; bool operator==(const Want &o) const { return track == o.track && vault == o.vault && seed == o.seed; } };
  std::array<Machine, TrackerVaultTracks + 1> machine; int64_t clock = 0;
  std::mutex mutex; std::condition_variable wake; std::vector<Want> wanted; bool exit = false; std::thread worker;
  ~Impl() { { std::lock_guard<std::mutex> l(mutex); exit = true; } wake.notify_all(); if (worker.joinable()) worker.join(); }
  bool have(const Want &w) const { for (const auto &m : machine) if (m.state.load(std::memory_order_acquire) == Ready && Want{m.track, m.vault, m.seed} == w) return true; return false; }
  void work() {
    std::unique_lock<std::mutex> l(mutex);
    while (!exit) {
      bool busy = false; for (auto &m : machine) { if (m.state.load(std::memory_order_acquire) == Gone) { m.voice.reset(); m.state.store(Free, std::memory_order_release); } busy |= m.state.load() == Leaving; }
      const Want *next = nullptr; for (const auto &w : wanted) if (!next && !have(w)) next = &w;
      // what nobody wants goes; a track's old sound stays until its new one is there, unless its place is needed
      Machine *place = nullptr, *old = nullptr;
      for (auto &m : machine) {
        const int s = m.state.load(std::memory_order_acquire); if (s == Free) { place = &m; continue; } if (s != Ready || std::find(wanted.begin(), wanted.end(), Want{m.track, m.vault, m.seed}) != wanted.end()) continue;
        bool pending = false; for (const auto &w : wanted) pending |= w.track == m.track && !have(w); if (pending) old = &m; else { m.state.store(Leaving, std::memory_order_release); busy = true; }
      }
      if (next && !place && old && !busy) { old->state.store(Leaving, std::memory_order_release); busy = true; }
      if (!next || !place) { if (busy || next) wake.wait_for(l, std::chrono::milliseconds(20)); else wake.wait(l); continue; }
      const Want w = *next; place->track = w.track; place->vault = w.vault; place->seed = w.seed; place->state.store(Making, std::memory_order_release); l.unlock();
      GranolaSynth s; s.engine = GeVault; VaultPatch p; vaultRecall(p, w.vault, trackerVaultRecipe(w.vault, w.seed)); granolaSetTone(s, std::move(p)); auto v = std::make_unique<GranolaVaultVoice>(s, 0);
      l.lock(); place->voice = std::move(v); place->fade = Fade; place->held = 0; place->due = -1; place->state.store(Ready, std::memory_order_release); wake.notify_all();
    }
  }
  Machine *of(int track, int vault, uint32_t seed, bool any) { Machine *other = nullptr; for (auto &m : machine) if (m.state.load(std::memory_order_acquire) == Ready && m.track == track) { if (m.vault == vault && m.seed == seed) return &m; other = &m; } return any ? other : nullptr; }
  void strike(TrackerVaultVoice &v, Machine &m) {
    const bool mine = v.machine >= 0 && &machine[size_t(v.machine)] == &m && v.token == m.token;
    if (!mine) { v.machine = int(&m - machine.data()); v.token = ++m.token; if (clock - m.heard > 1) m.voice->quiet(); }   // (what it held when nobody listened any more is not heard now)
    if (!v.chord) m.voice->release(); m.voice->note(0, 1 << 28, std::clamp(v.note, 0, 119), std::clamp(v.velocity, 1, 127)); m.held = 0; m.due = -1; m.heard = clock; v.patience = 0; if (v.audition && !v.held) m.due = std::min(m.voice->holds(), LongestHold);
  }
};
TrackerVault::TrackerVault() : impl(std::make_unique<Impl>()) {}
TrackerVault::~TrackerVault() = default;
int trackerVaultInUse(const Project &p, int track) {
  int n = 0;
  for (int t = 0; t < Tracks; ++t) if (t != track) for (int r = 0; r < columnLength(p.tracks[size_t(t)], 1); ++r) { const auto &s = p.tracks[size_t(t)].steps[size_t(r)]; const int slot = s.instrument < Instruments ? int(s.instrument) : int(p.tracks[size_t(t)].instrument); if (trackerVaultMachine(trackPatch(p, t, slot).engine) >= 0) { ++n; break; } }
  return n;
}
void TrackerVault::want(const Project &p, int auditionTrack, const Step *audition) {
  std::vector<Impl::Want> w;
  auto add = [&](int t, int slot, size_t most) { if (slot >= Instruments) slot = p.tracks[size_t(t)].instrument; const auto &q = trackPatch(p, t, slot); const int vault = trackerVaultMachine(q.engine); if (vault < 0 || w.size() >= most || !behind(vault).there()) return; for (const auto &o : w) if (o.track == t) return; w.push_back({t, vault, q.seed}); };   // (one sound a track: its first)
  for (int t = 0; t < Tracks; ++t) { const auto &tr = p.tracks[size_t(t)]; bool notes = false; for (int r = 0; r < columnLength(tr, 0); ++r) notes |= tr.steps[size_t(r)].note >= 0; if (!notes && int(tr.instrument) < Instruments && trackerVaultMachine(trackPatch(p, t, tr.instrument).engine) < 0) continue; for (int r = 0; r < columnLength(tr, 1); ++r) add(t, tr.steps[size_t(r)].instrument, TrackerVaultTracks); }
  if (audition && auditionTrack >= 0 && auditionTrack < Tracks) add(auditionTrack, audition->instrument, TrackerVaultTracks + 1);
  std::lock_guard<std::mutex> l(impl->mutex); if (w == impl->wanted) return; impl->wanted = std::move(w); if (!impl->worker.joinable()) impl->worker = std::thread([i = impl.get()] { i->work(); }); impl->wake.notify_all();
}
bool TrackerVault::wait(int ms) {
  std::unique_lock<std::mutex> l(impl->mutex); const auto end = std::chrono::steady_clock::now() + std::chrono::milliseconds(ms);
  auto all = [&] { for (const auto &w : impl->wanted) if (!impl->have(w)) return false; return true; };
  while (!all()) if (impl->wake.wait_until(l, end) == std::cv_status::timeout) return all(); return true;
}
void TrackerVault::block(float bpm) {
  auto &I = *impl; ++I.clock;
  for (auto &m : I.machine) { const int s = m.state.load(std::memory_order_acquire); if (s == Ready) { if (I.clock - m.heard <= 1) m.voice->tempo(bpm); } else if (s == Leaving && (I.clock - m.heard > 1 || --m.fade <= 0)) { ++m.token; m.state.store(Gone, std::memory_order_release); } }
}
void TrackerVault::bind(void *data, int track, bool chord, bool audition) {
  TrackerVaultVoice v; std::memcpy(&v, data, sizeof v); if (v.pool != this || v.track != track) { v = {}; v.machine = -1; } v.pool = this; v.track = track; v.chord = chord; v.audition = audition; std::memcpy(data, &v, sizeof v);
}

namespace {
template <int Vault> void cook(void *out, const int32_t *val) { new (out) Cooked{uint32_t(val[0]), Vault}; }
void reset(void *data) { std::memset(data, 0, sizeof(TrackerVaultVoice)); }
void on(void *data, const void *patch, int32_t note16, int velocity) {
  auto &v = *static_cast<TrackerVaultVoice *>(data); if (!v.pool) return; v.seed = static_cast<const Cooked *>(patch)->seed; v.vault = static_cast<const Cooked *>(patch)->vault; v.note = note16 >> 16; v.velocity = velocity; v.held = true;
  auto &I = *v.pool->impl; if (auto *m = I.of(v.track, v.vault, v.seed, !v.audition)) I.strike(v, *m); else { v.machine = -1; v.patience = v.audition ? Patience : 0; }
}
void off(void *data, const void *, int32_t) {
  auto &v = *static_cast<TrackerVaultVoice *>(data); if (!v.pool) return; v.held = false; if (v.machine < 0) return; auto &m = v.pool->impl->machine[size_t(v.machine)];
  if (m.token == v.token && m.due < 0) m.due = std::max(m.held, std::min(m.voice->holds(), LongestHold));   // (a sound that rises slowly is heard before it goes)
}
int render(void *data, const void *, int32_t *l, int32_t *r) {
  auto &v = *static_cast<TrackerVaultVoice *>(data); if (!v.pool) return 0; auto &I = *v.pool->impl;
  if (v.machine < 0) { if (v.patience <= 0) return 0; if (auto *m = I.of(v.track, v.vault, v.seed, false)) I.strike(v, *m); else { --v.patience; return 1; } }
  auto &m = I.machine[size_t(v.machine)]; const int s = m.state.load(std::memory_order_acquire); if (m.token != v.token || (s != Ready && s != Leaving)) return 0;
  if (m.due >= 0 && m.held >= m.due) { m.voice->release(); m.due = -1; } m.held = std::min(m.held + ENG_BLK, 1 << 28); m.heard = I.clock;
  float o[ENG_BLK * 2]; m.voice->block(o); const float to = s == Leaving ? float(m.fade - 1) / Fade : 1, from = s == Leaving ? float(m.fade) / Fade : 1;
  for (int i = 0; i < ENG_BLK; ++i) { const float g = (from + (to - from) * float(i + 1) / ENG_BLK) * 32768 * .75f; l[i] = int32_t(std::clamp(o[i * 2], -4.f, 4.f) * g); r[i] = int32_t(std::clamp(o[i * 2 + 1], -4.f, 4.f) * g); }
  return v.held || m.due >= 0 || m.voice->active();
}
}
} // namespace amalthea
extern "C" const eng_t ENG_FIZMO = {"FIZMO", "ENSONIQ TRANSWAVES", 0, 1, 0, 0, nullptr, nullptr, nullptr, nullptr, sizeof(amalthea::TrackerVaultVoice), sizeof(amalthea::Cooked), nullptr, amalthea::cook<amalthea::VmFizmo>, amalthea::reset, amalthea::on, amalthea::off, amalthea::render};
extern "C" const eng_t ENG_JD990 = {"JD-990", "ROLAND JD-990", 0, 1, 0, 0, nullptr, nullptr, nullptr, nullptr, sizeof(amalthea::TrackerVaultVoice), sizeof(amalthea::Cooked), nullptr, amalthea::cook<amalthea::VmJd990>, amalthea::reset, amalthea::on, amalthea::off, amalthea::render};
extern "C" const eng_t ENG_ACXEL = {"ACXEL", "TECHNOS ACXEL", 0, 1, 0, 0, nullptr, nullptr, nullptr, nullptr, sizeof(amalthea::TrackerVaultVoice), sizeof(amalthea::Cooked), nullptr, amalthea::cook<amalthea::VmAcxel>, amalthea::reset, amalthea::on, amalthea::off, amalthea::render};
extern "C" const char *amalthea_acxel_family(unsigned seed) { return amalthea::families(amalthea::VmAcxel).name[size_t(amalthea::familyOf(amalthea::VmAcxel, seed))].c_str(); }
extern "C" const eng_t ENG_GENDYN = {"GENDYN", "GENDYN", 0, 1, 0, 0, nullptr, nullptr, nullptr, nullptr, sizeof(amalthea::TrackerVaultVoice), sizeof(amalthea::Cooked), nullptr, amalthea::cook<amalthea::VmGendyn>, amalthea::reset, amalthea::on, amalthea::off, amalthea::render};
extern "C" const char *amalthea_gendyn_family(unsigned seed) { return amalthea::families(amalthea::VmGendyn).name[size_t(amalthea::familyOf(amalthea::VmGendyn, seed))].c_str(); }
extern "C" const eng_t ENG_STEAM = {"STEAMPIPE", "STEAMPIPE", 0, 1, 0, 0, nullptr, nullptr, nullptr, nullptr, sizeof(amalthea::TrackerVaultVoice), sizeof(amalthea::Cooked), nullptr, amalthea::cook<amalthea::VmSteam>, amalthea::reset, amalthea::on, amalthea::off, amalthea::render};
extern "C" const char *amalthea_steam_family(unsigned seed) { return amalthea::families(amalthea::VmSteam).name[size_t(amalthea::familyOf(amalthea::VmSteam, seed))].c_str(); }
extern "C" const char *amalthea_fizmo_family(unsigned seed) { return amalthea::fizmoThere() ? amalthea::families(amalthea::VmFizmo).name[size_t(amalthea::familyOf(amalthea::VmFizmo, seed))].c_str() : "NO FILES"; }
extern "C" const char *amalthea_jd990_family(unsigned seed) { return amalthea::jd990There() ? amalthea::families(amalthea::VmJd990).name[size_t(amalthea::familyOf(amalthea::VmJd990, seed))].c_str() : "NO FILES"; }
