// Our reconstruction of SATUR from spec/satur.md. Build with -ffp-contract=off.
#include "satur.hpp"
#include <cmath>
#include <cstring>

namespace sf {

// The three curves (3 x 16385 floats) come from the installed plug-in (space_data.cpp), never from this source.
const float *gSaturCurves[3] = {nullptr, nullptr, nullptr};

namespace {
// Make-down weight per mode, doubles.
const double kWeight[3] = {0.25, 0.46, 0.48};

int modeIndex(float v) {           // round-half-away of v*10, float multiply
    return (int)std::lroundf(v * 10.0f);
}
}  // namespace

float Satur::curve(int m, int i) {
    const float *t = gSaturCurves[m];
    return t ? t[i] : 1.0f;
}

void Satur::recomputeK() {
    if ((unsigned)mode < 3) k = (float)std::fma(-kWeight[mode], (double)g, 1.0);
}

void Satur::init(double rate) {
    sr = rate;
    g = 0; k = 1;
    dirty[0] = dirty[1] = 0;
    in[0] = in[1] = out[0] = out[1] = 0;
    ctl[0] = ctl[1] = 0;
    mode = modeIndex(0.0f);
    recomputeK();
}

void Satur::reset() {
    in[0] = in[1] = out[0] = out[1] = 0;
    dirty[0] = 0;
    g = ctl[0];
    recomputeK();                  // with the old mode
    dirty[1] = 0;
    mode = modeIndex(ctl[1]);
    recomputeK();                  // with the new mode
}

void Satur::prepare(double rate) {
    if (sr == rate) return;
    sr = rate;
    reset();
}

void Satur::setControl(int i, float v) {
    if (ctl[i] == v) return;
    ctl[i] = v;
    dirty[i] = 1;
}

void Satur::config(const char *name, float v) {
    if (!std::strcmp(name, "GAIN")) setControl(0, v);
    else if (!std::strcmp(name, "MODE")) setControl(1, v);
}

void Satur::update() {
    if (dirty[0]) {                // GAIN first
        dirty[0] = 0;
        g = ctl[0];
        recomputeK();
    }
    if (dirty[1]) {                // then MODE
        dirty[1] = 0;
        mode = modeIndex(ctl[1]);
        recomputeK();
    }
}

void Satur::process() {
    update();
    double x[2] = {(double)in[0], (double)in[1]};
    double t[2] = {-1.0, -1.0};    // (curve - 1); modes > 2 use curve 0
    if ((unsigned)mode < 3) {
        for (int c = 0; c < 2; c++) {
            double s = x[c] * 8192.0;
            // fixed-point convert: truncate toward zero, saturate to int32
            int q = std::isnan(s) ? 0 : s >= 2147483647.0 ? 2147483647
                  : s <= -2147483648.0 ? (-2147483647 - 1) : (int)s;
            int idx = q > 8192 ? 16384 : (q > -8192 ? q : -8192) + 8192;
            t[c] = (double)curve(mode, idx) + -1.0;
        }
    }
    double gd = (double)g, kd = (double)k;
    for (int c = 0; c < 2; c++) {
        double a = x[c] * kd;
        double w = t[c] * gd;
        out[c] = (float)std::fma(a, w, a);
    }
}

}  // namespace sf
