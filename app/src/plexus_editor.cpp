// PLEXUS's controls (docs/PLEXUS.md). One rule on every page: the cross moves over the controls, ENTER presses a switch
// or takes hold of a knob, the cross then turns it (LEFT / RIGHT finely, UP / DOWN coarsely), ENTER lets it go.
//   PANEL      the pedal. ENTER on a switch presses it, held as long as ENTER is. F1 / F2 turn the knob under the cursor
//              without taking hold of it. GAME flashes the number it would take: ENTER takes it. SCROLL taken
//              hold of: LEFT / RIGHT go back and forward through the loop's takes, ENTER keeps the one heard, L2 or R2 goes back to now. The display: ENTER opens LOAD. AUDIO IN: ENTER opens INPUT.
//   Anywhere   A RECORD, B OVERDUB, Y MULTIPLY; with FUNC REPLACE, INSERT, MUTRIG; SHIFT + Y READ FX: pressed and let go,
//              as a foot would. X tapped UNDO, FUNC + X tapped RESET. PLAY starts from the trig point, and stops.
//              (In GAME EDIT and FX EDIT they choose the switch edited, as on the pedal.)
//   X held     draws what the cursor is on; SHIFT + X a whole new Game of any recipe; FUNC + X a variation.
//   Bottom-middle SNAPSHOTS, with SHIFT SESSIONS, with FUNC SETTINGS. L2 the panel; R2 one step back.
#include "core.hpp"
#include "parliament.hpp"
#include "plexus.hpp"
#include <algorithm>
#include <cmath>
namespace amalthea {
namespace {
bool holdsFx(const PlexusState &g, int sw) { return g.now.game.sw[size_t(std::clamp(sw, 0, PlexusSwitches - 1))].func == PfReadFx; }
int firstFx(const PlexusState &g) {   // the ReadFX to edit: the one sounding, the one edited last, the first there is
  if (g.report.fxSwitch >= 0 && g.report.fxSwitch < PlexusSwitches && holdsFx(g, g.report.fxSwitch)) return g.report.fxSwitch;
  if (holdsFx(g, g.editSwitch)) return g.editSwitch;
  for (int k : {int(PsReadFx), int(PsUndo), int(PsReset), int(PsMutrig), int(PsMultiply), int(PsInsert), int(PsReplace), int(PsOverdub), int(PsRecord)}) if (holdsFx(g, k)) return k;
  return -1;
}
std::string percent(float v) { return std::to_string(int(std::lround(v * 100))) + "%"; }
} // namespace

void Editor::openPlexus() {
  static uint64_t births = 0;
  if (!plexus) {
    plexus = std::make_shared<PlexusState>();
    uint32_t s = project.seed ^ 0x504c5853u;
    if (entropy) s ^= randomNext(entropy);
    plexus->born = ++births;
    plexusBlank(*plexus, s);
  }
  plexusMode = true;
  page = Page::PlexusPanel;
  if (plexus->now.playing) plexusSend(*plexus, PcPlay, 0);
  plexus->now.playing = false;
  ++plexus->revision;
}
// The right stick (Brick Pro): pushed up it is the pedal, a flick left or right a step of SCROLL; its click applies it.
bool Editor::plexusStickHere() const { return plexusMode && plexus && !inLifeblood(); }
void Editor::plexusStick(float x, float y) {
  if (!plexusStickHere()) return;
  auto &g = *plexus;
  const float up = std::clamp((-y - .12f) / .8f, 0.f, 1.f);
  if (std::fabs(up - g.stick) > .004f || (up == 0 && g.stick != 0)) { g.stick = up; ++g.moves; }
  if (std::fabs(x) < .35f) g.stickFlicked = false;
  else if (std::fabs(x) > .7f && !g.stickFlicked) { g.stickFlicked = true; plexusAutoHands(g); plexusSend(g, PcScroll, x > 0 ? 1 : -1); }
}
void Editor::plexusStickClick() { if (plexusStickHere()) { plexusAutoHands(*plexus); plexusSend(*plexus, PcScrollApply); } }
// AUTO, by A held or by its switch. On: a stopped looper starts. Off: what it is playing stays.
void Editor::plexusSetAuto(bool on) {
  if (!plexus || plexus->now.autoOn == on) return;
  auto &g = *plexus;
  if (on && !g.now.playing) {
    if (parliamentMode && parliament && parliament->focus >= 0) { parliament->seat[size_t(parliament->focus)].playing = true; ++parliament->revision; }
    g.now.playing = true; plexusSend(g, PcPlay, 1);
  }
  plexusAutoSet(g, on, g.seed ^ uint32_t(g.revision * 0x9e3779b9u) ^ (entropy ? randomNext(entropy) : 0u));
  say(on ? "AUTO ON" : "AUTO OFF"); noticeMs = 900; revision++;
}
bool Editor::plexusHold(double now) {
  if (!plexusMode && !parliamentMode) return false;
  if (plexus) plexus->editing = page == Page::PlexusGame || page == Page::PlexusFx || plexus->saving || plexus->turnGame;
  if (!plexus || !plexus->aHeld) return false;
  auto &g = *plexus;
  if (g.aSince <= 0) { g.aSince = now; return false; }
  if (now - g.aSince < .6) return false;
  g.aHeld = g.aLate = false; g.padSwitch[1] = -1;       // (it was no tap: RECORD is not pressed)
  plexusSetAuto(!g.now.autoOn);
  return true;
}

void Editor::plexusAction(Action a) {
  if (!plexus) openPlexus();
  auto &g = *plexus;
  auto say = [&](const std::string &name, const std::string &value) { notice = name; noticeDetail = value; noticeMs = 900; noticeDetailSerial = ++noticeSerial; };
  auto plain = [&](const std::string &text, int ms = 1100) { notice = text; noticeDetail.clear(); noticeMs = ms; ++noticeSerial; };
  auto changed = [&] { ++g.revision; revision++; };
  auto edited = [&] { g.gameChanged = true; changed(); };
  auto fresh = [&](uint32_t salt) {
    uint32_t seed = g.seed ^ uint32_t(g.revision * 0x9e3779b9u) ^ salt;
    if (entropy) seed ^= randomNext(entropy);
    return seed ? seed : 1u;
  };
  auto setPan = [&](float v) {
    if (g.report.scrolling && g.report.scroll > 0) { g.report.takePan = v; plexusSend(g, PcTakePan, int(std::lround(v * 100)) + 100); say("TAKE PAN", plexusPanText(v)); revision++; return; }
    g.now.layerPan = v; g.self.panHome = v; g.self.panKnown = g.self.panSet = true; changed(); say("LAYER PAN", plexusPanText(v));
  };
  auto let = [&] { if (g.preview) { g.preview = false; ++g.moves; } g.grab = false; g.turnGame = 0; };
  auto toPanel = [&] { page = Page::PlexusPanel; g.sessionNew = g.saving = false; let(); };
  // a foot on a switch: a function that records or rewrites starts a stopped looper
  // While AUTO plays the switches do what the panel says, whatever Game it has loaded.
  auto printed = [](int sw) { switch (sw) { case PsRecord: return int(PfRecord); case PsOverdub: return int(PfOverdub); case PsReplace: return int(PfReplace); case PsInsert: return int(PfInsert); case PsMultiply: return int(PfMultiply); case PsMutrig: return int(PfMutrig); case PsReadFx: return int(PfReadFx); default: return int(PfNone); } };
  auto press = [&](int sw, bool late = false) {
    const int p = printed(sw);
    if (p != PfNone && (g.now.autoOn || (g.report.byHand && g.report.hand == p))) {
      int fx = -1;
      if (p == PfReadFx) {
        if (g.now.game.sw[PsReadFx].func == PfReadFx) fx = PsReadFx;
        for (int k = 0; k < PlexusSwitches && fx < 0; ++k) if (g.now.game.sw[size_t(k)].func == PfReadFx) fx = k;
        if (fx < 0) { plain("NO FX", 700); return; }
      }
      plexusAutoHands(g, p); g.handDown[size_t(sw)] = true;
      if (!g.now.playing && p != PfReadFx) {
        if (parliamentMode && parliament && parliament->focus >= 0) { parliament->seat[size_t(parliament->focus)].playing = true; ++parliament->revision; }
        g.now.playing = true; plexusSend(g, PcPlay, 1);
      }
      if (fx >= 0) { g.handFx = fx; plexusSend(g, PcFx, fx | 256); } else plexusSend(g, PcHand, p | (late ? 64 : 0));
      revision++; return;
    }
    const int f = g.now.game.sw[size_t(sw)].func;
    if (f == PfNone) { plain("NONE", 500); return; }
    plexusAutoHands(g, f);
    if (!g.now.playing && plexusTwoStep(f)) {
      if (parliamentMode && parliament && parliament->focus >= 0) { parliament->seat[size_t(parliament->focus)].playing = true; ++parliament->revision; }
      g.now.playing = true; plexusSend(g, PcPlay, 1);
    }
    plexusSend(g, late ? PcPressLate : PcPress, sw);
    revision++;
  };
  auto lift = [&](int sw) {
    if (g.handDown[size_t(sw)]) {
      g.handDown[size_t(sw)] = false; const int p = printed(sw);
      if (p == PfReadFx) { if (g.handFx >= 0) plexusSend(g, PcFx, g.handFx); g.handFx = -1; } else if (p == PfMutrig) plexusSend(g, PcHand, p | 32);
      revision++; return;
    }
    plexusSend(g, PcRelease, sw); revision++; };
  const bool editing_ = page == Page::PlexusGame || page == Page::PlexusFx;

  if (a == Action::ShiftDown || a == Action::ShiftUp) { shift = a == Action::ShiftDown; revision++; return; }
  if (a == Action::Shift2Down || a == Action::Shift2Up) { shift2 = a == Action::Shift2Down; revision++; return; }

  // ---- the pads: A, B, Y pressed and let go
  if (a >= Action::PerfXDown && a <= Action::PerfYUp) {
    const int i = int(a) - int(Action::PerfXDown), pad = i / 2;   // X A B Y
    const bool down = i % 2 == 0;
    auto &held = g.padSwitch[size_t(pad)];
    if (!down && pad == 1 && g.aHeld) {               // let go: it was a tap, and RECORD began when it was pressed
      g.aHeld = false; if (g.aLate) { g.aLate = false; press(PsRecord, true); }
    }
    if (!down) { if (held >= 0) { const int sw = held; held = -1; if (sw < PlexusSwitches) lift(sw); } return; }
    int sw = pad == 1 ? (shift2 ? PsReplace : PsRecord) : pad == 2 ? (shift2 ? PsInsert : PsOverdub) : pad == 3 ? (shift ? PsReadFx : shift2 ? PsMutrig : PsMultiply) : -1;
    if (sw < 0 || g.saving) return;
    if (editing_) {   // the switch to edit
      if (page == Page::PlexusFx && !holdsFx(g, sw)) { plain(std::string("NO FX ON ") + plexusSwitchPrint(sw), 900); return; }
      g.editSwitch = sw; g.gameParams = false; g.grab = false; if (g.preview) ++g.moves;
      revision++; return;
    }
    held = int8_t(sw);
    if (sw == PsRecord && (g.now.autoOn || !g.now.game.sw[PsRecord].sustain)) {   // A: RECORD, or held AUTO. What begins waits for the tap; what ends does not
      g.aHeld = true; g.aSince = 0;
      if ((g.now.autoOn || g.now.game.sw[PsRecord].func == PfRecord) && (g.report.recorded <= 0 || g.report.func != PfRecord)) { g.aLate = true; plexusSend(g, PcMark); revision++; return; }
    }
    press(sw); return;
  }
  if (a == Action::EnterUp) { if (g.enterSwitch >= 0) { const int sw = g.enterSwitch; g.enterSwitch = -1; lift(sw); } return; }
  if (a == Action::Play) {
    g.now.playing = !g.now.playing; plexusSend(g, PcPlay, g.now.playing);
    plain(g.now.playing ? "PLAY" : "STOP", 600); revision++; return;
  }

  // ---- GAME EDIT left with the Game changed: where to keep it (ENTER), or not (R2)
  if (g.saving) {
    if (a == Action::Home || a == Action::Back || a == Action::Cancel) { g.saving = g.gameChanged = false; toPanel(); revision++; return; }
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : a == Action::Down ? 10 : a == Action::Up ? -10 : 0;
    if (d) g.saveNumber = PlexusFactoryGames + 1 + (g.saveNumber - PlexusFactoryGames - 1 + d + 98) % (PlexusGames - PlexusFactoryGames);
    if (a == Action::Enter) {
      g.user[size_t(g.saveNumber - PlexusFactoryGames - 1)] = std::make_shared<PlexusGame>(g.now.game);
      g.now.gameNumber = g.saveNumber; g.gameChanged = false; toPanel(); changed();
      say("GAME " + std::to_string(g.saveNumber), "SAVED");
    }
    revision++; return;
  }
  auto leaveEdit = [&] {   // (the pedal asks when its GAME EDIT is left)
    if (!g.gameChanged) { toPanel(); return; }
    let(); g.saving = true;
    if (g.now.gameNumber > PlexusFactoryGames) g.saveNumber = g.now.gameNumber;
    else for (int k = 0; k < int(g.user.size()); ++k) if (!g.user[size_t(k)]) { g.saveNumber = PlexusFactoryGames + 1 + k; break; }
  };
  if ((a == Action::Back || a == Action::Home) && page == Page::PlexusPanel && g.report.scrolling) plexusSend(g, PcScroll, 10000);   // (SCROLL left: back to now)
  if (a == Action::Back) { if (editing_) leaveEdit(); else toPanel(); revision++; return; }
  if (a == Action::Home) {
    if (g.grab || g.turnGame) let();
    else if (page == Page::PlexusFx && g.fxFromGame) { let(); page = Page::PlexusGame; }
    else if (editing_) leaveEdit();
    else toPanel();
    revision++; return;
  }
  if (a == Action::Patterns) { const bool in = page == Page::PlexusSnapshots; toPanel(); if (!in) page = Page::PlexusSnapshots; revision++; return; }
  if (a == Action::Session) { const bool in = page == Page::PlexusSessions; toPanel(); if (!in) page = Page::PlexusSessions; revision++; return; }
  if (a == Action::Mixer) { const bool in = page == Page::PlexusSettings; toPanel(); if (!in) page = Page::PlexusSettings; revision++; return; }

  // ---- X: tapped UNDO (with FUNC RESET); held, the draws
  if (a == Action::RandomizerOptions && !shift) {
    plexusAutoHands(g);
    if (shift2) { plexusSend(g, PcReset); plain("RESET", 700); } else { plexusSend(g, PcUndo); plain("UNDO", 500); }
    revision++; return;
  }
  if (a == Action::RandomizeColumn) {
    let();
    if (shift && shift2) return;
    if (shift) {   // any recipe, a whole new Game
      uint32_t s = fresh(0x6b43a9b5u);
      int r = int(plexusNext(s) % uint32_t(PlexusRecipes));
      if (r == g.now.game.recipe) r = (r + 1) % PlexusRecipes;
      plexusDrawGame(g.now.game, r, plexusNext(s)); plexusCheck(g.now.game); ++g.gameSerial; g.now.gameNumber = 0;
      changed(); say("NEW GAME", plexusRecipeName(r)); return;
    }
    if (shift2) { plexusVaryGame(g.now.game, fresh(0x7feb352du)); plexusCheck(g.now.game); g.now.gameNumber = 0; changed(); say("VARIATION", g.now.game.name); return; }
    const uint32_t s = fresh(0x0b4e2f17u);
    if (editing_ && !g.gameParams) {
      if (page == Page::PlexusFx) { plexusDrawFx(g.now.game.sw[size_t(g.editSwitch)].fx, s, g.now.game.recipe); edited(); say(plexusSwitchPrint(g.editSwitch), "NEW FX"); }
      else { plexusDrawSwitch(g.now.game, g.editSwitch, s); plexusCheck(g.now.game); edited(); say(plexusSwitchPrint(g.editSwitch), plexusFuncName(g.now.game.sw[size_t(g.editSwitch)].func)); }
      return;
    }
    if (page != Page::PlexusPanel) return;
    if (g.now.autoOn) { plexusAutoShake(g); plain("SOMETHING ELSE", 700); revision++; return; }   // (AUTO: whatever it is at)
    const int sw = plexusSpotSwitch(g.spot);
    if (sw >= 0) { plexusDrawSwitch(g.now.game, sw, s); plexusCheck(g.now.game); changed(); say(plexusSwitchPrint(sw), holdsFx(g, sw) ? plexusFxSummary(g.now.game.sw[size_t(sw)].fx) : std::string(plexusFuncName(g.now.game.sw[size_t(sw)].func))); return; }
    switch (g.spot) {
      case SpGame: case SpGameEdit: plexusTakeGame(g, 1 + int(s % uint32_t(PlexusFactoryGames))); revision++; say("GAME " + std::to_string(g.now.gameNumber), g.now.game.name); break;
      case SpFxEdit: {
        const int k = firstFx(g);
        if (k < 0) { plain("NO READ FX", 800); break; }
        plexusDrawFx(g.now.game.sw[size_t(k)].fx, s, g.now.game.recipe); changed(); say(plexusSwitchPrint(k), plexusFxSummary(g.now.game.sw[size_t(k)].fx)); break;
      }
      case SpDryLoop: g.now.knob[PkDryLoop] = float(30 + s % 51) / 100; changed(); say("DRY / LOOP", percent(g.now.knob[PkDryLoop])); break;
      case SpDecay: g.now.knob[PkDecay] = s % 3 == 0 ? 1.f : float(40 + s / 3 % 56) / 100; ++g.decayMoves; changed(); say("DECAY", g.now.knob[PkDecay] >= .995f ? "INFINITE" : percent(g.now.knob[PkDecay])); break;
      case SpLayerPan: setPan(float(int(s % 41) - 20) / 20); break;
      case SpPedal: g.now.knob[PkPedal] = float(s % 101) / 100; changed(); say("PEDAL", percent(g.now.knob[PkPedal])); break;
      default: break;
    }
    return;
  }

  const int dx = a == Action::Right ? 1 : a == Action::Left ? -1 : 0, dy = a == Action::Down ? 1 : a == Action::Up ? -1 : 0;
  const int wheel = a == Action::NextTrack ? 1 : a == Action::PrevTrack ? -1 : 0;
  // a turn of what is held: fine, coarse (UP is more)
  const int turn = g.grab ? (dx ? dx : -dy * 10) : 0;

  // ---- SNAPSHOTS
  if (page == Page::PlexusSnapshots) {
    int &slot = g.snapSlot;
    if (dx) slot = (slot + dx + PlexusSnapshots) % PlexusSnapshots;
    if (dy) slot = (slot + dy * 8 + PlexusSnapshots) % PlexusSnapshots;
    if (a == Action::Cancel) { toPanel(); revision++; return; }
    if (a == Action::SavePattern) { g.store.push_back(slot); revision++; return; }   // (the main loop has its loop read, then stores it)
    if (a == Action::LoadPattern || a == Action::Enter) {
      if (!plexusRecall(g, slot)) { plain("EMPTY SNAPSHOT", 800); return; }
      say("SNAPSHOT " + std::to_string(slot + 1), "RECALLED");
    }
    revision++; return;
  }
  // ---- SESSIONS
  if (page == Page::PlexusSessions) {
    int &slot = g.sessionSlot;
    if (g.sessionNew) {
      if (dy > 0 || dx) { g.sessionNew = false; revision++; }
      else if (a == Action::Cancel) toPanel();
      else if (a == Action::Enter) { plexus.reset(); openPlexus(); plain("NEW SESSION", 1000); }
      return;
    }
    if (dy < 0 && slot < 8) { g.sessionNew = true; revision++; return; }
    if (dx) slot = (slot + dx + PlexusSessionSlots) % PlexusSessionSlots;
    if (dy) slot = (slot + dy * 8 + PlexusSessionSlots) % PlexusSessionSlots;
    if (a == Action::Cancel) { toPanel(); revision++; return; }
    if (a == Action::Enter) { page = Page::PlexusSettings; g.settingsTab = PstSession; revision++; return; }
    if (a == Action::LoadSession) g.sessionRequest = 1;
    if (a == Action::SaveSession) g.sessionRequest = 2;
    revision++; return;
  }
  // ---- SETTINGS: SESSION (LEVEL, PAN, the outputs; a seat: its sends), INPUT, SPEAKERS; F1 / F2 the tab
  if (page == Page::PlexusSettings) {
    const int tabs = parliamentMode ? 2 : int(PlexusSettingsTabs);
    g.settingsTab = std::clamp(g.settingsTab, 0, tabs - 1);
    if (wheel) { g.settingsTab = (g.settingsTab + wheel + tabs) % tabs; revision++; return; }
    if (a == Action::Cancel) { toPanel(); revision++; return; }
    if (g.settingsTab == PstSpeakers) {
      if (a == Action::Enter) { toPanel(); revision++; return; }
      bool moved = false; if (speakersAction(g.speakers, g.speakersField, a, moved) && moved) revision++;
      return;
    }
    const bool coarse = shift || shift2;
    if (g.settingsTab == PstInput) {
      const int lanes = parliamentMode ? 8 : std::clamp(g.inputTracks, 1, 16);
      if (dy) { g.inputRow = (g.inputRow + dy + PlexusInputRows) % PlexusInputRows; revision++; return; }
      auto &in = g.now.input;
      if (g.inputRow == PirTracks) {
        g.inputCol = std::clamp(g.inputCol, 0, lanes - 1);
        if (dx) g.inputCol = (g.inputCol + dx + lanes) % lanes;
        else if (a == Action::Enter) {
          if (parliamentMode && parliament && parliament->focus == g.inputCol) { plain("ITSELF", 700); return; }
          in.mask ^= uint16_t(1u << g.inputCol); changed();
        }
      } else if (g.inputRow == PirGain && dx) { in.gain = std::clamp(std::round((in.gain + dx * (coarse ? .1f : .01f)) * 100) / 100, 0.f, 2.f); changed(); say("INPUT GAIN", percent(in.gain)); }
      else if (g.inputRow == PirMono && (dx || a == Action::Enter)) { in.mono = dx ? dx > 0 : !in.mono; changed(); say("MONO", in.mono ? "ON" : "OFF"); }
      else if (a == Action::Enter) toPanel();
      revision++; return;
    }
    if (a == Action::Enter) { toPanel(); revision++; return; }
    int f[8]; const int nf = plexusSettingFields(parliamentMode, f);
    g.settingsField = std::clamp(g.settingsField, 0, nf - 1);
    if (dy) { g.settingsField = (g.settingsField + dy + nf) % nf; revision++; return; }
    if (!dx) return;
    const float by = dx * (coarse ? .1f : .01f);
    auto &n = g.now;
    auto to = [&](float &v, float lo, float hi) { v = std::clamp(std::round((v + by) * 100) / 100, lo, hi); };
    switch (f[g.settingsField]) {
      case PlfLevel: to(n.level, 0, 1); say("LEVEL", percent(n.level)); break;
      case PlfPan: { to(n.pan, -1, 1); const int q = int(std::lround(n.pan * 100)); say("PAN", q == 0 ? "CENTRE" : (q < 0 ? "L " : "R ") + std::to_string(std::abs(q))); break; }
      case PlfPace: to(n.autoPace, 0, 1); say("AUTO PACE", percent(n.autoPace)); break;
      case PlfDelay: to(n.delaySend, 0, 1); say("DELAY", percent(n.delaySend)); break;
      case PlfReverb: to(n.reverbSend, 0, 1); say("REVERB", percent(n.reverbSend)); break;
      default: { auto &o = n.out[f[g.settingsField] == PlfLoopOut ? 1 : 0]; o = uint8_t(trackOutStep(o, dx, speakerMap.present)); say(f[g.settingsField] == PlfLoopOut ? "LOOP OUT" : "DRY OUT", trackOutName(o)); break; }
    }
    changed(); return;
  }

  // ---- GAME EDIT: SWITCHES (a row each: what it does, when, held or pressed, its ReadFX) and PARAMETERS
  if (page == Page::PlexusGame) {
    if (a == Action::Cancel) { if (g.grab) let(); else leaveEdit(); revision++; return; }
    if (wheel) { g.gameParams = !g.gameParams; g.grab = false; revision++; return; }
    auto &game = g.now.game;
    if (g.gameParams) {
      if (a == Action::Enter) { g.grab = !g.grab; revision++; return; }
      if (turn) {
        const int d = plexusParamHigh(g.gameParam) > 20 ? turn : std::clamp(turn, -1, 1);
        plexusParamSet(game.p, g.gameParam, plexusParamGet(game.p, g.gameParam) + d); edited(); say(plexusParamName(g.gameParam), plexusParamText(game.p, g.gameParam)); return;
      }
      constexpr int Cols = 3;
      if (dx) g.gameParam = (g.gameParam + dx + PlexusParamCount) % PlexusParamCount;
      if (dy) { const int to = g.gameParam + dy * Cols; if (to >= 0 && to < PlexusParamCount) g.gameParam = to; else if (dy > 0 && g.gameParam / Cols < (PlexusParamCount - 1) / Cols) g.gameParam = PlexusParamCount - 1; }
      revision++; return;
    }
    // FUNC + UP / DOWN: the switch copied, and put on the one chosen then (the pedal's ReadFX copy)
    if (shift2 && dy) {
      if (dy < 0) { g.copyFrom = g.editSwitch; plain(std::string("COPY ") + plexusSwitchPrint(g.copyFrom), 900); }
      else if (g.copyFrom >= 0 && g.copyFrom != g.editSwitch) { game.sw[size_t(g.editSwitch)] = game.sw[size_t(g.copyFrom)]; edited(); say(plexusSwitchPrint(g.editSwitch), "PASTED"); }
      else plain("NOTHING COPIED", 800);
      revision++; return;
    }
    auto &sw = game.sw[size_t(g.editSwitch)];
    g.gameCol = std::clamp(g.gameCol, 0, 3);
    if (a == Action::Enter) {
      if (g.gameCol == 3) {
        if (sw.func != PfReadFx) { plain("NO READ FX", 800); return; }
        g.grab = false; g.fxFromGame = true; page = Page::PlexusFx;
      } else g.grab = !g.grab;
      revision++; return;
    }
    if (turn) {
      const int d = turn > 0 ? 1 : -1;
      if (g.gameCol == 0) { sw.func = uint8_t((sw.func + d + PlexusFuncs) % PlexusFuncs); if (!plexusFuncAllows(sw.func, sw.when)) sw.when = PwNow; say(plexusSwitchPrint(g.editSwitch), plexusFuncText(sw.func, sw.when)); }
      else if (g.gameCol == 1) {
        int w = sw.when;
        do w = (w + d + PlexusWhens) % PlexusWhens; while (!plexusFuncAllows(sw.func, w));
        sw.when = uint8_t(w); say(plexusSwitchPrint(g.editSwitch), plexusFuncText(sw.func, sw.when));
      } else { sw.sustain = !sw.sustain; say(plexusSwitchPrint(g.editSwitch), sw.sustain ? "SUSTAIN" : "TOGGLE"); }
      edited(); return;
    }
    if (dy) g.editSwitch = (g.editSwitch + dy + PlexusSwitches) % PlexusSwitches;
    if (dx) g.gameCol = (g.gameCol + dx + 4) % 4;
    revision++; return;
  }
  // ---- FX EDIT: a switch's ReadFX, every effect a tile. SHIFT + ENTER: heard while it is edited (the pedal's preview)
  if (page == Page::PlexusFx) {
    auto &fx = g.now.game.sw[size_t(g.editSwitch)].fx;
    if (a == Action::Cancel) { if (g.grab) let(); else leaveEdit(); revision++; return; }
    if (a == Action::Enter && shift) { g.preview = !g.preview; ++g.moves; plain(g.preview ? "PREVIEW" : "PREVIEW OFF", 700); revision++; return; }
    if (a == Action::Enter) { g.grab = !g.grab; revision++; return; }
    const int by = wheel ? wheel : turn;
    if (by) {
      const int lo = plexusFxLow(g.fxParam), hi = plexusFxHigh(g.fxParam);
      const int d = hi - lo <= 4 ? std::clamp(by, -1, 1) : hi - lo < 30 && std::abs(by) > 1 ? by / 10 * 4 : by;
      plexusFxSet(fx, g.fxParam, std::clamp(plexusFxGet(fx, g.fxParam) + d, lo, hi)); edited(); say(plexusFxParamName(g.fxParam), plexusFxText(fx, g.fxParam)); return;
    }
    constexpr int Cols = 3;
    if (dx) g.fxParam = (g.fxParam + dx + PlexusFxParams) % PlexusFxParams;
    if (dy) g.fxParam = (g.fxParam + dy * Cols + PlexusFxParams) % PlexusFxParams;
    revision++; return;
  }

  // ---- the PANEL
  auto turnBy = [&](int d, bool fine) {   // the knob under the cursor
    switch (g.spot) {
      case SpGame: {
        const int from = g.turnGame ? g.turnGame : g.now.gameNumber ? g.now.gameNumber : d > 0 ? 0 : 1;   // (from a drawn one: 1 or 99)
        g.turnGame = 1 + (from - 1 + d + PlexusGames * 2) % PlexusGames; break;
      }
      case SpScroll: plexusAutoHands(g); plexusSend(g, PcScroll, std::clamp(d, -4, 4)); break;
      case SpAuto: plexusSetAuto(d > 0); break;
      case SpResample: if (g.now.resample != (d > 0)) { g.now.resample = d > 0; ++g.moves; plain(d > 0 ? "RESAMPLE ON" : "RESAMPLE OFF", 900); } break;
      case SpLayerPan: {                                   // the layer to come, or the take SCROLL stands on
        const bool take = g.report.scrolling && g.report.scroll > 0;
        const float was = take ? g.report.takePan : g.now.layerPan, v = std::clamp(std::round(was * 20 + float(fine ? (std::abs(d) > 1 ? d / 2 : d) : d)) / 20, -1.f, 1.f);
        setPan(v); break;
      }
      case SpDryLoop: case SpDecay: case SpPedal: {
        float &v = g.now.knob[g.spot == SpDryLoop ? PkDryLoop : g.spot == SpDecay ? PkDecay : PkPedal];
        v = std::clamp(std::round((v + float(d) * (fine ? .01f : .05f)) * 100) / 100, 0.f, 1.f);
        if (g.spot == SpDecay) ++g.decayMoves;
        changed(); say(plexusSpotName(g.spot), g.spot == SpDecay && v >= .995f ? std::string("INFINITE") : percent(v)); break;
      }
      default: return false;
    }
    revision++; return true;
  };
  if (wheel) { turnBy(wheel, false); return; }
  if (turn) { turnBy(turn, true); return; }
  if (dx || dy) { g.turnGame = 0; g.spot = plexusSpotMove(g.spot, dx, dy); revision++; return; }
  if (a == Action::Cancel) { if (g.report.scrolling) plexusSend(g, PcScroll, 10000); let(); revision++; return; }   // (SCROLL: back to now)
  if (a == Action::Enter) {
    const int sw = plexusSpotSwitch(g.spot);
    if (sw >= 0) { g.enterSwitch = sw; press(sw); return; }
    switch (g.spot) {
      case SpGame:
        if (g.turnGame) { const int n = g.turnGame; g.grab = false; plexusTakeGame(g, n); say("GAME " + std::to_string(n), g.now.game.name); }
        else g.grab = !g.grab;
        break;
      case SpScroll:   // taken hold of, the cross goes through the takes; let go, the one heard is kept (at 0: nothing changes)
        if (g.grab && g.report.scrolling) { plexusAutoHands(g); plexusSend(g, PcScrollApply); }
        g.grab = !g.grab; break;
      case SpDryLoop: case SpDecay: case SpPedal: case SpAuto: case SpLayerPan: case SpResample: g.grab = !g.grab; break;
      case SpGameEdit: page = Page::PlexusGame; g.gameChanged = false; break;
      case SpFxEdit: { const int k = firstFx(g); if (k < 0) { plain("NO READ FX", 900); break; } g.editSwitch = k; g.fxFromGame = false; g.gameChanged = false; page = Page::PlexusFx; break; }
      case SpInput: page = Page::PlexusSettings; g.settingsTab = PstInput; break;
      default: break;
    }
    revision++;
  }
}
} // namespace amalthea
