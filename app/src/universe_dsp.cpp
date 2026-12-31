// SPDX-License-Identifier: GPL-3.0-or-later
// UNIVERSE's engine and its way to the speakers (universe_dsp.hpp).
#include "universe_dsp.hpp"
#include "core.hpp"
#include "studio_recorder.hpp"
#include "biofield_reverb.hpp"
#include "universe_out.hpp"
#include <chrono>
namespace amalthea {
using namespace uni;
namespace {
struct FlushDenormals {
#if defined(__aarch64__)
  uint64_t previous = 0;
  FlushDenormals() { asm volatile("mrs %0, fpcr" : "=r"(previous)); uint64_t v = previous | (uint64_t(1) << 24); asm volatile("msr fpcr, %0" ::"r"(v)); }
  ~FlushDenormals() { asm volatile("msr fpcr, %0" ::"r"(previous)); }
#endif
};
std::atomic<int> blown{0};
int keyedIn(uint16_t mask, int root, int s) { Host h; h.mask = mask; h.root = root; return keyed(h, s); }
} // namespace

class UniEngine {
 public:
  std::array<std::unique_ptr<Mod>, UniModulesMax> mod; std::array<uint32_t, UniModulesMax> uid{};
  std::array<UniCable, UniCablesMax> cable{}; std::array<Plug *, UniCablesMax> plug{};
  std::array<int8_t, UniModulesMax> order{}; std::array<bool, UniModulesMax> rooted{}, steady{}; int mods = 0, cables = 0, run_ = 0;
  Host h; float evolve = .5f, cost = 0, fade = 4; bool inherits = false; uint32_t seed = 1;
  float g = 1, dip = 1, dipTo = 1;                       // the crossfade's gain, the dip's
  float lev = 1, ms = 0, age = 0, lpL = 0, lpR = 0, outGain = 1, brightness = 0, air = 0, airL = 0, airR = 0; bool primed = false;
  // EVOLVE
  Rng er; float left = 0; uint32_t section = 0;
  Output *out = nullptr; Scope *scope = nullptr;
  float shade = 1;                                       // FORM's: put on after the leveller, or its climax would be levelled away

  static std::unique_ptr<UniEngine> build(const UniPatch &p, const std::vector<uint32_t> &keep) {
    auto e = std::make_unique<UniEngine>(); e->mods = int(p.mod.size()); e->inherits = !keep.empty(); e->evolve = p.evolve; e->cost = uniPatchCost(p);
    for (int k = 0; k < e->mods; ++k) { const auto &m = p.mod[size_t(k)]; e->uid[size_t(k)] = m.uid; e->seed = e->seed * 31 + m.seed + uint32_t(m.kind); if (std::find(keep.begin(), keep.end(), m.uid) == keep.end()) { auto x = makeMod(m.kind, m.seed, m.source); x->uid = m.uid; for (int j = 0; j < UniParams; ++j) x->aim[size_t(j)] = x->base[size_t(j)] = m.v[size_t(j)]; for (float &s : x->seen) s = -9; e->mod[size_t(k)] = std::move(x); } }
    e->cables = std::min(int(p.cable.size()), UniCablesMax); for (int k = 0; k < e->cables; ++k) e->cable[size_t(k)] = p.cable[size_t(k)];
    { const auto v = uniSteady(p); for (int k = 0; k < e->mods; ++k) e->steady[size_t(k)] = v[size_t(k)] && p.mod[size_t(k)].kind != UkTape && p.mod[size_t(k)].kind != UkGrains; }   // (a sample has silences of its own)
    e->er.s = (e->seed * 2654435761u) | 1; e->left = 10 + 14 * e->er.uni();
    // the order they run in: back from OUTPUT, every module after what feeds it; a loop is cut where it closes
    std::array<uint8_t, UniModulesMax> seen{}; int at = 0;
    std::vector<std::pair<int, int>> st; std::vector<std::vector<int>> before(static_cast<size_t>(e->mods)); for (auto &q : p.cable) before[size_t(q.to)].push_back(q.from);
    for (int k = 0; k < e->mods; ++k) if (p.mod[size_t(k)].kind == UkOut || p.mod[size_t(k)].kind == UkScope) { if (seen[size_t(k)]) continue; st.push_back({k, 0}); seen[size_t(k)] = 1;
      while (!st.empty()) { auto &t = st.back(); if (t.second < int(before[size_t(t.first)].size())) { const int n = before[size_t(t.first)][size_t(t.second++)]; if (!seen[size_t(n)]) { seen[size_t(n)] = 1; st.push_back({n, 0}); } } else { e->order[size_t(at++)] = int8_t(t.first); st.pop_back(); } } }
    e->run_ = at; return e;   // (what leads nowhere does not run)
  }
  // The modules it keeps, from the engine sounding (audio thread; nothing is allocated).
  void take(UniEngine &from) {
    for (int k = 0; k < mods; ++k) if (!mod[size_t(k)]) for (int j = 0; j < from.mods; ++j) if (from.mod[size_t(j)] && from.uid[size_t(j)] == uid[size_t(k)]) { std::swap(mod[size_t(k)], from.mod[size_t(j)]); break; }
    h = from.h; g = from.g; lev = from.lev; ms = from.ms; age = std::min(from.age, 1.f); primed = from.primed; left = from.left; shade = from.shade; section = from.section; er = from.er;
  }
  bool whole() const { for (int k = 0; k < mods; ++k) if (!mod[size_t(k)]) return false; return true; }
  void wire() {
    out = nullptr; scope = nullptr;
    for (int k = 0; k < mods; ++k) { auto &m = *mod[size_t(k)]; m.h = &h; m.ins.fill(0); m.knobIns.fill(0); m.used = 0; if (m.kind == UkOut) out = static_cast<Output *>(&m); if (m.kind == UkScope) scope = static_cast<Scope *>(&m); }
    for (int k = 0; k < cables; ++k) {
      const auto &q = cable[size_t(k)]; auto &a = *mod[size_t(q.from)], &b = *mod[size_t(q.to)]; plug[size_t(k)] = nullptr; a.used |= uint8_t(1 << q.out);
      if (q.in < UniKnob) { auto &n = b.ins[size_t(q.in)]; if (n < 6) { plug[size_t(k)] = &b.in[size_t(q.in)][n]; ++n; } } else { auto &n = b.knobIns[size_t(q.in - UniKnob)]; if (n < 4) { plug[size_t(k)] = &b.knobIn[size_t(q.in - UniKnob)][n]; ++n; } }
      if (plug[size_t(k)]) *plug[size_t(k)] = Plug{&a.out[size_t(q.out)], q.depth};
    }
    for (int k = 0; k < mods; ++k) rooted[size_t(k)] = fed(k, 0);
  }
  // its V/OCT comes from a QUANTIZER: its own PITCH then stands on the key's root or fifth, so the sum is in the key
  bool fed(int k, int deep) const {
    if (deep > 4) return false; for (int j = 0; j < cables; ++j) { const auto &q = cable[size_t(j)]; if (q.to != k || q.in >= UniKnob) continue; const auto &d = *mod[size_t(k)]->d; if (deep == 0 && d.in[size_t(q.in)].type != JtPitch) continue; const int s = mod[size_t(q.from)]->kind; if (s == UkQuant) return true; if ((s == UkSwitch || s == UkSlew || s == UkHold || s == UkOffset) && fed(q.from, deep + 1)) return true; } return false;
  }
  int pitchOf(const Mod &m, int p, bool rootedHere) const {
    const auto &d = m.d->p[size_t(p)]; const int s = int(std::lround(uniValue(d, m.aim[size_t(p)] + m.off[size_t(p)]) * 12)) + h.shift;
    return keyedIn(rootedHere ? uint16_t(1 | 1 << 7) : h.mask, h.root, s);
  }
  void knobs(Mod &m, bool rootedHere, bool first) {
    for (int p = 0; p < m.d->params; ++p) {
      const size_t i = size_t(p); const auto &d = m.d->p[i]; float c = 0; for (int k = 0; k < m.knobIns[i]; ++k) c += m.knobIn[i][size_t(k)].s->v * m.knobIn[i][size_t(k)].depth;
      if (m.off[i] != m.offAim[i]) { m.off[i] += (m.offAim[i] - m.off[i]) * m.offRate[i]; if (std::fabs(m.off[i] - m.offAim[i]) < 1e-4f) m.off[i] = m.offAim[i]; }
      if (d.unit == UuPitch) { const float to = float(pitchOf(m, p, rootedHere)) / 12; m.tune[i] = first ? to : m.tune[i] + (to - m.tune[i]) * .08f; m.val[i] = m.tune[i] + c * 2; m.norm[i] = clampf((m.val[i] - d.lo) / (d.hi - d.lo), 0, 1); m.base[i] = m.aim[i]; continue; }
      if (d.law == UlStep || first) m.base[i] = m.aim[i]; else if (m.base[i] != m.aim[i]) { m.base[i] += (m.aim[i] - m.base[i]) * .045f; if (std::fabs(m.base[i] - m.aim[i]) < 1e-4f) m.base[i] = m.aim[i]; }
      const float n = clampf(m.base[i] + m.off[i] + c * .5f, 0, 1); if (std::fabs(n - m.seen[i]) > 2e-5f) { m.seen[i] = n; m.val[i] = uniValue(d, n); } m.norm[i] = n;
    }
  }
  void jacks(Mod &m) {
    for (int k = 0; k < m.d->ins; ++k) if (m.d->in[size_t(k)].type == JtGate) {
      float v = 0; for (int i = 0; i < m.ins[size_t(k)]; ++i) { const auto &q = m.in[size_t(k)][size_t(i)]; float x = q.s->v; if (q.s->audio) { x = 0; for (int f = 0; f < N; f += 2) x = std::max(x, q.s->a[f]); } v = std::max(v, x * q.depth); }
      const bool now = v > (m.high[size_t(k)] ? .3f : .45f); m.edge[size_t(k)] = now && !m.high[size_t(k)]; m.high[size_t(k)] = now;
    }
  }
  void block(float *L, float *R, float (*D)[N], uint8_t &direct) {
    direct = 0; evolveBlock(); const bool still = h.run == 0 && h.runTo == 0;
    for (int o = 0; o < run_; ++o) {
      const size_t i = size_t(order[size_t(o)]); Mod &m = *mod[i]; knobs(m, rooted[i], m.seen[0] < -5); const int role = m.d->role; const bool source = role == UrSource && !m.resonates;
      if (source && still) { for (int k = 0; k < m.d->outs; ++k) { auto &s = m.out[size_t(k)]; s.v = s.was = 0; std::fill(s.a, s.a + N, 0.f); } m.lamp = 0; continue; }
      jacks(m); m.run();
      if (role == UrSource) {
        if (m.presence != m.presenceAim) { const float st = m.presenceRate; m.presence += clampf(m.presenceAim - m.presence, -st, st); }
        const float a = m.presence * (source ? h.run : 1.f), b = m.presence * (source ? h.runTo : 1.f), st = (b - a) / N;
        for (int k = 0; k < m.d->outs; ++k) { auto &s = m.out[size_t(k)]; if (!s.audio) { if (!h.running) s.v = s.was = 0; continue; } if (a != 1 || b != 1) { float q = a; for (float &x : s.a) { q += st; x *= q; } } }
      } else if (!h.running && (role == UrMod || role == UrSeq)) for (int k = 0; k < m.d->outs; ++k) if (m.d->out[size_t(k)].type == JtGate) m.out[size_t(k)].v = 0;
      for (int k = 0; k < m.d->outs; ++k) { auto &s = m.out[size_t(k)]; if (s.audio) { s.was = s.v; s.v = s.a[N - 1]; if (!(std::fabs(s.v) < 50)) { blown.store(m.kind, std::memory_order_relaxed); std::fill(s.a, s.a + N, 0.f); s.v = 0; } } else if (!(std::fabs(s.v) < 50)) s.v = s.was = 0; }
      if (role != UrMod && role != UrSeq && m.d->outs && m.out[0].audio) m.lamp = std::max(m.lamp * .96f, std::fabs(m.out[0].a[N / 2]));
    }
    h.started = false;
    if (!out) { std::fill(L, L + N, 0.f); std::fill(R, R + N, 0.f); return; }
    // one loudness: slowly, so a patch's own swells stay
    float s = 0; for (int i = 0; i < N; ++i) { float u = out->l[i], v = out->r2[i]; if (out->direct) for (int q = 0; q < UniSpeakers; ++q) if (out->direct >> q & 1) (q & 1 ? v : u) += out->d[q][i]; lpL += (u - lpL) * .02f; lpR += (v - lpR) * .02f; const float a = u - .55f * lpL, b = v - .55f * lpR; s += a * a + b * b; } s /= 2 * N;
    age += 1 / Cr; const float target = .115f; if (s > 1e-8f || ms > 1e-7f) { if (!primed && s > 1e-7f) { primed = true; ms = s; } ms += (s - ms) * (s > ms ? (age < 3 ? .02f : .006f) : (age < 4 ? .002f : .00004f)); }   // (a gap is a gap: the level is not pulled up in it)
    const float want = h.running && ms > 4e-8f ? clampf(target / std::sqrt(ms), .012f, 26) : lev, was = lev; lev += (want - lev) * (want < lev ? .02f : age < 4 ? .004f : .0005f);
    float sh = 1; for (int o = 0; o < run_; ++o) sh *= mod[size_t(order[size_t(o)])]->shade;
    const float w0 = was * shade, st = (lev * sh - w0) / N; shade = sh; float q = w0; direct = out->direct; for (int c = 0; c < UniSpeakers; ++c) if (direct >> c & 1) { float y = w0; for (int i = 0; i < N; ++i) { y += st; D[c][i] = out->d[c][i] * y; } }
    // and one brightness at most: what hisses for long is drawn back
    float di = 0, en = 1e-9f; for (int i = 1; i < N; ++i) { const float x = out->l[i] + out->r2[i], y = out->l[i - 1] + out->r2[i - 1]; di += (x - y) * (x - y); en += x * x; }
    if (en > 1e-6f) brightness += (std::min(4.f, di / en) - brightness) * .002f; const float darker = clampf((std::sqrt(brightness) - .62f) * 2.2f, 0, .85f); air += (darker - air) * .004f;
    for (int i = 0; i < N; ++i) { q += st; airL += (out->l[i] - airL) * .42f; airR += (out->r2[i] - airR) * .42f; L[i] = (out->l[i] + (airL - out->l[i]) * air) * q; R[i] = (out->r2[i] + (airR - out->r2[i]) * air) * q; }
  }
  static bool loudness(const Mod &m, int p) { const char *n = m.d->p[size_t(p)].name; return !std::strcmp(n, "LEVEL") || !std::strcmp(n, "MASTER") || !std::strcmp(n, "OPEN") || !std::strcmp(n, "PRESSURE") || !std::strcmp(n, "EFFORT"); }
  // EVOLVE: what happens when one section gives way to the next
  void evolveBlock() {
    if (!h.running || evolve < .01f) return; left -= 1 / Cr; if (left > 0) return; ++section;
    left = (12 + 70 * er.uni() * er.uni()) * (1.9f - 1.4f * evolve); std::array<std::pair<Mod *, int>, 160> can; int n = 0; std::array<Mod *, UniModulesMax> src; int ns = 0, on = 0;   // (on: the voices there are that go on being heard; the last of them never leaves)
    for (int k = 0; k < run_; ++k) { Mod &m = *mod[size_t(order[size_t(k)])]; if (m.kind == UkOut || m.kind == UkScope || m.kind == UkForm) continue; if (m.d->role == UrSource) { src[size_t(ns++)] = &m; on += steady[size_t(order[size_t(k)])] && m.presenceAim > .5f; }
      for (int p = 0; p < m.d->params; ++p) { const auto &d = m.d->p[size_t(p)]; if (d.unit == UuWords || d.unit == UuPitch || (d.law == UlStep && m.kind != UkEuclid) || n >= 160) continue; can[size_t(n++)] = {&m, p}; } }
    if (!n) return; const int moves = 2 + er.below(2 + int(evolve * 6)); const bool turn = er.uni() < .12f + .3f * evolve;   // (a turn: sudden and far)
    for (int k = 0; k < moves; ++k) { auto [m, p] = can[size_t(er.below(n))]; const float far = evolve * (turn ? .55f : .3f); m->offAim[size_t(p)] = er.uni() < .22f ? 0.f : clampf(m->aim[size_t(p)] + er.bi() * far, .02f, .98f) - m->aim[size_t(p)]; if (loudness(*m, p)) m->offAim[size_t(p)] = std::max(m->offAim[size_t(p)], -.4f * m->aim[size_t(p)]); if (m->kind == UkTape && p == 0) { const float a = m->aim[0] - .5f; if (std::fabs(a) > .06f) m->offAim[0] = a > 0 ? std::max(m->offAim[0], -.5f * a) : std::min(m->offAim[0], -.5f * a); }   // (it slows, it does not stand still)
      m->offRate[size_t(p)] = coefBlock(turn && k < 2 ? .05f + er.uni() * .6f : 2 + 14 * er.uni()); }
    if (ns > 1 && er.uni() < .25f + .45f * evolve) { Mod *m = src[size_t(er.below(ns))]; bool own = false; for (int k = 0; k < mods; ++k) own |= mod[size_t(k)].get() == m && steady[size_t(k)]; const bool away = m->presenceAim > .5f, gone = er.uni() < .6f && on - (own ? 1 : 0) > 0; m->presenceAim = away ? (gone ? 0.f : .3f) : 1.f; m->presenceRate = 1 / ((er.uni() < .25f ? .08f : 2 + 9 * er.uni()) * Cr); }
    if (er.uni() < .1f + .25f * evolve) { static const int8_t to[] = {0, 0, 0, -12, -7, -5, 5, 7, 3, -4, -2, 2}; h.shift = to[er.below(12)]; }
  }
};

namespace {
struct Values { std::array<std::array<float, UniParams>, UniModulesMax> v{}; std::array<float, UniCablesMax> depth{}; std::array<uint32_t, UniModulesMax> uid{}; int mods = 0, cables = 0; float evolve = .5f; };
}
struct UniverseAudio::Impl {
  // main thread
  UniPatch sent; bool any = false, freshNext = true;
  // between them
  std::atomic<UniEngine *> pending{nullptr}; std::array<std::atomic<UniEngine *>, 8> bin{};
  std::mutex valuesMutex; Values values; std::atomic<bool> valuesFresh{false};
  std::mutex viewMutex; UniverseState::View view; std::atomic<bool> clear{false};
  // the master REVERB: built off the audio thread, before it may be asked for; what it is set to, a byte a field
  std::unique_ptr<MasterReverb> verb; std::atomic<MasterReverb *> verbReady{nullptr}; std::atomic<uint64_t> verbWant{0};
  // audio thread
  uint64_t verbSeen = ~0ull; float wet = 0; bool wetting = false;
  std::unique_ptr<UniEngine> cur, next, want; std::unique_ptr<Mod> hall; std::array<Sig, 2> hallIn{};
  float t = 0, len = 4, hallLeft = 0, rest = 1, stopped = 0, lv = 0, lim = 1; bool both = true, run = false, sounding = false; float quiet = 0; float runG = 0;
  float bufL[N]{}, bufR[N]{}, bufD[UniSpeakers][N]{}, part[UniSpeakers][N]{}; uint8_t direct = 0; std::array<float, UniSpeakers> pkD{}; int left = 0, since = 0; float pkL = 0, pkR = 0; std::array<float, SpeakerChannels> wander{}, cg{};
  Impl() { hall = makeSpace(UkPlate); hall->kind = UkPlate; hall->d = &uniKind(UkPlate); hall->r.s = 77; const float v[] = {.86f, .8f, .45f, .012f, .4f, .2f, 1.f}; for (int k = 0; k < 7; ++k) hall->val[size_t(k)] = v[k]; for (int c = 0; c < 2; ++c) { hallIn[size_t(c)].audio = true; hall->ins[size_t(c)] = 1; hall->in[size_t(c)][0] = {&hallIn[size_t(c)], 1.f}; } for (size_t c = 0; c < wander.size(); ++c) wander[c] = float(c) * .37f; }
  ~Impl() { delete pending.exchange(nullptr); sweep(); }
  void sweep() { for (auto &b : bin) delete b.exchange(nullptr, std::memory_order_acq_rel); }
  bool room() const { int n = 0; for (auto &b : bin) n += b.load(std::memory_order_relaxed) == nullptr; return n >= 2; }
  void drop(std::unique_ptr<UniEngine> &e) { if (!e) return; for (auto &b : bin) if (!b.load(std::memory_order_relaxed)) { b.store(e.release(), std::memory_order_release); return; } }
  UniEngine *top() { return next ? next.get() : cur.get(); }

  void arrivals() {
    if (clear.exchange(false, std::memory_order_acq_rel)) { if (room()) { drop(cur); drop(next); sounding = false; hallLeft = 0; } }
    if (!want) want.reset(pending.exchange(nullptr, std::memory_order_acq_rel)); if (!want || !room()) return;
    if (want->inherits) {
      UniEngine *o = top(); if (!o) { drop(want); return; } if (sounding) { o->dipTo = 0; if (o->dip > 0) return; }
      want->take(*o); if (!want->whole()) { drop(want); return; } want->wire(); want->dip = 0; want->dipTo = 1; auto &slot = next ? next : cur; std::swap(slot, want); drop(want); return;
    }
    if (next) { auto &l = next->g < cur->g ? next : cur; l->dipTo = 0; if (l->dip > 0) return; if (&l == &cur) { drop(cur); std::swap(cur, next); } else drop(next); }
    want->wire(); if (!cur || !sounding) { drop(cur); std::swap(cur, want); cur->g = 1; cur->dip = 0; cur->h.started = run; return; }
    len = std::max(.02f, want->fade); both = cur->cost + want->cost < .62f; t = 0; std::swap(next, want); next->g = 0; next->dip = 1; next->h.started = run;
  }
  void takeValues() {
    if (!valuesFresh || !valuesMutex.try_lock()) return; if (valuesFresh) { UniEngine *e = want && want->inherits ? nullptr : want ? want.get() : top(); if (e && e->mods == values.mods && e->cables == values.cables && e->whole()) { bool same = true; for (int k = 0; k < e->mods; ++k) same &= e->uid[size_t(k)] == values.uid[size_t(k)];
      if (same) { for (int k = 0; k < e->mods; ++k) e->mod[size_t(k)]->aim = values.v[size_t(k)]; for (int k = 0; k < e->cables; ++k) { e->cable[size_t(k)].depth = values.depth[size_t(k)]; if (e->plug[size_t(k)]) e->plug[size_t(k)]->depth = values.depth[size_t(k)]; } e->evolve = values.evolve; } valuesFresh = false; } } valuesMutex.unlock();
  }
  // (its sound added to L and R, and what goes to one speaker to bufD, the crossfade's gain m0 .. m1 on that)
  void one(UniEngine &e, float *L, float *R, float gain, float gainTo, float m0 = 1, float m1 = 1) {
    float a[N], b[N]; e.h.run = runG; e.h.runTo = runG + clampf((run ? 1.f : 0.f) - runG, -.012f, .03f); e.h.running = run; uint8_t own = 0; e.block(a, b, part, own); const float d0 = e.dip; e.dip += clampf(e.dipTo - e.dip, -.09f, .05f); const float s0 = gain * d0, st = (gainTo * e.dip - s0) / N; float q = s0; for (int i = 0; i < N; ++i) { q += st; L[i] += a[i] * q; R[i] += b[i] * q; }
    for (int c = 0; c < UniSpeakers; ++c) if (own >> c & 1) { if (!(direct >> c & 1)) { direct |= uint8_t(1 << c); std::fill(bufD[c], bufD[c] + N, 0.f); } q = s0; for (int i = 0; i < N; ++i) { q += st; bufD[c][i] += part[c][i] * q * (m0 + (m1 - m0) * float(i + 1) / N); } }
  }
  void block(float *L, float *R) {
    std::fill(L, L + N, 0.f); std::fill(R, R + N, 0.f); direct = 0; arrivals(); takeValues(); if (!cur) return; if (run) sounding = true; if (!sounding) return;
    float hg = 0;
    if (next) {
      t += 1 / (len * Cr); const float u = std::min(1.f, t); float a, b; if (both) { a = std::cos(u * Pi / 2); b = std::sin(u * Pi / 2); } else { a = u < .5f ? std::cos(u * Pi) : 0; b = u > .42f ? std::sin((u - .42f) / .58f * Pi / 2) : 0; if (u < .5f) hg = (1 - a) * .9f; }
      const float a0 = cur->g, b0 = next->g; cur->g = a; next->g = b;
      if (a0 > 0 || a > 0) { float x[N]{}, y[N]{}; one(*cur, x, y, 1, 1, a0, a); for (int i = 0; i < N; ++i) { const float m = a0 + (a - a0) * float(i + 1) / N; L[i] += x[i] * m; R[i] += y[i] * m; hallIn[0].a[i] = x[i] * hg; hallIn[1].a[i] = y[i] * hg; } if (hg > 0) hallLeft = 7; }
      if (b > 0) one(*next, L, R, b0, b); else next->h.started = true; if (u >= 1 && room()) { drop(cur); std::swap(cur, next); cur->g = 1; }
    } else one(*cur, L, R, cur->g, cur->g);
    if (hallLeft > 0) { if (hg == 0) for (auto &s : hallIn) std::fill(s.a, s.a + N, 0.f); hallLeft -= 1 / Cr; hall->h = &cur->h; hall->run(); const float w = std::min(1.f, hallLeft) * .8f; for (int i = 0; i < N; ++i) { L[i] += hall->out[0].a[i] * w; R[i] += hall->out[1].a[i] * w; } }
    runG += clampf((run ? 1.f : 0.f) - runG, -.012f, .03f); if (std::fabs(runG) < 1e-4f) runG = 0;
    float pk = 0; for (int i = 0; i < N; ++i) pk = std::max(pk, std::max(std::fabs(L[i]), std::fabs(R[i]))); for (int c = 0; c < UniSpeakers; ++c) if (direct >> c & 1) for (int i = 0; i < N; ++i) pk = std::max(pk, std::fabs(bufD[c][i]));
    if (run) { rest = 1; stopped = quiet = 0; } else { stopped += 1 / Cr; const float was = rest; if (stopped > 10) rest = std::max(0.f, rest - 1 / (8 * Cr)); for (int i = 0; i < N; ++i) { const float m = was + (rest - was) * float(i) / N; L[i] *= m; R[i] *= m; for (int c = 0; c < UniSpeakers; ++c) if (direct >> c & 1) bufD[c][i] *= m; } quiet = pk < 2e-4f ? quiet + 1 / Cr : 0; if (rest <= 0 || quiet > 1) { sounding = false; rest = 1; } }
  }
  void show() {
    if (!viewMutex.try_lock()) return; view.meter = std::max(pkL, pkR); view.left = pkL; view.right = pkR; view.speaker = pkD; for (float &x : pkD) x *= .8f; pkL *= .8f; pkR *= .8f; UniEngine *e = top();
    if (e && e->whole()) { view.cost = e->cost; view.section = e->section; for (int k = 0; k < UniModulesMax; ++k) { const size_t i = size_t(k); if (k >= e->mods) { view.uid[i] = 0; continue; } const Mod &m = *e->mod[i]; view.uid[i] = m.uid; view.knob[i] = m.norm; view.lamp[i] = m.lamp; view.step[i] = m.step; view.pattern[i] = m.pattern; for (int j = 0; j < UniOuts; ++j) view.out[i][size_t(j)] = m.out[size_t(j)].v; } if (e->scope) view.scope = e->scope->shown; }
    viewMutex.unlock();
  }
};

UniverseAudio::UniverseAudio() : impl(new Impl) {}
UniverseAudio::~UniverseAudio() = default;
void UniverseAudio::rest() { enabled.store(false); playing.store(false); gateOpen.store(true); impl.reset(); }
void UniverseAudio::wake() { if (!impl) impl.reset(new Impl); }
void UniverseAudio::activate(bool on) { enabled.store(on, std::memory_order_release); }
void UniverseAudio::restart() { delete impl->pending.exchange(nullptr); impl->any = false; impl->clear.store(true, std::memory_order_release); }
void UniverseAudio::setKey(int root, uint16_t mask) { key.store(uint32_t(root & 15) | uint32_t(mask ? mask : 0xfff) << 8, std::memory_order_relaxed); }
void UniverseAudio::transport(bool p, float l) { playing.store(p, std::memory_order_relaxed); level.store(l, std::memory_order_relaxed); }
bool UniverseAudio::submit(const UniverseState &s) {
  auto &I = *impl; I.sweep();
  if (!hosted) {
    if (!I.verb) { I.verb = std::make_unique<MasterReverb>(); I.verbReady.store(I.verb.get(), std::memory_order_release); }
    UniReverb r = s.reverb; uint64_t w = 0; for (int f = 0; f < UniReverbFields; ++f) w |= uint64_t(std::clamp(uniReverbField(r, f), 0, 100)) << (8 * f); I.verbWant.store(w, std::memory_order_relaxed);
  }
  if (s.patch.mod.empty()) return true;
  if (I.any && uniSameShape(I.sent, s.patch)) {
    if (I.pending.load(std::memory_order_acquire)) return false; std::lock_guard<std::mutex> lock(I.valuesMutex); auto &v = I.values; v.mods = int(s.patch.mod.size()); v.cables = int(s.patch.cable.size()); v.evolve = s.patch.evolve; for (int k = 0; k < v.mods; ++k) { v.v[size_t(k)] = s.patch.mod[size_t(k)].v; v.uid[size_t(k)] = s.patch.mod[size_t(k)].uid; } for (int k = 0; k < v.cables; ++k) v.depth[size_t(k)] = s.patch.cable[size_t(k)].depth; I.valuesFresh = true; I.sent = s.patch; return true;
  }
  if (I.pending.load(std::memory_order_acquire)) return false;
  std::vector<uint32_t> keep; if (I.any) for (auto &m : s.patch.mod) for (auto &o : I.sent.mod) if (o.uid == m.uid && o.kind == m.kind && o.source == m.source) keep.push_back(m.uid);
  if (keep.size() * 3 < s.patch.mod.size()) keep.clear();   // (another patch that happens to share something)
  auto e = UniEngine::build(s.patch, keep); e->fade = s.fade; I.sent = s.patch; I.any = true; I.pending.store(e.release(), std::memory_order_release);
  // the knobs of what it keeps, once it is in
  std::lock_guard<std::mutex> lock(I.valuesMutex); auto &v = I.values; v.mods = int(s.patch.mod.size()); v.cables = int(s.patch.cable.size()); v.evolve = s.patch.evolve; for (int k = 0; k < v.mods; ++k) { v.v[size_t(k)] = s.patch.mod[size_t(k)].v; v.uid[size_t(k)] = s.patch.mod[size_t(k)].uid; } for (int k = 0; k < v.cables; ++k) v.depth[size_t(k)] = s.patch.cable[size_t(k)].depth; I.valuesFresh = !keep.empty(); return true;
}
void UniverseAudio::report(UniverseState &s) { impl->sweep(); std::lock_guard<std::mutex> lock(impl->viewMutex); s.view = impl->view; }
bool UniverseAudio::render(float *o, int frames, float *chans) {
  FlushDenormals ftz; auto &I = *impl; const bool on = playing.load(std::memory_order_relaxed) && gateOpen.load(std::memory_order_relaxed) && active();
  if (on && !I.run) { if (I.cur) I.cur->h.started = true; if (I.next) I.next->h.started = true; } I.run = on; const uint32_t k = key.load(std::memory_order_relaxed); const float bpm = tempo.load(std::memory_order_relaxed), want = level.load(std::memory_order_relaxed); const uint16_t present = hosted ? 3 : speakerPresent(); const bool many = chans && (present & ~3);
  // the speakers there are, in the order of their channels: what goes to all of them at a level that wanders, and what a
  // cable sends to one. A speaker that is gone gives its cable back to LEFT or RIGHT.
  int idx[UniSpeakers], n = 0, all = 0; for (int c = 0; c < SpeakerChannels; ++c) if (present >> c & 1) { ++all; if (n < UniSpeakers) idx[n++] = c; }
  float cs[SpeakerChannels]{}; if (many) { const float a = 1.35f / std::sqrt(float(std::max(2, all)) * .5f); for (int c = 0; c < SpeakerChannels; ++c) { const size_t j = size_t(c); I.wander[j] = wrap(I.wander[j] + (.017f + .0061f * float(c % 5)) * float(frames) / Sr); const float to = present >> c & 1 ? a * (.62f + .38f * sinp(I.wander[j])) : 0; cs[c] = (to - I.cg[j]) / float(frames); } }
  MasterReverb *const verb = hosted ? nullptr : I.verbReady.load(std::memory_order_acquire); const uint64_t vw = I.verbWant.load(std::memory_order_relaxed); const float wetTo = float(vw & 255) * .01f;
  if (verb && vw >> 8 != I.verbSeen) {   // (its character, as ATTIC gives it; LEVEL glides below)
    I.verbSeen = vw >> 8; auto at = [&](int f) { return uint8_t(vw >> (8 * f) & 255); }; MasterSettings ms; ms.extra[9] = {{at(1), at(4), at(5)}}; ms.reverbSpace = {{at(2), at(3), 20, 75}}; verb->configure(ms);
  }
  for (int i = 0; i < frames; ++i) {
    if (I.left == 0) { for (auto *e : {I.cur.get(), I.next.get()}) if (e) { e->h.root = int(k & 15); e->h.mask = uint16_t(k >> 8 & 0xfff); e->h.bpm = bpm; } I.block(I.bufL, I.bufR); I.left = N; if ((I.since += N) >= 1400) { I.since = 0; I.show(); } }
    const int at = N - I.left--; I.lv += clampf(want - I.lv, -1.f / 1024, 1.f / 1024); const float g = hosted ? 1.f : I.lv * I.lv * 1.5625f; float l = I.bufL[at] * g, r = I.bufR[at] * g; if (!std::isfinite(l)) l = 0; if (!std::isfinite(r)) r = 0;
    float d[UniSpeakers]{}, l2 = l, r2 = r; if (I.direct) for (int q = 0; q < UniSpeakers; ++q) if (I.direct >> q & 1) { float x = I.bufD[q][at] * g; if (!std::isfinite(x)) x = 0; d[q] = x; (q & 1 ? r2 : l2) += x; if (!many || q >= n) { (q & 1 ? r : l) += x; d[q] = 0; } }
    if (verb) {
      I.wet += clampf(wetTo - I.wet, -1.f / 2048, 1.f / 2048);
      if (I.wet > 0) { I.wetting = true; float a = 0, b = 0; verb->process(l2 * .7f, r2 * .7f, a, b); a = std::isfinite(a) ? a * I.wet : 0; b = std::isfinite(b) ? b * I.wet : 0; l += a; r += b; l2 += a; r2 += b; }
      else if (I.wetting) { I.wetting = false; verb->clear(); }   // (off: nothing of it left for the next time)
    }
    float pk = std::max(std::fabs(l2), std::fabs(r2)); if (many && I.direct) { const float m = std::max(std::fabs(l), std::fabs(r)); for (float x : d) pk = std::max(pk, m + std::fabs(x)); }
    const float need = pk * I.lim > .89f ? .89f / pk : 1.f; if (need < I.lim) I.lim = need; else I.lim += (1 - I.lim) * .0002f;
    l2 = clampf(l2 * I.lim, -.98f, .98f); r2 = clampf(r2 * I.lim, -.98f, .98f); o[2 * i] = l2; o[2 * i + 1] = r2; I.pkL = std::max(I.pkL, std::fabs(l2)); I.pkR = std::max(I.pkR, std::fabs(r2));
    if (many) { l = clampf(l * I.lim, -.98f, .98f); r = clampf(r * I.lim, -.98f, .98f); float *f = chans + size_t(i) * SpeakerChannels; for (int c = 0; c < SpeakerChannels; ++c) { I.cg[size_t(c)] += cs[c]; f[c] = (c & 1 ? r : l) * I.cg[size_t(c)]; } for (int q = 0; q < n; ++q) { float &x = f[idx[q]]; x = clampf(x + d[q] * I.lim, -.98f, .98f); I.pkD[size_t(q)] = std::max(I.pkD[size_t(q)], std::fabs(x)); } }
    else { I.pkD[0] = std::max(I.pkD[0], std::fabs(l2)); I.pkD[1] = std::max(I.pkD[1], std::fabs(r2)); }
  }
  if (auto *rec = recorder.load(std::memory_order_acquire); rec && !hosted) for (int at = 0; at < frames; at += 256) { const float *stems[StudioStemSlots]{}; stems[0] = o + at * 2; rec->block(o + at * 2, std::min(256, frames - at), stems, on); }
  return many;
}

void UniverseRackAudio::tracks(float (*lanes)[512], int frames) {
  for (int t = 0; t < UniRackTracks; ++t) {
    const size_t k = size_t(t); float *o = lanes[t]; if (!rack[k].active()) { std::fill(o, o + frames * 2, 0.f); continue; } rack[k].render(o, frames); const float p = clampf(pans[k].load(std::memory_order_relaxed), -1, 1), th = (p + 1) * Pi / 4, l = rack[k].seatLevel() * trims[k], tl = std::cos(th) * 1.41421356f * l, tr = std::sin(th) * 1.41421356f * l, sl = (tl - gl[k]) / float(frames), sr = (tr - gr[k]) / float(frames);
    float a = gl[k], b = gr[k]; for (int i = 0; i < frames; ++i) { a += sl; b += sr; o[2 * i] *= a; o[2 * i + 1] *= b; } gl[k] = tl; gr[k] = tr;
  }
  lastLanes = lanes; lastFrames = frames;
}
void UniverseRackAudio::sends(float *delay, float *reverb, int frames) {
  if (!lastLanes) return; const int n = std::min(frames, lastFrames); for (int t = 0; t < UniRackTracks; ++t) { if (!rack[size_t(t)].active()) continue; const float d = delays[size_t(t)].load(std::memory_order_relaxed), r = reverbs[size_t(t)].load(std::memory_order_relaxed); if (d <= 0 && r <= 0) continue; for (int i = 0; i < n * 2; ++i) { delay[i] += lastLanes[t][i] * d; reverb[i] += lastLanes[t][i] * r; } }
}

UniHeard uniRenderOffline(const UniPatch &p, double seconds, std::vector<float> *st, int root, int scale, double stopAt) {
  UniverseAudio a; UniverseState s; s.patch = p; s.fade = .02f; a.activate(true); a.setKey(root, scaleMask(scale)); a.submit(s); a.transport(true, .8f); UniHeard r; float b[512]; const int blocks = int(seconds * Sr / 256); double sum = 0, di = 0; double part = 0; int in = 0; float was = 0; std::vector<double> parts; const auto t0 = std::chrono::steady_clock::now(); double cpu = 0;
  for (int k = 0; k < blocks; ++k) { if (stopAt >= 0 && k * 256 / double(Sr) >= stopAt) a.transport(false, .8f); const auto c0 = std::chrono::steady_clock::now(); a.render(b, 256); cpu += std::chrono::duration<double>(std::chrono::steady_clock::now() - c0).count(); if (st) st->insert(st->end(), b, b + 512); for (int i = 0; i < 512; i += 2) { const float x = (b[i] + b[i + 1]) * .5f; sum += double(x) * x; part += double(x) * x; di += double(x - was) * (x - was); was = x; r.peak = std::max(r.peak, std::fabs(b[i])); } if (++in == 172) { parts.push_back(std::sqrt(part / (172 * 256))); part = 0; in = 0; } }
  (void)t0; r.rms = float(std::sqrt(sum / std::max(1, blocks * 256))); r.bright = float(std::sqrt(di / std::max(1e-12, sum))); r.cpu = cpu / seconds; if (!parts.empty()) { r.quietest = float(*std::min_element(parts.begin(), parts.end())); r.loudest = float(*std::max_element(parts.begin(), parts.end())); double c = 0; for (size_t k = 1; k < parts.size(); ++k) c += std::fabs(20 * std::log10((parts[k] + 1e-4) / (parts[k - 1] + 1e-4))); r.change = float(c / double(std::max<size_t>(1, parts.size() - 1))); } r.bad = !std::isfinite(r.rms); return r;
}
int uniBlownKind() { return blown.exchange(0); }
double uniMeasureKind(int kind) {
  const auto &d = uniKind(kind); auto m = makeMod(kind, 7, ""); if (!m) return 0; Host h; h.running = true; h.started = true; h.run = h.runTo = 1; h.mask = 0xfff; m->h = &h; std::array<Sig, UniIns> s{}; Rng r; r.s = 99; for (int k = 0; k < d.ins; ++k) { s[size_t(k)].audio = d.in[size_t(k)].type == JtAudio; m->ins[size_t(k)] = 1; m->in[size_t(k)][0] = {&s[size_t(k)], 1.f}; } for (int k = 0; k < d.params; ++k) { m->val[size_t(k)] = d.p[size_t(k)].def; } m->used = 15; if (kind == UkSwarm) m->val[2] = 9; if (kind == UkHarmon) m->val[1] = 32; if (kind == UkChoir) m->val[2] = 6;
  const int blocks = int(4 * Cr); FlushDenormals ftz; double best = 1e9; for (int pass = 0; pass < 3; ++pass) { const auto t0 = std::chrono::steady_clock::now(); for (int b = 0; b < blocks; ++b) { for (int k = 0; k < d.ins; ++k) { auto &q = s[size_t(k)]; if (q.audio) { const float f = .3f * sinw(float(b) * .013f); for (float &x : q.a) x = f + .2f * r.bi(); q.v = q.a[N - 1]; } else { q.was = q.v; q.v = d.in[size_t(k)].type == JtGate ? float((b / 80) & 1) : .1f * sinw(float(b) * .0007f); m->edge[size_t(k)] = d.in[size_t(k)].type == JtGate && q.v > q.was; m->high[size_t(k)] = q.v > .5f; } } m->run(); h.started = false; } best = std::min(best, std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count() / 4); } return best;
}
} // namespace amalthea
