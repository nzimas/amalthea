// SPDX-License-Identifier: GPL-3.0-or-later
// SYNCLA (docs/ATTIC.md): the Synclavier II as an ATTIC source, a whole instrument a unit, each with a patch of its own. The
// instrument is VAULT's (vault_synclavier_dsp.cpp); here only what is around it: who plays it, and where it is heard.
//   STRIKE       a key pressed every EVERY seconds, by CHANCE, and held for LENGTH.
//   STRIKE off   the key stays down. A patch that dies away under it is pressed again.
// PATCH is one of VAULT's recipes, VARIANT a number that moves it away from what it was (0: the recipe to the letter). A patch
// is made ready, its waves too, on a thread of its own: the audio thread asks, goes on with the one it has, and takes the new
// one between two notes. A module just built has its patches from the start (configure).
// Units are placed on the channels as GEN's: unit k of A owns channel c when k mod C == c mod A, SPREAD to the others. A unit
// with several channels plays its left on the even ones and its right on the odd ones; with one, both sides together.
#include "attic_internal.hpp"
#include "core.hpp"
#include "vault_dsp.hpp"
#include "vault_synclavier.hpp"
#include <array>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>
namespace amalthea {
namespace {
const float *recipeValues(int patch) {   // every recipe's, read once
  static const std::vector<VaultPatch> all = [] { std::vector<VaultPatch> a(static_cast<size_t>(AtticSynclaPatches)); for (int r = 0; r < AtticSynclaPatches; ++r) vaultRecall(a[size_t(r)], VmSynclavier, r); return a; }();
  return all[size_t(std::clamp(patch, 0, AtticSynclaPatches - 1))].v.data();
}
} // namespace
const char *atticSynclaPatch(int patch) { return vaultRecipeNameOf(VmSynclavier, std::clamp(patch, 0, AtticSynclaPatches - 1)); }
const char *atticSynclaFamily(int patch) { return vaultRecipeFamily(VmSynclavier, std::clamp(patch, 0, AtticSynclaPatches - 1)); }
bool atticSynclaHolds(int patch) {
  const float *v = recipeValues(patch);
  for (int p = 0; p < SynPartials; ++p) if (synSounds(v, p) && v[synPart(p, SpVolume)] > 0.3f && v[synPart(p, SpVSustain)] > 0.25f) return true;
  return false;
}
float atticSynclaRise(int patch) { return vaultSynclavier().rise(recipeValues(patch)); }

namespace attic {
namespace {
constexpr int SynclaUnits = 8, SynclaVoices = 12;

struct Tone {   // an instrument with a patch in it
  std::unique_ptr<VaultEngine> engine;
  std::array<float, SynclavierParams> v{};
  int patch = -1, variant = -1;
  float decay = 0.5f;   // the DECAY it was last set to
};
Tone makeTone(int patch, int variant) {
  Tone t;
  VaultPatch p;
  if (variant <= 0) vaultRecall(p, VmSynclavier, patch);
  else vaultDraw(p, VmSynclavier, patch, uint32_t(patch) * 1009u + uint32_t(variant) * 0x9e3779b1u);
  t.engine = vaultSynclavierEngine(SynclaVoices);
  for (int k = 0; k < SynclavierParams; ++k) { t.v[size_t(k)] = p.v[size_t(k)]; t.engine->set(k, p.v[size_t(k)], true); }
  float l[VaultBlock], r[VaultBlock];
  t.engine->on(0, 60, 0.8f);   // (its waves made)
  t.engine->render(l, r);
  t.engine->clear();
  t.engine->portamento(false);   // (never a slide between two notes)
  t.patch = patch; t.variant = variant;
  return t;
}

// What a unit waits for. Free -> Asked (audio thread) -> Ready (the maker) -> Free (audio thread, the old instrument left in it).
struct Slot {
  enum State : int { Free, Asked, Ready };
  std::atomic<int> state{Free};
  int patch = 0, variant = 0;
  Tone tone;
};
struct Maker {
  std::mutex m;
  std::condition_variable wake;
  std::vector<std::weak_ptr<Slot>> slots;
  bool started = false;
  void add(const std::shared_ptr<Slot> &s) {
    std::lock_guard<std::mutex> lock(m);
    slots.erase(std::remove_if(slots.begin(), slots.end(), [](const std::weak_ptr<Slot> &w) { return w.expired(); }), slots.end());
    slots.push_back(s);
    if (!started) { started = true; std::thread([this] { run(); }).detach(); }
    wake.notify_one();
  }
  void run() {   // (looks every 10 ms while there is a SYNCLA, so the audio thread never has to signal; asleep with none)
    for (;;) {
      std::vector<std::shared_ptr<Slot>> asked;
      {
        std::unique_lock<std::mutex> lock(m);
        slots.erase(std::remove_if(slots.begin(), slots.end(), [](const std::weak_ptr<Slot> &w) { return w.expired(); }), slots.end());
        if (slots.empty()) wake.wait(lock, [this] { return !slots.empty(); });
        else wake.wait_for(lock, std::chrono::milliseconds(10));
        for (const auto &w : slots) if (auto s = w.lock()) if (s->state.load(std::memory_order_acquire) == Slot::Asked) asked.push_back(std::move(s));
      }
      for (auto &s : asked) { s->tone = makeTone(s->patch, s->variant); s->state.store(Slot::Ready, std::memory_order_release); }
    }
  }
};
Maker &maker() { static Maker *m = new Maker; return *m; }   // (never taken down: its thread outlives main)

struct Unit {
  Tone tone;
  std::shared_ptr<Slot> slot;
  float held[2][VaultBlock] = {};   // a block of the instrument, handed out
  int at = VaultBlock;
  bool live = false;
  float fade = 0, gain = -1;
  float wl[MaxChannels] = {}, wr[MaxChannels] = {};
  float swap = 0;                   // 0 .. 1: in, once a new patch is there
  float wait = 0, left = 0;         // seconds to the next key; what is left of this one
  int id = -1, next = 0;            // the key down
  float note = 60;                  // as it was pressed
  uint32_t chance = 1;
};

class SynclaModule final : public Module {
public:
  void prepare(double rate, int channels) override {
    fs = float(rate);
    C = std::clamp(channels, 1, MaxChannels);
    tune = 12.f * std::log2(VaultRate / fs);   // (it runs at 44.1 kHz: played at another rate, its pitch put right)
    step = float(VaultBlock) / fs;
    mixPrev = -1;
    const auto &d = atticKind(AkSyncla);
    auto index = [&](const char *id) { return atticParamIndex(d, id); };
    pActive = index("active_"); pPitch = index("pitch_"); pPatch = index("patch_"); pVariant = index("variant_"); pFm = index("fm_"); pDecay = index("decay_");
    pStrike = index("strike_"); pEvery = index("every_"); pChance = index("chance_"); pLength = index("length_"); pGain = index("gain_"); pSpread = index("spread_");
    pTranspose = index("transpose"); pLevel = index("global_gain"); pMix = index("mix");
    for (auto &u : unit) {
      u = Unit{};
      u.slot = std::make_shared<Slot>();
      maker().add(u.slot);
      u.chance = chanceSeed() | 1u;
    }
  }
  void configure(const AtticProcessor &p) override {
    const auto &d = atticKind(AkSyncla);
    for (int i = 0; i < SynclaUnits; ++i)
      if (p.v[size_t(atticSlot(d, pActive, i))] > 0) unit[size_t(i)].tone = makeTone(whole(p.v[size_t(atticSlot(d, pPatch, i))], AtticSynclaPatches - 1), whole(p.v[size_t(atticSlot(d, pVariant, i))], AtticSynclaVariants));
  }
  void block(ParamSource &P, Bus &io) override {
    const int n = io.n;
    const auto &def = atticKind(AkSyncla);
    float wet[MaxChannels][Block] = {};
    int order[SynclaUnits], A = 0;
    float before[SynclaUnits];
    for (int i = 0; i < SynclaUnits; ++i) {
      Unit &u = unit[size_t(i)];
      const bool on = P.on(atticSlot(def, pActive, i), i);
      before[i] = u.fade;
      if (!on && u.fade <= 0) {   // (idle: it costs nothing)
        if (u.live && u.tone.engine) u.tone.engine->quiet();
        u.live = false;
        continue;
      }
      if (on && !u.live) {   // switched on: its first key soon, not all of them at once
        u.live = true; u.gain = -1; u.swap = 0; u.id = -1; u.at = VaultBlock;
        u.wait = 0.01f + 0.4f * std::fmod(float(i) * 0.618034f, 1.f);
      }
      u.fade = std::clamp(u.fade + (on ? 50.f : -50.f) * float(n) / fs, 0.f, 1.f);   // (20 ms)
      order[A++] = i;
    }
    const float glide = 1.f / float(std::max(1, int(0.02f * fs)));
    for (int k = 0; k < A; ++k) {
      const int i = order[k];
      Unit &u = unit[size_t(i)];
      auto val = [&](int param) { return P.value(atticSlot(def, param, i), i); };
      Play s;
      s.note = std::clamp(keyNote(P, val(pPitch) + P.value(atticSlot(def, pTranspose), i)), 0.f, 120.f);
      s.patch = whole(val(pPatch), AtticSynclaPatches - 1); s.variant = whole(val(pVariant), AtticSynclaVariants);
      s.fm = std::clamp(val(pFm), 0.f, 1.f); s.decay = std::clamp(val(pDecay), 0.f, 1.f);
      s.strike = P.on(atticSlot(def, pStrike, i), i); s.every = std::max(0.1f, val(pEvery)); s.chance = val(pChance); s.length = std::max(0.02f, val(pLength));
      float l[Block], r[Block];
      for (int j = 0; j < n; ++j) { if (u.at >= VaultBlock) { play(u, s); u.at = 0; } l[j] = u.held[0][u.at]; r[j] = u.held[1][u.at++]; }
      const float db = val(pGain), all = P.value(atticSlot(def, pLevel), i);
      const float to = db <= -40 + 0.01f || all <= -120 + 0.01f ? 0.f : dbToGain(db + all), from = u.gain < 0 ? to : u.gain;
      u.gain = to;
      for (int j = 0; j < n; ++j) {
        const float t = float(j + 1) / float(n), g = (from + (to - from) * t) * (before[i] + (u.fade - before[i]) * t);
        l[j] = std::isfinite(l[j]) ? std::clamp(l[j], -4.f, 4.f) * g : 0.f;
        r[j] = std::isfinite(r[j]) ? std::clamp(r[j], -4.f, 4.f) * g : 0.f;
      }
      float w[MaxChannels];
      spreadTargets(k, A, C, std::clamp(val(pSpread), 0.f, 1.f), w);
      const bool sides = C > 1 && A <= C / 2;   // (two channels or more of its own)
      for (int c = 0; c < C; ++c) {
        const float tl = w[c] * (sides ? (c & 1 ? 0.f : 1.41421356f) : 0.70710678f), tr = w[c] * (sides ? (c & 1 ? 1.41421356f : 0.f) : 0.70710678f);
        const float sl = (tl - u.wl[c]) * glide, sr = (tr - u.wr[c]) * glide;
        float gl = u.wl[c], gr = u.wr[c];
        for (int j = 0; j < n; ++j) { gl += sl; gr += sr; wet[c][j] += gl * l[j] + gr * r[j]; }
        u.wl[c] = gl; u.wr[c] = gr;
      }
    }
    // MIX: the shared dry / wet law
    float in[MaxChannels][Block];
    Bus dry = io;
    for (int c = 0; c < C; ++c) { std::copy(io.ch[c], io.ch[c] + n, in[c]); dry.ch[c] = in[c]; std::copy(wet[c], wet[c] + n, io.ch[c]); }
    const float m = P.value(atticSlot(def, pMix), 0);
    mixDryWet(dry, io, mixPrev < 0 ? m : mixPrev, m);
    mixPrev = m;
  }

private:
  struct Play { float note = 60, fm = 0.5f, decay = 0.5f, every = 1, chance = 1, length = 1; int patch = 0, variant = 0; bool strike = true; };
  static int whole(float v, int most) { return std::clamp(int(std::lround(v)), 0, most); }
  static float roll(Unit &u) { u.chance = u.chance * 1664525u + 1013904223u; return float(u.chance >> 8) / 16777216.f; }
  static void lift(Unit &u) { if (u.id >= 0) u.tone.engine->off(u.id, 0.5f); u.id = -1; }
  void press(Unit &u, const Play &s) {
    VaultEngine &e = *u.tone.engine;
    lift(u);
    if (std::fabs(s.decay - u.tone.decay) > 0.004f) {   // DECAY: every decay of the patch, a quarter as long to four times (a time is the cube of its control)
      u.tone.decay = s.decay;
      const float by = std::exp2(4.f / 3.f * (s.decay - 0.5f));
      for (int p = 0; p < SynPartials; ++p) for (int k : {SpVInitial, SpVFinal, SpHInitial, SpHFinal}) { const int at = synPart(p, k); e.set(at, std::min(1.f, u.tone.v[size_t(at)] * by), false); }
    }
    u.id = u.next; u.next = (u.next + 1) & 63;
    u.note = std::round(s.note);
    e.on(u.id, u.note, 0.65f + 0.35f * roll(u));
    u.left = s.length;
  }
  void play(Unit &u, const Play &s) {   // a block of the instrument
    Slot &q = *u.slot;
    const int state = q.state.load(std::memory_order_acquire);
    const bool other = u.tone.patch != s.patch || u.tone.variant != s.variant;
    if (state == Slot::Free && other) { q.patch = s.patch; q.variant = s.variant; q.state.store(Slot::Asked, std::memory_order_release); }
    const float was = u.swap;
    if (state == Slot::Ready) {   // out (6 ms), then the new one from nothing. (Meanwhile another was asked for: that one next)
      u.swap = std::max(0.f, u.swap - 1.f / 8);
      if (was <= 0 || !u.tone.engine) {
        std::swap(u.tone, q.tone); u.id = -1; u.wait = std::min(u.wait, 0.01f); u.swap = 0;
        q.state.store(Slot::Free, std::memory_order_release);
      }
    } else u.swap = std::min(1.f, u.swap + 1.f / 8);
    float *l = u.held[0], *r = u.held[1];
    if (!u.tone.engine) { std::fill(l, l + VaultBlock, 0.f); std::fill(r, r + VaultBlock, 0.f); u.swap = 0; return; }
    VaultEngine &e = *u.tone.engine;
    u.wait = std::min(u.wait, s.every) - step;
    if (s.strike) {
      if (u.id >= 0 && (u.left -= step) <= 0) lift(u);
      if (u.wait <= 0) { u.wait = std::max(0.05f, u.wait + s.every); if (roll(u) < s.chance) press(u, s); }
    } else if (u.id < 0 && u.wait <= 0) press(u, s);
    if (u.id >= 0) { u.left = std::min(u.left, s.length); e.bend(u.id, s.note - u.note + tune); }
    e.slide(-1, s.fm);
    if (!e.render(l, r)) {
      std::fill(l, l + VaultBlock, 0.f); std::fill(r, r + VaultBlock, 0.f);
      if (!s.strike && u.id >= 0) { lift(u); u.wait = 0.25f; }   // (died away under the key: again)
    }
    if (was < 1 || u.swap < 1) for (int j = 0; j < VaultBlock; ++j) { const float g = was + (u.swap - was) * float(j + 1) / VaultBlock; l[j] *= g; r[j] *= g; }
  }
  float fs = 44100, tune = 0, step = 0.00073f, mixPrev = -1;
  int C = 2;
  std::array<Unit, SynclaUnits> unit;
  int pActive = 0, pPitch = 0, pPatch = 0, pVariant = 0, pFm = 0, pDecay = 0, pStrike = 0, pEvery = 0, pChance = 0, pLength = 0, pGain = 0, pSpread = 0,
      pTranspose = 0, pLevel = 0, pMix = 0;
};
} // namespace
std::unique_ptr<Module> makeSyncla() { return std::make_unique<SynclaModule>(); }
} // namespace attic
} // namespace amalthea
