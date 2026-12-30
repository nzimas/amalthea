// PARLIAMENT's controls (docs/PARLIAMENT.md).
//   CHAMBER      the eight seats (two rows of four): the cross (or F1 / F2) chooses one. ENTER: an empty seat offers the
//                appliances (TRACKER, DRUMATIC, GRANOLA, ARSONIST, ATTIC, PLEXUS: LEFT / RIGHT, ENTER takes one, a new track drawn in
//                it); a seat holding one opens its track, worked with its own appliance's pages and gestures.
//                B: the seat's own settings page. PLAY starts and stops the seat (it joins on the next bar); SHIFT + PLAY
//                every seat. X held: the seat's track drawn anew; SHIFT + A held a new sequence (the sound kept); SHIFT +
//                X held a new sound (the sequence kept). SHIFT + ENTER: EMPTY the seat (KEEP / EMPTY).
//   A SEAT       its appliance's pages, as in that appliance, but: F1 / F2 move to the previous or next seat; BACK (or
//                HOME) from its main page returns to the chamber; PLAY is the seat's (SHIFT + PLAY every seat); Y,
//                FUNC + bottom-middle, bottom-middle and SHIFT + bottom-middle are PARLIAMENT's (below); the appliances'
//                own performance modes (GRANOLA's PERF, DRUMATIC's PERFORMANCE) are off: LIFEBLOOD performs.
//   Y            LIFEBLOOD with the eight seats as its inputs; BACK (or F1) returns to the chamber.
//   FUNC + bottom-middle  the MIXER: LEVEL, MUTE and SOLO per seat.
//   Bottom-middle  SNAPSHOTS: the whole machine (tap recalls, hold stores); SHIFT + bottom-middle SESSIONS (tap loads,
//                hold saves; + above them: a blank session; ENTER: SESSION SETTINGS: TEMPO (TEMPO, ROOT, SCALE),
//                DELAY, REVERB, COMP; F1 / F2 the tab).
#include "core.hpp"
#include "parliament.hpp"
#include "arsonist.hpp"
#include "arsonist_gen.hpp"
#include "attic.hpp"
#include "drumatic.hpp"
#include "lifeblood.hpp"
#include "plexus.hpp"
#include "universe.hpp"
#include "vault.hpp"
#include "fireflies.hpp"
#include "seance.hpp"
#include <chrono>
#include <algorithm>
#include <cmath>
namespace amalthea {
namespace {
bool parliamentPage(Page p) { return p == Page::ParliamentChamber || p == Page::ParliamentSnapshots || p == Page::ParliamentSessions || p == Page::ParliamentSettings || p == Page::ParliamentMixer; }
// The page a seat opens on (its appliance's main page), and its settings page.
Page basePage(int kind) { return kind == PkTracker ? Page::Pattern : kind == PkDrumatic ? Page::DrumaticRow : kind == PkGranola ? Page::GranolaTrack : kind == PkAttic ? Page::AtticChain : kind == PkPlexus ? Page::PlexusPanel : kind == PkUniverse ? Page::UniverseRack : kind == PkVault ? Page::VaultPanel : kind == PkFireflies ? Page::FirefliesRing : kind == PkSeance ? Page::SeancePiece : Page::ArsonistTrack; }
Page settingsPage(int kind) { return kind == PkTracker ? Page::Track : kind == PkDrumatic ? Page::DrumaticSettings : kind == PkGranola ? Page::GranolaSettings : kind == PkAttic ? Page::AtticSettings : kind == PkPlexus ? Page::PlexusSettings : kind == PkUniverse ? Page::UniverseSettings : kind == PkVault ? Page::VaultSettings : kind == PkFireflies ? Page::FirefliesSettings : kind == PkSeance ? Page::SeanceSettings : Page::ArsonistSettings; }
}

int Editor::parliamentFocusKind() const {
  if (!parliament || parliament->focus < 0 || parliament->focus >= ParliamentPlaces) return PkEmpty;
  return parliament->seat[size_t(parliament->focus)].kind;
}

int Editor::parliamentSeat() const { return parliament ? parliament->focus : -1; }

void Editor::openParliament() {
  static uint64_t births = 0;
  if (!parliament) {   // a blank session: eight empty seats, a random tempo, root and scale
    parliament = std::make_shared<ParliamentState>();
    auto &p = *parliament;
    p.born = ++births;
    uint32_t s = project.seed ^ 0x51a7e3c9u;
    if (entropy) s ^= randomNext(entropy);
    if (!s) s = 1;
    p.tempo = std::clamp(blankTempo(s), ParliamentTempoMin, ParliamentTempoMax);
    p.root = int(randomNext(s) % 12u);p.scale = int(randomNext(s) % uint32_t(Scales));
    // the appliances it hosts, empty (their births apart from the appliances' own: the main loop sees each new one)
    const uint64_t born = (uint64_t(1) << 40) + p.born;
    p.granola = std::make_shared<GranolaState>();p.granola->born = born;
    p.drumatic = std::make_shared<DrumaticState>();p.drumatic->born = born;p.drumatic->rows = DrumaticRows;
    p.arsonist = std::make_shared<ArsonistState>();
    arsBlank(*p.arsonist, randomNext(s) | 1u);
    for (auto &t : p.arsonist->track) t.engine = AeOff;
    for (auto &rf : p.arsonist->riff) rf.lineup = 0;
    p.arsonist->mode = 1;p.arsonist->any = 2;p.arsonist->born = born;
    for (int t = 0; t < AtticRackTracks; ++t) {   // the ATTICs: empty until seated (a seat draws its patch)
      p.attic[size_t(t)] = std::make_shared<AtticState>();
      p.attic[size_t(t)]->born = (uint64_t(1) << 41) + p.born * 8 + uint64_t(t);
      p.attic[size_t(t)]->budget = atticSeatBudget;
    }
    for (int t = 0; t < UniRackTracks; ++t) {   // the UNIVERSEs: empty until seated
      p.universe[size_t(t)] = std::make_shared<UniverseState>();
      p.universe[size_t(t)]->born = (uint64_t(1) << 43) + p.born * 8 + uint64_t(t);p.universe[size_t(t)]->limits = uniSeatLimits;
    }
    for (int t = 0; t < FirefliesRackTracks; ++t) {   // the FIREFLIES: a group each, drawn anew when seated
      auto &a = p.fireflies[size_t(t)];a = std::make_shared<FirefliesState>();a->clock = true;
      a->born = (uint64_t(1) << 45) + p.born * 8 + uint64_t(t);
    }
    p.seance = std::make_shared<SeanceState>();p.seance->born = (uint64_t(1) << 46) + p.born;   // SEANCE: no piece until it is opened
    for (int t = 0; t < VaultRackTracks; ++t) {   // the VAULTs: no synthesizer until seated
      p.vault[size_t(t)] = std::make_shared<VaultState>();
      p.vault[size_t(t)]->born = (uint64_t(1) << 44) + p.born * 8 + uint64_t(t);
    }
    for (int t = 0; t < PlexusRackTracks; ++t) {   // the PLEXUSes: blank
      p.plexus[size_t(t)] = std::make_shared<PlexusState>();
      p.plexus[size_t(t)]->born = (uint64_t(1) << 42) + p.born * 8 + uint64_t(t);
      plexusBlank(*p.plexus[size_t(t)], randomNext(s) | 1u);
    }
    // the TRACKER's tracks start empty (the editor's project: each track's instrument already drawn)
    for (int t = 0; t < Tracks; ++t) { project.tracks[size_t(t)] = Track{};++project.trackReset[size_t(t)]; }
    patterns = {};activePattern = -1;undoStack.clear();redoStack.clear();
  }
  if (!parliamentLifeblood) {
    parliamentLifeblood = std::make_shared<LifebloodSession>();
    uint32_t seed = parliamentLifeblood->seed;
    lifebloodSetInputs(parliamentLifeblood->network, ParliamentSeats, 0xff, seed);
    parliamentLifeblood->seed = seed;
  }
  lifeblood = parliamentLifeblood;
  if (!lifeblood->network.generation) lifeblood->network.generation = ++lbGeneration;
  lbInputs = ParliamentSeats;
  granola = parliament->granola;drumatic = parliament->drumatic;arsonist = parliament->arsonist;
  granolaLifeblood.reset();drumaticLifeblood.reset();
  parliamentMode = true;orchestraMode = false;
  for (auto &s : parliament->seat) s.playing = false;
  parliamentFocus(-1);
  ++parliament->revision;
  parliamentSync(*this);
}

void Editor::parliamentFocus(int k) {
  if (!parliament) return;
  auto &p = *parliament;
  granolaMode = drumaticMode = arsonistMode = atticMode = plexusMode = universeMode = vaultMode = firefliesMode = seanceMode = false;trackerNetwork = false;
  mixer = editing = recipeMenu = erasing = false;selectAnchor = -1;trackBanner = false;
  history.clear();
  if (k < 0 || k >= ParliamentPlaces || p.seat[size_t(k)].kind == PkEmpty) { p.focus = -1;page = Page::ParliamentChamber;revision++;return; }
  p.focus = k;p.selected = k;
  const auto &s = p.seat[size_t(k)];
  switch (s.kind) {
    case PkTracker: track = s.index;column = 0;row = std::min(row, columnLength(project.tracks[size_t(track)], 0) - 1);break;
    case PkGranola: granolaMode = true;p.granola->selected = s.index;break;
    case PkDrumatic: drumaticMode = true;p.drumatic->selected = s.index;p.drumatic->plus = false;break;
    case PkArsonist: arsonistMode = true;p.arsonist->selected = s.index;break;
    case PkAttic: atticMode = true;attic = p.attic[size_t(s.index)];attic->row = std::min(attic->row, 0);break;
    case PkUniverse: universeMode = true;universe = p.universe[size_t(s.index)];break;
    case PkVault: vaultMode = true;vault = p.vault[size_t(s.index)];break;
    case PkFireflies: firefliesMode = true;fireflies = p.fireflies[size_t(s.index)];break;
    case PkSeance: seanceMode = true;seance = p.seance;break;
    case PkPlexus: plexusMode = true;plexus = p.plexus[size_t(s.index)];break;
    default: break;
  }
  page = basePage(s.kind);
  revision++;
}

bool Editor::parliamentAction(Action a) {
  if (!parliament) openParliament();
  auto &p = *parliament;
  auto say = [&](const std::string &name, const std::string &value) { notice = name;noticeDetail = value;noticeMs = 900;noticeDetailSerial = ++noticeSerial; };
  auto plain = [&](const std::string &text, int ms = 1300) { notice = text;noticeDetail.clear();noticeMs = ms;++noticeSerial; };
  auto changed = [&] { ++p.revision;revision++;parliamentSync(*this); };
  auto fresh = [&](uint32_t salt) {
    uint32_t seed = project.seed ^ uint32_t(p.revision * 0x9e3779b9u) ^ uint32_t((p.selected + 1) * salt);
    if (entropy) {   // (and the moment of the press: a seat's draws never retrace the same path; tests run without)
      const uint64_t now = pressMoment();
      randomNext(entropy);entropy ^= uint32_t(now ^ (now >> 32));if (!entropy) entropy = 0x6d2b79f5u;
      seed ^= randomNext(entropy);
    }
    return seed ? seed : 1u;
  };
  auto seatName = [&](int k) { return "SEAT " + std::to_string(k + 1); };
  auto toChamber = [&] { parliamentFocus(-1); };
  auto playSeat = [&](int k) {
    if (shift) {   // SHIFT + PLAY: every seat (stops them all if any plays)
      const bool on = !p.anyPlaying();
      for (auto &s : p.seat) s.playing = on && s.kind != PkEmpty;
      plain(on ? "PLAY ALL" : "STOP ALL", 700);
    } else if (k >= 0 && p.seat[size_t(k)].kind != PkEmpty) {
      auto &s = p.seat[size_t(k)];s.playing = !s.playing;
      plain((s.playing ? "PLAY " : "STOP ") + std::to_string(k + 1), 700);
    } else { plain("EMPTY SEAT", 700);return; }
    changed();
  };
  const bool bank = a == Action::Save || a == Action::Load || a == Action::SavePattern || a == Action::LoadPattern || a == Action::SaveSession || a == Action::LoadSession;

  // ---- a seat open: its appliance's pages; PARLIAMENT keeps what is the session's
  if (p.focus >= 0 && !inLifeblood()) {
    if (p.seat[size_t(p.focus)].kind == PkEmpty) { toChamber();return true; }
    const int kind = p.seat[size_t(p.focus)].kind;
    const bool atBase = page == basePage(kind) && !(kind == PkTracker && mixer);
    if (a == Action::Back || a == Action::Home || a == Action::Dashboard) {
      if (kind == PkGranola && page == Page::GranolaTrack && granola && granola->wslPatch) return false;   // (WEASEL's PATCH closes first)
      if (kind == PkTracker && editing) { editing = false;revision++;return true; }
      if (kind == PkArsonist && page == Page::ArsonistLfo) { page = Page::ArsonistTrack;arsonist->lfoEdit = false;revision++;return true; }   // (its LFOS return to the member)
      if (kind == PkPlexus && (!atBase || (plexus && (plexus->grab || plexus->turnGame)))) return false;   // (its knob held, its inner pages first)
      if (atBase || (kind == PkArsonist && page != Page::ArsonistSettings)) { toChamber();return true; }
      if (kind == PkArsonist) { page = Page::ArsonistTrack;revision++;return true; }   // (its settings return to the track, not the band)
      if (kind == PkTracker && a != Action::Back) { page = Page::Pattern;mixer = false;revision++;return true; }
      return false;
    }
    if ((a == Action::PrevTrack || a == Action::NextTrack) && !shift && !shift2 && (atBase || page == settingsPage(kind)) && !(kind == PkPlexus && page == Page::PlexusSettings) && !(kind == PkVault && page == Page::VaultSettings) && !(kind == PkFireflies && page == Page::FirefliesSettings) && kind != PkSeance) {   // (PLEXUS's, VAULT's and FIREFLIES' settings have tabs)
      if (orchestraMode) return true;   // (one appliance over one seat: none beside it)
      int k = p.focus;
      for (int i = 0; i < ParliamentSeats; ++i) { k = (k + (a == Action::NextTrack ? 1 : ParliamentSeats - 1)) % ParliamentSeats;if (p.seat[size_t(k)].kind != PkEmpty) break; }
      const bool settings = page == settingsPage(kind);
      parliamentFocus(k);
      if (settings && p.seat[size_t(k)].kind == kind) page = settingsPage(kind);
      say(seatName(k), parliamentSeatName(*this, k));
      return true;
    }
    if (a == Action::Play) { playSeat(p.focus);return true; }
    if (a == Action::Master && shift && kind == PkVault) return false;   // (its RECIPES)
    if (a == Action::Master) { p.lifeblood = true;parliamentFocus(-1);page = Page::LifebloodField;lbVertex = LifebloodTrackBase;changed();return true; }
    if (a == Action::Mixer) { parliamentFocus(-1);page = Page::ParliamentMixer;p.mixerEdit = false;return true; }
    if (a == Action::Patterns) { parliamentFocus(-1);page = Page::ParliamentSnapshots;return true; }
    if (a == Action::Session) { parliamentFocus(-1);page = Page::ParliamentSessions;return true; }
    if (bank) return true;
    // the appliances' own performance modes are off here: LIFEBLOOD performs
    if (kind == PkGranola && a == Action::LockParams) return true;
    if (kind == PkDrumatic && ((a == Action::TrackSettings && shift2 && !shift) || (a >= Action::PerfXDown && a <= Action::PerfYUp))) return true;
    // ARSONIST: its SONG belongs to its own sessions (PARLIAMENT loops one part): A opens and closes the member's LFOS
    // (from its TRACK page), nothing more; B from its settings returns to the track
    if (kind == PkArsonist && a == Action::ColumnSettings && !shift && page != Page::ArsonistTrack && page != Page::ArsonistLfo) return true;
    if (kind == PkArsonist && a == Action::TrackSettings && !shift && page == Page::ArsonistSettings) { page = Page::ArsonistTrack;revision++;return true; }
    return false;
  }

  // ---- LIFEBLOOD over the seats: its pages are its own; BACK, HOME or F1 return (its inner pages to the field)
  if (inLifeblood()) {
    if (a == Action::Back || a == Action::Home || a == Action::Dashboard || (a == Action::PrevTrack && page == Page::LifebloodField && !shift && !shift2)) {
      if (page == Page::LifebloodField) toChamber(); else page = Page::LifebloodField;
      return true;
    }
    if (a == Action::Mixer) { page = Page::ParliamentMixer;p.mixerEdit = false;return true; }
    return false;   // PLAY included: in LIFEBLOOD it is always BYPASS
  }

  // ---- PARLIAMENT's own pages
  if (!parliamentPage(page)) page = Page::ParliamentChamber;
  if (a == Action::Back || a == Action::Home || a == Action::Dashboard) {
    if (p.choosing || p.emptyAsk) { p.choosing = p.emptyAsk = false;revision++;return true; }
    if (page != Page::ParliamentChamber) { page = Page::ParliamentChamber;p.sessionNew = false;p.mixerEdit = false;revision++; }
    return true;
  }
  if (a == Action::Play) { playSeat(p.selected);return true; }
  if (a == Action::Master) { p.lifeblood = true;page = Page::LifebloodField;lbVertex = LifebloodTrackBase;p.choosing = p.emptyAsk = false;changed();return true; }
  if (a == Action::Mixer) { const bool open = page == Page::ParliamentMixer;page = open ? Page::ParliamentChamber : Page::ParliamentMixer;p.mixerEdit = false;p.choosing = p.emptyAsk = false;revision++;return true; }
  if (a == Action::Patterns) { page = page == Page::ParliamentSnapshots ? Page::ParliamentChamber : Page::ParliamentSnapshots;p.choosing = p.emptyAsk = false;revision++;return true; }
  if (a == Action::Session) { page = page == Page::ParliamentSessions ? Page::ParliamentChamber : Page::ParliamentSessions;p.sessionNew = false;p.choosing = p.emptyAsk = false;revision++;return true; }

  // ---- SNAPSHOTS and SESSIONS
  if (page == Page::ParliamentSnapshots || page == Page::ParliamentSessions) {
    const bool snapshots = page == Page::ParliamentSnapshots;
    int &slot = snapshots ? p.snapshotSlot : p.sessionSlot;
    const int count = snapshots ? ParliamentSnapshots : ParliamentSessionSlots;
    if (!snapshots && p.sessionNew) {   // + : a blank slate, as after a restart (the files are not touched)
      if (a == Action::Down || a == Action::Left || a == Action::Right) { p.sessionNew = false;revision++; }
      else if (a == Action::Cancel || a == Action::TrackSettings) { p.sessionNew = false;page = Page::ParliamentChamber; }
      else if (a == Action::Enter) {
        parliament.reset();parliamentLifeblood.reset();openParliament();
        if (!parliamentLifeblood->network.live(lbVertex)) lbVertex = LifebloodOut;
        revision++;plain("NEW SESSION", 1000);
      }
      return true;
    }
    if (!snapshots && a == Action::Up && slot < 8) { p.sessionNew = true;revision++;return true; }
    if (a == Action::Left) slot = (slot + count - 1) % count;
    if (a == Action::Right) slot = (slot + 1) % count;
    if (a == Action::Up) slot = (slot + count - 8) % count;
    if (a == Action::Down) slot = (slot + 8) % count;
    if (a == Action::Cancel || a == Action::TrackSettings) { page = Page::ParliamentChamber;return true; }
    if (a == Action::Enter) { page = Page::ParliamentSettings;p.settingsTab = PtTempo;p.settingsField = 0;return true; }
    if (snapshots && a == Action::SavePattern) { parliamentStoreSnapshot(*this, slot);plain("SNAPSHOT " + std::to_string(slot + 1) + " STORED", 1200); }
    if (snapshots && a == Action::LoadPattern) {
      if (!p.stored[size_t(slot)]) { plain("EMPTY SNAPSHOT");return true; }
      if (p.running) { p.cuedSnapshot = slot;undoForce = true;plain("SNAPSHOT " + std::to_string(slot + 1), 1000);revision++;return true; }   // on the next bar
      if (!parliamentRecallSnapshot(*this, slot)) { plain("EMPTY SNAPSHOT");return true; }
      if (!parliamentLifeblood->network.live(lbVertex)) lbVertex = LifebloodOut;
      plain("SNAPSHOT " + std::to_string(slot + 1), 1000);
    }
    if (!snapshots && a == Action::LoadSession) p.sessionRequest = 1;
    if (!snapshots && a == Action::SaveSession) p.sessionRequest = 2;
    revision++;
    return true;
  }
  if (bank) return true;

  // ---- SESSION SETTINGS: TEMPO (TEMPO, ROOT, SCALE), DELAY, REVERB, COMP (F1 / F2)
  if (page == Page::ParliamentSettings) {
    if (a == Action::Cancel || a == Action::Enter || a == Action::TrackSettings) { page = Page::ParliamentChamber;return true; }
    if (a == Action::PrevTrack || a == Action::NextTrack) { p.settingsTab = (p.settingsTab + (a == Action::NextTrack ? 1 : ParliamentSettingsTabs - 1)) % ParliamentSettingsTabs;p.settingsField = 0;revision++;return true; }
    if (p.settingsTab == PtSpeakers) { bool moved = false;if (speakersAction(p.speakers, p.settingsField, a, moved) && moved) changed();else revision++;return true; }
    const int fields = parliamentSettingsFields(p.settingsTab);
    if (a == Action::Up) { p.settingsField = (p.settingsField + fields - 1) % fields;revision++;return true; }
    if (a == Action::Down) { p.settingsField = (p.settingsField + 1) % fields;revision++;return true; }
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    if (!d) return true;
    parliamentSettingsStep(p, p.settingsTab, p.settingsField, d, shift);
    say(parliamentSettingsFieldName(p.settingsTab, p.settingsField), parliamentSettingsValue(p, p.settingsTab, p.settingsField));
    changed();
    return true;
  }

  // ---- the MIXER: a fader per seat. LEFT/RIGHT (or F1/F2) choose the seat, UP/DOWN move its fader, ENTER its OUT
  // (the next channels an output plays; SHIFT + ENTER the ones before)
  if (page == Page::ParliamentMixer) {
    auto &s = p.seat[size_t(p.selected)];
    if (a == Action::Cancel) page = Page::ParliamentChamber;
    else if (a == Action::Enter) {
      if (s.kind != PkEmpty) { s.out = uint8_t(trackOutStep(s.out, shift ? -1 : 1, speakerMap.present));changed();say(seatName(p.selected) + " OUT", trackOutName(s.out)); }
    }
    else if (a == Action::Up || a == Action::Down) {
      if (s.kind != PkEmpty) { s.level = std::clamp(std::round((s.level + (a == Action::Up ? 1 : -1) * (shift ? .1f : .01f)) * 100) / 100, 0.f, 1.f);changed(); }
    } else if (a == Action::Left || a == Action::Right || a == Action::PrevTrack || a == Action::NextTrack)
      p.selected = (p.selected + (a == Action::Right || a == Action::NextTrack ? 1 : ParliamentSeats - 1)) % ParliamentSeats;
    revision++;
    return true;
  }

  // ---- the CHAMBER
  auto &s = p.seat[size_t(p.selected)];
  if (p.emptyAsk) {   // EMPTY the seat? KEEP / EMPTY
    if (a == Action::Left || a == Action::Right || a == Action::Up || a == Action::Down) p.emptyYes = !p.emptyYes;
    else if (a == Action::Cancel) p.emptyAsk = false;
    else if (a == Action::Enter) {
      if (p.emptyYes) { parliamentEmptySeat(*this, p.selected);plain(seatName(p.selected) + " EMPTY", 900); }
      p.emptyAsk = false;
    }
    revision++;
    return true;
  }
  if (p.choosing) {   // the appliances: TRACKER, DRUMATIC, GRANOLA, ARSONIST, ATTIC, PLEXUS, UNIVERSE, VAULT, FIREFLIES
    constexpr int Choices = ParliamentChoices;
    // the grid: LEFT / RIGHT along (wrapping), UP / DOWN a row (three across; across pages of two rows)
    if (a == Action::Left) p.chooseItem = (p.chooseItem + Choices - 1) % Choices;
    else if (a == Action::Right) p.chooseItem = (p.chooseItem + 1) % Choices;
    else if (a == Action::Up) { if (p.chooseItem >= 3) p.chooseItem -= 3; }
    else if (a == Action::Down) { if (p.chooseItem + 3 < Choices) p.chooseItem += 3; else if (p.chooseItem / 3 < (Choices - 1) / 3) p.chooseItem = Choices - 1; }
    else if (a == Action::Cancel) p.choosing = false;
    else if (a == Action::Enter) {
      const int kind = PkTracker + p.chooseItem;
      if (!parliamentAddSeat(*this, p.selected, kind, fresh(0x6b43a9b5u))) { plain(std::string(parliamentKindName(kind)) + " IS FULL", 1100);revision++;return true; }
      p.choosing = false;
      say(seatName(p.selected), parliamentSeatName(*this, p.selected));
    }
    revision++;
    return true;
  }
  if (a == Action::Left || a == Action::Right) { p.selected = (p.selected / 4) * 4 + (p.selected % 4 + (a == Action::Right ? 1 : 3)) % 4;revision++;return true; }
  if (a == Action::Up || a == Action::Down) { p.selected = (p.selected + 4) % ParliamentSeats;revision++;return true; }
  if (a == Action::PrevTrack || a == Action::NextTrack) { p.selected = (p.selected + (a == Action::NextTrack ? 1 : ParliamentSeats - 1)) % ParliamentSeats;revision++;return true; }
  if (a == Action::Enter && shift) {
    if (s.kind == PkEmpty) return true;
    p.emptyAsk = true;p.emptyYes = false;revision++;return true;
  }
  if (a == Action::Enter) {
    if (s.kind == PkEmpty) { p.choosing = true;revision++; }
    else { parliamentFocus(p.selected);say(seatName(p.selected), parliamentSeatName(*this, p.selected)); }
    return true;
  }
  if (a == Action::TrackSettings && !shift && !shift2) {   // B: the seat's own settings
    if (s.kind == PkEmpty) return true;
    const int kind = s.kind;
    parliamentFocus(p.selected);page = settingsPage(kind);
    if (kind == PkArsonist && arsonist && !arsSettingShown(arsonist->track[size_t(s.index)], arsonist->setting)) arsonist->setting = AsEngine;
    if (kind == PkTracker) trackField = 0;
    return true;
  }
  if ((a == Action::LockFxLfos || a == Action::RandomizeColumn) && shift) {   // SHIFT + A held: a new sequence; SHIFT + X held: a new sound
    const bool sound = a == Action::RandomizeColumn;
    if (s.kind == PkEmpty) { plain("EMPTY SEAT", 700);return true; }
    if (!parliamentDrawSeatPart(*this, p.selected, sound, fresh(sound ? 0x5d1c3a77u : 0x2a9e61c3u))) { plain("NO SEQUENCE", 900);revision++;return true; }
    changed();
    say(seatName(p.selected), sound ? "NEW SOUND" : "NEW SEQUENCE");
    return true;
  }
  if (a == Action::RandomizeColumn && !shift && !shift2) {   // X held: the seat's track anew
    if (s.kind == PkEmpty) { plain("EMPTY SEAT", 700);return true; }
    parliamentDrawSeat(*this, p.selected, fresh(0x0b4e2f17u));
    changed();
    say(seatName(p.selected), parliamentSeatName(*this, p.selected));
    return true;
  }
  return true;
}

// After every action in PARLIAMENT: a hosted appliance never stays on a page of its own session (its song, its
// banks, its mixer: PARLIAMENT's are used), the session is written into the appliances again, and the pages' history
// never leads out of the seat open.
void Editor::parliamentAfterAction() {
  if (!parliament) return;
  auto &p = *parliament;
  if (p.focus >= 0 && !inLifeblood()) {
    switch (parliamentFocusKind()) {
      case PkArsonist: if (page != Page::ArsonistTrack && page != Page::ArsonistSettings && page != Page::ArsonistLfo) page = Page::ArsonistTrack;break;
      case PkAttic: if (page != Page::AtticChain && page != Page::AtticMods && page != Page::AtticSettings) page = Page::AtticChain;break;   // (its snapshots and sessions are PARLIAMENT's)
      case PkUniverse: if (page != Page::UniverseRack && page != Page::UniverseSettings) page = Page::UniverseRack;break;
      case PkFireflies: if (page != Page::FirefliesRing && page != Page::FirefliesSettings) page = Page::FirefliesRing;break;
      case PkSeance: if (page != Page::SeancePiece && page != Page::SeanceSettings) page = Page::SeancePiece;break;
      case PkVault: if (page != Page::VaultPanel && page != Page::VaultRecipes && page != Page::VaultSettings) page = Page::VaultPanel;break;
      case PkPlexus: if (page != Page::PlexusPanel && page != Page::PlexusGame && page != Page::PlexusFx && page != Page::PlexusSettings) page = Page::PlexusPanel;break;
      case PkGranola: if (page == Page::GranolaSnapshots || page == Page::GranolaSessions || page == Page::GranolaSessionSettings || page == Page::GranolaMixer) page = Page::GranolaTrack;break;
      case PkDrumatic: if (page == Page::DrumaticSnapshots || page == Page::DrumaticSessions || page == Page::DrumaticSessionSettings || page == Page::DrumaticMixer) page = Page::DrumaticRow;
                       if (drumatic) drumatic->plus = false;break;
      case PkTracker: if (page == Page::Sessions || page == Page::Session || page == Page::Patterns || page == Page::PatternSettings || page == Page::Mixer || page == Page::Master || page == Page::Dashboard || page == Page::GlobalInserts || page == Page::Device)
                        { page = Page::Pattern;mixer = false; }
                      break;
      default: break;
    }
  }
  if (p.focus < 0 && !inLifeblood() && !parliamentPage(page)) page = Page::ParliamentChamber;
  if (p.focus != parliamentSeenFocus || parliamentPage(page) || inLifeblood()) history.clear();
  parliamentSeenFocus = p.focus;
  parliamentSync(*this);
}
} // namespace amalthea
