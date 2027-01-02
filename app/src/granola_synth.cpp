// SPDX-License-Identifier: GPL-3.0-only
// GRANOLA's SYNTH source (docs/GRANOLA.md): the hybrid's sound (granola_synth.h, in engine_bigorna.c) and
// VASCULAR's line (granola_line.cpp), drawn, edited, and rendered into the buffer the grains read.
#include "vault_luna.hpp"
#include "granola.hpp"
#include "granola_dsp.hpp"
#include "granola_vault.hpp"
#include "granola_synth.h"
#include "granola_heart.hpp"
#include "metalbox.hpp"
#include "core.hpp"
#include <algorithm>
#include <cmath>
namespace amalthea {
static_assert(GranolaSynthValues == GranolaSynthParams, "the hybrid's parameters");
static_assert(int(MetalboxValues) == GranolaSynthValues + GranolaSynthMore, "METALBOX's, in two places");
static_assert(GeFiber == GranolaEngineFiber && GeAnima == GranolaEngineAnima && GeRussolo == GranolaEngineRussolo && GeObrador == GranolaEngineObrador, "granola_synth.h's engines");

bool GranolaLineDesign::operator==(const GranolaLineDesign &o) const {
  return pitch == o.pitch && rhythm == o.rhythm && density == o.density && complexity == o.complexity && range == o.range && leap == o.leap &&
         form == o.form && swing == o.swing && accent == o.accent && legato == o.legato && bars == o.bars && octave == o.octave;
}

namespace {
// RINGS' families as recipes: the kind of line each plays and its register (octaves from C3; the
// families' own transposition comes on top, as in the TRACKER).
struct RingsRecipe { int style, octave; };
const RingsRecipe ringsRecipes[] = {
  {GsyBell, 0},    // GLASS BOWL
  {GsyBell, 0},    // IRON BELL
  {GsyKeys, 0},    // DARK MALLET
  {GsyMetal, 0},   // TEMPLE GONG
  {GsyDrone, 0},   // BOWED METAL
  {GsyPluck, 0},   // SITAR HAZE
  {GsyDrone, 0},   // SYMPATHY
  {GsyPluck, 0},   // DARK HARP
  {GsyPluck, 0},   // NEON PLUCK
  {GsyPad, 0},     // BOWED STRING
  {GsyBass, 1},    // WIRE BASS (two octaves down of its own)
  {GsyKeys, 0},    // FM TINE
  {GsyLead, 0},    // FM GROWL
  {GsyBell, 1},    // FM CHIME
  {GsyPad, 0},     // RING CHORDS
  {GsyTexture, 0}, // CHORD RAIN
  {GsyDrone, 0},   // CHORD DRONE
  {GsyPad, 0},     // CATHEDRAL
  {GsyPluck, 0},   // SPACE PLUCK
  {GsyLead, 0},    // GHOST STRING
  {GsyTexture, 0}, // PEACE FORMANT
  {GsyPad, 0},     // PEACE CHORUS
  {GsyDrone, 0},   // PEACE REVERB
  {GsyLead, 0},    // PEACE VOWEL
  {GsyPad, 0},     // PEACE ENSEMB
  {GsyDrone, 0},   // PEACE SPACE
};
constexpr int RingsRecipes = int(sizeof ringsRecipes / sizeof ringsRecipes[0]);
bool tracker(int engine) { return engine >= GeFiber && engine <= GeObrador; }   // (granola_engines.cpp)
bool heart(int engine) { return engine == GePull || engine == GeTurn; }   // (granola_heart.cpp)
MetalboxSound metalboxOf(const GranolaSynth &s) { return granolaMetalboxSound(s); }
void setMetalbox(GranolaSynth &s, const MetalboxSound &v) { std::copy_n(v.begin(), s.value.size(), s.value.begin());std::copy_n(v.begin() + GranolaSynthValues, s.more.size(), s.more.begin()); }
int recipesOf(int engine) {
  if (engine == GeMetalbox) return metalboxRecipes();
  if (engine == GeCorpus) return corpusRecipes();
  if (heart(engine)) return granolaHeartRecipes(engine);
  if (tracker(engine)) return granola_engine_families(engine);
  return engine == GeRings ? std::min(RingsRecipes, granola_rings_families()) : granola_synth_recipes();
}
int styleOf(const GranolaSynth &s) {
  if (s.engine == GeVault) return granolaVaultStyle(s);
  if (s.engine == GeMetalbox) return metalboxRecipeStyle(s.recipe);
  if (s.engine == GeCorpus) return corpusRecipeStyle(s.recipe);
  if (heart(s.engine)) return granolaHeartStyle(s.engine, s.recipe);
  if (tracker(s.engine)) return granola_engine_family_style(s.engine, s.recipe);
  return s.engine == GeRings ? ringsRecipes[std::clamp(s.recipe, 0, RingsRecipes - 1)].style : granola_synth_recipe_style(s.recipe);
}
int octaveOf(const GranolaSynth &s) {
  if (s.engine == GeVault) return granolaVaultOctave(s);
  if (s.engine == GeMetalbox) return metalboxRecipeOctave(s.recipe);
  if (s.engine == GeCorpus) return corpusRecipeOctave(s.recipe);
  if (heart(s.engine)) return granolaHeartOctave(s.engine, s.recipe);
  if (tracker(s.engine)) return granola_engine_family_octave(s.engine, s.recipe);
  return s.engine == GeRings ? ringsRecipes[std::clamp(s.recipe, 0, RingsRecipes - 1)].octave : granola_synth_recipe_octave(s.recipe);
}
} // namespace

MetalboxSound granolaMetalboxSound(const GranolaSynth &s) { MetalboxSound v;std::copy(s.value.begin(), s.value.end(), v.begin());std::copy(s.more.begin(), s.more.end(), v.begin() + GranolaSynthValues);return v; }
const char *granolaSynthEngineName(int e) {
  static const char *const names[GranolaSynthEngines] = {"HYBRID", "RINGS", "FIBER", "ANIMA", "RUSSOLO", "OBRADOR", "METALBOX", "PULL", "TURN", "CORPUS"};
  return names[std::clamp(e, 0, GranolaSynthEngines - 1)];
}
int granolaSynthRecipes(int engine) { return recipesOf(engine); }
std::string granolaSynthRecipeName(int r) { return granola_synth_recipe_name(r); }
std::string granolaSynthRecipeName(const GranolaSynth &s) {
  if (s.engine == GeVault) return s.tone ? vaultRecipeName(*s.tone) : "";
  if (s.engine == GeMetalbox) return metalboxRecipeName(s.recipe);
  if (s.engine == GeCorpus) return corpusRecipeName(s.recipe);
  if (heart(s.engine)) return granolaHeartName(s.engine, s.recipe);
  if (tracker(s.engine)) return granola_engine_family_name(s.engine, s.recipe);
  return s.engine == GeRings ? granola_rings_family_name(s.recipe) : granola_synth_recipe_name(s.recipe);
}

void granolaDrawSynthSound(GranolaSynth &s, int recipe, uint32_t seed) {
  if (!seed) seed = 1;
  if (s.engine == GeVault) {   // one of the machine's recipes, a little moved (a family first: the large ones do not drown the small)
    const int m = std::max(0, granolaVaultMachine(s));const auto &f = vaultFamilies(m);
    if (recipe < 0) { const auto &in = f[size_t((uint64_t(seed) * 2654435761u >> 16) % f.size())].recipe;recipe = in[size_t((uint64_t(seed) * 40503u >> 7) % in.size())]; }
    VaultPatch p;vaultDraw(p, m, std::clamp(recipe, 0, vaultMachine(m).recipes - 1), seed);granolaSetTone(s, std::move(p));
    s.seed = seed;s.value.fill(0);s.more.fill(0);
    return;
  }
  if (s.engine == GeCorpus) {   // a creature asked for: CorpusStore breeds it, and it plays when it is there
    s.recipe = recipe < 0 ? corpusDrawRecipe(seed) : std::clamp(recipe, 0, corpusRecipes() - 1);s.seed = seed;s.value.fill(0);s.more.fill(0);
    s.wish = CorpusWish();s.wish.seed = seed;s.wish.recipe = int16_t(s.recipe);s.wish.curated = s.curate;
    return;
  }
  const int n = recipesOf(s.engine);
  if (recipe < 0) recipe = int((uint64_t(seed) * 2654435761u >> 16) % uint32_t(n));
  s.recipe = std::clamp(recipe, 0, n - 1);
  s.seed = seed;s.more.fill(0);s.wish = CorpusWish();
  if (s.engine == GeMetalbox) setMetalbox(s, metalboxDraw(s.recipe, seed));
  else if (s.engine != GeHybrid) s.value.fill(0);   // the TRACKER's engines draw their sound from the seed at render
  else granola_synth_draw(s.recipe, seed, s.value.data());
}
int granolaSynthStyle(const GranolaSynth &s) { return styleOf(s); }
void granolaDrawSynthLine(GranolaSynth &s, uint32_t seed) {
  if (!seed) seed = 1;
  s.lineSeed = seed;
  s.line = granolaDrawLine(seed, granolaSynthStyle(s));
}
int granolaSynthTempo(const GranolaSynth &s) { return granolaStyleTempo(granolaSynthStyle(s), s.lineSeed); }

namespace {
// One part of `parent` drawn anew, the others inherited.
void breedFrom(GranolaSynth &s, uint64_t parent, int recipe, uint32_t seed, int role) {
  if (!seed) seed = 1;
  std::vector<int> open;for (int k = 0; k < corpusRecipeRoles(recipe); ++k) if (!(s.partLocks >> k & 1)) open.push_back(k);
  if (role < 0 && open.empty()) return;
  if (role < 0) role = open[(uint64_t(seed) * 2654435761u >> 16) % open.size()];
  s.recipe = recipe;s.seed = seed;
  s.wish = CorpusWish();s.wish.seed = seed;s.wish.recipe = int16_t(recipe);s.wish.curated = s.curate;s.wish.parent = parent;s.wish.locks = uint8_t(((1 << CorpusRoles) - 1) & ~(1 << role));
}
} // namespace
void granolaDrawCorpus(GranolaTrackState &t, int recipe, uint32_t seed) {
  auto &s = t.syn;const uint8_t locks = t.heard ? uint8_t(s.partLocks & ((1 << corpusRecipeRoles(t.heardRecipe)) - 1)) : 0;   // (those it shows)
  if (locks && recipe < 0) recipe = corpusDrawRecipe(seed ? seed : 1, t.heardRecipe);
  granolaDrawSynthSound(s, recipe, seed);
  if (locks) { s.wish.parent = t.heard;s.wish.locks = locks; }
}
void granolaBreedCorpus(GranolaTrackState &t, uint32_t seed, int role) {
  if (!t.heard) { granolaDrawSynthSound(t.syn, t.syn.recipe, seed);return; }   // (nothing heard yet to breed from)
  breedFrom(t.syn, t.heard, t.heardRecipe, seed, role);
}
std::vector<uint64_t> granolaCorpusKeys(const GranolaState &g) {
  std::vector<uint64_t> keys;
  auto add = [&](const GranolaSynth &s) { if (s.engine == GeCorpus && s.wish.seed) keys.push_back(s.wish.key()); };
  auto all = [&](const GranolaTrackState &t) { add(t.syn);for (const auto &s : t.synAside) add(s); };
  for (const auto &t : g.track) all(t);
  for (int k = 0; k < GranolaSnapshots; ++k) if (g.stored[size_t(k)]) for (const auto &t : g.snapshots[size_t(k)].track) all(t);
  std::sort(keys.begin(), keys.end());keys.erase(std::unique(keys.begin(), keys.end()), keys.end());
  return keys;
}

void granolaVarySynth(GranolaSynth &s, uint32_t seed, float amount) {
  if (s.engine == GeCorpus) { breedFrom(s, s.wish.key(), s.recipe, seed, -1);return; }
  const float a = std::clamp(amount, 0.f, 1.f);
  uint32_t r = seed ? seed : 1;
  auto next = [&] { r ^= r << 13; r ^= r >> 17; r ^= r << 5; return r; };
  auto chance = [&](float p) { return float(next() >> 8) / 16777216.f < p; };
  GranolaSynth n = s;
  granolaDrawSynthSound(n, s.recipe, next() | 1);   // the same recipe drawn anew: where the variation leans
  granolaDrawSynthLine(n, next() | 1);
  const auto was = s;
  // the sound: the HYBRID's values part of the way (its hidden draw, from the seed, taken over only when sharp);
  // the other engines draw everything from the seed: taken over by chance
  if (s.engine == GeHybrid) {
    if (chance(a * a)) s.seed = n.seed;
    for (int p = 0; p < GranolaSynthValues; ++p) s.value[size_t(p)] = int16_t(std::lround(s.value[size_t(p)] + (n.value[size_t(p)] - s.value[size_t(p)]) * a));
  } else if (s.engine == GeVault) {   // (VAULT's own: how far, it chooses)
    s.seed = n.seed;if (s.tone) { VaultPatch p = *s.tone;vaultVary(p, n.seed);granolaSetTone(s, std::move(p)); }
  } else if (s.engine == GeMetalbox) {   // (its recipe's kind of AM, its harmonic and its echo are the same in both)
    if (chance(a * a)) s.seed = n.seed;   // (the tines' own irregularities)
    auto v = metalboxOf(s);const auto to = metalboxOf(n);
    for (size_t p = 0; p < v.size(); ++p) v[p] = int16_t(std::lround(v[p] + (to[p] - v[p]) * a));
    setMetalbox(s, v);
  } else if (chance(a)) s.seed = n.seed;
  // the line: its design part of the way, its engines, bars and register by chance, its own draw by chance
  auto &l = s.line;const auto &w = n.line;
  auto mix = [&](uint8_t &v, uint8_t to) { v = uint8_t(std::clamp(int(std::lround(v + (to - v) * a)), 0, 100)); };
  mix(l.density, w.density); mix(l.complexity, w.complexity); mix(l.range, w.range); mix(l.leap, w.leap);
  mix(l.form, w.form); mix(l.swing, w.swing); mix(l.accent, w.accent); mix(l.legato, w.legato);
  if (chance(a * .7f)) l.pitch = w.pitch;
  if (chance(a * .7f)) l.rhythm = w.rhythm;
  if (chance(a * .5f)) l.bars = w.bars;
  if (chance(a * .3f)) l.octave = w.octave;
  if (chance(a)) s.lineSeed = n.lineSeed;
  if (s == was) s.lineSeed = n.lineSeed;   // (never nothing at all)
}
const GranolaSynth *GranolaTrackState::aside(int kind) const { for (const auto &s : synAside) if (granolaSynthKind(s) == kind) return &s;return nullptr; }
void GranolaTrackState::setAside(const GranolaSynth &s) {
  const int kind = granolaSynthKind(s);auto at = std::find_if(synAside.begin(), synAside.end(), [&](const GranolaSynth &o) { return granolaSynthKind(o) >= kind; });
  if (at != synAside.end() && granolaSynthKind(*at) == kind) *at = s; else synAside.insert(at, s);
}
bool granolaTakeSynth(GranolaTrackState &t, int kind) {
  t.synth = true;
  if (granolaSynthKind(t.syn) == kind) return !t.syn.seed;
  if (t.syn.seed) t.setAside(t.syn);
  if ((kind == 1 || kind == GranolaCorpusKind) && t.syn.engine != GeMetalbox && t.syn.engine != GeCorpus) t.synthKind = granolaSynthKind(t.syn);
  const auto at = std::find_if(t.synAside.begin(), t.synAside.end(), [&](const GranolaSynth &s) { return granolaSynthKind(s) == kind; });
  if (at != t.synAside.end()) { t.syn = *at;t.synAside.erase(at); }
  else {   // (nothing waited there)
    t.syn = GranolaSynth();t.syn.engine = kind == 0 ? GeHybrid : kind == 1 ? GeMetalbox : kind == GranolaCorpusKind ? GeCorpus : GeVault;
    if (kind > 1 && kind != GranolaCorpusKind) { VaultPatch p;p.machine = kind - 2;granolaSetTone(t.syn, std::move(p)); }
  }
  return !t.syn.seed;
}
bool granolaToSynth(GranolaTrackState &t) { return granolaTakeSynth(t, t.syn.engine == GeMetalbox || t.syn.engine == GeCorpus ? t.synthKind : granolaSynthKind(t.syn)); }
// VAULT's machines follow in the shelf's order, but for LUNA, which is a SOURCE of its own here.
int granolaEngineMachine(int e) { const int m = e - GranolaSynthChoices;return m < 0 ? -1 : m < VmLuna ? m : m + 1; }
int granolaMachineEngine(int m) { return m < 0 || m == VmLuna ? -1 : GranolaSynthChoices + (m < VmLuna ? m : m - 1); }
int granolaEngines() { return GranolaSynthChoices + vaultMachines() - 1; }
int granolaEngineOf(const GranolaSynth &s) { return s.engine == GeVault ? std::max(0, granolaMachineEngine(std::max(0, granolaVaultMachine(s)))) : s.engine > GeMetalbox ? s.engine - 1 : s.engine; }
const char *granolaEngineName(int e) { return e < GranolaSynthChoices ? granolaSynthEngineName(granolaChoiceEngine(e)) : vaultMachineName(granolaEngineMachine(std::min(e, granolaEngines() - 1))); }
bool granolaEngineThere(int e) { return e < GranolaSynthChoices || vaultThere(granolaEngineMachine(e)); }
void granolaTakeEngine(GranolaTrackState &t, int engine, uint32_t seed) {
  engine = std::clamp(engine, 0, granolaEngines() - 1);
  if (granolaTakeSynth(t, engine < GranolaSynthChoices ? 0 : 2 + granolaEngineMachine(engine))) {   // (never drawn)
    if (engine < GranolaSynthChoices) t.syn.engine = granolaChoiceEngine(engine);
    granolaDrawSynthSound(t.syn, -1, seed);granolaDrawSynthLine(t.syn, seed * 40503u + 1);
  } else if (engine < GranolaSynthChoices) granolaSetSynthEngine(t.syn, granolaChoiceEngine(engine));
}
int granolaSourceOf(const GranolaTrackState &t) {
  if (t.synth) return t.metalbox() ? 14 : t.corpus() ? 15 : 1;
  return t.thrifty ? 17 : t.luna ? 16 : t.knossos ? 13 : t.humus ? 12 : t.lyra ? 11 : t.audrey ? 10 : t.garden ? 9 : t.circuits ? 8 : t.testy ? 7 : t.chown ? 6 : t.atom ? 5 : t.holos ? 4 : t.weasel ? 3 : t.lilliput ? 2 : 0;
}
const char *granolaSourceName(int s) {
  static const char *const names[GranolaSources] = {"SAMPLE", "SYNTH", "LILLIPUT", "WEASEL", "HOLOS", "ATOMSMASH", "CHOWN", "TESTY", "CIRCUITS", "GARDEN", "AUDREY", "LYRA", "HUMUS", "KNOSSOS", "METALBOX", "CORPUS", "LUNA", "THRIFTY"};
  return names[std::clamp(s, 0, GranolaSources - 1)];
}
// FAMILY (one of VAULT's machines): the next or previous family's first recipe, or (0) another of the same.
void granolaStepVaultFamily(GranolaSynth &s, int dir, uint32_t seed) {
  const int m = granolaVaultMachine(s);if (m < 0) return;
  const auto &f = vaultFamilies(m);const int was = granolaSynthStyle(s);int at = 0;
  for (size_t k = 0; k < f.size(); ++k) if (f[k].name == vaultRecipeFamily(m, s.recipe)) at = int(k);
  const auto &in = f[size_t((at + dir + int(f.size())) % int(f.size()))].recipe;int r = in.front();
  if (!dir) { r = in[seed % in.size()];if (r == s.recipe) r = in[(seed + 1) % in.size()]; }
  VaultPatch p;vaultRecall(p, m, r);granolaSetTone(s, std::move(p));s.seed = seed ? seed : 1;
  if (granolaSynthStyle(s) != was) granolaDrawSynthLine(s, s.lineSeed);
}
std::string granolaVaultFamily(const GranolaSynth &s) { return s.tone ? vaultRecipeFamily(s.tone->machine, s.recipe) : ""; }
void granolaStepSynthRecipe(GranolaSynth &s, int dir) {
  if (s.engine == GeVault) {   // the next in the order of VAULT's browser, to the letter
    if (!s.tone) return;
    const int kind = granolaSynthStyle(s), m = s.tone->machine;VaultPatch p;vaultRecall(p, m, vaultRecipeNext(m, s.recipe, dir > 0 ? 1 : -1, false));granolaSetTone(s, std::move(p));
    if (granolaSynthStyle(s) != kind) granolaDrawSynthLine(s, s.lineSeed);
    return;
  }
  const int n = recipesOf(s.engine), was = granolaSynthStyle(s);
  granolaDrawSynthSound(s, (s.recipe + dir % n + n) % n, s.seed);
  if (granolaSynthStyle(s) != was) granolaDrawSynthLine(s, s.lineSeed);
}
void granolaSetSynthEngine(GranolaSynth &s, int engine) {
  engine = std::clamp(engine, 0, GranolaSynthEngines - 1);
  if (engine == s.engine) return;
  const int was = granolaSynthStyle(s);
  s.engine = engine;
  granolaDrawSynthSound(s, -1, s.seed);
  if (granolaSynthStyle(s) != was || !s.lineSeed) granolaDrawSynthLine(s, s.lineSeed ? s.lineSeed : s.seed);
}

// ---- the render: the line at its recipe's tempo, in the key, played by the hybrid
int granolaSynthOctave(const GranolaSynth &s) { return octaveOf(s); }
std::shared_ptr<GranolaSample> granolaRenderSynth(const GranolaSynth &s, int root, int scale, std::vector<GranolaNote> &steps, int &ticks, float *level) {
  steps = granolaLine(s.line, s.lineSeed, scaleMask(scale), ticks, granolaSynthStyle(s));
  const double perTick = GranolaRate * 60.0 / (granolaSynthTempo(s) * double(GranolaTicksPerBeat));
  const int frames = std::max(1, int(std::lround(ticks * perTick))), tail = GranolaRate * 4;
  const int base = 48 + root + 12 * (octaveOf(s) + s.line.octave);
  std::vector<granola_synth_note> notes;
  for (const auto &n : steps)
    notes.push_back({int32_t(std::lround(n.tick * perTick)), int32_t(std::lround(n.duration * perTick)), int16_t(std::clamp(base + n.semitones, 24, 108)), uint8_t(std::clamp(n.velocity, 1, 127))});
  // Rendered with a tail; what rings on past the end comes round to the start: the buffer loops as the line does.
  std::vector<float> stereo(size_t(frames + tail) * 2);
  if (s.engine == GeCorpus) {
    auto creature = CorpusStore::get().find(s.wish.key());if (!creature) return nullptr;   // (not bred yet: the track plays on as it was)
    CorpusVoices voices(creature, int(notes.size()) + 2);size_t next = 0;float b[CorpusVoices::Block * 2];
    for (int at = 0; at < frames + tail; at += CorpusVoices::Block) {
      for (; next < notes.size() && notes[next].start < at + CorpusVoices::Block; ++next) voices.note(notes[next].start - at, notes[next].length, notes[next].note, notes[next].velocity);
      voices.block(b);
      std::copy(b, b + std::min(CorpusVoices::Block, frames + tail - at) * 2, stereo.begin() + std::ptrdiff_t(at) * 2);
    }
  }
  else if (s.engine == GeVault) {
    std::vector<GranolaVaultNote> play;for (const auto &n : notes) play.push_back({n.start, n.length, n.note, n.velocity});
    granolaVaultRender(s, root, play, stereo.data(), frames + tail, scale);
  }
  else if (tracker(s.engine)) granola_engine_render(s.engine, s.recipe, s.seed, notes.data(), int(notes.size()), stereo.data(), frames + tail);
  else if (heart(s.engine)) {
    GranolaHeart voices(s.engine, s.recipe, s.seed, int(notes.size()) + 2);size_t next = 0;float b[GranolaHeart::Block * 2];
    for (int at = 0; at < frames + tail; at += GranolaHeart::Block) {
      for (; next < notes.size() && notes[next].start < at + GranolaHeart::Block; ++next) voices.note(notes[next].start - at, notes[next].length, notes[next].note, notes[next].velocity);
      voices.block(b);
      std::copy(b, b + std::min(GranolaHeart::Block, frames + tail - at) * 2, stereo.begin() + std::ptrdiff_t(at) * 2);
    }
  }
  else if (s.engine == GeMetalbox) {
    Metalbox tines(metalboxOf(s), s.seed, root, granolaSynthTempo(s), int(notes.size()) * 2 + 2);
    size_t next = 0;float b[Metalbox::Block * 2];
    for (int at = 0; at < frames + tail; at += Metalbox::Block) {
      for (; next < notes.size() && notes[next].start < at + Metalbox::Block; ++next) tines.note(notes[next].start - at, notes[next].length, notes[next].note, notes[next].velocity);
      tines.block(b);
      std::copy(b, b + std::min(Metalbox::Block, frames + tail - at) * 2, stereo.begin() + std::ptrdiff_t(at) * 2);
    }
  }
  else if (s.engine == GeRings) granola_rings_render(s.recipe, s.seed, root, notes.data(), int(notes.size()), stereo.data(), frames + tail);
  else {
    std::vector<float> mono(size_t(frames + tail));
    granola_synth_render(s.recipe, s.seed, s.value.data(), notes.data(), int(notes.size()), mono.data(), int(mono.size()));
    for (size_t i = 0; i < mono.size(); ++i) stereo[i * 2] = stereo[i * 2 + 1] = mono[i];
  }
  for (int i = 0; i < tail * 2; ++i) stereo[size_t((i / 2) % frames) * 2 + size_t(i % 2)] += stereo[size_t(frames) * 2 + size_t(i)];
  stereo.resize(size_t(frames) * 2);
  float peak = 0;
  for (float v : stereo) peak = std::max(peak, std::fabs(v));
  const float gain = peak > 1e-6f ? .89f / peak : 1.f;
  if (level) *level = gain;
  for (float &v : stereo) v *= gain;
  auto sample = granolaFromFrames(stereo, GranolaRate, granolaSynthRecipeName(s));
  sample->path.clear();
  return sample;
}
} // namespace amalthea
