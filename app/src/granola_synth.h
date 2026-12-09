#pragma once
// GRANOLA's SYNTH source (docs/GRANOLA.md): a hybrid of Bigorna's 4-OP and HIVE, rendered offline into
// the buffer the grains read. One voice is
//   4-OP's four operators (ALGO, RATIO A/B, HARM, INHARM, FEEDBACK, MOD A/B and their decay, X/Y)
//   + HIVE's swarm of six (WAVE, SPREAD, ANIMATE, NOISE) -- without HIVE's main oscillator: 4-OP is the core
//   -> BLEND between them -> one FLTR / AMP / drive chain (Bigorna's voice.c), shared.
// Each parameter belongs to one engine or to the shared chain; nothing does the same job twice.
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
enum {
  GsyAlgo, GsyRatioA, GsyRatioB, GsyHarm, GsyInharm, GsyFeedback, GsyModA, GsyModB, GsyModDecay, GsyXY,   // 4-OP
  GsyWave, GsySpread, GsyAnimate, GsyNoise,                                                            // HIVE
  GsyBlend,                                                                                            // 4-OP <-> HIVE
  GsyCutoff, GsyResonance, GsyFilterEnv, GsyAttack, GsyDecay, GsySustain, GsyRelease, GsyDrive,        // the voice
  GranolaSynthParams
};
enum { GsyFm, GsyHive, GsyVoice };   // a parameter's section
typedef struct { const char *name; int16_t lo, hi, mid; uint8_t section; } granola_synth_param;
const granola_synth_param *granola_synth_param_info(int p);
// The kind of line a recipe plays (granola_line.cpp holds what each means: its tempo range, its engines,
// how dense, how held): sound and melody drawn to suit each other.
enum { GsyDrone, GsyPad, GsyTexture, GsyKeys, GsyPluck, GsyBell, GsyBass, GsyLead, GsyMetal, GranolaSynthStyles };
int granola_synth_recipes(void);
int granola_synth_recipe_style(int recipe);
const char *granola_synth_recipe_name(int recipe);
int granola_synth_recipe_octave(int recipe);   // the register the recipe sounds best in, octaves from C3
// The recipe's sound for `seed`: its exposed values (the rest is drawn again, from the seed, at render).
void granola_synth_draw(int recipe, uint32_t seed, int16_t *values);
// A parameter's value as the page shows it ("1:2", "ALGO 3", "64%").
void granola_synth_value_text(int p, int value, char *out, int size);
// A note of the line, in samples at 44.1 kHz.
typedef struct { int32_t start, length; int16_t note; uint8_t velocity; } granola_synth_note;
// Renders the notes into `out` (mono, `frames` long, written, not added), up to eight voices at once.
void granola_synth_render(int recipe, uint32_t seed, const int16_t *values, const granola_synth_note *notes, int count, float *out, int frames);
// The hybrid played live (BALLSY, docs/GRANOLA.md). Made off the audio thread (it allocates and cooks); then
// notes are queued at frames of its own clock (granola_hybrid_clock: where the next block starts) and each
// block renders CTL (32) frames, mono, written. `capacity`: how many notes may wait at once.
typedef struct granola_hybrid granola_hybrid;
granola_hybrid *granola_hybrid_new(int recipe, uint32_t seed, const int16_t *values, int capacity);
void granola_hybrid_free(granola_hybrid *);
int32_t granola_hybrid_clock(const granola_hybrid *);
int granola_hybrid_note(granola_hybrid *, int32_t start, int32_t length, int note, int velocity);
void granola_hybrid_release(granola_hybrid *);
int granola_hybrid_active(const granola_hybrid *);
void granola_hybrid_block(granola_hybrid *, float *out);
// ARSONIST's LFOS: each value it was made with moved by offset[p] (GranolaSynthParams of them, in the value's own
// units, 0: as made), applied to the voices sounding too. Cheap when nothing changed; never allocates.
void granola_hybrid_modulate(granola_hybrid *, const int16_t *offset);
// The other engine: Amalthea's RINGS (src/mi_rings.cpp, Mutable Instruments Rings), its families the
// recipes. One Rings plays the line, as a tracker track plays it: each note strums it (its own polyphony
// decides how many strings ring on), the bowed families bowed for as long as the note lasts. Renders into
// `stereo` (interleaved, `frames` long, written): ODD left, EVEN right. FREQUENCY (the tonic its
// sympathetic strings are tuned from) is the key's `root` (0 = C), so they ring in the key.
int granola_rings_families(void);
const char *granola_rings_family_name(int family);
void granola_rings_render(int family, uint32_t seed, int root, const granola_synth_note *notes, int count, float *stereo, int frames);
// RINGS played live: as the hybrid's, a chunk of at most 32 frames at a time, stereo interleaved, written.
typedef struct granola_rings granola_rings;
granola_rings *granola_rings_new(int family, uint32_t seed, int root, int capacity);
void granola_rings_free(granola_rings *);
int32_t granola_rings_clock(const granola_rings *);
int granola_rings_note(granola_rings *, int32_t start, int32_t length, int note, int velocity);
void granola_rings_release(granola_rings *);
int granola_rings_active(const granola_rings *);
void granola_rings_chunk(granola_rings *, float *stereo, int n);
// The TRACKER's FIBER, ANIMA, RUSSOLO and OBRADOR (src/granola_engines.cpp), their families the recipes: each
// family's kind of line and register, and the line rendered as a tracker track plays it, into `stereo`
// (interleaved, `frames` long, written).
enum { GranolaEngineFiber = 2, GranolaEngineAnima = 3, GranolaEngineRussolo = 4, GranolaEngineObrador = 5 };   // (GranolaSynthEngine's)
int granola_engine_families(int engine);
const char *granola_engine_family_name(int engine, int recipe);
int granola_engine_family_style(int engine, int recipe);
int granola_engine_family_octave(int engine, int recipe);
void granola_engine_render(int engine, int recipe, uint32_t seed, const granola_synth_note *notes, int count, float *stereo, int frames);
// The four played live: ENG_BLK (32) frames a block, stereo interleaved, written.
typedef struct granola_engine granola_engine;
granola_engine *granola_engine_new(int engine, int recipe, uint32_t seed, int capacity);
void granola_engine_free(granola_engine *);
int32_t granola_engine_clock(const granola_engine *);
int granola_engine_note(granola_engine *, int32_t start, int32_t length, int note, int velocity);
void granola_engine_release(granola_engine *);
// ARSONIST's LFOS on an OBRADOR (made with GranolaEngineObrador; otherwise nothing happens): its tone moved from the
// patch as cooked, each offset -1 .. 1 of the travel (0.5 a full route): CUTOFF, RESONANCE, MORPH, FILTER ENV,
// PW 1, PW 2, PWM, NOISE, DRIVE -- never its pitch. The voices sounding follow; never allocates.
enum { GranolaObradorDests = 9 };
void granola_engine_modulate_obrador(granola_engine *, const float *offset);
int granola_engine_active(const granola_engine *);
void granola_engine_block(granola_engine *, float *stereo);
#ifdef __cplusplus
}
#endif
