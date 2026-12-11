// CLONE: ATTIC's recreation of Audio Damage Replicant 3 (3.1.1), from our own study of the plug-in
// (~/tools/rep_re/spec/*.md, our words) and its reference implementation (~/tools/rep_re/impl, ours), which matches the
// plug-in bit for bit. One unit in stereo is Replicant itself; CLONE has up to eight (docs/CLONE.md).
//
// A unit is a repeater: its sequencer fires events; an event captures a slice of what the unit hears and repeats it
// through two alternating playheads (envelope, auto-pan), each slice drawing its own effects (ring modulator,
// stutter, Redukt) through the unit's swept filters; the unit's level; then the mode (MIX, DUCK, SEND) and one delay,
// shared, at the end. Every unit draws from one random generator, as every Replicant in a process shares one.
// Units and channels (as HOLE's lines): unit k of the ones on takes the channel pair (2k, 2k + 1) mod C, hears it and
// plays to it; its SPREAD reaches the other channels, left ones from its left, right ones from its right.
#include "attic_internal.hpp"
#include <atomic>
#include <cmath>
#include <cstring>

namespace amalthea {
namespace attic {
namespace {

#if defined(__APPLE__)
extern "C" float __exp10f(float);
inline float exp10f_(float x) { return __exp10f(x); }
#else
inline float exp10f_(float x) { return std::pow(10.0f, x); }
#endif
inline float fmaf_(float a, float b, float c) { return std::fma(a, b, c); }
inline double fma_(double a, double b, double c) { return std::fma(a, b, c); }
inline int toInt(float x) {   // truncating, saturating, NaN -> 0 (the plug-in's conversions)
  if (x != x) return 0;
  if (x >= 2147483648.f) return 2147483647;
  if (x <= -2147483648.f) return -2147483647 - 1;
  return int(x);
}
inline int toIntD(double x) {
  if (x != x) return 0;
  if (x >= 2147483648.0) return 2147483647;
  if (x <= -2147483648.0) return -2147483647 - 1;
  return int(x);
}
inline long toLong(float x) {
  if (x != x) return 0;
  if (x >= 9.2233720e18f) return 0x7fffffffffffffffL;
  if (x <= -9.2233720e18f) return -0x7fffffffffffffffL - 1;
  return long(x);
}
constexpr float kEps = 1.1920929e-07f, kTwoPi = 6.2831855f, kSqrtHalf = 0.70710677f;
constexpr double kPi = 3.141592653589793, kQuarterPi = 0.7853981633974483;
constexpr int Units = 8;
const float kDelayFrac[13] = {0.015625f, 0.03125f, 0.041666668f, 0.0625f, 0.083333336f, 0.09375f,
                              0.125f, 0.16666667f, 0.1875f, 0.25f, 0.33333334f, 0.375f, 0.5f};

// The next instance's random state (tools set it to match the plug-in; else each instance its own).
std::atomic<uint64_t> nextSeed{0x9E3779B97F4Aull};

// ---- smoothers (JUCE's SmoothedValue: linear, multiplicative)
struct Lin {
  float cur = 0, target = 0, step = 0;
  int countdown = 1, len = 0;
  void set(float v) {
    if (std::fabs(v - target) < kEps) return;
    if (len < 1) { cur = v; target = v; countdown = 1; return; }
    target = v; countdown = len; step = (v - cur) / float(len);
  }
  float next() {
    if (countdown <= 0) return target;
    if (--countdown == 0) cur = target; else cur = step + cur;
    return cur;
  }
};
struct Mul {
  float cur = 1, target = 1, step = 1;
  int countdown = 1, len = 0;
  void set(float v) {
    if (std::fabs(v - target) < kEps) return;
    if (len < 1) { cur = v; target = v; countdown = 1; return; }
    target = v; countdown = len;
    step = std::exp((std::log(std::fabs(v)) - std::log(std::fabs(cur))) / float(len));
  }
  float next() {
    if (countdown <= 0) return target;
    if (--countdown == 0) cur = target; else cur = step * cur;
    return cur;
  }
};
// ---- the state-variable filter (JUCE's TPT), states for up to eight channels
struct SVF {
  float g = 0, h = 0, R2 = 0, s1[MaxChannels] = {}, s2[MaxChannels] = {};
  float cutoff = 1000, res = 0.70710677f;
  double sr = 44100;
  int type = 0;   // 0 LP, 2 HP
  void update() {
    g = float(std::tan(double(cutoff) * kPi / sr));
    R2 = 1.0f / res;
    h = float(1.0 / (double(R2 * g) + 1.0 + double(g * g)));
  }
  void reset() { for (int c = 0; c < MaxChannels; ++c) s1[c] = s2[c] = 0; }
  float tick(int c, float x) {
    const float t = fmaf_(-s1[c], g + R2, x) - s2[c];
    const float hp = h * t;
    const float bp = fmaf_(hp, g, s1[c]);
    s1[c] = fmaf_(hp, g, bp);
    const float lp = fmaf_(bp, g, s2[c]);
    s2[c] = fmaf_(bp, g, lp);
    return type == 2 ? hp : lp;
  }
};
// ---- the delay's colour: two 200-point tables (lerped), over [0, 0.5] and [0.5, 1]
struct Curve {
  float mn, mx, scaler, offset, t[201];
  Curve(float a, float b, bool hp) : mn(a), mx(b) {
    scaler = 199.0f / (b - a); offset = -(a * scaler);
    for (int i = 0; i < 200; ++i) {
      float x = a + ((b - a) * float(i)) / 199.0f;
      x = std::min(std::max(x, a), b);
      t[i] = hp ? std::exp2((fmaf_(x, 2.f, -1.f) * 5.2983174f) / 0.6931472f) * 10.f
                : std::exp2(((x + x) * 4.4998097f) / 0.6931472f) * 200.f;
    }
    t[200] = t[199];
  }
  float operator()(float x) const {
    float c = (mx < x) ? mx : x;
    c = (mn > c) ? mn : c;
    const float idx = fmaf_(scaler, c, offset);
    const unsigned i = unsigned(idx);
    const float f = idx - float(i);
    return fmaf_(f, t[i + 1] - t[i], t[i]);
  }
};
const Curve &lpfCurve() { static const Curve c(0.f, 0.5f, false); return c; }
const Curve &hpfCurve() { static const Curve c(0.5f, 1.f, true); return c; }
float sat(float v) {   // the delay loop's soft clip
  const float s = v >= 0.f ? 1.f : -1.f, a = std::fabs(v);
  if (a < 1.0f - 0.1f) return a * s;
  if (a > 0.1f + 1.0f) return s;
  const float p = fmaf_(a * -2.5f, a, a * 5.5f);
  return s * (-2.025f + p);
}

// ---- the stutter: a period recorded, then replayed at a rate moving by its pitch, its duty sounding
struct Stutter {
  std::vector<float> buf;
  float ms = 48.f;
  long idx = 0; float frac = 0, rate = 0, rateChange = 0;
  long period = 0, lead = 0, countdown = 0, playLen = 0, counter = 0;
  float duty = 0;
  bool on = false;
  void commence(long p) {
    counter = 0; idx = 0; frac = 0;
    period = p;
    const long half = (p < 0 ? p + 1 : p) >> 1;
    const long m = toLong(ms * 10.0f);
    lead = half < m ? half : m;
    countdown = lead + p;
    on = true;
  }
  float process(float x) {
    if (!on) return x;
    if (countdown >= 1) {
      if (idx >= 0 && idx < long(buf.size())) buf[size_t(idx)] = x;
      ++idx;
      if (--countdown == 0) { idx = 0; rate = 1.0f; playLen = toLong(duty * float(period)); counter = 0; }
      return x;
    }
    float out;
    float f = frac;
    if (idx < playLen) {
      const float a = (idx >= 0 && idx < long(buf.size())) ? buf[size_t(idx)] : 0.f;
      const float b = (idx + 1 >= 0 && idx + 1 < long(buf.size())) ? buf[size_t(idx + 1)] : 0.f;
      out = fmaf_(a, 1.0f - f, (f * b) * 0.825f);
    } else out = 0.f;
    f = rate + f;
    if (f > 1.0f) { do { ++idx; f = f + -1.0f; } while (f > 1.0f); }
    frac = f;
    if (++counter >= period) {
      counter = 0; idx = 0; frac = 0;
      rate = rate + rateChange;
      if (rate < 0.01f) rate = 0.01f;
    }
    return out;
  }
};

struct Ids {
  int active, pan, gain, spread, size, sizeMode, sizeRandom, repeats, repeatsRandom, dirRandom, panSpeed, divisions,
      selected, seqRandom, step1;
  int level, mode, tempo, stutter, delay, redukt, ringmod, attack, hold, release, decay, ignoreTrigger, dirScatter,
      panWidth, panWrap, stutterLength, stutterPitch, stutterDivision, delayTime, delayColor, delayFeedback, delayLevel,
      reduktRate, reduktBits, lpFreq, lpRes, hpFreq, hpRes, filterStatic, ringFreq, ringAmount;
  Ids() {
    const auto &d = atticKind(AkClone);
    auto s = [&](const char *id) { return atticSlot(d, atticParamIndex(d, id), 0); };
    active = s("active_"); pan = s("pan_"); gain = s("gain_"); spread = s("spread_"); size = s("size_");
    sizeMode = s("size_mode_"); sizeRandom = s("size_random_"); repeats = s("repeats_"); repeatsRandom = s("repeats_random_");
    dirRandom = s("dir_random_"); panSpeed = s("pan_speed_"); divisions = s("divisions_"); selected = s("selected_");
    seqRandom = s("seq_random_"); step1 = s("step1_");
    level = s("level"); mode = s("mode"); tempo = s("tempo"); stutter = s("stutter_chance"); delay = s("delay_chance");
    redukt = s("redukt_chance"); ringmod = s("ring_chance"); attack = s("attack"); hold = s("hold"); release = s("release");
    decay = s("repeat_decay"); ignoreTrigger = s("ignore_trigger"); dirScatter = s("dir_scatter"); panWidth = s("pan_width");
    panWrap = s("pan_wrap"); stutterLength = s("stutter_length"); stutterPitch = s("stutter_pitch");
    stutterDivision = s("stutter_division"); delayTime = s("delay_time"); delayColor = s("delay_color");
    delayFeedback = s("delay_feedback"); delayLevel = s("delay_level"); reduktRate = s("redukt_rate");
    reduktBits = s("redukt_bits"); lpFreq = s("lp_freq"); lpRes = s("lp_res"); hpFreq = s("hp_freq"); hpRes = s("hp_res");
    filterStatic = s("filter_static"); ringFreq = s("ring_freq"); ringAmount = s("ring_amount");
  }
  int unit(int slot0, int u) const { return slot0 + u; }
  int step(int k, int u) const { return step1 + k * Units + u; }
};
const Ids &ids() { static const Ids i; return i; }

// The shared settings every unit reads (the globals' handlers).
struct Shared {
  float attack = 0, hold = 1, release = 0, width = 1, decay = 1;
  bool bounce = false, dirScatter = true, ignoreTrig = false, sweep = true;
  float pStutter = 0, pDelay = 0, pRedukt = 0, pRing = 0;
  float duty = 0, rateChange = 0, stutDiv = 0.5f;
  float ringAmt = 1, ringInc[2] = {0, 0};
  double redStep = 1;
  int redLevels = 65536;
  float redInv = 1.f / 65536;
  float lpParam = 18000, hpParam = 10, lpRes = 0.7f, hpRes = 0.7f;
};

// ---- a repeater
struct Voice {
  struct Head {
    int state = 0;
    double env = 0, inc = 1;
    int len = 1, count = 0;
    float posBase = 0, pos = 0, speedBase = 0, speed = 0;
    float gL = kSqrtHalf, gR = kSqrtHalf;
    int readIdx = 0, remaining = 0;
    bool reverse = false;
    float gain = 1;
  };
  std::vector<float> bufL, bufR;
  int bufLen = 0;
  bool ready = false;
  // the sequencer
  int divs = 16, lastStep = -1;
  float sel = 0, rnd = 0;
  bool trig[16] = {};
  // the repeater
  int writeIdx = 0;
  Head ph[2];
  int cur = 0;
  int rampLen = 48, rampCount = 0, rampStart = 0;
  float rampStep = 0, writeGain = 0;
  double loopFrac = 0.0625, sizeMult = 1;
  int loopLen = 0, capLen = 0, count = 0, repeats = 0, repeatK = 0;
  float cumGain = 1;
  bool active = false, repeating = false, capturing = false;
  float sizeNorm = 0, sizeRand = 0, repNorm = 0, repRand = 0, dirProb = 0;
  bool revInit = false;
  bool fxRedukt = false, fxRing = false, fxStutter = false, fxDelay = false, fxActive = false;
  // its effects
  float ringPh[2] = {0.f, 1.f}, dcX[2] = {}, dcY[2] = {};
  Stutter stut[2];
  double redPhase = 0;
  float redSum[2] = {}, redHeld[2] = {};
  int redCount = 0;
  SVF evLP, evHP;
  Mul lpSm, hpSm, lpSweep, hpSweep;
  Lin level;
  // where it plays
  int a = 0, b = 1;
  float pan = 0, panSpeed = 0;
  bool first = true;
  // the last values delivered (a change is handled once, as the plug-in's change handler)
  float last[32];
};

class CloneModule final : public Module {
public:
  void prepare(double rate, int channels) override {
    sr = rate;
    C = std::clamp(channels, 1, MaxChannels);
    uint64_t s = nextSeed.load();
    rnd = s & 0xffffffffffffULL;
    nextSeed.store((s * 0x5DEECE66DULL + 0x9E3779B97F4A7C15ULL) & 0xffffffffffffULL);
    for (int u = 0; u < Units; ++u) prepareVoice(v[u]);
    // the delay: up to half a bar at the slowest tempo
    dlTotal = std::max(toIntD(sr * 4.0), 2) + 2;
    for (int c = 0; c < C; ++c) { dl[c].assign(size_t(dlTotal), 0.f); dlWrite[c] = dlRead[c] = 0; dOut[c] = 0; }
    dlDelay = 0; dlInt = 0; dlFrac = 0;
    const int l5 = int(std::floor(sr * 0.005));
    dsamps.len = l5; fb.len = l5; dlevel.len = l5; gLevel.len = l5;
    xfLen = int(std::floor(sr * 0.01)); xf.len = xfLen;
    waitLen = toIntD(sr * 0.005 + sr * 0.005);
    dLP.type = 0; dHP.type = 2; dLP.res = 0.70710677f; dHP.res = 0.707f;
    dLP.sr = dHP.sr = sr; dLP.reset(); dHP.reset();
    duck.len = int(std::floor(sr * 0.003)); duck.cur = duck.target = 1.f; duck.countdown = 1;
    invSr = 1.0f / float(sr);
    pos = 0;
    first = true;
  }
  // The repeaters' memory: the units on now (a unit switched on later rebuilds the module: atticSameShape).
  void configure(const AtticProcessor &p) override {
    const auto &d = atticKind(AkClone);
    const int act = atticParamIndex(d, "active_");
    for (int u = 0; u < Units; ++u) {
      Voice &x = v[u];
      const bool on = p.v[size_t(atticSlot(d, act, u))] > 0;
      if (on && !x.ready) {
        x.bufLen = toIntD(sr * 6.0 + 0.5);   // (a slice and its release at the slowest tempo)
        x.bufL.assign(size_t(x.bufLen), 0.f); x.bufR.assign(size_t(x.bufLen), 0.f);
        for (auto &s : x.stut) s.buf.assign(96000, 0.f);
        x.ready = true;
      }
    }
  }
  void reset() override {}

  void block(ParamSource &P, Bus &io) override {
    const Ids &I = ids();
    const int n = io.n;
#if defined(__aarch64__) && defined(__APPLE__)
    const uint64_t fpcr0 = __builtin_arm_rsr64("fpcr");
    __builtin_arm_wsr64("fpcr", fpcr0 | (1ULL << 24));   // denormals flushed, as the plug-in runs
#endif
    deliver(P);
    // ---- the bar: tempo from the host (a PARLIAMENT seat) or CLONE's own; its phase from the samples played
    const double bpm = P.bpm > 0 ? double(P.bpm) : double(std::lround(P.value(I.tempo, 0)));
    const double ppq = double(pos) / sr * bpm / 60.0;
    {
      double ip, ph = std::modf((ppq * 0.25 * double(4L)) / double(4L), &ip);
      while (ph < 0.0) ph += 1.0;
      barPhase = ph;
    }
    const double rate = ((bpm / 60.0) / double(4L)) / sr;
    spb = toIntD(1.0 / rate + 0.5);
    for (auto &x : v) x.loopLen = toIntD(x.loopFrac * double(spb));
    if (spbSeen != spb) { spbSeen = spb; dsamps.set(dFracCur * float(spb)); }
    if (first) { dsamps.cur = dsamps.target; dsamps.countdown = 1; first = false; }
    // the units that run: on, or still sounding
    int run[Units], nr = 0;
    for (int u = 0; u < Units; ++u) {
      Voice &x = v[u];
      if (!x.ready) continue;
      on[u] = P.on(I.unit(I.active, u), u);
      if (on[u] || x.active || x.ph[0].remaining > 0 || x.ph[1].remaining > 0) run[nr++] = u;
    }
    // where each plays: the ones on take channel pairs in turn
    int rank = 0;
    for (int u = 0; u < Units; ++u)
      if (v[u].ready && on[u]) { const int k = rank++; v[u].a = (2 * k) % C; v[u].b = C > 1 ? (2 * k + 1) % C : v[u].a; }
    float reach[Units];
    for (int j = 0; j < nr; ++j) { const int u = run[j]; reach[u] = std::clamp(P.value(I.unit(I.spread, u), u), 0.f, 1.f); }

    for (int i = 0; i < n; ++i) {
      float wet[MaxChannels] = {}, send[MaxChannels] = {};
      bool repeatingAny = false;
      for (int j = 0; j < nr; ++j) {
        const int u = run[j];
        Voice &x = v[u];
        if (on[u]) sequencer(x);
        // what it hears: its pair (and, by its spread, the other channels on its side)
        float inL, inR;
        hear(io, i, x, reach[u], inL, inR);
        float wl, wr;
        repeaterSample(x, inL, inR, wl, wr);
        if (x.fxActive) effects(x, wl, wr);
        const float lev = x.level.next();
        wl = lev * wl; wr = lev * wr;
        const float gl = gLevel.next();
        if (gl != 1.f) { wl *= gl; wr *= gl; }
        repeatingAny = repeatingAny || x.repeating;
        play(x, reach[u], wl, wr, wet);
        if (x.fxDelay) play(x, reach[u], wl, wr, send);
      }
      if (nr == 0) gLevel.next();
      // ---- the mode: MIX, DUCK (the dry away while a unit repeats), SEND
      float dL = 1;
      if (mode == 1) {
        const float t = repeatingAny ? 0.f : 1.f;
        if (std::fabs(t - duck.target) >= kEps) {
          if (duck.len > 0) {
            duck.target = t; duck.countdown = duck.len; duck.step = (t - duck.cur) / float(duck.len);
            if (--duck.countdown == 0) duck.cur = duck.target; else duck.cur = duck.step + duck.cur;
          } else { duck.cur = t; duck.target = t; duck.countdown = 0; }
          dL = duck.cur;
        } else if (duck.countdown >= 1) {
          if (--duck.countdown == 0) duck.cur = duck.target; else duck.cur = duck.step + duck.cur;
          dL = duck.cur;
        } else dL = duck.target;
      }
      float o[MaxChannels];
      for (int c = 0; c < C; ++c) {
        const float in = io.ch[c][i];
        o[c] = mode == 2 ? wet[c] : mode == 1 ? fmaf_(dL, in, wet[c]) : wet[c] + in;
      }
      delay(send, o);
      for (int c = 0; c < C; ++c) io.ch[c][i] = o[c];
      const double ph = rate + barPhase;
      barPhase = (ph > 1.0) ? ph + -1.0 : ph;
    }
    for (int j = 0; j < nr; ++j) {
      Voice &x = v[run[j]];
      x.fxActive = x.repeating || x.capturing || x.ph[0].remaining > 0 || x.ph[1].remaining > 0;
    }
    pos += n;
#if defined(__aarch64__) && defined(__APPLE__)
    __builtin_arm_wsr64("fpcr", fpcr0);
#endif
  }

private:
  double sr = 48000;
  int C = 2;
  uint64_t rnd = 0;
  Voice v[Units];
  bool on[Units] = {};
  Shared sh;
  long long pos = 0;
  double barPhase = 0;
  int spb = 96000, spbSeen = -1, mode = 1;
  bool first = true;
  float invSr = 1.f / 48000;
  float lastG[64];
  bool delivered = false;
  // the delay (a line a channel; one setting)
  std::vector<float> dl[MaxChannels];
  int dlTotal = 4, dlWrite[MaxChannels] = {}, dlRead[MaxChannels] = {}, dlInt = 0;
  float dlDelay = 0, dlFrac = 0, dOut[MaxChannels] = {};
  float dFracCur = 0.015625f, dFracNew = 0.015625f, dFracPend = 0.015625f;
  int waitLen = 480, waitCount = 0, xfLen = 480;
  Lin xf, dsamps, fb, dlevel, gLevel, duck;
  SVF dLP, dHP;
  float colorSeen = -1, color = 0.29f;

  float rand01() {
    const uint64_t x = rnd * 0x5DEECE66DULL + 0xBULL;
    rnd = x & 0xffffffffffffULL;
    const float r = float(uint32_t(x >> 16)) * 2.3283064e-10f;
    const float lim = 0x1.fffffcp-1f;
    return r > lim ? lim : r;
  }

  void prepareVoice(Voice &x) {
    x.rampLen = toIntD(sr * 0.001);
    x.rampStep = 1.0f / float(x.rampLen);
    x.writeIdx = 0; x.count = 0;
    x.level.len = int(std::floor(sr * 0.005)); x.level.cur = x.level.target; x.level.countdown = 1;
    x.evLP.type = 0; x.evHP.type = 2; x.evLP.res = 0.707f; x.evHP.res = 0.707f;
    x.evLP.cutoff = 20000.f; x.evHP.cutoff = 20.f;
    x.evLP.sr = x.evHP.sr = sr; x.evLP.reset(); x.evHP.reset(); x.evLP.update(); x.evHP.update();
    x.lpSm.cur = x.lpSm.target = 1.f; x.lpSm.countdown = 1; x.lpSm.len = 288;   // (the first event glides from 1 Hz)
    x.hpSm.cur = x.hpSm.target = 1.f; x.hpSm.countdown = 1; x.hpSm.len = 288;
    x.lpSweep.cur = x.lpSweep.target = 1.f; x.lpSweep.countdown = 1; x.lpSweep.len = 1;
    x.hpSweep.cur = x.hpSweep.target = 1.f; x.hpSweep.countdown = 1; x.hpSweep.len = 1;
    for (auto &s : x.stut) s.ms = float(sr) * 0.001f;
    x.loopLen = toIntD(x.loopFrac * double(spb));
    x.first = true;
    for (float &l : x.last) l = NAN;
  }

  // ---- the values, handled when they change (Replicant's change handler, per unit for a unit's own)
  void deliver(ParamSource &P) {
    const Ids &I = ids();
    if (!delivered) { for (float &l : lastG) l = NAN; delivered = true; }
    int k = 0;
    auto g = [&](int slot, auto &&apply) {
      const float x = P.value(slot, 0);
      if (!(x == lastG[k])) { lastG[k] = x; apply(x); }
      ++k;
    };
    auto pct = [](float x) { return x * 0.01f; };
    g(I.attack, [&](float x) { sh.attack = x; });
    g(I.hold, [&](float x) { sh.hold = x; });
    g(I.release, [&](float x) { sh.release = x; });
    g(I.decay, [&](float x) { sh.decay = (x < 100.0f) ? exp10f_(x * -0.05f) : 0.f; });
    g(I.ignoreTrigger, [&](float x) { sh.ignoreTrig = x >= 0.5f; });
    g(I.dirScatter, [&](float x) { sh.dirScatter = x >= 0.5f; });
    g(I.panWrap, [&](float x) { sh.bounce = x < 0.5f; });
    g(I.panWidth, [&](float x) { sh.width = pct(x); for (auto &y : v) for (auto &h : y.ph) headPan(h, h.pos); });
    g(I.stutter, [&](float x) { sh.pStutter = pct(x); });
    g(I.delay, [&](float x) { sh.pDelay = pct(x); });
    g(I.redukt, [&](float x) { sh.pRedukt = pct(x); });
    g(I.ringmod, [&](float x) { sh.pRing = pct(x); });
    g(I.stutterLength, [&](float x) { sh.duty = pct(x); for (auto &y : v) for (auto &s : y.stut) s.duty = sh.duty; });
    g(I.stutterPitch, [&](float x) { sh.rateChange = (x * 0.02f) / 6.0f; for (auto &y : v) for (auto &s : y.stut) s.rateChange = sh.rateChange; });
    g(I.stutterDivision, [&](float x) { sh.stutDiv = 1.0f / std::exp2(7.0f - float(int(std::lround(x)))); });
    g(I.delayTime, [&](float x) {
      const unsigned t = unsigned(std::lround(x));
      dFracNew = t < 13 ? kDelayFrac[t] : 0.f;
      if (first) { dFracCur = dFracPend = dFracNew; spbSeen = -1; }   // (the plug-in loses a time set before playing; not here)
      else waitCount = waitLen;
    });
    g(I.delayColor, [&](float x) { color = x; });
    g(I.delayFeedback, [&](float x) { fb.set(feedbackGain(x)); if (first) { fb.cur = fb.target; fb.countdown = 1; } });
    g(I.delayLevel, [&](float x) { dlevel.set(feedbackGain(x)); if (first) { dlevel.cur = dlevel.target; dlevel.countdown = 1; } });
    g(I.reduktRate, [&](float x) {
      const double s = double(x) / sr, c = s > 1.0 ? 1.0 : s;
      sh.redStep = (s < 5.208333333333333e-06) ? 5.208333333333333e-06 : c;
      for (auto &y : v) { y.redPhase = 0; y.redCount = 0; }
    });
    g(I.reduktBits, [&](float x) {
      const float e = std::exp2(x);
      sh.redLevels = toInt(e + 0.5f);
      sh.redInv = 1.0f / float(toInt(e + 0.5f));
    });
    g(I.lpFreq, [&](float x) { sh.lpParam = x; for (auto &y : v) y.lpSm.set(x); });
    g(I.hpFreq, [&](float x) { sh.hpParam = x; for (auto &y : v) y.hpSm.set(x); });
    g(I.lpRes, [&](float x) { sh.lpRes = fmaf_(x, 9.3f, 0.7f); for (auto &y : v) { y.evLP.res = sh.lpRes; y.evLP.update(); } });
    g(I.hpRes, [&](float x) { sh.hpRes = fmaf_(x, 9.3f, 0.7f); for (auto &y : v) { y.evHP.res = sh.hpRes; y.evHP.update(); } });
    g(I.filterStatic, [&](float x) { sh.sweep = x < 0.5f; });
    g(I.ringFreq, [&](float x) {   // (the plug-in: at or above the control's middle, the carrier a tenth)
      const float mid = 447.21359f;
      const float f = x < mid ? x : x / 10.0f;
      sh.ringInc[0] = (f * kTwoPi) * invSr;
      sh.ringInc[1] = sh.ringInc[0] * 1.01f;
    });
    g(I.ringAmount, [&](float x) { sh.ringAmt = pct(x); });
    g(I.mode, [&](float x) { mode = std::clamp(int(std::lround(x)), 0, 2); });
    g(I.level, [&](float x) { gLevel.set(x > -40.0f ? exp10f_(x * 0.05f) : 0.f); if (first) { gLevel.cur = gLevel.target; gLevel.countdown = 1; } });
    // the units' own
    for (int u = 0; u < Units; ++u) {
      Voice &x = v[u];
      if (!x.ready) continue;
      int q = 0;
      auto w = [&](int slot, auto &&apply) {
        const float y = P.value(slot, u);
        if (!(y == x.last[q])) { x.last[q] = y; apply(y); }
        ++q;
      };
      w(I.unit(I.size, u), [&](float y) { x.sizeNorm = float(std::lround(y)) / 7.0f; });
      w(I.unit(I.sizeRandom, u), [&](float y) { x.sizeRand = y * 0.01f; });
      w(I.unit(I.repeats, u), [&](float y) { x.repNorm = float(std::lround(y)) / 15.0f; });
      w(I.unit(I.repeatsRandom, u), [&](float y) { x.repRand = y * 0.01f; });
      w(I.unit(I.dirRandom, u), [&](float y) { x.dirProb = y * 0.01f; });
      w(I.unit(I.sizeMode, u), [&](float y) { const int k = int(std::lround(y)); x.sizeMult = (k == 1) ? 1.5 : (k == 0 ? 1.0 : 1.0 / (double(k) + 1.0)); });
      w(I.unit(I.pan, u), [&](float y) { for (auto &h : x.ph) { h.posBase = y; h.pos = y; headPan(h, y); } });
      w(I.unit(I.panSpeed, u), [&](float y) { for (auto &h : x.ph) { h.speedBase = y + y; h.speed = y + y; } });
      w(I.unit(I.gain, u), [&](float y) { x.level.set(y > -40.0f ? exp10f_(y * 0.05f) : 0.f); if (x.first) { x.level.cur = x.level.target; x.level.countdown = 1; } });
      w(I.unit(I.divisions, u), [&](float y) { x.divs = std::clamp(int(std::lround(y)), 3, 16); });
      w(I.unit(I.selected, u), [&](float y) { x.sel = y * 0.01f; });
      w(I.unit(I.seqRandom, u), [&](float y) { x.rnd = y * 0.01f; });
      for (int s = 0; s < 16; ++s) x.trig[s] = P.value(I.step(s, u), u) >= 0.5f;
      x.first = false;
    }
  }
  static float feedbackGain(float v) {   // Delay Feedback / Level: 10^(-2 (1 - v)^2), off below -39.9 dB
    const float x = v * 0.01f + -1.0f, db = (x * x) * -40.0f;
    return db > -39.9f ? exp10f_(db * 0.05f) : 0.f;
  }
  void headPan(Voice::Head &h, float p) const {
    const float a = float(double(p) * kQuarterPi * double(sh.width));
    const float s = std::sin(a), c = std::cos(a);
    h.gL = (c - s) * kSqrtHalf;
    h.gR = (c + s) * kSqrtHalf;
  }

  // ---- channels: a unit hears its pair (its spread: the other channels on each side too) and plays to it
  void hear(const Bus &io, int i, const Voice &x, float reach, float &l, float &r) const {
    if (C <= 2 || reach <= 0) { l = io.ch[x.a][i]; r = io.ch[x.b][i]; return; }
    float sl = io.ch[x.a][i], sr2 = io.ch[x.b][i], wl = 1, wr = 1;
    for (int c = 0; c < C; ++c) {
      if (c == x.a || c == x.b) continue;
      if (c & 1) { sr2 += reach * io.ch[c][i]; wr += reach; } else { sl += reach * io.ch[c][i]; wl += reach; }
    }
    l = sl / wl; r = sr2 / wr;
  }
  void play(const Voice &x, float reach, float l, float r, float *to) const {
    to[x.a] += l;
    if (x.b != x.a) to[x.b] += r;
    if (C <= 2 || reach <= 0) return;
    for (int c = 0; c < C; ++c) if (c != x.a && c != x.b) to[c] += reach * ((c & 1) ? r : l);
  }

  // ---- the sequencer: a step changing fires (lit: SELECTED, else RANDOM; unlit: RANDOM)
  void sequencer(Voice &x) {
    const int d = x.divs;
    const int st = toIntD(barPhase * double(d));
    const int hi = d - 1;
    int s = (hi < st) ? hi : st;
    s = (st < 0) ? 0 : s;
    if (s == x.lastStep) return;
    x.lastStep = s;
    bool fire;
    if (s != -1 && x.trig[s]) {
      const float r = rand01();
      if (x.sel < r) { const float r2 = rand01(); fire = !(x.rnd < r2); }
      else fire = true;
    } else {
      const float r = rand01();
      fire = !(x.rnd < r);
    }
    if (fire && !(sh.ignoreTrig && x.active)) startEvent(x);
  }
  void drawFx(Voice &x) {
    const float r1 = rand01(), r2 = rand01(), r3 = rand01(), r4 = rand01();
    x.fxRedukt = r1 < sh.pRedukt;
    x.fxRing = r2 < sh.pRing;
    x.fxStutter = r4 < sh.pStutter;
    x.fxDelay = r3 < sh.pDelay;
  }
  void headStart(Voice::Head &h, int capLen, bool rev, float gain) {
    h.readIdx = rev ? capLen - 1 : 0;
    h.remaining = capLen;
    h.reverse = rev;
    h.state = 1;
    h.len = capLen;
    int a = toInt(sh.attack * float(capLen) * sh.hold);
    if (a < 2) a = 1;
    h.count = a;
    h.inc = 1.0 / double(a);
    h.env = 0;
    h.pos = h.posBase;
    h.speed = h.speedBase;
    headPan(h, h.posBase);
    h.gain = gain;
  }
  void startEvent(Voice &x) {
    x.active = true; x.repeating = false;
    x.writeIdx = 0; x.count = 0;
    {
      const float r = rand01();
      float t = fmaf_(x.repRand, fmaf_(r, 2.f, -1.f), x.repNorm);
      t = t > 1.f ? 1.f : t; t = t < 0.f ? 0.f : t;
      x.repeats = toIntD(fma_(double(t), 15.0, (1.0 - double(t)) * 0.0));
    }
    x.repeatK = 0; x.capturing = true; x.cumGain = 1.f;
    {
      const float r = rand01();
      float t = fmaf_(x.sizeRand, fmaf_(r, 2.f, -1.f), x.sizeNorm);
      t = t > 1.f ? 1.f : t; t = t < 0.f ? 0.f : t;
      const float k = fmaf_(t, 0.f, (1.f - t) * 7.f) + 0.5f;
      double m = x.sizeMult * std::exp2(-double(toInt(k)));
      m = m > 1.0 ? 1.0 : m; m = m < 0.0 ? 0.0 : m;
      x.loopFrac = m;
      x.loopLen = toIntD(m * double(spb));
    }
    x.capLen = std::min(toInt((sh.hold + sh.release) * float(x.loopLen)), x.bufLen);
    { const float r = rand01(); x.revInit = x.dirProb > r; }
    headStart(x.ph[0], x.capLen, x.revInit, 1.f);
    headStart(x.ph[1], x.capLen, x.revInit, x.cumGain);
    x.writeGain = 0.f;
    x.rampCount = x.rampLen;
    x.rampStart = std::max(0, x.capLen - x.rampLen);
    drawFx(x);
    resetFilters(x);
    const long p = toLong(sh.stutDiv * float(x.loopLen));
    x.stut[0].commence(p);
    x.stut[1].commence(p);
    x.fxActive = true;
  }
  void resetFilters(Voice &x) {
    if (sh.sweep) {   // over the whole event: the low-pass from 18 kHz, the high-pass from 10 Hz
      x.lpSweep.cur = x.lpSweep.target = 18000.f; x.lpSweep.countdown = 1;
      x.hpSweep.cur = x.hpSweep.target = 10.f; x.hpSweep.countdown = 1;
      const int len = x.loopLen + x.loopLen * x.repeats;
      x.lpSweep.len = len; x.hpSweep.len = len;
      x.lpSweep.set(sh.lpParam);
      x.hpSweep.set(sh.hpParam);
    } else {
      x.lpSweep.cur = x.lpSweep.target = sh.lpParam; x.lpSweep.countdown = 1; x.lpSweep.len = 1;
      x.hpSweep.cur = x.hpSweep.target = sh.hpParam; x.hpSweep.countdown = 1; x.hpSweep.len = 1;
    }
  }
  void headRun(Voice &x, Voice::Head &h, float &l, float &r) {
    if (h.remaining - 1 < 0) return;
    h.remaining -= 1;
    if (h.state == 3) {
      h.env = h.env - h.inc;
      if (!(h.env > 0.0)) { h.state = 0; h.env = 0; }
    } else if (h.state == 2) {
      if (--h.count <= 0) {
        h.state = 3;
        int c = toInt(sh.release * float(h.len));
        if (c < 2) c = 1;
        h.count = c;
        h.inc = 1.0 / double(c);
      }
    } else if (h.state == 1) {
      h.env = h.inc + h.env;
      if (h.env >= 1.0) { h.state = 2; h.count = toInt(sh.hold * ((1.0f - sh.attack) * float(h.len))); h.env = 1.0; }
    }
    const float e = float(h.env);
    const int i = h.readIdx;
    l = fmaf_(x.bufL[size_t(i)], e, l);
    r = fmaf_(x.bufR[size_t(i)], e, r);
    if (h.reverse) { h.readIdx = i - 1; if (i <= 0) h.readIdx = x.bufLen + (i - 1); }
    else h.readIdx = (i + 1) % x.bufLen;
    l = h.gL * l; r = h.gR * r;
    l = h.gain * l; r = h.gain * r;
  }
  void repeaterSample(Voice &x, float inL, float inR, float &outL, float &outR) {
    outL = 0.f; outR = 0.f;
    if (!x.active) x.fxRedukt = x.fxRing = x.fxStutter = x.fxDelay = false;
    else {
      bool done;
      if (x.capturing) {   // (every other capture polarity-inverted: the plug-in's ramp keeps its sign)
        const int w = x.writeIdx;
        x.bufL[size_t(w)] = x.writeGain * inL;
        x.bufR[size_t(w)] = x.writeGain * inR;
        if (x.rampCount != 0) { --x.rampCount; x.writeGain = x.rampStep + x.writeGain; }
        x.writeIdx = (w + 1) % x.bufLen;
        ++x.count;
        if (x.count == x.capLen) { x.capturing = false; x.repeating = x.repeats > 0; done = true; }
        else if (x.count == x.rampStart) { done = false; x.rampStep = -x.rampStep; x.rampCount = x.rampLen; }
        else done = false;
      } else {
        ++x.count;
        if (x.count == x.capLen) { x.capturing = false; x.repeating = x.repeats > 0; }
        done = true;
      }
      const int ll = x.loopLen;
      const int q = ll != 0 ? x.count / ll : 0;
      if (x.count - q * ll == 0) {
        const int k = x.repeatK++;
        if (k < x.repeats) {
          x.repeating = true;
          x.cumGain = sh.decay * x.cumGain;
          drawFx(x);
          const int old = x.cur;
          x.cur ^= 1;
          bool rev;
          if (sh.dirScatter) { const float r = rand01(); rev = r < x.dirProb; }
          else rev = x.revInit;
          Voice::Head &h = x.ph[x.cur];
          headStart(h, x.capLen, rev, x.cumGain);
          if (k >= 0) {   // the pan carried on from the last repeat by its speed (wrapping or bouncing)
            const Voice::Head &o = x.ph[old];
            h.posBase = o.posBase; h.pos = o.pos; h.speedBase = o.speedBase; h.speed = o.speed;
            h.gL = o.gL; h.gR = o.gR;
            const float sp = h.speed, p = sp + h.pos;
            h.pos = p;
            if (p < -1.0f) { if (!sh.bounce) h.pos = 1.0f; else { h.pos = -2.0f - p; h.speed = -sp; } }
            else if (p > 1.0f) { if (!sh.bounce) h.pos = -1.0f; else { h.pos = 2.0f - p; h.speed = -sp; } }
            headPan(h, h.pos);
          }
          x.active = true;
        } else {
          x.repeating = false;
          if (done) { x.active = false; x.fxRedukt = x.fxRing = x.fxStutter = x.fxDelay = false; }
          else x.active = true;
        }
      }
    }
    headRun(x, x.ph[0], outL, outR);
    headRun(x, x.ph[1], outL, outR);
  }
  float ringTick(Voice &x, int c, float s0) {
    float p = sh.ringInc[c] + x.ringPh[c];
    const float q = p + -kTwoPi;
    p = (p < kTwoPi) ? p : q;
    x.ringPh[c] = p;
    const float s = std::sin(p);
    const float m = s0 * (s * (s * s));
    const float y = fmaf_(x.dcY[c], 0.995f, m - x.dcX[c]);
    x.dcY[c] = y; x.dcX[c] = m;
    const float a = sh.ringAmt;
    const bool opposite = (!(s0 > 0.f) && y >= 0.f) || (!(s0 < 0.f) && !(y > 0.f));
    if (opposite) return fmaf_(a, y, s0 * (1.0f - a));
    if (a == 1.0f) return y;
    const float t = fmaf_(a, y - s0, s0);
    const bool sel = (a <= 1.0f) != (y > s0);
    const float mx = (t > y) ? t : y, mn = (t < y) ? t : y;
    return sel ? mx : mn;
  }
  void effects(Voice &x, float &wl, float &wr) {
    if (x.fxRing) { wl = ringTick(x, 0, wl); wr = ringTick(x, 1, wr); }
    if (x.fxStutter) { wl = x.stut[0].process(wl); wr = x.stut[1].process(wr); }
    if (x.fxRedukt) {
      const double ph = sh.redStep + x.redPhase;
      x.redPhase = ph;
      float hl, hr, sl, sr2;
      int cnt;
      if (ph >= 1.0) {
        hl = x.redSum[0] / float(x.redCount); hr = x.redSum[1] / float(x.redCount);
        x.redHeld[0] = hl; x.redHeld[1] = hr;
        x.redPhase = ph + -1.0;
        sl = 0; sr2 = 0; cnt = 1;
      } else { sl = x.redSum[0]; sr2 = x.redSum[1]; cnt = x.redCount + 1; hl = x.redHeld[0]; hr = x.redHeld[1]; }
      x.redSum[0] = wl + sl; x.redSum[1] = wr + sr2; x.redCount = cnt;
      const float lv = float(sh.redLevels);
      wl = sh.redInv * float(toInt(fmaf_(hl, lv, 0.5f)));
      wr = sh.redInv * float(toInt(fmaf_(hr, lv, 0.5f)));
    }
    if (sh.sweep) { const float a = x.lpSweep.next(), b = x.hpSweep.next(); x.lpSm.set(a); x.hpSm.set(b); }
    if (x.lpSm.countdown >= 1) { x.evLP.cutoff = x.lpSm.next(); x.evLP.update(); }
    if (x.hpSm.countdown >= 1) { x.evHP.cutoff = x.hpSm.next(); x.evHP.update(); }
    wl = x.evLP.tick(0, x.evHP.tick(0, wl));
    wr = x.evLP.tick(1, x.evHP.tick(1, wr));
  }

  // ---- the delay at the end: the slices sent to it, tempo-synced, coloured, soft-clipped; a new time crossfades
  void setDelay(float d) {
    const float upper = float(dlTotal - 2);
    float c = (d > upper) ? upper : d;
    c = (d < 0.f) ? 0.f : c;
    dlDelay = c;
    dlInt = int(std::floor(c));
    dlFrac = c - float(toInt(std::floor(c)));
  }
  float tap(int c, float &frac) const {
    int i1 = dlInt + dlRead[c], i2 = i1 + 1;
    if (i2 >= dlTotal) { i1 %= dlTotal; i2 %= dlTotal; }
    const float a1 = dl[c][size_t(i1)], a2 = dl[c][size_t(i2)];
    return fmaf_(frac, a2 - a1, a1);
  }
  void colourUpdate() {
    if (color == colorSeen) return;
    colorSeen = color;
    if (color < 0.5f) { dHP.cutoff = 10.f; dHP.update(); dLP.cutoff = lpfCurve()(color); dLP.update(); }
    else { dLP.cutoff = 18000.f; dLP.update(); dHP.cutoff = hpfCurve()(color); dHP.update(); }
  }
  void delay(const float *send, float *o) {
    const int xfc0 = xf.countdown;
    colourUpdate();
    const float g = fb.next(), d = dsamps.next();
    for (int c = 0; c < C; ++c) {
      dl[c][size_t(dlWrite[c])] = sat(fmaf_(g, dOut[c], send[c]));
      dlWrite[c] = (dlWrite[c] + dlTotal - 1) % dlTotal;
    }
    float out[MaxChannels];
    if (xfc0 <= 0) {
      for (int c = 0; c < C; ++c) {
        if (d >= 0.f) setDelay(d);
        float fr = dlFrac;
        out[c] = tap(c, fr);
        dlRead[c] = (dlRead[c] + dlTotal - 1) % dlTotal;
      }
      if (waitCount != 0 && --waitCount == 0 && dFracNew != dFracCur) {
        dFracPend = dFracNew;
        xf.cur = 0.f;
        if (xfLen > 0) { xf.target = 1.f; xf.countdown = xfLen; xf.step = 1.0f / float(xfLen); }
        else { xf.cur = 1.f; xf.target = 1.f; xf.countdown = 1; }
      }
    } else {
      const float x = xf.next(), om = 1.0f - x;
      const float dn = dFracPend * float(spbSeen);
      for (int c = 0; c < C; ++c) {
        if (d >= 0.f) setDelay(d);
        float fo = dlFrac;
        const float old = tap(c, fo);
        if (dn >= 0.f) setDelay(dn);
        float fnw = dlFrac;
        const float nw = tap(c, fnw);
        dlRead[c] = (dlRead[c] + dlTotal - 1) % dlTotal;
        out[c] = fmaf_(nw, x, old * om);
      }
      if (xf.countdown <= 0) { dFracCur = dFracPend; dsamps.set(dFracPend * float(spbSeen)); }
    }
    const float lv = dlevel.next();
    for (int c = 0; c < C; ++c) {
      dOut[c] = dLP.tick(c, dHP.tick(c, out[c]));
      o[c] = fmaf_(dOut[c], lv, o[c]);
    }
  }
};
} // namespace

void atticCloneSeed(uint64_t s) { nextSeed.store(s & 0xffffffffffffULL); }
std::unique_ptr<Module> makeClone() { return std::make_unique<CloneModule>(); }
} // namespace attic
} // namespace amalthea
