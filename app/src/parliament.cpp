// PARLIAMENT's session and seats (docs/PARLIAMENT.md): what a seat is, how a new one is drawn, how PARLIAMENT's
// session is written into the appliances it hosts, and its SNAPSHOTS.
#include "vault_luna.hpp"
#include "parliament.hpp"
#include "arsonist.hpp"
#include "arsonist_gen.hpp"
#include "attic.hpp"
#include "attic_recipes.hpp"
#include "core.hpp"
#include "drumatic.hpp"
#include "holos.hpp"
#include "lifeblood.hpp"
#include "plexus.hpp"
#include "universe.hpp"
#include "vault.hpp"
#include "fireflies.hpp"
#include "seance.hpp"
#include "ui.hpp"
#include <utility>
#include <algorithm>
#include <cmath>
namespace amalthea {

const char *parliamentKindName(int kind) {
  static const char *n[] = {"EMPTY", "TRACKER", "DRUMATIC", "GRANOLA", "ARSONIST", "ATTIC", "PLEXUS", "UNIVERSE", "VAULT", FirefliesName, SeanceName};
  static_assert(sizeof n / sizeof *n == ParliamentKinds, "a name for every kind");
  return n[std::clamp(kind, 0, ParliamentKinds - 1)];
}
int parliamentCapacity(int kind) {
  switch (kind) {
    case PkTracker: return Tracks;
    case PkDrumatic: return DrumaticRows;
    case PkGranola: return GranolaTracks;
    case PkArsonist: return ArsonistTracks;
    case PkAttic: return AtticRackTracks;
    case PkPlexus: return PlexusRackTracks;
    case PkUniverse: return UniRackTracks;
    case PkVault: return VaultRackTracks;
    case PkFireflies: return FirefliesRackTracks;
    case PkSeance: return 1;
    default: return 0;
  }
}
uint32_t parliamentKindAccent(int kind) {
  switch (kind) {
    case PkTracker: return 0x6ee7dc;
    case PkDrumatic: return DrumaticAccent;
    case PkGranola: return GranolaAccent;
    case PkArsonist: return ArsonistAccent;
    case PkAttic: return AtticAccent;
    case PkPlexus: return PlexusAccent;
    case PkUniverse: return UniverseAccent;
    case PkVault: return VaultAccent;
    case PkFireflies: return FirefliesAccent;
    case PkSeance: return SeanceAccent;
    default: return 0x3a4650;
  }
}

// ---------------------------------------------------------------- SESSION SETTINGS
namespace {
int fxTab(int tab) { return tab == PtDelay ? GtDelay : tab == PtReverb ? GtReverb : GtCompressor; }
}
int parliamentSettingsFields(int tab) { return tab == PtTempo ? 3 : tab == PtSpeakers ? 1 : granolaSettingsFields(fxTab(tab)); }
const char *parliamentSettingsTabName(int tab) { static const char *n[] = {"TEMPO", "DELAY", "REVERB", "COMP", "SPEAKERS"}; return n[std::clamp(tab, 0, ParliamentSettingsTabs - 1)]; }
const char *parliamentSettingsFieldName(int tab, int f) {
  static const char *tempo[] = {"TEMPO", "ROOT", "SCALE"};
  if (tab == PtTempo) return f >= 0 && f < 3 ? tempo[f] : "";
  if (tab == PtSpeakers) return "";
  return granolaSettingsFieldName(fxTab(tab), f);
}
std::string parliamentSettingsValue(const ParliamentState &p, int tab, int f) {
  if (tab == PtSpeakers) return "";
  if (tab == PtTempo) return f == 0 ? std::to_string(p.tempo) + " BPM" : f == 1 ? std::string(granolaRootName(p.root)) : std::string(scaleName(p.scale));
  return granolaFxValue(p.fx, fxTab(tab), f, ChParliament);
}
float parliamentSettingsBar(const ParliamentState &p, int tab, int f) {
  if (tab == PtSpeakers) return -1;
  if (tab == PtTempo) return f == 0 ? float(p.tempo - ParliamentTempoMin) / float(ParliamentTempoMax - ParliamentTempoMin) : -1.f;
  return granolaFxBar(p.fx, fxTab(tab), f);
}
void parliamentSettingsStep(ParliamentState &p, int tab, int f, int d, bool coarse) {
  if (tab == PtSpeakers) return;   // (the editor's: speakerStep)
  if (tab == PtTempo) {
    if (f == 0) p.tempo = std::clamp(p.tempo + d * (coarse ? 10 : 1), ParliamentTempoMin, ParliamentTempoMax);
    else if (f == 1) p.root = (p.root + d + 12) % 12;
    else p.scale = (p.scale + d + Scales) % Scales;
    return;
  }
  granolaFxStep(p.fx, fxTab(tab), f, d, coarse, ChParliament);
}

// ---------------------------------------------------------------- the seats' names
std::string parliamentSeatName(const Editor &e, int k) {
  if (!e.parliament || k < 0 || k >= ParliamentPlaces) return "";
  const auto &p = *e.parliament;const auto &s = p.seat[size_t(k)];const int i = s.index;
  switch (s.kind) {
    case PkTracker: { const auto &t = e.project.tracks[size_t(i)];const int slot = std::clamp(int(t.instrument), 0, Instruments - 1);
                      return patchFamily(trackPatch(e.project, i, slot)); }
    case PkDrumatic: return p.drumatic ? drumaticRowName(p.drumatic->row[size_t(i)]) : "";
    case PkGranola: { if (!p.granola) return "";const auto &t = p.granola->track[size_t(i)];
                      return !t.name.empty() ? t.name : granolaSourceName(granolaSourceOf(t)); }
    case PkArsonist: return p.arsonist ? arsonistEngineName(p.arsonist->track[size_t(i)].engine) : "";
    case PkAttic: return p.attic[size_t(i)] ? atticRecipeName(p.attic[size_t(i)]->recipe) : "";
    case PkPlexus: return p.plexus[size_t(i)] ? p.plexus[size_t(i)]->now.game.name : "";
    case PkVault: return p.vault[size_t(i)] ? vaultRecipeName(p.vault[size_t(i)]->patch) : "";
    case PkFireflies: return p.fireflies[size_t(i)] ? firefliesRecipeName(p.fireflies[size_t(i)]->patch.recipe) : "";
    case PkSeance: return p.seance ? seanceFormName(p.seance->plan.form) : "";
    case PkUniverse: return p.universe[size_t(i)] ? uniRecipeName(p.universe[size_t(i)]->patch.recipe) : "";
    default: return "";
  }
}
std::string parliamentSeatDetail(const Editor &e, int k) {
  if (!e.parliament || k < 0 || k >= ParliamentPlaces) return "";
  const auto &p = *e.parliament;const auto &s = p.seat[size_t(k)];const int i = s.index;
  switch (s.kind) {
    case PkTracker: { const auto &t = e.project.tracks[size_t(i)];const int slot = std::clamp(int(t.instrument), 0, Instruments - 1);
                      return instrumentName(trackPatch(e.project, i, slot).engine); }
    case PkDrumatic: return p.drumatic ? drumaticEngineName(p.drumatic->row[size_t(i)].engine) : "";
    case PkGranola: { if (!p.granola) return "";const auto &t = p.granola->track[size_t(i)];
                      return t.mangling() && !granolaSourceOf(t) ? "MANGLER" : t.vault() ? granolaEngineName(granolaEngineOf(t.syn)) : granolaSourceName(granolaSourceOf(t)); }
    case PkArsonist: return p.arsonist ? arsonistStyleName(arsTrackStyle(*p.arsonist, i)) : "";
    case PkSeance: return p.seance ? seanceSetNames(p.seance->plan) : "";
    case PkFireflies: return p.fireflies[size_t(i)] ? firefliesFamilyName(firefliesRecipeFamily(p.fireflies[size_t(i)]->patch.recipe)) : "";
    case PkVault: return p.vault[size_t(i)] ? std::string(vaultMachineName(p.vault[size_t(i)]->patch.machine)) + (p.vault[size_t(i)]->midi.channel ? "  CH " + std::to_string(p.vault[size_t(i)]->midi.channel) : "  ALL CH") : "";
    case PkUniverse: return p.universe[size_t(i)] ? uniFamilyName(uniRecipeFamily(p.universe[size_t(i)]->patch.recipe)) : "";
    case PkPlexus: {   // what it hears: SEATS 1 2 5
      if (!p.plexus[size_t(i)]) return "";
      std::string d;
      for (int n = 0; n < ParliamentSeats; ++n) if (n != k && (p.plexus[size_t(i)]->now.input.mask >> n & 1) && p.seat[size_t(n)].kind != PkEmpty) d += (d.empty() ? "" : " ") + std::to_string(n + 1);
      return d.empty() ? "NO INPUT" : "HEARS " + d;
    }
    case PkAttic: {   // its chain: GEN > COMB > TIME
      if (!p.attic[size_t(i)]) return "";
      std::string d;
      for (const auto &q : p.attic[size_t(i)]->patch.chain) d += (d.empty() ? "" : " ") + std::string(atticKindName(q.kind));
      return d;
    }
    default: return "";
  }
}

// ---------------------------------------------------------------- seats
namespace {
uint32_t mixSeed(uint32_t s, uint32_t salt) { s ^= salt * 0x9e3779b9u; s ^= s >> 15; s *= 0x2c1b3c6du; s ^= s >> 12; return s ? s : 1u; }
// A DRUMATIC row hosted answers (FOLLOW) or is moved by (LINK) only rows that sit in PARLIAMENT: one pointing at a row
// that is not is pointed at another seat's row, or (none) draws a PATTERN of its own.
bool fitDrumaticRow(const ParliamentState &p, DrumaticState &d, int k, uint32_t seed) {
  auto &r = d.row[size_t(k)];
  if (r.engine != DeHolos || r.hol.family != 1) return false;
  int others[DrumaticRows], n = 0;
  for (int j = 0; j < DrumaticRows; ++j) if (j != k && p.seatOf(PkDrumatic, j) >= 0) others[n++] = j;
  auto bad = [&](int v) { return v < 0 || v >= DrumaticRows || v == k || p.seatOf(PkDrumatic, v) < 0; };
  bool changed = false;
  auto &seq = r.hol.unit[HuSeq];
  if (seq.kind == HkFollow && bad(seq.v[0])) {
    if (n) seq.v[0] = int16_t(others[seed % uint32_t(n)]);
    else { const HolosPatch was = r.hol;holosDrawRhythm(r.hol, seed, -1, &r.feel);if (!holosSameStructure(was, r.hol)) ++r.build; }
    changed = true;
  }
  for (int u = HuMod1; u <= HuMod4; ++u) {
    auto &m = r.hol.unit[size_t(u)];
    if (m.kind == HkLink && bad(m.v[0]) && n) { m.v[0] = int16_t(others[(seed >> 3) % uint32_t(n)]);changed = true; }
  }
  return changed;
}
} // namespace

void parliamentDrawSeat(Editor &e, int k, uint32_t seed) {
  if (!e.parliament || k < 0 || k >= ParliamentPlaces) return;
  auto &p = *e.parliament;const auto &s = p.seat[size_t(k)];const int i = s.index;
  switch (s.kind) {
    case PkTracker: {   // the TRACKER's X held: a new sound for the track's instrument, then its notes
      const int track = e.track, column = e.column;const bool shift = e.shift;
      e.track = i;e.shift = false;e.editing = false;
      e.column = 1;e.randomizeColumn();
      e.column = 0;e.randomizeColumn();e.soundThatSpeaks(i);
      e.track = track;e.column = column;e.shift = shift;
      e.notice.clear();
      break;
    }
    case PkDrumatic: {  // any drum machine, a whole row from any of its recipes (SHIFT + X)
      auto &d = *p.drumatic;
      int engine = int(seed % uint32_t(DrumaticEngines));
      if (engine == DeMorphine && !morphineThere()) engine = int(mixSeed(seed, 34) % uint32_t(DeMorphine));   // (without its waves it could not sound)
      drumaticSetRowEngine(d, i, engine, mixSeed(seed, 1));
      drumaticDrawRow(d, i, mixSeed(seed, 2), -1);
      fitDrumaticRow(p, d, i, mixSeed(seed, 3));
      ++d.revision;
      break;
    }
    case PkGranola: {   // a source that needs no sample (SYNTH, LILLIPUT, WEASEL, HOLOS, ATOMSMASH, CHOWN, TESTY, CIRCUITS, GARDEN, AUDREY, LYRA, KNOSSOS, METALBOX, VAULT's machines), a whole new patch (SHIFT + X); not CORPUS or HUMUS, which need some
      auto &g = *p.granola;auto &t = g.track[size_t(i)];
      const GranolaTrackState was = t;   // (what is locked on its page stays)
      int source = 1 + int(seed % uint32_t(14 + vaultMachines()));   // (14 and on: VAULT's; the last: THRIFTY)
      const bool thrifty = source == 14 + vaultMachines();
      if (source >= 14 && !thrifty && !vaultThere(source - 14)) source = 14 + int(mixSeed(seed, 33) % uint32_t(VmMore));   // (it could not sound)
      t.thrifty = thrifty;t.luna = source - 14 == VmLuna && !thrifty;t.synth = (source == 1 || source >= 13) && !t.luna && !thrifty;t.lilliput = source == 2;t.weasel = source == 3;t.holos = source == 4;t.atom = source == 5;t.chown = source == 6;t.testy = source == 7;t.circuits = source == 8;t.garden = source == 9;t.audrey = source == 10;t.lyra = source == 11;t.knossos = source == 12;t.humus = false;   // (HUMUS needs something to loop: never drawn into an empty seat)
      t.steps.clear();t.stepTicks = 0;
      if (t.thrifty) granolaThriftyDraw(t, -1, mixSeed(seed, 23));   // (likewise)
      else if (t.luna) granolaLunaDraw(t, -1, mixSeed(seed, 22));   // (VAULT's too, but a SOURCE of its own)
      else if (t.knossos) granolaKnossosDraw(t, -1, mixSeed(seed, 21));   // (likewise)
      else if (t.lyra) granolaLyraDraw(t, -1, mixSeed(seed, 20));   // (likewise)
      else if (t.audrey) granolaAudreyDraw(t, -1, mixSeed(seed, 19));   // (likewise)
      else if (t.garden) granolaGardenDraw(t, -1, mixSeed(seed, 18));   // (likewise)
      else if (t.circuits) granolaCircuitsDraw(t, -1, mixSeed(seed, 17));   // (likewise)
      else if (t.testy) granolaTestyDraw(t, -1, mixSeed(seed, 16), p.root, p.scale);   // (with nothing fed: one that plays by itself)
      else if (t.chown) granolaChownDraw(t, -1, mixSeed(seed, 15));   // (a recipe, a little moved)
      else if (t.atom) granolaAtomDraw(t, -1, mixSeed(seed, 9));   // (a recipe, a little moved; LOOP and STREAM play NOISE without a sample)
      else if (t.holos) granolaHolDraw(t, mixSeed(seed, 4), -1);
      else if (t.weasel) granolaWslDraw(t, mixSeed(seed, 5), -1);
      else if (t.lilliput) { granolaLilDraw(t, mixSeed(seed, 6), -1);t.width = .5f; }
      else { granolaTakeSynth(t, source == 1 ? 0 : source - 12);granolaDrawSynthSound(t.syn, -1, mixSeed(seed, 7));granolaDrawSynthLine(t.syn, mixSeed(seed, 8));t.name = granolaSynthRecipeName(t.syn);++t.synthSerial; }
      granolaKeepLocked(t, was);
      g.heads[size_t(i)]++;++g.revision;
      break;
    }
    case PkArsonist: {  // a member of any style (ANY: chosen quietly), any instrument, its sound and a part
      auto &a = *p.arsonist;
      static const int engines[] = {AeRhythm, AeLead, AeBass, AeDrums, AeObrador, AeHive, AeOrchestra, AeVap, AeFmDrums};
      const int engine = engines[seed % (sizeof engines / sizeof *engines)];
      arsNewMemberStyle(a, i, mixSeed(seed, 9));
      arsSetEngine(a, i, engine, mixSeed(seed, 10));
      const int riff = std::clamp(a.riffSelected, 0, ArsonistRiffs - 1);
      a.riff[size_t(riff)].lineup |= uint32_t(1u << i);
      arsMemberAnew(a, riff, i, mixSeed(seed, 13));   // (any style, a sound for it and a part of it, never the loop's intro)
      ++a.revision;
      break;
    }
    case PkVault: {     // a new sound from any recipe (VAULT's SHIFT + X); its MIDI stays
      auto &a = p.vault[size_t(i)]; if (!a) break;
      a->seed = mixSeed(seed, 53) | 1u;vaultDraw(a->patch, std::max(0, a->patch.machine), -1, a->seed);a->seq.targets = 0;++a->revision;
      break;
    }
    case PkSeance: if (p.seance) { seanceBlank(*p.seance, mixSeed(seed, 61) | 1u); } break;   // (a new piece)
    case PkFireflies: {  // a whole new system from any recipe (FIREFLIES' SHIFT + X)
      auto &a = p.fireflies[size_t(i)]; if (!a) break;
      int r = -1; a->seed = mixSeed(seed, 56) | 1u; { const auto was = a->patch; a->patch = firefliesDraw(r, a->seed); firefliesMixerKept(a->patch, was); } a->selected = 0; ++a->revision;
      break;
    }
    case PkUniverse: {  // a whole new system from any recipe (UNIVERSE's SHIFT + X), within a seat's share of the CPU
      auto &a = p.universe[size_t(i)]; if (!a) break;
      int r = -1; a->seed = mixSeed(seed, 51) | 1u; a->patch = uniDraw(r, a->seed, uniSeatLimits); a->building = false; a->selected = a->knob = 0; a->scroll = -1; uniNumber(*a); ++a->revision;
      break;
    }
    case PkPlexus: {    // a whole new Game from any recipe (PLEXUS's SHIFT + X): the loop goes on
      auto &a = p.plexus[size_t(i)];
      if (!a) break;
      plexusDrawGame(a->now.game, int(seed % uint32_t(PlexusRecipes)), mixSeed(seed, 47));plexusCheck(a->now.game);a->now.gameNumber = 0;
      ++a->gameSerial;++a->revision;
      break;
    }
    case PkAttic: {     // a whole new patch from any recipe (ATTIC's SHIFT + X), within a seat's share of the CPU
      auto &a = p.attic[size_t(i)];
      if (!a) a = std::make_shared<AtticState>();
      const AtticState was = *a;   // (in place: the editor may show it; its identity, snapshots and revision stay)
      atticBlank(*a, mixSeed(seed, 14), atticSeatBudget);
      a->born = was.born;a->snap = was.snap;a->revision = was.revision + 1;a->morphSerial = was.morphSerial;
      a->sessionState = was.sessionState;a->morph = was.morph;a->randomMorph = was.randomMorph;a->pitchGlide = was.pitchGlide;a->level = was.level;   // (a seat is always AUTO)
      a->pan = was.pan;a->delaySend = was.delaySend;a->reverbSend = was.reverbSend;   // (its track settings stay)
      atticMorphTo(*a, AmtRandom);
      break;
    }
    default: break;
  }
  ++e.revision;++e.projectEdits;
}

bool parliamentDrawSeatPart(Editor &e, int k, bool sound, uint32_t seed) {
  if (!e.parliament || k < 0 || k >= ParliamentPlaces) return false;
  auto &p = *e.parliament;const auto &s = p.seat[size_t(k)];const int i = s.index;
  switch (s.kind) {
    case PkTracker: {   // the instrument's column (a new sound) or the NOTE column (new notes)
      const int track = e.track, column = e.column;const bool shift = e.shift;
      e.track = i;e.shift = false;e.editing = false;
      e.column = sound ? 1 : 0;e.randomizeColumn();
      e.track = track;e.column = column;e.shift = shift;
      e.notice.clear();
      break;
    }
    case PkDrumatic: {  // in the row's engine: its rhythm (X held), or its sound varied sharply (FUNC + X)
      auto &d = *p.drumatic;
      if (sound) drumaticVary(d, i, seed); else drumaticDrawRhythm(d, i, seed);
      ++d.revision;
      break;
    }
    case PkGranola: {
      auto &g = *p.granola;auto &t = g.track[size_t(i)];
      const GranolaTrackState was = t;   // (what is locked on its page stays)
      if (t.synth) {
        if (sound) { if (t.corpus()) granolaBreedCorpus(t, mixSeed(seed, 1)); else granolaDrawSynthSound(t.syn, -1, mixSeed(seed, 1));t.name = granolaSynthRecipeName(t.syn); }
        else {
          granolaDrawSynthLine(t.syn, mixSeed(seed, 2));
          if (t.laying()) { uint32_t s = mixSeed(seed, 47u) | 1u;granolaRandomizeBricks(t, s, granolaScaleSize(g.scale));++g.heads[size_t(i)]; }   // (BRICKLAYER's is its sequence)
        }
        ++t.synthSerial;
      } else if (t.humus) {   // a looper's panel, or a sharp variation
        if (sound) { humusVary(t.hum, mixSeed(seed, 45u), .75f); t.name = granolaHumusName(t); }
        else granolaHumusPart(t, seed % 2u ? KpLooper2 : KpLooper1, mixSeed(seed, 46u));
      } else if (t.thrifty) {   // its rhythm, or its sounds and supply varied sharply
        if (sound) thriftyVary(t.thr, mixSeed(seed, 48u), .75f); else thriftyDrawRhythm(t.thr, mixSeed(seed, 49u));
      } else if (t.luna) {   // its counters, registers or gates, or a variation
        const GranolaTrackState before = t;for (uint32_t k = 0; k < 6 && granolaSameLuna(before, t); ++k) if (sound) granolaLunaVary(t, mixSeed(seed, 47u + k)); else granolaLunaPart(t, 1 + int((seed + k) % 3u), mixSeed(seed, 57u + k));
      } else if (t.knossos) {   // its two sequencers, or a sharp variation
        if (sound) {   // (what it plays kept)
          const auto seq = t.kno.seq;knossosVary(t.kno, mixSeed(seed, 45u), .75f);
          t.kno.seq = seq;t.kno.stamp = knossosStamp();t.name = granolaKnossosName(t);
        } else knossosDrawSequence(t.kno, mixSeed(seed, 46u));
      } else if (t.lyra) {   // its hands, or a sharp variation
        if (sound) { lyraVary(t.lyr, mixSeed(seed, 43u), .75f); t.name = granolaLyraName(t); }
        else granolaLyraPart(t, LyHand1 + int(seed % 2u), mixSeed(seed, 44u));
      } else if (t.audrey) {   // its delay, or a sharp variation
        if (sound) { audreyVary(t.aud, mixSeed(seed, 41u), .75f); t.name = granolaAudreyName(t); }
        else granolaAudreyPart(t, ApDelay, mixSeed(seed, 42u));
      } else if (t.garden) {   // its hands, or a sharp variation
        if (sound) { gardenVary(t.gdn, mixSeed(seed, 38u), .75f); t.name = granolaGardenName(t); }
        else { granolaGardenPart(t, GpHand1, mixSeed(seed, 39u)); granolaGardenPart(t, GpHand2, mixSeed(seed, 40u)); }
      } else if (t.circuits) {   // its fingers' motion, or a sharp variation
        if (sound) { circuitsVary(t.crc, mixSeed(seed, 36u), .75f, granolaCircuitsFed(t)); t.name = granolaCircuitsName(t); }
        else granolaCircuitsPart(t, CrnHands, mixSeed(seed, 37u));
      } else if (t.testy) {   // its GENERATOR (its rhythm, when it has one), or a sharp variation
        if (sound) { testyVary(t.tst, mixSeed(seed, 34u), .75f, granolaTestyInputs(t)); t.name = granolaTestyName(t); }
        else granolaTestyPart(t, TpnGenerator, mixSeed(seed, 35u), p.root, p.scale);
      } else if (t.chown) {   // its cursors placed anew (as CHOWN's X held), or its sound varied sharply in its recipe
        if (sound) { chownVary(t.chw, mixSeed(seed, 32u), .75f); t.name = granolaChownName(t); }
        else granolaChownPlace(t, mixSeed(seed, 33u));
      } else if (t.atom) {   // its sequence, or its sound and glitch, from its family's recipes (as ATOMSMASH's X held)
        granolaAtomPart(t, sound ? 6 : 1, mixSeed(seed, sound ? 31u : 30u));
      } else if (t.holos) {   // its SEQ, or its voice and the rest of the rack (the SEQ kept)
        if (!sound) granolaHolDrawValues(t, HuSeq, mixSeed(seed, 3));
        else {
          granolaHolSwap(t, HuVoice, mixSeed(seed, 4));
          for (int u = HuPartner; u < HolosUnits; ++u) granolaHolDrawValues(t, u, mixSeed(seed, 5 + uint32_t(u)));
        }
      } else if (t.weasel) {  // its SEQUENCER, or every other module
        if (!sound) granolaWslDrawModule(t, WSL_SEQUENCER, mixSeed(seed, 20));
        else for (int m = 0; m < WSL_MODULES; ++m) if (m != WSL_SEQUENCER) granolaWslDrawModule(t, m, mixSeed(seed, 21 + uint32_t(m)));
      } else if (t.lilliput) {   // a feedback patch: a sound, no sequence
        if (!sound) return false;
        granolaLilDraw(t, mixSeed(seed, 40), -1);t.width = .5f;
      } else return false;
      granolaKeepLocked(t, was);
      ++g.revision;
      break;
    }
    case PkArsonist: {  // the member's sound, or its part in the riff playing
      auto &a = *p.arsonist;
      if (sound) arsDrawSound(a, i, mixSeed(seed, 11));
      else {   // (drums: another pattern in their part; the others: another part of their genre and style)
        const int riff = std::clamp(a.riffSelected, 0, ArsonistRiffs - 1);
        if (arsDrumEngine(a.track[size_t(i)].engine)) arsMemberPattern(a, riff, i, mixSeed(seed, 12));
        else if (!arsMemberAnyPart(a, riff, i, mixSeed(seed, 12))) return false;   // (its style's recipe has none for it)
      }
      ++a.revision;
      break;
    }
    case PkVault: {     // its sound: a variation in its recipe (VAULT's FUNC + X); its sequence: a new one (SHIFT + B held)
      if (!p.vault[size_t(i)] || p.vault[size_t(i)]->patch.machine < 0) return false;
      auto &a = *p.vault[size_t(i)]; if (sound) vaultVary(a.patch, mixSeed(seed, 54)); else vaultSeqRoll(a, VaAll, mixSeed(seed, 55));++a.revision;
      break;
    }
    case PkSeance: return false;
    case PkFireflies: {  // its rhythm anew, or its colours; the other kept
      if (!p.fireflies[size_t(i)]) return false;
      auto &a = *p.fireflies[size_t(i)]; if (sound) firefliesDrawSound(a.patch, mixSeed(seed, 57)); else firefliesDrawRhythm(a.patch, mixSeed(seed, 58)); ++a.revision;
      break;
    }
    case PkUniverse: {  // no sequence of its own to draw; its sound: a variation in its recipe (UNIVERSE's FUNC + X)
      if (!sound || !p.universe[size_t(i)]) return false;
      auto &a = *p.universe[size_t(i)]; a.patch = uniVary(a.patch, mixSeed(seed, 52), uniSeatLimits); uniNumber(a); ++a.revision;
      break;
    }
    case PkPlexus: {    // no sequence; its Game varied (PLEXUS's FUNC + X)
      if (!sound || !p.plexus[size_t(i)]) return false;
      auto &a = *p.plexus[size_t(i)];
      plexusVaryGame(a.now.game, mixSeed(seed, 48));plexusCheck(a.now.game);a.now.gameNumber = 0;++a.revision;
      break;
    }
    case PkAttic: {     // no sequence; its sound: a variation in its recipe (ATTIC's FUNC + X)
      if (!sound || !p.attic[size_t(i)]) return false;
      auto &a = *p.attic[size_t(i)];
      a.patch = atticVary(a.patch, a.recipe, mixSeed(seed, 15));a.activeSnap = -1;
      atticMorphTo(a, AmtRandom);++a.revision;
      break;
    }
    default: return false;
  }
  ++e.revision;++e.projectEdits;
  return true;
}

bool parliamentAddSeat(Editor &e, int k, int kind, uint32_t seed) {
  if (!e.parliament || k < 0 || k >= ParliamentPlaces || kind <= PkEmpty || kind >= ParliamentKinds) return false;
  auto &p = *e.parliament;
  int index = -1;
  for (int i = 0; i < parliamentCapacity(kind) && index < 0; ++i) if (p.seatOf(kind, i) < 0) index = i;
  if (index < 0) return false;
  if (p.seat[size_t(k)].kind != PkEmpty) parliamentEmptySeat(e, k);
  p.seat[size_t(k)] = ParliamentSeat{};
  p.seat[size_t(k)].kind = kind;p.seat[size_t(k)].index = index;
  if (kind == PkPlexus && p.plexus[size_t(index)]) {   // a blank looper, hearing every other seat (those taken later too)
    plexusBlank(*p.plexus[size_t(index)], mixSeed(seed, 49));
    p.plexus[size_t(index)]->now.input.mask = uint16_t(0xff & ~(1u << k));
  }
  if (kind == PkVault && p.vault[size_t(index)]) vaultBlank(*p.vault[size_t(index)], 0, mixSeed(seed, 55), index + 1);   // (each on its own MIDI channel: 1 to 4)
  if (kind == PkFireflies && p.fireflies[size_t(index)]) firefliesBlank(*p.fireflies[size_t(index)], mixSeed(seed, 59), true);
  parliamentDrawSeat(e, k, seed);
  ++p.revision;
  parliamentSync(e);
  return true;
}

void parliamentEmptySeat(Editor &e, int k) {
  if (!e.parliament || k < 0 || k >= ParliamentPlaces) return;
  auto &p = *e.parliament;auto &s = p.seat[size_t(k)];const int i = s.index;
  switch (s.kind) {
    case PkTracker: e.project.tracks[size_t(i)] = Track{};++e.project.trackReset[size_t(i)];break;
    case PkDrumatic: { auto &d = *p.drumatic;const uint64_t build = d.row[size_t(i)].build;d.row[size_t(i)] = DrumaticRow{};d.row[size_t(i)].build = build + 1;++d.revision;break; }
    case PkGranola: { auto &g = *p.granola;g.track[size_t(i)] = GranolaTrackState{};g.heads[size_t(i)]++;g.reload[size_t(i)]++;++g.revision;break; }
    case PkArsonist: { auto &a = *p.arsonist;a.track[size_t(i)].engine = AeOff;for (auto &rf : a.riff) rf.lineup &= ~uint32_t(1u << i);++a.revision;break; }
    case PkAttic: if (auto &a = p.attic[size_t(i)]) { a->patch = AtticPatch{};a->playing = false;a->pan = a->delaySend = a->reverbSend = 0;a->level = 0.8f;++a->revision; } break;
    case PkPlexus: if (auto &a = p.plexus[size_t(i)]) plexusBlank(*a, a->seed);break;
    case PkVault: if (auto &a = p.vault[size_t(i)]) { const uint64_t born = a->born, rev = a->revision;*a = VaultState{};a->born = born;a->revision = rev + 1; } break;
    case PkSeance: if (p.seance) { p.seance->playing = false;++p.seance->revision; } break;
    case PkFireflies: if (auto &a = p.fireflies[size_t(i)]) { a->playing = false;a->pan = a->delaySend = a->reverbSend = 0;a->level = .8f;a->clock = true;++a->revision; } break;
    case PkUniverse: if (auto &a = p.universe[size_t(i)]) { a->patch = UniPatch{};a->playing = a->building = false;a->pan = a->delaySend = a->reverbSend = 0;a->level = .8f;++a->revision; } break;
    default: break;
  }
  s = ParliamentSeat{};
  if (p.focus == k) p.focus = -1;
  ++p.revision;++e.revision;++e.projectEdits;
  parliamentSync(e);
}

// ---------------------------------------------------------------- the session, written into the appliances
bool parliamentSync(Editor &e) {
  if (!e.parliament) return false;
  auto &p = *e.parliament;
  bool trackerChanged = false;
  // the transport: running while any seat plays
  const bool run = p.anyPlaying() || p.leaving;
  bool started = false;
  if (run && !p.running) { p.running = true;++p.starts;started = true; }
  if (!run && p.running) p.running = false;
  // ---- the TRACKER (the editor's own project): its tempo and key, the transport, each track playing or not
  {
    auto &d = e.sessionDefaults;
    const bool overridden = e.patternOverrides.bpm != 0 || e.patternOverrides.root != 255 || e.patternOverrides.scale != 255;
    if (d.bpm != p.tempo || d.root != p.root || d.scale != p.scale || overridden || e.project.bpm != p.tempo || e.project.root != p.root || e.project.scale != p.scale) {
      d.bpm = uint16_t(p.tempo);d.root = uint8_t(p.root);d.scale = uint8_t(p.scale);e.patternOverrides = PatternOverrides{};
      e.applyMusicalSettings();trackerChanged = true;
    }
    if (e.playing != p.running) { e.playing = p.running;trackerChanged = true; }
    for (int t = 0; t < Tracks; ++t) {
      const int k = p.seatOf(PkTracker, t);
      const bool mute = k < 0 || (!e.orchestraMode && !p.sounding(k)) || !p.audible(k);   // (in ORCHESTRA a stopped one rings: its loop keeps the release)
      auto &tr = e.project.tracks[size_t(t)];
      if (tr.mute != mute || tr.solo) { tr.mute = mute;tr.solo = false;trackerChanged = true; }
    }
    if (trackerChanged) { ++e.revision;++e.projectEdits; }
  }
  // ---- GRANOLA
  if (p.granola) {
    auto &g = *p.granola;bool changed = false;
    if (g.root != p.root || g.scale != p.scale || !g.keySet) {
      g.root = p.root;g.scale = p.scale;g.keySet = true;changed = true;
      for (auto &t : g.track) if (t.synth) ++t.synthSerial;   // the SYNTH lines are in the key
    }
    if (g.hostTempo != p.tempo) { g.hostTempo = p.tempo;changed = true; }
    if (g.fx != p.fx) { g.fx = p.fx;changed = true; }
    if (g.lifeblood || g.perf) { g.lifeblood = false;g.perf = false;changed = true; }
    for (int i = 0; i < GranolaTracks; ++i) {
      const int k = p.seatOf(PkGranola, i);auto &t = g.track[size_t(i)];
      const bool playing = k >= 0 && p.sounding(k), mute = k < 0 || !p.audible(k);
      if (t.playing != playing || t.mute != mute || t.solo) { t.playing = playing;t.mute = mute;t.solo = false;changed = true; }
    }
    if (changed) ++g.revision;
  }
  // ---- DRUMATIC: every row there to be seen (the seats decide which play), the clock running with the transport
  if (p.drumatic) {
    auto &d = *p.drumatic;bool changed = false;
    if (d.tempo != p.tempo || d.root != p.root || d.scale != p.scale || d.rows != DrumaticRows || d.hostRun != p.running) {
      d.tempo = p.tempo;d.root = p.root;d.scale = p.scale;d.rows = DrumaticRows;d.hostRun = p.running;changed = true;
    }
    if (d.fx != p.fx) { d.fx = p.fx;changed = true; }
    if (d.lifeblood || d.perf || d.plus) { d.lifeblood = false;d.perf = false;d.plus = false;d.pad = {};changed = true; }
    for (int i = 0; i < DrumaticRows; ++i) {
      const int k = p.seatOf(PkDrumatic, i);auto &r = d.row[size_t(i)];
      const bool playing = k >= 0 && p.sounding(k), mute = k < 0 || !p.audible(k);
      if (r.playing != playing || r.mute != mute || r.solo) { r.playing = playing;r.mute = mute;r.solo = false;changed = true; }
      if (k >= 0 && fitDrumaticRow(p, d, i, mixSeed(uint32_t(r.seed) ^ uint32_t(i), 13))) changed = true;
    }
    if (changed) ++d.revision;
  }
  // ---- ARSONIST: MANUAL, ANY (each member a style of its own), one part looping at PARLIAMENT's tempo
  if (p.arsonist) {
    auto &a = *p.arsonist;bool changed = false;
    if (a.keyRoot != p.root || a.keyScale != p.scale) { arsSetKey(a, p.root, p.scale);changed = true; }
    for (auto &rf : a.riff) if (rf.drawn && rf.tempo != p.tempo) { rf.tempo = p.tempo;changed = true; }
    if (a.mode != 1 || a.any != 2) { a.mode = 1;a.any = 2;changed = true; }
    if (a.fx != p.fx) { a.fx = p.fx;changed = true; }
    if (a.sections() < 1) { a.song[0] = ArsSection{int8_t(std::clamp(a.riffSelected, 0, ArsonistRiffs - 1)), 2, AxFill};changed = true; }
    const int riff = std::max(0, int(a.song[0].riff));
    if (!a.loopRiff || a.riffSelected != riff || a.songRow != 0) { a.loopRiff = true;a.riffSelected = riff;a.songRow = 0;changed = true; }
    if (a.playing != p.running) {
      a.playing = p.running;
      if (a.playing) { a.cueSection = 0;a.cueAtBar = false;++a.cue; }
      changed = true;
    }
    for (int i = 0; i < ArsonistTracks; ++i) {
      const int k = p.seatOf(PkArsonist, i);auto &t = a.track[size_t(i)];
      const bool playing = k >= 0 && p.sounding(k), mute = k < 0 || !p.audible(k);
      if (k < 0 && t.engine != AeOff) { t.engine = AeOff;changed = true; }
      if (t.playing != playing || t.mute_ != mute || t.solo) { t.playing = playing;t.mute_ = mute;t.solo = false;changed = true; }
      auto &rf = a.riff[size_t(riff)];
      if (k >= 0 && !(rf.lineup >> i & 1)) { rf.lineup |= uint32_t(1u << i);changed = true; }
    }
    if (changed) ++a.revision;
  }
  // ---- ATTIC: each seated ATTIC set playing while its seat sounds (the audio's gate keeps it to the bar)
  for (int i = 0; i < AtticRackTracks; ++i) {
    auto &a = p.attic[size_t(i)];
    if (!a) continue;
    const int k = p.seatOf(PkAttic, i);
    const bool playing = k >= 0 && p.sounding(k);
    if (a->playing != playing) a->playing = playing;   // (the main loop sends PLAY: no new patch)
  }
  // ---- UNIVERSE: each seated system plays while its seat sounds (the audio's gate keeps it to the bar)
  for (int i = 0; i < UniRackTracks; ++i) if (auto &a = p.universe[size_t(i)]) { const int k = p.seatOf(PkUniverse, i); a->playing = k >= 0 && p.sounding(k); }
  // ---- VAULT: PLAY is each seat's own sequence; what comes over MIDI is heard whether it plays or not
  for (int i = 0; i < VaultRackTracks; ++i) if (auto &a = p.vault[size_t(i)]) { const int k = p.seatOf(PkVault, i); a->playing = k >= 0 && p.sounding(k); }
  // ---- FIREFLIES: each seated group plays while its seat sounds (the audio's gate keeps it to the bar)
  for (int i = 0; i < FirefliesRackTracks; ++i) if (auto &a = p.fireflies[size_t(i)]) { const int k = p.seatOf(PkFireflies, i); a->playing = k >= 0 && p.sounding(k); }
  // ---- SEANCE: in the session's key
  if (auto &a = p.seance; a && p.seatOf(PkSeance, 0) >= 0) {
    a->playing = p.sounding(p.seatOf(PkSeance, 0));
    if (a->root != p.root || a->scale != p.scale) { a->root = p.root;a->scale = p.scale;++a->revision; }
  }
  // ---- PLEXUS: each seated looper plays while its seat sounds
  for (int i = 0; i < PlexusRackTracks; ++i) {
    auto &a = p.plexus[size_t(i)];
    if (!a) continue;
    const int k = p.seatOf(PkPlexus, i);
    const bool playing = k >= 0 && p.sounding(k);
    if (a->now.playing != playing) { a->now.playing = playing;plexusSend(*a, PcPlay, playing); }
  }
  // ---- the seat open: its track chosen in its appliance
  if (p.focus >= 0 && p.focus < ParliamentPlaces) {
    const auto &s = p.seat[size_t(p.focus)];
    if (s.kind == PkTracker && e.track != s.index) { e.track = s.index;e.editing = false; }
    else if (s.kind == PkGranola && p.granola) p.granola->selected = s.index;
    else if (s.kind == PkDrumatic && p.drumatic) p.drumatic->selected = s.index;
    else if (s.kind == PkArsonist && p.arsonist) p.arsonist->selected = s.index;
  }
  (void)started;
  return trackerChanged;
}

// ---------------------------------------------------------------- SNAPSHOTS
void parliamentStoreSnapshot(Editor &e, int slot) {
  if (!e.parliament || slot < 0 || slot >= ParliamentSnapshots) return;
  auto &p = *e.parliament;
  auto &n = p.snapshots[size_t(slot)];
  std::copy_n(p.seat.begin(), size_t(ParliamentSeats), n.seat.begin());n.tempo = p.tempo;n.root = p.root;n.scale = p.scale;n.fx = p.fx;n.lifeblood = p.lifeblood;
  n.network = e.parliamentLifeblood ? std::make_shared<const LifebloodState>(lifebloodState(*e.parliamentLifeblood)) : nullptr;
  p.stored[size_t(slot)] = true;p.activeSnapshot = slot;
  // each appliance's tracks in its own snapshot of the same number
  e.savePattern(slot);
  if (p.granola) granolaStoreSnapshot(*p.granola, slot, nullptr);
  if (p.drumatic) drumaticStoreSnapshot(*p.drumatic, slot, nullptr);
  if (p.arsonist) {
    auto c = std::make_shared<ArsonistState>(*p.arsonist);
    c->snap = {};c->plan = {};c->clip.reset();
    p.arsonist->snap[size_t(slot)] = c;
  }
  for (auto &a : p.attic)   // each ATTIC its machine in its own snapshot of the same number
    if (a) {
      auto c = std::make_shared<AtticState>();
      c->patch = a->patch;c->recipe = a->recipe;c->seed = a->seed;c->morph = a->morph;c->randomMorph = a->randomMorph;c->level = a->level;c->playing = a->playing;
      c->pan = a->pan;c->delaySend = a->delaySend;c->reverbSend = a->reverbSend;
      a->snap[size_t(slot)] = c;
    }
  for (auto &a : p.universe) if (a) a->snap[size_t(slot)] = a->patch.mod.empty() ? nullptr : uniKeep(*a);   // each UNIVERSE likewise
  for (auto &a : p.vault) if (a) a->snap[size_t(slot)] = a->patch.machine < 0 ? nullptr : vaultKeep(*a);   // each VAULT likewise
  for (int i = 0; i < FirefliesRackTracks; ++i) if (auto &a = p.fireflies[size_t(i)]) a->snap[size_t(slot)] = p.seatOf(PkFireflies, i) < 0 ? nullptr : firefliesKeep(*a);   // each FIREFLIES seated
  for (int i = 0; i < PlexusRackTracks; ++i)   // each seated PLEXUS, with its loop (the main loop reads it from the memory)
    if (auto &a = p.plexus[size_t(i)]; a && p.seatOf(PkPlexus, i) >= 0) a->store.push_back(slot);
}

bool parliamentRecallSnapshot(Editor &e, int slot, double leaveBar) {
  if (!e.parliament || slot < 0 || slot >= ParliamentSnapshots || !e.parliament->stored[size_t(slot)]) return false;
  auto &p = *e.parliament;const auto &n = std::as_const(p.snapshots)[size_t(slot)];
  // on the bar (leaveBar): the seats playing now and stopped by the snapshot play on to the bar line (the same track
  // in the same seat), then let go there
  uint8_t leaving = 0;
  if (leaveBar >= 0 && p.running)
    for (int k = 0; k < ParliamentSeats; ++k) {
      const auto &was = p.seat[size_t(k)], &will = n.seat[size_t(k)];
      if (was.kind != PkEmpty && was.playing && !will.playing && was.kind == will.kind && was.index == will.index) leaving |= uint8_t(1u << k);
    }
  p.leaving = leaving;p.leaveBar = leaving ? leaveBar : 0;p.cuedSnapshot = -1;
  // the seats exactly as they were stored, PLAY included: a snapshot is the machine's state (a seat stopped then stops
  // now; one playing then plays, a seat that was stopped joining on the next bar from its first step)
  const std::array<ParliamentSeat, ParliamentSeats> seats = n.seat;
  std::copy(seats.begin(), seats.end(), p.seat.begin());p.tempo = n.tempo;p.root = n.root;p.scale = n.scale;p.fx = n.fx;p.lifeblood = n.lifeblood;
  if (e.parliamentLifeblood && n.network) { lifebloodApply(*e.parliamentLifeblood, *n.network);e.parliamentLifeblood->network.generation = ++e.lbGeneration; }
  // the TRACKER's pattern of the same number (its tracks keep their place in time)
  if (e.patterns[size_t(slot)].state) {
    const auto resets = e.project.trackReset;const int track = e.track;
    e.loadPattern(slot);
    e.project.trackReset = resets;e.track = track;
  }
  if (p.granola && p.granola->stored[size_t(slot)]) granolaRecallSnapshot(*p.granola, slot, nullptr);
  if (p.drumatic && p.drumatic->stored[size_t(slot)]) drumaticRecallSnapshot(*p.drumatic, slot, nullptr);
  if (p.arsonist && p.arsonist->snap[size_t(slot)]) {
    auto &a = *p.arsonist;const auto sn = a.snap[size_t(slot)];
    a.track = sn->track;a.riff = sn->riff;a.song = sn->song;a.style = sn->style;a.tuning = sn->tuning;a.seed = sn->seed;
    ++a.revision;
  }
  for (auto &a : p.attic)   // each ATTIC as it was, over its MORPH (SNAPSHOTS)
    if (a && a->snap[size_t(slot)]) {
      const auto &n = *a->snap[size_t(slot)];
      a->patch = n.patch;a->recipe = n.recipe;a->seed = n.seed;a->level = n.level;a->activeSnap = slot;
      a->pan = n.pan;a->delaySend = n.delaySend;a->reverbSend = n.reverbSend;
      atticMorphTo(*a, AmtSnapshots);
      ++a->revision;
    }
  for (auto &a : p.universe) if (a && a->snap[size_t(slot)]) { const auto keep = a->snap[size_t(slot)];uniTake(*a, *keep);a->activeSnap = slot;++a->revision; }
  for (auto &a : p.vault) if (a && a->snap[size_t(slot)]) { const auto keep = a->snap[size_t(slot)];vaultTake(*a, *keep);a->activeSnap = slot;++a->revision; }
  for (auto &a : p.fireflies) if (a && a->snap[size_t(slot)]) { const auto keep = a->snap[size_t(slot)];firefliesTake(*a, *keep);a->activeSnap = slot;++a->revision; }
  for (int i = 0; i < PlexusRackTracks; ++i)   // each PLEXUS seated in it, its loop on the bar
    if (auto &a = p.plexus[size_t(i)]; a && p.seatOf(PkPlexus, i) >= 0) { if (a->stored[size_t(slot)]) plexusRecall(*a, slot, leaveBar >= 0); }
  if (p.focus >= 0 && p.seat[size_t(p.focus)].kind == PkEmpty) p.focus = -1;
  p.activeSnapshot = slot;++p.revision;++e.revision;
  parliamentSync(e);
  return true;
}

bool parliamentTick(Editor &e) {
  if (!e.parliament) return false;
  auto &p = *e.parliament;bool changed = false;
  if (p.leaving && (!p.running || p.beat >= p.leaveBar - 1e-9)) { p.leaving = 0;++p.revision;parliamentSync(e);changed = true; }
  if (p.cuedSnapshot >= 0) {
    if (!p.running) { p.cuedSnapshot = -1;return true; }   // (stopped meanwhile: nothing to wait for)
    // recalled a little before the bar (the UI's pace): the seats it starts wait for the bar line in the audio, those
    // it stops play on to it, both to the sample
    constexpr double Lookahead = 0.12;   // seconds
    const double nextBar = (std::floor(p.beat / 4 + 1e-9) + 1) * 4;
    if ((nextBar - p.beat) * 60.0 / std::max(1, p.tempo) <= Lookahead) {
      const int slot = p.cuedSnapshot;
      parliamentRecallSnapshot(e, slot, nextBar);
      if (e.parliamentLifeblood && !e.parliamentLifeblood->network.live(e.lbVertex)) e.lbVertex = LifebloodOut;
      changed = true;
    }
  }
  return changed;
}
} // namespace amalthea
