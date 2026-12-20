// SPDX-License-Identifier: GPL-3.0-or-later
// UNIVERSE's controls (docs/UNIVERSE.md). The rack is the whole screen.
//   SHIFT + cross    another module: along the row, to the other row.    UP / DOWN  a knob of it.    LEFT / RIGHT  turns it
//                    (held, it goes faster).    ENTER  another module of its kind of work in its place.
//   FUNC + RIGHT / LEFT   CABLE BY CABLE: a cable more, a cable less, always drawn.
//   FUNC + UP / DOWN      a module more, patched in; the chosen one out (asked twice).
//   F1 / F2          undo and redo, thirty steps. (In a PARLIAMENT seat the seats, as everywhere there.)
//   X held           the module's knobs anew; SHIFT + X a whole new patch; FUNC + X MUTATE.
//   FUNC + A held    VARIATION: some knobs of some modules, a little; the modules and the cables stay.
//   Right stick (Brick Pro)   turned, 5 to 20 knobs at once, each its own way; its click draws them, SHIFT + click lets go.
//   A                the cables: all, the module's, none.    B  SETTINGS: SETUP (the master REVERB's amount on it), VERB (its
//                    character), SPKR; F1 / F2 between them.
//   Bottom-middle    SNAPSHOTS, with SHIFT SESSIONS, with FUNC SETTINGS. L2 and R2 back to the rack.
#include "core.hpp"
#include "universe.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
namespace amalthea {
int uniPanelWidth(int kind);
namespace { double clockNow() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); } std::string percent(float v) { return std::to_string(int(std::lround(v * 100))) + "%"; } }

void Editor::openUniverse() {
  static uint64_t births = 0;
  if (!universe) { universe = std::make_shared<UniverseState>(); uint32_t s = project.seed ^ 0x554e4956u; if (entropy) s ^= randomNext(entropy); universe->born = ++births; UniLimits l; l.speakers = std::clamp(speakerMap.channels(), 2, UniSpeakers); uniBlank(*universe, s, l); }
  universeMode = true; page = Page::UniverseRack; universe->playing = false; ++universe->revision;
}
bool Editor::universeKeysLit() const { return universeMode && universe && !parliamentMode && (page == Page::UniverseRack || page == Page::UniverseSnapshots || page == Page::UniverseSessions); }

// ---- the right stick, as ATTIC's
bool Editor::universeStickHere() const { return universeMode && universe && !inLifeblood() && int(page) >= int(Page::UniverseRack) && int(page) <= int(Page::UniverseSettings); }
bool Editor::universeStickTurn(float turns) {
  if (!universeStickHere() || !uniStickTo(universe->patch, universe->patch.stickTurn + turns)) return false;
  ++universe->revision; revision++; return true;
}
void Editor::universeStickClick() {
  if (!universeStickHere()) return; auto &g = *universe;
  auto say = [&](const std::string &value) { notice = "STICK"; noticeDetail = value; noticeMs = 900; noticeDetailSerial = ++noticeSerial; revision++; };
  const bool clear = shift; if (clear && g.patch.stick.empty()) { say("NO TARGETS"); return; }
  uint32_t seed = g.seed ^ uint32_t(g.revision * 0x9e3779b9u) ^ 0x5bd1e995u; if (entropy) seed ^= randomNext(entropy); g.confirmRemove = false;
  ++undoDepth;   // (a step of the undo history, as a press)
  recorded(Action::RandomizeColumn, [&] {
    if (clear) { g.patch.stick.clear(); g.patch.stickTurn = 0; ++g.revision; say("CLEARED"); return; }   // (the knobs stay where they are)
    const int n = uniStickDraw(g.patch, seed ? seed : 1); ++g.revision; say(n ? std::to_string(n) + (n == 1 ? " KNOB" : " KNOBS") : "NOTHING FREE");
  });
  --undoDepth;
}

void Editor::universeAction(Action a) {
  if (!universe) openUniverse();
  auto &g = *universe;
  auto say = [&](const std::string &name, const std::string &value) { notice = name; noticeDetail = value; noticeMs = 900; noticeDetailSerial = ++noticeSerial; };
  auto plain = [&](const std::string &text, int ms = 1100) { notice = text; noticeDetail.clear(); noticeMs = ms; ++noticeSerial; };
  auto changed = [&] { uniStickTidy(g.patch); uniNumber(g); ++g.revision; revision++; };
  auto fresh = [&](uint32_t salt) { uint32_t s = g.seed ^ uint32_t(g.revision * 0x9e3779b9u) ^ salt; if (entropy) s ^= randomNext(entropy); return s ? s : 1u; };
  auto toRack = [&] { page = Page::UniverseRack; g.sessionNew = g.confirmRemove = false; };
  g.limits.speakers = std::clamp(speakerMap.channels(), 2, UniSpeakers);
  auto &p = g.patch; const int n = int(p.mod.size()); g.selected = std::clamp(g.selected, 0, std::max(0, n - 1));
  auto follow = [&](uint32_t uid) { for (int k = 0; k < int(p.mod.size()); ++k) if (p.mod[size_t(k)].uid == uid) { g.selected = k; return; } g.selected = std::clamp(g.selected, 0, std::max(0, int(p.mod.size()) - 1)); };

  if (a == Action::ShiftDown || a == Action::ShiftUp) { shift = a == Action::ShiftDown; revision++; return; }
  if (a == Action::Shift2Down || a == Action::Shift2Up) { shift2 = a == Action::Shift2Down; revision++; return; }
  if (a == Action::Play) { g.playing = !g.playing; ++g.revision; plain(g.playing ? "PLAY" : "STOP", 600); revision++; return; }
  if (a == Action::Back) { toRack(); revision++; return; }
  if (a == Action::Home) { toRack(); revision++; return; }
  if (a == Action::Patterns) { const bool in = page == Page::UniverseSnapshots; toRack(); if (!in) page = Page::UniverseSnapshots; revision++; return; }
  if (a == Action::Session) { const bool in = page == Page::UniverseSessions; toRack(); if (!in) page = Page::UniverseSessions; revision++; return; }
  if (a == Action::Mixer) { const bool in = page == Page::UniverseSettings; toRack(); if (!in) page = Page::UniverseSettings; revision++; return; }

  if (a == Action::RandomizeColumn) {
    g.confirmRemove = false; if (shift && shift2) return; const uint32_t s = fresh(0x5a17c3e9u);
    if (shift) { int r = -1; const int was = p.recipe; r = int(s % uint32_t(uniRecipes())); if (r == was) r = (r + 1) % uniRecipes(); p = g.building ? uniBare(r, s, g.limits) : uniDraw(r, s, g.limits); g.selected = g.knob = 0; g.scroll = -1; toRack(); changed(); say(g.building ? "NO CABLES YET" : "NEW PATCH", uniRecipeName(r)); return; }
    if (shift2) { const uint32_t uid = n ? p.mod[size_t(g.selected)].uid : 0; p = uniVary(p, s, g.limits); toRack(); changed(); follow(uid); say("MUTATE", uniRecipeName(p.recipe)); return; }
    if (page != Page::UniverseRack || !n) return; const uint32_t uid = p.mod[size_t(g.selected)].uid; uniDrawModule(p, g.selected, s); (void)uid; changed(); plain(uniKind(p.mod[size_t(g.selected)].kind).name, 800); return;
  }
  if (a == Action::LockFxLfos) {   // FUNC + A held
    if (!shift2 || shift) return; g.confirmRemove = false; const auto was = p; p = uniNudge(p, fresh(0x3c91fu)); int moved = 0; for (size_t k = 0; k < p.mod.size(); ++k) moved += p.mod[k].v != was.mod[k].v;
    if (!moved) { plain("NO KNOBS TO MOVE", 900); return; } toRack(); changed(); say("VARIATION", std::to_string(moved) + (moved == 1 ? " MODULE" : " MODULES")); return;
  }
  const int dx = a == Action::Right ? 1 : a == Action::Left ? -1 : 0, dy = a == Action::Down ? 1 : a == Action::Up ? -1 : 0, wheel = a == Action::NextTrack ? 1 : a == Action::PrevTrack ? -1 : 0;

  if (page == Page::UniverseSnapshots) {
    int &slot = g.snapSlot; if (dx) slot = (slot + dx + UniSnapshots) % UniSnapshots; if (dy) slot = (slot + dy * 8 + UniSnapshots) % UniSnapshots;
    if (a == Action::Cancel) toRack();
    if (a == Action::SavePattern) { g.snap[size_t(slot)] = uniKeep(g); g.activeSnap = slot; say("SNAPSHOT " + std::to_string(slot + 1), "STORED"); }
    if (a == Action::LoadPattern || a == Action::Enter) { if (!g.snap[size_t(slot)]) { plain("EMPTY SNAPSHOT", 800); return; } const auto keep = g.snap[size_t(slot)]; uniTake(g, *keep); g.activeSnap = slot; changed(); say("SNAPSHOT " + std::to_string(slot + 1), "RECALLED"); }
    revision++; return;
  }
  if (page == Page::UniverseSessions) {
    int &slot = g.sessionSlot;
    if (g.sessionNew) { if (dy > 0 || dx) { g.sessionNew = false; revision++; } else if (a == Action::Cancel) toRack(); else if (a == Action::Enter) { universe.reset(); openUniverse(); plain("NEW SESSION", 1000); } return; }
    if (dy < 0 && slot < 8) { g.sessionNew = true; revision++; return; }
    if (dx) slot = (slot + dx + UniSessionSlots) % UniSessionSlots; if (dy) slot = (slot + dy * 8 + UniSessionSlots) % UniSessionSlots;
    if (a == Action::Cancel) toRack(); if (a == Action::Enter) { page = Page::UniverseSettings; g.settingsTab = UstSetup; } if (a == Action::LoadSession) g.sessionRequest = 1; if (a == Action::SaveSession) g.sessionRequest = 2; revision++; return;
  }
  if (page == Page::UniverseSettings) {
    const int tabs = parliamentMode ? 1 : int(UniSettingsTabs); g.settingsTab = std::clamp(g.settingsTab, 0, tabs - 1);
    if (wheel) { g.settingsTab = (g.settingsTab + wheel + tabs) % tabs; revision++; return; }
    if (a == Action::Cancel || a == Action::TrackSettings) { toRack(); revision++; return; }
    if (g.settingsTab == UstSpeakers) { if (a == Action::Enter) { toRack(); revision++; return; } bool moved = false; if (speakersAction(g.speakers, g.outboxField, a, moved) && moved) revision++; return; }
    if (g.settingsTab == UstReverb) {   // UP / DOWN a field, LEFT / RIGHT its value (SHIFT or FUNC: by ten)
      int &f = g.reverbField; f = std::clamp(f, 0, UniReverbFields - 1); if (dy) { f = (f + dy + UniReverbFields) % UniReverbFields; revision++; return; }
      if (a == Action::Enter) { toRack(); revision++; return; } if (!dx) return;
      int &v = uniReverbField(g.reverb, f); v = std::clamp(v + dx * (shift || shift2 ? 10 : 1), 0, 100); say(uniReverbName(f), std::to_string(v) + "%"); changed(); return;
    }
    int f[8]; const int nf = uniSettingFields(parliamentMode, f); g.settingsField = std::clamp(g.settingsField, 0, nf - 1); const int at = f[g.settingsField];
    if (dy) { g.settingsField = (g.settingsField + dy + nf) % nf; revision++; return; }
    if (a == Action::Enter && at != UsfBuild) { toRack(); revision++; return; }
    if (!dx && a != Action::Enter) return;
    const float by = float(dx) * (shift || shift2 ? .1f : .01f); auto to = [&](float &v, float lo, float hi) { v = std::clamp(std::round((v + by) * 100) / 100, lo, hi); };
    switch (at) {
      case UsfBuild: g.building = dx ? dx > 0 : !g.building; if (g.building) { int r = -1; p = uniBare(r, fresh(0x31c90u), g.limits); g.selected = g.knob = 0; g.scroll = -1; toRack(); plain("NO CABLES YET", 1200); } else say("CABLE BY CABLE", "OFF"); break;
      case UsfLevel: to(g.level, 0, 1); say("LEVEL", percent(g.level)); break;
      case UsfEvolve: to(p.evolve, 0, 1); say("EVOLVE", percent(p.evolve)); break;
      case UsfFade: g.fade = std::clamp(std::round((g.fade + float(dx) * (shift || shift2 ? 5.f : g.fade < 4 || (dx < 0 && g.fade <= 4) ? .5f : 1.f)) * 2) / 2, 0.f, 60.f); { char b[16]; std::snprintf(b, sizeof b, "%.1f s", double(g.fade)); say("CROSSFADE", b); } break;
      case UsfRoot: g.root = (g.root + dx + 12) % 12; say("ROOT", noteName(60 + g.root).substr(0, 2)); break;
      case UsfScale: g.scale = (g.scale + dx + Scales) % Scales; say("SCALE", scaleName(g.scale)); break;
      case UsfPan: { to(g.pan, -1, 1); const int q = int(std::lround(g.pan * 100)); say("PAN", q == 0 ? "CENTRE" : (q < 0 ? "L " : "R ") + std::to_string(std::abs(q))); break; }
      case UsfDelay: to(g.delaySend, 0, 1); say("DELAY", percent(g.delaySend)); break;
      case UsfMaster: g.reverb.level = std::clamp(g.reverb.level + dx * (shift || shift2 ? 10 : 1), 0, 100); say("REVERB", std::to_string(g.reverb.level) + "%"); break;
      case UsfReverb: to(g.reverbSend, 0, 1); say("REVERB", percent(g.reverbSend)); break;
    }
    changed(); return;
  }

  // ---- the rack
  if (g.confirmRemove) {
    g.confirmRemove = false;
    if (a == Action::Enter || (shift2 && dy > 0)) { const auto name = uniKind(p.mod[size_t(g.selected)].kind).name; if (uniPull(p, g.selected)) { g.selected = std::clamp(g.selected, 0, std::max(0, int(p.mod.size()) - 1)); g.knob = 0; changed(); say(name, "OUT"); } }
    revision++; return;
  }
  if (a == Action::ColumnSettings) { g.cables = uint8_t((g.cables + 1) % 3); static const char *w[] = {"ALL", "THIS MODULE", "OFF"}; say("CABLES", w[g.cables]); revision++; return; }
  if (a == Action::TrackSettings && shift) {   // SHIFT + B: everything out (undo brings it back)
    int r = -1; p = uniEmpty(r, fresh(0x2b6e1u), g.limits); g.selected = g.knob = 0; g.scroll = -1; g.cableGlow = 0; changed(); plain("EMPTY RACK", 1200); return;
  }
  if (a == Action::TrackSettings) { page = Page::UniverseSettings; g.settingsTab = 0; revision++; return; }
  if (!n) return; const uint32_t uid = p.mod[size_t(g.selected)].uid;
  if (shift2 && dx) {   // CABLE BY CABLE
    if (dx > 0) { UniCable c; if (!uniCableAdd(p, fresh(0x77e1u), g.limits, c, &g.movedCables)) { plain(int(p.cable.size()) >= UniCablesMax ? "NO MORE CABLES" : "NOTHING TO CONNECT", 900); return; } g.lastCable = c; ++g.cableSerial; g.cableGlow = 1; changed(); g.selected = c.to; g.knob = c.in >= UniKnob ? c.in - UniKnob : 0; say("CABLE " + std::to_string(p.cable.size()) + (g.movedCables.empty() ? "" : ", " + std::to_string(g.movedCables.size()) + " MOVED"), uniCableName(p, c)); }
    else { if (!uniCableRemove(p, fresh(0x19b3u))) { plain("NO CABLES", 800); return; } g.cableGlow = 0; changed(); follow(uid); g.knob = std::min(g.knob, std::max(0, uniKind(p.mod[size_t(g.selected)].kind).params - 1)); say("CABLES", std::to_string(p.cable.size())); }
    return;
  }
  if (shift2 && dy) {   // a module more, a module less
    if (dy < 0) { int at = 0; if (!uniAdd(p, g.selected, fresh(0x4d2fu), g.limits, at)) { plain("THE RACK IS FULL", 900); return; } g.selected = at; g.knob = 0; changed(); say("NEW MODULE", uniKind(p.mod[size_t(at)].kind).name); }
    else if (p.mod[size_t(g.selected)].kind != UkOut) g.confirmRemove = true; revision++; return;
  }
  if (shift && (dx || dy)) {
    const int row = p.mod[size_t(g.selected)].row;
    if (dx) { const int to = g.selected + dx; if (to >= 0 && to < n && p.mod[size_t(to)].row == row) g.selected = to; }
    else { int x[2] = {0, 0}, here = 0; for (int k = 0; k < n; ++k) { const auto &m = p.mod[size_t(k)]; const int w = uniPanelWidth(m.kind); if (k == g.selected) here = x[m.row] + w / 2; x[m.row] += w; } x[0] = x[1] = 0; int best = -1, far = 1 << 30; for (int k = 0; k < n; ++k) { const auto &m = p.mod[size_t(k)]; const int w = uniPanelWidth(m.kind), d = std::abs(x[m.row] + w / 2 - here); x[m.row] += w; if (m.row == (dy > 0 ? 1 : 0) && m.row != row && d < far) { far = d; best = k; } } if (best >= 0) g.selected = best; }
    g.knob = 0; revision++; return;
  }
  if (wheel) return;   // (F1 / F2: undo and redo, before this is asked)
  const auto &d = uniKind(p.mod[size_t(g.selected)].kind); g.knob = std::clamp(g.knob, 0, std::max(0, d.params - 1));
  if (a == Action::Enter) { if (!uniSwap(p, g.selected, fresh(0x62d5u), g.limits)) { plain("NO OTHER", 700); return; } g.knob = 0; changed(); say(d.name, uniKind(p.mod[size_t(g.selected)].kind).name); return; }
  if (!d.params) return;
  if (dy) { g.knob = (g.knob + dy + d.params) % d.params; revision++; return; }
  if (dx) {
    const double now = clockNow(); g.turns = g.turned == dx && now - g.turnedAt < .22 ? g.turns + 1 : 0; g.turned = dx; g.turnedAt = now; float &v = p.mod[size_t(g.selected)].v[size_t(g.knob)]; const auto &q = d.p[size_t(g.knob)]; v = uniStep(q, v, dx, g.turns > 7 && q.law != UlStep); ++g.touched; changed();
    notice = q.name; noticeDetail = uniValueText(q, v); noticeMs = 900; noticeDetailSerial = ++noticeSerial;
  }
}
} // namespace amalthea
