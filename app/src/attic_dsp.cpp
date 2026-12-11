// SPDX-License-Identifier: GPL-3.0-or-later
// ATTIC's audio (attic_dsp.hpp). The main thread builds; the audio thread only copies values, runs the engines and
// hands back what it is done with. Nothing is allocated or freed on the audio thread.
#include "attic_dsp.hpp"
#include "attic_recipes.hpp"
#include "outbox.hpp"
#include "studio_recorder.hpp"
#include "core.hpp"
#include "tal_reverb.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <vector>
namespace amalthea {
namespace {
constexpr int Chunk = 64;                       // the engine's control block: values move once a block
constexpr float SmoothSeconds = 0.015f;         // an edit glides this long (one pole)
constexpr int FadeFrames = 8820;                // a new shape crossfades over 200 ms (warm: see Preroll)
constexpr double PrerollSeconds = 0.35;          // a new engine replacing one sounding is run this long first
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

// One continuous (or switch) value of the patch, as the audio moves it: a processor's slot, a modulator's, a wire's depth.
struct AtticEntry { int8_t what = 0; int16_t index = 0, slot = 0; const AtticParamDef *def = nullptr; bool sw = false, active = false; };

struct AtticAudio::Packet {
  AtticPatch target, work;               // the patch asked for; what the engine has now
  std::vector<AtticEntry> entries;
  std::vector<float> n1, cur, n0;        // normalised: the target, now, the morph's start
  std::unique_ptr<AtticEngine> engine;   // set: another shape (built, prepared and given the patch)
  int channels = 2;
  bool morph = false;
  float morphSeconds = 0;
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
  for (size_t k = 0; k < q.wires.size(); ++k) { AtticEntry e; e.what = 2; e.index = int16_t(k); p.entries.push_back(e); }
  p.n1.resize(p.entries.size());
  for (size_t i = 0; i < p.entries.size(); ++i) p.n1[i] = normOf(p.entries[i], valueOf(p.target, p.entries[i]));
  p.cur = p.n1;
  p.n0 = p.n1;
}
} // namespace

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
  AtticPatch lastShape;bool haveShape = false, fresh = true;
  // ---- transport (main -> audio)
  std::atomic<bool> playing{false}, restartGain{false}, sounding{false};
  std::atomic<float> level{0.8f};
  std::atomic<int> watchProc{-1}, watchKind{-1};
  std::array<std::atomic<int>, 4> watchParam{};
  std::atomic<StudioRecorder *> recorder{nullptr};
  // ---- the audio thread's
  Packet *cur = nullptr;
  AtticEngine *engine = nullptr;int engineChannels = 2;
  AtticEngine *old = nullptr;int oldChannels = 2;int fadePos = 0;
  bool settled = true, morphing = false;double morphPos = 0, morphLen = 0;
  float gain = 0, limitGain = 1;
  std::array<float, OutboxOutputs> outGain{}, outPeak{}, repOut{};   // (outPeak: the audio's; repOut: the report's)
  float bufA[8][Chunk]{}, bufB[8][Chunk]{};
  // ---- the master REVERB (standalone): built on the main thread at the first submit
  std::unique_ptr<TalReverbBus> reverb;
  AtticReverb revWant, revSeen;bool revConfigured = false;
  float sendA[8][Chunk]{}, sendB[8][Chunk]{};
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
    delete cur;delete engine;delete old;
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
  // main thread
  void collect() {
    int t = tail.load(std::memory_order_relaxed);
    while (t != head.load(std::memory_order_acquire)) {
      delete ring[size_t(t)].packet;delete ring[size_t(t)].engine;ring[size_t(t)] = {};
      t = (t + 1) % Ring;tail.store(t, std::memory_order_release);
    }
  }
  // audio thread: a packet from the main thread taken over
  void adopt() {
    Packet *p = pending.exchange(nullptr, std::memory_order_acq_rel);
    if (!p) return;
    revWant = p->reverb;
    if (p->engine || !cur || !engine) {
      if (!p->engine) { retire(p, nullptr);return; }   // (nothing to take values over to: wait for an engine)
      if (old) { retire(nullptr, old);old = nullptr; }
      old = engine;oldChannels = engineChannels;fadePos = 0;
      engine = p->engine.release();engineChannels = p->channels;
      engine->setValues(p->work);
      retire(cur, nullptr);cur = p;
      settled = true;morphing = false;
      return;
    }
    // the same shape: the values take over from where the engine is
    Packet &q = *p;
    for (size_t k = 0; k < q.work.chain.size(); ++k) { q.work.chain[k].v = cur->work.chain[k].v;q.work.chain[k].bypass = q.target.chain[k].bypass; }
    for (size_t k = 0; k < q.work.mods.size(); ++k) q.work.mods[k].v = cur->work.mods[k].v;
    for (size_t k = 0; k < q.work.wires.size(); ++k) q.work.wires[k].scale = cur->work.wires[k].scale;
    q.work.inputGain = q.target.inputGain;q.work.outputGain = q.target.outputGain;
    std::copy(cur->cur.begin(), cur->cur.end(), q.cur.begin());
    std::copy(q.cur.begin(), q.cur.end(), q.n0.begin());
    retire(cur, nullptr);cur = p;
    settled = false;
    morphing = q.morph && q.morphSeconds > 0;morphPos = 0;morphLen = double(q.morphSeconds) * AtticRate;
  }
  // audio thread, once a 64-sample block: the values moved (MORPH, or an edit's glide) and given to the engine
  void advance(int n) {
    if (settled || !cur || !engine) return;
    Packet &p = *cur;
    bool done = true;
    if (morphing) {
      morphPos += n;
      const float x = float(std::min(1.0, morphPos / std::max(1.0, morphLen))), s = x * x * (3 - 2 * x);
      for (size_t i = 0; i < p.entries.size(); ++i) {
        const auto &e = p.entries[i];const float a = p.n0[i], b = p.n1[i];
        if (a == b) continue;
        float v;
        if (e.sw) v = b > a ? b : (x >= 1 ? b : a);   // on at the start, off at the end
        else v = a + (b - a) * s;
        if (v == p.cur[i]) continue;
        p.cur[i] = v;
        valueOf(p.work, e) = x >= 1 ? valueOf(p.target, e) : !e.def ? v : e.sw ? v : atticFromNorm(*e.def, v);
      }
      done = x >= 1;
      if (done) morphing = false;
    } else {
      const float k = 1 - std::exp(-float(n) / (SmoothSeconds * float(AtticRate)));
      for (size_t i = 0; i < p.entries.size(); ++i) {
        const auto &e = p.entries[i];float &c = p.cur[i];const float b = p.n1[i];
        if (c == b) continue;
        if (e.sw || std::fabs(b - c) < 1e-5f) { c = b;valueOf(p.work, e) = valueOf(p.target, e);continue; }
        c += (b - c) * k;done = false;
        valueOf(p.work, e) = e.def ? atticFromNorm(*e.def, c) : c;
      }
    }
    engine->setValues(p.work);
    settled = done;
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
    for (int c = 0; c < OutboxOutputs; ++c) { repOut[size_t(c)] = std::max(repOut[size_t(c)], outPeak[size_t(c)]);outPeak[size_t(c)] = 0; }
    const int proc = watchProc.load(std::memory_order_relaxed), kind = watchKind.load(std::memory_order_relaxed);
    if (cur && engine && proc >= 0 && size_t(proc) < cur->work.chain.size() && cur->work.chain[size_t(proc)].kind == kind) {
      const auto &d = atticKind(kind);
      repProc = proc;
      for (int u = 0; u < std::min(d.units, AtticUnitsMax); ++u)
        for (int j = 0; j < 4; ++j) {
          const int param = watchParam[size_t(j)].load(std::memory_order_relaxed);
          repLive[size_t(u)][size_t(j)] = param >= 0 && param < d.count ? engine->liveValue(proc, atticSlot(d, param, u), u) : 0.f;
        }
    } else repProc = -1;
    const int mods = cur ? int(cur->work.mods.size()) : 0;
    for (int m = 0; m < AtticModsMax; ++m) repMod[size_t(m)] = m < mods && engine ? engine->liveModulator(m) : 0.f;
    reportMutex.unlock();
  }
};

AtticAudio::AtticAudio() : impl(std::make_unique<Impl>()) {}
AtticAudio::~AtticAudio() = default;
void AtticAudio::activate(bool on) {
  if (on && !enabled.load()) impl->restartGain.store(true);
  enabled.store(on, std::memory_order_release);
}
void AtticAudio::restart() { impl->fresh = true; }
void AtticAudio::setKey(int root, uint16_t mask) { impl->key.store(mask ? (uint32_t(((root % 12) + 12) % 12) << 16) | (mask & 0xfff) : 0u, std::memory_order_relaxed); }
void AtticAudio::setTempo(float bpm) { impl->tempo.store(bpm > 0 ? bpm : 0.f, std::memory_order_relaxed); }
void AtticAudio::setRecorder(StudioRecorder *r) { impl->recorder.store(r, std::memory_order_release); }
bool AtticAudio::running() const { return impl->sounding.load(std::memory_order_relaxed); }
void AtticAudio::transport(bool playing, float level) {
  impl->playing.store(playing, std::memory_order_relaxed);
  impl->level.store(std::clamp(level, 0.f, 1.f), std::memory_order_relaxed);
}

void AtticAudio::submit(const AtticState &s, int channels, bool morph) {
  auto &m = *impl;
  m.collect();
  channels = channels == 8 ? 8 : 2;
  auto p = std::make_unique<Packet>();
  p->target = s.patch;p->work = s.patch;p->reverb = s.reverb;
  if (!hosted && !m.reverb) m.reverb = std::make_unique<TalReverbBus>();   // (built here, never on the audio thread)
  buildEntries(*p);
  const bool rebuild = m.fresh || !m.haveShape || channels != builtChannels || !atticSameShape(m.lastShape, s.patch);
  if (rebuild) {
    const bool replacing = m.haveShape && !m.fresh;   // (an engine is sounding: the new one must arrive sounding too)
    p->engine = std::make_unique<AtticEngine>();
    p->engine->prepare(AtticRate, channels);
    p->engine->setDjLockable(!hosted);   // (the Brick Pro's DJ filter locks to a module of ATTIC itself, not of a seat)
    p->engine->setPatch(s.patch);
    for (const auto &x : s.patch.chain) if (auto smp = atticSound(x.source)) p->engine->setSample(x.source, smp);   // (PLAY's sounds)
    if (replacing) {   // past its start-up fade, its delays and resonators filled: the crossfade has no hole in it
      std::vector<float> scratch(size_t(channels) * 256);
      float *io[8];
      for (int c = 0; c < channels; ++c) io[c] = scratch.data() + size_t(c) * 256;
      { const uint32_t k = impl->key.load(std::memory_order_relaxed); p->engine->setKey(int(k >> 16), uint16_t(k & 0xfff)); }
      p->engine->setTempo(impl->tempo.load(std::memory_order_relaxed));
      for (int done = 0; done < int(PrerollSeconds * AtticRate); done += 256) {
        std::fill(scratch.begin(), scratch.end(), 0.f);
        p->engine->process(io, 256);
      }
    }
    builtChannels = channels;m.fresh = false;
  }
  p->channels = builtChannels;
  p->morph = morph && !rebuild && s.morph > 0;p->morphSeconds = s.morph;
  m.lastShape = s.patch;m.haveShape = true;
  // one not taken yet is replaced (its engine, if it brought one, comes along: the audio has not got it)
  if (Packet *was = m.pending.exchange(nullptr, std::memory_order_acq_rel)) {
    if (was->engine && !p->engine) { p->engine = std::move(was->engine);p->channels = was->channels;p->morph = false; }
    else if (!p->engine) p->morph = p->morph || was->morph;
    delete was;
  }
  m.pending.store(p.release(), std::memory_order_release);
}

void AtticAudio::watch(int processor) { impl->watchProc.store(processor, std::memory_order_relaxed); }

void AtticAudio::report(AtticState &s) {
  auto &m = *impl;
  m.collect();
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
  s.outboxMeter = m.repOut;m.repOut.fill(0.f);
  const auto now = std::chrono::steady_clock::now();
  if (now - m.traced < std::chrono::milliseconds(30)) return;
  m.traced = now;
  s.traceAt = (s.traceAt + 1) % AtticTrace;
  for (int k = 0; k < AtticModsMax; ++k) s.trace[size_t(k)][size_t(s.traceAt)] = s.modNow[size_t(k)];
}

bool AtticAudio::render(float *out, int frames, float *out8) {
  FlushDenormals ftz;
  auto &m = *impl;
  m.adopt();
  if (m.restartGain.exchange(false)) m.gain = 0;
  const bool playing = m.playing.load(std::memory_order_relaxed) && gateOpen.load(std::memory_order_relaxed);
  const float level = m.level.load(std::memory_order_relaxed);
  const float tail = std::exp(std::log(0.001f) / (TailSeconds * float(AtticRate))), rise = 1.f / (StartSeconds * float(AtticRate));
  bool any = false;
  m.peak = 0;
  if (m.reverb && (!m.revConfigured || m.revWant != m.revSeen)) {   // the REVERB tab's settings, as GRANOLA gives them
    m.revSeen = m.revWant;m.revConfigured = true;
    MasterSettings ms;
    ms.extra[9] = {{uint8_t(m.revSeen.decay), uint8_t(m.revSeen.low), uint8_t(m.revSeen.high)}};
    ms.reverbSpace = {{uint8_t(m.revSeen.predelay), uint8_t(m.revSeen.width), 20, 75}};
    m.reverb->configure(ms);
  }
  const float revLevel = m.revSeen.level * .01f;
  const float revKeep = std::exp(-float(Chunk) / (atticReverbTail(m.revSeen) * float(AtticRate)));
  if (hosted) { m.hostFrames = std::min(frames, 512);std::fill(m.hostSend, m.hostSend + m.hostFrames * 2, 0.f); }
  for (int at = 0; at < frames; at += Chunk) {
    const int n = std::min(Chunk, frames - at);
    float *o = out + at * 2;
    float *d8 = out8 ? out8 + at * OutboxOutputs : nullptr;
    std::fill(o, o + n * 2, 0.f);
    if (d8) std::fill(d8, d8 + n * OutboxOutputs, 0.f);
    m.advance(n);
    const bool idle = !playing && m.gain <= 0;
    int outIdx[OutboxOutputs], outCount = 0;   // the outputs with speakers, in order
    { const uint8_t mask = outputs.load(std::memory_order_relaxed); for (int k = 0; k < OutboxOutputs; ++k) if (mask >> k & 1) outIdx[outCount++] = k; }
    if (!outCount) for (int k = 0; k < OutboxOutputs; ++k) outIdx[outCount++] = k;
    float rin[2 * Chunk] = {};                       // the REVERB's input (stereo, the sends folded as the channels are)
    std::array<float, 8> sent{};                     // each channel's send this block
    const int C = m.engine ? m.engineChannels : 2;
    if (!m.engine || idle) {
      if (m.old && idle) { m.retire(nullptr, m.old);m.old = nullptr; }
      if (!m.reverb || m.revRing <= 0) continue;     // (STOPped: the reverb rings on until its tail is gone)
    } else {
    any = true;
    m.runEngine(m.engine, m.engineChannels, m.bufA, m.sendA, n);
    const bool fading = m.old != nullptr;
    if (fading) m.runEngine(m.old, m.oldChannels, m.bufB, m.sendB, n);
    for (int f = 0; f < n; ++f) {
      // PLAY up in 10 ms; STOP down -60 dB over four seconds (the tails ring), then rest
      if (playing) m.gain = std::min(1.f, m.gain + rise);
      else { m.gain *= tail;if (m.gain < 1e-4f) m.gain = 0; }
      float gNew = 1, gOld = 0;
      if (fading) { const float x = std::min(1.f, float(m.fadePos + f) / FadeFrames);gNew = std::sin(x * 1.5707963f);gOld = std::cos(x * 1.5707963f); }
      const float g = m.gain * level;
      auto add = [&](float (*buf)[Chunk], int C, float w) {
        if (w <= 0) return;
        const float fold = C > 2 ? std::min(1.f, Fold8 * std::sqrt(8.f / float(C))) : 1.f;
        for (int c = 0; c < C; ++c) {
          const float x = buf[c][f] * g * w;
          if (C == 1) { o[f * 2] += x; o[f * 2 + 1] += x; }
          else o[f * 2 + (c & 1)] += x * fold;
          if (d8) d8[f * OutboxOutputs + outIdx[c % outCount]] += x;
        }
      };
      add(m.bufA, m.engineChannels, gNew);
      if (fading) add(m.bufB, m.oldChannels, gOld);
      // the sends, as the channels: folded into the reverb's two sides (a seat's: kept for PARLIAMENT's reverb)
      auto send = [&](float (*sb)[Chunk], int Cs, float w) {
        if (w <= 0) return;
        const float fold = Cs > 2 ? std::min(1.f, Fold8 * std::sqrt(8.f / float(Cs))) : 1.f;
        for (int c = 0; c < Cs; ++c) {
          const float x = sb[c][f] * g * w;
          if (x == 0) continue;
          sent[size_t(c)] += std::fabs(x);
          if (Cs == 1) { rin[f * 2] += x; rin[f * 2 + 1] += x; } else rin[f * 2 + (c & 1)] += x * fold;
        }
      };
      send(m.sendA, m.engineChannels, gNew);
      if (fading) send(m.sendB, m.oldChannels, gOld);
    }
    if (fading) { m.fadePos += n;if (m.fadePos >= FadeFrames) { m.retire(nullptr, m.old);m.old = nullptr; } }
    }
    // ---- the master REVERB: one, its return shared out to where it was sent
    if (hosted) {
      for (int f = 0; f < n && at + f < m.hostFrames; ++f) { m.hostSend[(at + f) * 2] = rin[f * 2];m.hostSend[(at + f) * 2 + 1] = rin[f * 2 + 1]; }
    } else if (m.reverb) {
      bool fed = false;
      for (int c = 0; c < 8; ++c) { m.held[size_t(c)] = std::max(sent[size_t(c)], m.held[size_t(c)] * revKeep);fed |= sent[size_t(c)] > 1e-5f * float(n); }
      if (fed) m.revRing = long((atticReverbTail(m.revSeen) * 4 + 1) * AtticRate);   // (heard: -100 dB and up)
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
        o[f * 2] += ret[f * 2];o[f * 2 + 1] += ret[f * 2 + 1];
      }
      if (m.revRing > 0) any = true;
      if (d8)   // (a side nothing was sent from: TAL's width spills into it; that part goes with the other side's)
        for (int c = 0; c < C; ++c) {
          const int s = C == 1 ? 0 : c & 1;
          const bool spill = C > 1 && side[1 - s] <= 1e-9f;
          const float from = m.share[size_t(c)], want = to[size_t(c)];
          m.share[size_t(c)] = want;
          for (int f = 0; f < n; ++f) {
            const float q = from + (want - from) * float(f + 1) / float(n);
            const float w = C == 1 ? 0.5f * (ret[f * 2] + ret[f * 2 + 1]) : ret[f * 2 + s] + (spill ? ret[f * 2 + 1 - s] : 0.f);
            d8[f * OutboxOutputs + outIdx[c % outCount]] += w * q;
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
      for (int c = 0; c < OutboxOutputs; ++c) {
        float &gc = m.outGain[size_t(c)];
        for (int f = 0; f < n; ++f) {
          float &x = d8[f * OutboxOutputs + c];const float a = std::fabs(x);
          const float need = a * gc > .89f ? .89f / a : 1.f;
          if (need < gc) gc = need; else gc += (1 - gc) * .00012f;
          x = std::isfinite(x) ? std::clamp(x * gc, -.98f, .98f) : 0.f;
          m.outPeak[size_t(c)] = std::max(m.outPeak[size_t(c)], std::fabs(x));
        }
      }
  }
  m.sounding.store(any, std::memory_order_relaxed);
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
    // its seat LEVEL, then PAN (constant power, centre unity)
    const float g = trims[size_t(t)].load(std::memory_order_relaxed), pan = std::clamp(pans[size_t(t)].load(std::memory_order_relaxed), -1.f, 1.f);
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
    const float d = delays[size_t(t)].load(std::memory_order_relaxed), r = reverbs[size_t(t)].load(std::memory_order_relaxed);
    // its modules' own SENDs (GEN, PLAY) into PARLIAMENT's reverb, with the seat's LEVEL and PAN as its track has them
    int hf = 0;
    if (const float *hs = rack[size_t(t)].hostSends(hf)) {
      const float g = trims[size_t(t)].load(std::memory_order_relaxed), pan = std::clamp(pans[size_t(t)].load(std::memory_order_relaxed), -1.f, 1.f);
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
