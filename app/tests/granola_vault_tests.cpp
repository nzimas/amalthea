// SPDX-License-Identifier: GPL-3.0-or-later
// VAULT's machines as ENGINEs of GRANOLA's SYNTH (src/granola_vault.hpp): the row of ENGINEs, recipes and draws, snapshots, sessions, undo, the line
// rendered for the grains, played live by BALLSY and FUGITIVE, a long session beside a fresh start, a seat, the cost. Whatever is on
// VAULT's shelf is tested, a new machine too. Parts by name; "render FROM EVERY".
#include "../src/core.hpp"
#include "../src/granola.hpp"
#include "../src/granola_ballsy.hpp"
#include "../src/granola_dsp.hpp"
#include "../src/granola_synth.h"
#include "../src/granola_vault.hpp"
#include "../src/vault_luna.hpp"
#include "../src/lifeblood.hpp"
#include "../src/parliament.hpp"
#include "../src/ui.hpp"
#include <unistd.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <set>
using namespace amalthea;
// LUNA is a SOURCE of its own, no ENGINE (tests/granola_luna_tests.cpp): left out here, but for what is rendered, which SEANCE plays too.
static int engines() { return vaultMachines() - 1; }
static int nth(int k) { return granolaEngineMachine(GranolaSynthChoices + k); }
static int failures = 0, From = 0, Every = 1;
static void check(bool b, const std::string &m) { if (!b) { std::printf("FAIL %s\n", m.c_str()); ++failures; } }
static bool silent(int m) { return !vaultThere(m); }   // nothing to hear
static GranolaSynth tone(int m, int recipe, uint32_t seed) { GranolaTrackState t; granolaTakeSynth(t, 2 + m); granolaDrawSynthSound(t.syn, recipe, seed); granolaDrawSynthLine(t.syn, seed * 31 + 7); return t.syn; }
static double rms(const std::vector<float> &x) { double q = 0; for (float v : x) q += double(v) * v; return std::sqrt(q / double(std::max<size_t>(1, x.size()))); }
static void open(Editor &e, int m) { e.splash = false; e.openGranola(); auto &g = *e.granola; g.tracks = GranolaTracks; e.action(Action::TrackSettings); g.setting = GsSource; e.action(Action::Right); g.setting = GsEngine; for (int k = 0; k < granolaEngines() - granolaMachineEngine(m); ++k) e.action(Action::Left); }

static void sources() {
  check(granolaEngines() == GranolaSynthChoices + engines() && granolaMachineEngine(VmLuna) < 0, "every machine an ENGINE, but for LUNA"); for (int k = 0; k < GranolaSources; ++k) for (int q = 0; q < engines(); ++q) if (const int m = nth(q); m >= 0) check(std::string(granolaSourceName(k)) != vaultMachineName(m), "none a SOURCE of its own");
  for (int q = 0; q < engines(); ++q) {
    const int m = nth(q); Editor e; e.entropy = 0x3141u + uint32_t(m); open(e, m); auto &g = *e.granola; auto &t = g.track[0]; const std::string n = vaultMachineName(m);
    check(t.vault() && t.synth && !t.metalbox() && granolaVaultMachine(t.syn) == m && t.syn.seed && t.syn.lineSeed && t.synthSerial && granolaSourceOf(t) == 1 && e.notice == n && e.noticeDetail == t.name && t.name == vaultRecipeName(*t.syn.tone), "ENGINE: " + n);
    const auto kept = t.syn; const auto sends = std::pair(t.delay, t.reverb); for (int k = 0; k < granolaEngines(); ++k) e.action(Action::Right); check(t.vault() && t.syn == kept, n + ": all the way round, as it was left"); g.setting = GsSource; for (int k = 0; k < GranolaSources; ++k) e.action(Action::Right); check(t.vault() && t.syn == kept, n + ": the SYNTH left, past METALBOX, and come back to"); for (int k = 0; k < 5; ++k) e.action(Action::Left); check(t.metalbox(), "METALBOX"); for (int k = 0; k < 5; ++k) e.action(Action::Right); check(t.vault() && t.syn == kept, "and back"); check(int(t.synAside.size()) == engines() + 2, "every other one waits, METALBOX and CORPUS too");
    std::array<int, GranolaSettings> rows{}; const int count = granolaSettingRows(t, TtSource, rows); check(count == 5 && rows[1] == GsEngine && rows[2] == GsFamily && rows[3] == GsSample && rows[4] == GsMode, "its rows: SOURCE, ENGINE, FAMILY, SYNTH, MODE");
    g.setting = GsFamily; std::set<std::string> f; for (size_t k = 0; k < vaultFamilies(m).size(); ++k) { f.insert(granolaVaultFamily(t.syn)); e.action(Action::Right); check(t.name == vaultRecipeNameOf(m, t.syn.recipe) && e.noticeDetail == t.name, "FAMILY: its first recipe"); } check(f.size() == vaultFamilies(m).size(), n + ": every family"); { const auto was = granolaVaultFamily(t.syn); const int r = t.syn.recipe; e.action(Action::Enter); int many = 0; for (int q = 0; q < vaultMachine(m).recipes; ++q) many += was == vaultRecipeFamily(m, q); check(granolaVaultFamily(t.syn) == was && (many == 1 || t.syn.recipe != r), n + ", ENTER: another of it"); }
    g.setting = GsSample; std::set<int> had; for (int k = 0; k < vaultMachine(m).recipes; ++k) { had.insert(t.syn.recipe); e.action(Action::Right); } check(int(had.size()) == vaultMachine(m).recipes, n + ": every recipe within reach"); { const auto was = t.syn; e.action(Action::Left); e.action(Action::Right); check(granolaSameTone(was, t.syn), "and back"); e.action(Action::Enter); check(t.syn.recipe == was.recipe && !granolaSameTone(was, t.syn), "ENTER: drawn again"); }
    for (int k = 0; k < 20; ++k) { const auto was = t.syn; const auto serial = t.synthSerial; e.action(Action::Shift2Down); e.action(Action::RandomizeColumn); e.action(Action::Shift2Up); check(t.syn.recipe == was.recipe && t.syn != was && !granolaSameTone(t.syn, was) && t.synthSerial != serial, "FUNC + X: a variation in its recipe"); e.action(Action::ShiftDown); e.action(Action::RandomizeColumn); e.action(Action::ShiftUp); check(t.vault() && granolaVaultMachine(t.syn) == m && t.syn != was && e.notice == n && e.noticeDetail == t.name, "SHIFT + X: a new one, of the same machine"); }
    check(sends == std::pair(t.delay, t.reverb), "the sends are the performer's");
    // undo, snapshots, a session
    { const auto was = t.syn; e.action(Action::ShiftDown); e.action(Action::RandomizeColumn); e.action(Action::ShiftUp); const auto now = t.syn; e.action(Action::Undo); check(t.syn == was, n + ": undone"); e.action(Action::Redo); check(t.syn == now, "and done again"); }
    g.setting = GsMode; e.action(Action::Right); check(t.bouncing(), "BALLSY"); const auto now = t.syn; granolaStoreSnapshot(g, 5, nullptr); g.setting = GsSource; for (int k = 0; k < 2; ++k) e.action(Action::Left); const auto other = t.syn; const auto serial = t.synthSerial; granolaRecallSnapshot(g, 5, nullptr); check(t.vault() && t.syn == now && t.bouncing() && t.synthSerial != serial, n + ": a snapshot holds it"); (void)other;
    auto dir = std::filesystem::temp_directory_path() / ("granola-vault-test-" + std::to_string(getpid()) + "-" + std::to_string(m)); std::filesystem::remove_all(dir); std::string error; LifebloodSession net, nb; check(saveGranola(g, net, dir.string(), 0, error), "saved: " + error); GranolaState back; check(loadGranola(back, nb, dir.string(), 0, error), "loaded: " + error); const auto &b = back.track[0]; check(b.vault() && b.syn == now && b.name == t.name && b.ballsy, n + ": comes back from a session"); check(b.synAside == t.synAside && b.synAside.size() == size_t(engines()) + 2, "and all that wait"); { g.setting = GsSource; for (int k = 0; k < 5; ++k) e.action(Action::Left); check(t.metalbox() && saveGranola(g, net, dir.string(), 1, error), "METALBOX in its place, saved"); GranolaState c; check(loadGranola(c, nb, dir.string(), 1, error) && c.track[0].metalbox() && !granolaToSynth(c.track[0]) && c.track[0].syn == now, n + ": the SYNTH it returns to is in the session"); for (int k = 0; k < 5; ++k) e.action(Action::Right); check(t.syn == now, "(as it was)"); } check(back.stored[5] && back.snapshots[5].track[0].syn == now && back.snapshots[5].track[0].synAside == t.synAside, "and its snapshot"); std::filesystem::remove_all(dir);
    Canvas c(1024, 768); for (Page p : {Page::GranolaTrack, Page::GranolaSettings}) { e.page = p; drawUI(c, e, AudioStats(), false); }
  }
}
static void render() {   // every recipe, its line and a sound for the grains: heard, whole, going round without a jump
  int k = 0, soft = 0, lines = 0; std::set<int> styles; for (int m = 0; m < vaultMachines(); ++m) for (int r = 0; r < vaultMachine(m).recipes; ++r, ++k) {
    if (k % Every != From || silent(m) || m == VmLuna) continue; const auto s = tone(m, r, uint32_t(r * 977 + 5)); std::vector<GranolaNote> steps; int ticks = 0; float level = 0; const auto x = granolaRenderSynth(s, k % 12, k % 5, steps, ticks, &level); const std::string n = std::string(vaultMachineName(m)) + ", " + vaultRecipeNameOf(m, r); styles.insert(granolaSynthStyle(s));
    check(!steps.empty() && ticks > 0 && x && x->seconds() > .5, n + ": a line"); float peak = 0; for (float p : x->peaks) peak = std::max(peak, p); check(level > 0 && std::isfinite(level) && peak > .5f && peak < .95f, n + ": heard: " + std::to_string(level)); if (level > 60) { ++soft; std::printf("soft: %s, %.0f\n", n.c_str(), level); } ++lines; check(level < 1000, n + ": next to silent"); check(std::abs(granolaSynthOctave(s)) <= 2, "its register");
  }
  check(soft <= 1 + lines / 100, "few that need much bringing up (a sound may fade towards the top of the keyboard): " + std::to_string(soft) + " of " + std::to_string(lines)); std::printf("%zu kinds of line\n", styles.size()); check(styles.size() >= 6, "lines of many kinds");
}
static void same() { for (int m = 0; m < vaultMachines(); ++m) if (!silent(m)) for (int r : {1, 40}) { const auto s = tone(m, r, 9); std::vector<GranolaNote> a, b; int ta, tb; float la, lb; const auto x = granolaRenderSynth(s, 0, 2, a, ta, &la), y = granolaRenderSynth(s, 0, 2, b, tb, &lb); check(x->peaks == y->peaks && la == lb && ta == tb, std::string("the same twice: ") + vaultMachineName(m)); } }
static std::vector<float> live(GranolaInstrument &i, double s) { std::vector<float> o(size_t(s * GranolaRate / 256) * 512); for (size_t k = 0; k < o.size(); k += 512) i.render(o.data() + k, 256); return o; }
static void played() {   // BALLSY's and FUGITIVE's instrument: thousands of notes, let go, and then as when just made
  for (int m = 0; m < vaultMachines(); ++m) if (!silent(m)) for (int r = 3; r < vaultMachine(m).recipes; r += vaultMachine(m).recipes / 6) {
    const auto s = tone(m, r, 77); const std::string n = std::string(vaultMachineName(m)) + ", " + vaultRecipeNameOf(m, r); auto i = GranolaInstrument::make(s, 0, 1); check(!i->active(), "at rest"); check(i->note(100, 20000, 50, 100), "a note taken"); check(i->active() > 0, "it is coming"); const auto first = live(*i, 1); check(rms(first) > 1e-4, n + ": heard live");
    uint32_t d = 5; auto dice = [&] { d ^= d << 13; d ^= d >> 17; d ^= d << 5; return d; }; bool whole = true; for (int k = 0; k < 400; ++k) { for (int q = 0; q < 5; ++q) i->note(int(dice() % 4000), int(500 + dice() % 30000), 30 + int(dice() % 60), 1 + int(dice() % 127)); for (float v : live(*i, .05)) whole &= std::isfinite(v) && std::fabs(v) < 80; } check(whole, n + ": whole");
    i->release(); live(*i, 6); check(!i->active(), n + ": silent once let go"); { const auto x = live(*i, .2); check(rms(x) == 0, "and stays so"); }
    auto fresh = GranolaInstrument::make(s, 0, 1); i->note(0, 30000, 52, 100); fresh->note(0, 30000, 52, 100); const double a = rms(live(*i, 1.2)), b = rms(live(*fresh, 1.2)); check(a > b * .4 && a < b * 2.5, n + ": as good after two thousand notes: " + std::to_string(a / b));
  }
}
static void session() {   // GRANOLA itself, one machine after another in the same track, all three MODEs; beside it one just opened
  auto run = [](GranolaAudio &a, double seconds) { static float b[512]; double q = 0; size_t n = 0; for (int k = 0; k < int(seconds * GranolaRate / 256); ++k) { std::fill(b, b + 512, 0.f); a.render(b, 256); for (float x : b) { check(std::isfinite(x) && std::fabs(x) <= 1.5f, "a number, and no blast"); q += double(x) * x; ++n; } } return std::sqrt(q / double(n)); };
  GranolaState g; g.tracks = GranolaTracks; GranolaAudio a; a.activate(true); int off = 0, n = 0; std::string which;
  for (int turn = 0; turn < 3 * vaultMachines(); ++turn) if (!silent(turn % vaultMachines()) && turn % vaultMachines() != VmLuna) for (int mode = 0; mode < 3; ++mode) {
    GranolaTrackState &t = g.track[size_t(turn % GranolaTracks)]; const uint32_t seed = uint32_t(turn * 7919 + mode * 31 + 3); granolaTakeSynth(t, 2 + turn % vaultMachines()); granolaDrawSynthSound(t.syn, -1, seed); granolaDrawSynthLine(t.syn, seed + 1); t.ballsy = mode == 1; t.fugitive = mode == 2; uint32_t q = seed; if (mode == 1) granolaRandomizeBallsy(t, q); if (mode == 2) granolaRandomizeFugitive(t, q); t.value[GLevel] = .7f; t.playing = true;
    std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> x{}; std::array<std::shared_ptr<GranolaInstrument>, GranolaTracks> i{}, j{}; float level = 1; const size_t k = size_t(turn % GranolaTracks); x[k] = granolaRenderSynth(t.syn, g.root, g.scale, t.steps, t.stepTicks, &level); i[k] = GranolaInstrument::make(t.syn, g.root, level); j[k] = GranolaInstrument::make(t.syn, g.root, level);
    a.submit(g, x, i); run(a, 1); const double kept = run(a, 3); GranolaAudio f; f.activate(true); f.submit(g, x, j); run(f, 1); const double now = run(f, 3); ++n; if (std::max(kept, now) < .001) { std::printf("quiet: %s mode %d\n", granolaSynthRecipeName(t.syn).c_str(), mode); ++off; } else if (kept < now * .3 || kept > now * 3.3) { ++off; which += " " + granolaSynthRecipeName(t.syn); } t.playing = false; a.submit(g, x, i); run(a, .6);
  }
  std::printf("%d of %d off%s\n", off, n, which.c_str()); check(off <= n / 9, "as good at the end as at the start");
}
static void seats() { Editor e; e.splash = false; e.entropy = 0x77aa57u; e.page = Page::Appliances; e.openParliament(); auto &p = *e.parliament; check(parliamentAddSeat(e, 2, PkGranola, 5), "a seat"); std::set<std::string> had; for (uint32_t k = 0; k < 400; ++k) { parliamentDrawSeat(e, 2, 700 + k); const auto &t = p.granola->track[0]; if (t.vault()) { had.insert(parliamentSeatDetail(e, 2)); check(parliamentSeatName(e, 2) == t.name && !t.name.empty(), "its name"); const auto was = t.syn; check(parliamentDrawSeatPart(e, 2, false, k) && granolaSameTone(t.syn, was) && t.syn.lineSeed != was.lineSeed, "X held: its line"); check(parliamentDrawSeatPart(e, 2, true, k + 9) && t.vault() && !granolaSameTone(t.syn, was), "FUNC + X held: its sound"); } } int quiet = 0; for (int m = 0; m < vaultMachines(); ++m) quiet += silent(m); check(had.size() == size_t(engines() - quiet), "every machine that sounds comes to a seat: " + std::to_string(had.size())); }
static void old() {   // a session of a machine that is not here: it loads, the track without it
  GranolaState g; granolaTakeSynth(g.track[0], 3); granolaDrawSynthSound(g.track[0].syn, 4, 5); granolaDrawSynthLine(g.track[0].syn, 6); auto dir = std::filesystem::temp_directory_path() / ("granola-vault-old-" + std::to_string(getpid())); std::filesystem::remove_all(dir); std::string error; LifebloodSession net, nb; check(saveGranola(g, net, dir.string(), 0, error), "saved"); const auto path = granolaSessionPath(dir.string(), 0); std::string text; { std::ifstream f(path); text.assign(std::istreambuf_iterator<char>(f), {}); } const auto at = text.find("\"ARP 2600\""); check(at != std::string::npos, "by name"); text.replace(at, 10, "\"ARP 9999\""); { std::ofstream f(path); f << text; } GranolaState b; check(loadGranola(b, nb, dir.string(), 0, error) && !b.track[0].synth, "a machine not on this shelf: the rest loads"); std::filesystem::remove_all(dir);
}
static void cost() { for (int m = 0; m < vaultMachines(); ++m) if (!silent(m)) { double worst = 0; for (int r = 0; r < vaultMachine(m).recipes; r += vaultMachine(m).recipes / 24) { auto i = GranolaInstrument::make(tone(m, r, 5), 0, 1); for (int k = 0; k < 24; ++k) i->note(k * 4000, 30000, 40 + k % 30, 100); const auto c = std::chrono::steady_clock::now(); live(*i, 3); worst = std::max(worst, std::chrono::duration<double>(std::chrono::steady_clock::now() - c).count() / 3); } std::printf("%s live: at most %.2f%% of a core\n", vaultMachineName(m), worst * 100); check(worst < .08, "its cost"); } }
int main(int argc, char **argv) {
  const std::string only = argc > 1 ? argv[1] : ""; if (argc > 3) { From = std::atoi(argv[2]); Every = std::max(1, std::atoi(argv[3])); } const std::pair<const char *, void (*)()> part[] = {{"sources", sources}, {"render", render}, {"same", same}, {"played", played}, {"session", session}, {"seats", seats}, {"old", old}, {"cost", cost}};
  bool any = false; for (auto &[n, f] : part) if (only.empty() || only == n) { f(); any = true; } if (!any) { std::printf("no such part\n"); return 2; } std::printf("%d failures\n", failures); return failures != 0;
}
