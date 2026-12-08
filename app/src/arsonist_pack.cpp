// ARSONIST's sample packs (arsonist_pack.hpp).
#include "arsonist_pack.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstring>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
namespace amalthea {

ArsPack::~ArsPack() { if (base) munmap(base, size); }

bool ArsPack::open(const std::string &path, std::string &error) {
  int fd = ::open(path.c_str(), O_RDONLY);
  if (fd < 0) { error = "NO " + path; return false; }
  struct stat st{};
  if (fstat(fd, &st) != 0 || st.st_size < 72) { ::close(fd); error = "BAD PACK " + path; return false; }
  void *m = mmap(nullptr, size_t(st.st_size), PROT_READ, MAP_SHARED, fd, 0);
  ::close(fd);
  if (m == MAP_FAILED) { error = "CANNOT MAP " + path; return false; }
  const uint8_t *p = static_cast<const uint8_t *>(m);
  uint32_t h[6];uint64_t q[2];char nm[33]{};
  std::memcpy(h, p, 24);std::memcpy(q, p + 24, 16);std::memcpy(nm, p + 40, 32);
  bool good = std::memcmp(p, "ARSN", 4) == 0 && h[1] == 1 && h[2] >= 1 && h[2] <= 8 && h[3] == 44100;
  uint64_t need = q[0] + q[1] * h[2] * 2;
  if (!good || need > uint64_t(st.st_size) || 72 + uint64_t(h[4]) * 40 + uint64_t(h[5]) * 48 > q[0]) {
    munmap(m, size_t(st.st_size));error = "BAD PACK " + path;return false;
  }
  base = m;size = size_t(st.st_size);chans = int(h[2]);title = nm;
  inst.resize(h[4]);zone.resize(h[5]);
  std::memcpy(inst.data(), p + 72, inst.size() * sizeof(ArsInstrument));
  std::memcpy(zone.data(), p + 72 + inst.size() * sizeof(ArsInstrument), zone.size() * sizeof(ArsZone));
  pcmBase = reinterpret_cast<const int16_t *>(p + q[0]);
  for (auto &z : zone) {   // a damaged table must not send the audio past the end
    if (z.offset + z.length > q[1]) z.length = z.offset < q[1] ? uint32_t(q[1] - z.offset) : 0;
    if (z.loopEnd > z.length || z.loopStart >= z.loopEnd) z.loopStart = z.loopEnd = 0;
  }
  for (auto &i : inst) if (i.firstZone + i.zoneCount > zone.size()) i.zoneCount = i.firstZone < zone.size() ? uint32_t(zone.size() - i.firstZone) : 0;
  madvise(base, size, MADV_RANDOM);   // (a fault reads its page only: the prefetcher brings the rest)
  return true;
}

void ArsPack::prefetch(const ArsZone &z, uint32_t from, uint32_t frames) const {
  if (!base || from >= z.length) return;
  frames = std::min(frames, z.length - from);
  const uint8_t *a = reinterpret_cast<const uint8_t *>(pcm(z) + uint64_t(from) * uint64_t(chans));
  size_t bytes = size_t(frames) * size_t(chans) * 2;
  uintptr_t page = uintptr_t(sysconf(_SC_PAGESIZE));
  uintptr_t lo = uintptr_t(a) & ~(page - 1), hi = (uintptr_t(a) + bytes + page - 1) & ~(page - 1);
  madvise(reinterpret_cast<void *>(lo), hi - lo, MADV_WILLNEED);   // the reads queued, not waited for
}
void ArsPack::touch(const ArsZone &z, uint32_t from, uint32_t frames) const {
  if (!base || from >= z.length) return;
  frames = std::min(frames, z.length - from);
  const uint8_t *a = reinterpret_cast<const uint8_t *>(pcm(z) + uint64_t(from) * uint64_t(chans));
  uintptr_t page = uintptr_t(sysconf(_SC_PAGESIZE));
  uintptr_t lo = uintptr_t(a) & ~(page - 1), hi = uintptr_t(a) + size_t(frames) * size_t(chans) * 2;
  volatile uint8_t sink = 0;
  for (uintptr_t x = lo; x < hi; x += page) sink ^= *reinterpret_cast<const volatile uint8_t *>(x);
  (void)sink;
}

void ArsPack::lockHeads(uint32_t frames) {
  for (auto &z : zone) {
    uint32_t n = std::min(frames, z.length);
    const void *a = pcm(z);
    prefetch(z, 0, n);touch(z, 0, n);
    uintptr_t page = uintptr_t(sysconf(_SC_PAGESIZE));
    uintptr_t lo = uintptr_t(a) & ~(page - 1);
    mlock(reinterpret_cast<void *>(lo), size_t(n) * size_t(chans) * 2 + (uintptr_t(a) - lo));
  }
}

int ArsPack::find(int k, int key, int velocity, int artic, uint32_t rr) const {
  if (k < 0 || k >= instruments()) return -1;
  const auto &in = inst[size_t(k)];
  int match[64], n = 0, nearest = -1, gap = 999;
  for (int pass = 0; pass < 2 && n == 0; ++pass)
    for (uint32_t i = in.firstZone; i < in.firstZone + in.zoneCount; ++i) {
      const auto &z = zone[i];
      if (pass == 0 && artic && z.artic != artic) continue;
      if (velocity < z.lovel || velocity > z.hivel) continue;
      if (key >= z.lokey && key <= z.hikey) { if (n < 64) match[n++] = int(i); }
      else { int g = key < z.lokey ? z.lokey - key : key - z.hikey; if (g < gap) { gap = g; nearest = int(i); } }
    }
  if (n == 0) return nearest;   // outside every range: the nearest, played far from its key
  return match[rr % uint32_t(n)];
}

int ArsPack::findHit(int k, float power, uint64_t recent, uint32_t random) const {
  if (k < 0 || k >= instruments()) return -1;
  const auto &in = inst[size_t(k)];
  if (in.zoneCount == 0) return -1;
  // Within a window of power around the target (wider for sparse instruments), a random hit not played lately.
  float lo = 1, hi = 0;
  for (uint32_t i = in.firstZone; i < in.firstZone + in.zoneCount; ++i) { lo = std::min(lo, zone[i].power); hi = std::max(hi, zone[i].power); }
  float target = lo + (hi - lo) * std::clamp(power, 0.f, 1.f);
  float window = (hi - lo) * std::max(0.04f, 2.5f / float(in.zoneCount));
  int pick[128], n = 0, best = -1;float bestGap = 1e9f;
  for (uint32_t i = in.firstZone; i < in.firstZone + in.zoneCount; ++i) {
    float g = std::fabs(zone[i].power - target);
    if (g < bestGap) { bestGap = g; best = int(i); }
    if (g <= window && !(recent >> (i & 63) & 1) && n < 128) pick[n++] = int(i);
  }
  return n ? pick[random % uint32_t(n)] : best;
}

int ArsPack::hitCandidates(int k, float power, float spread, int *out, int max) const {
  if (k < 0 || k >= instruments() || max <= 0) return 0;
  const auto &in = inst[size_t(k)];
  if (in.zoneCount == 0) return 0;
  float lo = 1, hi = 0;
  for (uint32_t i = in.firstZone; i < in.firstZone + in.zoneCount; ++i) { lo = std::min(lo, zone[i].power); hi = std::max(hi, zone[i].power); }
  const float a = lo + (hi - lo) * std::clamp(power - spread, 0.f, 1.f), b = lo + (hi - lo) * std::clamp(power + spread, 0.f, 1.f);
  const float window = (hi - lo) * std::max(0.04f, 2.5f / float(in.zoneCount));
  int n = 0, best = -1;float bestGap = 1e9f;
  for (uint32_t i = in.firstZone; i < in.firstZone + in.zoneCount; ++i) {
    const float p = zone[i].power, g = p < a ? a - p : p > b ? p - b : 0;
    if (g < bestGap) { bestGap = g; best = int(i); }
    if (g <= window && n < max) out[n++] = int(i);
  }
  if (!n && best >= 0) out[n++] = best;
  return n;
}

ArsPrefetcher::ArsPrefetcher() : worker([this] { run(); }) {}
ArsPrefetcher::~ArsPrefetcher() { stop = true; worker.join(); }
bool arsResident(const void *a, size_t n, uintptr_t &okFrom, uintptr_t &okUntil) {
  const uintptr_t lo = uintptr_t(a), hi = lo + n;
  if (lo >= okFrom && hi <= okUntil) return true;   // (found in before)
  static const uintptr_t page = uintptr_t(sysconf(_SC_PAGESIZE));
  const uintptr_t first = lo & ~(page - 1);
  constexpr int Pages = 16;   // looked at sixteen pages ahead at once
#ifdef __APPLE__
  char vec[Pages];
#else
  unsigned char vec[Pages];
#endif
  if (mincore(reinterpret_cast<void *>(first), Pages * page, vec)) return true;   // (cannot tell: read it)
  uintptr_t until = first;
  for (int k = 0; k < Pages && (vec[k] & 1); ++k) until += page;
  okFrom = first;okUntil = until;
  return hi <= until;
}

void ArsPrefetcher::push(const ArsPack *pack, const ArsZone *z, uint32_t frames, uint32_t from) {
  uint32_t h = head.load(std::memory_order_relaxed), t = tail.load(std::memory_order_acquire);
  if (h - t >= Size) return;
  ring[h % Size] = Job{pack, z, frames, from};
  head.store(h + 1, std::memory_order_release);
}
void ArsPrefetcher::run() {
  // Everything asked is queued with the kernel first (the card reads them in parallel, in its own order), then
  // touched, so it is in memory before a voice gets there.
  Job batch[Size];
  while (!stop) {
    uint32_t t = tail.load(std::memory_order_relaxed), h = head.load(std::memory_order_acquire);
    if (t == h) { std::this_thread::sleep_for(std::chrono::milliseconds(1)); continue; }
    int n = 0;
    for (; t != h && n < Size; ++t) batch[n++] = ring[t % Size];
    tail.store(t, std::memory_order_release);
    for (int i = 0; i < n; ++i) if (batch[i].pack && batch[i].zone) batch[i].pack->prefetch(*batch[i].zone, batch[i].from, batch[i].frames);
    for (int i = 0; i < n; ++i) if (batch[i].pack && batch[i].zone) batch[i].pack->touch(*batch[i].zone, batch[i].from, batch[i].frames);
  }
}
} // namespace amalthea
