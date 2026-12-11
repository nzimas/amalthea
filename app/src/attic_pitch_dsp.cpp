// PITCH (spec/pitch.md): up to 8 granular shifters. Each writes its own 10 s buffer per channel (the input,
// weighted by the spread, minus its own low-passed feedback) and reads it with two Hann grains that cross over every
// half window; a correlation search can move each new grain up to 1024 samples further back so it lines up with
// the one it replaces. The feedback is inverted, rotates across channels, and is never clipped.
#include "attic_internal.hpp"
#include <cstdlib>
#include <cstring>
namespace amalthea {
namespace attic {
namespace {
enum PitchParam { PActive, PPitch, PDelay, PGain, PFreeze, PGlobalFreeze, PDelayRatio, PRate, PWindow, PDetection,
                  PFeedback, PRotate, PSpread, PGlobalGain, PMix };
constexpr int Shifters = 8;
constexpr int64_t One = int64_t(1) << 32;
constexpr int Table = 1024;

inline float cr(float y0, float y1, float y2, float y3, float f) {
  const float c1 = 0.5f * (y2 - y0), c2 = y0 - 2.5f * y1 + 2 * y2 - 0.5f * y3, c3 = 0.5f * (y3 - y0) + 1.5f * (y1 - y2);
  return ((c3 * f + c2) * f + c1) * f + y1;
}

struct Head {
  int64_t d = 0;          // delay behind the write position, Q32.32 samples
  uint32_t ph = 0, inc = 0;
  bool alive = false;
};

struct FreeDel { void operator()(float *p) const { std::free(p); } };
using Buf = std::unique_ptr<float[], FreeDel>;
inline Buf zeros(int n) { return Buf(static_cast<float *>(std::calloc(size_t(n), sizeof(float)))); }

struct Shifter {
  Buf ring[MaxChannels], ana;   // calloc'd: pages are only committed once a shifter has been switched on
  int64_t W = 0;          // samples written (the write position; rewinds by the splice length on unfreeze)
  Head h[2];
  int cur = 0;            // the head holding the newest grain
  int next = 0;           // samples until the next grain
  bool on = false, frozen = false, fresh = true;
  int splice = 0;         // unfreeze splice: samples left
  float w[MaxChannels] = {}, fbAmt = 0, g = 0;   // ramped input weights, feedback amount, gain
  float fb[MaxChannels][Block] = {}, fbLast[MaxChannels] = {};
  uint32_t rng = 1;
};

class PitchModule final : public Module {
public:
  void prepare(double rate, int channels) override {
    sr = float(rate);
    C = std::clamp(channels, 1, MaxChannels);
    L = int(10 * sr) + int(0.02f * sr) + 64;
    La = int(10 * sr) + 2048 + 64;
    maxD = 10.0 * sr - 131 - 1024;
    for (int i = 0; i < Table; ++i) tab[i] = float(0.5 - 0.5 * std::cos(2 * M_PI * i / (Table - 1)));
    tab[Table] = tab[Table - 1];
    int testCd = -1;
#ifdef ATTIC_TEST_HOOKS
    if (const char *e = std::getenv("ATTIC_PITCH_CD")) testCd = std::atoi(e);
#endif
    for (int s = 0; s < Shifters; ++s) {
      Shifter &q = sh[s];
      q = Shifter{};
      for (int c = 0; c < C; ++c) q.ring[c] = zeros(L);
      q.ana = zeros(La);
      q.rng = 0x9e3779b9u * uint32_t(s + 1);
      q.next = testCd >= 0 ? testCd : nextRandom(q);
    }
    ref.assign(1024, 0.f);
    started = 0;
    mixPrev = -1;
  }
  void block(ParamSource &P, Bus &io) override {
    const int n = io.n;
    const auto &def = atticKind(AkPitch);
    auto slot = [&](int p, int u = 0) { return atticSlot(def, p, u); };
    float dry[MaxChannels][Block], wet[MaxChannels][Block] = {}, in[MaxChannels][Block];
    for (int c = 0; c < C; ++c) {
      std::copy(io.ch[c], io.ch[c] + n, dry[c]);
      for (int k = 0; k < n; ++k) in[c][k] = io.ch[c][k] * std::min(1.f, float(started + k + 1) / (0.02f * sr));   // infra §2.3
    }
    started += n;
    bool want[Shifters];
    int A = 0;
    for (int s = 0; s < Shifters; ++s) { want[s] = P.on(slot(PActive, s), s); A += want[s]; }
    const float rampLen = float(int(0.01f * sr));
    for (int s = 0, ord = 0; s < Shifters; ++s) {
      Shifter &q = sh[s];
      if (q.fresh && !want[s]) continue;   // never switched on: its buffer is never touched
      // §3: this block's values (every global is evaluated by each shifter itself).
      float wt[MaxChannels] = {};
      float gT = 0, fbT = 0;
      const float spread = P.value(slot(PSpread), s);
      if (want[s]) {
        spreadTargets(ord++, A, C, spread, wt);
        gT = dbToGain(P.value(slot(PGain, s), s) + P.value(slot(PGlobalGain), s));
        if (gT < 1.9073486e-6f) gT = 0;
        fbT = P.value(slot(PFeedback), s);
        if (!q.on) {   // switched on: a fresh grain clock (the buffer has kept recording, silence included)
          q.on = true; q.h[0].alive = q.h[1].alive = false;
          if (!q.fresh) q.next = nextRandom(q) % 2048;
          q.fresh = false;
        }
      }
      const bool F = P.on(slot(PFreeze, s), s) != P.on(slot(PGlobalFreeze), s);
      // 5. write stage (skipped while frozen); input weights ramp even when nothing is heard.
      float wStep[MaxChannels];
      for (int c = 0; c < C; ++c) wStep[c] = (wt[c] - q.w[c]) / rampLen;
      if (q.frozen && !F && q.on) {   // §9 unfreeze: rewind the write position and splice the new input in
        const int Ls = int(0.02f * sr);
        q.W -= Ls; q.splice = Ls;
        for (auto &hd : q.h) hd.d -= int64_t(Ls) * One;
      }
      q.frozen = F && q.on;
      const int64_t Wblk = q.W;
      if (!q.frozen) {
        const int Ls = int(0.02f * sr);
        int64_t wr = q.W % L, wa = q.W % La;
        for (int k = 0; k < n; ++k) {
          float sum = 0;
          const float a = q.splice > 0 ? float(Ls - q.splice + 1) / float(Ls) : 1.f;
          for (int c = 0; c < C; ++c) {
            const float wk = q.w[c] + wStep[c] * float(k + 1);
            const float prev = k ? q.fb[c][k - 1] : q.fbLast[c];
            const float x = in[c][k] * wk - 0.5f * (q.fb[c][k] + prev);
            float &r = q.ring[c][size_t(wr)];
            r = a < 1 ? r * (1 - a) + x * a : x;
            sum += x;
          }
          float &ra = q.ana[size_t(wa)];
          ra = a < 1 ? ra * (1 - a) + sum * a : sum;
          if (q.splice > 0) --q.splice;
          if (++wr == L) wr = 0;
          if (++wa == La) wa = 0;
        }
        q.W += n;
      }
      // (Ramps as Atelier runs them: value = start + step (k + 1) within the block, start += step n at its end; a
      // per-sample sum would stall short of the target in float.)
      for (int c = 0; c < C; ++c) q.w[c] += wStep[c] * float(n);
      for (int c = 0; c < C; ++c) q.fbLast[c] = q.fb[c][n - 1];
      const float gStep = (gT - q.g) / rampLen, fbStep = (fbT - q.fbAmt) / rampLen;
      if (!q.on) {   // nothing to hear: let the weights reach zero, keep the buffer recording
        for (int c = 0; c < C; ++c) std::fill(q.fb[c], q.fb[c] + Block, 0.f), q.fbLast[c] = 0;
        continue;
      }
      if (!want[s] && q.g < 1e-6f) {   // switched off and faded out
        q.on = false; q.g = 0; q.fbAmt = 0;
        for (int c = 0; c < C; ++c) std::fill(q.fb[c], q.fb[c] + Block, 0.f), q.fbLast[c] = 0;
        continue;
      }
      const float pitch = P.value(slot(PPitch, s), s), rate = P.value(slot(PRate), s);
      const float window = P.value(slot(PWindow), s), detection = P.value(slot(PDetection), s);
      const float delayN = P.value(slot(PDelay, s), s), ratio = P.value(slot(PDelayRatio), s);
      const float rot = P.value(slot(PRotate), s);
      float R = std::exp2(pitch * 0.083333336f);
      if (P.keyMask && std::fabs(rate) > 1e-6f) R = keyRatio(P, R * rate) / rate;   // (the shift, rate and all, in the key)
      const int64_t vRead = -int64_t(double(R * rate) * double(One));
      const int64_t vel = (F ? 0 : One) + vRead;
      const int hop = std::max(64, int(sr * 0.5f * window));
      const int G = 2 * hop;
      const float D = delayN * sr * ratio;
      const int S = int(detection * 1024);
      const int64_t tEnd = Wblk + (F ? 0 : n) - 1;   // the last sample written this block
      // Grains, in segments between grain starts.
      float grain[MaxChannels][Block];
      int k0 = 0;
      while (k0 < n) {
        int k1 = n;
        if (q.next < n - k0) k1 = k0 + q.next;
        renderSegment(q, grain, k0, k1, Wblk, F ? 0 : 1, vel);
        q.next -= k1 - k0;
        k0 = k1;
        if (k0 < n && q.next == 0) {
          newGrain(q, vel, hop, G, D, S, tEnd);
          q.next = hop;
        }
      }
      // 8. output and feedback (pre-gain), ramped.
      for (int c = 0; c < C; ++c)
        for (int k = 0; k < n; ++k) {
          const float fk = float(k + 1);
          q.fb[c][k] = grain[c][k] * (q.fbAmt + fbStep * fk);
          wet[c][k] += grain[c][k] * (q.g + gStep * fk);
        }
      q.fbAmt += fbStep * float(n); q.g += gStep * float(n);
      const float r = rot * rot * rot * (rot * (6 * rot - 15) + 10);
      if (r != 0 && C > 1)
        for (int k = 0; k < n; ++k) {
          const float last = q.fb[C - 1][k];
          for (int c = C - 1; c >= 1; --c) q.fb[c][k] += r * (q.fb[c - 1][k] - q.fb[c][k]);
          q.fb[0][k] += r * (last - q.fb[0][k]);
        }
    }
    // 10. the shared dry/wet wrapper.
    float dryBuf[MaxChannels][Block];
    Bus d = io;
    for (int c = 0; c < C; ++c) { std::copy(dry[c], dry[c] + n, dryBuf[c]); d.ch[c] = dryBuf[c]; std::copy(wet[c], wet[c] + n, io.ch[c]); }
    const float m = P.value(slot(PMix), 0);
    mixDryWet(d, io, mixPrev < 0 ? m : mixPrev, m);
    mixPrev = m;
  }

private:
  static int nextRandom(Shifter &q) {   // Atelier starts each grain clock at a random point (LCG & 0x1fff)
    q.rng = q.rng * 1664525u + 1013904223u;
    return int(q.rng & 0x1fff);
  }
  // Both heads over samples [k0, k1) of the block, every channel. Sample k sits at write position Wblk + k (or Wblk
  // while frozen); a head at delay d reads 2 samples further back, with Catmull-Rom.
  void renderSegment(Shifter &q, float (*grain)[Block], int k0, int k1, int64_t Wblk, int adv, int64_t vel) {
    if (k1 <= k0) return;
    Head out[2] = {q.h[0], q.h[1]};
    for (int c = 0; c < C; ++c) {
      std::fill(grain[c] + k0, grain[c] + k1, 0.f);
      const float *rg = q.ring[c].get();
      for (int hi = 0; hi < 2; ++hi) {
        Head hd = q.h[hi];
        if (!hd.alive) { out[hi] = hd; continue; }
        for (int k = k0; k < k1 && hd.alive; ++k) {
          const int64_t pos = (Wblk + int64_t(adv) * k - 2) * One - hd.d;
          const int64_t ip = pos >> 32;
          const float f = float(uint32_t(pos & 0xffffffff)) * 2.3283064e-10f;
          int64_t i0 = (ip - 1) % L;
          if (i0 < 0) i0 += L;
          int64_t i1 = i0 + 1, i2 = i0 + 2, i3 = i0 + 3;
          if (i1 >= L) i1 -= L;
          if (i2 >= L) i2 -= L;
          if (i3 >= L) i3 -= L;
          const float v = cr(rg[i0], rg[i1], rg[i2], rg[i3], f);
          const float p = float(hd.ph) * (float(Table - 1) * 2.3283064e-10f);
          const int ti = std::min(int(p), Table - 2);
          const float wv = tab[ti] + (p - float(ti)) * (tab[ti + 1] - tab[ti]);
          grain[c][k] += wv * v;
          hd.d += vel;
          const uint32_t before = hd.ph;
          hd.ph += hd.inc;
          if (hd.ph < before) hd.alive = false;
        }
        out[hi] = hd;
      }
    }
    q.h[0] = out[0]; q.h[1] = out[1];
  }
  // §6: a new grain at the current sample: place it (P0, then the correlation search), hand the old one its fade.
  void newGrain(Shifter &q, int64_t vel, int hop, int G, float D, int S, int64_t tEnd) {
    Head &old = q.h[q.cur];
    Head &nw = q.h[1 - q.cur];
    const double v = double(vel) / double(One);
    const double hlf = std::fabs(v * G) / 2;
    double P0;
    if (vel > 0) P0 = std::max(D - hlf, 0.0) + std::min(0.0, maxD - (D + hlf - std::min(D - hlf, 0.0)));
    else P0 = std::min(D + hlf - std::min(D - hlf, 0.0), maxD);
    double Pn = P0;
    if (S >= 1 && old.alive) {
      const int64_t c0 = (old.d + One - 1) >> 32;
      const int Lc = std::min(S, hop);
      // The reference: Lc samples of the analysis ring ending c0 behind the block's last write, in time order.
      readAna(q, tEnd - c0 - (Lc - 1), Lc, ref.data());
      auto corr = [&](double c) {
        const int64_t st = tEnd - int64_t(std::floor(c)) - (Lc - 1);
        int64_t i = st % La;
        if (i < 0) i += La;
        const float *a = q.ana.get();
        float s0 = 0, s1 = 0, s2 = 0, s3 = 0;
        int j = 0;
        if (i + Lc <= La) {
          const float *x = a + i;
          for (; j + 4 <= Lc; j += 4) { s0 += ref[j] * x[j]; s1 += ref[j + 1] * x[j + 1]; s2 += ref[j + 2] * x[j + 2]; s3 += ref[j + 3] * x[j + 3]; }
          for (; j < Lc; ++j) s0 += ref[j] * x[j];
        } else {
          for (; j < Lc; ++j) { s0 += ref[j] * a[i]; if (++i == La) i = 0; }
        }
        return (s0 + s1) + (s2 + s3);
      };
      auto peak = [&](double a, double b, double step, double &best) {
        bool found = false;
        float bv = 0, p2 = 1e7f, p1 = 1e7f;
        for (double c = a; c < b; c += step) {
          const float val = corr(c);
          if (val <= p1 && p1 > p2 && p1 > bv) { bv = p1; best = c - step; found = true; }
          p2 = p1; p1 = val;
        }
        return found;
      };
      double x = P0;
      double b;
      if (peak(P0, P0 + S, 16, b)) x = b;
      const double half = std::min(S, 32) / 2.0;
      double st = std::max(x - half, P0);
      double en = x + half + std::max(P0 - (x - half), 0.0);
      const double ov = std::min(0.0, P0 + S - en);
      en = std::min(en, P0 + double(S));
      st += ov;
      Pn = peak(st, en, 1, b) ? b : st;
    }
    if (old.alive) {   // the old grain plays its falling half (sooner if its head would pass the write position)
      int nfade = hop;
      const double dOld = double(old.d) / double(One);
      if (vel < 0 && dOld + v * hop < -1e-3) nfade = std::max(1, int(-dOld / v));
      old.ph = 0x80000000u;
      old.inc = uint32_t((uint64_t(1) << 31) / uint64_t(nfade) + ((uint64_t(1) << 31) % uint64_t(nfade) ? 1 : 0));
    }
    nw.alive = true;
    nw.d = int64_t(Pn * double(One));
    nw.ph = 0;
    nw.inc = uint32_t(((uint64_t(1) << 32) + uint64_t(G) - 1) / uint64_t(G));
    q.cur = 1 - q.cur;
  }
  void readAna(const Shifter &q, int64_t st, int len, float *dst) const {
    int64_t i = st % La;
    if (i < 0) i += La;
    for (int j = 0; j < len; ++j) { dst[j] = q.ana[size_t(i)]; if (++i == La) i = 0; }
  }

  float sr = 48000;
  int C = 2, L = 1, La = 1;
  double maxD = 0;
  float tab[Table + 1];
  Shifter sh[Shifters];
  std::vector<float> ref;
  long long started = 0;
  float mixPrev = -1;
};
} // namespace
std::unique_ptr<Module> makePitch() { return std::make_unique<PitchModule>(); }
} // namespace attic
} // namespace amalthea
