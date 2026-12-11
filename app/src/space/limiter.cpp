// Our implementation of the look-ahead peak limiter described in spec/limiter.md.
#include "limiter.hpp"
#include <cmath>
#include <cstring>

namespace sf {

namespace {
const double kLog2Hundredth = -0x1.a934f0979a371p+2; // -log2(100): coef^n = 0.01
const double kTiny = 0x1.b7cdfd9d7bdbbp-34;            // 1e-10
const double kMilli = 0x1.0624dd2f1a9fcp-10;           // 0.001

float dbToLin(float db) { return std::exp((float)((double)db * 0x1.d791c5f888822p-4)); }
}

void PeakLimiter::setDelay(double maxSeconds) {
    double lim = std::fmin((double)bufLen / sr, maxSeconds);
    double x = lim * sr;
    int d = (int)x;                      // truncation
    double t = std::trunc(x) / sr;
    if (delay == 0 && d != 0) {          // limiter wakes up: restart gain state
        gainFac = 1.0; meter[0] = meter[1] = 0;
        holdCnt = 0; wr = 0;
        cand = held = env = ceil_;
    }
    delay = d;
    attCoef = t > 0.0 ? std::exp2(kLog2Hundredth / (t * sr)) : 0.0;
    par[6] = (float)((double)(float)d * kMilli);
}

void PeakLimiter::init(double rate) {
    sr = rate;
    holdCnt = 0; wr = 0;
    attCoef = relCoef = 0; ceil_ = cand = held = env = 0;
    gainFac = 1.0; meter[0] = meter[1] = 0;
    std::memset(bufL, 0, sizeof bufL); std::memset(bufR, 0, sizeof bufR);
    for (int i = 0; i < 6; ++i) par[i] = 0;
    for (bool &f : dirty) f = false;
    delay = 0; holdLen = 0; bufLen = 10;
    par[6] = 0;
    reset();
}

void PeakLimiter::reset() {
    gainFac = 1.0; meter[0] = meter[1] = 0;
    holdCnt = 0; wr = 0;
    ceil_ = (double)dbToLin(-0.1f);
    cand = held = env = ceil_;
    std::memset(bufL, 0, sizeof bufL); std::memset(bufR, 0, sizeof bufR);
    in[0] = in[1] = out[0] = out[1] = 0;
    dirty[0] = false;
    double att = (double)(par[5] * par[0]);
    setDelay(att);
    float rel = par[4] * par[1];
    float hold = par[3] * par[2];
    holdLen = (int)(unsigned)(sr * (double)hold);
    dirty[1] = dirty[2] = dirty[3] = dirty[4] = false;
    relCoef = rel > 0.0f ? std::exp2(kLog2Hundredth / (sr * (double)rel)) : 0.0;
    dirty[5] = false;
    int n = (int)(sr * (double)par[5]);
    bufLen = n < 10 ? 10 : (n > 4000 ? 4000 : n);
    setDelay(att);
    dirty[6] = false;
}

void PeakLimiter::update(int i) {
    dirty[i] = false;
    switch (i) {
    case 1: case 4: {
        float rel = par[4] * par[1];
        relCoef = rel > 0.0f ? std::exp2(kLog2Hundredth / (sr * (double)rel)) : 0.0;
        break;
    }
    case 0:
        setDelay((double)(par[5] * par[0]));
        break;
    case 2: case 3:
        holdLen = (int)(unsigned)(sr * (double)(par[3] * par[2]));
        break;
    case 5: {
        int n = (int)(sr * (double)par[5]);
        bufLen = n < 10 ? 10 : (n > 4000 ? 4000 : n);
        setDelay((double)(par[0] * par[5]));
        break;
    }
    default: break;
    }
}

void PeakLimiter::process() {
    for (int i = 0; i < 7; ++i)
        if (dirty[i]) update(i);
    if (delay == 0) { out[0] = in[0]; out[1] = in[1]; return; }

    const double c = ceil_;
    float xl = (float)(c * (double)in[0]);
    float xr = (float)(c * (double)in[1]);
    in[0] = xl; in[1] = xr;
    double p = std::fmax(c, (double)std::fmax(std::fabs(xr), std::fabs(xl)));

    if (p > held) {
        holdCnt = 0; held = p; cand = c;
    } else {
        if (p > cand) cand = p;
        if (++holdCnt >= holdLen) { holdCnt = 0; held = cand; cand = c; }
    }
    if (held != env) {
        double k = held > env ? attCoef : relCoef;
        double step = k * (env - held);
        if (std::fabs(step) < kTiny) step = -0.0;
        env = held + step;
        gainFac = c / env;
    }

    int idx = wr - delay;
    if (idx < 0) idx += bufLen;
    float yl = bufL[idx], yr = bufR[idx];
    bufL[wr] = xl; bufR[wr] = xr;
    wr = (wr + 1) % bufLen;

    float ol = (float)(gainFac * (double)yl);
    float orr = (float)(gainFac * (double)yr);
    ol = ol > 1.0f ? 1.0f : (ol >= -1.0f ? ol : -1.0f);   // NaN -> -1 like the original
    orr = orr > 1.0f ? 1.0f : (orr >= -1.0f ? orr : -1.0f);
    float d0 = std::fabs(yl - ol), d1 = std::fabs(yr - orr);
    if (d0 > meter[0]) meter[0] = d0;
    if (d1 > meter[1]) meter[1] = d1;
    out[0] = ol; out[1] = orr;
}

} // namespace sf
