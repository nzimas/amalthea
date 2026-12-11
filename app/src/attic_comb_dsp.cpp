// COMB (spec/comb.md): sixteen tuned resonators, one loop a channel each: a high-pass at the pitch, a predelay,
// the feedback line, a band-pass damper at the pitch and a long all-pass ("warp") in the loop, read by two taps of
// opposite sign ("phase").
#include "attic_internal.hpp"
namespace amalthea {
namespace attic {
namespace {
enum CombParam { CActive, CPitch, CDecay, CGain, CTranspose, CDecayScale, CGlobalGain, CDamping, CWarp, CPosition,
                 CSpread, CPredelay, CDryWet };
constexpr int Units = 16;

// A delay line that grows (to the next power of two, keeping its history) when a lower pitch needs more.
struct Line {
  std::vector<float> b;
  uint32_t mask = 0, w = 0;
  void need(float d) {
    const size_t want = size_t(d) + 8;
    if (want <= b.size()) return;
    size_t n = std::max<size_t>(1024, b.size());
    while (n < want) n <<= 1;
    std::vector<float> nb(n, 0.f);
    for (size_t j = 0; j < b.size(); ++j) nb[(w - j) & (n - 1)] = b[(w - j) & mask];
    b.swap(nb);
    mask = uint32_t(n - 1);
  }
  void write(float x) { w = (w + 1) & mask; b[w] = x; }
  float at(int j) const { return b[(w - uint32_t(j)) & mask]; }
  float linear(float D) const {
    const int i = int(D);
    const float t = D - float(i), a = at(i);
    return a + t * (at(i + 1) - a);
  }
  // Catmull-Rom between delays i+1 and i+2 (the reference model's reading of "d + 1").
  float cubic(float D) const {
    const int i = int(D);
    const float t = D - float(i);
    const float xm1 = at(i), x0 = at(i + 1), x1 = at(i + 2), x2 = at(i + 3);
    const float c1 = 0.5f * (x1 - xm1), c2 = xm1 - 2.5f * x0 + 2 * x1 - 0.5f * x2, c3 = 0.5f * (x2 - xm1) + 1.5f * (x0 - x1);
    return ((c3 * t + c2) * t + c1) * t + x0;
  }
};

float snap(float e) {
  const float r = std::floor(e + 0.5f);
  const float q = r / e;
  return (q >= 1 - 1.f / 1024 && q < 1 + 2.f / 1024) ? r : e;
}

struct Voice {   // one comb on one channel
  Line A, B, C;
  float lp = 0, u = 0, ic1 = 0, ic2 = 0, og = 0;
};
struct Comb {
  Voice v[MaxChannels];
  float d2 = 0, R = 0, ap = 0, d1 = 0, p = 0, pd = 0;   // ramp currents
};

class CombModule final : public Module {
public:
  void prepare(double rate, int channels) override {
    fs = float(rate);
    C = std::clamp(channels, 1, MaxChannels);
    for (auto &c : comb) c = Comb{};
  }
  void block(ParamSource &P, Bus &io) override {
    const int n = io.n;
    const auto &def = atticKind(AkComb);
    auto slot = [&](int p, int u = 0) { return atticSlot(def, p, u); };
    float in[MaxChannels][Block], wet[MaxChannels][Block] = {};
    for (int c = 0; c < C; ++c) std::copy(io.ch[c], io.ch[c] + n, in[c]);
    int order[Units], A = 0;
    for (int i = 0; i < Units; ++i) if (P.on(slot(CActive, i), i)) order[A++] = i;
    for (int k = 0; k < A; ++k) {
      const int ci = order[k];
      Comb &cb = comb[ci];
      const float note = keyNote(P, P.value(slot(CPitch, ci), ci) + P.value(slot(CTranspose), ci));
      float T = P.value(slot(CDecay, ci), ci) * P.value(slot(CDecayScale), ci);
      const float gdB = P.value(slot(CGain, ci), ci) + P.value(slot(CGlobalGain), ci);
      const float f = 8.175799f * std::exp2(note / 12.f), fn = f / fs;
      float outGain = dbToGain(gdB);
      if (outGain < 1.52587890625e-5f) outGain = 0;
      const float fb = T <= 0 ? 0.f : T >= 20 ? 1.f : std::exp2(-9.965784f / (f * T));
      const float warp = P.value(slot(CWarp), ci), damping = P.value(slot(CDamping), ci), pos = P.value(slot(CPosition), ci);
      const float L = std::max(1 / fn - 2, 2.f);
      const float d1T = snap(L * (0.5f + 0.5f * warp));
      const float d2T = snap(std::clamp(L - 2 - d1T, 0.5f, 262144.f));
      const float RT = damping * damping * damping * damping + 0.0002f;
      const float apT = 0.618f * warp;
      const float pT = 0.4945f * pos * (3 - 2 * std::sqrt(pos));
      const float pdT = std::min(P.value(slot(CPredelay), ci) * fs, 262144.f);
      const float hc = 1 - std::exp(-6.2831853f * fn);
      const float gs = tanApprox(fn);
      float t[MaxChannels];
      spreadTargets(k, A, C, P.value(slot(CSpread), ci), t);
      // The ramps (spec §8), sample by sample, shared by the comb's channels.
      float rd2[Block], rR[Block], rap[Block], rd1[Block], rp[Block], rpd[Block];
      const float id2 = (d2T - cb.d2) / Block, iR = (RT - cb.R) / Block, iap = (apT - cb.ap) / Block,
                  id1 = (d1T - cb.d1) / Block, ip = (pT - cb.p) / (2 * Block), ipd = (pdT - cb.pd) / (32 * Block);
      for (int i = 0; i < n; ++i) {
        rd2[i] = cb.d2 += id2; rR[i] = cb.R += iR; rap[i] = cb.ap += iap;
        rd1[i] = cb.d1 += id1; rp[i] = cb.p += ip; rpd[i] = cb.pd += ipd;
      }
      const float maxD2 = std::max(d2T, rd2[0]) + 2, maxD1 = std::max(d1T, rd1[0]) + 2, maxPd = std::max(pdT, rpd[0]) + 2;
      for (int ch = 0; ch < C; ++ch) {
        if (t[ch] == 0) continue;   // a channel the comb doesn't reach: its loop holds still
        Voice &v = cb.v[ch];
        v.A.need(maxPd); v.B.need(maxD2); v.C.need(maxD1);
        const float og0 = v.og, iog = (outGain * t[ch] - og0) / Block;
        for (int i = 0; i < n; ++i) {
          const float x = in[ch][i];
          v.lp += hc * (x - v.lp);
          v.A.write(x - v.lp);
          const float pdx = v.A.linear(rpd[i]);
          v.B.write(pdx - fb * v.u);
          const float r = v.B.cubic(rd2[i]);
          const float kk = 1 / rR[i], h = 1 / (1 + gs * (gs + kk));
          const float hp = (r - (gs + kk) * v.ic1 - v.ic2) * h;
          const float bp = gs * hp + v.ic1;
          v.ic1 = gs * hp + bp;
          v.ic2 += 2 * gs * bp;
          const float z = v.C.cubic(rd1[i]);
          const float wv = -kk * bp - rap[i] * z;
          v.C.write(wv);
          v.u = z + rap[i] * wv;
          const float T1 = v.B.linear(rp[i] * rd2[i]), T2 = v.C.linear((1 - rp[i]) * rd1[i]);
          v.og += iog;
          wet[ch][i] += v.og * (T2 + 2 * rp[i] * T1);
        }
      }
    }
    float dryBuf[MaxChannels][Block];
    Bus dry = io;
    for (int c = 0; c < C; ++c) { std::copy(in[c], in[c] + n, dryBuf[c]); dry.ch[c] = dryBuf[c]; std::copy(wet[c], wet[c] + n, io.ch[c]); }
    const float m = P.value(slot(CDryWet), 0);
    mixDryWet(dry, io, mixPrev < 0 ? m : mixPrev, m);
    mixPrev = m;
  }

private:
  float fs = 48000;
  int C = 2;
  Comb comb[Units];
  float mixPrev = -1;
};
} // namespace
std::unique_ptr<Module> makeComb() { return std::make_unique<CombModule>(); }
} // namespace attic
} // namespace amalthea
