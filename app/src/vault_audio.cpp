// SPDX-License-Identifier: GPL-3.0-or-later
// VAULT's engine host (vault_dsp.hpp).
#include "vault_dsp.hpp"
#include "core.hpp"
#include "fx_audio.hpp"
#include "studio_recorder.hpp"
#include "effects.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
namespace amalthea {
namespace {
struct FlushDenormals {
#if defined(__aarch64__)
  uint64_t previous = 0;
  FlushDenormals() { asm volatile("mrs %0, fpcr" : "=r"(previous)); uint64_t v = previous | (uint64_t(1) << 24); asm volatile("msr fpcr, %0" ::"r"(v)); }
  ~FlushDenormals() { asm volatile("msr fpcr, %0" ::"r"(previous)); }
#endif
};
constexpr int PhraseKeys = 16 * 128;   // (the phrase's keys, beside MIDI's sixteen channels)
struct Set { uint16_t param; bool now; float v; };
struct Keys { VaultMidi midi; int scale = -1, root = 0; };
struct Mine { int place; const VaultSound *sound; uint32_t serial; };   // (a sound of the player's: the main thread keeps it until another has been taken in its place)
struct Tune { VaultSeq seq; int scale = 1, root = 0; };
} // namespace
std::unique_ptr<VaultEngine> vaultEngine(int machine) { switch (machine) { case VmCs80: return vaultCs80Engine(); case VmArp2600: return vaultArp2600Engine(); case VmBiofield: return vaultBiofieldEngine(); case VmSynclavier: return vaultSynclavierEngine(); default: { const auto *q = machine >= VmMore ? vaultMore(machine - VmMore) : nullptr; return q ? q->engine() : nullptr; } } }
const VaultPhrase &vaultPhrase(int machine, int recipe) { return machine >= VmMore && vaultMore(machine - VmMore) ? vaultMore(machine - VmMore)->phrase(recipe) : machine == VmSynclavier ? vaultSynclavierPhrase(recipe) : machine == VmBiofield ? vaultBiofieldPhrase(recipe) : machine == VmArp2600 ? vaultArp2600Phrase(recipe) : vaultCs80Phrase(recipe); }

struct VaultAudio::Impl {
  // main thread
  std::array<float, VaultParamsMax> sent{}; std::array<bool, VaultParamsMax> known{}; int machine = -1; Keys keysSent; bool keysKnown = false; Tune tuneSent; bool tuneKnown = false;
  std::array<std::shared_ptr<const VaultSound>, VaultSounds> mineSent; std::vector<std::pair<uint32_t, std::shared_ptr<const VaultSound>>> mineOld; uint32_t mineSerial = 0;
  // between them
  std::atomic<int> octave{0};
  std::atomic<VaultEngine *> pending{nullptr}, spent{nullptr}; std::atomic<int> machineWant{-1}, recipe{0};
  SpscRing<Set, 1024> sets; SpscRing<Mine, 16> mines; std::atomic<uint32_t> mineTaken{0}; SpscRing<VaultEar::Move, 512> came; std::atomic<int> learned{-1}, program{-1};
  std::mutex keysMutex; Keys keysNext; std::atomic<bool> keysFresh{false}, clear{false}; std::mutex tuneMutex; Tune tuneNext; std::atomic<bool> tuneFresh{false};
  std::mutex viewMutex; VaultState::View view; std::atomic<bool> viewFresh{false};
  std::unique_ptr<EffectBuses> buses; std::atomic<EffectBuses *> busesReady{nullptr}; std::atomic<uint64_t> verbWant{0}; std::atomic<uint32_t> echoWant{0};   // (FX: the master DELAY and REVERB the other appliances have)
  // audio thread
  std::array<const VaultSound *, VaultSounds> mine{};
  std::unique_ptr<VaultEngine> engine; VaultEar ear; VaultInbox own; int playedMachine = -1;
  std::array<MidiEvent, 320> queue{}; std::array<int, 320> due{}; int queued = 0;
  bool running = false; double step = 0; int phraseAt = -1; float yield = 0; std::array<int16_t, 24> ring{}; std::array<int, 24> ringLeft{}; std::array<uint8_t, 24> lean{}; std::array<int, 24> leanIn{}; int rings = 0;
  Tune tune; VaultSeqPart part; int64_t partOf = -1; bool seqRuns = false; double seqStep = 0;   // (the sequence: the cycle worked out, and where it is, in steps since PLAY)
  std::array<VaultSeqLane, VaultSeqLanesMax> sways{}; int lanes = 0, laneWait = 0; int64_t laneEpoch = -1; std::array<float, VaultParamsMax> laid{}; std::array<bool, VaultParamsMax> swayed{};   // (what MODULATION has laid over the panel)
  float bufL[VaultBlock]{}, bufR[VaultBlock]{}; int left = 0, since = 0; float lv = 0, lim = 1, dry = 1, wet = 0, pkL = 0, pkR = 0; bool wetting = false, echoing = false; uint64_t verbSeen = ~0ull; uint32_t echoSeen = ~0u; float dryE = 1, wetE = 0; std::array<float, SpeakerChannels> cg{};

  // LIFEBLOOD's input: the synthesizer alone, at its LEVEL
  struct Alone : FxTrackSource { Impl &I; explicit Alone(Impl &i) : I(i) {} void tracks(float (*lanes)[512], int frames) override { I.alone(lanes[0], frames); std::copy(lanes[0], lanes[0] + frames * 2, I.stem); } int inputs() const override { return 1; } } lane{*this};
  std::atomic<FxAudio *> network{nullptr}; float stem[512]{}; int base = 0; bool onNow = false; float bpmNow = 100, wantNow = 0; bool seat = false;   // (this render's)
  int64_t played = 0; bool playedOn = false; std::atomic<uint64_t> noteCount{0}; std::atomic<int64_t> noteLast{0};   // (notes(), lastNote())
  void alone(float *o, int frames) {
    if (onNow != playedOn) { playedOn = onNow; if (onNow) played = 0; }
    for (int i = 0; i < frames; ++i) {
      if (left == 0) { reach = std::min(VaultBlock, frames - i); block(base + i, onNow, bpmNow); left = VaultBlock; }
      const int at = VaultBlock - left--; lv += std::clamp(wantNow - lv, -1.f / 1024, 1.f / 1024); const float g = seat ? 1.f : lv * lv * 1.5625f; const float l = bufL[at] * g, r = bufR[at] * g; o[2 * i] = std::isfinite(l) ? l : 0; o[2 * i + 1] = std::isfinite(r) ? r : 0;
      played += onNow;
    }
  }
  ~Impl() { delete pending.exchange(nullptr); delete spent.exchange(nullptr); }
  void arrivals() {
    if (spent.load(std::memory_order_acquire) == nullptr) if (auto *e = pending.exchange(nullptr, std::memory_order_acq_rel)) { spent.store(engine.release(), std::memory_order_release); engine.reset(e); playedMachine = machineWant.load(std::memory_order_relaxed); ear.reset(); ear.params = vaultMachine(playedMachine).params; rings = 0; keysFresh = true; laneEpoch = -1; lanes = 0; swayed.fill(false); if (engine) { for (int k = 0; k < VaultSounds; ++k) engine->sound(k, mine[size_t(k)]); engine->key(scaleMask(tune.scale), tune.root); } }
    if (clear.exchange(false, std::memory_order_acq_rel)) { if (engine) engine->clear(); ear.reset(); rings = 0; queued = 0; running = seqRuns = false; keysFresh = true; }
    if (keysFresh.load(std::memory_order_relaxed) && keysMutex.try_lock()) { keysFresh = false; const bool other = ear.params && keysNext.midi.channel != heard.midi.channel; heard = keysNext; keysMutex.unlock(); if (other && engine) { ear.reset(); engine->letGo(); rings = 0; } ear.setup(heard.midi, heard.scale, heard.root); }
    if (tuneFresh.load(std::memory_order_relaxed) && tuneMutex.try_lock()) {
      tuneFresh = false; const Tune was = tune; tune = tuneNext; tuneMutex.unlock(); if (engine) engine->key(scaleMask(tune.scale), tune.root); partOf = -1; laneEpoch = -1; const double a = vaultSeqStepsPerBeat(was.seq.clock), b = vaultSeqStepsPerBeat(tune.seq.clock); seqStep *= b / a;
      if (was.seq.pitchSeed != tune.seq.pitchSeed && was.seq.rhythmSeed != tune.seq.rhythmSeed) seqStep = std::fmod(seqStep, b * 4);   // (a new sequence begins at home, in time with the bar that is going)
    }
    for (Mine q; mines.pop(q);) { mine[size_t(q.place)] = q.sound; if (engine) engine->sound(q.place, q.sound); mineTaken.store(q.serial, std::memory_order_release); }
    Set s; while (engine && sets.pop(s)) { if (vaultMachine(playedMachine).modulate) laneEpoch = -1;   // (what may be moved is chosen by the patch)
      laid[s.param] = -9; engine->set(s.param, s.v, s.now); ear.value[s.param] = s.v; ear.start[s.param] = -1; ear.caught[s.param] = false; }
  }
  Keys heard;
  // A host's block may end within a group of 32 (at a bar line, where it may let go of the seat): a note that falls after its
  // end waits for the next group, and is never begun if the seat is let go of there.
  struct Late { int note; float velocity; int frames; uint8_t press; }; std::array<Late, 16> late{}; int lates = 0, reach = VaultBlock;
  void begin(double at, int note, float velocity, int frames, uint8_t press) {   // at: frames into the group
    if (at < reach || lates >= int(late.size())) strike(note, velocity, frames, press); else late[size_t(lates++)] = {note, velocity, frames, press};
  }
  void waited(bool play) { for (int k = 0; play && k < lates; ++k) { const Late &q = late[size_t(k)]; strike(q.note, q.velocity, q.frames, q.press); } lates = 0; }
  void ringing(bool play) {
    for (int k = 0; k < rings;) {
      const size_t i = size_t(k); if (leanIn[i] > 0 && (leanIn[i] -= VaultBlock) <= 0) engine->touch(ring[i], float(lean[i]) / 127.f);
      ringLeft[i] -= VaultBlock; if (ringLeft[i] <= 0 || !play) { engine->off(ring[i], .5f); --rings; ring[i] = ring[size_t(rings)]; ringLeft[i] = ringLeft[size_t(rings)]; lean[i] = lean[size_t(rings)]; leanIn[i] = leanIn[size_t(rings)]; } else ++k;
    }
  }
  void strike(int note, float velocity, int frames, uint8_t press) {
    noteCount.fetch_add(1, std::memory_order_relaxed); noteLast.store(played, std::memory_order_relaxed);
    if (rings >= int(ring.size())) return; const int key = PhraseKeys + note; bool again = false; for (int j = 0; j < rings; ++j) if (ring[size_t(j)] == key) { ringLeft[size_t(j)] = frames; again = true; }
    engine->on(key, ear.sounds(note), velocity); if (again) return; const size_t i = size_t(rings++); ring[i] = int16_t(key); ringLeft[i] = frames; lean[i] = press; leanIn[i] = press ? int(std::min(frames * .4, VaultRate * .9)) : 0;
  }
  void sequence(bool on, float bpm) {   // one block of the SEQUENCER
    ringing(on); waited(on); if (!on) { if (seqRuns) { seqRuns = false; seqStep = 0; } return; } if (!seqRuns) { seqRuns = true; seqStep = 0; partOf = -1; }
    const double aStep = VaultRate * 60. / std::clamp(double(bpm), 20., 400.) / vaultSeqStepsPerBeat(tune.seq.clock); double from = seqStep; const double first = from, to = from + VaultBlock / aStep; const int length = std::max<int>(1, tune.seq.length);
    for (int guard = 0; from < to && guard < 4; ++guard) {
      const int64_t cycle = int64_t(std::floor(from / length)); if (cycle != partOf) { vaultSeqPart(tune.seq, tune.scale, tune.root, cycle, part); partOf = cycle; }
      const double begins = double(cycle) * length, end = std::min(to, begins + length); for (int k = 0; k < part.notes; ++k) { const auto &q = part.note[size_t(k)]; const double at = begins + double(q.at); if (at >= end) break; if (at >= from) begin((at - first) * aStep, q.note, float(q.velocity) / 127.f, std::max(VaultBlock, int(double(q.length) * aStep)), q.press); } from = end;
    }
    seqStep = to;
  }
  // MODULATION: laid over the panel, never written into it. The panel's own values come back when it stops, or lets one go.
  void modulation(bool on) {
    if (--laneWait > 0) return; laneWait = 4; const bool runs = on && tune.seq.on; const int64_t epoch = runs ? vaultSeqModEpoch(tune.seq, seqStep) : -2;
    if (epoch != laneEpoch) {
      laneEpoch = epoch; lanes = runs ? vaultSeqLanes(tune.seq, playedMachine, epoch, sways, ear.value.data()) : 0; std::array<bool, VaultParamsMax> now{}; for (int k = 0; k < lanes; ++k) if (sways[size_t(k)].param < VaultParamsMax) now[sways[size_t(k)].param] = true;
      for (int p = 0; p < ear.params; ++p) { if (swayed[size_t(p)] && !now[size_t(p)]) engine->set(p, ear.value[size_t(p)], false); if (now[size_t(p)] && !swayed[size_t(p)]) laid[size_t(p)] = -9; } swayed = now;
    }
    for (int k = 0; k < lanes; ++k) {
      const auto &l = sways[size_t(k)]; if (l.param == VaultSeqTouch) { const float v = vaultSeqMoved(l, 0, seqStep); for (int i = 0; i < rings; ++i) { leanIn[size_t(i)] = 0; engine->touch(ring[size_t(i)], v); } continue; }
      const float v = vaultSeqMoved(l, ear.value[l.param], seqStep); if (std::fabs(v - laid[l.param]) > 2e-4f) { laid[l.param] = v; engine->set(l.param, v, false); }
    }
  }
  void phrase(bool on, float bpm) {   // one block of it
    const bool play = on && yield <= 0; ringing(play); waited(play);
    if (yield > 0) yield -= 1 / VaultControlRate; if (!on) { phraseAt = -1; return; } if (phraseAt < 0) { phraseAt = 0; step = 0; }
    const auto &p = vaultPhrase(playedMachine, recipe.load(std::memory_order_relaxed)); if (!p.notes || p.length < 1) return;
    const double framesAStep = VaultRate * 60. / std::clamp(double(bpm), 20., 400.) / 4, was = step; step += VaultBlock / framesAStep;
    auto between = [&](double from, double to, double before = 0) { for (int k = 0; k < p.notes; ++k) { const auto &q = p.note[k]; if (q.at >= from && q.at < to) begin((before + q.at - (before ? 0 : was)) * framesAStep, ear.keyed(std::clamp(int(q.note) + (heard.scale >= 0 ? heard.root : 0), 0, 127)), float(q.velocity) / 127.f, int(q.length * framesAStep * .97), q.press); } };
    if (!play) { if (step >= p.length) step -= p.length; return; }
    if (was == 0) between(0, 1e-9); between(std::nextafter(was, 1e9), std::min(step, double(p.length)) + 1e-12); if (step >= p.length) { step -= p.length; between(0, step + 1e-12, std::max(1e-9, p.length - was)); if (step == 0) step = 1e-9; }
  }
  void block(int pos, bool on, float bpm) {
    arrivals(); if (!engine) { std::fill(bufL, bufL + VaultBlock, 0.f); std::fill(bufR, bufR + VaultBlock, 0.f); queued = 0; return; }
    ear.octave = octave.load(std::memory_order_relaxed); int k = 0; for (; k < queued && due[size_t(k)] < pos + VaultBlock; ++k) { const auto &q = queue[size_t(k)]; const int note = ear.lastNote; (void)note; const uint32_t was = ear.events; ear.hear(q, *engine); if (ear.events != was && (q.bytes[0] & 0xf0) == 0x90 && q.bytes[2]) yield = 6; }   // (somebody plays: the phrase leaves them room)
    if (k) { for (int j = k; j < queued; ++j) { queue[size_t(j - k)] = queue[size_t(j)]; due[size_t(j - k)] = due[size_t(j)]; } queued -= k; }
    for (int j = 0; j < ear.moved; ++j) { const auto &m = ear.moves[size_t(j)]; laid[m.param] = -9; engine->set(m.param, m.v, false); came.push(m); } ear.moved = 0;
    if (ear.learned >= 0) { learned.store(ear.learned, std::memory_order_relaxed); ear.learned = -1; } if (ear.program >= 0) { program.store(ear.program, std::memory_order_relaxed); ear.program = -1; }
    if (tune.seq.on) { phraseAt = -1; sequence(on, bpm); } else { seqRuns = false; phrase(on, bpm); } modulation(on); engine->beat(!on ? -1. : tune.seq.on ? seqStep * 4 / vaultSeqStepsPerBeat(tune.seq.clock) : step, bpm); if (!engine->render(bufL, bufR)) { std::fill(bufL, bufL + VaultBlock, 0.f); std::fill(bufR, bufR + VaultBlock, 0.f); }
    if ((since += VaultBlock) >= 1400 && viewMutex.try_lock()) { since = 0; engine->view(view); view.left = pkL; view.right = pkR; pkL *= .75f; pkR *= .75f; view.bend = ear.bendNow; view.touch = ear.touchNow; view.events = ear.events; view.lastChannel = ear.lastChannel; view.lastNote = ear.lastNote; view.step = seqRuns ? seqStep : -1; viewMutex.unlock(); viewFresh.store(true, std::memory_order_release); }
  }
};

VaultAudio::VaultAudio() : impl(new Impl) {}
VaultAudio::~VaultAudio() = default;
void VaultAudio::rest() { enabled.store(false); playingWant.store(false); gateOpen.store(true); impl.reset(); }
void VaultAudio::wake() { if (!impl) impl.reset(new Impl); }
uint64_t VaultAudio::notes() const { return impl->noteCount.load(std::memory_order_relaxed); }
int64_t VaultAudio::lastNote() const { return impl->noteLast.load(std::memory_order_relaxed); }
void VaultAudio::restart() { impl->known.fill(false); impl->keysKnown = impl->tuneKnown = false; impl->clear.store(true, std::memory_order_release); }
void VaultAudio::submit(const VaultState &s, int scale, int root, int keyScale, int keyRoot) {
  auto &I = *impl; delete I.spent.exchange(nullptr, std::memory_order_acq_rel); level.store(s.level, std::memory_order_relaxed); I.octave.store(s.octave, std::memory_order_relaxed); if (!hosted) tempo.store(float(s.tempo), std::memory_order_relaxed);
  if (!hosted) {
    if (!I.buses) { I.buses = std::make_unique<EffectBuses>(); I.busesReady.store(I.buses.get(), std::memory_order_release); }
    VaultReverb r = s.reverb; uint64_t w = 0; for (int f = 0; f < VaultReverbFields; ++f) w |= uint64_t(std::clamp(vaultReverbField(r, f), 0, 100)) << (8 * f); I.verbWant.store(w, std::memory_order_relaxed);
    VaultDelay d = s.delay; uint32_t e = 0; for (int f = 0; f < VaultDelayFields; ++f) e |= uint32_t(std::clamp(vaultDelayField(d, f), 0, 100)) << (8 * f); I.echoWant.store(e, std::memory_order_relaxed);
  }
  if (s.patch.machine != I.machine) {
    if (s.patch.machine < 0) { if (I.known[0]) { I.known.fill(false); I.clear.store(true, std::memory_order_release); } I.machine = -1; return; }
    I.machineWant.store(s.patch.machine, std::memory_order_relaxed); delete I.pending.exchange(vaultEngine(s.patch.machine).release(), std::memory_order_acq_rel); I.machine = s.patch.machine; I.known.fill(false);
    if (const auto &m = vaultMachine(I.machine); m.spare) for (int p = 0; p < m.params; ++p) if (m.spare(s.patch.v.data(), p)) { I.sent[size_t(p)] = m.param[p].def; I.known[size_t(p)] = true; }   // (as a new engine has it)
  }
  if (I.machine < 0) return; const VaultPatch &patch = s.hear && s.hear->machine == s.patch.machine ? *s.hear : s.patch; I.recipe.store(patch.recipe, std::memory_order_relaxed);
  if (!I.keysKnown || !(I.keysSent.midi == s.midi) || I.keysSent.scale != scale || I.keysSent.root != root) { std::lock_guard<std::mutex> l(I.keysMutex); I.keysSent = I.keysNext = Keys{s.midi, scale, root}; I.keysKnown = true; I.keysFresh = true; }
  { vaultSeqTargets(I.machine); const Tune t{s.seq, scale >= 0 ? scale : keyScale >= 0 ? keyScale : int(s.seq.scale), scale >= 0 ? root : keyScale >= 0 ? keyRoot : int(s.seq.root)}; if (!I.tuneKnown || t.seq != I.tuneSent.seq || t.scale != I.tuneSent.scale || t.root != I.tuneSent.root) { std::lock_guard<std::mutex> l(I.tuneMutex); I.tuneSent = I.tuneNext = t; I.tuneKnown = true; I.tuneFresh = true; } }
  { const uint32_t had = I.mineTaken.load(std::memory_order_acquire); while (!I.mineOld.empty() && int32_t(had - I.mineOld.front().first) >= 0) I.mineOld.erase(I.mineOld.begin()); }
  for (int k = 0; k < VaultSounds; ++k) { auto &was = I.mineSent[size_t(k)]; const auto &now = patch.sound[size_t(k)]; if (was == now || !I.mines.push({k, now.get(), I.mineSerial + 1})) continue; ++I.mineSerial; if (was) I.mineOld.push_back({I.mineSerial, was}); was = now; }
  const int n = vaultMachine(I.machine).params; for (int p = 0; p < n; ++p) { const size_t i = size_t(p); if (I.known[i] && I.sent[i] == patch.v[i]) continue; if (!I.sets.push({uint16_t(p), !I.known[i], patch.v[i]})) break; I.sent[i] = patch.v[i]; I.known[i] = true; }
}
void VaultAudio::report(VaultState &s) {
  auto &I = *impl; s.moved = false; VaultEar::Move m; while (I.came.pop(m)) { if (s.patch.machine == I.machine && I.known[m.param]) { s.came.push_back({m.param, m.v}); I.sent[m.param] = m.v; s.moved = true; } }
  if (const int c = I.learned.exchange(-1); c >= 0) s.heardCc = c; if (const int c = I.program.exchange(-1); c >= 0) s.heardProgram = c;
  if (I.viewFresh.exchange(false, std::memory_order_acq_rel)) { std::lock_guard<std::mutex> l(I.viewMutex); const bool sounding = I.view.left > 1e-4f || s.view.left > 1e-4f || I.view.events != s.view.events; s.view = I.view; s.moved |= sounding; }
}
void VaultAudio::hear(const MidiEvent *e, const int *at, int n) { auto &I = *impl; for (int k = 0; k < n && I.queued < int(I.queue.size()); ++k) { I.queue[size_t(I.queued)] = e[k]; I.due[size_t(I.queued++)] = at[k]; } }
void VaultAudio::setLifeblood(FxAudio *n) { if (impl) impl->network.store(n, std::memory_order_release); }
FxTrackSource *VaultAudio::source() { return &impl->lane; }
bool VaultAudio::render(float *o, int frames, float *chans) {
  FlushDenormals ftz; auto &I = *impl; if (!hosted) { I.own.gather(port.load(std::memory_order_acquire), frames); hear(I.own.event.data(), I.own.at.data(), I.own.n); }
  const bool on = playingWant.load(std::memory_order_relaxed) && gateOpen.load(std::memory_order_relaxed) && active(); const float bpm = tempo.load(std::memory_order_relaxed), want = level.load(std::memory_order_relaxed);
  const uint16_t present = hosted ? 3 : speakerPresent(); const bool many = chans && (present & ~3); int all = 0; for (int c = 0; c < SpeakerChannels; ++c) all += present >> c & 1; const float a = 1.35f / std::sqrt(float(std::max(2, all)) * .5f);
  EffectBuses *const buses = hosted ? nullptr : I.busesReady.load(std::memory_order_acquire); const uint32_t ew = I.echoWant.load(std::memory_order_relaxed); const float echoAt = float(ew & 255) * .01f, wetEcho = std::min(1.f, echoAt * 2) * 1.54f, dryEcho = std::min(1.f, 2 - echoAt * 2); const uint64_t vw = I.verbWant.load(std::memory_order_relaxed); const float wetLevel = float(vw & 255) * .01f, mixAt = float(vw >> (8 * VrMix) & 255) * .01f, wetTo = wetLevel * std::min(1.f, mixAt * 2), dryTo = 1 - std::max(0.f, mixAt * 2 - 1) * std::min(1.f, wetLevel * 20);   // (REVERB at 0 is off, whatever MIX says)
  if (buses && (vw >> 16 != I.verbSeen || ew >> 8 != I.echoSeen)) { I.verbSeen = vw >> 16; I.echoSeen = ew >> 8; auto e = [&](int k) { return uint8_t(ew >> (8 * k) & 255); }; auto f = [&](int k) { return uint8_t(vw >> (8 * k) & 255); }; MasterSettings ms; ms.extra[8] = {{e(VdTime), e(VdFeedback), 100}}; ms.extra[9] = {{f(VrDecay), f(VrLow), f(VrHigh)}}; ms.reverbSpace = {{f(VrPredelay), f(VrWidth), 20, 75}}; buses->configureMaster(ms); buses->setDelayColor(e(VdTone)); }
  I.onNow = on; I.bpmNow = bpm; I.wantNow = want; I.seat = hosted; auto *rec = hosted ? nullptr : recorder.load(std::memory_order_acquire);
  for (int from = 0; from < frames; from += 256) {
    const int n = std::min(256, frames - from); float *x = o + from * 2; I.base = from; FxAudio *const net = hosted ? nullptr : I.network.load(std::memory_order_acquire);
    if (net) net->render(x, n); else I.alone(x, n);   // (LIFEBLOOD asks for the synthesizer itself: Alone)
    for (int i = 0; i < n; ++i) {
      float l = x[2 * i], r = x[2 * i + 1]; if (!std::isfinite(l)) l = 0; if (!std::isfinite(r)) r = 0;
      if (buses) {
        I.dryE += std::clamp(dryEcho - I.dryE, -1.f / 2048, 1.f / 2048); I.wetE += std::clamp(wetEcho - I.wetE, -1.f / 2048, 1.f / 2048);
        if (I.wetE > 0) { I.echoing = true; float u = 0, v = 0; buses->delay(l, r, u, v); l = l * I.dryE + u * I.wetE; r = r * I.dryE + v * I.wetE; } else if (I.echoing) { I.echoing = false; buses->clearDelay(); }
        I.dry += std::clamp(dryTo - I.dry, -1.f / 2048, 1.f / 2048); I.wet += std::clamp(wetTo - I.wet, -1.f / 2048, 1.f / 2048);
        if (I.wet > 0) { I.wetting = true; float u = 0, v = 0; buses->reverb(l * .7f, r * .7f, u, v); l = l * I.dry + (std::isfinite(u) ? u * I.wet : 0); r = r * I.dry + (std::isfinite(v) ? v * I.wet : 0); }
        else if (I.wetting) { I.wetting = false; buses->clearReverb(); }
      }
      const float pk = std::max(std::fabs(l), std::fabs(r)), need = pk * I.lim > .89f ? .89f / pk : 1.f; if (need < I.lim) I.lim = need; else I.lim += (1 - I.lim) * .0002f;
      l = std::clamp(l * I.lim, -.98f, .98f); r = std::clamp(r * I.lim, -.98f, .98f); x[2 * i] = l; x[2 * i + 1] = r; I.pkL = std::max(I.pkL, std::fabs(l)); I.pkR = std::max(I.pkR, std::fabs(r));
      if (many) { float *f = chans + size_t(from + i) * SpeakerChannels; for (int c = 0; c < SpeakerChannels; ++c) { float &q = I.cg[size_t(c)]; q += std::clamp((present >> c & 1 ? a : 0.f) - q, -1.f / 1024, 1.f / 1024); f[c] = (c & 1 ? r : l) * q; } }   // (left on the odd speakers, right on the even)
    }
    if (rec) { const float *stems[StudioStemSlots]{}; stems[0] = net ? I.stem : x; rec->block(x, n, stems, on); }   // (the stem: before LIFEBLOOD and REVERB where there is a network)
  }
  for (int k = 0; k < I.queued; ++k) I.due[size_t(k)] -= frames;
  return many;
}

void VaultRackAudio::tracks(float (*lanes)[512], int frames) {
  inbox.gather(port.load(std::memory_order_acquire), frames); for (int k = 0; k < inbox.n; ++k) { const auto &b = inbox.event[size_t(k)].bytes; hits += (b[0] & 0xf0) == 0x90 && b[2] > 0; }
  for (int t = 0; t < VaultRackTracks; ++t) {
    const size_t k = size_t(t); float *o = lanes[t]; if (!rack[k].active()) { std::fill(o, o + frames * 2, 0.f); continue; } rack[k].hear(inbox.event.data(), inbox.at.data(), inbox.n); rack[k].render(o, frames);
    const float p = std::clamp(pans[k].load(std::memory_order_relaxed), -1.f, 1.f), th = (p + 1) * 3.14159265f / 4, l = rack[k].seatLevel() * trims[k], tl = std::cos(th) * 1.41421356f * l, tr = std::sin(th) * 1.41421356f * l, sl = (tl - gl[k]) / float(frames), sr = (tr - gr[k]) / float(frames);
    float a = gl[k], b = gr[k]; for (int i = 0; i < frames; ++i) { a += sl; b += sr; o[2 * i] *= a; o[2 * i + 1] *= b; } gl[k] = tl; gr[k] = tr;
  }
  lastLanes = lanes; lastFrames = frames;
}
void VaultRackAudio::sends(float *delay, float *reverb, int frames) {
  if (!lastLanes) return; const int n = std::min(frames, lastFrames); for (int t = 0; t < VaultRackTracks; ++t) { if (!rack[size_t(t)].active()) continue; const float d = delays[size_t(t)].load(std::memory_order_relaxed), r = reverbs[size_t(t)].load(std::memory_order_relaxed); if (d <= 0 && r <= 0) continue; for (int i = 0; i < n * 2; ++i) { delay[i] += lastLanes[t][i] * d; reverb[i] += lastLanes[t][i] * r; } }
}

std::vector<float> vaultRenderOffline(const VaultPatch &p, const std::vector<VaultPlayed> &notes, double seconds, double *cpu) {
  auto e = vaultEngine(p.machine); std::vector<float> o; if (!e) return o; FlushDenormals ftz; for (int k = 0; k < vaultMachine(p.machine).params; ++k) e->set(k, p.v[size_t(k)], true); for (int k = 0; k < VaultSounds; ++k) e->sound(k, p.sound[size_t(k)].get()); e->settle(); const int blocks = int(seconds * VaultControlRate); o.reserve(size_t(blocks) * VaultBlock * 2); float l[VaultBlock], r[VaultBlock]; double spent = 0;
  for (int b = 0; b < blocks; ++b) {
    const double t = b / double(VaultControlRate), u = (b + 1) / double(VaultControlRate); for (auto &q : notes) { if (q.at + q.length >= t && q.at + q.length < u) e->off(q.note, .5f); if (q.at >= t && q.at < u) e->on(q.note, float(q.note), q.velocity); if (q.press > 0 && q.at + .3 >= t && q.at + .3 < u) e->touch(q.note, q.press); }
    e->beat(t * 8, 120); const auto c = std::chrono::steady_clock::now(); if (!e->render(l, r)) { std::fill(l, l + VaultBlock, 0.f); std::fill(r, r + VaultBlock, 0.f); } spent += std::chrono::duration<double>(std::chrono::steady_clock::now() - c).count(); for (int i = 0; i < VaultBlock; ++i) { o.push_back(l[i]); o.push_back(r[i]); }
  }
  if (cpu) *cpu = spent / seconds; return o;
}
} // namespace amalthea
