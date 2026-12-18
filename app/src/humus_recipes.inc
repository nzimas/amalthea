// HUMUS's recipes (humus.cpp includes this inside its anonymous namespace). Each sets values over humusDefaults:
// A(...) looper 1's, B(...) looper 2's, G(...) the global ones. Append only: sessions name a recipe by its place.
// Speed steps: 0 -4X, 1 -2X, 2 -1X, 3 -1/2X, 4 1/2X, 5 1X, 6 2X, 7 4X. Effects: 0 STRETCH, 1 FILTER, 2 LOFI, 3 REVERB,
// 4 PITCH. PITCH's first control: .07 -2 OCT, .21 -1 OCT, .36 -5TH, .5 DETUNE, .64 +5TH, .79 +1 OCT, .93 +2 OCT.
// FILTER's SWEEP: under .5 a low pass closing to the left, over .5 a high pass rising to the right.
#define A(x) int16_t(1 + humusLooper(0, Kl##x))
#define B(x) int16_t(1 + humusLooper(1, Kl##x))
#define G(x) int16_t(1 + Kv##x)
const char *familyNames[] = {"MIRROR", "BACKWARDS", "SLOW", "STUTTER", "STRETCH", "HAZE", "SWEEP", "DUST", "ROOM",
                             "PRISM", "RESAMPLE", "DECAY", "TAPE", "STILL"};
enum { FMirror, FBackwards, FSlow, FStutter, FStretch, FHaze, FSweep, FDust, FRoom, FPrism, FResample, FDecay, FTape, FStill };
const Recipe recipes[] = {
  // ---- MIRROR: the loop as played, the second a step away from the first
  {FMirror, "TWINS", {{A(Loop), .5f}, {B(Loop), .45f}}},
  {FMirror, "OCTAVE UNDER", {{B(Speed), 4}, {B(Loop), .42f}}},
  {FMirror, "OCTAVE OVER", {{B(Speed), 6}, {B(Loop), .36f}}},
  {FMirror, "LEFT AND RIGHT", {{A(Out), 1}, {B(Out), 2}, {B(Speed), 4}, {A(Loop), .55f}, {B(Loop), .55f}}},
  {FMirror, "DOUBLE TIME", {{B(Speed), 6}, {B(SliceOn), 1}, {B(Length), .5f}, {B(Loop), .4f}}},
  {FMirror, "WIDE", {{A(Out), 1}, {B(Out), 2}, {A(Loop), .55f}, {B(Loop), .55f}, {B(FxOn), 1}, {B(Effect), 4}, {B(Fx1), .5f}, {B(Fx2), .6f}}},
  // ---- BACKWARDS: one or both reversed
  {FBackwards, "AGAINST", {{B(Speed), 2}, {B(Loop), .48f}}},
  {FBackwards, "BOTH WAYS", {{A(Speed), 2}, {B(Speed), 3}, {B(Loop), .42f}}},
  {FBackwards, "UNDERTOW", {{A(Speed), 2}, {B(Speed), 1}, {B(Loop), .4f}, {B(FxOn), 1}, {B(Effect), 1}, {B(Fx1), .3f}, {B(Fx2), .3f}}},
  {FBackwards, "RETURN", {{A(Speed), 3}, {A(FxOn), 1}, {A(Effect), 3}, {A(Fx1), .7f}, {A(Fx2), .45f}, {B(Speed), 5}, {B(Loop), .35f}}},
  {FBackwards, "UNSPOKEN", {{A(Speed), 2}, {A(SliceOn), 1}, {A(Length), .35f}, {A(Start), .4f}, {B(Speed), 2}, {B(SliceOn), 1}, {B(Length), .6f}, {B(Start), .1f}}},
  // ---- SLOW: half and quarter speeds, the loops sinking
  {FSlow, "SINKING", {{A(Speed), 4}, {B(Speed), 3}, {B(Loop), .45f}}},
  {FSlow, "DEEP", {{A(Speed), 4}, {B(Speed), 4}, {B(FxOn), 1}, {B(Effect), 4}, {B(Fx1), .21f}, {B(Fx2), .7f}, {B(Loop), .4f}}},
  {FSlow, "HEAVY AIR", {{A(Speed), 4}, {A(FxOn), 1}, {A(Effect), 3}, {A(Fx1), .8f}, {A(Fx2), .5f}, {B(Speed), 3}, {B(FxOn), 1}, {B(Effect), 1}, {B(Fx1), .2f}, {B(Fx2), .25f}}},
  {FSlow, "WADING", {{A(Speed), 4}, {A(SliceOn), 1}, {A(Length), .5f}, {B(Speed), 5}, {B(Loop), .35f}, {B(FxOn), 1}, {B(Effect), 0}, {B(Fx1), .6f}, {B(Fx2), .3f}}},
  {FSlow, "UNDERGROUND", {{A(Speed), 3}, {B(Speed), 4}, {A(FxOn), 1}, {A(Effect), 1}, {A(Fx1), .45f}, {A(Fx2), .18f}, {B(FxOn), 1}, {B(Effect), 1}, {B(Fx1), .55f}, {B(Fx2), .25f}}},
  // ---- STUTTER: short slices repeating
  {FStutter, "STAMMER", {{A(SliceOn), 1}, {A(Length), .08f}, {A(Start), .3f}, {B(SliceOn), 1}, {B(Length), .12f}, {B(Start), .6f}, {B(Loop), .45f}}},
  {FStutter, "STAIRS", {{A(SliceOn), 1}, {A(Length), .16f}, {B(SliceOn), 1}, {B(Length), .16f}, {B(Start), .5f}, {B(Speed), 6}, {B(Loop), .4f}}},
  {FStutter, "SKIPPING", {{A(SliceOn), 1}, {A(Length), .25f}, {A(Start), .25f}, {B(SliceOn), 1}, {B(Length), .05f}, {B(Start), .75f}, {B(Speed), 2}, {B(Loop), .42f}}},
  {FStutter, "MACHINE", {{A(SliceOn), 1}, {A(Length), .04f}, {A(Speed), 6}, {A(FxOn), 1}, {A(Effect), 2}, {A(Fx1), .3f}, {A(Fx2), .4f}, {B(SliceOn), 1}, {B(Length), .25f}, {B(Loop), .45f}}},
  {FStutter, "FLICKER", {{A(SliceOn), 1}, {A(Length), .06f}, {A(Start), .1f}, {A(Out), 1}, {B(SliceOn), 1}, {B(Length), .09f}, {B(Start), .55f}, {B(Out), 2}, {A(Loop), .55f}, {B(Loop), .55f}}},
  {FStutter, "HICCUP", {{A(SliceOn), 1}, {A(Length), .12f}, {A(Speed), 3}, {B(SliceOn), 1}, {B(Length), .5f}, {B(Speed), 6}, {B(Loop), .38f}}},
  // ---- STRETCH: the loop's time pulled apart, its pitch kept
  {FStretch, "PULLED", {{A(FxOn), 1}, {A(Effect), 0}, {A(Fx1), .55f}, {A(Fx2), .3f}, {B(Loop), .35f}}},
  {FStretch, "HALF TIME", {{A(FxOn), 1}, {A(Effect), 0}, {A(Fx1), .65f}, {A(Fx2), .25f}, {B(FxOn), 1}, {B(Effect), 0}, {B(Fx1), .4f}, {B(Fx2), .12f}, {B(Loop), .38f}}},
  {FStretch, "HURRIED", {{A(FxOn), 1}, {A(Effect), 0}, {A(Fx1), .5f}, {A(Fx2), .8f}, {B(Speed), 4}, {B(Loop), .4f}}},
  {FStretch, "ELASTIC", {{A(FxOn), 1}, {A(Effect), 0}, {A(Fx1), .45f}, {A(Fx2), .2f}, {B(FxOn), 1}, {B(Effect), 0}, {B(Fx1), .45f}, {B(Fx2), .75f}, {A(Out), 1}, {B(Out), 2}, {A(Loop), .55f}, {B(Loop), .55f}}},
  {FStretch, "LIVE STRETCH", {{A(FxOn), 1}, {A(Effect), 0}, {A(Fx1), .55f}, {A(Fx2), .25f}, {A(LoopFx), 0}, {A(DirectFx), 1}, {A(Direct), .5f}, {A(Loop), .4f}}},
  // ---- HAZE: small grains, a cloud of the loop
  {FHaze, "POLLEN", {{A(FxOn), 1}, {A(Effect), 0}, {A(Fx1), .15f}, {A(Fx2), .35f}, {B(FxOn), 1}, {B(Effect), 3}, {B(Fx1), .7f}, {B(Fx2), .6f}, {B(Loop), .4f}, {G(Spread), 1}}},
  {FHaze, "SPORES", {{A(FxOn), 1}, {A(Effect), 0}, {A(Fx1), .08f}, {A(Fx2), .5f}, {B(FxOn), 1}, {B(Effect), 0}, {B(Fx1), .2f}, {B(Fx2), .15f}, {B(Speed), 4}, {G(Spread), 1}}},
  {FHaze, "MIST", {{A(FxOn), 1}, {A(Effect), 0}, {A(Fx1), .22f}, {A(Fx2), .1f}, {B(FxOn), 1}, {B(Effect), 3}, {B(Fx1), .9f}, {B(Fx2), .75f}, {B(Loop), .38f}, {G(Spread), 1}}},
  {FHaze, "SWARM", {{A(FxOn), 1}, {A(Effect), 0}, {A(Fx1), .05f}, {A(Fx2), .7f}, {A(Speed), 6}, {B(FxOn), 1}, {B(Effect), 0}, {B(Fx1), .1f}, {B(Fx2), .4f}, {B(Speed), 3}, {G(Spread), 1}}},
  {FHaze, "BREATH", {{A(FxOn), 1}, {A(Effect), 0}, {A(Fx1), .3f}, {A(Fx2), .2f}, {A(LoopFx), 1}, {B(FxOn), 1}, {B(Effect), 1}, {B(Fx1), .3f}, {B(Fx2), .62f}, {B(Loop), .42f}, {G(Spread), 1}}},
  // ---- SWEEP: filters, low and high, ringing
  {FSweep, "DUSK", {{A(FxOn), 1}, {A(Effect), 1}, {A(Fx1), .45f}, {A(Fx2), .22f}, {B(FxOn), 1}, {B(Effect), 1}, {B(Fx1), .6f}, {B(Fx2), .75f}, {B(Loop), .4f}}},
  {FSweep, "TELEPHONE", {{A(FxOn), 1}, {A(Effect), 1}, {A(Fx1), .35f}, {A(Fx2), .78f}, {B(FxOn), 1}, {B(Effect), 1}, {B(Fx1), .3f}, {B(Fx2), .2f}, {B(Speed), 4}, {B(Loop), .45f}}},
  {FSweep, "WHISTLING", {{A(FxOn), 1}, {A(Effect), 1}, {A(Fx1), .85f}, {A(Fx2), .3f}, {B(FxOn), 1}, {B(Effect), 1}, {B(Fx1), .8f}, {B(Fx2), .68f}, {B(Loop), .35f}, {G(Spread), 1}}},
  {FSweep, "MUFFLED ROOM", {{A(FxOn), 1}, {A(Effect), 1}, {A(Fx1), .2f}, {A(Fx2), .12f}, {A(Loop), .6f}, {B(FxOn), 1}, {B(Effect), 3}, {B(Fx1), .6f}, {B(Fx2), .5f}, {B(Loop), .35f}}},
  {FSweep, "THIN LIGHT", {{A(FxOn), 1}, {A(Effect), 1}, {A(Fx1), .55f}, {A(Fx2), .85f}, {B(FxOn), 1}, {B(Effect), 1}, {B(Fx1), .55f}, {B(Fx2), .9f}, {B(Speed), 6}, {B(Loop), .4f}, {G(Spread), 1}}},
  {FSweep, "LIVE FILTER", {{A(FxOn), 1}, {A(Effect), 1}, {A(Fx1), .6f}, {A(Fx2), .3f}, {A(DirectFx), 1}, {A(LoopFx), 0}, {A(Direct), .5f}, {A(Loop), .45f}}},
  // ---- DUST: lofi, the loops worn down
  {FDust, "WORN", {{A(FxOn), 1}, {A(Effect), 2}, {A(Fx1), .2f}, {A(Fx2), .35f}, {B(Loop), .38f}}},
  {FDust, "CRUMBS", {{A(FxOn), 1}, {A(Effect), 2}, {A(Fx1), .55f}, {A(Fx2), .6f}, {B(FxOn), 1}, {B(Effect), 2}, {B(Fx1), .15f}, {B(Fx2), .75f}, {B(Speed), 4}, {B(Loop), .38f}}},
  {FDust, "TOY", {{A(FxOn), 1}, {A(Effect), 2}, {A(Fx1), .45f}, {A(Fx2), .5f}, {A(Speed), 6}, {B(FxOn), 1}, {B(Effect), 1}, {B(Fx1), .4f}, {B(Fx2), .3f}, {B(Loop), .42f}}},
  {FDust, "GRIT UNDER", {{A(Loop), .45f}, {B(FxOn), 1}, {B(Effect), 2}, {B(Fx1), .7f}, {B(Fx2), .7f}, {B(Speed), 4}, {B(Loop), .35f}}},
  {FDust, "RUST", {{A(FxOn), 1}, {A(Effect), 2}, {A(Fx1), .3f}, {A(Fx2), .8f}, {A(SliceOn), 1}, {A(Length), .2f}, {B(FxOn), 1}, {B(Effect), 3}, {B(Fx1), .5f}, {B(Fx2), .45f}, {B(Loop), .4f}, {G(Spread), 1}}},
  // ---- ROOM: reverb, from a chamber to a hall that never ends
  {FRoom, "CHAMBER", {{A(FxOn), 1}, {A(Effect), 3}, {A(Fx1), .4f}, {A(Fx2), .4f}, {B(Speed), 4}, {B(Loop), .38f}}},
  {FRoom, "CATHEDRAL", {{A(FxOn), 1}, {A(Effect), 3}, {A(Fx1), .9f}, {A(Fx2), .6f}, {B(FxOn), 1}, {B(Effect), 3}, {B(Fx1), .95f}, {B(Fx2), .8f}, {B(Speed), 3}, {B(Loop), .38f}, {G(Spread), 1}}},
  {FRoom, "DISTANT", {{A(FxOn), 1}, {A(Effect), 3}, {A(Fx1), .75f}, {A(Fx2), .85f}, {A(Loop), .55f}, {B(FxOn), 1}, {B(Effect), 1}, {B(Fx1), .3f}, {B(Fx2), .25f}, {B(Loop), .35f}}},
  {FRoom, "LIVE ROOM", {{A(FxOn), 1}, {A(Effect), 3}, {A(Fx1), .7f}, {A(Fx2), .5f}, {A(DirectFx), 1}, {A(Direct), .45f}, {B(Speed), 4}, {B(Loop), .38f}, {G(Spread), 1}}},
  {FRoom, "CAVE", {{A(FxOn), 1}, {A(Effect), 3}, {A(Fx1), .85f}, {A(Fx2), .55f}, {A(Speed), 4}, {B(FxOn), 1}, {B(Effect), 1}, {B(Fx1), .25f}, {B(Fx2), .15f}, {B(Speed), 3}, {B(Loop), .4f}}},
  // ---- PRISM: pitch, octaves and fifths
  {FPrism, "FIFTHS", {{A(FxOn), 1}, {A(Effect), 4}, {A(Fx1), .64f}, {A(Fx2), .45f}, {B(FxOn), 1}, {B(Effect), 4}, {B(Fx1), .36f}, {B(Fx2), .45f}, {B(Loop), .4f}}},
  {FPrism, "CHOIR", {{A(FxOn), 1}, {A(Effect), 4}, {A(Fx1), .5f}, {A(Fx2), .55f}, {B(FxOn), 1}, {B(Effect), 4}, {B(Fx1), .79f}, {B(Fx2), .35f}, {B(Loop), .38f}, {G(Spread), 1}}},
  {FPrism, "SUB", {{A(FxOn), 1}, {A(Effect), 4}, {A(Fx1), .21f}, {A(Fx2), .4f}, {B(FxOn), 1}, {B(Effect), 4}, {B(Fx1), .07f}, {B(Fx2), .6f}, {B(Loop), .35f}}},
  {FPrism, "SHIMMER", {{A(FxOn), 1}, {A(Effect), 4}, {A(Fx1), .79f}, {A(Fx2), .5f}, {B(FxOn), 1}, {B(Effect), 3}, {B(Fx1), .9f}, {B(Fx2), .75f}, {B(Other), 1}, {B(Loop), .4f}, {G(Spread), 1}}},
  {FPrism, "CHORUS", {{A(FxOn), 1}, {A(Effect), 4}, {A(Fx1), .5f}, {A(Fx2), .5f}, {A(Loop), .55f}, {B(Speed), 4}, {B(FxOn), 1}, {B(Effect), 4}, {B(Fx1), .5f}, {B(Fx2), .5f}, {B(Loop), .38f}, {G(Spread), 1}}},
  {FPrism, "LIVE OCTAVE", {{A(FxOn), 1}, {A(Effect), 4}, {A(Fx1), .21f}, {A(Fx2), .7f}, {A(DirectFx), 1}, {A(LoopFx), 0}, {A(Direct), .5f}, {A(Loop), .45f}}},
  // ---- RESAMPLE: a looper recording the other, as it plays
  {FResample, "SECOND GENERATION", {{B(Other), 1}, {A(Speed), 4}, {B(Speed), 4}, {B(Loop), .45f}}},
  {FResample, "COPY OF A COPY", {{B(Other), 1}, {A(FxOn), 1}, {A(Effect), 2}, {A(Fx1), .2f}, {A(Fx2), .4f}, {B(FxOn), 1}, {B(Effect), 1}, {B(Fx1), .35f}, {B(Fx2), .3f}, {B(Speed), 2}}},
  {FResample, "GRAFT", {{B(Other), 1}, {A(SliceOn), 1}, {A(Length), .15f}, {B(FxOn), 1}, {B(Effect), 0}, {B(Fx1), .35f}, {B(Fx2), .25f}, {B(Loop), .45f}}},
  {FResample, "FOLDED", {{B(Other), 1}, {A(Speed), 2}, {B(Speed), 6}, {B(FxOn), 1}, {B(Effect), 3}, {B(Fx1), .7f}, {B(Fx2), .5f}, {B(Loop), .42f}, {G(Spread), 1}}},
  {FResample, "EACH OTHER", {{A(Other), 1}, {B(Other), 1}, {A(Fade), .7f}, {B(Fade), .7f}, {A(Speed), 4}, {B(Speed), 3}, {A(Loop), .45f}, {B(Loop), .42f}}},
  // ---- DECAY: FADE down, each overdub burying the layer under it
  {FDecay, "COMPOST", {{A(Fade), .72f}, {B(Fade), .6f}, {B(Speed), 4}, {B(Loop), .42f}}},
  {FDecay, "LEAF LITTER", {{A(Fade), .8f}, {A(FxOn), 1}, {A(Effect), 1}, {A(Fx1), .3f}, {A(Fx2), .3f}, {B(Fade), .55f}, {B(Speed), 2}, {B(Loop), .4f}}},
  {FDecay, "MEMORY", {{A(Fade), .85f}, {A(FxOn), 1}, {A(Effect), 3}, {A(Fx1), .65f}, {A(Fx2), .4f}, {B(Fade), .85f}, {B(Speed), 3}, {B(Loop), .38f}}},
  {FDecay, "ROT", {{A(Fade), .5f}, {A(FxOn), 1}, {A(Effect), 2}, {A(Fx1), .25f}, {A(Fx2), .5f}, {B(Fade), .65f}, {B(Other), 1}, {B(Speed), 4}, {B(Loop), .42f}}},
  {FDecay, "WEATHERING", {{A(Fade), .9f}, {B(Fade), .75f}, {A(SliceOn), 1}, {A(Length), .6f}, {B(SliceOn), 1}, {B(Length), .3f}, {B(Start), .5f}, {B(Loop), .42f}}},
  // ---- TAPE: speeds doubled and quartered, a machine wound by hand
  {FTape, "FAST FORWARD", {{A(Speed), 6}, {B(Speed), 7}, {B(Loop), .35f}}},
  {FTape, "REWIND", {{A(Speed), 1}, {B(Speed), 0}, {B(Loop), .35f}}},
  {FTape, "CHIPMUNK CHOIR", {{A(Speed), 6}, {A(FxOn), 1}, {A(Effect), 3}, {A(Fx1), .5f}, {A(Fx2), .35f}, {B(Speed), 1}, {B(Loop), .4f}}},
  {FTape, "WARBLE", {{A(Speed), 5}, {A(FxOn), 1}, {A(Effect), 4}, {A(Fx1), .5f}, {A(Fx2), .6f}, {B(Speed), 4}, {B(FxOn), 1}, {B(Effect), 2}, {B(Fx1), .12f}, {B(Fx2), .3f}, {B(Loop), .42f}}},
  {FTape, "SPOOLS", {{A(Speed), 6}, {A(Out), 1}, {B(Speed), 1}, {B(Out), 2}, {A(Loop), .55f}, {B(Loop), .55f}}},
  // ---- STILL: time standing, the loops frozen into drones
  {FStill, "AMBER", {{A(FxOn), 1}, {A(Effect), 0}, {A(Fx1), .35f}, {A(Fx2), 0}, {B(FxOn), 1}, {B(Effect), 3}, {B(Fx1), .9f}, {B(Fx2), .7f}, {B(Loop), .38f}, {G(Spread), 1}}},
  {FStill, "STANDING STONE", {{A(FxOn), 1}, {A(Effect), 0}, {A(Fx1), .5f}, {A(Fx2), .02f}, {A(Speed), 4}, {B(FxOn), 1}, {B(Effect), 0}, {B(Fx1), .25f}, {B(Fx2), .02f}, {B(Speed), 3}, {G(Spread), 1}}},
  {FStill, "HELD BREATH", {{A(FxOn), 1}, {A(Effect), 0}, {A(Fx1), .25f}, {A(Fx2), .08f}, {B(FxOn), 1}, {B(Effect), 4}, {B(Fx1), .21f}, {B(Fx2), .6f}, {B(Loop), .4f}}},
  {FStill, "FROZEN POND", {{A(FxOn), 1}, {A(Effect), 0}, {A(Fx1), .4f}, {A(Fx2), .01f}, {A(DirectFx), 1}, {A(LoopFx), 0}, {A(Direct), .5f}, {A(DryStretch), 1}, {B(FxOn), 1}, {B(Effect), 3}, {B(Fx1), .85f}, {B(Fx2), .65f}, {B(Other), 1}, {B(Loop), .38f}}},
  {FStill, "SEDIMENT", {{A(FxOn), 1}, {A(Effect), 0}, {A(Fx1), .6f}, {A(Fx2), .05f}, {A(Speed), 3}, {B(FxOn), 1}, {B(Effect), 1}, {B(Fx1), .4f}, {B(Fx2), .15f}, {B(Speed), 4}, {B(Loop), .42f}}},
};
#undef A
#undef B
#undef G
