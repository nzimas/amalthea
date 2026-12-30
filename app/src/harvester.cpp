#include "harvester.hpp"
#include "harvest_sources.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdio>
#include <cstring>
#include <deque>
#include <filesystem>
#include <fstream>
#include <map>
#include <set>
#include <sys/stat.h>
namespace fs = std::filesystem;
namespace amalthea {
namespace harvest { struct HelperFile { const char *name; const unsigned char *data; size_t size; }; extern const HelperFile helperFiles[]; }
using namespace harvest;

const char *harvestSourceName(int source) {
  static const char *n[HarvestSettings::Sources] = {"YOUTUBE", "ARCHIVE", "COMMONS", "STATIONS", "PODCASTS", "RADIO"};
  return source >= 0 && source < HarvestSettings::Sources ? n[source] : "?";
}

std::string HarvestSample::name() const {
  if (!number) return label;
  char b[16];
  std::snprintf(b, sizeof b, "%c%04d", voice ? 'V' : 'M', number);
  return std::string(b) + (label.empty() ? "" : " " + label);
}

std::string harvestFreshFolder(const std::string &card) { return (fs::path(card) / "AMALTHEA" / "HARVESTER" / "FRESH").string(); }
std::string harvestShelfFolder(const std::string &card, bool voices) { return (fs::path(card) / "AMALTHEA" / "SAMPLES" / (voices ? "VOICES" : "MUSIC")).string(); }

namespace {
std::string sidecarPath(const std::string &wav) { return wav.substr(0, wav.size() - 4) + ".txt"; }
std::string hex(const std::array<uint8_t, 48> &p) { static const char *d = "0123456789abcdef"; std::string s; for (auto v : p) { s += d[v >> 4]; s += d[v & 15]; } return s; }
void writeSidecar(const HarvestSample &s, double at) {
  std::ofstream f(sidecarPath(s.path));
  auto clean = [](std::string v) { for (auto &c : v) if (c == '\n' || c == '\r') c = ' '; return v; };
  f << "mode=" << (s.voice ? "VOICES" : "MUSIC") << "\nlabel=" << s.label << "\nsource=" << s.source << "\ntitle=" << clean(s.title)
    << "\nurl=" << clean(s.url) << "\nauthor=" << clean(s.author) << "\nlicense=" << clean(s.license) << "\nat=" << at << "\nseconds=" << s.seconds << "\npeaks=" << hex(s.peaks) << "\n";
}
// "M0012 DRONE.wav" -> 12 (0 when it is not an archive name).
int archiveNumber(const std::string &file, char prefix) {
  if (file.size() < 9 || file[0] != prefix) return 0;
  for (int i = 1; i <= 4; ++i) if (!std::isdigit(uint8_t(file[size_t(i)]))) return 0;
  return std::atoi(file.substr(1, 4).c_str());
}
bool sameFile(const std::string &a, const std::string &b) {
  struct stat sa, sb;
  return !stat(a.c_str(), &sa) && !stat(b.c_str(), &sb) && sa.st_size == sb.st_size && sa.st_mtime <= sb.st_mtime;
}
bool copyFile(const std::string &from, const std::string &to) {
  const std::string part = to + ".part";
  FILE *in = std::fopen(from.c_str(), "rb");
  if (!in) return false;
  FILE *out = std::fopen(part.c_str(), "wb");
  if (!out) { std::fclose(in); return false; }
  std::vector<char> b(1 << 20);
  size_t n; bool ok = true;
  while ((n = std::fread(b.data(), 1, b.size(), in)) > 0) ok = ok && std::fwrite(b.data(), 1, n, out) == n;
  std::fclose(in);
  ok = std::fflush(out) == 0 && ok;
  ok = std::fclose(out) == 0 && ok;
  if (!ok || std::rename(part.c_str(), to.c_str())) { std::remove(part.c_str()); return false; }
  return true;
}
} // namespace

bool readHarvestSidecar(const std::string &wav, HarvestSample &s) {
  s.path = wav;
  std::ifstream f(sidecarPath(wav));
  std::string line;
  bool any = false;
  while (std::getline(f, line)) {
    const size_t eq = line.find('=');
    if (eq == std::string::npos) continue;
    const std::string k = line.substr(0, eq), v = line.substr(eq + 1);
    any = true;
    if (k == "mode") s.voice = v == "VOICES";
    else if (k == "label") s.label = v;
    else if (k == "source") s.source = v;
    else if (k == "title") s.title = v;
    else if (k == "url") s.url = v;
    else if (k == "author") s.author = v;
    else if (k == "license") s.license = v;
    else if (k == "seconds") s.seconds = std::atof(v.c_str());
    else if (k == "peaks" && v.size() >= 96) for (size_t i = 0; i < 48; ++i) s.peaks[i] = uint8_t(std::stoi(v.substr(i * 2, 2), nullptr, 16));
  }
  return any;
}

std::string harvestLabelFolder(const std::string &label) {
  std::string n;
  for (char c : label) {
    const unsigned char u = (unsigned char)c;
    if (c == '/' || c == '\\' || c == ':' || c == '*' || c == '?' || c == '"' || c == '<' || c == '>' || c == '|' || u < 32) c = ' ';
    n += char(std::toupper((unsigned char)c));
  }
  while (!n.empty() && (n.back() == ' ' || n.back() == '.')) n.pop_back();
  while (!n.empty() && (n.front() == ' ' || n.front() == '.')) n.erase(0, 1);
  return n.empty() ? "UNSORTED" : n;
}

int harvestSortArchive(const std::string &card) {
  int moved = 0;
  for (bool voices : {false, true}) {
    const fs::path shelf = harvestShelfFolder(card, voices);
    std::error_code ec;
    std::vector<fs::path> loose;
    for (auto &e : fs::directory_iterator(shelf, ec)) {
      const std::string file = e.path().filename().string();
      if (e.is_regular_file(ec) && file.size() > 4 && file.substr(file.size() - 4) == ".wav" && file[0] != '.' && archiveNumber(file, voices ? 'V' : 'M')) loose.push_back(e.path());
    }
    for (auto &wav : loose) {
      HarvestSample s;
      readHarvestSidecar(wav.string(), s);
      const std::string file = wav.filename().string();
      if (s.label.empty() && file.size() > 10) s.label = file.substr(6, file.size() - 10);   // "M0012 DRONE.wav"
      const fs::path folder = shelf / harvestLabelFolder(s.label), to = folder / file;
      fs::create_directories(folder, ec);
      if (fs::exists(to, ec)) continue;
      fs::rename(wav, to, ec);
      if (ec) continue;
      fs::rename(sidecarPath(wav.string()), sidecarPath(to.string()), ec);
      ++moved;
    }
  }
  return moved;
}

std::vector<HarvestSample> harvestLibrary(const std::string &card, bool voices) {
  std::vector<HarvestSample> out;
  std::error_code ec;
  for (fs::recursive_directory_iterator it(harvestShelfFolder(card, voices), fs::directory_options::skip_permission_denied, ec), end; it != end && !ec; it.increment(ec)) {
    const auto &e = *it;
    const std::string file = e.path().filename().string();
    if (e.is_directory(ec) && file[0] == '.') { it.disable_recursion_pending(); continue; }
    if (file.size() < 5 || file.substr(file.size() - 4) != ".wav" || file[0] == '.') continue;
    HarvestSample s;
    const bool sidecar = readHarvestSidecar(e.path().string(), s);
    s.voice = voices;
    s.kept = true;
    s.number = archiveNumber(file, voices ? 'V' : 'M');
    if (s.label.empty() && file.size() > 10) s.label = file.substr(6, file.size() - 10);
    if (!sidecar || s.seconds <= 0) {
      // A WAV put there by hand: measure it once (and remember, in a sidecar of its own).
      std::vector<float> st; int rate = 0; std::string err;
      if (readWav(s.path, st, rate, err) && rate > 0) {
        s.seconds = double(st.size() / 2) / rate; s.peaks = peaks(st);
        if (s.source.empty()) s.source = "CARD";
        writeSidecar(s, 0);
      }
    }
    out.push_back(s);
  }
  std::sort(out.begin(), out.end(), [](const HarvestSample &a, const HarvestSample &b) { return a.number != b.number ? a.number > b.number : a.path > b.path; });
  return out;
}

// ---- the engine
struct Harvester::Impl {
  Environment env;
  YtDlp ytdlp;
  LoopbackProxy proxy;
  mutable std::mutex m;
  std::condition_variable wake;
  std::vector<HarvestTile> tiles;
  std::vector<std::string> freshPath;       // where each tile's file lives while it is not kept
  std::vector<double> sourceAt;             // its offset into the source (for the sidecar)
  std::vector<std::shared_ptr<std::atomic<bool>>> stop;   // per tile: set to abandon its work
  struct Job { int tile; uint64_t generation; HarvestSettings settings; std::shared_ptr<std::atomic<bool>> stop; };
  std::deque<Job> jobs;
  uint64_t generation = 0;
  int running = 0;
  bool quit = false;
  std::vector<std::thread> workers;
  std::atomic<uint64_t> *changes = nullptr;
  uint64_t fileSerial = 0;
  // This harvest's discovery: candidates per source, what has been used, who has been heard.
  struct Pool { std::vector<Candidate> items; int failures = 0; bool dead = false; };
  // One pool per source and kind of search: a replaced tile may ask with other settings.
  static int poolKey(SourceKind kind, const HarvestSettings &s, bool field = false) {
    if (s.mode == HarvestMode::Voices) return 100 + int(kind);
    if (s.type == MusicType::OneShots) return 200 + 10 * s.kind + int(kind);
    return 1000 + 100 * int(s.music.character) + 10 * int(field) + int(kind);
  }
  // How each way of searching has fared in this harvest: a route whose recordings keep failing the
  // CHARACTER's test is tried less.
  std::map<int, std::pair<int, int>> fared;   // poolKey -> (tried, passed)
  std::map<int, Pool> pools;
  std::mutex poolLock;                      // one search at a time per harvest (yt-dlp is heavy)
  std::set<std::string> used;
  std::map<std::string, int> uploaders;
  std::deque<std::string> lastStations;     // the two listened to last (one may still be on)
  std::vector<std::array<double, 10>> chosen;

  void touch() { if (changes) ++*changes; }
  void setState(int tile, uint64_t gen, HarvestTile::State st) {
    std::lock_guard<std::mutex> l(m);
    if (gen == generation && tile < int(tiles.size()) && tiles[size_t(tile)].state != HarvestTile::Ready) tiles[size_t(tile)].state = st;
    touch();
  }
  void workerLoop(uint64_t seed);
  bool harvestOne(const Job &, Rng &, Http &, HarvestSample &, double &at, std::string &error);
  bool nextCandidate(SourceKind, bool field, const HarvestSettings &, const SourceContext &, Candidate &, std::string &error);
};

Harvester::Harvester() : impl(std::make_shared<Impl>()) { impl->changes = &changes; }
Harvester::~Harvester() {
  {
    std::lock_guard<std::mutex> l(impl->m);
    impl->quit = true;
    for (auto &s : impl->stop) if (s) s->store(true);
  }
  impl->wake.notify_all();
  for (auto &t : impl->workers) if (t.joinable()) t.join();
  impl->proxy.stop();
}

bool Harvester::prepare(const Environment &env, std::string &error) {
  auto &I = *impl;
  I.env = env;
  std::error_code ec;
  fs::create_directories(env.helperRoot + "/tmp", ec);
  fs::create_directories(env.helperRoot + "/lib", ec);
  fs::create_directories(env.helperRoot + "/cache", ec);
  fs::create_directories(harvestFreshFolder(env.cardRoot), ec);
  harvestSortArchive(env.cardRoot);   // samples kept before build 113 into their characters' folders
  // Unpacked copies a killed yt-dlp left behind.
  for (auto &e : fs::directory_iterator(env.helperRoot + "/tmp", ec))
    if (e.path().filename().string().rfind("_MEI", 0) == 0) fs::remove_all(e.path(), ec);
  I.ytdlp.home = env.helperRoot;
  I.ytdlp.exe.clear();
  if (!env.ytDlp.empty()) I.ytdlp.exe = env.ytDlp;
  else {
    // From the card to the helper root (the card's file system may not run programs), with the
    // libraries the Brick lacks.
    const std::string onCard = (fs::path(env.cardRoot) / "AMALTHEA" / "HARVESTER" / "yt-dlp").string();
    const std::string installed = env.helperRoot + "/yt-dlp";
    if (fs::is_regular_file(onCard, ec)) {
      if (!sameFile(onCard, installed) && !copyFile(onCard, installed)) { error = "CANNOT INSTALL YT-DLP"; return false; }
      chmod(installed.c_str(), 0755);
      for (const HelperFile *h = helperFiles; h->name; ++h) {
        const std::string path = env.helperRoot + "/lib/" + h->name;
        if (fs::file_size(path, ec) == h->size && !ec) continue;
        if (FILE *f = std::fopen((path + ".part").c_str(), "wb")) {
          const bool ok = std::fwrite(h->data, 1, h->size, f) == h->size;
          std::fclose(f);
          if (ok) std::rename((path + ".part").c_str(), path.c_str());
        }
      }
      I.ytdlp.exe = installed;
    }
  }
  Http h; h.setDns(env.dns);
  if (!I.proxy.start(h.dns, error)) return false;
  I.ytdlp.proxyPort = I.proxy.port();
  std::lock_guard<std::mutex> l(I.m);
  if (I.workers.empty())
    for (int w = 0; w < 2; ++w) I.workers.emplace_back([&I, seed = env.entropy ^ (0x9e3779b97f4a7c15ull * uint64_t(w + 1))] { I.workerLoop(seed); });
  return true;
}

void Harvester::start(const HarvestSettings &settings) {
  auto &I = *impl;
  std::lock_guard<std::mutex> l(I.m);
  for (auto &s : I.stop) if (s) s->store(true);
  ++I.generation;
  I.jobs.clear();
  // FRESH holds only what is unkept: a new harvest starts it over.
  std::error_code ec;
  for (auto &e : fs::directory_iterator(harvestFreshFolder(I.env.cardRoot), ec)) fs::remove(e.path(), ec);
  const int n = std::clamp(settings.count, 1, 16);
  I.tiles.assign(size_t(n), HarvestTile{});
  I.freshPath.assign(size_t(n), "");
  I.sourceAt.assign(size_t(n), 0);
  I.stop.assign(size_t(n), nullptr);
  {
    std::lock_guard<std::mutex> p(I.poolLock);
    I.pools.clear(); I.used.clear(); I.uploaders.clear(); I.lastStations.clear(); I.chosen.clear(); I.fared.clear();
  }
  for (int t = 0; t < n; ++t) {
    I.tiles[size_t(t)].state = HarvestTile::Waiting;
    I.stop[size_t(t)] = std::make_shared<std::atomic<bool>>(false);
    I.jobs.push_back({t, I.generation, settings, I.stop[size_t(t)]});
  }
  I.touch();
  I.wake.notify_all();
}

void Harvester::replace(int tile, const HarvestSettings &settings) {
  auto &I = *impl;
  std::lock_guard<std::mutex> l(I.m);
  if (tile < 0 || tile >= int(I.tiles.size())) return;
  auto &t = I.tiles[size_t(tile)];
  if (t.state == HarvestTile::Ready && t.sample.kept) return;   // a kept sample is the archive's now
  if (I.stop[size_t(tile)]) I.stop[size_t(tile)]->store(true);
  std::error_code ec;
  if (!I.freshPath[size_t(tile)].empty()) { fs::remove(I.freshPath[size_t(tile)], ec); fs::remove(sidecarPath(I.freshPath[size_t(tile)]), ec); }
  I.freshPath[size_t(tile)].clear();
  for (auto it = I.jobs.begin(); it != I.jobs.end();) it = it->tile == tile ? I.jobs.erase(it) : it + 1;
  t = HarvestTile{};
  t.state = HarvestTile::Waiting;
  I.stop[size_t(tile)] = std::make_shared<std::atomic<bool>>(false);
  I.jobs.push_front({tile, I.generation, settings, I.stop[size_t(tile)]});
  I.touch();
  I.wake.notify_all();
}

void Harvester::cancel() {
  auto &I = *impl;
  std::lock_guard<std::mutex> l(I.m);
  for (auto &s : I.stop) if (s) s->store(true);
  I.jobs.clear();
  for (auto &t : I.tiles) if (t.state != HarvestTile::Ready) t.state = HarvestTile::Empty;
  ++I.generation;
  I.touch();
}

bool Harvester::youtube() const { return impl->ytdlp.ready(); }
bool Harvester::busy() const {
  std::lock_guard<std::mutex> l(impl->m);
  return impl->running > 0 || !impl->jobs.empty();
}
std::vector<HarvestTile> Harvester::tiles() const {
  std::lock_guard<std::mutex> l(impl->m);
  return impl->tiles;
}

bool Harvester::keep(int tile, std::string &error) {
  auto &I = *impl;
  std::lock_guard<std::mutex> l(I.m);
  if (tile < 0 || tile >= int(I.tiles.size()) || I.tiles[size_t(tile)].state != HarvestTile::Ready) return false;
  auto &s = I.tiles[size_t(tile)].sample;
  if (s.kept) return true;
  // Into the folder of the CHARACTER (or TOPIC) it was harvested through; numbered across the shelf.
  const std::string shelf = harvestShelfFolder(I.env.cardRoot, s.voice), folder = (fs::path(shelf) / harvestLabelFolder(s.label)).string();
  std::error_code ec;
  fs::create_directories(folder, ec);
  int next = 1;
  for (fs::recursive_directory_iterator it(shelf, fs::directory_options::skip_permission_denied, ec), end; it != end && !ec; it.increment(ec))
    next = std::max(next, archiveNumber(it->path().filename().string(), s.voice ? 'V' : 'M') + 1);
  HarvestSample kept = s;
  kept.number = next;
  kept.kept = true;
  kept.path = (fs::path(folder) / (kept.name() + ".wav")).string();
  if (std::rename(s.path.c_str(), kept.path.c_str())) { error = "CANNOT KEEP"; return false; }
  std::rename(sidecarPath(s.path).c_str(), sidecarPath(kept.path).c_str());
  s = kept;
  I.touch();
  return true;
}

bool Harvester::unkeep(int tile, std::string &error) {
  auto &I = *impl;
  std::lock_guard<std::mutex> l(I.m);
  if (tile < 0 || tile >= int(I.tiles.size())) return false;
  auto &s = I.tiles[size_t(tile)].sample;
  if (!s.kept || I.freshPath[size_t(tile)].empty()) return false;
  const std::string back = I.freshPath[size_t(tile)];
  if (std::rename(s.path.c_str(), back.c_str())) { error = "CANNOT MOVE"; return false; }
  std::rename(sidecarPath(s.path).c_str(), sidecarPath(back).c_str());
  s.path = back; s.kept = false; s.number = 0;
  I.touch();
  return true;
}

void Harvester::Impl::workerLoop(uint64_t seed) {
  Rng rng(seed ^ uint64_t(std::chrono::steady_clock::now().time_since_epoch().count()));
  Http http;
  for (;;) {
    Job job;
    {
      std::unique_lock<std::mutex> l(m);
      wake.wait(l, [&] { return quit || !jobs.empty(); });
      if (quit) return;
      job = jobs.front();
      jobs.pop_front();
      if (job.generation != generation) continue;
      ++running;
    }
    http.setDns(env.dns);
    http.cancel = job.stop.get();
    HarvestSample sample;
    double at = 0;
    std::string error;
    const bool ok = harvestOne(job, rng, http, sample, at, error);
    std::lock_guard<std::mutex> l(m);
    --running;
    if (job.generation != generation || job.stop->load() || job.tile >= int(tiles.size())) {
      if (ok) { std::error_code ec; fs::remove(sample.path, ec); fs::remove(sidecarPath(sample.path), ec); }
      touch();
      continue;
    }
    auto &t = tiles[size_t(job.tile)];
    if (ok) { t.state = HarvestTile::Ready; t.sample = sample; freshPath[size_t(job.tile)] = sample.path; sourceAt[size_t(job.tile)] = at; }
    else { t.state = HarvestTile::Failed; t.sample = HarvestSample{}; t.sample.label = error; }
    touch();
  }
}

bool Harvester::Impl::nextCandidate(SourceKind kind, bool field, const HarvestSettings &s, const SourceContext &cx, Candidate &out, std::string &error) {
  std::lock_guard<std::mutex> l(poolLock);
  const bool shots = s.mode == HarvestMode::Music && s.type == MusicType::OneShots;
  // One pool per source and kind of search (a replaced tile may ask with other settings).
  Pool &pool = pools[poolKey(kind, s, field)];
  if (pool.dead) { error = "NOTHING FOUND"; return false; }
  const bool music = s.mode == HarvestMode::Music;
  // Refill with fresh searches when the pool runs low.
  for (int tries = 0; pool.items.size() < 3 && tries < 2; ++tries) {
    std::vector<Candidate> found;
    std::string why;
    switch (kind) {
    case SourceKind::YouTube: {
      std::vector<std::string> queries;
      for (int q = 0; q < 4; ++q)
        queries.push_back(shots ? oneShotQuery(s.kind, *cx.rng) : field ? fieldQuery(s.music.character, *cx.rng)
                                : music ? musicQuery(s.music.character, *cx.rng) : voiceQuery(s.topic, *cx.rng));
      found = shots ? searchYouTubeSounds(cx, queries, why) : field ? searchYouTubeField(cx, queries, why) : searchYouTube(cx, s.mode, queries, why);
      break;
    }
    case SourceKind::Archive:
      found = shots ? searchArchive(cx, s.mode, oneShotQuery(s.kind, *cx.rng), why, true)
            : field ? searchArchive(cx, s.mode, passageQuery(s.music.character, *cx.rng), why, false, true)
                    : searchArchive(cx, s.mode, archiveTerm(s.mode, s.topic, s.music.character, *cx.rng), why);
      break;
    case SourceKind::Commons: found = searchCommons(cx, shots ? oneShotQuery(s.kind, *cx.rng) : passageQuery(s.music.character, *cx.rng), shots, why); break;
    case SourceKind::Podcast: found = searchPodcasts(cx, voiceQuery(s.topic, *cx.rng), why); break;
    case SourceKind::Station: found = searchStations(cx, s.music.character, field, why); break;
    case SourceKind::Radio: found = searchRadio(cx, radioTag(s.topic, *cx.rng), why); break;
    default: break;
    }
    if (cx.cancel && cx.cancel->load()) { error = "CANCELLED"; return false; }
    // Stations are few, and always playing something else: once all have been heard, they come round again.
    const bool live = kind == SourceKind::Station;
    if (live && pool.items.empty() && std::all_of(found.begin(), found.end(), [&](const Candidate &c) { return used.count(c.id) > 0; }))
      for (auto &c : found) if (std::find(lastStations.begin(), lastStations.end(), c.id) == lastStations.end()) used.erase(c.id);
    int added = 0;
    for (auto &c : found) {
      if (used.count(c.id)) continue;
      if (music ? !musicPasses(c) : !voicePasses(c)) continue;
      c.score = rankCandidate(c, s.mode);
      pool.items.push_back(c);
      used.insert(c.id);
      ++added;
    }
    if (!added) { error = why.empty() ? "NOTHING FOUND" : why; if (!live && ++pool.failures >= 3) pool.dead = true; }
  }
  if (pool.items.empty()) { if (error.empty()) error = "NOTHING FOUND"; return false; }
  // Qualified randomness, as the desktop's discovery: rank weighs (gently), and a channel already
  // heard in this harvest counts against itself.
  std::vector<double> w;
  for (auto &c : pool.items) {
    const int heard = uploaders.count(c.channel) ? uploaders[c.channel] : 0;
    w.push_back(std::exp((c.score - 1.5 * heard) * 0.8));
  }
  const int k = std::max(0, cx.rng->weighted(w));
  out = pool.items[size_t(k)];
  pool.items.erase(pool.items.begin() + k);
  if (!out.channel.empty()) ++uploaders[out.channel];
  if (kind == SourceKind::Station) { lastStations.push_back(out.id); if (lastStations.size() > 2) lastStations.pop_front(); }
  return true;
}

bool Harvester::Impl::harvestOne(const Job &job, Rng &rng, Http &http, HarvestSample &sample, double &at, std::string &error) {
  const auto &s = job.settings;
  const bool music = s.mode == HarvestMode::Music;
  SourceContext cx{&http, &ytdlp, job.stop.get(), &rng};
  // Where to look: YouTube carries the most, the others widen the net (and stand in without it).
  // DRONE, TEXTURE, NOISE and SPARSE live mostly in recordings of the world (rain, a hum, a weir,
  // drips), so they search those first: all of YouTube with sound words, the Archive's field
  // recordings, Commons. Music of that character is still asked for, less often.
  struct Route { SourceKind kind; bool field; double weight; };
  std::vector<Route> routes;
  const auto &on = s.sources;
  const bool shots = music && s.type == MusicType::OneShots;
  const Character ch = s.music.character;
  const bool worldly = music && !shots && ch != Character::Any && ch != Character::Pitched;
  const bool yt = ytdlp.ready() && on[HarvestSettings::YouTube];
  if (worldly) {
    // TEXTURE is as much composed and synthesized (acousmatic, granular, modular) as found.
    const double musicShare = ch == Character::Texture ? 0.5 : ch == Character::Drone || ch == Character::Sparse ? 0.4 : 0.2;
    if (yt) { routes.push_back({SourceKind::YouTube, true, 0.5 * (1 - musicShare)}); routes.push_back({SourceKind::YouTube, false, 0.5 * musicShare}); }
    if (on[HarvestSettings::Archive]) { routes.push_back({SourceKind::Archive, true, 0.3 * (1 - musicShare)}); routes.push_back({SourceKind::Archive, false, 0.3 * musicShare}); }
    if (on[HarvestSettings::Commons]) routes.push_back({SourceKind::Commons, true, 0.2});
    if (on[HarvestSettings::Stations]) { routes.push_back({SourceKind::Station, true, 0.35 * (1 - musicShare)}); routes.push_back({SourceKind::Station, false, 0.35 * musicShare}); }
  } else {
    if (yt) routes.push_back({SourceKind::YouTube, false, shots ? 0.3 : music ? 0.6 : 0.45});
    if (on[HarvestSettings::Archive]) routes.push_back({SourceKind::Archive, false, shots ? 0.3 : music ? 0.3 : 0.2});
    if (music && on[HarvestSettings::Commons]) routes.push_back({SourceKind::Commons, !shots, shots ? 0.4 : 0.1});
    // (Not for ONE-SHOTS: a station cannot be asked for a KIND.)
    if (music && !shots && on[HarvestSettings::Stations]) { routes.push_back({SourceKind::Station, false, 0.25}); routes.push_back({SourceKind::Station, true, 0.1}); }
    if (!music && on[HarvestSettings::Podcasts]) routes.push_back({SourceKind::Podcast, false, 0.25});
    if (!music && on[HarvestSettings::Radio]) routes.push_back({SourceKind::Radio, false, 0.1});
  }
  if (routes.empty()) { error = "NO SOURCE"; return false; }
  std::string last = "NOTHING FOUND";
  // A CHARACTER refuses most sources, so it may take more of them to find one that passes.
  const int attempts = music && !shots && ch != Character::Any ? 16 : 8;
  for (int attempt = 0; attempt < attempts; ++attempt) {
    if (job.stop->load()) { error = "CANCELLED"; return false; }
    std::vector<double> weights;
    {
      std::lock_guard<std::mutex> l(poolLock);
      for (auto &r : routes) {
        const int key = poolKey(r.kind, s, r.field);
        const auto f = fared.count(key) ? fared[key] : std::pair<int, int>{0, 0};
        // Each pass counts for two tries; a route that never passes keeps 30 % of its share (music is
        // refused more often than rain, and must still be asked).
        weights.push_back(pools[key].dead ? 0.0 : r.weight * std::max(0.3, (1.0 + 2.0 * f.second) / (1.0 + f.first)));
      }
    }
    // HARVEST_ROUTE=music or =field (logs and calibration only) keeps to one kind of search.
    if (const char *only = std::getenv("HARVEST_ROUTE"))
      for (size_t i = 0; i < routes.size(); ++i) if (routes[i].field != (std::string(only) == "field")) weights[i] = 0;
    const int pickRoute = rng.weighted(weights);
    if (pickRoute < 0) break;
    const SourceKind kind = routes[size_t(pickRoute)].kind;
    const bool field = routes[size_t(pickRoute)].field;
    const int routeKey = poolKey(kind, s, field);
    setState(job.tile, job.generation, HarvestTile::Searching);
    Candidate c;
    if (!nextCandidate(kind, field, s, cx, c, last)) continue;
    setState(job.tile, job.generation, HarvestTile::Fetching);
    Fetched f;
    // MUSIC analyses a long stretch (the desktop's excerpt); VOICES a shorter one, cut at pauses.
    // A station plays in real time: 40 s, or MIN and a little more.
    const double stretch = kind == SourceKind::Station ? std::clamp(s.music.minSeconds + 10, 40.0, 70.0) : shots ? 60 : music ? 150 : 100;
    if (!fetchCandidate(cx, c, s.mode, stretch, f, last)) continue;
    if (job.stop->load()) { error = "CANCELLED"; return false; }
    setState(job.tile, job.generation, HarvestTile::Cutting);
    const auto mono = resample(f.pcm, -1, AnalysisRate);
    const auto frames = analyseFrames(mono);
    double start = 0, end = 0;
    std::string label;
    if (shots) {
      // A sound effect is not a voice: a stretch that reads as speech is not one-shot material.
      if (speechLikelihood(frames, 0, frames.count()) > 0.5) { last = "SPEECH"; continue; }
      const auto onsets = detectOnsets(frames.flux, frames.hop);
      const auto regions = oneShotRegions(mono, frames, onsets, s.shotMin, s.shotMax);
      std::vector<std::array<double, 10>> taken;
      { std::lock_guard<std::mutex> l(poolLock); taken = chosen; }
      const int r = drawRegion(regions, taken, rng);   // weighed by the one-shot's own score (clean attack, natural decay)
      if (r < 0) { last = "NO ONE-SHOT"; continue; }
      start = regions[size_t(r)].start; end = regions[size_t(r)].end;
      { std::lock_guard<std::mutex> l(poolLock); chosen.push_back(regions[size_t(r)].d.vector()); }
      label = s.kind ? harvestKindName(s.kind) : "ONE-SHOT";
    } else if (music) {
      const auto onsets = detectOnsets(frames.flux, frames.hop);
      const double duration = double(mono.size()) / AnalysisRate;
      const auto regions = musicRegions(frames, onsets, duration, s.music, rng);
      std::vector<std::array<double, 10>> taken;
      { std::lock_guard<std::mutex> l(poolLock); taken = chosen; }
      const int r = drawRegion(regions, taken, rng);
      { std::lock_guard<std::mutex> l(poolLock); auto &f = fared[routeKey]; ++f.first; f.second += r >= 0; }
      if (std::getenv("HARVEST_DEBUG")) {
        // What the test saw: the median region's descriptors and how many passed.
        int passed = 0; for (auto &g : regions) passed += g.qualified;
        Descriptors m = regions.empty() ? Descriptors{} : regions[regions.size() / 2].d;
        // Which parts of the test the regions failed, counted over all 96.
        std::map<std::string, int> misses;
        for (auto &g : regions) { const auto m = characterMisses(s.music.character, g.d); size_t a = 0;
          while (a < m.size()) { size_t e = m.find(' ', a); if (e == std::string::npos) e = m.size(); ++misses[m.substr(a, e - a)]; a = e + 1; } }
        std::string why; for (auto &k : misses) why += " " + k.first + ":" + std::to_string(k.second);
        if (const char *keep = std::getenv("HARVEST_KEEP")) {
          // A minute from the middle of what was analysed, to measure it again elsewhere.
          const double mid = duration / 2, a = std::max(0.0, mid - 30), z = std::min(duration, mid + 30);
          std::string kept = std::string(keep) + "/" + std::to_string(++fileSerial) + (r >= 0 ? "-pass" : "-fail") + ".wav", e2;
          writeWav24(kept, renderRegion(f.pcm, a, z, 0.01, 0.01), e2);
          std::fprintf(stderr, "  kept %s\n", kept.c_str());
        }
        std::fprintf(stderr, "  misses:%s\n", why.c_str());
        std::fprintf(stderr, "[%s] %s%s %d/%zu passed | sil %.2f on %.2f fl %.2f dr %.2f harm %.2f ps %.2f noisy %.2f rhy %.2f | %s | %s\n",
                     characterName(s.music.character), sourceName(c.kind), field ? " FIELD" : "", passed, regions.size(), m.silence, m.transientDensity, m.flicker, m.drift,
                     m.harmonicity, m.pitchStability, m.noisiness, m.rhythmicity, c.query.c_str(), c.title.c_str());
      }
      // Nothing in this source passed the CHARACTER's test: drop it and try another.
      if (r < 0) { last = "NOTHING TO CUT"; continue; }
      start = regions[size_t(r)].start; end = regions[size_t(r)].end;
      { std::lock_guard<std::mutex> l(poolLock); chosen.push_back(regions[size_t(r)].d.vector()); }
      label = characterName(s.music.character);
    } else {
      // Nothing that is not speech: the whole stretch must read as a voice first.
      if (speechLikelihood(frames, 0, frames.count()) < 0.3) { last = "NOT SPEECH"; continue; }
      const auto phrases = speechPhrases(mono, frames, s.voiceLength, rng);
      if (phrases.empty()) { last = "NO PHRASE"; continue; }
      std::vector<double> w;
      for (auto &p : phrases) w.push_back(std::pow(std::max(1e-4, p.score), 2.4));   // clearer phrases likelier
      const int k = rng.weighted(w);
      if (k < 0) { last = "NO PHRASE"; continue; }
      start = phrases[size_t(k)].start; end = phrases[size_t(k)].end;
      label = harvestTopicName(s.topic);
    }
    // MUSIC fades as the desktop renders (10 / 20 ms); VOICES' cuts already sit in silence.
    // ONE-SHOTS keep their attack: a 1 ms fade in.
    const auto audio = renderRegion(f.pcm, start, end, shots ? 0.001 : music ? 0.010 : 0.005, music ? 0.020 : 0.010);
    if (audio.size() < 2 * 2205) { last = "TOO SHORT"; continue; }
    std::string path;
    {
      std::lock_guard<std::mutex> l(m);
      path = (fs::path(harvestFreshFolder(env.cardRoot)) / ("F" + std::to_string(++fileSerial) + ".wav")).string();
    }
    if (!writeWav24(path, audio, last)) return error = last, false;
    sample = HarvestSample{};
    sample.path = path;
    sample.label = label;
    sample.voice = !music;
    sample.source = sourceName(c.kind);
    sample.title = f.playing.empty() ? c.title : c.title + ": " + f.playing;
    sample.url = f.url.empty() ? c.url : f.url;
    sample.author = f.author;
    sample.license = f.license;
    sample.seconds = double(audio.size() / 2) / OutputRate;
    sample.peaks = peaks(audio);
    at = f.offset + start;
    writeSidecar(sample, at);
    return true;
  }
  error = last;
  return false;
}
} // namespace amalthea
