// SPDX-License-Identifier: GPL-3.0-or-later
#include "biofield_reverb.hpp"
#include "core.hpp"
#include "../third_party/tal-reverb-iii/AudioUtils.h"
#include "../third_party/tal-reverb-iii/TalEq.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <iterator>
#include <vector>
namespace amalthea {
namespace biofield_reverb {
#include "biofield_reverb_core.inc"
// Where the program has what these routines use.
constexpr u32 Unit = 0x530, In = 0x640, Slot = 0x6c8, Out = 0x700, Numbers = 0x9c6, Lines = 0xc400, Damp = Lines + 0xcd, Line = 0x10000;
constexpr int Dampers = 12;
}
struct BiofieldReverb::Impl {
  biofield_reverb::State s; Controls now;
  Impl() {
    using namespace biofield_reverb; for (u32 i = 0; i < std::size(Tables); ++i) s.Y[aty(TablesAt + i)] = Tables[i];
    s.X[0x12] = int(Out); s.X[atx(Slot + 6)] = int(Lines); s.X[atx(Slot + 7)] = int(Line); tune(); s.X[atx(Unit)] = int(Line);
  }
  void registers() { s.a = s.b = 0; s.m0 = s.m1 = s.m2 = s.m3 = s.m4 = s.m5 = s.m6 = s.m7 = 0xffffff; }
  void tune() {   // the program's routine; it also begins the sound anew, so what sounds is kept over it
    using namespace biofield_reverb; const int at = s.X[atx(Unit)], l = s.X[atx(Unit + 1)], r = s.Y[aty(Unit + 1)]; int damp[Dampers]; for (int k = 0; k < Dampers; ++k) damp[k] = s.Y[aty(Damp + 2 * u32(k))];
    const int n[7][2] = {{2, now.size}, {3, now.shape}, {4, now.decay}, {7, now.lowpass}, {8, now.highpass}, {9, now.diffusion}, {10, now.damping}}; for (auto &q : n) s.X[atx(Numbers + u32(q[0]))] = std::clamp(q[1], 0, 127);
    registers(); s.r0 = Numbers; s.r1 = Slot; s.r5 = Unit; f_22e8(s);
    s.X[atx(Unit)] = at; s.X[atx(Unit + 1)] = l; s.Y[aty(Unit + 1)] = r; for (int k = 0; k < Dampers; ++k) s.Y[aty(Damp + 2 * u32(k))] = damp[k];
  }
};
BiofieldReverb::BiofieldReverb() : impl(std::make_unique<Impl>()) {}
BiofieldReverb::~BiofieldReverb() = default;
void BiofieldReverb::set(const Controls &c) { if (c == impl->now) return; impl->now = c; impl->tune(); }
void BiofieldReverb::clear() {
  using namespace biofield_reverb; auto &s = impl->s; std::fill(s.Y, s.Y + 0x6000, 0); std::fill(s.X + atx(Lines), s.X + atx(Lines) + 0xc0, 0);
  s.X[atx(Unit)] = int(Line); s.X[atx(Unit + 1)] = s.Y[aty(Unit + 1)] = 0; for (int k = 0; k < Dampers; ++k) s.Y[aty(Damp + 2 * u32(k))] = 0;
}
void BiofieldReverb::play(const int *in, int *out) {
  using namespace biofield_reverb; auto &s = impl->s; std::copy(in, in + 2 * Frames, s.X + atx(In)); impl->registers(); s.r0 = In; s.r4 = Unit; f_1f40(s);
  const int *y = s.Y + aty(Out); std::copy(y, y + 2 * Frames, out);
}

namespace {
constexpr int PredelayMost = 44100;
constexpr float Headroom = .125f;          // a mix may be louder than one instrument: into the 24-bit words this much lower
constexpr int Hush = 16;                  // words this small are its own rounding, going round
constexpr float Makeup = 15.f;             // and as loud, at the settings every appliance starts with, as the reverb that was here before
// DECAY in steps of 5: the instrument's own number that rings as long as the reverb before it did at that setting (sessions keep
// their length; 35, where every appliance starts, is what most factory sounds have), and how long that is, as measured.
constexpr uint8_t Decays[21] = {0, 16, 34, 66, 80, 89, 95, 100, 104, 107, 109, 111, 113, 114, 115, 117, 118, 120, 121, 123, 124};
constexpr float Seconds[21] = {.74f, .75f, .79f, 1.25f, 1.94f, 2.87f, 3.93f, 5.3f, 7, 9, 10.8f, 13.3f, 16.7f, 18.8f, 21.6f, 29, 34, 50, 63, 109, 147};
template <class T> float along(const T *t, int v) { const float x = float(std::clamp(v, 0, 100)) * .2f; const int k = std::min(19, int(x)); return float(t[k]) + (float(t[k + 1]) - float(t[k])) * (x - float(k)); }
}
int biofieldDecay(int v) { return int(std::lround(along(Decays, v))); }
float masterReverbSeconds(int v) { return along(Seconds, v); }
struct MasterReverb::Impl {
  BiofieldReverb core; TalEq eqL{44100}, eqR{44100}; std::vector<float> line = std::vector<float>(size_t(PredelayMost + 1) * 2);
  int at = 0, before = 0, k = 0, in[2 * BiofieldReverb::Frames]{}, out[2 * BiofieldReverb::Frames]{}; float width = 1; bool active = false; int quiet = 0;
};
MasterReverb::MasterReverb() : impl(std::make_unique<Impl>()) { configure(MasterSettings{}); }
MasterReverb::~MasterReverb() = default;
void MasterReverb::configure(const MasterSettings &s) {
  auto &a = *impl; AudioUtils scale; BiofieldReverb::Controls c; c.decay = biofieldDecay(s.value(9, 1)); c.lowpass = 127; a.core.set(c);   // (its Lowpass open: HIGH TONE does that)
 
  for (auto *q : {&a.eqL, &a.eqR}) { q->setLowShelfGain(s.value(9, 2) * .01f); q->setHighShelfGain(s.value(9, 3) * .01f); q->setLowShelfFrequency(s.value(9, 6) * .01f); q->setHighShelfFrequency(s.value(9, 7) * .01f); }
  a.before = std::clamp(int(scale.getLogScaledValue(s.value(9, 4) * .01f) * PredelayMost), 0, PredelayMost); a.width = s.value(9, 5) * .01f;
}
void MasterReverb::clear() {
  auto &a = *impl; a.core.clear(); a.eqL.clear(); a.eqR.clear(); std::fill(a.line.begin(), a.line.end(), 0.f); std::fill(std::begin(a.in), std::end(a.in), 0); std::fill(std::begin(a.out), std::end(a.out), 0); a.at = a.k = 0; a.active = false; a.quiet = 0;
}
void MasterReverb::process(float l, float r, float &ol, float &orr) {
  auto &a = *impl; const bool fed = std::abs(l) + std::abs(r) > 1e-12f; if (fed) { a.active = true; a.quiet = 0; } if (!a.active) { ol = orr = 0; return; }
  float *w = &a.line[size_t(a.at) * 2]; w[0] = std::isfinite(l) ? l : 0; w[1] = std::isfinite(r) ? r : 0; int from = a.at - a.before; if (from < 0) from += PredelayMost + 1; float x = a.line[size_t(from) * 2], y = a.line[size_t(from) * 2 + 1]; if (++a.at > PredelayMost) a.at = 0;
  a.eqL.process(&x); a.eqR.process(&y); const size_t i = size_t(a.k) * 2; auto word = [](float v) { return int(std::lrint(std::clamp(v * (Headroom * 8388608.f), -8388608.f, 8388607.f))); };
  const float p = float(a.out[i]) * (Makeup / 8388608.f), q = float(a.out[i + 1]) * (Makeup / 8388608.f), m = (p + q) * .5f, s = (p - q) * .5f * a.width; ol = m + s; orr = m - s;
  a.in[i] = word(x); a.in[i + 1] = word(y);
  if (++a.k == BiofieldReverb::Frames) {
    a.k = 0; a.core.play(a.in, a.out); int most = 0; for (int v : a.out) most = std::max(most, std::abs(v)); if (most > Hush) a.quiet = 0; else a.quiet += BiofieldReverb::Frames;
    if (a.quiet > PredelayMost * 3 / 2) { a.active = false; std::fill(std::begin(a.out), std::end(a.out), 0); }   // (rung out, PREDELAY included: nothing to compute till something comes)
  }
}
} // namespace amalthea
