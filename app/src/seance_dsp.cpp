// SPDX-License-Identifier: GPL-3.0-or-later
// SEANCE's audio (seance_dsp.hpp).
#include "seance_dsp.hpp"
#include "seance_engine.hpp"
#include "seance_found.hpp"
#include "effects.hpp"
#include "fx_audio.hpp"
#include "lifeblood.hpp"
#include "studio_recorder.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <functional>
#include <map>
#include <mutex>
#include <thread>
#ifdef __linux__
#include <sys/resource.h>
#include <sys/syscall.h>
#include <unistd.h>
#endif
namespace amalthea {
namespace {
constexpr int Sr = 44100, KeepFrames = 60 * Sr;
struct FlushDenormals {
#if defined(__aarch64__)
  uint64_t previous = 0; FlushDenormals() { asm volatile("mrs %0, fpcr" : "=r"(previous)); uint64_t v = previous | (uint64_t(1) << 24); asm volatile("msr fpcr, %0" ::"r"(v)); } ~FlushDenormals() { asm volatile("msr fpcr, %0" ::"r"(previous)); }
#endif
};
void gently(int nice) {
#ifdef __linux__
  setpriority(PRIO_PROCESS, id_t(syscall(SYS_gettid)), nice);
#else
  (void)nice;
#endif
}
double now() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
struct Limiter { float g = 1; void run(float *x, int n, float *by = nullptr) { for (int i = 0; i < n; ++i) { float &l = x[i * 2], &r = x[i * 2 + 1]; if (!std::isfinite(l)) l = 0; if (!std::isfinite(r)) r = 0; const float pk = std::max(std::fabs(l), std::fabs(r)), need = pk * g > .89f ? .89f / pk : 1.f; if (need < g) g = need; else g += (1 - g) * .0002f; if (by) by[i] = g; l = std::clamp(l * g, -.98f, .98f); r = std::clamp(r * g, -.98f, .98f); } } };
void header(std::ostream &f, uint32_t frames) { auto w = [&](auto v) { f.write(reinterpret_cast<const char *>(&v), sizeof v); }; const uint32_t n = frames * 4; f.write("RIFF", 4); w(uint32_t(36 + n)); f.write("WAVEfmt ", 8); w(uint32_t(16)); w(uint16_t(1)); w(uint16_t(2)); w(uint32_t(Sr)); w(uint32_t(Sr * 4)); w(uint16_t(4)); w(uint16_t(16)); f.write("data", 4); w(n); }
std::string freeName(const std::string &folder, const std::string &stem) { std::error_code e; for (int k = 1; k < 10000; ++k) { char b[8]; std::snprintf(b, sizeof b, " %03d", k); const auto p = folder + "/" + stem + b + ".wav"; if (!std::filesystem::exists(p, e)) return p; } return {}; }
// The master effects, over all of it: REVERB and DELAY take in the whole piece, the COMPRESSOR holds what is not theirs
struct Master {
  EffectBuses buses{false}; GranolaFx seen; bool set = false; MasterCompressor comp; McUnits units; float echo = 0, space = 0;
  void take(const GranolaFx &x) {
    if (set && x == seen) return; seen = x; set = true; MasterSettings m; m.extra[8] = {{uint8_t(x.delayTime), uint8_t(x.delayFeedback), 100}}; m.extra[9] = {{uint8_t(x.reverbDecay), uint8_t(x.reverbLow), uint8_t(x.reverbHigh)}}; m.reverbSpace = {{uint8_t(x.reverbPredelay), uint8_t(x.reverbWidth), 20, 75}};
    buses.configureMaster(m); buses.setDelayColor(x.delayTone); units = McUnits(x.comp(), x.compOn, float(Sr)); }
  bool idle() const { return !set || (!seanceFxHeard(seen) && echo <= 0 && space <= 0 && comp.fade <= 0); }
  void run(float *o, int n, float *gain = nullptr, float *back = nullptr, float *room = nullptr) {   // gain: the COMPRESSOR's, a frame each; back, room: DELAY's and REVERB's returns
    const float toEcho = float(seen.delayLevel) * .01f, toSpace = float(seen.reverbLevel) * .01f; const bool d = toEcho > 0 || echo > 0, r = toSpace > 0 || space > 0; if (toEcho > 0 && echo <= 0) buses.clearDelay(); if (toSpace > 0 && space <= 0) buses.clearReverb();   // (nothing left in them from the last time)
    for (int i = 0; i < n; ++i) { float &x = o[i * 2], &y = o[i * 2 + 1]; if (!std::isfinite(x)) x = 0; if (!std::isfinite(y)) y = 0; float a = 0, b = 0, c = 0, e = 0; echo += std::clamp(toEcho - echo, -1.f / 4096, 1.f / 4096); space += std::clamp(toSpace - space, -1.f / 4096, 1.f / 4096);
      if (d) { buses.delay(x * .4f, y * .4f, a, b); a *= echo * 2.4f; b *= echo * 2.4f; } if (r) { buses.reverb(x * .7f, y * .7f, c, e); c *= space * 1.4f; e *= space * 1.4f; }
      const float g = comp.gain(std::max(std::fabs(x), std::fabs(y)), units); if (gain) gain[i] = g; if (back) { back[i * 2] = a; back[i * 2 + 1] = b; } if (room) { room[i * 2] = c; room[i * 2 + 1] = e; } x = x * g + a + c; y = y * g + b + e; }
  }
};
struct Piece { SeancePlan plan; SeanceSteer steer; int root = 0, scale = 2; bool operator==(const Piece &o) const { return plan == o.plan && steer == o.steer && root == o.root && scale == o.scale; } };
using Sounds = std::vector<std::shared_ptr<const SeanceSound>>;
// A piece's sounds, decoded or made by two threads. Those there are already are not made again: `had` keeps what a piece is still made of
struct Loader {
  std::mutex m; std::map<std::array<uint32_t, 4>, std::shared_ptr<const SeanceSound>> had;
  static std::array<uint32_t, 4> key(const SeancePick &q, const Piece &w) { return {{uint32_t(q.set), uint32_t(q.sound), q.seed, q.set < SeanceFoundSets && (seanceElectronic(q.set) || q.set >= SeanceVoiceSets) ? uint32_t(w.root * 64 + w.scale + 1) ^ w.plan.seed ^ (seanceElectronicForm(w.plan.form) ? 0x80000000u : 0u) : 0u}}; }
  // tick: called while it waits; false: never mind. Returns whether all of it is there
  bool load(const Piece &w, Sounds &out, std::atomic<int> &loaded, std::atomic<int> &toLoad, const std::function<bool()> &tick) {
    const auto want = seancePicks(w.plan, w.root, w.scale); Sounds got(want.size()); loaded = 0; toLoad = int(want.size()); std::vector<size_t> todo; { std::lock_guard<std::mutex> l(m); for (size_t k = 0; k < want.size(); ++k) { const auto f = had.find(key(want[k], w)); if (f != had.end()) { got[k] = f->second; ++loaded; } else todo.push_back(k); } }
    std::atomic<size_t> next{0}; std::atomic<int> busy{0}; std::atomic<bool> stop{false}; std::vector<std::thread> hand; for (int t = 0; t < int(std::min<size_t>(2, todo.size())); ++t) { ++busy; hand.emplace_back([&] { gently(2); FlushDenormals ftz; for (size_t i; !stop && (i = next++) < todo.size();) { const size_t k = todo[i]; auto s = seanceLoad(w.plan, want[k], w.root, w.scale); got[k] = s; if (s) { std::lock_guard<std::mutex> l(m); had[key(want[k], w)] = s; } ++loaded; } --busy; }); }
    while (busy > 0) { if (!tick()) stop = true; std::this_thread::sleep_for(std::chrono::milliseconds(6)); } for (auto &t : hand) t.join(); if (stop) return false;
    { std::lock_guard<std::mutex> l(m); for (auto i = had.begin(); i != had.end();) { bool here = false; for (const auto &s : got) here |= s == i->second; i = !here && i->second.use_count() == 1 ? had.erase(i) : std::next(i); } } got.erase(std::remove(got.begin(), got.end(), nullptr), got.end()); out = std::move(got); return true;
  }
};
bool sameMatter(const Piece &a, const Piece &b) { return a.plan.engines == b.plan.engines && a.plan.voices.empty() == b.plan.voices.empty() && a.plan.seed == b.plan.seed && a.root == b.root && a.scale == b.scale && seanceElectronicForm(a.plan.form) == seanceElectronicForm(b.plan.form) && a.plan.sets == b.plan.sets && seancePicks(a.plan, a.root, a.scale) == seancePicks(b.plan, b.root, b.scale); }
}
struct SeanceAudio::Impl {
  const char *named = nullptr, *recipe = nullptr; double namedAt = 0;   // (report()'s own)
  // the main thread's word
  std::mutex wantMutex; Piece want, after; bool follows = false, playing = false; int cursor = 0; uint32_t skips = 0; uint64_t changes = 0; std::string folder;
  std::mutex fxMutex; GranolaFx fxNext = seanceFx(); bool fxFresh = true, fileNext = true, inFile = true; Master master; Limiter bareLimit; float fxGain[512]{}, backs[1024]{}, rooms[1024]{};   // the audio thread's: the master effects as they are heard
  std::mutex newsMutex; std::string said;
  // (after, follows: the piece that comes when this one has ended, if one does)
  // the helper to the audio
  struct Mail { std::shared_ptr<const SeanceScore> score; bool full = false, now = false; }; std::mutex mailMutex; Mail mail; std::atomic<uint32_t> begun{0}; std::atomic<bool> over{false}, clear{false}, run{false}; std::atomic<int> section{-1}; std::atomic<float> at{0}, level{.8f}, space{.35f}; std::atomic<uint32_t> restarts{0};
  // SPEAKERS: each part's OUT
  std::array<std::atomic<uint8_t>, SeanceLanes> outs{}, partOuts{}; SpeakerTracks spread; float laneMix[SeanceLanes][512 * 2]{}, netParts[SeanceLanes][512]{}, gains[512]{}, netLane[LifebloodLanes][512]{}, sum[512]{}; bool netRun = false;
  std::vector<std::atomic<int16_t>> kept; std::atomic<int64_t> keptTo{0}, perfFrom{0};   // kept: what was last heard, on its way to the card
  std::atomic<uint32_t> perfs{0}, perfWish{0}, perfSaved{0}, perfBad{0}, perfSeed{0}; std::atomic<bool> sounds{false}; bool perfNew = true; int quietFor = 1 << 30; std::string whyNot; std::thread writer;   // performances, counted from 1; the one A asked for, the one saved, the one that cannot be. perfNew, quietFor: the audio thread's. whyNot: newsMutex's
  std::mutex viewMutex; SeanceState::View view; float progress = 0; std::array<float, 96> wave{}; int waveAt = 0, waveN = 0; float wavePk = 0;
  SeancePlayer player{SeanceLive}; Limiter limit; float lv = 0, on = 0, load = 0, pkL = 0, pkR = 0; int since = 0;
  std::thread helper; std::atomic<bool> quit{false}, waits{false};   // waits: PLAY was pressed, and nothing has begun
  std::atomic<int> stage{SgNone}, loaded{0}, toLoad{0}; double waitFrom = 0;   // for the screen, from PLAY to the first sound. waitFrom: the main thread's
  // serial: another piece, PLAY or STOP, counted by the main thread; seen: as far as the helper has come. Until they agree, what it says is about the piece before
  std::atomic<uint32_t> serial{0}, seen{0}; uint32_t wantSerial = 0, atSerial = 0;   // wantSerial: wantMutex's; atSerial the helper's
  const bool hosted; std::atomic<bool> open{false};   // open, in a seat: it plays, its bar has come
  explicit Impl(bool h) : kept(h ? 0 : size_t(KeepFrames) * 2), hosted(h) { for (auto &k : kept) k.store(0, std::memory_order_relaxed); }
  void tell(const std::string &s) { std::lock_guard<std::mutex> l(newsMutex); said = s; }
  // ---- what a section makes for itself, and the next piece's sounds and engines, are made beside the helper, which has the HOLDs to fill
  struct Job { std::shared_ptr<const SeanceScore> score; std::shared_ptr<std::atomic<bool>> dropped; };
  std::mutex jobMutex; std::vector<Job> jobs; std::thread smith; Piece ready; std::shared_ptr<SeanceCast> readyCast; Loader loader;   // jobMutex's: jobs, ready, readyCast
  void forge() {
    while (!quit) {
      Job j; { std::lock_guard<std::mutex> l(jobMutex); while (!jobs.empty() && *jobs.front().dropped) jobs.erase(jobs.begin()); if (!jobs.empty()) { j = jobs.front(); jobs.erase(jobs.begin()); } }
      if (j.score) { FlushDenormals ftz; for (int k : j.score->wanted()) { if (quit || *j.dropped) break; j.score->make(k); } continue; }
      Piece n; bool any; { std::lock_guard<std::mutex> l(wantMutex); n = after; any = follows; } bool have; { std::lock_guard<std::mutex> l(jobMutex); if (!any) readyCast.reset(); have = readyCast && sameMatter(ready, n); }
      if (any && !have) { Sounds s; std::atomic<int> a{0}, b{0}; if (loader.load(n, s, a, b, [&] { std::lock_guard<std::mutex> l(jobMutex); return !quit && jobs.empty(); }) && !s.empty()) { auto c = SeanceCast::make(n.plan, n.root, n.scale, s); std::lock_guard<std::mutex> l(jobMutex); ready = n; readyCast = c; } }
      nap();
    }
  }
  // ---- the piece, section by section
  void help() {
    gently(-5); smith = std::thread([this] { forge(); }); std::shared_ptr<SeanceCast> cast; std::vector<std::shared_ptr<SeanceCast>> old; std::vector<std::shared_ptr<const SeanceScore>> past; std::shared_ptr<std::atomic<bool>> asked; Piece built, scored; int scoredSection = -2; bool wasPlaying = false, landing = false; int landed = 0;   // landing: a section (landed) was jumped to and has not begun, some of its sounds still being made
    uint32_t sawSkips = 0, sawBegun = 0, sawRestart = 0; int current = -1, carried = -1, scoredLeads = -1; bool primed = false; int primedFrom = -1;   // carried: the section whose bed has come in under the one that plays. asked: the last section ordered, not begun yet
    bool first = true, swept = hosted;
    while (!quit.load(std::memory_order_acquire)) {
      Piece w; bool play; int from; uint32_t skip; std::string where; { std::lock_guard<std::mutex> l(wantMutex); w = want; play = hosted ? open.load(std::memory_order_acquire) : playing; from = cursor; skip = skips; atSerial = wantSerial; where = folder; }
      if (first) { sawSkips = skip; first = false; } if (!swept && !where.empty()) { swept = true; std::error_code e; for (const char *n : {"/.seance-piece", "/.seance-speakers", "/.seance-piece-2", "/.seance-speakers-2"}) std::filesystem::remove(where + n, e); }   // (rendered pieces, up to build 293: left by a power cut)
      player.tend(); old.erase(std::remove_if(old.begin(), old.end(), [&](const std::shared_ptr<SeanceCast> &c) { return c != cast && c.use_count() == 1; }), old.end()); past.erase(std::remove_if(past.begin(), past.end(), [](const std::shared_ptr<const SeanceScore> &c) { return c.use_count() == 1; }), past.end());   // (nothing is let go on the audio thread)
      const uint32_t again = restarts.load(); if (again != sawRestart) { sawRestart = again; primed = false; current = -1; wasPlaying = false; scoredSection = -2; std::lock_guard<std::mutex> l(mailMutex); mail = {}; }
      if (w.plan.sections.empty()) { nap(); continue; } const int many = int(w.plan.sections.size()); from = std::clamp(from, 0, many - 1);
      seen = atSerial; if (!play) waits = false; else if (!wasPlaying && !primed) waits = true;
      // the piece's sounds and engines, made as soon as it is known: PLAY then begins at once
      if (!cast || !sameMatter(built, w)) {
        std::shared_ptr<SeanceCast> c; { std::lock_guard<std::mutex> l(jobMutex); if (readyCast && sameMatter(ready, w)) c = std::move(readyCast); readyCast.reset(); }
        if (!c) { Sounds s; stage = SgSounds; if (!loader.load(w, s, loaded, toLoad, [&] { player.tend(); if (quit) return false; std::lock_guard<std::mutex> l(wantMutex); return wantSerial == atSerial || sameMatter(want, w); })) { stage = SgNone; continue; } if (s.empty()) { stage = SgNone; tell("NO SOUNDS"); nap(); continue; } stage = SgEngines; c = SeanceCast::make(w.plan, w.root, w.scale, s); stage = SgNone; }
        cast = c; old.push_back(cast); built = w; scoredSection = -2; primed = false; }
      if (const uint32_t b = begun.load(std::memory_order_acquire); b != sawBegun) { sawBegun = b; if (section.load(std::memory_order_relaxed) == landed) landing = false; waits = false; stage = SgNone; asked.reset(); current = section.load(std::memory_order_relaxed); carried = scoredLeads; scoredSection = -2; if (primed) { primed = false; wasPlaying = true; } }
      if (waits && !past.empty() && asked && toLoad.load() > 0) loaded = toLoad.load() - past.back()->firstLeft.load();
      auto write = [&](int to, bool jump) { auto s = std::make_shared<SeanceScore>(); s->cast = cast; s->section = to; s->join = w.plan.sections[size_t(to)].join; s->seconds = seanceSeconds(w.plan.sections[size_t(to)], w.steer); s->seed = w.plan.seed;
        auto p = w.plan; SeanceEntry entry{jump || carried != to}; entry.root = w.root; entry.scale = w.scale; s->leads = to + 1 >= many ? -1 : to + 1; SeanceOwns own; s->events = seanceCompose(p, to, w.steer, cast->sound, entry, &own); s->bring(std::move(own)); if (asked) *asked = true; asked = std::make_shared<std::atomic<bool>>(false);
        if (jump) { toLoad = s->firstLeft.load(); loaded = 0; stage = toLoad > 0 ? SgSounds : SgNone; } past.push_back(s); if (s->owns()) { std::lock_guard<std::mutex> l(jobMutex); jobs.push_back({s, asked}); } { std::lock_guard<std::mutex> l(mailMutex); mail.score = s; mail.full = true; mail.now = jump || (mail.now && scoredSection == to); } scoredSection = to; scored = w; scoredLeads = s->leads; };
      // in a seat: where it will begin is there before PLAY, so that it begins with the bar
      if (hosted && !play) { wasPlaying = false; sawSkips = skip; if (!primed || primedFrom != from || !(scored == w)) { write(from, true); primed = true; primedFrom = from; } nap(); continue; }
      if (primed) { nap(); continue; }   // (the audio takes it now)
      if (!play) { if (wasPlaying) { wasPlaying = false; std::lock_guard<std::mutex> l(mailMutex); mail.full = false; } sawSkips = skip; nap(); continue; }
      const bool jump = !wasPlaying || skip != sawSkips; wasPlaying = true; int to = jump ? from : landing ? std::min(landed, many - 1) : current + 1;
      if (hosted && to >= many) to = 0;   // (a seat goes round)
      if (to >= many) { over = true; nap(); continue; } over = false;
      if (jump || to != scoredSection || !(scored == w)) {   // (what the hand has moved since is in the next section)
        sawSkips = skip; write(to, jump || landing); if (jump) { landing = true; landed = to; }
      }
      nap();
    }
    if (smith.joinable()) smith.join();
  }
  int waitsAt() { std::lock_guard<std::mutex> l(wantMutex); return cursor; }
  static void nap() { std::this_thread::sleep_for(std::chrono::milliseconds(12)); }
  // ---- a performance, from PLAY until STOP or its end has died away, goes to a hidden file as it is heard. A has it saved: the file gets
  // its name once the performance is over. Unsaved, it goes with the next PLAY, or when SEANCE is left
  void scribe() {
    gently(5); std::ofstream f; std::string where, path, name; uint32_t at = 0; int64_t from = 0, done = 0; bool swept = false, open_ = false, over_ = true, kept_ = true; std::vector<int16_t> b(size_t(4096) * 2); std::vector<std::string> credits;   // credits: whose sounds are in it, if any were found
    const auto fail = [&](const char *why) { if (f.is_open()) f.close(); std::error_code e; if (!path.empty()) std::filesystem::remove(path, e); path.clear(); open_ = false; over_ = true; { std::lock_guard<std::mutex> l(newsMutex); whyNot = why; } perfBad = at; };
    const auto drain = [&](int64_t to) {
      if (!open_) return; if (to - done > KeepFrames - Sr) { fail("NOT SAVED: SD CARD TOO SLOW"); return; }
      while (done < to) { const int n = int(std::min<int64_t>(4096, to - done)); for (int i = 0; i < n * 2; ++i) b[size_t(i)] = kept[size_t((done + i / 2) % KeepFrames) * 2 + size_t(i & 1)].load(std::memory_order_relaxed); if (!f.write(reinterpret_cast<const char *>(b.data()), n * 4)) { fail("NOT SAVED: SD CARD FULL OR GONE"); return; } done += n; } };
    const auto finish = [&] {   // nothing more comes
      if (!open_) return; f.seekp(0); header(f, uint32_t(done - from)); f.close(); open_ = false; over_ = true; if (!f) fail("NOT SAVED: SD CARD FULL OR GONE"); };
    const auto settle = [&](bool last) {   // over: named if it was asked for, removed if it can no longer be
      if (over_ && !kept_ && perfBad != at && perfWish == at) {
        if (done - from < Sr / 2) { kept_ = true; tell("NOTHING TO SAVE"); } else { std::error_code e; const std::string to = freeName(where, name); if (!to.empty()) std::filesystem::rename(path, to, e); if (to.empty() || e) fail("NOT SAVED"); else { if (!credits.empty()) { std::ofstream t(std::filesystem::path(to).replace_extension(".txt"), std::ios::trunc); for (const auto &c : credits) t << c << '\n'; } path.clear(); kept_ = true; perfSaved = at; tell("SAVED " + std::filesystem::path(to).stem().string()); } } }
      if (over_ && !kept_ && perfBad == at && perfWish == at) { kept_ = true; std::string why; { std::lock_guard<std::mutex> l(newsMutex); why = whyNot; } tell(why); }
      if (last && !path.empty()) { std::error_code e; std::filesystem::remove(path, e); path.clear(); } };
    for (bool through = false; !through;) {
      const bool last = quit.load(std::memory_order_acquire); const bool ended = last || !sounds.load(std::memory_order_acquire); const int64_t to = keptTo.load(std::memory_order_acquire); const uint32_t n = perfs.load(std::memory_order_acquire);   // (in this order: what is in `to` of another performance has been counted)
      if (!swept) { std::string w; { std::lock_guard<std::mutex> l(wantMutex); w = folder; } if (!w.empty()) { swept = true; std::error_code e; std::filesystem::remove(w + "/.seance-live", e); } }   // (left by a power cut)
      if (n != at) {
        const int64_t start = perfFrom.load(std::memory_order_acquire); drain(start); finish(); settle(true);
        Piece w; { std::lock_guard<std::mutex> l(wantMutex); w = want; where = folder; } at = n; perfSeed = w.plan.seed; from = done = start; over_ = kept_ = false; name = std::string("SEANCE ") + seanceFormName(w.plan.form) + " " + seanceSetNames(w.plan, " "); credits.clear(); for (const auto &q : w.plan.found) if (const auto o = seance_make::foundStore().named(q.id)) credits.push_back(seance_make::foundCredit(*o));
        if (where.empty()) fail("NOT SAVED: NO SD CARD"); else { std::error_code e; std::filesystem::create_directories(where, e); path = where + "/.seance-live"; f.clear(); f.open(path, std::ios::binary | std::ios::trunc); if (f) { header(f, 0); open_ = true; } else fail("NOT SAVED: SD CARD FULL OR GONE"); }
      } else { drain(to); if (ended) finish(); settle(last); through = last; }
      if (!last) std::this_thread::sleep_for(std::chrono::milliseconds(40));
    }
  }
};
SeanceAudio::SeanceAudio() = default;
SeanceAudio::~SeanceAudio() { activate(false); }
void SeanceAudio::activate(bool on) {
  if (on == active()) return;
  if (on) { impl = std::make_unique<Impl>(hosted); auto *i = impl.get(); i->helper = std::thread([i] { i->help(); }); if (!hosted) i->writer = std::thread([i] { i->scribe(); }); enabled.store(true, std::memory_order_release); return; }
  // (the audio thread may be inside: it says when it is out)
  enabled.store(false); while (busy.load()) std::this_thread::yield(); impl->quit = true; if (impl->helper.joinable()) impl->helper.join(); if (impl->writer.joinable()) impl->writer.join(); impl.reset();
}
void SeanceAudio::restart() { if (!impl) return; impl->clear = true; impl->restarts.fetch_add(1); }
void SeanceAudio::folder(const std::string &p) { if (!impl) return; std::lock_guard<std::mutex> l(impl->wantMutex); impl->folder = p; }
void SeanceAudio::submit(const SeanceState &s) {
  if (!impl) return; auto &I = *impl; const uint16_t present = speakerPresent(); const auto lanes = seanceLaneOuts(s, present);
  I.level.store(s.level, std::memory_order_relaxed); I.space.store(s.steer.room, std::memory_order_relaxed); I.run.store(s.playing, std::memory_order_release); { std::lock_guard<std::mutex> l(I.fxMutex); if (!(I.fxNext == s.fx) || I.fileNext != s.fxInFile) { I.fxNext = s.fx; I.fileNext = s.fxInFile; I.fxFresh = true; } } std::lock_guard<std::mutex> l(I.wantMutex); if (s.playing && !I.playing) I.over = false; { Piece p{s.plan, s.steer, s.root, s.scale}; if (s.playing != I.playing || !(p == I.want)) I.serial = ++I.wantSerial; I.want = std::move(p); } I.playing = s.playing; I.follows = s.goesOn && s.next && !hosted; if (I.follows) I.after = Piece{*s.next, s.steer, s.root, s.scale}; for (int k = 0; k < SeanceLanes; ++k) { I.outs[size_t(k)].store(lanes[size_t(k)], std::memory_order_relaxed); I.partOuts[size_t(k)].store(k < SeanceOuts ? seancePartOut(s, k, present) : uint8_t(0), std::memory_order_relaxed); } if (I.skips != s.skips) { I.skips = s.skips; I.cursor = s.skipTo; } else if (!s.playing) I.cursor = s.section;
}
void SeanceAudio::report(SeanceState &s) {
  if (!impl) return; auto &I = *impl; { std::lock_guard<std::mutex> l(I.viewMutex); s.view = I.view; } auto &v = s.view; v.section = std::max(0, I.section.load()); v.at = I.at.load(); const bool fresh = I.seen.load() == I.serial.load();
  { const uint32_t n = I.perfs.load(); v.keeping = hosted || !n ? 0 : I.perfSaved == n ? (I.perfSeed == s.plan.seed ? 2 : 0) : I.perfWish == n && I.perfBad != n ? 1 : 0; } v.stage = fresh ? I.stage.load() : int(SgNone); v.loaded = I.loaded.load(); v.toLoad = I.toLoad.load(); v.waiting = s.playing && !hosted && (!fresh || I.waits.load()); if (!v.waiting) I.waitFrom = 0; else if (I.waitFrom == 0) I.waitFrom = now(); v.waited = v.waiting ? float(now() - I.waitFrom) : 0;
  // one engine and its recipe to be named: the loudest, for some seconds at least, so that it can be read
  if (!s.playing || v.waiting) I.named = I.recipe = nullptr; else {
    const char *best = nullptr, *with = nullptr; float most = 0; bool still = false; auto one = [&](const char *by, const char *recipe, float loud) { if (!by || !recipe) return; still |= by == I.named && recipe == I.recipe; if (loud > most) { most = loud; best = by; with = recipe; } };
    for (size_t k = 0; k < v.by.size(); ++k) one(v.by[k], v.recipe[k], v.meter[k]);
    const double since = now() - I.namedAt; if (best && (best != I.named || with != I.recipe) && (!I.named || since > (still ? 6 : 2.5))) { I.named = best; I.recipe = with; I.namedAt = now(); } else if (!best && since > 4) I.named = I.recipe = nullptr;
  }
  v.engine = I.named; v.sounds = I.recipe;
  if (v.waiting) { v.section = std::clamp(I.waitsAt(), 0, std::max(0, int(s.plan.sections.size()) - 1)); v.at = 0; }   // (where it will begin, not where the last piece ended)
  if (s.playing && I.over.load() && I.at.load() + .05f >= s.view.seconds) { s.playing = false; I.run = false; I.over = false; s.section = 0; s.view.ended = true; ++s.revision; }
}
int SeanceAudio::keep() {
  if (!impl || hosted) return SkNothing; auto &I = *impl; const uint32_t n = I.perfs.load(std::memory_order_acquire); if (!n) return SkNothing; if (I.perfSaved == n) return SkSaved;
  if (I.perfBad == n) { std::string why; { std::lock_guard<std::mutex> l(I.newsMutex); why = I.whyNot; } I.tell(why); return SkNow; }
  I.perfWish = n; return I.sounds.load(std::memory_order_acquire) ? SkWhenOver : SkNow;
}
std::string SeanceAudio::news() { if (!impl) return {}; std::lock_guard<std::mutex> l(impl->newsMutex); std::string s; s.swap(impl->said); return s; }
// LIFEBLOOD asks for the parts: each with its share of the ROOM, at LEVEL. They add up to the piece as it plays without it.
void SeanceAudio::apart(float (*to)[512], int frames) {
  auto &I = *impl; float *lanes[SeanceLanes]; for (int k = 0; k < SeanceLanes; ++k) lanes[k] = I.netParts[k]; std::fill(&I.netParts[0][0], &I.netParts[0][0] + sizeof I.netParts / sizeof(float), 0.f); I.player.render(I.sum, frames, I.netRun, lanes); const auto *s = I.player.playing(); const int engines = s && s->cast ? int(s->cast->player.size()) : 0;
  for (int k = 0; k < SeanceOuts; ++k) std::fill(to[k], to[k] + frames * 2, 0.f); for (int k = 0; k < SeanceLanes; ++k) { float *const x = to[k <= engines ? k : 0]; for (int i = 0; i < frames * 2; ++i) x[i] += I.netParts[k][i]; }   // (LIFEBLOOD has an input a part)
  const float want = I.level.load(std::memory_order_relaxed); for (int i = 0; i < frames; ++i) { I.lv += std::clamp(want - I.lv, -1.f / 2048, 1.f / 2048); const float g = I.lv * I.lv * 1.5625f; for (int k = 0; k < SeanceOuts; ++k) for (int c = 0; c < 2; ++c) { float &x = to[k][i * 2 + c]; x = std::isfinite(x) ? x * g : 0; } }
}
bool SeanceAudio::render(float *o, int frames, float *chans, float *sends) {
  struct In { std::atomic<bool> &b; explicit In(std::atomic<bool> &q) : b(q) { b.store(true); } ~In() { b.store(false, std::memory_order_release); } } in(busy);
  if (!enabled.load(std::memory_order_seq_cst)) { std::fill(o, o + frames * 2, 0.f); if (sends) std::fill(sends, sends + frames * 2, 0.f); return false; } FlushDenormals ftz; auto &I = *impl; const double t0 = now();
  if (I.clear.exchange(false, std::memory_order_acq_rel)) { I.player.quiet(); I.at = 0; I.perfNew = true; }
  const bool run = I.run.load(std::memory_order_acquire) && gateOpen.load(std::memory_order_relaxed); bool heard = false; I.open.store(run, std::memory_order_release);
  FxAudio *const net = hosted || frames > 256 ? nullptr : network.load(std::memory_order_acquire); const int tracks = net ? int(SeanceOuts) : int(SeanceLanes);
  uint8_t outs[SeanceLanes]; for (int k = 0; k < SeanceLanes; ++k) outs[k] = (net ? I.partOuts : I.outs)[size_t(k)].load(std::memory_order_relaxed);
  const uint16_t present = speakerPresent(); const bool many = chans && frames <= 512 && SpeakerTracks::spreads(outs, tracks, present); bool laned = true;
  float *lanes[SeanceLanes]; for (int k = 0; k < SeanceLanes; ++k) { lanes[k] = net ? I.netLane[k % LifebloodLanes] : I.laneMix[k]; if (many) std::fill(lanes[k], lanes[k] + frames * 2, 0.f); }
  {
    if (run && I.on <= 0) I.perfNew = true;   // (PLAY: a performance begins with its first section)
    if (run && I.mailMutex.try_lock()) { if (I.mail.full && (I.mail.now || I.player.ended()) && I.mail.score->firstLeft.load(std::memory_order_acquire) <= 0) { if (I.mail.now) I.player.letGo(.5f); I.player.begin(I.mail.score); I.mail.full = I.mail.now = false; I.section.store(I.player.playing()->section, std::memory_order_relaxed); if (I.perfNew && !hosted) { I.perfNew = false; I.perfFrom.store(I.keptTo.load(std::memory_order_relaxed), std::memory_order_release); I.perfs.fetch_add(1, std::memory_order_release); } I.begun.fetch_add(1, std::memory_order_release); } I.mailMutex.unlock(); }
    if (!run && I.on > 0) I.player.letGo(3); I.on = run ? 1.f : 0.f; I.player.strain(I.load); const float space = I.space.load(std::memory_order_relaxed); I.player.space(hosted ? 0.f : space); if (net) { I.netRun = run; if (!many) net->render(o, frames); else if (!net->render(o, frames, I.netLane, LifebloodLanes)) laned = false; heard = true; } else heard = I.player.render(o, frames, run, many ? lanes : nullptr, sends); if (sends) for (int i = 0; i < frames * 2; ++i) sends[i] *= std::isfinite(sends[i]) ? space : 0.f; if (run && I.player.playing()) I.at = float(I.player.at());   // (STOP: what sounds dies away)
  }
  const float want = I.level.load(std::memory_order_relaxed); if (!net) for (int i = 0; i < frames; ++i) { I.lv += std::clamp(want - I.lv, -1.f / 2048, 1.f / 2048); const float g = I.lv * I.lv * 1.5625f; o[i * 2] *= g; o[i * 2 + 1] *= g; if (many) I.gains[i] = g; if (sends) { sends[i * 2] *= g; sends[i * 2 + 1] *= g; } }
  if (!hosted && I.fxMutex.try_lock()) { if (I.fxFresh) { I.master.take(I.fxNext); I.inFile = I.fileNext; I.fxFresh = false; } I.fxMutex.unlock(); }
  const bool fx = !hosted && !I.master.idle(), keeps = !hosted && (run || I.quietFor < Sr);   // (after STOP: until a second of silence)
  if (many && net) std::fill(I.gains, I.gains + frames, 1.f); int64_t to = I.keptTo.load(std::memory_order_relaxed); const auto keep_ = [&](const float *x, int n) { for (int i = 0; i < n * 2; ++i) I.kept[size_t((to + i / 2) % KeepFrames) * 2 + size_t(i & 1)].store(int16_t(x[i] * 32767), std::memory_order_relaxed); to += n; };
  for (int at = 0; at < frames; at += 256) {   // the master effects, then the limiter; what A keeps is taken after them, or before
    const int n = std::min(256, frames - at); float *const x = o + at * 2; if (fx && keeps && !I.inFile) { float bare[512]; std::copy(x, x + n * 2, bare); I.bareLimit.run(bare, n); keep_(bare, n); }
    if (fx) { I.master.run(x, n, many ? I.fxGain + at : nullptr, many ? I.backs + at * 2 : nullptr, many ? I.rooms + at * 2 : nullptr); if (many) for (int i = at; i < at + n; ++i) I.gains[i] *= I.fxGain[i]; } I.limit.run(x, n); if (keeps && !(fx && !I.inFile)) keep_(x, n); }
  if (keeps) I.keptTo.store(to, std::memory_order_release);
  if (run) I.quietFor = 0; else { float pk = 0; for (int i = 0; i < frames * 2; ++i) pk = std::max(pk, std::fabs(o[i])); I.quietFor = pk > .0002f && keeps ? 0 : std::min(1 << 30, I.quietFor + frames); }
  I.sounds.store(!hosted && I.quietFor < Sr, std::memory_order_release);
  if (many) { SpeakerTracks::Block b; b.frames = frames; b.tracks = tracks; b.lane = lanes; b.dry = I.gains; b.out = outs; float sent[SeanceLanes]; if (fx) { for (int k = 0; k < b.tracks; ++k) sent[k] = SpeakerTracks::sent(lanes[k], frames, 1); b.delay = I.backs; b.reverb = I.rooms; b.delaySent = b.reverbSent = sent; b.delayTail = granolaDelayTail(I.master.seen); b.reverbTail = granolaReverbTail(I.master.seen); } if (laned) I.spread.mix(b, chans, present); else for (int i = 0; i < frames; ++i) { chans[i * SpeakerChannels] += o[i * 2]; chans[i * SpeakerChannels + 1] += o[i * 2 + 1]; } }   // (a network giving no lanes yet: its mix on 1-2)
  for (int i = 0; i < frames; ++i) { const float l = std::fabs(o[i * 2]), r = std::fabs(o[i * 2 + 1]); I.pkL = std::max(I.pkL, l); I.pkR = std::max(I.pkR, r); I.wavePk = std::max({I.wavePk, l, r}); if (++I.waveN >= 2205) { I.waveN = 0; I.wave[size_t(I.waveAt)] = I.wavePk; I.waveAt = (I.waveAt + 1) % 96; I.wavePk = 0; } }
  if ((I.since += frames) >= 1470 && I.viewMutex.try_lock()) { I.since = 0; auto &v = I.view; v.say.fill(nullptr); v.by.fill(nullptr); v.recipe.fill(nullptr); v.meter.fill(0); { I.player.sounding(v.say.data(), v.meter.data(), int(v.say.size()), v.by.data(), v.recipe.data()); if (I.player.playing()) v.seconds = I.player.playing()->seconds; } for (int k = 0; k < 96; ++k) v.wave[size_t(k)] = I.wave[size_t((I.waveAt + k) % 96)]; v.left = I.pkL; v.right = I.pkR; v.ready = heard; I.pkL *= .6f; I.pkR *= .6f; I.viewMutex.unlock(); }
  I.load += (float((now() - t0) * Sr / frames) - I.load) * .05f; if (auto *rec = recorder.load(std::memory_order_acquire)) { const float *stems[StudioStemSlots]{}; rec->block(o, frames, stems, run); } return many;
}
} // namespace amalthea
