// SPDX-License-Identifier: GPL-3.0-or-later
// SEANCE's controls (docs/SEANCE.md).
//   PIECE   PLAY. LEFT / RIGHT a section, ENTER goes there. UP / DOWN DENSITY. SHIFT + UP / DOWN DISTANCE from the source. SHIFT + LEFT / RIGHT LENGTH.
//           A  KEEP: the section that plays, until now, into the archive.    FUNC + A  HOLD: the section goes on until let go.
//           RENDERED, once it is finished: A keeps the piece as a file. Unsaved, it goes with the next one. What the arrows set would have it
//           rendered again, so there they only choose a section: LENGTH, DENSITY and DISTANCE are in the settings.
//           X held  the section otherwise.    SHIFT + X held  a new piece.    FUNC + X held  a variation.
//   B       PIECE (MODE, FORM, MANNER, ENGINEs), SOUNDS (one to four instruments, ROOM, EFFECTS), PLAY (COMPLEXITY and CONTINUOUS among it), FX (the master REVERB, DELAY and COMPRESSOR,
//           in saved files or not) and SPEAKERS (AUTO: the parts share themselves out among the speakers there are, X otherwise; or an OUT for SOUNDS and each ENGINE; then the outputs); F1 / F2 between them.
//   Y       LIFEBLOOD (LIVE), an input for SOUNDS and one for each ENGINE; BACK or F1 returns.
//   Bottom-middle    SNAPSHOTS, with SHIFT SESSIONS.    The left stick (Brick Pro), LIVE: DISTANCE across, DENSITY up and down. (RENDERED: a nudge
//           of it would have the whole piece rendered again.)
#include "core.hpp"
#include "lifeblood.hpp"
#include "seance.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
namespace amalthea {
namespace { void part(float &v, float by, float lo, float hi) { v = std::clamp(std::round((v + by) * 100) / 100, lo, hi); } }
void Editor::openSeance() {
  static uint64_t births = 0; if (!seance) { seance = std::make_shared<SeanceState>(); seance->born = ++births; uint32_t s = project.seed ^ 0x5ea9ceu ^ uint32_t(births * 0x9e3779b9u); if (entropy) s ^= randomNext(entropy); seanceBlank(*seance, s ? s : 1); seanceLifeblood.reset(); }
  if (!parliamentMode) seanceNetwork();
  seanceMode = true; page = Page::SeancePiece; seance->playing = false; ++seance->revision;
}
void Editor::seanceNetwork() {
  if (!seanceLifeblood) { seanceLifeblood = std::make_shared<LifebloodSession>(); lbBypass = false; lbVertex = LifebloodTrackBase; }
  lifeblood = seanceLifeblood; if (!lifeblood->network.generation) lifeblood->network.generation = ++lbGeneration; seanceInputs();
}
// LIFEBLOOD's inputs: SOUNDS, then the engines there are. The vessels of the others stay as they are when one comes or goes.
void Editor::seanceInputs() {
  if (parliamentMode || !seance || !seanceLifeblood) return; auto &s = *seanceLifeblood; auto &n = s.network; const int many = 1 + int(seance->plan.engines.size()); if (lifeblood == seanceLifeblood) lbInputs = many;
  if (n.inputs != many) { lifebloodMoveInputs(n, many, s.seed); lifebloodInputLanes(n, s.seed); revision++; } if (!n.live(lbVertex)) lbVertex = LifebloodTrackBase;
}
std::string Editor::seanceInputName(int k) const { return k == 0 || !seance ? "SOUNDS" : k <= int(seance->plan.engines.size()) ? seanceEngineName(seance->plan.engines[size_t(k - 1)]) : "ENGINE " + std::to_string(k); }
bool Editor::seanceSticksHere() const { return seanceMode && seance && seance->mode == SmLive && page == Page::SeancePiece && !(shift && shift2) && exitStage == ExitStage::None && !powerPrompt; }
bool Editor::seanceSticks(const std::array<float, 4> &s, double dt) {
  if (!seanceSticksHere() || shift) return false; auto &q = seance->steer; auto push = [](float v) { const float a = std::fabs(v), k = std::clamp((a - .22f) / .78f, 0.f, 1.f); return (v < 0 ? -1.f : 1.f) * k; }; const auto was = q; const float x = push(s[0]), y = push(s[1]);
  if (std::fabs(x) > std::fabs(y)) q.distance = std::clamp(q.distance + x * float(dt) * .7f, 0.f, 1.f); else if (y != 0) q.density = std::clamp(q.density + y * float(dt) * .7f, 0.f, 1.f); if (q == was) return false; ++seance->revision; revision++; return true;
}
void Editor::seanceAction(Action a) {
  if (!seance) openSeance(); auto &g = *seance; const bool seated = parliamentMode;   // (ORCHESTRA's: PLAY, the banks and the way out are its own)
  struct Follow { Editor &e; ~Follow() { e.seanceInputs(); } } follow{*this};   // (however many engines there are now, LIFEBLOOD has an input for each)
  auto &p = g.plan; const int many = int(p.sections.size());
  auto say = [&](const std::string &name, const std::string &value) { notice = name; noticeDetail = value; noticeMs = 900; noticeDetailSerial = ++noticeSerial; }; auto plain = [&](const std::string &text, int ms = 1100) { notice = text; noticeDetail.clear(); noticeMs = ms; ++noticeSerial; };
  auto changed = [&] { ++g.revision; revision++; }; auto home = [&] { page = Page::SeancePiece; g.sessionNew = false; }; if (seated) g.settingsTab = std::min(g.settingsTab, seanceTabs(true) - 1);
  auto fresh = [&](uint32_t salt) { uint32_t s = p.seed ^ uint32_t(g.revision * 0x9e3779b9u) ^ salt; if (entropy) { const uint64_t now = uint64_t(std::chrono::steady_clock::now().time_since_epoch().count()); entropy ^= uint32_t(now ^ now >> 32); if (!entropy) entropy = 0x6d2b79f5u; s ^= randomNext(entropy); } return s ? s : 1u; };
  auto jump = [&](int k) { g.section = std::clamp(k, 0, many - 1); g.skipTo = g.section; ++g.skips; };
  if (a == Action::ShiftDown || a == Action::ShiftUp) { shift = a == Action::ShiftDown; revision++; return; }
  if (a == Action::Shift2Down || a == Action::Shift2Up) { shift2 = a == Action::Shift2Down; revision++; return; }
  if (a == Action::Play) { g.playing = !g.playing; ++g.revision; plain(g.playing ? "PLAY" : "STOP", 600); revision++; return; }
  if ((a == Action::Back || a == Action::Home) && inLifeblood()) { if (page == Page::LifebloodField) home(); else page = Page::LifebloodField; revision++; return; }
  if (a == Action::Master) { if (seated) return; if (g.mode == SmRendered) { plain("LIFEBLOOD IS LIVE", 1100); return; } seanceNetwork(); if (!g.lifeblood) { g.lifeblood = true; changed(); } page = Page::LifebloodField; lbVertex = LifebloodTrackBase; revision++; return; }
  if (a == Action::Back || a == Action::Home) { home(); revision++; return; }
  if (int(page) < int(Page::SeancePiece) || int(page) > int(Page::SeanceSettings)) page = Page::SeancePiece;
  auto toggle = [&](Page to) { const bool in = page == to; home(); if (!in) page = to; revision++; };
  if (a == Action::Session) { toggle(Page::SeanceSessions); return; } if (a == Action::Patterns) { toggle(Page::SeanceSnapshots); return; }
  const int dx = a == Action::Right ? 1 : a == Action::Left ? -1 : 0, dy = a == Action::Down ? 1 : a == Action::Up ? -1 : 0, wheel = a == Action::NextTrack ? 1 : a == Action::PrevTrack ? -1 : 0;
  const bool canSave = !seated && g.mode == SmRendered && g.view.savable, made = !seated && g.mode == SmRendered && (g.view.making || g.view.savable || g.view.saved || g.view.saving);   // made: there is a render, or one on its way
  if (a == Action::RandomizeColumn) {   // the draws: no level, key or hand's setting is touched
    if (shift && shift2) return; const uint32_t s = fresh(0x5a17c3e9u);
    if (shift) { p = seanceDraw(s); g.section = 0; g.hold = false; if (g.playing) jump(0); page = Page::SeancePiece; changed(); say(seanceFormName(p.form), seanceSetNames(p)); return; }
    if (shift2) { seanceVary(p, s); page = Page::SeancePiece; changed(); say("VARIATION", seanceFormName(p.form)); return; }
    if (page == Page::SeanceSettings && g.settingsTab == StSpeakers && !seated) {   // SOUNDS and the engines shared out among the pairs of speakers there are
      if (g.dealt) { const int n = int(seancePlaces(speakerMap.present).size()); if (n < 2) { plain("ONE PAIR OF SPEAKERS", 1000); return; } g.deal = (g.deal + 1 + s % uint32_t(n - 1)) % uint32_t(n); changed(); plain("EACH ON ITS SPEAKERS", 1100); return; }
      std::vector<int> pairs{0}; for (int o = trackOutStep(0, 1, speakerMap.present); o != 0 && pairs.size() < 32; o = trackOutStep(o, 1, speakerMap.present)) if (o < TrackOutPairs) pairs.push_back(o); if (pairs.size() < 2) { plain("ONE PAIR OF SPEAKERS", 1000); return; }
      const size_t from = s % pairs.size(); for (size_t k = 0; k < g.out.size(); ++k) g.out[k] = uint8_t(pairs[(from + k) % pairs.size()]); changed(); plain("EACH ON ITS SPEAKERS", 1100); return;
    }
    if (page != Page::SeancePiece) return; seanceRedraw(p, g.section, s); if (g.playing && g.view.section == g.section) jump(g.section); changed(); say("SECTION " + std::to_string(g.section + 1), seancePartName(p.sections[size_t(g.section)].part)); return;
  }
  if (page == Page::SeanceSessions) {
    int &slot = g.sessionSlot;
    if (g.sessionNew) { if (dy > 0 || dx) { g.sessionNew = false; revision++; } else if (a == Action::Cancel) { home(); revision++; } else if (a == Action::Enter) { seance.reset(); openSeance(); plain("NEW SESSION", 1000); revision++; } return; }
    if (dy < 0 && slot < 8) { g.sessionNew = true; revision++; return; } if (dx) slot = (slot + dx + SeanceSessionSlots) % SeanceSessionSlots; if (dy) slot = (slot + dy * 8 + SeanceSessionSlots) % SeanceSessionSlots;
    if (a == Action::Cancel) home(); if (a == Action::Enter || a == Action::TrackSettings) { page = Page::SeanceSettings; g.settingsTab = StPlay; g.settingsField = 0; } if (a == Action::LoadSession) g.sessionRequest = 1; if (a == Action::SaveSession) g.sessionRequest = 2; revision++; return;
  }
  if (page == Page::SeanceSnapshots) {
    int &slot = g.snapSlot; if (dx) slot = (slot + dx + SeanceSnapshots) % SeanceSnapshots; if (dy) slot = (slot + dy * 8 + SeanceSnapshots) % SeanceSnapshots; if (a == Action::Cancel || a == Action::TrackSettings) home();
    if (a == Action::SavePattern) { auto k = seanceStore(g); if (seanceLifeblood) { k->network = std::make_shared<const LifebloodState>(lifebloodState(*seanceLifeblood)); k->bypass = lbBypass; } if (g.playing) k->section = std::clamp(g.view.section, 0, many - 1); g.snap[size_t(slot)] = k; g.activeSnap = slot; say("SNAPSHOT " + std::to_string(slot + 1), "STORED"); }
    if (a == Action::LoadPattern || a == Action::Enter) { const auto keep = g.snap[size_t(slot)]; if (!keep) { plain("EMPTY SNAPSHOT", 800); return; } const bool was = g.playing; seanceTake(g, *keep); if (keep->network && seanceLifeblood) { lifebloodApply(*seanceLifeblood, *keep->network); seanceLifeblood->network.generation = ++lbGeneration; lbBypass = keep->bypass; } if (was && g.playing) jump(g.section); g.activeSnap = slot; changed(); say("SNAPSHOT " + std::to_string(slot + 1), "RECALLED"); }
    revision++; return;
  }
  if (page == Page::SeanceSettings) {
    if (wheel) { g.settingsTab = (g.settingsTab + wheel + seanceTabs(seated)) % seanceTabs(seated); g.settingsField = 0; revision++; return; } if (a == Action::Cancel || a == Action::TrackSettings || a == Action::Enter) { home(); revision++; return; }
    if (g.settingsTab == StSpeakers) {   // where the parts go, then what each output plays: one list, UP / DOWN through all of it
      const int parts = 2 + int(p.engines.size()), outputs = speakerFields(speakerMap), all = parts + outputs; g.speakersField = std::clamp(g.speakersField, 0, all - 1); if (dy) { g.speakersField = (g.speakersField + dy + all) % all; revision++; return; } if (!dx) return;
      if (g.speakersField == 0 || (g.speakersField < parts && g.dealt)) { if (g.dealt) for (int k = 0; k < SeanceOuts; ++k) g.out[size_t(k)] = seancePartOut(g, k, speakerMap.present); g.dealt = g.speakersField == 0 && !g.dealt; if (g.speakersField == 0) { changed(); return; } }   // (the hand goes on from where they are)
      if (g.speakersField < parts) { auto &o = g.out[size_t(g.speakersField - 1)]; o = uint8_t(trackOutStep(o, dx, speakerMap.present)); changed(); return; }
      int field = g.speakersField - parts; bool moved = false; if (speakersAction(g.speakers, field, a, moved) && moved) revision++; return;
    }
    if (dy) { g.settingsField = (g.settingsField + dy + seanceTabFields(g.settingsTab, seated)) % seanceTabFields(g.settingsTab, seated); revision++; return; } if (!dx) return; const bool far = shift || shift2; const float by = float(dx) * (far ? .1f : .01f); const int f = seanceTabFirst(g.settingsTab, seated) + g.settingsField;
    switch (f) {
      case SnMode: g.mode = g.mode == SmLive ? SmRendered : SmLive; g.playing = false; break;
      case SnForm: { const auto sets = p.sets; const int manner = p.manner; auto kind = [](int f) { return f >= SeanceWrittenForms ? 2 : seanceElectronicForm(f) ? 1 : 0; }; const int was = kind(p.form); p = seanceDraw(p.seed, (p.form + dx * (far ? 5 : 1) + SeanceForms) % SeanceForms); if (was == kind(p.form) && was < 2) p.sets = sets; p.manner = manner;   // (a written one has the instruments it is written for)
        g.section = 0; if (!seated) g.playing = false; else if (g.playing) jump(0); break; }
      case SnManner: if (p.form >= SeanceWrittenForms) { plain("WRITTEN: NO MANNER", 1000); return; } p.manner = (p.manner + dx + SeanceManners) % SeanceManners; break; case SnInFile: g.fxInFile = dx > 0; break;
      case SnSounds1: case SnSounds2: case SnSounds3: case SnSounds4: {   // as the engines: the first is always there, no instrument twice
        const int k = f - SnSounds1, all = seanceAllSets(); if (k > int(p.sets.size())) { plain("SOUNDS " + std::to_string(k) + " FIRST", 800); return; } const bool there = k < int(p.sets.size()); int c = there ? p.sets[size_t(k)] : dx > 0 ? -1 : all; auto taken = [&](int v) { for (int i = 0; i < int(p.sets.size()); ++i) if (i != k && p.sets[size_t(i)] == v) return true; return false; };
        do c += dx; while (c >= 0 && c < all && taken(c)); if (c < 0 || c >= all) { if (k && there && k + 1 == int(p.sets.size())) { p.sets.pop_back(); break; } if (!there) return; c = dx > 0 ? -1 : all; do c += dx; while (taken(c)); } if (there) p.sets[size_t(k)] = c; else p.sets.push_back(c); break; }
      case SnEngine1: case SnEngine2: case SnEngine3: {   // the first is always there, but in the electronic forms; past the ends of the list the others are NONE
        const int k = f - SnEngine1, all = seanceEngineChoices(); if (p.form >= SeanceWrittenForms) { plain("WRITTEN: NO ENGINES", 1000); return; } if (k > int(p.engines.size())) { plain("ENGINE " + std::to_string(k) + " FIRST", 800); return; } const bool there = k < int(p.engines.size()); int c = there ? seanceEngineChoice(p.engines[size_t(k)]) + dx * (far ? 5 : 1) : dx > 0 ? 0 : all - 1;
        if (there && (c < 0 || c >= all)) { if ((k || p.form >= SeanceElectronicForms) && k + 1 == int(p.engines.size())) { p.engines.pop_back(); for (auto &s : p.sections) s.lead = std::min(s.lead, std::max(0, int(p.engines.size()) - 1)); break; } c = (c + all) % all; } while (!seanceEngineThere(seanceEngineAt(c, 1))) c = (c + dx + all) % all; const auto e = seanceEngineAt(c, fresh(0x91u + uint32_t(k))); if (there) p.engines[size_t(k)] = e; else p.engines.push_back(e); break; }
      case SnLevel: part(g.level, by, 0, 1); break; case SnLength: part(g.steer.length, by * 5, .4f, 2.5f); break; case SnDensity: part(g.steer.density, by * (far ? 1 : 5), 0, 1); break; case SnDistance: part(g.steer.distance, by * (far ? 1 : 5), 0, 1); break; case SnComplexity: part(g.steer.complexity, by * (far ? 1 : 5), 0, 1); break; case SnGoesOn: g.goesOn = dx > 0; if (!g.goesOn) g.next.reset(); break; case SnRoom: part(g.steer.room, by * (far ? 1 : 5), 0, 1); break; case SnEffects: part(g.steer.effects, by * (far ? 1 : 5), 0, 1); break;
      case SnRoot: g.root = (g.root + dx + 12) % 12; break; case SnScale: g.scale = (g.scale + dx + Scales) % Scales; break;
      default: if (f >= SnFx) { const auto o = seanceFxPlace(f); granolaFxStep(g.fx, o.tab, o.field, dx, far, ChSeance); } break;
    }
    changed(); return;
  }
  // ---- the piece
  if (a == Action::TrackSettings) { page = Page::SeanceSettings; g.settingsField = 0; revision++; return; }
  if (a == Action::ColumnSettings) { if (shift) return; if (shift2) { g.hold = !g.hold; changed(); plain(g.hold ? "HOLD" : "GOES ON", 900); } else { if (seated) { plain("FUNC + PLAY RECORDS", 1100); return; } if (g.mode == SmRendered) { if (canSave) { g.saveRequest = 1; undoQuiet = true; revision++; } else plain(g.view.saving ? "STILL SAVING" : g.view.saved ? "SAVED ALREADY" : g.view.making ? "STILL RENDERING" : "NOT RENDERED YET", 1100); return; } g.keepRequest = 1; revision++; } return; }
  if (wheel || (dx && !shift && !shift2)) { const int all = std::max(1, many); g.section = (g.section + (wheel ? wheel : dx) + all) % all; revision++; return; }
  if (a == Action::Enter) { if (shift || shift2) return; const bool was = g.playing; if (!seated) g.playing = true; if (was) jump(g.section); ++g.revision; undoQuiet = true; say("SECTION " + std::to_string(g.section + 1), seancePartName(p.sections[size_t(g.section)].part)); revision++; return; }
  if (made && (dx || dy)) { plain("IN SETTINGS", 900); return; }   // (a finished piece is not thrown away by an arrow)
  if (dx && shift) { part(g.steer.length, float(dx) * .1f, .4f, 2.5f); changed(); say("LENGTH", seanceFieldText(g, SnLength)); return; }
  if (dy) { if (shift) { part(g.steer.distance, -float(dy) * .05f, 0, 1); say("DISTANCE", seanceFieldText(g, SnDistance)); } else { part(g.steer.density, -float(dy) * .05f, 0, 1); say("DENSITY", seanceFieldText(g, SnDensity)); } changed(); return; }
}
} // namespace amalthea
