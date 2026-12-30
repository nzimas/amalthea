// SPDX-License-Identifier: GPL-3.0-or-later
// ARSONIST's editing (arsonist.hpp): the TRACK page's units and knobs, TRACK SETTINGS, SESSION SETTINGS, the credits.
#include "arsonist.hpp"
#include "arsonist_gen.hpp"
#include "core.hpp"
#include "granola_synth.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
namespace amalthea {
namespace {
std::string pct(float v) { return std::to_string(int(std::lround(v * 100))) + "%"; }
float stepf(float v, int d, bool coarse) { return std::clamp(std::round((v + d * (coarse ? 0.1f : 0.02f)) * 100) / 100, 0.f, 1.f); }
bool guitar(const ArsTrack &t) { return t.engine == AeRhythm || t.engine == AeLead || t.engine == AeBass; }
bool synth(const ArsTrack &t) { return t.engine == AeObrador || t.engine == AeHive || t.engine == AeVap; }
// GRANULAR (PLAY MODE): the GRAINS panel follows the VOICE.
bool grains(const ArsTrack &t) { return t.granular && (t.engine == AeObrador || t.engine == AeHive); }
bool grainsUnit(const ArsTrack &t, int unit) { return grains(t) && unit == 1; }
// The pedal a unit is (-1: not a pedal): guitars' units 0 .. 5, a synth's after its VOICE (and GRAINS).
int pedalOf(const ArsTrack &t, int unit) {
  if (guitar(t)) return unit < RigPedals ? unit : -1;
  if (synth(t)) { const int first = grains(t) ? 2 : 1; return unit >= first && unit < first + RigPedals ? unit - first : -1; }
  return -1;
}
const char *const GrainNames[ArsGrains] = {"POSITION", "SIZE", "DENSITY", "SPRAY", "SHAPE", "HARMONY", "PITCH", "DRY"};
std::string grainText(int k, float v) {
  switch (k) {
    case AgrPosition: { char b[16]; std::snprintf(b, sizeof b, "%.1f S AGO", double(v * ArsGrainSeconds)); return v < 0.01f ? "NOW" : b; }
    case AgrSize: return granolaParamValue(GSize, v);
    case AgrDensity: return granolaParamValue(GDensity, v);
    case AgrSpray: return granolaParamValue(GSpray, v);
    case AgrShape: return granolaParamValue(GShape, v);
    case AgrPitch: return granolaParamValue(GPitch, v);
    default: return pct(v);
  }
}
uint32_t hashMix(uint32_t a, uint32_t b) { a ^= b + 0x9e3779b9u + (a << 6) + (a >> 2); return a ? a : 1u; }
int obradorFamilies() { return 20; }
} // namespace

int arsUnits(const ArsTrack &t) { return guitar(t) ? ArsRigUnits : synth(t) ? (grains(t) ? 2 : 1) + RigPedals : 1; }

int arsPanelUnit(const ArsTrack &t, int panel) { return guitar(t) ? panel - 1 : panel; }
int arsPanels(const ArsTrack &t) { return arsUnits(t) + (guitar(t) ? 1 : 0); }

int arsUnitKnobs(const ArsTrack &t, int unit) {
  int p = pedalOf(t, unit);
  if (p >= 0) return 2 + (t.rig.pedal[size_t(p)].kind == RpNone ? 0 : rigPedalKnobs(t.rig.pedal[size_t(p)].kind));
  if (guitar(t)) return unit == AuAmp ? 3 + RigAmpKnobs : 5;
  if (grainsUnit(t, unit)) return ArsGrains;
  if (t.engine == AeDrums) return 2;
  if (synth(t)) return 2;
  return 1;   // ORCHESTRA: the section; FM DRUMS: its kit; OFF: nothing
}

const char *arsUnitName(const ArsTrack &t, int unit) {
  int p = pedalOf(t, unit);
  if (p >= 0) return t.rig.pedal[size_t(p)].kind == RpNone ? "EMPTY" : rigPedalName(t.rig.pedal[size_t(p)].kind);
  if (guitar(t)) return unit == AuAmp ? "AMP" : "CABINET";
  if (grainsUnit(t, unit)) return "GRAINS";
  if (t.engine == AeDrums || t.engine == AeFmDrums) return "KIT";
  if (synth(t)) return "VOICE";
  if (t.engine == AeOff) return "OFF";
  return "SECTION";
}

std::string arsKnobName(const ArsTrack &t, int unit, int k) {
  int p = pedalOf(t, unit);
  if (p >= 0) return k == 0 ? "TYPE" : k == 1 ? "SWITCH" : rigPedalKnobName(t.rig.pedal[size_t(p)].kind, k - 2);
  if (guitar(t) && unit == AuAmp) { if (k == 0) return "AMP"; if (k == 1) return "TUBES"; if (k == 2) return "VOICING"; return rigAmpKnobName(k - 3); }
  if (guitar(t)) { static const char *const n[] = {"CABINET", "MIX", "LOW CUT", "HIGH CUT", "LEVEL"}; return n[std::clamp(k, 0, 4)]; }
  if (t.engine == AeDrums) return k == 0 ? "KIT" : "ROOM";
  if (grainsUnit(t, unit)) return GrainNames[std::clamp(k, 0, ArsGrains - 1)];
  if (synth(t)) return k == 0 ? (t.engine == AeObrador ? "FAMILY" : "RECIPE") : "COLOUR";   // (VAP: its recipe)
  if (t.engine == AeFmDrums) return "KIT";
  if (t.engine == AeOff) return "ENGINE";
  return "SECTION";
}

std::string arsKnobText(const ArsTrack &t, int unit, int k) {
  int p = pedalOf(t, unit);
  if (p >= 0) {
    const RigPedal &pd = t.rig.pedal[size_t(p)];
    if (k == 0) return pd.kind == RpNone ? "EMPTY" : rigPedalName(pd.kind);
    if (k == 1) return pd.on ? "ON" : "OFF";
    return pct(pd.knob[size_t(std::clamp(k - 2, 0, RigKnobs - 1))]);
  }
  if (guitar(t) && unit == AuAmp) {
    if (k == 0) return rigAmpName(t.rig.amp);
    if (k == 1) return t.rig.amp == RaTube ? rigTubeName(t.rig.tube) : "-";
    if (k == 2) return t.rig.amp == RaTube ? rigStackName(t.rig.stack) : "-";
    return pct(t.rig.ampKnob[size_t(std::clamp(k - 3, 0, RigAmpKnobs - 1))]);
  }
  if (guitar(t)) {
    switch (k) {
      case 0: return rigCabName(t.rig.cab);
      case 1: return pct(t.rig.cabMix);
      case 2: return std::to_string(int(std::lround(40 * std::pow(10.f, t.rig.lowCut)))) + " HZ";
      case 3: { char b[16]; std::snprintf(b, sizeof b, "%.1f KHZ", 3 + 11 * t.rig.highCut); return b; }
      default: return pct(t.rig.level);
    }
  }
  if (t.engine == AeDrums) return k == 0 ? arsonistKitName(t.kit) : pct(t.room);
  if (grainsUnit(t, unit)) { const int g = std::clamp(k, 0, ArsGrains - 1); return grainText(g, t.grain[size_t(g)]); }
  if (synth(t)) {
    if (k == 1) { char b[16]; std::snprintf(b, sizeof b, "%04X", unsigned(t.synthSeed & 0xffff)); return b; }
    const char *n = t.engine == AeObrador ? granola_engine_family_name(GranolaEngineObrador, t.recipe) : t.engine == AeVap ? arsVapRecipeName(t.recipe) : granola_synth_recipe_name(t.recipe);
    return n ? n : "?";
  }
  if (t.engine == AeFmDrums) { char b[16]; std::snprintf(b, sizeof b, "FM %04X", unsigned(t.synthSeed & 0xffff)); return b; }
  if (t.engine == AeOff) return "OFF";
  return arsonistOrchestraName(t.recipe);
}

float arsKnobBar(const ArsTrack &t, int unit, int k) {
  int p = pedalOf(t, unit);
  if (p >= 0) return k < 2 ? -1.f : t.rig.pedal[size_t(p)].knob[size_t(std::clamp(k - 2, 0, RigKnobs - 1))];
  if (guitar(t) && unit == AuAmp) return k < 3 ? -1.f : t.rig.ampKnob[size_t(std::clamp(k - 3, 0, RigAmpKnobs - 1))];
  if (guitar(t)) { switch (k) { case 1: return t.rig.cabMix; case 2: return t.rig.lowCut; case 3: return t.rig.highCut; case 4: return t.rig.level; default: return -1.f; } }
  if (t.engine == AeDrums) return k == 1 ? t.room : -1.f;
  if (grainsUnit(t, unit)) return t.grain[size_t(std::clamp(k, 0, ArsGrains - 1))];
  return -1.f;
}

void arsKnobStep(ArsTrack &t, int unit, int k, int d, bool coarse) {
  int p = pedalOf(t, unit);
  if (p >= 0) {
    RigPedal &pd = t.rig.pedal[size_t(p)];
    if (k == 0) { pd.kind = uint8_t((pd.kind + d + RigPedalKinds) % RigPedalKinds); pd.on = true; pd.knob = {{0.5f, 0.5f, 0.5f, 0.5f}}; return; }
    if (k == 1) { pd.on = d > 0; return; }
    float &v = pd.knob[size_t(std::clamp(k - 2, 0, RigKnobs - 1))];v = stepf(v, d, coarse);
    return;
  }
  if (guitar(t) && unit == AuAmp) {
    if (k == 0) { t.rig.amp = uint8_t((t.rig.amp + d + RigAmpKinds) % RigAmpKinds); return; }
    if (k == 1) { t.rig.tube = uint8_t((t.rig.tube + d + RigTubes) % RigTubes); return; }
    if (k == 2) { t.rig.stack = uint8_t((t.rig.stack + d + RigStacks) % RigStacks); return; }
    float &v = t.rig.ampKnob[size_t(std::clamp(k - 3, 0, RigAmpKnobs - 1))];v = stepf(v, d, coarse);
    return;
  }
  if (guitar(t)) {
    switch (k) {
      case 0: t.rig.cab = uint8_t((t.rig.cab + d + RigCabs) % RigCabs); break;
      case 1: t.rig.cabMix = stepf(t.rig.cabMix, d, coarse); break;
      case 2: t.rig.lowCut = stepf(t.rig.lowCut, d, coarse); break;
      case 3: t.rig.highCut = stepf(t.rig.highCut, d, coarse); break;
      default: t.rig.level = stepf(t.rig.level, d, coarse); break;
    }
    return;
  }
  if (t.engine == AeDrums) { if (k == 0) t.kit = (t.kit + d + ArsonistKits) % ArsonistKits; else t.room = stepf(t.room, d, coarse); return; }
  if (grainsUnit(t, unit)) { float &v = t.grain[size_t(std::clamp(k, 0, ArsGrains - 1))]; v = stepf(v, d, coarse); return; }
  if (synth(t)) {
    if (k == 1) { t.synthSeed = hashMix(t.synthSeed, uint32_t(d + 7)); return; }
    const int n = t.engine == AeObrador ? obradorFamilies() : t.engine == AeVap ? arsVapRecipes() : std::max(1, granola_synth_recipes());
    t.recipe = (t.recipe + d + n) % n;
    return;
  }
  if (t.engine == AeFmDrums) { t.synthSeed = hashMix(t.synthSeed, uint32_t(d + 11)); return; }   // another kit
  if (t.engine == AeOff) return;
  t.recipe = (t.recipe + d + ArsOrchestras) % ArsOrchestras;
}

void arsUnitDraw(ArsonistState &s, int track, int unit, uint32_t seed) {
  ArsTrack &t = s.track[size_t(track)];
  const int role = t.engine == AeBass ? RrBass : t.engine == AeLead ? RrLead : synth(t) ? RrSynth : RrRhythm;
  int p = pedalOf(t, unit);
  if (p >= 0) {
    RigPedal &pd = t.rig.pedal[size_t(p)];
    if (pd.kind == RpNone) { RigPatch fresh = rigDraw(role, arsTrackStyle(s, track), seed); for (auto &x : fresh.pedal) if (x.kind != RpNone) { pd = x; break; } }
    else rigDrawPedal(pd, role, arsTrackStyle(s, track), seed);
    return;
  }
  if (guitar(t)) {   // the amp or the cabinet of a fresh rig, the pedals kept
    RigPatch fresh = rigDraw(role, arsTrackStyle(s, track), seed);
    if (unit == AuAmp) { t.rig.amp = fresh.amp; t.rig.tube = fresh.tube; t.rig.stack = fresh.stack; t.rig.ampKnob = fresh.ampKnob; }
    else { t.rig.cab = fresh.cab; t.rig.cabMix = fresh.cabMix; t.rig.lowCut = fresh.lowCut; t.rig.highCut = fresh.highCut; }
    return;
  }
  if (grainsUnit(t, unit)) { arsDrawGrains(s, track, seed); return; }   // the cloud drawn anew, as the genre likes it
  // The engine's own panel: its sound drawn anew (the rig kept, and the play mode).
  RigPatch keep = t.rig;const bool keepMode = t.granular;const auto keepGrain = t.grain;
  const ArsTrack lfos = t;   // (the LFOS kept too: the voice is drawn, not the member)
  arsDrawSound(s, track, seed);
  if (synth(t)) { t.rig = keep; t.granular = keepMode; t.grain = keepGrain; }
  t.lfo = lfos.lfo;t.lfoDiv = lfos.lfoDiv;t.mod = lfos.mod;t.lfoOff = lfos.lfoOff;
}

// ------------------------------------------------------------------------------------------------ LFOS
// The knobs an LFO moves on each pedal (TS9's DRIVE and TONE, an EQ's four bands ...): its effect, never its LEVEL,
// VOLUME or OUTPUT (the leveller's), a modulation pedal's RATE (an LFO on an LFO), a gate's THRESHOLD or RELEASE.
uint8_t arsPedalMovable(int kind) {
  switch (kind) {
    case RpBoost: case RpDs1: case RpFuzz: case RpOverdrive: return 0x3;   // DRIVE TONE; DIST TONE; FUZZ SUSTAIN; DRIVE MIX
    case RpDistPlus: case RpMuff: case RpTreble: case RpScream: case RpTight: return 0x1;   // DIST; TONE; BOOST; SCREAM; CUT
    case RpEq: return 0xf;
    case RpChorus: return 0x6;    // DEPTH MIX
    case RpFlanger: return 0xe;   // DEPTH FEEDBACK MIX
    default: return 0;            // EMPTY, NOISE GATE
  }
}
bool arsLfoDestValid(const ArsTrack &t, int d) {
  if (t.engine == AeOff || d < 0 || d >= ArsLfoDests) return false;
  if (d == AlPan || d == AlDelay || d == AlReverb) return true;
  if (d == AlWidth) return ((t.engine == AeRhythm || t.engine == AeLead) && t.doubled) || grains(t);   // (where WIDTH acts)
  if (d == AlRoom) return t.engine == AeDrums;
  if (d >= AlAmpGain && d <= AlHighCut) {
    if (!guitar(t)) return false;
    if (d == AlAmpGain || d == AlAmpDrive || d == AlAmpTreble) return t.rig.amp != RaNone;
    if (d == AlAmpBass || d == AlAmpMiddle) return t.rig.amp == RaTube;   // (the tone stack's)
    return true;
  }
  if (d >= AlPedal1 && d <= AlPedal6) return (guitar(t) || synth(t)) && arsPedalMovable(t.rig.pedal[size_t(d - AlPedal1)].kind) != 0;
  if (d >= AlHvFeedback && d <= AlHvDrive) return t.engine == AeHive;
  if (d >= AlObCutoff && d <= AlObDrive) return t.engine == AeObrador;
  if (d >= AlVpCutoff && d <= AlVpNoise) return t.engine == AeVap;
  if (d >= AlGrPosition && d <= AlGrDry) return grains(t);
  return false;
}
int arsLfoDests(const ArsTrack &t, std::array<int, ArsLfoDests> &out) {
  // (the page's order: the engine's own sound first, then the cloud, the rig, the mix)
  static const int Order[ArsLfoDests] = {
      AlHvFeedback, AlHvModA, AlHvModB, AlHvModDecay, AlHvXY, AlHvWave, AlHvAnimate, AlHvNoise, AlHvBlend, AlHvCutoff, AlHvResonance,
      AlHvFilterEnv, AlHvDecay, AlHvRelease, AlHvDrive,
      AlObCutoff, AlObResonance, AlObMorph, AlObFilterEnv, AlObPw1, AlObPw2, AlObPwm, AlObNoise, AlObDrive,
      AlVpCutoff, AlVpShape1, AlVpShape2, AlVpPw1, AlVpPw2, AlVpMix, AlVpNoise,
      AlGrPosition, AlGrSize, AlGrDensity, AlGrSpray, AlGrShape, AlGrHarmony, AlGrDry,
      AlPedal1, AlPedal1 + 1, AlPedal1 + 2, AlPedal1 + 3, AlPedal1 + 4, AlPedal6,
      AlAmpGain, AlAmpDrive, AlAmpBass, AlAmpMiddle, AlAmpTreble, AlAmpPresence, AlCabMix, AlLowCut, AlHighCut,
      AlRoom, AlPan, AlWidth, AlDelay, AlReverb};
  int n = 0;
  for (int d : Order) if (arsLfoDestValid(t, d)) out[size_t(n++)] = d;
  return n;
}
std::string arsLfoDestName(const ArsTrack &t, int d) {
  static const char *const N[ArsLfoDests] = {
      "PAN", "WIDTH", "DELAY SEND", "REVERB SEND", "ROOM",
      "GAIN", "DRIVE", "BASS", "MIDDLE", "TREBLE", "PRESENCE", "CAB MIX", "LOW CUT", "HIGH CUT",
      "", "", "", "", "", "",
      "FEEDBACK", "MOD A", "MOD B", "MOD DECAY", "X / Y", "WAVE", "ANIMATE", "NOISE", "BLEND", "CUTOFF", "RESONANCE", "FILTER ENV", "DECAY", "RELEASE", "DRIVE",
      "CUTOFF", "RESONANCE", "MORPH", "FILTER ENV", "PW 1", "PW 2", "PWM", "NOISE", "DRIVE",
      "CUTOFF", "SHAPE 1", "SHAPE 2", "PW 1", "PW 2", "MIX", "NOISE",
      "POSITION", "SIZE", "DENSITY", "SPRAY", "GRAIN SHAPE", "HARMONY", "DRY"};
  if (d >= AlPedal1 && d <= AlPedal6) {   // a pedal's row: the pedal (its slot when the board has two of a kind)
    const int k = d - AlPedal1, kind = t.rig.pedal[size_t(k)].kind;
    int same = 0;for (const auto &p : t.rig.pedal) same += p.kind == kind;
    return same > 1 ? std::string(rigPedalName(kind)) + " " + std::to_string(k + 1) : std::string(rigPedalName(kind));
  }
  return d >= 0 && d < ArsLfoDests ? N[d] : "";
}
bool ArsTrack::hasLfos() const {
  for (int d = 0; d < ArsLfoDests; ++d) for (int k = 0; k < ArsLfos; ++k) if (lfo[size_t(k)].shape != GLfoOff && mod[size_t(d)][size_t(k)] != 0) return true;
  return false;
}
bool ArsTrack::modulates(int d) const {
  if (d < 0 || d >= ArsLfoDests || lfoOff) return false;
  for (int k = 0; k < ArsLfos; ++k) if (lfo[size_t(k)].shape != GLfoOff && mod[size_t(d)][size_t(k)] != 0) return true;
  return false;
}
namespace {
float lfoUnit(uint32_t &seed) { return float(randomNext(seed) >> 8) * (1.f / 16777216.f); }
// GRANOLA's die, on a member: two to four LFOs running (every routed one kept running), mostly slow, their RATE the
// nearest division of the tempo (at 120 BPM, as DRUMATIC's); then two to six routes, each onto its own destination
// of the member's, from a running LFO, 15 .. 70 % (RESONANCE 40, the cloud's POSITION 30), a third of them negative.
void drawShapes(ArsTrack &t, uint32_t &seed) {
  int routed = 0;
  for (int d = 0; d < ArsLfoDests; ++d) for (int k = 0; k < ArsLfos; ++k) if (t.mod[size_t(d)][size_t(k)]) routed |= 1 << k;
  const int running = 2 + int(randomNext(seed) % 3);
  for (int k = 0; k < ArsLfos; ++k) {
    auto &l = t.lfo[size_t(k)];
    const bool on = k < running || (routed >> k & 1);
    l.shape = on ? uint8_t(GLfoSine + randomNext(seed) % (GranolaLfoShapes - GLfoSine)) : uint8_t(GLfoOff);
    l.rate = GranolaRateMin * std::pow(GranolaRateMax / GranolaRateMin, std::pow(lfoUnit(seed), 1.6f));
    l.phase = std::round(lfoUnit(seed) * 20) / 20;
    t.lfoDiv[size_t(k)] = uint8_t(holosSyncOfHz(l.rate));
  }
}
void drawRoutes(ArsTrack &t, uint32_t &seed) {
  t.mod = ArsLfoMatrix{};
  std::array<int, ArsLfoDests> dests{};
  const int n = arsLfoDests(t, dests);
  if (!n) return;
  int from[ArsLfos], m = 0;
  for (int k = 0; k < ArsLfos; ++k) if (t.lfo[size_t(k)].shape != GLfoOff) from[m++] = k;
  if (!m) for (int k = 0; k < ArsLfos; ++k) from[m++] = k;
  const int routes = std::min(n, 2 + int(randomNext(seed) % 5));
  for (int r = 0; r < routes; ++r) {
    int dest = dests[size_t(randomNext(seed) % uint32_t(n))];
    for (int tries = 0; tries < 20; ++tries) {   // a destination nothing moves yet
      bool used = false;for (auto a : t.mod[size_t(dest)]) used |= a != 0;
      if (!used) break;
      dest = dests[size_t(randomNext(seed) % uint32_t(n))];
    }
    const int lfo = from[randomNext(seed) % uint32_t(m)];
    const float most = dest == AlGrPosition ? 30 : dest == AlHvResonance || dest == AlObResonance ? 40 : 70;
    int amount = int(std::lround((15 + (most - 15) * lfoUnit(seed)) / 5)) * 5;
    if (lfoUnit(seed) < .3f) amount = -amount;
    t.mod[size_t(dest)][size_t(lfo)] = int8_t(amount);
  }
}
} // namespace
void arsRandomizeLfos(ArsTrack &t, uint32_t &seed) { t.lfoOff = false; t.mod = ArsLfoMatrix{}; drawShapes(t, seed); drawRoutes(t, seed); }
void arsRandomizeLfoShapes(ArsTrack &t, uint32_t &seed) { t.lfoOff = false; drawShapes(t, seed); }
void arsRandomizeLfoRoutes(ArsTrack &t, uint32_t &seed) { t.lfoOff = false; drawRoutes(t, seed); }
void arsClearLfos(ArsTrack &t) { t.lfo = {}; t.lfoDiv = {{2, 2, 2, 2}}; t.mod = ArsLfoMatrix{}; t.lfoOff = false; }

// ------------------------------------------------------------------------------------------------ TRACK SETTINGS
const char *arsSettingName(int k) {
  static const char *const n[] = {"ENGINE", "PLAY MODE", "CLOCK", "TIGHT", "DYNAMICS", "PALM MUTE", "DOUBLED", "LEVEL", "PAN", "WIDTH", "DELAY SEND", "REVERB SEND", "OUT"};
  return n[std::clamp(k, 0, ArsSettings - 1)];
}
const char *arsTrackTabName(int tab) { static const char *n[] = {"PLAY", "MIX"}; return n[std::clamp(tab, 0, ArsTrackTabs - 1)]; }
int arsSettingRows(const ArsTrack &t, int tab, int *rows) {
  int n = 0;
  for (int k = 0; k < ArsSettings; ++k) if (arsSettingTab(k) == tab && arsSettingShown(t, k)) rows[n++] = k;
  return n;
}
bool arsSettingShown(const ArsTrack &t, int k) {
  if (t.engine == AeOff) return k == AsEngine;
  if (k == AsPlay) return t.engine == AeObrador || t.engine == AeHive;
  if (k == AsMute) return t.engine == AeRhythm || t.engine == AeLead || t.engine == AeBass;
  if (k == AsDouble) return t.engine == AeRhythm || t.engine == AeLead;
  if (k == AsTight || k == AsDynamics) return t.engine != AeObrador && t.engine != AeHive && t.engine != AeOrchestra && t.engine != AeVap && t.engine != AeFmDrums;
  if (k == AsWidth) return t.engine != AeFmDrums;
  return true;
}
std::string arsSettingText(const ArsTrack &t, int k) {
  switch (k) {
    case AsEngine: return arsonistEngineName(t.engine);
    case AsPlay: return t.granular ? "GRANULAR" : "LINEAR";
    case AsClock: return arsClockName(t.clock);
    case AsTight: return pct(t.tightness);
    case AsDynamics: return pct(t.dynamics);
    case AsMute: return pct(t.mute);
    case AsDouble: return t.doubled ? "TWO GUITARS" : "ONE GUITAR";
    case AsLevel: return pct(t.level);
    case AsPan: { int v = int(std::lround(t.pan * 100)); return v == 0 ? "CENTRE" : (v < 0 ? "L " : "R ") + std::to_string(std::abs(v)); }
    case AsWidth: return pct(t.width);
    case AsDelay: return pct(t.delay);
    case AsOut: return trackOutName(t.out);
    default: return pct(t.reverb);
  }
}
float arsSettingBar(const ArsTrack &t, int k) {
  switch (k) {
    case AsTight: return t.tightness; case AsDynamics: return t.dynamics; case AsMute: return t.mute; case AsLevel: return t.level;
    case AsPan: return 0.5f + 0.5f * t.pan; case AsWidth: return t.width; case AsDelay: return t.delay; case AsReverb: return t.reverb;
    default: return -1.f;
  }
}
void arsSettingStep(ArsTrack &t, int k, int d, bool coarse) {
  switch (k) {
    case AsTight: t.tightness = stepf(t.tightness, d, coarse); break;
    case AsDynamics: t.dynamics = stepf(t.dynamics, d, coarse); break;
    case AsMute: t.mute = stepf(t.mute, d, coarse); break;
    case AsDouble: t.doubled = d > 0; break;
    case AsPlay: t.granular = d > 0; break;
    case AsClock: t.clock = std::clamp(t.clock + d, 0, ArsClocks - 1); break;
    case AsLevel: t.level = stepf(t.level, d, coarse); break;
    case AsPan: t.pan = std::clamp(std::round((t.pan + d * (coarse ? 0.2f : 0.05f)) * 100) / 100, -1.f, 1.f); break;
    case AsWidth: t.width = stepf(t.width, d, coarse); break;
    case AsDelay: t.delay = stepf(t.delay, d, coarse); break;
    case AsReverb: t.reverb = stepf(t.reverb, d, coarse); break;
    default: break;   // (ENGINE: the editor, it redraws the parts)
  }
}

// ------------------------------------------------------------------------------------------------ SESSION SETTINGS
const char *arsSettingsTabName(int t) { static const char *const n[] = {"STYLE", "KEY", "SONG", "DELAY", "REVERB", "COMP", "SPEAKERS", "CREDITS"}; return n[std::clamp(t, 0, ArsSettingsTabs - 1)]; }
int arsSettingsTabFields(int t) { static const int n[] = {2, 2, 5, 4, 6, 7, 1, 1}; return n[std::clamp(t, 0, ArsSettingsTabs - 1)]; }
int arsSettingsTabField(int t, int row) {
  static const int f[ArsSettingsTabs][7] = {{AxsGenre, AxsStyle}, {AxsRoot, AxsScale}, {AxsMode, AxsTuning, AxsTempo, AxsLoop, AxsMaster},
                                            {AxsDelayTime, AxsDelayFeedback, AxsDelayTone, AxsDelayLevel},
                                            {AxsReverbDecay, AxsReverbPredelay, AxsReverbWidth, AxsReverbLow, AxsReverbHigh, AxsReverbLevel},
                                            {AxsCompOn, AxsCompProfile, AxsCompThreshold, AxsCompRatio, AxsCompAttack, AxsCompRelease, AxsCompMakeup}, {AxsCredits}, {AxsCredits}};
  t = std::clamp(t, 0, ArsSettingsTabs - 1);
  return f[t][std::clamp(row, 0, arsSettingsTabFields(t) - 1)];
}
const char *arsSessionSettingName(int k) {
  static const char *const n[] = {"GENRE", "STYLE", "ROOT", "SCALE", "TUNING", "TEMPO", "SONG END", "MASTER", "CREDITS"};
  if (k >= AxsDelayTime && k <= AxsDelayLevel) return granolaSettingsFieldName(GtDelay, k - AxsDelayTime);
  if (k >= AxsReverbDecay && k <= AxsReverbLevel) return granolaSettingsFieldName(GtReverb, k - AxsReverbDecay);
  if (k >= AxsCompOn && k <= AxsCompMakeup) return granolaSettingsFieldName(GtCompressor, k - AxsCompOn);
  if (k == AxsMode) return "MODE";
  return n[std::clamp(k, 0, int(AxsCredits))];
}
const char *arsonistRootName(int r) {
  static const char *const n[] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
  return n[((r % 12) + 12) % 12];
}
std::string arsSessionSettingText(const ArsonistState &s, int k) {
  if (k >= AxsDelayTime && k <= AxsDelayLevel) return granolaFxValue(s.fx, GtDelay, k - AxsDelayTime);
  if (k >= AxsReverbDecay && k <= AxsReverbLevel) return granolaFxValue(s.fx, GtReverb, k - AxsReverbDecay);
  if (k >= AxsCompOn && k <= AxsCompMakeup) return granolaFxValue(s.fx, GtCompressor, k - AxsCompOn, ChArsonist);
  switch (k) {
    case AxsMode: return s.manual() ? "MANUAL" : "AUTOMATIC";
    case AxsGenre: return s.any >= 2 ? "ANY" : arsonistGenreName(arsonistGenreOf(s.style));
    case AxsStyle: return s.any ? "ANY" : arsonistStyleName(s.style);
    case AxsRoot: return arsonistRootName(s.keyRoot);
    case AxsScale: return scaleName(s.keyScale);
    case AxsTuning: return arsonistTuningName(s.tuning);
    case AxsTempo: { int lo = 999, hi = 0; for (auto &r : s.riff) if (r.drawn) { lo = std::min(lo, r.tempo); hi = std::max(hi, r.tempo); } return hi ? (lo == hi ? std::to_string(lo) : std::to_string(lo) + "-" + std::to_string(hi)) + " BPM" : "-"; }
    case AxsLoop: return s.loop ? "AGAIN" : "STOP";
    case AxsMaster: return pct(s.master);
    default: return "";
  }
}
void arsSessionSettingStep(ArsonistState &s, int k, int d, bool coarse) {
  const uint32_t seed = hashMix(s.seed, uint32_t(s.revision) * 2654435761u + uint32_t(k));
  switch (k) {
    case AxsGenre: {   // the next genre's first style; after the last, ANY (every style of every genre)
      const int at = s.any >= 2 ? ArsonistGenres : arsonistGenreOf(s.style), g = (at + d + ArsonistGenres + 1) % (ArsonistGenres + 1);
      if (g == ArsonistGenres) s.any = 2;
      else { s.any = 0; s.style = arsonistGenreStyle(g, 0); }
      arsRestyle(s, seed);break;
    }
    case AxsStyle: {   // the next style in the genre; after its last, ANY (every style of the genre). (GENRE ANY: ANY.)
      if (s.any >= 2) break;
      const int g = arsonistGenreOf(s.style), n = arsonistGenreStyles(g);
      const int at = s.any ? n : arsonistStyleInGenre(s.style), k = (at + d + n + 1) % (n + 1);
      if (k == n) s.any = 1;
      else { s.any = 0; s.style = arsonistGenreStyle(g, k); }
      arsRestyle(s, seed);break;
    }
    case AxsRoot: arsSetKey(s, (s.keyRoot + d + 12) % 12, s.keyScale); break;
    case AxsScale: arsSetKey(s, s.keyRoot, (s.keyScale + d + Scales) % Scales); break;
    case AxsTuning: {   // the riffs keep their fingering: the key moves with the strings
      const int was = arsonistTuningShift(s.tuning);
      s.tuning = (s.tuning + d + ArsonistTunings) % ArsonistTunings;
      s.keyRoot = ((s.keyRoot + arsonistTuningShift(s.tuning) - was) % 12 + 12) % 12;
      break;
    }
    case AxsTempo: for (auto &r : s.riff) if (r.drawn) r.tempo = std::clamp(r.tempo + d * (coarse ? 10 : 2), 40, 300); break;
    case AxsLoop: s.loop = d > 0; break;
    case AxsMode: s.mode = d > 0 ? 1 : 0; break;
    case AxsMaster: s.master = stepf(s.master, d, coarse); break;
    default:
      if (k >= AxsDelayTime && k <= AxsDelayLevel) granolaFxStep(s.fx, GtDelay, k - AxsDelayTime, d, coarse);
      else if (k >= AxsReverbDecay && k <= AxsReverbLevel) granolaFxStep(s.fx, GtReverb, k - AxsReverbDecay, d, coarse);
      else if (k >= AxsCompOn && k <= AxsCompMakeup) granolaFxStep(s.fx, GtCompressor, k - AxsCompOn, d, coarse, ChArsonist);
      break;
  }
  ++s.revision;
}
const char *arsonistTransitionName(int k) {
  static const char *const n[] = {"STRAIGHT", "FILL", "BREAK", "GUITAR ALONE", "CRASH"};
  return n[std::clamp(k, 0, ArsTransitions - 1)];
}

const char *const ArsonistCredits[] = {
  "CROCELLKIT: CROCELL, JBOSOUND, LARS MULDJORD, CC-BY 4.0",
  "MULDJORDKIT 3: LARS MULDJORD, CC-BY 4.0",
  "DRUM SAMPLES PROVIDED BY DRUMGIZMO.ORG",
  "(THE KITS MIXED TO CLOSE AND ROOM AND TRIMMED)",
  "NAKED DRUMS BY WILKINSON AUDIO, CC-BY 4.0",
  "GUITAR: FREEPATS FSBS DIRECT, CC0",
  "BASS: KARORYFER BLACK AND BLUE, CC0",
  "STRINGS, BRASS, ORGAN: VSCO 2 CE, CC0",
  "CHOIR: MUSESCORE GENERAL, MIT",
  "AMPS AND PEDALS: GUITARIX, GPL",
};
const int ArsonistCreditLines = int(sizeof ArsonistCredits / sizeof *ArsonistCredits);
} // namespace amalthea
