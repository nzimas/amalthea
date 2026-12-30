// ARSONIST's members (docs/ARSONIST.md, "GENRE, STYLE and PART of a member"): the three and the draws from any of them, the
// same for every engine, in ARSONIST by itself, in a PARLIAMENT seat and in an ORCHESTRA seat; snapshots, sessions and undo keep them; sessions
// saved before open as they were.
#include "arsonist.hpp"
#include "arsonist_gen.hpp"
#include "core.hpp"
#include "orchestra.hpp"
#include "parliament.hpp"
#include "ui.hpp"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unistd.h>
using namespace amalthea;
namespace fs = std::filesystem;

static void check(bool b, const std::string &m) { if (!b) { fprintf(stderr, "FAIL: %s\n", m.c_str()); exit(1); } }
static const int Engines[] = {AeRhythm, AeLead, AeBass, AeDrums, AeObrador, AeHive, AeOrchestra, AeVap, AeFmDrums};
static std::string slurp(const std::string &p) { std::ifstream in(p, std::ios::binary);std::stringstream s;s << in.rdbuf();return s.str(); }

// An editor with an ARSONIST member's page open: in a seat of PARLIAMENT or ORCHESTRA, or in ARSONIST by itself, in a band.
enum Host { InParliament, InOrchestra, Alone };
static const char *const HostName[] = {"PARLIAMENT ", "ORCHESTRA ", "ARSONIST "};
struct Seat {
  Editor e;Host host;
  Seat(Host o, int engine, uint32_t seed) : host(o) {
    e.splash = false;e.entropy = seed;
    if (o == Alone) { e.openArsonist();auto &g = *e.arsonist;g.selected = 2;do arsSessionSettingStep(g, AxsGenre, 1, false); while (g.any);   // (a band of one style, a part with everyone in)
      arsDrawPartType(g, arsRiffShown(g), AfHalf, seed);g.riff[size_t(arsRiffShown(g))].lineup = 0xff;arsSetEngine(g, 2, engine, seed + 1);arsMemberAnew(g, arsRiffShown(g), 2, seed + 2);
      e.page = Page::ArsonistTrack;++g.revision;check(g.any == 0 && e.hostSeat() < 0, "ARSONIST by itself, one STYLE");return; }
    if (o == InOrchestra) { e.openOrchestra();check(e.orchestraOpen(0, PkArsonist, seed), "ARSONIST over an ORCHESTRA seat"); }
    else { e.openParliament();check(parliamentAddSeat(e, 0, PkArsonist, seed), "ARSONIST in a PARLIAMENT seat");parliamentSync(e);e.parliamentFocus(0); }
    arsSetEngine(a(), track(), engine, seed + 1);arsMemberAnew(a(), riff(), track(), seed + 2);++a().revision;
    check(e.page == Page::ArsonistTrack && e.hostSeat() >= 0, "the member's page, in a seat");
    e.notice.clear();
  }
  ArsonistState &a() { return host == Alone ? *e.arsonist : *e.parliament->arsonist; }
  int track() { return a().selected; }
  int riff() { return arsRiffShown(a()); }
  int style() { return arsTrackStyle(a(), track()); }
  int genre() { return arsonistGenreOf(style()); }
  int part() { return arsMemberPart(a(), riff(), track()); }
  const ArsPart &notes() { return a().riff[size_t(riff())].part[size_t(track())]; }
  void act(Action x) { e.action(x); }
  void shifted(Action x) { e.action(Action::ShiftDown);e.action(x);e.action(Action::ShiftUp); }
  void func(Action x) { e.action(Action::Shift2Down);e.action(x);e.action(Action::Shift2Up); }
};

static void gestures(Host host, int engine) {
  const std::string who = std::string(HostName[host]) + arsonistEngineName(engine) + ": ";
  Seat s(host, engine, 0x4d00u + uint32_t(engine));
  const bool drums = arsDrumEngine(engine);
  // X held: other genres and other parts
  std::set<int> genres, styles, parts;
  for (int k = 0; k < 160; ++k) {
    const ArsPart was = s.notes();
    s.act(Action::RandomizeColumn);
    check(!s.notes().notes.empty() && !(s.notes() == was), who + "X held: a new part, never silence");
    genres.insert(s.genre());styles.insert(s.style());parts.insert(s.part());
  }
  check(genres.size() == ArsonistGenres, who + "X held: every genre comes (" + std::to_string(genres.size()) + ")");
  check(styles.size() >= 14, who + "X held: many styles (" + std::to_string(styles.size()) + ")");
  check(parts.size() >= 4, who + "X held: many parts (" + std::to_string(parts.size()) + ")");
  // GENRE, STYLE, PART: the first three knobs of the first panel
  check(s.a().unit[size_t(s.track())] == 0 && s.a().knob[size_t(s.track())][0] == 0, who + "GENRE first");
  std::set<int> round;
  for (int k = 0; k < ArsonistGenres; ++k) {
    const int part = s.part(), genre = s.genre();
    s.act(Action::Right);
    check(s.genre() == (genre + 1) % ArsonistGenres, who + "GENRE: the next");
    check(s.part() == part, who + "GENRE turned: PART stays (" + arsPartText(s.notes()) + ")");
    check(!s.notes().notes.empty(), who + "GENRE turned: notes");
    round.insert(s.genre());
  }
  check(round.size() == ArsonistGenres, who + "GENRE: all of them round");
  s.act(Action::Down);
  for (int k = 0; k < 8; ++k) { const int part = s.part(), genre = s.genre();s.act(Action::Right);check(s.genre() == genre && s.part() == part, who + "STYLE turned: GENRE and PART stay"); }
  s.act(Action::Down);
  const int style = s.style();const auto all = arsMemberParts(s.a(), s.riff(), s.track());
  std::set<int> seen;
  for (size_t k = 0; k < all.size(); ++k) { const int was = s.part();s.act(Action::Right);seen.insert(s.part());check(s.part() != was && s.style() == style, who + "PART turned: the next, GENRE and STYLE stay");check(!s.notes().notes.empty(), who + "PART turned: notes"); }
  check(seen.size() == all.size(), who + "PART: every one round (" + std::to_string(seen.size()) + " of " + std::to_string(all.size()) + ")");
  for (size_t k = 0; k < all.size(); ++k) { s.shifted(Action::Up);seen.erase(s.part()); }
  check(seen.empty() && s.style() == style, who + "SHIFT + UP: every one round, backwards");
  // SHIFT + X held: genre, style and part fixed; SHIFT + A held: genre and style fixed, the part drawn
  int moved = 0;
  for (int k = 0; k < 12; ++k) { const ArsPart was = s.notes();const int part = s.part();s.shifted(Action::RandomizeColumn);check(s.part() == part && s.style() == style, who + "SHIFT + X held: GENRE, STYLE and PART stay");moved += !(s.notes() == was); }
  if (s.part() != ApSynthDrone || drums) check(moved >= 9, who + "SHIFT + X held: new notes (" + std::to_string(moved) + " of 12, " + arsPartText(s.notes()) + ")");
  std::set<int> drawn;
  arsMemberIn(s.a(), s.riff(), s.track(), AsNightside, s.part(), 5);++s.a().revision;   // (a style with several parts for every engine)
  for (int k = 0; k < 24; ++k) { s.shifted(Action::LockFxLfos);check(s.style() == AsNightside, who + "SHIFT + A held: GENRE and STYLE stay");drawn.insert(s.part()); }
  if (engine != AeVap) check(drawn.size() >= 2, who + "SHIFT + A held: other parts of the genre");   // (a VAP's recipe has a role: a lead plays leads)
  // undo and redo
  for (int g : {0, 1, 2}) {
    const int st = s.style(), pt = s.part();const ArsPart was = s.notes();
    if (g == 0) s.act(Action::RandomizeColumn); else if (g == 1) s.shifted(Action::Down); else { s.a().knob[size_t(s.track())][0] = 0;s.act(Action::Right); }
    const int st2 = s.style(), pt2 = s.part();const ArsPart now = s.notes();
    check(st2 != st || pt2 != pt, who + "something changed");
    s.func(Action::PrevTrack);check(s.style() == st && s.part() == pt && s.notes() == was, who + "undo: genre, style, part and notes back");
    s.func(Action::NextTrack);check(s.style() == st2 && s.part() == pt2 && s.notes() == now, who + "redo");
  }
  { AudioStats st;Canvas c(1024, 768);s.e.notice.clear();drawUI(c, s.e, st); if (const char *dir = getenv("ARSONIST_SCREENSHOTS")) writePPM(c, std::string(dir) + "/seat-" + std::to_string(engine) + (host == InOrchestra ? "-orchestra" : host == Alone ? "-alone" : "") + ".ppm"); }
}

// A guitar's RIFF panel comes before its pedals; its rig is reached and turned as before.
static void panels() {
  Seat s(InParliament, AeRhythm, 77);auto &t = s.a().track[size_t(s.track())];
  t.delay = .3f;t.reverb = .2f;
  check(arsPanels(t) == arsUnits(t) + 1 && arsPanelUnit(t, 0) == -1, "RIFF before the pedals");
  const RigPatch rig = t.rig;const int style = s.style();
  for (int k = 0; k < 6; ++k) s.act(Action::LockParams);
  check(t.rig == rig && s.style() != style, "SHIFT + B held on RIFF: any genre, the sound kept");
  s.act(Action::RandomizeColumn);
  check(!(t.rig == rig) && t.delay == .3f && t.reverb == .2f, "X held: a rig for the genre, the sends left alone");
  for (int k = 0; k < RigPedals + 1; ++k) s.shifted(Action::Right);
  check(arsPanelUnit(t, s.a().unit[size_t(s.track())]) == AuAmp, "SHIFT + RIGHT: past the pedals, the AMP");
  const auto part = s.notes();const int amp = t.rig.amp;const auto was = t.rig;
  s.act(Action::Right);check(!(t.rig == was) || t.rig.amp != amp, "the AMP's own first knob");check(s.notes() == part, "the riff untouched");
  s.shifted(Action::Right);s.shifted(Action::Right);check(s.a().unit[size_t(s.track())] == 0, "round to RIFF");
}

// What answers a rhythm guitar is offered only when one plays; the chords are the loop's while others play notes.
static void company() {
  Seat s(InParliament, AeLead, 5);auto &a = s.a();const int r = s.riff(), lead = s.track();
  auto has = [&](int t, int kind) { const auto v = arsMemberParts(a, r, t);return std::find(v.begin(), v.end(), kind) != v.end(); };
  check(!has(lead, ApLeadHarmony) && !has(lead, ApLeadOctave), "a lead alone: no HARMONY, no OCTAVE");
  for (uint32_t k = 0; k < 200; ++k) { arsMemberAnew(a, r, lead, k * 31 + 7);check(a.riff[size_t(r)].part[size_t(lead)].kind != ApLeadHarmony && a.riff[size_t(r)].part[size_t(lead)].kind != ApLeadOctave, "nor drawn"); }
  arsMemberIn(a, r, lead, AsRust, ApLeadMelody, 3);const ArsPart was = a.riff[size_t(r)].part[size_t(lead)];
  check(!arsMemberAnyPart(a, r, lead, 9) && a.riff[size_t(r)].part[size_t(lead)] == was, "RUST has nothing for a lead alone: it says so and changes nothing");
  s.shifted(Action::LockFxLfos);check(s.e.noticeDetail == "NOTHING FOR LEAD", "on screen too: " + s.e.noticeDetail);
  check(parliamentAddSeat(s.e, 1, PkArsonist, 99), "a second member");parliamentSync(s.e);
  const int g = s.e.parliament->seat[1].index;
  arsSetEngine(a, g, AeRhythm, 8);check(arsMemberAnew(a, r, g, 11), "a rhythm guitar");
  check(has(lead, ApLeadHarmony) && has(lead, ApLeadOctave), "beside a rhythm guitar: HARMONY and OCTAVE");
  const auto chords = a.riff[size_t(r)].chords;const ArsPart before = a.riff[size_t(r)].part[size_t(lead)];
  for (uint32_t k = 0; k < 40; ++k) {
    arsMemberAnew(a, r, g, k + 100);const auto &now = a.riff[size_t(r)].chords;
    check(now.size() == chords.size() && std::equal(now.begin(), now.end(), chords.begin(), [](const ArsChord &x, const ArsChord &y) { return x.root == y.root && x.quality == y.quality && x.start == y.start; }), "the loop's chords stay while others play");
    check(a.riff[size_t(r)].part[size_t(lead)] == before, "the other seat's part untouched");
  }
}

// The chamber: X held, SHIFT + A held and SHIFT + X held on the seat itself.
static void chamber() {
  Editor e;e.entropy = 0x77;e.openParliament();check(parliamentAddSeat(e, 0, PkArsonist, 3), "a member");parliamentSync(e);e.parliamentFocus(-1);
  auto &a = *e.parliament->arsonist;const int r = arsRiffShown(a);
  std::map<int, std::set<int>> genres, parts;   // (some 440 draws for each engine: the rarest genre comes once in 26; with 44 one run in six missed enough of them)
  for (int k = 0; k < 4000; ++k) { e.action(Action::RandomizeColumn);const int en = a.track[0].engine;check(!a.riff[size_t(r)].part[0].notes.empty(), "X held on a seat: a part");genres[en].insert(arsonistGenreOf(arsTrackStyle(a, 0)));parts[en].insert(arsMemberPart(a, r, 0)); }
  for (int en : Engines) check(genres[en].size() == ArsonistGenres && parts[en].size() >= 4, std::string("the chamber's X held: ") + arsonistEngineName(en) + " in " + std::to_string(genres[en].size()) + " genres, " + std::to_string(parts[en].size()) + " parts");
  arsSetEngine(a, 0, AeRhythm, 4);arsMemberIn(a, r, 0, AsFrost, ApPedal, 5);
  std::set<int> kinds;
  for (int k = 0; k < 20; ++k) { e.action(Action::ShiftDown);e.action(Action::LockFxLfos);e.action(Action::ShiftUp);check(arsTrackStyle(a, 0) == AsFrost, "SHIFT + A held: its style kept");kinds.insert(arsMemberPart(a, r, 0)); }
  check(kinds.size() >= 3, "SHIFT + A held: other parts of its genre");
}

// ARSONIST by itself: a member's GENRE is its own. The session's, the other members, their parts and the chords stay; every
// later draw keeps it; snapshots and sessions bring it back; at the session's own style it follows the session again.
static void alone() {
  Seat s(Alone, AeRhythm, 41);auto &a = s.a();const int r = s.riff(), me = s.track();std::string err;
  for (int k = 0; k < ArsonistTracks; ++k) if (k != me) check(arsTrackStyle(a, k) == a.style && !arsHasOwnStyle(a, k), "the others play the session's STYLE");
  const int session = a.style;const auto tracks = a.track;const auto riffs = a.riff;
  for (int k = 0; k < 40; ++k) {
    s.act(Action::RandomizeColumn);
    check(a.style == session && a.any == 0, "X held: the session's STYLE stays");
    for (int t = 0; t < ArsonistTracks; ++t) if (t != me) {
      check(a.track[size_t(t)] == tracks[size_t(t)], "X held: the other members untouched");
      const auto &p = a.riff[size_t(r)].part[size_t(t)];
      check(p == riffs[size_t(r)].part[size_t(t)] || p.kind == ApLeadHarmony || p.kind == ApLeadOctave || p.kind == ApBassFollow, "X held: only parts that answer the first guitar follow it");
    }
    const auto &c = a.riff[size_t(r)].chords, &w = riffs[size_t(r)].chords;
    check(c.size() == w.size() && std::equal(c.begin(), c.end(), w.begin(), [](const ArsChord &x, const ArsChord &y) { return x.root == y.root && x.quality == y.quality && x.start == y.start; }), "the band's chords stay");
  }
  arsMemberIn(a, r, me, AsMotor, ApPedal, 3);++a.revision;check(arsHasOwnStyle(a, me) && s.style() == AsMotor, "a GENRE of its own");
  s.e.page = Page::ArsonistBand;   // the BAND page's gestures keep it
  s.act(Action::RandomizeColumn);s.shifted(Action::RandomizeColumn);s.func(Action::RandomizeColumn);s.act(Action::LockParams);
  check(s.style() == AsMotor && a.style == session, "BAND: X, SHIFT + X, FUNC + X and SHIFT + B keep the member's GENRE");
  arsDrawPartType(a, r, AfBlast, 9);arsAddPart(a, 1, AfHalf, 10);arsSetEngine(a, me, AeBass, 11);check(s.style() == AsMotor, "a part's type, a new part, another ENGINE: kept");
  const auto dir = fs::temp_directory_path() / ("arsonist-alone-tests-" + std::to_string(getpid()));fs::remove_all(dir);fs::create_directories(dir);
  check(saveArsonist(a, dir.string(), 0, err), err);ArsonistState b;check(loadArsonist(b, dir.string(), 0, err), err);
  check(b.style == session && b.track[size_t(me)] == a.track[size_t(me)] && arsTrackStyle(b, me) == AsMotor && !arsHasOwnStyle(b, (me + 1) % ArsonistTracks), "a session keeps it, for this member alone");
  // a style left over from ANY by an older build is not the member's
  b.track[0].style = AsRust;b.track[0].own = false;check(saveArsonist(b, dir.string(), 1, err), err);ArsonistState c;check(loadArsonist(c, dir.string(), 1, err), err);
  check(arsTrackStyle(c, 0) == session, "a style without the mark: the session's");fs::remove_all(dir);
  arsMemberIn(a, r, me, session, ApBassRoots, 5);check(!arsHasOwnStyle(a, me) && arsTrackStyle(a, me) == session, "back at the session's STYLE: it follows the session");
  arsMemberIn(a, r, me, AsMotor, ApBassRoots, 5);arsSessionSettingStep(a, AxsGenre, 1, false);check(!arsHasOwnStyle(a, me), "SESSION SETTINGS, GENRE: a new band, all in its STYLE");
}

static void kept() {
  const auto root = fs::temp_directory_path() / ("arsonist-seat-tests-" + std::to_string(getpid()));fs::remove_all(root);fs::create_directories(root);std::string err;
  for (int engine : {int(AeRhythm), int(AeBass), int(AeOrchestra), int(AeFmDrums)}) {
    const std::string who = std::string(arsonistEngineName(engine)) + ": ";
    // PARLIAMENT: a snapshot and a session
    Seat s(InParliament, engine, 900u + uint32_t(engine));
    const int style = s.style(), part = s.part();const ArsPart notes = s.notes();
    parliamentStoreSnapshot(s.e, 3);
    for (int k = 0; k < 3; ++k) s.act(Action::RandomizeColumn);
    check(!(s.notes() == notes), who + "drawn on");
    check(parliamentRecallSnapshot(s.e, 3), "recalled");
    check(s.style() == style && s.part() == part && s.notes() == notes, who + "a snapshot brings back genre, style, part and notes");
    check(saveParliament(s.e, root.string(), 2, err), err);
    Editor f;f.openParliament();check(loadParliament(f, root.string(), 2, err), err);
    auto &b = *f.parliament->arsonist;const int t = f.parliament->seat[0].index;
    check(arsTrackStyle(b, t) == style && arsMemberPart(b, arsRiffShown(b), t) == part && b.riff[size_t(arsRiffShown(b))].part[size_t(t)] == notes, who + "a session likewise");
  }
  // A session saved by build 260 opens as it was: written again, the same file
  const char *old = ARSONIST_OLD_SESSION;
  ArsonistState s;check(loadArsonist(s, old, 0, err), "build 260's session: " + err);
  check(saveArsonist(s, root.string(), 0, err), err);
  const std::string was = slurp(arsonistSessionPath(old, 0));std::string now = slurp(arsonistSessionPath(root.string(), 0));
  // (but for the compressor it always had, written since build 274 at the end of the effects' line: BAND, on)
  const std::string band = " 52 11 67 61 0 1\n";const size_t at = now.find(band, now.find("\nfx "));check(at != std::string::npos && s.fx.compOn, "its compressor: the one it had, on");if (at != std::string::npos) now.erase(at, band.size() - 1);
  check(!was.empty() && was == now, "build 260's session: every note, sound and style as saved");
  fs::remove_all(root);
}

int main() {
  for (Host host : {InParliament, InOrchestra, Alone}) for (int engine : Engines) gestures(host, engine);
  alone();panels();company();chamber();kept();
  fprintf(stderr, "arsonist seat tests passed\n");
}
