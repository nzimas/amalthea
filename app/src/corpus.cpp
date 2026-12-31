// SPDX-License-Identifier: GPL-3.0-or-later
// CORPUS's wishes, creatures, store and voices (corpus.hpp; docs/CORPUS.md).
#include "corpus.hpp"
#include "corpus_dsp.hpp"
#include "granola_synth.h"
#include "vault_rom.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <filesystem>
#include <fstream>
#include <list>
#include <map>
#include <mutex>
#include <set>
#include <thread>
#if defined(__linux__)
#include <sys/resource.h>
#include <sys/syscall.h>
#include <unistd.h>
#endif
namespace fs = std::filesystem;
namespace amalthea {
using namespace corpus;
namespace {
using Clock = std::chrono::steady_clock;
constexpr int Offsets[CorpusCreature::Zones] = {0, 6, -6, 12, -12, 18, -18};
constexpr int Tries = 9, Candidates = 5, Enough = 12;
constexpr uintmax_t LargestFile = 48u << 20;   // (about three minutes: a passage, not a recording session)
float hertz(float note) { return 440 * std::exp2((note - 69) / 12); }
int nearestNote(float hz) { return std::clamp(int(std::lround(69 + 12 * std::log2(std::max(20.f, hz) / 440))), 24, 96); }
uint32_t stir(uint32_t s, uint32_t by) { uint64_t x = (uint64_t(s) << 32 | by) * 0x9e3779b97f4a7c15ull;x ^= x >> 31;x *= 0xbf58476d1ce4e5b9ull;x ^= x >> 29;return uint32_t(x) ? uint32_t(x) : 1; }
const Recipe &at(int r) { return recipes()[size_t(std::clamp(r, 0, int(recipes().size()) - 1))]; }

// ---- a note made endless (Brick's voices only read it)
CorpusZone zoneOf(const corpus::Voice &v, int note) {
  CorpusZone z;z.note = note;const Recipe &r = v.recipe;const float hz = hertz(float(note));
  Stereo x;size_t loop = 0;
  if (!r.sustains) {
    x = render(v, hz, .1f);
    float top = 0;for (size_t i = 0; i < x.size(); ++i) top = std::max({top, std::fabs(x.l[i]), std::fabs(x.r[i])});
    size_t end = x.size();while (end > 1024 && std::fabs(x.l[end - 1]) < top * .0012f && std::fabs(x.r[end - 1]) < top * .0012f) --end;
    x.resize(end);for (size_t i = 0; i < std::min<size_t>(400, end); ++i) { const float g = float(i) / 400;x.l[end - 1 - i] *= g;x.r[end - 1 - i] *= g; }
    loop = x.size();
  } else {
    const bool joined = r.method == Gesture || r.method == Splice;
    const size_t fade = size_t((joined ? .02f : .14f) * Rate), from = size_t(std::max(joined ? 0.f : .5f, r.attack + r.decay) * Rate) + fade;
    size_t to = 0;
    if (joined) {   // the phrase comes round by itself, as render() makes it: its own length exactly
      const long n = v.phrase, f = std::min(n / 3, long((r.method == Gesture ? .08f : .004f) * Rate));to = from + size_t(std::max(1024L, n - f));
      x = render(v, hz, float(to + 64) / Rate);
    } else {   // where its end meets its beginning best
      const size_t far = from + size_t(2.4f * Rate), near = from + size_t(1.7f * Rate);
      x = render(v, hz, float(far + 64) / Rate);
      auto agree = [&](size_t e, size_t step) { double ab = 0, aa = 1e-12, bb = 1e-12;for (size_t i = 0; i < fade; i += step) { const double a = x.l[from - fade + i] + x.r[from - fade + i], b = x.l[e - fade + i] + x.r[e - fade + i];ab += a * b;aa += a * a;bb += b * b; } return ab / std::sqrt(aa * bb); };
      double most = -2;for (size_t e = near; e <= far; e += 8) if (const double c = agree(e, 16); c > most) { most = c;to = e; }
      const size_t mid = to;for (size_t e = mid - 8; e <= std::min(far, mid + 8); ++e) if (const double c = agree(e, 2); c > most) { most = c;to = e; }
    }
    double ab = 0, aa = 1e-12, bb = 1e-12;for (size_t i = 0; i < fade; ++i) { const double a = x.l[from - fade + i] + x.r[from - fade + i], b = x.l[to - fade + i] + x.r[to - fade + i];ab += a * b;aa += a * a;bb += b * b; }
    const float like = std::clamp(float(ab / std::sqrt(aa * bb)), 0.f, 1.f);
    for (size_t i = 0; i < fade; ++i) {   // as loud throughout, however alike the two are
      const float in = .5f - .5f * std::cos(3.14159265f * (float(i) + .5f) / float(fade)), out = 1 - in, g = 1 / std::sqrt(in * in + out * out + 2 * like * in * out);
      for (auto *c : {&x.l, &x.r}) (*c)[to - fade + i] = g * (out * (*c)[to - fade + i] + in * (*c)[from - fade + i]);
    }
    x.resize(to);loop = from;
  }
  z.frames = uint32_t(x.size());z.loop = uint32_t(loop);z.pcm.resize(x.size() * 2);
  for (size_t i = 0; i < x.size(); ++i) { z.pcm[i * 2] = int16_t(std::lrint(std::clamp(x.l[i], -1.f, 1.f) * 32767));z.pcm[i * 2 + 1] = int16_t(std::lrint(std::clamp(x.r[i], -1.f, 1.f) * 32767)); }
  return z;
}

// ---- files: little records, read back only when every byte is there
template <class T> void put(std::ostream &o, const T &v) { o.write(reinterpret_cast<const char *>(&v), sizeof v); }
template <class T> bool take(std::istream &i, T &v) { return bool(i.read(reinterpret_cast<char *>(&v), sizeof v)); }
void putText(std::ostream &o, const std::string &s) { put(o, uint32_t(s.size()));o.write(s.data(), std::streamsize(s.size())); }
bool takeText(std::istream &i, std::string &s) { uint32_t n = 0;if (!take(i, n) || n > 4096) return false;s.resize(n);return bool(i.read(&s[0], n)); }
template <class T> void putMany(std::ostream &o, const std::vector<T> &v) { put(o, uint32_t(v.size()));o.write(reinterpret_cast<const char *>(v.data()), std::streamsize(v.size() * sizeof(T))); }
template <class T> bool takeMany(std::istream &i, std::vector<T> &v, uint32_t most) { uint32_t n = 0;if (!take(i, n) || n > most) return false;v.resize(n);return !n || bool(i.read(reinterpret_cast<char *>(v.data()), std::streamsize(n * sizeof(T)))); }
constexpr uint32_t CreatureMark = 0x31505243, MeasureMark = 0x314d5243, End = 0x444e4521;   // CRP1, CRM1
uint32_t shape() { return uint32_t(sizeof(Hit) + 1000 * sizeof(Held) + 100000 * sizeof(Air) + 10000000 * sizeof(Unit)); }   // (measured by a build with other records: measured again)

void putCreature(std::ostream &o, const CorpusCreature &c) {
  put(o, CreatureMark);put(o, c.key);put(o, c.wish.seed);put(o, c.wish.recipe);put(o, c.wish.locks);put(o, uint8_t(c.wish.curated));put(o, c.wish.pick);put(o, c.wish.parent);
  putText(o, at(c.recipe).name);put(o, int32_t(c.recipe));put(o, int32_t(c.middle));put(o, uint8_t(c.sustains));put(o, c.release);put(o, c.middleHz);put(o, c.seed);
  auto parent = [&](const CorpusParent &p) { putText(o, p.file);put(o, int32_t(p.index)); };
  for (auto &p : c.part) parent(p);
  put(o, uint32_t(c.pieces.size()));for (auto &p : c.pieces) parent(p);
  for (auto &z : c.zone) { put(o, int32_t(z.note));put(o, z.frames);put(o, z.loop);putMany(o, z.pcm); }
  put(o, End);
}
std::shared_ptr<CorpusCreature> takeCreature(std::istream &i) {
  auto c = std::make_shared<CorpusCreature>();uint32_t mark = 0, n = 0;uint8_t curated = 0, sustains = 0;int32_t recipe = 0, middle = 0;std::string name;
  if (!take(i, mark) || mark != CreatureMark || !take(i, c->key) || !take(i, c->wish.seed) || !take(i, c->wish.recipe) || !take(i, c->wish.locks) || !take(i, curated) || !take(i, c->wish.pick) || !take(i, c->wish.parent)) return nullptr;
  if (!takeText(i, name) || !take(i, recipe) || !take(i, middle) || !take(i, sustains) || !take(i, c->release) || !take(i, c->middleHz) || !take(i, c->seed)) return nullptr;
  auto parent = [&](CorpusParent &p) { int32_t k = 0;if (!takeText(i, p.file) || !take(i, k)) return false;p.index = k;return true; };
  for (auto &p : c->part) if (!parent(p)) return nullptr;
  if (!take(i, n) || n > 256) return nullptr;
  c->pieces.resize(n);for (auto &p : c->pieces) if (!parent(p)) return nullptr;
  for (auto &z : c->zone) { int32_t k = 0;if (!take(i, k) || !take(i, z.frames) || !take(i, z.loop) || !takeMany(i, z.pcm, 60u * Rate) || z.pcm.size() != size_t(z.frames) * 2 || z.loop > z.frames || z.frames < 16) return nullptr;z.note = k; }
  if (!take(i, mark) || mark != End || !std::isfinite(c->release) || !std::isfinite(c->middleHz)) return nullptr;
  c->wish.curated = curated;c->sustains = sustains;c->recipe = std::clamp(int(recipe), 0, int(recipes().size()) - 1);c->middle = middle;c->release = std::clamp(c->release, .01f, 20.f);
  c->ready.store(CorpusCreature::Zones, std::memory_order_release);
  return c;
}
std::string fileName(uint64_t key) { char b[32];std::snprintf(b, sizeof b, "%016llx.creature", static_cast<unsigned long long>(key));return b; }

Stereo readSample(const std::string &path) {
  std::vector<float> v;int rate = 0;std::string e;Stereo s;
  if (!harvest::readWav(path, v, rate, e) || rate < 8000 || rate > 200000) return s;
  if (rate != Rate) {
    harvest::Pcm q;q.rate = rate;q.channels = 2;q.data.reserve(v.size());for (float f : v) q.data.push_back(int16_t(std::lrint(std::clamp(f, -1.f, 1.f) * 32767)));
    s.l = harvest::resample(q, 0, Rate);s.r = harvest::resample(q, 1, Rate);s.resize(std::min(s.l.size(), s.r.size()));return s;
  }
  s.resize(v.size() / 2);for (size_t i = 0; i < s.size(); ++i) { s.l[i] = std::isfinite(v[2 * i]) ? v[2 * i] : 0;s.r[i] = std::isfinite(v[2 * i + 1]) ? v[2 * i + 1] : 0; }
  return s;
}
} // namespace

// ---------------------------------------------------------------- wishes and recipes
uint64_t CorpusWish::key() const {
  if (!seed) return 0;
  uint64_t h = 0xcbf29ce484222325ull;
  auto mix = [&](uint64_t v) { for (int i = 0; i < 8; ++i) { h ^= v >> (8 * i) & 255;h *= 0x100000001b3ull; } };
  mix(seed);mix(uint64_t(recipe));mix(locks);mix(curated);mix(curated ? pick : 0);mix(parent);
  return h ? h : 1;
}
int corpusRecipes() { return int(recipes().size()); }
const char *corpusRecipeName(int r) { return at(r).name; }
const char *corpusMethodName(int r) { return methodName(at(r).method); }
bool corpusSameMethod(int a, int b) { return at(a).method == at(b).method; }
int corpusRecipeRoles(int r) { return at(r).method == Body ? 2 : 3; }
const char *corpusRoleName(int r, int role) { return roleName(at(r).method, role); }
int corpusRecipeStyle(int r) {
  const Recipe &q = at(r);const std::string n = q.name;
  if (n == "BASS") return GsyBass;
  if (n == "PLUCK" || n == "MALLET" || n == "WOOD") return GsyPluck;
  if (n == "KEYS" || n == "CUT" || n == "SHARDS") return GsyKeys;
  if (n == "STRUCK") return GsyBell;
  if (n == "GONG") return GsyMetal;
  if (n == "PIPE" || n == "SPOKEN") return GsyLead;
  if (n == "PHRASE" || n == "MURMUR" || n == "PATCHWORK") return GsyTexture;   // (a phrase takes its time)
  return q.sustains ? GsyPad : GsyKeys;
}
int corpusRecipeOctave(int r) { const Recipe &q = at(r);return std::clamp(int(std::lround((69 + 12 * std::log2(std::sqrt(q.low * q.high) / 440) - 55) / 12)), -2, 2); }
int corpusDrawRecipe(uint32_t seed, int like) {
  const Method m = like >= 0 ? at(like).method : Method(stir(seed, 77) % uint32_t(Methods));
  std::vector<int> of;for (int r = 0; r < corpusRecipes(); ++r) if (at(r).method == m) of.push_back(r);
  return of[stir(seed, 78) % of.size()];
}
std::string CorpusCreature::parent(int role) const {
  std::string p = role >= 0 && role < CorpusRoles ? part[size_t(role)].file : "";
  if (role == Noise && p.empty() && !pieces.empty()) p = pieces.back().file;
  p = fs::path(p).stem().string();for (auto &c : p) c = char(std::toupper(static_cast<unsigned char>(c)));
  return p;
}

// ---------------------------------------------------------------- the store
struct CorpusStore::Impl {
  struct Entry { std::string rel, path;uintmax_t size = 0;int64_t time = 0;bool measured = false;Material m; };
  struct Growing { std::shared_ptr<CorpusCreature> c;corpus::Voice v; };
  std::mutex lock;std::condition_variable bell;std::thread thread;bool quit = false, running = false;std::atomic<bool> nothing{false}, over{false};   // nothing: no wish, no creature under way
  std::string folder, samples;
  std::map<int, CorpusWish> slot;
  std::map<uint64_t, std::shared_ptr<CorpusCreature>> here;std::deque<uint64_t> recent;
  std::atomic<bool> lost{false};
  std::set<uint64_t> kept;                 // named by a session before they were on the card
  View seen;
  std::mutex card;                         // moving and writing creatures
  // the thread's own
  std::vector<Entry> entry;Collection all;std::vector<int> of;bool stale = true;   // of: which entry each measured file is
  std::list<Growing> growing;
  std::map<uint64_t, int> failed;          // nothing came of it with so many files measured
  std::list<std::pair<std::string, Stereo>> open;   // samples read lately
  Clock::time_point looked{};bool everLooked = false, cacheRead = false, cacheBroken = false;
  std::map<std::string, Entry> cache;

  View view() { std::lock_guard<std::mutex> l(lock);return seen; }
  // How far the creature asked for has come: the first samples heard (when they must be), then its candidates. Never backwards.
  float heardShare = 0;   // the thread's own
  void onTheWay(uint64_t key, float p, bool hearing = false) {
    std::lock_guard<std::mutex> l(lock);
    if (seen.key != key) { seen.key = key;seen.progress = 0;heardShare = 0; }
    if (hearing) heardShare = .4f;
    seen.progress = std::max(seen.progress, std::min(1.f, hearing ? heardShare * p : heardShare + (1 - heardShare) * p));
  }
  // ---- the samples and what they are worth
  void look() {
    std::vector<Entry> now;std::error_code ec;
    for (const char *shelf : {"MUSIC", "VOICES"}) {
      fs::recursive_directory_iterator it(fs::path(samples) / shelf, fs::directory_options::skip_permission_denied, ec), end;
      for (; !ec && it != end; it.increment(ec)) {
        std::error_code e2;if (!it->is_regular_file(e2)) continue;
        const auto &p = it->path();auto x = p.extension().string();for (auto &c : x) c = char(std::tolower(static_cast<unsigned char>(c)));
        if (x != ".wav" || p.filename().string()[0] == '.') continue;
        Entry e;e.path = p.string();e.rel = fs::path(p).lexically_relative(samples).string();e.size = fs::file_size(p, e2);e.time = int64_t(fs::last_write_time(p, e2).time_since_epoch().count());
        if (e.size > LargestFile || e.rel.size() > 1000) continue;
        now.push_back(std::move(e));
      }
      ec.clear();
    }
    // In an order of its own, so that the first dozen measured come from all over.
    std::sort(now.begin(), now.end(), [](const Entry &a, const Entry &b) { const auto x = std::hash<std::string>()(a.rel), y = std::hash<std::string>()(b.rel);return x != y ? x < y : a.rel < b.rel; });
    if (!cacheRead) readCache();
    for (auto &e : now) {
      const Entry *was = nullptr;for (auto &o : entry) if (o.rel == e.rel) was = &o;
      if (!was || !was->measured) { auto c = cache.find(e.rel);if (c != cache.end()) was = &c->second; }
      if (was && was->measured && was->size == e.size && was->time == e.time) { e.measured = true;e.m = was->m; }
    }
    bool same = now.size() == entry.size();for (size_t i = 0; same && i < now.size(); ++i) same = now[i].rel == entry[i].rel && now[i].size == entry[i].size && now[i].time == entry[i].time;
    if (!same) { entry = std::move(now);stale = true;failed.clear(); }
    cache.clear();
    looked = Clock::now();everLooked = true;tell();
  }
  void tell() { std::lock_guard<std::mutex> l(lock);seen.files = int(entry.size());seen.measured = int(std::count_if(entry.begin(), entry.end(), [](const Entry &e) { return e.measured; }));seen.looked = everLooked; }
  fs::path cachePath() const { return fs::path(folder) / "MEASURED"; }
  static void putEntry(std::ostream &o, const Entry &e) {
    put(o, MeasureMark);putText(o, e.rel);put(o, uint64_t(e.size));put(o, e.time);put(o, e.m.seconds);put(o, e.m.colour);putMany(o, e.m.hits);putMany(o, e.m.held);putMany(o, e.m.air);putMany(o, e.m.units);put(o, End);
  }
  void readCache() {
    cacheRead = true;std::ifstream i(cachePath(), std::ios::binary);if (!i) return;
    uint32_t mark = 0, s = 0;if (!take(i, mark) || mark != MeasureMark || !take(i, s) || s != shape()) { cacheBroken = true;return; }
    while (i.peek() != EOF) {
      Entry e;uint64_t size = 0;
      if (!take(i, mark) || mark != MeasureMark || !takeText(i, e.rel) || !take(i, size) || !take(i, e.time) || !take(i, e.m.seconds) || !take(i, e.m.colour) || !takeMany(i, e.m.hits, 4096) || !takeMany(i, e.m.held, 65536) || !takeMany(i, e.m.air, 65536) || !takeMany(i, e.m.units, 65536) || !take(i, mark) || mark != End) { cacheBroken = true;break; }
      e.size = size;e.measured = true;e.m.name = e.rel;cache[e.rel] = std::move(e);
    }
  }
  bool ready() {   // the folder there: made only where there are samples (never on an empty mount point)
    std::error_code ec;if (!fs::is_directory(samples, ec)) return false;
    fs::create_directories(fs::path(folder) / "CREATURES", ec);fs::create_directories(fs::path(folder) / "PASSING", ec);
    return fs::is_directory(fs::path(folder) / "CREATURES", ec);
  }
  void remember(const Entry &e) {
    if (!ready()) return;
    std::error_code ec;const bool fresh = cacheBroken || !fs::exists(cachePath(), ec);
    if (fresh) {
      std::ofstream o(cachePath(), std::ios::binary | std::ios::trunc);put(o, MeasureMark);put(o, shape());for (auto &q : entry) if (q.measured) putEntry(o, q);
      cacheBroken = false;
    } else { std::ofstream o(cachePath(), std::ios::binary | std::ios::app);putEntry(o, e); }
  }
  bool measureOne() {
    for (auto &e : entry) if (!e.measured) {
      const Stereo x = readSample(e.path);e.m = measure(x, e.rel);e.measured = true;stale = true;   // (one that cannot be read is worth nothing, and is not read again)
      remember(e);tell();return true;
    }
    return false;
  }
  const Collection &collection() {
    if (stale) { stale = false;all.files.clear();of.clear();for (int i = 0; i < int(entry.size()); ++i) if (entry[size_t(i)].measured) { all.files.push_back(entry[size_t(i)].m);of.push_back(i); } }
    return all;
  }
  Stereo excerpt(int file, long from, long frames) {
    Stereo y;y.resize(size_t(std::max(0L, frames)));
    const auto &path = entry[size_t(of[size_t(file)])].path;auto it = std::find_if(open.begin(), open.end(), [&](auto &p) { return p.first == path; });
    if (it == open.end()) { open.emplace_front(path, readSample(path));if (open.size() > 6) open.pop_back(); } else open.splice(open.begin(), open, it);
    const Stereo &x = open.front().second;
    for (long i = std::max(0L, -from); i < frames && from + i < long(x.size()); ++i) { y.l[size_t(i)] = x.l[size_t(from + i)];y.r[size_t(i)] = x.r[size_t(from + i)]; }
    return y;
  }

  // ---- creatures
  std::shared_ptr<CorpusCreature> load(uint64_t key) {
    std::lock_guard<std::mutex> c(card);
    for (const char *where : {"CREATURES", "PASSING"}) { std::ifstream i(fs::path(folder) / where / fileName(key), std::ios::binary);if (!i) continue;auto r = takeCreature(i);if (r && r->key == key) return r; }
    return nullptr;
  }
  std::shared_ptr<CorpusCreature> known(uint64_t key) { { std::lock_guard<std::mutex> l(lock);auto i = here.find(key);if (i != here.end()) return i->second; } for (auto &g : growing) if (g.c->key == key) return g.c;return load(key); }
  void publish(const std::shared_ptr<CorpusCreature> &c) {
    std::lock_guard<std::mutex> l(lock);
    if (!here.count(c->key)) recent.push_back(c->key);
    here[c->key] = c;
    for (size_t n = recent.size(); recent.size() > 10 && n--;) { const auto k = recent.front();recent.pop_front();if (here[k]->whole()) here.erase(k);else recent.push_back(k); }
  }
  void file(const CorpusCreature &c) {
    if (!ready()) return;
    std::lock_guard<std::mutex> k(card);bool keep;{ std::lock_guard<std::mutex> l(lock);keep = kept.count(c.key) != 0; }
    const auto path = fs::path(folder) / (keep ? "CREATURES" : "PASSING") / fileName(c.key);const auto next = path.string() + ".next";bool good;
    { std::ofstream o(next, std::ios::binary | std::ios::trunc);putCreature(o, c);o.flush();good = bool(o); }
    std::error_code ec;if (good) fs::rename(next, path, ec);else fs::remove(next, ec);
    if (keep && (!good || ec)) lost = true;
  }
  int fileOf(const std::string &rel) { for (int i = 0; i < int(of.size()); ++i) if (entry[size_t(of[size_t(i)])].rel == rel) return i;return -1; }
  // What a parent hands down, as this collection knows it; a part whose sample is gone is drawn anew.
  Creature inherited(const CorpusCreature &p, int &locks) {
    Creature g;g.recipe = p.recipe;g.seed = p.seed;g.middle = p.middleHz;const Method m = at(p.recipe).method;const bool joined = m == Gesture || m == Splice;
    auto part = [&](const CorpusParent &q, size_t (*many)(const Material &)) { Part r{fileOf(q.file), q.index};if (r.file < 0 || q.index < 0 || size_t(q.index) >= many(all.files[size_t(r.file)])) r = {};return r; };
    auto units = [](const Material &x) { return x.units.size(); };
    g.a = part(p.part[Attack], joined ? +units : m == Body && at(p.recipe).sustains ? +[](const Material &x) { return x.air.size(); } : +[](const Material &x) { return x.hits.size(); });
    g.b = part(p.part[Main], +[](const Material &x) { return x.held.size(); });
    g.c = part(p.part[Noise], +[](const Material &x) { return x.air.size(); });
    for (auto &q : p.pieces) { const Part r = part(q, +units);if (r.file < 0) { g.pieces.clear();break; } g.pieces.push_back(r); }
    if (g.a.file < 0) locks &= ~(1 << Attack);
    if (g.b.file < 0) locks &= ~(1 << Main);
    if (joined ? g.pieces.empty() : g.c.file < 0 && !p.part[Noise].file.empty()) locks &= ~(1 << Noise);
    return g;
  }
  bool chosen(const CorpusWish &w, uint32_t seed, Creature &g) {
    int locks = w.locks;std::shared_ptr<CorpusCreature> p;Creature from;
    if (locks && w.parent && (p = known(w.parent))) from = inherited(*p, locks); else locks = 0;
    g = from;if (choose(all, w.recipe, seed, g, locks)) { if (locks & 1 << Main) g.middle = from.middle;return true; }
    for (int r = 0; r < corpusRecipes(); ++r) { g = {};if (choose(all, (w.recipe + r) % corpusRecipes(), seed, g, 0)) return true; }   // (a tiny collection has not everything)
    return false;
  }
  std::shared_ptr<CorpusCreature> creatureOf(const CorpusWish &w, const Creature &g) {
    auto c = std::make_shared<CorpusCreature>();c->wish = w;c->key = w.key();c->recipe = g.recipe;c->seed = g.seed;c->middleHz = g.middle;c->middle = nearestNote(g.middle);c->sustains = at(g.recipe).sustains;c->release = at(g.recipe).release;
    auto name = [&](const Part &p) { return p.file < 0 ? CorpusParent{} : CorpusParent{entry[size_t(of[size_t(p.file)])].rel, p.index}; };
    c->part = {name(g.a), name(g.b), name(g.c)};for (auto &p : g.pieces) c->pieces.push_back(name(p));
    return c;
  }
  bool stillWanted(uint64_t key) { std::lock_guard<std::mutex> l(lock);if (quit) return false;for (auto &s : slot) if (s.second.key() == key) return true;return false; }
  bool breed(const CorpusWish &w) {
    collection();if (all.files.empty()) return false;
    const auto loader = [this](int f, long from, long n) { return excerpt(f, from, n); };
    struct One { Creature g;corpus::Voice v;CorpusZone z;Verdict d; };std::vector<One> brood;
    const int tries = w.curated ? Tries : 3, wanted = w.curated ? Candidates : 1;
    auto along = [&](int t, float part) { const int good = int(std::count_if(brood.begin(), brood.end(), [](const One &o) { return !o.d.refused; }));onTheWay(w.key(), .9f * std::min(1.f, std::max((float(good) + part) / float(wanted), (float(t) + part) / float(tries)))); };
    along(0, 0);
    for (int t = 0; t < tries && int(std::count_if(brood.begin(), brood.end(), [](const One &o) { return !o.d.refused; })) < (w.curated ? Candidates : 1); ++t) {
      if (t && !stillWanted(w.key())) return true;   // (another was asked for meanwhile)
      One o;if (!chosen(w, stir(w.seed, uint32_t(t)), o.g)) continue;
      along(t, .3f);o.v = prepare(all, o.g, loader);along(t, .7f);o.v.seed = o.g.seed;const int note = nearestNote(o.g.middle);
      if (w.curated) {
        std::vector<Colour> parents;const auto &fb = all.files[size_t(o.g.b.file)];parents.push_back(fb.held[size_t(o.g.b.index)].colour);if (o.g.a.file >= 0) parents.push_back(all.files[size_t(o.g.a.file)].colour);
        o.d = judge(o.v, render(o.v, hertz(float(note)), 1.6f), hertz(float(note)), parents);
      }
      brood.push_back(std::move(o));
      if (!w.curated) break;
    }
    if (brood.empty()) return false;
    // The best first, each unlike those before it; with every one refused, the least bad.
    std::stable_sort(brood.begin(), brood.end(), [](const One &a, const One &b) { return !a.d.refused != !b.d.refused ? !a.d.refused : a.d.score > b.d.score; });
    if (w.curated) for (size_t i = 1; i < brood.size() && i < size_t(CorpusBrood); ++i) {
      auto twin = [&](const One &o) { for (size_t j = 0; j < i; ++j) if (colourDistance(o.d.colour, brood[j].d.colour) < 2.5f) return true;return false; };
      for (size_t k = i; k < brood.size(); ++k) if (!brood[k].d.refused && !twin(brood[k])) { std::rotate(brood.begin() + long(i), brood.begin() + long(k), brood.begin() + long(k) + 1);break; }
    }
    const int offered = w.curated ? CorpusBrood : 1;
    for (int n = 0; n < offered; ++n) {   // the one asked for first
      CorpusWish q = w;q.pick = uint8_t(w.curated ? (w.pick + n) % CorpusBrood : 0);One &o = brood[q.pick % brood.size()];
      if (n && known(q.key())) continue;
      auto c = creatureOf(q, o.g);c->zone[0] = zoneOf(o.v, c->middle);c->ready.store(1, std::memory_order_release);
      publish(c);growing.push_back({c, o.v});
    }
    for (auto g = growing.begin(); growing.size() > 9 && g != growing.end();) {   // (one passed over long ago: bred again if it is ever asked for)
      if (g->c.use_count() > 2) { ++g;continue; }
      std::lock_guard<std::mutex> l(lock);const auto k = g->c->key;here.erase(k);recent.erase(std::remove(recent.begin(), recent.end(), k), recent.end());g = growing.erase(g);
    }
    return true;
  }
  bool growOne() {   // a note more: of a creature that plays first, else of the newest
    if (growing.empty()) return false;
    auto g = std::prev(growing.end());for (auto i = growing.begin(); i != growing.end(); ++i) if (i->c.use_count() > 2) g = i;
    auto &c = *g->c;const int n = c.ready.load(std::memory_order_relaxed);
    if (n < CorpusCreature::Zones) { c.zone[size_t(n)] = zoneOf(g->v, std::clamp(c.middle + Offsets[n], 12, 120));c.ready.store(n + 1, std::memory_order_release); }
    if (c.whole()) { file(c);growing.erase(g); }
    return true;
  }
  bool slotless() { std::lock_guard<std::mutex> l(lock);return slot.empty(); }
  void run() {
#if defined(__linux__)
    setpriority(PRIO_PROCESS, id_t(syscall(SYS_gettid)), 12);
#endif
    { std::error_code ec;const auto passing = fs::path(folder) / "PASSING";   // this run begins with none
      std::vector<fs::path> old;for (fs::directory_iterator i(passing, ec), end; !ec && i != end; i.increment(ec)) if (i->path().filename().string().find(".creature") != std::string::npos) old.push_back(i->path());
      for (auto &p : old) fs::remove(p, ec); }
    for (;;) {
      CorpusWish w;bool any = false;
      {
        std::lock_guard<std::mutex> l(lock);if (quit) return;
        for (auto &s : slot) if (const auto k = s.second.key(); k && !here.count(k)) { const auto f = failed.find(k);if (f != failed.end() && f->second == seen.measured) continue;w = s.second;any = true;break; }
        seen.breeding = any;if (any) nothing = false;
      }
      const auto age = Clock::now() - looked;
      if (any) {
        if (auto c = known(w.key())) { publish(c);continue; }   // (a session's: no sample need be left)
        if (!everLooked || age > std::chrono::seconds(20)) look();
        const int measured = view().measured, files = view().files;
        if (measured < std::min(Enough, files)) { onTheWay(w.key(), float(measured) / float(std::min(Enough, files)), true);measureOne();continue; }
        if (!breed(w)) { failed[w.key()] = measured;std::lock_guard<std::mutex> l(lock);seen.barren = measured == files; } else { std::lock_guard<std::mutex> l(lock);seen.barren = false; }
        continue;
      }
      if (!everLooked) { look();continue; }
      if (growOne()) continue;
      nothing = slotless();
      if (measureOne()) continue;
      open.clear();
      if (age > std::chrono::seconds(seen.barren ? 3 : 60)) { look();continue; }
      std::unique_lock<std::mutex> l(lock);bell.wait_for(l, std::chrono::milliseconds(seen.barren ? 1000 : 5000));
    }
  }
};
CorpusStore::CorpusStore() : impl(new Impl) {}
CorpusStore::~CorpusStore() { close(); }
CorpusStore &CorpusStore::get() { static CorpusStore s;return s; }
void CorpusStore::open(const std::string &folder, const std::string &samples) {
  auto &I = *impl;if (I.running && I.quit) close();   // (it was being let go)
  if (I.running) return;
  I.folder = folder;I.samples = samples;I.quit = false;I.running = true;I.everLooked = false;I.cacheRead = I.cacheBroken = false;I.seen = {};
  I.nothing = I.over = false;I.thread = std::thread([&I] { I.run();I.over = true; });
}
void CorpusStore::open() {
  if (impl->running && !impl->quit) return;
  const std::string folder = vaultRomFolder("CORPUS", "AMALTHEA_CORPUS");const char *s = std::getenv("AMALTHEA_CORPUS_SAMPLES");
  open(folder, s ? std::string(s) : (fs::path(folder).parent_path() / "SAMPLES").string());
}
void CorpusStore::close() {
  auto &I = *impl;if (!I.running) return;
  { std::lock_guard<std::mutex> l(I.lock);I.quit = true; } I.bell.notify_all();I.thread.join();I.running = false;
  I.slot.clear();I.here.clear();I.recent.clear();I.kept.clear();I.entry.clear();I.all.files.clear();I.of.clear();I.stale = true;I.growing.clear();I.failed.clear();I.open.clear();I.cache.clear();
}
bool CorpusStore::letGo() {
  auto &I = *impl;if (!I.running) return true;
  if (!I.quit) { if (!I.nothing) return false;{ std::lock_guard<std::mutex> l(I.lock);I.quit = true; } I.bell.notify_all(); }
  if (!I.over) return false;
  close();return true;
}
void CorpusStore::want(int slot, const CorpusWish &w) { { std::lock_guard<std::mutex> l(impl->lock);auto &s = impl->slot[slot];if (s == w) return;s = w; } impl->bell.notify_all(); }
void CorpusStore::rest(int slot) { std::lock_guard<std::mutex> l(impl->lock);impl->slot.erase(slot); }
std::shared_ptr<const CorpusCreature> CorpusStore::find(uint64_t key) { std::lock_guard<std::mutex> l(impl->lock);auto i = impl->here.find(key);if (i == impl->here.end()) return nullptr;return i->second; }
CorpusStore::View CorpusStore::view() { return impl->view(); }
bool CorpusStore::lost() { return impl->lost.exchange(false); }
bool CorpusStore::keep(const std::vector<uint64_t> &keys) {
  auto &I = *impl;if (!I.running) return true;
  bool good = true;std::lock_guard<std::mutex> c(I.card);
  for (const auto k : keys) {
    if (!k) continue;
    { std::lock_guard<std::mutex> l(I.lock);I.kept.insert(k); }
    std::error_code ec;const auto to = fs::path(I.folder) / "CREATURES" / fileName(k), from = fs::path(I.folder) / "PASSING" / fileName(k);
    if (fs::exists(to, ec) || !fs::exists(from, ec)) continue;
    fs::rename(from, to, ec);if (ec) { good = false;I.lost = true; }
  }
  return good;
}

// ---------------------------------------------------------------- played
CorpusVoices::CorpusVoices(std::shared_ptr<const CorpusCreature> c, int n) : creature(std::move(c)), capacity(size_t(std::max(1, n))) { waiting.reserve(capacity); }
bool CorpusVoices::note(int delay, int length, int note, int velocity) { if (waiting.size() >= capacity) return false;waiting.push_back({std::max(0, delay), std::max(1, length), note, velocity});return true; }
void CorpusVoices::release() { waiting.clear();for (auto &v : voice) if (v.zone) v.left = 0; }
int CorpusVoices::active() const { int n = int(waiting.size());for (auto &v : voice) n += v.zone != nullptr;return n; }
void CorpusVoices::start(const Waiting &w, int offset) {
  const int have = creature->ready.load(std::memory_order_acquire);if (have < 1) return;
  const CorpusZone *z = &creature->zone[0];for (int i = 1; i < have; ++i) if (std::abs(creature->zone[size_t(i)].note - w.note) < std::abs(z->note - w.note)) z = &creature->zone[size_t(i)];
  int sounding = 0;Voice *free = nullptr, *old = nullptr, *faint = &voice[0];
  for (auto &v : voice) { if (!v.zone) { if (!free) free = &v;continue; } if (!v.dying) { ++sounding;if (!old || v.at > old->at) old = &v; } if (v.level * v.gain < faint->level * faint->gain) faint = &v; }
  if (sounding >= Voices && old) old->dying = true;   // (its last few milliseconds)
  Voice &v = free ? *free : *faint;v = Voice();
  const float vel = float(std::clamp(w.velocity, 1, 127)) / 127;
  v.zone = z;v.speed = std::exp2(double(w.note - z->note) / 12);v.gain = .12f + .88f * std::pow(vel, 1.4f);v.level = 1;v.left = w.length;v.wait = offset;
  v.fall = std::exp(-6.9f / (std::max(.02f, creature->release * 1.6f) * float(Rate)));
  v.dark = 1 - std::exp(-6.2831853f * std::min(18000.f, 1500 * std::exp2(3.6f * vel)) / float(Rate));
}
void CorpusVoices::block(float *o) {
  std::fill(o, o + Block * 2, 0.f);
  for (size_t i = 0; i < waiting.size();) { if (waiting[i].delay < Block) { start(waiting[i], waiting[i].delay);waiting[i] = waiting.back();waiting.pop_back(); } else { waiting[i].delay -= Block;++i; } }
  for (auto &v : voice) {
    if (!v.zone) continue;
    const CorpusZone &z = *v.zone;const int16_t *p = z.pcm.data();const long frames = long(z.frames), loop = long(z.loop), round = frames - loop;
    const bool endless = round > 0;
    auto index = [&](long i) { return i < frames ? i : endless ? loop + (i - loop) % round : -1; };
    for (int i = v.wait; i < Block; ++i) {
      if (!endless && v.at >= double(frames)) { v.zone = nullptr;break; }
      const long k = long(v.at);const float f = float(v.at - double(k));
      const long at[4] = {k > 0 ? k - 1 : 0, k, index(k + 1), index(k + 2)};float s[2];
      for (int c = 0; c < 2; ++c) {
        const float a = p[at[0] * 2 + c], b = p[at[1] * 2 + c], d = at[2] < 0 ? 0.f : p[at[2] * 2 + c], e = at[3] < 0 ? 0.f : p[at[3] * 2 + c];
        const float c1 = .5f * (d - a), c2 = a - 2.5f * b + 2 * d - .5f * e, c3 = .5f * (e - a) + 1.5f * (b - d);
        s[c] = (((c3 * f + c2) * f + c1) * f + b) * (1.f / 32768);
      }
      const float g = v.gain * v.level;v.l += v.dark * (s[0] * g - v.l);v.r += v.dark * (s[1] * g - v.r);
      o[i * 2] += v.l;o[i * 2 + 1] += v.r;
      v.at += v.speed;if (endless) while (v.at >= double(frames)) v.at -= double(round);
      if (v.left > 0) --v.left;else if (creature->sustains) v.level *= v.fall;
      if (v.dying) v.level -= 1.f / 200;
      if (v.level < 2e-4f) { v.zone = nullptr;break; }
    }
    v.wait = 0;
  }
}
} // namespace amalthea
