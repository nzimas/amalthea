// PARLIAMENT: the seats (each a track of the TRACKER, DRUMATIC, GRANOLA or ARSONIST), the gestures it keeps and the
// ones it passes to a seat's appliance, the session written into every appliance, the transport (each seat on its
// own, joining on the bar), SNAPSHOTS, SESSIONS, the audio and every screen.
#include "morphine_waves.hpp"
#include "parliament.hpp"
#include "parliament_dsp.hpp"
#include "arsonist.hpp"
#include "arsonist_dsp.hpp"
#include "arsonist_gen.hpp"
#include "attic.hpp"
#include "attic_dsp.hpp"
#include "attic_recipes.hpp"
#include "holos.hpp"
#include "audio.hpp"
#include "core.hpp"
#include "drumatic.hpp"
#include "drumatic_dsp.hpp"
#include "granola_dsp.hpp"
#include "lifeblood.hpp"
#include "ui.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <string>
#include <vector>
#include <unistd.h>
using namespace amalthea;
extern "C" int amalthea_note_speaks(int, uint32_t, double, double);

// Every draw follows from this number (from the clock, or the environment's SEED); a failure prints how to run it again.
static uint64_t seed = 0;
static void check(bool b, const std::string &m) { if (!b) { fprintf(stderr, "FAIL: %s\n  again: SEED=%llu parliament_tests\n", m.c_str(), (unsigned long long)seed); exit(1); } }

// ENTER on the selected (empty) seat, the appliance `item` along (0 TRACKER .. 4 ATTIC), ENTER.
static void seat(Editor &e, int k, int item) {
  auto &p = *e.parliament;
  while (p.selected != k) e.action(Action::NextTrack);
  e.action(Action::Enter);check(p.choosing, "ENTER on an empty seat: the appliances");
  while (p.chooseItem != item) e.action(Action::Right);
  e.action(Action::Enter);
  e.notice.clear();
}

int main() {
  const char *given = getenv("SEED");seed = given ? strtoull(given, nullptr, 10) : uint64_t(std::chrono::system_clock::now().time_since_epoch().count()) ^ uint64_t(getpid()) << 40;if (!seed) seed = 1;
  pressMomentsFrom(seed);
  // ---- the home screen holds it, ninth
  {
    Editor e;
    check(e.homeList().size() == HomeAppliances && e.homeList()[8] == 8, "PARLIAMENT: the ninth appliance");
    check(parseAppliances("tracker\nparliament\n!attic\n!plexus\n!universe\n!vault\n!orchestra\n!fireflies\n!seance\n") == ((1u << 0) | (1u << 8)), "the installer's id");
    check(parseAppliances("tracker\ngranola\n!attic\n!plexus\n!universe\n!vault\n!orchestra\n!fireflies\n!seance\n") == ((1u << 0) | (1u << 5) | (1u << 8)), "a file from before PARLIAMENT: it shows");
    check(parseAppliances("tracker\n!parliament\n!attic\n!plexus\n!universe\n!vault\n!orchestra\n!fireflies\n!seance\n") == (1u << 0), "declined: hidden");
  }
  Editor e;
  e.entropy = 0x1234567u;
  e.openParliament();
  check(e.inParliament() && e.page == Page::ParliamentChamber && e.parliament, "it opens on the chamber");
  auto &p = *e.parliament;
  check(p.tempo >= ParliamentTempoMin && p.tempo <= ParliamentTempoMax, "a tempo of its own");
  check(p.granola && p.drumatic && p.arsonist && e.granola == p.granola && e.drumatic == p.drumatic && e.arsonist == p.arsonist, "the appliances it hosts");
  for (auto &s : p.seat) check(s.kind == PkEmpty, "every seat empty");
  check(e.recordSource() == 7, "SHIFT + A records PARLIAMENT");
  check(e.parliamentLifeblood && e.parliamentLifeblood->network.inputs == ParliamentSeats, "LIFEBLOOD over the eight seats");

  // ---- seats: each appliance, a new track drawn in it
  seat(e, 0, 1);check(p.seat[0].kind == PkDrumatic && p.seat[0].index == 0 && !p.choosing, "seat 1: DRUMATIC row 1");
  check(drumaticRowName(p.drumatic->row[0]) != drumaticRowName(DrumaticRow{}), "its row drawn");
  seat(e, 1, 0);check(p.seat[1].kind == PkTracker && p.seat[1].index == 0, "seat 2: TRACKER track 1");
  bool notes = false;for (auto &st : e.project.tracks[0].steps) notes |= st.note >= 0;
  check(notes, "its notes drawn");
  seat(e, 2, 2);check(p.seat[2].kind == PkGranola && p.seat[2].index == 0, "seat 3: GRANOLA track 1");
  check(p.granola->track[0].synth || p.granola->track[0].thrifty || p.granola->track[0].luna || p.granola->track[0].knossos || p.granola->track[0].lilliput || p.granola->track[0].weasel || p.granola->track[0].holos || p.granola->track[0].atom || p.granola->track[0].chown || p.granola->track[0].testy || p.granola->track[0].circuits || p.granola->track[0].garden || p.granola->track[0].audrey || p.granola->track[0].lyra, "a source that needs no sample");
  { // ATOMSMASH in a seat: drawn among the others, its sequence and its tone drawn apart, at PARLIAMENT's tempo
    bool atom = false;for (uint32_t k = 0; k < 40 && !atom; ++k) { parliamentDrawSeat(e, 2, 1000 + k);atom = p.granola->track[0].atom; }
    check(atom && p.granola->track[0].atmSeed && parliamentSeatName(e, 2) == p.granola->track[0].name, "SHIFT + X held in a GRANOLA seat: ATOMSMASH among them");
    auto &t = p.granola->track[0];const AtomPatch was = t.atm;
    check(parliamentDrawSeatPart(e, 2, false, 77) && t.atm.v != was.v, "X held: its sequence");
    const AtomPatch seq = t.atm;check(parliamentDrawSeatPart(e, 2, true, 78) && t.atm.v[AvBeats] == seq.v[AvBeats] && t.atm.v[AvSteps] == seq.v[AvSteps], "FUNC + X held: its tone, the sequence kept");
    check(granolaAtomTempo(*p.granola) == p.tempo || p.granola->hostTempo == 0, "at PARLIAMENT's tempo"); }
  { // CHOWN in a seat: drawn among the others; X held places its cursors, FUNC + X held varies its sound
    bool chown = false;for (uint32_t k = 0; k < 60 && !chown; ++k) { parliamentDrawSeat(e, 2, 2000 + k);chown = p.granola->track[0].chown; }
    check(chown && p.granola->track[0].chwSeed && parliamentSeatName(e, 2) == p.granola->track[0].name, "SHIFT + X held in a GRANOLA seat: CHOWN among them");
    auto &t = p.granola->track[0];const ChownPatch was = t.chw;
    check(parliamentDrawSeatPart(e, 2, false, 79) && t.chw.v[CvPad1X] != was.v[CvPad1X] && t.chw.recipe == was.recipe, "X held: its cursors");
    const ChownPatch placed = t.chw;check(parliamentDrawSeatPart(e, 2, true, 80) && t.chw != placed && chownFamilyOf(t.chw) == chownFamilyOf(placed), "FUNC + X held: its sound, in its family"); }
  { // TESTY in a seat: drawn among the others; only another GRANOLA seat can feed it
    bool testy = false;for (uint32_t k = 0; k < 80 && !testy; ++k) { parliamentDrawSeat(e, 2, 3000 + k);testy = p.granola->track[0].testy; }
    auto &t = p.granola->track[0];
    check(testy && t.tstSeed && parliamentSeatName(e, 2) == t.name, "SHIFT + X held in a GRANOLA seat: TESTY among them");
    check(parliamentDrawSeatPart(e, 2, false, 81) && parliamentDrawSeatPart(e, 2, true, 82) && t.testy, "X held its GENERATOR, FUNC + X held its sound"); }
  { // CIRCUITS in a seat: likewise
    bool circuits = false;for (uint32_t k = 0; k < 80 && !circuits; ++k) { parliamentDrawSeat(e, 2, 4000 + k);circuits = p.granola->track[0].circuits; }
    auto &t = p.granola->track[0];
    check(circuits && t.crcSeed && parliamentSeatName(e, 2) == t.name, "SHIFT + X held in a GRANOLA seat: CIRCUITS among them");
    const int f = circuitsFamilyOf(t.crc);
    check(parliamentDrawSeatPart(e, 2, false, 83) && parliamentDrawSeatPart(e, 2, true, 84) && t.circuits && circuitsFamilyOf(t.crc) == f, "X held its HANDS, FUNC + X held its sound"); }
  { bool garden = false;for (uint32_t k = 0; k < 120 && !garden; ++k) { parliamentDrawSeat(e, 2, 7000 + k);garden = p.granola->track[0].garden; }
    const auto &t = p.granola->track[0];
    check(garden && t.gdnSeed && parliamentSeatName(e, 2) == t.name, "SHIFT + X held in a GRANOLA seat: GARDEN among them");
    const int f = gardenFamilyOf(t.gdn);
    check(parliamentDrawSeatPart(e, 2, false, 85) && parliamentDrawSeatPart(e, 2, true, 86) && t.garden && gardenFamilyOf(t.gdn) == f, "X held its hands, FUNC + X held its sound"); }
  { bool audrey = false;for (uint32_t k = 0; k < 160 && !audrey; ++k) { parliamentDrawSeat(e, 2, 9000 + k);audrey = p.granola->track[0].audrey; }
    const auto &t = p.granola->track[0];
    check(audrey && t.audSeed && parliamentSeatName(e, 2) == t.name, "SHIFT + X held in a GRANOLA seat: AUDREY among them");
    const int f = audreyFamilyOf(t.aud);
    check(parliamentDrawSeatPart(e, 2, false, 87) && parliamentDrawSeatPart(e, 2, true, 88) && t.audrey && audreyFamilyOf(t.aud) == f, "X held its delay, FUNC + X held its sound"); }
  { bool kno = false;for (uint32_t k = 0; k < 200 && !kno; ++k) { parliamentDrawSeat(e, 2, 12500 + k);kno = p.granola->track[0].knossos; }
    auto &t = p.granola->track[0];
    check(kno && t.knoSeed && parliamentSeatName(e, 2) == t.name, "SHIFT + X held in a GRANOLA seat: KNOSSOS among them");
    const auto was = t.kno;
    check(parliamentDrawSeatPart(e, 2, false, 89) && !(t.kno.seq == was.seq) && t.kno.v[KnVco] == was.v[KnVco], "X held: its sequencers, the sound kept");
    const auto then = t.kno;
    check(parliamentDrawSeatPart(e, 2, true, 90) && t.kno.seq == then.seq && t.kno.v != then.v, "FUNC + X held: its sound, the pattern kept"); }
  { bool lam = false;for (uint32_t k = 0; k < 200 && !lam; ++k) { parliamentDrawSeat(e, 2, 15000 + k);lam = p.granola->track[0].metalbox(); }
    const auto &t = p.granola->track[0];
    check(lam && t.syn.seed && parliamentSeatName(e, 2) == t.name && parliamentSeatDetail(e, 2) == "METALBOX", "SHIFT + X held in a GRANOLA seat: METALBOX among them");
    check(parliamentDrawSeatPart(e, 2, false, 91) && parliamentDrawSeatPart(e, 2, true, 92) && t.metalbox(), "X held its line, FUNC + X held its sound"); }
  { bool lyra = false;for (uint32_t k = 0; k < 160 && !lyra; ++k) { parliamentDrawSeat(e, 2, 9500 + k);lyra = p.granola->track[0].lyra; }
    const auto &t = p.granola->track[0];
    check(lyra && t.lyrSeed && parliamentSeatName(e, 2) == t.name, "SHIFT + X held in a GRANOLA seat: LYRA among them");
    const int f = lyraFamilyOf(t.lyr);
    check(parliamentDrawSeatPart(e, 2, false, 89) && parliamentDrawSeatPart(e, 2, true, 90) && t.lyra && lyraFamilyOf(t.lyr) == f, "X held its hands, FUNC + X held its sound"); }
  seat(e, 3, 3);check(p.seat[3].kind == PkArsonist && p.seat[3].index == 0, "seat 4: ARSONIST member 1");
  check(p.arsonist->track[0].engine != AeOff && p.arsonist->mode == 1 && p.arsonist->any == 2, "a member, MANUAL, ANY");
  seat(e, 4, 1);check(p.seat[4].kind == PkDrumatic && p.seat[4].index == 1, "seat 5: DRUMATIC row 2");
  for (int k = 0; k < 5; ++k) check(!parliamentSeatName(e, k).empty(), "seat " + std::to_string(k + 1) + " has a name");
  // a hosted DRUMATIC row never answers a row that is not seated
  for (int k : {0, 1}) {
    const auto &r = p.drumatic->row[size_t(k)];
    if (r.engine == DeHolos && r.hol.family == 1 && r.hol.unit[HuSeq].kind == HkFollow) check(p.seatOf(PkDrumatic, r.hol.unit[HuSeq].v[0]) >= 0, "FOLLOW: a seated row");
  }

  // ---- the session written into every appliance
  e.action(Action::Session);check(e.page == Page::ParliamentSessions, "SHIFT + bottom-middle: SESSIONS");
  e.action(Action::Enter);check(e.page == Page::ParliamentSettings, "ENTER: SESSION SETTINGS");
  const int was = p.tempo;
  e.action(was < ParliamentTempoMax ? Action::Right : Action::Left);
  check(p.tempo == was + (was < ParliamentTempoMax ? 1 : -1), "TEMPO steps");
  check(p.drumatic->tempo == p.tempo && p.granola->hostTempo == p.tempo && e.sessionDefaults.bpm == p.tempo && e.project.bpm == p.tempo, "the tempo in DRUMATIC, GRANOLA and the TRACKER");
  for (auto &rf : p.arsonist->riff) if (rf.drawn) check(rf.tempo == p.tempo, "and ARSONIST's part");
  e.action(Action::Down);e.action(Action::Right);
  check(p.drumatic->root == p.root && p.granola->root == p.root && e.project.root == p.root && p.arsonist->keyRoot == p.root, "ROOT everywhere");
  e.action(Action::Down);e.action(Action::Right);
  check(p.drumatic->scale == p.scale && p.granola->scale == p.scale && e.project.scale == p.scale && p.arsonist->keyScale == p.scale, "SCALE everywhere");
  e.action(Action::NextTrack);check(p.settingsTab == PtDelay, "F2: DELAY");
  e.action(Action::Cancel);check(e.page == Page::ParliamentChamber, "back to the chamber");
  e.notice.clear();

  // ---- the transport: each seat alone
  while (p.selected != 0) e.action(Action::PrevTrack);
  e.action(Action::Play);
  check(p.seat[0].playing && p.running && p.drumatic->row[0].playing && p.drumatic->hostRun, "PLAY: seat 1 plays, the clocks run");
  check(!p.drumatic->row[1].playing && e.project.tracks[0].mute, "the others stay quiet");
  check(e.playing && p.arsonist->playing, "every engine's clock runs");
  e.action(Action::NextTrack);e.action(Action::Play);
  check(p.seat[1].playing && !e.project.tracks[0].mute, "seat 2: the TRACKER track heard");
  e.action(Action::ShiftDown);e.action(Action::Play);e.action(Action::ShiftUp);
  check(!p.anyPlaying() && !p.running && !e.playing && !p.drumatic->hostRun && !p.arsonist->playing, "SHIFT + PLAY with seats playing: all stop");
  e.action(Action::ShiftDown);e.action(Action::Play);e.action(Action::ShiftUp);
  for (int k = 0; k < 5; ++k) check(p.seat[size_t(k)].playing, "SHIFT + PLAY: every seat");
  check(!p.seat[5].playing, "an empty seat never plays");
  e.notice.clear();

  // ---- a seat open: its appliance's pages, PARLIAMENT's gestures kept
  while (p.selected != 1) e.action(Action::NextTrack);
  e.action(Action::Enter);
  check(e.parliamentTracker() && e.page == Page::Pattern && e.track == 0, "ENTER on the TRACKER seat: its pattern");
  e.action(Action::NextTrack);check(p.focus == 2 && e.inGranola() && e.page == Page::GranolaTrack && p.granola->selected == 0, "F2: the next seat, GRANOLA's track");
  e.action(Action::LockParams);check(!p.granola->perf, "GRANOLA's PERF stays off");
  e.action(Action::NextTrack);check(p.focus == 3 && e.inArsonist() && e.page == Page::ArsonistTrack && p.arsonist->selected == 0, "F2: ARSONIST's member");
  // A: the member's LFOS (never its SONG: PARLIAMENT loops one part); BACK returns to the member, A too
  e.action(Action::ColumnSettings);check(e.page == Page::ArsonistLfo && p.focus == 3 && e.inArsonist(), "A: the member's LFOS");
  { Canvas c(1024, 768);AudioStats st;drawUI(c, e, st); }   // (drawn in a seat: no member number)
  e.action(Action::Back);check(e.page == Page::ArsonistTrack && p.focus == 3 && e.inArsonist(), "BACK on the LFOS: the member, not the chamber");
  e.action(Action::ColumnSettings);e.action(Action::ColumnSettings);check(e.page == Page::ArsonistTrack, "A on the LFOS: the member again");
  e.action(Action::TrackSettings);e.action(Action::ColumnSettings);check(e.page == Page::ArsonistSettings, "A on its settings: nothing (no SONG)");
  {   // its settings in tabs: SHIFT + F2 to MIX, UP / DOWN within it, SHIFT + F1 back to PLAY; the seat kept
    auto &ar = *p.arsonist;
    e.action(Action::ShiftDown);e.action(Action::NextTrack);e.action(Action::ShiftUp);
    check(p.focus == 3 && e.page == Page::ArsonistSettings && arsSettingTab(ar.setting) == AttMix, "SHIFT + F2: the MIX tab, same seat");
    for (int k = 0; k < 8; ++k) { e.action(Action::Down);check(arsSettingTab(ar.setting) == AttMix, "DOWN stays in MIX"); }
    e.action(Action::ShiftDown);e.action(Action::PrevTrack);e.action(Action::ShiftUp);
    check(p.focus == 3 && arsSettingTab(ar.setting) == AttPlay, "SHIFT + F1: PLAY");
  }
  e.action(Action::TrackSettings);check(e.page == Page::ArsonistTrack, "B: back to the track");
  e.action(Action::NextTrack);check(p.focus == 4 && e.inDrumatic() && e.page == Page::DrumaticRow && p.drumatic->selected == 1, "F2: DRUMATIC's row 2");
  e.action(Action::Shift2Down);e.action(Action::TrackSettings);e.action(Action::Shift2Up);check(!p.drumatic->perf, "DRUMATIC's PERFORMANCE stays off");
  e.action(Action::Play);check(!p.seat[4].playing, "PLAY: the seat open");
  e.action(Action::Play);check(p.seat[4].playing, "PLAY again");
  e.action(Action::NextTrack);check(p.focus == 0, "F2 from the last seated: round to the first");
  e.action(Action::Mixer);check(e.page == Page::ParliamentMixer && p.focus == -1 && !e.inDrumatic(), "FUNC + bottom-middle: PARLIAMENT's MIXER");
  { const float before = p.seat[0].level;
    e.action(Action::Up);check(p.seat[0].level > before, "MIXER: UP raises the seat's fader, no EDIT first");
    e.action(Action::Down);e.action(Action::Down);check(p.seat[0].level < before, "DOWN lowers it");
    e.action(Action::Enter);check(e.page == Page::ParliamentMixer && !p.seat[0].mute && !p.seat[0].solo, "ENTER does nothing: no MUTE, no SOLO");
    e.action(Action::Right);check(p.selected == 1, "RIGHT: the next seat");
    e.action(Action::Up);check(p.seat[0].level < before, "the fader moved is the chosen seat's");
    e.action(Action::Left);check(p.selected == 0, "LEFT: back"); }
  e.action(Action::Cancel);check(e.page == Page::ParliamentChamber, "back to the chamber");
  e.action(Action::Master);check(e.inLifeblood() && p.lifeblood && e.lbVertex == LifebloodTrackBase, "Y: LIFEBLOOD");
  { const bool playing = p.seat[size_t(p.selected)].playing, bypass = e.lbBypass;
    e.action(Action::Play);check(e.lbBypass != bypass && p.seat[size_t(p.selected)].playing == playing, "LIFEBLOOD: PLAY is BYPASS, the seat untouched");
    e.action(Action::Play);check(e.lbBypass == bypass, "PLAY again: the network back"); }
  e.action(Action::Back);check(e.page == Page::ParliamentChamber && !e.inLifeblood(), "BACK: the chamber");
  e.action(Action::Enter);e.action(Action::Back);check(e.page == Page::ParliamentChamber && p.focus == -1, "BACK from a seat's page: the chamber");
  e.notice.clear();

  // ---- SNAPSHOTS: the whole machine
  e.action(Action::Patterns);check(e.page == Page::ParliamentSnapshots, "bottom-middle: SNAPSHOTS");
  // (playing, a tap waits for the next bar: the audio's beat brought to just before it, then past it)
  auto onBar = [&] {
    if (p.cuedSnapshot < 0) return;
    const double bar = (std::floor(p.beat / 4 + 1e-9) + 1) * 4;
    p.beat = bar - .05;parliamentTick(e);check(p.cuedSnapshot < 0, "recalled just before its bar");
    p.beat = bar + .01;parliamentTick(e);check(!p.leaving, "past the bar: the seats it stops let go");
  };
  p.snapshotSlot = 2;const auto storedSeats = p.seat;e.action(Action::SavePattern);check(p.stored[2] && p.granola->stored[2] && p.drumatic->stored[2] && p.arsonist->snap[2] && e.patterns[2].state, "hold: every appliance's snapshot 3 too");
  const int storedTempo = p.tempo;const std::string row1 = drumaticRowName(p.drumatic->row[1]);
  parliamentEmptySeat(e, 4);p.tempo = storedTempo == ParliamentTempoMin ? storedTempo + 1 : storedTempo - 1;parliamentSync(e);
  check(p.seat[4].kind == PkEmpty && drumaticRowName(p.drumatic->row[1]) == drumaticRowName(DrumaticRow{}), "seat 5 emptied");
  e.action(Action::LoadPattern);onBar();
  check(p.tempo == storedTempo && p.seat[4].kind == PkDrumatic && drumaticRowName(p.drumatic->row[1]) == row1 && p.drumatic->tempo == storedTempo, "tap: all of it back");
  for (int k = 0; k < ParliamentSeats; ++k) check(p.seat[size_t(k)].playing == storedSeats[size_t(k)].playing, "tap: every seat's PLAY as stored");
  // the machine's state: two seats playing in snapshot 4, a third started and stored in 5; back to 4, two play
  {
    for (auto &st : p.seat) st.playing = false;
    p.seat[0].playing = p.seat[1].playing = true;parliamentSync(e);
    p.snapshotSlot = 3;e.action(Action::SavePattern);
    p.seat[2].playing = true;parliamentSync(e);
    p.snapshotSlot = 4;e.action(Action::SavePattern);
    p.snapshotSlot = 3;e.action(Action::LoadPattern);onBar();
    check(p.seat[0].playing && p.seat[1].playing && !p.seat[2].playing, "snapshot 4: the two seats it held playing, the third stopped");
    p.snapshotSlot = 4;e.action(Action::LoadPattern);onBar();
    check(p.seat[0].playing && p.seat[1].playing && p.seat[2].playing, "snapshot 5: all three");
  }
  e.action(Action::Cancel);e.notice.clear();

  // ---- SESSIONS: saved and loaded whole
  const auto root = (std::filesystem::temp_directory_path() / ("parliament-test-" + std::to_string(getpid()))).string();
  std::filesystem::remove_all(root);
  std::string err;
  check(saveParliament(e, root, 5, err), "saved: " + err);
  check(scanParliament(root)[5] == 1, "the slot shows");
  const auto seats = p.seat;const int tempo = p.tempo;const auto row0 = drumaticRowName(p.drumatic->row[0]);const int engine = p.arsonist->track[0].engine;
  {
    Editor f;f.openParliament();
    check(loadParliament(f, root, 5, err), "loaded: " + err);
    auto &q = *f.parliament;
    for (int k = 0; k < ParliamentSeats; ++k) check(q.seat[size_t(k)].kind == seats[size_t(k)].kind && q.seat[size_t(k)].index == seats[size_t(k)].index, "seat " + std::to_string(k + 1) + " back");
    check(q.tempo == tempo && drumaticRowName(q.drumatic->row[0]) == row0 && q.arsonist->track[0].engine == engine && q.stored[2], "its appliances and snapshots back");
    check(!q.anyPlaying(), "loading never starts a seat");
    bool trackerNotes = false;for (auto &st : f.project.tracks[0].steps) trackerNotes |= st.note >= 0;
    check(trackerNotes, "the TRACKER's track back");
  }
  std::filesystem::remove_all(root);

  // ---- the audio: the engines' tracks as seats, the bar gate
  {
    Editor a;a.entropy = 0xbeef;a.openParliament();auto &q = *a.parliament;
    seat(a, 0, 0);   // a TRACKER track
    Audio tracker;DrumaticAudio drumatic;GranolaAudio granola;ArsonistAudio arsonist;
    ParliamentAudio pa(tracker, drumatic, granola, arsonist);pa.activate(true);
    q.tempo = 120;parliamentSync(a);
    auto submitAll = [&] { tracker.submit(a.previewProject(), a.playing);pa.submit(q); };
    std::vector<float> out(512);
    auto run = [&](double seconds) { double peak = 0;for (int i = 0; i < int(seconds * 44100 / 256); ++i) { pa.render(out.data(), 256);for (float v : out) { check(std::isfinite(v), "finite");peak = std::max(peak, double(std::fabs(v))); } } return peak; };
    submitAll();check(run(.5) < 1e-4, "nothing seated plays: silence");
    a.action(Action::Play);submitAll();
    check(run(2) > .005, "the TRACKER seat sounds");
    pa.report(q);check(q.heard[0] && q.beat > 3, "heard, the beat running");
    // a seat started while the transport runs waits for its bar
    seat(a, 1, 0);a.action(Action::Play);submitAll();
    pa.render(out.data(), 256);pa.report(q);
    const double beat = q.beat;const bool bar = std::fmod(beat, 4.0) < .05;
    if (!bar) {
      check(!q.heard[1], "a seat started mid-bar waits");
      check(tracker.stats.trackRow[1].load() == -1, "waiting, its track held at its start");
      int blocks = 0;
      for (; blocks < 2 * 44100 / 256 && !q.heard[1]; ++blocks) { pa.render(out.data(), 256);pa.report(q); }
      check(q.heard[1], "its bar came: heard");
      pa.render(out.data(), 256);
      check(tracker.stats.trackRow[1].load() == 0, "and from its first row (row " + std::to_string(tracker.stats.trackRow[1].load()) + ")");
      check(tracker.stats.trackRow[0].load() != tracker.stats.trackRow[1].load() || std::fmod(q.beat, 4.0) < .05, "while the first seat plays on where it is");
    } else { run(2.1);pa.report(q);check(q.heard[1], "its bar came: heard"); }
    // a seat's LEVEL is its track's: it moves the sends too (the delay and reverb returns), not only the dry lane
    a.parliament->fx.delayLevel = 100;a.parliament->fx.reverbLevel = 100;
    for (auto &s : q.seat) s.playing = false;
    q.seat[0].playing = true;q.seat[0].level = 0;q.seat[1].level = 0;submitAll();
    run(.2);
    check(run(3) < 1e-3, "LEVEL 0: silent, its delay and reverb too");
  }

  // ---- a draw is heard: a pad whose filter opens slower than its notes end, and an ATTIC patch hardly there, are drawn again
  {
    const double hz = 440 * std::exp2((59 - 69) / 12.);
    check(!amalthea_note_speaks(0, 679805347u, hz, .06) && amalthea_note_speaks(0, 679805347u, hz, 4), "a MOURNING PAD is silent in short notes, not in long ones");
    for (uint32_t k : {1414u, 1342u, 1122u, 1385u}) {   // (-52 to -68 dB before; what plays by chance in them the same every run)
      pressMomentsFrom(k + 1);
      int recipe = -1;const auto patch = atticDrawPatch(recipe, k * 2654435761u + 7, atticSeatBudget);
      float rms, peak;atticMeasure(patch, rms, peak, 4);rms += patch.level + patch.outputGain;
      check(rms > -50, "an ATTIC draw is heard: " + std::string(atticRecipeName(recipe)) + " at " + std::to_string(rms) + " dB");
    }
    pressMomentsFrom(seed);
  }
  // ---- the Seats view's draws: SHIFT + A held a new sequence (the sound kept), SHIFT + X held a new sound
  {
    Editor a;a.entropy = 0x77;a.openParliament();auto &q = *a.parliament;
    seat(a, 0, 3);seat(a, 1, 2);
    q.selected = 0;
    auto &m = q.arsonist->track[0];
    const auto soundWas = m;const int riff = std::clamp(q.arsonist->riffSelected, 0, ArsonistRiffs - 1);
    const auto partWas = q.arsonist->riff[size_t(riff)].part[0];
    a.action(Action::ShiftDown);a.action(Action::LockFxLfos);a.action(Action::ShiftUp);
    check(!(q.arsonist->riff[size_t(riff)].part[0] == partWas), "SHIFT + A held: a new part");
    check(m.engine == soundWas.engine && m.style == soundWas.style, "its member and sound kept");
    const auto partNow = q.arsonist->riff[size_t(riff)].part[0];
    a.action(Action::ShiftDown);a.action(Action::RandomizeColumn);a.action(Action::ShiftUp);
    check(q.arsonist->riff[size_t(riff)].part[0] == partNow, "SHIFT + X held: the part kept");
    check(q.seat[0].kind == PkArsonist && q.seat[0].index == 0, "the seat kept");
    // GRANOLA: a SYNTH line anew, its sound kept
    auto &g = q.granola->track[0];
    g.synth = true;g.lilliput = g.weasel = g.holos = g.atom = g.chown = g.testy = g.circuits = g.garden = g.audrey = g.lyra = g.humus = g.knossos = g.luna = g.thrifty = false;
    q.selected = 1;
    const auto synWas = g.syn;const int serial = g.synthSerial;
    a.action(Action::ShiftDown);a.action(Action::LockFxLfos);a.action(Action::ShiftUp);
    check(g.synthSerial != serial, "GRANOLA SYNTH: SHIFT + A held a new line");
    g.lilliput = true;g.synth = false;
    a.action(Action::ShiftDown);a.action(Action::LockFxLfos);a.action(Action::ShiftUp);
    check(a.notice == "NO SEQUENCE", "LILLIPUT: no sequence to draw");
    a.action(Action::RandomizeColumn);check(q.seat[1].kind == PkGranola, "X held: the seat's track anew, as before");
    // ARSONIST's TRACK page (here, the seat open): SHIFT + DOWN the part's next TYPE, whatever the song's part is
    a.parliamentFocus(0);check(a.page == Page::ArsonistTrack, "the member's page");
    const int kindWas = q.arsonist->riff[size_t(riff)].part[0].kind;
    a.action(Action::ShiftDown);a.action(Action::Down);a.action(Action::ShiftUp);
    check(q.arsonist->riff[size_t(riff)].part[0].kind != kindWas, "SHIFT + DOWN: another type of part (engine " + std::to_string(q.arsonist->track[0].engine) + ", kind " + std::to_string(kindWas) + ", now " + std::to_string(q.arsonist->riff[size_t(riff)].part[0].kind) + ", drawn " + std::to_string(q.arsonist->riff[size_t(riff)].drawn) + ", page " + std::to_string(int(a.page)) + ", tab " + std::to_string(q.arsonist->riffSelected) + "/" + std::to_string(riff) + ")");
    a.action(Action::ShiftDown);a.action(Action::LockFxLfos);a.action(Action::ShiftUp);
    check(!q.arsonist->riff[size_t(riff)].part[0].notes.empty() || q.arsonist->riff[size_t(riff)].part[0].kind == ApTacet, "SHIFT + A held: a part of any type");
  }

  // ---- a drum member in a seat: GENRE, STYLE and PART on its KIT panel; X held anew from any of them, never stuck in
  // the loop's own part; SHIFT + X held a new pattern in them
  {
    Editor a;a.entropy = 0x4d;a.openParliament();auto &q = *a.parliament;
    seat(a, 0, 3);
    auto &A = *q.arsonist;const int riff = arsRiffShown(A);
    arsSetEngine(A, 0, AeDrums, 99);++A.revision;
    a.parliamentFocus(0);check(a.page == Page::ArsonistTrack, "the drummer's page");
    check(A.knob[0][0] == 0, "GENRE first");
    const int genreWas = arsonistGenreOf(arsTrackStyle(A, 0));
    a.action(Action::Right);
    check(arsonistGenreOf(arsTrackStyle(A, 0)) != genreWas, "GENRE: the next genre");
    a.action(Action::Down);a.action(Action::Down);   // PART
    const int feelWas = arsMemberPart(A, riff, 0);
    a.action(Action::Right);
    check(arsMemberPart(A, riff, 0) != feelWas, "PART: the next type of part");
    std::vector<int> feels;   // (every type alike, an intro among the 26: enough draws that chance cannot look like a fault)
    for (int k = 0; k < 48; ++k) { a.action(Action::RandomizeColumn);feels.push_back(arsMemberPart(A, riff, 0)); }
    int intros = 0, distinct = 0, same = 0;
    for (size_t k = 1; k < feels.size(); ++k) same += feels[k] == feels[k - 1];
    for (size_t k = 0; k < feels.size(); ++k) { intros += feels[k] == AfIntro;distinct += std::find(feels.begin(), feels.begin() + long(k), feels[k]) == feels.begin() + long(k); }
    check(intros < 12 && distinct >= 12, "X held: any type of part, not intros: " + std::to_string(intros) + " intros, " + std::to_string(distinct) + " types in 48");
    check(same == 0, "X held: never the same type twice running");
    const int styleNow = arsTrackStyle(A, 0), feelNow = arsMemberPart(A, riff, 0);const auto partNow = A.riff[size_t(riff)].part[0];
    a.action(Action::ShiftDown);a.action(Action::RandomizeColumn);a.action(Action::ShiftUp);
    check(arsTrackStyle(A, 0) == styleNow && arsMemberPart(A, riff, 0) == feelNow, "SHIFT + X held: its style and part kept");
    check(!(A.riff[size_t(riff)].part[0] == partNow), "SHIFT + X held: a new pattern");
    { AudioStats st;Canvas c(1024, 768);drawUI(c, a, st); }
  }

  // ---- DRUMATIC and ARSONIST seats sound through PARLIAMENT (a GLEETCH row needs no rack; ARSONIST's synths no pack)
  {
    Editor a;a.entropy = 0x51;a.openParliament();auto &q = *a.parliament;
    seat(a, 0, 1);seat(a, 1, 3);
    drumaticSetRowEngine(*q.drumatic, 0, DeGleetch, 7);drumaticDrawRow(*q.drumatic, 0, 9, -1);
    arsSetEngine(*q.arsonist, 0, AeVap, 11);arsDrawSound(*q.arsonist, 0, 12);arsDrawPart(*q.arsonist, q.arsonist->riffSelected, 0, 13);
    q.tempo = 120;parliamentSync(a);
    Audio tracker;DrumaticAudio drumatic;GranolaAudio granola;ArsonistAudio arsonist;
    drumatic.activate(true);arsonist.activate(true);arsonist.setPacks(nullptr);   // (main.cpp hands over the packs it found)
    ParliamentAudio pa(tracker, drumatic, granola, arsonist);pa.activate(true);
    std::array<std::shared_ptr<HolosRack>, DrumaticRows> racks{};ArsonistFeed feed;
    auto submitAll = [&] { tracker.submit(a.previewProject(), a.playing);drumatic.submit(*q.drumatic, racks);arsonistFeed(arsonist, *q.arsonist, feed);pa.submit(q); };
    std::vector<float> out(512);
    auto run = [&](double seconds) { double sum = 0;int n = 0;for (int i = 0; i < int(seconds * 44100 / 256); ++i) { if (i % 16 == 0) submitAll();pa.render(out.data(), 256);for (float v : out) { check(std::isfinite(v), "finite");sum += double(v) * v;++n; } } return std::sqrt(sum / n); };
    for (int k : {0, 1}) {
      for (auto &s : q.seat) s.playing = false;
      parliamentSync(a);run(.3);
      q.seat[size_t(k)].playing = true;parliamentSync(a);
      const double rms = run(4);
      fprintf(stderr, "seat %d (%s): rms %.4f\n", k + 1, parliamentKindName(q.seat[size_t(k)].kind), rms);
      check(rms > .002, std::string(parliamentKindName(q.seat[size_t(k)].kind)) + " seat sounds");
    }
  }

  // ---- every page draws (and, with PARLIAMENT_SCREENSHOTS, is written)
  {
    AudioStats st;
    const char *dir = getenv("PARLIAMENT_SCREENSHOTS");
    auto shot = [&](const std::string &name) { e.notice.clear();Canvas c(1024, 768);drawUI(c, e, st);if (dir) writePPM(c, std::string(dir) + "/parliament-" + name + ".ppm"); };
    e.parliamentFocus(-1);
    p.beat = 2.2;p.meter = {.3f, .5f, .2f, .6f, .4f, 0, 0, 0};p.heard = {true, true, true, false, true, false, false, false};
    shot("chamber");
    p.selected = 6;p.choosing = true;p.chooseItem = 4;shot("choose");p.choosing = false;
    p.selected = 1;p.emptyAsk = true;shot("empty");p.emptyAsk = false;
    e.page = Page::ParliamentSnapshots;shot("snapshots");
    e.page = Page::ParliamentSessions;p.sessionState[5] = 1;shot("sessions");
    e.page = Page::ParliamentSettings;p.settingsTab = PtTempo;shot("settings-tempo");p.settingsTab = PtReverb;shot("settings-reverb");
    e.page = Page::ParliamentMixer;shot("mixer");
    e.page = Page::ParliamentChamber;
    for (int k : {0, 1, 2, 3}) { e.parliamentFocus(k);shot("seat-" + std::to_string(k + 1)); }
    e.parliamentFocus(-1);
    e.notice = "SEAT 3";e.noticeDetail = "HOLOS";e.noticeDetailSerial = ++e.noticeSerial;{ Canvas c(1024, 768);drawUI(c, e, st);if (dir) writePPM(c, std::string(dir) + "/parliament-popup.ppm"); }
    e.notice.clear();
    { Editor h;h.page = Page::Appliances;h.splash = false;h.applianceItem = 8;Canvas c(1024, 768);drawUI(c, h, st);if (dir) writePPM(c, std::string(dir) + "/parliament-home.ppm"); }
  }

  // ---- leaving: nothing kept
  e.action(Action::Shift2Down);e.action(Action::ShiftDown);e.action(Action::ShiftUp);e.action(Action::Shift2Up);
  check(e.exitStage != Editor::ExitStage::None, "FUNC then SHIFT: EXIT PARLIAMENT?");
  e.action(Action::Right);e.action(Action::Enter);e.action(Action::Enter);
  check(!e.inParliament() && !e.parliament && e.page == Page::Appliances, "left without saving: nothing of it kept");
  e.applianceItem = 8;e.action(Action::Enter);
  check(e.inParliament() && e.parliament && e.parliament->seat[0].kind == PkEmpty, "entered again: blank");
  // ---- a snapshot tapped while playing comes in on the next bar; a seat it stops plays to the bar line and rings on
  // (owner, build 165: never a cut, as if a mute were pressed)
  {
    Editor a;a.entropy = 0x165;a.openParliament();auto &q = *a.parliament;
    seat(a, 0, 3);seat(a, 1, 1);   // an ARSONIST member; a DRUMATIC row (GLEETCH: keeps the transport running)
    const int m = q.seat[0].index;
    const char *dir = getenv("ARSONIST_PACKS");
    auto packs = dir ? arsonistLoadPacks(dir) : nullptr;
    const bool guitar = packs && packs->guitar;
    if (guitar) arsSetEngine(*q.arsonist, m, AeRhythm, 21); else arsSetEngine(*q.arsonist, m, AeVap, 11);
    arsDrawSound(*q.arsonist, m, 22);arsDrawPart(*q.arsonist, q.arsonist->riffSelected, m, 23);
    q.arsonist->track[size_t(m)].delay = q.arsonist->track[size_t(m)].reverb = 0;
    drumaticSetRowEngine(*q.drumatic, q.seat[1].index, DeGleetch, 7);drumaticDrawRow(*q.drumatic, q.seat[1].index, 9, -1);
    q.seat[1].level = 0;   // (heard nowhere: only the member is measured)
    q.tempo = 120;
    q.seat[0].playing = q.seat[1].playing = true;parliamentStoreSnapshot(a, 0);
    q.seat[0].playing = false;parliamentStoreSnapshot(a, 1);
    for (auto &s : q.seat) s.playing = false;parliamentSync(a);
    Audio tracker;DrumaticAudio drumatic;GranolaAudio granola;ArsonistAudio arsonist;
    drumatic.activate(true);arsonist.activate(true);arsonist.setPacks(packs);
    ParliamentAudio pa(tracker, drumatic, granola, arsonist);pa.activate(true);
    std::array<std::shared_ptr<HolosRack>, DrumaticRows> racks{};ArsonistFeed feed;
    auto submitAll = [&] { tracker.submit(a.previewProject(), a.playing);drumatic.submit(*q.drumatic, racks);arsonistFeed(arsonist, *q.arsonist, feed);pa.submit(q); };
    std::vector<float> out(512);
    // the main loop's pace: a report, the tick, the submissions, a block
    auto block = [&] { pa.report(q);parliamentTick(a);submitAll();pa.render(out.data(), 256);float pk = 0;for (float v : out) pk = std::max(pk, std::fabs(v));return pk; };
    a.page = Page::ParliamentSnapshots;q.snapshotSlot = 0;a.action(Action::LoadPattern);
    check(q.cuedSnapshot < 0 && q.seat[0].playing, "stopped: a snapshot is recalled at once");
    submitAll();
    for (int i = 0; i < int(2.6 * 44100 / 256); ++i) block();   // into the second half of bar 2
    pa.report(q);const double tapped = q.beat;
    q.snapshotSlot = 1;a.action(Action::LoadPattern);
    check(q.cuedSnapshot == 1 && q.seat[0].playing, "playing: cued for the next bar, the seat plays on");
    const double bar = (std::floor(tapped / 4 + 1e-9) + 1) * 4;
    float lastBeat = 0, after = 0;int i = 0;
    for (; i < 3 * 44100 / 256; ++i) {
      const float pk = block();
      if (q.beat >= bar - 1 && q.beat < bar) lastBeat = std::max(lastBeat, pk);
      if (q.beat >= bar + .5 && q.beat < bar + 1) after = std::max(after, pk);   // 0.25-0.5 s past the bar line
    }
    check(q.cuedSnapshot < 0 && q.activeSnapshot == 1 && !q.seat[0].playing && !q.leaving, "the snapshot came in");
    check(lastBeat > 1e-3, "the seat played to the bar line");
    fprintf(stderr, "a seat a snapshot stops: %.1f dB of its last beat, 0.25-0.5 s past the bar\n", 20 * std::log10(std::max(1e-9f, after) / std::max(1e-9f, lastBeat)));
    if (guitar) check(after > lastBeat * 0.03f, "its strings ring on past the bar (no cut)");
    // stopped meanwhile: the cue dropped
    q.snapshotSlot = 0;a.action(Action::LoadPattern);
    for (auto &s : q.seat) s.playing = false;parliamentSync(a);block();block();
    check(q.cuedSnapshot < 0 && !q.anyPlaying(), "the transport stopped: the cue dropped, nothing starts");
  }

  // ---- ATTIC seats: a whole ATTIC each, within a seat's CPU, heard through PARLIAMENT, in snapshots and sessions
  {
    Editor a;a.entropy = 0xa771c;a.openParliament();auto &q = *a.parliament;
    // the chooser: three across, DOWN a row
    while (q.selected != 2) a.action(Action::NextTrack);
    a.action(Action::Enter);check(q.choosing && q.chooseItem == 0, "the chooser");
    a.action(Action::Down);check(q.chooseItem == 3, "DOWN: the row below (ARSONIST)");
    a.action(Action::Right);check(q.chooseItem == 4, "RIGHT: ATTIC");
    a.action(Action::Up);check(q.chooseItem == 1, "UP: the row above");
    a.action(Action::Down);a.action(Action::Down);check(q.chooseItem == 7, "DOWN: VAULT, beside UNIVERSE on the second page");
    a.action(Action::Down);check(q.chooseItem == 7, "DOWN stays in the last row");a.action(Action::Up);a.action(Action::Right);
    a.action(Action::Cancel);check(!q.choosing, "CANCEL: closed");a.notice.clear();
    seat(a, 0, 4);seat(a, 1, 4);
    check(q.seat[0].kind == PkAttic && q.seat[1].kind == PkAttic && q.seat[0].index != q.seat[1].index, "two ATTIC seats, two ATTICs");
    for (int k = 0; k < 2; ++k) {
      const auto &at = *q.attic[size_t(q.seat[size_t(k)].index)];
      check(!at.patch.chain.empty(), "a seated ATTIC has its patch");
      check(atticCost(at.patch, 2) <= atticSeatBudget.cost * 1.001f, "within a seat's CPU");
    }
    check(q.attic[0]->born != q.attic[1]->born, "each its own identity");
    check(!parliamentSeatName(a, 0).empty() && parliamentSeatDetail(a, 0).find(atticKindName(q.attic[size_t(q.seat[0].index)]->patch.chain[0].kind)) != std::string::npos, "the seat names its recipe and chain");
    // the audio, as the main loop feeds it
    Audio tracker;DrumaticAudio drumatic;GranolaAudio granola;ArsonistAudio arsonist;AtticRackAudio rack;
    ParliamentAudio pa(tracker, drumatic, granola, arsonist, &rack);pa.activate(true);rack.activate(true);
    q.tempo = 120;
    auto feed = [&] {
      parliamentSync(a);pa.submit(q);
      for (int t = 0; t < AtticRackTracks; ++t) { auto &at = *q.attic[size_t(t)];rack.track(t).submit(at, 2, false);rack.track(t).transport(at.playing && !at.patch.chain.empty(), at.level); }
    };
    std::vector<float> out(512);
    auto run = [&](double seconds) { double rms = 0;long n = 0;for (int i = 0; i < int(seconds * 44100 / 256); ++i) { pa.render(out.data(), 256);for (float v : out) { check(std::isfinite(v), "finite");rms += double(v) * v;++n; } } return std::sqrt(rms / double(n)); };
    feed();check(run(.5) < 1e-5, "nothing playing: silence");
    while (q.selected != 0) a.action(Action::NextTrack);
    a.action(Action::Play);feed();
    double heard = 0;for (int k = 0; k < 20 && heard <= 1e-3; ++k) heard = std::max(heard, run(1));   // (a patch may take its time, and rest by chance: listened to until it sounds)
    fprintf(stderr, "an ATTIC seat: %.1f dB RMS\n", 20 * std::log10(std::max(1e-9, heard)));
    check(heard > 1e-3, "the ATTIC seat sounds");
    // PAN and the sends: placed in its lane, fed to PARLIAMENT's master DELAY / REVERB after level and pan
    {
      const int t = q.seat[0].index;
      float lanes[12][512] = {};float d[512] = {}, r[512] = {};
      // (a patch has its rests: listened to until it sounds)
      double L = 0, R = 0;
      auto until = [&](auto heardIt) { for (int k = 0; k < 8 * 44100 / 256; ++k) { rack.tracks(lanes, 256);if (heardIt()) return; } };
      rack.mix(t, -1.f, 0.f, 0.f);rack.tracks(lanes, 256);
      until([&] { for (int i = 0; i < 256; ++i) { L += std::fabs(lanes[t][2 * i]);R += std::fabs(lanes[t][2 * i + 1]); } return L > .1; });
      check(L > .1 && R < 1e-6 * (L + 1e-9), "PAN hard left: the right side silent");
      rack.sends(d, r, 256);double ds = 0;for (float v : d) ds += std::fabs(v);check(ds == 0, "no sends: nothing to the master effects");
      // (its modules' own SENDs go to PARLIAMENT's reverb too: the seat's REVERB is what it adds on top of them)
      rack.mix(t, 0.f, .5f, 1.f);until([&] { double x = 0;for (int i = 0; i < 512; ++i) x += std::fabs(lanes[t][i]);return x > .1; });
      std::fill(d, d + 512, 0.f);std::fill(r, r + 512, 0.f);rack.sends(d, r, 256);
      float r0[512] = {};int hf = 0;   // (the modules' own, at the seat's LEVEL of 1: the sends follow a whole block, MORPH's glide)
      if (const float *hs = rack.track(t).hostSends(hf)) for (int i = 0; i < 2 * std::min(256, hf); ++i) r0[i] = hs[i];
      double lane = 0, rv = 0, dl = 0;for (int i = 0; i < 512; ++i) { lane += std::fabs(lanes[t][i]);rv += std::fabs(r[i] - r0[i]);dl += std::fabs(d[i]); }
      check(lane > 0 && std::fabs(rv - lane) < 1e-3 * lane && std::fabs(dl - .5 * lane) < 1e-3 * lane, "REVERB 100% and DELAY 50% of the lane");
      rack.mix(t, 0.f, 0.f, 0.f);
    }
    // snapshots: each ATTIC's machine in its own snapshot of the same number
    auto &first = *q.attic[size_t(q.seat[0].index)];
    const auto before = first.patch;
    parliamentStoreSnapshot(a, 63);
    check(first.snap[63] != nullptr, "the ATTIC's own snapshot 64");
    parliamentDrawSeat(a, 0, 0x1234);
    check(!atticSameShape(before, first.patch) || before.chain[0].v != first.patch.chain[0].v, "SHIFT + X held: a new patch");
    parliamentRecallSnapshot(a, 63);
    check(first.patch.chain.size() == before.chain.size() && first.patch.chain[0].v == before.chain[0].v, "the snapshot brings the patch back");
    // sessions
    const auto root = (std::filesystem::temp_directory_path() / ("parliament-attic-" + std::to_string(getpid()))).string();
    std::string err;
    check(saveParliament(a, root, 2, err), "saved: " + err);
    Editor f;f.openParliament();
    check(loadParliament(f, root, 2, err), "loaded: " + err);
    const auto &back = *f.parliament->attic[size_t(q.seat[0].index)];
    check(f.parliament->seat[0].kind == PkAttic && back.patch.chain.size() == first.patch.chain.size() && back.patch.chain[0].v == first.patch.chain[0].v && back.patch.level == first.patch.level, "the ATTIC back, its level too");
    check(f.parliament->stored[63] && f.patterns[63].state && back.snap[63] != nullptr && back.budget.cost == atticSeatBudget.cost && !back.playing, "its snapshots back, a seat's CPU, not playing");
    std::filesystem::remove_all(root);
    // opened, a seat is ATTIC's pages without MODE (always AUTO)
    while (q.selected != 0) a.action(Action::NextTrack);
    a.action(Action::Enter);check(a.atticMode && a.page == Page::AtticChain && a.attic == q.attic[size_t(q.seat[0].index)], "ENTER: the seat's ATTIC");
    {   // and it is ATTIC that is drawn (its CHAIN, then its MODULATORS), not the chamber
      AudioStats st;Canvas shown(1024, 768), atticOwn(1024, 768), chamber(1024, 768);
      a.notice.clear();drawUI(shown, a, st);drawAtticUI(atticOwn, a);drawParliamentUI(chamber, a);
      check(shown.pixels == atticOwn.pixels && shown.pixels != chamber.pixels, "ENTER shows the ATTIC's CHAIN page");
      a.action(Action::ColumnSettings);check(a.page == Page::AtticMods, "A: its MODULATORS");
      a.notice.clear();drawUI(shown, a, st);drawAtticUI(atticOwn, a);
      check(shown.pixels == atticOwn.pixels, "drawn as ATTIC's MODULATORS");
      a.action(Action::ColumnSettings);
    }
    a.action(Action::Back);check(!a.atticMode && q.focus < 0, "BACK: the chamber");
    a.action(Action::TrackSettings);check(a.atticMode && a.page == Page::AtticSettings, "B: its SETTINGS");
    {
      int f[8];const int nf = atticSettingFields(true, f);
      check(nf == 8 && f[4] == AsfMorph && f[5] == AsfRandomMorph && f[6] == AsfPitchGlide && f[7] == AsfRouting && f[0] == AsfOutput && f[1] == AsfPan && f[2] == AsfDelay && f[3] == AsfReverb, "a seat's track: LEVEL, PAN, DELAY, REVERB, its two MORPH times, PITCH GLIDE, ROUTING");
      auto &at = *a.attic;at.settingsField = 0;
      a.action(Action::Down);a.action(Action::Left);a.action(Action::Left);check(at.pan < 0 && a.notice == "PAN", "PAN left");
      a.action(Action::Down);for (int k = 0; k < 30; ++k) a.action(Action::Right);check(std::fabs(at.delaySend - .3f) < 1e-4f, "DELAY send 30%");
      a.action(Action::Down);for (int k = 0; k < 40; ++k) a.action(Action::Right);check(std::fabs(at.reverbSend - .4f) < 1e-4f, "REVERB send 40%");
      AudioStats st;Canvas cv(1024, 768);a.notice.clear();drawUI(cv, a, st);
      const char *dir = getenv("PARLIAMENT_SCREENSHOTS");if (dir) writePPM(cv, std::string(dir) + "/parliament-attic-track.ppm");
    }
    a.action(Action::Back);a.action(Action::Back);check(!a.atticMode && q.focus < 0, "BACK: the chamber");
    // emptying the seat empties its ATTIC
    parliamentEmptySeat(a, 1);
    check(q.seat[1].kind == PkEmpty, "the seat empty");
  }

  printf("parliament tests passed\n");
  return 0;
}
