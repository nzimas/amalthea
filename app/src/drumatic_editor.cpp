// DRUMATIC's controls (docs/DRUMATIC.md).
//   ENGINE       each row plays its own drum machine: HOLOS (a rack), BDSM (a Metal Fetishist), GLEETCH (an Ephemere
//                part) or NEURAL (a whole Axon 3: seven neurons, seven voices): ROW SETTINGS, SOUND, first.
//   ROW page     NEURAL: the network beside the selected neuron's panel: SHIFT + LEFT / RIGHT a section, SHIFT + UP /
//                DOWN the neuron; on NETWORK, UP / DOWN the neuron a connection goes to, RIGHT connects it (it listens
//                to the selected one), LEFT cuts it, ENTER toggles; elsewhere UP / DOWN a control, LEFT / RIGHT turn it,
//                ENTER strikes the neuron's voice.
//   ROW page     BDSM and GLEETCH: the selected row's panel: SHIFT + arrows a section, UP / DOWN a control, LEFT / RIGHT
//                turn it; ENTER is the TRIGGER button. GLEETCH: FUNC + LEFT / RIGHT sets the knob's RANDOM range.
//   ROW page     HOLOS: the selected row's rack: SHIFT + LEFT / RIGHT a module along the rack's row, SHIFT + UP / DOWN the other
//                row of the rack; UP / DOWN a knob, LEFT / RIGHT turn it (SHIFT: five times further). ENTER: another
//                module of its kind in its place. F1 / F2 change row. PLAY starts and stops this row; SHIFT + PLAY all.
//   X held       a new rhythm for the row (its SEQ drawn anew).
//   SHIFT + X held  a new patch: a whole row from any drum recipe.
//   FUNC + X held   a sharp variation in the row's tone (its rhythm kept). The popup says VARIATION.
//   A            the LFO page (LFOS, MATRIX: F1 / F2), as GRANOLA's; X held there rolls the die. A held: LFOs off / on.
//   B            ROW SETTINGS: SOUND (RECIPE, TUNE, FILTER, CUTOFF, RESONANCE), RHYTHM (CLOCK, DIRECTION, LENGTH, SHIFT,
//                SWING: the TRACKER's track timing; a HOLOS row's FEEL: DENSITY, COMPLEXITY, RATCHETS, ENTER on or off) and MIX (LEVEL, PAN, WIDTH, DELAY, REVERB); SHIFT + F1 / F2 the tab.
//   Y            LIFEBLOOD over the eight rows; BACK returns to the row.
//   FUNC + bottom-middle  the MIXER (LEVEL, MUTE, SOLO).
//   Bottom-middle  SNAPSHOTS (tap recalls, hold stores); SHIFT + bottom-middle SESSIONS (tap loads, hold saves;
//                ENTER: SESSION SETTINGS: TEMPO, DELAY, REVERB, COMP).
#include "core.hpp"
#include "drumatic.hpp"
#include "lifeblood.hpp"
#include <utility>
#include <algorithm>
#include <cmath>
namespace amalthea {

void Editor::openDrumatic() {
  static uint64_t births = 0;
  if (!drumatic) {   // a blank session: one row, a random tempo (never under DrumaticBlankTempoMin), root and scale
    drumatic = std::make_shared<DrumaticState>(); drumatic->born = ++births; drumatic->rows = 1;
    uint32_t s = project.seed ^ 0x7f4a7c15u;
    if (entropy) s ^= randomNext(entropy);
    if (!s) s = 1;
    drumatic->tempo = DrumaticBlankTempoMin + int(randomNext(s) % uint32_t(DrumaticTempoMax - DrumaticBlankTempoMin + 1));
    drumatic->root = int(randomNext(s) % 12u); drumatic->scale = int(randomNext(s) % uint32_t(Scales));
  }
  if (!drumatic->kit) {
    uint32_t seed = project.seed ^ 0xd2a7a71cu;
    if (entropy) seed ^= randomNext(entropy);
    drumaticDrawKit(*drumatic, seed ? seed : 1);
  }
  if (!drumaticLifeblood) {
    drumaticLifeblood = std::make_shared<LifebloodSession>();
    auto &n = drumaticLifeblood->network;
    uint32_t seed = drumaticLifeblood->seed;
    lifebloodSetInputs(n, DrumaticRows, 0xff, seed);
    drumaticLifeblood->seed = seed;
  }
  lifeblood = drumaticLifeblood;
  if (!lifeblood->network.generation) lifeblood->network.generation = ++lbGeneration;
  lbInputs = DrumaticRows;
  drumaticMode = true;
  page = Page::DrumaticRow;
  drumatic->playAll(false);
  ++drumatic->revision;
}

void Editor::drumaticAction(Action a) {
  if (!drumatic) openDrumatic();
  auto &g = *drumatic;
  auto &r = g.row[size_t(g.selected)];
  auto say = [&](const std::string &name, const std::string &value) { notice = name; noticeDetail = value; noticeMs = 900; noticeDetailSerial = ++noticeSerial; };
  auto plain = [&](const std::string &text, int ms = 1300) { notice = text; noticeDetail.clear(); noticeMs = ms; ++noticeSerial; };
  auto changed = [&] { ++g.revision; revision++; };
  auto fresh = [&](uint32_t salt) {
    uint32_t seed = project.seed ^ uint32_t(g.revision * 0x9e3779b9u) ^ uint32_t((g.selected + 1) * salt);
    if (entropy) seed ^= randomNext(entropy);
    return seed ? seed : 1u;
  };
  auto toRow = [&] { page = Page::DrumaticRow; };
  const std::string rowName = "ROW " + std::to_string(g.selected + 1);
  // ---- PERFORMANCE: FUNC + B on or off; while on, the main loop sends X, A, B, Y pressed and let go
  if (a == Action::TrackSettings && shift2 && !shift) {
    g.perf = !g.perf; g.pad.fill(false); changed();
    plain(g.perf ? "PERFORMANCE ON" : "PERFORMANCE OFF", 1000);
    return;
  }
  if (a >= Action::PerfXDown && a <= Action::PerfYUp) {
    const int i = int(a) - int(Action::PerfXDown), pad = i / 2;
    const bool down = i % 2 == 0;
    if (down && !g.perf) return;
    if (g.pad[size_t(pad)] == down) return;
    g.pad[size_t(pad)] = down;
    if (down && pad == DpX) g.shuffleSeed = fresh(0x51f15e5u);
    if (down && pad == DpA) g.wobbleSeed = fresh(0x3b1a5e7u);
    if (down && pad == DpY) g.gateSeed = fresh(0x6a7e0001u);
    if (down && pad == DpB) g.freezeSeed = fresh(0xf4ee0001u);
    changed();
    return;
  }
  // SHIFT + B held: the selected module's values drawn anew (HOLOS: the rack unit, its kind kept; BDSM: the section)
  if (a == Action::LockParams) {
    if (page != Page::DrumaticRow) return;
    if (r.engine == DeNeural) {   // the section drawn anew: the network, the neuron, or a part of its voice
      const int section = std::clamp(int(g.neSection[size_t(g.selected)]), 0, NeuralSections - 1);
      neuralDrawSection(r.ne, g.neNeuron[size_t(g.selected)], section, fresh(0x2545f491u)); drumaticApplyFeel(r);   // (the row's FEEL kept)
      changed(); say(neuralSectionName(section), "RANDOM");
      return;
    }
    if (r.engine == DeByteme) {   // the section drawn anew: a new code, the sound, the bits, the STATES or the steps
      const int section = std::clamp(int(g.btSection[size_t(g.selected)]), 0, ByteSections - 1);
      byteDrawSection(r.bt, section, fresh(0x2545f491u)); drumaticApplyFeel(r);   // (the row's FEEL kept)
      changed(); say(byteSectionName(section), section == BsecCode ? byteCodeText(r.bt.code) : std::string("RANDOM"));
      return;
    }
    if (r.engine == DeBdsm) {
      const int section = std::clamp(int(g.bdSection[size_t(g.selected)]), 0, BdsmSections - 1);
      bdsmDrawSection(r.bd, section, fresh(0x2545f491u)); drumaticApplyFeel(r);   // (the row's FEEL kept)
      changed(); say(bdsmSectionName(section), "RANDOM");
      return;
    }
    if (r.engine == DeMorphine) {   // the part drawn anew (the row's FEEL kept)
      const int section = std::clamp(int(g.moSection[size_t(g.selected)]), 0, MorphineSections - 1);
      morphineDrawSection(r.mo, section, fresh(0x2545f491u)); drumaticApplyFeel(r);
      changed(); say(morphineSectionName(section), "RANDOM");
      return;
    }
    if (r.engine == DeThrifty) {   // the supply, or a voice, drawn anew (the row's FEEL kept)
      const int section = std::clamp(int(g.thSection[size_t(g.selected)]), 0, ThriftySections - 1);
      thriftyDrawSection(r.th, section, fresh(0x2545f491u)); drumaticApplyFeel(r);
      changed(); say(thriftySectionName(section), "RANDOM");
      return;
    }
    if (r.engine == DeMekanos) {   // the section drawn anew (the row's FEEL kept)
      const int section = std::clamp(int(g.mkSection[size_t(g.selected)]), 0, MekanosSections - 1);
      mekanosDrawSection(r.mk, section, fresh(0x2545f491u), g.selected); drumaticApplyFeel(r);
      changed(); say(mekanosSectionName(section), "RANDOM");
      return;
    }
    if (r.engine == DeGleetch) {   // Ephemere's die on the section
      const int section = std::clamp(int(g.glSection[size_t(g.selected)]), 0, GleetchSections - 1);
      const int16_t pulses = r.gl.v[GpPulses], accents = r.gl.v[GpAccents];
      gleetchDrawSection(r.gl, section, fresh(0x2545f491u)); drumaticApplyFeel(r);   // (the row's FEEL kept)
      if (section != GsecRhythm) { r.gl.v[GpPulses] = pulses; r.gl.v[GpAccents] = accents; }   // (a sound drawn anew: the rhythm as it was, a pulse more or fewer than DENSITY's count too)
      changed(); say(gleetchSectionName(section), "RANDOM");
      return;
    }
    const int unit = g.holPanel[size_t(g.selected)];
    if (unit >= HolosUnits || r.hol.unit[size_t(unit)].kind == HkNone) { plain("NOTHING TO DRAW", 700); return; }
    const HolosPatch was = r.hol;
    holosDrawValues(r.hol, unit, fresh(0x2545f491u));
    holosFixRows(r.hol, g.selected);
    if (unit == HuSeq) drumaticApplyFeel(r);
    drumaticHolChanged(r, was);
    changed(); say(holosKindName(r.hol.unit[size_t(unit)].kind, r.hol.unit[size_t(unit)].sub), "RANDOM");
    return;
  }
  if (a == Action::ShiftDown || a == Action::ShiftUp) { shift = a == Action::ShiftDown; revision++; return; }
  if (a == Action::Shift2Down || a == Action::Shift2Up) { shift2 = a == Action::Shift2Down; return; }
  if (a == Action::Back || a == Action::Home) {
    if (inLifeblood()) { page = page == Page::LifebloodField ? Page::DrumaticRow : Page::LifebloodField; return; }
    toRow(); return;
  }
  if (a == Action::Play) {
    if (shift) { const bool on = !g.anyPlaying(); g.playAll(on); plain(on ? "PLAY ALL" : "STOP ALL", 700); }
    else { r.playing = !r.playing; plain(r.playing ? "PLAY " + std::to_string(g.selected + 1) : "STOP " + std::to_string(g.selected + 1), 700); }
    changed();
    return;
  }
  if (a == Action::Mixer) {
    const bool open = page == Page::DrumaticMixer;
    toRow(); g.mixerEdit = false;
    if (!open) page = Page::DrumaticMixer;
    revision++;
    return;
  }
  if (a == Action::Master) {   // Y: LIFEBLOOD over the eight rows
    if (!g.lifeblood) { g.lifeblood = true; changed(); }
    page = Page::LifebloodField; lbVertex = LifebloodTrackBase;
    return;
  }
  // ROW SETTINGS' tabs: SHIFT + F1 / F2
  if (shift && page == Page::DrumaticSettings && (a == Action::PrevTrack || a == Action::NextTrack)) {
    const int n = drumaticRowTabsOf(r.engine), at = std::max(0, drumaticRowTabPlace(r.engine, drumaticRowTab(g.setting)));
    g.setting = drumaticRowTabFirst(drumaticRowTabShown(r.engine, (at + (a == Action::NextTrack ? 1 : n - 1)) % n));
    revision++;
    return;
  }
  if ((a == Action::PrevTrack || a == Action::NextTrack) && page != Page::DrumaticSessionSettings && page != Page::DrumaticLfo
      && page != Page::DrumaticSnapshots && page != Page::DrumaticSessions) {
    // the rows shown, then the + (while there are fewer than eight)
    const int stops = g.rows + (g.rows < DrumaticRows ? 1 : 0), at = g.plus ? g.rows : g.selected;
    const int next = (at + (a == Action::NextTrack ? 1 : stops - 1)) % stops;
    g.mixerEdit = false;
    g.plus = next >= g.rows;
    if (g.plus) { notice.clear(); revision++; return; }
    g.selected = next;
    say("ROW " + std::to_string(g.selected + 1), drumaticRowName(g.row[size_t(g.selected)]));
    revision++;
    return;
  }
  // the + : ENTER adds the next row (the kit's), selected
  if (g.plus && a == Action::Enter) {
    if (drumaticAddRow(g)) { changed(); say("ROW " + std::to_string(g.selected + 1), drumaticRowName(g.row[size_t(g.selected)])); }
    g.plus = false;
    return;
  }
  if (g.plus && a != Action::ShiftDown && a != Action::ShiftUp && a != Action::Shift2Down && a != Action::Shift2Up) { g.plus = false; revision++; }
  // ---- SNAPSHOTS and SESSIONS
  if (a == Action::Patterns) { if (page == Page::DrumaticSnapshots) toRow(); else { toRow(); page = Page::DrumaticSnapshots; } return; }
  if (a == Action::Session) { if (page == Page::DrumaticSessions) toRow(); else { toRow(); page = Page::DrumaticSessions; } return; }
  if (page == Page::DrumaticSnapshots || page == Page::DrumaticSessions) {
    const bool snapshots = page == Page::DrumaticSnapshots;
    int &slot = snapshots ? g.snapshotSlot : g.sessionSlot;
    const int count = snapshots ? DrumaticSnapshots : DrumaticSessionSlots;
    // SESSIONS: + above the slots; ENTER there clears DRUMATIC to a blank slate, as after a restart
    if (!snapshots && g.sessionNew) {
      if (a == Action::Down || a == Action::Left || a == Action::Right) { g.sessionNew = false; revision++; }
      else if (a == Action::Cancel || a == Action::TrackSettings) { g.sessionNew = false; toRow(); }
      else if (a == Action::Enter) {
        drumatic.reset(); drumaticLifeblood.reset(); openDrumatic();
        if (!drumaticLifeblood->network.live(lbVertex)) lbVertex = LifebloodOut;
        revision++; plain("NEW SESSION", 1000);
      }
      return;
    }
    if (!snapshots && a == Action::Up && slot < 8) { g.sessionNew = true; revision++; return; }
    if (a == Action::Left) slot = (slot + count - 1) % count;
    if (a == Action::Right) slot = (slot + 1) % count;
    if (a == Action::Up) slot = (slot + count - 8) % count;
    if (a == Action::Down) slot = (slot + 8) % count;
    if (a == Action::Cancel || a == Action::TrackSettings) { toRow(); return; }
    if (a == Action::Enter) { page = Page::DrumaticSessionSettings; g.settingsTab = DtTempo; g.settingsField = 0; return; }
    if (snapshots && a == Action::SavePattern) {
      drumaticStoreSnapshot(g, slot, drumaticLifeblood.get());
      g.snapshots[size_t(slot)].bypass = lbBypass;
      g.activeSnapshot = slot;
      plain("SNAPSHOT " + std::to_string(slot + 1) + " STORED", 1200);
    }
    if (snapshots && a == Action::LoadPattern) {
      if (!g.stored[size_t(slot)]) { plain("EMPTY SNAPSHOT"); return; }
      drumaticRecallSnapshot(g, slot, drumaticLifeblood.get());
      lbBypass = std::as_const(g.snapshots)[size_t(slot)].bypass;
      if (drumaticLifeblood) {
        drumaticLifeblood->network.generation = ++lbGeneration;
        if (!drumaticLifeblood->network.live(lbVertex)) lbVertex = LifebloodOut;
      }
      revision++;
      plain("SNAPSHOT " + std::to_string(slot + 1), 1000);
    }
    if (!snapshots && a == Action::LoadSession) g.sessionRequest = 1;
    if (!snapshots && a == Action::SaveSession) g.sessionRequest = 2;
    return;
  }
  // ---- the MIXER: a strip per row (LEVEL, MUTE, SOLO), as GRANOLA's
  if (page == Page::DrumaticMixer) {
    if (a == Action::TrackSettings || a == Action::ColumnSettings || a == Action::LockFxLfos) { page = Page::DrumaticRow; g.mixerEdit = false; }
    else {
      const bool arrow = a == Action::Up || a == Action::Down || a == Action::Left || a == Action::Right;
      if (a == Action::Cancel) { if (g.mixerEdit) g.mixerEdit = false; else toRow(); }
      else if (a == Action::Enter) g.mixerEdit = !g.mixerEdit;
      else if (g.mixerEdit && arrow) {
        if (g.mixerField == 0) {
          if (a == Action::Up || a == Action::Down) {
            auto &v = r.value[GLevel];
            v = std::clamp(std::round((v + (a == Action::Up ? 1 : -1) * (shift ? .1f : .01f)) * 100) / 100, 0.f, 1.f);
            changed();
          }
        } else { bool &b = g.mixerField == 1 ? r.mute : r.solo; b = !b; changed(); }
      } else if (a == Action::Left || a == Action::Right) g.selected = (g.selected + (a == Action::Right ? 1 : g.rows - 1)) % g.rows;
      else if (a == Action::Up || a == Action::Down) g.mixerField = (g.mixerField + (a == Action::Down ? 1 : 2)) % 3;
      revision++;
      return;
    }
  }
  // ---- SESSION SETTINGS: TEMPO, DELAY, REVERB, COMP (F1 / F2)
  if (page == Page::DrumaticSessionSettings) {
    if (a == Action::Cancel || a == Action::Enter || a == Action::TrackSettings) { toRow(); return; }
    if (a == Action::PrevTrack || a == Action::NextTrack) { g.settingsTab = (g.settingsTab + (a == Action::NextTrack ? 1 : DrumaticSettingsTabs - 1)) % DrumaticSettingsTabs; g.settingsField = 0; return; }
    if (g.settingsTab == DtSpeakers) { bool moved = false; if (speakersAction(g.speakers, g.settingsField, a, moved) && moved) changed(); return; }
    const int fields = drumaticSettingsFields(g.settingsTab);
    if (a == Action::Up) { g.settingsField = (g.settingsField + fields - 1) % fields; return; }
    if (a == Action::Down) { g.settingsField = (g.settingsField + 1) % fields; return; }
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    if (!d) return;
    drumaticSettingsStep(g, g.settingsTab, g.settingsField, d, shift);
    say(drumaticSettingsFieldName(g.settingsTab, g.settingsField), drumaticSettingsValue(g, g.settingsTab, g.settingsField));
    changed();
    return;
  }
  // ---- the LFO page (A)
  auto rollLfos = [&] { uint32_t seed = fresh(0x85ebca6bu); granolaRandomizeLfos(r, seed); drumaticSyncLfos(r); changed(); };
  if (a == Action::LockFxLfos) {
    if (!r.hasLfos()) { plain("NO LFOS", 900); return; }
    r.lfoOff = !r.lfoOff; changed(); g.lfoEdit = false;
    plain(r.lfoOff ? "LFOS OFF" : "LFOS ON", 900);
    return;
  }
  if (a == Action::ColumnSettings) {
    if (page == Page::DrumaticLfo) toRow();
    else { toRow(); page = Page::DrumaticLfo; g.lfoEdit = false; if (g.lfoRow < -1) g.lfoRow = 0; }
    revision++;
    return;
  }
  if (page == Page::DrumaticLfo) {
    const bool matrix = g.lfoTab == 1;
    const int rows = matrix ? GranolaDests : GranolaLfos * 3;
    if (a == Action::Cancel || a == Action::TrackSettings) { if (g.lfoEdit && a == Action::Cancel) { g.lfoEdit = false; revision++; return; } toRow(); return; }
    if (a == Action::PrevTrack || a == Action::NextTrack) { g.lfoTab = 1 - g.lfoTab; g.lfoRow = std::min(g.lfoRow, (g.lfoTab ? GranolaDests : GranolaLfos * 3) - 1); g.lfoEdit = false; revision++; return; }
    if (a == Action::RandomizeColumn) {   // X held: this tab alone (the die, row -1, still draws both)
      uint32_t seed = fresh(matrix ? 0x165667b1u : 0x27d4eb2fu);
      if (matrix) granolaRandomizeMatrix(r, seed); else { granolaRandomizeLfoShapes(r, seed); drumaticSyncLfos(r); }
      changed(); plain(matrix ? "NEW MATRIX" : "NEW LFOS", 900);
      return;
    }
    if (a == Action::Up || a == Action::Down) { g.lfoEdit = false; g.lfoRow = (g.lfoRow + 1 + (a == Action::Down ? 1 : rows)) % (rows + 1) - 1; revision++; return; }
    if (a == Action::Enter) { if (g.lfoRow < 0) { rollLfos(); return; } if (matrix) { g.lfoEdit = !g.lfoEdit; revision++; } return; }
    if (a != Action::Left && a != Action::Right) return;
    const int d = a == Action::Right ? 1 : -1;
    if (g.lfoRow < 0) return;
    if (matrix) {
      if (!g.lfoEdit) { g.lfoColumn = (g.lfoColumn + d + GranolaLfos) % GranolaLfos; revision++; return; }
      auto &cell = r.mod[size_t(g.lfoRow)][size_t(g.lfoColumn)];
      cell = int8_t(std::clamp(int(cell) + d * (shift ? 25 : 5), -100, 100));
      changed(); return;
    }
    auto &l = r.lfo[size_t(g.lfoRow / 3)];
    switch (g.lfoRow % 3) {
    case 0: l.shape = uint8_t((l.shape + d + GranolaLfoShapes) % GranolaLfoShapes); break;
    case 1: { auto &dv = r.lfoDiv[size_t(g.lfoRow / 3)]; dv = uint8_t(std::clamp(int(dv) + d * (shift ? 3 : 1), 0, HolosSyncDivisions - 1)); break; }   // (a division of the tempo)
    case 2: l.phase = std::round((l.phase + d * (shift ? .25f : .05f)) * 20) / 20; l.phase -= std::floor(l.phase); break;
    }
    changed(); return;
  }
  // ---- the three X gestures, on the ROW page or its settings
  if (a == Action::RandomizeColumn && (page == Page::DrumaticRow || page == Page::DrumaticSettings)) {
    if (shift2 && !shift) { drumaticVary(g, g.selected, fresh(0x7feb352du)); changed(); say(drumaticRowName(r), "VARIATION"); return; }
    if (shift) { drumaticDrawRow(g, g.selected, fresh(0x6b43a9b5u), -1); changed(); say(rowName, drumaticRowName(r)); return; }
    drumaticDrawRhythm(g, g.selected, fresh(0x0b4e2f17u)); changed(); say(rowName, "NEW RHYTHM"); return;
  }
  // ---- ROW SETTINGS (B)
  if (a == Action::TrackSettings) { if (page == Page::DrumaticSettings) toRow(); else page = Page::DrumaticSettings; return; }
  if (page == Page::DrumaticSettings) {
    if (a == Action::Cancel) { toRow(); return; }
    if (drumaticRowTabPlace(r.engine, drumaticRowTab(g.setting)) < 0) g.setting = DsEngine;   // (ENGINE's tab gone with MEKANOS)
    const int tab = drumaticRowTab(g.setting), first = drumaticRowTabFirst(tab), count = drumaticRowTabCount(tab, r.engine);
    if (a == Action::Up || a == Action::Down) { g.setting = first + (g.setting - first + (a == Action::Down ? 1 : count - 1)) % count; revision++; return; }
    int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    if (a == Action::Enter && g.setting == DsRecipe) d = 0;
    if (a == Action::Enter && g.setting == DsRecipe) {   // ENTER on RECIPE: another row of the same recipe
      const int recipe = r.engine == DeBdsm ? (r.bd.seed ? int(r.bd.recipe) : -1) : r.engine == DeGleetch ? (r.gl.seed ? int(r.gl.recipe) : -1)
                       : r.engine == DeNeural ? (r.ne.seed ? int(r.ne.recipe) : -1) : r.engine == DeByteme ? (r.bt.seed ? int(r.bt.recipe) : -1)
                       : r.engine == DeMekanos ? (r.mk.seed ? int(r.mk.recipe) : -1) : r.engine == DeMorphine ? (r.mo.seed ? int(r.mo.recipe) : -1) : r.engine == DeThrifty ? (r.th.seed ? int(r.th.recipe) : -1) : r.hol.family == 1 ? int(r.hol.recipe) : -1;
      drumaticDrawRow(g, g.selected, fresh(0x2545f491u), recipe);
      changed(); say("RECIPE", drumaticRowName(r)); return;
    }
    if (a == Action::Enter && g.setting == DsRatchets) {   // ENTER on RATCHETS: on or off
      r.feel.ratchets = !r.feel.ratchets; drumaticApplyFeel(r);
      changed(); say("RATCHETS", drumaticSettingValue(r, g.setting, r.engine)); return;
    }
    if (!d) return;
    if (g.setting == DsEngine) {   // the row plays another drum machine (drawn now if it never played it)
      drumaticSetRowEngine(g, g.selected, (r.engine + d + DrumaticEngines) % DrumaticEngines, fresh(0x6d2b79f5u));
      if (r.engine == DeMekanos) drumaticMekanosTempo(g, fresh(0x1b873593u));
      changed(); say("ENGINE", drumaticEngineName(r.engine));
      return;
    }
    if (g.setting == DsOut) {   // OUT: the channels the row plays on (those the outputs play)
      r.out = uint8_t(trackOutStep(r.out, d, speakerMap.present));
      changed(); say("OUT", trackOutName(r.out)); return;
    }
    drumaticSettingStep(r, g.setting, d, shift, g.selected, fresh(0x3c6ef372u), r.engine);
    changed();
    say(drumaticSettingName(g.setting, r.engine), drumaticSettingValue(r, g.setting, r.engine));
    return;
  }
  // ---- the ROW page: BDSM's panel
  if (page != Page::DrumaticRow) return;
  // ---- the ROW page: NEURAL's: the network on the left, the neuron's sections on the right
  if (r.engine == DeNeural) {
    auto &section = g.neSection[size_t(g.selected)];auto &neuron = g.neNeuron[size_t(g.selected)];auto &target = g.neTarget[size_t(g.selected)];
    if (section >= NeuralSections) section = 0;
    if (neuron >= NeuralNeurons) neuron = 0;
    if (target >= NeuralNeurons || target == neuron) target = uint8_t((neuron + 1) % NeuralNeurons);
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    if (shift && d) { section = uint8_t((section + d + NeuralSections) % NeuralSections); plain(neuralSectionName(section), 600); revision++; return; }
    if (shift && (a == Action::Up || a == Action::Down)) {   // the neuron (and its voice)
      neuron = uint8_t((neuron + (a == Action::Down ? 1 : NeuralNeurons - 1)) % NeuralNeurons);
      if (target == neuron) target = uint8_t((neuron + 1) % NeuralNeurons);
      say("NEURON " + std::to_string(neuron + 1), neuralRoleName(r.ne.role[neuron]));
      return;
    }
    if (section == NsecNetwork) {   // the wiring: the target, and whether it listens to the selected neuron
      if (a == Action::Up || a == Action::Down) {
        do target = uint8_t((target + (a == Action::Down ? 1 : NeuralNeurons - 1)) % NeuralNeurons); while (target == neuron);
        revision++; return;
      }
      const bool on = r.ne.to[neuron] >> target & 1;
      if (a == Action::Enter || (d > 0 && !on) || (d < 0 && on)) {
        if (!neuralToggle(r.ne, neuron, target)) { plain("NO LOOPS", 800); return; }
        changed();
        say(std::to_string(neuron + 1) + " > " + std::to_string(target + 1), (r.ne.to[neuron] >> target & 1) ? "CONNECTED" : "CUT");
      }
      return;
    }
    int list[12];const int count = neuralSectionControls(section, list);
    auto &cell = g.neCell[size_t(g.selected)][size_t(section)];
    if (cell >= count) cell = 0;
    if (a == Action::Enter) { ++r.bdTrigger; changed(); return; }   // the neuron's voice, struck
    if (a == Action::Up || a == Action::Down) { cell = uint8_t((cell + (a == Action::Down ? 1 : count - 1)) % count); revision++; return; }
    if (!d) return;
    const int k = list[cell];
    if (k >= NeuralNeuronControl) {
      neuralNeuronStep(r.ne, neuron, k - NeuralNeuronControl, d, false);
      changed(); say(neuralNeuronName(k - NeuralNeuronControl), neuralNeuronText(r.ne, neuron, k - NeuralNeuronControl));
    } else {
      neuralVoiceStep(r.ne, neuron, k, d, false);
      changed(); say(neuralVoiceName(k), neuralVoiceText(r.ne, neuron, k));
    }
    return;
  }
  // ---- the ROW page: BYTEME's: CODE (the twelve pads), SOUND, BITS, STATES, STEPS
  if (r.engine == DeByteme) {
    const size_t row = size_t(g.selected);
    auto &section = g.btSection[row];auto &pad = g.btPad[row];auto &state = g.btState[row];auto &step = g.btStep[row];
    if (section >= ByteSections) section = 0;
    if (pad >= BytePads) pad = 0;
    if (state >= ByteStates) state = 0;
    const int len = byteLength(r.bt);
    if (step >= len) step = 0;
    int list[12];const int count = byteSectionControls(section, list);
    auto &cell = g.btCell[row][size_t(section)];
    if (cell >= count) cell = 0;
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    if (a == Action::Enter) { ++r.bdTrigger; changed(); return; }   // the selected pad, struck
    if (shift && d) { section = uint8_t((section + d + ByteSections) % ByteSections); plain(byteSectionName(section), 600); revision++; return; }
    if (shift && (a == Action::Up || a == Action::Down)) {   // the pad, from any section
      pad = uint8_t((pad + (a == Action::Down ? 1 : BytePads - 1)) % BytePads);
      changed(); say("PAD " + std::to_string(pad + 1), byteAlgName(g.btThumbs[row].alg[pad] < 0 ? r.bt.v[YpAlg] : g.btThumbs[row].alg[pad])); return;
    }
    if (a == Action::Up || a == Action::Down) { cell = uint8_t((cell + (a == Action::Down ? 1 : count - 1)) % count); revision++; return; }
    if (!d) return;
    const int k = list[cell];
    auto &st = r.bt.step[step];
    switch (k) {
    case BcCode:
      if (d > 0) byteNextCode(r.bt, fresh(0x1b873593u));
      else if (!bytePrevCode(r.bt)) { plain("FIRST CODE", 700); return; }
      changed(); say("CODE", byteCodeText(r.bt.code)); return;
    case BcPad: pad = uint8_t((pad + d + BytePads) % BytePads); changed(); say("PAD", std::to_string(pad + 1)); return;
    case BcLock: byteToggleLock(r.bt, pad); changed(); say("PAD " + std::to_string(pad + 1), (r.bt.locked >> pad & 1) ? "LOCKED" : "FREE"); return;
    case BcState: state = uint8_t((state + d + ByteStates) % ByteStates); revision++; say("STATE", std::to_string(state + 1)); return;
    case BcStep: step = uint8_t((step + d + len) % len); revision++; say("STEP", std::to_string(step + 1)); return;
    case BcStepState:   // the step's own STATE (held on it whatever SOURCE says)
      st.state = int8_t((st.state + d + ByteStates) % ByteStates);
      if (r.bt.v[YpSource] != BsSteps) st.lock = true;
      changed(); say("STEP " + std::to_string(step + 1), "STATE " + std::to_string(st.state + 1)); return;
    case BcStepLock: st.lock = d > 0; changed(); say("STEP " + std::to_string(step + 1), st.lock ? "LOCKED" : "FREE"); return;
    case BcStepGlide: st.glide = d > 0; changed(); say("STEP " + std::to_string(step + 1), st.glide ? "GLIDE" : "SNAP"); return;
    default: break;
    }
    if (k >= BcStateParam) {
      byteStateStep(r.bt, state, k - BcStateParam, d, shift);
      changed(); say(byteStateName(k - BcStateParam), byteStateText(r.bt, state, k - BcStateParam)); return;
    }
    byteStep(r.bt, k, d, shift);
    changed(); say(byteParamName(k), byteParamText(r.bt, k));
    return;
  }
  if (r.engine == DeBdsm) {
    auto &section = g.bdSection[size_t(g.selected)];
    if (section >= BdsmSections) section = 0;
    int list[8];const int count = bdsmSectionControls(section, list);
    auto &cell = g.bdCell[size_t(g.selected)][size_t(section)];
    if (cell >= count) cell = 0;
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    if (a == Action::Enter) { ++r.bdTrigger; changed(); return; }   // the TRIGGER button
    if (shift && d) { section = uint8_t((section + d + BdsmSections) % BdsmSections); plain(bdsmSectionName(section), 600); revision++; return; }
    if (a == Action::Up || a == Action::Down) {
      if (shift) {   // the panel's other row of sections (OSCILLATOR .. EFFECT above, SEQUENCER and PATCH below)
        section = uint8_t(section >= 4 ? (section == 4 ? 0 : 2) : (section < 2 ? 4 : 5));
        plain(bdsmSectionName(section), 600); revision++; return;
      }
      cell = uint8_t((cell + (a == Action::Down ? 1 : count - 1)) % count); revision++; return;
    }
    if (!d) return;
    const int k = list[cell];
    bdsmStep(r.bd, k, d);
    changed();
    say(bdsmParamName(k), bdsmParamText(r.bd, k));
    return;
  }
  // ---- the ROW page: MEKANOS's panel: VOICE, ENVELOPE, LFO, CROSS above; RHYTHM, ROLLS, LOGIC below. FUNC held while
  // a lockable control turns (MODEL, NOTE, TIMBRE, COLOR, DECAY, PITCH DECAY): its value written into the step playing
  // (the ONO-SENDAI's REC); FUNC + ENTER: that control's locks gone from every step.
  if (r.engine == DeMekanos) {
    auto &section = g.mkSection[size_t(g.selected)];
    if (section >= MekanosSections) section = 0;
    int list[8];const int count = mekanosSectionControls(section, list);
    auto &cell = g.mkCell[size_t(g.selected)][size_t(section)];
    if (cell >= count) cell = 0;
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    const int k = list[cell];
    if (a == Action::Enter && shift2) {
      if (!mekanosLockable(k)) { plain("NO LOCKS", 600); return; }
      const int gone = mekanosClearLocks(r.mk, k);
      changed(); say(mekanosParamName(k), gone ? "LOCKS CLEARED" : "NO LOCKS"); return;
    }
    if (a == Action::Enter) { ++r.bdTrigger; changed(); return; }   // the TRIGGER button
    if (shift && d) { section = uint8_t((section + d + MekanosSections) % MekanosSections); plain(mekanosSectionName(section), 600); revision++; return; }
    if (a == Action::Up || a == Action::Down) {
      if (shift) {   // the panel's other row of sections
        static const uint8_t other[MekanosSections] = {MsecRhythm, MsecRolls, MsecLogic, MsecLogic, MsecVoice, MsecEnv, MsecLfo};
        section = other[section]; plain(mekanosSectionName(section), 600); revision++; return;
      }
      cell = uint8_t((cell + (a == Action::Down ? 1 : count - 1)) % count); revision++; return;
    }
    if (!d) return;
    if (shift2 && mekanosLockable(k)) {   // REC: the step playing takes its own value, a turn from the one it plays (the row's knob kept)
      const int at = g.mkView[size_t(g.selected)].step;
      if (at < 0) { plain("NOT PLAYING", 600); return; }
      MekanosPatch t = r.mk;mekanosSet(t, k, mekanosLockValue(r.mk, at, k));mekanosStep(t, k, d, false);
      mekanosLock(r.mk, at, k, t.v[size_t(k)]);
      changed(); say(mekanosParamName(k) + std::string(" STEP ") + std::to_string(at + 1), mekanosParamText(t, k, g.selected)); return;
    }
    mekanosStep(r.mk, k, d, false);
    if (k == MpSteps) mekanosApplyFeel(r.mk, r.feel);   // (DENSITY: the same share)
    changed();
    say(mekanosParamName(k), mekanosParamText(r.mk, k, g.selected));
    return;
  }
  // ---- the ROW page: MORPHINE's panel: ten parts in two lines of five, the chosen one's controls beneath
  if (r.engine == DeMorphine) {
    auto &section = g.moSection[size_t(g.selected)];
    int list[MorphineCells];
    if (section >= MorphineSections || !morphineSectionControls(r.mo, section, list)) section = MsWave1;   // (the STRUCTURE changed: a part it has not)
    const int count = morphineSectionControls(r.mo, section, list);
    auto &cell = g.moCell[size_t(g.selected)][size_t(section)];
    if (cell >= count) cell = 0;
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0, k = list[cell];
    if (a == Action::Enter) { ++r.bdTrigger; changed(); return; }   // TRIGGER
    if (shift && d) { section = uint8_t(morphineSectionGo(r.mo, section, d)); plain(morphineSectionName(section), 600); revision++; return; }
    if (a == Action::Up || a == Action::Down) {
      if (shift) { section = uint8_t(morphineSectionOver(r.mo, section, a == Action::Down ? 1 : -1)); plain(morphineSectionName(section), 600); revision++; return; }
      cell = uint8_t((cell + (a == Action::Down ? 1 : count - 1)) % count); revision++; return;
    }
    if (!d) return;
    morphineStep(r.mo, k, d, false);
    if (k == MqSteps || k == MqClock) morphineApplyFeel(r.mo, r.feel);   // (DENSITY: the same share)
    changed();
    say(morphineParamName(k), morphineParamText(r.mo, k));
    return;
  }
  // ---- the ROW page: THRIFTY's panel: the SUPPLY and the five voices side by side, the chosen one's controls beneath
  if (r.engine == DeThrifty) {
    auto &section = g.thSection[size_t(g.selected)];
    if (section >= ThriftySections) section = 0;
    int list[ThriftyCells];const int count = thriftySectionControls(section, list);
    auto &cell = g.thCell[size_t(g.selected)][size_t(section)];
    if (cell >= count) cell = 0;
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0, k = list[cell];
    if (a == Action::Enter) { ++r.bdTrigger; changed(); return; }   // TRIGGER: the voice chosen (the audio is told which with it)
    if (shift && d) { section = uint8_t((section + d + ThriftySections) % ThriftySections); plain(thriftySectionName(section), 600); revision++; return; }
    if (a == Action::Up || a == Action::Down) {   // (SHIFT: a whole line of a voice's controls)
      const int by = shift && count > 5 ? 5 : 1;
      cell = uint8_t((cell + (a == Action::Down ? by : count - by)) % count); revision++; return;
    }
    if (!d) return;
    thriftyStep(r.th, k, d, false);
    if (k == TqClock || (thriftyParamVoice(k) >= 0 && thriftyParamKind(k) == TvSteps)) thriftyApplyFeel(r.th, r.feel);   // (DENSITY: the same share)
    changed();
    say(thriftyParamName(k), thriftyParamText(r.th, k));
    return;
  }
  // ---- the ROW page: GLEETCH's panel: OSC, FILTER, AMP ENV, PITCH ENV above; OUT, RHYTHM, GLITCH below
  if (r.engine == DeGleetch) {
    auto &section = g.glSection[size_t(g.selected)];
    if (section >= GleetchSections) section = 0;
    int list[8];const int count = gleetchSectionControls(r.gl, section, list);
    auto &cell = g.glCell[size_t(g.selected)][size_t(section)];
    if (cell >= count) cell = 0;
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    if (a == Action::Enter) { ++r.bdTrigger; changed(); return; }   // the TRIGGER button
    if (shift && d) { section = uint8_t((section + d + GleetchSections) % GleetchSections); plain(gleetchSectionName(section), 600); revision++; return; }
    if (a == Action::Up || a == Action::Down) {
      if (shift) {   // the panel's other row of sections
        static const uint8_t other[GleetchSections] = {GsecOut, GsecRhythm, GsecGlitch, GsecGlitch, GsecOsc, GsecFilter, GsecPitch};
        section = other[section]; plain(gleetchSectionName(section), 600); revision++; return;
      }
      cell = uint8_t((cell + (a == Action::Down ? 1 : count - 1)) % count); revision++; return;
    }
    if (!d) return;
    const int k = list[cell];
    if (shift2) {   // FUNC: the knob's RANDOM range
      if (!gleetchHasRange(k)) { plain("NO RANGE", 600); return; }
      gleetchStepRange(r.gl, k, d);
      changed();
      say(std::string(gleetchParamName(k)) + " RANGE", gleetchRangeText(r.gl, k));
      return;
    }
    gleetchStep(r.gl, k, d, false);
    if (k == GpTuned) {   // (HZ and NOTE show different knobs: the cursor stays on TUNED)
      int l2[8];const int n2 = gleetchSectionControls(r.gl, section, l2);
      cell = uint8_t(std::find(l2, l2 + n2, int(GpTuned)) - l2);
    }
    changed();
    say(gleetchParamName(k), gleetchParamText(r.gl, k));
    return;
  }
  // ---- the ROW page: the rack
  auto &row = g.holRow[size_t(g.selected)];auto &panel = g.holPanel[size_t(g.selected)];
  int list[16];int count = granolaHolosRowUnits(r.hol, row & 1, list);
  int at = int(std::find(list, list + count, int(panel)) - list);
  if (at >= count) { at = 0; panel = uint8_t(list[0]); }
  const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
  auto panelName = [&] { return panel < HolosUnits ? std::string(holosKindName(r.hol.unit[panel].kind, r.hol.unit[panel].sub)) : std::string(holosUnitName(panel)); };
  if (shift && (a == Action::Up || a == Action::Down)) {
    const float along = count > 1 ? at / float(count - 1) : 0.f;
    row = uint8_t(1 - (row & 1));
    count = granolaHolosRowUnits(r.hol, row, list);
    panel = uint8_t(list[std::clamp(int(std::lround(along * (count - 1))), 0, count - 1)]);
    plain(panelName(), 600); revision++; return;
  }
  if (shift && d) { panel = uint8_t(list[std::clamp(at + d, 0, count - 1)]); plain(panelName(), 600); revision++; return; }
  if (panel >= HolosUnits) return;   // MACROS and SCOPE: nothing to turn
  const int unit = panel;
  auto &mod = r.hol.unit[size_t(unit)];
  if (a == Action::Enter) {   // another module of its kind in its place
    const HolosPatch was = r.hol;
    holosSwap(r.hol, unit, fresh(0x1d872b41u));
    holosFixRows(r.hol, g.selected);
    if (unit == HuSeq) drumaticApplyFeel(r);
    drumaticHolChanged(r, was);
    changed();
    say(holosUnitName(unit), holosKindName(r.hol.unit[size_t(unit)].kind, r.hol.unit[size_t(unit)].sub));
    return;
  }
  int knobs[16];const int kn = std::max(1, holosShown(mod, knobs));
  auto &cell = g.holCell[size_t(g.selected)][size_t(unit)];
  if (cell >= kn) cell = 0;
  if (a == Action::Up || a == Action::Down) { cell = uint8_t((cell + (a == Action::Down ? 1 : kn - 1)) % kn); revision++; return; }
  if (!d) return;
  const int p = knobs[cell];
  if (holosIsMod(mod.kind) && p == HolosTargetParam) {
    int tl[160];const int tn = holosTargets(r.hol, unit, tl, 160);
    if (tn) { int i = int(std::find(tl, tl + tn, int(mod.v[HolosTargetParam])) - tl); i = i >= tn ? 0 : (i + d + tn) % tn; mod.v[HolosTargetParam] = int16_t(tl[i]); }
  } else {
    const int steps = holosParamSteps(mod, p);
    const HolosPatch was = r.hol;
    for (int k = 0; k < (shift && !steps ? 5 : 1); ++k) holosStep(mod, p, d);
    if ((mod.kind == HkFollow || mod.kind == HkLink) && p == 0 && mod.v[0] == g.selected) { holosStep(mod, p, d); holosFixRows(r.hol, g.selected); }   // (a row never listens to itself)
    if (!holosSameStructure(was, r.hol)) ++r.build;
  }
  changed();
  say(holosParamName(mod, p), granolaHolosValue(r.hol, unit, p));
}
} // namespace amalthea
