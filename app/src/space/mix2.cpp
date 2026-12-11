// MIX2 reference, written from spec/mix2.md. Compile with -ffp-contract=off.
#include "mix2.hpp"

#include <cmath>
#include <cstring>

namespace sf {

namespace {

float log10f_(float x) { return log10f(x); }  // Apple log10f; elsewhere libm (rarely differs, see spec)

int roundAway(float v) {  // fcvtas
    if (v != v) return 0;
    if (v >= 2147483648.0f) return 0x7fffffff;
    if (v < -2147483648.0f) return (int)0x80000000;
    return (int)std::lround(v);
}

// Mix-law pieces (shared helpers of the binary, 10000d994 .. 10000da1c).
float logUp(float x) { return log10f_((float)std::fma((double)x, 9.0, 1.0)); }            // [0,1] -> [0,1]
float logDown(float x) { return 1.0f - log10f_((float)std::fma((double)x, -9.0, 10.0)); } // [0,1] -> [0,1]
const double HUP_A = -0x1.1c71c53f39d1bp+0, HUP_B = 0x1.1c71c6ecb8fb6p+0;     // -1.111111, 1.1111111
const double HDN_A = 0x1.1c71c53f39d1bp+0, HDN_B = -0x1.c71c6ecb8fb5fp-4;     //  1.111111, -0.1111111
float hypUp(float x) { return (float)(HUP_A / std::fma((double)x, 9.0, 1.0) + HUP_B); }
float hypDown(float x) { return (float)(HDN_A / std::fma((double)x, -9.0, 10.0) + HDN_B); }

}  // namespace

void Mix2::update(int i) {
    dirty[i] = false;
    if (i == CURVE) {
        law = roundAway(ctl[CURVE] * 10.0f);
        return;
    }
    if (i == ATTN1) {
        g1 = 1.0f - ctl[ATTN1];
        return;
    }
    if (i != MIX) return;
    if (law == 0) {
        w = ctl[MIX];
        return;
    }
    if (law != 1 && law != 2) return;  // unknown law: weight left as it was
    float x = (float)((double)ctl[MIX] + (double)ctl[MIX] + -1.0);
    double y;
    if (x < 0.0f) {
        float lo = (law == 1) ? logDown(x + 1.0f) : hypDown(x + 1.0f);
        y = (double)lo;
    } else {
        float hi = (law == 1) ? logUp(x) : hypUp(x);
        y = (double)hi + 1.0;
    }
    w = (float)(y * 0.5);
}

void Mix2::lawAndFlags() {
    dirty[1] = dirty[2] = false;
    g1 = 1.0f - ctl[ATTN1];
    law = roundAway(ctl[CURVE] * 10.0f);
}

void Mix2::init(double rate) {
    sr = rate;
    w = g1 = 0;
    law = 0;
    dirty[0] = dirty[1] = dirty[2] = false;
    for (float &v : in) v = 0;
    out[0] = out[1] = 0;
    ctl[0] = ctl[1] = ctl[2] = 0;
    update(MIX);   // with the law still 0
    lawAndFlags();
}

void Mix2::reset() {
    for (float &v : in) v = 0;
    out[0] = out[1] = 0;
    update(MIX);   // computed with the law in force BEFORE @CURVE is re-read
    lawAndFlags();
}

void Mix2::prepare(double rate) {
    if (sr == rate) return;
    sr = rate;
    reset();
}

void Mix2::setControl(int i, float v) {
    if (ctl[i] == v) return;
    ctl[i] = v;
    dirty[i] = true;
}

void Mix2::config(const char *name, float v) {
    if (!std::strcmp(name, "MIX")) setControl(MIX, v);
    else if (!std::strcmp(name, "ATTN1")) setControl(ATTN1, v);
    else if (!std::strcmp(name, "@CURVE")) setControl(CURVE, v);
}

void Mix2::process() {
    for (int i = 0; i < NCTL; ++i)
        if (dirty[i]) update(i);
    double dry = 1.0 - (double)w;
    float wet = g1 * w;
    out[0] = (float)std::fma((double)in[0], dry, (double)(in[1] * wet));
    out[1] = (float)std::fma((double)in[2], dry, (double)(in[3] * wet));
}

}  // namespace sf
