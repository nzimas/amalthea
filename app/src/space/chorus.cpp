// CHORUS reference, written from spec/chorus.md.
#include "chorus.hpp"

#include <cmath>
#include <cstring>

namespace sf {

using xd::cvt_as;
using xd::cvt_au;
using xd::cvt_zu;

static inline float bitsf(uint32_t u) {
    float f;
    std::memcpy(&f, &u, 4);
    return f;
}

// ------------------------------------------------------------------------------------------------
// ChorusLfo

void ChorusLfo::init(double rate) {
    sr = rate;
    morph = 0;
    fmin = 0;
    fmax = 0;
    k = 1.0f;
    inc = phase = offset = 0;
    std::memset(flag, 0, sizeof flag);
    for (float &c : ctl) c = 0;
    std::memset(tab, 0, sizeof tab);
    for (int i = 0; i <= 10; i++) handle(i);
}

void ChorusLfo::setControl(int i, float v) {
    if (ctl[i] == v) return;
    ctl[i] = v;
    flag[i] = 1;
}

void ChorusLfo::reset() {
    inc = 0;
    phase = 0;
    for (int i = 0; i <= 10; i++) handle(i);
}

void ChorusLfo::prepare(double rate) {
    if (sr == rate) return;
    sr = rate;
    inc = 0;
    phase = 0;
    for (int i = 0; i <= 10; i++) handle(i);
}

void ChorusLfo::freqFrom(float exponent) {
    float hz = xd::exp10f_(exponent) * fmin;
    inc = cvt_au((float)(((double)hz * 4294967296.0) / sr));
}

void ChorusLfo::handle(int i) {
    flag[i] = 0;
    switch (i) {
        case 0:
        case 1: {
            double e = std::fma(-(double)ctl[1], (double)ctl[0], (double)ctl[0]);
            freqFrom((float)(e / (double)k));
            break;
        }
        case 3:
            morph = ctl[3];
            break;
        case 4:
            offset = cvt_zu((double)ctl[4] * 0x1.6c16c16c16c17p+23 /* 2^32/360 */);
            break;
        case 7:
        case 8: {
            fmin = ctl[7];
            fmax = ctl[8];
            float kk = 1.0f;
            if (fmin > 0.0f && fmax > fmin) kk = 1.0f / std::log10(fmax / fmin);
            k = kk;
            double e = std::fma(-(double)ctl[1], (double)ctl[0], (double)ctl[0]);
            freqFrom((float)(e / (double)kk));
            break;
        }
        case 9:
            makeWave(cvt_as(ctl[9] * 10.0f), 0);
            break;
        case 10:
            makeWave(cvt_as(ctl[10] * 10.0f), 1);
            break;
        default:  // 2 AMP (read directly), 5/6 outputs
            break;
    }
}

void ChorusLfo::makeWave(int wave, int t) {
    float *w = tab[t];
    switch (wave) {
        case 0: {  // sine, sinf of float phase
            const float step = bitsf(0x3cc90fdbu);  // 2*pi/256 as float
            for (int i = 0; i < 256; i++) w[i] = std::sin((float)i * step);
            w[256] = bitsf(0x343bbd2eu);
            break;
        }
        case 1:  // triangle 0 -> 1 -> 0 -> -1 -> 0
            for (int i = 0; i < 64; i++) {
                w[i] = (float)i * 0.015625f;
                w[64 + i] = (float)(64 - i) * 0.015625f;
                w[128 + i] = (float)(-i) * 0.015625f;
                w[192 + i] = (float)(i - 64) * 0.015625f;
            }
            w[256] = 0.0f;
            break;
        case 2:  // saw -1 .. +1
            for (int i = 0; i < 256; i++)
                w[i] = (float)std::fma((double)(float)i, 0x1.0101010101010p-7 /* 1/127.5 */, -1.0);
            w[256] = -1.0f;
            break;
        case 3:  // square
            for (int i = 0; i < 128; i++) {
                w[i] = 1.0f;
                w[128 + i] = -1.0f;
            }
            w[256] = 1.0f;
            break;
        case 4: {  // exponential rise then mirrored fall, -1 .. +1
            const double A = 0x1.29f8dac63d766p+0;   // 1.1639534696564282 = 2/(e-1)
            const double B = -0x1.14fc6d631ebb3p+1;  // -2.163953469656428
            for (int i = 0; i < 128; i++) {
                float e = std::exp((float)i * 0.0078125f);
                w[i] = (float)std::fma((double)e, A, B);
                float x = (float)std::fma((double)(float)i, -0.0078125, 1.0);
                float e2 = std::exp(x);
                w[128 + i] = (float)std::fma((double)e2, A, B);
            }
            w[256] = -1.0f;
            break;
        }
        default:
            break;  // any other index (incl. negative): table left unchanged
    }
}

static inline float lerpTab(const float *t, uint32_t ph) {
    uint32_t i = ph >> 24;
    float fr = (float)((double)(ph & 0xffffffu) * 0x1p-24);
    return std::fma(t[i + 1] - t[i], fr, t[i]);
}

void ChorusLfo::process() {
    for (int i = 0; i <= 10; i++)
        if (flag[i]) handle(i);
    float m = morph;
    uint32_t ph2 = offset + phase;
    float v0, v1;
    if (!(m > 0.0f)) {
        v0 = lerpTab(tab[0], phase);
        v1 = lerpTab(tab[0], ph2);
    } else if (m >= 1.0f) {
        v0 = lerpTab(tab[1], phase);
        v1 = lerpTab(tab[1], ph2);
    } else {
        double inv = 1.0 - (double)m;
        float a = lerpTab(tab[0], phase);
        float b = lerpTab(tab[1], phase) * m;
        v0 = (float)std::fma(inv, (double)a, (double)b);
        // the original's second output blends table 0 with itself
        float c = lerpTab(tab[0], ph2);
        v1 = (float)std::fma(inv, (double)c, (double)(c * m));
    }
    float amp = ctl[2];
    ctl[5] = amp * v0;
    ctl[6] = amp * v1;
    phase = inc + phase;
}

// ------------------------------------------------------------------------------------------------
// Chorus

// Mode tables (index = round(MODE*10) capped at 4)
static const float kCross[5] = {0.0f, 1.0f, 1.0f, 1.0f, 1.0f};                       // [0x0c], [0x18]
static const float kSame[5] = {1.0f, -1.0f, -1.0f, -1.0f, -0.6f};                    // [0x10]
static const float kOut[5] = {1.0f, 0.6f, 0.6f, 0.6f, 0.6f};                         // [0x1c]
static const float kBase[5] = {0.01f, 0.01f, 0.0075f, 0.0075f, 0.0075f};             // x10 -> [0x20]
static const float kDepth[5] = {0.0f, 0.002f, 0.002f, 0.0015f, 0.0018f};             // x10 -> [0x24]
static const float kRate[5] = {0.1f, 0.25f, 0.25f, 0.5f, 0.55f};                     // LFO Hz

void Chorus::applyMode() {
    int m = cvt_as(ctl[0] * 10.0f);
    if (m > 3) m = 4;
    if (m < 0) m = 0;  // the original indexes before its tables for negative MODE (not reproduced)
    mode = m;
    cX = kCross[m];
    cS = kSame[m];
    dry = 1.0f;
    wet = kCross[m];
    outGain = kOut[m];
    base = kBase[m] * 10.0f;
    depth = kDepth[m] * 10.0f;
    lfo.setControl(7, kRate[m]);
    lfo.setControl(9, 0.1f);  // wave 1 = triangle
}

void Chorus::init(double rate) {
    sr = rate;
    ctl[0] = 0;
    mode = 0;
    cX = cS = dry = wet = outGain = base = depth = 0;
    flag[0] = 0;
    lfo.init(rate);
    lfo.setControl(2, 1.0f);  // amplitude
    dl[0].init(rate);
    dl[1].init(rate);
    dl[0].setControl(3, 0.1f);  // @BUFTIME 0.1 s
    dl[1].setControl(3, 0.1f);
    out[0] = out[1] = 0;
    in[0] = in[1] = 0;
    lfo.reset();
    dl[0].reset();
    dl[1].reset();
    flag[0] = 0;
    applyMode();
}

void Chorus::setControl(int idx, float v) {
    if (ctl[idx] == v) return;
    ctl[idx] = v;
    flag[idx] = 1;
}

void Chorus::config(const char *name, float v) {
    if (std::strcmp(name, "MODE") == 0) setControl(0, v);
}

void Chorus::reset() {
    out[0] = out[1] = 0;
    in[0] = in[1] = 0;
    lfo.reset();
    dl[0].reset();
    dl[1].reset();
    flag[0] = 0;
    applyMode();
}

void Chorus::prepare(double rate) {
    if (sr == rate) return;
    sr = rate;
    lfo.prepare(rate);
    dl[0].prepare(rate);
    dl[1].prepare(rate);
    reset();
}

void Chorus::process() {
    if (flag[0]) {
        flag[0] = 0;
        applyMode();
    }
    float mod = lfo.out0() * depth;  // LFO value from the previous sample
    float rateL = mod + base;
    float rateR = base - mod;
    float x0 = in[0], x1 = in[1];
    dl[0].in = x0;
    dl[1].in = x1;
    dl[0].setControl(0, rateL);
    dl[1].setControl(0, rateR);
    dl[0].process();
    dl[1].process();
    lfo.process();
    float tL = dl[0].out, tR = dl[1].out;
    float w0 = std::fma(cX, tR, cS * tL);
    float w1 = std::fma(cS, tR, cX * tL);
    out[0] = std::fma(w0, wet, x0 * dry) * outGain;
    out[1] = std::fma(w1, wet, x1 * dry) * outGain;
}

}  // namespace sf
