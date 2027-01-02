// The engines ORCHESTRA and PARLIAMENT host, played in blocks of any length: both cut a block at the bar line, so an
// engine that works in groups of frames must keep what is left of one for the next block. Each is played twice from the
// same state: in blocks of 256, and with some of them cut. Nothing may go missing: no hole, no slip of the clock.
#include "morphine_waves.hpp"
#include "parliament.hpp"
#include "arsonist.hpp"
#include "arsonist_dsp.hpp"
#include "arsonist_gen.hpp"
#include "attic.hpp"
#include "attic_dsp.hpp"
#include "audio.hpp"
#include "core.hpp"
#include "drumatic.hpp"
#include "drumatic_dsp.hpp"
#include "fireflies_dsp.hpp"
#include "granola_ballsy.hpp"
#include "granola_dsp.hpp"
#include "holos.hpp"
#include "plexus_dsp.hpp"
#include "universe_dsp.hpp"
#include "vault.hpp"
#include "vault_dsp.hpp"
#include "vault_seq.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <string>
#include <thread>
#include <vector>
using namespace amalthea;

static uint64_t seed = 0;static int broken = 0;
static void check(bool b, const std::string &m) { if (!b) { fprintf(stderr, "FAIL: %s\n  again: SEED=%llu block_tests\n", m.c_str(), (unsigned long long)seed);++broken; } }
constexpr int Seconds = 5, Take = 44100 * Seconds;

struct Hall {
  Editor e;
  std::unique_ptr<Audio> tracker = std::make_unique<Audio>();std::unique_ptr<DrumaticAudio> drumatic = std::make_unique<DrumaticAudio>();std::unique_ptr<GranolaAudio> granola = std::make_unique<GranolaAudio>();
  std::unique_ptr<ArsonistAudio> arsonist = std::make_unique<ArsonistAudio>();std::unique_ptr<AtticRackAudio> attic = std::make_unique<AtticRackAudio>();std::unique_ptr<UniverseRackAudio> universe = std::make_unique<UniverseRackAudio>();
  std::unique_ptr<VaultRackAudio> vault = std::make_unique<VaultRackAudio>();std::unique_ptr<FirefliesRackAudio> fireflies = std::make_unique<FirefliesRackAudio>();
  std::array<std::shared_ptr<HolosRack>, DrumaticRows> rows{};std::array<std::shared_ptr<HolosRack>, GranolaTracks> racks{};
  std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};std::array<std::shared_ptr<GranolaInstrument>, GranolaTracks> instruments{};
  std::unique_ptr<PlexusRackAudio> plexus = std::make_unique<PlexusRackAudio>();
  ArsonistFeed feed;uint64_t universeSeen = ~0ull;
  ParliamentState &p() { return *e.parliament; }
  int index = 0;
  FxTrackSource &source(int kind) {
    switch (kind) {
    case PkTracker: return *tracker;case PkDrumatic: return *drumatic;case PkGranola: return *granola;case PkArsonist: return *arsonist;
    case PkAttic: return *attic;case PkUniverse: return *universe;case PkVault: return *vault;case PkPlexus: return *plexus;default: return *fireflies;
    }
  }
  void submit(int kind) {
    auto &q = p();parliamentSync(e);
    if (kind == PkTracker) tracker->submit(e.previewProject(), e.playing);
    if (kind == PkDrumatic) {
      auto &d = *q.drumatic;for (int k = 0; k < DrumaticRows; ++k) if (d.row[size_t(k)].seed && !rows[size_t(k)]) rows[size_t(k)] = HolosRack::make(d.row[size_t(k)].hol, d.root, d.scale, 1);
      drumatic->submit(d, rows);while (drumatic->making()) std::this_thread::sleep_for(std::chrono::microseconds(200));drumatic->submit(d, rows);
    }
    if (kind == PkGranola) {
      auto &g = *q.granola;auto &t = g.track[size_t(index)];const size_t i = size_t(index);
      if (t.holos && !racks[i]) racks[i] = HolosRack::make(t.hol, g.root, g.scale, 1);
      if (t.synth && !samples[i]) { std::vector<GranolaNote> steps;int ticks = 0;float level = 1;samples[i] = granolaRenderSynth(t.syn, g.root, g.scale, steps, ticks, &level);instruments[i] = GranolaInstrument::make(t.syn, g.root, level); }
      if (!t.synth && !samples[i]) {   // (a scale of plucked tones)
        std::vector<float> x(size_t(44100 * 4 * 2));for (int f = 0; f < 44100 * 4; ++f) { const int n = f / 11025;const double a = f % 11025;x[size_t(f * 2)] = x[size_t(f * 2 + 1)] = float(.5 * std::exp(-a / 6000) * std::sin(a * 6.2831853 * 110 * std::exp2(n * 2 / 12.) / 44100)); }
        samples[i] = granolaFromFrames(x, 44100, "TONES");
      }
      granola->submit(g, samples, instruments, racks, samples);
    }
    if (kind == PkArsonist) arsonistFeed(*arsonist, *q.arsonist, feed);
    if (kind == PkAttic) { auto &a = *q.attic[size_t(index)];attic->track(index).submit(a, 2, false);attic->track(index).transport(a.playing, a.level); }
    if (kind == PkUniverse) { auto &a = *q.universe[size_t(index)];auto &u = universe->track(index);u.setKey(q.root, scaleMask(q.scale));u.setTempo(float(q.tempo));if (a.revision != universeSeen && u.submit(a)) universeSeen = a.revision;universe->mix(index, 0, 0, 0);u.transport(a.playing, a.level); }
    if (kind == PkVault) { auto &a = *q.vault[size_t(index)];auto &u = vault->track(index);u.setTempo(float(q.tempo));u.submit(a, a.scale >= 0 ? q.scale : -1, q.root, q.scale, q.root);vault->mix(index, 0, 0, 0);u.transport(a.playing); }
    if (kind == PkPlexus) { auto &a = *q.plexus[size_t(index)];auto &u = plexus->unit(index);auto m = a.now;m.pan = m.delaySend = m.reverbSend = 0;plexus->mix(index, m);u.submit(a);u.report(a); }
    if (kind == PkFireflies) { auto &a = *q.fireflies[size_t(index)];auto &u = fireflies->track(index);u.submit(a, q.root, q.scale, q.tempo);fireflies->mix(index, 0, 0, 0);u.transport(a.playing); }
  }
};
using Setup = std::function<void(Hall &, uint32_t)>;

// The appliance's track over a take, from the same draw every time. cut: every third block in two, at an odd place.
static std::vector<float> play(int kind, const Setup &set, uint32_t draw, bool cut, std::vector<int> *ends = nullptr) {
  Hall r;pressMomentsFrom(draw);r.e.splash = false;r.e.entropy = draw;r.e.openParliament();auto &q = r.p();q.tempo = 120;
  r.drumatic->activate(true);r.granola->activate(true);r.arsonist->activate(true);r.arsonist->setPacks(nullptr);r.attic->activate(true);r.universe->activate(true);r.vault->activate(true);r.fireflies->activate(true);r.plexus->activate(true);
  if (!parliamentAddSeat(r.e, 0, kind, draw)) return {};
  r.index = q.seat[0].index;if (set) set(r, draw);
  parliamentSync(r.e);r.e.action(Action::Play);
  static float lanes[LifebloodTracks][512];auto &s = r.source(kind);
  std::vector<float> trim(32, 1.f);
  // (PLEXUS plays what it hears: a tone struck every quarter second, recorded for the first second and looped)
  int64_t heard = 0;float hear[512];
  auto run = [&](int n) {
    if (kind == PkPlexus) { for (int i = 0; i < n; ++i, ++heard) { const double t = double(heard % 11025);hear[i * 2] = hear[i * 2 + 1] = float(.3 * std::exp(-t / 3000) * std::sin(t * .06 * (1 + double(heard / 11025 % 4) * .25))); } s.clock(88200, double(heard % 88200));s.hear(r.index, hear, n); }
    s.trim(trim.data());s.tracks(lanes, n); };
  s.hold(~0u);for (int k = 0; k < 60; ++k) { if (k % 10 == 0) r.submit(kind);run(256); }
  s.hold(0);std::vector<float> out;out.reserve(size_t(Take * 2 + 1024));uint32_t w = draw | 1;
  for (int b = 0; int(out.size()) < Take * 2; ++b) {
    if (kind == PkPlexus && (b == 8 || b == 180)) { auto &a = *q.plexus[size_t(r.index)];plexusSend(a, PcPress, PsRecord);plexusSend(a, PcRelease, PsRecord); }
    if (b % 8 == 0) r.submit(kind);
    int part[2] = {256, 0};
    if (cut && b % 3 == 1) { w ^= w << 13;w ^= w >> 17;w ^= w << 5;part[0] = 1 + int(w % 255);part[1] = 256 - part[0]; }
    for (int n : part) if (n) { run(n);out.insert(out.end(), lanes[r.index], lanes[r.index] + n * 2);if (ends && part[1]) ends->push_back(int(out.size() / 2)); }
  }
  return out;
}

// Where the sound stops dead for less than 32 frames and goes on with the next block: what a dropped rest of a group
// sounds like. (`ends`: the frames where the cut blocks end. Some engines have such silences of their own, elsewhere.)
static int gaps(const std::vector<float> &x, const std::vector<int> &ends) {
  int count = 0, run = 0;float before = 0;
  for (size_t i = 0; i + 1 < x.size(); i += 2) {
    const float now = std::fabs(x[i]) + std::fabs(x[i + 1]);
    if (now == 0) { ++run;continue; }
    if (run > 1 && run < 32 && before > 1e-3f && now > 1e-3f && std::binary_search(ends.begin(), ends.end(), int(i / 2))) ++count;
    run = 0;before = now;
  }
  return count;
}
static uint64_t print(const std::vector<float> &x) { uint64_t h = 1469598103934665603ull;for (float v : x) { uint32_t u;std::memcpy(&u, &v, 4);h = (h ^ u) * 1099511628211ull; } return h; }

struct Alike { double close = 0, loud = 0, slip = 0;int hole = 0; };
// close: the correlation of the two; loud: the level of the second against the first; hole: the longest silence in the
// second where the first sounds; slip: how far the second has gone ahead by the end, by their envelopes (frames)
static Alike alike(const std::vector<float> &a, const std::vector<float> &b) {
  Alike o;double aa = 1e-12, bb = 1e-12, ab = 0;const size_t n = std::min(a.size(), b.size());
  for (size_t i = 0; i < n; ++i) { aa += double(a[i]) * a[i];bb += double(b[i]) * b[i];ab += double(a[i]) * b[i]; }
  o.close = ab / std::sqrt(aa * bb);o.loud = std::sqrt(bb / aa);
  int run = 0;for (size_t i = 0; i + 1 < n; i += 2) { const bool gone = b[i] == 0 && b[i + 1] == 0 && (a[i] != 0 || a[i + 1] != 0) && std::fabs(a[i]) + std::fabs(a[i + 1]) > 1e-4f;run = gone ? run + 1 : 0;o.hole = std::max(o.hole, run); }
  std::vector<double> ea, eb;double x = 0, y = 0;   // (the last two seconds' envelopes, a point every 32 frames)
  for (size_t i = n > 176400 ? n - 176400 : 0; i + 64 <= n; i += 64) { double p = 0, q = 0;for (size_t j = i; j < i + 64; ++j) { p += double(a[j]) * a[j];q += double(b[j]) * b[j]; } ea.push_back(std::sqrt(p));eb.push_back(std::sqrt(q));x += ea.back();y += eb.back(); }
  x /= double(ea.size());y /= double(eb.size());double best = -1;
  for (int lag = -400; lag <= 400; ++lag) { double s = 0, u = 1e-15, v = 1e-15;for (int i = 400; i + 400 < int(ea.size()); ++i) { const double f = ea[size_t(i)] - x, g = eb[size_t(i + lag)] - y;s += f * g;u += f * f;v += g * g; } s /= std::sqrt(u * v);if (s > best) { best = s;o.slip = -lag * 32; } }
  return o;
}

static void engine(const std::string &name, int kind, const Setup &set, int draws) {
  for (int k = 0; k < draws; ++k) {
    const uint32_t draw = uint32_t(seed * 2654435761u + uint32_t(k) * 977 + 1);
    std::vector<int> ends;
    const auto a = play(kind, set, draw, false), again = play(kind, set, draw, false), b = play(kind, set, draw, true, &ends);
    double rms = 0;for (float v : a) rms += double(v) * v;rms = a.empty() ? 0 : std::sqrt(rms / double(a.size()));
    if (rms < 1e-4) { fprintf(stderr, "%-22s silent\n", name.c_str());continue; }
    const auto same = alike(a, again), cut = alike(a, b);
    fprintf(stderr, "%-22s rms %.4f | again %.4f | cut %.4f level %.3f hole %d slip %.0f gaps %d/%d %016llx\n", name.c_str(), rms, same.close, cut.close, cut.loud, cut.hole, cut.slip, gaps(a, ends), gaps(b, ends), (unsigned long long)print(a));
    // Nothing dropped, whatever the engine.
    check(gaps(b, ends) <= gaps(a, ends) + 4, name + ": the sound breaks off where a block is cut, draw " + std::to_string(draw));
    // BALLSY's balls take another path when their steps do, CIRCUITS, GARDEN and TESTY feed on themselves: the same machine, never
    // the same take. LYRA's and ATTIC's keep the time. The others play the same (MEKANOS as nearly as it repeats itself).
    const auto is = [&](const char *n) { return name.find(n) != std::string::npos; };
    if (is("BALLSY") || is("CIRCUITS") || is("GARDEN") || is("TESTY")) { check(cut.loud > .5 && cut.loud < 2, name + ": another loudness in cut blocks, draw " + std::to_string(draw));continue; }
    if (is("ATTIC") && same.close < .99) continue;   // (a patch that does not repeat itself: nothing to compare)
    check(cut.close > .5 || std::fabs(cut.slip) < 4000, name + ": its clock runs off in cut blocks, draw " + std::to_string(draw));
    check(cut.loud > .85 && cut.loud < 1.18, name + ": another loudness in cut blocks, draw " + std::to_string(draw));
    // (RUSSOLO played live by FUGITIVE or BRICKLAYER: a note a few frames off is other noise. Their notes are compared in granola_tests)
    const bool noise = is("RUSSOLO") && (is("FUGITIVE") || is("BRICKLAYER"));
    if (!is("LYRA") && !is("ATTIC") && !noise) check(cut.close > same.close - .3, name + ": it plays otherwise in cut blocks, draw " + std::to_string(draw));
  }
}

// VAULT let go of at a bar line that falls within its group of 32: the next bar's downbeat is not begun before it.
static void downbeat() {
  Hall r;pressMomentsFrom(5);r.e.splash = false;r.e.entropy = 5;r.e.openParliament();auto &q = r.p();q.tempo = 120;r.vault->activate(true);
  if (!parliamentAddSeat(r.e, 0, PkVault, 5)) { check(false, "a VAULT seat");return; }
  r.index = q.seat[0].index;auto &a = *q.vault[size_t(r.index)];vaultBlank(a, 0, 5);vaultSeqRoll(a, VaAll, 6);
  // (four beats, a note on the first at least: the rolls are gone through until there is one)
  VaultSeqPart part;for (uint32_t k = 6; k < 200; ++k) { a.seq.length = 16;a.seq.clock = 3;a.seq.rhythmVary = a.seq.pitchVary = 0;vaultSeqPart(a.seq, 1, 0, 0, part);if (part.notes && part.note[0].at == 0) break;vaultSeqRoll(a, VaAll, k); }
  const int bar = int(44100 * 60. / 120 / vaultSeqStepsPerBeat(a.seq.clock) * 16);
  a.seq.on = true;a.playing = true;++a.revision;parliamentSync(r.e);r.e.action(Action::Play);
  static float lanes[LifebloodTracks][512];auto &u = r.vault->track(r.index);int early = 0, lost = 0;
  for (int k = 0; k < 32; ++k) {
    r.vault->hold(~0u);r.submit(PkVault);r.vault->tracks(lanes, 256);r.vault->tracks(lanes, 32 + k);
    const uint64_t was = u.notes();r.vault->hold(0);
    for (int left = bar; left > 0; left -= 256) r.vault->tracks(lanes, std::min(256, left));
    r.vault->hold(~0u);for (int j = 0; j < 4; ++j) r.vault->tracks(lanes, 256);
    const int n = int(u.notes() - was);early += n > part.notes;lost += n < part.notes;
  }
  fprintf(stderr, "VAULT: %d notes a bar, 32 bar lines: a downbeat begun early at %d, a note lost at %d\n", part.notes, early, lost);
  check(part.notes > 0 && !early && !lost, "VAULT: the notes of its bar, no more and no fewer");
}

int main(int argc, char **argv) {
  const char *q = getenv("SEED");seed = q ? strtoull(q, nullptr, 10) : 1;const std::string only = argc > 1 ? argv[1] : "";const int draws = argc > 2 ? atoi(argv[2]) : 2;
  auto want = [&](const std::string &n) { return only.empty() || n.find(only) != std::string::npos; };
  auto go = [&](const std::string &n, int kind, const Setup &s) { if (want(n)) engine(n, kind, s, draws); };
  go("TRACKER", PkTracker, nullptr);
  const char *drum[] = {"HOLOS", "BDSM", "GLEETCH", "NEURAL", "BYTEME", "MEKANOS", "MORPHINE", "THRIFTY"};
  for (int k = 0; k < DrumaticEngines; ++k) go(std::string("DRUMATIC ") + drum[k], PkDrumatic, [k](Hall &r, uint32_t d) { drumaticSetRowEngine(*r.p().drumatic, r.index, k, d); });
  // GRANOLA's sources
  using T = GranolaTrackState;auto source = [&](const std::string &n, std::function<void(T &, GranolaState &, uint32_t)> f) { go("GRANOLA " + n, PkGranola, [f](Hall &r, uint32_t d) { auto &g = *r.p().granola;auto &t = g.track[size_t(r.index)];t = T{};f(t, g, d);t.playing = true;++g.heads[size_t(r.index)];++g.revision; }); };
  source("CLOUD", [](T &t, GranolaState &, uint32_t) { t.path = "x"; });
  source("MANGLER", [](T &t, GranolaState &, uint32_t) { t.path = "x";t.mangler = true; });
  for (int e = 0; e < GranolaSynthEngines; ++e) for (int m = 0; m < 4; ++m) if (e != GeCorpus)   // (it needs samples)
    source(std::string(m == 0 ? "SYNTH " : m == 1 ? "BALLSY " : m == 2 ? "FUGITIVE " : "BRICKLAYER ") + granolaSynthEngineName(e), [e, m](T &t, GranolaState &, uint32_t d) { t.synth = true;t.syn.engine = e;granolaDrawSynthSound(t.syn, int(d % uint32_t(granolaSynthRecipes(e))), d);granolaDrawSynthLine(t.syn, d + 1);t.ballsy = m == 1;t.fugitive = m == 2;t.ballsySeed = t.fugitiveSeed = d;if (m == 3) { t.bricks = true;uint32_t s = d | 1u;granolaRandomizeBricks(t, s, 7); } });
  source("LILLIPUT", [](T &t, GranolaState &, uint32_t d) { t.lilliput = true;granolaLilDraw(t, d, -1); });
  source("WEASEL", [](T &t, GranolaState &, uint32_t d) { t.weasel = true;granolaWslDraw(t, d, -1); });
  source("HOLOS", [](T &t, GranolaState &, uint32_t d) { t.holos = true;granolaHolDraw(t, d, -1); });
  source("ATOMSMASH", [](T &t, GranolaState &, uint32_t d) { t.atom = true;granolaAtomDraw(t, -1, d); });
  source("CHOWN", [](T &t, GranolaState &, uint32_t d) { t.chown = true;granolaChownDraw(t, -1, d); });
  source("TESTY", [](T &t, GranolaState &g, uint32_t d) { t.testy = true;granolaTestyDraw(t, -1, d, g.root, g.scale);t.tstA = TinSample; });
  source("CIRCUITS", [](T &t, GranolaState &, uint32_t d) { t.circuits = true;granolaCircuitsDraw(t, -1, d); });
  source("GARDEN", [](T &t, GranolaState &, uint32_t d) { t.garden = true;granolaGardenDraw(t, -1, d); });
  source("AUDREY", [](T &t, GranolaState &, uint32_t d) { t.audrey = true;granolaAudreyDraw(t, -1, d); });
  source("KNOSSOS", [](T &t, GranolaState &, uint32_t d) { t.knossos = true;granolaKnossosDraw(t, -1, d); });
  source("THRIFTY", [](T &t, GranolaState &, uint32_t d) { t.thrifty = true;granolaThriftyDraw(t, -1, d); });
  source("LUNA", [](T &t, GranolaState &, uint32_t d) { t.luna = true;granolaLunaDraw(t, -1, d); });
  source("LYRA", [](T &t, GranolaState &, uint32_t d) { t.lyra = true;granolaLyraDraw(t, -1, d); });
  source("HUMUS", [](T &t, GranolaState &, uint32_t d) { t.humus = true;granolaHumusDraw(t, -1, d); });
  for (int e = 0; e < AeOff; ++e) go("ARSONIST " + std::to_string(e), PkArsonist, [e](Hall &r, uint32_t d) { auto &a = *r.p().arsonist;arsSetEngine(a, r.index, e, d);arsDrawSound(a, r.index, d + 1);arsDrawPart(a, a.riffSelected, r.index, d + 2);++a.revision; });
  go("ATTIC", PkAttic, nullptr);
  go("PLEXUS", PkPlexus, nullptr);
  go("UNIVERSE", PkUniverse, nullptr);
  for (int m = 0; m < vaultMachines(); ++m) go(std::string("VAULT ") + vaultMachineName(m), PkVault, [m](Hall &r, uint32_t d) { auto &a = *r.p().vault[size_t(r.index)];vaultBlank(a, m, d);vaultSeqRoll(a, VaAll, d + 1);a.seq.on = true;a.playing = true;++a.revision; });
  go("FIREFLIES", PkFireflies, nullptr);
  if (want("VAULT DOWNBEAT")) downbeat();
  if (broken) { fprintf(stderr, "%d broken, SEED=%llu\n", broken, (unsigned long long)seed);return 1; }
  fprintf(stderr, "blocks: ok\n");
}
