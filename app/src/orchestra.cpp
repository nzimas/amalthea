// ORCHESTRA's session (docs/ORCHESTRA.md): its settings, its SNAPSHOTS, CLARITY's plan, and what it writes into the
// appliances it opens.
#include "orchestra.hpp"
#include "core.hpp"
#include "lifeblood.hpp"
#include "arsonist.hpp"
#include "atomsmash.hpp"
#include "drumatic.hpp"
#include "vault.hpp"
#include "fireflies.hpp"
#include "seance.hpp"
#include "vault_dsp.hpp"
#include "walk.h"
#include <algorithm>
#include <cmath>
#include <numeric>
#include <utility>
namespace amalthea {
int64_t orchestraBarFrames(int tempo) { return int64_t(std::llround(4 * 60.0 * 44100 / std::max(1, tempo))); }
int64_t orchestraTakeFrames(int tempo, const OrchestraMeasure &m, int bars) { return int64_t(std::llround(double(orchestraBarFrames(tempo)) * m.sixteenths / 16 * bars)); }
int orchestraBarsMax(int tempo, const OrchestraMeasure &m) { return std::max(1, int(OrchestraTakeSeconds * 44100 / (double(orchestraBarFrames(tempo)) * m.sixteenths / 16))); }

// ---------------------------------------------------------------- how long a sequence is
OrchestraMeasure orchestraMeasureOf(double cycle, int steps, double part, int partSteps) {
  const auto whole = [](double x) { return x > .5 && std::fabs(x - std::round(x)) < 1e-4; };
  if (cycle <= 0) return {};
  if (whole(16 / cycle)) return {};                                       // (a bar holds it, once or more)
  if (whole(cycle / 16)) return {16, 16, int(std::lround(cycle / 16))};
  if (part > 0 && whole(cycle / part)) return {partSteps, part, int(std::lround(cycle / part))};   // (a metre: 7/8 is 14)
  while (cycle < 8) { cycle *= 2;steps *= 2; }                            // (a few steps: some rounds of them)
  return {steps, cycle, 1};
}
namespace {
// HOLOS in GRANOLA keeps a tempo of its own.
OrchestraMeasure holosMeasure(const HolosPatch &h, int tempo) {
  const auto &q = h.unit[HuSeq];const double pace = tempo / (30. + 170. * q.v[0] / double(HolosPMax));
  const int n = q.kind == HkTuring ? 2 + q.v[4] : q.kind == HkEuclid ? 3 + q.v[4] : 0;
  return orchestraMeasureOf(n * pace, n);
}
OrchestraMeasure knossosMeasure(const KnossosPatch &p, int tempo) {
  if (p.cable[KiClock1] >= 0 || p.cable[KiClock2] >= 0 || p.cable[KiReset] >= 0) return {};   // (clocked by something else than TEMPO)
  const int a = p.length(0), b = p.length(1), both = std::lcm(a, b), n = p.choice(KnChain) ? a + b : both <= 64 ? both : a;
  return orchestraMeasureOf(n * (p.choice(KnSync) ? knossosStepBeats(p.v[KnTempo]) * 4 : tempo / 15. / knossosFreeHz(p.v[KnTempo])), n);
}
OrchestraMeasure drumaticMeasure(const DrumaticRow &r) {
  const double clock = drumaticClockRatio(r.clock);const auto walks = [&](int n) { return amalthea_walk_period(std::clamp(r.direction, 0, DrumaticDirections - 1), n); };
  int n = 0;double by = 1;
  switch (r.engine) {
    case DeBdsm: n = bdsmLoopLength(r.bd);if (n) n = walks(n);by = bdsmTempoRatio(r.bd.v[BpTempo]);break;
    case DeGleetch: n = walks(gleetchLength(r.gl));by = gleetchClockRatio(r.gl.v[GpClock]);break;
    case DeByteme: n = walks(byteLength(r.bt));by = clock;break;
    case DeMekanos: n = mekanosLength(r.mk);by = mekanosClockRatio(r.mk.v[MpClock]);break;
    case DeMorphine: n = walks(morphineLength(r.mo));by = morphineClockRatio(r.mo.v[MqClock]);break;
    case DeThrifty: n = r.direction ? walks(thriftyLongest(r.th)) : thriftyWhole(r.th);by = thriftyClockRatio(r.th.v[TqClock]);break;
    case DeNeural: n = 16 * neuralResetBars(r.ne.reset);break;
    default: {
      const auto &q = r.hol.unit[HuSeq];
      if (q.kind == HkPattern) { n = walks(std::clamp(3 + q.v[1], 3, HolosPatternMax));by = clock / holosDivisionSteps(q.v[0]); }
    }
  }
  return orchestraMeasureOf(n / by, n);
}
}
OrchestraMeasure orchestraMeasure(const Editor &e, int kind) {
  if (!e.orchestra || !e.parliament) return {};
  const auto &p = *e.parliament;const int tempo = e.orchestra->tempo;int i = -1;
  for (auto &q : p.seat) if (q.kind == kind) i = q.index;
  if (i < 0) return {};
  OrchestraMeasure m;
  switch (kind) {
    case PkTracker: { const auto &t = e.project.tracks[size_t(i)];const int n = amalthea_walk_period(columnDirection(t, 0), columnLength(t, 0));m = orchestraMeasureOf(n / clockRate(columnClock(t, 0)), n);break; }
    case PkDrumatic: if (p.drumatic) m = drumaticMeasure(p.drumatic->row[size_t(i)]);break;
    case PkGranola:
      if (p.granola) {
        const auto &t = p.granola->track[size_t(i)];
        if (t.holos) m = holosMeasure(t.hol, tempo);
        else if (t.knossos) m = knossosMeasure(t.kno, tempo);
        else if (t.atom) { const int n = 4 * (t.atm.v[AvBeats] / 2 + 1) * (t.atm.v[AvSteps] / 2 + 1);m = orchestraMeasureOf(n, n); }
      }
      break;
    case PkArsonist:
      if (p.arsonist) {
        const auto &a = *p.arsonist;const auto &rf = a.riff[size_t(std::clamp(int(a.song[0].riff), 0, ArsonistRiffs - 1))];const double f = arsClockFactor(a.track[size_t(i)].clock);
        m = orchestraMeasureOf(rf.steps() / f, rf.steps(), rf.bar() / f, rf.bar());
      }
      break;
    case PkVault:
      if (const auto &a = p.vault[size_t(i)]; a && a->patch.machine >= 0) {
        if (a->seq.on) m = orchestraMeasureOf(a->seq.length * 4 / vaultSeqStepsPerBeat(a->seq.clock), a->seq.length);
        else { const int n = int(vaultPhrase(a->patch.machine, a->patch.recipe).length);m = orchestraMeasureOf(n, n); }
      }
      break;
    case PkFireflies:   // (one breath of the group, or a round of it when it does not breathe; free of the clock it has no measure)
      if (const auto &a = p.fireflies[size_t(i)]; a && a->clock) {
        const auto &q = a->patch;const double n = q.breath > .02f && std::fabs(q.pull) > .02f ? 16. * PulseBars[q.bars] : 4. * double(pulseBeatsOf(q.beats));
        m = orchestraMeasureOf(n, std::max(1, int(n)));
      }
      break;
    default: break;   // (ATTIC, PLEXUS, UNIVERSE and SEANCE have no one sequence)
  }
  return m.sixteenths * orchestraBarFrames(tempo) / 16 > OrchestraTakeSeconds * 44100 ? OrchestraMeasure{} : m;
}

// ---------------------------------------------------------------- SESSION SETTINGS
namespace {
int fxTab(int tab) { return tab == OtDelay ? GtDelay : tab == OtReverb ? GtReverb : GtCompressor; }
bool fxTabbed(int tab) { return tab == OtDelay || tab == OtReverb || tab == OtComp; }
}
int orchestraSettingsFields(int tab) { return tab == OtTempo ? 3 : fxTabbed(tab) ? granolaSettingsFields(fxTab(tab)) : 1; }
const char *orchestraSettingsTabName(int tab) {
  static const char *n[] = {"TEMPO", "DELAY", "REVERB", "COMP", "MIX", "SPKR"};
  static_assert(sizeof n / sizeof *n == OrchestraSettingsTabs, "a name for every tab");
  return n[std::clamp(tab, 0, OrchestraSettingsTabs - 1)];
}
const char *orchestraSettingsFieldName(int tab, int f) {
  static const char *t[] = {"TEMPO", "ROOT", "SCALE"};
  if (tab == OtTempo) return t[std::clamp(f, 0, 2)];
  if (tab == OtMix) return "CLARITY";
  return fxTabbed(tab) ? parliamentSettingsFieldName(tab == OtDelay ? PtDelay : tab == OtReverb ? PtReverb : PtComp, f) : "";
}
std::string orchestraSettingsValue(const OrchestraState &s, int tab, int f) {
  if (tab == OtTempo) return f == 0 ? std::to_string(s.tempo) : f == 1 ? std::string(granolaRootName(s.root)) : std::string(scaleName(s.scale));
  if (tab == OtMix) return s.clarity ? std::to_string(s.clarity) : "OFF";
  return fxTabbed(tab) ? granolaFxValue(s.fx, fxTab(tab), f, ChOrchestra) : "";
}
float orchestraSettingsBar(const OrchestraState &s, int tab, int f) { return tab == OtMix ? s.clarity * .01f : fxTabbed(tab) ? granolaFxBar(s.fx, fxTab(tab), f) : -1; }
bool orchestraSettingsLocked(const OrchestraState &s, int tab, int f) { return tab == OtTempo && (f == 0 ? s.recording() : s.locked()); }
bool orchestraFits(const OrchestraState &s, int k) { const auto *l = s.loopOf(k);return l && s.seat[size_t(k)].play.fit && l->tempo != s.tempo; }
bool orchestraSettingsStep(OrchestraState &s, int tab, int f, int d, bool coarse) {
  if (orchestraSettingsLocked(s, tab, f)) return false;
  if (tab == OtTempo) {
    if (f == 0) { s.tempo = std::clamp(s.tempo + d * (coarse ? 10 : 1), ParliamentTempoMin, ParliamentTempoMax); }
    else if (f == 1) s.root = (s.root + d + 12) % 12;
    else s.scale = (s.scale + d + Scales) % Scales;
  } else if (tab == OtMix) s.clarity = std::clamp(s.clarity + d * (coarse ? 10 : 1), 0, 100);
  else if (fxTabbed(tab)) granolaFxStep(s.fx, fxTab(tab), f, d, coarse, ChOrchestra);
  return true;
}
const char *orchestraStripName(int f) { static const char *n[] = {"LEVEL", "PAN", "DELAY", "REVERB", "OUT"};return n[std::clamp(f, 0, OrchestraStripFields - 1)]; }
std::string orchestraStripValue(const OrchestraSeat &q, int f) {
  auto percent = [](float v) { return std::to_string(int(std::lround(v * 100))) + "%"; };
  switch (f) {
    case OsLevel: return percent(q.level);
    case OsPan: { const int p = int(std::lround(q.pan * 100));return p ? (p < 0 ? "L " : "R ") + std::to_string(std::abs(p)) : "CENTRE"; }
    case OsDelay: return percent(q.delay);
    case OsReverb: return percent(q.reverb);
    default: return trackOutName(q.out);
  }
}

// ---------------------------------------------------------------- CLARITY
// Mud is what many loops have in common: their low end, and the band above it (200 to 500 Hz) where every instrument
// has body. The low end belongs to the loop that has most of it as mixed; the next keeps nearly all of its own (a
// kick beside a bass), the rest step back. Above it, each loop but the fullest gives a little for every loop there is.
void orchestraClear(const OrchestraState &s, std::array<OrchestraRoom, OrchestraSeatsMax> &room) {
  room.fill({});
  if (s.clarity <= 0) return;
  const float amount = s.clarity * .01f;
  struct Heard { int seat;float low, mid, all; };
  std::vector<Heard> h;
  for (int k = 0; k < s.seats(); ++k) {
    const auto *l = s.loopOf(k);const auto &q = s.seat[size_t(k)];
    if (!l || !q.playing || q.level <= .005f || l->all <= 0) continue;
    const float g = q.level / .8f * (q.level / .8f);
    h.push_back({k, l->low * g, l->mid * g, l->all * g});
  }
  if (h.size() < 2) return;
  std::sort(h.begin(), h.end(), [](const Heard &a, const Heard &b) { return a.low != b.low ? a.low > b.low : a.seat < b.seat; });
  const float most = h[0].low;
  for (size_t i = 1; i < h.size(); ++i) {
    float cut;
    if (h[i].low < h[i].all * .02f) cut = 9;   // (no low end of its own to speak of: rumble, and nobody misses it)
    else {
      const float below = 10 * std::log10(std::max(most, 1e-12f) / std::max(h[i].low, 1e-12f));
      cut = i == 1 ? 2.5f : std::min(9.f, 5 + .3f * below);
    }
    room[size_t(h[i].seat)].low = -cut * amount;
  }
  float sum = 0, top = 0;int fullest = -1;
  for (auto &x : h) { sum += x.mid;if (x.mid > top) { top = x.mid;fullest = x.seat; } }
  if (top <= 0) return;
  const float crowd = 10 * std::log10(sum / top);   // dB the others add to the fullest one
  for (auto &x : h) if (x.seat != fullest) room[size_t(x.seat)].mid = -std::min(4.5f, crowd * .7f) * amount;
}

// ---------------------------------------------------------------- the booth
void orchestraSync(Editor &e) {
  if (!e.orchestra || !e.parliament) return;
  auto &s = *e.orchestra;auto &p = *e.parliament;
  bool moved = p.tempo != s.tempo || p.root != s.root || p.scale != s.scale;
  p.tempo = s.tempo;p.root = s.root;p.scale = s.scale;
  for (auto &q : p.seat) {
    const bool on = q.kind != PkEmpty && s.client[size_t(q.kind)].on;
    if (q.playing != on) { q.playing = on;moved = true; }
    q.level = .8f;q.out = 0;
  }
  if (moved) ++p.revision;
  parliamentSync(e);
}

// ---------------------------------------------------------------- SNAPSHOTS
void orchestraStoreSnapshot(Editor &e, int slot) {
  if (!e.orchestra || slot < 0 || slot >= OrchestraSnapshots) return;
  auto &s = *e.orchestra;auto &n = s.snapshots[size_t(slot)];
  n.seat = s.seat;n.tempo = s.tempo;n.root = s.root;n.scale = s.scale;n.clarity = s.clarity;n.fx = s.fx;n.lifeblood = s.lifeblood;
  n.network = e.orchestraLifeblood ? std::make_shared<const LifebloodState>(lifebloodState(*e.orchestraLifeblood)) : nullptr;
  s.stored[size_t(slot)] = true;s.activeSnapshot = slot;
}
// The machine as it was stored, PLAY included. The audio starts and stops the seats on the bar line that follows.
bool orchestraRecallSnapshot(Editor &e, int slot) {
  if (!e.orchestra || slot < 0 || slot >= OrchestraSnapshots || !e.orchestra->stored[size_t(slot)]) return false;
  auto &s = *e.orchestra;const auto n = std::as_const(s.snapshots)[size_t(slot)];
  s.cuedSnapshot = -1;
  s.seat = n.seat;s.tempo = n.tempo;s.root = n.root;s.scale = n.scale;s.clarity = n.clarity;s.fx = n.fx;s.lifeblood = n.lifeblood;
  s.selected = std::clamp(s.selected, 0, std::max(0, s.seats() - 1));
  if (e.orchestraLifeblood && n.network) {
    lifebloodApply(*e.orchestraLifeblood, *n.network);e.orchestraLifeblood->network.generation = ++e.lbGeneration;
    if (!e.orchestraLifeblood->network.live(e.lbVertex)) e.lbVertex = LifebloodOut;
  }
  s.activeSnapshot = slot;++s.revision;++e.revision;
  orchestraSync(e);
  return true;
}
bool orchestraTick(Editor &e) {
  if (!e.orchestra) return false;
  auto &s = *e.orchestra;
  if (s.cuedSnapshot < 0) return false;
  if (s.recording() && std::as_const(s.snapshots)[size_t(s.cuedSnapshot)].tempo != s.tempo) return false;   // (a take keeps its tempo: after it)
  if (s.running) {
    constexpr double Lookahead = .12;   // seconds before the bar: the audio knows of it in time, and not a bar early
    const double left = (std::floor(s.beat / 4 + 1e-9) + 1) * 4 - s.beat;
    if (left * 60 / std::max(1, s.tempo) > Lookahead) return false;
  }
  return orchestraRecallSnapshot(e, s.cuedSnapshot);
}
} // namespace amalthea
