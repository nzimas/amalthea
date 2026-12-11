// HOLE (docs/HOLE.md): our recreation of Audio Damage's Other Desert Cities, as an ATTIC processor. Written anew
// from our study of the plug-in (~/tools/odc_re/spec/*.md, in our own words) and measured against its renders;
// nothing of theirs is copied. ODC's own LFOs, envelope follower and tempo sync are ATTIC's modulators here.
//
// The frame (spec/infra.md): the channels fold into a stereo pair (even channels left, odd right), the raw input is
// kept for the dry; input balance; one of six algorithms runs on a shared 10 s stereo buffer (left = delay line 1,
// right = delay line 2); wet balance; each line's level, then its pan scaled by WIDTH; ODC's equal-power mix; the
// pair fans back out (left to even channels, right to odd).
#include "attic_internal.hpp"
#include <cstring>
namespace amalthea {
namespace attic {
namespace {
constexpr float Pi = 3.14159265f;
constexpr int Lines = 8;   // HOLE's delay lines (ODC had two)

// ------------------------------------------------------------------------------------------------ the parameters
struct Ids {
  int active, delay, gain, spread_, speed, taps, tap1;
  int algorithm, regen, mix, freeze, lowCut, highCut, saturation, spread, crossfeed, smoothing, reflect, color, random,
      regenPre, quantize, window, heads, repitch, grainPitch, pitchRandom, grainSize, scatter, regrain, dSize, dDiffusion,
      dRate, dDepth, dMix, dLowCut, inBalance, regenBalance, wetBalance, width;
  Ids() {
    const auto &d = atticKind(AkHole);
    auto s = [&](const char *id) { return atticSlot(d, atticParamIndex(d, id), 0); };
    active = s("active_"); delay = s("delay_"); gain = s("gain_"); spread_ = s("spread_"); speed = s("speed_"); taps = s("taps_");
    tap1 = s("tap1_");
    algorithm = s("algorithm"); regen = s("regen"); mix = s("mix"); freeze = s("freeze"); lowCut = s("low_cut");
    highCut = s("high_cut"); saturation = s("saturation"); spread = s("spread"); crossfeed = s("crossfeed");
    smoothing = s("smoothing"); reflect = s("reflect"); color = s("color"); random = s("random"); regenPre = s("regen_pre");
    quantize = s("quantize"); window = s("window"); heads = s("heads"); repitch = s("repitch"); grainPitch = s("grain_pitch");
    pitchRandom = s("pitch_random"); grainSize = s("grain_size"); scatter = s("scatter"); regrain = s("regrain");
    dSize = s("diffuse_size"); dDiffusion = s("diffusion"); dRate = s("diffuse_rate"); dDepth = s("diffuse_depth");
    dMix = s("diffuse_mix"); dLowCut = s("diffuse_low_cut"); inBalance = s("input_balance");
    regenBalance = s("regen_balance"); wetBalance = s("wet_balance"); width = s("width");
  }
  int unit(int slot0, int u) const { return slot0 + u; }   // a unit parameter's slot for line u
  int tap(int k, int u) const { return tap1 + k * Lines + u; }
};
const Ids &ids() { static const Ids i; return i; }

// ------------------------------------------------------------------------------------------------ the pieces
// A linear ramp restarted whenever its target changes (ODC's smoothed values).
struct Ramp {
  float v = 0, target = 0, step = 0;
  int left = 0;
  void set(float t, int len) {
    if (t == target) return;
    target = t; left = std::max(1, len); step = (t - v) / float(left);
  }
  void jump(float t) { v = target = t; left = 0; step = 0; }
  float next() {
    if (left > 0) { v += step; if (--left == 0) v = target; }
    return v;
  }
};
// ODC's balance law: unity at the centre, the far side turned down.
inline void balance(float p, float &gl, float &gr) {
  const float t = (std::clamp(p, -1.f, 1.f) + 1) * 0.5f;
  gl = 2 * std::min(1 - t, 0.5f); gr = 2 * std::min(t, 0.5f);
}
// The write path's soft clip: unchanged to 0.9, a parabola to 1.1, then 1.
inline float softClip(float x) {
  const float a = std::fabs(x);
  if (a < 0.9f) return x;
  const float y = a > 1.1f ? 1.f : -2.5f * a * a + 5.5f * a - 2.025f;
  return x < 0 ? -y : y;
}
// The forward 4-point Lagrange reader (spec/varispeed_multihead.md §1.8): nodes i .. i + 3 of a ring of n.
inline float lagrange(const float *b, int n, double pos) {
  int i = int(pos);
  const float f = float(pos - double(i));
  i = ((i % n) + n) % n;
  auto at = [&](int k) { k += i; return b[k >= n ? k - n : k]; };
  const float fm1 = f - 1, fm2 = f - 2, fm3 = f - 3;
  return -fm1 * fm2 * fm3 / 6 * at(0) + f * fm2 * fm3 / 2 * at(1) - f * fm1 * fm3 / 2 * at(2) + f * fm1 * fm2 / 6 * at(3);
}
// A TPT state-variable filter, 12 dB / octave, Butterworth.
struct Svf {
  float s1 = 0, s2 = 0, g = 0, h = 1;
  void tune(float fc, float fs) {
    g = std::tan(Pi * std::clamp(fc, 10.f, fs * 0.49f) / fs);
    h = 1 / (1 + 1.41421356f * g + g * g);
  }
  void clear() { s1 = s2 = 0; }
  float run(float x, bool low) {
    const float hp = (x - (1.41421356f + g) * s1 - s2) * h;
    const float bp = g * hp + s1;
    s1 = g * hp + bp;
    const float lp = g * bp + s2;
    s2 = g * bp + lp;
    return low ? lp : hp;
  }
};
// Quantize (infra §14): a speed or pitch ratio snapped Free / Semitone / Fifth / Octave, its sign kept.
float quantizeRatio(float r, int mode) {
  if (std::fabs(std::fabs(r) - 1) < 0.001f) return std::copysign(1.f, r);
  if (mode <= 0) return r;
  const float a = std::fabs(r);
  float q = a;
  if (mode == 1) q = a > 1e-6f ? std::exp2(std::round(12 * std::log2(a)) / 12) : 0;
  else {
    static const float fifth[] = {0, 0.125f, 0.166855f, 0.25f, 0.33371f, 0.5f, 0.66742f, 1, 1.498307f, 2};
    static const float octave[] = {0, 0.125f, 0.25f, 0.5f, 1, 2};
    const float *t = mode == 2 ? fifth : octave;
    const int n = mode == 2 ? 10 : 6;
    for (int i = 0; i + 1 < n; ++i)
      if (a >= t[i] && a <= t[i + 1]) { q = (a - t[i] < t[i + 1] - a) ? t[i] : t[i + 1]; break; }
  }
  return std::copysign(q, r);
}
// Park-Miller's multiplier with plain 32-bit wraparound (spec/granular.md §3).
struct Lcg {
  uint32_t s = 1337;
  float bi() { s *= 16807u; return float(int32_t(s)) * (1.f / 2147483648.f); }
  float uni() { s *= 16807u; return float(s & 0x7fffffffu) * (1.f / 2147483648.f); }
};

// What every algorithm is handed for a block: the lines that run, in order, each one's input and output, and the
// line each takes its crossfeed from (the one before it, in a ring: with two lines, ODC's left / right exchange).
struct Frame {
  int n = 0, count = 0;
  int line[Lines] = {}, from[Lines] = {};
  const float *in[Lines] = {};   // after input balance
  float *out[Lines] = {};        // 100 % wet
};

// The delay memory: a tape a line, 5 s (2 s of delay, plus SKY VALLEY's scatter and its pitched-up grains' lead).
struct Tape {
  std::vector<float> b[Lines];
  int N = 0;
  bool clean = true;
  void prepare(float fs) { N = (int(fs * 5) + 3) & ~3; for (auto &c : b) c.assign(size_t(N), 0.f); clean = true; }
  void clear() { if (!clean) { for (auto &c : b) std::fill(c.begin(), c.end(), 0.f); clean = true; } }
  float linear(int c, double pos) const {
    int i = int(pos);
    const float f = float(pos - i);
    i = ((i % N) + N) % N;
    const float a = b[c][size_t(i)];
    return a + f * (b[c][size_t(i + 1 == N ? 0 : i + 1)] - a);
  }
};

// ------------------------------------------------------------------------------------------------ the diffuser
// spec/diffuser.md: five modulated all-passes of one length (0.5 .. 20 ms) a channel, their LFO phases a fifth of a
// turn apart (the right channel half a turn on), a 350 Hz high-pass switched in by LOW CUT, then a dry / wet blend.
struct Diffuser {
  static constexpr int Len = 7681;
  struct Section { float b[Len] = {}; int p = 0; };
  Section sec[Lines][5];
  double hx1[Lines] = {}, hx2[Lines] = {};
  double b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0;
  double size = 0, sizeTarget = 0, sizeStep = 0;
  float g = 0, depth = 0, mix = 0, lc = 0, phi = 0, rate = 0.01f;
  float gT = 0, gS = 0, dT = 0, dS = 0, mT = 0, mS = 0, lT = 0, lS = 0;
  int left = 0, steps = 2400;
  float fs = 48000;
  void prepare(float rate_) {
    fs = rate_; steps = std::max(1, int(fs * 0.05f));
    const double K = std::tan(3.14159265358979 * 350.0 / double(fs)), q = 0.70710678118654752, n = 1 / (1 + K / q + K * K);
    b0 = n; b1 = -2 * n; b2 = n; a1 = 2 * (K * K - 1) * n; a2 = (1 - K / q + K * K) * n;
    clear();
  }
  void clear() {
    for (auto &ch : sec) for (auto &x : ch) { std::fill(std::begin(x.b), std::end(x.b), 0.f); x.p = 0; }
    for (int c = 0; c < Lines; ++c) hx1[c] = hx2[c] = 0;
  }
  // the targets (normalised 0..1 and Hz); first: jump to them
  void set(float sizeN, float diffN, float hz, float depthN, float mixN, bool lowCut, bool first) {
    const double L0 = double(fs) * (0.0005 + 0.0195 * double(sizeN));
    rate = std::clamp(hz, 0.01f, 5.f);
    const float gt = 0.6f * diffN, dt = 0.95f * depthN, mt = mixN, lt = lowCut ? 1.f : 0.f;
    if (first) { size = sizeTarget = L0; g = gT = gt; depth = dT = dt; mix = mT = mt; lc = lT = lt; left = 0; return; }
    if (L0 != sizeTarget || gt != gT || dt != dT || mt != mT || lt != lT) {
      sizeTarget = L0; gT = gt; dT = dt; mT = mt; lT = lt;
      left = steps;
      sizeStep = (sizeTarget - size) / steps; gS = (gT - g) / float(steps); dS = (dT - depth) / float(steps);
      mS = (mT - mix) / float(steps); lS = (lT - lc) / float(steps);
    }
  }
  bool idle() const { return mix <= 0 && mT <= 0 && left == 0; }
  float run(int c, float x, bool tick) {   // (tick: the first running line, once a sample)
    if (tick) {
      phi += rate / fs; phi -= std::floor(phi);
      if (left > 0) {
        size += sizeStep; g += gS; depth += dS; mix += mS; lc += lS;
        if (--left == 0) { size = sizeTarget; g = gT; depth = dT; mix = mT; lc = lT; }
      }
    }
    if (mix <= 0) return x;
    float v = x;
    const float base = phi + 0.5f * float(c & 1) + 0.125f * float(c >> 1);   // (ODC's right channel half a turn on; more lines between)
    for (int j = 0; j < 5; ++j) {
      float pj = base + 0.2f * float(j);
      pj -= std::floor(pj);
      const float mm = 32 * pj * pj * (1 - pj) * (1 - pj) - 1;
      const float d = std::clamp(float(size) * (1 + depth * mm), 1.f, float(Len - 1));
      Section &S = sec[c][j];
      const int i = int(d);
      const float f = d - float(i);
      const int k0 = (S.p + i) % Len, k1 = (k0 + 1) % Len;
      const float z = S.b[k0] + f * (S.b[k1] - S.b[k0]);
      const float y = z - g * v;
      S.b[S.p] = v + g * y;
      S.p = S.p == 0 ? Len - 1 : S.p - 1;
      v = y;
    }
    float wet = v;
    if (lc > 0) {
      const double in = v, out = b0 * in + hx1[c];
      hx1[c] = b1 * in - a1 * out + hx2[c];
      hx2[c] = b2 * in - a2 * out;
      wet = lc * float(out) + (1 - lc) * v;
    } else {
      const double in = v, out = b0 * in + hx1[c];   // (it always runs)
      hx1[c] = b1 * in - a1 * out + hx2[c];
      hx2[c] = b2 * in - a2 * out;
    }
    return mix * wet + (1 - mix) * x;
  }
};

// ------------------------------------------------------------------------------------------------ SKY VALLEY
// spec/granular.md: two overlapping pitched grains a channel (sin^2 crossfade, a grain every SIZE / 2), a companion
// pair at speed 1 as the clean tap; REGRAIN feeds the grains back instead of the clean tap.
struct SkyValley {
  struct Reader { double pos = 0, speed = 1; };
  Reader A[Lines], B[Lines], Ac[Lines], Bc[Lines];
  float phi = 0;
  int wp = 0;
  Lcg rng;
  void reset(Tape &t) {
    phi = 0; wp = 0;
    for (int c = 0; c < Lines; ++c) A[c] = B[c] = Ac[c] = Bc[c] = Reader{double(t.N - 1), 1};
  }
  struct Settings { int D[Lines]; float pitch, randSt, sizeS, spray; int quant; };
  void seat(Reader *P, Reader *Pc, const Settings &s, const Tape &t, float fs, const Frame &f) {
    for (int j = 0; j < f.count; ++j) {
      const int c = f.line[j];
      float ratio = std::exp2((s.pitch + s.randSt * rng.bi()) / 12);
      ratio = quantizeRatio(ratio, s.quant);
      int d = int(std::lround(float(s.D[c]) + s.spray * rng.uni()));
      if (ratio > 1) d += std::max(0, int(std::lround((ratio - 1) * fs * s.sizeS + 1)) - s.D[c]);
      P[c].pos = double(((wp - d) % t.N + t.N) % t.N);
      P[c].speed = ratio;
      rng.uni();   // (the companion's draw, unused)
      Pc[c].pos = double(((wp - s.D[c]) % t.N + t.N) % t.N);
      Pc[c].speed = 1;
    }
  }
};

// ------------------------------------------------------------------------------------------------ CACTUS
// spec/varispeed_multihead.md §1: each channel a tape loop as long as its delay; the record head at speed 1, the play
// head at SPEED; SMOOTHING crossfades where the heads cross, RANDOM jumps the play head in faded segments.
struct Vari {
  double rp = 0, spd = 1, sTarget = 1, sStep = 0;
  int sLeft = 0, Lr = 100, L = 100, Lnew = 100, wp = 0, Xsnap = 0, X = 0, N = 100, cnt = 0, F = 0;
  float r = 0, m = 0;
  bool flip = false;
  void derive(float fs) {
    X = std::min(int(std::lround(double(fs) * m * std::fabs(1 - spd))), L / 2 - 1);
    F = int(std::lround(m * float(L) / 4));
  }
  int segment() const { return int(std::lround(((1 - r) * 0.9f + 0.1f) * float(L))); }
  void reset(float fs) {
    L = Lr = Lnew; spd = sTarget; sLeft = 0;
    if (wp >= L) wp = 0;
    rp = wp; N = segment(); cnt = 0; flip = false; Xsnap = 0;
    derive(fs);
  }
};

// ------------------------------------------------------------------------------------------------ MIRAGE
// spec/varispeed_multihead.md §2: up to four heads a quarter turn apart on a drum turning at (1 - SPEED) / D;
// each fades by a window at the seam; colour and diffuser on the way to tape.
struct Drum {
  double Dcur = 0, Dtarget = 0, Dstep = 0, phi = 0.5, rho = 0, rhoTarget = 0, rhoStep = 0;
  int Dleft = 0, rhoLeft = 0, L = 1, wp = 0, flag = 0;
  bool snap = true;
};

// ------------------------------------------------------------------------------------------------ the module
// Lines and channels (ATTIC's way, as TIME and GEN): line j of the A switched on owns channel j mod C; its SPREAD
// (0: its own channel alone .. 1: every channel) reaches the others, and it hears the channels it plays to. WIDTH
// narrows every line toward all channels at once (ODC's width: 0 puts both lines in the middle). Balances weigh a
// line by its channel's place, left to right.
class HoleModule final : public Module {
public:
  void prepare(double rate, int channels) override {
    fs = float(rate);
    C = std::clamp(channels, 1, MaxChannels);
    tape.prepare(fs);
    diffuser.prepare(fs);
    diffFirst = true;
    alg = -1;
    first = true;
    for (int c = 0; c < Lines; ++c) { home[c] = c % C; wasOn[c] = false; }
  }
  void reset() override {}

  void block(ParamSource &P, Bus &io) override {
    const Ids &I = ids();
    const int n = io.n;
    auto val = [&](int slot, int u = 0) { return P.value(slot, u); };
    const int a = std::clamp(int(std::lround(val(I.algorithm))), 0, 5);
    if (a != alg) switchTo(a);
    const int ramp2 = std::max(1, int(fs * 0.002f)), ramp50 = std::max(1, int(fs * 0.05f));
    // ---- which lines run, and where they sit
    Frame f;
    f.n = n;
    int rank = 0;
    for (int c = 0; c < Lines; ++c) if (P.on(I.unit(I.active, c), c)) home[c] = rank++ % C;
    const int A = rank;
    for (int c = 0; c < Lines; ++c) {
      const bool on = P.on(I.unit(I.active, c), c);
      if (on && !wasOn[c] && !first) clearLine(c);   // (a line switched on starts from silence)
      wasOn[c] = on;
      lineGain[c].set(on ? dbToGain(val(I.unit(I.gain, c), c)) : 0.f, ramp2);
      if (first) lineGain[c].jump(lineGain[c].target);
      if (on || lineGain[c].v > 0 || lineGain[c].left > 0) f.line[f.count++] = c;
    }
    for (int j = 0; j < f.count; ++j) f.from[f.line[j]] = f.line[(j + f.count - 1) % f.count];
    (void)A;
    // ---- the block's values
    const float r = std::clamp(val(I.regen), 0.f, 1.f);
    const float bR = std::clamp(val(I.regenBalance), -1.f, 1.f);
    float gl, gr;
    balance(val(I.inBalance), gl, gr);
    const float inL = gl, inR = gr;
    balance(val(I.wetBalance), gl, gr);
    const float wL = gl, wR = gr;
    const float width = std::clamp(val(I.width), 0.f, 1.f);
    if (alg == 0) {   // DESERT SHORES: the feedback compensated for the drive
      const float sat = std::clamp(val(I.saturation), 0.f, 1.f);
      comp = 0.74f - 0.58f * std::cbrt(sat);
      drive = 1 / comp;
    } else { comp = 1; drive = 1; }
    const float G = comp * (1 - (1 - r) * (1 - r));
    for (int j = 0; j < f.count; ++j) {
      const int c = f.line[j];
      const float x = C > 1 ? 2.f * float(home[c]) / float(C - 1) - 1 : 0.f;   // the line's place, -1 left .. 1 right
      auto weigh = [&](float l, float rr) { return x < 0 ? 1 + (-x) * (l - 1) : 1 + x * (rr - 1); };
      // ODC's regen balance: the side it points away from turned down
      const float rb = bR > 0 ? 1 - bR * std::max(0.f, -x) : 1 + bR * std::max(0.f, x);
      regenG[c].set(G * rb, ramp2);
      inBal[c].set(weigh(inL, inR), ramp2);
      wetBal[c].set(weigh(wL, wR), ramp2);
      const float sp = std::clamp(val(I.unit(I.spread_, c), c), 0.f, 1.f);
      const float reach = 1 - width * (1 - sp);   // (to the channels it does not own)
      for (int ch = 0; ch < C; ++ch) to[c][ch].set(ch == home[c] ? 1.f : reach, ramp2);
      if (first) { regenG[c].jump(regenG[c].target); inBal[c].jump(inBal[c].target); wetBal[c].jump(wetBal[c].target); for (int ch = 0; ch < C; ++ch) to[c][ch].jump(to[c][ch].target); }
    }
    const float m = std::clamp(val(I.mix), 0.f, 1.f);
    mixDry.set(std::sin((1 - m) * Pi * 0.5f), ramp50); mixWet.set(std::sin(m * Pi * 0.5f), ramp50);
    if (first) { mixDry.jump(mixDry.target); mixWet.jump(mixWet.target); }
    loopOn = P.on(I.freeze, 0);
    diffuser.set(std::clamp(val(I.dSize), 0.f, 1.f), std::clamp(val(I.dDiffusion), 0.f, 1.f), val(I.dRate),
                 std::clamp(val(I.dDepth), 0.f, 1.f), std::clamp(val(I.dMix), 0.f, 1.f), P.on(I.dLowCut, 0), diffFirst);
    diffFirst = false;
    first = false;
    // ---- each line hears the channels it plays to (weighted as it plays to them), input balance on top
    float in[Lines][Block], out[Lines][Block];
    for (int j = 0; j < f.count; ++j) {
      const int c = f.line[j];
      float w[MaxChannels], sum = 0;
      for (int ch = 0; ch < C; ++ch) { w[ch] = to[c][ch].target; sum += w[ch]; }
      for (int ch = 0; ch < C; ++ch) w[ch] /= std::max(sum, 1e-6f);
      for (int i = 0; i < n; ++i) {
        float x = 0;
        for (int ch = 0; ch < C; ++ch) x += io.ch[ch][i] * w[ch];
        in[c][i] = x * inBal[c].next();
      }
      f.in[c] = in[c]; f.out[c] = out[c];
    }
    // ---- the algorithm
    if (f.count > 0) switch (alg) {
      case 0: shores(P, f); break;
      case 1: mecca(P, f); break;
      case 2: cactus(P, f); break;
      case 3: thermal(P, f); break;
      case 4: mirage(P, f); break;
      default: skyValley(P, f); break;
    }
    // ---- wet balance, line levels, the channels each reaches, ODC's equal-power mix
    float wet[MaxChannels][Block] = {};
    for (int j = 0; j < f.count; ++j) {
      const int c = f.line[j];
      for (int i = 0; i < n; ++i) {
        const float y = out[c][i] * wetBal[c].next() * lineGain[c].next();
        for (int ch = 0; ch < C; ++ch) wet[ch][i] += y * to[c][ch].next();
      }
    }
    for (int i = 0; i < n; ++i) {
      const float gd = mixDry.next(), gw = mixWet.next();
      for (int ch = 0; ch < C; ++ch) io.ch[ch][i] = io.ch[ch][i] * gd + wet[ch][i] * gw;
    }
  }

private:
  float fs = 48000;
  int C = 2, alg = -1;
  bool first = true, loopOn = false, firstFilters = true, newAlgorithm = true, diffFirst = true;
  float comp = 1, drive = 1;
  int home[Lines] = {};
  bool wasOn[Lines] = {};
  Tape tape;
  Ramp inBal[Lines], wetBal[Lines], lineGain[Lines], regenG[Lines], to[Lines][MaxChannels], mixDry, mixWet;
  Ramp lpHz, hpHz;
  Svf lp[Lines], hp[Lines], lp2[Lines], hp2[Lines];
  Diffuser diffuser;
  double dCur[Lines] = {}, dTarget[Lines] = {}, dStep[Lines] = {};   // delay lengths (samples) on 0.5 s ramps
  int dLeft[Lines] = {};
  float last[Lines] = {};
  struct Reader { double pos = 0, inc = -1; int len = 0, fade = 0, cnt = -1; float g = 0, gT = 0, gStep = 0; int gLeft = 0; };
  Reader rA[Lines], rB[Lines];
  double mPhase[Lines] = {};
  int taps[Lines] = {}, tapsNew[Lines] = {}, tapFade[Lines] = {};
  float tapG[Lines][16] = {};
  SkyValley sky;
  Vari vari[Lines];
  Drum drum[Lines];
  Lcg seed;
  Ramp loopRamp, xfeed;
  float yPrev[Lines] = {};
  int wp = 0;

  // An algorithm change (infra §11): the tape and every state cleared (the tail is lost).
  void switchTo(int a) {
    alg = a;
    tape.clean = false;
    tape.clear();
    wp = 0;
    for (int c = 0; c < Lines; ++c) clearState(c);
    diffuser.clear();
    sky.reset(tape);
    newAlgorithm = true;
    firstFilters = true;
  }
  void clearState(int c) {
    lp[c].clear(); hp[c].clear(); lp2[c].clear(); hp2[c].clear();
    rA[c] = rB[c] = Reader{}; last[c] = 0; yPrev[c] = 0; dLeft[c] = 0; mPhase[c] = 0;
    vari[c] = Vari{}; drum[c] = Drum{}; tapFade[c] = 0; taps[c] = tapsNew[c] = 0;
  }
  // A line switched on while the rest play: its tape silent, its state fresh (picked up by its algorithm below).
  void clearLine(int c) {
    std::fill(tape.b[c].begin(), tape.b[c].end(), 0.f);
    clearState(c);
    fresh[c] = true;
  }
  bool fresh[Lines] = {};
  bool isNew(int c) const { return newAlgorithm || fresh[c]; }
  void settled(const Frame &f) { newAlgorithm = false; for (int j = 0; j < f.count; ++j) fresh[f.line[j]] = false; }

  // The cut filters' targets, ramped over 50 ms (their coefficients follow every sample while they move); one
  // setting for every line.
  float lpG = 0, lpH = 1, hpG = 0, hpH = 1;
  void cuts(ParamSource &P, float lcHz = -1, float hcHz = -1) {
    const Ids &I = ids();
    const float hc = hcHz > 0 ? hcHz : P.value(I.highCut, 0), lc = lcHz > 0 ? lcHz : P.value(I.lowCut, 0);
    if (firstFilters) { lpHz.jump(hc); hpHz.jump(lc); retune(); }
    else { lpHz.set(hc, std::max(1, int(fs * 0.05f))); hpHz.set(lc, std::max(1, int(fs * 0.05f))); }
    firstFilters = false;
  }
  void retune() {
    Svf t;
    t.tune(lpHz.v, fs); lpG = t.g; lpH = t.h;
    t.tune(hpHz.v, fs); hpG = t.g; hpH = t.h;
  }
  void stepCuts() {   // once a sample
    if (lpHz.left > 0 || hpHz.left > 0) { lpHz.next(); hpHz.next(); retune(); }
  }
  float filter(int c, float x) {
    lp[c].g = lpG; lp[c].h = lpH; hp[c].g = hpG; hp[c].h = hpH;
    return hp[c].run(lp[c].run(x, true), false);
  }
  float filter2(int c, float x) {   // (MECCA, THERMAL: the loop's own pair)
    lp2[c].g = lpG; lp2[c].h = lpH; hp2[c].g = hpG; hp2[c].h = hpH;
    return hp2[c].run(lp2[c].run(x, true), false);
  }
  // (the diffuser's LFO and smoothers advance on the first running line's call: every sample, whichever lines run)
  float diffuseFirst(const Frame &f, int j, float x) { return diffuser.run(f.line[j], x, j == 0); }

  // COLOR (spec/varispeed_multihead.md §0.4): below the centre a low-pass from 500 Hz up, above it a high-pass to 2 kHz.
  void colour(ParamSource &P) {
    const float v = (std::clamp(P.value(ids().color, 0), -1.f, 1.f) + 1) * 0.5f;
    if (v < 0.5f) cuts(P, 20, 500 + 17500 * std::pow(2 * v, 1 / 0.35f));
    else { const float q = 2 * v - 1; cuts(P, 20 + 1980 * q * q, 18000); }
  }
  // SPEED (§0.3): -2 .. 2, snapped at 1, then QUANTIZE; in a PARLIAMENT seat, into the key.
  float speedOf(ParamSource &P, int u) {
    const Ids &I = ids();
    float sp = std::clamp(P.value(I.unit(I.speed, u), u), -2.f, 2.f);
    sp = quantizeRatio(sp, std::clamp(int(std::lround(P.value(I.quantize, 0))), 0, 3));
    return keyRatio(P, sp);
  }
  int samplesOf(ParamSource &P, int u) {
    const double secs = std::clamp(double(P.value(ids().unit(ids().delay, u), u)), 0.001, 2.0);
    return int(std::min(std::lround(double(fs) * secs + 1.5e-8), long(tape.N)));
  }
  void loopTarget() { loopRamp.set(loopOn ? 1.f : 0.f, std::max(1, int(fs * 0.002f))); }
  void crossfeed(ParamSource &P) {
    xfeed.set(std::clamp(P.value(ids().crossfeed, 0), 0.f, 1.f), std::max(1, int(fs * 0.002f)));
    if (newAlgorithm) xfeed.jump(xfeed.target);
  }

  // Each line's length in samples (time, and SPREAD's milliseconds: + half on even lines, - half on odd ones, as
  // ODC's left and right), ramped over 0.5 s; a new algorithm or line jumps.
  void lengths(ParamSource &P, const Frame &f, bool spread, int extra = 0) {
    const Ids &I = ids();
    const float sp = spread ? std::round(100 * std::clamp(P.value(I.spread, 0), -1.f, 1.f)) * 0.001f : 0.f;
    const int r500 = std::max(1, int(fs * 0.5f));
    for (int j = 0; j < f.count; ++j) {
      const int c = f.line[j];
      const double T = std::clamp(double(P.value(I.unit(I.delay, c), c)), 0.001, 2.0) + ((c & 1) ? -0.5 : 0.5) * sp;
      const double t = std::clamp(double(fs) * T + extra, double(fs) * 0.001, double(tape.N - 4));
      if (isNew(c)) { dCur[c] = dTarget[c] = t; dLeft[c] = 0; }
      else if (t != dTarget[c]) { dTarget[c] = t; dLeft[c] = r500; dStep[c] = (t - dCur[c]) / r500; }
    }
  }
  double stepLength(int c) {
    if (dLeft[c] > 0) { dCur[c] += dStep[c]; if (--dLeft[c] == 0) dCur[c] = dTarget[c]; }
    return dCur[c];
  }
  double back(double d) const { double p = double(wp) - d; while (p < 0) p += tape.N; return p; }
  void advance() { tape.clean = false; if (++wp == tape.N) wp = 0; }

  // ---- DESERT SHORES (spec/stereo_reverse_multitap.md §1): saturated, filtered, diffused; crossfeed and LOOP.
  void shores(ParamSource &P, Frame &f) {
    cuts(P);
    lengths(P, f, true);
    loopTarget();
    crossfeed(P);
    settled(f);
    for (int i = 0; i < f.n; ++i) {
      stepCuts();
      const float lam = loopRamp.next(), xf = xfeed.next();
      for (int j = 0; j < f.count; ++j) {
        const int c = f.line[j];
        const double D = stepLength(c);
        const float rd = lagrange(tape.b[c].data(), tape.N, back(D));
        const float o = diffuseFirst(f, j, filter(c, std::tanh(drive * rd)));
        last[c] = o;
        const float fb = (1 - xf) * o + xf * last[f.from[c]];
        tape.b[c][size_t(wp)] = f.in[c][i] + lam * rd + (1 - lam) * regenG[c].next() * fb;
        f.out[c][i] = o;
      }
      advance();
    }
  }

  // ---- MECCA (§2): two readers a line playing the latest stretch backwards, a new one every D + S, faded by S;
  // the loop a forward delay of D + S (REFLECT: the reversed sound itself).
  void mecca(ParamSource &P, Frame &f) {
    const Ids &I = ids();
    cuts(P);
    loopTarget();
    crossfeed(P);
    const int S = int(std::lround(fs * (10 + 90 * std::clamp(P.value(I.smoothing, 0), 0.f, 1.f)) / 1000));
    const bool reflect = P.on(I.reflect, 0);
    for (int j = 0; j < f.count; ++j) if (isNew(f.line[j])) mPhase[f.line[j]] = 0;
    lengths(P, f, false, S);
    settled(f);
    double inc[Lines];
    for (int j = 0; j < f.count; ++j) inc[f.line[j]] = 1.0 / dCur[f.line[j]];
    auto start = [&](Reader &R, int c) {
      R.pos = wp; R.inc = -1; R.cnt = 0; R.len = int(std::lround(dCur[c] + 1.5e-8)) + 2 * S; R.fade = S;
      R.g = 0; R.gT = 1; R.gLeft = std::max(1, S); R.gStep = 1.f / float(R.gLeft);
    };
    auto read = [&](Reader &R, int c) -> float {
      if (R.cnt < 0) return 0;
      if (R.cnt >= R.len) { R.cnt = -1; return 0; }
      if (R.gLeft > 0) { R.g += R.gStep; if (--R.gLeft == 0) R.g = R.gT; }
      const float v = lagrange(tape.b[c].data(), tape.N, R.pos) * R.g;
      R.pos += R.inc; if (R.pos < 0) R.pos += tape.N; else if (R.pos >= tape.N) R.pos -= tape.N;
      ++R.cnt;
      if (R.cnt >= R.len - R.fade && R.gT == 1) { R.gT = 0; R.gLeft = std::max(1, R.fade); R.gStep = -R.g / float(R.gLeft); }
      return v;
    };
    for (int i = 0; i < f.n; ++i) {
      stepCuts();
      const float lam = loopRamp.next(), xf = xfeed.next();
      for (int j = 0; j < f.count; ++j) {
        const int c = f.line[j];
        const double D = stepLength(c);
        if (mPhase[c] >= 1) {
          mPhase[c] -= std::floor(mPhase[c]);
          if (rA[c].cnt < 0) start(rA[c], c); else if (rB[c].cnt < 0) start(rB[c], c);
        }
        bool idle = rA[c].cnt < 0;
        const float a = read(rA[c], c);
        if (rB[c].cnt >= 0) idle = false;
        const float bb = read(rB[c], c);
        const float rev = softClip(a + bb);
        if (idle) start(rA[c], c);
        const float fw = (reflect && lam <= 0) ? rev : lagrange(tape.b[c].data(), tape.N, back(D));
        const float fbf = filter2(c, fw);
        last[c] = fbf;
        const float mixv = (1 - xf) * fbf + xf * last[f.from[c]];
        const float x = f.in[c][i] + (1 - lam) * regenG[c].next() * mixv;
        tape.b[c][size_t(wp)] = softClip(diffuseFirst(f, j, x) + lam * fw);
        f.out[c][i] = filter(c, rev);
        mPhase[c] += inc[c];
      }
      advance();
    }
  }

  // ---- THERMAL (§3): n taps evenly inside each line's period, levels as square roots; the last tap feeds back.
  void thermal(ParamSource &P, Frame &f) {
    const Ids &I = ids();
    cuts(P);
    lengths(P, f, true);
    loopTarget();
    crossfeed(P);
    const int r25 = std::max(1, int(std::lround(fs * 0.025f)));
    for (int j = 0; j < f.count; ++j) {
      const int c = f.line[j];
      const int n = std::clamp(int(std::lround(P.value(I.unit(I.taps, c), c))), 1, 16);
      for (int k = 0; k < 16; ++k) tapG[c][k] = std::sqrt(std::round(100 * std::clamp(P.value(I.tap(k, c), c), 0.f, 1.f)) / 100);
      if (isNew(c) || taps[c] == 0) { taps[c] = tapsNew[c] = n; tapFade[c] = 0; }
      else if (n != tapsNew[c] && tapFade[c] == 0) { tapsNew[c] = n; tapFade[c] = r25; }
    }
    settled(f);
    for (int i = 0; i < f.n; ++i) {
      stepCuts();
      const float lam = loopRamp.next(), xf = xfeed.next();
      for (int j = 0; j < f.count; ++j) {
        const int c = f.line[j];
        const double D = stepLength(c);
        auto sum = [&](int n, float &rn) {
          const double sp = std::max(D / n, 4.0);
          double p = double(wp);
          float acc = 0;
          for (int k = 0; k < n; ++k) {
            p -= sp; while (p < 0) p += tape.N;
            const float v = lagrange(tape.b[c].data(), tape.N, p);
            acc += tapG[c][k] * v;
            if (k == n - 1) rn = v;
          }
          return acc;
        };
        float rn = 0, acc = sum(taps[c], rn);
        if (tapFade[c] > 0) {   // a new tap count crossfaded in over 25 ms
          float rn2 = 0;
          const float acc2 = sum(tapsNew[c], rn2), x = 1 - float(tapFade[c]) / float(r25);
          acc = acc * (1 - x) + acc2 * x; rn = rn * (1 - x) + rn2 * x;
          if (--tapFade[c] == 0) taps[c] = tapsNew[c];
        }
        last[c] = rn;
        float fb = std::tanh(((1 - xf) * rn + xf * last[f.from[c]]) * regenG[c].next());
        fb = filter2(c, fb);
        tape.b[c][size_t(wp)] = lam * rn + diffuseFirst(f, j, std::tanh(f.in[c][i] + (1 - lam) * fb));
        f.out[c][i] = filter(c, std::tanh(acc));
      }
      advance();
    }
  }

  // ---- CACTUS (spec/varispeed_multihead.md §1)
  void cactus(ParamSource &P, Frame &f) {
    const Ids &I = ids();
    colour(P);
    loopTarget();
    crossfeed(P);
    const float r = std::clamp(P.value(I.random, 0), 0.f, 1.f), m = std::clamp(P.value(I.smoothing, 0), 0.f, 1.f);
    const bool pre = P.on(I.regenPre, 0);
    for (int j = 0; j < f.count; ++j) {
      const int c = f.line[j];
      Vari &v = vari[c];
      v.Lnew = std::max(2, samplesOf(P, c));
      const double s = speedOf(P, c);
      if (isNew(c)) { v.sTarget = s; v.r = r; v.m = m; v.reset(fs); }
      else if (s != v.sTarget) { v.sTarget = s; v.sLeft = std::max(1, int(fs * 0.01f)); v.sStep = (s - v.spd) / v.sLeft; }
      if (r != v.r) { v.r = r; v.N = v.segment(); if (v.cnt > v.N) v.cnt = v.N; }
      if (m != v.m) { v.m = m; v.derive(fs); }
    }
    settled(f);
    for (int i = 0; i < f.n; ++i) {
      stepCuts();
      const float lam = loopRamp.next(), cx = xfeed.next();
      for (int j = 0; j < f.count; ++j) {
        const int c = f.line[j];
        Vari &v = vari[c];
        const float Gt = regenG[c].target, G = regenG[c].next();
        const float xfIn = cx * yPrev[f.from[c]] * Gt;
        const float fb = (1 - cx) * G;
        const float *buf = tape.b[c].data();
        if (v.sLeft > 0) { v.spd += v.sStep; if (--v.sLeft == 0) v.spd = v.sTarget; v.derive(fs); }
        if (v.Lnew != v.L) {   // a new length: the play head jumps to the record head
          v.L = v.Lnew;
          if (v.rp >= v.L) v.rp = v.L - 1;
          v.Lr = v.L;
          v.derive(fs);
          if (v.L < v.N) { v.N = v.segment(); if (v.cnt > v.N) v.cnt = v.N; }
          if (v.wp >= v.L) v.wp = 0;
          v.rp = v.wp;
        }
        double dist;   // to the splice
        if (v.spd > 1) { dist = v.wp - v.rp; if (dist < 0) dist += v.Lr; }
        else if (v.spd < 1 && v.spd != 0) { dist = v.rp - v.wp; if (dist < 0) dist += v.Lr; }
        else dist = 4.0 * v.L;
        float y;
        double p = v.rp;
        if (v.Xsnap >= 1 && dist <= v.Xsnap) {
          const float a = 0.5f + 0.5f * std::sin(Pi * (float(dist / v.Xsnap) - 0.5f));
          double q = v.rp + (v.spd > 1 ? v.Xsnap : -v.Xsnap);
          while (q < 0) q += v.Lr;
          y = a * lagrange(buf, v.Lr, v.rp) + (1 - a) * lagrange(buf, v.Lr, q);
        } else {
          if (v.flip) {
            v.flip = false;
            int q = int(std::lround(v.rp)) % v.Lr;
            q += v.spd > 1 ? v.Xsnap : -v.Xsnap;
            q = ((q % v.Lr) + v.Lr) % v.Lr;
            p = q;
          }
          v.Xsnap = v.X;
          int k = int(p);
          const float fr = float(p - k);
          k = ((k % v.Lr) + v.Lr) % v.Lr;
          y = buf[k] + fr * (buf[(k + 1) % v.Lr] - buf[k]);
        }
        const double before = v.wp - v.rp, after = (v.wp + 1) - (v.rp + v.spd);   // the heads crossing
        if ((before < 0) != (after < 0)) v.flip = !v.flip;
        v.rp = p + v.spd;
        if (v.rp < 0) v.rp += v.Lr; else if (v.rp >= v.Lr) v.rp -= v.Lr;
        y = diffuseFirst(f, j, filter(c, y));
        if (v.cnt > 0 && v.F > 0) {
          const float e = v.cnt < v.F ? float(v.cnt) / float(v.F) : (v.N - v.cnt) < v.F ? float(v.N - v.cnt) / float(v.F) : 1.f;
          y *= e;
        }
        float &cell = tape.b[c][size_t(v.wp)];
        const float old = cell;
        if (!pre || lam > 0) cell = std::tanh(f.in[c][i] + xfIn + lam * old + fb * (1 - lam) * old);
        else cell = std::tanh(f.in[c][i] + fb * y + xfIn);
        if (++v.wp >= v.L) v.wp = 0;
        yPrev[c] = y;
        f.out[c][i] = y;
        auto start = [&] {
          v.N = v.segment(); v.cnt = v.N;
          const float u = seed.uni();
          v.rp = double(int(std::lround(u * float(v.L - v.N))) % v.Lr);
        };
        if (v.cnt >= 1) { if (--v.cnt == 0) { if (v.r > 0) start(); else v.rp = v.wp; } }
        else if (v.r > 0) start();
      }
      tape.clean = false;
    }
  }

  // ---- MIRAGE (§2): each line its own drum and its own SPEED.
  void mirage(ParamSource &P, Frame &f) {
    const Ids &I = ids();
    loopTarget();
    const float wv = std::clamp(P.value(I.window, 0), 0.f, 1.f), win = 1 + fs / 1000 * wv * wv;
    const float hv = std::clamp((P.value(I.heads, 0) - 1) / 3, 0.f, 1.f), H = 1 + 3 * hv;
    const float trim = hv > 0 ? std::pow(10.f, -6 * hv / 20) : 1.f;
    float hg[4];
    for (int k = 0; k < 4; ++k) hg[k] = std::sqrt(std::clamp(H - float(k), 0.f, 1.f)) * trim;
    const bool repitch = P.on(I.repitch, 0);
    const int r500 = std::max(1, int(fs * 0.5f));
    float sp[Lines];
    for (int j = 0; j < f.count; ++j) {
      const int c = f.line[j];
      Drum &d = drum[c];
      sp[c] = speedOf(P, c);
      const double D = std::max(double(samplesOf(P, c)), double(fs) * 0.001);
      if (isNew(c) || d.snap) { d.Dcur = d.Dtarget = D; d.Dleft = 0; d.snap = false; d.flag = std::fabs(sp[c]) != 1 ? 1 : 0; }
      else if (D != d.Dtarget) { d.Dtarget = D; d.Dleft = r500; d.Dstep = (D - d.Dcur) / r500; }
      if (std::fabs(sp[c]) != 1) d.flag = 1; else if (d.flag == 1) d.flag = 2;
    }
    colour(P);
    settled(f);
    for (int i = 0; i < f.n; ++i) {
      stepCuts();
      const float lam = loopRamp.next();
      for (int j = 0; j < f.count; ++j) {
        const int c = f.line[j];
        Drum &d = drum[c];
        const float *buf = tape.b[c].data();
        if (d.Dleft > 0) { d.Dcur += d.Dstep; if (--d.Dleft == 0) d.Dcur = d.Dtarget; }
        d.L = std::max(1, int(d.Dcur + 0.5));
        if (d.L < 2) d.L = 1;
        if (d.wp >= d.L) d.wp = 0;
        double pp = d.wp - d.Dcur;
        while (pp < 0) pp += d.L;
        const float Pt = lagrange(buf, d.L, pp);
        double target;
        if (d.flag == 2) {
          const double e = 2 * d.phi - 1;
          if (std::fabs(e) < 1e-4) { d.flag = 0; target = -1 / d.Dcur; }
          else target = (e - 1) / d.Dcur;
        } else target = (double(sp[c]) - 1) / d.Dcur;
        if (std::fabs(target - d.rhoTarget) > 1e-15 * std::max(1.0, std::fabs(target))) {
          d.rhoTarget = target; d.rhoLeft = r500; d.rhoStep = (target - d.rho) / r500;
        }
        float S = 0;
        double ph = d.phi;
        for (int k = 0; k < 4; ++k) {
          if (hg[k] <= 0) break;
          const float t = std::min(1.f, float(1 - 2 * std::fabs(ph - 0.5)) * win);
          const float wk = 0.5f * (1 + std::sin(Pi * (t - 0.5f)));
          double pk = d.wp - ph * d.Dcur;
          if (pk < 0) pk += d.L;
          S += hg[k] * lagrange(buf, d.L, pk) * wk;
          ph += 0.25; if (ph >= 1) ph -= 1;
        }
        if (d.rhoLeft > 0) { d.rho += d.rhoStep; if (--d.rhoLeft == 0) d.rho = d.rhoTarget; }
        d.phi -= d.rho;
        d.phi -= std::floor(d.phi);
        const float Hs = softClip(S);
        const float Fb = repitch ? Hs : Pt;
        const float W = softClip(f.in[c][i] + lam * Pt + (1 - lam) * regenG[c].next() * Fb);
        const float Cc = filter(c, diffuseFirst(f, j, (1 - lam) * W + lam * Hs));
        tape.b[c][size_t(d.wp)] = (1 - lam) * Cc + lam * W;
        f.out[c][i] = lam * Cc + (1 - lam) * Hs;
        if (++d.wp >= d.L) d.wp = 0;
      }
      tape.clean = false;
    }
  }

  // ---- SKY VALLEY (spec/granular.md): one grain clock for every line.
  void skyValley(ParamSource &P, Frame &f) {
    const Ids &I = ids();
    cuts(P);
    SkyValley::Settings s;
    for (int j = 0; j < f.count; ++j) {
      const int c = f.line[j];
      s.D[c] = int(std::lround(std::clamp(P.value(I.unit(I.delay, c), c) * fs, 5.f, float(tape.N))));
    }
    s.pitch = keyShift(P, P.value(I.grainPitch, 0));   // (a PARLIAMENT seat: into the key)
    const float pr = std::clamp(P.value(I.pitchRandom, 0), 0.f, 1.f);
    s.randSt = 7 * pr * pr;
    s.sizeS = std::clamp(P.value(I.grainSize, 0), 0.005f, 1.f);
    s.spray = std::max(0.f, P.value(I.scatter, 0)) * fs;
    s.quant = std::clamp(int(std::lround(P.value(I.quantize, 0))), 0, 3);
    const bool regrain = P.on(I.regrain, 0);
    settled(f);
    const float inc = 1.f / (s.sizeS * fs);
    auto &g = sky;
    for (int i = 0; i < f.n; ++i) {
      stepCuts();
      g.wp = wp;
      float next = g.phi + inc;
      if (next >= 1) { g.seat(g.A, g.Ac, s, tape, fs, f); next -= 1; }
      else if (g.phi < 0.5f && next >= 0.5f) g.seat(g.B, g.Bc, s, tape, fs, f);
      g.phi = next;
      const float sw = std::sin(Pi * g.phi), w = sw * sw, v = 1 - w;
      for (int j = 0; j < f.count; ++j) {
        const int c = f.line[j];
        const float grain = w * tape.linear(c, g.A[c].pos) + v * tape.linear(c, g.B[c].pos);
        const float clean = w * tape.linear(c, g.Ac[c].pos) + v * tape.linear(c, g.Bc[c].pos);
        const float y = diffuseFirst(f, j, filter(c, grain));
        const float gc = regenG[c].next();
        const float fb = f.in[c][i] + (loopOn ? clean : gc * (regrain ? y : clean));
        tape.b[c][size_t(wp)] = softClip(fb);
        f.out[c][i] = y;
      }
      advance();
      for (int j = 0; j < f.count; ++j) {
        const int c = f.line[j];
        for (SkyValley::Reader *rd : {&g.A[c], &g.B[c], &g.Ac[c], &g.Bc[c]}) {
          rd->pos += rd->speed;
          if (rd->pos < 0) rd->pos += tape.N; else if (rd->pos >= tape.N) rd->pos -= tape.N;
        }
      }
    }
  }
};
} // namespace
std::unique_ptr<Module> makeHole() { return std::make_unique<HoleModule>(); }
} // namespace attic
} // namespace amalthea
