// PLAY (spec/play.md): sixteen playheads over one region of a sound, each from its own start at its own speed,
// each pass shaped by an envelope over a window around the region; looping passes overlap by the fades and add.
//
// Measured against Atelier (au_render2, ramp and tone sources): positions are 32.32 fixed point in host samples
// (a sound at another rate is read at (position + 1) * fileRate / hostRate frames), so passes end and loop on the
// same sample as Atelier's; the 4-point read sits one host sample past the position.
#include "attic_internal.hpp"
#include <atomic>
#include <thread>
namespace amalthea {
// ---- RECORD's take (attic_engine.hpp): one at a time, whichever ATTIC. The main thread makes the buffer and arms it;
// the first PLAY with RECORD on to write claims it and fills it, stereo, until it is disarmed or full.
namespace {
struct Take {
  std::vector<float> buf;
  std::atomic<bool> armed{false};
  std::atomic<int> writing{0}, frames{0};
  std::atomic<const void *> owner{nullptr};
  std::atomic<float> rate{44100};   // (the writer's)
};
Take &take() { static Take t; return t; }
} // namespace
void atticTakeArm(double seconds) {
  auto &t = take();
  if (t.armed.load(std::memory_order_acquire)) return;
  while (t.writing.load(std::memory_order_acquire)) std::this_thread::yield();
  t.buf.assign(size_t(std::max(1.0, seconds * 48000)) * 2, 0.f);   // (room for a minute at any rate ATTIC runs at)
  t.frames.store(0, std::memory_order_relaxed);
  t.owner.store(nullptr, std::memory_order_relaxed);
  t.armed.store(true, std::memory_order_release);
}
bool atticTakeArmed() { return take().armed.load(std::memory_order_acquire); }
bool atticTakeFull() { auto &t = take(); return t.armed.load(std::memory_order_acquire) && size_t(t.frames.load(std::memory_order_acquire)) * 2 >= t.buf.size(); }
float atticTakeSeconds() { auto &t = take(); return float(t.frames.load(std::memory_order_acquire)) / t.rate.load(std::memory_order_relaxed); }
std::vector<float> atticTakeCollect(int &rate) {
  auto &t = take();
  rate = int(std::lround(t.rate.load(std::memory_order_relaxed)));
  t.armed.store(false, std::memory_order_release);
  while (t.writing.load(std::memory_order_acquire)) std::this_thread::yield();   // (a block being written finishes)
  std::vector<float> out(t.buf.begin(), t.buf.begin() + std::ptrdiff_t(std::min(t.buf.size(), size_t(t.frames.load(std::memory_order_acquire)) * 2)));
  std::vector<float>().swap(t.buf);
  t.frames.store(0, std::memory_order_relaxed);
  t.owner.store(nullptr, std::memory_order_relaxed);
  return out;
}
namespace {
// Audio thread: what reaches a PLAY whose RECORD is on, folded to stereo (even channels left, odd right).
void takeWrite(const void *who, float (*ch)[attic::Block], int C, int n, float sr) {
  auto &t = take();
  t.writing.fetch_add(1, std::memory_order_acq_rel);
  if (t.armed.load(std::memory_order_acquire)) {
    const void *none = nullptr;
    if (t.owner.load(std::memory_order_relaxed) == who || t.owner.compare_exchange_strong(none, who)) {
      t.rate.store(sr, std::memory_order_relaxed);
      const int f = t.frames.load(std::memory_order_relaxed), cap = int(t.buf.size() / 2), m = std::min(n, cap - f);
      const int halfL = (C + 1) / 2, halfR = C / 2;
      for (int i = 0; i < m; ++i) {
        float l = 0, r = 0;
        for (int c = 0; c < C; ++c) (c % 2 ? r : l) += ch[c][i];
        l /= float(halfL); r = halfR ? r / float(halfR) : l;
        t.buf[size_t(f + i) * 2] = l; t.buf[size_t(f + i) * 2 + 1] = r;
      }
      if (m > 0) t.frames.store(f + m, std::memory_order_release);
    }
  }
  t.writing.fetch_sub(1, std::memory_order_acq_rel);
}
} // namespace
namespace attic {
namespace {
enum PlayParam { PActive, PPlay, PStart, PPitch, PGain, PGlobalPlay, PLoop, PRecord, PRate, PGlobalGain, PPosition,
                 PDuration, PFade, PSlant, PEasing, PDeclick, PSpread, PMix };
constexpr int Voices = 16;
constexpr double One = 4294967296.0;   // 2^32
inline int64_t fix(double x) { return int64_t(x * One); }   // truncates toward zero, as Atelier converts

// §3.1-3.3, in host samples (L: the sound's length in host samples).
// The window is computed in float, as Atelier does (a region start like 71999.8752 is held as 71999.875, which
// moves every read's fraction).
struct Window { double lo = 0, hi = 0, fin = 0, fout = 0, R = 0, Rs = 0, S0 = 0, W = 0; };
Window window(float F, float S, float P, float Dur, float dkSamples, float L) {
  const float h = F * 0.5f, Sp = std::max(S, 0.f), Sn = S < 0 ? S + 1.f : 1.f;
  const float s = P - Dur * 0.5f, e = Dur > 1 ? s + 1 : P + Dur * 0.5f;
  const float e2 = e - std::min(s, 0.f);
  const float s2 = e2 > 1 ? std::max(s, 0.f) + 1 - e2 : std::max(s, 0.f);
  const float e3 = std::min(e2, 1.f);
  const float S0 = s2 * L, R = e3 * L - S0;
  float fout = R * (1 + (1 - S) * h - Sp * h - Sn * (1 - h));   // S >= 0: R F (1 - S); S < 0: R (F - S)
  float fin = R * (Sp * (1 - h) + h * (S + 1) + Sn * h);        // S >= 0: R (S + F); S < 0: R F (1 + S)
  const float dk = dkSamples;
  const float lo = S0 - R * h * (S + 1) - (fin < dk ? 0.5f * (dk - fin) : 0.f);
  const float hi = S0 + R * (1 + (1 - S) * h) + (fout < dk ? 0.5f * (dk - fout) : 0.f);
  fin = std::max(fin, dk);
  fout = std::max(fout, dk);
  const float W = hi - lo;
  const float hi2 = W > L ? lo + L : hi;
  const float lo2 = std::max(lo, 0.f), hi3 = hi2 - std::min(lo, 0.f);
  const float lo3 = hi3 > L ? lo2 + L - hi3 : lo2;
  const float hi4 = std::min(hi3, L);
  float Rs = R;
  if (W > 0) { const float r = (hi4 - lo3) / W; fin *= r; fout *= r; Rs = r * R; }
  Window w;
  w.S0 = S0;
  w.R = R;
  w.Rs = Rs;
  w.lo = std::min(lo3, L - 4);
  w.hi = std::min(hi4, L - 4);
  w.W = w.hi - w.lo;
  w.fin = fin;
  w.fout = fout;
  return w;
}

// The envelope shape p (2 - p), p = u^k (§3.4). k is a block-rate value; u^k comes from a table rebuilt only when
// k changes (k = 1, no easing, is computed exactly).
class Shape {
public:
  void setK(float k) {
    // rebuilt (2049 pow) only when k moves by more than 1e-4 of itself: a modulated easing doesn't rebuild every block
    if (std::fabs(k - k_) <= 1e-4f * k_) return;
    k_ = k;
    linear_ = k == 1.f;
    if (linear_) return;
    for (int i = 0; i <= N; ++i) {
      const double p = std::pow(double(i) / N, double(k));
      t_[i] = float(p * (2 - p));
    }
    t_[N + 1] = t_[N];
  }
  float operator()(double u) const {
    if (u <= 0) return 0;
    if (u >= 1) return 1;
    if (linear_) return float(u * (2 - u));
    const double x = u * N;
    const int i = int(x);
    const float f = float(x - i);
    return t_[i] + f * (t_[i + 1] - t_[i]);
  }

private:
  static constexpr int N = 2048;
  float k_ = -1;
  bool linear_ = true;
  float t_[N + 2] = {};
};

// Atelier holds parameters normalised (float, 0..1) and maps them back: the round trip moves a value like 0.8 by an
// ulp, which decides on which sample a pass lands exactly on the window's edge.
inline float viaNorm(float v, float lo, float hi) { return float((v - lo) / (hi - lo)) * (hi - lo) + lo; }

struct Segment {
  bool on = false;
  bool fadeIn = false;   // entered mid-window: also shaped by its own onset
  int64_t pos = 0;       // host samples, 32.32; may lie outside the window (a delayed start runs silently)
  int64_t t = 0;         // samples since it started
  int lag = 0;           // started within a block during a stop: its stop fade runs this many samples behind
};
struct Voice {
  Segment seg[2];
  int cur = 0;                 // the pass that starts the next one
  bool playing = false, wasActive = false, pending = false;
  bool stopping = false;       // the stop fade (§3.9): shape(1 - t / len)
  double stopT = 0, stopLen = 1;
  float g = 0;
  float w[MaxChannels] = {};
  float lastStart = 0;
};

class PlayModule final : public Module {
public:
  void prepare(double rate, int channels) override {
    sr = float(rate);
    C = std::clamp(channels, 1, MaxChannels);
    for (auto &v : voice) v = Voice{};
    mixPrev = -1;
  }
  void block(ParamSource &P, Bus &io) override {
    const int n = io.n;
    const auto &def = atticKind(AkPlay);
    auto slot = [&](int p, int u = 0) { return atticSlot(def, p, u); };
    float dry[MaxChannels][Block], wet[MaxChannels][Block] = {};
    for (int c = 0; c < C; ++c) std::copy(io.ch[c], io.ch[c] + n, dry[c]);
    if (P.on(slot(PRecord), 0)) takeWrite(this, dry, C, n, sr);   // RECORD: what reaches it, into the take
    const AtticSample *smp = P.sample();
    if (smp && smp->frames > 8) render(P, *smp, slot, wet, n);
    float dryBuf[MaxChannels][Block];
    Bus dB = io;
    for (int c = 0; c < C; ++c) { std::copy(dry[c], dry[c] + n, dryBuf[c]); dB.ch[c] = dryBuf[c]; std::copy(wet[c], wet[c] + n, io.ch[c]); }
    const float m = P.value(slot(PMix), 0);
    mixDryWet(dB, io, mixPrev < 0 ? m : mixPrev, m);
    mixPrev = m;
  }

private:
  template <class Slot>
  void render(ParamSource &P, const AtticSample &smp, Slot slot, float (*wet)[Block], int n) {
    const int F = std::max(1, smp.channels);
    const double srRatio = smp.rate / sr;            // file frames per host sample
    const double L = double(smp.frames) / srRatio;    // the sound in host samples
    const float rate = viaNorm(P.value(slot(PRate), 0), -2, 2);
    const bool loop = P.on(slot(PLoop), 0), gplay = P.on(slot(PGlobalPlay), 0);
    const float E = P.value(slot(PEasing), 0);
    const float ee = E * (2 - E);
    shape.setK(ee < 1 ? (1 + ee) / (1 - ee) : 1e9f);
    const float dk = P.value(slot(PDeclick), 0) * sr;
    const Window w = window(P.value(slot(PFade), 0), P.value(slot(PSlant), 0), P.value(slot(PPosition), 0),
                            P.value(slot(PDuration), 0), dk, float(L));
    const int64_t loF = fix(w.lo), hiF = fix(w.hi), nextF = fix(w.lo + w.Rs), prevF = fix(w.hi - w.Rs);
    const double inFin = w.fin > 0 ? 1 / w.fin : 0, inFout = w.fout > 0 ? 1 / w.fout : 0;
    const float gg = P.value(slot(PGlobalGain), 0), spread = P.value(slot(PSpread), 0);
    int A = 0;
    for (int i = 0; i < Voices; ++i) A += P.on(slot(PActive, i), i) ? 1 : 0;
    const float *d = smp.data.data();
    const int last = smp.frames - 1;
    int rank = 0;
    for (int i = 0; i < Voices; ++i) {
      Voice &v = voice[i];
      const bool act = P.on(slot(PActive, i), i);
      const float ratioF = keyRatio(P, rate * std::exp2(P.value(slot(PPitch, i), i) * (1.f / 12)));   // (in the key, if any)
      const double ratio = ratioF;
      const bool fwd = ratio >= 0;
      const int64_t inc = fix(ratio);
      if (!act && v.wasActive && v.playing) {   // switched off: fades out over the declick (§3.9)
        v.playing = false;
        v.stopping = true; v.stopT = 0; v.stopLen = std::max(1.0, double(dk));
      }
      v.wasActive = act;
      if (!act && !v.seg[0].on && !v.seg[1].on) { v.stopping = false; continue; }
      const int ord = act ? rank++ : 0;
      const float start = viaNorm(P.value(slot(PStart, i), i), -0.5f, 1.5f);
      const bool play = act && (gplay != P.on(slot(PPlay, i), i));
      if (v.pending && play && v.playing) {   // a looping start that sat on the far edge: the next pass, from the next block
        v.pending = false;
        Segment &s = v.seg[v.cur];
        s = Segment{};
        s.on = true;
        s.pos = fwd ? loF : hiF;
      }
      if (play && !v.playing) startVoice(v, w, start, fwd, loop, loF, hiF, nextF, prevF);
      else if (!play && v.playing) {   // §3.9: the far fade (fout forward, fin backward), at the voice's speed
        v.stopping = true; v.stopT = 0;
        v.stopLen = std::max(1.0, (fwd ? w.fout : w.fin) / std::max(std::fabs(ratio), 1e-9));
      }
      v.playing = play;
      // a start moved while playing scrubs over the block (§3.5)
      const int64_t scrub = v.playing ? fix((double(start) - v.lastStart) * w.R / n) : 0;
      v.lastStart = start;
      const int64_t step = inc + scrub;
      // gains and spread (§3.10)
      const float gt = dbToGain(P.value(slot(PGain, i), i) + gg);
      const float ginc = (gt - v.g) / Block;
      float tw[MaxChannels];
      spreadTargets(ord, A, C, spread, tw);
      float wslope[MaxChannels];
      for (int c = 0; c < C; ++c) wslope[c] = (tw[c] - v.w[c]) / 256.f;
      const double absR = std::fabs(ratio);
      if (!v.seg[0].on && !v.seg[1].on) {   // silent (stopped, or waiting for its next pass): only the ramps move
        v.g += ginc * float(n);
        for (int c = 0; c < C; ++c) v.w[c] += wslope[c] * float(n);
        continue;
      }
      for (int k2 = 0; k2 < n; ++k2) {
        float out[MaxChannels] = {};
        int fresh = -1;
        bool any = false;
        for (int sIdx = 0; sIdx < 2; ++sIdx) {
          Segment &s = v.seg[sIdx];
          if (!s.on || sIdx == fresh) continue;
          // read one host sample past the position, then advance; the advance starts the loop's next pass (it
          // plays from the next sample) and ends this one at the window's far edge (§3.8)
          const int64_t p = s.pos;
          const int64_t tnow = s.t;
          s.pos += step;
          s.t += 1;
          if (sIdx == v.cur && loop && !v.seg[1 - sIdx].on && (fwd ? s.pos >= nextF : s.pos <= prevF)) {
            Segment &nx = v.seg[1 - sIdx];
            nx = Segment{};
            nx.on = true;
            nx.pos = fwd ? loF : hiF;
            v.cur = 1 - sIdx;
            fresh = 1 - sIdx;
            nx.lag = v.stopping ? k2 + 1 : 0;
          }
          if (fwd ? s.pos >= hiF : s.pos <= loF) s.on = false;
          const double x = double(p) / One - w.lo;   // the position, from the window's start
          if (x < 0 || p > hiF) continue;   // a delayed start: silent until it reaches the window
          const double uin = w.fin > 0 ? x * inFin : 1.0;
          const double uout = w.fout > 0 ? 1 - (x - (w.W - w.fout)) * inFout : 1.0;
          float env = shape(std::min(uin, uout));
          if (s.fadeIn) {
            const double f = fwd ? w.fin : w.fout;
            if (f >= 1) env = std::min(env, shape(double(tnow) * absR / f));
          }
          // the stop fade bounds every pass's envelope (measured: min, not product); a pass started within a block
          // during the stop runs it from that block's start, so it lags by the samples it started into the block
          if (v.stopping) env = std::min(env, shape(1 - (v.stopT - s.lag) / v.stopLen));
          if (env <= 0) continue;
          any = true;
          // 4-point Catmull-Rom at the read point (file frames)
          int i0;
          float fr;
          if (srRatio == 1.0) {
            const int64_t r = p + int64_t(One);
            i0 = int(r >> 32);
            fr = float(double(uint32_t(r)) / One);
          } else {
            const double r = (double(p) / One + 1) * srRatio;
            const double ip = std::floor(r);
            i0 = int(ip);
            fr = float(r - ip);
          }
          const int im1 = std::clamp(i0 - 1, 0, last), ia = std::clamp(i0, 0, last), ib = std::clamp(i0 + 1, 0, last),
                    ic = std::clamp(i0 + 2, 0, last);
          auto cr = [&](int ch) {
            const float pm1 = d[size_t(im1) * F + ch], p0 = d[size_t(ia) * F + ch], p1 = d[size_t(ib) * F + ch],
                        p2 = d[size_t(ic) * F + ch];
            return p0 + 0.5f * fr * (p1 - pm1 + fr * (2 * pm1 - 5 * p0 + 4 * p1 - p2 + fr * (3 * (p0 - p1) + p2 - pm1)));
          };
          if (C >= F) for (int c = 0; c < C; ++c) out[c] += env * cr(c % F);
          else for (int c = 0; c < C; ++c) { float y = 0; for (int ch = c; ch < F; ch += C) y += cr(ch); out[c] += env * y; }
        }
        if (v.stopping) {
          v.stopT += 1;
          for (auto &sg : v.seg) if (sg.on && v.stopT - sg.lag >= v.stopLen) sg.on = false;
          if (!v.seg[0].on && !v.seg[1].on) { v.stopping = false; v.pending = false; }
        }
        v.g += ginc;
        for (int c = 0; c < C; ++c) {
          v.w[c] += wslope[c];
          if (any) wet[c][k2] += out[c] * v.g * v.w[c];
        }
      }
    }
  }

  static void startVoice(Voice &v, const Window &w, float start, bool fwd, bool loop, int64_t loF, int64_t hiF,
                         int64_t nextF, int64_t prevF) {
    v.stopping = false;
    v.pending = false;
    v.seg[0] = v.seg[1] = Segment{};
    v.cur = 0;
    v.lastStart = start;
    Segment &s = v.seg[0];
    s.on = true;
    double p0 = float(float(w.S0) + start * float(w.R));
    // §3.6: a start ahead of the direction of travel wraps when looping, else the voice is silent; one behind it
    // runs silently through the space before the region (a delayed start)
    if (fwd && start > 1) { if (loop) p0 = float(float(w.S0) + std::fmod(start, 1.f) * float(w.R)); else s.on = false; }
    if (!fwd && start < 0) { if (loop) p0 = float(float(w.S0) + (std::fmod(start, 1.f) + 1) * float(w.R)); else s.on = false; }
    s.pos = fix(p0);
    s.fadeIn = std::fabs(p0 - (fwd ? w.lo : w.hi)) > 0;
    if (!loop || !s.on) return;
    if (fwd ? s.pos >= hiF : s.pos <= loF) {
      // on the far edge with no fade: this block is silent, the next pass starts with the next block
      s.on = false;
      v.pending = true;
    } else if (fwd ? s.pos >= nextF : s.pos <= prevF) {
      // past the point where the next pass begins: it starts at once, one loop back, while this one plays out its
      // tail (both with the onset fade; measured: start 0.9 with fade 0.4 also plays from -0.1)
      Segment &nx = v.seg[1];
      nx.on = true;
      nx.fadeIn = true;
      nx.pos = fix(p0 + (fwd ? -w.Rs : w.Rs));
      v.cur = 1;
    }
  }

  float sr = 48000;
  int C = 2;
  Voice voice[Voices];
  Shape shape;
  float mixPrev = -1;
};
} // namespace
std::unique_ptr<Module> makePlay() { return std::make_unique<PlayModule>(); }
} // namespace attic
} // namespace amalthea
