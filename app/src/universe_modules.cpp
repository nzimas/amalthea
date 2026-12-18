// SPDX-License-Identifier: GPL-3.0-or-later
// UNIVERSE's modules (universe.hpp): what each is called, its knobs and jacks, the patch as data. The sound of each is
// universe_dsp.cpp's, its panel universe_ui.cpp's.
#include "universe.hpp"
#include "core.hpp"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
namespace amalthea {
namespace {
const char *const wOffOn[] = {"OFF", "ON"};
const char *const wTables[] = {"GLASS", "ORGAN", "REED", "VOICE", "METAL", "HOLLOW", "TEETH", "GHOST"};
const char *const wMaps[] = {"LOGISTIC", "HENON", "GINGER", "STANDARD", "IKEDA", "LATOO", "TENT", "CUSP"};
const char *const wAttract[] = {"LORENZ", "ROSSLER", "THOMAS", "HALVOR", "CHUA", "SPROTT"};
const char *const wMacro[] = {"VA FILTER", "PHASE DIST", "SIX OP 1", "SIX OP 2", "SIX OP 3", "TERRAIN", "STRINGS", "CHIP", "PAIR", "SHAPER", "2 OP FM", "GRAIN", "ADDITIVE", "WAVETABLE", "CHORD", "SPEECH", "CLOUD", "NOISE", "PARTICLE", "STRING", "MODAL", "KICK", "SNARE", "HIHAT"};
const char *const wRings[] = {"MODAL", "SYMPATHY", "STRING", "FM", "CHORDS", "REVERB"};
const char *const wDrive[] = {"TUBE", "DIODE", "FUZZ", "FOLD"};
const char *const wChords[] = {"OCTAVES", "FIFTHS", "MINOR", "MINOR 7", "MINOR 9", "SUS 4", "MAJOR", "MAJOR 7", "CLUSTER", "WHOLE", "SPECTRAL", "TRITONE"};
const char *const wMeld[] = {"CROSSFADE", "FOLD", "DIODE RING", "DIGITAL RING", "XOR", "COMPARE"};
const char *const wClouds[] = {"GRAINS", "STRETCH", "LOOP"};
const char *const wSwitch[] = {"IN ORDER", "PENDULUM", "AT RANDOM"};
const char *const wSets[] = {"OMIT", "REPEAT", "AVERAGE", "REFORM", "STRONGEST", "SCATTER", "REVERSE", "SWAP"};
const char *const wReform[] = {"SQUARE", "TRIANGLE", "CLICK", "SINE"};
const char *const wMetal[] = {"SHEET", "BELL", "PIPE", "PLATE", "CHAIN"};
const char *const wObject[] = {"DOOR", "GLASS", "BOWL", "SHEET", "ROPE", "FLOOR"};
const char *const wLaw[] = {"UNIFORM", "GAUSS", "CAUCHY", "ARCSINE"};
const char *const wLock[] = {"XOR", "EDGES", "STICKY"};
const char *const wRecall[] = {"LISTEN", "RESEMBLE", "DREAM"};
const char *const wKeep[] = {"REPLACE", "TRACES", "PILE"};
const char *const wRoom[] = {"NEEDLE", "CUBE", "WEDGE", "HEXAGON", "SHARD", "CORRIDOR", "PRISM", "STAR"};
const char *const wField[] = {"AIR", "RAIN", "SAND", "SPINS", "LIFE", "SPIRALS"};
const char *const wForm[] = {"ARCH", "RISE AND CUT", "EROSION", "THREE WAVES", "TWO BLOCKS", "DRAWN"};
const char *const wAfter[] = {"ANOTHER", "AGAIN", "STOP"};
const char *const wQuant[] = {"KEY", "FIFTHS", "OCTAVES", "CHROMATIC", "PENTA"};

UniParam pitch(const char *n, float def) { return {n, -5, 5, def, UuPitch, UlLinear, nullptr}; }
UniParam semis(const char *n, float lo, float hi, float def) { return {n, lo, hi, def, UuSemis, UlLinear, nullptr}; }
UniParam pct(const char *n, float def) { return {n, 0, 1, def, UuPercent, UlLinear, nullptr}; }
UniParam bi(const char *n, float def) { return {n, -1, 1, def, UuBipolar, UlLinear, nullptr}; }
UniParam hz(const char *n, float lo, float hi, float def) { return {n, lo, hi, def, UuHz, UlExp, nullptr}; }
UniParam sec(const char *n, float lo, float hi, float def) { return {n, lo, hi, def, UuSec, UlExp, nullptr}; }
UniParam count(const char *n, int lo, int hi, int def) { return {n, float(lo), float(hi), float(def), UuCount, UlStep, nullptr}; }
UniParam ratio(const char *n, float lo, float hi, float def) { return {n, lo, hi, def, UuRatio, UlExp, nullptr}; }
template <int N> UniParam words(const char *n, const char *const (&w)[N], int def = 0) { return {n, 0, float(N - 1), float(def), UuWords, UlStep, w}; }
UniJack a(const char *n) { return {n, JtAudio}; }
UniJack c(const char *n) { return {n, JtCv}; }
UniJack v(const char *n) { return {n, JtPitch}; }
UniJack g(const char *n) { return {n, JtGate}; }

struct Table {
  std::array<UniKindDef, UniKinds> k{};
  void add(int kind, const char *name, const char *after, int role, int look, uint32_t colour, std::initializer_list<UniParam> p, std::initializer_list<UniJack> in, std::initializer_list<UniJack> out) {
    auto &d = k[size_t(kind)];
    d.name = name; d.after = after; d.role = uint8_t(role); d.look = uint8_t(look); d.colour = colour;
    for (auto &x : p) d.p[size_t(d.params++)] = x;
    for (auto &x : in) d.in[size_t(d.ins++)] = x;
    for (auto &x : out) d.out[size_t(d.outs++)] = x;
  }
  Table() {
    k[0].name = "EMPTY";
    // look: 0 plain, 1 silver knobs, 2 big soft knobs, 3 laboratory (bakelite, engraved scales), 4 small-press (coloured caps)
    add(UkVco, "VCO", "Fundamental VCO, Bogaudio VCO, Befaco EvenVCO", UrSource, 0, 0xff8a5c, {pitch("PITCH", 0), semis("FINE", -1, 1, 0), pct("SHAPE", .6f), pct("WIDTH", .5f), pct("FM", 0), pct("SUB", 0)}, {v("V/OCT"), a("FM"), a("SYNC")}, {a("OUT"), a("SUB")});
    add(UkWave, "WAVETABLE", "Fundamental WTVCO, Bidoo, NYSTHI wavetables", UrSource, 1, 0x58c7d8, {pitch("PITCH", 0), semis("FINE", -1, 1, 0), words("TABLE", wTables), pct("SCAN", .3f), pct("WARP", 0), pct("FM", 0)}, {v("V/OCT"), a("FM")}, {a("OUT")});
    add(UkComplex, "COMPLEX", "Buchla 259 kind: Instruo, Befaco, Lindenberg", UrSource, 3, 0xd8b04a, {pitch("PITCH", 0), ratio("RATIO", .125f, 12, 1.5f), pct("INDEX", .3f), pct("FOLD", .2f), pct("SYMMETRY", .2f), pct("RING", 0)}, {v("V/OCT"), a("FM")}, {a("FINAL"), a("MOD")});
    add(UkOperator, "OPERATOR", "Bogaudio FM-OP", UrSource, 4, 0xe0567a, {pitch("PITCH", 0), ratio("RATIO", .125f, 16, 1), pct("DEPTH", .3f), pct("FEEDBACK", .1f), sec("ATTACK", .002f, 8, .01f), sec("DECAY", .02f, 20, 1.2f), pct("LEVEL", .8f)}, {v("V/OCT"), a("FM"), g("GATE")}, {a("OUT")});
    add(UkHarmon, "HARMONICS", "Bogaudio ADDITATOR", UrSource, 1, 0x9bd35a, {pitch("PITCH", -1), count("PARTIALS", 1, 32, 16), pct("STRETCH", .3f), pct("CENTRE", .2f), pct("WIDTH", .4f), bi("ODD/EVEN", 0), pct("DRIFT", .3f), pct("SPREAD", .6f)}, {v("V/OCT")}, {a("LEFT"), a("RIGHT")});
    add(UkSwarm, "SWARM", "Surge and Vult unison oscillators", UrSource, 2, 0xb48cff, {pitch("PITCH", -2), pct("DETUNE", .25f), count("VOICES", 1, 9, 7), pct("SHAPE", .5f), pct("WANDER", .4f), pct("SPREAD", .8f)}, {v("V/OCT")}, {a("LEFT"), a("RIGHT")});
    add(UkNoise, "NOISE", "Fundamental NOISE, Bogaudio NOISE", UrSource, 0, 0xc8c8c8, {pct("LEVEL", .8f), pct("GRIT", 0), hz("DRIFT", .02f, 20, .3f)}, {}, {a("WHITE"), a("PINK"), a("RED"), c("DRIFT")});
    add(UkDust, "DUST", "Hetrick DUST, SuperCollider's", UrSource, 4, 0xe8c070, {hz("DENSITY", .05f, 3000, 4), pct("SPREAD", .7f), hz("TUNE", 60, 9000, 1800), pct("RING", .3f), pct("CHANGE", .4f)}, {}, {a("PING"), a("DUST"), g("TRIG")});
    add(UkCrackle, "CRACKLE", "Hetrick CRACKLE", UrSource, 4, 0xd08a4a, {pct("CHAOS", .6f), hz("RATE", 40, 22000, 9000), hz("TONE", 100, 14000, 6000), pct("SURFACE", .3f)}, {}, {a("OUT")});
    add(UkRungler, "RUNGLER", "Benjolin: Rob Hordijk's, as Vult and Hetrick", UrSource, 3, 0xff5f46, {hz("RATE A", .1f, 4000, 70), hz("RATE B", .1f, 4000, 11), pct("CHAOS A", .4f), pct("CHAOS B", .3f), pct("LOOP", .2f), hz("FILTER", 40, 9000, 900), pct("PEAK", .6f)}, {a("FM A"), a("FM B")}, {a("FILTER"), a("XOR"), a("TRI"), c("RUNGLER")});
    add(UkChaos, "CHAOS MAP", "Hetrick CHAOS, GINGERBREAD", UrSource, 4, 0x6ee06e, {words("MAP", wMaps), hz("RATE", 1, 22000, 3000), pct("A", .7f), pct("B", .4f), pct("SMOOTH", .6f), hz("TONE", 100, 16000, 8000)}, {g("RESET")}, {a("X"), a("Y")});
    add(UkAttract, "ATTRACTOR", "Hetrick, Frozen Wasteland: strange attractors", UrSource, 3, 0x46c8b0, {words("SYSTEM", wAttract), hz("SPEED", .01f, 600, .2f), pct("SHAPE", .5f), pct("COUPLING", .5f)}, {a("PUSH")}, {a("X"), a("Y"), a("Z")});
    add(UkMacro, "MACRO", "Audible MACRO OSCILLATOR 2", UrSource, 2, 0xf0e6d0, {pitch("PITCH", 0), words("MODEL", wMacro, 8), pct("HARMONICS", .5f), pct("TIMBRE", .5f), pct("MORPH", .5f), pct("DECAY", .6f), pct("COLOUR", .4f)}, {v("V/OCT"), g("TRIG"), c("LEVEL")}, {a("OUT"), a("AUX")});
    add(UkRings, "RESONATOR", "Audible RESONATOR", UrSource, 2, 0xe8c890, {pitch("PITCH", 0), words("MODEL", wRings), pct("STRUCTURE", .3f), pct("BRIGHT", .4f), pct("DAMPING", .8f), pct("POSITION", .3f)}, {a("IN"), v("V/OCT"), g("STRUM")}, {a("ODD"), a("EVEN")});
    add(UkBody, "BODY", "Audible MODAL SYNTHESIZER", UrSource, 1, 0xd0a880, {pitch("PITCH", -1), pct("BOW", .3f), pct("BLOW", .2f), pct("STRIKE", .6f), pct("GEOMETRY", .4f), pct("BRIGHT", .5f), pct("DAMPING", .75f), pct("SPACE", .5f)}, {v("V/OCT"), g("GATE"), a("IN")}, {a("LEFT"), a("RIGHT")});
    add(UkString, "STRING", "Karplus-Strong voices", UrSource, 0, 0xc09060, {pitch("PITCH", -1), pct("DECAY", .8f), pct("BRIGHT", .5f), pct("STIFF", .2f), pct("BOW", 0), pct("PLUCK", .3f)}, {v("V/OCT"), g("TRIG"), a("IN")}, {a("OUT")});
    add(UkChoir, "CHOIR", "Formant voices, NYSTHI and others", UrSource, 2, 0xa8b8ff, {pitch("PITCH", -1), pct("VOWEL", .3f), count("VOICES", 1, 6, 4), pct("BREATH", .25f), pct("VIBRATO", .3f), pct("SIZE", .5f), pct("SPREAD", .7f)}, {v("V/OCT"), c("VOWEL")}, {a("LEFT"), a("RIGHT")});
    add(UkNoInput, "NO INPUT", "A mixing desk fed into itself", UrSource, 3, 0xff4040, {pct("GAIN", .6f), pct("LOW", .5f), pct("MID", .5f), pct("HIGH", .3f), pct("CROSS", .4f), sec("DELAY", .0003f, .3f, .004f), pct("UNREST", .3f)}, {a("IN")}, {a("LEFT"), a("RIGHT")});
    add(UkRadio, "SHORTWAVE", "Stockhausen's receivers; NYSTHI", UrSource, 3, 0xb0d080, {pct("TUNING", .3f), pct("DRIFT", .3f), pct("STATIC", .4f), pct("FADING", .4f), pct("WHISTLE", .4f), pct("VOICES", .5f), pct("CODE", .4f)}, {}, {a("OUT")});
    add(UkTape, "TAPE", "Sample players: VOXGLITCH, NYSTHI", UrSource, 3, 0xe0d0b0, {{"SPEED", -2, 2, 1, UuRatio, UlLinear, nullptr}, pct("START", .1f), pct("LENGTH", .5f), pct("SPLICE", .2f), pct("WOW", .2f), pct("LEVEL", .8f)}, {v("V/OCT"), g("TRIG")}, {a("LEFT"), a("RIGHT"), g("END")});
    add(UkGrains, "GRAIN CLOUD", "Granular samplers: VOXGLITCH GRAIN ENGINE", UrSource, 1, 0x70d0ff, {pct("POSITION", .3f), sec("SIZE", .01f, 1.5f, .12f), hz("DENSITY", .5f, 80, 14), semis("PITCH", -24, 24, 0), pct("SCATTER", .3f), pct("TRAVEL", .2f), pct("REVERSE", .2f), pct("SPREAD", .7f)}, {v("V/OCT"), g("TRIG")}, {a("LEFT"), a("RIGHT")});
    add(UkPulses, "IMPULSES", "Stockhausen's impulse generators, KONTAKTE", UrSource, 3, 0xffd24a, {hz("RATE", .15f, 2400, 6), pct("JITTER", .15f), hz("TUNE", 30, 8000, 420), pct("RING", .7f), pct("TWIN", .4f), pct("WIDTH", .1f)}, {v("V/OCT"), g("HIT")}, {a("OUT"), a("PULSE"), g("TRIG")});

    add(UkLadder, "LADDER VCF", "Fundamental VCF, Bogaudio VCF", UrColour, 0, 0xffa03c, {hz("CUTOFF", 20, 16000, 800), pct("RESONANCE", .3f), pct("DRIVE", .3f)}, {a("IN"), v("V/OCT")}, {a("LOW"), a("BAND")});
    add(UkMulti, "MULTIMODE", "Audible RIPPLES, Befaco, Vult filters", UrColour, 1, 0x5cc8a0, {hz("CUTOFF", 20, 16000, 900), pct("RESONANCE", .3f), bi("SPREAD", 0)}, {a("IN"), v("V/OCT")}, {a("LOW"), a("BAND"), a("HIGH"), a("NOTCH")});
    add(UkBank, "FILTER BANK", "Moog 914 and Serge kind: Bogaudio EQS", UrColour, 3, 0xc8a860, {pct("80", .5f), pct("160", .5f), pct("320", .5f), pct("640", .5f), pct("1.2K", .5f), pct("2.5K", .5f), pct("5K", .5f), pct("10K", .5f)}, {a("IN")}, {a("ALL"), a("ODD"), a("EVEN")});
    add(UkVowel, "VOWEL", "Formant filters: Vult, NYSTHI", UrColour, 4, 0xe08ad0, {pct("VOWEL", .3f), pct("SIZE", .5f), pct("SHARP", .5f), pct("MIX", 1)}, {a("IN")}, {a("OUT")});
    add(UkLpg, "LOW PASS GATE", "Buchla 292: Bogaudio LPG, Audible STREAMS", UrColour, 3, 0xd87848, {pct("OPEN", 0), pct("DEPTH", .9f), sec("FALL", .01f, 4, .25f), pct("COLOUR", .6f)}, {a("IN"), c("CONTROL"), g("PING")}, {a("OUT")});
    add(UkFolder, "FOLDER", "Befaco, Autodafe, Serge wavefolders", UrColour, 4, 0xf0704a, {pct("FOLDS", .3f), bi("SYMMETRY", 0), pct("SMOOTH", .4f), pct("LEVEL", .8f)}, {a("IN")}, {a("OUT")});
    add(UkRing, "RING MOD", "Studio ring modulators: Bogaudio RINGMOD", UrColour, 3, 0xff6060, {hz("CARRIER", .5f, 6000, 220), pct("DIODES", .3f), pct("MIX", 1)}, {a("IN"), a("CARRIER")}, {a("OUT"), a("SINE")});
    add(UkMeld, "MELD", "Audible META MODULATOR", UrColour, 2, 0x80d8e8, {words("ALGORITHM", wMeld, 2), pct("TIMBRE", .5f), pct("DRIVE A", .5f), pct("DRIVE B", .5f)}, {a("A"), a("B")}, {a("OUT")});
    add(UkShifter, "FREQ SHIFTER", "Bode's: Bogaudio, Kilohearts kind", UrColour, 3, 0x88a0ff, {bi("SHIFT", .1f), pct("FEEDBACK", .2f), pct("MIX", 1)}, {a("IN")}, {a("UP"), a("DOWN")});
    add(UkCrush, "CRUSHER", "Hetrick, Bogaudio LLFO kind", UrColour, 4, 0xb0ff60, {hz("RATE", 200, 44100, 9000), {"BITS", 1, 16, 9, UuPlain, UlLinear, nullptr}, pct("MIX", 1)}, {a("IN")}, {a("OUT")});
    add(UkComb, "COMB", "Comb filters and flangers", UrColour, 1, 0x60a8d8, {pitch("PITCH", -1), bi("FEEDBACK", .7f), pct("DAMP", .3f), pct("MIX", .6f)}, {a("IN"), v("V/OCT")}, {a("OUT")});
    add(UkPhaser, "PHASER", "Phase shifters", UrColour, 0, 0xc070ff, {hz("RATE", .01f, 8, .15f), pct("DEPTH", .7f), pct("CENTRE", .4f), pct("FEEDBACK", .5f), pct("MIX", .5f)}, {a("IN")}, {a("LEFT"), a("RIGHT")});
    add(UkChorus, "ENSEMBLE", "Bucket brigade choruses", UrColour, 2, 0x70e0c0, {hz("RATE", .02f, 8, .4f), pct("DEPTH", .5f), pct("MIX", .5f)}, {a("IN"), a("RIGHT")}, {a("LEFT"), a("RIGHT")});
    add(UkDrive, "DRIVE", "Saturators and fuzzes", UrColour, 4, 0xff5030, {words("KIND", wDrive), pct("DRIVE", .4f), bi("BIAS", 0), hz("TONE", 200, 16000, 6000), pct("LEVEL", .7f)}, {a("IN")}, {a("OUT")});
    add(UkChord, "SYMPATHY", "Tuned resonators: Befaco, Strum and Corrupt kind", UrColour, 1, 0xe8b880, {pitch("PITCH", -1), words("CHORD", wChords, 1), pct("DECAY", .7f), pct("BRIGHT", .4f), pct("MIX", .8f)}, {a("IN"), v("V/OCT")}, {a("LEFT"), a("RIGHT")});
    add(UkVocoder, "VOCODER", "Bark and band vocoders", UrColour, 3, 0xa0e890, {pct("SHIFT", .5f), pct("SHARP", .5f), sec("SMEAR", .005f, 3, .04f), pct("LEVEL", .7f)}, {a("VOICE"), a("CARRIER")}, {a("OUT")});

    add(UkEcho, "TAPE ECHO", "Fundamental DELAY, Chronoblob, NYSTHI", UrSpace, 3, 0xd8c060, {sec("TIME", .01f, 4, .45f), pct("FEEDBACK", .5f), pct("AGE", .4f), pct("WOW", .25f), pct("CROSS", .5f), pct("MIX", .4f)}, {a("LEFT"), a("RIGHT"), g("CLOCK")}, {a("LEFT"), a("RIGHT")});
    add(UkPlate, "PLATE", "Valley PLATEAU (Dattorro's tank)", UrSpace, 1, 0x90b0d8, {pct("DECAY", .7f), pct("SIZE", .6f), pct("DAMP", .4f), sec("PRE", .001f, .5f, .02f), pct("MOTION", .3f), pct("LOW CUT", .1f), pct("MIX", .45f), pct("BEND", 0)}, {a("LEFT"), a("RIGHT")}, {a("LEFT"), a("RIGHT")});
    add(UkSpring, "SPRING", "Befaco SPRING REVERB", UrSpace, 4, 0x80c890, {pct("DECAY", .6f), pct("TENSION", .5f), pct("SPLASH", .4f), pct("MIX", .4f)}, {a("IN")}, {a("LEFT"), a("RIGHT")});
    add(UkClouds, "TEXTURE", "Audible TEXTURE SYNTHESIZER", UrSpace, 2, 0xc8e0f0, {words("MODE", wClouds), pct("POSITION", .3f), pct("SIZE", .6f), pct("DENSITY", .7f), pct("TEXTURE", .5f), semis("PITCH", -24, 24, 0), pct("FEEDBACK", .2f), pct("MIX", .6f)}, {a("LEFT"), a("RIGHT"), g("FREEZE"), g("TRIG")}, {a("LEFT"), a("RIGHT")});
    add(UkLoop, "LONG LOOP", "Two tape machines, one tape", UrSpace, 3, 0xc07850, {sec("LENGTH", 1, 30, 9), pct("SUSTAIN", .8f), pct("AGE", .3f), pct("HALF TIME", 0), pct("MIX", .5f)}, {a("IN"), g("RECORD")}, {a("LEFT"), a("RIGHT")});
    add(UkReverse, "REVERSER", "Backwards delays", UrSpace, 3, 0xb090e0, {sec("LENGTH", .08f, 6, 1.2f), pct("FEEDBACK", .3f), pct("MIX", .6f)}, {a("IN")}, {a("OUT")});
    add(UkPitch, "PITCH SHIFTER", "Harmonizers", UrSpace, 1, 0x60d0d0, {semis("SHIFT", -24, 24, 12), sec("WINDOW", .02f, .4f, .09f), pct("FEEDBACK", .2f), pct("MIX", .5f)}, {a("IN")}, {a("OUT")});

    add(UkLfo, "LFO", "Fundamental LFO, Bogaudio LFO", UrMod, 0, 0x58d0ff, {hz("RATE", .003f, 60, .15f), pct("SHAPE", 0), pct("WIDTH", .5f), bi("OFFSET", 0)}, {g("RESET")}, {c("OUT"), c("INVERSE"), g("SQUARE")});
    add(UkPhases, "PHASES", "Bogaudio 8FO", UrMod, 1, 0x58a0ff, {hz("RATE", .002f, 10, .04f), pct("APART", .25f), pct("DRIFT", .3f), pct("DEPTH", 1)}, {}, {c("1"), c("2"), c("3"), c("4")});
    add(UkEnv, "ADSR", "Fundamental ADSR, Bogaudio", UrMod, 0, 0xffe060, {sec("ATTACK", .001f, 12, .02f), sec("DECAY", .005f, 12, .3f), pct("SUSTAIN", .5f), sec("RELEASE", .005f, 20, .8f)}, {g("GATE")}, {c("OUT"), c("INVERSE")});
    add(UkFunction, "FUNCTION", "Befaco RAMPAGE, Make Noise MATHS kind", UrMod, 3, 0xe0a040, {sec("RISE", .001f, 60, .4f), sec("FALL", .001f, 90, 1.5f), bi("CURVE", -.3f), words("CYCLE", wOffOn)}, {g("TRIG")}, {c("OUT"), g("RISING"), g("END")});
    add(UkRandom, "RANDOM", "Fundamental RANDOM, Bogaudio", UrMod, 1, 0x80ffb0, {hz("RATE", .01f, 60, .6f), pct("SMOOTH", .5f), pct("RANGE", .8f), pct("CHANCE", .5f)}, {g("TRIG")}, {c("STEPPED"), c("SMOOTH"), g("GATE")});
    add(UkWalk, "WALK", "Bogaudio WALK", UrMod, 4, 0x80e0a0, {hz("SPEED", .005f, 20, .1f), pct("RANGE", .8f), pct("INERTIA", .5f)}, {}, {c("X"), c("Y")});
    add(UkHold, "SAMPLE HOLD", "Bogaudio S&H", UrMod, 0, 0xa0c0ff, {sec("GLIDE", .0005f, 10, .002f), pct("RANGE", .8f)}, {a("IN"), g("TRIG")}, {c("OUT")});
    add(UkSlew, "SLEW", "Befaco SLEW LIMITER, Bogaudio", UrMod, 4, 0x90b0ff, {sec("UP", .001f, 30, .3f), sec("DOWN", .001f, 30, .6f)}, {a("IN")}, {c("OUT")});
    add(UkFollow, "FOLLOWER", "Bogaudio FOLLOW", UrMod, 1, 0x70c0a0, {sec("ATTACK", .001f, 2, .01f), sec("RELEASE", .005f, 8, .3f), pct("GAIN", .6f), pct("THRESHOLD", .4f)}, {a("IN")}, {c("OUT"), g("GATE")});
    add(UkBounce, "BOUNCING BALL", "NYSTHI and Hetrick kind", UrMod, 4, 0xffb0d0, {sec("HEIGHT", .05f, 3, .7f), pct("SPRING", .8f), sec("AGAIN", .3f, 60, 6)}, {g("DROP")}, {g("HIT"), c("FORCE"), c("HEIGHT")});
    add(UkConduct, "CONDUCTOR", "Slow form: scenes and what leads to them", UrMod, 2, 0xffffff, {sec("SCENE", 2, 180, 24), pct("GLIDE", .4f), pct("CONTRAST", .7f), pct("MEMORY", .3f)}, {}, {c("A"), c("B"), c("C"), g("NEW")});

    add(UkClock, "CLOCK", "Impromptu CLOCKED", UrSeq, 1, 0xff7070, {{"TEMPO", 10, 300, 60, UuBpm, UlExp, nullptr}, pct("DRIFT", 0), pct("SKIP", 0), pct("SWING", 0)}, {g("RESET")}, {g("BEAT"), g("x2"), g("x4"), g("/4")});
    add(UkDivide, "DIVIDER", "Bogaudio, Befaco dividers", UrSeq, 0, 0xff9090, {count("A", 2, 32, 2), count("B", 2, 32, 3), count("C", 2, 32, 5), count("D", 2, 64, 8)}, {g("CLOCK"), g("RESET")}, {g("A"), g("B"), g("C"), g("D")});
    add(UkEuclid, "EUCLID", "Euclidean patterns: Bogaudio, SuperCell", UrSeq, 1, 0xffb060, {count("STEPS", 2, 32, 16), count("HITS", 1, 32, 5), count("TURN", 0, 31, 0), pct("CHANCE", 1)}, {g("CLOCK"), g("RESET")}, {g("HIT"), g("REST"), g("ACCENT")});
    add(UkTuring, "TURING", "Music Thing TURING MACHINE, Stellare", UrSeq, 4, 0xf0f060, {pct("CHANGE", .15f), count("LENGTH", 2, 32, 8), pct("RANGE", .5f)}, {g("CLOCK")}, {v("CV"), g("GATE"), c("NOISE")});
    add(UkMarbles, "MARBLES", "Audible RANDOM SAMPLER", UrSeq, 2, 0xe0e8a0, {pct("BIAS", .5f), pct("JITTER", .1f), pct("DEJA VU", .4f), count("LENGTH", 1, 16, 8), pct("SPREAD", .5f), pct("STEPS", .3f), pct("CENTRE", .5f)}, {g("CLOCK")}, {g("T1"), g("T2"), c("X1"), c("X2")});
    add(UkSeq, "SEQUENCER", "Fundamental SEQ 3, Bogaudio ADDR-SEQ", UrSeq, 0, 0xffd060, {bi("1", 0), bi("2", .1f), bi("3", -.2f), bi("4", .3f), bi("5", 0), bi("6", .2f), bi("7", -.1f), bi("8", .5f)}, {g("CLOCK"), g("RESET"), c("LENGTH")}, {c("CV"), g("GATE"), g("END")});
    add(UkSwitch, "SWITCH", "Sequential switches: Fundamental, Bogaudio", UrSeq, 0, 0xd0a0ff, {words("ORDER", wSwitch), count("STEPS", 2, 4, 4), sec("GLIDE", .001f, 5, .003f)}, {a("A"), a("B"), a("C"), a("D"), g("CLOCK")}, {a("OUT")});
    add(UkLogic, "LOGIC", "Fundamental LOGIC, Hetrick BOOLEAN", UrSeq, 4, 0xff80c0, {pct("LEVEL A", .5f), pct("LEVEL B", .5f)}, {a("A"), a("B")}, {g("AND"), g("OR"), g("XOR"), g("NOT A")});
    add(UkQuant, "QUANTIZER", "Fundamental QUANTIZER, ML, Bogaudio", UrSeq, 1, 0xb8f080, {words("SCALE", wQuant), {"RANGE", 0, 4, 1.5f, UuPlain, UlLinear, nullptr}, {"OCTAVE", -3, 3, 0, UuCount, UlStep, nullptr}, sec("GLIDE", .0005f, 5, .001f)}, {c("IN"), g("TRIG")}, {v("V/OCT"), g("CHANGE")});
    add(UkBurst, "BURST", "Befaco BURST GENERATOR", UrSeq, 4, 0xffa080, {count("HITS", 1, 32, 6), sec("TIME", .008f, 1.5f, .09f), bi("ACCELERATE", .2f), pct("CHANCE", 1)}, {g("TRIG")}, {g("OUT"), c("FORCE"), g("END")});
    add(UkCoin, "COIN TOSS", "Audible BERNOULLI GATE", UrSeq, 2, 0xf0c0a0, {pct("HEADS", .5f)}, {g("TRIG")}, {g("HEADS"), g("TAILS")});

    add(UkMixer, "MIXER", "Fundamental VCA MIX, Bogaudio MIX4", UrMix, 0, 0xd0d0d0, {pct("A", .7f), pct("B", .7f), pct("C", .7f), pct("D", .7f), pct("MASTER", .7f), pct("DRIVE", 0)}, {a("A"), a("B"), a("C"), a("D")}, {a("OUT")});
    add(UkStereo, "STAGE", "Stereo mixers: Bogaudio MIX8, MixMaster", UrMix, 1, 0xe0e0e0, {pct("A", .7f), pct("B", .7f), pct("C", .7f), pct("D", .7f), pct("WIDTH", .6f), pct("MASTER", .7f), pct("MOTION", .1f)}, {a("A"), a("B"), a("C"), a("D"), a("LEFT"), a("RIGHT")}, {a("LEFT"), a("RIGHT")});
    add(UkVca, "VCA", "Fundamental VCA-1, Bogaudio VCA", UrMix, 0, 0xf0a0a0, {pct("OPEN", 0), pct("DEPTH", 1), pct("CURVE", .5f)}, {a("A"), c("CV A"), a("B"), c("CV B")}, {a("A"), a("B")});
    add(UkPan, "PANNER", "Autopanners, spatializers", UrMix, 2, 0xa0f0e0, {bi("PLACE", 0), hz("ORBIT", .005f, 12, .05f), pct("DEPTH", .5f), pct("DISTANCE", .2f)}, {a("IN"), c("PLACE")}, {a("LEFT"), a("RIGHT")});
    add(UkMatrix, "MATRIX", "Bogaudio MATRIX", UrMix, 3, 0xd8d090, {bi("A-X", .7f), bi("B-X", 0), bi("C-X", .4f), bi("D-X", 0), bi("A-Y", 0), bi("B-Y", .7f), bi("C-Y", 0), bi("D-Y", .4f)}, {a("A"), a("B"), a("C"), a("D")}, {a("X"), a("Y")});
    add(UkFade, "CROSSFADE", "Bogaudio XFADE", UrMix, 2, 0xc0c0ff, {pct("FADE", .5f), pct("CURVE", .5f)}, {a("A"), a("B"), c("FADE")}, {a("OUT")});
    add(UkOffset, "SCALE OFFSET", "Bogaudio OFFSET, ATTENUVERTERS", UrMix, 4, 0xb0b0b0, {bi("SCALE", .5f), bi("OFFSET", 0)}, {a("IN")}, {a("OUT"), a("INVERSE")});
    add(UkScope, "SCOPE", "Fundamental SCOPE", UrMix, 3, 0x60ff90, {sec("TIME", .003f, 3, .03f), pct("GAIN", .5f)}, {a("IN")}, {a("THRU")});
    add(UkOut, "OUTPUT", "Audio interface", UrOut, 1, 0xffffff, {pct("LEVEL", .8f), pct("LOW CUT", .15f), pct("WIDTH", .5f)}, {a("LEFT"), a("RIGHT"), a("1"), a("2"), a("3"), a("4"), a("5"), a("6"), a("7"), a("8")}, {});

    add(UkWavesets, "WAVESETS", "Trevor Wishart's waveset distortion (CDP)", UrColour, 3, 0xe8b04c, {words("KIND", wSets), count("GROUP", 1, 64, 6), pct("AMOUNT", .5f), pct("CHANCE", .6f), words("SHAPE", wReform), pct("SMOOTH", .4f), pct("MIX", 1)}, {a("IN"), a("OTHER")}, {a("OUT"), g("CYCLE")});
    add(UkDuffing, "DUFFING", "Tom Mudd's Gutter Synthesis; forsitan GUTTUR", UrSource, 4, 0xc8d0d8, {pct("DRIVE", .5f), pitch("PITCH", -2), pct("DAMPING", .35f), words("BODY", wMetal), pct("RESONANCE", .6f), pct("SCATTER", .3f), pct("FEEDBACK", .55f), pct("SMOOTH", .35f)}, {a("FORCE"), v("V/OCT"), g("KICK")}, {a("OUT"), a("RAW")});
    add(UkFriction, "FRICTION", "Leviathan VESSEL, CV funk GLASS; a door in SuperCollider", UrSource, 3, 0xb88a5c, {pct("PRESSURE", .5f), pct("SPEED", .4f), pct("ROUGH", .4f), pct("WETNESS", .3f), words("OBJECT", wObject), pct("SIZE", .5f), pct("RING", .4f), pct("GESTURE", .5f)}, {c("PRESSURE"), v("V/OCT"), a("IN")}, {a("OUT"), g("SLIP")});
    add(UkBreak, "BREAKPOINTS", "Xenakis's GENDYN: Coalescent, SpaceKidLabs, docB", UrSource, 1, 0xf07c64, {pitch("PITCH", -1), count("POINTS", 3, 48, 12), pct("HEIGHTS", .3f), pct("TIMES", .25f), pct("RANGE", .4f), pct("PERSIST", .6f), words("LAW", wLaw), pct("HOLD", .3f)}, {v("V/OCT"), g("FREEZE")}, {a("OUT"), c("WALK"), g("CYCLE")});
    add(UkThroat, "THROAT", "Spunoza PHONA, PINK TROMBONE", UrSource, 2, 0xe89090, {pitch("PITCH", -1.5f), pct("EFFORT", .6f), pct("TENSION", .5f), pct("TONGUE", .5f), pct("MOUTH", .2f), pct("SIZE", .5f), pct("NASAL", .2f), pct("UNREST", .5f)}, {a("IN"), v("V/OCT"), c("BREATH")}, {a("OUT"), a("FOLDS")});
    add(UkSeparate, "SEPARATOR", "Xiehuo SPECTRAL DISSECTOR", UrColour, 1, 0x8cc8f0, {pct("TONES", .7f), pct("ATTACKS", .7f), pct("BREATH", .7f), pct("FOCUS", .5f), pct("SMEAR", .1f), bi("TILT", 0)}, {a("IN"), g("FREEZE")}, {a("ALL"), a("TONES"), a("ATTACKS"), a("BREATH")});
    add(UkTransmit, "TRANSMISSION", "forsitan AETHER, after Schlappi's Interstellar Radio", UrColour, 4, 0x78e0a0, {hz("CARRIER", 300, 16000, 4000), bi("SPLIT", 0), pct("GRIP", .5f), words("COMPARE", wLock), hz("TONE", 300, 14000, 5000), pct("DRIFT", .3f), pct("HISS", .2f), pct("MIX", .9f)}, {a("IN"), c("SPLIT")}, {a("OUT"), a("ERROR"), g("LOST")});
    add(UkSpiral, "SPIRAL", "forsitan SPIRA", UrSpace, 2, 0xa48cf0, {sec("SIZE", .01f, 4, .6f), ratio("TURN", .5f, 2, .86f), pct("TAPE", .3f), pct("FADE", .2f), pct("TONE", .8f), hz("BIRTHS", .02f, 4, .2f), pct("JITTER", .15f), pct("MIX", .6f)}, {a("IN"), g("BIRTH"), g("HOLD")}, {a("LEFT"), a("RIGHT"), g("TURN")});
    add(UkMemory, "MEMORY", "forsitan VESTIGIA", UrSpace, 3, 0xd0b8e8, {words("RECALL", wRecall, 1), words("KEEPING", wKeep, 1), hz("OFTEN", .02f, 4, .2f), sec("LENGTH", .1f, 10, 2), pct("AGE", .4f), pct("REVERSE", .15f), pct("SPREAD", .7f), pct("MIX", .6f)}, {a("IN"), g("ASK"), g("HOLD")}, {a("LEFT"), a("RIGHT"), g("RECALLED")});
    add(UkChamber, "CHAMBER", "SignalFunctionSet CRYSTAL", UrSpace, 1, 0x70d8f0, {words("SHAPE", wRoom), {"SIZE", 2, 80, 14, UuPlain, UlExp, nullptr}, pct("STRETCH", 0), pct("PLACE", .3f), hz("ORBIT", .003f, 2, .04f), pct("WALLS", .6f), pct("AGAIN", .3f), pct("MIX", .6f)}, {a("IN"), c("MOVE")}, {a("LEFT"), a("RIGHT"), a("3"), a("4")});
    add(UkField, "FIELD", "SignalFunctionSet FIELD, CV funk MAGNETS", UrMod, 2, 0x88d070, {words("LAW", wField), hz("RATE", .02f, 30, 2), pct("TOGETHER", .5f), pct("FLOW", .2f), pct("HEAT", .4f), pct("RANGE", .8f), sec("GLIDE", .002f, 8, .2f)}, {g("DROP"), g("HOLD")}, {c("1"), c("2"), c("3"), c("4"), c("5"), g("EVENT")});
    add(UkForm, "FORM", "THEREELPEET PHRASING, ZetaCarinae BROWNIAN BRIDGE", UrMod, 3, 0xf0d070, {sec("LENGTH", 60, 1200, 300), words("SHAPE", wForm), pct("CLIMAX", .65f), pct("UNREST", .3f), pct("CUT", .3f), sec("SILENCE", .5f, 30, 3), words("AFTER", wAfter), pct("DYNAMICS", 0)}, {g("START"), g("NEXT")}, {c("LEVEL"), c("DENSITY"), c("TENSION"), g("PART"), g("END")});
  }
};
const Table &table() { static const Table t; return t; }
std::string plain(const std::string &s) { std::string o; for (char ch : s) if (std::isalnum((unsigned char)ch)) o += char(std::toupper((unsigned char)ch)); return o; }
} // namespace

const UniKindDef &uniKind(int kind) { return table().k[size_t(kind > 0 && kind < UniKinds ? kind : 0)]; }
int uniKindOf(const std::string &name) {
  const auto want = plain(name);
  for (int k = 1; k < UniKinds; ++k) if (plain(uniKind(k).name) == want) return k;
  return -1;
}
int uniJackOf(const UniKindDef &d, const std::string &name, bool output) {
  const auto want = plain(name);
  if (output) { for (int k = 0; k < d.outs; ++k) if (plain(d.out[size_t(k)].name) == want || (want == std::string(1, char('0' + k)))) return k; return -1; }
  for (int k = 0; k < d.ins; ++k) if (plain(d.in[size_t(k)].name) == want) return k;
  for (int p = 0; p < d.params; ++p) if (plain(d.p[size_t(p)].name) == want) return UniKnob + p;
  return -1;
}
float uniValue(const UniParam &p, float n) {
  n = std::clamp(n, 0.f, 1.f);
  if (p.law == UlExp) return p.lo * std::exp2(n * std::log2(p.hi / p.lo));
  const float x = p.lo + (p.hi - p.lo) * n;
  return p.law == UlStep ? std::round(x) : x;
}
float uniNorm(const UniParam &p, float x) {
  x = std::clamp(x, p.lo, p.hi);
  return p.law == UlExp ? std::log2(x / p.lo) / std::log2(p.hi / p.lo) : (x - p.lo) / (p.hi - p.lo);
}
std::string uniValueText(const UniParam &p, float n) {
  const float x = uniValue(p, n); char b[40];
  switch (p.unit) {
    case UuPercent: std::snprintf(b, sizeof b, "%d%%", int(std::lround(x * 100))); break;
    case UuBipolar: std::snprintf(b, sizeof b, "%+d%%", int(std::lround(x * 100))); break;
    case UuHz: if (x >= 1000) std::snprintf(b, sizeof b, "%.1f KHZ", x / 1000); else if (x >= 10) std::snprintf(b, sizeof b, "%.0f HZ", x); else if (x >= .1f) std::snprintf(b, sizeof b, "%.2f HZ", x); else std::snprintf(b, sizeof b, "%.0f S", 1 / x); break;   // (slow ones as a time)
    case UuSec: if (x < 1) std::snprintf(b, sizeof b, x < .01f ? "%.1f MS" : "%.0f MS", x * 1000); else std::snprintf(b, sizeof b, x < 10 ? "%.1f S" : "%.0f S", x); break;
    case UuPitch: return noteName(std::clamp(int(std::lround(60 + x * 12)), 0, 127));
    case UuSemis: std::snprintf(b, sizeof b, p.hi <= 1 ? "%+.2f" : "%+.0f", x); break;
    case UuWords: return p.words[std::clamp(int(x), 0, int(p.hi))];
    case UuCount: std::snprintf(b, sizeof b, "%d", int(x)); break;
    case UuBpm: std::snprintf(b, sizeof b, "%d BPM", int(std::lround(x))); break;
    case UuRatio: std::snprintf(b, sizeof b, "x%.2f", x); break;
    default: std::snprintf(b, sizeof b, "%.1f", x); break;
  }
  return b;
}
float uniStep(const UniParam &p, float n, int d, bool coarse) {
  if (p.law == UlStep) {
    const float span = p.hi - p.lo;
    if (p.unit == UuWords) { const int count = int(span) + 1, at = int(uniValue(p, n)); return float(((at + d) % count + count) % count) / std::max(1.f, span); }
    return std::clamp((uniValue(p, n) - p.lo + float(d * (coarse ? 4 : 1))) / span, 0.f, 1.f);
  }
  if (p.unit == UuPitch) return uniNorm(p, (std::round(uniValue(p, n) * 12) + float(d * (coarse ? 12 : 1))) / 12);
  if (p.unit == UuSemis && p.hi > 1) return uniNorm(p, std::round(uniValue(p, n)) + float(d * (coarse ? 12 : 1)));
  return std::clamp(n + float(d) * (coarse ? .1f : .01f), 0.f, 1.f);
}

bool uniSameShape(const UniPatch &a, const UniPatch &b) {
  if (a.mod.size() != b.mod.size() || a.cable.size() != b.cable.size()) return false;
  for (size_t k = 0; k < a.mod.size(); ++k) if (a.mod[k].kind != b.mod[k].kind || a.mod[k].uid != b.mod[k].uid || a.mod[k].source != b.mod[k].source) return false;
  for (size_t k = 0; k < a.cable.size(); ++k) { const auto &x = a.cable[k], &y = b.cable[k]; if (x.from != y.from || x.out != y.out || x.to != y.to || x.in != y.in) return false; }
  return true;
}
float uniPatchCost(const UniPatch &p) { float c = .015f; for (auto &m : p.mod) c += uniCost(m.kind); return c; }

void uniCheck(UniPatch &p) {
  if (p.mod.size() > size_t(UniModulesMax)) p.mod.resize(size_t(UniModulesMax));
  bool out = false;
  std::vector<int> to(p.mod.size(), -1); std::vector<UniModule> kept;
  for (size_t k = 0; k < p.mod.size(); ++k) {
    auto &m = p.mod[k];
    if (m.kind <= UkNone || m.kind >= UniKinds || (m.kind == UkOut && out)) continue;
    out |= m.kind == UkOut; m.row = m.row ? 1 : 0;
    for (float &x : m.v) x = std::isfinite(x) ? std::clamp(x, 0.f, 1.f) : .5f;
    to[k] = int(kept.size()); kept.push_back(m);
  }
  std::vector<UniCable> cables;
  for (auto q : p.cable) {
    if (q.from < 0 || q.to < 0 || q.from >= int(to.size()) || q.to >= int(to.size()) || to[size_t(q.from)] < 0 || to[size_t(q.to)] < 0) continue;
    q.from = int8_t(to[size_t(q.from)]); q.to = int8_t(to[size_t(q.to)]);
    const auto &a = uniKind(kept[size_t(q.from)].kind), &b = uniKind(kept[size_t(q.to)].kind);
    if (q.out < 0 || q.out >= a.outs || q.in < 0 || (q.in < UniKnob ? q.in >= b.ins : q.in - UniKnob >= b.params)) continue;
    if (!std::isfinite(q.depth)) q.depth = 1;
    q.depth = std::clamp(q.depth, -1.f, 1.f);
    bool twice = false; for (auto &z : cables) twice |= z.from == q.from && z.out == q.out && z.to == q.to && z.in == q.in;
    if (!twice && int(cables.size()) < UniCablesMax) cables.push_back(q);
  }
  if (!out) {
    if (kept.size() == size_t(UniModulesMax)) { kept.pop_back(); const int gone = int(kept.size()); cables.erase(std::remove_if(cables.begin(), cables.end(), [&](const UniCable &q) { return q.from == gone || q.to == gone; }), cables.end()); }
    UniModule m; m.kind = UkOut; m.uid = 0x7fffffff; const auto &d = uniKind(UkOut); for (int k = 0; k < d.params; ++k) m.v[size_t(k)] = uniNorm(d.p[size_t(k)], d.p[size_t(k)].def); kept.push_back(m);
  }
  std::vector<UniStick> held; for (auto t : p.stick) if (t.mod >= 0 && t.mod < int(to.size()) && to[size_t(t.mod)] >= 0) { t.mod = int8_t(to[size_t(t.mod)]); held.push_back(t); } p.stick = std::move(held);
  p.mod = std::move(kept); p.cable = std::move(cables); uniStickTidy(p);
  p.evolve = std::isfinite(p.evolve) ? std::clamp(p.evolve, 0.f, 1.f) : .5f;
}

// What is heard runs left to right along the top row, what moves it stands below, near what it moves.
// A panel's width in pixels (universe_ui.cpp draws it so; the rack is laid out by it).
static bool picture(int kind) { return kind == UkScope || kind == UkEuclid || kind == UkTuring || kind == UkOut; }
static int columns(const UniKindDef &d, int kind) { return picture(kind) ? 3 : std::max({2, (d.params + 1) / 2, (d.ins + d.outs + 1) / 2}); }
int uniPanelWidth(int kind) { static std::array<int, UniKinds> w{}; if (kind < 1 || kind >= UniKinds) return 228; int &x = w[size_t(kind)]; if (!x) x = columns(uniKind(kind), kind) * (kind == UkSeq ? 92 : 104) + 20; return x; }
void uniArrange(UniPatch &p) {
  const int n = int(p.mod.size()); if (!n) return;
  std::vector<float> depth(size_t(n), 0);
  auto audio = [&](int k) { const int r = uniKind(p.mod[size_t(k)].kind).role; return r == UrSource || r == UrColour || r == UrSpace || r == UrMix || r == UrOut; };
  for (int pass = 0; pass < 10; ++pass) for (auto &q : p.cable) if (q.in < UniKnob && audio(q.from) && audio(q.to) && uniKind(p.mod[size_t(q.from)].kind).out[size_t(q.out)].type == JtAudio)
    if (depth[size_t(q.to)] < depth[size_t(q.from)] + 1 && depth[size_t(q.from)] < 9) depth[size_t(q.to)] = depth[size_t(q.from)] + 1;
  for (int k = 0; k < n; ++k) if (p.mod[size_t(k)].kind == UkOut) depth[size_t(k)] = 99;
  std::vector<int> top, low;
  for (int k = 0; k < n; ++k) (audio(k) ? top : low).push_back(k);
  std::stable_sort(top.begin(), top.end(), [&](int a, int b) { return depth[size_t(a)] < depth[size_t(b)]; });
  auto wide = [&](const std::vector<int> &r) { int w = 0; for (int k : r) w += uniPanelWidth(p.mod[size_t(k)].kind); return w; };
  // balance: the longer row gives its modules to the other, from the middle of the chain (OUT stays above)
  while (top.size() > 2 && wide(top) > wide(low) + uniPanelWidth(p.mod[size_t(top[top.size() / 2])].kind)) { const size_t at = top.size() / 2; low.push_back(top[at]); top.erase(top.begin() + long(at)); }
  while (low.size() > 2 && wide(low) > wide(top) + uniPanelWidth(p.mod[size_t(low.front())].kind)) { top.insert(top.begin(), low.front()); low.erase(low.begin()); }
  std::vector<float> place(size_t(n), 0); float x = 0;
  for (int k : top) { const float w = float(uniPanelWidth(p.mod[size_t(k)].kind)); place[size_t(k)] = x + w / 2; x += w; }
  std::vector<float> want(size_t(n), 0);
  for (int k : low) { float s = 0, c = 0; for (auto &q : p.cable) { const int o = q.from == k ? q.to : q.to == k ? q.from : -1; if (o >= 0 && std::find(top.begin(), top.end(), o) != top.end()) { s += place[size_t(o)]; ++c; } } want[size_t(k)] = c ? s / c : x * .5f; }
  std::stable_sort(low.begin(), low.end(), [&](int a, int b) { return want[size_t(a)] < want[size_t(b)]; });
  std::vector<int> order(top); order.insert(order.end(), low.begin(), low.end());
  std::vector<int> now(static_cast<size_t>(n)); UniPatch r = p; r.mod.clear();
  for (int k = 0; k < n; ++k) { now[size_t(order[size_t(k)])] = k; auto m = p.mod[size_t(order[size_t(k)])]; m.row = k < int(top.size()) ? 0 : 1; r.mod.push_back(std::move(m)); }
  for (auto &q : r.cable) { q.from = int8_t(now[size_t(q.from)]); q.to = int8_t(now[size_t(q.to)]); } for (auto &t : r.stick) t.mod = int8_t(now[size_t(t.mod)]);
  p = std::move(r);
}
} // namespace amalthea

// Each module's part of the Brick's block, from its time on the Mac (tools/universe_render.cpp costs), times 17:
// what ATTIC's costs, measured on the Brick, come to against the same patches timed on the Mac.
namespace amalthea {
namespace {
const float costs[UniKinds] = {
  0.0000f, 0.0057f, 0.0035f, 0.0059f, 0.0087f, 0.0083f, 0.0146f, 0.0019f, 0.0022f, 0.0045f,
  0.0058f, 0.0025f, 0.0046f, 0.0228f, 0.0549f, 0.0307f, 0.0033f, 0.0112f, 0.0051f, 0.0051f,
  0.0044f, 0.0040f, 0.0031f, 0.0136f, 0.0044f, 0.0064f, 0.0030f, 0.0019f, 0.0019f, 0.0029f,
  0.0028f, 0.0124f, 0.0012f, 0.0022f, 0.0261f, 0.0076f, 0.0019f, 0.0110f, 0.0145f, 0.0076f,
  0.0143f, 0.0325f, 0.0243f, 0.0028f, 0.0035f, 0.0041f, 0.0002f, 0.0003f, 0.0001f, 0.0001f,
  0.0001f, 0.0001f, 0.0011f, 0.0011f, 0.0011f, 0.0001f, 0.0001f, 0.0001f, 0.0001f, 0.0002f,
  0.0001f, 0.0001f, 0.0001f, 0.0043f, 0.0021f, 0.0001f, 0.0001f, 0.0001f, 0.0047f, 0.0093f,
  0.0022f, 0.0029f, 0.0057f, 0.0022f, 0.0015f, 0.0024f, 0.0027f,
  0.0048f, 0.0254f, 0.0207f, 0.0054f, 0.0146f, 0.0336f, 0.0290f, 0.0109f, 0.0058f, 0.0320f, 0.0015f, 0.0015f};
}
float uniCost(int kind) { return kind > 0 && kind < UniKinds ? std::max(.0015f, costs[kind]) : 0; }
} // namespace amalthea
