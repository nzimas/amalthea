// DELAY reference, written from spec/delay.md. Compile with -ffp-contract=off.
#include "delay.hpp"

#include <cmath>
#include <cstring>

namespace sf {

namespace {
int truncS(float v) {  // fcvtzs w, s
    if (v != v) return 0;
    if (v >= 2147483648.0f) return 0x7fffffff;
    if (v < -2147483648.0f) return (int)0x80000000;
    return (int)v;
}
}  // namespace

float Delay::interp(float n, float p0, float p1, float p2, float frac) {
    const double A2 = -0x1.b51feb59f1b40p-3, B2 = 0x1.b44c2ed58d615p-3;
    const double A1 = 0x1.0b87dd8b9185cp-2, B1 = 0x1.fb78b0712f98cp-3;
    const double A0 = 0x1.b181b3751e11ep-2, B0 = 0x1.3a1c7c4198718p-4;
    float z = frac + -0.5f;
    double e1 = (double)(p1 + p0), e2 = (double)(p2 + n);
    double o1 = (double)(p1 - p0), o2 = (double)(p2 - n);
    double zd = (double)z;
    double c2 = std::fma(e2, B2, e1 * A2);
    double c1 = std::fma(o2, B1, o1 * A1);
    double t = std::fma(c2, zd, c1);
    double c0 = std::fma(e2, B0, e1 * A0);
    return (float)std::fma(t, zd, c0);
}

// Delay in samples from RATE0, @BUFTIME and RATT0; read index = write index - integer part.
void Delay::setDelay() {
    float f = ctl[RATE0] * maxT;
    double fd = (double)f;
    float t = (float)std::fma(-(double)ctl[RATT0], fd, fd);   // f - RATT0*f, fused in double
    double d = sr * (double)t;
    int di = truncS((float)d);                                 // truncation of the FLOAT of d
    frac = (float)(d - (double)di);
    rd = wr - di;
    if (rd < 0) rd += N;
}

void Delay::resize() {
    int n = truncS((float)(sr * (double)ctl[BUFTIME])) + 5;
    if (n == N) return;
    N = n;
    frac = 0;
    rd = wr = 0;
    buf.assign((size_t)N, 0.0f);
    maxT = (float)((double)(float)(N - 5) / sr);
}

void Delay::update(int i) {
    dirty[i] = false;
    if (i == RATE0 || i == RATT0) setDelay();
    else if (i == ATT0) gain = 1.0f - ctl[ATT0];
    else if (i == BUFTIME) resize();
}

void Delay::reset() {
    in = tap0 = 0;
    wr = 0;
    if (!buf.empty()) std::fill(buf.begin(), buf.end(), 0.0f);
    dirty[RATE0] = dirty[ATT0] = false;
    setDelay();                       // uses the (possibly stale) maxT and N
    dirty[RATT0] = false;
    gain = 1.0f - ctl[ATT0];
    dirty[BUFTIME] = false;
    resize();
}

void Delay::init(double rate) {
    sr = rate;
    maxT = frac = gain = 0;
    rd = wr = N = 0;
    buf.clear();
    for (int i = 0; i < NCTL; ++i) { dirty[i] = false; ctl[i] = 0; }
    in = tap0 = 0;
    reset();
}

void Delay::prepare(double rate) {
    if (sr == rate) return;
    sr = rate;
    reset();
}

void Delay::setControl(int i, float v) {
    if (ctl[i] == v) return;
    ctl[i] = v;
    dirty[i] = true;
}

void Delay::config(const char *name, float v) {
    static const char *names[NCTL] = {"RATE0", "ATT0", "RATT0", "@BUFTIME"};
    for (int i = 0; i < NCTL; ++i)
        if (!std::strcmp(name, names[i])) setControl(i, v);
}

void Delay::process() {
    for (int i = 0; i < NCTL; ++i)
        if (dirty[i]) update(i);
    float *b = buf.data();
    b[wr] = in;
    wr = (wr + 1 == N) ? 0 : wr + 1;
    int i0 = rd;
    int i1 = (i0 == 0 ? N : i0) - 1;
    int i2 = (i1 == 0 ? N : i1) - 1;
    int i3 = (i2 == 0 ? N : i2) - 1;
    tap0 = gain * interp(b[i0], b[i1], b[i2], b[i3], frac);
    rd = (rd + 1 == N) ? 0 : rd + 1;
}

}  // namespace sf
