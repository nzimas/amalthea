// UNDO / REDO (build 166): SHIFT held, then FUNC held, F1 undoes and F2 redoes, in every appliance. Each appliance's
// whole session (as it saves it) is compared before a change, after it, after UNDO and after REDO; PLAY is never undone.
#include "morphine_waves.hpp"
#include "attic.hpp"
#include "arsonist.hpp"
#include "core.hpp"
#include "drumatic.hpp"
#include "fx_rack.hpp"
#include "granola.hpp"
#include "lifeblood.hpp"
#include "parliament.hpp"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unistd.h>
using namespace amalthea;
namespace fs = std::filesystem;

static void check(bool b, const std::string &m) { if (!b) { fprintf(stderr, "FAIL: %s\n", m.c_str()); exit(1); } }
static fs::path scratch() { auto d = fs::temp_directory_path() / ("amalthea-undo-" + std::to_string(getpid()));fs::remove_all(d);fs::create_directories(d);return d; }
// Every file a save wrote, in order: the session as it is.
static std::string slurp(const fs::path &d) {
  std::vector<fs::path> files;for (auto &f : fs::recursive_directory_iterator(d)) if (f.is_regular_file()) files.push_back(f.path());
  std::sort(files.begin(), files.end());std::string all;
  for (auto &f : files) { std::ifstream in(f, std::ios::binary);std::ostringstream s;s << in.rdbuf();all += f.filename().string() + "\n" + s.str(); }
  fs::remove_all(d);
  return all;
}
static std::string session(Editor &e) {
  const auto d = scratch();std::string err;bool ok = true;
  LifebloodSession none;
  if (e.parliamentMode) ok = saveParliament(e, d.string(), 0, err);
  else if (e.arsonistMode) ok = saveArsonist(*e.arsonist, d.string(), 0, err);
  else if (e.drumaticMode) ok = saveDrumatic(*e.drumatic, e.drumaticLifeblood ? *e.drumaticLifeblood : none, d.string(), 0, err);
  else if (e.granolaMode) ok = saveGranola(*e.granola, e.granolaLifeblood ? *e.granolaLifeblood : none, d.string(), 0, err);
  else if (e.inLifeblood()) ok = saveLifeblood(*e.lifeblood, (d / "net.lifeblood").string(), err);
  else if (e.inFx()) ok = saveFxRack(*e.fxRack, (d / "rack.fx").string(), err, e.fxBank.get());
  else ok = saveProject(e.project, (d / "tracker.amalthea").string(), err);
  check(ok, "the session saves: " + err);
  return slurp(d);
}
// SHIFT, then FUNC, held: F1 (or F2) pressed, both let go.
static void gesture(Editor &e, bool redo) {
  e.action(Action::ShiftDown);e.action(Action::Shift2Down);
  check(e.undoKeysLit(), "SHIFT and FUNC held: F1 and F2 light");
  check(e.exitStage == Editor::ExitStage::None, "SHIFT first, then FUNC: no exit dialog");
  e.action(redo ? Action::NextTrack : Action::PrevTrack);
  e.action(Action::Shift2Up);e.action(Action::ShiftUp);
}
// A change (`change` until the session differs), UNDO, REDO, UNDO again.
template <class F> static void roundTrip(Editor &e, const std::string &name, F change) {
  const auto before = session(e);
  for (int i = 0; i < 6 && session(e) == before; ++i) change();
  const auto after = session(e);
  check(after != before, name + ": the change changes the session");
  gesture(e, false);
  check(session(e) == before, name + ": UNDO puts it back");
  check(e.noticeDetail == "UNDO" && e.noticeDetailSerial == e.noticeSerial && !e.notice.empty(), name + ": the overlay says UNDO and what (" + e.notice + ")");
  gesture(e, true);
  check(session(e) == after, name + ": REDO makes it again");
  check(e.noticeDetail == "REDO", name + ": the overlay says REDO");
  gesture(e, false);
  check(session(e) == before, name + ": UNDO again");
  gesture(e, false);
  check(e.notice == "NOTHING TO UNDO" || session(e) != before, name + ": then nothing (or an earlier step)");
}

int main() {
  // ---- the keys light only where undo works
  {
    Editor e;e.page = Page::Appliances;
    e.action(Action::ShiftDown);e.action(Action::Shift2Down);
    check(!e.undoKeysLit(), "the home screen: F1 / F2 stay dark");
  }
  // ---- TRACKER: X on a column, twenty levels
  {
    Editor e;e.entropy = 0x5eed;e.project = blankProject();e.page = Page::Pattern;e.column = 1;
    roundTrip(e, "TRACKER", [&] { e.action(Action::RandomizeColumn); });
    std::vector<std::string> states{session(e)};
    for (int i = 0; i < 24; ++i) { e.track = i % 4;e.action(Action::RandomizeColumn);states.push_back(session(e)); }
    for (int i = 0; i < 20; ++i) { gesture(e, false);check(session(e) == states[size_t(23 - i)], "TRACKER: undo step " + std::to_string(i + 1) + " of twenty"); }
    gesture(e, false);check(e.notice == "NOTHING TO UNDO" && session(e) == states[4], "TRACKER: twenty levels, no more");
    for (int i = 0; i < 20; ++i) gesture(e, true);
    check(session(e) == states.back(), "TRACKER: twenty redone");
  }
  // ---- GRANOLA: a new sound on a track, PLAY left as it is
  {
    Editor e;e.entropy = 0x6a1u;e.openGranola();auto &g = *e.granola;
    e.action(Action::Play);const bool playing = g.anyPlaying();
    roundTrip(e, "GRANOLA", [&] { e.action(Action::ShiftDown);e.action(Action::RandomizeColumn);e.action(Action::ShiftUp); });
    check(g.anyPlaying() == playing, "GRANOLA: PLAY is never undone");
  }
  // ---- DRUMATIC: X held, a new part
  {
    Editor e;e.entropy = 0xd2u;e.openDrumatic();
    roundTrip(e, "DRUMATIC", [&] { e.action(Action::RandomizeColumn); });
  }
  // FUNC + F1 / F2 by themselves, as in ATTIC, on every page but LIFEBLOOD's; thirty steps
  {
    Editor e;e.entropy = 0xd3u;e.openDrumatic();auto &g = *e.drumatic;
    e.action(Action::ShiftDown);e.action(Action::ShiftUp);   // (an action: the history begins here)
    const auto was = session(e);e.action(Action::RandomizeColumn);const auto drawn = session(e);check(was != drawn, "DRUMATIC: X held draws");
    check(!e.undoKeysLit(), "DRUMATIC: F1 and F2 dark without FUNC");
    e.action(Action::Shift2Down);check(e.undoKeysLit(), "FUNC held: they light");
    e.action(Action::PrevTrack);check(session(e) == was && g.selected == 0 && e.noticeDetail == "UNDO", "FUNC + F1: undo, the row stays selected");
    e.action(Action::NextTrack);check(session(e) == drawn && g.selected == 0 && e.noticeDetail == "REDO", "FUNC + F2: redo");
    e.action(Action::Shift2Up);
    e.action(Action::TrackSettings);e.action(Action::Shift2Down);e.action(Action::PrevTrack);check(session(e) == was && e.page == Page::DrumaticSettings, "in ROW SETTINGS too");
    e.action(Action::NextTrack);e.action(Action::Shift2Up);e.action(Action::TrackSettings);
    e.shift2 = true;e.shift = true;check(e.undoKeysLit(), "SHIFT and FUNC: as everywhere");e.shift = false;
    e.page = Page::LifebloodField;check(e.undoKeysLit(), "LIFEBLOOD too");e.page = Page::DrumaticRow;e.shift2 = false;
    for (int i = 0; i < 40; ++i) e.action(Action::RandomizeColumn);
    e.action(Action::Shift2Down);int back = 0;
    for (; back < 60; ++back) { e.action(Action::PrevTrack);if (e.noticeDetail != "UNDO" || e.notice == "NOTHING TO UNDO") break; }
    e.action(Action::Shift2Up);check(back == 30, "thirty steps, no more");
    e.action(Action::NextTrack);check(g.plus || g.selected == 1, "F2 alone: the next row, or the +");
  }
  // ---- ARSONIST: X held on the band
  {
    Editor e;e.entropy = 0xa25u;e.openArsonist();
    roundTrip(e, "ARSONIST", [&] { e.action(Action::RandomizeColumn); });
  }
  // ---- LIFEBLOOD: a new network grown
  {
    Editor e;e.entropy = 0x11feu;e.openLifeblood();
    roundTrip(e, "LIFEBLOOD", [&] { e.action(Action::RandomizeColumn); });
  }
  // ---- a snapshot stored stays, whatever edit before it is undone
  {
    auto keeps = [&](const std::string &name, auto open, auto stored) {
      Editor e;e.entropy = 0x6a1u;open(e);
      e.action(Action::ShiftDown);e.action(Action::RandomizeColumn);e.action(Action::ShiftUp);e.action(Action::RandomizeColumn);
      e.action(Action::Patterns);e.action(Action::SavePattern);check(stored(e), name + ": a snapshot stored");
      gesture(e, false);check(e.noticeDetail == "UNDO" && stored(e), name + ": UNDO of an earlier edit keeps it");
      gesture(e, true);check(stored(e), name + ": and REDO");
    };
    keeps("GRANOLA", [](Editor &e) { e.openGranola(); }, [](Editor &e) { return bool(e.granola->stored[0]); });
    keeps("DRUMATIC", [](Editor &e) { e.openDrumatic(); }, [](Editor &e) { return bool(e.drumatic->stored[0]); });
    keeps("LIFEBLOOD", [](Editor &e) { e.openLifeblood(); }, [](Editor &e) { return bool(e.lifeblood->stored[0]); });
    keeps("ARSONIST", [](Editor &e) { e.openArsonist(); }, [](Editor &e) { return bool(e.arsonist->snap[0]); });
    keeps("ATTIC", [](Editor &e) { e.openAttic(); }, [](Editor &e) { return bool(e.attic->snap[0]); });
  }
  // ---- FX RACK: X held on a slot, a random effect
  {
    Editor e;e.page = Page::FxAppliance;e.fxRack = std::make_shared<FxRack>();e.fxRow = 0;
    roundTrip(e, "FX RACK", [&] { e.action(Action::RandomizeColumn); });
    // a snapshot stored stays, whatever is undone after it; recalling one is undone, PLAY too
    e.action(Action::RandomizeColumn);e.action(Action::Patterns);e.action(Action::SavePattern);const auto kept = e.fxRack->slots[0].effect;
    gesture(e, false);check(e.fxBank->stored[0], "FX RACK: UNDO keeps the snapshot stored");
    e.fxRack->running = true;const auto before = e.fxRack->slots[0].effect;e.action(Action::LoadPattern);
    check(!e.fxRack->running && e.fxRack->slots[0].effect.type == kept.type, "FX RACK: a snapshot recalled");
    gesture(e, false);check(e.fxRack->running && e.fxRack->slots[0].effect.type == before.type && e.fxRack->slots[0].effect.value == before.value, "FX RACK: UNDO, PLAY too");
  }
  // ---- PARLIAMENT: a seat taken (and its track drawn in DRUMATIC), then emptied by UNDO
  {
    Editor e;e.entropy = 0x9a21u;e.openParliament();auto &p = *e.parliament;
    roundTrip(e, "PARLIAMENT", [&] {
      e.action(Action::Enter);while (p.chooseItem != 1) e.action(Action::Right);e.action(Action::Enter);
    });
    check(p.seat[0].kind == PkEmpty, "PARLIAMENT: the seat is empty again");
    gesture(e, true);check(p.seat[0].kind == PkDrumatic, "PARLIAMENT: REDO seats it again");
    // a snapshot tapped while playing is recalled on the bar (later, by the main loop): UNDO goes back to before the tap
    e.action(Action::Patterns);e.action(Action::SavePattern);e.action(Action::Cancel);
    e.action(Action::NextTrack);e.action(Action::Enter);while (p.chooseItem != 2) e.action(Action::Right);e.action(Action::Enter);
    check(p.seat[1].kind == PkGranola, "PARLIAMENT: a second seat");
    e.action(Action::Play);check(p.running, "PARLIAMENT: playing");
    const auto beforeTap = session(e);
    e.action(Action::Patterns);e.action(Action::LoadPattern);check(p.cuedSnapshot == 0, "the snapshot waits for the bar");
    parliamentRecallSnapshot(e, 0, p.beat + 1);   // (the bar comes)
    check(p.seat[1].kind == PkEmpty, "recalled: the second seat is gone");
    gesture(e, false);
    check(p.seat[1].kind == PkGranola && session(e) == beforeTap, "PARLIAMENT: UNDO goes back to before the snapshot");
    check(p.running, "PARLIAMENT: still playing");
  }
  // ---- GRANOLA's LIFEBLOOD (Y): a network grown, undone in its field
  {
    Editor e;e.entropy = 0x7au;e.openGranola();e.action(Action::Master);
    check(e.inLifeblood() && e.granolaMode, "GRANOLA: Y opens LIFEBLOOD");
    roundTrip(e, "GRANOLA's LIFEBLOOD", [&] { e.action(Action::RandomizeColumn); });
    check(e.inLifeblood(), "GRANOLA's LIFEBLOOD: still in the field");
  }
  // ---- FUNC alone, F1 and F2: the same everywhere but on the TRACKER's own pages
  {
    auto func = [](Editor &e, bool redo) { e.action(Action::Shift2Down);check(e.undoKeysLit(), "FUNC held: F1 and F2 light");e.action(redo ? Action::NextTrack : Action::PrevTrack);e.action(Action::Shift2Up); };
    auto both = [&](const std::string &name, auto open, auto change, bool drawsAtOpen = false) {
      Editor e;e.entropy = 0x31u;open(e);if (!drawsAtOpen) { e.action(Action::ShiftDown);e.action(Action::ShiftUp); }
      const auto was = session(e);change(e);const auto now = session(e);check(was != now, name + ": changed");
      func(e, false);check(session(e) == was && e.noticeDetail == "UNDO", name + ": FUNC + F1");func(e, true);check(session(e) == now && e.noticeDetail == "REDO", name + ": FUNC + F2");
    };
    auto draw = [](Editor &e) { e.action(Action::RandomizeColumn); };
    both("GRANOLA", [](Editor &e) { e.openGranola(); }, draw);
    both("ARSONIST", [](Editor &e) { e.openArsonist(); }, draw);
    both("LIFEBLOOD", [](Editor &e) { e.openLifeblood(); }, draw);
    both("GRANOLA's LIFEBLOOD", [](Editor &e) { e.openGranola();e.action(Action::Master); }, draw);
    both("DRUMATIC's LIFEBLOOD", [](Editor &e) { e.openDrumatic();e.action(Action::Master); }, draw);
    both("PARLIAMENT", [](Editor &e) { e.openParliament(); }, [](Editor &e) { e.action(Action::Enter);while (e.parliament->chooseItem != 1) e.action(Action::Right);e.action(Action::Enter); });
    Editor e;e.entropy = 0x51u;e.page = Page::Pattern;e.action(Action::Shift2Down);check(!e.undoKeysLit(), "TRACKER: FUNC + F1 / F2 stay the row's");const int row = e.row;e.action(Action::NextTrack);check(e.row == row + 1, "TRACKER: the next row");e.action(Action::Shift2Up);
  }
  puts("PASS: undo / redo in every appliance, twenty levels, PLAY untouched, the overlay and the keys");
}
