// SPDX-License-Identifier: GPL-3.0-or-later
// XR (extended release, docs/XR.md): ATTIC's recreation of Rob Jackson's AuDelay 1.0.3, from our own study of the
// plug-in (~/tools/aud_re/spec/*.md, our words) and its reference implementation (~/tools/aud_re/impl, ours), which
// matches the plug-in bit for bit. One unit in stereo is AuDelay itself; XR has up to four.
//
// A unit is the delay network: three golden-ratio "pre" echoes (0.618 T, 0.236 T, 0.146 T) each feeding its own
// recirculating loop (T, 0.618 T, 0.382 T); DENSITY fades the second and third streams in and, above 75 %, feeds the
// loops into each other (a cloud); REGEN the loops' gain (the three decay alike a second); MOD three slow sines on the
// loops' read heads, left against right; PAN an auto-pan on each loop's output; LO-FI a clipper and band limits on
// the unit's wet; MIX the wet's level (the dry stays whole). Time 0.2 .. 16 s: moved, the heads glide like tape.
// Units and channels (as CLONE's): unit k of the ones on takes the channel pair (2k, 2k + 1) mod C. Each channel then
// takes its dry once and the wet of every unit playing it, OUT, and the plug-in's limiter (-3 dBFS, 12:1). A channel
// no unit plays passes untouched. A unit switched off stops listening (0.3 s) and its tails ring on.
// Memory: six lines a channel (48 s in all), about 17 MB a unit at 44.1 kHz, allocated when the module is built.
#include "attic_internal.hpp"
#include <cmath>
#include <cstring>
#include <vector>

namespace amalthea {
namespace attic {
namespace {

constexpr float PHI1 = 0x1.3c6ef4p-1f;     // 0.618034
constexpr float PHI2 = 0x1.87221ap-2f;     // 0.381966
constexpr float PHI3 = 0x1.e3779ep-3f;     // 0.236068
constexpr float LN1E3 = -0x1.ba18aap+2f;   // ln(0.001)
constexpr float DRIVE = 0x1.7d93c4p+1f;    // 10^(12/20) - 1
constexpr float M3DB = 0x1.6a77dep-1f;     // 10^(-3/20)
constexpr float PANCOMP = 0x1.a67040p-2f;  // 10^(3/20) - 1
constexpr float PR[3] = {0x1.69a360p-3f, 0x1.bc1dfap-4f, 0x1.640b10p-4f};   // pan rates of loops D, E, F
constexpr float MR[3] = {0x1.22680ap-3f, 0x1.4b5dccp-3f, 0x1.74538ep-3f};   // mod sines' base rates (Hz)
constexpr float TWOPI = 0x1.921fb6p+2f;
constexpr float FB = 0x1.eb851ep-1f;       // 0.96
constexpr int Units = 4;

inline float exp10_(float x) {
#if defined(__APPLE__)
  return __exp10f(x);
#elif defined(__GLIBC__)
  return exp10f(x);
#else
  return std::pow(10.0f, x);
#endif
}
inline bool approxEqual(float a, float b) {
  if (!std::isfinite(a) || !std::isfinite(b)) return a == b;
  const float d = std::fabs(a - b);
  if (d <= 0x1p-126f) return true;
  return d <= std::fmax(std::fabs(a), std::fabs(b)) * 0x1p-23f;
}
inline float wrap1(float ph) { return ph < 1.0f ? ph : ph + -1.0f; }
// The plug-in's snapping: a value to its 0.1 step from the range's start.
inline float snap(float v, float lo, float hi) {
  v = std::fma(0x1.99999ap-4f, std::floor((v - lo) / 0x1.99999ap-4f + 0.5f), lo);
  if (!(v > lo)) return lo;
  return v >= hi ? hi : v;
}

// A linear ramp (the plug-in's smoother: a target within a float's breadth is no change).
struct Smooth {
  float cur = 0, target = 0, step = 0;
  int countdown = 0, steps = 0;
  void set(float v) {
    if (approxEqual(v, target)) return;
    if (steps <= 0) { cur = target = v; countdown = 0; return; }
    target = v; countdown = steps; step = (target - cur) / float(unsigned(steps));
  }
  float next() {
    if (countdown <= 0) return target;
    --countdown;
    cur = countdown == 0 ? target : step + cur;
    return cur;
  }
  void settle() { cur = target; countdown = 0; }
};
// A delay line read with linear interpolation, its delay chasing the one asked over ~10 ms (tape-like glides).
struct Line {
  std::vector<float> buf;
  int size = 0, w = 0;
  Smooth d;
  void init(int n, int ramp) {
    if (int(buf.size()) != n) buf.assign(size_t(n), 0.f); else std::fill(buf.begin(), buf.end(), 0.f);
    size = n; w = n - 1; d = Smooth(); d.steps = ramp;
  }
  void clear() { std::fill(buf.begin(), buf.end(), 0.f); w = size - 1; d = Smooth(); }
  void write(float x) { w = (w + 1 < size) ? w + 1 : 0; buf[size_t(w)] = x; }
  float read(float delay) {
    double dd = std::fmin(double(size), double(delay));
    dd = std::fmax(dd, 0.0);
    d.set(float(dd));
    const float c = d.next();
    const int i = int(c);
    int a = w - i;
    if (a < 0) a += size;
    const int b = a + (a > 0 ? 0 : size) - 1;
    const float x = buf[size_t(a)];
    return std::fma(c - float(i), buf[size_t(b)] - x, x);
  }
};
// The plug-in's state-variable filters (low-pass and high-pass on the wet).
struct Svf {
  double sr = 44100;
  float g = 0, h = 0, R2 = 0, res = 0.70710677f, s1[2] = {0, 0}, s2[2] = {0, 0};
  int type = 0;
  void setCutoff(float fc) {
    g = float(std::tan((double(fc) * 3.141592653589793) / sr));
    R2 = 1.0f / res;
    h = float(1.0 / ((double(R2 * g) + 1.0) + double(g * g)));
  }
  float tick(float x, int ch) {
    const float t = std::fma(-s1[ch], g + R2, x);
    const float hp = h * (t - s2[ch]);
    const float bp = std::fma(hp, g, s1[ch]);
    s1[ch] = std::fma(hp, g, bp);
    const float lp = std::fma(bp, g, s2[ch]);
    s2[ch] = std::fma(bp, g, lp);
    return type == 2 ? hp : type == 1 ? bp : lp;
  }
};

// One unit: the network on a pair, up to its wet (after LO-FI), and its MIX and active gains.
struct Unit {
  float sr = 44100;
  Smooth pActive, pDensity, pTime, pRegen, pMix, pLoFi, pMod, pPan;
  float vDensity = 0, vTime = 0, vRegen = 0, vLoFi = 0;
  bool fTime = true, fLoFi = true, fDens = true;
  Smooth gA, gB, gC, gX, sA, sB, sC, sD, sE, sF, fbD, fbE, fbF, rD, rE, rF;
  Line A[2], B[2], C[2], D[2], E[2], F[2];
  float fb[3][2] = {};
  float modAux[3] = {}, modPh[3] = {}, panAux[3] = {}, panPh[3] = {};
  Svf lp, hp;
  float since = 1e9f;   // seconds since anything was fed into its lines (a unit off is run while it can still ring)
  // How long what was fed last can still be heard: the first loop's way down 60 dB (REGEN), twice over for the
  // cloud's cross-feed, after its first echo.
  float ringSeconds() const {
    const float T = vTime > 0 ? vTime : 16000.f, r = vRegen;
    const float rt = r > 0.f ? (T * LN1E3) / std::log(r * FB) : 0.f;
    return (1.618034f * T + 2 * rt) * 0.001f + 1.f;
  }

  void prepare(double rate) {
    sr = float(rate);
    const int p3 = int(rate * 0.30000001192092896), p6 = int(rate * 0.6000000238418579);
    for (Smooth *s : {&pActive, &pDensity, &pRegen, &pMix, &pPan}) { *s = Smooth(); s->steps = p3; }
    for (Smooth *s : {&pTime, &pMod, &pLoFi}) { *s = Smooth(); s->steps = p6; }
    const int d3 = int(std::floor(double(sr) * 0.30000001192092896));
    for (Smooth *s : {&sA, &sB, &sD, &sE, &gA, &gB, &gC, &gX, &fbD, &fbE, &fbF, &rD, &rE, &rF}) { *s = Smooth(); s->steps = d3; }
    sC = Smooth(); sF = Smooth();
    const int ramp = int(std::floor(double(sr) * 0.009999999776482582));
    auto len = [&](double secs) { return int(std::ceil(secs * rate)) + 256; };
    for (int c = 0; c < 2; ++c) {
      A[c].init(len(9.9), ramp); B[c].init(len(3.8), ramp); C[c].init(len(2.36), ramp);
      D[c].init(len(16.03), ramp); E[c].init(len(9.9), ramp); F[c].init(len(6.12), ramp);
    }
    vDensity = vTime = vRegen = vLoFi = 0;
    std::memset(fb, 0, sizeof fb);
    std::memset(modAux, 0, sizeof modAux); std::memset(modPh, 0, sizeof modPh);
    std::memset(panAux, 0, sizeof panAux); std::memset(panPh, 0, sizeof panPh);
    fTime = fLoFi = fDens = true;
    lp = Svf(); hp = Svf(); lp.type = 0; hp.type = 2;
    for (Svf *f : {&lp, &hp}) f->sr = rate;
    lp.setCutoff(10000.f); hp.setCutoff(200.f);
    since = 1e9f;
  }
  // The block's values (native: ms, fractions) become the smoothers' targets, as the plug-in reads its parameters.
  void targets(float active, float timeMs, float density, float regen, float mix, float lofi, float mod, float pan) {
    pActive.set(active); pDensity.set(density); pTime.set(timeMs); pRegen.set(regen);
    pMix.set(mix); pLoFi.set(lofi); pMod.set(mod); pPan.set(pan);
  }
  // One frame: in (L, R) -> its wet at -3 dB (out) and the mix's gain on it (mix², into mix2); a: its active gain now.
  void frame(const float in[2], float out[2], float &mix2Out, float &aOut) {
    const float a = pActive.next();
    const float d = pDensity.next();
    if (d != vDensity) { vDensity = d; fDens = true; }
    const float T = pTime.next();
    if (T != vTime) { vTime = T; fTime = true; }
    const float r = pRegen.next();
    if (r != vRegen) { vRegen = r; fTime = true; }
    const float mix = pMix.next();
    const float l = pLoFi.next();
    if (l != vLoFi) { vLoFi = l; fLoFi = true; }
    const float m = pMod.next();
    const float pv = pPan.next();
    const float panSq = pv * pv;
    if (fTime) {
      fTime = false;
      const float TD = (T / 1000.0f) * sr;
      sD.set(TD); sE.set(TD * PHI1); sF.set(TD * PHI2);
      const float P = sr * ((T * PHI1) / 1000.0f);
      sA.set(P); sB.set(P * PHI2); sC.set(P * PHI3);
      fbD.set(r * FB);
      const float T1 = T * PHI1, T2 = T * PHI2;
      if (r > 0.f) {
        const float rt = (T * LN1E3) / std::log(r * FB);   // the time (ms) loop D takes to fall 60 dB
        fbE.set(std::exp((T1 * LN1E3) / rt));
        fbF.set(std::exp((T2 * LN1E3) / rt));
      } else { fbE.set(0.f); fbF.set(0.f); }
      rD.set((1.0f / (T * 0.001f)) * PR[0]);
      rE.set((1.0f / (T1 * 0.001f)) * PR[1]);
      rF.set((1.0f / (T2 * 0.001f)) * PR[2]);
    }
    if (fLoFi) {
      fLoFi = false;
      if (l >= 0.f) { lp.setCutoff(std::fma(std::sqrt(l), -9000.0f, 10000.0f)); hp.setCutoff(std::fma(l * l, 100.0f, 100.0f)); }
    }
    if (fDens) {   // (never cleared: re-evaluated each frame, as the plug-in does)
      gA.set(1.f);
      if (d >= 0.5f || std::isnan(d)) {
        gB.set(1.f);
        if (d < 0.75f) { gC.set((d + -0.5f) * 4.0f); gX.set(0.f); }
        else { gC.set(1.f); gX.set((d + -0.75f) * 4.0f); }
      } else { gB.set(d + d); gC.set(0.f); gX.set(0.f); }
    }
    const float ga = gA.next(), gb = gB.next(), gc = gC.next(), gx = gX.next();
    const float wa = ga * a, wb = a * gb, wc = a * gc;
    if (a > 0.f && (in[0] != 0.f || in[1] != 0.f)) since = 0;
    for (int c = 0; c < 2; ++c) A[c].write(in[c] * wa);
    for (int c = 0; c < 2; ++c) B[c].write(in[c] * wb);
    for (int c = 0; c < 2; ++c) C[c].write(in[c] * wc);
    const float da = sA.next(), db = sB.next(), dc = sC.next();
    float tapA[2], tapB[2], tapC[2];
    for (int c = 0; c < 2; ++c) tapA[c] = A[c].read(da);
    for (int c = 0; c < 2; ++c) tapB[c] = B[c].read(db);
    for (int c = 0; c < 2; ++c) tapC[c] = C[c].read(dc);
    float off[3][2] = {{0, 0}, {0, 0}, {0, 0}};
    if (m > 0.f) {   // MOD: three sines, their rates wobbling over 20 s, left against right, up to +-5 ms
      const float h = m * 0.5f;
      float s[3];
      for (int k = 0; k < 3; ++k) {
        float rate = MR[k];
        if (h > 0.f) {
          modAux[k] = wrap1(0.05f / sr + modAux[k]);
          rate = std::fma(((std::sin(modAux[k] * TWOPI) + 1.0f) * -0.5f) * MR[k], 0.25f, MR[k]);
          if (rate < 0.f) rate = 0.f;
        }
        modPh[k] = wrap1(rate / sr + modPh[k]);
        s[k] = std::sin(modPh[k] * TWOPI);
      }
      const float depth = (sr * 0.01f) * 0.5f;
      for (int k = 0; k < 3; ++k) { off[k][0] = m * (depth * s[k]); off[k][1] = m * -(s[k] * depth); }
    }
    const float prate[3] = {rD.next(), rE.next(), rF.next()};
    const float comp = std::fma(panSq, PANCOMP, 1.0f);
    Line *loop[3] = {D, E, F};
    const float *feed[3] = {tapA, tapB, tapC};
    Smooth *base[3] = {&sD, &sE, &sF};
    Smooth *gain[3] = {&fbD, &fbE, &fbF};
    float y[3][2], g[3];
    for (int k = 0; k < 3; ++k) {
      for (int c = 0; c < 2; ++c) loop[k][c].write(feed[k][c] + fb[k][c]);
      const float b = base[k]->next();
      for (int c = 0; c < 2; ++c) y[k][c] = loop[k][c].read(off[k][c] + b);
      g[k] = gain[k]->next();
      for (int c = 0; c < 2; ++c) fb[k][c] = y[k][c] * g[k];
      if (panSq > 0.f) {   // PAN: this loop's output swung across, at a rate its period sets
        float rate = prate[k];
        panAux[k] = wrap1(0.05f / sr + panAux[k]);
        rate = std::fma(rate * ((std::sin(panAux[k] * TWOPI) + 1.0f) * -0.5f), 0.25f, rate);
        if (rate < 0.f) rate = 0.f;
        panPh[k] = wrap1(rate / sr + panPh[k]);
        const float u = (std::sin(panPh[k] * TWOPI) + 1.0f) * 0.5f, v = 1.0f - u;
        y[k][0] = std::fma(y[k][0] * -u, panSq, y[k][0]) * comp;
        y[k][1] = std::fma(y[k][1] * -v, panSq, y[k][1]) * comp;
      }
    }
    const float q = a * gx;   // DENSITY above 75 %: E into D, F into E
    if (q > 0.f) {
      const float amt = (q * M3DB) * 0.5f;
      for (int c = 0; c < 2; ++c) {
        fb[0][c] = std::fma(g[0] * y[1][c], amt, fb[0][c]);
        fb[1][c] = std::fma(g[1] * y[2][c], amt, fb[1][c]);
      }
    }
    float w[2];
    for (int c = 0; c < 2; ++c) w[c] = ((tapA[c] + y[0][c]) + (tapB[c] + y[1][c])) + (tapC[c] + y[2][c]);
    if (l > 0.f) {   // LO-FI: the clipper, blended in under a quarter
      const float k = std::pow(l, 3.0f);
      const float drv = std::fma(k, DRIVE, 1.0f);
      float z[2];
      for (int c = 0; c < 2; ++c) { z[c] = w[c] * drv; z[c] = z[c] / (std::fabs(z[c]) + 1.0f); }
      if (k < 0.25f) { const float mm = k * 4.0f, dry = 1.0f - mm; for (int c = 0; c < 2; ++c) w[c] = std::fma(z[c], mm, w[c] * dry); }
      else { w[0] = z[0]; w[1] = z[1]; }
    }
    for (int c = 0; c < 2; ++c) w[c] = lp.tick(w[c], c);
    for (int c = 0; c < 2; ++c) w[c] = hp.tick(w[c], c);
    mix2Out = mix * mix;
    out[0] = w[0] * M3DB;
    out[1] = w[1] * M3DB;
    aOut = a;
  }
};

enum XrParam { VActive, VTime, VDensity, VRegen, VLoFi, VMod, VPan, VMix, VOut, VDryWet };

class XrModule final : public Module {
public:
  void prepare(double rate, int channels) override {
    C = std::clamp(channels, 1, MaxChannels);
    fs = rate;
    for (auto &u : unit) u.prepare(rate);
    const int p3 = int(rate * 0.30000001192092896);
    for (auto &o : outGain) { o = Smooth(); o.steps = p3; }
    env.fill(0.f); last.fill(0.f);
    thr = exp10_(-3.0f * 0.05f); thrInv = 1.0f / thr; ratioInv = 1.0f / 12.0f;
    cRel = float(std::exp((-6283.185307179586 / rate) / double(10.0f)));
    for (auto &b : was) b = false;
    dryWet = -1;
  }
  void block(ParamSource &P, Bus &io) override {
    const auto &def = atticKind(AkXr);
    auto slot = [&](int p, int u) { return atticSlot(def, p, u); };
    const int n = io.n;
    // the units on, in order: unit k of them on the pair (2k, 2k + 1) mod C
    int order[Units], on = 0;
    for (int u = 0; u < Units; ++u) {
      const bool act = P.on(slot(VActive, u), u);
      if (act) order[on++] = u;
      was[u] = act;
    }
    int rank[Units];
    for (int u = 0; u < Units; ++u) rank[u] = -1;
    for (int k = 0; k < on; ++k) rank[order[k]] = k;
    // the channels some unit plays (an off unit ringing keeps the pair it had)
    bool played[MaxChannels] = {};
    for (int u = 0; u < Units; ++u) {
      if (rank[u] >= 0) pairOf[u] = rank[u];
      else if (unit[u].since > unit[u].ringSeconds()) continue;
      played[(2 * pairOf[u]) % C] = played[(2 * pairOf[u] + 1) % C] = true;
    }
    float acc[MaxChannels][Block];         // each channel's dry with every unit's wet on it (the plug-in's fma, unit by unit)
    for (int c = 0; c < C; ++c) std::copy(io.ch[c], io.ch[c] + n, acc[c]);
    float act[MaxChannels][Block] = {};   // (the most active unit playing the channel: OUT is applied by it)
    for (int u = 0; u < Units; ++u) {
      auto &U = unit[u];
      const bool live = rank[u] >= 0;
      if (!live && U.since > U.ringSeconds()) continue;
      const float timeMs = snap(P.value(slot(VTime, u), u) * 1000.f, 200.f, 16000.f);
      auto pct = [&](int p) { return snap(std::clamp(P.value(slot(p, u), u), 0.f, 1.f) * 100.f, 0.f, 100.f) * 0.01f; };
      U.targets(live ? 1.f : 0.f, timeMs, pct(VDensity), pct(VRegen), pct(VMix), pct(VLoFi), pct(VMod), pct(VPan));
      const int cl = (2 * pairOf[u]) % C, cr = (2 * pairOf[u] + 1) % C;
      for (int i = 0; i < n; ++i) {
        const float in[2] = {io.ch[cl][i], io.ch[cr][i]};
        float o[2], m2 = 0, a = 0;
        U.frame(in, o, m2, a);
        if (cl == cr) acc[cl][i] = std::fma(m2, 0.5f * (o[0] + o[1]), acc[cl][i]);
        else { acc[cl][i] = std::fma(m2, o[0], acc[cl][i]); acc[cr][i] = std::fma(m2, o[1], acc[cr][i]); }
        act[cl][i] = std::max(act[cl][i], a); act[cr][i] = std::max(act[cr][i], a);
      }
      U.since += float(n) / float(fs);
    }
    // each channel: its dry once, the wet, OUT (by how active its units are), the limiter; ATTIC's MIX after
    const float outDb = std::clamp(P.value(slot(VOut, 0), 0), -12.f, 6.f);
    const float og = outDb <= -100.f ? 0.f : exp10_(snap(outDb, -12.f, 6.f) * 0.05f);
    const float dw = std::clamp(P.value(slot(VDryWet, 0), 0), 0.f, 1.f), dw0 = dryWet < 0 ? dw : dryWet;
    dryWet = dw;
    for (int c = 0; c < C; ++c) {
      if (!played[c]) continue;
      auto &O = outGain[size_t(c)];
      O.set(og);
      for (int i = 0; i < n; ++i) {
        const float x = io.ch[c][i], a = act[c][i], g = O.next();
        const float G = std::fma(g, a, 1.0f - a);
        const float pre = G * acc[c][i];
        const float lev = std::fabs(pre);
        env[size_t(c)] = std::fma(lev > env[size_t(c)] ? 0.f : cRel, env[size_t(c)] - lev, lev);
        float gl = 1.0f;
        if (!(env[size_t(c)] < thr)) gl = std::pow(env[size_t(c)] * thrInv, ratioInv + -1.0f);
        float y = pre * gl;
        if (!(std::fabs(y) < INFINITY)) y = last[size_t(c)];
        last[size_t(c)] = y;
        if (dw < 1.f || dw0 < 1.f) { const float m = dw0 + (dw - dw0) * float(i + 1) / float(n); y = x + m * (y - x); }
        io.ch[c][i] = y;
      }
    }
  }

private:
  double fs = 44100;
  int C = 2;
  Unit unit[Units];
  int pairOf[Units] = {0, 1, 2, 3};
  bool was[Units] = {};
  std::array<Smooth, MaxChannels> outGain{};
  std::array<float, MaxChannels> env{}, last{};
  float thr = 0, thrInv = 0, ratioInv = 0, cRel = 0, dryWet = -1;
};
} // namespace
std::unique_ptr<Module> makeXr() { return std::make_unique<XrModule>(); }
} // namespace attic
} // namespace amalthea
