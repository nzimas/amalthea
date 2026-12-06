/* SPDX-License-Identifier: GPL-3.0-only
 * WEASEL, a GRANOLA engine (docs/GRANOLA.md): a West Coast modular voice in the spirit of an Easel, bent towards
 * acousmatic work. One WEASEL is one GRANOLA track. Eight modules, always connected the same way, and a pin matrix
 * that sets what moves what:
 *
 *   PRINCIPAL  the complex oscillator: a sine .. square core, phase-modulated and ring-modulated by the MODULATOR,
 *              through a wavefolder (SOFT, HARD, or BUCHLA's five uneven cells), antialiased by its antiderivative
 *   MODULATOR  a second oscillator, an LFO or an audio-rate partner locked to a ratio of the PRINCIPAL; and a noise
 *   GATES      two low-pass gates: a vactrol model (quick to open, slow and slower to close) driving a 2-pole filter,
 *              a VCA, or both. GATE 1 hears the PRINCIPAL (and the noise), GATE 2 one of five inputs
 *   REELS      tape: up to four heads, each a pair of overlapping splices read at any speed either way, over the
 *              track's sample, or over the voice's own recording (SELF: a tape loop written as it plays)
 *   ENVELOPES  two function generators (attack, decay, curve), fired by the pulse or by chance, or cycling
 *   RANDOM     the source of uncertainty: a stepped and a smoothed random, with a memory that can replay itself
 *   SEQUENCER  a pulser and five steps, free or in the key
 *   SPACE      three tuned combs (UNISON, FIFTH, OCTAVES, BELL), a smearing diffusion, and an orbit (pan, distance,
 *              Doppler)
 *
 * Every parameter is one integer, 0 .. WSL_PMAX for the continuous ones, an index for the stepped ones. The
 * patches are drawn from recipes (wsl_draw), deterministically for a seed. The sound is floating point, a sample at a
 * time, with nothing from any library -- not even <math.h>. Each GRANOLA track that plays WEASEL has its own
 * instance (wsl_t). */
#pragma once
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

#define WSL_PMAX 1000
#define WSL_RATE 44100

enum {
    WSL_PRINCIPAL, WSL_MODULATOR, WSL_GATES, WSL_REELS, WSL_ENVELOPES, WSL_RANDOM, WSL_SEQUENCER, WSL_SPACE, WSL_MODULES
};

/* the parameters, module by module (saved by number: append only, within a module's run) */
enum {
    /* PRINCIPAL */
    WP_PITCH, WP_FINE, WP_WAVE, WP_TIMBRE, WP_SYMMETRY, WP_FOLDER, WP_FM, WP_AM, WP_GLIDE, WP_LEVEL,
    /* MODULATOR */
    WP_MRANGE, WP_MRATE, WP_MRATIO, WP_MDETUNE, WP_MWAVE, WP_MLEVEL, WP_NOISE, WP_NLEVEL,
    /* GATES */
    WP_G1MODE, WP_G1OPEN, WP_G1RESP, WP_G1COLOUR, WP_G2MODE, WP_G2OPEN, WP_G2RESP, WP_G2COLOUR, WP_G2INPUT, WP_BALANCE,
    /* REELS */
    WP_TAPE, WP_SPEED, WP_POSITION, WP_SPLICE, WP_SCATTER, WP_HEADS, WP_SPREAD, WP_RECORD, WP_RLEVEL,
    /* ENVELOPES */
    WP_E1ATT, WP_E1DEC, WP_E1SHAPE, WP_E1CYCLE, WP_E1TRIG, WP_E2ATT, WP_E2DEC, WP_E2SHAPE, WP_E2CYCLE, WP_E2TRIG,
    /* RANDOM */
    WP_UCLOCK, WP_URATE, WP_USLEW, WP_USPREAD, WP_UBIAS, WP_ULEVELS, WP_ULOOP, WP_ULENGTH, WP_UCHANCE,
    /* SEQUENCER */
    WP_SRATE, WP_SLENGTH, WP_S1, WP_S2, WP_S3, WP_S4, WP_S5, WP_SRANGE, WP_SQUANT, WP_SJITTER,
    /* SPACE */
    WP_RESON, WP_RTUNE, WP_RDECAY, WP_RCHORD, WP_SMEAR, WP_ORBIT, WP_DEPTH, WP_XLEVEL,
    WSL_NPARAM
};

/* the stepped parameters' choices */
enum { WF_SOFT, WF_HARD, WF_BUCHLA, WF_N };
enum { WR_LOW, WR_HIGH, WR_FREE, WR_N };
enum { WW_SINE, WW_TRI, WW_SAW, WW_SQUARE, WW_N };
enum { WG_LOWPASS, WG_VCA, WG_BOTH, WG_N };
enum { WI_MODULATOR, WI_NOISE, WI_REELS, WI_PRINCIPAL, WI_RING, WI_N };
enum { WT_SAMPLE, WT_SELF, WT_N };
enum { WE_PULSE, WE_HALF, WE_QUARTER, WE_CHANCE, WE_NONE, WE_N };
enum { WU_PULSE, WU_FREE, WU_N };
enum { WQ_FREE, WQ_KEY, WQ_N };
enum { WC_UNISON, WC_FIFTH, WC_OCTAVES, WC_BELL, WC_N };
#define WSL_RATIOS 12
#define WSL_STEPS 5
#define WSL_HEADS 4

/* the pin matrix: what moves (the sources), what is moved (the destinations), by -100 .. 100 */
enum { WS_MOD, WS_ENV1, WS_ENV2, WS_SMOOTH, WS_STEPPED, WS_SEQ, WS_PULSE, WS_NOISE, WS_FOLLOW, WS_PRINCIPAL, WSL_NSRC };
enum { WD_PITCH, WD_FM, WD_TIMBRE, WD_SYMMETRY, WD_MODRATE, WD_GATE1, WD_GATE2, WD_SPEED, WD_POSITION, WD_SPLICE,
       WD_SMEAR, WD_RATE, WSL_NDST };
/* GRANOLA's LFOs on a WEASEL track: offsets on these destinations (-1 .. 1 each) */
#define WSL_MACROS 9

typedef struct {
    int16_t v[WSL_NPARAM];
    int8_t pin[WSL_NSRC][WSL_NDST];
    int16_t family;     /* the recipe it was drawn from */
    int16_t space;      /* the recipe's space (0 .. 1000): GRANOLA's reverb send */
} wsl_patch_t;

/* ---- the parameters, as the screen shows them */
const char *wsl_module_name(int m);
int wsl_module_params(int m, int *list);    /* its parameters in order (up to 10); returns the count */
int wsl_param_module(int p);
const char *wsl_param_name(int p);
int wsl_param_steps(int p);                 /* 0: continuous (0 .. WSL_PMAX); else the count of choices */
int wsl_param_centred(int p);               /* its bar grows from the middle */
int wsl_param_max(int p);                   /* WSL_PMAX, or the steps less one */
/* a value as the screen shows it (`p`, when given, for what it depends on: the RANGE a RATE is in, the STEPS' notes) */
void wsl_param_text(const wsl_patch_t *p, int param, int v, char *out, int size);
const char *wsl_src_name(int s);
const char *wsl_dst_name(int d);
int wsl_src_module(int s);                  /* the module a source comes from */
int wsl_dst_module(int d);                  /* the module a destination belongs to */
int wsl_macro_dst(int m);                   /* the destination GRANOLA's LFO macro m moves */
const char *wsl_macro_name(int m);

/* ---- the patches (the recipes) */
int wsl_families(void);
const char *wsl_family_name(int fam);
int wsl_draw(wsl_patch_t *p, uint32_t seed, int fam);           /* a new patch from recipe fam (-1: any) */
void wsl_draw_module(wsl_patch_t *p, int module, uint32_t seed); /* one module drawn anew, in its recipe's manner */
void wsl_draw_pins(wsl_patch_t *p, uint32_t seed);              /* the pins drawn anew, in its recipe's manner */
void wsl_vary(wsl_patch_t *p, uint32_t seed, int amount);      /* a variation in its recipe: amount 0 .. 1000 (a new draw) */
void wsl_check(wsl_patch_t *p);                                 /* every value in its range (a session read) */
void wsl_plain(wsl_patch_t *p);                                 /* the defaults, nothing patched */
/* the principal's wave as the patch has it (phase 0 .. 1), for the screen: -1 .. 1 */
float wsl_principal_shape(const wsl_patch_t *p, float phase);

/* ---- the sound */
typedef struct wsl wsl_t;
typedef struct {
    int root;                     /* the session key's root, 0 = C */
    uint16_t scale;               /* its scale, a mask of semitones above the root */
    int transpose;                /* semitones (the track's TUNE and OCTAVE) */
    const int16_t *tape;          /* the track's sample (interleaved stereo, 44.1 kHz), or NULL */
    int tape_frames;
    float macro[WSL_MACROS];      /* GRANOLA's LFOs on the macros, -1 .. 1 */
    uint32_t trim;                /* a serial: changed, the patch is new and is played into (its level found) */
    int stopped;                  /* the track stopped: the voice and the reels go quiet, the space rings out */
} wsl_ctx_t;
size_t wsl_size(void);            /* bytes for an instance (~780 KiB: its own tape and its space's lines) */
void wsl_init(wsl_t *W, uint32_t seed);
/* frames of stereo (interleaved floats, written) */
void wsl_render(wsl_t *W, const wsl_patch_t *p, const wsl_ctx_t *c, float *out, int frames);

/* what the screen shows */
typedef struct {
    float module[WSL_MODULES];    /* each module's activity, 0 .. 1 */
    float src[WSL_NSRC];          /* each source as it is now (-1 .. 1) */
    float gate[2];                /* the vactrols' light, 0 .. 1 */
    float env[2];                 /* the envelopes, 0 .. 1 */
    float head[WSL_HEADS];        /* the reels' heads on the tape, 0 .. 1 (-1: none) */
    float splice;                 /* a splice's length, as a share of the tape */
    float memory[16];int mem_len, mem_at;   /* RANDOM's memory, -1 .. 1, and where it is */
    int step;                     /* the SEQUENCER's step (0 .. 4) */
    float orbit;                  /* the orbit's phase, 0 .. 1 */
    float out;                    /* the output's level */
} wsl_view_t;
const wsl_view_t *wsl_view(const wsl_t *W);

#ifdef __cplusplus
}
#endif
