// DRUMATIC's state: the rows' draws, ROW SETTINGS, SESSION SETTINGS, the SNAPSHOTS (drumatic.hpp).
#include "drumatic.hpp"
#include <utility>
#include "core.hpp"
#include "rhythm_shape.hpp"
#include "lifeblood.hpp"
#include "walk.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
namespace amalthea {
namespace {
std::string number(const char *format, double v) { char b[32]; std::snprintf(b, sizeof b, format, v); return b; }
void named(DrumaticRow &r) { r.name = holosNameOf(r.hol); }
bool seqPattern(const DrumaticRow &r) { return r.hol.unit[HuSeq].kind == HkPattern; }
std::string followText(const DrumaticRow &r) { return r.hol.unit[HuSeq].kind == HkFollow ? "FOLLOWS " + std::to_string(1 + r.hol.unit[HuSeq].v[0]) : std::string("-"); }
}

// (The REVERB send starts dry: the performer adds it to taste. A new draw keeps it.)
DrumaticRow::DrumaticRow() { reverb = 0; delay = 0; width = .6f; filter = GfOff; cutoff = .7f; resonance = .2f; }

// ---------------------------------------------------------------- the draws
const char *drumaticEngineName(int e) { return e == DeBdsm ? "BDSM" : e == DeGleetch ? "GLEETCH" : e == DeNeural ? "NEURAL" : e == DeByteme ? "BYTEME" : e == DeMekanos ? "MEKANOS" : e == DeMorphine ? "MORPHINE" : e == DeThrifty ? "THRIFTY" : "HOLOS"; }
std::string drumaticRowName(const DrumaticRow &r) {
  if (r.engine == DeBdsm) return r.bd.seed ? bdsmRecipeName(r.bd.recipe) : "-";
  if (r.engine == DeGleetch) return r.gl.seed ? gleetchRecipeName(r.gl.recipe) : "-";
  if (r.engine == DeNeural) return r.ne.seed ? neuralRecipeName(r.ne.recipe) : "-";
  if (r.engine == DeByteme) return r.bt.seed ? byteRecipeName(r.bt.recipe) : "-";
  if (r.engine == DeMekanos) return r.mk.seed ? mekanosRecipeName(r.mk.recipe) : "-";
  if (r.engine == DeMorphine) return r.mo.seed ? morphineRecipeName(r.mo.recipe) : "-";
  if (r.engine == DeThrifty) return r.th.seed ? thriftyRecipeName(r.th.recipe) : "-";
  return r.name;
}
std::string drumaticMacroName(const DrumaticRow &r, int m) {
  switch (r.engine) {
  case DeBdsm: return bdsmMacroName(m);
  case DeGleetch: return gleetchMacroName(m);
  case DeNeural: return neuralMacroName(m);
  case DeByteme: return byteMacroName(m);
  case DeMekanos: return mekanosMacroName(m);
  case DeMorphine: return morphineMacroName(m);
  case DeThrifty: return thriftyMacroName(m);
  default: return holosMacroName(r.hol, m);
  }
}
int drumaticRowRole(const DrumaticRow &r) {
  switch (r.engine) {
  case DeBdsm: return bdsmRecipeRole(r.bd.recipe);
  case DeGleetch: return gleetchRecipeRole(r.gl.recipe);
  case DeNeural: return DrumKick;   // (a whole kit: its kick keeps the bar's first beat)
  case DeByteme: return byteRecipeRole(r.bt.recipe);
  case DeMekanos: return mekanosRecipeRole(r.mk.recipe);
  case DeMorphine: return morphineRecipeRole(r.mo.recipe);
  case DeThrifty: return thriftyRecipeRole(r.th.recipe);
  default: return r.hol.unit[HuVoice].kind == HkKick ? int(DrumKick) : int(DrumPerc);
  }
}
namespace {
// Every engine draws its row whole, then its rhythm within the row's FEEL: structured as long as COMPLEXITY is low
// (rhythm_shape.hpp), what else would throw the rhythm about at rest then.
uint32_t rhythmSeed(uint32_t seed) { const uint32_t s = seed * 0x9e3779b1u ^ 0x3b1f7a55u; return s ? s : 1; }
void drawBdsmRow(DrumaticState &g, int k, uint32_t seed, int recipe) {
  auto &r = g.row[size_t(k)];
  bdsmDraw(r.bd, seed ? seed : 1, recipe);
  bdsmDrawRhythm(r.bd, rhythmSeed(seed), &r.feel);
  g.bdSection[size_t(k)] = 0;
  ++g.revision;
}
void drawGleetchRow(DrumaticState &g, int k, uint32_t seed, int recipe) {
  gleetchDraw(g.row[size_t(k)].gl, seed ? seed : 1, recipe);
  auto &r = g.row[size_t(k)];
  if (feelStructured(r.feel.complexity, rhythmSeed(seed))) gleetchCalm(r.gl);
  gleetchDrawRhythm(r.gl, rhythmSeed(seed), &r.feel);
  ++g.revision;
}
void drawNeuralRow(DrumaticState &g, int k, uint32_t seed, int recipe) {
  neuralDraw(g.row[size_t(k)].ne, seed ? seed : 1, recipe);
  neuralDrawRhythm(g.row[size_t(k)].ne, rhythmSeed(seed), &g.row[size_t(k)].feel);
  g.neNeuron[size_t(k)] = 0; g.neTarget[size_t(k)] = 1;
  ++g.revision;
}
void drawBytemeRow(DrumaticState &g, int k, uint32_t seed, int recipe) {
  byteDraw(g.row[size_t(k)].bt, seed ? seed : 1, recipe);
  auto &r = g.row[size_t(k)];
  if (feelStructured(r.feel.complexity, rhythmSeed(seed))) byteCalm(r.bt);
  byteDrawRhythm(r.bt, rhythmSeed(seed), &r.feel);
  g.btPad[size_t(k)] = 0; g.btState[size_t(k)] = 0; g.btStep[size_t(k)] = 0;
  ++g.revision;
}
void drawMekanosRow(DrumaticState &g, int k, uint32_t seed, int recipe) {
  mekanosDraw(g.row[size_t(k)].mk, seed ? seed : 1, recipe, k);
  auto &r = g.row[size_t(k)];
  if (feelStructured(r.feel.complexity, rhythmSeed(seed))) mekanosCalm(r.mk);
  mekanosDrawRhythm(r.mk, rhythmSeed(seed), &r.feel);
  ++g.revision;
}
void drawMorphineRow(DrumaticState &g, int k, uint32_t seed, int recipe) {
  auto &r = g.row[size_t(k)];
  morphineDraw(r.mo, seed ? seed : 1, recipe);
  if (feelStructured(r.feel.complexity, rhythmSeed(seed))) morphineCalm(r.mo);
  morphineDrawRhythm(r.mo, rhythmSeed(seed), &r.feel);
  ++g.revision;
}
void drawThriftyRow(DrumaticState &g, int k, uint32_t seed, int recipe) {
  auto &r = g.row[size_t(k)];
  thriftyDraw(r.th, seed ? seed : 1, recipe);
  if (feelStructured(r.feel.complexity, rhythmSeed(seed))) thriftyCalm(r.th);
  thriftyDrawRhythm(r.th, rhythmSeed(seed), &r.feel);
  g.thSection[size_t(k)] = 0;
  ++g.revision;
}
// the engine's recipe of a role, and whether a row has ever been drawn in it
int recipeOfRole(int engine, int role, uint32_t s) {
  switch (engine) {
  case DeBdsm: return bdsmRecipeOfRole(role, s);
  case DeGleetch: return gleetchRecipeOfRole(role, s);
  case DeNeural: return neuralRecipeOfRole(role, s);
  case DeByteme: return byteRecipeOfRole(role, s);
  case DeMekanos: return mekanosRecipeOfRole(role, s);
  case DeMorphine: return morphineRecipeOfRole(role, s);
  case DeThrifty: return thriftyRecipeOfRole(role, s);
  default: return holosDrumRecipeOfRole(role, s);
  }
}
bool drawnIn(const DrumaticRow &r, int engine) {
  return engine == DeBdsm ? r.bd.seed != 0 : engine == DeGleetch ? r.gl.seed != 0 : engine == DeNeural ? r.ne.seed != 0 : engine == DeByteme ? r.bt.seed != 0 : engine == DeMekanos ? r.mk.seed != 0 : engine == DeMorphine ? r.mo.seed != 0 : engine == DeThrifty ? r.th.seed != 0 : r.seed != 0;
}
}
void drumaticDrawRow(DrumaticState &g, int k, uint32_t seed, int recipe) {
  if (k < 0 || k >= DrumaticRows) return;
  const int engine = g.row[size_t(k)].engine;
  if (engine == DeBdsm) { drawBdsmRow(g, k, seed, recipe); return; }
  if (engine == DeGleetch) { drawGleetchRow(g, k, seed, recipe); return; }
  if (engine == DeNeural) { drawNeuralRow(g, k, seed, recipe); return; }
  if (engine == DeByteme) { drawBytemeRow(g, k, seed, recipe); return; }
  if (engine == DeMekanos) { drawMekanosRow(g, k, seed, recipe); return; }
  if (engine == DeMorphine) { drawMorphineRow(g, k, seed, recipe); return; }
  if (engine == DeThrifty) { drawThriftyRow(g, k, seed, recipe); return; }
  auto &r = g.row[size_t(k)];
  holosDrawDrum(r.hol, seed ? seed : 1, recipe, k);
  holosDrawRhythm(r.hol, rhythmSeed(seed), k, &r.feel);
  drumaticApplyFeel(r);
  r.seed = seed ? seed : 1;
  if (g.kit) drumaticFitRows(g, k, seed ^ 0x2f6b1u);   // (the first kit is fitted when it is shown)
  ++r.trim; ++r.build;
  named(r);
  g.holPanel[size_t(k)] = HuVoice; g.holRow[size_t(k)] = 0;
  ++g.revision;
}
void drumaticDrawKit(DrumaticState &g, uint32_t seed) {
  for (int k = 0; k < DrumaticRows; ++k) {
    uint32_t s = seed ^ (0x9e3779b9u * uint32_t(k + 1));
    if (!s) s = 1;
    drumaticDrawRow(g, k, s, recipeOfRole(g.row[size_t(k)].engine, k % DrumRoles, s));
  }
  g.kit = true;
  for (int k = 0; k < g.rows; ++k) drumaticFitRows(g, k, seed ^ (0x2f6b1u * uint32_t(k + 1)));
}
void drumaticFitRows(DrumaticState &g, int k, uint32_t seed) {
  if (k < 0 || k >= DrumaticRows) return;
  auto &r = g.row[size_t(k)];
  if (r.hol.family != 1) return;
  const int rows = std::clamp(g.rows, 1, DrumaticRows);
  // another row shown, never itself: the n-th of the others
  auto other = [&](int v) { if (rows < 2) return v; int n = ((v % (rows - 1)) + (rows - 1)) % (rows - 1); return n >= k ? n + 1 : n; };
  auto bad = [&](int v) { return v < 0 || v >= rows || v == k; };
  auto &seq = r.hol.unit[HuSeq];
  if (seq.kind == HkFollow && bad(seq.v[0])) {
    if (rows < 2 || k >= rows) {   // nothing to answer: a PATTERN of its own
      const HolosPatch was = r.hol;
      holosDrawRhythm(r.hol, seed ? seed : 1, -1, &r.feel);
      if (!holosSameStructure(was, r.hol)) ++r.build;
    } else seq.v[0] = int16_t(other(seq.v[0]));
  }
  for (int u = HuMod1; u <= HuMod4; ++u) {
    auto &m = r.hol.unit[size_t(u)];
    if (m.kind == HkLink && bad(m.v[0]) && rows >= 2 && k < rows) m.v[0] = int16_t(other(m.v[0]));
  }
}
bool drumaticAddRow(DrumaticState &g) {
  if (g.rows >= DrumaticRows) return false;
  const int k = g.rows++;
  g.row[size_t(k)].playing = false;
  for (int j = 0; j <= k; ++j) drumaticFitRows(g, j, g.row[size_t(j)].seed ^ 0x51ed27u ^ uint32_t(j));
  g.selected = k; g.plus = false;
  ++g.revision;
  return true;
}
void drumaticSetRowEngine(DrumaticState &g, int k, int engine, uint32_t seed) {
  if (k < 0 || k >= DrumaticRows) return;
  engine = std::clamp(engine, 0, DrumaticEngines - 1);
  auto &r = g.row[size_t(k)];
  r.engine = engine;
  if (!drawnIn(r, engine)) {
    uint32_t s = seed ^ (0x9e3779b9u * uint32_t(k + 1));
    if (!s) s = 1;
    drumaticDrawRow(g, k, s, recipeOfRole(engine, k % DrumRoles, s));
  }
  ++r.trim;
  ++g.revision;
}
void drumaticSetEngine(DrumaticState &g, int engine, uint32_t seed) { for (int k = 0; k < DrumaticRows; ++k) drumaticSetRowEngine(g, k, engine, seed); }
void drumaticMekanosTempo(DrumaticState &g, uint32_t seed) {   // MEKANOS is for fast music: a slower tempo drawn again, 140 .. 180
  if (g.tempo >= DrumaticMekanosTempoMin) return;
  const uint32_t t = seed * 0x2c1b3c6du + 0x297a2d39u;
  g.tempo = DrumaticMekanosTempoMin + int((t >> 8) % uint32_t(DrumaticMekanosTempoDrawn - DrumaticMekanosTempoMin + 1));
}
void drumaticHolChanged(DrumaticRow &r, const HolosPatch &was) {
  if (!holosSameStructure(was, r.hol)) ++r.build;
  ++r.trim;
}
void drumaticApplyFeel(DrumaticRow &r) {   // every engine's patch the row holds
  holosApplyFeel(r.hol, r.feel);
  if (r.bd.seed) bdsmApplyFeel(r.bd, r.feel);
  if (r.gl.seed) gleetchApplyFeel(r.gl, r.feel);
  if (r.ne.seed) neuralApplyFeel(r.ne, r.feel);
  if (r.bt.seed) byteApplyFeel(r.bt, r.feel);
  if (r.mk.seed) mekanosApplyFeel(r.mk, r.feel);
  if (r.mo.seed) morphineApplyFeel(r.mo, r.feel);
  if (r.th.seed) thriftyApplyFeel(r.th, r.feel);
}
void drumaticSyncLfos(DrumaticRow &r) { for (int l = 0; l < GranolaLfos; ++l) r.lfoDiv[size_t(l)] = uint8_t(holosSyncOfHz(r.lfo[size_t(l)].rate)); }
void drumaticDrawRhythm(DrumaticState &g, int k, uint32_t seed) {
  auto &r = g.row[size_t(k)];
  if (r.engine == DeBdsm) { bdsmDrawRhythm(r.bd, seed, &r.feel); ++g.revision; return; }
  if (r.engine == DeGleetch) { gleetchDrawRhythm(r.gl, seed, &r.feel); ++g.revision; return; }
  if (r.engine == DeNeural) { neuralDrawRhythm(r.ne, seed, &r.feel); ++g.revision; return; }
  if (r.engine == DeByteme) { byteDrawRhythm(r.bt, seed, &r.feel); ++g.revision; return; }
  if (r.engine == DeMekanos) { mekanosDrawRhythm(r.mk, seed, &r.feel); ++g.revision; return; }
  if (r.engine == DeMorphine) { morphineDrawRhythm(r.mo, seed, &r.feel); ++g.revision; return; }
  if (r.engine == DeThrifty) { thriftyDrawRhythm(r.th, seed, &r.feel); ++g.revision; return; }
  const HolosPatch was = r.hol;
  holosDrawRhythm(r.hol, seed, k, &r.feel);
  drumaticFitRows(g, k, seed ^ 0x2f6b1u);
  if (!holosSameStructure(was, r.hol)) ++r.build;   // (a PATTERN's new seed alone needs no new rack)
  ++g.revision;
}
void drumaticVary(DrumaticState &g, int k, uint32_t seed) {
  auto &r = g.row[size_t(k)];
  if (r.engine != DeHolos) {
    uint32_t s = seed;
    const float amount = .75f + .25f * float(randomNext(s) >> 8) / float(1u << 24);   // always a sharp one
    if (r.engine == DeBdsm) bdsmVary(r.bd, s ? s : 1, amount);
    else if (r.engine == DeGleetch) gleetchVary(r.gl, s ? s : 1, amount);
    else if (r.engine == DeByteme) byteVary(r.bt, s ? s : 1, amount);
    else if (r.engine == DeMekanos) mekanosVary(r.mk, s ? s : 1, amount);
    else if (r.engine == DeMorphine) morphineVary(r.mo, s ? s : 1, amount);
    else if (r.engine == DeThrifty) thriftyVary(r.th, s ? s : 1, amount);
    else neuralVary(r.ne, s ? s : 1, amount);
    drumaticApplyFeel(r);
    ++g.revision;
    return;
  }
  const HolosPatch was = r.hol;
  uint32_t s = seed;
  const float amount = .75f + .25f * float(randomNext(s) >> 8) / float(1u << 24);   // always a sharp one
  holosVary(r.hol, s ? s : 1, amount);
  holosFixRows(r.hol, k);
  drumaticApplyFeel(r);
  drumaticHolChanged(r, was);
  named(r);
  ++g.revision;
}
uint32_t drumaticListensTo(const DrumaticRow &r) {   // (a HOLOS row's, a MEKANOS row's; the other engines' rows listen to none)
  uint32_t mask = 0;
  if (r.engine == DeMekanos) return mekanosListensTo(r.mk, -1);   // (its CROSS lanes and its RULE; itself included, dropped by the callers)
  if (r.engine != DeHolos) return 0;
  const auto &seq = r.hol.unit[HuSeq];
  if (seq.kind == HkFollow) mask |= 1u << std::clamp(int(seq.v[0]), 0, DrumaticRows - 1);
  for (int u = HuMod1; u <= HuMod4; ++u) if (r.hol.unit[size_t(u)].kind == HkLink) mask |= 1u << std::clamp(int(r.hol.unit[size_t(u)].v[0]), 0, DrumaticRows - 1);
  return mask;
}

// ---------------------------------------------------------------- ROW SETTINGS
const char *drumaticRowTabName(int tab) { static const char *n[] = {"SOUND", "RHYTHM", "MIX", "ENGINE"}; return n[std::clamp(tab, 0, DrumaticRowTabs - 1)]; }
int drumaticRowTab(int s) { return s >= DsEngineTab ? DrtEngine : s >= DsLevel ? DrtMix : s >= DsClock ? DrtRhythm : DrtSound; }
int drumaticRowTabFirst(int tab) { return tab == DrtEngine ? DsEngineTab : tab == DrtMix ? DsLevel : tab == DrtRhythm ? DsClock : DsEngine; }
int drumaticRowTabCount(int tab, int) {
  return tab == DrtEngine ? MekanosEngineFields : tab == DrtMix ? DrumaticSettings - DsLevel : tab == DrtRhythm ? DsLevel - DsClock : DsClock;
}
int drumaticRowTabsOf(int engine) { return engine == DeMekanos ? 4 : 3; }
int drumaticRowTabShown(int engine, int place) {
  static const int mk[4] = {DrtSound, DrtEngine, DrtRhythm, DrtMix}, plain[3] = {DrtSound, DrtRhythm, DrtMix};
  return engine == DeMekanos ? mk[std::clamp(place, 0, 3)] : plain[std::clamp(place, 0, 2)];
}
int drumaticRowTabPlace(int engine, int tab) {
  for (int i = 0; i < drumaticRowTabsOf(engine); ++i) if (drumaticRowTabShown(engine, i) == tab) return i;
  return -1;
}
float drumaticClockRatio(int clock) { static const float r[DrumaticClocks] = {.125f, .25f, .5f, 1, 2, 4}; return r[std::clamp(clock, 0, DrumaticClocks - 1)]; }
const char *drumaticSettingName(int s, int engine) {
  if (s >= DsEngineTab) return mekanosEngineName(s - DsEngineTab);
  if (engine == DeBdsm) { if (s == DsClock) return "TEMPO"; if (s == DsLength) return "STEPS"; if (s == DsShift) return "SKIPS"; }
  if (engine == DeGleetch) { if (s == DsLength) return "STEPS"; if (s == DsShift) return "ROTATE"; }
  if (engine == DeNeural) { if (s == DsDirection) return "RESET"; if (s == DsLength) return "THRESHOLDS"; }
  if (engine == DeByteme) { if (s == DsLength) return "STEPS"; if (s == DsShift) return "ROTATE"; }
  if (engine == DeMekanos || engine == DeMorphine || engine == DeThrifty) { if (s == DsLength) return "STEPS"; if (s == DsShift) return "ROTATE"; }
  static const char *n[] = {"ENGINE", "RECIPE", "TUNE", "FILTER", "CUTOFF", "RESONANCE", "CLOCK", "DIRECTION", "LENGTH", "SHIFT", "SWING",
                            "DENSITY", "COMPLEXITY", "RATCHETS", "LEVEL", "PAN", "WIDTH", "DELAY", "REVERB", "OUT"};
  static_assert(sizeof n / sizeof *n == DrumaticSettings, "every setting named");
  return s >= 0 && s < DrumaticSettings ? n[s] : "";
}
std::string drumaticSettingValue(const DrumaticRow &r, int s, int engine) {
  auto pct = [](float v) { return std::to_string(int(std::lround(v * 100))) + "%"; };
  if (s >= DsEngineTab) return mekanosEngineText(r.mk, s - DsEngineTab);
  if (s == DsEngine) return drumaticEngineName(engine);
  if (s == DsOut) return trackOutName(r.out);
  if (engine == DeNeural) switch (s) {
    case DsRecipe: return drumaticRowName(r);
    case DsDirection: return neuralResetName(r.ne.reset);
    case DsLength: { int sum = 0; for (int i = 1; i < NeuralNeurons; ++i) sum += r.ne.n[size_t(i)][NnThreshold]; return "AVG " + number("%.1f", sum / double(NeuralNeurons - 1)); }
    case DsShift: return std::to_string(r.ne.shift);
    default: break;
  }
  if (engine == DeByteme) switch (s) {
    case DsRecipe: return drumaticRowName(r);
    case DsLength: return byteParamText(r.bt, YpSteps) + " STEPS";
    case DsShift: return byteParamText(r.bt, YpRotate);
    default: break;
  }
  if (engine == DeBdsm) switch (s) {
    case DsRecipe: return drumaticRowName(r);
    case DsClock: return bdsmParamText(r.bd, BpTempo);
    case DsLength: return bdsmParamText(r.bd, BpSteps);
    case DsShift: return bdsmParamText(r.bd, BpSkips);
    default: break;
  }
  if (engine == DeMekanos) switch (s) {
    case DsRecipe: return drumaticRowName(r);
    case DsClock: return mekanosParamText(r.mk, MpClock);
    case DsLength: return mekanosParamText(r.mk, MpSteps) + " STEPS";
    case DsShift: return mekanosParamText(r.mk, MpRotate);
    default: break;
  }
  if (engine == DeMorphine) switch (s) {
    case DsRecipe: return drumaticRowName(r);
    case DsClock: return morphineParamText(r.mo, MqClock);
    case DsLength: return morphineParamText(r.mo, MqSteps) + " STEPS";
    case DsShift: return morphineParamText(r.mo, MqRotate);
    default: break;
  }
  if (engine == DeThrifty) switch (s) {
    case DsRecipe: return drumaticRowName(r);
    case DsClock: return thriftyParamText(r.th, TqClock);
    case DsLength: return std::to_string(thriftyLongest(r.th)) + " STEPS";
    case DsShift: return std::to_string(r.th.of(TkKick, TvRotate));
    default: break;
  }
  if (engine == DeGleetch) switch (s) {
    case DsRecipe: return drumaticRowName(r);
    case DsClock: return gleetchParamText(r.gl, GpClock);
    case DsLength: return gleetchParamText(r.gl, GpSteps) + " STEPS";
    case DsShift: return gleetchParamText(r.gl, GpRotate);
    default: break;
  }
  switch (s) {
  case DsRecipe: return r.name.empty() ? std::string("-") : r.name;
  case DsTune: return (r.tune > 0 ? "+" : "") + std::to_string(r.tune) + " ST";
  case DsFilter: return granolaFilterName(r.filter);
  case DsCutoff: return granolaCutoffText(r.cutoff);
  case DsResonance: return pct(r.resonance);
  case DsClock: return clockName(std::clamp(r.clock, 0, DrumaticClocks - 1));
  case DsDirection: return amalthea_direction_name(std::clamp(r.direction, 0, DrumaticDirections - 1));
  case DsLength: return seqPattern(r) ? std::to_string(3 + r.hol.unit[HuSeq].v[1]) + " STEPS" : followText(r);
  case DsShift: return seqPattern(r) ? std::to_string(r.hol.unit[HuSeq].v[7]) : followText(r);
  case DsSwing: return r.swing < 0 ? std::string("SESSION") : std::to_string(r.swing) + "%";
  case DsDensity: return std::to_string(r.feel.density / 10) + "%";
  case DsComplexity: return std::to_string(r.feel.complexity / 10) + "%";
  case DsRatchets: return r.feel.ratchets ? std::to_string(r.feel.ratchet / 10) + "%" : std::string("OFF");
  case DsLevel: return pct(r.value[GLevel]);
  case DsPan: return std::fabs(r.pan) < .005f ? std::string("C") : (r.pan < 0 ? "L" : "R") + std::to_string(int(std::lround(std::fabs(r.pan) * 100)));
  case DsWidth: return pct(r.width);
  case DsDelay: return pct(r.delay);
  case DsReverb: return pct(r.reverb);
  }
  return "";
}
float drumaticSettingBar(const DrumaticRow &r, int s, int engine) {
  if (s >= DsEngineTab) return mekanosEngineBar(r.mk, s - DsEngineTab);
  if (s == DsEngine) return -1;
  if (engine == DeNeural) switch (s) {
    case DsDirection: return -1;
    case DsLength: { int sum = 0; for (int i = 1; i < NeuralNeurons; ++i) sum += r.ne.n[size_t(i)][NnThreshold]; return sum / float((NeuralNeurons - 1) * NeuralMaxThreshold); }
    case DsShift: return r.ne.shift / 63.f;
    default: break;
  }
  if (engine == DeByteme) switch (s) {
    case DsLength: return byteParamBar(r.bt, YpSteps);
    case DsShift: return byteLength(r.bt) > 1 ? float(r.bt.v[YpRotate] % byteLength(r.bt)) / float(byteLength(r.bt) - 1) : 0.f;
    default: break;
  }
  if (engine == DeBdsm) switch (s) {
    case DsClock: return -1;
    case DsLength: return bdsmBar(r.bd, BpSteps);
    case DsShift: return bdsmBar(r.bd, BpSkips);
    default: break;
  }
  if (engine == DeMekanos) switch (s) {
    case DsClock: return -1;
    case DsLength: return mekanosBar(r.mk, MpSteps);
    case DsShift: return mekanosLength(r.mk) > 1 ? float(r.mk.v[MpRotate] % mekanosLength(r.mk)) / float(mekanosLength(r.mk) - 1) : 0.f;
    default: break;
  }
  if (engine == DeMorphine) switch (s) {
    case DsClock: return -1;
    case DsLength: return morphineBar(r.mo, MqSteps);
    case DsShift: return morphineBar(r.mo, MqRotate);
    default: break;
  }
  if (engine == DeThrifty) switch (s) {
    case DsClock: return -1;
    case DsLength: return float(thriftyLongest(r.th) - 1) / float(ThriftyLoopMax - 1);
    case DsShift: return thriftyBar(r.th, thriftyParam(TkKick, TvRotate));
    default: break;
  }
  if (engine == DeGleetch) switch (s) {
    case DsClock: return -1;
    case DsLength: return gleetchBar(r.gl, GpSteps);
    case DsShift: return gleetchLength(r.gl) > 1 ? float(r.gl.v[GpRotate] % gleetchLength(r.gl)) / float(gleetchLength(r.gl) - 1) : 0.f;
    default: break;
  }
  switch (s) {
  case DsTune: return (r.tune + 24) / 48.f;
  case DsCutoff: return r.cutoff;
  case DsResonance: return r.resonance;
  case DsLength: return seqPattern(r) ? r.hol.unit[HuSeq].v[1] / float(HolosPatternMax - 3) : -1.f;
  case DsShift: return seqPattern(r) ? r.hol.unit[HuSeq].v[7] / 15.f : -1.f;
  case DsSwing: return r.swing < 0 ? -1.f : r.swing / 100.f;
  case DsDensity: return r.feel.density / 1000.f;
  case DsComplexity: return r.feel.complexity / 1000.f;
  case DsRatchets: return r.feel.ratchets ? r.feel.ratchet / 1000.f : -1.f;
  case DsLevel: return r.value[GLevel];
  case DsPan: return (r.pan + 1) / 2;
  case DsWidth: return r.width;
  case DsDelay: return r.delay;
  case DsReverb: return r.reverb;
  }
  return -1;
}
bool drumaticSettingCentred(int s) { return s == DsTune || s == DsPan; }
void drumaticSettingStep(DrumaticRow &r, int s, int d, bool coarse, int row, uint32_t seed, int engine) {
  auto nudge = [&](float &v, float lo, float hi) { v = std::clamp(std::round((v + d * (coarse ? .1f : .01f)) * 100) / 100, lo, hi); };
  if (s == DsEngine) return;   // (the caller: drumaticSetRowEngine)
  if (s >= DsEngineTab) { if (engine == DeMekanos) mekanosEngineStep(r.mk, s - DsEngineTab, d, coarse); return; }
  if (engine == DeNeural) switch (s) {
    case DsRecipe: { const int n = neuralRecipes(), to = ((r.ne.seed ? r.ne.recipe : 0) + d + n) % n; neuralDraw(r.ne, seed ? seed : 1, to); drumaticApplyFeel(r); return; }
    case DsDirection: r.ne.reset = int16_t(std::clamp(r.ne.reset + d, 0, NeuralResets - 1)); return;
    case DsLength: neuralThresholds(r.ne, d); return;
    case DsShift: r.ne.shift = int16_t(std::clamp(r.ne.shift + d * (coarse ? 4 : 1), 0, 63)); return;
    default: break;
  }
  if (engine == DeByteme) switch (s) {
    case DsRecipe: { const int n = byteRecipes(), to = ((r.bt.seed ? r.bt.recipe : 0) + d + n) % n; byteDraw(r.bt, seed ? seed : 1, to); drumaticApplyFeel(r); return; }
    case DsLength: byteStep(r.bt, YpSteps, d, coarse); return;
    case DsShift: { const int len = byteLength(r.bt); r.bt.v[YpRotate] = int16_t(((r.bt.v[YpRotate] + d) % len + len) % len); return; }
    default: break;
  }
  if (engine == DeBdsm) switch (s) {
    case DsRecipe: { const int n = bdsmRecipes(), to = ((r.bd.seed ? r.bd.recipe : 0) + d + n) % n; bdsmDraw(r.bd, seed ? seed : 1, to); drumaticApplyFeel(r); return; }
    case DsClock: bdsmStep(r.bd, BpTempo, d); return;
    case DsLength: bdsmStep(r.bd, BpSteps, d); bdsmApplyFeel(r.bd, r.feel); return;   // (DENSITY: the same share)
    case DsShift: bdsmStep(r.bd, BpSkips, d, coarse); return;
    default: break;
  }
  if (engine == DeMekanos) switch (s) {
    case DsRecipe: { const int n = mekanosRecipes(), to = ((r.mk.seed ? r.mk.recipe : 0) + d + n) % n; mekanosDraw(r.mk, seed ? seed : 1, to, row); drumaticApplyFeel(r); return; }
    case DsClock: mekanosStep(r.mk, MpClock, d); return;
    case DsLength: mekanosStep(r.mk, MpSteps, d, coarse); mekanosApplyFeel(r.mk, r.feel); return;   // (DENSITY: the same share)
    case DsShift: { const int len = mekanosLength(r.mk); mekanosSet(r.mk, MpRotate, ((r.mk.v[MpRotate] + d) % len + len) % len); return; }
    default: break;
  }
  if (engine == DeMorphine) switch (s) {
    case DsRecipe: { const int n = morphineRecipes(), to = ((r.mo.seed ? r.mo.recipe : 0) + d + n) % n; morphineDraw(r.mo, seed ? seed : 1, to); drumaticApplyFeel(r); return; }
    case DsClock: morphineStep(r.mo, MqClock, d); return;
    case DsLength: morphineStep(r.mo, MqSteps, d, coarse); morphineApplyFeel(r.mo, r.feel); return;   // (DENSITY: the same share)
    case DsShift: { const int len = morphineLength(r.mo); morphineSet(r.mo, MqRotate, ((r.mo.v[MqRotate] + d) % len + len) % len); return; }
    default: break;
  }
  if (engine == DeThrifty) switch (s) {
    case DsRecipe: { const int n = thriftyRecipes(), to = ((r.th.seed ? r.th.recipe : 0) + d + n) % n; thriftyDraw(r.th, seed ? seed : 1, to); drumaticApplyFeel(r); return; }
    case DsClock: thriftyStep(r.th, TqClock, d); thriftyApplyFeel(r.th, r.feel); return;
    case DsLength: thriftyLengthen(r.th, d, coarse); thriftyApplyFeel(r.th, r.feel); return;   // (DENSITY: the same share)
    case DsShift: thriftyTurn(r.th, d); return;
    default: break;
  }
  if (engine == DeGleetch) switch (s) {
    case DsRecipe: { const int n = gleetchRecipes(), to = ((r.gl.seed ? r.gl.recipe : 0) + d + n) % n; gleetchDraw(r.gl, seed ? seed : 1, to); drumaticApplyFeel(r); return; }
    case DsClock: gleetchStep(r.gl, GpClock, d); return;
    case DsLength: gleetchStep(r.gl, GpSteps, d, coarse); gleetchApplyFeel(r.gl, r.feel); return;   // (DENSITY: the same share)
    case DsShift: { const int len = gleetchLength(r.gl); gleetchSet(r.gl, GpRotate, ((r.gl.v[GpRotate] + d) % len + len) % len); return; }
    default: break;
  }
  switch (s) {
  case DsRecipe: {
    const int n = holosDrumRecipes(), at = r.hol.family == 1 ? std::clamp(int(r.hol.recipe), 0, n - 1) : 0;
    const int to = (at + d + n) % n;
    holosDrawDrum(r.hol, seed ? seed : 1, to, row);
    holosDrawRhythm(r.hol, rhythmSeed(seed), row, &r.feel);
    drumaticApplyFeel(r);
    r.seed = seed ? seed : 1; ++r.trim; ++r.build; named(r);
    break;
  }
  case DsTune: r.tune = std::clamp(r.tune + d * (coarse ? 12 : 1), -24, 24); break;
  case DsFilter: r.filter = (r.filter + d + GranolaFilterModes) % GranolaFilterModes; break;
  case DsCutoff: nudge(r.cutoff, 0, 1); break;
  case DsResonance: nudge(r.resonance, 0, 1); break;
  case DsClock: r.clock = std::clamp(r.clock + d, 0, DrumaticClocks - 1); break;
  case DsDirection: r.direction = (r.direction + d + DrumaticDirections) % DrumaticDirections; break;
  case DsLength: if (seqPattern(r)) { auto &v = r.hol.unit[HuSeq].v[1]; v = int16_t(std::clamp(v + d * (coarse ? 4 : 1), 0, HolosPatternMax - 3)); drumaticApplyFeel(r); } break;   // (DENSITY: the same share of the steps)
  case DsShift: if (seqPattern(r)) { auto &v = r.hol.unit[HuSeq].v[7]; v = int16_t((v + d + 16) % 16); } break;
  case DsSwing: r.swing = std::clamp(r.swing + d * (coarse ? 10 : (r.swing < 0 && d > 0 ? 1 : 2)), -1, 100); if (r.swing > 0 && r.swing < 2 && d < 0) r.swing = -1; break;
  case DsDensity: r.feel.density = int16_t(std::clamp(r.feel.density + d * (coarse ? 100 : 50), 50, HolosPMax)); drumaticApplyFeel(r); break;
  case DsComplexity: r.feel.complexity = int16_t(std::clamp(r.feel.complexity + d * (coarse ? 100 : 50), 0, HolosPMax)); drumaticApplyFeel(r); break;
  case DsRatchets:   // OFF, then ON: RIGHT from OFF turns them on; LEFT / RIGHT their share (ENTER: drumaticToggleRatchets)
    if (!r.feel.ratchets) { if (d > 0) r.feel.ratchets = true; }
    else r.feel.ratchet = int16_t(std::clamp(r.feel.ratchet + d * (coarse ? 100 : 50), 50, HolosPMax));
    drumaticApplyFeel(r); break;
  case DsLevel: nudge(r.value[GLevel], 0, 1); break;
  case DsPan: nudge(r.pan, -1, 1); break;
  case DsWidth: nudge(r.width, 0, 1); break;
  case DsDelay: nudge(r.delay, 0, 1); break;
  case DsReverb: nudge(r.reverb, 0, 1); break;
  }
}
const char *drumaticDestName(int d) {
  static const char *n[] = {"MACRO 1", "MACRO 2", "MACRO 3", "MACRO 4", "MACRO 5", "MACRO 6", "MACRO 7", "MACRO 8", "MACRO 9",
                            "PAN", "WIDTH", "CUTOFF", "RESONANCE", "DELAY SEND", "REVERB SEND"};
  static_assert(sizeof n / sizeof *n == GranolaDests, "the MOD MATRIX's rows");
  return d >= 0 && d < GranolaDests ? n[d] : "";
}

// ---------------------------------------------------------------- SESSION SETTINGS
namespace {
int fxTab(int tab) { return tab == DtDelay ? GtDelay : tab == DtReverb ? GtReverb : GtCompressor; }
}
int drumaticSettingsFields(int tab) { return tab == DtTempo ? 4 : tab == DtSpeakers ? 1 : granolaSettingsFields(fxTab(tab)); }
const char *drumaticSettingsTabName(int tab) { static const char *n[] = {"TEMPO", "DELAY", "REVERB", "COMP", "SPEAKERS"}; return n[std::clamp(tab, 0, DrumaticSettingsTabs - 1)]; }
const char *drumaticSettingsFieldName(int tab, int f) {
  if (tab == DtSpeakers) return "";
  static const char *tempo[] = {"TEMPO", "SWING", "ROOT", "SCALE"};
  if (tab == DtTempo) return f >= 0 && f < 4 ? tempo[f] : "";
  return granolaSettingsFieldName(fxTab(tab), f);
}
std::string drumaticSettingsValue(const DrumaticState &g, int tab, int f) {
  if (tab == DtSpeakers) return "";
  if (tab == DtTempo) {
    if (f == 0) return std::to_string(g.tempo) + " BPM";
    if (f == 1) return std::to_string(g.swing) + "%";
    if (f == 2) return granolaRootName(g.root);
    return scaleName(g.scale);
  }
  return granolaFxValue(g.fx, fxTab(tab), f, ChDrumatic);
}
float drumaticSettingsBar(const DrumaticState &g, int tab, int f) {
  if (tab == DtSpeakers) return -1;
  if (tab == DtTempo) return f == 0 ? float(g.tempo - DrumaticTempoMin) / float(DrumaticTempoMax - DrumaticTempoMin) : f == 1 ? g.swing / 100.f : -1.f;
  return granolaFxBar(g.fx, fxTab(tab), f);
}
bool drumaticSettingsCentred(int tab, int f) { return tab == DtDelay && f == 2; }
void drumaticSettingsStep(DrumaticState &g, int tab, int f, int d, bool coarse) {
  if (tab == DtSpeakers) return;   // (the editor's: speakerStep)
  if (tab == DtTempo) {
    if (f == 0) g.tempo = std::clamp(g.tempo + d * (coarse ? 10 : 1), DrumaticTempoMin, DrumaticTempoMax);
    else if (f == 1) g.swing = std::clamp(g.swing + d * (coarse ? 10 : 2), 0, 100);
    else if (f == 2) g.root = (g.root + d + 12) % 12;
    else g.scale = (g.scale + d + Scales) % Scales;
    return;
  }
  granolaFxStep(g.fx, fxTab(tab), f, d, coarse, ChDrumatic);
}

// ---------------------------------------------------------------- SNAPSHOTS
namespace {
void take(DrumaticSnapshot &n, const DrumaticState &g, const LifebloodSession *network) {
  n.row = g.row;
  for (int k = 0; k < DrumaticRows; ++k) {   // what each HOLOS rack's SEQ has made up while playing
    auto &r = n.row[size_t(k)];const auto &v = g.view[size_t(k)];
    r.seqHeld = v.serial != 0; r.seqMemory = r.seqHeld ? v.memory : HolosSeqMemory{};
  }
  n.rows = g.rows;
  n.play = true;
  n.tempo = g.tempo; n.swing = g.swing; n.root = g.root; n.scale = g.scale; n.fx = g.fx; n.lifeblood = g.lifeblood;
  n.network = network ? std::make_shared<const LifebloodState>(lifebloodState(*network)) : nullptr;
}
} // namespace
void drumaticStoreSnapshot(DrumaticState &g, int slot, const LifebloodSession *network) {
  if (slot < 0 || slot >= DrumaticSnapshots) return;
  take(g.snapshots[size_t(slot)], g, network);
  g.stored[size_t(slot)] = true;++g.snapshotEdits;
}
void drumaticRecallSnapshot(DrumaticState &g, int slot, LifebloodSession *network) {
  if (slot < 0 || slot >= DrumaticSnapshots || !g.stored[size_t(slot)]) return;
  const auto &n = std::as_const(g.snapshots)[size_t(slot)];
  for (int k = 0; k < DrumaticRows; ++k) {
    auto &r = g.row[size_t(k)];const auto &s = n.row[size_t(k)];
    const bool playing = r.playing;const uint32_t trim = r.trim, trigger = r.bdTrigger;const uint64_t build = r.build;
    const bool same = holosSameStructure(s.hol, r.hol);const uint32_t restore = r.seqRestore;
    const auto hist = r.bt.hist;const int histN = r.bt.histN, histAt = r.bt.histAt;   // (BYTEME's codes played: kept)
    r = s;
    r.bt.hist = hist; r.bt.histN = histN; r.bt.histAt = histAt;
    r.playing = (n.play ? s.playing : playing) && k < n.rows; r.trim = trim + 1; r.build = build + (same ? 0 : 1); r.bdTrigger = trigger;
    r.seqRestore = restore + (s.seqHeld ? 1 : 0);
  }
  g.rows = std::clamp(n.rows, 1, DrumaticRows); g.plus = false;
  if (g.selected >= g.rows) g.selected = g.rows - 1;
  g.tempo = n.tempo; g.swing = n.swing; g.root = n.root; g.scale = n.scale; g.fx = n.fx; g.lifeblood = n.lifeblood;
  if (network && n.network) lifebloodApply(*network, *n.network);
  g.activeSnapshot = slot;
  ++g.revision;
}

namespace {
struct DrumaticUndo {
  std::array<DrumaticRow, DrumaticRows> row{};
  int rows = 1, tempo = 132, swing = 0, root = 0, scale = 2;
  GranolaFx fx;
  bool lifeblood = false, kit = false;
  int activeSnapshot = -1;
};
} // namespace
std::shared_ptr<const void> drumaticUndoTake(const DrumaticState &g, const std::shared_ptr<const void> &) {
  auto u = std::make_shared<DrumaticUndo>();
  u->row = g.row;u->rows = g.rows;u->tempo = g.tempo;u->swing = g.swing;u->root = g.root;u->scale = g.scale;u->fx = g.fx;
  u->lifeblood = g.lifeblood;u->kit = g.kit;
  u->activeSnapshot = g.activeSnapshot;
  return u;
}
void drumaticUndoPut(DrumaticState &g, const void *taken, bool play) {
  const auto &u = *static_cast<const DrumaticUndo *>(taken);
  for (int k = 0; k < DrumaticRows; ++k) {   // (as a snapshot is recalled: PLAY and what the audio counts stay)
    auto &r = g.row[size_t(k)];const auto &s = u.row[size_t(k)];
    const bool playing = r.playing;const uint32_t trim = r.trim, trigger = r.bdTrigger, restore = r.seqRestore;const uint64_t build = r.build;
    const bool same = holosSameStructure(s.hol, r.hol);
    const auto hist = r.bt.hist;const int histN = r.bt.histN, histAt = r.bt.histAt;
    r = s;
    r.bt.hist = hist; r.bt.histN = histN; r.bt.histAt = histAt;
    r.playing = (play ? s.playing : playing) && k < u.rows; r.trim = trim + 1; r.build = build + (same ? 0 : 1); r.bdTrigger = trigger; r.seqRestore = restore;
  }
  g.rows = std::clamp(u.rows, 1, DrumaticRows); g.plus = false;
  if (g.selected >= g.rows) g.selected = g.rows - 1;
  g.tempo = u.tempo; g.swing = u.swing; g.root = u.root; g.scale = u.scale; g.fx = u.fx; g.lifeblood = u.lifeblood; g.kit = u.kit;
  g.activeSnapshot = u.activeSnapshot;   // (the snapshots stored stay: never in the history)
  ++g.revision;
}
} // namespace amalthea
