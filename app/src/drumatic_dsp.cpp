// DRUMATIC's audio: the eight racks on one transport, each row's mix, the master effects (drumatic_dsp.hpp).
#include "speakers.hpp"
#include <climits>
#include "drumatic_dsp.hpp"
#include "core.hpp"
#include "effects.hpp"
#include "rhythm_shape.hpp"
#include "studio_recorder.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstring>
#include <deque>
#include <mutex>
#include <thread>
#include <vector>
#ifdef __linux__
#include <pthread.h>
#endif
namespace amalthea {
namespace {
constexpr int Rate = 44100;
constexpr double Pi = 3.14159265358979323846;
// The row's multimode filter (GRANOLA's): one TPT state-variable filter, every response from the same state.
struct Multimode {
  float ic1[2]{}, ic2[2]{}, hz = 2000, g = .1f, k = 1, a1 = 0, a2 = 0, a3 = 0;int mode = GfOff;
  void set(int m, float targetHz, float resonance) {
    if (m != mode) { mode = m; clear(); hz = targetHz; }
    hz += (targetHz - hz) * .35f;
    g = std::tan(float(Pi) * std::min(hz, 19000.f) / Rate);
    k = 1 / (.5f + resonance * resonance * 15.5f);
    a1 = 1 / (1 + g * (g + k)); a2 = g * a1; a3 = g * a2;
  }
  void clear() { ic1[0] = ic1[1] = ic2[0] = ic2[1] = 0; }
  void process(float *io, int n) {
    if (mode == GfOff) return;
    const float trim = mode == GfLowPass || mode == GfHighPass ? std::min(1.f, 1.6f * k + .2f) : 1.f;
    for (int f = 0; f < n; ++f)
      for (int c = 0; c < 2; ++c) {
        float v0 = io[f * 2 + c], v3 = v0 - ic2[c], v1 = a1 * ic1[c] + a2 * v3, v2 = ic2[c] + a2 * ic1[c] + a3 * v3;
        ic1[c] = 2 * v1 - ic1[c]; ic2[c] = 2 * v2 - ic2[c];
        float y = mode == GfLowPass ? v2 : mode == GfHighPass ? v0 - k * v1 - v2 : mode == GfBandPass ? k * v1 * 2 : v0 - k * v1;
        io[f * 2 + c] = y * trim;
      }
  }
};
uint32_t xorshift(uint32_t &s) { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
float urand(uint32_t &s) { return float(xorshift(s) >> 8) * (1.f / 16777216.f); }

struct Patch {
  struct Row {
    HolosPatch hol{};uint32_t trim = 0;HolosRack *rack = nullptr;
    int tune = 0;float level = .75f, pan = 0, width = .6f, delay = 0, reverb = 0;
    uint8_t out = 0;   // OUT (SPEAKERS)
    int filter = GfOff;float cutoff = .7f, resonance = .2f;
    std::array<GranolaLfo, GranolaLfos> lfo{};GranolaMatrix mod{};bool lfoOff = false;
    bool playing = false, audible = true;
    uint32_t listens = 0;   // the rows it listens to
    float clock = 1, swing = -1;int direction = 0;   // RHYTHM
    std::array<uint8_t, GranolaLfos> lfoDiv{};       // the LFOs' divisions of the tempo
    BdsmPatch bd{};uint32_t bdTrigger = 0;          // BDSM: the voice, its TRIGGER's serial (GLEETCH's too)
    GleetchPatch gl{};                              // GLEETCH: the voice
    NeuralPatch ne{};int neTrigger = 0;             // NEURAL: the network and its voices; the neuron TRIGGER strikes
    BytePatch bt{};const ByteKit *btKit = nullptr;int btPad = 0;   // BYTEME: the row, its twelve sounds (kept alive by the UI side), the pad TRIGGER strikes
    MorphinePatch mo{};                             // MORPHINE: the same
    MekanosPatch mk{};                              // MEKANOS: the voice and its sequencer
    ThriftyPatch th{};int thTrigger = 0;            // THRIFTY: the kit and its supply; the voice TRIGGER strikes
    int engine = DeHolos;                           // the drum machine the row plays
    int role = DrumKick;
    HolosSeqMemory seqMemory{};bool seqHeld = false;uint32_t seqRestore = 0;   // a snapshot's SEQ memory, given back
    HolosFeel feel{};                               // COMPLEXITY and RATCHETS for BDSM, GLEETCH and NEURAL's players
  };
  std::array<Row, DrumaticRows> row{};
  bool shuffle = false, wobble = false;uint32_t shuffleSeed = 1, wobbleSeed = 1;   // PERFORMANCE: X, A held
  bool gate = false, freeze = false;uint32_t gateSeed = 1, freezeSeed = 1;          // Y, B held
  int root = 0, scale = 2;float bpm = 132, swing = 0;
  GranolaFx fx;
  bool hold = false;   // PARLIAMENT: the clock runs with no row playing
};
struct Report {
  std::array<HolosView, DrumaticRows> view{};
  std::array<std::array<float, GranolaLfos>, DrumaticRows> lfo{};
  std::array<float, DrumaticRows> meter{}, hit{};
  std::array<BdsmView, DrumaticRows> bd{};
  std::array<GleetchView, DrumaticRows> gl{};
  std::array<NeuralView, DrumaticRows> ne{};
  std::array<ByteView, DrumaticRows> bt{};
  std::array<MekanosView, DrumaticRows> mk{};
  std::array<MorphineView, DrumaticRows> mo{};
  std::array<ThriftyView, DrumaticRows> th{};
  double beat = 0;
  std::array<int8_t, DrumaticRows> source{};uint32_t twisted = 0, wobbling = 0;int warp = 0;   // PERFORMANCE
  uint32_t gated = 0;int frozen = 0;   // the rows the GATE mutes now; FREEZE's loop (sixteenths, 0: none)
};
struct FlushDenormals {
#if defined(__aarch64__)
  uint64_t previous = 0;
  FlushDenormals() { asm volatile("mrs %0, fpcr" : "=r"(previous)); uint64_t v = previous | (uint64_t(1) << 24); asm volatile("msr fpcr, %0" ::"r"(v)); }
  ~FlushDenormals() { asm volatile("msr fpcr, %0" ::"r"(previous)); }
#endif
};
} // namespace

struct DrumaticAudio::Impl {
  // UI side.
  std::mutex pendingMutex;Patch pending;bool fresh = false;uint64_t submitted = 0;
  struct Retired { std::shared_ptr<HolosRack> rack; std::chrono::steady_clock::time_point at; uint64_t serial; };
  std::array<std::shared_ptr<HolosRack>, DrumaticRows> racks{};
  std::deque<Retired> retired;
  // BYTEME's kits: made by the worker, kept here while the audio may play them (retired as the racks are)
  ByteKitWorker kits;
  std::array<std::shared_ptr<const ByteKit>, DrumaticRows> btKits{}, thumbKits{};
  struct RetiredKit { std::shared_ptr<const ByteKit> kit; std::chrono::steady_clock::time_point at; uint64_t serial; };
  std::deque<RetiredKit> retiredKits;
  std::atomic<uint64_t> adopted{0};
  // Audio side.
  Patch patch;
  double frame = 0;bool running = false;   // the transport: frames since the first row started
  // PARLIAMENT (hold()): the rows held (set playing, waiting for their bar); each row's PLAY as submitted; and, hosted,
  // the frame each row started at: a row counts its steps from its own start, so it begins at its first step.
  std::array<float, DrumaticRows> hostGain = [] { std::array<float, DrumaticRows> a;a.fill(1.f);return a; }();
  bool hosted = false;uint32_t hostHeld = 0;std::array<bool, DrumaticRows> asked{}, wasOn{};std::array<double, DrumaticRows> rowStart{};
  std::atomic<uint64_t> hitCount{0};std::atomic<double> hitLast{0};   // (hits(), lastHit())
  double seqFrame = 0;bool seqRewind = false;   // the transport the sequencers hear (a STUTTER's or REPEAT's)
  std::array<HolosRowSignal, DrumaticRows> sig{}, sigNext{};
  struct RowDsp {
    HolosRack *rack = nullptr, *oldRack = nullptr;int oldFade = 0;
    uint32_t seqApplied = 0;bool seqPending = false;   // the snapshot SEQ memory given to the rack (its serial), or waiting for it
    std::array<double, GranolaLfos> lfoPhase{};std::array<float, GranolaLfos> held{}, drift{}, driftTarget{}, lfoNow{};
    std::array<GranolaLfo, GranolaLfos> lfoSeen{};
    Multimode filter;float level = 0, panNow = 0, meter = 0, hit = 0;uint32_t rng = 1;
    float sendD = 0, sendR = 0, delayNow = 0, reverbNow = 0;
    float lane[512]{};
    BdsmVoice bdv;                                   // BDSM's voice
    GleetchVoice glv;                                // GLEETCH's
    NeuralVoices nev;                                // NEURAL's seven
    float neSend[1024]{};bool neSending = false;     // NEURAL's DELAY sends (each voice's SEND), this block
    ByteVoice btv;                                   // BYTEME's
    float btRev[1024]{}, btEcho[1024]{};bool btSending = false;   // its RELIC FX sends, this block (after LEVEL and PAN)
    float btShare = 0;                               // its share of the RELIC FX return (smoothed)
    MekanosVoice mkv;                                // MEKANOS's
    MorphineVoice mov;                               // MORPHINE's
    ThriftyVoice thv;                                // THRIFTY's five
    int engineNow = -1, fadeFrom = 0, engineFade = 0;   // a change of engine: the old one fades out over 512 frames
  };
  std::array<RowDsp, DrumaticRows> r{};
  // ---- PERFORMANCE (drumatic_perf.hpp): what the rows do now, worked out on the transport
  struct Perf {
    bool on = false;uint32_t seed = 0;int steps = 4;long long piece = LLONG_MIN;
    DrumaticShufflePiece now;                       // the piece playing
    double virt = 0;bool warped = false, rewind = false;   // a STUTTER's or REPEAT's transport, and its jumps back
    uint32_t wobbleSeed = 0;DrumaticWobble wobble;float wobbleAmt = 0;bool wobbleOn = false;
    float bpmFactor = 1;
    bool gateOn = false;uint32_t gateSeed = 0;DrumaticGate gate;uint32_t muted = 0;   // Y: the bar's gating, the rows muted now
    // B: FREEZE. Every lane's last moments, kept by the transport's frame; held, a window of them loops in time.
    bool freezeOn = false;uint32_t freezeSeed = 0;int freezeSteps = 0;double loopStart = 0, loopLen = 0, grid = 0;
    float freezeAmt = 0;   // the loop's share of the lanes: in and out over a few milliseconds
  } perf;
  static constexpr int History = 1 << 16, LoopMax = History / 2 - 1024;   // ~1.5 s heard; a loop of up to ~0.7 s
  std::vector<float> history = std::vector<float>(size_t(DrumaticRows) * History * 2), loop = std::vector<float>(size_t(DrumaticRows) * LoopMax * 2);
  // FREEZE, after the rows: a new press copies the window (the last whole loop's length on the grid) out of what was
  // heard; held, it plays in place of the lanes, in time; let go, the lanes come back. What is heard is kept.
  void freezeLanes(int n) {
    auto &q = perf;
    const bool want = patch.freeze && running;
    if (want && (!q.freezeOn || patch.freezeSeed != q.freezeSeed)) {
      q.freezeSeed = patch.freezeSeed;
      const double six = 60.0 / std::max(1.f, patch.bpm) / 4.0 * Rate;
      int steps = drumaticFreezeSteps(q.freezeSeed);
      while (steps > 1 && six * steps > LoopMax) steps /= 2;   // (slow: a shorter loop)
      const double len = std::min<double>(LoopMax, std::max(64.0, std::round(six * steps)));
      const double grid = std::floor(frame / (six * steps)) * (six * steps);
      if (grid - len >= 0 && frame - (grid - len) < History - 512) {
        q.freezeSteps = steps; q.loopLen = len; q.grid = std::round(grid); q.loopStart = q.grid - len;
        const int L = int(len);
        for (int k = 0; k < DrumaticRows; ++k) {
          const float *h = history.data() + size_t(k) * History * 2;float *o = loop.data() + size_t(k) * LoopMax * 2;
          for (int j = 0; j < L; ++j) { const size_t at = size_t((long long)(q.loopStart + j) & (History - 1)); o[j * 2] = h[at * 2]; o[j * 2 + 1] = h[at * 2 + 1]; }
        }
        if (!q.freezeOn) q.freezeAmt = 0;
        q.freezeOn = true;
      }
    }
    if (q.freezeOn) {
      const int L = int(q.loopLen);
      const float in = 1.f / (Rate * .004f), out = 1.f / (Rate * .008f);
      for (int f = 0; f < n; ++f) {
        if (want) q.freezeAmt = std::min(1.f, q.freezeAmt + in); else q.freezeAmt = std::max(0.f, q.freezeAmt - out);
        const double pos = std::fmod(frame + f - q.grid, q.loopLen);
        const int j = std::clamp(int(pos < 0 ? pos + q.loopLen : pos), 0, L - 1);
        const float seam = std::min(1.f, std::min(float(j) / 48.f, float(L - 1 - j) / 48.f));
        const float a = q.freezeAmt, g = a * seam;
        for (int k = 0; k < DrumaticRows; ++k) {
          float *lane = r[size_t(k)].lane;const float *o = loop.data() + size_t(k) * LoopMax * 2;
          lane[f * 2] = lane[f * 2] * (1 - a) + o[j * 2] * g; lane[f * 2 + 1] = lane[f * 2 + 1] * (1 - a) + o[j * 2 + 1] * g;
        }
      }
      if (!want && q.freezeAmt <= 0) { q.freezeOn = false; q.freezeSteps = 0; }
    }
    if (running)
      for (int k = 0; k < DrumaticRows; ++k) {
        float *h = history.data() + size_t(k) * History * 2;const float *lane = r[size_t(k)].lane;
        for (int f = 0; f < n; ++f) { const size_t at = size_t((long long)(frame + f) & (History - 1)); h[at * 2] = lane[f * 2]; h[at * 2 + 1] = lane[f * 2 + 1]; }
      }
  }
  EffectBuses buses;GranolaFx fxSeen;bool fxConfigured = false;
  // The RELIC FX bus: one for every BYTEME row (never one per row); its return goes back to the rows that sent.
  ByteFx relic;float relicRev[512]{}, relicEcho[512]{}, relicOut[512]{};float relicReverb = 50, relicEchoAmt = 0;
  float delayBus[512]{}, reverbBus[512]{};
  SpeakerTracks spread;   // SPEAKERS: the rows spread over the channels
  float limitGain = 1;MasterCompressor compressor;
  std::atomic<FxAudio *> network{nullptr};
  std::atomic<StudioRecorder *> recorder{nullptr};
  float stem[DrumaticRows][512]{};
  std::mutex reportMutex;Report report;
  // Two workers share the rows with the audio thread.
  std::array<std::thread, 2> workers;std::mutex jobMutex;std::condition_variable jobReady, jobDone;
  uint64_t generation = 0;int remaining = 0, jobFrames = 0;bool exiting = false;
  int jobList[DrumaticRows]{};int jobCount = 0;std::atomic<int> nextJob{0};
  void share(int n) { for (int i; (i = nextJob.fetch_add(1, std::memory_order_relaxed)) < jobCount;) renderRow(jobList[i], n); }
  static void realtime() {
#ifdef __linux__
    sched_param priority{};priority.sched_priority = 11;pthread_setschedparam(pthread_self(), SCHED_FIFO, &priority);
#endif
#if defined(__aarch64__)
    uint64_t fpcr;asm volatile("mrs %0, fpcr" : "=r"(fpcr));fpcr |= uint64_t(1) << 24;asm volatile("msr fpcr, %0" ::"r"(fpcr));
#endif
  }
  Impl() {
    for (int k = 0; k < DrumaticRows; ++k) r[size_t(k)].rng = 0x85ebca6bu * uint32_t(k + 1) + 777;
    for (int w = 0; w < 2; ++w) workers[size_t(w)] = std::thread([this] {
      realtime();
      std::unique_lock<std::mutex> lock(jobMutex);uint64_t seen = 0;
      while (true) {
        jobReady.wait(lock, [&] { return generation != seen || exiting; });
        if (exiting) return;
        seen = generation;int n = jobFrames;
        lock.unlock();
        share(n);
        lock.lock();
        if (--remaining == 0) jobDone.notify_one();
      }
    });
  }
  ~Impl() { { std::lock_guard<std::mutex> lock(jobMutex); exiting = true; } jobReady.notify_all(); for (auto &w : workers) if (w.joinable()) w.join(); }

  void adopt() {
    if (!pendingMutex.try_lock()) return;
    if (fresh) { patch = pending; fresh = false; adopted.store(submitted, std::memory_order_release); for (int k = 0; k < DrumaticRows; ++k) asked[size_t(k)] = patch.row[size_t(k)].playing; }
    if (patch.wobble && patch.wobbleSeed != perf.wobbleSeed) {   // a new press: a new draw (on the rows playing)
      uint32_t playing = 0;for (int k = 0; k < DrumaticRows; ++k) if (patch.row[size_t(k)].playing) playing |= 1u << k;
      perf.wobbleSeed = patch.wobbleSeed; drumaticDrawWobble(patch.wobbleSeed, playing, perf.wobble);
    }
    if (!fxConfigured || patch.fx != fxSeen) {
      fxSeen = patch.fx; fxConfigured = true;
      MasterSettings m;
      m.extra[8] = {{uint8_t(fxSeen.delayTime), uint8_t(fxSeen.delayFeedback), 100}};
      m.extra[9] = {{uint8_t(fxSeen.reverbDecay), uint8_t(fxSeen.reverbLow), uint8_t(fxSeen.reverbHigh)}};
      m.reverbSpace = {{uint8_t(fxSeen.reverbPredelay), uint8_t(fxSeen.reverbWidth), 20, 75}};
      buses.configureMaster(m);
      buses.setDelayColor(fxSeen.delayTone);
    }
    pendingMutex.unlock();
  }
  // Runs the listed rows over n frames, shared with the workers.
  void runRows(const int *list, int count, int n) {
    if (count <= 0) return;
    std::copy(list, list + count, jobList); jobCount = count;
    nextJob.store(0, std::memory_order_relaxed);
    if (count == 1) { share(n); return; }
    { std::lock_guard<std::mutex> lock(jobMutex); jobFrames = n; remaining = 2; ++generation; }
    jobReady.notify_all();
    share(n);
    { std::unique_lock<std::mutex> lock(jobMutex); jobDone.wait(lock, [&] { return remaining == 0; }); }
  }

  void renderRow(int k, int n) {
    auto &tr = r[size_t(k)];
    const auto &p = patch.row[size_t(k)];
    float *out = tr.lane;
    std::fill(out, out + n * 2, 0.f);
    const double dt = double(n) / Rate;
    // ---- the LFOs through the MOD MATRIX (GRANOLA's)
    std::array<float, GranolaLfos> lv{};
    for (int l = 0; l < GranolaLfos; ++l) {
      const auto &lfo = p.lfoOff ? GranolaLfo{} : p.lfo[size_t(l)];
      auto &seen = tr.lfoSeen[size_t(l)];
      if (lfo.shape != seen.shape || lfo.phase != seen.phase) { tr.lfoPhase[size_t(l)] = lfo.phase; tr.held[size_t(l)] = urand(tr.rng) * 2 - 1; tr.drift[size_t(l)] = 0; tr.driftTarget[size_t(l)] = urand(tr.rng) * 2 - 1; }
      seen = lfo;
      if (lfo.shape == GLfoOff) continue;
      // on the transport: the phase is where the bar is (stopped, it rests at its start), a division of the tempo
      const double before = tr.lfoPhase[size_t(l)];
      const double cycle = holosSyncBeats(p.lfoDiv[size_t(l)]) * 60.0 / std::max(1.f, patch.bpm), hz = 1.0 / cycle;
      tr.lfoPhase[size_t(l)] = lfo.phase + frame / Rate * hz;
      if (std::floor(tr.lfoPhase[size_t(l)]) != std::floor(before)) { tr.held[size_t(l)] = urand(tr.rng) * 2 - 1; tr.driftTarget[size_t(l)] = urand(tr.rng) * 2 - 1; }
      tr.drift[size_t(l)] += (tr.driftTarget[size_t(l)] - tr.drift[size_t(l)]) * float(std::min(1.0, hz * dt * 4));
      lv[size_t(l)] = granolaLfoValue(lfo.shape, tr.lfoPhase[size_t(l)], tr.held[size_t(l)], tr.drift[size_t(l)]);
    }
    tr.lfoNow = lv;
    std::array<float, GranolaDests> off{};
    for (int dd = 0; dd < GranolaDests; ++dd)
      for (int l = 0; l < GranolaLfos; ++l) if (p.mod[size_t(dd)][size_t(l)]) off[size_t(dd)] += lv[size_t(l)] * p.mod[size_t(dd)][size_t(l)] * .005f;
    // ---- PERFORMANCE: SHUFFLE's twist for this piece, the WOBBLE's LFOs (on the transport), on top of everything
    static const DrumaticTwist none{};
    const DrumaticTwist &tw = perf.on ? perf.now.row[size_t(k)] : none;
    std::array<float, DrumaticWobbleDests> wob{};
    float wobLevel = 1;
    if (perf.wobbleAmt > 0 && (perf.wobble.rows >> k & 1)) {
      const double beats = frame / (60.0 / std::max(1.f, patch.bpm) * Rate);
      for (int i = 0; i < perf.wobble.count; ++i) {
        const auto &l = perf.wobble.lfo[size_t(i)];
        if (l.row != k) continue;
        const float v = drumaticWobbleValue(l, beats) * perf.wobbleAmt;
        if (l.dest == WdLevel) wobLevel *= 1 - l.depth * perf.wobbleAmt * (.5f - .5f * drumaticWobbleValue(l, beats));
        else if (l.dest == WdDelay || l.dest == WdReverb) wob[size_t(l.dest)] += (v * .5f + .5f * perf.wobbleAmt) * l.depth;
        else wob[size_t(l.dest)] += v * l.depth;
      }
    }
    const int perfTranspose = tw.transpose + int(std::lround(wob[WdTune]));
    int filterNow = tw.filter >= 0 ? tw.filter : p.filter;
    float cutoffBase = tw.filter >= 0 ? tw.cutoff : p.cutoff, resonanceBase = tw.filter >= 0 ? tw.resonance : p.resonance;
    if (filterNow == GfOff && (wob[WdCutoff] != 0 || wob[WdResonance] != 0)) { filterNow = GfLowPass; cutoffBase = .62f; }
    const float panNow = std::clamp(p.pan + off[GdPan] * 2 + wob[WdPan], -1.f, 1.f), widthNow = std::clamp(p.width + off[GdWidth] + wob[WdWidth], 0.f, 1.f);
    const float cutoffNow = std::clamp(cutoffBase + off[GdCutoff] + wob[WdCutoff], 0.f, 1.f), resonanceNow = std::clamp(resonanceBase + off[GdResonance] + wob[WdResonance], 0.f, 1.f);
    tr.delayNow = std::clamp(p.delay + off[GdDelay] + tw.delay + wob[WdDelay], 0.f, 1.f); tr.reverbNow = std::clamp(p.reverb + off[GdReverb] + tw.reverb + wob[WdReverb], 0.f, 1.f);
    auto macroNow = [&](int m) { return std::clamp(off[size_t(GdPosition + m)] + tw.macro[size_t(m)] + wob[size_t(WdMacro + m)], -1.f, 1.f); };
    // ---- the engine: a HOLOS rack or a BDSM voice (a change of engine fades the old one out)
    if (tr.engineNow != p.engine) { if (tr.engineNow >= 0) { tr.fadeFrom = tr.engineNow; tr.engineFade = 512; } tr.engineNow = p.engine; }
    auto holos = [&](float *buf) -> bool {
      // the rack (a new one takes over at once, the old one faded out)
      if (p.rack != tr.rack) { if (tr.rack && p.rack) { tr.oldRack = tr.rack; tr.oldFade = 512; } else tr.oldRack = nullptr; tr.rack = p.rack; }
      if (!tr.rack) return false;
      HolosCtx ctx;
      ctx.root = patch.root; ctx.scale = patch.scale; ctx.transpose = p.tune + perfTranspose;
      for (int m = 0; m < HolosMacros; ++m) ctx.macro[size_t(m)] = macroNow(m);
      ctx.running = p.playing; ctx.trim = p.trim; ctx.swell = p.feel.swell / 1000.f;
      // CLOCK: its steps at a multiple of the tempo, from the same start (so 2X still lands on every beat)
      ctx.frame = seqFrame - rowStart[size_t(k)]; ctx.bpm = patch.bpm * p.clock * perf.bpmFactor; ctx.swing = p.swing >= 0 ? p.swing : patch.swing; ctx.direction = p.direction;
      ctx.rewind = seqRewind; ctx.hush = perf.gateOn && (perf.muted >> k & 1);
      if (tw.source >= 0 && tw.source != k && patch.row[size_t(tw.source)].hol.unit[HuSeq].kind == HkPattern) ctx.seqFrom = &patch.row[size_t(tw.source)].hol.unit[HuSeq];
      ctx.rows = sig.data(); ctx.self = k;
      // a snapshot recalled: its SEQ memory goes back into the rack, once the rack of its structure is here
      if (p.seqRestore != tr.seqApplied) { tr.seqApplied = p.seqRestore; tr.seqPending = p.seqHeld; }
      if (tr.seqPending && holosSameStructure(tr.rack->built(), p.hol)) { ctx.restore = &p.seqMemory; tr.seqPending = false; }
      tr.rack->render(p.hol, ctx, buf, n);
      if (tr.oldRack && tr.oldFade > 0) {
        float old[512];
        tr.oldRack->render(tr.oldRack->built(), ctx, old, n);
        for (int f = 0; f < n; ++f) {
          const float g = std::max(0.f, float(tr.oldFade - f) / 512.f);
          buf[f * 2] = buf[f * 2] * (1 - g) + old[f * 2] * g; buf[f * 2 + 1] = buf[f * 2 + 1] * (1 - g) + old[f * 2 + 1] * g;
        }
        if ((tr.oldFade -= n) <= 0) tr.oldRack = nullptr;
      }
      return true;
    };
    auto bdsm = [&](float *buf) {
      BdsmCtx ctx;
      ctx.frame = seqFrame - rowStart[size_t(k)]; ctx.bpm = patch.bpm * perf.bpmFactor; ctx.swing = p.swing >= 0 ? p.swing : patch.swing; ctx.direction = p.direction;
      ctx.running = p.playing; ctx.trigger = p.bdTrigger; ctx.transpose = p.tune + perfTranspose; ctx.rewind = seqRewind;
      ctx.hush = perf.gateOn && (perf.muted >> k & 1);
      ctx.swell = p.feel.swell / 1000.f; ctx.complexity = feelTurns(p.feel.complexity); ctx.ratchet = p.feel.ratchets ? p.feel.ratchet / 1000.f : 0.f;
      for (int m = 0; m < BdsmMacros; ++m) ctx.macro[size_t(m)] = macroNow(m);
      float mono[512];
      if (tw.source >= 0 && tw.source != k) {   // SHUFFLE: the source's generators, on this row's voice
        BdsmPatch b = p.bd;const auto &from = patch.row[size_t(tw.source)].bd;
        b.seed = from.seed; b.gen = from.gen;
        for (int q : {BpSteps, BpAltSteps, BpSkips, BpTempo}) b.v[size_t(q)] = from.v[size_t(q)];
        tr.bdv.render(b, ctx, mono, n);
      } else tr.bdv.render(p.bd, ctx, mono, n);
      for (int f = 0; f < n; ++f) buf[f * 2] = buf[f * 2 + 1] = mono[f];
      return true;
    };
    auto gleetch = [&](float *buf) {
      GleetchCtx ctx;
      ctx.frame = seqFrame - rowStart[size_t(k)]; ctx.bpm = patch.bpm * perf.bpmFactor; ctx.swing = p.swing >= 0 ? p.swing : patch.swing; ctx.direction = p.direction;
      ctx.running = p.playing; ctx.trigger = p.bdTrigger; ctx.transpose = p.tune + perfTranspose; ctx.rewind = seqRewind;
      ctx.hush = perf.gateOn && (perf.muted >> k & 1);
      ctx.swell = p.feel.swell / 1000.f; ctx.complexity = feelTurns(p.feel.complexity); ctx.noRatchets = !p.feel.ratchets;
      for (int m = 0; m < GleetchMacros; ++m) ctx.macro[size_t(m)] = macroNow(m);
      float mono[512];
      if (tw.source >= 0 && tw.source != k) {   // SHUFFLE: the source's loop and glitches, on this row's voice
        GleetchPatch b = p.gl;const auto &from = patch.row[size_t(tw.source)].gl;
        b.seed = from.seed;
        for (int q = GpSteps; q < GleetchParams; ++q) b.v[size_t(q)] = from.v[size_t(q)];
        tr.glv.render(b, ctx, mono, n);
      } else tr.glv.render(p.gl, ctx, mono, n);
      for (int f = 0; f < n; ++f) buf[f * 2] = buf[f * 2 + 1] = mono[f];
      return true;
    };
    auto neural = [&](float *buf, bool sends) {
      if (!p.ne.seed) return false;
      NeuralCtx ctx;
      ctx.frame = seqFrame - rowStart[size_t(k)]; ctx.bpm = patch.bpm * perf.bpmFactor; ctx.clock = p.clock; ctx.swing = p.swing >= 0 ? p.swing : patch.swing;
      ctx.running = p.playing; ctx.trigger = p.bdTrigger; ctx.triggerNeuron = p.neTrigger; ctx.transpose = p.tune + perfTranspose;
      ctx.root = patch.root; ctx.scale = patch.scale; ctx.rewind = seqRewind;
      ctx.hush = perf.gateOn && (perf.muted >> k & 1);
      ctx.swell = p.feel.swell / 1000.f; ctx.complexity = feelTurns(p.feel.complexity); ctx.noRatchets = !p.feel.ratchets;
      for (int m = 0; m < NeuralMacros; ++m) ctx.macro[size_t(m)] = macroNow(m);
      float scratch[1024];float *send = sends ? tr.neSend : scratch;
      if (tw.source >= 0 && tw.source != k && patch.row[size_t(tw.source)].engine == DeNeural && patch.row[size_t(tw.source)].ne.seed) {
        // SHUFFLE: the source's network and counts, on this row's voices
        NeuralPatch b = p.ne;const auto &from = patch.row[size_t(tw.source)].ne;
        b.to = from.to; b.n = from.n; b.reset = from.reset; b.shift = from.shift;
        tr.nev.render(b, ctx, buf, send, n);
      } else tr.nev.render(p.ne, ctx, buf, send, n);
      if (sends) tr.neSending = true;
      return true;
    };
    auto byteme = [&](float *buf, bool sends) {
      if (!p.bt.seed) return false;
      ByteCtx ctx;
      ctx.frame = seqFrame - rowStart[size_t(k)]; ctx.bpm = patch.bpm * perf.bpmFactor; ctx.clock = p.clock; ctx.swing = p.swing >= 0 ? p.swing : patch.swing;
      ctx.direction = p.direction; ctx.running = p.playing; ctx.trigger = p.bdTrigger; ctx.triggerPad = p.btPad;
      ctx.transpose = p.tune + perfTranspose; ctx.rewind = seqRewind; ctx.hush = perf.gateOn && (perf.muted >> k & 1);
      ctx.density = feelBreakShare(p.feel.density); ctx.swell = p.feel.swell / 1000.f; ctx.complexity = feelTurns(p.feel.complexity);
      ctx.noRatchets = !p.feel.ratchets; ctx.ratchet = p.feel.ratchets ? p.feel.ratchet / 1000.f : 0.f;
      for (int m = 0; m < ByteMacros; ++m) ctx.macro[size_t(m)] = macroNow(m);
      ctx.kit = p.btKit;
      float scratchR[1024], scratchE[1024];float *rv = sends ? tr.btRev : scratchR, *ev = sends ? tr.btEcho : scratchE;
      const auto &src = tw.source >= 0 && tw.source != k ? patch.row[size_t(tw.source)] : p;
      if (&src != &p && src.engine == DeByteme && src.bt.seed) {   // SHUFFLE: the source's BITSTREAM, on this row's sounds and STATES
        BytePatch b = p.bt;
        b.seed = src.bt.seed; b.step = src.bt.step; b.chain = src.bt.chain;
        for (int q = YpGen; q < ByteParams; ++q) if (q != YpSource) b.v[size_t(q)] = src.bt.v[size_t(q)];
        tr.btv.render(b, ctx, buf, rv, ev, n);
      } else tr.btv.render(p.bt, ctx, buf, rv, ev, n);
      if (sends) tr.btSending = true;
      return true;
    };
    auto mekanos = [&](float *buf) {
      if (!p.mk.seed) return false;
      MekanosCtx ctx;
      ctx.frame = seqFrame - rowStart[size_t(k)]; ctx.bpm = patch.bpm * perf.bpmFactor; ctx.swing = p.swing >= 0 ? p.swing : patch.swing;
      ctx.running = p.playing; ctx.trigger = p.bdTrigger; ctx.transpose = p.tune + perfTranspose; ctx.rewind = seqRewind; ctx.direction = p.direction;
      ctx.hush = perf.gateOn && (perf.muted >> k & 1);
      ctx.swell = p.feel.swell / 1000.f; ctx.complexity = feelTurns(p.feel.complexity); ctx.noRatchets = !p.feel.ratchets;
      for (int m = 0; m < MekanosMacros; ++m) ctx.macro[size_t(m)] = macroNow(m);
      ctx.rows = sig.data(); ctx.self = k;
      float mono[512];
      const auto &src = tw.source >= 0 && tw.source != k ? patch.row[size_t(tw.source)] : p;
      if (&src != &p && src.engine == DeMekanos && src.mk.seed) {   // SHUFFLE: the source's sequencer (its steps, rhythm, rolls and logic), on this row's voice
        MekanosPatch b = p.mk;
        b.seed = src.mk.seed;
        for (int i = 0; i < MekanosLoopMax; ++i) {
          auto &d = b.step[size_t(i)];const auto &o = src.mk.step[size_t(i)];
          d.rank = o.rank; d.accent = o.accent; d.exits = o.exits; d.roll = o.roll; d.nudge = o.nudge;
        }
        for (int q = MpSteps; q < MpSound; ++q) b.v[size_t(q)] = src.mk.v[size_t(q)];   // (the rhythm's knobs: its own SOUND, VOICES, CHANCE kept)
        tr.mkv.render(b, ctx, mono, n);
      } else tr.mkv.render(p.mk, ctx, mono, n);
      for (int f = 0; f < n; ++f) buf[f * 2] = buf[f * 2 + 1] = mono[f];
      return true;
    };
    auto morphine = [&](float *buf) {
      if (!p.mo.seed) return false;
      MorphineCtx ctx;
      ctx.frame = seqFrame - rowStart[size_t(k)]; ctx.bpm = patch.bpm * perf.bpmFactor; ctx.swing = p.swing >= 0 ? p.swing : patch.swing;
      ctx.running = p.playing; ctx.trigger = p.bdTrigger; ctx.transpose = p.tune + perfTranspose; ctx.rewind = seqRewind; ctx.direction = p.direction;
      ctx.root = patch.root; ctx.scale = patch.scale; ctx.hush = perf.gateOn && (perf.muted >> k & 1);
      ctx.swell = p.feel.swell / 1000.f; ctx.complexity = feelTurns(p.feel.complexity); ctx.ratchet = p.feel.ratchets ? p.feel.ratchet / 1000.f : 0;
      for (int m = 0; m < MorphineMacros; ++m) ctx.macro[size_t(m)] = macroNow(m);
      const auto &src = tw.source >= 0 && tw.source != k ? patch.row[size_t(tw.source)] : p;
      if (&src != &p && src.engine == DeMorphine && src.mo.seed) {   // SHUFFLE: the source's steps and clock, on this row's voice
        MorphinePatch b = p.mo;
        b.seed = src.mo.seed; b.step = src.mo.step;
        for (int q = MqSteps; q < MqGate; ++q) b.v[size_t(q)] = src.mo.v[size_t(q)];
        tr.mov.render(b, ctx, buf, n);
      } else tr.mov.render(p.mo, ctx, buf, n);
      return true;
    };
    auto thrifty = [&](float *buf) {
      if (!p.th.seed) return false;
      ThriftyCtx ctx;
      ctx.frame = seqFrame - rowStart[size_t(k)]; ctx.bpm = patch.bpm * perf.bpmFactor; ctx.swing = p.swing >= 0 ? p.swing : patch.swing;
      ctx.running = p.playing; ctx.trigger = p.bdTrigger; ctx.triggerVoice = p.thTrigger; ctx.transpose = p.tune + perfTranspose; ctx.rewind = seqRewind; ctx.direction = p.direction;
      ctx.root = patch.root; ctx.scale = patch.scale; ctx.hush = perf.gateOn && (perf.muted >> k & 1);
      ctx.swell = p.feel.swell / 1000.f; ctx.complexity = feelTurns(p.feel.complexity); ctx.ratchet = p.feel.ratchets ? p.feel.ratchet / 1000.f : 0;
      for (int m = 0; m < ThriftyMacros; ++m) ctx.macro[size_t(m)] = macroNow(m);
      const auto &src = tw.source >= 0 && tw.source != k ? patch.row[size_t(tw.source)] : p;
      if (&src != &p && src.engine == DeThrifty && src.th.seed) {   // SHUFFLE: the source's steps and clock, on this row's voices and supply
        ThriftyPatch b = p.th;
        b.seed = src.th.seed; b.step = src.th.step; b.v[TqClock] = src.th.v[TqClock];
        for (int v = 0; v < ThriftyVoices; ++v) for (int q : {TvSteps, TvHits, TvRotate}) b.of(v, q) = int16_t(src.th.of(v, q));
        tr.thv.render(b, ctx, buf, n);
      } else tr.thv.render(p.th, ctx, buf, n);
      return true;
    };
    auto engine = [&](int e, float *buf, bool live) { return e == DeBdsm ? bdsm(buf) : e == DeGleetch ? gleetch(buf) : e == DeNeural ? neural(buf, live) : e == DeByteme ? byteme(buf, live) : e == DeMekanos ? mekanos(buf) : e == DeMorphine ? morphine(buf) : e == DeThrifty ? thrifty(buf) : holos(buf); };
    float buf[512];
    tr.neSending = false; tr.btSending = false;
    bool sounding = engine(p.engine, buf, true);
    if (!sounding) std::fill(buf, buf + n * 2, 0.f);
    if (tr.engineFade > 0) {
      float old[512];
      if (engine(tr.fadeFrom, old, false)) {
        for (int f = 0; f < n; ++f) {
          const float g = std::max(0.f, float(tr.engineFade - f) / 512.f);
          buf[f * 2] = buf[f * 2] * (1 - g) + old[f * 2] * g; buf[f * 2 + 1] = buf[f * 2 + 1] * (1 - g) + old[f * 2 + 1] * g;
        }
        sounding = true;
      }
      tr.engineFade -= n;
    }
    if (sounding) {
      const float side = widthNow * 2;
      for (int f = 0; f < n; ++f) {
        const float mid = (buf[f * 2] + buf[f * 2 + 1]) * .5f, sd = (buf[f * 2] - buf[f * 2 + 1]) * .5f * side;
        out[f * 2] = mid + sd; out[f * 2 + 1] = mid - sd;
      }
    }
    const HolosRowSignal *now = p.engine == DeBdsm ? &tr.bdv.sig : p.engine == DeGleetch ? &tr.glv.sig : p.engine == DeNeural ? &tr.nev.sig : p.engine == DeByteme ? &tr.btv.sig : p.engine == DeMekanos ? &tr.mkv.sig : p.engine == DeMorphine ? &tr.mov.sig : p.engine == DeThrifty ? &tr.thv.sig : tr.rack ? &tr.rack->signal() : nullptr;
    if (now) {
      const auto &s = *now;
      sigNext[size_t(k)] = s;
      if (s.hits) { float v = 0; for (int i = 0; i < s.hits; ++i) v = std::max(v, s.velocity[size_t(i)]); tr.hit = std::max(tr.hit, .4f + .6f * v);
        hitCount.fetch_add(uint64_t(s.hits), std::memory_order_relaxed);hitLast.store(s.at[size_t(std::min(s.hits, 16) - 1)], std::memory_order_relaxed); }
    } else sigNext[size_t(k)] = HolosRowSignal{};
    tr.hit *= .93f;
    // ---- the filter, LEVEL and PAN (equal power), gliding across the block
    tr.filter.set(filterNow, granolaCutoffHz(cutoffNow), resonanceNow);
    tr.filter.process(out, n);
    float level = p.level / .75f; level *= level;
    level *= tw.level * wobLevel * hostGain[size_t(k)];
    if (!p.audible) level = 0;
    const float l0 = tr.level, p0 = tr.panNow, p1 = panNow;
    float peak = 0;
    for (int f = 0; f < n; ++f) {
      const float q = float(f + 1) / float(n), lv1 = l0 + (level - l0) * q, pn = p0 + (p1 - p0) * q;
      const float a = (pn + 1) * float(Pi) / 4, bl = std::min(1.f, std::cos(a) * 1.4142f), br = std::min(1.f, std::sin(a) * 1.4142f);
      out[f * 2] *= lv1 * bl; out[f * 2 + 1] *= lv1 * br;
      if (!std::isfinite(out[f * 2]) || !std::isfinite(out[f * 2 + 1])) { out[f * 2] = out[f * 2 + 1] = 0; tr.filter.clear(); }
      peak = std::max(peak, std::max(std::fabs(out[f * 2]), std::fabs(out[f * 2 + 1])));
    }
    // NEURAL's voices' own DELAY sends, after the row's LEVEL and PAN, as Axon's (post fader)
    if (tr.neSending) {
      for (int f = 0; f < n; ++f) {
        const float q = float(f + 1) / float(n), lv1 = l0 + (level - l0) * q, pn = p0 + (p1 - p0) * q;
        const float a = (pn + 1) * float(Pi) / 4, bl = std::min(1.f, std::cos(a) * 1.4142f), br = std::min(1.f, std::sin(a) * 1.4142f);
        tr.neSend[f * 2] *= lv1 * bl; tr.neSend[f * 2 + 1] *= lv1 * br;
      }
    }
    if (tr.btSending) {   // BYTEME's RELIC FX sends, the same (post fader)
      for (int f = 0; f < n; ++f) {
        const float q = float(f + 1) / float(n), lv1 = l0 + (level - l0) * q, pn = p0 + (p1 - p0) * q;
        const float a = (pn + 1) * float(Pi) / 4, bl = std::min(1.f, std::cos(a) * 1.4142f), br = std::min(1.f, std::sin(a) * 1.4142f);
        tr.btRev[f * 2] *= lv1 * bl; tr.btRev[f * 2 + 1] *= lv1 * br; tr.btEcho[f * 2] *= lv1 * bl; tr.btEcho[f * 2 + 1] *= lv1 * br;
      }
    }
    tr.level = level; tr.panNow = p1;
    tr.meter = std::max(peak, tr.meter * .9f);
  }

  void publish() {
    if (!reportMutex.try_lock()) return;
    for (int k = 0; k < DrumaticRows; ++k) {
      auto &tr = r[size_t(k)];
      const int engine = patch.row[size_t(k)].engine;
      if (engine == DeNeural) {   // the plates draw the network themselves (its fires and counts)
        HolosView v{};v.env = 0;for (float x : tr.nev.view.env) v.env = std::max(v.env, x);v.serial = 1;
        report.view[size_t(k)] = v;
      } else if (engine == DeBdsm) {   // the plates read a BDSM loop as a pattern
        HolosView v{};const auto &b = tr.bdv.view;
        v.drumLength = std::min(b.length, HolosPatternMax); v.drumStep = b.step; v.env = b.volume; v.serial = 1;
        for (int i = 0; i < v.drumLength; ++i) v.drum[size_t(i)] = b.steps[size_t(i)];
        report.view[size_t(k)] = v;
      } else if (engine == DeGleetch) {   // and a GLEETCH loop: accents tall, rolls and ghosts in between
        HolosView v{};const auto &b = tr.glv.view;
        v.drumLength = std::min(b.length, HolosPatternMax); v.drumStep = b.step; v.env = b.amp; v.serial = 1;
        for (int i = 0; i < v.drumLength; ++i) { const int st = b.steps[size_t(i)]; v.drum[size_t(i)] = int8_t(st == GkAccent || st == GkRoll ? 2 : st ? 1 : 0); }
        report.view[size_t(k)] = v;
      } else if (engine == DeByteme) {   // and BITSTREAM's pass: accents tall
        HolosView v{};const auto &b = tr.btv.view;
        v.drumLength = std::min(b.length, HolosPatternMax); v.drumStep = b.step; v.env = tr.btv.sig.env; v.serial = 1;
        for (int i = 0; i < v.drumLength; ++i) { const int st = b.steps[size_t(i)]; v.drum[size_t(i)] = int8_t(st < 0 ? 0 : st >= 8 ? 2 : 1); }
        report.view[size_t(k)] = v;
      } else if (engine == DeMekanos) {   // and MEKANOS's loop as it stands (MUTATE's moves in it): accents and rolls tall
        HolosView v{};const auto &b = tr.mkv.view;
        v.drumLength = std::min(b.length, HolosPatternMax); v.drumStep = b.step < HolosPatternMax ? b.step : -1; v.env = b.amp; v.serial = 1;
        for (int i = 0; i < v.drumLength; ++i) v.drum[size_t(i)] = b.steps[size_t(i)];
        report.view[size_t(k)] = v;
      } else if (engine == DeMorphine) {   // MORPHINE's loop: accents tall
        HolosView v{};const auto &b = tr.mov.view;
        v.drumLength = std::min(b.length, HolosPatternMax); v.drumStep = b.step < HolosPatternMax ? b.step : -1; v.env = std::min(1.f, b.amp * 1.5f); v.serial = 1;
        for (int i = 0; i < v.drumLength; ++i) v.drum[size_t(i)] = b.steps[size_t(i)];
        report.view[size_t(k)] = v;
      } else if (engine == DeThrifty) {   // THRIFTY's five loops together: the kick's, the snare's and the accents tall
        HolosView v{};const auto &b = tr.thv.view;
        v.drumLength = std::min(b.longest, HolosPatternMax); v.drumStep = b.step < HolosPatternMax ? b.step : -1; v.env = std::min(1.f, b.amp * 1.5f); v.serial = 1;
        for (int i = 0; i < v.drumLength; ++i) for (int q = 0; q < ThriftyVoices; ++q) if (const int len = b.length[size_t(q)]) if (const int st = b.steps[size_t(q)][size_t(i % len)])
          v.drum[size_t(i)] = std::max(v.drum[size_t(i)], int8_t(st == 2 || q == TkKick || q == TkSnare ? 2 : 1));
        report.view[size_t(k)] = v;
      } else report.view[size_t(k)] = tr.rack ? tr.rack->view() : HolosView{};
      report.bd[size_t(k)] = tr.bdv.view; report.gl[size_t(k)] = tr.glv.view; report.ne[size_t(k)] = tr.nev.view; report.bt[size_t(k)] = tr.btv.view; report.mk[size_t(k)] = tr.mkv.view; report.mo[size_t(k)] = tr.mov.view; report.th[size_t(k)] = tr.thv.view;
      report.meter[size_t(k)] = tr.meter; report.hit[size_t(k)] = tr.hit; report.lfo[size_t(k)] = tr.lfoNow;
    }
    report.beat = running ? frame / (60.0 / std::max(1.f, patch.bpm) * Rate) : 0;
    report.twisted = 0; report.warp = perf.on ? perf.now.warp : 0;
    report.wobbling = perf.wobbleAmt > 0 ? perf.wobble.rows : 0;
    report.gated = perf.gateOn ? perf.muted : 0; report.frozen = perf.freezeOn ? perf.freezeSteps : 0;
    for (int k = 0; k < DrumaticRows; ++k) {
      const auto &t = perf.now.row[size_t(k)];
      report.source[size_t(k)] = int8_t(perf.on ? t.source : -1);
      if (perf.on && (t.transpose || t.filter >= 0 || t.delay > 0 || t.reverb > 0 || t.level != 1 || t.macro != std::array<float, DrumaticPerfMacros>{})) report.twisted |= 1u << k;
    }
    reportMutex.unlock();
  }

  // ---- PERFORMANCE, before each chunk: the WOBBLE's depth, SHUFFLE's piece (and the chunk cut at its edges, and at a
  // STUTTER's or REPEAT's jumps back, on the 32-frame grid), the transport the sequencers hear
  void perfStep(int &n) {
    auto &q = perf;
    seqRewind = false; seqFrame = frame; q.bpmFactor = 1;
    const float target = patch.wobble ? 1.f : 0.f;   // in over 60 ms, out over 120 ms
    if (q.wobbleAmt < target) q.wobbleAmt = std::min(target, q.wobbleAmt + float(n) / (Rate * .06f));
    else if (q.wobbleAmt > target) q.wobbleAmt = std::max(target, q.wobbleAmt - float(n) / (Rate * .12f));
    // GATE: a new press draws the bar's gating over the rows playing; the chunk ends where the slice does (on the
    // 32-frame grid, a hair early: a chunk that starts within 32 frames of a sixteenth is that sixteenth's)
    const bool gating = patch.gate && running;
    if (gating != q.gateOn || (gating && patch.gateSeed != q.gateSeed)) {
      q.gateOn = gating; q.gateSeed = patch.gateSeed; q.muted = 0;
      if (gating) {
        uint32_t playing = 0, kicks = 0;
        for (int k = 0; k < DrumaticRows; ++k) {
          const auto &p = patch.row[size_t(k)];
          if (!p.playing) continue;
          playing |= 1u << k;
          if (p.role == DrumKick) kicks |= 1u << k;
        }
        drumaticDrawGate(q.gateSeed, playing, kicks, q.gate);
      }
    }
    if (q.gateOn) {
      const double six = 60.0 / std::max(1.f, patch.bpm) / 4.0 * Rate;
      const long long s = (long long)std::floor((frame + 32) / six);
      q.muted = ~uint32_t(q.gate.open[size_t(((s % 16) + 16) % 16)]) & 0xffu;
      // to the end of the slice (not every sixteenth: a slice of two or four is one chunk run)
      long long end = s + 1;
      while (q.gate.slice[size_t(((end % 16) + 16) % 16)] == q.gate.slice[size_t(((s % 16) + 16) % 16)] && end - s < 4 && end % 16) ++end;
      n = std::min(n, std::max(32, int(std::floor((double(end) * six - frame) / 32)) * 32));
    }
    const bool on = patch.shuffle && running;
    if (on != q.on || (on && patch.shuffleSeed != q.seed)) {
      q.on = on; q.seed = patch.shuffleSeed; q.piece = LLONG_MIN; q.warped = false;
      if (on) q.steps = drumaticShufflePieceSteps(q.seed);
    }
    if (!on) { q.now = DrumaticShufflePiece{}; return; }
    const double six = 60.0 / std::max(1.f, patch.bpm) / 4.0 * Rate, pieceLen = six * q.steps;
    const long long piece = (long long)std::floor((frame + 1e-6) / pieceLen);
    if (piece != q.piece) {
      q.piece = piece;
      DrumaticShuffleRows rows;
      for (int k = 0; k < DrumaticRows; ++k) {
        const auto &p = patch.row[size_t(k)];
        if (!p.playing) continue;
        rows.playing |= 1u << k;
        if (p.engine != DeHolos || p.hol.unit[HuSeq].kind == HkPattern) rows.sources |= 1u << k;
        if (p.role == DrumKick) rows.kicks |= 1u << k;
      }
      drumaticShufflePiece(q.seed, piece, q.steps, rows, q.now);
      q.warped = q.now.warp == DwStutter || q.now.warp == DwRepeat;
      if (q.warped) q.virt = frame;
    }
    auto up32 = [](double d) { return std::max(32, int(std::ceil(d / 32)) * 32); };
    n = std::min(n, up32(double(piece + 1) * pieceLen - frame));
    if (q.now.warp == DwHalf) q.bpmFactor = .5f; else if (q.now.warp == DwDouble) q.bpmFactor = 2;
    if (q.warped) {
      const double origin = double(piece) * pieceLen, win = std::max(32.0, double(q.now.window) * six);
      if (q.virt >= origin + win - .5) { q.virt = origin; seqRewind = true; }   // (the window again, from its start)
      n = std::min(n, up32(origin + win - q.virt));
      seqFrame = q.virt;
    }
  }
  // Every row over `frames` into its lane; the sends into the buses.
  void lanes(float (*dst)[512], int frames) {
    adopt();
    for (int at = 0, n = 0; at < frames; at += n) {
      n = std::min(256, frames - at);
      if (hosted) for (int k = 0; k < DrumaticRows; ++k) patch.row[size_t(k)].playing = asked[size_t(k)] && !(hostHeld >> k & 1);
      bool any = patch.hold;for (const auto &p : patch.row) any |= p.playing;
      if (any && !running) { running = true; frame = 0; perf.piece = LLONG_MIN; }
      if (!any && running) { running = false; frame = 0; }
      for (int k = 0; k < DrumaticRows; ++k) {
        const bool on = patch.row[size_t(k)].playing;
        if (on && !wasOn[size_t(k)]) rowStart[size_t(k)] = hosted ? frame : 0;
        wasOn[size_t(k)] = on;
      }
      perfStep(n);
      // the rows that listen to none first, then the rest (they hear this block's of the first)
      int first[DrumaticRows], firstN = 0, then[DrumaticRows], thenN = 0;
      for (int k = 0; k < DrumaticRows; ++k) { if (patch.row[size_t(k)].listens & ~(1u << k)) then[thenN++] = k; else first[firstN++] = k; }
      runRows(first, firstN, n);
      for (int i = 0; i < firstN; ++i) sig[size_t(first[i])] = sigNext[size_t(first[i])];
      runRows(then, thenN, n);
      for (int i = 0; i < thenN; ++i) sig[size_t(then[i])] = sigNext[size_t(then[i])];
      freezeLanes(n);
      if (running) frame += n;
      if (perf.on && perf.warped) perf.virt += n;
      for (int k = 0; k < DrumaticRows; ++k) std::copy(r[size_t(k)].lane, r[size_t(k)].lane + n * 2, dst[k] + at * 2);
      std::fill(delayBus + at * 2, delayBus + (at + n) * 2, 0.f);std::fill(reverbBus + at * 2, reverbBus + (at + n) * 2, 0.f);
      for (int k = 0; k < DrumaticRows; ++k) {
        auto &tr = r[size_t(k)];
        const float d0 = tr.sendD, d1 = tr.delayNow, r0 = tr.sendR, r1 = tr.reverbNow;
        if (d0 <= 0 && d1 <= 0 && r0 <= 0 && r1 <= 0) continue;
        for (int f = 0; f < n; ++f) {
          const float q = float(f + 1) / float(n), d = d0 + (d1 - d0) * q, rv = r0 + (r1 - r0) * q;
          for (int c = 0; c < 2; ++c) { const float x = tr.lane[f * 2 + c]; delayBus[(at + f) * 2 + c] += x * d; reverbBus[(at + f) * 2 + c] += x * rv; }
        }
        tr.sendD = d1; tr.sendR = r1;
      }
      for (int k = 0; k < DrumaticRows; ++k) {   // NEURAL's voices' own sends (silent while the row is out of the mix)
        auto &tr = r[size_t(k)];
        if (!tr.neSending || !patch.row[size_t(k)].audible) continue;
        for (int f = 0; f < n * 2; ++f) delayBus[at * 2 + f] += tr.neSend[f];
      }
      relicRows(dst, at, n);
    }
    publish();
  }
  // The RELIC FX bus: every BYTEME row's sends summed, Relic's reverb branch and XEcho once, the return shared back
  // among the rows by how much each sent (so LIFEBLOOD and the stems hear it in the row's lane). Its REVERB and ECHO
  // (the space's feedback and damping, XEcho's feedback) follow the loudest STATE playing: the STATES sequence the room.
  void relicRows(float (*dst)[512], int at, int n) {
    float total = 0, reverb = 0, echo = 0;bool any = false;
    float energy[DrumaticRows]{};
    for (int k = 0; k < DrumaticRows; ++k) {
      auto &tr = r[size_t(k)];
      if (!tr.btSending || !patch.row[size_t(k)].audible) continue;
      if (!any) { std::fill(relicRev, relicRev + n * 2, 0.f); std::fill(relicEcho, relicEcho + n * 2, 0.f); any = true; }
      float e = 0;
      for (int f = 0; f < n * 2; ++f) { relicRev[f] += tr.btRev[f]; relicEcho[f] += tr.btEcho[f]; e += tr.btRev[f] * tr.btRev[f] + tr.btEcho[f] * tr.btEcho[f]; }
      energy[k] = e; total += e;
      if (patch.row[size_t(k)].playing) { reverb = std::max(reverb, tr.btv.cur[SpReverb]); echo = std::max(echo, tr.btv.cur[SpEcho]); }
    }
    if (!any) { if (relic.quiet()) return; std::fill(relicRev, relicRev + n * 2, 0.f); std::fill(relicEcho, relicEcho + n * 2, 0.f); }
    else { relicReverb += (reverb - relicReverb) * .05f; relicEchoAmt += (echo - relicEchoAmt) * .05f; }
    std::fill(relicOut, relicOut + n * 2, 0.f);
    relic.render(relicRev, relicEcho, relicOut, n, relicReverb, relicEchoAmt);
    float shares = 0;
    for (int k = 0; k < DrumaticRows; ++k) {   // each row's share: what it sent, smoothed (the tail stays with who made it)
      auto &tr = r[size_t(k)];
      const float target = total > 1e-12f ? energy[k] / total : tr.btShare;
      tr.btShare += (target - tr.btShare) * (total > 1e-12f ? .02f : 0.f);
      if (patch.row[size_t(k)].engine != DeByteme && !tr.btSending) tr.btShare *= .98f;
      shares += tr.btShare;
    }
    if (shares <= 1e-6f) return;
    for (int k = 0; k < DrumaticRows; ++k) {
      const float g = r[size_t(k)].btShare / shares;
      if (g <= 1e-4f) continue;
      float *o = dst[k] + at * 2;
      for (int f = 0; f < n * 2; ++f) o[f] += relicOut[f] * g;
    }
  }
  // SPEAKERS: what each row sends DELAY and REVERB this block, from its lane before LIFEBLOOD
  bool measure = false;float sentD[DrumaticRows]{}, sentR[DrumaticRows]{};
  void measureSends(const float (*src)[512], int n) { for (int k = 0; k < DrumaticRows; ++k) { sentD[k] = SpeakerTracks::sent(src[k], n, r[size_t(k)].delayNow);sentR[k] = SpeakerTracks::sent(src[k], n, r[size_t(k)].reverbNow); } }
  void keepStems(const float (*src)[512], int frames) {
    auto *rec = recorder.load(std::memory_order_acquire);
    if (!rec || !rec->armed()) return;
    for (int k = 0; k < DrumaticRows; ++k) for (int i = 0; i < frames * 2; ++i) stem[k][i] = src[k][i] * .7f;
  }
};

DrumaticAudio::DrumaticAudio() : impl(std::make_unique<Impl>()) {}
DrumaticAudio::~DrumaticAudio() = default;
void DrumaticAudio::rest() { enabled.store(false);impl.reset(); }
void DrumaticAudio::wake() { if (impl) return;impl = std::make_unique<Impl>();impl->recorder.store(recorder); }
void DrumaticAudio::activate(bool on) { enabled.store(on, std::memory_order_release); }
void DrumaticAudio::setRecorder(StudioRecorder *rec) { recorder = rec;if (impl) impl->recorder.store(rec, std::memory_order_release); }
void DrumaticAudio::setLifeblood(FxAudio *net) { if (impl) impl->network.store(net, std::memory_order_release); }
void DrumaticAudio::tracks(float (*lanes)[512], int frames) {
  FlushDenormals ftz; impl->lanes(lanes, frames); impl->keepStems(lanes, frames);
  if (impl->measure) impl->measureSends(lanes, frames);
}

void DrumaticAudio::hold(uint32_t mask) { impl->hosted = true;impl->hostHeld = mask; }
void DrumaticAudio::trim(const float *gain) { for (int k = 0; k < DrumaticRows; ++k) impl->hostGain[size_t(k)] = gain[k]; }
void DrumaticAudio::sendLevels(float *delay, float *reverb) { for (int k = 0; k < DrumaticRows; ++k) { delay[k] = impl->r[size_t(k)].delayNow; reverb[k] = impl->r[size_t(k)].reverbNow; } }
void DrumaticAudio::sends(float *delay, float *reverb, int frames) {
  for (int i = 0; i < std::min(frames, 256) * 2; ++i) { delay[i] += impl->delayBus[i]; reverb[i] += impl->reverbBus[i]; }
}

uint64_t DrumaticAudio::hits() const { return impl->hitCount.load(std::memory_order_relaxed); }
double DrumaticAudio::lastHit() const { return impl->hitLast.load(std::memory_order_relaxed); }
bool DrumaticAudio::making() const { return impl->kits.busy(); }
void DrumaticAudio::submit(const DrumaticState &st, const std::array<std::shared_ptr<HolosRack>, DrumaticRows> &racks) {
  auto &m = *impl;
  const auto now = std::chrono::steady_clock::now();
  const uint64_t serial = ++m.submitted;
  Patch p;
  for (int k = 0; k < DrumaticRows; ++k) {
    const auto &s = st.row[size_t(k)];
    auto &d = p.row[size_t(k)];
    d.hol = s.hol; d.trim = s.trim; d.rack = racks[size_t(k)].get();
    d.out = s.out;
    d.tune = s.tune; d.level = s.value[GLevel]; d.pan = s.pan; d.width = s.width; d.delay = s.delay; d.reverb = s.reverb;
    d.filter = s.filter; d.cutoff = s.cutoff; d.resonance = s.resonance;
    d.lfo = s.lfo; d.mod = s.mod; d.lfoOff = s.lfoOff; d.lfoDiv = s.lfoDiv;
    d.engine = s.engine; d.role = drumaticRowRole(s);
    d.playing = s.playing && st.shown(k) && (s.engine != DeHolos || racks[size_t(k)]); d.audible = st.audible(k);
    d.seqMemory = s.seqMemory; d.seqHeld = s.seqHeld; d.seqRestore = s.seqRestore; d.feel = s.feel;
    d.listens = drumaticListensTo(s);
    d.bd = s.bd; d.bdTrigger = s.bdTrigger; d.gl = s.gl; d.ne = s.ne; d.neTrigger = st.neNeuron[size_t(k)];
    d.mk = s.mk;
    d.mo = s.mo;
    d.th = s.th; d.thTrigger = std::max(0, int(st.thSection[size_t(k)]) - 1);   // (the SUPPLY chosen: the kick)
    if (s.engine == DeMorphine) morphineWaves();   // (its waves read from the card, the first time)
    d.bt = s.bt; d.btPad = st.btPad[size_t(k)];
    if (s.engine == DeByteme && s.bt.seed) {   // its twelve sounds: the kit made for its code (the last one meanwhile)
      auto kit = m.kits.kit(k, s.bt);
      if (kit != m.btKits[size_t(k)]) { if (m.btKits[size_t(k)]) m.retiredKits.push_back({m.btKits[size_t(k)], now, serial}); m.btKits[size_t(k)] = kit; }
    }
    d.btKit = m.btKits[size_t(k)].get();
    d.clock = drumaticClockRatio(s.clock); d.direction = s.direction; d.swing = s.swing < 0 ? -1.f : s.swing / 100.f;
    if (m.racks[size_t(k)] != racks[size_t(k)]) { if (m.racks[size_t(k)]) m.retired.push_back({m.racks[size_t(k)], now, serial}); m.racks[size_t(k)] = racks[size_t(k)]; }
  }
  p.shuffle = st.perf && st.pad[DpX]; p.wobble = st.perf && st.pad[DpA]; p.shuffleSeed = st.shuffleSeed; p.wobbleSeed = st.wobbleSeed;
  p.gate = st.perf && st.pad[DpY]; p.freeze = st.perf && st.pad[DpB]; p.gateSeed = st.gateSeed; p.freezeSeed = st.freezeSeed;
  p.root = st.root; p.scale = st.scale; p.bpm = float(st.tempo); p.swing = st.swing / 100.f; p.fx = st.fx; p.hold = st.hostRun;
  { std::lock_guard<std::mutex> lock(m.pendingMutex); m.pending = p; m.fresh = true; }
  const auto adopted = m.adopted.load(std::memory_order_acquire);
  while (!m.retired.empty() && m.retired.front().serial <= adopted && now - m.retired.front().at > std::chrono::seconds(1)) m.retired.pop_front();
  while (!m.retiredKits.empty() && m.retiredKits.front().serial <= adopted && now - m.retiredKits.front().at > std::chrono::seconds(1)) m.retiredKits.pop_front();
}

void DrumaticAudio::report(DrumaticState &st) {
  auto &m = *impl;
  std::lock_guard<std::mutex> lock(m.reportMutex);
  st.view = m.report.view; st.lfoNow = m.report.lfo; st.meter = m.report.meter; st.hit = m.report.hit; st.beat = m.report.beat; st.bdView = m.report.bd; st.glView = m.report.gl; st.neView = m.report.ne; st.btView = m.report.bt; st.mkView = m.report.mk; st.moView = m.report.mo; st.thView = m.report.th;
  st.perfSource = m.report.source; st.perfTwisted = m.report.twisted; st.perfWobbling = m.report.wobbling; st.perfWarp = m.report.warp;
  st.perfGated = m.report.gated; st.perfFrozen = m.report.frozen;
  for (int k = 0; k < DrumaticRows; ++k) {
    const auto &row = st.row[size_t(k)];
    if (row.engine == DeByteme && row.bt.seed && m.kits.kit(k, row.bt) != m.btKits[size_t(k)]) ++st.revision;   // a kit is ready: send it
    if (m.btKits[size_t(k)] != m.thumbKits[size_t(k)]) {
      m.thumbKits[size_t(k)] = m.btKits[size_t(k)];
      if (m.thumbKits[size_t(k)]) byteThumbs(*m.thumbKits[size_t(k)], st.btThumbs[size_t(k)]); else st.btThumbs[size_t(k)] = ByteThumbs{};
    }
  }
}

bool DrumaticAudio::render(float *out, int frames, float *chans) {
  impl->hosted = false;impl->hostHeld = 0;impl->hostGain.fill(1.f);
  FlushDenormals ftz;
  auto &m = *impl;
  float lanes[DrumaticRows][512];
  const uint16_t present = speakerPresent();
  std::array<uint8_t, DrumaticRows> outs{};for (int k = 0; k < DrumaticRows; ++k) outs[size_t(k)] = m.patch.row[size_t(k)].out;
  const bool spreads = chans && SpeakerTracks::spreads(outs.data(), DrumaticRows, present);
  for (int at = 0; at < frames; at += 256) {
    const int n = std::min(256, frames - at);
    float *o = out + at * 2;
    float compGain[256], dRet[512], rRet[512];
    bool laned = true;float laneGain = .7f;   // (the rows' gain in the mix; LIFEBLOOD's mix is taken as it comes, so its lanes are)
    if (auto *net = m.network.load(std::memory_order_acquire)) {   // LIFEBLOOD calls tracks(); for SPEAKERS it gives its OUT back in a lane a row
      m.measure = spreads;laneGain = 1;
      if (!spreads) net->render(o, n); else laned = net->render(o, n, lanes, DrumaticRows);
      m.measure = false;
    } else {
      m.lanes(lanes, n);
      m.keepStems(lanes, n);
      if (spreads) m.measureSends(lanes, n);
      for (int f = 0; f < n * 2; ++f) { float x = 0; for (int k = 0; k < DrumaticRows; ++k) x += lanes[k][f]; o[f] = x * .7f; }
    }
    // the COMPRESSOR on the dry mix, before the returns (GRANOLA's)
    const auto &x = m.patch.fx;
    const McUnits units(x.comp(), x.compOn, float(Rate));
    for (int f = 0; f < n; ++f) {
      const float gain = m.compressor.gain(std::max(std::fabs(o[f * 2]), std::fabs(o[f * 2 + 1])), units);
      o[f * 2] *= gain; o[f * 2 + 1] *= gain;
      compGain[f] = gain;
    }
    const float dLevel = x.delayLevel * .01f * 2.4f, rLevel = x.reverbLevel * .01f;
    for (int f = 0; f < n; ++f) {
      float dl = 0, dr = 0, rl = 0, rr = 0;
      m.buses.delay(m.delayBus[f * 2] * .7f, m.delayBus[f * 2 + 1] * .7f, dl, dr);
      m.buses.reverb(m.reverbBus[f * 2] * .7f, m.reverbBus[f * 2 + 1] * .7f, rl, rr);
      o[f * 2] += dl * dLevel + rl * rLevel; o[f * 2 + 1] += dr * dLevel + rr * rLevel;
      dRet[f * 2] = dl * dLevel; dRet[f * 2 + 1] = dr * dLevel; rRet[f * 2] = rl * rLevel; rRet[f * 2 + 1] = rr * rLevel;
    }
    for (int f = 0; f < n; ++f) {
      const float peak = std::max(std::fabs(o[f * 2]), std::fabs(o[f * 2 + 1]));
      const float need = peak * m.limitGain > .89f ? .89f / peak : 1.f;
      if (need < m.limitGain) m.limitGain = need; else m.limitGain += (1 - m.limitGain) * .00012f;
      for (int c = 0; c < 2; ++c) { const float y = o[f * 2 + c] * m.limitGain; o[f * 2 + c] = std::isfinite(y) ? std::clamp(y, -.98f, .98f) : 0.f; }
    }
    if (auto *rec = m.recorder.load(std::memory_order_acquire)) {
      bool running = false;
      for (const auto &row : m.patch.row) running |= row.playing;
      const float *stems[StudioStemSlots]{};
      if (rec->armed()) for (int k = 0; k < DrumaticRows; ++k) if (m.patch.row[size_t(k)].rack || m.patch.row[size_t(k)].engine != DeHolos) stems[k] = m.stem[k];
      rec->block(o, n, stems, running);
    }
    // SPEAKERS: each row on its OUT with its share of the DELAY and REVERB (speakers.hpp), each channel limited
    if (spreads) {
      if (!laned) for (auto &l : lanes) std::fill(l, l + n * 2, 0.f);
      const float *ln[DrumaticRows];for (int k = 0; k < DrumaticRows; ++k) ln[k] = lanes[k];
      SpeakerTracks::Block b;
      b.frames = n;b.tracks = DrumaticRows;b.lane = ln;b.gain = laneGain;b.dry = compGain;b.delay = laned ? dRet : nullptr;b.reverb = laned ? rRet : nullptr;
      b.delaySent = m.sentD;b.reverbSent = m.sentR;b.out = outs.data();b.delayTail = granolaDelayTail(x);b.reverbTail = granolaReverbTail(x);
      m.spread.mix(b, chans + at * SpeakerChannels, present);
      if (!laned) for (int f = 0; f < n; ++f) { chans[(at + f) * SpeakerChannels] += o[f * 2];chans[(at + f) * SpeakerChannels + 1] += o[f * 2 + 1]; }   // (a network giving no lanes: its mix on 1-2)
    }
  }
  return spreads;
}
} // namespace amalthea
