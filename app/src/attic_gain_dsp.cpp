// GAIN (spec/gain.md): loudness as distance. Turning it down muffles the sound, delays it by up to 50 ms and fades
// in two reflections through a small diffuser; moving it glides the delay (a Doppler shift). Each channel apart.
#include "attic_internal.hpp"
namespace amalthea {
namespace attic {
namespace {
enum GainParam { GnGain, GnTrim, GnMuffle, GnEcho };
constexpr float NoteLo = -36.37632f, NoteHi = 142.09578f;

float lagrange6(const float *P, float t) {
  const float Ei = P[2] + P[3], Em = P[1] + P[4], Eo = P[0] + P[5];
  const float Oi = P[2] - P[3], Om = P[1] - P[4], Oo = P[0] - P[5];
  const float c0 = 0.5859375f * Ei - 0.09765625f * Em + 0.01171875f * Eo;
  const float c1 = -1.359375f * Oi + 0.15885417f * Om - 0.0234375f * Oo;
  const float c2 = -0.35416666f * Ei + 0.40625f * Em - 0.052083332f * Eo;
  const float c3 = 1.5416666f * Oi - 0.6875f * Om + 0.10416666f * Oo;
  const float c4 = 0.041666668f * Ei - 0.0625f * Em + 0.020833334f * Eo;
  const float c5 = -0.41666666f * Oi + 0.20833333f * Om - 0.041666668f * Oo;
  return ((((c5 * t + c4) * t + c3) * t + c2) * t + c1) * t + c0;
}

struct Chan {
  std::vector<float> ring = std::vector<float>(65536, 0.f);
  uint32_t idx = 0;
  float ap1[2048] = {}, ap2[2048] = {};
  uint32_t i1 = 0x7ff, i2 = 0x7ff;
  float lp = 0, rs = 0, hx = 0, hy = 0;
  float fb[Block] = {};
};

class GainModule final : public Module {
public:
  void prepare(double rate, int channels) override {
    fs = float(rate);
    C = std::clamp(channels, 1, MaxChannels);
    dAp1 = int(fs * 0.01f);
    dAp2 = int(fs * 0.0023606799f);
    hp = 1 - 100 / fs;
    hg = hp * 0.5f + 0.5f;
    for (auto &c : ch) c = Chan{};
    g = c = D1 = D2 = 0;
  }
  void block(ParamSource &P, Bus &io) override {
    const int n = io.n;
    const auto &def = atticKind(AkGain);
    const float gdb = P.value(atticSlot(def, GnGain, 0), 0), trim = P.value(atticSlot(def, GnTrim, 0), 0);
    const float muffle = P.value(atticSlot(def, GnMuffle, 0), 0), echo = P.value(atticSlot(def, GnEcho, 0), 0);
    float lin = std::pow(10.f, (gdb + trim) / 20);
    if (lin < 1.9073486e-6f) lin = 0;
    const float x = gdb * 0.008326394f + 0.99999994f;
    const float note = NoteLo + (NoteHi - NoteLo) * std::pow(std::max(x, 0.f), 4 * muffle);
    const float F = 8.175799f * std::exp2(note / 12);
    const float ct = 1 - std::exp(-6.2831853f * F / fs);
    const float dist = -(gdb * 0.008326394f - 5.96e-8f) * echo;
    const float gInc = (lin - g) / Block, cInc = (ct - c) / (2 * Block);
    const float d1Inc = (0.05f * dist * fs - D1) / (2 * Block), d2Inc = ((0.1f * echo - 0.05f * dist) * fs - D2) / (2 * Block);
    const float g0 = g, c0 = c, D10 = D1, D20 = D2;
    for (int k = 0; k < C; ++k) {
      Chan &s = ch[k];
      float *o = io.ch[k];
      for (int i = 0; i < n; ++i) s.ring[(s.idx + 1 + uint32_t(i)) & 0xffff] = o[i] - 0.2f * s.fb[i];
      const uint32_t w9 = s.idx + uint32_t(n);
      float gg = g0, cc = c0, d1 = D10, d2 = D20;
      for (int i = 0; i < n; ++i) {
        const int base = (n - i) << 12;
        d1 += d1Inc;
        int q = int(d1 * 4096);
        int pos = (base + q) >> 12;
        float fr = float(q & 0xfff) / 4096;
        float Pp[6];
        for (int j = 0; j < 6; ++j) Pp[j] = s.ring[(w9 - uint32_t(pos) - uint32_t(j)) & 0xffff];
        const float din = lagrange6(Pp, fr - 0.5f);
        gg += gInc; cc += cInc; d2 += d2Inc;
        auto tap = [&](float qf) {
          const int qq = int(qf);
          const int p2 = (base + qq) >> 12;
          const float f2 = float(qq & 0xfff) / 4096;
          const float a = s.ring[(w9 - uint32_t(p2)) & 0xffff];
          return a + f2 * (s.ring[(w9 - 1 - uint32_t(p2)) & 0xffff] - a);
        };
        const float Ta = tap(d2 * 2531.4673f), Tb = tap(d2 * 4096);
        s.lp += cc * (din - s.lp);
        s.rs += dist * cc * (2 * Ta + Tb - s.rs);
        const float y = hg * (s.rs - s.hx) + hp * s.hy;
        s.hx = s.rs; s.hy = y;
        float z = s.ap1[(s.i1 - uint32_t(dAp1)) & 0x7ff];
        float w = y - 0.6f * z;
        s.ap1[++s.i1 & 0x7ff] = w;
        const float o1 = z + 0.6f * w;
        z = s.ap2[(s.i2 - uint32_t(dAp2)) & 0x7ff];
        w = o1 - 0.6f * z;
        s.ap2[++s.i2 & 0x7ff] = w;
        const float o2 = z + 0.6f * w;
        s.fb[i] = o2;
        o[i] = gg * (cc > 0 ? s.lp / std::sqrt(cc) + o2 : o2);
      }
      s.idx += uint32_t(n);
    }
    g = g0 + gInc * float(n); c = c0 + cInc * float(n); D1 = D10 + d1Inc * float(n); D2 = D20 + d2Inc * float(n);
  }

private:
  float fs = 48000, hp = 0, hg = 0;
  int C = 2, dAp1 = 480, dAp2 = 113;
  Chan ch[MaxChannels];
  float g = 0, c = 0, D1 = 0, D2 = 0;
};
} // namespace
std::unique_ptr<Module> makeGain() { return std::make_unique<GainModule>(); }
} // namespace attic
} // namespace amalthea
