// SPDX-License-Identifier: GPL-3.0-or-later
// WARPS (docs/WARPS.md): Mutable Instruments Warps' cross-modulation made an ATTIC module that plays the channels
// against one another. The core is the WARPS insert's (native/warps_xmod.hpp: the input amplifiers, the 4x
// oversampling, the wavefolder and crossfade tables, the six algorithms): one implementation.
//   a unit (up to eight)  on each of its channels, that channel is Warps' carrier and the channel PARTNER places
//                         along (1 .. 7, round the channels) its modulator: two sounds of the patch modulating each
//                         other. ALGO sweeps Warps' algorithms with their crossfades between neighbours: CROSSFADE,
//                         FOLD, the diode RING, the digital RING, XOR, COMPARATOR; TIMBRE is Warps' (skewed as the
//                         module skews it). GAIN, SPREAD.
//   the module            DRIVE (the input amplifiers, both inputs: Warps' LEVEL pots squared); LEVEL, MIX.
// Changed from the insert: no internal oscillator, vocoder or frequency shifter (SHIFT is ATTIC's shifter): both
// inputs are the patch's own channels. On one channel a unit modulates the channel with itself.
#include "attic_units.hpp"
#include "native/warps_xmod.hpp"
namespace amalthea {
namespace attic {
namespace {
using namespace warps_xmod;
enum WarpsParam { WActive, WAlgo, WTimbre, WPartner, WGain, WSpread, WDrive, WLevel, WMix };
constexpr int OverN = Over * Block;

const Tables &tables() { static const Tables t; return t; }   // (built once, off the audio thread: prepare)

struct Cell {
  Amplifier amp[2];
  Upsampler<Over, OverTaps> up[2];
  Downsampler<Over, OverTaps> down;
  float algo = -1, param = 0;
  void init() {
    for (auto &a : amp) a.clear();
    for (auto &u : up) { u.init(.4); u.clear(); }
    down.init(.4 / Over); down.clear();
    algo = -1; param = 0;
  }
  void clear() { for (auto &a : amp) a.clear(); for (auto &u : up) u.clear(); down.clear(); algo = -1; }
};

class WarpsModule final : public UnitEffect {
public:
  WarpsModule() : UnitEffect(AkWarps) {}

private:
  void prepared() override {
    T = &tables();
    for (auto &u : cells) for (auto &z : u) z.init();
  }
  void unit(ParamSource &P, int u, bool) override {
    algo[u] = std::clamp(P.value(slot(WAlgo, u), u), 0.f, 1.f);
    timbre[u] = std::clamp(P.value(slot(WTimbre, u), u), 0.f, 1.f);
    partner[u] = std::clamp(int(std::lround(P.value(slot(WPartner, u), u))), 1, 7);
    const float pot = std::clamp(P.value(slot(WDrive), u), 0.f, 1.f);
    drive[u] = pot * pot;
  }
  template <int A> void pair(const float *x1, const float *x2, float *out, int size, float param, float paramStep, float balance, float balanceStep) {
    for (int i = 0; i < size; ++i) {
      const float a = xmod<A>(*T, x1[i], x2[i], param), b = xmod<A + 1>(*T, x1[i], x2[i], param);
      out[i] = a + (b - a) * balance;
      param += paramStep; balance += balanceStep;
    }
  }
  void cell(int u, int c, const float *in, float *out, int n) override {
    Cell &z = cells[u][c];
    const float *mod = dry[(c + partner[u]) % C];   // the modulator: the channel PARTNER along
    float a1[Block], a2[Block], carrier[Block], modulator[Block];
    for (int i = 0; i < n; ++i) { a1[i] = clip16(in[i]); a2[i] = clip16(mod[i]); }
    z.amp[0].process(drive[u], 1, a1, carrier, n);
    z.amp[1].process(drive[u], 1, a2, modulator, n);
    float oc[OverN], om[OverN], oo[OverN];
    z.up[0].process(carrier, oc, n);
    z.up[1].process(modulator, om, n);
    // Warps' ProcessXmod: the algorithm (here the whole ALGO range across the six) and its skewed TIMBRE, ramped
    const float alg = std::min(algo[u] * 5.999f, 5.999f), prevAlg = z.algo < 0 ? alg : std::min(z.algo * 5.999f, 5.999f);
    const int ai = int(alg), pi = int(prevAlg);
    const float af = alg - float(ai);
    float pf = prevAlg - float(pi);
    if (ai != pi) pf = af;
    auto skewed = [](float knob, float p) { const float skew = knob * 0.75f; return p * (1 + skew * (p - 1)); };   // (the knob's place: ALGO's range is Warps' first three quarters)
    const float p1 = skewed(algo[u], timbre[u]), p0 = z.algo < 0 ? p1 : z.param;
    const int size = n * Over;
    const float step = 1.f / float(size);
    switch (ai) {
      case 0: pair<0>(om, oc, oo, size, p0, (p1 - p0) * step, pf, (af - pf) * step); break;
      case 1: pair<1>(om, oc, oo, size, p0, (p1 - p0) * step, pf, (af - pf) * step); break;
      case 2: pair<2>(om, oc, oo, size, p0, (p1 - p0) * step, pf, (af - pf) * step); break;
      case 3: pair<3>(om, oc, oo, size, p0, (p1 - p0) * step, pf, (af - pf) * step); break;
      case 4: pair<4>(om, oc, oo, size, p0, (p1 - p0) * step, pf, (af - pf) * step); break;
      default: pair<5>(om, oc, oo, size, p0, (p1 - p0) * step, pf, (af - pf) * step); break;
    }
    z.down.process(oo, out, size);
    for (int i = 0; i < n; ++i) out[i] = clip16(out[i]);
    z.algo = algo[u]; z.param = p1;
  }
  void clearUnit(int u) override { for (auto &z : cells[u]) z.clear(); }
  const Tables *T = nullptr;
  Cell cells[EffectUnits][MaxChannels];
  float algo[EffectUnits] = {}, timbre[EffectUnits] = {}, drive[EffectUnits] = {};
  int partner[EffectUnits] = {};
};
} // namespace
std::unique_ptr<Module> makeWarps() { return std::make_unique<WarpsModule>(); }
} // namespace attic
} // namespace amalthea
