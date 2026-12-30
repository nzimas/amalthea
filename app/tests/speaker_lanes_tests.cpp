// SPEAKERS with LIFEBLOOD on: every track of the TRACKER and GRANOLA, row of DRUMATIC and seat of PARLIAMENT stays on its own OUT, LIFEBLOOD
// off, on and bypassed, DELAY and REVERB with it; an effect plays on the OUT of a track that feeds it; the channels add
// up to the mix; and the mix itself is the one plain stereo has, to the bit. (ORCHESTRA: orchestra_tests lanes.
// FIREFLIES: fireflies_tests outputs.) AMALTHEA_PICTURES=folder: the field.
#include "morphine_waves.hpp"
#include "arsonist.hpp"
#include "arsonist_dsp.hpp"
#include "audio.hpp"
#include "drumatic.hpp"
#include "drumatic_dsp.hpp"
#include "fx_audio.hpp"
#include "granola_dsp.hpp"
#include "holos.hpp"
#include "lifeblood.hpp"
#include "orchestra.hpp"
#include "parliament.hpp"
#include "parliament_dsp.hpp"
#include "speakers.hpp"
#include "ui.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <functional>
#include <set>
#include <string>
#include <unistd.h>
#include <vector>
using namespace amalthea;
static int fails = 0;
static void check(bool b, const std::string &m) { if (!b) { ++fails;printf("FAIL %s\n", m.c_str()); } }
static void present(uint16_t p) { SpeakerRoute r;r.present = p;speakerPublish(r); }

// A network with an effect for each of a few inputs alone (the rest straight to OUT), and one fed by two of them.
static LifebloodNetwork network(int inputs, bool shared) {
  DeviceSettings d;uint32_t s = 7;LifebloodNetwork n;
  do n = growLifeblood({CharacterAny, 6, PathAny, uint8_t(inputs)}, s, d); while (n.count() < 4);
  for (auto &row : n.link) row.fill(0);
  for (int t = 0; t < inputs; ++t) n.link[size_t(LifebloodTrackBase + t)][LifebloodOut] = 80;
  int k = 0;
  for (int v = 2; v < LifebloodTrackBase; ++v) if (n.live(v)) {
    const int t = (k * 2 + k * 2 / inputs) % inputs;++k;auto &row = n.link[size_t(LifebloodTrackBase + t)];row.fill(0);row[size_t(v)] = 90;
    if (shared && k == 1) { n.link[size_t(LifebloodTrackBase + 1)].fill(0);n.link[size_t(LifebloodTrackBase + 1)][size_t(v)] = 90; }
    n.link[size_t(v)][LifebloodOut] = 90;
  }
  lifebloodInputLanes(n, s);n.generation = 1;check(lifebloodValid(n), "a network");return n;
}
struct Heard { std::array<double, SpeakerChannels> peak{};std::vector<float> mix, sum;bool many = true; };
// mode 0: LIFEBLOOD off, 1: on, 2: bypassed
template <class A> static Heard play(A &a, FxTrackSource &src, int inputs, int mode, int blocks, bool shared = false, bool chans = true) {
  AudioStats st;FxAudio fx(st);
  if (mode) { fx.setSource(&src);fx.submit(network(inputs, shared), 120, 100, mode == 2, DeviceSettings{}, {});fx.activate(true);a.setLifeblood(&fx); }
  Heard h;std::vector<float> o(512);static float ch[256 * SpeakerChannels];
  for (int k = 0; k < blocks; ++k) {
    const bool many = a.render(o.data(), 256, chans ? ch : nullptr);if (k < 4) continue;   // (bypass and the network's fade settle)
    h.many &= many;for (float v : o) h.mix.push_back(v);if (!many) continue;
    for (int i = 0; i < 256; ++i) {
      double l = 0, r = 0;for (int c = 0; c < SpeakerChannels; ++c) { const float v = ch[i * SpeakerChannels + c];h.peak[size_t(c)] = std::max(h.peak[size_t(c)], double(std::fabs(v)));(c & 1 ? r : l) += v; }
      h.sum.push_back(float(l));h.sum.push_back(float(r));
    }
  }
  a.setLifeblood(nullptr);return h;
}
static void alone(const std::string &what, const Heard &h, int out) {
  double own = 0, other = 0;for (int c = 0; c < SpeakerChannels; ++c) (c / 2 == out ? own : other) = std::max(c / 2 == out ? own : other, h.peak[size_t(c)]);
  check(h.many && own > .003 && other < 1e-6, what + ": on " + trackOutName(out) + " only (" + std::to_string(own) + ", elsewhere " + std::to_string(other) + [&] { std::string q;for (int c = 0; c < SpeakerChannels; ++c) if (h.peak[size_t(c)] > 1e-6) q += " " + std::to_string(c + 1);return q; }() + ")");
}
// the channels against the mix (which comes later by the network's limiter, its DELAY and REVERB do not: none here)
static void adds(const std::string &what, const Heard &h, double most) {
  double all = 0, off = 1e30;for (float v : h.mix) all += double(v) * v;
  for (size_t late = 0; late < 400; ++late) { double d = 0;for (size_t i = 800; i < h.mix.size(); ++i) { const double q = h.mix[i] - h.sum[i - late * 2];d += q * q; }off = std::min(off, d); }
  printf("%s: the channels add up to the mix, apart %.1e\n", what.c_str(), off / all);check(all > 0 && off < all * most, what + ": the channels add up to the mix " + std::to_string(off / all));
}
static const char *Modes[] = {"off", "on", "bypassed"};
// Loud tracks on one OUT: how often its channels are at their ceiling, against the mix at its own (the TRACKER's is higher).
static void loud(const std::string &what, const Heard &h, int mode, double most = .5) {   // (off: only told, LIFEBLOOD has no part in it)
  auto top = [](const std::vector<float> &v) { double p = 0, q = 0;size_t n = 0;for (float x : v) p = std::max(p, double(std::fabs(x)));for (float x : v) { q += double(x) * x;n += std::fabs(x) > p * .994; }return std::array<double, 3>{p, double(n), std::sqrt(q / double(v.size()))}; };
  const auto a = top(h.mix), b = top(h.sum);const double d = 20 * std::log10(b[2] / a[2]);
  printf("%s, loud, one OUT: mix peak %.3f, %.0f at the ceiling; its channels %.3f, %.0f; %+.2f dB\n", what.c_str(), a[0], a[1], b[0], b[1], d);
  check(h.many && b[0] < .9 && (!mode || (b[1] < a[1] * 1.3 + 100 && std::fabs(d) < most)), what + ": loud channels meet the limiter no harder");
}

static void tracker() {
  auto song = [](int only) {
    Project p = blankProject();for (int i = 0; i < Instruments; ++i) { p.patches[size_t(i)].engine = uint8_t(i % 3);p.patches[size_t(i)].seed = uint32_t(i * 977 + 3); }
    for (int t = 0; t < Tracks; ++t) { auto &q = p.tracks[size_t(t)];q.delaySend = q.reverbSend = 60;q.out = uint8_t(t % 8);q.level = uint8_t(only < 0 ? 12 : 60);if (only < 0) q.delaySend = q.reverbSend = 0;if (only < 0 || only == t) for (int r = 0; r < 16; r += 1 + t % 3) { auto &s = q.steps[size_t(r)];s.note = int8_t(40 + (t * 5 + r * 3) % 36);s.instrument = uint8_t(t % Instruments); } }
    return p;
  };
  present(0xffff);
  for (int mode = 0; mode < 3; ++mode) for (int t = 0; t < Tracks; ++t) { Audio a;a.submit(song(t), true);alone("TRACKER, LIFEBLOOD " + std::string(Modes[mode]) + ", track " + std::to_string(t + 1), play(a, a, Tracks, mode, 260), t % 8); }
  for (int mode = 0; mode < 3; ++mode) { auto p = song(-1);for (auto &t : p.tracks) { t.level = 99;t.out = 1; }Audio a;a.submit(p, true);loud("TRACKER " + std::string(Modes[mode]), play(a, a, Tracks, mode, 500, true), mode, 3); }   // (its mix is rounded into a higher ceiling)
  for (int mode = 0; mode < 3; ++mode) for (int key = 0; key < 2; ++key) {
    auto p = song(-1);if (key) { p.master.sidechain = {{1, 2}};p.master.comp = {{1, 0}};p.master.amount[7] = 100;p.tracks[2].level = 40; }
    Audio a, b, c;a.submit(p, true);b.submit(p, true);const auto h = play(a, a, Tracks, mode, 300, true);
    adds("TRACKER " + std::string(Modes[mode]) + (key ? ", SIDECHAIN" : ""), h, .06);   // (its output stage rounds the mix and every channel by itself)
    for (auto &t : p.tracks) t.out = 0;c.submit(p, true);
    check(h.mix == play(b, b, Tracks, mode, 300, true, false).mix && h.mix == play(c, c, Tracks, mode, 300, true).mix, "TRACKER: the stereo mix is the same to the bit");
  }
}
static void drumatic() {
  present(0xffff);DrumaticState g;drumaticDrawKit(g, 31);
  auto racks = [&] { std::array<std::shared_ptr<HolosRack>, DrumaticRows> x{};for (int k = 0; k < DrumaticRows; ++k) x[size_t(k)] = HolosRack::make(g.row[size_t(k)].hol, g.root, g.scale, uint64_t(k + 1));return x; };   // (a rack keeps ringing: new ones each time)
  for (int k = 0; k < DrumaticRows; ++k) { auto &r = g.row[size_t(k)];r.delay = r.reverb = .5f;r.out = uint8_t(k); }
  for (int mode = 0; mode < 3; ++mode) for (int k = 0; k < DrumaticRows; ++k) {
    auto q = g;for (int j = 0; j < DrumaticRows; ++j) q.row[size_t(j)].playing = j == k;DrumaticAudio a;a.activate(true);a.submit(q, racks());
    alone("DRUMATIC, LIFEBLOOD " + std::string(Modes[mode]) + ", row " + std::to_string(k + 1), play(a, a, DrumaticRows, mode, 700), k);
  }
  for (int mode = 0; mode < 3; ++mode) {
    auto q = g;for (auto &r : q.row) { r.playing = true;r.value[GLevel] *= .25f;r.delay = r.reverb = 0; }DrumaticAudio a, b, c;for (auto *d : {&a, &b}) { d->activate(true);d->submit(q, racks()); }
    const auto h = play(a, a, DrumaticRows, mode, 500, true);adds("DRUMATIC " + std::string(Modes[mode]), h, .01);
    for (auto &r : q.row) r.out = 0;c.activate(true);c.submit(q, racks());
    for (auto &r : q.row) { r.value[GLevel] = 1;r.out = 1; }DrumaticAudio l;l.activate(true);l.submit(q, racks());loud("DRUMATIC " + std::string(Modes[mode]), play(l, l, DrumaticRows, mode, 700, true), mode);
    for (auto &r : q.row) { r.value[GLevel] = g.row[size_t(&r - q.row.data())].value[GLevel] * .25f; }
    check(h.mix == play(b, b, DrumaticRows, mode, 500, true, false).mix && h.mix == play(c, c, DrumaticRows, mode, 500, true).mix, "DRUMATIC: the stereo mix is the same to the bit");
  }
}
// GRANOLA: its separate channels are as loud as its stereo mix, one track and all six, LIFEBLOOD off, on and bypassed, also with
// DELAY and REVERB; loud tracks sharing an OUT meet its limiter no harder than they meet the mix's.
static void granola() {
  present(0xffff);std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};
  for (int k = 0; k < GranolaTracks; ++k) { std::vector<float> v(44100 * 3 * 2);for (size_t i = 0; i < v.size() / 2; ++i) v[i * 2] = v[i * 2 + 1] = float(.7 * std::sin(double(i) * .02 * (k + 2)));samples[size_t(k)] = granolaFromFrames(v, 44100, "TONE"); }
  auto patch = [](int only, float level, float send) {
    GranolaState g;g.playAll(false);for (int k = 0; k < GranolaTracks; ++k) { auto &t = g.track[size_t(k)];t.value[GPosition] = .3f;t.value[GSize] = .5f;t.value[GDensity] = .8f;t.value[GSpray] = .2f;t.value[GLevel] *= level;t.delay = t.reverb = send;t.out = uint8_t(k + 1);t.playing = only < 0 || only == k; }
    return g;
  };
  auto run = [&](const GranolaState &g, int mode, int blocks, bool shared = false, bool chans = true) { GranolaAudio a;a.activate(true);a.submit(g, samples);return play(a, a, GranolaTracks, mode, blocks, shared, chans); };
  auto level = [](const std::vector<float> &v) { double q = 0;for (size_t i = v.size() / 4; i < v.size(); ++i) q += double(v[i]) * v[i];return std::sqrt(q / double(v.size())); };
  auto same = [&](const std::string &what, const Heard &h, double most) { const double d = 20 * std::log10(level(h.sum) / level(h.mix));printf("%s: channels against the mix %+.2f dB (mix %.3f)\n", what.c_str(), d, level(h.mix));check(std::fabs(d) < most, what + ": as loud as the mix"); };
  for (int mode = 0; mode < 3; ++mode) {
    const std::string w = "GRANOLA, LIFEBLOOD " + std::string(Modes[mode]);
    for (int k = 0; k < GranolaTracks; ++k) { const auto h = run(patch(k, .5f, 0), mode, 500);if (k == 1 || mode != 1) alone(w + ", track " + std::to_string(k + 1), h, k + 1);same(w + ", track " + std::to_string(k + 1), h, .1); }
    const auto g = patch(-1, .2f, 0);const auto h = run(g, mode, 500, true);same(w + ", all", h, .1);adds(w, h, .001);
    same(w + ", all, DELAY and REVERB", run(patch(-1, .2f, .5f), mode, 700, true), .3);
    auto flat = g;for (auto &t : flat.track) t.out = 0;
    check(h.mix == run(g, mode, 500, true, false).mix && h.mix == run(flat, mode, 500, true).mix, w + ": the stereo mix is the same to the bit");
    auto hot = patch(-1, 1.6f, 0);for (auto &t : hot.track) t.out = 1;loud(w, run(hot, mode, 500, true), mode);
  }
}
// A tone a track, some of it sent to DELAY and REVERB.
struct Tones : FxTrackSource {
  uint32_t on = 0, held = 0;int64_t at = 0;float send = .4f, amp = .08f;float last[12][512]{};
  int inputs() const override { return 12; }
  void hold(uint32_t m) override { held = m; }
  void tracks(float (*l)[512], int n) override { for (int t = 0; t < 12; ++t) for (int i = 0; i < n; ++i) { const float v = (on & ~held) >> t & 1 ? amp * std::sin(double(at + i) * .01 * (t + 2)) : 0;l[t][i * 2] = last[t][i * 2] = v;l[t][i * 2 + 1] = last[t][i * 2 + 1] = v * .7f; }at += n; }
  void sends(float *d, float *r, int n) override { for (int t = 0; t < 12; ++t) for (int i = 0; i < n * 2; ++i) { d[i] += last[t][i] * send;r[i] += last[t][i] * send; } }
  void sendLevels(float *d, float *r) override { std::fill(d, d + 12, send);std::fill(r, r + 12, send); }
};
static void parliament() {
  present(0xffff);ParliamentState p;p.tempo = 120;p.running = true;p.starts = 1;for (int k = 0; k < ParliamentSeats; ++k) { auto &s = p.seat[size_t(k)];s.kind = PkTracker;s.index = k;s.playing = true;s.out = uint8_t(k); }
  auto run = [&](uint32_t on, int mode, int blocks, bool shared, bool chans, bool spread) {
    Tones t, none;t.on = on;if (on == 0xff) t.send = 0;ParliamentAudio a(t, none, none, none);auto q = p;if (!spread) for (auto &s : q.seat) s.out = 0;a.activate(true);a.submit(q);return play(a, a, ParliamentSeats, mode, blocks, shared, chans);
  };
  for (int mode = 0; mode < 3; ++mode) for (int k = 0; k < ParliamentSeats; ++k) alone("PARLIAMENT, LIFEBLOOD " + std::string(Modes[mode]) + ", seat " + std::to_string(k + 1), run(1u << k, mode, 300, false, true, true), k);
  for (int mode = 0; mode < 3; ++mode) { Tones t, none;t.on = 0xff;t.send = 0;t.amp = .4f;ParliamentAudio a(t, none, none, none);auto q = p;for (auto &s : q.seat) s.out = 1;a.activate(true);a.submit(q);loud("PARLIAMENT " + std::string(Modes[mode]), play(a, a, ParliamentSeats, mode, 500, true), mode); }
  for (int mode = 0; mode < 3; ++mode) { const auto h = run(0xff, mode, 300, true, true, true);adds("PARLIAMENT " + std::string(Modes[mode]), h, .01);check(h.mix == run(0xff, mode, 300, true, false, true).mix && h.mix == run(0xff, mode, 300, true, true, false).mix, "PARLIAMENT: the stereo mix is the same to the bit"); }
}
// A node fed by several inputs is on one of theirs, and stays there while they feed it.
static bool follows(const LifebloodNetwork &n) {
  for (int v = 2; v < LifebloodTrackBase; ++v) if (n.live(v) && n.link[size_t(v)][LifebloodOut]) {
    std::set<int> up{v};for (int round = 0; round < 8; ++round) for (int u = 0; u < LifebloodVertices; ++u) for (int w : std::set<int>(up)) if (n.link[size_t(u)][size_t(w)]) up.insert(u);
    bool any = false;for (int u : up) any |= u >= LifebloodTrackBase;if (any && !up.count(LifebloodTrackBase + n.laneOf(v))) return false;
  }
  return true;
}
static void picture(Editor &e, const std::string &name) {
  const char *dir = getenv("AMALTHEA_PICTURES");static Canvas c(1024, 768);AudioStats st;e.notice.clear();for (int k = 0; k < 8; ++k) { e.lbClock += .5f;drawUI(c, e, st); }
  if (dir) { FILE *f = fopen((std::string(dir) + "/" + name + ".ppm").c_str(), "wb");if (!f) return;fprintf(f, "P6\n%d %d\n255\n", c.w, c.h);for (uint32_t p : c.pixels) { const unsigned char q[3] = {uint8_t(p >> 16), uint8_t(p >> 8), uint8_t(p)};fwrite(q, 1, 3, f); }fclose(f); }
}
static void pages() {
  auto over = [](Editor &e, const std::string &what, int inputs, const std::function<void(int, int)> &out) {
    check(e.inLifeblood() && e.lbTrackLanes(), what + ": LIFEBLOOD over the tracks");auto &n = e.lifeblood->network;e.lbInputs = inputs;e.lbHeard = uint16_t((1u << inputs) - 1);
    e.speakerMap.present = 3;e.lifebloodTick(.1f);check(!e.lbLanes, what + ": two speakers, one OUT");
    e.speakerMap.present = 0xff;for (int k = 0; k < inputs; ++k) out(k, k % 4);e.lifebloodTick(.1f);
    check(e.lbLanes && e.lbLaneNames[1] == "3-4" && e.lbLaneNames[size_t(inputs - 1)] == trackOutName((inputs - 1) % 4), what + ": the field knows the OUTs");
    for (int k = 0; k < 12; ++k) { e.action(Action::RandomizeColumn);check(follows(n) && lifebloodValid(n), what + ": X");e.action(Action::ColumnSettings);check(follows(n), what + ": A");for (int q = 0; q < 20; ++q) e.lifebloodTick(.5f);check(follows(n), what + ": and as it lives"); }
    // the lanes take nothing from the network's own draws
    { auto a = *e.lifeblood;const uint32_t s = e.lifeblood->seed;e.lifebloodTrackLanes(true);check(e.lifeblood->seed == s && a.network.link == n.link, what + ": the lanes draw beside the network"); }
    // and come back from a file
    const std::string path = (std::filesystem::temp_directory_path() / ("amalthea-lanes-" + std::to_string(getpid()) + ".lifeblood")).string();std::string err;LifebloodSession back;
    n.lane[2] = uint8_t(inputs);check(saveLifeblood(*e.lifeblood, path, err) && loadLifeblood(back, path, err) && back.network.lane == n.lane, what + ": a session holds the lanes " + err);std::filesystem::remove(path);e.lifebloodTick(.1f);
    for (int k = 0; k < 40 && n.count() < 4; ++k) e.action(Action::RandomizeColumn);
    e.lbVertex = LifebloodOut;picture(e, "lanes-" + what);
  };
  { Editor e;e.splash = false;e.entropy = 11;e.openTrackerLifeblood();over(e, "TRACKER", Tracks, [&](int k, int o) { e.project.tracks[size_t(k)].out = uint8_t(o); }); }
  { Editor e;e.splash = false;e.entropy = 12;e.openDrumatic();e.action(Action::Master);over(e, "DRUMATIC", DrumaticRows, [&](int k, int o) { e.drumatic->row[size_t(k)].out = uint8_t(o); }); }
  { Editor e;e.splash = false;e.entropy = 13;e.openParliament();for (int k = 0; k < ParliamentSeats; ++k) check(parliamentAddSeat(e, k, k & 1 ? PkGranola : PkTracker, 40u + uint32_t(k)), "seated");e.parliamentFocus(1);e.action(Action::Back);e.action(Action::Master);over(e, "PARLIAMENT", ParliamentSeats, [&](int k, int o) { e.parliament->seat[size_t(k)].out = uint8_t(o); }); }
  { Editor e;e.splash = false;e.entropy = 14;e.openOrchestra();e.action(Action::Master);while (e.orchestra->seats() < 12) e.orchestra->seat.push_back(OrchestraSeat{});over(e, "ORCHESTRA", OrchestraLanes, [&](int k, int o) { e.orchestra->seat[size_t(k)].out = uint8_t(o); }); }
}
int main(int argc, char **argv) {
  const std::string part = argc > 1 ? argv[1] : "";
  if (part.empty() || part == "tracker") tracker();
  if (part.empty() || part == "drumatic") drumatic();
  if (part.empty() || part == "granola") granola();
  if (part.empty() || part == "parliament") parliament();
  if (part.empty() || part == "pages") pages();
  if (!fails) printf("speaker lanes %s passed\n", part.c_str());
  return fails ? 1 : 0;
}
