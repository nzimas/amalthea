// ORCHESTRA's loops between the card and the audio (orchestra_loops.hpp).
#include "orchestra_loops.hpp"
#include "studio_recorder.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fcntl.h>
#include <filesystem>
#include <unistd.h>
namespace amalthea {
namespace fs = std::filesystem;
namespace {
constexpr int Header = 44;
constexpr int64_t Margin = 4096;   // frames the reader keeps clear of what the audio is reading

void put32(uint8_t *b, uint32_t v) { for (int i = 0; i < 4; ++i) b[i] = uint8_t(v >> (8 * i)); }
void put16(uint8_t *b, uint32_t v) { b[0] = uint8_t(v);b[1] = uint8_t(v >> 8); }
uint32_t get32(const uint8_t *b) { return uint32_t(b[0]) | uint32_t(b[1]) << 8 | uint32_t(b[2]) << 16 | uint32_t(b[3]) << 24; }

bool readAll(int fd, void *to, size_t bytes, int64_t at) {
  auto *b = static_cast<uint8_t *>(to);
  while (bytes) {
    const ssize_t got = pread(fd, b, bytes, off_t(at));
    if (got <= 0) return false;
    b += got;at += got;bytes -= size_t(got);
  }
  return true;
}
} // namespace

std::string orchestraFolder(const std::string &card) { return card.empty() ? std::string() : (fs::path(card) / "AMALTHEA" / "ORCHESTRA").string(); }
std::string orchestraLoopPath(const std::string &card, uint64_t id, bool start) {
  char b[40];std::snprintf(b, sizeof b, "%016llx%s.wav", static_cast<unsigned long long>(id), start ? "-start" : "");
  return (fs::path(orchestraFolder(card)) / "LOOPS" / b).string();
}

// ---------------------------------------------------------------- the files
bool orchestraWriteWav(const std::string &path, const std::vector<int16_t> &pcm, std::string &error, const float *gain) {
  const std::string next = path + ".next";
  const int fd = ::open(next.c_str(), O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0644);
  if (fd < 0) { error = "CANNOT WRITE THE CARD";return false; }
  const uint32_t bytes = uint32_t(pcm.size() * 2);
  uint8_t h[Header];
  std::memcpy(h, "RIFF", 4);put32(h + 4, 36 + bytes + (gain ? 12 : 0));std::memcpy(h + 8, "WAVEfmt ", 8);put32(h + 16, 16);put16(h + 20, 1);put16(h + 22, 2);
  put32(h + 24, StudioRate);put32(h + 28, StudioRate * 4);put16(h + 32, 4);put16(h + 34, 16);std::memcpy(h + 36, "data", 4);put32(h + 40, bytes);
  auto writeAll = [&](const void *from, size_t n) {
    auto *b = static_cast<const uint8_t *>(from);
    while (n) { const ssize_t put = ::write(fd, b, n);if (put <= 0) return false;b += put;n -= size_t(put); }
    return true;
  };
  bool ok = writeAll(h, sizeof h);
  // a slice at a time, each on the card before the next: the loops playing keep their turn at it
  constexpr size_t Slice = 512 * 1024;
  const auto *b = reinterpret_cast<const uint8_t *>(pcm.data());   // (little-endian machines)
  for (size_t at = 0; ok && at < bytes; at += Slice) {
    ok = writeAll(b + at, std::min<size_t>(Slice, bytes - at));
#if defined(__linux__)
    if (ok) ok = fdatasync(fd) == 0;
#endif
  }
  if (gain && ok) { uint8_t t[12];std::memcpy(t, "gain", 4);put32(t + 4, 4);std::memcpy(t + 8, gain, 4);ok = writeAll(t, sizeof t); }
  ok = (fsync(fd) == 0) && ok;
  ok = (::close(fd) == 0) && ok;
  if (ok) ok = std::rename(next.c_str(), path.c_str()) == 0;
  if (!ok) { std::remove(next.c_str());error = "CARD FULL OR AWAY"; }
  return ok;
}

bool orchestraWavFrames(const std::string &path, int64_t &frames) {
  const int fd = ::open(path.c_str(), O_RDONLY | O_CLOEXEC);
  if (fd < 0) return false;
  uint8_t h[Header];
  bool ok = readAll(fd, h, sizeof h, 0) && !std::memcmp(h, "RIFF", 4) && !std::memcmp(h + 36, "data", 4) && h[22] == 2 && h[34] == 16;
  if (ok) { frames = int64_t(get32(h + 40) / 4);ok = lseek(fd, 0, SEEK_END) >= Header + frames * 4; }
  ::close(fd);
  return ok;
}

// ---------------------------------------------------------------- a take made a loop
std::shared_ptr<const OrchestraPcm> orchestraMake(OrchestraLoop &loop, const float *clean, const float *ring, bool endless) {
  const int64_t n = loop.frames, t = loop.tail;
  std::vector<float> folded(clean, clean + n * 2), tail(ring, ring + t * 2);
  if (endless) {   // (it passes into its own start, and is no louder there)
    for (int64_t i = 0; i < t * 2; ++i) tail[size_t(i)] *= orchestraSeamOut(i / 2);
    for (int64_t i = 0; i < std::min(n, OrchestraSeam) * 2; ++i) folded[size_t(i)] *= orchestraSeamIn(i / 2);
  }
  for (int64_t i = 0; i < t; ++i) { const int64_t x = i % n;folded[size_t(x * 2)] += tail[size_t(i * 2)];folded[size_t(x * 2 + 1)] += tail[size_t(i * 2 + 1)]; }
  float peak = 1e-6f;
  for (int64_t i = 0; i < n * 2; ++i) peak = std::max(peak, std::max(std::fabs(folded[size_t(i)]), std::fabs(clean[i])));
  for (int64_t i = 0; i < t * 2; ++i) peak = std::max(peak, std::fabs(tail[size_t(i)]));
  // the whole of the 16 bits, whatever the level it was played at (a near-silent take is not blown up)
  const float up = std::min(.98f / peak, 32.f);
  loop.gain = 1 / up;
  uint32_t rng = uint32_t(loop.id) | 1u;
  auto noise = [&] { rng ^= rng << 13;rng ^= rng >> 17;rng ^= rng << 5;return float(rng) * (1.f / 4294967296.f); };
  auto quantise = [&](float x) { return int16_t(std::clamp(std::lround(x * up * 32767.f + noise() - noise()), -32768L, 32767L)); };
  auto pcm = std::make_shared<OrchestraPcm>();
  pcm->folded.resize(size_t(n * 2));pcm->start.resize(size_t((n + t) * 2));
  for (int64_t i = 0; i < n * 2; ++i) { pcm->folded[size_t(i)] = quantise(folded[size_t(i)]);pcm->start[size_t(i)] = quantise(clean[i]); }
  for (int64_t i = 0; i < t * 2; ++i) pcm->start[size_t(n * 2 + i)] = quantise(tail[size_t(i)]);
  // measured: what is below 120 Hz, what is between 200 and 500 Hz, and all of it (mono; two poles each)
  auto pole = [](float hz) { return 1 - std::exp(-2 * 3.14159265f * hz / float(StudioRate)); };
  const float a120 = pole(120), a200 = pole(200), a500 = pole(500);
  float l1 = 0, l2 = 0, m1 = 0, m2 = 0, h1 = 0;double low = 0, mid = 0, all = 0;
  std::array<float, OrchestraWave> peaks{};float top = 1e-6f;
  for (int64_t i = 0; i < n; ++i) {
    const float x = (folded[size_t(i * 2)] + folded[size_t(i * 2 + 1)]) * .5f;
    l1 += a120 * (x - l1);l2 += a120 * (l1 - l2);
    m1 += a500 * (x - m1);m2 += a500 * (m1 - m2);h1 += a200 * (m2 - h1);
    const float band = m2 - h1;
    low += double(l2) * l2;mid += double(band) * band;
    all += (double(folded[size_t(i * 2)]) * folded[size_t(i * 2)] + double(folded[size_t(i * 2 + 1)]) * folded[size_t(i * 2 + 1)]) * .5;
    auto &p = peaks[size_t(i * OrchestraWave / n)];
    p = std::max(p, std::max(std::fabs(folded[size_t(i * 2)]), std::fabs(folded[size_t(i * 2 + 1)])));top = std::max(top, p);
  }
  loop.low = float(low / double(n));loop.mid = float(mid / double(n));loop.all = float(all / double(n));
  for (size_t k = 0; k < peaks.size(); ++k) loop.wave[k] = uint8_t(std::lround(255 * std::sqrt(peaks[k] / top)));
  return pcm;
}

// ---------------------------------------------------------------- a stream
void OrchestraStream::add(int64_t at, int n, float *to) const {
  const float g = source.gain * (1.f / 32767.f);
  for (int i = 0; i < n; ++i) {
    const size_t x = size_t((at + i) & (Ring - 1)) * 2;
    to[i * 2] += float(ring[x]) * g;to[i * 2 + 1] += float(ring[x + 1]) * g;
  }
}

OrchestraDeck::OrchestraDeck() : scratch(size_t(OrchestraStream::Chunk * 2)), mix(size_t(OrchestraStream::Chunk * 2)) {
  static_assert((OrchestraStream::Ring & (OrchestraStream::Ring - 1)) == 0, "a power of two");
  readThread = std::thread([this] { reader(); });
  writeThread = std::thread([this] { writer(); });
}
OrchestraDeck::~OrchestraDeck() {
  quit = true;jobReady.notify_all();
  readThread.join();writeThread.join();
  for (auto &s : stream) closeFiles(s);
}

void OrchestraDeck::setCard(const std::string &r) {
  std::lock_guard<std::mutex> lock(cardMutex);
  if (r == root) return;
  root = r;++cardSerial;
}
std::string OrchestraDeck::card() const { std::lock_guard<std::mutex> lock(cardMutex);return root; }

bool OrchestraDeck::cue(int seat, const OrchestraSource &src) {
  for (auto &s : stream) {
    if (s.state.load() != OrchestraStream::Free) continue;
    if (s.ring.empty()) s.ring.assign(size_t(OrchestraStream::Ring * 2), 0);   // (made once, kept)
    s.seat = seat;s.source = src;s.fromCard = !src.pcm;
    s.pos = 0;s.stop = OrchestraStream::Never;s.begin = 0;s.end = 0;s.stopServed = OrchestraStream::Never;s.stopGranted = OrchestraStream::Never;s.failed = false;
    s.state.store(OrchestraStream::Cued, std::memory_order_release);
    return true;
  }
  return false;
}
void OrchestraDeck::drop(int seat, uint64_t keep, uint64_t alsoKeep) {
  for (auto &s : stream) {
    int cuedState = OrchestraStream::Cued;
    if (s.state.load() == OrchestraStream::Cued && s.seat == seat && s.source.id != keep && s.source.id != alsoKeep) s.state.compare_exchange_strong(cuedState, OrchestraStream::Closing);
  }
}
bool OrchestraDeck::cued(int seat, uint64_t id, bool fromCard, bool orPlaying) const {
  for (auto &s : stream) {
    const int st = s.state.load(std::memory_order_acquire);
    if ((st == OrchestraStream::Cued || (orPlaying && st == OrchestraStream::Playing)) && s.seat == seat && s.source.id == id && (s.fromCard || !fromCard)) return true;
  }
  return false;
}
void OrchestraDeck::reclaim() { for (auto &s : stream) { int done = OrchestraStream::Done;s.state.compare_exchange_strong(done, OrchestraStream::Closing); } }
bool OrchestraDeck::settled() const {
  for (auto &s : stream) if (s.state.load(std::memory_order_acquire) == OrchestraStream::Cued && !s.ready() && !s.failed.load()) return false;
  return true;
}

void OrchestraDeck::closeFiles(OrchestraStream &s) { for (int &f : s.fd) if (f >= 0) { ::close(f);f = -1; } }

// The next stretch of a stream worked out and put into its ring. False: its files cannot be read.
bool OrchestraDeck::fill(OrchestraStream &s, const std::string &card) {
  const auto &src = s.source;const int64_t N = src.frames, T = src.tail, at = s.end.load(), stop = s.stopServed.load();
  const int64_t n = OrchestraStream::Chunk;
  std::fill(mix.begin(), mix.end(), 0);
  // `count` frames of a file (or of the samples in memory) from `from`, added at `to`
  auto part = [&](int which, int64_t from, int64_t count, int64_t to) {
    const int16_t *x = scratch.data();
    if (src.pcm) x = (which ? src.pcm->start : src.pcm->folded).data() + from * 2;
    else {
      if (s.fd[which] < 0) {
        if (card.empty()) return false;
        s.fd[which] = ::open(orchestraLoopPath(card, src.id, which).c_str(), O_RDONLY | O_CLOEXEC);
        if (s.fd[which] < 0) return false;
      }
      if (!readAll(s.fd[which], scratch.data(), size_t(count * 4), Header + from * 4)) return false;
    }
    for (int64_t i = 0; i < count * 2; ++i) mix[size_t(to * 2 + i)] += x[i];
    return true;
  };
  const int64_t built = (T + N - 1) / N;   // the pass from which every part of the tail is there
  int64_t done = 0;
  // the loop itself, pass by pass, to its stop
  while (done < n && at + done < stop) {
    const int64_t x = (at + done) % N, pass = (at + done) / N;
    const int64_t count = std::min({n - done, N - x, stop - (at + done)});
    if (!part(pass >= built ? 0 : 1, x, count, done)) return false;
    done += count;
  }
  // the tails: each pass's rings after it, until they are all in the folded loop (and once it has stopped)
  const int64_t passes = stop / N;   // (Never: more than there will be)
  for (int64_t i = std::max<int64_t>(0, (at - T) / N - 2); i < passes && (i + 1) * N < at + n; ++i) {
    const int64_t from = (i + 1) * N;   // where pass i's tail begins
    int64_t a = std::max(at, from), b = std::min(at + n, from + T);
    while (a < b) {
      const int64_t pass = a / N, passEnd = std::min(b, a < stop ? std::min(stop, (pass + 1) * N) : b);
      const bool inLoop = a < stop && pass >= built;
      if (!inLoop && !part(1, N + (a - from), passEnd - a, a - at)) return false;
      a = passEnd;
    }
  }
  for (int64_t i = 0; i < n; ++i) {
    const size_t r = size_t((at + i) & (OrchestraStream::Ring - 1)) * 2;
    s.ring[r] = int16_t(std::clamp(mix[size_t(i * 2)], -32768, 32767));s.ring[r + 1] = int16_t(std::clamp(mix[size_t(i * 2 + 1)], -32768, 32767));
  }
  s.end.store(at + n);
  return true;
}

void OrchestraDeck::reader() {
  while (!quit.load()) {
    const uint32_t serial = cardSerial.load();const std::string card = this->card();
    OrchestraStream *next = nullptr;int64_t least = OrchestraStream::Never;
    for (auto &s : stream) {
      const int st = s.state.load(std::memory_order_acquire);
      if (st == OrchestraStream::Closing) { closeFiles(s);s.source = OrchestraSource{};s.state.store(OrchestraStream::Free, std::memory_order_release);continue; }
      if (st != OrchestraStream::Cued && st != OrchestraStream::Playing) continue;
      if (s.cardSeen != serial) { closeFiles(s);s.cardSeen = serial;s.failed = false; }   // (the card came or went)
      if (s.failed.load()) continue;
      const int64_t pos = s.pos.load();
      if (pos + Margin < s.begin.load() || pos > s.end.load()) {   // (late, or joined on the way: begun again a little ahead, once)
        const int64_t from = pos + Margin;
        s.begin.store(OrchestraStream::Never);s.end.store(from);s.begin.store(from);
      }
      const int64_t stop = s.stop.load();
      if (stop != s.stopServed.load()) {   // a stop asked for, or taken back: what follows it is made again
        const int64_t from = std::max(pos + Margin, std::min(stop, s.stopServed.load()));
        const bool intime = stop == OrchestraStream::Never || pos + Margin <= stop;
        if (from < s.end.load()) s.end.store(std::max(from, s.begin.load()));
        s.stopServed.store(stop);s.stopGranted.store(intime ? stop : OrchestraStream::Never);
      }
      const int64_t lead = s.end.load() - pos, full = st == OrchestraStream::Cued ? OrchestraStream::Ring / 2 : OrchestraStream::Ring;
      if (lead + OrchestraStream::Chunk > full) continue;
      const int64_t rank = lead + (st == OrchestraStream::Cued ? OrchestraStream::Ring : 0);   // (those playing first)
      if (rank < least) { least = rank;next = &s; }
    }
    if (!next) { std::this_thread::sleep_for(std::chrono::milliseconds(4));continue; }
    if (!fill(*next, card)) { closeFiles(*next);next->failed = true; }
  }
}

// ---------------------------------------------------------------- the writer
void OrchestraDeck::write(Job job) {
  { std::lock_guard<std::mutex> lock(jobMutex);queue.push_back(std::move(job));++jobs; }
  jobReady.notify_one();
}
bool OrchestraDeck::poll(Job &w) {
  std::lock_guard<std::mutex> lock(jobMutex);
  if (results.empty()) return false;
  w = std::move(results.front());results.pop_front();
  return true;
}
void OrchestraDeck::writer() {
  for (;;) {
    Job job;
    {
      std::unique_lock<std::mutex> lock(jobMutex);
      jobReady.wait(lock, [&] { return quit.load() || !queue.empty(); });
      if (queue.empty()) return;   // (what was asked for is written before it goes)
      job = std::move(queue.front());queue.pop_front();
    }
    if (!job.pcm) { job.pcm = orchestraMake(job.loop, job.clean, job.tail, job.endless);job.hold.reset();job.clean = job.tail = nullptr; }
    const std::string card = this->card();
    if (!card.empty()) {
      std::error_code ec;std::string why;
      fs::create_directories(fs::path(orchestraFolder(card)) / "LOOPS", ec);
      job.loop.onCard = !ec && orchestraWriteWav(orchestraLoopPath(card, job.loop.id, true), job.pcm->start, why) && orchestraWriteWav(orchestraLoopPath(card, job.loop.id, false), job.pcm->folded, why);
    }
    std::lock_guard<std::mutex> lock(jobMutex);
    results.push_back(std::move(job));--jobs;
  }
}
} // namespace amalthea
