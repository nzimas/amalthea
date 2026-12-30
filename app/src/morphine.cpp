// MORPHINE's controls, recipes and draws (morphine.hpp; docs/DRUMATIC.md). The voice is in morphine_dsp.cpp.
#include "morphine.hpp"
#include "core.hpp"
#include "rhythm_distance.hpp"
#include "rhythm_shape.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
namespace amalthea {
namespace {
uint32_t mix32(uint32_t h) { h ^= h >> 16; h *= 0x85ebca6bu; h ^= h >> 13; h *= 0xc2b2ae35u; h ^= h >> 16; return h; }
uint32_t next(uint32_t &s) { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
float uni(uint32_t &s) { return float(next(s) >> 8) * (1.f / 16777216.f); }
int pick(uint32_t &s, int n) { return n > 0 ? int((uint64_t(next(s)) * uint32_t(n)) >> 32) : 0; }

// ---------------------------------------------------------------- names
struct Structure { uint16_t code; const char *name; bool two, noise, tick; int8_t body[9]; };   // body: its own controls, 0 ends
const Structure Kinds[MorphineStructures] = {
  {0x0000, "KICK", false, true, true, {17, 16, 53, 52, 54, 26}},
  {0x0001, "KICK FM", true, true, true, {17, 16, 15, 28, 27, 52, 53, 55, 56}},
  {0x0002, "KICK METAL", true, true, true, {17, 16, 15, 28, 27, 52, 53, 55, 56}},
  {0x0100, "SNARE", true, true, true, {17, 16, 8, 2, 27, 13, 28, 52, 53}},
  {0x0101, "SNARE FM", true, true, true, {17, 16, 15, 28, 27}},
  {0x0102, "SNARE TONE", true, true, false, {17, 16, 15, 2, 43, 44, 45, 26}},
  {0x0200, "HAT", true, true, true, {17, 16, 4, 9, 11, 26}},
  {0x0201, "HAT METAL", false, true, true, {4, 9, 16, 11, 52, 53}},
  {0x0202, "HAT CLASSIC", true, false, false, {4, 13, 9, 16}},
  {0x0300, "OPEN", true, true, false, {4, 9, 16, 17, 52}},
  {0x0301, "OPEN METAL", false, true, false, {4, 12, 16, 9, 52, 53, 11}},
  {0x0400, "CYMBAL", true, true, true, {4, 9, 16, 8, 17, 52, 53}},
  {0x0401, "CYMBAL CLASSIC", true, false, false, {4, 13, 9, 16}},
  {0x0402, "RIDE", true, true, false, {3, 4, 12, 13, 16}},
  {0x0500, "RIM", false, true, true, {52, 53, 16, 2, 27, 17}},
  {0x0600, "CLAP", false, true, true, {61, 62, 16, 58, 59, 60, 43, 9}},
  {0x0700, "SYNTH", true, false, false, {2, 27, 16, 15, 52, 53, 54, 14, 17}},
  {0x0701, "BASS", true, false, false, {2, 27, 16, 15, 14, 11, 9, 10, 17}},
  {0x0800, "TOM", false, true, true, {53, 52, 16, 54, 26, 17}},
  {0x0900, "PERC", true, true, true, {17, 16, 15, 28, 27, 52, 53, 55, 56}},
  {0x0901, "COWBELL", true, true, true, {2, 27, 16, 12, 9, 17}},
  {0x0a00, "ACCENT", true, false, false, {2, 27, 16, 15, 9, 17}},
};
struct Control { int8_t param; const char *name, *label; };
const Control Controls[] = {
  {1, "STRUCTURE", "STRUCTURE"}, {2, "BALANCE", "BALANCE"}, {3, "BELL", "BELL"}, {4, "TONE TYPE", "METAL"}, {6, "VELOCITY", "VELOCITY"}, {8, "TAIL", "TAIL"},
  {9, "HIGH PASS", "HP"}, {10, "LOW PASS Q", "LP Q"}, {11, "LOW PASS", "LP"}, {12, "METALLIC", "METALLIC"}, {13, "TONE", "TONE"}, {14, "MIX, RING, FM", "JOIN"},
  {15, "WAVE 2 DECAY", "W2 DEC"}, {16, "TUNE", "TUNE"}, {17, "NOTE", "NOTE"},
  {20, "WAVE 1", "WAVE"}, {21, "CURVE 1", "CURVE"}, {22, "START 1", "START"}, {23, "SPEED 1", "SPEED"}, {24, "END 1", "END"}, {25, "DIRECTION 1", "DIR"}, {26, "RETRIGGER", "RETRIG"}, {27, "RATIO", "RATIO"}, {28, "WAVE 2 LEVEL", "W2 LEVEL"},
  {30, "WAVE 2", "WAVE"}, {31, "CURVE 2", "CURVE"}, {32, "START 2", "START"}, {33, "SPEED 2", "SPEED"}, {34, "END 2", "END"}, {35, "DIRECTION 2", "DIR"},
  {40, "NOISE TYPE", "NOISE"}, {41, "NOISE LEVEL", "LEVEL"}, {42, "NOISE TIME", "TIME"}, {43, "NOISE TONE", "N TONE"}, {44, "NOISE LOW PASS", "N LP"}, {45, "NOISE Q", "N Q"}, {46, "NOISE FREQ", "FREQ"},
  {48, "TICK TYPE", "TICK"}, {49, "TICK LEVEL", "LEVEL"}, {50, "TICK TIME", "TIME"},
  {52, "SWEEP", "SWEEP"}, {53, "SWEEP TIME", "TIME"}, {54, "SWEEP CURVE", "CURVE"}, {55, "SWEEP 2", "SWEEP 2"}, {56, "SWEEP 2 TIME", "TIME 2"},
  {58, "CLAP RATE", "RATE"}, {59, "CLAPS", "CLAPS"}, {60, "CLAP RANDOM", "RANDOM"}, {61, "CLAP TAIL", "TAIL"}, {62, "CLAP ATTACK", "ATTACK"},
  {63, "FILTER", "TYPE"}, {64, "CUTOFF", "CUTOFF"}, {65, "RESONANCE", "RESO"}, {66, "GAIN", "GAIN"},
  {68, "FILTER ENV DEPTH", "DEPTH"}, {69, "FILTER ENV DELAY", "DELAY"}, {70, "FILTER ENV ATTACK", "ATTACK"}, {71, "FILTER ENV DECAY", "DECAY"}, {72, "FILTER ENV INVERT", "INVERT"}, {73, "FILTER ENV LOOP", "LOOP"},
  {74, "VELOCITY 1 TO", "1 TO"}, {75, "VELOCITY 1 AMOUNT", "AMOUNT"}, {76, "VELOCITY 1 FROM", "FROM"}, {77, "VELOCITY 2 TO", "2 TO"}, {78, "VELOCITY 2 AMOUNT", "AMOUNT"}, {79, "VELOCITY 2 FROM", "FROM"},
  {86, "ENVELOPE TO", "TO"}, {87, "ENVELOPE ATTACK", "ATTACK"}, {88, "ENVELOPE DECAY", "DECAY"}, {89, "ENVELOPE DEPTH", "DEPTH"}, {90, "ENVELOPE DELAY", "DELAY"}, {91, "ENVELOPE LOOP", "LOOP"},
  {92, "VOLUME", "VOLUME"}, {94, "ATTACK", "ATTACK"}, {95, "DECAY", "DECAY"}, {96, "BREAK", "BREAK"}, {97, "RELEASE", "RELEASE"}, {98, "SHAPE", "SHAPE"}, {100, "DISTORTION", "DIST"},
  {113, "STEPS", "STEPS"}, {114, "HITS", "HITS"}, {115, "ROTATE", "ROTATE"}, {116, "CLOCK", "CLOCK"}, {117, "GATE", "GATE"},
};
const Control *controlOf(int k) { for (const auto &c : Controls) if (c.param == k) return &c; return nullptr; }
const char *const WaveNames[MorphineWaves] = {
  "SINE CRUSH 1", "SINE CRUSH 2", "SINE FOLD 1", "SINE FOLD 2", "SINE FORMANT", "SINE MORPH 1", "SINE MORPH 2", "SINE RANDOM 1", "SINE RANDOM 2", "SINE RANDOM 3",
  "SINE SPECTRUM 1", "SINE SPECTRUM 2", "SINE SPECTRUM 3", "SINE SPECTRUM 4", "SAW SHAPER", "SAW CRUSH", "SAW MORPH 1", "SAW MORPH 2", "SAW RANDOM 1", "SAW RANDOM 2", "SAW RANDOM 3",
  "SAW SPECTRUM 1", "SAW SPECTRUM 2", "SQUARE FM", "SQUARE FORMANT", "SQUARE NOISE 1", "SQUARE NOISE 2", "SQUARE RANDOM 1", "SQUARE RANDOM 2", "SQUARE SPECTRUM 1", "SQUARE SPECTRUM 2",
  "TRIANGLE FORMANT 1", "TRIANGLE FORMANT 2", "TRIANGLE RANDOM 1", "TRIANGLE RANDOM 2", "TRIANGLE RANDOM 3", "TRIANGLE SHAPER", "TRIANGLE SPECTRUM", "FM CRUSH 1", "FM CRUSH 2", "FOLD CRUSH",
  "HARMONICS 1", "HARMONICS 2", "HARMONIC MORPH", "TRANSFORM 1", "TRANSFORM 2", "TRANSFORM 3", "TRANSFORM 4", "TRANSFORM 5", "TRANSFORM 6", "RANDOM GLITCH", "HARMONIC GLITCH", "SAW GLITCH",
  "SINE DUTY", "SQUARE DUTY", "TRIANGLE DUTY", "SAW DUTY", "SNARE", "CYMBAL", "CRASH", "SWEEP", "NOISE 1", "NOISE 2", "NOISE 3"};
const char *const Scans[16] = {"FORWARD", "BACK", "THERE + BACK", "BACK + THERE", "SINE", "FORWARD LOOP", "BACK LOOP", "THERE + BACK LOOP", "BACK + THERE LOOP", "SINE LOOP", "RANDOM", "SMOOTH FROM 0", "SMOOTH RANDOM", "FORWARD, SMOOTH", "3 STEPS", "4 STEPS"};
const char *const Metals[10] = {"GOLD", "SILVER", "BRONZE", "TIN", "COPPER", "STEEL", "IRON", "NICKEL", "ZINC", "BRASS"};
const char *const Joins[3] = {"MIX", "RING", "FM"};
const char *const Noises[5] = {"WHITE", "PINK", "BROWN", "PURPLE", "RESONANT"};
const char *const Ticks[10] = {"PULSE", "HALF SAW", "RECTANGLE", "FULL SAW", "CHEBYSHEV", "SINE", "GAUSS", "RAPID", "HIGH", "NOISE"};
const char *const Filters[7] = {"OFF", "LOW PASS", "HIGH PASS", "BAND PASS", "LOW SHELF", "HIGH SHELF", "PEAK"};
const char *const Targets[MorphineTargets] = {"OFF", "WAVE 1", "DIRECTION 1", "SPEED 1", "START 1", "END 1", "CURVE 1", "WAVE 2", "DIRECTION 2", "SPEED 2", "START 2", "END 2", "CURVE 2",
  "NOISE LEVEL", "NOISE TIME", "NOISE TONE", "NOISE LP", "NOISE Q", "NOISE FREQ", "TICK LEVEL", "TICK TIME", "TUNE", "RETRIGGER", "RATIO", "WAVE 2 LEVEL", "BELL", "BALANCE", "TAIL", "HIGH PASS", "LP Q", "LOW PASS", "METALLIC", "TONE", "WAVE 2 DECAY",
  "", "", "SWEEP", "SWEEP TIME", "SWEEP CURVE", "SWEEP 2", "SWEEP 2 TIME", "SWEEP 2 CURVE", "CLAP RATE", "CLAPS", "CLAP RANDOM", "CLAP TAIL", "CLAP ATTACK", "CUTOFF", "RESONANCE", "GAIN", "FILTER DEPTH", "FILTER DELAY", "FILTER ATTACK", "FILTER DECAY",
  "ENV ATTACK", "ENV DECAY", "ENV DEPTH", "ENV DELAY", "VOLUME", "PAN", "ATTACK", "DECAY", "BREAK", "RELEASE", "SHAPE", "DISTORTION", "", "", "", "", "", ""};
// the value each target moves (0: none; -1: the place between the speakers)
const int8_t TargetParam[MorphineTargets] = {0, 20, 25, 23, 22, 24, 21, 30, 35, 33, 32, 34, 31, 41, 42, 43, 44, 45, 46, 49, 50, 16, 26, 27, 28, 3, 2, 8, 9, 10, 11, 12, 13, 15, 0, 0, 52, 53, 54, 55, 56, 0, 58, 59, 60, 61, 62, 64, 65, 66, 68, 69, 70, 71, 87, 88, 89, 90, 92, -1, 94, 95, 96, 97, 98, 100, 0, 0, 0, 0, 0, 0};
const char *const ClockNames[MorphineClocks] = {"1/2X", "2/3X", "3/4X", "1X", "5/4X", "4/3X", "3/2X", "2X"};
const float ClockRatios[MorphineClocks] = {.5f, 2 / 3.f, .75f, 1, 1.25f, 4 / 3.f, 1.5f, 2};
const float GateSteps[MorphineGates] = {0, .25f, .5f, .75f, 1, 1.5f, 2, 3, 4, 6, 8, 12, 16};
const char *const GateNames[MorphineGates] = {"OPEN", "1/4", "1/2", "3/4", "1", "1 1/2", "2", "3", "4", "6", "8", "12", "16"};
const Structure &kindOf(const MorphinePatch &p) { return Kinds[morphineStructureAt(p)]; }

// ---------------------------------------------------------------- the ground, and the recipes on it
struct Ground { int code; const char *text; };
const Ground Grounds[MorphineStructures] = {
#include "morphine_ground.inc"
};
// A recipe: a role, a structure, what it asks for beyond its structure's ground ("value=from:to" or "value=this|or|this",
// by the values' numbers in morphine.hpp), how much it changes note, and its level (so that all come out as loud).
struct Recipe { const char *name; int8_t role; uint16_t code; const char *spec; int8_t melody; uint8_t volume; };
const Recipe Recipes[] = {
  // KICK
  {"BLACKOUT", DrumKick, 0x0000, "20=5|11 16=300:700 53=16:26 95=70:82 63=0 100=0:12 41=30:50", 0, 100},
  {"HEAVY LIDS", DrumKick, 0x0000, "20=10|6 16=-200:200 53=30:42 95=84:94 96=60:90 63=0 40=2 49=10:30", 0, 100},
  {"SANDMAN", DrumKick, 0x0000, "20=60|61 16=0:500 40=1|4 41=70:95 42=30:50 48=9 49=60:90 63=1 64=70:95", 0, 100},
  {"KNOCKOUT", DrumKick, 0x0000, "20=23|26 16=400:900 53=8:16 95=56:68 48=3|2 49=70:100 100=40:80 63=0", 0, 100},
  {"LAUDANUM", DrumKick, 0x0001, "20=11|2 30=36|39 28=60:110 27=40:75 95=76:90 63=0 100=0:10", 0, 100},
  {"DEAD WEIGHT", DrumKick, 0x0001, "20=1|10 30=13|11 27=10:25 28=80:120 53=16:28 95=84:96 100=20:50 63=1 64=60:80", 0, 100},
  {"UNDERTOW", DrumKick, 0x0001, "20=0|12 30=45|43 55=-63 56=6:16 15=50:80 49=20:50 95=74:88", 0, 100},
  {"BEDROCK", DrumKick, 0x0002, "20=11|38 30=46|60 17=36:43 28=50:80 95=74:90 40=4 46=20:60 63=0", 0, 100},
  {"ANVIL", DrumKick, 0x0002, "20=42|26 30=42|47 17=43:50 27=60:90 28=70:100 53=10:18 95=60:74 100=20:60", 0, 100},
  // SNARE
  {"COLD SNAP", DrumSnare, 0x0100, "20=31|24 30=34|31 41=80:110 42=30:46 49=80:115 48=0 63=0", 0, 96},
  {"TOURNIQUET", DrumSnare, 0x0100, "20=2|12 30=28|20 16=-300:100 8=60:95 41=60:90 42=44:60 95=70:84 63=5 64=40:60 66=20:40", 0, 96},
  {"GAUZE", DrumSnare, 0x0100, "20=39|13 30=26|62 41=90:115 40=2|3 42=46:62 49=30:60 95=60:76 63=2 64=24:40", 0, 96},
  {"SCALPEL", DrumSnare, 0x0101, "20=14|23 30=7|26 27=40:80 28=90:122 95=44:56 41=80:110 40=0 63=0", 0, 96},
  {"SLAP", DrumSnare, 0x0101, "20=4|45 30=2|9 16=-600:-100 27=10:30 95=54:68 49=80:110 100=20:50", 0, 96},
  {"SHIVER", DrumSnare, 0x0101, "20=47|50 30=47|53 25=5|7 27=50:80 41=60:90 42=50:75 95=60:76 63=0", 0, 96},
  {"PAPER GOWN", DrumSnare, 0x0102, "20=11|63 30=0|45 41=70:100 40=0|3 44=40:70 42=40:66 95=56:70", 0, 96},
  {"LINT", DrumSnare, 0x0102, "20=3|41 30=24|54 16=300:1000 41=50:80 40=1|4 46=20:60 95=48:60 63=2 64=20:40", 0, 96},
  {"WAKE UP", DrumSnare, 0x0a00, "20=59|57 30=58|59 16=-300:200 95=54:72 27=20:50 63=2 64=14:30 94=0", 0, 96},
  // HATS
  {"PINS", DrumHats, 0x0200, "20=59|25 30=28|31 9=40:60 95=24:36 94=0 63=0", 0, 100},
  {"DRIP", DrumHats, 0x0200, "20=33|38 30=54|15 4=0|2 95=36:54 25=2|7 16=200:900 94=0 63=2 64=50:70", 0, 100},
  {"EYELASH", DrumHats, 0x0200, "20=14|44 30=45|63 95=44:62 41=60:90 42=26:40 94=14:30 95=50:64 63=1 64=66:84", 0, 100},
  {"NEEDLES", DrumHats, 0x0201, "20=62|43 16=700:1200 95=40:54 94=0 41=60:90 63=0", 0, 100},
  {"PHIAL", DrumHats, 0x0201, "20=15|45 4=1|3|8 16=-1200:-300 25=1|2 95=60:74 63=1 64=70:90 41=30:60 94=0:8 52=0", 0, 100},
  {"TICKING", DrumHats, 0x0202, "20=54|2 30=54|38 4=3|6 95=60:70 13=60:80 63=2 64=50:80", 0, 100},
  {"STERILE", DrumHats, 0x0202, "20=12|42 30=50|49 4=8|5|1 16=600:1200 95=50:62 63=2 64=70:90", 0, 100},
  {"INHALE", DrumHats, 0x0300, "20=23|54 30=54|61 95=70:88 96=50:90 41=60:90 63=2 64=50:70", 0, 100},
  {"POWDER", DrumHats, 0x0301, "20=45|43 95=66:82 41=80:115 42=40:70 9=70:94 63=0 100=0", 0, 100},
  // METAL
  {"BEDPAN", DrumMetal, 0x0400, "20=44|43 30=58|4 95=70:90 41=20:50 100=0:30 63=0 94=0", 0, 100},
  {"SILVER NITRATE", DrumMetal, 0x0400, "20=54|33 30=45|47 4=1|7 16=600:1200 95=60:78 63=2 64=30:50 94=0 100=0:20", 0, 100},
  {"GURNEY", DrumMetal, 0x0401, "20=54|44 30=63|61 95=72:92 4=0|4 63=5 64=40:60", 0, 100},
  {"BELL JAR", DrumMetal, 0x0401, "20=23|15 30=40|54 4=9|2 16=0:500 95=80:98 13=20:40 63=0", 0, 100},
  {"MERCURY", DrumMetal, 0x0402, "20=37|24 30=36|37 3=80:127 95=50:74 94=0 41=40:70 63=0", 0, 100},
  {"FORCEPS", DrumMetal, 0x0402, "20=41|31 30=30|13 3=20:60 12=60:95 16=300:1100 95=44:62 94=0 63=2 64=36:60", 0, 100},
  {"TRAY", DrumMetal, 0x0301, "20=19|46 4=5|2 12=70:95 95=74:92 41=40:80 16=0:600 100=0:12", 0, 100},
  {"COPPER DOSE", DrumMetal, 0x0901, "20=23|21 30=36|23 27=26:60 95=56:70 63=0 41=20:40", 0, 96},
  {"SPOON", DrumMetal, 0x0901, "20=50|46 30=51|11 27=60:90 12=80:100 16=400:1200 95=46:60 63=6 64=50:70 66=20:40", 0, 96},
  // NOISE
  {"APPLAUSE", DrumNoise, 0x0600, "20=24|26 41=50:80 42=50:75 58=24:36 59=3|4 95=52:68 63=0", 0, 98},
  {"COUGH", DrumNoise, 0x0600, "20=52|25 16=-900:-200 40=2 41=70:100 58=40:60 59=4|5 60=40:90 61=50:80 63=3 64=36:56", 0, 98},
  {"COTTON", DrumNoise, 0x0600, "20=23|10 40=1|2 41=70:100 43=30:60 62=20:60 95=60:78 63=1 64=60:80", 0, 98},
  {"CRUMBS", DrumNoise, 0x0600, "20=38|60 16=200:900 58=50:80 59=6|8 60=70:110 95=50:70 41=40:70 48=9 49=30:60", 0, 98},
  {"HISS", DrumNoise, 0x0a00, "20=59|63 30=59|63 94=0:20 95=70:96 16=-200:400 63=2 64=30:50", 0, 96},
  {"VAPOUR", DrumNoise, 0x0200, "20=58|35 30=63|40 40=4 46=40:90 41=80:110 42=40:70 95=56:76 94=10:30 63=4 64=40:60 66=-40:-20", 0, 100},
  {"FEVER", DrumNoise, 0x0900, "20=60|57 30=46|53 41=100:127 42=50:80 95=54:74 16=-600:0 40=4 46=20:70 63=0", 0, 98},
  {"SEDIMENT", DrumNoise, 0x0700, "20=61|60 30=25|5 14=1 17=40:55 52=0 53=0 27=14:40 95=60:80 94=0 100=20:60 63=1 64=60:84", 0, 96},
  {"BREATH", DrumNoise, 0x0300, "20=61|58 30=61|62 40=0|1 41=70:100 94=16:40 95=70:90 96=60:100 16=-200:500 63=1 64=60:84 52=0", 0, 100},
  // PERC
  {"KNUCKLES", DrumPerc, 0x0500, "20=52|23 95=34:44 41=50:80 63=0 52=-30:20 53=10:40", 0, 100},
  {"PILL BOX", DrumPerc, 0x0500, "20=34|39 16=300:1100 95=40:54 41=20:50 49=60:100 63=6 64=50:70 66=20:40 52=-10:10", 0, 100},
  {"THIMBLE", DrumPerc, 0x0500, "20=2|8 16=600:1200 27=60:90 95=56:70 41=10:40 52=0 63=0 94=0", 0, 100},
  {"MORTAR", DrumPerc, 0x0800, "20=36|42 17=48:60 95=62:78 53=14:30 52=-40:-20 63=0", 0, 100},
  {"PESTLE", DrumPerc, 0x0800, "20=53|7 17=60:72 16=-300:300 95=44:60 53=8:20 41=30:50 49=50:90 63=0", 0, 100},
  {"KNEE JERK", DrumPerc, 0x0900, "20=53|43 30=41|42 27=13:30 28=20:60 95=46:60 41=40:80 42=20:40 63=0", 0, 98},
  {"CAPSULE", DrumPerc, 0x0900, "20=2|4 30=0|10 17=60:72 27=20:45 28=50:90 95=40:56 41=0:20 49=20:50 55=0 52=0 63=0", 0, 98},
  {"BONE SAW", DrumPerc, 0x0900, "20=46|23 30=45|46 27=40:80 28=70:110 95=50:66 100=20:60 41=20:60 63=3 64=44:64", 0, 98},
  {"REFLEX", DrumPerc, 0x0901, "20=38|14 30=38|28 17=52:68 27=20:50 95=40:54 12=60:80 63=0", 0, 96},
  // TEXTURE
  {"POPPY FIELD", DrumTexture, 0x0700, "20=31|21 30=5|31 14=0 17=48:60 52=0 53=0 94=30:55 95=90:110 96=70:110 97=90:105 23=0:40 33=0:40 25=7|9 100=0:10 63=1 64=50:80", 1, 96},
  {"LETHE", DrumTexture, 0x0700, "20=18|43 30=18|36 14=2 17=36:52 52=0 53=0 27=10|20 2=-40:0 94=40:70 95=96:115 97=90:110 23=0:30 25=12|7 35=12|9 63=1 64=40:70 100=0", 1, 96},
  {"HAZE", DrumTexture, 0x0700, "20=61|14 30=40|23 14=1 17=48:64 52=0 53=0 27=12:31 94=20:50 95=90:112 97=88:108 23=0:50 25=11|12 63=1 64=60:90 100=0:20", 1, 96},
  {"IRON LUNG", DrumTexture, 0x0701, "20=47|42 30=36|25 14=2 17=24:36 11=30:55 94=20:45 95=100:120 97=84:100 23=0:30 25=7|9 100=20:60", 1, 104},
  {"SLOW DRIP", DrumTexture, 0x0402, "20=6|14 30=0|32 3=90:127 12=15:40 17=60 16=-1200:-200 94=0:30 95=80:100 96=60:100 97=96:110 63=1 64=50:80 41=0:20", 0, 100},
  {"ANAESTHESIA", DrumTexture, 0x0a00, "20=57|38 30=50|41 94=60:90 95=100:120 96=80:110 97=90:110 23=0:40 16=-700:0 63=1 64=40:70", 0, 96},
  {"SOMNUS", DrumTexture, 0x0400, "20=32|12 30=60|4 94=40:70 95=90:110 96=80:115 97=96:112 23=20:60 25=7|9 41=20:40 16=-600:0 100=0 63=1 64=60:90", 0, 100},
  {"DEEP SLEEP", DrumTexture, 0x0700, "20=13|60 30=14|5 14=0 17=30:43 27=5|10|15 52=0 53=0 94=50:80 95=100:120 97=96:112 23=0:20 33=0:30 63=1 64=30:56 100=0:30", 1, 96},
  {"FOG BANK", DrumTexture, 0x0300, "20=36|3 30=62|38 94=40:70 95=96:114 96=80:112 97=90:110 23=20:60 33=20:60 16=-600:200 41=40:70 63=1 64=50:76 52=0", 0, 100},
  // PULSE
  {"HEARTBEAT", DrumPulse, 0x0701, "20=3|11 30=6|23 17=24:36 14=0 11=34:60 94=0 95=60:80 96=0:60 100=0:30", 1, 108},
  {"THETA", DrumPulse, 0x0701, "20=4|2 30=36|0 17=24:31 14=2 27=10|20 11=30:50 94=0 95=70:90 97=50:70 63=0", 2, 108},
  {"DOSAGE", DrumPulse, 0x0701, "20=24|42 30=21|10 17=28:40 14=1 27=5:25 11=40:70 10=60:110 94=0 95=50:70 96=0 100=20:60", 2, 108},
  {"SLEEPWALKER", DrumPulse, 0x0701, "20=36|47 30=25|14 17=24:36 14=0 2=-20:20 27=10|15 23=30:70 11=44:63 94=0:10 95=80:100 63=0 100=0:20", 1, 108},
  {"MONITOR", DrumPulse, 0x0700, "20=31|38 30=23|25 17=60:76 14=2 27=20|30|40 2=-50:-10 52=0 53=0 94=0 95=44:60 96=0 97=50:70 100=0 63=0", 2, 96},
  {"REM", DrumPulse, 0x0700, "20=14|18 30=31|14 17=48:64 14=0 27=10|15|20 52=0 53=0 94=0 95=56:76 96=0:40 23=60:100 63=1 64=44:74 68=20:50 71=30:60", 2, 96},
  {"NARCOTIC", DrumPulse, 0x0700, "20=21|13 30=40|36 17=48:60 14=1 27=10|13|17|23 52=0 53=0 94=0 95=60:80 96=0:30 100=0:20 63=1 64=60:90", 2, 96},
  {"TWITCH", DrumPulse, 0x0900, "20=0|36 30=10|36 17=48:60 27=10|20|30 28=40:90 55=0 52=0 95=46:62 41=0:20 49=10:30 63=0", 2, 98},
  {"LUCID", DrumPulse, 0x0700, "20=43|36 30=18|5 17=60:72 14=0 27=10|20 52=0 53=0 94=0:10 95=70:90 96=20:60 97=70:90 23=40:80 25=7|2 63=0 100=0", 2, 96},
};
constexpr int RecipeCount = int(sizeof Recipes / sizeof *Recipes);
const Recipe &recipeOf(const MorphinePatch &p) { return Recipes[std::clamp(int(p.recipe), 0, RecipeCount - 1)]; }
int figureOf(int role) {
  static const int f[DrumRoles] = {RfGround, RfAnswer, RfSteady, RfMotif, RfAnswer, RfMotif, RfLong, RfGround};
  return f[std::clamp(role, 0, int(DrumRoles) - 1)];
}

using Values = std::array<int16_t, MorphineParams>;
void apply(Values &v, const char *text, uint32_t &s) {
  while (*text) {
    char *e = nullptr;
    const int k = int(std::strtol(text, &e, 10));
    if (*e != '=') break;
    int x[8], n = 0; char by = 0;
    do { x[n++] = int(std::strtol(e + 1, &e, 10)); if (*e == ':' || *e == '|') by = *e; } while ((*e == ':' || *e == '|') && n < 8);
    const int value = by == ':' ? x[0] + pick(s, x[1] - x[0] + 1) : x[pick(s, n)];
    if (k >= 0 && k < MorphineValues) v[size_t(k)] = int16_t(value);
    text = e; while (*text == ' ') ++text;
  }
}
bool usesParam(const Structure &q, int k) {
  if (k >= 20 && k < 26) return true;
  if (k >= 30 && k < 36) return q.two;
  if (k >= 40 && k < 47) return q.noise && (k < 43 || k == 46);
  if (k >= 48 && k < 51) return q.tick;
  for (int b : q.body) if (b == k) return true;
  return k >= 63;
}
bool targetFits(const Structure &q, int t) { return t == 0 || (t > 0 && t < MorphineTargets && *Targets[t] && (TargetParam[t] < 0 || usesParam(q, TargetParam[t]))); }
// What a velocity or the envelope may take on by itself: what a harder or a longer hit would change. Never the pitch.
int drawTarget(uint32_t &s, const Structure &q, const Values &v, bool env) {
  static const int8_t hits[] = {5, 11, 4, 13, 19, 24, 26, 30, 31, 25, 14, 61, 65, 28}, moves[] = {4, 5, 10, 11, 24, 26, 30, 31, 47, 32};
  for (int tries = 0; tries < 24; ++tries) {
    const int t = env ? moves[pick(s, int(sizeof moves))] : hits[pick(s, int(sizeof hits))];
    if (!targetFits(q, t)) continue;
    if (t == 47 && !v[MqFilter]) continue;
    if ((t == 11 || t == 10 || t == 24) && q.two && !v[MqLevel2]) continue;
    return t;
  }
  return 5;
}
void drawVelocity(Values &v, uint32_t &s, const Structure &q, int lanes) {
  for (int l = 0; l < 2; ++l) {
    const int at = MqVelTo1 + 3 * l;
    v[size_t(at)] = int16_t(l < lanes ? drawTarget(s, q, v, false) : 0);
    if (l && v[size_t(at)] == v[MqVelTo1]) v[size_t(at)] = 0;
    v[size_t(at + 1)] = int16_t((pick(s, 4) ? 1 : -1) * (12 + pick(s, 26)));
    v[size_t(at + 2)] = int16_t(40 + pick(s, 50));
  }
}
void drawEnvelope(Values &v, uint32_t &s, const Structure &q, bool on, bool slow) {
  v[MqEnvTo] = int16_t(on ? drawTarget(s, q, v, true) : 0);
  v[MqEnvAttack] = int16_t(slow ? 30 + pick(s, 50) : pick(s, 12)); v[MqEnvDecay] = int16_t(slow ? 60 + pick(s, 50) : 20 + pick(s, 50));
  v[MqEnvDepth] = int16_t((pick(s, 2) ? 1 : -1) * (14 + pick(s, 34))); v[MqEnvDelay] = 0; v[MqEnvLoop] = int16_t(slow && pick(s, 3) == 0);
}
void drawFilterEnv(Values &v, uint32_t &s, bool on) {
  v[MqFilterEnv] = int16_t(on ? (pick(s, 3) ? 1 : -1) * (12 + pick(s, 36)) : 0);
  v[MqFilterDelay] = 0; v[MqFilterAttack] = int16_t(pick(s, 8)); v[MqFilterDecay] = int16_t(20 + pick(s, 50)); v[MqFilterInvert] = v[MqFilterLoop] = 0;
}
void drawSound(Values &v, uint32_t &s, const Recipe &r) {
  const auto seq = v;
  v.fill(0);
  const Structure *q = Kinds;
  for (const auto &k : Kinds) if (k.code == r.code) q = &k;
  for (const auto &g : Grounds) if (g.code == r.code) apply(v, g.text, s);
  v[MqStructure] = int16_t(r.code);
  const bool slow = r.role == DrumTexture;
  v[MqNote] = 60; v[MqResonance] = int16_t(pick(s, 40)); v[MqGain] = int16_t(pick(s, 24) - 6);
  drawFilterEnv(v, s, uni(s) < .35f);
  apply(v, r.spec, s);
  drawVelocity(v, s, *q, 1 + pick(s, 2));
  drawEnvelope(v, s, *q, uni(s) < (slow ? .7f : .3f), slow);
  v[MqVolume] = r.volume;
  for (int k = MqSteps; k < MorphineParams; ++k) v[size_t(k)] = seq[size_t(k)];
}
// VOLUME, so that every sound is as loud as its role asks. How many times too quiet it is at its loudest (1: it is not).
float level(MorphinePatch &p) {
  static const float want[DrumRoles] = {.15f, .13f, .07f, .07f, .09f, .09f, .085f, .1f};
  const auto &r = recipeOf(p); float loud = 0, peak = 0;
  p.v[MqVolume] = 100;   // (the gain is 1 there)
  if (!morphineLoudness(p, loud, peak)) { p.v[MqVolume] = r.volume; return 1; }
  if (loud < 1e-5f) return 1000;
  const float gain = std::min(want[std::clamp(int(r.role), 0, int(DrumRoles) - 1)] / loud, .8f / std::max(.01f, peak));
  // the voice's own curve of VOLUME, the other way
  const float v = gain >= 1 ? 100 + 27 * (gain - 1) : gain > .2512f ? 63 + 37 * std::sqrt((gain - .2512f) / .7488f) : 63 * std::sqrt(gain / .2512f);
  p.v[MqVolume] = int16_t(std::clamp(int(std::lround(v)), 1, 127));
  return std::max(1.f, gain / 2);
}
int drawLength(uint32_t &s) { static const int l[] = {16, 16, 16, 16, 16, 16, 32, 8, 12, 14, 24, 15}; return l[pick(s, int(sizeof l / sizeof *l))]; }
int defaultGate(int role, uint32_t &s) { return role == DrumTexture ? 7 + pick(s, 5) : 2 + pick(s, 5); }
// The loop's steps: every one a rank, the strongest an accent; a tonal row's notes a figure of few, back each half
void drawSteps(MorphinePatch &p, uint32_t &s, const Recipe &r, bool structured, int loose) {
  const int len = morphineLength(p), figure = loose ? pick(s, RfLong) : figureOf(r.role);
  const RhythmShape shape = rhythmShape(next(s), figure, len, structured ? 4 : 3 + pick(s, 3));
  int order[MorphineLoopMax];
  std::copy(shape.order, shape.order + len, order);
  if (!structured) for (int k = 1 + pick(s, 3); k > 0; --k) std::swap(order[pick(s, len)], order[pick(s, std::max(1, len / 2))]);
  if (loose > 1) for (int k = 0; k < len; ++k) order[k] = (order[k] + (order[k] & 1 ? loose : 0)) % len;
  bool taken[MorphineLoopMax]{}; int n = 0;
  for (int k = 0; k < len; ++k) if (!taken[order[k]]) { taken[order[k]] = true; order[n++] = order[k]; }
  for (int k = 0; k < len; ++k) if (!taken[k]) order[n++] = k;
  static const int8_t few[] = {0, 0, 0, 7, -5, 12}, more[] = {0, 0, 3, 5, 7, 10, 12, -2, -5};
  int8_t motif[4]; for (auto &m : motif) m = r.melody > 1 ? more[pick(s, int(sizeof more))] : r.melody ? few[pick(s, int(sizeof few))] : int8_t(0);
  motif[0] = 0;
  for (int k = 0; k < MorphineLoopMax; ++k) p.step[size_t(k)] = {int8_t(k), motif[(k % 8 * 2 + 1) / 4 % 4], false};
  for (int k = 0; k < len; ++k) { auto &st = p.step[size_t(order[k])]; st.rank = int8_t(k); st.accent = shape.accent[order[k]] > .8f && k < 1 + len / 4 && uni(s) < .7f; }
}
} // namespace

// ---------------------------------------------------------------- the controls
const char *morphineParamName(int k) { const auto *c = controlOf(k); return c ? c->name : ""; }
const char *morphineParamLabel(int k) { const auto *c = controlOf(k); return c ? c->label : ""; }
int morphineParamMin(int k) {
  switch (k) {
  case MqTune: return -1200;
  case MqShape: return -10;
  case MqBalance: case MqCurve1: case MqCurve2: case MqSweep: case MqSweepCurve: case MqSweep2: case MqSweep2Curve: case MqGain: case MqFilterEnv: case MqVelAmount1: case MqVelAmount2: case MqEnvDepth: return -63;
  default: return 0;
  }
}
int morphineParamMax(int k) {
  switch (k) {
  case MqStructure: return 0xa00;
  case MqTune: return 1200;
  case MqNote: return 120;
  case MqToneType: case MqTickType: return 9;
  case MqModType: return 2;
  case MqShape: return 10;
  case MqWave1: case MqWave2: return MorphineWaves - 1;
  case MqDirection1: case MqDirection2: return 15;
  case MqRetrigger1: case MqFilterInvert: case MqFilterLoop: case MqEnvLoop: return 1;
  case MqNoiseType: return 4;
  case MqFilter: return 6;
  case MqVelTo1: case MqVelTo2: case MqEnvTo: return 65;
  case MqSteps: return MorphineLoopMax - 1;
  case MqHits: return MorphineLoopMax;
  case MqRotate: return MorphineLoopMax - 1;
  case MqClock: return MorphineClocks - 1;
  case MqGate: return MorphineGates - 1;
  default: return morphineParamMin(k) < 0 ? 63 : 127;
  }
}
bool morphineParamListed(int k) {
  switch (k) {
  case MqStructure: case MqToneType: case MqTickType: case MqModType: case MqWave1: case MqWave2: case MqDirection1: case MqDirection2: case MqRetrigger1: case MqFilterInvert: case MqFilterLoop:
  case MqEnvLoop: case MqNoiseType: case MqFilter: case MqVelTo1: case MqVelTo2: case MqEnvTo: case MqClock: case MqGate: return true;
  default: return false;
  }
}
bool morphineParamCentred(int k) { return morphineParamMin(k) < 0; }
std::string morphineParamText(const MorphinePatch &p, int k) {
  if (k < 0 || k >= MorphineParams) return "";
  const int v = p.v[size_t(k)];
  auto of = [&](const char *const *list, int n) { return std::string(list[std::clamp(v, 0, n - 1)]); };
  switch (k) {
  case MqStructure: return kindOf(p).name;
  case MqToneType: return of(Metals, 10);
  case MqModType: return of(Joins, 3);
  case MqWave1: case MqWave2: return of(WaveNames, MorphineWaves);
  case MqDirection1: case MqDirection2: return of(Scans, 16);
  case MqNoiseType: return of(Noises, 5);
  case MqTickType: return of(Ticks, 10);
  case MqFilter: return of(Filters, 7);
  case MqVelTo1: case MqVelTo2: case MqEnvTo: return of(Targets, MorphineTargets);
  case MqRetrigger1: case MqFilterInvert: case MqFilterLoop: case MqEnvLoop: return v ? "ON" : "OFF";
  case MqNote: return noteName(std::clamp(v, 0, 127));
  case MqTune: { char b[24]; std::snprintf(b, sizeof b, "%+.1f", v / 100.); return v ? b : "0"; }
  case MqSteps: return std::to_string(v + 1);
  case MqClock: return morphineClockName(v);
  case MqGate: return GateNames[std::clamp(v, 0, MorphineGates - 1)];
  default: return (morphineParamCentred(k) && v > 0 ? "+" : "") + std::to_string(v);
  }
}
float morphineBar(const MorphinePatch &p, int k) {
  if (k == MqStructure) return morphineStructureAt(p) / float(MorphineStructures - 1);
  if (k == MqHits) return morphineHits(p) / float(morphineLength(p));
  if (k == MqRotate) return morphineLength(p) > 1 ? p.v[MqRotate] % morphineLength(p) / float(morphineLength(p) - 1) : 0.f;
  const int lo = morphineParamMin(k), hi = morphineParamMax(k);
  return std::clamp((p.v[size_t(std::clamp(k, 0, MorphineParams - 1))] - lo) / float(hi - lo), 0.f, 1.f);
}
void morphineSet(MorphinePatch &p, int k, int x) {
  if (!controlOf(k)) return;
  if (k == MqStructure) { for (const auto &q : Kinds) if (q.code == x) p.v[MqStructure] = int16_t(x); morphineCheck(p); return; }
  int hi = morphineParamMax(k);
  if (k == MqHits) hi = morphineLength(p); else if (k == MqRotate) hi = morphineLength(p) - 1;
  p.v[size_t(k)] = int16_t(std::clamp(x, morphineParamMin(k), hi));
  // (START never passes END: the one turned pushes the other)
  for (int o : {MqStart1, MqStart2}) if (p.v[size_t(o)] > p.v[size_t(o + 2)]) { if (k == o) p.v[size_t(o + 2)] = p.v[size_t(o)]; else p.v[size_t(o)] = p.v[size_t(o + 2)]; }
  if (k == MqSteps) { p.v[MqHits] = std::min<int16_t>(p.v[MqHits], int16_t(morphineLength(p))); p.v[MqRotate] = int16_t(p.v[MqRotate] % morphineLength(p)); }
}
void morphineStep(MorphinePatch &p, int k, int dir, bool coarse) {
  if (!dir || !controlOf(k)) return;
  if (k == MqStructure) { morphineSet(p, k, Kinds[std::clamp(morphineStructureAt(p) + dir, 0, MorphineStructures - 1)].code); return; }
  if (k == MqVelTo1 || k == MqVelTo2 || k == MqEnvTo) {   // (only what this structure has)
    for (int t = p.v[size_t(k)] + dir; t >= 0 && t <= morphineParamMax(k); t += dir) if (targetFits(kindOf(p), t)) { p.v[size_t(k)] = int16_t(t); return; }
    return;
  }
  const int span = morphineParamMax(k) - morphineParamMin(k);
  const int by = k == MqTune ? (coarse ? 100 : 10) : k == MqNote ? (coarse ? 12 : 1) : morphineParamListed(k) || k >= MqSteps ? (coarse && span > 16 ? 8 : 1) : span > 100 ? (coarse ? 10 : 2) : coarse && span > 30 ? 5 : 1;
  morphineSet(p, k, p.v[size_t(k)] + dir * by);
}
void morphineCheck(MorphinePatch &p) {
  p.v[MqStructure] = int16_t(Kinds[morphineStructureAt(p)].code);
  p.recipe = int16_t(std::clamp(int(p.recipe), 0, RecipeCount - 1));
  for (const auto &c : Controls) if (c.param != MqStructure) p.v[size_t(c.param)] = int16_t(std::clamp<int>(p.v[size_t(c.param)], morphineParamMin(c.param), morphineParamMax(c.param)));
  // (a second wave's own ratio and level have no control: the ground's)
  for (int k : {int(MqRetrigger2), 47}) p.v[size_t(k)] = int16_t(std::clamp<int>(p.v[size_t(k)], 0, 1));
  for (int k : {int(MqRatio2), int(MqLevel2)}) p.v[size_t(k)] = int16_t(std::clamp<int>(p.v[size_t(k)], 0, 127));
  p.v[5] = p.v[7] = 0;   // (no glide, no legato)
  for (int o : {MqStart1, MqStart2}) p.v[size_t(o)] = std::min(p.v[size_t(o)], p.v[size_t(o + 2)]);
  for (int k : {MqVelTo1, MqVelTo2, MqEnvTo}) if (!targetFits(kindOf(p), p.v[size_t(k)])) p.v[size_t(k)] = 0;
  const int len = morphineLength(p);
  p.v[MqHits] = std::min<int16_t>(p.v[MqHits], int16_t(len)); p.v[MqRotate] = int16_t(p.v[MqRotate] % len);
}
int morphineStructures(int place) { return Kinds[std::clamp(place, 0, MorphineStructures - 1)].code; }
int morphineStructureAt(const MorphinePatch &p) { for (int k = 0; k < MorphineStructures; ++k) if (Kinds[k].code == p.v[MqStructure]) return k; return 0; }
const char *morphineStructureName(int place) { return Kinds[std::clamp(place, 0, MorphineStructures - 1)].name; }
const char *morphineWaveName(int w) { return WaveNames[std::clamp(w, 0, MorphineWaves - 1)]; }
const char *morphineClockName(int c) { return ClockNames[std::clamp(c, 0, MorphineClocks - 1)]; }
float morphineClockRatio(int c) { return ClockRatios[std::clamp(c, 0, MorphineClocks - 1)]; }
float morphineGateSteps(int g) { return GateSteps[std::clamp(g, 0, MorphineGates - 1)]; }
bool morphineTonal(const MorphinePatch &p) { return p.v[MqStructure] >> 8 == 7; }
int morphineLength(const MorphinePatch &p) { return std::clamp(int(p.v[MqSteps]) + 1, 1, MorphineLoopMax); }
int morphineHits(const MorphinePatch &p) { return std::clamp(int(p.v[MqHits]), 0, morphineLength(p)); }
const char *morphineMacroName(int m) {
  static const char *const n[MorphineMacros] = {"WAVE", "WAVE SPEED", "NOTE", "DECAY", "SWEEP", "NOISE", "TICK", "CUTOFF", "DISTORTION"};
  return n[std::clamp(m, 0, MorphineMacros - 1)];
}
void morphineMacro(MorphinePatch &p, const std::array<float, MorphineMacros> &m) {   // (a full swing: half a control's travel each way; NOTE is the voice's)
  auto move = [&](int k, float x) { if (x) p.v[size_t(k)] = int16_t(std::clamp(int(std::lround(p.v[size_t(k)] + x * .5f * float(morphineParamMax(k) - morphineParamMin(k)))), morphineParamMin(k), morphineParamMax(k))); };
  if (m[0]) for (int o : {MqStart1, MqStart2}) {   // the span between START and END slides as one
    const int a = p.v[size_t(o)], b = p.v[size_t(o + 2)], d = std::clamp(int(std::lround(m[0] * 63.5f)), -a, 127 - b);
    p.v[size_t(o)] = int16_t(a + d); p.v[size_t(o + 2)] = int16_t(b + d);
    if (a + d == a && b == 127 && m[0] > 0) p.v[size_t(o)] = int16_t(std::min(127, a + int(std::lround(m[0] * 63.5f))));   // (END at the top: START goes on alone)
    if (a == 0 && d == 0 && m[0] < 0) p.v[size_t(o + 2)] = int16_t(std::max(0, b + int(std::lround(m[0] * 63.5f))));
  }
  move(MqSpeed1, m[1]); move(MqSpeed2, m[1]); move(MqDecay, m[3]); move(MqSweep, m[4] * .6f); move(MqNoise, m[5]); move(MqTick, m[6]); move(MqDist, m[8]);
  if (m[7]) { if (!p.v[MqFilter]) { p.v[MqFilter] = 1; p.v[MqCutoff] = 127; p.v[MqResonance] = 10; p.v[MqFilterEnv] = 0; } move(MqCutoff, m[7]); }
}
const char *morphineSectionName(int q) {
  static const char *const n[MorphineSections] = {"WAVE 1", "WAVE 2", "BODY", "NOISE, TICK", "AMP", "FILTER", "FILTER ENV", "VELOCITY", "ENVELOPE", "RHYTHM"};
  return n[std::clamp(q, 0, MorphineSections - 1)];
}
int morphineSectionControls(const MorphinePatch &p, int section, int *list) {
  const auto &q = kindOf(p); int n = 0;
  auto put = [&](std::initializer_list<int> l) { for (int k : l) if (n < MorphineCells) list[n++] = k; };
  switch (section) {
  case MsWave1: put({MqWave1, MqDirection1, MqStart1, MqEnd1, MqSpeed1, MqCurve1}); break;
  case MsWave2: if (q.two) put({MqWave2, MqDirection2, MqStart2, MqEnd2, MqSpeed2, MqCurve2}); break;
  case MsBody: put({MqStructure}); for (int k : q.body) if (k) put({k}); break;
  case MsHit: if (q.noise) { put({MqNoiseType, MqNoise, MqNoiseTime, MqResoFreq}); } if (q.tick) put({MqTickType, MqTick, MqTickTime}); break;
  case MsFilter: put({MqFilter, MqCutoff, MqResonance, MqGain}); break;
  case MsFilterEnv: put({MqFilterEnv, MqFilterAttack, MqFilterDecay, MqFilterDelay, MqFilterInvert, MqFilterLoop}); break;
  case MsVelocity: put({MqVelTo1, MqVelAmount1, MqVelFrom1, MqVelTo2, MqVelAmount2, MqVelFrom2}); break;
  case MsModEnv: put({MqEnvTo, MqEnvDepth, MqEnvAttack, MqEnvDecay, MqEnvDelay, MqEnvLoop}); break;
  case MsRhythm: put({MqSteps, MqHits, MqRotate, MqClock, MqGate}); break;
  case MsAmp: put({MqVolume, MqAttack, MqDecay, MqBreak, MqRelease, MqShape, MqDist, MqVelocity}); break;
  }
  return n;
}
int morphineSectionGo(const MorphinePatch &p, int section, int dir) {
  int l[MorphineCells];
  for (int k = 0; k < MorphineSections; ++k) { section = (section + dir + MorphineSections) % MorphineSections; if (morphineSectionControls(p, section, l)) break; }
  return section;
}
int morphineSectionOver(const MorphinePatch &p, int section, int) {   // (two lines of tiles)
  const int at = (section + MorphineSections / 2) % MorphineSections; int l[MorphineCells];
  return morphineSectionControls(p, at, l) ? at : at + 1;   // (WAVE 2 and NOISE have none now and then: the next)
}
bool morphineQuiet(const MorphinePatch &p, int k) {
  if (k == MqResoFreq) return p.v[MqNoiseType] != 4;
  if (k == MqGain) return p.v[MqFilter] < 4;
  if (k >= MqCutoff && k <= MqFilterLoop) return !p.v[MqFilter] || (k > MqFilterEnv && !p.v[MqFilterEnv]);
  if (k == MqVelAmount1 || k == MqVelFrom1) return !p.v[MqVelTo1];
  if (k == MqVelAmount2 || k == MqVelFrom2) return !p.v[MqVelTo2];
  return k > MqEnvTo && k <= MqEnvLoop && !p.v[MqEnvTo];
}

// ---------------------------------------------------------------- recipes and draws
int morphineRecipes() { return RecipeCount; }
const char *morphineRecipeName(int r) { return Recipes[std::clamp(r, 0, RecipeCount - 1)].name; }
int morphineRecipeRole(int r) { return Recipes[std::clamp(r, 0, RecipeCount - 1)].role; }
bool morphineRecipeTonal(int r) { return Recipes[std::clamp(r, 0, RecipeCount - 1)].code >> 8 == 7; }
int morphineRecipeOfRole(int role, uint32_t seed) {
  int n = 0; for (const auto &r : Recipes) n += r.role == role;
  if (!n) return int(mix32(seed) % uint32_t(RecipeCount));
  int k = int(mix32(seed ^ 0x51ed270bu) % uint32_t(n));
  for (int i = 0; i < RecipeCount; ++i) if (Recipes[i].role == role && k-- == 0) return i;
  return 0;
}
void morphineDraw(MorphinePatch &p, uint32_t seed, int recipe) {
  uint32_t s = mix32(seed ? seed : 1) | 1;
  MorphinePatch o;
  o.recipe = int16_t(recipe < 0 ? pick(s, RecipeCount) : std::clamp(recipe, 0, RecipeCount - 1));
  const Recipe &r = recipeOf(o);
  MorphinePatch best; float quiet = 1e9f;
  for (int tries = 0; tries < 5; ++tries) {   // (a sound that cannot be heard is drawn again)
    drawSound(o.v, s, r); morphineCheck(o); o.seed = next(s) | 1;
    const float q = level(o);
    if (q < quiet) { quiet = q; best = o; }
    if (quiet <= 1.4f) break;
  }
  o = best;
  o.v[MqSteps] = int16_t(drawLength(s) - 1); o.v[MqRotate] = 0;
  o.v[MqClock] = int16_t(uni(s) < .8f ? 3 : pick(s, MorphineClocks));
  o.v[MqGate] = int16_t(morphineTonal(o) ? defaultGate(r.role, s) : 0);
  drawSteps(o, s, r, true, 0);
  o.v[MqHits] = int16_t(std::max(1, morphineLength(o) / 4));
  morphineCheck(o);
  p = o;
}
void morphineCalm(MorphinePatch &p) { p.v[MqClock] = 3; }
void morphineApplyFeel(MorphinePatch &p, const HolosFeel &f) {
  const int len = morphineLength(p);
  p.v[MqHits] = int16_t(std::clamp(int(std::lround(feelShareOf(f.density, figureOf(recipeOf(p).role), morphineClockRatio(p.v[MqClock])) * float(len))), 1, len));
}
void morphineDrawRhythm(MorphinePatch &p, uint32_t seed, const HolosFeel *feel) {
  uint32_t s = mix32(seed ? seed : 1) | 1;
  const Recipe &r = recipeOf(p);
  const MorphineHits before = morphineHitsOf(p);
  const bool structured = !feel || feelStructured(feel->complexity, seed);
  MorphinePatch best = p; float bestD = -1;
  for (int tries = 0; tries < 64; ++tries) {
    MorphinePatch o = p;
    if (uni(s) < .35f) o.v[MqSteps] = int16_t(drawLength(s) - 1);
    drawSteps(o, s, r, structured, tries < 24 ? 0 : 1 + pick(s, 3));   // (past the first tries any figure, then its off beats moved)
    o.v[MqRotate] = int16_t(structured && tries < 40 ? 0 : uni(s) < .5f ? 0 : pick(s, morphineLength(o)));
    if (feel) morphineApplyFeel(o, *feel);
    else o.v[MqHits] = int16_t(std::clamp(int(std::lround(morphineHits(p) / float(morphineLength(p)) * float(morphineLength(o)))), 1, morphineLength(o)));
    if (tries >= 24) o.v[MqHits] = int16_t(std::clamp(int(o.v[MqHits]) + pick(s, 3) - 1, 1, morphineLength(o)));
    o.seed = next(s) | 1;
    const MorphineHits now = morphineHitsOf(o);
    if (!now.hits || now == before) continue;
    const float d = rhythmHeard({before.hits, before.length, before.step}, {now.hits, now.length, now.step});
    if (d >= RhythmNew) { p = o; return; }
    if (d > bestD) { bestD = d; best = o; }
  }
  if (bestD >= 0) p = best; else p.seed = next(s) | 1;
}
void morphineVary(MorphinePatch &p, uint32_t seed, float amount) {
  uint32_t s = mix32(seed ? seed : 1) | 1;
  amount = std::clamp(amount, 0.f, 1.f);
  static const int8_t moved[] = {MqBalance, MqBell, MqTail, MqHpF, MqLpF, MqMetallic, MqTone, MqOscDecay, MqCurve1, MqStart1, MqSpeed1, MqEnd1, MqRatio1, MqLevel1, MqCurve2, MqStart2, MqSpeed2, MqEnd2, MqNoise, MqNoiseTime, MqResoFreq,
    MqTick, MqTickTime, MqSweepTime, MqClapRate, MqClapRandom, MqCutoff, MqResonance, MqFilterDecay, MqVelAmount1, MqVelAmount2, MqEnvDepth, MqEnvDecay, MqDecay, MqRelease};
  for (int k : moved) {
    if (morphineTonal(p) && k == MqRatio1) continue;
    const float reach = k == MqDecay || k == MqRelease ? .1f : k == MqHpF || k == MqLpF || k == MqTone || k == MqCutoff ? .14f : .22f;
    p.v[size_t(k)] = int16_t(std::clamp(int(std::lround(p.v[size_t(k)] + (uni(s) * 2 - 1) * reach * amount * float(morphineParamMax(k) - morphineParamMin(k)))), morphineParamMin(k), morphineParamMax(k)));
  }
  for (int k : {MqWave1, MqWave2}) if (uni(s) < amount * .4f) p.v[size_t(k)] = int16_t(std::clamp(p.v[size_t(k)] + (pick(s, 2) ? 1 : -1), 0, MorphineWaves - 1));   // (the table next to it: its kin)
  if (!morphineTonal(p)) p.v[MqTune] = int16_t(std::clamp(p.v[MqTune] + int((uni(s) * 2 - 1) * 200 * amount), -1200, 1200));
  morphineCheck(p); level(p);
}
void morphineDrawSection(MorphinePatch &p, int section, uint32_t seed) {
  uint32_t s = mix32(seed ? seed : 1) | 1;
  section = std::clamp(section, 0, MorphineSections - 1);
  if (section == MsRhythm) { morphineDrawRhythm(p, next(s)); return; }
  Recipe r = recipeOf(p);
  if (r.code != p.v[MqStructure]) { r.code = uint16_t(p.v[MqStructure]); r.spec = ""; }   // (the STRUCTURE turned by hand: its own ground)
  int list[MorphineCells]; const int n = morphineSectionControls(p, section, list);
  const auto was = p;
  for (int tries = 0; tries < 12 && p == was; ++tries) {
    Values v = p.v; drawSound(v, s, r);
    const auto &q = kindOf(p);
    if (section == MsWave1 || section == MsWave2) {   // any table, one time in two
      const int o = section == MsWave1 ? MqWave1 : MqWave2;
      if (pick(s, 2) || v[size_t(o)] == p.v[size_t(o)]) v[size_t(o)] = int16_t(pick(s, MorphineWaves));
    }
    if (section == MsFilter) { v[MqFilter] = int16_t(1 + pick(s, 6)); v[MqCutoff] = int16_t(v[MqFilter] == 2 ? 20 + pick(s, 40) : 40 + pick(s, 50)); v[MqGain] = int16_t((pick(s, 2) ? 1 : -1) * (15 + pick(s, 30))); }
    if (section == MsFilterEnv) { drawFilterEnv(v, s, true); if (!p.v[MqFilter]) { p.v[MqFilter] = 1; p.v[MqCutoff] = int16_t(50 + pick(s, 30)); } }
    if (section == MsVelocity) drawVelocity(v, s, q, 2);
    if (section == MsModEnv) drawEnvelope(v, s, q, true, r.role == DrumTexture);
    for (int k = 0; k < n; ++k) if (list[k] != MqStructure && list[k] != MqVolume && !(list[k] == MqNote && morphineTonal(p))) p.v[size_t(list[k])] = v[size_t(list[k])];
    morphineCheck(p);
  }
  level(p);
}
const MorphineStep &morphineStepAt(const MorphinePatch &p, int slot) { const int len = morphineLength(p); return p.step[size_t(((slot - p.v[MqRotate]) % len + len) % len)]; }
bool morphinePlays(const MorphinePatch &p, int slot) { return morphineStepAt(p, slot).rank < morphineHits(p); }
MorphineHits morphineHitsOf(const MorphinePatch &p) {
  MorphineHits h; h.length = morphineLength(p); h.step = 1 / morphineClockRatio(p.v[MqClock]);
  for (int i = 0; i < h.length; ++i) if (morphinePlays(p, i)) { h.hits |= 1u << i; if (morphineStepAt(p, i).accent) h.accents |= 1u << i; }
  return h;
}
} // namespace amalthea
