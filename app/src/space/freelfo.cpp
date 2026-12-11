// FREELFO reference implementation, written from spec/freelfo.md.
#include "freelfo.hpp"

#include <cmath>
#include <cstring>

#include "lfo_common.hpp"

namespace sf {

using namespace lc;

void FreeLfo::init(double rate, const LfoTable *tbl, int n) {
    sr = rate;
    tables = tbl;
    ntables = tbl ? n : 0;
    wave = 0;
    kinv = 1.0f;
    fmin = fmax = 0;
    incFrac = 0;
    incInt = 0;
    std::memset(dirty, 0, sizeof dirty);
    baseFreq = ratio = 0;
    len = 0;
    data = nullptr;
    pos[0] = pos[1] = 0;
    std::memset(ctl, 0, sizeof ctl);
    hist[0][0] = hist[0][1] = hist[0][2] = hist[0][3] = 0;
    frac[0] = frac[1] = 0;
    // hist[1][*] is left as it was (the original never clears it; the waveform refresh fills it).
    refreshAll();
}

void FreeLfo::reset() {
    hist[0][0] = hist[0][1] = hist[0][2] = hist[0][3] = 0;
    refreshAll();
}

void FreeLfo::prepare(double rate) {
    if (sr == rate) return;
    sr = rate;
    hist[0][0] = hist[0][1] = hist[0][2] = hist[0][3] = 0;
    refreshAll();
}

void FreeLfo::config(const char *name, float v) {
    static const char *names[NCTL] = {"RATE", "RATT", "DEPTH", "PHASE1", "OUT0", "OUT1", "WAVEFORM",
                                      "@FREQMIN", "@FREQMAX"};
    for (int i = 0; i < NCTL; i++)
        if (!std::strcmp(name, names[i])) { setControl(i, v); return; }
}

// The bank lookup: map[w] = index of the w-th LFO table, -1 when absent. Nothing happens when the
// bank holds no LFO table at all.
void FreeLfo::refreshAll() {
    if (!tables) return;
    int found = 0;
    for (int i = 0; i < 10; i++) map[i] = -1;
    for (int i = 0; i < ntables && found < 10; i++) map[found++] = i;
    if (!found) return;
    for (int i = 0; i < NCTL; i++) update(i);
}

void FreeLfo::rateUpdate(float fminUsed) {
    const double r = (double)ctl[RATE], ra = (double)ctl[RATT];
    double e = std::fma(-ra, r, r);        // RATE - RATT*RATE, fused
    e = e / (double)kinv;
    float f = exp10f_((float)e);           // (fmax/fmin)^(RATE*(1-RATT))
    float inc = 0;
    if (baseFreq > 0) inc = ((f * fminUsed) * ratio) / baseFreq;
    incInt = f2i(inc);
    incFrac = inc - std::trunc(inc);
}

void FreeLfo::setHead(int h) {
    if (len == 0) return;
    long p;
    float fr;
    if (h == 0) {
        p = len > 2 ? 2 : 2 - len;
        fr = 0;
    } else {
        const float s = frac[0] + (float)pos[0];
        double off = 0;
        if (baseFreq > 0) off = (sr * (double)ratio * (double)ctl[PHASE1]) / (double)baseFreq;
        const float t = (float)(off + (double)s);
        const int ti = f2i(t);
        fr = t - std::trunc(t);
        p = (long)ti - ((len > (long)ti) ? 0 : len);
    }
    pos[h] = p;
    frac[h] = fr;
    hist[h][0] = s16(data, p);
    long q = p ? p : len;
    hist[h][1] = s16(data, q - 1);
    q = q - 1 ? q - 1 : len;
    hist[h][2] = s16(data, q - 1);
    q = q - 1 ? q - 1 : len;
    hist[h][3] = s16(data, q - 1);
}

void FreeLfo::update(int i) {
    dirty[i] = false;
    if (i <= 1) {
        rateUpdate(fmin);
        return;
    }
    if (i == PHASE1) {
        setHead(1);
        return;
    }
    if (i == FREQMIN || i == FREQMAX) {
        fmin = ctl[FREQMIN];
        fmax = ctl[FREQMAX];
        float k = 1.0f;
        if (fmin > 0 && fmax > fmin) k = 1.0f / log10f(fmax / fmin);
        kinv = k;
        rateUpdate(fmin);
        return;
    }
    if (i != WAVEFORM) return;
    int w = f2iRound(ctl[WAVEFORM] * 10.0f);
    if (w > 9) w = 0;
    if (w < 0) w = 0;  // original indexes map[] with a negative value here (unreachable)
    int slot = map[w];
    // Original: -1 selects bank slot 0, which is not an LFO table (a recorder buffer). Unreachable in
    // the shipped configuration (WAVEFORM stays 0); we fall back to table 0.
    if (slot == -1) slot = 0;
    wave = slot;
    const LfoTable &T = tables[slot];
    data = T.data;
    len = T.len;
    baseFreq = T.baseFreq;
    ratio = 0;
    if (sr > 0) ratio = (float)(T.rate / sr);
    if (len != 0) {
        pos[0] = len > 2 ? 2 : 2 - len;
        frac[0] = 0;
        const long p = pos[0];
        long a = p ? p : len;
        long b = (a - 1) ? a - 1 : len;
        long c = (b - 1) ? b - 1 : len;
        hist[0][0] = s16(data, p);
        hist[0][1] = s16(data, a - 1);
        hist[0][2] = s16(data, b - 1);
        hist[0][3] = s16(data, c - 1);
    }
    setHead(1);
    rateUpdate(fmin);
}

void FreeLfo::advance(int h) {
    float fr = frac[h];
    long p = pos[h];
    const float v = interpOpt2x(hist[h][3], hist[h][2], hist[h][1], hist[h][0], fr);
    ctl[OUT0 + h] = (float)(std::fma((double)v, 0.5, 0.5) * (double)ctl[DEPTH]);

    const float f = incFrac + fr;
    long n = (long)incInt + (f >= 1.0f ? 1 : 0);
    int k = (int)n;
    if (len < n) k = (int)((unsigned)n - (unsigned)sdivl(n, len) * (unsigned)len);
    if (k >= 5) {
        p = p + (long)(k - 4);
        if (!(p < len)) p -= len;
        k = 4;
    }
    if (k != 0) {
        float h0 = hist[h][0], h1 = hist[h][1], h2 = hist[h][2], h3 = hist[h][3];
        while (k--) {
            h3 = h2;
            h2 = h1;
            h1 = h0;
            p = (p + 1 >= len) ? 0 : p + 1;
            h0 = s16(data, p);
        }
        hist[h][0] = h0;
        hist[h][1] = h1;
        hist[h][2] = h2;
        hist[h][3] = h3;
    }
    pos[h] = p;
    frac[h] = (f >= 1.0f) ? f + -1.0f : f;
}

void FreeLfo::process() {
    for (int i = 0; i < NCTL; i++)
        if (dirty[i]) update(i);
    advance(0);
    advance(1);
}

}  // namespace sf
