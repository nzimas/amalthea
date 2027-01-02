// GRANOLA's model: names, value texts, the draws behind X and A, the LFO shapes and the key a
// recording suggests (docs/GRANOLA.md).
#include "granola.hpp"
#include "outbox.hpp"
#include "biofield_reverb.hpp"
#include "core.hpp"
#include <algorithm>
#include <cmath>
#include <complex>
#include <cstdio>
namespace amalthea {
namespace {
float unit(uint32_t &seed) { return float(randomNext(seed) >> 8) / float(1u << 24); }
float between(uint32_t &seed, float a, float b) { return a + (b - a) * unit(seed); }
std::string number(const char *format, double v) { char b[32]; std::snprintf(b, sizeof b, format, v); return b; }
} // namespace

const char *granolaParamName(int p) {
  static const char *names[] = {"POSITION", "SCAN", "SIZE", "DENSITY", "SPRAY", "SHAPE", "HARMONY", "BODY", "TONE", "LEVEL", "PITCH",
                                "POSITION", "TRAVEL", "LENGTH", "SPLICE", "GLITCH", "DIRECTION", "CRUSH", "ECHO", "ECHO TIME", "VOICES",
                                "SPEED", "GRAVITY", "SPIN", "CHAOS", "LENGTH", "ECHO", "HARMONY", "SCATTER", "BOUNCE", "BALLS", "WALLS", "ECHO TIME", "RANGE",
                                "DIRECTION", "SPEED", "TRANSPOSE", "OCTAVE", "RATCHET", "LOOP", "ORNAMENT", "ECHO",
                                "HEAD", "HEADS", "CHORD", "BROKEN", "RESOLUTION", "ROOT", "SPAN", "REGISTER", "GATE",
                                "LENGTH", "SPEED", "RESOLUTION", "DIRECTION", "CLIMB", "HARMONY", "VARIATION", "STUTTER", "GATE"};
  static_assert(sizeof names / sizeof *names == GranolaAllParams, "a name for every parameter");
  return p >= 0 && p < GranolaAllParams ? names[p] : "";
}
float granolaParamDefault(int p) {
  // MANGLER at its defaults is a plain loop of the whole sample, forwards.
  static const float d[] = {0.f, 0.7f, 0.6f, 0.65f, 0.25f, 0.3f, 0.f, 0.f, 0.5f, 0.75f, 0.5f,
                            0.f, .5f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f, .5f, 0.f,
                            // BALLSY at its defaults: three balls in a square over two octaves, weightless, a little restless
                            .45f, 0.f, .5f, .2f, .45f, 0.f, 0.f, 0.f, 1.f, 2 / 7.f, 1 / 6.f, 2 / 9.f, 1 / 3.f,
                            // FUGITIVE at its defaults: two heads walking a triad up over two octaves in eighths, in unison, plain
                            0.f, 5 / 7.f, .5f, .5f, 0.f, 0.f, 0.f, 0.f,
                            0.f, 1 / 3.f, 0.f, 0.f, .2f, 0.f, .5f, 1 / 3.f, .5f / .9f,
                            // BRICKLAYER at its defaults: as many steps as notes, in sixteenths, forwards, plain
                            0.f, 5 / 7.f, .6f, 0.f, .5f, 0.f, 0.f, 0.f, .6f / .9f};
  static_assert(sizeof d / sizeof *d == GranolaAllParams, "a default for every parameter");
  return p >= 0 && p < GranolaAllParams ? d[p] : 0.f;
}
GranolaSound::GranolaSound() {
  for (int p = 0; p < GranolaAllParams; ++p) at(p) = granolaParamDefault(p);
  for (auto &h : fugHead) h = fugHead[0];   // (at() reached the first head only)
}
// FUGITIVE's units and its subject (VASCULAR's Fugue), shared with the audio.
int granolaFugitiveSteps(int p) {
  switch (p) {
  case FgDirection: return FugitiveDirections; case FgSpeed: return FugitiveSpeeds; case FgTranspose: return FugitiveTransposes;
  case FgOctave: return FugitiveOctaves; case FgHead: case FgHeads: return FugitiveHeads; case FgChord: return FugitiveChords;
  case FgPattern: return FugitivePatterns; case FgRate: return FugitiveRates; case FgRoot: return FugitiveRoots;
  case FgSpan: return FugitiveSpans; case FgRegister: return FugitiveRegisters;
  default: return 0;
  }
}
double granolaFugitiveSpeed(int s) { static const double v[FugitiveSpeeds] = {1 / 32., 1 / 16., .125, .25, .5, 1, 2, 4}; return v[std::clamp(s, 0, FugitiveSpeeds - 1)]; }
int granolaFugitiveRateTicks(int s) { static const int v[FugitiveRates] = {24, 12, 8, 6, 4, 3}; return v[std::clamp(s, 0, FugitiveRates - 1)]; }
float granolaFugitiveGate(float v) { return .1f + .9f * std::clamp(v, 0.f, 1.f); }
uint32_t granolaFugitiveColour(int h) { static const uint32_t c[FugitiveHeads] = {0xf2b25c, 0x7fb0e0, 0xe0784c, 0x8fc9a8}; return c[std::clamp(h, 0, FugitiveHeads - 1)]; }
int granolaFugitiveSubject(int chord, int pattern, int root, int span, int scaleSize, int8_t *out) {
  static const int8_t chords[FugitiveChords][6] = {{0, 2, 4, -1}, {0, 2, 4, 6, -1}, {0, 2, 4, 6, 8, -1}, {0, 2, 4, 5, -1},
                                                   {0, 1, 4, -1}, {0, 3, 4, -1}, {0, 3, 6, -1}, {0, 4, -1}};
  const int per = std::max(1, scaleSize), octaves = std::clamp(span, 1, 3);
  chord = std::clamp(chord, 0, FugitiveChords - 1); root = std::clamp(root, 0, FugitiveRoots - 1);
  // The chord's degrees in each octave, and the top one: ascending, each once.
  int asc[20];int n = 0;
  auto add = [&](int d) { for (int i = 0; i < n; ++i) if (asc[i] == d) return; if (n < 20) asc[n++] = d; };
  for (int o = 0; o < octaves; ++o) for (int i = 0; chords[chord][i] >= 0; ++i) add(root + chords[chord][i] + o * per);
  add(root + octaves * per);
  std::sort(asc, asc + n);
  // Broken in the pattern (indices into the ascending notes).
  int order[FugitiveSubjectMax];int m = 0;
  auto put = [&](int i) { if (m < FugitiveSubjectMax) order[m++] = i; };
  if (n < 2) put(0);
  else switch (std::clamp(pattern, 0, FugitivePatterns - 1)) {
  case 0: for (int i = 0; i < n; ++i) put(i); break;                                              // UP
  case 1: for (int i = n - 1; i >= 0; --i) put(i); break;                                         // DOWN
  case 2: for (int i = 0; i < n; ++i) put(i); for (int i = n - 2; i >= 1; --i) put(i); break;     // UP-DOWN
  case 3: for (int i = n - 1; i >= 0; --i) put(i); for (int i = 1; i <= n - 2; ++i) put(i); break;   // DOWN-UP
  case 4: case 5: {                                                                                 // CONVERGE, DIVERGE
    int tmp[FugitiveSubjectMax], t = 0;
    for (int lo = 0, hi = n - 1; lo <= hi; ++lo, --hi) { tmp[t++] = lo; if (hi != lo) tmp[t++] = hi; }
    for (int i = 0; i < t; ++i) put(pattern == 4 ? tmp[i] : tmp[t - 1 - i]);
    break;
  }
  case 6: for (int i = 1; i < n; ++i) { put(0); put(i); } break;                                  // PEDAL: the bottom between every other
  default: for (int i = 0; i < n; i += 2) put(i); for (int i = 1; i < n; i += 2) put(i); break;   // LEAP
  }
  for (int i = 0; i < m; ++i) out[i] = int8_t(asc[order[i]]);
  return m;
}
// MANGLER's units, shared with the audio. LENGTH and ECHO TIME move in steps, so a hand or an LFO on
// them jumps from one loop (or echo) to the next and never sweeps a pitch through a short loop.
float granolaMangleLengthSeconds(float v) { float q = std::round(std::clamp(v, 0.f, 1.f) * 64) / 64; return .005f * std::pow(4000.f, q); }
float granolaMangleTravel(float v) { float d = (v - .5f) * 2; return (d < 0 ? -1.f : 1.f) * d * d; }
float granolaMangleEchoSeconds(float v) { float q = std::round(std::clamp(v, 0.f, 1.f) * 32) / 32; return .02f * std::pow(100.f, q); }

// BALLSY's units, shared with the audio.
float granolaBallsySpeed(float v) { return .15f * std::pow(30.f, std::clamp(v, 0.f, 1.f)); }        // .15 .. 4.5 boxes a second
float granolaBallsyGravity(float v) { float c = std::clamp(v, 0.f, 1.f); return 14.f * c * c; }      // 0 .. 14
float granolaBallsySpin(float v) { float d = (std::clamp(v, 0.f, 1.f) - .5f) * 2; return (d < 0 ? -.6f : .6f) * d * d; }   // up to .6 turns a second
float granolaBallsyBounce(float v) { return .4f + .6f * std::clamp(v, 0.f, 1.f); }
float granolaBallsyLength(float v) { return .04f * std::pow(100.f, std::clamp(v, 0.f, 1.f)); }        // 40 ms .. 4 s
int granolaBallsyEchoStep(float v) { return std::clamp(int(std::lround(v * (BallsyEchoTimes - 1))), 0, BallsyEchoTimes - 1); }
const char *granolaBallsyEchoName(int s) {
  static const char *n[BallsyEchoTimes] = {"1/16", "1/8 T", "1/8", "1/4 T", "3/16", "1/4", "3/8", "1/2", "3/4", "1 BAR"};
  return n[std::clamp(s, 0, BallsyEchoTimes - 1)];
}
double granolaBallsyEchoBeats(int s) { static const double b[BallsyEchoTimes] = {.25, 1 / 3., .5, 2 / 3., .75, 1, 1.5, 2, 3, 4}; return b[std::clamp(s, 0, BallsyEchoTimes - 1)]; }

// The units, shared with the audio (granola_dsp.cpp keeps the same curves).
float granolaScanSpeed(float v) { float d = (v - .5f) * 2; return (d < 0 ? -1.f : 1.f) * d * d * 2; }   // x real time
float granolaSizeSeconds(float v) { return .005f * std::pow(200.f, v); }                                // 5 ms .. 1 s
float granolaDensityHz(float v) { return std::pow(120.f, v); }                                          // 1 .. 120 a second
float granolaSpraySeconds(float v) { return 2.f * v * v; }                                              // 0 .. 2 s

int granolaPitchSemitones(float v) { return std::clamp(int(std::lround((v - .5f) * 48)), -24, 24); }
std::string granolaParamValue(int p, float v) {
  switch (p) {
  case GPosition: return std::to_string(int(std::lround(v * 100))) + "%";
  case GScan: {
    float s = granolaScanSpeed(v);
    if (std::fabs(s) < .005f) return "STILL";
    return (s < 0 ? "< x" : "x") + number(std::fabs(s) < .1f ? "%.2f" : "%.1f", std::fabs(s)) + (s < 0 ? "" : " >");
  }
  case GSize: { float s = granolaSizeSeconds(v); return s < 1 ? std::to_string(int(std::lround(s * 1000))) + " MS" : "1 S"; }
  case GDensity: { float d = granolaDensityHz(v); return number(d < 10 ? "%.1f" : "%.0f", d) + " / S"; }
  case GSpray: { float s = granolaSpraySeconds(v); return s < 1 ? std::to_string(int(std::lround(s * 1000))) + " MS" : number("%.1f S", s); }
  case GShape: return v < .2f ? "SMOOTH" : v < .45f ? "ROUND" : v < .65f ? "FLAT" : v < .85f ? "STRUCK" : "SHARP";
  case GPitch: { int s = granolaPitchSemitones(v); return s ? (s > 0 ? "+" : "") + std::to_string(s) + " ST" : "0 ST"; }
  case GTone: { float d = (v - .5f) * 2; if (std::fabs(d) < .02f) return "OPEN"; return (d < 0 ? "DARK " : "THIN ") + std::to_string(int(std::lround(std::fabs(d) * 100))) + "%"; }
  case MgPosition: return std::to_string(int(std::lround(v * 100))) + "%";
  case MgTravel: { float m = granolaMangleTravel(v); if (std::fabs(m) < .005f) return "STILL"; int pc = int(std::lround(std::fabs(m) * 100)); return m < 0 ? "< " + std::to_string(pc) + "%" : std::to_string(pc) + "% >"; }
  case MgLength: { float s = granolaMangleLengthSeconds(v); return s < 1 ? std::to_string(int(std::lround(s * 1000))) + " MS" : number(s < 10 ? "%.1f S" : "%.0f S", s); }
  case MgSplice: { int n = granolaManglePieces(v); return n == 1 ? "WHOLE" : std::to_string(n) + " PIECES"; }
  case MgDirection: { static const char *d[] = {"FORWARD", "REVERSE", "PING-PONG", "SCATTER"}; return d[granolaMangleDirection(v)]; }
  case MgGlitch: case MgCrush: case MgEcho: return v < .005f ? "OFF" : std::to_string(int(std::lround(v * 100))) + "%";
  case MgEchoTime: { float s = granolaMangleEchoSeconds(v); return s < 1 ? std::to_string(int(std::lround(s * 1000))) + " MS" : number("%.1f S", s); }
  case MgVoices: { int n = granolaMangleVoices(v); return n == 1 ? "1 VOICE" : std::to_string(n) + " VOICES"; }
  case ByBalls: { int n = granolaBallsyBalls(v); return n == 1 ? "1 BALL" : std::to_string(n) + " BALLS"; }
  case ByWalls: { static const char *w[] = {"TRIANGLE", "SQUARE", "PENTAGON", "HEXAGON", "HEPTAGON", "OCTAGON", "CIRCLE"}; return w[granolaBallsySides(v) - 3]; }
  case ByRange: { int n = granolaBallsyRange(v); return n == 1 ? "1 OCTAVE" : std::to_string(n) + " OCTAVES"; }
  case ByEchoTime: return granolaBallsyEchoName(granolaBallsyEchoStep(v));
  case BySpeed: return number("x%.1f", granolaBallsySpeed(v) / granolaBallsySpeed(.45f));
  case ByGravity: return v < .005f ? "WEIGHTLESS" : std::to_string(int(std::lround(v * 100))) + "%";
  case BySpin: { float t = granolaBallsySpin(v); if (std::fabs(t) < .002f) return "STILL"; return t < 0 ? "< " + std::to_string(int(std::lround(-t * 60))) + " RPM" : std::to_string(int(std::lround(t * 60))) + " RPM >"; }
  case ByBounce: return std::to_string(int(std::lround(granolaBallsyBounce(v) * 100))) + "%";
  case ByLength: { float s = granolaBallsyLength(v); return s < 1 ? std::to_string(int(std::lround(s * 1000))) + " MS" : number("%.1f S", s); }
  case ByChaos: case ByEcho: case ByHarmony: case ByScatter: return v < .005f ? "OFF" : std::to_string(int(std::lround(v * 100))) + "%";
  case FgDirection: case BrDirection: { static const char *d[] = {"FORWARD", "REVERSE", "PENDULUM", "RANDOM"}; return d[granolaFugitiveStep(v, FugitiveDirections)]; }
  case FgSpeed: case BrSpeed: { static const char *d[] = {"x1/32", "x1/16", "x1/8", "x1/4", "x1/2", "x1", "x2", "x4"}; return d[granolaFugitiveStep(v, FugitiveSpeeds)]; }
  case FgTranspose: {   // degrees of the key, as intervals
    const int t = granolaFugitiveStep(v, FugitiveTransposes) - 7;
    static const char *in[] = {"UNISON", "2ND", "3RD", "4TH", "5TH", "6TH", "7TH", "OCTAVE"};
    return t == 0 ? "UNISON" : std::string(t > 0 ? "+" : "-") + in[std::abs(t)];
  }
  case FgOctave: { const int o = granolaFugitiveStep(v, FugitiveOctaves) - 2; return o ? (o > 0 ? "+" : "") + std::to_string(o) + " OCT" : "0 OCT"; }
  case FgRatchet: case FgLoop: case FgOrnament: case FgEcho: return v < .005f ? "OFF" : std::to_string(int(std::lround(v * 100))) + "%";
  case FgHead: return "HEAD " + std::to_string(granolaFugitiveStep(v, FugitiveHeads) + 1);
  case FgHeads: { const int n = granolaFugitiveStep(v, FugitiveHeads) + 1; return n == 1 ? "1 HEAD" : std::to_string(n) + " HEADS"; }
  case FgChord: { static const char *d[] = {"TRIAD", "SEVENTH", "NINTH", "SIXTH", "SUS 2", "SUS 4", "QUARTAL", "POWER"}; return d[granolaFugitiveStep(v, FugitiveChords)]; }
  case FgPattern: { static const char *d[] = {"UP", "DOWN", "UP-DOWN", "DOWN-UP", "CONVERGE", "DIVERGE", "PEDAL", "LEAP"}; return d[granolaFugitiveStep(v, FugitivePatterns)]; }
  case FgRate: case BrRate: { static const char *d[] = {"1/4", "1/8", "1/8 T", "1/16", "1/16 T", "1/32"}; return d[granolaFugitiveStep(v, FugitiveRates)]; }
  case FgRoot: { static const char *d[] = {"I", "II", "III", "IV", "V", "VI", "VII"}; return d[granolaFugitiveStep(v, FugitiveRoots)]; }
  case FgSpan: { const int n = granolaFugitiveStep(v, FugitiveSpans) + 1; return n == 1 ? "1 OCTAVE" : std::to_string(n) + " OCTAVES"; }
  case FgRegister: { static const char *d[] = {"LOW", "MIDDLE", "HIGH", "TOP"}; return d[granolaFugitiveStep(v, FugitiveRegisters)]; }
  case BrLength: { const int n = granolaFugitiveStep(v, BricksMax) + 1; return n == 1 ? "1 STEP" : std::to_string(n) + " STEPS"; }
  case BrClimb: { static const char *d[] = {"DOWN", "OFF", "UP"}; return d[granolaFugitiveStep(v, 3)]; }
  case BrHarmony: case BrVariation: case BrStutter: return v < .005f ? "OFF" : std::to_string(int(std::lround(v * 100))) + "%";
  case FgGate: case BrGate: return std::to_string(int(std::lround(granolaFugitiveGate(v) * 100))) + "%";
  default: return std::to_string(int(std::lround(v * 100))) + "%";
  }
}
const char *granolaSettingName(int s) {
  static const char *names[] = {"SOURCE", "SAMPLE", "MODE", "TUNE", "FINE", "PAN", "WIDTH", "RING", "FILTER", "CUTOFF", "RESONANCE", "DELAY", "REVERB", "MIN LOOP", "ENGINE", "FADE IN", "FADE OUT", "TAPE", "OUT", "INPUT A", "INPUT B", "LEVEL", "SAMPLE 2", "FAMILY", "CREATURE", "CURATION", "PART 1", "PART 2", "PART 3"};
  return s >= 0 && s < GranolaSettings ? names[s] : "";
}
int granolaSettingRows(const GranolaTrackState &t, std::array<int, GranolaSettings> &rows) {
  int n = 0;
  if (t.holos) {   // HOLOS: its RECIPE (in SAMPLE's place), TUNE, the filter, the mix, the fades
    for (int s : {int(GsSource), int(GsSample), int(GsTune), int(GsFilter), int(GsCutoff), int(GsResonance), int(GsLevel), int(GsPan), int(GsWidth), int(GsDelay), int(GsReverb), int(GsOut), int(GsFadeIn), int(GsFadeOut)})
      rows[size_t(n++)] = s;
    return n;
  }
  if (t.humus) {   // HUMUS: its RECIPE (in SAMPLE's place), its two INPUTs, the two loopers' SAMPLEs, TUNE (both speeds), the filter, the mix, the fades
    for (int s : {int(GsSource), int(GsSample), int(GsInputA), int(GsInputB), int(GsTape), int(GsTape2), int(GsTune), int(GsFine), int(GsFilter), int(GsCutoff), int(GsResonance), int(GsLevel), int(GsPan), int(GsWidth), int(GsDelay), int(GsReverb), int(GsOut), int(GsFadeIn), int(GsFadeOut)})
      rows[size_t(n++)] = s;
    return n;
  }
  if (t.lyra) {   // LYRA: its RECIPE (in SAMPLE's place), its INPUT (INPUT A's row), the sample when it reads it, TUNE, the filter, the mix, the fades
    for (int s : {int(GsSource), int(GsSample), int(GsInputA), int(GsTape), int(GsTune), int(GsFine), int(GsFilter), int(GsCutoff), int(GsResonance), int(GsLevel), int(GsPan), int(GsWidth), int(GsDelay), int(GsReverb), int(GsOut), int(GsFadeIn), int(GsFadeOut)})
      if (s != GsTape || t.lyrIn == TinSample) rows[size_t(n++)] = s;
    return n;
  }
  if (t.audrey) {   // AUDREY: its RECIPE (in SAMPLE's place), its INPUT (INPUT A's row), the sample when it reads it, TUNE, the filter, the mix, the fades
    for (int s : {int(GsSource), int(GsSample), int(GsInputA), int(GsTape), int(GsTune), int(GsFine), int(GsFilter), int(GsCutoff), int(GsResonance), int(GsLevel), int(GsPan), int(GsWidth), int(GsDelay), int(GsReverb), int(GsOut), int(GsFadeIn), int(GsFadeOut)})
      if (s != GsTape || t.audIn == TinSample) rows[size_t(n++)] = s;
    return n;
  }
  if (t.garden) {   // GARDEN: its RECIPE (in SAMPLE's place), its INPUT (INPUT A's row), the sample when it reads it, TUNE, the filter, the mix, the fades
    for (int s : {int(GsSource), int(GsSample), int(GsInputA), int(GsTape), int(GsTune), int(GsFine), int(GsFilter), int(GsCutoff), int(GsResonance), int(GsLevel), int(GsPan), int(GsWidth), int(GsDelay), int(GsReverb), int(GsOut), int(GsFadeIn), int(GsFadeOut)})
      if (s != GsTape || t.gdnIn == TinSample) rows[size_t(n++)] = s;
    return n;
  }
  if (t.testy || t.circuits) {   // TESTY and CIRCUITS: the RECIPE (in SAMPLE's place), its inputs, the sample when one of them reads it, TUNE, the filter, the mix, the fades
    for (int s : {int(GsSource), int(GsSample), int(GsInputA), int(GsInputB), int(GsTape), int(GsTune), int(GsFine), int(GsFilter), int(GsCutoff), int(GsResonance), int(GsLevel), int(GsPan), int(GsWidth), int(GsDelay), int(GsReverb), int(GsOut), int(GsFadeIn), int(GsFadeOut)})
      if (s != GsTape || (t.circuits ? t.crcA == TinSample || t.crcB == TinSample : t.tstA == TinSample || t.tstB == TinSample)) rows[size_t(n++)] = s;
    return n;
  }
  if (t.luna) {   // LUNA: its RECIPE (in SAMPLE's place), the filter, the mix, the fades. (No TUNE: what it is tuned to stands on its panel)
    for (int s : {int(GsSource), int(GsSample), int(GsFilter), int(GsCutoff), int(GsResonance), int(GsLevel), int(GsPan), int(GsWidth), int(GsDelay), int(GsReverb), int(GsOut), int(GsFadeIn), int(GsFadeOut)}) rows[size_t(n++)] = s;
    return n;
  }
  if (t.chown || t.knossos || t.thrifty) {   // CHOWN, KNOSSOS, THRIFTY: the RECIPE (in SAMPLE's place), TUNE, the filter, the mix, the fades
    for (int s : {int(GsSource), int(GsSample), int(GsTune), int(GsFilter), int(GsCutoff), int(GsResonance), int(GsLevel), int(GsPan), int(GsWidth), int(GsDelay), int(GsReverb), int(GsOut), int(GsFadeIn), int(GsFadeOut)})
      { rows[size_t(n++)] = s;if (s == GsTune && t.knossos) rows[size_t(n++)] = GsFine; }
    return n;
  }
  if (t.atom) {   // ATOMSMASH: its RECIPE (in SAMPLE's place), the TAPE LOOP and STREAM read, TUNE, the filter, the mix, the fades
    for (int s : {int(GsSource), int(GsSample), int(GsTape), int(GsTune), int(GsFilter), int(GsCutoff), int(GsResonance), int(GsLevel), int(GsPan), int(GsWidth), int(GsDelay), int(GsReverb), int(GsOut), int(GsFadeIn), int(GsFadeOut)})
      rows[size_t(n++)] = s;
    return n;
  }
  if (t.weasel) {   // WEASEL: its RECIPE (in SAMPLE's place), the TAPE its REELS read, TUNE, the filter, the mix, the fades
    for (int s : {int(GsSource), int(GsSample), int(GsTape), int(GsTune), int(GsFilter), int(GsCutoff), int(GsResonance), int(GsLevel), int(GsPan), int(GsWidth), int(GsDelay), int(GsReverb), int(GsOut), int(GsFadeIn), int(GsFadeOut)})
      rows[size_t(n++)] = s;
    return n;
  }
  if (t.lilliput) {   // LILLIPUT: its RECIPE (in SAMPLE's place), the filter, the mix, the fades
    for (int s : {int(GsSource), int(GsSample), int(GsFilter), int(GsCutoff), int(GsResonance), int(GsLevel), int(GsPan), int(GsWidth), int(GsDelay), int(GsReverb), int(GsOut), int(GsFadeIn), int(GsFadeOut)})
      rows[size_t(n++)] = s;
    return n;
  }
  for (int s : {int(GsSource), int(GsEngine), int(GsFamily), int(GsSample), int(GsCreature), int(GsCurate), int(GsMode), int(GsMinLoop), int(GsTune), int(GsFine), int(GsLevel), int(GsPan), int(GsWidth), int(GsRing),
                int(GsFilter), int(GsCutoff), int(GsResonance), int(GsDelay), int(GsReverb), int(GsOut)}) {
    if (s == GsEngine && (!t.synth || t.metalbox() || t.corpus())) continue;   // (METALBOX and CORPUS are their own)
    if (s == GsCurate && !t.corpus()) continue;
    if (s == GsCreature && !(t.corpus() && t.syn.wish.curated)) continue;   // (without CURATION there is one)
    if (s == GsFamily && !t.vault()) continue;
    if ((s == GsMinLoop) != t.mangling() && (s == GsMinLoop || s == GsRing)) continue;
    if (s == GsRing && (t.bouncing() || t.fleeing() || t.laying())) continue;   // (RING is the cloud's BODY)
    rows[size_t(n++)] = s;
  }
  rows[size_t(n++)] = GsFadeIn; rows[size_t(n++)] = GsFadeOut;
  if (t.corpus()) for (int k = 0; k < corpusRecipeRoles(t.heard ? t.heardRecipe : t.syn.recipe); ++k) rows[size_t(n++)] = GsPartA + k;
  return n;
}
int granolaSettingRows(const GranolaTrackState &t, int tab, std::array<int, GranolaSettings> &rows) {
  std::array<int, GranolaSettings> all{};const int count = granolaSettingRows(t, all);
  int n = 0;
  for (int i = 0; i < count; ++i) if (granolaSettingTab(all[size_t(i)]) == tab) rows[size_t(n++)] = all[size_t(i)];
  return n;
}
bool granolaHasTab(const GranolaTrackState &t, int tab) { return tab != TtParents || t.corpus(); }
void granolaFitSetting(GranolaState &g) {
  if (g.setting < GsCreature) return;
  const auto &t = g.track[size_t(g.selected)];std::array<int, GranolaSettings> rows{};const int count = granolaSettingRows(t, rows);
  if (std::find(rows.begin(), rows.begin() + count, g.setting) == rows.begin() + count) g.setting = t.corpus() && g.setting >= GsPartA ? GsPartA : GsSource;
}
int granolaSettingTab(int s) {
  switch (s) {
  case GsSource: case GsEngine: case GsFamily: case GsSample: case GsMode: case GsMinLoop: case GsTape: case GsTape2: case GsInputA: case GsInputB: case GsCreature: case GsCurate: return TtSource;
  case GsPartA: case GsPartB: case GsPartC: return TtParents;
  case GsTune: case GsFine: case GsRing: case GsFilter: case GsCutoff: case GsResonance: return TtTone;
  case GsLevel: case GsPan: case GsWidth: case GsDelay: case GsReverb: case GsOut: return TtMix;
  default: return TtFade;
  }
}
const char *granolaTrackTabName(int tab) { static const char *n[] = {"SOURCE", "TONE", "MIX", "FADE", "PARENTS"}; return n[std::clamp(tab, 0, GranolaTrackTabs - 1)]; }
float granolaFadeSeconds(int step) {
  static const float s[GranolaFadeSteps] = {0, .05f, .1f, .25f, .5f, .75f, 1, 1.5f, 2, 3, 4, 5, 6, 8, 10, 12, 15, 20, 25, 30, 40, 50, 60};
  return s[std::clamp(step, 0, GranolaFadeSteps - 1)];
}
std::string granolaFadeText(int step) {
  const float v = granolaFadeSeconds(step);
  if (v <= 0) return "OFF";
  if (v < 1) return std::to_string(int(std::lround(v * 1000))) + " MS";
  return (v == std::floor(v) ? std::to_string(int(v)) : number("%.1f", v)) + " S";
}
const char *granolaFilterName(int f) {
  static const char *names[] = {"OFF", "LOW PASS", "HIGH PASS", "BAND PASS", "NOTCH"};
  return f >= 0 && f < GranolaFilterModes ? names[f] : "";
}
float granolaCutoffHz(float v) { return 20.f * std::pow(1000.f, v); }
std::string granolaCutoffText(float v) { float hz = granolaCutoffHz(v); return hz < 1000 ? std::to_string(int(std::lround(hz))) + " HZ" : number("%.1f KHZ", hz / 1000); }
bool GranolaFx::operator==(const GranolaFx &o) const {
  return delayTime == o.delayTime && delayFeedback == o.delayFeedback && delayTone == o.delayTone && delayLevel == o.delayLevel &&
         reverbDecay == o.reverbDecay && reverbPredelay == o.reverbPredelay && reverbWidth == o.reverbWidth &&
         reverbLow == o.reverbLow && reverbHigh == o.reverbHigh && reverbLevel == o.reverbLevel &&
         compThreshold == o.compThreshold && compRatio == o.compRatio && compAttack == o.compAttack && compRelease == o.compRelease &&
         compMakeup == o.compMakeup && compOn == o.compOn;
}
float granolaCompThreshold(int v) { return mcThresholdOf(v); }
float granolaCompRatio(int v) { return mcRatioOf(v); }
float granolaCompAttackSeconds(int v) { return mcAttackOf(v); }
float granolaCompReleaseSeconds(int v) { return mcReleaseOf(v); }
float granolaDelayTail(const GranolaFx &x) {   // (EffectBuses' mapping: the echo's time and feedback)
  const float time = .02f * std::pow(100.f, x.delayTime / 100.f), feedback = x.delayFeedback * .009f;
  return std::clamp(feedback > .01f ? time - time / std::log(feedback) : time, .05f, 20.f);
}
float granolaReverbTail(const GranolaFx &x) { return .15f + masterReverbSeconds(x.reverbDecay) / 6.9f; }
float granolaMinLoopSeconds(int step) {
  static const short ms[GranolaMinLoopSteps] = {5, 10, 15, 20, 30, 40, 50, 60, 80, 100, 120, 150, 200, 250, 300, 400, 500};
  return ms[std::clamp(step, 0, GranolaMinLoopSteps - 1)] * .001f;
}
double granolaMangleLoopSeconds(float length, float minLoop, double sampleSeconds) {
  double s = std::max(double(granolaMangleLengthSeconds(length)), double(minLoop));
  return sampleSeconds > 0 ? std::min(s, sampleSeconds) : s;
}
int granolaManglePiecesFit(float splice, float length, float minLoop, double sampleSeconds) {
  const double loop = granolaMangleLoopSeconds(length, minLoop, sampleSeconds);
  return std::clamp(std::min(granolaManglePieces(splice), int(loop / std::max(minLoop, .001f) + 1e-6)), 1, 16);
}
std::string granolaParamValue(const GranolaState &g, int track, int p, float v) {
  const auto &t = g.track[size_t(std::clamp(track, 0, GranolaTracks - 1))];
  const float least = granolaMinLoopSeconds(t.minLoop);
  if (p == MgSplice) { int n = granolaManglePiecesFit(v, t.at(MgLength), least, t.seconds); return n == 1 ? "WHOLE" : std::to_string(n) + " PIECES"; }
  if (p == MgLength) { double s = granolaMangleLoopSeconds(v, least, t.seconds); return s < 1 ? std::to_string(int(std::lround(s * 1000))) + " MS" : number(s < 10 ? "%.1f S" : "%.0f S", s); }
  if (p == BrLength) v = std::max(v, granolaFugitiveValue(t.brickCount - 1, BricksMax));   // (never fewer steps than notes)
  if (p == FgRoot) {   // the degree, and the note it is in the session's key
    const uint16_t mask = scaleMask(g.scale);int steps[12], n = 0;for (int i = 0; i < 12; ++i) if (mask >> i & 1) steps[n++] = i;
    const int d = granolaFugitiveStep(v, FugitiveRoots);
    return granolaParamValue(p, v) + (n ? std::string(" ") + granolaRootName((g.root + steps[d % n]) % 12) : "");
  }
  return granolaParamValue(p, v);
}
int granolaSettingsFields(int tab) { return tab == GtKey ? 3 : tab == GtDelay ? 4 : tab == GtCompressor ? 7 : tab == GtSpeakers ? 1 : 6; }
int granolaSettingsTabCount(const GranolaState &) { return GranolaSettingsTabs; }
const char *granolaSettingsTabName(int tab) { static const char *n[] = {"KEY", "DELAY", "REVERB", "COMP", "SPEAKERS"}; return n[std::clamp(tab, 0, GranolaSettingsTabs - 1)]; }
const char *granolaSettingsFieldName(int tab, int f) {
  static const char *key[] = {"ROOT", "SCALE", "TEMPO"}, *delay[] = {"TIME", "FEEDBACK", "TONE", "LEVEL"},
                    *reverb[] = {"DECAY", "PREDELAY", "WIDTH", "LOW", "HIGH", "LEVEL"}, *comp[] = {"COMPRESSOR", "PROFILE", "THRESHOLD", "RATIO", "ATTACK", "RELEASE", "MAKEUP"};
  if (f < 0 || f >= granolaSettingsFields(tab)) return "";
  if (tab == GtSpeakers) return "";
  return tab == GtKey ? key[f] : tab == GtDelay ? delay[f] : tab == GtCompressor ? comp[f] : reverb[f];
}
namespace {
int *fxField(GranolaFx &x, int tab, int f) {   // (the COMPRESSOR's ON / OFF and PROFILE are no numbers: never asked for)
  if (tab == GtDelay) { int *d[] = {&x.delayTime, &x.delayFeedback, &x.delayTone, &x.delayLevel}; return d[f]; }
  if (tab == GtCompressor) { int *c[] = {&x.compThreshold, &x.compRatio, &x.compAttack, &x.compRelease, &x.compMakeup}; return c[std::clamp(f - 2, 0, 4)]; }
  int *r[] = {&x.reverbDecay, &x.reverbPredelay, &x.reverbWidth, &x.reverbLow, &x.reverbHigh, &x.reverbLevel};
  return r[f];
}
} // namespace
std::string granolaFxValue(const GranolaFx &fx, int tab, int f, int host) {
  if (tab == GtCompressor && f == 0) return fx.compOn ? "ON" : "OFF";
  if (tab == GtCompressor && f == 1) return mcProfileName(host, mcProfileOf(host, fx.comp()));
  auto &x = const_cast<GranolaFx &>(fx);
  int v = *fxField(x, tab, f);
  if (tab == GtCompressor) {
    auto ms = [](float s) { return s < 1 ? (s < .01f ? number("%.1f MS", s * 1000) : std::to_string(int(std::lround(s * 1000))) + " MS") : number("%.1f S", s); };
    if (f == 2) return number("%.1f DB", 20 * std::log10(granolaCompThreshold(v)));
    if (f == 3) return number("%.1f : 1", granolaCompRatio(v));
    if (f == 6) return number("+%.1f DB", mcMakeupDb(v));
    return ms(f == 4 ? granolaCompAttackSeconds(v) : granolaCompReleaseSeconds(v));
  }
  if (tab == GtDelay && f == 2) return v < 50 ? "DARK" : v > 50 ? "BRIGHT" : "FLAT";
  if (tab == GtDelay && f == 0) { double s = .02 * std::pow(100.0, v / 100.0); return s < 1 ? std::to_string(int(std::lround(s * 1000))) + " MS" : number("%.2f S", s); }
  return std::to_string(v) + "%";
}
float granolaFxBar(const GranolaFx &x, int tab, int f) { return tab == GtCompressor && f < 2 ? -1.f : *fxField(const_cast<GranolaFx &>(x), tab, f) / 100.f; }
void granolaFxStep(GranolaFx &x, int tab, int f, int d, bool coarse, int host) {
  if (tab == GtCompressor && f == 0) { x.compOn = d > 0; return; }
  if (tab == GtCompressor && f == 1) { x.setComp(mcProfile(host, mcProfileStep(host, x.comp(), d)).v); return; }
  int &v = *fxField(x, tab, f); v = std::clamp(v + d * (coarse ? 10 : 1), 0, 100);
}
std::string granolaSettingsValue(const GranolaState &g, int tab, int f) {
  if (tab == GtKey) return f == 0 ? std::string(granolaRootName(g.root)) : f == 1 ? std::string(scaleName(g.scale)) : std::to_string(g.tempo) + " BPM";
  if (tab == GtSpeakers) return "";
  return granolaFxValue(g.fx, tab, f);
}
bool granolaSettingsCentred(int tab, int f) { return tab == GtDelay && f == 2; }
float granolaSettingsBar(const GranolaState &g, int tab, int f) {
  if (tab == GtKey) return f == 2 ? float(g.tempo - GranolaTempoMin) / float(GranolaTempoMax - GranolaTempoMin) : -1.f;
  if (tab == GtSpeakers) return -1;
  return granolaFxBar(g.fx, tab, f);
}
void granolaSettingsStep(GranolaState &g, int tab, int f, int d, bool coarse) {
  if (tab == GtKey && f == 2) { g.tempo = std::clamp(g.tempo + d * (coarse ? 10 : 1), GranolaTempoMin, GranolaTempoMax); return; }
  if (tab == GtKey) {
    if (f == 0) g.root = (g.root + d + 12) % 12; else g.scale = (g.scale + d + Scales) % Scales;
    g.keySet = true;
    for (auto &t : g.track) if (t.synth) ++t.synthSerial;   // the SYNTH lines are in the key
    return;
  }
  if (tab == GtSpeakers) return;   // (the editor's: speakerStep)
  granolaFxStep(g.fx, tab, f, d, coarse);
}
std::vector<std::pair<std::string, int>> granolaShelfGroups(const std::vector<GranolaShelf> &shelves) {
  std::vector<std::pair<std::string, int>> out;
  for (int k = 0; k < int(shelves.size()); ++k)
    if (out.empty() || out.back().first != shelves[size_t(k)].group) out.push_back({shelves[size_t(k)].group, k});
  return out;
}
const char *granolaLfoShapeName(int s) {
  static const char *names[] = {"OFF", "SINE", "TRIANGLE", "RAMP UP", "RAMP DOWN", "SQUARE", "STEPS", "DRIFT"};
  return s >= 0 && s < GranolaLfoShapes ? names[s] : "";
}
const char *granolaRootName(int r) {
  static const char *names[] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
  return names[((r % 12) + 12) % 12];
}

// X: new values for the cloud, inside bounds that always sound (the playhead anywhere, the cloud
// never so thick it smears to noise, nor so thin it stops). LEVEL stays where it is.
void granolaRandomize(GranolaSound &t, uint32_t &seed) {
  auto &v = t.value;
  v[GPosition] = unit(seed);
  // Mostly a slow drift through the sample, sometimes still, sometimes backwards.
  float r = unit(seed);
  v[GScan] = r < .15f ? .5f : r < .35f ? between(seed, .25f, .45f) : between(seed, .56f, .78f);
  v[GSize] = between(seed, .35f, .88f);
  // Thick clouds of long grains, or sparse ones of short grains: overlap at most ~24.
  float most = std::log(24.f / granolaSizeSeconds(v[GSize])) / std::log(120.f);
  v[GDensity] = std::min(between(seed, .35f, .9f), std::max(.2f, most));
  v[GSpray] = std::pow(unit(seed), 1.5f) * .7f;
  v[GShape] = between(seed, 0.f, .85f);
  v[GHarmony] = unit(seed) < .45f ? 0.f : between(seed, .1f, .6f);
  v[GBody] = unit(seed) < .3f ? 0.f : between(seed, .25f, .9f);
  v[GTone] = unit(seed) < .3f ? .5f : between(seed, .12f, .88f);
  t.width = between(seed, .3f, 1.f);
  t.ring = between(seed, .3f, .85f);
}
// X on a MANGLER track: a new loop, a new way of breaking it and a new ECHO (its heads drawn from the
// seed), inside bounds that keep it music: the glitches never so thick that nothing is left of the
// sample, CRUSH and ECHO absent as often as not. LEVEL and PITCH (the track's tuning) stay.
void granolaRandomizeMangler(GranolaSound &t, uint32_t &seed) {
  auto &m = t.mangle;
  auto set = [&](int p, float v) { m[size_t(p - MgPosition)] = v; };
  set(MgPosition, unit(seed));
  float r = unit(seed);
  set(MgTravel, r < .4f ? .5f : r < .6f ? between(seed, .2f, .42f) : between(seed, .58f, .85f));
  set(MgLength, between(seed, .2f, 1.f));
  set(MgSplice, unit(seed) < .4f ? 0.f : between(seed, .07f, 1.f));
  set(MgGlitch, unit(seed) < .25f ? 0.f : between(seed, .12f, .75f));
  r = unit(seed);
  set(MgDirection, r < .45f ? 0.f : r < .6f ? 1 / 3.f : r < .8f ? 2 / 3.f : 1.f);
  set(MgCrush, unit(seed) < .55f ? 0.f : between(seed, .1f, .7f));
  set(MgEcho, unit(seed) < .35f ? 0.f : between(seed, .2f, .75f));
  set(MgEchoTime, between(seed, .2f, .9f));
  r = unit(seed);
  set(MgVoices, r < .7f ? 0.f : r < .92f ? .5f : 1.f);
  t.width = between(seed, .3f, 1.f);
  t.mangleSeed = randomNext(seed) | 1u;
}
// FUNC + X held on a SAMPLE track: the cloud (or, on a MANGLER track, the mangle) a part of the way towards a new
// draw, `amount` 0 .. 1; a choice (MANGLER's DIRECTION and VOICES, the design) taken over by chance.
void granolaVaryCloud(GranolaSound &t, uint32_t &seed, float amount) {
  GranolaSound n = t;granolaRandomize(n, seed);
  for (int p : {GPosition, GScan, GSize, GDensity, GSpray, GShape, GHarmony, GBody, GTone}) t.value[size_t(p)] += (n.value[size_t(p)] - t.value[size_t(p)]) * amount;
  t.width += (n.width - t.width) * amount; t.ring += (n.ring - t.ring) * amount;
  const float most = std::log(24.f / granolaSizeSeconds(t.value[GSize])) / std::log(120.f);   // (overlap at most ~24, as drawn)
  t.value[GDensity] = std::min(t.value[GDensity], std::max(.2f, most));
}
void granolaVaryMangler(GranolaSound &t, uint32_t &seed, float amount) {
  GranolaSound n = t;granolaRandomizeMangler(n, seed);
  for (int p = MgPosition; p < ManglerEnd; ++p) {
    auto &v = t.mangle[size_t(p - MgPosition)];const float w = n.mangle[size_t(p - MgPosition)];
    if (p == MgDirection || p == MgVoices) { if (unit(seed) < amount) v = w; }
    else v += (w - v) * amount;
  }
  t.width += (n.width - t.width) * amount;
  if (unit(seed) < amount) t.mangleSeed = n.mangleSeed;
}
// X on a BALLSY track: a new box and a new way of playing it -- how many balls, how they fly, the walls, the
// FX -- inside bounds that stay music: the balls never so many and fast that the notes smear, gravity and spin
// often absent, the FX each absent as often as not. LEVEL and RANGE (the register) stay.
void granolaRandomizeBallsy(GranolaSound &t, uint32_t &seed) {
  auto set = [&](int p, float v) { t.balls[size_t(p - BySpeed)] = v; };
  const int balls = 1 + int(std::pow(unit(seed), 1.4f) * 6);   // mostly a few
  set(ByBalls, float(balls - 1) / (BallsyMaxBalls - 1));
  set(BySpeed, std::min(between(seed, .2f, .75f), .9f - balls * .05f));
  float r = unit(seed);
  set(ByGravity, r < .45f ? 0.f : between(seed, .25f, .8f));
  set(ByBounce, t.balls[size_t(ByGravity - BySpeed)] > 0 && unit(seed) < .5f ? between(seed, .55f, .95f) : 1.f);
  r = unit(seed);
  set(BySpin, r < .4f ? .5f : r < .7f ? between(seed, .2f, .42f) : between(seed, .58f, .8f));
  set(ByChaos, unit(seed) < .3f ? 0.f : between(seed, .1f, .6f));
  set(ByWalls, float(int(unit(seed) * BallsyWallShapes)) / (BallsyWallShapes - 1));
  set(ByLength, between(seed, .2f, .8f));
  set(ByEcho, unit(seed) < .5f ? 0.f : between(seed, .2f, .7f));
  set(ByEchoTime, float(1 + int(unit(seed) * 7)) / (BallsyEchoTimes - 1));
  set(ByHarmony, unit(seed) < .55f ? 0.f : between(seed, .15f, .6f));
  set(ByScatter, unit(seed) < .6f ? 0.f : between(seed, .1f, .45f));
  t.ballsySeed = randomNext(seed) | 1u;
}
// X on a FUGITIVE track: VASCULAR's draw. A subject (mostly a triad or a seventh over two octaves, up or up and down,
// in eighths or sixteenths, on the key's root) and the heads: the first leads the subject at its own pace with few
// ornaments, the others answer it -- reversed or swinging back, half or twice as fast, at the fifth or the fourth --
// with more; two to four of them. HEAD, LEVEL and the register stay.
void granolaRandomizeFugitive(GranolaSound &t, uint32_t &seed) {
  auto pick = [&](std::initializer_list<std::pair<int, float>> w) {
    float total = 0;for (auto &e : w) total += e.second;
    float r = unit(seed) * total;
    for (auto &e : w) { if ((r -= e.second) < 0) return e.first; }
    return w.begin()->first;
  };
  auto setS = [&](int p, int step) { t.fugSubject[size_t(p - FgHead)] = granolaFugitiveValue(step, granolaFugitiveSteps(p)); };
  setS(FgChord, pick({{0, 3}, {1, 2.5f}, {2, 1.2f}, {3, 1}, {4, 1}, {5, 1}, {6, 1}, {7, .6f}}));
  setS(FgPattern, pick({{0, 2}, {1, 1.2f}, {2, 2}, {3, 1}, {4, 1}, {5, 1}, {6, 1}, {7, 1}}));
  setS(FgRate, pick({{1, 2}, {3, 3}, {2, 1}, {4, .7f}, {0, .6f}}));
  setS(FgRoot, pick({{0, 4}, {3, 1.5f}, {4, 1.5f}, {5, 1.5f}, {1, .6f}, {2, .6f}}));
  setS(FgSpan, pick({{0, 1}, {1, 3}, {2, 1}}));
  setS(FgHeads, pick({{1, 1}, {2, 3}, {3, 2}}));   // two to four heads, mostly three
  t.fugSubject[size_t(FgGate - FgHead)] = (.35f + unit(seed) * .55f - .1f) / .9f;
  auto effect = [&](float chance) { return unit(seed) < chance ? .15f + unit(seed) * .55f : 0.f; };
  for (int h = 0; h < FugitiveHeads; ++h) {
    auto &v = t.fugHead[size_t(h)];
    auto setH = [&](int p, int step) { v[size_t(p - FgDirection)] = granolaFugitiveValue(step, granolaFugitiveSteps(p)); };
    if (h == 0) {   // the leader: the subject as written, at its pace
      setH(FgDirection, pick({{0, 4}, {2, 1}, {1, 1}}));
      setH(FgSpeed, FugitiveUnison); setH(FgTranspose, 7); setH(FgOctave, 2);
      v[size_t(FgRatchet - FgDirection)] = effect(.25f); v[size_t(FgLoop - FgDirection)] = 0;
      v[size_t(FgOrnament - FgDirection)] = effect(.2f); v[size_t(FgEcho - FgDirection)] = effect(.25f);
      continue;
    }
    setH(FgDirection, pick({{0, 3}, {1, 2.5f}, {2, 2.5f}, {3, 1}}));
    setH(FgSpeed, pick({{4, 3}, {5, 2.5f}, {6, 2}, {3, 1.5f}, {2, .5f}, {7, .3f}}));
    setH(FgTranspose, 7 + pick({{4, 3}, {3, 2.5f}, {-3, 2}, {-4, 2}, {2, 1.5f}, {-2, 1}, {0, 1.2f}, {7, 1}, {-7, 1}, {5, .5f}}));
    setH(FgOctave, 2 + pick({{0, 3}, {-1, 1.5f}, {1, 1.5f}}));
    v[size_t(FgRatchet - FgDirection)] = effect(.4f); v[size_t(FgLoop - FgDirection)] = effect(.35f);
    v[size_t(FgOrnament - FgDirection)] = effect(.35f); v[size_t(FgEcho - FgDirection)] = effect(.4f);
  }
  t.fugitiveSeed = randomNext(seed) | 1u;
}
// The die on the LFO page: two to four LFOs running, slow enough to be music, and two to six
// routes, each from a running LFO to a different destination. POSITION moves least: past ~30 % the
// cloud jumps around the sample instead of drifting.
namespace {
// The LFOs alone: two to four running (and every LFO the matrix routes keeps running, so no route goes dead).
void drawLfoShapes(GranolaSound &t, uint32_t &seed) {
  int routed = 0;
  for (int k = 0; k < GranolaLfos; ++k) for (int d = 0; d < GranolaDests; ++d) if (t.mod[size_t(d)][size_t(k)]) routed |= 1 << k;
  const int running = 2 + int(randomNext(seed) % 3);
  for (int k = 0; k < GranolaLfos; ++k) {
    auto &l = t.lfo[size_t(k)];
    const bool on = k < running || (routed >> k & 1);
    l.shape = on ? uint8_t(GLfoSine + randomNext(seed) % (GranolaLfoShapes - GLfoSine)) : uint8_t(GLfoOff);
    l.rate = GranolaRateMin * std::pow(GranolaRateMax / GranolaRateMin, std::pow(unit(seed), 1.6f));   // mostly slow
    l.phase = std::round(unit(seed) * 20) / 20;
  }
}
// The matrix alone: two to six routes from the running LFOs (all four when none runs), each to its own destination.
void drawRoutes(GranolaSound &t, uint32_t &seed) {
  int from[GranolaLfos], n = 0;
  for (int k = 0; k < GranolaLfos; ++k) if (t.lfo[size_t(k)].shape != GLfoOff) from[n++] = k;
  if (!n) for (int k = 0; k < GranolaLfos; ++k) from[n++] = k;
  t.mod = GranolaMatrix{};
  const int routes = 2 + int(randomNext(seed) % 5);
  for (int r = 0; r < routes; ++r) {
    int dest = int(randomNext(seed) % GranolaDests), tries = 0;
    while (tries++ < 40) {   // a destination nothing moves yet (the right stick's are taken)
      bool used = t.stick[size_t(dest)] != 0;for (auto a : t.mod[size_t(dest)]) used |= a != 0;
      if (!used) break;
      dest = int(randomNext(seed) % GranolaDests);
    }
    if (t.stick[size_t(dest)]) continue;   // (none left free of the stick)
    const int lfo = from[randomNext(seed) % uint32_t(n)];
    const float most = dest == GdPosition ? 30 : dest == GdResonance ? 40 : 70;
    int amount = int(std::lround(between(seed, 15, most) / 5)) * 5;
    if (unit(seed) < .3f) amount = -amount;
    t.mod[size_t(dest)][size_t(lfo)] = int8_t(amount);
  }
}
} // namespace
void granolaRandomizeLfos(GranolaSound &t, uint32_t &seed) {
  t.lfoOff = false;
  t.mod = GranolaMatrix{};
  drawLfoShapes(t, seed);
  drawRoutes(t, seed);
  granolaStickYield(t);
}
void granolaRandomizeLfoShapes(GranolaSound &t, uint32_t &seed) { t.lfoOff = false; drawLfoShapes(t, seed); granolaStickYield(t); }
void granolaRandomizeMatrix(GranolaSound &t, uint32_t &seed) { t.lfoOff = false; drawRoutes(t, seed); granolaStickYield(t); }
int granolaStickYield(GranolaSound &t) {
  int n = 0;
  for (int d = 0; d < GranolaDests; ++d) if (t.stick[size_t(d)] && t.routed(d)) { t.stick[size_t(d)] = 0; ++n; }
  return n;
}
void granolaClearLfos(GranolaSound &t) { for (auto &l : t.lfo) l = GranolaLfo{}; t.mod = GranolaMatrix{}; t.lfoOff = false; }
bool GranolaSound::hasLfos() const {
  for (int d = 0; d < GranolaDests; ++d) for (int k = 0; k < GranolaLfos; ++k) if (lfo[size_t(k)].shape != GLfoOff && mod[size_t(d)][size_t(k)] != 0) return true;
  return false;
}
bool GranolaSound::routed(int dest) const {
  if (dest < 0 || dest >= GranolaDests) return false;
  for (int k = 0; k < GranolaLfos; ++k) if (lfo[size_t(k)].shape != GLfoOff && mod[size_t(dest)][size_t(k)] != 0) return true;
  return false;
}
int GranolaSound::stickTargets() const { int n = 0; for (auto a : stick) n += a != 0; return n; }
int granolaDrawStick(GranolaSound &t, uint32_t seed) {
  if (!seed) seed = 1;
  int free[GranolaDests], n = 0;
  for (int d = 0; d < GranolaDests; ++d) if (!t.routed(d)) free[n++] = d;
  for (int i = n - 1; i > 0; --i) std::swap(free[i], free[randomNext(seed) % uint32_t(i + 1)]);
  const int want = std::min(n, GranolaStickLeast + int(randomNext(seed) % uint32_t(GranolaStickMost - GranolaStickLeast + 1)));
  t.stick = {};
  t.stickTurn = 0;   // (from the middle: the new targets start where the track's own values are)
  int up = 0;
  for (int i = 0; i < want; ++i) {
    const int d = free[i];
    // POSITION moves least (past ~30 % the cloud jumps round the sample), RESONANCE not far; the rest up to all the way
    const float most = d == GdPosition ? 30 : d == GdResonance ? 50 : 100, least = d == GdPosition ? 10 : 30;
    int amount = int(std::lround(between(seed, least, most) / 5)) * 5;
    if (unit(seed) < .4f) amount = -amount; else ++up;
    t.stick[size_t(d)] = int8_t(std::clamp(amount, -100, 100));
  }
  if (want > 1 && (up == 0 || up == want)) { auto &a = t.stick[size_t(free[randomNext(seed) % uint32_t(want)])]; a = int8_t(-a); }   // (some go down as others go up: never all one way)
  return want;
}
void granolaClearStick(GranolaSound &t) { t.stick = {}; t.stickTurn = 0; }
bool granolaStickTo(GranolaSound &t, float turn) {
  turn = std::clamp(turn, -1.f, 1.f);
  if (!t.stickTargets() || turn == t.stickTurn) return false;
  t.stickTurn = turn;
  return true;
}
bool GranolaSound::modulates(int dest) const {
  if (dest < 0 || dest >= GranolaDests || lfoOff) return false;
  for (int k = 0; k < GranolaLfos; ++k) if (lfo[size_t(k)].shape != GLfoOff && mod[size_t(dest)][size_t(k)] != 0) return true;
  return false;
}
const char *granolaDestName(int d, int play) {
  static const char *names[] = {"POSITION", "SCAN", "SIZE", "DENSITY", "SPRAY", "SHAPE", "HARMONY", "BODY", "TONE",
                                "PAN", "WIDTH", "CUTOFF", "RESONANCE", "DELAY SEND", "REVERB SEND"};
  static const char *lil[] = {"GAIN", "LIMIT", "FREQ", "MID", "PROTECT", "SEND 1", "SEND 2", "NOISE", "FOLD"};
  static_assert(sizeof lil / sizeof *lil == GdTone + 1 && GranolaLilDests == GdTone + 1, "LILLIPUT's macros are the first nine destinations");
  if (play == PlayLilliput && d >= 0 && d <= GdTone) return lil[d];
  static_assert(GranolaWslDests == GdTone + 1, "WEASEL's macros are the first nine destinations");
  if (play == PlayWeasel && d >= 0 && d <= GdTone) return wsl_macro_name(d);
  static const char *hol[] = {"MACRO 1", "MACRO 2", "MACRO 3", "MACRO 4", "MACRO 5", "MACRO 6", "MACRO 7", "MACRO 8", "MACRO 9"};
  static_assert(GranolaHolosDests == GdTone + 1, "HOLOS's macros are the first nine destinations");
  if (play == PlayHolos && d >= 0 && d <= GdTone) return hol[d];
  static_assert(GranolaAtomDests == GdTone + 1, "ATOMSMASH's macros are the first nine destinations");
  if (play == PlayAtom && d >= 0 && d <= GdTone) return atomMacroName(d);
  static_assert(GranolaChownDests == GdTone + 1, "CHOWN's macros are the first nine destinations");
  static_assert(GranolaTestyDests == GdTone + 1, "TESTY's macros are the first nine destinations");
  static_assert(GranolaCircuitsDests == GdTone + 1, "CIRCUITS's macros are the first nine destinations");
  if (play == PlayCircuits && d >= 0 && d <= GdTone) return circuitsMacroName(d);
  static_assert(GranolaGardenDests == GdTone + 1, "GARDEN's macros are the first nine destinations");
  if (play == PlayGarden && d >= 0 && d <= GdTone) return gardenMacroName(d);
  static_assert(GranolaAudreyDests == GdTone + 1, "AUDREY's macros are the first nine destinations");
  if (play == PlayAudrey && d >= 0 && d <= GdTone) return audreyMacroName(d);
  static_assert(GranolaKnossosDests == GdTone + 1, "KNOSSOS's macros are the first nine destinations");
  if (play == PlayKnossos && d >= 0 && d <= GdTone) return knossosMacroName(d);
  static_assert(GranolaLunaDests == GdTone + 1, "LUNA's macros are the first nine destinations");
  if (play == PlayLuna && d >= 0 && d <= GdTone) return granolaLunaMacroName(d);
  static_assert(GranolaThriftyDests == GdTone + 1, "THRIFTY's macros are the first nine destinations");
  if (play == PlayThrifty && d >= 0 && d <= GdTone) return granolaThriftyMacroName(d);
  static_assert(GranolaLyraDests == GdTone + 1, "LYRA's macros are the first nine destinations");
  if (play == PlayLyra && d >= 0 && d <= GdTone) return lyraMacroName(d);
  static_assert(GranolaHumusDests == GdTone + 1, "HUMUS's macros are the first nine destinations");
  if (play == PlayHumus && d >= 0 && d <= GdTone) return humusMacroName(d);
  if (play == PlayTesty && d >= 0 && d <= GdTone) return testyMacroName(d);
  if (play == PlayChown && d >= 0 && d <= GdTone) return chownMacroName(d);
  if (play != PlayGrains && d >= 0 && d <= GdTone) return granolaParamName(granolaParamOfDest(d, play));
  return d >= 0 && d < GranolaDests ? names[d] : "";
}
std::string granolaRateText(float hz) { return hz < 1 ? number("%.2f HZ", hz) : number("%.1f HZ", hz); }

float granolaLfoValue(int shape, double phase, float held, float drift) {
  double p = phase - std::floor(phase);
  switch (shape) {
  case GLfoSine: return float(std::sin(p * 2 * M_PI));
  case GLfoTriangle: return float(p < .5 ? p * 4 - 1 : 3 - p * 4);
  case GLfoRampUp: return float(p * 2 - 1);
  case GLfoRampDown: return float(1 - p * 2);
  case GLfoSquare: return p < .5 ? 1.f : -1.f;
  case GLfoHold: return held;
  case GLfoDrift: return drift;
  default: return 0;
  }
}

std::array<int, 6> granolaBodyNotes(int root, int scale) {
  const uint16_t mask = scaleMask(scale);
  auto has = [&](int i) { return bool(mask >> (i % 12) & 1); };
  // The third the scale holds (minor, major), else its fourth, else the fifth again.
  int third = has(3) && !has(4) ? 3 : has(4) ? 4 : has(5) ? 5 : 7;
  int fifth = has(7) ? 7 : has(6) ? 6 : has(8) ? 8 : 7;
  int base = 36 + ((root % 12) + 12) % 12;
  return {base + 12, base + 12 + fifth, base + 24, base + 24 + third, base + 24 + fifth, base + 36};
}
std::vector<int> granolaHarmonyIntervals(int scale) {
  const uint16_t mask = scaleMask(scale);
  std::vector<int> v = {12, -12, 12, 24, 7, 19};   // octaves twice as often as anything else
  if (!(mask >> 7 & 1)) v = {12, -12, 12, 24};
  if (mask >> 5 & 1) v.push_back(-7);              // the fifth below (a fourth's inversion)
  return v;
}
} // namespace amalthea
