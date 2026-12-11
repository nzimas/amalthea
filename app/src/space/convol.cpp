// CONVOL reference, written from spec/convol.md (our own code). Compile with -ffp-contract=off:
// every fused operation of the original is an explicit std::fma.
#include "convol.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <complex>
#include <cstring>
#ifdef __linux__
#include <pthread.h>
#endif

namespace sf {

namespace {

int truncS(float v) {  // fcvtzs w, s
    if (v != v) return 0;
    if (v >= 2147483648.0f) return 0x7fffffff;
    if (v < -2147483648.0f) return (int)0x80000000;
    return (int)v;
}
int truncD(double v) {  // fcvtzs w, d
    if (v != v) return 0;
    if (v >= 2147483648.0) return 0x7fffffff;
    if (v < -2147483648.0) return (int)0x80000000;
    return (int)v;
}
int roundAway(float v) {  // fcvtas w, s
    if (v != v) return 0;
    if (v >= 2147483648.0f) return 0x7fffffff;
    if (v < -2147483648.0f) return (int)0x80000000;
    return (int)std::lround(v);
}
float lerpf(float t, float a, float b) { return std::fma(b - a, t, a); }  // 10000d8e4

// ---- real FFT with vDSP_fft_zrip's packed layout and scaling --------------------------------------
// forward: re[0] = 2*DC, im[0] = 2*Nyquist, re[k] + i*im[k] = 2*X[k] (X = plain DFT, e^-).
// inverse: x[j] = sum over the full Hermitian spectrum of Y[k] e^{+2 pi i jk/N} (no 1/N), so
// inverse(forward(x)) = 2N x. SPACE: in float (vDSP's own rounding is not reproducible anyway; the
// result differs from the plug-in's at its FFT rounding, about -130 dB), no allocation: the caller
// gives 2B floats of scratch.
class RealFft {
  public:
    explicit RealFft(int n) : n_(n), m_(n / 2), rotr_(n / 2), roti_(n / 2), rev_(n / 2) {
        const double tp = 0x1.921fb54442d18p+2;
        std::vector<float> twr(m_), twi(m_);
        for (int k = 0; k < m_; ++k) {
            twr[k] = (float)std::cos(-tp * k / m_); twi[k] = (float)std::sin(-tp * k / m_);
            rotr_[k] = (float)std::cos(-tp * k / n_); roti_[k] = (float)std::sin(-tp * k / n_);
        }
        // each stage's twiddles in a row (the same values as twr[j * step]), forward and inverse (sign flipped)
        for (int len = 4; len <= m_; len <<= 1) {
            const int step = m_ / len, half = len / 2;
            for (int j = 0; j < half; ++j) {
                swr_.push_back(twr[j * step]); swf_.push_back(twi[j * step]); swb_.push_back(-twi[j * step]);
            }
        }
        int bits = 0;
        while ((1 << bits) < m_) ++bits;
        for (int i = 0; i < m_; ++i) {
            int r = 0;
            for (int b = 0; b < bits; ++b) r |= ((i >> b) & 1) << (bits - 1 - b);
            rev_[i] = r;
        }
    }
    // x (n floats) -> re, im (m each); re/im may alias x (x is read first). z: n floats of scratch.
    void forward(const float *x, float *re, float *im, float *z) const {
        float *zr = z, *zi = z + m_;
        for (int j = 0; j < m_; ++j) { const int r = rev_[j]; zr[r] = x[2 * j]; zi[r] = x[2 * j + 1]; }
        cfft(zr, zi, false);
        const float z0r = zr[0], z0i = zi[0];
        re[0] = 2.0f * (z0r + z0i);
        im[0] = 2.0f * (z0r - z0i);
        for (int k = 1; k < m_; ++k) {
            const float ar = zr[k], ai = zi[k], br = zr[m_ - k], bi = -zi[m_ - k];
            const float sr = ar + br, si = ai + bi, dr = ai - bi, di = -(ar - br);   // (a - b) * -i
            re[k] = sr + (rotr_[k] * dr - roti_[k] * di);
            im[k] = si + (rotr_[k] * di + roti_[k] * dr);
        }
    }
    // re, im (m each) -> x (n floats); x may alias re/im. z: n floats of scratch.
    void inverse(const float *re, const float *im, float *x, float *z) const {
        float *zr = z, *zi = z + m_;
        for (int k = 0; k < m_; ++k) {
            float ar, ai, br, bi;
            if (k == 0) { ar = re[0]; ai = 0; br = im[0]; bi = 0; }
            else { ar = re[k]; ai = im[k]; br = re[m_ - k]; bi = -im[m_ - k]; }
            const float er = ar + br, ei = ai + bi, dr = ar - br, di = ai - bi;
            const float orr = dr * rotr_[k] + di * roti_[k], oi = di * rotr_[k] - dr * roti_[k];   // * conj(rot)
            const int r = rev_[k];
            zr[r] = er - oi;   // e + i*o
            zi[r] = ei + orr;
        }
        cfft(zr, zi, true);
        for (int j = 0; j < m_; ++j) { x[2 * j] = zr[j]; x[2 * j + 1] = zi[j]; }
    }

  private:
    // in-place iterative radix-2 on split complex floats, input in bit-reversed order, no scaling. Every butterfly
    // as ever (the same operations, the same twiddles); split arrays and each stage's twiddles in a row, so the
    // compiler runs four butterflies at once.
    void cfft(float *__restrict ar, float *__restrict ai, bool inv) const {
        for (int i = 0; i < m_; i += 2) {   // first stage: w = 1
            const float ur = ar[i], ui = ai[i], vr = ar[i + 1], vi = ai[i + 1];
            ar[i] = ur + vr; ai[i] = ui + vi; ar[i + 1] = ur - vr; ai[i + 1] = ui - vi;
        }
        const float *tw = swr_.data(), *twi = inv ? swb_.data() : swf_.data();
        for (int len = 4; len <= m_; len <<= 1) {
            const int half = len / 2;
            for (int i = 0; i < m_; i += len) {
                float *__restrict pr = ar + i, *__restrict pi = ai + i, *__restrict qr = ar + i + half, *__restrict qi = ai + i + half;
                for (int j = 0; j < half; ++j) {
                    const float wr = tw[j], wi = twi[j];
                    const float vr = qr[j] * wr - qi[j] * wi, vi = qr[j] * wi + qi[j] * wr;
                    const float ur = pr[j], ui = pi[j];
                    pr[j] = ur + vr; pi[j] = ui + vi;
                    qr[j] = ur - vr; qi[j] = ui - vi;
                }
            }
            tw += half; twi += half;
        }
    }
    int n_, m_;
    std::vector<float> rotr_, roti_, swr_, swf_, swb_;
    std::vector<int> rev_;
};

const RealFft &fftFor(int B) {  // B = partition size, FFT size 2B
    static const RealFft f128(128), f1024(1024), f8192(8192);
    return B == 64 ? f128 : (B == 512 ? f1024 : f8192);
}

// Forward-transform a slot of 2B floats in place: [time(B) | zeros(B)] -> [re(B) | -im(B)],
// imaginary k >= 1 negated, im[0] (Nyquist) kept: the original's ctoz/fft_zript/vneg/re-negate.
// z: 2B floats of scratch.
void slotForward(float *slot, int B, float *z) {
    fftFor(B).forward(slot, slot, slot + B, z);
    for (int k = 1; k < B; ++k) slot[B + k] = -slot[B + k];
}

// acc (2B, conjugated packed spectrum) -> time domain (2B) in place. z: 2B floats of scratch.
void accInverse(float *acc, int B, float *z) {
    for (int k = 1; k < B; ++k) acc[B + k] = -acc[B + k];
    fftFor(B).inverse(acc, acc + B, acc, z);
}

// acc += a * b on conjugated packed spectra; the original's vDSP_vma / vDSP_vmsb / vDSP_vneg
// sequence (vma and vmsb are fused on arm64) and the separate DC / Nyquist products. One pass
// (the same operations on each element, in the same order).
void mac(float *acc, const float *a, const float *b, int B) {
    const float c0r = acc[0], a0r = a[0], b0r = b[0];
    const float c0i = acc[B], a0i = a[B], b0i = b[B];
    float *cr = acc, *ci = acc + B;
    const float *ar = a, *ai = a + B, *br = b, *bi = b + B;
    for (int k = 0; k < B; ++k) {
        const float t = std::fma(ai[k], bi[k], -std::fma(ar[k], br[k], cr[k]));
        cr[k] = -t;
        ci[k] = std::fma(ai[k], br[k], std::fma(ar[k], bi[k], ci[k]));
    }
    cr[0] = std::fma(b0r, a0r, c0r);
    ci[0] = std::fma(b0i, a0i, c0i);
}

// Output scale per level: 0.0632f / (4 * FFT size) (vDSP's forward x2 twice, inverse x N).
const float SCALE_S = 0x1.02de00p-13f;  // 0x39016f00 = 0.0632/512
const float SCALE_M = 0x1.02de00p-16f;  // 0x37816f00 = 0.0632/4096
const float SCALE_L = 0x1.02de00p-19f;  // 0x36016f00 = 0.0632/32768

// 4-point, 4th-order interpolator used for PITCH (10000db84). (ym1, y0, y1, y2, frac in [0,1)).
float pitchInterp(float ym1, float y0, float y1, float y2, float frac) {
    const double E0a = 0x1.d36a094e11e83p-2, E0b = 0x1.64b1a52341400p-5;
    const double O1a = 0x1.e3b41c3a23680p-2, O1b = 0x1.6a38cae8a33d8p-3;
    const double E2a = -0x1.03c35343b6624p-2, E2b = 0x1.03cef661dd430p-2;
    const double O3a = -0x1.844561939d8a9p-2, O3b = 0x1.e997eeb31029ep-4;
    const double E4a = 0x1.5c565a38e03fdp-5, E4b = -0x1.5f5ddeb222818p-5;
    float z = frac + -0.5f;
    float e1 = y1 + y0, o1 = y1 - y0, e2 = y2 + ym1, o2 = y2 - ym1;
    double de1 = e1, do1 = o1, de2 = e2, do2 = o2;
    float c0 = (float)std::fma(de2, E0b, de1 * E0a);
    float c1 = (float)std::fma(do2, O1b, do1 * O1a);
    float c2 = (float)std::fma(de2, E2b, de1 * E2a);
    float c3 = (float)std::fma(do2, O3b, do1 * O3a);
    float c4 = (float)std::fma(de1, E4a, de2 * E4b);
    float r = std::fma(z, c4, c3);
    r = std::fma(r, z, c2);
    r = std::fma(r, z, c1);
    return std::fma(r, z, c0);
}

}  // namespace

// ---- vDSP_vrampmul model ------------------------------------------------------------------------
void vrampmulApple(float *p, int align, float &start, float step, long N) {
    if (N == 0) return;
    float s = start, d = step;
    long i = 0;
    if (N >= 4) {
        int a = align & 3;
        while (a != 0) {  // scalar head until the pointer is 16-byte aligned
            p[i] = p[i] * s;
            s = s + d;
            ++i;
            --N;
            a = (a + 1) & 3;
            if (N == 0) { start = s; return; }
        }
        float V[8][4];
        for (int k = 0; k < 4; ++k) V[0][k] = std::fma((float)k, d, s);
        float d4 = 4.0f * d;
        if (N >= 32) {
            float d8 = 8.0f * d, d16 = 16.0f * d;
            for (int k = 0; k < 4; ++k) {
                V[1][k] = V[0][k] + d4;
                V[2][k] = V[0][k] + d8;
                V[3][k] = V[2][k] + d4;
                V[4][k] = V[0][k] + d16;
                V[5][k] = V[1][k] + d16;
                V[6][k] = V[2][k] + d16;
                V[7][k] = V[3][k] + d16;
            }
            float d32 = d16 + d16;
            while (N >= 32) {
                for (int r = 0; r < 8; ++r)
                    for (int k = 0; k < 4; ++k) p[i + 4 * r + k] = p[i + 4 * r + k] * V[r][k];
                for (int r = 0; r < 8; ++r)
                    for (int k = 0; k < 4; ++k) V[r][k] = V[r][k] + d32;
                i += 32;
                N -= 32;
            }
        }
        while (N >= 4) {
            for (int k = 0; k < 4; ++k) p[i + k] = p[i + k] * V[0][k];
            for (int k = 0; k < 4; ++k) V[0][k] = V[0][k] + d4;
            i += 4;
            N -= 4;
        }
        s = V[0][0];
    }
    while (N > 0) {
        p[i] = p[i] * s;
        s = s + d;
        ++i;
        --N;
    }
    start = s;
}

// ---- library IR loading --------------------------------------------------------------------------
void loadLibraryIr(const int32_t *pcm, long totalFrames, long start, long len, bool normalisedFlag,
                   double gain, std::vector<float> &L, std::vector<float> &R) {
    if (len > 793800) len = 793800;
    if (start < 0) start = 0;
    if (start + len > totalFrames) len = std::max(0L, totalFrames - start);
    L.resize((size_t)len);
    R.resize((size_t)len);
    const float k = 0x1p-31f;
    for (long i = 0; i < len; ++i) {
        L[(size_t)i] = (float)pcm[2 * (start + i)] * k;
        R[(size_t)i] = (float)pcm[2 * (start + i) + 1] * k;
    }
    if (!normalisedFlag) {
        float g = (float)gain;
        for (long i = 0; i < len; ++i) { L[(size_t)i] *= g; R[(size_t)i] *= g; }
    }
}

// ---- IR preprocessing (100010880) ---------------------------------------------------------------
bool preprocessIr(const std::vector<float> &srcL, const std::vector<float> &srcR, double srcRate,
                  IrParams &p, ProcessedIr &o) {
    const long N = (long)srcL.size();
    const bool stereo = !srcR.empty();
    if (N == 0) {
        o.n = 0;
        o.P = 0x2fc0;
        o.secs = 0;
        o.L.assign(0x2fc0, 0.0f);
        o.R.assign(stereo ? 0x2fc0 : 0, 0.0f);
        return false;
    }
    if (!(p.pitch > 0.0f)) p.pitch = 1.0f;
    const float pitch = p.pitch;
    double fN = (double)(float)N;
    int n = truncD(std::fma(-(double)p.cut, fN, fN) / (double)pitch);
    float nf = (float)n;
    o.n = n;
    o.secs = (double)nf / srcRate;
    int P = 0x2fc0;
    if (n >= 0x2fc0) {
        int t = n - 0xfc0;
        P = ((t + ((t & 0xfff) ? 0x1000 : 0)) & ~0xfff) | 0xfc0;
    }
    o.P = P;
    o.L.assign((size_t)P, 0.0f);
    o.R.assign(stereo ? (size_t)P : 0, 0.0f);
    float *L = o.L.data(), *R = stereo ? o.R.data() : nullptr;

    if (n <= 0) return true;   // not reachable with LEN in [0,1] (cut <= 0.99)
    if (pitch == 1.0f) {
        // (cut < 0 would make n > N: the original then over-reads its source; we stop at N)
        size_t cnt = (size_t)std::min<long>(n, N);
        std::memcpy(L, srcL.data(), sizeof(float) * cnt);
        if (stereo) std::memcpy(R, srcR.data(), sizeof(float) * cnt);
    } else {
        // 4-point resampler, phase accumulated in double, read position advanced in whole samples
        auto at = [N](const std::vector<float> &v, long i) { return i < N ? v[(size_t)i] : 0.0f; };
        float lm1 = 0, l0 = srcL[0], l1 = srcL[(size_t)(1 % N)], l2 = srcL[(size_t)(2 % N)];
        float rm1 = 0, r0 = 0, r1 = 0, r2 = 0;
        if (stereo) { r0 = srcR[0]; r1 = srcR[(size_t)(1 % N)]; r2 = srcR[(size_t)(2 % N)]; }
        double phase = 0.0;
        long idx = 2;
        for (int i = 0; i < n; ++i) {
            float fr = (float)phase;
            L[i] = pitchInterp(lm1, l0, l1, l2, fr);
            if (stereo) R[i] = pitchInterp(rm1, r0, r1, r2, fr);
            phase += (double)pitch;
            while (phase >= 1.0) {
                ++idx;
                lm1 = l0; l0 = l1; l1 = l2; l2 = at(srcL, idx);
                if (stereo) { rm1 = r0; r0 = r1; r1 = r2; r2 = at(srcR, idx); }
                phase += -1.0;
            }
        }
    }
    // buffers are 16-byte aligned (malloc), so the Amplify ramp starts aligned
    float r = p.ramp;
    if (!(r <= 1.0f && r >= -1.0f)) {   // |ramp| > 1 (or NaN)
        float st = (r > 0.0f) ? 1.0f : std::fabs(r);
        float step = (float)((((r > 0.0f) ? -1.0 : 1.0) + (double)r) / (double)nf);
        float s1 = st, s2 = st;
        vrampmulApple(L, 0, s1, step, n);
        if (stereo) vrampmulApple(R, 0, s2, step, n);
    }
    if (p.fade > 0.0f) {
        int m = truncS(p.fade * nf);
        float step = (float)(-1.0 / (double)m);
        float s1 = 1.0f, s2 = 1.0f;
        int off = n - m;
        vrampmulApple(L + off, off & 3, s1, step, m);
        if (stereo) vrampmulApple(R + off, off & 3, s2, step, m);
    }
    if (p.reverse == 1) {
        std::reverse(L, L + n);
        if (stereo) std::reverse(R, R + n);
    }
    return true;
}

// ---- module ---------------------------------------------------------------------------------------
void Convol::clearState() {
    finishLarge(false);   // (no range in flight while the state goes)
    planStale = true;
    in[0] = in[1] = out[0] = out[1] = 0;
    iS = iM = iL = 0;
    oS = oM = oL = 0;
    pS = 0x300;       // slot 6 of 7
    pM = 0x1800;      // slot 6 of 7
    pL = 0x18e000;    // slot 199 of 200
    cS = cM = cL = 0;
    hS = 2 * SB;
    hM = 2 * MB;
    hL = 2 * LB;
    kS = kM = kL = 0;
    if (stub) return;
    for (int c = 0; c < 2; ++c) {
        fdlS[c].assign((size_t)SN * 2 * SB, 0.0f);
        fdlM[c].assign((size_t)MN * 2 * MB, 0.0f);
        fdlL[c].assign((size_t)LMAX * 2 * LB, 0.0f);
        accS[c].assign(2 * SB, 0.0f);
        accM[c].assign(2 * MB, 0.0f);
        accL[c].assign(2 * LB, 0.0f);
        ovS[c].assign(SB, 0.0f);
        ovM[c].assign(MB, 0.0f);
        ovL[c].assign(LB, 0.0f);
        outS[c].assign(SB, 0.0f);
        outM[c].assign(MB, 0.0f);
        outL[c].assign(LB, 0.0f);
    }
}

void Convol::markDirty() {
    if (!libDirty) {
        libDirty = true;
        workerCountdown = workerDelay;
    }
}

void Convol::pushParam(int i) {
    if (!hasSlot) return;
    switch (i) {
    case LEN: {
        float v = (float)((double)ctl[LEN] * 0x1.fae147ae147aep-1);  // * 0.99
        if (irp.cut != v) { irp.cut = v; markDirty(); }
        return;
    }
    case FADE:
        if (irp.fade != ctl[FADE]) { irp.fade = ctl[FADE]; markDirty(); }
        return;
    case PITCH: {
        float x = ctl[PITCH], v;
        if (x < 0.5f) v = lerpf(x + x, ctl[PITCHMIN], 1.0f);
        else v = lerpf(x + x + -1.0f, 1.0f, ctl[PITCHMAX]);
        if (irp.pitch != v) { irp.pitch = v; markDirty(); }
        return;
    }
    case RAMP: {
        float x = ctl[RAMP], v;
        if (x < 0.5f) v = lerpf(x + x, ctl[RAMPMIN], -1.0f);
        else v = lerpf(x + x + -1.0f, 1.0f, ctl[RAMPMAX]);
        if (irp.ramp != v) { irp.ramp = v; markDirty(); }
        return;
    }
    case REVERSE: {
        int v = roundAway(ctl[REVERSE] * 10.0f);
        if (irp.reverse != v) { irp.reverse = v; markDirty(); }
        return;
    }
    default: return;
    }
}

void Convol::update(int i) {
    dirty[i] = false;
    if (i <= REVERSE) pushParam(i);
}

void Convol::init(double rate) {
    sr = rate;
    if (!stub) fftZ.assign(2 * LB, 0.0f);
    for (int i = 0; i < NCTL; ++i) { ctl[i] = 0; dirty[i] = false; }
    in[0] = in[1] = out[0] = out[1] = 0;
    for (Bank &b : bank) { b.ready = false; b.secs = 0; }
    active = 0;
    reset();
}

void Convol::reset() {
    fadingIn = fadingOut = false;
    g = 1.0f;
    gStep = (float)(10.0 / sr);
    if (hasSlot && !stub) {  // register the "IR ready" callback: marks the library entry dirty
        callbackSet = true;
        markDirty();
    }
    clearState();
    for (int i = LEN; i <= REVERSE; ++i) { dirty[i] = false; pushParam(i); }
    for (int i = RETLEN; i < NCTL; ++i) dirty[i] = false;
}

void Convol::prepare(double rate) {
    if (sr == rate) return;
    sr = rate;
    reset();
}

void Convol::setControl(int i, float v) {
    if (ctl[i] == v) return;
    ctl[i] = v;
    dirty[i] = true;
}

void Convol::config(const char *name, float v) {
    static const char *names[NCTL] = {"LEN", "FADE", "PITCH", "RAMP", "REVERSE", "RETLEN",
                                      "@PITCHMIN", "@PITCHMAX", "@RAMPMIN", "@RAMPMAX"};
    for (int i = 0; i < NCTL; ++i)
        if (!std::strcmp(name, names[i])) setControl(i, v);
}

void Convol::setIr(const std::vector<float> &L, const std::vector<float> &R) {
    srcL = L;
    srcR = R;
    markDirty();
}

void Convol::buildBank(Bank &b, const ProcessedIr &ir) {
    std::vector<float> z(2 * LB);   // FFT scratch (this runs on the worker)
    b.secs = (float)ir.secs;
    const int P = ir.P;
    int nl = (P - SN * SB - MN * MB) / LB;
    if (nl > LMAX) nl = LMAX;
    b.numLarge = nl;
    b.spacing = nl ? LB / nl : 0;
    const float *src[2] = {ir.L.data(), ir.R.empty() ? ir.L.data() : ir.R.data()};
    // (a mono IR would crash the original: it reads the missing right channel)
    for (int c = 0; c < 2; ++c) {
        b.s[c].assign((size_t)SN * 2 * SB, 0.0f);
        b.m[c].assign((size_t)MN * 2 * MB, 0.0f);
        b.l[c].assign((size_t)std::max(nl, 1) * 2 * LB, 0.0f);
        long pos = 0;
        for (int k = 0; k < SN; ++k, pos += SB) {
            float *slot = &b.s[c][(size_t)k * 2 * SB];
            std::memcpy(slot, src[c] + pos, sizeof(float) * SB);
            std::memset(slot + SB, 0, sizeof(float) * SB);
            slotForward(slot, SB, z.data());
        }
        for (int k = 0; k < MN; ++k, pos += MB) {
            float *slot = &b.m[c][(size_t)k * 2 * MB];
            std::memcpy(slot, src[c] + pos, sizeof(float) * MB);
            std::memset(slot + MB, 0, sizeof(float) * MB);
            slotForward(slot, MB, z.data());
        }
        for (int k = 0; k < nl; ++k, pos += LB) {
            float *slot = &b.l[c][(size_t)k * 2 * LB];
            std::memcpy(slot, src[c] + pos, sizeof(float) * LB);
            std::memset(slot + LB, 0, sizeof(float) * LB);
            slotForward(slot, LB, z.data());
        }
    }
    b.ready = true;
}

void Convol::buildIdle(IrParams &p) {
    ProcessedIr ir;
    if (preprocessIr(srcL, srcR, srcRate, p, ir) && callbackSet) buildBank(bank[1 - active], ir);
}

void Convol::runWorker() {
    libDirty = false;
    ProcessedIr ir;
    bool have = preprocessIr(srcL, srcR, srcRate, irp, ir);
    if (have && callbackSet) buildBank(bank[1 - active], ir);
    swapRequest = true;   // set even when nothing was built
}

void Convol::convolve(float &l, float &r) {
    Bank &b = bank[active];
    if (!b.ready) return;  // no IR yet: the (scaled) input passes through
    if (planStale && b.numLarge > 0) planLarge();
    float x[2] = {l, r};
    float y[2];
    // 1. write the input into the three delay lines, read the three output buffers
    for (int c = 0; c < 2; ++c) {
        fdlS[c][(size_t)iS] = x[c];
        fdlM[c][(size_t)iM] = x[c];
        fdlL[c][(size_t)iL] = x[c];
    }
    ++iS;
    for (int c = 0; c < 2; ++c) {
        float v = outS[c][(size_t)oS];
        v = outM[c][(size_t)oM] + v;
        v = outL[c][(size_t)oL] + v;
        y[c] = v;
    }
    ++iM; ++iL; ++oS; ++oM; ++oL;
    int oldCS = cS;
    ++cS; ++cM; ++cL;

    // 2. small level (64): one spread MAC every 10 samples, block every 64
    if (oldCS >= 9) {
        for (int c = 0; c < 2; ++c)
            mac(accS[c].data(), &fdlS[c][(size_t)pS], &b.s[c][(size_t)hS], SB);
        pS = (pS < 2 * SB) ? 0x300 : pS - 2 * SB;
        hS += 2 * SB;
        cS = 0;
    }
    if (oS == SB) {
        for (int c = 0; c < 2; ++c) std::memset(&fdlS[c][(size_t)iS], 0, sizeof(float) * SB);
        iS -= SB;
        for (int c = 0; c < 2; ++c) {
            slotForward(&fdlS[c][(size_t)iS], SB, fftZ.data());
            mac(accS[c].data(), &fdlS[c][(size_t)iS], &b.s[c][0], SB);
        }
        pS = kS * 2 * SB;
        kS = (kS + 1) % SN;
        iS = kS * 2 * SB;
        hS = 2 * SB;
        cS = 0;
        for (int c = 0; c < 2; ++c) {
            float *a = accS[c].data();
            accInverse(a, SB, fftZ.data());
            for (int j = 0; j < SB; ++j) outS[c][(size_t)j] = a[j] + ovS[c][(size_t)j];
            std::memcpy(ovS[c].data(), a + SB, sizeof(float) * SB);
            std::memset(a, 0, sizeof(float) * 2 * SB);
            for (int j = 0; j < SB; ++j) outS[c][(size_t)j] = outS[c][(size_t)j] * SCALE_S;
        }
        oS = 0;
    }

    // 3. medium level (512): one spread MAC every 74 samples, block every 512
    if (cM >= 74) {
        for (int c = 0; c < 2; ++c)
            mac(accM[c].data(), &fdlM[c][(size_t)pM], &b.m[c][(size_t)hM], MB);
        pM = (pM < 2 * MB) ? 0x1800 : pM - 2 * MB;
        hM += 2 * MB;
        cM = 0;
    }
    if (oM == MB) {
        for (int c = 0; c < 2; ++c) std::memset(&fdlM[c][(size_t)iM], 0, sizeof(float) * MB);
        iM -= MB;
        for (int c = 0; c < 2; ++c) {
            slotForward(&fdlM[c][(size_t)iM], MB, fftZ.data());
            mac(accM[c].data(), &fdlM[c][(size_t)iM], &b.m[c][0], MB);
        }
        pM = kM * 2 * MB;
        kM = (kM + 1) % MN;
        iM = kM * 2 * MB;
        hM = 2 * MB;
        cM = 0;
        for (int c = 0; c < 2; ++c) {
            float *a = accM[c].data();
            accInverse(a, MB, fftZ.data());
            for (int j = 0; j < MB; ++j) outM[c][(size_t)j] = a[j] + ovM[c][(size_t)j];
            std::memcpy(ovM[c].data(), a + MB, sizeof(float) * MB);
            std::memset(a, 0, sizeof(float) * 2 * MB);
            for (int j = 0; j < MB; ++j) outM[c][(size_t)j] = outM[c][(size_t)j] * SCALE_M;
        }
        oM = 0;
    }

    // 4. large level (4096): one spread MAC every spacing+1 samples, block every 4096. The MACs themselves are the
    // plan's (planLarge): here the counters only, and a range now and then if the worker is behind (or absent).
    if (cL > b.spacing) {
        if (b.numLarge == 0)   // (no large partitions: the plug-in's own step, never met with SpaceFields' IRs)
            for (int c = 0; c < 2; ++c) mac(accL[c].data(), &fdlL[c][(size_t)pL], &b.l[c][(size_t)hL], LB);
        pL -= 2 * LB;
        if (pL < 0) pL = (b.numLarge - 1) * 2 * LB;
        hL += 2 * LB;
        cL = 0;
    }
    if (b.numLarge > 0) {
        ++lSample;
        const int due = (lSample * LRANGES + LB - 1) / LB - (lHasWorker ? LRANGES / 4 : 0);
        if (lNext.load(std::memory_order_relaxed) < due) takeRange();
    }
    if (oL == LB) {
        if (b.numLarge > 0) finishLarge(true);
        for (int c = 0; c < 2; ++c) std::memset(&fdlL[c][(size_t)iL], 0, sizeof(float) * LB);
        iL -= LB;
        // the two channels' blocks are independent: the right one on the worker (if it is there to take it)
        if (lHasWorker) {
            bJob.store(1, std::memory_order_release);
            lCv.notify_one();
        }
        largeBlock(0, fftZ.data());
        int open = 1;
        if (!lHasWorker || bJob.compare_exchange_strong(open, 2, std::memory_order_acq_rel)) largeBlock(1, fftZ.data());
        else while (bJob.load(std::memory_order_acquire) != 3) {}
        bJob.store(0, std::memory_order_relaxed);
        int next = b.numLarge ? (kL + 1) % b.numLarge : 0;
        pL = kL * 2 * LB;
        kL = next;
        iL = kL * 2 * LB;
        hL = 2 * LB;
        cL = 0;
        planStale = true;
        oL = 0;
    }
    l = y[0];
    r = y[1];
}

void Convol::largeBlock(int c, float *z) {
    const Bank &b = bank[active];
    slotForward(&fdlL[c][(size_t)iL], LB, z);
    mac(accL[c].data(), &fdlL[c][(size_t)iL], &b.l[c][0], LB);
    float *a = accL[c].data();
    accInverse(a, LB, z);
    for (int j = 0; j < LB; ++j) outL[c][(size_t)j] = a[j] + ovL[c][(size_t)j];
    std::memcpy(ovL[c].data(), a + LB, sizeof(float) * LB);
    std::memset(a, 0, sizeof(float) * 2 * LB);
    for (int j = 0; j < LB; ++j) outL[c][(size_t)j] = outL[c][(size_t)j] * SCALE_L;
}

// ---- the large level's spread MACs, planned (ours; the plug-in's arithmetic) ------------------------------------
void Convol::planLarge() {
    const Bank &b = bank[active];
    // replay the plug-in's counters to the next block: the pairs it multiplies, in order
    int o = oL, c = cL, p = pL, h = hL, n = 0;
    while (true) {
        ++o; ++c;
        if (c > b.spacing) {
            if (n <= LMAX) { planP[n] = p; planH[n] = h; }
            ++n;
            p -= 2 * LB;
            if (p < 0) p = (b.numLarge - 1) * 2 * LB;
            h += 2 * LB;
            c = 0;
        }
        if (o >= LB) break;
    }
    planN = std::min(n, LMAX + 1);
    if (lHasWorker) lFpcr.store(fpcrGet(), std::memory_order_relaxed);
    planBank = active;
    planStale = false;
    lSample = 0;
    lDone.store(0, std::memory_order_relaxed);
    lNext.store(0, std::memory_order_release);
    lGen.fetch_add(1, std::memory_order_release);
}

void Convol::runRange(int q) {
    const int per = LB / LCH, ch = q / per, k0 = (q % per) * LCH;
    float *acc = accL[ch].data();
    const std::vector<float> &bl = bank[planBank].l[ch];
    const std::vector<float> &fl = fdlL[ch];
    float *cr = acc, *ci = acc + LB;
    for (int i = 0; i < planN; ++i) {   // as mac(): the same operations on each bin, the pairs in the plug-in's order
        const float *a = &fl[(size_t)planP[i]], *bb = &bl[(size_t)planH[i]];
        const float *ar = a, *ai = a + LB, *br = bb, *bi = bb + LB;
        float c0r = 0, c0i = 0;
        if (k0 == 0) { c0r = acc[0]; c0i = acc[LB]; }
        for (int k = k0; k < k0 + LCH; ++k) {
            const float t = std::fma(ai[k], bi[k], -std::fma(ar[k], br[k], cr[k]));
            cr[k] = -t;
            ci[k] = std::fma(ai[k], br[k], std::fma(ar[k], bi[k], ci[k]));
        }
        if (k0 == 0) {
            cr[0] = std::fma(br[0], ar[0], c0r);
            ci[0] = std::fma(bi[0], ai[0], c0i);
        }
    }
}

bool Convol::takeRange() {
    const int q = lNext.fetch_add(1, std::memory_order_acq_rel);
    if (q >= LRANGES) return false;
    runRange(q);
    lDone.fetch_add(1, std::memory_order_release);
    return true;
}

void Convol::finishLarge(bool compute) {
    if (compute) { while (takeRange()) {} }
    else {
        const int claimed = std::min(lNext.exchange(LRANGES, std::memory_order_acq_rel), (int)LRANGES);
        lDone.fetch_add(LRANGES - claimed, std::memory_order_acq_rel);
    }
    while (lDone.load(std::memory_order_acquire) < LRANGES) {}   // (a range the worker has in hand: well under 1 ms)
}

void Convol::startLargeWorker() {
    if (lHasWorker || stub) return;
    lHasWorker = true;
    fftZw.assign(2 * LB, 0.0f);
    lWorker = std::thread([this] {
#ifdef __linux__
        // (real-time, under the audio threads: a range it holds is waited for at the block)
        sched_param pr{}; pr.sched_priority = 10; pthread_setschedparam(pthread_self(), SCHED_FIFO, &pr);
#endif
        int seen = lGen.load(std::memory_order_acquire);
        uint64_t fp = fpcrGet();
        while (!lQuit.load(std::memory_order_relaxed)) {
            auto mode = [&] { if (const uint64_t want = lFpcr.load(std::memory_order_relaxed); want && want != fp) { fpcrSet(want); fp = want; } };
            int open = 1;
            if (bJob.compare_exchange_strong(open, 2, std::memory_order_acq_rel)) {
                mode();
                largeBlock(1, fftZw.data());
                bJob.store(3, std::memory_order_release);
                continue;
            }
            const int g = lGen.load(std::memory_order_acquire);
            if (g != seen) { seen = g; mode(); while (takeRange()) {} continue; }
            std::unique_lock<std::mutex> lk(lM);
            lCv.wait_for(lk, std::chrono::milliseconds(1));
        }
    });
}

Convol::~Convol() {
    if (lHasWorker) { lQuit = true; lCv.notify_one(); lWorker.join(); }
}

void Convol::process() {
    // the library thread (emulated): runs when it is free and the entry is dirty
    if (libDirty && !swapRequest && workerDelay >= 0) {
        if (workerCountdown <= 0) runWorker();
        else --workerCountdown;
    }
    for (int i = 0; i < NCTL; ++i)
        if (dirty[i]) update(i);
    const float x0 = in[0], x1 = in[1];
    if (!hasSlot) {
        out[0] = x0;
        out[1] = x1;
        return;
    }
    float l = x0, r = x1;
    if (fadingOut) {
        g = g - gStep;
        if (!(g > 0.0f)) {
            g = 0.0f;
            fadingIn = true;
            fadingOut = false;
            clearState();
            active = 1 - active;
            bank[1 - active].ready = false;   // the outgoing bank
            ctl[RETLEN] = (float)((double)bank[active].secs * 0x1.47ae147ae147bp-7);  // * 0.01
            swapRequest = false;          // acknowledge: the library thread may continue
            if (libDirty) workerCountdown = workerDelay;
        }
        l = g * x0;
        r = g * x1;
    } else if (fadingIn) {
        g = gStep + g;
        if (g >= 1.0f) {
            g = 1.0f;
            fadingIn = false;
        }
        l = g * x0;
        r = g * x1;
    } else if (swapRequest) {
        fadingOut = true;   // the fade starts on the next sample
    }
    convolve(l, r);
    out[0] = g * l;
    out[1] = r * g;
}

}  // namespace sf
