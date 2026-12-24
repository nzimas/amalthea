// ARSONIST's generators (arsonist_gen.hpp). The rules are docs/ARSONIST.md's "Genre rules"; the weights per style
// are in StyleSpec below. Pitches are in E standard (the tuning shifts the sound, never the fingering).
#include "arsonist_gen.hpp"
#include "core.hpp"
#include "granola_synth.h"
#include <algorithm>
#include <set>
#include <cmath>
#include <cstring>
namespace amalthea {
namespace {

// ------------------------------------------------------------------------------------------------ random
struct Rng {
  uint64_t s;
  explicit Rng(uint32_t seed) : s(0x9e3779b97f4a7c15ull ^ (uint64_t(seed) * 0xbf58476d1ce4e5b9ull)) { next(); next(); }
  uint32_t next() { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return uint32_t(s >> 11); }
  float uni() { return float(next() & 0xffffff) / float(0x1000000); }
  int range(int a, int b) { return a + int(next() % uint32_t(b - a + 1)); }   // inclusive
  bool chance(float p) { return uni() < p; }
  template <size_t N> int weighted(const std::array<float, N> &w) {
    float t = 0;for (float v : w) t += v;
    float x = uni() * t;
    for (size_t i = 0; i < N; ++i) { if (x < w[i]) return int(i); x -= w[i]; }
    return int(N - 1);
  }
  float gauss() { float a = 0;for (int k = 0; k < 4; ++k) a += uni();return (a - 2.f) * 1.7f; }
  int pick3(int a, int b, int c) { const int k = range(0, 2); return k == 0 ? a : k == 1 ? b : c; }
};
uint32_t mix(uint32_t a, uint32_t b) { uint32_t h = a * 0x9e3779b1u ^ (b + 0x7f4a7c15u + (a << 6) + (a >> 2));h ^= h >> 15;h *= 0x2c1b3c6du;h ^= h >> 12;return h ? h : 1; }

// ------------------------------------------------------------------------------------------------ the styles
struct StyleSpec {
  int tempoLo, tempoHi;                       // the song's tempo (the fast riffs')
  std::array<float, ArsFeels> feel;           // AfBlast .. AfIntro
  std::array<float, 19> rhythm;               // ApTremoloChords, TremoloMelody, Pedal, Drone, Gallop, Arpeggio, Strum, Dissonant, SkankChords, SludgeRiff, Chug, Staccato, Ostinato, MathRiff, Wall, Chime, Scratch, Line, Ringing
  std::array<float, ArsChordQualities> quality;
  std::array<float, 5> lead;                  // tacet, melody, harmony, octave, bends
  std::array<float, 12> synth;                // tacet, pad, arp, melody, drone, stabs, twirl, acid, pulse, noise, sequence, one finger
  int riffsLo, riffsHi, repeatScale;          // repeatScale: 1 normal, 2 hypnotic
  float waltz;                                // a riff in 3/4
  float chromatic;                            // chord moves outside the key
  float drone;                                // open strings left ringing over chords
  float tempoChange;                          // a riff away from the song's tempo
  float tight;                                // the drummer
  float odd = 0;                              // (post-metal) a crest, the toms or a build in an odd metre
};
// HUNGER: raw, hypnotic, a riff for minutes. FROST: fast, chaotic, dissonant. NIGHTSIDE: symphonic, harmonic minor.
// ASHEN: slow, ambient, ringing. MARCH: cold, mid-paced, palm-muted.
const StyleSpec Spec[ArsonistStyles] = {
    // HUNGER
    {172, 212, {0.42f, 0.03f, 0.25f, 0.14f, 0.04f, 0.08f, 0.0f, 0.02f, 0.0f, 0.02f},
     {0.46f, 0.24f, 0.08f, 0.14f, 0.0f, 0.03f, 0.02f, 0.01f, 0.02f},
     {0.12f, 0.52f, 0.02f, 0.10f, 0.10f, 0.08f, 0.02f, 0.02f, 0.01f, 0.01f},
     {0.42f, 0.10f, 0.26f, 0.20f, 0.02f}, {0.78f, 0.08f, 0.0f, 0.04f, 0.10f, 0.0f},
     3, 4, 2, 0.04f, 0.25f, 0.30f, 0.10f, 0.45f},
    // FROST
    {205, 262, {0.34f, 0.18f, 0.10f, 0.04f, 0.18f, 0.06f, 0.0f, 0.02f, 0.06f, 0.02f},
     {0.24f, 0.20f, 0.16f, 0.04f, 0.10f, 0.0f, 0.0f, 0.26f, 0.0f},
     {0.26f, 0.22f, 0.02f, 0.04f, 0.02f, 0.10f, 0.14f, 0.08f, 0.04f, 0.08f},
     {0.40f, 0.20f, 0.20f, 0.12f, 0.08f}, {0.86f, 0.06f, 0.0f, 0.0f, 0.04f, 0.04f},
     4, 7, 1, 0.03f, 0.45f, 0.10f, 0.35f, 0.92f},
    // NIGHTSIDE
    {168, 204, {0.36f, 0.06f, 0.18f, 0.04f, 0.10f, 0.14f, 0.02f, 0.06f, 0.0f, 0.04f},
     {0.30f, 0.34f, 0.08f, 0.04f, 0.0f, 0.14f, 0.08f, 0.02f, 0.0f},
     {0.14f, 0.44f, 0.16f, 0.10f, 0.04f, 0.04f, 0.02f, 0.06f, 0.0f, 0.0f},
     {0.18f, 0.32f, 0.32f, 0.10f, 0.08f}, {0.12f, 0.42f, 0.18f, 0.18f, 0.06f, 0.04f},
     4, 6, 1, 0.16f, 0.15f, 0.12f, 0.20f, 0.80f},
    // ASHEN
    {64, 112, {0.0f, 0.0f, 0.08f, 0.0f, 0.0f, 0.42f, 0.36f, 0.08f, 0.0f, 0.06f},
     {0.24f, 0.10f, 0.04f, 0.20f, 0.0f, 0.20f, 0.22f, 0.0f, 0.0f},
     {0.10f, 0.48f, 0.04f, 0.16f, 0.14f, 0.06f, 0.0f, 0.0f, 0.02f, 0.0f},
     {0.30f, 0.30f, 0.10f, 0.05f, 0.25f}, {0.22f, 0.20f, 0.06f, 0.30f, 0.22f, 0.0f},
     3, 4, 2, 0.12f, 0.12f, 0.45f, 0.15f, 0.40f},
    // MARCH
    {104, 152, {0.04f, 0.04f, 0.14f, 0.20f, 0.22f, 0.12f, 0.0f, 0.02f, 0.22f, 0.0f},
     {0.18f, 0.06f, 0.14f, 0.12f, 0.32f, 0.0f, 0.04f, 0.04f, 0.10f},
     {0.44f, 0.22f, 0.02f, 0.02f, 0.02f, 0.14f, 0.12f, 0.0f, 0.02f, 0.0f},
     {0.46f, 0.16f, 0.18f, 0.16f, 0.04f}, {0.52f, 0.14f, 0.04f, 0.06f, 0.08f, 0.16f},
     3, 5, 1, 0.06f, 0.30f, 0.10f, 0.20f, 0.85f},
    // MIRE: sludge. Swung, fuzzed, bent; doom's weight, the tempo of a crawl.
    {70, 110, {0, 0, 0, 0, 0, 0.15f, 0.12f, 0, 0.04f, 0.04f, 0.40f, 0.05f, 0, 0.08f, 0, 0.06f, 0},
     {0, 0, 0.05f, 0.12f, 0.04f, 0, 0.14f, 0.10f, 0, 0.45f, 0.10f},
     {0.50f, 0.15f, 0, 0, 0.02f, 0.10f, 0.08f, 0, 0.08f, 0.07f},
     {0.50f, 0.15f, 0.05f, 0.05f, 0.25f}, {0.50f, 0.08f, 0, 0.04f, 0.30f, 0.05f, 0, 0.03f, 0},
     3, 5, 2, 0.08f, 0.30f, 0.15f, 0.25f, 0.45f},
    // VOID: psychedelic black metal. Blasts that spiral, krautrock pulses, dissonance, synths twirling.
    {150, 210, {0.20f, 0, 0, 0, 0.05f, 0.08f, 0.04f, 0, 0, 0.04f, 0.06f, 0, 0.25f, 0.13f, 0.10f, 0, 0},
     {0.20f, 0.20f, 0.10f, 0.10f, 0, 0.10f, 0, 0.20f, 0, 0.05f, 0.05f},
     {0.15f, 0.30f, 0, 0.05f, 0.07f, 0.10f, 0.15f, 0.08f, 0, 0.10f},
     {0.30f, 0.30f, 0.10f, 0.10f, 0.20f}, {0.10f, 0.10f, 0.10f, 0.10f, 0.15f, 0, 0.30f, 0.10f, 0.04f},
     4, 6, 2, 0.05f, 0.40f, 0.30f, 0.40f, 0.70f},
    // MIST: atmospheric black metal. Tremolo washes that lift, open chords, pads.
    {130, 190, {0.25f, 0, 0, 0, 0.05f, 0.15f, 0.05f, 0.05f, 0, 0.10f, 0, 0, 0.05f, 0, 0.30f, 0, 0},
     {0.35f, 0.20f, 0.05f, 0.15f, 0, 0.15f, 0.10f, 0, 0, 0, 0},
     {0.15f, 0.30f, 0.10f, 0.15f, 0.15f, 0.10f, 0, 0, 0.05f, 0},
     {0.30f, 0.45f, 0.15f, 0.05f, 0.05f}, {0.10f, 0.45f, 0.10f, 0.10f, 0.20f, 0, 0.05f, 0, 0},
     3, 5, 2, 0.10f, 0.10f, 0.40f, 0.20f, 0.70f},
    // FUNERAL: doom. Dirges, long chords left ringing, a slow crash.
    {50, 80, {0, 0, 0, 0, 0, 0.10f, 0.30f, 0.05f, 0, 0.10f, 0.10f, 0.35f, 0, 0, 0, 0, 0},
     {0, 0, 0.10f, 0.25f, 0, 0.15f, 0.30f, 0.05f, 0, 0.15f, 0},
     {0.30f, 0.30f, 0, 0.10f, 0, 0.10f, 0.05f, 0.05f, 0.10f, 0},
     {0.45f, 0.25f, 0.10f, 0, 0.20f}, {0.25f, 0.30f, 0.05f, 0.10f, 0.30f, 0, 0, 0, 0},
     3, 4, 2, 0.20f, 0.10f, 0.35f, 0.15f, 0.50f},
    // FOUNDRY: industrial. Mechanical: staccato chords and chugs locked to the kick, the FM machine beside the kit,
    // VAP basses and pulses; almost never a lead, never an orchestra.
    {110, 160, {0, 0, 0, 0, 0.05f, 0.08f, 0, 0, 0.06f, 0.05f, 0, 0, 0, 0.06f, 0, 0.35f, 0.35f, 0},
     {0, 0, 0, 0, 0.05f, 0, 0, 0.05f, 0, 0, 0.45f, 0.45f, 0},
     {0.70f, 0.05f, 0, 0, 0, 0, 0.05f, 0, 0.15f, 0.05f},
     {0.90f, 0.05f, 0, 0.05f, 0}, {0.14f, 0.07f, 0.02f, 0, 0.04f, 0.16f, 0.01f, 0.10f, 0.18f, 0.28f},
     3, 5, 1, 0, 0.10f, 0, 0.10f, 0.98f},
    // PISTON: industrial. A stomping groove of staccato chords, the machine and the kit together, stabs.
    {95, 135, {0, 0, 0, 0, 0, 0.10f, 0.05f, 0, 0, 0.05f, 0, 0, 0, 0.05f, 0, 0.50f, 0.25f, 0},
     {0, 0, 0, 0.05f, 0, 0, 0.05f, 0, 0, 0, 0.35f, 0.55f, 0},
     {0.70f, 0.05f, 0, 0, 0, 0.05f, 0.05f, 0, 0.12f, 0.03f},
     {0.95f, 0, 0, 0.05f, 0}, {0.16f, 0.06f, 0, 0, 0.08f, 0.22f, 0, 0.08f, 0.18f, 0.22f},
     2, 4, 1, 0, 0.10f, 0, 0.10f, 0.98f},
    // RUST: industrial, the machine in front: acid and pulses, chugs under them, noise.
    {120, 170, {0, 0, 0, 0, 0, 0.05f, 0, 0, 0, 0.05f, 0, 0, 0, 0.15f, 0, 0.25f, 0.45f, 0.05f},
     {0, 0, 0, 0.15f, 0, 0, 0, 0.15f, 0, 0, 0.35f, 0.35f, 0},
     {0.55f, 0.05f, 0, 0, 0, 0.05f, 0.10f, 0.05f, 0.10f, 0.10f},
     {0.97f, 0, 0, 0.03f, 0}, {0.06f, 0.05f, 0.02f, 0, 0.04f, 0.10f, 0.02f, 0.24f, 0.17f, 0.30f},
     2, 4, 1, 0, 0.30f, 0, 0.10f, 0.98f},
    // MOTOR: krautrock. The motorik pulse for minutes, a guitar ostinato, the organ, arpeggios turning.
    {115, 150, {0, 0, 0, 0, 0, 0.05f, 0, 0, 0, 0.10f, 0, 0, 0, 0.65f, 0.05f, 0, 0, 0.15f},
     {0, 0, 0.10f, 0.15f, 0, 0.10f, 0.10f, 0, 0, 0, 0.15f, 0, 0.40f},
     {0.15f, 0.30f, 0.20f, 0.15f, 0.20f, 0, 0, 0, 0, 0},
     {0.55f, 0.30f, 0, 0, 0.15f}, {0.10f, 0.10f, 0.25f, 0.05f, 0.15f, 0, 0.25f, 0, 0.10f},
     2, 4, 2, 0, 0.10f, 0.30f, 0.05f, 0.92f},
    // ORBIT: space rock. Drifting grooves, fuzz drones and echoes, the synths in orbit.
    {100, 150, {0, 0, 0, 0, 0, 0.10f, 0, 0, 0, 0.10f, 0, 0, 0, 0.35f, 0.10f, 0, 0, 0.35f},
     {0, 0.10f, 0, 0.30f, 0, 0.15f, 0.15f, 0, 0, 0, 0.05f, 0, 0.25f},
     {0.20f, 0.30f, 0.15f, 0.15f, 0.20f, 0, 0, 0, 0, 0},
     {0.40f, 0.30f, 0, 0, 0.30f}, {0.05f, 0.20f, 0.15f, 0.15f, 0.20f, 0, 0.25f, 0, 0},
     2, 4, 2, 0, 0.15f, 0.45f, 0.10f, 0.80f},
    // PYRE: doom. Slow and heavy, the riff strummed and left to ring, bends, the organ behind.
    {60, 100, {0, 0, 0, 0, 0, 0.30f, 0.45f, 0.10f, 0.05f, 0.10f},
     {0, 0, 0.10f, 0.20f, 0.10f, 0.15f, 0.25f, 0, 0, 0.20f, 0, 0, 0},
     {0.40f, 0.30f, 0.10f, 0, 0, 0.10f, 0, 0.10f, 0, 0},
     {0.30f, 0.25f, 0.15f, 0, 0.30f}, {0.30f, 0.25f, 0, 0.20f, 0.25f, 0, 0, 0, 0},
     3, 5, 1, 0.12f, 0.10f, 0.25f, 0.15f, 0.65f},
    // (feels:) BLAST HAMMER SKANK PUNK DBASS HALF DOOM WALTZ GALLOP INTRO SLUDGE DIRGE SPIRAL MOTORIK SWELL STOMP MACHINE DRIFT
    //          MATH POLY CREST TRIBAL BUILD DRIVE TOMS COLD
    // (guitars:) TREMOLO CHORDS, MELODY, PEDAL, DRONE, GALLOP, ARPEGGIO, STRUM, DISSONANT, SKANK, SLUDGE, CHUG, STACCATO,
    //            OSTINATO, MATH, WALL, CHIME, SCRATCH, LINE, RINGING
    // TIDE: post-metal, oceanic. Clean arpeggios swelling into walls, long builds, 5/4 and 7/4, riffs that cycle.
    {80, 130, {0, 0, 0, 0, 0, 0.05f, 0, 0, 0, 0.05f, 0.05f, 0, 0, 0, 0, 0, 0, 0, 0.15f, 0.20f, 0.20f, 0.10f, 0.20f, 0, 0, 0},
     {0.10f, 0, 0, 0.10f, 0, 0.15f, 0.05f, 0, 0, 0.05f, 0, 0, 0, 0.25f, 0.30f, 0, 0},
     {0.20f, 0.25f, 0.05f, 0.20f, 0.20f, 0.05f, 0.02f, 0, 0.03f, 0},
     {0.35f, 0.35f, 0.10f, 0.10f, 0.10f}, {0.35f, 0.30f, 0.05f, 0.05f, 0.25f, 0, 0, 0, 0, 0, 0},
     3, 5, 2, 0.05f, 0.10f, 0.45f, 0.15f, 0.75f, 0.45f},
    // MONOLITH: post-metal, crushing. The toms' groove, chords struck and left to ring, a slow peak.
    {60, 110, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.06f, 0, 0, 0, 0, 0, 0, 0, 0.12f, 0.12f, 0.30f, 0.30f, 0.10f, 0, 0, 0},
     {0, 0, 0, 0.10f, 0, 0, 0.10f, 0.05f, 0, 0.15f, 0, 0, 0, 0.20f, 0.40f, 0, 0},
     {0.40f, 0.20f, 0, 0, 0.05f, 0.10f, 0.10f, 0, 0.10f, 0.05f},
     {0.50f, 0.15f, 0, 0.10f, 0.25f}, {0.40f, 0.15f, 0, 0, 0.35f, 0.05f, 0, 0, 0, 0.05f, 0},
     3, 5, 2, 0.05f, 0.20f, 0.30f, 0.10f, 0.70f, 0.40f},
    // PRISM: post-metal through math rock. Odd metres (7/8, 5/4, 11/8, 13/8), groups accented, clean figures between.
    {100, 160, {0, 0, 0, 0, 0.05f, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.45f, 0.20f, 0.10f, 0.10f, 0.10f, 0, 0, 0},
     {0, 0.10f, 0, 0, 0, 0.15f, 0, 0.10f, 0, 0, 0, 0, 0, 0.50f, 0.15f, 0, 0},
     {0.30f, 0.20f, 0, 0.15f, 0.10f, 0, 0.10f, 0.05f, 0.05f, 0.05f},
     {0.30f, 0.25f, 0.25f, 0.10f, 0.10f}, {0.50f, 0.15f, 0.10f, 0, 0.15f, 0, 0.10f, 0, 0, 0, 0},
     4, 6, 1, 0.05f, 0.25f, 0.20f, 0.30f, 0.90f, 0.60f},
    // FRACTURE: post-metal, polymetric. Riffs of five, seven or nine cycling over the bar, the kick with them, a bell's
    // polyrhythm over the backbeat.
    {95, 150, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.20f, 0.50f, 0.10f, 0.10f, 0.10f, 0, 0, 0},
     {0, 0, 0, 0, 0, 0.05f, 0, 0.10f, 0, 0, 0.10f, 0, 0, 0.55f, 0.20f, 0, 0},
     {0.45f, 0.15f, 0, 0, 0, 0.05f, 0.12f, 0.05f, 0.10f, 0.08f},
     {0.45f, 0.20f, 0.15f, 0, 0.20f}, {0.50f, 0.10f, 0, 0, 0.20f, 0, 0, 0, 0.10f, 0.10f, 0},
     3, 5, 1, 0, 0.30f, 0.15f, 0.20f, 0.92f, 0.30f},
    // (build 155) Post-punk, after the research (docs/ARSONIST.md): the bass carries the tune; the guitars sparse (a
    // single-note line, chords struck and left ringing, a short chiming figure, the scratch), never arpeggios that
    // follow the chords; the synths now and then (a pad, a one-finger melody, cold wave's one sequence); straight 4/4.
    // GREY: post-punk. The hats driving, the bass up high carrying the tune, a guitar line above, chords left ringing.
    {120, 160, {0, 0, 0, 0, 0, 0.08f, 0, 0, 0, 0.05f, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.55f, 0.20f, 0.12f},
     {0, 0, 0, 0.05f, 0, 0, 0.05f, 0, 0, 0, 0, 0, 0, 0, 0, 0.15f, 0.10f, 0.35f, 0.30f},
     {0.20f, 0.40f, 0.10f, 0.05f, 0.10f, 0.05f, 0, 0, 0.10f, 0},
     {0.45f, 0.30f, 0, 0.15f, 0.10f}, {0.40f, 0.25f, 0, 0, 0.10f, 0, 0, 0, 0, 0, 0, 0.25f},
     2, 4, 2, 0, 0.10f, 0.30f, 0.05f, 0.85f},
    // CRYPT: post-punk, gothic. The floor toms for the snare, minor and diminished, chords ringing in the flanger.
    {110, 150, {0, 0, 0, 0, 0, 0.12f, 0, 0, 0, 0.05f, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.25f, 0.48f, 0.10f},
     {0, 0, 0, 0.10f, 0, 0, 0.05f, 0.05f, 0, 0, 0, 0, 0, 0, 0, 0.15f, 0.05f, 0.30f, 0.30f},
     {0.15f, 0.35f, 0.05f, 0, 0.05f, 0.10f, 0.10f, 0.10f, 0.10f, 0},
     {0.40f, 0.30f, 0, 0.10f, 0.20f}, {0.35f, 0.30f, 0, 0, 0.15f, 0, 0, 0, 0, 0, 0, 0.20f},
     2, 4, 2, 0, 0.20f, 0.35f, 0.05f, 0.80f},
    // STATIC: cold wave and dark wave. The drum machine, one synth sequence for the bass, pads; a guitar line above.
    {110, 140, {0, 0, 0, 0, 0, 0.05f, 0, 0, 0, 0.05f, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.20f, 0.10f, 0.60f},
     {0, 0, 0, 0.15f, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.15f, 0, 0.35f, 0.35f},
     {0.10f, 0.45f, 0.10f, 0.10f, 0.10f, 0.10f, 0, 0, 0.05f, 0},
     {0.60f, 0.25f, 0, 0.15f, 0}, {0.15f, 0.30f, 0, 0, 0.10f, 0, 0, 0, 0.05f, 0, 0.15f, 0.25f},
     2, 4, 2, 0, 0.05f, 0.30f, 0.02f, 0.97f},
    // SPLINTER: post-punk, angular. Scratched chords and silences, the bass in octaves or dub, a nervous drive.
    {125, 170, {0, 0, 0, 0.15f, 0, 0, 0, 0, 0, 0.05f, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.55f, 0.15f, 0.10f},
     {0, 0, 0, 0, 0, 0, 0.05f, 0.10f, 0.05f, 0, 0, 0, 0, 0, 0, 0.05f, 0.45f, 0.20f, 0.10f},
     {0.40f, 0.22f, 0.05f, 0, 0.05f, 0, 0.08f, 0.05f, 0.10f, 0.05f},
     {0.60f, 0.20f, 0, 0.10f, 0.10f}, {0.50f, 0.10f, 0, 0, 0.05f, 0.10f, 0, 0, 0, 0.05f, 0, 0.20f},
     3, 5, 1, 0, 0.18f, 0.10f, 0.05f, 0.90f},
};
// Each feel's tempo range (a part drawn in it, and the song's pace as it plays it).
const float FeelFactor[ArsFeels] = {1.0f, 0.95f, 0.8f, 0.75f, 0.85f, 1.0f, 0.38f, 0.7f, 0.7f, 0.5f, 0.5f, 0.3f, 0.95f, 0.7f, 0.85f, 0.65f, 0.8f, 0.65f,
                                   0.85f, 0.85f, 0.75f, 0.85f, 0.85f, 1.0f, 0.95f, 0.95f};
const int FeelLo[ArsFeels] = {170, 160, 130, 120, 140, 120, 50, 100, 100, 60, 65, 40, 140, 110, 110, 100, 125, 90, 80, 85, 50, 65, 70, 120, 105, 105};
const int FeelHi[ArsFeels] = {260, 240, 200, 190, 210, 230, 90, 170, 160, 120, 110, 65, 220, 150, 190, 135, 170, 140, 190, 180, 110, 130, 140, 175, 160, 145};
const uint8_t RhythmKind[19] = {ApTremoloChords, ApTremoloMelody, ApPedal, ApDrone, ApGallop, ApArpeggio, ApStrum, ApDissonant, ApSkankChords, ApSludgeRiff, ApChug, ApStaccato, ApOstinato,
                                ApMathRiff, ApWall, ApChime, ApScratch, ApLine, ApRinging};
bool postMetalFeel(int f) { return f == AfMath || f == AfPoly || f == AfCrest || f == AfTribal || f == AfBuild; }
bool postPunkFeel(int f) { return f == AfDrive || f == AfToms || f == AfCold; }
const int PunkGuitar[4] = {ApLine, ApRinging, ApChime, ApScratch};   // (post-punk's guitars, build 155)
// The genre of each style, and the scales a random KEY draws for each genre (core.hpp's numbers, weighted).
const int GenreOf[ArsonistStyles] = {AgBlack, AgBlack, AgBlack, AgBlack, AgBlack, AgSludge, AgBlack, AgBlack, AgDoom, AgIndustrial,
                                     AgIndustrial, AgIndustrial, AgKraut, AgKraut, AgDoom, AgPostMetal, AgPostMetal, AgPostMetal, AgPostMetal,
                                     AgPostPunk, AgPostPunk, AgPostPunk, AgPostPunk};
struct ScaleWeight { int scale; float w; };
const std::vector<ScaleWeight> GenreScales[ArsonistGenres] = {
    {{2, 0.30f}, {4, 0.22f}, {6, 0.16f}, {10, 0.08f}, {1, 0.06f}, {15, 0.06f}, {18, 0.06f}, {21, 0.06f}},                  // black metal
    {{2, 0.30f}, {4, 0.20f}, {6, 0.15f}, {5, 0.10f}, {12, 0.10f}, {1, 0.05f}, {18, 0.10f}},                                  // doom
    {{5, 0.30f}, {12, 0.25f}, {2, 0.15f}, {4, 0.15f}, {1, 0.15f}},                                                           // sludge
    {{4, 0.25f}, {2, 0.20f}, {10, 0.12f}, {27, 0.10f}, {5, 0.15f}, {18, 0.08f}, {12, 0.10f}},                              // industrial
    {{1, 0.25f}, {9, 0.20f}, {5, 0.15f}, {11, 0.10f}, {2, 0.10f}, {8, 0.08f}, {3, 0.07f}, {19, 0.05f}},                      // krautrock
    {{2, 0.30f}, {1, 0.15f}, {4, 0.15f}, {8, 0.10f}, {6, 0.05f}, {10, 0.05f}, {5, 0.05f}, {3, 0.05f}, {27, 0.05f}, {7, 0.05f}},   // post-metal
    {{2, 0.42f}, {1, 0.28f}, {4, 0.12f}, {9, 0.05f}, {3, 0.05f}, {6, 0.08f}}};                                             // post-punk
// ANY (build 154): the style the generators draw in now (a member's, a part's), set for a call by StyleAs; -1: the
// session's. (The generators run on the UI thread alone.)
int gStyle = -1;
struct StyleAs {
  int was;
  explicit StyleAs(int style) : was(gStyle) { if (style >= 0) gStyle = std::clamp(style, 0, ArsonistStyles - 1); }
  ~StyleAs() { gStyle = was; }
};
int styleOf(const ArsonistState &s) { return std::clamp(gStyle >= 0 ? gStyle : s.style, 0, ArsonistStyles - 1); }
const StyleSpec &spec(const ArsonistState &s) { return Spec[styleOf(s)]; }
int genreOf(const ArsonistState &s) { return GenreOf[styleOf(s)]; }
// The style a part's skeleton is drawn in (ANY: its own).
// The member's style: its own (ANY, or chosen for it), -1 the session's.
int memberStyle(const ArsonistState &s, int track) { const ArsTrack &t = s.track[size_t(track)]; return s.any || t.own ? t.style : -1; }
int riffStyle(const ArsonistState &s, const ArsRiff &rf) { return s.any && rf.style >= 0 ? rf.style : -1; }
const uint8_t LeadKind[5] = {ApTacet, ApLeadMelody, ApLeadHarmony, ApLeadOctave, ApLeadBends};
const uint8_t SynthKind[12] = {ApTacet, ApPad, ApArp, ApMelody, ApSynthDrone, ApStabs, ApTwirl, ApAcid, ApPulse, ApNoise, ApSequence, ApOneFinger};

int pc(int n) { return ((n % 12) + 12) % 12; }
// The nearest pitch in the key (below first on a tie): a note the genre's habit would take outside it.
int snapToKey(int root, int scale, int pitch) {
  for (int d = 0; d < 7; ++d) { if (arsInScale(root, scale, pitch - d)) return pitch - d; if (arsInScale(root, scale, pitch + d)) return pitch + d; }
  return pitch;
}
constexpr int ScMinor = 2, ScPhrygian = 4, ScHarmonic = 6, ScLocrian = 10;   // (core.hpp's numbers)

// ------------------------------------------------------------------------------------------------ fingering
// A voicing's intervals from the root, low to high, per quality.
struct Voicing { int n; int iv[6]; };
const Voicing QualityVoicing[ArsChordQualities][3] = {
    {{3, {0, 7, 12}}, {2, {0, 7}}, {3, {0, 7, 12}}},                     // POWER
    {{4, {0, 7, 12, 15}}, {5, {0, 7, 12, 15, 19}}, {3, {0, 7, 15}}},       // MINOR
    {{4, {0, 7, 12, 16}}, {5, {0, 7, 12, 16, 19}}, {3, {0, 7, 16}}},       // MAJOR
    {{4, {0, 7, 14, 15}}, {3, {0, 7, 14}}, {4, {0, 7, 15, 26}}},           // ADD9 (minor add 9)
    {{3, {0, 7, 14}}, {4, {0, 7, 12, 14}}, {3, {0, 5, 7}}},                // SUS2
    {{3, {0, 7, 8}}, {3, {0, 8, 12}}, {4, {0, 7, 8, 15}}},                 // FLAT 6
    {{3, {0, 7, 13}}, {3, {0, 1, 7}}, {3, {0, 7, 13}}},                    // FLAT 9
    {{4, {0, 6, 12, 15}}, {3, {0, 3, 6}}, {3, {0, 6, 15}}},                // DIM
    {{2, {0, 12}}, {3, {0, 12, 24}}, {2, {0, 12}}},                        // OCTAVE
    {{3, {0, 6, 12}}, {2, {0, 6}}, {3, {0, 6, 13}}},                       // TRITONE
};
struct Fret { int8_t string, fret; uint8_t pitch; };
struct Shape { int n = 0; Fret f[6]; int rootFret = 0; };
// The voicing fingered with its root on string `rs`: each interval on the next string up whose fret is within reach
// of the root's (or open). False: no hand can play it there.
bool finger(int root, const Voicing &v, int rs, Shape &out) {
  int rf = root - ArsGuitarOpen[rs];
  if (rf < 0 || rf > 15) return false;
  out = Shape{};out.rootFret = rf;
  out.f[out.n++] = Fret{int8_t(rs), int8_t(rf), uint8_t(root)};
  int s = rs + 1;
  for (int k = 1; k < v.n; ++k) {
    int p = root + v.iv[k];bool placed = false;
    for (; s < 6 && !placed; ++s) {
      int f = p - ArsGuitarOpen[s];
      if (f < 0 || f > ArsFrets) continue;
      if (f == 0 || (f >= rf - 1 && f <= rf + 4)) { out.f[out.n++] = Fret{int8_t(s), int8_t(f), uint8_t(p)}; placed = true; }
      else if (f < rf - 1) break;   // the note would be below the hand on every higher string too
    }
    if (!placed) return out.n >= 2 && k >= v.n - 1;
  }
  return true;
}
// The best shape for a chord: low strings first (black metal chords live on E and A), near the last shape's hand.
Shape shapeFor(int root, int quality, int variant, int nearFret, Rng &r) {
  const Voicing &v = QualityVoicing[std::clamp(quality, 0, ArsChordQualities - 1)][std::clamp(variant, 0, 2)];
  Shape best;int bestCost = 1 << 30;
  for (int oct = -12; oct <= 12; oct += 12)
    for (int rs = 0; rs < 3; ++rs) {
      Shape s;
      if (!finger(root + oct, v, rs, s)) continue;
      int cost = std::abs(s.rootFret - nearFret) * 3 + rs * 4 + (s.rootFret > 12 ? 20 : 0) + (s.n < v.n ? 12 : 0) + int(r.next() % 3);
      if (cost < bestCost) { bestCost = cost; best = s; }
    }
  if (best.n == 0) {   // nothing reachable: the root alone on the low strings
    int p = root;while (p < 40) p += 12;while (p > 52) p -= 12;
    best.n = 1;best.f[0] = Fret{0, int8_t(p - 40), uint8_t(p)};best.rootFret = p - 40;
  }
  return best;
}
// Open strings above the shape that belong to the key: left ringing over the chord (the drone of the genre).
void addDrone(Shape &s, int root, int scale) {
  for (int st = 5; st >= 3 && s.n < 6; --st) {
    bool used = false;for (int k = 0; k < s.n; ++k) used |= s.f[k].string >= st;
    if (used) return;
    if (arsInScale(root, scale, ArsGuitarOpen[st])) { s.f[s.n++] = Fret{int8_t(st), 0, uint8_t(ArsGuitarOpen[st])}; return; }
  }
}
// A single note's place on the neck: the string whose fret is nearest `nearFret` (within lo .. hi strings).
Fret place(int pitch, int lo, int hi, int nearFret) {
  Fret best{-1, 0, uint8_t(pitch)};int gap = 1 << 30;
  for (int s = lo; s <= hi; ++s) {
    int f = pitch - ArsGuitarOpen[s];
    if (f < 0 || f > ArsFrets) continue;
    int g = std::abs(f - nearFret) + (f == 0 ? 1 : 0);
    if (g < gap) { gap = g; best = Fret{int8_t(s), int8_t(f), uint8_t(pitch)}; }
  }
  if (best.string < 0) {   // out of the range asked: anywhere it fits
    for (int s = 0; s < 6; ++s) { int f = pitch - ArsGuitarOpen[s]; if (f >= 0 && f <= ArsFrets) return Fret{int8_t(s), int8_t(f), uint8_t(pitch)}; }
    return Fret{0, 0, 40};
  }
  return best;
}
Fret placeBass(int pitch) {
  while (pitch < ArsBassOpen[0]) pitch += 12;
  while (pitch > ArsBassOpen[4] + 12) pitch -= 12;
  for (int s = 1; s < 5; ++s) { int f = pitch - ArsBassOpen[s]; if (f >= 0 && f <= 7) return Fret{int8_t(s), int8_t(f), uint8_t(pitch)}; }
  for (int s = 0; s < 5; ++s) { int f = pitch - ArsBassOpen[s]; if (f >= 0 && f <= 19) return Fret{int8_t(s), int8_t(f), uint8_t(pitch)}; }
  return Fret{1, 0, 28};
}

// ------------------------------------------------------------------------------------------------ helpers
ArsNote note(float t, float len, const Fret &f, int vel, uint8_t artic = AaPick, uint8_t flags = 0, uint8_t strum = 0) {
  ArsNote n;n.start = t;n.length = len;n.note = f.pitch;n.vel = uint8_t(std::clamp(vel, 1, 127));n.string = f.string;n.fret = f.fret;
  n.artic = artic;n.flags = flags;n.strum = strum;return n;
}
ArsNote drum(float t, int piece, int vel) {
  ArsNote n;n.start = t;n.length = 1;n.note = uint8_t(piece);n.vel = uint8_t(std::clamp(vel, 1, 127));return n;
}
const ArsChord &chordAt(const ArsRiff &rf, float t) {
  for (auto &c : rf.chords) if (t >= c.start && t < c.start + c.length) return c;
  return rf.chords.back();
}
// The triad the key gives a root: minor or major third, perfect or diminished fifth.
void triad(int root, int scale, int quality, int out[3]) {
  // The third: the chord's own (major, minor, diminished, sus2), else the key's (power chords, flat sixes and nines).
  int t3 = quality == AcMajor ? 4 : quality == AcMinor || quality == AcAdd9 || quality == AcDim ? 3 : quality == AcSus2 ? 2
         : arsInScale(root, scale, root + 3) ? 3 : 4;
  out[0] = root;out[1] = root + t3;out[2] = root + (quality == AcDim || quality == AcTritone ? 6 : 7);
}
// The pick grid: sixteenths, or thirty-seconds when the tempo is slow enough for the hand.
float tremoloDiv(int tempo, Rng &r) { return tempo < 118 && r.chance(0.7f) ? 0.5f : tempo > 236 && r.chance(0.6f) ? 2.f : 1.f; }
int accent(float t, int bar) { int s = int(t);return s % 4 == 0 ? (s % std::max(1, bar) == 0 ? 14 : 8) : 0; }   // (bar: its sixteenths)
void sortPart(ArsPart &p) { std::stable_sort(p.notes.begin(), p.notes.end(), [](const ArsNote &a, const ArsNote &b) { return a.start < b.start; }); }

// ------------------------------------------------------------------------------------------------ the skeleton
void drawChords(ArsRiff &rf, const StyleSpec &sp, Rng &r);
void drawSkeleton(ArsRiff &rf, const StyleSpec &sp, int songRoot, int songScale, int songTempo, Rng &r, int forceFeel = -1) {
  rf.root = songRoot;
  rf.scale = songScale;
  rf.feel = forceFeel >= 0 ? forceFeel : r.weighted(sp.feel);
  rf.unit = 4;
  if (forceFeel < 0) {
    if (rf.feel == AfIntro && r.chance(0.5f)) rf.feel = AfHalf;
    rf.beats = (rf.feel == AfWaltz || r.chance(sp.waltz)) ? 3 : 4;
    if (rf.beats == 3 && rf.feel != AfWaltz && rf.feel != AfHalf && rf.feel != AfDoom && rf.feel != AfSludge && rf.feel != AfDirge && rf.feel != AfDrift && !postMetalFeel(rf.feel)) rf.feel = AfWaltz;
  } else   // the type chosen: in 3/4 only a waltz, now and then a slow one
    rf.beats = rf.feel == AfWaltz || ((rf.feel == AfHalf || rf.feel == AfDoom || rf.feel == AfIntro || rf.feel == AfSludge || rf.feel == AfDirge) && r.chance(sp.waltz)) ? 3 : 4;
  // Post-metal's metres: MATH always odd (7/8, 5/4, 11/8 ...); a crest, the toms or a build now and then (5/4, 7/4,
  // 6/4, 7/8); POLY mostly in 4/4 (its riff is what cycles).
  struct Metre { int beats, unit; float w; };
  if (rf.feel == AfMath) {
    static const Metre Odd[] = {{7, 2, 1.2f}, {5, 4, 1.0f}, {7, 4, 0.7f}, {11, 2, 0.6f}, {9, 2, 0.5f}, {13, 2, 0.4f}, {5, 2, 0.35f}, {15, 2, 0.2f}, {6, 4, 0.2f}};
    std::array<float, 9> w{};for (int k = 0; k < 9; ++k) w[size_t(k)] = Odd[k].w;
    const Metre &m = Odd[r.weighted(w)];rf.beats = m.beats;rf.unit = m.unit;
  } else if ((rf.feel == AfCrest || rf.feel == AfTribal || rf.feel == AfBuild) && r.chance(sp.odd)) {
    static const Metre Odd[] = {{5, 4, 1.0f}, {7, 4, 0.8f}, {6, 4, 0.5f}, {7, 2, rf.feel == AfCrest ? 0.f : 0.6f}, {3, 4, 0.4f}};
    std::array<float, 5> w{};for (int k = 0; k < 5; ++k) w[size_t(k)] = Odd[k].w;
    const Metre &m = Odd[r.weighted(w)];rf.beats = m.beats;rf.unit = m.unit;
  } else if (rf.feel == AfPoly) { const int k = r.weighted(std::array<float, 3>{{0.8f, 0.1f, 0.1f}}); rf.beats = k == 0 ? 4 : k == 1 ? 3 : 5; }
  else if (postMetalFeel(rf.feel) || postPunkFeel(rf.feel)) rf.beats = 4;
  static const int BarChoices[4] = {2, 4, 4, 8};
  rf.bars = BarChoices[r.range(0, 3)];
  if (&sp == &Spec[AsHunger] || &sp == &Spec[AsAshen]) rf.bars = r.chance(0.6f) ? 8 : 4;
  if (rf.feel == AfDirge || rf.feel == AfSwell || rf.feel == AfDrift || rf.feel == AfBuild) rf.bars = r.chance(0.5f) ? 4 : 8;   // (long: a dirge, a lift, a drift, a build)
  if (rf.feel == AfMath && rf.bar() >= 22) rf.bars = r.chance(0.6f) ? 2 : 4;   // (a long odd bar: fewer of them)
  if (rf.feel == AfStomp || rf.feel == AfMachine || rf.feel == AfMotorik) rf.bars = r.chance(0.6f) ? 2 : 4;
  int tempo = songTempo;
  if (r.chance(sp.tempoChange)) tempo = int(tempo * (0.8f + 0.4f * r.uni()));
  if (rf.feel == AfDoom && songTempo > 120) tempo = int(songTempo * 0.5f);
  if (rf.feel == AfWaltz && songTempo > 190) tempo = int(songTempo * 0.75f);
  rf.tempo = std::clamp(tempo, FeelLo[rf.feel], FeelHi[rf.feel]);
  drawChords(rf, sp, r);
}
// The chords over the riff's bars, as the style moves and its feel has them.
void drawChords(ArsRiff &rf, const StyleSpec &sp, Rng &r) {
  // The chords: how many, then the root's walk. Moves in semitones, weighted for the genre: the step down, the
  // chromatic slide, the minor third, the flat sixth, the flat second; the tritone for the chaotic.
  static const int Moves[] = {0, -2, -1, 1, 3, -3, -4, 5, -5, 7, 6, 2, 4};
  std::array<float, 13> mw{{0.4f, 1.4f, 1.0f, 0.8f, 1.0f, 0.8f, 1.2f, 0.9f, 0.6f, 0.4f, 0.15f, 0.6f, 0.4f}};
  if (rf.scale == ScPhrygian || rf.scale == ScLocrian) mw[3] = 1.6f;
  if (rf.scale == ScLocrian) mw[10] = 0.9f;
  if (&sp == &Spec[AsFrost]) { mw[10] = 0.8f; mw[2] = 1.5f; }
  int steps = rf.steps();
  static const int CountChoices[6] = {2, 4, 4, 4, 8, 3};
  int count = CountChoices[r.range(0, 5)];
  if (rf.bars == 2 && count > 4) count = 4;
  if (rf.feel == AfDoom || rf.feel == AfHalf) count = std::min(count, 4);
  // Post-punk's harmony moves slowly: one chord, two or four, each held a bar or more (build 155).
  const bool punk = &sp >= &Spec[AsGrey] && &sp <= &Spec[AsSplinter];
  if (punk) { static const int PunkCounts[5] = {1, 2, 2, 4, 4}; count = std::min(PunkCounts[r.range(0, 4)], rf.bars); }
  count = std::max(1, std::min(count, steps / 4));
  rf.chords.clear();
  int root = rf.root;
  // Uneven harmonic rhythm now and then: a chord held three beats, the next one.
  bool uneven = count >= 2 && !punk && r.chance(0.25f);
  float each = float(steps) / float(count), t = 0;
  for (int k = 0; k < count; ++k) {
    ArsChord c;
    c.start = t;
    c.length = each;
    if (uneven && k % 2 == 0) c.length = each * 1.5f;
    if (uneven && k % 2 == 1) c.length = each * 0.5f;
    if (k == count - 1) c.length = float(steps) - t;
    t += c.length;
    if (k > 0) {
      int move = 0;bool found = false;
      for (int tries = 0; tries < 24 && !found; ++tries) {
        move = Moves[r.weighted(mw)];
        int cand = root + move;
        bool inKey = arsInScale(rf.root, rf.scale, cand);
        if (cand < 38 || cand > 57) continue;
        if (!inKey && !r.chance(sp.chromatic)) continue;
        if (k == count - 1 && count > 2 && cand == root) continue;
        found = true;
      }
      if (!found) move = 0;   // (a scale with few notes: the chord stays)
      root += move;
      while (root < 38) root += 12;
      while (root > 57) root -= 12;
    }
    c.root = uint8_t(root);
    int q = r.weighted(sp.quality);
    // The key decides a third the quality leaves open: a major chord on a major degree, now and then.
    bool majorDegree = arsInScale(rf.root, rf.scale, root + 4) && !arsInScale(rf.root, rf.scale, root + 3);
    if (q == AcMinor && majorDegree && r.chance(rf.scale == ScHarmonic ? 0.7f : 0.25f)) q = AcMajor;
    if (q == AcMajor && !majorDegree && r.chance(0.7f)) q = AcMinor;
    if (k == 0 && (q == AcTritone || q == AcDim)) q = AcMinor;
    c.quality = uint8_t(q);
    rf.chords.push_back(c);
  }
  // The machine's feels hold the tonic (one chord, now and then a second): the riff is in the rhythm.
  if ((rf.feel == AfMotorik || rf.feel == AfStomp || rf.feel == AfMachine || rf.feel == AfDrift) && rf.chords.size() > 2) {
    const int keep = r.chance(0.5f) ? 1 : 2;
    const float each = float(steps) / float(keep);
    rf.chords.resize(size_t(keep));
    for (int k = 0; k < keep; ++k) { rf.chords[size_t(k)].start = each * float(k); rf.chords[size_t(k)].length = each; }
    rf.chords[0].root = uint8_t(rf.root < 38 ? rf.root + 12 : rf.root);
    if (rf.chords[0].quality == AcTritone || rf.chords[0].quality == AcDim) rf.chords[0].quality = AcPower;
  }
}
// The industrial chug: which sixteenths of a bar the guitars and the kick strike together (the riff's own, so both
// draw it alike). MOTORIK: every eighth.
uint32_t chugPattern(const ArsRiff &rf) {
  const int n = std::min(16, rf.bar());
  uint32_t m = 0;
  if (rf.feel == AfMotorik) { for (int i = 0; i < n; i += 2) m |= 1u << i; return m; }
  Rng r(mix(rf.seed, 0xc409u));
  const int k = r.range(n / 3, n * 5 / 8), rot = r.range(0, n - 1);
  for (int i = 0; i < n; ++i) if ((i * k) % n < k) m |= 1u << ((i + rot) % n);
  m |= 1u;
  if (rf.feel == AfMachine) for (int i = 0; i + 1 < n; ++i) if ((m >> i & 1) && r.chance(0.35f)) m |= 1u << (i + 1);   // (doubled sixteenths)
  return m;
}

// The k of n steps spread evenly (a Euclidean rhythm), turned by rot.
uint32_t euclid(int k, int n, int rot) {
  uint32_t m = 0;
  for (int i = 0; i < n; ++i) if ((i * k) % n < k) m |= 1u << ((i + rot) % n);
  return m;
}
// A length split into groups of two and three (of `u` sixteenths: eighths, or sixteenths), the threes placed by the
// seed: seven eighths are 2+2+3, 3+2+2 or 2+3+2. (In sixteenths, from the start of the length.)
std::vector<int> split(int total, int u, Rng &r) {
  std::vector<int> g;int left = total / std::max(1, u);
  while (left > 0) {
    int k = left <= 3 ? left : left == 4 ? 2 : r.chance(0.45f) ? 3 : 2;
    if (left - k == 1) k = 3;   // (never a group of one)
    g.push_back(k * u);left -= k;
  }
  if (int(g.size()) > 1) std::rotate(g.begin(), g.begin() + r.range(0, int(g.size()) - 1), g.end());
  int sum = 0;for (int v : g) sum += v;
  if (sum < total) g.back() += total - sum;
  return g;
}
// The bar's groups (the riff's own): 4/4 and 3/4 in quarters, the odd metres in twos and threes (of quarters for
// 5/4 and 7/4, of eighths for 7/8, 11/8 ...).
std::vector<int> barGroups(const ArsRiff &rf) {
  const int bar = rf.bar();
  if (rf.unit == 4 && (rf.beats == 4 || rf.beats == 3)) return std::vector<int>(size_t(rf.beats), 4);
  Rng r(mix(rf.seed, 0x6a0bu));
  return split(bar, rf.unit == 4 ? 4 : 2, r);
}
// Post-metal's cell (the riff's own, so the guitars, the bass and the drums draw it alike): its length, its groups'
// starts (accents) and its hits. MATH and the odd bars: the bar in its groups. POLY: a figure of five, seven or nine
// sixteenths, or six, ten, twelve or fourteen (eighths), cycling over the bar from the part's start (a polymetre).
struct Cell { int len = 16; uint32_t hit = 0, accent = 0; };
Cell mathCell(const ArsRiff &rf) {
  Rng r(mix(rf.seed, 0x3a7cu));
  Cell c;
  std::vector<int> groups;
  if (rf.feel == AfPoly) {
    static const int L[8] = {5, 7, 9, 6, 10, 14, 12, 18};
    c.len = L[r.range(0, 7)];
    for (int k = 0; k < 8 && (c.len == rf.bar() || (rf.bar() % c.len == 0 && c.len != 6)); ++k) c.len = L[r.range(0, 7)];
    groups = split(c.len, c.len % 2 ? 1 : 2, r);
  } else { c.len = rf.bar(); groups = barGroups(rf); }
  c.len = std::clamp(c.len, 2, 32);
  int at = 0;
  for (int g : groups) {
    if (at >= c.len) break;
    c.accent |= 1u << at;c.hit |= 1u << at;
    for (int j = 1; j < g && at + j < c.len; ++j) {
      const bool on = g <= 3 && c.len % 2 ? r.chance(0.5f) : j % 2 == 0 ? r.chance(0.65f) : r.chance(0.12f);
      if (on) c.hit |= 1u << (at + j);
    }
    at += g;
  }
  return c;
}
size_t chordIndex(const ArsRiff &rf, float t) {
  for (size_t k = 0; k < rf.chords.size(); ++k) if (t >= rf.chords[k].start && t < rf.chords[k].start + rf.chords[k].length) return k;
  return rf.chords.empty() ? 0 : rf.chords.size() - 1;
}
// `n` steps of the key from `pitch` (down when n < 0).
int scaleStep(int root, int scale, int pitch, int n) {
  const int dir = n < 0 ? -1 : 1;
  for (int k = 0; k < std::abs(n); ++k) { pitch += dir; for (int g = 0; g < 3 && !arsInScale(root, scale, pitch); ++g) pitch += dir; }
  return pitch;
}
int lowRoot(int root) { while (root > 45) root -= 12; while (root < 40) root += 12; return root; }

// ------------------------------------------------------------------------------------------------ guitars
// The shape a part plays over each chord (one per chord, the hand moving as little as it can).
std::vector<Shape> shapes(const ArsRiff &rf, const StyleSpec &sp, Rng &r, bool drones, int variantBias = -1) {
  std::vector<Shape> out;int near = 5;
  int variant = variantBias >= 0 ? variantBias : r.range(0, 2);
  bool drone = drones && r.chance(sp.drone);
  for (auto &c : rf.chords) {
    Shape s = shapeFor(c.root, c.quality, r.chance(0.8f) ? variant : r.range(0, 2), near, r);
    if (drone) addDrone(s, rf.root, rf.scale);
    near = s.rootFret;out.push_back(s);
  }
  return out;
}
// A melody over the chords: a note per `per` sixteenths, chord tones on the chord's first, steps between; within
// [lo, hi] (MIDI). The line the genre hums: slow, falling more than rising.
std::vector<std::pair<float, int>> melody(const ArsRiff &rf, Rng &r, int lo, int hi, float per) {
  std::vector<std::pair<float, int>> out;
  int prev = -1;
  for (auto &c : rf.chords) {
    int tri[3];triad(c.root, rf.scale, c.quality, tri);
    for (float t = c.start; t < c.start + c.length - 0.01f; t += per) {
      int target;
      if (t == c.start || prev < 0 || r.chance(0.35f)) {
        int pick = tri[r.weighted(std::array<float, 3>{{0.4f, 0.35f, 0.25f}})];
        target = pick;
        while (target < lo) target += 12;
        while (target > hi) target -= 12;
        if (prev >= 0 && std::abs(target - prev) > 7) target += target > prev ? -12 : 12;
        if (target < lo) target += 12;
        if (target > hi) target -= 12;
      } else {
        int dir = r.chance(0.6f) ? -1 : 1;
        target = prev + dir;
        for (int k = 0; k < 3 && !arsInScale(rf.root, rf.scale, target); ++k) target += dir;
        if (target < lo || target > hi) target = prev - dir * 2;
      }
      out.push_back({t, target});prev = target;
    }
  }
  return out;
}
void strike(ArsPart &p, float t, float len, const Shape &s, int vel, uint8_t artic, uint8_t flags, int maxStrings = 6) {
  int n = std::min(s.n, maxStrings);
  for (int k = 0; k < n; ++k) p.notes.push_back(note(t, len, s.f[k], vel - k * 2, artic, flags, uint8_t(k)));
}
void rhythmPart(const ArsRiff &rf, const StyleSpec &sp, int kind, Rng &r, ArsPart &p, float mute) {
  p.notes.clear();p.kind = uint8_t(kind);
  const int barN = rf.bar();
  float div = tremoloDiv(rf.tempo, r);
  switch (kind) {
    case ApTremoloChords: case ApDrone: case ApDissonant: {
      std::vector<Shape> sh;
      if (kind == ApDissonant) {
        for (auto &c : rf.chords) { int q = r.weighted(std::array<float, 4>{{1, 1, 1, 0.6f}}); static const int DQ[4] = {AcFlat9, AcTritone, AcFlat6, AcDim};
          sh.push_back(shapeFor(c.root, DQ[q], r.range(0, 2), sh.empty() ? 5 : sh.back().rootFret, r)); }
      } else sh = shapes(rf, sp, r, true, kind == ApDrone ? 1 : -1);
      int strings = kind == ApDrone ? 6 : r.chance(0.55f) ? 3 : 4;
      bool upDown = true;
      for (size_t k = 0; k < rf.chords.size(); ++k) {
        const auto &c = rf.chords[k];
        Shape s = sh[k];
        if (kind == ApDrone) {   // the low root left ringing, the top strings moving above it
          Shape top;top.n = 0;
          for (int i = 0; i < s.n; ++i) if (s.f[i].string >= 2) top.f[top.n++] = s.f[i];
          if (top.n == 0) top = s;
          p.notes.push_back(note(c.start, c.length, s.f[0], 96, AaPick, AfRing));
          s = top;
        }
        int i = 0;
        for (float t = c.start; t < c.start + c.length - 0.01f; t += div, ++i)
          strike(p, t, div, s, 92 + accent(t, barN) + r.range(-6, 6), AaPick, uint8_t(upDown && (i & 1) ? AfUp : 0), strings);
      }
      break;
    }
    case ApTremoloMelody: {
      int lo = r.chance(0.5f) ? 50 : 55, hi = lo + 14;
      float per = rf.chords.size() >= 4 ? 4.f * float(r.range(1, 2)) : 4.f * float(r.range(1, 4));
      auto line = melody(rf, r, lo, hi, std::min(per, rf.chords.front().length));
      bool dyad = r.chance(0.4f);int near = 5;
      for (size_t k = 0; k < line.size(); ++k) {
        float t0 = line[k].first, t1 = k + 1 < line.size() ? line[k + 1].first : float(rf.steps());
        Fret f = place(line[k].second, 1, 4, near);near = f.fret;
        Fret f5 = place(line[k].second + 7, f.string + 1, 5, f.fret);
        int i = 0;
        for (float t = t0; t < t1 - 0.01f; t += div, ++i) {
          uint8_t fl = (i & 1) ? AfUp : 0;
          p.notes.push_back(note(t, div, f, 90 + accent(t, barN) + r.range(-6, 6), AaPick, fl, 0));
          if (dyad && f5.string > f.string) p.notes.push_back(note(t, div, f5, 84, AaPick, fl, 1));
        }
      }
      break;
    }
    case ApPedal: {
      // A pedal on the low string (the chord's root), the melody above it, alternating pick by pick.
      auto line = melody(rf, r, 52, 67, 2.f);
      int near = 7;size_t m = 0;
      for (int i = 0; float(i) * div < float(rf.steps()) - 0.01f; ++i) {
        float t = float(i) * div;
        const ArsChord &c = chordAt(rf, t);
        int ped = c.root;while (ped > 47) ped -= 12;while (ped < 40) ped += 12;
        if (i % 2 == 0) p.notes.push_back(note(t, div, place(ped, 0, 1, 2), 94 + accent(t, barN), AaPick, 0));
        else {
          while (m + 1 < line.size() && line[m + 1].first <= t) ++m;
          Fret f = place(line[m].second, 2, 5, near);near = f.fret;
          p.notes.push_back(note(t, div, f, 88, AaPick, AfUp));
        }
      }
      break;
    }
    case ApGallop: case ApSkankChords: {
      auto sh = shapes(rf, sp, r, false, 0);
      bool gallop = kind == ApGallop;
      static const int Gallop[8] = {1, 0, 1, 1, 1, 0, 1, 1};   // 8th, two 16ths
      bool chug = gallop && r.chance(0.35f);
      for (size_t k = 0; k < rf.chords.size(); ++k) {
        const auto &c = rf.chords[k];
        for (float t = c.start; t < c.start + c.length - 0.01f; t += 1.f) {
          int s = int(t) % barN;
          if (gallop) {
            if (!chug && !Gallop[s % 8]) continue;
            bool stab = (s == 0 || (s == 8 && r.chance(0.3f))) && t == std::floor(t);
            if (stab) strike(p, t, 2, sh[k], 108, AaPick, AfAccent, 3);
            else p.notes.push_back(note(t, 0.9f, sh[k].f[0], 96 + r.range(-6, 4), AaPalm, uint8_t(s & 1 ? AfUp : 0)));
          } else {
            if (s % 2) continue;   // skank: eighths, down-picked
            bool muted = s % 4 == 2 && r.chance(mute * 0.6f);
            strike(p, t, 1.8f, sh[k], 100 + accent(t, barN), muted ? AaPalm : AaPick, 0, 3);
          }
        }
      }
      break;
    }
    case ApArpeggio: {
      // The picking hand's pattern (one per part, kept over every chord): up and down, up, down, broken, the pinch
      // of the bass and the top, the thumb alternating, a motif of its own; on a rhythm of its own (eighths,
      // sixteenths, dotted eighths across the bar, a 3-3-2, a gallop's 2-1-1, a cell with rests).
      auto sh = shapes(rf, sp, r, true, r.range(0, 2) == 0 ? -1 : 1);
      const int pattern = r.range(0, 7);
      static const float Rhythms[8][4] = {{2, 0, 0, 0}, {1, 0, 0, 0}, {3, 0, 0, 0}, {3, 3, 2, 0}, {2, 1, 1, 0}, {1, 1, 2, 0}, {4, 2, 2, 0}, {2, 2, 1, 3}};
      int rh = rf.tempo > 140 ? (r.chance(0.6f) ? 0 : r.chance(0.5f) ? 6 : 3) : r.range(0, 7);
      int rlen = 0;while (rlen < 4 && Rhythms[rh][rlen] > 0) ++rlen;
      int motif[8];for (int &m : motif) m = r.range(0, 5);motif[0] = 0;
      const bool letRing = r.chance(0.75f);
      for (size_t k = 0; k < rf.chords.size(); ++k) {
        const auto &c = rf.chords[k];const Shape &s = sh[k];
        const int n = std::max(1, s.n);
        int i = 0;
        for (float t = c.start; t < c.start + c.length - 0.01f; t += Rhythms[rh][i % rlen], ++i) {
          int idx = 0;
          switch (pattern) {
            case 0: { const int cycle = std::max(1, 2 * n - 2), j = i % cycle; idx = j < n ? j : cycle - j; break; }
            case 1: idx = i % n; break;
            case 2: idx = n - 1 - i % n; break;
            case 3: { static const int B[4] = {0, 2, 1, 3}; idx = B[i % 4] % n; break; }
            case 4: idx = i % 2 == 0 ? 0 : n - 1 - (i / 2) % std::min(2, n); break;
            case 5: { static const int T[8] = {0, 3, 1, 4, 0, 3, 2, 5}; idx = T[i % 8] % n; break; }
            case 6: { static const int G[6] = {0, 2, 4, 1, 3, 5}; idx = G[i % 6] % n; break; }
            default: idx = motif[i % 8] % n; break;
          }
          const float ring = letRing ? c.start + c.length - t : Rhythms[rh][i % rlen];
          p.notes.push_back(note(t, ring, s.f[idx], 88 + (i == 0 ? 10 : 0) + r.range(-5, 5), AaPick, letRing ? AfRing : 0));
        }
      }
      break;
    }
    case ApStrum: {
      // The strumming hand's rhythm (one per part): the chord left ringing, twice, the 3-3-2, dotted quarters, the
      // charleston, quarters, a push before the bar; now and then a muted scratch between.
      auto sh = shapes(rf, sp, r, true, 1);
      static const float Rhythms[8][4] = {{0, 0, 0, 0}, {8, 0, 0, 0}, {6, 6, 4, 0}, {6, 10, 0, 0}, {4, 0, 0, 0}, {12, 4, 0, 0}, {6, 6, 2, 2}, {4, 4, 6, 2}};
      const int rh = r.chance(0.3f) ? 0 : r.range(1, 7);
      int rlen = 0;while (rlen < 4 && Rhythms[rh][rlen] > 0) ++rlen;
      const bool scratch = rh >= 2 && r.chance(0.3f);
      for (size_t k = 0; k < rf.chords.size(); ++k) {
        const auto &c = rf.chords[k];
        if (rh == 0) {
          const float hit = c.length >= 16 && r.chance(0.5f) ? c.length / 2 : c.length;
          for (float t = c.start; t < c.start + c.length - 0.01f; t += hit) strike(p, t, hit, sh[k], 104 + r.range(-4, 6), AaPick, AfRing);
          continue;
        }
        int i = 0;
        for (float t = c.start; t < c.start + c.length - 0.01f; t += Rhythms[rh][i % rlen], ++i) {
          const float len = std::min(Rhythms[rh][i % rlen], c.start + c.length - t);
          strike(p, t, len, sh[k], (i == 0 ? 106 : 94) + r.range(-4, 6), AaPick, uint8_t(AfRing | (i % 2 ? AfUp : 0)));
          if (scratch && len >= 4) strike(p, t + len - 1, 1, sh[k], 70, AaPalm, AfUp, 3);
        }
      }
      break;
    }
    case ApChug: {
      // Industrial: the low string palm-muted on the chug's sixteenths (the kick strikes with it), a power chord on
      // the bar's one, rests between (the gate shuts them dead).
      const uint32_t m = chugPattern(rf);
      const int n = std::min(16, barN);
      auto sh = shapes(rf, sp, r, false, 0);
      for (size_t k = 0; k < rf.chords.size(); ++k) {
        const auto &c = rf.chords[k];
        int low = c.root;while (low > 45) low -= 12;while (low < 40) low += 12;
        const Fret f = place(low, 0, 0, 0);
        for (float t = c.start; t < c.start + c.length - 0.01f; t += 1.f) {
          const int st = int(t) % barN;
          if (st >= n || !(m >> st & 1)) continue;
          if (st == 0 && r.chance(0.6f)) strike(p, t, 1.6f, sh[k], 112, AaPick, AfAccent, 3);
          else p.notes.push_back(note(t, rf.feel == AfMotorik ? 1.6f : 0.7f, f, 104 + (st % 4 == 0 ? 8 : 0) + r.range(-4, 4), rf.feel == AfMotorik && r.chance(0.5f) ? AaPick : AaPalm, uint8_t(st & 1 ? AfUp : 0)));
        }
      }
      break;
    }
    case ApSludgeRiff: {
      // Sludge: beat by beat on the low strings, swung: a power chord left ringing, a palm-muted chug, a blues lick
      // with a bend, or space.
      static const int Blues[6] = {0, 3, 5, 6, 7, 10};
      auto sh = shapes(rf, sp, r, false, 0);
      const float swing = 0.33f * r.uni();
      auto sw = [&](float t) { return std::fmod(t, 4.f) == 2.f ? t + swing : t; };
      int near = 3;
      for (size_t k = 0; k < rf.chords.size(); ++k) {
        const auto &c = rf.chords[k];
        int low = c.root;while (low > 47) low -= 12;while (low < 40) low += 12;
        for (float t = c.start; t < c.start + c.length - 0.01f; t += 4.f) {
          const float left = c.start + c.length - t;
          const int cell = t == c.start ? (r.chance(0.5f) ? 0 : 1) : r.weighted(std::array<float, 4>{{0.15f, 0.35f, 0.35f, 0.15f}});
          if (cell == 0) {   // the chord, ringing (a beat or two)
            const float len = left >= 8 && r.chance(0.5f) ? 8.f : 4.f;
            strike(p, t, len, sh[k], 112 + r.range(-4, 4), AaPick, AfRing, 3);
            if (len > 4) t += 4.f;
          } else if (cell == 1) {   // the chug: two eighths, palm-muted
            const Fret f = place(low, 0, 0, 0);
            p.notes.push_back(note(t, 1.6f, f, 108, AaPalm, 0));
            if (left > 2.5f) p.notes.push_back(note(sw(t + 2), 1.4f, f, 100, AaPalm, AfUp));
          } else if (cell == 2) {   // a lick: three notes of the blues scale, a bend now and then
            for (int i = 0; i < 3; ++i) {
              const float at = i == 0 ? t : i == 1 ? sw(t + 2) : t + 3;
              if (at >= c.start + c.length - 0.01f) break;
              const int pitch = snapToKey(rf.root, rf.scale, low + Blues[r.range(0, 5)] + (r.chance(0.2f) ? 12 : 0));
              const Fret f = place(pitch, 0, 2, near);near = f.fret;
              ArsNote x = note(at, i == 2 ? 1.f : 1.4f, f, 104 + r.range(-6, 6), AaPick, 0);
              if (i == 1 && r.chance(0.35f) && x.fret >= 2) { x.flags |= AfBend; x.bend = int8_t(r.chance(0.6f) ? 1 : 2); x.note = uint8_t(x.note - x.bend); x.fret = int8_t(x.fret - x.bend); }
              p.notes.push_back(x);
            }
          }
        }
      }
      break;
    }
    case ApStaccato: {
      // Industrial: the machine's guitar. Power chords chopped short on the chug's sixteenths, the same strength every
      // time, the mutes fixed per riff (a pattern, not a performance); the gate shuts the rests dead.
      const uint32_t m = chugPattern(rf);
      const int n = std::min(16, barN);
      Rng pr(mix(rf.seed, 0x57ac));   // (the riff's: a second guitar draws the same pattern)
      uint32_t palm = 0;for (int i = 0; i < n; ++i) if (i % 4 && pr.chance(0.5f)) palm |= 1u << i;
      const float len = pr.chance(0.5f) ? 0.45f : 0.8f;
      auto sh = shapes(rf, sp, r, false, 0);
      for (size_t k = 0; k < rf.chords.size(); ++k) {
        const auto &c = rf.chords[k];
        for (float t = c.start; t < c.start + c.length - 0.01f; t += 1.f) {
          const int st = int(t) % barN;
          if (st >= n || !(m >> st & 1)) continue;
          const bool mute = palm >> st & 1;
          strike(p, t, mute ? 0.5f : len, sh[k], st % 4 == 0 ? 114 : 106, mute ? AaPalm : AaPick, uint8_t(st % 4 == 0 ? AfAccent : 0), mute ? 2 : 3);
        }
      }
      break;
    }
    case ApMathRiff: {
      // Post-metal's riff in the cell (the bass and the drums lock to it): HEAVY, the groups struck as chords and the
      // hits between palm-muted on the low string; CLEAN, the chord's tones picked across the strings and left to
      // ring; ANGULAR, a dyad on each group (a fifth, an octave or a flat ninth) and dead notes between.
      const Cell cl = mathCell(rf);
      const int flavour = r.weighted(std::array<float, 3>{{0.45f, 0.3f, 0.25f}});
      auto sh = shapes(rf, sp, r, flavour == 1, flavour == 1 ? 1 : 0);
      static const int Dyad[3] = {7, 12, 13};
      const int dy = Dyad[r.weighted(std::array<float, 3>{{0.5f, 0.3f, 0.2f}})];
      int idx = 0, dir = 1;
      for (int i = 0; i < rf.steps(); ++i) {
        const int at = i % cl.len;
        if (!(cl.hit >> at & 1)) continue;
        const float t = float(i);
        const size_t k = chordIndex(rf, t);
        const ArsChord &c = rf.chords[k];
        const bool acc = cl.accent >> at & 1;
        int gap = 1;while (gap < cl.len && !(cl.hit >> ((at + gap) % cl.len) & 1)) ++gap;
        const float len = std::min(float(gap), float(rf.steps()) - t);
        const Fret low = place(lowRoot(c.root), 0, 0, 0);
        if (flavour == 0) {
          if (acc) strike(p, t, len * 0.9f, sh[k], 112 + r.range(-4, 4), AaPick, AfAccent, 3);
          else p.notes.push_back(note(t, std::min(len, 1.6f) * 0.8f, low, 100 + r.range(-5, 5), AaPalm, uint8_t(i & 1 ? AfUp : 0)));
        } else if (flavour == 1) {
          const Shape &shp = sh[k];const int n = std::max(1, shp.n);
          if (acc) { idx = 0; dir = 1; } else { idx += dir; if (idx >= n - 1 || idx <= 0) dir = -dir; idx = std::clamp(idx, 0, n - 1); }
          p.notes.push_back(note(t, len * 1.5f, shp.f[idx], (acc ? 100 : 86) + r.range(-5, 5), AaPick, AfRing));
        } else {
          if (acc) {
            const int top = snapToKey(rf.root, rf.scale, low.pitch + dy);
            p.notes.push_back(note(t, len * 0.8f, low, 112, AaPick, AfAccent, 0));
            p.notes.push_back(note(t, len * 0.8f, place(dy == 13 ? low.pitch + 13 : top, 1, 3, low.fret), 106, AaPick, AfAccent, 1));
          } else p.notes.push_back(note(t, 0.4f, low, 80 + r.range(-6, 6), AaDead, uint8_t(i & 1 ? AfUp : 0)));
        }
      }
      break;
    }
    case ApWall: {
      // Post-metal's wall: the chord struck on each group of the bar (long ones: a bar, a half, 3+3+2) and left to
      // ring through it, open and full; now and then the bar's last group a tremolo, a palm-muted pulse under the rest.
      auto sh = shapes(rf, sp, r, true, 1);
      std::vector<int> groups;
      if (rf.unit == 4 && rf.beats == 4) { static const std::vector<int> G[5] = {{16}, {8, 8}, {6, 6, 4}, {12, 4}, {6, 10}}; groups = G[r.range(0, 4)]; }
      else if (rf.unit == 4 && rf.beats == 3) groups = r.chance(0.5f) ? std::vector<int>{12} : std::vector<int>{8, 4};
      else groups = barGroups(rf);
      const bool tremEnd = groups.size() > 1 && r.chance(0.35f), pulse = r.chance(0.3f);
      for (int b = 0; b < rf.bars; ++b) {
        int at = 0;
        for (size_t gi = 0; gi < groups.size(); ++gi) {
          const int g = groups[gi];const float t = float(b * barN + at);
          const size_t k = chordIndex(rf, t);
          if (tremEnd && gi + 1 == groups.size()) {
            int i = 0;for (float u = 0; u < float(g) - 0.01f; u += div, ++i) strike(p, t + u, div, sh[k], 94 + r.range(-6, 6), AaPick, uint8_t(i & 1 ? AfUp : 0), 4);
          } else {
            strike(p, t, float(g), sh[k], 116 - (gi ? 8 : 0) + r.range(-3, 3), AaPick, AfRing, 6);
            if (pulse && g >= 6) { const Fret low = place(lowRoot(rf.chords[k].root), 0, 0, 0); for (int u = 2; u < g; u += 2) p.notes.push_back(note(t + float(u), 1.2f, low, 82, AaPalm, 0)); }
          }
          at += g;
        }
      }
      break;
    }
    case ApChime: {
      // Post-punk's chiming figure (A Forest, the Chameleons): a short motif, three to six notes on one held shape (the
      // chord's tones, a second or a fourth for colour), eighths with a rest or two in the bar, each note left ringing
      // into the next: the ear hears a shimmering chord, the chorus and the echo do the rest. Often the shape stays
      // where it is while the bass changes chord; now and then an open string rings under it.
      static const int Degrees[6] = {0, 1, 2, 3, 4, 7};   // (steps of the key above the chord's root)
      const int len = r.range(3, 6), slots = std::clamp(std::min(barN, 16) / 2, 2, 8);
      int motif[6];
      for (int i = 0; i < len; ++i) motif[i] = i == 0 ? (r.chance(0.6f) ? 0 : 4) : Degrees[r.weighted(std::array<float, 6>{{0.25f, 0.2f, 0.2f, 0.1f, 0.15f, 0.1f}})];
      int slotNote[8];int k = 0;
      const int rest1 = r.range(1, slots - 1), rest2 = r.chance(0.5f) ? r.range(1, slots - 1) : -1;
      for (int i = 0; i < slots; ++i) slotNote[i] = i == rest1 || i == rest2 ? -1 : motif[k++ % len];
      const bool stay = r.chance(0.6f), drone = r.chance(0.35f) && arsInScale(rf.root, rf.scale, ArsGuitarOpen[5]);
      int near = 9;
      for (const auto &c : rf.chords) {
        int base = stay ? rf.chords.front().root : c.root;while (base < 59) base += 12;while (base > 70) base -= 12;
        for (float t = c.start; t < c.start + c.length - 0.01f; t += 2.f) {
          const int st = int(t) % barN;
          if (st >= 16) continue;
          const int slot = st / 2 % slots;
          if (slotNote[slot] < 0) continue;
          const int pitch = scaleStep(rf.root, rf.scale, snapToKey(rf.root, rf.scale, base), slotNote[slot]);
          const Fret f = place(pitch, 2, 5, near);near = f.fret;
          p.notes.push_back(note(t, 6.f, f, 90 + (slot == 0 ? 8 : 0) + r.range(-5, 5), AaPick, uint8_t(AfRing | (slot & 1 ? AfUp : 0))));
          if (drone && st == 0 && f.string < 5) p.notes.push_back(note(t, float(std::min(barN, 16)), Fret{5, 0, uint8_t(ArsGuitarOpen[5])}, 66, AaPick, AfRing, 1));
        }
      }
      break;
    }
    case ApLine: {
      // Post-punk's single-note line (Seventeen Seconds, Faith): two to six notes a bar high on the neck, quarters and
      // eighths and a long one, a narrow range falling more than rising, starting from the octave, the fifth or the
      // third; a motif of one or two bars played over the whole riff (moved with the chords only now and then), a bar
      // in four left out now and then.
      const int mb = r.chance(0.5f) ? 2 : 1, span = std::min(barN, 16);
      struct Ev { int at, deg; };
      std::vector<Ev> ev[2];
      static const int Start[3] = {7, 4, 2};
      int d = Start[r.range(0, 2)];
      for (int m = 0; m < mb; ++m) {
        const int count = r.range(2, 6);
        uint32_t on = m == 0 ? 1u : 0u;   // (the motif starts on the one)
        for (int g = 0; g < 32 && __builtin_popcount(on) < count; ++g) { const int at = r.chance(0.6f) ? r.range(0, span / 4 - 1) * 4 : r.range(0, span / 2 - 1) * 2; on |= 1u << at; }
        for (int at = 0; at < span; ++at)
          if (on >> at & 1) {
            ev[m].push_back({at, d});
            d += r.chance(0.65f) ? -r.range(1, 2) : r.chance(0.6f) ? 1 : (r.chance(0.5f) ? 3 : -3);
            if (d < 0 || d > 8) d = Start[r.range(0, 2)];
          }
      }
      const bool follow = r.chance(0.3f), drop = r.chance(0.4f);
      int near = 9;
      for (int b = 0; b < rf.bars; ++b) {
        if (drop && rf.bars >= 4 && b % 4 == 3) continue;
        const auto &e = ev[b % mb];
        for (size_t i = 0; i < e.size(); ++i) {
          const float t = float(b * barN + e[i].at);
          int base = follow ? chordAt(rf, t).root : rf.chords.front().root;while (base < 62) base += 12;while (base > 73) base -= 12;
          const int pitch = scaleStep(rf.root, rf.scale, snapToKey(rf.root, rf.scale, base), e[i].deg);
          const float len = float(std::min((i + 1 < e.size() ? e[i + 1].at : span) - e[i].at, 8));
          const Fret f = place(pitch, 2, 5, near);near = f.fret;
          p.notes.push_back(note(t, len, f, 94 + (e[i].at == 0 ? 8 : 0) + r.range(-5, 5), AaPick, uint8_t(len >= 4 ? AfRing | AfVibrato : AfRing)));
        }
      }
      break;
    }
    case ApRinging: {
      // Chords struck once and left to ring, a bar or two (open voicings, a string ringing above them); now and then a
      // second strike on the and of three, or one on every bar's one.
      auto sh = shapes(rf, sp, r, true, 2);
      if (r.chance(0.6f)) for (auto &x : sh) addDrone(x, rf.root, rf.scale);
      const int pat = r.range(0, 2);
      for (size_t k = 0; k < rf.chords.size(); ++k) {
        const auto &c = rf.chords[k];
        const float every = pat == 0 ? float(2 * barN) : float(barN);
        for (float t = c.start; t < c.start + c.length - 0.01f; t += every) {
          const float end = std::min(t + every, c.start + c.length);
          strike(p, t, end - t, sh[k], 102 + r.range(-4, 6), AaPick, AfRing);
          if (pat == 2 && t + 10 < end - 0.01f) strike(p, t + 10, end - t - 10, sh[k], 88 + r.range(-4, 4), AaPick, uint8_t(AfRing | AfUp));
        }
      }
      break;
    }
    case ApScratch: {
      // Post-punk's angular guitar: a bar's pattern of short chord stabs (three strings, cut off), dead-note
      // scratches between and silences; the same each bar, the chords changing under it.
      auto sh = shapes(rf, sp, r, false, 2);
      const int n = std::min(16, barN);
      const uint32_t stabs = euclid(r.range(3, 5), n, r.range(1, n - 1));
      uint32_t scratch = 0;for (int i = 0; i < n; ++i) if (!(stabs >> i & 1) && r.chance(0.35f)) scratch |= 1u << i;
      const bool drop = r.chance(0.45f);   // (whole bars left out: a bar in four)
      for (int i = 0; i < rf.steps(); ++i) {
        const int st = i % barN;
        if (st >= n || (drop && rf.bars >= 4 && i / barN % 4 == 3)) continue;
        const float t = float(i);const size_t k = chordIndex(rf, t);
        if (stabs >> st & 1) strike(p, t, 0.45f, sh[k], 108 + r.range(-4, 4), AaPick, uint8_t(st & 1 ? AfUp : 0), 3);
        else if (scratch >> st & 1) strike(p, t, 0.25f, sh[k], 68 + r.range(-6, 6), AaDead, uint8_t(st & 1 ? AfUp : 0), 3);
      }
      break;
    }
    case ApOstinato: {
      // Krautrock: one bar of eighths on the middle strings, the chord's root, fifth, octave and the key's steps
      // between, played over and over (moved with each chord); a note now and then held into the next.
      const int n = std::max(1, barN / 2);
      int cell[8];
      static const int Pick[] = {0, 0, 7, 12, 7, 0, 12, 10, 3, 5, 2};
      for (int i = 0; i < n && i < 8; ++i) cell[i] = i == 0 ? 0 : Pick[r.range(0, 10)];
      const bool palm = r.chance(0.35f);
      int near = 5;
      for (const auto &c : rf.chords) {
        int base = c.root;while (base < 45) base += 12;while (base > 56) base -= 12;
        for (float t = c.start; t < c.start + c.length - 0.01f; t += 2.f) {
          const int i = (int(t) / 2) % n;
          const int pitch = snapToKey(rf.root, rf.scale, base + cell[std::min(i, 7)]);
          const Fret f = place(pitch, 1, 3, near);near = f.fret;
          p.notes.push_back(note(t, i % 4 == 3 ? 1.9f : 1.6f, f, 96 + (i % 2 ? 0 : 6), palm && i % 2 ? AaPalm : AaPick, uint8_t(i % 2 ? AfUp : 0)));
        }
      }
      break;
    }
    default: break;
  }
  sortPart(p);
}
// The lead: a second guitar above the rhythm, as the genre has it more often than solos.
void leadPart(const ArsRiff &rf, const ArsPart &rhythm, int kind, Rng &r, ArsPart &p) {
  p.notes.clear();p.kind = uint8_t(kind);
  float div = tremoloDiv(rf.tempo, r);
  auto tremolo = [&](const std::vector<std::pair<float, int>> &line, int lo) {
    int near = 9;
    for (size_t k = 0; k < line.size(); ++k) {
      float t0 = line[k].first, t1 = k + 1 < line.size() ? line[k + 1].first : float(rf.steps());
      Fret f = place(line[k].second, lo, 5, near);near = f.fret;
      int i = 0;
      for (float t = t0; t < t1 - 0.01f; t += div, ++i) p.notes.push_back(note(t, div, f, 92 + accent(t, rf.bar()) + r.range(-6, 6), AaPick, uint8_t(i & 1 ? AfUp : 0)));
    }
  };
  switch (kind) {
    case ApLeadMelody: tremolo(melody(rf, r, 62, 79, 4.f * float(r.range(1, 2))), 2); break;
    case ApLeadHarmony: case ApLeadOctave: {
      // The rhythm's top line (its highest note at each new pitch), a third above in the key, or an octave.
      std::vector<std::pair<float, int>> line;int last = -1;
      for (auto &n : rhythm.notes) {
        if (!line.empty() && line.back().first == n.start) { if (n.note > line.back().second) line.back().second = n.note; continue; }
        line.push_back({n.start, n.note});
      }
      std::vector<std::pair<float, int>> out;
      for (auto &x : line) {
        int v = x.second;
        if (kind == ApLeadOctave) v += 12;
        else { int up = v + 3;for (int k = 0; k < 2 && !arsInScale(rf.root, rf.scale, up); ++k) ++up;if (!arsInScale(rf.root, rf.scale, up)) up = v + 4;v = up; }
        while (v < 59) v += 12;while (v > 84) v -= 12;
        if (v != last) out.push_back({x.first, v});
        last = v;
      }
      if (out.empty()) out = melody(rf, r, 62, 79, 8);
      tremolo(out, 2);
      break;
    }
    case ApLeadBends: {
      auto line = melody(rf, r, 64, 81, 8.f * float(r.range(1, 2)));
      int near = 12;
      for (size_t k = 0; k < line.size(); ++k) {
        float t0 = line[k].first, t1 = k + 1 < line.size() ? line[k + 1].first : float(rf.steps());
        Fret f = place(line[k].second, 3, 5, near);near = f.fret;
        ArsNote n = note(t0, t1 - t0, f, 104, AaPick, AfVibrato);
        if (r.chance(0.4f)) { n.flags |= AfBend; n.bend = int8_t(r.chance(0.7f) ? 2 : 1); n.note = uint8_t(n.note - n.bend); n.fret = int8_t(n.fret - n.bend); }
        p.notes.push_back(n);
      }
      break;
    }
    default: break;
  }
  sortPart(p);
}
void bassPart(const ArsRiff &rf, const ArsPart *rhythm, Rng &r, ArsPart &p, int kind) {
  p.notes.clear();p.kind = uint8_t(kind);
  float per = rf.tempo > 190 && r.chance(0.5f) ? 1.f : 2.f;
  if (rf.feel == AfDoom || rf.feel == AfHalf) per = r.chance(0.5f) ? 4.f : 2.f;
  if (kind == ApBassFollow && rhythm && !rhythm->notes.empty()) {
    // The rhythm's lowest note on each beat division: the bass doubles the riff, as the genre's bassists do.
    for (float t = 0; t < float(rf.steps()) - 0.01f; t += per) {
      int low = 128;bool palm = false;
      for (auto &n : rhythm->notes) { if (n.start > t + per - 0.01f) break; if (n.start + n.length > t + 0.01f && n.start <= t + 0.01f) { if (n.note < low) low = n.note; palm |= n.artic == AaPalm; } }
      if (low == 128) continue;
      Fret f = placeBass(low - 12);
      p.notes.push_back(note(t, per, f, 98 + accent(t, rf.bar()), palm ? AaPalm : AaPick, 0));
    }
  } else if (kind == ApBassHigh) {
    // Post-punk's bass up high, carrying the tune (Peter Hook): the open root low on the one (on the three now and
    // then), between them a motif of eighths an octave up, from the octave, the fifth or the third falling by steps
    // and now and then a leap; one motif over the whole riff (moved with the chords now and then): the song's hook.
    const int bar = rf.bar(), n = std::clamp(std::min(bar, 16) / 2, 2, 8);
    static const int Start[3] = {7, 4, 2};
    int motif[8];int d = Start[r.range(0, 2)];
    const bool lowOne = r.chance(0.7f), lowThree = lowOne && r.chance(0.4f);
    for (int i = 0; i < n; ++i) {
      if ((i == 0 && lowOne) || (i == n / 2 && lowThree)) { motif[i] = -100; continue; }
      motif[i] = d;
      d += r.chance(0.7f) ? -r.range(1, 2) : r.chance(0.5f) ? 1 : (r.chance(0.5f) ? 3 : -3);
      if (d < 0 || d > 9) d = Start[r.range(0, 2)];
    }
    const int rest = r.chance(0.3f) ? r.range(1, n - 1) : -1;
    const bool follow = r.chance(0.4f);
    int near = 9;
    for (const auto &c : rf.chords) {
      int base = follow ? c.root : rf.chords.front().root;while (base > 50) base -= 12;while (base < 38) base += 12;
      for (float t = c.start; t < c.start + c.length - 0.01f; t += 2.f) {
        const int at = (int(t) % bar) / 2 % n;
        if (at == rest || int(t) % bar >= 16) continue;
        if (motif[at] == -100) { p.notes.push_back(note(t, 1.8f, placeBass(base - 12), 106 + r.range(-4, 4), AaPick, 0)); continue; }
        const int pitch = scaleStep(rf.root, rf.scale, snapToKey(rf.root, rf.scale, base), motif[at]);
        Fret f{-1, 0, uint8_t(pitch)};int gap = 99;
        for (int st = 4; st >= 1; --st) { const int fr = pitch - ArsBassOpen[st]; if (fr >= 0 && fr <= 17 && std::abs(fr - near) < gap) { gap = std::abs(fr - near); f = Fret{int8_t(st), int8_t(fr), uint8_t(pitch)}; } }
        if (f.string < 0) f = placeBass(pitch);
        near = f.fret;
        p.notes.push_back(note(t, 1.8f, f, 100 + r.range(-5, 4), AaPick, uint8_t(at & 1 ? AfUp : 0)));
      }
    }
  } else if (kind == ApBassDub) {
    // Dub (Jah Wobble): deep and sparse, a loop of a bar or two, long notes on the off-steps (the one often left
    // empty), the root, fifth, flat seventh, octave and third; the same loop over the riff, moved with the chords
    // now and then.
    static const int Hits[4][6] = {{0, 3, 6, 10, 11, 14}, {2, 3, 7, 10, 14, -1}, {0, 6, 7, 10, 13, -1}, {3, 6, 8, 11, 14, -1}};
    static const int Iv[5] = {0, 7, 10, 12, 3};
    const int bar = rf.bar(), mb = r.chance(0.5f) ? 2 : 1;
    int pat[2], iv[2][6];
    for (int m = 0; m < mb; ++m) { pat[m] = r.range(0, 3); for (int k = 0; k < 6; ++k) iv[m][k] = k == 0 ? 0 : Iv[r.weighted(std::array<float, 5>{{0.4f, 0.2f, 0.15f, 0.15f, 0.1f}})]; }
    const bool follow = r.chance(0.5f);
    for (int b = 0; b < rf.bars; ++b) {
      const int m = b % mb;
      for (int k = 0; k < 6 && Hits[pat[m]][k] >= 0; ++k) {
        const int st = Hits[pat[m]][k];
        if (st >= std::min(bar, 16)) continue;
        const int nx = k + 1 < 6 && Hits[pat[m]][k + 1] >= 0 ? Hits[pat[m]][k + 1] : std::min(bar, 16);
        const float t = float(b * bar + st);
        const int root = follow ? chordAt(rf, t).root : rf.chords.front().root;
        int pitch = root - 12 + iv[m][k];
        if (!arsInScale(rf.root, rf.scale, pitch)) pitch = snapToKey(rf.root, rf.scale, pitch);
        p.notes.push_back(note(t, float(std::min(nx - st, 4)) * 0.95f, placeBass(pitch), 98 + (st == 0 ? 6 : 0) + r.range(-6, 4), AaPick, 0));
      }
    }
  } else if (kind == ApBassOctaves) {
    // Driving eighths between the chord's root and its octave (a pattern of four, kept), as post-punk drives.
    static const int Pat[4][4] = {{0, 12, 0, 12}, {0, 0, 12, 0}, {0, 12, 12, 0}, {0, 0, 0, 12}};
    const int pat = r.range(0, 3);
    for (const auto &c : rf.chords)
      for (float t = c.start; t < c.start + c.length - 0.01f; t += 2.f) {
        const int i = (int(t) / 2) % 4;
        p.notes.push_back(note(t, 1.7f, placeBass(c.root - 12 + Pat[pat][i]), 102 + (i == 0 ? 8 : 0) + r.range(-5, 4), AaPick, uint8_t(i & 1 ? AfUp : 0)));
      }
  } else if (kind == ApBassMelody) {
    for (size_t k = 0; k < rf.chords.size(); ++k) {
      const auto &c = rf.chords[k];int next = rf.chords[(k + 1) % rf.chords.size()].root;
      int at = c.root - 12;
      for (float t = c.start; t < c.start + c.length - 0.01f; t += 4.f) {
        p.notes.push_back(note(t, 4, placeBass(at), 100, AaPick, 0));
        int dir = next > at + 12 ? 1 : -1;
        at += dir;while (!arsInScale(rf.root, rf.scale, at)) at += dir;
      }
    }
  } else {
    for (auto &c : rf.chords)
      for (float t = c.start; t < c.start + c.length - 0.01f; t += per)
        p.notes.push_back(note(t, per, placeBass(c.root - 12), 100 + accent(t, rf.bar()) + r.range(-6, 4), AaPick, uint8_t(int(t / per) & 1 ? AfUp : 0)));
  }
  sortPart(p);
}

// ------------------------------------------------------------------------------------------------ drums
// One bar of a feel, step by step (s: the sixteenth in the bar), into the part. The cymbal the bar rides on is
// chosen per riff.
void drumBar(ArsPart &p, int feel, float bar0, int n, int cymbal, bool crashOne, float tight, Rng &r, uint32_t chug = 0) {   // (n: the bar's sixteenths)
  auto hit = [&](int s, int piece, int vel) { p.notes.push_back(drum(bar0 + float(s), piece, vel + r.range(-5, 5))); };
  if (crashOne) hit(0, r.chance(0.8f) ? AdCrash : AdChina, 118);
  for (int s = 0; s < n; ++s) {
    bool beat = s % 4 == 0, eighth = s % 2 == 0;
    switch (feel) {
      case AfBlast:   // traditional: kick and snare alternating on sixteenths, the cymbal with the kick
        if (eighth) { hit(s, AdKick, 106); if (!(crashOne && s == 0)) hit(s, cymbal, beat ? 96 : 84); }
        else hit(s, AdSnare, 78 + (s % 4 == 2 ? 6 : 0));
        break;
      case AfHammer:   // all three together on eighths
        if (eighth) { hit(s, AdKick, 108); hit(s, AdSnare, 92); if (!(crashOne && s == 0)) hit(s, cymbal, 92); }
        break;
      case AfSkank:   // the polka: kick on the beat's eighth, snare off it, cymbal on every eighth
        if (eighth) { hit(s, s % 4 == 0 ? AdKick : AdSnare, s % 4 == 0 ? 108 : 96); if (!(crashOne && s == 0)) hit(s, cymbal, 88); }
        break;
      case AfPunk:   // a d-beat: K . S . K K S .  (eighths)
        { static const int K[16] = {1, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0}, S[16] = {0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0};
          int ss = s % 16;if (K[ss]) hit(s, AdKick, 108);if (S[ss]) hit(s, AdSnare, 104);
          if (eighth && !(crashOne && s == 0)) hit(s, cymbal == AdRide ? AdHatOpen : cymbal, 86); }
        break;
      case AfDoubleBass:   // sixteenths on the kicks, the backbeat on the snare, the cymbal on quarters or eighths
        hit(s, AdKick, 100 + (beat ? 8 : 0));
        if (s % 8 == 4) hit(s, AdSnare, 108);
        if ((cymbal == AdRide ? eighth : beat) && !(crashOne && s == 0)) hit(s, cymbal, 90);
        break;
      case AfGallop:
        if (s % 4 != 1) hit(s, AdKick, 102);
        if (s % 8 == 4) hit(s, AdSnare, 106);
        if (beat && !(crashOne && s == 0)) hit(s, cymbal, 92);
        break;
      case AfHalf:   // kick on one, snare on three, the cymbal on eighths
        if (s == 0 || (s == 10 && r.chance(0.5f)) || (s == 6 && r.chance(0.25f))) hit(s, AdKick, 108);
        if (s == n / 2) hit(s, AdSnare, 110);
        if (eighth && !(crashOne && s == 0)) hit(s, cymbal == AdCrash ? AdRide : cymbal, beat ? 92 : 78);
        break;
      case AfDoom:
        if (s == 0) hit(s, AdKick, 112);
        if (s == n / 2) hit(s, AdSnare, 112);
        if (beat && s && r.chance(0.8f)) hit(s, AdRide, 84);
        break;
      case AfWaltz:   // three beats: kick on one, snare on two and three, cymbal on the beats
        if (s == 0 || (s == 6 && r.chance(0.3f))) hit(s, AdKick, 108);
        if (s == 4 || s == 8) hit(s, AdSnare, 100);
        if (eighth && !(crashOne && s == 0)) hit(s, cymbal, beat ? 92 : 76);
        break;
      case AfIntro:   // swells: toms, the ride's bell
        if (beat && r.chance(0.5f)) hit(s, AdTom4, 88);
        if (s == 0 && r.chance(0.5f)) hit(s, AdBell, 80);
        break;
      case AfSludge:   // a swung half-time groove: kick on one and the and of two, snare on three, a washy ride
        if (s == 0 || s == 6 || (s == 11 && r.chance(0.5f)) || (s == n - 2 && r.chance(0.3f))) hit(s, AdKick, 110);
        if (s == n / 2) hit(s, AdSnare, 114);
        if (eighth && !(crashOne && s == 0)) hit(s, cymbal == AdHatClosed ? AdHatOpen : cymbal, beat ? 94 : 80);
        if (s == n - 4 && r.chance(0.3f)) { hit(s, AdTom3, 100); hit(s + 2, AdTom4, 104); }
        break;
      case AfDirge:   // funeral: the kick and a crash on one, the snare on three (not every bar), the ride's bow
        if (s == 0) { hit(s, AdKick, 112); if (!crashOne && r.chance(0.6f)) hit(s, AdCrash, 100); }
        if (s == n / 2 && r.chance(0.7f)) hit(s, AdSnare, 108);
        if (beat && s && r.chance(0.6f)) hit(s, AdRide, 78);
        break;
      case AfSpiral:   // rolling: kicks on the sixteenths, the backbeat, the floor tom on the off-eighths
        if (r.chance(0.85f)) hit(s, AdKick, 96 + (beat ? 10 : 0));
        if (s % 8 == 4) hit(s, AdSnare, 110);
        else if (s % 4 == 2 && r.chance(0.7f)) hit(s, AdTom4, 94);
        if (eighth && !(crashOne && s == 0)) hit(s, cymbal == AdHatClosed ? AdRide : cymbal, beat ? 92 : 80);
        break;
      case AfMotorik:   // krautrock: kick on one and three (and the and of three), snare on two and four, hats on eighths
        if (s == 0 || s == 8 || s == 10) hit(s, AdKick, 106);
        if (s % 8 == 4) hit(s, AdSnare, 104);
        if (eighth && !(crashOne && s == 0)) hit(s, s == n - 2 ? AdHatOpen : AdHatClosed, beat ? 92 : 80);
        break;
      case AfSwell:   // atmospheric: eighth kicks under a half-time snare, the crash or ride on every eighth
        if (eighth) hit(s, AdKick, 100 + (beat ? 6 : 0));
        if (s == n / 2) hit(s, AdSnare, 112);
        if (eighth && !(crashOne && s == 0)) hit(s, cymbal == AdHatClosed ? AdCrash : cymbal, 88);
        break;
      case AfStomp:   // industrial: four on the floor with the chug's kicks, the backbeat, closed sixteenths
        if (beat || (chug >> s & 1)) hit(s, AdKick, 110);
        if (s % 8 == 4) hit(s, AdSnare, 112);
        if (!(crashOne && s == 0)) hit(s, AdHatClosed, eighth ? 88 : 70);
        break;
      case AfMachine:   // the kick on every chug, the backbeat, eighth hats, a china on the bar's last eighth
        if (chug >> s & 1) hit(s, AdKick, 106 + (beat ? 6 : 0));
        if (s % 8 == 4) hit(s, AdSnare, 114);
        if (eighth && !(crashOne && s == 0)) hit(s, s == n - 2 && r.chance(0.5f) ? AdChina : AdHatClosed, beat ? 92 : 80);
        break;
      case AfDrift:   // space rock: kick on one and the and of two, a soft snare on three, the ride floating on eighths
        if (s == 0 || (s == 6 && r.chance(0.7f)) || (s == n - 6 && r.chance(0.3f))) hit(s, AdKick, 100);
        if (s == n / 2) hit(s, AdSnare, 96);
        else if (s % 4 == 2 && r.chance(0.12f)) hit(s, AdSnare, 52);   // (a ghost)
        if (eighth && !(crashOne && s == 0)) hit(s, cymbal == AdHatClosed ? AdHatOpen : AdRide, beat ? 86 : 70);
        if (s == n - 4 && r.chance(0.25f)) hit(s, AdTom4, 90);
        break;
      default: break;
    }
  }
  (void)tight;
}
void fill(ArsPart &p, float from, int length, Rng &r) {
  // Remove what the bar had there, then a run down the toms (or a snare roll), sixteenths.
  p.notes.erase(std::remove_if(p.notes.begin(), p.notes.end(), [&](const ArsNote &n) { return n.start >= from && n.start < from + float(length) && n.note != AdKick; }), p.notes.end());
  bool roll = r.chance(0.3f);
  static const int Toms[4] = {AdTom1, AdTom2, AdTom3, AdTom4};
  for (int s = 0; s < length; ++s) {
    int piece = roll ? AdSnare : Toms[std::min(3, s * 4 / length)];
    if (!roll && r.chance(0.15f)) piece = AdSnare;
    p.notes.push_back(drum(from + float(s), piece, 96 + s * 2 + r.range(-6, 6)));
  }
}
// The drums' part kind for each feel.
const uint8_t DrumKindOf[ArsFeels] = {ApBlast, ApHammerBlast, ApSkank, ApPunk, ApDoubleBass, ApHalfTime, ApDoom, ApWaltz, ApGallopDrums, ApIntroDrums,
                                      ApSludgeDrums, ApDirgeDrums, ApSpiralDrums, ApMotorikDrums, ApSwellDrums, ApStompDrums, ApMachineDrums, ApDriftDrums,
                                      ApMathDrums, ApPolyDrums, ApCrestDrums, ApTribalDrums, ApBuildDrums, ApDriveDrums, ApTomDrums, ApColdDrums};
int feelOfDrumKind(int kind) { for (int f = 0; f < ArsFeels; ++f) if (DrumKindOf[f] == kind) return f; return -1; }
// An intro's drums: one of a dozen grooves, drawn per part and kept through it, building into its last bar. The kit
// as an intro plays it: toms, the bell, a heartbeat, a march, swells, rolls; never the riff's beat itself.
void introDrums(const ArsRiff &rf, Rng &r, ArsPart &p) {
  const int bar = rf.bar(), bars = rf.bars;
  const float end = float(rf.steps());
  auto hit = [&](float t, int piece, int v) { if (t >= 0 && t < end - 1e-4f) p.notes.push_back(drum(t, piece, v)); };
  auto lift = [&](int b) { return bars > 1 ? 14 * b / (bars - 1) : 0; };   // (louder toward the part's end)
  const int groove = r.range(0, 11);
  const uint32_t cell = euclid(r.range(3, 7), bar, r.range(0, bar - 1)) | 1u;   // a bar's own syncopation
  const bool everyOther = r.chance(0.5f);
  for (int b = 0; b < bars; ++b) {
    const float at = float(b * bar);const int up = lift(b);
    const bool last = b == bars - 1;
    switch (groove) {
      case 0:   // TRIBAL: the floor toms on the bar's syncopation, the kick on one
        for (int s = 0; s < bar; ++s) if (cell >> s & 1) hit(at + float(s), s % 4 == 0 ? AdTom4 : AdTom3, 84 + up + (s == 0 ? 12 : 0));
        hit(at, AdKick, 100 + up);
        break;
      case 1:   // the BELL: quarters (or dotted eighths) on the ride's bell, the kick now and then
        for (float t = 0; t < float(bar) - 0.01f; t += everyOther ? 3.f : 4.f) hit(at + t, AdBell, 82 + up + (t == 0 ? 10 : 0));
        if (b % 2 == 0) hit(at, AdKick, 96 + up);
        break;
      case 2:   // a HEARTBEAT: two kicks, quiet, the hat's foot on the off-beat
        hit(at, AdKick, 92 + up);hit(at + 3, AdKick, 76 + up);
        if (rf.bar() >= 16) { hit(at + 8, AdKick, 90 + up); hit(at + 11, AdKick, 74 + up); }
        for (int s = 2; s < bar; s += 4) hit(at + float(s), AdHatPedal, 70);
        break;
      case 3:   // a MARCH: the snare's sixteenths, accents on the syncopation, the kick on one and three
        for (int s = 0; s < bar; ++s) hit(at + float(s), AdSnare, (cell >> s & 1) ? 96 + up : 52 + up / 2);
        hit(at, AdKick, 104 + up);if (rf.bar() >= 16) hit(at + 8, AdKick, 96 + up);
        break;
      case 4:   // SWELLS: a crash opens the bar, the ride's bow rolling louder into the next
        hit(at, AdCrash, 96 + up);hit(at, AdKick, 100);
        for (int s = bar / 2; s < bar; ++s) hit(at + float(s), AdRide, 50 + (s - bar / 2) * 5 + up);
        break;
      case 5:   // HATS: the hat's eighths, open on the syncopation, the kick on one, a cross-stick on the back
        for (int s = 0; s < bar; s += 2) hit(at + float(s), (cell >> s & 1) && s ? AdHatOpen : AdHatClosed, (s % 4 ? 70 : 86) + up);
        hit(at, AdKick, 100 + up);if (rf.bar() >= 16) hit(at + 12, AdRim, 84 + up);
        break;
      case 6:   // HALF: the kick and the snare at half pace, the ride's quarters, softly in
        hit(at, AdKick, 100 + up);if (b % 2 == 1 || bar < 16) hit(at + float(bar / 2), AdSnare, 92 + up);
        for (int s = 0; s < bar; s += 4) hit(at + float(s), AdRide, 76 + up);
        break;
      case 7:   // ROLLS: around the kit every other bar, the kick holding the one
        hit(at, AdKick, 104 + up);hit(at, b == 0 ? AdCrash : AdRide, 88 + up);
        if (b % 2 == 1 || last) { static const int Toms[4] = {AdTom1, AdTom2, AdTom3, AdTom4}; for (int s = bar / 2; s < bar; ++s) hit(at + float(s), Toms[std::min(3, (s - bar / 2) * 4 / std::max(1, bar / 2))], 84 + up + (s - bar / 2) * 2); }
        break;
      case 8:   // RIMS: the cross-stick on the syncopation, the hat's eighths around it
        for (int s = 0; s < bar; ++s) { if (cell >> s & 1) hit(at + float(s), AdRim, 86 + up); else if (s % 2 == 0) hit(at + float(s), AdHatClosed, 62 + up); }
        if (b % 2 == 0) hit(at, AdKick, 94);
        break;
      case 9:   // the BUILD: silence, then the snare rolling in, eighths, sixteenths, louder
        if (b >= bars / 2) { const int per = b == bars - 1 ? 1 : 2; for (int s = 0; s < bar; s += per) hit(at + float(s), AdSnare, 60 + up * 2 + s); }
        if (b == 0) hit(at, AdCrash, 90);
        break;
      case 10:   // THUNDER: the floor tom and the kick together on the beats, the gong of the china now and then
        for (int s = 0; s < bar; s += 4) { hit(at + float(s), AdTom4, 92 + up); hit(at + float(s), AdKick, 96 + up); }
        if (b % 2 == 0) hit(at, r.chance(0.5f) ? AdChina : AdCrash2, 92 + up);
        break;
      default:   // the PULSE: the kick's eighths under a held crash (the drums waiting to pounce)
        for (int s = 0; s < bar; s += 2) hit(at + float(s), AdKick, 74 + up + (s == 0 ? 16 : 0));
        if (b % 2 == 0) hit(at, AdCrash, 90 + up);
        break;
    }
    if (last && groove != 9 && r.chance(0.6f)) fill(p, at + float(bar - 4), 4, r);   // (into the next part)
  }
}
// The post-metal and post-punk feels, bar by bar over the riff's groups and cell (build 154).
void postDrums(const ArsRiff &rf, Rng &r, ArsPart &p, int feel) {
  const int bar = rf.bar(), bars = rf.bars;const float end = float(rf.steps());
  auto hit = [&](float t, int piece, int v) { if (t >= 0 && t < end - 1e-4f) p.notes.push_back(drum(t, piece, std::clamp(v + r.range(-5, 5), 1, 127))); };
  std::vector<int> starts;{ int at = 0; for (int g : barGroups(rf)) { starts.push_back(at); at += g; } }
  const Cell cl = mathCell(rf);
  const int phrase = bars >= 4 ? 4 : bars;
  const int cym = r.weighted(std::array<float, 4>{{0.4f, 0.3f, 0.15f, 0.15f}});   // RIDE, HATS, CRASH, CHINA (what the groove rides)
  static const int Cym[4] = {AdRide, AdHatClosed, AdCrash, AdChina};
  const bool lock = r.chance(0.5f);   // the kick with the guitar's cell
  // POLY's polyrhythm over the backbeat: the bell (or a floor tom) every three, five or six sixteenths.
  const int every = r.chance(0.6f) ? (r.chance(0.5f) ? 3 : r.chance(0.5f) ? 6 : 5) : 0;
  const int every2 = every == cl.len ? every + 1 : every;
  const int tomPiece = r.chance(0.5f) ? AdBell : AdTom4;
  const bool four = r.chance(0.5f);   // (DRIVE: four on the floor, else one and the and of two)
  const bool disco = feel == AfDrive && r.chance(0.35f);   // (DRIVE: the disco hats, open on the off-beats, punk-funk)
  const uint32_t toms = euclid(r.range(std::max(2, bar / 4), std::max(3, bar / 2)), bar, r.range(0, bar - 1)) | 1u;
  for (int b = 0; b < bars; ++b) {
    const float at = float(b * bar);
    const bool crash = b % phrase == 0;
    const float q = bars > 1 ? float(b) / float(bars - 1) : 1.f;   // (a build's place in the part)
    switch (feel) {
      case AfMath: {   // the groups: kick and snare taking turns on their starts, the cymbal on the eighths, accents
        for (size_t i = 0; i < starts.size(); ++i) {
          const int st = starts[i];
          if (i % 2 == 0 || (i + 1 == starts.size() && starts.size() % 2 == 1 && i > 0)) hit(at + float(st), i % 2 == 0 ? AdKick : AdSnare, 110);
          else hit(at + float(st), AdSnare, 108);
          if (i % 2 == 0 && i + 1 < starts.size() && starts[i + 1] - st == 6 && r.chance(0.4f)) hit(at + float(st + 2), AdKick, 96);
        }
        for (int st = 0; st < bar; ++st) {
          const bool acc = cl.accent >> st & 1;
          if (lock && (cl.hit >> st & 1) && !acc) hit(at + float(st), AdKick, 98);
          if (st % 2 == 0 && (cym < 2 || acc) && !(crash && st == 0)) hit(at + float(st), Cym[cym], acc ? 96 : 76);
          if (st % 2 == 1 && r.chance(0.08f)) hit(at + float(st), AdSnare, 46);
        }
        if (crash) hit(at, AdCrash, 116);
        break;
      }
      case AfPoly: {   // the bar's backbeat and hats; the kick on the cell's accents, crossing the bar; the bell's three
        for (int st = 0; st < bar; ++st) {
          const int i = b * bar + st, ci = i % cl.len;
          if (st % 8 == 4) hit(at + float(st), AdSnare, 110);
          if ((cl.accent >> ci & 1) || (lock && (cl.hit >> ci & 1)) || st == 0) hit(at + float(st), AdKick, (cl.accent >> ci & 1) ? 108 : 96);
          if (st % 2 == 0 && !(crash && st == 0)) hit(at + float(st), cym == 2 || cym == 3 ? AdRide : Cym[cym], st % 4 == 0 ? 90 : 74);
          if (every2 && i % every2 == 0) hit(at + float(st), tomPiece, 88);
        }
        if (crash) hit(at, AdCrash, 114);
        break;
      }
      case AfCrest: {   // the peak: half time, the crash or the china riding the quarters, kicks doubled, toms between
        int snare = 0;for (int st : starts) if (std::abs(st - bar / 2) < std::abs(snare - bar / 2)) snare = st;
        if (snare == 0) snare = bar / 2;
        for (int st : starts) if (st != snare) { hit(at + float(st), AdKick, 114); if (r.chance(0.4f)) hit(at + float(st) + 1, AdKick, 100); }
        hit(at + float(snare), AdSnare, 118);
        for (int st = 0; st < bar; st += 4) hit(at + float(st), cym == 3 ? AdChina : AdCrash, st == 0 ? 112 : 96);
        for (int st = 2; st < bar; st += 4) if (r.chance(0.3f)) hit(at + float(st), AdTom4, 96);
        break;
      }
      case AfTribal: {   // the toms' groove: floor toms on the bar's own pattern, the kick under the accents, a crack on the last group
        for (int st = 0; st < bar; ++st) if (toms >> st & 1) hit(at + float(st), st % 4 == 0 ? AdTom4 : (st % 2 ? AdTom3 : AdTom4), 90 + (st == 0 ? 16 : 0));
        for (int st : starts) hit(at + float(st), AdKick, 104);
        if (starts.size() > 1) hit(at + float(starts.back()), r.chance(0.5f) ? AdSnare : AdRim, 108);
        for (int st = 0; st < bar; st += 4) if (cym == 0) hit(at + float(st), AdBell, 74);
        if (crash) hit(at, AdCrash, 104);
        break;
      }
      case AfBuild: {   // the crescendo: the ride's quarters, then eighths, the snare coming in, the crash and the kicks' eighths at the top
        const int lift = int(q * 40.f);
        for (int st = 0; st < bar; ++st) {
          if (q < 0.34f) { if (st % 4 == 0) hit(at + float(st), AdRide, 64 + lift); if (st == 0) hit(at, AdKick, 80 + lift); }
          else if (q < 0.67f) { if (st % 2 == 0) hit(at + float(st), AdRide, 70 + lift); if (st == 0 || st == bar / 2 + 2) hit(at + float(st), AdKick, 92 + lift / 2); if (st == bar / 2) hit(at + float(st), AdSnare, 96 + lift / 2); }
          else { if (st % 2 == 0) { hit(at + float(st), st == 0 ? AdCrash : AdCrash2, 92 + lift / 2); hit(at + float(st), AdKick, 100 + lift / 3); } if (st % 8 == 4) hit(at + float(st), AdSnare, 112); }
        }
        if (b == bars - 1) for (int st = bar / 2; st < bar; ++st) hit(at + float(st), AdSnare, 70 + (st - bar / 2) * 6);   // (the roll into the peak)
        break;
      }
      case AfDrive: {   // post-punk: the hats' sixteenths, the kick on the beats (or one and the and of two), the backbeat
        for (int st = 0; st < bar; ++st) {
          if (st % 8 == 4) hit(at + float(st), AdSnare, 110);
          if (four ? st % 4 == 0 : (st == 0 || st == 6 || st == 8)) hit(at + float(st), AdKick, 106);
          if (disco) { if (st % 4 == 2) hit(at + float(st), AdHatOpen, 90); else if (!(crash && st == 0)) hit(at + float(st), AdHatClosed, st % 4 == 0 ? 80 : 56); }
          else if (!(crash && st == 0)) hit(at + float(st), st == bar - 2 && r.chance(0.3f) ? AdHatOpen : AdHatClosed, st % 4 == 0 ? 92 : st % 2 == 0 ? 78 : 62);
        }
        if (crash) hit(at, AdCrash, 108);
        break;
      }
      case AfToms: {   // gothic: the kick on one and three, the floor toms rolling the off-beats for the snare, a rim on four
        for (int st = 0; st < bar; ++st) {
          if (st == 0 || st == 8 || (st == 6 && r.chance(0.3f))) hit(at + float(st), AdKick, 106);
          if (st % 4 == 2 || (st % 8 == 4)) hit(at + float(st), st % 8 == 4 ? AdTom3 : AdTom4, st % 8 == 4 ? 104 : 92);
          if (st == 12 && r.chance(0.5f)) hit(at + float(st), AdRim, 96);
          if (st % 4 == 0 && cym == 1) hit(at + float(st), AdHatClosed, 70);
        }
        if (crash) hit(at, AdCrash, 100);
        break;
      }
      default: {   // COLD: the drum machine: one, the and of two, three; the backbeat dead even; hats on the eighths, open on the last
        for (int st = 0; st < bar; ++st) {
          if (st == 0 || st == 8 || (st == 6 && b % 2 == 1)) hit(at + float(st), AdKick, 112);
          if (st % 8 == 4) hit(at + float(st), AdSnare, 114);
          if (st % 2 == 0) hit(at + float(st), st == bar - 2 ? AdHatOpen : AdHatClosed, 86);
        }
        if (crash && b == 0) hit(at, AdCrash, 100);
        break;
      }
    }
  }
  // Fills close the phrases now and then (not the build: it rolls; the machine rarely).
  if (feel != AfBuild)
    for (int b = phrase - 1; b < bars; b += phrase)
      if (r.chance((b == bars - 1 ? 0.5f : 0.25f) * (feel == AfCold ? 0.3f : feel == AfDrive || feel == AfToms ? 0.4f : 1.f))) fill(p, float((b + 1) * bar - 4), 4, r);   // (post-punk's drummer rarely fills)
}
void drumPart(const ArsRiff &rf, const StyleSpec &sp, Rng &r, ArsPart &p, int feelOverride = -1) {
  p.notes.clear();
  int feel = feelOverride >= 0 ? feelOverride : rf.feel;
  p.kind = DrumKindOf[std::clamp(feel, 0, ArsFeels - 1)];
  if (feel == AfIntro) { introDrums(rf, r, p); sortPart(p); return; }
  if (postMetalFeel(feel) || postPunkFeel(feel)) { postDrums(rf, r, p, feel); sortPart(p); return; }
  // The cymbal the riff rides: the ride's bow for the raw, crash-riding for the chaotic and symphonic.
  int cymbal = AdRide;
  float crashRide = &sp == &Spec[AsFrost] ? 0.5f : &sp == &Spec[AsNightside] ? 0.4f : &sp == &Spec[AsMarch] ? 0.35f : 0.15f;
  if (r.chance(crashRide)) cymbal = AdCrash;
  else if (r.chance(0.15f)) cymbal = AdHatClosed;
  if (feel == AfSkank && r.chance(0.3f)) cymbal = AdHatOpen;
  int phrase = rf.bars >= 4 ? 4 : rf.bars;
  for (int b = 0; b < rf.bars; ++b) {
    bool crash = b % phrase == 0 && (b == 0 || r.chance(0.7f));
    drumBar(p, feel, float(b * rf.bar()), rf.bar(), cymbal, crash, sp.tight, r, chugPattern(rf));
  }
  // A fill closes the riff's phrases now and then (the last bar's last beat or two).
  for (int b = phrase - 1; b < rf.bars; b += phrase)
    if (feel != AfIntro && feel != AfDirge && r.chance((b == rf.bars - 1 ? 0.55f : 0.3f) * (arsIndustrial(feel) || feel == AfMotorik || feel == AfDrift ? 0.3f : 1.f))) { const int back = r.chance(0.5f) ? 4 : 8; fill(p, float((b + 1) * rf.bar() - back), std::min(back, r.chance(0.5f) ? 4 : 8), r); }
  sortPart(p);
}

// The FM DRUMS' part: the machine's own pattern for the riff's feel (the fast feels as a MACHINE, the slow ones as a
// STOMP; motorik, drift and intro as theirs): no tom fills, no rides, a crash only where a phrase opens.
void fmDrumPart(const ArsRiff &rf, const StyleSpec &sp, Rng &r, ArsPart &p, bool ownFeel = false) {
  int feel = rf.feel;
  if (!ownFeel) switch (feel) {   // (the machine's own patterns; drawn on its own (ownFeel): the feel as it is)
    case AfBlast: case AfHammer: case AfSkank: case AfPunk: case AfDoubleBass: case AfGallop: case AfSpiral: case AfSwell: feel = AfMachine; break;
    case AfHalf: case AfDoom: case AfWaltz: case AfSludge: case AfDirge: feel = AfStomp; break;
    default: break;
  }
  drumPart(rf, sp, r, p, feel);
  for (auto &n : p.notes) {
    if (n.note == AdRide || n.note == AdBell) n.note = AdHatOpen;
    if (n.note >= AdTom1 && n.note <= AdTom4 && (feel == AfIntro ? n.note <= AdTom2 : r.chance(0.5f))) n.note = AdRim;   // (an intro's groove kept whole)
  }
  p.notes.erase(std::remove_if(p.notes.begin(), p.notes.end(), [&](const ArsNote &n) {
    return (n.note == AdCrash || n.note == AdChina || n.note == AdCrash2) && std::fmod(n.start, float(rf.bar() * 4)) != 0.f; }), p.notes.end());
  // Ornaments: the kit's odd sounds (its clang or screech, its comb hit, its crunch) in a two-bar motif on the odd
  // sixteenths, a 32nd pair now and then, a stutter closing the phrase; it comes round through the riff.
  if (rf.feel != AfIntro) {
    const int bar = rf.bar(), span = bar * 2;
    static const int Odd[3] = {AdChina, AdTom1, AdRim};
    std::vector<ArsNote> motif;
    for (int b = 0; b < 2; ++b)
      for (int h = r.range(0, 2); h > 0; --h) {
        const int st = std::min(bar - 1, r.range(0, bar - 1) | 1), piece = Odd[r.range(0, 2)], v = 70 + r.range(0, 35);
        motif.push_back(drum(float(b * bar + st), piece, v));
        if (r.chance(0.3f)) motif.push_back(drum(float(b * bar + st) + 0.5f, piece, v - 15));
      }
    if (r.chance(0.5f)) { const int piece = Odd[r.range(1, 2)]; for (int i = 0; i < 4; ++i) motif.push_back(drum(float(span) - float(4 - i) * 0.5f, piece, 64 + i * 12)); }
    for (int at = 0; at < rf.steps(); at += span)
      for (ArsNote m : motif) { m.start += float(at); if (m.start < float(rf.steps()) && !(at > 0 && r.chance(0.1f))) p.notes.push_back(m); }
  }
  sortPart(p);
}

// ------------------------------------------------------------------------------------------------ synths
void synthPart(const ArsRiff &rf, int kind, int engine, Rng &r, ArsPart &p) {
  p.notes.clear();p.kind = uint8_t(kind);
  int base = engine == AeOrchestra ? 55 : 52;   // the pad's register
  auto chordNotes = [&](const ArsChord &c, int lo, int out[4]) {
    int tri[3];triad(c.root, rf.scale, c.quality == AcPower || c.quality == AcOctave ? (arsInScale(rf.root, rf.scale, c.root + 3) ? AcMinor : AcMajor) : c.quality, tri);
    for (int k = 0; k < 3; ++k) { int v = tri[k];while (v < lo) v += 12;while (v >= lo + 12) v -= 12;out[k] = v; }
    std::sort(out, out + 3);out[3] = out[0] + 12;
  };
  ArsNote n;n.string = -1;
  switch (kind) {
    case ApPad:
      for (auto &c : rf.chords) {
        int v[4];chordNotes(c, base, v);
        for (int k = 0; k < (r.chance(0.5f) ? 4 : 3); ++k) { n.start = c.start; n.length = c.length; n.note = uint8_t(v[k]); n.vel = uint8_t(84 + r.range(-6, 6)); p.notes.push_back(n); }
      }
      break;
    case ApArp: {
      float per = rf.tempo > 150 ? 2.f : 1.f;
      int pattern = r.range(0, 2);
      for (auto &c : rf.chords) {
        int v[4];chordNotes(c, base, v);
        int i = 0;
        for (float t = c.start; t < c.start + c.length - 0.01f; t += per, ++i) {
          int idx = pattern == 0 ? i % 4 : pattern == 1 ? 3 - i % 4 : (i % 6 < 4 ? i % 6 : 6 - i % 6);
          n.start = t;n.length = per;n.note = uint8_t(v[idx] + (i % 8 >= 4 && pattern == 2 ? 12 : 0));n.vel = uint8_t(90 + (i % 4 == 0 ? 10 : 0));p.notes.push_back(n);
        }
      }
      break;
    }
    case ApMelody: {
      auto line = melody(rf, r, base + 7, base + 22, 8.f * float(r.range(1, 2)));
      for (size_t k = 0; k < line.size(); ++k) {
        n.start = line[k].first;n.length = (k + 1 < line.size() ? line[k + 1].first : float(rf.steps())) - n.start;
        n.note = uint8_t(line[k].second);n.vel = 96;p.notes.push_back(n);
      }
      break;
    }
    case ApSynthDrone: {
      int root = rf.root;while (root < 36) root += 12;while (root > 47) root -= 12;
      for (int v : {root, root + 7, root + 12}) { n.start = 0; n.length = float(rf.steps()); n.note = uint8_t(v); n.vel = 88; p.notes.push_back(n); }
      break;
    }
    case ApStabs:
      for (auto &c : rf.chords) {
        int v[4];chordNotes(c, base, v);
        for (float t = c.start; t < c.start + c.length - 0.01f; t += float(rf.bar())) {
          float at[2] = {t, t + (r.chance(0.5f) ? 6.f : 10.f)};
          for (float a : at) { if (a >= c.start + c.length) continue; for (int k = 0; k < 3; ++k) { n.start = a; n.length = 1.5f; n.note = uint8_t(v[k]); n.vel = 110; p.notes.push_back(n); } }
        }
      }
      break;
    case ApTwirl: {
      // A twirling arpeggio: a short cell over the chord's tones and its ninth across two octaves, its length (3, 5,
      // 6 or 7) against the bar's sixteenths, so it turns over itself; up an octave every other phrase.
      static const int Cells[4] = {3, 5, 6, 7};
      const int len = Cells[r.range(0, 3)];
      const float per = rf.tempo > 175 ? 2.f : 1.f;
      int cell[7];
      for (int i = 0; i < len; ++i) cell[i] = i == 0 ? 0 : std::clamp(cell[i - 1] + (r.chance(0.65f) ? 1 : -1) * r.range(1, 2), 0, 7);
      int i = 0;
      for (auto &c : rf.chords) {
        int v[4];chordNotes(c, base + 7, v);
        int tones[8];
        for (int k = 0; k < 8; ++k) { const int o = k / 4; tones[k] = (k % 4 == 3 ? snapToKey(rf.root, rf.scale, v[0] + 14) : v[k % 4]) + 12 * o; }   // (root, third, fifth, ninth)
        std::sort(tones, tones + 8);
        for (float t = c.start; t < c.start + c.length - 0.01f; t += per, ++i) {
          const int up = (int(t) / (rf.bar() * 2)) % 2 ? 12 : 0;
          n.start = t;n.length = per * 0.9f;n.note = uint8_t(std::min(108, tones[cell[i % len]] + up));n.vel = uint8_t(i % len == 0 ? 108 : 88 + r.range(-6, 6));
          p.notes.push_back(n);
        }
      }
      break;
    }
    case ApAcid: {
      // An acid line: sixteenths low around the root, octave jumps, the key's dark steps, rests, accents and slides
      // (a note held into the next: the synth glides).
      int root = rf.root;while (root > 40) root -= 12;while (root < 28) root += 12;
      static const int Steps[] = {0, 0, 0, 12, 1, 3, 5, 7, 10, 12, 0, 7};
      for (auto &c : rf.chords) {
        const int cr = root + pc(c.root - rf.root);
        for (float t = c.start; t < c.start + c.length - 0.01f; t += 1.f) {
          if (int(t) % 4 != 0 && r.chance(0.25f)) continue;
          int pitch = cr + Steps[r.range(0, 11)];
          if (!arsInScale(rf.root, rf.scale, pitch) && pitch % 12 != cr % 12) pitch = cr;
          const bool slide = r.chance(0.2f);
          n.start = t;n.length = slide ? 1.25f : 0.6f;n.note = uint8_t(pitch);n.vel = uint8_t(int(t) % 4 == 0 || r.chance(0.2f) ? 122 : 92);
          p.notes.push_back(n);
        }
      }
      break;
    }
    case ApNoise: {
      // Quirky noises (industrial): a two-bar motif of odd hits, mostly off the beat, a 32nd pair now and then, a
      // stutter into the next bar, rarely a long squeal; wide pitches, half on the key's root and fifth, half anywhere.
      // The motif comes round through the riff, a hit dropped now and then, so it stays a loop and not a scatter.
      const int bar = rf.bar(), span = bar * 2;
      struct Hit { float at, len; int note, vel; };
      std::vector<Hit> motif;
      int root = rf.root;while (root < 48) root += 12;while (root > 59) root -= 12;
      auto pitch = [&] { static const int Iv[6] = {0, 7, 12, -12, 19, 24}; return r.chance(0.5f) ? root + Iv[r.range(0, 5)] : r.range(36, 88); };
      for (int b = 0; b < 2; ++b) {
        for (int h = r.range(1, 3); h > 0; --h) {
          int st = r.range(0, bar - 1);
          if (st % 4 == 0 && r.chance(0.7f)) st = std::min(bar - 1, st + (r.chance(0.5f) ? 1 : 3));
          const float at = float(b * bar + st);
          const int nt = pitch(), v = 80 + r.range(0, 40);
          motif.push_back({at, r.chance(0.12f) ? 4.f : 0.4f, nt, v});
          if (r.chance(0.3f)) motif.push_back({at + 0.5f, 0.4f, r.chance(0.5f) ? nt : pitch(), v - 15});
        }
        if (r.chance(0.35f)) {
          const int nt = pitch(), k = r.range(3, 4);
          for (int i = 0; i < k; ++i) motif.push_back({float(b * bar + bar) - float(k - i) * 0.5f, 0.3f, nt + (r.chance(0.3f) ? 12 : 0), 70 + i * 10});
        }
      }
      for (int at = 0; at < rf.steps(); at += span)
        for (const Hit &h : motif) {
          const float t = float(at) + h.at;
          if (t >= float(rf.steps()) || (at > 0 && r.chance(0.1f))) continue;
          n.start = t;n.length = std::min(h.len, float(rf.steps()) - t);n.note = uint8_t(std::clamp(h.note, 24, 108));n.vel = uint8_t(std::clamp(h.vel, 1, 127));
          p.notes.push_back(n);
        }
      break;
    }
    case ApSequence: {
      // Cold wave's sequence, the bass's role (one in the band): eighths (sixteenths now and then when slow), a pattern
      // of a bar over the root, its octave and fifth, short and even; held on the tonic under the chords as often as
      // moved with them.
      int root = rf.root;while (root > 47) root -= 12;while (root < 36) root += 12;
      static const int Pats[4][8] = {{0, 0, 12, 0, 0, 12, 7, 12}, {0, 12, 0, 12, 7, 12, 10, 12}, {0, 0, 0, 12, 0, 0, 7, 0}, {0, 7, 12, 7, 0, 7, 12, 0}};
      const int pat = r.range(0, 3);
      const float per = rf.tempo < 130 && r.chance(0.3f) ? 1.f : 2.f;
      const bool gaps = r.chance(0.4f), hold = r.chance(0.5f);
      for (auto &c : rf.chords) {
        const int cr = root + (hold ? 0 : pc(c.root - rf.root));
        int i = 0;
        for (float t = c.start; t < c.start + c.length - 0.01f; t += per, ++i) {
          if (gaps && i % 8 == 5) continue;
          int pitch = cr + Pats[pat][i % 8];
          if (!arsInScale(rf.root, rf.scale, pitch) && pc(pitch - cr) != 0) pitch = snapToKey(rf.root, rf.scale, pitch);
          n.start = t;n.length = per * 0.6f;n.note = uint8_t(pitch);n.vel = uint8_t(i % 4 == 0 ? 112 : 96);
          p.notes.push_back(n);
        }
      }
      break;
    }
    case ApOneFinger: {
      // Post-punk's one-finger melody: two to four long notes a bar (quarters, halves, a whole one), by steps within
      // less than an octave, a motif of one or two bars played exactly over the whole riff.
      const int bar = rf.bar(), span = std::min(bar, 16), mb = r.chance(0.5f) ? 2 : 1;
      int top = rf.root;while (top < base + 12) top += 12;while (top >= base + 24) top -= 12;
      std::vector<std::pair<int, int>> ev[2];int d = r.range(0, 4);
      for (int m = 0; m < mb; ++m) {
        uint32_t on = 1u;
        if (!r.chance(0.2f)) { const int count = r.range(2, 4); for (int g = 0; g < 16 && __builtin_popcount(on) < count; ++g) on |= 1u << (r.range(0, span / 4 - 1) * 4 + (r.chance(0.2f) ? 2 : 0)); }
        for (int at = 0; at < span; ++at) if (on >> at & 1) { ev[m].push_back({at, d}); d = std::clamp(d + (r.chance(0.5f) ? -1 : 1) * (r.chance(0.8f) ? 1 : 2), -2, 5); }
      }
      for (int b = 0; b < rf.bars; ++b) {
        const auto &e = ev[b % mb];
        for (size_t i = 0; i < e.size(); ++i) {
          n.start = float(b * bar + e[i].first);n.length = float((i + 1 < e.size() ? e[i + 1].first : span) - e[i].first);
          n.note = uint8_t(scaleStep(rf.root, rf.scale, top, e[i].second));n.vel = uint8_t(92 + r.range(-4, 4));p.notes.push_back(n);
        }
      }
      break;
    }
    case ApPulse: {
      // A pulse: the chord's root, low, on the chug (industrial) or every eighth (else), an octave up now and then.
      int root = rf.root;while (root > 40) root -= 12;while (root < 28) root += 12;
      const uint32_t m = arsIndustrial(rf.feel) ? chugPattern(rf) : 0x5555u;
      const int bar = rf.bar();
      for (auto &c : rf.chords) {
        const int cr = root + pc(c.root - rf.root);
        for (float t = c.start; t < c.start + c.length - 0.01f; t += 1.f) {
          const int st = int(t) % bar;
          if (st >= 16 || !(m >> st & 1)) continue;
          n.start = t;n.length = 0.8f;n.note = uint8_t(cr + (st % 4 == 2 && r.chance(0.3f) ? 12 : 0));n.vel = uint8_t(st % 4 == 0 ? 118 : 100);
          p.notes.push_back(n);
        }
      }
      break;
    }
    default: break;
  }
  sortPart(p);
}

// ------------------------------------------------------------------------------------------------ parts by engine
int firstRhythm(const ArsonistState &s) { for (int k = 0; k < ArsonistTracks; ++k) if (s.track[size_t(k)].engine == AeRhythm) return k; return -1; }
void drawPartIn(ArsonistState &s, ArsRiff &rf, int track, Rng &r, int forceKind = -1, bool own = false) {   // (own: never the first guitar's copy)
  StyleAs as(memberStyle(s, track));   // (ANY: the member's own style)
  const StyleSpec &sp = spec(s);
  ArsPart &p = rf.part[size_t(track)];
  const ArsTrack &tr = s.track[size_t(track)];
  p.speed = 1;   // (drawn in the part's own pace)
  int rhythm = firstRhythm(s);
  switch (tr.engine) {
    case AeRhythm: {
      int kind = forceKind >= 0 ? forceKind : RhythmKind[r.weighted(sp.rhythm)];
      if (own && forceKind >= 0) { rhythmPart(rf, sp, kind, r, p, tr.mute); break; }   // (a type chosen by hand stands)
      // The feel and the riff agree: a gallop under a gallop, chords under a blast.
      if (rf.feel == AfGallop && r.chance(0.6f)) kind = ApGallop;
      if ((rf.feel == AfSkank || rf.feel == AfPunk) && kind == ApGallop) kind = ApSkankChords;
      if ((rf.feel == AfBlast || rf.feel == AfHammer) && (kind == ApStrum || kind == ApArpeggio) && r.chance(0.7f)) kind = ApTremoloChords;
      if ((rf.feel == AfDoom || rf.feel == AfIntro) && kind == ApGallop) kind = ApStrum;
      const int genre = genreOf(s);
      // The new feels' own guitars (unless a kind was asked for)
      if (forceKind < 0) switch (rf.feel) {
        case AfSludge: if (r.chance(0.6f)) kind = ApSludgeRiff; else if (kind != ApDrone && kind != ApStrum) kind = ApDrone; break;
        case AfDirge: kind = r.chance(0.5f) ? ApStrum : r.chance(0.6f) ? ApDrone : ApArpeggio; break;
        case AfSpiral: if (kind == ApGallop || kind == ApSkankChords || kind == ApChug || kind == ApStrum) kind = ApTremoloMelody; if (r.chance(0.3f)) kind = ApDissonant; break;
        case AfMotorik: kind = genre == AgKraut ? (r.chance(0.5f) ? ApOstinato : r.chance(0.5f) ? ApChug : r.chance(0.5f) ? ApDrone : ApPedal)
                                                : genre == AgIndustrial ? (r.chance(0.5f) ? ApStaccato : ApChug)
                                                : r.chance(0.5f) ? ApChug : r.chance(0.5f) ? ApTremoloMelody : ApPedal; break;
        case AfDrift: kind = r.chance(0.35f) ? ApDrone : r.chance(0.4f) ? ApOstinato : r.chance(0.5f) ? ApArpeggio : ApStrum; break;
        case AfSwell: kind = r.chance(0.6f) ? ApTremoloChords : r.chance(0.5f) ? ApArpeggio : ApTremoloMelody; break;
        case AfStomp: case AfMachine: kind = r.chance(genre == AgIndustrial ? 0.5f : 0.6f) ? ApStaccato : ApChug; break;
        // (build 154) post-metal: the cell's riff, the wall; post-punk: the chiming line, the scratch, the strum
        case AfMath: case AfPoly: kind = r.chance(0.7f) ? ApMathRiff : r.chance(0.5f) ? ApWall : ApArpeggio; break;
        case AfCrest: kind = r.chance(0.5f) ? ApWall : r.chance(0.4f) ? ApTremoloChords : r.chance(0.5f) ? ApSludgeRiff : ApStrum; break;
        case AfTribal: kind = r.chance(0.35f) ? ApWall : r.chance(0.4f) ? ApMathRiff : r.chance(0.5f) ? ApDrone : ApArpeggio; break;
        case AfBuild: kind = r.chance(0.35f) ? ApArpeggio : r.chance(0.55f) ? ApTremoloChords : r.chance(0.5f) ? ApTremoloMelody : ApStrum; break;
        // (build 155) post-punk's guitars: a line, chords ringing, a short chiming figure, the scratch; never the
        // arpeggio (the krautrock and synth-pop habit)
        case AfDrive: case AfToms: case AfCold:
          if (kind != ApLine && kind != ApRinging && kind != ApChime && kind != ApScratch && kind != ApDrone && kind != ApStrum && kind != ApSkankChords && kind != ApDissonant)
            kind = PunkGuitar[r.weighted(std::array<float, 4>{{0.35f, 0.3f, 0.15f, 0.2f}})];
          break;
        default:
          if ((kind == ApChug || kind == ApStaccato) && rf.feel != AfGallop && rf.feel != AfDoubleBass && rf.feel != AfIntro && genre != AgIndustrial && genre != AgPostPunk && r.chance(0.6f)) kind = ApGallop;
          if (kind == ApOstinato && genre != AgKraut) kind = ApPedal;
          break;
      }
      // Industrial's guitars are the machine's in every feel: chopped and locked, never a tremolo.
      if (forceKind < 0 && genre == AgIndustrial && rf.feel != AfIntro && kind != ApChug && kind != ApStaccato && kind != ApDrone)
        kind = r.chance(0.5f) ? ApStaccato : ApChug;
      // A second rhythm guitar plays the first's riff (another pair of hands), now and then its own over the same chords
      // (industrial's two guitars are locked together, a wall).
      if (!own && rhythm >= 0 && rhythm != track && r.chance(genre == AgIndustrial ? 0.95f : genre == AgPostPunk ? 0.35f : 0.7f)) { p = rf.part[size_t(rhythm)]; break; }
      rhythmPart(rf, sp, kind, r, p, tr.mute);
      break;
    }
    case AeLead: {
      int kind = forceKind >= 0 ? forceKind : LeadKind[r.weighted(sp.lead)];
      // Post-metal's second guitar: a clean arpeggio up the neck as often as a lead; post-punk's never solos: a line
      // answering the bass, chords left ringing, a chiming figure, or out.
      const int lg = genreOf(s);
      if (forceKind < 0 && lg == AgPostMetal && r.chance(0.45f)) kind = ApArpeggio;
      if (forceKind < 0 && lg == AgPostPunk) {
        static const int K[4] = {ApLine, ApRinging, ApChime, ApTacet};
        kind = K[r.weighted(std::array<float, 4>{{0.45f, 0.2f, 0.15f, 0.2f}})];
      }
      if (kind == ApArpeggio || kind == ApChime || kind == ApLine || kind == ApRinging) {
        rhythmPart(rf, sp, kind, r, p, tr.mute);
        if (kind == ApArpeggio)   // (up an octave where the hand reaches)
          for (auto &n : p.notes) if (n.string >= 0 && n.fret + 12 <= ArsFrets) { n.fret = int8_t(n.fret + 12); n.note = uint8_t(n.note + 12); }
        break;
      }
      if (kind == ApTacet) { p.notes.clear(); p.kind = ApTacet; break; }
      if (!(own && forceKind >= 0) && (rf.feel == AfDoom || rf.feel == AfHalf)) { if (kind == ApLeadHarmony && r.chance(0.5f)) kind = ApLeadBends; }
      static const ArsPart none{};
      leadPart(rf, rhythm >= 0 ? rf.part[size_t(rhythm)] : none, kind, r, p);
      break;
    }
    case AeBass: {
      int kind = forceKind >= 0 ? forceKind : r.chance(0.5f) ? ApBassFollow : r.chance(0.75f) ? ApBassRoots : ApBassMelody;
      if (forceKind < 0 && genreOf(s) == AgIndustrial) kind = r.chance(0.85f) ? ApBassFollow : ApBassRoots;   // (locked to the guitars)
      if (forceKind < 0 && genreOf(s) == AgKraut) kind = r.chance(0.6f) ? ApBassRoots : ApBassMelody;        // (the driving eighths)
      if (forceKind < 0 && genreOf(s) == AgPostPunk) {   // (the tune up high, the driving eighths, octaves, dub)
        static const int K[4] = {ApBassHigh, ApBassRoots, ApBassOctaves, ApBassDub};
        kind = K[r.weighted(std::array<float, 4>{{0.4f, 0.25f, 0.15f, 0.2f}})];
      }
      if (forceKind < 0 && (rf.feel == AfMath || rf.feel == AfPoly)) kind = r.chance(0.8f) ? ApBassFollow : ApBassRoots;   // (locked to the cell)
      if (forceKind < 0 && genreOf(s) == AgPostMetal && kind == ApBassMelody && r.chance(0.5f)) kind = ApBassFollow;
      bassPart(rf, rhythm >= 0 ? &rf.part[size_t(rhythm)] : nullptr, r, p, kind);
      break;
    }
    case AeDrums: drumPart(rf, sp, r, p); break;
    case AeFmDrums: fmDrumPart(rf, sp, r, p); break;
    case AeOff: p.notes.clear(); p.kind = ApTacet; break;
    case AeVap: {   // the recipe's role decides the line: a bass line, an arpeggio, a lead, a pad
      int kind = forceKind;
      if (kind < 0) {
        const bool machine = arsIndustrial(rf.feel) || rf.feel == AfMotorik;
        switch (arsVapRecipeRole(tr.recipe)) {
          case AvBass: kind = genreOf(s) == AgPostPunk || rf.feel == AfCold ? (r.chance(0.55f) ? ApSequence : r.chance(0.6f) ? ApPulse : ApSynthDrone)
                           : machine ? (r.chance(0.6f) ? ApPulse : ApAcid) : r.chance(0.45f) ? ApAcid : r.chance(0.6f) ? ApPulse : ApSynthDrone; break;
          case AvArp: kind = genreOf(s) == AgPostPunk ? (r.chance(0.6f) ? ApOneFinger : ApPad)   // (post-punk: no arpeggio)
                           : r.chance(rf.feel == AfSpiral || rf.feel == AfMotorik ? 0.85f : 0.6f) ? ApTwirl : ApArp; break;
          case AvLead: kind = genreOf(s) == AgPostPunk ? ApOneFinger : ApMelody; break;
          case AvNoise: kind = rf.feel == AfIntro && r.chance(0.5f) ? ApTacet : ApNoise; break;
          default:   // a pad: in industrial a lush part here and there, not under every riff
            kind = genreOf(s) == AgIndustrial ? (r.chance(0.45f) ? ApPad : r.chance(0.3f) ? ApSynthDrone : ApTacet) : r.chance(0.6f) ? ApPad : ApSynthDrone;
            break;
        }
        // (an arpeggio in industrial: now and then a stab or a noise instead, so the seeds don't all twirl)
        if ((kind == ApTwirl || kind == ApArp) && genreOf(s) == AgIndustrial && r.chance(0.5f)) kind = r.chance(0.5f) ? ApNoise : ApStabs;
      }
      synthPart(rf, kind, tr.engine, r, p);
      break;
    }
    default: {
      int kind = forceKind >= 0 ? forceKind : SynthKind[r.weighted(sp.synth)];
      if (forceKind < 0 && rf.feel == AfSpiral && tr.engine != AeOrchestra && r.chance(0.5f)) kind = ApTwirl;
      if (tr.engine == AeOrchestra) { if (kind == ApTwirl) kind = ApArp; if (kind == ApAcid || kind == ApPulse || kind == ApNoise || kind == ApSequence) kind = ApPad; }
      if (!own && tr.engine == AeOrchestra && kind == ApArp && r.chance(0.6f)) kind = ApPad;   // (a type chosen by hand stands)
      if (forceKind < 0 && genreOf(s) == AgPostPunk) {   // (post-punk: no arpeggios; a pad now and then, not always)
        if (kind == ApArp || kind == ApTwirl || kind == ApMelody) kind = ApOneFinger;
        if (kind == ApPad && rf.feel != AfIntro && r.chance(0.3f)) kind = ApTacet;
      }
      if (tr.engine == AeOrchestra && tr.recipe == AoOrgan && genreOf(s) == AgKraut && kind == ApPad && r.chance(0.4f)) kind = ApStabs;   // (the organ's chop)
      if (rf.feel == AfIntro && kind == ApTacet) kind = ApPad;
      synthPart(rf, kind, tr.engine, r, p);
      break;
    }
  }
}
// The order the parts are drawn in: rhythm guitars first (the others answer them).
void drawParts(ArsonistState &s, ArsRiff &rf, Rng &r) {
  int order[ArsonistTracks], n = 0;
  for (int pass = 0; pass < 2; ++pass)
    for (int k = 0; k < ArsonistTracks; ++k) if ((s.track[size_t(k)].engine == AeRhythm) == (pass == 0)) order[n++] = k;
  for (int k = 0; k < n; ++k) { Rng tr(mix(rf.seed, uint32_t(order[k]) + 101)); drawPartIn(s, rf, order[k], tr); }
  (void)r;
}
} // namespace

// ------------------------------------------------------------------------------------------------ public
const char *arsonistStyleName(int s) {
  static const char *const n[] = {"HUNGER", "FROST", "NIGHTSIDE", "ASHEN", "MARCH", "MIRE", "VOID", "MIST", "FUNERAL", "FOUNDRY", "PISTON", "RUST", "MOTOR", "ORBIT", "PYRE",
                                  "TIDE", "MONOLITH", "PRISM", "FRACTURE", "GREY", "CRYPT", "STATIC", "SPLINTER"};
  return n[std::clamp(s, 0, ArsonistStyles - 1)];
}
const char *arsonistGenreName(int g) { static const char *const n[] = {"BLACK METAL", "DOOM", "SLUDGE", "INDUSTRIAL", "KRAUT / SPACE", "POST-METAL", "POST-PUNK"}; return n[std::clamp(g, 0, ArsonistGenres - 1)]; }
int arsonistGenreOf(int style) { return GenreOf[std::clamp(style, 0, ArsonistStyles - 1)]; }
int arsonistGenreStyles(int genre) { int n = 0; for (int k = 0; k < ArsonistStyles; ++k) n += GenreOf[k] == genre; return std::max(1, n); }
int arsonistGenreStyle(int genre, int k) {
  int at = 0;
  for (int st = 0; st < ArsonistStyles; ++st) if (GenreOf[st] == genre) { if (at == k) return st; ++at; }
  return 0;
}
int arsonistStyleInGenre(int style) { int at = 0; for (int st = 0; st < style && st < ArsonistStyles; ++st) at += GenreOf[st] == GenreOf[std::clamp(style, 0, ArsonistStyles - 1)]; return at; }
const char *arsonistEngineName(int e) { static const char *const n[] = {"RHYTHM", "LEAD", "BASS", "DRUMS", "OBRADOR", "HIVE", "ORCHESTRA", "VAP", "FM DRUMS", "OFF"}; return n[std::clamp(e, 0, ArsonistEngines - 1)]; }
bool arsDrumEngine(int e) { return e == AeDrums || e == AeFmDrums; }
const char *arsonistTuningName(int t) { static const char *const n[] = {"E", "E FLAT", "D", "C", "B"}; return n[std::clamp(t, 0, ArsonistTunings - 1)]; }
int arsonistTuningShift(int t) { static const int s[] = {0, -1, -2, -4, -5}; return s[std::clamp(t, 0, ArsonistTunings - 1)]; }
int arsNextFeel(int feel, int d) {
  static const int Order[ArsFeels] = {AfBlast, AfHammer, AfSkank, AfPunk, AfDoubleBass, AfGallop, AfWaltz, AfHalf, AfSwell, AfSpiral, AfMotorik,
                                      AfDrift, AfSludge, AfDoom, AfDirge, AfStomp, AfMachine, AfMath, AfPoly, AfCrest, AfTribal, AfBuild,
                                      AfDrive, AfToms, AfCold, AfIntro};
  int at = 0;
  for (int k = 0; k < ArsFeels; ++k) if (Order[k] == feel) at = k;
  return Order[((at + d) % ArsFeels + ArsFeels) % ArsFeels];
}
bool arsIndustrial(int feel) { return feel == AfStomp || feel == AfMachine; }
const char *arsonistDrumName(int p) {
  static const char *const n[] = {"KICK", "SNARE", "RIM", "HAT", "OPEN HAT", "PEDAL HAT", "RIDE", "BELL", "CRASH", "CRASH 2", "CHINA", "SPLASH", "TOM 1", "TOM 2", "TOM 3", "FLOOR TOM"};
  return n[std::clamp(p, 0, ArsDrums - 1)];
}
const char *arsonistPartName(int k) {
  static const char *const n[] = {"TACET", "TREMOLO CHORDS", "TREMOLO MELODY", "PEDAL", "DRONE", "GALLOP", "ARPEGGIO", "STRUM", "DISSONANT", "SKANK",
                                  "MELODY", "HARMONY", "OCTAVE", "BENDS", "ROOTS", "FOLLOW", "COUNTERLINE",
                                  "BLAST", "HAMMER BLAST", "SKANK", "PUNK", "DOUBLE BASS", "HALF TIME", "DOOM", "WALTZ", "GALLOP", "INTRO",
                                  "PAD", "ARPEGGIO", "MELODY", "DRONE", "STABS",
                                  "SLUDGE", "CHUG", "TWIRL", "ACID", "PULSE",
                                  "SLUDGE", "DIRGE", "SPIRAL", "MOTORIK", "SWELL", "STOMP", "MACHINE",
                                  "STACCATO", "OSTINATO", "DRIFT", "NOISE",
                                  "MATH", "WALL", "CHIME", "SCRATCH", "HIGH LINE", "OCTAVES", "SEQUENCE",
                                  "MATH", "POLY", "CREST", "TRIBAL", "BUILD", "DRIVE", "TOMS", "COLD",
                                  "LINE", "RINGING", "DUB", "ONE FINGER"};
  return n[std::clamp(k, 0, ArsPartKinds - 1)];
}
const char *arsonistFeelName(int f) {
  static const char *const n[] = {"BLAST", "HAMMER", "SKANK", "PUNK", "DOUBLE BASS", "HALF TIME", "DOOM", "WALTZ", "GALLOP", "INTRO",
                                  "SLUDGE", "DIRGE", "SPIRAL", "MOTORIK", "SWELL", "STOMP", "MACHINE", "DRIFT",
                                  "MATH", "POLY", "CREST", "TRIBAL", "BUILD", "DRIVE", "TOMS", "COLD"};
  return n[std::clamp(f, 0, ArsFeels - 1)];
}
const char *arsonistOrchestraName(int s) { static const char *const n[] = {"CHOIR", "STRINGS", "TREMOLO STRINGS", "ORGAN", "BRASS", "CHOIR + STRINGS"}; return n[std::clamp(s, 0, ArsOrchestras - 1)]; }
const char *arsonistKitName(int k) { static const char *const n[] = {"CROCELL", "NAKED", "MULDJORD"}; return n[std::clamp(k, 0, ArsonistKits - 1)]; }
bool arsInScale(int root, int scale, int pitch) { return scaleMask(scale) >> pc(pitch - root) & 1; }
bool operator==(const ArsNote &a, const ArsNote &b) { return std::memcmp(&a, &b, sizeof(ArsNote)) == 0; }
bool operator==(const ArsPart &a, const ArsPart &b) { return a.kind == b.kind && a.notes == b.notes && a.speed == b.speed; }
bool operator==(const ArsTrack &a, const ArsTrack &b) {
  return a.engine == b.engine && a.seed == b.seed && a.rig == b.rig && a.doubled == b.doubled && a.tightness == b.tightness && a.dynamics == b.dynamics &&
         a.mute == b.mute && a.kit == b.kit && a.room == b.room && a.recipe == b.recipe && a.synthSeed == b.synthSeed && a.level == b.level &&
         a.pan == b.pan && a.width == b.width && a.out == b.out && a.delay == b.delay && a.reverb == b.reverb && a.mute_ == b.mute_ && a.solo == b.solo && a.playing == b.playing &&
         a.style == b.style && a.own == b.own && a.granular == b.granular && a.grain == b.grain && a.clock == b.clock && a.lfoDiv == b.lfoDiv && a.mod == b.mod && a.lfoOff == b.lfoOff &&
         std::equal(a.lfo.begin(), a.lfo.end(), b.lfo.begin(), [](const GranolaLfo &x, const GranolaLfo &y) { return x.shape == y.shape && x.rate == y.rate && x.phase == y.phase; });
}
double arsClockFactor(int c) { static const double f[ArsClocks] = {0.25, 1.0 / 3, 0.5, 2.0 / 3, 1, 1.5, 2, 3, 4}; return f[std::clamp(c, 0, ArsClocks - 1)]; }
const char *arsClockName(int c) { static const char *const n[ArsClocks] = {"/4", "/3", "/2", "2/3", "x1", "3/2", "x2", "x3", "x4"}; return n[std::clamp(c, 0, ArsClocks - 1)]; }

void arsDrawArrangement(ArsonistState &s, uint32_t seed) {
  Rng r(mix(seed, 77));
  const StyleSpec &sp = spec(s);
  int riffs = 0;while (riffs < ArsonistRiffs && s.riff[size_t(riffs)].drawn) ++riffs;
  for (auto &x : s.song) x = ArsSection{};
  if (riffs == 0) return;
  int length = std::min(ArsonistArrangement, riffs + r.range(2, 5));
  std::vector<int> order{0};
  int fresh = 1;
  while (int(order.size()) < length) {
    int last = order.back();
    if (fresh < riffs && (fresh == 1 || r.chance(0.6f) || int(order.size()) + (riffs - fresh) >= length)) { order.push_back(fresh++); continue; }
    // A riff heard before: the first now and then (the song comes home), else one not just played.
    int back = r.chance(0.4f) ? 0 : r.range(0, fresh - 1);
    if (back == last) back = (back + 1) % fresh;
    order.push_back(back);
  }
  for (size_t k = 0; k < order.size(); ++k) {
    const ArsRiff &rf = s.riff[size_t(order[k])];
    ArsSection &x = s.song[k];
    x.riff = int8_t(order[k]);
    int base = rf.bars >= 8 ? r.range(1, 2) : rf.bars >= 4 ? r.range(2, 4) : r.range(4, 8);
    x.repeats = uint8_t(std::clamp(base * (sp.repeatScale > 1 && r.chance(0.6f) ? 2 : 1), 1, 16));
    static const std::array<float, ArsTransitions> tw{{0.15f, 0.45f, 0.15f, 0.08f, 0.17f}};
    x.transition = uint8_t(r.weighted(tw));
  }
}

namespace {
// The song's key and tempo, as the other riffs have them (the first riff drawn sets them).
// The song's KEY (the session's), and its tempo as the other riffs have it (else the style's).
void songKey(const ArsonistState &s, int riff, const StyleSpec &sp, Rng &r, int &songRoot, int &songScale, int &songTempo) {
  songRoot = arsWrittenRoot(s);songScale = std::clamp(s.keyScale, 0, Scales - 1);songTempo = r.range(sp.tempoLo, sp.tempoHi);
  for (int k = 0; k < ArsonistRiffs; ++k) if (k != riff && s.riff[size_t(k)].drawn) { songTempo = s.riff[size_t(k)].tempo; return; }
}
// An intro's guitars: arpeggiated, strummed, a slow tremolo, a ringing drone, a pedal, an ostinato, a slow melody, a
// dissonant shimmer (as the genre opens a song); a second guitar layers its own over the first's now and then.
void introGuitars(ArsonistState &s, ArsRiff &rf, uint32_t seed) {
  const StyleSpec &sp = spec(s);
  const int genre = genreOf(s);
  //                          ARPEGGIO STRUM TREMOLO DRONE PEDAL OSTINATO MELODY DISSONANT CHIME LINE RINGING
  static const int Kinds[11] = {ApArpeggio, ApStrum, ApTremoloChords, ApDrone, ApPedal, ApOstinato, ApTremoloMelody, ApDissonant, ApChime, ApLine, ApRinging};
  std::array<float, 11> w{{1.0f, 0.8f, 0.5f, 0.5f, 0.3f, 0.1f, 0.4f, 0.15f, 0, 0, 0}};
  switch (genre) {
    case AgBlack: w[2] = 1.0f; w[6] = 0.7f; w[7] = 0.35f; break;
    case AgDoom: w[3] = 1.0f; w[1] = 1.0f; w[2] = 0.15f; break;
    case AgSludge: w[3] = 0.9f; w[1] = 1.0f; w[4] = 0.4f; break;
    case AgIndustrial: w[0] = 0.5f; w[3] = 0.8f; w[5] = 0.5f; w[4] = 0.5f; break;
    case AgKraut: w[5] = 1.2f; w[4] = 0.6f; w[0] = 1.0f; break;
    case AgPostMetal: w[0] = 1.4f; w[3] = 0.8f; w[2] = 0.6f; w[6] = 0.5f; w[8] = 0.2f; break;   // (clean, swelling)
    case AgPostPunk: w = {{0, 0.3f, 0, 0.6f, 0, 0, 0, 0.1f, 0.4f, 1.0f, 1.0f}}; break;   // (no arpeggio)
    default: break;
  }
  int first = -1, firstKind = -1;
  for (int t = 0; t < ArsonistTracks; ++t) {
    if (s.track[size_t(t)].engine != AeRhythm) continue;
    StyleAs as(memberStyle(s, t));
    Rng q(mix(seed, 444 + uint32_t(t)));
    int kind = Kinds[q.weighted(w)];
    if (first >= 0) {   // the second pair of hands: the first's part (the wall), or its own over it
      if (q.chance(0.45f)) { rf.part[size_t(t)] = rf.part[size_t(first)]; continue; }
      for (int k = 0; k < 6 && kind == firstKind; ++k) kind = Kinds[q.weighted(w)];
    }
    if (kind == ApOstinato && genre != AgKraut && q.chance(0.5f)) kind = ApPedal;
    rhythmPart(rf, sp, kind, q, rf.part[size_t(t)], s.track[size_t(t)].mute);
    if (first < 0) { first = t; firstKind = kind; }
  }
}
// ANY: the style a part's skeleton is drawn in: one of the members' (else any of the pool's).
int pickRiffStyle(const ArsonistState &s, uint32_t seed) {
  Rng r(mix(seed, 0x57e1u));
  std::vector<int> st;
  for (const auto &t : s.track) if (t.engine != AeOff && t.style >= 0) st.push_back(t.style);
  if (st.empty()) st = arsStylePool(s);
  return st[size_t(r.range(0, int(st.size()) - 1))];
}
bool referenced(const ArsonistState &s, int riff) {
  for (int k = 0; k < s.sections(); ++k) if (s.song[size_t(k)].riff == riff) return true;
  return false;
}
int freeRiff(const ArsonistState &s) {
  for (int k = 0; k < ArsonistRiffs; ++k) if (!referenced(s, k)) return k;
  return -1;
}
void insertSection(ArsonistState &s, int at, const ArsSection &x) {
  const int n = s.sections();
  at = std::clamp(at, 0, n);
  for (int k = std::min(n, ArsonistArrangement - 1); k > at; --k) s.song[size_t(k)] = s.song[size_t(k - 1)];
  s.song[size_t(at)] = x;
}
} // namespace

int arsProposedTempo(const ArsonistState &s, int feel, uint32_t seed) {
  const StyleSpec &sp = spec(s);
  feel = std::clamp(feel, 0, ArsFeels - 1);
  // The song's own pace (one per song: its seed), as fast as the type plays; each type within its own range.
  const int base = sp.tempoLo + int(mix(s.seed, 41) % uint32_t(sp.tempoHi - sp.tempoLo + 1));
  Rng r(mix(seed, 4711));
  // (the style's pace as black metal knows it: a slow style's base is lifted for the fast types)
  const float t = float(std::max(base, feel <= AfGallop || feel == AfSpiral ? 170 : 0)) * FeelFactor[feel] * (0.95f + 0.1f * r.uni());
  return std::clamp(int(std::lround(t)), FeelLo[feel], FeelHi[feel]);
}

uint8_t arsDefaultLineup(const ArsonistState &s, int feel, uint32_t seed) {
  if (feel != AfIntro) return 0xff;
  // An intro: the drums and the bass wait; now and then (the part's own seed) the drums play their intro groove
  // (toms, the bell, a heartbeat, a march), and with them now and then the bass.
  const uint32_t h = seed ? mix(seed, 0x1d70u) : 0;
  const bool drums = seed && h % 100 < 40, bass = drums && (h >> 8) % 100 < 45;
  uint8_t m = 0;
  for (int t = 0; t < ArsonistTracks; ++t) {
    const int e = s.track[size_t(t)].engine;
    if ((!arsDrumEngine(e) && e != AeBass) || (drums && arsDrumEngine(e)) || (bass && e == AeBass)) m |= uint8_t(1 << t);
  }
  return m;
}

void arsDrawPartType(ArsonistState &s, int riff, int feel, uint32_t seed) {
  if (riff < 0 || riff >= ArsonistRiffs) return;
  ArsRiff &rf = s.riff[size_t(riff)];
  feel = std::clamp(feel, 0, ArsFeels - 1);
  const bool wasIntro = rf.drawn && rf.feel == AfIntro;
  const uint8_t lineup = rf.drawn ? rf.lineup : arsDefaultLineup(s, feel);
  // ANY: the part's own style (kept when it has one; a new part's drawn from the members')
  if (!s.any) rf.style = -1;
  else if (rf.style < 0) rf.style = int8_t(pickRiffStyle(s, seed));
  StyleAs as(riffStyle(s, rf));
  const StyleSpec &sp = spec(s);
  Rng r(mix(seed, uint32_t(riff) + 1));
  int songRoot, songScale, songTempo;
  songKey(s, riff, sp, r, songRoot, songScale, songTempo);
  drawSkeleton(rf, sp, songRoot, songScale, songTempo, r, feel);
  rf.tempo = arsProposedTempo(s, feel, seed);
  rf.seed = mix(seed, 0x5eed);
  rf.drawn = true;
  drawParts(s, rf, r);
  if (feel == AfIntro) introGuitars(s, rf, seed);
  // The tracks playing: as they were, except into or out of an intro (the drums and bass wait, or come in).
  rf.lineup = (feel == AfIntro) != wasIntro ? arsDefaultLineup(s, feel, rf.seed) : lineup;
  ++s.revision;
}

int arsAddPart(ArsonistState &s, int at, int feel, uint32_t seed) {
  if (s.sections() >= ArsonistArrangement) return -1;
  const int riff = freeRiff(s);
  if (riff < 0) return -1;
  s.riff[size_t(riff)] = ArsRiff{};
  if (s.any) s.riff[size_t(riff)].style = int8_t(pickRiffStyle(s, mix(seed, 0x2dd)));
  StyleAs as(riffStyle(s, s.riff[size_t(riff)]));
  if (feel < 0) {   // a type the style plays (not an intro)
    const StyleSpec &sp = spec(s);
    auto w = sp.feel;w[AfIntro] = 0;
    Rng r(mix(seed, 919));feel = r.weighted(w);
  }
  arsDrawPartType(s, riff, feel, seed);
  ArsSection x;x.riff = int8_t(riff);x.repeats = uint8_t(feel == AfIntro ? 2 : s.riff[size_t(riff)].bars >= 8 ? 2 : 4);x.transition = AxFill;
  insertSection(s, at, x);
  ++s.revision;
  return std::clamp(at, 0, s.sections() - 1);
}

int arsDuplicatePart(ArsonistState &s, int row) {
  const int n = s.sections();
  if (row < 0 || row >= n || n >= ArsonistArrangement) return -1;
  const int riff = freeRiff(s);
  if (riff < 0) return -1;
  s.riff[size_t(riff)] = s.riff[size_t(s.song[size_t(row)].riff)];
  ArsSection x = s.song[size_t(row)];x.riff = int8_t(riff);
  insertSection(s, row + 1, x);
  ++s.revision;
  return row + 1;
}

bool arsPastePart(ArsonistState &s, int row, const ArsRiff &rf, const ArsSection &sec) {
  if (row < 0 || row >= s.sections()) return false;
  const int was = s.song[size_t(row)].riff;
  bool shared = false;
  for (int k = 0; k < s.sections(); ++k) shared |= k != row && s.song[size_t(k)].riff == was;
  int riff = was;
  if (riff < 0 || shared) { riff = freeRiff(s); if (riff < 0) return false; }
  s.riff[size_t(riff)] = rf;
  s.song[size_t(row)] = sec;s.song[size_t(row)].riff = int8_t(riff);
  ++s.revision;
  return true;
}

int arsSnapshotRiff(const ArsonistState &sn) {
  return sn.sections() ? std::max(0, int(sn.song[size_t(std::clamp(sn.songRow, 0, sn.sections() - 1))].riff)) : 0;
}
bool arsManualSong(const ArsonistState &s) { return s.manual() && !s.loopRiff && s.planSections() > 0; }
ArsonistState arsPerformance(const ArsonistState &g, int section, int held) {
  ArsonistState p;
  p.master = g.master;p.loop = g.loop;p.mode = g.mode;p.playing = g.playing;p.cue = g.cue;p.cueSection = g.cueSection;
  p.revision = g.revision;p.style = g.style;p.any = g.any;p.tuning = g.tuning;p.keyRoot = g.keyRoot;p.keyScale = g.keyScale;
  p.track = g.track;p.fx = g.fx;p.seed = g.seed;
  const int n = g.planSections();
  const int at = std::clamp(section, 0, std::max(0, n - 1));
  // (build 157) 64 snapshots, 16 riff slots: a snapshot's part goes in the slot of its own number when it can, else
  // the first free one. The rows about to play are placed first (this row, the held one, the one before); a song of
  // more than 16 different snapshots puts its far rows on this row's part, until the feed sends them as they come.
  std::array<int, ArsonistSnapshots> slotOf;slotOf.fill(-1);
  std::array<bool, ArsonistRiffs> used{};
  auto place = [&](int k) {
    if (k < 0 || k >= n) return;
    const int i = g.plan[size_t(k)].riff;
    if (i < 0 || i >= ArsonistSnapshots || !g.snap[size_t(i)] || slotOf[size_t(i)] >= 0) return;
    int slot = i < ArsonistRiffs && !used[size_t(i)] ? i : -1;
    for (int r = 0; r < ArsonistRiffs && slot < 0; ++r) if (!used[size_t(r)]) slot = r;
    if (slot < 0) return;
    const ArsonistState &sn = *g.snap[size_t(i)];
    used[size_t(slot)] = true;slotOf[size_t(i)] = slot;
    p.riff[size_t(slot)] = sn.riff[size_t(std::clamp(arsSnapshotRiff(sn), 0, ArsonistRiffs - 1))];
  };
  place(at);place(held);place(at - 1);
  for (int k = 0; k < n; ++k) place(k);
  for (int k = 0; k < n; ++k) {
    const int i = g.plan[size_t(k)].riff;
    if (i < 0 || i >= ArsonistSnapshots || !g.snap[size_t(i)]) continue;
    p.song[size_t(k)] = g.plan[size_t(k)];
    int slot = slotOf[size_t(i)];
    if (slot < 0) { const int j = g.plan[size_t(at)].riff; slot = j >= 0 && j < ArsonistSnapshots ? slotOf[size_t(j)] : -1; }
    p.song[size_t(k)].riff = int8_t(std::max(0, slot));
  }
  const int i = n ? g.plan[size_t(at)].riff : -1;
  if (i >= 0 && i < ArsonistSnapshots && g.snap[size_t(i)]) {
    const ArsonistState &sn = *g.snap[size_t(i)];
    p.style = sn.style;p.any = sn.any;p.tuning = sn.tuning;p.keyRoot = sn.keyRoot;p.keyScale = sn.keyScale;p.track = sn.track;p.fx = sn.fx;
  }
  p.loopRiff = false;p.cueAtBar = false;p.trackSection = held;
  return p;
}

void arsClearSong(ArsonistState &s, uint32_t seed) {
  for (auto &rf : s.riff) rf = ArsRiff{};
  for (auto &x : s.song) x = ArsSection{};
  arsDrawPartType(s, 0, AfIntro, mix(seed, 10));
  s.song[0] = ArsSection{0, 2, AxFill};
  s.riffSelected = 0;
  ++s.revision;
}

void arsRemovePart(ArsonistState &s, int row) {
  const int n = s.sections();
  if (row < 0 || row >= n || n <= 1) return;
  const int riff = s.song[size_t(row)].riff;
  for (int k = row; k + 1 < ArsonistArrangement; ++k) s.song[size_t(k)] = s.song[size_t(k + 1)];
  s.song[ArsonistArrangement - 1] = ArsSection{};
  if (riff >= 0 && !referenced(s, riff)) s.riff[size_t(riff)] = ArsRiff{};
  ++s.revision;
}

std::string arsPartLabel(const ArsonistState &s, int row) {
  if (row < 0 || row >= s.sections()) return "";
  const int riff = s.song[size_t(row)].riff, feel = s.riff[size_t(riff)].feel;
  // The parts of a type, in the order they first come: INTRO, INTRO B, INTRO C ...
  int seen[ArsonistRiffs], n = 0;
  for (int k = 0; k < s.sections(); ++k) {
    const int r = s.song[size_t(k)].riff;
    if (s.riff[size_t(r)].feel != feel || std::find(seen, seen + n, r) != seen + n) continue;
    if (r == riff) break;
    seen[n++] = r;
  }
  std::string name = arsonistFeelName(feel);
  if (n) name += std::string(" ") + char('A' + std::min(n, 25));
  return name;
}

int arsRiffShown(const ArsonistState &s) {
  const int n = s.sections();
  // (off the SONG page a part loops, playing or not: the gestures act on it; on the SONG, the part playing or chosen)
  if (s.loopRiff && s.riff[size_t(std::clamp(s.riffSelected, 0, ArsonistRiffs - 1))].drawn) return std::clamp(s.riffSelected, 0, ArsonistRiffs - 1);
  const int row = s.playing && s.nowSection >= 0 && s.nowSection < n ? s.nowSection : std::clamp(s.songRow, 0, std::max(0, n - 1));
  return n ? std::max(0, int(s.song[size_t(row)].riff)) : 0;
}

void arsDrawRiff(ArsonistState &s, int riff, uint32_t seed, bool keepSkeleton) {
  if (riff < 0 || riff >= ArsonistRiffs) return;
  ArsRiff &rf = s.riff[size_t(riff)];
  Rng r(mix(seed, uint32_t(riff) + 1));
  if (!keepSkeleton || !rf.drawn || rf.chords.empty()) {
    rf.style = s.any ? int8_t(pickRiffStyle(s, mix(seed, uint32_t(riff) + 0x2dd))) : int8_t(-1);
    StyleAs as(riffStyle(s, rf));
    const StyleSpec &sp = spec(s);
    int songRoot, songScale, songTempo;
    songKey(s, riff, sp, r, songRoot, songScale, songTempo);
    drawSkeleton(rf, sp, songRoot, songScale, songTempo, r);
  }
  rf.seed = mix(seed, 0x5eed);
  rf.drawn = true;
  drawParts(s, rf, r);
  ++s.revision;
}

void drumsAt(ArsonistState &s, const ArsRiff &rf, int track, int feel, float speed, Rng &r, ArsPart &p, bool own);
namespace {
// How much two parts differ: the hits (on the 32nd grid, by pitch or piece) one has and the other hasn't, of all.
float difference(const ArsPart &a, const ArsPart &b) {
  std::set<std::pair<int, int>> x, y;
  for (const auto &n : a.notes) x.insert({int(std::lround(n.start * 2)), n.note});
  for (const auto &n : b.notes) y.insert({int(std::lround(n.start * 2)), n.note});
  int both = 0;for (const auto &k : x) both += int(y.count(k));
  const int all = int(x.size() + y.size()) - both;
  return all ? float(all - both) / float(all) : 0.f;
}
// The same feel played another way, when the feel's own pattern leaves little to draw: the cymbal the groove rides
// (and how often), kicks of the bar's own syncopation added or the off ones taken, ghost notes on the snare.
void regroove(const ArsRiff &rf, Rng &r, ArsPart &p) {
  static const int Cymbals[5] = {AdRide, AdHatClosed, AdHatOpen, AdBell, AdCrash};
  int count[5] = {0, 0, 0, 0, 0};
  for (const auto &n : p.notes) for (int k = 0; k < 5; ++k) if (n.note == Cymbals[k]) ++count[k];
  const int main = int(std::max_element(count, count + 5) - count);
  int to = r.range(0, 3);if (to >= main) ++to;
  const int density = r.range(0, 2);   // 0: as it was, 1: quarters only, 2: sixteenths
  const int bar = rf.bar();const float end = float(rf.steps());
  std::vector<ArsNote> out;
  for (auto n : p.notes) {
    if (count[main] && n.note == Cymbals[main]) {
      n.note = uint8_t(Cymbals[to]);
      if (density == 1 && std::fmod(n.start, 4.f) != 0.f) continue;
      if (density == 2 && std::fmod(n.start, 2.f) == 0.f && n.start + 1 < end) { ArsNote m = n; m.start += 1; m.vel = uint8_t(std::max(40, n.vel - 22)); out.push_back(m); }
    }
    if (n.note == AdKick && std::fmod(n.start, 4.f) != 0.f && r.chance(0.5f)) continue;
    out.push_back(n);
  }
  const uint32_t kicks = euclid(r.range(2, 5), bar, r.range(1, bar - 1)), ghosts = euclid(r.range(1, 3), bar, r.range(0, bar - 1));
  for (int b = 0; b * bar < int(end); ++b)
    for (int st = 0; st < bar; ++st) {
      const float t = float(b * bar + st);
      if (t >= end) break;
      if (kicks >> st & 1) out.push_back(drum(t, AdKick, 96));
      if ((ghosts >> st & 1) && st % 4) out.push_back(drum(t, AdSnare, 48 + r.range(0, 10)));
    }
  p.notes = out;sortPart(p);
}
} // namespace

void arsDrawPart(ArsonistState &s, int riff, int track, uint32_t seed) {
  if (riff < 0 || riff >= ArsonistRiffs || track < 0 || track >= ArsonistTracks || !s.riff[size_t(riff)].drawn) return;
  ArsRiff &rf = s.riff[size_t(riff)];
  const ArsPart was = rf.part[size_t(track)];
  // A new part in the part's type, clearly not the one before: the best of a few draws; the drums, when their feel
  // leaves little to draw, played another way. (Drums drawn in a feel of their own keep it, and their pace.)
  const bool drums = arsDrumEngine(s.track[size_t(track)].engine);
  const int ownFeel = drums ? feelOfDrumKind(was.kind) : -1;
  const bool keepFeel = drums && ownFeel >= 0 && (was.speed != 1 || ownFeel != rf.feel) && !was.notes.empty();
  ArsPart best = was;float bestScore = -1;
  for (uint32_t k = 0; k < 12; ++k) {
    Rng r(mix(seed, k * 31 + uint32_t(track)));
    if (keepFeel) { ArsPart np; drumsAt(s, rf, track, ownFeel, was.speed, r, np, true); rf.part[size_t(track)] = np; }
    else drawPartIn(s, rf, track, r);
    const ArsPart &np = rf.part[size_t(track)];
    const float sc = np.notes.empty() && was.notes.empty() ? 0.f : difference(np, was);
    if (sc > bestScore) { best = np; bestScore = sc; }
    if (sc >= 0.35f) break;
  }
  if (drums && bestScore < 0.35f && !best.notes.empty()) {
    for (uint32_t k = 0; k < 8 && bestScore < 0.35f; ++k) {
      Rng r(mix(seed, 0x9e37u + k));ArsPart np = best;regroove(rf, r, np);
      const float sc = difference(np, was);if (sc > bestScore) { best = np; bestScore = sc; }
    }
  }
  rf.part[size_t(track)] = best;
  // The rhythm changed: the parts that answer it (a second rhythm, the lead's harmony, the bass that follows) too.
  if (s.track[size_t(track)].engine == AeRhythm && firstRhythm(s) == track)
    for (int k = 0; k < ArsonistTracks; ++k) {
      if (k == track) continue;
      int kind = rf.part[size_t(k)].kind;
      if (kind == ApLeadHarmony || kind == ApLeadOctave || kind == ApBassFollow || s.track[size_t(k)].engine == AeRhythm) {
        Rng r(mix(seed, uint32_t(k) + 900));drawPartIn(s, rf, k, r, kind);
      }
    }
  ++s.revision;
}

namespace {
// The speed a drum feel plays at over a part: the power of two nearest its own tempo's ratio to the part's (a blast
// over a 90 BPM intro: 2x), the drums' tempo kept between 40 and 300.
float speedFor(const ArsonistState &s, const ArsRiff &rf, int feel, uint32_t seed) {
  const double want = std::log2(std::max(1.0, double(arsProposedTempo(s, feel, seed))) / double(std::max(1, rf.tempo)));
  float best = 1;
  for (float c : {0.5f, 1.f, 2.f, 4.f}) if (std::fabs(std::log2(double(c)) - want) < std::fabs(std::log2(double(best)) - want)) best = c;
  while (float(rf.tempo) * best > 300 && best > 0.5f) best *= 0.5f;
  while (float(rf.tempo) * best < 40 && best < 4) best *= 2;
  return best;
}
} // namespace
// A drum part in `feel` at `speed`: drawn over a part as many times longer (its own tempo), then written on the part's
// grid, squeezed (or stretched) to fill it exactly.
void drumsAt(ArsonistState &s, const ArsRiff &rf, int track, int feel, float speed, Rng &r, ArsPart &p, bool own) {
  StyleAs as(memberStyle(s, track));
  const StyleSpec &sp = spec(s);
  ArsRiff v = rf;
  v.bars = std::max(1, int(std::ceil(float(rf.bars) * speed - 1e-4f)));v.tempo = std::clamp(int(std::lround(float(rf.tempo) * speed)), 20, 400);v.feel = feel;
  if (s.track[size_t(track)].engine == AeFmDrums) fmDrumPart(v, sp, r, p, own); else drumPart(v, sp, r, p, feel);
  const float end = float(rf.steps());
  for (auto &n : p.notes) { n.start /= speed; n.length /= speed; }
  p.notes.erase(std::remove_if(p.notes.begin(), p.notes.end(), [&](const ArsNote &n) { return n.start >= end - 1e-4f; }), p.notes.end());
  p.speed = speed;
  sortPart(p);
}

namespace {
// Every kind of part an engine plays but the drums' (theirs are feels), in the order the PART knob steps through.
std::vector<int> engineKinds(int engine) {
  switch (engine) {
    case AeRhythm: return {RhythmKind, RhythmKind + 19};
    case AeLead: return {ApLeadMelody, ApLeadHarmony, ApLeadOctave, ApLeadBends, ApArpeggio, ApChime, ApLine, ApRinging};
    case AeBass: return {ApBassRoots, ApBassFollow, ApBassMelody, ApBassHigh, ApBassOctaves, ApBassDub};
    case AeOrchestra: return {ApPad, ApArp, ApMelody, ApSynthDrone, ApStabs, ApOneFinger};
    default: return {SynthKind + 1, SynthKind + 12};   // (not TACET)
  }
}
} // namespace
void arsDrawAnyPart(ArsonistState &s, int riff, int track, uint32_t seed) {
  if (riff < 0 || riff >= ArsonistRiffs || track < 0 || track >= ArsonistTracks || !s.riff[size_t(riff)].drawn) return;
  ArsRiff &rf = s.riff[size_t(riff)];ArsPart &p = rf.part[size_t(track)];
  const int engine = s.track[size_t(track)].engine;
  if (engine == AeOff) return;
  Rng r(mix(seed, 0xa11u + uint32_t(track)));
  const int was = p.kind;
  if (arsDrumEngine(engine)) {
    int feel = r.range(0, ArsFeels - 1);
    for (int k = 0; k < 8 && DrumKindOf[feel] == was; ++k) feel = r.range(0, ArsFeels - 1);
    drumsAt(s, rf, track, feel, speedFor(s, rf, feel, mix(seed, 7)), r, p, true);
  } else {
    // every kind the engine plays (whatever the style or the part's type)
    const std::vector<int> kinds = engineKinds(engine);
    int kind = kinds[size_t(r.range(0, int(kinds.size()) - 1))];
    for (int k = 0; k < 8 && kind == was && kinds.size() > 1; ++k) kind = kinds[size_t(r.range(0, int(kinds.size()) - 1))];
    drawPartIn(s, rf, track, r, kind, true);
  }
  rf.lineup = uint8_t(rf.lineup | (1u << track));
  ++s.revision;
}
// ------------------------------------------------------------------------------------------------ a member's GENRE, STYLE and PART
// On the TRACK page and in the seats of PARLIAMENT and ORCHESTRA: GENRE, STYLE and PART, and the draws from any of them, the same for every engine. A drum
// member's PART is a feel, at its own pace; any other's a kind of part, drawn with a feel of the style's own (a
// seat's loop is always an intro; a band's part has its type) and, when no other member plays notes, over chords of the style's.
namespace {
bool answersRhythm(int kind) { return kind == ApLeadHarmony || kind == ApLeadOctave || kind == ApBassFollow; }
bool rhythmPlays(const ArsonistState &s, const ArsRiff &rf, int track) {   // (a rhythm guitar for this member to answer)
  const int k = firstRhythm(s);
  return k >= 0 && k != track && !rf.part[size_t(k)].notes.empty();
}
// The kind a style's recipe gives a lead or an orchestra among those it can play here (-1: none). (The other engines
// go by drawPartIn's own choice.)
int recipeKind(const StyleSpec &sp, int style, int engine, bool rhythm, Rng &r) {
  if (engine == AeLead) {
    if (GenreOf[style] == AgPostPunk) { static const int K[3] = {ApLine, ApRinging, ApChime}; return K[r.weighted(std::array<float, 3>{{0.45f, 0.2f, 0.15f}})]; }
    if (GenreOf[style] == AgPostMetal && r.chance(0.45f)) return ApArpeggio;
    std::array<float, 5> w = sp.lead;w[0] = 0;
    if (!rhythm) w[2] = w[3] = 0;
    float all = 0;for (float x : w) all += x;
    return all > 0 ? int(LeadKind[r.weighted(w)]) : -1;
  }
  std::array<float, 12> w = sp.synth;float all = 0;
  const std::vector<int> can = engineKinds(engine);
  for (size_t k = 0; k < w.size(); ++k) { if (std::find(can.begin(), can.end(), int(SynthKind[k])) == can.end()) w[k] = 0; all += w[k]; }
  return all > 0 ? int(SynthKind[r.weighted(w)]) : -1;
}
// The member's part in its style: of `kind`, or (-1) one the style's recipe gives it, another than it played when there
// is one. Clearly not the notes it had: the best of a few draws. False: the recipe has nothing for it here.
bool playIn(ArsonistState &s, ArsRiff &rf, int track, int kind, uint32_t seed) {
  const ArsTrack &t = s.track[size_t(track)];
  const int style = arsTrackStyle(s, track), engine = t.engine;const StyleSpec &sp = Spec[style];
  bool company = false, harmony = false;   // (others play; others play notes: the chords are then the loop's)
  for (int k = 0; k < ArsonistTracks; ++k)
    if (const int e = s.track[size_t(k)].engine; k != track && e != AeOff) { company = true; harmony |= !arsDrumEngine(e); }
  const bool rhythm = rhythmPlays(s, rf, track);
  const ArsPart was = rf.part[size_t(track)];
  ArsPart best;std::vector<ArsChord> chords;float bestScore = -1;
  ArsRiff v = rf;
  for (uint32_t k = 0; k < 64 && (k < 32 || bestScore < 0); ++k) {
    Rng r(mix(seed, 0x3f1u + k * 31 + uint32_t(track)));
    v.feel = r.weighted(sp.feel);
    if (harmony && k < 16 && rf.feel != AfIntro && sp.feel[size_t(rf.feel)] > 0) v.feel = rf.feel;   // (in a band: the part's own type, when the style plays it)
    v.seed = k == 0 && company ? rf.seed : mix(seed, 0x77u + k);   // (its rhythm locked to the loop's drums first)
    if (!harmony) drawChords(v, sp, r);
    const bool synth = engine == AeObrador || engine == AeHive;   // (a style that mostly leaves them out: what it does give them)
    const int want = kind >= 0 ? kind : engine == AeLead || engine == AeOrchestra || (synth && k >= 16) ? recipeKind(sp, style, engine, rhythm, r) : -1;
    if (kind < 0 && want < 0 && (engine == AeLead || engine == AeOrchestra)) continue;
    drawPartIn(s, v, track, r, want, true);
    const ArsPart &p = v.part[size_t(track)];
    if (p.notes.empty() || (kind < 0 && !rhythm && answersRhythm(p.kind))) continue;
    const float d = difference(p, was);
    const bool other = kind < 0 && p.kind != was.kind;
    if (const float sc = d + (other ? 1.f : 0.f); sc > bestScore) { best = p; chords = v.chords; bestScore = sc; }
    if (kind < 0 ? other : d >= 0.35f) break;
  }
  if (bestScore < 0) return false;
  rf.part[size_t(track)] = best;rf.chords = chords;
  // (the first rhythm guitar's riff changed: the parts that answer it follow)
  if (engine == AeRhythm && firstRhythm(s) == track)
    for (int k = 0; k < ArsonistTracks; ++k)
      if (k != track && s.track[size_t(k)].engine != AeOff && answersRhythm(rf.part[size_t(k)].kind)) { Rng r(mix(seed, uint32_t(k) + 900)); drawPartIn(s, rf, k, r, rf.part[size_t(k)].kind, true); }
  rf.lineup = uint8_t(rf.lineup | (1u << track));
  ++s.revision;
  return true;
}
// The member's STYLE chosen: its own from now on, whatever the session's is (the session's again: it follows it).
void setStyle(ArsonistState &s, int track, int style) {
  ArsTrack &t = s.track[size_t(track)];
  t.style = std::clamp(style, 0, ArsonistStyles - 1);t.own = !s.any && t.style != s.style;
}
bool memberThere(const ArsonistState &s, int riff, int track) {
  return riff >= 0 && riff < ArsonistRiffs && track >= 0 && track < ArsonistTracks && s.riff[size_t(riff)].drawn && s.track[size_t(track)].engine != AeOff;
}
} // namespace

int arsMemberPart(const ArsonistState &s, int riff, int track) {
  if (riff < 0 || riff >= ArsonistRiffs || track < 0 || track >= ArsonistTracks) return 0;
  const ArsRiff &rf = s.riff[size_t(riff)];const int kind = rf.part[size_t(track)].kind;
  if (!arsDrumEngine(s.track[size_t(track)].engine)) return kind;
  const int f = feelOfDrumKind(kind);
  return f >= 0 ? f : std::clamp(rf.feel, 0, ArsFeels - 1);
}
std::vector<int> arsMemberParts(const ArsonistState &s, int riff, int track) {
  std::vector<int> v;
  if (!memberThere(s, riff, track)) return v;
  if (arsDrumEngine(s.track[size_t(track)].engine)) { int f = AfBlast; do { v.push_back(f); f = arsNextFeel(f, 1); } while (f != AfBlast); return v; }
  v = engineKinds(s.track[size_t(track)].engine);
  if (!rhythmPlays(s, s.riff[size_t(riff)], track)) v.erase(std::remove_if(v.begin(), v.end(), answersRhythm), v.end());
  return v;
}
bool arsMemberIn(ArsonistState &s, int riff, int track, int style, int part, uint32_t seed) {
  if (!memberThere(s, riff, track)) return false;
  ArsRiff &rf = s.riff[size_t(riff)];ArsTrack &mine = s.track[size_t(track)];const int was = mine.style;const bool wasOwn = mine.own;
  setStyle(s, track, style);
  if (arsDrumEngine(s.track[size_t(track)].engine)) {
    const int feel = std::clamp(part, 0, ArsFeels - 1);
    Rng r(mix(seed, 0xd2u + uint32_t(track)));
    drumsAt(s, rf, track, feel, speedFor(s, rf, feel, mix(seed, 7)), r, rf.part[size_t(track)], true);
    rf.lineup = uint8_t(rf.lineup | (1u << track));
    ++s.revision;
    return true;
  }
  const std::vector<int> can = engineKinds(s.track[size_t(track)].engine);   // (a member that was silent: a part of the style's)
  if (playIn(s, rf, track, std::find(can.begin(), can.end(), part) == can.end() ? -1 : part, seed)) return true;
  mine.style = was;mine.own = wasOwn;
  return false;
}
bool arsMemberAnew(ArsonistState &s, int riff, int track, uint32_t seed, bool sound) {
  if (!memberThere(s, riff, track)) return false;
  Rng r(mix(seed, 0xa7u + uint32_t(track)));
  ArsTrack &t = s.track[size_t(track)];const ArsTrack keep = t;
  const bool drums = arsDrumEngine(t.engine);const int wasStyle = arsTrackStyle(s, track), wasPart = arsMemberPart(s, riff, track);
  for (uint32_t tries = 0; tries < 16; ++tries) {
    int style = r.range(0, ArsonistStyles - 1);
    for (int k = 0; k < 8 && style == wasStyle; ++k) style = r.range(0, ArsonistStyles - 1);
    setStyle(s, track, style);
    if (sound) {   // (a sound for the style; its LFOS and its sends are the performer's)
      arsDrawSound(s, track, mix(seed, 3 + tries * 16));
      t.lfo = keep.lfo;t.lfoDiv = keep.lfoDiv;t.mod = keep.mod;t.lfoOff = keep.lfoOff;t.delay = keep.delay;t.reverb = keep.reverb;
    }
    if (drums) {
      int feel = r.range(0, ArsFeels - 1);
      for (int k = 0; k < 8 && feel == wasPart; ++k) feel = r.range(0, ArsFeels - 1);
      return arsMemberIn(s, riff, track, style, feel, mix(seed, 5));
    }
    if (playIn(s, s.riff[size_t(riff)], track, -1, mix(seed, 5 + tries * 16))) return true;   // (else a style with nothing for it: another)
  }
  t = keep;
  return false;
}
bool arsMemberAnyPart(ArsonistState &s, int riff, int track, uint32_t seed) {
  if (!memberThere(s, riff, track)) return false;
  if (!arsDrumEngine(s.track[size_t(track)].engine)) return playIn(s, s.riff[size_t(riff)], track, -1, seed);
  arsDrawAnyPart(s, riff, track, seed);
  return true;
}
bool arsMemberPattern(ArsonistState &s, int riff, int track, uint32_t seed) {
  if (!memberThere(s, riff, track)) return false;
  if (!arsDrumEngine(s.track[size_t(track)].engine)) return arsMemberIn(s, riff, track, arsTrackStyle(s, track), arsMemberPart(s, riff, track), seed);
  arsDrawPart(s, riff, track, seed);
  return true;
}
const char *arsMemberKnobName(int k) { static const char *const n[] = {"GENRE", "STYLE", "PART"}; return n[std::clamp(k, 0, ArsMemberKnobs - 1)]; }
std::string arsMemberKnobText(const ArsonistState &s, int riff, int track, int k) {
  const int style = arsTrackStyle(s, track);
  if (k == 0) return arsonistGenreName(arsonistGenreOf(style));
  if (k == 1) return arsonistStyleName(style);
  if (riff < 0 || riff >= ArsonistRiffs || track < 0 || track >= ArsonistTracks) return "-";
  return arsPartText(s.riff[size_t(riff)].part[size_t(track)]);
}
bool arsMemberKnobStep(ArsonistState &s, int riff, int track, int k, int d, uint32_t seed) {
  int style = arsTrackStyle(s, track), part = arsMemberPart(s, riff, track);
  d = d < 0 ? -1 : 1;
  if (k == 0) { const int g = (arsonistGenreOf(style) + d + ArsonistGenres) % ArsonistGenres; style = arsonistGenreStyle(g, 0); }
  else if (k == 1) { const int g = arsonistGenreOf(style), n = arsonistGenreStyles(g); style = arsonistGenreStyle(g, (arsonistStyleInGenre(style) + d + n) % n); }
  else {
    const std::vector<int> parts = arsMemberParts(s, riff, track);const int n = int(parts.size());
    if (!n) return false;
    const auto at = std::find(parts.begin(), parts.end(), part);
    part = at == parts.end() ? parts[size_t(d > 0 ? 0 : n - 1)] : parts[size_t((int(at - parts.begin()) + d + n) % n)];
  }
  return arsMemberIn(s, riff, track, style, part, seed);
}
std::string arsPartText(const ArsPart &p) {
  std::string n = arsonistPartName(p.kind);
  if (p.speed > 3.9f) n += " 4X"; else if (p.speed > 1.9f) n += " 2X"; else if (p.speed < 0.9f) n += " HALF";
  return n;
}

void arsVaryPart(ArsonistState &s, int riff, int track, uint32_t seed) {
  if (riff < 0 || riff >= ArsonistRiffs || track < 0 || track >= ArsonistTracks || !s.riff[size_t(riff)].drawn) return;
  ArsRiff &rf = s.riff[size_t(riff)];ArsPart &p = rf.part[size_t(track)];
  Rng r(mix(seed, 4242 + uint32_t(track)));
  StyleAs as(memberStyle(s, track));
  const StyleSpec &sp = spec(s);
  int engine = s.track[size_t(track)].engine;
  if (engine == AeDrums || engine == AeFmDrums) {
    // The same feel (the part's own, at its own speed): the cymbal changed, kicks added or taken, a new fill.
    ArsPart np;
    if (p.speed != 1) { const int f = feelOfDrumKind(p.kind); drumsAt(s, rf, track, f >= 0 ? f : rf.feel, p.speed, r, np, true); }
    else if (engine == AeFmDrums) fmDrumPart(rf, sp, r, np);
    else { const int f = feelOfDrumKind(p.kind); drumPart(rf, sp, r, np, f >= 0 ? f : rf.feel); }
    for (auto &n : np.notes) if (n.note == AdKick && r.chance(0.12f)) n.vel = uint8_t(std::max(30, n.vel - 40));
    p = np;
  } else if (engine == AeRhythm || engine == AeLead || engine == AeBass) {
    // Picks turned to mutes, rests, octave jumps on the last chord; the shape of the part stays.
    float last = rf.chords.empty() ? 0 : rf.chords.back().start;
    for (auto &n : p.notes) {
      if (r.chance(0.08f)) n.artic = n.artic == AaPalm ? AaPick : AaPalm;
      if (n.start >= last && n.string >= 0 && n.string < 5 && r.chance(0.3f)) {
        int up = n.note + 12, f = up - ArsGuitarOpen[std::min<int>(n.string, 5)];
        if (engine != AeBass && f <= ArsFrets) { n.note = uint8_t(up); n.fret = int8_t(f); }
      }
    }
    if (!p.notes.empty() && r.chance(0.5f)) {   // a beat left out near the end (a stop the drums play through)
      float gap = float(rf.steps() - 4 * r.range(1, 2));
      p.notes.erase(std::remove_if(p.notes.begin(), p.notes.end(), [&](const ArsNote &n) { return n.start >= gap && n.start < gap + 2; }), p.notes.end());
    }
  } else {
    Rng q(mix(seed, 99));drawPartIn(s, rf, track, q, p.kind);
  }
  ++s.revision;
}

namespace {
int vapOfRole(int role, Rng &r) {
  int pick[32], n = 0;
  for (int k = 0; k < arsVapRecipes() && n < 32; ++k) if (arsVapRecipeRole(k) == role) pick[n++] = k;
  return n ? pick[r.range(0, n - 1)] : 0;
}
// A member's place in the genre's mix: its LEVEL, and the drum kit's room mics. No sends: there is no master reverb
// or delay (owner, build 149), the band is dry. Industrial's kit is close-miked; krautrock and sludge play in a room.
void applyMix(const ArsonistState &s, ArsTrack &t, Rng &r) {
  t.reverb = 0;t.delay = 0;
  if (t.engine == AeOff) return;
  //                                                RHYTHM  LEAD   BASS   DRUMS  OBRADOR HIVE  ORCH   VAP    FM
  static const float Level[ArsonistGenres][9] = {{0.75f, 0.60f, 0.68f, 0.75f, 0.50f, 0.50f, 0.55f, 0.55f, 0.60f},    // black metal
                                                 {0.78f, 0.62f, 0.74f, 0.72f, 0.50f, 0.50f, 0.56f, 0.55f, 0.60f},    // doom
                                                 {0.78f, 0.62f, 0.78f, 0.75f, 0.45f, 0.45f, 0.50f, 0.55f, 0.60f},    // sludge
                                                 {0.72f, 0.55f, 0.72f, 0.70f, 0.52f, 0.52f, 0.50f, 0.68f, 0.74f},    // industrial
                                                 {0.62f, 0.60f, 0.76f, 0.70f, 0.60f, 0.58f, 0.62f, 0.62f, 0.62f},    // krautrock
                                                 {0.76f, 0.58f, 0.74f, 0.74f, 0.52f, 0.52f, 0.54f, 0.55f, 0.62f},    // post-metal
                                                 {0.62f, 0.60f, 0.78f, 0.70f, 0.56f, 0.56f, 0.56f, 0.64f, 0.72f}};   // post-punk
  const int g = genreOf(s), e = std::clamp(t.engine, 0, 8);
  t.level = Level[g][e];
  if (t.engine == AeDrums) {
    if (g == AgIndustrial) t.room = 0.08f + 0.17f * r.uni();
    else if (g == AgKraut) t.room = 0.35f + 0.2f * r.uni();
    else if (g == AgSludge) t.room = 0.4f + 0.25f * r.uni();
    else if (g == AgPostMetal) t.room = 0.45f + 0.3f * r.uni();   // (a big room: the peak)
    else if (g == AgPostPunk) t.room = 0.3f + 0.3f * r.uni();
  }
  if (t.engine == AeDrums && styleOf(s) == AsStatic) t.tightness = 0.97f;   // (cold wave's drummer is the machine)
  if (t.engine == AeRhythm && g == AgPostPunk) { t.doubled = r.chance(0.35f); t.mute = 0.2f + 0.3f * r.uni(); }
  if (t.engine == AeRhythm && g == AgIndustrial) { t.tightness = 0.93f + 0.06f * r.uni(); t.dynamics = 0.1f + 0.1f * r.uni(); t.mute = 0.6f + 0.3f * r.uni(); }
  if (t.engine == AeRhythm && g == AgKraut) t.doubled = r.chance(0.5f);
}
// The tuning the style plays in (the heavier tune down).
void styleTuning(ArsonistState &s, Rng &r) {
  switch (s.style) {
    case AsMire: s.tuning = r.pick3(AtC, AtB, AtD); break;
    case AsFuneral: s.tuning = r.chance(0.5f) ? AtB : AtC; break;
    case AsPyre: s.tuning = r.pick3(AtD, AtC, AtEb); break;
    case AsFoundry: case AsRust: s.tuning = r.pick3(AtD, AtB, AtC); break;
    case AsPiston: s.tuning = r.pick3(AtD, AtC, AtB); break;
    case AsVoid: case AsOrbit: s.tuning = r.pick3(AtE, AtEb, AtD); break;
    case AsMotor: s.tuning = r.chance(0.7f) ? AtE : AtEb; break;
    case AsTide: case AsMonolith: case AsFracture: s.tuning = r.pick3(AtD, AtC, AtB); break;
    case AsPrism: s.tuning = r.pick3(AtE, AtD, AtEb); break;
    case AsGrey: case AsCrypt: case AsStatic: case AsSplinter: s.tuning = r.chance(0.85f) ? AtE : AtEb; break;
    default: s.tuning = r.chance(0.8f) ? AtE : AtEb; break;
  }
}
} // namespace

void arsDrawSound(ArsonistState &s, int track, uint32_t seed) {
  if (track < 0 || track >= ArsonistTracks) return;
  ArsTrack &t = s.track[size_t(track)];
  StyleAs as(memberStyle(s, track));   // (ANY: the member's own style)
  const int st = styleOf(s);
  Rng r(mix(seed, 555 + uint32_t(track)));
  t.seed = seed;
  arsClearLfos(t);   // (a new sound starts without LFOS: they are the player's)
  const int g = genreOf(s);
  switch (t.engine) {
    case AeRhythm: t.rig = rigDraw(RrRhythm, st, mix(seed, 1)); t.doubled = !r.chance(0.1f); t.tightness = 0.55f + 0.4f * r.uni(); t.mute = 0.3f + 0.6f * r.uni(); break;
    case AeLead: t.rig = rigDraw(RrLead, st, mix(seed, 2)); t.doubled = r.chance(0.25f); t.tightness = 0.5f + 0.4f * r.uni(); break;
    case AeBass: t.rig = rigDraw(RrBass, st, mix(seed, 3)); t.doubled = false; t.tightness = 0.6f + 0.3f * r.uni(); break;
    case AeDrums: t.kit = r.range(0, ArsonistKits - 1); t.room = (st == AsHunger || st == AsAshen) ? 0.55f + 0.35f * r.uni() : 0.3f + 0.4f * r.uni();
      t.tightness = spec(s).tight; break;
    case AeFmDrums: t.synthSeed = mix(seed, 12); t.tightness = 1; break;
    case AeObrador: { static const int Dark[] = {1, 3, 5, 15, 19, 11, 13}; t.recipe = Dark[r.range(0, 6)]; t.synthSeed = mix(seed, 9); t.rig = rigDraw(RrSynth, st, mix(seed, 4)); break; }
    case AeHive: {   // a recipe whose line suits the band: a drone, a pad, a texture, a lead or metal
      int dark[64], n = 0;
      for (int k = 0; k < granola_synth_recipes() && n < 64; ++k) {
        const int st = granola_synth_recipe_style(k);
        if (g == AgIndustrial ? st == GsyTexture || st == GsyMetal : st == GsyDrone || st == GsyPad || st == GsyTexture || st == GsyLead || st == GsyMetal) dark[n++] = k;
      }
      t.recipe = n ? dark[r.range(0, n - 1)] : 0;
      t.synthSeed = mix(seed, 10); t.rig = rigDraw(RrSynth, st, mix(seed, 5)); break;
    }
    case AeVap: {   // a recipe whose role the genre leans on: basses and pulses for the machine, arpeggios for krautrock
      // (bass, arpeggio, lead, pad, noise: industrial leans on basses and noises, an arpeggio rarely)
      std::array<float, 5> w = g == AgIndustrial ? std::array<float, 5>{{0.4f, 0.06f, 0.04f, 0.15f, 0.35f}}
                             : g == AgKraut ? std::array<float, 5>{{0.2f, 0.45f, 0.15f, 0.2f, 0}}
                             : st == AsVoid ? std::array<float, 5>{{0.3f, 0.45f, 0.1f, 0.15f, 0}}
                             : g == AgPostPunk ? std::array<float, 5>{{0.35f, 0, 0.3f, 0.35f, 0}}
                             : g == AgPostMetal ? std::array<float, 5>{{0.1f, 0.2f, 0.1f, 0.5f, 0.1f}} : std::array<float, 5>{{0.2f, 0.35f, 0.15f, 0.3f, 0}};
      const int role = r.weighted(w);
      t.recipe = vapOfRole(role, r);
      t.synthSeed = mix(seed, 11);t.rig = rigDraw(RrSynth, st, mix(seed, 6));
      break;
    }
    case AeOrchestra: {
      std::array<float, ArsOrchestras> w{{0.3f, 0.2f, 0.12f, 0.14f, 0.08f, 0.16f}};
      if (st == AsAshen) w = {{0.2f, 0.3f, 0.05f, 0.2f, 0.05f, 0.2f}};
      if (st == AsMarch) w = {{0.15f, 0.15f, 0.1f, 0.3f, 0.2f, 0.1f}};
      if (g == AgKraut) w = {{0.05f, 0.1f, 0, 0.75f, 0, 0.1f}};
      if (st == AsPyre) w = {{0.15f, 0.15f, 0, 0.6f, 0, 0.1f}};
      if (g == AgPostMetal) w = {{0.25f, 0.35f, 0.1f, 0.05f, 0.05f, 0.2f}};
      if (g == AgPostPunk) w = {{0.1f, 0.4f, 0, 0.4f, 0, 0.1f}};
      t.recipe = r.weighted(w);break;
    }
    default: break;
  }
  // PLAY MODE: now and then the OBRADOR or HIVE played as a cloud of grains (each genre its own share and cloud).
  t.granular = false;
  if (t.engine == AeObrador || t.engine == AeHive) {
    static const float Share[ArsonistGenres] = {0.3f, 0.4f, 0.3f, 0.35f, 0.45f, 0.5f, 0.2f};   // BLACK DOOM SLUDGE INDUSTRIAL KRAUT POST-METAL POST-PUNK
    if (r.chance(Share[std::clamp(g, 0, ArsonistGenres - 1)])) { t.granular = true; arsDrawGrains(s, track, mix(seed, 0x6a1u)); }
  }
  applyMix(s, t, r);
  ++s.revision;
}

void arsDrawGrains(ArsonistState &s, int track, uint32_t seed) {
  if (track < 0 || track >= ArsonistTracks) return;
  ArsTrack &t = s.track[size_t(track)];
  StyleAs as(memberStyle(s, track));
  Rng r(mix(seed, 0x9a17u + uint32_t(track)));
  auto in = [&](float lo, float hi) { return lo + (hi - lo) * r.uni(); };
  auto &v = t.grain;
  // (POSITION, SIZE, DENSITY, SPRAY, SHAPE, HARMONY, PITCH 0.5 = in tune, DRY)
  const float up12 = 0.5f + 12.f / 48.f, down12 = 0.5f - 12.f / 48.f, up7 = 0.5f + 7.f / 48.f;
  switch (genreOf(s)) {
    case AgBlack:   // a frozen blizzard: long smooth grains strewn far back, fifths and octaves, now and then an octave up
      v = {{in(0.2f, 0.6f), in(0.6f, 0.82f), in(0.45f, 0.7f), in(0.35f, 0.7f), in(0.0f, 0.3f), in(0.3f, 0.65f), r.chance(0.3f) ? up12 : 0.5f, r.chance(0.3f) ? in(0.1f, 0.3f) : 0.f}};
      break;
    case AgDoom:    // a slow fog: very long grains, sparse, far back, now and then an octave down
      v = {{in(0.3f, 0.8f), in(0.75f, 0.92f), in(0.3f, 0.5f), in(0.4f, 0.8f), in(0.0f, 0.25f), in(0.1f, 0.35f), r.chance(0.35f) ? down12 : 0.5f, r.chance(0.3f) ? in(0.15f, 0.35f) : 0.f}};
      break;
    case AgSludge:  // a smear: medium flat grains, scattered, the dry note under it
      v = {{in(0.1f, 0.5f), in(0.5f, 0.72f), in(0.45f, 0.65f), in(0.4f, 0.75f), in(0.45f, 0.65f), in(0.05f, 0.3f), r.chance(0.25f) ? down12 : 0.5f, in(0.1f, 0.4f)}};
      break;
    case AgIndustrial:   // machinery: short struck grains, dense, close to now, thrown up and down the keyboard
      v = {{in(0.0f, 0.25f), in(0.15f, 0.45f), in(0.65f, 0.9f), in(0.05f, 0.4f), in(0.6f, 1.0f), in(0.0f, 0.5f), r.chance(0.5f) ? in(0.2f, 0.8f) : 0.5f, r.chance(0.4f) ? in(0.1f, 0.3f) : 0.f}};
      break;
    case AgPostMetal:   // a tide: long round grains swelling far behind the notes, octaves and fifths, the dry note under it
      v = {{in(0.35f, 0.85f), in(0.65f, 0.88f), in(0.5f, 0.75f), in(0.3f, 0.6f), in(0.05f, 0.35f), in(0.35f, 0.75f), r.chance(0.35f) ? up12 : r.chance(0.2f) ? down12 : 0.5f, in(0.15f, 0.45f)}};
      break;
    case AgPostPunk:    // a cold chorus: short round grains near now, a little sprayed, in tune, the dry note in front
      v = {{in(0.0f, 0.2f), in(0.3f, 0.55f), in(0.6f, 0.85f), in(0.1f, 0.35f), in(0.1f, 0.4f), in(0.0f, 0.3f), 0.5f, in(0.35f, 0.6f)}};
      break;
    default:        // KRAUT / SPACE: a shimmer: medium round grains, dense, in harmony, an octave or a fifth up now and then
      v = {{in(0.1f, 0.5f), in(0.45f, 0.68f), in(0.55f, 0.8f), in(0.2f, 0.5f), in(0.15f, 0.45f), in(0.45f, 0.85f), r.chance(0.25f) ? up12 : r.chance(0.2f) ? up7 : 0.5f, r.chance(0.35f) ? in(0.1f, 0.3f) : 0.f}};
      break;
  }
  ++s.revision;
}

void arsDrawBand(ArsonistState &s, uint32_t seed) {
  Rng r(mix(seed, 0xba4d));
  constexpr int A = AeRhythm, L = AeLead, B = AeBass, D = AeDrums, O = AeObrador, H = AeHive, C = AeOrchestra, V = AeVap, F = AeFmDrums, X = AeOff;
  using Band = std::array<int, ArsonistTracks>;
  static const std::vector<Band> Bands[ArsonistStyles] = {
      {{A, A, L, B, D, O, X, X}, {A, L, B, D, O, C, X, X}, {A, A, L, B, D, X, X, X}},   // HUNGER
      {{A, A, L, B, D, C, O, X}, {A, A, L, B, D, H, X, X}},                             // FROST
      {{A, A, L, B, D, C, O, H}, {A, A, L, B, D, C, C, O}},                             // NIGHTSIDE
      {{A, A, L, B, D, C, O, H}, {A, L, B, D, O, H, C, X}},                             // ASHEN
      {{A, A, L, B, D, C, O, X}, {A, A, L, B, D, C, X, X}},                             // MARCH
      {{A, A, L, B, D, X, X, X}, {A, A, L, B, D, H, X, X}, {A, A, B, D, V, X, X, X}},   // MIRE
      {{A, A, L, B, D, V, H, O}, {A, A, L, B, D, V, V, O}},                             // VOID
      {{A, A, L, B, D, C, O, H}, {A, A, L, B, D, O, H, X}},                             // MIST
      {{A, A, L, B, D, C, O, X}, {A, A, B, D, C, H, O, X}},                             // FUNERAL
      {{A, A, B, D, F, V, V, X}, {A, A, B, D, F, V, H, X}, {A, A, B, D, F, V, V, X}, {A, A, B, D, F, V, V, L}},   // FOUNDRY
      {{A, A, B, F, D, V, X, X}, {A, A, B, F, V, H, X, X}, {A, A, V, F, D, V, X, X}},   // PISTON
      {{A, V, F, D, V, V, H, X}, {A, A, V, F, V, H, O, X}, {A, B, F, V, V, H, X, X}},   // RUST
      {{A, A, B, D, V, C, O, X}, {A, L, B, D, V, C, X, X}, {A, B, D, V, V, C, O, X}},   // MOTOR
      {{A, L, B, D, V, H, O, C}, {A, A, L, B, D, V, O, X}, {A, L, B, D, H, O, X, X}},   // ORBIT
      {{A, A, L, B, D, C, X, X}, {A, A, L, B, D, C, O, X}},                             // PYRE
      {{A, A, L, B, D, O, H, X}, {A, A, L, B, D, C, O, X}, {A, L, B, D, H, O, X, X}},   // TIDE
      {{A, A, L, B, D, O, H, X}, {A, A, B, D, O, C, X, X}, {A, A, L, B, D, H, X, X}},   // MONOLITH
      {{A, A, L, B, D, X, X, X}, {A, L, B, D, V, H, X, X}, {A, A, B, D, O, X, X, X}},   // PRISM
      {{A, A, B, D, O, X, X, X}, {A, A, L, B, D, V, X, X}, {A, A, B, D, F, H, X, X}},   // FRACTURE
      {{A, L, B, D, V, C, X, X}, {A, B, D, V, H, X, X, X}, {A, L, B, D, O, X, X, X}},   // GREY
      {{A, L, B, D, C, O, X, X}, {A, A, B, D, V, H, X, X}, {A, L, B, D, H, C, X, X}},   // CRYPT
      {{A, B, F, V, V, H, X, X}, {A, L, F, V, V, C, X, X}, {A, B, F, D, V, V, X, X}},   // STATIC
      {{A, A, B, D, V, X, X, X}, {A, L, B, D, X, X, X, X}, {A, B, D, V, F, X, X, X}},   // SPLINTER
  };
  // ANY: the lineup one style's, each member a style of the pool (its sound, its parts drawn in it).
  const auto pool = arsStylePool(s);
  const int bandStyle = s.any ? pool[size_t(r.range(0, int(pool.size()) - 1))] : s.style;
  const auto &list = Bands[std::clamp(bandStyle, 0, ArsonistStyles - 1)];
  const Band &band = list[size_t(r.range(0, int(list.size()) - 1))];
  int vaps = 0, orch = 0, rhythms = 0, keys = 0, industrialSecond = AvNoise;
  for (int t = 0; t < ArsonistTracks; ++t) {
    ArsTrack &tr = s.track[size_t(t)];
    const bool mute = tr.mute_, solo = tr.solo;
    tr = ArsTrack{};tr.engine = band[size_t(t)];tr.mute_ = mute;tr.solo = solo;
    tr.style = s.any ? pool[size_t(r.range(0, int(pool.size()) - 1))] : -1;
    StyleAs as(tr.style);
    const int g = genreOf(s), st = styleOf(s);
    arsDrawSound(s, t, mix(seed, 70 + uint32_t(t)));
    // The members' roles in the band: the machine's VAPs a bass, then noises or a pad (an arpeggio rarely);
    // krautrock's an arpeggio first; two orchestras a choir and strings.
    if (tr.engine == AeVap) {
      static const int KrautRoles[3] = {AvArp, AvBass, AvPad}, VoidRoles[3] = {AvArp, AvBass, AvPad}, PunkRoles[3] = {AvBass, AvPad, AvLead}, PostRoles[3] = {AvPad, AvArp, AvNoise};
      // (a band with a bass player: its first VAP goes straight to the noises or the pad)
      const bool bassPlayer = std::find(band.begin(), band.end(), int(AeBass)) != band.end();
      const int slot = vaps + (bassPlayer ? 1 : 0);
      if (vaps == 0) industrialSecond = r.chance(0.75f) ? AvNoise : AvPad;
      const int industrial = slot == 0 ? AvBass : slot == 1 ? industrialSecond : r.chance(0.15f) ? AvArp : (industrialSecond == AvNoise ? AvPad : AvNoise);
      const int role = g == AgIndustrial ? industrial : g == AgKraut ? KrautRoles[std::min(vaps, 2)] : st == AsVoid ? VoidRoles[std::min(vaps, 2)]
                     : g == AgPostPunk ? PunkRoles[std::min(slot, 2)] : g == AgPostMetal ? PostRoles[std::min(vaps, 2)] : -1;
      if (role >= 0 && arsVapRecipeRole(tr.recipe) != role) { tr.recipe = vapOfRole(role, r); applyMix(s, tr, r); }
      ++vaps;
    }
    if (tr.engine == AeOrchestra) {
      if (st == AsNightside && orch < 2) tr.recipe = orch ? AoStrings : AoChoir;
      if (g == AgKraut && orch == 0) tr.recipe = AoOrgan;   // (krautrock's keyboard)
      ++orch;
    }
    // Their places: the guitars near the middle (each is two players already), the lead right, the keys spread.
    tr.pan = 0;
    if (tr.engine == AeRhythm) tr.pan = rhythms++ ? 0.12f : -0.12f;
    if (tr.engine == AeLead) tr.pan = 0.25f;
    if (tr.engine == AeObrador || tr.engine == AeHive || tr.engine == AeOrchestra || tr.engine == AeVap) {
      const bool low = tr.engine == AeVap && arsVapRecipeRole(tr.recipe) == AvBass;
      if (!low) { static const float Spread[4] = {-0.3f, 0.3f, -0.18f, 0.18f}; tr.pan = Spread[keys++ % 4]; }
    }
  }
  ++s.revision;
}

int arsTrackStyle(const ArsonistState &s, int track) {
  const ArsTrack &t = s.track[size_t(std::clamp(track, 0, ArsonistTracks - 1))];
  return std::clamp((s.any || t.own) && t.style >= 0 ? t.style : s.style, 0, ArsonistStyles - 1);
}
bool arsHasOwnStyle(const ArsonistState &s, int track) { return s.any || s.track[size_t(std::clamp(track, 0, ArsonistTracks - 1))].own; }
std::vector<int> arsStylePool(const ArsonistState &s) {
  std::vector<int> v;
  const int g = GenreOf[std::clamp(s.style, 0, ArsonistStyles - 1)];
  for (int st = 0; st < ArsonistStyles; ++st) if (s.any >= 2 || GenreOf[st] == g) v.push_back(st);
  if (v.empty()) v.push_back(std::clamp(s.style, 0, ArsonistStyles - 1));
  return v;
}
void arsNewMemberStyle(ArsonistState &s, int track, uint32_t seed) {
  if (!s.any || track < 0 || track >= ArsonistTracks) return;
  const auto pool = arsStylePool(s);
  Rng r(mix(seed, 0x3e3bu + uint32_t(track)));
  ArsTrack &t = s.track[size_t(track)];
  int st = pool[size_t(r.range(0, int(pool.size()) - 1))];
  for (int k = 0; k < 8 && st == t.style && pool.size() > 1; ++k) st = pool[size_t(r.range(0, int(pool.size()) - 1))];
  t.style = st;
}
std::string arsStyleTitle(const ArsonistState &s) {
  if (s.any >= 2) return "ANY";
  if (s.any == 1) return std::string("ANY ") + arsonistGenreName(arsonistGenreOf(s.style));
  return arsonistStyleName(s.style);
}
std::string arsMeterName(const ArsRiff &rf) { return std::to_string(rf.beats) + (rf.unit == 2 ? "/8" : "/4"); }

int arsWrittenRoot(const ArsonistState &s) { return 40 + pc(s.keyRoot - arsonistTuningShift(s.tuning) - 4); }

void arsSetKey(ArsonistState &s, int root, int scale) {
  s.keyRoot = pc(root);s.keyScale = std::clamp(scale, 0, Scales - 1);
  const int to = arsWrittenRoot(s);
  for (auto &rf : s.riff) {
    if (!rf.drawn) continue;
    int d = pc(to - rf.root);if (d > 6) d -= 12;   // the nearest way
    const int fromRoot = rf.root, fromScale = rf.scale;
    for (auto &c : rf.chords) { int v = c.root + d; while (v < 38) v += 12; while (v > 57) v -= 12; c.root = uint8_t(v); }
    for (int t = 0; t < ArsonistTracks; ++t) {
      const int e = s.track[size_t(t)].engine;
      if (arsDrumEngine(e) || e == AeOff) continue;
      for (auto &n : rf.part[size_t(t)].notes) {
        int v = n.note + d;
        if (arsInScale(fromRoot, fromScale, n.note)) v = snapToKey(to, s.keyScale, v);   // (a note out of the key stays out: a dissonance)
        if (n.string >= 0 && e == AeBass) {
          int f = v - ArsBassOpen[std::clamp<int>(n.string, 0, 4)];
          if (f < 0 || f > 19) { const Fret b = placeBass(v); n.string = b.string; f = b.fret; v = b.pitch; }
          n.fret = int8_t(f);
        } else if (n.string >= 0) {
          while (v < 40) v += 12;
          int f = v - ArsGuitarOpen[std::clamp<int>(n.string, 0, 5)];
          if (f < 0 || f > ArsFrets) { const Fret g = place(v, 0, 5, n.fret); n.string = g.string; f = g.fret; v = g.pitch; }
          n.fret = int8_t(f);
        }
        n.note = uint8_t(std::clamp(v, 0, 127));
      }
    }
    rf.root = to;rf.scale = s.keyScale;
  }
  ++s.revision;
}

void arsRandomKey(ArsonistState &s, uint32_t seed) {
  Rng r(mix(seed, 0x4e1));
  const auto &w = GenreScales[genreOf(s)];
  float total = 0;for (auto &x : w) total += x.w;
  float at = r.uni() * total;int scale = w.front().scale;
  for (auto &x : w) { if (at < x.w) { scale = x.scale; break; } at -= x.w; }
  arsSetKey(s, r.range(0, 11), scale);
}

void arsRestyle(ArsonistState &s, uint32_t seed) {
  Rng r(mix(seed, 0x5713));
  const int keyRoot = s.keyRoot;
  styleTuning(s, r);s.keyRoot = keyRoot;   // (the key as it sounds is kept: the riffs are drawn anew in the new tuning)
  arsDrawBand(s, seed);
  for (int k = 0; k < ArsonistRiffs; ++k) {
    ArsRiff &rf = s.riff[size_t(k)];
    if (!rf.drawn) continue;
    const int feel = rf.feel, tempo = rf.tempo;
    rf.style = -1;   // (ANY: each part a style anew)
    arsDrawPartType(s, k, feel, mix(seed, uint32_t(k) + 200));
    rf.tempo = tempo;rf.lineup = arsDefaultLineup(s, feel, rf.seed);
  }
  ++s.revision;
}

void arsSetEngine(ArsonistState &s, int track, int engine, uint32_t seed) {
  if (track < 0 || track >= ArsonistTracks) return;
  s.track[size_t(track)].engine = std::clamp(engine, 0, ArsonistEngines - 1);
  arsDrawSound(s, track, seed);
  for (int k = 0; k < ArsonistRiffs; ++k)
    if (s.riff[size_t(k)].drawn) { Rng r(mix(seed, uint32_t(k) * 13 + uint32_t(track))); drawPartIn(s, s.riff[size_t(k)], track, r); }
  ++s.revision;
}

void arsDrawSong(ArsonistState &s, uint32_t seed, bool sounds) {
  Rng r(mix(seed, 1));
  const StyleSpec &sp = spec(s);
  if (sounds) arsDrawBand(s, mix(seed, 70));   // (the band first: the parts are its members')
  for (auto &rf : s.riff) rf = ArsRiff{};
  int riffs = r.range(sp.riffsLo, sp.riffsHi);
  for (int k = 0; k < riffs; ++k) arsDrawRiff(s, k, mix(seed, uint32_t(k) + 10));
  // An intro now and then: the first riff's chords, the drums waiting, the synths and guitars alone.
  if (r.chance(0.3f) && riffs < std::min(7, ArsonistRiffs)) {   // (the intro is one of the song's 3 to 7 riffs)
    ArsRiff &intro = s.riff[size_t(riffs)];
    intro = s.riff[0];intro.seed = mix(seed, 333);intro.feel = AfIntro;
    Rng ir(intro.seed);drawParts(s, intro, ir);
    introGuitars(s, intro, seed);
    intro.lineup = arsDefaultLineup(s, AfIntro, intro.seed);
    intro.drawn = true;
    arsDrawArrangement(s, seed);
    // The intro first, played once or twice.
    int n = s.sections();
    if (n < ArsonistArrangement) { for (int k = n; k > 0; --k) s.song[size_t(k)] = s.song[size_t(k - 1)]; s.song[0] = ArsSection{int8_t(riffs), uint8_t(r.range(1, 2)), AxCrash}; }
  } else arsDrawArrangement(s, seed);
  s.seed = seed;s.riffSelected = 0;
  ++s.revision;
}

void arsBlank(ArsonistState &s, uint32_t seed) {
  s = ArsonistState{};
  Rng r(mix(seed, 3));
  s.style = r.range(0, ArsonistStyles - 1);
  styleTuning(s, r);
  s.seed = seed;
  arsDrawBand(s, mix(seed, 70));
  arsRandomKey(s, mix(seed, 0x6b));
  // The song starts as one part, an intro: it is built on the fly (the SONG page's +).
  arsDrawPartType(s, 0, AfIntro, mix(seed, 10));
  s.song[0] = ArsSection{0, 2, AxFill};
  s.riffSelected = 0;
  ++s.revision;
}
} // namespace amalthea
