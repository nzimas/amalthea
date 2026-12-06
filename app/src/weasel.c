/* SPDX-License-Identifier: GPL-3.0-only
 * WEASEL (weasel.h): the West Coast voice for acousmatic work. Written for the Brick from nothing: its own sine
 * table, its own exponentials and square roots, no <math.h>, no library. Floating point, a sample at a time. */
#include "weasel.h"
#include <stdio.h>
#include <string.h>

#define FS ((float)WSL_RATE)
#define TAPE_N (8 * WSL_RATE)       /* SELF: eight seconds of the voice, as it plays */
#define COMB_N 2048                 /* the resonator's lines (down to ~22 Hz) */
#define AP_N 400                    /* the smear's allpasses */
#define DOP_N 256                   /* the orbit's Doppler lines */
#define TAB 2048
#define PI2 6.28318530717958647692

/* ============================================================ numbers ======================================== */
static float SIN[TAB + 1];
static float GT[1025];              /* the gates' filter: tan(pi f / fs) along the vactrol's light */
static volatile int ready;

static double dsin(double x)        /* (tables only) */
{
    double k = (double)(long)(x / PI2), x2, t, s;
    int i;
    x -= k * PI2;
    if (x > PI2 / 2) x -= PI2;
    if (x < -PI2 / 2) x += PI2;
    x2 = x * x; t = x; s = x;
    for (i = 1; i < 12; i++) { t *= -x2 / (double)((2 * i) * (2 * i + 1)); s += t; }
    return s;
}
static void tables(void)
{
    int i;
    if (ready) return;
    for (i = 0; i <= TAB; i++) SIN[i] = (float)dsin(PI2 * i / TAB);
    for (i = 0; i <= 1024; i++) {
        double hz = 20.0, w, e = 10.0 * i / 1024.0, f = e - (double)(int)e;
        /* 20 * 2^e Hz, at most 0.45 fs */
        double p2 = 1.0 + f * (0.6931472 + f * (0.2402265 + f * (0.0555041 + f * (0.0096181 + f * 0.0013334))));
        hz *= (double)(1 << (int)e) * p2;
        if (hz > 0.45 * WSL_RATE) hz = 0.45 * WSL_RATE;
        w = PI2 / 2 * hz / WSL_RATE;
        GT[i] = (float)(dsin(w) / dsin(w + PI2 / 4));
    }
    ready = 1;
}
static inline float fab(float x) { return x < 0 ? -x : x; }
static inline float clampf(float x, float lo, float hi) { return x < lo ? lo : x > hi ? hi : x; }
static inline int clampi(int x, int lo, int hi) { return x < lo ? lo : x > hi ? hi : x; }
static inline int ifloor(float x) { int i = (int)x; return (float)i > x ? i - 1 : i; }
static inline float wrap1(float x) { return x - (float)ifloor(x); }
static inline float tsin(float ph)  /* sin(2 pi ph) */
{
    float x = wrap1(ph) * TAB, f;
    int i = (int)x;
    if (i >= TAB) i = TAB - 1;
    f = x - (float)i;
    return SIN[i] + f * (SIN[i + 1] - SIN[i]);
}
static inline float px2(float x)    /* 2^x */
{
    union { float f; int32_t i; } u;
    int i;
    float f;
    x = clampf(x, -60.f, 60.f);
    i = ifloor(x);
    f = x - (float)i;
    u.f = 1.f + f * (0.6931472f + f * (0.2402265f + f * (0.0555041f + f * (0.0096181f + f * 0.0013334f))));
    u.i += i << 23;
    return u.f;
}
static inline float fsqrt(float x)
{
    union { float f; int32_t i; } u;
    if (x <= 0) return 0;
    u.f = x;
    u.i = 0x1fbd1df5 + (u.i >> 1);
    u.f = .5f * (u.f + x / u.f);
    u.f = .5f * (u.f + x / u.f);
    return .5f * (u.f + x / u.f);
}
static inline float hz_of(float note) { return 440.f * px2((note - 69.f) * (1.f / 12.f)); }
static inline float tcoef(float sec) { return 1.f - px2(-1.442695f / (sec * FS)); }   /* a one-pole's step */
static inline float sat(float x)    /* a soft ceiling at 1 */
{
    if (x > 3.f) return 1.f;
    if (x < -3.f) return -1.f;
    return x * (27.f + x * x) / (27.f + 9.f * x * x);
}
static inline float blep(float t, float dt)
{
    if (t < dt) { t /= dt; return t + t - t * t - 1.f; }
    if (t > 1.f - dt) { t = (t - 1.f) / dt; return t * t + t + t + 1.f; }
    return 0.f;
}

typedef struct { uint32_t s; } rnd_t;
static uint32_t rnd_next(rnd_t *r)
{
    uint32_t x = r->s;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    return r->s = x ? x : 0x6d2b79f5u;
}
static void rnd_seed(rnd_t *r, uint32_t seed)
{
    int i;
    r->s = (seed * 0x9e3779b9u) ^ 0x85ebca6bu;
    if (!r->s) r->s = 1;
    for (i = 0; i < 4; i++) rnd_next(r);
}
static float rnd_unit(rnd_t *r) { return (float)(rnd_next(r) >> 8) * (1.f / 16777216.f); }
static int rnd_in(rnd_t *r, int lo, int hi)
{
    if (hi < lo) { int t = lo; lo = hi; hi = t; }
    return lo + (int)(rnd_next(r) % (uint32_t)(hi - lo + 1));
}

/* ============================================================ the parameters ================================= */
typedef struct { const char *name; uint8_t module, steps, centred; int16_t def; const char *const *choice; } meta_t;
static const char *const C_FOLDER[] = {"SOFT", "HARD", "BUCHLA"};
static const char *const C_MRANGE[] = {"LOW", "HIGH", "FREE"};
static const char *const C_WAVE[] = {"SINE", "TRIANGLE", "SAW", "SQUARE"};
static const char *const C_GMODE[] = {"LOW PASS", "VCA", "BOTH"};
static const char *const C_G2IN[] = {"MODULATOR", "NOISE", "REELS", "PRINCIPAL", "RING"};
static const char *const C_TAPE[] = {"SAMPLE", "SELF"};
static const char *const C_CYCLE[] = {"ONCE", "CYCLE"};
static const char *const C_TRIG[] = {"PULSE", "PULSE / 2", "PULSE / 4", "CHANCE", "NONE"};
static const char *const C_CLOCK[] = {"PULSE", "FREE"};
static const char *const C_LEVELS[] = {"ANY", "2 LEVELS", "3 LEVELS", "5 LEVELS", "8 LEVELS"};
static const char *const C_RANGE[] = {"2 ST", "1 OCTAVE", "2 OCTAVES", "3 OCTAVES"};
static const char *const C_QUANT[] = {"FREE", "IN KEY"};
static const char *const C_CHORD[] = {"UNISON", "FIFTH", "OCTAVES", "BELL"};
static const char *const C_RATIO[WSL_RATIOS] = {"1:4", "1:2", "1:1", "3:2", "2:1", "5:2", "3:1", "4:1", "5:1", "ROOT 2", "E", "PI"};
static const float RATIO[WSL_RATIOS] = {.25f, .5f, 1.f, 1.5f, 2.f, 2.5f, 3.f, 4.f, 5.f, 1.4142136f, 2.7182818f, 3.1415927f};
static const int RANGE_ST[4] = {2, 12, 24, 36};
static const int LEVELS[5] = {0, 2, 3, 5, 8};

#define M_(n, m, s, c, d, ch) {n, m, s, c, d, ch}
static const meta_t META[WSL_NPARAM] = {
    M_("PITCH", WSL_PRINCIPAL, 49, 1, 24, 0), M_("FINE", WSL_PRINCIPAL, 0, 1, 500, 0),
    M_("WAVE", WSL_PRINCIPAL, 0, 0, 0, 0), M_("TIMBRE", WSL_PRINCIPAL, 0, 0, 200, 0),
    M_("SYMMETRY", WSL_PRINCIPAL, 0, 1, 500, 0), M_("FOLDER", WSL_PRINCIPAL, WF_N, 0, WF_BUCHLA, C_FOLDER),
    M_("FM", WSL_PRINCIPAL, 0, 0, 0, 0), M_("RING", WSL_PRINCIPAL, 0, 0, 0, 0),
    M_("GLIDE", WSL_PRINCIPAL, 0, 0, 0, 0), M_("LEVEL", WSL_PRINCIPAL, 0, 0, 800, 0),

    M_("RANGE", WSL_MODULATOR, WR_N, 0, WR_LOW, C_MRANGE), M_("RATE", WSL_MODULATOR, 0, 0, 300, 0),
    M_("RATIO", WSL_MODULATOR, WSL_RATIOS, 0, 2, C_RATIO), M_("DETUNE", WSL_MODULATOR, 0, 1, 500, 0),
    M_("WAVE", WSL_MODULATOR, WW_N, 0, WW_SINE, C_WAVE), M_("LEVEL", WSL_MODULATOR, 0, 0, 0, 0),
    M_("NOISE", WSL_MODULATOR, 0, 0, 300, 0), M_("BREATH", WSL_MODULATOR, 0, 0, 0, 0),

    M_("MODE 1", WSL_GATES, WG_N, 0, WG_BOTH, C_GMODE), M_("OPEN 1", WSL_GATES, 0, 0, 0, 0),
    M_("RESPONSE 1", WSL_GATES, 0, 0, 400, 0), M_("COLOUR 1", WSL_GATES, 0, 0, 300, 0),
    M_("MODE 2", WSL_GATES, WG_N, 0, WG_BOTH, C_GMODE), M_("OPEN 2", WSL_GATES, 0, 0, 0, 0),
    M_("RESPONSE 2", WSL_GATES, 0, 0, 400, 0), M_("COLOUR 2", WSL_GATES, 0, 0, 300, 0),
    M_("INPUT 2", WSL_GATES, WI_N, 0, WI_NOISE, C_G2IN), M_("BALANCE", WSL_GATES, 0, 1, 0, 0),

    M_("TAPE", WSL_REELS, WT_N, 0, WT_SELF, C_TAPE), M_("SPEED", WSL_REELS, 0, 1, 750, 0),
    M_("POSITION", WSL_REELS, 0, 0, 0, 0), M_("SPLICE", WSL_REELS, 0, 0, 500, 0),
    M_("SCATTER", WSL_REELS, 0, 0, 0, 0), M_("HEADS", WSL_REELS, WSL_HEADS, 0, 0, 0),
    M_("SPREAD", WSL_REELS, 0, 0, 0, 0), M_("RECORD", WSL_REELS, 0, 0, 0, 0),
    M_("LEVEL", WSL_REELS, 0, 0, 0, 0),

    M_("ATTACK 1", WSL_ENVELOPES, 0, 0, 50, 0), M_("DECAY 1", WSL_ENVELOPES, 0, 0, 450, 0),
    M_("CURVE 1", WSL_ENVELOPES, 0, 1, 500, 0), M_("CYCLE 1", WSL_ENVELOPES, 2, 0, 0, C_CYCLE),
    M_("FIRE 1", WSL_ENVELOPES, WE_N, 0, WE_PULSE, C_TRIG),
    M_("ATTACK 2", WSL_ENVELOPES, 0, 0, 300, 0), M_("DECAY 2", WSL_ENVELOPES, 0, 0, 600, 0),
    M_("CURVE 2", WSL_ENVELOPES, 0, 1, 500, 0), M_("CYCLE 2", WSL_ENVELOPES, 2, 0, 0, C_CYCLE),
    M_("FIRE 2", WSL_ENVELOPES, WE_N, 0, WE_HALF, C_TRIG),

    M_("CLOCK", WSL_RANDOM, WU_N, 0, WU_PULSE, C_CLOCK), M_("RATE", WSL_RANDOM, 0, 0, 400, 0),
    M_("SLEW", WSL_RANDOM, 0, 0, 300, 0), M_("SPREAD", WSL_RANDOM, 0, 0, 600, 0),
    M_("BIAS", WSL_RANDOM, 0, 1, 500, 0), M_("LEVELS", WSL_RANDOM, 5, 0, 0, C_LEVELS),
    M_("REPEAT", WSL_RANDOM, 0, 0, 0, 0), M_("MEMORY", WSL_RANDOM, 15, 0, 6, 0),
    M_("CHANCE", WSL_RANDOM, 0, 0, 500, 0),

    M_("RATE", WSL_SEQUENCER, 0, 0, 450, 0), M_("STEPS", WSL_SEQUENCER, WSL_STEPS, 0, WSL_STEPS - 1, 0),
    M_("STEP 1", WSL_SEQUENCER, 0, 0, 500, 0), M_("STEP 2", WSL_SEQUENCER, 0, 0, 500, 0),
    M_("STEP 3", WSL_SEQUENCER, 0, 0, 500, 0), M_("STEP 4", WSL_SEQUENCER, 0, 0, 500, 0),
    M_("STEP 5", WSL_SEQUENCER, 0, 0, 500, 0), M_("RANGE", WSL_SEQUENCER, 4, 0, 1, C_RANGE),
    M_("NOTES", WSL_SEQUENCER, WQ_N, 0, WQ_KEY, C_QUANT), M_("JITTER", WSL_SEQUENCER, 0, 0, 0, 0),

    M_("RESONATE", WSL_SPACE, 0, 0, 0, 0), M_("TUNE", WSL_SPACE, 49, 1, 24, 0),
    M_("RING", WSL_SPACE, 0, 0, 500, 0), M_("CHORD", WSL_SPACE, WC_N, 0, WC_FIFTH, C_CHORD),
    M_("SMEAR", WSL_SPACE, 0, 0, 200, 0), M_("ORBIT", WSL_SPACE, 0, 0, 300, 0),
    M_("DEPTH", WSL_SPACE, 0, 0, 200, 0), M_("LEVEL", WSL_SPACE, 0, 0, 700, 0),
};
static const char *const MODNAME[WSL_MODULES] = {"PRINCIPAL", "MODULATOR", "GATES", "REELS", "ENVELOPES", "RANDOM", "SEQUENCER", "SPACE"};
static const char *const SRCNAME[WSL_NSRC] = {"MODULATOR", "ENV 1", "ENV 2", "SMOOTH", "STEPPED", "SEQUENCE", "PULSE", "NOISE", "FOLLOW", "PRINCIPAL"};
static const char *const DSTNAME[WSL_NDST] = {"PITCH", "FM", "TIMBRE", "SYMMETRY", "MOD RATE", "GATE 1", "GATE 2", "SPEED", "POSITION", "SPLICE", "SMEAR", "PULSE RATE"};
static const uint8_t SRCMOD[WSL_NSRC] = {WSL_MODULATOR, WSL_ENVELOPES, WSL_ENVELOPES, WSL_RANDOM, WSL_RANDOM, WSL_SEQUENCER, WSL_SEQUENCER, WSL_MODULATOR, WSL_REELS, WSL_PRINCIPAL};
static const uint8_t DSTMOD[WSL_NDST] = {WSL_PRINCIPAL, WSL_PRINCIPAL, WSL_PRINCIPAL, WSL_PRINCIPAL, WSL_MODULATOR, WSL_GATES, WSL_GATES, WSL_REELS, WSL_REELS, WSL_REELS, WSL_SPACE, WSL_SEQUENCER};
static const uint8_t MACRO[WSL_MACROS] = {WD_TIMBRE, WD_FM, WD_SYMMETRY, WD_MODRATE, WD_GATE1, WD_GATE2, WD_SPEED, WD_POSITION, WD_SMEAR};

const char *wsl_module_name(int m) { return m >= 0 && m < WSL_MODULES ? MODNAME[m] : ""; }
int wsl_module_params(int m, int *list)
{
    int p, n = 0;
    for (p = 0; p < WSL_NPARAM; p++) if (META[p].module == m) list[n++] = p;
    return n;
}
int wsl_param_module(int p) { return p >= 0 && p < WSL_NPARAM ? META[p].module : 0; }
const char *wsl_param_name(int p) { return p >= 0 && p < WSL_NPARAM ? META[p].name : ""; }
int wsl_param_steps(int p) { return p >= 0 && p < WSL_NPARAM ? META[p].steps : 0; }
int wsl_param_centred(int p) { return p >= 0 && p < WSL_NPARAM ? META[p].centred : 0; }
int wsl_param_max(int p) { return META[p].steps ? META[p].steps - 1 : WSL_PMAX; }
const char *wsl_src_name(int s) { return s >= 0 && s < WSL_NSRC ? SRCNAME[s] : ""; }
const char *wsl_dst_name(int d) { return d >= 0 && d < WSL_NDST ? DSTNAME[d] : ""; }
int wsl_src_module(int s) { return s >= 0 && s < WSL_NSRC ? SRCMOD[s] : 0; }
int wsl_dst_module(int d) { return d >= 0 && d < WSL_NDST ? DSTMOD[d] : 0; }
int wsl_macro_dst(int m) { return m >= 0 && m < WSL_MACROS ? MACRO[m] : 0; }
const char *wsl_macro_name(int m) { return wsl_dst_name(wsl_macro_dst(m)); }

/* the units */
static float u_glide(int v) { return .002f * px2(v * 11.f / WSL_PMAX); }               /* 2 ms .. 4 s */
static float u_lfo(int v) { return .02f * px2(v * 10.5f / WSL_PMAX); }                 /* 0.02 .. 29 Hz */
static float u_free(int v) { return 20.f * px2(v * 7.f / WSL_PMAX); }                  /* 20 .. 2560 Hz */
static float u_rise(int v) { return .002f * px2(v * 4.f / WSL_PMAX); }                 /* the vactrol: 2 .. 32 ms */
static float u_fall(int v) { return .03f * px2(v * 5.6f / WSL_PMAX); }                 /* 30 ms .. 1.5 s */
static float u_speed(int v) { return (v - 500) / 250.f; }                              /* -2 .. 2 */
static float u_splice(float v) { return .02f * px2(v * 8.6f); }                        /* 20 ms .. 7.8 s */
static float u_attack(int v) { return .001f * px2(v * 13.f / WSL_PMAX); }              /* 1 ms .. 8 s */
static float u_decay(int v) { return .005f * px2(v * 12.f / WSL_PMAX); }               /* 5 ms .. 20 s */
static float u_urate(int v) { return .05f * px2(v * 9.6f / WSL_PMAX); }                /* 0.05 .. 39 Hz */
static float u_slew(int v) { return .001f * px2(v * 12.f / WSL_PMAX); }                /* 1 ms .. 4 s */
static float u_pulse(int v) { return .05f * px2(v * 9.f / WSL_PMAX); }                 /* 0.05 .. 25.6 Hz */
static float u_orbit(int v) { return .01f * px2(v * 8.6f / WSL_PMAX); }                /* 0.01 .. 3.9 Hz */

static int snap_key(int semis, uint16_t scale)
{
    int best = semis, d, k, oct, rem;
    if (!(scale & 0xfff)) return semis;
    for (d = 0; d <= 6; d++)
        for (k = -1; k <= 1; k += 2) {
            int s = semis + d * k;
            oct = s >= 0 ? s / 12 : -((-s + 11) / 12);
            rem = s - oct * 12;
            if (scale >> rem & 1) return s;
            if (!d) break;
        }
    return best;
}
static int seq_semis(const wsl_patch_t *p, int step, uint16_t scale)
{
    int s = (int)((float)p->v[WP_S1 + step] / WSL_PMAX * RANGE_ST[clampi(p->v[WP_SRANGE], 0, 3)] + .5f);
    return p->v[WP_SQUANT] == WQ_KEY ? snap_key(s, scale) : s;
}

static void time_text(float s, char *o, int n)
{
    if (s < 1.f) snprintf(o, (size_t)n, "%d MS", (int)(s * 1000.f + .5f));
    else snprintf(o, (size_t)n, s < 10.f ? "%.1f S" : "%.0f S", (double)s);
}
static void hz_text(float hz, char *o, int n) { snprintf(o, (size_t)n, hz < 10.f ? "%.2f HZ" : hz < 100.f ? "%.1f HZ" : "%.0f HZ", (double)hz); }
static void pc_text(int v, char *o, int n) { snprintf(o, (size_t)n, "%d%%", (v + 5) / 10); }

void wsl_param_text(const wsl_patch_t *p, int k, int v, char *o, int n)
{
    if (k < 0 || k >= WSL_NPARAM || n < 2) { if (n) o[0] = 0; return; }
    if (META[k].choice) { snprintf(o, (size_t)n, "%s", META[k].choice[clampi(v, 0, META[k].steps - 1)]); return; }
    switch (k) {
    case WP_PITCH: case WP_RTUNE: snprintf(o, (size_t)n, v == 24 ? "0 ST" : "%+d ST", v - 24); return;
    case WP_FINE: snprintf(o, (size_t)n, v == 500 ? "0 CENTS" : "%+d CENTS", (v - 500) / 10); return;
    case WP_MDETUNE: snprintf(o, (size_t)n, v == 500 ? "0 CENTS" : "%+d CENTS", (v - 500) / 5); return;
    case WP_WAVE: snprintf(o, (size_t)n, "%s", C_WAVE[clampi((v * 3 + 500) / 1000, 0, 3)]); return;
    case WP_SYMMETRY: case WP_UBIAS:
        if (v == 500) snprintf(o, (size_t)n, "CENTRE"); else snprintf(o, (size_t)n, "%+d%%", (v - 500) / 5);
        return;
    case WP_BALANCE:
        if (v < 20) snprintf(o, (size_t)n, "GATE 1"); else if (v > 980) snprintf(o, (size_t)n, "GATE 2");
        else if (v > 480 && v < 520) snprintf(o, (size_t)n, "BOTH"); else snprintf(o, (size_t)n, "%d : %d", (1000 - v + 5) / 10, (v + 5) / 10);
        return;
    case WP_E1SHAPE: case WP_E2SHAPE:
        if (v > 480 && v < 520) snprintf(o, (size_t)n, "STRAIGHT"); else snprintf(o, (size_t)n, "%s %d%%", v > 500 ? "SWIFT" : "SLOW", (int)(fab((float)(v - 500)) / 5.f + .5f));
        return;
    case WP_GLIDE: if (!v) snprintf(o, (size_t)n, "OFF"); else time_text(u_glide(v), o, n); return;
    case WP_MRATE: {
        int r = p ? p->v[WP_MRANGE] : WR_LOW;
        if (r == WR_HIGH) snprintf(o, (size_t)n, "LOCKED");
        else hz_text(r == WR_FREE ? u_free(v) : u_lfo(v), o, n);
        return;
    }
    case WP_G1RESP: case WP_G2RESP: time_text(u_fall(v), o, n); return;
    case WP_SPEED: {
        float s = u_speed(v);
        if (fab(s) < .01f) snprintf(o, (size_t)n, "STILL");
        else snprintf(o, (size_t)n, s < 0 ? "< X%.2f" : "X%.2f >", (double)fab(s));
        return;
    }
    case WP_SPLICE: time_text(u_splice(v / (float)WSL_PMAX), o, n); return;
    case WP_HEADS: snprintf(o, (size_t)n, v ? "%d HEADS" : "1 HEAD", v + 1); return;
    case WP_RECORD: if (!v) snprintf(o, (size_t)n, "FROZEN"); else pc_text(v, o, n); return;
    case WP_E1ATT: case WP_E2ATT: time_text(u_attack(v), o, n); return;
    case WP_E1DEC: case WP_E2DEC: time_text(u_decay(v), o, n); return;
    case WP_URATE: if (p && p->v[WP_UCLOCK] == WU_PULSE) snprintf(o, (size_t)n, "THE PULSE"); else hz_text(u_urate(v), o, n); return;
    case WP_USLEW: time_text(u_slew(v), o, n); return;
    case WP_ULOOP: if (!v) snprintf(o, (size_t)n, "NEVER"); else if (v >= WSL_PMAX) snprintf(o, (size_t)n, "LOCKED"); else pc_text(v, o, n); return;
    case WP_ULENGTH: snprintf(o, (size_t)n, "%d VALUES", v + 2); return;
    case WP_SRATE: hz_text(u_pulse(v), o, n); return;
    case WP_SLENGTH: snprintf(o, (size_t)n, v ? "%d STEPS" : "1 STEP", v + 1); return;
    case WP_S1: case WP_S2: case WP_S3: case WP_S4: case WP_S5:
        if (p) { wsl_patch_t q = *p; int s; q.v[k] = (int16_t)v; s = seq_semis(&q, k - WP_S1, 0); snprintf(o, (size_t)n, s ? "%+d ST" : "0 ST", s); }
        else pc_text(v, o, n);
        return;
    case WP_ORBIT: hz_text(u_orbit(v), o, n); return;
    case WP_LEVEL: case WP_MLEVEL: case WP_NLEVEL: case WP_RLEVEL: case WP_RESON: case WP_AM: case WP_FM:
        if (!v) { snprintf(o, (size_t)n, "OFF"); return; }
        pc_text(v, o, n); return;
    default: pc_text(v, o, n); return;
    }
}

/* ============================================================ the recipes ==================================== *
 * A recipe is a manner, never a fixed patch: for each module, one of a few ARCHETYPES (each a set of ranges over that
 * module's parameters), then GESTURES (pins it reaches for, each with its likelihood and range), and a little CHAOS
 * (stray, light pins). Every draw is then made playable: what is heard has a way to open, every envelope that moves
 * something fires. */
typedef struct { uint8_t p; int16_t lo, hi; } rg_t;
#define END {255, 0, 0}
/* PRINCIPAL */
enum { pPURE, pFOLDED, pBELL, pBUZZ, pRING, pSUB, pHIGH, pQUIET, pN };
static const rg_t P_PURE[] = {{WP_WAVE, 0, 120}, {WP_TIMBRE, 0, 180}, {WP_FOLDER, 0, 2}, {WP_FM, 0, 120}, {WP_SYMMETRY, 420, 580}, {WP_LEVEL, 700, 900}, {WP_GLIDE, 0, 300}, END};
static const rg_t P_FOLDED[] = {{WP_WAVE, 0, 450}, {WP_TIMBRE, 380, 850}, {WP_FOLDER, 0, 2}, {WP_SYMMETRY, 250, 750}, {WP_FM, 0, 250}, {WP_LEVEL, 650, 850}, {WP_PITCH, 12, 24}, END};
static const rg_t P_BELL[] = {{WP_WAVE, 0, 80}, {WP_TIMBRE, 0, 300}, {WP_FOLDER, 0, 0}, {WP_FM, 450, 900}, {WP_LEVEL, 700, 900}, {WP_PITCH, 24, 36}, END};
static const rg_t P_BUZZ[] = {{WP_WAVE, 650, 1000}, {WP_TIMBRE, 200, 650}, {WP_FOLDER, 1, 2}, {WP_SYMMETRY, 300, 700}, {WP_FM, 0, 300}, {WP_LEVEL, 550, 750}, {WP_PITCH, 12, 24}, END};
static const rg_t P_RING[] = {{WP_WAVE, 0, 350}, {WP_TIMBRE, 100, 500}, {WP_AM, 700, 1000}, {WP_FM, 0, 200}, {WP_LEVEL, 700, 900}, {WP_PITCH, 18, 30}, END};
static const rg_t P_SUB[] = {{WP_PITCH, 0, 12}, {WP_WAVE, 150, 550}, {WP_TIMBRE, 100, 450}, {WP_FOLDER, 0, 2}, {WP_LEVEL, 750, 950}, {WP_GLIDE, 0, 400}, END};
static const rg_t P_HIGH[] = {{WP_PITCH, 36, 48}, {WP_WAVE, 0, 250}, {WP_TIMBRE, 0, 400}, {WP_FM, 0, 350}, {WP_LEVEL, 600, 800}, END};
static const rg_t P_QUIET[] = {{WP_LEVEL, 0, 0}, {WP_TIMBRE, 0, 300}, END};
/* MODULATOR */
enum { mSLOW, mFAST, mHARM, mINHARM, mFREE, mBREATH, mDUST, mN };
static const rg_t M_SLOW[] = {{WP_MRANGE, WR_LOW, WR_LOW}, {WP_MRATE, 50, 380}, {WP_MWAVE, 0, 3}, END};
static const rg_t M_FAST[] = {{WP_MRANGE, WR_LOW, WR_LOW}, {WP_MRATE, 550, 900}, {WP_MWAVE, 0, 3}, END};
static const rg_t M_HARM[] = {{WP_MRANGE, WR_HIGH, WR_HIGH}, {WP_MRATIO, 1, 6}, {WP_MDETUNE, 490, 510}, {WP_MWAVE, 0, 1}, {WP_MLEVEL, 0, 300}, END};
static const rg_t M_INHARM[] = {{WP_MRANGE, WR_HIGH, WR_HIGH}, {WP_MRATIO, 3, 11}, {WP_MDETUNE, 380, 620}, {WP_MWAVE, 0, 0}, {WP_MLEVEL, 0, 300}, END};
static const rg_t M_FREE[] = {{WP_MRANGE, WR_FREE, WR_FREE}, {WP_MRATE, 150, 850}, {WP_MWAVE, 0, 3}, {WP_MLEVEL, 300, 700}, END};
static const rg_t M_BREATH[] = {{WP_MRANGE, WR_LOW, WR_LOW}, {WP_MRATE, 100, 500}, {WP_NLEVEL, 200, 550}, {WP_NOISE, 150, 700}, END};
static const rg_t M_DUST[] = {{WP_MRANGE, WR_FREE, WR_FREE}, {WP_MRATE, 50, 400}, {WP_MLEVEL, 0, 200}, {WP_NOISE, 0, 300}, {WP_NLEVEL, 0, 120}, END};
/* GATES */
enum { gPLUCK, gBONGO, gSWELL, gOPEN, gSTUTTER, gTAPE, gNOISE, gN };
static const rg_t G_PLUCK[] = {{WP_G1MODE, WG_BOTH, WG_BOTH}, {WP_G1OPEN, 0, 40}, {WP_G1RESP, 120, 450}, {WP_G1COLOUR, 200, 600}, {WP_G2MODE, 0, 2}, {WP_G2OPEN, 0, 60}, {WP_G2RESP, 200, 600}, {WP_G2COLOUR, 100, 500}, {WP_G2INPUT, 0, 4}, {WP_BALANCE, 0, 350}, END};
static const rg_t G_BONGO[] = {{WP_G1MODE, WG_BOTH, WG_BOTH}, {WP_G1OPEN, 0, 0}, {WP_G1RESP, 0, 160}, {WP_G1COLOUR, 650, 950}, {WP_G2MODE, WG_BOTH, WG_BOTH}, {WP_G2OPEN, 0, 0}, {WP_G2RESP, 0, 250}, {WP_G2COLOUR, 500, 900}, {WP_G2INPUT, WI_NOISE, WI_NOISE}, {WP_BALANCE, 0, 300}, END};
static const rg_t G_SWELL[] = {{WP_G1MODE, 0, 2}, {WP_G1OPEN, 50, 300}, {WP_G1RESP, 600, 1000}, {WP_G1COLOUR, 100, 500}, {WP_G2MODE, WG_LOWPASS, WG_LOWPASS}, {WP_G2OPEN, 50, 300}, {WP_G2RESP, 600, 1000}, {WP_G2INPUT, 0, 4}, {WP_BALANCE, 200, 700}, END};
static const rg_t G_OPEN[] = {{WP_G1MODE, WG_LOWPASS, WG_LOWPASS}, {WP_G1OPEN, 500, 900}, {WP_G1RESP, 300, 800}, {WP_G1COLOUR, 200, 700}, {WP_G2MODE, WG_LOWPASS, WG_LOWPASS}, {WP_G2OPEN, 300, 800}, {WP_G2RESP, 300, 800}, {WP_G2INPUT, 0, 4}, {WP_BALANCE, 100, 600}, END};
static const rg_t G_STUTTER[] = {{WP_G1MODE, WG_VCA, WG_VCA}, {WP_G1OPEN, 0, 0}, {WP_G1RESP, 0, 90}, {WP_G2MODE, WG_VCA, WG_VCA}, {WP_G2OPEN, 0, 0}, {WP_G2RESP, 0, 120}, {WP_G2INPUT, 0, 4}, {WP_BALANCE, 0, 500}, END};
static const rg_t G_TAPE[] = {{WP_G1MODE, WG_BOTH, WG_BOTH}, {WP_G1OPEN, 0, 200}, {WP_G2MODE, 0, 2}, {WP_G2OPEN, 0, 300}, {WP_G2RESP, 300, 800}, {WP_G2COLOUR, 100, 600}, {WP_G2INPUT, WI_REELS, WI_REELS}, {WP_BALANCE, 600, 1000}, END};
static const rg_t G_NOISE[] = {{WP_G2INPUT, WI_NOISE, WI_NOISE}, {WP_BALANCE, 500, 1000}, {WP_G2MODE, WG_LOWPASS, WG_LOWPASS}, {WP_G2OPEN, 100, 500}, {WP_G2RESP, 300, 900}, {WP_G2COLOUR, 500, 950}, {WP_G1MODE, WG_BOTH, WG_BOTH}, {WP_G1OPEN, 0, 200}, END};
/* REELS */
enum { rOFF, rLOOP, rCRAWL, rCUTS, rREVERSE, rCLOUD, rCHOIR, rACCRUE, rECHO, rN };
static const rg_t R_OFF[] = {{WP_RLEVEL, 0, 0}, {WP_RECORD, 0, 0}, END};
static const rg_t R_LOOP[] = {{WP_TAPE, 0, 1}, {WP_SPEED, 735, 765}, {WP_SPLICE, 550, 900}, {WP_HEADS, 0, 1}, {WP_SCATTER, 0, 120}, {WP_SPREAD, 0, 60}, {WP_RECORD, 250, 600}, {WP_POSITION, 0, 1000}, {WP_RLEVEL, 400, 750}, END};
static const rg_t R_CRAWL[] = {{WP_TAPE, 0, 1}, {WP_SPEED, 520, 640}, {WP_SPLICE, 650, 1000}, {WP_HEADS, 1, 3}, {WP_SPREAD, 0, 250}, {WP_SCATTER, 0, 200}, {WP_RECORD, 200, 500}, {WP_POSITION, 0, 1000}, {WP_RLEVEL, 500, 850}, END};
static const rg_t R_CUTS[] = {{WP_TAPE, 0, 1}, {WP_SPEED, 650, 950}, {WP_SPLICE, 120, 420}, {WP_SCATTER, 500, 1000}, {WP_HEADS, 0, 2}, {WP_RECORD, 300, 700}, {WP_POSITION, 0, 1000}, {WP_RLEVEL, 400, 750}, END};
static const rg_t R_REVERSE[] = {{WP_TAPE, 0, 1}, {WP_SPEED, 150, 380}, {WP_SPLICE, 400, 800}, {WP_HEADS, 0, 2}, {WP_SCATTER, 0, 300}, {WP_RECORD, 250, 600}, {WP_POSITION, 0, 1000}, {WP_RLEVEL, 400, 800}, END};
static const rg_t R_CLOUD[] = {{WP_TAPE, 0, 1}, {WP_SPEED, 600, 900}, {WP_SPLICE, 40, 260}, {WP_SCATTER, 300, 800}, {WP_HEADS, 2, 3}, {WP_SPREAD, 250, 1000}, {WP_RECORD, 200, 600}, {WP_POSITION, 0, 1000}, {WP_RLEVEL, 400, 800}, END};
static const rg_t R_CHOIR[] = {{WP_TAPE, 0, 1}, {WP_SPEED, 740, 760}, {WP_SPLICE, 300, 700}, {WP_HEADS, 3, 3}, {WP_SPREAD, 600, 1000}, {WP_SCATTER, 50, 300}, {WP_RECORD, 300, 600}, {WP_POSITION, 0, 1000}, {WP_RLEVEL, 400, 700}, END};
static const rg_t R_ACCRUE[] = {{WP_TAPE, 0, 1}, {WP_SPEED, 700, 800}, {WP_SPLICE, 100, 500}, {WP_SCATTER, 200, 700}, {WP_HEADS, 1, 3}, {WP_SPREAD, 0, 500}, {WP_RECORD, 120, 260}, {WP_POSITION, 0, 1000}, {WP_RLEVEL, 450, 800}, END};
static const rg_t R_ECHO[] = {{WP_TAPE, WT_SELF, WT_SELF}, {WP_SPEED, 745, 755}, {WP_SPLICE, 600, 950}, {WP_HEADS, 0, 0}, {WP_RECORD, 400, 800}, {WP_POSITION, 0, 300}, {WP_RLEVEL, 400, 700}, END};
/* ENVELOPES */
enum { ePERC, eSNAP, eSLOW, eCYCLE, eCHANCE, eMIXED, eN };
static const rg_t E_PERC[] = {{WP_E1ATT, 0, 80}, {WP_E1DEC, 250, 520}, {WP_E1SHAPE, 550, 850}, {WP_E1CYCLE, 0, 0}, {WP_E1TRIG, WE_PULSE, WE_PULSE}, {WP_E2ATT, 0, 200}, {WP_E2DEC, 300, 650}, {WP_E2CYCLE, 0, 0}, {WP_E2TRIG, 0, 3}, END};
static const rg_t E_SNAP[] = {{WP_E1ATT, 0, 30}, {WP_E1DEC, 120, 380}, {WP_E1SHAPE, 600, 900}, {WP_E1CYCLE, 0, 0}, {WP_E1TRIG, 0, 3}, {WP_E2ATT, 0, 40}, {WP_E2DEC, 150, 420}, {WP_E2CYCLE, 0, 0}, {WP_E2TRIG, WE_CHANCE, WE_CHANCE}, END};
static const rg_t E_SLOW[] = {{WP_E1ATT, 450, 850}, {WP_E1DEC, 550, 950}, {WP_E1CYCLE, 0, 1}, {WP_E1TRIG, WE_HALF, WE_QUARTER}, {WP_E2ATT, 500, 900}, {WP_E2DEC, 600, 1000}, {WP_E2CYCLE, 1, 1}, {WP_E2TRIG, WE_NONE, WE_NONE}, END};
static const rg_t E_CYCLE[] = {{WP_E1ATT, 200, 650}, {WP_E1DEC, 250, 700}, {WP_E1SHAPE, 300, 700}, {WP_E1CYCLE, 1, 1}, {WP_E1TRIG, WE_NONE, WE_NONE}, {WP_E2ATT, 300, 750}, {WP_E2DEC, 300, 800}, {WP_E2CYCLE, 1, 1}, {WP_E2TRIG, WE_NONE, WE_NONE}, END};
static const rg_t E_CHANCE[] = {{WP_E1ATT, 0, 100}, {WP_E1DEC, 200, 600}, {WP_E1CYCLE, 0, 0}, {WP_E1TRIG, WE_CHANCE, WE_CHANCE}, {WP_E2ATT, 0, 150}, {WP_E2DEC, 300, 700}, {WP_E2CYCLE, 0, 0}, {WP_E2TRIG, WE_CHANCE, WE_CHANCE}, END};
static const rg_t E_MIXED[] = {{WP_E1ATT, 0, 80}, {WP_E1DEC, 250, 550}, {WP_E1CYCLE, 0, 0}, {WP_E1TRIG, WE_PULSE, WE_HALF}, {WP_E2ATT, 400, 800}, {WP_E2DEC, 500, 900}, {WP_E2CYCLE, 1, 1}, {WP_E2TRIG, WE_NONE, WE_NONE}, END};
/* RANDOM */
enum { uDRIFT, uSTEPS, uLOOPED, uCHAOS, uSPARSE, uN };
static const rg_t U_DRIFT[] = {{WP_UCLOCK, WU_FREE, WU_FREE}, {WP_URATE, 50, 350}, {WP_USLEW, 600, 1000}, {WP_USPREAD, 300, 800}, {WP_ULOOP, 0, 300}, {WP_ULEVELS, 0, 0}, END};
static const rg_t U_STEPS[] = {{WP_UCLOCK, WU_PULSE, WU_PULSE}, {WP_USLEW, 0, 250}, {WP_USPREAD, 400, 1000}, {WP_ULEVELS, 0, 4}, {WP_ULOOP, 0, 500}, {WP_UCHANCE, 300, 800}, END};
static const rg_t U_LOOPED[] = {{WP_UCLOCK, WU_PULSE, WU_PULSE}, {WP_ULOOP, 800, 1000}, {WP_ULENGTH, 1, 6}, {WP_USLEW, 0, 300}, {WP_USPREAD, 500, 1000}, {WP_UCHANCE, 400, 900}, END};
static const rg_t U_CHAOS[] = {{WP_UCLOCK, WU_FREE, WU_FREE}, {WP_URATE, 550, 1000}, {WP_USLEW, 0, 250}, {WP_USPREAD, 800, 1000}, {WP_UCHANCE, 200, 700}, END};
static const rg_t U_SPARSE[] = {{WP_UCLOCK, WU_PULSE, WU_PULSE}, {WP_UCHANCE, 100, 350}, {WP_USPREAD, 400, 900}, {WP_USLEW, 100, 500}, END};
/* SEQUENCER */
enum { sSTILL, sPULSE, sFAST, sRITUAL, sSPORADIC, sMICRO, sN };
static const rg_t S_STILL[] = {{WP_SRATE, 60, 260}, {WP_SLENGTH, 0, 2}, {WP_SJITTER, 0, 250}, {WP_SRANGE, 0, 1}, END};
static const rg_t S_PULSE[] = {{WP_SRATE, 380, 620}, {WP_SLENGTH, 2, 4}, {WP_SQUANT, WQ_KEY, WQ_KEY}, {WP_SRANGE, 1, 2}, {WP_SJITTER, 0, 80}, END};
static const rg_t S_FAST[] = {{WP_SRATE, 620, 900}, {WP_SLENGTH, 2, 4}, {WP_SJITTER, 0, 300}, {WP_SRANGE, 0, 2}, END};
static const rg_t S_RITUAL[] = {{WP_SRATE, 330, 520}, {WP_SLENGTH, 4, 4}, {WP_SQUANT, WQ_KEY, WQ_KEY}, {WP_SRANGE, 1, 2}, {WP_SJITTER, 0, 60}, END};
static const rg_t S_SPORADIC[] = {{WP_SRATE, 350, 680}, {WP_SJITTER, 600, 1000}, {WP_SLENGTH, 1, 4}, {WP_SRANGE, 1, 3}, END};
static const rg_t S_MICRO[] = {{WP_SRATE, 300, 700}, {WP_SQUANT, WQ_FREE, WQ_FREE}, {WP_SRANGE, 0, 0}, {WP_SLENGTH, 2, 4}, END};
/* SPACE */
enum { xDRY, xROOM, xMETAL, xORBIT, xHAZE, xN };
static const rg_t X_DRY[] = {{WP_RESON, 0, 0}, {WP_SMEAR, 0, 180}, {WP_DEPTH, 0, 200}, {WP_ORBIT, 100, 500}, END};
static const rg_t X_ROOM[] = {{WP_RESON, 0, 200}, {WP_SMEAR, 300, 650}, {WP_DEPTH, 100, 400}, {WP_ORBIT, 100, 400}, {WP_RDECAY, 300, 600}, {WP_RCHORD, 0, 3}, END};
static const rg_t X_METAL[] = {{WP_RESON, 450, 850}, {WP_RDECAY, 600, 950}, {WP_RCHORD, 0, 3}, {WP_RTUNE, 12, 36}, {WP_SMEAR, 0, 300}, {WP_DEPTH, 0, 300}, END};
static const rg_t X_ORBIT[] = {{WP_ORBIT, 250, 750}, {WP_DEPTH, 600, 1000}, {WP_SMEAR, 100, 500}, {WP_RESON, 0, 200}, END};
static const rg_t X_HAZE[] = {{WP_SMEAR, 650, 1000}, {WP_RESON, 150, 500}, {WP_RDECAY, 400, 800}, {WP_DEPTH, 300, 700}, {WP_ORBIT, 50, 300}, END};

static const rg_t *const ARCH[WSL_MODULES][10] = {
    {P_PURE, P_FOLDED, P_BELL, P_BUZZ, P_RING, P_SUB, P_HIGH, P_QUIET},
    {M_SLOW, M_FAST, M_HARM, M_INHARM, M_FREE, M_BREATH, M_DUST},
    {G_PLUCK, G_BONGO, G_SWELL, G_OPEN, G_STUTTER, G_TAPE, G_NOISE},
    {R_OFF, R_LOOP, R_CRAWL, R_CUTS, R_REVERSE, R_CLOUD, R_CHOIR, R_ACCRUE, R_ECHO},
    {E_PERC, E_SNAP, E_SLOW, E_CYCLE, E_CHANCE, E_MIXED},
    {U_DRIFT, U_STEPS, U_LOOPED, U_CHAOS, U_SPARSE},
    {S_STILL, S_PULSE, S_FAST, S_RITUAL, S_SPORADIC, S_MICRO},
    {X_DRY, X_ROOM, X_METAL, X_ORBIT, X_HAZE}};
static const int NARCH[WSL_MODULES] = {pN, mN, gN, rN, eN, uN, sN, xN};

typedef struct { uint8_t prob, src, dst; int8_t lo, hi; } gest_t;
typedef struct {
    const char *name;
    int8_t a[WSL_MODULES][3];   /* each module's archetypes (-1: no more; ANY: any of them) */
    gest_t g[6];
    uint8_t chaos;              /* stray light pins: 0 .. 3 */
    int16_t sp_lo, sp_hi;       /* the space (GRANOLA's reverb send) */
    uint8_t tape;               /* 0 either, 1 the sample, 2 the voice's own */
} fam_t;
#define ANY 99
#define A1(x) {x, -1, -1}
#define A2(x, y) {x, y, -1}
#define A3(x, y, z) {x, y, z}
#define G(p, s, d, lo, hi) {p, WS_##s, WD_##d, lo, hi}
static const fam_t FAM[] = {
    {"BONGO EASEL", {A2(pFOLDED, pPURE), A2(mHARM, mSLOW), A1(gBONGO), A1(rOFF), A2(eSNAP, ePERC), A1(uSTEPS), A2(sPULSE, sRITUAL), A2(xROOM, xDRY)},
     {G(100, SEQ, PITCH, 100, 100), G(100, ENV1, GATE1, 90, 100), G(70, STEPPED, TIMBRE, 20, 50), G(60, ENV1, TIMBRE, 20, 50), G(40, ENV2, GATE2, 70, 100)}, 1, 150, 350, 0},
    {"FOLD DRONE", {A3(pFOLDED, pSUB, pBUZZ), A1(mSLOW), A1(gOPEN), A2(rOFF, rCRAWL), A1(eCYCLE), A1(uDRIFT), A1(sSTILL), A2(xHAZE, xROOM)},
     {G(100, MOD, TIMBRE, 25, 65), G(80, SMOOTH, SYMMETRY, 20, 60), G(60, ENV1, GATE1, 15, 40), G(50, SMOOTH, SMEAR, 20, 50), G(40, ENV2, FM, 10, 40)}, 1, 300, 600, 0},
    {"VACTROL RAIN", {A2(pHIGH, pPURE), A2(mINHARM, mHARM), A2(gPLUCK, gBONGO), A1(rOFF), A2(eCHANCE, eSNAP), A2(uCHAOS, uSPARSE), A2(sFAST, sSPORADIC), A2(xROOM, xMETAL)},
     {G(100, ENV1, GATE1, 90, 100), G(90, STEPPED, PITCH, 25, 60), G(60, ENV1, FM, 20, 60), G(50, ENV2, GATE2, 60, 100), G(40, NOISE, TIMBRE, 5, 20)}, 1, 300, 550, 0},
    {"TAPE GHOST", {A2(pQUIET, pPURE), A2(mSLOW, mBREATH), A2(gTAPE, gSWELL), A3(rLOOP, rCRAWL, rCLOUD), A2(eSLOW, eCYCLE), A1(uDRIFT), A1(sSTILL), A1(xHAZE)},
     {G(90, SMOOTH, POSITION, 15, 45), G(70, SMOOTH, SPEED, 5, 20), G(100, ENV2, GATE2, 50, 90), G(60, ENV1, GATE1, 40, 80), G(50, MOD, SMEAR, 15, 40)}, 0, 400, 700, 1},
    {"SPLICE MACHINE", {A3(pBUZZ, pFOLDED, pQUIET), A2(mFREE, mFAST), A2(gTAPE, gSTUTTER), A1(rCUTS), A2(ePERC, eSNAP), A2(uSTEPS, uLOOPED), A2(sPULSE, sFAST), A2(xDRY, xROOM)},
     {G(100, STEPPED, POSITION, 35, 90), G(100, ENV1, GATE2, 80, 100), G(60, PULSE, SPLICE, -50, -20), G(60, ENV2, GATE1, 70, 100), G(40, SEQ, SPEED, 20, 60)}, 1, 100, 300, 1},
    {"LOCOMOTIVE", {A2(pSUB, pBUZZ), A2(mDUST, mBREATH), A2(gNOISE, gSTUTTER), A2(rOFF, rCUTS), A1(eSNAP), A1(uDRIFT), A1(sFAST), A2(xROOM, xORBIT)},
     {G(100, ENV1, GATE2, 90, 100), G(100, ENV2, GATE1, 40, 80), G(90, SMOOTH, RATE, 20, 60), G(60, PULSE, TIMBRE, 20, 50), G(50, SMOOTH, PITCH, 5, 15)}, 1, 150, 400, 0},
    {"BELL GARDEN", {A1(pBELL), A2(mINHARM, mHARM), A2(gPLUCK, gBONGO), A1(rOFF), A2(ePERC, eCHANCE), A2(uSPARSE, uSTEPS), A2(sSPORADIC, sRITUAL), A2(xMETAL, xROOM)},
     {G(100, ENV1, GATE1, 90, 100), G(90, ENV1, FM, 30, 70), G(90, SEQ, PITCH, 100, 100), G(40, STEPPED, MODRATE, 10, 30), G(40, ENV2, GATE2, 60, 100)}, 1, 350, 600, 0},
    {"SINE CHOIR", {A2(pPURE, pHIGH), A1(mSLOW), A2(gOPEN, gSWELL), A1(rCHOIR), A2(eSLOW, eCYCLE), A1(uDRIFT), A1(sSTILL), A1(xHAZE)},
     {G(80, MOD, PITCH, 1, 4), G(80, ENV1, GATE1, 30, 70), G(100, ENV2, GATE2, 40, 80), G(60, SMOOTH, SPLICE, 10, 30)}, 0, 450, 750, 2},
    {"SHORTWAVE", {A2(pRING, pBUZZ), A1(mFREE), A2(gOPEN, gSWELL), A2(rOFF, rCUTS), A2(eCYCLE, eSLOW), A2(uCHAOS, uDRIFT), A1(sSPORADIC), A2(xDRY, xORBIT)},
     {G(100, SMOOTH, MODRATE, 30, 80), G(70, STEPPED, PITCH, 15, 50), G(60, NOISE, FM, 10, 40), G(50, ENV1, GATE1, 30, 60), G(40, SMOOTH, TIMBRE, 20, 50)}, 2, 150, 350, 0},
    {"GRANITE", {A2(pSUB, pFOLDED), A2(mSLOW, mHARM), A2(gBONGO, gPLUCK), A1(rOFF), A2(eSNAP, ePERC), A1(uSPARSE), A2(sSPORADIC, sSTILL), A1(xROOM)},
     {G(100, ENV1, GATE1, 90, 100), G(90, ENV1, PITCH, 10, 30), G(70, ENV1, TIMBRE, 30, 70), G(40, STEPPED, SYMMETRY, 10, 40)}, 0, 300, 550, 0},
    {"INSECTS", {A1(pHIGH), A2(mFAST, mFREE), A2(gSTUTTER, gPLUCK), A2(rOFF, rCLOUD), A2(eSNAP, eCHANCE), A1(uCHAOS), A2(sFAST, sSPORADIC), A2(xDRY, xORBIT)},
     {G(90, MOD, PITCH, 5, 25), G(80, STEPPED, PITCH, 20, 50), G(100, ENV1, GATE1, 90, 100), G(60, MOD, TIMBRE, 20, 60), G(50, ENV2, GATE2, 60, 100)}, 1, 150, 400, 0},
    {"WIND ORGAN", {A2(pPURE, pQUIET), A2(mBREATH, mSLOW), A1(gNOISE), A1(rOFF), A2(eSLOW, eCYCLE), A1(uDRIFT), A1(sSTILL), A2(xMETAL, xHAZE)},
     {G(100, SMOOTH, GATE2, 30, 70), G(80, ENV1, GATE2, 20, 50), G(70, MOD, GATE1, 20, 50), G(50, SMOOTH, SMEAR, 10, 40)}, 0, 400, 700, 0},
    {"PULSE BASS", {A2(pSUB, pBUZZ), A1(mHARM), A1(gPLUCK), A1(rOFF), A1(ePERC), A1(uSTEPS), A2(sPULSE, sRITUAL), A1(xDRY)},
     {G(100, SEQ, PITCH, 100, 100), G(100, ENV1, GATE1, 90, 100), G(80, ENV1, TIMBRE, 20, 60), G(50, ENV2, FM, 10, 40)}, 0, 50, 200, 0},
    {"RITUAL", {A2(pFOLDED, pBELL), A2(mHARM, mSLOW), A2(gBONGO, gPLUCK), A2(rOFF, rECHO), A2(ePERC, eMIXED), A1(uLOOPED), A1(sRITUAL), A2(xROOM, xMETAL)},
     {G(100, SEQ, PITCH, 100, 100), G(100, ENV1, GATE1, 90, 100), G(80, SEQ, TIMBRE, 20, 60), G(60, STEPPED, FM, 15, 45), G(40, ENV2, GATE2, 60, 100)}, 1, 250, 500, 0},
    {"FROZEN REEL", {A2(pQUIET, pPURE), A1(mSLOW), A1(gTAPE), A2(rCLOUD, rACCRUE), A2(eCYCLE, eSLOW), A2(uDRIFT, uLOOPED), A1(sSTILL), A2(xHAZE, xROOM)},
     {G(100, SMOOTH, POSITION, 10, 40), G(80, ENV1, GATE2, 30, 70), G(60, STEPPED, SPLICE, 10, 40), G(50, MOD, SPEED, 3, 12)}, 0, 400, 700, 1},
    {"REVERSE BLOOM", {A2(pPURE, pFOLDED), A1(mSLOW), A2(gSWELL, gTAPE), A1(rREVERSE), A1(eSLOW), A1(uDRIFT), A2(sSTILL, sPULSE), A1(xHAZE)},
     {G(100, ENV1, GATE1, 50, 90), G(100, ENV2, GATE2, 50, 90), G(60, SMOOTH, POSITION, 15, 40), G(60, SEQ, PITCH, 100, 100)}, 0, 450, 750, 0},
    {"DOPPLER", {A3(pPURE, pBUZZ, pFOLDED), A1(mSLOW), A1(gOPEN), A1(rOFF), A1(eCYCLE), A1(uDRIFT), A1(sSTILL), A1(xORBIT)},
     {G(80, SMOOTH, PITCH, 3, 10), G(70, MOD, TIMBRE, 20, 50), G(60, ENV1, GATE1, 20, 50)}, 1, 200, 450, 0},
    {"GLASS", {A2(pHIGH, pBELL), A2(mHARM, mINHARM), A2(gSWELL, gPLUCK), A2(rOFF, rCHOIR), A2(eSLOW, ePERC), A1(uSPARSE), A2(sSPORADIC, sRITUAL), A1(xMETAL)},
     {G(100, ENV1, GATE1, 70, 100), G(80, SEQ, PITCH, 100, 100), G(50, ENV2, FM, 15, 40)}, 0, 400, 650, 0},
    {"MOTOR", {A2(pBUZZ, pFOLDED), A1(mFAST), A1(gOPEN), A1(rOFF), A1(eCYCLE), A2(uCHAOS, uDRIFT), A1(sFAST), A2(xDRY, xROOM)},
     {G(100, MOD, TIMBRE, 30, 80), G(70, SMOOTH, PITCH, 3, 15), G(60, MOD, GATE1, 20, 50), G(40, STEPPED, MODRATE, 10, 40)}, 1, 100, 300, 0},
    {"BROKEN RADIO", {A1(pRING), A2(mFREE, mDUST), A2(gSTUTTER, gOPEN), A2(rCUTS, rOFF), A1(eCHANCE), A2(uCHAOS, uSTEPS), A1(sSPORADIC), A1(xDRY)},
     {G(100, STEPPED, MODRATE, 40, 90), G(80, ENV1, GATE1, 80, 100), G(60, NOISE, PITCH, 5, 20), G(60, ENV2, GATE2, 60, 100), G(40, STEPPED, POSITION, 30, 80)}, 2, 100, 300, 0},
    {"DEEP FIELD", {A2(pSUB, pPURE), A2(mSLOW, mBREATH), A2(gOPEN, gSWELL), A1(rCRAWL), A2(eSLOW, eCYCLE), A1(uDRIFT), A1(sSTILL), A1(xHAZE)},
     {G(80, SMOOTH, TIMBRE, 15, 40), G(80, MOD, SMEAR, 15, 35), G(60, ENV2, GATE2, 30, 70), G(50, SMOOTH, SPEED, 3, 10)}, 0, 500, 800, 0},
    {"MARBLE RUN", {A3(pPURE, pBELL, pFOLDED), A1(mHARM), A1(gBONGO), A1(rOFF), A2(eSNAP, eCHANCE), A2(uSTEPS, uLOOPED), A2(sSPORADIC, sFAST), A1(xROOM)},
     {G(100, STEPPED, PITCH, 24, 48), G(100, ENV1, GATE1, 90, 100), G(60, STEPPED, TIMBRE, 20, 50)}, 0, 250, 450, 0},
    {"GEYSER", {A2(pQUIET, pSUB), A2(mBREATH, mDUST), A1(gNOISE), A2(rOFF, rCLOUD), A2(eCHANCE, eSLOW), A1(uSPARSE), A1(sSPORADIC), A2(xROOM, xHAZE)},
     {G(100, ENV1, GATE2, 80, 100), G(80, ENV1, GATE1, 40, 80), G(60, FOLLOW, TIMBRE, 20, 50), G(50, ENV2, SMEAR, 20, 50)}, 1, 300, 600, 0},
    {"CLOCKWORK", {A2(pHIGH, pBUZZ), A1(mHARM), A2(gSTUTTER, gPLUCK), A2(rOFF, rCUTS), A1(eSNAP), A1(uLOOPED), A2(sFAST, sPULSE), A2(xDRY, xROOM)},
     {G(100, ENV1, GATE1, 90, 100), G(70, SEQ, PITCH, 100, 100), G(60, SEQ, TIMBRE, 20, 60), G(50, ENV2, GATE2, 60, 100)}, 1, 100, 300, 0},
    {"SEA", {A2(pQUIET, pPURE), A1(mBREATH), A2(gNOISE, gSWELL), A2(rOFF, rCRAWL), A1(eCYCLE), A1(uDRIFT), A1(sSTILL), A2(xHAZE, xORBIT)},
     {G(100, ENV2, GATE2, 60, 100), G(70, MOD, GATE2, 15, 35), G(50, SMOOTH, SMEAR, 20, 50)}, 0, 400, 700, 0},
    {"METAL SHEET", {A3(pFOLDED, pBELL, pBUZZ), A1(mINHARM), A2(gBONGO, gPLUCK), A1(rOFF), A2(eSNAP, ePERC), A2(uSPARSE, uSTEPS), A1(sSPORADIC), A1(xMETAL)},
     {G(100, ENV1, GATE1, 90, 100), G(90, ENV1, FM, 40, 90), G(70, ENV1, TIMBRE, 30, 70), G(40, STEPPED, PITCH, 10, 40)}, 1, 350, 600, 0},
    {"VOICE DUST", {A1(pQUIET), A1(mSLOW), A1(gTAPE), A2(rCLOUD, rCUTS), A2(eCYCLE, eCHANCE), A2(uDRIFT, uCHAOS), A2(sSTILL, sSPORADIC), A2(xROOM, xHAZE)},
     {G(100, SMOOTH, POSITION, 20, 60), G(70, ENV1, GATE2, 40, 80), G(60, STEPPED, SPLICE, 10, 40), G(40, NOISE, POSITION, 3, 10)}, 0, 300, 600, 1},
    {"PENDULUM", {A2(pPURE, pFOLDED), A1(mSLOW), A2(gPLUCK, gSWELL), A1(rOFF), A2(eCYCLE, eMIXED), A1(uDRIFT), A2(sSTILL, sPULSE), A2(xROOM, xORBIT)},
     {G(100, ENV1, GATE1, 70, 100), G(80, MOD, PITCH, 2, 8), G(60, MOD, TIMBRE, 20, 50), G(50, SEQ, PITCH, 100, 100)}, 0, 250, 500, 0},
    {"THUNDER", {A1(pSUB), A2(mBREATH, mDUST), A2(gNOISE, gSWELL), A2(rOFF, rCRAWL), A2(eSLOW, eCHANCE), A1(uSPARSE), A1(sSTILL), A1(xHAZE)},
     {G(100, ENV1, GATE2, 70, 100), G(80, ENV1, GATE1, 50, 90), G(60, ENV2, TIMBRE, 20, 60), G(60, FOLLOW, SMEAR, 20, 50)}, 0, 450, 750, 0},
    {"CICADA", {A2(pHIGH, pBELL), A2(mFAST, mFREE), A2(gSTUTTER, gOPEN), A1(rOFF), A2(eCHANCE, eCYCLE), A2(uCHAOS, uSPARSE), A1(sFAST), A2(xDRY, xORBIT)},
     {G(100, MOD, GATE1, 40, 90), G(80, ENV1, GATE1, 30, 70), G(60, STEPPED, MODRATE, 10, 40), G(50, MOD, FM, 20, 50)}, 1, 150, 400, 0},
    {"DRIP", {A2(pPURE, pHIGH), A1(mHARM), A1(gBONGO), A2(rOFF, rECHO), A1(eSNAP), A1(uSPARSE), A1(sSPORADIC), A2(xROOM, xMETAL)},
     {G(100, ENV1, GATE1, 90, 100), G(100, ENV1, PITCH, 15, 40), G(70, STEPPED, PITCH, 10, 40)}, 0, 300, 550, 0},
    {"MACHINE HALL", {A1(pBUZZ), A2(mFAST, mDUST), A2(gSTUTTER, gTAPE), A2(rCUTS, rECHO), A2(ePERC, eSNAP), A1(uLOOPED), A2(sPULSE, sFAST), A1(xROOM)},
     {G(100, ENV1, GATE1, 80, 100), G(80, ENV2, GATE2, 70, 100), G(60, SEQ, POSITION, 20, 60), G(50, PULSE, SPEED, 10, 40)}, 1, 250, 500, 0},
    {"LULLABY", {A2(pPURE, pBELL), A2(mSLOW, mHARM), A2(gPLUCK, gSWELL), A2(rOFF, rECHO), A1(ePERC), A1(uLOOPED), A1(sRITUAL), A2(xHAZE, xROOM)},
     {G(100, SEQ, PITCH, 100, 100), G(100, ENV1, GATE1, 80, 100), G(50, MOD, PITCH, 1, 4), G(40, ENV1, FM, 10, 30)}, 0, 400, 700, 0},
    {"FEEDBACK TAPE", {A2(pFOLDED, pPURE), A1(mSLOW), A2(gPLUCK, gTAPE), A2(rECHO, rLOOP), A2(ePERC, eCHANCE), A1(uSTEPS), A2(sSPORADIC, sPULSE), A2(xROOM, xHAZE)},
     {G(100, ENV1, GATE1, 90, 100), G(80, FOLLOW, SPEED, -20, 20), G(60, SMOOTH, POSITION, 10, 30), G(50, SEQ, PITCH, 100, 100)}, 1, 300, 550, 2},
    {"SONAR", {A1(pPURE), A1(mHARM), A1(gBONGO), A2(rOFF, rECHO), A1(eSNAP), A1(uSPARSE), A1(sSTILL), A2(xMETAL, xROOM)},
     {G(100, ENV1, GATE1, 90, 100), G(60, ENV1, PITCH, 5, 15)}, 0, 500, 800, 0},
    {"CONCRETE", {A3(pQUIET, pBUZZ, pSUB), A2(mDUST, mFREE), A2(gTAPE, gSTUTTER), A3(rCUTS, rREVERSE, rCLOUD), A2(eCHANCE, eSNAP), A2(uCHAOS, uSTEPS), A1(sSPORADIC), A2(xROOM, xDRY)},
     {G(100, STEPPED, POSITION, 40, 100), G(100, ENV1, GATE2, 80, 100), G(70, STEPPED, SPEED, -60, 60), G(60, ENV2, GATE1, 60, 100)}, 2, 200, 450, 1},
    {"FREE", {A1(ANY), A1(ANY), A1(ANY), A1(ANY), A1(ANY), A1(ANY), A1(ANY), A1(ANY)}, {{0}}, 3, 200, 600, 0},
};
#define NFAM ((int)(sizeof FAM / sizeof *FAM))
int wsl_families(void) { return NFAM; }
const char *wsl_family_name(int f) { return f >= 0 && f < NFAM ? FAM[f].name : "WEASEL"; }

static void module_defaults(wsl_patch_t *p, int m)
{
    int k;
    for (k = 0; k < WSL_NPARAM; k++) if (META[k].module == m) p->v[k] = META[k].def;
}
void wsl_plain(wsl_patch_t *p)
{
    int m;
    memset(p, 0, sizeof *p);
    for (m = 0; m < WSL_MODULES; m++) module_defaults(p, m);
    p->family = -1;
    p->space = 250;
}
static void draw_arch(rnd_t *r, const fam_t *f, wsl_patch_t *p, int m)
{
    int n = 0, pick, k;
    const rg_t *a;
    module_defaults(p, m);
    while (n < 3 && f->a[m][n] >= 0) n++;
    pick = n ? f->a[m][rnd_in(r, 0, n - 1)] : ANY;
    if (pick == ANY || pick >= NARCH[m]) pick = rnd_in(r, 0, NARCH[m] - 1);
    for (a = ARCH[m][pick]; a->p != 255; a++) p->v[a->p] = (int16_t)rnd_in(r, a->lo, a->hi);
    if (m == WSL_SEQUENCER) for (k = 0; k < WSL_STEPS; k++) p->v[WP_S1 + k] = (int16_t)rnd_in(r, 0, WSL_PMAX);
    if (m == WSL_RANDOM) p->v[WP_UBIAS] = (int16_t)rnd_in(r, 380, 620);
    if (m == WSL_REELS) {
        if (f->tape == 1) p->v[WP_TAPE] = WT_SAMPLE;
        else if (f->tape == 2) p->v[WP_TAPE] = WT_SELF;
    }
    if (m == WSL_PRINCIPAL && f->a[m][0] == ANY) p->v[WP_PITCH] = (int16_t)rnd_in(r, 12, 36);
}
static int pinned(const wsl_patch_t *p, int d, int min)
{
    int s;
    for (s = 0; s < WSL_NSRC; s++) if (p->pin[s][d] >= min) return 1;
    return 0;
}
static int from(const wsl_patch_t *p, int s)
{
    int d;
    for (d = 0; d < WSL_NDST; d++) if (p->pin[s][d]) return 1;
    return 0;
}
/* made playable: what is heard has a way to open; every envelope that moves something fires */
static void settle(rnd_t *r, wsl_patch_t *p)
{
    int k;
    int16_t *v = p->v;
    if (!v[WP_LEVEL] && !v[WP_NLEVEL] && v[WP_BALANCE] < 800) v[WP_BALANCE] = 800;
    {
        const int g1 = v[WP_BALANCE] < 980 && (v[WP_LEVEL] || v[WP_NLEVEL]), g2 = v[WP_BALANCE] > 20;
        if (g1 && v[WP_G1OPEN] < 250 && !pinned(p, WD_GATE1, 25)) p->pin[WS_ENV1][WD_GATE1] = (int8_t)rnd_in(r, 85, 100);
        if (g2 && v[WP_G2OPEN] < 250 && !pinned(p, WD_GATE2, 25)) p->pin[WS_ENV2][WD_GATE2] = (int8_t)rnd_in(r, 85, 100);
        if (g2 && v[WP_G2INPUT] == WI_MODULATOR && v[WP_MLEVEL] < 250) v[WP_MLEVEL] = (int16_t)rnd_in(r, 300, 600);
        if (g2 && v[WP_G2INPUT] == WI_REELS && v[WP_TAPE] == WT_SELF && !v[WP_RECORD]) v[WP_RECORD] = (int16_t)rnd_in(r, 250, 500);
        if (!g1 && !g2 && !v[WP_RLEVEL]) v[WP_LEVEL] = 800;
    }
    if (v[WP_RLEVEL] && v[WP_TAPE] == WT_SELF && !v[WP_RECORD]) v[WP_RECORD] = (int16_t)rnd_in(r, 250, 500);
    for (k = 0; k < 2; k++) {
        const int trig = k ? WP_E2TRIG : WP_E1TRIG, cyc = k ? WP_E2CYCLE : WP_E1CYCLE;
        if (!from(p, WS_ENV1 + k)) continue;
        if (v[trig] == WE_NONE && !v[cyc]) v[trig] = WE_PULSE;
        if (!v[cyc] && v[trig] <= WE_QUARTER) {   /* fired by the pulse: at least once in three seconds or so */
            const int div = v[trig] == WE_PULSE ? 1 : v[trig] == WE_HALF ? 2 : 4;
            while (u_pulse(v[WP_SRATE]) < .35f * (float)div && v[WP_SRATE] < 760) v[WP_SRATE] += 20;
        }
        if (v[trig] == WE_CHANCE) {   /* at least a chance event every second and a half or so */
            const float rate = v[WP_UCLOCK] == WU_PULSE ? u_pulse(v[WP_SRATE]) : u_urate(v[WP_URATE]);
            if (v[WP_UCHANCE] < 250) v[WP_UCHANCE] = (int16_t)rnd_in(r, 250, 450);
            if (rate * v[WP_UCHANCE] / (float)WSL_PMAX < .7f) {
                v[WP_UCHANCE] = (int16_t)clampi((int)(.7f / rate * WSL_PMAX), v[WP_UCHANCE], 850);
                while (rate * v[WP_UCHANCE] / (float)WSL_PMAX < .7f && v[WP_UCLOCK] == WU_PULSE && v[WP_SRATE] < 700) { v[WP_SRATE] += 20; if (u_pulse(v[WP_SRATE]) * v[WP_UCHANCE] / (float)WSL_PMAX >= .7f) break; }
                while (v[WP_UCLOCK] == WU_FREE && u_urate(v[WP_URATE]) * v[WP_UCHANCE] / (float)WSL_PMAX < .7f && v[WP_URATE] < 800) v[WP_URATE] += 20;
            }
        }
    }
}
static void draw_pins(rnd_t *r, const fam_t *f, wsl_patch_t *p)
{
    int i, n;
    memset(p->pin, 0, sizeof p->pin);
    for (i = 0; i < 6 && f->g[i].prob; i++)
        if (rnd_in(r, 1, 100) <= f->g[i].prob) p->pin[f->g[i].src][f->g[i].dst] = (int8_t)rnd_in(r, f->g[i].lo, f->g[i].hi);
    n = f->chaos ? rnd_in(r, f->chaos > 1 ? 1 : 0, f->chaos) : 0;
    for (i = 0; i < n; i++) {
        const int s = rnd_in(r, 0, WSL_NSRC - 2), d = rnd_in(r, 1, WSL_NDST - 1);   /* (never PRINCIPAL out, never PITCH) */
        if (!p->pin[s][d]) p->pin[s][d] = (int8_t)((rnd_in(r, 0, 1) ? 1 : -1) * rnd_in(r, 10, 40));
    }
}
static const fam_t *fam_of(rnd_t *r, wsl_patch_t *p)
{
    if (p->family < 0 || p->family >= NFAM) p->family = (int16_t)rnd_in(r, 0, NFAM - 1);
    return &FAM[p->family];
}
int wsl_draw(wsl_patch_t *p, uint32_t seed, int fam)
{
    rnd_t r;
    const fam_t *f;
    int m;
    rnd_seed(&r, seed);
    wsl_plain(p);
    p->family = (int16_t)(fam >= 0 && fam < NFAM ? fam : rnd_in(&r, 0, NFAM - 1));
    f = &FAM[p->family];
    for (m = 0; m < WSL_MODULES; m++) draw_arch(&r, f, p, m);
    draw_pins(&r, f, p);
    settle(&r, p);
    p->space = (int16_t)rnd_in(&r, f->sp_lo, f->sp_hi);
    return p->family;
}
void wsl_draw_module(wsl_patch_t *p, int module, uint32_t seed)
{
    rnd_t r;
    rnd_seed(&r, seed ^ 0x5bd1e995u);
    if (module < 0 || module >= WSL_MODULES) return;
    draw_arch(&r, fam_of(&r, p), p, module);
    settle(&r, p);
}
void wsl_draw_pins(wsl_patch_t *p, uint32_t seed)
{
    rnd_t r;
    rnd_seed(&r, seed ^ 0x27d4eb2fu);
    draw_pins(&r, fam_of(&r, p), p);
    settle(&r, p);
}
void wsl_vary(wsl_patch_t *p, uint32_t seed, int amount)
{
    rnd_t r;
    wsl_patch_t n;
    int k, s, d;
    const float a = (float)clampi(amount, 0, 1000) / 1000.f;
    rnd_seed(&r, seed ^ 0x2f6b9d1u);
    wsl_draw(&n, rnd_next(&r) | 1u, p->family);   /* the same recipe drawn anew: where the variation leans */
    for (k = 0; k < WSL_NPARAM; k++) {
        if (wsl_param_steps(k)) { if (rnd_unit(&r) < a) p->v[k] = n.v[k]; }
        else p->v[k] = (int16_t)clampi((int)((float)p->v[k] + (float)(n.v[k] - p->v[k]) * a + (n.v[k] >= p->v[k] ? .5f : -.5f)), 0, wsl_param_max(k));
    }
    for (s = 0; s < WSL_NSRC; s++)
        for (d = 0; d < WSL_NDST; d++) {
            const int o = p->pin[s][d], w = n.pin[s][d];
            /* a pin in one and not the other comes or goes by chance; two pins meet part of the way */
            if (!o != !w) p->pin[s][d] = (int8_t)(rnd_unit(&r) < a ? w : o);
            else p->pin[s][d] = (int8_t)clampi((int)((float)o + (float)(w - o) * a), -100, 100);
        }
    p->space = (int16_t)clampi((int)((float)p->space + (float)(n.space - p->space) * a), 0, WSL_PMAX);
    settle(&r, p);
}
void wsl_check(wsl_patch_t *p)
{
    int k, s, d;
    for (k = 0; k < WSL_NPARAM; k++) p->v[k] = (int16_t)clampi(p->v[k], 0, wsl_param_max(k));
    for (s = 0; s < WSL_NSRC; s++) for (d = 0; d < WSL_NDST; d++) p->pin[s][d] = (int8_t)clampi(p->pin[s][d], -100, 100);
    p->family = (int16_t)clampi(p->family, -1, NFAM - 1);
    p->space = (int16_t)clampi(p->space, 0, WSL_PMAX);
}

/* ============================================================ the folder ===================================== *
 * SOFT: a sine folder. HARD and BUCHLA: an input minus rectified copies above thresholds (the 259's topology) --
 * HARD's thresholds evenly spaced and equal (a triangle fold), BUCHLA's five uneven. Each is antialiased by its
 * first antiderivative (ADAA): the output is the slope of the antiderivative across the step. */
static const float CT[2][5] = {{1.f, 3.f, 5.f, 7.f, 9.f}, {.6f, 1.7f, 2.9f, 4.4f, 6.f}};
static const float CG[2][5] = {{-2.f, 2.f, -2.f, 2.f, -2.f}, {-1.7f, 1.9f, -2.1f, 1.8f, -1.6f}};
static const float CN[2] = {1.f, .72f};
static inline float fold_f(int kind, float x)
{
    if (kind == WF_SOFT) return tsin(x * .25f);
    {
        const int c = kind - WF_HARD;
        const float a = fab(x), s = x < 0 ? -1.f : 1.f;
        float y = x;
        int i;
        for (i = 0; i < 5 && a > CT[c][i]; i++) y += CG[c][i] * s * (a - CT[c][i]);
        return y * CN[c];
    }
}
static inline float fold_F(int kind, float x)
{
    if (kind == WF_SOFT) return -.63661977f * tsin(x * .25f + .25f);
    {
        const int c = kind - WF_HARD;
        const float a = fab(x);
        float y = x * x * .5f;
        int i;
        for (i = 0; i < 5 && a > CT[c][i]; i++) { const float d = a - CT[c][i]; y += CG[c][i] * d * d * .5f; }
        return y * CN[c];
    }
}
static inline float wave_at(float q, float seg, float dt)
{
    const float t = wrap1(q);
    float a, b;
    if (seg < 1.f) {
        a = tsin(t);
        b = 1.f - 4.f * fab(wrap1(t + .25f) - .5f);
        return a + (b - a) * seg;
    }
    if (seg < 2.f) {
        a = 1.f - 4.f * fab(wrap1(t + .25f) - .5f);
        b = 2.f * t - 1.f - blep(t, dt);
        return a + (b - a) * (seg - 1.f);
    }
    a = 2.f * t - 1.f - blep(t, dt);
    b = (t < .5f ? 1.f : -1.f) + blep(t, dt) - blep(wrap1(t + .5f), dt);
    return a + (b - a) * (seg - 2.f);
}
float wsl_principal_shape(const wsl_patch_t *p, float phase)
{
    float x;
    tables();
    x = wave_at(phase, clampf(p->v[WP_WAVE] * 3.f / WSL_PMAX, 0, 3), 0.f);
    {
        const float t = p->v[WP_TIMBRE] / (float)WSL_PMAX;
        x = x * (1.f + 7.f * t * t) + (p->v[WP_SYMMETRY] - 500) / 500.f * .9f;
    }
    return clampf(fold_f(p->v[WP_FOLDER], x), -1.2f, 1.2f);
}

/* ============================================================ the sound ====================================== */
typedef struct { double pos; float inc; int age, len; } grain_t;
typedef struct { int stage; float p; } env_t;
enum { SM_LEVEL, SM_NLEVEL, SM_TIMBRE, SM_FM, SM_SYM, SM_AM, SM_WAVE, SM_BAL, SM_RLEVEL, SM_RESON, SM_XLEVEL, SM_OPEN1, SM_OPEN2,
       SM_MLEVEL, SM_SMEAR, SM_DEPTH, SM_N };
struct wsl {
    rnd_t r;
    float run;                    /* 1 playing, gliding to 0 stopped: what reaches the space */
    float sm[SM_N];
    /* the principal */
    float ph, glided, x1, F1, dcx, dcy, last;
    /* the modulator, the noise */
    float mph, mod, b0, b1, b2, red, noise;
    /* the gates */
    float vac[2], ic1[2], ic2[2];
    /* the reels */
    int w;
    grain_t g[WSL_HEADS][2];
    float rdx[2], rdy[2], follow;
    /* the envelopes, the pulser, the sequencer, the random */
    env_t e[2];
    float pph, pjit, gate;
    uint32_t pulses;
    int step;
    float uph, stepped, smooth, mem[16];
    int mem_at;
    /* the space */
    float comb[3][COMB_N], cdamp[3];
    int cw;
    float ap[2][4][AP_N];
    int apw[2][4];
    float oph, dop[2][DOP_N], far[2];
    int dw;
    /* the level */
    uint32_t trim;
    int measuring, windows, first, misses;
    float lt;   /* the output's mean square, slowly (the ceiling's) */
    float wpeak;
    double acc;
    int count;
    float gain, gain_to;
    /* the screen's */
    wsl_view_t view;
    float meter[WSL_MODULES];
    int16_t tape[TAPE_N];
};
static const int APL[2][4] = {{142, 107, 379, 277}, {151, 113, 397, 293}};
static const float CHORD[WC_N][3] = {{1.f, 1.0035f, .9965f}, {1.f, 1.5f, 2.f}, {1.f, 2.f, 4.f}, {1.f, 2.76f, 5.4f}};
static const float HEADST[WSL_HEADS] = {0.f, 7.f, -12.f, 5.f};

size_t wsl_size(void) { return sizeof(struct wsl); }
void wsl_init(wsl_t *W, uint32_t seed)
{
    int h;
    tables();
    memset(W, 0, sizeof *W);
    rnd_seed(&W->r, seed ? seed : 1);
    W->gain = W->gain_to = 1.f;
    W->run = 1.f;
    W->pjit = 1.f;
    W->trim = 0xffffffffu;
    W->glided = -1000.f;
    for (h = 0; h < WSL_HEADS; h++) W->view.head[h] = -1.f;
}
const wsl_view_t *wsl_view(const wsl_t *W) { return &W->view; }

static void env_fire(env_t *e) { if (e->stage != 1) e->stage = 1; }
static inline float env_shape(float p, float c) { return p + c * p * (1.f - p); }

static void grain_start(wsl_t *W, grain_t *g, int h, int TN, int self, float pos, float spl, float speed, float ratio, float scatter)
{
    float len = spl * FS, base;
    if (len > TN * .9f) len = TN * .9f;
    if (len < 256.f) len = 256.f;
    g->len = (int)len;
    g->age = 0;
    g->inc = speed * ratio;
    if (self) {
        /* behind the write head: POSITION is how far back, and the splice must not reach the head */
        float back = (pos * .85f + .04f) * TN + (g->inc > 0 ? len * g->inc : 0.f) + rnd_unit(&W->r) * scatter * TN * .4f + h * len * .31f;
        base = (float)W->w - back;
    } else
        base = pos * TN + (rnd_unit(&W->r) * 2.f - 1.f) * scatter * TN * .4f + h * len * .31f;
    while (base < 0) base += (float)TN;
    while (base >= (float)TN) base -= (float)TN;
    g->pos = base;
}

void wsl_render(wsl_t *W, const wsl_patch_t *P, const wsl_ctx_t *c, float *out, int n)
{
    const int16_t *v = P->v;
    float d[WSL_NDST], md[WSL_NDST], src[WSL_NSRC], tg[SM_N];
    int ps[WSL_NSRC * WSL_NDST], pd[WSL_NSRC * WSL_NDST], np = 0, slowpin[WSL_NSRC * WSL_NDST];
    float pa[WSL_NSRC * WSL_NDST];
    int i, k, s, h;
    const float ks = .002f;
    /* ---- the block's constants */
    const float root_note = 48.f + (float)c->root + (float)c->transpose;
    const float pitch_st = (float)(v[WP_PITCH] - 24) + (v[WP_FINE] - 500) / 1000.f;
    const int folder = clampi(v[WP_FOLDER], 0, WF_N - 1);
    const float gl = v[WP_GLIDE] ? tcoef(u_glide(v[WP_GLIDE])) : 1.f;
    const int mrange = v[WP_MRANGE], mwave = v[WP_MWAVE];
    const float mratio = RATIO[clampi(v[WP_MRATIO], 0, WSL_RATIOS - 1)] * px2((v[WP_MDETUNE] - 500) / 500.f / 12.f);
    const float mbase = mrange == WR_FREE ? u_free(v[WP_MRATE]) : u_lfo(v[WP_MRATE]);
    const float ncol = v[WP_NOISE] / (float)WSL_PMAX;
    int gmode[2];
    float up[2], dn[2], gk[2];
    const int g2in = v[WP_G2INPUT];
    /* the reels */
    const int use_sample = v[WP_TAPE] == WT_SAMPLE && c->tape && c->tape_frames > 4096;
    const int TN = use_sample ? c->tape_frames : TAPE_N;
    const int H = clampi(v[WP_HEADS], 0, WSL_HEADS - 1) + 1;
    const float rec = v[WP_RECORD] / (float)WSL_PMAX;
    const int reels = v[WP_RLEVEL] > 0 || (g2in == WI_REELS && v[WP_BALANCE] > 0) || from(P, WS_FOLLOW);
    float ratio[WSL_HEADS], hl[WSL_HEADS], hr[WSL_HEADS];
    const float fatt = tcoef(.005f), frel = tcoef(.15f);
    /* the envelopes */
    float einc[2][2], ecurve[2];
    int ecycle[2], etrig[2];
    /* the pulser, the sequencer, the random */
    const float phz = u_pulse(v[WP_SRATE]), jitter = v[WP_SJITTER] / (float)WSL_PMAX;
    const int slen = clampi(v[WP_SLENGTH], 0, WSL_STEPS - 1) + 1;
    float seqv[WSL_STEPS];
    const int uclock = v[WP_UCLOCK];
    const float uinc = u_urate(v[WP_URATE]) / FS, uslew = tcoef(u_slew(v[WP_USLEW]));
    const float uspread = v[WP_USPREAD] / (float)WSL_PMAX, ubias = (v[WP_UBIAS] - 500) / 500.f;
    const int ulev = LEVELS[clampi(v[WP_ULEVELS], 0, 4)], ulen = clampi(v[WP_ULENGTH], 0, 14) + 2;
    const float uloop = v[WP_ULOOP] / (float)WSL_PMAX, uchance = v[WP_UCHANCE] / (float)WSL_PMAX;
    /* the space */
    float cdel[3];
    const float cfb = .5f + .48f * v[WP_RDECAY] / (float)WSL_PMAX;
    const float oinc = u_orbit(v[WP_ORBIT]) / FS;
    float peak[WSL_MODULES] = {0};

    /* a new patch: it speaks at once (its first pulse now, its first chance taken), and its level is found */
    if (c->trim != W->trim) { W->trim = c->trim; W->measuring = 1; W->windows = 0; W->acc = 0; W->count = 0; W->wpeak = 0; W->pph = .9999f; W->first = 1; }
    for (k = 0; k < 2; k++) {
        const int b = k ? WP_G2MODE : WP_G1MODE;
        gmode[k] = clampi(v[b], 0, WG_N - 1);
        up[k] = tcoef(u_rise(v[b + 2]));
        dn[k] = tcoef(u_fall(v[b + 2]));
        gk[k] = 2.f - 1.9f * v[b + 3] / (float)WSL_PMAX;
    }
    for (h = 0; h < WSL_HEADS; h++) {
        const float pan = H > 1 ? ((float)h / (float)(H - 1) * 2.f - 1.f) * .8f : 0.f;
        ratio[h] = px2(HEADST[h] * v[WP_SPREAD] / (float)WSL_PMAX / 12.f) * (h ? 1.f + .004f * h * (1.f - v[WP_SPREAD] / (float)WSL_PMAX) : 1.f);
        hl[h] = (1.f - pan) * .5f; hr[h] = (1.f + pan) * .5f;
        hl[h] = fsqrt(hl[h]) / fsqrt((float)H) * 1.2f; hr[h] = fsqrt(hr[h]) / fsqrt((float)H) * 1.2f;
    }
    for (k = 0; k < 2; k++) {
        const int b = k ? WP_E2ATT : WP_E1ATT;
        einc[k][0] = 1.f / (u_attack(v[b]) * FS);
        einc[k][1] = 1.f / (u_decay(v[b + 1]) * FS);
        ecurve[k] = (v[b + 2] - 500) / 500.f;
        ecycle[k] = v[b + 3];
        etrig[k] = v[b + 4];
    }
    for (k = 0; k < WSL_STEPS; k++) seqv[k] = (float)seq_semis(P, k, c->scale) / 24.f;
    {
        const float f0 = hz_of(48.f + (float)c->root + (float)c->transpose + (float)(v[WP_RTUNE] - 24));
        for (k = 0; k < 3; k++) {
            float dl = FS / (f0 * CHORD[clampi(v[WP_RCHORD], 0, WC_N - 1)][k]);
            cdel[k] = clampf(dl, 2.f, (float)(COMB_N - 2));
        }
    }
    /* the pins in use: SEQUENCE, STEPPED, SMOOTH and PULSE on PITCH glide with the notes; the rest move it at once */
    for (s = 0; s < WSL_NSRC; s++)
        for (k = 0; k < WSL_NDST; k++)
            if (P->pin[s][k]) {
                ps[np] = s; pd[np] = k; pa[np] = P->pin[s][k] / 100.f;
                slowpin[np] = k == WD_PITCH && (s == WS_SEQ || s == WS_STEPPED || s == WS_SMOOTH || s == WS_PULSE || s == WS_FOLLOW);
                np++;
            }
    for (k = 0; k < WSL_NDST; k++) md[k] = 0;
    for (k = 0; k < WSL_MACROS; k++) md[MACRO[k]] += clampf(c->macro[k], -1.f, 1.f);
    /* the smoothed controls' targets */
    tg[SM_LEVEL] = v[WP_LEVEL] / (float)WSL_PMAX; tg[SM_NLEVEL] = v[WP_NLEVEL] / (float)WSL_PMAX;
    tg[SM_TIMBRE] = v[WP_TIMBRE] / (float)WSL_PMAX; tg[SM_FM] = v[WP_FM] / (float)WSL_PMAX;
    tg[SM_SYM] = (v[WP_SYMMETRY] - 500) / 500.f; tg[SM_AM] = v[WP_AM] / (float)WSL_PMAX;
    tg[SM_WAVE] = v[WP_WAVE] * 3.f / WSL_PMAX; tg[SM_BAL] = v[WP_BALANCE] / (float)WSL_PMAX;
    tg[SM_RLEVEL] = v[WP_RLEVEL] / (float)WSL_PMAX; tg[SM_RESON] = v[WP_RESON] / (float)WSL_PMAX;
    { const float x = v[WP_XLEVEL] / (float)WSL_PMAX; tg[SM_XLEVEL] = x * x * 2.f; }
    tg[SM_OPEN1] = v[WP_G1OPEN] / (float)WSL_PMAX; tg[SM_OPEN2] = v[WP_G2OPEN] / (float)WSL_PMAX;
    tg[SM_MLEVEL] = v[WP_MLEVEL] / (float)WSL_PMAX; tg[SM_SMEAR] = v[WP_SMEAR] / (float)WSL_PMAX;
    tg[SM_DEPTH] = v[WP_DEPTH] / (float)WSL_PMAX;
    if (W->glided < -100.f) W->glided = root_note + pitch_st;

    for (i = 0; i < n; i++) {
        float slow = 0.f, p, g1in, g2x, g1 = 0, g2 = 0, rl = 0, rr = 0, L, R, dry;
        int pulse = 0, utick = 0;
        for (k = 0; k < SM_N; k++) W->sm[k] += (tg[k] - W->sm[k]) * ks;
        /* ---- the sources (as they were a sample ago) and the destinations */
        src[WS_MOD] = W->mod;
        src[WS_ENV1] = env_shape(W->e[0].p, ecurve[0]);
        src[WS_ENV2] = env_shape(W->e[1].p, ecurve[1]);
        src[WS_SMOOTH] = W->smooth;
        src[WS_STEPPED] = W->stepped;
        src[WS_SEQ] = seqv[W->step % slen];
        src[WS_PULSE] = W->gate;
        src[WS_NOISE] = W->noise;
        src[WS_FOLLOW] = W->follow;
        src[WS_PRINCIPAL] = W->last;
        for (k = 0; k < WSL_NDST; k++) d[k] = md[k];
        for (k = 0; k < np; k++) {
            const float x = src[ps[k]] * pa[k];
            if (slowpin[k]) slow += x; else d[pd[k]] += x;
        }
        /* ---- the pulser: the steps, the envelopes, the random's clock */
        W->pph += phz * px2(clampf(d[WD_RATE], -1.f, 1.f) * 3.f) / FS / W->pjit;
        if (W->pph >= 1.f) {
            W->pph -= (float)(int)W->pph;
            pulse = 1;
            W->pulses++;
            W->step = (W->step + 1) % slen;
            W->pjit = 1.f + jitter * (rnd_unit(&W->r) - .5f) * 1.5f;
            if (W->pjit < .3f) W->pjit = .3f;
        }
        W->gate = W->pph < .5f ? 1.f : 0.f;
        if (uclock == WU_FREE) { W->uph += uinc; if (W->uph >= 1.f) { W->uph -= 1.f; utick = 1; } }
        else utick = pulse;
        if (utick) {
            float x;
            if (rnd_unit(&W->r) < uloop) x = W->mem[W->mem_at % ulen];
            else {
                x = clampf(ubias + uspread * (rnd_unit(&W->r) * 2.f - 1.f), -1.f, 1.f);
                if (ulev) x = (float)(int)((x + 1.f) * .5f * (ulev - 1) + .5f) / (float)(ulev - 1) * 2.f - 1.f;
                W->mem[W->mem_at % ulen] = x;
            }
            W->stepped = x;
            W->mem_at = (W->mem_at + 1) % ulen;
            /* (chance, but never a long drought: the fourth miss in a row is a hit) */
            if (rnd_unit(&W->r) < uchance || W->first || W->misses >= 3) {
                for (k = 0; k < 2; k++) if (etrig[k] == WE_CHANCE) env_fire(&W->e[k]);
                W->misses = 0;
            } else W->misses++;
            W->first = 0;
        }
        W->smooth += (W->stepped - W->smooth) * uslew;
        if (pulse)
            for (k = 0; k < 2; k++)
                if (etrig[k] == WE_PULSE || (etrig[k] == WE_HALF && !(W->pulses & 1)) || (etrig[k] == WE_QUARTER && !(W->pulses & 3))) env_fire(&W->e[k]);
        for (k = 0; k < 2; k++) {
            env_t *e = &W->e[k];
            if (!e->stage && ecycle[k]) e->stage = 1;
            if (e->stage == 1) { e->p += einc[k][0]; if (e->p >= 1.f) { e->p = 1.f; e->stage = 2; } }
            else if (e->stage == 2) { e->p -= einc[k][1]; if (e->p <= 0.f) { e->p = 0.f; e->stage = ecycle[k] ? 1 : 0; } }
        }
        /* ---- the principal's pitch (gliding), then the modulator (it may be locked to it) */
        W->glided += (root_note + pitch_st + slow * 24.f - W->glided) * gl;
        {
            const float fbase = hz_of(W->glided);
            float mhz, dt, t;
            const float mr = clampf(d[WD_MODRATE], -1.5f, 1.5f) * 4.f;
            mhz = mrange == WR_HIGH ? fbase * mratio * px2(mr * .25f) : mbase * px2(mr);
            dt = clampf(mhz / FS, 0.f, .45f);
            W->mph = wrap1(W->mph + dt);
            t = W->mph;
            switch (mwave) {
            case WW_SINE: W->mod = tsin(t); break;
            case WW_TRI: W->mod = 1.f - 4.f * fab(wrap1(t + .25f) - .5f); break;
            case WW_SAW: W->mod = 2.f * t - 1.f - (mrange != WR_LOW ? blep(t, dt) : 0.f); break;
            default: W->mod = (t < .5f ? 1.f : -1.f) + (mrange != WR_LOW ? blep(t, dt) - blep(wrap1(t + .5f), dt) : 0.f); break;
            }
        }
        /* ---- the noise: white to pink to red */
        {
            const float w = rnd_unit(&W->r) * 2.f - 1.f;
            float pink, nz;
            W->b0 = .99765f * W->b0 + w * .0990460f;
            W->b1 = .96300f * W->b1 + w * .2965164f;
            W->b2 = .57000f * W->b2 + w * 1.0526913f;
            pink = (W->b0 + W->b1 + W->b2 + w * .1848f) * .22f;
            W->red += (w - W->red) * .025f;
            nz = ncol < .5f ? w + (pink - w) * ncol * 2.f : pink + (W->red * 4.f - pink) * (ncol - .5f) * 2.f;
            W->noise = clampf(nz, -1.5f, 1.5f);
        }
        /* ---- the principal: phase-modulated, shaped, folded (ADAA), ring-modulated */
        {
            const float note = W->glided + d[WD_PITCH] * 24.f;
            const float f = clampf(hz_of(note), 1.f, 16000.f), dt = f / FS;
            const float fm = clampf(W->sm[SM_FM] + d[WD_FM], 0.f, 1.f), idx = fm * fm * 1.6f;
            const float tim = clampf(W->sm[SM_TIMBRE] + d[WD_TIMBRE], 0.f, 1.f);
            const float sym = clampf(W->sm[SM_SYM] + d[WD_SYMMETRY], -1.6f, 1.6f) * .9f;
            float x, y, Fx;
            W->ph = wrap1(W->ph + dt);
            x = wave_at(W->ph + idx * W->mod, clampf(W->sm[SM_WAVE], 0.f, 3.f), dt < .45f ? dt : .45f);
            x = x * (1.f + 7.f * tim * tim) + sym;
            Fx = fold_F(folder, x);
            y = fab(x - W->x1) > 1e-4f ? (Fx - W->F1) / (x - W->x1) : fold_f(folder, .5f * (x + W->x1));
            W->x1 = x; W->F1 = Fx;
            /* (no DC: SYMMETRY leaves an offset) */
            W->dcy = y - W->dcx + .9989f * W->dcy; W->dcx = y;
            y = W->dcy;
            y *= (1.f - W->sm[SM_AM]) + W->sm[SM_AM] * W->mod;
            p = W->last = y;
            if (fab(y) > peak[WSL_PRINCIPAL]) peak[WSL_PRINCIPAL] = fab(y);
        }
        if (fab(W->mod) * (W->sm[SM_MLEVEL] + .2f) > peak[WSL_MODULATOR]) peak[WSL_MODULATOR] = fab(W->mod) * (W->sm[SM_MLEVEL] + .2f);
        /* ---- the reels */
        if (reels) {
            const float speed = clampf(u_speed(v[WP_SPEED]) + d[WD_SPEED], -4.f, 4.f);
            float pos = v[WP_POSITION] / (float)WSL_PMAX + d[WD_POSITION] * .5f;
            const float spl = u_splice(clampf(v[WP_SPLICE] / (float)WSL_PMAX + d[WD_SPLICE], 0.f, 1.f));
            const float scat = v[WP_SCATTER] / (float)WSL_PMAX;
            pos = wrap1(pos);
            for (h = 0; h < H; h++)
                for (k = 0; k < 2; k++) {
                    grain_t *g = &W->g[h][k];
                    float win, a, b;
                    long i0;
                    float fr;
                    if (!g->len || g->age >= g->len) {
                        const int fresh = !g->len;
                        grain_start(W, g, h, TN, !use_sample, pos, spl, speed, ratio[h], scat);
                        if (fresh && k) g->age = g->len / 2;
                    }
                    if (g->pos >= TN || g->pos < 0) { g->pos -= (double)TN * (double)(long)(g->pos / TN); if (g->pos < 0) g->pos += TN; }
                    i0 = (long)g->pos; fr = (float)(g->pos - (double)i0);
                    win = .5f - .5f * tsin((float)g->age / (float)g->len + .25f);
                    if (use_sample) {
                        const long i1 = i0 + 1 < TN ? i0 + 1 : 0;
                        a = c->tape[i0 * 2] + fr * (c->tape[i1 * 2] - c->tape[i0 * 2]);
                        b = c->tape[i0 * 2 + 1] + fr * (c->tape[i1 * 2 + 1] - c->tape[i0 * 2 + 1]);
                    } else {
                        const long i1 = i0 + 1 < TN ? i0 + 1 : 0;
                        a = b = W->tape[i0] + fr * (W->tape[i1] - W->tape[i0]);
                    }
                    win *= 1.f / 32768.f;
                    rl += a * win * hl[h]; rr += b * win * hr[h];
                    g->pos += g->inc;
                    g->age++;
                }
            for (k = 0; k < 2; k++) {   /* (no DC: a tape crawling or stopped) */
                const float x = k ? rr : rl;
                W->rdy[k] = x - W->rdx[k] + .9995f * W->rdy[k]; W->rdx[k] = x;
            }
            rl = W->rdy[0]; rr = W->rdy[1];
            {
                const float x = (fab(rl) + fab(rr)) * .5f;
                W->follow += (x - W->follow) * (x > W->follow ? fatt : frel);
            }
            if (W->follow > peak[WSL_REELS]) peak[WSL_REELS] = W->follow * 2.f;
        } else W->follow *= .999f;
        /* ---- the gates */
        g1in = p * W->sm[SM_LEVEL] + W->noise * W->sm[SM_NLEVEL];
        switch (g2in) {
        case WI_MODULATOR: g2x = W->mod * W->sm[SM_MLEVEL]; break;
        case WI_NOISE: g2x = W->noise; break;
        case WI_REELS: g2x = (rl + rr) * .5f * 1.5f; break;
        case WI_PRINCIPAL: g2x = p; break;
        default: g2x = p * W->mod; break;
        }
        for (k = 0; k < 2; k++) {
            const float ctl = clampf((k ? W->sm[SM_OPEN2] : W->sm[SM_OPEN1]) + d[WD_GATE1 + k], 0.f, 1.f);
            float s2 = W->vac[k], x = k ? g2x : g1in, y;
            s2 += (ctl - s2) * (ctl > s2 ? up[k] : dn[k] * (.2f + .8f * s2));
            W->vac[k] = s2;
            if (gmode[k] == WG_VCA) y = x * s2 * s2;
            else {
                const float gi = s2 * 1024.f;
                const int j = (int)gi;
                const float g = j >= 1024 ? GT[1024] : GT[j] + (gi - (float)j) * (GT[j + 1] - GT[j]);
                const float a1 = 1.f / (1.f + g * (g + gk[k]));
                const float v3 = x - W->ic2[k], v1 = a1 * W->ic1[k] + g * a1 * v3, v2 = W->ic2[k] + g * v1;
                W->ic1[k] = 2.f * v1 - W->ic1[k]; W->ic2[k] = 2.f * v2 - W->ic2[k];
                y = gmode[k] == WG_BOTH ? v2 * s2 : v2;
            }
            if (k) g2 = y; else g1 = y;
        }
        if (W->vac[0] > peak[WSL_GATES]) peak[WSL_GATES] = W->vac[0];
        if (W->vac[1] > peak[WSL_GATES]) peak[WSL_GATES] = W->vac[1];
        {
            const float b = W->sm[SM_BAL], b1 = b < .5f ? 1.f : 2.f * (1.f - b), b2 = b > .5f ? 1.f : 2.f * b;
            dry = g1 * b1 + g2 * b2;
        }
        L = dry + rl * W->sm[SM_RLEVEL];
        R = dry + rr * W->sm[SM_RLEVEL];
        /* ---- SELF: the voice written to its own tape (frozen while RECORD is off) */
        if (!use_sample && rec > 0.f) {
            const float in = sat((L + R) * .5f + p * .5f * (1.f - W->sm[SM_LEVEL])), old = W->tape[W->w] * (1.f / 32768.f);
            const float y = sat(old * (1.f - rec * .6f) + in * rec);
            W->tape[W->w] = (int16_t)(y * 32000.f);
            if (++W->w >= TAPE_N) W->w = 0;
        }
        /* ---- stopped: the voice and the reels let go (over 30 ms), the space rings on */
        W->run += ((c->stopped ? 0.f : 1.f) - W->run) * (1.f / (.03f * FS));
        L *= W->run; R *= W->run;
        /* ---- the space: the resonator, the smear, the orbit */
        if (W->sm[SM_RESON] > .001f) {
            const float m = (L + R) * .5f;
            float res = 0.f;
            for (k = 0; k < 3; k++) {
                float at = (float)W->cw - cdel[k], y, fr;
                int j;
                if (at < 0) at += COMB_N;
                j = (int)at; fr = at - (float)j;
                y = W->comb[k][j & (COMB_N - 1)] + fr * (W->comb[k][(j + 1) & (COMB_N - 1)] - W->comb[k][j & (COMB_N - 1)]);
                W->cdamp[k] += (y - W->cdamp[k]) * .45f;
                W->comb[k][W->cw] = sat(m * .35f + W->cdamp[k] * cfb);
                res += y;
            }
            W->cw = (W->cw + 1) & (COMB_N - 1);
            res *= W->sm[SM_RESON] * .5f;
            L += res; R += res;
        }
        {
            const float sm = clampf(W->sm[SM_SMEAR] + d[WD_SMEAR], 0.f, 1.f);
            if (sm > .002f) {
                const float g = .5f + .2f * sm;
                for (k = 0; k < 2; k++) {
                    float x = k ? R : L;
                    int a;
                    for (a = 0; a < 4; a++) {
                        float *buf = W->ap[k][a];
                        int *pw = &W->apw[k][a];
                        const float dl = buf[*pw], o = dl - g * x;
                        buf[*pw] = x + g * o;
                        if (++*pw >= APL[k][a]) *pw = 0;
                        x = o;
                    }
                    if (k) R = R + (x - R) * sm; else L = L + (x - L) * sm;
                }
            }
        }
        {
            const float dep = W->sm[SM_DEPTH];
            W->oph = wrap1(W->oph + oinc);
            if (dep > .002f) {
                const float ang = tsin(W->oph) * dep, front = tsin(W->oph + .25f);
                const float far = (1.f - front) * .5f * dep;
                float y[2];
                W->dop[0][W->dw] = L; W->dop[1][W->dw] = R;
                for (k = 0; k < 2; k++) {
                    float at = (float)W->dw - (6.f + 40.f * dep * (1.f + (k ? -ang : ang)) * .5f), fr;
                    int j;
                    if (at < 0) at += DOP_N;
                    j = (int)at; fr = at - (float)j;
                    y[k] = W->dop[k][j & (DOP_N - 1)] + fr * (W->dop[k][(j + 1) & (DOP_N - 1)] - W->dop[k][j & (DOP_N - 1)]);
                    W->far[k] += (y[k] - W->far[k]) * (1.f - far * .85f);
                    y[k] = W->far[k] * (1.f - far * .4f);
                }
                W->dw = (W->dw + 1) & (DOP_N - 1);
                L = y[0] * (1.f - (ang > 0 ? ang : 0) * .8f);
                R = y[1] * (1.f + (ang < 0 ? ang : 0) * .8f);
            }
        }
        /* ---- the level: found while a new patch is played into, then held (and brought down at the ceiling) */
        if (W->measuring) {
            W->acc += (double)(L * L + R * R);
            W->count += 2;
            if (fab(L) > W->wpeak) W->wpeak = fab(L);
            if (fab(R) > W->wpeak) W->wpeak = fab(R);
            if (W->count >= 2 * (int)(1.2f * FS)) {
                const float rms = fsqrt((float)(W->acc / W->count));
                if (rms > 2e-4f || W->windows >= 4) {
                    float g = rms > 2e-4f ? .1f / rms : 1.f;
                    if (W->wpeak * g > .7f) g = .7f / W->wpeak;   /* (sparse pings: never pushed past the ceiling) */
                    W->gain_to = clampf(g, .1f, 6.f); W->measuring = 0;
                }
                W->windows++;
                W->acc = 0; W->count = 0; W->wpeak = 0;
            }
        }
        W->gain += (W->gain_to - W->gain) * .0005f;
        /* (and held under a ceiling: a patch that grows after it was measured -- a tape accruing, a bloom -- is
           brought down slowly, never up) */
        W->lt += ((L * L + R * R) * .5f * W->gain * W->gain - W->lt) * .00003f;
        if (!W->measuring && W->lt > .04f && W->gain_to > .05f) W->gain_to *= .999995f;
        L *= W->gain * W->sm[SM_XLEVEL]; R *= W->gain * W->sm[SM_XLEVEL];
        if ((fab(L) > 1.3f || fab(R) > 1.3f) && W->gain_to > .1f) W->gain_to *= .9995f;
        L = sat(L); R = sat(R);
        if (!(L == L) || !(R == R)) { L = R = 0.f; memset(W->ic1, 0, sizeof W->ic1); memset(W->ic2, 0, sizeof W->ic2); W->x1 = W->F1 = 0; W->dcx = W->dcy = 0; }
        out[i * 2] = L; out[i * 2 + 1] = R;
        if (fab(L) > peak[WSL_SPACE]) peak[WSL_SPACE] = fab(L);
        if (fab(R) > peak[WSL_SPACE]) peak[WSL_SPACE] = fab(R);
    }
    /* ---- what the screen shows */
    peak[WSL_ENVELOPES] = src[WS_ENV1] > src[WS_ENV2] ? src[WS_ENV1] : src[WS_ENV2];
    peak[WSL_RANDOM] = fab(W->smooth);
    peak[WSL_SEQUENCER] = W->gate;
    for (k = 0; k < WSL_MODULES; k++) {
        const float x = clampf(peak[k], 0.f, 1.f);
        W->meter[k] = x > W->meter[k] ? x : W->meter[k] * .85f;
        W->view.module[k] = W->meter[k];
    }
    for (k = 0; k < WSL_NSRC; k++) W->view.src[k] = clampf(src[k], -1.f, 1.f);
    W->view.gate[0] = W->vac[0]; W->view.gate[1] = W->vac[1];
    W->view.env[0] = src[WS_ENV1]; W->view.env[1] = src[WS_ENV2];
    for (h = 0; h < WSL_HEADS; h++) {
        const grain_t *g = &W->g[h][W->g[h][0].age * 2 < W->g[h][0].len ? 0 : 1];
        W->view.head[h] = reels && h < H && g->len ? (float)(g->pos / TN) : -1.f;
    }
    W->view.splice = clampf(u_splice(v[WP_SPLICE] / (float)WSL_PMAX) * FS / (float)TN, 0.f, 1.f);
    W->view.mem_len = ulen; W->view.mem_at = W->mem_at;
    for (k = 0; k < 16; k++) W->view.memory[k] = W->mem[k];
    W->view.step = W->step % slen;
    W->view.orbit = W->oph;
    W->view.out = W->meter[WSL_SPACE];
}
