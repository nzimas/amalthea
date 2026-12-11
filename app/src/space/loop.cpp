// LOOP reference implementation, written from spec/loop.md.
#include "loop.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>

#include "lfo_common.hpp"

namespace sf {

using namespace lc;

namespace {
inline float lerpf(float v, float lo, float hi) { return std::fmaf(hi - lo, v, lo); }
inline float dbAmp(float db) { return expf((float)((double)db * 0x1.d791c5f888823p-4)); }  // ln10/20
constexpr double kMs = 0x1.0624dd2f1a9fcp-10;     // 0.001
constexpr float kRecBEnd = 0x1.fff2e4p-1f;        // 0x3f7ff972, RETRECB in Direct after a clear
}  // namespace

// ---------------------------------------------------------------- 4th-order high-pass
void Loop::Hpf4::init(double rate) {
    *this = Hpf4();
    sr = rate;
    k = 1.0;
}

void Loop::Hpf4::reset() {
    in = out = 0;
    for (int i = 0; i < 4; i++) x[i] = y[i] = 0;
    dirty[0] = false;
    update(1);
    update(2);
}

void Loop::Hpf4::update(int i) {
    dirty[i] = false;
    if (i == MIN || i == MAX) {
        fmin = (double)ctl[MIN];
        fmax = (double)ctl[MAX];
        k = 1.0;
        if (ctl[MIN] > 0 && ctl[MAX] > ctl[MIN]) k = 1.0 / std::log10(fmax / fmin);
    }
    coefs();
}

void Loop::Hpf4::coefs() {
    const double f = std::fmax(exp10d((double)ctl[FREQ] / k) * fmin, 1.0);
    const double w = f * 0x1.921fb54442d18p+2;       // 2 pi
    const double w2 = w * w, w4 = w2 * w2;
    const double g = w / std::tan((f * 0x1.921fb54442d18p+1) / sr);
    const double g2 = g * g, g4 = g2 * g2;
    const double q = f * 0x1.1c5831add62e4p+3;      // 2 pi sqrt 2
    const double d4 = (q * w2) * g;
    const double d0 = (q * g) * g2;
    const double d1 = g2 * w2;
    const double d7 = std::fma(d1, 4.0, g4 + w4);
    const double d5 = (d0 + d0) + (d4 + d4);
    const double inv = 1.0 / (d7 + d5);
    a1 = (((w4 - (d0 + g4)) + d4) * 4.0) * inv;
    a2 = (std::fma(d1, -8.0, w4 * 6.0) + g4 * 6.0) * inv;
    a3 = (((d0 + w4) - (g4 + d4)) * 4.0) * inv;
    a4 = (d7 - d5) * inv;
    b0 = g4 * inv;
    b1 = (g4 * -4.0) * inv;
    b2 = (g4 * 6.0) * inv;
}

void Loop::Hpf4::process() {
    for (int i = 0; i < 3; i++)
        if (dirty[i]) update(i);
    const double xn = (double)in;
    const double fb = std::fma(y[3], a4, std::fma(y[2], a3, std::fma(y[1], a2, y[0] * a1)));
    const double ff = std::fma(x[3] + xn, b0, std::fma(x[2] + x[0], b1, x[1] * b2));
    const double yn = ff - fb;
    x[3] = x[2]; x[2] = x[1]; x[1] = x[0]; x[0] = xn;
    y[3] = y[2]; y[2] = y[1]; y[1] = y[0]; y[0] = yn;
    out = (float)yn;
}

// ---------------------------------------------------------------- lifecycle
void Loop::init(double rate, double tempo) {
    *this = Loop();  // the original starts with no buffers
    sr = rate;
    bpm = tempo;
    steps = 1;
    for (int t = 0; t < 3; t++) {
        env[t] = 1.0f;
        speed[t] = 1.0f;
        tapSteps[t] = 1;
        tapPulses[t] = 1;
        tapStep[t] = 0;
    }
    for (int k = 0; k < 6; k++) hpf[k].init(rate);
    reset();
}

void Loop::reset() {
    std::memset(in, 0, sizeof in);
    std::memset(out, 0, sizeof out);
    recording = false;
    cur = prev = 0;
    holdCnt = 0;
    lastLoopBeat = 0;
    rms = 0;
    transPos = 0;
    for (int L = 0; L < 2; L++) {
        full[L] = false;
        wpos[L] = 0;
    }
    for (int t = 0; t < 3; t++) {
        patPending[t] = false;
        tapStep[t] = 0;
        env[t] = 1.0f;
    }
    gate = beatTick = recBeatTick = transActive = false;
    pulseInc = (float)(10.0 / sr);
    std::memset(headFresh, 0, sizeof headFresh);
    std::memset(ridx, 0, sizeof ridx);
    std::memset(lspeed, 0, sizeof lspeed);
    std::memset(lfrac, 0, sizeof lfrac);
    std::memset(hL, 0, sizeof hL);
    std::memset(hR, 0, sizeof hR);
    // Original quirk: the second clear targets loop 0's left buffer again, so loop 1's left buffer
    // keeps its old contents.
    if (bufSize > 0) {
        bufL[0].zero();
        bufR[0].zero();
        bufR[1].zero();
    }
    for (int k = 0; k < 6; k++) hpf[k].reset();
    beatInc = (bpm * 0x1.1111111111111p-6) / sr;  // bpm * (1/60) / sr
    loopLen = std::min(bufSize, f2i((float)((sr * 60.0 * lenBeats) / bpm)));
    refreshAll();
}

void Loop::prepare(double rate) {
    if (sr == rate) return;
    sr = rate;
    for (int k = 0; k < 6; k++) {
        hpf[k].sr = rate;
        hpf[k].reset();
    }
    reset();
}

void Loop::setTempo(double tempo) {
    if (bpm == tempo) return;
    bpm = tempo;
    beatInc = (bpm * 0x1.1111111111111p-6) / sr;
    loopLen = std::min(bufSize, f2i((float)((sr * 60.0 * lenBeats) / bpm)));
}

void Loop::setPlaying(bool on) {
    playing = on;
    if (on) localBeat = beat;
}

void Loop::config(const char *name, float v) {
    static const char *names[NCTL] = {
        "LEN", "FADE", "TRANS", "THRESHOLD", "STEPS", "STEPFADE", "SPEEDTAP0", "SPEEDTAP1",
        "SPEEDTAP2", "PULSETAP0", "PULSETAP1", "PULSETAP2", "RESET", "READY", "MODE", "RETREC",
        "RETWAIT", "RETGATE", "RETTRANS", "RETPTAP0", "RETPTAP1", "RETPTAP2", "RETPULSE0",
        "RETPULSE1", "RETPULSE2", "RETRECB", "RETLIMATT", "@LENMIN", "@LENMAX", "@FADEMAX",
        "@TRANSMIN", "@TRANSMAX", "@THRMIN", "@THRMAX", "@THRHOLD", "@STEPSMAX", "@SPEEDMAX",
        "@RMSTIMES", "@LOWCUT", "@BUFTIME"};
    for (int i = 0; i < NCTL; i++)
        if (!std::strcmp(name, names[i])) { setControl(i, v); return; }
}

void Loop::refreshAll() {
    for (int i = 0; i < NCTL; i++) update(i);
}

// ---------------------------------------------------------------- controls
void Loop::makePattern(int t, int) {
    const float fs = (float)(steps - 1);
    const int pulses = f2iRound(ctl[PULSETAP0 + t] * fs) + 1;
    if (tapSteps[t] == steps && tapPulses[t] == pulses) return;
    tapPulses[t] = pulses;
    patPending[t] = true;
    int acc = 0;
    for (int i = 0; i < steps; i++) {
        const int idx = srem(i + t, steps);
        acc += pulses;
        const bool bit = acc >= steps;
        if (bit) acc -= steps;
        if (idx >= 0 && idx < 64) patNext[t][idx] = bit;  // steps > 64 would overrun in the original
    }
}

void Loop::speedUpdate(int t) {
    const float s = ctl[SPEEDTAP0 + t];
    const bool r = s < 0.5f;
    const double d = 2.0 * (double)s;
    const double x = r ? 1.0 - d : d - 1.0;
    speed[t] = lerpf((float)x, 1.0f, ctl[SPEEDMAX]);
    rev[t] = r;
    lspeed[prev][t] = speed[t];
    lrev[prev][t] = r;
}

void Loop::update(int i) {
    dirty[i] = false;
    switch (i) {
    case LEN: case LENMIN: case LENMAX:
        lenBeats = (double)roundf(lerpf(ctl[LEN], ctl[LENMIN], ctl[LENMAX]));
        loopLen = std::min(bufSize, f2i((float)((sr * 60.0) * lenBeats / bpm)));
        break;
    case FADE: case FADEMAX: {
        const float b = roundf(lerpf(ctl[FADE], 0.0f, ctl[FADEMAX]) * 10.0f);
        fadeLen = f2i((float)(((sr * 6.0) * (double)b) / bpm));
        break;
    }
    case TRANS: case TRANSMIN: case TRANSMAX: {
        const float b = (float)((double)roundf(lerpf(ctl[TRANS], ctl[TRANSMIN], ctl[TRANSMAX]) * 10.0f) * 0.1);
        transInc = b > 0 ? (float)(bpm / ((double)b * (60.0 * sr))) : 1.0f;
        break;
    }
    case THRESHOLD: case THRMIN: case THRMAX:
        thr = (float)((double)dbAmp(lerpf(ctl[THRESHOLD], ctl[THRMIN], ctl[THRMAX])) * 0x1.1eb851eb851ecp-2);
        break;
    case STEPS: case STEPSMAX:
        steps = f2iRound(lerpf(ctl[STEPS], 1.0f, ctl[STEPSMAX]));
        for (int t = 0; t < 3; t++) makePattern(t, 0);
        break;
    case PULSETAP0: case PULSETAP1: case PULSETAP2:
        makePattern(i - PULSETAP0, 0);
        break;
    case STEPFADE:
        stepFade = ctl[STEPFADE] * 0.5f;
        break;
    case SPEEDTAP0: case SPEEDTAP1: case SPEEDTAP2:
        speedUpdate(i - SPEEDTAP0);
        break;
    case SPEEDMAX:
        for (int t = 0; t < 3; t++) speedUpdate(t);
        break;
    case RESET: {
        const int r = f2iRound(ctl[RESET] * 10.0f);
        if (r == resetVal) break;
        resetVal = r;
        clearAll();
        break;
    }
    case READY: {
        const int r = f2iRound(ctl[READY] * 10.0f);
        if (r == readyVal) break;
        readyVal = r;
        if (mode == 0 || direct) {
            armed = true;
            ctl[RETWAIT] = 0.2f;
        } else {
            armed = !armed;
            ctl[RETWAIT] = armed ? 0.1f : 0.0f;
        }
        break;
    }
    case MODE: {
        const int m = f2iRound(ctl[MODE] * 10.0f);
        if (m == mode) break;
        mode = m;
        direct = (m == 5);
        armed = (m == 0 || m == 5);
        if (direct) {
            ctl[RETGATE] = 0.1f;
            ctl[RETWAIT] = 0.2f;
        } else {
            ctl[RETWAIT] = (m == 0) ? 0.2f : 0.0f;
        }
        ctl[RETLIMATT] = 0x1.89374cp-10f;  // 0.0015
        if (direct) clearAll();
        break;
    }
    case THRHOLD:
        holdLen = f2i((float)(sr * (double)ctl[THRHOLD]));
        break;
    case RMSTIMES:
        rmsCoef = expf((float)(-1.0 / (sr * (double)ctl[RMSTIMES])));
        break;
    case LOWCUT: {
        const float f = std::fmax(ctl[LOWCUT], 1.0f);
        for (int k = 0; k < 6; k++) hpf[k].set(Hpf4::MIN, f);
        break;
    }
    case BUFTIME: {
        const int n = f2i((float)(sr * (double)ctl[BUFTIME]));
        if (n == bufSize) break;
        bufSize = n;
        const size_t sz = n > 0 ? (size_t)n : 0;
        for (int L = 0; L < 2; L++) {
            bufL[L].assign(sz);
            bufR[L].assign(sz);
            full[L] = false;
            wpos[L] = 0;
        }
        loopLen = std::min(bufSize, f2i((float)((sr * 60.0 * lenBeats) / bpm)));
        break;
    }
    default:  // RET* ports: written by the module only
        break;
    }
}

// ---------------------------------------------------------------- record / clear / transition
void Loop::clearAll() {
    recording = false;
    if (mode != 0 && !direct) armed = false;
    cur = (cur + 1) & 1;
    wpos[cur] = 0;
    full[cur] = false;
    startTransition();
    ctl[RETRECB] = direct ? kRecBEnd : 0.0f;
    ctl[RETWAIT] = (mode == 0 || direct) ? 0.2f : 0.0f;
    ctl[RETREC] = 0;
}

void Loop::startTransition() {
    transActive = !direct;
    prev = cur;
    const int L = prev;
    for (int t = 0; t < 3; t++) {
        headFresh[L][t] = fadeLen > 0;
        lspeed[L][t] = speed[t];
        lrev[L][t] = rev[t];
        lfrac[L][t] = 0;
        float *l = hL[L][t], *r = hR[L][t];
        if (rev[t]) {
            int idx = wpos[cur] ? wpos[cur] : loopLen;
            ridx[L][t] = idx - 1;
            l[3] = r[3] = 0;
            readSample(L, t, -1, ridx[L][t], l[2], r[2]);
            readSample(L, t, -1, ridx[L][t], l[1], r[1]);
            readSample(L, t, -1, ridx[L][t], l[0], r[0]);
        } else {
            ridx[L][t] = full[cur] ? wpos[cur] : 0;
            l[0] = r[0] = 0;
            readSample(L, t, 1, ridx[L][t], l[1], r[1]);
            readSample(L, t, 1, ridx[L][t], l[2], r[2]);
            readSample(L, t, 1, ridx[L][t], l[3], r[3]);
        }
    }
    ctl[RETTRANS] = direct ? 0.0f : 0.1f;
}

void Loop::tryStartRec() {
    bool go = false;
    switch (mode) {
    case 0: go = gate; break;
    case 1: case 2: go = armed && gate; break;
    case 3: case 4: go = armed && beatTick; break;
    default: break;
    }
    if (!go) return;
    recording = true;
    recBeatTick = false;
    recPhase = recBeatInt = recBeatPos = 0;
    cur = (cur + 1) & 1;
    wpos[cur] = 0;
    full[cur] = false;
    ctl[RETRECB] = 0;
    ctl[RETWAIT] = 0.2f;
    ctl[RETREC] = (float)((double)(cur + 1) * 0.1);
}

void Loop::tryStopRec() {
    const bool fl = full[cur];
    const bool x = recBeatTick || fl;
    if (mode == 0) {
        if (gate || !x) return;
        recording = false;
        if (fl) ctl[RETRECB] = (float)((double)loopLen * (kMs * beatInc));
        ctl[RETWAIT] = 0.2f;
        ctl[RETREC] = 0;
        return;
    }
    bool stop;
    switch (mode) {
    case 1: stop = (armed && gate) ? false : x; break;
    case 2: case 3: stop = armed ? fl : x; break;
    case 4: stop = armed ? false : x; break;
    default: stop = x; break;
    }
    if (!stop) return;
    recording = false;
    if (!direct) armed = false;
    if (fl) ctl[RETRECB] = (float)((double)loopLen * (kMs * beatInc));
    ctl[RETWAIT] = direct ? 0.2f : 0.0f;
    ctl[RETREC] = 0;
}

// ---------------------------------------------------------------- playback
// Byte at struct offset 0x10c + 64*t + i, as the original reads it (i may be -1 or >= steps).
uint8_t Loop::patAt(int t, int i) const {
    const int off = 64 * t + i;  // relative to the first active pattern
    if (off >= 0 && off < 192) return pat[off / 64][off % 64];
    if (off >= 192 && off < 384) return patNext[(off - 192) / 64][(off - 192) % 64];
    if (off < 0 && off >= -12) {  // env[] floats at +0x100..+0x10b
        uint8_t b[12];
        std::memcpy(b, env, 12);
        return b[12 + off];
    }
    return 0;
}

float Loop::envelope(int t, float g) {
    if (patPending[t]) {
        if (env[t] > 0) {
            env[t] = env[t] - pulseInc;
            if (env[t] < 0) env[t] = 0;
        } else {
            patPending[t] = false;
            tapSteps[t] = steps;
            std::memcpy(pat[t], patNext[t], 64);
        }
    } else if (env[t] < 1.0f) {
        env[t] = pulseInc + env[t];
        if (env[t] > 1.0f) env[t] = 1.0f;
    }
    g = env[t] * g;
    ctl[RETPTAP0 + t] = g > 0 ? 0.1f : 0.0f;
    return g;
}

void Loop::readSample(int L, int t, int dir, int &idx, float &oL, float &oR) {
    const bool fl = full[L];
    const int wp = wpos[L];
    if (!fl && wp == 0) {
        oL = oR = 0;
        idx = 0;
        ctl[RETPTAP0 + t] = 0;
        return;
    }
    const int len = fl ? loopLen : wp;
    if (len <= 0 || bufL[L].empty()) {  // degenerate (no buffer); the original would read null
        oL = oR = 0;
        return;
    }
    const int lenm1 = len - 1;
    const int xf = std::min(fadeLen, (len < 1 ? len : len - 1) >> 1);
    const int st = tapSteps[t];
    float g = 1.0f;
    if (st >= 2) {
        const int span = len - xf;
        int pos = idx;
        if (fl) {
            pos = idx - wp;
            if (pos < 0) pos += len;
        }
        const int m = srem(pos, span);
        const float sp = ((float)m * (float)st) / (float)span;
        const int step = f2i(sp);
        if (step != tapStep[t]) {
            ctl[RETPULSE0 + t] = toggleParity(ctl[RETPULSE0 + t]);
            tapStep[t] = step;
        }
        if (!patAt(t, step)) {
            g = 0;
        } else if (stepFade > 0) {
            const float sf = stepFade;
            const float fr = sp - (float)step;
            if (fr <= sf) {
                g = patAt(t, srem(step - 1, st)) ? 1.0f : fr / sf;
            } else if ((1.0 - (double)sf) > (double)fr) {
                g = 1.0f;
            } else {
                g = patAt(t, srem(step + 1, st)) ? 1.0f : (float)((1.0 - (double)fr) / (double)sf);
            }
        }
    }
    g = envelope(t, g);

    // Reads past the buffer (only after shrinking @BUFTIME mid-loop) return 0 here.
    const int bs = (int)bufL[L].size();
    auto BL = [&](int i) { return (i >= 0 && i < bs) ? bufL[L][i] : 0.0f; };
    auto BR = [&](int i) { return (i >= 0 && i < bs) ? bufR[L][i] : 0.0f; };
    if (xf == 0) {
        oL = BL(idx) * g;
        oR = BR(idx) * g;
        if (dir == 0) return;
        if (dir < 0) {
            const int old = idx;
            idx = old - 1;
            if (old <= 0) {
                idx = lenm1;
                if (st <= 1) ctl[RETPULSE0 + t] = toggleParity(ctl[RETPULSE0 + t]);
            }
        } else {
            idx = idx + 1;
            if (idx >= len) {
                idx = 0;
                if (st <= 1) ctl[RETPULSE0 + t] = toggleParity(ctl[RETPULSE0 + t]);
            }
        }
        return;
    }

    const int start = fl ? wp : 0;
    const int endx = srem(start + xf - 1, len);
    int i = idx;
    int k = -1;
    if (start > endx) {
        if (i >= start) k = i - start;
        else if (i <= endx) k = (len - start) + i;
    } else if (start <= i && i <= endx) {
        k = i - start;
    }
    if (k != -1 && !headFresh[L][t]) {
        int j = k + (wp - xf);
        if (j < 0) j += len;
        if (j >= len) j -= len;
        const float a = (float)(k + 1) / (float)(xf + 1);
        const double na = 1.0 - (double)a;
        oL = (float)(std::fma(na, (double)BL(j), (double)(BL(i) * a)) * (double)g);
        oR = (float)(std::fma(na, (double)BR(j), (double)(BR(i) * a)) * (double)g);
    } else {
        oL = BL(i) * g;
        oR = BR(i) * g;
    }
    if (dir == 0) return;
    int zs = wp - xf;
    if (zs < 0) zs += len;
    if (dir < 0) {
        if (i == wp) {
            headFresh[L][t] = false;
            if (st <= 1) ctl[RETPULSE0 + t] = toggleParity(ctl[RETPULSE0 + t]);
            i = zs;
        }
        idx = (i - 1 < 0) ? lenm1 : i - 1;
    } else {
        const int n = (i + 1 >= len) ? 0 : i + 1;
        idx = n;
        if (n == zs) {
            idx = start;
            headFresh[L][t] = false;
            if (st <= 1) ctl[RETPULSE0 + t] = toggleParity(ctl[RETPULSE0 + t]);
        }
    }
}

void Loop::tapPlay(int L, int t, float &oL, float &oR) {
    float *l = hL[L][t], *r = hR[L][t];
    const float fr = lfrac[L][t];
    const bool rv = lrev[L][t];
    const float tp = rv ? 1.0f - fr : fr;
    oL = interpBSpline(l[0], l[1], l[2], l[3], tp);
    oR = interpBSpline(r[0], r[1], r[2], r[3], tp);
    float f = lspeed[L][t] + fr;
    const int n = f2i(f);
    if (n) {
        int idx = ridx[L][t];
        for (int c = 0; c < n; c++) {
            if (rv) {
                l[3] = l[2]; l[2] = l[1]; l[1] = l[0];
                r[3] = r[2]; r[2] = r[1]; r[1] = r[0];
                readSample(L, t, -1, idx, l[0], r[0]);
            } else {
                l[0] = l[1]; l[1] = l[2]; l[2] = l[3];
                r[0] = r[1]; r[1] = r[2]; r[2] = r[3];
                readSample(L, t, 1, idx, l[3], r[3]);
            }
        }
        f = f - (float)n;
        ridx[L][t] = idx;
    }
    lfrac[L][t] = f;
}

void Loop::mix() {
    float oL[3], oR[3];
    if (!transActive) {
        for (int t = 0; t < 3; t++) tapPlay(prev, t, oL[t], oR[t]);
    } else {
        const bool use0 = !recording || cur == 1;
        const bool use1 = !recording || cur == 0;
        const float T = transPos;
        for (int t = 0; t < 3; t++) {  // per tap: loop 0 then loop 1
            float aL = 0, aR = 0, bL = 0, bR = 0;
            if (use0) tapPlay(0, t, aL, aR);
            if (use1) tapPlay(1, t, bL, bR);
            const double w0 = 1.0 - (double)T;
            oL[t] = std::fmaf(T, bL, (float)(w0 * (double)aL));
            oR[t] = std::fmaf(T, bR, (float)(w0 * (double)aR));
        }
        const float target = (float)prev;
        float x = transPos;
        bool end = false;
        if (x < target) {
            x = transInc + x;
            if (x >= 1.0f) { x = 1.0f; end = true; }
        } else {
            x = x - transInc;
            if (x <= 0.0f) { x = 0.0f; end = true; }
        }
        transPos = x;
        if (end) {
            transActive = false;
            ctl[RETTRANS] = 0;
        }
    }
    for (int t = 0; t < 3; t++) {
        hpf[2 * t].in = oL[t];
        hpf[2 * t + 1].in = oR[t];
    }
    for (int k = 0; k < 6; k++) {
        hpf[k].process();
        out[TAP00 + k] = hpf[k].out;
    }
}

// Direct mode: the input passes through, gated by the tap patterns on the module's own beat clock.
float Loop::directGain(int t) {
    float g = 1.0f;
    const double b = localBeat / lenBeats;
    const int bi = d2i(b);
    const int st = tapSteps[t];
    if (st < 2) {
        // lastLoopBeat is shared by the three taps, so in practice only tap 0 toggles.
        if (lastLoopBeat != bi) {
            lastLoopBeat = bi;
            ctl[RETPULSE0 + t] = toggleParity(ctl[RETPULSE0 + t]);
        }
    } else {
        const double sp = (b - (double)bi) * (double)st;
        const int step = d2i(sp);
        if (step != tapStep[t]) {
            ctl[RETPULSE0 + t] = toggleParity(ctl[RETPULSE0 + t]);
            tapStep[t] = step;
        }
        if (!patAt(t, step)) {
            g = 0;
        } else if (stepFade > 0) {
            const float sf = stepFade;
            const float fr = (float)(sp - (double)step);
            if (sf >= fr) {
                g = patAt(t, srem(step - 1, st)) ? 1.0f : fr / sf;
            } else if ((1.0 - (double)sf) > (double)fr) {
                g = 1.0f;
            } else {
                g = patAt(t, srem(step + 1, st)) ? 1.0f : (float)((1.0 - (double)fr) / (double)sf);
            }
        }
    }
    return envelope(t, g);
}

// ---------------------------------------------------------------- sampler hooks
void Loop::importLoop(const float *l, const float *r, int n) {
    impL.assign(l, l + n);
    impR.assign(r, r + n);
    importLen = n;
    importPending = true;
}

void Loop::doImport() {
    recording = false;
    if (mode != 0 && !direct) armed = false;
    cur = (cur + 1) & 1;
    full[cur] = false;
    const int ll = std::min(loopLen, bufSize);
    if (ll > 0) {
        std::fill(bufL[cur].begin(), bufL[cur].begin() + ll, 0.0f);
        std::fill(bufR[cur].begin(), bufR[cur].begin() + ll, 0.0f);
    }
    const int n = std::min(importLen, loopLen);
    for (int i = 0; i < n && i < (int)impL.size(); i++) {
        bufL[cur][i] = impL[i];
        bufR[cur][i] = impR[i];
    }
    impL.clear(); impL.shrink_to_fit();
    impR.clear(); impR.shrink_to_fit();
    if (n == loopLen) {
        wpos[cur] = 0;
        full[cur] = true;
    } else {
        // length snapped to whole beats (round half away from zero)
        wpos[cur] = d2i(std::round((double)n * beatInc) / beatInc);
    }
    startTransition();
    ctl[RETRECB] = (float)((double)(full[cur] ? loopLen : wpos[cur]) * (kMs * beatInc));
    ctl[RETWAIT] = (mode == 0 || direct) ? 0.2f : 0.0f;
    ctl[RETREC] = 0;
}

void Loop::requestSnapshot(float *l, float *r) {
    snapL = l;
    snapR = r;
    snapReady = false;
    snapReq = true;
}

void Loop::doSnapshot() {
    const int L = prev;
    const int wp = wpos[L];
    int n = 0;
    if (full[L]) {
        for (int i = wp; i < loopLen; i++, n++) { snapL[n] = bufL[L][i]; snapR[n] = bufR[L][i]; }
        for (int i = 0; i < wp; i++, n++) { snapL[n] = bufL[L][i]; snapR[n] = bufR[L][i]; }
    } else {
        for (int i = 0; i < wp; i++, n++) { snapL[n] = bufL[L][i]; snapR[n] = bufR[L][i]; }
    }
    snapLen = n;
}

int Loop::snapshotDone() {
    if (!snapReady) return -1;
    snapReady = false;
    return snapLen;
}

// ---------------------------------------------------------------- per sample
void Loop::process() {
    for (int i = 0; i < NCTL; i++)
        if (dirty[i]) update(i);
    const float a = in[IN0], b = in[IN1];

    if (direct) {
        const float e0 = directGain(0), e1 = directGain(1), e2 = directGain(2);
        out[TAP00] = e0 * a;
        out[TAP10] = e0 * b;
        out[TAP01] = e1 * a;
        out[TAP11] = e1 * b;
        out[TAP02] = e2 * a;  // original quirk: both tap-2 outputs take IN0
        out[TAP12] = e2 * a;
        if (importPending) {
            impL.clear(); impR.clear();
            importPending = false;
        }
        if (snapReq) {
            snapLen = 0;
            snapReq = false;
            snapReady = true;
        }
    } else {
        // input level detector on CIN (power, one-pole smoothed) with hold
        const float p = std::fmaf(in[CIN1], in[CIN1], in[CIN0] * in[CIN0]);
        rms = std::fmaf(rms - p, rmsCoef, p);
        const float lev = sqrtf(rms);
        if (gate) {
            if (lev >= thr) {
                holdCnt = 0;
                ctl[RETGATE] = 0.1f;
            } else {
                holdCnt++;
                if (holdCnt == holdLen) {
                    gate = false;
                    ctl[RETGATE] = 0;
                } else {
                    ctl[RETGATE] = 0.1f;
                }
            }
        } else if (lev <= thr) {
            ctl[RETGATE] = 0;
            if (holdCnt > 0) holdCnt--;
        } else if (holdCnt == 0) {
            gate = true;
            ctl[RETGATE] = 0.1f;
        } else {
            holdCnt = holdLen;
            ctl[RETGATE] = 0;
        }

        if (!recording) tryStartRec();
        if (recording) {
            int w = wpos[cur];
            if (w >= 0 && w < bufSize) {  // the original writes unconditionally
                bufL[cur][w] = a;
                bufR[cur][w] = b;
            }
            w++;
            if (w >= loopLen) {
                w = 0;
                full[cur] = true;
                recPhase = 0;
            }
            wpos[cur] = w;
            recBeatPos = beatInc + recBeatPos;
            const double tb = std::trunc(recBeatPos);
            recBeatTick = tb != recBeatInt;
            recBeatInt = tb;
            recPhase = recPhase + beatInc;
            ctl[RETRECB] = (float)(full[cur] ? -(recPhase * kMs) : recPhase * kMs);
            tryStopRec();
            if (prev != cur && !recording) startTransition();
        }
        if (importPending && beatTick) {
            doImport();
            importPending = false;
        }
        if (snapReq) {
            doSnapshot();
            snapReq = false;
            snapReady = true;
        }
        mix();
    }

    localBeat = beatInc + localBeat;
    const double tb = std::trunc(localBeat);
    beatTick = tb != lastBeatInt;
    lastBeatInt = tb;
}

}  // namespace sf
