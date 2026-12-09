/* SPDX-License-Identifier: GPL-3.0-only
 * Native Bigorna HIVE, 4-OP and FM DRUM, including original filter/amp voice chain and recipes.
 * FM DRUM's machine is Amalthea's floating-point re-implementation (fmdrum.c); its recipes are Bigorna's DRUM ones.
 * The firmware UI/HAL is excluded; cooked patches and voices are preallocated. */
#define HOST 1
#define RAMTAB
#define NELEM(a) (sizeof(a)/sizeof((a)[0]))
#include <stdint.h>
#include <string.h>
#include "../third_party/bigorna/fw_tables.h"
#include "../third_party/bigorna/dsp.h"
#include "../third_party/bigorna/sound.h"
#include "../third_party/bigorna/voice.c"
#include "../third_party/bigorna/osc.c"
#include "../third_party/bigorna/fmt.c"
#include "../third_party/bigorna/wav.c"
static void str_cpy(char*d,const char*s,unsigned n){if(n){strncpy(d,s,n-1);d[n-1]=0;}}
static void lfo_off(lfo_t *l)
{
    l->spd = 80;
    l->mult = 2;
    l->fade = 64;
    l->dest = 0;
    l->wave = LW_TRI;
    l->sph = 0;
    l->mode = LM_FREE;
    l->dep = 64;
}
static void lfos_off(sound_t *s)
{
    uint32_t n;
    for (n = 0; n < NLFO; n++)
        lfo_off(&s->lfo[n]);
}
#include "../third_party/bigorna/generator_params.h"
#include "../third_party/bigorna/gen.c"
#include "eng.h"
#include "fmdrum.c"
enum {K_OP4,K_HIVE,K_DRUM};
typedef struct {sound_t sound;vck_t chain;union {ftck_t ft;swck_t sw;fdf_ck_t dr;} syn;uint32_t seed;uint8_t hive,modulated;} patch_t;
#include "../third_party/bigorna/voice_lfo.h"
typedef struct {vchain_t chain;lfo_st_t lfo;patch_t moving;uint32_t random,blocks;union {ftv_t ft;swv_t sw;fdf_v_t dr;} syn;int32_t note;int vel;} voice_t;
static const char *const DISCOVERY_NAMES[]={"IRON CHOIR","FRACTURED","COMB BODY","ARC WELD","SPECTRAL EDGE","RUSTED WIRE","FEEDBACK GLASS","NIGHT SIGNAL"};
static void discovery_sound(sound_t*s,uint32_t seed,int hive){
 if(!seed||(seed&3u)<2u)return;unsigned f=(seed>>2)%8;
 if(f==2||f==5){s->fmach=f==2?FLT_CBP:FLT_CBM;s->flt[F_RESO]=78+(seed%20);s->flt[F_KEYT]=127;s->flt[F_FREQ]=42+(seed%28);}
 else {s->flt[F_RESO]=50+seed%45;s->flt[F_ENV]=78+seed%25;}
 s->fx[X_OD]=30+seed%40;s->amp[A_VOL]=(uint8_t)clampi(s->amp[A_VOL],55,110);
 if(hive){s->syn[SW_DET]=30+seed%70;s->syn[SW_ANIM]=40+seed%75;s->syn[SW_NMOD]=f%2?15+seed%50:0;}
 else{s->syn[FT_FDBK]=40+seed%65;s->syn[FT_HARM]=30+seed%85;}
}
static void syn_cook(patch_t *c,const sound_t *s){if(c->hive==K_DRUM)fdf_cook(&c->syn.dr,s->syn);else if(c->hive==K_HIVE)sw_cook(&c->syn.sw,s);else ft_cook(&c->syn.ft,s);}
/* A row's variation (val[1], nonzero): the drawn sound moved part of the way toward a random value near each of its
 * timbre parameters, within the Digitone II's ranges. Never the pitch (TUNE, RATIOs, OFFSETs, DETUNE, MAIN OCT,
 * ANIMATION and NOISE MOD -- pitch modulation --, the sweep, the comb's FREQ and KEYTRACK), the levels (LEV, VOL, the
 * drum's body, transient and noise levels), the LFOs, the machine, the algorithm or a switch: a parameter at its end
 * (0: off, 127: held) stays there, so no section is turned on that the recipe left off. */
static uint32_t bv_hash(uint32_t x){x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;x^=x>>16;return x;}
static uint32_t bv_next(uint32_t *r){uint32_t x=*r;x^=x<<13;x^=x>>17;x^=x<<5;return *r=x;}
static int32_t bv_in(uint32_t *r,int32_t a,int32_t b){return a+(int32_t)(bv_next(r)%(uint32_t)(b-a+1));}
/* half the way toward a value drawn within spread of v, inside lo .. hi */
static int32_t bv_nudge(uint32_t *r,int32_t v,int32_t lo,int32_t hi,int32_t sp){int32_t a=v-sp>lo?v-sp:lo,b=v+sp<hi?v+sp:hi;return a>b?v:v+(bv_in(r,a,b)-v)/2;}
/* .. its ends kept (lo and hi stay; between, it stays between) */
static int32_t bv_mid(uint32_t *r,int32_t v,int32_t lo,int32_t hi,int32_t sp){return v<=lo||v>=hi?v:bv_nudge(r,v,lo+1,hi-1,sp);}
#define BV8(f,lo,hi,sp) ((f)=(uint8_t)bv_mid(r,(f),(lo),(hi),(sp)))
#define BVS(k,lo,hi,sp) (s->syn[k]=(int16_t)bv_mid(r,s->syn[k],(lo),(hi),(sp)))
static void bv_vary(sound_t *s,uint32_t seed,uint32_t var,int kind)
{
    uint32_t rs=bv_hash(var^bv_hash(seed^0x9e3779b9u)),*r=&rs;
    int comb=s->fmach==FLT_CBM||s->fmach==FLT_CBP;
    if(!rs)rs=1;
    /* FLTR: its envelope, cutoff (not a comb's: its pitch), resonance (no more than 110 unless drawn so), depth */
    BV8(s->flt[F_ATK],0,127,16);BV8(s->flt[F_DEC],0,127,16);BV8(s->flt[F_SUS],0,127,20);BV8(s->flt[F_REL],0,127,16);
    if(!comb)s->flt[F_FREQ]=(uint8_t)bv_nudge(r,s->flt[F_FREQ],0,127,16);
    s->flt[F_RESO]=(uint8_t)bv_nudge(r,s->flt[F_RESO],0,s->flt[F_RESO]>110?s->flt[F_RESO]:110,comb?8:12);
    if(s->flt[F_ENV]!=64){int32_t e=(int32_t)s->flt[F_ENV]-64,m=bv_nudge(r,e<0?-e:e,1,63,12);s->flt[F_ENV]=(uint8_t)(64+(e<0?-m:m));}
    /* AMP: attack and decay (sustain and release in ADSR); HOLD as drawn */
    BV8(s->amp[A_ATK],0,127,12);BV8(s->amp[A_DEC],0,127,12);
    if(s->amp[A_MODE]){BV8(s->amp[A_SUS],0,127,20);BV8(s->amp[A_REL],0,127,12);}
    /* FX: the amounts of what is on */
    BV8(s->fx[X_OD],0,100,16);BV8(s->fx[X_BR],0,127,16);BV8(s->fx[X_SRR],0,127,16);
    if(kind==K_HIVE){BVS(SW_SWRM,-1,121,16);BVS(SW_MAIN,-1,121,16);BVS(SW_MIX,0,127,20);}
    else if(kind==K_OP4){
        BVS(FT_HARM,36,90,8);BVS(FT_FDBK,0,127,20);BVS(FT_MIX,0,127,20);
        BVS(FT_AATK,0,127,12);BVS(FT_ADEC,0,127,12);BVS(FT_AEND,0,127,20);BVS(FT_ALEV,0,127,20);
        BVS(FT_BATK,0,127,12);BVS(FT_BDEC,0,127,12);BVS(FT_BEND,0,127,20);BVS(FT_BLEV,0,127,20);
    } else {
        BVS(FD_FDBK,0,127,16);BVS(FD_FOLD,0,127,12);BVS(FD_ABN,0,127,12);BVS(FD_GRAN,0,127,12);
        BVS(FD_DECA,0,127,12);BVS(FD_ENDA,0,127,16);BVS(FD_MODA,0,127,12);
        BVS(FD_DECB,0,127,12);BVS(FD_ENDB,0,127,16);BVS(FD_MODB,0,127,12);
        BVS(FD_HOLD,0,127,10);BVS(FD_DEC,0,127,10);BVS(FD_NHLD,0,127,10);BVS(FD_NDEC,0,127,10);
        BVS(FD_NBAS,-1,128,12);BVS(FD_NWID,-1,128,12);
    }
}
#undef BV8
#undef BVS
static void cook_kind(void *p,const int32_t *v,int kind){patch_t*c=p;sound_t s;gen_sound(&s,kind==K_DRUM?ENG_FMD:kind==K_HIVE?ENG_SWM:ENG_FMT,-1,-1,(uint32_t)v[0]);if(kind!=K_DRUM)discovery_sound(&s,(uint32_t)v[0],kind==K_HIVE);if(v[1])bv_vary(&s,(uint32_t)v[0],(uint32_t)v[1],kind);c->sound=s;c->modulated=0;for(unsigned i=0;i<NLFO;i++)c->modulated|=lfo_on(&s.lfo[i]);vck_cook(&c->chain,&s);c->seed=(uint32_t)v[0];c->hive=(uint8_t)kind;syn_cook(c,&s);}
static void cook_hive(void*p,const int32_t*v){cook_kind(p,v,K_HIVE);}
static void cook_op4(void*p,const int32_t*v){cook_kind(p,v,K_OP4);}
static void cook_drum(void*p,const int32_t*v){cook_kind(p,v,K_DRUM);}
static void reset(void*p){memset(p,0,sizeof(voice_t));}
static void on(void*p,const void*cp,int32_t n,int vel){voice_t*v=p;const patch_t*c=cp;v->note=n;v->vel=vel;v->moving=*c;v->random=c->seed^0x2545f491u;vc_on(&v->chain,&c->chain,1);if(c->hive==K_DRUM)fdf_on(&v->syn.dr,&c->syn.dr,c->seed^0x5eedu,1);else if(c->hive==K_HIVE)sw_on(&v->syn.sw,1,c->seed);else ft_on(&v->syn.ft,&c->syn.ft,1);}
static void off(void*p,const void*cp,int32_t n){voice_t*v=p;const patch_t*c=cp;(void)n;vc_off(&v->chain,&c->chain);if(c->hive==K_OP4)ft_off(&v->syn.ft);}
static int render(void*p,const void*cp,int32_t*l,int32_t*r){voice_t*v=p;const patch_t*c=cp;(void)r;
 if(c->modulated){
  if((v->blocks++%LFO_EVERY)==0){int32_t mod[NLFO]={0};sound_t sound=c->sound;port_lfo_step(&sound,&v->lfo,mod,&v->random,v->blocks==1);lfo_apply(&sound,mod);vck_cook(&v->moving.chain,&sound);syn_cook(&v->moving,&sound);}
  c=&v->moving;
 }
 if(c->hive==K_DRUM)fdf_render(&v->syn.dr,&c->syn.dr,v->note,l);else if(c->hive==K_HIVE)sw_render(&v->syn.sw,&c->syn.sw,v->note,l);else ft_render(&v->syn.ft,&c->syn.ft,note_inc(v->note),v->note,l);return vc_block(&v->chain,&c->chain,l,v->note,v->vel);}
_Static_assert(sizeof(patch_t)<=ENG_CK_MAX,"Bigorna patch storage");
_Static_assert(sizeof(voice_t)<=ENG_V_MAX,"Bigorna voice storage");
#define ENGINE(n,dsc,cookfn) {.name=n,.desc=dsc,.v_size=sizeof(voice_t),.ck_size=sizeof(patch_t),.cook=cookfn,.reset=reset,.on=on,.off=off,.render=render}
const eng_t ENG_HIVE=ENGINE("HIVE","SEVEN OSC SWARM",cook_hive);
const eng_t ENG_OP4=ENGINE("OP4","FOUR OPERATOR FM",cook_op4);
static void init_drum(void){fdf_init();}
const eng_t ENG_FMDRUM={.name="FM DRUM",.desc="FM DRUM MACHINE",.v_size=sizeof(voice_t),.ck_size=sizeof(patch_t),.init=init_drum,.cook=cook_drum,.reset=reset,.on=on,.off=off,.render=render};
const char *amalthea_bigorna_family(int hive,uint32_t seed){if(seed&&(seed&3u)>=2u)return DISCOVERY_NAMES[(seed>>2)%8];sound_t s;gen_sound(&s,hive?ENG_SWM:ENG_FMT,-1,-1,seed);return family_name(&s);}
const char *amalthea_bigorna_drum_family(uint32_t seed){sound_t s;gen_sound(&s,ENG_FMD,-1,-1,seed?seed:1u);return family_name(&s);}

/* ======================================================================== GRANOLA's SYNTH: 4-OP + HIVE ===
 * (granola_synth.h) Two sounds drawn together by a hybrid recipe: `fm`, a 4-OP sound that carries the voice's
 * FLTR, AMP and drive (the one chain both engines go through), and `sw`, whose SYN page is HIVE's swarm alone (its
 * main oscillator off: 4-OP's carriers are the core). BLEND crossfades the two before the chain. 4-OP's DETUNE is
 * INHARM here (A and B2 pulled off their ratios: a timbre, not a spread); the spread is HIVE's. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "granola_synth.h"
typedef struct { const char *name; uint8_t fmach; int8_t oct; uint8_t style; void (*fn)(sound_t *f, sound_t *w, int32_t *blend, gctx_t *g); } hy_recipe_t;
static void hy_fm(sound_t *f, int32_t algo, int32_t ratc, int32_t rata, int32_t ratb)
{
    fm_base(f);
    SY(f, FT_ALGO, algo); SY(f, FT_RATC, ratc); SY(f, FT_RATA, rata); SY(f, FT_RATB, ratb); SY(f, FT_DTUN, 0);
}
static void hy_mod(sound_t *f, int32_t alev, int32_t adec, int32_t aend, int32_t blev, int32_t bdec, int32_t bend)
{
    SY(f, FT_ALEV, alev); SY(f, FT_ADEC, adec); SY(f, FT_AEND, aend);
    SY(f, FT_BLEV, blev); SY(f, FT_BDEC, bdec); SY(f, FT_BEND, bend);
}
static void hy_sw(sound_t *w, int32_t wave, int32_t det, int32_t anim, int32_t nmod, int32_t semis)
{
    sw_base(w);
    SY(w, SW_TUNE, 64 + semis); SY(w, SW_SWRM, wave); SY(w, SW_DET, det); SY(w, SW_MIX, 127);
    SY(w, SW_MOCT, 2); SY(w, SW_MAIN, 0); SY(w, SW_ANIM, anim); SY(w, SW_NMOD, nmod);
}
#define HY(nm) static void nm(sound_t *f, sound_t *w, int32_t *b, gctx_t *g)
/* ---- keys, mallets, plucks */
HY(hy_glass_hive){
    hy_fm(f, PICK(g, 0, 2, 6), RC_ONE, PICK(g, 13, 17, 21, 25), RATB(RI(g, 4, 8), RI(g, 4, 12)));
    hy_mod(f, RI(g, 55, 90), RI(g, 55, 90), RI(g, 0, 15), RI(g, 40, 75), RI(g, 50, 85), 0);
    SY(f, FT_DTUN, RI(g, 5, 30));
    hy_sw(w, RI(g, 0, 30), RI(g, 15, 40), RI(g, 15, 45), 0, 12);
    *b = RI(g, 25, 50);
    amp_adsr(f, 0, RI(g, 60, 85), 0, RI(g, 45, 60));
    filt(f, SH_LP, RI(g, 88, 115), RI(g, 0, 25), 0, 0, 64, 0, 64, 40);
}
HY(hy_dx_keys){
    hy_fm(f, PICK(g, 0, 5), RC_ONE, PICK(g, 3, 3, 7), RATB(RC_ONE, PICK(g, 10, 12, 13)));
    hy_mod(f, RI(g, 40, 70), RI(g, 45, 70), RI(g, 5, 25), RI(g, 50, 85), RI(g, 25, 45), 0);
    SY(f, FT_FDBK, RI(g, 0, 30)); SY(f, FT_DTUN, RI(g, 0, 20));
    hy_sw(w, RI(g, 0, 20), RI(g, 10, 30), RI(g, 20, 50), 0, 0);
    *b = RI(g, 10, 30);
    amp_adsr(f, 0, RI(g, 55, 80), RI(g, 20, 50), RI(g, 35, 50));
    filt(f, SH_LP, RI(g, 80, 105), RI(g, 0, 20), RI(g, 5, 15), 0, RI(g, 40, 60), 0, 50, 50);
    sends(f, 0, 0, RI(g, 20, 50));
}
HY(hy_tine){
    hy_fm(f, 2, RC_ONE, PICK(g, 25, 27, 29), RATB(RC_ONE, RC_TWO));
    hy_mod(f, RI(g, 70, 100), RI(g, 25, 40), 0, RI(g, 30, 55), RI(g, 50, 70), RI(g, 0, 20));
    hy_sw(w, RI(g, 0, 15), RI(g, 5, 20), RI(g, 10, 30), 0, 0);
    *b = RI(g, 5, 20);
    amp_adsr(f, 0, RI(g, 62, 82), RI(g, 0, 30), RI(g, 38, 52));
    filt(f, SH_LP, RI(g, 85, 110), RI(g, 5, 20), 0, 0, 64, 0, 64, 60);
}
HY(hy_mallet){
    hy_fm(f, PICK(g, 0, 1), RC_ONE, PICK(g, 15, 23, 31), RATB(RC_ONE, RC_THREE));
    hy_mod(f, RI(g, 50, 85), RI(g, 15, 30), 0, RI(g, 20, 50), RI(g, 20, 35), 0);
    hy_sw(w, RI(g, 0, 10), RI(g, 0, 15), RI(g, 0, 20), 0, 0);
    *b = RI(g, 0, 12);
    amp_adsr(f, 0, RI(g, 45, 62), 0, RI(g, 30, 45));
    filt(f, SH_LP, RI(g, 78, 100), RI(g, 10, 30), RI(g, 5, 18), 0, RI(g, 25, 40), 0, 30, 70);
}
HY(hy_kalimba){
    hy_fm(f, 0, RC_ONE, PICK(g, 13, 14, 17), RATB(RI(g, 5, 9), RI(g, 4, 10)));
    hy_mod(f, RI(g, 60, 95), RI(g, 12, 26), 0, RI(g, 40, 70), RI(g, 10, 24), 0);
    SY(f, FT_DTUN, RI(g, 20, 60));
    hy_sw(w, RI(g, 10, 40), RI(g, 0, 15), 0, 0, 12);
    *b = RI(g, 0, 15);
    amp_adsr(f, 0, RI(g, 40, 58), 0, RI(g, 30, 44));
    filt(f, SH_LP, RI(g, 85, 112), RI(g, 0, 20), 0, 0, 64, 0, 64, 60);
}
HY(hy_toy_piano){
    hy_fm(f, PICK(g, 3, 4), RC_ONE, PICK(g, 9, 13, 18), RATB(RI(g, 4, 9), RI(g, 5, 13)));
    hy_mod(f, RI(g, 60, 90), RI(g, 20, 38), RI(g, 0, 10), RI(g, 50, 80), RI(g, 15, 30), 0);
    SY(f, FT_DTUN, RI(g, 50, 100)); SY(f, FT_FDBK, RI(g, 10, 50));
    hy_sw(w, RI(g, 40, 90), RI(g, 20, 45), RI(g, 10, 40), 0, 12);
    *b = RI(g, 10, 30);
    amp_adsr(f, 0, RI(g, 45, 65), 0, RI(g, 32, 48));
    filt(f, SH_HP, RI(g, 30, 55), RI(g, 10, 30), 0, 0, 64, 0, 64, 0);
}
HY(hy_harp){
    hy_fm(f, PICK(g, 1, 6), RC_ONE, PICK(g, 3, 7), RATB(RC_ONE, RC_TWO));
    hy_mod(f, RI(g, 35, 65), RI(g, 25, 45), 0, RI(g, 25, 55), RI(g, 25, 40), 0);
    SY(f, FT_FDBK, RI(g, 20, 55));
    hy_sw(w, RI(g, 40, 100), RI(g, 15, 35), RI(g, 10, 30), 0, 0);
    *b = RI(g, 25, 45);
    amp_adsr(f, 0, RI(g, 52, 70), 0, RI(g, 40, 55));
    filt(f, SH_LP, RI(g, 60, 82), RI(g, 15, 40), RI(g, 18, 34), 0, RI(g, 30, 50), 0, 40, 70);
}
HY(hy_comb_harp){
    hy_fm(f, PICK(g, 0, 3), RC_ONE, PICK(g, 7, 11), RATB(RC_TWO, RC_THREE));
    hy_mod(f, RI(g, 30, 60), RI(g, 15, 30), 0, RI(g, 20, 40), RI(g, 15, 30), 0);
    hy_sw(w, RI(g, 60, 120), RI(g, 20, 50), RI(g, 20, 50), RI(g, 0, 30), 0);
    *b = RI(g, 30, 60);
    amp_adsr(f, 0, RI(g, 50, 68), 0, RI(g, 38, 52));
    filt(f, SH_LP, 110, 0, 0, 0, 64, 0, 64, 0);
    comb(f, g, CH(g, 40)); f->flt[F_KEYT] = 127;
}
HY(hy_sitar){
    hy_fm(f, PICK(g, 0, 3), RC_ONE, PICK(g, 3, 7), RATB(RC_ONE, RC_TWO));
    hy_mod(f, RI(g, 50, 80), RI(g, 40, 65), RI(g, 20, 50), RI(g, 30, 60), RI(g, 35, 55), RI(g, 10, 40));
    SY(f, FT_FDBK, RI(g, 60, 110)); SY(f, FT_HARM, RI(g, 66, 80));
    hy_sw(w, RI(g, 80, 120), RI(g, 10, 25), RI(g, 10, 30), RI(g, 0, 20), 0);
    *b = RI(g, 15, 35);
    amp_adsr(f, 0, RI(g, 58, 75), RI(g, 10, 40), RI(g, 40, 54));
    filt(f, SH_BP, RI(g, 70, 95), RI(g, 40, 70), RI(g, 8, 20), 0, RI(g, 40, 60), RI(g, 30, 60), 50, 70);
}
/* ---- winds, voices, organs */
HY(hy_reed){
    hy_fm(f, PICK(g, 0, 3), RC_ONE, PICK(g, 7, 11), RATB(RC_ONE, RC_THREE));
    hy_mod(f, RI(g, 45, 75), RI(g, 60, 90), RI(g, 50, 90), RI(g, 20, 45), RI(g, 50, 80), RI(g, 40, 80));
    SY(f, FT_FDBK, RI(g, 40, 80)); SY(f, FT_HARM, RI(g, 56, 70));
    hy_sw(w, RI(g, 0, 40), RI(g, 5, 18), RI(g, 10, 30), RI(g, 40, 80), 0);
    *b = RI(g, 15, 35);
    amp_adsr(f, RI(g, 8, 25), RI(g, 50, 70), RI(g, 90, 120), RI(g, 25, 40));
    filt(f, SH_LP, RI(g, 62, 85), RI(g, 15, 35), RI(g, 4, 12), RI(g, 10, 30), RI(g, 40, 60), RI(g, 70, 110), 40, 50);
    LFO(f, g, 0, LD_SYN(FT_HARM), LW_SINE, LR_FAST, 2, 5);
}
HY(hy_flute_breath){
    hy_fm(f, 1, RC_ONE, PICK(g, 7, 3), RATB(RC_ONE, RC_TWO));
    hy_mod(f, RI(g, 10, 30), RI(g, 60, 90), RI(g, 40, 80), RI(g, 0, 20), 50, 30);
    hy_sw(w, RI(g, 0, 15), RI(g, 0, 10), RI(g, 10, 30), RI(g, 70, 120), 12);
    *b = RI(g, 25, 45);
    amp_adsr(f, RI(g, 15, 35), RI(g, 50, 70), RI(g, 95, 120), RI(g, 30, 45));
    filt(f, SH_LP, RI(g, 70, 92), RI(g, 0, 20), RI(g, 0, 10), RI(g, 15, 35), 60, 100, 40, 60);
    LFO(f, g, 0, LD_SYN(FT_ALEV), LW_RND, LR_MED, 4, 10); SPH(f, g, 0, 60, 100);
}
HY(hy_fm_choir){
    hy_fm(f, PICK(g, 2, 5, 6), RC_ONE, PICK(g, 7, 11), RATB(RC_TWO, RC_THREE));
    hy_mod(f, RI(g, 25, 50), RI(g, 70, 100), RI(g, 50, 90), RI(g, 15, 40), RI(g, 70, 100), RI(g, 40, 90));
    hy_sw(w, RI(g, 30, 80), RI(g, 35, 65), RI(g, 35, 70), RI(g, 0, 25), 0);
    *b = RI(g, 55, 80);
    amp_adsr(f, RI(g, 40, 70), RI(g, 60, 90), RI(g, 100, 127), RI(g, 45, 58));
    filt(f, SH_BP, RI(g, 72, 92), RI(g, 25, 50), 0, 0, 64, 0, 64, 40);
    band(f, RI(g, 12, 25), 127);
    LFO(f, g, 0, LD_FREQ, LW_SINE, LR_SLOW, 4, 10);
    LFO(w, g, 0, LD_SYN(SW_SWRM), LW_TRI, LR_SLOW, 8, 20);
}
HY(hy_vox){
    hy_fm(f, PICK(g, 4, 5), RC_ONE, PICK(g, 3, 7, 11), RATB(RC_ONE, RC_TWO));
    hy_mod(f, RI(g, 35, 60), RI(g, 50, 80), RI(g, 40, 80), RI(g, 25, 55), RI(g, 50, 80), RI(g, 30, 70));
    SY(f, FT_FDBK, RI(g, 30, 70));
    hy_sw(w, RI(g, 20, 70), RI(g, 15, 35), RI(g, 25, 50), RI(g, 10, 40), 0);
    *b = RI(g, 30, 55);
    amp_adsr(f, RI(g, 10, 35), RI(g, 50, 70), RI(g, 90, 120), RI(g, 35, 50));
    filt(f, SH_BP, RI(g, 66, 88), RI(g, 50, 85), RI(g, 0, 10), 0, 64, 0, 64, 30);
    LFO(f, g, 0, LD_FREQ, LW_TRI, LR_MED, 6, 16);
}
HY(hy_organ){
    hy_fm(f, 7, RC_ONE, PICK(g, 7, 11), RATB(RC_TWO, RI(g, 5, 7)));
    hy_mod(f, RI(g, 50, 90), 127, 127, RI(g, 40, 80), 127, 127);
    SY(f, FT_ATRG, 0); SY(f, FT_BTRG, 0); SY(f, FT_MIX, RI(g, 40, 90));
    hy_sw(w, RI(g, 0, 30), RI(g, 5, 15), RI(g, 25, 50), 0, -12);
    *b = RI(g, 10, 30);
    amp_adsr(f, RI(g, 0, 6), 127, 127, RI(g, 20, 35));
    filt(f, SH_LP, RI(g, 85, 110), RI(g, 0, 15), 0, 0, 64, 0, 64, 0);
    sends(f, 0, 0, RI(g, 30, 60));
}
HY(hy_tape_keys){
    hy_fm(f, PICK(g, 0, 5), RC_ONE, 3, RATB(RC_ONE, PICK(g, 10, 12)));
    hy_mod(f, RI(g, 40, 70), RI(g, 45, 70), RI(g, 5, 25), RI(g, 45, 80), RI(g, 25, 45), 0);
    hy_sw(w, RI(g, 0, 30), RI(g, 10, 30), RI(g, 30, 60), RI(g, 10, 30), 0);
    *b = RI(g, 15, 35);
    amp_adsr(f, 0, RI(g, 55, 78), RI(g, 20, 50), RI(g, 35, 50));
    filt(f, SH_LP, RI(g, 62, 82), RI(g, 5, 25), 0, 0, 64, 0, 64, 30);
    dirt(f, RI(g, 15, 35), RI(g, 25, 45), RI(g, 10, 30), 0, 0);
    LFO(f, g, 0, LD_FREQ, LW_RND, LR_SLOW, 6, 14); SPH(f, g, 0, 70, 110);
}
/* ---- pads, strings, choirs of swarm */
HY(hy_string_hive){
    hy_fm(f, 1, RC_ONE, PICK(g, 3, 7), RATB(RC_ONE, RC_TWO));
    hy_mod(f, RI(g, 10, 35), RI(g, 70, 100), RI(g, 30, 60), RI(g, 10, 30), 80, 40);
    hy_sw(w, RI(g, 90, 120), RI(g, 45, 80), RI(g, 40, 80), 0, 0);
    *b = RI(g, 75, 105);
    amp_adsr(f, RI(g, 40, 80), RI(g, 60, 90), RI(g, 100, 127), RI(g, 45, 58));
    filt(f, SH_LP, RI(g, 66, 90), RI(g, 0, 25), RI(g, 0, 10), RI(g, 40, 80), 80, 100, 60, 30);
    LFO(w, g, 0, LD_SYN(SW_ANIM), LW_SINE, LR_SLOW, 10, 25);
}
HY(hy_crystal_pad){
    hy_fm(f, PICK(g, 2, 6), RC_ONE, PICK(g, 21, 25, 29, 33), RATB(RI(g, 6, 11), RI(g, 6, 14)));
    hy_mod(f, RI(g, 20, 50), RI(g, 80, 110), RI(g, 30, 70), RI(g, 20, 45), RI(g, 80, 110), RI(g, 30, 60));
    SY(f, FT_AATK, RI(g, 40, 80)); SY(f, FT_BATK, RI(g, 50, 90));
    hy_sw(w, RI(g, 0, 40), RI(g, 40, 70), RI(g, 30, 60), 0, 12);
    *b = RI(g, 45, 70);
    amp_adsr(f, RI(g, 55, 90), RI(g, 70, 100), RI(g, 100, 127), RI(g, 50, 62));
    filt(f, SH_LP, RI(g, 85, 110), RI(g, 0, 25), 0, 0, 64, 0, 64, 20);
    LFO(f, g, 0, LD_SYN(FT_ALEV), LW_TRI, LR_SLOW, 8, 20);
}
HY(hy_brass_fog){
    hy_fm(f, PICK(g, 0, 3), RC_ONE, 3, RATB(RC_ONE, RC_ONE));
    hy_mod(f, RI(g, 55, 85), RI(g, 40, 65), RI(g, 40, 70), RI(g, 30, 60), RI(g, 40, 65), RI(g, 30, 60));
    SY(f, FT_AATK, RI(g, 20, 40)); SY(f, FT_FDBK, RI(g, 60, 100));
    hy_sw(w, RI(g, 100, 120), RI(g, 25, 50), RI(g, 25, 50), 0, 0);
    *b = RI(g, 35, 60);
    amp_adsr(f, RI(g, 15, 35), RI(g, 55, 75), RI(g, 85, 115), RI(g, 30, 45));
    filt(f, SH_LP, RI(g, 50, 72), RI(g, 15, 35), RI(g, 15, 30), RI(g, 25, 45), RI(g, 45, 65), RI(g, 40, 80), 40, 40);
}
HY(hy_supersaw){
    hy_fm(f, 1, RC_ONE, 7, RATB(RC_ONE, RC_TWO));
    hy_mod(f, RI(g, 10, 40), RI(g, 40, 70), RI(g, 10, 40), RI(g, 10, 30), 50, 20);
    SY(f, FT_FDBK, RI(g, 70, 110));
    hy_sw(w, RI(g, 105, 120), RI(g, 55, 95), RI(g, 30, 70), 0, 0);
    *b = RI(g, 85, 115);
    amp_adsr(f, RI(g, 0, 12), RI(g, 50, 70), RI(g, 90, 120), RI(g, 30, 45));
    filt(f, SH_LP, RI(g, 70, 98), RI(g, 15, 40), RI(g, 5, 18), 0, RI(g, 40, 60), RI(g, 50, 90), 40, 40);
}
HY(hy_dark_matter){
    hy_fm(f, PICK(g, 1, 4), RC_HALF, PICK(g, 1, 2, 3), RATB(RC_HALF, RC_ONE));
    hy_mod(f, RI(g, 30, 70), 127, RI(g, 40, 80), RI(g, 30, 60), 127, RI(g, 30, 80));
    SY(f, FT_AATK, RI(g, 60, 100)); SY(f, FT_BATK, RI(g, 60, 100)); SY(f, FT_FDBK, RI(g, 40, 90));
    hy_sw(w, RI(g, 20, 80), RI(g, 50, 90), RI(g, 60, 110), RI(g, 30, 70), -12);
    *b = RI(g, 50, 85);
    amp_adsr(f, RI(g, 60, 100), 127, 127, RI(g, 52, 62));
    filt(f, SH_LP, RI(g, 38, 60), RI(g, 20, 50), 0, 0, 64, 0, 64, 0);
    LFO(f, g, 0, LD_SYN(FT_FDBK), LW_SINE, LR_SLOW, 10, 25);
    LFO(w, g, 0, LD_SYN(SW_SWRM), LW_RND, LR_SLOW, 15, 35); SPH(w, g, 0, 70, 110);
}
HY(hy_static_choir){
    hy_fm(f, PICK(g, 5, 6), RC_ONE, PICK(g, 7, 11, 15), RATB(RC_TWO, RC_THREE));
    hy_mod(f, RI(g, 20, 40), 110, 80, RI(g, 10, 30), 110, 70);
    hy_sw(w, RI(g, 40, 100), RI(g, 40, 80), RI(g, 40, 90), RI(g, 80, 127), 0);
    *b = RI(g, 70, 100);
    amp_adsr(f, RI(g, 40, 80), 110, 120, RI(g, 45, 58));
    filt(f, SH_BP, RI(g, 70, 95), RI(g, 35, 65), 0, 0, 64, 0, 64, 30);
    dirt(f, RI(g, 0, 20), RI(g, 20, 45), 0, 0, 0);
}
HY(hy_sub_drone){
    hy_fm(f, PICK(g, 1, 7), RC_ONE, 3, RATB(RC_ONE, RC_TWO));
    hy_mod(f, RI(g, 15, 40), 127, 80, RI(g, 10, 35), 127, 80);
    SY(f, FT_ATRG, 0); SY(f, FT_BTRG, 0);
    hy_sw(w, RI(g, 0, 60), RI(g, 20, 50), RI(g, 40, 90), RI(g, 0, 30), 0);
    *b = RI(g, 40, 70);
    amp_adsr(f, RI(g, 40, 80), 127, 127, RI(g, 50, 62));
    filt(f, SH_LP, RI(g, 45, 68), RI(g, 10, 35), 0, 0, 64, 0, 64, 0);
    LFO(f, g, 0, LD_FREQ, LW_SINE, LR_SLOW, 6, 16);
}
/* ---- bass and leads */
HY(hy_swarm_bass){
    hy_fm(f, PICK(g, 0, 3), RC_HALF, PICK(g, 1, 3), RATB(RC_ONE, RC_TWO));
    hy_mod(f, RI(g, 40, 80), RI(g, 25, 50), RI(g, 10, 40), RI(g, 20, 50), RI(g, 30, 55), RI(g, 10, 30));
    SY(f, FT_FDBK, RI(g, 20, 70));
    hy_sw(w, RI(g, 90, 120), RI(g, 10, 30), RI(g, 5, 25), RI(g, 0, 20), 0);
    *b = RI(g, 25, 55);
    amp_adsr(f, 0, RI(g, 40, 62), RI(g, 50, 100), RI(g, 18, 32));
    filt(f, SH_LP, RI(g, 50, 75), RI(g, 15, 45), RI(g, 12, 28), 0, RI(g, 30, 50), RI(g, 10, 40), 30, 20);
    dirt(f, RI(g, 20, 50), 0, 0, 0, 0);
}
HY(hy_acid_hive){
    hy_fm(f, 3, RC_ONE, 3, RATB(RC_ONE, RC_ONE));
    hy_mod(f, RI(g, 20, 50), RI(g, 25, 45), RI(g, 0, 20), RI(g, 10, 30), 30, 0);
    SY(f, FT_FDBK, RI(g, 80, 120));
    hy_sw(w, RI(g, 100, 120), RI(g, 0, 12), RI(g, 0, 15), 0, 0);
    *b = RI(g, 45, 75);
    f->fmach = FLT_LP4;
    amp_adsr(f, 0, RI(g, 40, 60), RI(g, 40, 90), RI(g, 18, 30));
    filt(f, SH_LP, RI(g, 36, 58), RI(g, 85, 112), RI(g, 25, 45), 0, RI(g, 30, 48), 0, 25, 30);
    dirt(f, RI(g, 30, 70), 0, 0, 1, 0);
}
HY(hy_sync_lead){
    hy_fm(f, PICK(g, 0, 4), RC_ONE, PICK(g, 7, 11, 13), RATB(RC_TWO, RC_THREE));
    hy_mod(f, RI(g, 60, 95), RI(g, 35, 60), RI(g, 30, 70), RI(g, 40, 75), RI(g, 35, 60), RI(g, 20, 60));
    SY(f, FT_FDBK, RI(g, 60, 110)); SY(f, FT_HARM, RI(g, 60, 78));
    hy_sw(w, RI(g, 80, 120), RI(g, 15, 35), RI(g, 15, 40), 0, 0);
    *b = RI(g, 20, 45);
    amp_adsr(f, RI(g, 0, 10), RI(g, 50, 70), RI(g, 80, 115), RI(g, 25, 42));
    filt(f, SH_LP, RI(g, 70, 98), RI(g, 25, 55), RI(g, 5, 20), 0, RI(g, 40, 60), RI(g, 40, 80), 40, 50);
    dirt(f, RI(g, 15, 45), 0, 0, 1, 0);
    LFO(f, g, 0, LD_SYN(FT_ALEV), LW_TRI, LR_MED, 6, 14);
}
/* ---- metals, noise, grit */
HY(hy_gamelan){
    hy_fm(f, PICK(g, 0, 6), RC_ONE, PICK(g, 10, 14, 18, 22), RATB(RI(g, 5, 12), RI(g, 5, 15)));
    hy_mod(f, RI(g, 60, 95), RI(g, 45, 75), RI(g, 0, 20), RI(g, 50, 90), RI(g, 40, 70), 0);
    SY(f, FT_DTUN, RI(g, 30, 80));
    hy_sw(w, RI(g, 0, 20), RI(g, 4, 12), RI(g, 0, 15), 0, 0);   /* (the beating of a gamelan's paired tunings) */
    *b = RI(g, 30, 50);
    amp_adsr(f, 0, RI(g, 62, 85), 0, RI(g, 45, 60));
    filt(f, SH_LP, RI(g, 85, 112), RI(g, 5, 25), 0, 0, 64, 0, 64, 50);
}
HY(hy_rust_bell){
    hy_fm(f, PICK(g, 2, 3, 6), RC_ONE, PICK(g, 12, 16, 19, 26), RATB(RI(g, 7, 14), RI(g, 3, 16)));
    hy_mod(f, RI(g, 70, 110), RI(g, 50, 80), RI(g, 0, 30), RI(g, 60, 100), RI(g, 40, 70), 0);
    SY(f, FT_DTUN, RI(g, 60, 120)); SY(f, FT_FDBK, RI(g, 30, 80));
    hy_sw(w, RI(g, 60, 120), RI(g, 30, 70), RI(g, 20, 60), RI(g, 20, 60), 0);
    *b = RI(g, 20, 45);
    amp_adsr(f, 0, RI(g, 58, 80), 0, RI(g, 42, 56));
    filt(f, SH_LP, RI(g, 70, 100), RI(g, 20, 50), 0, 0, 64, 0, 64, 40);
    dirt(f, RI(g, 30, 60), RI(g, 20, 50), RI(g, 0, 25), 1, 0);
}
HY(hy_metal_rain){
    hy_fm(f, PICK(g, 3, 4), RC_ONE, PICK(g, 19, 23, 27), RATB(RI(g, 8, 16), RI(g, 8, 18)));
    hy_mod(f, RI(g, 80, 120), RI(g, 15, 30), 0, RI(g, 70, 110), RI(g, 15, 28), 0);
    SY(f, FT_DTUN, RI(g, 70, 127)); SY(f, FT_FDBK, RI(g, 50, 100));
    hy_sw(w, RI(g, 60, 120), RI(g, 60, 100), RI(g, 40, 80), RI(g, 40, 90), 24);
    *b = RI(g, 15, 40);
    amp_adsr(f, 0, RI(g, 30, 48), 0, RI(g, 24, 40));
    filt(f, SH_HP, RI(g, 50, 75), RI(g, 20, 50), 0, 0, 64, 0, 64, 0);
    comb(f, g, CH(g, 50));
}
HY(hy_hornet_fm){
    hy_fm(f, PICK(g, 0, 3), RC_ONE, PICK(g, 7, 11), RATB(RC_TWO, RC_TWO));
    hy_mod(f, RI(g, 40, 80), RI(g, 40, 70), RI(g, 30, 60), RI(g, 30, 60), RI(g, 40, 70), RI(g, 30, 60));
    SY(f, FT_FDBK, RI(g, 60, 110));
    hy_sw(w, RI(g, 60, 120), RI(g, 60, 110), RI(g, 50, 110), RI(g, 50, 110), 0);
    *b = RI(g, 60, 95);
    amp_adsr(f, RI(g, 0, 20), RI(g, 40, 70), RI(g, 60, 110), RI(g, 25, 45));
    filt(f, SH_LP, 110, 0, 0, 0, 64, 0, 64, 0);
    comb(f, g, CH(g, 60));
    dirt(f, RI(g, 30, 80), CH(g, 40) ? RI(g, 20, 50) : 0, 0, 1, 0);
}
HY(hy_feedback_storm){
    hy_fm(f, RI(g, 0, 7), RC_ONE, RI(g, 2, 20), RATB(RI(g, 3, 10), RI(g, 3, 12)));
    hy_mod(f, RI(g, 60, 110), RI(g, 60, 110), RI(g, 40, 90), RI(g, 60, 110), RI(g, 60, 110), RI(g, 40, 90));
    SY(f, FT_FDBK, RI(g, 100, 127)); SY(f, FT_DTUN, RI(g, 40, 110));
    hy_sw(w, RI(g, 40, 120), RI(g, 40, 90), RI(g, 50, 110), RI(g, 40, 100), 0);
    *b = RI(g, 30, 60);
    amp_adsr(f, RI(g, 10, 40), RI(g, 60, 90), RI(g, 80, 120), RI(g, 40, 56));
    filt(f, SH_LP, RI(g, 55, 90), RI(g, 30, 70), RI(g, 0, 20), 0, 64, 0, 64, 0);
    dirt(f, RI(g, 40, 90), 0, 0, 1, 0);
    LFO(f, g, 0, LD_SYN(FT_FDBK), LW_RND, LR_MED, 15, 35); SPH(f, g, 0, 40, 90);
    LFO(f, g, 1, LD_SYN(FT_BLEV), LW_SINE, LR_SLOW, 15, 30);
}
HY(hy_siren){
    hy_fm(f, PICK(g, 1, 4), RC_ONE, PICK(g, 3, 7), RATB(RC_ONE, RC_TWO));
    hy_mod(f, RI(g, 40, 70), 110, 80, RI(g, 20, 50), 110, 80);
    SY(f, FT_FDBK, RI(g, 40, 80));
    hy_sw(w, RI(g, 50, 110), RI(g, 25, 55), RI(g, 50, 100), RI(g, 0, 40), 0);
    *b = RI(g, 35, 65);
    amp_adsr(f, RI(g, 20, 50), 100, 120, RI(g, 40, 54));
    filt(f, SH_BP, RI(g, 60, 90), RI(g, 40, 75), 0, 0, 64, 0, 64, 40);
    LFO(f, g, 0, LD_FREQ, LW_TRI, LR_MED, 18, 34);
    LFO(f, g, 1, LD_SYN(FT_HARM), LW_SINE, LR_MED, 6, 14);
}
HY(hy_glass_shards){
    hy_fm(f, 7, RC_ONE, PICK(g, 23, 27, 31, 35), RATB(RI(g, 10, 18), RI(g, 10, 18)));
    hy_mod(f, RI(g, 60, 100), RI(g, 10, 25), 0, RI(g, 60, 100), RI(g, 10, 25), 0);
    SY(f, FT_DTUN, RI(g, 20, 70));
    hy_sw(w, RI(g, 0, 30), RI(g, 30, 60), RI(g, 20, 50), 0, 24);
    *b = RI(g, 20, 40);
    amp_adsr(f, 0, RI(g, 25, 42), 0, RI(g, 30, 46));
    filt(f, SH_HP, RI(g, 60, 85), RI(g, 10, 35), 0, 0, 64, 0, 64, 0);
}
HY(hy_wire){
    hy_fm(f, 0, RC_ONE, PICK(g, 3, 7), RATB(RC_ONE, RC_TWO));
    hy_mod(f, RI(g, 50, 90), RI(g, 50, 80), RI(g, 20, 50), RI(g, 30, 70), RI(g, 50, 80), RI(g, 10, 40));
    SY(f, FT_DTUN, RI(g, 30, 60)); SY(f, FT_FDBK, RI(g, 30, 70));
    hy_sw(w, RI(g, 60, 110), RI(g, 10, 30), RI(g, 20, 50), RI(g, 10, 40), 0);
    *b = RI(g, 25, 50);
    amp_adsr(f, 0, RI(g, 60, 82), RI(g, 0, 30), RI(g, 45, 58));
    filt(f, SH_LP, 110, 0, 0, 0, 64, 0, 64, 0);
    comb(f, g, 0); f->flt[F_KEYT] = 127; f->flt[F_RESO] = (uint8_t)RI(g, 90, 118);
}
#undef HY
static const hy_recipe_t HY_RECIPES[] = {
    {"GLASS HIVE", FLT_MM, 1, GsyBell, hy_glass_hive},     {"DX KEYS", FLT_MM, 0, GsyKeys, hy_dx_keys},
    {"TINE", FLT_MM, 0, GsyKeys, hy_tine},                 {"MALLET", FLT_MM, 0, GsyPluck, hy_mallet},
    {"KALIMBA", FLT_MM, 1, GsyPluck, hy_kalimba},           {"TOY PIANO", FLT_MM, 1, GsyKeys, hy_toy_piano},
    {"HARP", FLT_MM, 0, GsyPluck, hy_harp},                 {"COMB HARP", FLT_MM, 0, GsyPluck, hy_comb_harp},
    {"SITAR", FLT_MM, 0, GsyLead, hy_sitar},               {"REED", FLT_LP4, 0, GsyLead, hy_reed},
    {"FLUTE BREATH", FLT_MM, 1, GsyLead, hy_flute_breath}, {"FM CHOIR", FLT_MM, 0, GsyPad, hy_fm_choir},
    {"VOX", FLT_MM, 0, GsyLead, hy_vox},                   {"ORGAN", FLT_MM, 0, GsyKeys, hy_organ},
    {"TAPE KEYS", FLT_LP4, 0, GsyKeys, hy_tape_keys},      {"STRING HIVE", FLT_LP4, 0, GsyPad, hy_string_hive},
    {"CRYSTAL PAD", FLT_MM, 0, GsyPad, hy_crystal_pad},   {"BRASS FOG", FLT_LP4, 0, GsyPad, hy_brass_fog},
    {"SUPERSAW", FLT_LP4, 0, GsyLead, hy_supersaw},        {"DARK MATTER", FLT_LP4, -1, GsyDrone, hy_dark_matter},
    {"STATIC CHOIR", FLT_MM, 0, GsyTexture, hy_static_choir}, {"SUB DRONE", FLT_LP4, -1, GsyDrone, hy_sub_drone},
    {"SWARM BASS", FLT_LP4, -1, GsyBass, hy_swarm_bass},   {"ACID HIVE", FLT_LP4, -1, GsyBass, hy_acid_hive},
    {"SYNC LEAD", FLT_MM, 0, GsyLead, hy_sync_lead},       {"GAMELAN", FLT_MM, 0, GsyBell, hy_gamelan},
    {"RUST BELL", FLT_MM, 0, GsyBell, hy_rust_bell},       {"METAL RAIN", FLT_MM, 1, GsyMetal, hy_metal_rain},
    {"HORNET FM", FLT_LP4, 0, GsyTexture, hy_hornet_fm},      {"FEEDBACK STORM", FLT_MM, 0, GsyTexture, hy_feedback_storm},
    {"SIREN", FLT_MM, 0, GsyTexture, hy_siren},               {"GLASS SHARDS", FLT_MM, 1, GsyMetal, hy_glass_shards},
    {"WIRE", FLT_MM, 0, GsyPluck, hy_wire},
};
#define HY_N ((int)(sizeof HY_RECIPES / sizeof HY_RECIPES[0]))
int granola_synth_recipes(void) { return HY_N; }
static int hy_ix(int r) { return r < 0 ? 0 : r >= HY_N ? HY_N - 1 : r; }
const char *granola_synth_recipe_name(int r) { return HY_RECIPES[hy_ix(r)].name; }
int granola_synth_recipe_octave(int r) { return HY_RECIPES[hy_ix(r)].oct; }
int granola_synth_recipe_style(int r) { return HY_RECIPES[hy_ix(r)].style; }
static const granola_synth_param HY_PARAMS[GranolaSynthParams] = {
    {"ALGO", 0, 7, 0, GsyFm},         {"RATIO A", 0, 35, 0, GsyFm},     {"RATIO B", 0, 360, 0, GsyFm},
    {"HARM", 37, 89, 63, GsyFm},      {"INHARM", 0, 127, 0, GsyFm},     {"FEEDBACK", 0, 127, 0, GsyFm},
    {"MOD A", 0, 127, 0, GsyFm},      {"MOD B", 0, 127, 0, GsyFm},      {"MOD DECAY", 0, 127, 0, GsyFm},
    {"X / Y", 0, 127, 64, GsyFm},
    {"WAVE", 0, 120, 0, GsyHive},     {"SPREAD", 0, 127, 0, GsyHive},   {"ANIMATE", 0, 127, 0, GsyHive},
    {"NOISE", 0, 127, 0, GsyHive},
    {"BLEND", 0, 127, 0, GsyVoice},
    {"CUTOFF", 0, 127, 0, GsyVoice},  {"RESONANCE", 0, 127, 0, GsyVoice}, {"FILTER ENV", 0, 127, 64, GsyVoice},
    {"ATTACK", 0, 127, 0, GsyVoice},  {"DECAY", 0, 127, 0, GsyVoice},   {"SUSTAIN", 0, 127, 0, GsyVoice},
    {"RELEASE", 0, 127, 0, GsyVoice}, {"DRIVE", 0, 100, 0, GsyVoice},
};
const granola_synth_param *granola_synth_param_info(int p) { return &HY_PARAMS[p < 0 ? 0 : p >= GranolaSynthParams ? GranolaSynthParams - 1 : p]; }
static void hy_draw(int r, uint32_t seed, sound_t *f, sound_t *w, int32_t *blend)
{
    gctx_t g;
    const hy_recipe_t *rc = &HY_RECIPES[hy_ix(r)];
    rnd_seed(&g.r, seed ? seed : 1u);
    g.ind = RI(&g, 20, 80); g.idm = RI(&g, 20, 80); g.abs_ = RI(&g, 0, 100);
    memset(f, 0, sizeof *f); memset(w, 0, sizeof *w);
    lfos_off(f); lfos_off(w);
    f->mach = ENG_FMT; w->mach = ENG_SWM;
    f->fmach = rc->fmach; w->fmach = FLT_MM;
    *blend = 0;
    rc->fn(f, w, blend, &g);
    f->amp[A_MODE] = 1;                          /* (ADSR, always: ATTACK, DECAY, SUSTAIN and RELEASE all mean something) */
    if (!f->amp[A_VOL]) level(f, 112);
    f->fx[X_OD] = (uint8_t)clampi(f->fx[X_OD] * 100 / 127, 0, 100);
    f->seed = w->seed = seed;
}
static void hy_values(const sound_t *f, const sound_t *w, int32_t blend, int16_t *v)
{
    v[GsyAlgo] = f->syn[FT_ALGO]; v[GsyRatioA] = f->syn[FT_RATA]; v[GsyRatioB] = f->syn[FT_RATB]; v[GsyHarm] = f->syn[FT_HARM];
    v[GsyInharm] = f->syn[FT_DTUN]; v[GsyFeedback] = f->syn[FT_FDBK]; v[GsyModA] = f->syn[FT_ALEV]; v[GsyModB] = f->syn[FT_BLEV];
    v[GsyModDecay] = f->syn[FT_ADEC]; v[GsyXY] = f->syn[FT_MIX];
    v[GsyWave] = w->syn[SW_SWRM]; v[GsySpread] = w->syn[SW_DET]; v[GsyAnimate] = w->syn[SW_ANIM]; v[GsyNoise] = w->syn[SW_NMOD];
    v[GsyBlend] = (int16_t)blend;
    v[GsyCutoff] = f->flt[F_FREQ]; v[GsyResonance] = f->flt[F_RESO]; v[GsyFilterEnv] = f->flt[F_ENV];
    v[GsyAttack] = f->amp[A_ATK]; v[GsyDecay] = f->amp[A_DEC]; v[GsySustain] = f->amp[A_SUS]; v[GsyRelease] = f->amp[A_REL];
    v[GsyDrive] = f->fx[X_OD];
}
static int16_t hy_c(const int16_t *v, int p) { const granola_synth_param *d = &HY_PARAMS[p]; return (int16_t)clampi(v[p], d->lo, d->hi); }
static void hy_apply(const int16_t *v, sound_t *f, sound_t *w, int32_t *blend)
{
    int32_t bshift = (int32_t)hy_c(v, GsyModDecay) - f->syn[FT_ADEC];   /* (B's decay keeps its distance from A's) */
    SY(f, FT_ALGO, hy_c(v, GsyAlgo)); SY(f, FT_RATA, hy_c(v, GsyRatioA)); SY(f, FT_RATB, hy_c(v, GsyRatioB)); SY(f, FT_HARM, hy_c(v, GsyHarm));
    SY(f, FT_DTUN, hy_c(v, GsyInharm)); SY(f, FT_FDBK, hy_c(v, GsyFeedback)); SY(f, FT_ALEV, hy_c(v, GsyModA)); SY(f, FT_BLEV, hy_c(v, GsyModB));
    SY(f, FT_ADEC, hy_c(v, GsyModDecay)); SY(f, FT_BDEC, clampi(f->syn[FT_BDEC] + bshift, 0, 127)); SY(f, FT_MIX, hy_c(v, GsyXY));
    SY(w, SW_SWRM, hy_c(v, GsyWave)); SY(w, SW_DET, hy_c(v, GsySpread)); SY(w, SW_ANIM, hy_c(v, GsyAnimate)); SY(w, SW_NMOD, hy_c(v, GsyNoise));
    *blend = hy_c(v, GsyBlend);
    f->flt[F_FREQ] = (uint8_t)hy_c(v, GsyCutoff); f->flt[F_RESO] = (uint8_t)hy_c(v, GsyResonance); f->flt[F_ENV] = (uint8_t)hy_c(v, GsyFilterEnv);
    f->amp[A_ATK] = (uint8_t)hy_c(v, GsyAttack); f->amp[A_DEC] = (uint8_t)hy_c(v, GsyDecay); f->amp[A_SUS] = (uint8_t)hy_c(v, GsySustain);
    f->amp[A_REL] = (uint8_t)hy_c(v, GsyRelease); f->fx[X_OD] = (uint8_t)hy_c(v, GsyDrive);
}
void granola_synth_draw(int recipe, uint32_t seed, int16_t *values)
{
    sound_t f, w;
    int32_t b;
    hy_draw(recipe, seed, &f, &w, &b);
    hy_values(&f, &w, b, values);
}
static void hy_ratio(char *t, int size, int32_t q)   /* (quarters) */
{
    if (q % 4 == 0) snprintf(t, (size_t)size, "%d", (int)(q / 4));
    else snprintf(t, (size_t)size, "%d.%s", (int)(q / 4), q % 4 == 2 ? "5" : q % 4 == 1 ? "25" : "75");
}
void granola_synth_value_text(int p, int v, char *out, int size)
{
    const granola_synth_param *d = granola_synth_param_info(p);
    char a[12], b[12];
    if (size <= 0) return;
    v = clampi(v, d->lo, d->hi);
    if (p == GsyAlgo) snprintf(out, (size_t)size, "ALGO %d", v + 1);
    else if (p == GsyRatioA) { hy_ratio(a, sizeof a, FT_RA4[v]); snprintf(out, (size_t)size, "x%s", a); }
    else if (p == GsyRatioB) { hy_ratio(a, sizeof a, FT_RC4[v / 19]); hy_ratio(b, sizeof b, FT_RC4[v % 19]); snprintf(out, (size_t)size, "%s : %s", a, b); }
    else if (d->mid) snprintf(out, (size_t)size, "%+d", v - d->mid);
    else snprintf(out, (size_t)size, "%d%%", (int)((v - d->lo) * 100 / (d->hi - d->lo)));
}
/* the render: blocks of CTL samples, notes started and released at the block they fall in (under a millisecond) */
typedef struct { vck_t chain; ftck_t ft; swck_t sw; } hy_ck_t;
typedef struct {
    vchain_t chain; ftv_t ft; swv_t sw; lfo_st_t lf, lw; hy_ck_t moving;
    uint32_t random, blocks, age; int32_t note16, vel, off_at; uint8_t on, gate;
} hy_voice_t;
static void hy_cook(hy_ck_t *c, const sound_t *f, const sound_t *w)
{
    vck_cook(&c->chain, f);
    ft_cook(&c->ft, f);
    sw_cook(&c->sw, w);
    c->sw.gm = 0;                                /* (HIVE's main oscillator off: 4-OP is the core) */
    c->sw.gs = 13775;                            /* (each of the six as at MIX 127) */
}
#define HY_VOICES 8
/* The hybrid played live (granola_synth.h: granola_hybrid_*), and the offline render built on it, so the two
 * are the same instrument. Notes wait in a queue, in order of their start (frames on the instrument's own
 * clock); a render plays CTL frames at a time, starting the notes that fall in each block. */
typedef struct { int32_t start, length; int16_t note; uint8_t velocity; } hy_note_t;
struct granola_hybrid {
    sound_t f, w;
    hy_ck_t ck;
    int32_t gf, gw;
    int modulated;
    sound_t df, dw;                              /* the sounds as drawn (before the values), for granola_hybrid_modulate */
    int16_t base[GranolaSynthParams], off[GranolaSynthParams];   /* the values made with, and the offsets on them now */
    uint32_t stamp, seed;
    int32_t clock;
    hy_voice_t v[HY_VOICES];
    hy_note_t *queue; int queued, capacity;
};
/* BLEND: equal power (the swarm of six, unrelated phases, sits near the FM core's level as it is) */
static void hy_blend(granola_hybrid *h, int32_t blend)
{
    double t = (double)blend / 127.0 * 1.5707963267948966;
    h->gf = (int32_t)(cos(t) * 32767.0);
    h->gw = (int32_t)(sin(t) * 32767.0);
}
granola_hybrid *granola_hybrid_new(int recipe, uint32_t seed, const int16_t *values, int capacity)
{
    granola_hybrid *h = (granola_hybrid *)calloc(1, sizeof *h);
    int32_t blend;
    uint32_t k;
    if (!h) return 0;
    h->capacity = capacity > 0 ? capacity : 1;
    h->queue = (hy_note_t *)calloc((size_t)h->capacity, sizeof(hy_note_t));
    if (!h->queue) { free(h); return 0; }
    h->seed = seed;
    hy_draw(recipe, seed, &h->df, &h->dw, &blend);
    h->f = h->df; h->w = h->dw;
    memcpy(h->base, values, sizeof h->base);
    hy_apply(values, &h->f, &h->w, &blend);
    for (k = 0; k < NLFO; k++) h->modulated |= lfo_on(&h->f.lfo[k]) | lfo_on(&h->w.lfo[k]);
    hy_cook(&h->ck, &h->f, &h->w);
    hy_blend(h, blend);
    return h;
}
/* ARSONIST's LFOS (build 163): the values made with, each moved by its offset (0: as made), the sounds applied and
 * cooked again; the voices read the cooked sound each block, so a note sounding follows. Only when the offsets
 * changed; nothing allocated (the audio thread's). */
void granola_hybrid_modulate(granola_hybrid *h, const int16_t *offset)
{
    int16_t v[GranolaSynthParams];
    int32_t blend;
    int p;
    if (!memcmp(offset, h->off, sizeof h->off)) return;
    memcpy(h->off, offset, sizeof h->off);
    for (p = 0; p < GranolaSynthParams; p++) v[p] = (int16_t)clampi(h->base[p] + offset[p], HY_PARAMS[p].lo, HY_PARAMS[p].hi);
    h->f = h->df; h->w = h->dw;
    hy_apply(v, &h->f, &h->w, &blend);
    hy_cook(&h->ck, &h->f, &h->w);
    hy_blend(h, blend);
}
void granola_hybrid_free(granola_hybrid *h) { if (h) { free(h->queue); free(h); } }
int32_t granola_hybrid_clock(const granola_hybrid *h) { return h->clock; }
/* a note at `start` (the instrument's clock), `length` frames; refused (0) when the queue is full */
int granola_hybrid_note(granola_hybrid *h, int32_t start, int32_t length, int note, int velocity)
{
    int i;
    if (h->queued >= h->capacity) return 0;
    for (i = h->queued; i > 0 && h->queue[i - 1].start > start; i--) h->queue[i] = h->queue[i - 1];
    h->queue[i].start = start; h->queue[i].length = length; h->queue[i].note = (int16_t)note; h->queue[i].velocity = (uint8_t)velocity;
    h->queued++;
    return 1;
}
/* every voice let go (as its note's end would) */
void granola_hybrid_release(granola_hybrid *h)
{
    uint32_t k;
    h->queued = 0;
    for (k = 0; k < HY_VOICES; k++) if (h->v[k].on && h->v[k].gate) h->v[k].off_at = h->clock;
}
int granola_hybrid_active(const granola_hybrid *h) { int n = 0; uint32_t k; for (k = 0; k < HY_VOICES; k++) n += h->v[k].on; return n; }
/* CTL frames (mono, written) */
void granola_hybrid_block(granola_hybrid *h, float *out)
{
    int32_t mix[CTL], i;
    const int32_t end = h->clock + CTL;
    uint32_t k;
    int used = 0;
    memset(mix, 0, sizeof mix);
    while (used < h->queued && h->queue[used].start < end) {   /* (the notes starting in this block) */
        const hy_note_t *q = &h->queue[used++];
        hy_voice_t *x = &h->v[0];
        for (k = 0; k < HY_VOICES; k++)               /* (a free voice, else the oldest) */
            if (!h->v[k].on) { x = &h->v[k]; break; } else if (h->v[k].age < x->age) x = &h->v[k];
        memset(x, 0, sizeof *x);
        x->on = x->gate = 1; x->age = ++h->stamp;
        x->note16 = clampi(q->note, 12, 120) << 16; x->vel = clampi(q->velocity, 1, 127);
        x->off_at = q->start + maxi(q->length, CTL);
        x->random = h->seed ^ (h->stamp * 0x9e3779b9u) ^ 0x2545f491u;
        x->moving = h->ck;
        vc_on(&x->chain, &h->ck.chain, 1);
        ft_on(&x->ft, &h->ck.ft, 1);
        sw_on(&x->sw, 1, h->seed ^ h->stamp);
    }
    if (used) { memmove(h->queue, h->queue + used, sizeof(hy_note_t) * (size_t)(h->queued - used)); h->queued -= used; }
    for (k = 0; k < HY_VOICES; k++) {
        hy_voice_t *x = &h->v[k];
        int32_t a[CTL], b[CTL];
        const hy_ck_t *c = &h->ck;
        if (!x->on) continue;
        if (x->gate && x->off_at < end) { x->gate = 0; vc_off(&x->chain, &x->moving.chain); ft_off(&x->ft); }
        if (h->modulated) {
            if ((x->blocks++ % LFO_EVERY) == 0) {
                int32_t mf[NLFO] = {0}, mw[NLFO] = {0};
                sound_t sf = h->f, sw = h->w;
                port_lfo_step(&sf, &x->lf, mf, &x->random, x->blocks == 1); lfo_apply(&sf, mf);
                port_lfo_step(&sw, &x->lw, mw, &x->random, x->blocks == 1); lfo_apply(&sw, mw);
                hy_cook(&x->moving, &sf, &sw);
            }
            c = &x->moving;
        }
        ft_render(&x->ft, &c->ft, note_inc(x->note16), x->note16, a);
        if (h->gw) sw_render(&x->sw, &c->sw, x->note16, b); else memset(b, 0, sizeof b);
        for (i = 0; i < CTL; i++) a[i] = mulq15(a[i], h->gf) + mulq15(b[i], h->gw);
        if (!vc_block(&x->chain, &c->chain, a, x->note16, x->vel)) x->on = 0;
        for (i = 0; i < CTL; i++) mix[i] += a[i];
    }
    for (i = 0; i < CTL; i++) out[i] = (float)mix[i] * (1.f / 32768.f);
    h->clock = end;
}
void granola_synth_render(int recipe, uint32_t seed, const int16_t *values, const granola_synth_note *notes, int count, float *out, int frames)
{
    granola_hybrid *h = granola_hybrid_new(recipe, seed, values, count + 1);
    int n = 0, at, i;
    if (!h) { memset(out, 0, sizeof(float) * (size_t)frames); return; }
    for (at = 0; at < frames; at += CTL) {
        float b[CTL];
        for (; n < count && notes[n].start < at + CTL; n++) granola_hybrid_note(h, notes[n].start, notes[n].length, notes[n].note, notes[n].velocity);
        granola_hybrid_block(h, b);
        for (i = 0; i < CTL && at + i < frames; i++) out[at + i] = b[i];
    }
    granola_hybrid_free(h);
}
