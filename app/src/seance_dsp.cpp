// SPDX-License-Identifier: GPL-3.0-or-later
// SEANCE's audio (seance_dsp.hpp).
#include "seance_dsp.hpp"
#include "seance_engine.hpp"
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
constexpr int Sr = 44100, KeepFrames = 60 * Sr, FileRing = 1 << 17;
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
  static std::array<uint32_t, 4> key(const SeancePick &q, const Piece &w) { return {{uint32_t(q.set), uint32_t(q.sound), q.seed, seanceElectronic(q.set) || q.set >= SeanceVoiceSets ? uint32_t(w.root * 64 + w.scale + 1) ^ w.plan.seed ^ (seanceElectronicForm(w.plan.form) ? 0x80000000u : 0u) : 0u}}; }
  // tick: called while it waits; false: never mind. Returns whether all of it is there
  bool load(const Piece &w, Sounds &out, std::atomic<int> &loaded, std::atomic<int> &toLoad, const std::function<bool()> &tick) {
    const auto want = seancePicks(w.plan, w.root, w.scale); Sounds got(want.size()); loaded = 0; toLoad = int(want.size()); std::vector<size_t> todo; { std::lock_guard<std::mutex> l(m); for (size_t k = 0; k < want.size(); ++k) { const auto f = had.find(key(want[k], w)); if (f != had.end()) { got[k] = f->second; ++loaded; } else todo.push_back(k); } }
    std::atomic<size_t> next{0}; std::atomic<int> busy{0}; std::atomic<bool> stop{false}; std::vector<std::thread> hand; for (int t = 0; t < int(std::min<size_t>(2, todo.size())); ++t) { ++busy; hand.emplace_back([&] { gently(2); FlushDenormals ftz; for (size_t i; !stop && (i = next++) < todo.size();) { const size_t k = todo[i]; auto s = seanceLoad(w.plan, want[k], w.root, w.scale); got[k] = s; if (s) { std::lock_guard<std::mutex> l(m); had[key(want[k], w)] = s; } ++loaded; } --busy; }); }
    while (busy > 0) { if (!tick()) stop = true; std::this_thread::sleep_for(std::chrono::milliseconds(6)); } for (auto &t : hand) t.join(); if (stop) return false;
    { std::lock_guard<std::mutex> l(m); for (auto i = had.begin(); i != had.end();) { bool here = false; for (const auto &s : got) here |= s == i->second; i = !here && i->second.use_count() == 1 ? had.erase(i) : std::next(i); } } got.erase(std::remove(got.begin(), got.end(), nullptr), got.end()); out = std::move(got); return true;
  }
};
bool sameMatter(const Piece &a, const Piece &b) { return a.plan.engines == b.plan.engines && a.plan.voices.empty() == b.plan.voices.empty() && a.plan.seed == b.plan.seed && a.root == b.root && a.scale == b.scale && seanceElectronicForm(a.plan.form) == seanceElectronicForm(b.plan.form) && a.plan.sets == b.plan.sets && seancePicks(a.plan, a.root, a.scale) == seancePicks(b.plan, b.root, b.scale); }
// every sound a section makes for itself, by two threads
void makeAll(const SeanceScore &s, const std::atomic<bool> &stop) { const auto want = s.wanted(); std::atomic<size_t> next{0}; auto work = [&] { gently(5); FlushDenormals ftz; for (size_t i; !stop && (i = next++) < want.size();) s.make(want[i]); }; std::thread other; if (want.size() > 1) other = std::thread(work); work(); if (other.joinable()) other.join(); }
// A piece worked out into a file: the one that plays, or the one after it
struct Take {
  Piece piece; bool apart = false; std::string unsaved, partsPath, path; std::atomic<int64_t> frames{0}; std::atomic<bool> done{false}, failed{false}, making{false}, stop{false}; std::atomic<float> total{1}; std::atomic<int> stage{SgNone}, loaded{0}, toLoad{0}; double from = 0;   // unsaved: the hidden file the piece is in
  std::mutex m; std::vector<int64_t> starts; std::shared_ptr<const std::vector<SeanceMark>> marks; std::array<const char *, 6> saying{}, by{}, recipe{}; std::array<float, 6> loud{}; std::thread maker;   // m: guards starts, path, marks, saying
  void end() { stop = true; if (maker.joinable()) maker.join(); making = false; std::error_code e; for (auto *p : {&unsaved, &partsPath}) if (!p->empty()) { std::filesystem::remove(*p, e); p->clear(); } }
};
}
// What RENDERED adds. LIVE is one hand; this is as many as the piece can use, and time to place them:
//   what a section lies on is divided: an octave below, another place in the same sound opposite, and its air above, each rising in its own time
//   a second strand, composed as the first was but from other seeds, put into the gaps the first one leaves, on the other side and farther off
//   strokes are led into, doubled below, scattered, rung on another sound, or burst into splinters that cross from one side to the other
//   long grains travel, engines have shadows, effects lie over effects, and each section is carried into the next
std::vector<SeanceEvent> seanceLayers(const SeancePlan &p, int k, const SeanceSteer &q, const std::vector<std::shared_ptr<const SeanceSound>> &all, const SeanceEntry &entry, SeanceOwns *own) {
  auto out = seanceCompose(p, k, q, all, entry, own); if (k < 0 || k >= int(p.sections.size()) || all.empty()) return out; const auto &s = p.sections[size_t(k)]; if (s.part == KpSource || seanceProcess(s.part)) return out;   // (a process has its layers already)
  const bool sparse = s.part == KpBare || s.part == KpVoid || s.part == KpSolo || p.manner == MnLowercase, last = k + 1 == int(p.sections.size()); const double T = seanceSeconds(s, q); const auto first = out;
  uint32_t seed = s.seed * 2654435761u + 97u; if (!seed) seed = 97u; auto u = [&](float a, float b) { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; return a + (b - a) * float(seed >> 8) / 16777216.f; }; auto below = [&](int n) { return std::min(n - 1, int(u(0, float(n)))); };
  auto real = [&](int n) { return n >= 0 && n < int(all.size()); }; auto len = [&](int n) { return real(n) ? float(all[size_t(n)]->frames) / Sr : 12.f; }; std::vector<int> held, any; for (int n = 0; n < int(all.size()); ++n) { any.push_back(n); if (all[size_t(n)]->held()) held.push_back(n); } if (held.empty()) held = any;
  auto add = [&](SeanceEvent n) { if (n.at < 0 || n.seconds < .02f) return; n.struck = n.bed = false; n.seed = uint32_t(u(1, 2e9f)) | 1u; n.in = std::min(n.in, n.seconds * .95f); n.out = std::min(n.out, n.seconds * .95f); n.pan = std::clamp(n.pan, -1.f, 1.f); out.push_back(n); };
  int turn = below(4), beds = 0, given = 0; const int most = int(T / 7 * double(q.effects) * 2);   // (how many sounds more may have an effect)
  auto treat = [&](SeanceEvent &n, float chance) { if (given >= most || n.fx || u(0, 1) >= chance * q.effects * 2) return; ++given; n.fx = 1 + below(SeanceEffects - 1); n.much = u(.3f, .75f); };
  // splinters of everything there is, from one side to the other
  auto splinters = [&](double at, float over, int many, float gain, float toward, bool closing) { for (int n = 0; n < many; ++n) { const float x = float(n) / float(many), t = closing ? std::sqrt(x) : x * x; SeanceEvent e; e.at = at + double(over * std::clamp(t + u(-.03f, .03f), 0.f, 1.f)); e.sound = any[size_t(below(int(any.size())))]; e.start = u(0, all[size_t(e.sound)]->held() ? .6f : .15f); e.rate = u(0, 1) < .25f ? .5f : 1.f; e.back = u(0, 1) < .2f; e.seconds = std::min(u(.03f, .28f), len(e.sound) * (1 - e.start) / e.rate); e.in = .002f; e.out = std::min(.04f, e.seconds * .5f); e.gain = gain - 9 * (closing ? 1 - x : x) - u(0, 4); e.pan = toward * (2 * x - 1) + u(-.15f, .15f); if (u(0, 1) < .35f) e.dark = e.light = 900 * std::exp2(u(0, 3)); e.room = .08f; e.say = "SPLINTERS"; add(e); } };
  for (const auto &e : first) {
    if (e.voice == KvWorld) continue; SeanceEvent n = e; n.fx = SxNone;
    if (e.bed) {
      if (beds++ >= 2 || e.seconds < 8) continue;
      n.gain = e.gain - (sparse ? 8 : 4); n.at = e.at + u(1.5f, 5); n.seconds = std::max(6.f, e.seconds - 6); n.in = std::max(e.in, 5.f); n.out = std::min(std::max(e.out, 4.f), n.seconds * .5f); n.rate = e.rate * .5f; n.pan = e.pan > 0 ? -.65f : .65f; n.room = .35f; n.dark *= .8f; n.light *= .8f; add(n);
      n.gain = e.gain - (sparse ? 10 : 5); n.rate = e.rate; n.sound = real(e.sound) ? held[size_t(below(int(held.size())))] : e.sound; n.start = u(.05f, .5f); n.end = std::min(1.f, n.start + u(.1f, .4f)); n.pan = -n.pan; n.dark = std::max(1200.f, e.dark * 1.3f); n.light = std::max(1200.f, e.light * 1.5f); n.at = e.at + e.seconds * u(.15f, .3f); n.seconds = std::max(6.f, e.seconds * u(.45f, .7f)); n.in = n.seconds * .5f; n.out = n.seconds * .45f; n.say = "DIVIDED"; add(n);
      if (u(0, 1) < .75f) { n.voice = KvHold; n.rate = 2; n.thin = u(1200, 3000); n.dark = n.light = 14000; n.breath = u(0, 1) < .5f ? .8f : 0.f; n.tones = n.breath > 0 ? 0.f : .8f; n.gain = e.gain - (sparse ? 13 : 8); n.pan = u(-.9f, .9f); n.at = e.at + e.seconds * u(.3f, .5f); n.seconds = std::max(6.f, e.seconds * u(.3f, .5f)); n.in = n.seconds * .55f; n.out = n.seconds * .4f; n.room = .5f; n.say = "ITS AIR"; add(n); }
      continue;
    }
    if (e.voice == KvPhrase) { if (u(0, 1) < .7f) { n.voice = KvCloud; n.sound = SeanceHeard + e.engine; n.at = e.at + u(2, 4); n.seconds = u(6, 13); n.start = .5f; n.end = 1; n.gain -= 6; n.in = 1.5f; n.out = n.seconds * .7f; n.grain = u(.05f, .25f); n.many = u(8, 16); n.rate = u(0, 1) < .4f ? .5f : 1.f; n.room = .4f; n.pan = e.pan > 0 ? -.7f : .7f; n.say = "ITS SHADOW"; treat(n, .3f); add(n); } continue; }
    if (e.voice == KvCloud && e.seconds > 4 && !sparse) { const float side = u(0, 1) < .5f ? -.9f : .9f; n.gain -= 3; n.pan = side; n.in = std::max(.05f, e.seconds * .08f); n.out = e.seconds * .8f; add(n); n.pan = -side; n.at = e.at + e.seconds * .25; n.seconds = e.seconds * .85f; n.in = n.seconds * .7f; n.out = n.seconds * .25f; add(n); continue; }   // (it travels: here first, there later)
    if (e.fx && u(0, 1) < .5f) { n = e; n.fx = 1 + below(SeanceEffects - 1); n.at += u(.02f, .4f); n.gain -= 5; n.pan = -e.pan; n.room = std::min(1.f, e.room + .2f); add(n); }
    if (!e.struck || u(0, 1) < (sparse ? .6f : .12f)) continue; const int what = turn++ % 5; n = e; n.fx = SxNone; const float other = e.pan > 0 ? -.6f : .6f;
    if ((what == 0 || what == 3) && e.at > 4) { n.seconds = std::min({u(2.5f, 6), len(e.sound), float(e.at)}); n.at = e.at - n.seconds; n.back = !real(e.sound) || !all[size_t(e.sound)]->held(); n.start = 0; n.in = n.seconds * .95f; n.curve = 2.4f; n.out = .04f; n.gain -= 4; n.pan = other; n.room = .25f; n.say = "SWELL"; add(n); if (!sparse) splinters(e.at - 1.4, 1.35f, 8 + below(12), e.gain - 6, other, true); }
    else if (what == 1) { n.voice = KvCloud; n.at = e.at + u(.03f, .12f); n.seconds = u(6, 13); n.start = .05f; n.end = .8f; n.in = .03f; n.out = n.seconds * .93f; n.grain = u(.03f, .14f); n.many = 22; n.gain -= 6; n.pan = other; n.room = .4f; n.say = "SCATTERED"; treat(n, .4f); add(n); }
    else if (what == 2) { n.at = e.at + u(.25f, .8f); n.rate = e.rate * .5f; n.seconds = std::min(len(e.sound) * 2, 14.f); n.out = n.seconds * .6f; n.gain -= 5; n.dark = n.light = 3200; n.pan = other; n.room = .5f; n.say = "LOWER"; add(n); }
    else { n.voice = KvRing; n.at = e.at + .004; n.other = held[size_t(below(int(held.size())))]; n.seconds = u(8, 15); n.start = 0; n.end = .7f; n.in = .01f; n.out = n.seconds * .85f; n.grain = u(.01f, .04f); n.many = u(4, 10); n.gain -= 4; n.pan = other; n.room = .35f; n.back = false; n.say = "RINGING"; add(n); if (!sparse) splinters(e.at + .05, u(.7f, 2), 9 + below(14), e.gain - 6, -other, false); }
  }
  // ---- the second strand
  if (!sparse) {
    auto other = p; other.turns.clear(); other.sections[size_t(k)].seed = (s.seed * 1597334677u) | 1u; std::vector<double> taken; for (const auto &e : first) if (!e.bed && e.voice != KvWorld) taken.push_back(e.at);
    for (auto e : seanceCompose(other, k, q, all, entry)) { if (e.bed || e.voice == KvWorld || e.voice == KvPhrase || u(0, 1) < .25f) continue; bool close = false; for (double t : taken) close |= std::fabs(t - e.at) < .3; if (close) continue; e.gain -= 3.5f; e.pan = std::clamp(-e.pan * 1.4f, -1.f, 1.f); e.room = std::min(1.f, e.room + .12f); if (!e.fx) treat(e, .3f); add(e); }
  }
  // ---- and into the next section: something held grows towards it, with splinters where it is a stroke or a cut
  if (!last && T > 20) { SeanceEvent e; e.sound = held[size_t(below(int(held.size())))]; e.seconds = u(6, 10); e.at = T - e.seconds - .02; e.voice = KvCloud; e.start = .1f; e.end = .9f; e.in = e.seconds * .93f; e.curve = 2.2f; e.out = s.join == KjOver ? e.seconds * .06f : .03f; e.gain = s.to - (s.join == KjSilence ? 14 : 5); e.grain = .12f; e.many = 14; e.dark = 1200; e.light = 9000; e.pan = u(-.3f, .3f); e.room = .25f; e.say = "TOWARDS"; add(e); if (s.join == KjStrike || s.join == KjCut) splinters(T - 2.2, 2.1f, 16 + below(12), s.to - 5, u(0, 1) < .5f ? .9f : -.9f, true); }
  // a surprise that leaves nothing sounding leaves none of this either
  for (const auto &h : seanceHoles(p, k, q)) for (size_t n = first.size(); n < out.size(); ++n) { auto &e = out[n]; if (e.at + e.seconds <= h[0] || e.at >= h[1]) continue; e.seconds = e.at < h[0] ? float(h[0] - e.at) : 0.f; e.out = std::min(.03f, e.seconds * .5f); e.in = std::min(e.in, e.seconds * .5f); if (e.fx == SxScatter || e.fx == SxMirror) e.fx = SxNone; }
  out.erase(std::remove_if(out.begin(), out.end(), [&](const SeanceEvent &e) { return e.at < 0 || e.at >= T || e.seconds < .02f; }), out.end()); if (last) for (auto &e : out) if (e.at + e.seconds > T) { e.seconds = float(T - e.at); e.out = std::max(e.out, std::min(5.f, e.seconds * .7f)); e.in = std::min(e.in, e.seconds * .5f); }
  for (auto &e : out) if (e.voice != KvWorld) e.gain -= sparse ? .5f : 1.5f;   // (room for all of them under the limiter)
  std::stable_sort(out.begin(), out.end(), [](const SeanceEvent &a, const SeanceEvent &b) { return a.at < b.at; }); return out;
}
// COMPLEXITY: the same section with fewer things at once, or with strands more, each from other seeds, farther off and never where a surprise leaves nothing. At a half it is as it was composed
std::vector<SeanceEvent> seanceComplexly(const SeancePlan &p, int k, const SeanceSteer &q, const std::vector<std::shared_ptr<const SeanceSound>> &all, const SeanceEntry &entry, SeanceOwns *own, bool rendered) {
  auto e = rendered && q.complexity >= .2f ? seanceLayers(p, k, q, all, entry, own) : seanceCompose(p, k, q, all, entry, own); const float cx = q.complexity; if (std::fabs(cx - .5f) < .005f || k < 0 || k >= int(p.sections.size()) || seanceProcess(p.sections[size_t(k)].part) || p.sections[size_t(k)].part == KpSource) return e;
  uint32_t seed = (p.sections[size_t(k)].seed ^ 0x6c0de5u) * 2654435761u | 1u; auto u = [&] { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; return float(seed >> 8) / 16777216.f; }; if (cx < .5f) { const float go = (.5f - cx) * 1.3f; e.erase(std::remove_if(e.begin(), e.end(), [&](const SeanceEvent &x) { return u() < go && !x.bed && x.voice != KvWorld; }), e.end()); return e; }
  const auto holes = seanceHoles(p, k, q); for (int n = 0; n < (rendered ? 3 : 1); ++n) { const float much = std::clamp((cx - .5f) * (rendered ? 6 : 2) - float(n), 0.f, 1.f); if (much <= 0) break; auto o = p; o.turns.clear(); u(); o.sections[size_t(k)].seed = seed | 1u; for (auto x : seanceCompose(o, k, q, all, entry)) { if (x.bed || x.voice == KvWorld || u() >= .75f * much) continue; bool in = false; for (const auto &h : holes) in |= x.at + x.seconds > h[0] && x.at < h[1]; if (in) continue; x.gain -= 4 + float(n); x.pan = std::clamp(x.pan + u() * 1.6f - .8f, -1.f, 1.f); x.room = std::min(1.f, x.room + .1f); e.push_back(x); } }
  std::stable_sort(e.begin(), e.end(), [](const SeanceEvent &a, const SeanceEvent &b) { return a.at < b.at; }); return e;
}
struct SeanceAudio::Saver {
  std::thread work; std::atomic<bool> busy{false}, failed{false}; std::mutex m; std::string said; ~Saver() { if (work.joinable()) work.join(); }
  void tell(const std::string &s) { std::lock_guard<std::mutex> l(m); said = s; }
  // the piece once more, through the master effects, with what they leave ringing. `in` is open already: its file may be gone from its folder by now
  void write(std::ifstream in, int64_t frames, const std::string &to, const GranolaFx &fx) {
    if (work.joinable()) work.join(); busy = true; failed = false;
    work = std::thread([this, in = std::move(in), frames, to, fx]() mutable {
      gently(5); FlushDenormals ftz; std::error_code e; const std::string part = to + ".part"; std::ofstream f(part, std::ios::binary); header(f, 0); in.seekg(44); auto m = std::make_unique<Master>(); m->take(fx); Limiter lim; std::vector<int16_t> b(1024 * 2); std::vector<float> x(1024 * 2); uint32_t noise = 1; int64_t done = 0;
      auto put = [&](int n) { m->run(x.data(), n); lim.run(x.data(), n); float pk = 0; for (int i = 0; i < n * 2; ++i) { pk = std::max(pk, std::fabs(x[size_t(i)])); noise = noise * 1664525u + 1013904223u; b[size_t(i)] = int16_t(std::lround(std::clamp(x[size_t(i)] * 32767 + float(int32_t(noise)) / 4294967296.f, -32767.f, 32767.f))); } f.write(reinterpret_cast<const char *>(b.data()), n * 4); done += n; return pk; };
      bool good = true; while (done < frames && f && good) { const int n = int(std::min<int64_t>(1024, frames - done)); good = bool(in.read(reinterpret_cast<char *>(b.data()), n * 4)); if (!good) break; for (int i = 0; i < n * 2; ++i) x[size_t(i)] = float(b[size_t(i)]) / 32768; put(n); }
      constexpr int Tail = 20 * Sr; int quiet = 0; if (fx.delayLevel > 0 || fx.reverbLevel > 0) for (int at = 0; at < Tail && quiet < Sr / 2 && f && good; at += 1024) { std::fill(x.begin(), x.end(), 0.f); m->run(x.data(), 1024); for (int i = 0; i < 1024; ++i) { const float g = std::min(1.f, float(Tail - at - i) / (6.f * Sr)); x[size_t(i * 2)] *= g; x[size_t(i * 2 + 1)] *= g; } lim.run(x.data(), 1024); float pk = 0; for (int i = 0; i < 2048; ++i) { pk = std::max(pk, std::fabs(x[size_t(i)])); b[size_t(i)] = int16_t(std::lround(x[size_t(i)] * 32767)); } f.write(reinterpret_cast<const char *>(b.data()), 4096); done += 1024; quiet = pk < .0003f ? quiet + 1024 : 0; }
      good = good && bool(f); f.seekp(0); header(f, uint32_t(done)); f.close(); good = good && bool(f); if (good) { std::filesystem::rename(part, to, e); good = !e; } if (!good) { std::filesystem::remove(part, e); failed = true; } tell(good ? "SAVED " + std::filesystem::path(to).stem().string() : "NOT SAVED: SD CARD FULL OR GONE"); busy = false; });
  }
};
struct SeanceAudio::Impl {
  const char *named = nullptr, *recipe = nullptr; double namedAt = 0;   // (report()'s own)
  // the main thread's word
  std::mutex wantMutex; Piece want, after; bool follows = false, dealt = false, playing = false; int mode = SmLive, cursor = 0; uint32_t skips = 0; uint64_t changes = 0; std::string folder; bool saveAsked = false; GranolaFx fxWant = seanceFx(); bool fxFile = true;
  std::mutex fxMutex; GranolaFx fxNext = seanceFx(); bool fxFresh = true, fileNext = true, inFile = true; Master master; Limiter bareLimit; float fxGain[512]{}, backs[1024]{}, rooms[1024]{};   // the audio thread's: the master effects as they are heard
  Saver &saver;
  std::mutex newsMutex; std::string said;
  // (after, follows: the piece that comes when this one has ended, if one does. dealt: the parts share themselves out among the speakers)
  // the helper to the audio
  struct Mail { std::shared_ptr<const SeanceScore> score; bool full = false, now = false; }; std::mutex mailMutex; Mail mail; std::atomic<uint32_t> begun{0}; std::atomic<bool> over{false}, clear{false}, run{false}; std::atomic<int> section{-1}; std::atomic<float> at{0}, level{.8f}, space{.35f}; std::atomic<uint32_t> restarts{0};
  std::atomic<bool> fromFile{false};
  std::vector<float> file = std::vector<float>(size_t(FileRing) * 2); std::atomic<int64_t> fileMade{0}, filePlayed{0}; std::atomic<bool> fileOver{false}, fileDrop{false};   // fileDrop: what is still queued goes, with a short fade
  // SPEAKERS: each part's OUT. A rendered piece whose parts go apart has them beside it in a file of their own, for as long as it plays from here
  std::array<std::atomic<uint8_t>, SeanceLanes> outs{}, partOuts{}, everywhere{}; std::atomic<int> places{0}; bool apart = false; std::ifstream partsIn; std::vector<int16_t> fileParts; std::atomic<bool> fileApart{false}; SpeakerTracks spread; float laneMix[SeanceLanes][512 * 2]{}, netParts[SeanceLanes][512]{}, gains[512]{}, netLane[LifebloodLanes][512]{}, sum[512]{}; bool netRun = false;
  std::vector<std::atomic<int16_t>> kept; std::atomic<int64_t> keptTo{0}, perfFrom{0};   // kept: what was last heard, on its way to the card
  std::atomic<uint32_t> perfs{0}, perfWish{0}, perfSaved{0}, perfBad{0}, perfSeed{0}; std::atomic<bool> sounds{false}; bool perfNew = true; int quietFor = 1 << 30; std::string whyNot; std::thread writer;   // performances, counted from 1; the one A asked for, the one saved, the one that cannot be. perfNew, quietFor: the audio thread's. whyNot: newsMutex's
  std::mutex viewMutex; SeanceState::View view; float progress = 0; std::array<float, 96> wave{}; int waveAt = 0, waveN = 0; float wavePk = 0;
  SeancePlayer player{SeanceLive}; Limiter limit; float lv = 0, on = 0, load = 0, pkL = 0, pkR = 0; int since = 0;
  std::thread helper; std::atomic<bool> quit{false}, waitsLive{false}, broke{false};   // waitsLive: PLAY was pressed, LIVE, and nothing has begun
  std::mutex takeMutex; std::shared_ptr<Take> take, nextTake; bool fileTurn = false; std::atomic<bool> savable{false}, saved{false}; bool savedDry = false, savedWet = false; GranolaFx savedFx;   // the helper's; takeMutex: `take` itself, which the main thread looks at
  // for the screen, from PLAY to the first sound: rolling: the file is heard.
  std::atomic<bool> rolling{false}; std::atomic<int> stage{SgNone}, loaded{0}, toLoad{0}; std::atomic<float> startsIn{-1}; double waitFrom = 0;   // waitFrom: the main thread's
  // serial: another piece, PLAY or STOP, counted by the main thread; seen: as far as the helper has come. Until they agree, what it says is about the piece before
  std::atomic<uint32_t> serial{0}, seen{0}; uint32_t presses = 0, wantSerial = 0, atSerial = 0, sawPresses = 0;   // presses, wantSerial: wantMutex's; the others the helper's
  const bool hosted; std::atomic<bool> open{false};   // open, in a seat: it plays, its bar has come
  Impl(bool h, Saver &w) : saver(w), kept(h ? 0 : size_t(KeepFrames) * 2), hosted(h) { for (auto &k : kept) k.store(0, std::memory_order_relaxed); }
  void tell(const std::string &s) { std::lock_guard<std::mutex> l(newsMutex); said = s; }
  // ---- what a section makes for itself, and the next piece's sounds and engines, are made beside the helper, which has the HOLDs to fill
  struct Job { std::shared_ptr<const SeanceScore> score; std::shared_ptr<std::atomic<bool>> dropped; };
  std::mutex jobMutex; std::vector<Job> jobs; std::thread smith; Piece ready; std::shared_ptr<SeanceCast> readyCast; Loader loader;   // jobMutex's: jobs, ready, readyCast
  void forge() {
    while (!quit) {
      Job j; { std::lock_guard<std::mutex> l(jobMutex); while (!jobs.empty() && *jobs.front().dropped) jobs.erase(jobs.begin()); if (!jobs.empty()) { j = jobs.front(); jobs.erase(jobs.begin()); } }
      if (j.score) { FlushDenormals ftz; for (int k : j.score->wanted()) { if (quit || *j.dropped) break; j.score->make(k); } continue; }
      Piece n; bool any; { std::lock_guard<std::mutex> l(wantMutex); n = after; any = follows && mode == SmLive; } bool have; { std::lock_guard<std::mutex> l(jobMutex); if (!any) readyCast.reset(); have = readyCast && sameMatter(ready, n); }
      if (any && !have) { Sounds s; std::atomic<int> a{0}, b{0}; if (loader.load(n, s, a, b, [&] { std::lock_guard<std::mutex> l(jobMutex); return !quit && jobs.empty(); }) && !s.empty()) { auto c = SeanceCast::make(n.plan, n.root, n.scale, s); std::lock_guard<std::mutex> l(jobMutex); ready = n; readyCast = c; } }
      nap();
    }
  }
  // ---- LIVE and all errands
  void help() {
    gently(-5); smith = std::thread([this] { forge(); }); std::shared_ptr<SeanceCast> cast; std::vector<std::shared_ptr<SeanceCast>> old; std::vector<std::shared_ptr<const SeanceScore>> past; std::shared_ptr<std::atomic<bool>> asked; Piece built, scored; int scoredSection = -2; bool wasPlaying = false, landing = false; int landed = 0;   // landing: a section (landed) was jumped to and has not begun, some of its sounds still being made
    uint32_t sawSkips = 0, sawBegun = 0, sawRestart = 0; int current = -1, carried = -1, scoredLeads = -1; bool primed = false; int primedFrom = -1;   // carried: the section whose bed has come in under the one that plays. asked: the last section ordered, not begun yet
    std::ifstream in; std::string inPath; int64_t inAt = 0; bool first = true, swept = hosted;
    while (!quit.load(std::memory_order_acquire)) {
      Piece w; bool play, split; int m, from; uint32_t skip, pressed; std::string where; bool saveNow, inFile_; GranolaFx fx; { std::lock_guard<std::mutex> l(wantMutex); w = want; play = hosted ? open.load(std::memory_order_acquire) : playing; m = mode; from = cursor; skip = skips; pressed = presses; atSerial = wantSerial; where = folder; split = apart; saveNow = saveAsked; fx = fxWant; inFile_ = fxFile; saveAsked = false; }
      if (first) { sawSkips = skip; first = false; } if (!swept && !where.empty()) { swept = true; std::error_code e; for (const char *n : {"/.seance-piece", "/.seance-speakers", "/.seance-piece-2", "/.seance-speakers-2"}) std::filesystem::remove(where + n, e); }   // (left by a power cut)
      player.tend(); old.erase(std::remove_if(old.begin(), old.end(), [&](const std::shared_ptr<SeanceCast> &c) { return c != cast && c.use_count() == 1; }), old.end()); past.erase(std::remove_if(past.begin(), past.end(), [](const std::shared_ptr<const SeanceScore> &c) { return c.use_count() == 1; }), past.end());   // (nothing is let go on the audio thread)
      const uint32_t again = restarts.load(); if (again != sawRestart) { sawRestart = again; primed = false; current = -1; wasPlaying = false; scoredSection = -2; std::lock_guard<std::mutex> l(mailMutex); mail = {}; }
      if (w.plan.sections.empty()) { nap(); continue; } const int many = int(w.plan.sections.size()); from = std::clamp(from, 0, many - 1);
      if (m == SmRendered) { fromFile = true; waitsLive = false; rendered(w, split, play, from, where, in, inPath, inAt, wasPlaying, skip != sawSkips || pressed != sawPresses, saveNow, inFile_ && seanceFxHeard(fx), fx); sawSkips = skip; sawPresses = pressed; seen = atSerial; nap(); continue; }
      sawPresses = pressed; seen = atSerial;
      if (fromFile.exchange(false)) { if (take && !take->done) dropTake(); dropNext(); savable = saved = false; wasPlaying = false; current = -1; } if (!play) waitsLive = false; else if (!wasPlaying && !primed) waitsLive = true;
      // the piece's sounds and engines, made as soon as it is known: PLAY then begins at once
      if (!cast || !sameMatter(built, w)) {
        std::shared_ptr<SeanceCast> c; { std::lock_guard<std::mutex> l(jobMutex); if (readyCast && sameMatter(ready, w)) c = std::move(readyCast); readyCast.reset(); }
        if (!c) { Sounds s; stage = SgSounds; if (!loader.load(w, s, loaded, toLoad, [&] { player.tend(); if (quit) return false; std::lock_guard<std::mutex> l(wantMutex); return wantSerial == atSerial || (mode == SmLive && sameMatter(want, w)); })) { stage = SgNone; continue; } if (s.empty()) { stage = SgNone; tell("NO SOUNDS"); nap(); continue; } stage = SgEngines; c = SeanceCast::make(w.plan, w.root, w.scale, s); stage = SgNone; }
        cast = c; old.push_back(cast); built = w; scoredSection = -2; primed = false; }
      if (const uint32_t b = begun.load(std::memory_order_acquire); b != sawBegun) { sawBegun = b; if (section.load(std::memory_order_relaxed) == landed) landing = false; waitsLive = false; stage = SgNone; asked.reset(); current = section.load(std::memory_order_relaxed); carried = scoredLeads; scoredSection = -2; if (primed) { primed = false; wasPlaying = true; } }
      if (waitsLive && !past.empty() && asked && toLoad.load() > 0) loaded = toLoad.load() - past.back()->firstLeft.load();
      auto write = [&](int to, bool jump) { auto s = std::make_shared<SeanceScore>(); s->cast = cast; s->section = to; s->join = w.plan.sections[size_t(to)].join; s->seconds = seanceSeconds(w.plan.sections[size_t(to)], w.steer); s->seed = w.plan.seed;
        auto p = w.plan; SeanceEntry entry{jump || carried != to}; entry.root = w.root; entry.scale = w.scale; entry.live = true; s->leads = to + 1 >= many ? -1 : to + 1; SeanceOwns own; s->events = seanceComplexly(p, to, w.steer, cast->sound, entry, &own, false); s->bring(std::move(own)); if (asked) *asked = true; asked = std::make_shared<std::atomic<bool>>(false);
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
    if (smith.joinable()) smith.join(); in.close(); dropTake(); dropNext(); partsIn.close();
  }
  int waitsAt() { std::lock_guard<std::mutex> l(wantMutex); return cursor; }
  static void nap() { std::this_thread::sleep_for(std::chrono::milliseconds(12)); }
  // ---- LIVE: a performance, from PLAY until STOP or its end has died away, goes to a hidden file as it is heard. A has it saved: the file gets
  // its name once the performance is over. Unsaved, it goes with the next PLAY, or when SEANCE is left
  void scribe() {
    gently(5); std::ofstream f; std::string where, path, name; uint32_t at = 0; int64_t from = 0, done = 0; bool swept = false, open_ = false, over_ = true, kept_ = true; std::vector<int16_t> b(size_t(4096) * 2);
    const auto fail = [&](const char *why) { if (f.is_open()) f.close(); std::error_code e; if (!path.empty()) std::filesystem::remove(path, e); path.clear(); open_ = false; over_ = true; { std::lock_guard<std::mutex> l(newsMutex); whyNot = why; } perfBad = at; };
    const auto drain = [&](int64_t to) {
      if (!open_) return; if (to - done > KeepFrames - Sr) { fail("NOT SAVED: SD CARD TOO SLOW"); return; }
      while (done < to) { const int n = int(std::min<int64_t>(4096, to - done)); for (int i = 0; i < n * 2; ++i) b[size_t(i)] = kept[size_t((done + i / 2) % KeepFrames) * 2 + size_t(i & 1)].load(std::memory_order_relaxed); if (!f.write(reinterpret_cast<const char *>(b.data()), n * 4)) { fail("NOT SAVED: SD CARD FULL OR GONE"); return; } done += n; } };
    const auto finish = [&] {   // nothing more comes
      if (!open_) return; f.seekp(0); header(f, uint32_t(done - from)); f.close(); open_ = false; over_ = true; if (!f) fail("NOT SAVED: SD CARD FULL OR GONE"); };
    const auto settle = [&](bool last) {   // over: named if it was asked for, removed if it can no longer be
      if (over_ && !kept_ && perfBad != at && perfWish == at) {
        if (done - from < Sr / 2) { kept_ = true; tell("NOTHING TO SAVE"); } else { std::error_code e; const std::string to = freeName(where, name); if (!to.empty()) std::filesystem::rename(path, to, e); if (to.empty() || e) fail("NOT SAVED"); else { path.clear(); kept_ = true; perfSaved = at; tell("SAVED " + std::filesystem::path(to).stem().string()); } } }
      if (over_ && !kept_ && perfBad == at && perfWish == at) { kept_ = true; std::string why; { std::lock_guard<std::mutex> l(newsMutex); why = whyNot; } tell(why); }
      if (last && !path.empty()) { std::error_code e; std::filesystem::remove(path, e); path.clear(); } };
    for (bool through = false; !through;) {
      const bool last = quit.load(std::memory_order_acquire); const bool ended = last || !sounds.load(std::memory_order_acquire); const int64_t to = keptTo.load(std::memory_order_acquire); const uint32_t n = perfs.load(std::memory_order_acquire);   // (in this order: what is in `to` of another performance has been counted)
      if (!swept) { std::string w; { std::lock_guard<std::mutex> l(wantMutex); w = folder; } if (!w.empty()) { swept = true; std::error_code e; std::filesystem::remove(w + "/.seance-live", e); } }   // (left by a power cut)
      if (n != at) {
        const int64_t start = perfFrom.load(std::memory_order_acquire); drain(start); finish(); settle(true);
        Piece w; { std::lock_guard<std::mutex> l(wantMutex); w = want; where = folder; } at = n; perfSeed = w.plan.seed; from = done = start; over_ = kept_ = false; name = std::string("SEANCE ") + seanceFormName(w.plan.form) + " " + seanceSetNames(w.plan, " ");
        if (where.empty()) fail("NOT SAVED: NO SD CARD"); else { std::error_code e; std::filesystem::create_directories(where, e); path = where + "/.seance-live"; f.clear(); f.open(path, std::ios::binary | std::ios::trunc); if (f) { header(f, 0); open_ = true; } else fail("NOT SAVED: SD CARD FULL OR GONE"); }
      } else { drain(to); if (ended) finish(); settle(last); through = last; }
      if (!last) std::this_thread::sleep_for(std::chrono::milliseconds(40));
    }
  }
  // ---- RENDERED
  void dropTake() { partsIn.close(); fileApart = false; std::shared_ptr<Take> t; { std::lock_guard<std::mutex> l(takeMutex); t.swap(take); } if (t) t->end(); savable = saved = savedDry = savedWet = false; }
  void dropNext() { if (nextTake) { nextTake->end(); nextTake.reset(); } }
  std::shared_ptr<Take> begin(const Piece &w, bool split, const std::string &where) {   // (two names in turn: one plays while the other is made)
    auto t = std::make_shared<Take>(); fileTurn = !fileTurn; const std::string tail = fileTurn ? "" : "-2"; t->piece = w; t->apart = split; t->unsaved = where + "/.seance-piece" + tail; if (split) { std::error_code e; std::filesystem::create_directories(where, e); t->partsPath = where + "/.seance-speakers" + tail; fileParts.resize(size_t(FileRing) * 2 * SeanceLanes); }
    t->stage = SgSounds; t->making = true; auto *k = t.get(); t->maker = std::thread([this, k, where] { make(*k, where); }); return t;
  }
  void rendered(const Piece &w, bool split, bool play, int from, const std::string &where, std::ifstream &in, std::string &inPath, int64_t &inAt, bool &was, bool jump, bool save, bool wet, const GranolaFx &fx) {
    Piece n; bool any, deals; { std::lock_guard<std::mutex> l(wantMutex); n = after; any = follows; deals = dealt; }
    const auto fits = [&](const std::shared_ptr<Take> &t, const Piece &p) { return t && t->piece == p && (t->apart || !split || deals); };   // (parts sent by hand to speakers of their own after it was rendered whole: once more. Shared out by themselves: with the next piece)
    const bool same = fits(take, w); if (!play || !same) rolling = false;
    if (!same && take) fileDrop = true;
    if (!same && !play && take && take->done && !fits(nextTake, w)) { savable = saved = false; was = false; return; }   // (changed while it is stopped: put back as it was, it is there again)
    if (!same && (take || play || fits(nextTake, w))) { in.close(); inPath.clear(); dropTake(); if (fits(nextTake, w)) { std::lock_guard<std::mutex> l(takeMutex); take = std::move(nextTake); nextTake.reset(); } else if (!play) return; }
    if (nextTake && (!any || !fits(nextTake, n))) dropNext();
    if (take && take->done && take->piece == w) {   // saved: as it would be saved now. With other effects it can be saved again
      if (saver.failed.exchange(false)) savedWet = false; auto done = [&] { return wet ? savedWet && savedFx == fx : savedDry; }; if (save && !done() && !saver.busy) { if (wet) saveWet(where, fx); else saveTake(where); } savable = !done() && !saver.busy; saved = done() && !saver.busy; }
    if (!play) { was = false; return; }
    if (!take) { if (where.empty()) { tell("NO SD CARD"); broke = over = true; return; } startsIn = -1; seen = atSerial; auto t = begin(w, split, where); std::lock_guard<std::mutex> l(takeMutex); take = std::move(t); }
    if (take->failed) { broke = over = true; dropTake(); return; } auto &t = *take; if (t.done && any && !nextTake && !where.empty()) nextTake = begin(n, split, where);
    std::string path; int64_t start = 0; bool known = false; { std::lock_guard<std::mutex> l(t.m); path = t.path; if (from < int(t.starts.size())) { start = t.starts[size_t(from)]; known = true; } } const int64_t have = t.frames.load(std::memory_order_acquire);
    if (!was || jump) { if (!known || (!t.done && !ahead(t, have, start))) { was = false; rolling = false; fileDrop = true; double before = 0; for (int k = 0; k < from; ++k) before += seanceSeconds(w.plan.sections[size_t(k)], w.steer); startsIn = until(t, have, before); return; } was = true; over = false; in.close(); inPath.clear(); inAt = start; clear = true; while (clear.load() && !quit) nap(); fileApart = t.apart; fileOver = false; section = from; at = 0; rolling = true; }
    if (inPath != path || !in.is_open()) { in.close(); in.clear(); in.open(path, std::ios::binary); inPath = path; if (!in) return; }
    std::vector<int16_t> b(4096 * 2); while (fileMade.load() - filePlayed.load(std::memory_order_acquire) < FileRing - 8192 && inAt < have) { const int k = int(std::min<int64_t>(4096, have - inAt)); in.clear(); in.seekg(44 + inAt * 4); if (!in.read(reinterpret_cast<char *>(b.data()), k * 4)) break; const int64_t to = fileMade.load(); for (int i = 0; i < k * 2; ++i) file[size_t((to + i / 2) & (FileRing - 1)) * 2 + size_t(i & 1)] = float(b[size_t(i)]) / 32768; if (t.apart) readParts(t, to, k, inAt, b); fileMade.store(to + k, std::memory_order_release); inAt += k; }
    const int64_t heard = inAt - (fileMade.load() - filePlayed.load()); { std::lock_guard<std::mutex> l(t.m); int k = 0; while (k + 1 < int(t.starts.size()) && t.starts[size_t(k + 1)] <= heard) ++k; if (!t.starts.empty()) { section = k; at = float(heard - t.starts[size_t(k)]) / Sr; } }
    if (t.done && heard >= have) over = true;
  }
  // twenty seconds are there, and the rest will be before it is wanted, even if the machine is slower at it than it plays
  bool ahead(const Take &t, int64_t have, int64_t start) const { const double got = double(have) / Sr, from = double(start) / Sr, total = t.total.load(), speed = got / std::max(.01, now() - t.from) * .85; return got - from >= 20 && (total - got) / std::max(.01, speed) < total - from - 8; }
  // how long until ahead() says so, if it goes on as fast as it has; -1: too early to tell
  float until(const Take &t, int64_t have, double from) const { const double got = double(have) / Sr, gone = now() - t.from, total = t.total.load(); if (t.stage != SgRender || got < 2 || gone < 1) return -1; const double raw = got / gone, need = std::min(total, std::max(from + 20, total - raw * .85 * std::max(0., total - from - 8))); return float(std::max(0., need - got) / raw); }
  void saveWet(const std::string &where, const GranolaFx &fx) {
    const std::string to = nameOf(where); std::string from; { std::lock_guard<std::mutex> l(take->m); from = take->path; } std::ifstream in(from, std::ios::binary); if (to.empty() || !in) { tell("NOT SAVED"); return; } saver.write(std::move(in), take->frames.load(), to, fx); savedWet = true; savedFx = fx;
  }
  std::string nameOf(const std::string &where) const { return freeName(where, std::string("SEANCE ") + seanceFormName(take->piece.plan.form) + " " + seanceSetNames(take->piece.plan, " ")); }
  void saveTake(const std::string &where) {
    const std::string to = nameOf(where); std::error_code e; if (take->unsaved.empty() || to.empty()) { tell("NOT SAVED"); return; }
    std::filesystem::rename(take->unsaved, to, e); if (e) { tell("NOT SAVED"); return; } take->unsaved.clear(); savedDry = true; { std::lock_guard<std::mutex> l(take->m); take->path = to; } tell("SAVED " + std::filesystem::path(to).stem().string());   // (what plays goes on from there)
  }
  void readParts(const Take &t, int64_t to, int n, int64_t at_, const std::vector<int16_t> &whole) {   // (none there: all of it is SOUNDS')
    constexpr int Wide = SeanceLanes * 2; std::vector<int16_t> b(size_t(n) * Wide); partsIn.clear(); if (!partsIn.is_open()) partsIn.open(t.partsPath, std::ios::binary); partsIn.seekg(at_ * Wide * 2); const bool there = bool(partsIn.read(reinterpret_cast<char *>(b.data()), std::streamsize(b.size() * 2)));
    for (int i = 0; i < n; ++i) for (int k = 0; k < Wide; ++k) fileParts[size_t((to + i) & (FileRing - 1)) * Wide + size_t(k)] = there ? b[size_t(i * Wide + k)] : k < 2 ? whole[size_t(i * 2 + k)] : int16_t(0);
  }
  // whose a sound is, if it is an engine's
  static void nameOf(SeanceMark &m, const SeanceEvent &e, const SeanceScore &s, const SeanceCast &c) {
    const int k = e.voice == KvPhrase ? e.engine : e.sound - SeanceHeard; if (k >= 0) { if (k < int(c.player.size())) { m.by = c.player[size_t(k)]->name; m.recipe = c.player[size_t(k)]->recipe; } return; }
    const SeanceSound *a = e.sound >= SeanceMadeFrom ? s.of(e.sound) : e.sound >= 0 && e.sound < int(c.sound.size()) ? c.sound[size_t(e.sound)].get() : nullptr; if (a) { m.by = a->engine; m.recipe = a->recipe; }
  }
  void make(Take &t, const std::string &where) {
    gently(5); FlushDenormals ftz; std::error_code e; std::filesystem::create_directories(where, e); const std::string part = t.unsaved; const Piece &w = t.piece; auto leave = [&](const char *why) { if (why) { t.failed = true; tell(why); } t.stage = SgNone; t.making = false; }; std::ofstream f(part, std::ios::binary); if (!f) { leave("CANNOT WRITE"); return; }
    header(f, 0); f.flush(); { std::lock_guard<std::mutex> l(t.m); t.path = part; } const int many = int(w.plan.sections.size()); float total = 0; for (const auto &s : w.plan.sections) total += seanceSeconds(s, w.steer); t.total = total + 8;
    Sounds sounds; if (!loader.load(w, sounds, t.loaded, t.toLoad, [&] { return !t.stop; })) { f.close(); std::filesystem::remove(part, e); leave(nullptr); return; } if (sounds.empty()) { leave("NO SOUNDS"); return; } t.stage = SgEngines; auto cast = SeanceCast::make(w.plan, w.root, w.scale, sounds);
    // a section's orders, and what it makes for itself while the one before it is rendered
    std::shared_ptr<SeanceScore> score, coming; std::thread maker_; auto order = [&](int k) { auto s = std::make_shared<SeanceScore>(); s->cast = cast; s->section = k; s->seconds = seanceSeconds(w.plan.sections[size_t(k)], w.steer); s->seed = w.plan.seed; SeanceEntry entry; entry.root = w.root; entry.scale = w.scale; SeanceOwns own; s->events = seanceComplexly(w.plan, k, w.steer, sounds, entry, &own, true); s->bring(std::move(own)); return s; };
    score = order(0); if (const int own = score->owns()) { t.loaded = 0; t.toLoad = own; t.stage = SgSounds; std::atomic<bool> made{false}; std::thread h([&] { makeAll(*score, t.stop); made = true; }); const auto want = score->wanted(); while (!made) { int n = 0; for (int k : want) n += score->of(SeanceMadeFrom + k) != nullptr; t.loaded = n; std::this_thread::sleep_for(std::chrono::milliseconds(20)); } h.join(); }
    t.from = now(); t.stage = SgRender; auto shown = std::make_shared<std::vector<SeanceMark>>(); auto p = std::make_unique<SeancePlayer>(SeanceRendered); p->space(w.steer.room); Limiter lim; std::vector<float> x(1024 * 2); std::vector<int16_t> b(1024 * 2); std::ofstream pf; if (!t.partsPath.empty()) pf.open(t.partsPath, std::ios::binary); std::vector<float> lane(size_t(1024 * 2 * SeanceLanes)), by(1024); std::vector<int16_t> pb(lane.size()); float *lanes[SeanceLanes]; for (int k = 0; k < SeanceLanes; ++k) lanes[k] = lane.data() + size_t(k) * 2048; int64_t done = 0; uint32_t noise = 1;
    auto put = [&](bool running) { if (pf.is_open()) std::fill(lane.begin(), lane.end(), 0.f); const bool heard = p->render(x.data(), 1024, running, pf.is_open() ? lanes : nullptr); lim.run(x.data(), 1024, by.data()); if (pf.is_open()) { for (int i = 0; i < 1024; ++i) for (int k = 0; k < SeanceLanes; ++k) for (int c = 0; c < 2; ++c) { const float y = lanes[k][i * 2 + c]; pb[size_t((i * SeanceLanes + k) * 2 + c)] = int16_t(std::lround(std::clamp(std::isfinite(y) ? y * by[size_t(i)] : 0.f, -1.f, 1.f) * 32767)); } pf.write(reinterpret_cast<const char *>(pb.data()), std::streamsize(pb.size() * 2)); } for (size_t i = 0; i < x.size(); ++i) { noise = noise * 1664525u + 1013904223u; b[i] = int16_t(std::lround(std::clamp(x[i] * 32767 + float(int32_t(noise)) / 4294967296.f, -32767.f, 32767.f))); } f.write(reinterpret_cast<const char *>(b.data()), 4096); done += 1024; if ((done >> 10) % 32 == 0) { if (pf.is_open()) pf.flush(); f.flush(); t.frames.store(done, std::memory_order_release); std::array<const char *, 6> say{}, by_{}, recipe{}; std::array<float, 6> loud{}; p->sounding(say.data(), loud.data(), 6, by_.data(), recipe.data()); std::lock_guard<std::mutex> l(t.m); t.saying = say; t.loud = loud; t.by = by_; t.recipe = recipe; } return heard; };
    for (int k = 0; k < many && !t.stop && f; ++k) { if (k) { maker_.join(); score = coming; } if (k + 1 < many) maker_ = std::thread([&, k] { coming = order(k + 1); makeAll(*coming, t.stop); }); { std::lock_guard<std::mutex> l(t.m); t.starts.push_back(done); } const auto &s = score;
      { auto all = std::make_shared<std::vector<SeanceMark>>(*shown); for (const auto &q : s->events) if (q.voice != KvWorld) all->push_back({k, float(q.at) / s->seconds, float(q.at + q.seconds) / s->seconds, q.pan, std::clamp((q.gain + 30) / 30, 0.f, 1.f), float(q.seed * 2654435761u >> 16) / 65535.f, q.voice == KvPhrase || q.sound >= SeanceMadeFrom || (q.sound >= 0 && q.sound < int(sounds.size()) && sounds[size_t(q.sound)]->electronic), q.fx != SxNone, nullptr, nullptr}), nameOf(all->back(), q, *s, *cast); shown = all; std::lock_guard<std::mutex> l(t.m); t.marks = all; }
      std::shared_ptr<const SeanceScore> q = s; p->begin(q); while (!p->ended() && !t.stop && f) put(true); }
    if (maker_.joinable()) maker_.join();
    for (int k = 0; k < 12 * 43 && !t.stop && f; ++k) if (!put(false)) break;
    if (pf.is_open()) pf.close(); const bool good = bool(f); f.seekp(0); header(f, uint32_t(done)); f.close(); if (t.stop || !good) { std::filesystem::remove(part, e); leave(t.stop ? nullptr : "SD CARD FULL"); return; }
    t.frames.store(done, std::memory_order_release); t.done = true; bool mine; { std::lock_guard<std::mutex> l(takeMutex); mine = take.get() == &t; } if (mine) tell("RENDERED"); leave(nullptr);
  }
};
SeanceAudio::SeanceAudio() : saver(std::make_unique<Saver>()) {}
SeanceAudio::~SeanceAudio() { activate(false); }
void SeanceAudio::activate(bool on) {
  if (on == active()) return;
  if (on) { impl = std::make_unique<Impl>(hosted, *saver); auto *i = impl.get(); i->helper = std::thread([i] { i->help(); }); if (!hosted) i->writer = std::thread([i] { i->scribe(); }); enabled.store(true, std::memory_order_release); return; }
  // (the audio thread may be inside: it says when it is out)
  enabled.store(false); while (busy.load()) std::this_thread::yield(); impl->quit = true; { std::lock_guard<std::mutex> l(impl->takeMutex); if (impl->take) impl->take->stop = true; } if (impl->helper.joinable()) impl->helper.join(); if (impl->writer.joinable()) impl->writer.join(); impl.reset();
}
void SeanceAudio::restart() { if (!impl) return; impl->clear = true; impl->restarts.fetch_add(1); }
void SeanceAudio::folder(const std::string &p) { if (!impl) return; std::lock_guard<std::mutex> l(impl->wantMutex); impl->folder = p; }
void SeanceAudio::submit(const SeanceState &s) {
  if (!impl) return; auto &I = *impl; if (I.mode == SmRendered && ((I.playing && !s.playing) || s.mode != I.mode || !(I.want == Piece{s.plan, s.steer, s.root, s.scale}))) I.fileDrop = true; const uint16_t present = speakerPresent(); const auto lanes = seanceLaneOuts(s, present); const auto places = seancePlaces(present);   // (STOP, or another piece: nothing of the old one is left for the next PLAY)
  I.level.store(s.level, std::memory_order_relaxed); I.space.store(s.steer.room, std::memory_order_relaxed); I.run.store(s.playing, std::memory_order_release); { std::lock_guard<std::mutex> l(I.fxMutex); if (!(I.fxNext == s.fx) || I.fileNext != s.fxInFile) { I.fxNext = s.fx; I.fileNext = s.fxInFile; I.fxFresh = true; } } std::lock_guard<std::mutex> l(I.wantMutex); if (s.playing && !I.playing) I.over = false; { Piece p{s.plan, s.steer, s.root, s.scale}; if (s.playing && !I.playing) ++I.presses; if (s.playing != I.playing || s.mode != I.mode || !(p == I.want)) I.serial = ++I.wantSerial; I.want = std::move(p); } I.fxWant = s.fx; I.fxFile = s.fxInFile; I.playing = s.playing; I.apart = false; I.dealt = s.dealt; I.follows = s.goesOn && s.next && !hosted; if (I.follows) I.after = Piece{*s.next, s.steer, s.root, s.scale}; for (int k = 0; k < SeanceLanes; ++k) { I.outs[size_t(k)].store(lanes[size_t(k)], std::memory_order_relaxed); I.partOuts[size_t(k)].store(k < SeanceOuts ? seancePartOut(s, k, present) : uint8_t(0), std::memory_order_relaxed); I.everywhere[size_t(k)].store(k < int(places.size()) ? uint8_t(places[size_t(k)]) : uint8_t(0), std::memory_order_relaxed); I.apart |= lanes[size_t(k)] != lanes[0] || (!s.dealt && lanes[size_t(k)] != 0); } I.places = s.dealt ? int(std::min<size_t>(places.size(), SeanceLanes)) : 0; I.mode = s.mode; if (I.skips != s.skips) { I.skips = s.skips; I.cursor = s.skipTo; } else if (!s.playing) I.cursor = s.section;
}
void SeanceAudio::report(SeanceState &s) {
  if (!impl) return; auto &I = *impl; std::shared_ptr<Take> t; { std::lock_guard<std::mutex> l(I.takeMutex); t = I.take; } { std::lock_guard<std::mutex> l(I.viewMutex); s.view = I.view; } auto &v = s.view; v.section = std::max(0, I.section.load()); v.at = I.at.load(); v.saving = saver->busy.load(); const bool files = s.mode == SmRendered && !hosted, fresh = I.seen.load() == I.serial.load(); if (files && fresh) { v.savable = I.savable.load(); v.saved = I.saved.load(); if (t) { v.making = t->making.load(); v.made = std::min(1.f, float(double(t->frames.load()) / Sr) / std::max(1.f, t->total.load())); } }
  const bool lives = s.mode == SmLive && !hosted; { const uint32_t n = I.perfs.load(); v.keeping = !lives || !n ? 0 : I.perfSaved == n ? (I.perfSeed == s.plan.seed ? 2 : 0) : I.perfWish == n && I.perfBad != n ? 1 : 0; } v.stage = !fresh ? int(SgNone) : files ? t ? t->stage.load() : int(SgNone) : I.stage.load(); v.loaded = files && t ? t->loaded.load() : I.loaded.load(); v.toLoad = files && t ? t->toLoad.load() : I.toLoad.load(); v.waiting = s.playing && ((files && !(fresh && I.rolling.load())) || (lives && (!fresh || I.waitsLive.load()))); v.startsIn = files && v.waiting && fresh ? I.startsIn.load() : -1; if (!v.waiting) I.waitFrom = 0; else if (I.waitFrom == 0) I.waitFrom = now(); v.waited = v.waiting ? float(now() - I.waitFrom) : 0;
  if (files && fresh && t && (v.waiting || v.making)) { std::lock_guard<std::mutex> l(t->m); v.marks = t->marks; v.say = t->saying; v.meter = t->loud; v.by = t->by; v.recipe = t->recipe; }
  // one engine and its recipe to be named: the loudest, for some seconds at least, so that it can be read
  if (!s.playing || v.waiting) I.named = I.recipe = nullptr; else {
    const char *best = nullptr, *with = nullptr; float most = 0; bool still = false; auto one = [&](const char *by, const char *recipe, float loud) { if (!by || !recipe) return; still |= by == I.named && recipe == I.recipe; if (loud > most) { most = loud; best = by; with = recipe; } };
    if (files && t) { std::shared_ptr<const std::vector<SeanceMark>> marks; { std::lock_guard<std::mutex> l(t->m); marks = t->marks; } const float at = v.section < int(s.plan.sections.size()) ? v.at / std::max(1.f, seanceSeconds(s.plan.sections[size_t(v.section)], s.steer)) : 0; if (marks) for (const auto &m : *marks) if (m.section == v.section && m.from <= at && m.to > at) one(m.by, m.recipe, .01f + m.loud); } else for (size_t k = 0; k < v.by.size(); ++k) one(v.by[k], v.recipe[k], v.meter[k]);
    const double since = now() - I.namedAt; if (best && (best != I.named || with != I.recipe) && (!I.named || since > (still ? 6 : 2.5))) { I.named = best; I.recipe = with; I.namedAt = now(); } else if (!best && since > 4) I.named = I.recipe = nullptr;
  }
  v.engine = I.named; v.sounds = I.recipe;
  if (v.waiting) { v.section = std::clamp(I.waitsAt(), 0, std::max(0, int(s.plan.sections.size()) - 1)); v.at = 0; }   // (where it will begin, not where the last piece ended)
  if (s.playing && I.over.load() && (I.fromFile.load() || I.at.load() + .05f >= s.view.seconds)) { s.playing = false; I.run = false; I.over = false; s.section = 0; s.view.ended = true; s.view.broke = I.broke.exchange(false); ++s.revision; }
}
int SeanceAudio::keep() {
  if (!impl || hosted) return SkNothing; auto &I = *impl; const uint32_t n = I.perfs.load(std::memory_order_acquire); if (!n) return SkNothing; if (I.perfSaved == n) return SkSaved;
  if (I.perfBad == n) { std::string why; { std::lock_guard<std::mutex> l(I.newsMutex); why = I.whyNot; } I.tell(why); return SkNow; }
  I.perfWish = n; return I.sounds.load(std::memory_order_acquire) ? SkWhenOver : SkNow;
}
void SeanceAudio::save() { if (!impl || hosted) return; std::lock_guard<std::mutex> l(impl->wantMutex); impl->saveAsked = true; }
std::string SeanceAudio::news() { if (!impl) return {}; std::lock_guard<std::mutex> l(impl->newsMutex); std::string s; s.swap(impl->said); if (s.empty()) { std::lock_guard<std::mutex> q(saver->m); s.swap(saver->said); } return s; }
// LIFEBLOOD asks for the parts: each with its share of the ROOM, at LEVEL. They add up to the piece as it plays without it.
void SeanceAudio::apart(float (*to)[512], int frames) {
  auto &I = *impl; float *lanes[SeanceLanes]; for (int k = 0; k < SeanceLanes; ++k) lanes[k] = I.netParts[k]; std::fill(&I.netParts[0][0], &I.netParts[0][0] + sizeof I.netParts / sizeof(float), 0.f); I.player.render(I.sum, frames, I.netRun, lanes); const auto *s = I.player.playing(); const int engines = s && s->cast ? int(s->cast->player.size()) : 0;
  for (int k = 0; k < SeanceOuts; ++k) std::fill(to[k], to[k] + frames * 2, 0.f); for (int k = 0; k < SeanceLanes; ++k) { float *const x = to[k <= engines ? k : 0]; for (int i = 0; i < frames * 2; ++i) x[i] += I.netParts[k][i]; }   // (LIFEBLOOD has an input a part)
  const float want = I.level.load(std::memory_order_relaxed); for (int i = 0; i < frames; ++i) { I.lv += std::clamp(want - I.lv, -1.f / 2048, 1.f / 2048); const float g = I.lv * I.lv * 1.5625f; for (int k = 0; k < SeanceOuts; ++k) for (int c = 0; c < 2; ++c) { float &x = to[k][i * 2 + c]; x = std::isfinite(x) ? x * g : 0; } }
}
bool SeanceAudio::render(float *o, int frames, float *chans, float *sends) {
  struct In { std::atomic<bool> &b; explicit In(std::atomic<bool> &q) : b(q) { b.store(true); } ~In() { b.store(false, std::memory_order_release); } } in(busy);
  if (!enabled.load(std::memory_order_seq_cst)) { std::fill(o, o + frames * 2, 0.f); if (sends) std::fill(sends, sends + frames * 2, 0.f); return false; } FlushDenormals ftz; auto &I = *impl; const double t0 = now();
  const bool clears = I.clear.load(std::memory_order_acquire); bool drop = I.fileDrop.exchange(false); const int64_t queued = I.fileMade.load(std::memory_order_acquire);   // (in this order: the helper writes nothing new until `clear` is taken back)
  if (clears) { I.clear.exchange(false); drop = true; I.player.quiet(); I.at = 0; I.perfNew = true; }
  const bool run = I.run.load(std::memory_order_acquire) && gateOpen.load(std::memory_order_relaxed), files = I.fromFile.load(); bool heard = false; I.open.store(run, std::memory_order_release);
  FxAudio *const net = files || hosted || frames > 256 ? nullptr : network.load(std::memory_order_acquire); const int places = I.places.load(std::memory_order_relaxed), tracks = net ? int(SeanceOuts) : int(SeanceLanes); const bool wholeFile = files && !I.fileApart.load(std::memory_order_acquire), mirror = wholeFile && places > 0;   // mirror: a piece rendered in one, before there were more speakers: all of it on each
  uint8_t outs[SeanceLanes]; for (int k = 0; k < SeanceLanes; ++k) outs[k] = (mirror ? I.everywhere : net ? I.partOuts : I.outs)[size_t(k)].load(std::memory_order_relaxed);
  const uint16_t present = speakerPresent(); const bool many = chans && frames <= 512 && SpeakerTracks::spreads(outs, mirror ? places : tracks, present) && (!wholeFile || mirror); bool laned = true;
  float *lanes[SeanceLanes]; for (int k = 0; k < SeanceLanes; ++k) { lanes[k] = net ? I.netLane[k % LifebloodLanes] : I.laneMix[k]; if (many) std::fill(lanes[k], lanes[k] + frames * 2, 0.f); }
  if (files) {
    if (run || drop) { const int64_t at = I.filePlayed.load(std::memory_order_relaxed), have = (drop ? queued : I.fileMade.load(std::memory_order_acquire)) - at; const int n = int(std::clamp<int64_t>(have, 0, frames)); std::fill(o, o + frames * 2, 0.f); for (int i = 0; i < n * 2; ++i) o[i] = I.file[size_t((at + i / 2) & (FileRing - 1)) * 2 + size_t(i & 1)]; if (many && mirror) { for (int k = 0; k < places; ++k) std::copy(o, o + frames * 2, lanes[k]); } else if (many) for (int i = 0; i < n; ++i) { const int16_t *q = I.fileParts.data() + size_t((at + i) & (FileRing - 1)) * SeanceLanes * 2; for (int k = 0; k < SeanceLanes; ++k) { lanes[k][i * 2] = float(q[k * 2]) / 32768; lanes[k][i * 2 + 1] = float(q[k * 2 + 1]) / 32768; } } if (drop) for (int i = 0; i < n; ++i) { const float g = 1 - float(i + 1) / float(n); o[i * 2] *= g; o[i * 2 + 1] *= g; if (many) for (int k = 0; k < SeanceLanes; ++k) { lanes[k][i * 2] *= g; lanes[k][i * 2 + 1] *= g; } } I.filePlayed.store(drop ? queued : at + n, std::memory_order_release); heard = n > 0; } else std::fill(o, o + frames * 2, 0.f);
  } else {
    if (run && I.on <= 0) I.perfNew = true;   // (PLAY: a performance begins with its first section)
    if (run && I.mailMutex.try_lock()) { if (I.mail.full && (I.mail.now || I.player.ended()) && I.mail.score->firstLeft.load(std::memory_order_acquire) <= 0) { if (I.mail.now) I.player.letGo(.5f); I.player.begin(I.mail.score); I.mail.full = I.mail.now = false; I.section.store(I.player.playing()->section, std::memory_order_relaxed); if (I.perfNew && !hosted) { I.perfNew = false; I.perfFrom.store(I.keptTo.load(std::memory_order_relaxed), std::memory_order_release); I.perfs.fetch_add(1, std::memory_order_release); } I.begun.fetch_add(1, std::memory_order_release); } I.mailMutex.unlock(); }
    if (!run && I.on > 0) I.player.letGo(3); I.on = run ? 1.f : 0.f; I.player.strain(I.load); const float space = I.space.load(std::memory_order_relaxed); I.player.space(hosted ? 0.f : space); if (net) { I.netRun = run; if (!many) net->render(o, frames); else if (!net->render(o, frames, I.netLane, LifebloodLanes)) laned = false; heard = true; } else heard = I.player.render(o, frames, run, many ? lanes : nullptr, sends); if (sends) for (int i = 0; i < frames * 2; ++i) sends[i] *= std::isfinite(sends[i]) ? space : 0.f; if (run && I.player.playing()) I.at = float(I.player.at());   // (STOP: what sounds dies away)
  }
  const float want = I.level.load(std::memory_order_relaxed); if (!net) for (int i = 0; i < frames; ++i) { I.lv += std::clamp(want - I.lv, -1.f / 2048, 1.f / 2048); const float g = I.lv * I.lv * 1.5625f; o[i * 2] *= g; o[i * 2 + 1] *= g; if (many) I.gains[i] = g; if (sends) { sends[i * 2] *= g; sends[i * 2 + 1] *= g; } }
  if (!hosted && I.fxMutex.try_lock()) { if (I.fxFresh) { I.master.take(I.fxNext); I.inFile = I.fileNext; I.fxFresh = false; } I.fxMutex.unlock(); }
  const bool fx = !hosted && !I.master.idle(), keeps = !hosted && !files && (run || I.quietFor < Sr);   // (after STOP: until a second of silence)
  if (many && net) std::fill(I.gains, I.gains + frames, 1.f); int64_t to = I.keptTo.load(std::memory_order_relaxed); const auto keep_ = [&](const float *x, int n) { for (int i = 0; i < n * 2; ++i) I.kept[size_t((to + i / 2) % KeepFrames) * 2 + size_t(i & 1)].store(int16_t(x[i] * 32767), std::memory_order_relaxed); to += n; };
  for (int at = 0; at < frames; at += 256) {   // the master effects, then the limiter; what A keeps is taken after them, or before
    const int n = std::min(256, frames - at); float *const x = o + at * 2; if (fx && keeps && !I.inFile) { float bare[512]; std::copy(x, x + n * 2, bare); I.bareLimit.run(bare, n); keep_(bare, n); }
    if (fx) { I.master.run(x, n, many ? I.fxGain + at : nullptr, many ? I.backs + at * 2 : nullptr, many ? I.rooms + at * 2 : nullptr); if (many) for (int i = at; i < at + n; ++i) I.gains[i] *= I.fxGain[i]; } I.limit.run(x, n); if (keeps && !(fx && !I.inFile)) keep_(x, n); }
  if (keeps) I.keptTo.store(to, std::memory_order_release);
  if (run && !files) I.quietFor = 0; else { float pk = 0; for (int i = 0; i < frames * 2; ++i) pk = std::max(pk, std::fabs(o[i])); I.quietFor = files ? 1 << 30 : pk > .0002f && keeps ? 0 : std::min(1 << 30, I.quietFor + frames); }
  I.sounds.store(!hosted && !files && I.quietFor < Sr, std::memory_order_release);
  if (many) { SpeakerTracks::Block b; b.frames = frames; b.tracks = mirror ? places : tracks; b.lane = lanes; b.dry = I.gains; b.out = outs; float sent[SeanceLanes]; if (fx) { for (int k = 0; k < b.tracks; ++k) sent[k] = SpeakerTracks::sent(lanes[k], frames, 1); b.delay = I.backs; b.reverb = I.rooms; b.delaySent = b.reverbSent = sent; b.delayTail = granolaDelayTail(I.master.seen); b.reverbTail = granolaReverbTail(I.master.seen); } if (laned) I.spread.mix(b, chans, present); else for (int i = 0; i < frames; ++i) { chans[i * SpeakerChannels] += o[i * 2]; chans[i * SpeakerChannels + 1] += o[i * 2 + 1]; } }   // (a network giving no lanes yet: its mix on 1-2)
  for (int i = 0; i < frames; ++i) { const float l = std::fabs(o[i * 2]), r = std::fabs(o[i * 2 + 1]); I.pkL = std::max(I.pkL, l); I.pkR = std::max(I.pkR, r); I.wavePk = std::max({I.wavePk, l, r}); if (++I.waveN >= 2205) { I.waveN = 0; I.wave[size_t(I.waveAt)] = I.wavePk; I.waveAt = (I.waveAt + 1) % 96; I.wavePk = 0; } }
  if ((I.since += frames) >= 1470 && I.viewMutex.try_lock()) { I.since = 0; auto &v = I.view; v.say.fill(nullptr); v.by.fill(nullptr); v.recipe.fill(nullptr); v.meter.fill(0); if (!files) { I.player.sounding(v.say.data(), v.meter.data(), int(v.say.size()), v.by.data(), v.recipe.data()); if (I.player.playing()) v.seconds = I.player.playing()->seconds; } for (int k = 0; k < 96; ++k) v.wave[size_t(k)] = I.wave[size_t((I.waveAt + k) % 96)]; v.left = I.pkL; v.right = I.pkR; v.ready = heard; I.pkL *= .6f; I.pkR *= .6f; I.viewMutex.unlock(); }
  I.load += (float((now() - t0) * Sr / frames) - I.load) * .05f; if (auto *rec = recorder.load(std::memory_order_acquire)) { const float *stems[StudioStemSlots]{}; rec->block(o, frames, stems, run); } return many;
}
} // namespace amalthea
