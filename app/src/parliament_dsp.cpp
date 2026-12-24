// PARLIAMENT's audio: the hosted engines' tracks mixed as seats (parliament_dsp.hpp).
#include "speakers.hpp"
#include "dj_filter.hpp"
#include "parliament_dsp.hpp"
#include "effects.hpp"
#include "fx_audio.hpp"
#include "studio_recorder.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <mutex>
namespace amalthea {
namespace {
constexpr int Rate = 44100;
constexpr int Ramp = 128;   // frames a seat takes to open, close, mute or unmute (no clicks)
struct Patch {
  std::array<ParliamentSeat, ParliamentPlaces> seat{};
  std::array<bool, ParliamentSeats> audible{};
  int tempo = 120;
  GranolaFx fx;
  bool running = false;
  uint32_t starts = 0;
  uint8_t leaving = 0;double leaveBar = 0;
};
struct FlushDenormals {
#if defined(__aarch64__)
  uint64_t previous = 0;
  FlushDenormals() { asm volatile("mrs %0, fpcr" : "=r"(previous)); uint64_t v = previous | (uint64_t(1) << 24); asm volatile("msr fpcr, %0" ::"r"(v)); }
  ~FlushDenormals() { asm volatile("msr fpcr, %0" ::"r"(previous)); }
#endif
};
} // namespace

float ParliamentAudio::engineGain(int kind) {
  // GRANOLA and DRUMATIC sum their lanes at .7; the TRACKER at full level; ARSONIST's master brings its mix down by
  // MASTER squared (.8 by default) and .9.
  switch (kind) {
    case PkTracker: return 1.f;
    case PkDrumatic: return .7f;
    case PkGranola: return .7f;
    case PkArsonist: return .58f;
    case PkAttic: return 1.f;   // (each ATTIC levelled by its draw, -20 dB RMS, its own limiter)
    case PkVault: return 1.f;
    case PkFireflies: return 1.f;
    case PkUniverse: return 1.f;  // (levelled by itself, -19 dB RMS, its own limiter)
    case PkPlexus: return 1.f;  // (a loop as loud as what was played into it)
    default: return 0.f;
  }
}

struct ParliamentAudio::Impl {
  std::array<FxTrackSource *, ParliamentKinds> engine{};
  std::mutex pendingMutex;Patch pending;bool fresh = false;
  Patch patch;
  std::atomic<FxAudio *> network{nullptr};
  std::atomic<StudioRecorder *> recorder{nullptr};
  // the engines' lanes this block, by kind
  float lanes[ParliamentKinds][12][512];
  float delayBus[512]{}, reverbBus[512]{};
  float seatLane[ParliamentSeats][512];
  float netLane[ParliamentSeats][512];   // .. and as LIFEBLOOD gives them back, for SPEAKERS
  float sendD[ParliamentKinds][32]{}, sendR[ParliamentKinds][32]{};   // each engine's tracks' sends (sendLevels)
  SpeakerTracks spread;   // SPEAKERS: the seats spread over the channels
  int ranFrames = 0;   // frames seats() rendered for the network this chunk
  // the transport: beats since it started; each seat waiting for its bar, and its gain now
  uint32_t starts = 0;bool running = false;double beat = 0;
  std::array<bool, ParliamentSeats> wasPlaying{}, waiting{};
  std::array<float, ParliamentSeats> gain{};
  std::array<float, ParliamentSeats> meter{};
  EffectBuses buses{false};GranolaFx fxSeen;bool fxConfigured = false;
  float compEnvelope = 0, limitGain = 1;
  std::mutex reportMutex;
  std::array<float, ParliamentSeats> repMeter{};std::array<bool, ParliamentSeats> repHeard{};double repBeat = 0;

  void adopt() {
    if (!pendingMutex.try_lock()) return;
    if (fresh) { patch = pending;fresh = false; }
    if (!fxConfigured || patch.fx != fxSeen) {
      fxSeen = patch.fx;fxConfigured = true;
      MasterSettings m;
      m.extra[8] = {{uint8_t(fxSeen.delayTime), uint8_t(fxSeen.delayFeedback), 100}};
      m.extra[9] = {{uint8_t(fxSeen.reverbDecay), uint8_t(fxSeen.reverbLow), uint8_t(fxSeen.reverbHigh)}};
      m.reverbSpace = {{uint8_t(fxSeen.reverbPredelay), uint8_t(fxSeen.reverbWidth), 20, 75}};
      buses.configureMaster(m);buses.setDelayColor(fxSeen.delayTone);
    }
    pendingMutex.unlock();
  }

  // Every engine over [at, at + n) of the block, held as `held` says; the sends into the buses.
  void engines(int at, int n, const std::array<uint32_t, ParliamentKinds> &held) {
    static constexpr int order[] = {PkTracker, PkDrumatic, PkGranola, PkArsonist, PkAttic, PkUniverse, PkVault, PkFireflies, PkPlexus};   // (PLEXUS last: it hears the others)
    static_assert(sizeof order / sizeof *order == ParliamentKinds - 1, "every engine");
    for (int kind : order) {
      auto *e = engine[size_t(kind)];
      if (!e) continue;
      e->hold(held[size_t(kind)]);
      float trim[32];std::fill(trim, trim + 32, 1.f);
      for (const auto &s : patch.seat) if (s.kind == kind && s.index >= 0 && s.index < 32) trim[s.index] = s.level / .8f;
      e->trim(trim);
      // PLEXUS, the last engine: each of its seats hears the seats it was given, as they sound in the chamber
      for (int t = 0; t < (kind == PkPlexus ? parliamentCapacity(kind) : 0); ++t) {
        const uint32_t want = e->listens(t);
        float sum[512]{}; bool any = false;
        for (int k = 0; k < ParliamentSeats; ++k) {
          const auto &s = patch.seat[size_t(k)];
          if (!(want >> k & 1) || s.kind <= PkEmpty || s.kind >= ParliamentKinds || s.index < 0 || s.index >= parliamentCapacity(s.kind)) continue;
          if (s.kind == kind) { if (s.index != t) { e->late(s.index, gain[size_t(k)] * engineGain(kind), sum, n); any = true; } continue; }
          const float a = engineGain(s.kind) * gain[size_t(k)]; const float *x = lanes[s.kind][s.index] + at * 2;
          if (a > 0) for (int i = 0; i < n * 2; ++i) sum[i] += x[i] * a;
          any = true;
        }
        e->hear(t, any ? sum : nullptr, n);
      }
      if (kind == PkPlexus) { const double barFrames = 4 * 60.0 * Rate / std::max(1, patch.tempo); e->clock(running ? barFrames : 0, (beat / 4 - std::floor(beat / 4)) * barFrames + at); }
      float part[12][512];
      e->tracks(at ? part : lanes[kind], n);
      if (at) for (int t = 0; t < parliamentCapacity(kind); ++t) std::copy(part[t], part[t] + n * 2, lanes[kind][t] + at * 2);
      const float g = engineGain(kind);
      float d[512]{}, r[512]{};
      e->sends(d, r, n);
      e->sendLevels(sendD[kind], sendR[kind]);
      for (int i = 0; i < n * 2; ++i) { delayBus[at * 2 + i] += d[i] * g;reverbBus[at * 2 + i] += r[i] * g; }
    }
  }
  // the engines' tracks held this moment: the seats waiting for their bar, and the seats stopped (a snapshot's seat
  // leaving plays on until its bar line: `past` says whether that line is behind)
  std::array<uint32_t, ParliamentKinds> heldNow(bool past) const {
    std::array<uint32_t, ParliamentKinds> h{};
    for (int k = 0; k < ParliamentSeats; ++k) {
      const auto &s = patch.seat[size_t(k)];
      const bool stopped = !s.playing && (past || !(patch.leaving >> k & 1));
      if ((waiting[size_t(k)] || stopped) && s.kind > PkEmpty && s.kind < ParliamentKinds && s.index >= 0 && s.index < 32) h[size_t(s.kind)] |= 1u << s.index;
    }
    return h;
  }
  // Every engine over n frames; the seats' lanes from them; the sends into the buses. A seat started while others play
  // waits (its track held in its engine, silent and not started) and starts on the next bar line, from its first step.
  DjPartFilter dj;   // (the Brick Pro's DJ filter, locked to a seat)
  void seats(int n) {
    adopt();
    // the transport (re)started: the bar count begins now and the seats playing start at once
    if (patch.starts != starts) {
      starts = patch.starts;beat = 0;
      for (int k = 0; k < ParliamentSeats; ++k) { waiting[size_t(k)] = false;wasPlaying[size_t(k)] = patch.seat[size_t(k)].playing; }
    }
    running = patch.running;
    for (int k = 0; k < ParliamentSeats; ++k) {
      const bool on = patch.seat[size_t(k)].playing;
      if (on && !wasPlaying[size_t(k)]) waiting[size_t(k)] = running;
      if (!on) waiting[size_t(k)] = false;
      wasPlaying[size_t(k)] = on;
    }
    std::fill(delayBus, delayBus + n * 2, 0.f);std::fill(reverbBus, reverbBus + n * 2, 0.f);
    // the next bar line within this block (frames from its start; -1: none)
    const double beatsPerFrame = double(patch.tempo) / (60.0 * Rate);
    int barAt = -1;
    if (running) {
      const double nextBar = (std::floor(beat / 4 + 1e-9) + 1) * 4;
      const double frames = (nextBar - beat) / beatsPerFrame;
      if (frames < n) barAt = std::max(0, int(std::ceil(frames)));
    }
    bool anyWaiting = false;for (bool w : waiting) anyWaiting |= w;
    const bool pastNow = beat >= patch.leaveBar - 1e-6;
    const bool leaveHere = patch.leaving && !pastNow && barAt >= 0 && std::fabs((std::floor(beat / 4 + 1e-9) + 1) * 4 - patch.leaveBar) < 1e-6;
    if (barAt >= 0 && (anyWaiting || leaveHere)) {
      if (barAt > 0) engines(0, barAt, heldNow(pastNow));
      waiting.fill(false);
      engines(barAt, n - barAt, heldNow(pastNow || leaveHere));
    } else engines(0, n, heldNow(pastNow));
    for (int k = 0; k < ParliamentSeats; ++k) {
      const auto &s = patch.seat[size_t(k)];
      float *o = seatLane[k];
      if (s.kind == PkEmpty || s.index < 0 || s.index >= parliamentCapacity(s.kind)) {
        std::fill(o, o + n * 2, 0.f);gain[size_t(k)] = 0;continue;
      }
      const float *in = lanes[s.kind][s.index];
      const float level = engineGain(s.kind);   // (the seat's LEVEL is the engine's: trim())
      const float target = patch.audible[size_t(k)] ? 1.f : 0.f;   // (a seat stopped: its tail rings)
      float peak = 0;
      for (int f = 0; f < n; ++f) {
        float &g = gain[size_t(k)];
        if (g < target) g = std::min(target, g + 1.f / Ramp); else if (g > target) g = std::max(target, g - 1.f / Ramp);
        const float a = g * level;
        o[f * 2] = in[f * 2] * a;o[f * 2 + 1] = in[f * 2 + 1] * a;
        peak = std::max(peak, std::max(std::fabs(o[f * 2]), std::fabs(o[f * 2 + 1])));
      }
      meter[size_t(k)] = std::max(peak, meter[size_t(k)] * .97f);
    }
    // The Brick Pro's DJ filter locked to a seat: on what the seat plays into the chamber (its sends are its own).
    { const int k = dj.follow(DjTarget::Parliament); if (k >= 0 && k < ParliamentSeats) dj.f.process(seatLane[k], n, 2, dj.value(), Rate); }
    if (running) beat += n * beatsPerFrame;
  }

  void publish() {
    if (!reportMutex.try_lock()) return;
    repMeter = meter;repBeat = beat;
    for (int k = 0; k < ParliamentSeats; ++k) repHeard[size_t(k)] = !waiting[size_t(k)] && patch.seat[size_t(k)].playing;
    reportMutex.unlock();
  }
};

ParliamentAudio::ParliamentAudio(FxTrackSource &tracker, FxTrackSource &drumatic, FxTrackSource &granola, FxTrackSource &arsonist, FxTrackSource *attic, FxTrackSource *plexus, FxTrackSource *universe, FxTrackSource *vault, FxTrackSource *fireflies) : impl(std::make_unique<Impl>()) {
  impl->engine[PkTracker] = &tracker;impl->engine[PkDrumatic] = &drumatic;impl->engine[PkGranola] = &granola;impl->engine[PkArsonist] = &arsonist;impl->engine[PkAttic] = attic;impl->engine[PkPlexus] = plexus;impl->engine[PkUniverse] = universe;impl->engine[PkVault] = vault;impl->engine[PkFireflies] = fireflies;
}
ParliamentAudio::~ParliamentAudio() = default;
void ParliamentAudio::activate(bool on) { enabled.store(on, std::memory_order_release); }
void ParliamentAudio::setLifeblood(FxAudio *net) { impl->network.store(net, std::memory_order_release); }
void ParliamentAudio::setRecorder(StudioRecorder *r) { impl->recorder.store(r, std::memory_order_release); }

void ParliamentAudio::submit(const ParliamentState &st) {
  Patch p;
  p.seat = st.seat;
  for (int k = 0; k < ParliamentSeats; ++k) p.audible[size_t(k)] = st.audible(k);
  p.tempo = std::clamp(st.tempo, ParliamentTempoMin, ParliamentTempoMax);p.fx = st.fx;p.running = st.running;p.starts = st.starts;p.leaving = st.leaving;p.leaveBar = st.leaveBar;
  std::lock_guard<std::mutex> lock(impl->pendingMutex);
  impl->pending = p;impl->fresh = true;
}

void ParliamentAudio::report(ParliamentState &st) {
  std::lock_guard<std::mutex> lock(impl->reportMutex);
  st.meter = impl->repMeter;st.heard = impl->repHeard;st.beat = impl->repBeat;
}

void ParliamentAudio::tracks(float (*lanes)[512], int frames) {
  FlushDenormals ftz;
  frames = std::min(frames, 256);
  impl->seats(frames);impl->ranFrames = frames;
  for (int k = 0; k < ParliamentSeats; ++k) std::copy(impl->seatLane[k], impl->seatLane[k] + frames * 2, lanes[k]);
  impl->publish();
}

void ParliamentAudio::booth(const Booth &b, int n, float (*out)[512], float (*delay)[512], float (*reverb)[512]) {
  auto &m = *impl;
  m.adopt();
  n = std::min(n, 256);
  for (int kind = PkTracker; kind < ParliamentKinds; ++kind) {
    if (!(b.kinds >> kind & 1)) continue;
    std::fill(out[kind], out[kind] + n * 2, 0.f);std::fill(delay[kind], delay[kind] + n * 2, 0.f);std::fill(reverb[kind], reverb[kind] + n * 2, 0.f);
    auto *e = m.engine[size_t(kind)];
    int index = -1;
    for (const auto &s : m.patch.seat) if (s.kind == kind && s.index >= 0 && s.index < parliamentCapacity(kind)) { index = s.index;break; }
    if (!e || index < 0) continue;
    e->hold(b.open >> kind & 1 ? 0u : 1u << index);
    float trim[32];std::fill(trim, trim + 32, 1.f);
    e->trim(trim);
    if (kind == PkPlexus) {
      for (int t = 0; t < parliamentCapacity(kind); ++t) e->hear(t, e->listens(t) ? b.hear : nullptr, n);
      e->clock(b.barFrames, b.barAt);
    }
    e->tracks(m.lanes[kind], n);
    e->sends(delay[kind], reverb[kind], n);
    const float g = engineGain(kind);
    const float *x = m.lanes[kind][index];
    for (int i = 0; i < n * 2; ++i) { out[kind][i] = x[i] * g;delay[kind][i] *= g;reverb[kind][i] *= g; }
  }
}

uint32_t ParliamentAudio::struck(int kind) const { const auto *e = impl->engine[size_t(kind)];return e ? e->struck() : 0; }

bool ParliamentAudio::render(float *out, int frames, float *chans) {
  FlushDenormals ftz;
  auto &m = *impl;
  const uint16_t present = speakerPresent();
  std::array<uint8_t, ParliamentSeats> outs{};for (int k = 0; k < ParliamentSeats; ++k) outs[size_t(k)] = m.patch.seat[size_t(k)].kind == PkEmpty ? 0 : m.patch.seat[size_t(k)].out;
  const bool spreads = chans && SpeakerTracks::spreads(outs.data(), ParliamentSeats, present);
  for (int at = 0; at < frames; at += 256) {
    const int n = std::min(256, frames - at);
    float *o = out + at * 2;
    float compGain[256], dRet[512], rRet[512];
    // LIFEBLOOD on: the network renders the seats (it calls tracks(), which also fills the sends)
    auto *net = m.network.load(std::memory_order_acquire);
    bool laned = !net, netted = false;
    if (net) { m.ranFrames = 0;if (spreads) laned = netted = net->render(o, n, m.netLane, ParliamentSeats); else net->render(o, n); }
    if (!net || m.ranFrames != n) {   // (no network, or it took no seats: they play dry)
      laned = true;netted = false;
      m.seats(n);
      m.publish();
      for (int f = 0; f < n * 2; ++f) { float x = 0;for (int k = 0; k < ParliamentSeats; ++k) x += m.seatLane[k][f];o[f] = x; }
    }
    // the COMPRESSOR on the dry mix, before the returns (GRANOLA's)
    const auto &x = m.patch.fx;
    const float threshold = granolaCompThreshold(x.compThreshold), ratio = granolaCompRatio(x.compRatio);
    auto smoothing = [](float seconds) { return 1 - std::exp(-1 / (Rate * seconds)); };
    const float attack = smoothing(granolaCompAttackSeconds(x.compAttack)), release = smoothing(granolaCompReleaseSeconds(x.compRelease));
    for (int f = 0; f < n; ++f) {
      const float peak = std::max(std::fabs(o[f * 2]), std::fabs(o[f * 2 + 1]));
      m.compEnvelope += (peak > m.compEnvelope ? attack : release) * (peak - m.compEnvelope);
      const float gain = m.compEnvelope > threshold ? std::pow(threshold / std::max(m.compEnvelope, 1e-12f), 1 - 1 / ratio) : 1.f;
      o[f * 2] *= gain;o[f * 2 + 1] *= gain;
      compGain[f] = gain;
    }
    // the master DELAY and REVERB returns, fed by every seat's own sends
    const float dLevel = x.delayLevel * .01f * 2.4f, rLevel = x.reverbLevel * .01f;
    for (int f = 0; f < n; ++f) {
      float dl = 0, dr = 0, rl = 0, rr = 0;
      m.buses.delay(m.delayBus[f * 2], m.delayBus[f * 2 + 1], dl, dr);
      m.buses.reverb(m.reverbBus[f * 2], m.reverbBus[f * 2 + 1], rl, rr);
      o[f * 2] += dl * dLevel + rl * rLevel;o[f * 2 + 1] += dr * dLevel + rr * rLevel;
      dRet[f * 2] = dl * dLevel;dRet[f * 2 + 1] = dr * dLevel;rRet[f * 2] = rl * rLevel;rRet[f * 2 + 1] = rr * rLevel;
    }
    // the limiter: peaks above -1 dBFS pull the gain down at once, it recovers over ~200 ms
    for (int f = 0; f < n; ++f) {
      const float peak = std::max(std::fabs(o[f * 2]), std::fabs(o[f * 2 + 1]));
      const float need = peak * m.limitGain > .89f ? .89f / peak : 1.f;
      if (need < m.limitGain) m.limitGain = need; else m.limitGain += (1 - m.limitGain) * .00012f;
      for (int c = 0; c < 2; ++c) { const float y = o[f * 2 + c] * m.limitGain;o[f * 2 + c] = std::isfinite(y) ? std::clamp(y, -.98f, .98f) : 0.f; }
    }
    if (auto *rec = m.recorder.load(std::memory_order_acquire)) {
      const float *stems[StudioStemSlots]{};
      if (rec->armed()) for (int k = 0; k < ParliamentSeats; ++k) if (m.patch.seat[size_t(k)].kind != PkEmpty) stems[k] = m.seatLane[k];
      rec->block(o, n, stems, m.running);
    }
    // SPEAKERS: each seat on its OUT with its share of the DELAY and REVERB (speakers.hpp), each channel limited
    if (spreads) {
      static const float silent[512] = {};
      const float *ln[ParliamentSeats];float dSent[ParliamentSeats], rSent[ParliamentSeats];
      for (int k = 0; k < ParliamentSeats; ++k) {
        const auto &s = m.patch.seat[size_t(k)];
        const bool seated = laned && s.kind > PkEmpty && s.kind < ParliamentKinds && s.index >= 0 && s.index < 32;
        ln[k] = netted ? m.netLane[k] : seated ? m.seatLane[k] : silent;   // (an effect may ring on in the lane of a seat gone)
        dSent[k] = seated ? SpeakerTracks::sent(m.seatLane[k], n, m.sendD[s.kind][s.index]) : 0.f;
        rSent[k] = seated ? SpeakerTracks::sent(m.seatLane[k], n, m.sendR[s.kind][s.index]) : 0.f;
      }
      SpeakerTracks::Block b;
      b.frames = n;b.tracks = ParliamentSeats;b.lane = ln;b.gain = 1;b.dry = compGain;b.delay = laned ? dRet : nullptr;b.reverb = laned ? rRet : nullptr;
      b.delaySent = dSent;b.reverbSent = rSent;b.out = outs.data();b.delayTail = granolaDelayTail(x);b.reverbTail = granolaReverbTail(x);
      m.spread.mix(b, chans + at * SpeakerChannels, present);
      if (!laned) for (int f = 0; f < n; ++f) { chans[(at + f) * SpeakerChannels] += o[f * 2];chans[(at + f) * SpeakerChannels + 1] += o[f * 2 + 1]; }   // (a network giving no lanes: its mix on 1-2)
    }
  }
  return spreads;
}
} // namespace amalthea
