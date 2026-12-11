// Shared building blocks for the ECHO / CHORUS / HAAS reference (SpaceFields 1.7.1).
// Written from spec/echo.md, spec/chorus.md, spec/haas.md (our own code, not a transcription).
// Everything lives in namespace sf::xd and is inline, so it can sit next to other analysts' files
// (e.g. a separate impl/delay.hpp for module type 11) without symbol clashes.
// Compile with -ffp-contract=off: every fused operation of the original is an explicit std::fma.
#pragma once
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>

namespace sf {
namespace xd {

// libm wrappers. The binary calls Apple's __exp10 (double) and __exp10f (float).
inline double exp10d(double x) {
#if defined(__APPLE__)
    return __exp10(x);
#else
    return std::pow(10.0, x);  // only ever called with 0 in the shipped configuration -> exactly 1
#endif
}
inline float exp10f_(float x) {
#if defined(__APPLE__)
    return __exp10f(x);
#else
    return std::pow(10.0f, x);
#endif
}

// Float -> int conversions with ARM semantics.
inline int32_t cvt_zs(float v) {  // fcvtzs w, s : truncate, saturate, NaN -> 0
    if (v != v) return 0;
    if (v >= 2147483648.0f) return INT32_MAX;
    if (v < -2147483648.0f) return INT32_MIN;
    return (int32_t)v;
}
inline int32_t cvt_zs(double v) {  // fcvtzs w, d
    if (v != v) return 0;
    if (v >= 2147483648.0) return INT32_MAX;
    if (v < -2147483648.0) return INT32_MIN;
    return (int32_t)v;
}
inline int32_t cvt_as(float v) {  // fcvtas w, s : round to nearest, ties away from zero
    if (v != v) return 0;
    if (v >= 2147483648.0f) return INT32_MAX;
    if (v < -2147483648.0f) return INT32_MIN;
    return (int32_t)std::lround(v);
}
inline uint32_t cvt_au(float v) {  // fcvtau w, s : round to nearest ties away, unsigned, saturating
    if (!(v > 0.0f)) return 0;
    if (v >= 4294967296.0f) return UINT32_MAX;
    return (uint32_t)std::llround((double)v);
}
inline uint32_t cvt_zu(double v) {  // fcvtzu w, d
    if (!(v > 0.0)) return 0;
    if (v >= 4294967296.0) return UINT32_MAX;
    return (uint32_t)v;
}

// 4-point, 2nd-order "optimal" polynomial interpolator (z-form, x centred at 1/2), all arithmetic in
// double except the four float sums/differences and z. Arguments in the order the original passes
// them: n = newest point, p0, p1, p2 = successively older points; frac in [0,1) moves from p0 to p1.
inline float interp4(float n, float p0, float p1, float p2, float frac) {
    static const double C2E1 = -0x1.b51feb59f1b40p-3;  // -0.21343978756177684
    static const double C2E2 = 0x1.b44c2ed58d615p-3;   //  0.21303593243799016
    static const double C1O1 = 0x1.0b87dd8b9185cp-2;   //  0.26126047291143606
    static const double C1O2 = 0x1.fb78b0712f98cp-3;   //  0.24778879018226652
    static const double C0E1 = 0x1.b181b3751e11ep-2;   //  0.42334633257225274
    static const double C0E2 = 0x1.3a1c7c4198718p-4;   //  0.07668732202139628
    float zf = frac + -0.5f;
    double e1 = (double)(float)(p1 + p0);
    double e2 = (double)(float)(p2 + n);
    double z = (double)zf;
    double o1 = (double)(float)(p1 - p0);
    double o2 = (double)(float)(p2 - n);
    double c2 = std::fma(e2, C2E2, e1 * C2E1);
    double c1 = std::fma(o2, C1O2, o1 * C1O1);
    double t = std::fma(c2, z, c1);
    double c0 = std::fma(e2, C0E2, e1 * C0E1);
    return (float)std::fma(t, z, c0);
}

// Read the four interpolation points backwards from index r in a ring of size N, as the original
// does (r, r-1, r-2, r-3 with wrap at 0 -> N-1).
inline void read4(const float *buf, int N, int r, float &n, float &p0, float &p1, float &p2) {
    n = buf[r];
    int i = (r == 0) ? N : r;
    p0 = buf[i - 1];
    i = (i - 1 == 0) ? N : i - 1;
    p1 = buf[i - 1];
    i = (i - 1 == 0) ? N : i - 1;
    p2 = buf[i - 1];
}

// ---------------------------------------------------------------------------------------------
// DelayUnit: the engine's DELAY module (type 11) as embedded in CHORUS and HAAS.
// Ports: IN (in), TAP0 (out); controls 0 RATE0 (fraction of the buffer), 1 ATT0, 2 RATT0, 3 @BUFTIME.
struct DelayUnit {
    double sr = 0;
    float maxTime = 0;  // seconds, (N-5)/sr
    float frac = 0;
    float gain = 0;     // 1 - ATT0
    int rd = 0, wr = 0, N = 0;
    std::vector<float> buf;
    uint8_t flag[4] = {0, 0, 0, 0};
    float in = 0, out = 0;
    float ctl[4] = {0, 0, 0, 0};

    void init(double rate) {
        sr = rate;
        maxTime = frac = gain = 0;
        rd = wr = N = 0;
        buf.clear();
        std::memset(flag, 0, sizeof flag);
        for (float &c : ctl) c = 0;
        reset();
    }
    void setControl(int i, float v) {
        if (ctl[i] == v) return;
        ctl[i] = v;
        flag[i] = 1;
    }
    void prepare(double rate) {
        if (sr == rate) return;
        sr = rate;
        reset();
    }
    // delay length (integer part, fractional part) from RATE0/RATT0
    void timeToSamples(int &D, float &fr) const {
        float t = ctl[0] * maxTime;
        double td = (double)t;
        float t2 = (float)std::fma(-(double)ctl[2], td, td);  // t - RATT0*t, fused
        double s = sr * (double)t2;
        D = cvt_zs((float)s);
        fr = (float)(s - (double)D);
    }
    void realloc() {
        int n = cvt_zs((float)(sr * (double)ctl[3])) + 5;
        if (n == N) return;
        N = n;
        frac = 0;
        rd = wr = 0;
        buf.assign((size_t)N, 0.0f);
        maxTime = (float)((double)(float)(N - 5) / sr);
    }
    void reset() {
        in = out = 0;
        wr = 0;
        if (!buf.empty()) std::fill(buf.begin(), buf.end(), 0.0f);
        flag[0] = flag[1] = 0;
        int D;
        float fr;
        timeToSamples(D, fr);
        flag[2] = 0;
        frac = fr;
        gain = 1.0f - ctl[1];
        rd = wr - D;
        if (rd < 0) rd += N;
        flag[3] = 0;
        realloc();
    }
    void handle(int i) {
        flag[i] = 0;
        if (i == 0 || i == 2) {
            int D;
            timeToSamples(D, frac);
            rd = wr - D;
            if (rd < 0) rd += N;
        } else if (i == 1) {
            gain = 1.0f - ctl[1];
        } else if (i == 3) {
            realloc();
        }
    }
    void process() {
        for (int i = 0; i < 4; i++)
            if (flag[i]) handle(i);
        buf[wr] = in;
        wr = (wr + 1 == N) ? 0 : wr + 1;
        float n, p0, p1, p2;
        read4(buf.data(), N, rd, n, p0, p1, p2);
        out = gain * interp4(n, p0, p1, p2, frac);
        rd = (rd + 1 == N) ? 0 : rd + 1;
    }
};

// ---------------------------------------------------------------------------------------------
// LR4: 4th-order Linkwitz-Riley (squared 2nd-order Butterworth) low/high pass, direct form I in
// double. Controls: 0 FREQ (exponent, normalised), 1 FMIN (Hz), 2 FMAX (Hz).
// f = max(fmin * 10^(FREQ/k), 1), k = 1/log10(fmax/fmin) when 0 < fmin < fmax, else 1.
struct LR4 {
    bool highpass = false;
    double sr = 0, fmin = 0, fmax = 0, k = 1.0;
    double a[4] = {0, 0, 0, 0};  // a1..a4 (subtracted)
    double b[3] = {0, 0, 0};     // b0 (= b4), b1 (= b3), b2
    double x[4] = {0, 0, 0, 0};  // x[n-1] .. x[n-4]
    double y[4] = {0, 0, 0, 0};  // y[n-1] .. y[n-4]
    uint8_t flag[3] = {0, 0, 0};
    float in = 0, out = 0;
    float ctl[3] = {0, 0, 0};

    void init(double rate, bool hp) {
        highpass = hp;
        sr = rate;
        fmin = 0;
        fmax = 0;
        k = 1.0;
        std::memset(flag, 0, sizeof flag);
        for (float &c : ctl) c = 0;
        for (double &c : a) c = 0;
        for (double &c : b) c = 0;
        reset();
    }
    void setControl(int i, float v) {
        if (ctl[i] == v) return;
        ctl[i] = v;
        flag[i] = 1;
    }
    void prepare(double rate) {
        if (sr == rate) return;
        sr = rate;
        reset();
    }
    void reset() {
        in = out = 0;
        for (double &v : x) v = 0;
        for (double &v : y) v = 0;
        flag[0] = 0;
        // (the original computes the coefficients here too; the two handler calls below overwrite them)
        handle(1);
        handle(2);
    }
    void design(double fm, double kk) {
        double f = exp10d((double)ctl[0] / kk) * fm;
        f = std::fmax(f, 1.0);                       // fmaxnm
        double w = f * 0x1.921fb54442d18p+2;         // 2*pi*f
        double w2 = w * w;
        double w4 = w2 * w2;
        double t = std::tan(f * 0x1.921fb54442d18p+1 / sr);  // tan(pi*f/sr)
        double K = w / t;
        double K2 = K * K;
        double K4 = K2 * K2;
        double r = f * 0x1.1c5831add62e4p+3;         // 2*pi*sqrt(2)*f
        double p3 = (r * w2) * K;                    // sqrt2 w^3 K
        double p1 = (r * K) * K2;                    // sqrt2 w K^3
        double m = K2 * w2;
        double s5 = (p1 + p1) + (p3 + p3);
        double s7 = std::fma(m, 4.0, K4 + w4);
        double g = 1.0 / (s7 + s5);
        a[0] = (((w4 - (p1 + K4)) + p3) * 4.0) * g;
        double w4x6 = w4 * 6.0;
        if (!highpass) {
            double q = std::fma(m, -8.0, w4x6);
            q = std::fma(K4, 6.0, q);
            a[1] = q * g;
        } else {
            double q = std::fma(m, -8.0, w4x6);
            q = q + K4 * 6.0;
            a[1] = q * g;
        }
        a[2] = (((p1 + w4) - (K4 + p3)) * 4.0) * g;
        a[3] = (s7 - s5) * g;
        if (!highpass) {
            b[0] = w4 * g;
            b[1] = (w4 * 4.0) * g;
            b[2] = w4x6 * g;
        } else {
            b[0] = K4 * g;
            b[1] = (K4 * -4.0) * g;
            b[2] = (K4 * 6.0) * g;
        }
    }
    void handle(int i) {
        flag[i] = 0;
        if (i == 1 || i == 2) {
            float lo = ctl[1], hi = ctl[2];
            fmin = (double)lo;
            fmax = (double)hi;
            double kk = 1.0;
            if (lo > 0.0f && hi > lo) kk = 1.0 / std::log10(fmax / fmin);
            k = kk;
            design(fmin, kk);
        } else if (i == 0) {
            design(fmin, k);
        }
    }
    void process() {
        for (int i = 0; i < 3; i++)
            if (flag[i]) handle(i);
        double x0 = (double)in;
        double fb = y[0] * a[0];
        fb = std::fma(y[1], a[1], fb);
        fb = std::fma(y[2], a[2], fb);
        fb = std::fma(y[3], a[3], fb);
        double ff = std::fma(x[2] + x[0], b[1], x[1] * b[2]);
        ff = std::fma(x[3] + x0, b[0], ff);
        double yn = ff - fb;
        x[3] = x[2];
        x[2] = x[1];
        x[1] = x[0];
        x[0] = x0;
        y[3] = y[2];
        y[2] = y[1];
        y[1] = y[0];
        y[0] = yn;
        out = (float)yn;
    }
};

}  // namespace xd
}  // namespace sf
