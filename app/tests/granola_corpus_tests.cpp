// CORPUS in GRANOLA (docs/CORPUS.md): its place among the SOURCEs and its rows, the X gestures, locks, CURATION, the three MODEs, undo,
// snapshots, sessions (older ones too), and a creature that comes back though its samples are gone. tests/corpus_tests.cpp has its engine.
#include "../src/core.hpp"
#include "../src/corpus_dsp.hpp"
#include "../src/granola.hpp"
#include "../src/granola_ballsy.hpp"
#include "../src/granola_dsp.hpp"
#include "../src/lifeblood.hpp"
#include "../src/ui.hpp"
#include <unistd.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <thread>
namespace fs = std::filesystem;
using namespace amalthea;
static int failures = 0;
static void check(bool b, const std::string &m) { if (!b) { std::printf("FAIL %s\n", m.c_str()); ++failures; } }
static void sample(const fs::path &p, int k) {
  static uint32_t r = 9; auto noise = [] { r ^= r << 13; r ^= r >> 17; r ^= r << 5; return float(r >> 8) / 8388608.f - 1; };
  std::vector<float> v(44100 * 4 * 2); const float hz = 98 * std::pow(2.f, float(k * 5 % 24) / 12); float lp = 0;
  for (int i = 0; i < 44100 * 4; ++i) {
    const float t = float(i) / 44100, beat = std::fmod(t, .7f + .1f * float(k % 4)); float x = 0; for (int h = 1; h < 12; ++h) x += std::sin(6.2831853f * hz * float(h) * t + float(h)) / std::pow(float(h), .7f + .25f * float(k % 5));
    lp += (.05f + .1f * float(k % 6)) * (noise() - lp); v[size_t(i) * 2] = v[size_t(i) * 2 + 1] = .09f * x * (.6f + .4f * std::sin(t * (1 + float(k % 3)))) + .1f * lp + (t > .5f ? .5f * noise() * std::exp(-beat * 60) : 0);
  }
  std::string e; check(harvest::writeWav24(p.string(), v, e), "a sample written");
}
// What the main loop does: ask, wait, render, tell the track what it hears.
struct Heard { std::shared_ptr<GranolaSample> sample; std::shared_ptr<GranolaInstrument> live; };
static Heard hear(GranolaState &g, int k) {
  auto &t = g.track[size_t(k)]; auto &s = CorpusStore::get(); s.want(k, t.syn.wish); std::shared_ptr<const CorpusCreature> c;
  for (int i = 0; i < 20000 && (!(c = s.find(t.syn.wish.key())) || !c->whole()); ++i) std::this_thread::sleep_for(std::chrono::milliseconds(2));
  check(c && c->whole(), "a creature bred"); Heard h; if (!c) return h;
  float level = 1; h.sample = granolaRenderSynth(t.syn, g.root, g.scale, t.steps, t.stepTicks, &level); h.live = GranolaInstrument::make(t.syn, g.root, level);
  t.heard = c->key; t.heardRecipe = c->recipe; for (int r = 0; r < CorpusRoles; ++r) t.parents[size_t(r)] = c->parent(r); return h;
}
static void press(Editor &e, Action down, Action up) { e.action(down); e.action(Action::RandomizeColumn); e.action(up); }

int main() {
  const fs::path root = fs::temp_directory_path() / ("granola-corpus-tests-" + std::to_string(getpid())); fs::remove_all(root); fs::create_directories(root / "SAMPLES" / "MUSIC");
  for (int k = 0; k < 13; ++k) sample(root / "SAMPLES" / "MUSIC" / ("s" + std::to_string(k) + ".wav"), k);
  auto &store = CorpusStore::get(); store.open((root / "CORPUS").string(), (root / "SAMPLES").string());
  Editor e; e.splash = false; e.openGranola(); auto &g = *e.granola; g.tracks = GranolaTracks; auto &t = g.track[0]; const float delay = t.delay, reverb = t.reverb;
  e.action(Action::TrackSettings); g.setting = GsSource; e.action(Action::Left); e.action(Action::Left); e.action(Action::Left);   // (past THRIFTY and LUNA)
  check(t.corpus() && t.synth && !t.metalbox() && !t.vault() && t.syn.wish.seed && t.syn.lineSeed && granolaSourceOf(t) == 15 && e.notice == "SOURCE" && e.noticeDetail == "CORPUS" && t.name == corpusRecipeName(t.syn.recipe), "SOURCE: CORPUS, left of LUNA, a creature and a line asked for");
  check(!granolaRenderSynth(t.syn, 0, 2, t.steps, t.stepTicks) || store.find(t.syn.wish.key()), "nothing is played before it is there");
  { std::array<int, GranolaSettings> rows{}; const int n = granolaSettingRows(t, TtSource, rows); check(n == 5 && rows[1] == GsSample && rows[2] == GsCreature && rows[3] == GsCurate && rows[4] == GsMode, "its rows: SOURCE, RECIPE, CREATURE, CURATION, MODE"); }
  hear(g, 0); const auto first = t.syn; check(!t.parents[1].empty(), "its parents have names");
  // ---- gestures
  press(e, Action::Shift2Down, Action::Shift2Up); check(t.syn.wish.parent == first.wish.key() && t.syn.recipe == first.recipe && __builtin_popcount(t.syn.wish.locks) == 2 && t.syn.line == first.line && t.syn.lineSeed == first.lineSeed && e.noticeDetail == "VARIATION", "FUNC + X: one part anew, the others and the line kept");
  { const auto waiting = t.syn; press(e, Action::Shift2Down, Action::Shift2Up); check(t.syn.wish.parent == first.wish.key() && t.syn != waiting, "pressed again before it is there: from the creature heard"); }
  { const auto now = t.syn; e.action(Action::Undo); check(t.syn != now, "undone"); e.action(Action::Redo); check(t.syn == now, "and done again"); }
  hear(g, 0); press(e, Action::ShiftDown, Action::ShiftUp); check(t.corpus() && t.syn.wish.seed != first.wish.seed && !t.syn.wish.locks && e.notice == "CORPUS" && e.noticeDetail == t.name, "SHIFT + X: another creature"); hear(g, 0);
  // ---- locks
  g.setting = GsPartA + 1; e.action(Action::Right); check(t.syn.partLocks == 2 && e.noticeDetail == "LOCKED", "BODY locked"); const auto held = store.find(t.heard);
  for (int k = 0; k < 4; ++k) { press(e, Action::ShiftDown, Action::ShiftUp); check(t.syn.wish.locks == 2 && corpusSameMethod(t.syn.recipe, held->recipe), "a draw keeps what is locked"); hear(g, 0); auto c = store.find(t.heard); check(c->part[1].file == held->part[1].file && c->part[1].index == held->part[1].index, "the same sample's"); press(e, Action::Shift2Down, Action::Shift2Up); check(t.syn.wish.locks & 2, "a variation too"); hear(g, 0); }
  { const auto key = t.heard; e.action(Action::Enter); check(t.syn.wish.parent == key && t.syn.wish.locks == 5, "ENTER on a part: that one anew"); hear(g, 0); } e.action(Action::Left); check(!t.syn.partLocks, "free");
  { GranolaTrackState q = t; for (int r = 0; r < corpusRecipes(); ++r) if (corpusRecipeRoles(r) == 2) q.heardRecipe = r; q.syn.partLocks = 4; granolaDrawCorpus(q, -1, 77); check(!q.syn.wish.locks, "a lock on a part the creature has not holds nothing"); }
  // ---- how far a creature has come: towards the whole, never back
  { press(e, Action::ShiftDown, Action::ShiftUp); const auto key = t.syn.wish.key(); store.want(0, t.syn.wish); float last = 0; bool on = true; int steps = 0;
    for (int i = 0; i < 20000 && !store.find(key); ++i) { const auto v = store.view(); if (v.key == key) { on &= v.progress >= last && v.progress <= 1; steps += v.progress > last; last = v.progress; } std::this_thread::sleep_for(std::chrono::microseconds(200)); }
    check(on && steps >= 2, "progress grows while it is bred"); hear(g, 0); }
  // ---- CURATION
  g.setting = GsCreature; { const auto was = t.syn.wish; e.action(Action::Right); check(t.syn.wish.pick == 1 && t.syn.wish.seed == was.seed, "CREATURE: the brood's next"); hear(g, 0); e.action(Action::Left); check(t.syn.wish == was, "and back"); }
  g.setting = GsCurate; { const auto key = t.syn.wish.key(); e.action(Action::Right); check(!t.syn.curate && t.syn.wish.key() == key && e.noticeDetail == "OFF", "CURATION off: the creature there stays"); }
  press(e, Action::ShiftDown, Action::ShiftUp); check(!t.syn.wish.curated, "the next is made without it"); { std::array<int, GranolaSettings> rows{}; check(granolaSettingRows(t, TtSource, rows) == 4, "and there is no CREATURE row"); } hear(g, 0);
  // ---- every recipe within reach; the page of another track
  g.setting = GsSample; { std::vector<bool> had(size_t(corpusRecipes()), false); for (int k = 0; k < corpusRecipes(); ++k) { had[size_t(t.syn.recipe)] = true; e.action(Action::Right); } check(std::count(had.begin(), had.end(), true) == corpusRecipes(), "RECIPE steps through them all"); } hear(g, 0);
  g.setting = GsPartA; { Canvas c(1024, 768); e.page = Page::GranolaSettings; drawUI(c, e, AudioStats(), false); e.page = Page::GranolaTrack; drawUI(c, e, AudioStats(), false); { const auto still = c.pixels; g.corpus.waiting = 1; g.corpus.files = 13; g.corpus.progress[0] = 40; drawUI(c, e, AudioStats(), false); check(c.pixels != still, "BREEDING over what plays meanwhile"); const auto forty = c.pixels; if (const char *dir = std::getenv("GRANOLA_SCREENSHOTS")) writePPM(c, std::string(dir) + "/breeding.ppm"); g.corpus.progress[0] = 80; drawUI(c, e, AudioStats(), false); check(c.pixels != forty, "and its bar grows"); } g.corpus = {}; e.page = Page::GranolaSettings; }
  e.action(Action::NextTrack); check(g.setting == GsSource, "a track without parents shows SOURCE"); e.action(Action::Down); e.action(Action::PrevTrack);
  // ---- the three MODEs, through GRANOLA's audio
  for (int mode = 0; mode < 3; ++mode) for (int r : {2, 9, 13, 17}) {
    GranolaState s; s.playAll(false); auto &q = s.track[0]; granolaTakeSynth(q, GranolaCorpusKind); granolaDrawSynthSound(q.syn, r, 60 + uint32_t(r)); granolaDrawSynthLine(q.syn, 61); q.ballsy = mode == 1; q.fugitive = mode == 2; uint32_t d = 12; if (mode == 1) granolaRandomizeBallsy(q, d); if (mode == 2) granolaRandomizeFugitive(q, d); q.value[GLevel] = .8f; q.playing = true;
    const Heard h = hear(s, 0); std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> x{}; std::array<std::shared_ptr<GranolaInstrument>, GranolaTracks> i{}; x[0] = h.sample; i[0] = h.live; GranolaAudio a; a.activate(true); a.submit(s, x, i);
    double sum = 0; bool whole = true; static float b[512]; for (int k = 0; k < 5 * 44100 / 256; ++k) { std::fill(b, b + 512, 0.f); a.render(b, 256); for (float v : b) { whole &= std::isfinite(v) && std::fabs(v) <= 1.5f; sum += double(v) * v; } }
    check(whole && std::sqrt(sum / (5 * 44100 * 2)) > .002, std::string(corpusRecipeName(r)) + ", mode " + std::to_string(mode) + ": heard, and no blast");
  }
  check(t.delay == delay && t.reverb == reverb, "the sends are the performer's");
  // ---- snapshots and sessions
  const auto now = t.syn; granolaStoreSnapshot(g, 3, nullptr); press(e, Action::ShiftDown, Action::ShiftUp); hear(g, 0); const auto later = t.syn; const auto serial = t.synthSerial;
  granolaRecallSnapshot(g, 3, nullptr); check(t.corpus() && t.syn == now && t.synthSerial != serial, "a snapshot holds the creature"); granolaRecallSnapshot(g, 3, nullptr); { t.syn = later; t.name = granolaSynthRecipeName(t.syn); check(granolaCorpusKeys(g).size() == 2, "what the machine names: the track's and the snapshot's"); }
  std::vector<int16_t> pcm; { store.want(1, now.wish); std::shared_ptr<const CorpusCreature> c; for (int i = 0; i < 5000 && (!(c = store.find(now.wish.key())) || !c->whole()); ++i) std::this_thread::sleep_for(std::chrono::milliseconds(2)); check(bool(c), "the snapshot's creature"); if (c) pcm = c->zone[2].pcm; store.rest(1); }
  std::this_thread::sleep_for(std::chrono::milliseconds(500));   // (its files written)
  std::string error; LifebloodSession net, nb; const std::string slots = (root / "slots").string(); check(saveGranola(g, net, slots, 0, error), "saved: " + error);
  int files = 0; for (auto &f : fs::directory_iterator(root / "CORPUS" / "CREATURES")) { (void)f; ++files; } check(files == 2, "its two creatures stay on the card");
  store.close(); fs::remove_all(root / "SAMPLES" / "MUSIC"); store.open((root / "CORPUS").string(), (root / "SAMPLES").string());
  GranolaState back; check(loadGranola(back, nb, slots, 0, error), "loaded: " + error); check(back.track[0].corpus() && back.track[0].syn == later && back.snapshots[3].track[0].syn == now && back.track[0].name == t.name, "the session has both");
  hear(back, 0); granolaRecallSnapshot(back, 3, nullptr); hear(back, 0); { auto c = store.find(now.wish.key()); check(c && !pcm.empty() && c->zone[2].pcm == pcm, "the samples gone, the same creature"); }
  { // an older session, without a word of CORPUS: as it was
    GranolaState old; old.track[0].synth = true; granolaDrawSynthSound(old.track[0].syn, 3, 5); granolaDrawSynthLine(old.track[0].syn, 6); check(saveGranola(old, net, slots, 1, error), "saved"); std::ifstream i(granolaSessionPath(slots, 1)); std::string all((std::istreambuf_iterator<char>(i)), {}); check(all.find("CORPUS") == std::string::npos, "nothing of it is written for the others"); GranolaState b; check(loadGranola(b, nb, slots, 1, error) && b.track[0].syn == old.track[0].syn, "and read back as before"); }
  { // METALBOX, CORPUS and the SYNTH behind them
    GranolaTrackState q; granolaTakeEngine(q, 3, 8); const auto synth = q.syn; granolaTakeSynth(q, 1); granolaDrawSynthSound(q.syn, -1, 9); granolaTakeSynth(q, GranolaCorpusKind); check(q.corpus() && q.aside(1), "METALBOX waits behind CORPUS"); granolaToSynth(q); check(q.syn == synth, "and the SYNTH comes back with its ENGINE"); }
  store.close(); fs::remove_all(root); std::printf(failures ? "%d failures\n" : "granola corpus: all good\n", failures); return failures ? 1 : 0;
}
