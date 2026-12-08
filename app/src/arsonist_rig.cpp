// SPDX-License-Identifier: GPL-3.0-or-later
// ARSONIST's RIG (arsonist_rig.hpp): Guitarix's Faust-generated units (third_party/guitarix, GPL-2+) included here,
// each in its own namespace, behind RigPedal / the amp / the cabinet. The units are not modified: every port name
// they switch on is one value of the one PortIndex below.
#include "arsonist_rig.hpp"
#include <algorithm>
#include <cmath>
#include <complex>
#include <cstdint>
#include <cstring>
#include <vector>

#define FAUSTFLOAT float
#include "../third_party/guitarix/dsp/gx_common.h"
#include "../third_party/guitarix/dsp/gx_pluginlv2.h"
#include "../third_party/guitarix/dsp/gx_resampler.h"
enum PortIndex { EFFECTS_OUTPUT, EFFECTS_INPUT, LEVEL, TONE, DRIVE, BYPASS, GAIN1, PREGAIN, WET_DRY, MIDDLE, BASS, TREBLE,
                 HIGHGAIN, VOLUME, FUZZ, SUSTAIN, BOOST, SCREAM, TS9_LEVEL, TS9_TONE, TS9_DRIVE };
#include "../third_party/guitarix/units/bossds1.cc"
#include "../third_party/guitarix/units/mxrdist.cc"
#include "../third_party/guitarix/units/muff.cc"
#include "../third_party/guitarix/units/hornet.cc"
#include "../third_party/guitarix/units/rangem.cc"
#include "../third_party/guitarix/units/scream.cc"
#include "../third_party/guitarix/units/overdrive.cc"
#include "../third_party/guitarix/units/gxmetal_amp.cc"
#include "../third_party/guitarix/units/gxmetal_head.cc"
#include "../third_party/guitarix/units/gxamp.cc"
#include "../third_party/guitarix/units/gxamp2.cc"
#include "../third_party/guitarix/units/gxamp3.cc"
#include "../third_party/guitarix/units/gxamp4.cc"
#include "../third_party/guitarix/units/gxamp5.cc"
#include "../third_party/guitarix/units/gxamp6.cc"
#include "../third_party/guitarix/units/gxamp7.cc"
#include "../third_party/guitarix/units/gxamp8.cc"
#include "../third_party/guitarix/units/gxamp9.cc"
#include "../third_party/guitarix/units/gxamp10.cc"
#include "../third_party/guitarix/units/gxamp11.cc"
#include "../third_party/guitarix/units/gxamp12.cc"
#include "../third_party/guitarix/units/gxamp13.cc"
#include "../third_party/guitarix/units/gxamp14.cc"
#include "../third_party/guitarix/units/gxamp15.cc"
#include "../third_party/guitarix/units/gxamp16.cc"
#include "../third_party/guitarix/units/gxamp17.cc"
#include "../third_party/guitarix/units/gxamp18.cc"
#include "../third_party/guitarix/units/tonestack_default.cc"
#include "../third_party/guitarix/units/tonestack_bassman.cc"
#include "../third_party/guitarix/units/tonestack_twin.cc"
#include "../third_party/guitarix/units/tonestack_princeton.cc"
#include "../third_party/guitarix/units/tonestack_jcm800.cc"
#include "../third_party/guitarix/units/tonestack_jcm2000.cc"
#include "../third_party/guitarix/units/tonestack_mlead.cc"
#include "../third_party/guitarix/units/tonestack_m2199.cc"
#include "../third_party/guitarix/units/tonestack_ac30.cc"
#include "../third_party/guitarix/units/tonestack_soldano.cc"
#include "../third_party/guitarix/units/tonestack_mesa.cc"
#include "../third_party/guitarix/units/tonestack_jtm45.cc"
#include "../third_party/guitarix/units/tonestack_ac15.cc"
#include "../third_party/guitarix/units/tonestack_peavey.cc"
#include "../third_party/guitarix/units/tonestack_ibanez.cc"
#include "../third_party/guitarix/units/tonestack_roland.cc"
#include "../third_party/guitarix/units/tonestack_ampeg.cc"
#include "../third_party/guitarix/units/tonestack_ampeg_rev.cc"
#include "../third_party/guitarix/units/tonestack_sovtek.cc"
#include "../third_party/guitarix/units/tonestack_bogner.cc"
#include "../third_party/guitarix/units/tonestack_groove.cc"
#include "../third_party/guitarix/units/tonestack_crunch.cc"
#include "../third_party/guitarix/units/tonestack_fender_blues.cc"
#include "../third_party/guitarix/units/tonestack_fender_default.cc"
#include "../third_party/guitarix/units/tonestack_fender_deville.cc"
#include "../third_party/guitarix/units/tonestack_gibsen.cc"
#include "../third_party/guitarix/units/tonestack_engl.cc"
#include "../third_party/guitarix/dsp/cab_data.cc"
namespace ts9 {
#include "../third_party/guitarix/units/ts9sim.cc"
}
#undef max
#undef min

namespace amalthea {
namespace {
constexpr int Rate = 44100;
typedef PluginLV2 *(*GxMake)();
// The amp's tube pairings in Guitarix's menu order (gx_amp.lv2's amp_model).
const GxMake TubeMake[RigTubes] = {gxamp::plugin,  gxamp3::plugin,  gxamp14::plugin, gxamp10::plugin, gxamp18::plugin, gxamp2::plugin,
                                   gxamp9::plugin, gxamp11::plugin, gxamp17::plugin, gxamp13::plugin, gxamp5::plugin,  gxamp4::plugin,
                                   gxamp15::plugin, gxamp12::plugin, gxamp7::plugin, gxamp8::plugin,  gxamp16::plugin, gxamp6::plugin};
const char *const TubeName[RigTubes] = {"12AX7", "12AU7", "12AT7", "6DJ8", "6C16", "6V6", "12AX7 FB", "12AU7 FB", "12AT7 FB",
                                        "6DJ8 FB", "12AX7>6V6", "12AU7>6V6", "12AT7>6V6", "6DJ8>6V6", "12AX7 PP", "12AU7 PP",
                                        "12AT7 PP", "6DJ8 PP"};
const GxMake StackMake[RigStacks] = {
    tonestack_default::plugin, tonestack_bassman::plugin, tonestack_twin::plugin,    tonestack_princeton::plugin, tonestack_jcm800::plugin,
    tonestack_jcm2000::plugin, tonestack_mlead::plugin,   tonestack_m2199::plugin,   tonestack_ac30::plugin,      tonestack_soldano::plugin,
    tonestack_mesa::plugin,    tonestack_jtm45::plugin,   tonestack_ac15::plugin,    tonestack_peavey::plugin,    tonestack_ibanez::plugin,
    tonestack_roland::plugin,  tonestack_ampeg::plugin,   tonestack_ampeg_rev::plugin, tonestack_sovtek::plugin,  tonestack_bogner::plugin,
    tonestack_groove::plugin,  tonestack_crunch::plugin,  tonestack_fender_blues::plugin, tonestack_fender_default::plugin,
    tonestack_fender_deville::plugin, tonestack_gibsen::plugin, tonestack_engl::plugin};
const char *const StackName[RigStacks] = {"STANDARD", "BASSMAN", "TWIN", "PRINCETON", "JCM-800", "JCM-2000", "M-LEAD", "M2199", "AC-30",
                                          "SOL 100", "MESA", "JTM-45", "AC-15", "PEAVEY", "IBANEZ", "ROLAND", "AMPEG", "AMPEG REV",
                                          "SOVTEK", "BOGNER", "GROOVE", "CRUNCH", "BLUES", "FENDER", "DEVILLE", "GIBSEN", "ENGL"};
CabDesc *const Cab[RigCabs] = {(CabDesc *)&cab_data_4x12, (CabDesc *)&cab_data_2x12, (CabDesc *)&cab_data_1x12, (CabDesc *)&cab_data_4x10,
                               (CabDesc *)&cab_data_2x10, (CabDesc *)&cab_data_HighGain, (CabDesc *)&cab_data_Twin, (CabDesc *)&cab_data_Bassman,
                               (CabDesc *)&cab_data_Marshall, (CabDesc *)&cab_data_AC30, (CabDesc *)&cab_data_Princeton, (CabDesc *)&cab_data_A2,
                               (CabDesc *)&cab_data_1x15, (CabDesc *)&cab_data_mesa, (CabDesc *)&cab_data_briliant, (CabDesc *)&cab_data_vitalize,
                               (CabDesc *)&cab_data_charisma, (CabDesc *)&cab_data_1x8};
const char *const CabName[RigCabs] = {"4X12", "2X12", "1X12", "4X10", "2X10", "HIGH GAIN", "TWIN", "BASSMAN", "MARSHALL", "AC-30",
                                      "PRINCETON", "A2", "1X15", "MESA", "BRILLIANT", "VITALIZE", "CHARISMA", "1X8"};

struct PedalInfo { const char *name, *shortName; int knobs; const char *knob[RigKnobs]; uint32_t colour; };
const PedalInfo Pedal[RigPedalKinds] = {
    {"EMPTY", "---", 0, {}, 0x303030},
    {"NOISE GATE", "GTE", 2, {"THRESHOLD", "RELEASE"}, 0x2a2a2a},
    {"TS9", "TS9", 3, {"DRIVE", "TONE", "LEVEL"}, 0x2e9a4e},
    {"DS-1", "DS1", 3, {"DIST", "TONE", "LEVEL"}, 0xe07a10},
    {"DIST+", "DS+", 2, {"DIST", "OUTPUT"}, 0xd8c020},
    {"MUFF", "MUF", 2, {"TONE", "VOLUME"}, 0xb8b8b8},
    {"HORNET", "HRN", 3, {"FUZZ", "SUSTAIN", "VOLUME"}, 0x8a1010},
    {"RANGEMASTER", "RNG", 1, {"BOOST"}, 0x707a80},
    {"SCREAMER", "SCR", 1, {"SCREAM"}, 0x6a2a8a},
    {"OVERDRIVE", "OD", 2, {"DRIVE", "MIX"}, 0x1e5aa8},
    {"EQ", "EQ", 4, {"LOW", "MID", "MID FREQ", "HIGH"}, 0xdedede},
    {"TIGHT", "TGT", 1, {"CUT"}, 0x404850},
    {"CHORUS", "CHO", 3, {"RATE", "DEPTH", "MIX"}, 0x3a8ac8},
    {"FLANGER", "FLG", 4, {"RATE", "DEPTH", "FEEDBACK", "MIX"}, 0x8a3ac0},
};
inline float lerp(float a, float b, float t) { return a + (b - a) * t; }
float dbToGain(float db) { return std::pow(10.f, db / 20.f); }

// An RBJ biquad (direct form I, double state).
struct Biquad {
  double b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0, x1 = 0, x2 = 0, y1 = 0, y2 = 0;
  void set(int type, double f, double q, double db) {
    double w = 2 * M_PI * std::min(f, Rate * 0.45) / Rate, c = std::cos(w), s = std::sin(w), al = s / (2 * q), A = std::pow(10.0, db / 40);
    double B0, B1, B2, A0, A1, A2;
    switch (type) {
      case 0: B0 = (1 - c) / 2; B1 = 1 - c; B2 = B0; A0 = 1 + al; A1 = -2 * c; A2 = 1 - al; break;   // low-pass
      case 1: B0 = (1 + c) / 2; B1 = -(1 + c); B2 = B0; A0 = 1 + al; A1 = -2 * c; A2 = 1 - al; break;  // high-pass
      case 2: B0 = 1 + al * A; B1 = -2 * c; B2 = 1 - al * A; A0 = 1 + al / A; A1 = -2 * c; A2 = 1 - al / A; break;   // peak
      case 3: { double sq = 2 * std::sqrt(A) * al;   // low shelf
        B0 = A * ((A + 1) - (A - 1) * c + sq); B1 = 2 * A * ((A - 1) - (A + 1) * c); B2 = A * ((A + 1) - (A - 1) * c - sq);
        A0 = (A + 1) + (A - 1) * c + sq; A1 = -2 * ((A - 1) + (A + 1) * c); A2 = (A + 1) + (A - 1) * c - sq; break; }
      default: { double sq = 2 * std::sqrt(A) * al;   // high shelf
        B0 = A * ((A + 1) + (A - 1) * c + sq); B1 = -2 * A * ((A - 1) + (A + 1) * c); B2 = A * ((A + 1) + (A - 1) * c - sq);
        A0 = (A + 1) - (A - 1) * c + sq; A1 = 2 * ((A - 1) - (A + 1) * c); A2 = (A + 1) - (A - 1) * c - sq; break; }
    }
    b0 = B0 / A0; b1 = B1 / A0; b2 = B2 / A0; a1 = A1 / A0; a2 = A2 / A0;
  }
  inline float run(float x) {
    double y = b0 * x + b1 * x1 + b2 * x2 - a1 * y1 - a2 * y2;
    x2 = x1; x1 = x; y2 = y1; y1 = (std::fabs(y) < 1e-20 ? 0 : y);
    return float(y);
  }
  void clear() { x1 = x2 = y1 = y2 = 0; }
};

// A Guitarix unit and the floats its ports point at.
struct GxUnit {
  PluginLV2 *p = nullptr;
  float port[24] = {};
  explicit GxUnit(GxMake make) : p(make()) {
    for (int k = 0; k < 24; ++k) p->connect_ports(uint32_t(k), &port[k], p);
    port[WET_DRY] = 100;
    p->set_samplerate(Rate, p);
    if (p->activate_plugin) p->activate_plugin(true, p);
  }
  ~GxUnit() { if (p->activate_plugin) p->activate_plugin(false, p); p->delete_instance(p); }
  void run(float *buf, int n) { p->mono_audio(n, buf, buf, p); }
  void clear() { if (p->clear_state) p->clear_state(p); }
};

// The noise gate: a peak follower on the rig's input (the DI), opened above THRESHOLD with a little hysteresis,
// closing over RELEASE. Black metal's stops are silent stops.
struct Gate {
  float env = 0, gain = 0, thr = 0.01f, rel = 0.999f;
  void set(const RigPedal &p) {
    thr = dbToGain(lerp(-70.f, -30.f, p.knob[0]));
    rel = std::exp(-1.f / (Rate * lerp(0.01f, 0.25f, p.knob[1])));
  }
  void run(float *b, int n) {
    for (int i = 0; i < n; ++i) {
      float a = std::fabs(b[i]);
      env = a > env ? a : env * 0.9995f;
      float target = env > thr ? 1.f : env > thr * 0.5f ? gain : 0.f;
      gain = target > gain ? gain + (target - gain) * 0.05f : gain * rel + target * (1 - rel);
      b[i] *= gain;
    }
  }
};

// CHORUS and FLANGER: a delay line read by a slow sine (7 to 20 ms for the chorus, 0.3 to 5 ms with feedback for
// the flanger), mixed with the dry note.
struct Modulator {
  std::vector<float> buf;
  int w = 0;
  double ph = 0, inc = 0;
  float base = 0, depth = 0, fb = 0, mix = 0.5f, wet = 0;
  bool chorus = true;
  void set(const RigPedal &p, bool isChorus) {
    chorus = isChorus;
    const auto &k = p.knob;
    if (buf.empty()) buf.assign(2048, 0.f);
    inc = 2 * M_PI * (chorus ? lerp(0.15f, 3.0f, k[0]) : lerp(0.05f, 1.5f, k[0])) / Rate;
    base = (chorus ? 0.007f : 0.0003f) * Rate;
    depth = (chorus ? lerp(0.001f, 0.012f, k[1]) : lerp(0.0005f, 0.0045f, k[1])) * Rate;
    fb = chorus ? 0.f : lerp(0.f, 0.85f, k[2]);
    mix = chorus ? lerp(0.2f, 0.7f, k[2]) : lerp(0.2f, 0.6f, k[3]);
  }
  void run(float *b, int n) {
    const int size = int(buf.size());
    for (int i = 0; i < n; ++i) {
      const float d = base + depth * float(0.5 + 0.5 * std::sin(ph));
      ph += inc;if (ph > 2 * M_PI) ph -= 2 * M_PI;
      float rd = float(w) - d;while (rd < 0) rd += float(size);
      const int i0 = int(rd) % size, i1 = (i0 + 1) % size;const float f = rd - std::floor(rd);
      wet = buf[size_t(i0)] + (buf[size_t(i1)] - buf[size_t(i0)]) * f;
      buf[size_t(w)] = b[i] + fb * wet;
      w = w + 1 == size ? 0 : w + 1;
      b[i] = chorus ? (b[i] + wet * mix) / (1 + mix * 0.5f) : b[i] * (1 - mix) + wet * mix;
    }
  }
  void clear() { std::fill(buf.begin(), buf.end(), 0.f); wet = 0; }
};

struct PedalUnit {
  uint8_t kind = RpNone;
  Modulator mod;
  std::unique_ptr<GxUnit> gx;
  std::unique_ptr<ts9::ts9sim> ts9;
  float ts9Port[3] = {-16, 400, 0.5f};
  Gate gate;
  Biquad eq[4];
  float level = 1;   // a makeup gain of ours (the units' own outputs differ wildly)
  explicit PedalUnit(int k) : kind(uint8_t(k)) {
    switch (k) {
      case RpBoost:
        ts9 = std::make_unique<ts9::ts9sim>();
        ts9::ts9sim::connect_static(TS9_LEVEL, &ts9Port[0], ts9.get());
        ts9::ts9sim::connect_static(TS9_TONE, &ts9Port[1], ts9.get());
        ts9::ts9sim::connect_static(TS9_DRIVE, &ts9Port[2], ts9.get());
        ts9::ts9sim::init_static(Rate, ts9.get());
        break;
      case RpDs1: gx = std::make_unique<GxUnit>(bossds1::plugin); break;
      case RpDistPlus: gx = std::make_unique<GxUnit>(mxrdist::plugin); break;
      case RpMuff: gx = std::make_unique<GxUnit>(muff::plugin); break;
      case RpFuzz: gx = std::make_unique<GxUnit>(hornet::plugin); break;
      case RpTreble: gx = std::make_unique<GxUnit>(rangem::plugin); break;
      case RpScream: gx = std::make_unique<GxUnit>(scream::plugin); break;
      case RpOverdrive: gx = std::make_unique<GxUnit>(overdrive::plugin); break;
      default: break;
    }
  }
  void set(const RigPedal &p) {
    const auto &k = p.knob;
    switch (kind) {
      case RpGate: gate.set(p); break;
      case RpBoost: ts9Port[2] = k[0]; ts9Port[1] = lerp(100, 1000, k[1]); ts9Port[0] = lerp(-20, 4, k[2]); level = 1; break;
      case RpDs1: gx->port[DRIVE] = k[0]; gx->port[TONE] = k[1]; gx->port[LEVEL] = lerp(-20, 12, k[2]); level = 1; break;
      case RpDistPlus: gx->port[DRIVE] = k[0]; gx->port[VOLUME] = k[1]; level = 1; break;
      case RpMuff: gx->port[TONE] = k[0]; gx->port[VOLUME] = k[1]; level = 1; break;
      case RpFuzz: gx->port[FUZZ] = k[0]; gx->port[SUSTAIN] = k[1]; gx->port[VOLUME] = k[2]; level = 1; break;
      case RpTreble: gx->port[BOOST] = k[0]; gx->port[WET_DRY] = 100; level = 1; break;
      case RpScream: gx->port[SCREAM] = k[0]; level = 1; break;
      case RpOverdrive: gx->port[DRIVE] = lerp(1, 20, k[0]); gx->port[WET_DRY] = lerp(20, 100, k[1]); level = 1.f / std::sqrt(gx->port[DRIVE]); break;
      case RpEq:
        eq[0].set(3, 120, 0.7, lerp(-12, 12, k[0]));
        eq[1].set(2, lerp(300, 3000, k[2]), 0.9, lerp(-12, 12, k[1]));
        eq[2].set(4, 4500, 0.7, lerp(-12, 12, k[3]));
        break;
      case RpTight: eq[0].set(1, lerp(60, 600, k[0]), 0.707, 0); eq[1].set(1, lerp(60, 600, k[0]), 0.707, 0); break;
      case RpChorus: case RpFlanger: mod.set(p, kind == RpChorus); break;
      default: break;
    }
  }
  void run(float *b, int n) {
    switch (kind) {
      case RpGate: gate.run(b, n); return;
      case RpBoost: ts9::ts9sim::run_static(uint32_t(n), b, b, ts9.get()); break;
      case RpEq: for (int i = 0; i < n; ++i) b[i] = eq[2].run(eq[1].run(eq[0].run(b[i]))); return;
      case RpTight: for (int i = 0; i < n; ++i) b[i] = eq[1].run(eq[0].run(b[i])); return;
      case RpChorus: case RpFlanger: mod.run(b, n); return;
      default: if (gx) gx->run(b, n); break;
    }
    if (level != 1) for (int i = 0; i < n; ++i) b[i] *= level;
  }
  void clear() { mod.clear(); gate.env = gate.gain = 0; if (gx) gx->clear(); if (ts9) ts9::ts9sim::clear_state_static(ts9.get()); for (auto &q : eq) q.clear(); }
};

// The cabinet: its impulse response (Guitarix's, at 48 kHz) resampled to 44.1 kHz, faded out over its last eighth
// and played as a plain FIR (the longest is 21 ms: about 900 taps).
// A radix-2 complex FFT (in place; inverse unscaled), for turning a cabinet minimum-phase once, off the audio thread.
void fft(std::vector<std::complex<double>> &a, bool inverse) {
  const size_t n = a.size();
  for (size_t i = 1, j = 0; i < n; ++i) {
    size_t bit = n >> 1;
    for (; j & bit; bit >>= 1) j ^= bit;
    j ^= bit;
    if (i < j) std::swap(a[i], a[j]);
  }
  for (size_t len = 2; len <= n; len <<= 1) {
    double ang = 2 * M_PI / double(len) * (inverse ? 1 : -1);
    std::complex<double> wl(std::cos(ang), std::sin(ang));
    for (size_t i = 0; i < n; i += len) {
      std::complex<double> w(1);
      for (size_t k = 0; k < len / 2; ++k) { auto u = a[i + k], v = a[i + k + len / 2] * w; a[i + k] = u + v; a[i + k + len / 2] = u - v; w *= wl; }
    }
  }
}

// A cabinet: Guitarix's impulse at 44.1 kHz, made minimum-phase (the same magnitude, its energy moved to the start)
// and cut to CabTaps, so a direct FIR stays cheap: the tail a 1000-tap cabinet carries is mostly delay.
constexpr int CabTaps = 256;
struct Cabinet {
  alignas(16) float ir[CabTaps];
  std::vector<float> hist;   // the last taps, twice over, so a block reads one straight run
  int pos = 0;
  explicit Cabinet(int cab) {
    const CabDesc *c = Cab[std::clamp(cab, 0, RigCabs - 1)];
    double ratio = double(c->ir_sr) / Rate;
    int len = int(c->ir_count / ratio);
    const size_t N = 8192;
    std::vector<std::complex<double>> x(N);
    for (int i = 0; i < len && size_t(i) < N; ++i) {
      double p = i * ratio;int j = int(p);double f = p - j;
      double a = c->ir_data[std::min(j, c->ir_count - 1)], b = c->ir_data[std::min(j + 1, c->ir_count - 1)];
      x[size_t(i)] = a + (b - a) * f;
    }
    // The real cepstrum of the magnitude, folded onto positive quefrencies, back out: the minimum-phase twin.
    fft(x, false);
    double peak = 0;for (auto &v : x) peak = std::max(peak, std::abs(v));
    for (auto &v : x) v = std::log(std::max(std::abs(v), peak * 1e-5));
    fft(x, true);
    for (auto &v : x) v /= double(N);
    for (size_t i = 1; i < N / 2; ++i) { x[i] *= 2.0; x[N - i] = 0; }
    fft(x, false);
    for (auto &v : x) v = std::exp(v);
    fft(x, true);
    double energy = 0;
    float h[CabTaps];
    for (int i = 0; i < CabTaps; ++i) {
      double v = x[size_t(i)].real() / double(N);
      if (i >= CabTaps - 48) v *= 0.5 * (1 + std::cos(M_PI * (i - (CabTaps - 48)) / 48.0));
      h[i] = float(v);energy += v * v;
    }
    // Every cabinet as loud as a 4x12: their gains differ by 20 dB as shipped.
    float norm = float(0.35 / std::sqrt(std::max(energy, 1e-12)));
    for (int i = 0; i < CabTaps; ++i) ir[i] = h[CabTaps - 1 - i] * norm;   // reversed: the oldest sample meets ir[0]
    hist.assign(size_t(CabTaps) * 2, 0.f);
  }
  void run(const float *in, float *out, int n) {
    for (int i = 0; i < n; ++i) {
      hist[size_t(pos)] = hist[size_t(pos + CabTaps)] = in[i];
      pos = pos + 1 == CabTaps ? 0 : pos + 1;
      const float *xs = hist.data() + pos;
      float a0 = 0, a1 = 0, a2 = 0, a3 = 0, a4 = 0, a5 = 0, a6 = 0, a7 = 0;
      for (int k = 0; k < CabTaps; k += 8) {
        a0 += ir[k] * xs[k];a1 += ir[k + 1] * xs[k + 1];a2 += ir[k + 2] * xs[k + 2];a3 += ir[k + 3] * xs[k + 3];
        a4 += ir[k + 4] * xs[k + 4];a5 += ir[k + 5] * xs[k + 5];a6 += ir[k + 6] * xs[k + 6];a7 += ir[k + 7] * xs[k + 7];
      }
      out[i] = ((a0 + a4) + (a1 + a5)) + ((a2 + a6) + (a3 + a7));
    }
  }
  void clear() { std::fill(hist.begin(), hist.end(), 0.f); }
};
} // namespace

struct RigImpl {
  RigPatch patch;
  bool made = false;
  std::array<std::unique_ptr<PedalUnit>, RigPedals> pedal{};
  std::unique_ptr<GxUnit> amp, stack;
  std::unique_ptr<Cabinet> cab;
  Biquad presence, lowCut[2], highCut[2], dcBlock;
  float ampOut = 1, level = 0.7f, cabMix = 1;
  float dry[256], wet[256];
  // A unit at rest: its input below -100 dB for 30 ms. Some circuit models (the DS-1's above all) fall into an
  // oscillation of their own after a signal, a whistle at -65 dB that the amp then turns into static, and keep it
  // when the input stops. So a unit whose input has gone quiet is faded out over a block and cleared, and sits idle
  // (not run: silent, and the CPU kept) until a signal comes; it starts again from rest, as a pedal never fed.
  struct Rest { int quiet = 0; bool idle = false; };
  std::array<Rest, RigPedals + 2> rest{};   // the pedals, the amp, the tone stack
  static constexpr float RestLevel = 1e-5f;
  static constexpr int RestFrames = 1323;   // 30 ms
  template <class Run, class Clear> void guarded(Rest &r, float *b, int n, Run run, Clear clear) {
    float pk = 0;for (int i = 0; i < n; ++i) pk = std::max(pk, std::fabs(b[i]));
    if (pk >= RestLevel) { r.quiet = 0; r.idle = false; run(b, n); return; }
    if (r.idle) { std::fill(b, b + n, 0.f); return; }
    run(b, n);
    r.quiet += n;
    if (r.quiet >= RestFrames) {   // gone quiet: whatever it still makes faded out, then it rests
      for (int i = 0; i < n; ++i) b[i] *= 1.f - float(i + 1) / float(n);
      clear();r.idle = true;
    }
  }
  void make(const RigPatch &p) {
    for (int k = 0; k < RigPedals; ++k)
      if (!made || !pedal[size_t(k)] || pedal[size_t(k)]->kind != p.pedal[size_t(k)].kind)
        pedal[size_t(k)] = p.pedal[size_t(k)].kind == RpNone ? nullptr : std::make_unique<PedalUnit>(p.pedal[size_t(k)].kind);
    if (!made || p.amp != patch.amp || p.tube != patch.tube) {
      amp.reset();
      if (p.amp == RaTube) amp = std::make_unique<GxUnit>(TubeMake[std::min<int>(p.tube, RigTubes - 1)]);
      else if (p.amp == RaMetalAmp) amp = std::make_unique<GxUnit>(gxmetal_amp::plugin);
      else if (p.amp == RaMetalHead) amp = std::make_unique<GxUnit>(gxmetal_head::plugin);
    }
    if (!made || p.stack != patch.stack || p.amp != patch.amp) stack = p.amp == RaTube ? std::make_unique<GxUnit>(StackMake[std::min<int>(p.stack, RigStacks - 1)]) : nullptr;
    if (!made || p.cab != patch.cab) cab = std::make_unique<Cabinet>(p.cab);
    made = true;
  }
  void knobs(const RigPatch &p) {
    for (int k = 0; k < RigPedals; ++k) if (pedal[size_t(k)]) pedal[size_t(k)]->set(p.pedal[size_t(k)]);
    const auto &a = p.ampKnob;
    if (amp) {
      amp->port[PREGAIN] = lerp(-12, 20, a[RkGain]);
      amp->port[GAIN1] = lerp(-20, 6, a[RkMaster]);
      amp->port[HIGHGAIN] = 1;
      if (p.amp == RaMetalAmp) { amp->port[DRIVE] = lerp(1, 20, a[RkDrive]); amp->port[TONE] = a[RkTreble]; }
      else amp->port[DRIVE] = a[RkDrive];
      if (p.amp == RaMetalHead) amp->port[TONE] = a[RkTreble];
    }
    if (stack) { stack->port[BASS] = a[RkBass]; stack->port[MIDDLE] = a[RkMiddle]; stack->port[TREBLE] = a[RkTreble]; }
    presence.set(4, 3800, 0.7, lerp(-6, 9, a[RkPresence]));
    double lc = 40 * std::pow(10.0, double(p.lowCut)), hc = 3000 * std::pow(14000.0 / 3000.0, double(p.highCut));
    for (auto &f : lowCut) f.set(1, lc, 0.707, 0);
    for (auto &f : highCut) f.set(0, hc, 0.707, 0);
    dcBlock.set(1, 15, 0.707, 0);
    level = p.level;cabMix = p.cabMix;
    patch = p;
  }
  void process(const float *in, float *out, int n) {
    float *b = wet;
    std::memcpy(b, in, sizeof(float) * size_t(n));
    for (int k = 0; k < RigPedals; ++k)
      if (pedal[size_t(k)] && patch.pedal[size_t(k)].on) {
        PedalUnit *u = pedal[size_t(k)].get();
        if (u->kind == RpGate || u->kind == RpEq || u->kind == RpTight || u->kind == RpChorus || u->kind == RpFlanger) u->run(b, n);   // (no circuit model: nothing to ring)
        else guarded(rest[size_t(k)], b, n, [u](float *x, int m) { u->run(x, m); }, [u] { u->clear(); });
      }
    if (amp) guarded(rest[RigPedals], b, n, [this](float *x, int m) { amp->run(x, m); }, [this] { amp->clear(); });
    if (stack) guarded(rest[RigPedals + 1], b, n, [this](float *x, int m) { stack->run(x, m); }, [this] { stack->clear(); });
    for (int i = 0; i < n; ++i) b[i] = presence.run(dcBlock.run(b[i]));
    if (cab && cabMix > 0) {
      cab->run(b, dry, n);
      for (int i = 0; i < n; ++i) b[i] = dry[i] * cabMix + b[i] * (1 - cabMix) * 0.15f;
    }
    float g = level * level * 2.f;
    for (int i = 0; i < n; ++i) {
      float v = highCut[1].run(highCut[0].run(lowCut[1].run(lowCut[0].run(b[i])))) * g;
      out[i] = std::isfinite(v) ? v : 0.f;
    }
  }
};

Rig::Rig() : d(std::make_unique<RigImpl>()) {}
Rig::~Rig() = default;
bool Rig::structural(const RigPatch &p) const {
  if (!d->made) return true;
  for (int k = 0; k < RigPedals; ++k) if (p.pedal[size_t(k)].kind != d->patch.pedal[size_t(k)].kind) return true;
  return p.amp != d->patch.amp || p.tube != d->patch.tube || p.stack != d->patch.stack || p.cab != d->patch.cab;
}
void Rig::set(const RigPatch &p) { if (structural(p)) d->make(p); d->knobs(p); }
void Rig::process(const float *in, float *out, int n) {
  while (n > 0) { int m = std::min(n, 256); d->process(in, out, m); in += m; out += m; n -= m; }
}
void Rig::reset() {
  for (auto &p : d->pedal) if (p) p->clear();
  if (d->amp) d->amp->clear();
  if (d->stack) d->stack->clear();
  if (d->cab) d->cab->clear();
  for (auto *q : {&d->presence, &d->lowCut[0], &d->lowCut[1], &d->highCut[0], &d->highCut[1], &d->dcBlock}) q->clear();
}
float Rig::gateOpen() const {
  for (int k = 0; k < RigPedals; ++k) if (d->pedal[size_t(k)] && d->pedal[size_t(k)]->kind == RpGate) return d->pedal[size_t(k)]->gate.gain;
  return 1;
}

const char *rigPedalName(int k) { return Pedal[std::clamp(k, 0, RigPedalKinds - 1)].name; }
const char *rigPedalShort(int k) { return Pedal[std::clamp(k, 0, RigPedalKinds - 1)].shortName; }
int rigPedalKnobs(int k) { return Pedal[std::clamp(k, 0, RigPedalKinds - 1)].knobs; }
const char *rigPedalKnobName(int k, int n) { return n >= 0 && n < rigPedalKnobs(k) ? Pedal[k].knob[n] : ""; }
uint32_t rigPedalColour(int k) { return Pedal[std::clamp(k, 0, RigPedalKinds - 1)].colour; }
const char *rigAmpName(int k) { static const char *const n[] = {"TUBE AMP", "METAL AMP", "METAL HEAD", "NO AMP"}; return n[std::clamp(k, 0, RigAmpKinds - 1)]; }
const char *rigTubeName(int t) { return TubeName[std::clamp(t, 0, RigTubes - 1)]; }
const char *rigStackName(int s) { return StackName[std::clamp(s, 0, RigStacks - 1)]; }
const char *rigCabName(int c) { return CabName[std::clamp(c, 0, RigCabs - 1)]; }
const char *rigAmpKnobName(int k) { static const char *const n[] = {"GAIN", "DRIVE", "BASS", "MIDDLE", "TREBLE", "PRESENCE", "MASTER"}; return n[std::clamp(k, 0, RigAmpKnobs - 1)]; }
bool operator==(const RigPedal &a, const RigPedal &b) { return a.kind == b.kind && a.on == b.on && a.knob == b.knob; }
bool operator==(const RigPatch &a, const RigPatch &b) {
  return a.pedal == b.pedal && a.amp == b.amp && a.tube == b.tube && a.stack == b.stack && a.cab == b.cab && a.ampKnob == b.ampKnob &&
         a.cabMix == b.cabMix && a.lowCut == b.lowCut && a.highCut == b.highCut && a.level == b.level;
}
} // namespace amalthea

// ------------------------------------------------------------------------------------------------ drawing rigs
namespace amalthea {
namespace {
struct RigRng {
  uint32_t s;
  explicit RigRng(uint32_t seed) : s(seed * 0x9e3779b1u + 0x632be5abu) { if (!s) s = 1; next(); }
  uint32_t next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
  float uni() { return float(next() & 0xffffff) / float(0x1000000); }
  float in(float a, float b) { return a + (b - a) * uni(); }
  bool chance(float p) { return uni() < p; }
  int pick(std::initializer_list<int> v) { return *(v.begin() + next() % v.size()); }
};
// A pedal's knobs for the genre: distortion high, the tone bright.
void knobsFor(RigPedal &p, int role, int style, RigRng &r) {
  bool raw = style == 0 || style == 3 || style == 6;   // HUNGER, ASHEN, VOID: fizz
  switch (p.kind) {
    case RpGate: p.knob = {{r.in(0.25f, 0.55f), r.in(0.15f, 0.45f), 0, 0}}; break;
    case RpBoost: p.knob = {{r.in(0.0f, 0.3f), r.in(0.45f, 0.8f), r.in(0.7f, 1.0f), 0}}; break;   // a clean boost into the amp: it tightens
    case RpDs1: p.knob = {{r.in(raw ? 0.7f : 0.5f, 1.0f), r.in(0.55f, raw ? 0.95f : 0.8f), r.in(0.5f, 0.75f), 0}}; break;
    case RpDistPlus: p.knob = {{r.in(0.6f, 1.0f), r.in(0.4f, 0.7f), 0, 0}}; break;
    case RpMuff: p.knob = {{r.in(0.5f, 0.9f), r.in(0.4f, 0.7f), 0, 0}}; break;
    case RpFuzz: p.knob = {{r.in(0.6f, 1.0f), r.in(0.5f, 1.0f), r.in(0.4f, 0.7f), 0}}; break;
    case RpTreble: p.knob = {{r.in(0.4f, 0.9f), 0, 0, 0}}; break;
    case RpScream: p.knob = {{r.in(0.3f, 0.8f), 0, 0, 0}}; break;
    case RpOverdrive: p.knob = {{r.in(0.2f, 0.6f), r.in(0.5f, 1.0f), 0, 0}}; break;
    case RpEq: p.knob = {{r.in(0.25f, 0.5f), r.in(role == RrBass ? 0.5f : 0.35f, 0.7f), r.in(0.3f, 0.7f), r.in(0.5f, 0.85f)}}; break;
    case RpTight: p.knob = {{r.in(0.2f, 0.5f), 0, 0, 0}}; break;
    case RpChorus: p.knob = {{r.in(0.1f, 0.5f), r.in(0.35f, 0.8f), r.in(0.4f, 0.8f), 0}}; break;
    case RpFlanger: p.knob = {{r.in(0.05f, 0.35f), r.in(0.4f, 0.9f), r.in(0.3f, 0.75f), r.in(0.35f, 0.7f)}}; break;
    default: break;
  }
}
} // namespace

void rigDrawPedal(RigPedal &p, int role, int style, uint32_t seed) { RigRng r(seed); knobsFor(p, role, style, r); }

RigPatch rigDraw(int role, int style, uint32_t seed) {
  RigRng r(seed);
  RigPatch p;
  int n = 0;
  auto add = [&](int kind) { if (n < RigPedals) { p.pedal[size_t(n)].kind = uint8_t(kind); p.pedal[size_t(n)].on = true; knobsFor(p.pedal[size_t(n)], role, style, r); ++n; } };
  const bool postMetal = style >= 15 && style <= 18, postPunk = style >= 19 && style <= 22;   // (TIDE .. FRACTURE, GREY .. SPLINTER)
  if (role == RrSynth) {
    p.amp = RaNone;p.cabMix = 0;p.lowCut = r.in(0.0f, 0.2f);p.highCut = r.in(0.7f, 1.0f);p.level = 0.7f;
    const bool machine = style == 9 || style == 10 || style == 11;
    if (r.chance(machine || style == 6 ? 0.5f : style == 13 ? 0.35f : postPunk ? 0.1f : 0.25f)) add(r.pick({RpDs1, RpFuzz, RpMuff}));   // (industrial, psychedelic, space: dirtier)
    if (postPunk && r.chance(0.45f)) add(r.chance(0.6f) ? RpChorus : RpFlanger);   // (cold wave's chorused synths)
    if (r.chance(0.3f)) add(RpEq);
    return p;
  }
  if (role == RrBass) {
    p.amp = RaTube;p.tube = uint8_t(r.pick({0, 14, 10, 2}));p.stack = uint8_t(r.pick({16, 16, 17, 1, 18}));p.cab = uint8_t(r.pick({3, 12, 4, 7}));
    p.ampKnob = {{r.in(0.35f, 0.6f), r.in(0.3f, 0.6f), r.in(0.55f, 0.8f), r.in(0.4f, 0.7f), r.in(0.4f, 0.7f), r.in(0.3f, 0.6f), 0.55f}};
    if (style == 5 || style == 8 || style == 14) { if (r.chance(0.6f)) add(r.pick({RpMuff, RpFuzz})); }   // sludge, doom: a fuzzed bass
    else if (style == 9 || style == 10 || style == 11) { add(RpTight); if (r.chance(0.5f)) add(RpDs1); }        // industrial: tight and gritty
    else if (style == 12 || style == 13) { if (r.chance(0.4f)) add(RpOverdrive); }                               // krautrock: round
    else if (postMetal) { if (r.chance(0.6f)) add(r.pick({RpMuff, RpFuzz, RpDs1})); }                              // post-metal: a wall of fuzz
    else if (postPunk) { if (r.chance(0.35f)) add(RpChorus); else if (r.chance(0.3f)) add(RpOverdrive); }         // post-punk: up high, chorused
    else if (r.chance(0.5f)) add(RpOverdrive);
    if (r.chance(0.3f)) add(RpEq);
    p.lowCut = r.in(0.0f, 0.15f);p.highCut = r.in(0.25f, 0.55f);p.cabMix = 1;p.level = 0.7f;
    return p;
  }
  // Guitars: a gate first (black metal stops dead), then the drive, then the amp.
  const bool machine = style == 9 || style == 10 || style == 11, kraut = style == 12 || style == 13;
  if (r.chance(style == 1 || style == 4 || machine ? 0.95f : style == 5 || style == 8 || style == 14 ? 0.3f : kraut || postPunk ? 0.05f : postMetal ? 0.5f : 0.6f)) add(RpGate);
  switch (style) {
    case 0:   // HUNGER: a DS-1 into a small amp, buzzing
      if (r.chance(0.2f)) add(RpTight);
      add(r.chance(0.65f) ? RpDs1 : r.chance(0.5f) ? RpDistPlus : RpFuzz);
      break;
    case 1:   // FROST: a boost into a high-gain amp
      add(r.chance(0.8f) ? RpBoost : RpTight);
      if (r.chance(0.3f)) add(RpDs1);
      break;
    case 2:   // NIGHTSIDE: boost or DS-1 into a big amp
      add(r.chance(0.5f) ? RpBoost : RpDs1);
      if (r.chance(0.25f)) add(RpEq);
      break;
    case 3:   // ASHEN: fuzz or DS-1, a cheap amp, fizz
      add(r.chance(0.45f) ? RpFuzz : r.chance(0.6f) ? RpDs1 : RpMuff);
      if (r.chance(0.3f)) add(RpScream);
      break;
    case 5:   // MIRE: a muff or fuzz, an overdrive into it now and then
      if (r.chance(0.35f)) add(RpOverdrive);
      add(r.chance(0.55f) ? RpMuff : RpFuzz);
      break;
    case 6:   // VOID: fuzz or DS-1, a scream on top now and then
      add(r.chance(0.4f) ? RpFuzz : r.chance(0.6f) ? RpDs1 : RpMuff);
      if (r.chance(0.35f)) add(RpScream);
      break;
    case 7:   // MIST: a boost or DS-1, smoothed by an EQ
      add(r.chance(0.5f) ? RpBoost : RpDs1);
      if (r.chance(0.5f)) add(RpEq);
      break;
    case 8:   // FUNERAL: a muff, an overdrive into it
      add(RpOverdrive);
      add(r.chance(0.7f) ? RpMuff : RpFuzz);
      break;
    case 9: case 10: case 11:   // FOUNDRY, PISTON, RUST: tight, a boost into a metal head (RUST: grit first)
      add(RpTight);
      if (style == 11 && r.chance(0.5f)) add(RpDs1);
      if (r.chance(0.6f)) add(RpBoost);
      break;
    case 12:   // MOTOR: nearly clean, an overdrive at most, an EQ
      if (r.chance(0.5f)) add(RpOverdrive);
      if (r.chance(0.4f)) add(RpEq);
      break;
    case 13:   // ORBIT: fuzz or a muff into a warm amp
      add(r.chance(0.6f) ? RpFuzz : RpMuff);
      if (r.chance(0.3f)) add(RpTreble);
      break;
    case 14:   // PYRE: an overdrive into a big amp, a muff now and then
      add(RpOverdrive);
      if (r.chance(0.4f)) add(RpMuff);
      break;
    case 15: case 16: case 18:   // TIDE, MONOLITH, FRACTURE: a muff or a fuzz into a big amp, an overdrive pushing it
      if (role == RrLead) { if (r.chance(0.45f)) add(RpChorus); if (r.chance(0.3f)) add(RpOverdrive); break; }   // (the clean second guitar)
      if (r.chance(0.4f)) add(RpOverdrive);
      add(style == 18 ? (r.chance(0.6f) ? RpBoost : RpDs1) : r.chance(0.55f) ? RpMuff : RpFuzz);
      if (r.chance(0.25f)) add(RpEq);
      break;
    case 17:   // PRISM: tight and articulate (the groups must speak): a boost or a DS-1 into a high-gain amp
      add(r.chance(0.6f) ? RpBoost : RpDs1);
      if (r.chance(0.4f)) add(RpTight);
      break;
    case 19: case 20: case 21: case 22:   // GREY, CRYPT, STATIC, SPLINTER: nearly clean, chorused or flanged
      if (style == 22 ? r.chance(0.5f) : r.chance(0.3f)) add(style == 22 ? RpDistPlus : RpOverdrive);
      if (style != 22 || r.chance(0.4f)) add(style == 20 ? (r.chance(0.6f) ? RpFlanger : RpChorus) : r.chance(0.75f) ? RpChorus : RpFlanger);
      if (r.chance(0.35f)) add(RpEq);
      break;
    default:   // MARCH: tight and mid-heavy
      add(r.chance(0.6f) ? RpBoost : RpTight);
      if (r.chance(0.3f)) add(RpEq);
      break;
  }
  if (role == RrLead && r.chance(0.3f)) add(RpTreble);
  // The amp: a high-gain voicing, now and then the METAL AMP or METAL HEAD.
  int a = r.next() % 10;
  p.amp = uint8_t(a < 7 ? RaTube : a < 9 ? RaMetalAmp : RaMetalHead);
  if (machine && r.chance(0.6f)) p.amp = r.chance(0.5f) ? RaMetalHead : RaMetalAmp;
  if (kraut || postPunk) p.amp = RaTube;
  p.tube = uint8_t(r.pick({0, 0, 6, 10, 14, 2, 9}));
  bool cheap = style == 0 || style == 3;
  p.stack = uint8_t(cheap ? r.pick({13, 15, 4, 21, 18, 0}) : style == 4 ? r.pick({4, 13, 10, 26, 9}) : r.pick({13, 10, 9, 26, 19, 4, 5}));
  p.cab = uint8_t(cheap ? r.pick({2, 4, 1, 17, 0, 8}) : r.pick({0, 0, 5, 13, 8, 1}));
  const bool fat = style == 5 || style == 8 || style == 14;   // sludge, doom: thick and dark
  float gain = cheap ? r.in(0.45f, 0.75f) : fat ? r.in(0.55f, 0.85f) : style == 12 ? r.in(0.15f, 0.4f) : style == 13 ? r.in(0.35f, 0.6f)
             : postPunk ? r.in(0.08f, 0.3f) : postMetal && role == RrLead ? r.in(0.15f, 0.4f) : r.in(0.6f, 0.9f);
  float mid = style == 4 || fat || kraut ? r.in(0.5f, 0.8f) : style == 0 ? r.in(0.4f, 0.75f) : machine ? r.in(0.15f, 0.4f) : r.in(0.2f, 0.55f);
  p.ampKnob = {{gain, r.in(0.5f, 0.9f), r.in(0.25f, 0.55f), mid, r.in(0.6f, 0.95f), r.in(0.5f, 0.9f), 0.55f}};
  // Thin and fizzy: the low end cut high, the top let through (the 4-track records cut both).
  p.lowCut = cheap ? r.in(0.45f, 0.75f) : r.in(0.3f, 0.55f);
  p.highCut = cheap ? (r.chance(0.5f) ? r.in(0.75f, 1.0f) : r.in(0.35f, 0.55f)) : r.in(0.5f, 0.75f);
  p.cabMix = cheap && r.chance(0.2f) ? r.in(0.6f, 0.85f) : 1.f;
  if (fat) { p.lowCut = r.in(0.05f, 0.25f); p.highCut = r.in(0.3f, 0.55f); p.cab = uint8_t(r.pick({0, 5, 13})); }
  if (style == 7) p.highCut = r.in(0.4f, 0.65f);   // MIST: smooth
  if (kraut) { p.lowCut = r.in(0.15f, 0.35f); p.highCut = r.in(0.55f, 0.85f); }
  if (postPunk) { p.stack = uint8_t(r.pick({2, 8, 12, 23, 22})); p.cab = uint8_t(r.pick({6, 9, 1, 10})); p.lowCut = r.in(0.3f, 0.55f); p.highCut = r.in(0.6f, 0.9f); p.ampKnob[RkMiddle] = r.in(0.35f, 0.65f); }
  if (postMetal && style != 17) { p.cab = uint8_t(r.pick({0, 5, 13})); p.lowCut = r.in(0.1f, 0.3f); p.highCut = r.in(0.4f, 0.65f); }
  if (role == RrLead) { p.lowCut *= 0.7f; p.ampKnob[RkMiddle] = std::min(1.f, p.ampKnob[RkMiddle] + 0.2f); }
  p.level = 0.7f;
  return p;
}

void rigVary(RigPatch &p, int role, uint32_t seed) {
  RigRng r(seed);
  auto nudge = [&](float &v, float amount) { v = std::clamp(v + r.in(-amount, amount), 0.f, 1.f); };
  for (auto &pd : p.pedal) {
    if (pd.kind == RpNone) continue;
    for (int k = 0; k < rigPedalKnobs(pd.kind); ++k) nudge(pd.knob[size_t(k)], 0.2f);
    if (pd.kind != RpGate && r.chance(0.12f)) pd.on = !pd.on;
  }
  for (auto &k : p.ampKnob) nudge(k, 0.15f);
  nudge(p.lowCut, 0.1f);nudge(p.highCut, 0.12f);
  if (role != RrSynth && r.chance(0.2f)) p.cab = uint8_t(r.next() % RigCabs);
}
} // namespace amalthea
