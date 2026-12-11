// SYNCLFO reference implementation, written from spec/synclfo.md.
#include "synclfo.hpp"

#include <cmath>
#include <cstring>

#include "lfo_common.hpp"

namespace sf {

using namespace lc;

void SyncLfo::init(double rate, double tempo, const LfoTable *tbl, int n) {
    playing = xfade = squareMode = toggle = false;
    sr = rate;
    bpm = tempo;
    beat = 0;
    divisor = 1;
    tables = tbl;
    ntables = tbl ? n : 0;
    std::memset(dirty, 0, sizeof dirty);
    lastPulse = 0;
    xfPos = 0;
    wave = 0;
    pulseCount = 0;
    outIndex = 0;
    len = 0;
    data = nullptr;
    refPos[0] = refPos[1] = readPos[0] = readPos[1] = 0;
    refFrac[0] = refFrac[1] = readFrac[0] = readFrac[1] = 0;
    incFrac[0] = incFrac[1] = 0;
    incInt[0] = incInt[1] = 0;
    std::memset(ctl, 0, sizeof ctl);
    randGain = 1.0f;
    prevY = 0;
    baseFreq = 0;
    ratio = 0;
    square = 1.0f;
    xfInc = (float)(10.0 / sr);
    rampInc = (float)(20.0 / sr);
    std::memset(hist, 0, sizeof hist);
    headOut[0] = headOut[1] = 0;
    refreshAll();
}

void SyncLfo::reset() {
    toggle = false;
    lastPulse = 0;
    randGain = 1.0f;
    prevY = 0;
    square = 1.0f;
    pulseCount = 0;
    xfInc = (float)(10.0 / sr);
    rampInc = (float)(20.0 / sr);
    std::memset(hist, 0, sizeof hist);
    headOut[0] = headOut[1] = 0;
    refreshAll();
}

void SyncLfo::prepare(double rate) {
    if (sr == rate) return;
    sr = rate;
    reset();
}

void SyncLfo::config(const char *name, float v) {
    static const char *names[12] = {"PULSE", "MODE", "RATE", "RATE10", "DEPTH", "RAND",
                                    "PHASE", "OUT0", "OUT1", "OUT2", "OUT3", "OUT4"};
    for (int i = 0; i < 12; i++)
        if (!std::strcmp(name, names[i])) { setControl(i, v); return; }
}

float SyncLfo::rnd01() {
    uint32_t u;
    if (rand32) {
        u = rand32(randCtx);
    } else {
        xs ^= xs << 13;
        xs ^= xs >> 17;
        xs ^= xs << 5;
        u = xs;
    }
    return (float)u * 0x1p-32f;
}

void SyncLfo::refreshAll() {
    if (!tables) return;
    int found = 0;
    for (int i = 0; i < 10; i++) map[i] = -1;
    for (int i = 0; i < ntables && found < 10; i++) map[found++] = i;
    if (!found) return;
    for (int i = 0; i < NCTL; i++) update(i);
}

// Increment of the reference head and its phase re-sync to the engine beat (head 0 only).
void SyncLfo::syncHead0() {
    float rateMul = 1.0f;
    if (bpm > 0) rateMul = (float)(bpm / ((double)(float)divisor * 60.0));
    float inc = 0;
    if (baseFreq > 0) inc = (ratio * rateMul) / baseFreq;
    incInt[0] = f2i(inc);
    incFrac[0] = inc - std::trunc(inc);

    double secs = 0;
    if (bpm > 0) secs = (beat * 60.0) / bpm;
    const double x = std::trunc(sr * secs) * ((double)incFrac[0] + (double)incInt[0]);
    const double xi = std::trunc(x);
    long p = 2;
    if (len) {
        const long v = d2l(xi);
        p = v - sdivl(v, len) * len + 2;
    }
    if (!(p < len)) p -= len;
    refPos[0] = p;
    refFrac[0] = (float)(x - xi);
}

// Read head h from the reference head plus the PHASE offset. The four history samples always land
// in head 0's history (orig +0xa0), whichever head is set.
void SyncLfo::head(int h) {
    if (len == 0) return;
    const float s = refFrac[h] + (float)refPos[h];
    double off = 0;
    if (baseFreq > 0) off = (sr * (double)ratio * (double)ctl[PHASE]) / (double)baseFreq;
    const float t = (float)(off + (double)s);
    const int ti = f2i(t);
    const long p = (long)ti - ((len > (long)ti) ? 0 : len);
    readPos[h] = p;
    readFrac[h] = t - std::trunc(t);
    hist[0][0] = s16(data, p);
    long q = p ? p : len;
    hist[0][1] = s16(data, q - 1);
    q = (q - 1) ? q - 1 : len;
    hist[0][2] = s16(data, q - 1);
    q = (q - 1) ? q - 1 : len;
    hist[0][3] = s16(data, q - 1);
}

void SyncLfo::setTempo(double tempo) {
    if (bpm == tempo) return;
    bpm = tempo;
    syncHead0();
    head(0);
    if (xfade) head(1);
}

void SyncLfo::setPlaying(bool on) {
    playing = on;
    if (!on) return;
    xfade = true;
    xfPos = 0;
    refPos[1] = refPos[0];
    readPos[1] = refPos[0];
    refFrac[1] = refFrac[0];
    readFrac[1] = refFrac[0];
    headOut[1] = headOut[0];
    incFrac[1] = incFrac[0];
    std::memcpy(hist[1], hist[0], sizeof hist[0]);
    incInt[1] = incInt[0];
    // re-sync head 0 with the existing increment
    double secs = 0;
    if (bpm > 0) secs = (beat * 60.0) / bpm;
    const double x = std::trunc(sr * secs) * ((double)incInt[0] + (double)incFrac[0]);
    const double xi = std::trunc(x);
    long p = 2;
    if (len) {
        const long v = d2l(xi);
        p = v - sdivl(v, len) * len + 2;
    }
    if (!(p < len)) p -= len;
    refPos[0] = p;
    refFrac[0] = (float)(x - xi);
    head(0);
}

void SyncLfo::update(int i) {
    dirty[i] = false;
    if ((i & ~1) == 2) {  // RATE, RATE10
        int d = d2i((double)std::trunc(ctl[RATE10] * 64.0f) * 10.0) + f2i(ctl[RATE] * 9.0f);
        if (d <= 1) d = 1;
        if (divisor == d) return;
        divisor = d;
        syncHead0();
        head(0);
        if (xfade) head(1);
        return;
    }
    if (i == MODE) {
        const int m = f2iRound(ctl[MODE] * 10.0f);
        squareMode = m > 4;
        outIndex = m % 5;
        for (int k = OUT0; k <= OUT4; k++) ctl[k] = 0;
        return;
    }
    if (i == WAVE) {
        xfade = false;
        int w = f2iRound(ctl[WAVE] * 10.0f);
        if (w > 9) w = 0;
        if (w < 0) w = 0;  // negative index in the original (unreachable)
        int slot = map[w];
        if (slot == -1) slot = 0;  // original: bank slot 0 (not an LFO table); unreachable
        wave = slot;
        const LfoTable &T = tables[slot];
        data = T.data;
        len = T.len;
        baseFreq = T.baseFreq;
        ratio = 0;
        if (sr > 0) ratio = (float)(T.rate / sr);
        syncHead0();
        head(0);
        return;
    }
    if (i == PHASE) {
        head(0);
        if (xfade) head(1);
    }
}

void SyncLfo::advance(int h) {
    const int n0 = incInt[h];
    // reference head: integer/fraction counter only
    float f = incFrac[h] + refFrac[h];
    int n = n0;
    if (f >= 1.0f) n = n0 + 1;
    f = (f < 1.0f) ? f : f + -1.0f;
    if (len < (long)n) n = (int)((unsigned)n - (unsigned)sdivl(n, len) * (unsigned)len);
    long p = refPos[h];
    if (n >= 5) {
        p = p + (long)(unsigned)(n - 4);
        if (!(p < len)) p -= len;
        n = 4;
    }
    while (n) {
        p = (p + 1 >= len) ? 0 : p + 1;
        n--;
    }
    refPos[h] = p;
    refFrac[h] = f;

    // read head: output, then advance with history reads
    const float t = readFrac[h];
    long q = readPos[h];
    headOut[h] = interpQuad(hist[h][3], hist[h][2], hist[h][1], hist[h][0], t);
    float g = incFrac[h] + t;
    int m = (g < 1.0f) ? n0 : n0 + 1;
    if (len < (long)m) m = (int)((unsigned)m - (unsigned)sdivl(m, len) * (unsigned)len);
    if (m >= 5) {
        q = q + (long)(unsigned)(m - 4);
        if (!(q < len)) q -= len;
        m = 4;
    }
    if (m != 0) {
        float h0 = hist[h][0], h1 = hist[h][1], h2 = hist[h][2], h3 = hist[h][3];
        while (m--) {
            h3 = h2;
            h2 = h1;
            h1 = h0;
            q = (q + 1 >= len) ? 0 : q + 1;
            h0 = s16(data, q);
        }
        hist[h][0] = h0;
        hist[h][1] = h1;
        hist[h][2] = h2;
        hist[h][3] = h3;
    }
    readPos[h] = q;
    readFrac[h] = (g < 1.0f) ? g : g + -1.0f;
}

void SyncLfo::process() {
    for (int i = 0; i < NCTL; i++)
        if (dirty[i]) update(i);

    const bool xf = xfade;
    advance(0);
    float v;
    if (xf) {
        advance(1);
        const double o1 = (double)headOut[1];
        const double d = std::fma(-(double)xfPos, o1, o1);  // out1 - pos*out1, fused
        const float m = headOut[0] * xfPos;
        v = (float)(d + (double)m);
        xfPos = xfInc + xfPos;
        if (xfPos >= 1.0f) xfade = false;
    } else {
        v = headOut[0];
    }

    if (lastPulse != ctl[PULSE]) {
        lastPulse = ctl[PULSE];
        pulseCount++;
        if (pulseCount >= divisor) {
            pulseCount = 0;
            toggle = !toggle;
        }
    }

    float sq = square;
    if (toggle) {
        if (!(sq >= 1.0f)) {
            sq = rampInc + sq;
            square = sq;
            if (sq >= 1.0f) square = sq = 1.0f;
        }
    } else {
        if (!(sq <= -1.0f)) {
            sq = sq - rampInc;
            square = sq;
            if (!(sq > -1.0f)) square = sq = -1.0f;
        }
    }

    float y = squareMode ? sq : v;
    const float prev = prevY;
    prevY = y;
    const float rnd = ctl[RAND];
    if (rnd > 0) {
        float gsel;
        if (!(prev >= 0) && !(y < 0)) {
            const float r = rnd01();
            gsel = std::fmaf(-r, rnd, 1.0f);  // 1 - r*RAND, fused
            randGain = gsel;
        } else {
            gsel = randGain;
        }
        y = gsel * y;
    }
    // outIndex can only be negative for MODE < 0 (then, as in the original, a lower port is hit)
    ctl[OUT0 + outIndex] = (float)(((double)ctl[DEPTH] + -0.5) * (double)y);
}

}  // namespace sf
