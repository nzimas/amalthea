// GLEETCH's controls, recipes and loop (gleetch.hpp).
//
// The knobs follow Ephemere's own ranges and skews (a JUCE range: real = start + (end - start) x knob^(1 / skew)), so a
// knob stands where Ephemere's would. The recipes are GLEETCH's own: each draws a part inside a role's profile, and the
// profiles take their shapes from how Ephemere's factory sounds sit, by kind (where a kick's carrier, release and pitch
// envelope lie, how often a hat's pitch envelope loops, which knobs carry a RANDOM range and which way): numbers
// gathered over the whole set, no sound of it copied. One recipe keeps Bref's own kick generator (Ephemere's engine
// is Bref's grown up, and plays it).
#include "gleetch.hpp"
#include "rhythm_distance.hpp"
#include "rhythm_shape.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
namespace amalthea {
const int GleetchRangedParams[GleetchRanged] = {GpCarrier, GpMod, GpCarrierNote, GpModNote, GpFm, GpFeedback, GpAttack, GpRelease,
                                                GpAttackSnap, GpReleaseSnap, GpCutoff, GpResonance, GpFilterEnv, GpPitchDepth, GpPitchRelease, GpPitchSnap};
namespace {
std::string fmt(const char *format, double v) { char b[32]; std::snprintf(b, sizeof b, format, v); return b; }
uint32_t mix32(uint32_t h) { h ^= h >> 16; h *= 0x85ebca6bu; h ^= h >> 13; h *= 0xc2b2ae35u; h ^= h >> 16; return h; }
uint32_t next(uint32_t &s) { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
float uni(uint32_t &s) { return float(next(s) >> 8) * (1.f / 16777216.f); }
float unih(uint32_t h) { return float(h >> 8) * (1.f / 16777216.f); }
inline float q(const GleetchPatch &p, int k) { return p.v[size_t(k)] / float(GleetchKnob); }
inline int16_t knobOf(float x) { return int16_t(std::clamp(int(std::lround(x * GleetchKnob)), 0, GleetchKnob)); }

// ---- the knobs' laws (Ephemere's ranges and skews); a switch has none
struct Law { float lo, hi, skew; };
Law lawOf(int k) {
  switch (k) {
  case GpCarrier: case GpMod: return {20, 3000, .3f};
  case GpCarrierCents: case GpModCents: return {-100, 100, 1};
  case GpFm: case GpFeedback: return {0, 1, .5f};
  case GpCutoff: return {40, 18000, .25f};
  case GpResonance: return {0, 1, .6f};
  case GpFilterEnv: return {-1, 1, 1};
  case GpAttack: return {1, 500, .5f};
  case GpRelease: return {1, 2000, .3f};
  case GpAttackSnap: case GpReleaseSnap: case GpPitchSnap: return {1, 30, .5f};
  case GpPitchRelease: return {1, 250, .3f};
  case GpPitchDepth: return {0, 1, .5f};
  case GpDrive: return {0, 1, .3f};
  case GpLevel: return {-70, 12, 1.5f};
  default: return {0, 1, 1};
  }
}
float realOf(int k, float x) { const Law l = lawOf(k); x = std::clamp(x, 0.f, 1.f); return l.lo + (l.hi - l.lo) * (l.skew == 1 ? x : std::pow(x, 1 / l.skew)); }
int16_t knobAt(int k, float v) { const Law l = lawOf(k); const float x = std::clamp((v - l.lo) / (l.hi - l.lo), 0.f, 1.f); return knobOf(l.skew == 1 ? x : std::pow(x, l.skew)); }

const char *const Names[GleetchParams] = {
  "CARRIER", "MODULATOR", "CARRIER NOTE", "MODULATOR NOTE", "CARRIER CENTS", "MODULATOR CENTS", "TUNED", "FM", "FEEDBACK", "FEED MODE",
  "CUTOFF", "RESONANCE", "FILTER ENV", "FILTER MODE",
  "ATTACK", "RELEASE", "ATTACK SNAP", "RELEASE SNAP",
  "PITCH RELEASE", "PITCH SNAP", "PITCH DEPTH", "PITCH LOOP",
  "DRIVE", "LEVEL", "TRIG PROB", "RANDOM VELOCITY", "VELOCITY TRACK", "POLY",
  "STEPS", "PULSES", "ROTATE", "CLOCK", "ACCENTS",
  "RATCHET", "ROLL", "GHOST", "JUMP", "MUTATE"};
const char *const Labels[GleetchParams] = {
  "CARRIER", "MOD", "CAR", "MOD", "FINE", "FINE", "TUNE", "FM", "FEED", "MODE",
  "CUTOFF", "RESO", "ENV", "MODE",
  "ATT", "REL", "A SNAP", "R SNAP",
  "REL", "SNAP", "DEPTH", "LOOP",
  "DRIVE", "LEVEL", "TRIG", "RAND", "VELO", "POLY",
  "STEPS", "PULSES", "ROTATE", "CLOCK", "ACCENT",
  "ROLLS", "RATE", "GHOST", "JUMP", "MUTATE"};
int stepsOf(int k) {
  switch (k) {
  case GpCarrierNote: case GpModNote: return 128;
  case GpTuned: case GpFeedMode: case GpPitchLoop: case GpVelTrack: case GpPoly: return 2;
  case GpFilter: return GleetchFilters;
  case GpSteps: return GleetchLoopMax - GleetchStepsMin + 1;   // 2 .. 32
  case GpPulses: case GpAccents: return GleetchLoopMax + 1;     // 0 .. 32
  case GpRotate: return GleetchLoopMax;                         // 0 .. 31
  case GpClock: return GleetchClocks;
  case GpRoll: return GleetchRolls;
  default: return 0;
  }
}
int rangedIndex(int k) { for (int i = 0; i < GleetchRanged; ++i) if (GleetchRangedParams[i] == k) return i; return -1; }
float noteHz(float note) { return 440.f * std::exp2((note - 69.f) / 12.f); }
int nearestNote(float hz) { return std::clamp(int(std::lround(69 + 12 * std::log2(std::max(hz, 1.f) / 440.f))), 0, 127); }
std::string noteName(int n) { static const char *s[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"}; return std::string(s[n % 12]) + std::to_string(n / 12 - 1); }
int stepsIndex(int steps) { return std::clamp(steps, GleetchStepsMin, GleetchLoopMax) - GleetchStepsMin; }

// a part Ephemere would start from (its defaults)
GleetchPatch defaults() {
  GleetchPatch o;
  o.v[GpCarrier] = knobAt(GpCarrier, 220); o.v[GpMod] = knobAt(GpMod, 220);
  o.v[GpCarrierNote] = o.v[GpModNote] = 36; o.v[GpCarrierCents] = o.v[GpModCents] = GleetchKnob / 2;
  o.v[GpCutoff] = knobAt(GpCutoff, 11000); o.v[GpFilterEnv] = GleetchKnob / 2;
  o.v[GpAttack] = knobAt(GpAttack, 10); o.v[GpRelease] = knobAt(GpRelease, 200);
  o.v[GpPitchRelease] = knobAt(GpPitchRelease, 200);
  o.v[GpLevel] = knobAt(GpLevel, -6); o.v[GpTrigProb] = GleetchKnob; o.v[GpPoly] = 1;
  o.v[GpSteps] = int16_t(stepsIndex(16)); o.v[GpPulses] = 4; o.v[GpClock] = 2;
  return o;
}

// ---- Bref's kick generator (Bref 1.1.0's generateKick, draw for draw), set on Ephemere's knobs
float pickKick(uint32_t &s) { static const float t[5] = {.68f, .72f, .75f, .78f, .82f}; return t[int((uint64_t(next(s)) * 5u) >> 32)]; }
void brefKick(GleetchPatch &o, uint32_t &s) {
  const float carrier = 38 + 8 * uni(s), mod = carrier * pickKick(s);
  const float fm = .03f + .07f * uni(s);
  const float sweep = .34f + .24f * uni(s), cut = 75 + 925 * uni(s), res = .01f + .11f * uni(s);
  const float att = .003f + .004f * uni(s), dec = 130 + 70 * uni(s), attc = 1.5f + .7f * uni(s), decc = 2.6f + 1.6f * uni(s);
  const float pdec = 7 + uni(s) * (std::max(.12f * dec, 18.f) - 7), pcurve = 2 + 10 * uni(s);
  o.v[GpTuned] = 0; o.v[GpCarrier] = knobAt(GpCarrier, carrier); o.v[GpMod] = knobAt(GpMod, std::max(20.f, mod));
  o.v[GpFm] = knobAt(GpFm, fm); o.v[GpFeedback] = 0; o.v[GpFeedMode] = 0;
  o.v[GpPitchDepth] = knobAt(GpPitchDepth, sweep * 3000 / (3000 - carrier));   // Bref's sweep: x 3000 Hz at the top
  o.v[GpCutoff] = knobAt(GpCutoff, cut);
  o.v[GpResonance] = knobAt(GpResonance, std::sqrt(std::max(0.f, (1 / (2 - 2 * res) - .5f) / 9.5f)));   // Bref's damping as Ephemere's Q
  o.v[GpFilter] = GfltLow; o.v[GpFilterEnv] = GleetchKnob / 2;
  o.v[GpAttack] = knobAt(GpAttack, std::max(1.f, att)); o.v[GpRelease] = knobAt(GpRelease, dec);
  o.v[GpAttackSnap] = knobAt(GpAttackSnap, attc); o.v[GpReleaseSnap] = knobAt(GpReleaseSnap, decc);
  o.v[GpPitchRelease] = knobAt(GpPitchRelease, pdec); o.v[GpPitchSnap] = knobAt(GpPitchSnap, pcurve); o.v[GpPitchLoop] = 0;
  o.v[GpDrive] = knobAt(GpDrive, .02f);
}

// ---- the profiles: where a role's knobs are drawn (the knob's own scale, 0 .. 1), how its switches fall, and which
// knobs carry a RANDOM range (how often, how far, which way). Shaped after Ephemere's factory sounds, by kind.
enum { PCar, PMod, PFm, PFb, PCut, PRes, PEnv, PAtt, PRel, PASnap, PRSnap, PPRel, PPSnap, PDepth, PDrive, PKnobs };
const int ProfileKnob[PKnobs] = {GpCarrier, GpMod, GpFm, GpFeedback, GpCutoff, GpResonance, GpFilterEnv, GpAttack, GpRelease,
                                 GpAttackSnap, GpReleaseSnap, GpPitchRelease, GpPitchSnap, GpPitchDepth, GpDrive};
struct Hint { int k;float p, lo, hi; };   // a range: how often, between what (-1 .. 1)
struct Profile { float lo[PKnobs], hi[PKnobs];float filter[GleetchFilters];float loop;Hint hint[6]; };
const Profile Profiles[DrumRoles] = {
  // KICK: a low carrier, a long release snapped short, a pitch envelope of a tenth of a second, mostly LP or a notch
  {{.16f, .30f, .08f, .25f, .38f, .35f, .35f, 0, .66f, .35f, .45f, .55f, .30f, .32f, .35f},
   {.30f, .55f, .35f, .75f, .70f, .80f, .65f, .04f, .86f, .80f, .85f, .85f, .70f, .60f, .80f},
   {.61f, .03f, .10f, .26f}, .16f,
   {{GpReleaseSnap, .5f, -.9f, -.15f}, {GpFeedback, .4f, -.5f, .3f}, {GpFm, .35f, -.4f, -.1f}, {GpResonance, .35f, .1f, .6f}, {GpPitchRelease, .3f, -.5f, .2f}, {GpPitchDepth, .2f, -.5f, -.2f}}},
  // SNARE: a mid carrier swung hard by FM and feedback, a short deep pitch envelope that loops, BP or HP
  {{.45f, .35f, .60f, .50f, .35f, .45f, .45f, 0, .48f, .40f, .50f, .25f, .40f, .60f, .45f},
   {.75f, .75f, .95f, .95f, .65f, .90f, .75f, .04f, .78f, .85f, .90f, .65f, .80f, .95f, .85f},
   {.18f, .32f, .43f, .07f}, .79f,
   {{GpFeedback, .2f, -.7f, 0}, {GpReleaseSnap, .15f, -1, -.4f}, {GpPitchRelease, .18f, -.1f, .07f}, {GpFilterEnv, .1f, -.5f, -.3f}, {GpFm, .1f, -.45f, -.1f}, {-1, 0, 0, 0}}},
  // HATS: high everything, HP, a pitch envelope of milliseconds looping into noise
  {{.50f, .65f, .55f, .50f, .80f, .45f, .50f, 0, .20f, .35f, .55f, .05f, .50f, .45f, .40f},
   {.85f, .95f, .95f, .95f, .97f, .85f, .80f, .04f, .58f, .75f, .90f, .40f, .85f, .85f, .80f},
   {0, .81f, .12f, .07f}, .94f,
   {{GpPitchRelease, .45f, -.8f, -.1f}, {GpRelease, .4f, -.5f, .4f}, {GpReleaseSnap, .3f, -.9f, -.4f}, {GpPitchDepth, .3f, -1, -.3f}, {GpCutoff, .25f, -.7f, .4f}, {GpFeedback, .2f, -.3f, 0}}},
  // METAL: a high inharmonic pair, resonant and ringing, BP or a notch, seldom looping
  {{.50f, .60f, .20f, .10f, .60f, .60f, .50f, 0, .60f, .30f, .40f, .20f, .40f, .20f, .20f},
   {.80f, .95f, .60f, .50f, .90f, .95f, .75f, .03f, .88f, .70f, .75f, .50f, .80f, .50f, .60f},
   {.10f, .20f, .40f, .30f}, .30f,
   {{GpFm, .3f, -.5f, .3f}, {GpRelease, .25f, -.4f, .4f}, {GpMod, .15f, -.2f, .2f}, {GpPitchRelease, .3f, -.5f, 0}, {-1, 0, 0, 0}, {-1, 0, 0, 0}}},
  // NOISE: FM and feedback full, a modulator at the top, the pitch envelope full depth looping at milliseconds
  {{0, .80f, .90f, .85f, .40f, .60f, .40f, 0, .45f, 0, .40f, 0, .55f, .85f, .70f},
   {.40f, 1, 1, 1, .75f, 1, .90f, .02f, .85f, .30f, .80f, .42f, 1, 1, 1},
   {0, .33f, .33f, .34f}, 1,
   {{GpCarrier, .7f, 0, 1}, {GpMod, .7f, -1, 0}, {GpFm, .6f, -1, .15f}, {GpFeedback, .6f, -.1f, .75f}, {GpCutoff, .6f, 0, 1}, {GpFilterEnv, .5f, -.95f, .45f}}},
  // PERC: everything middling, every filter
  {{.35f, .50f, .25f, .30f, .40f, .40f, .30f, 0, .40f, .40f, .35f, .45f, .30f, .30f, .20f},
   {.70f, .90f, .65f, .75f, .75f, .85f, .60f, .05f, .78f, .85f, .80f, .80f, .70f, .70f, .70f},
   {.30f, .22f, .28f, .20f}, .43f,
   {{GpFeedback, .45f, -.7f, 0}, {GpPitchRelease, .45f, -.5f, .2f}, {GpReleaseSnap, .25f, -1, -.4f}, {GpCutoff, .25f, -.7f, .4f}, {GpPitchDepth, .15f, -1, -.4f}, {GpFm, .1f, -.8f, .6f}}},
  // TEXTURE: long and moving, slow attacks now and then, the pitch envelope looping
  {{.20f, .20f, .30f, .20f, .15f, .40f, .45f, 0, .70f, .20f, .20f, .35f, .30f, .30f, .30f},
   {.80f, .80f, .80f, .80f, .70f, .90f, .85f, .50f, .97f, .70f, .60f, .75f, .80f, .85f, .90f},
   {.28f, .35f, .23f, .14f}, .85f,
   {{GpPitchRelease, .5f, -.6f, .1f}, {GpFeedback, .4f, -.7f, 0}, {GpFm, .2f, -.65f, 1}, {GpPitchDepth, .25f, -1, 1}, {GpCarrier, .12f, -.9f, .15f}, {GpFilterEnv, .12f, -1, 1}}},
  // PULSE: a low carrier played as a line, shallow pitch envelopes, the filter opened by its envelope
  {{.20f, .35f, .10f, .20f, .20f, .10f, .45f, 0, .45f, .30f, .25f, .20f, .25f, .10f, .10f},
   {.50f, .70f, .60f, .70f, .55f, .60f, .80f, .25f, .80f, .70f, .60f, .50f, .60f, .45f, .60f},
   {.33f, .17f, .22f, .28f}, .33f,
   {{GpFeedback, .55f, -.7f, .7f}, {GpPitchRelease, .5f, -.65f, -.02f}, {GpFm, .33f, -1, .5f}, {GpPitchSnap, .28f, -1, 1}, {GpMod, .11f, .55f, 1}, {GpFilterEnv, .17f, .3f, 1}}},
};

// ---- the recipes: a role's profile, a few knobs set apart, the switches, the loop and its glitches
struct Recipe {
  const char *name = "";int role = DrumKick;
  struct Ov { int k = -1;float lo = 0, hi = 0; } ov[5];int ovN = 0;
  int loop = -1, filter = -1;            // -1: the profile's odds
  int tunedLo = 0, tunedHi = 0;          // TUNED: the carrier's notes (0: Hz)
  int velTrack = 1, mono = 0, bref = 0;
  float trig = 1, randomVel = 0, spread = 1;   // TRIG PROB drawn trig .. 1; spread: the profile's ranges more or less often
  int steps = 16, pulses = 4, rotate = 0, clock = 2, accents = 0;   // rotate -1: drawn; clock: 0 1/4 .. 2 1/16 .. 6 1/64
  float ratchet = 0;int roll = 0;float ghost = 0, jump = 0, mutate = 0;
  Recipe(const char *n, int r) : name(n), role(r) {}
  Recipe &set(int k, float lo, float hi) { if (ovN < 5) ov[ovN++] = {k, lo, hi}; return *this; }
  Recipe &loops(int v) { loop = v; return *this; }
  Recipe &filt(int v) { filter = v; return *this; }
  Recipe &tuned(int lo, int hi) { tunedLo = lo; tunedHi = hi; return *this; }
  Recipe &out(float t, float rv, int vt = 1, int m = 0) { trig = t; randomVel = rv; velTrack = vt; mono = m; return *this; }
  Recipe &spreads(float s) { spread = s; return *this; }
  Recipe &rhythm(int s, int p, int r, int c, int a) { steps = s; pulses = p; rotate = r; clock = c; accents = a; return *this; }
  Recipe &glitch(float ra, int ro, float gh, float ju, float mu) { ratchet = ra; roll = ro; ghost = gh; jump = ju; mutate = mu; return *this; }
  Recipe &brefKick() { bref = 1; return *this; }
};
const Recipe Recipes[] = {
  // KICK
  Recipe("THUMP", DrumKick).set(GpRelease, .62f, .80f).set(GpReleaseSnap, .55f, .85f).loops(0).filt(GfltLow).spreads(.6f).rhythm(16, 4, 0, 2, 4),
  Recipe("BREF KICK", DrumKick).brefKick().spreads(0).rhythm(16, 4, 0, 2, 4).glitch(0, 0, .05f, 0, 0),
  Recipe("NOTCH KICK", DrumKick).filt(GfltNotch).set(GpResonance, .6f, .9f).loops(0).rhythm(16, 5, 0, 2, 2).glitch(.05f, 0, 0, 0, .1f),
  Recipe("DRIVEN KICK", DrumKick).set(GpDrive, .85f, 1).set(GpCutoff, .5f, .8f).loops(0).rhythm(16, 4, 0, 2, 2).glitch(.1f, 0, 0, 0, .1f),
  Recipe("LOOP KICK", DrumKick).loops(1).set(GpPitchRelease, .45f, .65f).set(GpPitchDepth, .3f, .45f).rhythm(12, 4, 0, 2, 2).glitch(.05f, 1, .05f, 0, .15f),
  Recipe("BROKEN FOUR", DrumKick).loops(0).out(.8f, .2f).spreads(1.5f).rhythm(16, 5, -1, 2, 2).glitch(.15f, 0, .1f, .1f, .4f),
  // SNARE
  Recipe("FM SNARE", DrumSnare).rhythm(16, 2, 4, 2, 2),
  Recipe("RIMSHOT", DrumSnare).set(GpRelease, .35f, .55f).set(GpResonance, .7f, .95f).filt(GfltBand).loops(0).rhythm(16, 2, 4, 2, 2).glitch(0, 0, .2f, 0, .1f),
  Recipe("BITE", DrumSnare).set(GpDrive, .8f, 1).filt(GfltHigh).rhythm(16, 3, 4, 2, 2).glitch(.1f, 0, .05f, 0, .1f),
  Recipe("GHOST NOTES", DrumSnare).out(1, .3f).rhythm(16, 2, 4, 2, 2).glitch(.05f, 0, .4f, 0, .25f),
  Recipe("SHATTER", DrumSnare).loops(1).set(GpPitchRelease, .05f, .3f).set(GpFeedback, .9f, 1).spreads(1.6f).rhythm(16, 3, 4, 2, 2).glitch(.3f, 3, .05f, .05f, .3f),
  Recipe("CLAP LOOP", DrumSnare).loops(1).set(GpPitchRelease, .30f, .45f).set(GpRelease, .45f, .65f).out(.9f, .1f).rhythm(16, 2, 4, 2, 2).glitch(.05f, 1, .1f, 0, .2f),
  // HATS
  Recipe("TICK", DrumHats).set(GpRelease, .10f, .35f).rhythm(16, 11, 0, 2, 4).glitch(.08f, 1, 0, 0, .1f),
  Recipe("SIZZLE", DrumHats).set(GpRelease, .40f, .60f).rhythm(16, 7, 1, 2, 3).glitch(.1f, 0, .1f, 0, .2f),
  Recipe("SPRAY", DrumHats).loops(1).out(.7f, .3f).spreads(1.5f).rhythm(16, 9, 0, 2, 3).glitch(.4f, 3, .1f, .15f, .45f),
  Recipe("OPEN HAT", DrumHats).set(GpRelease, .60f, .78f).rhythm(8, 3, 1, 2, 1).glitch(0, 0, .1f, 0, .1f),
  Recipe("CHIP HAT", DrumHats).tuned(84, 100).rhythm(12, 7, 0, 3, 3).glitch(.12f, 2, 0, .1f, .2f),
  Recipe("SHAKER", DrumHats).set(GpRelease, .25f, .45f).set(GpAttack, .10f, .25f).set(GpAttackSnap, .2f, .5f).out(1, .5f).rhythm(16, 16, 0, 2, 4).glitch(0, 0, 0, 0, .3f),
  // METAL
  Recipe("CLANG", DrumMetal).rhythm(16, 3, 2, 2, 1).glitch(.05f, 0, .05f, .1f, .15f),
  Recipe("BELLWORK", DrumMetal).tuned(60, 84).filt(GfltNotch).loops(0).rhythm(12, 5, 0, 3, 2).glitch(.05f, 1, 0, .25f, .25f),
  Recipe("GIRDER", DrumMetal).set(GpDrive, .8f, 1).filt(GfltLow).set(GpCutoff, .55f, .75f).rhythm(16, 3, 0, 2, 1).glitch(.1f, 0, 0, .1f, .2f),
  Recipe("RING MOD", DrumMetal).set(GpFm, .5f, .8f).set(GpFeedback, 0, .2f).spreads(1.4f).rhythm(16, 5, -1, 2, 2).glitch(.1f, 1, .05f, .2f, .3f),
  Recipe("ANVIL", DrumMetal).set(GpRelease, .50f, .70f).filt(GfltBand).loops(0).rhythm(8, 3, 0, 2, 1).glitch(.05f, 0, 0, 0, .1f),
  Recipe("CHIME LOOP", DrumMetal).loops(1).set(GpPitchRelease, .6f, .8f).set(GpRelease, .85f, .97f).rhythm(16, 4, 2, 2, 1).glitch(.1f, 2, .05f, .3f, .3f),
  // NOISE
  Recipe("STATIC", DrumNoise).rhythm(16, 6, -1, 2, 2).glitch(.2f, 3, .1f, 0, .4f),
  Recipe("SHORTWAVE", DrumNoise).filt(GfltBand).spreads(1.3f).rhythm(16, 5, -1, 2, 1).glitch(.15f, 2, .1f, .2f, .5f),
  Recipe("BITCRUSH", DrumNoise).filt(GfltHigh).set(GpDrive, .95f, 1).rhythm(16, 9, -1, 3, 2).glitch(.35f, 3, .05f, .1f, .5f),
  Recipe("HISS GATE", DrumNoise).set(GpRelease, .30f, .50f).out(.85f, .2f).rhythm(16, 4, 2, 2, 2).glitch(.15f, 0, .1f, 0, .3f),
  Recipe("DATA BURST", DrumNoise).set(GpRelease, .25f, .45f).out(.75f, .3f).rhythm(16, 7, -1, 4, 2).glitch(.4f, 3, .1f, .3f, .6f),
  Recipe("WHITE FLASH", DrumNoise).set(GpRelease, .60f, .80f).rhythm(16, 3, 6, 2, 1).glitch(.2f, 1, .15f, 0, .2f),
  // PERC
  Recipe("FM TOM", DrumPerc).filt(GfltLow).loops(0).set(GpCarrier, .30f, .45f).set(GpPitchDepth, .3f, .5f).set(GpPitchRelease, .65f, .85f).rhythm(16, 3, 3, 2, 1).glitch(.1f, 1, .1f, .2f, .2f),
  Recipe("BLIP", DrumPerc).tuned(60, 88).set(GpRelease, .20f, .45f).rhythm(16, 7, -1, 2, 2).glitch(.15f, 2, .1f, .3f, .4f),
  Recipe("WOODBLOCK", DrumPerc).filt(GfltBand).set(GpRelease, .30f, .50f).set(GpResonance, .7f, .9f).loops(0).rhythm(12, 5, -1, 3, 2).glitch(.1f, 0, .1f, .15f, .2f),
  Recipe("CONGA", DrumPerc).loops(0).set(GpPitchDepth, .25f, .40f).set(GpCarrier, .35f, .5f).rhythm(16, 5, 1, 2, 2).glitch(.08f, 0, .15f, .25f, .25f),
  Recipe("CLAVE", DrumPerc).filt(GfltBand).set(GpCarrier, .60f, .75f).set(GpRelease, .25f, .40f).loops(0).rhythm(16, 5, 0, 2, 2).glitch(.05f, 0, 0, 0, .1f),
  Recipe("STEPPER", DrumPerc).tuned(48, 72).spreads(1.3f).rhythm(16, 6, -1, 2, 2).glitch(.2f, 1, .05f, .35f, .4f),
  // TEXTURE
  Recipe("DRIFT", DrumTexture).spreads(1.5f).rhythm(16, 3, -1, 1, 1).glitch(0, 0, .1f, .1f, .6f),
  Recipe("FOG HORN", DrumTexture).set(GpCarrier, .15f, .30f).set(GpAttack, .40f, .70f).loops(0).rhythm(8, 2, 0, 0, 1).glitch(0, 0, 0, .2f, .3f),
  Recipe("GLASS RAIN", DrumTexture).filt(GfltHigh).out(.6f, .4f).rhythm(16, 9, -1, 3, 2).glitch(.3f, 3, .1f, .3f, .7f),
  Recipe("SCANNER", DrumTexture).loops(1).set(GpPitchRelease, .70f, .90f).rhythm(12, 5, -1, 2, 1).glitch(.15f, 2, .1f, .2f, .6f),
  Recipe("MACHINE ROOM", DrumTexture).set(GpDrive, .6f, .9f).spreads(1.2f).rhythm(16, 7, -1, 3, 2).glitch(.1f, 1, .2f, .1f, .5f),
  Recipe("STATIC CLOUD", DrumTexture).loops(1).set(GpFeedback, .8f, 1).set(GpFm, .7f, 1).out(.8f, .3f).rhythm(16, 5, -1, 2, 1).glitch(.2f, 3, .15f, .2f, .7f),
  // PULSE
  Recipe("FM BASS", DrumPulse).tuned(28, 40).filt(GfltLow).loops(0).rhythm(16, 7, 0, 2, 3).glitch(.1f, 1, .1f, .35f, .3f),
  Recipe("ACID GLEETCH", DrumPulse).tuned(30, 44).filt(GfltLow).set(GpResonance, .8f, .95f).set(GpFilterEnv, .85f, .98f).rhythm(16, 9, -1, 2, 3).glitch(.2f, 1, .1f, .4f, .4f),
  Recipe("ARP BLIPS", DrumPulse).tuned(55, 76).set(GpRelease, .3f, .5f).rhythm(16, 11, -1, 2, 4).glitch(.15f, 2, .05f, .5f, .5f),
  Recipe("RUBBER", DrumPulse).set(GpPitchDepth, .20f, .35f).loops(0).rhythm(12, 7, -1, 2, 3).glitch(.1f, 0, .1f, .3f, .3f),
  Recipe("TRIPLET WIRE", DrumPulse).tuned(40, 60).rhythm(12, 7, -1, 3, 3).glitch(.2f, 1, .05f, .3f, .4f),
  Recipe("CHIRP LINE", DrumPulse).loops(1).set(GpPitchRelease, .25f, .45f).rhythm(16, 9, -1, 2, 3).glitch(.15f, 2, .1f, .3f, .5f),
};
constexpr int RecipeCount = int(sizeof Recipes / sizeof *Recipes);

// would it sound (not shut inside its filter, not over before it starts)?
bool audible(const GleetchPatch &p) {
  GleetchValues v;gleetchValues(p, v);
  if (v.release < 6 || v.trigProb < .2f) return false;
  const float top = std::max(v.carrier + v.pitchDepth * std::max(0.f, 3000 - v.carrier), v.carrier + v.fm * 3000);
  const float open = v.cutoff + v.filterEnv * v.filterEnv * (18000 - v.cutoff) * .5f;
  if (v.filter == GfltLow && open < v.carrier * .35f && open < 120) return false;
  if (v.filter == GfltHigh && top < v.cutoff * .3f) return false;
  if (v.filter == GfltBand && (top < open * .15f || v.carrier > open * 8)) return false;
  return true;
}
void tunedFromHz(GleetchPatch &o) {   // the notes nearest the Hz knobs, so TUNED keeps the pitch
  o.v[GpCarrierNote] = int16_t(nearestNote(realOf(GpCarrier, q(o, GpCarrier))));
  o.v[GpModNote] = int16_t(nearestNote(realOf(GpMod, q(o, GpMod))));
}
} // namespace

// ---------------------------------------------------------------- the controls
bool gleetchHasRange(int k) { return rangedIndex(k) >= 0; }
const char *gleetchParamName(int k) { return k >= 0 && k < GleetchParams ? Names[k] : ""; }
const char *gleetchParamLabel(int k) { return k >= 0 && k < GleetchParams ? Labels[k] : ""; }
int gleetchParamSteps(int k) { return k >= 0 && k < GleetchParams ? stepsOf(k) : 0; }
bool gleetchParamCentred(int k) { return k == GpCarrierCents || k == GpModCents || k == GpFilterEnv; }
const char *gleetchClockName(int c) { static const char *n[GleetchClocks] = {"1/4", "1/8", "1/16", "1/16T", "1/32", "1/32T", "1/64"}; return n[std::clamp(c, 0, GleetchClocks - 1)]; }
float gleetchClockRatio(int c) { static const float r[GleetchClocks] = {.25f, .5f, 1, 1.5f, 2, 3, 4}; return r[std::clamp(c, 0, GleetchClocks - 1)]; }
int gleetchLength(const GleetchPatch &p) { return std::clamp(int(p.v[GpSteps]) + GleetchStepsMin, GleetchStepsMin, GleetchLoopMax); }
float gleetchLevelDb(int knob) { return realOf(GpLevel, knob / float(GleetchKnob)); }
const char *gleetchMacroName(int m) { static const char *n[GleetchMacros] = {"PITCH", "MOD", "FM", "FEEDBACK", "CUTOFF", "FILTER ENV", "RELEASE", "DRIVE", "GLITCH"}; return n[std::clamp(m, 0, GleetchMacros - 1)]; }
float gleetchRealOf(int k, int knob) { return stepsOf(k) ? float(knob) : realOf(k, knob / float(GleetchKnob)); }
void gleetchRangeLimits(int k, float &lo, float &hi) {
  if (k == GpCarrierNote || k == GpModNote) { lo = 0; hi = 127; return; }
  const Law l = lawOf(k);lo = l.lo; hi = l.hi;
  if (k == GpAttackSnap || k == GpReleaseSnap || k == GpPitchSnap) hi = 40;   // (Ephemere's: past the knob's 30)
  if (k == GpPitchRelease) hi = 2000;                                         // (and past its 250 ms)
}
std::string gleetchParamText(const GleetchPatch &p, int k) {
  k = std::clamp(k, 0, GleetchParams - 1);
  const int v = p.v[size_t(k)];
  const float x = v / float(GleetchKnob), val = realOf(k, x);
  auto pct = [](float f) { return std::to_string(int(std::lround(f * 100))) + "%"; };
  auto hz = [](float f) { return f < 1000 ? fmt(f < 100 ? "%.1f HZ" : "%.0f HZ", f) : fmt("%.2f KHZ", f / 1000); };
  auto ms = [](float t) { return t < 10 ? fmt("%.1f MS", t) : t < 1000 ? fmt("%.0f MS", t) : fmt("%.2f S", t / 1000); };
  switch (k) {
  case GpCarrier: case GpMod: case GpCutoff: return hz(val);
  case GpCarrierNote: case GpModNote: return noteName(v);
  case GpCarrierCents: case GpModCents: { const int c = int(std::lround(val)); return (c > 0 ? "+" : "") + std::to_string(c) + " CT"; }
  case GpTuned: return v ? "NOTE" : "HZ";
  case GpFeedMode: return v ? "MODE 2" : "MODE 1";
  case GpFilterEnv: { const int c = int(std::lround(val * 100)); return c == 0 ? std::string("OFF") : c > 0 ? "PITCH " + std::to_string(c) + "%" : "AMP " + std::to_string(-c) + "%"; }
  case GpFilter: { static const char *n[GleetchFilters] = {"LP", "HP", "BP", "NOTCH"}; return n[std::clamp(v, 0, 3)]; }
  case GpAttack: case GpRelease: case GpPitchRelease: return ms(val);
  case GpAttackSnap: case GpReleaseSnap: case GpPitchSnap: return fmt("%.1f", val);
  case GpPitchLoop: case GpVelTrack: return v ? "ON" : "OFF";
  case GpLevel: return fmt("%.1f DB", val);
  case GpPoly: return v ? "POLY" : "MONO";
  case GpSteps: return std::to_string(gleetchLength(p));
  case GpPulses: return std::to_string(std::min(v, gleetchLength(p)));
  case GpRotate: return std::to_string(v % gleetchLength(p));
  case GpAccents: return std::to_string(std::min(v, std::min(int(p.v[GpPulses]), gleetchLength(p))));
  case GpClock: return gleetchClockName(v);
  case GpRoll: { static const char *n[GleetchRolls] = {"X2", "X3", "X4", "X2-X8"}; return n[std::clamp(v, 0, GleetchRolls - 1)]; }
  default: return pct(val);
  }
}
std::string gleetchRangeText(const GleetchPatch &p, int k) {
  if (!gleetchHasRange(k)) return "";
  const int r = int(std::lround(p.range[size_t(k)] / 10.f));
  return r == 0 ? std::string("OFF") : (r > 0 ? "+" : "-") + std::to_string(std::abs(r)) + "%";
}
float gleetchBar(const GleetchPatch &p, int k) {
  const int s = gleetchParamSteps(k), v = p.v[size_t(std::clamp(k, 0, GleetchParams - 1))];
  return s > 1 ? v / float(s - 1) : v / float(GleetchKnob);
}
void gleetchSet(GleetchPatch &p, int k, int value) {
  if (k < 0 || k >= GleetchParams) return;
  const int s = stepsOf(k);
  p.v[size_t(k)] = int16_t(s ? std::clamp(value, 0, s - 1) : std::clamp(value, 0, GleetchKnob));
}
void gleetchStep(GleetchPatch &p, int k, int d, bool coarse) {
  if (k < 0 || k >= GleetchParams || !d) return;
  const int s = stepsOf(k);
  if (s) {
    const bool wrap = s <= GleetchFilters;
    const int v = p.v[size_t(k)] + d * (coarse && s > 8 ? (s == 128 ? 12 : 4) : 1);
    gleetchSet(p, k, wrap ? (v % s + s) % s : std::clamp(v, 0, s - 1));
  } else gleetchSet(p, k, p.v[size_t(k)] + d * (coarse ? 100 : k == GpCarrierCents || k == GpModCents ? 5 : 20));
}
void gleetchStepRange(GleetchPatch &p, int k, int d, bool coarse) {
  if (!gleetchHasRange(k) || !d) return;
  p.range[size_t(k)] = int16_t(std::clamp(p.range[size_t(k)] + d * (coarse ? 200 : 50), -GleetchKnob, GleetchKnob));
}
void gleetchCheck(GleetchPatch &p) {
  for (int k = 0; k < GleetchParams; ++k) {
    gleetchSet(p, k, p.v[size_t(k)]);
    p.range[size_t(k)] = gleetchHasRange(k) ? int16_t(std::clamp(int(p.range[size_t(k)]), -GleetchKnob, GleetchKnob)) : int16_t(0);
  }
  p.recipe = int16_t(std::clamp(int(p.recipe), 0, RecipeCount - 1));
}
const char *gleetchSectionName(int s) {
  static const char *n[GleetchSections] = {"OSC", "FILTER", "AMP ENV", "PITCH ENV", "OUT", "RHYTHM", "GLITCH"};
  return n[std::clamp(s, 0, GleetchSections - 1)];
}
int gleetchSectionControls(const GleetchPatch &p, int s, int *list) {
  static const int hz[] = {GpCarrier, GpMod, GpFm, GpFeedback, GpFeedMode, GpTuned},
                   notes[] = {GpCarrierNote, GpCarrierCents, GpModNote, GpModCents, GpFm, GpFeedback, GpFeedMode, GpTuned},
                   filter[] = {GpCutoff, GpResonance, GpFilterEnv, GpFilter}, amp[] = {GpAttack, GpRelease, GpAttackSnap, GpReleaseSnap},
                   pitch[] = {GpPitchRelease, GpPitchSnap, GpPitchDepth, GpPitchLoop}, out[] = {GpDrive, GpLevel, GpTrigProb, GpRandomVel, GpVelTrack, GpPoly},
                   rhythm[] = {GpSteps, GpPulses, GpRotate, GpAccents, GpClock}, glitch[] = {GpRatchet, GpRoll, GpGhost, GpJump, GpMutate};
  const int *src = hz;int count = 6;
  switch (std::clamp(s, 0, GleetchSections - 1)) {
  case GsecOsc: if (p.v[GpTuned]) { src = notes; count = 8; } break;
  case GsecFilter: src = filter; count = 4; break;
  case GsecAmp: src = amp; count = 4; break;
  case GsecPitch: src = pitch; count = 4; break;
  case GsecOut: src = out; count = 6; break;
  case GsecRhythm: src = rhythm; count = 5; break;
  default: src = glitch; count = 5; break;
  }
  std::copy(src, src + count, list);
  return count;
}
int gleetchSectionOf(int k) {
  if (k <= GpFeedMode) return GsecOsc;
  if (k <= GpFilter) return GsecFilter;
  if (k <= GpReleaseSnap) return GsecAmp;
  if (k <= GpPitchLoop) return GsecPitch;
  if (k <= GpPoly) return GsecOut;
  if (k <= GpAccents) return GsecRhythm;
  return GsecGlitch;
}
void gleetchValues(const GleetchPatch &p, GleetchValues &o) {
  auto val = [&](int k) { return realOf(k, q(p, k)); };
  o.tuned = p.v[GpTuned] != 0;
  o.carrierNote = p.v[GpCarrierNote]; o.modNote = p.v[GpModNote]; o.carrierCents = val(GpCarrierCents); o.modCents = val(GpModCents);
  o.carrier = o.tuned ? noteHz(o.carrierNote + o.carrierCents * .01f) : val(GpCarrier);
  o.mod = o.tuned ? noteHz(o.modNote + o.modCents * .01f) : val(GpMod);
  o.fm = val(GpFm); o.feedback = val(GpFeedback) * .99f; o.feedMode = p.v[GpFeedMode];
  o.cutoff = val(GpCutoff); o.resonance = val(GpResonance); o.filterEnv = val(GpFilterEnv); o.filter = std::clamp(int(p.v[GpFilter]), 0, GleetchFilters - 1);
  o.attack = val(GpAttack); o.release = val(GpRelease); o.attackSnap = val(GpAttackSnap); o.releaseSnap = val(GpReleaseSnap);
  o.pitchRelease = val(GpPitchRelease); o.pitchSnap = val(GpPitchSnap); o.pitchDepth = val(GpPitchDepth); o.pitchLoop = p.v[GpPitchLoop] != 0;
  o.drive = 1 + 99 * val(GpDrive); const float db = val(GpLevel);o.level = db > -70 ? std::pow(10.f, db * .05f) : 0.f;
  o.trigProb = val(GpTrigProb); o.randomVel = val(GpRandomVel); o.velTrack = p.v[GpVelTrack] != 0; o.mono = p.v[GpPoly] == 0;
}

// ---------------------------------------------------------------- the loop
bool gleetchEuclid(int steps, int pulses, int rotate, int at) {
  if (steps <= 0 || pulses <= 0) return false;
  pulses = std::min(pulses, steps);
  const int i = ((at - rotate) % steps + steps) % steps;
  return (i * pulses) % steps < pulses;   // Bresenham's spread: the pulses as even as the steps allow, the first on 1
}
GleetchStep gleetchStepAt(const GleetchPatch &p, int slot, long long pass) {
  GleetchStep s;
  const int len = gleetchLength(p), pulses = std::min(int(p.v[GpPulses]), len), rot = p.v[GpRotate] % len;
  slot = ((slot % len) + len) % len;
  const bool hit = gleetchEuclid(len, pulses, rot, slot);
  // the draws: per step from the seed; each pass keeps the loop's own, but MUTATE lets that share roll anew
  const uint32_t seed = p.seed * 0x9e3779b1u ^ uint32_t(slot + 1) * 0x85ebca77u;
  long long key = 0;
  if (pass > 0 && p.v[GpMutate] > 0) {
    const uint32_t hm = mix32(seed ^ uint32_t(pass) * 0x27d4eb2fu ^ uint32_t(pass >> 32) * 0x165667b1u ^ 0x6d2b79f5u);
    if (unih(hm) < q(p, GpMutate)) key = pass;
  }
  uint32_t h = mix32(seed ^ uint32_t(key) * 0xc2b2ae3du ^ uint32_t(key >> 32) * 0x7feb352du);
  auto u = [&] { h = mix32(h + 0x9e3779b9u); return unih(h); };
  const float uTrig = u(), uGhost = u(), uRatchet = u(), uRoll = u(), uRamp = u(), uJump = u(), uJumpTo = u();
  s.key = mix32(h ^ 0x51ed270bu) | 1;
  if (uTrig >= realOf(GpTrigProb, q(p, GpTrigProb))) return s;   // TRIG PROB: this hit does not pass
  if (hit) {
    int nth = 0;for (int i = 0; i < slot; ++i) nth += gleetchEuclid(len, pulses, rot, i);
    const bool accent = gleetchEuclid(pulses, std::min(int(p.v[GpAccents]), pulses), 0, nth);   // ACCENTS spread over the pulses
    s.kind = accent ? GkAccent : GkHit;
    s.velocity = accent ? 1.f : .7f;
    if (uRatchet < q(p, GpRatchet)) {
      static const int fixed[3] = {2, 3, 4};
      const int roll = p.v[GpRoll];
      s.roll = int8_t(roll < 3 ? fixed[std::max(0, roll)] : 2 + int(uRoll * 6.999f));
      s.rampUp = uRamp < .5f;
    }
    if (uJump < q(p, GpJump)) { static const int8_t to[6] = {12, 7, -12, 5, 19, -5}; s.jump = to[std::min(5, int(uJumpTo * 6))]; }
  } else if (uGhost < q(p, GpGhost) * .6f) {
    s.kind = GkGhost; s.velocity = .3f;
  }
  return s;
}
GleetchHits gleetchHits(const GleetchPatch &p) {
  GleetchHits h;h.length = gleetchLength(p);
  for (int i = 0; i < h.length; ++i) {
    const GleetchStep s = gleetchStepAt(p, i, 0);
    if (s.kind != GkRest) h.hits |= 1u << i;
    if (s.roll > 1) h.rolls |= 1u << i;
    if (s.kind == GkAccent) h.accents |= 1u << i;
  }
  return h;
}

// ---------------------------------------------------------------- the recipes and the draws
int gleetchRecipes() { return RecipeCount; }
const char *gleetchRecipeName(int r) { return Recipes[std::clamp(r, 0, RecipeCount - 1)].name; }
int gleetchRecipeRole(int r) { return Recipes[std::clamp(r, 0, RecipeCount - 1)].role; }
int gleetchRecipeOfRole(int role, uint32_t seed) {
  int list[RecipeCount], n = 0;
  for (int r = 0; r < RecipeCount; ++r) if (Recipes[r].role == role) list[n++] = r;
  return n ? list[mix32(seed) % uint32_t(n)] : 0;
}
void gleetchDraw(GleetchPatch &p, uint32_t seed, int recipe) {
  uint32_t s = mix32(seed ? seed : 1) | 1;
  if (recipe < 0 || recipe >= RecipeCount) recipe = int(next(s) % uint32_t(RecipeCount));
  const Recipe &r = Recipes[recipe];
  const Profile &f = Profiles[std::clamp(r.role, 0, DrumRoles - 1)];
  GleetchPatch o;
  for (int tries = 0; tries < 8; ++tries) {
    o = defaults();
    if (r.bref) brefKick(o, s);
    else {
      for (int i = 0; i < PKnobs; ++i) o.v[size_t(ProfileKnob[i])] = knobOf(f.lo[i] + (f.hi[i] - f.lo[i]) * uni(s));
      for (int i = 0; i < r.ovN; ++i) o.v[size_t(r.ov[i].k)] = knobOf(r.ov[i].lo + (r.ov[i].hi - r.ov[i].lo) * uni(s));
      float pick = uni(s), w = 0;int mode = GfltLow;
      for (int m = 0; m < GleetchFilters; ++m) { w += f.filter[m]; if (pick < w) { mode = m; break; } }
      o.v[GpFilter] = int16_t(r.filter >= 0 ? r.filter : mode);
      o.v[GpPitchLoop] = int16_t(r.loop >= 0 ? r.loop : uni(s) < f.loop ? 1 : 0);
      o.v[GpFeedMode] = int16_t(uni(s) < .5f);
    }
    tunedFromHz(o);
    if (r.tunedHi > 0) {   // TUNED: the carrier on a note, the modulator a consonant step from it, the cents near
      static const int steps[6] = {0, 12, 7, 19, 24, -12};
      const int note = r.tunedLo + int(next(s) % uint32_t(r.tunedHi - r.tunedLo + 1));
      o.v[GpTuned] = 1; o.v[GpCarrierNote] = int16_t(note);
      o.v[GpModNote] = int16_t(std::clamp(note + steps[next(s) % 6u], 0, 127));
      o.v[GpCarrierCents] = GleetchKnob / 2; o.v[GpModCents] = int16_t(GleetchKnob / 2 + int(next(s) % 41u) - 20);
    }
    o.v[GpTrigProb] = knobOf(r.trig + (1 - r.trig) * uni(s));
    o.v[GpRandomVel] = knobOf(r.randomVel * (.6f + .8f * uni(s)));
    o.v[GpVelTrack] = int16_t(r.velTrack); o.v[GpPoly] = int16_t(!r.mono);
    // the ranges: the profile's, as often as the recipe spreads them
    for (const auto &h : f.hint) {
      if (h.k < 0 || r.spread <= 0) continue;
      if (uni(s) < std::min(1.f, h.p * r.spread)) o.range[size_t(h.k)] = int16_t(std::lround((h.lo + (h.hi - h.lo) * uni(s)) * GleetchKnob));
    }
    if (audible(o)) break;
  }
  // the loop
  o.v[GpSteps] = int16_t(stepsIndex(r.steps));
  const int len = std::clamp(r.steps, GleetchStepsMin, GleetchLoopMax);
  o.v[GpPulses] = int16_t(std::clamp(r.pulses + (uni(s) < .3f ? (uni(s) < .5f ? -1 : 1) : 0), 1, len));
  o.v[GpRotate] = int16_t(r.rotate < 0 ? int(next(s) % uint32_t(len)) : r.rotate % len);
  o.v[GpClock] = int16_t(std::clamp(r.clock, 0, GleetchClocks - 1));
  o.v[GpAccents] = int16_t(std::clamp(r.accents, 0, int(o.v[GpPulses])));
  auto jit = [&](float v) { return v <= 0 ? int16_t(0) : knobOf(v * (.8f + .4f * uni(s))); };
  o.v[GpRatchet] = jit(r.ratchet); o.v[GpRoll] = int16_t(std::clamp(r.roll, 0, GleetchRolls - 1));
  o.v[GpGhost] = jit(r.ghost); o.v[GpJump] = jit(r.jump); o.v[GpMutate] = jit(r.mutate);
  o.recipe = int16_t(recipe);
  o.seed = next(s) | 1;
  p = o;
}
namespace { int figureOf(int role) { return role == DrumKick ? RfGround : role == DrumSnare ? RfAnswer : role == DrumHats ? RfSteady : role == DrumTexture ? RfLong : RfMotif; } }
void gleetchCalm(GleetchPatch &p) { p.v[GpTrigProb] = GleetchKnob; p.v[GpMutate] = 0; p.v[GpGhost] = 0; }
void gleetchApplyFeel(GleetchPatch &p, const HolosFeel &f) {
  const int len = gleetchLength(p);
  const float share = feelShareOf(f.density, figureOf(gleetchRecipeRole(p.recipe)), gleetchClockRatio(p.v[GpClock]));
  p.v[GpPulses] = int16_t(std::clamp(int(std::lround(share * len)), 1, len));
  p.v[GpAccents] = int16_t(std::min(p.v[GpAccents], p.v[GpPulses]));
  p.v[GpRatchet] = int16_t(f.ratchets ? std::clamp<int>(f.ratchet, 0, GleetchKnob) : 0);
  p.v[GpGhost] = int16_t(std::min<int>(p.v[GpGhost], int(std::lround(feelTurns(f.complexity) * 500))));   // (ghosts are notes too: never past half the COMPLEXITY)
}
void gleetchDrawRhythm(GleetchPatch &p, uint32_t seed, const HolosFeel *feel) {
  uint32_t s = mix32(seed ? seed : 1) | 1;
  const GleetchHits before = gleetchHits(p);
  // the lengths that meet the bar mostly (8, 16, 12 on a triplet clock); now and then any
  // drawn until at least half the hits move (the most different of the tries otherwise): never a near copy
  const bool structured = feel && feelStructured(feel->complexity, seed);
  const int figure = figureOf(gleetchRecipeRole(p.recipe));
  GleetchPatch best = p;float bestD = -1;
  for (int tries = 0; tries < 64; ++tries) {
    GleetchPatch q = p;
    q.seed = next(s) | 1;
    const bool triplet = q.v[GpClock] == 3 || q.v[GpClock] == 5;
    int len = gleetchLength(q);
    if (uni(s) < .35f) {
      static const int even[] = {16, 16, 16, 8, 8, 32, 12}, odd[] = {12, 12, 6, 24, 9};
      len = uni(s) < .12f ? 5 + int(next(s) % 12u) : triplet ? odd[next(s) % 5u] : even[next(s) % 7u];
    }
    q.v[GpSteps] = int16_t(stepsIndex(len));
    // the density keeps the row's character, moved: one to three pulses either way, never none
    const float was = std::min(int(p.v[GpPulses]), gleetchLength(p)) / float(gleetchLength(p));
    // (a loop of every step, or of nearly none, only sounds new with many more or fewer: past the first tries, up to half)
    const int spread = tries >= 24 ? std::max(2, len / 2) : uni(s) < .3f ? 4 : 2;
    const int pulses = std::clamp(int(std::lround(was * len)) + int(next(s) % uint32_t(2 * spread + 1)) - spread, 1, len - (len > 3 ? 1 : 0));
    q.v[GpPulses] = int16_t(pulses);
    if (feel) {   // the row's DENSITY: its share of the steps (one pulse either way, past the first tries, for a new figure)
      HolosFeel g = *feel;gleetchApplyFeel(q, g);
      if (tries >= 16) q.v[GpPulses] = int16_t(std::clamp(int(q.v[GpPulses]) + int(next(s) % 3u) - 1, 1, len));
    }
    q.v[GpRotate] = int16_t(uni(s) < .5f ? 0 : next(s) % uint32_t(len));
    if (structured) {   // the pulses as even as they go, turned to where the drum belongs: a kick on 1, a snare a beat
      // later, hats on any place of the beat, the rest anywhere; a pulse more or fewer now and then (3 or 5 for a kick's 4)
      if (figure != RfSteady && len >= 8 && uni(s) < .4f) q.v[GpPulses] = int16_t(std::clamp(int(q.v[GpPulses]) + (uni(s) < .5f ? -1 : 1), 1, len));
      const int beat = std::min(triplet ? 3 : 4, len), half = std::max(1, len / 2);
      const int turn = figure == RfGround ? (uni(s) < .6f ? 0 : 2 * int(next(s) % uint32_t(half)))
                     : figure == RfAnswer ? (uni(s) < .6f ? beat : beat + 2 * (int(next(s) % 3u) - 1)) : figure == RfSteady ? int(next(s) % uint32_t(beat)) : int(next(s) % uint32_t(len));
      q.v[GpRotate] = int16_t(((turn % len) + len) % len);
    }
    q.v[GpAccents] = int16_t(std::clamp(int(p.v[GpAccents]) + int(next(s) % 3u) - 1, 0, int(q.v[GpPulses])));
    const GleetchHits now = gleetchHits(q);
    if (!now.hits || now == before) continue;
    const float d = rhythmHeard({uint32_t(before.hits), before.length}, {uint32_t(now.hits), now.length});
    if (d >= RhythmNew) { p = q; return; }
    if (d > bestD) { bestD = d; best = q; }
  }
  if (bestD >= 0) p = best; else p.seed = next(s) | 1;
}
void gleetchVary(GleetchPatch &p, uint32_t seed, float amount) {
  uint32_t s = mix32(seed ? seed : 1) | 1;
  amount = std::clamp(amount, 0.f, 1.f);
  const GleetchPatch was = p;
  for (int tries = 0; tries < 4; ++tries) {
    p = was;
    for (int k : {GpCarrier, GpMod, GpFm, GpFeedback, GpCutoff, GpResonance, GpFilterEnv, GpRelease, GpReleaseSnap, GpPitchRelease, GpPitchSnap, GpPitchDepth, GpDrive}) {
      const float reach = k == GpCarrier ? .08f : k == GpMod || k == GpFm ? .15f : .22f;
      p.v[size_t(k)] = knobOf(q(p, k) + (uni(s) * 2 - 1) * reach * amount);
    }
    if (p.v[GpTuned] && uni(s) < amount * .5f) p.v[GpModNote] = int16_t(std::clamp(int(p.v[GpModNote]) + int(next(s) % 15u) - 7, 0, 127));
    if (uni(s) < amount * .15f) p.v[GpFilter] = int16_t(next(s) % uint32_t(GleetchFilters));
    if (uni(s) < amount * .15f) p.v[GpFeedMode] = int16_t(1 - p.v[GpFeedMode]);
    if (uni(s) < amount * .1f) p.v[GpPitchLoop] = int16_t(1 - p.v[GpPitchLoop]);
    for (int k : GleetchRangedParams) if (p.range[size_t(k)]) p.range[size_t(k)] = int16_t(std::clamp(int(p.range[size_t(k)] + (uni(s) * 2 - 1) * 250 * amount), -GleetchKnob, GleetchKnob));
    if (audible(p)) return;
  }
}
void gleetchDrawSection(GleetchPatch &p, int section, uint32_t seed) {
  uint32_t s = mix32(seed ? seed : 1) | 1;
  section = std::clamp(section, 0, GleetchSections - 1);
  if (section <= GsecOut) {   // Ephemere's die: each of the section's knobs anywhere along its own law (the ranges kept)
    const GleetchPatch was = p;
    for (int tries = 0; tries < 6; ++tries) {
      p = was;
      switch (section) {
      case GsecOsc:
        for (int k : {GpCarrier, GpMod, GpCarrierCents, GpModCents, GpFm, GpFeedback}) p.v[size_t(k)] = knobOf(uni(s));
        p.v[GpCarrierNote] = int16_t(next(s) % 128u); p.v[GpModNote] = int16_t(next(s) % 128u); p.v[GpFeedMode] = int16_t(uni(s) < .5f);
        break;
      case GsecFilter:
        for (int k : {GpCutoff, GpResonance, GpFilterEnv}) p.v[size_t(k)] = knobOf(uni(s));
        p.v[GpFilter] = int16_t(next(s) % uint32_t(GleetchFilters));
        break;
      case GsecAmp: for (int k : {GpRelease, GpAttackSnap, GpReleaseSnap}) p.v[size_t(k)] = knobOf(uni(s)); break;   // (ATTACK kept, as Ephemere's)
      case GsecPitch:
        for (int k : {GpPitchRelease, GpPitchSnap, GpPitchDepth}) p.v[size_t(k)] = knobOf(uni(s));
        p.v[GpPitchLoop] = int16_t(uni(s) < .5f);
        break;
      default:   // OUT: DRIVE anywhere; TRIG PROB (Ephemere's die draws it from nothing: here from a quarter up); a little RANDOM
        p.v[GpDrive] = knobOf(uni(s)); p.v[GpTrigProb] = knobOf(.25f + .75f * uni(s)); p.v[GpRandomVel] = knobOf(.5f * uni(s) * uni(s));
        break;
      }
      if (audible(p)) return;
    }
    return;
  }
  if (section == GsecRhythm) {   // another rhythm, always, its CLOCK drawn too
    static const int clocks[] = {2, 2, 2, 2, 3, 1, 4, 5};
    const GleetchHits before = gleetchHits(p);
    for (int tries = 0; tries < 48; ++tries) {
      GleetchPatch q = p;
      q.v[GpClock] = int16_t(clocks[next(s) % 8u]);
      const bool triplet = q.v[GpClock] == 3 || q.v[GpClock] == 5;
      static const int even[] = {16, 16, 8, 32, 12, 16}, odd[] = {12, 6, 24, 9};
      const int len = uni(s) < .15f ? 3 + int(next(s) % 14u) : triplet ? odd[next(s) % 4u] : even[next(s) % 6u];
      q.v[GpSteps] = int16_t(stepsIndex(len));
      q.v[GpPulses] = int16_t(1 + int(next(s) % uint32_t(std::max(1, len - 1))));
      q.v[GpRotate] = int16_t(uni(s) < .4f ? 0 : next(s) % uint32_t(len));
      q.v[GpAccents] = int16_t(next(s) % uint32_t(q.v[GpPulses] + 1));
      q.seed = next(s) | 1;
      const GleetchHits now = gleetchHits(q);
      if (!now.hits || now == before) continue;
      p = q;
      return;
    }
    return;
  }
  // GLITCH: new amounts and a new seed for them (the pulses kept)
  p.v[GpRatchet] = knobOf(.45f * uni(s) * uni(s) * 2);
  p.v[GpRoll] = int16_t(next(s) % uint32_t(GleetchRolls));
  p.v[GpGhost] = knobOf(.4f * uni(s));
  p.v[GpJump] = knobOf(.4f * uni(s) * uni(s) * 1.5f);
  p.v[GpMutate] = knobOf(.7f * uni(s));
  p.seed = next(s) | 1;
}
} // namespace amalthea
