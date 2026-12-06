/* SPDX-License-Identifier: GPL-3.0-only
 * LILLIPUT for GRANOLA (lilliput.h): the owner's Lilliput firmware (mvave-liliput: firmware/src/mixer.c, mod.c,
 * patch.c, dsp.h), its DSP kept as it is -- fixed point, a sample at a time -- with these changes for the Brick:
 *   - eight channels (CH 1 .. CH 8), nine slots; everything an instance's (lil_t): one per LILLIPUT track;
 *   - the output keeps its returns, its insert and its trimmed main level; its equaliser and SPACE are the track's
 *     filter and the master REVERB (the patch's space becomes the track's reverb send); the RHYTHM, the DRUMS, the
 *     COMPRESSOR, USB and the screens stay on the FM-1;
 *   - the output stage runs on the block just made, not the one before (no second core to hand it to);
 *   - GRANOLA's LFOs reach every channel at once, as Lilliput's MACRO ALL.
 * The comments are Lilliput's, shortened. */
#include "lilliput.h"
#include "lilliput_tables.h"
#include <string.h>

#define NCH LIL_NCH
#define NSLOT LIL_NSLOT
#define SLOT_OUT LIL_SLOT_OUT
#define PMAX LIL_PMAX
#define LVL_MAX LIL_LVL_MAX
#define LVL_0DB LIL_LVL_0DB
#define PAN_MAX LIL_PAN_MAX
#define NMSLOT LIL_NMSLOT
#define FS LIL_FS
#define CTL 32                          /* a block: the modulation's and the coefficients' step (1378 a second) */
#define Q15 32768
#define Q16 65536
#define NELEM(a) (sizeof(a) / sizeof((a)[0]))
#define AINL static inline __attribute__((always_inline))

enum { SRC_PRE, SRC_POST, SRC_MIXL, SRC_MIXR, SRC_SND1, SRC_SND2, SRC_RET1, SRC_RET2, SRC_NONE, SRC_CH1, SRC_N = LIL_SRC_N };
enum { NZ_WHITE, NZ_PINK, NZ_RED, NZ_CRACKLE, NZ_GEIGER, NZ_HUM, NZ_N };
enum { TB_12AX7, TB_12AT7, TB_6C16, TB_EF86, TB_6L6, TB_300B, TB_N };
enum { TM_LIN, TM_SAT, TM_SPIRAL, TM_DENSITY, TM_FUZZ, TM_HARD, TM_N };
enum { OA_TL072, OA_NE5532, OA_4558, OA_741, OA_OP07, OA_3140, OA_N };
enum { FT_SHELF, FT_CUT, FT_N };
enum { MT_PEAK, MT_NOTCH, MT_BAND, MT_N };
enum { FX_DELAY, FX_FLANGER, FX_CHORUS, FX_TREMOLO, FX_FORMANT, FX_BITCRUSH, FX_GLITCH,
       FX_RESON, FX_XMOD, FX_DUCK, FX_GATE,
       FX_CYCLES, FX_REED, FX_OCTAVE, FX_DIFFUSE, FX_SAG, FX_CUTS,
       FX_AUTOLVL, FX_LPG, FX_CROSS, FX_FRICT, FX_GLOPE, FX_FREEZE, FX_N };
enum { CY_LOSS, CY_DISINT, CY_WAVESET, CY_N };
enum { OC_ONE, OC_TWO, OC_BOTH, OC_N };
enum { CR_DEAD, CR_INOUT, CR_N };
#define NFRS 8
#define NFRZ 8
#define NDIFF 8
#define NSAGW 9
#define NCHORD 8
#define NXSRC (NCH + 4)                 /* XMOD's, DUCK's, GATE's, LP GATE's other signal: CH 1 .. 8, MIX L, MIX R, SEND 1, 2 */
enum { XM_RING, XM_XOR, XM_FOLD, XM_COMP, XM_N };
enum { FI_NON, FI_INS, FI_SEN1, FI_SEN2, FI_PREV, FI_N };
enum { FO_NON, FO_RET1, FO_RET2, FO_N };
enum { MS_SINE, MS_TRI, MS_SAWU, MS_SAWD, MS_SQR, MS_STEPS, MS_DRIFT, MS_N };
enum { MM_FREE, MM_ONSET, MM_ONCE, MM_N };
enum { MSRC_OFF, MSRC_L1, MSRC_L2, MSRC_LEVEL, MSRC_OUT, MSRC_RAND, MSRC_N };
enum { MD_GAIN, MD_NOISE, MD_FREQ, MD_MID, MD_HIGH, MD_LOW, MD_LIM, MD_OVER, MD_LEVEL, MD_PAN, MD_SEND1, MD_SEND2,
       MD_FX1, MD_FX2, MD_FXMIX, MD_RATE1, MD_RATE2, MD_FOLD, MD_N };

/* ------------------------------------------------------------ fixed point (dsp.h) --- */
AINL int32_t clampi(int32_t x, int32_t lo, int32_t hi) { return x < lo ? lo : x > hi ? hi : x; }
AINL int32_t mulq15(int32_t a, int32_t b) { return (int32_t)(((int64_t)a * b) >> 15); }
AINL int32_t mulq16(int32_t a, int32_t b) { return (int32_t)(((int64_t)a * b) >> 16); }
AINL int32_t mulq12(int32_t a, int32_t b) { return (int32_t)(((int64_t)a * b) >> 12); }
AINL int32_t absi(int32_t x) { return x < 0 ? -x : x; }
AINL int32_t maxi(int32_t a, int32_t b) { return a > b ? a : b; }
AINL uint32_t exp2_q16(int32_t x)       /* 2^(x / 65536), Q16 */
{
    int32_t i = x >> 16;
    uint32_t f = (uint32_t)x & 0xFFFFu, k = f >> 8, a = LIL_EXP2_FRAC[k];
    uint32_t m = a + (((LIL_EXP2_FRAC[k + 1u] - a) * (f & 0xFFu)) >> 8);
    if (i >= 15)
        return 0x7FFFFFFFu;
    if (i >= 0)
        return m << i;
    if (i < -24)
        return 0;
    return m >> -i;
}
AINL int32_t log2_q16(uint32_t x)       /* log2(x), Q16 */
{
    int32_t e = 0;
    uint32_t f, k;
    if (!x)
        return -(32 << 16);
    while (x >= (2u << 15)) {
        x >>= 1;
        e++;
    }
    while (x < (1u << 15)) {
        x <<= 1;
        e--;
    }
    f = (x - (1u << 15)) << 1;
    k = f >> 8;
    return ((e + 15) << 16) + (int32_t)(LIL_LOG2_FRAC[k] + (((LIL_LOG2_FRAC[k + 1u] - LIL_LOG2_FRAC[k]) * (f & 0xFFu)) >> 8));
}
AINL int32_t tanh_q15(int32_t x)
{
    int32_t a = x < 0 ? -x : x, i, f, y;
    if (a >= 4 * Q15)
        y = LIL_TANH_Q15[512];
    else {
        i = a >> 8;
        f = a & 255;
        y = LIL_TANH_Q15[i] + (((LIL_TANH_Q15[i + 1] - LIL_TANH_Q15[i]) * f) >> 8);
    }
    return x < 0 ? -y : y;
}
AINL int32_t sin_ph(uint32_t ph)        /* a phase (2^32 a cycle), Q15 */
{
    const int16_t *s = &LIL_SINE[ph >> 22];
    return s[0] + (((s[1] - s[0]) * (int32_t)((ph >> 7) & 0x7FFFu)) >> 15);
}
AINL uint32_t hz8_inc(int32_t hz8)      /* the phase step of a frequency, Hz Q8 */
{
    if (hz8 <= 0)
        return 0;
    return (uint32_t)(((uint64_t)(uint32_t)hz8 * 24933460u) >> 16);
}
AINL int32_t svf_g(int32_t hz)          /* tan(pi f / FS), Q24 */
{
    uint32_t x, i, f8;
    hz = clampi(hz, 16, LIL_TANG_FMAX);
    x = (uint32_t)hz * 512u;
    i = x / LIL_TANG_FMAX;
    if (i >= 512u)
        return (int32_t)LIL_TAN_G[512];
    f8 = (x - i * LIL_TANG_FMAX) * 256u / LIL_TANG_FMAX;
    return (int32_t)(LIL_TAN_G[i] + (((LIL_TAN_G[i + 1u] - LIL_TAN_G[i]) * f8) >> 8));
}
AINL int32_t mul24(int32_t a, int32_t b) { return (int32_t)(((int64_t)a * b) >> 24); }
AINL int32_t mulr16(int32_t a, int32_t b) { return (int32_t)(((int64_t)a * b + (1 << 15)) >> 16); }
AINL int32_t mulr24(int32_t a, int32_t b) { return (int32_t)(((int64_t)a * b + (1 << 23)) >> 24); }
AINL int32_t mulr30(int32_t a, int32_t b) { return (int32_t)(((int64_t)a * b + (1 << 29)) >> 30); }
typedef struct { int32_t ic1, ic2; } svf_t;    /* the zero-delay state-variable filter (Simper) */
typedef struct { int32_t a1, a2, a3, k; } svf_c;
AINL void svf_coef(svf_c *c, int32_t hz, int32_t q12)
{
    int32_t g = svf_g(hz), den;
    q12 = clampi(q12, 2048, 25 * 4096);
    c->k = (int32_t)((0xFFFFFFFFu / (uint32_t)q12) << 4);
    den = Q16 + (int32_t)(((int64_t)g * (g + c->k)) >> 32);
    c->a1 = (int32_t)(0xFFFFFFFFu / (uint32_t)den);
    c->a2 = (int32_t)(((int64_t)g * c->a1) >> 16);
    c->a3 = mul24(g, c->a2);
}
AINL int32_t svf3(svf_t *s, const svf_c *c, int32_t x, int32_t *bp, int32_t *lp)   /* high-pass out; bp, lp */
{
    int32_t v3 = x - s->ic2;
    int32_t v1 = mulr16(c->a1, s->ic1) + mulr24(c->a2, v3);
    int32_t v2 = s->ic2 + mulr24(c->a2, s->ic1) + mulr24(c->a3, v3);
    s->ic1 = 2 * v1 - s->ic1;
    s->ic2 = 2 * v2 - s->ic2;
    *bp = v1;
    *lp = v2;
    return x - mulr24(c->k, v1) - v2;
}
typedef struct { uint32_t s; } rnd_t;          /* xorshift32 */
AINL uint32_t rnd_next(rnd_t *r)
{
    uint32_t x = r->s ? r->s : 0x9E3779B9u;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    r->s = x;
    return x;
}
static void rnd_seed(rnd_t *r, uint32_t seed)
{
    uint32_t i;
    r->s = seed * 2654435761u + 0x6A09E667u;
    if (!r->s)
        r->s = 1;
    for (i = 0; i < 4u; i++)
        rnd_next(r);
}
AINL int32_t rnd_q15(rnd_t *r) { return (int32_t)(rnd_next(r) >> 17); }
AINL int32_t rnd_bi(rnd_t *r) { return (int32_t)(rnd_next(r) >> 16) - 32768; }
AINL int32_t rnd_below(rnd_t *r, int32_t n) { return n <= 1 ? 0 : (int32_t)(((uint64_t)rnd_next(r) * (uint32_t)n) >> 32); }
AINL int rnd_chance(rnd_t *r, int32_t p_pct) { return rnd_below(r, 1000) < p_pct * 10; }
static uint32_t rnd_weighted(rnd_t *r, const uint8_t *w, uint32_t n)
{
    uint32_t i, t = 0, x;
    for (i = 0; i < n; i++)
        t += w[i];
    x = (uint32_t)rnd_below(r, (int32_t)t);
    for (i = 0; i + 1u < n && x >= w[i]; i++)
        x -= w[i];
    return i;
}
AINL int32_t rnd_in(rnd_t *r, int32_t a, int32_t b) { return a + (int32_t)(((int64_t)(b - a) * rnd_q15(r)) >> 15); }
AINL int32_t sat16(int32_t x) { return x > 32767 ? 32767 : x < -32768 ? -32768 : x; }

/* ------------------------------------------------------------ the names --- */
static const char *const SRC_NAME[SRC_N] = {"PRE", "POST", "MIX L", "MIX R", "SEND 1", "SEND 2", "RET 1", "RET 2", "NONE",
                                            "CH 1", "CH 2", "CH 3", "CH 4", "CH 5", "CH 6", "CH 7", "CH 8"};
static const char *const FX_NAME[FX_N] = {"DELAY", "FLANGER", "CHORUS", "TREMOLO", "FORMANT", "BITCRUSH", "GLITCH",
                                          "RESONATOR", "XMOD", "DUCK", "GATE", "CYCLES", "REED", "OCTAVER", "DIFFUSER",
                                          "SAG", "CUTS", "AUTO-LEVEL", "LP GATE", "CROSSOVER", "FRICTION", "GATELOPE",
                                          "FREEZE"};
static const char *const MT_NAME[MT_N] = {"PEAK", "NOTCH", "BAND"};
const char *lil_src_name(int s) { return s >= 0 && s < SRC_N ? SRC_NAME[s] : "?"; }
const char *lil_fx_name(int f) { return f >= 0 && f < FX_N ? FX_NAME[f] : "?"; }
const char *lil_mt_name(int m) { return m >= 0 && m < MT_N ? MT_NAME[m] : "?"; }

static const uint16_t FRS_HZ[NFRS] = {55, 82, 110, 165, 220, 330, 440, 660};
static const uint16_t FRZ_LEN[NFRZ] = {2205, 3308, 4410, 6615, 8820, 11025, 13230, 16380};
static const int16_t CHORD_CENTS[NCHORD][6] = {
    {0, 1200, 2400, 3600, 4800, 6000}, {0, 700, 1200, 1900, 2400, 3100}, {0, 400, 700, 1200, 1600, 1900},
    {0, 300, 700, 1200, 1500, 1900},   {0, 500, 700, 1200, 1700, 1900},  {0, 100, 200, 300, 1200, 1300},
    {0, 120, 270, 540, 670, 785},       {0, 1200, 1902, 2400, 2786, 3102}};
/* a choice among a slot's parameters (its count), or 0: a value 0 .. PMAX. Choices are steps, out of modulation's reach */
static int32_t fx_pcount(int32_t fx, int which)
{
    switch (fx) {
    case FX_RESON: return which ? NCHORD : 48;
    case FX_XMOD: return which ? NXSRC : XM_N;
    case FX_DUCK: case FX_GATE: return which ? NXSRC : 0;
    case FX_CYCLES: return which ? 0 : CY_N;
    case FX_REED: return which ? 0 : 48;
    case FX_OCTAVE: return which ? 0 : OC_N;
    case FX_DIFFUSE: return which ? 0 : NDIFF;
    case FX_SAG: return which ? 0 : NSAGW;
    case FX_LPG: return which ? NXSRC : 0;
    case FX_CROSS: return which ? 0 : CR_N;
    case FX_FRICT: return which ? 0 : NFRS;
    case FX_FREEZE: return which ? 0 : NFRZ;
    default: return 0;
    }
}
/* the tubes: drive saturated (Q12), bias (Q15), the halves' gains (Q12) */
static const struct { int16_t drive, bias, kpos, kneg; } TUBE[TB_N] = {
    {12288, 2600, 4096, 3277}, {9011, 1600, 4096, 3686}, {16384, 4900, 4915, 2867},
    {10240, 3900, 3686, 2458}, {6554, 650, 4096, 4096}, {5325, 6550, 4096, 2048}};
/* the op-amps: gain (Q12), rails (Q15 of full scale), slew a sample (Q15), bandwidth (a one-pole, Q15) */
static const struct { int16_t g; int32_t rp, rn, slew; int16_t lp; } OPAMP[OA_N] = {
    {8192, 52429, 52429, 30000, 32767}, {8192, 58982, 58982, 52000, 32767}, {8192, 42598, 42598, 14000, 24576},
    {8192, 39322, 39322, 3500, 14746}, {8192, 45875, 45875, 2200, 11469}, {8192, 49152, 32768, 20000, 29491}};
static const uint16_t VOWEL[5][2] = {{800, 1150}, {400, 1700}, {300, 2300}, {450, 800}, {325, 700}};

/* ------------------------------------------------------------ the units --- */
AINL int32_t db10_q15(int32_t db10)     /* dB x 10 -> a gain, Q15 */
{
    if (db10 < -1200)
        return 0;
    return (int32_t)(exp2_q16(db10 * 1089) >> 1);
}
AINL int32_t lvl_q15(int32_t v) { return v <= 0 ? 0 : db10_q15(v - LVL_0DB); }
AINL int32_t snd_q15(int32_t v) { return v <= 0 ? 0 : db10_q15(-600 + v * 660 / PMAX); }
static int32_t lvl_db10(int32_t v) { return v - LVL_0DB; }
static int32_t snd_db10(int32_t v) { return -600 + v * 660 / PMAX; }
AINL int32_t main_db10(int32_t v) { return -300 + v * 600 / PMAX; }
AINL int32_t hz_log(int32_t v, int32_t lo, int32_t oct_q8) { return (int32_t)(((uint64_t)(uint32_t)lo * exp2_q16(v * oct_q8 / PMAX * 256)) >> 16); }
AINL int32_t mid_hz(int32_t v) { return hz_log(v, 30, 2319); }
AINL int32_t shelf_db10(int32_t v) { return (v - 500) * 150 / 500; }
AINL int32_t hcut_hz(int32_t v) { return hz_log(v, 300, 1552); }
AINL int32_t lcut_hz(int32_t v) { return hz_log(PMAX - v, 20, 1925); }
AINL int32_t peak_db10(int32_t v) { return (v - 500) * 180 / 500; }
AINL int32_t bw_q12(int32_t v) { return hz_log(v, 2048, 1280); }
AINL uint32_t lim_len(int32_t v) { return (uint32_t)hz_log(v, 4, 2202); }
AINL int32_t ovl_q15(int32_t v) { return hz_log(v, 16384, 1280); }
int32_t lil_gain_db10(int32_t v) { return clampi(v, 0, PMAX) * 480 / PMAX; }
int32_t lil_lim_us(int32_t v)
{
    uint32_t n = lim_len(clampi(v, 0, PMAX));
    n = n < 4u ? 4u : n > 2046u ? 2046u : n;
    return (int32_t)(n * 1000000u / FS);
}
int32_t lil_freq_hz(int32_t v) { return mid_hz(clampi(v, 0, PMAX)); }
int32_t lil_mid_db10(int32_t v) { return peak_db10(clampi(v, 0, PMAX)); }
int32_t lil_mid_q10(int32_t v) { return bw_q12(clampi(v, 0, PMAX)) * 10 / 4096; }
int32_t lil_over_x100(int32_t v) { return ovl_q15(clampi(v, 0, PMAX)) * 100 / Q15; }
int32_t lil_send_db10(int32_t v) { return snd_db10(v); }
int32_t lil_level_db10(int32_t v) { return lvl_db10(v); }

/* ------------------------------------------------------------ an instance --- */
#define LIM_T 16384                     /* the limiter's ceiling: half of full scale */
#define LIM_LEN 2048u
#define LIM_MASK (LIM_LEN - 1u)
#define SLOT_LEN 16384u                 /* a slot's line: 0.37 s (0.74 s in LO-FI) */
#define SLOT_MASK (SLOT_LEN - 1u)

typedef struct {
    svf_c fh, fl, fm;
    int32_t ah, al, am;
    uint8_t ft, mt, src, ntype, opamp, tube, tmode, rsv;
    int32_t drive, bias, kpos, kneg, tb0;
    int32_t opg, rail, railn, slew, oplp;
    int32_t irail, irailn;
    int32_t fgain;
    int32_t thr;
    uint32_t lahead;
    int32_t rel;
    int32_t namp;
    int32_t gp, gl, gpl, gpr, gs1, gs2;
    int32_t dgp, dgl, dgpl, dgpr, dgs1, dgs2;
    svf_t sh, sl, sm;
    int32_t dcx, dcy;
    int32_t pk0, pk1, pk2, red;
    int32_t click;
    uint32_t hum;
    int32_t opy;
    int32_t trip;
    int32_t env, g;
    uint32_t hold, lw, gcnt;
    rnd_t r;
    int32_t pk;
    lil_ch_t seen;
    uint8_t fresh, eqmod, snd, pan, dead, rsv2[3];
    const int32_t *srcp;
} ch_rt_t;

typedef struct {
    uint8_t fx, in, out, lofi, bypass, odd, rsv[2];
    int32_t pres, dt, d, fb;
    uint32_t inc;
    int32_t depth, base;
    svf_c c1, c2;
    int32_t k1, k2;
    int32_t sh, hold_n, xm, off;
    uint32_t glen, greps;
    int32_t rc[6], rs[6];
    int32_t r1, r2[6];
    uint8_t xmode, xsrc, rbands, rsv2;
    int32_t env, gg;
    int32_t ferr;
    uint32_t w, lfo, gpos, gleft, gstart, hcnt;
    int32_t last, held;
    svf_t s1, s2;
    int32_t r1s[6];
    uint32_t tw;
    int32_t zp, mult;
    uint32_t cyc, cyp;
    uint32_t wb[32], wbw, wbr;
    uint32_t cs, ce, rd, rleft, reps;
    int32_t rlen, rz, breath;
    int32_t olp, otone, ot;
    uint8_t ff1, ff2, omode, cmode;
    uint16_t dlen[4], didx[4];
    int32_t dg;
    uint32_t ssum, swin, sshift;
    uint32_t cut_left, cpos, cseg, cstart, cunit;
    uint8_t cpat, cpi, crep, rsv5;
    struct {
        int32_t g, tgt, gt;
        uint32_t cnt, ash, rsh;
        int32_t z1, z2;
        int32_t thr, ginv;
        int32_t fp, fv, fdc, kk, fw, fk;
        uint32_t flen;
        int32_t ffb;
        uint8_t stuck, rsv[3];
    } n;
    rnd_t r;
    lil_slot_t seen;
    uint8_t fresh;
} slot_rt_t;

typedef struct {                        /* each channel's modulation, as it runs */
    uint32_t ph[2];
    int32_t a[2], b[2];
    int32_t fade[2];
    int32_t val[2];
    uint8_t held[2];
    uint8_t loud;
    uint16_t quiet;
    int16_t rnd;
    int16_t off[MD_N];
} mst_t;

struct lil {
    ch_rt_t chr[NCH];
    slot_rt_t slr[NSLOT];
    mst_t mst[NCH];
    uint32_t mod_rs;
    /* the output: the returns' gains, the main level (now, and where it glides), its coupling */
    int32_t og1, og2, ogm, ogmt, odcx[2], odcy[2];
    lil_out_t oseen;
    uint8_t ofresh;
    /* the buses, as they were a sample ago, and each channel's outputs */
    int32_t b_mixl, b_mixr, b_s1, b_s2, b_r1, b_r2, src_zero;
    int32_t run, run_to;   /* Q15: what of the mix and the sends is heard (stopped: 0, the loops sing on inside) */
    int32_t ch_pre[NCH], ch_post[NCH], slot_y[NSLOT];
    int32_t raw_l[CTL], raw_r[CTL], raw_r1[CTL], raw_r2[CTL];
    float blk[2 * CTL];
    int blk_pos;
    lil_ch_t eff_ch[NCH];
    lil_slot_t eff_slot[NSLOT];
    int16_t ch_tseen[NCH], reson_seen[NSLOT];
    int32_t ch_meter[NCH], out_meter;
    uint32_t out_pw, out_pw_n;
    uint64_t samples;
    const lil_patch_t *par;
    int16_t macro[LIL_MACROS];
    /* the trim: a new patch played into; its offsets on GAIN and PROTECT, and on the main level */
    struct { uint8_t on, early, started; uint32_t serial, t0, woke_at, hot_since, guard_at; int32_t pk; } trim;
    int16_t trim_gain[NCH], trim_over[NCH], trim_out;
    int16_t lim_mem[NCH][LIM_LEN];
    int16_t slot_mem[NSLOT][SLOT_LEN];
};
size_t lil_size(void) { return sizeof(struct lil); }

/* ------------------------------------------------------------ helpers of the sound --- */
AINL int32_t shape_q15(uint32_t n, int32_t x)   /* the SHAPERS' curves */
{
    const int16_t *t = LIL_SHAPE + n * 129u;
    int32_t a = x < 0 ? -x : x, i, y;
    if (a >= 4 * Q15)
        y = t[128];
    else {
        i = a >> 10;
        y = t[i] + (((t[i + 1] - t[i]) * (a & 1023)) >> 10);
    }
    return x < 0 ? -y : y;
}
AINL int32_t line_rd(const int16_t *b, uint32_t w, int32_t d)
{
    uint32_t i = (w - ((uint32_t)d >> 8)) & SLOT_MASK, f = (uint32_t)d & 255u;
    int32_t a = b[i], c = b[(i - 1u) & SLOT_MASK];
    return a + (((c - a) * (int32_t)f) >> 8);
}
AINL int32_t tri_fold(int32_t y)
{
    uint32_t m = ((uint32_t)(y + 32768)) & 0x1FFFFu;
    return m < 65536u ? (int32_t)m - 32768 : 98304 - (int32_t)m;
}
AINL int32_t diode(int32_t v)
{
    int32_t a = absi(v) - 21845, q;
    if (a <= 0)
        return 0;
    q = (int32_t)(((int64_t)a * a) >> 15);
    return v < 0 ? -q : q;
}
AINL int32_t xsig(const struct lil *L, uint32_t s)
{
    switch (s) {
    case NCH: return L->b_mixl;
    case NCH + 1: return L->b_mixr;
    case NCH + 2: return L->b_s1;
    case NCH + 3: return L->b_s2;
    default: return L->ch_post[s < NCH ? s : 0];
    }
}
AINL int32_t fb_round(slot_rt_t *k, int32_t v)
{
    int64_t acc = (int64_t)v * k->fb + k->ferr;
    int32_t o = (int32_t)(acc >> 15);
    k->ferr = (int32_t)(acc - ((int64_t)o << 15));
    return o;
}

/* ------------------------------------------------------------ the parameters made usable --- */
static void ch_coef(struct lil *L, uint32_t c)
{
    ch_rt_t *k = &L->chr[c];
    const lil_ch_t *now = &L->eff_ch[c], *was = &k->seen;
    int all = k->fresh;
#define CH_MOVED(f) (all || now->f != was->f)
    k->fresh = 0;
    {
        uint32_t i, m = 0;
        for (i = 0; i < NMSLOT; i++) {
            const lil_mslot_t *ms = &now->mod.s[i];
            if (ms->src != MSRC_OFF && ms->amt)
                m |= ms->dst == MD_HIGH ? 1u : ms->dst == MD_LOW ? 2u : ms->dst == MD_MID ? 4u : 0u;
        }
        k->eqmod = (uint8_t)m;
    }
    k->src = (uint8_t)clampi(now->src, 0, SRC_N - 1);
    switch (k->src) {
    case SRC_PRE: k->srcp = &L->ch_pre[c]; break;
    case SRC_POST: k->srcp = &L->ch_post[c]; break;
    case SRC_MIXL: k->srcp = &L->b_mixl; break;
    case SRC_MIXR: k->srcp = &L->b_mixr; break;
    case SRC_SND1: k->srcp = &L->b_s1; break;
    case SRC_SND2: k->srcp = &L->b_s2; break;
    case SRC_RET1: k->srcp = &L->b_r1; break;
    case SRC_RET2: k->srcp = &L->b_r2; break;
    case SRC_NONE: k->srcp = &L->src_zero; break;
    default: k->srcp = &L->ch_post[k->src - SRC_CH1]; break;
    }
    k->ntype = (uint8_t)clampi(now->ntype, 0, NZ_N - 1);
    k->ft = (uint8_t)clampi(now->ftype, 0, FT_N - 1);
    k->mt = (uint8_t)clampi(now->mtype, 0, MT_N - 1);
    if (CH_MOVED(fold))
        k->fgain = now->fold > 0 ? 4096 + clampi(now->fold, 0, PMAX) * 15 * 4096 / PMAX : 0;
    if (CH_MOVED(over))
        k->thr = ovl_q15(clampi(now->over, 0, PMAX));
    if (CH_MOVED(lim)) {
        k->lahead = lim_len(clampi(now->lim, 0, PMAX));
        if (k->lahead < 4u)
            k->lahead = 4u;
        if (k->lahead > LIM_LEN - 2u)
            k->lahead = LIM_LEN - 2u;
        {
            int32_t tau = (int32_t)(88u + (uint32_t)clampi(now->lim, 0, PMAX) * 17552u / PMAX);
            k->rel = 32768 / tau + 1;
        }
    }
    if (CH_MOVED(ntype) || CH_MOVED(noise)) {
        if (k->ntype == NZ_GEIGER)
            k->namp = now->noise <= 0 ? 0 : (int32_t)(((uint64_t)(uint32_t)hz_log(now->noise, 300, 2550) * 97391u) >> 10);
        else
            k->namp = now->noise <= 0 ? 0 : db10_q15(-900 + clampi(now->noise, 0, PMAX) * 720 / PMAX);
    }
    if (CH_MOVED(ftype) || CH_MOVED(high) || CH_MOVED(low)) {
        if (k->ft == FT_SHELF) {
            if (all || CH_MOVED(ftype)) {
                svf_coef(&k->fh, 5000, 2896);
                svf_coef(&k->fl, 150, 2896);
            }
            if (all || CH_MOVED(ftype) || CH_MOVED(high)) {
                int32_t a = db10_q15(shelf_db10(clampi(now->high, 0, PMAX))) - Q15;
                if (!k->ah && a && !(k->eqmod & 1u))
                    memset(&k->sh, 0, sizeof k->sh);
                k->ah = a;
            }
            if (all || CH_MOVED(ftype) || CH_MOVED(low)) {
                int32_t a = db10_q15(shelf_db10(clampi(now->low, 0, PMAX))) - Q15;
                if (!k->al && a && !(k->eqmod & 2u))
                    memset(&k->sl, 0, sizeof k->sl);
                k->al = a;
            }
        } else {
            if (all || CH_MOVED(ftype) || CH_MOVED(high))
                svf_coef(&k->fh, hcut_hz(clampi(now->high, 0, PMAX)), 2896);
            if (all || CH_MOVED(ftype) || CH_MOVED(low))
                svf_coef(&k->fl, lcut_hz(clampi(now->low, 0, PMAX)), 2896);
            k->ah = k->al = 0;
        }
    }
    if (CH_MOVED(mtype) || CH_MOVED(mfreq) || CH_MOVED(mgain)) {
        if (k->mt == MT_PEAK) {
            if (all || CH_MOVED(mtype) || CH_MOVED(mfreq))
                svf_coef(&k->fm, mid_hz(clampi(now->mfreq, 0, PMAX)), 5734);
            {
                int32_t a = db10_q15(peak_db10(clampi(now->mgain, 0, PMAX))) - Q15;
                if (!k->am && a && !(k->eqmod & 4u))
                    memset(&k->sm, 0, sizeof k->sm);
                k->am = a;
            }
        } else {
            svf_coef(&k->fm, mid_hz(clampi(now->mfreq, 0, PMAX)), bw_q12(clampi(now->mgain, 0, PMAX)));
            k->am = 0;
        }
    }
#undef CH_MOVED
    k->seen = *now;
}

static void slot_coef(struct lil *L, uint32_t s)
{
    slot_rt_t *k = &L->slr[s];
    lil_slot_t now = L->eff_slot[s];
    int32_t p1, p2;
    if (!k->fresh && !memcmp(&now, &k->seen, sizeof now))
        return;
    if (!k->fresh && k->fx != (uint8_t)clampi(now.fx, 0, FX_N - 1)) {   /* another effect: from silence */
        memset(L->slot_mem[s], 0, sizeof L->slot_mem[s]);
        memset(&k->s1, 0, sizeof k->s1);
        memset(&k->s2, 0, sizeof k->s2);
        memset(k->r1s, 0, sizeof k->r1s);
        memset(k->r2, 0, sizeof k->r2);
        k->env = 0;
        k->gg = Q15;
        k->wbw = k->wbr = 0;
        k->rleft = 0;
        k->cs = k->ce = k->rd = k->tw;
        k->ssum = 0;
        k->swin = 0;
        k->cut_left = 0;
        k->rz = k->olp = k->ot = 0;
        memset(k->didx, 0, sizeof k->didx);
        k->gleft = 0;
        k->d = 0;
        memset(&k->n, 0, sizeof k->n);
        k->n.g = 4096;
    }
    k->fresh = 0;
    k->fx = (uint8_t)clampi(now.fx, 0, FX_N - 1);
    k->in = (uint8_t)clampi(now.in, 0, FI_N - 1);
    k->out = (uint8_t)clampi(now.out, 0, FO_N - 1);
    k->lofi = now.lofi != 0;
    k->bypass = now.bypass != 0;
    k->pres = clampi(now.pres, 0, PMAX) * Q15 / PMAX;
    p1 = clampi(now.p1, 0, PMAX);
    p2 = clampi(now.p2, 0, PMAX);
    switch (k->fx) {
    case FX_DELAY:
        k->dt = hz_log(p1, 44, 2183) << 8;
        if (k->dt > (int32_t)(SLOT_LEN - 8u) << 8)
            k->dt = (int32_t)(SLOT_LEN - 8u) << 8;
        k->fb = p2 * 32112 / PMAX;
        if (!k->d)
            k->d = k->dt;
        break;
    case FX_FLANGER:
        k->base = 9 << 8;
        k->depth = (9 + p1 * 255 / PMAX) << 8;
        k->inc = hz8_inc(hz_log(p2, 5, 2039));
        k->fb = 21299;
        break;
    case FX_CHORUS:
        k->base = 529 << 8;
        k->depth = (p1 * 352 / PMAX) << 8;
        k->inc = hz8_inc(hz_log(p2, 13, 1512));
        break;
    case FX_TREMOLO:
        k->inc = hz8_inc(hz_log(p1, 26, 1957));
        k->depth = (p2 * 132 / PMAX) << 8;
        break;
    case FX_FORMANT: {
        int32_t pos = p1 * 4, i = pos / PMAX, f = pos - i * PMAX, q, f1, f2;
        if (i >= 4) {
            i = 3;
            f = PMAX;
        }
        f1 = VOWEL[i][0] + (VOWEL[i + 1][0] - VOWEL[i][0]) * f / PMAX;
        f2 = VOWEL[i][1] + (VOWEL[i + 1][1] - VOWEL[i][1]) * f / PMAX;
        q = hz_log(PMAX - p2, 6144, 1024);
        svf_coef(&k->c1, f1, q);
        svf_coef(&k->c2, f2, q);
        k->k1 = k->c1.k;
        k->k2 = k->c2.k;
        break;
    }
    case FX_BITCRUSH:
        if (p1 < 333) {
            k->sh = p1 * 14 / 333;
            k->hold_n = 1;
            k->xm = 0;
        } else if (p1 < 666) {
            k->sh = 10;
            k->hold_n = 1 + (p1 - 333) * 31 / 333;
            k->xm = 0;
        } else {
            k->sh = 6;
            k->hold_n = 1 + (p1 - 666) * 7 / 334;
            k->xm = 1 + (p1 - 666) * 9 / 334;
        }
        k->off = (p2 - 500) * 16384 / 500;
        break;
    case FX_RESON:
        break;
    case FX_XMOD:
        k->xmode = (uint8_t)clampi(p1, 0, XM_N - 1);
        k->xsrc = (uint8_t)clampi(p2, 0, NXSRC - 1);
        break;
    case FX_DUCK:
    case FX_GATE:
        k->depth = p1 * Q15 / PMAX;
        k->xsrc = (uint8_t)clampi(p2, 0, NXSRC - 1);
        break;
    case FX_CYCLES:
        k->cmode = (uint8_t)clampi(p1, 0, CY_N - 1);
        k->cyp = (uint32_t)p2 * 4294967u;
        k->reps = 1u + (uint32_t)p2 * 7u / PMAX;
        break;
    case FX_REED:
        if (k->rlen < 512)
            k->rlen = 512;
        k->breath = 9830 + p2 * 22938 / PMAX;
        break;
    case FX_OCTAVE:
        k->omode = (uint8_t)clampi(p1, 0, OC_N - 1);
        k->otone = clampi(hz_log(p2, 150, 1440) * 467 / 100, 300, 32767);
        break;
    case FX_DIFFUSE:
        k->dg = 9830 + p2 * 16384 / PMAX;
        break;
    case FX_SAG:
        k->depth = p2 * Q15 / PMAX;
        break;
    case FX_CUTS:
        k->cunit = 441u + (uint32_t)p1 * 1607u / PMAX;
        k->depth = p2;
        break;
    case FX_AUTOLVL: {
        uint32_t sp = (uint32_t)p2 * 5u / (PMAX + 1);
        k->n.tgt = db10_q15(-300 + p1 * 300 / PMAX) >> 1;
        k->n.ash = 10u - sp;
        k->n.rsh = k->n.ash + 4u;
        break;
    }
    case FX_LPG:
        k->depth = p1 * Q15 / PMAX;
        k->xsrc = (uint8_t)clampi(p2, 0, NXSRC - 1);
        break;
    case FX_CROSS:
        k->cmode = (uint8_t)clampi(p1, 0, CR_N - 1);
        if (k->cmode == CR_DEAD) {
            k->n.thr = p2 * 8192 / PMAX;
            k->n.ginv = (Q15 * 16384) / (16384 - k->n.thr);
        } else
            k->n.thr = 512 + p2 * 15872 / PMAX;
        break;
    case FX_FRICT: {
        int32_t w = (int32_t)FRS_HZ[clampi(p1, 0, NFRS - 1)] * 205887 / FS;
        k->n.fw = w;
        k->n.kk = w * w;
        k->n.fk = maxi(1, ((k->n.kk >> 7) * (4 + p2 * 150 / PMAX)) >> 10);
        break;
    }
    case FX_GLOPE:
        k->n.thr = db10_q15(-600 + p1 * 540 / PMAX) >> 1;
        k->n.rsh = 8u + (uint32_t)p2 * 7u / (PMAX + 1);
        break;
    case FX_FREEZE:
        k->n.ffb = p2 < 10 ? Q15 : 32440 - p2 * 16000 / PMAX;
        break;
    default:                            /* GLITCH */
        k->glen = (uint32_t)hz_log(p1, 441, 1258);
        if (k->glen > SLOT_LEN / 2u)
            k->glen = SLOT_LEN / 2u;
        k->greps = 1u + (uint32_t)p2 * 15u / PMAX;
        break;
    }
    k->seen = now;
}

/* the steps out of modulation's reach (the tube and op-amp, RESONATOR's tuning, REED's bore, DIFFUSER's SIZE, SAG's
 * TIME, FREEZE's LENGTH): worked out when they change, once a call */
static void ch_tune(struct lil *L, uint32_t c)
{
    ch_rt_t *k = &L->chr[c];
    const lil_ch_t *p = &L->par->ch[c];
    int16_t key = (int16_t)(clampi(p->tube, 0, TB_N - 1) + 8 * clampi(p->tmode, 0, TM_N - 1) + 64 * clampi(p->opamp, 0, OA_N - 1) + 1);
    if (L->ch_tseen[c] == key && k->opg)
        return;
    L->ch_tseen[c] = key;
    k->tube = (uint8_t)clampi(p->tube, 0, TB_N - 1);
    k->tmode = (uint8_t)clampi(p->tmode, 0, TM_N - 1);
    k->drive = TUBE[k->tube].drive;
    k->bias = TUBE[k->tube].bias;
    k->kpos = TUBE[k->tube].kpos;
    k->kneg = TUBE[k->tube].kneg;
    if (k->tmode == TM_LIN) {
        k->drive = 2048;
        k->bias >>= 2;
        k->kpos = 4096 - ((4096 - k->kpos) >> 2);
        k->kneg = 4096 - ((4096 - k->kneg) >> 2);
    }
    k->tb0 = k->tmode >= TM_SPIRAL ? shape_q15(k->tmode - TM_SPIRAL, k->bias) : tanh_q15(k->bias);
    k->opamp = (uint8_t)clampi(p->opamp, 0, OA_N - 1);
    k->opg = OPAMP[k->opamp].g;
    k->rail = OPAMP[k->opamp].rp;
    k->railn = OPAMP[k->opamp].rn;
    k->irail = (int32_t)((1u << 30) / (uint32_t)k->rail);
    k->irailn = (int32_t)((1u << 30) / (uint32_t)k->railn);
    k->slew = OPAMP[k->opamp].slew;
    k->oplp = OPAMP[k->opamp].lp;
}
static void reson_tune(struct lil *L, uint32_t s)
{
    slot_rt_t *k = &L->slr[s];
    const lil_slot_t *sp = &L->par->slot[s];
    int16_t key = (int16_t)(clampi(sp->p1, 0, 47) + 64 * clampi(sp->p2, 0, NCHORD - 1) + 1);
    int32_t root, ch, b, rc[6], rs[6], nb = 0;
    if (sp->fx != FX_RESON) {
        L->reson_seen[s] = 0;
        return;
    }
    if (L->reson_seen[s] == key && k->rbands)
        return;
    L->reson_seen[s] = key;
    root = clampi(sp->p1, 0, 47);
    ch = clampi(sp->p2, 0, NCHORD - 1);
    k->r1 = 140000;
    for (b = 0; b < 6; b++) {
        int32_t c100 = (36 + root - 69) * 100 + CHORD_CENTS[ch][b];
        int32_t hz8 = (int32_t)(((uint64_t)440u * 256u * exp2_q16(c100 * 4096 / 75)) >> 16);
        uint32_t inc = hz8_inc(hz8), sh, chh;
        int64_t cq, sq, r = (1 << 30) - k->r1;
        if (hz8 > 15000 * 256)
            break;
        sh = (uint32_t)sin_ph(inc >> 1);
        chh = (uint32_t)sin_ph((inc >> 1) + 0x40000000u);
        cq = (1LL << 30) - 2LL * (int64_t)(int32_t)sh * (int32_t)sh;
        sq = 2LL * (int64_t)(int32_t)sh * (int32_t)chh;
        rc[b] = (int32_t)((cq * r) >> 30);
        rs[b] = (int32_t)((sq * r) >> 30);
        nb = b + 1;
    }
    k->rbands = 0;
    for (b = 0; b < nb; b++) {
        k->rc[b] = rc[b];
        k->rs[b] = rs[b];
    }
    k->rbands = (uint8_t)nb;
}
static void reed_tune(struct lil *L, uint32_t s)
{
    const lil_slot_t *sp = &L->par->slot[s];
    int32_t note, hz8, n;
    if (sp->fx != FX_REED)
        return;
    note = clampi(sp->p1, 0, 47);
    hz8 = (int32_t)(((uint64_t)440u * 256u * exp2_q16((36 + note - 69) * 65536 / 12)) >> 16);
    n = (int32_t)(((uint32_t)FS * 128u / (uint32_t)(hz8 / 256 > 0 ? hz8 / 256 : 1))) - 384;
    L->slr[s].rlen = n < 512 ? 512 : n;
}
static void step_tune(struct lil *L, uint32_t s)
{
    const lil_slot_t *sp = &L->par->slot[s];
    slot_rt_t *k = &L->slr[s];
    uint32_t i, n;
    switch (sp->fx) {
    case FX_DIFFUSE: {
        static const uint16_t DL[4] = {174, 248, 371, 612};
        static const uint8_t DS[NDIFF] = {32, 48, 64, 80, 96, 112, 128, 160};
        uint32_t sz = (uint32_t)clampi(sp->p1, 0, NDIFF - 1);
        for (i = 0; i < 4u; i++) {
            n = DL[i] * DS[sz] / 128u;
            if (k->dlen[i] != n) {
                k->didx[i] = 0;
                k->dlen[i] = (uint16_t)n;
            }
        }
        break;
    }
    case FX_SAG:
        n = 6u + (uint32_t)clampi(sp->p1, 0, NSAGW - 1);
        if (k->sshift != n || k->swin != 1u << n) {
            memset(L->slot_mem[s], 0, sizeof L->slot_mem[s]);
            k->ssum = 0;
            k->sshift = n;
            k->swin = 1u << n;
        }
        break;
    case FX_FREEZE:
        n = FRZ_LEN[clampi(sp->p1, 0, NFRZ - 1)];
        if (k->n.flen != n) {
            memset(L->slot_mem[s], 0, sizeof L->slot_mem[s]);
            k->n.flen = n;
        }
        break;
    default:
        break;
    }
}
static void mx_poll(struct lil *L)
{
    uint32_t s;
    for (s = 0; s < NSLOT; s++) {
        reson_tune(L, s);
        reed_tune(L, s);
        step_tune(L, s);
    }
    for (s = 0; s < NCH; s++)
        ch_tune(L, s);
}

/* ------------------------------------------------------------ an effect, a sample --- */
static int32_t fx_tick(struct lil *L, uint32_t s, int32_t x)
{
    slot_rt_t *k = &L->slr[s];
    int16_t *b = L->slot_mem[s];
    int32_t wet, xi = sat16(x), bp, lp;
    if (k->bypass)
        return x;
    if (k->lofi) {
        k->odd ^= 1u;
        if (k->odd)
            return x + mulq15(k->last - x, k->pres);
    }
    switch (k->fx) {
    case FX_DELAY:
        k->d += (k->dt - k->d) >> 11;
        wet = line_rd(b, k->w, k->d);
        b[k->w] = (int16_t)sat16(xi + fb_round(k, wet));
        break;
    case FX_FLANGER:
        k->lfo += k->inc;
        wet = line_rd(b, k->w, k->base + mulq15(k->depth, (sin_ph(k->lfo) + 32768) >> 1));
        b[k->w] = (int16_t)sat16(xi + fb_round(k, wet));
        break;
    case FX_CHORUS: {
        int32_t sn;
        b[k->w] = (int16_t)xi;
        k->lfo += k->inc;
        sn = sin_ph(k->lfo);
        wet = (line_rd(b, k->w, k->base + mulq15(k->depth, sn)) + line_rd(b, k->w, k->base - mulq15(k->depth, sn))) >> 1;
        break;
    }
    case FX_TREMOLO: {
        int32_t sn;
        b[k->w] = (int16_t)xi;
        k->lfo += k->inc;
        sn = sin_ph(k->lfo);
        wet = line_rd(b, k->w, (1 << 8) + mulq15(k->depth, (sn + 32768) >> 1));
        wet = mulq15(wet, 32768 - mulq15(22938, (sn + 32768) >> 1));
        break;
    }
    case FX_FORMANT:
        svf3(&k->s1, &k->c1, x, &bp, &lp);
        wet = mulr24(k->k1, bp);
        svf3(&k->s2, &k->c2, x, &bp, &lp);
        wet += mulr24(k->k2, bp) * 3 / 4;
        wet <<= 1;
        break;
    case FX_BITCRUSH:
        if (++k->hcnt >= (uint32_t)k->hold_n) {
            int32_t u = sat16(xi + k->off);
            k->hcnt = 0;
            u &= ~((1 << k->sh) - 1);
            if (k->xm)
                u ^= (u << k->xm) & 0x7FFF;
            k->held = (int16_t)u - k->off;
        }
        wet = k->held;
        break;
    case FX_RESON: {
        uint32_t i;
        int32_t acc = 0;
        for (i = 0; i < k->rbands; i++) {
            int32_t a = k->r1s[i], c = k->r2[i];
            int32_t na = mulr30(k->rc[i], a) - mulr30(k->rs[i], c) + x;
            int32_t nc = mulr30(k->rs[i], a) + mulr30(k->rc[i], c);
            k->r1s[i] = clampi(na, -0x60000000, 0x60000000);
            k->r2[i] = clampi(nc, -0x60000000, 0x60000000);
            acc += mulr30(k->r1s[i], k->r1) * 2;
        }
        wet = acc;
        break;
    }
    case FX_XMOD: {
        int32_t m = xsig(L, k->xsrc);
        switch (k->xmode) {
        case XM_RING: wet = tanh_q15(diode((x + m) * 4) - diode((x - m) * 4)); break;
        case XM_XOR: wet = (int16_t)(sat16(x) ^ sat16(m)); break;
        case XM_FOLD: wet = tri_fold(x + m + (mulq15(x, m) >> 2)); break;
        default: wet = absi(x) >= absi(m) ? x : -m; break;
        }
        break;
    }
    case FX_DUCK:
    case FX_GATE: {
        int32_t a = absi(xsig(L, k->xsrc)), e, gt;
        k->env += a > k->env ? (a - k->env) >> 5 : -(k->env >> 12);
        e = k->env > 16383 ? Q15 : k->env * 2;
        gt = k->fx == FX_DUCK ? Q15 - mulq15(k->depth, e) : Q15 - k->depth + mulq15(k->depth, e);
        k->gg += (gt - k->gg) >> 6;
        wet = mulq15(x, k->gg);
        break;
    }
    case FX_CYCLES: {
        int up = k->zp < 0 && x >= 0, cross = (k->zp < 0) != (x < 0);
        if (k->cmode == CY_LOSS) {
            if (up) {
                k->cyc = (k->cyc + 1u) & 7u;
                k->mult = k->cyc < (k->reps - 1u) ? 0 : Q15;
            }
            wet = mulq15(x, k->mult);
        } else if (k->cmode == CY_DISINT) {
            if (cross) {
                uint32_t rn = rnd_next(&k->r);
                k->mult = rn < k->cyp ? ((rn & 1u) ? -Q15 : 0) : Q15;
            }
            wet = mulq15(x, k->mult);
        } else {
            b[k->tw & SLOT_MASK] = (int16_t)xi;
            if ((up || k->tw - (k->wbw ? k->wb[(k->wbw - 1u) & 31u] : 0u) >= 2048u) && k->wbw - k->wbr < 32u)
                k->wb[k->wbw++ & 31u] = k->tw;
            if (k->rd >= k->ce) {
                if (k->rleft > 1u) {
                    k->rleft--;
                    k->rd = k->cs;
                } else if (k->wbr != k->wbw && k->wb[k->wbr & 31u] > k->ce) {
                    k->cs = k->ce;
                    k->ce = k->wb[k->wbr++ & 31u];
                    k->rd = k->cs;
                    k->rleft = k->reps;
                } else if (k->wbr != k->wbw)
                    k->wbr++;
            }
            if (k->tw - k->rd > 12000u) {
                k->wbr = k->wbw;
                k->cs = k->ce = k->rd = k->tw;
                k->rleft = 0;
            }
            wet = k->rd < k->ce ? b[k->rd++ & SLOT_MASK] : 0;
            k->tw++;
        }
        k->zp = x;
        break;
    }
    case FX_REED: {
        int32_t d = line_rd(b, k->w, k->rlen), f = (d + k->rz) >> 1, pd, reed, o, br;
        k->rz = d;
        br = k->breath + (x >> 2);
        pd = -mulq15(31130, f) - br;
        reed = clampi(22938 - mulq15(9830, pd), -Q15, Q15);
        o = br + mulq15(pd, reed);
        b[k->w] = (int16_t)sat16(o);
        wet = d;
        break;
    }
    case FX_OCTAVE: {
        int32_t pl = k->olp, o1, o2;
        k->olp += mulq15(x - k->olp, 3277);
        if (pl < 0 && k->olp >= 0) {
            k->ff1 ^= 1u;
            if (k->ff1)
                k->ff2 ^= 1u;
        }
        o1 = k->ff1 ? x : -x;
        o2 = k->ff2 ? x : -x;
        wet = k->omode == OC_ONE ? o1 : k->omode == OC_TWO ? o2 : (o1 + o2) >> 1;
        k->ot += mulq15(wet - k->ot, k->otone);
        wet = k->ot;
        break;
    }
    case FX_DIFFUSE: {
        uint32_t i;
        int32_t v = x;
        for (i = 0; i < 4u; i++) {
            int16_t *ln = b + i * 1024u;
            int32_t dl = ln[k->didx[i]], wv = v + mulq15(dl, k->dg);
            ln[k->didx[i]] = (int16_t)sat16(wv);
            v = dl - mulq15(wv, k->dg);
            if (++k->didx[i] >= k->dlen[i])
                k->didx[i] = 0;
        }
        wet = v;
        break;
    }
    case FX_SAG: {
        uint16_t *ab = (uint16_t *)b;
        uint32_t a = (uint32_t)clampi(absi(x), 0, 65535), old = ab[(k->w - k->swin) & SLOT_MASK], av;
        ab[k->w] = (uint16_t)a;
        k->ssum += a - old;
        av = k->ssum >> k->sshift;
        k->gg += (Q15 - mulq15(k->depth, clampi((int32_t)av * 3, 0, Q15)) - k->gg) >> 6;
        wet = mulq15(x, k->gg);
        break;
    }
    case FX_CUTS: {
        static const uint8_t PAT[6][6] = {{3, 3, 2}, {2, 2, 2, 2}, {3, 3, 1, 1}, {4, 2, 2}, {1, 1, 2, 2, 2}, {2, 1, 1, 2, 2}};
        b[k->tw & SLOT_MASK] = (int16_t)xi;
        if (!k->cut_left) {
            uint32_t n, rn = rnd_next(&k->r);
            if (k->cpi >= 6u || !PAT[k->cpat % 6u][k->cpi]) {
                k->cpat = (uint8_t)(rn % 6u);
                k->cpi = 0;
            }
            n = PAT[k->cpat % 6u][k->cpi++];
            k->cut_left = n * k->cunit;
            k->crep = (uint8_t)((rn >> 8) % 1000u < (uint32_t)k->depth);
            if (k->crep) {
                uint32_t div = (rn >> 20) & 3u;
                k->cseg = k->cut_left >> (div == 3u ? 2u : div == 2u ? 1u : 0u);
                if (k->cseg < 64u)
                    k->cseg = 64u;
                k->cstart = k->tw - k->cseg;
                k->cpos = 0;
            }
        }
        if (k->crep) {
            uint32_t e = k->cpos < k->cseg - k->cpos ? k->cpos : k->cseg - k->cpos;
            wet = b[(k->cstart + k->cpos) & SLOT_MASK];
            if (e < 64u)
                wet = wet * (int32_t)e >> 6;
            if (++k->cpos >= k->cseg)
                k->cpos = 0;
        } else
            wet = xi;
        k->cut_left--;
        k->tw++;
        break;
    }
    case FX_AUTOLVL: {
        int32_t a = absi(x);
        k->env += a > k->env ? (a - k->env) >> k->n.ash : -((k->env - a) >> k->n.rsh);
        if (!k->n.cnt--) {
            k->n.cnt = 31u;
            k->n.gt = clampi((k->n.tgt << 12) / (k->env > 64 ? k->env : 64), 256, 65536);
        }
        k->n.g += (k->n.gt - k->n.g) >> 7;
        wet = sat16((int32_t)(((int64_t)x * k->n.g) >> 12));
        break;
    }
    case FX_LPG: {
        int32_t a = absi(xsig(L, k->xsrc)), e = a > 16383 ? Q15 : a * 2, g, c;
        if (e > k->env)
            k->env += (e - k->env) >> 5;
        else
            k->env -= (k->env >> 12) + (mulq15(k->env, k->env) >> 10);
        g = Q15 - k->depth + mulq15(k->depth, k->env);
        c = mulq15(g, g);
        c = c < 400 ? 400 : c;
        k->n.z1 += mulq15(x - k->n.z1, c);
        k->n.z2 += mulq15(k->n.z1 - k->n.z2, c);
        wet = mulq15(k->n.z2, g);
        break;
    }
    case FX_CROSS: {
        int32_t a = absi(xi), y;
        if (k->cmode == CR_DEAD)
            y = a > k->n.thr ? mulq15(a - k->n.thr, k->n.ginv) : 0;
        else
            y = k->n.thr - a;
        wet = xi < 0 ? -y : y;
        break;
    }
    case FX_FRICT: {
        int32_t bv = (xi * k->n.fw) >> 7, sp = (int32_t)(((int64_t)k->n.kk * k->n.fp) >> 30), rel = bv - k->n.fv;
        if (k->n.stuck) {
            k->n.fv = bv;
            if (absi(sp) > 2 * k->n.fk)
                k->n.stuck = 0;
        } else if (absi(rel) <= k->n.fk && absi(sp) <= 2 * k->n.fk) {
            k->n.stuck = 1;
            k->n.fv = bv;
        } else
            k->n.fv += (rel > 0 ? k->n.fk : -k->n.fk) - sp - (k->n.fv >> 12);
        k->n.fp = clampi(k->n.fp + k->n.fv, -(98304 << 8), 98304 << 8);
        k->n.fdc += (k->n.fp - k->n.fdc) >> 10;
        wet = (k->n.fp - k->n.fdc) >> 8;
        break;
    }
    case FX_GLOPE: {
        int32_t a = absi(x), gi, c1, c2;
        k->env += a > k->env ? (a - k->env) >> 5 : -(k->env >> 10);
        if (k->env > k->n.thr)
            k->n.g += (Q15 - k->n.g) >> 6;
        else if (k->env < k->n.thr >> 1)
            k->n.g -= (k->n.g >> k->n.rsh) + 1;
        k->n.g = clampi(k->n.g, 0, Q15);
        gi = Q15 - k->n.g;
        c1 = 300 + mulq15(mulq15(k->n.g, k->n.g), 32467);
        c2 = mulq15(gi, gi) >> 2;
        k->n.z1 += mulq15(x - k->n.z1, c1);
        k->n.z2 += mulq15(k->n.z1 - k->n.z2, c2);
        wet = mulq15(k->n.z1 - k->n.z2, k->n.g < 8192 ? k->n.g * 4 : Q15);
        break;
    }
    case FX_FREEZE: {
        int32_t rd = b[(k->w - k->n.flen) & SLOT_MASK];
        b[k->w] = (int16_t)(k->n.ffb == Q15 ? rd : sat16(xi + mulq15(rd, k->n.ffb)));
        wet = rd;
        break;
    }
    default:                            /* GLITCH */
        b[k->w] = (int16_t)xi;
        if (!k->gleft) {
            if (rnd_next(&k->r) < 162000u) {
                k->gleft = k->greps;
                k->gpos = 0;
                k->gstart = k->w - k->glen;
            }
            wet = xi;
        } else {
            wet = b[(k->gstart + k->gpos) & SLOT_MASK];
            if (++k->gpos >= k->glen) {
                k->gpos = 0;
                k->gleft--;
            }
        }
        break;
    }
    k->w = (k->w + 1u) & SLOT_MASK;
    if (k->lofi)
        wet &= ~63;
    k->last = wet;
    return x + mulq15(wet - x, k->pres);
}

/* ------------------------------------------------------------ a channel, a sample --- */
AINL int32_t ch_strip(ch_rt_t *k, int16_t *ln, int32_t x)
{
    int32_t u, bp, lp, hp, a;
    if (k->namp) {                      /* the noise, before the gain */
        int32_t w = rnd_bi(&k->r), n;
        switch (k->ntype) {
        case NZ_PINK:
            k->pk0 = mulq15(k->pk0, 32691) + mulq15(w, 3245);
            k->pk1 = mulq15(k->pk1, 31556) + mulq15(w, 9716);
            k->pk2 = mulq15(k->pk2, 18678) + mulq15(w, 34494);
            n = (k->pk0 + k->pk1 + k->pk2 + mulq15(w, 6056)) >> 2;
            break;
        case NZ_RED:
            k->red = k->red - (k->red >> 8) + (w >> 4);
            n = k->red >> 1;
            break;
        case NZ_CRACKLE:
            n = rnd_next(&k->r) < 4000000u ? w : w >> 5;
            break;
        case NZ_GEIGER:
            if (rnd_next(&k->r) < (uint32_t)k->namp)
                k->click = (w < 0 ? -3277 : 3277) * 4;
            n = mulq15(k->click, 16384 + (w >> 2));
            k->click -= k->click >> 5;
            x += n;
            n = 0;
            break;
        case NZ_HUM:
            k->hum += 4869970u;
            n = (sin_ph(k->hum) * 5 + sin_ph(k->hum * 2u) * 3 + sin_ph(k->hum * 3u) * 2) / 10 + (w >> 3);
            break;
        default:
            n = w;
            break;
        }
        if (k->ntype != NZ_GEIGER)
            x += mulq15(n, k->namp);
    }
    k->dcy = k->dcy + ((x - k->dcx) << 8) - (k->dcy >> 11) * 3;   /* the coupling capacitor */
    k->dcx = x;
    u = k->dcy >> 8;
    u = mulq15(u, k->gp);               /* GAIN */
    k->gp += k->dgp;
    {                                   /* the tube */
        int32_t t = mulq12(u, k->drive);
        t = t > 0 ? mulq12(t, k->kpos) : mulq12(t, k->kneg);
        u = (k->tmode >= TM_SPIRAL ? shape_q15(k->tmode - TM_SPIRAL, t + k->bias) : tanh_q15(t + k->bias)) - k->tb0;
        if (k->tmode == TM_LIN)
            u <<= 1;
    }
    if (k->fgain) {                     /* FOLD */
        int32_t y = mulq12(u, k->fgain);
        uint32_t m = ((uint32_t)(y + 32768)) & 0x1FFFFu;
        u = m < 65536u ? (int32_t)m - 32768 : 98304 - (int32_t)m;
    }
    u = mulq12(u, k->opg);              /* the op-amp, and the overload protection over it */
    a = u < 0 ? -u : u;
    if (k->trip > 0) {
        k->trip--;
        u = 0;
    } else if (a > k->thr) {
        k->trip = 44 + (int32_t)(rnd_next(&k->r) >> 23);
        u = 0;
    } else if (u > 0)
        u = mulq15(k->rail, tanh_q15(mulq15(u, k->irail)));
    else
        u = mulq15(k->railn, tanh_q15(mulq15(u, k->irailn)));
    {
        int32_t d = u - k->opy;
        d = clampi(d, -k->slew, k->slew);
        u = k->opy + d;
        u = k->opy + mulq15(u - k->opy, k->oplp);
        k->opy = u;
    }
    if (k->ft != FT_SHELF) {            /* HIGH and LOW */
        svf3(&k->sh, &k->fh, u, &bp, &lp);
        u = lp;
        hp = svf3(&k->sl, &k->fl, u, &bp, &lp);
        u = hp;
    } else {
        if (k->ah || (k->eqmod & 1u)) {
            hp = svf3(&k->sh, &k->fh, u, &bp, &lp);
            u += mulq15(hp, k->ah);
        }
        if (k->al || (k->eqmod & 2u)) {
            svf3(&k->sl, &k->fl, u, &bp, &lp);
            u += mulq15(lp, k->al);
        }
    }
    if (k->mt != MT_PEAK || k->am || (k->eqmod & 4u)) {   /* the middle */
        svf3(&k->sm, &k->fm, u, &bp, &lp);
        bp = mulr24(k->fm.k, bp);
        if (k->mt == MT_PEAK)
            u += mulq15(bp, k->am);
        else if (k->mt == MT_NOTCH)
            u -= bp;
        else
            u = bp;
    }
    {                                   /* the brickwall limiter: its look-ahead line is the loop's delay */
        uint32_t rd;
        int32_t o;
        a = u < 0 ? -u : u;
        ln[k->lw] = (int16_t)sat16(u >> 1);
        rd = (k->lw - k->lahead) & LIM_MASK;
        k->lw = (k->lw + 1u) & LIM_MASK;
        if (a >= k->env) {
            k->env = a;
            k->hold = k->lahead;
            k->gcnt = 0;
        } else if (k->hold)
            k->hold--;
        else
            k->env -= (int32_t)(((int64_t)k->env * k->rel) >> 15);
        if (k->gcnt-- == 0u) {
            k->gcnt = 3;
            k->g = k->env > LIM_T ? (int32_t)((uint32_t)(LIM_T << 15) / (uint32_t)k->env) : Q15;
        }
        o = mulq15((int32_t)ln[rd] << 1, k->g);
        u = clampi(o, -LIM_T - 512, LIM_T + 512);
    }
    return u;
}

/* the block, a sample at a time: every channel, the slots on the sends, the buses */
static void mx_samples(struct lil *L)
{
    uint32_t i, c, s;
    for (i = 0; i < CTL; i++) {
        int32_t mxl = 0, mxr = 0, s1 = 0, s2 = 0, r1 = 0, r2 = 0;
        for (c = 0; c < NCH; c++) {
            ch_rt_t *k = &L->chr[c];
            int32_t y, q;
            y = k->dead ? 0 : ch_strip(k, L->lim_mem[c], *k->srcp);
            if (k->snd) {
                s1 += mulq15(y, k->gs1);
                s2 += mulq15(y, k->gs2);
                k->gs1 += k->dgs1;
                k->gs2 += k->dgs2;
            }
            q = mulq15(y, k->gl);
            k->gl += k->dgl;
            L->ch_pre[c] = q;
            if (L->slr[c].in == FI_INS) {
                q = fx_tick(L, c, q);
                L->slot_y[c] = q;
            }
            L->ch_post[c] = q;
            if (k->pan) {
                mxl += mulq15(q, k->gpl);
                mxr += mulq15(q, k->gpr);
                k->gpl += k->dgpl;
                k->gpr += k->dgpr;
            }
            q = q < 0 ? -q : q;
            if (q > k->pk)
                k->pk = q;
        }
        L->run += (L->run_to - L->run) / 1024;   /* (about 25 ms) */
        if (L->run != L->run_to && absi(L->run_to - L->run) < 1024)
            L->run += L->run_to > L->run ? 1 : -1;
        L->b_mixl = mxl;
        L->b_mixr = mxr;
        L->b_s1 = s1;
        L->b_s2 = s2;
        s1 = mulq15(s1, L->run);
        s2 = mulq15(s2, L->run);
        for (s = 0; s < NSLOT; s++) {
            slot_rt_t *k = &L->slr[s];
            int32_t y;
            if (k->in == FI_NON || (k->in == FI_INS && s == SLOT_OUT))
                y = 0;
            else if (k->in == FI_INS)
                y = L->slot_y[s];
            else
                y = fx_tick(L, s, k->in == FI_SEN1 ? s1 : k->in == FI_SEN2 ? s2 : s ? L->slot_y[s - 1u] : 0);
            L->slot_y[s] = y;
            if (k->out == FO_RET1)
                r1 += y;
            else if (k->out == FO_RET2)
                r2 += y;
        }
        L->b_r1 = r1;
        L->b_r2 = r2;
        L->raw_l[i] = mulq15(mxl, L->run);
        L->raw_r[i] = mulq15(mxr, L->run);
        L->raw_r1[i] = r1;
        L->raw_r2[i] = r2;
    }
}

/* ------------------------------------------------------------ the output --- */
AINL int32_t ceiling(int32_t x)         /* above half scale, a soft knee into full scale */
{
    int32_t a = absi(x);
    if (a <= Q15 / 2)
        return x;
    a = Q15 / 2 + (tanh_q15((a - Q15 / 2) * 2) >> 1);
    return x < 0 ? -a : a;
}
static void out_coef(struct lil *L)
{
    lil_out_t now = L->par->out;
    now.level = (int16_t)clampi(now.level + L->trim_out, 0, PMAX);
    if (!L->ofresh && !memcmp(&now, &L->oseen, sizeof now))
        return;
    L->og1 = snd_q15(now.ret1);
    L->og2 = snd_q15(now.ret2);
    L->ogmt = db10_q15(main_db10(clampi(now.level, 0, PMAX)));
    if (L->ofresh)
        L->ogm = L->ogmt;
    L->ofresh = 0;
    L->oseen = now;
}
static void out_stage(struct lil *L)
{
    uint32_t i, j;
    int32_t pk = 0;
    uint32_t pw = 0;
    for (i = 0; i < CTL; i++) {
        int32_t x[2], ret = mulq15(L->raw_r1[i], L->og1) + mulq15(L->raw_r2[i], L->og2);
        x[0] = (L->raw_l[i] + ret) >> 1;      /* (6 dB down: channels at their ceiling fill the bus over) */
        x[1] = (L->raw_r[i] + ret) >> 1;
        if (L->slr[SLOT_OUT].in == FI_INS) {  /* slot 9 as the output's insert: on the middle, the sides kept */
            int32_t m = (x[0] + x[1]) >> 1, y = fx_tick(L, SLOT_OUT, m);
            x[0] += y - m;
            x[1] += y - m;
            L->slot_y[SLOT_OUT] = y;
        }
        for (j = 0; j < 2u; j++) {            /* the coupling: the tubes' DC kept off */
            L->odcy[j] = L->odcy[j] + ((x[j] - L->odcx[j]) << 8) - (L->odcy[j] >> 11) * 3;
            L->odcx[j] = x[j];
            x[j] = mulq15(L->odcy[j] >> 8, L->ogm);
        }
        L->ogm += (L->ogmt - L->ogm) >> 9;
        {
            int32_t a = absi(x[0]) > absi(x[1]) ? absi(x[0]) : absi(x[1]), q = clampi(a >> 6, 0, 1023);
            pk = a > pk ? a : pk;
            pw += (uint32_t)(q * q);
        }
        L->blk[2 * i] = (float)ceiling(x[0]) * (1.f / 32768.f);
        L->blk[2 * i + 1] = (float)ceiling(x[1]) * (1.f / 32768.f);
    }
    if (L->out_pw < 0x40000000u) {
        L->out_pw += pw >> 5;
        L->out_pw_n++;
    }
    L->out_meter = pk > L->out_meter ? pk : L->out_meter - (L->out_meter >> 4);
}

/* ------------------------------------------------------------ the modulation (mod.c) --- */
static const int16_t MD_SPAN[MD_N] = {500, 500, 500, 500, 500, 500, 500, 500, 120, 50, 500, 500, 500, 500, 500, 50, 50, 500};
AINL int32_t mod_rand(struct lil *L)
{
    L->mod_rs = L->mod_rs * 1664525u + 1013904223u;
    return (int32_t)(L->mod_rs >> 16) - 32768;
}
AINL uint32_t mod_inc(int32_t rate) { return (uint32_t)(((uint64_t)31166u * exp2_q16(clampi(rate, 0, 100) * 7189)) >> 16); }
static int mod_on(const lil_mod_t *m)
{
    uint32_t i;
    for (i = 0; i < NMSLOT; i++)
        if (m->s[i].src && m->s[i].amt)
            return 1;
    return 0;
}
static void mod_block(struct lil *L, uint32_t c)
{
    const lil_mod_t *m = &L->par->ch[c].mod;
    mst_t *st = &L->mst[c];
    uint32_t k, i;
    int32_t ro[2] = {st->off[MD_RATE1], st->off[MD_RATE2]};
    int32_t lv = L->ch_meter[c];
    memset(st->off, 0, sizeof st->off);
    if (lv > 1200 && !st->loud) {      /* an onset: loud after 30 ms or more of quiet */
        st->loud = 1;
        if (st->quiet >= 40u) {
            st->rnd = (int16_t)mod_rand(L);
            st->fade[0] = st->fade[1] = 0;
            for (k = 0; k < 2u; k++)
                if (m->lfo[k].mode != MM_FREE) {
                    st->ph[k] = 0;
                    st->held[k] = 0;
                }
        }
        st->quiet = 0;
    } else if (lv < 400) {
        st->loud = 0;
        if (st->quiet < 0xFFFFu)
            st->quiet++;
    }
    if (!mod_on(m))
        return;
    for (k = 0; k < 2u; k++) {
        const lil_lfo_t *f = &m->lfo[k];
        uint32_t p0 = st->ph[k], inc = mod_inc((int32_t)f->rate + ro[k]), p1 = p0 + inc, t;
        int wrap = p1 < p0;
        int32_t v;
        if (st->held[k])
            p1 = p0;
        else if (wrap && f->mode == MM_ONCE) {
            p1 = 0xFFFFFFFFu;
            st->held[k] = 1;
        }
        if (wrap && !st->held[k]) {
            st->a[k] = st->b[k];
            st->b[k] = mod_rand(L);
        }
        st->ph[k] = p1;
        t = p1 >> 16;
        switch (f->shape) {
        case MS_TRI: v = t < 32768u ? (int32_t)t * 2 - 32768 : 32767 - ((int32_t)t - 32768) * 2; break;
        case MS_SAWU: v = (int32_t)t - 32768; break;
        case MS_SAWD: v = 32767 - (int32_t)t; break;
        case MS_SQR: v = t < 32768u ? 32767 : -32768; break;
        case MS_STEPS: v = st->b[k]; break;
        case MS_DRIFT: v = st->a[k] + (int32_t)(((int64_t)(st->b[k] - st->a[k]) * (int32_t)t) >> 16); break;
        default: v = sin_ph(p1); break;
        }
        if (st->fade[k] < Q16)
            st->fade[k] += f->fade ? (int32_t)(65536u / (f->fade * 138u) + 1u) : Q16;
        if (st->fade[k] > Q16)
            st->fade[k] = Q16;
        st->val[k] = (int32_t)(((int64_t)v * st->fade[k]) >> 16);
    }
    for (i = 0; i < NMSLOT; i++) {
        const lil_mslot_t *s = &m->s[i];
        int32_t v, o;
        if (!s->src || !s->amt || s->dst >= MD_N)
            continue;
        if (s->src == MSRC_L1 || s->src == MSRC_L2)
            v = st->val[s->src - MSRC_L1];
        else if (s->src == MSRC_LEVEL)
            v = clampi(lv * 4 - Q15, -Q15, Q15);
        else if (s->src == MSRC_OUT)
            v = clampi(L->out_meter * 4 - Q15, -Q15, Q15);
        else
            v = st->rnd;
        o = v * s->amt * MD_SPAN[s->dst] / (Q15 * 100);
        st->off[s->dst] = (int16_t)clampi(st->off[s->dst] + o, -1000, 1000);
    }
}
static void mod_apply(struct lil *L, uint32_t c, lil_ch_t *e, lil_slot_t *sl)
{
    const int16_t *o = L->mst[c].off;
    const int16_t *mc = L->macro;
#define MV(f, d, lo, hi) do { if (o[d]) (f) = (int16_t)clampi((f) + o[d], lo, hi); } while (0)
#define MAC(f, d, lo, hi) do { if (mc[d]) (f) = (int16_t)clampi((f) + mc[d], lo, hi); } while (0)
    MV(e->gain, MD_GAIN, 0, PMAX);
    if (e->noise)
        MV(e->noise, MD_NOISE, 1, PMAX);
    MV(e->mfreq, MD_FREQ, 0, PMAX);
    MV(e->mgain, MD_MID, 0, PMAX);
    MV(e->high, MD_HIGH, 0, PMAX);
    MV(e->low, MD_LOW, 0, PMAX);
    MV(e->lim, MD_LIM, 0, PMAX);
    MV(e->over, MD_OVER, 0, PMAX);
    if (e->level)
        MV(e->level, MD_LEVEL, 1, LVL_MAX);
    MV(e->pan, MD_PAN, -PAN_MAX, PAN_MAX);
    if (e->send1)
        MV(e->send1, MD_SEND1, 1, PMAX);
    if (e->send2)
        MV(e->send2, MD_SEND2, 1, PMAX);
    if (e->fold)
        MV(e->fold, MD_FOLD, 1, PMAX);
    if (sl) {
        if (!fx_pcount(sl->fx, 0))
            MV(sl->p1, MD_FX1, 0, PMAX);
        if (!fx_pcount(sl->fx, 1))
            MV(sl->p2, MD_FX2, 0, PMAX);
        MV(sl->pres, MD_FXMIX, 0, PMAX);
    }
    /* GRANOLA's LFOs, on every channel (MACRO ALL); then the trim's */
    MAC(e->gain, LIL_MAC_GAIN, 0, PMAX);
    MAC(e->lim, LIL_MAC_LIMIT, 0, PMAX);
    MAC(e->mfreq, LIL_MAC_FREQ, 0, PMAX);
    MAC(e->mgain, LIL_MAC_MID, 0, PMAX);
    MAC(e->over, LIL_MAC_PROTECT, 0, PMAX);
    if (e->send1)
        MAC(e->send1, LIL_MAC_SEND1, 1, PMAX);
    if (e->send2)
        MAC(e->send2, LIL_MAC_SEND2, 1, PMAX);
    if (e->noise)
        MAC(e->noise, LIL_MAC_NOISE, 1, PMAX);
    if (e->fold)
        MAC(e->fold, LIL_MAC_FOLD, 1, PMAX);
    e->gain = (int16_t)clampi(e->gain + L->trim_gain[c], 0, PMAX);
    e->over = (int16_t)clampi(e->over + L->trim_over[c], 0, PMAX);
#undef MV
#undef MAC
}

/* the gains a channel glides to this block */
static void ch_gains(struct lil *L, uint32_t c)
{
    ch_rt_t *k = &L->chr[c];
    const lil_ch_t *p = &k->seen;
    int32_t on = !p->mute, tp, tl, tpl, tpr, t1, t2;
    uint32_t ph = (uint32_t)(clampi(p->pan, -PAN_MAX, PAN_MAX) + PAN_MAX) * (0x40000000u / (2u * PAN_MAX));
    tp = db10_q15(clampi(p->gain, 0, PMAX) * 480 / PMAX);
    tl = on ? lvl_q15(p->level) : 0;
    tpl = p->mainmix ? sin_ph(ph + 0x40000000u) : 0;
    tpr = p->mainmix ? sin_ph(ph) : 0;
    t1 = on ? snd_q15(p->send1) : 0;
    t2 = on ? snd_q15(p->send2) : 0;
#define GLIDE(cur, d, t) do { (d) = ((t) - (cur)) / (int32_t)CTL; } while (0)
    GLIDE(k->gp, k->dgp, tp);
    GLIDE(k->gl, k->dgl, tl);
    GLIDE(k->gpl, k->dgpl, tpl);
    GLIDE(k->gpr, k->dgpr, tpr);
    GLIDE(k->gs1, k->dgs1, t1);
    GLIDE(k->gs2, k->dgs2, t2);
#undef GLIDE
    k->snd = (k->gs1 | k->gs2 | k->dgs1 | k->dgs2) != 0;
    k->pan = (k->gpl | k->gpr | k->dgpl | k->dgpr) != 0;
    {
        int dead = !tl && !t1 && !t2 && !k->gl && !k->gs1 && !k->gs2;
        if (k->dead && !dead) {         /* back: the loop from silence */
            memset(&k->sh, 0, sizeof k->sh);
            memset(&k->sl, 0, sizeof k->sl);
            memset(&k->sm, 0, sizeof k->sm);
            k->dcx = k->dcy = k->opy = k->trip = k->env = 0;
            k->g = Q15;
            k->hold = 0;
            memset(L->lim_mem[c], 0, sizeof L->lim_mem[c]);
        }
        k->dead = (uint8_t)dead;
    }
}

static void mix_block(struct lil *L)
{
    uint32_t c;
    for (c = 0; c < NSLOT; c++)
        L->eff_slot[c] = L->par->slot[c];
    for (c = 0; c < NCH; c++) {
        mod_block(L, c);
        L->eff_ch[c] = L->par->ch[c];
        mod_apply(L, c, &L->eff_ch[c], &L->eff_slot[c]);
        ch_coef(L, c);
        ch_gains(L, c);
    }
    for (c = 0; c < NSLOT; c++)
        slot_coef(L, c);
    out_coef(L);
    mx_samples(L);
    out_stage(L);
    for (c = 0; c < NCH; c++) {
        ch_rt_t *k = &L->chr[c];
        L->ch_meter[c] = k->pk > L->ch_meter[c] ? k->pk : L->ch_meter[c] - (L->ch_meter[c] >> 5);
        k->pk = 0;
    }
    L->samples += CTL;
}

/* ------------------------------------------------------------ the trim (patch.c) --- *
 * A patch just drawn or loaded is played into for a moment, as a player would. For its first two seconds a channel
 * with its fader up that is still not sounding has its GAIN raised 3 dB at a time until it sings; the output is
 * listened to and its main level set once, near -16 dB, its peaks under -4 dB. Then a guard: the output held at its
 * ceiling, the main level comes down a dB at a time. The faders are never touched. */
static uint32_t lil_ms(const struct lil *L) { return (uint32_t)(L->samples * 1000u / FS); }
static int32_t db10_of(uint32_t x) { return (int32_t)(((int64_t)(log2_q16(x) - (15 << 16)) * 3945661) >> 32); }
static void trim_level(struct lil *L, int32_t to, int32_t ceil, int32_t up)
{
    uint32_t mean;
    int32_t db10, d;
    if (!L->out_pw_n)
        return;
    mean = L->out_pw < (1u << 26) ? (L->out_pw << 6) / L->out_pw_n : (L->out_pw / L->out_pw_n) << 6;
    if (mean < 1u)
        return;
    db10 = (int32_t)(((int64_t)(log2_q16(mean) - (24 << 16)) * 1972830) >> 32);
    d = to - db10;
    if (L->trim.pk > 0 && d > ceil - db10_of((uint32_t)L->trim.pk))
        d = ceil - db10_of((uint32_t)L->trim.pk);
    if (d > up)
        d = up;
    L->trim_out = (int16_t)(clampi(L->par->out.level + L->trim_out + d * PMAX / 600, 40, PMAX) - L->par->out.level);
}
static void trim_start(struct lil *L)
{
    uint32_t c;
    L->trim.on = 1;
    L->trim.early = 0;
    L->trim.t0 = lil_ms(L);
    L->trim.woke_at = L->trim.t0;
    L->trim.pk = 0;
    L->trim.hot_since = 0;
    for (c = 0; c < NCH; c++) {
        L->trim_gain[c] = L->trim_over[c] = 0;
        memset(L->mst[c].ph, 0, sizeof L->mst[c].ph);   /* (a synced recipe's LFOs from one phase) */
    }
    L->trim_out = 0;
}
static void trim_poll(struct lil *L)
{
    uint32_t now = lil_ms(L), el = now - L->trim.t0, c;
    int32_t lvl = L->par->out.level + L->trim_out;
    if (L->out_meter > 29000) {        /* the guard */
        if (!L->trim.hot_since)
            L->trim.hot_since = now | 1u;
        else {
            uint32_t t = L->trim.on ? 120u : 330u;
            if (now - L->trim.hot_since >= t && now - L->trim.guard_at >= t) {
                L->trim.guard_at = now;
                L->trim_out = (int16_t)(clampi(lvl - (L->trim.on ? PMAX / 20 : PMAX / 60), 0, PMAX) - L->par->out.level);
            }
        }
    } else
        L->trim.hot_since = 0;
    if (!L->trim.on)
        return;
    if (el < 2400u) {
        if (!L->trim.early) {           /* the first look (0.25 .. 0.9 s) */
            if (el < 250u) {
                L->out_pw = L->out_pw_n = 0;
                L->trim.pk = 0;
            } else {
                if (L->out_meter > L->trim.pk)
                    L->trim.pk = L->out_meter;
                if (el >= 900u) {
                    L->trim.early = 1;
                    if (L->out_pw_n && L->trim.pk > 300)
                        trim_level(L, -175, -60, 200);
                }
            }
        }
        if (el >= 600u && now - L->trim.woke_at >= 150u) {   /* a loop still silent: its GAIN up */
            L->trim.woke_at = now;
            for (c = 0; c < NCH; c++) {
                const lil_ch_t *p = &L->par->ch[c];
                if (p->level && !p->mute && L->ch_meter[c] < 600) {
                    if (p->gain + L->trim_gain[c] < PMAX)
                        L->trim_gain[c] = (int16_t)(L->trim_gain[c] + 63);
                    if (p->over + L->trim_over[c] < PMAX)
                        L->trim_over[c] = (int16_t)(L->trim_over[c] + 60);
                }
            }
        }
        if (L->trim.early) {
            L->out_pw = L->out_pw_n = 0;
            L->trim.pk = 0;
        }
        return;
    }
    if (L->out_meter > L->trim.pk)
        L->trim.pk = L->out_meter;
    if (el < 3600u || !L->out_pw_n)
        return;
    L->trim.on = 0;
    trim_level(L, -160, -40, 600);
}

/* ------------------------------------------------------------ the instance --- */
void lil_init(lil_t *L, uint32_t seed)
{
    uint32_t c;
    memset(L, 0, sizeof *L);
    for (c = 0; c < NCH; c++) {
        L->chr[c].fresh = 1;
        L->chr[c].g = Q15;
        L->chr[c].dead = 1;
        rnd_seed(&L->chr[c].r, 0x5EED1u + c * 977u + seed);
    }
    for (c = 0; c < NSLOT; c++) {
        L->slr[c].fresh = 1;
        rnd_seed(&L->slr[c].r, 0xF00Du + c * 131u + seed);
    }
    L->ofresh = 1;
    L->run = L->run_to = Q15;
    L->mod_rs = 0x9E3779B9u ^ seed;
    L->blk_pos = CTL;
}
void lil_render(lil_t *L, const lil_patch_t *p, const int16_t *macro, uint32_t trim, float *out, int frames)
{
    int at = 0;
    L->par = p;
    if (macro)
        memcpy(L->macro, macro, sizeof L->macro);
    else
        memset(L->macro, 0, sizeof L->macro);
    if (!L->trim.started || trim != L->trim.serial) {
        L->trim.started = 1;
        L->trim.serial = trim;
        trim_start(L);
    }
    mx_poll(L);
    while (at < frames) {
        int n;
        if (L->blk_pos >= CTL) {
            mix_block(L);
            trim_poll(L);               /* (a block at a time: the same whatever the caller's frame counts) */
            L->blk_pos = 0;
        }
        n = CTL - L->blk_pos;
        if (n > frames - at)
            n = frames - at;
        memcpy(out + 2 * at, L->blk + 2 * L->blk_pos, sizeof(float) * 2u * (size_t)n);
        L->blk_pos += n;
        at += n;
    }
}
float lil_meter(const lil_t *L, int c) { return c >= 0 && c < NCH ? (float)L->ch_meter[c] / (float)LIM_T : 0.f; }
int lil_alive(const lil_t *L, int c) { return c >= 0 && c < NCH && !L->chr[c].dead; }
const lil_ch_t *lil_now(const lil_t *L, int c) { return &L->eff_ch[c >= 0 && c < NCH ? c : 0]; }
void lil_stopped(lil_t *L, int stopped) { L->run_to = stopped ? 0 : Q15; }
float lil_out_meter(const lil_t *L) { return (float)L->out_meter / (float)Q15; }

/* ============================================================ the patches (patch.c) === *
 * A FAMILY is a kind of no-input sound: how its channels are connected, how they are voiced, which effects it reaches
 * for, its space -- and how it MOVES. A family is a RECIPE: an archetype, never a fixed patch. The last, FREE, has no
 * direction. Every patch's faders are set a little past where its loops start to sing. */
enum { RC_SOLO, RC_RING, RC_WEB, RC_SEND, RC_N };
#define SH_SINE 1u
#define SH_TRI 2u
#define SH_SAWU 4u
#define SH_SAWD 8u
#define SH_SQR 16u
#define SH_STEPS 32u
#define SH_DRIFT 64u
#define MD_LOOP 0xFEu
#define MD_ANY 0xFDu
#define SH_ALL 127u
typedef struct {
    uint8_t p, dst, shapes, rlo, rhi, alo, ahi, fade;
} gesture_t;
typedef struct {
    const char *name;
    uint8_t topo[RC_N];
    uint8_t ret;
    uint8_t nlo, nhi;
    int16_t lim_lo, lim_hi;
    int16_t mf_lo, mf_hi;
    uint8_t mt[MT_N];
    int16_t mg_lo, mg_hi;
    uint8_t cut;
    int16_t hi_lo, hi_hi, lo_lo, lo_hi;
    uint8_t sat;
    uint8_t tube[TB_N], opamp[OA_N], noise[NZ_N];
    int16_t ov_lo, ov_hi;
    uint8_t ins;
    uint8_t fx[FX_RESON];
    uint8_t lofi;
    uint8_t space[6];
    int16_t sp_lo, sp_hi;
    int8_t m_lo, m_hi;
    uint8_t cluster;
    uint8_t chaos;
    gesture_t g[3];
    uint8_t sync;
} family_t;
static const family_t FAM[] = {
    {"DRONE", {5, 2, 1, 1}, 25, 2, 4, 620, 1000, 80, 450, {8, 0, 2}, 600, 900, 20, 300, 650, 400, 750, 25,
     {2, 2, 1, 3, 3, 3}, {3, 1, 3, 2, 1, 1}, {1, 4, 3, 0, 0, 2}, 500, 950, 25, {4, 2, 3, 0, 1, 0, 0}, 10,
     {0, 2, 0, 3, 3, 1}, 250, 450, 10, 20, 0, 5,
     {{80, MD_FREQ, SH_DRIFT | SH_SINE, 8, 30, 4, 14, 40}, {50, MD_PAN, SH_DRIFT, 5, 20, 20, 60, 0},
      {30, MD_LOOP, SH_DRIFT, 5, 25, 6, 18, 50}}, 0},
    {"WHISTLE", {6, 1, 0, 1}, 10, 2, 4, 0, 230, 650, 960, {4, 0, 5}, 500, 900, 40, 650, 1000, 300, 700, 10,
     {2, 3, 1, 1, 1, 1}, {4, 4, 1, 0, 0, 2}, {4, 3, 0, 0, 0, 0}, 600, 1000, 20, {3, 0, 3, 3, 0, 0, 0}, 0,
     {2, 3, 3, 0, 0, 0}, 150, 350, 5, 15, 0, 5,
     {{60, MD_FREQ, SH_SINE | SH_TRI, 45, 66, 2, 6, 30}, {40, MD_LOOP, SH_DRIFT, 18, 40, 10, 25, 0},
      {25, MD_LIM, SH_DRIFT, 10, 30, 3, 10, 0}}, 0},
    {"SIREN", {5, 1, 0, 2}, 10, 1, 3, 200, 700, 300, 800, {7, 0, 3}, 650, 950, 20, 400, 800, 350, 700, 30,
     {3, 2, 2, 1, 1, 1}, {3, 3, 2, 1, 0, 1}, {3, 3, 1, 0, 0, 1}, 550, 950, 20, {4, 1, 1, 0, 0, 0, 0}, 0,
     {1, 3, 1, 1, 1, 0}, 200, 400, 15, 30, 0, 0,
     {{100, MD_FREQ, SH_SINE | SH_TRI | SH_SAWU, 40, 62, 30, 70, 20}, {50, MD_LIM, SH_TRI | SH_SINE, 30, 52, 10, 30, 0},
      {30, MD_PAN, SH_SINE, 35, 55, 30, 70, 0}}, 1},
    {"CHIRP", {5, 0, 2, 1}, 15, 2, 4, 0, 500, 400, 900, {6, 1, 3}, 550, 900, 30, 450, 900, 300, 700, 30,
     {3, 2, 2, 1, 1, 1}, {3, 3, 2, 1, 1, 2}, {3, 2, 0, 2, 1, 0}, 450, 900, 25, {3, 1, 0, 1, 0, 1, 2}, 15,
     {3, 1, 3, 0, 0, 0}, 120, 300, 10, 25, 0, 10,
     {{100, MD_LIM, SH_SAWU | SH_SAWD | SH_SQR, 70, 90, 20, 60, 0}, {70, MD_FREQ, SH_SAWD | SH_STEPS, 65, 88, 20, 50, 0},
      {30, MD_LOOP, SH_SQR, 60, 80, 15, 40, 0}}, 0},
    {"STATIC", {3, 0, 2, 3}, 50, 3, 5, 100, 700, 200, 950, {3, 3, 4}, 300, 900, 70, 450, 900, 450, 900, 50,
     {2, 1, 3, 2, 1, 1}, {1, 1, 3, 4, 4, 2}, {2, 1, 0, 4, 1, 1}, 0, 250, 30, {1, 0, 0, 1, 0, 4, 4}, 40,
     {3, 1, 2, 1, 0, 0}, 80, 250, 10, 25, 0, 25,
     {{70, MD_OVER, SH_STEPS, 55, 80, 20, 50, 0}, {50, MD_LOOP, SH_STEPS, 60, 85, 15, 40, 0},
      {30, MD_NOISE, SH_STEPS | SH_SQR, 40, 70, 20, 50, 0}}, 0},
    {"GEIGER", {6, 0, 0, 1}, 20, 2, 4, 0, 400, 500, 950, {3, 0, 6}, 500, 900, 30, 500, 1000, 300, 700, 20,
     {2, 2, 2, 1, 1, 1}, {3, 3, 1, 1, 1, 1}, {0, 0, 0, 1, 8, 0}, 300, 700, 30, {3, 0, 0, 0, 0, 2, 4}, 30,
     {4, 1, 4, 0, 0, 0}, 150, 350, -5, 5, 0, 10,
     {{80, MD_NOISE, SH_STEPS | SH_DRIFT, 40, 70, 20, 60, 0}, {40, MD_FREQ, SH_STEPS, 50, 70, 15, 40, 0},
      {30, MD_FX2, SH_STEPS, 45, 70, 20, 50, 0}}, 0},
    {"SWARM", {1, 0, 6, 0}, 10, 4, 6, 300, 800, 200, 800, {8, 1, 1}, 550, 850, 25, 350, 750, 350, 750, 60,
     {3, 1, 3, 2, 2, 1}, {2, 2, 3, 2, 1, 3}, {3, 3, 1, 1, 0, 1}, 450, 950, 15, {2, 3, 4, 0, 0, 0, 0}, 0,
     {0, 3, 1, 3, 1, 0}, 250, 450, 10, 25, 0, 10,
     {{90, MD_PAN, SH_DRIFT, 20, 45, 40, 90, 0}, {60, MD_FREQ, SH_DRIFT, 15, 35, 5, 20, 0},
      {30, MD_LIM, SH_DRIFT, 10, 30, 5, 15, 0}}, 0},
    {"BEATING", {2, 6, 1, 0}, 10, 2, 3, 400, 800, 250, 750, {8, 0, 2}, 650, 900, 20, 350, 700, 350, 700, 20,
     {3, 3, 1, 2, 2, 2}, {4, 4, 2, 1, 0, 1}, {2, 4, 2, 0, 0, 1}, 600, 1000, 10, {2, 2, 4, 0, 0, 0, 0}, 0,
     {0, 4, 2, 3, 0, 0}, 250, 450, 10, 20, 1, 0,
     {{70, MD_FREQ, SH_DRIFT, 5, 20, 1, 4, 0}, {40, MD_LOOP, SH_SINE | SH_DRIFT, 10, 30, 5, 15, 0},
      {20, MD_PAN, SH_SINE, 10, 30, 20, 50, 0}}, 0},
    {"PULSE", {4, 1, 0, 3}, 25, 2, 5, 100, 800, 250, 900, {6, 1, 3}, 550, 900, 30, 400, 850, 350, 750, 40,
     {3, 2, 3, 1, 1, 1}, {3, 3, 2, 1, 1, 2}, {3, 3, 1, 1, 1, 1}, 400, 950, 30, {5, 0, 1, 3, 0, 1, 1}, 15,
     {3, 2, 3, 1, 0, 0}, 150, 350, 15, 30, 0, 0,
     {{100, MD_LOOP, SH_SQR | SH_STEPS | SH_SAWD, 58, 82, 70, 100, 0}, {50, MD_FXMIX, SH_SQR | SH_SAWU, 55, 75, 30, 70, 0},
      {35, MD_FREQ, SH_STEPS, 55, 75, 10, 35, 0}}, 1},
    {"CAVERN", {2, 0, 0, 2}, 100, 2, 4, 300, 900, 150, 700, {7, 1, 2}, 550, 850, 30, 300, 650, 400, 750, 30,
     {2, 2, 1, 3, 3, 3}, {3, 2, 2, 2, 1, 1}, {2, 4, 3, 0, 0, 1}, 450, 950, 20, {6, 1, 2, 0, 0, 0, 0}, 20,
     {0, 1, 0, 3, 4, 3}, 350, 600, 15, 30, 0, 5,
     {{80, MD_FX1, SH_DRIFT | SH_SINE, 10, 35, 10, 40, 0}, {50, MD_LOOP, SH_DRIFT, 15, 35, 8, 25, 40},
      {30, MD_FREQ, SH_DRIFT, 5, 25, 5, 15, 0}}, 0},
    {"VOICES", {4, 2, 0, 1}, 50, 2, 4, 150, 750, 300, 800, {6, 0, 4}, 550, 850, 30, 400, 800, 350, 700, 30,
     {3, 2, 2, 2, 1, 2}, {3, 3, 3, 1, 1, 1}, {3, 4, 1, 0, 0, 1}, 500, 950, 70, {0, 0, 1, 0, 8, 0, 0}, 10,
     {1, 3, 2, 2, 1, 0}, 200, 400, 10, 25, 0, 10,
     {{100, MD_FX1, SH_SINE | SH_TRI | SH_DRIFT | SH_STEPS, 30, 65, 30, 80, 0}, {50, MD_FREQ, SH_DRIFT, 15, 40, 10, 30, 0},
      {30, MD_FX2, SH_DRIFT, 15, 40, 20, 50, 0}}, 0},
    {"BROKEN RADIO", {4, 1, 1, 2}, 30, 2, 5, 150, 750, 350, 850, {2, 1, 6}, 400, 900, 60, 450, 850, 450, 850, 40,
     {2, 2, 3, 2, 1, 1}, {2, 2, 3, 2, 2, 2}, {2, 1, 0, 4, 1, 3}, 150, 500, 40, {1, 0, 0, 4, 2, 3, 1}, 30,
     {3, 1, 2, 0, 0, 0}, 120, 300, 10, 25, 0, 15,
     {{80, MD_FREQ, SH_STEPS | SH_DRIFT, 35, 65, 15, 50, 0}, {60, MD_LOOP, SH_STEPS, 50, 75, 10, 30, 0},
      {40, MD_FX1, SH_SINE | SH_STEPS, 40, 70, 20, 50, 0}}, 0},
    {"SUBTERRANEAN", {5, 2, 1, 1}, 20, 2, 4, 750, 1000, 0, 260, {8, 0, 2}, 600, 900, 80, 0, 380, 700, 1000, 50,
     {1, 1, 1, 1, 4, 4}, {1, 1, 2, 4, 4, 1}, {1, 3, 4, 0, 0, 2}, 450, 950, 15, {4, 2, 2, 0, 0, 0, 0}, 0,
     {0, 1, 0, 4, 4, 2}, 250, 450, 15, 30, 0, 5,
     {{60, MD_LIM, SH_DRIFT, 5, 25, 5, 20, 0}, {40, MD_LOOP, SH_DRIFT, 5, 20, 10, 25, 50},
      {30, MD_FREQ, SH_DRIFT, 5, 20, 5, 15, 0}}, 0},
    {"SCREAM", {4, 2, 1, 1}, 15, 2, 4, 100, 650, 300, 900, {3, 5, 1}, 500, 900, 25, 450, 850, 350, 700, 90,
     {4, 1, 5, 2, 1, 1}, {1, 1, 4, 2, 1, 4}, {3, 2, 1, 1, 0, 1}, 700, 1000, 15, {2, 2, 0, 0, 0, 2, 0}, 10,
     {2, 2, 2, 1, 0, 0}, 100, 300, 25, 45, 0, 10,
     {{80, MD_FREQ, SH_SINE | SH_TRI | SH_SAWU, 45, 70, 20, 60, 0}, {40, MD_GAIN, SH_SINE | SH_DRIFT, 30, 60, 10, 30, 0},
      {30, MD_LOOP, SH_TRI, 35, 60, 10, 25, 0}}, 0},
    {"GLITCH", {4, 1, 1, 2}, 60, 2, 5, 0, 700, 300, 950, {4, 2, 3}, 400, 900, 50, 400, 900, 400, 900, 40,
     {2, 2, 2, 2, 1, 1}, {2, 2, 2, 2, 2, 2}, {3, 2, 1, 2, 1, 1}, 250, 800, 60, {1, 0, 0, 0, 0, 3, 6}, 50,
     {4, 1, 3, 0, 0, 0}, 80, 250, 10, 25, 0, 30,
     {{90, MD_LIM, SH_STEPS, 60, 85, 20, 60, 0}, {60, MD_FX2, SH_STEPS, 55, 80, 20, 60, 0},
      {40, MD_LOOP, SH_STEPS | SH_SQR, 55, 80, 15, 40, 0}}, 0},
    {"TIDES", {2, 0, 0, 6}, 30, 3, 6, 250, 900, 150, 800, {7, 1, 2}, 550, 850, 25, 350, 700, 350, 700, 30,
     {2, 2, 1, 3, 3, 3}, {3, 3, 2, 2, 1, 1}, {2, 4, 3, 0, 0, 1}, 450, 950, 15, {3, 2, 3, 0, 0, 0, 0}, 0,
     {0, 3, 1, 3, 3, 1}, 300, 500, 10, 25, 0, 0,
     {{100, MD_LOOP, SH_SINE | SH_TRI, 12, 30, 50, 90, 50}, {60, MD_PAN, SH_DRIFT, 5, 25, 30, 70, 0},
      {40, MD_FREQ, SH_DRIFT, 5, 20, 5, 20, 0}}, 1},
    {"CHOIR", {3, 1, 0, 3}, 70, 2, 4, 250, 800, 300, 750, {3, 0, 7}, 500, 850, 20, 350, 700, 400, 700, 20,
     {3, 3, 2, 2, 1, 2}, {3, 3, 2, 1, 1, 1}, {2, 5, 2, 0, 0, 0}, 500, 950, 30, {1, 0, 2, 0, 4, 0, 0}, 0,
     {0, 3, 1, 2, 3, 1}, 300, 500, 10, 25, 1, 5,
     {{80, MD_FX1, SH_DRIFT | SH_SINE, 10, 35, 10, 40, 30}, {50, MD_FREQ, SH_DRIFT, 10, 30, 5, 20, 0},
      {40, MD_LOOP, SH_SINE | SH_DRIFT, 8, 25, 8, 25, 50}}, 0},
    {"ENGINE", {4, 3, 1, 1}, 25, 2, 5, 600, 950, 50, 350, {7, 1, 2}, 600, 950, 30, 200, 500, 600, 950, 70,
     {1, 1, 2, 1, 4, 4}, {1, 1, 3, 3, 2, 1}, {1, 2, 4, 1, 0, 3}, 400, 850, 30, {1, 1, 0, 3, 0, 1, 0}, 10,
     {3, 1, 1, 2, 0, 0}, 100, 300, 15, 35, 0, 5,
     {{100, MD_LOOP, SH_SQR | SH_SINE | SH_SAWD, 50, 72, 40, 90, 0}, {50, MD_LIM, SH_SINE | SH_TRI, 40, 65, 5, 20, 0},
      {30, MD_FOLD, SH_SINE, 40, 65, 20, 50, 0}}, 1},
    {"INSECTS", {6, 0, 2, 0}, 15, 3, 6, 0, 300, 700, 1000, {4, 1, 5}, 600, 1000, 40, 600, 1000, 200, 500, 20,
     {3, 3, 1, 2, 1, 1}, {3, 3, 2, 1, 2, 2}, {2, 1, 0, 4, 4, 0}, 300, 800, 30, {1, 2, 0, 2, 0, 2, 3}, 10,
     {3, 1, 2, 0, 0, 0}, 100, 250, 5, 20, 1, 20,
     {{90, MD_FREQ, SH_STEPS | SH_SQR | SH_SAWD, 65, 90, 5, 30, 0}, {70, MD_PAN, SH_STEPS | SH_DRIFT, 40, 75, 30, 90, 0},
      {50, MD_LOOP, SH_SQR | SH_STEPS, 65, 90, 20, 60, 0}}, 0},
    {"ORGAN", {3, 5, 0, 1}, 20, 3, 6, 400, 800, 300, 700, {8, 0, 2}, 650, 900, 10, 400, 700, 400, 700, 15,
     {4, 3, 2, 1, 1, 2}, {4, 4, 2, 0, 1, 1}, {2, 3, 2, 0, 0, 1}, 600, 1000, 20, {1, 0, 3, 3, 0, 0, 0}, 0,
     {0, 4, 2, 2, 1, 0}, 250, 450, 5, 15, 1, 0,
     {{60, MD_LOOP, SH_SINE, 30, 50, 5, 15, 0}, {40, MD_PAN, SH_SINE, 10, 30, 20, 50, 0},
      {30, MD_FREQ, SH_DRIFT, 3, 15, 1, 5, 0}}, 1},
    {"MORSE", {6, 0, 0, 1}, 15, 2, 4, 50, 450, 500, 850, {6, 0, 4}, 650, 950, 30, 500, 900, 300, 600, 15,
     {3, 3, 1, 1, 1, 1}, {3, 3, 2, 1, 2, 1}, {3, 3, 0, 0, 0, 1}, 500, 1000, 25, {3, 0, 0, 1, 0, 1, 0}, 20,
     {3, 1, 3, 0, 0, 0}, 120, 300, 10, 25, 0, 10,
     {{100, MD_LOOP, SH_SQR | SH_STEPS, 62, 85, 50, 85, 0}, {40, MD_FREQ, SH_STEPS, 50, 75, 5, 25, 0},
      {30, MD_PAN, SH_STEPS, 45, 70, 20, 60, 0}}, 1},
    {"FURNACE", {2, 2, 5, 1}, 30, 4, 6, 300, 800, 150, 600, {4, 2, 4}, 500, 900, 40, 300, 700, 500, 900, 90,
     {2, 1, 4, 2, 3, 3}, {1, 1, 3, 4, 1, 3}, {2, 1, 3, 4, 1, 1}, 0, 300, 40, {0, 1, 0, 0, 0, 4, 2}, 30,
     {2, 0, 1, 3, 1, 0}, 100, 300, 20, 40, 0, 20,
     {{80, MD_GAIN, SH_DRIFT | SH_STEPS, 20, 50, 10, 40, 0}, {60, MD_FOLD, SH_DRIFT | SH_TRI, 15, 45, 20, 60, 0},
      {40, MD_OVER, SH_STEPS, 40, 70, 15, 40, 0}}, 0},
    {"AURORA", {3, 1, 1, 3}, 60, 3, 5, 100, 500, 650, 950, {6, 0, 4}, 550, 850, 20, 550, 900, 250, 500, 10,
     {3, 4, 1, 1, 1, 1}, {4, 4, 1, 0, 1, 1}, {3, 3, 0, 0, 0, 0}, 600, 1000, 25, {1, 4, 4, 0, 1, 0, 0}, 0,
     {0, 2, 2, 1, 3, 4}, 350, 600, 5, 20, 1, 5,
     {{80, MD_FREQ, SH_SINE | SH_DRIFT, 8, 30, 5, 20, 30}, {60, MD_PAN, SH_SINE | SH_DRIFT, 10, 35, 40, 90, 0},
      {40, MD_FXMIX, SH_DRIFT, 10, 30, 20, 50, 30}}, 0},
    {"SONAR", {5, 0, 0, 2}, 80, 1, 3, 150, 600, 400, 850, {7, 0, 3}, 750, 1000, 20, 400, 800, 300, 650, 10,
     {3, 3, 2, 1, 1, 1}, {3, 4, 1, 1, 2, 1}, {2, 4, 2, 0, 1, 0}, 600, 1000, 20, {7, 0, 0, 0, 0, 0, 0}, 0,
     {0, 1, 1, 4, 3, 1}, 300, 550, -5, 10, 0, 5,
     {{100, MD_LOOP, SH_SAWD | SH_SQR, 35, 60, 60, 100, 0}, {50, MD_FX1, SH_STEPS, 25, 50, 10, 40, 0},
      {30, MD_FREQ, SH_STEPS, 25, 50, 5, 20, 0}}, 1},
    {"FREE", {1, 1, 1, 1}, 40, 2, 6, 0, 1000, 80, 960, {6, 2, 2}, 400, 1000, 30, 200, 1000, 250, 900, 40,
     {1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1}, {2, 2, 1, 2, 1, 1}, 0, 950, 35, {1, 1, 1, 1, 1, 1, 1}, 15,
     {1, 1, 1, 1, 1, 1}, 150, 600, 5, 30, 0, 25,
     {{70, MD_ANY, SH_ALL, 5, 85, 5, 60, 30}, {50, MD_ANY, SH_ALL, 5, 85, 5, 60, 30},
      {30, MD_ANY, SH_ALL, 5, 85, 5, 60, 30}}, 0},
};
#define NFAM ((int)NELEM(FAM))
static const struct { uint8_t p; int16_t lo, hi; } FAM_FOLD[] = {
    {20, 50, 250}, {5, 30, 120}, {15, 50, 300}, {30, 100, 500}, {50, 200, 800}, {20, 100, 400}, {40, 100, 500},
    {10, 30, 150}, {30, 100, 500}, {15, 50, 250}, {20, 50, 300}, {30, 100, 450}, {25, 50, 350}, {80, 300, 1000},
    {60, 200, 900}, {20, 50, 300},
    {10, 30, 150}, {50, 150, 600}, {20, 50, 250}, {5, 30, 100}, {10, 30, 150}, {80, 300, 1000}, {5, 30, 100},
    {5, 30, 100},
    {30, 50, 700}};
static const uint8_t FAM_FX2[][FX_AUTOLVL - FX_RESON] = {
    {4, 1, 0, 1, 1, 2, 2, 3, 1, 0}, {3, 0, 0, 0, 0, 2, 0, 2, 0, 0}, {1, 1, 0, 0, 0, 1, 1, 1, 1, 0},
    {1, 2, 1, 2, 2, 0, 1, 1, 1, 2}, {1, 4, 1, 2, 3, 0, 1, 1, 2, 2}, {3, 1, 1, 2, 3, 1, 0, 1, 1, 2},
    {1, 3, 2, 1, 1, 1, 2, 2, 2, 0}, {5, 1, 0, 0, 0, 2, 1, 2, 0, 0}, {1, 1, 4, 4, 2, 0, 1, 0, 3, 3},
    {3, 0, 1, 1, 0, 1, 2, 4, 1, 0}, {2, 1, 0, 1, 0, 3, 1, 2, 0, 0}, {1, 3, 1, 2, 3, 0, 1, 1, 2, 2},
    {3, 1, 1, 0, 1, 2, 4, 2, 1, 0}, {1, 4, 1, 1, 2, 1, 2, 0, 2, 1}, {1, 4, 2, 3, 4, 0, 1, 1, 1, 5},
    {2, 0, 3, 2, 0, 1, 1, 3, 3, 0},
    {7, 0, 0, 0, 0, 2, 1, 2, 0, 0}, {0, 4, 2, 1, 1, 0, 3, 0, 4, 0}, {0, 2, 1, 3, 2, 0, 0, 0, 0, 3},
    {2, 0, 0, 0, 0, 4, 4, 1, 0, 0}, {0, 1, 1, 3, 0, 0, 0, 0, 0, 2}, {0, 4, 0, 0, 2, 0, 2, 1, 4, 1},
    {2, 0, 0, 0, 0, 0, 0, 5, 0, 0}, {1, 0, 0, 1, 0, 0, 0, 2, 0, 0},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}};
static const uint8_t FAM_FX3[][FX_N - FX_AUTOLVL] = {
    {2, 0, 0, 0, 0, 3}, {1, 0, 0, 0, 0, 1}, {1, 0, 1, 0, 0, 0}, {0, 2, 1, 1, 2, 0}, {0, 1, 3, 2, 1, 0},
    {0, 2, 2, 1, 2, 0}, {1, 1, 1, 2, 1, 1}, {2, 0, 0, 0, 0, 1}, {0, 4, 1, 0, 3, 0}, {1, 0, 0, 0, 1, 3},
    {1, 2, 0, 1, 1, 1}, {0, 1, 3, 2, 1, 1}, {2, 0, 1, 1, 0, 2}, {1, 0, 3, 1, 0, 0}, {0, 1, 2, 1, 2, 2},
    {3, 1, 0, 0, 1, 3}, {2, 0, 0, 0, 0, 2}, {1, 1, 1, 3, 0, 0}, {0, 2, 1, 4, 1, 0}, {2, 0, 0, 0, 0, 2},
    {0, 3, 1, 0, 3, 0}, {1, 0, 2, 3, 0, 0}, {2, 0, 0, 0, 0, 3}, {0, 3, 0, 0, 2, 1},
    {1, 1, 1, 1, 1, 1}};
typedef char fam_tables_match[NELEM(FAM_FOLD) == NELEM(FAM) && NELEM(FAM_FX2) == NELEM(FAM) && NELEM(FAM_FX3) == NELEM(FAM) ? 1 : -1];

int lil_families(void) { return NFAM; }
const char *lil_family_name(int f) { return f >= 0 && f < NFAM ? FAM[f].name : "?"; }

/* a draw's context (the effects the patch already has, a synced family's motion) */
typedef struct {
    rnd_t r;
    uint32_t slot_used;
    struct { uint8_t on, rate[3], shape[3]; } sync;
} draw_t;
static int32_t pr_in(rnd_t *r, int32_t a, int32_t b) { return b <= a ? a : a + rnd_below(r, b - a + 1); }
static int16_t lvl_of_db10(int32_t db10) { return (int16_t)clampi(db10 + LVL_0DB, 40, LVL_MAX); }
static int16_t snd_of_db10(int32_t db10) { return (int16_t)clampi((db10 + 600) * PMAX / 660, 40, PMAX); }

static void ch_plain(lil_ch_t *p, uint32_t c)
{
    static const int8_t PAN0[NCH] = {-30, 30, -15, 15, -45, 45, -8, 8};
    memset(p, 0, sizeof *p);
    p->src = SRC_PRE;
    p->gain = 250;
    p->noise = 450;
    p->ntype = NZ_PINK;
    p->tube = TB_12AX7;
    p->tmode = TM_LIN;
    p->opamp = OA_TL072;
    p->over = 500;
    p->lim = 400;
    p->ftype = FT_SHELF;
    p->high = 500;
    p->low = 500;
    p->mtype = MT_PEAK;
    p->mgain = 500;
    p->mfreq = 500;
    p->pan = PAN0[c];
    p->mainmix = 1;
}
void lil_plain(lil_patch_t *q)
{
    uint32_t c;
    memset(q, 0, sizeof *q);
    for (c = 0; c < NCH; c++)
        ch_plain(&q->ch[c], c);
    for (c = 0; c < NSLOT; c++) {
        q->slot[c].fx = (int16_t)(c % FX_N);
        q->slot[c].p1 = 500;
        q->slot[c].p2 = 300;
        q->slot[c].pres = 500;
    }
    q->out.ret1 = q->out.ret2 = 800;
    q->out.level = 500;
    q->family = -1;
    q->space = 250;
}

/* the gain round a channel's own loop at its loudest frequency, dB x 10, its LEVEL left out */
static int32_t loop_db10(const lil_ch_t *p)
{
    static const int16_t TUBE_DB10[TB_N] = {95, 68, 136, 70, 40, 23};
    static const int16_t SHAPE_DB10[TM_N - TM_SPIRAL] = {0, 39, 80, 35};
    int32_t g = p->gain * 480 / PMAX + 60;
    if (p->tmode != TM_LIN)
        g += TUBE_DB10[clampi(p->tube, 0, TB_N - 1)];
    if (p->tmode >= TM_SPIRAL && p->tmode < TM_N)
        g += SHAPE_DB10[p->tmode - TM_SPIRAL];
    if (p->mtype == MT_PEAK && p->mgain > 500)
        g += peak_db10(p->mgain) * 8 / 10;
    if (p->ftype == FT_SHELF)
        g += maxi(0, maxi(shelf_db10(p->high), shelf_db10(p->low))) / 2;
    if (p->fold > 0)
        g += p->fold * 240 / PMAX;
    if (p->mtype == MT_BAND)
        g -= 45;
    return g;
}
static void draw_voice(draw_t *d, const family_t *f, lil_ch_t *p, int32_t mf_base)
{
    rnd_t *r = &d->r;
    uint32_t fi = (uint32_t)(f - FAM);
    p->tube = (int16_t)rnd_weighted(r, f->tube, TB_N);
    p->tmode = (int16_t)(rnd_chance(r, f->sat) ? TM_SAT : TM_LIN);
    if (p->tmode == TM_SAT && rnd_chance(r, 35))
        p->tmode = (int16_t)(TM_SPIRAL + rnd_below(r, TM_N - TM_SPIRAL));
    p->opamp = (int16_t)rnd_weighted(r, f->opamp, OA_N);
    p->ntype = (int16_t)rnd_weighted(r, f->noise, NZ_N);
    p->noise = (int16_t)(p->ntype == NZ_GEIGER ? pr_in(r, 250, 650) : pr_in(r, 330, 680));
    p->over = (int16_t)pr_in(r, f->ov_lo, f->ov_hi);
    p->lim = (int16_t)pr_in(r, f->lim_lo, f->lim_hi);
    p->ftype = (int16_t)(rnd_chance(r, f->cut) ? FT_CUT : FT_SHELF);
    p->high = (int16_t)pr_in(r, f->hi_lo, f->hi_hi);
    p->low = (int16_t)pr_in(r, f->lo_lo, f->lo_hi);
    if (p->ftype == FT_CUT) {
        p->high = (int16_t)clampi(p->high + 250, 0, PMAX);
        p->low = (int16_t)clampi(p->low + 250, 0, PMAX);
    }
    p->mtype = (int16_t)rnd_weighted(r, f->mt, MT_N);
    p->mgain = (int16_t)pr_in(r, f->mg_lo, f->mg_hi);
    p->mfreq = (int16_t)(f->cluster ? clampi(mf_base + pr_in(r, -18, 18), 0, PMAX) : pr_in(r, f->mf_lo, f->mf_hi));
    p->pan = (int16_t)pr_in(r, -42, 42);
    p->mute = 0;
    p->mainmix = 1;
    p->send1 = p->send2 = 0;
    p->fold = (int16_t)(rnd_chance(r, FAM_FOLD[fi].p) ? pr_in(r, FAM_FOLD[fi].lo, FAM_FOLD[fi].hi) : 0);
    memset(&p->mod, 0, sizeof p->mod);
}
static void draw_slot(draw_t *d, const family_t *f, lil_slot_t *s, uint32_t in, uint32_t out)
{
    rnd_t *r = &d->r;
    {
        uint8_t w[FX_N];
        uint32_t i, fi = (uint32_t)(f - FAM), any = 0;
        for (i = 0; i < FX_N; i++) {
            uint32_t v = i < FX_RESON ? f->fx[i] : i < FX_AUTOLVL ? FAM_FX2[fi][i - FX_RESON] : FAM_FX3[fi][i - FX_AUTOLVL];
            w[i] = (uint8_t)(v && !(d->slot_used >> i & 1u) ? 3u + v : 0u);
            any |= w[i];
        }
        if (!any)
            for (i = 0; i < FX_N; i++)
                w[i] = 1;
        s->fx = (int16_t)rnd_weighted(r, w, FX_N);
        d->slot_used |= 1u << s->fx;
    }
    s->p1 = (int16_t)(fx_pcount(s->fx, 0) ? rnd_below(r, fx_pcount(s->fx, 0)) : pr_in(r, 100, 900));
    s->p2 = (int16_t)(fx_pcount(s->fx, 1) ? rnd_below(r, s->fx == FX_RESON ? NCHORD : NCH) : pr_in(r, 100, 850));
    if (s->fx == FX_RESON)
        s->p1 = (int16_t)rnd_below(r, 36);
    if (s->fx == FX_DUCK || s->fx == FX_GATE || s->fx == FX_LPG)
        s->p1 = (int16_t)pr_in(r, 500, 1000);
    if (s->fx == FX_GLOPE)
        s->p1 = (int16_t)pr_in(r, 50, 350);
    if (s->fx == FX_FREEZE)
        s->p2 = (int16_t)pr_in(r, 150, 700);
    if (s->fx == FX_AUTOLVL)
        s->p1 = (int16_t)pr_in(r, 450, 900);
    if (s->fx == FX_REED) {
        s->p1 = (int16_t)rnd_below(r, 36);
        s->p2 = (int16_t)pr_in(r, 450, 850);
    }
    if (s->fx == FX_SAG)
        s->p1 = (int16_t)pr_in(r, 3, NSAGW - 1);
    if (s->fx == FX_CYCLES || s->fx == FX_CUTS)
        s->p2 = (int16_t)pr_in(r, 250, 800);
    if (s->fx == FX_CROSS && s->p1 == CR_DEAD)
        s->p2 = (int16_t)pr_in(r, 50, 300);
    s->pres = (int16_t)(in == FI_INS ? pr_in(r, 550, 1000) : PMAX);
    s->lofi = (uint8_t)rnd_chance(r, f->lofi);
    s->bypass = 0;
    s->in = (uint8_t)in;
    s->out = (uint8_t)out;
}
/* SHIFT + SEQ's on the FM-1: a channel's modulation thrown anew (Tonitor's) */
static void mod_random(lil_mod_t *mo, uint32_t seed)
{
    static const uint8_t DW[MD_N] = {6, 4, 14, 8, 5, 5, 12, 6, 5, 9, 5, 5, 6, 5, 4, 3, 3, 8};
    static const uint8_t SW[MSRC_N] = {0, 35, 30, 15, 8, 12};
    rnd_t r;
    lil_mod_t m;
    uint32_t k, n, i;
    memset(&m, 0, sizeof m);
    rnd_seed(&r, seed);
    for (k = 0; k < 2u; k++) {
        lil_lfo_t *f = &m.lfo[k];
        f->shape = (uint8_t)rnd_below(&r, MS_N);
        f->rate = (uint8_t)(k ? rnd_in(&r, 0, 55) : rnd_in(&r, 5, rnd_chance(&r, 25) ? 90 : 70));
        f->mode = (uint8_t)(rnd_chance(&r, 60) ? MM_FREE : rnd_chance(&r, 60) ? MM_ONSET : MM_ONCE);
        f->fade = (uint8_t)(rnd_chance(&r, 60) ? 0 : rnd_in(&r, 10, 60));
    }
    n = 2u + (uint32_t)rnd_below(&r, 3);
    for (k = 0; k < n; k++) {
        lil_mslot_t *s = &m.s[k];
        uint32_t tries, d = 0;
        int32_t mag;
        s->src = (uint8_t)rnd_weighted(&r, SW, MSRC_N);
        for (tries = 0; tries < 6u; tries++) {
            d = rnd_weighted(&r, DW, MD_N);
            if ((d == MD_RATE1 && s->src == MSRC_L1) || (d == MD_RATE2 && s->src == MSRC_L2))
                continue;
            for (i = 0; i < k && m.s[i].dst != d; i++)
                ;
            if (i == k)
                break;
        }
        s->dst = (uint8_t)d;
        mag = d == MD_LEVEL ? rnd_in(&r, 10, 40) : d == MD_PAN ? rnd_in(&r, 20, 70) : rnd_in(&r, 15, 70);
        s->amt = (int8_t)(mag * (rnd_chance(&r, 50) ? 1 : -1));
    }
    *mo = m;
}
static void draw_motion(draw_t *d, const family_t *f, lil_ch_t *p, uint32_t seed)
{
    rnd_t *r = &d->r;
    uint32_t i, used = 0;
    if (rnd_chance(r, f->chaos)) {
        mod_random(&p->mod, seed);
        return;
    }
    for (i = 0; i < 3u && used < 2u; i++) {
        const gesture_t *g = &f->g[i];
        uint32_t k, dst;
        if (!g->p || !rnd_chance(r, g->p))
            continue;
        dst = g->dst;
        if (dst == MD_ANY) {
            static const uint8_t ANYD[] = {MD_GAIN, MD_NOISE, MD_FREQ, MD_MID, MD_HIGH, MD_LOW, MD_LIM, MD_OVER,
                                           MD_LOOP, MD_PAN, MD_FX1, MD_FX2, MD_FXMIX, MD_FOLD};
            dst = ANYD[rnd_below(r, (int32_t)NELEM(ANYD))];
        }
        if (dst == MD_LOOP)
            dst = p->src == SRC_SND1 || p->src == SRC_RET1 ? MD_SEND1 : p->src == SRC_SND2 || p->src == SRC_RET2 ? MD_SEND2 : MD_LEVEL;
        k = used++;
        {
            uint8_t sh[7];
            uint32_t n = 0, b;
            for (b = 0; b < MS_N; b++)
                if (g->shapes >> b & 1u)
                    sh[n++] = (uint8_t)b;
            p->mod.lfo[k].shape = n ? sh[rnd_below(r, (int32_t)n)] : MS_SINE;
        }
        p->mod.lfo[k].rate = (uint8_t)pr_in(r, g->rlo, g->rhi);
        if (d->sync.on) {
            p->mod.lfo[k].rate = d->sync.rate[i];
            p->mod.lfo[k].shape = d->sync.shape[i];
        }
        p->mod.lfo[k].mode = (uint8_t)(rnd_chance(r, 15) && !d->sync.on ? MM_ONSET : MM_FREE);
        p->mod.lfo[k].fade = (uint8_t)(rnd_chance(r, g->fade) ? pr_in(r, 20, 70) : 0);
        p->mod.s[k].src = (uint8_t)(MSRC_L1 + k);
        p->mod.s[k].dst = (uint8_t)dst;
        p->mod.s[k].amt = (int8_t)(pr_in(r, g->alo, g->ahi) * (rnd_chance(r, 50) ? 1 : -1));
    }
    if (used && rnd_chance(r, 12)) {
        p->mod.s[2].src = MSRC_LEVEL;
        p->mod.s[2].dst = (uint8_t)(rnd_chance(r, 50) ? MD_FREQ : MD_LIM);
        p->mod.s[2].amt = (int8_t)(pr_in(r, 8, 30) * (rnd_chance(r, 50) ? 1 : -1));
    }
}
static int16_t sing_at(lil_ch_t *p, int32_t lvl, int32_t margin, int32_t extra)
{
    int32_t need, have;
    p->gain = 0;
    have = loop_db10(p);
    need = -lvl + margin + extra;
    p->gain = (int16_t)clampi((need - have) * PMAX / 480, 0, PMAX);
    have = loop_db10(p);
    if (have > need + 10 || have < need - 10)
        lvl = -have + margin + extra;
    return lvl_of_db10(lvl);
}
static int16_t sing_send(lil_ch_t *p, int32_t snd, int32_t margin, int32_t extra)
{
    int32_t need, have;
    p->gain = 0;
    have = loop_db10(p);
    need = -snd + margin + extra;
    p->gain = (int16_t)clampi((need - have) * PMAX / 480, 0, PMAX);
    have = loop_db10(p);
    if (have > need + 10 || have < need - 10)
        snd = -have + margin + extra;
    return snd_of_db10(snd);
}
static int32_t pw_of_db10(int32_t db10) { return (int32_t)exp2_q16(clampi(db10 + 400, -400, 400) * 2177); }
static void patch_balance(lil_patch_t *q)
{
    int64_t sum = 0;
    int32_t est, c, nsnd1 = 0, nsnd2 = 0;
    for (c = 0; c < NCH; c++) {
        const lil_ch_t *p = &q->ch[c];
        if (p->level && p->mainmix && !p->mute)
            sum += pw_of_db10(lvl_db10(p->level) - 180);
        nsnd1 += p->level && p->send1;
        nsnd2 += p->level && p->send2;
    }
    for (c = 0; c < NSLOT; c++) {
        const lil_slot_t *s = &q->slot[c];
        int32_t n = s->in == FI_SEN1 ? nsnd1 : s->in == FI_SEN2 ? nsnd2 : s->in == FI_PREV ? 1 : 0;
        if (!n || s->out == FO_NON)
            continue;
        sum += (int64_t)pw_of_db10(snd_db10(s->out == FO_RET1 ? q->out.ret1 : q->out.ret2) - 60 + 30 * (n - 1)) * 4;
    }
    if (sum <= 0)
        return;
    if (sum > 0x7FFFFFFF)
        sum = 0x7FFFFFFF;
    est = (int32_t)(((int64_t)(log2_q16((uint32_t)sum) - (16 << 16)) * 1972830) >> 32) - 400;
    q->out.level = (int16_t)clampi((-220 - est + 300) * PMAX / 600, 100, PMAX);
}

int lil_draw(lil_patch_t *q, uint32_t seed, int fam)
{
    draw_t d;
    rnd_t *r = &d.r;
    const family_t *f;
    uint32_t c, n, i, act[NCH], nring = 0, ring[NCH];
    uint8_t rc[NCH];
    int32_t margin, mf_base;
    memset(&d, 0, sizeof d);
    rnd_seed(r, seed);
    lil_plain(q);
    if (fam < 0 || fam >= NFAM)
        fam = rnd_below(r, NFAM);
    f = &FAM[fam];
    mf_base = pr_in(r, f->mf_lo, f->mf_hi);
    for (c = 0; c < NCH; c++)
        draw_voice(&d, f, &q->ch[c], mf_base);
    n = (uint32_t)pr_in(r, f->nlo, f->nhi);      /* the channels heard (Lilliput's for six, scaled to eight) */
    n = (n * NCH + 3u) / 6u;
    if (n > NCH)
        n = NCH;
    for (c = 0; c < NCH; c++)
        act[c] = c;
    for (c = NCH - 1u; c > 0u; c--) {
        uint32_t j = (uint32_t)rnd_below(r, (int32_t)c + 1), t = act[c];
        act[c] = act[j];
        act[j] = t;
    }
    for (i = 0; i < NCH; i++) {
        rc[i] = (uint8_t)rnd_weighted(r, f->topo, RC_N);
        if (rc[i] == RC_RING && i < n)
            ring[nring++] = act[i];
    }
    if (nring == 1u)
        for (i = 0; i < n; i++)
            if (act[i] == ring[0])
                rc[i] = RC_SOLO;
    margin = pr_in(r, f->m_lo, f->m_hi) * 2;
    for (i = 0; i < NCH; i++) {
        uint32_t k = act[i], heard = i < n;
        lil_ch_t *p = &q->ch[k];
        int32_t lv = -pr_in(r, 0, 140);
        switch (rc[i]) {
        case RC_RING:
            if (nring >= 2u && heard) {
                uint32_t j;
                for (j = 0; j < nring && ring[j] != k; j++)
                    ;
                p->src = (int16_t)(SRC_CH1 + ring[(j + nring - 1u) % nring]);
            } else
                p->src = (int16_t)(SRC_CH1 + act[rnd_below(r, (int32_t)(n ? n : 1))]);
            p->level = sing_at(p, lv, margin, 15);
            break;
        case RC_WEB:
            p->src = (int16_t)(p->pan < 0 ? SRC_MIXL : SRC_MIXR);
            p->level = sing_at(p, lv, margin, 30 - (int32_t)n * 10);
            break;
        case RC_SEND: {
            int b = rnd_chance(r, 50);
            p->src = (int16_t)(b ? SRC_SND2 : SRC_SND1);
            if (b)
                p->send2 = sing_send(p, -pr_in(r, 20, 120), margin, 0);
            else
                p->send1 = sing_send(p, -pr_in(r, 20, 120), margin, 0);
            p->level = lvl_of_db10(-pr_in(r, 0, 120));
            break;
        }
        default:
            if (heard && rnd_chance(r, f->ins)) {
                draw_slot(&d, f, &q->slot[k], FI_INS, FO_NON);
                p->src = (int16_t)(rnd_chance(r, 70) ? SRC_POST : SRC_PRE);
            } else
                p->src = SRC_PRE;
            p->level = sing_at(p, lv, margin, 0);
            break;
        }
        if (!heard)
            p->level = 0;
    }
    if (rnd_chance(r, f->ret)) {               /* loops through the rack */
        uint32_t s1 = SLOT_OUT, s2 = SLOT_OUT;
        for (i = NCH; i-- > 0u;)
            if (q->slot[act[i]].in == FI_NON) {
                s1 = act[i];
                break;
            }
        if (s1 == SLOT_OUT)
            s1 = act[NCH - 1u];
        draw_slot(&d, f, &q->slot[s1], FI_SEN1, FO_RET1);
        if ((q->slot[s1].fx == FX_BITCRUSH && rnd_chance(r, 50)) || q->slot[s1].fx == FX_XMOD ||
            q->slot[s1].fx == FX_DUCK || q->slot[s1].fx == FX_GATE || q->slot[s1].fx == FX_LPG)
            q->slot[s1].fx = FX_DELAY;
        if (s1 + 1u < NCH && q->slot[s1 + 1u].in == FI_NON && rnd_chance(r, 40)) {
            s2 = s1 + 1u;
            draw_slot(&d, f, &q->slot[s2], FI_PREV, FO_RET2);
        } else if (rnd_chance(r, 40)) {
            for (i = 0; i < NCH; i++)
                if (act[i] != s1 && q->slot[act[i]].in == FI_NON) {
                    s2 = act[i];
                    draw_slot(&d, f, &q->slot[s2], FI_SEN2, FO_RET2);
                    break;
                }
        }
        for (i = 0; i < NCH; i++) {
            uint32_t k = act[i];
            lil_ch_t *p = &q->ch[k];
            if (!rnd_chance(r, f->ret == 100 ? 75 : 45))
                continue;
            p->src = (int16_t)(s2 != SLOT_OUT && rnd_chance(r, 40) ? SRC_RET2 : SRC_RET1);
            p->send1 = sing_send(p, -pr_in(r, 20, 100), margin, 30);
            if (s2 != SLOT_OUT && q->slot[s2].in == FI_SEN2)
                p->send2 = (int16_t)clampi(p->send1 - 30, 40, PMAX);
            p->level = i < n ? lvl_of_db10(-pr_in(r, 0, 120)) : 0;
        }
        q->out.ret1 = (int16_t)pr_in(r, 420, 640);
        q->out.ret2 = (int16_t)pr_in(r, 420, 640);
    }
    d.sync.on = f->sync;
    for (i = 0; i < 3u; i++) {
        uint32_t b, ns = 0;
        uint8_t sh[7];
        d.sync.rate[i] = (uint8_t)pr_in(r, f->g[i].rlo, f->g[i].rhi);
        for (b = 0; b < MS_N; b++)
            if (f->g[i].shapes >> b & 1u)
                sh[ns++] = (uint8_t)b;
        d.sync.shape[i] = ns ? sh[rnd_below(r, (int32_t)ns)] : MS_SINE;
    }
    {   /* every patch features its effects: 2 or 3 heard */
        uint32_t want = 2u + (uint32_t)rnd_chance(r, 50), have = 0, tries;
        for (i = 0; i < NCH; i++)
            have += q->slot[i].in == FI_INS && q->ch[i].level > 0;
        for (i = 0; i < NCH; i++)
            have += q->slot[i].in != FI_NON && q->slot[i].in != FI_INS && q->slot[i].out != FO_NON;
        for (tries = 0; have < want && tries < 12u; tries++) {
            uint32_t k = act[rnd_below(r, (int32_t)NCH)];
            lil_ch_t *p = &q->ch[k];
            if (!p->level || q->slot[k].in != FI_NON)
                continue;
            draw_slot(&d, f, &q->slot[k], FI_INS, FO_NON);
            if (p->src == SRC_PRE && rnd_chance(r, 60))
                p->src = SRC_POST;
            have++;
        }
    }
    for (i = 0; i < NSLOT; i++) {              /* a keyed effect's other signal: a channel that sings by itself */
        lil_slot_t *sl = &q->slot[i];
        uint32_t cc, best = NCH;
        if (sl->in == FI_NON || (sl->fx != FX_XMOD && sl->fx != FX_GATE && sl->fx != FX_DUCK && sl->fx != FX_LPG))
            continue;
        for (cc = 0; cc < NCH; cc++) {
            const lil_ch_t *p = &q->ch[cc];
            if (cc == i || !p->level || (p->src != SRC_PRE && p->src != SRC_POST && p->src != SRC_MIXL && p->src != SRC_MIXR))
                continue;
            if (best == NCH || rnd_chance(r, 50))
                best = cc;
        }
        if (best < NCH)
            sl->p2 = (int16_t)best;
        else if (sl->fx != FX_DUCK)
            sl->fx = FX_DIFFUSE;
    }
    for (i = 0; i < NCH; i++)
        draw_motion(&d, f, &q->ch[act[i]], seed * 2654435761u + i * 40503u);
    q->space = (int16_t)pr_in(r, f->sp_lo, f->sp_hi);
    if (rnd_chance(r, 50)) {                   /* about half the time the output's own insert (never a keyed one, nor REED) */
        uint32_t keyed = 1u << FX_DUCK | 1u << FX_GATE | 1u << FX_LPG | 1u << FX_XMOD | 1u << FX_REED,
                 had = d.slot_used & keyed;
        d.slot_used |= keyed;
        draw_slot(&d, f, &q->slot[SLOT_OUT], FI_INS, FO_NON);
        if (keyed >> q->slot[SLOT_OUT].fx & 1u)
            q->slot[SLOT_OUT].fx = FX_DELAY;
        d.slot_used = (d.slot_used & ~keyed) | had;
        q->slot[SLOT_OUT].pres = (int16_t)pr_in(r, 200, 600);
    }
    patch_balance(q);
    q->family = (int16_t)fam;
    return fam;
}

void lil_draw_channel(lil_patch_t *q, int ci, uint32_t seed)
{
    draw_t d;
    rnd_t *r = &d.r;
    const family_t *f;
    uint32_t c = (uint32_t)clampi(ci, 0, NCH - 1);
    lil_ch_t *p = &q->ch[c];
    uint8_t mute = p->mute;
    int32_t margin, lv, src, k;
    int ret1 = 0, ret2 = 0;
    memset(&d, 0, sizeof d);
    rnd_seed(r, seed);
    f = &FAM[rnd_below(r, NFAM)];
    draw_voice(&d, f, p, pr_in(r, f->mf_lo, f->mf_hi));
    p->noise = (int16_t)pr_in(r, 250, 750);
    p->pan = (int16_t)pr_in(r, -PAN_MAX, PAN_MAX);
    p->mainmix = (uint8_t)!rnd_chance(r, 10);
    for (k = 0; k < NSLOT; k++) {
        if (k == (int32_t)c)
            continue;
        ret1 |= q->slot[k].out == FO_RET1 && q->slot[k].in != FI_NON;
        ret2 |= q->slot[k].out == FO_RET2 && q->slot[k].in != FI_NON;
    }
    do                                         /* its input: anything but itself, a return only if it is fed */
        src = rnd_below(r, SRC_N);
    while (src == SRC_CH1 + (int32_t)c || src == SRC_NONE || (src == SRC_RET1 && !ret1) || (src == SRC_RET2 && !ret2));
    p->src = (int16_t)src;
    margin = pr_in(r, 10, 70);
    {   /* (the effects the rest of the patch has: none twice) */
        for (k = 0; k < NSLOT; k++)
            if (k != (int32_t)c && q->slot[k].in != FI_NON)
                d.slot_used |= 1u << clampi(q->slot[k].fx, 0, FX_N - 1);
    }
    if (rnd_chance(r, 45))
        draw_slot(&d, f, &q->slot[c], FI_INS, rnd_chance(r, 25) ? (uint32_t)(FO_RET1 + rnd_below(r, 2)) : FO_NON);
    else if (q->slot[c].in == FI_INS)
        q->slot[c].in = FI_NON;
    lv = -pr_in(r, 0, 160);
    switch (src) {
    case SRC_SND1: case SRC_RET1:
        p->send1 = sing_send(p, -pr_in(r, 20, 120), margin, src == SRC_RET1 ? 30 : 0);
        p->send2 = (int16_t)(rnd_chance(r, 30) ? pr_in(r, 200, 700) : 0);
        p->level = lvl_of_db10(lv);
        break;
    case SRC_SND2: case SRC_RET2:
        p->send2 = sing_send(p, -pr_in(r, 20, 120), margin, src == SRC_RET2 ? 30 : 0);
        p->send1 = (int16_t)(rnd_chance(r, 30) ? pr_in(r, 200, 700) : 0);
        p->level = lvl_of_db10(lv);
        break;
    default:
        p->send1 = (int16_t)(rnd_chance(r, 30) ? pr_in(r, 200, 700) : 0);
        p->send2 = (int16_t)(rnd_chance(r, 30) ? pr_in(r, 200, 700) : 0);
        p->level = sing_at(p, lv, margin, src == SRC_MIXL || src == SRC_MIXR ? 30 : src >= SRC_CH1 ? 15 : 0);
        break;
    }
    d.sync.on = 0;
    if (rnd_chance(r, 50))
        draw_motion(&d, f, p, seed ^ 0xA5A5u);
    else
        mod_random(&p->mod, seed ^ 0x5A5Au);
    p->mute = mute;
}

void lil_vary(lil_patch_t *q, uint32_t seed, int amount)
{
    rnd_t r;
    lil_patch_t n;
    uint32_t c, k, order[NCH], redraw;
    const int32_t a = clampi(amount, 0, 1000);
    rnd_seed(&r, seed ^ 0x51ed27u);
    lil_draw(&n, rnd_next(&r) | 1u, q->family);   /* the same recipe drawn anew */
    if (rnd_below(&r, 1000000) < a * a) {          /* sharp: a whole new patch of the recipe, now and then */
        *q = n;
        return;
    }
    /* some channels drawn anew in the recipe's manner (the more, the sharper), the others' tone nudged towards
       the new draw (their loops, and so where they sing, kept) */
    for (c = 0; c < NCH; c++)
        order[c] = c;
    for (c = NCH - 1u; c > 0u; c--) {
        uint32_t j = (uint32_t)rnd_below(&r, (int32_t)c + 1), t = order[c];
        order[c] = order[j];
        order[j] = t;
    }
    redraw = 1u + (uint32_t)((a * (int32_t)(NCH - 1u) + 500) / 1000);
    for (k = 0; k < NCH; k++) {
        const uint32_t ch = order[k];
        lil_ch_t *p = &q->ch[ch];
        const lil_ch_t *w = &n.ch[ch];
        if (k < redraw) { lil_draw_channel(q, (int)ch, rnd_next(&r) | 1u); continue; }
        p->pan = (int16_t)(p->pan + (w->pan - p->pan) * a / 1000);
        if (p->ftype == w->ftype) {
            p->high = (int16_t)(p->high + (w->high - p->high) * a / 2000);
            p->low = (int16_t)(p->low + (w->low - p->low) * a / 2000);
        }
        if (p->mtype == w->mtype) p->mfreq = (int16_t)(p->mfreq + (w->mfreq - p->mfreq) * a / 2000);
    }
    q->space = (int16_t)(q->space + (n.space - q->space) * a / 1000);
    lil_check(q);
}

void lil_check(lil_patch_t *q)
{
    uint32_t c, k;
    for (c = 0; c < NCH; c++) {
        lil_ch_t *p = &q->ch[c];
        p->src = (int16_t)clampi(p->src, 0, SRC_N - 1);
        p->gain = (int16_t)clampi(p->gain, 0, PMAX);
        p->noise = (int16_t)clampi(p->noise, 0, PMAX);
        p->ntype = (int16_t)clampi(p->ntype, 0, NZ_N - 1);
        p->tube = (int16_t)clampi(p->tube, 0, TB_N - 1);
        p->tmode = (int16_t)clampi(p->tmode, 0, TM_N - 1);
        p->opamp = (int16_t)clampi(p->opamp, 0, OA_N - 1);
        p->fold = (int16_t)clampi(p->fold, 0, PMAX);
        p->over = (int16_t)clampi(p->over, 0, PMAX);
        p->lim = (int16_t)clampi(p->lim, 0, PMAX);
        p->ftype = (int16_t)clampi(p->ftype, 0, FT_N - 1);
        p->high = (int16_t)clampi(p->high, 0, PMAX);
        p->low = (int16_t)clampi(p->low, 0, PMAX);
        p->mtype = (int16_t)clampi(p->mtype, 0, MT_N - 1);
        p->mgain = (int16_t)clampi(p->mgain, 0, PMAX);
        p->mfreq = (int16_t)clampi(p->mfreq, 0, PMAX);
        p->level = (int16_t)clampi(p->level, 0, LVL_MAX);
        p->pan = (int16_t)clampi(p->pan, -PAN_MAX, PAN_MAX);
        p->send1 = (int16_t)clampi(p->send1, 0, PMAX);
        p->send2 = (int16_t)clampi(p->send2, 0, PMAX);
        p->mute = p->mute != 0;
        p->mainmix = p->mainmix != 0;
        for (k = 0; k < 2u; k++)
            if (p->mod.lfo[k].shape >= MS_N || p->mod.lfo[k].rate > 100u || p->mod.lfo[k].mode >= MM_N || p->mod.lfo[k].fade > 100u)
                memset(&p->mod.lfo[k], 0, sizeof p->mod.lfo[k]);
        for (k = 0; k < NMSLOT; k++)
            if (p->mod.s[k].src >= MSRC_N || p->mod.s[k].dst >= MD_N || p->mod.s[k].amt < -100 || p->mod.s[k].amt > 100)
                memset(&p->mod.s[k], 0, sizeof p->mod.s[k]);
    }
    for (c = 0; c < NSLOT; c++) {
        lil_slot_t *s = &q->slot[c];
        s->fx = (int16_t)clampi(s->fx, 0, FX_N - 1);
        s->p1 = (int16_t)clampi(s->p1, 0, PMAX);
        s->p2 = (int16_t)clampi(s->p2, 0, PMAX);
        s->pres = (int16_t)clampi(s->pres, 0, PMAX);
        s->lofi = s->lofi != 0;
        s->bypass = s->bypass != 0;
        s->in = (uint8_t)clampi(s->in, 0, FI_N - 1);
        s->out = (uint8_t)clampi(s->out, 0, FO_N - 1);
    }
    q->out.ret1 = (int16_t)clampi(q->out.ret1, 0, PMAX);
    q->out.ret2 = (int16_t)clampi(q->out.ret2, 0, PMAX);
    q->out.level = (int16_t)clampi(q->out.level, 0, PMAX);
    q->family = (int16_t)clampi(q->family, -1, NFAM - 1);
    q->space = (int16_t)clampi(q->space, 0, PMAX);
}
