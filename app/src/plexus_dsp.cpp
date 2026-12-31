// PLEXUS's audio around its engine: see plexus_dsp.hpp.
#include "plexus_dsp.hpp"
#include "fx_audio.hpp"
#include "midi_port.hpp"
#include "studio_recorder.hpp"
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
} // namespace

PlexusUnit::PlexusUnit() : eng(std::make_unique<PlexusEngine>()), scratchDry(512) {}
PlexusUnit::~PlexusUnit() = default;
void PlexusUnit::rest() {
  eng.reset(); kept.clear(); ring = {}; head.store(0); tail.store(0); freshAt.store(0); fresh.store(false); busy.store(false); gateOpen.store(true);
  setupFresh = false; rep = PlexusReport{}; playing = wasOpen = asked = false; sent = ~0ull; sentOf = nullptr; barLeft = 0; pulses = 0;
}
void PlexusUnit::wake() { if (!eng) eng = std::make_unique<PlexusEngine>(); }

void PlexusUnit::restart() { freshAt.store(head.load(std::memory_order_relaxed), std::memory_order_relaxed); fresh.store(true, std::memory_order_release); sent = ~0ull; sentOf = nullptr; asked = false; }

void PlexusUnit::submit(PlexusState &s) {
  // what the audio is done with
  const uint32_t done = tail.load(std::memory_order_acquire);
  while (!kept.empty() && int32_t(done - kept.front().first) > 0 && !busy.load(std::memory_order_acquire)) kept.pop_front();
  if (s.revision + s.moves != sent || sentOf != &s) {
    sent = s.revision + s.moves; sentOf = &s;
    const PlexusSetup p = plexusSetup(s);
    std::lock_guard<std::mutex> lock(setupMutex);
    setupNext = p; setupFresh = true;
    level.store(s.now.level, std::memory_order_relaxed);
  }
  uint32_t h = head.load(std::memory_order_relaxed);
  size_t n = 0;
  for (; n < s.commands.size() && h - tail.load(std::memory_order_acquire) < uint32_t(Ring); ++n) {
    auto &c = s.commands[n];
    auto &r = ring[h % Ring];
    r.kind = c.kind; r.a = c.a; r.loop = c.loop.get(); r.scene = c.scene.get(); r.serial = h;
    if (c.loop || c.scene) kept.push_back({h, c});
    ++h;
  }
  head.store(h, std::memory_order_release);
  s.commands.erase(s.commands.begin(), s.commands.begin() + long(n));
}
void PlexusUnit::report(PlexusState &s) {
  std::lock_guard<std::mutex> lock(reportMutex);
  if (rep.messageSerial != s.report.messageSerial) s.messageAt = std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
  s.report = rep; rep.inPeak = rep.outPeak = 0;
}
void PlexusUnit::ask() { if (!asked) { asked = true; eng->capture(); } }
bool PlexusUnit::given(std::shared_ptr<const PlexusLoop> &out) {
  if (!asked || !eng->captured()) return false;
  asked = false;
  auto p = std::make_shared<PlexusLoop>();
  eng->collect(*p);
  out = p->frames() > 0 ? std::shared_ptr<const PlexusLoop>(p) : nullptr;
  return true;
}

void PlexusUnit::run(const float *in, float *dryOut, float *loopOut, int frames, bool dry) {
  if (fresh.exchange(false, std::memory_order_acq_rel)) { eng->play(false); eng->reset(); playing = wasOpen = false; const uint32_t to = freshAt.load(std::memory_order_relaxed); if (int32_t(to - tail.load(std::memory_order_relaxed)) > 0) tail.store(to, std::memory_order_release); }
  if (setupMutex.try_lock()) {
    if (setupFresh) { eng->setup(setupNext); setupFresh = false; }
    setupMutex.unlock();
  }
  uint32_t t = tail.load(std::memory_order_relaxed);
  const uint32_t h = head.load(std::memory_order_acquire);
  for (; t != h; ++t) {
    const Command c = ring[t % Ring];
    if (c.kind == PcScene && c.a && barLeft > frames && barLeft < PlexusRate / 4) break;   // (a host's snapshot begins on its bar)
    if ((c.kind == PcScene || c.kind == PcLoop) && eng->loading()) break;   // (one loop at a time: the next waits for this one)
    switch (c.kind) {
      case PcPress: eng->press(c.a); break;
      case PcRelease: eng->release(c.a); break;
      case PcMark: eng->mark(); break;
      case PcPressLate: if (!playing) { playing = true; } if (!wasOpen && gateOpen.load(std::memory_order_relaxed)) { wasOpen = true; eng->play(true); } eng->pressLate(c.a); break;
      case PcHand:                                       // (the function; 32: let go; 64: from the moment marked)
        if (c.a & 32) { eng->handUp(c.a & 31); break; }
        if (!playing) playing = true;
        if (!wasOpen && gateOpen.load(std::memory_order_relaxed)) { wasOpen = true; eng->play(true); }
        eng->hand(c.a & 31, c.a & 64); break;
      case PcShake: eng->shake(); break;
      case PcAct: eng->act(c.a & 31, c.a >> 5 & 7, int64_t(c.a >> 8 & 127) * (PlexusRate / 100)); break;
      case PcStop: eng->stop(c.a & 31, int64_t(c.a >> 8 & 127) * (PlexusRate / 100)); break;
      case PcFx: eng->fxSet(c.a & 31, c.a >> 8 & 1); break;
      case PcScroll: eng->scroll(c.a); break;
      case PcTakePan: eng->setTakePan(float((c.a & 255) - 100) / 100, c.a & 256); break;   // (hundredths + 100; 256: only if it has none)
      case PcScrollApply: eng->scrollApply(); break;
      case PcPlay: playing = c.a != 0; break;
      case PcScene: if (c.scene) { playing = c.scene->playing; wasOpen = playing && gateOpen.load(std::memory_order_relaxed); PlexusScene const &sc = *c.scene; eng->scene(sc); if (playing != wasOpen) eng->play(wasOpen); } break;
      case PcLoop: eng->load(c.loop); break;
      case PcReset: eng->reset(); break;
      case PcUndo: eng->undo(); break;
      default: break;
    }
  }
  busy.store(eng->loading(), std::memory_order_release);
  tail.store(t, std::memory_order_release);
  const bool open = playing && gateOpen.load(std::memory_order_relaxed);
  if (open != wasOpen) { wasOpen = open; eng->play(open); }
  static const float silent[512] = {};
  float mixBuf[512];
  eng->process(in ? in : silent, mixBuf, frames, loopOut);
  busy.store(eng->loading(), std::memory_order_release);
  pulses = eng->syncPulses(frames);
  if (dryOut) for (int i = 0; i < frames * 2; ++i) dryOut[i] = dry ? mixBuf[i] - loopOut[i] : 0.f;
  if (reportMutex.try_lock()) {
    const float a = rep.inPeak, b = rep.outPeak;
    eng->fill(rep); rep.inPeak = std::max(rep.inPeak, a); rep.outPeak = std::max(rep.outPeak, b);
    reportMutex.unlock();
  }
}

// ---- standing alone
void PlexusAudio::activate(bool on) { if (on && !enabled.load()) freshGain.store(true); enabled.store(on, std::memory_order_release); }
void PlexusAudio::listen(const PlexusScene &s) {
  mask.store(s.input.mask, std::memory_order_relaxed); gain.store(s.input.gain, std::memory_order_relaxed); mono.store(s.input.mono, std::memory_order_relaxed);
  pan.store(s.pan, std::memory_order_relaxed);
  for (int k = 0; k < 2; ++k) outs[size_t(k)].store(s.out[size_t(k)], std::memory_order_relaxed);
}
void PlexusAudio::meters(std::array<float, 16> &m) const { for (size_t k = 0; k < 16; ++k) m[k] = meter[k].load(std::memory_order_relaxed); }

bool PlexusAudio::render(float *out, int frames, float *chans) {
  FlushDenormals ftz;
  if (freshGain.exchange(false)) { gLevel = 0; limitGain = 1; }
  auto *usb = input.load(std::memory_order_acquire);
  const uint16_t present = speakerPresent();
  const uint8_t to[2] = {outs[0].load(std::memory_order_relaxed), outs[1].load(std::memory_order_relaxed)};
  const bool spreads = chans && SpeakerTracks::spreads(to, 2, present);
  for (int at = 0; at < frames; at += 256) {
    const int n = std::min(256, frames - at);
    float *o = out + at * 2;
    std::fill(inBuf, inBuf + n * 2, 0.f);
    int tracks = 0; double barFrames = 0, barAt = 0;
    if (usb) { tracks = std::min(16, usb->capture(lanes, n)); usb->hostBar(barFrames, barAt); }
    const uint16_t in = mask.load(std::memory_order_relaxed);
    for (int c = 0; c < 16; ++c) {
      float peak = 0;
      if (c < tracks) {
        const float want = in >> c & 1 ? 1.f : 0.f;
        float &g = laneGain[size_t(c)];
        for (int i = 0; i < n; ++i) {
          g += std::clamp(want - g, -1.f / 256, 1.f / 256);
          peak = std::max(peak, std::max(std::fabs(lanes[c][2 * i]), std::fabs(lanes[c][2 * i + 1])));
          inBuf[2 * i] += lanes[c][2 * i] * g; inBuf[2 * i + 1] += lanes[c][2 * i + 1] * g;
        }
      } else laneGain[size_t(c)] = 0;
      meter[size_t(c)].store(std::max(peak, meter[size_t(c)].load(std::memory_order_relaxed) * .96f), std::memory_order_relaxed);
    }
    const float g1 = gain.load(std::memory_order_relaxed); const bool sum = mono.load(std::memory_order_relaxed);
    for (int i = 0; i < n; ++i) {
      gIn += std::clamp(g1 - gIn, -1.f / 512, 1.f / 512);
      float l = inBuf[2 * i] * gIn, r = inBuf[2 * i + 1] * gIn;
      if (sum) l = r = (l + r) * .5f;
      inBuf[2 * i] = std::isfinite(l) ? l : 0.f; inBuf[2 * i + 1] = std::isfinite(r) ? r : 0.f;
    }
    one.engine().hostClock(int64_t(std::llround(barFrames)), int64_t(barAt), 2205);
    one.run(inBuf, dryBuf, loopBuf, n, true);
    if (one.pulses)
      if (auto *port = midi.load(std::memory_order_acquire); port && port->connected.load(std::memory_order_relaxed)) {
        MidiEvent e; e.bytes[0] = 0xf8; e.bytes[1] = e.bytes[2] = 0; e.length = 1;
        e.milliseconds = uint32_t(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count());
        for (int k = 0; k < std::min(one.pulses, 8); ++k) port->out.push(e);
      }
    const float th = (std::clamp(pan.load(std::memory_order_relaxed), -1.f, 1.f) + 1) * .78539816f, pl = std::cos(th) * 1.41421356f, pr = std::sin(th) * 1.41421356f;
    const float want = one.levelTo();
    for (int i = 0; i < n; ++i) {
      gLevel += std::clamp(want - gLevel, -1.f / 1024, 1.f / 1024);
      const float g = gLevel * 1.25f;                    // (LEVEL 80 %: as loud as it came in)
      dryBuf[2 * i] *= g; dryBuf[2 * i + 1] *= g; loopBuf[2 * i] *= g * pl; loopBuf[2 * i + 1] *= g * pr;
      float l = dryBuf[2 * i] + loopBuf[2 * i], r = dryBuf[2 * i + 1] + loopBuf[2 * i + 1];
      const float peak = std::max(std::fabs(l), std::fabs(r));
      const float need = peak * limitGain > .89f ? .89f / peak : 1.f;
      if (need < limitGain) limitGain = need; else limitGain += (1 - limitGain) * .00012f;
      l *= limitGain; r *= limitGain;
      o[2 * i] = std::isfinite(l) ? std::clamp(l, -.98f, .98f) : 0.f; o[2 * i + 1] = std::isfinite(r) ? std::clamp(r, -.98f, .98f) : 0.f;
    }
    if (auto *rec = recorder.load(std::memory_order_acquire)) {
      const float *stems[StudioStemSlots]{};
      stems[0] = dryBuf; stems[1] = loopBuf;
      rec->block(o, n, stems, true);                     // (a looper always runs: what is played into it counts)
    }
    if (spreads) {
      const float *ln[2] = {dryBuf, loopBuf}; const float none[2] = {0, 0};
      SpeakerTracks::Block b; b.frames = n; b.tracks = 2; b.lane = ln; b.gain = 1; b.out = to; b.delaySent = none; b.reverbSent = none;
      spread.mix(b, chans + at * SpeakerChannels, present);
    }
  }
  return spreads;
}

// ---- PARLIAMENT's seats
void PlexusRackAudio::mix(int t, const PlexusScene &s) {
  const auto k = size_t(t);
  pans[k].store(s.pan, std::memory_order_relaxed); delays[k].store(s.delaySend, std::memory_order_relaxed); reverbs[k].store(s.reverbSend, std::memory_order_relaxed);
  gains[k].store(s.input.gain, std::memory_order_relaxed); masks[k].store(s.input.mask & 0xff, std::memory_order_relaxed);
  levels[k].store(s.level, std::memory_order_relaxed);
}
void PlexusRackAudio::hear(int t, const float *x, int frames) {
  const auto k = size_t(t);
  heard[k] = x != nullptr;
  if (!x) return;
  const float g = gains[k].load(std::memory_order_relaxed);
  for (int i = 0; i < frames * 2; ++i) in[t][i] = x[i] * g;
}
void PlexusRackAudio::late(int t, float gain, float *to, int frames) {
  for (int i = 0; i < frames; ++i) { const int a = (ringAt + i + Late - 256) % Late; to[2 * i] += ring[t][2 * a] * gain; to[2 * i + 1] += ring[t][2 * a + 1] * gain; }
}
void PlexusRackAudio::tracks(float (*lanes)[512], int frames) {
  const bool on = active();
  for (int t = 0; t < PlexusRackTracks; ++t) {
    float *lane = lanes[t];
    const auto k = size_t(t);
    if (!on) { std::fill(lane, lane + frames * 2, 0.f); heard[k] = false; continue; }
    rack[k].barLeft = barLen > 0 ? barLen - barAt : 0;
    rack[k].engine().hostClock(int64_t(std::llround(barLen)), int64_t(barAt), 64);
    rack[k].run(heard[k] ? in[t] : nullptr, nullptr, lane, frames, false);
    const float pan = std::clamp(pans[k].load(std::memory_order_relaxed), -1.f, 1.f), th = (pan + 1) * .78539816f, pl = std::cos(th) * 1.41421356f, pr = std::sin(th) * 1.41421356f;
    const float want = levels[k].load(std::memory_order_relaxed) * 1.25f * trims[k];
    for (int i = 0; i < frames; ++i) {
      gNow[k] += std::clamp(want - gNow[k], -1.f / 1024, 1.f / 1024);
      lane[2 * i] *= gNow[k] * pl; lane[2 * i + 1] *= gNow[k] * pr;
    }
    heard[k] = false;
  }
  for (int t = 0; t < PlexusRackTracks; ++t) for (int i = 0; i < frames; ++i) { const int a = (ringAt + i) % Late; ring[t][2 * a] = lanes[t][2 * i]; ring[t][2 * a + 1] = lanes[t][2 * i + 1]; }
  ringAt = (ringAt + frames) % Late;
  lastLanes = lanes; lastFrames = frames;
}
void PlexusRackAudio::sends(float *delay, float *reverb, int frames) {
  if (!lastLanes || !active()) return;
  const int n = std::min(frames, lastFrames);
  for (int t = 0; t < PlexusRackTracks; ++t) {
    const float d = delays[size_t(t)].load(std::memory_order_relaxed), r = reverbs[size_t(t)].load(std::memory_order_relaxed);
    if (d <= 0 && r <= 0) continue;
    for (int i = 0; i < n * 2; ++i) { delay[i] += lastLanes[t][i] * d; reverb[i] += lastLanes[t][i] * r; }
  }
}
} // namespace amalthea
