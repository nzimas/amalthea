// GRANOLA's controls (docs/GRANOLA.md).
//   TRACK page   UP / DOWN choose a parameter, LEFT / RIGHT change it (SHIFT: ten times further).
//                F1 / F2 change track; past the last, the + (ENTER: one track more, up to six; a blank session
//                shows one, as DRUMATIC's rows). PLAY starts and stops this track; SHIFT + PLAY every track.
//   SHIFT + UP / DOWN  the track an octave up or down (-3 .. +3), any mode, at once.
//   X held       new values for the track's cloud.
//   A            the LFO page: LFOS (four LFOs: SHAPE, RATE, PHASE) and MATRIX (destinations x LFOs),
//                F1 / F2 between them; the die (top right) rolls both. A again returns; held, switches them off and on (kept).
//   SHIFT + X held  (SYNTH) a new sound and a new line: any recipe, new seeds.
//   FUNC + X held   a variation inside the recipe, on any track: HOLOS, WEASEL, LILLIPUT, the SYNTH (any MODE),
//                a SAMPLE track's cloud or mangle (HOLOS: always a sharp one). The popup says VARIATION.
//   B            TRACK SETTINGS: SOURCE (SAMPLE / SYNTH), then SAMPLE (the picker) or SYNTH (its page:
//                SOUND, the recipe and the hybrid's parameters, and LINE, VASCULAR's melody; F1 / F2
//                between them; ENTER on RECIPE or on a LINE cell draws a new seed; X held: a new sound
//                or a new line). B again returns.
//                MODE (a SAMPLE track): GRAINS or MANGLER, the sample played, cut and broken
//                (its ten cells replace the cloud's; X held draws a new mangle).
//   LILLIPUT     (SOURCE's third choice) the no-input mixer: eight channels in the track. SHIFT + UP / DOWN choose
//                a channel in its rack, SHIFT + LEFT / RIGHT the other rack; UP / DOWN a cell, LEFT / RIGHT change it.
//                X held: the channel drawn anew; SHIFT + X held: a whole new patch, any recipe. RECIPE (TRACK
//                SETTINGS): LEFT / RIGHT a patch of the next recipe, ENTER another of the same.
//   WEASEL       (SOURCE's fourth choice) a West Coast voice: eight modules. SHIFT + the cross chooses a module; UP / DOWN
//                a cell, LEFT / RIGHT change it. FUNC + ENTER: the PATCH (SHIFT + LEFT / RIGHT the source, UP / DOWN the
//                destination, LEFT / RIGHT the amount); FUNC + ENTER or BACK closes it. X held: the module (in the PATCH, the
//                pins) drawn anew; SHIFT + X held: a whole new patch. RECIPE as LILLIPUT's; TAPE: the sample its REELS read.
//   HOLOS        (SOURCE's fifth choice) a whole synthesizer drawn from every engine's pieces, as a two-row rack. SHIFT +
//                LEFT / RIGHT chooses a module along the row, SHIFT + UP / DOWN the other row; UP / DOWN a knob, LEFT /
//                RIGHT turn it. X held: the module's values anew; FUNC + ENTER: another module of its kind in its place; SHIFT
//                + X held: a whole new synthesizer. RECIPE as LILLIPUT's. A modulator's TARGET re-patches its lead.
//   ATOMSMASH    (SOURCE's sixth choice) our GlitchScaper channel: a two-layer Euclidean sequencer firing five envelopes
//                over a tone, noise or tape, a glitch, a comb and a filter. SHIFT + LEFT / RIGHT: the panel (SEQUENCE,
//                SOUND, GLITCH, MAKE); UP / DOWN a cell, LEFT / RIGHT change it; on an envelope FUNC + ENTER steps its shape.
//                X held: GlitchScaper's MAKE for the panel (GUIDED by MAKE's options); SHIFT + X held: a whole patch made
//                RANDOM; FUNC + X held: MINIMAL. RECIPE: a factory preset's channel (ENTER: it again, as it was).
//   ENTER        locks the parameter chosen (a padlock): no draw touches it until ENTER again. On HUMUS and KNOSSOS's
//                lights ENTER plays, and FUNC + ENTER locks.
//   Y            LIFEBLOOD with the six tracks as its inputs; BACK (L2) or F1 (lit amber) returns to the track.
//   FUNC + bottom-middle  the MIXER: a fader per track. LEFT / RIGHT the track, UP / DOWN its LEVEL.
//   Bottom-middle  SNAPSHOTS (tap loads, hold stores); SHIFT + bottom-middle SESSIONS (tap loads,
//                hold saves, ENTER: SESSION SETTINGS: KEY (ROOT, SCALE, TEMPO), DELAY, REVERB).
#include "core.hpp"
#include "granola.hpp"
#include "lifeblood.hpp"
#include <algorithm>
#include <cctype>
#include <chrono>
#include <cmath>
#include <optional>
namespace amalthea {

void Editor::openGranola() {
  static uint64_t births = 0;
  if (!granola) {   // a blank session: a random root and scale, TEMPO at 76
    granola = std::make_shared<GranolaState>(); granola->born = ++births;
    uint32_t s = project.seed ^ 0x3c6ef372u;
    if (entropy) s ^= randomNext(entropy);
    if (!s) s = 1;
    granola->root = int(randomNext(s) % 12u); granola->scale = int(randomNext(s) % uint32_t(Scales)); granola->keySet = true;
    granola->tempo = GranolaBlankTempo;
    granola->tracks = 1;   // one track; the + after it adds the next (as DRUMATIC's rows)
  }
  if (!granolaLifeblood) {
    granolaLifeblood = std::make_shared<LifebloodSession>();
    auto &n = granolaLifeblood->network;
    uint32_t seed = granolaLifeblood->seed;
    lifebloodSetInputs(n, GranolaTracks, 0x3f, seed);
    granolaLifeblood->seed = seed;
  }
  lifeblood = granolaLifeblood;
  if (!lifeblood->network.generation) lifeblood->network.generation = ++lbGeneration;
  lbInputs = GranolaTracks;
  granolaMode = true;
  page = Page::GranolaTrack;
  granola->playAll(false);
  ++granola->revision;
}

void Editor::granolaAction(Action a) {
  if (!granola) openGranola();
  auto &g = *granola;
  granolaFitSetting(g);
  auto &t = g.track[size_t(g.selected)];
  auto say = [&](const std::string &name, const std::string &value) { notice = name; noticeDetail = value; noticeMs = 900; noticeDetailSerial = ++noticeSerial; };
  auto plain = [&](const std::string &text, int ms = 1300) { notice = text; noticeDetail.clear(); noticeMs = ms; ++noticeSerial; };
  auto changed = [&] { ++g.revision; revision++; };
  auto fresh = [&](uint32_t salt) {
    uint32_t seed = project.seed ^ uint32_t(g.revision * 0x9e3779b9u) ^ uint32_t((g.selected + 1) * salt);
    if (entropy) seed ^= randomNext(entropy);
    return seed ? seed : 1u;
  };
  auto resynth = [&] { t.name = granolaSynthRecipeName(t.syn); ++t.synthSerial; changed(); };
  // ---- LUNA: a cable in hand goes from output to output with the cross; ENTER plugs it in (into where it came from: out it comes), BACK
  // puts it down. Whatever else is pressed puts it down too, but for the keys held and PLAY.
  if (g.lunCable >= 0) {
    if (!t.luna || page != Page::GranolaTrack || g.plus || !granolaLunaSocket(g.lunCable)) g.lunCable = -1;
    else {
      const int cx = a == Action::Right ? 1 : a == Action::Left ? -1 : 0, cy = a == Action::Down ? 1 : a == Action::Up ? -1 : 0;
      if (cx || cy) { g.lunCableAt = granolaLunaCarry(g.lunCableAt, cx, cy); revision++; return; }
      if (a == Action::Enter) { const int to = g.lunCable;g.lunCable = -1;granolaLunaPlug(t, to, g.lunCableAt);changed();say(granolaLunaCellName(to), granolaLunaCellText(t, to));noticeMs = 1200;g.shown = GranolaLunaShown;g.shownSerial = noticeSerial;return; }
      if (a == Action::Back || a == Action::Cancel || a == Action::TrackSettings) { g.lunCable = -1; revision++; return; }
      if (a != Action::ShiftDown && a != Action::ShiftUp && a != Action::Shift2Down && a != Action::Shift2Up && a != Action::Play) { g.lunCable = -1; revision++; }
    }
  }
  // ---- LOCKS: ENTER on the track page locks the parameter chosen, and frees it again. Where ENTER had work of its own FUNC +
  // ENTER does that now; where it plays (HUMUS's footswitch, KNOSSOS's lights) it still does, and FUNC + ENTER locks.
  if (a == Action::Enter && page == Page::GranolaTrack && !g.plus && (granolaEnterPlays(g) ? shift2 && !shift : !shift2)) {
    if (const int lock = granolaLockHere(g, shift); lock >= 0) {
      granolaToggleLock(t, lock);
      notice.clear();   // (no popup over the padlock)
      changed();
      return;
    }
  }
  // Whatever this press draws, what is locked is put back after it.
  struct Keep {
    GranolaTrackState &t;std::optional<GranolaTrackState> was;
    ~Keep() { if (was) granolaKeepLocked(t, *was); }
  } keep{t, {}};
  if (!t.locks.empty()) {
    const bool step = a == Action::Enter || a == Action::Left || a == Action::Right;
    if ((a == Action::RandomizeColumn && (page == Page::GranolaTrack || page == Page::GranolaSettings || page == Page::GranolaLfo)) || (page == Page::GranolaLfo && a == Action::Enter && g.lfoRow < 0)
        || (page == Page::GranolaSettings && step && (g.setting == GsSource || g.setting == GsEngine || g.setting == GsMode || g.setting == GsSample || g.setting == GsFamily))) keep.was = t;
  }
  // ---- PERFORMANCE: B held (on the track, its settings or the LFOs). On: everything may be changed, for
  // now. Off: the machine returns to how it was when PERF began; the tracks keep playing (or not).
  if (a == Action::LockParams) {
    if (page != Page::GranolaTrack && page != Page::GranolaSettings && page != Page::GranolaLfo) return;
    if (!g.perf) { granolaPerfStart(g, granolaLifeblood.get()); plain("PERFORMANCE ON", 1000); }
    else {
      granolaPerfEnd(g, granolaLifeblood.get());
      if (granolaLifeblood) { granolaLifeblood->network.generation = ++lbGeneration; if (!granolaLifeblood->network.live(lbVertex)) lbVertex = LifebloodOut; }
      g.lfoEdit = false;
      plain("PERFORMANCE OFF", 1000);
    }
    revision++;
    return;
  }
  auto toTrack = [&] {
    if (page == Page::GranolaPicker && !g.auditionPath.empty()) { g.auditionPath.clear(); ++g.audition; }
    page = Page::GranolaTrack;
  };
  // SHIFT also turns BODY into TONE and LEVEL into PAN on the track page: the cell's name changes.
  if (a == Action::ShiftDown || a == Action::ShiftUp) { shift = a == Action::ShiftDown; revision++; return; }
  if (a == Action::Shift2Down || a == Action::Shift2Up) { shift2 = a == Action::Shift2Down; return; }
  if (g.plus && a != Action::PrevTrack && a != Action::NextTrack && a != Action::Enter) { g.plus = false; revision++; }   // (the + is left)
  // ---- leaving LIFEBLOOD (and the other pages) for the track
  if (a == Action::Back || a == Action::Home) {
    if (page == Page::GranolaTrack && t.weasel && g.wslPatch) { g.wslPatch = false; revision++; return; }   // (WEASEL's PATCH closes first)
    // (The Brick has no CANCEL: BACK does its work.) The picker's samples go up to the folders first.
    if (a == Action::Back && page == Page::GranolaPicker && !g.pickFolder && !g.shelves.empty()) {
      if (!g.auditionPath.empty()) { g.auditionPath.clear(); ++g.audition; }
      g.pickFolder = true; revision++; return;
    }
    // LIFEBLOOD's inner pages return to its field first, the field to the track.
    if (inLifeblood()) { page = page == Page::LifebloodField ? Page::GranolaTrack : Page::LifebloodField; return; }
    toTrack(); return;
  }
  if (a == Action::Play) {
    // PLAY: this track. SHIFT + PLAY: every track (stops them all if any plays).
    if (shift) { const bool on = !g.anyPlaying(); g.playAll(on); plain(on ? "PLAY ALL" : "STOP ALL", 700); }
    else { auto &me = g.track[size_t(g.selected)]; me.playing = !me.playing; plain(me.playing ? "PLAY " + std::to_string(g.selected + 1) : "STOP " + std::to_string(g.selected + 1), 700); }
    changed();
    return;
  }
  if (a == Action::Mixer) {   // FUNC + bottom-middle: the MIXER; again, the track
    const bool open = page == Page::GranolaMixer;
    toTrack();
    if (!open) page = Page::GranolaMixer;
    revision++;
    return;
  }
  if (a == Action::Master) {   // Y: LIFEBLOOD over the six tracks
    if (page == Page::GranolaPicker) toTrack();
    if (!g.lifeblood) { g.lifeblood = true; changed(); }
    page = Page::LifebloodField; lbVertex = LifebloodTrackBase;
    return;
  }
  // TRACK SETTINGS' tabs: SHIFT + F1 / F2 (F1 / F2 alone still choose the track).
  if (shift && page == Page::GranolaSettings && (a == Action::PrevTrack || a == Action::NextTrack)) {
    int tab = granolaSettingTab(g.setting);
    std::array<int, GranolaSettings> rows{};
    for (int i = 0; i < GranolaTrackTabs; ++i) {   // (a tab with no rows for this track is passed over)
      tab = (tab + (a == Action::NextTrack ? 1 : GranolaTrackTabs - 1)) % GranolaTrackTabs;
      if (granolaHasTab(t, tab) && granolaSettingRows(t, tab, rows) > 0) break;
    }
    g.setting = rows[0];
    revision++;
    return;
  }
  if ((a == Action::PrevTrack || a == Action::NextTrack) && page != Page::GranolaSessionSettings && page != Page::GranolaLfo) {
    if (page == Page::GranolaPicker || page == Page::GranolaSnapshots || page == Page::GranolaSessions) return;
    // the tracks shown, then the + (while there are fewer than six; on the pages that show the tracks' tabs)
    const bool plusHere = g.tracks < GranolaTracks && hostSeat() < 0 && (page == Page::GranolaTrack || page == Page::GranolaSettings);
    const int stops = g.tracks + (plusHere ? 1 : 0), at = g.plus && plusHere ? g.tracks : std::min(g.selected, g.tracks - 1);
    const int next = (at + (a == Action::NextTrack ? 1 : stops - 1)) % stops;
    g.plus = next >= g.tracks;
    if (g.plus) { notice.clear(); revision++; return; }
    g.selected = next;
    granolaFitSetting(g);
    say("TRACK " + std::to_string(g.selected + 1), g.track[size_t(g.selected)].name.empty() ? "EMPTY" : g.track[size_t(g.selected)].name);
    revision++;
    return;
  }
  // the + : ENTER adds the next track (empty), selected
  if (g.plus && a == Action::Enter) {
    if (granolaAddTrack(g)) { changed(); say("TRACK " + std::to_string(g.selected + 1), "EMPTY"); }
    g.plus = false;
    return;
  }

  // ---- SNAPSHOTS (bottom-middle) and SESSIONS (SHIFT + bottom-middle)
  if (a == Action::Patterns) { if (page == Page::GranolaSnapshots) toTrack(); else { toTrack(); page = Page::GranolaSnapshots; } return; }
  if (a == Action::Session) { if (page == Page::GranolaSessions) toTrack(); else { toTrack(); page = Page::GranolaSessions; ++g.browse; } return; }
  if (page == Page::GranolaSnapshots || page == Page::GranolaSessions) {
    const bool snapshots = page == Page::GranolaSnapshots;
    int &slot = snapshots ? g.snapshotSlot : g.sessionSlot;
    const int count = snapshots ? GranolaSnapshots : GranolaSessionSlots;
    // SESSIONS: + above the slots; ENTER there clears GRANOLA to a blank slate, as after a restart
    if (!snapshots && g.sessionNew) {
      if (a == Action::Down || a == Action::Left || a == Action::Right) { g.sessionNew = false; revision++; }
      else if (a == Action::Cancel || a == Action::TrackSettings) { g.sessionNew = false; toTrack(); }
      else if (a == Action::Enter) {
        granola.reset(); granolaLifeblood.reset(); openGranola();
        if (!granolaLifeblood->network.live(lbVertex)) lbVertex = LifebloodOut;
        revision++; plain("NEW SESSION", 1000);
      }
      return;
    }
    if (!snapshots && a == Action::Up && slot < 8) { g.sessionNew = true; revision++; return; }
    if (a == Action::Left) slot = (slot + count - 1) % count;
    if (a == Action::Right) slot = (slot + 1) % count;
    if (a == Action::Up) slot = (slot + count - 8) % count;
    if (a == Action::Down) slot = (slot + 8) % count;
    if (a == Action::Cancel || a == Action::TrackSettings) { toTrack(); return; }
    if (a == Action::Enter) { page = Page::GranolaSessionSettings; g.settingsTab = GtKey; g.settingsField = 0; return; }
    if (snapshots && a == Action::SavePattern) {
      granolaStoreSnapshot(g, slot, granolaLifeblood.get());
      g.activeSnapshot = slot;
      plain("SNAPSHOT " + std::to_string(slot + 1) + " STORED", 1200);
    }
    if (snapshots && a == Action::LoadPattern) {
      if (!g.stored[size_t(slot)]) { plain("EMPTY SNAPSHOT"); return; }
      granolaRecallSnapshot(g, slot, granolaLifeblood.get());
      if (granolaLifeblood) {
        granolaLifeblood->network.generation = ++lbGeneration;
        if (!granolaLifeblood->network.live(lbVertex)) lbVertex = LifebloodOut;
      }
      revision++;
      plain("SNAPSHOT " + std::to_string(slot + 1), 1000);
    }
    // The main loop does the file work and reports it.
    if (!snapshots && a == Action::LoadSession) g.sessionRequest = 1;
    if (!snapshots && a == Action::SaveSession) g.sessionRequest = 2;
    return;
  }
  // ---- the MIXER: a fader per track. LEFT / RIGHT choose the track (it is the selected one), UP / DOWN move its LEVEL
  // (SHIFT: ten times further). No MUTE, no SOLO, no edit (the owner's call); TRACK SETTINGS' MIX has the same LEVEL.
  if (page == Page::GranolaMixer) {
    if (a == Action::TrackSettings || a == Action::ColumnSettings || a == Action::LockFxLfos) page = Page::GranolaTrack;   // B, A: their pages
    else {
      if (a == Action::Cancel) toTrack();
      else if (a == Action::Up || a == Action::Down) {
        auto &v = t.value[GLevel];
        v = std::clamp(std::round((v + (a == Action::Up ? 1 : -1) * (shift ? .1f : .01f)) * 100) / 100, 0.f, 1.f);
        changed();
      } else if (a == Action::Left || a == Action::Right) g.selected = (std::min(g.selected, g.tracks - 1) + (a == Action::Right ? 1 : g.tracks - 1)) % g.tracks;
      revision++;
      return;
    }
  }
  // ---- SESSION SETTINGS: KEY, DELAY, REVERB (F1 / F2)
  if (page == Page::GranolaSessionSettings) {
    if (a == Action::Cancel || a == Action::Enter || a == Action::TrackSettings) { toTrack(); return; }
    if (a == Action::PrevTrack || a == Action::NextTrack) { const int tabs = granolaSettingsTabCount(g); g.settingsTab = (g.settingsTab + (a == Action::NextTrack ? 1 : tabs - 1)) % tabs; g.settingsField = 0; return; }
    if (g.settingsTab == GtSpeakers) { bool moved = false; if (speakersAction(g.speakers, g.settingsField, a, moved) && moved) changed(); return; }
    const int fields = granolaSettingsFields(g.settingsTab);
    if (a == Action::Up) { g.settingsField = (g.settingsField + fields - 1) % fields; return; }
    if (a == Action::Down) { g.settingsField = (g.settingsField + 1) % fields; return; }
    int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    if (!d) return;
    granolaSettingsStep(g, g.settingsTab, g.settingsField, d, shift);
    say(granolaSettingsFieldName(g.settingsTab, g.settingsField), granolaSettingsValue(g, g.settingsTab, g.settingsField));
    changed();
    return;
  }
  // ---- the picker
  if (page == Page::GranolaPicker) {
    auto audition = [&] {
      const auto &shelves = g.shelves;
      if (g.shelf < int(shelves.size()) && g.entry < int(shelves[size_t(g.shelf)].entries.size()))
        g.auditionPath = shelves[size_t(g.shelf)].entries[size_t(g.entry)].path;
      else g.auditionPath.clear();
      ++g.audition;
    };
    auto silence = [&] { if (!g.auditionPath.empty()) { g.auditionPath.clear(); ++g.audition; } };
    const int shelves = int(g.shelves.size());
    // BACK from a folder's samples: its group's folders; from the folders (or B anywhere): TRACK SETTINGS.
    if (a == Action::Cancel && !g.pickFolder && shelves) { silence(); g.pickFolder = true; revision++; return; }
    if (a == Action::Cancel || a == Action::TrackSettings) { silence(); page = Page::GranolaSettings; return; }
    if (!shelves) return;
    g.shelf = std::clamp(g.shelf, 0, shelves - 1);
    if (g.pickFolder) {
      // The folders: LEFT / RIGHT the group (MUSIC, VOICES ...), UP / DOWN its folders, ENTER opens one.
      const auto groups = granolaShelfGroups(g.shelves);
      int gi = 0;while (gi + 1 < int(groups.size()) && groups[size_t(gi + 1)].second <= g.shelf) ++gi;
      const int first = groups[size_t(gi)].second, end = gi + 1 < int(groups.size()) ? groups[size_t(gi + 1)].second : shelves;
      if (a == Action::Left || a == Action::Right) {
        const int n = int(groups.size());gi = (gi + (a == Action::Right ? 1 : n - 1)) % n;
        g.shelf = groups[size_t(gi)].second; revision++; return;
      }
      if (a == Action::Up || a == Action::Down) { g.shelf = std::clamp(g.shelf + (a == Action::Down ? 1 : -1) * (shift ? 5 : 1), first, end - 1); revision++; return; }
      if (a == Action::Enter && !g.shelves[size_t(g.shelf)].entries.empty()) { g.pickFolder = false; g.entry = 0; audition(); return; }
      return;
    }
    if (a == Action::Left || a == Action::Right) {   // the folder before or after
      g.shelf = (g.shelf + (a == Action::Right ? 1 : shelves - 1)) % shelves; g.entry = 0; audition(); return;
    }
    const int n = int(g.shelves[size_t(g.shelf)].entries.size());
    if (!n) return;
    if (a == Action::Up || a == Action::Down) { g.entry = std::clamp(g.entry + (a == Action::Down ? 1 : -1) * (shift ? 5 : 1), 0, n - 1); audition(); return; }
    if (a == Action::Play) { audition(); return; }
    if (a == Action::Enter) {
      g.loadPath = g.shelves[size_t(g.shelf)].entries[size_t(g.entry)].path; g.loadTrack = g.selected + (g.pickSecond && t.humus ? GranolaTracks : 0); ++g.load;
      page = Page::GranolaTrack;
      return;
    }
    return;
  }
  // ---- the LFO page (A)
  auto rollLfos = [&] {
    uint32_t seed = project.seed ^ uint32_t(g.revision * 0x85ebca6bu) ^ uint32_t(g.selected * 104729);
    if (entropy) seed ^= randomNext(entropy);
    if (!seed) seed = 1;
    granolaRandomizeLfos(t, seed);
    changed();
  };
  if (a == Action::LockFxLfos) {   // A held, here or on the track page: the LFOs off, or on again as they were
    if (!t.hasLfos()) { plain("NO LFOS", 900); return; }
    t.lfoOff = !t.lfoOff; changed(); g.lfoEdit = false;
    plain(t.lfoOff ? "LFOS OFF" : "LFOS ON", 900);
    return;
  }
  if (a == Action::ColumnSettings) {
    if (page == Page::GranolaLfo) toTrack();
    else { toTrack(); page = Page::GranolaLfo; g.lfoEdit = false; if (g.lfoRow < -1) g.lfoRow = 0; }
    revision++;
    return;
  }
  if (page == Page::GranolaLfo) {
    const bool matrix = g.lfoTab == 1;
    const int rows = matrix ? GranolaDests : GranolaLfos * 3;
    if (a == Action::Cancel || a == Action::TrackSettings) { if (g.lfoEdit && a == Action::Cancel) { g.lfoEdit = false; revision++; return; } toTrack(); return; }
    if (a == Action::PrevTrack || a == Action::NextTrack) { g.lfoTab = 1 - g.lfoTab; g.lfoRow = std::min(g.lfoRow, (g.lfoTab ? GranolaDests : GranolaLfos * 3) - 1); g.lfoEdit = false; revision++; return; }
    if (a == Action::RandomizeColumn) {   // X held: this tab alone (the die, row -1, still draws both)
      uint32_t seed = project.seed ^ uint32_t(g.revision * 0x27d4eb2fu) ^ uint32_t(g.selected * 7919 + g.lfoTab * 31);
      if (entropy) seed ^= randomNext(entropy);
      if (!seed) seed = 1;
      if (matrix) granolaRandomizeMatrix(t, seed); else granolaRandomizeLfoShapes(t, seed);
      changed(); plain(matrix ? "NEW MATRIX" : "NEW LFOS", 900);
      return;
    }
    if (a == Action::Up || a == Action::Down) {   // row -1 is the die
      g.lfoEdit = false;
      g.lfoRow = (g.lfoRow + 1 + (a == Action::Down ? 1 : rows)) % (rows + 1) - 1;
      revision++; return;
    }
    if (a == Action::Enter) {
      if (g.lfoRow < 0) { rollLfos(); return; }
      if (matrix) { g.lfoEdit = !g.lfoEdit; revision++; }
      return;
    }
    if (a != Action::Left && a != Action::Right) return;
    const int d = a == Action::Right ? 1 : -1;
    if (g.lfoRow < 0) return;
    if (matrix) {
      if (!g.lfoEdit) { g.lfoColumn = (g.lfoColumn + d + GranolaLfos) % GranolaLfos; revision++; return; }
      auto &cell = t.mod[size_t(g.lfoRow)][size_t(g.lfoColumn)];
      cell = int8_t(std::clamp(int(cell) + d * (shift ? 25 : 5), -100, 100));
      granolaStickYield(t);   // (a route set by hand takes the destination from the right stick)
      changed(); return;
    }
    auto &l = t.lfo[size_t(g.lfoRow / 3)];
    switch (g.lfoRow % 3) {
    case 0: l.shape = uint8_t((l.shape + d + GranolaLfoShapes) % GranolaLfoShapes); break;
    case 1: l.rate = std::clamp(l.rate * std::pow(shift ? 1.8f : 1.06f, float(d)), GranolaRateMin, GranolaRateMax); break;
    case 2: l.phase = std::round((l.phase + d * (shift ? .25f : .05f)) * 20) / 20; l.phase -= std::floor(l.phase); break;
    }
    granolaStickYield(t);
    changed(); return;
  }
  // ---- FUNC (the rear button) + X held, on any track: a variation of what it plays, inside its recipe
  if (a == Action::RandomizeColumn && shift2 && !shift && (page == Page::GranolaTrack || page == Page::GranolaSettings)) {
    granolaVary(t, fresh(0x7feb352du), granolaAtomTempo(g));
    changed();
    say(t.thrifty || t.luna || t.knossos || t.humus || t.lyra || t.audrey || t.garden || t.circuits || t.testy || t.chown || t.atom || t.holos || t.weasel || t.lilliput || t.synth ? t.name : t.mangling() ? "MANGLE" : "CLOUD", "VARIATION");
    return;
  }
  // ---- SHIFT + X held on a CORPUS track: another creature (its locked parts kept) and a new line; the one heard plays until it is there
  if (a == Action::RandomizeColumn && shift && t.corpus() && (page == Page::GranolaTrack || page == Page::GranolaSettings)) {
    granolaDrawCorpus(t, -1, fresh(2654435761u));
    granolaDrawSynthLine(t.syn, fresh(40503u));
    resynth();
    say("CORPUS", t.name);
    return;
  }
  // ---- SHIFT + X held, anywhere on a SYNTH track: a new sound (any recipe) and a new line
  if (a == Action::RandomizeColumn && shift && t.synth && (page == Page::GranolaTrack || page == Page::GranolaSettings)) {
    granolaDrawSynthSound(t.syn, -1, fresh(2654435761u));
    granolaDrawSynthLine(t.syn, fresh(40503u));
    resynth();
    if (t.metalbox() || t.vault()) say(t.vault() ? granolaEngineName(granolaEngineOf(t.syn)) : granolaSourceName(granolaSourceOf(t)), t.name); else plain("NEW SYNTH", 900);
    return;
  }
  // ---- SHIFT + X held on a LILLIPUT track: a whole new patch, from any recipe
  if (a == Action::RandomizeColumn && shift && t.lilliput && (page == Page::GranolaTrack || page == Page::GranolaSettings)) {
    granolaLilDraw(t, fresh(0x2545f491u), -1);
    changed();
    say("LILLIPUT", t.name);
    return;
  }
  // ---- SHIFT + X held on a WEASEL track: a whole new patch, from any recipe
  if (a == Action::RandomizeColumn && shift && t.weasel && (page == Page::GranolaTrack || page == Page::GranolaSettings)) {
    granolaWslDraw(t, fresh(0x3c6ef372u), -1);
    changed();
    say("WEASEL", t.name);
    return;
  }
  // ---- SHIFT + X held on a HUMUS track: a whole new patch, from any recipe (its loops and inputs kept)
  if (a == Action::RandomizeColumn && shift && t.humus && (page == Page::GranolaTrack || page == Page::GranolaSettings)) {
    granolaHumusDraw(t, -1, fresh(0x2d1b5a73u));
    changed();
    say("HUMUS", t.name);
    return;
  }
  // ---- SHIFT + X held on a THRIFTY track: a whole new kit, from any recipe
  if (a == Action::RandomizeColumn && shift && t.thrifty && (page == Page::GranolaTrack || page == Page::GranolaSettings)) {
    granolaThriftyDraw(t, -1, fresh(0x54485249u));
    changed();
    say("THRIFTY", t.name);
    return;
  }
  // ---- SHIFT + X held on a LUNA track: a whole new patch, from any recipe
  if (a == Action::RandomizeColumn && shift && t.luna && (page == Page::GranolaTrack || page == Page::GranolaSettings)) {
    granolaLunaDraw(t, -1, fresh(0x4c756e61u));
    changed();
    say("LUNA", t.name);
    return;
  }
  // ---- SHIFT + X held on a KNOSSOS track: a whole new patch, from any recipe
  if (a == Action::RandomizeColumn && shift && t.knossos && (page == Page::GranolaTrack || page == Page::GranolaSettings)) {
    granolaKnossosDraw(t, -1, fresh(0x7a1c93e5u));
    changed();
    say("KNOSSOS", t.name);
    return;
  }
  // ---- SHIFT + X held on a LYRA track: a whole new patch, from any recipe
  if (a == Action::RandomizeColumn && shift && t.lyra && (page == Page::GranolaTrack || page == Page::GranolaSettings)) {
    granolaLyraDraw(t, -1, fresh(0x1b873593u));
    changed();
    say("LYRA", t.name);
    return;
  }
  // ---- SHIFT + X held on an AUDREY track: a whole new drone, from any recipe
  if (a == Action::RandomizeColumn && shift && t.audrey && (page == Page::GranolaTrack || page == Page::GranolaSettings)) {
    granolaAudreyDraw(t, -1, fresh(0x41d3e7a9u));
    changed();
    say("AUDREY", t.name);
    return;
  }
  // ---- SHIFT + X held on a GARDEN track: a whole new garden, from any recipe
  if (a == Action::RandomizeColumn && shift && t.garden && (page == Page::GranolaTrack || page == Page::GranolaSettings)) {
    granolaGardenDraw(t, -1, fresh(0x6c8e9cf5u));
    changed();
    say("GARDEN", t.name);
    return;
  }
  // ---- SHIFT + X held on a CIRCUITS track: a whole new touch, from any recipe that suits its inputs
  if (a == Action::RandomizeColumn && shift && t.circuits && (page == Page::GranolaTrack || page == Page::GranolaSettings)) {
    granolaCircuitsDraw(t, -1, fresh(0x3ad8025fu));
    changed();
    say("CIRCUITS", t.name);
    return;
  }
  // ---- SHIFT + X held on a TESTY track: a whole new patch, from any recipe that suits its inputs (a little moved)
  if (a == Action::RandomizeColumn && shift && t.testy && (page == Page::GranolaTrack || page == Page::GranolaSettings)) {
    granolaTestyDraw(t, -1, fresh(0x1b873593u), g.root, g.scale);
    changed();
    say("TESTY", t.name);
    return;
  }
  // ---- SHIFT + X held on a CHOWN track: a whole new patch, from any recipe (a little moved)
  if (a == Action::RandomizeColumn && shift && t.chown && (page == Page::GranolaTrack || page == Page::GranolaSettings)) {
    granolaChownDraw(t, -1, fresh(0x5f356495u));
    changed();
    say("CHOWN", t.name);
    return;
  }
  // ---- SHIFT + X held on an ATOMSMASH track: a whole new patch, from any recipe (a little moved)
  if (a == Action::RandomizeColumn && shift && t.atom && (page == Page::GranolaTrack || page == Page::GranolaSettings)) {
    granolaAtomDraw(t, -1, fresh(0x1656667bu));
    changed();
    say("ATOMSMASH", t.name);
    return;
  }
  // ---- SHIFT + X held on a HOLOS track: a whole new synthesizer, from any recipe
  if (a == Action::RandomizeColumn && shift && t.holos && (page == Page::GranolaTrack || page == Page::GranolaSettings)) {
    granolaHolDraw(t, fresh(0x6b43a9b5u), -1);
    changed();
    say("HOLOS", t.name);
    return;
  }
  // ---- TRACK SETTINGS (B)
  if (a == Action::TrackSettings) {
    if (page == Page::GranolaSettings) toTrack(); else { page = Page::GranolaSettings; }
    return;
  }
  if (page == Page::GranolaSettings) {
    if (a == Action::Cancel) { toTrack(); return; }
    std::array<int, GranolaSettings> rows{};const int count = granolaSettingRows(t, granolaSettingTab(g.setting), rows);
    if (a == Action::Up || a == Action::Down) {   // the tab's rows for this track (a SYNTH track has no MODE; MANGLER its ranges)
      int at = int(std::find(rows.begin(), rows.begin() + count, g.setting) - rows.begin());
      if (at >= count) at = 0;
      g.setting = rows[size_t((at + (a == Action::Down ? 1 : count - 1)) % count)];
      return;
    }
    if (std::find(rows.begin(), rows.begin() + count, g.setting) == rows.begin() + count) return;   // a row this track does not show
    if (g.setting == GsMode && t.synth) {   // a SYNTH track: GRAINS, BALLSY, FUGITIVE or BRICKLAYER (a box or a fugue never drawn is drawn now; a sequence starts empty, to be laid)
      if (a == Action::Enter) { toTrack(); return; }   // (chosen already: ENTER returns to the track, as BACK does)
      if (a != Action::Left && a != Action::Right) return;
      const int now = t.bricks ? 3 : t.fugitive ? 2 : t.ballsy ? 1 : 0, to = (now + (a == Action::Left ? 3 : 1)) % 4;
      t.ballsy = to == 1; t.fugitive = to == 2; t.bricks = to == 3;
      if (t.bricks && !t.brickSeed) t.brickSeed = fresh(0x4cf5ad43u) | 1u;
      if (t.ballsy && !t.ballsySeed) { uint32_t seed = fresh(0x165667b1u); granolaRandomizeBallsy(t, seed); }
      if (t.fugitive && !t.fugitiveSeed) { uint32_t seed = fresh(0x1b873593u); granolaRandomizeFugitive(t, seed); }
      g.param = granolaCellParam(granolaCellOf(g.param), t.play());
      changed();
      say("MODE", t.bricks ? "BRICKLAYER" : t.fugitive ? "FUGITIVE" : t.ballsy ? "BALLSY" : "GRAINS");
      return;
    }
    if (g.setting == GsMode) {   // GRAINS or MANGLER (a mangle never drawn is drawn now)
      if (a == Action::Enter) { toTrack(); return; }   // (chosen already: ENTER returns to the track, as BACK does)
      if (a != Action::Left && a != Action::Right) return;
      t.mangler = !t.mangler;
      if (t.mangler && !t.mangleSeed) { uint32_t seed = fresh(0x27d4eb2fu); granolaRandomizeMangler(t, seed); g.heads[size_t(g.selected)]++; }
      g.param = granolaCellParam(granolaCellOf(g.param), t.play());
      changed();
      say("MODE", t.mangler ? "MANGLER" : "GRAINS");
      return;
    }
    if (g.setting == GsOut) {   // OUT: the channels the track plays on (those the outputs play)
      if (a == Action::Enter) { toTrack(); return; }
      if (a != Action::Left && a != Action::Right) return;
      t.out = uint8_t(trackOutStep(t.out, a == Action::Right ? 1 : -1, speakerMap.present));
      changed();
      say("OUT", trackOutName(t.out));
      return;
    }
    if (g.setting == GsEngine) {   // the SYNTH's ENGINE: HYBRID .. OBRADOR (a recipe of it drawn from the same seed) or one of VAULT's machines (as it was left)
      if (a == Action::Enter) { toTrack(); return; }   // (chosen already: ENTER returns to the track, as BACK does)
      if (a != Action::Left && a != Action::Right) return;
      granolaTakeEngine(t, (granolaEngineOf(t.syn) + (a == Action::Left ? granolaEngines() - 1 : 1)) % granolaEngines(), fresh(2654435761u));
      resynth();
      say(granolaEngineName(granolaEngineOf(t.syn)), granolaSynthRecipeName(t.syn));
      return;
    }
    if (g.setting == GsSource) {   // SAMPLE, SYNTH, LILLIPUT, WEASEL, HOLOS, ATOMSMASH, CHOWN, TESTY, CIRCUITS, GARDEN, AUDREY, LYRA, HUMUS, KNOSSOS, METALBOX, CORPUS, LUNA or THRIFTY (one never drawn is drawn now)
      if (a == Action::Enter) { toTrack(); return; }   // (chosen already: ENTER returns to the track, as BACK does)
      if (a != Action::Left && a != Action::Right) return;
      const int to = (granolaSourceOf(t) + (a == Action::Left ? GranolaSources - 1 : 1)) % GranolaSources;
      t.synth = to == 1 || to == 14 || to == 15;
      t.lilliput = to == 2;
      t.weasel = to == 3;
      t.holos = to == 4;
      t.atom = to == 5;
      t.chown = to == 6;
      t.testy = to == 7;
      t.circuits = to == 8;
      t.garden = to == 9;
      t.audrey = to == 10;
      t.lyra = to == 11;
      t.humus = to == 12;
      t.knossos = to == 13;
      t.luna = to == 16;
      t.thrifty = to == 17;
      if (t.thrifty) {
        if (!t.thrSeed) granolaThriftyDraw(t, DrumKick, fresh(0x54485249u));   // (the first: a whole kit)
        else t.name = granolaThriftyName(t);
        t.steps.clear(); t.stepTicks = 0;
        changed();
      } else if (t.luna) {
        if (!t.lunSeed || !t.lun) granolaLunaDraw(t, -1, fresh(0x4c756e61u));
        else t.name = granolaLunaName(t);
        t.steps.clear(); t.stepTicks = 0;
        changed();
      } else if (t.knossos) {
        if (!t.knoSeed) granolaKnossosDraw(t, -1, fresh(0x7a1c93e5u));
        else t.name = granolaKnossosName(t);
        t.steps.clear(); t.stepTicks = 0;
        changed();
      } else if (t.humus) {
        if (!t.humSeed) granolaHumusDraw(t, -1, fresh(0x2d1b5a73u));
        else t.name = granolaHumusName(t);
        t.steps.clear(); t.stepTicks = 0;
        changed();
      } else if (t.lyra) {
        if (!t.lyrSeed) granolaLyraDraw(t, -1, fresh(0x1b873593u));
        else t.name = granolaLyraName(t);
        t.steps.clear(); t.stepTicks = 0;
        changed();
      } else if (t.audrey) {
        if (!t.audSeed) granolaAudreyDraw(t, -1, fresh(0x41d3e7a9u));
        else t.name = granolaAudreyName(t);
        t.steps.clear(); t.stepTicks = 0;
        changed();
      } else if (t.garden) {
        if (!t.gdnSeed) granolaGardenDraw(t, -1, fresh(0x6c8e9cf5u));
        else t.name = granolaGardenName(t);
        t.steps.clear(); t.stepTicks = 0;
        changed();
      } else if (t.circuits) {
        if (!t.crcSeed) granolaCircuitsDraw(t, -1, fresh(0x3ad8025fu));
        else t.name = granolaCircuitsName(t);
        t.steps.clear(); t.stepTicks = 0;
        changed();
      } else if (t.testy) {
        if (!t.tstSeed) granolaTestyDraw(t, -1, fresh(0x1b873593u), g.root, g.scale);
        else t.name = granolaTestyName(t);
        t.steps.clear(); t.stepTicks = 0;
        changed();
      } else if (t.chown) {
        if (!t.chwSeed) granolaChownDraw(t, -1, fresh(0x5f356495u));
        else t.name = granolaChownName(t);
        t.steps.clear(); t.stepTicks = 0;
        changed();
      } else if (t.atom) {
        if (!t.atmSeed) granolaAtomDraw(t, -1, fresh(0x1656667bu));
        else t.name = granolaAtomName(t);
        t.steps.clear(); t.stepTicks = 0;
        changed();
      } else if (t.holos) {
        if (!t.holSeed) granolaHolDraw(t, fresh(0x6b43a9b5u), -1);
        else t.name = holosRecipeName(t.hol.recipe);
        t.steps.clear(); t.stepTicks = 0;
        changed();
      } else if (t.weasel) {
        if (!t.wslSeed) granolaWslDraw(t, fresh(0x3c6ef372u), -1);
        else t.name = wsl_family_name(t.wsl.family);
        t.steps.clear(); t.stepTicks = 0;
        changed();
      } else if (t.lilliput) {
        if (!t.lilSeed) { granolaLilDraw(t, fresh(0x2545f491u), -1); t.width = .5f; }
        else t.name = lil_family_name(t.lil.family);
        t.steps.clear(); t.stepTicks = 0;
        changed();
      } else if (t.synth) {
        if (to == 1 ? granolaToSynth(t) : granolaTakeSynth(t, to == 15 ? GranolaCorpusKind : 1)) { granolaDrawSynthSound(t.syn, -1, fresh(2654435761u)); granolaDrawSynthLine(t.syn, fresh(40503u)); }
        resynth();
      } else {
        t.name.clear();
        if (!t.path.empty()) { auto n = t.path.substr(t.path.find_last_of('/') + 1); n = n.substr(0, n.find_last_of('.')); for (auto &ch : n) ch = char(std::toupper((unsigned char)ch)); t.name = n; }
        t.steps.clear(); t.stepTicks = 0;
        changed();
      }
      say("SOURCE", granolaSourceName(granolaSourceOf(t)));
      return;
    }
    if ((g.setting == GsInputA || g.setting == GsInputB) && t.humus) {   // HUMUS's inputs: OFF (INPUT 2: AS INPUT 1) or another track
      const bool b = g.setting == GsInputB;
      uint8_t &in = b ? t.humB : t.humA;
      if (a == Action::Enter) { toTrack(); return; }
      if (a != Action::Left && a != Action::Right) return;
      in = uint8_t(granolaHumusInputStep(*this, g.selected, in, a == Action::Left ? -1 : 1));
      changed();
      say(b ? "INPUT 2" : "INPUT 1", granolaHumusInputName(*this, in, b)); noticeMs = 1600;
      return;
    }
    if ((g.setting == GsTape || g.setting == GsTape2) && t.humus) {   // a looper's SAMPLE: RIGHT or ENTER the picker, LEFT none
      const bool second = g.setting == GsTape2;
      std::string &path = second ? t.path2 : t.path;
      if (a == Action::Left) {
        if (path.empty()) return;
        path.clear();
        if (!second) { ++g.reload[size_t(g.selected)]; t.peaks.clear(); t.seconds = 0; }
        changed();
        say(second ? "SAMPLE 2" : "SAMPLE 1", "NONE");
        return;
      }
      if (a != Action::Enter && a != Action::Right) return;
      page = Page::GranolaPicker; ++g.browse; g.pickSecond = second;
      g.pickFolder = true;
      for (int sh = 0; sh < int(g.shelves.size()); ++sh)
        for (int e = 0; e < int(g.shelves[size_t(sh)].entries.size()); ++e)
          if (!path.empty() && g.shelves[size_t(sh)].entries[size_t(e)].path == path) { g.shelf = sh; g.entry = e; g.pickFolder = false; }
      g.auditionPath.clear(); ++g.audition;
      return;
    }
    if (g.setting == GsSample && t.humus) {   // RECIPE: LEFT / RIGHT one of the next / previous family, ENTER another of this one
      const int f = humusFamilyOf(t.hum);
      if (a == Action::Left || a == Action::Right) granolaHumusDraw(t, humusFamilyNext(f < 0 ? (a == Action::Right ? -1 : 0) : f, a == Action::Right ? 1 : -1), fresh(0x63d83595u));
      else if (a == Action::Enter) granolaHumusDraw(t, f, fresh(0x63d83595u));
      else return;
      changed();
      say("RECIPE", t.name);
      return;
    }
    if (g.setting == GsInputA && t.lyra) {   // LYRA's INPUT: likewise
      if (a == Action::Enter && t.lyrIn == TinSample) { g.setting = GsTape; granolaAction(a); g.setting = GsInputA; return; }
      if (a != Action::Left && a != Action::Right && a != Action::Enter) return;
      t.lyrIn = uint8_t(granolaTestyInputStep(*this, g.selected, t.lyrIn, a == Action::Left ? -1 : 1));
      changed();
      say("INPUT", granolaTestyInputName(*this, t.lyrIn, false)); noticeMs = 1600;
      return;
    }
    if (g.setting == GsInputA && t.audrey) {   // AUDREY's INPUT: likewise
      if (a == Action::Enter && t.audIn == TinSample) { g.setting = GsTape; granolaAction(a); g.setting = GsInputA; return; }
      if (a != Action::Left && a != Action::Right && a != Action::Enter) return;
      t.audIn = uint8_t(granolaTestyInputStep(*this, g.selected, t.audIn, a == Action::Left ? -1 : 1));
      changed();
      say("INPUT", granolaTestyInputName(*this, t.audIn, false)); noticeMs = 1600;
      return;
    }
    if (g.setting == GsInputA && t.garden) {   // GARDEN's INPUT: LEFT / RIGHT another; ENTER on SAMPLE the picker
      if (a == Action::Enter && t.gdnIn == TinSample) { g.setting = GsTape; granolaAction(a); g.setting = GsInputA; return; }
      if (a != Action::Left && a != Action::Right && a != Action::Enter) return;
      t.gdnIn = uint8_t(granolaTestyInputStep(*this, g.selected, t.gdnIn, a == Action::Left ? -1 : 1));
      changed();
      say("INPUT", granolaTestyInputName(*this, t.gdnIn, false)); noticeMs = 1600;
      return;
    }
    if ((g.setting == GsInputA || g.setting == GsInputB) && t.circuits) {   // CIRCUITS's inputs: likewise (INPUT B OFF: AS A)
      const bool b = g.setting == GsInputB;
      uint8_t &in = b ? t.crcB : t.crcA;
      if (a == Action::Enter && in == TinSample) { g.setting = GsTape; granolaAction(a); g.setting = b ? GsInputB : GsInputA; return; }
      if (a != Action::Left && a != Action::Right && a != Action::Enter) return;
      const bool was = granolaCircuitsFed(t);
      in = uint8_t(granolaTestyInputStep(*this, g.selected, in, a == Action::Left ? -1 : 1));
      // A touch that does not let what is fed be heard, now fed (or one that needs it, now without): another that suits.
      const bool now = granolaCircuitsFed(t);
      if (now != was && t.crc.recipe >= 0 && !(now ? circuitsLets(t.crc.recipe) : circuitsAlone(t.crc.recipe))) granolaCircuitsDraw(t, -1, fresh(0x3ad8025fu));
      changed();
      say(b ? "INPUT B" : "INPUT A", granolaCircuitsInputName(*this, in, b)); noticeMs = 1600;
      return;
    }
    if (g.setting == GsInputA || g.setting == GsInputB) {   // TESTY's inputs: LEFT / RIGHT another; ENTER on SAMPLE the picker
      const bool b = g.setting == GsInputB;
      uint8_t &in = b ? t.tstB : t.tstA;
      if (a == Action::Enter && in == TinSample) { g.setting = GsTape; granolaAction(a); g.setting = b ? GsInputB : GsInputA; return; }
      if (a != Action::Left && a != Action::Right && a != Action::Enter) return;
      const int was = granolaTestyInputs(t);
      in = uint8_t(granolaTestyInputStep(*this, g.selected, in, a == Action::Left ? -1 : 1));
      // A patch that only plays by itself, now fed, would not let the input through (and one that needs an input, unfed,
      // is silent): another that suits it. One that suits stays.
      const int now = granolaTestyInputs(t);
      if (bool(now) != bool(was) && (now ? t.tst.choice(TvArgument) == TaB : t.tst.recipe >= 0 && !testyAlone(t.tst.recipe))) granolaTestyDraw(t, -1, fresh(0x1b873593u), g.root, g.scale);
      changed();
      say(b ? "INPUT B" : "INPUT A", granolaTestyInputName(*this, in, b)); noticeMs = 1600;
      return;
    }
    if (g.setting == GsSample && t.thrifty) {   // RECIPE: LEFT / RIGHT one of the next / previous family, ENTER another of this one
      if (a != Action::Left && a != Action::Right && a != Action::Enter) return;
      granolaThriftyStep(t, a == Action::Right ? 1 : a == Action::Left ? -1 : 0, fresh(0x3b9aca07u));
      changed();
      say("RECIPE", t.name);
      return;
    }
    if (g.setting == GsSample && t.luna) {   // RECIPE: LEFT / RIGHT one of the next / previous family, ENTER another of this one
      if (a != Action::Left && a != Action::Right && a != Action::Enter) return;
      granolaLunaStep(t, a == Action::Right ? 1 : a == Action::Left ? -1 : 0, fresh(0x3b9aca07u));
      changed();
      say("RECIPE", t.name);
      return;
    }
    if (g.setting == GsSample && t.knossos) {   // RECIPE: LEFT / RIGHT one of the next / previous family, ENTER another of this one
      const int f = knossosFamilyOf(t.kno);
      if (a == Action::Left || a == Action::Right) granolaKnossosDraw(t, knossosFamilyNext(f < 0 ? (a == Action::Right ? -1 : 0) : f, a == Action::Right ? 1 : -1), fresh(0x3b9aca07u));
      else if (a == Action::Enter) granolaKnossosDraw(t, f, fresh(0x3b9aca07u));
      else return;
      changed();
      say("RECIPE", t.name);
      return;
    }
    if (g.setting == GsSample && t.lyra) {   // RECIPE: LEFT / RIGHT one of the next / previous family, ENTER another of this one
      const int f = lyraFamilyOf(t.lyr);
      if (a == Action::Left || a == Action::Right) granolaLyraDraw(t, lyraFamilyNext(f < 0 ? (a == Action::Right ? -1 : 0) : f, a == Action::Right ? 1 : -1), fresh(0x27d4eb2fu));
      else if (a == Action::Enter) granolaLyraDraw(t, f, fresh(0x27d4eb2fu));
      else return;
      changed();
      say("RECIPE", t.name);
      return;
    }
    if (g.setting == GsSample && t.audrey) {   // RECIPE: LEFT / RIGHT one of the next / previous family, ENTER another of this one
      const int f = audreyFamilyOf(t.aud);
      if (a == Action::Left || a == Action::Right) granolaAudreyDraw(t, audreyFamilyNext(f < 0 ? (a == Action::Right ? -1 : 0) : f, a == Action::Right ? 1 : -1), fresh(0x5bd1e995u));
      else if (a == Action::Enter) granolaAudreyDraw(t, f, fresh(0x5bd1e995u));
      else return;
      changed();
      say("RECIPE", t.name);
      return;
    }
    if (g.setting == GsSample && t.garden) {   // RECIPE: LEFT / RIGHT one of the next / previous family, ENTER another of this one
      const int f = gardenFamilyOf(t.gdn);
      if (a == Action::Left || a == Action::Right) granolaGardenDraw(t, gardenFamilyNext(f < 0 ? (a == Action::Right ? -1 : 0) : f, a == Action::Right ? 1 : -1), fresh(0x7a3c9e1bu));
      else if (a == Action::Enter) granolaGardenDraw(t, f, fresh(0x7a3c9e1bu));
      else return;
      changed();
      say("RECIPE", t.name);
      return;
    }
    if (g.setting == GsSample && t.circuits) {   // RECIPE: LEFT / RIGHT a touch of the next / previous family that suits, ENTER another of this one
      const int f = circuitsFamilyOf(t.crc);
      if (a == Action::Left || a == Action::Right) granolaCircuitsDraw(t, circuitsFamilyNext(f < 0 ? (a == Action::Right ? -1 : 0) : f, a == Action::Right ? 1 : -1, granolaCircuitsFed(t)), fresh(0x7a3c9e1bu));
      else if (a == Action::Enter) granolaCircuitsDraw(t, f, fresh(0x7a3c9e1bu));
      else return;
      changed();
      say("RECIPE", t.name);
      return;
    }
    if (g.setting == GsSample && t.testy) {   // RECIPE: LEFT / RIGHT a patch of the next / previous family that suits, ENTER another of this one
      const int f = testyFamilyOf(t.tst), n = granolaTestyInputs(t);
      if (a == Action::Left || a == Action::Right) granolaTestyDraw(t, testyFamilyNext(f < 0 ? (a == Action::Right ? -1 : 0) : f, a == Action::Right ? 1 : -1, n), fresh(0x7a3c9e1bu), g.root, g.scale);
      else if (a == Action::Enter) granolaTestyDraw(t, f, fresh(0x7a3c9e1bu), g.root, g.scale);
      else return;
      changed();
      say("RECIPE", t.name);
      return;
    }
    if (g.setting == GsSample && t.chown) {   // RECIPE: LEFT / RIGHT a patch of the next / previous family, ENTER another of this one
      const int f = chownFamilyOf(t.chw), n = chownFamilies();
      if (a == Action::Left || a == Action::Right) granolaChownDraw(t, f < 0 ? (a == Action::Right ? 0 : n - 1) : (f + (a == Action::Right ? 1 : n - 1)) % n, fresh(0x7a3c9e1bu));
      else if (a == Action::Enter) granolaChownDraw(t, f, fresh(0x7a3c9e1bu));
      else return;
      changed();
      say("RECIPE", t.name);
      return;
    }
    if (g.setting == GsSample && t.atom) {   // RECIPE: LEFT / RIGHT a patch of the next / previous family, ENTER another of this one
      const int f = atomFamilyOf(t.atm), n = atomFamilies();
      if (a == Action::Left || a == Action::Right) granolaAtomDraw(t, f < 0 ? (a == Action::Right ? 0 : n - 1) : (f + (a == Action::Right ? 1 : n - 1)) % n, fresh(0x2c1b3c6du));
      else if (a == Action::Enter) granolaAtomDraw(t, f, fresh(0x2c1b3c6du));
      else return;
      changed();
      say("RECIPE", t.name);
      return;
    }
    if (g.setting == GsSample && t.holos) {   // RECIPE: LEFT / RIGHT a synthesizer of the next one, ENTER another of the same
      const int n = holosRecipes(), r = std::clamp(int(t.hol.recipe), 0, n - 1);
      if (a == Action::Left || a == Action::Right) granolaHolDraw(t, fresh(0x6b43a9b5u), (r + (a == Action::Right ? 1 : n - 1)) % n);
      else if (a == Action::Enter) granolaHolDraw(t, fresh(0x6b43a9b5u), r);
      else return;
      changed();
      say("RECIPE", t.name);
      return;
    }
    if (g.setting == GsSample && t.weasel) {   // RECIPE: LEFT / RIGHT a patch of the next one, ENTER another of the same
      const int n = wsl_families(), fam = std::clamp(int(t.wsl.family), 0, n - 1);
      if (a == Action::Left || a == Action::Right) granolaWslDraw(t, fresh(0x3c6ef372u), (fam + (a == Action::Right ? 1 : n - 1)) % n);
      else if (a == Action::Enter) granolaWslDraw(t, fresh(0x3c6ef372u), fam);
      else return;
      changed();
      say("RECIPE", t.name);
      return;
    }
    if (g.setting == GsSample && t.lilliput) {   // RECIPE: LEFT / RIGHT a patch of the next one, ENTER another of the same
      const int n = lil_families(), fam = std::clamp(int(t.lil.family), 0, n - 1);
      if (a == Action::Left || a == Action::Right) granolaLilDraw(t, fresh(0x2545f491u), (fam + (a == Action::Right ? 1 : n - 1)) % n);
      else if (a == Action::Enter) granolaLilDraw(t, fresh(0x2545f491u), fam);
      else return;
      changed();
      say("RECIPE", t.name);
      return;
    }
    if (g.setting == GsFamily && t.vault()) {   // one of VAULT's machines: LEFT / RIGHT another family, ENTER another recipe of it
      if (a != Action::Left && a != Action::Right && a != Action::Enter) return;
      granolaStepVaultFamily(t.syn, a == Action::Right ? 1 : a == Action::Left ? -1 : 0, fresh(0x5bd1e995u));
      resynth();
      say(granolaVaultFamily(t.syn), t.name);
      return;
    }
    if (g.setting == GsSample && t.corpus()) {   // RECIPE: LEFT / RIGHT another, ENTER another creature of this one
      if (a != Action::Left && a != Action::Right && a != Action::Enter) return;
      const int kind = granolaSynthStyle(t.syn), n = corpusRecipes();
      granolaDrawCorpus(t, (t.syn.recipe + (a == Action::Right ? 1 : a == Action::Left ? n - 1 : 0)) % n, fresh(2654435761u));
      if (granolaSynthStyle(t.syn) != kind) granolaDrawSynthLine(t.syn, t.syn.lineSeed);
      resynth();
      say(corpusMethodName(t.syn.recipe), t.name);
      return;
    }
    if (g.setting == GsCreature) {   // the brood CURATION offers: LEFT / RIGHT the next, ENTER another brood
      auto &w = t.syn.wish;
      if (a == Action::Left || a == Action::Right) w.pick = uint8_t((w.pick + (a == Action::Right ? 1 : CorpusBrood - 1)) % CorpusBrood);
      else if (a == Action::Enter) granolaDrawCorpus(t, t.syn.recipe, fresh(2654435761u));
      else return;
      resynth();
      say("CREATURE", std::to_string(w.pick + 1) + " / " + std::to_string(CorpusBrood));
      return;
    }
    if (g.setting == GsCurate) {   // CURATION: how the next creatures are made (the one there stays)
      if (a == Action::Enter) { toTrack(); return; }
      if (a != Action::Left && a != Action::Right) return;
      t.syn.curate = !t.syn.curate;
      changed();
      say("CURATION", t.syn.curate ? "ON" : "OFF");
      return;
    }
    if (g.setting >= GsPartA && g.setting <= GsPartC) {   // a part: LEFT / RIGHT its lock, ENTER this part alone from another sample
      const int role = g.setting - GsPartA;
      if (a == Action::Left || a == Action::Right) {
        t.syn.partLocks ^= uint8_t(1 << role);
        changed();
        say(corpusRoleName(t.heard ? t.heardRecipe : t.syn.recipe, role), t.syn.partLocks >> role & 1 ? "LOCKED" : "FREE");
      } else if (a == Action::Enter) {
        granolaBreedCorpus(t, fresh(0x7feb352du), role);
        resynth();
        say(corpusRoleName(t.syn.recipe, role), "NEW");
      }
      return;
    }
    if (g.setting == GsSample && t.synth) {   // the recipe: LEFT / RIGHT another, ENTER the same one drawn again
      if (a == Action::Left || a == Action::Right) granolaStepSynthRecipe(t.syn, a == Action::Right ? 1 : -1);
      else if (a == Action::Enter) { granolaDrawSynthSound(t.syn, t.syn.recipe, fresh(2654435761u)); granolaDrawSynthLine(t.syn, fresh(40503u)); }
      else return;
      resynth();
      say(t.metalbox() ? "RECIPE" : "SYNTH", granolaSynthRecipeName(t.syn));
      return;
    }
    if (g.setting == GsSample || g.setting == GsTape) {   // the picker (WEASEL's TAPE: the sample its REELS read)
      if (a == Action::Enter || a == Action::Right) {
        page = Page::GranolaPicker; ++g.browse; g.pickSecond = false;
        // Start in the folder of the track's own sample, on it, when it has one; else on the folders.
        g.pickFolder = true;
        for (int s = 0; s < int(g.shelves.size()); ++s)
          for (int e = 0; e < int(g.shelves[size_t(s)].entries.size()); ++e)
            if (g.shelves[size_t(s)].entries[size_t(e)].path == t.path) { g.shelf = s; g.entry = e; g.pickFolder = false; }
        g.auditionPath.clear(); ++g.audition;
      }
      return;
    }
    int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    if (!d) { if (a == Action::Enter) toTrack(); return; }   // (a value row: ENTER returns to the track)
    const int big = shift ? 10 : 1;
    auto percent = [](float v) { return std::to_string(int(std::lround(v * 100))) + "%"; };
    switch (g.setting) {
    case GsTune: t.tune = std::clamp(t.tune + d * (shift ? 12 : 1), -24, 24); say("TUNE", (t.tune > 0 ? "+" : "") + std::to_string(t.tune)); break;
    case GsFine: t.fine = std::clamp(t.fine + d * big, -50, 50); say("FINE", (t.fine > 0 ? "+" : "") + std::to_string(t.fine) + " CENTS"); break;
    case GsLevel: {   // the MIXER's fader
      auto &v = t.value[GLevel];v = std::clamp(std::round((v + d * .01f * big) * 100) / 100, 0.f, 1.f);
      say("LEVEL", granolaParamValue(GLevel, v)); break;
    }
    case GsPan: t.pan = std::clamp(std::round((t.pan + d * .02f * big) * 50) / 50, -1.f, 1.f);
      say("PAN", std::fabs(t.pan) < .01f ? "CENTRE" : (t.pan < 0 ? "LEFT " : "RIGHT ") + percent(std::fabs(t.pan))); break;
    case GsWidth: t.width = std::clamp(t.width + d * .01f * big, 0.f, 1.f); say("WIDTH", percent(t.width)); break;
    case GsRing: t.ring = std::clamp(t.ring + d * .01f * big, 0.f, 1.f); say("RING", percent(t.ring)); break;
    case GsFilter: t.filter = (t.filter + d + GranolaFilterModes) % GranolaFilterModes; say("FILTER", granolaFilterName(t.filter)); break;
    case GsCutoff: t.cutoff = std::clamp(t.cutoff + d * .01f * big, 0.f, 1.f); say("CUTOFF", granolaCutoffText(t.cutoff)); break;
    case GsResonance: t.resonance = std::clamp(t.resonance + d * .01f * big, 0.f, 1.f); say("RESONANCE", percent(t.resonance)); break;
    case GsDelay: t.delay = std::clamp(t.delay + d * .01f * big, 0.f, 1.f); say("DELAY SEND", percent(t.delay)); break;
    case GsReverb: t.reverb = std::clamp(t.reverb + d * .01f * big, 0.f, 1.f); say("REVERB SEND", percent(t.reverb)); break;
    case GsMinLoop: t.minLoop = std::clamp(t.minLoop + d * (shift ? 4 : 1), 0, GranolaMinLoopSteps - 1);
      say("MIN LOOP", std::to_string(int(std::lround(granolaMinLoopSeconds(t.minLoop) * 1000))) + " MS"); break;
    case GsFadeIn: t.fadeIn = std::clamp(t.fadeIn + d * (shift ? 4 : 1), 0, GranolaFadeSteps - 1); say("FADE IN", granolaFadeText(t.fadeIn)); break;
    case GsFadeOut: t.fadeOut = std::clamp(t.fadeOut + d * (shift ? 4 : 1), 0, GranolaFadeSteps - 1); say("FADE OUT", granolaFadeText(t.fadeOut)); break;
    }
    changed();
    return;
  }
  // ---- the TRACK page of a HOLOS track: the rack's rows and modules (SHIFT + the cross), the chosen module's knobs
  if (t.holos) {
    auto &row = g.holRow[size_t(g.selected)];auto &panel = g.holPanel[size_t(g.selected)];
    int list[16];int count = granolaHolosRowUnits(t.hol, row & 1, list);
    int at = int(std::find(list, list + count, int(panel)) - list);
    if (at >= count) { at = 0; panel = uint8_t(list[0]); }
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    if (shift && (a == Action::Up || a == Action::Down)) {   // the other row: the module nearest the same place along it
      const float along = count > 1 ? at / float(count - 1) : 0.f;
      row = uint8_t(1 - (row & 1));
      count = granolaHolosRowUnits(t.hol, row, list);
      panel = uint8_t(list[std::clamp(int(std::lround(along * (count - 1))), 0, count - 1)]);
      plain(panel < HolosUnits ? holosKindName(t.hol.unit[panel].kind, t.hol.unit[panel].sub) : holosUnitName(panel), 600);
      revision++;
      return;
    }
    if (shift && d) {
      panel = uint8_t(list[std::clamp(at + d, 0, count - 1)]);
      plain(panel < HolosUnits ? holosKindName(t.hol.unit[panel].kind, t.hol.unit[panel].sub) : holosUnitName(panel), 600);
      revision++;
      return;
    }
    if (panel >= HolosUnits) {   // MACROS and SCOPE: X held draws the macros anew; nothing to turn
      if (a == Action::RandomizeColumn && panel == HolosPanelMacros) { holosDrawMacros(t.hol, fresh(0x2f3a9c1du)); changed(); say("MACROS", "NEW"); }
      return;
    }
    const int unit = panel;
    auto &mod = t.hol.unit[size_t(unit)];
    if (a == Action::Enter && shift2) {   // FUNC + ENTER: another module of its kind in its place (its own locks go with it)
      granolaUnlockModule(t, unit);
      const GranolaTrackState before = t;
      granolaHolSwap(t, unit, fresh(0x1d872b41u));
      granolaKeepLocked(t, before);
      changed();
      say(holosUnitName(unit), holosKindName(t.hol.unit[size_t(unit)].kind, t.hol.unit[size_t(unit)].sub));
      return;
    }
    if (a == Action::RandomizeColumn) {   // X held: its values anew
      granolaHolDrawValues(t, unit, fresh(0x0b4e2f17u));
      changed();
      say(holosKindName(mod.kind, mod.sub), "NEW");
      return;
    }
    int knobs[16];const int kn = std::max(1, holosShown(mod, knobs));
    auto &cell = g.holCell[size_t(g.selected)][size_t(unit)];
    if (cell >= kn) cell = 0;
    if (a == Action::Up || a == Action::Down) { cell = uint8_t((cell + (a == Action::Down ? 1 : kn - 1)) % kn); revision++; return; }
    if (d) {
      const int p = knobs[cell];
      if (holosIsMod(mod.kind) && p == HolosTargetParam) {   // TARGET: the lead to the next knob of the rack
        int tl[160];const int tn = holosTargets(t.hol, unit, tl, 160);
        if (tn) { int i = int(std::find(tl, tl + tn, int(mod.v[HolosTargetParam])) - tl); i = i >= tn ? 0 : (i + d + tn) % tn; mod.v[HolosTargetParam] = int16_t(tl[i]); }
      } else {
        const int steps = holosParamSteps(mod, p);
        const HolosPatch was = t.hol;
        for (int r = 0; r < (shift && !steps ? 5 : 1); ++r) holosStep(mod, p, d);
        if (!holosSameStructure(was, t.hol)) ++t.holBuild;
      }
      changed();
      say(holosParamName(mod, p), granolaHolosValue(t.hol, unit, p));
      g.shown = GranolaHolosShown; g.shownSerial = noticeSerial;
    }
    return;
  }
  // ---- the TRACK page of a HUMUS track: the panels (SHIFT + LEFT / RIGHT), the panel's cells; ENTER the panel's
  // looper's LOOP footswitch, SHIFT + ENTER its STOP, SHIFT + FUNC + ENTER clears it (FUNC + ENTER: a lock); X held draws the panel anew
  if (t.humus) {
    auto &panel = g.humPanel[size_t(g.selected)];
    if (panel >= HumusPanels) panel = 0;
    int list[HumusMaxCells];const int count = humusPanelCells(panel, list);
    auto &cell = g.humCell[size_t(g.selected)][panel];
    if (cell >= count) cell = 0;
    const int c = list[cell];
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    if (a == Action::Enter) {   // the footswitches (never undone, never in a snapshot: what the loopers hold is played, not set)
      const int l = humusPanelLooper(panel);
      auto &feet = g.humFeet[size_t(g.selected)];
      const auto &lv = g.humView[size_t(g.selected)].looper[size_t(l)];
      std::string what;
      if (shift2) { ++feet.clear[size_t(l)]; what = "CLEAR"; }
      else if (shift) { ++feet.stop[size_t(l)]; what = "STOP"; }
      else {
        ++feet.loop[size_t(l)];
        const bool fed = l == 0 ? t.humA != TinOff : (t.humB != TinOff || t.humA != TinOff);
        const bool has = !(l == 0 ? t.path : t.path2).empty();
        what = lv.state == KsEmpty ? (has ? "PLAY SAMPLE" : fed || t.hum.choice(humusLooper(l, KlOther)) ? "RECORD" : "NO INPUT")
             : lv.state == KsRecording ? "PLAY" : lv.state == KsPlaying ? "OVERDUB" : "PLAY";
      }
      ++g.revision; revision++;
      say("LOOPER " + std::to_string(l + 1), what); noticeMs = 900;
      return;
    }
    if (a == Action::RandomizeColumn) {
      granolaHumusPart(t, panel, fresh(0x4f1bbcdcu));
      changed();
      say(humusPanelName(panel), "ANEW"); noticeMs = 1600;
      return;
    }
    if (shift && d) { panel = uint8_t(std::clamp(int(panel) + d, 0, HumusPanels - 1)); plain(humusPanelName(panel), 600); revision++; return; }
    if (shift && (a == Action::Up || a == Action::Down)) {   // OCTAVE, as on every track (both loopers' speed)
      const int to = std::clamp(t.octave + (a == Action::Up ? 1 : -1), -GranolaOctaves, GranolaOctaves);
      g.octaveMove = to == t.octave ? 0 : to - t.octave;
      if (to != t.octave) { t.octave = to; changed(); }
      say("OCTAVE", t.octave ? (t.octave > 0 ? "+" : "") + std::to_string(t.octave) : "0");
      g.shown = GranolaOctaveCell; g.shownSerial = noticeSerial;
      return;
    }
    if (a == Action::Up || a == Action::Down) { cell = uint8_t((cell + (a == Action::Down ? 1 : count - 1)) % count); revision++; return; }
    if (d) {
      humusStep(t.hum, c, d, shift);
      changed();
      say(humusValueName(t.hum, c), humusValueText(t.hum, c)); if (humusSteps(c)) noticeMs = 1600;
      g.shown = GranolaHumusShown; g.shownSerial = noticeSerial;
    }
    return;
  }
  // ---- KNOSSOS and AUDREY: the panel is the page, worked as UNIVERSE's rack is: SHIFT + the cross goes to the section that
  // way, UP / DOWN through its controls, LEFT / RIGHT turns the one chosen, four times as fast once held a while.
  auto turn = [&](int d) {
    const double now = std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
    g.turns = g.turned == d && now - g.turnedAt < .22 ? g.turns + 1 : 0;g.turned = d;g.turnedAt = now;
    return g.turns > 7 ? 4 : 1;
  };
  // ---- the TRACK page of a THRIFTY track, as its ROW page in DRUMATIC: SHIFT + LEFT / RIGHT the SUPPLY or a voice, UP / DOWN its
  // controls (SHIFT: a line of five), LEFT / RIGHT turns the one chosen; ENTER locks it; X held draws the part anew, its rhythm too
  if (t.thrifty) {
    auto &section = g.thrSection[size_t(g.selected)];
    if (section >= ThriftySections) section = 0;
    int list[ThriftyCells];const int count = thriftySectionControls(section, list);
    auto &cell = g.thrCell[size_t(g.selected)][size_t(section)];
    if (cell >= count) cell = 0;
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0, dy = a == Action::Down ? 1 : a == Action::Up ? -1 : 0, k = list[cell];
    if (a == Action::RandomizeColumn) {
      granolaThriftyPart(t, section, fresh(0x6d2b79f5u));
      changed();
      say(thriftySectionName(section), "ANEW"); noticeMs = 1600;
      return;
    }
    if (shift && d) { section = uint8_t((section + d + ThriftySections) % ThriftySections); g.turned = 0; revision++; return; }
    if (dy) { const int by = shift && count > 5 ? 5 : 1; cell = uint8_t((cell + dy * by + count) % count); g.turned = 0; revision++; return; }
    if (d) {
      for (int by = thriftyParamListed(k) ? 1 : turn(d); by > 0; --by) thriftyStep(t.thr, k, d);
      changed();
      say(thriftyParamName(k), thriftyParamText(t.thr, k));
      g.shown = GranolaThriftyShown; g.shownSerial = noticeSerial;
    }
    return;
  }
  // ---- the TRACK page of a LUNA track: likewise. ENTER on a socket takes a cable, on anything else it locks; X held draws the section anew
  if (t.luna) {
    auto &at = g.lunAt[size_t(g.selected)];at = int16_t(std::clamp(int(at), 0, granolaLunaCells() - 1));
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0, dy = a == Action::Down ? 1 : a == Action::Up ? -1 : 0;
    if (a == Action::RandomizeColumn) {
      granolaLunaPart(t, granolaLunaSection(at), fresh(0x6d2b79f5u));
      changed();
      say(granolaLunaSectionName(at), "ANEW"); noticeMs = 1600;
      return;
    }
    if (shift && (d || dy)) { at = int16_t(granolaLunaBeside(at, d, dy));g.turned = 0;revision++;return; }
    if (dy) { at = int16_t(granolaLunaWithin(at, dy));g.turned = 0;revision++;return; }
    if (a == Action::Enter && granolaLunaSocket(at)) { g.lunCable = at;g.lunCableAt = granolaLunaNearest(t, at);notice.clear();revision++;return; }
    if (d) {
      granolaLunaTurn(t, at, d, turn(d));
      changed();
      say(granolaLunaCellName(at), granolaLunaCellText(t, at));
      g.shown = GranolaLunaShown; g.shownSerial = noticeSerial;
    }
    return;
  }
  // ---- the TRACK page of a KNOSSOS track: on BITS the cross walks the two rows of lights and ENTER flips one; ENTER presses a
  // button, SHIFT + ENTER its held press; X held draws the section anew
  if (t.knossos) {
    auto &panel = g.knoPanel[size_t(g.selected)];
    if (panel >= KnossosPanels) panel = 0;
    int list[16];const int count = knossosPanelCells(panel, list);
    auto &cell = g.knoCell[size_t(g.selected)][panel];
    if (cell >= count) cell = 0;
    const int c = list[cell];
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0, dy = a == Action::Down ? 1 : a == Action::Up ? -1 : 0;
    const auto &view = g.knoView[size_t(g.selected)];
    auto shown = [&](const std::string &name, const std::string &value) { say(name, value);noticeMs = 1600;g.shown = GranolaKnossosShown;g.shownSerial = noticeSerial; };
    if (a == Action::RandomizeColumn) {
      granolaKnossosPart(t, panel, fresh(0x5c8e21b7u));
      changed();
      say(knossosPanelName(panel), "ANEW"); noticeMs = 1600;
      return;
    }
    if (shift && (d || dy)) { panel = uint8_t(knossosPanelBeside(panel, d, dy));g.turned = 0;revision++;return; }
    if (panel == KpBits) {
      if (d) { cell = uint8_t(cell / 8 * 8 + (cell % 8 + d + 8) % 8); revision++; return; }
      if (a == Action::Up || a == Action::Down) { cell = uint8_t((cell + 8) % 16); revision++; return; }
      if (a == Action::Enter) { knossosFlip(t.kno, cell / 8, cell % 8, fresh(0x91e10da5u)); changed(); }
      return;
    }
    if (dy) { cell = uint8_t((cell + dy + count) % count); g.turned = 0; revision++; return; }
    if (c >= KnossosCellButton) {
      const int b = c - KnossosCellButton, s = b == KbShift2 || b == KbFlip2;
      if (b == KbShift1 || b == KbShift2) {   // BIT SHIFT: one step either way; SHIFT + ENTER back where it stood
        if (!d && a != Action::Enter) return;
        if (a == Action::Enter && shift) knossosUnshift(t.kno, s); else knossosShift(t.kno, s, d ? d : 1);
        changed();
        shown(knossosCellName(c), knossosCellText(t.kno, c));
        return;
      }
      if (a != Action::Enter) return;
      if (b == KbBuffer) {   // ENTER recalls what SHIFT + ENTER saved
        if (shift) { knossosSave(t.kno); changed(); say("BUFFER", "SAVED"); }
        else if (knossosRecall(t.kno)) { changed(); say("BUFFER", "RECALLED"); }
        else say("BUFFER", "EMPTY");
        noticeMs = 900;
        return;
      }
      if (b == KbFlip1 || b == KbFlip2) {   // the bit under the write head (CHAIN: one head over both rows)
        int at = view.serial ? std::max(0, int(view.write[size_t(s)])) : t.kno.choice(KnWrite1 + s);
        int row = s;
        if (at >= KnossosBits) { row = 1; at -= KnossosBits; }
        knossosFlip(t.kno, row, at, fresh(0x91e10da5u)); changed();
        say(knossosCellName(c), "STEP " + std::to_string(at + 1) + (t.kno.seq.on(row, at) ? " ON" : " OFF")); noticeMs = 900;
        return;
      }
      auto &press = g.knoPress[size_t(g.selected)];   // (played, not set: never undone, never in a snapshot)
      if (b == KbTrigger) ++press.trigger; else ++press.reset;
      ++g.revision; revision++;
      say("KNOSSOS", b == KbTrigger ? "TRIGGER" : "RESET"); noticeMs = 600;
      return;
    }
    if (d || (a == Action::Enter && knossosSteps(c))) {
      const int by = turn(d);
      for (int k = knossosSteps(c) || (c == KnTempo && t.kno.choice(KnSync)) ? 1 : by; k > 0; --k) knossosStep(t.kno, c, d ? d : 1, false);   // (a choice goes one at a time)
      changed();
      say(knossosCellName(c), knossosCellText(t.kno, c)); if (knossosSteps(c)) noticeMs = 1600;
      g.shown = GranolaKnossosShown; g.shownSerial = noticeSerial;
    }
    return;
  }
  // ---- the TRACK page of a LYRA track: the panels (SHIFT + LEFT / RIGHT), the panel's cells; X held draws the panel anew
  if (t.lyra) {
    auto &panel = g.lyrPanel[size_t(g.selected)];
    if (panel >= LyraPanels) panel = 0;
    int list[LyraMaxCells];const int count = lyraPanelCells(panel, list);
    auto &cell = g.lyrCell[size_t(g.selected)][panel];
    if (cell >= count) cell = 0;
    const int c = list[cell];
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    if (a == Action::RandomizeColumn) {
      granolaLyraPart(t, panel, fresh(0x6b43a9b5u));
      changed();
      say(lyraPanelName(panel), "ANEW"); noticeMs = 1600;
      return;
    }
    if (shift && d) { panel = uint8_t(std::clamp(int(panel) + d, 0, LyraPanels - 1)); plain(lyraPanelName(panel), 600); revision++; return; }
    if (shift && (a == Action::Up || a == Action::Down)) {   // OCTAVE, as on every track
      const int to = std::clamp(t.octave + (a == Action::Up ? 1 : -1), -GranolaOctaves, GranolaOctaves);
      g.octaveMove = to == t.octave ? 0 : to - t.octave;
      if (to != t.octave) { t.octave = to; changed(); }
      say("OCTAVE", t.octave ? (t.octave > 0 ? "+" : "") + std::to_string(t.octave) : "0");
      g.shown = GranolaOctaveCell; g.shownSerial = noticeSerial;
      return;
    }
    if (a == Action::Up || a == Action::Down) { cell = uint8_t((cell + (a == Action::Down ? 1 : count - 1)) % count); revision++; return; }
    if (d || (a == Action::Enter && lyraSteps(c))) {   // (a switch: FUNC + ENTER flips it too)
      lyraStep(t.lyr, c, d ? d : 1, shift);
      changed();
      say(lyraValueName(c), lyraValueText(t.lyr, c)); if (lyraSteps(c)) noticeMs = 1600;
      g.shown = GranolaLyraShown; g.shownSerial = noticeSerial;
    }
    return;
  }
  // ---- the TRACK page of an AUDREY track: its face, likewise; X held draws the section anew
  if (t.audrey) {
    auto &panel = g.audPanel[size_t(g.selected)];
    if (panel >= AudreyPanels) panel = 0;
    int list[8];const int count = audreyPanelCells(panel, list);
    auto &cell = g.audCell[size_t(g.selected)][panel];
    if (cell >= count) cell = 0;
    const int c = list[cell];
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0, dy = a == Action::Down ? 1 : a == Action::Up ? -1 : 0;
    if (a == Action::RandomizeColumn) {
      granolaAudreyPart(t, panel, fresh(0x2f8f1a6bu));
      changed();
      say(audreyPanelName(panel), "ANEW"); noticeMs = 1600;
      return;
    }
    if (shift && (d || dy)) { panel = uint8_t(audreyPanelBeside(panel, d, dy));g.turned = 0;revision++;return; }
    if (dy) { cell = uint8_t((cell + dy + count) % count); g.turned = 0; revision++; return; }
    if (d || (a == Action::Enter && audreySteps(c))) {   // (a switch: FUNC + ENTER flips it too)
      const int by = turn(d);
      for (int k = audreySteps(c) ? 1 : by; k > 0; --k) audreyStep(t.aud, c, d ? d : 1, false);
      changed();
      say(audreyValueName(c), audreyValueText(t.aud, c)); if (audreySteps(c)) noticeMs = 1600;
      g.shown = GranolaAudreyShown; g.shownSerial = noticeSerial;
    }
    return;
  }
  // ---- the TRACK page of a GARDEN track: the panels (SHIFT + LEFT / RIGHT), the panel's cells; X held draws the panel anew
  if (t.garden) {
    auto &panel = g.gdnPanel[size_t(g.selected)];
    if (panel >= GardenPanels) panel = 0;
    int list[10];const int count = granolaGardenCells(panel, list);
    auto &cell = g.gdnCell[size_t(g.selected)][panel];
    if (cell >= count) cell = 0;
    const int c = list[cell];
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    if (a == Action::RandomizeColumn) {
      granolaGardenPart(t, panel, fresh(0x41c64e6du));
      changed();
      say(granolaGardenPanelName(panel), "ANEW"); noticeMs = 1600;
      return;
    }
    if (shift && d) { panel = uint8_t(std::clamp(int(panel) + d, 0, GardenPanels - 1)); plain(granolaGardenPanelName(panel), 600); revision++; return; }
    if (shift && (a == Action::Up || a == Action::Down)) {   // OCTAVE, as on every track
      const int to = std::clamp(t.octave + (a == Action::Up ? 1 : -1), -GranolaOctaves, GranolaOctaves);
      g.octaveMove = to == t.octave ? 0 : to - t.octave;
      if (to != t.octave) { t.octave = to; changed(); }
      say("OCTAVE", t.octave ? (t.octave > 0 ? "+" : "") + std::to_string(t.octave) : "0");
      g.shown = GranolaOctaveCell; g.shownSerial = noticeSerial;
      return;
    }
    if (a == Action::Up || a == Action::Down) { cell = uint8_t((cell + (a == Action::Down ? 1 : count - 1)) % count); revision++; return; }
    if (d || (a == Action::Enter && gardenSteps(c))) {   // (a choice: FUNC + ENTER steps it too)
      gardenStep(t.gdn, c, d ? d : 1, shift);
      changed();
      say(gardenValueName(c), gardenValueText(t.gdn, c)); if (gardenSteps(c)) noticeMs = 1600;
      g.shown = GranolaGardenShown; g.shownSerial = noticeSerial;
    }
    return;
  }
  // ---- the TRACK page of a CIRCUITS track: the panels (SHIFT + LEFT / RIGHT), the panel's cells; X held draws the panel anew
  if (t.circuits) {
    auto &panel = g.crcPanel[size_t(g.selected)];
    if (panel >= GranolaCircuitsPanels) panel = 0;
    int list[10];const int count = granolaCircuitsCells(panel, list);
    auto &cell = g.crcCell[size_t(g.selected)][panel];
    if (cell >= count) cell = 0;
    const int c = list[cell];
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    if (a == Action::RandomizeColumn) {
      granolaCircuitsPart(t, panel, fresh(0x41c64e6du));
      changed();
      say(granolaCircuitsPanelName(panel), "ANEW"); noticeMs = 1600;
      return;
    }
    if (shift && d) { panel = uint8_t(std::clamp(int(panel) + d, 0, GranolaCircuitsPanels - 1)); plain(granolaCircuitsPanelName(panel), 600); revision++; return; }
    if (shift && (a == Action::Up || a == Action::Down)) {   // OCTAVE, as on every track
      const int to = std::clamp(t.octave + (a == Action::Up ? 1 : -1), -GranolaOctaves, GranolaOctaves);
      g.octaveMove = to == t.octave ? 0 : to - t.octave;
      if (to != t.octave) { t.octave = to; changed(); }
      say("OCTAVE", t.octave ? (t.octave > 0 ? "+" : "") + std::to_string(t.octave) : "0");
      g.shown = GranolaOctaveCell; g.shownSerial = noticeSerial;
      return;
    }
    if (a == Action::Up || a == Action::Down) { cell = uint8_t((cell + (a == Action::Down ? 1 : count - 1)) % count); revision++; return; }
    if (d || (a == Action::Enter && circuitsSteps(c))) {   // (a choice: FUNC + ENTER steps it too)
      circuitsStep(t.crc, c, d ? d : 1, shift);
      changed();
      say(circuitsValueName(c), circuitsValueText(t.crc, c)); if (circuitsSteps(c)) noticeMs = 1600;
      g.shown = GranolaCircuitsShown; g.shownSerial = noticeSerial;
    }
    return;
  }
  // ---- the TRACK page of a TESTY track: the panels (SHIFT + LEFT / RIGHT), the panel's cells; X held draws the panel anew
  if (t.testy) {
    auto &panel = g.tstPanel[size_t(g.selected)];
    if (panel >= GranolaTestyPanels) panel = 0;
    int list[10];const int count = granolaTestyCells(t.tst, panel, list);
    auto &cell = g.tstCell[size_t(g.selected)][panel];
    if (cell >= count) cell = 0;
    const int c = list[cell];
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    if (a == Action::RandomizeColumn) {
      granolaTestyPart(t, panel, fresh(0x41c64e6du), g.root, g.scale);
      changed();
      say(granolaTestyPanelName(panel), "ANEW"); noticeMs = 1600;
      return;
    }
    if (shift && d) { panel = uint8_t(std::clamp(int(panel) + d, 0, GranolaTestyPanels - 1)); plain(granolaTestyPanelName(panel), 600); revision++; return; }
    if (shift && (a == Action::Up || a == Action::Down)) {   // OCTAVE, as on every track
      const int to = std::clamp(t.octave + (a == Action::Up ? 1 : -1), -GranolaOctaves, GranolaOctaves);
      g.octaveMove = to == t.octave ? 0 : to - t.octave;
      if (to != t.octave) { t.octave = to; changed(); }
      say("OCTAVE", t.octave ? (t.octave > 0 ? "+" : "") + std::to_string(t.octave) : "0");
      g.shown = GranolaOctaveCell; g.shownSerial = noticeSerial;
      return;
    }
    if (a == Action::Up || a == Action::Down) { cell = uint8_t((cell + (a == Action::Down ? 1 : count - 1)) % count); revision++; return; }
    if (d || (a == Action::Enter && testySteps(c))) {   // (a choice: FUNC + ENTER steps it too)
      testyStep(t.tst, c, d ? d : 1, shift);
      changed();
      say(testyValueName(c), testyValueText(t.tst, c)); if (testySteps(c)) noticeMs = 1600;
      g.shown = GranolaTestyShown; g.shownSerial = noticeSerial;
    }
    return;
  }
  // ---- the TRACK page of a CHOWN track: the panels (SHIFT + LEFT / RIGHT), the panel's cells; X held places the cursors
  if (t.chown) {
    auto &panel = g.chwPanel[size_t(g.selected)];
    if (panel >= GranolaChownPanels) panel = 0;
    int list[10];const int count = granolaChownCells(t.chw, panel, list);
    auto &cell = g.chwCell[size_t(g.selected)][panel];
    if (cell >= count) cell = 0;
    const int c = list[cell];
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    if (a == Action::RandomizeColumn) {   // X held: the cursors placed anew (the Brick's own way to play the pads)
      granolaChownPlace(t, fresh(0x41c64e6du));
      changed();
      say("CURSORS", "PLACED"); noticeMs = 1600;
      return;
    }
    if (shift && d) { panel = uint8_t(std::clamp(int(panel) + d, 0, GranolaChownPanels - 1)); plain(granolaChownPanelName(panel), 600); revision++; return; }
    if (shift && (a == Action::Up || a == Action::Down)) {   // OCTAVE, as on every track
      const int to = std::clamp(t.octave + (a == Action::Up ? 1 : -1), -GranolaOctaves, GranolaOctaves);
      g.octaveMove = to == t.octave ? 0 : to - t.octave;
      if (to != t.octave) { t.octave = to; changed(); }
      say("OCTAVE", t.octave ? (t.octave > 0 ? "+" : "") + std::to_string(t.octave) : "0");
      g.shown = GranolaOctaveCell; g.shownSerial = noticeSerial;
      return;
    }
    if (a == Action::Up || a == Action::Down) { cell = uint8_t((cell + (a == Action::Down ? 1 : count - 1)) % count); revision++; return; }
    if (a == Action::Enter && chownRange(c).steps > 0) {   // a choice: FUNC + ENTER steps it too (a switch turns)
      const float before = t.chw.v[size_t(c)];chownStep(t.chw, c, shift ? -1 : 1, false);
      if (t.chw.v[size_t(c)] == before) t.chw.v[size_t(c)] = shift ? chownRange(c).hi : chownRange(c).lo;   // round from the end
      if (c == CvYTarget) chownScrubY(t.chw);
      changed();
      say(chownValueName(c), chownValueText(t.chw, c)); noticeMs = 1600;   // (a switch or a choice: long enough to read)
      g.shown = GranolaChownShown; g.shownSerial = noticeSerial;
      return;
    }
    if (d) {
      chownStep(t.chw, c, d, shift);   // (the recipe stays: its family is what FUNC + X varies within)
      if (c == CvYTarget || c == CvPad1Y) chownScrubY(t.chw);
      changed();
      say(chownValueName(c), chownValueText(t.chw, c)); if (chownRange(c).steps > 0) noticeMs = 1600;
      g.shown = GranolaChownShown; g.shownSerial = noticeSerial;
    }
    return;
  }
  // ---- the TRACK page of an ATOMSMASH track: the panels (SHIFT + LEFT / RIGHT), the panel's cells
  if (t.atom) {
    auto &panel = g.atomPanel[size_t(g.selected)];
    if (panel >= GranolaAtomPanels) panel = 0;
    int list[10];const int count = granolaAtomCells(panel, list);
    auto &cell = g.atomCell[size_t(g.selected)][panel];
    if (cell >= count) cell = 0;
    const int c = list[cell];
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    if (a == Action::RandomizeColumn) {   // X held: the panel's part from the family's recipes; on MAKE, GlitchScaper's
      // own MAKE of sequence and tone, GUIDED by the options shown there
      if (panel == ApnMake) { granolaAtomMake(t, g, 3, AmGuided, fresh(0x68e31da4u)); changed(); say("MAKE", "GUIDED"); return; }
      granolaAtomPart(t, panel == ApnSequence ? 1 : panel == ApnSound ? 2 : 4, fresh(0x68e31da4u));
      changed();
      say(granolaAtomPanelName(panel), atomFamilyName(atomFamilyOf(t.atm)));
      return;
    }
    if (shift && d) { panel = uint8_t(std::clamp(int(panel) + d, 0, GranolaAtomPanels - 1)); plain(granolaAtomPanelName(panel), 600); revision++; return; }
    if (shift && (a == Action::Up || a == Action::Down)) {   // OCTAVE, as on every track
      const int to = std::clamp(t.octave + (a == Action::Up ? 1 : -1), -GranolaOctaves, GranolaOctaves);
      g.octaveMove = to == t.octave ? 0 : to - t.octave;
      if (to != t.octave) { t.octave = to; changed(); }
      say("OCTAVE", t.octave ? (t.octave > 0 ? "+" : "") + std::to_string(t.octave) : "0");
      g.shown = GranolaOctaveCell; g.shownSerial = noticeSerial;
      return;
    }
    if (a == Action::Up || a == Action::Down) { cell = uint8_t((cell + (a == Action::Down ? 1 : count - 1)) % count); revision++; return; }
    if (a == Action::Enter && granolaAtomShape(t.atm, c, shift ? -1 : 1)) {   // an envelope: FUNC + ENTER its next shape (with SHIFT the one before)
      changed();
      say(granolaAtomCellName(c), atomShapeName(t.atm.v[size_t(AvGateShape + 2 * (c - GranolaAtomEnv))]));
      g.shown = GranolaAtomShown; g.shownSerial = noticeSerial;
      return;
    }
    if (d) {
      granolaAtomStep(t.atm, c, d);   // (the recipe stays: its family is what FUNC + X varies within)
      changed();
      say(granolaAtomCellName(c), granolaAtomCellText(t.atm, c));
      g.shown = GranolaAtomShown; g.shownSerial = noticeSerial;
    }
    return;
  }
  // ---- the TRACK page of a WEASEL track: the modules (SHIFT + the cross), the chosen module's cells; FUNC + ENTER the PATCH
  if (t.weasel) {
    auto &mod = g.wslModule[size_t(g.selected)];
    if (mod >= WSL_MODULES) mod = 0;
    int list[16];const int count = std::max(1, wsl_module_params(mod, list));
    auto &cell = g.wslCell[mod];
    if (cell >= count) cell = 0;
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    if (a == Action::Enter) {   // FUNC + ENTER: the PATCH, opened on a source of the chosen module, where it has one
      g.wslPatch = !g.wslPatch;
      if (g.wslPatch && wsl_src_module(g.wslSrc) != mod)
        for (int s = 0; s < WSL_NSRC; ++s) if (wsl_src_module(s) == mod) { g.wslSrc = s; break; }
      revision++;
      return;
    }
    if (g.wslPatch) {
      g.wslSrc = std::clamp(g.wslSrc, 0, WSL_NSRC - 1); g.wslDst = std::clamp(g.wslDst, 0, WSL_NDST - 1);
      if (a == Action::RandomizeColumn) { granolaWslDrawPins(t, fresh(0x7f4a7c15u)); changed(); say("PATCH", "NEW"); return; }
      if (shift && d) { g.wslSrc = (g.wslSrc + d + WSL_NSRC) % WSL_NSRC; say("FROM", wsl_src_name(g.wslSrc)); revision++; return; }
      if (a == Action::Up || a == Action::Down) { g.wslDst = (g.wslDst + (a == Action::Down ? 1 : WSL_NDST - 1)) % WSL_NDST; revision++; return; }
      if (d) {
        auto &pin = t.wsl.pin[g.wslSrc][g.wslDst];
        pin = int8_t(std::clamp(int(pin) + d * 5, -100, 100));
        changed();
        say(std::string(wsl_src_name(g.wslSrc)) + " > " + wsl_dst_name(g.wslDst), pin ? (pin > 0 ? "+" : "") + std::to_string(int(pin)) : "OFF");
        g.shown = GranolaWslShown; g.shownSerial = noticeSerial;
      }
      return;
    }
    if (a == Action::RandomizeColumn) {   // X held: the chosen module drawn anew
      granolaWslDrawModule(t, mod, fresh(0x68e31da4u));
      changed();
      say(wsl_module_name(mod), "NEW");
      return;
    }
    // SHIFT + the cross: the modules, four across and two down (the ends hold)
    if (shift && (a == Action::Up || a == Action::Down)) { mod = uint8_t((mod % 4) + (a == Action::Down ? 4 : 0)); plain(wsl_module_name(mod), 600); revision++; return; }
    if (shift && d) { mod = uint8_t((mod / 4) * 4 + std::clamp(mod % 4 + d, 0, 3)); plain(wsl_module_name(mod), 600); revision++; return; }
    if (a == Action::Up || a == Action::Down) { cell = uint8_t((cell + (a == Action::Down ? 1 : count - 1)) % count); revision++; return; }
    if (d) {
      const int p = list[cell];
      granolaWslStep(t.wsl, p, d);
      changed();
      say(wsl_param_name(p), granolaWslValue(t.wsl, p));
      g.shown = GranolaWslShown; g.shownSerial = noticeSerial;
    }
    return;
  }
  // ---- the TRACK page of a LILLIPUT track: the racks (SHIFT + the cross), the selected channel's cells
  if (t.lilliput) {
    auto &ch = g.lilChannel[size_t(g.selected)];
    const int rack = ch / 4, row = ch % 4;
    auto chosen = [&] { say("CHANNEL " + std::to_string(ch + 1), lil_src_name(t.lil.ch[ch].src) + std::string(" IN")); revision++; };
    if (a == Action::RandomizeColumn) {   // X held: the selected channel drawn anew
      granolaLilDrawChannel(t, ch, fresh(0x68e31da4u));
      changed();
      say("CHANNEL " + std::to_string(ch + 1), "NEW");
      return;
    }
    if (shift && (a == Action::Up || a == Action::Down)) { ch = uint8_t(rack * 4 + std::clamp(row + (a == Action::Down ? 1 : -1), 0, 3)); chosen(); return; }
    if (shift && (a == Action::Left || a == Action::Right)) { ch = uint8_t((a == Action::Right ? 4 : 0) + row); chosen(); return; }
    if (a == Action::Up || a == Action::Down) { g.lilCell = (g.lilCell + (a == Action::Down ? 1 : GranolaLilCells - 1)) % GranolaLilCells; revision++; return; }
    if (a == Action::Left || a == Action::Right) {
      auto &p = t.lil.ch[ch];
      granolaLilCellStep(p, g.lilCell, a == Action::Right ? 1 : -1, ch);
      changed();
      say(std::string(granolaLilCellName(g.lilCell)) + " " + std::to_string(ch + 1), granolaLilCellValue(p, g.lilCell));
      g.shown = GranolaLilShown; g.shownSerial = noticeSerial;
    }
    return;
  }
  // ---- the TRACK page
  const bool mangling = t.mangling(), bouncing = t.bouncing(), fleeing = t.fleeing(), laying = t.laying();
  const int play = t.play();
  // ---- BRICKLAYER: the notes laid, the keyboard, the cells (UP and DOWN go round them). On the keyboard ENTER lays the
  // key chosen at the end; on the notes it takes the one chosen out (CLEAR: all of them). X tapped is heard, never a change.
  if (laying) {
    const size_t k = size_t(g.selected);
    const int size = granolaScaleSize(g.scale), key = granolaBrickKey(g, g.selected), area = granolaBrickArea(g, g.selected);
    auto &note = g.brickAt[k];
    if (note > t.brickCount) note = t.brickCount;
    if (a == Action::RandomizerOptions) {
      const bool laid = area == BaNotes && note < t.brickCount;
      auto &press = g.brickPress[k];
      press.degree = int8_t(laid ? granolaBrickDegree(t.brickNote[note], size) : key);
      if (!++press.serial) ++press.serial;
      undoQuiet = true;
      changed();
      return;
    }
    if (area != BaCells) {
      const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
      if (!shift && (a == Action::Up || a == Action::Down)) {   // the notes, the keyboard, the cells, and round
        const bool down = a == Action::Down;
        if (area == BaNotes) { g.brickArea[k] = down ? BaKeys : BaCells; if (!down) g.param = granolaCellParam(GranolaCells - 1, play); }
        else if (!down && t.brickCount) { g.brickArea[k] = BaNotes; note = uint8_t(t.brickCount - 1); }   // (the last one laid)
        else { g.brickArea[k] = BaCells; g.param = granolaCellParam(down ? 0 : GranolaCells - 1, play); }
        revision++;
        return;
      }
      if (area == BaNotes) {
        if (d) { note = uint8_t((note + d + t.brickCount + 1) % (t.brickCount + 1)); revision++; return; }
        if (a == Action::Enter) {
          if (note < t.brickCount) granolaBrickRemove(t, note); else granolaBrickClear(t);
          if (note > 0 && note >= t.brickCount) note = uint8_t(std::max(0, t.brickCount - 1));
          if (!t.brickCount) { g.brickArea[k] = BaKeys; note = 0; }
          notice.clear();
          changed();
          return;
        }
      } else {
        if (d) {   // a key along (SHIFT: an octave); past an end the keyboard moves on
          g.brickLow[k] = int8_t(granolaBrickLow(g, g.selected));
          g.brickKey[k] = int8_t(key + d * (shift ? size : 1));
          g.brickKey[k] = int8_t(granolaBrickKey(g, g.selected));
          g.brickLow[k] = int8_t(granolaBrickLow(g, g.selected));
          revision++;
          return;
        }
        if (a == Action::Enter) {
          if (!granolaBrickAdd(t, granolaBrickOfKey(key, size))) { plain(std::to_string(BricksMax) + " NOTES AT MOST", 900); return; }
          notice.clear();
          changed();
          return;
        }
      }
    } else if (!shift && ((a == Action::Up && granolaCellOf(g.param) == 0) || (a == Action::Down && granolaCellOf(g.param) == GranolaCells - 1))) {
      const bool up = a == Action::Up;
      g.brickArea[k] = up || !t.brickCount ? BaKeys : BaNotes;
      if (!up) note = 0;
      revision++;
      return;
    }
  }
  if (a == Action::RandomizeColumn) {   // X held
    uint32_t seed = project.seed ^ uint32_t(g.revision * 0x9e3779b9u) ^ uint32_t(g.selected * 7919);
    if (entropy) seed ^= randomNext(entropy);
    if (!seed) seed = 1;
    if (laying) granolaRandomizeBricks(t, seed, granolaScaleSize(g.scale)); else if (fleeing) granolaRandomizeFugitive(t, seed); else if (bouncing) granolaRandomizeBallsy(t, seed); else if (mangling) granolaRandomizeMangler(t, seed); else granolaRandomize(t, seed);
    if (laying || fleeing || bouncing || !t.locked(granolaLockOfParam(t, mangling ? int(MgPosition) : int(GPosition)))) g.heads[size_t(g.selected)]++;   // the playhead (MANGLER: the loop) jumps to the new POSITION, unless that is locked; the balls are thrown again; the heads start the subject
    changed(); plain(laying ? "NEW BRICKS" : fleeing ? "NEW FUGUE" : bouncing ? "NEW BALLS" : mangling ? "NEW MANGLE" : "NEW CLOUD", 900);
    return;
  }
  // The cell keeps its place across tracks of either mode; its parameter is this mode's.
  const int cell = granolaCellOf(g.param);
  g.param = granolaCellParam(cell, play);
  // SHIFT + UP / DOWN: the track an octave up or down (whatever it plays), shown large for a moment.
  if (shift && (a == Action::Up || a == Action::Down)) {
    const int to = std::clamp(t.octave + (a == Action::Up ? 1 : -1), -GranolaOctaves, GranolaOctaves);
    g.octaveMove = to == t.octave ? 0 : to - t.octave;
    if (to != t.octave) { t.octave = to; changed(); }
    say("OCTAVE", t.octave ? (t.octave > 0 ? "+" : "") + std::to_string(t.octave) : "0");
    g.shown = GranolaOctaveCell; g.shownSerial = noticeSerial;
    return;
  }
  if (a == Action::Up) { g.param = granolaCellParam((cell + GranolaCells - 1) % GranolaCells, play); revision++; return; }
  if (a == Action::Down) { g.param = granolaCellParam((cell + 1) % GranolaCells, play); revision++; return; }
  if (a == Action::Left || a == Action::Right) {
    const int dir = a == Action::Right ? 1 : -1;
    const int edited = granolaShifted(g.param, shift, play);
    auto show = [&](int p, const std::string &name, const std::string &value) { say(name, value); g.shown = p; g.shownSerial = noticeSerial; };
    if (edited == GranolaWidthCell) {   // SHIFT on SPRAY: the cloud's stereo WIDTH
      t.width = std::clamp(std::round((t.width + dir * .02f) * 50) / 50, 0.f, 1.f);
      changed();
      show(GranolaWidthCell, "WIDTH", t.width < .01f ? "MONO" : std::to_string(int(std::lround(t.width * 100))) + "%");
      return;
    }
    if (edited == GranolaPanCell) {   // SHIFT on LEVEL: the track's PAN
      t.pan = std::clamp(std::round((t.pan + dir * .02f) * 50) / 50, -1.f, 1.f);
      changed();
      show(GranolaPanCell, "PAN", std::fabs(t.pan) < .01f ? "CENTRE" : (t.pan < 0 ? "LEFT " : "RIGHT ") + std::to_string(int(std::lround(std::fabs(t.pan) * 100))) + "%");
      return;
    }
    // SHIFT moves ten times further, except where it chose the other parameter (TONE).
    const bool coarse = shift && edited == g.param;
    if (edited == GPitch) {   // one semitone a click, an octave with SHIFT
      auto &v = t.value[GPitch];
      int s = std::clamp(granolaPitchSemitones(v) + dir * (coarse ? 12 : 1), -24, 24);
      v = .5f + float(s) * granolaPitchStep;
      changed();
      show(GPitch, "PITCH", granolaParamValue(GPitch, v));
      return;
    }
    if (granolaIsBricks(edited)) {
      auto &v = t.at(edited);
      const int count = granolaBricksSteps(edited);
      if (count) {   // a step a click (LENGTH: never fewer than the notes)
        const int least = edited == BrLength ? std::max(1, int(t.brickCount)) - 1 : 0, now = std::max(least, granolaFugitiveStep(v, count));
        v = granolaFugitiveValue(std::clamp(now + dir * (coarse ? edited == BrLength ? 4 : count > 6 ? 3 : 1 : 1), least, count - 1), count);
      } else v = std::clamp(std::round((v + float(dir) * (coarse ? .1f : .01f)) * 1000) / 1000, 0.f, 1.f);
      changed();
      show(edited, granolaParamName(edited), granolaParamValue(g, g.selected, edited, v));
      return;
    }
    if (granolaIsFugitive(edited)) {
      auto &v = t.at(edited);
      const int count = granolaFugitiveSteps(edited);
      if (count) {   // a step a click (SHIFT: a few; HEAD and HEADS stop at their ends)
        const int many = count > 6 ? 3 : 1;
        v = granolaFugitiveValue(std::clamp(granolaFugitiveStep(v, count) + dir * (coarse ? many : 1), 0, count - 1), count);
      } else v = std::clamp(std::round((v + float(dir) * (coarse ? .1f : .01f)) * 1000) / 1000, 0.f, 1.f);
      changed();
      if (edited == FgHead) {   // the cells now show that head's
        const int h = t.fugSelected(), heads = granolaFugitiveStep(t.at(FgHeads), FugitiveHeads) + 1;
        show(edited, "HEAD " + std::to_string(h + 1), h < heads ? granolaParamValue(FgDirection, t.at(FgDirection)) : "RESTING");
        return;
      }
      // (a head's own: named with its number while more than one plays)
      const bool own = granolaIsFugitiveHead(edited) && granolaFugitiveStep(t.at(FgHeads), FugitiveHeads) > 0;
      show(edited, std::string(granolaParamName(edited)) + (own ? " " + std::to_string(t.fugSelected() + 1) : ""), granolaParamValue(g, g.selected, edited, v));
      return;
    }
    if (granolaIsBallsy(edited)) {
      auto &v = t.at(edited);
      auto steps = [&](float count, int many) { v = std::clamp(std::round(v * count) + float(dir * (coarse ? many : 1)), 0.f, count) / count; };
      if (edited == ByBalls) steps(BallsyMaxBalls - 1, 3);
      else if (edited == ByWalls) steps(BallsyWallShapes - 1, 2);
      else if (edited == ByEchoTime) steps(BallsyEchoTimes - 1, 3);
      else if (edited == ByRange) steps(BallsyRanges - 1, 1);
      else {
        v = std::clamp(std::round((v + float(dir) * (coarse ? .1f : .01f)) * 1000) / 1000, 0.f, 1.f);
        if (edited == BySpin && std::fabs(v - .5f) < .004f) v = .5f;
      }
      changed();
      show(edited, granolaParamName(edited), granolaParamValue(edited, v));
      return;
    }
    if (granolaIsMangler(edited)) {
      auto &v = t.at(edited);
      // The stepped ones move a step a click (SHIFT: several); the rest as the cloud's.
      auto steps = [&](float count, int many) { v = std::clamp(std::round(v * count) + float(dir * (coarse ? many : 1)), 0.f, count) / count; };
      if (edited == MgPosition) {   // from where the loop is now (TRAVEL may have moved it), wrapping
        v = (t.playing ? g.mangle[size_t(g.selected)].start : v) + float(dir) * (coarse ? .1f : .01f); v -= std::floor(v);
        g.heads[size_t(g.selected)]++;
        changed();
        return;   // the loop itself shows it
      }
      if (edited == MgDirection) steps(3, 1);
      else if (edited == MgVoices) steps(2, 1);
      else if (edited == MgSplice) steps(15, 4);
      else if (edited == MgLength) steps(64, 8);
      else if (edited == MgEchoTime) steps(32, 4);
      else {
        v = std::clamp(std::round((v + float(dir) * (coarse ? .1f : .01f)) * 1000) / 1000, 0.f, 1.f);
        if (edited == MgTravel && std::fabs(v - .5f) < .004f) v = .5f;
      }
      changed();
      show(edited, granolaParamName(edited), granolaParamValue(g, g.selected, edited, v));
      return;
    }
    const float d = float(dir) * (coarse ? .1f : .01f);
    auto &v = t.value[size_t(edited)];
    if (g.param == GPosition) {
      // From where the playhead is now (it may have travelled), wrapping round the sample.
      float from = g.head[size_t(g.selected)];
      v = from + d; v -= std::floor(v);
      g.heads[size_t(g.selected)]++;
      changed();
      return;   // the playhead itself shows it
    }
    v = std::clamp(std::round((v + d) * 1000) / 1000, 0.f, 1.f);
    // TONE and SCAN rest at their centres on the way through.
    if ((edited == GTone || edited == GScan) && std::fabs(v - .5f) < .004f) v = .5f;
    changed();
    show(edited, granolaParamName(edited), granolaParamValue(edited, v));
    return;
  }
}
// ---- the Brick Pro's right stick: a fifth modulator for the selected track, on the MATRIX's destinations no LFO moves
bool Editor::granolaStickHere() const {
  if (!granolaMode || !granola || inLifeblood()) return false;
  return page == Page::GranolaTrack || page == Page::GranolaSettings || page == Page::GranolaLfo || page == Page::GranolaMixer;
}
// FUNC held: every track with a SOURCE at once, each by the same turn (each its own targets). In PERFORMANCE all of it
// goes back with the rest when PERF ends.
bool Editor::granolaStickTurn(float turns) {
  if (!granolaStickHere()) return false;
  auto &g = *granola;
  bool moved = false;
  if (shift2) { for (auto &t : g.track) if (t.sourced()) moved |= granolaStickTo(t, t.stickTurn + turns); }
  else { auto &t = g.track[size_t(g.selected)];moved = granolaStickTo(t, t.stickTurn + turns); }
  if (!moved) return false;
  ++g.revision; revision++;   // (no undo step: the click is one, turning is not)
  notice = "STICK"; noticeDetail = shift2 ? "ALL TRACKS" : "TRACK " + std::to_string(g.selected + 1); noticeMs = 700; noticeDetailSerial = ++noticeSerial;
  g.stickSerial = noticeSerial; g.stickAll = shift2;   // (drawn as bars: granola_ui.cpp)
  return true;
}
void Editor::granolaStickClick() {
  if (!granolaStickHere()) return;
  auto &g = *granola;
  const int k = g.selected;
  const bool clear = shift, all = shift2;
  auto say = [&](const std::string &value) { notice = "STICK"; noticeDetail = value; noticeMs = 900; noticeDetailSerial = ++noticeSerial; revision++; if (all) { g.stickSerial = noticeSerial;g.stickAll = true; } };
  auto chosen = [&](int i) { return all ? g.track[size_t(i)].sourced() : i == k; };
  int with = 0, sourced = 0;
  for (int i = 0; i < GranolaTracks; ++i) if (chosen(i)) { ++sourced;with += g.track[size_t(i)].stickTargets() > 0; }
  if (all && !sourced) { say("NO TRACKS"); return; }
  if (clear && !with) { say("NO TARGETS"); return; }
  uint32_t base = project.seed ^ uint32_t(g.revision * 0x9e3779b9u);
  if (entropy) base ^= randomNext(entropy);
  ++undoDepth;   // (a step of the undo history, as a press)
  recorded(Action::RandomizeColumn, [&] {
    int drawn = 0, tracks = 0;
    for (int i = 0; i < GranolaTracks; ++i) {
      if (!chosen(i)) continue;
      auto &t = g.track[size_t(i)];
      if (clear) { granolaClearStick(t);continue; }
      const uint32_t seed = base ^ uint32_t((i + 1) * 0x5bd1e995u);
      std::optional<GranolaTrackState> was;if (!t.locks.empty()) was = t;
      granolaDrawStick(t, seed ? seed : 1);
      if (was) granolaKeepLocked(t, *was);   // (what is locked stays as it was)
      const int n = t.stickTargets();
      drawn += n;tracks += n > 0;
    }
    ++g.revision;
    if (clear) say(all ? "ALL CLEARED" : "CLEARED");
    else if (all) say(tracks ? std::to_string(tracks) + (tracks == 1 ? " TRACK" : " TRACKS") : "NOTHING FREE");
    else say(drawn ? std::to_string(drawn) + (drawn == 1 ? " TARGET" : " TARGETS") : "NOTHING FREE");
  });
  --undoDepth;
}
// ---- the Brick Pro's sticks on a CHOWN track page: SHIFT held, the left stick plays CHOWN's pad (the DJ filter steps
// aside while SHIFT is held); the right stick stays the modulator it is on every track.
bool Editor::granolaPadHere() const {
  return granola && page == Page::GranolaTrack && (granola->track[size_t(granola->selected)].chown || granola->track[size_t(granola->selected)].garden || granola->track[size_t(granola->selected)].audrey || granola->track[size_t(granola->selected)].lyra || granola->track[size_t(granola->selected)].knossos || granola->track[size_t(granola->selected)].luna || granola->track[size_t(granola->selected)].thrifty);
}
bool Editor::granolaSticksHere() const { return shift && granolaPadHere(); }
bool Editor::granolaSticks(const std::array<float, 4> &stick, double dt) {
  if (!granola) return false;
  auto &g = *granola;
  bool moved = false;
  const bool here = granolaSticksHere();
  for (int k = 0; k < GranolaTracks; ++k) {
    // GARDEN: the stick is the player's hand on the strings, as it lies (garden.hpp's GardenStick)
    GardenStick hand = g.gdnStick[size_t(k)];hand.on = here && k == g.selected && g.track[size_t(k)].garden;
    if (hand.on) { hand.x = std::clamp(stick[0], -1.f, 1.f);hand.y = std::clamp(-stick[1], -1.f, 1.f); } else hand.x = hand.y = 0;
    if (hand != g.gdnStick[size_t(k)]) { g.gdnStick[size_t(k)] = hand; moved = true; }
    // KNOSSOS: across BLEND (the folder one way, the filter the other), up and down FOLD and CUTOFF (knossos.hpp's KnossosStick)
    KnossosStick push = g.knoStick[size_t(k)];push.on = here && k == g.selected && g.track[size_t(k)].knossos;
    if (push.on) {
      auto dz = [](float v) { const float m = std::max(0.f, std::fabs(v) - .08f) / .92f;return std::clamp(v < 0 ? -m : m, -1.f, 1.f); };
      push.x = dz(stick[0]);push.y = dz(-stick[1]);
    } else push.x = push.y = 0;
    if (push != g.knoStick[size_t(k)]) { g.knoStick[size_t(k)] = push; moved = true; }
    // THRIFTY: across THRIFT (right: the supply starves), up and down GATE, from where they stand
    ThriftyStick lean = g.thrStick[size_t(k)];lean.on = here && k == g.selected && g.track[size_t(k)].thrifty;
    if (lean.on) {
      auto dz = [](float v) { const float m = std::max(0.f, std::fabs(v) - .08f) / .92f;return std::clamp(v < 0 ? -m : m, -1.f, 1.f); };
      lean.x = dz(stick[0]);lean.y = dz(-stick[1]);
    } else lean.x = lean.y = 0;
    if (lean != g.thrStick[size_t(k)]) { g.thrStick[size_t(k)] = lean; moved = true; }
    // LUNA: across CTL1 of effect A, up and down its CTL2, from where they stand
    LunaStick reach = g.lunStick[size_t(k)];reach.on = here && k == g.selected && g.track[size_t(k)].luna;
    if (reach.on) {
      auto dz = [](float v) { const float m = std::max(0.f, std::fabs(v) - .08f) / .92f;return std::clamp(v < 0 ? -m : m, -1.f, 1.f); };
      reach.x = dz(stick[0]);reach.y = dz(-stick[1]);
    } else reach.x = reach.y = 0;
    if (reach != g.lunStick[size_t(k)]) { g.lunStick[size_t(k)] = reach; moved = true; }
    // LYRA: the stick is the player's finger over the eight plates (lyra.hpp's LyraStick): across, the plate (between two,
    // a little of each); pushed up, how much skin presses on it; down or let go, it lifts. The latch stays as it was.
    LyraStick finger = g.lyrStick[size_t(k)];finger.on = here && k == g.selected && g.track[size_t(k)].lyra;
    if (finger.on) { finger.x = std::clamp(stick[0], -1.f, 1.f);finger.y = std::clamp(-stick[1], -1.f, 1.f); } else finger.x = finger.y = 0;
    if (finger != g.lyrStick[size_t(k)]) { g.lyrStick[size_t(k)] = finger; moved = true; }
    // AUDREY: the stick's hands on FREQUENCY and FEEDBACK, past a small dead zone (audrey.hpp's AudreyStick)
    AudreyStick bend = g.audStick[size_t(k)];bend.on = here && k == g.selected && g.track[size_t(k)].audrey;
    if (bend.on) {
      auto dz = [](float v) { const float m = std::max(0.f, std::fabs(v) - .08f) / .92f;return std::clamp(v < 0 ? -m : m, -1.f, 1.f); };
      bend.x = dz(stick[0]);bend.y = dz(-stick[1]);
    } else bend.x = bend.y = 0;
    if (bend != g.audStick[size_t(k)]) { g.audStick[size_t(k)] = bend; moved = true; }
    std::array<bool, 2> touch{};
    if (here && k == g.selected && g.track[size_t(k)].chown) {
      auto &t = g.track[size_t(k)];
      // past a dead zone, a push moves the cursor at up to 0.8 of the pad a second, slowly near the middle
      constexpr float Dead = .14f, Speed = .8f;
      float a[2];
      for (int i = 0; i < 2; ++i) { const float v = stick[size_t(i)], m = std::max(0.f, std::fabs(v) - Dead) / (1 - Dead); a[i] = (v < 0 ? -m : m) * m; }
      touch[0] = a[0] != 0 || a[1] != 0;
      if (touch[0]) { granolaChownMove(t, 0, a[0] * Speed * float(dt), a[1] * Speed * float(dt)); moved = true; }
    }
    if (touch != g.chwTouch[size_t(k)]) { g.chwTouch[size_t(k)] = touch; moved = true; }
  }
  if (moved) { ++g.revision; revision++; }
  return moved;
}
// SHIFT + the left stick's click: HOLD on and off (GARDEN: a knock on the box; AUDREY: the !! switch; LYRA: the finger latched; KNOSSOS: BUFFER recalled)
void Editor::granolaStickClick(int stick) {
  if (!granolaSticksHere() || stick) return;
  auto &g = *granola;
  auto &t = g.track[size_t(g.selected)];
  if (t.thrifty) { auto &s = g.thrStick[size_t(g.selected)];s.voice = std::max(0, int(g.thrSection[size_t(g.selected)]) - 1);++s.strikes;++g.revision;revision++;return; }   // THRIFTY: the voice chosen struck (on the SUPPLY: the kick)
  if (t.luna) return;   // (LUNA's stick has no click)
  if (t.garden) { ++g.gdnStick[size_t(g.selected)].knocks; ++g.revision; revision++; return; }
  if (t.knossos) {   // KNOSSOS: BUFFER, the pattern saved comes back
    const bool had = knossosRecall(t.kno);
    if (had) ++g.revision;
    revision++;
    notice = "BUFFER"; noticeDetail = had ? "RECALLED" : "EMPTY"; noticeMs = 900; noticeDetailSerial = ++noticeSerial;
    return;
  }
  if (t.lyra) {   // LYRA: the finger left where it is, pressing as it presses (a weight on the plate), or lifted again
    auto &f = g.lyrStick[size_t(g.selected)];
    ++f.latches;
    ++g.revision; revision++;
    notice = "LATCH"; noticeDetail = f.latches & 1 ? "HELD" : "LIFTED"; noticeMs = 1600; noticeDetailSerial = ++noticeSerial;
    return;
  }
  if (t.audrey) {
    audreyStep(t.aud, AvHalf, 1, false);
    ++g.revision; revision++;
    notice = "!!"; noticeDetail = audreyValueText(t.aud, AvHalf); noticeMs = 1600; noticeDetailSerial = ++noticeSerial;
    return;
  }
  float &hold = t.chw.v[CvHold1];
  hold = hold >= .5f ? 0.f : 1.f;
  ++g.revision; revision++;
  notice = "CHOWN"; noticeDetail = hold >= .5f ? "HOLD" : "FREE"; noticeMs = 1600; noticeDetailSerial = ++noticeSerial;
}
} // namespace amalthea
