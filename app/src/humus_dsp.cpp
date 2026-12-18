// HUMUS's sound (humus.hpp, docs/HUMUS.md): two loopers, their footswitches and their five effects, frame by frame.
#include "humus.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <new>
namespace amalthea {
namespace {
constexpr float Pi = 3.14159265358979f;
constexpr int Ring = 1 << 16;            // the direct signal, for STRETCH on it (1.5 s)
constexpr int PitchRing = 4096, PitchWindow = 2048;
constexpr int RevLines = 4, RevSize = 4096;
constexpr int EdgeFrames = 220;          // a slice's edges faded over 5 ms
constexpr int SeamFrames = 88;           // a recording's seam over 2 ms
float clamp01(float v) { return std::clamp(v, 0.f, 1.f); }
// What goes onto the tape: as it is, then bent softly towards full scale (the pedal's SOFT clip mode).
float sat(float x) { const float a = std::fabs(x);return a < .9f ? x : std::copysign(.9f + .1f * std::tanh((a - .9f) * 10), x); }
int16_t toTape(float x) { return int16_t(std::lrint(sat(x) * 32767.f)); }

struct Svf {   // Zavalishin's state variable (TPT): stable at any resonance
  float ic1 = 0, ic2 = 0;
  float run(float x, float a1, float a2, float a3, float k, bool high) {
    const float v3 = x - ic2, v1 = a1 * ic1 + a2 * v3, v2 = ic2 + a2 * ic1 + a3 * v3;
    ic1 = 2 * v1 - ic1;ic2 = 2 * v2 - ic2;
    return high ? x - k * v1 - v2 : v2;
  }
};
struct SvfCoef { float a1 = 1, a2 = 0, a3 = 0, k = 1;bool high = false;
  void set(float hz, float k_, bool h) { const float g = std::tan(Pi * std::clamp(hz, 10.f, 20000.f) / HumusRate);k = k_;high = h;a1 = 1 / (1 + g * (g + k));a2 = g * a1;a3 = g * a2; } };

// The reverb: four lines, a Hadamard mixer, damped; two all-passes before them.
struct Reverb {
  float line[RevLines][RevSize]{};int at = 0;float damp[RevLines]{};
  float ap1[512]{}, ap2[512]{};int a1 = 0, a2 = 0;
  float energy = 0;
  void clear() { std::memset(line, 0, sizeof line);std::memset(damp, 0, sizeof damp);std::memset(ap1, 0, sizeof ap1);std::memset(ap2, 0, sizeof ap2);energy = 0; }
  void run(float inL, float inR, float size, bool wide, float &outL, float &outR) {
    static const int base[RevLines] = {1427, 1871, 2203, 2633};
    const float scale = .45f + 1.0f * size, t60 = .5f + 9.5f * size * size;
    auto allpass = [](float *b, int len, int &i, float x) { const float y = b[i], v = x + .6f * y;b[i] = v;i = (i + 1) % len;return y - .6f * v; };
    float m = (inL + inR) * .5f;
    m = allpass(ap1, 142, a1, m);m = allpass(ap2, 379, a2, m);
    const float side = (inL - inR) * .5f;
    float y[RevLines];
    for (int k = 0; k < RevLines; ++k) {
      const int len = std::min(RevSize - 1, int(float(base[k]) * scale));
      const float v = line[k][(at - len + RevSize) % RevSize];
      damp[k] += (v - damp[k]) * .55f;   // (high frequencies fade first)
      y[k] = damp[k] * std::pow(10.f, -3.f * float(len) / (t60 * HumusRate));
    }
    const float a = y[0] + y[1], b = y[0] - y[1], c = y[2] + y[3], d = y[2] - y[3];
    const float mixd[RevLines] = {(a + c) * .5f, (b + d) * .5f, (a - c) * .5f, (b - d) * .5f};
    const float feed[RevLines] = {m + side, m - side, m + side, m - side};
    for (int k = 0; k < RevLines; ++k) line[k][at] = mixd[k] + feed[k] * .5f;
    at = (at + 1) % RevSize;
    if (wide) { outL = (y[0] + y[2] * .6f) * .7f;outR = (y[1] + y[3] * .6f) * .7f; }
    else outL = outR = (y[0] + y[1] + y[2] + y[3]) * .3f;
    energy = std::max(std::fabs(outL), std::fabs(outR)) * .001f + energy * .999f;
  }
};
// The pitch shifter: two taps sliding through a short delay, each faded in and out as the other wraps.
struct Shifter {
  float buf[2][PitchRing]{};int w = 0;float d[2] = {0, 0};
  void clear() { std::memset(buf, 0, sizeof buf);d[0] = d[1] = 0; }
  void run(float inL, float inR, float ratioL, float ratioR, int windowR, float &outL, float &outR) {
    buf[0][w] = inL;buf[1][w] = inR;
    auto tap = [&](int c, float dd) {
      const float pos = float(w) - dd - 2;const float fl = std::floor(pos);const int i = int(fl);const float x = pos - fl;
      const float a = buf[c][(i % PitchRing + PitchRing) % PitchRing], b = buf[c][((i + 1) % PitchRing + PitchRing) % PitchRing];
      return a + (b - a) * x;
    };
    const float ratio[2] = {ratioL, ratioR};const int win[2] = {PitchWindow, windowR};
    float out[2];
    for (int c = 0; c < 2; ++c) {
      const float W = float(win[c]);
      d[c] -= ratio[c] - 1;
      while (d[c] < 0) d[c] += W;
      while (d[c] >= W) d[c] -= W;
      const float d2 = std::fmod(d[c] + W * .5f, W);
      const float g1 = std::sin(Pi * d[c] / W), g2 = std::sin(Pi * d2 / W);
      out[c] = tap(c, d[c]) * g1 * g1 + tap(c, d2) * g2 * g2;
    }
    outL = out[0];outR = out[1];
    w = (w + 1) % PitchRing;
  }
};
struct Grain { double pos = 0;float age = 0, len = 1;bool on = false; };

struct Looper {
  int16_t *buf = nullptr;float *ring = nullptr;
  int len = 0, recPos = 0, target = 0;   // the loop's length; the first recording's place; SYNC's end for it
  uint8_t state = KsEmpty;
  int pend = 0;                          // a press waiting: 1 LOOP, 2 STOP
  double rp = 0;                         // the head, within the slice (0 .. its length)
  double rs = 0, rl = 1;bool sliced = false;   // the slice: its start and length, frames
  bool wrapped = false;                  // the head came round this frame
  // a SAMPLE loading
  const int16_t *src = nullptr;int srcFrames = 0, filled = 0;bool fromSample = false;
  // overdub: the frame being written, what has gathered for it
  int odIdx = -1, odN = 0;float odAcc[2] = {0, 0};
  // the picture
  std::array<float, HumusPeaks> peaks{};int scanAt = -1;int odCol = -1;float odMax = 0;
  // effects
  Svf svf[2];Reverb rev;Shifter shift;bool revTail = false;
  int hold = 0;float held[2] = {0, 0};int holdR = 0;float heldR = 0;
  Grain grain[2];float sinceGrain = 1e9f;int nextGrain = 0;
  Grain dgrain[2];float dsince = 1e9f;int dnext = 0;double dv = 0;uint64_t dw = 0;
  float out[2] = {0, 0};float level = 0;int lastEffect = -1;bool lastFx = false;

  void empty() { len = 0;recPos = 0;target = 0;state = KsEmpty;pend = 0;rp = 0;fromSample = false;src = nullptr;filled = 0;odIdx = -1;peaks.fill(0);scanAt = -1; }
  float at(int i, int c) const { return float(buf[size_t(i) * 2 + size_t(c)]) * (1.f / 32768); }
  // the loop at a place (frames, wrapped into it), Hermite between frames
  float read(double pos, int c) const {
    if (len < 4) return 0;
    const double fl = std::floor(pos);int i = int(fl);const float x = float(pos - fl);
    auto v = [&](int k) { int j = (i + k) % len;if (j < 0) j += len;return j < filled ? at(j, c) : 0.f; };
    const float a = v(-1), b = v(0), e = v(1), g = v(2);
    return b + .5f * x * (e - a + x * (2 * a - 5 * b + 4 * e - g + x * (3 * (b - e) + g - a)));
  }
  double abs(double r) const { double p = std::fmod(rs + r, double(len));if (p < 0) p += len;return p; }
  void commit(float fade) {   // the overdub's gathered frame onto the tape
    if (odIdx < 0 || odN <= 0 || !buf) return;
    for (int c = 0; c < 2; ++c) { int16_t &s = buf[size_t(odIdx) * 2 + size_t(c)];s = toTape(float(s) * (1.f / 32768) * fade + odAcc[c] / float(odN)); }
    const int col = int(int64_t(odIdx) * HumusPeaks / std::max(1, len));
    const float m = std::max(std::fabs(odAcc[0]), std::fabs(odAcc[1])) / float(odN);
    if (col != odCol) { if (odCol >= 0 && odCol < HumusPeaks) peaks[size_t(odCol)] = std::max(peaks[size_t(odCol)] * fade, odMax);odCol = col;odMax = 0; }
    odMax = std::max(odMax, m);
    odIdx = -1;odN = 0;
  }
  void close(int at) {   // the first recording ends: a short fade either side of its seam; it plays from the start
    len = std::clamp(at, 0, HumusFrames);filled = len;recPos = 0;target = 0;
    if (len < 64) { empty();return; }
    for (int i = 0; i < SeamFrames && i < len / 2; ++i) {
      const float g = float(i) / SeamFrames;
      for (int c = 0; c < 2; ++c) { auto &a = buf[size_t(i) * 2 + size_t(c)], &b = buf[size_t(len - 1 - i) * 2 + size_t(c)];a = int16_t(float(a) * g);b = int16_t(float(b) * g); }
    }
    state = KsPlaying;rp = 0;fromSample = false;peaks.fill(0);scanAt = 0;
  }
  void load(const int16_t *s, int frames) {
    empty();src = s;srcFrames = frames;len = std::min(frames, HumusFrames);filled = 0;fromSample = true;state = KsPlaying;scanAt = 0;
  }
  void block() {   // a block's housekeeping: the sample copied on, the picture drawn on
    if (src && filled < len) {
      const int n = std::min(len - filled, 65536);
      std::memcpy(buf + size_t(filled) * 2, src + size_t(filled) * 2, size_t(n) * 2 * sizeof(int16_t));
      filled += n;
    }
    if (scanAt >= 0 && len > 0) {
      const int end = std::min(filled, scanAt + 32768);
      for (int i = scanAt; i < end; ++i) {
        const int col = int(int64_t(i) * HumusPeaks / len);
        const float m = std::max(std::fabs(at(i, 0)), std::fabs(at(i, 1)));
        if (m > peaks[size_t(col)]) peaks[size_t(col)] = m;
      }
      scanAt = end >= len ? -1 : end;
    }
  }
};

struct Params {   // a looper's values for this block, as the knobs (and their macros and LINK) set them
  float speed = 1, fade = 1, direct = 0, loop = 1, fx1 = .5f, fx2 = .5f, length = 1, start = 0;
  bool sliceOn = false, fxOn = false, loopFx = true, directFx = false, dryStretch = false, other = false;
  int effect = 0, out = KoBoth;
};
} // namespace

struct HumusVoice::Impl {
  HumusTape *tape = nullptr;
  std::array<Looper, HumusLoopers> l{};
  HumusFeet seen{};bool primed = false;
  HumusView view{};
  std::array<const int16_t *, HumusLoopers> sample{};
  std::array<float, HumusValues> smooth{};bool smoothed = false;

  void reset(HumusTape *t) {
    tape = t;primed = false;smoothed = false;
    for (int k = 0; k < HumusLoopers; ++k) {
      auto &x = l[size_t(k)];x.~Looper();new (&x) Looper();
      x.buf = t ? t->buf[k] : nullptr;x.ring = t ? t->ring[k] : nullptr;
    }
    sample.fill(nullptr);
    view = HumusView{};
  }
  bool playing(int k) const { const auto s = l[size_t(k)].state;return s == KsPlaying || s == KsOverdub; }
  // A press, now: what the pedal does with it.
  void act(int k, int what, const HumusCtx &ctx, const Params &p) {
    auto &x = l[size_t(k)];
    if (what == 1) {   // LOOP
      switch (x.state) {
      case KsEmpty:
        if (ctx.sample[size_t(k)] && ctx.sampleFrames[size_t(k)] > 64) { x.load(ctx.sample[size_t(k)], ctx.sampleFrames[size_t(k)]);sample[size_t(k)] = ctx.sample[size_t(k)]; }
        else if (ctx.in[size_t(k)] || p.other) { x.state = KsRecording;x.recPos = 0;x.target = 0; }
        break;
      case KsRecording: {
        int at = x.recPos;
        if (ctx.tempo > 0 && smooth[KvSync] > .5f && !(smooth[KvWait] > .5f && playing(1 - k))) {   // SYNC: whole beats
          const double beat = 60. / ctx.tempo * HumusRate;
          const int target = int(std::max(1.0, std::round(at / beat)) * beat);
          if (target > at) { x.target = std::min(target, HumusFrames);break; }
          at = target;
        }
        x.close(at);
        break;
      }
      case KsPlaying: x.state = KsOverdub;x.odIdx = -1;x.odCol = -1;break;
      case KsOverdub: x.commit(humusFade(p.fade));x.state = KsPlaying;break;
      case KsStopped: x.state = KsPlaying;x.rp = p.speed < 0 ? x.rl - 1 : 0;break;
      }
    } else if (what == 2) {   // STOP
      if (x.state == KsRecording) { x.close(x.recPos);if (x.state == KsPlaying) x.state = KsStopped; }
      else if (x.state == KsOverdub) { x.commit(humusFade(p.fade));x.state = KsStopped; }
      else if (x.state == KsPlaying) x.state = KsStopped;
    }
  }
  void render(const HumusPatch &patch, const HumusCtx &ctx, float *out, int n) {
    std::fill(out, out + n * 2, 0.f);
    if (!tape) { view.serial++;return; }
    // ---- the values: the patch with its macros, gliding block to block
    std::array<float, HumusValues> v = patch.v;
    for (int k = 0; k < HumusValues; ++k) if (const int m = humusMacroOf(k); m >= 0 && !humusSteps(k)) v[size_t(k)] = clamp01(v[size_t(k)] + ctx.macro[size_t(m)] * .5f);
    if (!smoothed) { smooth = v;smoothed = true; }
    for (int k = 0; k < HumusValues; ++k) smooth[size_t(k)] = humusSteps(k) ? v[size_t(k)] : smooth[size_t(k)] + (v[size_t(k)] - smooth[size_t(k)]) * .3f;
    const int link = int(v[KvLink] + .5f);
    Params p[HumusLoopers];
    for (int k = 0; k < HumusLoopers; ++k) {
      const bool led = k == 1 && (link == KkControls || link == KkBoth);   // LINK CONTROLS: looper 2's speed, slice and effect are looper 1's
      auto at = [&](int r) { return smooth[size_t(humusLooper(led && r != KlFade && r != KlDirect && r != KlLoop && r != KlOther && r != KlOut ? 0 : k, r))]; };
      auto is = [&](int r) { return at(r) > .5f; };
      auto &q = p[k];
      q.speed = (is(KlSpeedOn) ? humusSpeed(int(at(KlSpeed) + .5f)) : 1.f) * ctx.ratio;
      q.fade = at(KlFade);q.direct = humusLevel(at(KlDirect));q.loop = humusLevel(at(KlLoop));
      q.sliceOn = is(KlSliceOn);q.length = at(KlLength);q.start = at(KlStart);
      q.fxOn = is(KlFxOn);q.effect = std::clamp(int(at(KlEffect) + .5f), 0, HumusEffects - 1);q.fx1 = at(KlFx1);q.fx2 = at(KlFx2);
      q.loopFx = is(KlLoopFx);q.directFx = is(KlDirectFx);q.dryStretch = is(KlDryStretch);q.other = is(KlOther);
      q.out = std::clamp(int(at(KlOut) + .5f), 0, HumusOuts - 1);
    }
    const bool wait = v[KvWait] > .5f, spread = v[KvSpread] > .5f, tails = v[KvTails] > .5f, sync = v[KvSync] > .5f;
    // ---- the footswitches (LINK FOOTSWITCHES: looper 1's presses play looper 2 too)
    if (!primed) { seen = ctx.feet;primed = true; }
    const bool feetLinked = link == KkFeet || link == KkBoth;
    for (int k = 0; k < HumusLoopers; ++k) {
      const int press[3] = {ctx.feet.loop[size_t(k)] != seen.loop[size_t(k)], ctx.feet.stop[size_t(k)] != seen.stop[size_t(k)], ctx.feet.clear[size_t(k)] != seen.clear[size_t(k)]};
      for (int to = k; to < (feetLinked && k == 0 ? HumusLoopers : k + 1); ++to) {
        auto &x = l[size_t(to)];
        if (press[2]) { x.empty();continue; }   // (CLEAR: at once, never waiting)
        if (press[0]) x.pend = 1;
        if (press[1]) x.pend = 2;
      }
    }
    seen = ctx.feet;
    // ---- a SAMPLE given or taken away (the loop it made goes with it)
    for (int k = 0; k < HumusLoopers; ++k) {
      auto &x = l[size_t(k)];const auto *s = ctx.sample[size_t(k)];
      if (s == sample[size_t(k)]) continue;
      sample[size_t(k)] = s;
      if (s && ctx.sampleFrames[size_t(k)] > 64) x.load(s, ctx.sampleFrames[size_t(k)]);
      else if (x.fromSample) x.empty();
    }
    for (auto &x : l) x.block();
    // ---- each looper's slice, and its effect's settings for the block
    const double beat = ctx.tempo > 0 ? 60. / ctx.tempo * HumusRate : 0;
    SvfCoef coef[HumusLoopers][2];float stretch[HumusLoopers]{}, grainLen[HumusLoopers]{}, dgrainLen[HumusLoopers]{};
    float pitchL[HumusLoopers]{}, pitchR[HumusLoopers]{};int holdN[HumusLoopers]{};float step[HumusLoopers]{};
    for (int k = 0; k < HumusLoopers; ++k) {
      auto &x = l[size_t(k)];const auto &q = p[k];
      if (x.len > 0) {
        double rl = x.len, rs = 0;
        if (q.sliceOn) {
          if (sync && beat > 0) { const double beats = std::max(1.0, std::round(q.length * x.len / beat));rl = std::min(double(x.len), beats * beat); }
          else rl = std::max(441.0, double(q.length) * x.len);
          rs = double(q.start) * x.len;
        }
        x.sliced = q.sliceOn && rl < x.len - 1;x.rs = rs;
        if (rl != x.rl) { x.rp = std::fmod(x.rp, rl);if (x.rp < 0) x.rp += rl; }
        x.rl = rl;
      }
      const bool fx = q.fxOn;
      if (x.lastFx && (!fx || q.effect != x.lastEffect) && x.lastEffect == KeReverb) { if (tails) x.revTail = true;else x.rev.clear(); }
      if (fx && q.effect == KeReverb) x.revTail = false;
      if (fx && q.effect == KePitch && x.lastEffect != KePitch) x.shift.clear();
      x.lastFx = fx;x.lastEffect = q.effect;
      // FILTER: SWEEP from a low pass closing (left) through open (noon) to a high pass rising (right); Q its resonance
      {
        const float s = q.fx2, k_ = 2.f - 1.94f * q.fx1;
        const bool high = s > .5f;
        const float hz = high ? 20.f * std::pow(400.f, (s - .5f) * 2) : 20000.f * std::pow(60.f / 20000.f, (.5f - s) * 2);
        coef[k][0].set(hz * (spread ? .8f : 1.f), k_, high);coef[k][1].set(hz * (spread ? 1.25f : 1.f), k_, high);
      }
      stretch[k] = humusStretchRate(q.fx2);
      const float gmax = float(std::max(882.0, x.rl * .95));
      grainLen[k] = q.fx1 > .97f ? gmax : 882.f * std::pow(gmax / 882.f, q.fx1);
      dgrainLen[k] = 882.f * std::pow(40.f, q.fx1);
      { const int ps = humusPitchStep(q.fx1);const float semis = humusPitchSemis(ps);
        pitchL[k] = std::exp2(semis / 12);pitchR[k] = ps == 3 && spread ? std::exp2(-semis / 12) : pitchL[k]; }
      holdN[k] = 1 + int(q.fx1 * q.fx1 * 47);
      { const float bits = 16 - q.fx2 * 14;step[k] = std::exp2(1 - bits); }
    }
    // ---- frame by frame, looper 1 then looper 2 (each hears the other's last frame, or this one's)
    float peak[HumusLoopers]{};
    for (int f = 0; f < n; ++f) {
      for (int k = 0; k < HumusLoopers; ++k) {
        auto &x = l[size_t(k)];const auto &q = p[k];auto &o = l[size_t(1 - k)];
        // a press waiting: WAIT holds it for this loop's start (playing) or the other's (empty, stopped, recording)
        if (x.pend && ctx.running) {
          bool go = !wait;
          if (!go) go = playing(k) ? x.wrapped : !playing(1 - k) || o.wrapped;
          if (go) { const int what = x.pend;x.pend = 0;act(k, what, ctx, q); }
        }
        x.wrapped = false;
        float in[2] = {0, 0};
        if (ctx.running && ctx.in[size_t(k)]) { in[0] = ctx.in[size_t(k)][f * 2];in[1] = ctx.in[size_t(k)][f * 2 + 1]; }
        float rec[2] = {in[0], in[1]};
        if (q.other && ctx.running) { rec[0] += o.out[0];rec[1] += o.out[1]; }
        float loop[2] = {0, 0};
        const bool stretchLoop = q.fxOn && q.effect == KeStretch && q.loopFx;
        if (ctx.running && x.state == KsRecording) {
          if (x.recPos < HumusFrames) { x.buf[size_t(x.recPos) * 2] = toTape(rec[0]);x.buf[size_t(x.recPos) * 2 + 1] = toTape(rec[1]);++x.recPos; }
          if (x.recPos >= HumusFrames || (x.target > 0 && x.recPos >= x.target)) x.close(x.target > 0 ? x.target : x.recPos);
        } else if (ctx.running && (x.state == KsPlaying || x.state == KsOverdub) && x.len > 0) {
          // the edges of a slice faded, so it repeats without a click
          float edge = 1;
          if (x.sliced) { const float fe = float(std::min<double>(EdgeFrames, x.rl / 4));edge = std::min(1.f, float(std::min(x.rp, x.rl - x.rp)) / std::max(1.f, fe)); }
          if (stretchLoop) {   // STRETCH: two grains overlapping, each reading at SPEED; the head moves at SPEED times STRETCH
            const float G = grainLen[k];
            x.sinceGrain += 1;
            if (x.sinceGrain >= G * .5f) { auto &gr = x.grain[size_t(x.nextGrain)];gr.on = true;gr.pos = x.rp;gr.age = 0;gr.len = G;x.nextGrain ^= 1;x.sinceGrain = 0; }
            for (int gi = 0; gi < 2; ++gi) {
              auto &gr = x.grain[size_t(gi)];if (!gr.on) continue;
              const float w = std::sin(Pi * gr.age / gr.len);const float g = w * w;
              double r = std::fmod(gr.pos, x.rl);if (r < 0) r += x.rl;
              const double a = x.abs(r);
              const float gl = spread ? (gi ? .35f : 1.f) : 1.f, gr2 = spread ? (gi ? 1.f : .35f) : 1.f;
              loop[0] += x.read(a, 0) * g * gl;loop[1] += x.read(a, 1) * g * gr2;
              gr.pos += q.speed;gr.age += 1;if (gr.age >= gr.len) gr.on = false;
            }
          } else { const double a = x.abs(x.rp);loop[0] = x.read(a, 0);loop[1] = x.read(a, 1); }
          loop[0] *= edge;loop[1] *= edge;
          if (x.state == KsOverdub) {   // written where the head is, every frame it crosses
            const int idx = int(x.abs(x.rp));const float fade = humusFade(q.fade);
            if (idx != x.odIdx) {
              const int was = x.odIdx;x.commit(fade);
              if (was >= 0) { const int gap = idx - was;if (gap > 1 && gap < 8) for (int j = was + 1; j < idx; ++j) { x.odIdx = j;x.odN = 1;x.odAcc[0] = rec[0];x.odAcc[1] = rec[1];x.commit(fade); } }
              x.odIdx = idx;x.odN = 0;x.odAcc[0] = x.odAcc[1] = 0;
            }
            x.odAcc[0] += rec[0];x.odAcc[1] += rec[1];++x.odN;
          }
          x.rp += q.speed * (stretchLoop ? stretch[k] : 1.f);
          if (x.rp >= x.rl) { x.rp -= x.rl;x.wrapped = true; }
          else if (x.rp < 0) { x.rp += x.rl;x.wrapped = true; }
          if (x.rp >= x.rl || x.rp < 0) x.rp = 0;
        }
        loop[0] *= q.loop;loop[1] *= q.loop;
        float dir[2] = {in[0] * q.direct, in[1] * q.direct};
        // the direct signal kept for STRETCH on it
        x.ring[size_t(x.dw % Ring) * 2] = in[0];x.ring[size_t(x.dw % Ring) * 2 + 1] = in[1];++x.dw;
        // ---- the effect: on the loop, on the direct signal, or both
        float y[2];
        if (q.fxOn && q.effect == KeStretch) {
          float d[2] = {dir[0], dir[1]};
          if (q.directFx) {   // grains of what just came in, the head behind it moving at STRETCH
            const float G = dgrainLen[k], rate = stretch[k];
            x.dv += rate;
            const double lag = double(x.dw) - x.dv;
            if (lag < G + 2 || lag > Ring - G - 512) x.dv = double(x.dw) - G - 2;
            x.dsince += 1;
            if (x.dsince >= G * .5f) { auto &gr = x.dgrain[size_t(x.dnext)];gr.on = true;gr.pos = x.dv;gr.age = 0;gr.len = G;x.dnext ^= 1;x.dsince = 0; }
            float s[2] = {0, 0};
            for (int gi = 0; gi < 2; ++gi) {
              auto &gr = x.dgrain[size_t(gi)];if (!gr.on) continue;
              const float w = std::sin(Pi * gr.age / gr.len);const float g = w * w;
              const int64_t i = int64_t(gr.pos);const float fr = float(gr.pos - double(i));
              for (int c = 0; c < 2; ++c) {
                const float a = x.ring[size_t(((i % Ring) + Ring) % Ring) * 2 + size_t(c)], b = x.ring[size_t((((i + 1) % Ring) + Ring) % Ring) * 2 + size_t(c)];
                s[c] += (a + (b - a) * fr) * g * (spread ? (c == gi ? 1.f : .35f) : 1.f);
              }
              gr.pos += 1;gr.age += 1;if (gr.age >= gr.len) gr.on = false;
            }
            d[0] = (q.dryStretch ? dir[0] : 0.f) + s[0] * q.direct;d[1] = (q.dryStretch ? dir[1] : 0.f) + s[1] * q.direct;
          }
          y[0] = loop[0] + d[0];y[1] = loop[1] + d[1];
        } else if (q.fxOn) {
          float fi[2], dry[2];
          for (int c = 0; c < 2; ++c) { fi[c] = (q.loopFx ? loop[c] : 0.f) + (q.directFx ? dir[c] : 0.f);dry[c] = (q.loopFx ? 0.f : loop[c]) + (q.directFx ? 0.f : dir[c]); }
          float wet[2] = {fi[0], fi[1]};
          switch (q.effect) {
          case KeFilter: for (int c = 0; c < 2; ++c) wet[c] = x.svf[c].run(fi[c], coef[k][c].a1, coef[k][c].a2, coef[k][c].a3, coef[k][c].k, coef[k][c].high);break;
          case KeLofi: {
            if (--x.hold <= 0) { x.hold = holdN[k];x.held[0] = fi[0];x.held[1] = fi[1]; }
            if (spread && --x.holdR <= 0) { x.holdR = holdN[k] + holdN[k] / 2;x.heldR = fi[1]; }
            const float r = spread ? x.heldR : x.held[1];
            wet[0] = std::round(x.held[0] / step[k]) * step[k];wet[1] = std::round(r / step[k]) * step[k];
            break;
          }
          case KeReverb: {
            float rl, rr;x.rev.run(fi[0], fi[1], q.fx1, spread, rl, rr);
            const float b = q.fx2, dg = std::cos(b * Pi * .5f), wg = std::sin(b * Pi * .5f);
            wet[0] = fi[0] * dg + rl * wg;wet[1] = fi[1] * dg + rr * wg;
            break;
          }
          case KePitch: {
            float sl, sr;x.shift.run(fi[0], fi[1], pitchL[k], pitchR[k], spread ? 1536 : PitchWindow, sl, sr);
            wet[0] = fi[0] * (1 - q.fx2) + sl * q.fx2;wet[1] = fi[1] * (1 - q.fx2) + sr * q.fx2;
            break;
          }
          default: break;
          }
          y[0] = dry[0] + wet[0];y[1] = dry[1] + wet[1];
        } else { y[0] = loop[0] + dir[0];y[1] = loop[1] + dir[1]; }
        if (x.revTail) {   // TAILS: the reverb left behind rings out
          float rl, rr;x.rev.run(0, 0, q.fx1, spread, rl, rr);y[0] += rl * .7f;y[1] += rr * .7f;
          if (x.rev.energy < 1e-7f) { x.revTail = false;x.rev.clear(); }
        }
        // OUT: both, or summed onto one side
        if (q.out == KoOne) { y[0] = (y[0] + y[1]) * .5f;y[1] = 0; }
        else if (q.out == KoTwo) { y[1] = (y[0] + y[1]) * .5f;y[0] = 0; }
        for (auto &s : y) if (!std::isfinite(s)) s = 0;
        x.out[0] = y[0];x.out[1] = y[1];
        out[f * 2] += y[0];out[f * 2 + 1] += y[1];
        peak[k] = std::max(peak[k], std::max(std::fabs(y[0]), std::fabs(y[1])));
      }
    }
    // ---- what the screen draws
    for (int k = 0; k < HumusLoopers; ++k) {
      const auto &x = l[size_t(k)];auto &w = view.looper[size_t(k)];
      w.state = x.state;w.pending = x.pend != 0 || x.target > 0;w.sample = x.fromSample;w.fx = p[k].fxOn;
      const int len = x.state == KsRecording ? x.recPos : x.len;
      w.seconds = float(len) / HumusRate;
      w.at = x.len > 0 ? float(x.abs(x.rp) / x.len) : 0.f;
      w.start = x.len > 0 && x.sliced ? float(x.rs / x.len) : 0.f;w.slice = x.len > 0 && x.sliced ? float(x.rl / x.len) : 1.f;
      w.level = std::max(w.level * .8f, std::min(1.f, peak[k]));
      w.peaks = x.peaks;
    }
    view.knob = v;
    ++view.serial;
  }
};

HumusVoice::HumusVoice() : impl(new Impl) {}
HumusVoice::~HumusVoice() { delete impl; }
void HumusVoice::reset(HumusTape *t) { impl->reset(t); }
HumusTape *HumusVoice::tape() const { return impl->tape; }
void HumusVoice::render(const HumusPatch &p, const HumusCtx &c, float *out, int n) { impl->render(p, c, out, n); }
const HumusView &HumusVoice::view() const { return impl->view; }
} // namespace amalthea
