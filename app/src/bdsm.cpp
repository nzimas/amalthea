// BDSM's controls, recipes and draws (bdsm.hpp). The ranges are the reference manual's: PITCH 30 .. 1500 Hz, the
// envelopes' falls up to 3 s, the pitch envelope up to +600 Hz, the STEPS knob's seven positions, the four menus.
#include "bdsm.hpp"
#include "rhythm_distance.hpp"
#include "rhythm_shape.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
namespace amalthea {
namespace {
std::string fmt(const char *format, double v) { char b[32]; std::snprintf(b, sizeof b, format, v); return b; }
float knob(const BdsmPatch &p, int k) { return p.v[size_t(k)] / float(BdsmKnob); }
uint32_t mix32(uint32_t h) { h ^= h >> 16; h *= 0x85ebca6bu; h ^= h >> 13; h *= 0xc2b2ae35u; h ^= h >> 16; return h; }
uint32_t next(uint32_t &s) { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
float uni(uint32_t &s) { return float(next(s) >> 8) * (1.f / 16777216.f); }
std::string seconds(float v) {   // a fall to -60 dB: 2 ms .. 3 s, most of the knob in the drums' range
  const float t = .002f + 3.f * v * v * std::sqrt(v);
  return t < 1 ? fmt("%.0f MS", t * 1000) : fmt("%.2f S", t);
}
const char *const Names[BdsmParams] = {"WAVE", "PITCH", "PITCH DECAY", "PITCH AMOUNT", "NOISE", "FILTER", "CUTOFF", "RESONANCE",
                                       "CUTOFF DECAY", "CUTOFF AMOUNT", "DECAY", "VOLUME", "EFFECT", "MODE", "AMOUNT", "MIX",
                                       "STEPS", "ALT STEPS", "RANDOM SKIPS", "MOD TO", "STEP MOD", "MOD ASSIGN", "TEMPO", "CABLE 1", "CABLE 2"};
const int Steps[BdsmParams] = {2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, BdsmEffects, 2, 0, 0, BdsmStepPositions, 2, 0, 3, 0, BdsmAssigns, BdsmTempos, BdsmCables, BdsmCables};
const char *const EffectNames[BdsmEffects] = {"DISTORTION", "2ND OSC", "PHASER", "FLANGER", "CHORUS"};
const char *const AssignNames[BdsmAssigns] = {"CUTOFF", "VOL DECAY", "PITCH AMT", "CUT AMT", "VOLUME", "EFFECT"};
const char *const CableNames[BdsmCables] = {"-", "CLOCK > TRIG", "CLOCK > PITCH", "CLOCK > NOISE", "CLOCK > CUTOFF", "MOD > PITCH", "MOD > NOISE",
                                            "MOD > CUTOFF", "TRIG > PITCH", "TRIG > NOISE", "TRIG > CUTOFF", "CLOCK > INPUT", "DEAD INPUT"};
const int Lengths[2][BdsmStepPositions] = {{0, 2, 4, 8, 10, 16, 32}, {0, 3, 5, 7, 12, 18, 24}};

// ---- the recipes: each a whole panel (knobs 0 .. 1, switches an index) and how far a draw strays from it. The
// ones marked "book" follow a page of Preset Book #1; the rest follow the manual's suggestions or fill a role.
struct Recipe {
  const char *name;int role;
  float wave, pitch, pdecay, pamount, noise, filter, cutoff, resonance, cdecay, camount, decay, volume;
  float effect, fxmode, fxamount, fxmix, steps, alt, skips, moddest, modamount, assign, tempo, cable1, cable2;
  float jitter;
};
// (switch values: WAVE 0 SAW 1 SQUARE; FILTER 0 LP 1 HP; FX MODE 0 CORROSION 1 RUST; STEPS a position; MOD TO 0 PITCH
// 1 NOISE 2 CUTOFF; TEMPO 0 /8 .. 3 X1 .. 6 X8)
const Recipe Recipes[] = {
  // KICK
  {"IRON LUNG", DrumKick, 1, .00f, .22f, .83f, .00f, 0, .28f, .00f, .33f, .61f, .39f, .83f, 0, 0, .05f, 1, 3, 0, .00f, 1, 1.f, 0, 1, 0, 0, .05f},     // book: KICK & NOISE
  {"RUSTED HEART", DrumKick, 0, .08f, .17f, .83f, .10f, 1, .50f, .67f, .83f, .90f, .33f, .67f, 0, 1, .65f, 1, 5, 0, .05f, 2, .85f, 0, 1, 0, 0, .05f},  // book: RESONANT KICK
  {"DEEP ROD", DrumKick, 1, .00f, .25f, .75f, .00f, 0, .20f, .15f, .30f, .40f, .50f, .75f, 0, 0, .20f, 1, 2, 0, .10f, 0, .08f, 0, 1, 0, 0, .06f},
  {"PILEDRIVER", DrumKick, 0, .03f, .20f, .90f, .05f, 0, .40f, .30f, .25f, .55f, .30f, .90f, 0, 0, .55f, 1, 3, 0, .25f, 1, .35f, 0, 2, 0, 0, .06f},
  // SNARE
  {"SPLINTER", DrumSnare, 1, .38f, .12f, .50f, .62f, 0, .58f, .30f, .15f, .50f, .32f, .80f, 0, 0, .40f, 1, 5, 0, .55f, 1, .30f, 0, 3, 0, 0, .07f},
  {"SCRAPE", DrumSnare, 0, .45f, .08f, .40f, .85f, 1, .32f, .45f, .10f, .35f, .34f, .78f, 0, 1, .35f, 1, 5, 0, .60f, 2, .40f, 0, 3, 0, 0, .07f},
  {"BRANDING IRON", DrumSnare, 1, .30f, .10f, .60f, .70f, 0, .62f, .40f, .18f, .45f, .36f, .75f, BeFlanger, 1, .45f, 1, 3, 0, .45f, 1, .25f, 0, 3, 0, 0, .07f},
  // HATS
  {"SWARF", DrumHats, 1, .90f, .02f, .20f, 1.f, 1, .76f, .30f, .05f, .20f, .16f, .70f, 0, 1, .30f, 1, 5, 0, .35f, 2, .30f, 0, 3, 0, 0, .05f},
  {"TICKER", DrumHats, 0, .80f, .02f, .10f, .92f, 1, .84f, .15f, .03f, .10f, .12f, .65f, 0, 0, .25f, 1, 3, 0, .20f, 2, .20f, 0, 4, 0, 0, .05f},
  {"CHIPPED", DrumHats, 1, .05f, .05f, .10f, .95f, 0, .45f, .05f, .05f, .10f, .25f, .67f, 0, 1, .90f, 1, 5, 0, .20f, 2, .50f, 0, 3, 0, 0, .05f},     // book: 8-BIT NOISE
  // METAL
  {"ANVIL CHORUS", DrumMetal, 1, .62f, .02f, .90f, .10f, 1, .55f, .85f, .10f, .30f, .35f, .80f, BeSecondOsc, 1, .58f, 1, 5, 0, .50f, 0, .25f, 0, 3, 0, 0, .06f},
  {"BRIDGE CABLE", DrumMetal, 0, .70f, .05f, .60f, .20f, 0, .70f, .80f, .20f, .40f, .45f, .75f, BeSecondOsc, 0, .37f, 1, 3, 0, .40f, 0, .15f, 0, 2, 0, 0, .06f},
  {"BELL FOUNDRY", DrumMetal, 1, .55f, .04f, .70f, .05f, 1, .60f, .90f, .30f, .30f, .60f, .70f, BePhaser, 1, .35f, 1, 4, 0, .45f, 2, .30f, 0, 3, 0, 0, .06f},
  // NOISE
  {"WALL OF HISS", DrumNoise, 0, .60f, .05f, .10f, .17f, 0, .22f, .10f, .05f, .15f, .50f, .67f, 0, 1, .83f, 1, 0, 0, .05f, 2, .50f, 0, 6, 0, 0, .06f},  // book: HARSH NOISE WALL
  {"SEIZURE", DrumNoise, 0, .80f, .33f, .50f, .50f, 0, .78f, .10f, .50f, .67f, .42f, .83f, 0, 0, .60f, 1, 3, 0, .05f, 1, .60f, 0, 2, 0, 0, .06f},     // book: IBUPROFEN 600mg
  {"BLOWN FUSE", DrumNoise, 1, .83f, .05f, .05f, .05f, 1, .25f, .50f, .05f, .10f, .50f, .83f, 0, 0, .50f, 1, 0, 0, .05f, 1, .67f, 0, 4, 0, 0, .06f},  // book: ELECTRIC FAILURE
  // PERC
  {"FUSE WIRE", DrumPerc, 0, .05f, .33f, .50f, .05f, 0, .90f, .05f, .05f, .10f, .90f, .83f, 0, 0, .50f, 1, 0, 0, .67f, 1, .67f, 0, 5, BcClockNoise, 0, .05f},            // book: TICKING TIME-BOMB
  {"GEARBOX", DrumPerc, 0, .05f, .20f, .50f, .50f, 0, .05f, .05f, .83f, .83f, .33f, .83f, 0, 0, .50f, 1, 0, 0, .50f, 1, .67f, 0, 3, BcClockTrigger, BcModCutoff, .05f}, // book: COMPLEX RHYTHM
  {"CLICKWORK", DrumPerc, 1, .20f, .05f, .30f, .10f, 0, .25f, .55f, .02f, 1.f, .12f, .80f, 0, 0, .25f, 1, 5, 0, .50f, 2, .35f, 0, 3, 0, 0, .06f},
  // TEXTURE
  {"FALLING SKY", DrumTexture, 0, .83f, .05f, .05f, .05f, 1, .50f, .95f, .83f, .95f, .95f, .67f, 0, 1, .60f, 1, 0, 0, .50f, 2, .95f, 0, 5, 0, 0, .04f},  // book: PULLED FROM THE SKY
  {"DETONATOR", DrumTexture, 1, .05f, .05f, .50f, .25f, 0, .05f, .05f, .05f, .83f, .33f, .83f, 0, 0, .60f, 1, 0, 0, .83f, 2, .83f, 0, 3, 0, 0, .05f},  // book: EXPLOSIONS
  {"FURNACE DRONE", DrumTexture, 0, .25f, .30f, .20f, .30f, 0, .45f, .40f, .40f, .30f, 1.f, .75f, BeChorus, 1, .30f, 1, 5, 0, .00f, 0, .10f, 0, 6, 0, 0, .05f},
  {"SINGING WIRE", DrumTexture, 0, .10f, .05f, .05f, 1.f, 0, .00f, 1.f, .00f, .00f, .40f, .70f, 0, 0, .10f, 1, 5, 0, .30f, 2, .50f, 0, 3, BcDeadInput, 0, .04f},
  // PULSE
  {"ACID BILE", DrumPulse, 1, .17f, .17f, .50f, .03f, 0, .70f, .45f, .33f, .83f, .61f, .83f, 0, 0, .10f, 1, 5, 0, .22f, 0, .44f, 0, 2, 0, 0, .05f},    // book: ACID REFLUX
  {"TREADMILL", DrumPulse, 0, .05f, .05f, .05f, .05f, 0, .05f, .05f, .50f, .33f, .33f, .83f, 0, 0, .50f, 1, 5, 0, .55f, 0, .50f, 0, 2, BcClockTrigger, 0, .05f},  // book: REPETITIVE BASSLINE
  {"MICROTONE", DrumPulse, 1, .20f, .00f, .00f, .00f, 0, .55f, .30f, .20f, .40f, .25f, .75f, BeSecondOsc, 0, .50f, 1, 3, 0, .30f, 0, .45f, 0, 3, 0, 0, .05f},
  // ---- build 133: book variants and our own (appended: a session keeps its recipes by number)
  {"KICK & STATIC", DrumKick, 1, .02f, .25f, .80f, .00f, 0, .35f, .10f, .30f, .50f, .40f, .85f, 0, 0, .10f, 1, 5, 0, .30f, 1, 1.f, 0, 3, 0, 0, .05f},   // book variant: KICK & NOISE, the noise on every other step
  {"SLEDGE", DrumKick, 1, .00f, .30f, .95f, .02f, 0, .30f, .35f, .35f, .50f, .55f, .92f, 0, 0, .35f, 1, 3, 0, .40f, 2, .35f, BaDecay, 3, 0, 0, .05f},
  {"SUBSONIC", DrumKick, 0, .00f, .35f, .60f, .00f, 0, .22f, .20f, .40f, .40f, .62f, .80f, BeChorus, 0, .20f, .40f, 3, 1, .35f, 2, .40f, BaPitchAmount, 3, 0, 0, .05f},
  {"RIVET GUN", DrumSnare, 1, .42f, .06f, .35f, .70f, 1, .40f, .50f, .08f, .40f, .30f, .80f, BeFlanger, 1, .60f, .70f, 5, 0, .50f, 1, .30f, 0, 3, 0, 0, .07f},
  {"CORRODED SNARE", DrumSnare, 0, .35f, .10f, .55f, .75f, 0, .65f, .25f, .20f, .50f, .34f, .82f, 0, 0, .70f, .80f, 5, 0, .55f, 2, .45f, BaCutoff, 3, 0, 0, .07f},   // book variant: IBUPROFEN 600mg
  {"SHEET METAL", DrumSnare, 0, .55f, .04f, .30f, .60f, 0, .70f, .60f, .10f, .30f, .32f, .78f, BeSecondOsc, 1, .66f, 1, 3, 0, .50f, 0, .20f, 0, 3, BcTriggerCutoff, 0, .07f},
  {"SPARKS", DrumHats, 1, .95f, .02f, .20f, .90f, 1, .70f, .40f, .02f, .20f, .12f, .70f, 0, 1, .75f, .70f, 5, 0, .30f, 2, .50f, BaDecay, 4, 0, 0, .05f},
  {"SHAKER CAN", DrumHats, 0, .70f, .02f, .10f, 1.f, 1, .62f, .20f, .04f, .30f, .16f, .68f, BePhaser, 0, .50f, .60f, 4, 1, .25f, 2, .60f, BaVolume, 4, 0, 0, .05f},
  {"OPEN GRATE", DrumHats, 1, .85f, .02f, .10f, .95f, 1, .58f, .45f, .10f, .20f, .30f, .66f, BeFlanger, 1, .40f, .50f, 5, 0, .55f, 2, .70f, BaDecay, 3, 0, 0, .05f},
  {"CHAIN LINK", DrumMetal, 1, .48f, .03f, .70f, .15f, 0, .62f, .75f, .15f, .35f, .38f, .76f, BeSecondOsc, 0, .73f, 1, 5, 1, .45f, 0, .35f, 0, 3, BcTriggerPitch, 0, .06f},
  {"SCRAPYARD BELL", DrumMetal, 0, .66f, .05f, .50f, .05f, 0, .75f, .90f, .40f, .25f, .55f, .70f, BeChorus, 1, .40f, .60f, 3, 1, .50f, 2, .50f, BaEffect, 3, 0, 0, .06f},
  {"GONG FACTORY", DrumMetal, 1, .35f, .30f, .15f, .10f, 0, .55f, .92f, .60f, .20f, .80f, .68f, BePhaser, 1, .45f, .70f, 3, 0, .60f, 2, .45f, BaCutoffAmount, 2, 0, 0, .06f},
  {"RADIO GHOST", DrumNoise, 0, .70f, .05f, .05f, .85f, 1, .35f, .70f, .10f, .30f, .45f, .78f, BeFlanger, 0, .70f, .80f, 0, 0, .20f, 2, .70f, BaCutoff, 5, BcClockCutoff, 0, .06f},   // book variant: ELECTRIC FAILURE
  {"STATIC STORM", DrumNoise, 1, .40f, .05f, .10f, 1.f, 0, .40f, .30f, .20f, .50f, .60f, .70f, 0, 1, .90f, 1, 0, 0, .10f, 2, .60f, BaEffect, 6, 0, 0, .06f},   // book variant: HARSH NOISE WALL, rusted
  {"GRINDER", DrumNoise, 1, .25f, .20f, .30f, .60f, 0, .55f, .55f, .30f, .60f, .40f, .85f, 0, 0, .80f, 1, 5, 0, .20f, 1, .60f, 0, 5, BcClockPitch, 0, .06f},
  {"TIN DRUM", DrumPerc, 0, .30f, .08f, .60f, .10f, 0, .50f, .60f, .15f, .50f, .20f, .82f, 0, 0, .10f, 1, 5, 0, .45f, 0, .50f, 0, 3, 0, 0, .07f},
  {"POWER STATION", DrumPerc, 1, .12f, .10f, .40f, .30f, 0, .40f, .50f, .20f, .70f, .25f, .84f, BePhaser, 1, .30f, .50f, 2, 1, .30f, 2, .60f, BaPitchAmount, 4, 0, 0, .06f},
  {"TELEGRAPH", DrumPerc, 1, .50f, .02f, .10f, .02f, 1, .30f, .30f, .03f, .30f, .06f, .78f, 0, 1, .30f, 1, 4, 1, .50f, 2, .50f, BaVolume, 4, 0, 0, .05f},   // book variant: TICKING TIME-BOMB
  {"FEEDBACK HALL", DrumTexture, 0, .15f, .05f, .05f, .90f, 0, .50f, .97f, .70f, .30f, .85f, .62f, BeFlanger, 1, .55f, .90f, 5, 0, .30f, 2, .40f, BaCutoff, 2, BcDeadInput, 0, .04f},
  {"COLLAPSE", DrumTexture, 1, .02f, .60f, .30f, .60f, 0, .10f, .20f, .60f, .85f, .90f, .85f, 0, 1, .70f, 1, 3, 0, .75f, 2, .50f, BaCutoffAmount, 2, 0, 0, .05f},   // book variant: EXPLOSIONS
  {"ENGINE ROOM", DrumTexture, 0, .10f, .10f, .10f, .70f, 0, .40f, .50f, .20f, .40f, 1.f, .70f, BeChorus, 0, .30f, .50f, 0, 0, .05f, 2, .30f, BaCutoff, 6, BcClockInput, 0, .05f},
  {"BILE DUCT", DrumPulse, 1, .14f, .20f, .30f, .02f, 0, .55f, .75f, .30f, .80f, .50f, .82f, 0, 0, .35f, 1, 5, 1, .30f, 0, .50f, 0, 3, 0, 0, .05f},   // book variant: ACID REFLUX
  {"CONVEYOR", DrumPulse, 0, .08f, .05f, .10f, .03f, 0, .25f, .55f, .40f, .50f, .35f, .82f, BeChorus, 1, .40f, .60f, 3, 1, .40f, 0, .40f, 0, 3, BcClockTrigger, 0, .05f},   // book variant: REPETITIVE BASSLINE
  {"PISTON", DrumPulse, 1, .10f, .03f, .20f, .00f, 0, .45f, .40f, .15f, .60f, .20f, .84f, BePhaser, 0, .40f, .70f, 4, 0, .25f, 2, .60f, BaCutoffAmount, 4, 0, 0, .05f},
  {"DRIP FEED", DrumPulse, 0, .30f, .00f, .00f, .00f, 0, .50f, .65f, .20f, .50f, .18f, .78f, BeFlanger, 0, .30f, .50f, 3, 1, .45f, 0, .70f, 0, 4, 0, 0, .05f},
};
constexpr int RecipeCount = int(sizeof Recipes / sizeof *Recipes);

void apply(BdsmPatch &p, const Recipe &r, uint32_t &s) {
  const float f[BdsmParams] = {r.wave, r.pitch, r.pdecay, r.pamount, r.noise, r.filter, r.cutoff, r.resonance, r.cdecay, r.camount, r.decay, r.volume,
                               r.effect, r.fxmode, r.fxamount, r.fxmix, r.steps, r.alt, r.skips, r.moddest, r.modamount, r.assign, r.tempo, r.cable1, r.cable2};
  for (int k = 0; k < BdsmParams; ++k) {
    if (Steps[k]) { p.v[size_t(k)] = int16_t(std::clamp(int(std::lround(f[k])), 0, Steps[k] - 1)); continue; }
    const float j = k == BpFxMix ? 0.f : r.jitter * (uni(s) * 2 - 1);
    p.v[size_t(k)] = int16_t(std::clamp(int(std::lround((f[k] + j) * BdsmKnob)), 0, BdsmKnob));
  }
}
int figureOf(int role) { return role == DrumKick ? RfGround : role == DrumSnare ? RfAnswer : role == DrumHats ? RfSteady : role == DrumTexture ? RfLong : RfMotif; }
// A loop in a structured figure: each step thrown until its own value lands where the figure ranks it, so RANDOM SKIPS
// takes the steps away in the figure's order. (The steps stay the seed's own: only their generations are chosen.)
void shapeLoop(BdsmPatch &p, uint32_t seed, int figure) {
  const int n = bdsmLoopLength(p);
  if (!n) return;
  const RhythmShape shape = rhythmShape(seed, figure, n, 4);
  for (int k = 0; k < n; ++k) {
    const int slot = shape.order[k];const float want = 1.f - (float(k) + .5f) / float(n);
    int best = 0;float far = 2;
    for (int g = 0; g < 256; ++g) {
      p.gen[size_t(slot)] = uint8_t(g);
      float skip, mod;bdsmStepValues(p, slot, skip, mod);
      if (std::fabs(skip - want) < far) { far = std::fabs(skip - want); best = g; }
    }
    p.gen[size_t(slot)] = uint8_t(best);
  }
}
void discard(BdsmPatch &p, int from) { for (int i = std::max(0, from); i < BdsmLoopMax; ++i) ++p.gen[size_t(i)]; }
} // namespace

// ---------------------------------------------------------------- the controls
const char *bdsmParamName(int k) { return k >= 0 && k < BdsmParams ? Names[k] : ""; }
int bdsmParamSteps(int k) { return k >= 0 && k < BdsmParams ? Steps[k] : 0; }
int bdsmLength(int position, bool alt) { return Lengths[alt ? 1 : 0][std::clamp(position, 0, BdsmStepPositions - 1)]; }
int bdsmLoopLength(const BdsmPatch &p) { return bdsmLength(p.v[BpSteps], p.v[BpAltSteps] != 0); }
const char *bdsmTempoName(int t) { static const char *n[BdsmTempos] = {"/8", "/4", "/2", "X1", "X2", "X4", "X8"}; return n[std::clamp(t, 0, BdsmTempos - 1)]; }
float bdsmTempoRatio(int t) { static const float r[BdsmTempos] = {.125f, .25f, .5f, 1, 2, 4, 8}; return r[std::clamp(t, 0, BdsmTempos - 1)]; }
const char *bdsmCableName(int c) { return CableNames[std::clamp(c, 0, BdsmCables - 1)]; }
int bdsmMacroParam(int m) { static const int p[BdsmMacros] = {BpPitch, BpPitchAmount, BpNoise, BpCutoff, BpResonance, BpCutoffAmount, BpDecay, BpFxAmount, BpModAmount}; return p[std::clamp(m, 0, BdsmMacros - 1)]; }
const char *bdsmMacroName(int m) { return bdsmParamName(bdsmMacroParam(m)); }
std::string bdsmParamText(const BdsmPatch &p, int k) {
  const int v = p.v[size_t(std::clamp(k, 0, BdsmParams - 1))];
  const float q = v / float(BdsmKnob);
  auto pct = [&] { return std::to_string(int(std::lround(q * 100))) + "%"; };
  switch (k) {
  case BpWave: return v ? "SQUARE" : "SAW";
  case BpPitch: return fmt("%.0f HZ", 30 * std::pow(50.f, q));
  case BpPitchDecay: case BpCutoffDecay: case BpDecay: return seconds(q);
  case BpPitchAmount: return fmt("+%.0f HZ", q * 600);
  case BpFilter: return v ? "HP" : "LP";
  case BpCutoff: { const float hz = 20 * std::pow(2.f, q * 10); return hz < 1000 ? fmt("%.0f HZ", hz) : fmt("%.1f KHZ", hz / 1000); }
  case BpEffect: return EffectNames[std::clamp(v, 0, BdsmEffects - 1)];
  case BpFxMode: return v ? "RUST" : "CORROSION";
  case BpFxAmount:
    switch (p.v[BpEffect]) {
    case BeSecondOsc: { const float st = (p.v[BpFxMode] ? q : q - 1) * 12; return fmt(st >= 0 ? "+%.1f ST" : "%.1f ST", st); }
    case BePhaser: case BeFlanger: case BeChorus: return holosSyncName(holosSyncOfKnob(q));
    default: return pct();
    }
  case BpSteps: { const int n = bdsmLoopLength(p); return n ? std::to_string(n) : std::string("OFF"); }
  case BpAltSteps: return v ? "3 5 7 12 18 24" : "2 4 8 10 16 32";
  case BpModDest: return v == 0 ? "PITCH" : v == 1 ? "NOISE" : AssignNames[std::clamp(int(p.v[BpModAssign]), 0, BdsmAssigns - 1)];
  case BpModAssign: return AssignNames[std::clamp(v, 0, BdsmAssigns - 1)];
  case BpTempo: return bdsmTempoName(v);
  case BpCable1: case BpCable2: return bdsmCableName(v);
  }
  return pct();
}
float bdsmBar(const BdsmPatch &p, int k) {
  const int s = bdsmParamSteps(k), v = p.v[size_t(std::clamp(k, 0, BdsmParams - 1))];
  return s > 1 ? v / float(s - 1) : v / float(BdsmKnob);
}
void bdsmSet(BdsmPatch &p, int k, int value) {
  if (k < 0 || k >= BdsmParams) return;
  const int before = bdsmLoopLength(p);
  const int s = Steps[k];
  p.v[size_t(k)] = int16_t(s ? std::clamp(value, 0, s - 1) : std::clamp(value, 0, BdsmKnob));
  if (k == BpSteps || k == BpAltSteps) {   // the STEPS looper: OFF rejects everything, a shorter loop discards its tail
    const int now = bdsmLoopLength(p);
    if (!now) discard(p, 0);
    else if (now < before || !before) discard(p, now);
  }
}
void bdsmStep(BdsmPatch &p, int k, int d, bool coarse) {
  if (k < 0 || k >= BdsmParams || !d) return;
  const int s = Steps[k];
  if (s) {
    const bool wrap = k == BpEffect || k == BpModAssign || k == BpCable1 || k == BpCable2 || s == 2;
    const int v = p.v[size_t(k)] + d;
    bdsmSet(p, k, wrap ? (v % s + s) % s : std::clamp(v, 0, s - 1));
  } else bdsmSet(p, k, p.v[size_t(k)] + d * (coarse ? 100 : 20));
}
void bdsmCheck(BdsmPatch &p) {
  for (int k = 0; k < BdsmParams; ++k) p.v[size_t(k)] = int16_t(Steps[k] ? std::clamp(int(p.v[size_t(k)]), 0, Steps[k] - 1) : std::clamp(int(p.v[size_t(k)]), 0, BdsmKnob));
  p.recipe = int16_t(std::clamp(int(p.recipe), 0, RecipeCount - 1));
}
const char *bdsmSectionName(int s) { static const char *n[BdsmSections] = {"OSCILLATOR", "FILTER", "VOLUME", "EFFECT", "SEQUENCER", "PATCH"}; return n[std::clamp(s, 0, BdsmSections - 1)]; }
int bdsmSectionControls(int s, int *list) {
  static const int c0[] = {BpWave, BpPitch, BpPitchDecay, BpPitchAmount}, c1[] = {BpNoise, BpFilter, BpCutoff, BpResonance, BpCutoffDecay, BpCutoffAmount},
                   c2[] = {BpDecay, BpVolume}, c3[] = {BpEffect, BpFxMode, BpFxAmount, BpFxMix}, c4[] = {BpSteps, BpSkips, BpModDest, BpModAmount, BpTempo},
                   c5[] = {BpCable1, BpCable2, BpModAssign, BpAltSteps};
  const int *src[BdsmSections] = {c0, c1, c2, c3, c4, c5};
  static const int count[BdsmSections] = {4, 6, 2, 4, 5, 4};
  s = std::clamp(s, 0, BdsmSections - 1);
  std::copy(src[s], src[s] + count[s], list);
  return count[s];
}
int bdsmSectionOf(int k) {
  for (int s = 0; s < BdsmSections; ++s) { int l[8]; const int n = bdsmSectionControls(s, l); if (std::find(l, l + n, k) != l + n) return s; }
  return 0;
}

// ---------------------------------------------------------------- the recipes and the draws
int bdsmRecipes() { return RecipeCount; }
const char *bdsmRecipeName(int r) { return Recipes[std::clamp(r, 0, RecipeCount - 1)].name; }
int bdsmRecipeRole(int r) { return Recipes[std::clamp(r, 0, RecipeCount - 1)].role; }
int bdsmRecipeOfRole(int role, uint32_t seed) {
  int list[RecipeCount], n = 0;
  for (int r = 0; r < RecipeCount; ++r) if (Recipes[r].role == role) list[n++] = r;
  return n ? list[mix32(seed) % uint32_t(n)] : 0;
}
void bdsmStepValues(const BdsmPatch &p, int slot, float &skip, float &mod) {
  const uint32_t h = mix32(p.seed * 0x9e3779b1u ^ uint32_t(slot + 1) * 0x85ebca77u ^ uint32_t(p.gen[size_t(slot & (BdsmLoopMax - 1))] + 1) * 0xc2b2ae3du);
  skip = float(h >> 8) * (1.f / 16777216.f);
  mod = float(mix32(h ^ 0x27d4eb2fu) >> 8) * (1.f / 16777216.f);
}
uint32_t bdsmHits(const BdsmPatch &p, int *length) {
  const int n = bdsmLoopLength(p);
  if (length) *length = n;
  uint32_t mask = 0;
  const float skips = knob(p, BpSkips);
  for (int i = 0; i < n; ++i) { float s, m; bdsmStepValues(p, i, s, m); if (s >= skips) mask |= 1u << i; }
  return mask;
}
void bdsmDraw(BdsmPatch &p, uint32_t seed, int recipe) {
  uint32_t s = mix32(seed ? seed : 1) | 1;
  if (recipe < 0 || recipe >= RecipeCount) recipe = int(next(s) % uint32_t(RecipeCount));
  BdsmPatch out;
  apply(out, Recipes[recipe], s);
  out.recipe = int16_t(recipe);
  out.seed = next(s) | 1;
  p = out;
}
void bdsmApplyFeel(BdsmPatch &p, const HolosFeel &f) {
  const float share = feelShareOf(f.density, figureOf(bdsmRecipeRole(p.recipe)), bdsmTempoRatio(p.v[BpTempo]));
  const int n = bdsmLoopLength(p);
  if (!n) p.v[BpSkips] = int16_t(std::lround((1 - share) * BdsmKnob));   // OFF: the chance a step is skipped
  else {   // a loop: SKIPS between the steps' own values, so the share asked for triggers (at least one)
    float sk[BdsmLoopMax];
    for (int i = 0; i < n; ++i) { float m; bdsmStepValues(p, i, sk[i], m); }
    std::sort(sk, sk + n, std::greater<float>());
    const int want = std::clamp(int(std::lround(share * n)), 1, n);
    const float above = sk[want - 1], below = want < n ? sk[want] : 0.f;
    p.v[BpSkips] = int16_t(std::clamp(int(std::floor((above + below) * .5f * BdsmKnob)), 0, BdsmKnob));
    if (p.v[BpSkips] / float(BdsmKnob) > above) p.v[BpSkips] = int16_t(std::floor(above * BdsmKnob));   // (the rounding: the steps above it still play)
  }
  for (int c : {BpCable1, BpCable2}) if (p.v[size_t(c)] == BcClockTrigger) p.v[size_t(c)] = BcNone;   // (CLOCK -> TRIGGER plays every step)
}
void bdsmDrawRhythm(BdsmPatch &p, uint32_t seed, const HolosFeel *feel) {
  uint32_t s = mix32(seed ? seed : 1) | 1;
  int was = 0;const uint32_t before = bdsmHits(p, &was);
  const float skipsWas = knob(p, BpSkips), stepWas = 1 / bdsmTempoRatio(p.v[BpTempo]);
  // the lengths that meet the bar mostly; one draw in eight any position
  static const int likely[] = {3, 3, 3, 5, 5, 5, 5, 2, 2, 6};
  const bool structured = feel && feelStructured(feel->complexity, seed);
  // drawn until at least half the hits move (the most different of the tries otherwise): never a near copy
  BdsmPatch best = p;float bestD = -1;
  for (int tries = 0; tries < 48; ++tries) {
    BdsmPatch q = p;
    q.seed = next(s) | 1;
    q.gen.fill(0);
    int pos = int(q.v[BpSteps]);
    if (!pos || uni(s) < (tries < 8 ? .35f : .8f)) pos = uni(s) < .125f ? 1 + int(next(s) % 6u) : likely[next(s) % 10u];
    q.v[BpSteps] = int16_t(pos);
    // the skips keep the row's character, moved; never none (a loop of every step is the same for every seed)
    const float reach = uni(s) < .3f ? .35f : .2f;
    const float skips = std::clamp(skipsWas + (uni(s) * 2 - 1) * reach, .12f, .8f);
    q.v[BpSkips] = int16_t(std::lround(skips * BdsmKnob));
    // a loop of a step or two on a fast TEMPO is a swarm whatever its SKIPS: the TEMPO comes down till it is none
    if (structured && feel->density < FeelCrowded)
      while (q.v[BpTempo] > 3) {
        const int n = std::max(1, bdsmLoopLength(q));
        const float ratio = bdsmTempoRatio(q.v[BpTempo]), share = feelShareOf(feel->density, figureOf(bdsmRecipeRole(q.recipe)), ratio);
        if (std::max(1.f, std::round(share * float(n))) / float(n) * ratio <= .5f) break;
        --q.v[BpTempo];
      }
    if (structured) shapeLoop(q, next(s), figureOf(bdsmRecipeRole(q.recipe)));
    if (feel) bdsmApplyFeel(q, *feel);   // (the row's DENSITY: its share of the loop's steps)
    int len = 0;const uint32_t hits = bdsmHits(q, &len);
    if (!hits) continue;
    const float d = rhythmHeard({before, was, stepWas}, {hits, len, 1 / bdsmTempoRatio(q.v[BpTempo])});
    if (d >= RhythmNew) { p = q; return; }
    if (d > bestD) { bestD = d; best = q; }
  }
  if (bestD >= 0) p = best; else { p.seed = next(s) | 1; p.gen.fill(0); if (feel) bdsmApplyFeel(p, *feel); }
}
void bdsmVary(BdsmPatch &p, uint32_t seed, float amount) {
  uint32_t s = mix32(seed ? seed : 1) | 1;
  amount = std::clamp(amount, 0.f, 1.f);
  static const int tone[] = {BpPitch, BpPitchDecay, BpPitchAmount, BpNoise, BpCutoff, BpResonance, BpCutoffDecay, BpCutoffAmount, BpDecay, BpVolume, BpFxAmount, BpModAmount};
  for (int k : tone) {
    const float reach = k == BpVolume ? .12f : k == BpModAmount ? .15f : .32f;
    p.v[size_t(k)] = int16_t(std::clamp(int(std::lround((knob(p, k) + (uni(s) * 2 - 1) * reach * amount) * BdsmKnob)), 0, BdsmKnob));
  }
  if (uni(s) < amount * .25f) p.v[BpWave] = int16_t(1 - p.v[BpWave]);
  if (uni(s) < amount * .15f) p.v[BpFilter] = int16_t(1 - p.v[BpFilter]);
  if (uni(s) < amount * .2f) p.v[BpFxMode] = int16_t(1 - p.v[BpFxMode]);
  if (uni(s) < amount * .15f) p.v[BpEffect] = int16_t(next(s) % uint32_t(BdsmEffects));
  if (uni(s) < amount * .15f) p.v[BpModDest] = int16_t(next(s) % 3u);
}
void bdsmDrawSection(BdsmPatch &p, int section, uint32_t seed) {
  uint32_t s = mix32(seed ? seed : 1) | 1;
  auto set = [&](int k, float lo, float hi, float curve = 1) { p.v[size_t(k)] = int16_t(std::lround((lo + (hi - lo) * std::pow(uni(s), curve)) * BdsmKnob)); };
  auto pick = [&](int k, int n) { p.v[size_t(k)] = int16_t(next(s) % uint32_t(n)); };
  switch (std::clamp(section, 0, BdsmSections - 1)) {
  case 0:   // OSCILLATOR: low pitches mostly
    pick(BpWave, 2); set(BpPitch, 0, .9f, 2); set(BpPitchDecay, .02f, .6f, 1.5f); set(BpPitchAmount, 0, 1);
    break;
  case 1:   // FILTER: never shut (a low-pass not too low, a high-pass not too high)
    pick(BpFilter, 2); set(BpNoise, 0, 1);
    if (p.v[BpFilter]) set(BpCutoff, .05f, .75f); else set(BpCutoff, .3f, .95f);
    set(BpResonance, 0, .92f); set(BpCutoffDecay, .02f, .7f, 1.5f); set(BpCutoffAmount, 0, 1);
    break;
  case 2:   // VOLUME: a hit .. a long ring, never a click; never quiet
    set(BpDecay, .08f, .85f, 1.3f); set(BpVolume, .62f, .92f);
    break;
  case 3:   // EFFECT
    pick(BpEffect, BdsmEffects); pick(BpFxMode, 2); set(BpFxAmount, .05f, .9f); set(BpFxMix, .35f, 1);
    break;
  case 4: { // SEQUENCER: another loop, always one that plays
    int was = 0;const uint32_t before = bdsmHits(p, &was);
    static const int likely[] = {3, 3, 3, 5, 5, 5, 5, 2, 2, 6, 4, 1};
    static const int tempos[] = {3, 3, 3, 3, 4, 4, 2, 5};
    for (int tries = 0; tries < 32; ++tries) {
      BdsmPatch q = p;
      q.seed = next(s) | 1; q.gen.fill(0);
      q.v[BpSteps] = int16_t(uni(s) < .1f ? 0 : likely[next(s) % 12u]);
      q.v[BpTempo] = int16_t(tempos[next(s) % 8u]);
      q.v[BpModDest] = int16_t(next(s) % 3u);
      q.v[BpSkips] = int16_t(std::lround((.1f + .62f * uni(s)) * BdsmKnob));
      q.v[BpModAmount] = int16_t(std::lround(.8f * uni(s) * BdsmKnob));
      int len = 0;const uint32_t hits = bdsmHits(q, &len);
      if (len && (!hits || (len == was && hits == before))) continue;
      p = q;
      return;
    }
    break;
  }
  case 5: { // PATCH: none, one or two cables (an INPUT now and then), the assign and the lengths' set
    static const int cables[] = {BcClockTrigger, BcClockPitch, BcClockNoise, BcClockCutoff, BcModPitch, BcModNoise, BcModCutoff,
                                 BcTriggerPitch, BcTriggerNoise, BcTriggerCutoff, BcClockInput, BcDeadInput};
    const float r = uni(s);
    const int c1 = r < .25f ? BcNone : cables[next(s) % (uni(s) < .85f ? 10u : 12u)];
    int c2 = r < .7f ? BcNone : cables[next(s) % 10u];
    if (c2 == c1) c2 = BcNone;
    p.v[BpCable1] = int16_t(c1); p.v[BpCable2] = int16_t(c2);
    pick(BpModAssign, BdsmAssigns);
    bdsmSet(p, BpAltSteps, int(next(s) % 2u));
    break;
  }
  }
}
} // namespace amalthea
