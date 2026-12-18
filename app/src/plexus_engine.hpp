#pragma once
// PLEXUS's engine (docs/PLEXUS.md): one looper. The memory is circular, 760 seconds of 16-bit stereo, written once and never in
// place: a function that records writes fresh memory and the loop's map is pointed at it, so every earlier loop is still
// there for UNDO and SCROLL until the writing comes round to it. Audio thread, except where said.
#include "plexus.hpp"
#include <atomic>
#include <cmath>
#include <cstdlib>
#include <memory>
#include <vector>
namespace amalthea {

constexpr int PlexusSegs = 512;
// A loop: which memory each stretch of it plays.
struct PlexusMap {
  struct Seg { int64_t phase, addr; };
  int64_t len = 0;
  int n = 0;
  std::array<Seg, PlexusSegs> seg;
  void clear() { len = 0; n = 0; }
  void whole(int64_t addr, int64_t frames) { len = frames; n = frames > 0 ? 1 : 0; seg[0] = {0, addr}; }
  void take(const PlexusMap &o);
  bool add(int64_t phase, int64_t addr);            // the next stretch (joined to the last where it simply goes on)
  bool addFrom(const PlexusMap &o, int64_t from, int64_t frames, int64_t phase);   // a stretch of another loop, round its end
  int find(int64_t phase, int hint) const;
  int64_t at(int64_t phase, int &hint) const { hint = find(phase, hint); return seg[size_t(hint)].addr + (phase - seg[size_t(hint)].phase); }
  int64_t oldest() const;
};

class PlexusEngine {
 public:
  static constexpr int64_t Memory = int64_t(1) << 25;   // frames (a loop of the longest, twice, and then some: TidyAge)
  static constexpr int Fade = 256, Levels = 127;
  PlexusEngine();                                        // (allocates: off the audio thread)
  void setup(const PlexusSetup &);
  void press(int sw);
  void release(int sw);
  // A press that counts from a moment ago: mark() at the moment, and RECORD begins there (it had to wait to be known for
  // a tap: A held is AUTO). AUTO's own hands need no switch: a function begun and ended by its name. late: frames ago.
  void mark() { markAt = clock; }
  void pressLate(int sw);
  void act(int func, int when, int64_t late);
  void stop(int func, int64_t late);
  // The player's hands while AUTO plays (switch -2): a function by its printed name, whatever the Game has put on the
  // switches. It comes before AUTO's (switch -1), which can neither end it nor begin anything over it.
  void hand(int func, bool late);
  void handUp(int func);
  void shake();                                          // AUTO's function dropped at once: what it was recording is not kept
  int playerFunc() const { return fn != PfNone && fnSwitch != -1 ? fn : dub && dubSwitch != -1 ? int(PfOverdub) : next.func != PfNone && next.sw != -1 ? next.func : int(PfNone); }
  void fxSet(int sw, bool on) { if (sw >= 0 && sw < PlexusSwitches) fxPress(sw, on); }
  void scroll(int steps);                                // plus: back towards now; minus: into the past
  void scrollApply();
  void setTakePan(float pan, bool fresh);                // the take SCROLL stands on; fresh: only if it has had no place yet
  void play(bool on);
  void undo();
  void reset();
  void scene(const PlexusScene &);                       // its switches, modes and loop (the setup comes apart)
  bool load(const PlexusLoop *);                         // in place of the loop playing; it must live until loading() is false
  bool loading() const { return job.what == Job::Load; }
  // in: stereo, what is recorded and monitored. out: the pedal's output; loopOut (or null): the loop's part of it.
  void process(const float *in, float *out, int frames, float *loopOut = nullptr);
  // A host's bars (PARLIAMENT's, a connected machine's clock): while there is no loop the clocks are its own, so RECORD/B
  // and /Q begin and end on them. at: frames into the bar; slack: how far off it may run. 0: no host.
  void hostClock(int64_t barFrames, int64_t at, int64_t slack);
  int syncPulses(int frames);                            // SYNC OUT: the pulses of the block just played
  void fill(PlexusReport &);
  // Reading the loop out (a snapshot, a session): ask, and once ready copy it on the main thread.
  void capture() { wantCapture.store(true, std::memory_order_release); }
  bool captured() const { return haveCapture.load(std::memory_order_acquire); }
  void collect(PlexusLoop &);                            // main thread, after captured()
  uint64_t loopId() const { return id; }
  int64_t length() const { return cur.len; }

 private:
  struct Level { int64_t layerFrom = 0, layerNext = 0; PlexusMap map; uint8_t func = 0; int64_t bar = 0, trig = 0, refW = 0, refPh = 0, low = 0; };
  struct Voice { bool old = false, absolute = false; int64_t phase = 0, back = 0, addr = 0; int hint = 0; };
  struct Job { enum What { None, Tidy, Load } what = None; const PlexusLoop *loop = nullptr; int64_t start = 0, len = 0, done = 0, waited = 0; bool play = true; int hint = 0; } job;
  struct Biquad { float b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0; float z[2][2] = {{0, 0}, {0, 0}}; void make(bool high, float hz); float run(float x, int ch); };
  struct FxVoice { double pos = 0, speed = 1; int64_t back = 0; int hint = 0; };

  // PAN moves the stereo image as a whole: its middle goes to the side, all the way, and what differs between left and
  // right stays different, a third as wide at the end. A stereo sound is never folded into one; at the centre nothing is touched.
  struct Pan {
    float ll = 1, lr = 0, rl = 0, rr = 1;               // left from left, left from right, right from left, right from right
    static Pan at(float pan);
    void run(float &l, float &r) const { const float a = l * ll + r * lr, b = l * rl + r * rr; l = a; r = b; }
    bool flat() const { return ll == 1 && lr == 0 && rl == 0 && rr == 1; }
    void towards(const Pan &t, float by) { ll = slew(ll, t.ll, by); lr = slew(lr, t.lr, by); rl = slew(rl, t.rl, by); rr = slew(rr, t.rr, by); }
    static float slew(float v, float t, float by) { return v < t ? std::min(t, v + by) : std::max(t, v - by); }
  };
  // RESAMPLE. Every layer is kept once more by itself, as it came in, in a memory of its own (3 minutes): the loop has
  // them mixed. While something is recorded, heads play one or several of them into the input.
  static constexpr int64_t Stems = int64_t(1) << 23; static constexpr int Layers = 128, Heads = 3;
  struct Layer { int64_t start = 0, n = 0, phase = 0; float peak = 0; };
  struct Head { bool on = false, whole = false; int64_t start = 0, n = 0, left = 0, len = 0; double pos = 0, speed = 1; Pan pan; int hint = 0, wait = 0; };
  const Layer &layerOf(int64_t serial) const { return layer[size_t(serial % Layers)]; }
  bool layerThere(int64_t s) const { return s >= layerFrom && s < layerNext && s >= layerNext - Layers && stemW - layerOf(s).start < Stems - 4096 && layerOf(s).n > 2048 && layerOf(s).peak > .006f; }
  int layerCount() const { int k = 0; for (int64_t s = std::max(layerFrom, layerNext - Layers); s < layerNext; ++s) k += layerThere(s); return k; }
  void keep(float l, float r);                           // a frame of the layer being recorded
  void keepEnd();
  void feedPick(bool start);
  void feedHead(Head &);
  void feed(float &l, float &r);
  uint32_t dice() { luck ^= luck << 13; luck ^= luck >> 17; luck ^= luck << 5; return luck >> 8; }
  struct Edge { int64_t addr = 0; Pan pan; };            // a take kept with its place: all the memory before addr is heard so
  struct Edges { std::array<Edge, 8> e; int n = 0; void run(int64_t addr, float &l, float &r) const { for (int k = 0; k < n; ++k) if (addr < e[size_t(k)].addr) e[size_t(k)].pan.run(l, r); } };
  struct TakePlace { int64_t addr = -1; float pan = 0; };
  const TakePlace *takeAt(int steps) const;
  int64_t takeStep() const { return std::max<int64_t>(1, cur.len / plexusScrollDivOf(set.p.scrollDiv)); }

  int16_t *cell(int64_t addr) const { return mem.get() + 2 * (addr & (Memory - 1)); }
  void read(int64_t addr, float &l, float &r) const { const int16_t *m = cell(addr); l = float(m[0]) * (1.f / 32768); r = float(m[1]) * (1.f / 32768); if (edges.n) edges.run(addr, l, r); }
  // What comes back from the memory unchanged goes in again unchanged, pass after pass; anything else is dithered, so a
  // loop dying away reaches silence and does not stick at the last steps.
  int16_t store(float v) {
    const float q = v * 32768;
    long n = std::lrint(q);
    if (float(n) != q) { noise ^= noise << 13; noise ^= noise >> 17; noise ^= noise << 5; n = std::lrint(q + (float(noise & 0xffff) - float(noise >> 16)) * (1.f / 65536)); }
    return int16_t(n < -32768 ? -32768 : n > 32767 ? 32767 : n);
  }
  void put(int64_t addr, float l, float r) { int16_t *m = cell(addr); m[0] = store(l); m[1] = store(r); }
  int64_t lowest() const { return std::max(validFrom, high - Memory + 4096); }
  int64_t history(int64_t phase, int64_t back) const;    // where that phase was, that many frames ago
  void voice(Voice &, float &l, float &r) const;
  int64_t fxAddr(int64_t phase, int64_t back, int &hint) const;
  void fxRead(FxVoice &, double offset, float &l, float &r) const;
  void swapFade();                                       // the sound playing becomes the old voice: what follows fades in
  void push(int func);
  void dropStale();
  void commit();
  void startRun();
  void settle();                                         // after any change of state: who writes now
  int effective() const;
  bool rewrites(int eff) const { return eff == PfOverdub || eff == PfReplace || eff == PfSubstitute || eff == PfHalfDub || eff == FnTails; }
  float decayNow() const;
  void begin(int func, int when, int sw);
  void finish();
  void finishCycle();
  void abandon();
  void askEnd();
  void service(bool bar, bool quant);
  bool due(int when, bool bar, bool quant) const { return when == PwBar || when == PwBpm ? bar : when == PwQuant ? quant : true; }
  void trigger(bool resetClocks, bool always = false);
  void clocks(int64_t barFrames, int64_t at);
  void nextQuant();
  void setScroll(int steps);
  int scrollMost() const;                                // the steps back the memory still has
  void fxPress(int sw, bool down);
  void fxGo(int sw);
  void fxFade(int frames);
  int64_t fxReach(int64_t barFrames) const;
  void fxSample(float &l, float &r);
  void targets(float &in, float &feed, float &loop, float &dry) const;
  void jobStep(int frames);
  void dropJob();
  void touch();
  void say(const std::string &a, const std::string &b = "");
  bool writing() const { return runOn || cycling; }
  static constexpr int FnTails = 100;

  struct Free { void operator()(int16_t *p) const { std::free(p); } };
  uint32_t noise = 0x9e3779b9u;
  std::unique_ptr<int16_t[], Free> mem;                    // (calloc: a looper that is not used takes no memory)
  int64_t W = 0, high = 0, validFrom = 0;                // the next write, the furthest ever written, the oldest that counts
  int64_t refW = 0, refPh = 0;                           // the last write: its address and phase, each plus one
  PlexusMap cur, old, scratch;
  std::vector<Level> level; int levelFirst = 0, levels = 0;
  int64_t trig = 0, bar = 0, barPos = 0, quantAt = 0; int quantIndex = 0;
  Voice dryVoice, oldVoice; int fade = 0;
  bool halfStep = false; float halfL = 0, halfR = 0;
  // the functions
  int fn = PfNone, fnWhen = PwNow, fnSwitch = -1; bool fnEnding = false, firstLoop = false;
  struct { int func = PfNone, when = PwNow, sw = -1; bool released = false; } next;
  bool dub = false, dubEnding = false; int dubWhen = PwNow, dubSwitch = -1;
  int lastEff = PfNone;
  bool runOn = false; int64_t runPhase = 0, runAddr = 0, runN = 0; int post = 0;   // a stretch being rewritten, not in the map yet
  bool cycling = false; int64_t cycStart = 0, cycFrom = 0, cycN = 0, cycBar = 0;
  int seam = 0; int64_t seamAddr = 0; float seamIn = 0, seamFeed = 0;
  int tail = 0; int64_t tailAddr = 0; Voice tailVoice; float tailFeed = 1;
  float gIn = 0, gFeed = 1, gLoop = 0, gDry = 1;
  bool hosted = false, playing = false, frozen = true; int freezeIn = 0;
  bool decayHeld = false; uint32_t decaySeen = 0;
  int trigHeld = -1, startHeld = -1; bool trigOnce = false, startOnce = false;
  static constexpr int Past = 1 << 16;                   // what was just played in, 1.5 seconds of it
  std::vector<float> past; int64_t clock = 0, markAt = 0, beginLate = 0, endLate = 0;
  // SCROLL
  bool scrolling = false; int scrollSteps = 0, scrollWant = 0; int64_t scrollBack = 0;
  std::unique_ptr<int16_t[], Free> stem; std::vector<Layer> layer; int64_t stemW = 0, layerFrom = 0, layerNext = 0; bool keeping = false; Layer open;
  std::array<Head, Heads> heads{}; int headCount = 0; float heardLimit = 1; bool feeding = false; uint32_t luck = 0x2545f491u;
  Pan layPan, layWant, takeNow, takeWant, seamPan; Edges edges, shotEdges; std::array<TakePlace, 256> places{}; int placeNext = 0; float layAt = 0;
  // the ReadFX
  PlexusFx fx; int fxTop = -1, fxCount = 0; std::array<int8_t, PlexusSwitches + 1> fxList{}; bool fxOnNow = false;
  FxVoice fxNow, fxOld; double fxBase = 0, fxWant = 1; int64_t fxBaseBack = 0; int fxFadeLeft = 0, fxFadeLen = 1; double fxOldOffset = 0;
  double stutT = 0, followT = 0, stutLen = 0, followLen = 0; double lfoT = 0, lfoLen = 1, lfoGain = 0, fxOffset = 0; int lfoStep = 0;
  float fxAmount = 0; int crush = 0; float crushL = 0, crushR = 0;
  // the path to the memory
  Biquad hp, lp; bool filters = false; float limit = 1;
  PlexusSetup set;
  int64_t syncFrames = 0; int syncCount = 0; double syncPhase = 0;
  uint64_t id = 0;
  int flash = 0; int barFlash = 0, quantFlash = 0, trigFlash = 0;
  float inPeak = 0, outPeak = 0;
  uint32_t messages = 0; char message[2][20] = {{0}, {0}};
  std::array<uint8_t, PlexusPicture> picture{}; uint64_t pictureId = ~0ull; int pictureAt = 0;
  std::atomic<bool> wantCapture{false}, haveCapture{false};
  PlexusMap shot; int64_t shotBar = 0, shotTrig = 0; uint64_t shotId = 0;
};
uint64_t plexusNewId();   // a number no loop has had
} // namespace amalthea
