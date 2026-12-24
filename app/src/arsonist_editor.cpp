// SPDX-License-Identifier: GPL-3.0-or-later
// ARSONIST's controls (docs/ARSONIST.md).
//   BAND page    the eight band members (LEFT / RIGHT / UP / DOWN or F1 / F2 choose one) over the song. ENTER (or Y):
//                the member's TRACK page. SHIFT + ENTER: the member in or out of the part playing (its lineup). PLAY starts and stops the song; SHIFT + PLAY loops the riff playing.
//   BAND: X held  a new part for the member in the riff shown.  SHIFT + X held: a new sound (rig, kit, voice).
//   FUNC + X held  a variation of the member's part (the same kind of part, moved).
//   TRACK page   the member's instrument and its board: SHIFT + LEFT / RIGHT a unit (pedals, AMP, CABINET; the KIT, the
//                VOICE), UP / DOWN a knob, LEFT / RIGHT turn it (SHIFT: further). ENTER: a pedal on or off.
//                SHIFT + B held: the unit drawn anew.
//                A: the member's LFOS (A again: the TRACK page); A held: the LFOS switched off and on.
//   LFOS page    F1 / F2: LFOS (four: SHAPE, RATE a division of the tempo, PHASE) or MATRIX (the member's
//                destinations, each LFO's depth: ENTER edits a cell). UP / DOWN a row (above the first: the die,
//                ENTER draws both), LEFT / RIGHT change it (SHIFT: further). X held: the tab shown drawn anew.
//                The first panel starts with GENRE, STYLE and PART, a guitar's on a panel of its own, RIFF. X held draws
//                from any of them, SHIFT + X held new notes in them, SHIFT + A held another PART of its style.
//   B            TRACK SETTINGS: ENGINE, TIGHT, DYNAMICS, PALM MUTE, DOUBLED, LEVEL, PAN, WIDTH, DELAY, REVERB.
//   A            the SONG, built part by part: UP / DOWN a part, SHIFT + UP / DOWN its TYPE (BLAST, INTRO ...: drawn
//                anew, its tempo proposed), SHIFT + LEFT / RIGHT the column (TYPE, TIMES, THEN, TEMPO), LEFT / RIGHT
//                change it (TEMPO: FUNC by ten; TIMES below one removes the part). ENTER: the tracks playing in it
//                (an overlay: ENTER a track in or out, SHIFT + LEFT / RIGHT its engine). + (top right: F2, or UP
//                from the first part): a NEW part after the one chosen, or its DUPLICATE. PLAY stopped: from the
//                part chosen. - (F1, or LEFT from the +): DELETE or KEEP the part chosen (never the last).
//                X held: the part anew in its type; FUNC + X held: its parts anew over its chords; SHIFT + X held:
//                a whole song in the STYLE.
//   Bottom-middle  SNAPSHOTS: hold keeps the whole machine with the part chosen on the SONG; tap recalls it at the
//                next bar, that part looping (SHIFT + PLAY: the song again).
//   SHIFT + bottom-middle  SESSIONS (tap loads, hold saves; + above: a blank session; ENTER: SESSION SETTINGS, in
//                tabs: F1 / F2 the tab, STYLE (GENRE, STYLE), KEY (ROOT, SCALE; X held a random key), SONG, MIX, CREDITS).
//   FUNC + bottom-middle  the MIXER (LEVEL, MUTE, SOLO).
#include "core.hpp"
#include "arsonist.hpp"
#include "arsonist_gen.hpp"
#include <algorithm>
#include <functional>
#include <cmath>
namespace amalthea {

void Editor::openArsonist() {
  static uint64_t births = 0;
  if (!arsonist) {
    arsonist = std::make_shared<ArsonistState>();
    uint32_t s = project.seed ^ 0xa5c0715fu;
    if (entropy) s ^= randomNext(entropy);
    if (!s) s = 1;
    arsBlank(*arsonist, s);
    arsonist->born = ++births;
  }
  arsonistMode = true;
  page = Page::ArsonistBand;
  arsonist->playing = false;
  // (the BAND page loops the part chosen on the SONG)
  { auto &g = *arsonist; const int n = g.sections(); g.songRow = std::clamp(g.songRow, 0, std::max(0, n - 1));
    g.loopRiff = n > 0; if (n) g.riffSelected = std::max(0, int(g.song[size_t(g.songRow)].riff)); }
  ++arsonist->revision;
}

void Editor::arsonistAction(Action a) {
  if (!arsonist) openArsonist();
  auto &g = *arsonist;
  const int sel = std::clamp(g.selected, 0, ArsonistTracks - 1);
  auto &t = g.track[size_t(sel)];
  auto say = [&](const std::string &name, const std::string &value) { notice = name; noticeDetail = value; noticeMs = 900; noticeDetailSerial = ++noticeSerial; };
  auto plain = [&](const std::string &text, int ms = 1300) { notice = text; noticeDetail.clear(); noticeMs = ms; ++noticeSerial; };
  auto changed = [&] { ++g.revision; revision++; };
  // The principle (build 153): the SONG starts only on the SONG page. Every other page loops one part: the one
  // chosen on the SONG (or the snapshot recalled), so there is no LOOP / WHOLE SONG to switch. Kept after every
  // action: leaving the SONG stopped, the part chosen there loops; on it, the song plays on. Owner (after build 181): a
  // song PLAYING when the SONG is left plays on, untouched: the BAND shows the part playing and follows it; the
  // part chosen on the SONG takes over only once it stops.
  struct AfterAction { std::function<void()> f; ~AfterAction() { f(); } } afterAction{[this, &g] {
    if (!arsonistMode || arsonist.get() != &g) return;
    const int n = g.sections();
    // (MANUAL: the arranger plays the song of snapshots; PARTS, the machine's own parts, loops like the other pages)
    if (page == Page::ArsonistSong && (!g.manual() || g.arranger)) { if (g.loopRiff) { g.loopRiff = false; ++g.revision; revision++; } return; }
    if (g.loopRiff || !n) return;
    if (g.playing && !g.manual()) return;   // (the song playing: never re-cued by a page)
    const int row = std::clamp(g.songRow, 0, n - 1);
    g.loopRiff = true;g.riffSelected = std::max(0, int(g.song[size_t(row)].riff));
    if (g.playing) { g.cueSection = row; g.cueAtBar = true; ++g.cue; }
    ++g.revision;revision++;
  }};
  auto fresh = [&](uint32_t salt) {
    uint32_t seed = project.seed ^ uint32_t(g.revision * 0x9e3779b9u) ^ uint32_t((sel + 1) * salt);
    if (entropy) seed ^= randomNext(entropy);
    return seed ? seed : 1u;
  };
  auto toBand = [&] { page = Page::ArsonistBand; };
  // The riff a gesture acts on: the one playing while the song plays, else the one shown.
  auto riffNow = [&] { return arsRiffShown(g); };
  const std::string member = "TRACK " + std::to_string(sel + 1);

  if (a == Action::ShiftDown || a == Action::ShiftUp) { shift = a == Action::ShiftDown; revision++; return; }
  if (a == Action::Shift2Down || a == Action::Shift2Up) { shift2 = a == Action::Shift2Down; return; }
  if (a == Action::Back && page == Page::ArsonistLfo) { page = Page::ArsonistTrack; g.lfoEdit = false; revision++; return; }   // (the LFOS: back to the member)
  // (The Brick has no CANCEL: BACK does its work.) The SONG closes its lineup, its question or its bar first,
  // then leaves; the MIXER ends its edit first.
  if (a == Action::Back && page == Page::ArsonistSong) a = Action::Cancel;
  if (a == Action::Back && page == Page::ArsonistMixer && g.mixerEdit) { g.mixerEdit = false; revision++; return; }
  if (a == Action::Back || a == Action::Home) { toBand(); g.mixerEdit = false; revision++; return; }
  const bool songPage = page == Page::ArsonistSong && (!g.manual() || g.arranger);   // (the page the song plays on)
  if (a == Action::Play && songPage && g.arranging() && !g.playing) {   // MANUAL: the song of snapshots, from the row chosen
    if (!g.planSections()) { plain("NO SNAPSHOTS", 900); return; }
    g.loopRiff = false;g.playing = true;g.cueSection = std::clamp(g.planRow, 0, g.planSections() - 1);g.cueAtBar = false;++g.cue;
    changed();plain("PLAY", 600);
    return;
  }
  if (a == Action::Play && songPage && !g.arranging() && !g.playing && g.songRow < g.sections()) {   // from the part chosen
    g.loopRiff = false;g.playing = true;g.cueSection = g.songRow;g.cueAtBar = false;++g.cue;
    changed();plain("PLAY", 600);
    return;
  }
  if (a == Action::Play) {   // (SHIFT too): off the SONG page, the part looping from its start
    if (!g.playing && !songPage && g.sections() > 0) {
      int row = -1;   // (the section playing the part looping: its transitions; any, if it's a snapshot's own part)
      for (int k = 0; k < g.sections() && row < 0; ++k) if (g.song[size_t(k)].riff == g.riffSelected) row = k;
      if (!g.loopRiff || row < 0) { row = std::clamp(g.songRow, 0, g.sections() - 1); if (!g.loopRiff || !g.riff[size_t(std::clamp(g.riffSelected, 0, ArsonistRiffs - 1))].drawn) g.riffSelected = std::max(0, int(g.song[size_t(row)].riff)); }
      g.loopRiff = true;g.cueSection = row;g.cueAtBar = false;++g.cue;
    }
    // (the song stopped off the SONG page: the part it stopped in is the one chosen, so the BAND keeps showing it)
    if (g.playing && !g.loopRiff && !songPage && !g.manual() && g.nowSection >= 0 && g.sections() > 0) g.songRow = std::clamp(g.nowSection, 0, g.sections() - 1);
    g.playing = !g.playing;plain(g.playing ? "PLAY" : "STOP", 600);
    changed();
    return;
  }
  if (a == Action::Mixer) { const bool open = page == Page::ArsonistMixer; toBand(); g.mixerEdit = false; if (!open) page = Page::ArsonistMixer; revision++; return; }
  if (a == Action::Patterns) { if (page == Page::ArsonistSnapshots) toBand(); else page = Page::ArsonistSnapshots; revision++; return; }
  if (a == Action::Session) { if (page == Page::ArsonistSessions) toBand(); else page = Page::ArsonistSessions; revision++; return; }
  // ---- LFOS (build 163): A on the TRACK page opens the member's LFOS, A there closes them; A held switches them
  // off and on (kept as they are). (SHIFT + A held on the TRACK page stays a part of any type.)
  const bool lfoPage = page == Page::ArsonistLfo;
  if (a == Action::LockFxLfos && (lfoPage || (page == Page::ArsonistTrack && !shift))) {
    if (!t.hasLfos()) { plain("NO LFOS", 900); return; }
    t.lfoOff = !t.lfoOff; g.lfoEdit = false; changed();
    plain(t.lfoOff ? "LFOS OFF" : "LFOS ON", 900);
    return;
  }
  if (a == Action::ColumnSettings && (lfoPage || page == Page::ArsonistTrack)) {
    if (lfoPage) page = Page::ArsonistTrack;
    else { page = Page::ArsonistLfo; g.lfoEdit = false; }
    revision++; return;
  }
  if (lfoPage) {
    std::array<int, ArsLfoDests> dests{};
    const int n = arsLfoDests(t, dests);
    const bool matrix = g.lfoTab == 1;
    const int rows = matrix ? n : ArsLfos * 3;
    g.lfoRow = std::clamp(g.lfoRow, -1, rows - 1);
    auto roll = [&] { uint32_t seed = fresh(0x85ebca6bu); arsRandomizeLfos(t, seed); g.lfoEdit = false; changed(); };
    if (a == Action::Cancel) { if (g.lfoEdit) g.lfoEdit = false; else page = Page::ArsonistTrack; revision++; return; }
    if (a == Action::PrevTrack || a == Action::NextTrack) {   // F1 / F2: LFOS or MATRIX
      g.lfoTab = 1 - g.lfoTab; g.lfoRow = std::min(g.lfoRow, (g.lfoTab ? n : ArsLfos * 3) - 1); g.lfoEdit = false; revision++; return;
    }
    if (a == Action::RandomizeColumn) {   // X held: the tab shown alone (the die, row -1, draws both)
      uint32_t seed = fresh(matrix ? 0x165667b1u : 0x27d4eb2fu);
      if (matrix) arsRandomizeLfoRoutes(t, seed); else arsRandomizeLfoShapes(t, seed);
      g.lfoEdit = false; changed(); plain(matrix ? "NEW MATRIX" : "NEW LFOS", 900);
      return;
    }
    if (a == Action::Up || a == Action::Down) { g.lfoEdit = false; g.lfoRow = (g.lfoRow + 1 + (a == Action::Down ? 1 : rows)) % (rows + 1) - 1; revision++; return; }
    if (a == Action::Enter) { if (g.lfoRow < 0) { roll(); plain("NEW LFOS", 900); return; } if (matrix) { g.lfoEdit = !g.lfoEdit; revision++; } return; }
    if (a != Action::Left && a != Action::Right) return;
    const int d = a == Action::Right ? 1 : -1;
    if (g.lfoRow < 0) return;
    if (matrix) {
      if (!g.lfoEdit) { g.lfoColumn = (g.lfoColumn + d + ArsLfos) % ArsLfos; revision++; return; }
      auto &cell = t.mod[size_t(dests[size_t(g.lfoRow)])][size_t(std::clamp(g.lfoColumn, 0, ArsLfos - 1))];
      cell = int8_t(std::clamp(int(cell) + d * (shift ? 25 : 5), -100, 100));
      changed(); return;
    }
    auto &l = t.lfo[size_t(g.lfoRow / 3)];
    switch (g.lfoRow % 3) {
      case 0: l.shape = uint8_t((l.shape + d + GranolaLfoShapes) % GranolaLfoShapes); break;
      case 1: { auto &dv = t.lfoDiv[size_t(g.lfoRow / 3)]; dv = uint8_t(std::clamp(int(dv) + d * (shift ? 3 : 1), 0, HolosSyncDivisions - 1)); break; }
      case 2: l.phase = std::round((l.phase + d * (shift ? .25f : .05f)) * 20) / 20; l.phase -= std::floor(l.phase); break;
    }
    changed(); return;
  }
  if (a == Action::ColumnSettings) {   // (MANUAL: BAND > ARRANGER > PARTS > BAND)
    const bool wasArranging = page == Page::ArsonistSong && g.arranging();
    if (page == Page::ArsonistSong && !wasArranging) toBand();
    else {
      if (wasArranging) g.arranger = false;
      else { page = Page::ArsonistSong; g.arranger = true; }
      if (g.arranging()) g.planRow = std::clamp(g.playing && !g.loopRiff ? g.nowSection : g.planRow, 0, std::max(0, g.planSections() - 1));
      else g.songRow = std::clamp(g.playing && !g.loopRiff && !wasArranging ? g.nowSection : g.songRow, 0, std::max(0, g.sections() - 1));
      g.songIconsOff(); g.songAsk = g.songDeleteAsk = g.songPasteAsk = g.songClearAsk = 0; g.lineupOpen = false;
    }
    revision++; return;
  }
  if (a == Action::Master) { page = page == Page::ArsonistTrack ? Page::ArsonistBand : Page::ArsonistTrack; revision++; return; }
  if (a == Action::TrackSettings && !shift) { if (page == Page::ArsonistSettings) toBand(); else { page = Page::ArsonistSettings; if (!arsSettingShown(t, g.setting)) g.setting = AsEngine; } revision++; return; }
  // F1 / F2: the member, wherever a member is shown
  // TRACK SETTINGS' tabs: SHIFT + F1 / F2 (F1 / F2 alone still choose the member), as in GRANOLA
  if (shift && page == Page::ArsonistSettings && (a == Action::PrevTrack || a == Action::NextTrack)) {
    int tab = arsSettingTab(g.setting), rows[ArsSettings] = {}, count = 0;
    for (int i = 0; i < ArsTrackTabs && !count; ++i) { tab = (tab + (a == Action::NextTrack ? 1 : ArsTrackTabs - 1)) % ArsTrackTabs; count = arsSettingRows(t, tab, rows); }
    if (count) g.setting = rows[0];
    revision++; return;
  }
  if ((a == Action::PrevTrack || a == Action::NextTrack) && (page == Page::ArsonistBand || page == Page::ArsonistTrack || page == Page::ArsonistSettings || page == Page::ArsonistMixer)) {
    g.selected = (sel + (a == Action::NextTrack ? 1 : ArsonistTracks - 1)) % ArsonistTracks;
    if (page == Page::ArsonistSettings && !arsSettingShown(g.track[size_t(g.selected)], g.setting)) g.setting = AsEngine;
    say("TRACK " + std::to_string(g.selected + 1), arsonistEngineName(g.track[size_t(g.selected)].engine));
    return;
  }

  // ---- SESSIONS, and SESSION SETTINGS behind them
  if (page == Page::ArsonistSessions) {
    int &slot = g.sessionSlot;
    const int count = ArsonistSessionSlots;
    if (g.sessionNew) {
      if (a == Action::Down || a == Action::Left || a == Action::Right) { g.sessionNew = false; revision++; }
      else if (a == Action::Cancel) { g.sessionNew = false; toBand(); }
      else if (a == Action::Enter) { arsonist.reset(); openArsonist(); plain("NEW SESSION", 1000); }
      return;
    }
    if (a == Action::Up && slot < 8) { g.sessionNew = true; revision++; return; }
    if (a == Action::Left) slot = (slot + count - 1) % count;
    if (a == Action::Right) slot = (slot + 1) % count;
    if (a == Action::Up) slot = (slot + count - 8) % count;
    if (a == Action::Down) slot = (slot + 8) % count;
    if (a == Action::Cancel) { toBand(); return; }
    if (a == Action::Enter) { page = Page::ArsonistSessionSettings; g.settingsTab = AstStyle; g.settingsField = 0; return; }
    if (a == Action::LoadSession) g.sessionRequest = 1;
    if (a == Action::SaveSession) g.sessionRequest = 2;
    revision++;
    return;
  }
  if (page == Page::ArsonistCredits) { if (a == Action::Enter || a == Action::Cancel) page = Page::ArsonistSessionSettings; return; }
  if (page == Page::ArsonistSessionSettings) {
    // Tabs (F1 / F2): STYLE, KEY, SONG, MIX, CREDITS; UP / DOWN a row, LEFT / RIGHT its value.
    int &tab = g.settingsTab;
    tab = std::clamp(tab, 0, ArsSettingsTabs - 1);
    const int rows = arsSettingsTabFields(tab);
    g.settingsField = std::clamp(g.settingsField, 0, rows - 1);
    const int field = arsSettingsTabField(tab, g.settingsField);
    if (a == Action::Cancel) { toBand(); return; }
    if (a == Action::PrevTrack || a == Action::NextTrack) { tab = (tab + (a == Action::NextTrack ? 1 : ArsSettingsTabs - 1)) % ArsSettingsTabs; g.settingsField = 0; revision++; return; }
    if (a == Action::Enter) { if (tab == AstCredits) page = Page::ArsonistCredits; else toBand(); return; }
    if (tab == AstSpeakers) { bool moved = false; if (speakersAction(g.speakers, g.speakersField, a, moved) && moved) changed(); else revision++; return; }
    if (a == Action::RandomizeColumn && tab == AstKey) {   // X held: a random key that suits the genre
      arsRandomKey(g, fresh(0x3a9f1b27u));
      changed();say("KEY", std::string(arsonistRootName(g.keyRoot)) + " " + scaleName(g.keyScale));
      return;
    }
    if (a == Action::Up) { g.settingsField = (g.settingsField + rows - 1) % rows; revision++; return; }
    if (a == Action::Down) { g.settingsField = (g.settingsField + 1) % rows; revision++; return; }
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    if (!d || field == AxsCredits) return;
    arsSessionSettingStep(g, field, d, shift);
    changed();
    if (field == AxsTuning) say("TUNING " + std::string(arsonistTuningName(g.tuning)), std::string("KEY ") + arsonistRootName(g.keyRoot));
    else say(arsSessionSettingName(field), arsSessionSettingText(g, field));
    return;
  }

  // ---- SNAPSHOTS: the whole machine, sixty-four times (eight a row)
  if (page == Page::ArsonistSnapshots) {
    int &slot = g.snapSlot;
    slot = std::clamp(slot, 0, ArsonistSnapshots - 1);
    if (a == Action::Left) slot = (slot + ArsonistSnapshots - 1) % ArsonistSnapshots;
    if (a == Action::Right) slot = (slot + 1) % ArsonistSnapshots;
    if (a == Action::Up) slot = (slot + ArsonistSnapshots - 8) % ArsonistSnapshots;
    if (a == Action::Down) slot = (slot + 8) % ArsonistSnapshots;
    if (a == Action::Cancel) { toBand(); return; }
    if (a == Action::SavePattern) {   // hold: kept, with the part chosen on the SONG
      auto c = std::make_shared<ArsonistState>(g);
      c->snap = {};c->plan = {};c->clip.reset();c->songRow = std::clamp(g.songRow, 0, std::max(0, g.sections() - 1));
      // (kept with the part looping: a section of its own copy of the song names it)
      if (g.loopRiff && g.sections() > 0) {
        int row = -1;for (int k = 0; k < g.sections() && row < 0; ++k) if (g.song[size_t(k)].riff == g.riffSelected) row = k;
        if (row < 0) { row = c->songRow; c->song[size_t(row)].riff = int8_t(g.riffSelected); }
        c->songRow = row;
      }
      g.snap[size_t(slot)] = c;g.activeSnap = slot;
      changed();say("SNAPSHOT " + std::to_string(slot + 1), arsPartLabel(g, c->songRow));
      return;
    }
    if (a == Action::LoadPattern || a == Action::Enter) {   // tap: recalled at the next bar, its part looping
      const auto sn = g.snap[size_t(slot)];
      if (!sn) { plain("EMPTY SNAPSHOT", 800); return; }
      // Not the song (build 153): the snapshot's sound and its own part, looping; the song stays as it is.
      g.style = sn->style;g.any = sn->any;g.tuning = sn->tuning;g.keyRoot = sn->keyRoot;g.keyScale = sn->keyScale;g.track = sn->track;
      g.master = sn->master;g.fx = sn->fx;g.seed = sn->seed;
      const int its = sn->sections() ? std::max(0, int(sn->song[size_t(std::clamp(sn->songRow, 0, sn->sections() - 1))].riff)) : 0;
      g.riff[size_t(its)] = sn->riff[size_t(its)];
      int row = -1;for (int k = 0; k < g.sections() && row < 0; ++k) if (g.song[size_t(k)].riff == its) row = k;
      if (row >= 0) g.songRow = row;
      g.songIconsOff();g.songAsk = g.songPasteAsk = g.songClearAsk = 0;g.lineupOpen = false;
      g.riffSelected = its;g.loopRiff = true;
      g.cueAtBar = g.playing;g.playing = true;g.cueSection = row >= 0 ? row : std::clamp(g.songRow, 0, std::max(0, g.sections() - 1));++g.cue;g.activeSnap = slot;
      if (row >= 0) say("SNAPSHOT " + std::to_string(slot + 1), arsPartLabel(g, row)); else say("SNAPSHOT " + std::to_string(slot + 1), arsonistFeelName(g.riff[size_t(its)].feel));
      changed();return;
    }
    revision++;
    return;
  }

  // ---- the MIXER: LEVEL, MUTE, SOLO per member
  if (page == Page::ArsonistMixer) {
    const bool arrow = a == Action::Up || a == Action::Down || a == Action::Left || a == Action::Right;
    if (a == Action::Cancel) { if (g.mixerEdit) g.mixerEdit = false; else toBand(); }
    else if (a == Action::Enter) g.mixerEdit = !g.mixerEdit;
    else if (g.mixerEdit && arrow) {
      if (g.mixerField == 0) { if (a == Action::Up || a == Action::Down) { arsSettingStep(t, AsLevel, a == Action::Up ? 1 : -1, shift); changed(); } }
      else { bool &b = g.mixerField == 1 ? t.mute_ : t.solo; b = !b; changed(); }
    } else if (a == Action::Left || a == Action::Right) g.selected = (sel + (a == Action::Right ? 1 : ArsonistTracks - 1)) % ArsonistTracks;
    else if (a == Action::Up || a == Action::Down) g.mixerField = (g.mixerField + (a == Action::Down ? 1 : 2)) % 3;
    revision++;
    return;
  }

  // ---- the SONG
  // ---- MANUAL's ARRANGER: the song of snapshots, a row each (SNAPSHOT, TIMES, THEN; its TEMPO the snapshot's)
  if (page == Page::ArsonistSong && g.arranging()) {
    const int n = g.planSections();
    g.planRow = std::clamp(g.planRow, 0, std::max(0, n - 1));
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    auto saved = [&](int i) { return i >= 0 && i < ArsonistSnapshots && bool(g.snap[size_t(i)]); };
    auto nextSaved = [&](int from, int dir) { for (int k = 1; k <= ArsonistSnapshots; ++k) { const int i = ((from + dir * k) % ArsonistSnapshots + ArsonistSnapshots) % ArsonistSnapshots; if (saved(i)) return i; } return -1; };
    auto snapName = [&](int i) { return "SNAPSHOT " + std::to_string(i + 1); };
    auto removeRow = [&](int row) { for (int k = row; k + 1 < ArsonistArrangement; ++k) g.plan[size_t(k)] = g.plan[size_t(k + 1)]; g.plan[ArsonistArrangement - 1] = ArsSection{}; };
    auto emptied = [&] { if (!g.planSections() && g.playing) g.playing = false; g.planRow = std::clamp(g.planRow, 0, std::max(0, g.planSections() - 1)); };
    auto ask = [&](int &q, auto then) {   // a question's two answers (the first does it)
      if (d || a == Action::Up || a == Action::Down) { q = 3 - q; revision++; return; }
      if (a == Action::Cancel) { q = 0; g.songIconsOff(); revision++; return; }
      if (a == Action::Enter) { const bool yes = q == 1; q = 0; g.songIconsOff(); if (yes) then(); else revision++; }
    };
    if (g.songClearAsk) { ask(g.songClearAsk, [&] { g.plan = {}; g.planRow = 0; emptied(); changed(); plain("SONG CLEARED", 900); }); return; }
    if (g.songPasteAsk) { ask(g.songPasteAsk, [&] { g.plan[size_t(g.planRow)] = g.planClip; changed(); say("PASTED", snapName(g.planClip.riff) + " > " + std::to_string(g.planRow + 1)); }); return; }
    if (g.songDeleteAsk) { ask(g.songDeleteAsk, [&] { const int was = g.plan[size_t(g.planRow)].riff; removeRow(g.planRow); emptied(); changed(); say("DELETED", snapName(was)); }); return; }
    if (a == Action::RandomizeColumn) return;   // (no song to draw: it is made of snapshots)
    if (a == Action::Cancel) { if (g.songIcon()) { g.songIconsOff(); revision++; } else toBand(); return; }
    if (a == Action::NextTrack) { const bool on = !g.songPlus; g.songIconsOff(); g.songPlus = on; revision++; return; }
    if (a == Action::PrevTrack) { const bool on = !g.songMinus; g.songIconsOff(); g.songMinus = on; revision++; return; }
    if (g.songIcon()) {   // the bar: CLEAR ALL, COPY, PASTE, -, +
      bool *icons[5] = {&g.songClear, &g.songCopy, &g.songPaste, &g.songMinus, &g.songPlus};
      int at = 0;while (at < 5 && !*icons[at]) ++at;
      if (a == Action::Down) { g.songIconsOff(); revision++; return; }
      if (d) { const int to = std::clamp(at + d, 0, 4); g.songIconsOff(); *icons[to] = true; revision++; return; }
      if (a != Action::Enter) return;
      switch (at) {
        case 0: if (!n) plain("NO ROWS", 800); else { g.songClearAsk = 1; revision++; } break;
        case 1: if (!n) { plain("NO ROWS", 800); break; }
          g.planClip = g.plan[size_t(g.planRow)];g.planClipped = true;g.songIconsOff();
          changed();say("COPIED", snapName(g.planClip.riff));break;
        case 2: if (!g.planClipped) { plain("NOTHING COPIED", 900); break; }
          if (!n) { g.plan[0] = g.planClip; g.songIconsOff(); changed(); say("PASTED", snapName(g.planClip.riff)); break; }   // (nothing to overwrite)
          g.songPasteAsk = 1;revision++;break;
        case 3: if (!n) plain("NO ROWS", 800); else { g.songDeleteAsk = 1; revision++; } break;
        default: {   // + : a row after the one chosen, the first snapshot the song doesn't play yet (else the next saved)
          if (n >= ArsonistArrangement) { plain("NO ROOM", 900); break; }
          int pick = -1;
          for (int i = 0; i < ArsonistSnapshots && pick < 0; ++i) { bool used = false; for (int k = 0; k < n; ++k) used |= g.plan[size_t(k)].riff == i; if (saved(i) && !used) pick = i; }
          if (pick < 0 && n) pick = nextSaved(g.plan[size_t(g.planRow)].riff, 1);
          if (pick < 0) { plain("NO SNAPSHOTS", 900); break; }
          const int at2 = n ? g.planRow + 1 : 0;
          for (int k = ArsonistArrangement - 1; k > at2; --k) g.plan[size_t(k)] = g.plan[size_t(k - 1)];
          g.plan[size_t(at2)] = ArsSection{int8_t(pick), 4, AxFill};g.planRow = at2;g.songIconsOff();
          changed();say("ROW " + std::to_string(at2 + 1), snapName(pick));break;
        }
      }
      return;
    }
    if (a == Action::Up) { if (g.planRow == 0) g.songPlus = true; else --g.planRow; revision++; return; }
    if (a == Action::Down) { g.planRow = std::min(g.planRow + 1, std::max(0, n - 1)); revision++; return; }
    if (!n) return;
    ArsSection &row = g.plan[size_t(g.planRow)];
    if (shift && d) {   // the columns: the row's number (ORDER), SNAPSHOT, TIMES, THEN (its TEMPO is the snapshot's)
      static const int Seq[4] = {4, 0, 1, 2};
      int at = 0;while (at < 4 && Seq[at] != g.planColumn) ++at;
      g.planColumn = Seq[(at % 4 + d + 4) % 4];revision++;return;
    }
    if (a == Action::Enter) {   // the row's snapshot loaded into the machine (its sound and its part), to work on
      const int i = row.riff;
      if (!saved(i)) { plain("EMPTY SNAPSHOT", 800); return; }
      const auto &sn = *g.snap[size_t(i)];
      g.style = sn.style;g.any = sn.any;g.tuning = sn.tuning;g.keyRoot = sn.keyRoot;g.keyScale = sn.keyScale;g.track = sn.track;g.fx = sn.fx;g.seed = sn.seed;
      const int its = std::clamp(arsSnapshotRiff(sn), 0, ArsonistRiffs - 1);
      g.riff[size_t(its)] = sn.riff[size_t(its)];
      int at = -1;for (int k = 0; k < g.sections() && at < 0; ++k) if (g.song[size_t(k)].riff == its) at = k;
      if (at >= 0) g.songRow = at;
      g.riffSelected = its;g.activeSnap = i;
      changed();say(snapName(i), "LOADED");return;
    }
    if (!d) return;
    if (g.planColumn == 4) {   // ORDER
      const int to = g.planRow + d;
      if (to < 0 || to >= n) return;
      std::swap(g.plan[size_t(g.planRow)], g.plan[size_t(to)]);g.planRow = to;
      changed();say(snapName(g.plan[size_t(to)].riff), "PLACE " + std::to_string(to + 1));return;
    }
    if (g.planColumn == 0) { const int i = nextSaved(row.riff, d); if (i >= 0) row.riff = int8_t(i); changed(); say("ROW " + std::to_string(g.planRow + 1), snapName(row.riff)); return; }
    if (g.planColumn == 1) { row.repeats = uint8_t(std::clamp(int(row.repeats) + d, 1, 16)); changed(); say(snapName(row.riff), std::to_string(row.repeats) + " TIMES"); return; }
    if (g.planColumn == 2) { row.transition = uint8_t((row.transition + d + ArsTransitions) % ArsTransitions); changed(); say("THEN", arsonistTransitionName(row.transition)); return; }
    return;
  }
  if (page == Page::ArsonistSong) {
    const int n = g.sections();
    g.songRow = std::clamp(g.songRow, 0, std::max(0, n - 1));
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    ArsSection &s = g.song[size_t(g.songRow)];
    const int riff = std::max(0, int(s.riff));
    ArsRiff &rf = g.riff[size_t(riff)];
    // The overlay: the six tracks, those playing in this part lit
    if (g.lineupOpen) {
      int &tile = g.lineupTile;
      tile = std::clamp(tile, 0, ArsonistTracks - 1);
      if (a == Action::Cancel || a == Action::TrackSettings) { g.lineupOpen = false; revision++; return; }
      if (shift && d) {   // the track's engine (the same in every part)
        auto &tt = g.track[size_t(tile)];
        arsSetEngine(g, tile, (tt.engine + d + ArsonistEngines) % ArsonistEngines, fresh(0x6d2b79f5u));
        changed();say("TRACK " + std::to_string(tile + 1), arsonistEngineName(tt.engine));return;
      }
      if (d) { tile = (tile / 4) * 4 + (tile % 4 + d + 4) % 4; revision++; return; }
      if (a == Action::Up || a == Action::Down) { tile = (tile + 4) % ArsonistTracks; revision++; return; }
      if (a == Action::Enter) {
        rf.lineup ^= uint8_t(1 << tile);
        // In, with nothing to play: a part drawn for it
        if (rf.lineup >> tile & 1 && rf.part[size_t(tile)].notes.empty()) arsDrawPart(g, riff, tile, fresh(0x0b4e2f17u));
        changed();say("TRACK " + std::to_string(tile + 1), rf.lineup >> tile & 1 ? "IN" : "OUT");return;
      }
      if (a == Action::RandomizeColumn) {
        if (shift2 && !shift) { arsVaryPart(g, riff, tile, fresh(0x7feb352du)); changed(); say("TRACK " + std::to_string(tile + 1), "VARIATION"); return; }
        if (shift) { const uint32_t sd = fresh(0x6b43a9b5u); arsNewMemberStyle(g, tile, sd); arsDrawSound(g, tile, sd); changed(); say("TRACK " + std::to_string(tile + 1), g.any ? arsonistStyleName(arsTrackStyle(g, tile)) : "NEW SOUND"); return; }
        arsDrawPart(g, riff, tile, fresh(0x0b4e2f17u));rf.lineup |= uint8_t(1 << tile);
        changed();say("TRACK " + std::to_string(tile + 1), arsPartText(rf.part[size_t(tile)]));return;
      }
      return;
    }
    // The +'s question: NEW or DUPLICATE
    if (g.songAsk) {
      if (d || a == Action::Up || a == Action::Down) { g.songAsk = 3 - g.songAsk; revision++; return; }
      if (a == Action::Cancel) { g.songAsk = 0; revision++; return; }
      if (a == Action::Enter) {
        const bool dup = g.songAsk == 2;
        g.songAsk = 0;g.songPlus = false;
        const int row = dup ? arsDuplicatePart(g, g.songRow) : arsAddPart(g, n ? g.songRow + 1 : 0, -1, fresh(0x1f83d9abu));
        if (row < 0) { plain("NO ROOM", 900); return; }
        g.songRow = row;g.lineupOpen = true;g.lineupTile = std::clamp(g.selected, 0, ArsonistTracks - 1);
        changed();say(dup ? "DUPLICATE" : "NEW PART", arsPartLabel(g, row));return;
      }
      return;
    }
    // CLEAR ALL's question: CLEAR the whole song (one INTRO left) or KEEP it
    if (g.songClearAsk) {
      if (d || a == Action::Up || a == Action::Down) { g.songClearAsk = 3 - g.songClearAsk; revision++; return; }
      if (a == Action::Cancel) { g.songClearAsk = 0; g.songClear = false; revision++; return; }
      if (a == Action::Enter) {
        const bool clear = g.songClearAsk == 1;
        g.songClearAsk = 0;g.songClear = false;
        if (!clear) { revision++; return; }
        arsClearSong(g, fresh(0x2c1b3c6du));
        g.songRow = 0;g.songColumn = 0;
        if (g.playing) { g.cueSection = 0; g.cueAtBar = false; ++g.cue; }
        changed();say("SONG CLEARED", arsPartLabel(g, 0));return;
      }
      return;
    }
    // PASTE's question: OVERWRITE the part chosen with the one copied, or KEEP it
    if (g.songPasteAsk) {
      if (d || a == Action::Up || a == Action::Down) { g.songPasteAsk = 3 - g.songPasteAsk; revision++; return; }
      if (a == Action::Cancel) { g.songPasteAsk = 0; g.songPaste = false; revision++; return; }
      if (a == Action::Enter) {
        const bool over = g.songPasteAsk == 1;
        g.songPasteAsk = 0;g.songPaste = false;   // (back to the parts)
        if (!over || !g.clip) { revision++; return; }
        const bool looped = g.loopRiff && g.riffSelected == g.song[size_t(g.songRow)].riff;
        if (!arsPastePart(g, g.songRow, *g.clip, g.clipSection)) { plain("NO ROOM", 900); return; }
        if (looped) g.riffSelected = g.song[size_t(g.songRow)].riff;   // (the part looping: the pasted one loops)
        changed();say("PASTED", g.clipName + " > " + std::to_string(g.songRow + 1));return;
      }
      return;
    }
    // The -'s question: DELETE or KEEP the part chosen
    if (g.songDeleteAsk) {
      if (d || a == Action::Up || a == Action::Down) { g.songDeleteAsk = 3 - g.songDeleteAsk; revision++; return; }
      if (a == Action::Cancel) { g.songDeleteAsk = 0; g.songMinus = false; revision++; return; }
      if (a == Action::Enter) {
        const bool del = g.songDeleteAsk == 1;
        g.songDeleteAsk = 0;g.songMinus = false;   // (back to the parts)
        if (!del) { revision++; return; }
        const std::string name = arsPartLabel(g, g.songRow);
        arsRemovePart(g, g.songRow);
        g.songRow = std::min(g.songRow, g.sections() - 1);
        changed();say("DELETED", name);return;
      }
      return;
    }
    if (a == Action::RandomizeColumn) {
      if (shift && !shift2) {   // a whole song (the arrangement too)
        const bool was = g.playing;arsDrawSong(g, fresh(0x510e527fu), true);g.playing = was;g.songRow = 0;
        changed();say("NEW SONG", arsStyleTitle(g));return;
      }
      if (shift2 && !shift) { arsDrawRiff(g, riff, fresh(0x3c6ef372u), true); changed(); say(arsPartLabel(g, g.songRow), "NEW PARTS"); return; }
      arsDrawPartType(g, riff, rf.feel, fresh(0x9b05688cu));
      changed();say(arsPartLabel(g, g.songRow), std::to_string(rf.tempo) + " BPM");return;
    }
    if (a == Action::Cancel) { if (g.songIcon()) { g.songIconsOff(); revision++; } else toBand(); return; }
    // F2: the + ; F1: the - (both for the part chosen)
    if (a == Action::NextTrack) { const bool on = !g.songPlus; g.songIconsOff(); g.songPlus = on; revision++; return; }
    if (a == Action::PrevTrack) { const bool on = !g.songMinus; g.songIconsOff(); g.songMinus = on; revision++; return; }
    // The bar, left to right: CLEAR ALL, COPY, PASTE, -, +
    if (g.songClear) {   // the whole song cleared (asked first)
      if (a == Action::Enter) { g.songClearAsk = 1; revision++; }
      else if (a == Action::Right) { g.songClear = false; g.songCopy = true; revision++; }
      else if (a == Action::Down) { g.songClear = false; revision++; }
      return;
    }
    if (g.songCopy) {   // the part chosen copied (as it is now)
      if (a == Action::Enter && n > 0) {
        const auto &sc = g.song[size_t(g.songRow)];
        g.clip = std::make_shared<const ArsRiff>(g.riff[size_t(std::max(0, int(sc.riff)))]);g.clipSection = sc;g.clipName = arsPartLabel(g, g.songRow);
        g.songCopy = false;   // (back to the parts: choose where it goes)
        changed();say("COPIED", g.clipName);
      }
      else if (a == Action::Left) { g.songCopy = false; g.songClear = true; revision++; }
      else if (a == Action::Right) { g.songCopy = false; g.songPaste = true; revision++; }
      else if (a == Action::Down) { g.songCopy = false; revision++; }
      return;
    }
    if (g.songPaste) {   // the part copied, over the part chosen (asked first)
      if (a == Action::Enter) { if (!g.clip) plain("NOTHING COPIED", 900); else { g.songPasteAsk = 1; revision++; } }
      else if (a == Action::Left) { g.songPaste = false; g.songCopy = true; revision++; }
      else if (a == Action::Right) { g.songPaste = false; g.songMinus = true; revision++; }
      else if (a == Action::Down) { g.songPaste = false; revision++; }
      return;
    }
    // The - (left of the +)
    if (g.songMinus) {
      if (a == Action::Enter) { if (n <= 1) plain("THE LAST PART", 800); else { g.songDeleteAsk = 1; revision++; } }
      else if (a == Action::Left) { g.songMinus = false; g.songPaste = true; revision++; }
      else if (a == Action::Right) { g.songMinus = false; g.songPlus = true; revision++; }
      else if (a == Action::Down) { g.songMinus = false; revision++; }
      return;
    }
    // The + (top right)
    if (g.songPlus) {
      if (a == Action::Enter) { g.songAsk = 1; revision++; }
      else if (a == Action::Left) { g.songPlus = false; g.songMinus = true; revision++; }
      else if (a == Action::Down) { g.songPlus = false; revision++; }   // (back to the part chosen)
      return;
    }
    if ((a == Action::Up || a == Action::Down) && shift) {   // the part's TYPE: drawn anew in it
      const int feel = arsNextFeel(rf.feel, a == Action::Up ? 1 : -1);
      arsDrawPartType(g, riff, feel, fresh(0x9b05688cu + uint32_t(feel)));
      changed();say(arsPartLabel(g, g.songRow), std::to_string(rf.tempo) + " BPM");return;
    }
    if (a == Action::Up) { if (g.songRow == 0) g.songPlus = true; else --g.songRow; revision++; return; }
    if (a == Action::Down) { g.songRow = std::min(g.songRow + 1, std::max(0, n - 1)); revision++; return; }
    if (shift && d) {   // the columns, left to right: the part's number (its place: ORDER), TYPE, TIMES, THEN, TEMPO
      static const int Seq[5] = {4, 0, 1, 2, 3};
      int at = 0;while (at < 5 && Seq[at] != g.songColumn) ++at;
      g.songColumn = Seq[(at % 5 + d + 5) % 5];revision++;return;
    }
    if (a == Action::Enter) { g.lineupOpen = true; g.lineupTile = std::clamp(g.selected, 0, ArsonistTracks - 1); revision++; return; }
    if (!d || n == 0) return;
    if (g.songColumn == 4) {   // ORDER: LEFT moves the part up the song, RIGHT down
      const int to = g.songRow + d;
      if (to < 0 || to >= n) return;
      std::swap(g.song[size_t(g.songRow)], g.song[size_t(to)]);
      if (g.playing && !g.loopRiff && (g.nowSection == g.songRow || g.nowSection == to)) { g.cueSection = g.nowSection == g.songRow ? to : g.songRow; g.cueAtBar = true; ++g.cue; }
      g.songRow = to;
      changed();say(arsPartLabel(g, to), "PLACE " + std::to_string(to + 1));return;
    }
    if (g.songColumn == 0) {   // TYPE, as SHIFT + UP / DOWN
      const int feel = arsNextFeel(rf.feel, d);
      arsDrawPartType(g, riff, feel, fresh(0x9b05688cu + uint32_t(feel)));
      say(arsPartLabel(g, g.songRow), std::to_string(rf.tempo) + " BPM");
    } else if (g.songColumn == 1) {
      if (d < 0 && s.repeats <= 1) {   // below once: the part removed (never the last)
        if (n <= 1) { plain("THE LAST PART", 800); return; }
        arsRemovePart(g, g.songRow);
        g.songRow = std::min(g.songRow, g.sections() - 1);
        changed(); plain("PART REMOVED", 800); return;
      }
      s.repeats = uint8_t(std::clamp(int(s.repeats) + d, 1, 16));
      say(arsPartLabel(g, g.songRow), std::to_string(s.repeats) + " TIMES");
    } else if (g.songColumn == 2) {
      s.transition = uint8_t((s.transition + d + ArsTransitions) % ArsTransitions);
      say("THEN", arsonistTransitionName(s.transition));
    } else {
      rf.tempo = std::clamp(rf.tempo + d * (shift2 ? 10 : 1), 40, 290);
      say("TEMPO", std::to_string(rf.tempo));
    }
    changed();
    return;
  }

  // ---- the three X gestures, on the BAND, TRACK and SETTINGS pages
  if (a == Action::RandomizeColumn) {
    const int riff = riffNow();
    if (shift2 && !shift) { arsVaryPart(g, riff, sel, fresh(0x7feb352du)); changed(); say(member, "VARIATION"); return; }
    // On the TRACK page, and anywhere in a seat (PARLIAMENT, ORCHESTRA): X held anew from any genre, style and part (a sound for it); SHIFT + X
    // held new notes in its genre, style and part
    if ((page == Page::ArsonistTrack || hostSeat() >= 0) && t.engine != AeOff) {
      if (shift) arsMemberPattern(g, riff, sel, fresh(0x6b43a9b5u)); else arsMemberAnew(g, riff, sel, fresh(0x0b4e2f17u));
      changed(); say(arsonistStyleName(arsTrackStyle(g, sel)), arsPartText(g.riff[size_t(std::clamp(riff, 0, ArsonistRiffs - 1))].part[size_t(sel)]));
      return;
    }
    if (shift) { const uint32_t sd = fresh(0x6b43a9b5u); arsNewMemberStyle(g, sel, sd); arsDrawSound(g, sel, sd); changed(); say(member, arsHasOwnStyle(g, sel) ? arsonistStyleName(arsTrackStyle(g, sel)) : "NEW SOUND"); return; }
    arsDrawPart(g, riff, sel, fresh(0x0b4e2f17u));
    changed(); say(member, arsPartText(g.riff[size_t(riff)].part[size_t(sel)]));
    return;
  }

  // ---- TRACK SETTINGS (B)
  if (page == Page::ArsonistSettings) {
    if (a == Action::Cancel || a == Action::Enter) { toBand(); return; }
    if (a == Action::Up || a == Action::Down) {
      int rows[ArsSettings] = {};const int count = arsSettingRows(t, arsSettingTab(g.setting), rows);   // (within the tab shown)
      int at = 0;for (int i = 0; i < count; ++i) if (rows[i] == g.setting) at = i;
      if (count) g.setting = rows[(at + (a == Action::Down ? 1 : count - 1)) % count];
      revision++; return;
    }
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    if (!d) return;
    if (g.setting == AsEngine) {   // another engine: its sound and its parts in every riff drawn for it
      arsSetEngine(g, sel, (t.engine + d + ArsonistEngines) % ArsonistEngines, fresh(0x6d2b79f5u));
      changed(); say("ENGINE", arsonistEngineName(t.engine)); return;
    }
    if (g.setting == AsOut) {   // OUT: the channels the member plays on (those the outputs play)
      t.out = uint8_t(trackOutStep(t.out, d, speakerMap.present));
      changed(); say("OUT", trackOutName(t.out)); return;
    }
    arsSettingStep(t, g.setting, d, shift);
    changed(); say(arsSettingName(g.setting), arsSettingText(t, g.setting));
    return;
  }

  // ---- the TRACK page: the board
  if (page == Page::ArsonistTrack) {
    const int panels = arsPanels(t);
    auto &panel = g.unit[size_t(sel)];
    if (panel >= panels) panel = 0;
    const int unit = arsPanelUnit(t, panel);
    auto &knob = g.knob[size_t(sel)][size_t(panel)];
    // GENRE, STYLE and PART before the first panel's own knobs (a guitar's: RIFF, alone)
    const int lead = arsPanelLead(t, panel);
    const int knobs = lead + (unit < 0 ? 0 : arsUnitKnobs(t, unit));
    if (knob >= knobs) knob = 0;
    if (a == Action::Cancel) { toBand(); return; }
    if (a == Action::LockParams && unit < 0) {   // RIFF drawn anew: any genre, style and part, the sound kept
      arsMemberAnew(g, riffNow(), sel, fresh(0x2545f491u), false);
      changed(); say(arsonistStyleName(arsTrackStyle(g, sel)), arsMemberKnobText(g, riffNow(), sel, 2)); return;
    }
    if (a == Action::LockParams) { arsUnitDraw(g, sel, unit, fresh(0x2545f491u)); changed(); say(arsUnitName(t, unit), "RANDOM"); return; }
    // the part's TYPE: SHIFT + UP / DOWN the next one, SHIFT + A held another of its genre and style
    if (((a == Action::LockFxLfos && shift) || ((a == Action::Up || a == Action::Down) && shift)) && t.engine != AeOff) {
      const int riff = riffNow();
      if (riff < 0 || riff >= ArsonistRiffs || !g.riff[size_t(riff)].drawn) return;
      if (a == Action::LockFxLfos) {
        if (!arsMemberAnyPart(g, riff, sel, fresh(0x7f4a7c15u))) { say(arsonistStyleName(arsTrackStyle(g, sel)), std::string("NOTHING FOR ") + arsonistEngineName(t.engine)); return; }   // (its recipe has none)
      }
      else arsMemberKnobStep(g, riff, sel, 2, a == Action::Down ? 1 : -1, fresh(0x3b9d27e1u));
      const ArsRiff &rf = g.riff[size_t(riff)];const ArsPart &p = rf.part[size_t(sel)];
      changed();say(member, arsPartText(p) + (arsDrumEngine(t.engine) ? "  " + std::to_string(int(std::lround(float(rf.tempo) * p.speed))) + " BPM" : ""));
      return;
    }
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    if (shift && d) {
      panel = uint8_t((panel + d + panels) % panels);
      const int to = arsPanelUnit(t, panel);
      plain(to < 0 ? "RIFF" : arsUnitName(t, to), 600); revision++; return;
    }
    if (a == Action::Up || a == Action::Down) { knob = uint8_t((knob + (a == Action::Down ? 1 : knobs - 1)) % knobs); revision++; return; }
    if (a == Action::Enter) {   // a pedal on or off
      if (unit >= 0 && arsKnobName(t, unit, 1) == "SWITCH") { arsKnobStep(t, unit, 1, arsKnobText(t, unit, 1) == "ON" ? -1 : 1, false); changed(); say(arsUnitName(t, unit), arsKnobText(t, unit, 1)); }
      return;
    }
    if (!d) return;
    if (knob < lead) {
      const int riff = riffNow();
      arsMemberKnobStep(g, riff, sel, knob, d, fresh(0x51ed2705u + uint32_t(knob)));
      changed(); say(arsMemberKnobName(knob), arsMemberKnobText(g, riff, sel, knob));
      return;
    }
    arsKnobStep(t, unit, knob - lead, d, shift);
    changed(); say(arsKnobName(t, unit, knob - lead), arsKnobText(t, unit, knob - lead));
    return;
  }

  // ---- the BAND page
  if (page == Page::ArsonistBand) {
    if (a == Action::LockParams) {   // SHIFT + B held: a new part of any kind for the member, in the part playing
      const int riff = riffNow();
      if (riff < 0 || riff >= ArsonistRiffs || !g.riff[size_t(riff)].drawn) return;
      arsDrawAnyPart(g, riff, sel, fresh(0x7f4a7c15u));
      const ArsRiff &rf = g.riff[size_t(riff)];const ArsPart &p = rf.part[size_t(sel)];
      changed();say(member, arsPartText(p) + (arsDrumEngine(t.engine) ? "  " + std::to_string(int(std::lround(float(rf.tempo) * p.speed))) + " BPM" : ""));
      return;
    }
    if (a == Action::Left || a == Action::Right) { g.selected = (sel / 4) * 4 + (sel % 4 + (a == Action::Right ? 1 : 3)) % 4; revision++; return; }
    if (a == Action::Up || a == Action::Down) { g.selected = (sel + 4) % ArsonistTracks; revision++; return; }
    if (a == Action::Enter && shift) {   // the member in or out of the part playing (or chosen)
      const int riff = riffNow();
      ArsRiff &rf = g.riff[size_t(riff)];
      rf.lineup ^= uint8_t(1 << sel);
      if (rf.lineup >> sel & 1 && rf.part[size_t(sel)].notes.empty()) arsDrawPart(g, riff, sel, fresh(0x0b4e2f17u));
      changed();say(member, rf.lineup >> sel & 1 ? "IN" : "OUT");return;
    }
    if (a == Action::Enter) { page = Page::ArsonistTrack; revision++; return; }
  }
}
} // namespace amalthea
