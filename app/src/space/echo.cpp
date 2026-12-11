// ECHO reference, written from spec/echo.md.
#include "echo.hpp"

#include <cmath>
#include <cstring>

#include "xdelay_common.hpp"

namespace sf {

using xd::cvt_zs;

void Echo::init(double rate, double tempo) {
    sr = rate;
    bpm = tempo;
    frac = target = cur = minT = maxT = 0;
    fb[0] = fb[1] = 0;
    D = wr = rd = N = 0;
    buf[0].clear();
    buf[1].clear();
    std::memset(flag, 0, sizeof flag);
    for (float &c : ctl) c = 0;
    reset();
}

void Echo::setControl(int idx, float v) {
    if (ctl[idx] == v) return;
    ctl[idx] = v;
    flag[idx] = 1;
}

void Echo::config(const char *name, float v) {
    static const char *names[5] = {"RATE", "FEEDB", "@BEATMIN", "@BEATSTEP", "@BUFTIME"};
    for (int i = 0; i < 5; i++)
        if (std::strcmp(name, names[i]) == 0) setControl(i, v);
}

// beats = @BEATMIN + trunc(RATE*127) * @BEATSTEP (float, fused); seconds = beats*60/bpm (double);
// clamped: above max -> max, else below min -> min.
float Echo::targetFromRate() const {
    float t = 0.0f;
    if (bpm > 0.0) {
        float steps = std::trunc(ctl[0] * 127.0f);
        float beats = std::fma(steps, ctl[3], ctl[2]);
        t = (float)(((double)beats * 60.0) / bpm);
    }
    if (t > maxT) return maxT;
    if (t >= minT) return t;
    return minT;
}

void Echo::setTempo(double tempo) {
    if (bpm == tempo) return;
    bpm = tempo;
    target = targetFromRate();
}

void Echo::prepare(double rate) {
    if (sr == rate) return;
    sr = rate;
    reset();
}

void Echo::handle(int idx) {
    flag[idx] = 0;
    if (idx == 0) {
        target = targetFromRate();
    } else if (idx == 4) {
        int n = cvt_zs((float)(sr * (double)ctl[4])) + 5;
        if (n == N) return;
        N = n;
        frac = 0;
        wr = rd = 0;
        D = 0;
        target = cur = minT;
        buf[0].assign((size_t)N, 0.0f);
        buf[1].assign((size_t)N, 0.0f);
        maxT = (float)((double)(float)(N - 5) / sr);
    }
    // 1 FEEDB, 2 @BEATMIN, 3 @BEATSTEP: nothing beyond clearing the flag
}

void Echo::reset() {
    in[0] = in[1] = out[0] = out[1] = 0;
    frac = 0;
    D = 0;
    wr = 0;
    fb[0] = fb[1] = 0;
    rd = 0;
    minT = (float)(5.0 / sr);
    for (auto &b : buf)
        if (!b.empty()) std::fill(b.begin(), b.end(), 0.0f);
    flag[0] = 0;
    target = targetFromRate();  // note: uses the old maxT
    flag[1] = flag[2] = flag[3] = 0;
    handle(4);
}

void Echo::process() {
    for (int i = 0; i < 5; i++)
        if (flag[i]) handle(i);

    int w, r;
    if (cur == target) {
        w = wr;
        r = rd;
    } else {
        float diff = std::fabs(cur - target);
        float step = (float)(std::fma((double)(diff / ctl[4]), 0x1.7333333333333p+0 /*1.45*/,
                                      0x1.999999999999ap-5 /*0.05*/) /
                             sr);
        float sel = (cur > target) ? -step : step;
        float moved = sel + cur;
        cur = (diff > step) ? moved : target;
        double s = sr * (double)cur;
        int d = cvt_zs((float)s);
        D = d;
        frac = (float)(s - (double)d);
        w = wr;
        r = w - d;
        if (r < 0) r += N;
    }
    buf[0][w] = fb[0] + in[0];
    buf[1][w] = fb[1] + in[1];
    wr = (w + 1 == N) ? 0 : w + 1;

    float n0, a0, b0, c0, n1, a1, b1, c1;
    xd::read4(buf[0].data(), N, r, n0, a0, b0, c0);
    xd::read4(buf[1].data(), N, r, n1, a1, b1, c1);
    rd = (r + 1 == N) ? 0 : r + 1;

    const double k95 = 0x1.e666666666666p-1;  // 0.95
    float y0 = xd::interp4(n0, a0, b0, c0, frac);
    fb[0] = (float)((double)y0 * (k95 * (double)ctl[1]));
    float y1 = xd::interp4(n1, a1, b1, c1, frac);
    fb[1] = (float)((double)y1 * (k95 * (double)ctl[1]));
    out[0] = fb[0] + in[0];
    out[1] = in[1] + fb[1];
}

}  // namespace sf
