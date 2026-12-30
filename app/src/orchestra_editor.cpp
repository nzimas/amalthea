// ORCHESTRA's controls (docs/ORCHESTRA.md).
//   HALL         the seats, four across; the cross (or F1 / F2) chooses one. UP from the first row: - and +, which take
//                away the last seat and add one. ENTER on a seat: the appliances; ENTER opens one over the seat. PLAY
//                starts and stops the seat's loop on the bar, SHIFT + PLAY every one. B: the seat's strip (LEVEL, PAN,
//                DELAY, REVERB, OUT; PLAY, WANDER, COPIES, GLITCH: SHIFT + F1 / F2). SHIFT + B: CLEAR the seat (KEEP / CLEAR).
//                X held: how the seat's loop is played, drawn anew.
//   AN APPLIANCE its own pages and gestures. PLAY plays it, from the next bar. FUNC + PLAY raises the LOOP RECORDER:
//                LEFT / RIGHT halve and double the bars (of as many steps as the sequence has), UP / DOWN one more or less, PLAY records them from the next
//                bar and the seat then plays the loop (PLAY stops and starts it); FUNC + PLAY again: another take.
//                BACK (or HOME) from the appliance's main page: the hall, the loop in its seat.
//   Y            LIFEBLOOD over the seats. FUNC + bottom-middle the MIXER; bottom-middle SNAPSHOTS; SHIFT +
//                bottom-middle SESSIONS; ENTER there SESSION SETTINGS.
#include "core.hpp"
#include "orchestra.hpp"
#include "arsonist.hpp"
#include "attic.hpp"
#include "drumatic.hpp"
#include "lifeblood.hpp"
#include "seance.hpp"
#include "plexus.hpp"
#include "universe.hpp"
#include "vault.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
namespace amalthea {
namespace { bool orchestraPage(Page p) { return p >= Page::OrchestraHall && p <= Page::OrchestraSettings; } }

void Editor::openOrchestra() {
  static uint64_t births = 0;
  if (!orchestra) {
    parliament.reset();parliamentLifeblood.reset();openParliament();   // (the booth: every appliance blank)
    parliamentLifeblood.reset();
    orchestra = std::make_shared<OrchestraState>();
    auto &s = *orchestra;s.born = ++births;
    s.tempo = parliament->tempo;s.root = parliament->root;s.scale = parliament->scale;
    orchestraLifeblood = std::make_shared<LifebloodSession>();
    uint32_t seed = orchestraLifeblood->seed;
    lifebloodSetInputs(orchestraLifeblood->network, OrchestraLanes, 0xfff, seed);
    orchestraLifeblood->seed = seed;
    parliamentLifeblood = orchestraLifeblood;   // (the pages, undo and the main loop find it where PARLIAMENT's is)
  }
  lifeblood = orchestraLifeblood;
  if (!lifeblood->network.generation) lifeblood->network.generation = ++lbGeneration;
  lbInputs = OrchestraLanes;
  orchestraMode = parliamentMode = true;
  for (auto &q : orchestra->seat) q.playing = false;
  orchestraLeave();
  orchestraSync(*this);
}

// Back to the hall: an appliance playing without being recorded stops (what it played rings).
void Editor::orchestraLeave() {
  if (!orchestra) return;
  auto &s = *orchestra;
  for (int c = PkTracker; c < ParliamentKinds; ++c) if (!(s.recording() && s.recordKind == c)) { s.client[size_t(c)].on = false;s.client[size_t(c)].seat = -1; }
  if (!s.recording()) { s.recorder = OrOff;s.recordSeat = -1; }
  s.panelUp = false;
  if (s.focus >= 0) s.selected = std::min(s.focus, s.seats() - 1);
  s.focus = -1;
  parliamentFocus(-1);page = Page::OrchestraHall;
  revision++;
}

// An appliance opened over a seat: as it was left, or (the first time) drawn.
bool Editor::orchestraOpen(int k, int kind, uint32_t seed) {
  auto &s = *orchestra;auto &p = *parliament;
  const int seat = kind - PkTracker;
  static_assert(ParliamentKinds - 1 <= ParliamentPlaces, "a seat of the booth for every kind");
  if (p.seat[size_t(seat)].kind != kind) {
    if (!parliamentAddSeat(*this, seat, kind, seed)) return false;
    undoQuiet = true;   // (nothing to take back: the appliance was not there)
  }
  if (s.recording() && s.recordKind == kind && s.recordSeat != k) return false;
  s.focus = k;s.selected = k;s.choosing = false;s.panelUp = false;
  s.client[size_t(kind)].seat = k;
  if (!s.recording()) { s.recorder = OrOff;s.recordSeat = k;s.recordKind = kind; }
  parliamentFocus(seat);
  orchestraSync(*this);
  return true;
}

bool Editor::orchestraAction(Action a) {
  if (!orchestra) openOrchestra();
  auto &s = *orchestra;auto &p = *parliament;
  auto say = [&](const std::string &name, const std::string &value) { notice = name;noticeDetail = value;noticeMs = 900;noticeDetailSerial = ++noticeSerial; };
  auto plain = [&](const std::string &text, int ms = 1000) { notice = text;noticeDetail.clear();noticeMs = ms;++noticeSerial; };
  auto changed = [&] { ++s.revision;revision++;orchestraSync(*this); };
  auto fresh = [&](uint32_t salt) {
    uint32_t seed = project.seed ^ uint32_t(s.revision * 0x9e3779b9u) ^ uint32_t((s.selected + 1) * salt);
    if (entropy) {
      const uint64_t now = pressMoment();
      randomNext(entropy);entropy ^= uint32_t(now ^ (now >> 32));if (!entropy) entropy = 0x6d2b79f5u;
      seed ^= randomNext(entropy);
    }
    return seed ? seed : 1u;
  };
  auto seatName = [](int k) { return "SEAT " + std::to_string(k + 1); };
  auto playSeat = [&](int k, bool all) {
    if (all) {
      const bool on = !s.anyPlaying();
      if (on && !s.anyLoop()) { plain("NO LOOPS", 700);return; }
      for (auto &q : s.seat) q.playing = on && q.loop;
      plain(on ? "PLAY ALL" : "STOP ALL", 700);
    } else if (k >= 0 && k < s.seats() && s.seat[size_t(k)].loop) {
      auto &q = s.seat[size_t(k)];q.playing = !q.playing;
      plain((q.playing ? "PLAY " : "STOP ") + std::to_string(k + 1), 700);
    } else { plain("EMPTY SEAT", 700);return; }
    changed();
  };
  auto openLifeblood = [&] { s.lifeblood = true;orchestraLeave();page = Page::LifebloodField;lbVertex = LifebloodTrackBase;changed(); };
  auto openPage = [&](Page to) { orchestraLeave();page = to;s.onBar = s.choosing = s.sessionNew = false;s.ask = 0;changed(); };
  const bool bank = a == Action::Save || a == Action::Load || a == Action::SavePattern || a == Action::LoadPattern || a == Action::SaveSession || a == Action::LoadSession;
  const bool back = a == Action::Back || a == Action::Home || a == Action::Dashboard;

  // ================================================================ an appliance open over a seat
  if (s.focus >= 0 && !inLifeblood()) {
    const int kind = parliamentFocusKind();
    if (kind == PkEmpty || s.focus >= s.seats()) { orchestraLeave();return true; }
    auto &c = s.client[size_t(kind)];
    const bool mine = s.recordKind == kind && s.recordSeat == s.focus;   // (the recorder is this seat's)
    if (a == Action::Play && shift2) {   // FUNC + PLAY: the recorder, armed; again: put away
      if (s.recording()) {
        if (mine) { s.recorder = OrOff;c.on = false;plain("TAKE DROPPED"); } else plain("RECORDING " + std::to_string(s.recordSeat + 1));
        changed();return true;
      }
      if (s.panelUp) { s.panelUp = false;s.recorder = OrOff; }
      else {
        s.recordSeat = s.focus;s.recordKind = kind;s.recorder = OrArmed;s.panelUp = true;
        s.measure = orchestraMeasure(*this, kind);const int most = orchestraBarsMax(s.tempo, s.measure), whole = s.measure.whole;
        if (kind == PkSeance && p.seance && !p.seance->plan.sections.empty()) { const auto &q = *p.seance;s.bars = int(std::lround(seanceSeconds(q.plan.sections[size_t(std::clamp(q.section, 0, int(q.plan.sections.size()) - 1))], q.steer) * 44100 / double(orchestraBarFrames(s.tempo)))); }   // (as long as the section it plays from)
        s.bars = std::max(1, s.bars);if (whole <= most) { s.bars = (s.bars + whole - 1) / whole * whole;if (s.bars > most) s.bars = most / whole * whole; }   // (the sequence whole)
        s.bars = std::min(s.bars, most);
      }
      revision++;return true;
    }
    if (s.panelUp) {   // raised: the cross sets the bars, PLAY records; nothing else reaches the appliance
      const int most = orchestraBarsMax(s.tempo, s.measure);
      if (a == Action::Left) s.bars = std::max(1, s.bars / 2);
      else if (a == Action::Right) s.bars = std::min(most, s.bars * 2);
      else if (a == Action::Up) s.bars = std::min(most, s.bars + 1);
      else if (a == Action::Down) s.bars = std::max(1, s.bars - 1);
      else if (a == Action::Play || a == Action::Enter) {
        s.panelUp = false;s.recorder = OrWaiting;s.takeBars = s.bars;s.takeMeasure = s.measure;s.recordSeat = s.focus;s.recordKind = kind;++s.armSerial;
        s.recordWave = {};s.recordAt = 0;
        if (!c.on) { c.on = true;++c.serial; }
        c.seat = s.focus;changed();return true;
      } else if (back || a == Action::Cancel) { s.panelUp = false;s.recorder = OrOff; }
      else if (a == Action::ShiftDown || a == Action::ShiftUp || a == Action::Shift2Down || a == Action::Shift2Up) return false;
      revision++;return true;
    }
    if (a == Action::Play && shift) { playSeat(-1, true);return true; }
    if (a == Action::Play) {
      if (s.recording() && mine) { s.recorder = OrOff;c.on = false;plain("TAKE DROPPED");changed();return true; }   // (a take half made is no loop)
      if (s.recorder == OrLooping && mine) { playSeat(s.focus, false);return true; }
      c.on = !c.on;if (c.on) { ++c.serial;c.seat = s.focus; }
      plain(c.on ? "PLAY" : "STOP", 700);changed();return true;
    }
    if (a == Action::Master && !(shift && kind == PkVault)) { openLifeblood();return true; }
    if (a == Action::Mixer) { openPage(Page::OrchestraMixer);return true; }
    if (a == Action::Patterns) { openPage(Page::OrchestraSnapshots);return true; }
    if (a == Action::Session) { openPage(Page::OrchestraSessions);return true; }
    const bool handled = parliamentAction(a);   // (the rest as in a PARLIAMENT seat)
    if (p.focus < 0) orchestraLeave();          // (BACK from its main page)
    return handled;
  }

  // ================================================================ LIFEBLOOD over the seats
  if (inLifeblood()) {
    if (back || (a == Action::PrevTrack && page == Page::LifebloodField && !shift && !shift2)) {
      page = page == Page::LifebloodField ? Page::OrchestraHall : Page::LifebloodField;revision++;return true;
    }
    if (a == Action::Mixer) { page = Page::OrchestraMixer;revision++;return true; }
    return false;   // (PLAY is BYPASS)
  }

  // ================================================================ ORCHESTRA's own pages
  if (!orchestraPage(page)) page = Page::OrchestraHall;
  if (back) {
    if (s.choosing || s.ask) { s.choosing = false;s.ask = 0; }
    else if (page != Page::OrchestraHall) { page = Page::OrchestraHall;s.sessionNew = false; }
    revision++;return true;
  }
  if (a == Action::Play) { playSeat(s.selected, shift);return true; }
  if (a == Action::Master) { s.choosing = false;s.ask = 0;openLifeblood();return true; }
  auto toggle = [&](Page to) { openPage(page == to ? Page::OrchestraHall : to); };
  if (a == Action::Mixer) { toggle(Page::OrchestraMixer);return true; }
  if (a == Action::Patterns) { toggle(Page::OrchestraSnapshots);return true; }
  if (a == Action::Session) { toggle(Page::OrchestraSessions);return true; }

  // ---- SNAPSHOTS and SESSIONS
  if (page == Page::OrchestraSnapshots || page == Page::OrchestraSessions) {
    const bool snaps = page == Page::OrchestraSnapshots;
    int &slot = snaps ? s.snapshotSlot : s.sessionSlot;
    const int count = snaps ? OrchestraSnapshots : OrchestraSessionSlots;
    if (!snaps && s.sessionNew) {
      if (a == Action::Down || a == Action::Left || a == Action::Right) { s.sessionNew = false;revision++; }
      else if (a == Action::Cancel || a == Action::TrackSettings) { s.sessionNew = false;page = Page::OrchestraHall; }
      else if (a == Action::Enter) { orchestra.reset();orchestraLifeblood.reset();openOrchestra();lbVertex = LifebloodOut;revision++;plain("NEW SESSION"); }
      return true;
    }
    if (!snaps && a == Action::Up && slot < 8) { s.sessionNew = true;revision++;return true; }
    if (a == Action::Left) slot = (slot + count - 1) % count;
    if (a == Action::Right) slot = (slot + 1) % count;
    if (a == Action::Up) slot = (slot + count - 8) % count;
    if (a == Action::Down) slot = (slot + 8) % count;
    if (a == Action::Cancel || a == Action::TrackSettings) { page = Page::OrchestraHall;revision++;return true; }
    if (a == Action::Enter) { page = Page::OrchestraSettings;s.settingsTab = OtTempo;s.settingsField = 0;revision++;return true; }
    if (snaps && a == Action::SavePattern) { orchestraStoreSnapshot(*this, slot);plain("SNAPSHOT " + std::to_string(slot + 1) + " STORED", 1200); }
    if (snaps && a == Action::LoadPattern) {
      if (!s.stored[size_t(slot)]) plain("EMPTY SNAPSHOT");
      else if (s.recording()) plain("RECORDING " + std::to_string(s.recordSeat + 1));
      else {   // on the bar; stopped, as soon as its loops are ready
        if (s.running) { s.cuedSnapshot = slot;undoForce = true; } else orchestraRecallSnapshot(*this, slot);
        plain("SNAPSHOT " + std::to_string(slot + 1));
      }
    }
    if (!snaps && a == Action::LoadSession) s.sessionRequest = 1;
    if (!snaps && a == Action::SaveSession) s.sessionRequest = 2;
    revision++;return true;
  }
  if (bank) return true;

  // ---- SESSION SETTINGS
  if (page == Page::OrchestraSettings) {
    if (a == Action::Cancel || a == Action::Enter || a == Action::TrackSettings) { page = Page::OrchestraHall;revision++;return true; }
    if (a == Action::PrevTrack || a == Action::NextTrack) { s.settingsTab = (s.settingsTab + (a == Action::NextTrack ? 1 : OrchestraSettingsTabs - 1)) % OrchestraSettingsTabs;s.settingsField = 0;revision++;return true; }
    if (s.settingsTab == OtSpeakers) { bool moved = false;if (speakersAction(s.speakers, s.settingsField, a, moved) && moved) changed();else revision++;return true; }
    const int fields = orchestraSettingsFields(s.settingsTab);
    if (a == Action::Up) s.settingsField = (s.settingsField + fields - 1) % fields;
    if (a == Action::Down) s.settingsField = (s.settingsField + 1) % fields;
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    if (d) {
      if (!orchestraSettingsStep(s, s.settingsTab, s.settingsField, d, shift)) say(orchestraSettingsFieldName(s.settingsTab, s.settingsField), "LOCKED");
      else { say(orchestraSettingsFieldName(s.settingsTab, s.settingsField), orchestraSettingsValue(s, s.settingsTab, s.settingsField));changed(); }
    }
    revision++;return true;
  }

  auto &q = s.seat[size_t(std::clamp(s.selected, 0, s.seats() - 1))];
  // ---- the MIXER: a fader a seat; ENTER its OUT
  if (page == Page::OrchestraMixer) {
    if (a == Action::Cancel) page = Page::OrchestraHall;
    else if (a == Action::Enter) { q.out = uint8_t(trackOutStep(q.out, shift ? -1 : 1, speakerMap.present));changed();say(seatName(s.selected) + " OUT", trackOutName(q.out)); }
    else if (a == Action::Up || a == Action::Down) { q.level = std::clamp(std::round((q.level + (a == Action::Up ? 1 : -1) * (shift ? .1f : .01f)) * 100) / 100, 0.f, 1.f);changed(); }
    else if (a == Action::Left || a == Action::Right || a == Action::PrevTrack || a == Action::NextTrack) s.selected = (s.selected + (a == Action::Right || a == Action::NextTrack ? 1 : s.seats() - 1)) % s.seats();
    else if (a == Action::TrackSettings) { page = Page::OrchestraStrip; }
    revision++;return true;
  }
  // ---- a seat's strip: MIX, and how it goes round its loop. SHIFT + F1 / F2 the tabs, X held a draw of the tab shown
  if (page == Page::OrchestraStrip) {
    const int tab = s.stripTab, rows = tab == OpMix ? int(OrchestraStripFields) : orchestraPlayRows(q.play, tab);
    s.stripField = std::clamp(s.stripField, 0, rows - 1);
    if (a == Action::Cancel || a == Action::TrackSettings) page = Page::OrchestraHall;
    else if (a == Action::Up) s.stripField = (s.stripField + rows - 1) % rows;
    else if (a == Action::Down) s.stripField = (s.stripField + 1) % rows;
    else if (shift && (a == Action::PrevTrack || a == Action::NextTrack)) { s.stripTab = (tab + (a == Action::NextTrack ? 1 : OrchestraStripTabs - 1)) % OrchestraStripTabs;s.stripField = 0; }
    else if (a == Action::PrevTrack || a == Action::NextTrack) s.selected = (s.selected + (a == Action::NextTrack ? 1 : s.seats() - 1)) % s.seats();
    else if (a == Action::RandomizeColumn && tab != OpMix) {
      orchestraPlayDraw(q.play, tab, fresh(0x3c6ef372u));s.stripField = 0;changed();
      plain(tab == OpPlay || tab == OpWander || tab == OpCopies ? orchestraPlayValue(q.play, tab, 0) : "GLITCH", 700);
    } else if (tab != OpMix && (a == Action::Left || a == Action::Right)) {
      orchestraPlayStep(q.play, tab, s.stripField, a == Action::Right ? 1 : -1, shift);
      if (q.play.seed <= 1) q.play.seed = fresh(0x3c6ef372u) | 2u;   // (each seat wanders its own way)
      changed();say(orchestraPlayName(q.play, tab, s.stripField), orchestraPlayValue(q.play, tab, s.stripField));
    } else if (a == Action::Left || a == Action::Right) {
      const float d = (a == Action::Right ? 1 : -1) * (shift ? .1f : .01f);
      auto step = [&](float v, float low) { return std::clamp(std::round((v + d) * 100) / 100, low, 1.f); };
      switch (s.stripField) {
        case OsLevel: q.level = step(q.level, 0);break;
        case OsPan: q.pan = step(q.pan, -1);break;
        case OsDelay: q.delay = step(q.delay, 0);break;
        case OsReverb: q.reverb = step(q.reverb, 0);break;
        default: q.out = uint8_t(trackOutStep(q.out, a == Action::Right ? 1 : -1, speakerMap.present));break;
      }
      changed();say(orchestraStripName(s.stripField), orchestraStripValue(q, s.stripField));
    }
    revision++;return true;
  }

  // ================================================================ the HALL
  if (s.ask) {   // KEEP / CLEAR (1: the seat; 2: the last seat, taken away)
    if (a == Action::Left || a == Action::Right || a == Action::Up || a == Action::Down) s.askYes = !s.askYes;
    else if (a == Action::Cancel) s.ask = 0;
    else if (a == Action::Enter) {
      if (s.askYes) {
        if (s.ask == 1) { q.loop = 0;q.playing = false;plain(seatName(s.selected) + " CLEARED"); }
        else { plain(seatName(s.seats() - 1) + " REMOVED");s.seat.pop_back();s.selected = std::min(s.selected, s.seats() - 1); }
        changed();
      }
      s.ask = 0;
    }
    revision++;return true;
  }
  if (s.choosing) {
    constexpr int Choices = ParliamentKinds - 1;
    if (a == Action::Left) s.chooseItem = (s.chooseItem + Choices - 1) % Choices;
    else if (a == Action::Right) s.chooseItem = (s.chooseItem + 1) % Choices;
    else if (a == Action::Up || a == Action::Down) { const int to = s.chooseItem < 5 ? s.chooseItem + 5 : s.chooseItem - 5;s.chooseItem = std::min(to, Choices - 1); }   // (two rows of five)
    else if (a == Action::Cancel) s.choosing = false;
    else if (a == Action::Enter && !orchestraOpen(s.selected, PkTracker + s.chooseItem, fresh(0x6b43a9b5u))) plain("RECORDING " + std::to_string(s.recordSeat + 1));
    revision++;return true;
  }
  if (s.onBar) {   // the - and the + above the seats
    if (a == Action::Left || a == Action::Right) s.bar = s.bar == 1 ? 2 : 1;
    else if (a == Action::Down || a == Action::Cancel) s.onBar = false;
    else if (a == Action::Enter) {
      if (s.bar == 2) {
        if (s.seats() >= OrchestraSeatsMax) plain("64 SEATS");
        else { s.seat.push_back(OrchestraSeat{});s.selected = s.seats() - 1;changed();plain(std::to_string(s.seats()) + " SEATS", 700); }
      } else if (s.seats() <= 1) plain("ONE SEAT", 700);
      else if (s.recording() && s.recordSeat == s.seats() - 1) plain("RECORDING " + std::to_string(s.recordSeat + 1));
      else if (s.seat.back().loop) { s.ask = 2;s.askYes = false; }
      else { s.seat.pop_back();s.selected = std::min(s.selected, s.seats() - 1);changed();plain(std::to_string(s.seats()) + " SEATS", 700); }
    }
    revision++;return true;
  }
  const int n = s.seats();
  if (a == Action::Left) s.selected = (s.selected + n - 1) % n;
  else if (a == Action::Right) s.selected = (s.selected + 1) % n;
  else if (a == Action::PrevTrack || a == Action::NextTrack) s.selected = (s.selected + (a == Action::NextTrack ? 1 : n - 1)) % n;
  else if (a == Action::Up) { if (s.selected < 4) s.onBar = true; else s.selected -= 4; }
  else if (a == Action::Down) { if (s.selected / 4 < (n - 1) / 4) s.selected = std::min(n - 1, s.selected + 4); }
  else if (a == Action::RandomizeColumn) {   // X held: how the seat's loop is played, drawn anew (its MIX, STRETCH and fades stay)
    if (!q.loop) plain("EMPTY SEAT", 700);
    else {
      orchestraPlayDrawAll(q.play, fresh(0x510e527fu));changed();
      std::string what = orchestraPlayValue(q.play, OpPlay, 0);
      if (q.play.wander) what = orchestraPlayValue(q.play, OpWander, 0);
      if (q.play.copies) what = (q.play.wander ? what + " + " : "") + orchestraPlayValue(q.play, OpCopies, 0);
      if (q.play.glitch) what = q.play.wander || q.play.copies ? what + " + GLITCH" : "GLITCH";
      plain(what, 900);
    }
  }
  else if (a == Action::TrackSettings && shift && !shift2) { if (s.seat[size_t(s.selected)].loop) { s.ask = 1;s.askYes = false; } }
  else if (a == Action::Enter && !shift) {
    s.choosing = true;
    if (auto *l = s.loopOf(s.selected)) s.chooseItem = std::clamp(l->kind - PkTracker, 0, ParliamentKinds - 2);   // (where it came from)
  } else if (a == Action::TrackSettings && !shift && !shift2) page = Page::OrchestraStrip;
  revision++;
  return true;
}

void Editor::orchestraAfterAction() {
  if (!orchestra) return;
  if (orchestra->focus >= 0 && parliament->focus >= 0) {   // (PLEXUS plays when a loop is begun on it, without PLAY)
    auto &c = orchestra->client[size_t(parliamentFocusKind())];
    if (parliament->seat[size_t(parliament->focus)].playing && !c.on) { c.on = true;++c.serial;c.seat = orchestra->focus; }
  }
  if (orchestra->focus >= 0 && !inLifeblood() && !orchestraPage(page)) parliamentAfterAction();
  else if (!inLifeblood() && !orchestraPage(page)) page = Page::OrchestraHall;
  if (orchestra->focus < 0) history.clear();
  orchestraSync(*this);
}
} // namespace amalthea
