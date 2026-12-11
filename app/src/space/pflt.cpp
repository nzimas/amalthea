// SpaceFields PFLT (type 16) reference, written from spec/pflt.md.
// Build: clang++ -std=c++17 -O2 -ffp-contract=off -c pflt.cpp
#include "pflt.hpp"
#include <cmath>
#include <cstring>

namespace sf {

namespace {

const double kTwoPi     = 0x1.921fb54442d18p+2;   // 6.283185307179586
const double kPi        = 0x1.921fb54442d18p+1;   // 3.141592653589793
const double kTwoPiRt2  = 0x1.1c5831add62e4p+3;   // 8.885765876316732 (2*pi*sqrt 2)
const double kResToQ    = 0x1.14bc6a7ef9db2p+1;   // 2.162
const double kHalfLn2   = 0x1.62e42fefa39efp-2;   // 0.34657359027997264
const double kBwScale   = 0x1.599999999999ap+1;   // 2.7
const double kBwBase    = 0x1.3333333333333p-2;   // 0.3

inline double exp10d(double v) {
#ifdef __APPLE__
    return __exp10(v);
#else
    return std::pow(10.0, v);  // not guaranteed bit-identical to Apple's __exp10
#endif
}

inline void sinCos(double w, double &s, double &c) {
#ifdef __APPLE__
    __double2 r = __sincos_stret(w);
    s = r.__sinval;
    c = r.__cosval;
#else
    s = std::sin(w);
    c = std::cos(w);
#endif
}

// min/max -> span (1/log10(max/min)), shared by every filter class.
inline void rangeFrom(float lo, float hi, double &fmin, double &fmax, double &span) {
    fmin = (double)lo;
    fmax = (double)hi;
    span = 1.0;
    if (lo > 0.0f && hi > lo)
        span = 1.0 / std::log10(fmax / fmin);
}

// Same rounding as the original's float->int helper: (TYPE * 10f), round half away from zero.
inline int roundTen(float v) { return (int)std::lround(v * 10.0f); }

} // namespace

// ---------------------------------------------------------------- Lr4 (classes A and B)

void Lr4::init(double rate, bool hp) {
    highpass = hp;
    sr = rate;
    fmin = fmax = 0;
    span = 1.0;
    std::memset(dirty, 0, sizeof dirty);
    std::memset(p, 0, sizeof p);
    std::memset(c, 0, sizeof c);
    reset();
}

void Lr4::prepare(double rate) {
    if (sr == rate) return;
    sr = rate;
    reset();
}

void Lr4::set(int i, float v) {
    if (p[i] == v) return;
    p[i] = v;
    dirty[i] = 1;
}

void Lr4::reset() {
    in = out = 0;
    for (int i = 0; i < 4; i++) x[i] = y[i] = 0;
    dirty[0] = 0;
    // The original computes coefficients once with the old range and then runs the range update
    // twice; only the last computation survives.
    update(1);
    update(2);
}

void Lr4::update(int i) {
    dirty[i] = 0;
    if (i == 1 || i == 2) rangeFrom(p[1], p[2], fmin, fmax, span);
    else if (i != 0) return;
    coeffs();
}

void Lr4::coeffs() {
    double fc = std::fmax(exp10d((double)p[0] / span) * fmin, 1.0);
    double a = fc * kTwoPi;
    double a2 = a * a;
    double a4 = a2 * a2;
    double w = a / std::tan(fc * kPi / sr);
    double w2 = w * w;
    double w4 = w2 * w2;
    double k = fc * kTwoPiRt2;
    double P = (k * a2) * w;
    double Q = (k * w) * w2;
    double R = w2 * a2;
    double twoP = P + P, twoQ = Q + Q;
    double S = std::fma(R, 4.0, w4 + a4);
    double odd = twoQ + twoP;
    double inv = 1.0 / (S + odd);
    c[0] = (((a4 - (Q + w4)) + P) * 4.0) * inv;
    double mid = std::fma(R, -8.0, a4 * 6.0);
    if (highpass) mid = mid + w4 * 6.0;
    else          mid = std::fma(w4, 6.0, mid);
    c[1] = mid * inv;
    c[2] = (((Q + a4) - (w4 + P)) * 4.0) * inv;
    c[3] = (S - odd) * inv;
    if (highpass) {
        c[4] = w4 * inv;
        c[5] = (w4 * -4.0) * inv;
        c[6] = (w4 * 6.0) * inv;
    } else {
        c[4] = a4 * inv;
        c[5] = (a4 * 4.0) * inv;
        c[6] = (a4 * 6.0) * inv;
    }
}

void Lr4::process() {
    for (int i = 0; i < 3; i++)
        if (dirty[i]) update(i);
    double xn = (double)in;
    double num = x[1] * c[6];
    double fb = y[0] * c[0];
    double e13 = x[2] + x[0];
    double e04 = x[3] + xn;
    fb = std::fma(y[1], c[1], fb);
    fb = std::fma(y[2], c[2], fb);
    fb = std::fma(y[3], c[3], fb);
    num = std::fma(e13, c[5], num);
    num = std::fma(e04, c[4], num);
    double yn = num - fb;
    x[3] = x[2]; x[2] = x[1]; x[1] = x[0]; x[0] = xn;
    y[3] = y[2]; y[2] = y[1]; y[1] = y[0]; y[0] = yn;
    out = (float)yn;
}

// ---------------------------------------------------------------- Biquad2 (classes C, D, E, F)

void Biquad2::init(double rate, Kind k) {
    kind = k;
    sr = rate;
    single = false;
    fmin = fmax = 0;
    span = 1.0;
    q = (k == BP || k == NOTCH) ? 0.1 : 1.0;
    b0 = b1 = b2 = a1 = a2 = 0;
    std::memset(p, 0, sizeof p);
    std::memset(dirty, 0, sizeof dirty);
    reset();
}

void Biquad2::prepare(double rate) {
    if (sr == rate) return;
    sr = rate;
    reset();
}

void Biquad2::set(int i, float v) {
    if (p[i] == v) return;
    p[i] = v;
    dirty[i] = 1;
}

void Biquad2::reset() {
    in = out = 0;
    for (int i = 0; i < 4; i++) s1[i] = s2[i] = 0;
    // Net effect of the original sequence: resonance, range, (LP only) POLE3, then coefficients.
    update(1);
    update(2);
    update(3);
    dirty[0] = 0;
    if (kind == LP) update(4);
    else dirty[4] = 0;
}

void Biquad2::update(int i) {
    dirty[i] = 0;
    if (i == 1) {
        if (kind == LP || kind == HP) {
            q = std::fma((double)p[1], kResToQ, 1.0);
        } else {
            float arg = (float)std::fma((double)p[1], -9.0, 10.0);
            float u = 1.0f - log10f(arg);
            q = std::fma((double)u, kBwScale, kBwBase);
        }
    } else if (i == 2 || i == 3) {
        rangeFrom(p[2], p[3], fmin, fmax, span);
    } else if (i == 4) {
        if (kind == LP) single = p[4] > 0.0f;
        return;
    } else if (i != 0) {
        return;
    }
    coeffs();
}

// The last few coefficient sets worked out (the plug-in's stereo filters ask for the same one twice a sample): the same
// inputs give the same coefficients, so a set already worked out is taken as it is.
namespace {
struct CoeffMemo {
    double p0 = -1, span = 0, fmin = 0, q = 0, sr = 0;
    int kind = -1;
    double b0 = 0, b1 = 0, b2 = 0, a1 = 0, a2 = 0;
};
thread_local CoeffMemo tMemo[4];
thread_local int tMemoNext = 0;
}  // namespace
void Biquad2::coeffs() {
    const double p0 = (double)p[0];
    for (const CoeffMemo &m : tMemo)
        if (m.kind == (int)kind && m.p0 == p0 && m.span == span && m.fmin == fmin && m.q == q && m.sr == sr) {
            b0 = m.b0; b1 = m.b1; b2 = m.b2; a1 = m.a1; a2 = m.a2;
            return;
        }
    coeffsWork();
    CoeffMemo &m = tMemo[tMemoNext];
    tMemoNext = (tMemoNext + 1) & 3;
    m.kind = (int)kind; m.p0 = p0; m.span = span; m.fmin = fmin; m.q = q; m.sr = sr;
    m.b0 = b0; m.b1 = b1; m.b2 = b2; m.a1 = a1; m.a2 = a2;
}

void Biquad2::coeffsWork() {
    double fc = exp10d((double)p[0] / span) * fmin;
    double wHz = (fc < 1.0) ? kTwoPi : fc * kTwoPi;
    double w = wHz / sr;
    double s, c;
    sinCos(w, s, c);
    if (kind == LP || kind == HP) {
        double alpha = s / (q + q);
        double a0 = alpha + 1.0;
        if (kind == LP) {
            double om = 1.0 - c;
            b1 = om / a0;
            b0 = (om * 0.5) / a0;
        } else {
            double op = c + 1.0;
            b1 = -op / a0;
            b0 = (op * 0.5) / a0;
        }
        b2 = b0;
        a1 = (c * -2.0) / a0;
        a2 = (1.0 - alpha) / a0;
    } else {
        double alpha = s * std::sinh(((q * kHalfLn2) * w) / s);
        double inv = 1.0 / (alpha + 1.0);
        double m2c = (c * -2.0) * inv;
        if (kind == BP) {
            b0 = alpha * inv;
            b1 = 0.0;
            b2 = -(alpha * inv);
        } else {
            b0 = inv;
            b1 = m2c;
            b2 = inv;
        }
        a1 = m2c;
        a2 = std::fma(-alpha, inv, inv);
    }
}

void Biquad2::process() {
    for (int i = 0; i < 5; i++)
        if (dirty[i]) update(i);
    double xn = (double)in;
    double fb = std::fma(s1[3], a2, s1[2] * a1);
    double ff = std::fma(s1[0], b1, b0 * xn);
    ff = std::fma(s1[1], b2, ff);
    double y1 = ff - fb;
    s1[1] = s1[0]; s1[0] = xn;
    s1[3] = s1[2]; s1[2] = y1;
    if (single) { out = (float)y1; return; }
    fb = std::fma(s2[3], a2, s2[2] * a1);
    ff = std::fma(s2[0], b1, y1 * b0);
    ff = std::fma(s2[1], b2, ff);
    double y2 = ff - fb;
    s2[1] = s2[0]; s2[0] = y1;
    s2[3] = s2[2]; s2[2] = y2;
    out = (float)y2;
}

// ---------------------------------------------------------------- SlotSwitch

void SlotSwitch::init(double rate) {
    sr = rate;
    cur = 0; next = -1; queued = -1;
    inc = (float)(1.0 / rate);
    active = startFlag = false;
    in[0] = in[1] = out[0] = out[1] = 0;
    fade = 0;
    std::memset(sIn, 0, sizeof sIn);
    std::memset(sOut, 0, sizeof sOut);
}

void SlotSwitch::setFadeTime(float seconds) { inc = (float)(1.0 / (sr * (double)seconds)); }

void SlotSwitch::reset() {
    active = startFlag = false;
    in[0] = in[1] = out[0] = out[1] = 0;
    fade = 0;
    if (queued != -1) { cur = queued; queued = -1; next = -1; }
    else if (next != -1) { cur = next; next = -1; }
    std::memset(sIn, 0, sizeof sIn);
    std::memset(sOut, 0, sizeof sOut);
}

void SlotSwitch::prepare(double rate) {   // note: inc is NOT recomputed
    if (sr == rate) return;
    sr = rate;
    reset();
}

void SlotSwitch::select(int slot) {
    if ((unsigned)slot > 9u) return;
    if (next != -1) {
        queued = (next == slot) ? -1 : slot;
        return;
    }
    if (cur == slot) return;
    next = slot;
    active = startFlag = true;
    fade = 0;
    for (int ch = 0; ch < 2; ch++) sIn[ch][slot] = sOut[ch][slot] = 0;
}

void SlotSwitch::process() {
    if (!active) {
        for (int ch = 0; ch < 2; ch++) {
            sIn[ch][cur] = in[ch];
            out[ch] = sOut[ch][cur];
        }
        return;
    }
    startFlag = false;
    float f = fade;
    for (int ch = 0; ch < 2; ch++)
        sIn[ch][cur] = (float)std::fma(-(double)f, (double)in[ch], (double)in[ch]);
    for (int ch = 0; ch < 2; ch++) sIn[ch][next] = f * in[ch];
    double keep = 1.0 - (double)f;
    for (int ch = 0; ch < 2; ch++)
        out[ch] = (float)std::fma(keep, (double)sOut[ch][cur], (double)(sOut[ch][next] * f));
    float nf = inc + f;
    fade = nf;
    if (nf >= 1.0f) {
        fade = 0;
        cur = next;
        if (queued != -1) { next = queued; queued = -1; startFlag = true; }
        else { next = -1; active = false; }
    }
}

// ---------------------------------------------------------------- Pflt

void Pflt::init(double rate) {
    sr = rate;
    type = 0;
    std::memset(dirty, 0, sizeof dirty);
    in[0] = in[1] = out[0] = out[1] = 0;
    std::memset(ctl, 0, sizeof ctl);
    sw.init(rate);
    sw.setFadeTime(1.0f);
    for (int ch = 0; ch < 2; ch++) {
        lr4lp[ch].init(rate, false);
        lr4hp[ch].init(rate, true);
        lp[ch].init(rate, Biquad2::LP);
        hp[ch].init(rate, Biquad2::HP);
        bp[ch].init(rate, Biquad2::BP);
        notch[ch].init(rate, Biquad2::NOTCH);
    }
    reset();
}

void Pflt::setControl(int i, float v) {
    if (i < 0 || i > 9 || ctl[i] == v) return;
    ctl[i] = v;
    dirty[i] = 1;
}

void Pflt::config(const char *name, float v) {
    static const char *names[10] = {"FREQ0", "FREQ1", "RES0", "RES1", "TYPE",
                                    "@FREQ0MIN", "@FREQ0MAX", "@FREQ1MIN", "@FREQ1MAX", "@POLE3"};
    for (int i = 0; i < 10; i++)
        if (std::strcmp(name, names[i]) == 0) { setControl(i, v); return; }
}

void Pflt::apply(int i) {
    dirty[i] = 0;
    switch (i) {
    case 0:
    case 1: {
        int ch = i;
        float f = ctl[i], g = 1.0f - f;
        lr4hp[ch].set(0, f);
        lr4lp[ch].set(0, g);
        lp[ch].set(0, g);
        hp[ch].set(0, f);
        bp[ch].set(0, g);
        notch[ch].set(0, g);
        break;
    }
    case 2:
    case 3: {
        int ch = i - 2;
        float r = ctl[i];
        lp[ch].set(1, r);
        hp[ch].set(1, r);
        bp[ch].set(1, 1.0f - r);
        notch[ch].set(1, r);
        break;
    }
    case 4:
        type = roundTen(ctl[4]);
        sw.select(type);
        break;
    case 5:
    case 6: {
        int k = i - 4;  // Lr4 index 1/2, biquad index 2/3
        for (int ch = 0; ch < 2; ch++) {
            lr4hp[ch].set(k, ctl[i]);
            lp[ch].set(k + 1, ctl[i]);
            hp[ch].set(k + 1, ctl[i]);
        }
        break;
    }
    case 7:
    case 8: {
        int k = i - 6;
        for (int ch = 0; ch < 2; ch++) {
            lr4lp[ch].set(k, ctl[i]);
            bp[ch].set(k + 1, ctl[i]);
            notch[ch].set(k + 1, ctl[i]);
        }
        break;
    }
    case 9:
        for (int ch = 0; ch < 2; ch++) {
            lp[ch].set(4, ctl[9]);
            hp[ch].set(4, ctl[9]);
            bp[ch].set(4, ctl[9]);
            notch[ch].set(4, ctl[9]);
        }
        break;
    }
}

void Pflt::reset() {
    in[0] = in[1] = out[0] = out[1] = 0;
    for (int i = 0; i < 10; i++) apply(i);
    sw.reset();
    for (int ch = 0; ch < 2; ch++) {
        lr4lp[ch].reset();
        lr4hp[ch].reset();
        lp[ch].reset();
        hp[ch].reset();
        bp[ch].reset();
        notch[ch].reset();
    }
}

void Pflt::prepare(double rate) {
    if (sr == rate) return;
    sr = rate;
    for (int ch = 0; ch < 2; ch++) {
        lr4lp[ch].prepare(rate);
        lr4hp[ch].prepare(rate);
        lp[ch].prepare(rate);
        hp[ch].prepare(rate);
        bp[ch].prepare(rate);
        notch[ch].prepare(rate);
    }
    sw.prepare(rate);
    reset();
}

void Pflt::resetSlot(int s) {
    for (int ch = 0; ch < 2; ch++) {
        switch (s) {
        case 0: lp[ch].reset(); break;
        case 1: hp[ch].reset(); break;
        case 2: bp[ch].reset(); break;
        case 3: notch[ch].reset(); break;
        case 4: lr4lp[ch].reset(); break;
        case 5: lr4hp[ch].reset(); break;
        default: break;
        }
    }
}

void Pflt::runSlot(int s) {
    for (int ch = 0; ch < 2; ch++) {
        switch (s) {
        case 0: lp[ch].process(); break;
        case 1: hp[ch].process(); break;
        case 2: bp[ch].process(); break;
        case 3: notch[ch].process(); break;
        case 4: lr4lp[ch].process(); break;
        case 5: lr4hp[ch].process(); break;
        default: break;
        }
    }
}

void Pflt::process() {
    for (int i = 0; i < 10; i++)
        if (dirty[i]) apply(i);
    sw.in[0] = in[0];
    sw.in[1] = in[1];
    if (sw.startFlag) resetSlot(sw.next);
    sw.process();
    for (int ch = 0; ch < 2; ch++) {
        lp[ch].in = sw.sIn[ch][0];
        hp[ch].in = sw.sIn[ch][1];
        bp[ch].in = sw.sIn[ch][2];
        notch[ch].in = sw.sIn[ch][3];
        lr4lp[ch].in = sw.sIn[ch][4];
        lr4hp[ch].in = sw.sIn[ch][5];
    }
    if (sw.active) runSlot(sw.next);
    runSlot(sw.cur);
    for (int ch = 0; ch < 2; ch++) {
        sw.sOut[ch][0] = lp[ch].out;
        sw.sOut[ch][1] = hp[ch].out;
        sw.sOut[ch][2] = bp[ch].out;
        sw.sOut[ch][3] = notch[ch].out;
        sw.sOut[ch][4] = lr4lp[ch].out;
        sw.sOut[ch][5] = lr4hp[ch].out;
    }
    out[0] = sw.out[0];
    out[1] = sw.out[1];
}

} // namespace sf
