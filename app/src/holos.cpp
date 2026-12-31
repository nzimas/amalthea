// HOLOS (holos.hpp): the modules, the recipes and the draws. The sound is in holos_dsp.cpp.
#include "holos.hpp"
#include "rhythm_distance.hpp"
#include "rhythm_shape.hpp"
#include "granola.hpp"
#include "granola_synth.h"
#include "core.hpp"
#include "native_fx.hpp"
#include "native_fx_list.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
namespace amalthea {
namespace {

// ---------------------------------------------------------------- a random stream (xorshift, its own per draw)
struct Rng {
  uint32_t s;
  explicit Rng(uint32_t seed) : s(seed ? seed : 0x9e3779b9u) { for (int k = 0; k < 6; ++k) next(); }
  uint32_t next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
  float unit() { return float(next() >> 8) * (1.f / 16777216.f); }
  int below(int n) { return n <= 1 ? 0 : int(next() % uint32_t(n)); }
  bool chance(float p) { return unit() < p; }
  float range(float a, float b) { return a + (b - a) * unit(); }
  template <size_t N> int weighted(const std::array<uint8_t, N> &w) {
    int sum = 0;for (auto x : w) sum += x;
    if (sum <= 0) return 0;
    int r = below(sum);
    for (size_t k = 0; k < N; ++k) { if (r < w[k]) return int(k); r -= w[k]; }
    return 0;
  }
};

// ---------------------------------------------------------------- the parameters
enum Fmt : uint8_t { FPct, FBpm, FOct, FTime, FHz, FChoice, FDb, FCount, FMs, FLfo, FDeg };
enum : uint8_t { Cen = 1, Mov = 2, Held = 4 };
struct P { int8_t v; const char *name; int16_t home; uint8_t steps, flags, fmt; const char *const *choices = nullptr; int base = 0; };
const char *const kOct[] = {"-2", "-1", "0", "+1", "+2"};
const char *const kFolder[] = {"SOFT", "HARD", "BUCHLA"};
const char *const kSwarmWave[] = {"SAW", "PULSE", "TRIANGLE"};
const char *const kMaterial[] = {"STRING", "BAR", "PLATE", "BELL"};
const char *const kLpgMode[] = {"LOW PASS", "VCA", "BOTH"};
const char *const kFilterMode[] = {"LOW PASS", "BAND PASS", "HIGH PASS", "NOTCH"};
const char *const kTapeTime[] = {"1/16", "1/8", "3/16", "1/4", "3/8", "1/2", "3/4", "1 BAR"};
const char *const kVoices3[] = {"2", "3", "4"};
const char *const kShape[] = {"SINE", "TRIANGLE", "SAW", "SQUARE", "S+H", "DRIFT"};
const char *const kTrig[] = {"GATE", "2ND", "4TH", "CYCLE", "CHANCE"};
const char *const kLoop[] = {"OFF", "2", "3", "4", "5", "6", "8", "12", "16"};
const char *const kAxis[] = {"X", "Y", "Z"};
const char *const kKick[] = {"GATE", "BAR", "4 BARS"};
const char *const kCross[] = {"RING", "AMP", "PHASE", "FILTER"};
const char *const kRatio[] = {".5", "1", "1.5", "2", "3", "3.5", "4", "5", "7"};
const char *const kOpRatio[] = {".5", "1", "1.41", "2", "2.76", "3", "3.5", "4", "5.19", "7"};

#define SEQ_COMMON {0, "RATE", 400, 0, Mov, FBpm}, {1, "OCTAVE", 2, 5, Held, FChoice, kOct}, {2, "GATE", 550, 0, Mov, FPct}, {3, "GLIDE", 80, 0, Mov, FMs}
const P pDrone[] = {SEQ_COMMON, {4, "DEGREE", 0, 7, 0, FDeg}, {5, "CHANGE", 300, 0, Mov, FPct}, {6, "WANDER", 350, 0, Mov, FPct}, {7, "RETRIG", 150, 0, Mov, FPct}};
const P pLine[] = {SEQ_COMMON, {4, "SKIP", 80, 0, Mov, FPct}, {5, "ACCENT", 500, 0, Mov, FPct}};
const P pTuring[] = {SEQ_COMMON, {4, "LENGTH", 6, 15, 0, FCount, nullptr, 2}, {5, "MUTATE", 200, 0, Mov, FPct}, {6, "RANGE", 450, 0, Mov, FPct}, {7, "DENSITY", 650, 0, Mov, FPct}};
const P pEuclid[] = {SEQ_COMMON, {4, "STEPS", 5, 14, 0, FCount, nullptr, 3}, {5, "HITS", 450, 0, Mov, FPct}, {6, "ROTATE", 0, 16, 0, FCount}, {7, "WALK", 350, 0, Mov, FPct}, {8, "ACCENT", 500, 0, Mov, FPct}};
const P pChance[] = {SEQ_COMMON, {4, "DENSITY", 450, 0, Mov, FPct}, {5, "RANGE", 450, 0, Mov, FPct}, {6, "REPEAT", 300, 0, Mov, FPct}, {7, "ACCENT", 500, 0, Mov, FPct}};

#define VOICE_OCT {0, "OCTAVE", 2, 5, Held, FChoice, kOct}
const P pComplex[] = {VOICE_OCT, {1, "WAVE", 250, 0, Mov, FPct}, {2, "TIMBRE", 300, 0, Mov, FPct}, {3, "RATIO", 1, 9, 0, FChoice, kRatio}, {4, "FOLD", 300, 0, Mov, FPct}, {5, "SYMMETRY", 500, 0, Cen | Mov, FPct}, {6, "FOLDER", 0, 3, 0, FChoice, kFolder}, {7, "DRIFT", 150, 0, Mov, FPct}};
const P pOperator[] = {VOICE_OCT, {1, "RATIO", 3, 10, 0, FChoice, kOpRatio}, {2, "INDEX", 350, 0, Mov, FPct}, {3, "FEEDBACK", 150, 0, Mov, FPct}, {4, "DECAY", 450, 0, Mov, FPct}, {5, "INHARM", 0, 0, Mov, FPct}, {6, "STACK", 200, 0, Mov, FPct}};
const P pSwarm[] = {VOICE_OCT, {1, "WAVE", 0, 3, 0, FChoice, kSwarmWave}, {2, "SPREAD", 300, 0, Mov, FPct}, {3, "ANIMATE", 300, 0, Mov, FPct}, {4, "VOICES", 3, 6, 0, FCount, nullptr, 2}, {5, "NOISE", 60, 0, Mov, FPct}, {6, "WIDTH", 500, 0, Mov, FPct}};
const P pString[] = {VOICE_OCT, {1, "DAMP", 400, 0, Mov, FPct}, {2, "BRIGHT", 550, 0, Mov, FPct}, {3, "BOW", 0, 0, Mov, FPct}, {4, "POSITION", 300, 0, Mov, FPct}, {5, "STRETCH", 100, 0, Mov, FPct}};
const P pModal[] = {VOICE_OCT, {1, "MATERIAL", 0, 4, 0, FChoice, kMaterial}, {2, "STRUCTURE", 300, 0, Mov, FPct}, {3, "BRIGHT", 500, 0, Mov, FPct}, {4, "DAMP", 450, 0, Mov, FPct}, {5, "POSITION", 350, 0, Mov, FPct}, {6, "HARDNESS", 500, 0, Mov, FPct}};
const P pRumore[] = {VOICE_OCT, {1, "COLOUR", 500, 0, Mov, FPct}, {2, "RESON", 600, 0, Mov, FPct}, {3, "CRACKLE", 200, 0, Mov, FPct}, {4, "GEAR", 200, 0, Mov, FPct}, {5, "HOWL", 200, 0, Mov, FPct}, {6, "GRIT", 200, 0, Mov, FPct}};
const P pNoInput[] = {VOICE_OCT, {1, "GAIN", 550, 0, Mov, FPct}, {2, "FREQ", 500, 0, Mov, FPct}, {3, "Q", 450, 0, Mov, FPct}, {4, "LIMIT", 500, 0, Mov, FPct}, {5, "CROSS", 300, 0, Mov, FPct}, {6, "DRIFT", 200, 0, Mov, FPct}};
const P pEngine[] = {VOICE_OCT, {1, "HOLD", 500, 0, Mov, FPct}};
// a PARTNER's own three (after its voice's): how far from the voice, how deep, and how it crosses
const P pPartner[] = {{9, "DETUNE", 500, 0, Cen | Mov, FPct}, {10, "CROSS", 500, 0, Mov, FPct}, {11, "MODE", 0, 4, 0, FChoice, kCross}};
const P pVca[] = {{0, "ATTACK", 120, 0, Mov, FTime}, {1, "DECAY", 450, 0, Mov, FTime}, {2, "SUSTAIN", 600, 0, Mov, FPct}, {3, "RELEASE", 450, 0, Mov, FTime}, {4, "VELOCITY", 500, 0, Mov, FPct}, {5, "DRIVE", 150, 0, Mov, FPct}, {6, "COLOUR", 300, 0, Mov, FPct}};
#define MIX {9, "MIX", 800, 0, Mov, FPct}
const P pLpg[] = {{0, "OPEN", 450, 0, Mov, FPct}, {1, "RESPONSE", 450, 0, Mov, FPct}, {2, "MODE", 2, 3, 0, FChoice, kLpgMode}, {3, "RESONANCE", 250, 0, Mov, FPct}, {4, "PING", 550, 0, Mov, FPct}, MIX};
const P pFilter[] = {{0, "MODE", 0, 4, 0, FChoice, kFilterMode}, {1, "CUTOFF", 550, 0, Mov, FPct}, {2, "RESONANCE", 350, 0, Mov, FPct}, {3, "DRIVE", 200, 0, Mov, FPct}, {4, "ENV", 600, 0, Cen | Mov, FPct}, {5, "KEY", 400, 0, Mov, FPct}, MIX};
const P pLadder[] = {{0, "CUTOFF", 500, 0, Mov, FPct}, {1, "RESONANCE", 400, 0, Mov, FPct}, {2, "DRIVE", 300, 0, Mov, FPct}, {3, "ENV", 650, 0, Cen | Mov, FPct}, MIX};
const P pFolderP[] = {{0, "FOLD", 350, 0, Mov, FPct}, {1, "SYMMETRY", 500, 0, Cen | Mov, FPct}, {2, "TYPE", 0, 3, 0, FChoice, kFolder}, {3, "TONE", 600, 0, Mov, FPct}, MIX};
const P pComb[] = {{0, "DEGREE", 0, 8, 0, FDeg}, {1, "FEEDBACK", 750, 0, Cen | Mov, FPct}, {2, "DAMP", 400, 0, Mov, FPct}, {3, "SPREAD", 300, 0, Mov, FPct}, {9, "MIX", 600, 0, Mov, FPct}};
const P pBody[] = {{0, "RING", 550, 0, Mov, FPct}, {1, "BRIGHT", 500, 0, Mov, FPct}, {2, "SPREAD", 500, 0, Mov, FPct}, {9, "MIX", 550, 0, Mov, FPct}};
const P pDecimate[] = {{0, "BITS", 450, 0, Mov, FPct}, {1, "RATE", 400, 0, Mov, FPct}, {2, "JITTER", 200, 0, Mov, FPct}, {9, "MIX", 700, 0, Mov, FPct}};
const P pTape[] = {{0, "TIME", 3, 8, 0, FChoice, kTapeTime}, {1, "FEEDBACK", 450, 0, Mov, FPct}, {2, "WOW", 250, 0, Mov, FPct}, {3, "TONE", 450, 0, Mov, FPct}, {4, "SPREAD", 500, 0, Mov, FPct}, {9, "MIX", 400, 0, Mov, FPct}};
const P pDiffuse[] = {{0, "SIZE", 550, 0, Mov, FPct}, {1, "SMEAR", 550, 0, Mov, FPct}, {2, "DAMP", 450, 0, Mov, FPct}, {3, "MOTION", 300, 0, Mov, FPct}, {9, "MIX", 450, 0, Mov, FPct}};
const P pEnsemble[] = {{0, "RATE", 300, 0, Mov, FPct}, {1, "DEPTH", 450, 0, Mov, FPct}, {2, "VOICES", 1, 3, 0, FChoice, kVoices3}, {9, "MIX", 550, 0, Mov, FPct}};
const P pOut[] = {{0, "LEVEL", 500, 0, Cen, FDb}, {1, "WIDTH", 550, 0, Mov, FPct}, {2, "LOOP", 450, 0, Mov, FPct}, {3, "BALANCE", 500, 0, Cen | Mov, FPct}, {4, "TILT", 500, 0, Cen | Mov, FPct}, {5, "DRIVE", 150, 0, Mov, FPct}};
#define MOD_TAIL {10, "DEPTH", 650, 0, Cen, FPct}, {11, "TARGET", 0, 0, 0, FCount}
const P pLfo[] = {{0, "RATE", 350, 0, Mov, FLfo}, {1, "SHAPE", 0, 6, 0, FChoice, kShape}, {2, "SKEW", 500, 0, Cen | Mov, FPct}, MOD_TAIL};
const P pFunction[] = {{0, "RISE", 250, 0, Mov, FTime}, {1, "FALL", 500, 0, Mov, FTime}, {2, "CURVE", 500, 0, Cen | Mov, FPct}, {3, "TRIG", 0, 5, 0, FChoice, kTrig}, MOD_TAIL};
const P pUncertain[] = {{0, "RATE", 400, 0, Mov, FLfo}, {1, "SLEW", 350, 0, Mov, FPct}, {2, "LOOP", 0, 9, 0, FChoice, kLoop}, {3, "CHANCE", 600, 0, Mov, FPct}, MOD_TAIL};
const P pLorenz[] = {{0, "RATE", 350, 0, Mov, FPct}, {1, "CHAOS", 500, 0, Mov, FPct}, {2, "AXIS", 0, 3, 0, FChoice, kAxis}, MOD_TAIL};
const P pFollower[] = {{0, "ATTACK", 200, 0, Mov, FPct}, {1, "RELEASE", 450, 0, Mov, FPct}, {2, "GAIN", 500, 0, Mov, FPct}, MOD_TAIL};
const P pBounce[] = {{0, "GRAVITY", 450, 0, Mov, FPct}, {1, "DAMP", 300, 0, Mov, FPct}, {2, "KICK", 1, 3, 0, FChoice, kKick}, MOD_TAIL};

// ---- DRUMATIC's (docs/DRUMATIC.md): the drum patterns, the rows that answer others, the drums, the links
const char *const kDivision[] = {"1/4", "1/8", "1/8 T", "1/16", "1/16 T", "1/32"};
const char *const kStyle[] = {"FLOOR", "BACKBEAT", "OFFBEAT", "BROKEN", "GABBER", "ROLL", "SPARSE", "EUCLID", "STUTTER", "TRIBAL",
                              "GROUND", "ANSWER", "STEADY", "MOTIF", "LONG"};
const char *const kFollowMode[] = {"ECHO", "INVERT"};
const char *const kSignal[] = {"CONTOUR", "HITS", "LEVEL"};
const char *const kBurst[] = {"NOISE", "ZAP", "STATIC", "CRUNCH", "SPARK"};
const char *const kClangRatio[] = {"1.41", "1.73", "2.76", "3.14", "3.5", "4.2", "5.19", "7.3"};
const P pPattern[] = {{0, "DIVISION", 3, 6, 0, FChoice, kDivision}, {1, "LENGTH", 13, 30, 0, FCount, nullptr, 3}, {2, "STYLE", 0, HolosPatternStyles, 0, FChoice, kStyle},
                      {3, "DENSITY", 500, 0, Mov, FPct}, {4, "ACCENT", 450, 0, Mov, FPct}, {5, "RATCHET", 120, 0, Mov, FPct}, {6, "CHAOS", 120, 0, Mov, FPct},
                      {7, "ROTATE", 0, 16, 0, FCount}, {8, "PITCH", 0, 15, 0, FDeg}, {9, "GATE", 400, 0, Mov, FPct}};
const P pFollow[] = {{0, "ROW", 0, 8, 0, FCount, nullptr, 1}, {1, "DELAY", 2, 16, 0, FCount}, {2, "DIVISION", 3, 6, 0, FChoice, kDivision},
                     {3, "CHANCE", 700, 0, Mov, FPct}, {4, "EVERY", 0, 8, 0, FCount, nullptr, 1}, {5, "MODE", 0, 2, 0, FChoice, kFollowMode},
                     {6, "ACCENT", 450, 0, Mov, FPct}, {7, "GATE", 400, 0, Mov, FPct}, {8, "PITCH", 0, 15, 0, FDeg}};
const P pKick[] = {{0, "TUNE", 350, 0, Mov, FHz}, {1, "PUNCH", 550, 0, Mov, FPct}, {2, "SWEEP", 500, 0, Mov, FPct}, {3, "DECAY", 450, 0, Mov, FPct},
                   {4, "CLICK", 300, 0, Mov, FPct}, {5, "DRIVE", 250, 0, Mov, FPct}, {6, "BODY", 300, 0, Mov, FPct}, {7, "TAIL", 250, 0, Mov, FPct}};
const P pSnare[] = {{0, "TUNE", 450, 0, Mov, FHz}, {1, "TONE", 550, 0, Mov, FPct}, {2, "SNAP", 500, 0, Mov, FPct}, {3, "DECAY", 350, 0, Mov, FPct},
                    {4, "WIRES", 450, 0, Mov, FPct}, {5, "COLOUR", 500, 0, Mov, FPct}, {6, "RATTLE", 250, 0, Mov, FPct}, {7, "DRIVE", 250, 0, Mov, FPct}};
const P pHats[] = {{0, "TUNE", 500, 0, Mov, FHz}, {1, "DECAY", 300, 0, Mov, FPct}, {2, "COLOUR", 600, 0, Mov, FPct}, {3, "RING", 300, 0, Mov, FPct},
                   {4, "OPEN", 150, 0, Mov, FPct}, {5, "NOISE", 350, 0, Mov, FPct}, {6, "GRIT", 150, 0, Mov, FPct}, {7, "SPREAD", 400, 0, Mov, FPct}};
const P pClang[] = {{0, "TUNE", 400, 0, Mov, FHz}, {1, "RATIO", 2, 8, 0, FChoice, kClangRatio}, {2, "INDEX", 450, 0, Mov, FPct}, {3, "DECAY", 450, 0, Mov, FPct},
                    {4, "INHARM", 350, 0, Mov, FPct}, {5, "RING", 450, 0, Mov, FPct}, {6, "STRIKE", 400, 0, Mov, FPct}, {7, "BEND", 500, 0, Cen | Mov, FPct}};
const P pBurst[] = {{0, "TUNE", 500, 0, Mov, FHz}, {1, "MODE", 0, 5, 0, FChoice, kBurst}, {2, "DECAY", 350, 0, Mov, FPct}, {3, "RESON", 450, 0, Mov, FPct},
                    {4, "SWEEP", 400, 0, Cen | Mov, FPct}, {5, "GRIT", 350, 0, Mov, FPct}, {6, "DENSITY", 500, 0, Mov, FPct}, {7, "WIDTH", 500, 0, Mov, FPct}};
const P pClap[] = {{0, "TUNE", 450, 0, Mov, FHz}, {1, "SPREAD", 450, 0, Mov, FPct}, {2, "BURSTS", 2, 5, 0, FCount, nullptr, 2}, {3, "DECAY", 400, 0, Mov, FPct},
                   {4, "COLOUR", 450, 0, Mov, FPct}, {5, "ROOM", 300, 0, Mov, FPct}, {6, "GRIT", 200, 0, Mov, FPct}};
const P pLink[] = {{0, "ROW", 0, 8, 0, FCount, nullptr, 1}, {1, "SIGNAL", 0, 3, 0, FChoice, kSignal}, {2, "SLEW", 300, 0, Mov, FPct}, {3, "GAIN", 600, 0, Mov, FPct}, MOD_TAIL};

struct Kind { const char *name; int role; const P *p; int count; int hp; uint32_t colour; };
#define K(n, role, arr, hp, col) {n, role, arr, int(sizeof arr / sizeof *arr), hp, col}
const Kind kinds[HolosKinds] = {
  {"", HrNone, nullptr, 0, 4, 0x303030},
  K("DRONE", HrSeq, pDrone, 10, 0x2c2f36), K("LINE", HrSeq, pLine, 10, 0x2c2f36), K("TURING", HrSeq, pTuring, 10, 0x2c2f36),
  K("EUCLID", HrSeq, pEuclid, 10, 0x2c2f36), K("CHANCE", HrSeq, pChance, 10, 0x2c2f36),
  K("COMPLEX", HrVoice, pComplex, 12, 0x1d1d1f), K("OPERATOR", HrVoice, pOperator, 12, 0xc9ccd1), K("SWARM", HrVoice, pSwarm, 12, 0x3b2a4a),
  K("STRING", HrVoice, pString, 10, 0x6b4a2b), K("MODAL", HrVoice, pModal, 12, 0xbfc4c9), K("RUMORE", HrVoice, pRumore, 12, 0x5a2a22),
  K("NO-INPUT", HrVoice, pNoInput, 10, 0x22343a), K("ENGINE", HrVoice, pEngine, 10, 0x15161a),
  K("VCA", HrVca, pVca, 8, 0x8a8f96),
  K("LPG", HrColour, pLpg, 8, 0x1b1b1b), K("FILTER", HrColour, pFilter, 10, 0xd8d8d4), K("LADDER", HrColour, pLadder, 8, 0x262626),
  K("FOLDER", HrColour, pFolderP, 8, 0x8d2f2a), K("COMB", HrColour, pComb, 8, 0x2a4a6b), K("BODY", HrColour, pBody, 8, 0x5c4630),
  K("DECIMATE", HrColour, pDecimate, 6, 0x3a3f1f), K("TAPE", HrMotion, pTape, 10, 0x4a3a2a), K("DIFFUSE", HrSpace, pDiffuse, 8, 0x1f3340),
  K("ENSEMBLE", HrMotion, pEnsemble, 8, 0x40305a),
  {"NATIVE", HrMotion, nullptr, 0, 10, 0x202226},
  K("OUT", HrOut, pOut, 6, 0x9aa0a6),
  K("LFO", HrMod, pLfo, 10, 0x23262b), K("FUNCTION", HrMod, pFunction, 12, 0x1a1a1a), K("UNCERTAIN", HrMod, pUncertain, 12, 0x2b2238),
  K("LORENZ", HrMod, pLorenz, 10, 0x10243a), K("FOLLOWER", HrMod, pFollower, 10, 0x3a3a3a), K("BOUNCE", HrMod, pBounce, 10, 0x3a2a1a),
  K("PATTERN", HrSeq, pPattern, 12, 0x232528), K("FOLLOW", HrSeq, pFollow, 12, 0x2b2620),
  K("KICK", HrVoice, pKick, 10, 0x3d1d12), K("SNARE", HrVoice, pSnare, 10, 0x8c8b82), K("HATS", HrVoice, pHats, 10, 0xb3a578),
  K("CLANG", HrVoice, pClang, 10, 0x2e3a40), K("BURST", HrVoice, pBurst, 10, 0x5e1712), K("CLAP", HrVoice, pClap, 8, 0x6e5a28),
  K("LINK", HrMod, pLink, 8, 0x3a3226),
};
#undef K

// ---- the native effects a HOLOS may hold (no vocoders: they need a modulator input; nothing that costs more than 5)
const FxType nativeAllowed[] = {
  FxType::Amalgam, FxType::Angr, FxType::Beads, FxType::BitGlitter, FxType::BufferOverride, FxType::Combulator, FxType::Choppr,
  FxType::Disintegrate, FxType::GateShaper, FxType::Geometer, FxType::FreqShifter, FxType::GlitchShifter, FxType::Livecut,
  FxType::Glitchlets, FxType::Pafnuty, FxType::PitchNasty, FxType::Resonator, FxType::MultiBandDistortion, FxType::Oops,
  FxType::Skidder, FxType::Polarizer, FxType::RezSynth, FxType::RePsycho, FxType::RingMod, FxType::Scrubby, FxType::TimeShaper,
  FxType::SupaTrigga, FxType::Softcut, FxType::Smr, FxType::Transverb, FxType::Treemonster, FxType::TremoSquare, FxType::Jumblr,
  FxType::Warps, FxType::BeatRepeat};
const NativeInfo *native(int sub) { return sub >= 0 && sub < NativeCount ? &nativeInfo(sub) : nullptr; }
int nativeRole(const NativeInfo &i) {
  switch (i.family) { case 0: return HrSpace; case 3: case 4: return HrColour; default: return HrMotion; }
}
// The natives that repeat what goes in, as TAPE does.
bool echoing(int sub) {
  for (FxType t : {FxType::Transverb, FxType::Softcut, FxType::Beads, FxType::FreqShifter}) if (nativeIndex(t) == sub) return true;
  return false;
}
constexpr int NativeShown = 9;   // a native's first nine parameters on its knobs (the rest keep their drawn values); MIX last
constexpr int NativeMix = 11;

const P *find(const HolosModule &m, int param) {
  const int k = std::clamp(int(m.kind), 0, HolosKinds - 1);
  for (int i = 0; i < kinds[k].count; ++i) if (kinds[k].p[i].v == param) return &kinds[k].p[i];
  return nullptr;
}
bool isPartner(const HolosModule &m) { return m.kind >= HkComplex && m.kind <= HkNoInput && m.sub2 == 1; }   // (sub2: 1 on the PARTNER)
const P *findAny(const HolosModule &m, int param) {
  if (isPartner(m)) for (const auto &p : pPartner) if (p.v == param) return &p;
  return find(m, param);
}
float timeSeconds(int v, float lo, float hi) { return lo * std::pow(hi / lo, std::clamp(v, 0, HolosPMax) / float(HolosPMax)); }
} // namespace

// ---------------------------------------------------------------- what a module is
const char *holosKindName(int kind, int sub) {
  if (kind == HkNative) { const auto *n = native(sub); return n ? n->name : "NATIVE"; }
  return kinds[std::clamp(kind, 0, HolosKinds - 1)].name;
}
int holosKindRole(int kind) { return kinds[std::clamp(kind, 0, HolosKinds - 1)].role; }
const char *holosUnitName(int unit) {
  static const char *n[HolosPanels] = {"SEQ", "VOICE", "PARTNER", "VCA", "A", "B", "C", "OUT", "MOD 1", "MOD 2", "MOD 3", "MOD 4", "MACROS", "SCOPE"};
  return unit >= 0 && unit < HolosPanels ? n[unit] : "";
}
int holosModuleHp(const HolosModule &m) {
  if (m.kind == HkEngine) return 10;
  if (m.kind == HkNative) { const auto *n = native(m.sub); return n && n->count > 6 ? 12 : 10; }
  return kinds[std::clamp(int(m.kind), 0, HolosKinds - 1)].hp + (isPartner(m) ? 2 : 0);
}
int holosShown(const HolosModule &m, int *list) {
  int n = 0;
  if (m.kind == HkNative) {
    const auto *i = native(m.sub);
    const int c = i ? std::min(i->count, NativeShown) : 0;
    for (int k = 0; k < c; ++k) list[n++] = k;
    list[n++] = NativeMix;
    return n;
  }
  const auto &k = kinds[std::clamp(int(m.kind), 0, HolosKinds - 1)];
  const int own = isPartner(m) ? std::min(k.count, HolosShownMax - 3) : k.count;
  for (int i = 0; i < own && n < HolosShownMax; ++i) list[n++] = k.p[i].v;
  if (isPartner(m)) for (const auto &p : pPartner) list[n++] = p.v;
  return n;
}
const char *holosParamName(const HolosModule &m, int param) {
  if (m.kind == HkNative) {
    if (param == NativeMix) return "MIX";
    const auto *i = native(m.sub);
    return i && param >= 0 && param < i->count ? i->params[param].name : "";
  }
  const P *p = findAny(m, param);
  return p ? p->name : "";
}
int holosParamSteps(const HolosModule &m, int param) {
  if (m.kind == HkNative) return 0;   // (a native's choices are stored 0 .. 100 like the rest: stepped by the effect)
  const P *p = findAny(m, param);
  return p ? p->steps : 0;
}
bool holosParamCentred(const HolosModule &m, int param) {
  if (m.kind == HkNative) {
    const auto *i = native(m.sub);
    return i && param >= 0 && param < i->count && i->params[param].unit == NativeUnit::Bipolar;
  }
  const P *p = findAny(m, param);
  return p && (p->flags & Cen);
}
bool holosParamMovable(const HolosModule &m, int param) {
  if (m.kind == HkNative) {
    if (param == NativeMix) return true;
    const auto *i = native(m.sub);
    if (!i || param < 0 || param >= std::min(i->count, NativeShown)) return false;
    const auto u = i->params[param].unit;
    return u == NativeUnit::Percent || u == NativeUnit::Bipolar || u == NativeUnit::Range;
  }
  const P *p = findAny(m, param);
  return p && (p->flags & Mov);
}
std::string holosParamText(const HolosModule &m, int param, int v, bool synced) {
  char b[40];
  if (m.kind == HkNative) {
    if (param == NativeMix) { std::snprintf(b, sizeof b, "%d%%", v / 10); return b; }
    const auto *i = native(m.sub);
    if (!i || param < 0 || param >= i->count) return "";
    nativeValueText(i->params[param], std::clamp(v / 10, 0, 100), b, int(sizeof b));
    return b;
  }
  const P *p = findAny(m, param);
  if (!p) return "";
  switch (p->fmt) {
  case FChoice: return p->choices ? p->choices[std::clamp(v, 0, p->steps - 1)] : "";
  case FCount: std::snprintf(b, sizeof b, "%d", v + p->base); return b;
  case FDeg: std::snprintf(b, sizeof b, "%d", v + 1); return b;
  case FBpm: std::snprintf(b, sizeof b, "%d BPM", 30 + v * 170 / HolosPMax); return b;
  case FMs: std::snprintf(b, sizeof b, "%d MS", int(std::pow(v / 1000.f, 2.f) * 1000)); return b;
  case FTime: { const float s = timeSeconds(v, .002f, p->name[0] == 'A' || p->name[0] == 'R' && p->name[1] == 'I' ? 4.f : 8.f);
    if (s < 1) std::snprintf(b, sizeof b, "%d MS", int(s * 1000)); else std::snprintf(b, sizeof b, "%.1f S", s); return b; }
  case FLfo: if (synced) return holosSyncName(holosSyncOfKnob(v / 1000.f)); { const float hz = .02f * std::pow(1000.f, v / 1000.f); if (hz < 1) std::snprintf(b, sizeof b, "%.2f HZ", hz); else std::snprintf(b, sizeof b, "%.1f HZ", hz); return b; }
  case FDb: std::snprintf(b, sizeof b, "%+.1f DB", (v - 500) * 6.f / 500.f); return b;
  case FHz: std::snprintf(b, sizeof b, "%d HZ", int(holosDrumHz(m.kind, v / float(HolosPMax)) + .5f)); return b;
  default:
    if (p->flags & Cen) { const int c = (v - 500) / 5; std::snprintf(b, sizeof b, "%s%d", c > 0 ? "+" : "", c); return b; }
    std::snprintf(b, sizeof b, "%d%%", v / 10); return b;
  }
}
void holosStep(HolosModule &m, int param, int dir) {
  if (param < 0 || param >= HolosValues) return;
  const int steps = holosParamSteps(m, param);
  m.v[size_t(param)] = int16_t(std::clamp(int(m.v[size_t(param)]) + dir * (steps ? 1 : 20), 0, steps ? steps - 1 : HolosPMax));
}
float holosBar(const HolosModule &m, int param) {
  if (param < 0 || param >= HolosValues) return 0;
  const int steps = holosParamSteps(m, param);
  return steps > 1 ? m.v[size_t(param)] / float(steps - 1) : std::clamp(m.v[size_t(param)] / float(HolosPMax), 0.f, 1.f);
}
uint32_t holosColour(int kind) { return kinds[std::clamp(kind, 0, HolosKinds - 1)].colour; }

int holosTargets(const HolosPatch &h, int self, int *list, int max) {
  int n = 0;
  for (int u = 0; u < HolosUnits && n < max; ++u) {
    if (u == self || h.unit[size_t(u)].kind == HkNone) continue;
    int shown[16];const int c = holosShown(h.unit[size_t(u)], shown);
    for (int i = 0; i < c && n < max; ++i) if (holosParamMovable(h.unit[size_t(u)], shown[i])) list[n++] = u * 16 + shown[i];
  }
  return n;
}
std::string holosTargetText(const HolosPatch &h, int target) {
  const int u = target / 16, p = target % 16;
  if (u < 0 || u >= HolosUnits || h.unit[size_t(u)].kind == HkNone) return "NONE";
  return std::string(holosParamName(h.unit[size_t(u)], p)) + " " + holosKindName(h.unit[size_t(u)].kind, h.unit[size_t(u)].sub);
}
std::string holosMacroName(const HolosPatch &h, int m) {
  if (m < 0 || m >= HolosMacros) return "";
  const auto &r = h.macro[size_t(m)];
  if (r.unit < 0) return "-";
  return holosTargetText(h, r.unit * 16 + r.param);
}

// ---------------------------------------------------------------- the recipes
namespace {
constexpr uint32_t V(int k) { return 1u << (k - HkComplex); }
constexpr uint32_t C(int k) { return 1u << (k - HkLpg); }
constexpr uint32_t M(int k) { return 1u << (k - HkLfo); }
constexpr uint8_t EH = 1 << GeHybrid, ER = 1 << GeRings, EF = 1 << GeFiber, EA = 1 << GeAnima, EU = 1 << GeRussolo, EO = 1 << GeObrador;
struct Recipe {
  const char *name;
  std::array<uint8_t, HolosLayouts> layout;   // CHAIN CROSSED FEEDBACK SPLIT
  uint32_t voices, partners;                  // V() masks
  uint8_t engines;                            // the SYNTH engines ENGINE may borrow
  std::array<uint8_t, 5> seq;                 // DRONE LINE TURING EUCLID CHANCE
  int8_t style;                               // a LINE's kind (granola_synth.h's styles; -1 any)
  uint32_t colour, motion;                    // C() masks of the own processors
  uint8_t harsh;                              // natives up to this harshness (0 .. 2; 3: none)
  uint8_t nativeChance;                       // % a processor is a native effect
  uint8_t space;                              // % a space comes last
  uint8_t distance;                           // how far values wander from home, %
  uint8_t tempoLo, tempoHi;                   // RATE's range, BPM / 2
  int8_t octave;                              // the SEQ's OCTAVE (from the middle)
  uint8_t modsLo, modsHi;uint32_t mods;       // how many modulators, which kinds (M())
  uint8_t reverbLo, reverbHi;                 // the REVERB send, %
  int8_t dark;                                // -2 .. 2: filters closed .. open
  bool echo = true;                           // whether a processor may be a delay (DRUMATIC: seldom)
};
const Recipe recipes[] = {
  {"OBSIDIAN", {4, 1, 4, 1}, V(HkNoInput) | V(HkRumore) | V(HkSwarm) | V(HkEngine), V(HkSwarm) | V(HkNoInput), EA | EU, {9, 1, 1, 0, 0}, GsyDrone,
   C(HkLadder) | C(HkLpg) | C(HkBody), C(HkTape) | C(HkDiffuse), 1, 15, 80, 35, 20, 35, -1, 2, 3, M(HkLfo) | M(HkLorenz) | M(HkUncertain), 45, 75, -2},
  {"GNASH", {2, 4, 3, 1}, V(HkComplex) | V(HkOperator) | V(HkNoInput), V(HkComplex) | V(HkOperator) | V(HkNoInput), 0, {0, 1, 4, 2, 4}, -1,
   C(HkFolder) | C(HkDecimate) | C(HkFilter) | C(HkLadder), C(HkTape), 2, 45, 25, 60, 45, 75, 0, 2, 4, M(HkLfo) | M(HkUncertain) | M(HkFollower) | M(HkFunction), 10, 30, 0},
  {"CATHEDRAL", {5, 0, 2, 2}, V(HkModal) | V(HkString) | V(HkEngine), 0, ER | EF | EH, {1, 6, 1, 1, 0}, GsyBell,
   C(HkBody) | C(HkComb) | C(HkFilter), C(HkDiffuse) | C(HkTape), 0, 15, 100, 30, 30, 50, 0, 1, 3, M(HkLfo) | M(HkFunction) | M(HkUncertain), 60, 90, 1},
  {"RUST", {4, 2, 2, 2}, V(HkRumore) | V(HkModal) | V(HkOperator), V(HkRumore) | V(HkOperator), EU | EO, {0, 0, 2, 7, 1}, -1,
   C(HkDecimate) | C(HkFolder) | C(HkLadder) | C(HkLpg), C(HkTape), 2, 40, 30, 50, 45, 65, -1, 1, 3, M(HkFunction) | M(HkBounce) | M(HkLfo), 15, 35, -1},
  {"INSECT", {3, 3, 1, 2}, V(HkOperator) | V(HkString) | V(HkRumore), V(HkOperator) | V(HkComplex), 0, {0, 1, 4, 2, 6}, -1,
   C(HkFilter) | C(HkLpg) | C(HkDecimate), C(HkTape) | C(HkEnsemble), 1, 40, 35, 55, 55, 90, 2, 2, 4, M(HkUncertain) | M(HkLfo) | M(HkLorenz), 15, 40, 1},
  {"TIDAL", {3, 3, 1, 3}, V(HkSwarm) | V(HkComplex) | V(HkEngine), V(HkSwarm) | V(HkComplex), EH | EA, {6, 4, 0, 0, 0}, GsyPad,
   C(HkLpg) | C(HkFilter) | C(HkComb), C(HkEnsemble) | C(HkDiffuse) | C(HkTape), 0, 10, 90, 35, 25, 40, 0, 2, 4, M(HkLfo) | M(HkLorenz) | M(HkUncertain), 55, 85, 0},
  {"FURNACE", {2, 2, 5, 1}, V(HkOperator) | V(HkSwarm) | V(HkComplex), V(HkOperator) | V(HkSwarm), 0, {1, 1, 5, 2, 1}, -1,
   C(HkLadder) | C(HkFolder) | C(HkFilter), C(HkTape), 2, 30, 20, 55, 35, 60, -1, 2, 3, M(HkLfo) | M(HkFollower) | M(HkFunction), 10, 30, -1},
  {"GLASS", {4, 1, 2, 3}, V(HkModal) | V(HkOperator) | V(HkEngine), V(HkOperator), ER | EH, {1, 4, 1, 4, 1}, GsyBell,
   C(HkComb) | C(HkFilter) | C(HkBody), C(HkTape) | C(HkDiffuse), 0, 20, 80, 35, 35, 60, 1, 1, 3, M(HkLfo) | M(HkUncertain) | M(HkFunction), 45, 75, 2},
  {"MYCELIUM", {4, 1, 2, 2}, V(HkString) | V(HkModal) | V(HkRumore), V(HkRumore), EF, {1, 1, 2, 1, 5}, -1,
   C(HkLpg) | C(HkBody) | C(HkFilter), C(HkDiffuse) | C(HkTape), 0, 15, 70, 45, 25, 45, 0, 3, 4, M(HkUncertain) | M(HkLorenz) | M(HkFollower), 35, 65, -1},
  {"SIGNAL", {2, 5, 2, 1}, V(HkNoInput) | V(HkComplex), V(HkNoInput) | V(HkOperator), 0, {3, 0, 3, 1, 3}, -1,
   C(HkFilter) | C(HkDecimate) | C(HkComb), C(HkTape), 1, 50, 30, 55, 30, 70, 0, 2, 3, M(HkLfo) | M(HkUncertain) | M(HkFollower), 10, 35, 0},
  {"PENDULUM", {4, 1, 2, 2}, V(HkString) | V(HkModal) | V(HkOperator), V(HkOperator), EF | ER, {0, 1, 1, 6, 1}, -1,
   C(HkLpg) | C(HkComb) | C(HkFilter), C(HkTape) | C(HkDiffuse), 0, 20, 50, 40, 30, 55, 0, 2, 3, M(HkBounce) | M(HkFunction) | M(HkLfo), 30, 55, 0},
  {"ORBITER", {2, 5, 1, 2}, V(HkComplex) | V(HkSwarm), V(HkComplex) | V(HkSwarm) | V(HkOperator), 0, {7, 2, 1, 0, 0}, GsyTexture,
   C(HkFilter) | C(HkLpg), C(HkDiffuse) | C(HkTape) | C(HkEnsemble), 0, 15, 100, 40, 20, 40, 0, 2, 4, M(HkLfo) | M(HkLorenz) | M(HkUncertain), 65, 95, 0},
  {"SCRAPYARD", {3, 2, 2, 2}, V(HkRumore) | V(HkEngine) | V(HkNoInput), V(HkRumore) | V(HkNoInput), EU | EO, {0, 0, 2, 2, 6}, -1,
   C(HkDecimate) | C(HkFolder) | C(HkFilter), C(HkTape), 2, 60, 25, 65, 40, 80, 0, 2, 4, M(HkUncertain) | M(HkFunction) | M(HkBounce), 15, 40, 0},
  {"LANTERN", {5, 1, 1, 2}, V(HkString) | V(HkEngine) | V(HkOperator), V(HkOperator), EF | EH, {0, 8, 1, 1, 0}, GsyKeys,
   C(HkFilter) | C(HkLpg) | C(HkBody), C(HkTape) | C(HkEnsemble) | C(HkDiffuse), 0, 10, 60, 30, 35, 55, 0, 1, 2, M(HkLfo) | M(HkFunction), 35, 60, 0},
  {"MOLTEN", {2, 1, 6, 1}, V(HkSwarm) | V(HkComplex) | V(HkNoInput), V(HkSwarm), 0, {5, 1, 3, 0, 1}, GsyDrone,
   C(HkLadder) | C(HkFolder) | C(HkComb), C(HkTape) | C(HkDiffuse), 1, 25, 40, 45, 20, 35, -1, 2, 3, M(HkLfo) | M(HkLorenz) | M(HkFollower), 25, 55, -1},
  {"CIRCUIT", {3, 2, 1, 4}, V(HkOperator) | V(HkComplex) | V(HkModal), V(HkOperator), 0, {0, 0, 2, 7, 2}, -1,
   C(HkDecimate) | C(HkFilter) | C(HkLpg), C(HkTape), 1, 55, 20, 50, 55, 75, 0, 1, 3, M(HkFunction) | M(HkLfo) | M(HkUncertain), 10, 30, 0},
  {"HOLLOW", {4, 1, 2, 2}, V(HkRumore) | V(HkNoInput) | V(HkModal), V(HkRumore), 0, {5, 0, 1, 1, 3}, -1,
   C(HkComb) | C(HkBody) | C(HkLpg), C(HkDiffuse) | C(HkTape), 0, 15, 70, 45, 25, 45, -1, 2, 3, M(HkLfo) | M(HkUncertain) | M(HkLorenz), 45, 75, -1},
  {"VESPER", {4, 2, 1, 2}, V(HkEngine) | V(HkSwarm) | V(HkModal), V(HkSwarm) | V(HkComplex), EA | ER | EH, {2, 7, 1, 0, 0}, GsyPad,
   C(HkFilter) | C(HkLpg) | C(HkBody), C(HkEnsemble) | C(HkDiffuse), 0, 10, 90, 30, 25, 40, 0, 1, 3, M(HkLfo) | M(HkLorenz), 55, 85, 0},
  {"SPLINTER", {3, 2, 2, 3}, V(HkOperator) | V(HkComplex) | V(HkString), V(HkOperator) | V(HkComplex), 0, {0, 2, 3, 2, 5}, -1,
   C(HkFilter) | C(HkDecimate) | C(HkFolder), C(HkTape), 2, 70, 25, 55, 45, 75, 0, 1, 3, M(HkUncertain) | M(HkFunction), 10, 35, 0},
  {"TALON", {4, 2, 3, 1}, V(HkOperator) | V(HkComplex) | V(HkSwarm), V(HkOperator), EH, {0, 6, 3, 2, 0}, GsyBass,
   C(HkLadder) | C(HkFolder) | C(HkFilter), C(HkTape), 1, 20, 15, 40, 45, 65, -1, 1, 3, M(HkFunction) | M(HkLfo) | M(HkFollower), 5, 25, -1},
  {"AURORA", {3, 3, 1, 3}, V(HkModal) | V(HkSwarm) | V(HkEngine), V(HkSwarm) | V(HkComplex), ER | EA, {3, 5, 1, 0, 1}, GsyTexture,
   C(HkComb) | C(HkFilter) | C(HkBody), C(HkDiffuse) | C(HkEnsemble) | C(HkTape), 0, 30, 90, 40, 25, 45, 1, 2, 4, M(HkLfo) | M(HkLorenz) | M(HkUncertain), 60, 90, 2},
  {"SEDIMENT", {3, 1, 4, 1}, V(HkNoInput) | V(HkRumore) | V(HkSwarm), V(HkNoInput) | V(HkSwarm), 0, {9, 0, 1, 0, 0}, GsyDrone,
   C(HkLadder) | C(HkLpg) | C(HkFolder), C(HkTape) | C(HkDiffuse), 1, 15, 60, 35, 15, 30, -2, 2, 3, M(HkLfo) | M(HkLorenz), 35, 65, -2},
  {"MECHANISM", {4, 1, 2, 3}, V(HkModal) | V(HkString) | V(HkOperator), V(HkOperator), EF, {0, 1, 2, 7, 1}, -1,
   C(HkComb) | C(HkLpg) | C(HkFilter), C(HkTape), 1, 35, 30, 40, 45, 65, 0, 2, 3, M(HkBounce) | M(HkFunction) | M(HkLfo), 20, 45, 0},
  {"WRAITH", {2, 5, 1, 2}, V(HkComplex) | V(HkOperator) | V(HkSwarm), V(HkComplex) | V(HkOperator), 0, {3, 1, 4, 0, 1}, -1,
   C(HkFilter) | C(HkComb) | C(HkLpg), C(HkDiffuse) | C(HkTape), 0, 35, 85, 45, 20, 40, 0, 2, 4, M(HkLorenz) | M(HkUncertain) | M(HkLfo), 55, 85, -1},
  {"STATIC", {3, 2, 2, 2}, V(HkRumore) | V(HkNoInput), V(HkRumore) | V(HkNoInput), 0, {1, 0, 2, 2, 6}, -1,
   C(HkDecimate) | C(HkFolder) | C(HkFilter), C(HkTape), 2, 60, 20, 70, 50, 90, 0, 2, 4, M(HkUncertain) | M(HkLfo) | M(HkFollower), 10, 30, 0},
  {"ORACLE", {4, 2, 2, 2}, V(HkEngine), V(HkComplex) | V(HkSwarm) | V(HkOperator), EH | ER | EF | EA | EU | EO, {2, 6, 2, 2, 1}, -1,
   C(HkFilter) | C(HkLpg) | C(HkLadder) | C(HkComb) | C(HkBody) | C(HkFolder), C(HkTape) | C(HkDiffuse) | C(HkEnsemble), 1, 30, 55, 40, 30, 60, 0, 1, 3,
   M(HkLfo) | M(HkFunction) | M(HkUncertain) | M(HkLorenz), 30, 60, 0},
  {"TOTEM", {4, 1, 1, 3}, V(HkModal) | V(HkRumore) | V(HkString), V(HkRumore), EF | EO, {0, 0, 2, 7, 1}, -1,
   C(HkLpg) | C(HkBody) | C(HkComb), C(HkTape) | C(HkDiffuse), 1, 25, 40, 40, 35, 55, -1, 1, 3, M(HkFunction) | M(HkBounce) | M(HkUncertain), 25, 50, -1},
  {"SPECTRE", {2, 2, 1, 6}, V(HkComplex) | V(HkSwarm) | V(HkModal), V(HkComplex), 0, {4, 2, 3, 0, 1}, -1,
   C(HkFilter) | C(HkComb) | C(HkLpg), C(HkTape) | C(HkDiffuse) | C(HkEnsemble), 1, 30, 70, 45, 25, 50, 0, 2, 4, M(HkLfo) | M(HkLorenz) | M(HkUncertain), 45, 75, -1},
  {"MAGMA", {1, 1, 7, 1}, V(HkNoInput) | V(HkSwarm) | V(HkRumore), V(HkNoInput), 0, {6, 0, 3, 0, 1}, -1,
   C(HkFolder) | C(HkLadder) | C(HkDecimate), C(HkTape), 2, 30, 30, 55, 20, 40, -1, 2, 3, M(HkLfo) | M(HkFollower) | M(HkLorenz), 20, 45, -1},
  {"FILAMENT", {4, 2, 1, 2}, V(HkString) | V(HkOperator) | V(HkModal), V(HkOperator), EF | ER, {0, 2, 6, 2, 2}, -1,
   C(HkComb) | C(HkFilter) | C(HkLpg), C(HkTape) | C(HkEnsemble), 0, 25, 45, 40, 45, 70, 1, 1, 3, M(HkUncertain) | M(HkLfo) | M(HkFunction), 25, 50, 1},
};
constexpr int RecipeCount = int(sizeof recipes / sizeof *recipes);

// ---- DRUMATIC's recipes (docs/DRUMATIC.md): a row each, for power noise, rhythmic noise and industrial techno.
// DV(): the voices a recipe plays (HOLOS's own and the drums); a recipe's pattern (its styles, divisions, length and
// density), how often its SEQ answers another row (FOLLOW) and a modulator listens to one (LINK).
constexpr uint32_t DV(int k) { return k <= HkEngine ? 1u << (k - HkComplex) : 1u << (8 + k - HkKick); }
struct DrumRecipe {
  const char *name;int role;
  uint32_t voices;uint8_t engines;
  std::array<uint8_t, HolosLooseStyles> styles;   // FLOOR BACKBEAT OFFBEAT BROKEN GABBER ROLL SPARSE EUCLID STUTTER TRIBAL
  std::array<uint8_t, HolosDivisions> divisions;    // 1/4 1/8 1/8T 1/16 1/16T 1/32
  uint8_t lenLo, lenHi, densLo, densHi, follow;
  uint32_t colour, motion;uint8_t harsh, nativeChance, space, distance;
  std::array<uint8_t, HolosLayouts> layout;
  uint8_t modsLo, modsHi;uint32_t mods;uint8_t link;
  uint8_t reverbLo, reverbHi;int8_t dark, octave;
};
const DrumRecipe drums[] = {
  // ---- KICK
  {"PISTON", DrumKick, DV(HkKick), 0, {9, 0, 0, 1, 2, 0, 0, 2, 0, 1}, {0, 0, 0, 9, 0, 0}, 16, 16, 30, 45, 0,
   C(HkFilter) | C(HkFolder) | C(HkLadder), C(HkTape) | C(HkDiffuse), 1, 15, 20, 35, {6, 0, 1, 1}, 1, 2, M(HkLfo) | M(HkFunction) | M(HkUncertain), 10, 0, 12, -1, 0},
  {"GABBER", DrumKick, DV(HkKick), 0, {3, 0, 0, 0, 9, 1, 0, 0, 1, 0}, {0, 0, 0, 9, 0, 1}, 16, 16, 40, 60, 0,
   C(HkFolder) | C(HkDecimate) | C(HkLadder), C(HkTape), 2, 30, 5, 50, {6, 0, 2, 0}, 1, 3, M(HkLfo) | M(HkFunction) | M(HkFollower), 15, 0, 8, 0, 0},
  {"SUBDUCT", DrumKick, DV(HkKick), 0, {2, 0, 1, 5, 0, 0, 4, 4, 0, 2}, {1, 2, 0, 7, 1, 0}, 12, 32, 25, 45, 10,
   C(HkLadder) | C(HkLpg) | C(HkFilter), C(HkTape) | C(HkDiffuse), 1, 10, 30, 40, {5, 0, 2, 1}, 1, 3, M(HkLfo) | M(HkUncertain) | M(HkLorenz), 20, 5, 25, -2, 0},
  {"RIVET", DrumKick, DV(HkKick), 0, {3, 0, 0, 4, 0, 0, 1, 6, 2, 2}, {0, 0, 1, 8, 2, 0}, 5, 16, 35, 55, 15,
   C(HkDecimate) | C(HkFilter) | C(HkComb), C(HkTape), 2, 25, 10, 55, {5, 0, 1, 2}, 1, 3, M(HkFunction) | M(HkUncertain) | M(HkBounce), 15, 0, 18, 0, 0},
  // ---- SNARE
  {"FORGE", DrumSnare, DV(HkSnare), 0, {0, 9, 0, 2, 0, 0, 0, 0, 1, 0}, {0, 0, 0, 9, 0, 0}, 16, 16, 30, 45, 10,
   C(HkFilter) | C(HkFolder) | C(HkLadder), C(HkTape) | C(HkDiffuse), 1, 20, 40, 35, {5, 0, 1, 2}, 1, 2, M(HkLfo) | M(HkFunction), 15, 15, 40, 0, 0},
  {"SHRAPNEL", DrumSnare, DV(HkSnare) | DV(HkBurst), 0, {0, 3, 0, 7, 0, 1, 2, 2, 4, 0}, {0, 0, 1, 7, 2, 1}, 12, 32, 30, 55, 15,
   C(HkDecimate) | C(HkFolder) | C(HkFilter), C(HkTape), 2, 40, 20, 60, {4, 0, 2, 2}, 2, 3, M(HkUncertain) | M(HkFunction) | M(HkLfo), 20, 5, 30, 0, 0},
  {"CLAPTRAP", DrumSnare, DV(HkClap), 0, {0, 9, 2, 1, 0, 0, 0, 0, 1, 0}, {0, 0, 0, 9, 0, 0}, 16, 16, 30, 45, 10,
   C(HkFilter) | C(HkComb) | C(HkDecimate), C(HkDiffuse) | C(HkTape), 1, 20, 45, 40, {5, 0, 1, 2}, 1, 2, M(HkLfo) | M(HkUncertain), 10, 20, 45, 0, 0},
  {"BREAKER", DrumSnare, DV(HkSnare) | DV(HkClap), 0, {0, 2, 0, 4, 0, 3, 0, 0, 9, 1}, {0, 0, 1, 6, 3, 2}, 8, 32, 35, 60, 20,
   C(HkFilter) | C(HkDecimate) | C(HkComb), C(HkTape), 2, 35, 25, 55, {4, 0, 2, 2}, 2, 3, M(HkUncertain) | M(HkFunction) | M(HkBounce), 25, 10, 35, 0, 0},
  // ---- HATS
  {"SWARF", DrumHats, DV(HkHats), 0, {0, 0, 2, 1, 0, 9, 0, 2, 1, 0}, {0, 0, 0, 8, 1, 2}, 16, 16, 50, 75, 0,
   C(HkFilter) | C(HkDecimate), C(HkTape) | C(HkEnsemble), 1, 15, 15, 40, {6, 0, 1, 2}, 1, 3, M(HkLfo) | M(HkUncertain) | M(HkLorenz), 20, 5, 25, 1, 0},
  {"TICKER", DrumHats, DV(HkHats), 0, {0, 0, 9, 1, 0, 1, 0, 1, 0, 1}, {0, 2, 0, 8, 0, 0}, 8, 16, 35, 55, 10,
   C(HkFilter) | C(HkComb), C(HkTape) | C(HkDiffuse), 1, 15, 30, 35, {6, 0, 1, 2}, 1, 2, M(HkLfo) | M(HkFunction), 15, 10, 35, 1, 0},
  {"SPARKS", DrumHats, DV(HkHats) | DV(HkBurst), 0, {0, 0, 1, 5, 0, 3, 1, 2, 5, 0}, {0, 0, 1, 5, 3, 4}, 7, 32, 35, 65, 20,
   C(HkDecimate) | C(HkFilter) | C(HkComb), C(HkTape), 2, 40, 20, 60, {4, 0, 2, 2}, 2, 4, M(HkUncertain) | M(HkLorenz) | M(HkLfo), 25, 5, 30, 1, 0},
  {"FILINGS", DrumHats, DV(HkHats) | DV(HkRumore), 0, {0, 0, 2, 3, 0, 5, 2, 4, 1, 1}, {0, 0, 2, 6, 3, 1}, 9, 24, 40, 65, 15,
   C(HkFilter) | C(HkDecimate) | C(HkLpg), C(HkTape) | C(HkDiffuse), 1, 25, 25, 50, {5, 0, 2, 2}, 1, 3, M(HkLfo) | M(HkUncertain), 20, 10, 30, 0, 0},
  // ---- METAL
  {"ANVIL", DrumMetal, DV(HkClang), 0, {1, 1, 1, 3, 0, 0, 7, 3, 0, 2}, {1, 3, 1, 6, 1, 0}, 12, 32, 20, 40, 25,
   C(HkComb) | C(HkFilter) | C(HkFolder), C(HkTape) | C(HkDiffuse), 1, 20, 40, 45, {5, 0, 2, 2}, 1, 3, M(HkFunction) | M(HkUncertain) | M(HkLfo), 25, 20, 50, 0, 0},
  {"GIRDER", DrumMetal, DV(HkClang) | DV(HkModal), 0, {0, 0, 1, 2, 0, 0, 2, 9, 1, 3}, {0, 1, 1, 8, 1, 0}, 5, 16, 30, 50, 15,
   C(HkComb) | C(HkBody) | C(HkFilter), C(HkTape), 1, 25, 30, 45, {5, 0, 2, 2}, 1, 3, M(HkLfo) | M(HkBounce) | M(HkFunction), 20, 15, 40, 0, 0},
  {"BELLTOWER", DrumMetal, DV(HkModal) | DV(HkClang) | DV(HkEngine), ER, {0, 0, 0, 2, 0, 0, 4, 4, 0, 6}, {1, 3, 1, 5, 1, 0}, 6, 24, 25, 45, 15,
   C(HkComb) | C(HkBody) | C(HkFilter), C(HkDiffuse) | C(HkTape), 0, 10, 60, 40, {5, 0, 2, 2}, 1, 3, M(HkLfo) | M(HkUncertain), 15, 30, 60, 1, 0},
  {"CHAINS", DrumMetal, DV(HkClang) | DV(HkBurst), 0, {0, 0, 0, 6, 0, 1, 2, 2, 5, 1}, {0, 1, 1, 6, 2, 1}, 7, 32, 30, 55, 25,
   C(HkDecimate) | C(HkComb) | C(HkFolder), C(HkTape), 2, 40, 25, 60, {3, 0, 4, 2}, 2, 4, M(HkUncertain) | M(HkFunction) | M(HkFollower), 30, 10, 35, -1, 0},
  // ---- NOISE
  {"WHITEOUT", DrumNoise, DV(HkBurst), 0, {6, 1, 2, 1, 2, 1, 0, 1, 1, 0}, {0, 1, 0, 8, 0, 1}, 16, 16, 35, 55, 10,
   C(HkFolder) | C(HkDecimate) | C(HkFilter) | C(HkLadder), C(HkTape), 2, 40, 10, 55, {4, 0, 3, 2}, 1, 3, M(HkLfo) | M(HkFunction) | M(HkFollower), 25, 0, 20, -1, 0},
  {"STATIC FIELD", DrumNoise, DV(HkBurst) | DV(HkNoInput), 0, {0, 0, 1, 4, 0, 2, 4, 3, 3, 0}, {0, 1, 1, 6, 2, 1}, 9, 32, 30, 55, 20,
   C(HkDecimate) | C(HkFilter) | C(HkComb), C(HkTape) | C(HkDiffuse), 2, 45, 25, 65, {3, 0, 4, 3}, 2, 4, M(HkUncertain) | M(HkLorenz) | M(HkLfo), 30, 10, 35, 0, 0},
  {"GRINDER", DrumNoise, DV(HkBurst) | DV(HkRumore), 0, {4, 0, 1, 3, 3, 2, 0, 2, 2, 1}, {0, 1, 0, 7, 1, 2}, 12, 16, 40, 65, 15,
   C(HkFolder) | C(HkDecimate) | C(HkLadder), C(HkTape), 2, 45, 10, 60, {4, 0, 4, 1}, 2, 3, M(HkLfo) | M(HkFunction) | M(HkFollower), 25, 0, 20, -1, 0},
  {"ZAPPER", DrumNoise, DV(HkBurst), 0, {0, 0, 1, 4, 0, 1, 3, 2, 7, 1}, {0, 1, 2, 5, 3, 3}, 5, 32, 25, 50, 25,
   C(HkFilter) | C(HkComb) | C(HkDecimate), C(HkTape) | C(HkDiffuse), 2, 35, 30, 60, {4, 0, 2, 2}, 2, 3, M(HkUncertain) | M(HkBounce) | M(HkFunction), 25, 10, 40, 1, 0},
  // ---- PERC
  {"TOMS", DrumPerc, DV(HkKick) | DV(HkModal), 0, {0, 0, 0, 3, 0, 1, 2, 4, 1, 9}, {0, 1, 2, 6, 2, 0}, 12, 16, 30, 50, 15,
   C(HkFilter) | C(HkLpg) | C(HkComb), C(HkTape) | C(HkDiffuse), 1, 15, 40, 45, {5, 0, 1, 2}, 1, 3, M(HkLfo) | M(HkFunction), 15, 15, 40, 0, 0},
  {"WOODWORK", DrumPerc, DV(HkModal) | DV(HkString) | DV(HkClap), 0, {0, 0, 2, 4, 0, 0, 2, 5, 1, 5}, {0, 1, 2, 6, 3, 0}, 5, 24, 30, 55, 20,
   C(HkLpg) | C(HkFilter) | C(HkBody), C(HkTape) | C(HkDiffuse), 1, 20, 35, 50, {5, 0, 1, 2}, 1, 3, M(HkUncertain) | M(HkBounce), 20, 15, 40, 0, 0},
  {"CIRCUIT BENT", DrumPerc, DV(HkOperator) | DV(HkClang) | DV(HkHats), 0, {0, 0, 1, 5, 0, 2, 2, 3, 6, 0}, {0, 1, 1, 4, 3, 4}, 5, 32, 30, 60, 25,
   C(HkDecimate) | C(HkFilter) | C(HkFolder), C(HkTape), 2, 50, 20, 70, {3, 0, 3, 3}, 2, 4, M(HkUncertain) | M(HkLorenz) | M(HkFunction), 30, 5, 30, 1, 0},
  // ---- TEXTURE
  {"TURBINE", DrumTexture, DV(HkRumore) | DV(HkNoInput) | DV(HkSwarm), 0, {2, 0, 1, 2, 0, 0, 6, 3, 0, 0}, {5, 4, 1, 2, 0, 0}, 4, 16, 30, 60, 10,
   C(HkLadder) | C(HkLpg) | C(HkComb) | C(HkFolder), C(HkTape) | C(HkDiffuse), 1, 30, 50, 45, {3, 1, 4, 2}, 2, 4, M(HkLfo) | M(HkLorenz) | M(HkUncertain) | M(HkFollower), 40, 25, 55, -1, -1},
  {"PYLON", DrumTexture, DV(HkNoInput) | DV(HkComplex) | DV(HkEngine), EA | EU, {3, 0, 0, 2, 0, 0, 5, 4, 0, 0}, {6, 3, 1, 1, 0, 0}, 4, 16, 30, 60, 15,
   C(HkFilter) | C(HkComb) | C(HkLadder), C(HkDiffuse) | C(HkTape) | C(HkEnsemble), 1, 30, 60, 45, {3, 2, 3, 2}, 2, 4, M(HkLfo) | M(HkLorenz) | M(HkUncertain), 40, 30, 60, -1, -1},
  {"SMOKESTACK", DrumTexture, DV(HkRumore) | DV(HkBurst) | DV(HkSwarm), 0, {0, 0, 0, 3, 0, 1, 6, 3, 2, 0}, {3, 3, 1, 3, 1, 0}, 5, 24, 25, 50, 20,
   C(HkDecimate) | C(HkFolder) | C(HkLpg), C(HkTape) | C(HkDiffuse), 2, 40, 45, 55, {3, 1, 4, 2}, 2, 4, M(HkUncertain) | M(HkLorenz) | M(HkFollower), 40, 20, 50, -2, -1},
  // ---- PULSE
  {"ACID BATH", DrumPulse, DV(HkOperator) | DV(HkComplex), 0, {1, 0, 2, 6, 0, 4, 0, 3, 1, 1}, {0, 1, 0, 9, 0, 0}, 16, 16, 45, 70, 5,
   C(HkLadder) | C(HkFilter) | C(HkFolder), C(HkTape), 1, 15, 15, 45, {5, 2, 1, 1}, 2, 3, M(HkLfo) | M(HkFunction) | M(HkFollower), 25, 5, 25, 0, -1},
  {"DRILL", DrumPulse, DV(HkComplex) | DV(HkSwarm) | DV(HkKick), 0, {2, 0, 3, 2, 2, 3, 0, 5, 2, 1}, {0, 1, 1, 8, 1, 1}, 8, 16, 45, 70, 10,
   C(HkLadder) | C(HkFolder) | C(HkDecimate), C(HkTape), 2, 25, 10, 50, {5, 2, 2, 1}, 2, 3, M(HkLfo) | M(HkFunction) | M(HkUncertain), 25, 0, 20, -1, -1},
  {"MAINS", DrumPulse, DV(HkNoInput) | DV(HkOperator) | DV(HkEngine), EH | EO, {4, 0, 2, 3, 0, 2, 1, 4, 0, 1}, {0, 2, 1, 7, 1, 0}, 8, 16, 40, 65, 10,
   C(HkLadder) | C(HkLpg) | C(HkFilter), C(HkTape) | C(HkEnsemble), 1, 20, 20, 45, {5, 1, 2, 1}, 2, 3, M(HkLfo) | M(HkFunction) | M(HkFollower), 30, 5, 25, -1, -1},
};
constexpr int DrumCount = int(sizeof drums / sizeof *drums);
// A drum recipe as a HOLOS recipe (what the processors', the values' and the modulators' draws read).
Recipe asRecipe(const DrumRecipe &d) {
  Recipe r{};
  r.name = d.name; r.layout = d.layout; r.voices = d.voices & 0xffu;
  r.partners = V(HkComplex) | V(HkOperator) | V(HkSwarm) | V(HkRumore) | V(HkNoInput);
  r.engines = d.engines ? d.engines : uint8_t(0x3f); r.seq = {0, 0, 0, 0, 0}; r.style = -1;
  r.colour = d.colour; r.motion = d.motion; r.harsh = d.harsh; r.nativeChance = d.nativeChance; r.space = d.space; r.distance = d.distance;
  r.tempoLo = r.tempoHi = 60; r.octave = d.octave; r.modsLo = d.modsLo; r.modsHi = d.modsHi; r.mods = d.mods;
  r.reverbLo = d.reverbLo; r.reverbHi = d.reverbHi; r.dark = d.dark;
  return r;
}

int pickMask(Rng &r, uint32_t mask, int first, int count) {
  int n = 0, pool[32];
  for (int k = 0; k < count; ++k) if (mask >> k & 1) pool[n++] = first + k;
  return n ? pool[r.below(n)] : -1;
}
constexpr int VoiceKinds = HkEngine - HkComplex + 1, ColourKinds = HkEnsemble - HkLpg + 1, ModKinds = HkBounce - HkLfo + 1;
bool continuous(int kind) { return kind == HkComplex || kind == HkOperator || kind == HkSwarm || kind == HkRumore || kind == HkNoInput; }
bool struck(int kind) { return kind == HkString || kind == HkModal || kind == HkEngine || kind == HkOperator || holosIsDrum(kind); }

// A module's values about its homes: `distance` 0 .. 1. Held ones stay home; stepped ones are drawn among their choices.
void drawValuesOf(HolosModule &m, Rng &r, float distance, const Recipe &rc) {
  const int dark = rc.dark;
  if (m.kind == HkNative) {
    const auto *i = native(m.sub);
    if (!i) return;
    for (int k = 0; k < std::min(i->count, NativeMix); ++k) {
      const auto &np = i->params[k];
      int v = np.def;
      if (np.unit == NativeUnit::Choice || np.unit == NativeUnit::Division || np.unit == NativeUnit::Toggle) { if (r.chance(.6f)) v = np.lo + r.below(np.hi - np.lo + 1); }
      else if (r.chance(.75f)) v = int(np.def + r.range(-1, 1) * distance * 60);
      m.v[size_t(k)] = int16_t(std::clamp(v, int(np.lo), int(np.hi)) * 10);
    }
    m.v[NativeMix] = int16_t(std::clamp(int(i->mix * 10 * r.range(.55f, 1.f)), 300, 1000));
    return;
  }
  const auto &k = kinds[std::clamp(int(m.kind), 0, HolosKinds - 1)];
  auto drawP = [&](const P &p) {
    int v = p.home;
    if (p.flags & Held) v = p.home;
    else if (p.steps) { if (r.chance(.65f)) v = r.below(p.steps); }
    else if (r.chance(.8f)) { const float away = r.range(.15f, 1.f) * distance * 500; v = int(p.home + (r.chance(.5f) ? away : -away)); }
    m.v[size_t(p.v)] = int16_t(p.steps ? std::clamp(v, 0, p.steps - 1) : std::clamp(v, 0, HolosPMax));
  };
  for (int i = 0; i < k.count; ++i) drawP(k.p[i]);
  if (isPartner(m)) for (const auto &p : pPartner) drawP(p);
  // the recipe's darkness: filters closed or opened about their draw
  const int shift = dark * 90;
  if (m.kind == HkFilter) m.v[1] = int16_t(std::clamp(m.v[1] + shift, 120, 980));
  if (m.kind == HkLadder) m.v[0] = int16_t(std::clamp(m.v[0] + shift, 120, 980));
  if (m.kind == HkLpg) m.v[0] = int16_t(std::clamp(m.v[0] + shift, 150, 1000));
  if (m.kind == HkString || m.kind == HkModal) m.v[m.kind == HkString ? 2 : 3] = int16_t(std::clamp(m.v[m.kind == HkString ? 2 : 3] + shift, 80, 1000));
}

// DRUMATIC: how many of its patches may hold a delay of their own. The rest leave it to the row's DELAY send.
constexpr float DrumEcho = .15f;

// One processor of a role: an own module or a native effect, within the recipe's harshness and the patch's budget.
HolosModule drawStage(Rng &r, const Recipe &rc, int role, int &nativeCost, bool &destructive) {
  HolosModule m;
  const bool tryNative = rc.harsh <= 2 && r.below(100) < rc.nativeChance;
  if (tryNative) {
    int pool[64], n = 0;
    for (FxType t : nativeAllowed) {
      const int idx = nativeIndex(t);
      if (idx < 0) continue;
      const auto &i = nativeInfo(idx);
      if (!rc.echo && echoing(idx)) continue;
      if (i.harshness > rc.harsh || (destructive && i.harshness >= 2) || nativeCost + i.cost > 6) continue;
      if (nativeRole(i) != role && !(role == HrMotion && nativeRole(i) == HrColour && r.chance(.25f))) continue;
      pool[n++] = idx;
    }
    if (n) {
      m.kind = HkNative; m.sub = int16_t(pool[r.below(n)]);
      nativeCost += nativeInfo(m.sub).cost; destructive |= nativeInfo(m.sub).harshness >= 2;
      return m;
    }
  }
  uint32_t mask = 0;
  for (int k = HkLpg; k <= HkEnsemble; ++k) if (kinds[k].role == role) mask |= C(k);
  if (!rc.echo) mask &= ~C(HkTape);
  uint32_t mine = (rc.colour | rc.motion) & mask;
  if (destructive) mine &= ~(C(HkFolder) | C(HkDecimate));
  if (!mine) mine = mask & ~(C(HkFolder) | C(HkDecimate));
  if (!mine) mine = mask;
  m.kind = int16_t(pickMask(r, mine, HkLpg, ColourKinds));
  if (m.kind == HkFolder || m.kind == HkDecimate) destructive = true;
  return m;
}

void drawVoice(HolosModule &m, Rng &r, const Recipe &rc, int kind) {
  m = HolosModule{};
  m.kind = int16_t(kind); m.seed = r.next() | 1;
  if (kind == HkEngine) {
    int pool[8], n = 0;
    for (int e = 0; e < GranolaSynthEngines; ++e) if (rc.engines >> e & 1) pool[n++] = e;
    const int e = n ? pool[r.below(n)] : GeHybrid;
    m.sub = int16_t(e); m.sub2 = int16_t(r.below(std::max(1, granolaSynthRecipes(e))));
  }
}

// The macros: one knob from every module first (so none of the rack is out of reach), then the principal knobs, no
// module more than twice; each a window of its knob's travel, a third of them reversed (VASCULAR's drawRoutes).
void drawMacrosOf(HolosPatch &h, Rng &r) {
  struct Cand { int unit, param;float w; };
  Cand cands[160];int n = 0;
  for (int u = 0; u < HolosUnits; ++u) {
    const auto &m = h.unit[size_t(u)];
    if (m.kind == HkNone || u >= HuMod1) continue;
    int shown[16];const int c = holosShown(m, shown);
    for (int i = 0; i < c && n < 160; ++i) {
      if (!holosParamMovable(m, shown[i])) continue;
      const float w = u == HuSeq ? .5f : i < 3 ? 1.f : .5f;
      cands[n++] = {u, shown[i], w};
    }
  }
  std::array<HolosRoute, HolosMacros> out{};int taken = 0;
  int perUnit[HolosUnits]{};
  auto take = [&](auto ok) {
    float sum = 0;for (int i = 0; i < n; ++i) if (ok(cands[i])) sum += cands[i].w;
    if (sum <= 0) return false;
    float x = r.unit() * sum;
    for (int i = 0; i < n; ++i) {
      if (!ok(cands[i])) continue;
      if ((x -= cands[i].w) > 0 && i + 1 < n) continue;
      auto &o = out[size_t(taken++)];o.unit = int8_t(cands[i].unit); o.param = int8_t(cands[i].param);
      ++perUnit[cands[i].unit]; cands[i] = cands[--n];
      return true;
    }
    return false;
  };
  for (int u = HuVoice; u <= HuOut && taken < HolosMacros; ++u) take([&](const Cand &c) { return c.unit == u; });
  while (taken < HolosMacros && take([&](const Cand &c) { return perUnit[c.unit] < 2; })) {}
  while (taken < HolosMacros && take([&](const Cand &) { return true; })) {}
  for (int i = 0; i < taken; ++i) {
    auto &o = out[size_t(i)];
    const float w = r.range(.5f, 1.f), s = r.unit() * (1 - w);
    int lo = int(s * HolosPMax), hi = int((s + w) * HolosPMax);
    if (r.chance(.3f)) std::swap(lo, hi);
    o.lo = int16_t(lo); o.hi = int16_t(hi);
  }
  h.macro = out;
}

int drawTarget(const HolosPatch &h, int self, Rng &r) {
  int list[160];const int n = holosTargets(h, self, list, 160);
  if (!n) return HuVoice * 16 + 1;
  // the sound's modules first (a modulator moving another is the exception), principal knobs before the rest
  for (int tries = 0; tries < 8; ++tries) {
    const int t = list[r.below(n)];const int u = t / 16;
    if (u >= HuMod1 && tries < 6) continue;
    if (u == HuSeq && tries < 4 && r.chance(.6f)) continue;
    return t;
  }
  return list[r.below(n)];
}

// Every draw made playable: what a draw may do that no patch should.
void settle(HolosPatch &h, Rng &r) {
  auto &voice = h.unit[HuVoice], &vca = h.unit[HuVca], &seq = h.unit[HuSeq], &out = h.unit[HuOut];
  // A struck voice keeps its ring: the VCA opens fully and lets it go slowly.
  if (struck(voice.kind)) { vca.v[0] = int16_t(std::min<int>(vca.v[0], 150)); vca.v[2] = int16_t(std::max<int>(vca.v[2], 850)); vca.v[3] = int16_t(std::max<int>(vca.v[3], 650)); }
  // A drone holds: the VCA's sustain up, the gate long.
  if (seq.kind == HkDrone) { vca.v[2] = int16_t(std::max<int>(vca.v[2], 750)); seq.v[2] = int16_t(std::max<int>(seq.v[2], 800)); }
  vca.v[2] = int16_t(std::max<int>(vca.v[2], 250));
  // Never a voice drowned: no LPG or filter shut with nothing to open it, the partner's cross bounded.
  for (int u = HuStageA; u <= HuStageC; ++u) {
    auto &m = h.unit[size_t(u)];
    if (m.kind == HkLpg) m.v[0] = int16_t(std::max<int>(m.v[0], 300));
    if (m.kind == HkFilter && m.v[0] == 2) m.v[1] = int16_t(std::min<int>(m.v[1], 700));   // (a high pass left room)
    if (m.kind == HkFilter) m.v[1] = int16_t(std::max<int>(m.v[1], 200));
    if (m.kind == HkTape) m.v[1] = int16_t(std::min<int>(m.v[1], 780));
    if (m.kind == HkComb) m.v[1] = int16_t(std::clamp<int>(m.v[1], 120, 880));
    if (m.kind == HkFolder) m.v[0] = int16_t(std::min<int>(m.v[0], 750));
    if (m.kind == HkDecimate) m.v[0] = int16_t(std::max<int>(m.v[0], 250));
  }
  if (h.unit[HuPartner].kind != HkNone) h.unit[HuPartner].v[10] = int16_t(std::clamp<int>(h.unit[HuPartner].v[10], 200, 850));
  // The loop never past its edge; the level at home (the trim finds it).
  out.v[2] = int16_t(std::clamp<int>(out.v[2], 150, 750));
  out.v[0] = 500;
  if (voice.kind == HkNoInput) voice.v[1] = int16_t(std::clamp<int>(voice.v[1], 300, 850));
  // A Turing register, a Euclidean ring: at least two notes in them.
  if (seq.kind == HkEuclid) seq.v[5] = int16_t(std::max<int>(seq.v[5], 250));
  if (seq.kind == HkTuring || seq.kind == HkChance) seq.v[seq.kind == HkTuring ? 7 : 4] = int16_t(std::max<int>(seq.v[seq.kind == HkTuring ? 7 : 4], 300));
  // DRUMATIC: a drum is struck at once and its velocity heard; a pattern never empty.
  if (holosIsDrum(voice.kind)) { vca.v[0] = int16_t(std::min<int>(vca.v[0], 40)); vca.v[4] = int16_t(std::max<int>(vca.v[4], 550)); }
  if (seq.kind == HkPattern) seq.v[3] = int16_t(std::max<int>(seq.v[3], 150));
  if (seq.kind == HkFollow) seq.v[3] = int16_t(std::max<int>(seq.v[3], 250));
  // Modulators: each on a knob of a module that exists, never on itself.
  for (int u = HuMod1; u <= HuMod4; ++u) {
    auto &m = h.unit[size_t(u)];
    if (m.kind == HkNone) continue;
    const int t = m.v[HolosTargetParam], tu = t / 16;
    if (tu < 0 || tu >= HolosUnits || tu == u || h.unit[size_t(tu)].kind == HkNone || !holosParamMovable(h.unit[size_t(tu)], t % 16)) m.v[HolosTargetParam] = int16_t(drawTarget(h, u, r));
  }
  for (auto &rt : h.macro) if (rt.unit >= 0 && (h.unit[size_t(rt.unit)].kind == HkNone || !holosParamMovable(h.unit[size_t(rt.unit)], rt.param))) rt.unit = -1;
}

const DrumRecipe &drumOf(const HolosPatch &h) { return drums[std::clamp(int(h.recipe), 0, DrumCount - 1)]; }
Recipe recipeOf(const HolosPatch &h) { return h.family == 1 ? asRecipe(drumOf(h)) : recipes[std::clamp(int(h.recipe), 0, RecipeCount - 1)]; }
} // namespace

int holosRecipes() { return RecipeCount; }
const char *holosRecipeName(int r) { return recipes[std::clamp(r, 0, RecipeCount - 1)].name; }

void holosDraw(HolosPatch &h, uint32_t seed, int recipe) {
  Rng r(seed ^ 0x40105u);
  h = HolosPatch{};
  h.recipe = int16_t(recipe >= 0 && recipe < RecipeCount ? recipe : r.below(RecipeCount));
  const auto &rc = recipes[h.recipe];
  const float distance = rc.distance / 100.f;
  // the layout, the voice and (crossed) its partner
  int layout = r.weighted(rc.layout);
  int vk = pickMask(r, rc.voices, HkComplex, VoiceKinds);
  if (vk < 0) vk = HkComplex;
  drawVoice(h.unit[HuVoice], r, rc, vk);
  if (layout == HlCrossed) {
    const int pk = pickMask(r, rc.partners & ~V(vk) & (V(HkComplex) | V(HkOperator) | V(HkSwarm) | V(HkRumore) | V(HkNoInput)), HkComplex, VoiceKinds);
    if (pk >= 0 && continuous(pk)) { drawVoice(h.unit[HuPartner], r, rc, pk); h.unit[HuPartner].sub2 = 1; }
    else layout = HlChain;   // crossed with nobody to cross is a chain
  }
  h.layout = int16_t(layout);
  // the sequencer
  static const int seqKinds[5] = {HkDrone, HkLine, HkTuring, HkEuclid, HkChance};
  auto &seq = h.unit[HuSeq];
  seq.kind = int16_t(seqKinds[r.weighted(rc.seq)]); seq.seed = r.next() | 1;
  seq.sub = int16_t(rc.style >= 0 ? rc.style : r.below(GranolaSynthStyles));
  h.unit[HuVca].kind = HkVca;
  h.unit[HuOut].kind = HkOut;
  // the processors, by role, in signal order (colour before motion, a space last; one destructive stage at most)
  int roles[3], nr = 0;
  switch (layout) {
  case HlChain: if (r.chance(.5f)) { roles[nr++] = HrColour; roles[nr++] = HrMotion; } else { roles[nr++] = HrMotion; roles[nr++] = HrColour; } break;
  case HlCrossed: roles[nr++] = HrColour; if (r.chance(.5f)) roles[nr++] = HrMotion; break;
  case HlFeedback: roles[nr++] = HrMotion; roles[nr++] = HrColour; break;   // the smear in the loop, the colour that shapes each pass
  default: roles[nr++] = HrColour; roles[nr++] = HrMotion; break;
  }
  if (nr < 3 && r.below(100) < rc.space) roles[nr++] = HrSpace;
  int cost = 0;bool destructive = false;
  for (int i = 0; i < nr; ++i) { h.unit[size_t(HuStageA + i)] = drawStage(r, rc, roles[i], cost, destructive); h.unit[size_t(HuStageA + i)].seed = r.next() | 1; }
  // the modulators
  const int mods = rc.modsLo + r.below(rc.modsHi - rc.modsLo + 1);
  for (int i = 0; i < std::min(mods, HolosMods); ++i) {
    auto &m = h.unit[size_t(HuMod1 + i)];
    m.kind = int16_t(pickMask(r, rc.mods, HkLfo, ModKinds)); if (m.kind < 0) m.kind = HkLfo;
    m.seed = r.next() | 1;
  }
  // every value, then the targets and the macros
  for (int u = 0; u < HolosUnits; ++u) if (h.unit[size_t(u)].kind != HkNone) drawValuesOf(h.unit[size_t(u)], r, distance, rc);
  // the SEQ's tempo and register are the recipe's
  seq.v[0] = int16_t(std::clamp(int((r.range(rc.tempoLo, rc.tempoHi) * 2 - 30) * HolosPMax / 170), 0, HolosPMax));
  seq.v[1] = int16_t(std::clamp(2 + rc.octave, 0, 4));
  if (vk == HkEngine) h.unit[HuVoice].v[0] = 2;
  for (int u = HuMod1; u <= HuMod4; ++u) if (h.unit[size_t(u)].kind != HkNone) h.unit[size_t(u)].v[HolosTargetParam] = int16_t(drawTarget(h, u, r));
  drawMacrosOf(h, r);
  h.space = int16_t((rc.reverbLo + r.below(rc.reverbHi - rc.reverbLo + 1)) * 10);
  settle(h, r);
}

// ---------------------------------------------------------------- DRUMATIC's draws
namespace {
// Another row for a FOLLOW or a LINK to listen to: the kick's or the snare's most often.
int otherRow(Rng &r, int row) {
  for (int tries = 0; tries < 8; ++tries) {
    const int c = r.chance(.45f) ? 0 : r.chance(.4f) ? 1 : r.below(HolosRowsMax);
    if (c != row) return c;
  }
  return row == 0 ? 1 : 0;
}
int pickDrumVoice(Rng &r, uint32_t mask) {
  int pool[16], n = 0;
  for (int k = HkComplex; k <= HkEngine; ++k) if (mask & DV(k)) pool[n++] = k;
  for (int k = HkKick; k <= HkClap; ++k) if (mask & DV(k)) pool[n++] = k;
  return n ? pool[r.below(n)] : HkKick;
}
// A SEQ's values in the recipe's ranges: a PATTERN's division, length, style and density; a FOLLOW's row and delay.
// A PATTERN's length: one that meets the bar (8, 16, 32 and the like; 3, 6, 12, 24 on a triplet division, so it comes
// round with the beat), now and then (one in eight) any length of the recipe's, a polymeter.
int drumLength(Rng &r, const DrumRecipe &d, int division) {
  const bool triplet = division == 2 || division == 4;
  static const int even[] = {16, 16, 16, 8, 8, 32, 12, 24, 4}, three[] = {12, 12, 24, 6, 3};
  if (!r.chance(.125f)) {
    int pick[16], n = 0;
    if (triplet) { for (int l : three) if (l >= d.lenLo && l <= d.lenHi) pick[n++] = l; }
    else for (int l : even) if (l >= d.lenLo && l <= d.lenHi) pick[n++] = l;
    if (n) return pick[r.below(n)];
    if (triplet) return 12;
  }
  return d.lenLo + r.below(d.lenHi - d.lenLo + 1);
}
// The figure a drum of a role plays in a structured rhythm (rhythm_shape.hpp)
int figureOf(int role) { return role == DrumKick ? RfGround : role == DrumSnare ? RfAnswer : role == DrumHats ? RfSteady : role == DrumTexture ? RfLong : RfMotif; }
// structured: a figure in place of a STYLE, on sixteenths mostly, never on a clock that swarms; crowded: rolls allowed
void drumSeqValues(HolosModule &seq, Rng &r, const DrumRecipe &d, int row, bool structured = false, bool crowded = true) {
  const float distance = d.distance / 100.f;
  if (seq.kind == HkPattern) {
    seq.v[0] = int16_t(r.weighted(d.divisions));
    if (structured) {   // 1/32 is 1/16; a triplet clock now and then only
      if (seq.v[0] == 5) seq.v[0] = 3;
      if (seq.v[0] == 2 || seq.v[0] == 4) seq.v[0] = int16_t(r.chance(.25f) ? 2 : 3);
    }
    const int len = drumLength(r, d, seq.v[0]);
    seq.v[1] = int16_t(std::clamp(len - 3, 0, 29));
    seq.v[2] = int16_t(r.chance(.2f) ? r.below(HolosLooseStyles) : r.weighted(d.styles));   // (now and then a style from outside the recipe)
    if (!crowded && (seq.v[2] == 4 || seq.v[2] == 5 || seq.v[2] == 8)) seq.v[2] = int16_t(r.chance(.5f) ? 3 : 7);   // (GABBER, ROLL, STUTTER: BROKEN or EUCLID)
    if (structured) seq.v[2] = int16_t(HolosLooseStyles + (d.role == DrumPulse && r.chance(.5f) ? int(RfGround) : figureOf(d.role)));
    seq.v[3] = int16_t((d.densLo + r.below(d.densHi - d.densLo + 1)) * 10);
    seq.v[4] = int16_t(r.range(250, 750));
    seq.v[5] = int16_t(r.chance(.55f) ? r.range(0, 120) : r.range(80, 200 + distance * 500));
    seq.v[6] = int16_t(r.chance(.5f) ? r.range(0, 90) : r.range(60, 120 + distance * 380));
    seq.v[7] = int16_t(structured || r.chance(.7f) ? 0 : r.below(std::min(16, len)));
    seq.v[8] = int16_t(d.role == DrumPulse || d.role == DrumTexture ? r.below(5) : r.chance(.85f) ? 0 : r.below(4));
    seq.v[9] = int16_t(d.role == DrumTexture ? r.range(650, 950) : d.role == DrumPulse ? r.range(250, 600) : r.range(150, 500));
  } else {
    seq.v[0] = int16_t(row >= 0 ? otherRow(r, row) : r.below(HolosRowsMax));
    seq.v[1] = int16_t(r.chance(.5f) ? r.below(3) : r.below(9));
    seq.v[2] = int16_t(r.weighted(d.divisions));
    seq.v[3] = int16_t(r.range(450, 1000));
    seq.v[4] = int16_t(r.chance(.7f) ? 0 : r.below(4));
    seq.v[5] = int16_t(r.chance(.7f) ? 0 : 1);
    seq.v[6] = int16_t(r.range(250, 750));
    seq.v[7] = int16_t(d.role == DrumTexture ? r.range(600, 950) : r.range(150, 500));
    seq.v[8] = int16_t(d.role == DrumPulse || d.role == DrumTexture ? r.below(5) : 0);
  }
}
// The macros that pointed at a unit whose kind changed find another knob.
void refillMacros(HolosPatch &h, int unit, Rng &r) {
  for (auto &rt : h.macro) if (rt.unit == unit && !holosParamMovable(h.unit[size_t(unit)], rt.param)) rt.unit = -1;
  int free = 0;for (auto &rt : h.macro) free += rt.unit < 0;
  if (!free) return;
  HolosPatch fresh = h;drawMacrosOf(fresh, r);
  int k = 0;for (auto &rt : h.macro) if (rt.unit < 0) { while (k < HolosMacros && fresh.macro[size_t(k)].unit < 0) ++k; if (k < HolosMacros) rt = fresh.macro[size_t(k++)]; }
}
} // namespace

const char *holosDrumRoleName(int role) {
  static const char *n[DrumRoles] = {"KICK", "SNARE", "HATS", "METAL", "NOISE", "PERC", "TEXTURE", "PULSE"};
  return n[std::clamp(role, 0, DrumRoles - 1)];
}
int holosDrumRecipes() { return DrumCount; }
const char *holosDrumRecipeName(int r) { return drums[std::clamp(r, 0, DrumCount - 1)].name; }
int holosDrumRecipeRole(int r) { return drums[std::clamp(r, 0, DrumCount - 1)].role; }
int holosDrumRecipeOfRole(int role, uint32_t seed) {
  Rng r(seed ^ 0x501eu);
  int pool[DrumCount], n = 0;
  for (int k = 0; k < DrumCount; ++k) if (drums[k].role == role) pool[n++] = k;
  return n ? pool[r.below(n)] : r.below(DrumCount);
}
bool holosEchoes(const HolosPatch &h) {
  for (int u = HuStageA; u <= HuStageC; ++u) { const auto &m = h.unit[size_t(u)];if (m.kind == HkTape || (m.kind == HkNative && echoing(m.sub))) return true; }
  return false;
}
const char *holosNameOf(const HolosPatch &h) { return h.family == 1 ? holosDrumRecipeName(h.recipe) : holosRecipeName(h.recipe); }
float holosDrumHz(int kind, float t) {
  t = std::clamp(t, 0.f, 1.f);
  switch (kind) {
  case HkKick: return 28.f * std::pow(5.f, t);        // 28 .. 140
  case HkSnare: return 110.f * std::pow(3.6f, t);     // 110 .. 400
  case HkHats: return 180.f * std::pow(4.5f, t);      // 180 .. 810 (the squares' base)
  case HkClang: return 70.f * std::pow(40.f, t);      // 70 .. 2800
  case HkBurst: return 60.f * std::pow(100.f, t);     // 60 .. 6000
  case HkClap: return 500.f * std::pow(6.f, t);       // 500 .. 3000 (its band)
  default: return 110.f;
  }
}
// ---- a PATTERN's steps: the STYLE's shape, then the draw's own (a few steps anywhere, now and then an anchor dropped),
// so that every seed is a rhythm of its own
int holosPatternBeat(int division) { return division == 2 || division == 4 ? 3 : 4; }
void holosDrumWeights(uint32_t seed, int style, int len, float *weight, float *accent, int beat) {
  len = std::clamp(len, 1, HolosPatternMax);
  if (style >= HolosLooseStyles) {   // a structured figure: its steps in their order, so DENSITY adds them one by one
    static_assert(HolosPatternMax == RhythmShapeMax && HolosPatternStyles - HolosLooseStyles == RhythmFigures, "a STYLE for every figure");
    const RhythmShape shape = rhythmShape(seed, style - HolosLooseStyles, len, beat);
    for (int i = 0; i < HolosPatternMax; ++i) { weight[i] = 0; accent[i] = shape.accent[i]; }
    for (int k = 0; k < len; ++k) weight[shape.order[k]] = 1.f - float(k) * .94f / float(len);
    return;
  }
  struct G { uint32_t s; float uni() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return (float(int32_t(s)) * (1.f / 2147483648.f)) * .5f + .5f; } } g{(seed ^ (0x9e3779b9u * uint32_t(style + 1))) | 1};
  for (int i = 0; i < 8; ++i) g.uni();
  auto u = [&] { return g.uni(); };
  std::array<float, HolosPatternMax> w{}, a{};
  for (int i = 0; i < HolosPatternMax; ++i) { w[size_t(i)] = .04f + .26f * u(); a[size_t(i)] = (i % 4 == 0 ? .55f : .15f) + .45f * u(); }
    switch (style) {
    case 0: for (int i = 0; i < len; ++i) { if (i % 4 == 0) w[size_t(i)] = .95f + .05f * u(); else if (i % 4 == 2) w[size_t(i)] = .3f + .25f * u(); } break;   // FLOOR
    case 1: for (int i = 0; i < len; ++i) { if (i % 8 == 4) w[size_t(i)] = .95f + .05f * u(); else if (i % 8 == 0) w[size_t(i)] = .25f + .2f * u(); else if (i % 2) w[size_t(i)] = .15f + .35f * u(); } break;   // BACKBEAT
    case 2: for (int i = 0; i < len; ++i) { if (i % 4 == 2) { w[size_t(i)] = .95f + .05f * u(); a[size_t(i)] = .7f + .3f * u(); } else if (i % 2) w[size_t(i)] = .25f + .35f * u(); } break;   // OFFBEAT
    case 3: { static const int sync[] = {3, 6, 10, 11, 14, 19, 22, 27, 30};   // BROKEN
      for (int i = 0; i < len; ++i) w[size_t(i)] = std::pow(u(), 1.6f);
      for (int k = 0; k < 9; ++k) if (sync[k] < len) w[size_t(sync[k])] = std::min(1.f, w[size_t(sync[k])] + .3f + .4f * u());
      weight[0] = std::max(weight[0], .7f); break; }
    case 4: for (int i = 0; i < len; ++i) { if (i % 4 == 0) w[size_t(i)] = 1; else if (i % 4 == 3) w[size_t(i)] = .6f + .3f * u(); else w[size_t(i)] = .45f * u(); } break;   // GABBER
    case 5: for (int i = 0; i < len; ++i) { w[size_t(i)] = i % 4 == 0 ? .95f : .5f + .45f * u(); a[size_t(i)] = (i % 2 ? .1f : .5f) + .5f * u(); } break;   // ROLL
    case 6: for (int i = 0; i < len; ++i) w[size_t(i)] = std::pow(u(), 4.f); w[size_t(g.s % uint32_t(len))] = .9f; break;   // SPARSE
    case 7: {   // EUCLID: the pulses of ever denser rings, each a little less likely
      const int rot = int(g.s % uint32_t(len));
      for (int i = 0; i < len; ++i) w[size_t(i)] = 0;
      for (int p = 1; p <= len; ++p) for (int i = 0; i < len; ++i) {
        const int at = (i + rot) % len;
        if ((i * p) % len < p && w[size_t(at)] == 0) w[size_t(at)] = 1.f - float(p - 1) / float(len) * .92f;
      }
      break; }
    case 8: {   // STUTTER: clusters of hits
      for (int i = 0; i < len; ++i) w[size_t(i)] = .3f * u();
      const int clusters = 2 + int(u() * 3);
      for (int c = 0; c < clusters; ++c) { const int at = int(u() * len), n = 2 + int(u() * 3); for (int k = 0; k < n; ++k) w[size_t((at + k) % len)] = .8f + .2f * u() - .08f * k; }
      break; }
    default: for (int i = 0; i < len; ++i) { const int j = i % 8; if (j == 0 || j == 3 || j == 6) w[size_t(i)] = .92f + .08f * u(); else if (j == 2 || j == 5) w[size_t(i)] = .45f + .2f * u(); } break;   // TRIBAL
    }
  // the draw's own: one to four steps (more on longer patterns) anywhere, and on half the draws an anchor (never the
  // first step) falls back
  { const int own = std::max(1, (1 + int(u() * 3.99f)) * len / 16);
    for (int k = 0; k < own; ++k) { const int i = std::min(len - 1, int(u() * len)); w[size_t(i)] = std::max(w[size_t(i)], .62f + .33f * u()); if (u() < .5f) a[size_t(i)] = .75f + .25f * u(); }
    if (len >= 6 && u() < .5f) { const int from = 1 + int(u() * (len - 1));
      for (int k = 0; k < len - 1; ++k) { const int i = 1 + (from - 1 + k) % (len - 1); if (w[size_t(i)] >= .9f) { w[size_t(i)] *= .4f; break; } } } }
  // the strongest quarter of the steps always clears a middling DENSITY (no style leaves a row nearly silent), and the
  // first step always sounds: every row hits at least once a turn
  { std::array<float, HolosPatternMax> sorted = w;std::sort(sorted.begin(), sorted.begin() + len, std::greater<float>());
    const float kth = sorted[size_t(std::max(1, len / 4) - 1)];
    if (kth < .7f) for (int i = 0; i < len; ++i) w[size_t(i)] = std::min(1.f, w[size_t(i)] + (.7f - kth)); }
  w[0] = 1.f;
  for (int i = 0; i < HolosPatternMax; ++i) { weight[i] = w[size_t(i)]; accent[i] = a[size_t(i)]; }
}
uint32_t holosPatternHits(const HolosModule &s, int *lenOut) {
  if (s.kind != HkPattern) { if (lenOut) *lenOut = 0; return 0; }
  const int len = std::clamp(3 + int(s.v[1]), 3, HolosPatternMax);
  float w[HolosPatternMax], a[HolosPatternMax];
  holosDrumWeights(s.seed, std::clamp(int(s.v[2]), 0, HolosPatternStyles - 1), len, w, a, holosPatternBeat(s.v[0]));
  const float density = s.v[3] / 1000.f;uint32_t hits = 0;
  for (int i = 0; i < len; ++i) if (w[i] >= 1.f - density) hits |= 1u << i;
  if (lenOut) *lenOut = len;
  return hits;
}
// ---- DRUMATIC's clock divisions
namespace { const float syncBeats[HolosSyncDivisions] = {16, 8, 4, 3, 2, 1.5f, 1, .75f, 2.f / 3.f, .5f, 1.f / 3.f, .25f};
const char *const syncNames[HolosSyncDivisions] = {"4 BARS", "2 BARS", "1 BAR", "3/4", "1/2", "3/8", "1/4", "3/16", "1/4 T", "1/8", "1/8 T", "1/16"}; }
float holosSyncBeats(int d) { return syncBeats[std::clamp(d, 0, HolosSyncDivisions - 1)]; }
const char *holosSyncName(int d) { return syncNames[std::clamp(d, 0, HolosSyncDivisions - 1)]; }
int holosSyncOfKnob(float knob) { return std::clamp(int(std::lround(knob * (HolosSyncDivisions - 1))), 0, HolosSyncDivisions - 1); }
int holosSyncOfHz(float hz) {
  const float beats = 2.f / std::max(.001f, hz);int best = 0;float far = 1e9f;
  for (int d = 0; d < HolosSyncDivisions; ++d) { const float x = std::fabs(std::log(beats / syncBeats[d])); if (x < far) { far = x; best = d; } }
  return best;
}
float holosDivisionSteps(int d) { static const float s[HolosDivisions] = {4, 2, 4.f / 3.f, 1, 2.f / 3.f, .5f}; return s[std::clamp(d, 0, HolosDivisions - 1)]; }
const char *holosPatternStyleName(int s) { return kStyle[std::clamp(s, 0, HolosPatternStyles - 1)]; }

void holosDrawDrum(HolosPatch &h, uint32_t seed, int recipe, int row) {
  Rng r(seed ^ 0xd7a3u);
  h = HolosPatch{};
  h.family = 1;
  h.recipe = int16_t(recipe >= 0 && recipe < DrumCount ? recipe : r.below(DrumCount));
  const auto &d = drums[h.recipe];
  Recipe rc = asRecipe(d);
  rc.echo = r.chance(DrumEcho);
  const float distance = d.distance / 100.f;
  int layout = r.weighted(d.layout);
  const int vk = pickDrumVoice(r, d.voices);
  drawVoice(h.unit[HuVoice], r, rc, vk);
  if (layout == HlCrossed) {
    const int pk = pickMask(r, rc.partners & ~(vk <= HkEngine ? V(vk) : 0u), HkComplex, VoiceKinds);
    if (pk >= 0 && continuous(pk)) { drawVoice(h.unit[HuPartner], r, rc, pk); h.unit[HuPartner].sub2 = 1; }
    else layout = HlChain;
  }
  h.layout = int16_t(layout);
  auto &seq = h.unit[HuSeq];
  seq.kind = int16_t(row >= 0 && r.below(100) < d.follow ? HkFollow : HkPattern); seq.seed = r.next() | 1;
  h.unit[HuVca].kind = HkVca;
  h.unit[HuOut].kind = HkOut;
  int roles[3], nr = 0;
  switch (layout) {
  case HlChain: if (r.chance(.6f)) { roles[nr++] = HrColour; roles[nr++] = HrMotion; } else { roles[nr++] = HrMotion; roles[nr++] = HrColour; } break;
  case HlCrossed: roles[nr++] = HrColour; if (r.chance(.5f)) roles[nr++] = HrMotion; break;
  case HlFeedback: roles[nr++] = HrMotion; roles[nr++] = HrColour; break;
  default: roles[nr++] = HrColour; roles[nr++] = HrMotion; break;
  }
  if (!rc.echo) {   // the place a delay would take: another colour, a chorus, or nothing (the loop of a FEEDBACK needs its smear)
    int kept = 0;
    for (int i = 0; i < nr; ++i) {
      if (roles[i] != HrMotion || layout == HlFeedback) { roles[kept++] = roles[i]; continue; }
      const float x = r.unit();
      if (x < .25f) roles[kept++] = HrMotion;
      else if (x < .7f || layout == HlSplit) roles[kept++] = HrColour;
    }
    nr = kept;
  }
  if (nr < 3 && r.below(100) < d.space) roles[nr++] = HrSpace;
  int cost = 0;bool destructive = false;
  for (int i = 0; i < nr; ++i) { h.unit[size_t(HuStageA + i)] = drawStage(r, rc, roles[i], cost, destructive); h.unit[size_t(HuStageA + i)].seed = r.next() | 1; }
  const int mods = d.modsLo + r.below(d.modsHi - d.modsLo + 1);
  for (int i = 0; i < std::min(mods, HolosMods); ++i) {
    auto &m = h.unit[size_t(HuMod1 + i)];
    if (row >= 0 && r.below(100) < d.link) m.kind = HkLink;
    else { m.kind = int16_t(pickMask(r, d.mods, HkLfo, ModKinds)); if (m.kind < 0) m.kind = HkLfo; }
    m.seed = r.next() | 1;
  }
  for (int u = 0; u < HolosUnits; ++u) if (h.unit[size_t(u)].kind != HkNone) drawValuesOf(h.unit[size_t(u)], r, distance, rc);
  drumSeqValues(seq, r, d, row);
  auto &voice = h.unit[HuVoice];
  if (vk == HkEngine) voice.v[0] = 2;
  else if (!holosIsDrum(vk)) voice.v[0] = int16_t(std::clamp(2 + d.octave, 0, 4));
  if (vk == HkKick && d.role == DrumPerc) voice.v[0] = int16_t(std::clamp(voice.v[0] + 380, 0, HolosPMax));   // (a kick tuned up: a tom)
  for (int u = HuMod1; u <= HuMod4; ++u) {
    auto &m = h.unit[size_t(u)];
    if (m.kind == HkLink) m.v[0] = int16_t(otherRow(r, row));
    if (m.kind != HkNone) m.v[HolosTargetParam] = int16_t(drawTarget(h, u, r));
  }
  drawMacrosOf(h, r);
  h.space = int16_t((d.reverbLo + r.below(d.reverbHi - d.reverbLo + 1)) * 10);
  settle(h, r);
  holosFixRows(h, row);
}

int holosDensityFor(const HolosModule &seq, float share) {
  if (seq.kind != HkPattern) return seq.v[3];
  const int len = std::clamp(3 + int(seq.v[1]), 3, HolosPatternMax);
  float w[HolosPatternMax], a[HolosPatternMax];
  holosDrumWeights(seq.seed, std::clamp(int(seq.v[2]), 0, HolosPatternStyles - 1), len, w, a, holosPatternBeat(seq.v[0]));
  const int want = std::clamp(int(std::lround(std::clamp(share, 0.f, 1.f) * float(len))), 1, len);
  // every DENSITY's count of steps (as the player counts them); the one nearest `want` (fewer on a tie), at the middle
  // of the values that give it (a modulator nudging it changes nothing)
  int best = -1, bestFar = 1 << 20, lo = 0, hi = 0;
  for (int d = 0; d <= HolosPMax; ++d) {
    int n = 0;const float density = float(d) / 1000.f;
    for (int i = 0; i < len; ++i) n += w[i] >= 1.f - density;
    const int far = std::abs(n - want) * 2 + (n > want);
    if (far < bestFar) { bestFar = far; best = n; lo = hi = d; }
    else if (far == bestFar && n == best && d == hi + 1) hi = d;
  }
  return (lo + hi) / 2;
}
void holosApplyFeel(HolosPatch &h, const HolosFeel &f) {
  if (h.family != 1) return;
  auto &seq = h.unit[HuSeq];
  if (seq.kind == HkPattern) {
    const int figure = seq.v[2] >= HolosLooseStyles ? seq.v[2] - HolosLooseStyles : figureOf(drumOf(h).role);
    seq.v[3] = int16_t(holosDensityFor(seq, feelShareOf(f.density, figure, 1.f / holosDivisionSteps(seq.v[0]))));
    seq.v[5] = int16_t(f.ratchets ? std::clamp<int>(f.ratchet, 0, HolosPMax) : 0);
    seq.v[6] = int16_t(std::clamp(int(std::lround(feelTurns(f.complexity) * HolosPMax)), 0, HolosPMax));
  } else if (seq.kind == HkFollow) seq.v[3] = int16_t(std::clamp(f.density * 3 / 2, 150, HolosPMax));   // (40 %: answers 60 % of the hits)
  if (!f.ratchets) {   // no ratchets at all: nothing moves the RATCHET knob up again
    for (auto &rt : h.macro) if (rt.unit == HuSeq && rt.param == 5) rt.unit = -1;
    for (int u = HuMod1; u <= HuMod4; ++u) { auto &m = h.unit[size_t(u)]; if (m.kind != HkNone && m.v[HolosTargetParam] == HuSeq * 16 + 5) m.v[HolosTargetParam] = int16_t(HuSeq * 16 + 9); }
  }
}
void holosDrawRhythm(HolosPatch &h, uint32_t seed, int row, const HolosFeel *feel) {
  if (h.family != 1) { holosDrawValues(h, HuSeq, seed); return; }
  Rng r(seed ^ 0x47b1u);
  const auto &d = drumOf(h);
  auto &seq = h.unit[HuSeq];
  const HolosModule before = seq;
  const int was = seq.kind;
  // Drawn again until it is another rhythm: other steps (three at least, or a third of them), another length or
  // division, or a FOLLOW answering otherwise.
  auto distance = [&](const HolosModule &a, const HolosModule &b) {
    if (a.kind != b.kind) return 1.f;
    if (a.kind == HkFollow)   // another row answered, or ECHO / INVERT: all new; another DELAY or EVERY: the hits moved
      return a.v[0] != b.v[0] || a.v[5] != b.v[5] ? 1.f : a.v[1] != b.v[1] || a.v[4] != b.v[4] ? .6f : a.v[2] != b.v[2] ? .3f : 0.f;
    int la = 0, lb = 0;const uint32_t ha = holosPatternHits(a, &la), hb = holosPatternHits(b, &lb);
    return rhythmHeard({ha, la, float(holosDivisionSteps(a.v[0]))}, {hb, lb, float(holosDivisionSteps(b.v[0]))});
  };
  // the row's COMPLEXITY says how often a draw is a loose one (rhythm_shape.hpp); without a FEEL: as the recipe draws
  const bool structured = feel && feelStructured(feel->complexity, seed), crowded = !feel || feel->density >= FeelCrowded;
  HolosModule best{};float bestD = -1;
  for (int tries = 0; tries < 48; ++tries) {
    seq = HolosModule{};
    seq.kind = int16_t(row >= 0 && !structured && r.below(100) < d.follow ? HkFollow : HkPattern); seq.seed = r.next() | 1;
    drawValuesOf(seq, r, d.distance / 100.f, asRecipe(d));
    drumSeqValues(seq, r, d, row, structured, crowded);
    if (before.kind == HkPattern || before.kind == HkFollow) {   // the sound stays: its note, and how long a hit is held
      seq.v[8] = before.v[8]; seq.v[seq.kind == HkPattern ? 9 : 7] = before.v[before.kind == HkPattern ? 9 : 7];
    }
    // a pattern that hits nearly every step sounds the same however its steps fall: past the first tries, thinner
    if (feel) { HolosPatch t = h;holosApplyFeel(t, *feel);seq.v = t.unit[HuSeq].v; }   // (its DENSITY, COMPLEXITY and RATCHETS: the row's)
    else if (tries >= 16 && seq.kind == HkPattern) seq.v[3] = int16_t(std::lround(seq.v[3] * (.4f + .45f * r.unit())));
    if (row >= 0 && seq.kind == HkFollow) { auto &m = seq;if (m.v[0] == row) m.v[0] = int16_t(row == 0 ? 1 : 0); }
    if (before.kind == HkNone) break;
    const float dd = distance(seq, before);   // at least half the hits moved, or the most different of the tries
    if (dd >= RhythmNew) { bestD = -1; break; }
    if (dd > bestD) { bestD = dd; best = seq; }
  }
  if (bestD >= 0) seq = best;
  if (seq.kind != was) refillMacros(h, HuSeq, r);
  settle(h, r);
  holosFixRows(h, row);
  if (feel) holosApplyFeel(h, *feel);
  if (structured)   // nothing swings its DENSITY or its CHAOS: a modulator on either turns to GATE
    for (int u = HuMod1; u <= HuMod4; ++u) { auto &m = h.unit[size_t(u)]; if (m.kind != HkNone && (m.v[HolosTargetParam] == HuSeq * 16 + 3 || m.v[HolosTargetParam] == HuSeq * 16 + 6)) m.v[HolosTargetParam] = int16_t(HuSeq * 16 + 9); }
}

void holosFixRows(HolosPatch &h, int row) {
  if (row < 0) return;
  auto fix = [&](HolosModule &m) { if (m.v[0] == row) m.v[0] = int16_t(row == 0 ? 1 : 0); };
  if (h.unit[HuSeq].kind == HkFollow) fix(h.unit[HuSeq]);
  for (int u = HuMod1; u <= HuMod4; ++u) if (h.unit[size_t(u)].kind == HkLink) fix(h.unit[size_t(u)]);
}

void holosDrawValues(HolosPatch &h, int unit, uint32_t seed) {
  if (unit < 0 || unit >= HolosUnits || h.unit[size_t(unit)].kind == HkNone) return;
  Rng r(seed ^ 0x7a1u);
  const int density = h.unit[HuSeq].v[3];
  const auto &rc = recipeOf(h);
  auto &m = h.unit[size_t(unit)];
  const int target = m.v[HolosTargetParam], tempo = m.v[0], octave = m.v[1];
  drawValuesOf(m, r, rc.distance / 100.f, rc);
  if (unit == HuSeq && h.family == 1) { const int follow = m.v[0]; m.seed = r.next() | 1; drumSeqValues(m, r, drumOf(h), -1); if (m.kind == HkFollow) m.v[0] = int16_t(follow); }
  else if (unit == HuSeq) { m.seed = r.next() | 1; m.v[0] = int16_t(tempo); m.v[1] = int16_t(octave); }   // (a new line or register; the tempo kept)
  if (unit >= HuMod1 && m.kind == HkLink) m.v[0] = int16_t(tempo);   // (a LINK keeps the row it listens to)
  if (unit >= HuMod1) m.v[HolosTargetParam] = int16_t(r.chance(.5f) ? target : drawTarget(h, unit, r));
  settle(h, r);
  if (h.family == 1 && unit != HuSeq) h.unit[HuSeq].v[3] = int16_t(density);   // (DRUMATIC: settle's least DENSITY is for a new rhythm, never the one playing)
}

void holosSwap(HolosPatch &h, int unit, uint32_t seed) {
  if (unit < 0 || unit >= HolosUnits) return;
  Rng r(seed ^ 0x5a9u);
  const int density = h.unit[HuSeq].v[3];
  const auto &rc = recipeOf(h);
  auto &m = h.unit[size_t(unit)];
  const HolosModule was = m;
  if (unit == HuVca || unit == HuOut) { drawValuesOf(m, r, rc.distance / 100.f, rc); settle(h, r); if (h.family == 1) h.unit[HuSeq].v[3] = int16_t(density); return; }
  for (int tries = 0; tries < 12; ++tries) {
    if (unit == HuSeq && h.family == 1) {   // DRUMATIC: a PATTERN for a FOLLOW, a FOLLOW for a PATTERN
      m = HolosModule{};m.kind = int16_t(was.kind == HkPattern ? HkFollow : HkPattern); m.seed = r.next() | 1;
    } else if (unit == HuSeq) {
      static const int seqKinds[5] = {HkDrone, HkLine, HkTuring, HkEuclid, HkChance};
      m.kind = int16_t(seqKinds[r.below(5)]); m.seed = r.next() | 1; m.sub = was.sub;
    } else if (unit == HuVoice && h.family == 1) {   // DRUMATIC: a drum mostly, now and then one of HOLOS's voices
      int k = r.chance(.7f) ? HkKick + r.below(HkClap - HkKick + 1) : pickDrumVoice(r, drumOf(h).voices | DV(HkOperator) | DV(HkModal) | DV(HkRumore) | DV(HkNoInput));
      Recipe any = rc;any.engines = 0x3f;
      drawVoice(m, r, any, k);
    } else if (unit == HuVoice) {
      int k = pickMask(r, rc.voices | V(HkComplex) | V(HkOperator) | V(HkSwarm) | V(HkString) | V(HkModal) | V(HkRumore) | V(HkNoInput), HkComplex, VoiceKinds);
      if (r.chance(.25f)) k = HkEngine;
      Recipe any = rc;any.engines = 0x3f;
      drawVoice(m, r, any, k);
    } else if (unit == HuPartner) {
      if (was.kind == HkNone) return;   // (only a CROSSED patch has one)
      static const int ks[5] = {HkComplex, HkOperator, HkSwarm, HkRumore, HkNoInput};
      drawVoice(m, r, rc, ks[r.below(5)]); m.sub2 = 1;
    } else if (unit >= HuStageA && unit <= HuStageC) {
      int role = was.kind == HkNone ? HrMotion : was.kind == HkNative ? nativeRole(nativeInfo(was.sub)) : holosKindRole(was.kind);
      if (r.chance(.2f)) role = r.chance(.5f) ? HrColour : HrMotion;
      int cost = 0;bool destructive = false;
      for (int u = HuStageA; u <= HuStageC; ++u) if (u != unit && h.unit[size_t(u)].kind == HkNative) cost += nativeInfo(h.unit[size_t(u)].sub).cost;
      Recipe any = rc;any.nativeChance = 45;any.harsh = 2;any.colour = any.motion = 0xffffffffu;
      if (h.family == 1) any.echo = r.chance(DrumEcho);
      m = drawStage(r, any, role, cost, destructive); m.seed = r.next() | 1;
    } else {
      m.kind = int16_t(h.family == 1 && r.chance(.3f) ? HkLink : HkLfo + r.below(ModKinds)); m.seed = r.next() | 1;
    }
    if (m.kind != was.kind || m.sub != was.sub || m.sub2 != was.sub2) break;
  }
  drawValuesOf(m, r, rc.distance / 100.f, rc);
  if (unit == HuSeq && h.family == 1) drumSeqValues(m, r, drumOf(h), -1);
  else if (unit == HuSeq) { m.v[0] = was.v[0]; m.v[1] = was.v[1]; }
  if (unit == HuVoice && m.kind == HkEngine) m.v[0] = 2;
  else if (unit == HuVoice && h.family == 1 && !holosIsDrum(m.kind)) m.v[0] = int16_t(std::clamp(2 + drumOf(h).octave, 0, 4));
  if (unit >= HuMod1) m.v[HolosTargetParam] = int16_t(drawTarget(h, unit, r));
  // the macros and modulators that pointed at what left find a new knob
  for (auto &rt : h.macro) if (rt.unit == unit) rt.unit = -1;
  int free = 0;for (auto &rt : h.macro) free += rt.unit < 0;
  if (free) {
    HolosPatch fresh = h;drawMacrosOf(fresh, r);
    int k = 0;for (auto &rt : h.macro) if (rt.unit < 0) { while (k < HolosMacros && fresh.macro[size_t(k)].unit < 0) ++k; if (k < HolosMacros) rt = fresh.macro[size_t(k++)]; }
  }
  for (int u = HuMod1; u <= HuMod4; ++u) if (h.unit[size_t(u)].kind != HkNone && h.unit[size_t(u)].v[HolosTargetParam] / 16 == unit && r.chance(.5f)) h.unit[size_t(u)].v[HolosTargetParam] = int16_t(drawTarget(h, u, r));
  settle(h, r);
  if (h.family == 1 && unit != HuSeq) h.unit[HuSeq].v[3] = int16_t(density);   // (DRUMATIC: settle's least DENSITY is for a new rhythm, never the one playing)
}

void holosVary(HolosPatch &h, uint32_t seed, float amount) {
  const float a = std::clamp(amount, 0.f, 1.f);
  Rng r(seed ^ 0x6e1u);
  HolosPatch f;
  const bool drum = h.family == 1;   // DRUMATIC: the tone varies, the rhythm (the SEQ) and the rows a LINK listens to stay
  if (drum) holosDrawDrum(f, r.next() | 1, h.recipe, -1); else holosDraw(f, r.next() | 1, h.recipe);   // the same recipe, drawn anew: where the variation leans
  const HolosPatch was = h;
  // the shape (the layout and its stages) only now and then, and more often the sharper it is
  if (r.chance(a * a * .8f)) { h.layout = f.layout; for (int u = HuPartner; u <= HuStageC; ++u) if (u != HuVca) h.unit[size_t(u)] = f.unit[size_t(u)]; }
  else {
    auto take = [&](int u, float p) { if (f.unit[size_t(u)].kind != HkNone && h.unit[size_t(u)].kind != HkNone && r.chance(p)) h.unit[size_t(u)] = f.unit[size_t(u)]; };
    take(HuVoice, a * a * .6f);
    for (int u = HuStageA; u <= HuStageC; ++u) take(u, a * a * .5f);
    if (h.unit[HuPartner].kind != HkNone && f.unit[HuPartner].kind != HkNone) take(HuPartner, a * a * .5f);
  }
  if (!drum && r.chance(a * a * .6f)) h.unit[HuSeq] = f.unit[HuSeq];
  for (int u = HuMod1; u <= HuMod4; ++u) if (!(drum && (h.unit[size_t(u)].kind == HkLink || f.unit[size_t(u)].kind == HkLink)) && r.chance(a * a * .6f)) h.unit[size_t(u)] = f.unit[size_t(u)];
  // the values: each knob part of the way to the new draw's, a choice taken over by chance
  for (int u = 0; u < HolosUnits; ++u) {
    auto &m = h.unit[size_t(u)];
    if (m.kind == HkNone || (drum && (u == HuSeq || m.kind == HkLink))) continue;
    const auto &o = was.unit[size_t(u)], &n = f.unit[size_t(u)];
    const bool fromOld = o.kind == m.kind && o.sub == m.sub && o.sub2 == m.sub2, fromNew = n.kind == m.kind && n.sub == m.sub && n.sub2 == m.sub2;
    if (!fromOld || !fromNew) continue;   // (a module just taken over keeps its own draw)
    for (int p = 0; p < HolosValues; ++p) {
      const bool target = holosIsMod(m.kind) && p == HolosTargetParam;
      const int steps = target ? 1 : holosParamSteps(o, p);
      int v = o.v[size_t(p)];
      if (steps) { if (r.chance(a * (target ? .6f : 1.f))) v = n.v[size_t(p)]; }
      else v = int(std::lround(o.v[size_t(p)] + (n.v[size_t(p)] - o.v[size_t(p)]) * a));
      m.v[size_t(p)] = int16_t(v);
    }
    m.seed = r.chance(a) ? n.seed : o.seed;
  }
  for (int i = 0; i < HolosMacros; ++i) if (r.chance(a)) h.macro[size_t(i)] = f.macro[size_t(i)];
  h.space = int16_t(std::lround(was.space + (f.space - was.space) * a));
  if (h.layout == HlCrossed && h.unit[HuPartner].kind == HkNone) h.layout = HlChain;
  if (h.layout != HlCrossed) h.unit[HuPartner] = HolosModule{};
  settle(h, r);
}

void holosDrawMacros(HolosPatch &h, uint32_t seed) { Rng r(seed ^ 0x3acu); drawMacrosOf(h, r); }

void holosKeep(HolosPatch &h, const HolosPatch &was, const std::vector<std::pair<int, int>> &knobs) {
  std::array<bool, HolosUnits> held{};bool back = false;
  for (const auto &k : knobs) {
    auto &m = h.unit[size_t(k.first)];const auto &o = was.unit[size_t(k.first)];
    if (o.kind == HkNone) continue;
    held[size_t(k.first)] = true;
    if (m.kind == o.kind && m.sub == o.sub && m.sub2 == o.sub2) continue;
    m = o;back = true;
    if (k.first == HuPartner) h.layout = HlCrossed;
  }
  if (back) {
    int cost = 0;for (int u = HuStageA; u <= HuStageC; ++u) if (h.unit[size_t(u)].kind == HkNative) cost += nativeInfo(h.unit[size_t(u)].sub).cost;
    for (int u = HuStageC; u >= HuStageA && cost > 6; --u) if (!held[size_t(u)] && h.unit[size_t(u)].kind == HkNative) { cost -= nativeInfo(h.unit[size_t(u)].sub).cost;h.unit[size_t(u)] = HolosModule{}; }   // (no more than a draw may cost)
    Rng r(h.unit[HuVoice].seed ^ 0x4b1u);settle(h, r);
  }
  for (const auto &k : knobs) {
    const auto &o = was.unit[size_t(k.first)];auto &m = h.unit[size_t(k.first)];
    if (o.kind == HkNone) continue;
    const int v = o.v[size_t(k.second)];
    if (holosIsMod(o.kind) && k.second == HolosTargetParam) {   // (a lead to a knob that is gone finds another)
      const int u = v / 16;
      if (u < 0 || u >= HolosUnits || h.unit[size_t(u)].kind == HkNone || !holosParamMovable(h.unit[size_t(u)], v % 16)) continue;
    }
    m.v[size_t(k.second)] = int16_t(v);
    auto moves = [&](const HolosRoute &q) { return q.unit == k.first && q.param == k.second; };   // the macros: the one that moved it, and no new one
    for (int i = 0; i < HolosMacros; ++i) if (moves(was.macro[size_t(i)])) h.macro[size_t(i)] = was.macro[size_t(i)]; else if (moves(h.macro[size_t(i)])) h.macro[size_t(i)].unit = -1;
  }
}

void holosCheck(HolosPatch &h) {
  h.layout = int16_t(std::clamp(int(h.layout), 0, HolosLayouts - 1));
  h.family = int16_t(std::clamp(int(h.family), 0, 1));
  h.recipe = int16_t(std::clamp(int(h.recipe), 0, (h.family == 1 ? DrumCount : RecipeCount) - 1));
  h.space = int16_t(std::clamp(int(h.space), 0, 1000));
  for (int u = 0; u < HolosUnits; ++u) {
    auto &m = h.unit[size_t(u)];
    if (m.kind < 0 || m.kind >= HolosKinds) m.kind = HkNone;
    if (m.kind == HkNative && !native(m.sub)) m.kind = HkNone;
    if (m.kind == HkEngine) { m.sub = int16_t(std::clamp(int(m.sub), 0, GranolaSynthEngines - 1)); m.sub2 = int16_t(std::clamp(int(m.sub2), 0, std::max(0, granolaSynthRecipes(m.sub) - 1))); }
    for (int p = 0; p < HolosValues; ++p) {
      const int steps = p == HolosTargetParam && holosIsMod(m.kind) ? 0 : holosParamSteps(m, p);
      m.v[size_t(p)] = int16_t(std::clamp(int(m.v[size_t(p)]), 0, steps ? steps - 1 : (p == HolosTargetParam && holosIsMod(m.kind) ? HolosUnits * 16 - 1 : HolosPMax)));
    }
  }
  // the places keep their roles: whatever is not where it belongs is taken out
  auto role = [&](int u) { const auto &m = h.unit[size_t(u)]; return m.kind == HkNative ? HrMotion : holosKindRole(m.kind); };
  if (role(HuSeq) != HrSeq) { h.unit[HuSeq] = HolosModule{}; h.unit[HuSeq].kind = int16_t(h.family == 1 ? HkPattern : HkDrone); h.unit[HuSeq].seed = 1; }
  if (role(HuVoice) != HrVoice) { h.unit[HuVoice] = HolosModule{}; h.unit[HuVoice].kind = HkComplex; h.unit[HuVoice].v[0] = 2; }
  if (h.unit[HuPartner].kind != HkNone && !continuous(h.unit[HuPartner].kind)) h.unit[HuPartner] = HolosModule{};
  if (h.unit[HuPartner].kind != HkNone) h.unit[HuPartner].sub2 = 1;
  h.unit[HuVca].kind = HkVca; h.unit[HuOut].kind = HkOut;
  for (int u = HuStageA; u <= HuStageC; ++u) { const int k = h.unit[size_t(u)].kind; if (k != HkNone && k != HkNative && (k < HkLpg || k > HkEnsemble)) h.unit[size_t(u)] = HolosModule{}; }
  for (int u = HuMod1; u <= HuMod4; ++u) if (h.unit[size_t(u)].kind != HkNone && role(u) != HrMod) h.unit[size_t(u)] = HolosModule{};
  if (h.layout == HlCrossed && h.unit[HuPartner].kind == HkNone) h.layout = HlChain;
  for (auto &rt : h.macro) if (rt.unit >= HolosUnits || rt.unit < -1) rt.unit = -1;
}

bool holosSameStructure(const HolosPatch &a, const HolosPatch &b) {
  if (a.layout != b.layout || a.family != b.family) return false;
  for (int u = 0; u < HolosUnits; ++u) {
    const auto &x = a.unit[size_t(u)], &y = b.unit[size_t(u)];
    if (x.kind != y.kind || x.sub != y.sub || x.sub2 != y.sub2) return false;
    if (u == HuSeq && x.seed != y.seed && x.kind != HkPattern && x.kind != HkFollow) return false;   // (a LINE's melody is made with the rack; a PATTERN's steps are not)
    if (u == HuVoice && x.kind == HkEngine && x.seed != y.seed) return false;
  }
  return true;
}
} // namespace amalthea
