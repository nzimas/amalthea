#pragma once
// SPDX-License-Identifier: GPL-3.0-only
// Yamaha's FS1R (1998): eight voiced and eight unvoiced operators a note, 88 algorithms, formant sequences, a filter a note. Transcribed from
// FSVR (https://github.com/Bronislavus/FSVR, GPL-3, commit 29432ede), effects left out. FSVR has the instrument's own processor from its
// program (v1.20): notes, levels, envelopes' settings, LFOs, sequences, controllers. Its two sound chips FSVR models from recordings of one
// instrument: those are measurements, not the chips' own programs (docs/FS1R.md says which is which).
//
// Synth<Exact> works as FSVR does, in double precision by its tables, and is held against it sample for sample (~/tools/fs1r_re). Synth<Fast>
// is what VAULT plays: the same code, sixteen frames at a time, four at once, with polynomials for the tables. `sheet` puts right what
// Yamaha's manual and algorithm sheet say otherwise than FSVR (docs/FS1R.md); without it, FSVR to the letter.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
namespace amalthea::fs1r {
#include "vault_fs1r_tables.inc"
constexpr int Rate = 48000, Block = 16, Pad = Block + 4;
constexpr double Pi = 3.14159265358979323846, CpuHz = 28000000., TickHz = CpuHz / 16. / 9099.;   // the processor's round: 192.3 a second
// ---- measured by FSVR (its chips/cal.h, where each has its recording)
constexpr double FmIndex = 3.369, LevelDb = 0.376287, EgLevelDb = 1.5, CarrierDb = 1.5, Feedback = .53, EgAttackK = .0625, EgOvershoot = 3.9, EgAttackFloor = -54.5, EgHoldFrac = .5, EgHoldLag = .0081,
  FegSemis = 48, FegTraverse = 24, FltRateK = 42.9, FltFlatS = .78, FltDepthBytes = 110, FormLevel = .52, FrmtBwHz0 = 3.1, FrmtBwDb = 8, FrmtWlMax = 2, NoiseLevelDb = 31.5, CutHz0 = 17.4, CutOct = 1. / 12, ResoQ0 = 1, ResoPerOct = 32, LadderK = 3.65,
  Lfo2K = 3000. / 192.3, OutGain = .14992, LevelSlewMs = 1.6, DampMs = 1, ChanClip = 1.1919, FltLoss = .8681;
constexpr double PmsFrac[8] = {0, .038, .076, .125, .212, .365, .620, 1};
constexpr int NoiseReg[16] = {0, 5, 10, 15, 20, 25, 30, 36, 41, 46, 51, 56, 61, 67, 72, 77};
constexpr double NoiseA1[16] = {.0030, .0030, .0066, .0095, .0154, .0236, .0272, .0348, .0353, .0399, .0479, .0520, .0571, .0566, .0615, .0605}, NoiseA2[16] = {.0707, .0707, .0803, .0973, .1058, .1136, .1357, .1610, .2027, .2407, .2849, .3724, .4526, .6899, .8797, .9725},
  NoiseG[16] = {-27.8, -8.2, -10.4, -11.7, -14.1, -16.4, -17.7, -19.7, -20.8, -22.5, -24.6, -26.7, -29.0, -31.9, -34.4, -35.3}, NoiseSkReg[3] = {25, 51, 77}, NoiseSkM1[3] = {1.200, 1.315, 1.400}, NoiseSkM2[3] = {1.285, 1.135, .966}, NoiseSkDg[3] = {-.84, -.64, .24};
constexpr int UresReg[5] = {10, 25, 46, 67, 87};
constexpr double UresDc[5][4] = {{.60, 1.18, 1.40, 1.50}, {.37, .86, 1.20, 1.42}, {.31, .55, 1.07, 1.57}, {.34, .58, 1.26, 2.38}, {.33, .65, 1.09, 2.37}}, UresNoise[5][4] = {{0, -4.9, -13.2, -23.4}, {0, -2.1, -9.5, -19.1}, {0, -1.0, -4.9, -11.3}, {0, 0, -.2, -.9}, {0, -.3, -.1, .5}};
// ---- the processor's arithmetic
inline int clampi(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
inline int eb86(int v) { return std::min(255, (((v & 0xff) << 1) * 0xa5) >> 7); }
inline int eb70(int v) { return (((v & 0xff) << 1) * 0xa5) >> 8; }
inline int egrate(int t) { return ((99 - clampi(t, 0, 99)) * 0xa4) >> 8; }
inline int keygroup(int n) { return std::max(0, (KEYFACT[clampi(n, 0, 127)] >> 2) - 3); }
inline int keytrack(int ns, int pm) { const int k = eb70(ns); return k ? ((k + 1) * pm) / 128 : 0; }
inline int fvsTerm(int b, int vel) { b &= 15; const int m = b & 8 ? FVSTAB[1 + (b & 7)] : FVSTAB[7 - (b & 7)]; int v = (vel - 64) * m; if (!(b & 8)) v = -v; return v >> 3; }
inline int velAtt(int b, int vel) { b &= 15; int s, t; if (b & 8) { s = (b & 7) + 1; t = VELW[vel]; } else { s = 7 - (b & 7); t = VELW[127 - vel]; } return std::min(255, (15 - 2 * s) + ((s * 32 * t) >> 8)); }
inline int egRateScale(int tscale, int c0) {
  static constexpr int8_t off[37] = {-13, -13, -13, -13, -13, -12, -12, -10, -10, -8, -8, -5, -5, -4, -4, -2, -2, -2, -1, 1, 2, 2, 2, 4, 4, 5, 5, 8, 8, 10, 10, 12, 12, 13, 13, 13, 13};
  const int x = (tscale & 7) * off[clampi(c0 - 77, 0, 36)]; return x < 0 ? -((-x) >> 3) : x >> 3;
}
inline int ctrlBias(int v) { return v + (v > 0 ? 1 : 0); }
inline int scaleOffset(int v, int d) { return clampi((ctrlBias(v) * ctrlBias(d) * 2) >> 6, -128, 127); }
inline int scalePart(int v, int d, int base) { return clampi(base + ((ctrlBias(v) * ctrlBias(d) * 2) >> 7), 0, 127); }
inline double db2lin(double db) { return db <= -150 ? 0. : std::pow(10., db / 20.); }
inline double rateSecs(int q) { q = clampi(q, 0, 63); return std::pow(2., 26 - (q >> 2)) / (4 + (q & 3)) / Rate; }
inline double amAtt(int am, int ams) { static constexpr int w[8] = {0, 1, 2, 4, 5, 6, 7, 8}; return std::min(am, 127) * LevelDb * w[ams & 7] / 8.; }

struct NoiseBand { double a1, a2, gdb; };
inline NoiseBand noiseBand(int reg, int skirt) {
  reg = clampi(reg, 0, 77); int i = 0; while (i < 14 && NoiseReg[i + 1] <= reg) i++; const double f = double(reg - NoiseReg[i]) / (NoiseReg[i + 1] - NoiseReg[i]);
  NoiseBand b = {NoiseA1[i] + (NoiseA1[i + 1] - NoiseA1[i]) * f, NoiseA2[i] + (NoiseA2[i + 1] - NoiseA2[i]) * f, NoiseG[i] + (NoiseG[i + 1] - NoiseG[i]) * f};
  if (skirt > 0) {
    const double r = std::clamp(double(reg), NoiseSkReg[0], NoiseSkReg[2]); const int k = r < NoiseSkReg[1] ? 0 : 1; const double g = (r - NoiseSkReg[k]) / (NoiseSkReg[k + 1] - NoiseSkReg[k]);
    const double m1 = NoiseSkM1[k] + (NoiseSkM1[k + 1] - NoiseSkM1[k]) * g, m2 = NoiseSkM2[k] + (NoiseSkM2[k + 1] - NoiseSkM2[k]) * g, dg = NoiseSkDg[k] + (NoiseSkDg[k + 1] - NoiseSkDg[k]) * g;
    b.a1 = std::min(1., b.a1 * std::pow(m1, skirt)); b.a2 = std::min(1., b.a2 * std::pow(m2, skirt)); b.gdb += dg * skirt;
  }
  return b;
}
inline double noiseBandVar(double a1, double a2) {
  const double p1 = 1 - a1, p2 = 1 - a2; if (std::abs(p1 - p2) < 1e-6) { const double q = 1 - p1 * p1; return a1 * a1 * a1 * a1 * (1 + p1 * p1) / (q * q * q); }
  const double s = p1 * p1 / (1 - p1 * p1) + p2 * p2 / (1 - p2 * p2) - 2 * p1 * p2 / (1 - p1 * p2); return a1 * a1 * a2 * a2 / ((p1 - p2) * (p1 - p2)) * s;
}
inline void ures(int reg, int res, double &dc, double &noise) {
  if ((res & 7) < 4) { dc = 0; noise = 1; return; } const double r = std::clamp(double(reg), double(UresReg[0]), double(UresReg[4])); int i = 0; while (i < 3 && UresReg[i + 1] <= r) i++;
  const double f = (r - UresReg[i]) / (UresReg[i + 1] - UresReg[i]); const int k = (res & 7) - 4; dc = UresDc[i][k] + (UresDc[i + 1][k] - UresDc[i][k]) * f; noise = std::pow(10., (UresNoise[i][k] + (UresNoise[i + 1][k] - UresNoise[i][k]) * f) / 20.);
}

// ---- a sound's numbers, as the instrument keeps them
struct OpV { int keysync, transpose, coarse, fine, notescale, bwbias, form, fixed, skirt, fseqtrk, bw, detune, fegInit, fegAtt, fegAttT, fegDecT, L[4], T[4], hold, tscale, level, bp, ld, rd, lc, rc, fbias, pms, fmsb, amsb, ams, fms, egbias; };
struct OpU { int transpose, mode, coarse, fine, notescale, bw, bwbias, res, skirt, fegInit, fegAtt, fegAttT, fegDecT, level, lks, L[4], T[4], hold, tscale, fbias, fmsb, amsb, ams, fms, egbias; };
struct Voice {
  uint8_t raw[608] = {};
  int lfo1wave, lfo1speed, lfo1delay, lfo1sync, pmd, amd, fmd, lfo2wave, lfo2speed, lfo2phase, lfo2sync, fltType, fltReso, fltResoVel, fltCut, fltEgVel, fltLfo1, fltLfo2, fltKsDepth, fltKsPoint, fltInGain, fegDepth, fltL[4], fltT[4], fltAtkVel, fltTscale, noteshift, pegL[5], pegT[4], pegVel, pegRange, pegTscale, fseqV, fseqU, alg, corr[8], fb;
  OpV v[8]; OpU u[8];
  void decode() {
    const uint8_t *b = raw; lfo1wave = std::min<int>(b[0x10], 5); lfo1speed = b[0x11]; lfo1delay = b[0x12]; lfo1sync = b[0x13] & 1; pmd = b[0x15]; amd = b[0x16]; fmd = b[0x17]; lfo2wave = std::min<int>(b[0x18], 5); lfo2speed = b[0x19]; lfo2phase = b[0x1c] & 3; lfo2sync = b[0x1d] & 1;
    fltType = std::min<int>(b[0x54], 5); fltReso = (b[0x55] & 0x7f) - 16; fltResoVel = (b[0x56] & 15) - 7; fltCut = b[0x57]; fltEgVel = (b[0x58] & 15) - 7; fltLfo1 = b[0x59]; fltLfo2 = b[0x5a]; fltKsDepth = b[0x5b] - 64; fltKsPoint = b[0x5c]; fltInGain = (b[0x5d] & 31) - 12; fegDepth = b[0x64] - 64;
    fltL[0] = b[0x66]; fltL[1] = b[0x67]; fltL[2] = b[0x68]; fltL[3] = b[0x65]; for (int i = 0; i < 4; i++) fltT[i] = b[0x69 + i]; fltAtkVel = b[0x6e] >> 3 & 7; fltTscale = b[0x6e] & 7; noteshift = (b[0x1e] & 63) - 24;
    pegL[0] = b[0x1f]; pegL[1] = b[0x20]; pegL[2] = b[0x21]; pegL[4] = b[0x22]; pegL[3] = b[0x3e]; for (int i = 0; i < 4; i++) pegT[i] = b[0x23 + i]; pegVel = b[0x27] & 7; pegRange = b[0x3b] & 3; pegTscale = b[0x3c] & 7;
    fseqV = (b[0x28] & 1) << 7 | (b[0x29] & 0x7f); fseqU = (b[0x2a] & 1) << 7 | (b[0x2b] & 0x7f); alg = std::min<int>(b[0x2c], 87); for (int i = 0; i < 8; i++) corr[i] = b[0x2d + i] & 15; fb = b[0x3d] & 7;
    for (int o = 0; o < 8; o++) {
      const uint8_t *p = b + 112 + o * 62; OpV &a = v[o]; a.keysync = p[0] >> 6 & 1; a.transpose = (p[0] & 63) - 24; a.coarse = p[1] & 31; a.fine = p[2]; a.notescale = p[3]; a.bwbias = p[4] >> 3 & 15; a.form = p[4] & 7; a.fixed = p[5] >> 6 & 1; a.skirt = p[5] >> 3 & 7; a.fseqtrk = p[5] & 7; a.bw = p[6]; a.detune = p[7];
      a.fegInit = p[8] - 50; a.fegAtt = p[9] - 50; a.fegAttT = p[10]; a.fegDecT = p[11]; for (int i = 0; i < 4; i++) { a.L[i] = p[12 + i]; a.T[i] = p[16 + i]; } a.hold = p[20]; a.tscale = p[21] & 7; a.level = p[22]; a.bp = p[23]; a.ld = p[24]; a.rd = p[25]; a.lc = p[26] & 3; a.rc = p[27] & 3;
      a.fbias = p[31] >> 3 & 15; a.pms = p[31] & 7; a.fms = p[32] >> 4 & 7; a.fmsb = p[32] & 15; a.ams = p[33] >> 4 & 7; a.amsb = p[33] & 15; a.egbias = (p[34] & 15) - 7;
      const uint8_t *q = p + 35; OpU &c = u[o]; c.transpose = (q[0] & 63) - 24; c.mode = q[1] >> 5 & 3; c.coarse = q[1] & 31; c.fine = q[2]; c.notescale = q[3]; c.bw = q[4]; c.bwbias = q[5] & 15; c.res = q[6] >> 3 & 7; c.skirt = q[6] & 7; c.fegInit = q[7] - 50; c.fegAtt = q[8] - 50; c.fegAttT = q[9]; c.fegDecT = q[10];
      c.level = q[11]; c.lks = (q[12] & 15) - 7; for (int i = 0; i < 4; i++) { c.L[i] = q[13 + i]; c.T[i] = q[17 + i]; } c.hold = q[21]; c.tscale = q[22] & 7; c.fbias = q[23] & 15; c.fms = q[24] >> 4 & 7; c.fmsb = q[24] & 15; c.ams = q[25] >> 4 & 7; c.amsb = q[25] & 15; c.egbias = (q[26] & 15) - 7;
    }
  }
};
struct Fseq {   // a formant sequence: 128, 256, 384 or 512 frames of fifty bytes (pitch, eight voiced and eight unvoiced frequencies and levels)
  int frames = 0, speedAdj = 64, noteAssign = 60, tuning = 63, endStep = 0, loopStart = 0, loopEnd = 0; const uint8_t *frame = nullptr;
  Fseq() = default;
  Fseq(const uint8_t *h, int room) { speedAdj = h[0x15] & 0x7f; noteAssign = h[0x18] & 0x7f; tuning = h[0x19] & 0x7f; frames = std::min(room, 128 * ((h[0x1b] & 3) + 1)); endStep = std::min(frames - 1, h[0x1e] << 7 | h[0x1f]); loopStart = h[0x10] << 7 | h[0x11]; loopEnd = h[0x12] << 7 | h[0x13]; frame = h + 32; }
};

// ---- the envelopes
struct Eg {   // an operator's loudness, in dB: a hold, three segments, and the release
  int stage = 5, L[4] = {}, R[4] = {}, rs = 0; double cur = -200, target = -200, rate = 0, holdLeft = 0; bool rising = false;
  static double levelDb(int a) { return a >= 63 ? -200. : -EgLevelDb * a; }
  static double holdFor(int h) { int hr = egrate(h); if (hr < 0x3f) hr = std::min(hr + 4, 0x3e); return hr < 0x3f ? (rateSecs(hr) * EgHoldFrac + EgHoldLag) * Rate : 0; }
  void start(const int *lv, const int *rt, int h, int scale) { for (int i = 0; i < 4; i++) { L[i] = lv[i]; R[i] = rt[i]; } rs = scale; cur = levelDb(L[3]); stage = 0; holdLeft = holdFor(h); if (holdLeft < 1) next(1); }
  void next(int s) {
    stage = s; if (s > 4) { target = -200; return; } target = levelDb(L[s - 1]); const double secs = rateSecs(R[s - 1] + rs); rising = target > cur; if (rising && cur < EgAttackFloor) cur = std::min(target, EgAttackFloor);
    rate = rising ? 1. - std::exp(-1. / (secs * EgAttackK * Rate + 1)) : 96. / (secs * Rate + 1);
  }
  void release() { if (stage < 4) next(4); }
  double tick() {
    if (stage == 0) { if (--holdLeft <= 0) next(1); return cur; } if (stage > 4) return cur;
    if (rising) { cur += (EgOvershoot - cur) * rate; if (cur >= target) { cur = target; if (stage < 3) next(stage + 1); else if (stage == 4) stage = 5; } } else { cur -= rate; if (cur <= target) { cur = target; if (stage < 3) next(stage + 1); else if (stage == 4) stage = 5; } }
    return cur;
  }
  bool still(int n) const { return stage > 4 || (stage == 0 && holdLeft > n + 1) || (stage == 3 && cur == target); }
  template<class R> bool run(R *db, int n) {   // n of them; true: all the same
    if (still(n)) { if (!stage) holdLeft -= n; db[0] = R(cur); return true; }
    if (stage && !rising && cur - rate * (n + 1) > target) { double c = cur; for (int i = 0; i < n; ++i) { c -= rate; db[i] = R(c); } cur = c; return false; }
    for (int i = 0; i < n; ++i) db[i] = R(tick()); return false;
  }
  bool done() const { return stage == 5 || (stage == 4 && cur <= -120); }
};
struct FreqEg {   // an operator's pitch: from one offset to another and back to none, in straight lines
  double cur = 0, target = 0, katt = 0, kdec = 0, wait = 0; int stage = 2;
  static double semis(int v) { return (FEGLVL[clampi(v + 50, 0, 100)] - 128) * FegSemis / 128.; }
  void start(int init, int att, int attT, int decT, double hold) { cur = semis(init); target = semis(att); stage = init == 0 && att == 0 ? 2 : 0; katt = FegTraverse / (rateSecs(egrate(attT)) * Rate); kdec = FegTraverse / (rateSecs(egrate(decT)) * Rate); wait = hold; }
  double tick(double n = 1) {
    if (wait > 0) { wait -= n; return cur; }
    if (stage == 0) { const double d = target - cur; if (std::fabs(d) <= katt * n) { cur = target; stage = 1; } else cur += d < 0 ? -katt * n : katt * n; }
    else if (stage == 1) { if (std::fabs(cur) <= kdec * n) { cur = 0; stage = 2; } else cur += cur < 0 ? kdec * n : -kdec * n; }
    return cur;
  }
  double through(int n) { const double was = cur; return (was + tick(n)) * .5; }   // where it is on the way through n frames
};
struct StepEg {   // the filter's, a step each round of the processor
  double cur = 0, target = 0, aim = 0, k = 1, L[4] = {}; int stage = 9, hold = 0, R[4] = {};
  void start(const double *lv, const int *rt) { for (int i = 0; i < 4; i++) { L[i] = lv[i]; R[i] = rt[i]; } cur = L[3]; go(0); }
  void go(int s) { stage = s; target = L[s]; hold = 0; const double swing = target - cur; if (swing == 0) { hold = int(FltFlatS * TickHz); return; } aim = std::clamp(target + swing / 2, -511., 511.); k = FltRateK * std::pow(2., -FEGRATE[clampi(R[s], 0, 99)] / 15.5); }
  void done() { if (stage < 2) go(stage + 1); else stage = 9; }
  void release() { go(3); }
  void tick() { if (stage > 3) return; if (hold) { if (--hold == 0) done(); return; } const double was = cur; cur += (aim - cur) * k; if ((target - was) * (target - cur) <= 0) { cur = target; done(); } }
};

// ---- the filter: a ladder of four for the low passes, two poles for the rest
struct Filter {
  double G = 0, k = 0, z[4] = {}, a1 = 1, a2 = 0, a3 = 0, sk = 1, ic1 = 0, ic2 = 0; int type = 0, was = -1; double hz = -1; int reso = -999;
  void setup(int t, double f, int r) {
    type = t; if (t == was && f == hz && r == reso) return; was = t; hz = f; reso = r; const double g = std::tan(Pi * std::min(f, Rate * .45) / Rate), raw = clampi(r + 16, 0, 116);
    if (t <= 2) { G = g / (1. + g); const double a = 1. - std::pow(2., -raw / 16.); k = LadderK * a * a * a; } else { sk = 1. / std::max(.5, ResoQ0 * std::pow(2., raw / ResoPerOct)); a1 = 1. / (1. + g * (g + sk)); a2 = g * a1; a3 = g * a2; }
  }
  void clear() { z[0] = z[1] = z[2] = z[3] = ic1 = ic2 = 0; }
  template<class R> void run(R *x, double gain, int n) {
    if (type <= 2) {
      const int tap = 3 - type; const double up = (1. + k), h = 1. - G, G4 = G * G * G * G, div = 1. / (1. + k * G4); double z0 = z[0], z1 = z[1], z2 = z[2], z3 = z[3];
      for (int i = 0; i < n; ++i) {
        const double in = double(x[i]) * gain * up, S = ((h * z0 * G + h * z1) * G + h * z2) * G + h * z3, y4 = (G4 * in + S) * div; double u = in - k * y4, out[4];
        double v = (u - z0) * G; u = v + z0; z0 = u + v; out[0] = u; v = (u - z1) * G; u = v + z1; z1 = u + v; out[1] = u; v = (u - z2) * G; u = v + z2; z2 = u + v; out[2] = u; v = (u - z3) * G; u = v + z3; z3 = u + v; out[3] = u; x[i] = R(out[tap]);
      }
      z[0] = z0; z[1] = z1; z[2] = z2; z[3] = z3; return;
    }
    for (int i = 0; i < n; ++i) { const double in = double(x[i]) * gain, v3 = in - ic2, v1 = a1 * ic1 + a2 * v3, v2 = ic2 + a2 * ic1 + a3 * v3; ic1 = 2 * v1 - ic1; ic2 = 2 * v2 - ic2; const double hp = in - sk * v1 - v2; x[i] = R(type == 3 ? hp : type == 4 ? v1 : v2 + hp); }
  }
};

// ---- the operators' state
struct Grain { double w = 1, c = 0, fc = 0; bool on = false; };
struct OpState {
  double phase = 0, fphase = 0; Grain g[2]; int nextGen = 0, halfCount = 0; Eg eg, ueg; FreqEg feg, ufeg;
  double nphase = 0, lp0 = 0, lp1 = 0, uprev = 0; uint32_t rng = 0x12345678;
  double att = 0, attS = 0, fop = 0, fw = 0, wl7 = 1, uatt = 0, nf = 0, na = 1, na2 = 1, nscale = 0, nres = 0; int ratio = 0, bandKey = -1, bw = -1; double bwHz = 1; double heardDb = 1e9, uheardDb = 1e9, heard = 0, uheard = 0;
};
struct Routes {   // an algorithm read once: which operators each one hears
  struct Row { uint8_t in[8]; bool out[8]; int reads = -1, writes = -1; } row[2][88];
  Routes() {
    for (int sheet = 0; sheet < 2; ++sheet) for (int a = 0; a < 88; ++a) {
      Row &r = row[sheet][a]; int held = -1; uint8_t sum = 0; bool read = false;
      for (int o = 0; o < 8; ++o) {
        const int t0 = Algorithm[a][2 * o], t1 = Algorithm[a][2 * o + 1], from = t0 >> 3 & 7; r.in[o] = uint8_t(from == 4 && o ? 1 << (o - 1) : from == 5 && held >= 0 ? 1 << held : from == 6 ? sum : 0); if (from == 3) r.reads = o;
        if (from == 6) { if (sheet) read = true; else sum = 0; }   // (Yamaha's sheet: what modulates one carrier after another in 65 and 80 modulates them all; so the sum begins anew only when next written)
        if (t0 & 2) held = o; if (t1 & 4) { if (read) sum = 0; read = false; sum |= uint8_t(1 << o); } if (t0 & 4) r.writes = o; r.out[o] = t1 & 1;
      }
    }
  }
};
inline const Routes &routes() { static const Routes r; return r; }

// ---- how it is computed: Exact, by FSVR's tables, one at a time
struct Tables {
  float sine[4097], win[2][8][1025], dc[2][8], lin[2305];
  Tables() {
    for (int i = 0; i <= 4096; i++) sine[i] = float(std::sin(2 * Pi * i / 4096.)); for (int i = 0; i <= 2304; i++) lin[i] = float(std::pow(10., (i / 16. - 128.) / 20.));
    for (int f = 0; f < 2; f++) for (int s = 0; s < 8; s++) { const double p = 2 * std::pow(2., s); double acc = 0; for (int i = 0; i <= 1024; i++) { const double x = std::sin(Pi * i / 1024.); win[f][s][i] = float(std::pow(x, f && i > 512 ? 2. : p)); if (i < 1024) acc += win[f][s][i]; } dc[f][s] = float(acc / 1024.); }
  }
};
inline const Tables &tables() { static const Tables t; return t; }
struct Exact {
  using R = double; static constexpr bool fast = false;
  static double sine(double ph) { const auto &t = tables(); const double x = (ph - std::floor(ph)) * 4096.; const int i = int(x); const float f = float(x - i); return t.sine[i] + (t.sine[i + 1] - t.sine[i]) * f; }
  static double win(int fam, int s, double x) { const double y = x * 1024.; const int i = int(y); if (i >= 1024) return 0.; const float f = float(y - i); const float *w = tables().win[fam][s]; return w[i] + (w[i + 1] - w[i]) * f; }
  static double lin(double db) { if (db <= -128) return 0.; if (db >= 16) return db2lin(db); const double x = (db + 128) * 16.; const int i = int(x); const float f = float(x - i); const float *w = tables().lin; return w[i] + (w[i + 1] - w[i]) * f; }
  static double pow2(double x) { return std::pow(2., x); }
};
// ---- Fast: four at a time. Sine and window to 3e-8 of what the tables stand for.
typedef float F4 __attribute__((vector_size(16))); typedef int32_t I4 __attribute__((vector_size(16))); typedef uint32_t U4 __attribute__((vector_size(16)));
inline F4 all(float x) { return F4{x, x, x, x}; }
inline F4 get(const float *p) { F4 v; std::memcpy(&v, p, 16); return v; }
inline void put(float *p, F4 v) { std::memcpy(p, &v, 16); }
inline F4 pick(I4 m, F4 a, F4 b) { return F4((m & I4(a)) | (~m & I4(b))); }
inline F4 near4(F4 x) { const F4 m = all(12582912.f); return (x + m) - m; }
inline F4 sine4(F4 x) { const F4 r = x - near4(x); const I4 sign = I4(r) & I4{INT32_MIN, INT32_MIN, INT32_MIN, INT32_MIN}; F4 a = F4(I4(r) ^ sign) - .25f; a = .25f - F4(I4(a) & I4{INT32_MAX, INT32_MAX, INT32_MAX, INT32_MAX}); const F4 z = a * a; return F4(I4(a * (6.28318528f + z * (-41.3416806f + z * (81.6024764f + z * (-76.5811726f + z * 39.7598271f))))) ^ sign); }
inline F4 win4(int fam, int s, F4 w) { const F4 d = w - .5f, z = d * d; F4 c = (.25f - z) * (4.f + z * (-3.7392081f + z * (1.2779908f + z * (-.228745088f + z * .0241671061f)))); c *= c; F4 q = c; for (int k = 0; k < s; ++k) q *= q; return fam && s ? pick(w <= all(.5f), q, c) : q; }
inline F4 exp4(F4 x) { const F4 i = near4(x), f = x - i; const F4 y = 1.00000008f + f * (.693147188f + f * (.240221075f + f * (.0555035711f + f * (.00967603192f + f * .00133908634f)))); return y * F4((__builtin_convertvector(i, I4) + 127) << 23); }
struct Fast {
  using R = float; static constexpr bool fast = true;
  static float sine(float x) { float r = x - std::nearbyintf(x); const bool minus = r < 0; if (minus) r = -r; r = .25f - std::fabs(r - .25f); const float z = r * r, y = r * (6.28318528f + z * (-41.3416806f + z * (81.6024764f + z * (-76.5811726f + z * 39.7598271f)))); return minus ? -y : y; }
  static float win(int fam, int s, float w) { const float d = w - .5f, z = d * d; float c = (.25f - z) * (4.f + z * (-3.7392081f + z * (1.2779908f + z * (-.228745088f + z * .0241671061f)))); c *= c; if (fam && w > .5f) return c; for (int k = 0; k < s; ++k) c *= c; return c; }
  static float lin(double db) { return float(std::exp2(float(db) * .166096405f)); }
  static double pow2(double x) { return std::exp2(float(x)); }
};

template<class Q> struct Synth {
  using R = typename Q::R; static constexpr int Most = 32;
  struct Chan {
    bool active = false, held = false, sustained = false, sost = false; int key = -1, note = 0, vel = 0; uint32_t age = 0; double lastL = 0, lastR = 0, dampL = 0, dampR = 0; float lean = 0, bend = 0; int touch = 0, slide = 0;   // (lean: how far off its key it was begun, semitones; bend: and is bent)
    int noteP = 60, pitchNote = 0, keyfact = 0, levelOff[8], ulevelOff[8], freqWord[8], ufreqWord[8], frmtWord[8], bwReg[8], ubwReg[8], detW[8] = {}, egbias[8], uegbias[8], fbW[8] = {}, ufbW[8] = {}, egL[8][4], egR[8][4], uegL[8][4], uegR[8][4];
    int pegStage = 5, pegCur = 0, pegTarget = 0, pegRate = 255, velP = 128, pegLvl[5], pegRt[5], portaCur = 0, portaTarget = 0, portaRate = 0; bool portaOn = false; uint32_t lfoPhase = 0, lfoDelay = 0, lfoFade = 0; int lfoVal = 0, lfoSH = 0; uint32_t lfo2Phase = 0; int lfo2Val = 0, lfo2SH = 0, panBase = 63;
    double panL = 1, panR = 1; StepEg feg; Filter flt; bool fltOn = false; double fltGain = 1; int vcLvl[8][2] = {}, vcFreq[8][2] = {}, vcBw[8][2] = {}, regPitch = 0, regPM = 0, regFM = 0, regAM = 0, regLevel[8], regULevel[8], regC0 = 73, fqWord[8] = {}, fquWord[8] = {}; double partV = 1, partU = 1;
    OpState op[8]; double fbBus = 0, fbPrev = 0, fbGain = 0, loud = 0; int ctlLeft = 0; bool fresh = true, sheds = false; bool fseqOp[8] = {}, fseqUOp[8] = {};
  };
  Voice V; uint8_t part[52] = {}, common[80] = {}; Chan ch[Most]; bool sheet = Q::fast, grid = Q::fast; int most = Q::fast ? 16 : Most, step = Block; int src[14] = {}; int (*dice)() = nullptr; uint32_t seed = 0x2545f491, clock = 0; int nextChan = 0, lastPitch = -1; bool stale = false, pedal = true;
  struct Held { int key, note; } held[32]; int nheld = 0;
  Fseq fseq; bool fseqValid = false, fseqRun = false, fseqHeld = false; double fseqAcc = 0, fseqPeriod = .01, fseqDelay = 0, tickAcc = 0; int fseqStep = 0, fseqDir = 1, fseqVel = 100, scratch = 0;
  Synth() { tables(); routes(); blank(); }
  int random() { if (dice) return dice(); seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; return int(seed >> 1); }
  static double wordHz(int w) { return 440. * Q::pow2((std::clamp(w, 0, 0x7fff) - 26861) / 1024.); }
  void blank() {   // the instrument's own first settings of a part (volume and balance as they come), and nothing in the voice
    std::memset(part, 0, sizeof part); std::memset(common, 0, sizeof common); part[5] = 1; part[8] = 24; part[9] = part[10] = 64; part[11] = 127; part[12] = part[13] = part[14] = 64; for (int k = 0x15; k <= 0x23; k++) part[k] = 64; part[0x28] = 50; part[0x2e] = part[0x2f] = 64; common[0x11] = 64; common[0x12] = 24; common[0x18] = 7; common[0x19] = 104; common[0x21] = 2; common[0x24] = 0; common[0x27] = 64;
    std::memset(V.raw, 0, 608); V.decode();
  }
  // ---- the controllers: eight sets, each from its sources to a destination
  int sourced(const Chan *C, int b) const { return b == 7 && C && C->touch ? C->touch : b == 12 && C && C->slide ? C->slide : src[b]; }   // (a note leans on its own key; MPE's slide is its own wheel)
  int setSum(const Chan *C, int s) const { const int bits = common[0x30 + 2 * s] << 7 | common[0x31 + 2 * s]; int sum = 0; for (int b = 0; b < 14; b++) if (bits & (1 << b)) sum = clampi(sum + sourced(C, b), -128, 127); return sum; }
  bool setOn(int s, int dest) const { const int d = common[0x40 + s] & 63; if (!d || d >= 48 || d != dest) return false; return !(dest >= 17 && dest <= 45 && !(common[0x28 + s] & 1)); }
  int offset(const Chan *C, int dest) const { for (int s = 7; s >= 0; s--) if (setOn(s, dest)) return scaleOffset(setSum(C, s), common[0x48 + s] - 64); return 0; }
  int edited(const Chan *C, int dest, int stored) const { for (int s = 7; s >= 0; s--) if (setOn(s, dest)) { const int v = setSum(C, s), d = common[0x48 + s] - 64; if (dest != 17) return scalePart(v, d, stored); int r = clampi((ctrlBias(v) * ctrlBias(d) * 2) >> 6, -128, 32767); if (r > 0) r = std::min(r - 1, 127); return clampi(stored + r, 0, 127); } return clampi(stored, 0, 127); }
  int pitchBias(const Chan *C) const { int w = 0; for (int s = 0; s < 8; s++) { if (!setOn(s, 34)) continue; const int v = setSum(C, s), d = clampi(common[0x48 + s] - 64, -24, 24); int b = BENDTAB[std::abs(d)]; if (d < 0) b = -b; w += (b * (v == 0x7f ? 0x80 : v)) >> 7; } return w; }
  int egBiasOf(const Chan *C) const {
    int out = -1; for (int s = 0; s < 8; s++) { if (!setOn(s, 35)) continue; const int d = common[0x48 + s] - 64, a = std::min(31, std::abs(d)), term = a == 0 ? 127 : a == 31 ? 0 : 123 - 4 * a; int r = (std::abs(scaleOffset(setSum(C, s), d)) + term) * 2; if (r > 0xfd) r = 0xff; out = ~r & 0xff; } return out < 0 ? 0 : out;
  }
  // ---- formant sequence
  bool fseqOn() const { const int m = common[0x21] & 3; return fseqValid && (m == 1 || m == 2) && fseqDelay <= 0; }
  void fseqKeys() { fseqHeld = false; for (auto &c : ch) if (c.active && (c.held || c.sustained)) { fseqHeld = true; return; } }
  void fseqLoop(int &lo, int &hi, int &dir) const { const int ls = common[0x1c] << 7 | common[0x1d], le = common[0x1e] << 7 | common[0x1f]; dir = le >= ls ? 1 : -1; lo = clampi(std::min(ls, le), 0, fseq.endStep); hi = clampi(std::max(ls, le), 0, fseq.endStep); }
  void fseqSpeed() {
    int ratio = clampi(common[0x18] << 7 | common[0x19], 100, 5000); const int sens = common[0x22] & 7; if (sens && ratio > 100) { const int x = ((ratio - 100) * sens * (127 - fseqVel)) / 7 / 127; ratio = clampi(ratio - x, 100, 5000); } ratio = clampi(ratio + ((offset(nullptr, 46) * 0x1324) >> 7), 100, 5000);
    fseqPeriod = (double(VELW[clampi(fseq.speedAdj, 0, 127)]) * 84. * 1000. / ratio + 2884.) * 32. / CpuHz;
  }
  void fseqStart(int vel) { fseqVel = vel; fseqSpeed(); int lo, hi, dir; fseqLoop(lo, hi, dir); const int off = clampi(common[0x1a] << 7 | common[0x1b], 0, fseq.endStep); fseqDir = dir; fseqStep = dir > 0 ? off : clampi(fseq.endStep - off, 0, fseq.endStep); fseqAcc = 0; fseqRun = fseqHeld = true; fseqDelay = FSEQDLY[clampi(common[0x26], 0, 99)] * 7000. * 32. / CpuHz; }
  void fseqNext() {
    int lo, hi, dir; fseqLoop(lo, hi, dir); fseqStep += fseqDir;
    if (common[0x20] & 1) { if (fseqStep >= hi) { fseqStep = hi; fseqDir = -1; } else if (fseqStep <= lo) { fseqStep = lo; fseqDir = 1; } }
    else if (fseqHeld) { if (fseqDir > 0 && fseqStep > hi) { fseqStep = lo; if (lo == hi) fseqRun = false; } else if (fseqDir < 0 && fseqStep < lo) { fseqStep = hi; if (lo == hi) fseqRun = false; } }
    else { if (fseqStep >= fseq.endStep) { fseqStep = fseq.endStep; fseqRun = false; } else if (fseqStep <= 0) { fseqStep = 0; fseqRun = false; } }
  }
  void fseqTick(double dt) {
    if (!fseqRun || !fseqValid) return; if (fseqDelay > 0) { fseqDelay -= dt; if (fseqDelay > 0) return; }
    if ((common[0x21] & 3) == 1) { const int v = clampi(offset(nullptr, 47) + scratch, -128, 127); fseqStep = clampi(((v + 128) * fseq.endStep) / 255, 0, fseq.endStep); return; }
    if (sheet) fseqSpeed();   // (SPEED at once, under the hand: ours; the instrument takes it at the next key)
    fseqAcc += dt; if (fseqAcc < fseqPeriod) return; fseqAcc -= fseqPeriod; fseqNext();
  }
  // ---- a note
  void computePitch(Chan &C, int note) {
    int n = clampi(note + (common[0x12] & 63) - 24, 0, 127); n = clampi(n + (part[8] & 63) - 24, 0, 127); n = clampi(n + (V.raw[0x1e] & 63) - 24, 0, 127); C.noteP = n; C.keyfact = KEYFACT[n] >> 2; int pitch = NOTETAB[n];
    if (const int d = part[9] - 64) { const int band = (n >> 3) & 15; int prod = std::abs(d) * (15 - band); if (!prod) prod = 1; pitch += (d < 0 ? -prod : prod) / 15; } C.pitchNote = pitch;
  }
  void setupOps(Chan &C, int vel) {
    const int n = C.noteP, pm = C.pitchNote - 0x53aa; int band = (C.pitchNote >> 8) + 10; band = band < 0x50 ? 0 : band < 0x70 ? ((band ^ 0x10) & 0x1f) : 0x1f; const int fv = fseqValid ? V.fseqV : 0, fu = fseqValid ? V.fseqU : 0; const auto &way = routes().row[sheet][V.alg];
    for (int o = 0; o < 8; o++) {
      const OpV &v = V.v[o]; const OpU &u = V.u[o]; C.fseqOp[o] = fv >> o & 1; C.fseqUOp[o] = fu >> o & 1;
      { const int base = LEVTAB[std::min(99, v.level)], dist = keygroup(n) - keygroup(v.bp + 21) + 1; int att;
        if (dist <= 0) { const uint8_t *t = v.lc == 1 || v.lc == 2 ? KSEXP : KSLIN; const int x = std::min(127, (t[std::min(39, -dist)] * eb86(v.ld)) >> 8); att = v.lc == 2 || v.lc == 3 ? base - x : base + x; } else { const uint8_t *t = v.rc == 1 || v.rc == 2 ? KSEXP : KSLIN; const int x = std::min(127, (t[std::min(39, dist)] * eb86(v.rd)) >> 8); att = v.rc == 2 || v.rc == 3 ? base - x : base + x; }
        C.levelOff[o] = std::min(255, velAtt(v.amsb, vel) + (clampi(att, 0, 127) << 1)); }
      { int a = std::min(255, LEVTAB[std::min(99, u.level)] * 2 + velAtt(u.amsb, vel)); a += -(u.lks * 64 * (n - 60)) >> 8; C.ulevelOff[o] = clampi(a, 0, 255); }
      C.freqWord[o] = v.form == 7 || v.fixed ? 8 * (v.coarse * 128 + v.fine) + 0x28ed + keytrack(v.notescale, pm) + fvsTerm(v.fmsb, vel) : 0x1243 + COARSE[v.coarse] + FINE[std::min(99, v.fine)];
      C.ufreqWord[o] = std::min(0x7f00, ((u.coarse & 31) * 256 + u.fine * 2) * 4 + 0x28ed + keytrack(u.notescale, pm) + fvsTerm(u.fmsb, vel));
      { const int d = v.detune, dd = d < 15 ? ~d : d - 15, idx = (dd & 31) * 32 + band; C.detW[o] = idx & 0x200 ? -FRMDET[idx & 0x1ff] : FRMDET[idx & 0x1ff]; }
      C.frmtWord[o] = v.form == 7 ? 0x1243 + TRANS[clampi(v.transpose + 24, 0, 48)] + C.detW[o] : v.bw;
      const int atk = edited(&C, 24, part[0x1a]) - 64, dec = edited(&C, 25, part[0x1b]) - 64, rel = edited(&C, 26, part[0x1c]) - 64;
      for (int i = 0; i < 4; i++) { const int off = i == 0 ? atk : i == 3 ? rel : dec; C.egL[o][i] = LEVTAB[std::min(99, v.L[i])] >> 1; C.egR[o][i] = egrate(v.T[i] + (sheet && i == 0 && off > 0 && !way.out[o] ? 0 : off)); C.uegL[o][i] = LEVTAB[std::min(99, u.L[i])] >> 1; C.uegR[o][i] = egrate(u.T[i] + off); }   // (the manual: a longer ATTACK is the carriers' alone)
    }
  }
  void setupPeg(Chan &C, int vel) {
    C.velP = V.pegVel ? vel + 1 : 128; int Lp[5], Tp[5]; for (int i = 0; i < 5; i++) Lp[i] = V.pegL[i]; Lp[0] = clampi(Lp[0] + edited(&C, 27, part[0x20]) - 64, 0, 100); Lp[4] = clampi(Lp[4] + edited(&C, 29, part[0x22]) - 64, 0, 100); Tp[0] = 255; for (int i = 0; i < 4; i++) Tp[i + 1] = V.pegT[i]; Tp[1] = clampi(Tp[1] + edited(&C, 28, part[0x21]) - 64, 0, 99); Tp[4] = clampi(Tp[4] + edited(&C, 30, part[0x23]) - 64, 0, 99);
    for (int i = 0; i < 5; i++) { int w = (int(PEGLVL[clampi(Lp[i], 0, 100)]) - 128) * 128; w = (w * C.velP) >> 7; if (V.pegRange) w >>= V.pegRange + 1; C.pegLvl[i] = w; const int r = i ? PEGTIME[clampi(Tp[i], 0, 99)] : 255; C.pegRt[i] = r == 255 ? 255 : std::min(254, ((r * (C.velP + 1)) >> 7) + std::min(255, V.pegTscale * C.keyfact)); }
    if (C.pegRt[1] == 255) { C.pegStage = 1; C.pegCur = C.pegLvl[1]; C.pegTarget = C.pegLvl[2]; C.pegRate = C.pegRt[2]; } else { C.pegStage = 0; C.pegCur = C.pegLvl[0]; C.pegTarget = C.pegLvl[1]; C.pegRate = C.pegRt[1]; }
  }
  void startFilter(Chan &C, int vel) {
    C.flt.clear(); double lv[4]; int rt[4]; for (int i = 0; i < 4; i++) { lv[i] = (V.fltL[i] - 50) * 256 / 50; const int t = clampi(V.fltT[i], 0, 99); int t2 = t - ((C.noteP - 60) * t * V.fltTscale) / 0x57f; if (i == 0) t2 -= ((vel - 127) * t * V.fltAtkVel) / 0x6f2; rt[i] = clampi(t2, 0, 99); } C.feg.start(lv, rt);
  }
  int wanted() const { const int prio = part[6] & 3; int t = held[nheld - 1].note, at = nheld - 1; for (int i = 0; i < nheld; i++) if ((prio == 1 && held[i].note > t) || (prio == 2 && held[i].note < t)) { t = held[i].note; at = i; } return prio == 3 ? 0 : at; }
  Chan *mono() { Chan *c = nullptr; for (auto &x : ch) if (x.active && x.held) c = &x; return c; }
  void noteOn(int key, int note, int vel, float lean = 0) {
    wake(); vel = clampi(((part[12] * vel) >> 6) + (part[13] - 64) * 2, 1, 127); const bool one = part[5] == 0;
    if (one) { if (nheld < 32) held[nheld++] = {key, note}; const auto &w = held[wanted()]; if (Chan *cur = mono(); cur && nheld > 1) { cur->lean = lean; if (w.note != cur->note) { cur->key = w.key; retune(*cur, w.note); } else cur->key = w.key; return; } key = w.key; note = w.note; }
    Chan *c = nullptr; for (int k = 1; k <= most; k++) { Chan &x = ch[(nextChan + k) % most]; if (!x.active) { c = &x; break; } }
    if (!c) { double low = 1e9; for (int k = 0; k < most; ++k) { Chan &x = ch[k]; const double w = (x.held ? 1e6 : x.sustained ? 1e3 : 0) + x.loud - (clock - x.age) * 1e-3; if (w < low) { low = w; c = &x; } } }   // (all taken: one let go, the softest; else the oldest: ours)
    nextChan = int(c - ch); Chan &C = *c; const uint32_t keep = C.lfoPhase; const double dL = C.active ? C.lastL + C.dampL : 0., dR = C.active ? C.lastR + C.dampR : 0.;
    C = Chan(); C.active = C.held = true; C.key = key; C.note = note; C.vel = vel; C.lean = lean; C.age = ++clock; C.dampL = dL; C.dampR = dR; C.loud = 1; C.lfoPhase = V.lfo1sync ? 0 : keep; C.lfo2Phase = V.lfo2sync ? uint32_t(V.lfo2phase * 0x4000) : uint32_t(random() & 0xffff); C.panBase = part[14] ? part[14] : random() % 128; computePitch(C, note);
    const int porta = pedal ? part[0x24] : 0; C.portaTarget = C.portaCur = C.pitchNote; if ((porta & 1) && part[0x25] && lastPitch >= 0 && ((porta & 2) || (one && nheld > 1))) C.portaCur = lastPitch; C.portaOn = (porta & 1) && part[0x25]; C.portaRate = PEGTIME[clampi((part[0x25] * 100) >> 7, 0, 99)]; lastPitch = C.pitchNote;
    setupOps(C, vel); setupPeg(C, vel); if (fseqValid && ((common[0x24] & 1) || !another(C))) fseqStart(vel); startFilter(C, vel); refreshRegs(C);
    for (int o = 0; o < 8; o++) {
      OpState &s = C.op[o]; const OpV &v = V.v[o]; const OpU &u = V.u[o]; s.eg.start(C.egL[o], C.egR[o], v.hold, egRateScale(v.tscale, C.regC0)); s.feg.start(v.fegInit, v.fegAtt, v.fegAttT, v.fegDecT, sheet ? Eg::holdFor(v.hold) : 0); s.phase = v.keysync ? 0. : double(random()) / 2147483647.;
      s.ueg.start(C.uegL[o], C.uegR[o], u.hold, egRateScale(u.tscale, C.regC0)); s.ufeg.start(u.fegInit, u.fegAtt, u.fegAttT, u.fegDecT, sheet ? Eg::holdFor(u.hold) : 0); if (sheet && u.mode) s.ufeg.stage = 2; s.rng = 0x9e3779b9u * uint32_t(o + 1) ^ clock; if (!s.rng) s.rng = 1; s.attS = -1e9;   // (the manual: the pitch waits for HOLD as the level does, and an unvoiced operator linked to another has no pitch of its own to bend)
    }
  }
  bool another(const Chan &C) const { for (auto &x : ch) if (&x != &C && x.active && x.held) return true; return false; }
  void retune(Chan &C, int note) { C.note = note; computePitch(C, note); C.portaTarget = C.pitchNote; if (!C.portaOn) C.portaCur = C.pitchNote; lastPitch = C.pitchNote; setupOps(C, C.vel); refreshRegs(C); }
  void changed() { stale = true; }                                   // a voice byte was written: heard at once by what sounds, but for its envelopes
  void wake() { if (!stale) return; stale = false; V.decode(); for (auto &C : ch) if (C.active) { setupOps(C, C.vel); refreshRegs(C); } }
  void noteOff(int key, bool sus) {
    if (part[5] == 0 || nheld) {
      for (int i = 0; i < nheld; i++) if (held[i].key == key) { std::memmove(held + i, held + i + 1, size_t(nheld - i - 1) * sizeof(Held)); nheld--; break; }
      if (part[5] == 0) { Chan *cur = mono(); if (!cur) return; if (nheld > 0) { const auto &w = held[wanted()]; cur->key = w.key; if (w.note != cur->note) retune(*cur, w.note); return; } cur->held = false; if (sus || cur->sost) { cur->sustained = true; return; } release(*cur); return; }
    }
    for (auto &c : ch) if (c.active && c.key == key && c.held) { c.held = false; if (sus || c.sost) { c.sustained = true; continue; } release(c); }
  }
  void release(Chan &C) { C.sustained = false; for (auto &s : C.op) { s.eg.release(); s.ueg.release(); } C.feg.release(); C.pegStage = 4; C.pegTarget = C.pegLvl[4]; C.pegRate = C.pegRt[4]; fseqKeys(); }
  void quiet() { for (auto &c : ch) c = Chan(); nheld = 0; fseqRun = fseqHeld = false; lastPitch = -1; }
  // ---- the processor's round
  static int wave(int shape, uint32_t phase, bool wrapped, int &sh, Synth &S) {
    const int hi = int(phase >> 8); switch (shape) {
      case 1: return int8_t(~hi); case 2: return int8_t(hi); case 3: return hi & 0x80 ? -128 : 127; case 4: { int idx = hi & 63; if (hi & 64) idx ^= 63; const int s = SINE64[idx]; return hi & 0x80 ? int8_t(~s) : s; } case 5: if (wrapped) sh = SHTAB[((sh & 0xff) * 0xb3 + (S.random() & 0xff)) & 0x7ff]; return sh;
      default: { uint32_t t = phase << 1; if (t > 0xffff) t = ~t & 0xffff; return int(t >> 8 & 0xff) - 0x80; } }
  }
  void lfoTick(Chan &C) {
    const int dly = clampi(V.lfo1delay + part[0x17] - 64, 0, 99), q = 99 - dly; const uint32_t dinc = uint32_t(((16 + (q & 15)) << 10) >> (7 - (q >> 4))); C.lfoDelay = std::min<uint32_t>(0xffff, C.lfoDelay + dinc); if (C.lfoDelay == 0xffff) C.lfoFade = std::min<uint32_t>(0xffff, C.lfoFade + dinc);
    int sp = eb86(clampi(V.lfo1speed + part[0x15] - 64, 0, 99)) + clampi(offset(&C, 43) * 2, -255, 255); sp = clampi(sp, 0, 255); uint32_t inc = uint32_t(sp == 0 ? 11 : sp * (sp < 0xa0 ? 11 : 11 + ((sp - 0xa0) >> 2))); inc = (inc & 0xffff) << 1; const uint32_t ph = C.lfoPhase + inc; C.lfoPhase = ph & 0xffff; C.lfoVal = wave(V.lfo1wave, C.lfoPhase, ph > 0xffff, C.lfoSH, *this);
    const int s2 = clampi(V.lfo2speed + part[0x2e] - 64 + offset(&C, 45), 0, 127); const uint32_t p2 = C.lfo2Phase + uint32_t(LFO2SPD[s2] * Lfo2K); C.lfo2Phase = p2 & 0xffff; C.lfo2Val = wave(V.lfo2wave, C.lfo2Phase, p2 > 0xffff, C.lfo2SH, *this);
  }
  void pegTick(Chan &C) {
    const int s = C.pegStage; if (s == 3 || s == 5) return; if (s > 5) { C.pegStage = 3; return; }
    if (C.pegRate < 255) { if (C.pegCur < C.pegTarget) C.pegCur = std::min(C.pegTarget, C.pegCur + C.pegRate); else if (C.pegCur > C.pegTarget) C.pegCur = std::max(C.pegTarget, C.pegCur - C.pegRate); if (C.pegCur != C.pegTarget) return; } else C.pegCur = C.pegTarget;
    C.pegStage = s + 1; if (s + 1 < 5) { C.pegRate = C.pegRt[std::min(4, s + 2)]; C.pegTarget = C.pegLvl[std::min(4, s + 2)]; }
  }
  void portaTick(Chan &C) { if (!C.portaOn || !C.portaRate) { C.portaCur = C.portaTarget; return; } const int d = C.portaTarget - C.portaCur; if (!d) return; if (d < 0) C.portaCur = std::max(C.portaTarget, C.portaCur - (((-d) >> 10) + 1) * C.portaRate); else C.portaCur = std::min(C.portaTarget, C.portaCur + ((d >> 10) + 1) * C.portaRate); }
  void refreshRegs(Chan &C) {
    voiceCtrl(C); refreshBias(C); C.fresh = true; int fseqPitch = 0; const bool seq = fseqOn(); if (seq && !(common[0x23] & 1)) { const uint8_t *f = fseq.frame + fseqStep * 50; fseqPitch = (f[0] * 256 + f[1] * 2) - (NOTETAB[fseq.noteAssign & 0x7f] + 0x1243) + (fseq.tuning - 63); }
    C.regPitch = C.portaCur + (C.pegCur >> 2) + pitchBias(&C) + int(std::lround((C.lean + C.bend) * (1024.f / 12))) + fseqPitch; C.regC0 = (C.pitchNote >> 8) + 10; const int fade = int(C.lfoFade >> 8);
    const int pmd = clampi(eb86(clampi(V.pmd + part[0x16] - 64, 0, 99)) + offset(&C, 39) * 2, 0, 255); C.regPM = clampi((C.lfoVal * ((pmd * fade) >> 8 & 0xff)) >> 4, -0x7ff, 0x7ff); const int fmd = clampi(eb86(V.fmd) + offset(&C, 41), 0, 255); C.regFM = clampi((C.lfoVal * ((fmd * fade) >> 8 & 0xff)) >> 4, -0x7ff, 0x7ff);
    const int amc = offset(&C, 40), amd = clampi(eb86(V.amd) + amc, 0, 255), fadeA = clampi(fade + amc, 0, 255); C.regAM = EGBIAS[(((amd * fadeA) >> 8) * ((127 - C.lfoVal) & 0xff)) >> 8];
    int lv = 0x80; if (fseqValid && common[0x27] != 0x40) { const int s = common[0x27], w = VELCURVE[fseqVel] & 0x7f; lv = ~((s & 0x40 ? ((s & 63) + 1) * VELW[w] : (~s & 63) * VELW[127 - w]) >> 6) & 0xff; }
    for (int o = 0; o < 8; o++) {
      int l = C.levelOff[o], ul = C.ulevelOff[o];
      if (seq) { const uint8_t *f = fseq.frame + fseqStep * 50; const int t = V.v[o].fseqtrk; if (C.fseqOp[o]) { l = f[0x12 + t] << 1; if (lv != 0x80) l = ~((~l & 0xff) * lv >> 8) & 0xff; C.fqWord[o] = f[2 + t] * 256 + f[10 + t] * 2 + C.fbW[o]; } if (C.fseqUOp[o]) { ul = f[0x2a + t] << 1; if (lv != 0x80) ul = ~((~ul & 0xff) * lv >> 8) & 0xff; C.fquWord[o] = f[0x1a + t] * 256 + f[0x22 + t] * 2 + C.ufbW[o]; } }
      C.regLevel[o] = clampi(l + C.egbias[o] + C.vcLvl[o][0], 0, 255); C.regULevel[o] = clampi(ul + C.uegbias[o] + C.vcLvl[o][1], 0, 255);
    }
    { const int u1 = ((edited(&C, 17, part[11]) + 1) * 254) >> 8, bal = edited(&C, 31, part[10]); int iu = u1 + 1, iv = u1 + 1; if (bal < 64) iu = ((u1 + 2) * bal) >> 6; else if (bal > 64) iv = ((u1 + 2) * ((bal ^ 0x7f) + 1)) >> 6; C.partV = db2lin(-LevelDb * VNBAL[clampi(iv, 0, 127)]); C.partU = db2lin(-LevelDb * VNBAL[clampi(iu, 0, 127)]); }
    refreshPan(C); refreshFilter(C);
  }
  void voiceCtrl(Chan &C) {   // FORMANT and FM: the voice's own two knobs, five destinations each
    std::memset(C.vcLvl, 0, sizeof C.vcLvl); std::memset(C.vcFreq, 0, sizeof C.vcFreq); std::memset(C.vcBw, 0, sizeof C.vcBw); const uint8_t *b = V.raw; const int knob[2] = {clampi((edited(&C, 32, part[0x1d]) - 64) * 2, -128, 127), clampi((edited(&C, 33, part[0x1e]) - 64) * 2, -128, 127)};
    for (int k = 0; k < 10; k++) {
      const int d = b[k < 5 ? 0x40 + k : 0x45 + k], dep = int(b[k < 5 ? 0x45 + k : 0x4a + k]) - 64, dd = d >> 4 & 3, v = d >> 3 & 1, o = d & 7; if (!dd) continue; const int amt = clampi((ctrlBias(knob[k >= 5]) * ctrlBias(dep) * 2) >> 7, -128, 127);
      if (dd == 1) C.vcLvl[o][v] += clampi(-2 * amt, -255, 255); else if (dd == 2) C.vcFreq[o][v] += amt * 32; else C.vcBw[o][v] += clampi((amt * BWBIAS[v ? V.u[o].bwbias : V.v[o].bwbias]) >> 3, -128, 127);
    }
  }
  void refreshBias(Chan &C) {
    const int cf = offset(&C, 36), cv = offset(&C, 37), cu = offset(&C, 38), cb = egBiasOf(&C); auto bias = [&](int sn) { return sn ? std::min(255, (std::abs(sn) * EGBIAS[sn < 0 ? 255 - cb : cb]) >> 3) : 0; };
    for (int o = 0; o < 8; o++) {
      const OpV &v = V.v[o]; const OpU &u = V.u[o]; int s = v.fbias - 7; C.fbW[o] = s && (v.form == 7 || v.fixed) ? int16_t(cf * s * 16) >> 2 : 0; s = u.fbias - 7; C.ufbW[o] = s && u.mode == 0 ? int16_t(cf * s * 16) >> 2 : 0;
      C.bwReg[o] = clampi(v.bw + clampi((cv * BWBIAS[v.bwbias]) >> 3, -128, 127), 0, 99); C.ubwReg[o] = clampi(eb70(u.bw) + clampi((cu * BWBIAS[u.bwbias]) >> 3, -128, 127), 0, 127); C.egbias[o] = bias(v.egbias); C.uegbias[o] = bias(u.egbias);
    }
  }
  void refreshPan(Chan &C) {
    const int base = part[14] ? edited(&C, 18, part[14]) : C.panBase; int idx = base + ((clampi(part[0x28], 0, 100) - 50) * 64 / 50) * (C.noteP - 60) / 48; idx += ((C.lfoVal * std::max(1, eb86(clampi(part[0x29], 0, 99))) * int(C.lfoFade >> 8)) >> 16) / 2; if (common[0x11]) idx += (common[0x11] - 64) / 2; idx = clampi(idx, 0, 127); C.panL = db2lin(-LevelDb * PANL[idx]); C.panR = db2lin(-LevelDb * PANR[idx]);
  }
  void refreshFilter(Chan &C) {
    const bool on = part[7] & 1; if (on && !C.fltOn) C.flt.clear(); C.fltOn = on; C.fltGain = db2lin(V.fltInGain) * FltLoss; if (!on) return; const int vel = C.vel; auto sdiv = [](long long n, long long d) { return int(n / d); };
    const int l1 = clampi(V.fltLfo1 + sdiv(offset(&C, 42) * 99, 127), 0, 99), l2 = clampi(V.fltLfo2 + part[0x2f] - 64 + sdiv(offset(&C, 44) * 99, 127), 0, 99), w = int8_t((C.lfoVal * clampi(int(C.lfoFade >> 8), 0, 255)) >> 8); const int cut = clampi(V.fltCut + (edited(&C, 21, part[0x18]) - 64) + sdiv((long long)w * l1 * 0x3000, 0x2076f9), 0, 127);
    const double ks = double((V.fltKsDepth * 2048) / 0x180) * (C.noteP - clampi(V.fltKsPoint, 0, 127)) / 0xa9; int egd = V.fegDepth + (edited(&C, 23, part[0x1f]) - 64); const int egv = V.fltEgVel; egd = clampi(egd + sdiv((long long)(egv > 0 ? vel - 127 : vel) * egd * egv, 0x379), -64, 64);
    double cutf = cut + ks + C.feg.cur / 256. * egd / 64. * FltDepthBytes; cutf += C.lfo2Val * eb86(l2) / 16384. * 64.; const int rv = V.fltResoVel; int reso = V.fltReso + 16 + (edited(&C, 22, part[0x19]) - 64) * 2 + sdiv((long long)(rv > 0 ? vel - 127 : vel) * 0x74, 0x379) * rv; reso = clampi(reso, 0, 116) - 16;
    C.flt.setup(V.fltType, CutHz0 * std::pow(2., CutOct * std::clamp(cutf, 0., 127.)), reso);
  }
  void tick() { wake(); fseqTick(1. / TickHz); for (auto &C : ch) if (C.active) { lfoTick(C); pegTick(C); portaTick(C); C.feg.tick(); refreshRegs(C); } }
  // ---- what the operators are given, whenever the processor has written
  void refreshCtl(Chan &C) {
    C.fresh = false; const bool fs = fseqOn(); C.fbGain = V.fb ? Feedback * std::ldexp(1., V.fb - 7) : 0.; const double f0 = wordHz(C.regPitch + 0x1243 + C.regPM); const auto &way = routes().row[sheet][V.alg];
    for (int o = 0; o < 8; o++) {
      OpState &s = C.op[o]; const OpV &v = V.v[o]; const OpU &u = V.u[o]; s.att = C.regLevel[o] * LevelDb + amAtt(C.regAM, v.ams); if (way.out[o]) s.att += CarrierDb * V.corr[o];
      const bool apart = sheet && v.fixed && v.form != 7;   // (the manual: PITCH MOD is not for an operator of fixed frequency)
      const int pm = apart ? 0 : int(C.regPM * PmsFrac[v.pms]), pmw = pm + C.vcFreq[o][0], det = v.form == 7 ? 0 : C.detW[o], fm = (C.regFM * v.fms) / 7; int w;
      if (fs && C.fseqOp[o]) w = C.fqWord[o] + pmw + det + (v.form != 7 && !v.fixed ? C.regPitch : 0); else if (v.form == 7) w = C.freqWord[o] + C.fbW[o] + (C.frmtWord[o] - 0x1243) + pmw + fm; else if (!v.fixed) w = C.freqWord[o] + C.regPitch + pmw + det; else w = C.freqWord[o] + C.fbW[o] + pmw + det + fm;
      s.fop = wordHz(w); if (v.form == 7) { s.fw = wordHz(C.regPitch + 0x1243 + pm); const int bw = clampi(C.bwReg[o] + C.vcBw[o][0], 0, 99); if (bw != s.bw) { s.bw = bw; s.bwHz = FrmtBwHz0 * std::pow(2., bw / FrmtBwDb); } s.wl7 = std::min(FrmtWlMax, f0 / s.bwHz); } s.ratio = v.form == 7 ? 0 : clampi(C.frmtWord[o], 0, 99);
      s.uatt = C.regULevel[o] * LevelDb + amAtt(C.regAM, u.ams); double nf; if (fs && C.fseqUOp[o]) nf = wordHz(C.fquWord[o]); else if (u.mode == 2 && v.form == 7) nf = wordHz(C.freqWord[o] + (C.frmtWord[o] - 0x1243)); else if (u.mode) nf = f0; else nf = wordHz(C.ufreqWord[o] + C.ufbW[o] + (C.regFM * u.fms) / 7 + C.vcFreq[o][1]);
      s.nf = nf * Q::pow2(u.transpose / 12.); const int reg = clampi(C.ubwReg[o] + C.vcBw[o][1], 0, 127), key = reg * 64 + u.skirt * 8 + u.res;
      if (key != s.bandKey) { s.bandKey = key; const NoiseBand nb = noiseBand(reg, u.skirt), nc = reg == 0 ? noiseBand(5, u.skirt) : nb; s.na = nb.a1; s.na2 = nb.a2; double dc, noise; ures(reg, u.res, dc, noise); s.nscale = db2lin(nb.gdb + NoiseLevelDb) * noise; s.nres = db2lin(nc.gdb + NoiseLevelDb) * std::sqrt(noiseBandVar(nc.a1, nc.a2)) * dc; }
    }
  }
  // ---- an operator, one frame of it
  static R one(OpState &s, const OpV &v, double fop, R pm, R gain) {
    if (v.form <= 2) { s.phase += fop / Rate; if (s.phase >= 1) s.phase -= 1; if (v.form == 0) return gain * R(Q::sine(R(s.phase) + pm)); R x = R(s.phase) + pm; x -= std::floor(x); return gain * R(FormLevel * 2.) * (R(Q::win(v.form == 1, v.skirt, x)) - R(tables().dc[v.form == 1][v.skirt])); }
    double fw, fc, wl; shape(s, v, fop, fw, fc, wl); s.fphase += fw / Rate; if (s.fphase >= 1) fire(s, v, fc); const double winc = fw / (wl * Rate); R y = 0; const int fam = v.form & 1;
    for (auto &g : s.g) { if (!g.on) continue; g.w += winc; if (g.w >= 1) { g.on = false; continue; } y += gain * R(Q::win(fam, v.skirt, R(g.w))) * R(Q::sine(R(g.c - std::floor(g.c)) + pm)); g.c += g.fc / Rate; }
    return v.form == 7 ? y : y * R(FormLevel * 2. / wl);
  }
  static void shape(const OpState &s, const OpV &v, double fop, double &fw, double &fc, double &wl) { if (v.form == 7) { fw = s.fw; fc = fop; wl = s.wl7; } else if (v.form >= 5) { fw = fop; fc = fop * (s.ratio + 1); wl = 1; } else { fw = 2 * fop; fc = fop; wl = 1; } }
  static void fire(OpState &s, const OpV &v, double fc) { s.fphase -= 1; Grain &g = s.g[s.nextGen]; g.on = true; g.w = 0; g.fc = fc; g.c = (v.form == 3 || v.form == 4) && (s.halfCount & 1) ? .5 : 0.; s.nextGen ^= 1; s.halfCount++; }
  // A silent operator goes on in silence, as a chip's would (FSVR stops it there, to save itself the work), and so does its pitch envelope.
  static void runOn(OpState &s, const OpV &v, int n) {
    double fop = s.fop; if (!v.fixed && s.feg.stage < 2) fop *= Q::pow2(s.feg.through(n) / 12.); if (v.form <= 2) { s.phase += fop / Rate * n; s.phase -= std::floor(s.phase); return; }
    double fw, fc, wl; shape(s, v, fop, fw, fc, wl); s.fphase += std::min(fw / Rate, 1.) * n; const int fires = int(s.fphase); s.fphase -= fires; s.nextGen ^= fires & 1; s.halfCount += fires;
  }
  // n frames of one that does not hear itself; pm null: nothing modulates it
  static void many(OpState &s, const OpV &v, double fop, const R *pm, const R *gain, R *y, int n) {
    if constexpr (!Q::fast) { for (int i = 0; i < n; ++i) y[i] = one(s, v, fop, pm ? pm[i] : 0, gain[i]); return; }
    else {
      const F4 up = {1, 2, 3, 4};
      if (v.form <= 2) {
        const float inc = float(fop / Rate); const F4 step = all(inc) * up, dc = all(tables().dc[v.form == 1][v.skirt]);
        for (int i = 0; i < n; i += 4) { F4 x = all(float(s.phase) + inc * float(i)) + step; if (pm) x += get(pm + i); if (v.form == 0) put(y + i, get(gain + i) * sine4(x)); else { const F4 r = x - near4(x); put(y + i, get(gain + i) * float(FormLevel * 2) * (win4(v.form == 1, v.skirt, pick(r < all(0.f), r + 1.f, r)) - dc)); } }
        s.phase += fop / Rate * n; s.phase -= std::floor(s.phase); return;
      }
      double fw, fc, wl; shape(s, v, fop, fw, fc, wl); const double inc = std::min(fw / Rate, 1.), winc = fw / (wl * Rate); const int fam = v.form & 1; const float level = v.form == 7 ? 1.f : float(FormLevel * 2 / wl); for (int i = 0; i < n; i += 4) put(y + i, all(0.f));
      for (int at = 0; at < n;) {
        // up to the next grain's first frame
        int next = inc > 0 ? int(std::min(1e6, std::ceil((1 - s.fphase) / inc))) : 1 << 20; if (next < 1) next = 1; if (s.fphase + inc * next < 1) ++next; const int to = std::min(n, at + next - 1);
        if (to > at) { play(s, winc, fam, v.skirt, level, pm, gain, y, at, to); s.fphase += inc * (to - at); at = to; }
        if (at < n) { s.fphase += inc; if (s.fphase < 1) s.fphase = 1; fire(s, v, fc); if (s.fphase >= 1) s.fphase = 0; const int after = at + 1; play(s, winc, fam, v.skirt, level, pm, gain, y, at, after); at = after; }
      }
    }
  }
  static void play(OpState &s, double winc, int fam, int skirt, float level, const float *pm, const float *gain, float *y, int a, int b) {
    static const float tail[8] = {1, 1, 1, 1, 0, 0, 0, 0}; const F4 up = {0, 1, 2, 3};
    for (auto &g : s.g) {
      if (!g.on) continue; int m = b - a; if (g.w + winc * m >= 1) { m = std::max(0, int(std::ceil((1 - g.w) / winc)) - 1); g.on = false; } const float cinc = float(g.fc / Rate), c0 = float(g.c - std::floor(g.c)), wi = float(winc), w0 = float(g.w + winc);
      if (m == 1) { y[a] += gain[a] * level * Q::win(fam, skirt, w0) * Q::sine(c0 + (pm ? pm[a] : 0.f)); }
      else for (int i = 0; i < m; i += 4) { const F4 k = up + float(i); F4 x = c0 + k * cinc; if (pm) x += get(pm + a + i); F4 q = get(gain + a + i) * level * win4(fam, skirt, w0 + k * wi) * sine4(x); if (m - i < 4) q *= get(tail + 4 - (m - i)); put(y + a + i, get(y + a + i) + q); }
      g.w += winc * m; g.c += g.fc / Rate * m; g.c -= std::floor(g.c);
    }
  }
  // How loud an operator is over n frames. 0: silent. 1: sounding throughout. 2: both.
  // (FSVR's floor is -100 dB, at which LEVEL 0 is still computed, at -96: a hiss nobody hears and half of the cost. Ours is -90.)
  double floor() const { return grid ? -90 : -100; }
  static int levels(const double Floor, Eg &eg, double *slewed, double att, R *gain, int n, double &heardDb, double &heard) {
    R db[Pad]; bool same = eg.run(db, n); double a = att;
    if (slewed) { static const double K = 1. - std::exp(-1. / (LevelSlewMs * .001 * Rate)); if (*slewed < -1e8) *slewed = att; else if (*slewed != att) {
      if (Q::fast && std::fabs(*slewed - att) < 1e-3) *slewed = att; else { if (same) for (int i = n; i-- > 0;) db[i] = db[0]; same = false; double q = *slewed; for (int i = 0; i < n; ++i) { q += (att - q) * K; db[i] = R(db[i] - R(q - att)); } if (!Q::fast) { *slewed = q; } else *slewed = q; } } }
    if (same) { const double x = double(db[0]) - a; if (!(x > Floor)) return 0; if (x != heardDb) { heardDb = x; heard = Q::lin(x); } const R g = R(heard); for (int i = 0; i < n; ++i) gain[i] = g; return 1; }
    int on = 0; for (int i = 0; i < n; ++i) { db[i] = R(double(db[i]) - a); on += db[i] > R(Floor); } if (!on) return 0;
    if constexpr (Q::fast) { for (int i = n; i < Pad; ++i) db[i] = db[n - 1]; for (int i = 0; i < n; i += 4) { const F4 d = get(db + i); put(gain + i, pick(d > all(float(Floor)), exp4(d * .166096405f), all(0.f))); } return 1; }
    else { for (int i = 0; i < n; ++i) gain[i] = db[i] > Floor ? Q::lin(db[i]) : 0; return on == n ? 1 : 2; }
  }
  void channel(Chan &C, R *l, R *r, int n) {   // n frames of a note, added
    if (grid && C.fresh) refreshCtl(C); const auto &way = routes().row[sheet][V.alg]; alignas(16) R gain[8][Pad], y[8][Pad], pm[Pad], mix[Pad]; int on[8]; double top = -200;
    for (int i = 0; i < n; ++i) mix[i] = 0; if (Q::fast) for (int i = n; i < Pad; ++i) mix[i] = 0;
    for (int o = 0; o < 8; ++o) { OpState &s = C.op[o]; on[o] = levels(floor(), s.eg, &s.attS, s.att, gain[o], n, s.heardDb, s.heard); const bool in = s.g[0].on || s.g[1].on; if (!on[o] && !in && Q::fast) runOn(s, V.v[o], n); if (!Q::fast && grid) { if (!on[o]) for (int i = 0; i < n; ++i) gain[o][i] = 0; on[o] = 1; } else if (!on[o] && in) { on[o] = Q::fast ? 1 : 2; for (int i = 0; i < Pad; ++i) gain[o][i] = 0; } if (way.out[o] && on[o]) top = std::max(top, s.eg.cur - s.att); }
    const bool loops = C.fbGain > 0 && way.reads >= 0; const int first = loops ? std::min(way.reads, way.writes) : 99, last = loops ? std::max(way.reads, way.writes) : -1;
    for (int o = 0; o < 8; ++o) {
      OpState &s = C.op[o]; const OpV &v = V.v[o];
      if (o >= first && o <= last) {   // those the feedback goes round: together, a frame at a time
        bool any = false; for (int k = first; k <= last; ++k) any |= on[k] != 0; double fop[8]; for (int k = first; k <= last; ++k) { fop[k] = C.op[k].fop; if (Q::fast && on[k] && !V.v[k].fixed && C.op[k].feg.stage < 2) fop[k] *= Q::pow2(C.op[k].feg.through(n) / 12.); }
        if (!any) { for (int k = first; k <= last; ++k) for (int i = 0; i < Pad; ++i) y[k][i] = 0; C.fbBus = C.fbPrev * .5; C.fbPrev = 0; o = last; continue; }
        R bus = R(C.fbBus), prev = R(C.fbPrev); const R back = R(C.fbGain);
        for (int i = 0; i < n; ++i) {
          for (int k = first; k <= last; ++k) { OpState &q = C.op[k]; if (!on[k] || (on[k] == 2 && gain[k][i] == 0 && !q.g[0].on && !q.g[1].on)) { y[k][i] = 0; continue; } R in = k == way.reads ? bus * back : R(0); for (int m = way.in[k], j = 0; m; m >>= 1, ++j) if (m & 1) in += y[j][i]; double f = fop[k]; if (!Q::fast && !V.v[k].fixed && q.feg.stage < 2) f *= std::pow(2., q.feg.tick() / 12.); y[k][i] = one(q, V.v[k], f, in * R(FmIndex), gain[k][i]); }
          const R now = y[way.writes][i]; bus = (now + prev) * R(.5); prev = now;
        }
        C.fbBus = bus; C.fbPrev = prev; o = last; continue;
      }
      if (!on[o]) continue; bool heard = false; for (int m = way.in[o], j = 0; m; m >>= 1, ++j) if ((m & 1) && on[j]) { if (!heard) for (int i = 0; i < n; ++i) pm[i] = y[j][i] * R(FmIndex); else for (int i = 0; i < n; ++i) pm[i] += y[j][i] * R(FmIndex); heard = true; }
      const bool glides = !v.fixed && s.feg.stage < 2;
      if (!Q::fast && (on[o] == 2 || glides)) { for (int i = 0; i < n; ++i) { if (gain[o][i] == 0 && !s.g[0].on && !s.g[1].on) { y[o][i] = 0; continue; } double f = s.fop; if (!v.fixed && s.feg.stage < 2) f *= std::pow(2., s.feg.tick() / 12.); y[o][i] = one(s, v, f, heard ? pm[i] : R(0), gain[o][i]); } }
      else many(s, v, glides ? s.fop * Q::pow2(s.feg.through(n) / 12.) : s.fop, heard ? pm : nullptr, gain[o], y[o], n);
    }
    { const R g = R(C.partV); for (int o = 0; o < 8; ++o) if (way.out[o] && on[o]) for (int i = 0; i < n; ++i) mix[i] += y[o][i] * g; }
    unvoiced(C, mix, n, top); C.loud = top;
    for (int i = 0; i < n; ++i) mix[i] = std::clamp(mix[i], R(-ChanClip), R(ChanClip)); if (C.fltOn) C.flt.run(mix, C.fltGain, n);
    const R pl = R(C.panL), pr = R(C.panR); for (int i = 0; i < n; ++i) { l[i] += mix[i] * pl; r[i] += mix[i] * pr; } C.lastL = double(mix[n - 1]) * C.panL; C.lastR = double(mix[n - 1]) * C.panR;
    if (C.dampL != 0 || C.dampR != 0) { static const double K = std::exp(-1. / (DampMs * .001 * Rate)); for (int i = 0; i < n; ++i) { l[i] += R(C.dampL); r[i] += R(C.dampR); C.dampL *= K; C.dampR *= K; } if (std::fabs(C.dampL) < 1e-7 && std::fabs(C.dampR) < 1e-7) C.dampL = C.dampR = 0; }
    bool alive = false; for (auto &s : C.op) alive |= !s.eg.done() || !s.ueg.done(); if (Q::fast && !C.held && !C.sustained && top < floor()) { bool falls = true; for (auto &s : C.op) falls &= s.eg.stage > 3 && s.ueg.stage > 3 && !s.eg.rising && !s.ueg.rising; if (falls && !fseqOn()) alive = false; }
    if (!alive) {   // over; what it still said fades as a stolen note does, or a RELEASE LEVEL above nothing would end in a click
      if (Q::fast && !C.sheds) { C.sheds = true; C.dampL += C.lastL; C.dampR += C.lastR; C.lastL = C.lastR = 0; for (auto &s : C.op) { s.eg.cur = s.ueg.cur = -200; s.eg.stage = s.ueg.stage = 5; s.g[0].on = s.g[1].on = false; s.phase = 0; } C.flt.clear(); }
      C.active = C.dampL != 0 || C.dampR != 0;
    }
  }
  void unvoiced(Chan &C, R *mix, int n, double &top) {
    alignas(16) R gain[8][Pad]; int list[8], many = 0; for (int o = 0; o < 8; ++o) { OpState &s = C.op[o]; if (const int on = levels(floor(), s.ueg, nullptr, s.uatt, gain[many], n, s.uheardDb, s.uheard)) { (void)on; list[many++] = o; top = std::max(top, s.ueg.cur - s.uatt); } else if (Q::fast) { double nf = s.nf; if (s.ufeg.stage < 2) nf *= Q::pow2(s.ufeg.through(n) / 12.); s.nphase += nf / Rate * n; s.nphase -= std::floor(s.nphase); } else if (grid) { for (int i = 0; i < n; ++i) gain[many][i] = 0; list[many++] = o; } } if (!many) return;
    if constexpr (!Q::fast) {
      for (int k = 0; k < many; ++k) { OpState &s = C.op[list[k]]; for (int i = 0; i < n; ++i) { if (gain[k][i] == 0 && !grid) continue; double nf = s.nf; if (s.ufeg.stage < 2) nf *= std::pow(2., s.ufeg.tick() / 12.); s.rng ^= s.rng << 13; s.rng ^= s.rng >> 17; s.rng ^= s.rng << 5; double nz = int32_t(s.rng) * (1.7320508 / 2147483648.); s.lp0 += (nz - s.lp0) * s.na; s.lp1 += (s.lp0 - s.lp1) * s.na2; nz = s.lp1 * s.nscale + s.nres; s.nphase += nf / Rate; if (s.nphase >= 1) s.nphase -= 1; const double u1 = nz * Q::sine(s.nphase); mix[i] += .5 * (u1 + s.uprev) * gain[k][i] * C.partU; s.uprev = u1; } }
    } else for (int from = 0; from < many; from += 4) {   // they hear nobody: four operators at once
      const int m = std::min(4, many - from); U4 rng{}; float a[10][4] = {}; alignas(16) float g[Block][4] = {}; const float half = float(C.partU) * .5f;
      for (int k = 0; k < m; ++k) { OpState &s = C.op[list[from + k]]; double nf = s.nf; if (s.ufeg.stage < 2) nf *= Q::pow2(s.ufeg.through(n) / 12.); rng[k] = s.rng; const float in[8] = {float(s.lp0), float(s.lp1), float(s.na), float(s.na2), float(s.nscale), float(s.nres), float(s.nphase), float(nf / Rate)}; for (int j = 0; j < 8; ++j) a[j][k] = in[j]; a[8][k] = float(s.uprev); for (int i = 0; i < n; ++i) g[i][k] = gain[from + k][i] * half; }
      F4 lp0 = get(a[0]), lp1 = get(a[1]), ph = get(a[6]), was = get(a[8]); const F4 na = get(a[2]), na2 = get(a[3]), scale = get(a[4]), res = get(a[5]), inc = get(a[7]);
      for (int i = 0; i < n; ++i) { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; const F4 nz = __builtin_convertvector(I4(rng), F4) * float(1.7320508 / 2147483648.); lp0 += (nz - lp0) * na; lp1 += (lp0 - lp1) * na2; ph += inc; ph -= near4(ph); const F4 u = (lp1 * scale + res) * sine4(ph), q = (u + was) * get(g[i]); was = u; mix[i] += q[0] + q[1] + q[2] + q[3]; }
      for (int k = 0; k < m; ++k) { OpState &s = C.op[list[from + k]]; s.rng = rng[k]; s.lp0 = lp0[k]; s.lp1 = lp1[k]; s.nphase = ph[k]; s.uprev = was[k]; }
    }
  }
  bool render(R *l, R *r, int n) {   // n frames added (Fast: Block at a time); false: nothing sounds
    if (grid) { bool any = false; tickAcc += TickHz / Rate * n; if (tickAcc >= 1) { tickAcc -= 1; tick(); } for (int k = 0; k < most; ++k) if (ch[k].active) { any = true; channel(ch[k], l, r, n); } return any; }
    else {
      for (int at = 0; at < n;) {
        tickAcc += TickHz / Rate; while (tickAcc >= 1) { tickAcc -= 1; tick(); } int m = 1; while (at + m < n && m < step && tickAcc + TickHz / Rate < 1) { tickAcc += TickHz / Rate; ++m; }
        for (auto &C : ch) if (C.active) for (int d = 0; d < m && C.active;) { if (C.ctlLeft <= 0) { C.ctlLeft = Block; if (C.fresh) refreshCtl(C); } const int k = std::min(m - d, C.ctlLeft); channel(C, l + at + d, r + at + d, k); C.ctlLeft -= k; d += k; }
        at += m;
      }
      return true;
    }
  }
};
} // namespace amalthea::fs1r
