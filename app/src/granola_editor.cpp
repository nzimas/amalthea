// GRANOLA's controls (docs/GRANOLA.md).
//   TRACK page   UP / DOWN choose a parameter, LEFT / RIGHT change it (SHIFT: ten times further).
//                F1 / F2 change track. PLAY starts and stops this track; SHIFT + PLAY every track.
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
//                a cell, LEFT / RIGHT change it. ENTER: the PATCH (SHIFT + LEFT / RIGHT the source, UP / DOWN the
//                destination, LEFT / RIGHT the amount); ENTER or BACK closes it. X held: the module (in the PATCH, the
//                pins) drawn anew; SHIFT + X held: a whole new patch. RECIPE as LILLIPUT's; TAPE: the sample its REELS read.
//   HOLOS        (SOURCE's fifth choice) a whole synthesizer drawn from every engine's pieces, as a two-row rack. SHIFT +
//                LEFT / RIGHT chooses a module along the row, SHIFT + UP / DOWN the other row; UP / DOWN a knob, LEFT /
//                RIGHT turn it. X held: the module's values anew; ENTER: another module of its kind in its place; SHIFT
//                + X held: a whole new synthesizer. RECIPE as LILLIPUT's. A modulator's TARGET re-patches its lead.
//   ATOMSMASH    (SOURCE's sixth choice) our GlitchScaper channel: a two-layer Euclidean sequencer firing five envelopes
//                over a tone, noise or tape, a glitch, a comb and a filter. SHIFT + LEFT / RIGHT: the panel (SEQUENCE,
//                SOUND, GLITCH, MAKE); UP / DOWN a cell, LEFT / RIGHT change it; on an envelope ENTER steps its shape.
//                X held: GlitchScaper's MAKE for the panel (GUIDED by MAKE's options); SHIFT + X held: a whole patch made
//                RANDOM; FUNC + X held: MINIMAL. RECIPE: a factory preset's channel (ENTER: it again, as it was).
//   Y            LIFEBLOOD with the six tracks as its inputs; BACK (L2) or F1 (lit amber) returns to the track.
//   FUNC + bottom-middle  the MIXER: LEVEL, MUTE and SOLO per track, as the TRACKER's.
//   Bottom-middle  SNAPSHOTS (tap loads, hold stores); SHIFT + bottom-middle SESSIONS (tap loads,
//                hold saves, ENTER: SESSION SETTINGS: KEY (ROOT, SCALE, TEMPO), DELAY, REVERB).
#include "core.hpp"
#include "granola.hpp"
#include "lifeblood.hpp"
#include <algorithm>
#include <cctype>
#include <cmath>
namespace amalthea {

void Editor::openGranola() {
  static uint64_t births = 0;
  if (!granola) {   // a blank session: a random root and scale, and a random TEMPO (ATOMSMASH's)
    granola = std::make_shared<GranolaState>(); granola->born = ++births;
    uint32_t s = project.seed ^ 0x3c6ef372u;
    if (entropy) s ^= randomNext(entropy);
    if (!s) s = 1;
    granola->root = int(randomNext(s) % 12u); granola->scale = int(randomNext(s) % uint32_t(Scales)); granola->keySet = true;
    granola->tempo = std::clamp(blankTempo(s), GranolaTempoMin, GranolaTempoMax);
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
  // ---- PERFORMANCE: B held (on the track, its settings or the LFOs). On: everything may be changed, for
  // now. Off: the machine returns to how it was when PERF began; the tracks keep playing (or not).
  if (a == Action::LockParams) {
    if (page != Page::GranolaTrack && page != Page::GranolaSettings && page != Page::GranolaLfo) return;
    if (!g.perf) { granolaPerfStart(g, granolaLifeblood.get()); plain("PERFORMANCE ON", 1000); }
    else {
      granolaPerfEnd(g, granolaLifeblood.get());
      if (granolaLifeblood) { granolaLifeblood->network.generation = ++lbGeneration; if (!granolaLifeblood->network.live(lbVertex)) lbVertex = LifebloodOut; }
      g.lfoEdit = false; g.mixerEdit = false;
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
  // ---- leaving LIFEBLOOD (and the other pages) for the track
  if (a == Action::Back || a == Action::Home) {
    if (page == Page::GranolaTrack && t.weasel && g.wslPatch) { g.wslPatch = false; revision++; return; }   // (WEASEL's PATCH closes first)
    // (The Brick has no CANCEL: BACK does its work.) The picker's samples go up to the folders first, the
    // MIXER's edit ends first.
    if (a == Action::Back && page == Page::GranolaPicker && !g.pickFolder && !g.shelves.empty()) {
      if (!g.auditionPath.empty()) { g.auditionPath.clear(); ++g.audition; }
      g.pickFolder = true; revision++; return;
    }
    if (a == Action::Back && page == Page::GranolaMixer && g.mixerEdit) { g.mixerEdit = false; revision++; return; }
    if (page == Page::GranolaMixer) g.mixerEdit = false;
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
  if (a == Action::Mixer) {   // FUNC + bottom-middle: the MIXER (the TRACKER's); again, the track
    const bool open = page == Page::GranolaMixer;
    toTrack(); g.mixerEdit = false;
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
      if (granolaSettingRows(t, tab, rows) > 0) break;
    }
    g.setting = rows[0];
    revision++;
    return;
  }
  if ((a == Action::PrevTrack || a == Action::NextTrack) && page != Page::GranolaSessionSettings && page != Page::GranolaLfo) {
    if (page == Page::GranolaPicker || page == Page::GranolaSnapshots || page == Page::GranolaSessions) return;
    g.selected = (g.selected + (a == Action::NextTrack ? 1 : GranolaTracks - 1)) % GranolaTracks;
    g.mixerEdit = false;
    say("TRACK " + std::to_string(g.selected + 1), g.track[size_t(g.selected)].name.empty() ? "EMPTY" : g.track[size_t(g.selected)].name);
    revision++;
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
  // ---- the MIXER: a strip per track (LEVEL, MUTE, SOLO), worked as the TRACKER's. LEFT / RIGHT choose
  // the track (it is the selected one), UP / DOWN the row; ENTER edits it: UP / DOWN move LEVEL (SHIFT:
  // ten times further), any direction turns MUTE or SOLO; CANCEL ends the edit, then leaves.
  if (page == Page::GranolaMixer) {
    if (a == Action::TrackSettings || a == Action::ColumnSettings || a == Action::LockFxLfos) { page = Page::GranolaTrack; g.mixerEdit = false; }   // B, A: their pages
    else {
      const bool arrow = a == Action::Up || a == Action::Down || a == Action::Left || a == Action::Right;
      if (a == Action::Cancel) { if (g.mixerEdit) g.mixerEdit = false; else toTrack(); }
      else if (a == Action::Enter) g.mixerEdit = !g.mixerEdit;
      else if (g.mixerEdit && arrow) {
        if (g.mixerField == 0) {
          if (a == Action::Up || a == Action::Down) {
            auto &v = t.value[GLevel];
            v = std::clamp(std::round((v + (a == Action::Up ? 1 : -1) * (shift ? .1f : .01f)) * 100) / 100, 0.f, 1.f);
            changed();
          }
        } else { bool &b = g.mixerField == 1 ? t.mute : t.solo; b = !b; changed(); }
      } else if (a == Action::Left || a == Action::Right) g.selected = (g.selected + (a == Action::Right ? 1 : GranolaTracks - 1)) % GranolaTracks;
      else if (a == Action::Up || a == Action::Down) g.mixerField = (g.mixerField + (a == Action::Down ? 1 : 2)) % 3;
      revision++;
      return;
    }
  }
  // ---- SESSION SETTINGS: KEY, DELAY, REVERB (F1 / F2)
  if (page == Page::GranolaSessionSettings) {
    if (a == Action::Cancel || a == Action::Enter || a == Action::TrackSettings) { toTrack(); return; }
    if (a == Action::PrevTrack || a == Action::NextTrack) { const int tabs = granolaSettingsTabCount(g); g.settingsTab = (g.settingsTab + (a == Action::NextTrack ? 1 : tabs - 1)) % tabs; g.settingsField = 0; return; }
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
      g.loadPath = g.shelves[size_t(g.shelf)].entries[size_t(g.entry)].path; g.loadTrack = g.selected; ++g.load;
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
      changed(); return;
    }
    auto &l = t.lfo[size_t(g.lfoRow / 3)];
    switch (g.lfoRow % 3) {
    case 0: l.shape = uint8_t((l.shape + d + GranolaLfoShapes) % GranolaLfoShapes); break;
    case 1: l.rate = std::clamp(l.rate * std::pow(shift ? 1.8f : 1.06f, float(d)), GranolaRateMin, GranolaRateMax); break;
    case 2: l.phase = std::round((l.phase + d * (shift ? .25f : .05f)) * 20) / 20; l.phase -= std::floor(l.phase); break;
    }
    changed(); return;
  }
  // ---- FUNC (the rear button) + X held, on any track: a variation of what it plays, inside its recipe
  if (a == Action::RandomizeColumn && shift2 && !shift && (page == Page::GranolaTrack || page == Page::GranolaSettings)) {
    granolaVary(t, fresh(0x7feb352du), granolaAtomTempo(g));
    changed();
    say(t.atom || t.holos || t.weasel || t.lilliput || t.synth ? t.name : t.mangling() ? "MANGLE" : "CLOUD", "VARIATION");
    return;
  }
  // ---- SHIFT + X held, anywhere on a SYNTH track: a new sound (any recipe) and a new line
  if (a == Action::RandomizeColumn && shift && t.synth && (page == Page::GranolaTrack || page == Page::GranolaSettings)) {
    granolaDrawSynthSound(t.syn, -1, fresh(2654435761u));
    granolaDrawSynthLine(t.syn, fresh(40503u));
    resynth();
    plain("NEW SYNTH", 900);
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
    if (g.setting == GsMode && t.synth) {   // a SYNTH track: GRAINS, BALLSY or FUGITIVE (a box or a fugue never drawn is drawn now)
      if (a != Action::Left && a != Action::Right && a != Action::Enter) return;
      const int now = t.fugitive ? 2 : t.ballsy ? 1 : 0, to = (now + (a == Action::Left ? 2 : 1)) % 3;
      t.ballsy = to == 1; t.fugitive = to == 2;
      if (t.ballsy && !t.ballsySeed) { uint32_t seed = fresh(0x165667b1u); granolaRandomizeBallsy(t, seed); }
      if (t.fugitive && !t.fugitiveSeed) { uint32_t seed = fresh(0x1b873593u); granolaRandomizeFugitive(t, seed); }
      g.param = granolaCellParam(granolaCellOf(g.param), t.play());
      changed();
      say("MODE", t.fugitive ? "FUGITIVE" : t.ballsy ? "BALLSY" : "GRAINS");
      return;
    }
    if (g.setting == GsMode) {   // GRAINS or MANGLER (a mangle never drawn is drawn now)
      if (a != Action::Left && a != Action::Right && a != Action::Enter) return;
      t.mangler = !t.mangler;
      if (t.mangler && !t.mangleSeed) { uint32_t seed = fresh(0x27d4eb2fu); granolaRandomizeMangler(t, seed); g.heads[size_t(g.selected)]++; }
      g.param = granolaCellParam(granolaCellOf(g.param), t.play());
      changed();
      say("MODE", t.mangler ? "MANGLER" : "GRAINS");
      return;
    }
    if (g.setting == GsEngine) {   // the SYNTH's ENGINE: HYBRID or RINGS (a recipe of it drawn from the same seed)
      if (a != Action::Left && a != Action::Right && a != Action::Enter) return;
      granolaSetSynthEngine(t.syn, (t.syn.engine + (a == Action::Left ? GranolaSynthEngines - 1 : 1)) % GranolaSynthEngines);
      resynth();
      say(granolaSynthEngineName(t.syn.engine), granolaSynthRecipeName(t.syn));
      return;
    }
    if (g.setting == GsSource) {   // SAMPLE, SYNTH, LILLIPUT, WEASEL, HOLOS or ATOMSMASH (one never drawn is drawn now)
      if (a != Action::Left && a != Action::Right && a != Action::Enter) return;
      const int to = ((t.atom ? 5 : t.holos ? 4 : t.weasel ? 3 : t.lilliput ? 2 : t.synth ? 1 : 0) + (a == Action::Left ? 5 : 1)) % 6;
      t.synth = to == 1;
      t.lilliput = to == 2;
      t.weasel = to == 3;
      t.holos = to == 4;
      t.atom = to == 5;
      if (t.atom) {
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
        if (!t.syn.seed) { granolaDrawSynthSound(t.syn, -1, fresh(2654435761u)); granolaDrawSynthLine(t.syn, fresh(40503u)); }
        resynth();
      } else {
        t.name.clear();
        if (!t.path.empty()) { auto n = t.path.substr(t.path.find_last_of('/') + 1); n = n.substr(0, n.find_last_of('.')); for (auto &ch : n) ch = char(std::toupper((unsigned char)ch)); t.name = n; }
        t.steps.clear(); t.stepTicks = 0;
        changed();
      }
      say("SOURCE", t.atom ? "ATOMSMASH" : t.holos ? "HOLOS" : t.weasel ? "WEASEL" : t.lilliput ? "LILLIPUT" : t.synth ? "SYNTH" : "SAMPLE");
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
    if (g.setting == GsSample && t.synth) {   // the recipe: LEFT / RIGHT another, ENTER the same one drawn again
      if (a == Action::Left || a == Action::Right) granolaStepSynthRecipe(t.syn, a == Action::Right ? 1 : -1);
      else if (a == Action::Enter) { granolaDrawSynthSound(t.syn, t.syn.recipe, fresh(2654435761u)); granolaDrawSynthLine(t.syn, fresh(40503u)); }
      else return;
      resynth();
      say("SYNTH", granolaSynthRecipeName(t.syn));
      return;
    }
    if (g.setting == GsSample || g.setting == GsTape) {   // the picker (WEASEL's TAPE: the sample its REELS read)
      if (a == Action::Enter || a == Action::Right) {
        page = Page::GranolaPicker; ++g.browse;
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
    if (!d) return;
    const int big = shift ? 10 : 1;
    auto percent = [](float v) { return std::to_string(int(std::lround(v * 100))) + "%"; };
    switch (g.setting) {
    case GsTune: t.tune = std::clamp(t.tune + d * (shift ? 12 : 1), -24, 24); say("TUNE", (t.tune > 0 ? "+" : "") + std::to_string(t.tune)); break;
    case GsFine: t.fine = std::clamp(t.fine + d * big, -50, 50); say("FINE", (t.fine > 0 ? "+" : "") + std::to_string(t.fine) + " CENTS"); break;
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
    if (a == Action::Enter) {   // another module of its kind in its place
      granolaHolSwap(t, unit, fresh(0x1d872b41u));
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
    if (a == Action::Enter && granolaAtomShape(t.atm, c, shift ? -1 : 1)) {   // an envelope: its next shape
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
  // ---- the TRACK page of a WEASEL track: the modules (SHIFT + the cross), the chosen module's cells; ENTER the PATCH
  if (t.weasel) {
    auto &mod = g.wslModule[size_t(g.selected)];
    if (mod >= WSL_MODULES) mod = 0;
    int list[16];const int count = std::max(1, wsl_module_params(mod, list));
    auto &cell = g.wslCell[mod];
    if (cell >= count) cell = 0;
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    if (a == Action::Enter) {   // the PATCH: opened on a source of the chosen module, where it has one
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
  const bool mangling = t.mangling(), bouncing = t.bouncing(), fleeing = t.fleeing();
  const int play = t.play();
  if (a == Action::RandomizeColumn) {   // X held
    uint32_t seed = project.seed ^ uint32_t(g.revision * 0x9e3779b9u) ^ uint32_t(g.selected * 7919);
    if (entropy) seed ^= randomNext(entropy);
    if (!seed) seed = 1;
    if (fleeing) granolaRandomizeFugitive(t, seed); else if (bouncing) granolaRandomizeBallsy(t, seed); else if (mangling) granolaRandomizeMangler(t, seed); else granolaRandomize(t, seed);
    g.heads[size_t(g.selected)]++;   // the playhead (MANGLER: the loop) jumps to the new POSITION; the balls are thrown again; the heads start the subject
    changed(); plain(fleeing ? "NEW FUGUE" : bouncing ? "NEW BALLS" : mangling ? "NEW MANGLE" : "NEW CLOUD", 900);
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
} // namespace amalthea
