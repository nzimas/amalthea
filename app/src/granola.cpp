// GRANOLA's model: names, value texts, the draws behind X and A, the LFO shapes and the key a
// recording suggests (docs/GRANOLA.md).
#include "granola.hpp"
#include "outbox.hpp"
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
                                "SPEED", "GRAVITY", "SPIN", "CHAOS", "LENGTH", "ECHO", "HARMONY", "SCATTER", "BOUNCE", "BALLS", "WALLS", "ECHO TIME", "RANGE"};
  return p >= 0 && p < GranolaAllParams ? names[p] : "";
}
float granolaParamDefault(int p) {
  // MANGLER at its defaults is a plain loop of the whole sample, forwards.
  static const float d[] = {0.f, 0.7f, 0.6f, 0.65f, 0.25f, 0.3f, 0.f, 0.f, 0.5f, 0.75f, 0.5f,
                            0.f, .5f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f, .5f, 0.f,
                            // BALLSY at its defaults: three balls in a square over two octaves, weightless, a little restless
                            .45f, 0.f, .5f, .2f, .45f, 0.f, 0.f, 0.f, 1.f, 2 / 7.f, 1 / 6.f, 2 / 9.f, 1 / 3.f};
  return p >= 0 && p < GranolaAllParams ? d[p] : 0.f;
}
GranolaSound::GranolaSound() { for (int p = 0; p < GranolaAllParams; ++p) at(p) = granolaParamDefault(p); }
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
  default: return std::to_string(int(std::lround(v * 100))) + "%";
  }
}
const char *granolaSettingName(int s) {
  static const char *names[] = {"SOURCE", "SAMPLE", "MODE", "TUNE", "FINE", "PAN", "WIDTH", "RING", "FILTER", "CUTOFF", "RESONANCE", "DELAY", "REVERB", "MIN LOOP", "ENGINE", "FADE IN", "FADE OUT"};
  return s >= 0 && s < GranolaSettings ? names[s] : "";
}
int granolaSettingRows(const GranolaTrackState &t, std::array<int, GranolaSettings> &rows) {
  int n = 0;
  if (t.lilliput) {   // LILLIPUT: its RECIPE (in SAMPLE's place), the filter, the mix, the fades
    for (int s : {int(GsSource), int(GsSample), int(GsFilter), int(GsCutoff), int(GsResonance), int(GsPan), int(GsWidth), int(GsDelay), int(GsReverb), int(GsFadeIn), int(GsFadeOut)})
      rows[size_t(n++)] = s;
    return n;
  }
  for (int s : {int(GsSource), int(GsEngine), int(GsSample), int(GsMode), int(GsMinLoop), int(GsTune), int(GsFine), int(GsPan), int(GsWidth), int(GsRing),
                int(GsFilter), int(GsCutoff), int(GsResonance), int(GsDelay), int(GsReverb)}) {
    if (s == GsEngine && !t.synth) continue;
    if ((s == GsMinLoop) != t.mangling() && (s == GsMinLoop || s == GsRing)) continue;
    if (s == GsRing && t.bouncing()) continue;   // (RING is the cloud's BODY)
    rows[size_t(n++)] = s;
  }
  rows[size_t(n++)] = GsFadeIn; rows[size_t(n++)] = GsFadeOut;
  return n;
}
int granolaSettingRows(const GranolaTrackState &t, int tab, std::array<int, GranolaSettings> &rows) {
  std::array<int, GranolaSettings> all{};const int count = granolaSettingRows(t, all);
  int n = 0;
  for (int i = 0; i < count; ++i) if (granolaSettingTab(all[size_t(i)]) == tab) rows[size_t(n++)] = all[size_t(i)];
  return n;
}
int granolaSettingTab(int s) {
  switch (s) {
  case GsSource: case GsEngine: case GsSample: case GsMode: case GsMinLoop: return TtSource;
  case GsTune: case GsFine: case GsRing: case GsFilter: case GsCutoff: case GsResonance: return TtTone;
  case GsPan: case GsWidth: case GsDelay: case GsReverb: return TtMix;
  default: return TtFade;
  }
}
const char *granolaTrackTabName(int tab) { static const char *n[] = {"SOURCE", "TONE", "MIX", "FADE"}; return n[std::clamp(tab, 0, GranolaTrackTabs - 1)]; }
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
         compThreshold == o.compThreshold && compRatio == o.compRatio && compAttack == o.compAttack && compRelease == o.compRelease;
}
float granolaCompThreshold(int v) { return .02f + .93f * v / 100.f; }
float granolaCompRatio(int v) { return 1 + 19 * v / 100.f; }
float granolaCompAttackSeconds(int v) { return .0001f * std::pow(1000.f, v / 100.f); }
float granolaCompReleaseSeconds(int v) { return .01f * std::pow(200.f, v / 100.f); }
float granolaDelayTail(const GranolaFx &x) {   // (EffectBuses' mapping: the echo's time and feedback)
  const float time = .02f * std::pow(100.f, x.delayTime / 100.f), feedback = x.delayFeedback * .009f;
  return std::clamp(feedback > .01f ? time - time / std::log(feedback) : time, .05f, 20.f);
}
float granolaReverbTail(const GranolaFx &x) { return .15f + x.reverbDecay * .025f; }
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
  return granolaParamValue(p, v);
}
int granolaSettingsFields(int tab) { return tab == GtKey ? 2 : tab == GtDelay || tab == GtCompressor ? 4 : tab == GtOutbox ? GranolaOutboxRows : 6; }
int granolaSettingsTabCount(const GranolaState &g) { return g.outboxPresent ? GranolaSettingsTabs : GtOutbox; }
const char *granolaSettingsTabName(int tab) { static const char *n[] = {"KEY", "DELAY", "REVERB", "COMP", "OUTBOX"}; return n[std::clamp(tab, 0, GranolaSettingsTabs - 1)]; }
const char *granolaSettingsFieldName(int tab, int f) {
  static const char *key[] = {"ROOT", "SCALE"}, *delay[] = {"TIME", "FEEDBACK", "TONE", "LEVEL"},
                    *reverb[] = {"DECAY", "PREDELAY", "WIDTH", "LOW", "HIGH", "LEVEL"}, *comp[] = {"THRESHOLD", "RATIO", "ATTACK", "RELEASE"};
  if (f < 0 || f >= granolaSettingsFields(tab)) return "";
  static const char *outbox[] = {"1", "2", "3", "4", "5", "6", "MIX"};
  if (tab == GtOutbox) return outbox[f];
  return tab == GtKey ? key[f] : tab == GtDelay ? delay[f] : tab == GtCompressor ? comp[f] : reverb[f];
}
namespace {
int *fxField(GranolaFx &x, int tab, int f) {
  if (tab == GtDelay) { int *d[] = {&x.delayTime, &x.delayFeedback, &x.delayTone, &x.delayLevel}; return d[f]; }
  if (tab == GtCompressor) { int *c[] = {&x.compThreshold, &x.compRatio, &x.compAttack, &x.compRelease}; return c[f]; }
  int *r[] = {&x.reverbDecay, &x.reverbPredelay, &x.reverbWidth, &x.reverbLow, &x.reverbHigh, &x.reverbLevel};
  return r[f];
}
} // namespace
std::string granolaSettingsValue(const GranolaState &g, int tab, int f) {
  if (tab == GtKey) return f == 0 ? std::string(granolaRootName(g.root)) : std::string(scaleName(g.scale));
  if (tab == GtOutbox) return outboxDestinationName(g.outbox[size_t(granolaOutboxSourceOfRow(f))]);
  auto &x = const_cast<GranolaFx &>(g.fx);
  int v = *fxField(x, tab, f);
  if (tab == GtCompressor) {
    auto ms = [](float s) { return s < 1 ? (s < .01f ? number("%.1f MS", s * 1000) : std::to_string(int(std::lround(s * 1000))) + " MS") : number("%.1f S", s); };
    if (f == 0) return number("%.1f DB", 20 * std::log10(granolaCompThreshold(v)));
    if (f == 1) return number("%.1f : 1", granolaCompRatio(v));
    return ms(f == 2 ? granolaCompAttackSeconds(v) : granolaCompReleaseSeconds(v));
  }
  if (tab == GtDelay && f == 2) return v < 50 ? "DARK" : v > 50 ? "BRIGHT" : "FLAT";
  if (tab == GtDelay && f == 0) { double s = .02 * std::pow(100.0, v / 100.0); return s < 1 ? std::to_string(int(std::lround(s * 1000))) + " MS" : number("%.2f S", s); }
  return std::to_string(v) + "%";
}
bool granolaSettingsCentred(int tab, int f) { return tab == GtDelay && f == 2; }
float granolaSettingsBar(const GranolaState &g, int tab, int f) {
  if (tab == GtKey || tab == GtOutbox) return -1;
  return *fxField(const_cast<GranolaFx &>(g.fx), tab, f) / 100.f;
}
void granolaSettingsStep(GranolaState &g, int tab, int f, int d, bool coarse) {
  if (tab == GtKey) {
    if (f == 0) g.root = (g.root + d + 12) % 12; else g.scale = (g.scale + d + Scales) % Scales;
    g.keySet = true;
    for (auto &t : g.track) if (t.synth) ++t.synthSerial;   // the SYNTH lines are in the key
    return;
  }
  if (tab == GtOutbox) { auto &v = g.outbox[size_t(granolaOutboxSourceOfRow(f))]; v = uint8_t((v + d + OutboxDestinations) % OutboxDestinations); return; }
  int &v = *fxField(g.fx, tab, f);
  v = std::clamp(v + d * (coarse ? 10 : 1), 0, 100);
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
// The die on the LFO page: two to four LFOs running, slow enough to be music, and two to six
// routes, each from a running LFO to a different destination. POSITION moves least: past ~30 % the
// cloud jumps around the sample instead of drifting.
void granolaRandomizeLfos(GranolaSound &t, uint32_t &seed) {
  t.lfoOff = false;
  const int running = 2 + int(randomNext(seed) % 3);
  for (int k = 0; k < GranolaLfos; ++k) {
    auto &l = t.lfo[size_t(k)];
    l.shape = k < running ? uint8_t(GLfoSine + randomNext(seed) % (GranolaLfoShapes - GLfoSine)) : uint8_t(GLfoOff);
    l.rate = GranolaRateMin * std::pow(GranolaRateMax / GranolaRateMin, std::pow(unit(seed), 1.6f));   // mostly slow
    l.phase = std::round(unit(seed) * 20) / 20;
  }
  t.mod = GranolaMatrix{};
  const int routes = 2 + int(randomNext(seed) % 5);
  for (int r = 0; r < routes; ++r) {
    int dest = int(randomNext(seed) % GranolaDests), tries = 0;
    while (tries++ < 20) {   // a destination nothing moves yet
      bool used = false;for (auto a : t.mod[size_t(dest)]) used |= a != 0;
      if (!used) break;
      dest = int(randomNext(seed) % GranolaDests);
    }
    const int lfo = int(randomNext(seed) % uint32_t(running));
    const float most = dest == GdPosition ? 30 : dest == GdResonance ? 40 : 70;
    int amount = int(std::lround(between(seed, 15, most) / 5)) * 5;
    if (unit(seed) < .3f) amount = -amount;
    t.mod[size_t(dest)][size_t(lfo)] = int8_t(amount);
  }
}
void granolaClearLfos(GranolaSound &t) { for (auto &l : t.lfo) l = GranolaLfo{}; t.mod = GranolaMatrix{}; t.lfoOff = false; }
bool GranolaSound::hasLfos() const {
  for (int d = 0; d < GranolaDests; ++d) for (int k = 0; k < GranolaLfos; ++k) if (lfo[size_t(k)].shape != GLfoOff && mod[size_t(d)][size_t(k)] != 0) return true;
  return false;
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
