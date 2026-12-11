// IO module (type 1): our implementation of spec/io.md. Compile with -ffp-contract=off.
#include "io.hpp"
#include <cmath>
#include <cstdlib>
#include <cstring>
#if defined(__APPLE__)
#include <stdlib.h>  // arc4random
#endif

namespace sf {

namespace {
const double kDbToLn = 0x1.d791c5f888822p-4;   // ln(10)/20
const float  kS16 = 0x1.0002p-15f;              // 1/32767 as the original's float constant
const double kFollow = 0x1.e666666666666p+1;    // 3.8
// 4-point interpolator constants
const double kC2a = -0x1.b51feb59f1b40p-3, kC2b = 0x1.b44c2ed58d615p-3;
const double kC1a = 0x1.0b87dd8b9185cp-2,  kC1b = 0x1.fb78b0712f98cp-3;
const double kC0a = 0x1.b181b3751e11ep-2,  kC0b = 0x1.3a1c7c4198718p-4;

inline float lerpf(float a, float lo, float hi) { return std::fmaf(hi - lo, a, lo); }
inline float dbToLin(float db) { return std::exp((float)((double)db * kDbToLn)); }
inline int roundSel(float v) { return (int)std::lroundf(v * 10.0f); }  // fcvtas: ties away

// p0 oldest .. p3 newest, t = fractional position
inline float interp4(float p0, float p1, float p2, float p3, float t) {
    double u = (double)(t + -0.5f);
    double e1 = (double)(p2 + p1), e2 = (double)(p3 + p0);
    double o1 = (double)(p2 - p1), o2 = (double)(p3 - p0);
    double c2 = std::fma(e2, kC2b, e1 * kC2a);
    double c1 = std::fma(o2, kC1b, o1 * kC1a);
    double q  = std::fma(c2, u, c1);
    double c0 = std::fma(e2, kC0b, e1 * kC0a);
    return (float)std::fma(q, u, c0);
}

float levelLaw(float lev, float amp) {
    if (!(amp > 0.0f)) return lev;
    float v = (float)((double)lev + (double)lev + -1.0);
    float sel = v > 0.0f ? amp : 1.0f;
    return std::fmaf(sel, v, 1.0f);
}
} // namespace

void makeNoiseTable(const int16_t *s, long n, int16_t *out) {
    for (long i = 0; i < n; ++i) {
        float f = (float)s[i] * (1.0f / 32768.0f);
        out[i] = (int16_t)(int)(f * 32767.0f);
    }
}

float defaultRand() {
#if defined(__APPLE__)
    return (float)arc4random() * 0x1p-32f;
#else
    return (float)(uint32_t)std::rand() * 0x1p-32f;
#endif
}

// ------------------------------------------------------------------ NoiseSrc

NoiseSrc::~NoiseSrc() { std::free(ebuf); }

void NoiseSrc::init(double rate, const NoiseSample *b, int nb, RandFn r) {
    std::free(ebuf);
    *this = NoiseSrc();
    sr = rate; bank = b; nbank = nb; rnd = r ? r : defaultRand;
    cur = -1;
    par[4] = 0.0f; par[5] = -80.0f;
    reset();
}

void NoiseSrc::reset() {
    if (!bank || nbank <= 0) return;
    for (int i = 0; i < 11; ++i) table[i] = i < nbank ? i : -1;
    cur = -1;
    for (int i = 0; i < 7; ++i) if (i != 2) dirty[i] = false;
    update(0);
    update(1);
    update(2);
    update(6);
}

void NoiseSrc::update(int i) {
    dirty[i] = false;
    if (i == 0 || i == 3 || i == 5) {
        statOn = par[0] > 0.0f;
        statGain = dbToLin(lerpf(par[0], par[5], par[3]));
    }
    if (i == 1 || i == 4 || i == 5) {
        dynOn = par[1] > 0.0f;
        dynGain = dbToLin(lerpf(par[1], par[5], par[4]));
    }
    if (i == 2) {
        int k = roundSel(par[2]);
        if (k > 10 || k < 0) k = 0;
        int idx = table[k];
        if (idx == -1) idx = 0;
        if (idx == cur || !bank || idx >= nbank) return;
        cur = idx;
        const NoiseSample &s = bank[idx];
        data = s.data; len = s.frames; dur = s.duration;
        inc = sr > 0.0 ? (float)(s.fileRate / sr) : 0.0f;
        incInt = (int)inc;
        incFrac = inc - std::trunc(inc);
        // random start (arc4random in the original)
        double t = dur * (double)rnd();
        double x = t * sr;
        long base = (long)x;
        frac = (float)(t - std::trunc(x) / sr);   // NB: seconds, not samples (original quirk)
        long p = base + 1;
        if (p >= len) { base -= len; p -= len; }
        pos = p;
        long a1 = (p == 0) ? len : p;
        long a2 = (a1 - 1 == 0) ? len : a1 - 1;
        long a3 = (a2 - 1 == 0) ? len : a2 - 1;
        h[0] = (float)(int)data[base + 1] * kS16;
        h[1] = (float)(int)data[a1 - 1] * kS16;
        h[2] = (float)(int)data[a2 - 1] * kS16;
        h[3] = (float)(int)data[a3 - 1] * kS16;
    }
    if (i == 6) {
        elen = (int)(float)(sr * (double)par[6]);
        std::free(ebuf); ebuf = nullptr;
        eidx = 0; esum = 0;
        if (elen != 0) ebuf = (float *)std::calloc((size_t)elen, sizeof(float));
    }
}

void NoiseSrc::advance() {
    float t = frac;
    val = interp4(h[3], h[2], h[1], h[0], t);
    float f = incFrac + t;
    long n = incInt + (f >= 1.0f ? 1 : 0);
    if (len < n) n = (long)(int)((int)n - (int)(n / len) * (int)len);
    int steps = (int)n;
    if (steps >= 5) {
        long q = pos + (long)(unsigned)(steps - 4);
        pos = q - (q >= len ? len : 0);
        steps = 4;
    }
    for (; steps > 0; --steps) {
        pos = (pos + 1 < len) ? pos + 1 : 0;
        h[3] = h[2]; h[2] = h[1]; h[1] = h[0];
        h[0] = (float)(int)data[pos] * kS16;
    }
    frac = f >= 1.0f ? f + -1.0f : f;
}

void NoiseSrc::process() {
    for (int i = 0; i < 7; ++i) if (dirty[i]) update(i);
    if (!data) { out = 0; return; }
    advance();
    if (dynOn && ebuf) {
        float a = std::fabs(in);
        esum = (a + esum) - ebuf[eidx];
        ebuf[eidx] = a;
        eidx = (eidx + 1 == elen) ? 0 : eidx + 1;
        float env = (float)((double)(esum / (float)elen) * kFollow);
        env = std::fmin(env, 1.0f);
        out = lerpf(env, statOn ? statGain : 0.0f, dynGain) * val;
    } else if (statOn) {
        out = statGain * val;
    } else {
        out = 0.0f;
    }
}

// ------------------------------------------------------------------ Io

void Io::init(double rate, const NoiseSample *bank, int nbank, RandFn r) {
    sr = rate;
    for (float &v : ctl) v = 0;
    for (bool &d : dirty) d = false;
    for (float &v : sig) v = 0;
    a[0] = a[1] = b[0] = b[1] = 0;
    inGain[0] = inGain[1] = outGain[0] = outGain[1] = 0;
    muteA = muteB = fading = limOff = false;
    chmod.init(rate);  chmod.setFadeTime(0.3f);
    bypass.init(rate); bypass.setFadeTime(0.3f);
    noise[0].init(rate, bank, nbank, r);
    noise[1].init(rate, bank, nbank, r);
    lim.init(rate);
    lim.set(0, 1.0f); lim.set(1, 1.0f); lim.set(2, 1.0f);
    reset();
}

void Io::reset() {
    wr = rd = 0;
    fading = false;
    a[0] = a[1] = b[0] = b[1] = 0;
    if (muteA || muteB) { g = 0.0f; wait = 1.0f; } else { g = 1.0f; wait = 0.0f; }
    gStep = wStep = (float)(10.0 / sr);
    std::memset(dlyL, 0, sizeof dlyL);
    std::memset(dlyR, 0, sizeof dlyR);
    for (float &v : sig) v = 0;
    for (int i = 0; i < 18; ++i) update(i);
    lim.reset();
    noise[0].reset();
    noise[1].reset();
    chmod.reset();
    bypass.reset();
}

void Io::prepare(double rate) {
    if (sr == rate) return;
    sr = rate;
    lim.prepare(rate);
    noise[0].prepare(rate);
    noise[1].prepare(rate);
    chmod.prepare(rate);   // fade increment keeps the init rate (original quirk)
    bypass.prepare(rate);
    reset();
}

void Io::update(int i) {
    dirty[i] = false;
    switch (i) {
    case 0: case 1: case 9:
        inGain[0] = levelLaw(ctl[0], ctl[9]);
        inGain[1] = levelLaw(ctl[1], ctl[9]);
        break;
    case 2: case 3: case 10:
        outGain[0] = levelLaw(ctl[2], ctl[10]);
        outGain[1] = levelLaw(ctl[3], ctl[10]);
        break;
    case 4: chmod.select(roundSel(ctl[4])); break;
    case 5: bypass.select(roundSel(ctl[5])); break;
    case 6: noise[0].set(0, ctl[6]); noise[1].set(0, ctl[6]); break;
    case 7: noise[0].set(1, ctl[7]); noise[1].set(1, ctl[7]); break;
    case 8: noise[0].set(2, ctl[8]); noise[1].set(2, ctl[8]); break;
    case 11: lim.set(5, ctl[11]); break;
    case 12: lim.set(4, ctl[12]); break;
    case 13: lim.set(3, ctl[13]); break;
    case 14: noise[0].set(3, ctl[14]); noise[1].set(3, ctl[14]); break;
    case 15: noise[0].set(4, ctl[15]); noise[1].set(4, ctl[15]); break;
    case 16: noise[0].set(6, ctl[16]); noise[1].set(6, ctl[16]); break;
    case 17: {
        int d = (int)(ctl[17] * 1000.0f);
        int m = d >= 0 ? (d & 1023) : -((-d) & 1023);
        int r = wr - m;
        rd = r < 0 ? r + 1024 : r;
        break;
    }
    default: break;
    }
}

void Io::config(const char *name, float v) {
    static const char *names[18] = {
        "INLEVL", "INLEVR", "OUTLEVL", "OUTLEVR", "CHMOD", "BYPASS", "SNOISE", "DNOISE", "WNOISE",
        "INAMP", "OUTAMP", "LIMATTACK", "LIMRELEASE", "LIMHOLD", "NOISEDB", "NOISEDYNDB",
        "NOISEBUFTIME", "DLYSMPL"};
    if (*name == '@') ++name;
    for (int i = 0; i < 18; ++i)
        if (std::strcmp(name, names[i]) == 0) { set(i, v); return; }
}

void Io::process() {
    for (int i = 0; i < 18; ++i) if (dirty[i]) update(i);

    // mute fade (0.1 s ramps, 0.1 s wait before fading back in)
    if (fading) {
        if (muteA || muteB) {
            g = g - gStep;
            if (!(g > 0.0f)) { g = 0.0f; wait = 1.0f; fading = false; }
        } else if (wait > 0.0f) {
            wait = wait - wStep;
        } else {
            g = gStep + g;
            if (g >= 1.0f) { g = 1.0f; fading = false; }
        }
    }

    a[0] = hostIn[0]; a[1] = hostIn[1];
    a[0] = g * a[0];
    a[1] = a[1] * g;

    // CHMOD: four precomputed variants, selector output is one sample late
    float mid = (a[1] + a[0]) * 0.5f;
    chmod.sOut[0][0] = a[0]; chmod.sOut[1][0] = a[1];
    chmod.sOut[0][1] = mid;  chmod.sOut[1][1] = mid;
    chmod.sOut[0][2] = a[0]; chmod.sOut[1][2] = a[0];
    chmod.sOut[0][3] = a[1]; chmod.sOut[1][3] = a[1];
    a[0] = chmod.out[0]; a[1] = chmod.out[1];
    chmod.process();

    a[0] = inGain[0] * a[0];
    a[1] = inGain[1] * a[1];

    noise[0].in = a[0];
    noise[1].in = a[1];
    noise[0].process();
    noise[1].process();

    sig[2] = a[0]; sig[3] = a[1];
    bypass.sOut[0][1] = a[0]; bypass.sOut[1][1] = a[1];
    sig[4] = noise[0].out; sig[5] = noise[1].out;

    dlyL[wr] = a[0]; dlyR[wr] = a[1];
    sig[6] = dlyL[rd]; sig[7] = dlyR[rd];
    wr = (wr + 1 == 1024) ? 0 : wr + 1;
    rd = (rd + 1 == 1024) ? 0 : rd + 1;

    b[0] = sig[0]; b[1] = sig[1];
    bypass.sOut[0][0] = outGain[0] * b[0];
    bypass.sOut[1][0] = outGain[1] * b[1];
    b[0] = bypass.out[0]; b[1] = bypass.out[1];
    bypass.process();

    if (!limOff) {
        lim.in[0] = b[0]; lim.in[1] = b[1];
        lim.process();
        b[0] = lim.out[0]; b[1] = lim.out[1];
    }
    b[0] = g * b[0];
    b[1] = g * b[1];
    hostOut[0] = b[0]; hostOut[1] = b[1];
}

} // namespace sf
