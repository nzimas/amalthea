// SPACE: ATTIC's recreation of IMAL SpaceFields (1.7.1), from our own study of the plug-in (~/tools/sf_re/spec/*.md, our
// words) and its reference implementation (src/space, ours), which matches the plug-in to its FFT rounding (about
// -130 dB) across its factory presets. SPACE is one SpaceFields, in stereo: the heaviest module, so never more (owner).
//
// A unit is a whole SpaceFields engine (input, high-pass, AGC, saturation, the loop recorder, its three heads with their
// filters, chorus, echoes and Haas, the six synced LFOs, the reverb's pre-delay and EQ). Its convolution reverb runs
// beside the engine (the engine's CONVOL is a stub whose ports it serves), so a new engine (the unit switched off and on)
// keeps the reverb and its IR. The reverb's library thread is a real
// thread here (IR loads and rebuilds off the audio thread, as in the plug-in). The plug-in's data (IRs, noise, LFO
// shapes, saturation curves) comes from the owner's installed copy (space_data.hpp); without it SPACE is not offered.
// Channels: SPACE hears and plays the first two (one: mono in, its left out). Any others pass untouched.
#include "attic_internal.hpp"
#include "space/engine.hpp"
#include "space/space_data.hpp"
#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstring>
#include <memory>
#include <mutex>
#include <thread>
#ifdef __linux__
#include <pthread.h>
#endif

namespace amalthea {
namespace attic {
namespace {
uint32_t (*gRand)(void *) = nullptr;
void *gRandCtx = nullptr;
bool gSync = false;
} // namespace
void atticSpaceTools(uint32_t (*rand)(void *), void *ctx, bool syncReverb) { gRand = rand; gRandCtx = ctx; gSync = syncReverb; }

namespace {
constexpr int Units = 1;   // (two channels at most: owner)
constexpr double Rate = 44100.0;   // SpaceFields' engine runs at 44.1 kHz, as ATTIC does

// SPACE's values -> SpaceFields' controls (CTRL Cnn). steps 0: the value as the plug-in holds it (0..1); n: a button
// (n + 1 states), held as its step; the plug-in's value is step / 10 (its button path).
struct Ctl { const char *id; int c; int steps; };
const Ctl kCtl[] = {
#include "attic_space_ctl.inc"
};
constexpr int NC = int(sizeof kCtl / sizeof kCtl[0]);

float plugValue(const Ctl &k, float v) {
  if (!k.steps) return v < 0.f ? 0.f : (v > 1.f ? 1.f : v);
  const int st = std::clamp(int(std::lround(v)), 0, k.steps);
  return float(double(float(st)) * 0.1);
}

struct Ramp {   // a gain moved over 5 ms
  float cur = 1, target = 1, step = 0;
  int left = 0;
  void set(float t, bool now = false) {
    if (now) { cur = target = t; left = 0; return; }
    if (t == target) return;
    target = t; left = 220; step = (target - cur) / float(left);
  }
  float next() { if (left > 0 && --left == 0) cur = target; else if (left > 0) cur += step; return cur; }
};

uint32_t xorshift(void *p) {
  uint32_t &x = *static_cast<uint32_t *>(p);
  x ^= x << 13; x ^= x >> 17; x ^= x << 5;
  return x;
}

// A unit: one SpaceFields engine (its CONVOL only ports: the reverb is shared).
struct Unit {
  std::unique_ptr<sf::Engine> e;
  uint32_t seed = 1;
  bool on = false, fresh = true;   // fresh: never run (a new SpaceFields, its values loaded at its first block)
  float val[NC] = {};
  Ramp gain;
  int a = 0, b = 1;
  sf::Convol *port = nullptr;
};

std::unique_ptr<sf::Engine> newEngine(uint32_t *seed) {
  return std::make_unique<sf::Engine>(sf::data().resources(true), nullptr, gRand ? gRand : xorshift, gRand ? gRandCtx : seed);
}

// The shared reverb: SpaceFields' CONVOL with its library thread, which also makes fresh engines for units switched off
// (a unit switched on again is a new SpaceFields).
class Shared {
public:
  sf::Convol cv;
  explicit Shared(bool sync) : sync_(sync) {
    cv.init(Rate);
    cv.workerDelay = sync ? 0 : -1;   // sync (tools): the plug-in's worker as the reference emulates it
    if (!sync) {
      thread_ = std::thread([this] { run(); });
      cv.startLargeWorker();   // (the long tail's MACs on another core: due only every 4096 samples)
    }
  }
  ~Shared() {
    if (thread_.joinable()) {
      { std::lock_guard<std::mutex> g(m_); quit_ = true; }
      c_.notify_all();
      thread_.join();
    }
  }
  void loadNow(int ir) {   // (off the audio thread: configure)
    std::vector<float> L, R;
    if (sf::loadIr(ir, L, R)) cv.setIr(L, R);
    irLoaded_ = irWanted_ = ir;
  }
  void wantIr(int ir) { irWanted_ = ir; }
  // A fresh engine for unit u is wanted (it was switched off); take it with takeFresh when ready.
  void wantFresh(int u) { if (!sync_ && freshState_[u].load(std::memory_order_acquire) == 0) { freshState_[u].store(1); kick(); } }
  std::unique_ptr<sf::Engine> takeFresh(int u) {
    if (freshState_[u].load(std::memory_order_acquire) != 2) return nullptr;
    std::unique_ptr<sf::Engine> e = std::move(fresh_[u]);
    freshState_[u].store(0, std::memory_order_release);
    return e;
  }
  void retire(std::unique_ptr<sf::Engine> e) {   // deleted on the worker
    for (auto &r : retired_) if (!r.load()) { r.store(e.release()); kick(); return; }
  }
  uint32_t *seed(int u) { return &seeds_[u]; }
  // Audio thread, every block: give the worker what is due, take what it finished.
  void poll() {
    if (sync_) return;
    const int st = state_.load(std::memory_order_acquire);
    if (st == Done) {
      if (kind_ == Build) {
        if (cv.irp.pitch == snapPitch_) cv.irp.pitch = job_.pitch;   // (the worker writes PITCH <= 0 back as 1)
        cv.swapRequest = true;                                       // (set even when nothing was built)
      } else {
        irLoaded_ = jobIr_;
        cv.requestRebuild();
      }
      state_.store(Idle, std::memory_order_release);
      return;
    }
    if (st != Idle) return;
    if (irWanted_ != irLoaded_) { start(Load); return; }
    if (cv.libDirty && !cv.swapRequest) {
      cv.libDirty = false;
      job_ = cv.irp;
      snapPitch_ = cv.irp.pitch;
      start(Build);
    }
  }

private:
  enum { Idle, Busy, Done };
  enum Kind { Load, Build };
  void kick() { { std::lock_guard<std::mutex> g(m_); work_ = true; } c_.notify_one(); }
  void start(Kind k) {
    kind_ = k; jobIr_ = irWanted_;
    state_.store(Busy, std::memory_order_release);
    kick();
  }
  void run() {
    std::unique_lock<std::mutex> lk(m_);
    while (true) {
      c_.wait(lk, [&] { return quit_ || work_; });
      if (quit_) break;
      work_ = false;
      lk.unlock();
      if (state_.load(std::memory_order_acquire) == Busy) {
        if (kind_ == Load) {
          std::vector<float> L, R;
          if (sf::loadIr(jobIr_, L, R)) { cv.srcL.swap(L); cv.srcR.swap(R); }
          else { cv.srcL.clear(); cv.srcR.clear(); }
        } else {
          cv.buildIdle(job_);
        }
        state_.store(Done, std::memory_order_release);
      }
      for (int u = 0; u < Units; ++u)
        if (freshState_[u].load(std::memory_order_acquire) == 1) {
          fresh_[u] = newEngine(&seeds_[u]);
          freshState_[u].store(2, std::memory_order_release);
        }
      for (auto &r : retired_) if (sf::Engine *e = r.exchange(nullptr)) delete e;
      lk.lock();
    }
    for (auto &r : retired_) delete r.exchange(nullptr);
  }
  bool sync_;
  std::thread thread_;
  std::mutex m_;
  std::condition_variable c_;
  bool quit_ = false, work_ = false;
  std::atomic<int> state_{Idle};
  Kind kind_ = Load;
  int jobIr_ = -1, irWanted_ = -1, irLoaded_ = -1;
  sf::IrParams job_;
  float snapPitch_ = 0;
  std::unique_ptr<sf::Engine> fresh_[Units];
  std::atomic<int> freshState_[Units] = {};
  std::atomic<sf::Engine *> retired_[Units * 2] = {};
  uint32_t seeds_[Units] = {};
};

class SpaceModule final : public Module {
public:
  void prepare(double, int channels) override {
    C = std::clamp(channels, 1, MaxChannels);
    const auto &d = atticKind(AkSpace);
    for (int i = 0; i < NC; ++i) {
      const int p = atticParamIndex(d, kCtl[i].id);
      slot[i] = atticSlot(d, p, 0);
      perUnit[i] = (d.params[p].flags & ApfUnit) != 0;
    }
    sActive = atticSlot(d, atticParamIndex(d, "active_"), 0);
    sGain = atticSlot(d, atticParamIndex(d, "gain_"), 0);
    sLevel = atticSlot(d, atticParamIndex(d, "level"), 0);
    sIr = atticSlot(d, atticParamIndex(d, "ir"), 0);
    sTempo = atticSlot(d, atticParamIndex(d, "tempo"), 0);
    first = true;
  }
  void configure(const AtticProcessor &p) override {   // (off the audio thread)
    if (!atticSpaceAvailable()) return;   // (retired, or no data: a SPACE in a saved patch passes)
    shared = std::make_unique<Shared>(gSync);
    const auto &d = atticKind(AkSpace);
    shared->loadNow(std::clamp(int(std::lround(p.v[size_t(atticSlot(d, atticParamIndex(d, "ir"), 0))])), 0, sf::kIrCount - 1));
    const uint32_t t = uint32_t(std::chrono::steady_clock::now().time_since_epoch().count());
    for (int u = 0; u < Units; ++u) {
      *shared->seed(u) = (t ^ (0x9e3779b9u * uint32_t(u + 1))) | 1u;
      v[u].e = newEngine(shared->seed(u));
      v[u].port = v[u].e->convol();
      v[u].fresh = true; v[u].on = false;
    }
    if (!gSync && !runner.joinable()) startRunner();
  }

  ~SpaceModule() override {
    if (runner.joinable()) {
      { std::lock_guard<std::mutex> g(rm); rQuit = true; }
      rcv.notify_one();
      runner.join();
    }
  }

  void block(ParamSource &P, Bus &io) override {
    const int n = io.n;
    if (!shared) return;   // (no SpaceFields data: passes)
    // what this block's values say (the runner applies them at this block's place in the sound)
    Snap sn;
    sn.level = P.value(sLevel, 0);
    sn.ir = std::clamp(int(std::lround(P.value(sIr, 0))), 0, sf::kIrCount - 1);
    sn.bpm = P.bpm > 0 ? double(P.bpm) : double(std::lround(P.value(sTempo, 0)));
    for (int u = 0; u < Units; ++u) {
      sn.active[u] = P.on(sActive + u, u);
      sn.gain[u] = P.value(sGain + u, u);
      for (int i = 0; i < NC; ++i) sn.val[u][i] = plugValue(kCtl[i], P.value(slot[i] + (perUnit[i] ? u : 0), u));
    }
    float *L = io.ch[0], *R = C > 1 ? io.ch[1] : nullptr;
    if (gSync) { render(sn, L, R, n); return; }   // (the tools: in step, no latency)
    pipe(sn, io);
  }

private:
  // SPACE on its own core. The audio thread hands each block (its sound and its values) to the runner and takes back
  // the block the runner finished one period earlier: SPACE's output comes Latency samples late (all channels, so the
  // others stay in step), and the runner has a whole period for each block, beside the rest of the machine's sound.
  // The sound is the same, sample for sample, only later.
  static constexpr int Latency = 512;   // two periods of the Brick's audio (11.6 ms): one to work in, one to spare
  static constexpr int Chunks = 32;     // blocks in flight at most
  static constexpr int Ring = 4096;     // the output ring (samples a channel)
  struct Snap {
    float level = 0, gain[Units] = {}, val[Units][NC] = {};
    int ir = 0;
    double bpm = 120;
    bool active[Units] = {};
  };
  struct Chunk { Snap s; int n = 0; float l[Block], r[Block]; };

  void startRunner() {
    std::fill(std::begin(outL), std::end(outL), 0.f);
    std::fill(std::begin(outR), std::end(outR), 0.f);
    oWrite.store(Latency); oRead = 0;
    runner = std::thread([this] {
#ifdef __linux__
      sched_param pr{}; pr.sched_priority = 11; pthread_setschedparam(pthread_self(), SCHED_FIFO, &pr);
#endif
      bool fpSet = false;
      std::unique_lock<std::mutex> lk(rm);
      while (true) {
        rcv.wait(lk, [&] { return rQuit || cRead.load(std::memory_order_acquire) != cWrite.load(std::memory_order_acquire); });
        if (rQuit) break;
        lk.unlock();
        if (!fpSet) { sf::fpcrSet(fpcr.load()); fpSet = true; }   // (the audio thread's floating point mode)
        for (int c; (c = cRead.load(std::memory_order_relaxed)) != cWrite.load(std::memory_order_acquire);) {
          Chunk &k = chunks[c % Chunks];
          render(k.s, k.l, C > 1 ? k.r : nullptr, k.n);
          int w = oWrite.load(std::memory_order_relaxed);
          for (int i = 0; i < k.n; ++i, ++w) { outL[w % Ring] = k.l[i]; outR[w % Ring] = k.r[i]; }
          oWrite.store(w, std::memory_order_release);
          cRead.store(c + 1, std::memory_order_release);
        }
        lk.lock();
      }
    });
  }

  void pipe(const Snap &sn, Bus &io) {
    const int n = io.n;
    float *L = io.ch[0], *R = C > 1 ? io.ch[1] : nullptr;
    if (!fpcrSent) { fpcr.store(sf::fpcrGet()); fpcrSent = true; }
    const int w = cWrite.load(std::memory_order_relaxed);
    bool ready = false;
    if (w - cRead.load(std::memory_order_acquire) < Chunks) {
      Chunk &k = chunks[w % Chunks];
      k.s = sn; k.n = n;
      std::copy(L, L + n, k.l);
      std::copy(R ? R : L, (R ? R : L) + n, k.r);
      cWrite.store(w + 1, std::memory_order_release);
      { std::lock_guard<std::mutex> g(rm); }
      rcv.notify_one();
      // the block due now: wait for it if the runner is late (not past 50 ms: then silence, and it comes later)
      const int need = oRead + n;
      if (oWrite.load(std::memory_order_acquire) < need) {
        const auto t0 = std::chrono::steady_clock::now();
        while (oWrite.load(std::memory_order_acquire) < need) {
#if defined(__aarch64__)
          asm volatile("yield");
#endif
          if (std::chrono::steady_clock::now() - t0 > std::chrono::milliseconds(50)) break;
        }
      }
      ready = oWrite.load(std::memory_order_acquire) >= need;
    }   // (else the runner is stuck: this block is dropped, silence)
    for (int i = 0; i < n; ++i) {
      const int at = (oRead + i) % Ring;
      L[i] = ready ? outL[at] : 0.f;
      if (R) R[i] = ready ? outR[at] : 0.f;
    }
    if (ready) oRead += n;
    // the other channels, as late
    for (int c = 2; c < C; ++c) {
      float *x = io.ch[c];
      for (int i = 0; i < n; ++i) {
        const float y = late[c][lateAt[c]];
        late[c][lateAt[c]] = x[i];
        lateAt[c] = (lateAt[c] + 1) % Latency;
        x[i] = y;
      }
    }
  }

  // One block of SPACE as ever (the runner's, or in step for the tools).
  void render(const Snap &sn, float *L, float *R, int n) {
    gLevel.set(sn.level > -40.f ? std::pow(10.f, sn.level * 0.05f) : 0.f, first);
    first = false;
    shared->wantIr(sn.ir);
    shared->poll();
    const double bpm = sn.bpm;
    sf::BlockInfo bi;
    bi.hasMusicalContext = true; bi.tempo = bpm; bi.beat = double(pos) / Rate * bpm / 60.0;
    bi.hasTransport = true; bi.transportFlags = 2;
    // the units on: their values (a new one: SpaceFields with these values loaded)
    int run[Units], nr = 0;
    for (int u = 0; u < Units; ++u) {
      Unit &x = v[u];
      if (!sn.active[u]) {
        if (x.on || !x.fresh) {   // switched off: the next time it is a new SpaceFields
          x.on = false;
          if (gSync) { x.e = newEngine(shared->seed(u)); x.port = x.e->convol(); x.fresh = true; }
          else shared->wantFresh(u);
        }
        if (!x.fresh) if (auto e = shared->takeFresh(u)) { shared->retire(std::move(x.e)); x.e = std::move(e); x.port = x.e->convol(); x.fresh = true; }
        continue;
      }
      if (!x.fresh && !x.on) continue;   // (its fresh engine is not ready yet)
      const float gdb = sn.gain[u], g = gdb > -40.f ? std::pow(10.f, gdb * 0.05f) : 0.f;
      if (x.fresh) {
        float sv[sf::Engine::kP] = {};
        for (int i = 0; i < NC; ++i) sv[kCtl[i].c] = x.val[i] = sn.val[u][i];
        x.e->loadValues(sv);
        x.fresh = false; x.on = true;
        x.gain.set(g, true);
      } else {
        for (int i = 0; i < NC; ++i) {
          const float pv = sn.val[u][i];
          if (pv != x.val[i]) { x.val[i] = pv; x.e->setParam(kCtl[i].c, pv); }
        }
        x.gain.set(g);
      }
      x.e->beginBlock(bi);
      run[nr++] = u;
    }
    pos += n;
    if (nr == 0) {   // the reverb still rings out
      for (int i = 0; i < n; ++i) {
        shared->cv.in[0] = shared->cv.in[1] = 0;
        shared->cv.process();
        gLevel.next();
      }
      return;
    }
    Unit &x = v[run[0]];
    sf::Convol &cv = shared->cv;
    for (int i = 0; i < n; ++i) {
      float l = L[i], r = R ? R[i] : l;
      x.e->tick(l, r);
      // the reverb: the engine's send in, SpaceFields' CONVOL controls as its CTRL gives them, its tail back
      for (int k = 0; k < sf::Convol::NCTL; ++k) cv.setControl(k, x.port->ctl[k]);
      cv.in[0] = x.port->in[0]; cv.in[1] = x.port->in[1];
      cv.process();
      x.port->out[0] = cv.out[0]; x.port->out[1] = cv.out[1];
      const float g = x.gain.next() * gLevel.next();
      L[i] = l * g;
      if (R) R[i] = r * g;
    }
  }

  std::thread runner;
  std::mutex rm;
  std::condition_variable rcv;
  bool rQuit = false;
  Chunk chunks[Chunks];
  std::atomic<int> cWrite{0}, cRead{0}, oWrite{0};
  int oRead = 0;
  float outL[Ring], outR[Ring];
  float late[MaxChannels][Latency] = {};
  int lateAt[MaxChannels] = {};
  std::atomic<uint64_t> fpcr{0};
  bool fpcrSent = false;

  int C = 2;
  Unit v[Units];
  std::unique_ptr<Shared> shared;
  int slot[NC] = {}, sActive = 0, sGain = 0, sLevel = 0, sIr = 0, sTempo = 0;
  bool perUnit[NC] = {};
  Ramp gLevel;
  bool first = true;
  long pos = 0;
};
} // namespace

std::unique_ptr<Module> makeSpace() { return std::make_unique<SpaceModule>(); }
} // namespace attic
// SPACE is retired (docs/SPACE.md): offered only in a build with AMALTHEA_SPACE, for a machine strong enough to run it.
bool atticSpaceAvailable() {
#ifdef AMALTHEA_SPACE
  return sf::data().ok;
#else
  return false;
#endif
}
} // namespace amalthea
