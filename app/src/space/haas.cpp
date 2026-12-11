// HAAS reference, written from spec/haas.md.
#include "haas.hpp"

#include <cmath>
#include <cstring>

namespace sf {

using xd::cvt_as;
using xd::cvt_zs;

void Haas::init(double rate) {
    sr = rate;
    mode = detN = detIdx = 0;
    gain = 0;
    panG[0] = panG[1] = 0;
    thr = 0;
    sum[0] = sum[1] = 0;
    det[0].clear();
    det[1].clear();
    std::memset(flag, 0, sizeof flag);
    for (float &c : ctl) c = 0;
    lpL.init(rate, false);
    lpR.init(rate, false);
    hpL.init(rate, true);
    hpR.init(rate, true);
    dLowL.init(rate);
    dLowR.init(rate);
    dHighL.init(rate);
    dHighR.init(rate);
    reset();
}

void Haas::setControl(int idx, float v) {
    if (ctl[idx] == v) return;
    ctl[idx] = v;
    flag[idx] = 1;
}

void Haas::config(const char *name, float v) {
    static const char *names[9] = {"LEVEL",  "PAN",     "RETOUTPRES", "@LDCOEF", "@CFREQ",
                                   "@OUTAMP", "@PANATT", "@MAXDLY",    "@MODE"};
    for (int i = 0; i < 9; i++)
        if (std::strcmp(name, names[i]) == 0) setControl(i, v);
}

void Haas::updateGain() {
    gain = 1.0f;
    if (mode == 1) {
        float a = ctl[5] > 0.0f ? ctl[5] : 1.0f;
        gain = a * ctl[0];
    }
}

// Pan law: the side away from the pan direction gets the Haas delay (high band: full amount,
// low band: @LDCOEF times it) and, in mode 1, a linear attenuation towards @PANATT.
void Haas::updatePan() {
    panG[0] = panG[1] = 1.0f;
    float lowL = 0, lowR = 0, highL = 0, highR = 0;
    if ((uint32_t)mode <= 1u) {
        float p = ctl[1];
        double p2 = (double)p;
        p2 = p2 + p2;
        if (p >= 0.5f) {
            float x = (float)(p2 + -1.0);  // amount towards the right -> delay/attenuate left
            highL = x;
            lowL = ctl[3] * x;
            if (mode == 1) panG[0] = std::fma(ctl[6] - 1.0f, x, 1.0f);
        } else {
            float x = (float)(1.0 - p2);   // amount towards the left -> delay/attenuate right
            highR = x;
            lowR = ctl[3] * x;
            if (mode == 1) panG[1] = std::fma(ctl[6] - 1.0f, x, 1.0f);
        }
    }
    dLowL.setControl(0, lowL);
    dLowR.setControl(0, lowR);
    dHighL.setControl(0, highL);
    dHighR.setControl(0, highR);
}

void Haas::setCutoff() {
    float f = std::fmax(ctl[4], 1.0f);  // fmaxnm
    lpL.setControl(1, f);
    lpR.setControl(1, f);
    hpL.setControl(1, f);
    hpR.setControl(1, f);
}

void Haas::reset() {
    mode = 0;
    detIdx = 0;
    sum[0] = sum[1] = 0;
    detN = cvt_zs(sr * 0.01);
    float lin = std::exp((float)((double)-45.0f * 0x1.d791c5f888822p-4 /* ln10/20 */));
    thr = (float)((double)lin * 0x1.0d79435e50d79p-2 /* 1/3.8 */);
    det[0].assign((size_t)(detN > 0 ? detN : 0), 0.0f);
    det[1].assign((size_t)(detN > 0 ? detN : 0), 0.0f);
    in[0] = in[1] = out[0] = out[1] = 0;
    lpL.reset();
    lpR.reset();
    hpL.reset();
    hpR.reset();
    dLowL.reset();
    dLowR.reset();
    dHighL.reset();
    dHighR.reset();
    flag[0] = 0;
    updateGain();  // mode is 0 here -> gain 1
    flag[1] = 0;
    updatePan();
    flag[2] = flag[3] = flag[4] = 0;
    setCutoff();
    flag[5] = flag[6] = flag[7] = 0;
    dLowL.setControl(3, ctl[7]);
    dLowR.setControl(3, ctl[7]);
    dHighL.setControl(3, ctl[7]);
    dHighR.setControl(3, ctl[7]);
    flag[8] = 0;
    mode = cvt_as(ctl[8] * 10.0f);
    updateGain();
    updatePan();
}

void Haas::prepare(double rate) {
    if (sr == rate) return;
    sr = rate;
    lpL.prepare(rate);
    lpR.prepare(rate);
    hpL.prepare(rate);
    hpR.prepare(rate);
    dLowL.prepare(rate);
    dLowR.prepare(rate);
    dHighL.prepare(rate);
    dHighR.prepare(rate);
    reset();
}

void Haas::handle(int idx) {
    flag[idx] = 0;
    switch (idx) {
        case 0:  // LEVEL
            updateGain();
            break;
        case 1:  // PAN
            updatePan();
            break;
        case 4:  // @CFREQ
            setCutoff();
            break;
        case 7:  // @MAXDLY
            dLowL.setControl(3, ctl[7]);
            dLowR.setControl(3, ctl[7]);
            dHighL.setControl(3, ctl[7]);
            dHighR.setControl(3, ctl[7]);
            break;
        case 8:  // @MODE
            mode = cvt_as(ctl[8] * 10.0f);
            updateGain();
            updatePan();
            break;
        default:  // RETOUTPRES, @LDCOEF, @OUTAMP, @PANATT: only picked up by a later LEVEL/PAN/MODE change
            break;
    }
}

void Haas::process() {
    for (int i = 0; i < 9; i++)
        if (flag[i]) handle(i);

    float x = in[0];
    lpL.in = x;
    hpL.in = x;
    lpL.process();
    hpL.process();
    dLowL.in = lpL.out;
    dHighL.in = hpL.out;
    dLowL.process();
    dHighL.process();
    out[0] = (dHighL.out + dLowL.out) * (panG[0] * gain);

    x = in[1];
    lpR.in = x;
    hpR.in = x;
    lpR.process();
    hpR.process();
    dLowR.in = lpR.out;
    dHighR.in = hpR.out;
    dLowR.process();
    dHighR.process();
    float o1 = (dHighR.out + dLowR.out) * (panG[1] * gain);
    out[1] = o1;

    if (mode == 1) {
        int i = detIdx;
        float aL = std::fabs(out[0]);
        sum[0] = (sum[0] + aL) - det[0][i];
        det[0][i] = aL;
        float n = (float)detN;
        float aR = std::fabs(o1);
        float meanL = sum[0] / n;
        sum[1] = (sum[1] + aR) - det[1][i];
        det[1][i] = aR;
        float meanR = sum[1] / n;
        detIdx = (i + 1 == detN) ? 0 : i + 1;
        // present unless both means are at or below the threshold
        float r;
        if (meanR <= thr)
            r = (meanL > thr) ? 1.0f : 0.0f;
        else
            r = 1.0f;
        ctl[2] = r;
    }
}

}  // namespace sf
