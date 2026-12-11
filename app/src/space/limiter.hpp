// Look-ahead stereo peak limiter (shared helper class of the original: init 100083760,
// reset 100083868, prepare 100083ab8, set 100083ad0, update 100083b9c, process 100083d40).
// Used by MAXZ (+0x550 inside MAXZ), IO and LOOP. Spec: spec/limiter.md.
#pragma once
#include <cstdint>

namespace sf {

struct PeakLimiter {
    // Parameter slots (orig +0x88 + 4*i), with their "changed" flags (orig +0x70 + i):
    //   0 attack scale (1.0 from owner)   3 hold time (s)      (MAXZ: @LIMHOLD)
    //   1 release scale (1.0)             4 release time (s)   (MAXZ: @LIMRELEASE)
    //   2 hold scale (1.0)                5 attack/look-ahead time (s) (MAXZ: @LIMATTACK)
    //   6 output slot: latency in kilo-samples (D * 0.001), written by the class itself
    float par[7] = {};
    bool  dirty[7] = {};

    double sr = 0;
    int    bufLen = 10;      // N, ring length (10..4000)
    int    delay = 0;        // D, look-ahead in samples (0 = limiter bypassed)
    int    holdLen = 0;      // hold in samples (unsigned truncation in original)
    int    holdCnt = 0;
    int    wr = 0;
    double attCoef = 0, relCoef = 0;
    double ceil_ = 0;        // -0.1 dB as linear (also the input pre-scale!)
    double cand = 0;         // running peak candidate during hold
    double held = 0;         // held peak
    double env = 0;          // smoothed peak
    double gainFac = 1.0;    // ceil_/env
    float  meter[2] = {0, 0};
    float  bufL[4000] = {}, bufR[4000] = {};
    float  in[2] = {0, 0};   // orig +0x78 (rescaled in place by process)
    float  out[2] = {0, 0};  // orig +0x80

    void init(double rate);
    void reset();
    void prepare(double rate) { if (sr != rate) { sr = rate; reset(); } }
    void set(int i, float v) { if (par[i] != v) { par[i] = v; dirty[i] = true; } }
    void process();
    float latency() const { return par[6]; }

private:
    void update(int i);
    void setDelay(double maxSeconds);  // shared "recompute D" step
};

} // namespace sf
