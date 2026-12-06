/* SPDX-License-Identifier: GPL-3.0-only
 * LILLIPUT, a GRANOLA engine (docs/GRANOLA.md): the owner's no-input mixer for the M-VAVE FM-1 (mvave-liliput, after
 * Igor Vasiliev's NoInputMixer), brought to the Brick with eight channels where the FM-1 has six. One LILLIPUT is one
 * GRANOLA track: eight channels feeding back into themselves and each other through tubes, op-amps, filters and
 * brickwall limiters, two send and two return buses, a rack of nine effect slots (one per channel, one on the output).
 *
 * The DSP is Lilliput's own, in the same fixed point (Q15 samples, integer coefficients), a sample at a time: no float,
 * no library. Each GRANOLA track that plays LILLIPUT has its own instance (lil_t), so nothing here is global but the
 * tables and the recipes.
 *
 * A channel, left to right:
 *   input selector -> + noise -> GAIN -> tube -> FOLD -> op-amp (overload protection) -> HIGH, LOW -> middle filter ->
 *   brickwall limiter (its look-ahead is the loop's pitch) -> SEND 1, SEND 2 -> LEVEL -> insert -> PAN -> mix bus
 * The output: the mix bus, the two returns, slot 9 as its insert, the main level (trimmed so patches come out alike).
 * GRANOLA's track does the rest: its filter, LEVEL, PAN, the master DELAY and REVERB sends (the reverb stands for
 * Lilliput's SPACE), the COMPRESSOR. */
#pragma once
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

#define LIL_NCH 8
#define LIL_NSLOT 9                 /* a slot a channel, then the output's */
#define LIL_SLOT_OUT 8
#define LIL_PMAX 1000               /* the continuous parameters: 0 .. 1000 */
#define LIL_LVL_MAX 721             /* LEVEL: tenths of a dB, 1 = -60.0 dB .. 601 = 0 dB .. 721 = +12.0 dB; 0 off */
#define LIL_LVL_0DB 601
#define LIL_PAN_MAX 50              /* PAN: -50 (left) .. 50 (right) */
#define LIL_NMSLOT 8                /* each channel's modulation slots */

/* the input selector: what makes the loop */
enum { LIL_SRC_PRE, LIL_SRC_POST, LIL_SRC_MIXL, LIL_SRC_MIXR, LIL_SRC_SND1, LIL_SRC_SND2, LIL_SRC_RET1, LIL_SRC_RET2,
       LIL_SRC_NONE, LIL_SRC_CH1, LIL_SRC_N = LIL_SRC_CH1 + LIL_NCH };
/* a slot's input and output */
enum { LIL_FI_NON, LIL_FI_INS, LIL_FI_SEN1, LIL_FI_SEN2, LIL_FI_PREV, LIL_FI_N };
enum { LIL_FO_NON, LIL_FO_RET1, LIL_FO_RET2, LIL_FO_N };
/* the middle filter */
enum { LIL_MT_PEAK, LIL_MT_NOTCH, LIL_MT_BAND, LIL_MT_N };

typedef struct { uint8_t shape, rate, mode, fade; } lil_lfo_t;
typedef struct { uint8_t src, dst; int8_t amt; } lil_mslot_t;
typedef struct { lil_lfo_t lfo[2]; lil_mslot_t s[LIL_NMSLOT]; } lil_mod_t;

typedef struct {
    int16_t src;                    /* LIL_SRC_* */
    int16_t gain;                   /* the preamp: 0 .. +48 dB */
    int16_t noise;                  /* 0 off, then -90 .. -18 dB (GEIGER: its clicks' rate) */
    int16_t ntype;                  /* WHITE, PINK, RED, CRACKLE, GEIGER, HUM */
    int16_t tube, tmode;            /* 12AX7 .. 300B; LINEAR, SATURATED, SPIRAL, DENSITY, FUZZ, HARD CLIP */
    int16_t opamp;                  /* TL072 .. CA3140 */
    int16_t fold;                   /* the wavefolder: 0 off, then x 1 .. x 16 */
    int16_t over;                   /* PROTECT: the overload protection's threshold, 0.5 .. 16 x full scale */
    int16_t lim;                    /* LIMIT: the limiter's speed, fast (short look-ahead, high) .. slow (low) */
    int16_t ftype;                  /* HIGH and LOW as shelves (0) or cuts (1) */
    int16_t high, low;              /* shelf: 500 flat, -15 .. +15 dB; cut: 1000 open */
    int16_t mtype;                  /* LIL_MT_* */
    int16_t mgain;                  /* MID: peak 500 flat, -18 .. +18 dB; notch, band-pass: wide .. narrow */
    int16_t mfreq;                  /* FREQ: 30 Hz .. 16 kHz */
    int16_t level;                  /* 0 off, then tenths of a dB from -60 */
    int16_t pan;                    /* -LIL_PAN_MAX .. LIL_PAN_MAX */
    int16_t send1, send2;           /* 0 off, -60 .. +6 dB */
    uint8_t mute, mainmix;          /* mainmix 0: nothing to the mix bus (the sends still fed) */
    lil_mod_t mod;                  /* its two LFOs and eight slots (drawn with the patch, never shown) */
} lil_ch_t;
typedef struct {
    int16_t fx, p1, p2, pres;       /* the effect, its two parameters, how much of it is heard */
    uint8_t lofi, bypass, in, out;  /* LIL_FI_*, LIL_FO_* */
} lil_slot_t;
typedef struct {
    int16_t ret1, ret2;             /* the returns: 0 off, -60 .. +6 dB */
    int16_t level;                  /* the main level: -30 .. +30 dB (500: 0 dB) */
    int16_t rsv;
} lil_out_t;
typedef struct {
    lil_ch_t ch[LIL_NCH];
    lil_slot_t slot[LIL_NSLOT];
    lil_out_t out;
    int16_t family;                 /* the recipe it was drawn from */
    int16_t space;                  /* the recipe's SPACE MIX (0 .. 1000): GRANOLA's reverb send */
} lil_patch_t;

/* GRANOLA's LFOs on a LILLIPUT track: offsets on every channel at once (Lilliput's MACRO ALL), in PMAX units */
enum { LIL_MAC_GAIN, LIL_MAC_LIMIT, LIL_MAC_FREQ, LIL_MAC_MID, LIL_MAC_PROTECT, LIL_MAC_SEND1, LIL_MAC_SEND2,
       LIL_MAC_NOISE, LIL_MAC_FOLD, LIL_MACROS };

/* ---- the patches (the recipes: patch draws, deterministic for a seed) */
int lil_families(void);
const char *lil_family_name(int fam);
/* a new patch from recipe `fam` (-1: any); returns the recipe */
int lil_draw(lil_patch_t *p, uint32_t seed, int fam);
/* channel c drawn anew: input, voice, filters, sends, slot, motion, fader and pan (its mute kept) */
void lil_draw_channel(lil_patch_t *p, int c, uint32_t seed);
/* a variation in its recipe, amount 0 .. 1000: some channels drawn anew (the more, the sharper), the others
   nudged; sometimes, the sharper the likelier, a whole new patch of the recipe */
void lil_vary(lil_patch_t *p, uint32_t seed, int amount);
/* every channel at rest: a quiet voice, its level down, nothing connected */
void lil_plain(lil_patch_t *p);
/* a patch read from a session: every value in its range */
void lil_check(lil_patch_t *p);
const char *lil_src_name(int src);
const char *lil_fx_name(int fx);
const char *lil_mt_name(int mt);

/* ---- the units, as the screen shows them */
int32_t lil_gain_db10(int32_t v);     /* GAIN: dB x 10 */
int32_t lil_lim_us(int32_t v);        /* LIMIT: the look-ahead, microseconds */
int32_t lil_freq_hz(int32_t v);       /* FREQ: Hz */
int32_t lil_mid_db10(int32_t v);      /* MID on a peak: dB x 10 */
int32_t lil_mid_q10(int32_t v);       /* MID on a notch or band-pass: its Q x 10 */
int32_t lil_over_x100(int32_t v);     /* PROTECT: x full scale, x 100 */
int32_t lil_send_db10(int32_t v);     /* a SEND: dB x 10 (v > 0) */
int32_t lil_level_db10(int32_t v);    /* LEVEL: dB x 10 (v > 0) */

/* ---- the sound */
typedef struct lil lil_t;
size_t lil_size(void);                /* bytes for an instance (~330 KiB: its limiters' and slots' lines) */
void lil_init(lil_t *L, uint32_t seed);   /* from silence */
/* frames of stereo (interleaved floats, added to nothing: written) from the patch as it is now. `macro`: the LFOs'
 * offsets (or NULL). `trim`: a serial -- changed, the patch is new, and is played into for its first seconds: a loop
 * still silent has its GAIN raised until it sings, then the main level set so that it comes out as loud as any; after
 * that a guard brings the main level down while the output holds at its ceiling. */
void lil_render(lil_t *L, const lil_patch_t *p, const int16_t *macro, uint32_t trim, float *out, int frames);
/* what the screen shows: each channel's level (0 .. 1), whether it is in the patch (nothing of it reaches anything:
 * 0), and its parameters as the sound has them (moved by its motion, the LFOs and the trim) */
float lil_meter(const lil_t *L, int c);
int lil_alive(const lil_t *L, int c);
const lil_ch_t *lil_now(const lil_t *L, int c);
float lil_out_meter(const lil_t *L);
/* The track stopped: the mix and the sends fall silent over 25 ms and the send effects ring out; the loops sing on
 * inside, so it wakes as it was. */
void lil_stopped(lil_t *L, int stopped);

#ifdef __cplusplus
}
#endif
