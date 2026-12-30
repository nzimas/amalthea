// SPDX-License-Identifier: GPL-3.0-or-later
// The JD-990's table: its controls as the instrument numbers them, how the draws and the SEQUENCER may move them, its recipes (docs/JD-990.md).
// Its sound: vault_jd990_dsp.cpp; its panel: vault_jd990_ui.cpp.
#include "vault_jd990.hpp"
#include "vault_ui.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <deque>
#include <string>
namespace amalthea {
namespace {
const char *const wOff[] = {"OFF", "ON"}, *const wPair[] = {"A + B", "IN SERIES", "RING", "RING + B", "RINGS", "RINGS + B"}, *const wPairCD[] = {"C + D", "IN SERIES", "RING", "RING + D", "RINGS", "RINGS + D"};
const char *const wGlide[] = {"NORMAL", "LEGATO"}, *const wGlideType[] = {"TIME", "RATE"}, *const wSync[] = {"OFF", "TONE A", "TONE B", "TONE C", "TONE D"}, *const wPriority[] = {"LAST", "LOUDEST"};
const char *const wLowFreq[] = {"200 HZ", "400 HZ"}, *const wHighFreq[] = {"4 KHZ", "8 KHZ"}, *const wQ[] = {"0.5", "1", "2", "4", "9"}, *const wMidFreq[] = {"200 HZ", "250 HZ", "315 HZ", "400 HZ", "500 HZ", "630 HZ", "800 HZ", "1 KHZ", "1.25 KHZ", "1.6 KHZ", "2 KHZ", "2.5 KHZ", "3.15 KHZ", "4 KHZ", "5 KHZ", "6.3 KHZ", "8 KHZ"};
const char *const wSource[] = {"WHEEL", "TOUCH", "EXPRESSION", "BREATH", "BEND", "FOOT"};
const char *const wDest[] = {"PITCH", "CUTOFF", "RESONANCE", "LEVEL", "PITCH LFO 1", "PITCH LFO 2", "FILTER LFO 1", "FILTER LFO 2", "LEVEL LFO 1", "LEVEL LFO 2", "LFO 1 RATE", "LFO 2 RATE"};
const char *const wFxDest[] = {"BALANCE", "DRIVE", "PHASER", "PHASER RATE", "PHASER DEPTH", "PHASER RESO", "PHASER MIX", "ENHANCER", "CHORUS RATE", "CHORUS BACK", "CHORUS", "DELAY BACK", "DELAY", "REVERB TIME", "REVERB"};
const char *const wDist[] = {"MELLOW DRIVE", "OVERDRIVE", "CRY DRIVE", "MELLOW DIST", "LIGHT DIST", "FAT DIST", "FUZZ DIST"}, *const wRoom[] = {"ROOM 1", "ROOM 2", "HALL 1", "HALL 2", "HALL 3", "HALL 4", "GATE", "REVERSE", "FLYING 1", "FLYING 2"};
const char *const wDamp[] = {"500 HZ", "630 HZ", "800 HZ", "1 KHZ", "1.25 KHZ", "1.6 KHZ", "2 KHZ", "2.5 KHZ", "3.15 KHZ", "4 KHZ", "5 KHZ", "6.3 KHZ", "8 KHZ", "10 KHZ", "12.5 KHZ", "16 KHZ", "OFF"};
const char *const wDelay[] = {"NORMAL", "HOLD", "KEY UP", "KEY UP, FALLING", "PLAYMATE"}, *const wColour[] = {"1", "2", "3", "4", "5", "6", "7", "8"}, *const wFilter[] = {"HIGH PASS", "BAND PASS", "LOW PASS"}, *const wBias[] = {"ABOVE", "BELOW", "BOTH"}, *const wCurve[] = {"1", "2", "3", "4", "5", "6", "7"};
const char *const wShape[] = {"TRIANGLE", "SINE", "SAW", "SQUARE", "TRAPEZOID", "S + H", "RANDOM", "CHAOS"}, *const wOffset[] = {"UP", "MIDDLE", "DOWN"}, *const wVelocity[] = {"ALL", "SOFT", "LOUD"};
const char *const wPitchTrack[] = {"-100 %", "-50 %", "-20 %", "-10 %", "-5 %", "0", "5 %", "10 %", "20 %", "50 %", "98 %", "99 %", "100 %", "101 %", "102 %", "150 %", "200 %"}, *const wPanTrack[] = {"-100 %", "-70 %", "-50 %", "-40 %", "-30 %", "-20 %", "-10 %", "0", "10 %", "20 %", "30 %", "40 %", "50 %", "70 %", "100 %"};
const char *const wWave[JdWaves] = {
  "SYN SAW 1", "SYN SAW 2", "FAT SAW", "FAT SQUARE", "SYN PULSE1", "SYN PULSE2", "SYN PULSE3", "SYN PULSE4", "SYN PULSE5", "PULSE MOD", "TRIANGLE",
  "SYN SINE", "SOFT PAD", "WIRE STR", "MIDI CLAV", "SPARK VOX1", "SPARK VOX2", "SYN SAX", "CLAV WAVE", "CELLO WAVE", "BRIGHTDIGI", "CUTTERS",
  "SYN BASS", "RAD HOSE", "VOCAL WAVE", "WALLY WAVE", "BRUSKY LP", "DIGIWAVE", "CAN WAVE 1", "CAN WAVE 2", "EML 5TH", "WAVE SCAN", "NASTY",
  "WAVE TABLE", "FINE WINE", "FUNK BASS1", "FUNK BASS2", "STRAT SUST", "HARP HARM", "FULL ORGAN", "FULL DRAW", "DOO", "ZZZ VOX", "ORG VOX", "MALE VOX",
  "KALIMBA", "XYLO", "MARIM WAVE", "LOG DRUM", "AGOGOBELLS", "BOTTLE HIT", "GAMELAN 1", "GAMELAN 2", "GAMELAN 3", "TABLA", "POLE LP", "PLUCK HARP",
  "NYLON STR", "HOOKY", "MUTERS", "KLACK WAVE", "CRYSTAL", "DIGI BELL", "FINGERBELL", "DIGI CHIME", "BELL WAVE", "ORG BELL", "SCRAPE GUT", "STRAT ATK",
  "HELLOW BS", "PIANO ATK", "EP HARD", "CLEAR KEYS", "EP DISTONE", "FLUTE PUSH", "SHAMI", "WOOD CRAK", "KLMBA ATK", "BLOCK", "ORG ATK 1", "ORG ATK 2",
  "COWBELL", "SM METAL", "STRIKEPOLE", "PIZZ", "SWITCH", "TUBA SLAP", "PLINK", "PLUNK", "EP ATK", "TVF_TRIG", "FLUTE TONE", "PAN PIPE", "BOTTLEBLOW",
  "SHAKU ATK", "FLUGELWAVE", "FRENCH", "WHITENOISE", "PINK NOISE", "PITCH WIND", "VOX NOISE1", "VOX NOISE2", "CRUNCHWIND", "THROATWIND", "METAL WIND",
  "WINDAGO", "ANKLUNGS", "WIND CHIME", "AC PIANO 1", "SA RHODES 1", "SA RHODES 2", "E.PIANO 1", "E.PIANO 2", "CLAV 1", "ORGAN 1", "JAZZ ORGAN",
  "PIPE ORGAN", "NYLON GTR", "6STR GTR", "GTR HARM", "MUTE GTR 1", "POP STRAT", "STRATUS", "SYN GTR", "HARP 1", "PICK BASS", "E.BASS", "FRETLESS 1",
  "UPRIGHT BS", "SLAP BASS 1", "SLAP & POP", "SLAP BASS 2", "SLAP BASS 3", "FLUTE 1", "TRUMPET 1", "TROMBONE 1", "HARMON MUTE1", "ALTO SAX 1",
  "TENOR SAX 1", "BLOW PIPE", "TRUMPET SECT", "STRINGS", "SYN VOX 1", "SYN VOX 2", "ORG VOX 2", "POP VOICE", "FANTASYNTH", "FANTA BELL", "VIBES",
  "STEEL DRUMS", "MMM VOX", "LEAD WAVE", "FEEDBACKWAVE", "RATTLES", "TIN WAVE", "SPECTRUM 1", "SOLID KICK", "ROOM KICK", "808 K LONG", "HARD SN",
  "808 SN", "90'S SN", "BIGSHOT SN", "POWER SN", "POWER TOM", "CLOSED HH1", "CLOSED HH2", "OPEN HH", "CRASH CYM", "RIDE CYM", "808 CLAPS", "MARACA",
  "CABASA UP", "CABASADOWN", "SLAP CGA", "MUTE CGA 1", "MUTE CGA 2", "HI CONGA", "LO CONGA", "SNAPS", "TAMBOURINE", "COWBELL 2", "SAW +DC", "SQR +DC",
  "PULSE1 +DC", "PULSE2 +DC", "PULSE3 +DC", "PULSE4 +DC", "PULSE5 +DC", "TRIANGLE +DC", "SINE +DC", "LOOP 1", "LOOP 2", "LOOP 3", "LOOP 4"};
constexpr uint8_t Order[24][4] = {{0, 1, 2, 3}, {0, 1, 3, 2}, {0, 2, 3, 1}, {0, 2, 1, 3}, {0, 3, 1, 2}, {0, 3, 2, 1}, {1, 0, 2, 3}, {1, 0, 3, 2}, {1, 2, 3, 0}, {1, 2, 0, 3}, {1, 3, 0, 2}, {1, 3, 2, 0}, {2, 1, 0, 3}, {2, 1, 3, 0}, {2, 0, 3, 1}, {2, 0, 1, 3}, {2, 3, 1, 0}, {2, 3, 0, 1}, {3, 1, 2, 0}, {3, 1, 0, 2}, {3, 2, 0, 1}, {3, 2, 1, 0}, {3, 0, 1, 2}, {3, 0, 2, 1}};   // (as heard: the switch of each place turned on alone)
constexpr uint8_t OrderB[6][3] = {{0, 1, 2}, {0, 2, 1}, {1, 0, 2}, {1, 2, 0}, {2, 0, 1}, {2, 1, 0}};
constexpr uint32_t Cap = 0x5ab8e8;
constexpr int None = -1, Several = -2;
// One control: its byte in the patch (of the whole, or of a tone), its range, what a new patch has.
struct Row { int16_t at; const char *id, *name, *label; int16_t low, high, def; const char *const *words; bool mid; float roam; bool cc; };
constexpr Row Head[JdHead] = {
  {None, "volume", "VOLUME", "Volume", 0, 100, 70, nullptr, false, 0, true}, {None, "trim", "TRIM", "Trim", -48, 48, 0, nullptr, true, 0, true}, {0x10, "level", "PATCH LEVEL", "Level", 0, 100, 80, nullptr, false, 0, false}, {0x11, "pan", "PAN", "Pan", 0, 100, 50, nullptr, true, 0, true}, {0x12, "feel", "ANALOG FEEL", "Analog Feel", 0, 100, 0, nullptr, false, .3f, true},
  {0x21, "eq.lf", "LOW FREQUENCY", "Low", 0, 1, 0, wLowFreq, false, .1f, false}, {0x22, "eq.l", "LOW GAIN", "Low Gain", 0, 30, 15, nullptr, true, .2f, true}, {0x23, "eq.mf", "MIDDLE FREQUENCY", "Middle", 0, 16, 7, wMidFreq, false, .2f, false}, {0x24, "eq.q", "MIDDLE WIDTH", "Q", 0, 4, 1, wQ, false, .1f, false}, {0x25, "eq.m", "MIDDLE GAIN", "Mid Gain", 0, 30, 15, nullptr, true, .3f, true}, {0x26, "eq.hf", "HIGH FREQUENCY", "High", 0, 1, 1, wHighFreq, false, .1f, false}, {0x27, "eq.h", "HIGH GAIN", "High Gain", 0, 30, 15, nullptr, true, .2f, true},
  {0x28, "ab", "TONES A AND B", "A and B", 0, 5, 0, wPair, false, .1f, false}, {0x29, "cd", "TONES C AND D", "C and D", 0, 5, 0, wPairCD, false, .1f, false}, {0x1a, "glide", "GLIDE", "Glide", 0, 1, 0, wOff, false, 0, false}, {0x1b, "glide.m", "GLIDE MODE", "Mode", 0, 1, 0, wGlide, false, 0, false}, {0x1c, "glide.k", "GLIDE BY", "By", 0, 1, 1, wGlideType, false, 0, false}, {0x1d, "glide.t", "GLIDE TIME", "Time", 0, 100, 20, nullptr, false, 0, false},
  {0x1e, "solo", "SOLO", "Solo", 0, 1, 0, wOff, false, 0, false}, {0x1f, "legato", "SOLO LEGATO", "Legato", 0, 1, 0, wOff, false, 0, false}, {0x20, "sync", "SYNC FROM", "Sync From", 0, 4, 0, wSync, false, 0, false}, {0x16, "src1", "CONTROL 1 IS", "Control 1", 0, 5, 0, wSource, false, 0, false}, {0x17, "src2", "CONTROL 2 IS", "Control 2", 0, 5, 1, wSource, false, 0, false}, {0x13, "keeps", "VOICES KEPT", "Voices", 0, 1, 0, wPriority, false, 0, false},
  {0x45, "a.order", "GROUP A ORDER", "Order", 0, 23, 0, nullptr, false, .2f, false}, {Several, "ds", "DISTORTION", "Distortion", 0, 1, 0, wOff, false, .1f, false}, {Several, "ph", "PHASER", "Phaser", 0, 1, 0, wOff, false, .25f, false}, {Several, "sp", "SPECTRUM", "Spectrum", 0, 1, 0, wOff, false, .25f, false}, {Several, "en", "ENHANCER", "Enhancer", 0, 1, 0, wOff, false, .25f, false},
  {0x4a, "ds.t", "DISTORTION TYPE", "Type", 0, 6, 0, wDist, false, .3f, false}, {0x4b, "ds.d", "DISTORTION DRIVE", "Drive", 0, 100, 50, nullptr, false, .5f, true}, {0x4c, "ds.l", "DISTORTION LEVEL", "Level", 0, 100, 70, nullptr, false, .1f, false},
  {0x4d, "ph.m", "PHASER FREQUENCY", "Frequency", 0, 99, 40, nullptr, false, .6f, true}, {0x4e, "ph.r", "PHASER RATE", "Rate", 0, 99, 3, nullptr, false, .3f, true}, {0x4f, "ph.d", "PHASER DEPTH", "Depth", 0, 100, 50, nullptr, false, .5f, true}, {0x50, "ph.q", "PHASER RESONANCE", "Resonance", 0, 100, 40, nullptr, false, .4f, true}, {0x51, "ph.x", "PHASER MIX", "Mix", 0, 100, 100, nullptr, false, .3f, true},
  {0x52, "sp1", "SPECTRUM 250 HZ", "250", 0, 30, 15, nullptr, true, .4f, true}, {0x53, "sp2", "SPECTRUM 500 HZ", "500", 0, 30, 15, nullptr, true, .4f, true}, {0x54, "sp3", "SPECTRUM 1 KHZ", "1K", 0, 30, 15, nullptr, true, .4f, true}, {0x55, "sp4", "SPECTRUM 2 KHZ", "2K", 0, 30, 15, nullptr, true, .4f, true}, {0x56, "sp5", "SPECTRUM 4 KHZ", "4K", 0, 30, 15, nullptr, true, .4f, true}, {0x57, "sp6", "SPECTRUM 8 KHZ", "8K", 0, 30, 15, nullptr, true, .4f, true}, {0x58, "sp.w", "SPECTRUM WIDTH", "Width", 0, 4, 1, wCurve, false, .2f, false},
  {0x59, "en.s", "ENHANCER SENSITIVITY", "Sense", 0, 100, 50, nullptr, false, .4f, true}, {0x5a, "en.x", "ENHANCER MIX", "Mix", 0, 100, 40, nullptr, false, .4f, true},
  {0x3e, "b.x", "GROUP B BALANCE", "Balance", 0, 100, 50, nullptr, false, .2f, true}, {0x5b, "b.order", "GROUP B ORDER", "Order", 0, 5, 0, nullptr, false, .2f, false}, {Several, "ch", "CHORUS", "Chorus", 0, 1, 1, wOff, false, .1f, false}, {Several, "dl", "DELAY", "Delay", 0, 1, 0, wOff, false, .1f, false}, {Several, "rv", "REVERB", "Reverb", 0, 1, 1, wOff, false, 0, false},
  {0x5f, "ch.r", "CHORUS RATE", "Rate", 0, 99, 4, nullptr, false, .2f, true}, {0x60, "ch.d", "CHORUS DEPTH", "Depth", 0, 100, 50, nullptr, false, .4f, true}, {0x61, "ch.t", "CHORUS TIME", "Time", 0, 99, 61, nullptr, false, .3f, false}, {0x62, "ch.b", "CHORUS FEEDBACK", "Feedback", 0, 98, 49, nullptr, true, .1f, true}, {0x63, "ch.l", "CHORUS LEVEL", "Level", 0, 100, 100, nullptr, false, .1f, true},
  {0x65, "dl.c", "DELAY MIDDLE TIME", "Middle", 0, 255, 125, nullptr, false, .3f, true}, {0x67, "dl.cl", "DELAY MIDDLE LEVEL", "Level", 0, 100, 0, nullptr, false, .2f, true}, {0x68, "dl.a", "DELAY LEFT TIME", "Left", 0, 255, 125, nullptr, false, .3f, true}, {0x6a, "dl.al", "DELAY LEFT LEVEL", "Level", 0, 100, 50, nullptr, false, .2f, true}, {0x6b, "dl.r", "DELAY RIGHT TIME", "Right", 0, 255, 110, nullptr, false, .3f, true}, {0x6d, "dl.rl", "DELAY RIGHT LEVEL", "Level", 0, 100, 50, nullptr, false, .2f, true}, {0x6e, "dl.b", "DELAY FEEDBACK", "Feedback", 0, 98, 60, nullptr, true, .15f, true},
  {0x6f, "rv.t", "REVERB TYPE", "Type", 0, 9, 4, wRoom, false, .2f, false}, {0x70, "rv.p", "REVERB PRE DELAY", "Pre Delay", 0, 120, 20, nullptr, false, .2f, true}, {0x71, "rv.e", "REVERB FIRST ECHOES", "First", 0, 100, 0, nullptr, false, .2f, true}, {0x72, "rv.h", "REVERB DAMPING", "Damping", 0, 16, 14, wDamp, false, .2f, false}, {0x73, "rv.s", "REVERB TIME", "Time", 0, 99, 20, nullptr, false, .2f, true}, {0x74, "rv.l", "REVERB LEVEL", "Level", 0, 100, 50, nullptr, false, .1f, true},
  {0x3f, "fx1", "EFFECT CONTROL 1 IS", "Control", 0, 5, 0, wSource, false, 0, false}, {0x40, "fx1.to", "EFFECT CONTROL 1 GOES TO", "Goes To", 0, 14, 0, wFxDest, false, 0, false}, {0x41, "fx1.by", "EFFECT CONTROL 1 DEPTH", "Depth", 0, 100, 50, nullptr, true, 0, false}, {0x42, "fx2", "EFFECT CONTROL 2 IS", "Control", 0, 5, 1, wSource, false, 0, false}, {0x43, "fx2.to", "EFFECT CONTROL 2 GOES TO", "Goes To", 0, 14, 0, wFxDest, false, 0, false}, {0x44, "fx2.by", "EFFECT CONTROL 2 DEPTH", "Depth", 0, 100, 50, nullptr, true, 0, false}};
#define LFO(n, id, name) \
  {n, id, name " SHAPE", "Shape", 0, 7, 0, wShape, false, .3f, false}, {n + 1, id ".r", name " RATE", "Rate", 0, 100, 70, nullptr, false, .3f, true}, {n + 2, id ".w", name " DELAY", "Delay", 0, 101, 0, nullptr, false, .2f, false}, {n + 3, id ".f", name " FADE", "Fade", 0, 100, 50, nullptr, true, .2f, false}, {n + 4, id ".o", name " OFFSET", "Offset", 0, 2, 1, wOffset, false, 0, false}, {n + 5, id ".k", name " BEGINS WITH KEY", "By Key", 0, 1, 1, wOff, false, .1f, false}, \
  {n + 6, id ".p", name " TO PITCH", "Pitch", 0, 100, 50, nullptr, true, 0, false}, {n + 7, id ".c", name " TO CUTOFF", "Cutoff", 0, 100, 50, nullptr, true, .3f, true}, {n + 8, id ".l", name " TO LEVEL", "Level", 0, 100, 50, nullptr, true, .2f, false}
#define ROUTE(n, id, name, to) {n, id, name " GOES TO", "Goes To", 0, 11, to, wDest, false, 0, false}, {n + 1, id ".by", name " DEPTH", "Depth", 0, 100, 50, nullptr, true, .1f, false}
constexpr Row Tone[JdToneControls] = {
  {Several, "on", "SWITCH", "Tone", 0, 1, 1, wOff, false, 0, false}, {0x01, "wave", "WAVE", "Wave", 0, JdWaves - 1, 0, wWave, false, .2f, false}, {0x03, "fxm.c", "FXM COLOUR", "FXM Colour", 0, 7, 0, wColour, false, .2f, false}, {0x04, "fxm", "FXM DEPTH", "FXM", 0, 100, 0, nullptr, false, .15f, true}, {0x05, "sync", "SYNC", "Sync", 0, 1, 0, wOff, false, 0, false}, {0x06, "wait.m", "DELAY MODE", "Begins", 0, 4, 0, wDelay, false, 0, false}, {0x07, "wait", "DELAY TIME", "After", 0, 127, 0, nullptr, false, 0, false},
  {0x08, "semi", "SEMITONES", "Semitones", 0, 96, 48, nullptr, true, 0, false}, {0x09, "fine", "FINE", "Fine", 0, 100, 50, nullptr, true, .05f, false}, {0x0a, "rand", "RANDOM PITCH", "Random", 0, 100, 0, nullptr, false, 0, false}, {0x0b, "track", "KEY TRACKING", "Tracking", 0, 16, 12, wPitchTrack, false, 0, false}, {0x0d, "bend", "FOLLOWS THE BEND", "Bend", 0, 1, 1, wOff, false, 0, false},
  {0x0c, "p.env", "PITCH ENVELOPE DEPTH", "Depth", 0, 24, 12, nullptr, true, 0, false}, {0x0e, "p.v", "PITCH ENVELOPE BY VELOCITY", "Velocity", 0, 100, 50, nullptr, true, 0, false}, {0x0f, "p.vt", "PITCH ENVELOPE TIME BY VELOCITY", "Velo Time", 0, 100, 50, nullptr, true, 0, false}, {0x10, "p.kt", "PITCH ENVELOPE TIME BY KEY", "Key Time", 0, 20, 10, nullptr, true, 0, false},
  {0x11, "p.l0", "PITCH ENVELOPE LEVEL 0", "L0", 0, 100, 50, nullptr, true, 0, false}, {0x12, "p.t1", "PITCH ENVELOPE TIME 1", "T1", 0, 100, 0, nullptr, false, 0, false}, {0x13, "p.l1", "PITCH ENVELOPE LEVEL 1", "L1", 0, 100, 50, nullptr, true, 0, false}, {0x14, "p.t2", "PITCH ENVELOPE TIME 2", "T2", 0, 100, 0, nullptr, false, 0, false}, {0x15, "p.s", "PITCH ENVELOPE SUSTAIN", "Sustain", 0, 100, 50, nullptr, true, 0, false}, {0x16, "p.t3", "PITCH ENVELOPE TIME 3", "T3", 0, 100, 0, nullptr, false, 0, false}, {0x17, "p.l3", "PITCH ENVELOPE LEVEL 3", "L3", 0, 100, 50, nullptr, true, 0, false},
  {0x18, "f", "FILTER", "Filter", 0, 2, 2, wFilter, false, .15f, false}, {0x19, "cut", "CUTOFF", "Cutoff", 0, 100, 100, nullptr, false, .6f, true}, {0x1a, "res", "RESONANCE", "Resonance", 0, 100, 0, nullptr, false, .4f, true}, {0x1b, "cut.key", "CUTOFF KEY TRACKING", "Tracking", 0, 40, 10, nullptr, false, .1f, false}, {0x1c, "cut.env", "FILTER ENVELOPE DEPTH", "Envelope", 0, 100, 50, nullptr, true, .4f, true},
  {0x1d, "f.v", "FILTER ENVELOPE BY VELOCITY", "Velocity", 0, 100, 50, nullptr, true, .2f, false}, {0x1e, "f.vt", "FILTER ENVELOPE TIME BY VELOCITY", "Velo Time", 0, 100, 50, nullptr, true, .05f, false}, {0x1f, "f.kt", "FILTER ENVELOPE TIME BY KEY", "Key Time", 0, 20, 10, nullptr, true, .05f, false}, {0x20, "f.t1", "FILTER ENVELOPE TIME 1", "T1", 0, 100, 0, nullptr, false, .2f, false}, {0x21, "f.l1", "FILTER ENVELOPE LEVEL 1", "L1", 0, 100, 100, nullptr, false, .4f, false}, {0x22, "f.t2", "FILTER ENVELOPE TIME 2", "T2", 0, 100, 0, nullptr, false, .4f, false}, {0x23, "f.l2", "FILTER ENVELOPE LEVEL 2", "L2", 0, 100, 100, nullptr, false, .4f, false},
  {0x24, "f.t3", "FILTER ENVELOPE TIME 3", "T3", 0, 100, 0, nullptr, false, .4f, false}, {0x25, "f.s", "FILTER ENVELOPE SUSTAIN", "Sustain", 0, 100, 100, nullptr, false, .4f, false}, {0x26, "f.t4", "FILTER ENVELOPE TIME 4", "T4", 0, 100, 30, nullptr, false, .2f, false}, {0x27, "f.l4", "FILTER ENVELOPE LEVEL 4", "L4", 0, 100, 0, nullptr, false, .2f, false},
  {0x28, "lvl", "LEVEL", "Level", 0, 100, 100, nullptr, false, .15f, true}, {0x29, "bias.w", "LEVEL BIAS", "Bias", 0, 2, 0, wBias, false, 0, false}, {0x2a, "bias.k", "LEVEL BIAS KEY", "From Key", 0, 127, 60, nullptr, false, 0, false}, {0x2b, "bias", "LEVEL BIAS DEPTH", "Bias Depth", 0, 20, 10, nullptr, true, 0, false}, {0x2c, "pan", "PAN", "Pan", 0, 103, 50, nullptr, true, .2f, true}, {0x2d, "pan.key", "PAN BY KEY", "Pan by Key", 0, 14, 7, wPanTrack, false, .1f, false}, {0x38, "curve", "VELOCITY CURVE", "Curve", 0, 6, 2, wCurve, false, 0, false}, {0x39, "hold", "FOLLOWS THE PEDAL", "Pedal", 0, 1, 1, wOff, false, 0, false},
  {0x2e, "a.v", "LEVEL ENVELOPE BY VELOCITY", "Velocity", 0, 100, 70, nullptr, true, .1f, false}, {0x2f, "a.vt", "LEVEL ENVELOPE TIME BY VELOCITY", "Velo Time", 0, 100, 50, nullptr, true, 0, false}, {0x30, "a.kt", "LEVEL ENVELOPE TIME BY KEY", "Key Time", 0, 20, 10, nullptr, true, 0, false}, {0x31, "a.t1", "LEVEL ENVELOPE TIME 1", "T1", 0, 100, 0, nullptr, false, .1f, false}, {0x32, "a.l1", "LEVEL ENVELOPE LEVEL 1", "L1", 0, 100, 100, nullptr, false, .1f, false}, {0x33, "a.t2", "LEVEL ENVELOPE TIME 2", "T2", 0, 100, 0, nullptr, false, .2f, false}, {0x34, "a.l2", "LEVEL ENVELOPE LEVEL 2", "L2", 0, 100, 100, nullptr, false, .2f, false},
  {0x35, "a.t3", "LEVEL ENVELOPE TIME 3", "T3", 0, 100, 0, nullptr, false, .2f, false}, {0x36, "a.s", "LEVEL ENVELOPE SUSTAIN", "Sustain", 0, 100, 100, nullptr, false, .15f, false}, {0x37, "a.t4", "LEVEL ENVELOPE TIME 4", "T4", 0, 100, 30, nullptr, false, .15f, false},
  LFO(0x3a, "l1", "LFO 1"), LFO(0x43, "l2", "LFO 2"),
  ROUTE(0x4c, "c1.a", "CONTROL 1 FIRST ROUTE", 4), ROUTE(0x4e, "c1.b", "CONTROL 1 SECOND ROUTE", 6), ROUTE(0x50, "c1.c", "CONTROL 1 THIRD ROUTE", 8), ROUTE(0x52, "c1.d", "CONTROL 1 FOURTH ROUTE", 10), ROUTE(0x54, "c2.a", "CONTROL 2 FIRST ROUTE", 0), ROUTE(0x56, "c2.b", "CONTROL 2 SECOND ROUTE", 4), ROUTE(0x58, "c2.c", "CONTROL 2 THIRD ROUTE", 1), ROUTE(0x5a, "c2.d", "CONTROL 2 FOURTH ROUTE", 3),
  {0x200, "k.low", "LOWEST KEY", "Low Key", 0, 127, 0, nullptr, false, 0, false}, {0x204, "k.high", "HIGHEST KEY", "High Key", 0, 127, 127, nullptr, false, 0, false}, {0x208, "k.v", "VELOCITY", "Velocity", 0, 2, 0, wVelocity, false, 0, false}, {0x20c, "k.p", "VELOCITY POINT", "Point", 1, 127, 64, nullptr, false, 0, false}, {0x210, "k.f", "VELOCITY FADE", "Fade", 0, 127, 0, nullptr, false, 0, false}};   // (from 0x200: a tone's, but among the bytes of the whole, from 0x2a on)
#undef LFO
#undef ROUTE
constexpr const char *SectionName[JdSections] = {"PLAY", "EFFECTS A", "EFFECTS B", "WAVE", "PITCH", "FILTER", "FILTER ENVELOPE", "LEVEL", "LEVEL ENVELOPE", "LFO 1", "LFO 2", "CONTROL 1", "CONTROL 2", "KEYS"};
enum : uint8_t { PhBass, PhLead, PhSeq, PhHit, PhDrone, PhArp, PhPad, PhStab, PhSlow, PhPulse, PhMotion, PhMelody, Phrases };
struct JdRecipe { const char *name, *family, *text; uint8_t phrase; };
#include "vault_jd990_recipes.inc"
int digit(char c) { return c >= 'a' ? c - 'a' + 10 : c - '0'; }
const Row &rowOf(int k) { return k < JdHead ? Head[k] : Tone[(k - JdHead) % JdToneControls]; }
struct Table {
  std::deque<std::string> text; std::vector<VaultParam> q; std::vector<VaultSection> section; int next = 0;
  const char *keep(const std::string &s) { text.push_back(s); return text.back().c_str(); }
  void add(const std::string &id, const std::string &name, const Row &r, int def) {
    static const int free[] = {5, 8, 9, 10, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 33, 34, 35, 36, 37, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 68, 69, 70, 71, 72, 73, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 102, 103, 104, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119};
    static std::array<std::string, 30> chain; static const char *chains[30]; if (chain[0].empty()) for (int i = 0; i < 30; ++i) { static const char *const a[] = {"DIST", "PHASER", "SPECTRUM", "ENHANCER"}, *const b[] = {"CHORUS", "DELAY", "REVERB"}; for (int p = 0; p < (i < 24 ? 4 : 3); ++p) chain[size_t(i)] += std::string(p ? " > " : "") + (i < 24 ? a[Order[i][p]] : b[OrderB[i - 24][p]]); chains[i] = chain[size_t(i)].c_str(); }
    VaultParam p; p.id = keep(id); p.name = keep(name); p.label = r.label; p.section = uint8_t(section.size() - 1); p.control = VcKnob; p.colour = Cap; p.roam = r.roam; p.cc = r.cc && next < int(std::size(free)) ? int16_t(free[next++]) : int16_t(-1); const int n = r.high - r.low; const char *const *words = r.words; if (!words && r.at == 0x45 && r.high == 23) words = chains; if (!words && r.at == 0x5b && r.high == 5) words = chains + 24;
    if (words) { p.control = VcSwitch; p.unit = VuWords; p.steps = uint8_t(n + 1); p.words = words; p.def = (float(def - r.low) + .5f) / float(n + 1); } else { p.notches = uint16_t(n); p.unit = r.mid ? VuBipolar : VuPercent; p.def = float(def - r.low) / float(n); }
    q.push_back(p); ++section.back().count;
  }
  Table() {
    for (int s = 0; s < JdWhole; ++s) { section.push_back({SectionName[s], int(q.size()), 0}); for (int k = 0; k < JdCounts[s]; ++k) { const Row &r = Head[jdFirst(s) + k]; add(r.id, r.name, r, r.def); } }
    for (int t = 0; t < JdTones; ++t) for (int s = JdWhole; s < JdSections; ++s) {
      const char low = char('a' + t), high = char('A' + t); section.push_back({keep(std::string(SectionName[s]) + " " + high), int(q.size()), 0});
      for (int k = 0; k < JdCounts[s]; ++k) { const Row &r = Tone[jdFirst(s) + k]; add(std::string(1, low) + "." + r.id, std::string("TONE ") + high + " " + r.name, r, s == JsWave && k == JwOn ? int(t == 0) : r.def); }
    }
  }
};
const Table &T() { static const Table t; return t; }
const VaultParam &P(int k) { return T().q[size_t(k)]; }
int W(const float *v, int k) { return jdWhole(k, v[k]); }
int X(const float *v, int tone, int section, int control) { return W(v, jdAt(tone, section, control)); }
#include "vault_jd990_moves.inc"
#include "vault_jd990_read.inc"
} // namespace
int jdLeast(int k) { return rowOf(k).low; }
int jdWhole(int k, float v) { const auto &p = P(k); const Row &r = rowOf(k); if (p.steps) return r.low + vaultPlace(p, v); return r.low + int(std::lround(std::clamp(v, 0.f, 1.f) * float(r.high - r.low))); }
float jdFrom(int k, int x) { const auto &p = P(k); const Row &r = rowOf(k); x = std::clamp(x, int(r.low), int(r.high)) - r.low; return p.steps ? vaultAt(p, x) : float(x) / float(r.high - r.low); }
bool jdOn(const float *v, int t) { return X(v, t, JsWave, JwOn); }
int jdByte(int k) { const int at = rowOf(k).at; if (at < 0) return -1; if (k < JdHead) return at; const int t = (k - JdHead) / JdToneControls; return at >= 0x200 ? 0x2a + at - 0x200 + t : JdCommon + JdToneBytes * t + at; }
const uint8_t *jdOrder(int o) { return Order[std::clamp(o, 0, 23)]; }
const uint8_t *jdOrderB(int o) { return OrderB[std::clamp(o, 0, 5)]; }
float jdTap(int x, float bpm) {
  static constexpr float beats[] = {.25f, 1.f / 3, .5f, 2.f / 3, .75f, 1, 4.f / 3, 1.5f, 2, 4}; if (x >= 246) return beats[std::min(x, 255) - 246] * 60000 / std::max(bpm, 10.f);
  return x < 50 ? .1f * float(x + 1) : x < 60 ? 5.5f + .5f * float(x - 50) : x < 90 ? float(11 + x - 60) : x < 106 ? float(50 + 10 * (x - 90)) : float(220 + 20 * (x - 106));
}
void jdPatch(const float *v, float bpm, uint8_t *q) {
  std::fill(q, q + JdPatch, uint8_t(0)); std::fill(q, q + 16, uint8_t(' ')); q[0] = 'A';
  for (int k = 0; k < Jd990Params; ++k) if (const int at = jdByte(k); at >= 0) q[at] = uint8_t(W(v, k));
  int on = 0; for (int t = 0; t < JdTones; ++t) { on |= jdOn(v, t) << t; uint8_t *o = q + JdCommon + JdToneBytes * t; const int w = X(v, t, JsWave, JwWave); o[1] = uint8_t(w >> 7); o[2] = uint8_t(w & 127); } q[0x18] = q[0x19] = uint8_t(on);
  for (int k : {JbCentre, JbLeft, JbRight}) {   // (a time that is a note's: what is nearest to it at the session's tempo, three seconds at most)
    int x = W(v, jdAt(-1, JsEffectsB, k)); if (x >= 246) { const float ms = jdTap(x, bpm); x = 245; while (x > 0 && jdTap(x - 1, bpm) >= ms) --x; if (x > 0 && ms - jdTap(x - 1, bpm) < jdTap(x, bpm) - ms) --x; } const int at = jdByte(jdAt(-1, JsEffectsB, k)); q[at] = uint8_t(x >> 7); q[at + 1] = uint8_t(x & 127); }
  for (int p = 0; p < 4; ++p) q[0x46 + p] = uint8_t(W(v, jdAt(-1, JsEffectsA, JaDist + jdOrder(q[0x45])[p]))); for (int p = 0; p < 3; ++p) q[0x5c + p] = uint8_t(W(v, jdAt(-1, JsEffectsB, JbChorus + jdOrderB(q[0x5b])[p])));
  q[0x75] = 1;   // (bend is ours: its ranges stay at nothing)
}
const char *jdWaveName(int w) { return wWave[std::clamp(w, 0, JdWaves - 1)]; }
float jdSeconds(int t) { return t < 10 ? .0005f * float(t) : .19f * std::exp2(float(t - 50) / 8.2f); }
const std::vector<std::string> &jd990RecipeFaults() { return faults; }
const VaultPhrase &vaultJd990Phrase(int r) { return PhraseTable[Recipes[std::clamp(r, 0, Count - 1)].phrase]; }
const VaultMachine &vaultJd990() {
  static const VaultMachine m = [] {
    static std::vector<VaultRecipe> r; for (auto &q : Recipes) r.push_back({q.name, q.family, "", q.phrase}); const auto &t = T();
    VaultMachine k; k.name = "JD-990"; k.maker = "ROLAND"; k.years = "1993"; k.voices = "24 VOICES"; k.param = t.q.data(); k.params = int(t.q.size()); k.section = t.section.data(); k.sections = int(t.section.size()); k.recipe = r.data(); k.recipes = Count; k.start = jdAt(0, JsFilter, JfCutoff); k.read = read; k.text = text; k.sway = sway; k.scopes = scopes; k.cross = cross; k.idle = idle; k.fixed = fixed; k.fine = fine; k.drawn = drawn; k.place = jdPlace; k.row = jdRow; k.press = jdPress; k.modulate = modulate; k.reach = 10; k.rise = rise;
    return k;
  }();
  return m;
}
} // namespace amalthea
