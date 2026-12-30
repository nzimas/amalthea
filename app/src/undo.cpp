// UNDO / REDO (build 166): SHIFT held, then FUNC held; F1 undoes, F2 redoes. Every appliance, every view.
//
// The machine is seen as a few SUBJECTS (the TRACKER's project, GRANOLA, DRUMATIC, ARSONIST, PARLIAMENT, a LIFEBLOOD
// network, the FX RACK, the RECORDER, the HARVESTER). Each has a stamp that moves when it changes. Before an action
// the history holds a copy of each subject as it is; after it, a subject whose stamp moved is a step: its copy from
// before is kept (twenty steps at most). What moves on its own between actions (a sample loaded, a rack built, the
// network growing) is taken in quietly: it belongs to the step that asked for it.
//
// Undo puts a step's copies back the way each appliance recalls a snapshot (samples load, SYNTHS render, racks are
// built again). PLAY is the performer's: pressing it is never a step, and undo leaves it as it is, except where the
// step itself started or stopped tracks (a snapshot recalled, the whole machine): that is put back whole, PLAY too. Arrows dialling one value in a
// held run are one step (its name popped up each time, the repeats close together), so a sweep is one change.
#include "core.hpp"
#include "arsonist.hpp"
#include "attic.hpp"
#include "drumatic.hpp"
#include "fx_rack.hpp"
#include "granola.hpp"
#include "harvester.hpp"
#include "lifeblood.hpp"
#include "orchestra.hpp"
#include "parliament.hpp"
#include "plexus.hpp"
#include "universe.hpp"
#include "fireflies.hpp"
#include "seance.hpp"
#include "vault.hpp"
#include "studio.hpp"
#include "studio_master.hpp"
#include <algorithm>
#include <chrono>
#include <cstring>
#include <functional>
#include <type_traits>

namespace amalthea {

enum UndoSubject : int { UsTracker, UsGranola, UsDrumatic, UsArsonist, UsParliament, UsLifeblood, UsFx, UsStudio, UsHarvest, UsAttic, UsAttic2, UsAttic3, UsAttic4, UsPlexus, UsPlexus2, UsUniverse, UsUniverse2, UsVault, UsVault2, UsVault3, UsVault4, UsOrchestra, UsFireflies, UsFireflies2, UsSeance, UndoSubjects };   // (UsAttic + k: PARLIAMENT's ATTIC k; UsPlexus likewise)
constexpr size_t UndoLevels = 20, UniverseUndoLevels = 30;   // (UNIVERSE, ATTIC, DRUMATIC and VAULT: thirty, the owner's)
constexpr double UndoRunSeconds = .4;   // a direction held (its repeats) on one value is one step

struct UndoCopy { int subject = 0; std::shared_ptr<const void> data; };
// play: the step started or stopped tracks itself (a snapshot recalled): undoing it puts PLAY back too, as a snapshot does.
struct UndoStep { std::vector<UndoCopy> copies; std::string what; uint64_t key = 0; double at = 0; Action by = Action::Reserved; bool play = false; };
struct UndoHistory {
  bool scoped = false;uint64_t scope = 0;
  std::array<std::shared_ptr<const void>, UndoSubjects> current{};   // each subject as it was after the last action
  std::array<uint64_t, UndoSubjects> stamp{};
  std::array<const void *, UndoSubjects> owner{};                    // the object the copy was taken from
  std::vector<UndoStep> undo, redo;
  // within an action
  uint64_t noticeBefore = 0;bool hadSetting = false;std::string settingName;
};

namespace {
double seconds() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
uint64_t fnv(const void *p, size_t n, uint64_t h = 1469598103934665603ull) {
  auto *b = static_cast<const unsigned char *>(p);
  for (size_t i = 0; i < n; ++i) { h ^= b[i];h *= 1099511628211ull; }
  return h;
}
template <class T> uint64_t fnvOf(const T &v, uint64_t h = 1469598103934665603ull) { static_assert(std::is_trivially_copyable<T>::value);return fnv(&v, sizeof v, h); }
uint64_t mix(uint64_t h, uint64_t v) { return fnvOf(v, h); }

// The appliance the history belongs to (-1: none, the home screen), and the parts of the machine it holds.
struct UndoTarget {
  OrchestraState *orchestra = nullptr;SeanceState *seance = nullptr;
  int appliance = -1;uint64_t scope = 0;
  bool tracker = false;
  GranolaState *granola = nullptr;DrumaticState *drumatic = nullptr;ArsonistState *arsonist = nullptr;ParliamentState *parliament = nullptr;
  LifebloodSession *lifeblood = nullptr;FxRack *fx = nullptr;StudioState *studio = nullptr;HarvestState *harvest = nullptr;std::array<AtticState *, 4> attics{};std::array<PlexusState *, PlexusRackTracks> plexuses{};std::array<UniverseState *, UniRackTracks> universes{};std::array<VaultState *, VaultRackTracks> vaults{};std::array<FirefliesState *, FirefliesRackTracks> flies{};
  bool has(int s) const {
    switch (s) {
      case UsAttic: case UsAttic2: case UsAttic3: case UsAttic4: return attics[size_t(s - UsAttic)];
      case UsPlexus: case UsPlexus2: return plexuses[size_t(s - UsPlexus)];
      case UsUniverse: case UsUniverse2: return universes[size_t(s - UsUniverse)];
      case UsVault: case UsVault2: case UsVault3: case UsVault4: return vaults[size_t(s - UsVault)];
      case UsFireflies: case UsFireflies2: return flies[size_t(s - UsFireflies)];
      case UsSeance: return seance;
      case UsOrchestra: return orchestra;
      case UsTracker: return tracker;case UsGranola: return granola;case UsDrumatic: return drumatic;case UsArsonist: return arsonist;
      case UsParliament: return parliament;case UsLifeblood: return lifeblood;case UsFx: return fx;case UsStudio: return studio;
      default: return harvest;
    }
  }
  const void *object(const Editor &e, int s) const {
    switch (s) {
      case UsAttic: case UsAttic2: case UsAttic3: case UsAttic4: return attics[size_t(s - UsAttic)];
      case UsPlexus: case UsPlexus2: return plexuses[size_t(s - UsPlexus)];
      case UsUniverse: case UsUniverse2: return universes[size_t(s - UsUniverse)];
      case UsVault: case UsVault2: case UsVault3: case UsVault4: return vaults[size_t(s - UsVault)];
      case UsFireflies: case UsFireflies2: return flies[size_t(s - UsFireflies)];
      case UsSeance: return seance;
      case UsOrchestra: return orchestra;
      case UsTracker: return &e.project;case UsGranola: return granola;case UsDrumatic: return drumatic;case UsArsonist: return arsonist;
      case UsParliament: return parliament;case UsLifeblood: return lifeblood;case UsFx: return fx;case UsStudio: return studio;
      default: return harvest;
    }
  }
};
UndoTarget target(Editor &e) {
  UndoTarget t;
  if (e.page == Page::Appliances || e.splash || e.exitStage != Editor::ExitStage::None || e.powerPrompt || e.poweringOff || e.updateDialog()) return t;
  auto id = [&](int appliance, const void *p, uint64_t born) { t.appliance = appliance;t.scope = mix(mix(uint64_t(appliance), uint64_t(reinterpret_cast<uintptr_t>(p))), born); };
  if (e.parliamentMode && e.parliament) {
    auto &p = *e.parliament;id(8, &p, p.born);
    if (e.orchestraMode && e.orchestra) { id(13, e.orchestra.get(), e.orchestra->born);t.orchestra = e.orchestra.get(); } else   // (its booth's seats are no steps)
    t.parliament = &p;t.tracker = true;t.granola = p.granola.get();t.drumatic = p.drumatic.get();t.arsonist = p.arsonist.get();t.lifeblood = e.parliamentLifeblood.get();
    for (size_t k = 0; k < t.attics.size(); ++k) t.attics[k] = p.attic[k].get();
    for (size_t k = 0; k < t.plexuses.size(); ++k) t.plexuses[k] = p.plexus[k].get();
    for (size_t k = 0; k < t.universes.size(); ++k) t.universes[k] = p.universe[k].get();
    for (size_t k = 0; k < t.vaults.size(); ++k) t.vaults[k] = p.vault[k].get();
    for (size_t k = 0; k < t.flies.size(); ++k) t.flies[k] = p.fireflies[k].get();
    t.seance = p.seance.get();
  } else if (e.seanceMode && e.seance) { id(15, e.seance.get(), e.seance->born);t.seance = e.seance.get();t.lifeblood = e.seanceLifeblood.get();
  } else if (e.firefliesMode && e.fireflies) { id(14, e.fireflies.get(), e.fireflies->born);t.flies[0] = e.fireflies.get();t.lifeblood = e.firefliesLifeblood.get();
  } else if (e.vaultMode && e.vault) { id(12, e.vault.get(), e.vault->born);t.vaults[0] = e.vault.get();t.lifeblood = e.vaultLifeblood.get();
  } else if (e.universeMode && e.universe) { id(11, e.universe.get(), e.universe->born);t.universes[0] = e.universe.get();
  } else if (e.plexusMode && e.plexus) { id(10, e.plexus.get(), e.plexus->born);t.plexuses[0] = e.plexus.get();
  } else if (e.atticMode && e.attic) { id(9, e.attic.get(), e.attic->born);t.attics[0] = e.attic.get(); }
  else if (e.arsonistMode && e.arsonist) { id(7, e.arsonist.get(), e.arsonist->born);t.arsonist = e.arsonist.get(); }
  else if (e.drumaticMode && e.drumatic) { id(6, e.drumatic.get(), e.drumatic->born);t.drumatic = e.drumatic.get();t.lifeblood = e.drumaticLifeblood.get(); }
  else if (e.granolaMode && e.granola) { id(5, e.granola.get(), e.granola->born);t.granola = e.granola.get();t.lifeblood = e.granolaLifeblood.get(); }
  else if (e.inHarvest() && e.harvest) { id(4, e.harvest.get(), 0);t.harvest = e.harvest.get(); }
  else if (e.inStudio() && e.studio) { id(3, e.studio.get(), 0);t.studio = e.studio.get(); }
  else if (e.inLifeblood() && !e.trackerNetwork && e.lifeblood) { id(2, e.lifeblood.get(), 0);t.lifeblood = e.lifeblood.get(); }
  else if (e.inFx() && e.fxRack) { id(1, e.fxRack.get(), 0);t.fx = e.fxRack.get(); }
  else if (!e.inAppliance() && !e.homeSettings) { id(0, nullptr, 0);t.tracker = true;t.lifeblood = e.trackerLifeblood.get(); }
  return t;
}

// ---------------------------------------------------------------- the subjects: stamp, take, put
// (SNAPSHOTS stored are never in the history: storing one is a save, and undoing an edit must not take it away)
struct TrackerUndo { Project project;MusicalSettings sessionDefaults;PatternOverrides overrides;DensitySettings density; };
struct LifebloodUndo {
  LifebloodState state;
  int activeSnapshot = -1;
};
struct StudioUndo {
  bool stems = false;int tailMax = 30;MasterPlan plan;std::vector<StudioState::Stem> stemMix;std::string stemsTake;int exportWhat = 0, exportBits = 24;
};
uint64_t studioStamp(const StudioState &s) {
  uint64_t h = mix(mix(mix(mix(0, s.stems), uint64_t(s.tailMax)), uint64_t(s.exportWhat)), uint64_t(s.exportBits));
  const auto sig = masterSignature(s.plan);h = fnv(sig.data(), sig.size(), h);
  h = fnvOf(s.plan.on, h);h = fnvOf(s.plan.amount, h);h = mix(h, uint64_t(s.plan.target));h = fnvOf(s.plan.character, h);h = mix(h, uint64_t(s.plan.source));
  for (auto &m : s.stemMix) { h = mix(h, m.volOn);h = mix(h, m.panOn);h = fnvOf(m.vol, h);h = fnvOf(m.pan, h); }
  return h;
}
uint64_t lifebloodStamp(const LifebloodSession &s) {
  const auto text = lifebloodStateText(lifebloodState(s));
  return mix(mix(mix(fnv(text.data(), text.size()), s.stored.to_ullong()), s.snapshotEdits), uint64_t(int64_t(s.activeSnapshot)));
}
uint64_t stampOf(const Editor &e, const UndoTarget &t, int s) {
  switch (s) {
    case UsTracker: return e.projectEdits;
    case UsGranola: return mix(mix(t.granola->revision, t.granola->snapshotEdits), t.granola->load);
    case UsDrumatic: return mix(t.drumatic->revision, t.drumatic->snapshotEdits);
    case UsArsonist: return t.arsonist->revision;
    case UsAttic: case UsAttic2: case UsAttic3: case UsAttic4: return t.attics[size_t(s - UsAttic)]->revision;
    case UsPlexus: case UsPlexus2: return t.plexuses[size_t(s - UsPlexus)]->revision;
    case UsUniverse: case UsUniverse2: return t.universes[size_t(s - UsUniverse)]->revision;
    case UsVault: case UsVault2: case UsVault3: case UsVault4: return t.vaults[size_t(s - UsVault)]->revision;
    case UsFireflies: case UsFireflies2: return t.flies[size_t(s - UsFireflies)]->revision;
    case UsSeance: return t.seance->revision;
    case UsOrchestra: return mix(t.orchestra->revision, uint64_t(int64_t(t.orchestra->cuedSnapshot)));
    case UsParliament: return mix(t.parliament->revision, uint64_t(int64_t(t.parliament->cuedSnapshot)));
    case UsLifeblood: return lifebloodStamp(*t.lifeblood);
    case UsFx: { FxRack r = *t.fx;r.reset = 0;return fnvOf(r); }   // (its snapshots are not in the history: undo never takes one away)
    case UsStudio: return studioStamp(*t.studio);
    default: return fnvOf(t.harvest->settings);
  }
}
std::shared_ptr<const void> take(const Editor &e, const UndoTarget &t, int s, const std::shared_ptr<const void> &previous) {
  switch (s) {
    case UsTracker: return std::make_shared<TrackerUndo>(TrackerUndo{e.project, e.sessionDefaults, e.patternOverrides, e.density});
    case UsGranola: return granolaUndoTake(*t.granola, previous);
    case UsDrumatic: return drumaticUndoTake(*t.drumatic, previous);
    case UsArsonist: return std::make_shared<ArsonistState>(*t.arsonist);
    case UsAttic: case UsAttic2: case UsAttic3: case UsAttic4: {   // the machine (the cursors, the reports and the sessions' are the editor's and the main loop's)
      const auto &a = *t.attics[size_t(s - UsAttic)];auto u = std::make_shared<AtticState>();
      u->patch = a.patch;u->recipe = a.recipe;u->seed = a.seed;u->morph = a.morph;u->randomMorph = a.randomMorph;u->pitchGlide = a.pitchGlide;u->level = a.level;u->playing = a.playing;
      u->activeSnap = a.activeSnap;u->pan = a.pan;u->delaySend = a.delaySend;u->reverbSend = a.reverbSend;
      u->routing = a.routing;u->routeChannels = a.routeChannels;u->reverb = a.reverb;
      return u;
    }
    case UsUniverse: case UsUniverse2: return uniKeep(*t.universes[size_t(s - UsUniverse)]);
    case UsFireflies: case UsFireflies2: return firefliesKeep(*t.flies[size_t(s - UsFireflies)]);
    case UsSeance: return seanceStore(*t.seance);
    case UsVault: case UsVault2: case UsVault3: case UsVault4: { const auto &a = *t.vaults[size_t(s - UsVault)];auto u = std::make_shared<VaultState>(*vaultKeep(a));u->midi = a.midi;return u; }   // (the machine and its MIDI)
    case UsPlexus: case UsPlexus2: {   // (the Games, the panel and the settings; the loop has its own UNDO, a hundred levels of it)
      const auto &a = *t.plexuses[size_t(s - UsPlexus)];auto u = std::make_shared<PlexusState>();
      u->now = plexusAutoScene(a);u->user = a.user;u->activeSnap = a.activeSnap;u->seed = a.seed;
      return u;
    }
    case UsOrchestra: {   // the seats and the session (the loops themselves stay in the library)
      const auto &a = *t.orchestra;auto u = std::make_shared<OrchestraSnapshot>();
      u->seat = a.seat;u->tempo = a.tempo;u->root = a.root;u->scale = a.scale;u->clarity = a.clarity;u->fx = a.fx;u->lifeblood = a.lifeblood;
      return u;
    }
    case UsParliament: return std::make_shared<ParliamentState>(*t.parliament);
    case UsLifeblood: {
      const auto &l = *t.lifeblood;auto u = std::make_shared<LifebloodUndo>();
      u->state = lifebloodState(l);
      u->activeSnapshot = l.activeSnapshot;
      return u;
    }
    case UsFx: return std::make_shared<FxRack>(*t.fx);
    case UsStudio: {
      const auto &st = *t.studio;
      return std::make_shared<StudioUndo>(StudioUndo{st.stems, st.tailMax, st.plan, st.stemMix, st.stemsTake, st.exportWhat, st.exportBits});
    }
    default: return std::make_shared<HarvestSettings>(t.harvest->settings);
  }
}
bool sameStructure(const LifebloodNetwork &a, const LifebloodNetwork &b) {
  if (a.inputs != b.inputs || a.link != b.link) return false;
  for (int k = 0; k < LifebloodMaxNodes; ++k) {
    const auto &x = a.node[size_t(k)], &y = b.node[size_t(k)];
    if (x.active != y.active || (x.active && x.effect.type != y.effect.type)) return false;
  }
  return true;
}
// What plays (a bit a track, row, member or seat).
uint64_t playMask(const Editor &e, const UndoTarget &t) {
  uint64_t h = 0;
  if (t.granola) for (int k = 0; k < GranolaTracks; ++k) h = mix(h, t.granola->track[size_t(k)].playing);
  if (t.drumatic) for (int k = 0; k < DrumaticRows; ++k) h = mix(h, t.drumatic->row[size_t(k)].playing);
  if (t.arsonist) h = mix(h, t.arsonist->playing);
  for (auto *a : t.attics) if (a) h = mix(h, a->playing);
  for (auto *a : t.universes) if (a) h = mix(h, a->playing);
  for (auto *a : t.vaults) if (a) h = mix(h, a->playing);
  for (auto *a : t.flies) if (a) h = mix(h, a->playing);
  if (t.seance) h = mix(h, t.seance->playing);
  if (t.fx) h = mix(h, t.fx->running);
  if (t.orchestra) for (auto &s : t.orchestra->seat) h = mix(h, s.loop && s.playing);
  if (t.parliament) for (auto &s : t.parliament->seat) h = mix(h, s.playing && s.kind != PkEmpty);
  (void)e;return h;
}
void put(Editor &e, const UndoTarget &t, int s, const void *data, bool play) {
  switch (s) {
    case UsTracker: {
      const auto &u = *static_cast<const TrackerUndo *>(data);
      const auto resets = e.project.trackReset;   // (the audio's restart counters are the live ones)
      e.project = u.project;e.project.trackReset = resets;
      e.sessionDefaults = u.sessionDefaults;e.patternOverrides = u.overrides;e.density = u.density;
      e.editing = false;e.row = std::clamp(e.row, 0, std::max(0, columnLength(e.project.tracks[size_t(e.track)], e.column) - 1));
      e.revision++;e.projectEdits++;e.dirty = true;
      break;
    }
    case UsGranola: granolaUndoPut(*t.granola, data, play);break;
    case UsDrumatic: drumaticUndoPut(*t.drumatic, data, play);break;
    case UsArsonist: {
      const auto &u = *static_cast<const ArsonistState *>(data);auto &a = *t.arsonist;
      a.style = u.style;a.tuning = u.tuning;a.any = u.any;a.keyRoot = u.keyRoot;a.keyScale = u.keyScale;
      a.track = u.track;a.riff = u.riff;a.song = u.song;a.loop = u.loop;a.mode = u.mode;a.plan = u.plan;
      a.master = u.master;a.fx = u.fx;a.seed = u.seed;a.activeSnap = u.activeSnap;
      // the cursors where the parts are
      a.songRow = std::clamp(a.songRow, 0, std::max(0, a.sections() - 1));a.planRow = std::clamp(a.planRow, 0, std::max(0, a.planSections() - 1));
      a.riffSelected = std::clamp(u.riffSelected, 0, ArsonistRiffs - 1);
      a.songIconsOff();a.songAsk = a.songPasteAsk = a.songClearAsk = a.songDeleteAsk = 0;a.lineupOpen = false;
      if (play) { a.playing = u.playing;a.loopRiff = u.loopRiff; }
      ++a.revision;
      break;
    }
    case UsAttic: case UsAttic2: case UsAttic3: case UsAttic4: {
      const auto &u = *static_cast<const AtticState *>(data);auto &a = *t.attics[size_t(s - UsAttic)];
      a.patch = u.patch;a.recipe = u.recipe;a.seed = u.seed;a.morph = u.morph;a.randomMorph = u.randomMorph;a.pitchGlide = u.pitchGlide;a.morphToSnap = -1;a.level = u.level;a.activeSnap = u.activeSnap;a.pan = u.pan;a.delaySend = u.delaySend;a.reverbSend = u.reverbSend;a.picking = false;a.loading = false;
      a.routing = u.routing;a.routeChannels = u.routeChannels;a.reverb = u.reverb;
      a.selected = std::clamp(a.selected, 0, std::max(0, int(a.patch.chain.size()) - 1));
      a.modSelected = std::clamp(a.modSelected, 0, std::max(0, int(a.patch.mods.size()) - 1));
      if (a.row > 0 && !atticUnitOn(a.patch.chain.empty() ? AtticProcessor{} : a.patch.chain[size_t(a.selected)], a.row - 1)) a.row = 0;
      if (play) a.playing = u.playing;
      ++a.revision;
      break;
    }
    case UsPlexus: case UsPlexus2: {
      const auto &u = *static_cast<const PlexusState *>(data);auto &a = *t.plexuses[size_t(s - UsPlexus)];
      const bool playing = a.now.playing, game = a.now.gameNumber != u.now.gameNumber || a.now.game.name != u.now.game.name;
      const bool self = a.now.autoOn, feed = a.now.resample;a.now = u.now;a.now.playing = playing;a.now.autoOn = self;a.now.resample = feed;a.user = u.user;a.activeSnap = u.activeSnap;
      a.turnGame = 0;a.saving = a.grab = false;
      if (game) ++a.gameSerial;
      ++a.decayMoves;++a.revision;
      break;
    }
    case UsVault: case UsVault2: case UsVault3: case UsVault4: {
      const auto &u = *static_cast<const VaultState *>(data);auto &a = *t.vaults[size_t(s - UsVault)];
      const bool playing = a.playing;vaultTake(a, u);a.midi = u.midi;if (!play || e.parliamentMode) a.playing = playing;
      ++a.revision;
      break;
    }
    case UsUniverse: case UsUniverse2: {
      const auto &u = *static_cast<const UniverseState *>(data);auto &a = *t.universes[size_t(s - UsUniverse)];
      const bool playing = a.playing;uniTake(a, u);if (!play || e.parliamentMode) a.playing = playing;
      a.cableGlow = 0;++a.revision;
      break;
    }
    case UsSeance: { auto &a = *t.seance;const bool playing = a.playing;seanceTake(a, *static_cast<const SeanceState *>(data));if (!play || e.parliamentMode) a.playing = playing;break; }
    case UsFireflies: case UsFireflies2: {
      const auto &u = *static_cast<const FirefliesState *>(data);auto &a = *t.flies[size_t(s - UsFireflies)];
      const bool playing = a.playing;firefliesTake(a, u);if (!play || e.parliamentMode) a.playing = playing;
      ++a.revision;
      break;
    }
    case UsOrchestra: {
      const auto &u = *static_cast<const OrchestraSnapshot *>(data);auto &a = *t.orchestra;
      const auto was = a.seat;a.seat = u.seat;
      for (size_t k = 0; k < std::min(was.size(), a.seat.size()); ++k)   // (a loop still there keeps its PLAY)
        if (!play && was[k].loop == a.seat[k].loop && was[k].loop) a.seat[k].playing = was[k].playing;
      if (!a.recording()) a.tempo = u.tempo;   // (a take keeps its tempo)
      a.root = u.root;a.scale = u.scale;a.clarity = u.clarity;a.fx = u.fx;a.lifeblood = u.lifeblood;
      a.cuedSnapshot = -1;a.choosing = false;a.ask = 0;a.selected = std::clamp(a.selected, 0, a.seats() - 1);
      if (a.focus >= a.seats()) e.orchestraLeave();
      ++a.revision;e.revision++;
      break;
    }
    case UsParliament: {
      const auto &u = *static_cast<const ParliamentState *>(data);auto &p = *t.parliament;
      const auto was = p.seat;p.seat = u.seat;
      for (int k = 0; k < ParliamentPlaces; ++k) {   // a seat still there keeps its PLAY; one brought back plays as it did
        auto &now = p.seat[size_t(k)];const auto &before = was[size_t(k)];
        if (!play && before.kind == now.kind && before.index == now.index && before.kind != PkEmpty) now.playing = before.playing;
      }
      p.tempo = u.tempo;p.root = u.root;p.scale = u.scale;p.fx = u.fx;p.lifeblood = u.lifeblood;
      p.activeSnapshot = u.activeSnapshot;
      p.cuedSnapshot = -1;p.choosing = p.emptyAsk = false;
      ++p.revision;
      if (p.focus >= 0 && p.seat[size_t(p.focus)].kind == PkEmpty) e.parliamentFocus(-1);
      break;
    }
    case UsLifeblood: {
      const auto &u = *static_cast<const LifebloodUndo *>(data);auto &l = *t.lifeblood;
      const bool same = sameStructure(l.network, u.state.network);
      lifebloodApply(l, u.state);
      if (!same) l.network.generation = ++e.lbGeneration;   // (another network: the audio crossfades to it)
      l.activeSnapshot = u.activeSnapshot;
      if (!l.network.live(e.lbVertex)) e.lbVertex = LifebloodOut;
      e.revision++;
      break;
    }
    case UsFx: {
      auto &r = *t.fx;const bool running = r.running;const uint64_t reset = r.reset;
      const auto &u = *static_cast<const FxRack *>(data);
      r = u;r.running = play ? u.running : running;r.reset = reset;
      e.revision++;
      break;
    }
    case UsStudio: {
      const auto &u = *static_cast<const StudioUndo *>(data);auto &st = *t.studio;
      st.stems = u.stems;st.tailMax = u.tailMax;st.plan = u.plan;st.exportWhat = u.exportWhat;st.exportBits = u.exportBits;
      if (st.stemsTake == u.stemsTake && st.stemMix.size() == u.stemMix.size()) st.stemMix = u.stemMix;
      e.revision++;
      break;
    }
    default: t.harvest->settings = *static_cast<const HarvestSettings *>(data);e.revision++;break;
  }
}

UndoHistory &undoOf(Editor &e) { if (!e.undoLog) e.undoLog = std::make_shared<UndoHistory>();return *e.undoLog; }
// Begin (or begin again) where the editor is: a new appliance or session starts a new history; every subject's copy
// is brought up to date (what changed since the last action is taken in, not a step).
UndoTarget settle(Editor &e) {
  auto &h = undoOf(e);const auto t = target(e);
  if (t.appliance < 0) return t;
  if (!h.scoped || h.scope != t.scope) { h = UndoHistory{};h.scoped = true;h.scope = t.scope; }
  for (int s = 0; s < UndoSubjects; ++s) {
    if (!t.has(s)) { h.current[size_t(s)].reset();h.owner[size_t(s)] = nullptr;continue; }
    const void *obj = t.object(e, s);const uint64_t st = stampOf(e, t, s);
    if (h.current[size_t(s)] && h.owner[size_t(s)] == obj && h.stamp[size_t(s)] == st) continue;
    h.current[size_t(s)] = take(e, t, s, h.owner[size_t(s)] == obj ? h.current[size_t(s)] : nullptr);h.owner[size_t(s)] = obj;h.stamp[size_t(s)] = st;
  }
  return t;
}
bool transport(Action a) {
  switch (a) {
    case Action::Play: case Action::ShiftDown: case Action::ShiftUp: case Action::Shift2Down: case Action::Shift2Up:
    case Action::PerfXDown: case Action::PerfXUp: case Action::PerfADown: case Action::PerfAUp:
    case Action::PerfBDown: case Action::PerfBUp: case Action::PerfYDown: case Action::PerfYUp: case Action::EnterUp:
    case Action::Save: case Action::SaveSession: case Action::SavePattern: case Action::PowerPrompt: case Action::PowerConfirm:
      return true;
    default: return false;
  }
}
std::string actionName(Action a) {
  switch (a) {
    case Action::RandomizeColumn: return "RANDOM";
    case Action::Clear: return "CLEAR";
    case Action::Paste: return "PASTE";
    case Action::Enter: return "EDIT";
    case Action::TempoUp: case Action::TempoDown: return "TEMPO";
    default: return "CHANGE";
  }
}
} // namespace

// FUNC + F1 / F2 are undo and redo in every appliance and in LIFEBLOOD wherever it is opened. The TRACKER's own pages keep
// theirs (the row before and after), its seat too: SHIFT then FUNC there, which works everywhere.
bool Editor::undoKeysLit() const {
  if (!shift2 || exitStage != ExitStage::None || powerPrompt) return false;
  const auto t = target(const_cast<Editor &>(*this));
  if (t.appliance < 0) return false;
  if (shift) return true;
  if (atticMode && attic && attic->loading) return false;   // (a sound is being chosen)
  return inLifeblood() || (t.appliance > 0 && !(parliamentMode && parliamentFocusKind() == PkTracker));
}
// ORCHESTRA's HALL and its pages: no appliance is open, so none is changed out of sight.
static bool hall(const UndoTarget &t) { return t.orchestra && t.orchestra->focus < 0; }
static bool orchestral(int subject) { return subject == UsOrchestra || subject == UsLifeblood; }

void Editor::forgetUndo() { if (undoLog) *undoLog = UndoHistory{}; }

bool Editor::undoStep(bool redo) {
  const auto t = settle(*this);
  if (t.appliance < 0) return false;
  auto &h = undoOf(*this);
  auto &from = redo ? h.redo : h.undo;auto &to = redo ? h.undo : h.redo;
  size_t at = from.size();   // the last step (in the HALL: the last that is the hall's; an appliance's wait until it is open)
  while (at > 0 && hall(t) && std::none_of(from[at - 1].copies.begin(), from[at - 1].copies.end(), [](const UndoCopy &c) { return orchestral(c.subject); })) --at;
  if (!at) return false;
  UndoStep step = std::move(from[at - 1]);from.erase(from.begin() + std::ptrdiff_t(at - 1));
  UndoStep back;back.what = step.what;back.play = step.play;
  for (auto &c : step.copies) {
    if (!t.has(c.subject) || !c.data) continue;
    back.copies.push_back({c.subject, h.current[size_t(c.subject)]});
    put(*this, t, c.subject, c.data.get(), step.play);
  }
  if (orchestraMode) orchestraAfterAction();
  else if (parliamentMode) parliamentAfterAction();   // (the seats written into the appliances again)
  firefliesInputs();   // (as many inputs as there are pulses now)
  // every subject as it is now: what the putting back moved is not a change of its own
  for (int s = 0; s < UndoSubjects; ++s) if (t.has(s)) {
    h.owner[size_t(s)] = t.object(*this, s);h.stamp[size_t(s)] = stampOf(*this, t, s);
    bool restored = false;for (auto &c : step.copies) if (c.subject == s && c.data) { h.current[size_t(s)] = c.data;restored = true; }
    if (!restored) h.current[size_t(s)] = take(*this, t, s, h.current[size_t(s)]);
  }
  to.push_back(std::move(back));
  if (to.size() > (t.appliance == 14 || t.appliance == 12 || t.appliance == 11 || t.appliance == 6 || atticMode ? UniverseUndoLevels : UndoLevels)) to.erase(to.begin());
  // the overlay: what was undone, then UNDO (or REDO) large
  notice = step.what.empty() ? std::string("CHANGE") : step.what;noticeDetail = redo ? "REDO" : "UNDO";
  noticeMs = 1100;noticeDetailSerial = ++noticeSerial;
  status = redo ? "REDONE" : "UNDONE";revision++;dirty = true;
  return true;
}

void Editor::action(Action a) {
  if (undoDepth > 0) { actionInner(a);return; }
  ++undoDepth;
  struct Leave { int &d; ~Leave() { --d; } } leave{undoDepth};
  // the gesture: SHIFT and FUNC held, F1 undoes and F2 redoes (the keyboard's UNDO / REDO keys as well)
  // (with FUNC alone: undoKeysLit. UNIVERSE: F1 and F2 by themselves too, its own keys there)
  const bool gesture = ((shift && shift2) || undoKeysLit() || (universeKeysLit() && exitStage == ExitStage::None && !powerPrompt)) && (a == Action::PrevTrack || a == Action::NextTrack);
  if (gesture || a == Action::Undo || a == Action::Redo) {
    const bool redo = a == Action::NextTrack || a == Action::Redo;
    if (!redo && atticMode && atticDrawing && !atticDrawing->dropped) {   // (ATTIC still drawing what was asked for last: that is what is undone)
      atticDrawing->dropped = true;
      notice = "DRAWING";noticeDetail = "UNDO";noticeMs = 1100;noticeDetailSerial = ++noticeSerial;revision++;
      return;
    }
    if (target(*this).appliance >= 0 && undoStep(redo)) return;
    if (gesture) {   // (nothing there: said so)
      if (target(*this).appliance >= 0) { say(redo ? "NOTHING TO REDO" : "NOTHING TO UNDO");noticeMs = 1000;++noticeSerial; }
      return;
    }
    actionInner(a);   // (the TRACKER's own steps, taken outside an action)
    return;
  }
  recorded(a, [&] { actionInner(a); });
}

void Editor::recorded(Action a, const std::function<void()> &change) {
  const auto t = settle(*this);
  if (t.appliance < 0) { change();return; }
  auto &h = undoOf(*this);
  h.noticeBefore = noticeSerial;std::string value;h.hadSetting = focusedSetting(h.settingName, value);
  const bool fromHall = hall(t);const Page pageBefore = page;const uint64_t playedBefore = playMask(*this, t);
  undoForce = undoQuiet = false;
  change();
  const bool force = undoForce, quiet = undoQuiet;undoForce = undoQuiet = false;
  // the history is the appliance's: leaving it (or a new session) is settled at the next action
  const auto after = target(*this);
  if (after.appliance < 0 || after.scope != t.scope) return;
  // (from here on what `after` found: the action may have put another object in the place of one `t` knew, and freed that)
  std::vector<UndoCopy> copies;
  for (int s = 0; s < UndoSubjects; ++s) {
    if (!t.has(s) || !after.has(s)) continue;
    const void *obj = after.object(*this, s);
    if (obj != h.owner[size_t(s)]) continue;   // (made by this action: not a change that can be put back)
    const uint64_t st = stampOf(*this, after, s);
    if (st != h.stamp[size_t(s)] || force) copies.push_back({s, h.current[size_t(s)]});
  }
  if (fromHall && hall(after)) {   // (what a change of the hall's moved in an appliance follows it by itself: no step of its own)
    std::vector<UndoCopy> own;for (auto &c : copies) if (orchestral(c.subject)) own.push_back(c);
    if (own.size() != copies.size()) { for (auto &c : copies) if (!orchestral(c.subject)) { const int s = c.subject;h.stamp[size_t(s)] = stampOf(*this, after, s);h.current[size_t(s)] = take(*this, after, s, h.current[size_t(s)]); } copies = std::move(own); }
  }
  if (copies.empty()) return;
  // every subject that changed taken again, as it is now
  auto refresh = [&] {
    for (auto &c : copies) {
      const int s = c.subject;h.stamp[size_t(s)] = stampOf(*this, after, s);
      h.current[size_t(s)] = take(*this, after, s, h.current[size_t(s)]);
    }
  };
  if ((transport(a) && !force) || quiet) { refresh();return; }   // PLAY, SHIFT ...: never a step
  std::string what;
  const bool popped = noticeSerial != h.noticeBefore;
  if (popped && !notice.empty()) what = notice;
  else if (h.hadSetting) what = h.settingName;
  else what = actionName(a);
  // a direction held on one value (its popup shown each time, the repeats close together) is one step
  const bool arrow = a == Action::Up || a == Action::Down || a == Action::Left || a == Action::Right;
  const bool dial = arrow && popped && noticeDetailSerial == noticeSerial && !noticeDetail.empty();
  const uint64_t key = dial ? fnv(what.data(), what.size(), mix(0x9e37u, uint64_t(pageBefore))) : 0;
  const double now = seconds();
  if (dial && !h.undo.empty() && h.redo.empty() && h.undo.back().key == key && h.undo.back().by == a && now - h.undo.back().at < UndoRunSeconds) {
    auto &last = h.undo.back();bool same = last.copies.size() == copies.size();
    for (size_t i = 0; same && i < copies.size(); ++i) same = last.copies[i].subject == copies[i].subject;
    if (same) { last.at = now;refresh();return; }
  }
  UndoStep step;step.copies = copies;step.what = what;step.key = key;step.at = now;step.by = a;
  step.play = force || playMask(*this, after) != playedBefore;
  h.undo.push_back(std::move(step));
  if (h.undo.size() > (t.appliance == 14 || t.appliance == 12 || t.appliance == 11 || t.appliance == 6 || atticMode ? UniverseUndoLevels : UndoLevels)) h.undo.erase(h.undo.begin());
  h.redo.clear();
  refresh();
}

} // namespace amalthea
