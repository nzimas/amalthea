// PHASE: ATTIC's recreation of Audio Damage PhaseThree (3.1.0), from our own study of the plug-in
// (~/tools/ph3_re/spec/*.md, our words) and its reference implementation (~/tools/ph3_re/impl, ours), which matches the
// plug-in bit for bit. One unit in stereo is PhaseThree itself; PHASE has up to eight (docs/PHASE.md).
//
// A unit is a whole PhaseThree: two generators (square, or the "sine" that is a half triangle), two phasers A and B
// (6 or 12 first-order allpasses, feedback through an 11 kHz low-pass, 50/50 with the input), their sweeps smoothed and
// read from a 4001-point table every eight samples; B fed from A's input, A's output or its own (IN A, OUT A, IN B).
// Units and channels (as CLONE's): unit k of the ones on takes the channel pair (2k, 2k + 1) mod C; its SPREAD reaches the
// other channels, left ones from its left, right ones from its right. Each has its own generator rates and depths.
#include "attic_internal.hpp"
#include <cmath>
#include <cstring>

namespace amalthea {
namespace attic {
namespace {

#if defined(__APPLE__)
extern "C" float __exp10f(float);
inline float exp10f_(float x) { return __exp10f(x); }
inline void sincos_(float w, float &s, float &c) { const struct __float2 sc = __sincosf_stret(w); s = sc.__sinval; c = sc.__cosval; }
#else
inline float exp10f_(float x) { return std::pow(10.0f, x); }
inline void sincos_(float w, float &s, float &c) { s = std::sin(w); c = std::cos(w); }
#endif
inline float bits(uint32_t u) { float f; std::memcpy(&f, &u, 4); return f; }
inline double dbits(uint64_t u) { double d; std::memcpy(&d, &u, 8); return d; }
const float kPiOver44k = bits(0x38956592);   // pi / 44100: the allpasses' corners are PhaseThree's at 44.1 kHz always
const float kQ = bits(0x3f34fdf4);           // 0.707
constexpr double kTwoPi = 6.283185307179586, kPi = 3.141592653589793;
constexpr int Units = 8, NP = 18;

// PhaseThree's parameters (its ids 0..17), as its code receives them: snapped to their steps.
struct PDesc { float a, b, step, def; };
const PDesc kP[NP] = {
  {1, 10, 0.01f, 1}, {0, 1, 1, 0}, {0, 1, 1, 0}, {1, 10, 0.01f, 1}, {0, 1, 1, 0}, {0, 1, 1, 0}, {0, 1, 1, 0},
  {1, 10, 0.01f, 1}, {0, 10, 0.01f, 0}, {0, 1, 1, 0}, {0, 1, 1, 0}, {0, 1, 1, 0}, {0, 2, 1, 0}, {1, 10, 0.01f, 1},
  {0, 10, 0.01f, 0}, {0, 2, 1, 0}, {0, 1, 1, 0}, {0, 1, 0.01f, 0},
};
// The order PhaseThree applies a state in (its ids sorted as strings): PHASE's first values arrive so.
const int kLexOrder[NP] = {0, 1, 10, 11, 12, 13, 14, 15, 16, 17, 2, 3, 4, 5, 6, 7, 8, 9};
// Its birth: the factory preset "01 Slow Burn".
const float kBirth[NP] = {1.63f, 1, 1, 2.65f, 1, 1, 1, 10, 7.08f, 1, 1, 0, 2, 8.34f, 7.64f, 1, 1, 0};
// PHASE's ids for them.
const char *const kIds[NP] = {"gen1_rate_", "gen1_ctrl", "gen1_shape", "gen2_rate_", "gen2_shape", "a_active", "a_stages", "depth_a_",
                              "a_feedback", "a_sweep", "b_active", "b_stages", "b_input", "depth_b_", "b_feedback", "b_sweep",
                              "b_dir", "mod"};

float snap(int id, float v) {
  const PDesc &d = kP[id];
  if (d.step > 0.f) v = d.a + d.step * std::floor((v - d.a) / d.step + 0.5f);
  if (v <= d.a || d.b <= d.a) return d.a;
  return v >= d.b ? d.b : v;
}
float from01(int id, float p) { const PDesc &d = kP[id]; p = p < 0.f ? 0.f : (p > 1.f ? 1.f : p); return snap(id, d.a + p * (d.b - d.a)); }
float to01(int id, float v) { const PDesc &d = kP[id]; const float q = (snap(id, v) - d.a) / (d.b - d.a); return q < 0.f ? 0.f : (q > 1.f ? 1.f : q); }

// ---- the building blocks
struct BQ {   // the RBJ biquad, a tiny alternating offset against denormals
  float a1 = 0, a2 = 0, b0 = 0, b1 = 0, b2 = 0, x1 = 0, x2 = 0, y1 = 0, y2 = 0, d = 9.99999996e-13f;
  void design(bool high, float f, float q, float rate) {
    const float w = float((double(f) * kTwoPi) / double(rate));
    float s, c; sincos_(w, s, c);
    const float alpha = s * std::sinh(1.f / (q + q)), k = 1.f / (alpha + 1.f);
    a1 = (c * -2.f) * k;
    a2 = (1.f - alpha) * k;
    if (high) { b0 = ((c + 1.f) * 0.5f) * k; b1 = (-1.f - c) * k; }
    else { b0 = k * ((1.f - c) * 0.5f); b1 = (1.f - c) * k; }
    b2 = b0;
  }
  float run(float x) {
    float y = b0 * x;
    y = y + b1 * x1; y = y + b2 * x2; y = y - y1 * a1; y = y - a2 * y2;
    x2 = x1; x1 = x;
    y2 = y1 + d; d = -d;
    y1 = y;
    return y;
  }
};
struct LP1 {   // first-order low-pass, bilinear, in double
  double a1 = 0, b0 = 0, b1 = 0;
  float x1 = 0, y1 = 0;
  void design(float f, float rate) {
    const double w = double(f) * kTwoPi, wc = w / std::tan((double(f) * kPi) / double(rate));
    a1 = (w - wc) / (w + wc);
    b0 = b1 = w / (w + wc);
  }
  float run(float x) {
    double acc = b0 * double(x);
    acc = acc + b1 * double(x1);
    acc = acc - a1 * double(y1);
    const float y = float(acc);
    uint32_t u; std::memcpy(&u, &y, 4);
    y1 = (u & 0x7f800000u) ? y : 0.f;
    x1 = x;
    return y;
  }
};
// The corner table (shared, read only): a quartic from 216 Hz to 11.4 kHz across the sweep.
struct Table {
  float t[4001];
  Table() {
    for (int i = 0; i < 4000; ++i) {
      const double u = i / 4000.0;
      double v = u * (u * (u * (u * dbits(0xc0d66c40a3d70a3dULL))));
      v = u * (u * (u * dbits(0x40e31dd06a7ef9dbULL))) + v;
      v = v + u * (u * dbits(0xc0c10e63a5e353f8ULL));
      v = u * dbits(0x40ad0b15c28f5c29ULL) + v;
      v = v + dbits(0x406b1034acaff6d3ULL);
      t[i] = float(v);
    }
    t[4000] = bits(0x4631fb18);
  }
};
const Table &table() { static const Table t; return t; }

struct Phasor {
  struct Stage { float a = 0, x1 = 0, y1 = 0, freq = 500.f; };
  Stage st[12];
  float g = 0, o = 0, m = 0, mt = 0.5f, cm = 0;
  bool twelve = false;
  BQ fb;
  LP1 lp;
  void init(float gSR) {
    for (Stage &s : st) { const float t = std::tan(500.f * kPiOver44k); s.freq = 500.f; s.a = (t + -1.f) / (t + 1.f); s.x1 = s.y1 = 0.f; }
    fb.design(false, 11000.f, kQ, 44100.f);
    lp.design(18000.f, 44100.f);
    twelve = false;
    sweep(0.f);
    m = 0.f; mt = 0.5f; g = 0.f; o = 0.f;
    cm = float(std::exp(-1.0 / double(gSR * 0.01f)));
  }
  void setFreq(float f) {
    if (st[0].freq != f) {
      st[0].freq = f;
      const float t = std::tan(f * kPiOver44k);
      st[0].a = (t + -1.f) / (t + 1.f);
    }
    for (int i = 1; i < 12; ++i) st[i].a = st[0].a;
  }
  void sweep(float pos) {
    const float x = ((pos + 1.f) * 0.5f) * 4000.f;
    const int i = int(x);
    const float fr = x - float(i);
    const float *T = table().t;
    setFreq((1.f - fr) * T[i] + fr * T[i + 1]);
  }
  float run(float x) {
    m = (m - mt) * cm + mt;
    const float e = fb.run(o * g);
    float v = x - e;
    for (int k = twelve ? 11 : 5; k >= 0; --k) {
      Stage &s = st[k];
      float y = s.a * v;
      y = y + s.x1;
      y = y - s.a * s.y1;
      s.x1 = v; s.y1 = y;
      v = y;
    }
    o = v;
    const float y = lp.run(v);
    return (1.f - m) * x + m * y;
  }
};
struct Gen {
  float rate = 0, inc = 0, p = 0, pw = 0.001f, c1 = 0, c2 = 0;
  int shape = 2;
  float tick() {
    p = p + inc;
    while (p > 1.f) p = p + -1.f;
    switch (shape) {
      case 2: return (pw <= p) ? (1.f - p) * c2 + -1.f : c1 * p + -1.f;   // (before a shape is set: a ramp)
      case 71: return p < 0.5f ? 1.f : -1.f;
      case 72: return p >= 0.5f ? 1.f - (p + p) : (p + p) + -1.f;
      default: return 0.f;
    }
  }
};

struct Lin {
  float cur = 1, target = 1, step = 0;
  int countdown = 1, len = 0;
  void set(float x) {
    if (std::fabs(x - target) < 1.1920929e-07f) return;
    if (len < 1) { cur = x; target = x; countdown = 1; return; }
    target = x; countdown = len; step = (x - cur) / float(len);
  }
  float next() {
    if (countdown <= 0) return target;
    if (--countdown == 0) cur = target; else cur = step + cur;
    return cur;
  }
};

// ---- a unit: one PhaseThree
struct Voice {
  float stored[NP], unnorm[NP];
  bool pending[NP];
  float gSR = 44100.f, gRecip = 1.f / 44100.f;
  Phasor A, B;
  BQ hpA, hpB, lpA, lpB;
  Gen g1, g2;
  float sA = 0, sB = 0, tA = 0, tB = 0, cs = 0;
  float mod = -1.f;   // (PhaseThree leaves it unset until Mod moves: -1, as heard)
  int a = 0, b = 1;   // its channels
  float gain = 1;
  Lin level;

  void birth() {   // a new PhaseThree: its state, then its first preset
    for (int i = 0; i < NP; ++i) { stored[i] = kP[i].def; unnorm[i] = kP[i].def; pending[i] = true; }
    gSR = 44100.f; gRecip = 1.f / 44100.f;
    A.init(gSR); B.init(gSR);
    lpA.design(false, 18000.f, kQ, 44100.f); lpB = lpA;
    hpA.design(true, 20.f, kQ, 44100.f); hpB = hpA;
    for (Gen *g : {&g1, &g2}) { g->pw = 0.001f; g->shape = 2; g->c1 = 2.f / g->pw; g->c2 = 2.f / (1.f - g->pw); g->rate = 0.f; setRate(*g, 0.01f); }
    cs = float(std::exp(-1.0 / double(gSR * bits(0x3ae56042))));
    sA = sB = tA = tB = 0;
    mod = -1.f;
    load(kBirth);
  }
  void load(const float *x) {   // a whole state, as PhaseThree loads a preset
    for (int id : kLexOrder) {
      if (x[id] == unnorm[id]) continue;
      deliver(id, from01(id, to01(id, x[id])));
    }
  }
  void prepare(double sr) {
    const float r = float(sr);
    gRecip = 1.f / r; gSR = r;
    for (Phasor *p : {&A, &B}) p->cm = float(std::exp(-1.0 / double(gSR * 0.01f)));
    A.mt = norm(5) == 0.f ? 0.f : 0.5f;
    B.mt = norm(10) == 0.f ? 0.f : 0.5f;
    cs = float(std::exp(-1.0 / double(bits(0x3ae56042) * gSR)));
  }
  float norm(int id) const { return to01(id, stored[id]); }
  void set(int id, float x) { deliver(id, from01(id, to01(id, x))); }
  void deliver(int id, float st) {
    stored[id] = st;
    const float v = from01(id, to01(id, st));
    if (v == unnorm[id] && !pending[id]) return;
    unnorm[id] = v;
    pending[id] = false;
    changed(id, v);
  }
  void setRate(Gen &g, float rate) {
    if (g.rate == rate) return;
    g.rate = rate;
    g.inc = gRecip * rate;
  }
  void changed(int id, float v) {
    switch (id) {
      case 0: if (norm(1) == 1.f) setRate(g1, (std::pow(v - 1.f, 3.f) * bits(0x3cdd2f1b) + bits(0x3c23d70a)) * 8.f); break;
      case 1: setRate(g1, (norm(1) == 0.f ? norm(17) : unnorm[0]) * 8.f); break;
      case 2: g1.shape = (1.f - v <= 0.f) ? 72 : 71; break;
      case 4: g2.shape = (1.f - v <= 0.f) ? 72 : 71; break;
      case 3: setRate(g2, (std::pow(v - 1.f, 3.f) * bits(0x3cdd2f1b) + bits(0x3c23d70a)) * 8.f); break;
      case 5: A.mt = (v == 0.f) ? 0.f : 0.5f; break;
      case 10: B.mt = (v == 0.f) ? 0.f : 0.5f; break;
      case 6: A.twelve = v != 0.f; break;
      case 11: B.twelve = v != 0.f; break;
      case 8: A.g = float(double(v) * 0.09); break;
      case 14: B.g = float(double(v) * 0.09); break;
      case 17:
        mod = (v + v) + -1.f;
        if (norm(1) == 0.f) setRate(g1, (std::pow(v, 3.f) * bits(0x419feb85) + bits(0x3c23d70a)) * 8.f);
        break;
      default: break;   // (7, 9, 12, 13, 15, 16: read as it runs)
    }
  }
  // In place: L, R (R == L: mono). Eight samples a tick; a block's tail past its last eight passes dry (as PhaseThree).
  void process(float *L, float *R, int n, bool mono) {
    const float depthA = float(double(unnorm[7]) * 0.0999), depthB = float(double(unnorm[13]) * 0.0999);
    const float wA = (1.f - unnorm[9] != 0.f) ? 0.f : 1.f, wAm = (1.f - unnorm[9] != 0.f) ? 1.f : 0.f;
    const float dir = (unnorm[16] == 0.f) ? -1.f : 1.f;
    const int bs = int(unnorm[15]);
    const float wB1 = bs == 0 ? dir : 0.f, wB2 = bs == 1 ? dir : 0.f, wBm = bs == 2 ? dir : 0.f;
    int chunks = n >> 3; if (chunks == 0) chunks = 1;
    int left = n;
    for (int c = 0; c < chunks; ++c) {
      const float x1 = g1.tick(), x2 = g2.tick();
      tA = (wA * x1 + wAm * mod) * depthA;
      sA = (sA - tA) * cs + tA;
      A.sweep(sA);
      tB = ((wB1 * x1 + wB2 * x2) + wBm * mod) * depthB;
      sB = (sB - tB) * cs + tB;
      B.sweep(sB);
      const int len = left > 7 ? 8 : left;
      left = left > 7 ? left - 8 : left;
      const int k = int(unnorm[12]);
      for (int i = 0; i < len; ++i) {
        if (mono) {
          const float x = L[i];
          if (k == 0) { const float p = A.run(hpA.run(x)), q = B.run(hpB.run(x)); L[i] = lpA.run(p + q); }
          else if (k == 1) L[i] = lpB.run(B.run(A.run(hpA.run(x))));
          else L[i] = lpA.run(A.run(hpA.run(x)));
        } else {
          const float l = L[i], r = R[i];
          if (k == 0) { L[i] = lpA.run(A.run(hpA.run(l))); R[i] = lpB.run(B.run(hpB.run(l))); }
          else if (k == 1) { const float p = A.run(hpA.run(l)); L[i] = lpA.run(p); R[i] = lpB.run(B.run(p)); }
          else { L[i] = lpA.run(A.run(hpA.run(l))); R[i] = lpB.run(B.run(hpB.run(r))); }
        }
      }
      L += len; R += len;
    }
  }
};

class PhaseModule final : public Module {
public:
  void prepare(double rate, int channels) override {
    sr = rate;
    C = std::clamp(channels, 1, MaxChannels);
    const auto &d = atticKind(AkPhase);
    for (int i = 0; i < NP; ++i) {
      slot[i] = atticSlot(d, atticParamIndex(d, kIds[i]), 0);
      unit[i] = (d.params[atticParamIndex(d, kIds[i])].flags & ApfUnit) != 0;
    }
    sActive = atticSlot(d, atticParamIndex(d, "active_"), 0);
    sGain = atticSlot(d, atticParamIndex(d, "gain_"), 0);
    sSpread = atticSlot(d, atticParamIndex(d, "spread_"), 0);
    sLevel = atticSlot(d, atticParamIndex(d, "level"), 0);
    for (auto &x : v) { x.level.len = int(std::floor(sr * 0.005)); started[&x - v] = false; }
    gLevel.len = int(std::floor(sr * 0.005));
    first = true;
    (void)table();   // (the corner table made here, not on the audio thread)
  }

  void block(ParamSource &P, Bus &io) override {
    const int n = io.n;
#if defined(__aarch64__) && defined(__APPLE__)
    const uint64_t fpcr0 = __builtin_arm_rsr64("fpcr");
    __builtin_arm_wsr64("fpcr", fpcr0 | (1ULL << 24));   // denormals flushed, as the plug-in runs
#endif
    {
      const float l = P.value(sLevel, 0);
      gLevel.set(l > -40.f ? exp10f_(l * 0.05f) : 0.f);
      if (first) { gLevel.cur = gLevel.target; gLevel.countdown = 1; first = false; }
    }
    // the units on: their values (a new one is born with them: PhaseThree with this state loaded, then prepared)
    int run[Units], nr = 0;
    for (int u = 0; u < Units; ++u) {
      if (!P.on(sActive + u, u)) { started[u] = false; continue; }
      Voice &x = v[u];
      float val[NP];
      for (int i = 0; i < NP; ++i) val[i] = P.value(slot[i] + (unit[i] ? u : 0), u);
      const float gdb = P.value(sGain + u, u), g = gdb > -40.f ? exp10f_(gdb * 0.05f) : 0.f;
      if (!started[u]) {
        x.birth(); x.load(val); x.prepare(sr); started[u] = true;
        x.level.cur = x.level.target = g; x.level.countdown = 1;
      } else {
        for (int id : kLexOrder) if (from01(id, to01(id, from01(id, to01(id, val[id])))) != x.unnorm[id]) x.set(id, val[id]);
        x.level.set(g);
      }
      run[nr++] = u;
    }
    if (nr == 0) {
      for (int i = 0; i < n; ++i) gLevel.next();
      done(n);
      return;
    }
    // where each plays: the ones on take channel pairs in turn
    for (int j = 0; j < nr; ++j) { Voice &x = v[run[j]]; x.a = (2 * j) % C; x.b = C > 1 ? (2 * j + 1) % C : x.a; }
    float acc[MaxChannels][Block] = {}, weight[MaxChannels] = {};
    float l[Block], r[Block];
    for (int j = 0; j < nr; ++j) {
      const int u = run[j];
      Voice &x = v[u];
      const float reach = C > 2 ? std::clamp(P.value(sSpread + u, u), 0.f, 1.f) : 0.f;
      // what it hears: its pair (and, by its spread, the other channels on its side)
      for (int i = 0; i < n; ++i) {
        if (reach <= 0) { l[i] = io.ch[x.a][i]; r[i] = io.ch[x.b][i]; continue; }
        float sl = io.ch[x.a][i], sr2 = io.ch[x.b][i], wl = 1, wr = 1;
        for (int c = 0; c < C; ++c) {
          if (c == x.a || c == x.b) continue;
          if (c & 1) { sr2 += reach * io.ch[c][i]; wr += reach; } else { sl += reach * io.ch[c][i]; wl += reach; }
        }
        l[i] = sl / wl; r[i] = sr2 / wr;
      }
      x.process(l, C > 1 ? r : l, n, C == 1);
      for (int i = 0; i < n; ++i) {
        const float g = x.level.next();
        if (g != 1.f) { l[i] *= g; r[i] *= g; }
      }
      weight[x.a] += 1; acc2(acc[x.a], l, 1, n);
      if (x.b != x.a) { weight[x.b] += 1; acc2(acc[x.b], r, 1, n); }
      if (reach > 0)
        for (int c = 0; c < C; ++c) if (c != x.a && c != x.b) { weight[c] += reach; acc2(acc[c], (c & 1) ? r : l, reach, n); }
    }
    // a channel no unit plays passes; the others: what their units play, in proportion
    for (int c = 0; c < C; ++c) {
      if (weight[c] <= 0) continue;
      const float inv = weight[c] == 1.f ? 1.f : 1.f / weight[c];
      for (int i = 0; i < n; ++i) io.ch[c][i] = inv == 1.f ? acc[c][i] : acc[c][i] * inv;
    }
    for (int i = 0; i < n; ++i) {
      const float g = gLevel.next();
      if (g != 1.f) for (int c = 0; c < C; ++c) io.ch[c][i] *= g;
    }
    done(n);
#if defined(__aarch64__) && defined(__APPLE__)
    __builtin_arm_wsr64("fpcr", fpcr0);
#endif
  }

private:
  static void acc2(float *to, const float *x, float w, int n) {
    if (w == 1.f) for (int i = 0; i < n; ++i) to[i] += x[i];
    else for (int i = 0; i < n; ++i) to[i] += w * x[i];
  }
  void done(int) {}
  double sr = 48000;
  int C = 2;
  Voice v[Units];
  bool started[Units] = {};
  int slot[NP] = {}, sActive = 0, sGain = 0, sSpread = 0, sLevel = 0;
  bool unit[NP] = {};
  Lin gLevel;
  bool first = true;
};
} // namespace

std::unique_ptr<Module> makePhase() { return std::make_unique<PhaseModule>(); }
} // namespace attic
} // namespace amalthea
