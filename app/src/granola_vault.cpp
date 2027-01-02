// SPDX-License-Identifier: GPL-3.0-or-later
// VAULT's machines as ENGINEs of GRANOLA's SYNTH (granola_vault.hpp).
#include "granola_vault.hpp"
#include "vault_acxel.hpp"
#include "vault_gendyn.hpp"
#include "vault_luna.hpp"
#include "vault_steam.hpp"
#include "vault_mask1.hpp"
#include "granola_synth.h"
#include "granola_dsp.hpp"
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <iomanip>
#include <istream>
#include <ostream>
#include <string>
namespace amalthea {
static_assert(VaultBlock == 32, "GranolaInstrument's chunk");
namespace {
constexpr int LiveVoices = 6;          // each machine's, played live
constexpr int Room = 450000;           // millionths of the time all of them together may take before a new note is refused
std::atomic<int> taken{0};             // (what they take now)
float riseOf(const VaultPatch &p) { const auto &m = vaultMachine(p.machine); return m.rise ? std::clamp(m.rise(p.v.data()), 0.f, 8.f) : 0.f; }
struct GranolaFlush {   // denormals in the tails cost hundreds of cycles each on the A53
#if defined(__aarch64__)
  uint64_t previous = 0;
  GranolaFlush() { asm volatile("mrs %0, fpcr" : "=r"(previous)); const uint64_t v = previous | (uint64_t(1) << 24); asm volatile("msr fpcr, %0" ::"r"(v)); }
  ~GranolaFlush() { asm volatile("msr fpcr, %0" ::"r"(previous)); }
#else
  GranolaFlush() {}
#endif
};
void dress(VaultEngine &e, const VaultPatch &p, int root, int scale) { for (int k = 0; k < VaultSounds; ++k) e.sound(k, p.sound[size_t(k)].get()); e.key(scale >= 0 ? scaleMask(scale) : 0, root); for (int k = 0; k < vaultMachine(p.machine).params; ++k) e.set(k, p.v[size_t(k)], true); e.clear(); e.settle(); }
} // namespace

// ---------------------------------------------------------------- the tone
bool granolaSameTone(const GranolaSynth &a, const GranolaSynth &b) {
  if (a.tone == b.tone) return true; if (!a.tone || !b.tone) return false; const auto &x = *a.tone, &y = *b.tone;
  return x.machine == y.machine && x.recipe == y.recipe && x.made == y.made && x.sound == y.sound && std::equal(x.v.begin(), x.v.begin() + vaultMachine(x.machine).params, y.v.begin());
}
int granolaSynthKind(const GranolaSynth &s) { return s.engine == GeVault ? 2 + (s.tone ? s.tone->machine : 0) : s.engine == GeMetalbox ? 1 : s.engine == GeCorpus ? GranolaCorpusKind : 0; }
int granolaVaultMachine(const GranolaSynth &s) { return s.engine == GeVault && s.tone ? s.tone->machine : -1; }
void granolaSetTone(GranolaSynth &s, VaultPatch p) { p.stick.clear(); p.stickTurn = 0; s.recipe = p.recipe; s.tone = std::make_shared<const VaultPatch>(std::move(p)); }
int granolaVaultStyle(const GranolaSynth &s) {
  if (!s.tone) return GsyKeys;
  const std::string f = vaultRecipeFamily(s.tone->machine, s.recipe); if (s.tone->machine == VmAcxel) { if (f == "STRUCK") return GsyMetal; if (f == "INNER RHYTHM") return GsyDrone; if (f == "SEQUENCES") return GsyPluck; } if (s.tone->machine == VmGendyn) { if (f == "TORN" || f == "SWARMS") return GsyTexture; if (f == "OSTINATI") return GsyDrone; if (f == "CHAINS") return GsyLead; } if (s.tone->machine == VmSteam) { if (f == "FLUTES" || f == "REEDS") return GsyLead; if (f == "WINDS" || f == "BROKEN") return GsyTexture; if (f == "STRUCK") return GsyMetal; } if (s.tone->machine == VmLuna && (f == "RHYTHM MACHINES" || f == "FIVE OVER FOUR" || f == "LOGIC NOISE")) return GsyTexture; if (s.tone->machine == VmMask1 && f == "WALKS") return riseOf(*s.tone) > .35f ? GsyPad : GsyLead; auto has = [&](std::initializer_list<const char *> l) { for (auto *w : l) if (f.find(w) != std::string::npos) return true; return false; };
  if (has({"BASS"})) return GsyBass; if (has({"DRONE", "PLAYS ITSELF"})) return GsyDrone; if (has({"PAD", "STRING", "VOICE", "CHOIR"})) return GsyPad;
  if (has({"BELL", "GLASS", "CHIME", "GONG", "PLATE", "METAL", "RING"})) return GsyBell; if (has({"LEAD", "SOLO", "WIND", "BRASS"})) return GsyLead;
  if (has({"PERCUSSION", "DRUM"})) return GsyMetal; if (has({"PLUCK", "FUNK", "SEQUENCE", "SAMPLE AND HOLD", "ARPEGGIO"})) return GsyPluck;
  if (has({"EFFECT", "ATMOSPHERE", "TEXTURE", "FROZEN", "FRAME", "MACHINE"})) return GsyTexture; return riseOf(*s.tone) > .35f ? GsyPad : GsyKeys;
}
int granolaVaultOctave(const GranolaSynth &s) {
  if (!s.tone) return 0; const auto &p = vaultPhrase(s.tone->machine, s.recipe); if (!p.notes) return 0; int low = 127; for (int k = 0; k < p.notes; ++k) low = std::min<int>(low, p.note[k].note);
  return std::clamp(int(std::lround((low - 48) / 12.)), -2, 2);
}

GranolaVaultFit granolaVaultFit(const GranolaSynth &s, int root, int scale) {
  GranolaVaultFit f; if (!s.tone) return f; GranolaFlush flush; const bool told = vaultMachine(s.tone->machine).rise; f.hold = std::max(1, int(riseOf(*s.tone) * 1.15f * VaultRate)); const int base = 48 + root + 12 * (granolaVaultOctave(s) + s.line.octave), window = int(VaultControlRate / 20);
  for (int up = 0; up < 3; ++up) {
    auto e = vaultEngine(s.tone->machine); if (!e) return f; dress(*e, *s.tone, root, scale); for (int k = 0; k < 2; ++k) e->on(k, float(std::clamp(base + 12 * up + 7 * k, 24, 108)), .7f);
    std::vector<float> level; float l[VaultBlock], r[VaultBlock], most = 0; const int blocks = told ? std::min(f.hold / VaultBlock, int(VaultControlRate * 4)) + int(VaultControlRate) : int(VaultControlRate * 4);
    for (int b = 0; b < blocks; ++b) { if (b % window == 0) level.push_back(0); if (e->render(l, r)) for (int i = 0; i < VaultBlock; ++i) level.back() = std::max(level.back(), std::fabs(l[i]) + std::fabs(r[i])); most = std::max(most, level.back()); }
    if (most < .02f) continue; f.lift = up; if (!told) { size_t k = 0; while (level[k] < most * .5f) ++k; if (k > 2) f.hold = std::max(f.hold, int(float(k + 1) / 20 * VaultRate)); } return f;
  }
  return f;
}

// ---------------------------------------------------------------- the line, for the grains
void granolaVaultRender(const GranolaSynth &s, int root, const std::vector<GranolaVaultNote> &notes, float *stereo, int frames, int scale) {
  std::fill(stereo, stereo + size_t(frames) * 2, 0.f); if (!s.tone) return; GranolaFlush flush; auto e = vaultEngine(s.tone->machine); if (!e) return; dress(*e, *s.tone, root, scale);
  struct Turn { int at; int id; float note, velocity; }; std::vector<Turn> turn; const auto fit = granolaVaultFit(s, root, scale); const int hold = fit.hold; int id = 0;
  for (const auto &n : notes) { const int len = std::max({n.length, hold, 1}); turn.push_back({n.start, id, float(std::min(n.note + 12 * fit.lift, 120)), float(n.velocity) / 127}); turn.push_back({n.start + len, id, -1, 0}); id = (id + 1) % 2048; }
  std::stable_sort(turn.begin(), turn.end(), [](const Turn &a, const Turn &b) { return a.at != b.at ? a.at < b.at : a.note < b.note; });   // (a key comes up before the next goes down)
  size_t k = 0; float l[VaultBlock], r[VaultBlock];
  const float bpm = float(granolaSynthTempo(s));
  for (int at = 0; at < frames; at += VaultBlock) {
    e->beat(double(at) / VaultRate * bpm / 15, bpm);
    for (; k < turn.size() && turn[k].at < at + VaultBlock; ++k) { if (turn[k].note < 0) e->off(turn[k].id, .5f); else e->on(turn[k].id, turn[k].note, turn[k].velocity); }
    if (e->render(l, r)) for (int i = 0; i < std::min(VaultBlock, frames - at); ++i) { stereo[(at + i) * 2] = std::isfinite(l[i]) ? l[i] : 0; stereo[(at + i) * 2 + 1] = std::isfinite(r[i]) ? r[i] : 0; }
  }
  const int fade = std::min(frames, int(VaultRate));   // (what still rings at the very end is not cut)
  for (int i = 0; i < fade; ++i) { const float g = float(i) / float(fade); stereo[(frames - 1 - i) * 2] *= g; stereo[(frames - 1 - i) * 2 + 1] *= g; }
}

// ---------------------------------------------------------------- played live
GranolaVaultVoice::GranolaVaultVoice(const GranolaSynth &s, int root, int scale) { if (!s.tone) return; engine = vaultEngine(s.tone->machine); if (!engine) return; engine->voices(LiveVoices); tone = s.tone; dress(*engine, *s.tone, root, scale); const auto fit = granolaVaultFit(s, root, scale); hold = fit.hold; lift = fit.lift; }
GranolaVaultVoice::~GranolaVaultVoice() { taken.fetch_sub(share, std::memory_order_relaxed); }
void GranolaVaultVoice::push(const Event &e) { int i = events++; while (i > 0 && (queue[size_t(i - 1)].at > e.at || (queue[size_t(i - 1)].at == e.at && queue[size_t(i - 1)].note >= 0 && e.note < 0 && queue[size_t(i - 1)].id != e.id))) { queue[size_t(i)] = queue[size_t(i - 1)]; --i; } queue[size_t(i)] = e; }
bool GranolaVaultVoice::note(int delay, int length, int note, int velocity) {
  if (!engine || events + 2 > int(queue.size())) return false; if (share && taken.load(std::memory_order_relaxed) > Room) return false;
  const int id = next; next = (next + 1) % 2048; const int64_t at = clock + std::max(0, delay); push({at, int16_t(id), int8_t(std::min(note + 12 * lift, 120)), float(velocity) / 127}); push({at + std::max({length, hold, 1}), int16_t(id), -1, 0}); return true;
}
void GranolaVaultVoice::block(float *o) {
  if (!engine) { std::fill(o, o + VaultBlock * 2, 0.f); return; }
  int done = 0; for (; done < events && queue[size_t(done)].at < clock + VaultBlock; ++done) { const auto &e = queue[size_t(done)]; if (e.note < 0) engine->off(e.id, .5f); else engine->on(e.id, float(e.note), e.velocity); }
  if (done) { std::copy(queue.begin() + done, queue.begin() + events, queue.begin()); events -= done; } clock += VaultBlock;
  const auto from = std::chrono::steady_clock::now(); sounding = engine->render(left, right);
  const float spent = std::chrono::duration<float>(std::chrono::steady_clock::now() - from).count() * VaultControlRate * 1e6f; const int was = share; share = sounding ? int(float(share) + (std::min(spent, 1e6f) - float(share)) * .01f) + 1 : 0; taken.fetch_add(share - was, std::memory_order_relaxed);
  for (int i = 0; i < VaultBlock; ++i) { o[i * 2] = sounding && std::isfinite(left[i]) ? left[i] : 0; o[i * 2 + 1] = sounding && std::isfinite(right[i]) ? right[i] : 0; }
}
void GranolaVaultVoice::release() { events = 0; if (engine) engine->letGo(); }
void GranolaVaultVoice::quiet() { events = 0; if (engine && sounding) engine->quiet(); sounding = false; taken.fetch_sub(share, std::memory_order_relaxed); share = 0; }

// ---------------------------------------------------------------- in a session: by names, so that machines and recipes may be added and moved
void granolaWriteTone(std::ostream &o, const GranolaSynth &s) {
  const auto &p = *s.tone; const auto &m = vaultMachine(p.machine); int n = 0; for (int k = 0; k < m.params; ++k) n += p.v[size_t(k)] != m.param[k].def; const auto was = o.precision(9);
  o << ' ' << std::quoted(std::string(m.name)) << ' ' << std::quoted(std::string(vaultRecipeNameOf(p.machine, p.recipe))) << ' ' << p.seed << ' ' << p.made << ' ' << n; for (int k = 0; k < m.params; ++k) if (p.v[size_t(k)] != m.param[k].def) o << ' ' << m.param[k].id << ' ' << (p.v[size_t(k)] < 1e-30f ? 0.f : p.v[size_t(k)]); o.precision(was);
}
bool granolaReadTone(std::istream &l, GranolaSynth &s) {   // a machine this build does not have: false (the track loads without it)
  std::string machine, recipe, id; int n = 0; VaultPatch p; if (!(l >> std::quoted(machine) >> std::quoted(recipe) >> p.seed >> p.made >> n)) return false; const int m = vaultMachineOf(machine); if (m < 0) return false; const auto &t = vaultMachine(m);
  vaultRecall(p, m, 0); if (const int r = vaultRecipeOf(m, recipe); r >= 0) p.recipe = r; for (int k = 0; k < t.params; ++k) p.v[size_t(k)] = t.param[k].def;
  for (float v = 0; n > 0 && l >> id >> v; --n) { const int k = vaultParamOf(m, id); if (k >= 0 && std::isfinite(v)) p.v[size_t(k)] = std::clamp(v, 0.f, 1.f); } granolaSetTone(s, std::move(p)); return true;
}
} // namespace amalthea
