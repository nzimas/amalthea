// xr_check: XR (one unit, stereo) against the AuDelay reference (~/tools/aud_re/impl, bit-exact with the plug-in):
// the same input and settings, 64-sample blocks. Every factory preset and a sweep of settings. Exit 0: identical,
// sample for sample.
//   clang++ -std=c++17 -O2 -ffp-contract=off -I src -I ~/tools/aud_re/impl tools/xr_check.cpp src/attic_xr_dsp.cpp \
//     src/attic_params.cpp ~/tools/aud_re/impl/audelay.cpp -o /tmp/xr_check && /tmp/xr_check [SECONDS]
#include "audelay.hpp"
#include "attic_internal.hpp"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <random>
#include <vector>
using namespace amalthea; using namespace amalthea::attic;
struct Src : ParamSource {
  AtticProcessor p;
  float value(int s, int) override { return p.v[size_t(s)]; }
  bool on(int s, int u) override { return value(s, u) > 0; }
};
int main(int argc, char **argv) {
  const double secs = argc > 1 ? atof(argv[1]) : 20;
  const double rate = 44100;
  // (AU values: Time, Density, Regen, Lo-Fi, Mod, Pan, Mix, Out)
  std::vector<std::vector<float>> cases = {
    {0.5f, .5f, .5f, .5f, .5f, .5f, .5f, 0x1.fffffep-2f}, {0x1.95a85ap-2f, .5f, .75f, 1, .25f, .75f, .5f, 0x1.fffffep-2f},
    {0x1.1017b2p-1f, 1, 0x1.e66666p-1f, .25f, .75f, .25f, .5f, 0x1.fffffep-2f}, {0, 0, .5f, .5f, 1, 1, .75f, 0x1.fffffep-2f},
    {0x1.b8dd06p-1f, .5f, .75f, .25f, .25f, .75f, 0x1.b33334p-1f, 0x1.fffffep-2f},
    {0x1.2e64c4p-2f, 1, 0x1.f0a3d8p-1f, .5f, 0x1.99999ap-3f, 0x1.99999ap-2f, 0x1.99999ap-2f, 0x1.fffffep-2f},
    {0x1.ba0e1ep-2f, 1, 0x1.ccccccp-1f, 0x1.333334p-2f, 0x1.333334p-1f, 0x1.99999ap-2f, 0x1.99999ap-2f, 0x1.fffffep-2f},
    {0x1.203bb2p-1f, .75f, .75f, .25f, .75f, 1, 0x1.570a3ep-1f, 0x1.fffffep-2f},
    {0x1.5e3d86p-2f, .5f, 0, .75f, .75f, .25f, .5f, 0x1.fffffep-2f},
    {0x1.4c238cp-1f, .75f, 0x1.570a3ep-1f, 0x1.99999ap-2f, 0x1.333334p-1f, 0x1.51eb86p-2f, .75f, 0x1.fffffep-2f},
    {1, .75f, .75f, 0, 0, .75f, .75f, 0x1.fffffep-2f},
    {0, 0, 0, 0, 0, 0, 0, 0}, {1, 1, 1, 1, 1, 1, 1, 1}, {0.3f, .9f, 1, .6f, .1f, 0, 1, .8f},
  };
  const AuDelay::Param ap[8] = {AuDelay::Time, AuDelay::Density, AuDelay::Regen, AuDelay::LoFi, AuDelay::Mod, AuDelay::Pan, AuDelay::Mix, AuDelay::Out};
  const char *ids[8] = {"time_", "density_", "regen_", "lofi_", "mod_", "pan_", "mix_", "out"};
  const auto &d = atticKind(AkXr);
  int bad = 0;
  for (size_t k = 0; k < cases.size(); ++k) {
    AuDelay ref; for (int i = 0; i < 8; ++i) ref.setParam(ap[i], cases[k][size_t(i)]);
    ref.prepare(rate, 64);
    Src P; P.p = atticDefaultProcessor(AkXr);
    for (int u = 0; u < d.units; ++u) P.p.v[size_t(atticSlot(d, atticParamIndex(d, "active_"), u))] = u == 0;
    for (int i = 0; i < 8; ++i) {
      float v = AuDelay::toNative(ap[i], cases[k][size_t(i)]);
      if (i == 0) v /= 1000; else if (i < 7) v /= 100;
      P.p.v[size_t(atticSlot(d, atticParamIndex(d, ids[i]), 0))] = v;
    }
    P.p.v[size_t(atticSlot(d, atticParamIndex(d, "mix")))] = 1;
    auto m = makeXr(); m->prepare(rate, 2);
    std::mt19937 g(7);
    std::uniform_real_distribution<float> uni(-0.5f, 0.5f);
    double worst = 0, peak = 0;
    const int blocks = int(secs * rate / 64);
    for (int b = 0; b < blocks; ++b) {
      float L[64], R[64], oL[64], oR[64], xl[64], xr[64];
      for (int i = 0; i < 64; ++i) {
        const int t = b * 64 + i;
        const bool on = t < int(rate * 2) && (t / 2205) % 3 == 0;   // bursts of noise for two seconds, then silence
        L[i] = on ? uni(g) : 0.f; R[i] = on ? uni(g) * 0.7f : 0.f;
        if (t % 11025 == 0 && t < int(rate * 3)) L[i] = R[i] = 0.9f;
        xl[i] = L[i]; xr[i] = R[i];
      }
      ref.process(L, R, oL, oR, 64);
      Bus bus; bus.channels = 2; bus.n = 64; bus.ch[0] = xl; bus.ch[1] = xr;
      {   // (denormals flushed, as ATTIC's audio thread does and as the plug-in does)
#if defined(__aarch64__)
        uint64_t old; __asm__ volatile("mrs %0, fpcr" : "=r"(old)); const uint64_t ftz = old | (1ull << 24); __asm__ volatile("msr fpcr, %0" ::"r"(ftz));
        m->block(P, bus);
        __asm__ volatile("msr fpcr, %0" ::"r"(old));
#else
        m->block(P, bus);
#endif
      }
      for (int i = 0; i < 64; ++i) { worst = std::max(worst, double(std::fabs(oL[i] - xl[i])) + std::fabs(oR[i] - xr[i])); peak = std::max(peak, double(std::fabs(oL[i]))); }
    }
    std::printf("case %2zu: residual %g (peak %.3f)\n", k, worst, peak);
    bad += worst != 0;
  }
  std::printf(bad ? "%d cases differ\n" : "all identical\n", bad);
  return bad ? 1 : 0;
}
