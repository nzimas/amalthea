// SPDX-License-Identifier: GPL-3.0-or-later
// VAULT's controls (docs/VAULT.md).
//   SHELF   LEFT / RIGHT a synthesizer, ENTER takes it.
//   PANEL   LEFT / RIGHT  a control.    UP / DOWN  moves it (held, it goes faster).    ENTER  a switch's next place.
//           ENTER on a control that is no switch: the same one of the next partial timbre (SYNCLAVIER II).
//           ENTER on ACXEL's SOUND A or B  the card's samples: LEFT / RIGHT a folder, UP / DOWN a sample, ENTER takes it apart, BACK leaves all as it was.
//           On a pin matrix UP / DOWN go on to the next row; ENTER puts a pin in: white, red, green, out again.
//           ENTER on a jack  a cable in hand: the arrows take it to an output, ENTER plugs it in (there already: out), BACK puts it down.
//           SHIFT + UP / DOWN  OCTAVE: all it plays, up or down (in SETTINGS, SEQ as well).
//           SHIFT + LEFT / RIGHT  the next section.    FUNC + UP / DOWN  the row above or below.    F1 / F2  a section back, a section on.
//           A  MIDI LEARN: the next control change is this control's (A again, or BACK: not after all). FUNC + A lets go of it.
//           B  SETTINGS: SETUP, SEQ, MIDI, CC, FX, SPKR; F1 / F2 between them.    SHIFT + B held  a new sequence.
//           X  this control anew; held, its section; SHIFT + X held, a new recipe; FUNC + X held, a variation.
//           FUNC + F1 / F2  undo and redo.    PLAY  the sequence (or the recipe's phrase).
//   SEQ     LEFT / RIGHT on the top line (or SHIFT + F1 / F2)  PITCH, RHYTHM, MODULATION.    ENTER on the die, or X  rolls that side.
//   SHIFT + Y  RECIPES: LEFT / RIGHT a family, UP / DOWN a recipe, heard as the hand gets there; ENTER takes it, BACK leaves all as it was.
//   Y       LIFEBLOOD over the synthesizer (standalone; in a seat it is PARLIAMENT's); BACK or F1 returns.
//   Right stick (Brick Pro)   turned, 5 to 20 controls at once, each its own way, none that MODULATION moves; its click draws them,
//           SHIFT + click lets go.
//   Bottom-middle    SNAPSHOTS, with SHIFT SESSIONS, with FUNC SETTINGS. L2: the panel, then the shelf.
#include "core.hpp"
#include <chrono>
#include "lifeblood.hpp"
#include "parliament.hpp"
#include "vault.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
namespace amalthea {
namespace { double clockNow() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); } std::string percent(float v) { return std::to_string(int(std::lround(v * 100))) + "%"; } }

void Editor::openVault() {
  static uint64_t births = 0;
  if (!vault) { vault = std::make_shared<VaultState>(); vault->born = ++births; vault->seed = project.seed ^ 0x5641554cu; vaultLifeblood.reset(); }
  if (!parliamentMode) vaultNetwork();
  vaultMode = true; page = vault->patch.machine < 0 ? Page::VaultShelf : Page::VaultPanel; vault->playing = false; ++vault->revision;
}
void Editor::vaultNetwork() {
  if (!vaultLifeblood) { vaultLifeblood = std::make_shared<LifebloodSession>(); lbBypass = false; lbVertex = LifebloodIn; }
  lifeblood = vaultLifeblood; if (!lifeblood->network.generation) lifeblood->network.generation = ++lbGeneration; lbInputs = 0;   // (one stereo IN)
}
std::shared_ptr<const VaultState> Editor::vaultStore() const {
  const auto plain = vaultKeep(*vault); if (parliamentMode || !vaultLifeblood) return plain;
  auto k = std::make_shared<VaultState>(*plain); k->network = std::make_shared<const LifebloodState>(lifebloodState(*vaultLifeblood)); k->bypass = lbBypass; return k;
}
void Editor::vaultRecallSnapshot(const VaultState &k) {
  vaultTake(*vault, k); if (parliamentMode || !k.network || !vaultLifeblood) return;
  lifebloodApply(*vaultLifeblood, *k.network); vaultLifeblood->network.generation = ++lbGeneration; lbBypass = k.bypass; if (!vaultLifeblood->network.live(lbVertex)) lbVertex = LifebloodOut;
}
bool Editor::vaultStickHere() const { return vaultMode && vault && page != Page::VaultRecipes && vault->patch.machine >= 0 && !inLifeblood() && int(page) >= int(Page::VaultPanel) && int(page) <= int(Page::VaultSettings); }
bool Editor::vaultStickTurn(float turns) {
  if (!vaultStickHere() || !vaultStickTo(vault->patch, vault->patch.stickTurn + turns)) return false; ++vault->revision; revision++; return true;
}
void Editor::vaultStickClick() {
  if (!vaultStickHere()) return; auto &g = *vault; auto say = [&](const std::string &value) { notice = "STICK"; noticeDetail = value; noticeMs = 900; noticeDetailSerial = ++noticeSerial; revision++; };
  const bool clear = shift; if (clear && g.patch.stick.empty()) { say("NO TARGETS"); return; }
  uint32_t seed = g.seed ^ uint32_t(g.revision * 0x9e3779b9u) ^ 0x57c1e995u; if (entropy) seed ^= randomNext(entropy); g.learning = false;
  ++undoDepth;   // (a step of the undo history, as a press)
  recorded(Action::RandomizeColumn, [&] {
    if (clear) { g.patch.stick.clear(); g.patch.stickTurn = 0; ++g.revision; say("CLEARED"); return; }   // (the controls stay where they are)
    const int n = vaultStickDraw(g, seed ? seed : 1); ++g.revision; say(n ? std::to_string(n) + (n == 1 ? " CONTROL" : " CONTROLS") : "NOTHING FREE");
  });
  --undoDepth;
}

// What came over MIDI since the last look (the main loop): controls moved, a number learned, a program asked for.
void Editor::vaultHeard() {
  if (vault && vault->hear && (page != Page::VaultRecipes || !vaultMode)) vault->hear.reset();   // (RECIPES left: what is on the panel)
  if (vaultMode && !parliamentMode && vault && inLifeblood() && !vault->lifeblood) { page = vault->patch.machine < 0 ? Page::VaultShelf : Page::VaultPanel; revision++; }   // (undone, or a snapshot without it came)
  if (vault && vault->takeId) {   // a sample taken apart: into the patch, a step of the undo history where the hand is on it
    VaultTaken t; if (vaultTakeDone(vault->takeId, t)) {
      auto &s = *vault; s.takeId = 0; const auto &m = vaultMachine(s.patch.machine); const int at = s.takeParam; const bool fits = at >= 0 && at < m.params && m.takes && m.takes(at) == s.takeFor, here = vaultMode && (!parliamentMode || (parliament && parliament->focus >= 0 && parliament->seat[size_t(parliament->focus)].kind == PkVault && parliament->vault[size_t(parliament->seat[size_t(parliament->focus)].index)] == vault));
      auto give = [&] { s.patch.sound[size_t(s.takeFor)] = t.sound; s.patch.v[size_t(at)] = vaultAt(m.param[at], m.param[at].steps - 1); vaultMoved(s.patch, at); if (m.taken) m.taken(s.patch.v.data(), at); ++s.revision; ++s.touched; };
      if (t.sound && fits) { if (here) { ++undoDepth; recorded(Action::Enter, give); --undoDepth; } else give(); } if (here) { notice = t.sound ? m.param[std::clamp(at, 0, std::max(0, m.params - 1))].name : t.fault; noticeDetail = t.sound ? t.sound->name : ""; noticeMs = 1400; ++noticeSerial; if (t.sound) noticeDetailSerial = noticeSerial; } revision++;
    }
  }
  if (!vault || vault->patch.machine < 0) { if (vault) { vault->came.clear(); vault->heardCc = vault->heardProgram = -1; } return; }
  auto &g = *vault; const auto &k = vaultMachine(g.patch.machine);
  auto say = [&](const std::string &name, const std::string &value) { notice = name; noticeDetail = value; noticeMs = 1200; noticeDetailSerial = ++noticeSerial; };
  const bool mine = vaultMode && (!parliamentMode || (parliament && parliament->focus >= 0)) && int(page) >= int(Page::VaultPanel) && int(page) <= int(Page::VaultSettings);
  const int cc = g.heardCc; g.heardCc = -1; bool bound = false;
  if (g.learning && cc >= 0) {
    g.learning = false; bound = true;
    if (g.learnFor == VaultParamsMax) { for (auto &c : g.midi.cc) if (c == cc) c = -1; g.midi.touchCc = int8_t(cc); if (mine) say("TOUCH", vaultCcName(cc)); }
    else { const int had = vaultCcSet(g.midi, g.patch.machine, g.learnFor, cc); if (mine) say(k.param[g.learnFor].name, vaultCcName(cc) + (had >= 0 ? std::string(", WAS ") + k.param[had].label : "")); }
    ++g.revision; revision++;
  }
  if (!g.came.empty()) {
    if (!bound) for (auto &c : g.came) if (c.first < k.params) { g.patch.v[c.first] = c.second; vaultMoved(g.patch, c.first); g.lit[c.first] = 1; } g.came.clear(); ++g.revision; revision++;
  }
  if (g.heardProgram >= 0) {
    const int n = g.heardProgram; g.heardProgram = -1;
    if (g.midi.program == VpSnapshots && n < VaultSnapshots && g.snap[size_t(n)]) { const bool playing = g.playing; const auto keep = g.snap[size_t(n)]; vaultRecallSnapshot(*keep); if (parliamentMode) g.playing = playing; g.activeSnap = n; if (mine) say("SNAPSHOT " + std::to_string(n + 1), "RECALLED"); ++g.revision; revision++; }
    if (g.midi.program == VpRecipes && n < k.recipes) { vaultRecall(g.patch, g.patch.machine, n); if (mine) say("RECIPE " + std::to_string(n + 1), vaultRecipeName(g.patch)); ++g.revision; revision++; }
  }
}

void Editor::vaultAction(Action a) {
  if (!vault) openVault();
  auto &g = *vault;
  auto say = [&](const std::string &name, const std::string &value) { notice = name; noticeDetail = value; noticeMs = 900; noticeDetailSerial = ++noticeSerial; };
  auto plain = [&](const std::string &text, int ms = 1100) { notice = text; noticeDetail.clear(); noticeMs = ms; ++noticeSerial; };
  auto changed = [&] { vaultStickTidy(g); ++g.revision; revision++; };
  auto fresh = [&](uint32_t salt) { uint32_t s = g.seed ^ uint32_t(g.revision * 0x9e3779b9u) ^ salt; if (entropy) { const uint64_t now = pressMoment(); entropy ^= uint32_t(now ^ now >> 32); if (!entropy) entropy = 0x6d2b79f5u; s ^= randomNext(entropy); } return s ? s : 1u; };   // (and the moment of the press)
  if (a == Action::ShiftDown || a == Action::ShiftUp) { shift = a == Action::ShiftDown; revision++; return; }
  if (a == Action::Shift2Down || a == Action::Shift2Up) { shift2 = a == Action::Shift2Down; revision++; return; }
  if (g.taking >= 0 && (page != Page::VaultPanel || !g.shelves || g.shelves->empty())) { g.taking = -1; g.shelves.reset(); }
  if (g.taking >= 0 && a != Action::Play) {   // the list of samples
    const auto &f = *g.shelves; const int n = int(f.size()), far = shift || shift2 ? 8 : 1, sx = a == Action::Right || a == Action::NextTrack ? 1 : a == Action::Left || a == Action::PrevTrack ? -1 : 0, sy = a == Action::Down ? 1 : a == Action::Up ? -1 : 0; g.takeShelf = std::clamp(g.takeShelf, 0, n - 1);
    if (sx) { g.takeShelf = (g.takeShelf + sx + n) % n; g.takeAt = 0; revision++; return; } const int m = int(f[size_t(g.takeShelf)].entries.size());
    if (sy) { g.takeAt = far == 1 ? (g.takeAt + sy + m) % std::max(1, m) : std::clamp(g.takeAt + sy * far, 0, std::max(0, m - 1)); revision++; return; }
    if (a == Action::Enter && g.takeAt < m) { const auto e = f[size_t(g.takeShelf)].entries[size_t(g.takeAt)]; g.takeFor = g.taking; g.takeId = vaultTakeStart(e.path, e.name); g.taking = -1; g.shelves.reset(); plain("TAKING IT APART", 1600); revision++; return; }
    if (a == Action::Cancel || a == Action::Back || a == Action::TrackSettings) { g.taking = -1; g.shelves.reset(); revision++; return; }
    if (a != Action::Home && a != Action::Session && a != Action::Patterns && a != Action::Mixer) return; g.taking = -1; g.shelves.reset();
  }
  if (parliamentMode && g.patch.machine < 0) { vaultBlank(g, 0, fresh(0x71u), parliament && parliament->focus >= 0 ? parliament->seat[size_t(parliament->focus)].index + 1 : 1); page = Page::VaultPanel; }
  const bool has = g.patch.machine >= 0; auto home = [&] { page = has ? Page::VaultPanel : Page::VaultShelf; g.sessionNew = g.learning = false; g.cable = -1; };
  if (a == Action::Play) { if (!has) return; g.playing = !g.playing; ++g.revision; plain(g.playing ? "PLAY" : "STOP", 600); revision++; return; }
  if ((a == Action::Back || a == Action::Home) && inLifeblood()) { if (page == Page::LifebloodField) home(); else page = Page::LifebloodField; revision++; return; }
  if (a == Action::Back) { if (const auto &m = vaultMachine(g.patch.machine); page == Page::VaultPanel && !g.learning && m.back && m.back(g.at) >= 0) { g.at = m.back(g.at); revision++; return; } if (g.cable >= 0) g.cable = -1; else if (g.learning) g.learning = false; else if (page == Page::VaultPanel && !parliamentMode) { page = Page::VaultShelf; g.shelf = g.patch.machine; } else home(); revision++; return; }
  if (a == Action::Home) { home(); revision++; return; }
  if (a == Action::Session) { const bool in = page == Page::VaultSessions; home(); if (!in) page = Page::VaultSessions; revision++; return; }
  if (page != Page::VaultSessions && !has) page = Page::VaultShelf;
  if (a == Action::Patterns && has) { const bool in = page == Page::VaultSnapshots; home(); if (!in) page = Page::VaultSnapshots; revision++; return; }
  if (a == Action::Mixer && has) { const bool in = page == Page::VaultSettings; home(); if (!in) page = Page::VaultSettings; revision++; return; }
  if (a == Action::Master && shift && has) {   // SHIFT + Y: RECIPES, at the one it stands on
    if (page == Page::VaultRecipes) { home(); g.hear.reset(); revision++; return; } const auto &f = vaultFamilies(g.patch.machine); home(); page = Page::VaultRecipes; g.hear.reset(); g.browseFamily = g.browseAt = 0;
    for (int i = 0; i < int(f.size()); ++i) for (int j = 0; j < int(f[size_t(i)].recipe.size()); ++j) if (f[size_t(i)].recipe[size_t(j)] == g.patch.recipe) { g.browseFamily = i; g.browseAt = j; } notice.clear(); revision++; return;
  }
  if (a == Action::Master && has && !parliamentMode) {   // Y: LIFEBLOOD (in a seat PARLIAMENT takes Y before it comes here)
    vaultNetwork(); g.learning = false; if (!g.lifeblood) { g.lifeblood = true; changed(); } page = Page::LifebloodField; lbVertex = LifebloodIn; revision++; return;
  }
  const int dx = a == Action::Right ? 1 : a == Action::Left ? -1 : 0, dy = a == Action::Down ? 1 : a == Action::Up ? -1 : 0, wheel = a == Action::NextTrack ? 1 : a == Action::PrevTrack ? -1 : 0;

  if (page == Page::VaultShelf) {
    if (dx) { g.shelf = (g.shelf + dx + vaultMachines()) % vaultMachines(); revision++; return; }
    if (a == Action::Enter) {
      if (g.patch.machine != g.shelf) { const int at = g.shelf; if (vaultLifeblood) { *vaultLifeblood = LifebloodSession(); lbBypass = false; lbVertex = LifebloodIn; } vaultNetwork();   // (emptied where it is: one press, and one undo, for both)
        vaultBlank(g, at, fresh(0x2f19u)); g.at = vaultMachine(at).start; say(vaultMachineName(at), vaultRecipeName(g.patch)); }
      page = Page::VaultPanel; changed();
    }
    return;
  }
  if (page == Page::VaultSessions) {
    int &slot = g.sessionSlot;
    if (g.sessionNew) { if (dy > 0 || dx) { g.sessionNew = false; revision++; } else if (a == Action::Cancel) { home(); revision++; } else if (a == Action::Enter) { vault.reset(); openVault(); plain("NEW SESSION", 1000); revision++; } return; }
    if (dy < 0 && slot < 8) { g.sessionNew = true; revision++; return; }
    if (dx) slot = (slot + dx + VaultSessionSlots) % VaultSessionSlots; if (dy) slot = (slot + dy * 8 + VaultSessionSlots) % VaultSessionSlots;
    if (a == Action::Cancel) home(); if (a == Action::Enter && has) { page = Page::VaultSettings; g.settingsTab = VtSetup; } if (a == Action::LoadSession) g.sessionRequest = 1; if (a == Action::SaveSession) g.sessionRequest = 2; revision++; return;
  }
  if (!has) return; auto &p = g.patch; const auto &k = vaultMachine(p.machine); g.at = std::clamp(g.at, 0, k.params - 1);
  auto roll = [&](int aspects) {   // the sequence: all of it, or a side
    vaultSeqRoll(g, aspects, fresh(0x3c6ef372u)); changed(); const auto &q = g.seq;
    if (aspects == VaModulation) say("MODULATION", std::string(vaultSeqMotionName(q.motion)) + ", " + vaultSeqFieldText(g, VfTargets)); else if (aspects == VaRhythm) say("RHYTHM", vaultSeqRhythmName(q.rhythm)); else if (aspects == VaPitch) say("PITCH", vaultSeqLineName(q.line)); else say(vaultSeqScopeName(q.scope), vaultSeqTitle(q));
  };
  if (shift && !shift2 && dy && (page == Page::VaultPanel || (page == Page::VaultSettings && g.settingsTab == VtSeq))) {   // OCTAVE, from the next note on
    const int to = std::clamp(g.octave - dy, -VaultOctaves, VaultOctaves); if (to != g.octave) { g.octave = to; changed(); } say("OCTAVE", (to > 0 ? "+" : "") + std::to_string(to)); return;
  }
  if (a == Action::LockParams) { g.learning = false; roll(VaAll); return; }   // SHIFT + B held
  if (a == Action::RandomizerOptions && page == Page::VaultSettings && g.settingsTab == VtSeq && !shift && !shift2) { roll(1 << std::clamp(g.seqSide, 0, int(VaultSeqSides) - 1)); return; }
  if (a == Action::RandomizeColumn) {
    if (shift && shift2) return; const uint32_t s = fresh(0x5a17c3e9u); g.learning = false;
    if (shift) { vaultDraw(p, p.machine, -1, s); g.seq.targets = 0; page = Page::VaultPanel; changed(); plain(vaultRecipeName(p), 900); return; }
    if (shift2) { if (page == Page::VaultRecipes && g.hear) { vaultRecall(p, p.machine, g.hear->recipe); g.hear.reset(); } vaultVary(p, s); page = Page::VaultPanel; changed(); say("VARIATION", vaultRecipeName(p)); return; }
    if (page != Page::VaultPanel) return; const int sec = k.param[g.at].section; vaultDrawSection(p, sec, s); changed(); plain(k.section[sec].name, 800); return;
  }
  if (a == Action::RandomizerOptions) { if (page != Page::VaultPanel || shift || shift2) return; vaultDrawParam(p, g.at, fresh(0x91e3u)); ++g.touched; changed(); say(k.param[g.at].name, vaultValueText(p, g.at)); return; }

  if (page == Page::VaultSnapshots) {
    int &slot = g.snapSlot; if (dx) slot = (slot + dx + VaultSnapshots) % VaultSnapshots; if (dy) slot = (slot + dy * 8 + VaultSnapshots) % VaultSnapshots;
    if (a == Action::Cancel) home();
    if (a == Action::SavePattern) { g.snap[size_t(slot)] = vaultStore(); g.activeSnap = slot; say("SNAPSHOT " + std::to_string(slot + 1), "STORED"); }
    if (a == Action::LoadPattern || a == Action::Enter) { if (!g.snap[size_t(slot)]) { plain("EMPTY SNAPSHOT", 800); return; } const auto keep = g.snap[size_t(slot)]; vaultRecallSnapshot(*keep); g.activeSnap = slot; changed(); say("SNAPSHOT " + std::to_string(slot + 1), "RECALLED"); }
    revision++; return;
  }
  if (page == Page::VaultRecipes) {
    const auto &f = vaultFamilies(p.machine); const int n = int(f.size()); int &fam = g.browseFamily, &at = g.browseAt; fam = std::clamp(fam, 0, n - 1); const int d = dx ? dx : wheel;
    if (a == Action::Cancel) { g.hear.reset(); home(); revision++; return; }
    if (d) { fam = (fam + d + n) % n; at = 0; } const int m = int(f[size_t(fam)].recipe.size()); at = std::clamp(at, 0, m - 1); if (dy) { const int by = shift || shift2 ? 5 : 1; at = by == 1 ? (at + dy + m) % m : std::clamp(at + dy * by, 0, m - 1); } const int r = f[size_t(fam)].recipe[size_t(at)];
    if (d || dy) { if (!g.hear) g.hear = std::make_shared<VaultPatch>(p); vaultRecall(*g.hear, p.machine, r); revision++; return; }
    if (a == Action::Enter) { vaultRecall(p, p.machine, r); g.hear.reset(); home(); changed(); say(f[size_t(fam)].name, vaultRecipeName(p)); } return;
  }
  auto learn = [&](int what) { if (g.learning) { g.learning = false; } else { g.learning = true; g.learnFor = what; g.heardCc = -1; } revision++; };
  if (page == Page::VaultSettings) {
    const int tabs = parliamentMode ? 4 : int(VaultSettingsTabs); g.settingsTab = std::clamp(g.settingsTab, 0, tabs - 1); if (dx || dy || wheel || a == Action::Cancel || a == Action::TrackSettings) { if (g.learning) { g.learning = false; revision++; if (a == Action::Cancel) return; } }
    if (wheel && shift && g.settingsTab == VtSeq) { g.seqSide = (g.seqSide + wheel + VaultSeqSides) % VaultSeqSides; revision++; return; }
    if (wheel && shift && g.settingsTab == VtFx) { g.fxField = g.fxField < VaultReverbFields ? VaultReverbFields : 0; revision++; return; }
    if (wheel) { g.settingsTab = (g.settingsTab + wheel + tabs) % tabs; revision++; return; }
    if (a == Action::Cancel || a == Action::TrackSettings) { home(); revision++; return; }
    if (g.settingsTab == VtSpeakers) { if (a == Action::Enter) { home(); revision++; return; } bool moved = false; if (speakersAction(g.speakers, g.outboxField, a, moved) && moved) revision++; return; }
    if (g.settingsTab == VtSeq) {   // UP / DOWN a setting, LEFT / RIGHT its value (SHIFT or FUNC: further), ENTER rolls the die
      int f[16]; int &at = g.seqField; const int nf = vaultSeqFields(g.seqSide, parliamentMode, f); at = std::clamp(at, 0, nf - 1); if (dy) { at = (at + dy + nf) % nf; revision++; return; }
      if (f[at] == VfSide) { if (dx) { g.seqSide = (g.seqSide + dx + VaultSeqSides) % VaultSeqSides; revision++; } return; }
      if (f[at] == VfDie) { if (a == Action::Enter) roll(1 << g.seqSide); return; }
      if (dx) { vaultSeqTurn(g, f[at], dx, shift || shift2, fresh(0x7a31u)); changed(); } return;
    }
    if (g.settingsTab == VtFx) {   // REVERB, then DELAY: UP / DOWN a field, LEFT / RIGHT its value (SHIFT or FUNC: by ten)
      int &f = g.fxField; f = std::clamp(f, 0, VaultFxFields - 1); if (dy) { f = (f + dy + VaultFxFields) % VaultFxFields; revision++; return; }
      if (a == Action::Enter) { home(); revision++; return; } if (!dx) return;
      int &v = vaultFxField(g, f); v = std::clamp(v + dx * (shift || shift2 ? 10 : 1), 0, 100); changed(); return;
    }
    if (g.settingsTab == VtCc) {   // a control a line, A to Z: LEFT / RIGHT its number, ENTER learns it, SHIFT + UP / DOWN the next letter
      int &at = g.ccField; const auto &order = vaultListOrder(p.machine); const int lines = int(order.size()); at = std::clamp(at, 0, lines - 1);
      if (dy) { auto letter = [&](int q) { return vaultListName(p.machine, order[size_t(q)])[0]; }; const char was = letter(at); do at = (at + dy + lines) % lines; while (shift && letter(at) == was); if (shift && dy < 0) while (at > 0 && letter(at - 1) == letter(at)) --at; revision++; return; }
      const int f = order[size_t(at)];
      if (a == Action::Enter || a == Action::ColumnSettings) { if (a == Action::ColumnSettings && shift2) { g.midi.cc[size_t(f)] = -1; changed(); } else learn(f); return; } if (!dx) return;
      int c = g.midi.cc[size_t(f)]; for (int n = shift || shift2 ? 10 : 1; n > 0; --n) do { c += dx; if (c > 119) c = -1; if (c < -1) c = 119; } while (c >= 0 && !vaultCcFree(c));
      const int had = vaultCcSet(g.midi, p.machine, f, c); if (had >= 0) plain(std::string(k.param[had].name) + " NONE", 900); changed(); return;
    }
    if (g.settingsTab == VtMidi) {
      int &f = g.midiField; f = std::clamp(f, 0, int(VaultMidiSettings) - 1); auto &m = g.midi; if (dy) { f = (f + dy + VaultMidiSettings) % VaultMidiSettings; revision++; return; }
      if (a == Action::Enter && f == VmTouch) { learn(VaultParamsMax); return; }
      if (f == VmKeep) { if (a != Action::Enter) return; vaultMidiKept(p.machine) = std::make_shared<VaultMidi>(m); if (parliamentMode) { VaultMidi all = m; all.channel = 0; vaultMidiKept(p.machine) = std::make_shared<VaultMidi>(all); } plain(vaultMidiPath.empty() || saveVaultMidi(*vaultMidiKept(p.machine), p.machine, vaultMidiPath) ? "KEPT FOR NEW SESSIONS" : "NOT KEPT", 1200); revision++; return; }
      if (!dx && a != Action::Enter) return; const int d = dx ? dx : 1;
      switch (f) {
        case VmChannel: m.channel = uint8_t((m.channel + d + 17) % 17); break;
        case VmBend: m.bend = uint8_t(std::clamp(int(m.bend) + d, 0, 48)); break;
        case VmPressure: m.pressure = uint8_t((m.pressure + d + VaultPressures) % VaultPressures); break;
        case VmTouch: { int c = m.touchCc; do { c += d; if (c > 119) c = -1; if (c < -1) c = 119; } while (c >= 0 && !vaultCcFree(c)); for (auto &q : m.cc) if (c >= 0 && q == c) q = -1; m.touchCc = int8_t(c); break; }
        case VmProgram: m.program = uint8_t((m.program + d + VaultPrograms) % VaultPrograms); break;
        case VmMpe: m.mpe = !m.mpe; break;
        case VmPickup: m.pickup = !m.pickup; break;
        case VmUsb: device.usbAudio = !device.usbAudio; break;
      }
      changed(); return;
    }
    int f[12]; const int nf = vaultSettingFields(parliamentMode, f); g.settingsField = std::clamp(g.settingsField, 0, nf - 1); const int at = f[g.settingsField];
    if (dy) { g.settingsField = (g.settingsField + dy + nf) % nf; revision++; return; }
    if (a == Action::Enter && at != VsScale && at != VsSynth) { home(); revision++; return; }
    if (!dx && a != Action::Enter) return;
    const float by = float(dx) * (shift || shift2 ? .1f : .01f); auto to = [&](float &v, float lo, float hi) { v = std::clamp(std::round((v + by) * 100) / 100, lo, hi); };
    switch (at) {
      case VsSynth: vaultSwap(g, (p.machine + (dx ? dx : 1) + vaultMachines()) % vaultMachines(), fresh(0x2f19u)); g.settingsField = 0; say(vaultMachineName(p.machine), vaultRecipeName(p)); break;
      case VsRecipe: {   // (SHIFT or FUNC: the next family)
        const int r = vaultRecipeNext(p.machine, p.recipe, dx, shift || shift2); vaultRecall(p, p.machine, r); say(vaultRecipeFamily(p.machine, r), vaultRecipeName(p)); break; }
      case VsLevel: to(g.level, 0, 1); say("LEVEL", percent(g.level)); break;
      case VsScale: if (parliamentMode) { g.scale = g.scale < 0 ? 0 : -1; say("SCALE", g.scale < 0 ? "OFF" : orchestraMode ? "ORCHESTRA'S" : "PARLIAMENT'S"); } else { g.scale = dx ? (g.scale + 1 + dx + Scales + 1) % (Scales + 1) - 1 : g.scale < 0 ? 1 : -1; say("SCALE", g.scale < 0 ? "OFF" : scaleName(g.scale)); } break;
      case VsRoot: g.root = (g.root + dx + 12) % 12; say("ROOT", noteName(60 + g.root).substr(0, 2)); break;
      case VsTempo: g.tempo = std::clamp(g.tempo + dx * (shift || shift2 ? 10 : 1), 20, 300); say("TEMPO", std::to_string(g.tempo)); break;
      case VsEcho: g.delay.mix = std::clamp(g.delay.mix + dx * (shift || shift2 ? 10 : 1), 0, 100); say("DELAY", std::to_string(g.delay.mix) + "%"); break;
      case VsReverb: g.reverb.level = std::clamp(g.reverb.level + dx * (shift || shift2 ? 10 : 1), 0, 100); say("REVERB", std::to_string(g.reverb.level) + "%"); break;
      case VsPan: { to(g.pan, -1, 1); const int q = int(std::lround(g.pan * 100)); say("PAN", q == 0 ? "CENTRE" : (q < 0 ? "L " : "R ") + std::to_string(std::abs(q))); break; }
      case VsDelay: to(g.delaySend, 0, 1); say("DELAY", percent(g.delaySend)); break;
      case VsSend: to(g.reverbSend, 0, 1); say("REVERB", percent(g.reverbSend)); break;
    }
    changed(); return;
  }

  // ---- the panel. A cable in hand (a machine with jacks): the arrows take it over the outputs, ENTER plugs it in, or pulls out
  // the one that was there; BACK or B puts it down
  if (g.cable >= 0) {
    if (g.cable >= k.params || k.param[g.cable].control != VcJack) { g.cable = -1; return; } const auto &j = k.param[g.cable];
    if (a == Action::Cancel || a == Action::TrackSettings) { g.cable = -1; revision++; return; }
    if (a == Action::Enter) { float &v = p.v[size_t(g.cable)]; const int to = g.cableAt + 1; v = vaultAt(j, vaultPlace(j, v) == to ? 0 : to); g.at = g.cable; g.cable = -1; vaultMoved(p, g.at); ++g.touched; changed(); say(j.name, vaultValueText(p, g.at)); return; }
    const int sx = dx ? dx : wheel; if (!sx && !dy) return; const auto &o = k.source[g.cableAt]; int best = -1; float near = 1e9f;
    for (int q = 0; q < k.sources; ++q) { const float x = k.source[q].x - o.x, y = k.source[q].y - o.y, along = sx ? x * float(sx) : y * float(dy), off = std::fabs(sx ? y : x); if (along < 4 || (dy && off > 420)) continue; const float far = along + off * (sx ? 1.6f : 2.2f); if (far < near) { near = far; best = q; } }
    if (best < 0 && sx) for (int q = 0; q < k.sources; ++q) { const float far = k.source[q].x * float(sx) + std::fabs(k.source[q].y - o.y) * .2f; if (far < near) { near = far; best = q; } }   // (round to the other side)
    if (best >= 0) { g.cableAt = best; revision++; say(j.name, k.source[best].name); } return;
  }
  if (a == Action::ColumnSettings) {
    if (shift2) { g.learning = false; const bool had = g.midi.cc[size_t(g.at)] >= 0; g.midi.cc[size_t(g.at)] = -1; if (had) changed(); say(k.param[g.at].name, "NO CC"); return; }
    learn(g.at); return;
  }
  if (g.learning && a == Action::Cancel) { g.learning = false; revision++; return; }
  if (a == Action::TrackSettings) { g.learning = false; page = Page::VaultSettings; revision++; return; }
  auto go = [&](int to) { g.at = to; if (g.learning) g.learnFor = to; revision++; };   // (LEARN goes along with the cursor)
  if (shift && dx && k.skip) if (const int to = k.skip(p.v.data(), g.at, dx); to >= 0) { go(to); return; }   // (the next pin)
  if (wheel || (shift && dx)) { const int d = wheel ? wheel : dx, s = k.param[g.at].section; go(k.section[(s + d + k.sections) % k.sections].first); return; }
  if (shift2 && dy) {
    if (k.row) { go(k.row(g.at, dy)); return; } if (!k.place) return; float x, y; k.place(g.at, x, y); int best = -1; float row = 1e9f, near = 1e9f; for (int q = 0; q < k.params; ++q) { float u, v; k.place(q, u, v); const float off = (v - y) * float(dy); if (off < 1) continue; if (off < row - 1) { row = off; near = 1e9f; } if (std::fabs(off - row) <= 1 && std::fabs(u - x) < near) { near = std::fabs(u - x); best = q; } }
    if (best >= 0) go(best); return;
  }
  if (dx) { go(k.across ? k.across(g.at, dx) : (g.at + dx + k.params) % k.params); return; }
  if (dy && k.param[g.at].control == VcPin && k.row) { go(k.row(g.at, dy)); return; }   // (a matrix: the hand goes on, ENTER puts a pin in)
  const auto &q = k.param[g.at]; float &v = p.v[size_t(g.at)];
  if (a == Action::Enter && q.control == VcJack && k.sources) { int s = vaultPlace(q, v) - 1; if (s < 0) { float x, y, near = 1e9f; k.place(g.at, x, y); for (int o = 0; o < k.sources; ++o) { const float far = std::hypot(k.source[o].x - x, k.source[o].y - y); if (far < near) { near = far; s = o; } } } g.learning = false; g.cable = g.at; g.cableAt = s; revision++; say(q.name, k.source[s].name); return; }   // (the cable there, or one at the nearest output)
  if (a == Action::Enter && q.control == VcPin && k.press && vaultPlace(q, v)) { go(std::clamp(k.press(g.at), 0, k.params - 1)); return; }   // (a pin with settings of its own: into them)
  if (a == Action::Enter && k.takes && k.takes(g.at) >= 0) { auto s = std::make_shared<std::vector<VaultShelf>>(vaultShelves()); s->erase(std::remove_if(s->begin(), s->end(), [](const VaultShelf &x) { return x.entries.empty(); }), s->end()); if (s->empty()) { plain("NO SAMPLES ON THE CARD", 1400); revision++; return; } g.learning = false; g.taking = k.takes(g.at); g.takeParam = g.at; g.takeShelf = std::clamp(g.takeShelf, 0, int(s->size()) - 1); g.takeAt = std::clamp(g.takeAt, 0, int((*s)[size_t(g.takeShelf)].entries.size()) - 1); g.shelves = s; notice.clear(); revision++; return; }
  if (a == Action::Enter && q.steps) { v = vaultAt(q, (vaultPlace(q, v) + 1) % q.steps); vaultMoved(p, g.at); ++g.touched; changed(); say(q.name, vaultValueText(p, g.at)); return; }
  if (a == Action::Enter && k.press) { go(std::clamp(k.press(g.at), 0, k.params - 1)); return; }
  if (dy) {
    const double now = clockNow(); g.turns = g.turned == dy && now - g.turnedAt < .22 ? g.turns + 1 : 0; g.turned = dy; g.turnedAt = now; v = vaultStep(q, v, q.down ? dy : -dy, g.turns > 6); vaultMoved(p, g.at); ++g.touched; changed(); say(q.name, vaultValueText(p, g.at));
  }
}
} // namespace amalthea
