// ORCHESTRA (docs/ORCHESTRA.md): loops recorded, folded, streamed and stopped to the frame; the seats, the recorder,
// snapshots, sessions, undo, LIFEBLOOD, and every screen. With a part's name as an argument, only that part runs.
#include "morphine_waves.hpp"
#include "orchestra.hpp"
#include "speakers.hpp"
#include "fx_audio.hpp"
#include "orchestra_bank.hpp"
#include "orchestra_dsp.hpp"
#include "arsonist.hpp"
#include "arsonist_dsp.hpp"
#include "arsonist_gen.hpp"
#include "atomsmash.hpp"
#include "attic_dsp.hpp"
#include "audio.hpp"
#include "core.hpp"
#include "drumatic_dsp.hpp"
#include "granola_dsp.hpp"
#include "lifeblood.hpp"
#include "parliament_dsp.hpp"
#include "studio_recorder.hpp"
#include "ui.hpp"
#include "vault.hpp"
#include "vault_dsp.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <string>
#include <thread>
#include <vector>
#include <unistd.h>
using namespace amalthea;
namespace fs = std::filesystem;

// Every draw follows from this number (from the clock, or the environment's SEED); a failure prints how to run it again.
static uint64_t seed = 0;static std::string part;
static void check(bool b, const std::string &m) { if (!b) { fprintf(stderr, "FAIL: %s\n  again: SEED=%llu orchestra_tests %s\n", m.c_str(), (unsigned long long)seed, part.c_str());exit(1); } }

// An appliance whose sound is known: from the frame it is let in, a tone with a click on every quarter second; held
// again, a tail that decays for `ring` frames. What it played is kept.
struct Known : FxTrackSource {
  bool held = true;int64_t at = 0, off = -1;int64_t ring = 60000;float tone = .02f, amp = .2f;bool drone = false;
  static float played(int64_t i, float tone, float amp) { return amp * std::sin(float(double(i) * tone)) + (i % 11025 < 40 ? .5f : 0.f); }
  float rings(int64_t j) const { return drone ? .15f * std::cos(float(double(j) * .031)) : ring > 400000 && j < ring ? .15f * std::exp(-6.1f * float(j) / float(ring)) * std::cos(float(double(j) * .031)) : j < ring ? .15f * (1 - float(j) / float(ring)) * std::cos(float(double(j) * .031)) : 0.f; }
  uint32_t notes = 0;int64_t strike = -1;   // (a note by hand: at `strike` frames into the ring)
  uint32_t struck() const override { return notes; }
  int last = -1;   // (let go LastCall frames before the bar line, it plays on to the line itself: what is recorded is known to the frame)
  void hold(uint32_t mask) override { const bool h = mask & 1;if (h && !held && last < 0) last = 128;if (!h) { last = -1;if (held) { at = 0;off = -1;held = false; } } }
  void tracks(float (*lanes)[512], int n) override {
    for (int i = 0; i < n; ++i) {
      float v = 0;
      if (last >= 0 && last-- == 0) { held = true;off = 0; }
      if (!held) v = played(at++, tone, amp); else if (off >= 0) { if (off == strike) ++notes;v = rings(off) + (strike >= 0 && off >= strike ? .3f * std::sin(float(off - strike) * .05f) : 0.f);++off; }
      lanes[0][i * 2] = v;lanes[0][i * 2 + 1] = -v * .5f;
    }
  }
};

static std::string scratch() {
  static int n = 0;
  const auto p = fs::temp_directory_path() / ("orchestra-tests-" + std::to_string(getpid()) + "-" + std::to_string(n++));
  fs::remove_all(p);fs::create_directories(p);return p.string();
}

static std::vector<float> wavOf(const std::string &path) {
  std::ifstream in(path, std::ios::binary);in.seekg(44);std::vector<int16_t> x;int16_t v[2];while (in.read(reinterpret_cast<char *>(v), 4)) { x.push_back(v[0]);x.push_back(v[1]); }
  return std::vector<float>(x.begin(), x.end());
}

struct Stage {
  Editor e;
  Known known;
  std::unique_ptr<Audio> trackerAudio;std::unique_ptr<DrumaticAudio> drumatic;std::unique_ptr<GranolaAudio> granola;std::unique_ptr<ArsonistAudio> arsonist;std::unique_ptr<VaultRackAudio> vault;
  Known none;
  std::unique_ptr<ParliamentAudio> booth;std::unique_ptr<OrchestraAudio> o;
  std::string card = scratch(), why;std::function<void()> feed;
  std::vector<float> lanes = std::vector<float>(size_t(LifebloodTracks * 512));
  int64_t frames = 0;int sinceTurn = 1000;
  explicit Stage(bool real = false) {
    e.splash = false;e.entropy = 0x5eed123u;e.openOrchestra();
    if (real) {
      trackerAudio = std::make_unique<Audio>();drumatic = std::make_unique<DrumaticAudio>();granola = std::make_unique<GranolaAudio>();arsonist = std::make_unique<ArsonistAudio>();vault = std::make_unique<VaultRackAudio>();
      drumatic->activate(true);vault->activate(true);arsonist->activate(true);arsonist->setPacks(nullptr);
      booth = std::make_unique<ParliamentAudio>(*trackerAudio, *drumatic, *granola, *arsonist, nullptr, nullptr, nullptr, vault.get());
    } else booth = std::make_unique<ParliamentAudio>(known, none, none, none);
    o = std::make_unique<OrchestraAudio>(*booth);o->activate(true);
  }
  ~Stage() { o->activate(false);o.reset();std::error_code ec;fs::remove_all(card, ec); }
  OrchestraState &s() { return *e.orchestra; }
  void turn() { orchestraTick(e);o->work(e, card, why);if (feed) feed();booth->submit(*e.parliament);sinceTurn = 0; }
  // the reader keeps real time; the test runs faster, so it waits for it
  void fed() {
    for (int tries = 0; tries < 4000; ++tries) {
      bool ok = true;
      for (auto &st : o->deck().stream) {
        const int state = st.state.load();if (st.failed.load()) continue;
        if (state == OrchestraStream::Playing) { ok = ok && st.stop.load() == st.stopServed.load() && st.pos.load() + 4096 >= st.begin.load() && st.end.load() - st.pos.load() >= 16384; }
        else if (state == OrchestraStream::Cued) ok = ok && st.ready();
      }
      if (ok) return;
      std::this_thread::sleep_for(std::chrono::microseconds(500));
    }
    for (auto &st : o->deck().stream) if (st.state.load()) fprintf(stderr, "stream seat %d state %d pos %lld begin %lld end %lld stop %lld served %lld failed %d card %d N %lld\n", st.seat, st.state.load(), (long long)st.pos, (long long)st.begin, (long long)st.end, (long long)st.stop, (long long)st.stopServed, int(st.failed), int(st.fromCard), (long long)st.source.frames);
    check(false, "the reader keeps up");
  }
  // n frames; lane k's left channel gathered into `got` (all of a lane: seats 12 apart)
  void run(int64_t n, int lane = 0, std::vector<float> *got = nullptr) {
    while (n > 0) {
      const int m = int(std::min<int64_t>(n, 256));
      if (sinceTurn >= 1024) turn();
      fed();
      auto *l = reinterpret_cast<float (*)[512]>(lanes.data());
      o->tracks(l, m);
      for (int i = 0; i < m * 2; ++i) check(std::isfinite(l[lane][i]), "finite");
      if (got) for (int i = 0; i < m; ++i) got->push_back(l[lane][i * 2]);
      frames += m;sinceTurn += m;n -= m;
    }
  }
  void settle(int64_t most = 44100 * 30) { for (int64_t i = 0; i < most && (o->busy() || !s().loopOf(s().selected)); i += 1024) { run(1024);std::this_thread::sleep_for(std::chrono::milliseconds(1)); } check(!o->busy(), "the take is finished"); }
  void act(Action a) { e.action(a);turn(); }
  void func(Action a) { e.action(Action::Shift2Down);e.action(a);e.action(Action::Shift2Up);turn(); }
  void shifted(Action a) { e.action(Action::ShiftDown);e.action(a);e.action(Action::ShiftUp);turn(); }
  void open(int seat, int kind) {
    auto &q = s();if (e.page != Page::OrchestraHall) act(Action::Back);
    while (q.selected != seat) act(Action::NextTrack);
    act(Action::Enter);check(q.choosing, "ENTER on a seat: the appliances");
    while (q.chooseItem != kind - PkTracker) act(Action::Right);
    act(Action::Enter);check(q.focus == seat && e.parliamentFocusKind() == kind, "the appliance opens over the seat");
  }
  void record(int bars) {
    func(Action::Play);check(s().panelUp && s().recorder == OrArmed, "FUNC + PLAY raises the recorder");
    while (s().bars != bars) act(s().bars < bars ? Action::Up : Action::Down);
    act(Action::Play);check(s().recorder == OrWaiting, "PLAY: it records");
  }
};

// ---------------------------------------------------------------- the first loop, to the frame
// (steps: TRACKER's track so long. What is not sixteen makes bars of its own length, ending between the session's.)
static void exact(int bars, int tempo, int64_t ring, int steps = 16) {
  Stage r;auto &s = r.s();s.tempo = tempo;orchestraSync(r.e);r.known.ring = ring;
  r.open(0, PkTracker);if (steps != 16) for (auto &t : r.e.project.tracks) t.length = uint8_t(steps);
  r.record(bars);check(s.takeMeasure.steps == steps, "a bar of the sequence's steps: " + std::to_string(s.takeMeasure.steps));
  const int64_t N = steps == 16 ? orchestraBarFrames(tempo) * bars : int64_t(std::llround(double(orchestraBarFrames(tempo)) * steps * bars / 16));
  std::vector<float> got;r.run(N * 5 + 60000, 0, &got);
  for (int k = 0; k < 4000 && r.o->busy(); ++k) { r.run(256, 0, &got);std::this_thread::sleep_for(std::chrono::milliseconds(1)); }   // (written)
  r.run(44100, 0, &got);
  int64_t zero = 0;while (zero < int64_t(got.size()) && std::fabs(got[size_t(zero)]) < .4f * ParliamentAudio::engineGain(PkTracker)) ++zero;   // (its first click)
  const float g = ParliamentAudio::engineGain(PkTracker);
  auto x = [&](int64_t i) { return i < 0 ? 0.f : Known::played(i, r.known.tone, r.known.amp) * g; };
  auto model = [&](int64_t i, int64_t stop) {   // frame i since the take began
    float v = i < stop ? x(i % N) : 0;
    for (int64_t p = 1; p * N <= std::min(i, stop); ++p) if (i - p * N < ring) v += r.known.rings(i - p * N) * g;
    return v;
  };
  if (getenv("SHOW")) for (int64_t i = zero - 3; i < zero + 44; ++i) fprintf(stderr, "%lld %.5f %.5f\n", (long long)(i - zero), got[size_t(i)], model(std::max<int64_t>(0, i - zero), int64_t(1) << 50));
  float worst = 0;int64_t where = 0;
  for (int64_t i = 0; zero + i < int64_t(got.size()); ++i) { const float d = std::fabs(got[size_t(zero + i)] - model(i, int64_t(1) << 50));if (d > worst) { worst = d;where = i; } }
  fprintf(stderr, "  %d bars at %d, tail %lld: worst %.6f at %lld of %lld, dropouts %u\n", bars, tempo, (long long)ring, worst, (long long)where, (long long)N, s.dropouts);
  // (each pass still ringing brings its own rounding to 16 bits, dither and all: a step and a half of the loop's level)
  const float limit = std::max(2e-4f, 1.5f / 32767 * (s.loopOf(0) ? s.loopOf(0)->gain : 1) * float(ring / N + 2));
  check(worst < limit, "every pass is what was played, its tail over the next");
  check(s.recorder == OrLooping && s.seat[0].loop && s.seat[0].playing, "the seat holds the loop and plays it");
  auto *l = s.loopOf(0);check(l && l->frames == N && std::llabs(l->tail - ring) < 1500 && l->onCard, "the loop, its tail whole, on the card: " + std::to_string(l ? l->tail : 0));
  int64_t f = 0;check(orchestraWavFrames(orchestraLoopPath(r.card, l->id, false), f) && f == N, "the folded file");
  check(orchestraWavFrames(orchestraLoopPath(r.card, l->id, true), f) && f == N + l->tail, "the first pass with its tail");
  bool fromCard = false;for (auto &st : r.o->deck().stream) fromCard |= st.state == OrchestraStream::Playing && st.fromCard;
  check(fromCard, "and the seat plays it from there");
  check(l->bars == bars && l->steps == steps, "its bars, and their steps");
  if (steps != 16) {   // (kept by a session)
    std::string error;check(saveOrchestra(r.e, r.card, 0, error), error);Stage q;const std::string mine = q.card;q.card = r.card;check(loadOrchestra(q.e, q.card, 0, error), error);
    check(q.s().loopOf(0) && q.s().loopOf(0)->steps == steps && q.s().loopOf(0)->frames == N, "a session keeps its steps");q.card = mine;return;
  }
  // stopped at its end: PLAY within the last bar; the tail rings whole
  r.act(Action::Back);check(r.e.page == Page::OrchestraHall && s.focus < 0 && s.seat[0].playing, "BACK: the hall, the loop in its seat");
  const int64_t bar = N / bars;
  while ((int64_t(got.size()) - zero) % N < N - bar + bar / 4 || (int64_t(got.size()) - zero) % N > N - bar / 4) r.run(256, 0, &got);
  const int64_t stop = ((int64_t(got.size()) - zero) / N + 1) * N;
  r.act(Action::Play);check(!s.seat[0].playing, "PLAY stops it");
  const size_t from = got.size();r.run(stop + ring + 30000 - (int64_t(got.size()) - zero), 0, &got);
  worst = 0;where = 0;for (size_t i = from; i < got.size(); ++i) { const float d = std::fabs(got[i] - model(int64_t(i) - zero, stop));if (d > worst) { worst = d;where = int64_t(i) - zero - stop; } }
  fprintf(stderr, "  stopped at its end: worst %.6f, %lld after it (tail %lld)\n", worst, (long long)where, (long long)s.loopOf(0)->tail);
  check(worst < limit, "it plays to its end, and its tail rings");
  check(!s.running, "and the transport stops");
  // started again: the first pass is clean (no tail before anything rang)
  got.clear();r.act(Action::Play);r.run(N * 2 + ring, 0, &got);
  zero = 0;while (zero < int64_t(got.size()) && std::fabs(got[size_t(zero)]) < .4f * ParliamentAudio::engineGain(PkTracker)) ++zero;
  worst = 0;for (int64_t i = 0; zero + i < int64_t(got.size()); ++i) worst = std::max(worst, std::fabs(got[size_t(zero + i)] - model(i, int64_t(1) << 50)));
  check(worst < 2e-4f && zero < 44100 / 4, "started again: a clean first pass, its tail from the second on: " + std::to_string(worst) + " after " + std::to_string(zero));
}

// ---------------------------------------------------------------- cut inside the loop: closed in 10 ms, no click
static void cut() {
  Stage r;auto &s = r.s();s.tempo = 120;s.clarity = 0;orchestraSync(r.e);r.known.ring = 4000;const int64_t bar = orchestraBarFrames(120);
  r.open(0, PkTracker);r.record(4);r.run(bar * 6);r.settle();r.act(Action::Back);
  while (s.position[0] > .2f || s.position[0] < .05f) r.run(256);
  r.act(Action::Play);std::vector<float> got;r.run(bar, 0, &got);
  const float g = ParliamentAudio::engineGain(PkTracker);size_t last = got.size();while (last && std::fabs(got[last - 1]) < 1e-5f) --last;
  check(last && last < got.size(), "it stops on the bar");
  // (the known sound's own steepest step, its clicks aside, is amp * tone)
  float step = 0;for (size_t i = last - 380; i + 1 < got.size(); ++i) step = std::max(step, std::fabs(got[i + 1] - got[i]));
  fprintf(stderr, "  cut on a bar: steepest step while closing %.5f\n", step);
  check(step < r.known.amp * r.known.tone * g * 1.2f, "it closes without a click");
  r.run(4096);check(!s.running && !s.heard[0], "and is silent");
}

// ---------------------------------------------------------------- what never dies away is no tail; a long tail holds up nobody
static void drones() {
  Stage r;auto &s = r.s();s.tempo = 150;s.clarity = 0;orchestraSync(r.e);r.known.drone = true;const int64_t bar = orchestraBarFrames(150);
  r.open(0, PkTracker);r.record(1);r.run(bar * 2);check(s.recorder == OrLooping, "the loop is there");
  r.settle(44100 * 8);const auto *l = s.loopOf(0);fprintf(stderr, "  a drone's tail: %.2f s\n", double(l->tail) / 44100);
  check(l->tail == 2205, "a drone only passes into its start");
  {   // nothing of it stacks up: the start of every pass is as loud as in the first
    const auto x = wavOf(orchestraLoopPath(r.card, l->id, false)), y = wavOf(orchestraLoopPath(r.card, l->id, true));
    for (int64_t at = 0; at + 1102 <= 44100; at += 1102) { double p = 0, q = 0;for (int64_t i = at * 2; i < (at + 1102) * 2; ++i) { p += double(x[size_t(i)]) * x[size_t(i)];q += double(y[size_t(i)]) * y[size_t(i)]; } check(p < q * 1.1 + 1e5, "a drone's start is no louder from the second pass on, at " + std::to_string(at)); }
  }
  r.run(44100 * 2);   // (the appliance itself fades)
  std::vector<float> a;r.run(l->frames * 2, 0, &a);float worst = 0;for (int64_t i = 0; i < l->frames; ++i) worst = std::max(worst, std::fabs(a[size_t(i)] - a[size_t(i + l->frames)]));
  check(worst < 2e-3f, "and the appliance, still open, does not drone on beside its loop: " + std::to_string(worst));
  // a bar shorter than it takes to tell a drone from a tail: what was laid over fades, no click, and later passes are the loop's own
  { Stage f;auto &u = f.s();u.tempo = 240;u.clarity = 0;orchestraSync(f.e);f.known.drone = true;f.open(0, PkTracker);f.record(1);std::vector<float> g;f.run(orchestraBarFrames(240) * 12, 0, &g);
    float step = 0;for (size_t i = 1; i < g.size(); ++i) step = std::max(step, std::fabs(g[i] - g[i - 1]));f.settle();check(u.loopOf(0)->tail == 2205, "found in a short loop too");
    fprintf(stderr, "  a drone in one fast bar: steepest step %.3f\n", step);check(step < .62f * ParliamentAudio::engineGain(PkTracker), "no click where it is let go"); }
  // a note struck by hand while the release rings: the release ends before it, nothing of the note is kept
  { Stage f;auto &u = f.s();u.tempo = 120;u.clarity = 0;orchestraSync(f.e);f.known.ring = 60000;f.known.strike = 9000;f.open(0, PkTracker);f.record(1);f.run(orchestraBarFrames(120) * 3);f.settle();
    const auto *h = u.loopOf(0);fprintf(stderr, "  struck 9000 frames into the release: %lld kept\n", (long long)h->tail);check(h->tail <= 9000 && h->tail > 8600, "a note struck by hand is never recorded over the loop"); }
  // a tail of eighteen seconds: the next seat records meanwhile
  Stage q;auto &t = q.s();t.tempo = 150;t.clarity = 0;orchestraSync(q.e);q.known.ring = 44100 * 18;q.none.amp = .1f;
  q.open(0, PkTracker);q.record(1);q.run(bar * 2);check(t.recorder == OrLooping && t.tailRinging, "its tail rings");
  q.act(Action::Back);q.open(1, PkVault);q.record(1);q.run(bar * 3);check(t.seat[1].loop && t.tailRinging, "another seat recorded while it rings");
  for (int k = 0; k < 2000 && q.o->busy(); ++k) { q.run(1024);std::this_thread::sleep_for(std::chrono::milliseconds(1)); }
  const double tail = double(t.loopOf(0)->tail) / 44100;fprintf(stderr, "  a long tail: %.2f s\n", tail);
  check(tail > 17 && t.loopOf(0)->onCard && t.loopOf(1)->onCard, "and it is kept whole");
}

// ---------------------------------------------------------------- many seats at once
static void many() {
  Stage r;auto &s = r.s();s.tempo = 120;s.clarity = 0;orchestraSync(r.e);r.known.ring = 20000;
  r.open(0, PkTracker);r.record(2);r.run(orchestraBarFrames(120) * 4);r.settle();r.act(Action::Back);
  const uint64_t id = s.seat[0].loop;const int64_t N = s.loopOf(0)->frames;
  while (s.seats() < OrchestraSeatsMax) s.seat.push_back(OrchestraSeat{});
  for (auto &q : s.seat) { q.loop = id;q.playing = false; }
  s.revision++;r.run(orchestraBarFrames(120) * 3);check(!s.running, "every seat stopped");
  r.shifted(Action::Play);check(s.anyPlaying(), "SHIFT + PLAY: all of them");
  std::vector<float> a, b;
  r.run(N * 3, 0, &a);
  int64_t zero = 0;while (std::fabs(a[size_t(zero)]) < .4f * ParliamentAudio::engineGain(PkTracker)) ++zero;
  const float g = ParliamentAudio::engineGain(PkTracker);const int count = (OrchestraSeatsMax + OrchestraLanes - 1) / OrchestraLanes;   // (seats 1, 13, 25 ... in the first lane)
  float worst = 0;for (int64_t i = 0; zero + i < int64_t(a.size()); ++i) { float v = Known::played(i % N, r.known.tone, r.known.amp);for (int64_t p = 1; p * N <= i; ++p) v += r.known.rings(i - p * N);worst = std::max(worst, std::fabs(a[size_t(zero + i)] - v * g * count)); }
  fprintf(stderr, "  64 seats: worst %.6f of %d together, dropouts %u\n", worst, count, s.dropouts);
  check(worst < 2e-3f && !s.dropouts, "sixty-four loops start together and stay together");
  // what a block costs, and what the card is asked for, in real time
  using Clock = std::chrono::steady_clock;double spent = 0, most = 0;std::vector<float> out(512);const auto begin = Clock::now();int blocks = 0;
  for (; blocks < 44100 * 6 / 256; ++blocks) {
    if (blocks % 4 == 0) r.turn();
    const auto t = Clock::now();r.o->render(out.data(), 256);const double d = std::chrono::duration<double>(Clock::now() - t).count();spent += d;most = std::max(most, d);
    for (float v : out) check(std::isfinite(v) && std::fabs(v) <= .99f, "the master stays below full scale");
    std::this_thread::sleep_until(begin + std::chrono::duration<double>((blocks + 1) * 256 / 44100.));
  }
  r.turn();fprintf(stderr, "  64 seats in real time: %.1f%% of a block, worst %.0f%%, dropouts %u\n", 100 * spent / blocks / (256 / 44100.), 100 * most / (256 / 44100.), s.dropouts);
  check(!s.dropouts, "no stream runs dry in real time");
}

// ---------------------------------------------------------------- SPEAKERS with LIFEBLOOD on: a seat stays on its OUT
// Loud, all on one OUT: how often its channels are at their ceiling, against the mix.
static bool meets(const std::string &what, const std::vector<float> &mix, const std::vector<float> &sum, int mode) {   // (off: only told, LIFEBLOOD has no part in it)
  auto top = [](const std::vector<float> &v) { double p = 0, q = 0;size_t n = 0;for (float x : v) { p = std::max(p, double(std::fabs(x)));q += double(x) * x;n += std::fabs(x) > .885f; }return std::array<double, 3>{p, double(n), std::sqrt(q / double(v.size()))}; };
  const auto a = top(mix), b = top(sum);const double d = 20 * std::log10(b[2] / a[2]);
  printf("%s, loud, one OUT: mix peak %.3f, %.0f at the ceiling; its channels %.3f, %.0f; %+.2f dB\n", what.c_str(), a[0], a[1], b[0], b[1], d);
  return b[0] < .9 && (!mode || (b[1] < a[1] * 1.3 + 100 && std::fabs(d) < .5));
}
static void lanes() {
  SpeakerRoute route;route.present = 0xffff;speakerPublish(route);
  Stage r;auto &s = r.s();s.tempo = 120;s.clarity = 0;orchestraSync(r.e);r.known.ring = 20000;
  r.open(0, PkTracker);r.record(1);r.run(orchestraBarFrames(120) * 3);r.settle();r.act(Action::Back);
  const uint64_t id = s.seat[0].loop;const int seats = 28;while (s.seats() < seats) s.seat.push_back(OrchestraSeat{});
  for (int k = 0; k < seats; ++k) { auto &q = s.seat[size_t(k)];q.loop = id;q.playing = true;q.delay = q.reverb = .5f;q.out = uint8_t((k + k / OrchestraLanes) % 8); }   // (seats 1, 13 and 25 share an input and play on different OUTs)
  DeviceSettings d;uint32_t seed = 7;LifebloodNetwork n;do n = growLifeblood({CharacterAny, 5, PathAny, OrchestraLanes, 0xffff}, seed, d);while (n.count() < 3);
  for (auto &row : n.link) row.fill(0);
  for (int t = 0; t < OrchestraLanes; ++t) n.link[size_t(LifebloodTrackBase + t)][LifebloodOut] = 80;
  int k = 0;for (int v = 2; v < LifebloodTrackBase; ++v) if (n.live(v)) { auto &row = n.link[size_t(LifebloodTrackBase + k++ * 3)];row.fill(0);row[size_t(v)] = 90;n.link[size_t(v)][LifebloodOut] = 90; }
  lifebloodInputLanes(n, seed);n.generation = 1;check(lifebloodValid(n), "a network");
  std::vector<float> o(512), ch(256 * SpeakerChannels);std::array<double, SpeakerChannels> peak{};
  auto play = [&](int blocks, bool keep) { for (int b = 0; b < blocks; ++b) { if (b % 4 == 0) r.turn();r.fed();const bool many = r.o->render(o.data(), 256, ch.data());if (keep) check(many, "spread");if (keep) for (int i = 0; i < 256 * SpeakerChannels; ++i) peak[size_t(i % SpeakerChannels)] = std::max(peak[size_t(i % SpeakerChannels)], double(std::fabs(ch[size_t(i)]))); } };
  for (int mode = 0; mode < 3; ++mode) {
    AudioStats st;FxAudio fx(st);if (mode) { fx.setSource(r.o.get());fx.submit(n, 120, 100, mode == 2, d, {});fx.activate(true);r.o->setLifeblood(&fx); }
    for (int only : {0, 1, 3, 11, 12, 24, 27}) {
      for (int q = 0; q < seats; ++q) s.seat[size_t(q)].level = q == only ? .8f : 0.f;
      s.revision++;s.fx.delayFeedback = 0;s.fx.reverbDecay = 0;play(3500, false);peak.fill(0);play(200, true);   // (what the last one left in the effects has died away)
      const int out = s.seat[size_t(only)].out;double own = 0, other = 0;for (int c = 0; c < SpeakerChannels; ++c) (c / 2 == out ? own : other) = std::max(c / 2 == out ? own : other, peak[size_t(c)]);
      fprintf(stderr, "  LIFEBLOOD %s, seat %d on %s: %.4f, elsewhere %.6f\n", mode == 0 ? "off" : mode == 1 ? "on" : "bypassed", only + 1, trackOutName(out).c_str(), own, other);
      check(own > .003 && other < own * 1e-3, "a seat alone: its own channels only");
    }
    // seats sharing an input, all on: bypassed, each still on its own; on, their input's sound is shared between their OUTs
    for (int q = 0; q < seats; ++q) { s.seat[size_t(q)].level = q == 1 || q == 13 ? .2f : 0.f;s.seat[size_t(q)].delay = s.seat[size_t(q)].reverb = 0; }
    s.revision++;play(3500, false);double all = 0, off = 1e30;std::vector<float> mix, sum;
    for (int b = 0; b < 200; ++b) { play(1, false);for (int i = 0; i < 256; ++i) { float l = 0;for (int c = 0; c < SpeakerChannels; c += 2) l += ch[size_t(i * SpeakerChannels + c)];sum.push_back(l);mix.push_back(o[size_t(i * 2)]); } }
    for (float v : mix) all += double(v) * v;for (size_t late = 0; late < 400; ++late) { double e = 0;for (size_t i = 400; i < mix.size(); ++i) { const double q = mix[i] - sum[i - late];e += q * q; }off = std::min(off, e); }
    fprintf(stderr, "  two seats in one input: the channels against the mix %.1e\n", off / all);check(all > 0 && off < all * .02, "the channels add up to the mix");
    // loud, all on one OUT
    std::vector<uint8_t> outs;for (auto &q : s.seat) { outs.push_back(q.out);q.out = 1;q.level = 1; }
    s.revision++;play(400, false);mix.clear();sum.clear();
    for (int b = 0; b < 700; ++b) { play(1, false);for (int i = 0; i < 256; ++i) for (int c = 0; c < 2; ++c) { mix.push_back(o[size_t(i * 2 + c)]);sum.push_back(ch[size_t(i * SpeakerChannels + 2 + c)]); } }
    check(meets(mode == 0 ? "ORCHESTRA off" : mode == 1 ? "ORCHESTRA on" : "ORCHESTRA bypassed", mix, sum, mode), "loud seats meet the limiter no harder");
    r.o->setLifeblood(nullptr);for (size_t q = 0; q < s.seat.size(); ++q) { s.seat[q].out = outs[q];s.seat[q].delay = s.seat[q].reverb = .5f; }
  }
  speakerPublish(SpeakerRoute{});
}

// ---------------------------------------------------------------- snapshots: PLAY, on the bar (A, B, then C)
static void snapshots() {
  Stage r;auto &s = r.s();s.tempo = 150;s.clarity = 0;orchestraSync(r.e);r.known.ring = 8000;const int64_t bar = orchestraBarFrames(150);
  for (int k = 0; k < 3; ++k) {
    r.known.tone = .02f + .01f * k;
    r.open(k, PkTracker);r.record(1 + k);r.run(bar * (3 + k));r.settle();r.act(Action::Back);
  }
  check(s.seat[0].loop && s.seat[1].loop && s.seat[2].loop && s.seat[0].loop != s.seat[1].loop, "three loops");
  check(s.seat[0].playing && s.seat[1].playing, "the others play on while one is recorded");
  while (s.selected != 2) r.act(Action::NextTrack);
  r.act(Action::Play);r.run(bar * 6);check(s.heard[0] == 1 && s.heard[1] == 1 && !s.heard[2], "A and B play, C is stopped (" + std::to_string(s.heard[0]) + std::to_string(s.heard[1]) + std::to_string(s.heard[2]) + ", asked " + std::to_string(s.seat[0].playing) + std::to_string(s.seat[1].playing) + std::to_string(s.seat[2].playing) + ")");
  r.act(Action::Patterns);check(r.e.page == Page::OrchestraSnapshots, "SNAPSHOTS");
  r.act(Action::SavePattern);check(s.stored[0], "stored in 1");
  s.seat[2].playing = true;++s.revision;r.run(bar * 5);check(s.heard[2] == 1, "C plays too");
  r.act(Action::Right);r.act(Action::SavePattern);check(s.stored[1] && s.snapshotSlot == 1, "stored in 2");
  r.act(Action::Left);while (std::fmod(s.beat, 4.) < 1 || std::fmod(s.beat, 4.) > 2) r.run(1024);
  r.act(Action::LoadPattern);check(s.cuedSnapshot == 0, "1 waits for its bar");
  check(s.heard[2] == 1, "nothing stops before it");r.run(bar + 2048);
  check(s.cuedSnapshot < 0 && s.activeSnapshot == 0, "recalled on the bar");r.run(bar * 2);
  check(s.heard[0] == 1 && s.heard[1] == 1 && !s.heard[2] && !s.seat[2].playing, "only A and B play");
  r.act(Action::Right);r.act(Action::LoadPattern);r.run(bar * 2 + 2048);check(s.heard[0] == 1 && s.heard[1] == 1 && s.heard[2] == 1, "2: C is back");
  // the loops that go on are not touched: seat 1 never jumps
  check(!s.dropouts, "nothing ran dry");
  // stopped: a snapshot starts what it holds
  r.act(Action::Back);r.shifted(Action::Play);r.run(bar * 8);check(!s.running && !s.anyPlaying(), "SHIFT + PLAY: all stopped");
  r.act(Action::Patterns);r.act(Action::Left);r.act(Action::LoadPattern);r.run(bar);check(s.running && s.heard[0] == 1 && s.heard[1] == 1 && !s.heard[2], "a snapshot recalled while stopped plays");
  // a snapshot with fewer seats and other loops
  r.act(Action::Back);const auto kept = s.seat;
  s.seat.pop_back();s.seat[0].loop = 0;s.seat[0].playing = false;++s.revision;r.run(bar * 2);check(!s.heard[0], "an emptied seat falls silent");
  r.act(Action::Patterns);r.act(Action::LoadPattern);r.run(bar + 2048);check(s.seat == kept || s.seats() == int(kept.size()), "the seats as they were");r.run(bar);check(s.heard[0] == 1, "and its loop plays again");

  // ---- undo: a loop replaced comes back; PLAY is left alone
  r.act(Action::Back);r.run(bar);
  const uint64_t was = s.seat[1].loop;r.known.tone = .05f;
  r.open(1, PkTracker);r.record(1);r.run(bar * 4);r.settle();r.act(Action::Back);
  check(s.seat[1].loop != was && s.seat[1].loop, "seat 2 recorded again");
  auto undo = [&](Action a) { r.e.action(Action::ShiftDown);r.e.action(Action::Shift2Down);r.e.action(a);r.e.action(Action::Shift2Up);r.e.action(Action::ShiftUp);r.turn(); };
  const uint64_t now = s.seat[1].loop;
  undo(Action::PrevTrack);check(s.seat[1].loop == was, "undo: the loop it replaced");
  undo(Action::NextTrack);check(s.seat[1].loop == now, "redo");
  r.shifted(Action::Enter);check(!s.ask && !s.choosing, "SHIFT + ENTER: nothing");r.shifted(Action::TrackSettings);check(s.ask == 1 && !s.askYes && r.e.page == Page::OrchestraHall, "SHIFT + B asks");
  r.act(Action::Enter);check(!s.ask && s.seat[1].loop, "KEEP");r.shifted(Action::TrackSettings);r.act(Action::Right);r.act(Action::Enter);check(!s.seat[1].loop, "CLEAR");
  undo(Action::PrevTrack);check(s.seat[1].loop == now, "undo: it is back");
  r.run(bar * 3);check(s.seat[1].playing == (s.heard[1] == 1), "and heard as it says");

  // ---- the tempo
  r.act(Action::Session);r.act(Action::Enter);check(r.e.page == Page::OrchestraSettings, "SESSION SETTINGS");
  r.act(Action::Right);check(s.tempo == 151, "the tempo is free, loops or not");r.act(Action::Left);
  r.act(Action::Back);

  // ---- a session, and the loops nobody names
  r.act(Action::Session);std::string error;check(!r.o->busy(), "all written");
  s.seat[1].pan = -.4f;s.seat[1].reverb = .3f;s.clarity = 35;
  check(saveOrchestra(r.e, r.card, 4, error), "saved: " + error);
  check(scanOrchestra(r.card)[4] == 1 && scanOrchestra(r.card)[3] == 0, "its slot is full");
  const std::string stray = orchestraLoopPath(r.card, 0xabcdef0123456789ull, false);std::ofstream(stray) << "x";
  const std::string other = (fs::path(r.card) / "AMALTHEA/ORCHESTRA/LOOPS/my song.wav").string();std::ofstream(other) << "x";
  check(orchestraTidy(r.card, {}) >= 1 && !fs::exists(stray) && fs::exists(other), "loops no session names go; files that are not its own stay");
  Stage q;auto &t = q.s();q.card = r.card;const std::string mine = scratch();
  check(!loadOrchestra(q.e, q.card, 5, error) && error == "EMPTY SESSION SLOT", "an empty slot");
  check(loadOrchestra(q.e, q.card, 4, error), "loaded: " + error);
  check(t.tempo == 150 && t.seats() == s.seats() && t.seat[1].loop == s.seat[1].loop && t.clarity == 35 && std::fabs(t.seat[1].pan + .4f) < .001f && !t.anyPlaying(), "the same, stopped");
  check(t.stored[0] && t.stored[1] && std::as_const(t.snapshots)[0].seat.size() == std::as_const(s.snapshots)[0].seat.size() && std::as_const(t.snapshots)[1].seat[2].playing, "its snapshots");
  check(t.loopOf(0) && t.loopOf(0)->name == s.loopOf(0)->name && t.loopOf(0)->wave == s.loopOf(0)->wave && std::fabs(t.loopOf(0)->gain - s.loopOf(0)->gain) < 1e-4f, "its loops");
  q.shifted(Action::Play);q.run(bar * 2);check(t.heard[0] == 1 && t.heard[2] == 1, "it plays");
  // a session that cannot be read: nothing is tidied
  { std::ofstream(fs::path(r.card) / "AMALTHEA/ORCHESTRA/SESSIONS/slot-05/orchestra.txt") << "x\n"; }
  std::ofstream(stray) << "x";check(orchestraTidy(r.card, {}) == 0 && fs::exists(stray), "a damaged session: no loop is let go");
  q.card = mine;   // (r owns the card)
}

// ---------------------------------------------------------------- the recorder and the seats, by hand
static void hands() {
  Stage r;auto &s = r.s();auto &e = r.e;const int64_t bar = orchestraBarFrames(s.tempo);
  check(e.homeList().size() == HomeAppliances && e.homeList()[13] == 13, "ORCHESTRA: the fourteenth appliance");
  check(parseAppliances("tracker\n!parliament\n!attic\n!plexus\n!universe\n!vault\n!fireflies\n!seance\n") == (1u | 1u << 13) && parseAppliances("tracker\n!parliament\n!attic\n!plexus\n!universe\n!vault\n!orchestra\n!fireflies\n!seance\n") == 1u, "declined: hidden");
  { Editor h;h.splash = false;h.page = Page::Appliances;h.applianceItem = 13;h.action(Action::Enter);check(h.inOrchestra() && h.inParliament() && h.page == Page::OrchestraHall, "ENTER opens it"); }
  check(e.page == Page::OrchestraHall && s.seats() == OrchestraSeatsBlank && !s.anyLoop() && !s.running, "blank and stopped");
  check(e.recordSource() == int(StudioSource::Orchestra), "SHIFT + A records ORCHESTRA");
  // - and +
  r.act(Action::Up);check(s.onBar, "UP: - and +");r.act(Action::Enter);check(s.seats() == 5, "+");r.act(Action::Left);r.act(Action::Enter);r.act(Action::Enter);check(s.seats() == 3, "-");
  for (int k = 0; k < 6; ++k) r.act(Action::Enter);
  check(s.seats() == 1, "one seat stays");r.act(Action::Right);for (int k = 0; k < 90; ++k) r.act(Action::Enter);
  check(s.seats() == OrchestraSeatsMax, "sixty-four");r.act(Action::Down);
  while (s.seats() > 6) s.seat.pop_back();
  s.selected = 0;
  // an appliance: its own controls, PLAY from the bar, BACK
  r.open(0, PkVault);check(e.vaultMode && !s.recording(), "VAULT");
  r.act(Action::Play);check(s.client[PkVault].on, "PLAY plays it");r.run(bar);check(s.running, "the clock runs");
  r.act(Action::Play);check(!s.client[PkVault].on, "PLAY stops it");
  for (int k = 0; k < 6 && e.page != Page::OrchestraHall; ++k) r.act(Action::Back);
  check(e.page == Page::OrchestraHall && s.focus < 0 && !e.vaultMode, "BACK: the hall");check(!s.seat[0].loop, "nothing was recorded");
  r.run(4096);check(!s.running, "nothing plays");
  // the recorder: bars, dropped, put away
  r.open(1, PkTracker);r.func(Action::Play);check(s.panelUp, "raised");const int was = s.bars;
  r.act(Action::Right);check(s.bars == was * 2, "RIGHT doubles");r.act(Action::Left);r.act(Action::Up);check(s.bars == was + 1, "UP: one more");
  r.act(Action::Back);check(!s.panelUp && s.focus == 1, "BACK puts it away, the appliance stays");
  r.record(2);r.run(bar + 9000);check(s.recorder == OrRecording && s.recordAt > .3f, "recording");
  r.act(Action::Play);check(s.recorder == OrOff, "PLAY: dropped");r.run(bar * 2);check(!s.seat[1].loop && !r.o->busy(), "no loop of it");
  // left while it records: it goes on, lands in its seat, and the appliance is let go
  r.record(2);r.run(bar + 3000);r.act(Action::Back);check(e.page == Page::OrchestraHall && s.recording(), "left, recording goes on");
  r.run(bar * 3);check(s.seat[1].loop && s.seat[1].playing && s.recorder == OrOff && s.client[PkTracker].seat < 0, "the loop is in its seat");
  // another seat, another appliance over a running loop; a seat replaced from another kind
  r.settle();r.open(1, PkVault);r.run(1024);check(s.seat[1].playing && s.heard[1] == 1, "opened over a loop: it goes on until the appliance plays");
  r.act(Action::Play);r.run(bar * 2);check(s.heard[1] != 1, "the appliance plays: its seat's loop is silent");
  r.act(Action::Play);r.run(bar + 4096);check(s.heard[1] == 1, "stopped: the loop is back");
  // LIFEBLOOD
  r.act(Action::Master);check(e.inLifeblood() && s.lifeblood && e.lbInputs == OrchestraLanes && s.focus < 0, "Y: LIFEBLOOD over the seats");
  r.act(Action::Play);check(e.lbBypass, "PLAY is BYPASS");r.act(Action::Play);r.act(Action::Back);check(e.page == Page::OrchestraHall, "BACK: the hall");
  r.func(Action::Mixer);check(e.page == Page::OrchestraMixer, "the MIXER");const float lv = s.seat[size_t(s.selected)].level;r.act(Action::Up);check(s.seat[size_t(s.selected)].level > lv, "a fader");r.act(Action::Back);
  r.act(Action::TrackSettings);check(e.page == Page::OrchestraStrip, "B: the strip");r.act(Action::Back);
  // undo: FUNC + F1 / F2, in the hall, its LIFEBLOOD and an appliance open over a seat; the hall never undoes an appliance out of sight
  {
    Stage u;auto &q = u.s();auto &d = u.e;
    u.open(0, PkVault);u.act(Action::RandomizeColumn);u.act(Action::RandomizeColumn);const auto patch = d.vault->patch.v;u.act(Action::RandomizeColumn);const auto last = d.vault->patch.v;check(patch != last, "VAULT drawn");
    while (d.page != Page::OrchestraHall) u.act(Action::Back);
    u.act(Action::NextTrack);u.act(Action::TrackSettings);const float level = q.seat[1].level;u.act(Action::Left);check(q.seat[1].level != level, "a fader moved");
    u.func(Action::PrevTrack);check(q.seat[1].level == level && d.noticeDetail == "UNDO", "FUNC + F1: the fader back");
    u.func(Action::PrevTrack);u.func(Action::PrevTrack);check(d.parliament->vault[0]->patch.v == last, "the hall leaves VAULT alone");
    u.func(Action::NextTrack);check(q.seat[1].level != level && d.noticeDetail == "REDO", "FUNC + F2: the fader again");
    u.act(Action::Back);u.open(0, PkVault);u.func(Action::PrevTrack);if (d.vault->patch.v == last) u.func(Action::PrevTrack);check(d.vault->patch.v == patch, "in VAULT: its own step undone");
    while (d.page != Page::OrchestraHall) u.act(Action::Back);
    u.act(Action::Master);const auto net = lifebloodStateText(lifebloodState(*d.lifeblood));u.act(Action::RandomizeColumn);check(lifebloodStateText(lifebloodState(*d.lifeblood)) != net, "a network grown");
    u.func(Action::PrevTrack);check(lifebloodStateText(lifebloodState(*d.lifeblood)) == net && d.inLifeblood(), "LIFEBLOOD over the seats: undone");
  }
  // tempo, root and scale: free until there is a loop, then locked
  {
    Stage u;auto &q = u.s();
    for (int f = 0; f < 3; ++f) check(orchestraSettingsStep(q, OtTempo, f, 1, false), "free while there is no loop");
    orchestraSync(u.e);u.open(0, PkTracker);u.record(1);u.run(orchestraBarFrames(q.tempo) * 2);u.settle();check(q.seat[0].loop, "a loop");
    const int t = q.tempo, r0 = q.root, sc = q.scale;for (int f = 1; f < 3; ++f) check(!orchestraSettingsStep(q, OtTempo, f, 1, false), "locked with it");check(!orchestraSettingsLocked(q, OtTempo, 0), "TEMPO is not");
    check(q.tempo == t && q.root == r0 && q.scale == sc && u.e.parliament->scale == sc, "nothing moved");
  }
  // + on SESSIONS: blank
  r.act(Action::Session);r.act(Action::Up);check(e.orchestra->sessionNew, "+");r.act(Action::Enter);
  check(e.orchestra->seats() == OrchestraSeatsBlank && !e.orchestra->anyLoop() && !e.orchestra->anyPlaying(), "a blank session");r.run(4096);check(!e.orchestra->running, "silent");
  // HOME leaves (after the question), and it comes back blank
  e.action(Action::Shift2Down);e.action(Action::ShiftDown);check(e.exitStage == Editor::ExitStage::Confirm, "FUNC then SHIFT: EXIT ORCHESTRA?");
  e.action(Action::ShiftUp);e.action(Action::Shift2Up);e.action(Action::Back);
  // no card: the loop stays in memory, and is written when a card comes
  { Stage n;const std::string later = n.card;n.card.clear();n.why = "NO SD CARD";auto &q = n.s();const int64_t b = orchestraBarFrames(q.tempo);
    n.open(0, PkTracker);n.record(1);n.run(b * 3);n.settle();check(q.seat[0].loop && !q.loopOf(0)->onCard && q.heard[0] == 1, "no card: it plays from memory");
    std::string error = "x";check(!saveOrchestra(n.e, n.card, 0, error) && error == "NO SD CARD", "no session without a card");
    n.card = later;n.run(b);for (int k = 0; k < 200 && !q.loopOf(0)->onCard; ++k) { n.run(1024);std::this_thread::sleep_for(std::chrono::milliseconds(2)); }
    check(q.loopOf(0)->onCard && q.heard[0] == 1, "a card: written, still playing");
    // the card pulled: silence, not a crash; put back: it plays again
    n.card.clear();for (int k = 0; k < 40; ++k) { n.turn();std::vector<float> out(512);for (int i = 0; i < 40; ++i) n.o->render(out.data(), 256);std::this_thread::sleep_for(std::chrono::milliseconds(1)); }
    n.card = later;for (int k = 0; k < 60; ++k) { n.turn();std::vector<float> out(512);n.o->render(out.data(), 256);std::this_thread::sleep_for(std::chrono::milliseconds(5)); }
    n.run(b * 2);check(q.heard[0] == 1 && q.position[0] >= 0, "back in time");
    std::vector<float> out;n.run(b, 0, &out);float top = 0;for (float v : out) top = std::max(top, std::fabs(v));check(top > .4f * ParliamentAudio::engineGain(PkTracker), "and heard");
  }
}

// ---------------------------------------------------------------- real appliances
static void appliances(Stage &r) {
  auto &p = *r.e.parliament;auto racks = std::make_shared<std::array<std::shared_ptr<HolosRack>, DrumaticRows>>();auto built = std::make_shared<std::array<uint64_t, DrumaticRows>>();
  auto packs = std::make_shared<ArsonistFeed>();
  auto holos = std::make_shared<std::array<std::shared_ptr<HolosRack>, GranolaTracks>>();r.granola->activate(true);
  r.feed = [&r, &p, racks, built, packs, holos] {
    if (p.arsonist) arsonistFeed(*r.arsonist, *p.arsonist, *packs);
    r.trackerAudio->submit(r.e.previewProject(), r.e.playing);
    if (p.drumatic) {
      auto &d = *p.drumatic;
      for (int k = 0; k < DrumaticRows; ++k) { auto &row = d.row[size_t(k)];if (row.seed && (!(*racks)[size_t(k)] || (*built)[size_t(k)] != row.build)) { (*racks)[size_t(k)] = HolosRack::make(row.hol, d.root, d.scale, uint32_t(row.build + 1));(*built)[size_t(k)] = row.build; } }
      r.drumatic->submit(d, *racks);
      if (r.drumatic->making()) { while (r.drumatic->making()) std::this_thread::sleep_for(std::chrono::microseconds(200));r.drumatic->submit(d, *racks); }   // (BYTEME's sounds are made meanwhile: the test runs faster than they are)
    }
    if (p.granola) {
      auto &g = *p.granola;
      for (int k = 0; k < GranolaTracks; ++k) { auto &t = g.track[size_t(k)];if (t.holos && !(*holos)[size_t(k)]) (*holos)[size_t(k)] = HolosRack::make(t.hol, g.root, g.scale, uint32_t(k + 1)); }
      r.granola->submit(g, {}, {}, *holos, {});
    }
    for (int t = 0; t < VaultRackTracks; ++t) if (auto &a = p.vault[size_t(t)]) { auto &u = r.vault->track(t);u.setTempo(float(p.tempo));u.submit(*a, a->scale >= 0 ? p.scale : -1, p.root, p.scale, p.root);r.vault->mix(t, a->pan, a->delaySend, a->reverbSend);u.transport(a->playing); }
  };
}
static void real(int kind, int draws = 3) {
  Stage r(true);auto &s = r.s();s.tempo = 120;orchestraSync(r.e);
  auto &p = *r.e.parliament;appliances(r);
  r.open(0, kind);r.run(4096);
  if (kind == PkArsonist) {   // (its synthesizer: the samples are on the Brick)
    int row = 0;for (auto &q : p.seat) if (q.kind == kind) row = q.index;
    arsSetEngine(*p.arsonist, row, AeVap, 11);arsDrawSound(*p.arsonist, row, 12);arsDrawPart(*p.arsonist, p.arsonist->riffSelected, row, 13);r.run(4096);
  }
  if (kind == PkVault) { r.act(Action::Enter);r.run(8192); }
  std::vector<float> got;r.record(2);const int64_t bar = orchestraTakeFrames(120, s.takeMeasure, 2) / 2;   // (as many steps as its sequence has)
  r.run(orchestraTakeFrames(120, s.takeMeasure, 2) + 6615 + 2048, 0, &got);
  check(s.seat[0].loop != 0, "a loop of " + std::string(parliamentKindName(kind)));
  r.settle();const auto *l = s.loopOf(0);r.run(44100 * 2);   // (a sound that never dies away is no tail: the appliance itself fades beside its loop, over a second and a half)
  got.clear();r.run(bar * 4, 0, &got);double sum = 0;for (float v : got) sum += double(v) * v;
  fprintf(stderr, "  %s \"%s\": loop rms %.4f, tail %.2f s, sends %.2f %.2f\n", parliamentKindName(kind), l->name.c_str(), std::sqrt(sum / double(got.size())), double(l->tail) / 44100, s.seat[0].delay, s.seat[0].reverb);
  if (std::sqrt(sum / double(got.size())) <= .002 && draws > 1) { real(kind, draws - 1);return; }   // (some recipes are a few faint strokes: another draw)
  check(std::sqrt(sum / double(got.size())) > .002, "it sounds");
  // pass after pass the same (what is folded is all there is)
  float worst = 0;for (size_t i = 0; i < size_t(l->frames) && i + size_t(l->frames) < got.size(); ++i) worst = std::max(worst, std::fabs(got[i] - got[i + size_t(l->frames)]));
  check(worst < 2e-3f, "every pass the same: " + std::to_string(worst));
}

// ---------------------------------------------------------------- how long a sequence is
static void measures() {
  const auto is = [](const OrchestraMeasure &m, int steps, double sixteenths, int whole, const char *what) { check(m.steps == steps && std::fabs(m.sixteenths - sixteenths) < 1e-6 && m.whole == whole, std::string(what) + ": " + std::to_string(m.steps) + " steps, " + std::to_string(m.sixteenths) + ", " + std::to_string(m.whole)); };
  is(orchestraMeasureOf(0, 0), 16, 16, 1, "no sequence");is(orchestraMeasureOf(16, 16), 16, 16, 1, "sixteen");is(orchestraMeasureOf(8, 8), 16, 16, 1, "eight, twice a bar");
  is(orchestraMeasureOf(14, 14), 14, 14, 1, "fourteen");is(orchestraMeasureOf(12, 12), 12, 12, 1, "twelve");is(orchestraMeasureOf(16, 12), 16, 16, 1, "twelve triplets are a bar");
  is(orchestraMeasureOf(28, 14), 14, 28, 1, "fourteen at half pace");is(orchestraMeasureOf(64, 64), 16, 16, 4, "sixty-four are four bars");is(orchestraMeasureOf(56, 56, 14, 14), 14, 14, 4, "four bars of 7/8");
  is(orchestraMeasureOf(3, 3), 12, 12, 1, "three: four rounds of it");is(orchestraMeasureOf(24, 24), 24, 24, 1, "twenty-four");is(orchestraMeasureOf(40, 40), 40, 40, 1, "forty");
  Stage r;auto &s = r.s();r.open(0, PkTracker);auto length = [&](int n) { for (auto &t : r.e.project.tracks) t.length = uint8_t(n); };
  length(64);s.bars = 5;r.func(Action::Play);check(s.bars == 8 && s.measure.steps == 16, "a sequence of four bars is offered whole: " + std::to_string(s.bars));r.act(Action::Down);check(s.bars == 7, "and any number can be chosen");r.act(Action::Back);
  length(14);r.func(Action::Play);check(s.measure.steps == 14 && s.bars == 7, "the bars follow it");for (int k = 0; k < 12; ++k) r.act(Action::Right);
  check(s.bars == orchestraBarsMax(s.tempo, s.measure) && orchestraTakeFrames(s.tempo, s.measure, s.bars) <= int64_t(OrchestraTakeSeconds * 44100), "up to 120 seconds");
}
// Each engine, its sequence of an odd length: what is recorded comes round where its settings say it does, not after a
// bar of sixteen. (Its onsets, against themselves some steps later, round the loop. A take that is like itself nowhere,
// held notes or a slow swell with no strokes to count, says nothing either way: another is drawn.)
static void rounds(const char *what, int kind, const std::function<bool(Stage &, int, uint32_t)> &set, int wantSteps = 0, int takes = 5) {
  double own = 0, sixteen = 0, near = 0;int heard = 0;
  for (uint32_t seed = 1; seed <= uint32_t(takes * 8) && heard < takes; ++seed) {
    pressMomentsFrom(::seed + seed);   // (each take its own draws, however many came before it)
    Stage r(true);auto &s = r.s();s.tempo = 132;orchestraSync(r.e);appliances(r);r.open(0, kind);r.run(4096);
    int i = -1;for (auto &q : r.e.parliament->seat) if (q.kind == kind) i = q.index;
    if (!set(r, i, seed * 7919)) continue;
    r.run(8192);r.func(Action::Play);const auto m = s.measure;
    if (wantSteps) check(m.steps == wantSteps, std::string(what) + ": bars of " + std::to_string(m.steps) + " steps");
    if (std::fabs(m.sixteenths - 16) < 1e-6) { r.act(Action::Back);continue; }
    r.act(Action::Back);r.record(4);const int64_t N = orchestraTakeFrames(132, m, 4);r.run(N + orchestraBarFrames(132) * 2 + 8192);r.settle();
    const auto *l = s.loopOf(0);check(l && l->frames == N && l->steps == m.steps, std::string(what) + ": the loop is its rounds");
    const auto x = wavOf(orchestraLoopPath(r.card, l->id, true));
    const double six = double(orchestraBarFrames(132)) / 16;const int per = 8, cells = int(std::lround(m.sixteenths * 4 * per));std::vector<double> on(size_t(cells), 0.);double was = 0;
    for (int c = 0; c < cells; ++c) { double q = 0;const int64_t a = int64_t(c * six / per), b = int64_t((c + 1) * six / per);for (int64_t f = a * 2; f < b * 2 && f < int64_t(x.size()); ++f) q += double(x[size_t(f)]) * x[size_t(f)];q = std::log10(1 + std::sqrt(q / double(std::max<int64_t>(1, b - a))));on[size_t(c)] = std::max(0., q - was);was = q; }
    double mean = 0;for (double v : on) mean += v;mean /= cells;double all = 0;for (double &v : on) { v -= mean;all += v * v; }
    if (all < 1e-6) continue;
    const auto like = [&](double sixteenths) { const int lag = int(std::lround(sixteenths * per));double q = 0;for (int c = 0; c < cells; ++c) q += on[size_t(c)] * on[size_t((c + lag) % cells)];return q / all; };
    const double mine = like(m.sixteenths), whole = like(16), beside = std::max(like(m.sixteenths - 1), like(m.sixteenths + 1));
    if (getenv("SHOW")) fprintf(stderr, "    %-28s own %.2f, beside %.2f, sixteen %.2f\n", l->name.c_str(), mine, beside, whole);
    if (std::max({mine, whole, beside}) < .3) continue;
    own += mine;sixteen += whole;near += beside;++heard;
  }
  check(heard > 0, std::string(what) + ": heard");
  fprintf(stderr, "  %-12s %d takes: after its own round %.2f, a step beside it %.2f, after sixteen %.2f\n", what, heard, own / heard, near / heard, sixteen / heard);
  check(own > sixteen + .05 * heard && own > near + .05 * heard, std::string(what) + " comes round where its settings say");
}
static void lengths() {
  measures();
  rounds("TRACKER", PkTracker, [](Stage &r, int i, uint32_t) { auto &t = r.e.project.tracks[size_t(i)];t.length = 14;for (auto &c : t.columns) c.length = 0;return true; }, 14);
  static const char *names[] = {"HOLOS", "BDSM", "GLEETCH", "NEURAL", "BYTEME", "MEKANOS", "MORPHINE", "THRIFTY"};
  for (int engine = 0; engine < DrumaticEngines; ++engine) {
    if (engine == DeNeural) continue;   // (its RESET is in bars)
    rounds(names[engine], PkDrumatic, [engine](Stage &r, int i, uint32_t seed) {
      auto &d = *r.e.parliament->drumatic;drumaticSetRowEngine(d, i, engine, seed);auto &q = d.row[size_t(i)];q.feel.complexity = 0;
      if (engine == DeMekanos) { q.mk.v[MpChain] = q.mk.v[MpMutate] = 0; }
      if (engine == DeBdsm) { q.bd.v[BpAltSteps] = 1;q.bd.v[BpSteps] = 3; }
      else if (engine == DeHolos && q.hol.unit[HuSeq].kind != HkPattern) return false;
      else {
        const auto n = [&] { return std::atoi(drumaticSettingValue(q, DsLength, engine).c_str()); };
        for (int k = 0; k < 64 && n() != 14; ++k) drumaticSettingStep(q, DsLength, n() < 14 ? 1 : -1, false, i, seed, engine);
        if (n() != 14) return false;
      }
      ++q.build;++d.revision;return true;
    });
  }
  rounds("VAULT", PkVault, [](Stage &r, int i, uint32_t seed) { r.act(Action::Enter);auto &a = *r.e.parliament->vault[size_t(i)];vaultSeqRoll(a, VaAll, seed);a.seq.on = true;a.seq.length = 14;a.seq.clock = 5;a.seq.rhythmVary = a.seq.pitchVary = 0;++a.revision;return true; }, 14);
  rounds("ARSONIST", PkArsonist, [](Stage &r, int i, uint32_t seed) {
    auto &a = *r.e.parliament->arsonist;const int riff = std::max(0, int(a.song[0].riff));auto &rf = a.riff[size_t(riff)];rf.beats = 7;rf.unit = 2;rf.bars = 1;for (auto &c : rf.chords) { c.start = std::min(c.start, 13.f);c.length = std::min(c.length, 14 - c.start); }
    arsSetEngine(a, i, AeFmDrums, seed);arsDrawSound(a, i, seed + 1);arsDrawPart(a, riff, i, seed + 2);arsMemberAnew(a, riff, i, seed + 3);a.track[size_t(i)].clock = ArsClockOne;++a.revision;return true; }, 14);
  rounds("KNOSSOS", PkGranola, [](Stage &r, int i, uint32_t seed) {
    auto &g = *r.e.parliament->granola;auto &t = g.track[size_t(i)];t = GranolaTrackState{};t.knossos = true;granolaKnossosDraw(t, -1, seed);t.kno.cable.fill(-1);t.kno.v[KnSync] = 1;t.kno.v[KnTempo] = 9.5f / KnossosSteps;t.kno.v[KnChain] = 0;t.kno.v[KnCorrupt1] = t.kno.v[KnCorrupt2] = .5f * 0;t.kno.v[KnLength1] = t.kno.v[KnLength2] = 6;++g.heads[size_t(i)];++g.revision;return true; });
  rounds("ATOMSMASH", PkGranola, [](Stage &r, int i, uint32_t seed) { auto &g = *r.e.parliament->granola;auto &t = g.track[size_t(i)];t = GranolaTrackState{};t.atom = true;granolaAtomDraw(t, -1, seed);t.atm.v[AvBeats] = 0;t.atm.v[AvSteps] = 8;++g.heads[size_t(i)];++g.revision;return true; }, 20);
  rounds("HOLOS LINE", PkGranola, [](Stage &r, int i, uint32_t seed) {
    auto &g = *r.e.parliament->granola;auto &t = g.track[size_t(i)];t = GranolaTrackState{};t.holos = true;granolaHolDraw(t, seed, -1);const auto &q = t.hol.unit[HuSeq];
    if (q.kind != HkEuclid) return false;
    ++g.heads[size_t(i)];++g.revision;return true; }, 0, 18);   // (soft and slow, most of them: many takes)
}

// ---------------------------------------------------------------- the bar line: nothing begins after it
static void barline(int kind) {
  int quiet = 0, rang = 0;uint64_t heard = 0;
  for (int tempo : {77, 101, 133, 210}) for (int bars : {1, 4}) {   // (bars that are no whole number of frames: the appliance's own next downbeat falls just before)
    Stage r(true);auto &s = r.s();r.e.entropy = uint32_t(tempo * 7919 + bars);s.tempo = tempo;orchestraSync(r.e);appliances(r);
    r.open(0, kind);r.run(4096);if (kind == PkVault) { r.act(Action::Enter);r.run(8192); }
    r.record(bars);
    const auto notes = [&] { if (kind == PkDrumatic) return r.drumatic->hits();if (kind == PkVault) { uint64_t n = 0;for (int t = 0; t < VaultRackTracks; ++t) n += r.vault->track(t).notes();return n; }uint64_t n = 0;for (auto &q : r.trackerAudio->stats.triggers) n += q.load();return n; };
    uint64_t atEnd = 0;int64_t left = orchestraTakeFrames(tempo, s.takeMeasure, bars) + 22050;bool began = false, over = false;   // (turn by turn, to see the take end as it does)
    for (; left > 0; left -= 256) { r.sinceTurn = 1024;r.run(256);if (over) continue;if (s.recorder == OrRecording) began = true;else if (began) { over = true;atEnd = notes();heard += atEnd; } }
    if (kind == PkTracker) check(over && notes() == atEnd, "TRACKER at " + std::to_string(tempo) + ": no note is played after the last bar: " + std::to_string(notes() - atEnd));
    r.settle();
    const auto *l = s.loopOf(0);const auto x = wavOf(orchestraLoopPath(r.card, l->id, true));
    // DRUMATIC: its hits themselves (an echo in step with the tempo comes back on the bar line, and sounds like a note)
    if (kind == PkDrumatic) {
      const double last = r.drumatic->lastHit();if (l->tail > 2205) ++rang;
      if (getenv("SHOW")) fprintf(stderr, "  DRUMATIC %s %d bpm %d bars: %llu hits, the last %.0f frames before the bar line\n", l->name.c_str(), tempo, l->bars, (unsigned long long)atEnd, double(l->frames) - last);
      check(over && notes() == atEnd && last < double(l->frames) - 64, "DRUMATIC " + l->name + " at " + std::to_string(tempo) + ": no hit after the last bar: " + std::to_string(notes() - atEnd) + ", the last at " + std::to_string(last - double(l->frames)));continue;
    }
    // VAULT: its notes themselves (a patch may swell while it dies away)
    if (kind == PkVault) {
      int64_t last = 0;for (int t = 0; t < VaultRackTracks; ++t) last = std::max(last, r.vault->track(t).lastNote());if (l->tail > 2205) ++rang;
      if (getenv("SHOW")) fprintf(stderr, "  VAULT %s %d bpm %d bars: %llu notes, the last %lld frames before the bar line\n", l->name.c_str(), tempo, l->bars, (unsigned long long)atEnd, (long long)(l->frames - last));
      check(over && notes() == atEnd && last < l->frames - 64, "VAULT " + l->name + " at " + std::to_string(tempo) + ": no note after the last bar: " + std::to_string(notes() - atEnd) + ", the last at " + std::to_string(last - l->frames));continue;
    }
    auto rms = [&](int64_t at, int64_t n) { double q = 0;int64_t c = 0;for (int64_t i = at * 2; i < (at + n) * 2 && i < int64_t(x.size()); ++i, ++c) q += double(x[size_t(i)]) * x[size_t(i)];return c ? std::sqrt(q / double(c)) / 32768 : 0.; };
    const double end = rms(l->frames - 1000, 800), tail = std::max(rms(l->frames, 441), rms(l->frames + 441, 882)), start = rms(0, 882);
    if (getenv("SHOW")) fprintf(stderr, "  %s %s %d bpm %d bars: end %.4f tail %.4f start %.4f, %.2f s\n", parliamentKindName(kind), l->name.c_str(), tempo, l->bars, end, tail, start, double(l->tail) / 44100);
    if (l->tail > 2205) ++rang;
    // TRACKER's sounds are drawn anew every time, and some pulse or swell while they die away (STATIC GATE opens on the bar line)
    double before = 0;for (int k = 1; k <= 30; ++k) before = std::max(before, rms(l->frames - k * 441, 441));
    if (kind == PkTracker && (before > .02 || tail < before * 1.3 + .01)) { if (end < .02) ++quiet;continue; }   // (its notes are counted, above)
    if (end < .02) { ++quiet;check(tail < end * 2 + .01, std::string(parliamentKindName(kind)) + " " + l->name + " at " + std::to_string(tempo) + ": a note begins after the last bar"); }
    else check(tail < std::max(end, before) * 1.8 + .02, std::string(parliamentKindName(kind)) + " " + l->name + " at " + std::to_string(tempo) + ": louder after the last bar than before it");
  }
  check(heard > 20, "its notes are counted: " + std::to_string(heard));
  if (kind == PkVault) fprintf(stderr, "  VAULT: nothing begins after the last bar (%llu notes, %d rang on)\n", (unsigned long long)heard, rang);
  else if (kind == PkDrumatic) fprintf(stderr, "  DRUMATIC: nothing begins after the last bar (%llu hits, %d rang on)\n", (unsigned long long)heard, rang);
  else fprintf(stderr, "  %s: nothing begins after the last bar (%d of 8 were silent there, %d rang on)\n", parliamentKindName(kind), quiet, rang);
}

// ---------------------------------------------------------------- CLARITY
static void clarity() {
  Editor e;e.openOrchestra();auto &s = *e.orchestra;s.seat.resize(5);
  for (int k = 0; k < 5; ++k) { OrchestraLoop l;l.id = uint64_t(k + 1);l.frames = 88200;l.all = .02f;l.low = k == 4 ? .0001f : .01f / float(k + 1);l.mid = .005f;s.library[l.id] = l;s.seat[size_t(k)].loop = l.id;s.seat[size_t(k)].playing = true; }
  std::array<OrchestraRoom, OrchestraSeatsMax> room{};s.clarity = 100;orchestraClear(s, room);
  check(room[0].low == 0 && room[1].low < 0 && room[1].low >= -2.6f && room[2].low < room[1].low && room[4].low <= -8.9f, "the low end belongs to one loop, the next keeps most of it");
  check(room[1].mid < 0 && room[1].mid >= -4.6f, "the others give a little above it");
  s.seat[1].playing = s.seat[2].playing = s.seat[3].playing = s.seat[4].playing = false;orchestraClear(s, room);check(room[0].low == 0 && room[0].mid == 0, "alone: untouched");
  s.clarity = 0;s.seat[1].playing = true;orchestraClear(s, room);check(room[1].low == 0, "OFF: untouched");
}

// ---------------------------------------------------------------- the screens
// ---------------------------------------------------------------- the playheads, on a loop whose every frame is known
static float level(const std::vector<float> &x, size_t a, size_t b) { double e = 0;for (size_t i = a; i < b; ++i) e += double(x[i]) * x[i];return float(std::sqrt(e / double(std::max<size_t>(1, b - a)))); }
static void heads() {
  constexpr int64_t Bar = 88200;
  auto ram = [](int bars, int speed) {   // (left: a slow sine; right: where it is, a turn round the loop)
    auto r = std::make_unique<OrchestraRam>();r->whole = Bar * bars;r->rate = orchestraRatio(speed);r->stretch = speed != OrchestraSpeedOne;r->frames = orchestraSpeedFrames(r->whole, r->rate);r->pcm.resize(size_t(r->frames * 2));
    for (int64_t i = 0; i < r->frames; ++i) { r->pcm[size_t(i * 2)] = int16_t(12000 * std::sin(2 * 3.14159265358979 * double(i) / double(r->frames) * std::round(400. * double(r->frames) / double(Bar))));r->pcm[size_t(i * 2 + 1)] = int16_t(20000 * std::cos(2 * 3.14159265358979 * double(i) / double(r->frames))); }
    return r;
  };
  std::vector<std::unique_ptr<OrchestraRam>> all;std::array<OrchestraHeads::Other, OrchestraSeatsMax> others{};
  auto scene = [&](const OrchestraRam *r, int bars) { OrchestraHeads::Scene s;s.ram = r;s.bars = bars;s.bar = Bar;s.other = others.data();s.others = 3;return s; };
  auto play = [&](const OrchestraPlay &p, const OrchestraHeads::Scene &s, int64_t from, int64_t n, int block = 256) {
    OrchestraHeads h;std::vector<float> out(size_t(n * 2));
    for (int64_t i = 0; i < n; i += block) h.render(p, s, from + i, int(std::min<int64_t>(block, n - i)), out.data() + i * 2);
    h.reset();return out;
  };
  all.push_back(ram(4, OrchestraSpeedOne));const auto &one = *all.back();const auto s4 = scene(&one, 4);
  auto file = [&](int64_t x) { return float(one.pcm[size_t(x * 2)]) / 32767.f; };
  { OrchestraPlay p;const auto x = play(p, s4, 0, Bar * 5);for (int64_t i = 0; i < Bar * 5; ++i) check(std::fabs(x[size_t(i * 2)] - file(i % (Bar * 4))) < 1e-5f, "FORWARD: the loop, frame for frame"); }
  {   // a loop of three bars of fourteen steps: whatever the playheads do, they jump on its steps
    auto r14 = std::make_unique<OrchestraRam>();const int64_t six = Bar / 16 + (Bar % 16 ? 0 : 0);r14->whole = r14->frames = int64_t(std::llround(double(Bar) * 42 / 16));r14->pcm.resize(size_t(r14->frames * 2));
    auto s14 = scene(r14.get(), 3);s14.steps = 14;s14.measure = r14->frames / 3;(void)six;const double step = double(Bar) / 16;int moved = 0;
    for (uint32_t seed = 1; seed <= 60; ++seed) for (int how = 0; how < 4; ++how) {
      OrchestraPlay p;p.seed = seed;if (how == 0) p.direction = OdRandom;else if (how == 1) p.direction = OdDrunk;else if (how == 2) { p.wander = OwBells;p.w[OwBells][0] = uint8_t(seed % 4); } else { p.glitch = true;p.intensity = 80;p.complexity = 10; }
      OrchestraHeads::Want want[OrchestraHeads::Desired];int64_t until = 0, next = -1;
      for (int64_t at = 0; at < r14->frames * 3; at = until) {
        const int n = OrchestraHeads::plan(p, s14, at, want, until);check(until > at, "it goes on");
        if (n && how < 3 && want[0].pos != next && at) { const double on = std::fabs(double(want[0].pos) / step - std::round(double(want[0].pos) / step)) * step;check(on < 4, "a jump lands on a step: " + std::to_string(on) + " frames off, way " + std::to_string(how));++moved; }
        if (n && how == 3 && at % s14.measure < int64_t(step * 2) - 4) check(std::llabs(want[0].pos - at % r14->frames) < 2, "GLITCH: the downbeat of each of its bars stays clean");
        if (n) next = (want[0].pos + (until - at)) % r14->frames;
      }
    }
    check(moved > 500, "they do jump");
  }
  { OrchestraPlay p;p.direction = OdBackward;const auto x = play(p, s4, 0, Bar * 5);for (int64_t i = 0; i < Bar * 5; ++i) check(std::fabs(x[size_t(i * 2)] - file(Bar * 4 - 1 - i % (Bar * 4))) < 1e-5f, "BACKWARD"); }
  { OrchestraPlay p;p.direction = OdPingPong;const auto x = play(p, s4, 0, Bar * 9);for (int64_t i = 0; i < Bar * 9; ++i) { const int64_t l = i / (Bar * 4), a = i % (Bar * 4);if (a > 300 || !l) check(std::fabs(x[size_t(i * 2)] - file(l & 1 ? Bar * 4 - 1 - a : a)) < 1e-5f, "PING-PONG"); } }
  // every mode, at every SPEED: nothing clicks, nothing is louder than it should be, the block's size changes nothing, every loop is let go
  for (int speed = 0; speed < OrchestraSpeeds; ++speed) if (speed != OrchestraSpeedOne) all.push_back(ram(2, speed));
  auto two = ram(2, OrchestraSpeedOne);others[1] = {two.get(), 12345};others[2] = {&one, 777};
  uint32_t seed = 5;int tried = 0;
  for (int round = 0; round < 400; ++round) {
    const OrchestraRam &r = *all[size_t(round) % all.size()];const int bars = &r == &one ? 4 : 2;
    OrchestraPlay p;while (!(orchestraRatio(p.speed) == r.rate)) p.speed = uint8_t((p.speed + 1) % OrchestraSpeeds);
    orchestraPlayDraw(p, OpPlay, seed++);if (round % 4 == 0) p.direction = OdForward;
    if (round & 1) orchestraPlayDraw(p, OpWander, seed++);
    if (round & 2) orchestraPlayDraw(p, OpCopies, seed++);
    if (round % 3 == 0) { orchestraPlayDraw(p, OpGlitch, seed++);if (round % 9 == 0) p.intensity = p.complexity = 100; }
    const auto s = scene(&r, bars);const int64_t from = Bar * (round % 7);
    const auto a = play(p, s, from, Bar, 256), b = play(p, s, from, Bar, 97);
    float jump = 0, top = 0;for (size_t i = 0; i < a.size(); ++i) { check(std::isfinite(a[i]), "finite");top = std::max(top, std::fabs(a[i]));if (i > 1) jump = std::max(jump, std::fabs(a[i] - a[i - 2])); }
    const std::string what = orchestraPlayValue(p, OpPlay, 0) + " " + orchestraPlayValue(p, OpPlay, 1) + " " + orchestraPlayValue(p, OpWander, 0) + " " + orchestraPlayValue(p, OpCopies, 0) + " " + orchestraPlayValue(p, OpGlitch, 0);
    if (jump >= .05f) for (size_t i = 2; i < a.size(); ++i) if (std::fabs(a[i] - a[i - 2]) >= .05f) {
      const int64_t t = from + int64_t(i / 2);fprintf(stderr, "  at %lld side %d: %f to %f\n", (long long)t, int(i & 1), double(a[i - 2]), double(a[i]));OrchestraHeads::Want w[OrchestraHeads::Desired];int64_t u;
      for (int64_t x : {t - 1, t}) { const int n = OrchestraHeads::plan(p, s, x, w, u);for (int k = 0; k < n; ++k) fprintf(stderr, "   %lld: pos %lld dir %d gain %f pan %f of %lld until %lld\n", (long long)x, (long long)w[k].pos, w[k].dir, double(w[k].gain), double(w[k].pan), (long long)r.frames, (long long)u); }
      break;
    }
    check(jump < .05f, "no click: " + what + " " + std::to_string(jump));check(top < 1.9f, "not louder: " + what + " " + std::to_string(top));
    if (p.copies != OcRelay) for (size_t i = 0; i < a.size(); ++i) check(std::fabs(a[i] - b[i]) < 2e-4f, "the same in any blocks: " + what);
    OrchestraHeads::Want w[OrchestraHeads::Desired];int64_t until = 0;
    for (int64_t t = from; t < from + Bar; t = until) { const int n = OrchestraHeads::plan(p, s, t, w, until);check(until > t && n <= OrchestraHeads::Desired, "a plan holds for a while: " + what);for (int k = 0; k < n; ++k) check(w[k].pos >= 0 && w[k].pos < w[k].ram->frames, "within the loop: " + what); }
    check(!r.users.load() && !two->users.load() && !one.users.load(), "every loop let go");++tried;
  }
  // GLITCH: INTENSITY is how much of the bars it takes; the downbeat stays the loop's; none at 0
  auto disturbed = [&](int in, int cx, bool downbeat) {
    OrchestraPlay p;p.glitch = true;p.intensity = uint8_t(in);p.complexity = uint8_t(cx);p.seed = 77;OrchestraHeads::Want w[OrchestraHeads::Desired];int64_t until = 0;int off = 0, of = 0;
    for (int64_t t = 0; t < Bar * 64; t += 441) { if (downbeat && t % Bar >= Bar / 8 - 1) continue;const int n = OrchestraHeads::plan(p, s4, t, w, until);++of;off += n != 1 || w[0].pos != t % (Bar * 4); }
    return float(off) / float(of);
  };
  const float d0 = disturbed(0, 50, false), d25 = disturbed(25, 50, false), d60 = disturbed(60, 50, false), d100 = disturbed(100, 100, false);
  fprintf(stderr, "  glitch: %.2f %.2f %.2f %.2f, downbeat at 80: %.2f\n", double(d0), double(d25), double(d60), double(d100), double(disturbed(80, 80, true)));
  check(d0 == 0 && d25 > .005f && d25 < .3f && d60 > d25 && d100 > d60 && d100 > .5f, "INTENSITY");check(disturbed(80, 80, true) == 0, "the downbeat stays");
  // SLIP and OUTBURST come back to one playhead; BELLS comes home
  { OrchestraPlay p;p.copies = OcSlip;p.c[OcSlip] = {{2, 0, 80, 0}};OrchestraHeads::Want w[OrchestraHeads::Desired];int64_t until = 0;int ones = 0, twos = 0;for (int b = 0; b < 17; ++b) (OrchestraHeads::plan(p, s4, b * Bar + 5, w, until) == 1 ? ones : twos)++;check(ones == 2 && twos == 15, "SLIP: together again after a whole turn"); }
  { OrchestraPlay p;p.copies = OcOutburst;p.c[OcOutburst] = {{4, 50, 100, 2}};OrchestraHeads::Want w[OrchestraHeads::Desired];int64_t until = 0;check(OrchestraHeads::plan(p, s4, Bar - 10, w, until) == 8 && OrchestraHeads::plan(p, s4, Bar * 3 / 2, w, until) > 1, "OUTBURST: eight");p.c[OcOutburst][3] = 0;check(OrchestraHeads::plan(p, s4, Bar, w, until) == 1, "and one on the downbeat"); }
  { OrchestraPlay p;p.wander = OwBells;p.w[OwBells] = {{1, 2, 0}};OrchestraHeads::Want w[OrchestraHeads::Desired];int64_t until = 0;auto home = [&](int lap) { bool h = true;for (int k = 0; k < 8; ++k) { const int64_t t = lap * Bar * 4 + k * Bar / 2 + 3;OrchestraHeads::plan(p, s4, t, w, until);h &= w[0].pos == t % (Bar * 4);} return h; };check(home(0) && !home(3) && !home(8) && home(16), "BELLS: rung out and home again"); }
  fprintf(stderr, "  %d ways tried\n", tried);
  // a tape's SPEED: the pitch goes with it, nothing folds back, the join is smooth
  std::vector<int16_t> sine(44100 * 2);for (int i = 0; i < 44100; ++i) sine[size_t(i * 2)] = sine[size_t(i * 2 + 1)] = int16_t(20000 * std::sin(2 * 3.14159265358979 * 1000 * i / 44100.));
  std::vector<float> y;orchestraResample(sine, {1, 2}, y);check(y.size() == 88200 * 2, "half as fast: twice as long");
  float worst = 0;for (int i = 0; i < 88200; ++i) worst = std::max(worst, std::fabs(y[size_t(i * 2)] - float(20000. / 32767 * std::sin(2 * 3.14159265358979 * 500 * i / 44100.))));check(worst < 2e-4f, "an octave down, exactly: " + std::to_string(worst));
  for (int i = 0; i < 44100; ++i) sine[size_t(i * 2)] = int16_t(20000 * std::sin(2 * 3.14159265358979 * 15000 * i / 44100.));
  orchestraResample(sine, {2, 1}, y);std::vector<float> left;for (size_t i = 0; i < y.size(); i += 2) left.push_back(y[i]);check(level(left, 0, left.size()) < 2e-4f, "twice as fast: what would fold back is gone");
}

// ---------------------------------------------------------------- a seat's strip, heard
static void played() {
  Stage r;auto &s = r.s();auto &e = r.e;s.tempo = 150;const int64_t bar = orchestraBarFrames(150);
  r.known.ring = 4000;r.open(0, PkTracker);r.record(1);r.run(bar * 3);r.act(Action::Back);r.settle();
  auto made = [&] { for (int k = 0; k < 20000 && s.making[0] >= 0; ++k) { r.turn();std::this_thread::sleep_for(std::chrono::milliseconds(1)); } check(s.making[0] < 0 && !s.refused[0], "the loop is made at its SPEED");r.run(2048); };
  auto line = [&] { while (r.frames % 256 || std::fabs(s.beat / 4 - std::round(s.beat / 4)) > .02) r.run(256); };
  s.selected = 0;check(s.seat[0].playing, "it plays");r.act(Action::TrackSettings);check(e.page == Page::OrchestraStrip && s.stripTab == OpMix, "B: the strip");
  auto &q = s.seat[0];
  // SHIFT + F1 / F2: the tabs; X: a draw; undo takes it back
  r.shifted(Action::NextTrack);check(s.stripTab == OpPlay, "SHIFT + F2: PLAY");r.act(Action::Right);check(q.play.direction == OdBackward && q.play.seed > 1, "RIGHT: BACKWARD");
  r.func(Action::PrevTrack);check(s.seat[0].play.direction == OdForward, "FUNC + F1: undone");r.func(Action::NextTrack);check(s.seat[0].play.direction == OdBackward, "FUNC + F2");
  made();std::vector<float> a;r.run(bar * 2, 0, &a);check(level(a, 0, a.size()) > .01f && s.heads[0][0].loud > 0, "BACKWARD is heard, its playhead seen");
  r.shifted(Action::NextTrack);r.act(Action::RandomizeColumn);check(s.stripTab == OpWander && s.seat[0].play.wander && s.seat[0].play.direction == OdBackward, "X: WANDER drawn, nothing else");
  r.shifted(Action::NextTrack);r.act(Action::RandomizeColumn);check(s.seat[0].play.copies, "COPIES");r.shifted(Action::NextTrack);r.act(Action::Right);check(s.seat[0].play.glitch, "GLITCH");
  a.clear();r.run(bar * 8, 0, &a);check(level(a, 0, a.size()) > .01f, "all of it is heard");
  // X held in the HALL: all of it, and nothing of the strip; undone in one step
  {
    r.act(Action::Cancel);check(e.page == Page::OrchestraHall, "the hall");bool speeds = false, w = false, c = false, g = false;
    const auto first = s.seat[0];r.act(Action::RandomizeColumn);check(!(s.seat[0].play == first.play), "X held: drawn");const auto then = s.seat[0].play;
    r.func(Action::PrevTrack);check(s.seat[0].play == first.play, "undone");r.func(Action::NextTrack);check(s.seat[0].play == then, "redone");s.seat[0].play.fadeOut = 3;s.seat[0].level = .6f;s.seat[0].delay = .2f;
    for (int k = 0; k < 60; ++k) {
      const auto was = s.seat[0].play;e.action(Action::RandomizeColumn);const auto &p = s.seat[0].play;check(!p.plain() && !(p == was) && p.fadeOut == 3 && p.stretch == was.stretch && s.seat[0].level == .6f && s.seat[0].delay == .2f && s.seat[0].playing, "never straight, never the same, the rest as it was");
      check(int(p.wander != 0) + int(p.copies != 0) + int(p.glitch) <= 2, "one or two ideas");speeds |= p.speed != OrchestraSpeedOne;w |= p.wander != 0;c |= p.copies != 0;g |= p.glitch;
    }
    check(speeds && w && c && g, "every kind comes");s.selected = 1;const auto none = s.seat[1];r.act(Action::RandomizeColumn);check(s.seat[1] == none, "an empty seat: nothing");s.selected = 0;s.seat[0].play = then;s.seat[0].play.speed = OrchestraSpeedOne;r.turn();made();
  }
  // snapshots hold it all
  const auto kept = s.seat[0].play;orchestraStoreSnapshot(e, 3);s.seat[0].play = OrchestraPlay{};r.run(4096);check(s.heads[0][0].loud == 0, "straight again");
  orchestraRecallSnapshot(e, 3);check(s.seat[0].play == kept, "a snapshot is the whole seat");
  // and sessions; one from before plays straight
  std::string why;check(saveOrchestra(e, r.card, 2, why), "saved: " + why);s.seat[0].play = OrchestraPlay{};check(loadOrchestra(e, r.card, 2, why) && s.seat[0].play == kept, "loaded: " + why);
  {
    const auto path = fs::path(orchestraFolder(r.card)) / "SESSIONS" / "slot-03" / "orchestra.txt";std::ifstream in(path);std::string text, l;while (std::getline(in, l)) text += (l.find(" play ") != std::string::npos ? l.substr(0, l.find(" play ")) : l) + "\n";
    in.close();std::ofstream(path) << text;check(loadOrchestra(e, r.card, 2, why) && s.seat[0].play == OrchestraPlay{} && s.seat[0].loop, "an older session: straight");
  }
  // SPEED: half, stretched, kept on the card; and as a tape
  s.seat[0].play.speed = 4;s.seat[0].playing = true;e.page = Page::OrchestraStrip;r.turn();check(s.making[0] >= 0, "it is being made");r.run(bar);made();
  const auto path = orchestraSpeedPath(r.card, s.seat[0].loop, orchestraRatio(4));check(fs::exists(path), "stretched: kept on the card");
  a.clear();r.run(bar * 2, 0, &a);const float at = s.position[0];r.run(bar / 2);float moved = s.position[0] - at;moved -= std::floor(moved);check(std::fabs(moved - .25f) < .05f, "half as fast: a quarter of the loop in half a bar " + std::to_string(moved));
  s.seat[0].play.stretch = false;r.turn();r.run(1024);made();r.run(bar);check(s.heads[0][0].loud > 0, "as a tape");
  check(orchestraTidy(r.card, {}) == 0, "a session names it: nothing is let go");fs::remove_all(fs::path(orchestraFolder(r.card)) / "SESSIONS");check(orchestraTidy(r.card, {}) == 3 && !fs::exists(path), "let go with its loop, at every SPEED");
}
// SPEED with STRETCH: heard at once (the draft), at the right length and pitch; then the real one takes over in the same place
static void stretched() {
  constexpr int64_t N = 88200;std::vector<int16_t> in(size_t(N * 2));
  for (int64_t i = 0; i < N; ++i) { const double t = double(i % 22050) / 44100;const double v = 14000 * std::sin(2 * 3.14159265358979 * 440 * double(i) / 44100) * (.25 + .75 * std::exp(-t * 14));in[size_t(i * 2)] = in[size_t(i * 2 + 1)] = int16_t(v); }   // (four beats of an A)
  for (int speed = 0; speed < OrchestraSpeeds; ++speed) {
    if (speed == OrchestraSpeedOne) continue;
    const int64_t M = orchestraSpeedFrames(N, orchestraRatio(speed));std::vector<int16_t> y;const auto t0 = std::chrono::steady_clock::now();orchestraDraft(in, M, y);
    const double took = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();check(int64_t(y.size()) == M * 2, "the draft is as long as it should be");
    const auto power = [&](int64_t a, int64_t n) { double e = 0;for (int64_t i = a; i < a + n; ++i) { const double v = y[size_t((i % M) * 2)];e += v * v; } return std::sqrt(e / double(n)); };
    for (int b = 0; b < 4; ++b) check(power(b * M / 4 + M / 50, M / 40) > 1.6 * power(b * M / 4 + M / 4 - M / 20, M / 40), "its beats are where they belong");
    int ups = 0;float worst = 0;for (int64_t i = 0; i < M; ++i) { const int a = y[size_t(i * 2)], b = y[size_t(((i + 1) % M) * 2)];ups += a <= 0 && b > 0;worst = std::max(worst, float(std::abs(b - a))); }
    const double hz = double(ups) * 44100 / double(M);check(std::fabs(hz - 440) < 9, "at its pitch: " + std::to_string(hz));check(worst < 1400, "without a click, the join too: " + std::to_string(worst));check(took < .5, "made in a moment");
  }
  // a seat, in real time: 1/4 is heard long before it is refined
  Stage r;auto &s = r.s();s.tempo = 120;const int64_t bar = orchestraBarFrames(120);
  r.known.ring = 0;r.open(0, PkTracker);r.record(4);r.run(bar * 6);r.act(Action::Back);r.settle();
  const auto pace = [&] { r.run(2048);const float a = s.position[0];r.run(bar);float m = s.position[0] - a;m -= std::floor(m);return m; };
  check(std::fabs(pace() - .25f) < .02f, "at its own speed: a quarter of the loop a bar");
  for (int speed : {4, 2, 0, 10}) {
    s.seat[0].play = OrchestraPlay{};r.turn();r.run(4096);s.seat[0].play.speed = uint8_t(speed);const auto q = orchestraRatio(speed);const float should = .25f * float(q.num) / float(q.den);
    int turns = 0;while (!s.drafted[0] && s.making[0] != -1 && turns < 1500) { ++turns;r.turn();std::this_thread::sleep_for(std::chrono::milliseconds(2)); }
    if (turns == 0) { r.turn();while (!s.drafted[0] && s.making[0] >= 0 && turns++ < 1500) { r.turn();std::this_thread::sleep_for(std::chrono::milliseconds(2)); } }
    const bool early = s.drafted[0];float a = pace();check(std::fabs(a - should) < .02f, "heard at that SPEED at once: " + std::to_string(a));
    for (int k = 0; k < 20000 && s.making[0] >= 0; ++k) { r.turn();std::this_thread::sleep_for(std::chrono::milliseconds(1)); }
    r.turn();check(s.making[0] < 0 && !s.drafted[0] && !s.refused[0], "then refined");a = pace();check(std::fabs(a - should) < .02f, "at the same SPEED");
    fprintf(stderr, "  %d/%d: draft %s, then refined\n", q.num, q.den, early ? "first" : "not needed");
    // OFF, and ON again: it is stretched again, at once
    s.seat[0].play.stretch = false;r.turn();r.run(4096);for (int k = 0; k < 5000 && s.making[0] >= 0; ++k) { r.turn();std::this_thread::sleep_for(std::chrono::milliseconds(1)); } check(std::fabs(pace() - should) < .02f, "as a tape");
    s.seat[0].play.stretch = true;r.turn();r.run(4096);check(s.making[0] < 0 && std::fabs(pace() - should) < .02f, "and stretched again");
  }
}
// A tempo free to move: loops go on as they are; FIT brings one to it, on its beat; the only loop cleared, all is free again
static void tempos() {
  Stage r;auto &s = r.s();auto &e = r.e;s.tempo = 120;orchestraSync(e);const int64_t was = orchestraBarFrames(120);r.known.ring = 0;
  const auto step = [&](int f, int d) { return orchestraSettingsStep(s, OtTempo, f, d, false); };
  r.open(0, PkTracker);r.record(2);r.run(was);check(s.recording() && !step(0, 1) && s.tempo == 120, "while a take is recorded its tempo stays");r.run(was * 3);r.act(Action::Back);r.settle();
  check(s.loopOf(0) && s.loopOf(0)->tempo == 120, "a loop at 120");check(!step(1, 1), "ROOT stays");
  std::vector<float> before, after;while (s.position[0] > .02f) r.run(256);
  const auto set = [&](int to) { while (s.tempo != to) { check(step(0, to > s.tempo ? 1 : -1), "TEMPO moves");orchestraSync(e); } ++s.revision;r.turn(); };
  const auto made = [&] { for (int k = 0; k < 20000 && s.making[0] >= 0; ++k) { r.turn();std::this_thread::sleep_for(std::chrono::milliseconds(1)); } r.turn();check(!s.refused[0] && s.making[0] < 0, "it is made"); };
  const auto pace = [&](int64_t n) { r.run(1024);const float a = s.position[0];r.run(n);float m = s.position[0] - a;m -= std::floor(m);return m; };
  // how far the loop is from the session's own beat, in bars (0: on it)
  const auto off = [&] { r.run(1024);double x = double(s.position[0]) * 2 - s.beat / 4;return std::fabs(x - std::round(x)); };
  check(off() < .02, "it began on the bar: " + std::to_string(off()));
  r.run(was * 2 - (was * 2) % 256, 0, &before);set(104);r.run(was);const int64_t bar = orchestraBarFrames(104);
  check(std::fabs(pace(was / 2) - .25f) < .01f, "at another tempo it goes on as it was");
  s.seat[0].play.fit = true;++s.revision;r.turn();check(orchestraFits(s, 0), "FIT");made();r.run(bar);
  check(std::fabs(pace(bar / 2) - .25f) < .01f, "FIT: two bars of the session's");for (int k = 0; k < 6; ++k) { r.run(bar / 3);check(off() < .02, "and on its beat: " + std::to_string(off())); }
  int worst = 0;for (int to : {150, 97, 121, 290, 40, 120, 88}) {   // (120: its own tempo again, but not where it would have been)
    set(to);made();const int64_t b = orchestraBarFrames(to);r.run(b * 2 + 5000);const double x = off();worst = std::max(worst, int(x * 10000));check(x < .02, "on the beat at " + std::to_string(to) + ": " + std::to_string(x));check(std::fabs(pace(b / 2) - .25f) < .01f, "at its pace at " + std::to_string(to));
  }
  { const int64_t b = orchestraBarFrames(88);const double x = off();r.run(b * 150);check(std::fabs(off() - x) < .004, "and it never drifts"); }
  fprintf(stderr, "  FIT: at worst %.4f of a bar from the beat\n", worst / 10000.);
  // pitch kept, or as a tape
  std::vector<float> kept, tape;const auto hz = [](const std::vector<float> &x) { int ups = 0;for (size_t i = 2; i < x.size(); i += 2) ups += x[i - 2] <= 0 && x[i] > 0;return double(ups) * 44100 / double(x.size() / 2); };
  r.run(was * 2, 0, &kept);s.seat[0].play.stretch = false;++s.revision;r.turn();r.run(1024);made();r.run(4096);r.run(was * 2, 0, &tape);
  const double a = hz(before), k = hz(kept), t = hz(tape);fprintf(stderr, "  %.1f Hz: %.1f fitted, %.1f as a tape\n", a, k, t);check(std::fabs(k / a - 1) < .02, "its pitch is kept");check(std::fabs(t / a - 88. / 120) < .02, "STRETCH off: as a tape");
  for (int to : {40, 290}) for (int speed : {0, OrchestraSpeeds - 1}) for (int tape_ = 0; tape_ < 2; ++tape_) {   // (as far as both go together)
    s.seat[0].play.speed = uint8_t(speed);s.seat[0].play.stretch = !tape_;set(to);for (int n = 0; n < 60000 && s.making[0] >= 0; ++n) { r.turn();std::this_thread::sleep_for(std::chrono::milliseconds(1)); }
    r.turn();check(s.making[0] < 0 && !s.refused[0], "made at " + std::to_string(to));const auto q = orchestraRatio(speed);std::vector<float> y;r.run(4096);r.run(orchestraBarFrames(to), 0, &y);double top = 0;for (float v : y) top = std::max(top, double(std::fabs(v)));check(top > .001 && top < 1.01, "and heard");(void)q;
  }
  s.seat[0].play.speed = OrchestraSpeedOne;s.seat[0].play.stretch = true;set(88);made();
  // snapshots, a session, undo
  orchestraStoreSnapshot(e, 0);std::string why;check(saveOrchestra(e, r.card, 1, why), why);s.seat[0].play.fit = false;set(133);check(orchestraRecallSnapshot(e, 0) && s.tempo == 88 && s.seat[0].play.fit, "a snapshot brings its tempo and FIT");
  s.seat[0].play.fit = false;check(loadOrchestra(e, r.card, 1, why) && s.seat[0].play.fit && s.tempo == 88, "a session too");s.seat[0].playing = true;++s.revision;r.turn();r.settle();
  fs::remove_all(fs::path(orchestraFolder(r.card)) / "SESSIONS");
  // the first loop, the only one, cleared: another in its place at another tempo and key
  e.page = Page::OrchestraHall;s.selected = 0;r.shifted(Action::TrackSettings);check(s.ask == 1, "asked");r.act(Action::Right);r.act(Action::Enter);check(!s.anyLoop() && !s.locked(), "cleared, and ROOT is free");r.run(bar * 2);check(!s.heard[0], "silent");
  check(step(1, 2), "ROOT moves");set(95);r.open(0, PkTracker);r.record(1);r.run(orchestraBarFrames(95) * 3);r.act(Action::Back);r.settle();check(s.loopOf(0) && s.loopOf(0)->tempo == 95 && s.loopOf(0)->frames == orchestraBarFrames(95), "another loop, at 95");
  check(orchestraTidy(r.card, {s.seat[0].loop}) > 3, "what was fitted goes with its loop");
}
static void fades() {
  Stage r;auto &s = r.s();s.tempo = 120;const int64_t bar = orchestraBarFrames(120);
  r.known.ring = 0;r.open(0, PkTracker);r.record(1);r.run(bar * 3);r.act(Action::Back);r.settle();
  std::vector<float> full;r.run(bar, 0, &full);const float whole = level(full, 0, full.size());
  for (int through = 0; through < 2; ++through) {
    auto &q = s.seat[0];q.play = OrchestraPlay{};q.play.fadeIn = q.play.fadeOut = 8;if (through) q.play.direction = OdPingPong;   // (2 s: a bar)
    for (int k = 0; k < 3000 && s.making[0] >= 0; ++k) { r.turn();std::this_thread::sleep_for(std::chrono::milliseconds(1)); }
    q.playing = false;r.turn();std::vector<float> x;while (s.running && x.size() < size_t(bar * 5)) r.run(256, 0, &x);
    size_t last = x.size();while (last && std::fabs(x[last - 1]) < 1e-6f) --last;
    check(!s.running && last > size_t(bar) && last < size_t(bar * 2 + 3000), "FADE OUT: from the bar, over its time");check(level(x, last - size_t(bar / 4), last) < whole * .2f && level(x, last - size_t(bar), last - size_t(bar * 3 / 4)) > whole * .5f, "and it falls");
    x.clear();q.playing = true;r.turn();r.run(bar + bar / 2, 0, &x);size_t first = 0;while (first < x.size() && std::fabs(x[first]) < 1e-7f) ++first;
    check(level(x, first, first + size_t(bar / 4)) < whole * .2f && level(x, first + size_t(bar), x.size()) > whole * .8f, "FADE IN: it rises");
    // stopped, and played again before it is gone: it comes back up where it was
    q.playing = false;r.turn();r.run(bar + bar / 2);q.playing = true;r.turn();x.clear();r.run(bar * 3, 0, &x);check(level(x, x.size() - size_t(bar), x.size()) > whole * .8f && s.running, "and comes back");
  }
}

static void screens(const char *dir) {
  Stage r;auto &s = r.s();auto &e = r.e;s.tempo = 96;s.root = 9;AudioStats st;Canvas c(1024, 768);
  auto shot = [&](const char *name) { drawUI(c, e, st);if (dir) writePPM(c, std::string(dir) + "/" + name + ".ppm"); };
  shot("hall-blank");s.seat.resize(11);
  const int kinds[] = {PkVault, PkDrumatic, PkGranola, PkAttic, PkUniverse, PkArsonist, PkTracker, PkPlexus};const char *names[] = {"CS-80", "NEURAL 808", "CIRCUITS", "BANK CLONE", "SLOW DRIFT", "BASS", "TRACK 1", "LOOPER"};
  for (int k = 0; k < 9; ++k) {
    OrchestraLoop l;l.id = uint64_t(100 + k);l.bars = 1 << (k % 5);l.kind = kinds[k % 8];l.name = names[k % 8];l.tempo = 96;if (k == 2) { l.bars = 3;l.steps = 14; }l.frames = 88200;l.onCard = true;
    for (int i = 0; i < OrchestraWave; ++i) l.wave[size_t(i)] = uint8_t(std::clamp(int(70 + 180 * std::fabs(std::sin(i * (.21 + k * .05))) * std::exp(-(i % (12 + k * 3)) * .1)), 0, 255));
    s.library[l.id] = l;s.seat[size_t(k)].loop = l.id;s.seat[size_t(k)].playing = k % 4 != 3;s.heard[size_t(k)] = k % 4 != 3;s.position[size_t(k)] = .13f * float(k + 1);s.meter[size_t(k)] = .2f + .07f * k;s.seat[size_t(k)].level = .5f + .05f * k;s.seat[size_t(k)].pan = k & 1 ? .4f : -.3f;s.seat[size_t(k)].delay = .3f;
  }
  s.running = true;s.beat = 6.2;s.selected = 1;shot("hall");s.selected = 9;shot("hall-below");s.selected = 1;s.onBar = true;shot("hall-bar");s.onBar = false;
  s.choosing = true;s.chooseItem = 5;shot("choose");s.choosing = false;s.ask = 1;shot("ask");s.ask = 0;
  e.page = Page::OrchestraMixer;shot("mixer");e.page = Page::OrchestraStrip;shot("strip");
  {
    auto &p = s.seat[1].play;const auto heads = [&](int n) { for (int k = 0; k < OrchestraHeads::Shown; ++k) s.heads[1][size_t(k)] = {std::fmod(.27f + .13f * float(k), 1.f), k < n ? k ? .5f : 1.f : 0.f}; };
    p.speed = 5;p.fadeIn = 8;s.stripTab = OpPlay;s.stripField = 1;s.making[1] = .42f;shot("strip-play-making");s.drafted[1] = true;shot("strip-play-refining");s.drafted[1] = false;s.making[1] = -1;heads(1);shot("strip-play");s.library[s.seat[1].loop].tempo = 120;p.fit = true;s.stripField = OrFit;shot("strip-fit");p.fit = false;shot("strip-own-tempo");e.page = Page::OrchestraHall;shot("hall-own-tempo");e.page = Page::OrchestraStrip;s.library[s.seat[1].loop].tempo = 96;s.stripField = 1;
    p.wander = OwCrawl;s.stripTab = OpWander;s.stripField = 3;shot("strip-wander");p.copies = OcOutburst;s.stripTab = OpCopies;s.stripField = 2;heads(7);shot("strip-copies");
    p.glitch = true;s.stripTab = OpGlitch;s.stripField = 1;heads(2);shot("strip-glitch");s.stripTab = OpMix;heads(5);shot("strip-mix-heads");e.page = Page::OrchestraHall;shot("hall-heads");heads(0);
  }
  s.stored[0] = s.stored[3] = true;s.activeSnapshot = 0;e.page = Page::OrchestraSnapshots;shot("snapshots");e.page = Page::OrchestraSessions;s.sessionNew = true;s.sessionState[2] = 1;s.sessionState[5] = 2;shot("sessions");s.sessionNew = false;
  e.page = Page::OrchestraSettings;for (int t = 0; t < OrchestraSettingsTabs; ++t) { s.settingsTab = t;s.settingsField = 0;shot(("settings-" + std::to_string(t)).c_str()); }
  e.page = Page::OrchestraHall;e.notice = "PLAY 3";shot("notice");e.notice.clear();
  for (int kind : {PkVault, PkDrumatic}) {
    e.orchestraOpen(1, kind, 77);e.notice.clear();if (kind == PkVault) { e.action(Action::Enter);e.notice.clear(); }
    s.recorder = OrOff;s.panelUp = false;shot(kind == PkVault ? "vault" : "drumatic");
    s.panelUp = true;s.recorder = OrArmed;s.recordSeat = 1;s.recordKind = kind;s.bars = 8;s.measure = kind == PkVault ? OrchestraMeasure{14, 14, 1} : OrchestraMeasure{};shot(kind == PkVault ? "vault-armed" : "drumatic-armed");s.panelUp = false;
    s.recorder = OrRecording;s.takeBars = 4;s.recordAt = .4f;for (int i = 0; i < 40; ++i) s.recordWave[size_t(i)] = uint8_t(80 + (i * 37) % 150);shot(kind == PkVault ? "vault-recording" : "drumatic-recording");
    s.recorder = OrLooping;shot(kind == PkVault ? "vault-looping" : "drumatic-looping");s.recorder = OrOff;e.orchestraLeave();
  }
  s.recorder = OrRecording;s.recordSeat = 10;s.recordKind = PkVault;s.selected = 9;shot("hall-recording");s.recorder = OrOff;
  { Editor h;h.splash = false;h.page = Page::Appliances;h.applianceItem = 13;drawUI(c, h, st);if (dir) writePPM(c, std::string(dir) + "/home.ppm"); }
  Canvas small(320, 240);e.page = Page::OrchestraHall;drawUI(small, e, st);
}

int main(int argc, char **argv) {
  const std::string only = argc > 1 ? argv[1] : "";
  const char *given = getenv("SEED");seed = given ? strtoull(given, nullptr, 10) : uint64_t(std::chrono::system_clock::now().time_since_epoch().count()) ^ uint64_t(getpid()) << 40;if (!seed) seed = 1;
  auto want = [&](const char *name) { const bool yes = only.empty() || only == name;if (yes) { part = name;pressMomentsFrom(seed);fprintf(stderr, "%s\n", name); }return yes; };   // (each part from the seed anew: it repeats by itself)
  if (want("exact")) { exact(1, 150, 20000);exact(2, 120, 60000); }
  if (want("odd")) { exact(3, 132, 30000, 14);exact(4, 77, 60000, 7 * 2 - 1);exact(1, 101, 9000, 24); }   // (bars of the sequence's own length)
  if (want("lengths")) lengths();
  if (want("long")) exact(1, 180, 200000);   // (a tail longer than three passes)
  if (want("cut")) cut();
  if (want("drones")) drones();
  if (want("many")) many();
  if (want("lanes")) lanes();
  if (want("snapshots")) snapshots();
  if (want("hands")) hands();
  if (want("heads")) heads();
  if (want("played")) played();
  if (want("stretched")) stretched();
  if (want("tempo")) tempos();
  if (want("fades")) fades();
  if (want("clarity")) clarity();
  if (want("vault")) real(PkVault);
  if (want("drumatic")) real(PkDrumatic);
  if (want("arsonist")) real(PkArsonist);
  if (want("bar-vault")) barline(PkVault);
  if (want("bar-drumatic")) barline(PkDrumatic);
  if (want("bar-tracker")) barline(PkTracker);
  if (want("screens")) screens(argc > 2 ? argv[2] : nullptr);
  fprintf(stderr, "orchestra: ok\n");
}
