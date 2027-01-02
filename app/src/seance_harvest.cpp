// SPDX-License-Identifier: GPL-3.0-or-later
// Who fills SEANCE's store (seance_harvest.hpp).
#include "seance_harvest.hpp"
#include "harvest_sources.hpp"
#include <algorithm>
#include <chrono>
#include <map>
#include <random>
#ifdef __linux__
#include <sys/resource.h>
#include <sys/syscall.h>
#include <unistd.h>
#endif
namespace amalthea {
namespace {
using namespace seance_make; using Clock = std::chrono::steady_clock;
constexpr const char *Agent = "sound-client/1.0";   // the Archive is told nothing about the app
constexpr double Window = 75;                        // seconds of a recording that are listened to
std::string nameOf(const Slot &s) { return std::string(s.name) + "|" + s.terms; }
std::vector<std::string> termsOf(const Slot &s) { std::vector<std::string> v; const std::string t = s.terms; for (size_t a = 0; a <= t.size();) { const size_t b = std::min(t.find('|', a), t.size()); if (b > a) v.push_back(t.substr(a, b - a)); a = b + 1; } return v; }
}
Slot seance_make::foundNext(const FoundStore &store, const std::vector<std::string> &skip) {
  const auto all = store.list(); auto left = [&](const Slot &s) { return std::find(skip.begin(), skip.end(), nameOf(s)) == skip.end(); };
  auto fits = [&](const Slot &s, bool fresh) { int n = 0; for (const auto &f : *all) n += foundFits(s, *f) && (!fresh || store.fresh(f->id)); return n; };
  Slot best{nullptr, "", 0, ""}; int least = 99;
  for (int f = KfFound; f <= KfLastFound; ++f) {   // (two of its sounds may not be one and the same: then it lacks the one there is least of)
    const auto slots = foundSlots(f); if (!store.choose(slots, 1).empty()) continue; int lacks = 0, few = 1 << 20; Slot first{nullptr, "", 0, ""}; bool empty = false;
    for (const auto &s : slots) { if (!s.must) continue; const int n = fits(s, false); lacks += n == 0; if (!left(s) || (empty && n)) continue; if ((n == 0 && !empty) || n < few) { first = s; few = n; empty = n == 0; } }
    if (first.name && (!lacks || empty) && std::max(1, lacks) < least) { least = std::max(1, lacks); best = first; } }
  if (best.name) return best;
  for (int f = KfFound; f <= KfLastFound; ++f) for (const auto &s : foundSlots(f)) if (left(s) && !fits(s, true)) return s;
  for (const auto &s : foundGuests()) if (left(s) && !fits(s, true)) return s;
  return best;
}
SeanceHarvest::SeanceHarvest() : dice((uint64_t(std::random_device{}()) << 32) ^ std::random_device{}()) { thread = std::thread([this] { run(); finished = true; }); }
SeanceHarvest::~SeanceHarvest() { { std::lock_guard<std::mutex> l(m); quit = true; } wake.notify_all(); if (thread.joinable()) thread.join(); }
void SeanceHarvest::end() { { std::lock_guard<std::mutex> l(m); quit = true; } wake.notify_all(); foundStore().place(""); }   // (the store's list is let go; the files stay)
void SeanceHarvest::submit(const SeanceHarvestInputs &i) { foundStore().place(i.folder); std::lock_guard<std::mutex> l(m); in = i; }
SeanceCollecting SeanceHarvest::report() const {
  SeanceCollecting c; c.forms = foundForms(); c.sounds = int(foundStore().list()->size()); std::lock_guard<std::mutex> l(m); c.busy = what != nullptr; c.what = what; c.done = done; c.why = in.why ? in.why : trouble; return c; }
void SeanceHarvest::tell(const char *w, float d) { std::lock_guard<std::mutex> l(m); what = w; done = d; }
bool SeanceHarvest::rest(double seconds) { std::unique_lock<std::mutex> l(m); return !wake.wait_for(l, std::chrono::duration<double>(seconds), [&] { return quit.load(); }); }   // false: it is to end
// One sound for this: at most five of its words, three recordings of each. True: it has one
bool SeanceHarvest::collect(const Slot &s) {
  auto &store = foundStore(); harvest::Http http; SeanceHarvestInputs i; { std::lock_guard<std::mutex> l(m); i = in; } http.setDns(i.dns); http.cancel = &quit; http.agent = Agent; http.within = "archive.org"; harvest::SourceContext cx; cx.http = &http; cx.cancel = &quit; cx.rng = &dice;
  // between two steps: a rest, longer while a piece plays, and as long as its sounds are made. False: not now
  auto pause = [&] { for (int guard = 0; guard < 600; ++guard) { { std::lock_guard<std::mutex> l(m); i = in; } if (quit || i.why || i.folder.empty()) return false; if (!rest(i.playing ? 3 : .3)) return false; if (!i.loading) return true; } return false; };
  auto terms = termsOf(s); for (size_t k = terms.size(); k > 1; --k) std::swap(terms[k - 1], terms[size_t(dice.below(int(k)))]); terms.resize(std::min<size_t>(terms.size(), 5)); int silent = 0, step = 0; const float steps = float(terms.size() * 3 + 1); tell(s.name, .02f);
  for (const auto &term : terms) {
    if (!pause()) return false; std::string error; const auto may = harvest::searchFree(cx, s.kind, term, error); if (may.empty()) { if (error != "NOTHING FOUND" && ++silent > 1) { std::lock_guard<std::mutex> l(m); trouble = "NO ANSWER"; return false; } step += 3; continue; } { std::lock_guard<std::mutex> l(m); trouble = nullptr; } int tried = 0;
    for (auto one : may) {
      if (tried >= 3) break; if (store.had(one.id)) continue; ++tried; tell(s.name, std::min(.95f, float(++step) / steps)); if (!pause()) return false; harvest::Fetched f; if (!harvest::fetchFree(cx, one, s.kind, Window, f, error)) continue; if (!pause()) return false;
      Found g; std::vector<int16_t> x; std::string why; if (!cutFound(f.pcm, s.kind, s.seconds, dice, g, x, why)) continue; f = {}; g.term = term; g.title = one.title; g.who = one.who; g.licence = one.licence; g.url = one.url; g.source = one.id; if (!foundFits(s, g)) continue;
      if (!store.room(foundIn(i.sessions))) { std::lock_guard<std::mutex> l(m); trouble = "STORE FULL"; return false; } if (quit || !pause()) return false; if (store.keep(g, x, why)) { tell(s.name, 1); return true; } std::lock_guard<std::mutex> l(m); trouble = "SD CARD FULL OR GONE"; return false; } }
  return false;
}
void SeanceHarvest::run() {
#ifdef __linux__
  setpriority(PRIO_PROCESS, id_t(syscall(SYS_gettid)), 19);
#endif
  auto &store = foundStore(); std::map<std::string, Clock::time_point> later; double wait = 30;   // later: what nothing was found for is left alone for a while
  while (!quit) {
    tell(nullptr, 0); SeanceHarvestInputs i; { std::lock_guard<std::mutex> l(m); i = in; } if (!i.folder.empty() && !store.known()) store.read(); if (i.folder.empty() || i.why || i.loading) { if (!rest(.5)) return; continue; }
    std::vector<std::string> skip; for (const auto &q : later) if (q.second > Clock::now()) skip.push_back(q.first); const auto next = foundNext(store, skip); if (!next.name) { { std::lock_guard<std::mutex> l(m); trouble = nullptr; } if (!rest(5)) return; continue; }
    if (collect(next)) { wait = 30; if (!rest(i.playing ? 8 : 1)) return; continue; }
    tell(nullptr, 0); bool stuck, broken; { std::lock_guard<std::mutex> l(m); stuck = trouble != nullptr; broken = in.why || in.folder.empty() || in.loading; } if (!stuck && broken) continue;   // (it was not let finish: the same again, later)
    if (!stuck) { later[nameOf(next)] = Clock::now() + std::chrono::minutes(10); if (!rest(2)) return; continue; }
    for (double x = 0; x < wait; x += 1) if (!rest(1)) return; wait = std::min(300., wait * 2); }   // (nobody answers, or there is no room: less and less often)
}
}
