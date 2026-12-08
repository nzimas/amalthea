#!/usr/bin/env python3
"""Clean-room reference port of Relic Waves smpgen_make_sample() (boot.pixicode @36665),
written from the decompiled listing. All scalar float math is float32 (np.float32),
ints are int32, exactly as the Pixilang VM does it. Used to validate the spec against
the bytecode VM (pixivm.py) bit-for-bit.

Returns (int16 samples, sample_rate, loop_type, loop_start, loop_len, alg_used).
"""
import math, sys
import numpy as np
np.seterr(all='ignore')
F = np.float32

def i32(v):
    v &= 0xffffffff
    return v - (1 << 32) if v & 0x80000000 else v

def f2i(f):  # (PIX_INT)float on arm64: trunc, NaN->0, saturate
    f = float(f)
    if f != f: return 0
    if f >= 2147483647.0: return 2147483647
    if f <= -2147483648.0: return -2147483648
    return int(f)

def fsin(x):
    x = float(x)
    return F(math.sin(x)) if math.isfinite(x) else F('nan')
def fcos(x):
    x = float(x)
    return F(math.cos(x)) if math.isfinite(x) else F('nan')

from pixivm import c_max, c_min, c_maxabs

class Rng:
    """smpgen_rand15/rand/rand_exp: per-pad LCG state (int32)."""
    def __init__(self, seed):
        self.s = i32(seed)
    def rand15(self):
        self.s = i32(self.s * 1103515245 + 12345)
        return (self.s >> 16) & 32767
    def rand(self):
        a = F(F(self.rand15()) / F(32768))
        b = F(F(F(self.rand15()) / F(32768)) / F(32768))
        return F(a + b)
    def rand_exp(self):
        r = self.rand()
        return F(r * r)

def interp(a, b, t):  # a*(1-t) + b*t, float32, a/b ints
    t = F(t)
    return F(F(F(a) * F(F(1) - t)) + F(F(b) * t))

def round_pow2(n):
    p = 1
    while p < n:
        p <<= 1
    return p

C_0_5, C_0_2, C_0_125, C_0_0625 = F(0.5), F(0.2), F(0.125), F(0.0625)
C_0_45, C_0_3, C_0_01, C_0_4, C_0_1 = F(0.45), F(0.3), F(0.01), F(0.4), F(0.1)
C_PI = F(3.1415927)
C_SIXTH = F(0.16666667)

def make_sample(code, alg_param, pad, locked_code=None):
    seed_code = locked_code if locked_code is not None else code
    r = Rng(i32(seed_code + pad * 343))
    alg = alg_param
    if alg == 3:
        alg = r.rand15() % 3
        if alg == 0:
            alg = r.rand15() % 3
    q = r.rand(); q = F(q * q)
    rate = f2i(interp(8000, 32000, q))
    N = f2i(interp(1024, 65536, q))
    if alg == 1:
        N = round_pow2(N)
    loop_type, loop_start, loop_len = 2, 0, N
    xfade = F(0)
    if alg == 1:
        loop_type = 1
    elif r.rand() < C_0_125:
        loop_type = 1
        xfade = C_0_2
    x = np.zeros(N, dtype=F)

    # ---------------- fractal (alg 0, and alg 1's magnitude source) ----------------
    if alg <= 1:
        while True:
            c0 = F(F(-2) + F(F(r.rand() * C_0_5) / F(4)))
            if r.rand() < C_0_2:
                c0 = F(-2)
            c1 = F(c0 + F(r.rand() * C_0_5))
            if r.rand() < C_0_2:
                c1 = F(c0 + F(F(r.rand() * C_0_5) / F(256)))
            cond = (r.rand() < C_0_2) and (c0 > F(-2))   # both operands always evaluated
            if cond:
                c1 = interp_f(F(-2), c0, r.rand())
            span = F(c1 - c0)
            lo, hi = 6, 16
            if span < C_0_0625:
                hi = 32
            iters = r.rand15() % (hi - lo) + lo
            step = F(span / F(N))
            c = c0
            for i in range(N):
                z = F(0)
                for k in range(iters):
                    z = F(F(z * z) + c)
                x[i] = z
                c = F(c + step)
            if x[0] == x[1] and x[0] == x[f2i(F(N) / F(2))] and x[0] == x[N - 1]:
                continue  # "go fractal_gen": redraw with the RNG continuing
            break

    # ---------------- FM ----------------
    if alg == 2:
        a_max = r.rand()                      # l32
        f_tgt = F(r.rand_exp() * a_max)      # l33  carrier phase-increment target
        amp_tgt = r.rand()                    # l34
        m_max = F(r.rand() * F(4))            # l35
        mf_tgt = F(r.rand_exp() * m_max)     # l36  modulator phase-increment target
        mi_max = F(r.rand() * F(16))          # l37
        mi_tgt = F(r.rand() * mi_max)        # l38  modulation index target
        f_cur = F(r.rand_exp() * a_max)      # l39
        amp = r.rand()                        # l40
        mf_cur = F(r.rand_exp() * m_max)     # l41
        mi_cur = F(r.rand() * mi_max)        # l42
        k = F(r.rand_exp() * C_0_01)          # l43  smoothing coefficient
        k1 = F(F(1) - k)                      # l44
        cnt1 = 0; cnt2 = 0                    # l45, l46
        ph = F(0); mph = F(0)                 # l47, l48
        fb = F(0)                             # l49
        if r.rand() < C_0_3:
            fb = r.rand(); fb = F(fb * fb); fb = F(fb * F(4))
        prev = F(0)                           # l50
        for i in range(N):
            s = F(fsin(F(F(ph + F(fsin(mph) * mi_cur)) + prev)) * amp)
            x[i] = s
            prev = F(s * fb)
            ph = F(ph + f_cur)
            mph = F(mph + mf_cur)
            cnt1 -= 1
            if cnt1 < 0:
                cnt1 = f2i(F(r.rand_exp() * F(N)))
                f_tgt = F(r.rand_exp() * a_max)
                amp_tgt = r.rand()
            cnt2 -= 1
            if cnt2 < 0:
                cnt2 = f2i(F(r.rand_exp() * F(N)))
                mf_tgt = F(r.rand_exp() * m_max)
                mi_tgt = F(r.rand() * mi_max)
            f_cur = F(F(f_cur * k1) + F(f_tgt * k))
            amp = F(F(amp * k1) + F(amp_tgt * k))
            mf_cur = F(F(mf_cur * k1) + F(mf_tgt * k))
            mi_cur = F(F(mi_cur * k1) + F(mi_tgt * k))

    # ---------------- spectrum (alg 1): fractal curve used as magnitude spectrum ----------------
    if alg == 1:
        fi = np.zeros(N, dtype=F); fr = np.zeros(N, dtype=F)
        m = c_maxabs(x)
        if m < F(1):
            x = (x * F(F(1) / m)).astype(F)
        mn = c_min(x); mx = c_max(x)
        if mn < F(0) and mx > F(0):
            if -mn > mx:
                x = (x * F(-1)).astype(F)
            x = np.maximum(x, F(0))
        x = (x * x).astype(F)
        sq = 1 + r.rand15() % 5
        for _ in range(sq):
            x = (x * x).astype(F)
        h = N // 2
        if r.rand15() & 1:
            for i in range(h):
                mag = x[i << 1]
                phs = F(F(r.rand() * C_PI) * F(2))
                a = F(mag * r.rand())
                fi[i] = F(fsin(phs) * a)
                fr[i] = F(fcos(phs) * a)
        else:
            p1 = F(r.rand() * F(8)); p2 = F(r.rand() * F(8))
            for i in range(h):
                mag = x[i << 1]
                phs = F(F(mag * p1) + F(F(i) * p2))
                a = F(mag * r.rand())
                fi[i] = F(fsin(phs) * a)
                fr[i] = F(fcos(phs) * a)
        t3 = h // 3
        for i in range(t3):
            g = F(F(i) / F(t3))
            j = h - 1 - i
            fi[j] = F(fi[j] * g); fr[j] = F(fr[j] * g)
        h2 = N // 2 - 1
        for i in range(h2):
            fi[N - 1 - i] = -fi[i + 1]
            fr[N - 1 - i] = -fr[i + 1]
        fi[0:3] = 0; fr[0:3] = 0
        from pixivm import fft_f32
        fft_f32(1, fi, fr, N)
        x = fr.copy()

    # ---------------- post effects ----------------
    if alg == 0:
        fx = True
    else:
        fx = r.rand() < C_0_5
    if fx:
        for div in (128, 4):                     # two independent "d" comb passes
            if r.rand() < C_0_2:
                d = r.rand15() % (N // div) + 1
                g = F(C_0_5 + F(F(F(r.rand15()) / F(32768)) * C_0_45))
                for i in range(N):
                    prev = x[i - d] if i - d >= 0 else F(0)
                    x[i] = F(F(x[i] - prev) * g)
                if loop_type == 1 and xfade < C_0_2:
                    xfade = C_0_2
        if r.rand() < C_0_2:                     # "[FM]" waveshaping
            w = F(F(F(r.rand15()) / F(32768)) * q)
            depth = F(F(4) + F(r.rand() * F(16)))
            amt = F(C_0_2 + F(r.rand() * C_0_4))
            for i in range(N):
                v = x[i]
                x[i] = F(v + F(fcos(F(F(F(i) * w) + F(v * depth))) * amt))
            if loop_type == 1 and xfade < C_0_1:
                xfade = C_0_1
        if r.rand() < C_0_2:                     # "[AM]" ring/AM
            p0 = F(F(F(F(r.rand15()) / F(32768)) * C_PI) * F(4))
            w = F(F(F(r.rand15()) / F(32768)) * F(4))
            for i in range(N):
                v = x[i]
                x[i] = F(F(v + F(v * fsin(F(p0 + F(F(i) * w))))) * C_0_5)
            if loop_type == 1 and xfade < C_0_1:
                xfade = C_0_1
        nd = f2i(F(F(F(r.rand15() * 3) / F(32768)) - C_0_5))
        for _ in range(nd):                      # " D%d" fold/echo of reversed, decimated copy
            src = x.copy()
            h = N // 2
            for i in range(h):
                x[i] = F(x[i] + F(src[N - 1 - i * 2] * C_0_2))
            for i in range(h, N):
                x[i] = F(x[i] + F(src[(i - h) * 2] * C_0_2))
    if r.rand() < C_SIXTH and alg != 1:          # "h": differentiate (high-pass) 2 or 3 times
        for _ in range(2):
            x = np.concatenate(([x[0]], x[1:] - x[:-1])).astype(F)
            x[0] = x[1]
        if r.rand() < C_0_2:
            x = np.concatenate(([x[0]], x[1:] - x[:-1])).astype(F)
            x[0] = x[1]
    m = c_maxabs(x)
    if m > F(1) or m < F(0.6):
        x = (x * F(F(1) / m)).astype(F)
    if xfade != 0:
        L = f2i(F(F(N) * xfade))
        start2 = N - L
        for i in range(L):
            t = F(F(i) / F(L))
            t1 = F(F(1) - t)
            x[i] = F(F(x[i] * t) + F(x[start2 + i] * t1))
        loop_len = start2
        loop_type = 1
    if loop_type == 2:
        ls = loop_start
        le = ls + loop_len
        lim = N - f2i(F(F(N) * C_0_01))
        best = F(99999)
        i = N - 1
        while i > lim:
            dd = F(abs(F(x[i] - x[i - 1])))
            if dd < best:
                best = dd; le = i + 1
            i -= 1
        lim = ls + f2i(F(F(N) * C_0_01))
        best = F(99999)
        for i in range(ls, lim):
            dd = F(abs(F(x[i] - x[i + 1])))
            if dd < best:
                best = dd; ls = i
        loop_start = ls
        loop_len = le - ls
    # (3 x rand15 for the pad colour follow here; they do not affect audio)
    y = (x * F(32767)).astype(F)
    yi = np.trunc(np.nan_to_num(y.astype(np.float64), nan=0.0, posinf=2147483647.0, neginf=-2147483648.0))
    out = np.clip(yi, -32768, 32767).astype(np.int16)
    return out, rate, loop_type, loop_start, loop_len, alg

def interp_f(a, b, t):  # interp with float endpoints
    return F(F(a * F(F(1) - t)) + F(b * t))

if __name__ == '__main__':
    import zlib
    code = i32(int(sys.argv[1], 16)); alg = int(sys.argv[2])
    for p in range(12):
        out, rate, lt, ls, ll, a = make_sample(code, alg, p)
        print('pad %2d alg %d len %6d rate %5d loop %s start %d len %d  peak %d  crc %08x' % (
            p, a, len(out), rate, lt, ls, ll, int(np.abs(out.astype(np.int32)).max()), zlib.crc32(out.tobytes())))
