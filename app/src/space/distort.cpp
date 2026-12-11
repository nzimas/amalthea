// Our reconstruction of DISTORT from spec/distort.md. Build with -ffp-contract=off.
#include "distort.hpp"
#include <cmath>
#include <cstring>

namespace sf {

float Distort::lerp(float a, float lo, float hi) { return std::fmaf(hi - lo, a, lo); }

// Rational tanh-like curve: u(u^2+27)/(9u^2+27), evaluated in double from a float square.
float Distort::shapeSat(float u) {
    float sq = u * u;
    double s = (double)sq;
    double num = (s + 27.0) * (double)u;
    double den = std::fma(s, 9.0, 27.0);
    return (float)(num / den);
}

// Overdrive curve: u / (|u| + 2/(u^2 + 2.12 - 1.44|u|)), double.
float Distort::shapeOver(float u) {
    float au = std::fabs(u);
    double ad = (double)au;
    float sq = u * u;
    double d = (double)sq + 2.12;
    d = std::fma(ad, -1.44, d);
    d = 2.0 / d;
    d = d + ad;
    return (float)((double)u / d);
}

void Distort::applySatur() {
    float s = ctl[0];
    satWet = (double)s > 0.05 ? 1.0f : s * 20.0f;
    satur = s;
}

void Distort::applyDecim() {
    float d = ctl[1];
    levels = std::roundf(std::exp2f(lerp(d, 12.0f, 1.0f)));       // frinta: half away
    phaseInc = (float)((double)lerp(d, 22050.0f, 2756.0f) / sr);
    double w = (double)d;
    decWet = (float)(w > 0.02 ? 1.0 : w * 50.0);
}

void Distort::applyOver() {
    float o = ctl[2];
    over = o;
    overWet = o > 0.5f ? 1.0f : o + o;
}

void Distort::init(double rate) {
    sr = rate;
    satWet = satur = levels = phaseInc = phase = decWet = 0;
    held[0] = held[1] = over = overWet = 0;
    dirty[0] = dirty[1] = dirty[2] = 0;
    in[0] = in[1] = out[0] = out[1] = 0;
    ctl[0] = ctl[1] = ctl[2] = 0;
    // DECIM-derived values (but not decWet, which stays 0) and the OVER values, from zero controls
    levels = std::roundf(std::exp2f(lerp(0.0f, 12.0f, 1.0f)));
    phaseInc = (float)((double)lerp(0.0f, 22050.0f, 2756.0f) / sr);
    decWet = 0;
    applyOver();
}

void Distort::clearState() {
    phase = 0;
    held[0] = held[1] = 0;
    out[0] = out[1] = in[0] = in[1] = 0;
    dirty[0] = dirty[1] = 0;
}

void Distort::reset() {
    clearState();
    applySatur();
    applyDecim();
    dirty[2] = 0;
    applyOver();
}

void Distort::prepare(double rate) {
    if (sr == rate) return;
    sr = rate;
    reset();
}

void Distort::setControl(int i, float v) {
    if (ctl[i] == v) return;
    ctl[i] = v;
    dirty[i] = 1;
}

void Distort::config(const char *name, float v) {
    if (!std::strcmp(name, "SATUR")) setControl(0, v);
    else if (!std::strcmp(name, "DECIM")) setControl(1, v);
    else if (!std::strcmp(name, "OVER")) setControl(2, v);
}

void Distort::update() {
    for (int i = 0; i < 3; i++) {
        if (!dirty[i]) continue;
        dirty[i] = 0;
        if (i == 0) applySatur();
        else if (i == 1) applyDecim();
        else applyOver();
    }
}

// dry/wet blend used by all three stages: (float)fma((double)dry, 1 - (double)w, (double)(wet*w))
static inline float blend(float dry, float wet, float w) {
    float ww = wet * w;
    return (float)std::fma((double)dry, 1.0 - (double)w, (double)ww);
}

void Distort::process() {
    update();
    float x[2] = {in[0], in[1]};

    if (satWet > 0.0f) {
        double sd = (double)satur;
        float drive = (float)std::fma(sd, 0.85, 0.95);
        float makeup = (float)std::fma(sd, -0.25, 1.28);
        float y[2];
        for (int c = 0; c < 2; c++) y[c] = shapeSat(drive * x[c]) * makeup;
        if (satWet >= 1.0f) { x[0] = y[0]; x[1] = y[1]; }
        else for (int c = 0; c < 2; c++) x[c] = blend(x[c], y[c], satWet);
    }

    if (decWet > 0.0f) {
        float p = phaseInc + phase;
        phase = p;
        if (p >= 1.0f) {
            phase = p + -1.0f;
            for (int c = 0; c < 2; c++) held[c] = std::roundf(x[c] * levels) / levels;
        }
        if (decWet >= 1.0f) { x[0] = held[0]; x[1] = held[1]; }
        else for (int c = 0; c < 2; c++) x[c] = blend(x[c], held[c], decWet);
    }

    if (overWet > 0.0f) {
        float drive = overWet + 0.5f;
        float makeup = (float)std::fma((double)overWet, -0.73, 2.33);
        float y[2];
        for (int c = 0; c < 2; c++) y[c] = shapeOver(drive * x[c]) * makeup;
        if (overWet >= 1.0f) { x[0] = y[0]; x[1] = y[1]; }
        else for (int c = 0; c < 2; c++) x[c] = blend(x[c], y[c], overWet);
    }

    out[0] = x[0];
    out[1] = x[1];
}

}  // namespace sf
