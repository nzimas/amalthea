// PEQ2 reference, written from spec/peq2.md. Compile with -ffp-contract=off.
#include "peq2.hpp"

#include <cmath>
#include <cstring>

#if defined(__APPLE__)
#include <math.h>
#endif

namespace sf {

namespace {

float exp10f_(float x) {
#if defined(__APPLE__)
    return __exp10f(x);
#else
    return (float)std::pow(10.0, (double)x);
#endif
}
void sincosf_(float x, float &s, float &c) {
#if defined(__APPLE__)
    __float2 r = __sincosf_stret(x);
    s = r.__sinval;
    c = r.__cosval;
#else
    s = (float)std::sin((double)x);
    c = (float)std::cos((double)x);
#endif
}
float log10f_(float x) {
#if defined(__APPLE__)
    return log10f(x);
#else
    return (float)std::log10((double)x);
#endif
}
int roundAway(float v) {  // fcvtas
    if (v != v) return 0;
    if (v >= 2147483648.0f) return 0x7fffffff;
    if (v < -2147483648.0f) return (int)0x80000000;
    return (int)std::lround(v);
}

const double TWO_PI = 0x1.921fb54442d18p+2;
const double DB40 = 0x1.999999999999ap-6;  // 0.025
// Presets 1..4 (index 0 is a placeholder the code never uses for coefficients).
const double PRESET_DB[5] = {0.0, -4.0, -5.5, -7.5, -10.0};
const double PRESET_F[5] = {1000.0, 1250.0, 800.0, 630.0, 500.0};
const double PRESET_Q[5] = {1.0, 0x1.116872b020c4ap-2, 0x1.9db22d0e56042p-2, 0x1.05a1cac083127p-1,
                            0x1.55810624dd2f2p-1};  // 1, 0.267, 0.404, 0.511, 0.667
const double PRESET_OUT[5] = {1.0, 0x1.547ae147ae148p+0, 0x1.5c28f5c28f5c3p+0, 0x1.6b851eb851eb8p+0,
                              0x1.7ae147ae147aep+0};  // 1, 1.33, 1.36, 1.42, 1.48

}  // namespace

// RBJ peaking EQ, normalised by a0, in double with the original's fused operations.
void Peq2::design(double f, double q, double a) {
    float s, c;
    sincosf_((float)((f * TWO_PI) / sr), s, c);
    double alpha = (double)s / (q + q);
    double t = alpha * a;
    double cm2 = (double)c * -2.0;
    double u = alpha / a;
    double n = 1.0 / (u + 1.0);
    b0 = std::fma(t, n, n);
    b1 = cm2 * n;
    b2 = std::fma(-t, n, n);
    a1 = b1;
    a2 = std::fma(-u, n, n);
}

void Peq2::fromGain() {
    float db = std::fma(ctl[MGMAX] - ctl[MGMIN], ctl[MGAIN], ctl[MGMIN]);
    A = (double)exp10f_((float)((double)db * DB40));
    design(freq, Q, A);
}

void Peq2::fromFreq() {
    double f = fmin * (double)exp10f_((float)((double)ctl[MFREQ] / kf));
    freq = std::fmax(f, 1.0);
    design(freq, Q, A);
}

void Peq2::fromQ() {
    float q = std::fma(ctl[MQMAX] - ctl[MQMIN], ctl[MQ], ctl[MQMIN]);
    Q = (q > 0.0f) ? (double)q : 1.0;
    design(freq, Q, A);
}

void Peq2::fromRange() {
    float lo = ctl[MFMIN], hi = ctl[MFMAX];
    fmin = (double)lo;
    fmax = (double)hi;
    kf = 1.0;
    if (lo > 0.0f && hi > lo) kf = 1.0 / (double)log10f_(hi / lo);
    double f = (double)exp10f_((float)((double)ctl[MFREQ] / kf)) * fmin;
    freq = std::fmax(f, 1.0);
    design(freq, Q, A);
}

void Peq2::update(int i) {
    dirty[i] = false;
    switch (i) {
    case MGAIN: case MGMIN: case MGMAX: fromGain(); return;
    case MFREQ: fromFreq(); return;
    case MQ: case MQMIN: case MQMAX: fromQ(); return;
    case MFMIN: case MFMAX: fromRange(); return;
    case MODE: {
        int r = roundAway(ctl[MODE] * 10.0f);
        int m = r < 4 ? r : 4;
        if (mode == m) return;
        mode = m;
        if (r < 1) {
            // Parametric (or negative MODE): coefficients from the stored state. The output gain is
            // read from the table at index m; a negative m would read before the table in the
            // original - not reachable from the UI. Index clamped here.
            design(freq, Q, A);
            outGain = PRESET_OUT[m < 0 ? 0 : m];
        } else {
            double a = (double)exp10f_((float)(PRESET_DB[m] * DB40));
            design(PRESET_F[m], PRESET_Q[m], a);  // freq/Q/A members are NOT updated
            outGain = PRESET_OUT[m];
        }
        return;
    }
    default: return;
    }
}

void Peq2::reset() {
    in[0] = in[1] = out[0] = out[1] = 0;
    for (double &z : zL) z = 0;
    for (double &z : zR) z = 0;
    // The original's reset walks the ports in a fixed order (it does not look at the flags):
    dirty[MGAIN] = false; fromGain();
    dirty[MFREQ] = false; fromFreq();
    dirty[MQ] = false; fromQ();
    update(MODE);
    dirty[MGMIN] = false; fromGain();
    dirty[MGMAX] = false; fromGain();
    update(MFMIN);
    update(MFMAX);
    dirty[MQMIN] = dirty[MQMAX] = false; fromQ();
}

void Peq2::init(double rate) {
    sr = rate;
    mode = 0;
    fmin = 1.0; fmax = 2.0;
    kf = freq = A = Q = outGain = 1.0;
    b0 = b1 = b2 = a1 = a2 = 0;
    for (int i = 0; i < NCTL; ++i) { dirty[i] = false; ctl[i] = 0; }
    reset();
}

void Peq2::prepare(double rate) {
    if (sr == rate) return;
    sr = rate;
    reset();
}

void Peq2::setControl(int i, float v) {
    if (ctl[i] == v) return;
    ctl[i] = v;
    dirty[i] = true;
}

void Peq2::config(const char *name, float v) {
    static const char *names[NCTL] = {"MGAIN", "MFREQ", "MQ", "MODE", "@MGMIN",
                                      "@MGMAX", "@MFMIN", "@MFMAX", "@MQMIN", "@MQMAX"};
    for (int i = 0; i < NCTL; ++i)
        if (!std::strcmp(name, names[i])) setControl(i, v);
}

void Peq2::process() {
    for (int i = 0; i < NCTL; ++i)
        if (dirty[i]) update(i);
    double xl = (double)in[0], xr = (double)in[1];
    // left
    double accL = b0 * xl;
    double fbL = std::fma(zL[3], a2, zL[2] * a1);
    accL = std::fma(zL[0], b1, accL);
    accL = std::fma(zL[1], b2, accL);
    double yl = accL - fbL;
    zL[1] = zL[0]; zL[0] = xl; zL[3] = zL[2]; zL[2] = yl;
    // right
    double accR = b0 * xr;
    double fbR = std::fma(zR[3], a2, zR[2] * a1);
    accR = std::fma(zR[0], b1, accR);
    accR = std::fma(zR[1], b2, accR);
    double yr = accR - fbR;
    zR[1] = zR[0]; zR[0] = xr; zR[3] = zR[2]; zR[2] = yr;
    out[0] = (float)(outGain * yl);
    out[1] = (float)(outGain * yr);
}

}  // namespace sf
