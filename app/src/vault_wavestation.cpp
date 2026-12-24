// SPDX-License-Identifier: GPL-3.0-or-later
// The Wavestation's table: four waves and what is common to them, its wave sequences, its effects, how the draws and the SEQUENCER may
// move them, its recipes (docs/WAVESTATION.md). Its sound: vault_wavestation_dsp.cpp; its panel: vault_wavestation_ui.cpp.
#include "vault_wavestation.hpp"
#include "vault_dsp.hpp"
#include "vault_ui.hpp"
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <string>
namespace amalthea {
namespace {
const WsSound Sounds[WsSounds] = {
  {"MAGIC ORGAN", 0}, {"MAGIC 1", 0}, {"CRICKETS", 0}, {"NOISE", 0}, {"GRAND PIANO", 1}, {"DIGI PIANO", 1}, {"SYNTH PAD", 0}, {"SYNTH PAD 2", 0}, {"AIR SYNTH", 0}, {"VOICE SYNTH", 0}, {"VOICE SYNTH 2", 0}, {"BELL WIND", 0}, {"PWM", 0}, {"ANA STRINGS", 0}, {"SQUARE RES", 0}, {"RES WAVE", 0}, {"TRASH WAVE", 0}, {"TRASH WAVE 2", 0}, {"PSYCHO WAVE", 0}, {"SYN BASS", 0}, {"SYN BASS 2", 0}, {"DYNO BASS", 0}, {"DYNO BASS 2", 0}, {"DEEP BASS", 0}, {"DEEP BASS 2", 0}, {"MINI BASS", 0}, {"MINI BASS 2", 0}, {"SLAP BASS", 1}, {"FRETLESS", 0}, {"FRETLESS 2", 0},
  {"CELLO", 0}, {"CELLO 2", 0}, {"ALTO SAX", 0}, {"HORN SECTION", 0}, {"FRENCH HORN", 0}, {"PAN FLUTE", 0}, {"PAN FLUTE 2", 0}, {"HARD FLUTE", 0}, {"WOOD FLUTE", 0}, {"HARMONIUM", 0}, {"HARMONIUM 2", 0}, {"GUITAR 1", 1}, {"GUITAR 2", 1}, {"HARP", 1}, {"HARP 2", 1}, {"SHAMISEN", 1}, {"SHAMISEN 2", 1}, {"MARIMBA", 1}, {"MARIMBA 2", 1}, {"MARIMBA LOOP", 0}, {"HARD KALIMBA", 1}, {"SOFT KALIMBA", 1}, {"SOFT KALIMBA 2", 1}, {"VIBES", 1}, {"PERC BELL", 1}, {"M. HEAVEN", 0}, {"BRIGHT BELL", 1}, {"BRIGHT BELL 2", 1}, {"DRUM KIT", 1},
  {"KICK", 1}, {"AMBI KICK", 1}, {"CRACK SNARE", 1}, {"SNARE", 1}, {"SIDESTICK", 1}, {"TOM", 1}, {"HI-HAT CLOSED", 1}, {"HI-HAT OPEN", 1}, {"CONGA", 1}, {"CONGA LOOP", 0}, {"CLAVES", 1}, {"TENNY HIT", 1}, {"THONK", 1}, {"TICK HIT", 1}, {"POT HIT", 1}, {"HAMMER", 1}, {"PIANO HIT", 1}, {"NOISE VIBE", 1}, {"TUUNN", 1}, {"PEHH", 1}, {"THUUM", 1}, {"KAAHH", 1}, {"TCHH", 1}, {"PAN", 1}, {"TI", 1}, {"CAP", 1}, {"CHHI", 1}, {"TINN", 1}, {"HAAA", 1}, {"GLOTTAL", 0},
  {"VS 126", 2}, {"VS 127", 2}, {"VS 128", 2}, {"VS 129", 2}, {"VS 130", 2}, {"VS 131", 2}, {"VS 132", 2}, {"VS 133", 2}, {"VS 134", 2}, {"VS 135", 2}, {"VS 136", 2}, {"VS 137", 2}, {"VS 138", 2}, {"VS 139", 2}, {"VS 140", 2}, {"VS 141", 2}, {"VS 142", 2}, {"VS 143", 2}, {"VS 144", 2}, {"VS 145", 2}, {"VS 146", 2}, {"VS 147", 2}, {"VS 148", 2}, {"VS 149", 2}, {"VS 150", 2}, {"VS 151", 2}, {"VS 152", 2}, {"VS 153", 2}, {"VS 154", 2}, {"VS 155", 2}};
constexpr WsDial None{"", -1, 0, 0};
#define HALL(name, n, pre, a, b, c, d, e) {name, n, {{"MIX", 0, 0, 100}, {"DECAY", 6, 0, 99}, {"PREDELAY", 3, 0, pre}, {"DAMPING", 5, 0, 99}, {"EARLY", 4, 1, 10}}, {a, b, c, d, e}}
#define EARLY(name, n) {name, n, {{"MIX", 0, 0, 100}, {"DECAY", 4, 1, 80}, {"PREDELAY", 3, 0, 200}, {"LOW", 5, -12, 12}, {"HIGH", 6, -12, 12}}, {50, 40, 20, 0, 0}}
#define TAPS(name, n, t) {name, n, {{"MIX", 0, 0, 100}, {"TIME 1", 6, 0, 500}, {"TIME 2", 7, 0, 500}, {"FEEDBACK", 8, -100, 100}, {"HIGH", 10, -12, 12}}, {50, t, 400, 50, 0}}
#define CHORUS(name, n, r, d, s) {name, n, {{"RATE", 5, 1, 100}, {"DEPTH", 8, 0, 100}, {"SHAPE", 9, -21, 20}, {"DELAY L", 3, 0, 500}, {"DELAY R", 4, 0, 500}}, {r, d, s, 11, 23}}
#define FLANGER(name, n, m, r, t, q) {name, n, {{"MIX", 0, -10, 10}, {"RATE", 5, 0, 100}, {"RANGE", 4, 0, 100}, {"TOP", 3, 0, 200}, {"RESONANCE", 8, -100, 100}}, {m, r, 100, t, q}}
#define PHASER(name, n, m, c, r, d, f) {name, n, {{"MIX", 0, -10, 10}, {"CENTER", 2, 0, 100}, {"RATE", 3, 0, 100}, {"DEPTH", 6, 0, 100}, {"FEEDBACK", 9, -100, 100}}, {m, c, r, d, f}}
#define ECHO(name, n, k4, l4, h4, k5, l5, h5, a4, a5, n4, n5) {name, n, {{"ECHO", 0, 0, 11}, {"TIME", 1, 0, 500}, {"FEEDBACK", 2, -100, 100}, {n4, k4, l4, h4}, {n5, k5, l5, h5}}, {5, 250, 40, a4, a5}}
const WsFx Fx[WsEffects] = {
  {"OFF", 0, {None, None, None, None, None}, {}},
  HALL("SMALL HALL", 1, 400, 30, 40, 55, 55, 5), HALL("MEDIUM HALL", 2, 375, 30, 45, 65, 65, 5), HALL("LARGE HALL", 3, 190, 30, 40, 170, 70, 5), HALL("SMALL ROOM", 4, 400, 45, 20, 22, 12, 7), HALL("LARGE ROOM", 5, 400, 35, 20, 55, 25, 8), HALL("LIVE STAGE", 6, 400, 35, 30, 25, 40, 8), HALL("WET PLATE", 7, 400, 30, 30, 50, 60, 1), HALL("DRY PLATE", 8, 400, 20, 20, 60, 40, 10), HALL("SPRING", 9, 400, 20, 30, 0, 50, 5),
  EARLY("EARLY 1", 10), EARLY("EARLY 2", 11), EARLY("EARLY 3", 12),
  {"GATED REVERB", 13, {{"MIX", 0, 0, 100}, {"DECAY", 5, 1, 80}, {"HOLD", 1, 0, 80}, {"THRESHOLD", 3, 0, 100}, {"PREDELAY", 4, 0, 200}}, {50, 30, 10, 50, 0}}, {"REVERSE GATE", 14, {{"MIX", 0, 0, 100}, {"DECAY", 5, 1, 80}, {"HOLD", 1, 0, 80}, {"THRESHOLD", 3, 0, 100}, {"PREDELAY", 4, 0, 200}}, {50, 35, 30, 50, 20}},
  {"STEREO DELAY", 15, {{"MIX", 0, 0, 100}, {"TIME", 6, 0, 500}, {"FEEDBACK", 13, -100, 100}, {"FACTOR", 7, 0, 42}, None}, {40, 256, 40, 1, 0}}, {"PING-PONG", 16, {{"MIX", 0, 0, 100}, {"TIME", 6, 0, 500}, {"FEEDBACK", 13, -100, 100}, {"FACTOR", 7, 0, 42}, None}, {40, 256, 40, 0, 0}},
  {"DUAL DELAY", 17, {{"MIX", 0, 0, 11}, {"TIME L", 1, 0, 500}, {"FEEDBACK L", 2, -100, 100}, {"TIME R", 4, 0, 500}, {"FEEDBACK R", 5, -100, 100}}, {5, 200, 55, 400, 45}}, TAPS("MULTI-TAP 1", 18, 300), TAPS("MULTI-TAP 2", 19, 267), TAPS("MULTI-TAP 3", 20, 300),
  CHORUS("STEREO CHORUS", 21, 15, 60, 10), CHORUS("QUAD CHORUS", 22, 33, 50, -11), CHORUS("CROSS CHORUS", 23, 33, 50, -11), {"HARMONIC CHORUS", 24, {{"RATE", 4, 1, 100}, {"DEPTH", 7, 0, 100}, {"SPLIT", 10, 0, 18}, {"DELAY L", 2, 0, 500}, {"DELAY R", 3, 0, 500}}, {35, 100, 1, 22, 46}},
  FLANGER("FLANGER 1", 25, -8, 20, 5, -85), FLANGER("FLANGER 2", 26, 5, 20, 10, 85), FLANGER("CROSS FLANGER", 27, -5, 0, 50, 85), {"EXCITER", 28, {{"MIX", 0, 0, 11}, {"DENSITY", 1, 0, 100}, {"HOT SPOT", 2, 1, 4}, {"WIDTH", 3, 0, 100}, {"HIGH", 6, -12, 12}}, {11, 80, 1, 50, 1}},
  PHASER("PHASER 1", 31, -5, 40, 6, 30, 70), PHASER("PHASER 2", 32, 5, 27, 20, 97, -30), {"ROTARY SPEAKER", 33, {{"MIX", 0, 0, 10}, {"VIBRATO", 2, 0, 15}, {"ACCELERATION", 4, 1, 15}, {"SLOW", 6, 1, 100}, {"FAST", 7, 1, 100}}, {10, 9, 4, 25, 70}},
  {"MOD PAN", 34, {{"MIX", 0, 1, 11}, {"RATE", 3, 1, 100}, {"DEPTH", 4, 0, 10}, {"LOW", 7, -12, 12}, {"HIGH", 8, -12, 12}}, {11, 20, 10, 0, 0}}, {"QUAD MOD PAN", 35, {{"MIX", 0, 1, 11}, {"RATE", 3, 1, 100}, {"DEPTH", 4, 0, 10}, {"LOW", 7, -12, 12}, {"HIGH", 8, -12, 12}}, {11, 20, 10, 0, 0}}, {"PARAMETRIC EQ", 36, {{"LOW", 1, -12, 12}, {"MID", 5, -12, 12}, {"MID FREQ", 2, 0, 100}, {"WIDTH", 6, 0, 100}, {"HIGH", 8, -12, 12}}, {3, 3, 8, 50, 3}},
  {"CHORUS-DELAY", 37, {{"RATE", 1, 1, 100}, {"DEPTH", 2, 0, 100}, {"FEEDBACK", 3, -100, 100}, {"ECHO", 4, 0, 100}, {"TIME", 5, 0, 450}}, {30, 50, 10, 30, 110}}, {"FLANGER-DELAY", 38, {{"RATE", 1, 1, 100}, {"DEPTH", 2, 0, 100}, {"FEEDBACK", 3, -100, 100}, {"ECHO", 4, 0, 100}, {"TIME", 5, 0, 450}}, {10, 50, -90, 50, 400}},
  ECHO("DELAY / HALL", 39, 3, 0, 100, 5, 0, 99, 20, 99, "REVERB", "DECAY"), ECHO("DELAY / ROOM", 40, 3, 0, 100, 5, 0, 99, 40, 30, "REVERB", "DECAY"), ECHO("DELAY / CHORUS", 41, 4, 1, 100, 5, 0, 100, 30, 50, "RATE", "DEPTH"), ECHO("DELAY / FLANGER", 42, 4, 1, 100, 5, 0, 100, 9, 50, "RATE", "DEPTH"), ECHO("DELAY / PHASER", 45, 4, 1, 100, 5, 0, 100, 5, 30, "RATE", "DEPTH"), ECHO("DELAY / ROTARY", 46, 6, 1, 100, 7, 1, 100, 25, 70, "SLOW", "FAST"),
  {"PITCH SHIFTER", 47, {{"MIX", 0, 1, 11}, {"SHIFT", 3, 1, 100}, {"DELAY L", 4, 0, 500}, {"DELAY R", 5, 0, 500}, None}, {6, 12, 30, 50, 0}}, {"MOD PITCH SHIFT", 48, {{"MIX", 0, 1, 11}, {"SHIFT", 3, -12, 12}, {"DELAY L", 8, 0, 490}, {"DELAY R", 7, 0, 490}, {"FEEDBACK", 9, 0, 100}}, {6, 7, 50, 30, 20}}};
static_assert(WsEffects == 45);

const char *wSound[WsSounds], *wFx[WsEffects];
const char *const wBus[] = {"A + B", "A", "B", "C", "D", "C + D", "ALL"}, *const wSource[WsSources] = {"KEY", "KEY MID", "VELOC", "VELOC X", "LFO 1", "LFO 2", "ENV 1", "TOUCH", "TCH+WHL", "WHEEL"};
const char *const wShape[] = {"TRI", "SQUARE", "SAW", "RAMP", "RANDOM", "TRI K", "SQUARE K", "SAW K", "RAMP K", "RANDOM K"};
const char *const wSteps[WsStepPlaces] = {"OFF", "2 LOOP", "3 LOOP", "4 LOOP", "6 LOOP", "8 LOOP", "10 LOOP", "12 LOOP", "16 LOOP", "2 ONCE", "3 ONCE", "4 ONCE", "6 ONCE", "8 ONCE", "10 ONCE", "12 ONCE", "16 ONCE", "2 TURN", "3 TURN", "4 TURN", "6 TURN", "8 TURN", "10 TURN", "12 TURN", "16 TURN"};
const char *const wSeries[WsSeriesCount] = {"SAME", "NEXT", "NEAR", "VS UP", "VS ANY", "+ VS", "PADS", "VOICES", "WINDS", "STRUNG", "MALLET", "BASSES", "DRUMS", "HITS", "HIT+VS", "ANY"};
const char *const wTunes[WsTuneCount] = {"NONE", "OCTAVE", "FIFTH", "8 + 5", "FOURTH", "MIN 7", "MAJ 9", "SUS", "PENTA", "PENTA ?", "CLIMB", "FALL", "OCT ?", "WHOLE", "HARM", "DETUNE"};
const char *const wRhythm[WsRhythms] = {"EVEN", "SWING", "3 3 2", "GALLOP", "OFFBEAT", "FASTER", "SLOWER", "RESTS", "ACCENT", "SCATTER", "SWELL", "FADE"};
const char *const wCount[] = {"A", "A C", "A B C D"}, *const wMode[] = {"POLY", "UNISON", "LEGATO"}, *const wLoop[] = {"OFF", "0 > 3", "1 > 3", "2 > 3", "0 <> 3", "1 <> 3", "2 <> 3"}, *const wPlace[] = {"PARALLEL", "SERIES"};
const char *const wMix[] = {"OFF", "LEFT", "90 / 10", "80 / 20", "70 / 30", "60 / 40", "50 / 50", "40 / 60", "30 / 70", "20 / 80", "10 / 90", "RIGHT"};
constexpr uint32_t Cap = 0xc8ccd0;
struct Table {
  std::deque<std::string> text; std::vector<VaultParam> q; std::vector<VaultSection> section;
  const char *keep(const std::string &s) { text.push_back(s); return text.back().c_str(); }
  void open(const std::string &name) { section.push_back({keep(name), int(q.size()), 0}); }
  VaultParam &add(const std::string &id, const std::string &name, const char *label, int cc, float roam) { VaultParam p; p.id = keep(id); p.name = keep(name); p.label = label; p.section = uint8_t(section.size() - 1); p.control = VcButton; p.colour = Cap; p.cc = int16_t(cc); p.roam = roam; q.push_back(p); ++section.back().count; return q.back(); }
  void knob(const std::string &id, const std::string &name, const char *label, int def, int cc = -1, float roam = 1, int notches = 99) { auto &p = add(id, name, label, cc, roam); p.notches = uint16_t(notches); p.def = float(def) / float(notches); }
  void both(const std::string &id, const std::string &name, const char *label, int def, int most, int cc = -1, float roam = 1) { knob(id, name, label, def + most, cc, roam, 2 * most); q.back().unit = VuBipolar; }
  void choice(const std::string &id, const std::string &name, const char *label, const char *const *words, int n, int def, int cc = -1, float roam = .4f) { auto &p = add(id, name, label, cc, roam); p.unit = VuWords; p.steps = uint8_t(n); p.words = words; p.def = (float(def) + .5f) / float(n); }
  Table() {
    static const int free[] = {5, 8, 9, 10, 12, 13, 14, 15, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 33, 34, 35, 36, 37, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 68, 69, 70, 71, 72, 73, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 102, 103, 104, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119};
    for (int i = 0; i < WsSounds; ++i) wSound[i] = Sounds[i].name;
    for (int i = 0; i < WsEffects; ++i) wFx[i] = Fx[i].name;
    int next = 0; auto cc = [&] { return next < int(std::size(free)) ? free[next++] : -1; };
    for (int w = 0; w < WsWaves; ++w) {
      const std::string i = std::string(1, char('a' + w)) + ".", n = std::string("WAVE ") + char('A' + w) + " ";
      open(n + "OSCILLATOR"); choice(i + "wave", n + "WAVE", "Wave", wSound, WsSounds, w == 0 ? 13 : 89 + w, cc(), .5f); both(i + "semi", n + "SEMITONE", "Semi", 0, 24, cc(), .1f); both(i + "fine", n + "FINE TUNING", "Fine", 0, 99, cc(), .15f); knob(i + "level", n + "LEVEL", "Level", 99, cc(), .3f); choice(i + "bus", n + "BUS", "Bus", wBus, 7, 0, -1, .2f);
      open(n + "PITCH"); choice(i + "p.src", n + "PITCH SOURCE", "Source", wSource, WsSources, 4, -1, .3f); both(i + "p.amt", n + "PITCH AMOUNT", "Amount", 0, 127, cc(), .06f); both(i + "ramp", n + "PITCH RAMP", "Ramp", 0, 127, -1, .04f); knob(i + "ramp.t", n + "PITCH RAMP TIME", "Ramp Time", 10, -1, .5f);
      open(n + "FILTER"); knob(i + "cut", n + "CUTOFF", "Cutoff", 80, cc(), .8f); knob(i + "exc", n + "EXCITER", "Exciter", 0, cc(), .6f); both(i + "track", n + "KEYBOARD TRACKING", "Tracking", 50, 127, -1, .3f); choice(i + "f.src", n + "CUTOFF SOURCE 1", "Source 1", wSource, WsSources, 6, -1, .3f); both(i + "f.amt", n + "CUTOFF AMOUNT 1", "Amount 1", 0, 127, cc(), .5f); choice(i + "f.src2", n + "CUTOFF SOURCE 2", "Source 2", wSource, WsSources, 3, -1, .3f); both(i + "f.amt2", n + "CUTOFF AMOUNT 2", "Amount 2", 0, 127, cc(), .4f);
      open(n + "ENVELOPE 1"); knob(i + "e0", n + "ENV 1 LEVEL 0", "Level 0", 0, -1, .5f); knob(i + "et1", n + "ENV 1 TIME 1", "Time 1", 0, -1, .5f); knob(i + "e1", n + "ENV 1 LEVEL 1", "Level 1", 99, -1, .5f); knob(i + "et2", n + "ENV 1 TIME 2", "Time 2", 30, cc(), .6f); knob(i + "e2", n + "ENV 1 LEVEL 2", "Level 2", 60, -1, .5f); knob(i + "et3", n + "ENV 1 TIME 3", "Time 3", 40, -1, .6f); knob(i + "e3", n + "ENV 1 LEVEL 3", "Level 3", 40, -1, .5f); knob(i + "et4", n + "ENV 1 TIME 4", "Time 4", 20, -1, .5f); both(i + "ev", n + "VELOCITY TO ENV 1", "Velocity", 0, 127, -1, .3f);
      open(n + "AMPLIFIER"); knob(i + "a1", n + "AMP TIME 1", "Time 1", 0, cc(), .35f); knob(i + "al1", n + "AMP LEVEL 1", "Level 1", 99, -1, .1f); knob(i + "a2", n + "AMP TIME 2", "Time 2", 30, cc(), .4f); knob(i + "al2", n + "AMP LEVEL 2", "Level 2", 99, -1, .2f); knob(i + "a3", n + "AMP TIME 3", "Time 3", 40, -1, .4f); knob(i + "al3", n + "AMP LEVEL 3", "Level 3", 99, cc(), .2f); knob(i + "a4", n + "AMP TIME 4", "Time 4", 15, cc(), .4f); both(i + "av", n + "VELOCITY TO AMP", "Velocity", 60, 127, -1, .2f); choice(i + "a.src", n + "AMP SOURCE", "Source", wSource, WsSources, 5, -1, .3f); both(i + "a.amt", n + "AMP AMOUNT", "Amount", 0, 127, -1, .3f); both(i + "pan", n + "KEYBOARD TO PAN", "Key Pan", 0, 127, -1, .5f);
      open(n + "LFO"); knob(i + "r1", n + "LFO 1 RATE", "LFO 1 Rate", 80, cc(), .5f); knob(i + "d1", n + "LFO 1 AMOUNT", "Amount", 60, -1, .4f, 127); knob(i + "w1", n + "LFO 1 DELAY", "Delay", 0, -1, .5f); choice(i + "s1", n + "LFO 1 SHAPE", "Shape", wShape, 10, 0); knob(i + "r2", n + "LFO 2 RATE", "LFO 2 Rate", 60, -1, .5f); knob(i + "d2", n + "LFO 2 AMOUNT", "Amount", 60, -1, .4f, 127); choice(i + "s2", n + "LFO 2 SHAPE", "Shape", wShape, 10, 0);
      open(n + "WAVE SEQUENCE"); choice(i + "q.n", n + "SEQUENCE STEPS", "Steps", wSteps, WsStepPlaces, 0, -1, .15f); choice(i + "q.w", n + "SEQUENCE WAVES", "Waves", wSeries, WsSeriesCount, 1); choice(i + "q.p", n + "SEQUENCE TUNING", "Tuning", wTunes, WsTuneCount, 0, -1, .1f); choice(i + "q.r", n + "SEQUENCE RHYTHM", "Rhythm", wRhythm, WsRhythms, 0); knob(i + "q.t", n + "SEQUENCE TIME", "Time", 40, cc(), .4f); knob(i + "q.x", n + "SEQUENCE CROSSFADE", "Crossfade", 30, cc(), .6f); knob(i + "q.d", n + "SEQUENCE DICE", "Dice", 1, -1, 1);
    }
    open("PATCH"); choice("waves", "WAVES", "Waves", wCount, 3, 0, -1, .1f); choice("mode", "KEY ASSIGN", "Keys", wMode, 3, 0, -1, .05f); both("tune", "TUNE", "Tune", 0, 50, -1, 0); knob("volume", "VOLUME", "Volume", 50, 118, 0, 100); both("cut", "CUTOFF, ALL WAVES", "All Cutoff", 0, 99, 119, .3f); both("times", "ENVELOPE TIMES, ALL WAVES", "All Times", 0, 99, 117, .15f);
    open("MIX ENVELOPE"); for (const char *a : {"x", "y"}) for (int k = 0; k < WsPoints; ++k) { const std::string p = std::to_string(k); const bool ac = *a == 'x'; both(std::string("m") + a + p, std::string(ac ? "MIX A-C POINT " : "MIX B-D POINT ") + p, ac ? "A - C" : "B - D", 0, 127, -1, .8f); }
    for (int k = 1; k <= 4; ++k) { const std::string p = std::to_string(k); knob("mt" + p, "MIX TIME " + p, "Time", 50, -1, .6f); }
    choice("m.loop", "MIX LOOP", "Loop", wLoop, 7, 0); choice("m.src", "MIX A-C SOURCE", "A-C Source", wSource, WsSources, 4, -1, .3f); both("m.amt", "MIX A-C AMOUNT", "Amount", 0, 127, -1, .4f); choice("m.src2", "MIX B-D SOURCE", "B-D Source", wSource, WsSources, 5, -1, .3f); both("m.amt2", "MIX B-D AMOUNT", "Amount", 0, 127, -1, .4f);
    open("VECTOR STICK"); knob("stick.x", "STICK A-C", "A - C", 64, 16, .1f, 127); knob("stick.y", "STICK B-D", "B - D", 64, 17, .1f, 127);
    open("EFFECTS"); choice("fx.place", "EFFECTS PLACEMENT", "Placement", wPlace, 2, 1, -1, .1f); choice("fx.c", "BUS C MIX", "Mix C", wMix, 12, 4, -1, .3f); choice("fx.d", "BUS D MIX", "Mix D", wMix, 12, 8, -1, .3f);
    static const char *const at[] = {"1", "2", "3", "4", "5"}; for (int u = 1; u <= 2; ++u) { const std::string p = "fx" + std::to_string(u), n = "EFFECT " + std::to_string(u); choice(p, n, u == 1 ? "Effect 1" : "Effect 2", wFx, WsEffects, u == 1 ? 22 : 1, -1, .3f); for (int d = 0; d < WsFxDials; ++d) knob(p + "." + at[d], n + " DIAL " + at[d], at[d], 500, -1, d ? .4f : .2f, 1000); }
  }
};
const Table &T() { static const Table t; return t; }
const VaultParam &P(int k) { return T().q[size_t(k)]; }
int place(const float *v, int k) { return vaultPlace(P(k), v[k]); }
uint32_t stir(uint32_t x) { x ^= x >> 16; x *= 0x7feb352du; x ^= x >> 15; x *= 0x846ca68bu; return x ^ x >> 16; }
int whole(int k, float v) { const auto &p = P(k); return p.steps ? vaultPlace(p, v) : int(std::lround(std::clamp(v, 0.f, 1.f) * p.notches)) - (p.unit == VuBipolar ? p.notches / 2 : 0); }
float from(int k, double x) { const auto &p = P(k); return p.steps ? vaultAt(p, std::clamp(int(x), 0, int(p.steps) - 1)) : std::clamp(float((x + (p.unit == VuBipolar ? p.notches / 2 : 0)) / p.notches), 0.f, 1.f); }
float dialFrom(const WsFx &f, int d, double x) { const auto &q = f.dial[d]; return q.param < 0 || q.most == q.least ? .5f : std::clamp(float((x - q.least) / double(q.most - q.least)), 0.f, 1.f); }
void fxAt(float *v, int u, int k) { const int at = u ? int(WcFx2) : int(WcFx1); v[at] = vaultAt(P(at), k); for (int d = 0; d < WsFxDials; ++d) v[at + 1 + d] = dialFrom(Fx[k], d, Fx[k].at[d]); }
#include "vault_wavestation_moves.inc"
#include "vault_wavestation_read.inc"
} // namespace
const WsSound &wavestationSound(int w) { return Sounds[std::clamp(w, 0, WsSounds - 1)]; }
const WsFx &wavestationFx(int k) { return Fx[std::clamp(k, 0, WsEffects - 1)]; }
int wavestationFxValue(const WsFx &f, int d, float v) { const auto &q = f.dial[d]; return q.least + int(std::lround(std::clamp(v, 0.f, 1.f) * float(q.most - q.least))); }
int wavestationWhole(int k, float v) { const int x = whole(k, v); return k >= WcX && k < WcT ? 127 + x : k == WcMixC || k == WcMixD ? x : x; }
int wavestationCount(const float *v) { return 1 << place(v, WcWaves); }
bool wavestationSounds(const float *v, int w) { const int n = wavestationCount(v); return (w == 0 || n == 4 || (n == 2 && w == 2)) && whole(wsWave(w, WwLevel), v[wsWave(w, WwLevel)]) > 0; }
int wavestationSequence(const float *v, int w, WsSeqStep *o, int &how) {
  auto x = [&](int k) { return whole(wsWave(w, k), v[wsWave(w, k)]); }; static const int count[] = {2, 3, 4, 6, 8, 10, 12, 16}; const int s = x(WwSteps), base = x(WwWave); how = 0; if (!s) { o[0] = {base, 0, 0, 99, 1, 0}; return 1; }
  const int n = count[(s - 1) % 8], series = x(WwSeries), tune = x(WwTunes), rhythm = x(WwRhythm), dice = x(WwDice); how = (s - 1) / 8;
  auto chance = [&](int i, int salt) { return float(stir(uint32_t(dice * 977 + i * 7919 + salt * 104729 + 17)) >> 8) / 16777216.f; }; auto of = [&](int first, int last, int i, int salt) { return first + std::min(last - first, int(chance(i, salt) * float(last - first + 1))); };
  const float tick = std::exp2(float(x(WwTime)) * (8.f / 99)), fade = float(x(WwFade)) / 99;   // 1 .. 256 of its ticks
  for (int i = 0; i < n; ++i) {
    int a = base; switch (series) {
      case 0: break; case 1: a = (base + i) % WsSounds; break; case 2: a = std::clamp(base + of(-3, 3, i, 1), 0, WsSounds - 1); break; case 3: a = 89 + (std::max(0, base - 89) + i * (1 + dice % 5)) % 30; break; case 4: a = of(89, 118, i, 2); break; case 5: a = i & 1 ? of(89, 118, i, 3) : base; break;
      case 6: a = of(6, 14, i, 4); break; case 7: { static const int q[] = {9, 10, 87, 88, 8, 6, 55, 9}; a = q[of(0, 7, i, 5)]; break; } case 8: a = of(32, 40, i, 6); break; case 9: a = of(41, 46, i, 7); break; case 10: a = of(47, 57, i, 8); break; case 11: a = of(19, 29, i, 9); break;
      case 12: { static const int q[4][4] = {{59, 60, 59, 64}, {65, 66, 72, 65}, {61, 62, 63, 80}, {67, 69, 70, 73}}; a = i % 4 == 0 ? q[0][of(0, 3, i, 10)] : i % 4 == 2 ? q[2][of(0, 3, i, 11)] : q[chance(i, 12) < .6f ? 1 : 3][of(0, 3, i, 13)]; break; } case 13: a = of(69, 87, i, 14); break; case 14: a = i & 1 ? of(89, 118, i, 15) : of(69, 87, i, 16); break; default: a = of(0, WsSounds - 1, i, 17); break;
    }
    static const int minor[] = {0, 3, 7, 10}, major[] = {0, 4, 7, 14}, sus[] = {0, 5, 7, 12}, penta[] = {0, 3, 5, 7, 10, 12}, partial[] = {0, 12, 19, 24, 7, 12, 19, 24}; int p = 0, fine = 0;
    switch (tune) {
      case 1: p = i & 1 ? 12 : 0; break; case 2: p = i & 1 ? 7 : 0; break; case 3: p = std::array<int, 4>{0, 12, 7, 12}[size_t(i & 3)]; break; case 4: p = std::array<int, 4>{0, 5, 10, 5}[size_t(i & 3)]; break; case 5: p = minor[i & 3]; break; case 6: p = major[i & 3]; break; case 7: p = sus[i & 3]; break; case 8: p = penta[i % 6]; break; case 9: p = i ? penta[of(0, 5, i, 20)] - (chance(i, 21) < .3f ? 12 : 0) : 0; break;
      case 10: p = penta[i % 5] + 12 * (i / 5) - (n > 10 ? 12 : 0); break; case 11: p = 12 - penta[i % 5] - 12 * (i / 5); break; case 12: p = i ? 12 * of(-1, 1, i, 22) : 0; break; case 13: p = 2 * (i % 7); break; case 14: p = partial[i & 7]; break; case 15: fine = of(-24, 24, i, 23); break; default: break;
    }
    float t = 1; int level = 99; switch (rhythm) {
      case 1: t = i & 1 ? .667f : 1.333f; break; case 2: t = i % 3 == 2 ? .667f : 1; level = i % 3 ? 80 : 99; break; case 3: t = i % 3 ? .5f : 1; break; case 4: level = i & 1 ? 99 : 35; break; case 5: t = 1.6f - 1.2f * float(i) / float(n - 1); break; case 6: t = .4f + 1.2f * float(i) / float(n - 1); break;
      case 7: level = i && chance(i, 30) < .4f ? 0 : 99; break; case 8: level = i % 4 == 0 ? 99 : 45 + of(0, 25, i, 31); break; case 9: t = std::array<float, 4>{.5f, 1, 1, 2}[size_t(of(0, 3, i, 32))]; level = 60 + of(0, 39, i, 33); break; case 10: level = 25 + 74 * i / (n - 1); break; case 11: level = 99 - 74 * i / (n - 1); break; default: break;
    }
    const int time = std::clamp(int(std::lround(tick * t)), 1, 499); o[i] = {a, std::clamp(p, -24, 24), fine, level, time, std::min(int(std::lround(float(time) * fade)), 499)};
  }
  return n;
}
const std::vector<std::string> &wavestationRecipeFaults() { return faults; }
const VaultPhrase &vaultWavestationPhrase(int r) { return PhraseTable[Recipes[std::clamp(r, 0, Count - 1)].phrase]; }
const VaultMachine &vaultWavestation() {
  static const VaultMachine m = [] {
    static std::vector<VaultRecipe> r; for (auto &q : Recipes) r.push_back({q.name, q.family, "", q.phrase}); const auto &t = T();
    VaultMachine k; k.name = "WAVESTATION"; k.maker = "KORG"; k.years = "1991"; k.voices = "32 VOICES"; k.param = t.q.data(); k.params = int(t.q.size()); k.section = t.section.data(); k.sections = int(t.section.size()); k.recipe = r.data(); k.recipes = Count; k.start = WwWave; k.read = read; k.moved = moved; k.text = text; k.sway = sway; k.scopes = scopes; k.cross = cross; k.idle = idle; k.fixed = fixed; k.place = wavestationPlace; k.row = wavestationRow; k.press = wavestationPress; k.modulate = modulate; k.rise = rise; k.reach = 10; return k;
  }();
  return m;
}
const VaultMore &vaultWavestationMore() { static const VaultMore m{vaultWavestation, vaultWavestationEngine, vaultWavestationPhrase, &vaultWavestationLook, wavestationThere, wavestationRecipeFaults}; return m; }
} // namespace amalthea
