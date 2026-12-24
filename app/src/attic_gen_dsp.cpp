// GEN (spec/gen.md): sixteen generators, each one phase driving a self-modulated sine, a variable-slope
// triangle, a variable-width pulse and filtered noise; an envelope follower on the incoming sound, tuned to the
// generator's own pitch, follows or ducks each one; each owns a channel and spreads to the others.
#include "attic_internal.hpp"
#include "core.hpp"
#include <random>
namespace amalthea {
namespace attic {
namespace {
enum GenParam { GActive, GFreq, GGain, GSpread, GRatio, GDryWet, GGlobalGain, GGlobalSpread, GFollow, GBandwidth,
                GReact, GGainSine, GGainTri, GGainRect, GGainNoise, GMorphSine, GMorphTri, GMorphRect, GMorphNoise };
constexpr int Units = 16;

// The sine table: 1024 steps of the "magic circle" recurrence (epsilon 2 pi / 1024), each entry its value and the
// step to the next, read with linear interpolation from the top ten bits of the phase.
struct SineTable {
  float s[1025], d[1025];
  SineTable() {
    const float eps = 0.0061359233f;
    float sv = 0, cv = 1;
    float vals[1026];
    for (int i = 0; i < 1026; ++i) { vals[i] = sv; sv = sv + eps * cv; cv = cv - eps * sv; }
    for (int i = 0; i < 1025; ++i) { s[i] = vals[i]; d[i] = vals[i + 1] - vals[i]; }
  }
  float operator()(uint32_t ph) const {
    uint32_t i = ph >> 22;
    float frac = float(uint32_t(ph << 10)) * 2.3283064e-10f;
    return s[i] + frac * d[i];
  }
};
const SineTable &sineTable() { static const SineTable t; return t; }

// The state-variable filter both the noise and the follower use (zero-delay, Atelier's form).
struct Svf {
  float z1 = 0, z2 = 0;
  // Returns the band-pass; lp receives the low-pass.
  float run(float x, float g, float k, float D, float &lp) {
    float v = x - ((g + k) * z1 + z2);
    float bp = D * g * v + z1;
    z1 = D * g * v + bp;
    lp = g * bp + z2;
    z2 = g * bp + lp;
    return bp;
  }
};

struct Ramp {   // a block-smoothed value: each block it covers half the remaining distance, linearly
  float cur = 0, slope = 0;
  void aim(float target) { slope = (target - cur) * (1.f / 128.f); }
  float step() { cur += slope; return cur; }
};

struct Unit {
  bool live = false;                   // rendered (its fade above 0)
  float fade = 0;
  uint32_t ph = 0;
  Ramp gs, gt, gr, gn, pm, d, w, mixN;
  float triY = 0, rectC = 0;
  uint32_t noise = 1;
  Svf noiseF, sel1, sel2;
  float e1 = 0, e2 = 0, fPrev = 0;
  float wcur[MaxChannels] = {};
};

class Gen final : public Module {
public:
  void prepare(double rate, int channels) override {
    fs = float(rate);
    C = std::clamp(channels, 1, MaxChannels);
    for (auto &u : unit) { u = Unit{}; u.noise = chanceSeed(); }
  }
  void block(ParamSource &P, Bus &io) override {
    const int n = io.n;
    const auto &def = atticKind(AkGen);
    auto slot = [&](int p, int u = 0) { return atticSlot(def, p, u); };
    float in[MaxChannels][Block];
    for (int c = 0; c < C; ++c) std::copy(io.ch[c], io.ch[c] + n, in[c]);
    float wet[MaxChannels][Block] = {};
    // Per-block control (spec §3) for every unit; the rendered ones listed in order.
    struct Ctl { float inc, fn, G[4], pmT, dT, wT, mixNT, kNoise, gN, f, follow, kSel, bw, cAtt, cRel, s, fadePrev; uint32_t incI; };
    Ctl ctl[Units];
    int order[Units], A = 0;
    for (int i = 0; i < Units; ++i) {
      Unit &u = unit[i];
      Ctl &k = ctl[i];
      k.fadePrev = u.fade;
      const bool active = P.on(slot(GActive, i), i);
      u.fade += (active ? 3200.f : -3200.f) / fs;
      if (u.fade > 1) u.fade = 1;
      if (u.fade <= 0) { u.fade = 0; u.live = false; continue; }   // idle: skipped whole, its phase held
      u.live = true;
      order[A++] = i;
      const float ratio = P.value(slot(GRatio), i), note = P.value(slot(GFreq, i), i);
      float fn = ratio * 8.175799f * std::exp2(note * (1.f / 12.f)) / fs;
      if (P.keyMask && ratio > 1e-6f) fn = 8.175799f * std::exp2(keyNote(P, note + 12.f * std::log2(ratio)) * (1.f / 12.f)) / fs;   // (in the key)
      fn = std::min(fn, 0.5f);
      k.fn = fn;
      k.incI = uint32_t(double(fn) * 4294967296.0);
      const float base = P.value(slot(GGain, i), i) + P.value(slot(GGlobalGain), i);
      const int wg[4] = {GGainSine, GGainTri, GGainRect, GGainNoise};
      for (int w = 0; w < 4; ++w) {
        float g = dbToGain(base + P.value(slot(wg[w]), i));
        k.G[w] = g < 1.52587890625e-5f ? 0.f : g;
      }
      const float mS = P.value(slot(GMorphSine), i), mT = P.value(slot(GMorphTri), i), mR = P.value(slot(GMorphRect), i),
                  mN = P.value(slot(GMorphNoise), i);
      k.G[3] = 0.5f * k.G[3] / std::sqrt(fn * (1 - mN * mN) + mN * mN + 0.0001f);
      k.pmT = std::min(16.f * mS * mS * mS, (1.f / 14.4f) / fn - (1.f / 7.2f));
      k.dT = fn + (0.5f - fn) * std::pow(mT, 2.25f);
      k.wT = fn + (0.5f - fn) * (1 - mR);
      k.mixNT = mN * mN;
      k.kNoise = 1.f / (0.3f + 32.f * mN * mN);
      k.follow = P.value(slot(GFollow), i);
      k.f = k.follow * k.follow;
      k.bw = P.value(slot(GBandwidth), i);
      k.kSel = 1.f / k.bw;
      const float react = P.value(slot(GReact), i);
      const float r = react > 0 ? 1.f / (react * fs) : 1e30f;
      k.cAtt = 6.284f * std::min(5 * r, 0.15913431f);
      k.cRel = 6.284f * std::min(r, 0.15913431f);
      k.s = std::clamp(P.value(slot(GSpread, i), i) + P.value(slot(GGlobalSpread), i), 0.f, 1.f);
      u.gs.aim(k.G[0]); u.gt.aim(k.G[1]); u.gr.aim(k.G[2]); u.gn.aim(k.G[3]);
      u.pm.aim(k.pmT); u.d.aim(k.dT); u.w.aim(k.wT); u.mixN.aim(k.mixNT);
    }
    const SineTable &T = sineTable();
    const float glide = 1.f / float(std::max(1, int(0.02f * fs)));
    for (int k = 0; k < A; ++k) {
      Unit &u = unit[order[k]];
      const Ctl &c = ctl[order[k]];
      float t[MaxChannels];
      spreadTargets(k, A, C, c.s, t);
      float env[Block];
      // The follower (spec §6), over the unit's own weighting of the input.
      if (c.f == 0 && u.fPrev == 0) {
        std::fill(env, env + n, 1.f);
      } else {
        const float g = tanApprox(c.fn), D = 1.f / (1 + g * (g + c.kSel));
        const float norm = (c.bw + 1) / (c.bw * c.bw);
        const bool duck = c.follow < 0;
        for (int i = 0; i < n; ++i) {
          float x = 0;
          for (int ch = 0; ch < C; ++ch) x += in[ch][i] * t[ch];
          float lp;
          float b1 = u.sel1.run(x, g, c.kSel, D, lp);
          float b2 = u.sel2.run(b1, g, c.kSel, D, lp);
          float r = std::fabs(norm * b2);
          u.e1 += (r - u.e1) * (r > u.e1 ? c.cAtt : c.cRel);
          u.e2 += (u.e1 - u.e2) * (u.e1 > u.e2 ? c.cAtt : c.cRel);
          float L = u.e2 > 0 ? std::max(20.f * std::log10(u.e2), -120.f) : -120.f;
          float f = u.fPrev + float(i + 1) * (c.f - u.fPrev) * (1.f / Block);
          env[i] = duck ? std::pow(10.f, std::min(-L - 80.f * f, 0.f) / 20.f) : std::pow(10.f, f * L / 20.f);
        }
      }
      u.fPrev = c.f;
      for (int i = 0; i < n; ++i) env[i] *= c.fadePrev + float(i + 1) * (u.fade - c.fadePrev) * (1.f / Block);
      // The oscillators (spec §5): a waveform is rendered while its gain (aimed or current) is alive.
      const bool aS = c.G[0] > 1e-12f || u.gs.cur > 1e-12f, aT = c.G[1] > 1e-12f || u.gt.cur > 1e-12f,
                 aR = c.G[2] > 1e-12f || u.gr.cur > 1e-12f, aN = c.G[3] > 1e-12f || u.gn.cur > 1e-12f;
      const float gN = tanApprox(c.fn), DN = 1.f / (1 + gN * (gN + c.kNoise));
      const float dt = float(c.incI) * 2.3283064e-10f;
      float osc[Block];
      for (int i = 0; i < n; ++i) {
        u.ph += c.incI;
        const float phi = float(u.ph) * 2.3283064e-10f;
        float sum = 0;
        if (aS) {
          float g = u.gs.step(), pm = u.pm.step();
          float s1 = T(u.ph);
          double off = double(pm) * 134217728.0 * double(s1);
          int32_t o = off >= 2147483647.0 ? INT32_MAX : off <= -2147483648.0 ? INT32_MIN : int32_t(off);
          sum += g * T(u.ph + uint32_t(o) * 32u);
        }
        if (aT) {
          float g = u.gt.step(), d = std::clamp(u.d.step(), 1e-6f, 0.5f);
          const float up = 1 / d, down = -1 / (1 - d);
          const bool rising = phi < d;
          const float tau = phi - (rising ? 0 : d);
          float out = u.triY, carry = 0;
          if (tau >= 0 && tau < dt) {
            const float delta = (rising ? up - down : down - up) * dt;
            const float uu = 0.5f * tau / dt, v = 0.5f - uu;
            out += delta * ((1.5f - v * v) * v * v + uu - 0.3125f);
            carry = delta * ((1.5f - uu * uu) * uu * uu + 0.1875f - uu);
          }
          u.triY = (rising ? 0.f : 1.f) + carry + (rising ? up : down) * tau;
          sum += g * (2 * out - 1);
        }
        if (aR) {
          float g = u.gr.step(), w = u.w.step();
          const float L = phi > w ? -1.f : 1.f;
          const float tau = phi - (phi < w ? 0 : w);
          float one = 1;
          if (tau >= 0 && tau < dt) {
            const float x = tau / dt;
            u.rectC += L * x * x;
            one = 1 - L * (1 - x) * (1 - x);
          }
          const float r = 0.5f * u.rectC;
          u.rectC = L - 2 * w + one;
          sum += g * r;
        }
        if (aN) {
          float g = u.gn.step(), mix = u.mixN.step();
          u.noise = u.noise * 1664525u + 1013904223u;
          const float x = float(int32_t(u.noise)) * 4.656612873e-10f;
          float lp;
          const float bp = u.noiseF.run(x, gN, c.kNoise, DN, lp);
          sum += g * (lp + mix * (bp - lp));
        }
        osc[i] = env[i] * sum;
      }
      // Ramps whose waveform was skipped still move with the block.
      if (!aS) { u.gs.cur += u.gs.slope * n; u.pm.cur += u.pm.slope * n; }
      if (!aT) { u.gt.cur += u.gt.slope * n; u.d.cur += u.d.slope * n; }
      if (!aR) { u.gr.cur += u.gr.slope * n; u.w.cur += u.w.slope * n; }
      if (!aN) { u.gn.cur += u.gn.slope * n; u.mixN.cur += u.mixN.slope * n; }
      for (int ch = 0; ch < C; ++ch) {
        const float slope = (t[ch] - u.wcur[ch]) * glide;
        float w = u.wcur[ch];
        for (int i = 0; i < n; ++i) { w += slope; wet[ch][i] += w * osc[i]; }
        u.wcur[ch] = w;
      }
    }
    // Dry and wet: the shared crossfade.
    Bus dry = io, out = io;
    float dryBuf[MaxChannels][Block];
    for (int c = 0; c < C; ++c) { std::copy(in[c], in[c] + n, dryBuf[c]); dry.ch[c] = dryBuf[c]; std::copy(wet[c], wet[c] + n, io.ch[c]); }
    const float m = P.value(slot(GDryWet), 0);
    mixDryWet(dry, out, mixPrev < 0 ? m : mixPrev, m);
    mixPrev = m;
  }

private:
  float fs = 48000;
  int C = 2;
  Unit unit[Units];
  float mixPrev = -1;
};
} // namespace
std::unique_ptr<Module> makeGen() { return std::make_unique<Gen>(); }
} // namespace attic
} // namespace amalthea
