// SPDX-License-Identifier: GPL-3.0-or-later
// FIREFLIES' audio (fireflies_dsp.hpp).
#include "fireflies_dsp.hpp"
#include "core.hpp"
#include "effects.hpp"
#include "fx_audio.hpp"
#include "lifeblood.hpp"
#include "speakers.hpp"
#include "studio_recorder.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <mutex>
#include <numeric>
namespace amalthea {
namespace {
struct FlushDenormals {
#if defined(__aarch64__)
  uint64_t previous = 0;
  FlushDenormals() { asm volatile("mrs %0, fpcr" : "=r"(previous)); uint64_t v = previous | (uint64_t(1) << 24); asm volatile("msr fpcr, %0" ::"r"(v)); }
  ~FlushDenormals() { asm volatile("msr fpcr, %0" ::"r"(previous)); }
#endif
};
struct Want { FirefliesPatch patch; uint16_t mask = 0xfff; int root = 0; bool clock = false; int bpm = 100; bool midiOut = false; bool frozen = false; uint32_t freezes = 0; PulseLoop loop; };
constexpr int Deep = 256;
} // namespace

struct FirefliesAudio::Impl {
  // main thread
  Want sent; bool known = false; uint32_t scattersSent = 0;
  // between them
  std::mutex wantMutex; Want next; std::atomic<bool> fresh{false}, clear{false}; std::atomic<uint32_t> throws{0}, throwSeed{1};
  std::mutex viewMutex; FirefliesState::View view; std::atomic<bool> viewFresh{false}; PulseLoop found; uint32_t foundId = 0; std::atomic<bool> foundFresh{false};
  std::unique_ptr<EffectBuses> buses; std::atomic<EffectBuses *> busesReady{nullptr}; std::array<std::atomic<uint8_t>, FirefliesFxFields> fx{};
  // audio thread
  FirefliesEngine engine; Want now; FirefliesKey key; uint32_t thrown = 0; VaultInbox inbox;
  std::array<uint8_t, 8> down{}; std::array<bool, 8> lifted{}; int downs = 0; uint32_t events = 0; bool pedal = false;
  uint32_t frozenAs = 0;
  float l[FirefliesMost][PulseBlock]{}, r[FirefliesMost][PulseBlock]{}; bool sounding = false; int left = 0, since = 0;
  float lane[FirefliesMost][Deep * 2]{}, whole[Deep * 2]{}, dryAt[2][Deep]{}, placed[FirefliesMost][Deep * 2]{}, echoed[Deep * 2]{}, washed[Deep * 2]{};
  float lv = 0, lim = 1, dry = 1, wet = 0, dryE = 1, wetE = 0, pkL = 0, pkR = 0; bool wetting = false, echoing = false; std::array<uint8_t, FirefliesFxFields> fxSeen{}; bool fxKnown = false;
  std::array<float, FirefliesMost> sendD{}, sendR{}; float echoVerb = 1; int ringing = 0; std::array<int, FirefliesMost> still{}; bool sendsKnown = false;
  SpeakerTracks spread; std::array<uint8_t, FirefliesMost> outs{};
  struct Off { uint8_t channel, note; int due; }; std::array<Off, 64> offs{}; int offMany = 0;
  // LIFEBLOOD's inputs: each pulse in its lane, at its LEVEL and PAN and the group's LEVEL, before DELAY and REVERB
  struct Alone : FxTrackSource { Impl &I; explicit Alone(Impl &i) : I(i) {} void tracks(float (*lanes)[512], int frames) override { I.apart(lanes, frames); } int inputs() const override { return FirefliesMost; } bool parts() const override { return true; } } source{*this};   // (eight always: a pulse taken away rings out in the last)
  float netLane[LifebloodLanes][512]{};
  std::atomic<FxAudio *> network{nullptr}; MidiPort *out = nullptr; bool onNow = false, seat = false; float wantNow = 0;

  void arrivals() {
    if (clear.exchange(false, std::memory_order_acq_rel)) { engine.running = false; engine.quiet(); downs = 0; pedal = false; fresh = true; }
    if (fresh.load(std::memory_order_relaxed) && wantMutex.try_lock()) { fresh = false; now = next; wantMutex.unlock(); settle(); }
    if (const uint32_t t = throws.load(std::memory_order_acquire); t != thrown) { thrown = t; if (engine.running) engine.scatter(throwSeed.load(std::memory_order_relaxed)); }
  }
  void settle() { key.mask = now.mask; key.root = now.root; key.held = downs; for (int k = 0; k < downs; ++k) key.note[size_t(k)] = down[size_t(k)]; engine.set(now.patch, key, now.clock, float(now.bpm)); if (!now.frozen) { if (engine.frozen()) engine.thaw(); } else if (now.loop.id) { if (engine.kept().id != now.loop.id) engine.freeze(now.loop); } else if (engine.frozen() == 0 || frozenAs != now.freezes) engine.freeze(now.freezes); frozenAs = now.freezes; for (int b = 0; b < FirefliesMost; ++b) outs[size_t(b)] = now.patch.body[size_t(b)].out; }
  // Notes held are the group's chord, taken at each pulse's next strike; the pedal keeps them.
  void hear(const MidiEvent &e) {
    const int kind = e.bytes[0] & 0xf0, n = e.bytes[1] & 127, v = e.bytes[2] & 127; auto drop = [&](int at) { for (int k = at; k + 1 < downs; ++k) { down[size_t(k)] = down[size_t(k + 1)]; lifted[size_t(k)] = lifted[size_t(k + 1)]; } --downs; };
    if (kind == 0x90 && v) { ++events; bool there = false; for (int k = 0; k < downs; ++k) if (down[size_t(k)] == n) { lifted[size_t(k)] = false; there = true; } if (!there) { if (downs == int(down.size())) drop(0); down[size_t(downs)] = uint8_t(n); lifted[size_t(downs++)] = false; } }
    else if (kind == 0x80 || kind == 0x90) { for (int k = downs - 1; k >= 0; --k) if (down[size_t(k)] == n) { if (pedal) lifted[size_t(k)] = true; else drop(k); } }
    else if (kind == 0xb0 && n == 64) { pedal = v > 63; if (!pedal) for (int k = downs - 1; k >= 0; --k) if (lifted[size_t(k)]) drop(k); }
    else if (kind == 0xb0 && n >= 120) downs = 0; else return;
    settle();
  }
  void send(uint8_t a, uint8_t b, uint8_t c, int frames) { if (!out || !out->connected.load(std::memory_order_relaxed)) return; MidiEvent e; e.bytes[0] = a; e.bytes[1] = b; e.bytes[2] = c; e.length = 3; e.milliseconds = uint32_t(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count()) + uint32_t(frames * 1000 / 44100); out->out.push(e); }
  void letGo(int k) { send(uint8_t(0x80 | offs[size_t(k)].channel), offs[size_t(k)].note, 0, 0); offs[size_t(k)] = offs[size_t(--offMany)]; }
  void played() {
    FirefliesPlayed q[24]; const int n = engine.struck(q, 24); if (!now.midiOut || seat) { while (offMany) letGo(offMany - 1); return; }
    for (int k = offMany - 1; k >= 0; --k) if ((offs[size_t(k)].due -= PulseBlock) <= 0) letGo(k);
    for (int i = 0; i < n; ++i) { for (int k = offMany - 1; k >= 0; --k) if (offs[size_t(k)].channel == q[i].body && offs[size_t(k)].note == q[i].note) letGo(k); if (offMany == int(offs.size())) letGo(0); send(uint8_t(0x90 | q[i].body), q[i].note, uint8_t(std::clamp(int(q[i].velocity * 127), 1, 127)), q[i].at); offs[size_t(offMany++)] = {q[i].body, q[i].note, 5300}; }   // (a gate of 0.12 s)
  }
  void block() {
    arrivals(); if (onNow != engine.running) { if (onNow) engine.start(); else engine.stop(); } sounding = engine.block(l, r); played();
    if (++since >= 23) { since = 0; if (viewMutex.try_lock()) { engine.view(view); view.left = pkL; view.right = pkR; view.held = downs; view.events = events; pkL *= .6f; pkR *= .6f; if (const auto &k = engine.kept(); k.id && k.id != foundId) { found = k; foundId = k.id; foundFresh.store(true, std::memory_order_release); } viewMutex.unlock(); viewFresh.store(true, std::memory_order_release); } }   // (sixty times a second)
  }
  // The pulses in LIFEBLOOD's lanes: they add up to the group as it plays without it, its peaks rounded (firefliesOut)
  void apart(float (*to)[512], int frames) {
    alone(whole, frames); for (int i = 0; i < frames * 2; ++i) { float s = 0; for (auto &q : lane) s += q[i]; const float g = !std::isfinite(s) ? 0.f : std::fabs(s) > .5f ? whole[i] / s : 1.f; for (int k = 0; k < FirefliesMost; ++k) to[k][i] = lane[k][i] * g; }
  }
  // The pulses in their lanes, and their sum into o
  void alone(float *o, int frames) {
    for (int i = 0; i < frames; ++i) {
      if (!left) { block(); left = PulseBlock; } const int at = PulseBlock - left--; lv += std::clamp(wantNow - lv, -1.f / 1024, 1.f / 1024); const float g = seat ? 1.f : lv * lv * 1.5625f; float a = 0, b = 0;
      if (sounding) for (int k = 0; k < FirefliesMost; ++k) { const float x = l[k][at] * g, y = r[k][at] * g; lane[k][2 * i] = x; lane[k][2 * i + 1] = y; a += x; b += y; } else for (auto &q : lane) q[2 * i] = q[2 * i + 1] = 0;
      o[2 * i] = std::isfinite(a) ? firefliesOut(a) : 0; o[2 * i + 1] = std::isfinite(b) ? firefliesOut(b) : 0;
    }
  }
};

FirefliesAudio::FirefliesAudio() : impl(new Impl) {}
FirefliesAudio::~FirefliesAudio() = default;
void FirefliesAudio::rest() { enabled.store(false); playingWant.store(false); gateOpen.store(true); impl.reset(); }
void FirefliesAudio::wake() { if (!impl) impl.reset(new Impl); }
void FirefliesAudio::restart() { impl->known = false; impl->clear.store(true, std::memory_order_release); }
void FirefliesAudio::submit(const FirefliesState &s, int root, int scale, int bpm) {
  auto &I = *impl; level.store(s.level, std::memory_order_relaxed);
  if (!hosted) { if (!I.buses) { I.buses = std::make_unique<EffectBuses>(); I.busesReady.store(I.buses.get(), std::memory_order_release); } FirefliesReverb r = s.reverb; FirefliesDelay d = s.delay; for (int f = 0; f < FirefliesFxFields; ++f) I.fx[size_t(f)].store(uint8_t(std::clamp(firefliesFxField(r, d, f), 0, 100)), std::memory_order_relaxed); }
  Want w{s.patch, scaleMask(scale), root, s.clock, bpm, s.midiOut, s.frozen, s.freezes, {}}; if (s.frozen && s.loop) w.loop = *s.loop; const auto &o = I.sent;
  if (!I.known) I.scattersSent = s.scatters;
  if (!I.known || !firefliesSame(w.patch, o.patch) || w.mask != o.mask || w.root != o.root || w.clock != o.clock || w.bpm != o.bpm || w.midiOut != o.midiOut || w.frozen != o.frozen || (w.frozen && (w.loop.id ? w.loop.id != o.loop.id : w.freezes != o.freezes || o.loop.id))) { std::lock_guard<std::mutex> l(I.wantMutex); I.sent = I.next = w; I.known = true; I.fresh.store(true, std::memory_order_release); }
  if (s.scatters != I.scattersSent) { I.scattersSent = s.scatters; I.throwSeed.store(s.scatterSeed, std::memory_order_relaxed); I.throws.fetch_add(1, std::memory_order_release); }
}
void FirefliesAudio::report(FirefliesState &s) { auto &I = *impl; if (I.viewFresh.exchange(false, std::memory_order_acq_rel)) { std::lock_guard<std::mutex> l(I.viewMutex); s.view = I.view; s.midiHeld = I.view.held > 0; if (I.foundFresh.exchange(false, std::memory_order_acq_rel) && s.frozen && !s.loop && I.found.serial == s.freezes) { s.loop = std::make_shared<const PulseLoop>(I.found); } } }
void FirefliesAudio::setLifeblood(FxAudio *n) { if (impl) impl->network.store(n, std::memory_order_release); }
FxTrackSource *FirefliesAudio::source() { return &impl->source; }
bool FirefliesAudio::render(float *o, int frames, float *chans) {
  FlushDenormals ftz; auto &I = *impl; I.out = hosted ? nullptr : port.load(std::memory_order_acquire); if (!hosted) { I.inbox.gather(I.out, frames); for (int k = 0; k < I.inbox.n; ++k) I.hear(I.inbox.event[size_t(k)]); }
  I.onNow = playingWant.load(std::memory_order_relaxed) && gateOpen.load(std::memory_order_relaxed) && active(); I.wantNow = level.load(std::memory_order_relaxed); I.seat = hosted;
  if (hosted) { for (int from = 0; from < frames; from += Deep) I.alone(o + from * 2, std::min(Deep, frames - from)); return false; }
  FxAudio *const net = I.network.load(std::memory_order_acquire); const uint16_t present = speakerPresent(); const bool many = chans && SpeakerTracks::spreads(I.outs.data(), I.now.patch.bodies, present);
  EffectBuses *const buses = I.busesReady.load(std::memory_order_acquire); std::array<uint8_t, FirefliesFxFields> f; for (int k = 0; k < FirefliesFxFields; ++k) f[size_t(k)] = I.fx[size_t(k)].load(std::memory_order_relaxed);
  if (buses && (!I.fxKnown || f != I.fxSeen)) { I.fxKnown = true; I.fxSeen = f; MasterSettings ms; ms.extra[8] = {{f[8], f[9], 100}}; ms.extra[9] = {{f[2], f[5], f[6]}}; ms.reverbSpace = {{f[3], f[4], 20, 75}}; buses->configureMaster(ms); buses->setDelayColor(f[10]); }
  const float echoAt = float(f[7]) * .01f, wetEcho = std::min(1.f, echoAt * 2) * 1.54f, dryEcho = std::min(1.f, 2 - echoAt * 2), wetLevel = float(f[0]) * .01f, mixAt = float(f[1]) * .01f, wetTo = wetLevel * std::min(1.f, mixAt * 2), dryTo = 1 - std::max(0.f, mixAt * 2 - 1) * std::min(1.f, wetLevel * 20);   // (REVERB at 0 is off, whatever MIX says)
  auto *rec = recorder.load(std::memory_order_acquire);
  for (int from = 0; from < frames; from += Deep) {
    const int n = std::min(Deep, frames - from); float *x = o + from * 2;
    // The sends, a pulse's own. All alike, they are one for the mix; else each lane goes its own way, LIFEBLOOD's lanes when it plays through that.
    std::array<float, FirefliesMost> dTo, rTo; bool alike = true, any = false; for (int k = 0; k < FirefliesMost; ++k) { const auto &b = I.now.patch.body[size_t(k)]; dTo[size_t(k)] = b.delay; rTo[size_t(k)] = b.reverb; }
    if (!I.sendsKnown) { I.sendsKnown = true; I.sendD = dTo; I.sendR = rTo; }
    for (int k = 0; k < FirefliesMost; ++k) { int &still = I.still[size_t(k)]; if (k < I.now.patch.bodies) still = 0; else { bool heard = false; for (int i = 0; i < n * 2 && !heard; ++i) heard = I.lane[k][i] != 0; still = heard ? 0 : std::min(still + n, 44100); } if (still >= 44100) { I.sendD[size_t(k)] = I.sendD[0]; dTo[size_t(k)] = dTo[0]; I.sendR[size_t(k)] = I.sendR[0]; rTo[size_t(k)] = rTo[0]; } alike &= I.sendD[size_t(k)] == I.sendD[0] && dTo[size_t(k)] == dTo[0] && I.sendR[size_t(k)] == I.sendR[0] && rTo[size_t(k)] == rTo[0]; any |= I.sendD[size_t(k)] > 0 || dTo[size_t(k)] > 0 || I.sendR[size_t(k)] > 0 || rTo[size_t(k)] > 0; }   // (a place with no pulse in it, silent for a second, goes with the first)
    const bool wetOn = buses && (wetEcho > 0 || wetTo > 0 || I.wetE > 0 || I.wet > 0), apart = !alike && any && wetOn, want = many || apart; bool laned = true;
    if (!net) I.alone(x, n); else if (!want) net->render(x, n); else if (!net->render(x, n, I.netLane, LifebloodLanes)) { laned = false; for (auto &q : I.netLane) std::fill(q, q + n * 2, 0.f); }   // (LIFEBLOOD asks for the pulses itself: Alone; for SPEAKERS and for sends it gives its OUT back in a lane a pulse)
    const bool own = apart && laned; float mid[2]{}; if (!own) for (int k = 0; k < I.now.patch.bodies; ++k) { mid[0] += I.sendD[size_t(k)] / float(I.now.patch.bodies); mid[1] += I.sendR[size_t(k)] / float(I.now.patch.bodies); }   // (no lanes yet: the mix, at what they send on average)
    const float (*lanes)[512] = net ? I.netLane : I.lane; std::array<float, FirefliesMost> dBy, rBy; for (int k = 0; k < FirefliesMost; ++k) { dBy[size_t(k)] = (dTo[size_t(k)] - I.sendD[size_t(k)]) / float(n); rBy[size_t(k)] = (rTo[size_t(k)] - I.sendR[size_t(k)]) / float(n); }
    const float midD = (std::accumulate(dTo.begin(), dTo.begin() + I.now.patch.bodies, 0.f) / float(I.now.patch.bodies) - mid[0]) / float(n), midR = (std::accumulate(rTo.begin(), rTo.begin() + I.now.patch.bodies, 0.f) / float(I.now.patch.bodies) - mid[1]) / float(n);
    float echoOf = 1; { float a = 0, b = 0; for (int k = 0; k < I.now.patch.bodies; ++k) { a += dTo[size_t(k)]; b += dTo[size_t(k)] * rTo[size_t(k)]; } if (a > 0) I.echoVerb = b / a; echoOf = I.echoVerb; }   // (echoes go on to REVERB as the pulses in them do)
    if (any) I.ringing = 44100 * 40; else I.ringing = std::max(0, I.ringing - n);   // (nobody sends and all has rung out: neither runs)
    const bool run = buses && I.ringing > 0;
    for (int i = 0; i < n; ++i) {
      float l = x[2 * i], r = x[2 * i + 1]; if (!std::isfinite(l)) l = 0; if (!std::isfinite(r)) r = 0; float dl = 0, dr = 0, vl = 0, vr = 0, d = 1;
      float ld = 0, rd = 0, lv = 0, rv = 0, lq = 0, rq = 0;   // what goes to DELAY, to REVERB, and to both
      if (own) { float s0 = 0, s1 = 0; for (int k = 0; k < FirefliesMost; ++k) { const size_t z = size_t(k); const float a = lanes[k][2 * i], b = lanes[k][2 * i + 1], D = I.sendD[z] += dBy[z], R = I.sendR[z] += rBy[z]; s0 += a; s1 += b; ld += a * D; rd += b * D; lv += a * R; rv += b * R; lq += a * D * R; rq += b * D * R; } if (!net) { const float p = std::fabs(s0) > .5f ? l / s0 : 1.f, q = std::fabs(s1) > .5f ? r / s1 : 1.f; ld *= p; lv *= p; lq *= p; rd *= q; rv *= q; rq *= q; } }   // (peaks rounded as the mix's: firefliesOut)
      else { mid[0] += midD; mid[1] += midR; ld = l * mid[0]; rd = r * mid[0]; lv = l * mid[1]; rv = r * mid[1]; lq = ld * mid[1]; rq = rd * mid[1]; }
      if (run) {
        auto to = [](float &v, float w) { v += std::clamp(w - v, -1.f / 2048, 1.f / 2048); }; to(I.dryE, dryEcho); to(I.wetE, wetEcho); to(I.dry, dryTo); to(I.wet, wetTo);
        if (I.wetE > 0) { I.echoing = true; buses->delay(ld, rd, dl, dr); dl *= I.wetE; dr *= I.wetE; d = I.dryE; l += (d - 1) * ld + dl; r += (d - 1) * rd + dr; lv += (d - 1) * lq + dl * echoOf; rv += (d - 1) * rq + dr * echoOf; } else if (I.echoing) { I.echoing = false; buses->clearDelay(); }
        if (I.wet > 0) { I.wetting = true; buses->reverb(lv * .7f, rv * .7f, vl, vr); vl = std::isfinite(vl) ? vl * I.wet : 0; vr = std::isfinite(vr) ? vr * I.wet : 0; l += (I.dry - 1) * lv + vl; r += (I.dry - 1) * rv + vr; dl *= 1 + (I.dry - 1) * echoOf; dr *= 1 + (I.dry - 1) * echoOf; } else if (I.wetting) { I.wetting = false; buses->clearReverb(); }
      } else if (I.echoing || I.wetting) { if (I.echoing) buses->clearDelay(); if (I.wetting) buses->clearReverb(); I.echoing = I.wetting = false; }
      I.echoed[2 * i] = dl; I.echoed[2 * i + 1] = dr; I.washed[2 * i] = vl; I.washed[2 * i + 1] = vr; I.dryAt[0][i] = run ? I.dryE - 1 : 0; I.dryAt[1][i] = run ? I.dry - 1 : 0;
      const float pk = std::max(std::fabs(l), std::fabs(r)), need = pk * I.lim > .89f ? .89f / pk : 1.f; if (need < I.lim) I.lim = need; else I.lim += (1 - I.lim) * .0002f;
      l = std::clamp(l * I.lim, -.98f, .98f); r = std::clamp(r * I.lim, -.98f, .98f); x[2 * i] = l; x[2 * i + 1] = r; I.pkL = std::max(I.pkL, std::fabs(l)); I.pkR = std::max(I.pkR, std::fabs(r));
    }
    if (many) {
      const float *play[FirefliesMost]; float dSent[FirefliesMost], rSent[FirefliesMost]; const bool dims = I.dryAt[0][n - 1] != 0 || I.dryAt[1][n - 1] != 0 || I.dryAt[0][0] != 0 || I.dryAt[1][0] != 0;
      for (int k = 0; k < FirefliesMost; ++k) { const size_t z = size_t(k); dSent[k] = SpeakerTracks::sent(lanes[k], n, dTo[z]); rSent[k] = SpeakerTracks::sent(lanes[k], n, rTo[z]); play[k] = lanes[k]; if (dims) { for (int i = 0; i < n; ++i) { const float g = (1 + I.dryAt[0][i] * dTo[z]) * (1 + I.dryAt[1][i] * rTo[z]); I.placed[k][2 * i] = lanes[k][2 * i] * g; I.placed[k][2 * i + 1] = lanes[k][2 * i + 1] * g; } play[k] = I.placed[k]; } }   // (each as dry as its own sends leave it)
      SpeakerTracks::Block b; b.frames = n; b.tracks = FirefliesMost; b.lane = play; b.dry = nullptr; b.delay = laned && I.echoing ? I.echoed : nullptr; b.reverb = laned && I.wetting ? I.washed : nullptr; b.delaySent = dSent; b.reverbSent = rSent; b.out = I.outs.data(); I.spread.mix(b, chans + size_t(from) * SpeakerChannels, present); if (!laned) for (int i = 0; i < n; ++i) { float *c = chans + size_t(from + i) * SpeakerChannels; c[0] += x[2 * i]; c[1] += x[2 * i + 1]; }   // (a network giving no lanes yet: its mix on 1-2)
    }
    I.sendD = dTo; I.sendR = rTo;
    if (rec) { const float *stems[StudioStemSlots]{}; for (int k = 0; k < FirefliesMost; ++k) stems[k] = I.lane[k]; rec->block(x, n, stems, I.onNow); }   // (a stem a pulse, before LIFEBLOOD, DELAY and REVERB)
  }
  return many;
}

void FirefliesRackAudio::tracks(float (*lanes)[512], int frames) {
  for (int t = 0; t < FirefliesRackTracks; ++t) {
    const size_t k = size_t(t); float *o = lanes[t]; if (!rack[k].active()) { std::fill(o, o + frames * 2, 0.f); continue; } rack[k].render(o, frames);
    const float p = std::clamp(pans[k].load(std::memory_order_relaxed), -1.f, 1.f), th = (p + 1) * 3.14159265f / 4, l = rack[k].seatLevel() * trims[k], tl = std::cos(th) * 1.41421356f * l, tr = std::sin(th) * 1.41421356f * l, sl = (tl - gl[k]) / float(frames), sr = (tr - gr[k]) / float(frames);
    fl[k] = gl[k]; fr[k] = gr[k]; float a = gl[k], b = gr[k]; for (int i = 0; i < frames; ++i) { a += sl; b += sr; o[2 * i] *= a; o[2 * i + 1] *= b; } gl[k] = tl; gr[k] = tr;
  }
  lastLanes = lanes; lastFrames = frames;
}
// A seat's sends, each pulse's part of them. All alike: the seat's lane as it is; else the pulses' own lanes, placed as the seat is.
void FirefliesAudio::sent(float *delay, float *reverb, int frames, float d, float r, const float *from, const float *to) const {
  const auto &I = *impl; const auto &p = I.now.patch; frames = std::min(frames, Deep); for (int k = 0; k < FirefliesMost; ++k) { const auto &b = p.body[size_t(k)]; const float dk = d * b.delay, rk = r * b.reverb; if (dk <= 0 && rk <= 0) continue; const float *q = I.lane[k]; for (int i = 0; i < frames; ++i) { const float t = float(i + 1) / float(frames), l = q[2 * i] * (from[0] + (to[0] - from[0]) * t), e = q[2 * i + 1] * (from[1] + (to[1] - from[1]) * t); delay[2 * i] += l * dk; delay[2 * i + 1] += e * dk; reverb[2 * i] += l * rk; reverb[2 * i + 1] += e * rk; } }
}
void FirefliesAudio::sharing(float &d, float &r) const { const auto &p = impl->now.patch; d = r = 0; float w = 0; for (int k = 0; k < p.bodies; ++k) { const auto &b = p.body[size_t(k)]; const float g = b.level * b.level + 1e-6f; w += g; d += g * b.delay; r += g * b.reverb; } d /= w; r /= w; }
void FirefliesRackAudio::sends(float *delay, float *reverb, int frames) {
  if (!lastLanes) return; const int n = std::min(frames, lastFrames); for (int t = 0; t < FirefliesRackTracks; ++t) {
    const size_t k = size_t(t); if (!rack[k].active()) continue; const float d = delays[k].load(std::memory_order_relaxed), r = reverbs[k].load(std::memory_order_relaxed); if (d <= 0 && r <= 0) continue;
    if (!rack[k].whole()) { const float from[2] = {fl[k], fr[k]}, to[2] = {gl[k], gr[k]}; rack[k].sent(delay, reverb, n, d, r, from, to); continue; }
    for (int i = 0; i < n * 2; ++i) { delay[i] += lastLanes[t][i] * d; reverb[i] += lastLanes[t][i] * r; }
  }
}
void FirefliesRackAudio::sendLevels(float *delay, float *reverb) { for (int t = 0; t < FirefliesRackTracks; ++t) { const size_t k = size_t(t); float d = 1, r = 1; rack[k].sharing(d, r); delay[t] = delays[k].load(std::memory_order_relaxed) * d; reverb[t] = reverbs[k].load(std::memory_order_relaxed) * r; } }
bool FirefliesAudio::whole() const { const auto &p = impl->now.patch; for (const auto &b : p.body) if (b.delay != 1 || b.reverb != 1) return false; return true; }
} // namespace amalthea
