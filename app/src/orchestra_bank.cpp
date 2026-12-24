// ORCHESTRA's loops in memory (orchestra_bank.hpp).
#include "orchestra_bank.hpp"
#include "loop_stretch.hpp"
#include <algorithm>
#include <cerrno>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fcntl.h>
#include <filesystem>
#include <fstream>
#include <unistd.h>
#if defined(__linux__)
#include <sys/resource.h>
#include <sys/syscall.h>
#endif
namespace amalthea {
namespace fs = std::filesystem;
namespace {
constexpr int Header = 44;
constexpr int64_t Spare = int64_t(64) << 20;   // kept though no seat asks for it (a mode switched off and on again)
constexpr int64_t Leave = int64_t(96) << 20;   // the memory left to everything else

bool room(int64_t bytes) {
  std::ifstream f("/proc/meminfo");std::string word;long long kb = 0;
  while (f >> word) if (word == "MemAvailable:" && f >> kb) return kb * 1024 - bytes > Leave;
  return true;
}
double bessel(double x) { double s = 1, t = 1;for (int k = 1; k < 40; ++k) { t *= (x / (2 * k)) * (x / (2 * k));s += t; } return s; }
// as 16 bits, over the whole of their range, dithered
void quantise(const std::vector<float> &x, uint64_t id, std::vector<int16_t> &to, float &gain) {
  float peak = 1e-6f;for (float v : x) peak = std::max(peak, std::fabs(v));
  const float up = std::min(.98f / peak, 32.f);gain = 1 / up;
  uint32_t rng = uint32_t(id) | 1u;auto noise = [&] { rng ^= rng << 13;rng ^= rng >> 17;rng ^= rng << 5;return float(rng) * (1.f / 4294967296.f); };
  to.resize(x.size());
  for (size_t i = 0; i < x.size(); ++i) to[i] = int16_t(std::clamp(std::lround(x[i] * up * 32767.f + noise() - noise()), -32768L, 32767L));
}
} // namespace

int64_t orchestraSpeedFrames(int64_t frames, OrchestraRatio q) { return (frames * q.den + q.num - 1) / q.num; }
std::string orchestraSpeedPath(const std::string &card, uint64_t id, OrchestraRatio q) {   // (a: the stretcher's version)
  char b[80];int speed = 0;while (speed < OrchestraSpeeds && !(orchestraRatio(speed) == q)) ++speed;
  if (speed < OrchestraSpeeds) std::snprintf(b, sizeof b, "%016llx-s%02da.wav", static_cast<unsigned long long>(id), speed);
  else std::snprintf(b, sizeof b, "%016llx-r%lldx%llda.wav", static_cast<unsigned long long>(id), static_cast<long long>(q.num), static_cast<long long>(q.den));
  return (fs::path(orchestraFolder(card)) / "LOOPS" / b).string();
}

void orchestraResample(const std::vector<int16_t> &in, OrchestraRatio q, std::vector<float> &out) {
  const int64_t N = int64_t(in.size() / 2), M = (N * q.den + q.num - 1) / q.num;
  out.assign(size_t(M * 2), 0.f);if (!N) return;
  // a windowed sinc, one set of weights for each place between two frames there is (den of them; where FIT makes that very
  // many, 512, and what lies between two of them)
  const double cut = std::min(1., double(q.den) / double(q.num)) * .97;const bool fine = q.den > 512;const int places = fine ? 512 : int(q.den);const int half = int(std::ceil(32 / cut)), taps = half * 2;
  std::vector<float> w(size_t(taps * (places + 1)));
  for (int p = 0; p <= places; ++p) {
    double sum = 0;std::vector<double> row(size_t(taps), 0.);
    for (int k = 0; k < taps; ++k) {
      const double x = k - half + 1 - double(p) / places, a = 3.14159265358979 * x * cut, u = x / half;
      row[size_t(k)] = (std::fabs(a) < 1e-9 ? 1 : std::sin(a) / a) * (std::fabs(u) < 1 ? bessel(9 * std::sqrt(1 - u * u)) : 0);sum += row[size_t(k)];
    }
    for (int k = 0; k < taps; ++k) w[size_t(p * taps + k)] = float(row[size_t(k)] / sum / 32767);
  }
  for (int64_t i = 0; i < M; ++i) {
    const int64_t t = i * q.num, x = t / q.den;const double at = double(t % q.den) * places / double(q.den);const int64_t p = fine ? int64_t(at) : t % q.den;
    const float *h = w.data() + p * taps;const float part = fine ? float(at - double(p)) : 0.f;float l = 0, r = 0;
    int64_t a = (x - half + 1) % N;if (a < 0) a += N;
    for (int k = 0; k < taps; ++k) { const float g = fine ? h[k] + (h[k + taps] - h[k]) * part : h[k];l += g * in[size_t(a * 2)];r += g * in[size_t(a * 2 + 1)];if (++a >= N) a = 0; }
    out[size_t(i * 2)] = l;out[size_t(i * 2 + 1)] = r;
  }
}

// The loop stretched by overlapping pieces of it, each taken near where it belongs, where it best goes on from the last.
void orchestraDraft(const std::vector<int16_t> &in, int64_t M, std::vector<int16_t> &out) {
  const int64_t N = int64_t(in.size() / 2);out.assign(size_t(M * 2), 0);if (!N || !M) return;
  const int64_t K = std::max<int64_t>(2, (M + 512) / 1024);const int reach = int(std::min<int64_t>(600, N / 4));
  const auto wrap = [&](int64_t x) { x %= N;return x < 0 ? x + N : x; };
  std::vector<float> mono(size_t(N), 0.f);for (int64_t i = 0; i < N; ++i) mono[size_t(i)] = float(in[size_t(i * 2)]) + float(in[size_t(i * 2 + 1)]);
  int64_t from = 0, at = 0;                                      // the piece playing: where it reads, where it began
  for (int64_t k = 1; k <= K; ++k) {
    const int64_t next = k * M / K, hop = next - at;             // (it plays alone, then crosses into the next over the whole hop)
    int64_t to = 0;
    if (k < K) {
      const int64_t home = next * N / M, on = from + hop;double best = -1e30;to = home;
      const auto match = [&](int64_t off, int step) { double xy = 0, yy = 1;for (int i = -768; i < 0; i += step) { const double a = mono[size_t(wrap(on + i))], b = mono[size_t(wrap(home + off + i))];xy += a * b;yy += b * b; } return xy / std::sqrt(yy); };
      int64_t near = 0;
      for (int64_t off = -reach; off <= reach; off += 6) if (const double m = match(off, 6); m > best) { best = m;near = off; }
      best = -1e30;for (int64_t off = near - 5; off <= near + 5; ++off) if (const double m = match(off, 3); m > best) { best = m;to = home + off; }
    }
    // from `at` to `next`: the piece that began at `at`, and what the one before still has to say, already crossed: here it leads
    // into the next, whose own first frame is at `next`
    for (int64_t i = 0; i < hop; ++i) {
      const float w = .5f - .5f * std::cos(3.14159265f * float(i) / float(hop));const int64_t a = wrap(from + i), b = wrap(to - hop + i);
      for (int c = 0; c < 2; ++c) out[size_t((at + i) * 2 + c)] = int16_t(std::lround(float(in[size_t(a * 2 + c)]) * (1 - w) + float(in[size_t(b * 2 + c)]) * w));
    }
    from = to;at = next;
  }
}

OrchestraBank::OrchestraBank() { for (int k = 0; k < 2; ++k) worker[k].thread = std::thread([this, k] { run(k); }); }
OrchestraBank::~OrchestraBank() { { std::lock_guard<std::mutex> lock(mutex);quit = true;for (auto &w : worker) w.cancel = true; } wake.notify_all();for (auto &w : worker) w.thread.join(); }
void OrchestraBank::setCard(const std::string &r) {
  std::lock_guard<std::mutex> lock(mutex);
  if (r == root) return;
  root = r;for (auto &i : items) if (i.state == Failed) i.state = Making;
  wake.notify_all();
}
void OrchestraBank::order(const std::vector<Order> &want) {
  std::lock_guard<std::mutex> lock(mutex);bool fresh = false;
  for (auto &i : items) i.wanted = false;
  std::vector<Item> next;
  for (auto &o : want) {
    auto is = [&](const Item &i) { return same(i.order, o.source.id, o.rate, o.stretch, o.draft); };
    if (std::any_of(next.begin(), next.end(), is)) continue;
    auto i = std::find_if(items.begin(), items.end(), is);
    if (i == items.end()) { Item n;n.order = o;next.push_back(std::move(n));fresh = true; }
    else { i->wanted = true;if (!i->ram) i->order = o;next.push_back(std::move(*i));items.erase(i); }
  }
  for (auto &i : items) if (i.ram) next.push_back(std::move(i));   // (made: settle() lets it go)
  items = std::move(next);
  for (int k = 0; k < 2; ++k) {   // what nobody wants any more is given up; a stretch under way only for another one (else it is finished, and kept on the card)
    auto &w = worker[k];if (!w.making) continue;
    bool wanted = false, others = k == 0;const auto &c = w.current;
    for (auto &i : items) { if (same(i.order, c.source.id, c.rate, c.stretch, c.draft)) wanted |= i.wanted;else others |= i.wanted && i.state == Making && slow(i.order); }
    if (!wanted && others) w.cancel = true;
  }
  if (fresh) { for (auto &i : items) if (i.state == NoRoom) i.state = Making;wake.notify_all(); }
}
const OrchestraRam *OrchestraBank::find(uint64_t id, OrchestraRatio rate, bool stretch, bool draft) const {
  std::lock_guard<std::mutex> lock(mutex);
  for (auto &i : items) if (i.state == Ready && same(i.order, id, rate, stretch, draft)) return i.ram.get();
  return nullptr;
}
int OrchestraBank::state(uint64_t id, OrchestraRatio rate, bool stretch, float *progress) const {
  std::lock_guard<std::mutex> lock(mutex);
  if (progress) { *progress = 0;for (auto &w : worker) if (w.making && same(w.current, id, rate, stretch)) *progress = w.done.load(); }
  for (auto &i : items) if (same(i.order, id, rate, stretch)) return i.state;
  return Making;
}
bool OrchestraBank::busy() const { std::lock_guard<std::mutex> lock(mutex);for (auto &i : items) if (i.wanted && i.state == Making) return true;return worker[0].making || worker[1].making; }
void OrchestraBank::settle(const std::vector<const OrchestraRam *> &used, uint64_t serial, uint64_t adopted) {
  std::lock_guard<std::mutex> lock(mutex);int64_t spare = 0;bool freed = false;
  for (auto &i : items) if (i.ram && std::find(used.begin(), used.end(), i.ram.get()) != used.end()) i.last = serial;
  bool pressed = false;for (auto &i : items) pressed |= i.wanted && i.state == NoRoom;
  for (size_t k = items.size(); k-- > 0;) {
    auto &i = items[k];
    if (!i.ram || i.wanted || i.last >= adopted || i.ram->users.load(std::memory_order_acquire)) continue;
    spare += int64_t(i.ram->pcm.size() * 2);
    if (spare <= Spare && !pressed) continue;
    items.erase(items.begin() + std::ptrdiff_t(k));freed = true;
  }
  if (freed) { for (auto &i : items) if (i.state == NoRoom) i.state = Making;wake.notify_all(); }
}
void OrchestraBank::clear() { std::lock_guard<std::mutex> lock(mutex);items.clear();for (auto &w : worker) w.cancel = true; }

bool OrchestraBank::load(const std::string &path, int64_t frames, std::vector<int16_t> &to, float *gain, const std::atomic<bool> &cancel) {
  const int fd = ::open(path.c_str(), O_RDONLY | O_CLOEXEC);
  if (fd < 0) return false;
  to.resize(size_t(frames * 2));bool ok = true;auto *b = reinterpret_cast<uint8_t *>(to.data());const size_t bytes = size_t(frames * 4);
  for (size_t at = 0; ok && at < bytes;) {   // a slice at a time: the loops streaming keep their turn at the card
    const ssize_t got = ::pread(fd, b + at, std::min<size_t>(128 * 1024, bytes - at), off_t(Header + at));
    if (got <= 0 || cancel.load()) ok = false;else { at += size_t(got);std::this_thread::sleep_for(std::chrono::milliseconds(2)); }
  }
  if (ok && gain) ok = ::pread(fd, gain, 4, off_t(Header + bytes + 8)) == 4 && std::isfinite(*gain) && *gain > 0;
  ::close(fd);return ok;
}

int OrchestraBank::make(const Order &o, OrchestraRam &ram, Worker &w) {
  const auto &src = o.source;std::string card;{ std::lock_guard<std::mutex> lock(mutex);card = root; }
  ram.id = src.id;ram.rate = o.rate;ram.stretch = o.stretch;ram.whole = src.frames;ram.frames = orchestraSpeedFrames(src.frames, o.rate);ram.gain = src.gain;
  const bool one = o.rate.one();
  if (!room(ram.frames * 4)) return NoRoom;
  const std::string kept = card.empty() || one || !o.stretch ? std::string() : orchestraSpeedPath(card, src.id, o.rate);
  int64_t there = 0;float gain = 1;
  if (o.draft && !kept.empty() && orchestraWavFrames(kept, there) && there == ram.frames) return Failed;   // (the real one is at hand)
  if (!kept.empty() && orchestraWavFrames(kept, there) && there == ram.frames && load(kept, ram.frames, ram.pcm, &gain, w.cancel)) { ram.gain = gain;return Ready; }
  if (!one && !room(ram.frames * (o.draft ? 4 : 12) + src.frames * (o.stretch ? 8 : 4))) return NoRoom;
  std::vector<int16_t> pcm;
  if (src.pcm) pcm = src.pcm->folded;
  else if (card.empty() || !load(orchestraLoopPath(card, src.id, false), src.frames, pcm, nullptr, w.cancel)) return Failed;
  if (int64_t(pcm.size()) != src.frames * 2) return Failed;
  if (one) { ram.pcm = std::move(pcm);return Ready; }
  if (o.draft) { orchestraDraft(pcm, ram.frames, ram.pcm);return Ready; }
  std::vector<float> out;
  if (!o.stretch) orchestraResample(pcm, o.rate, out);
  else {
    std::vector<float> in(pcm.size());for (size_t i = 0; i < pcm.size(); ++i) in[i] = float(pcm[i]) * (1.f / 32767.f);
    std::vector<int16_t>().swap(pcm);out.assign(size_t(ram.frames * 2), 0.f);
    if (!stretchLoop(in.data(), src.frames, out.data(), ram.frames, &w.cancel, &w.done)) return Failed;
  }
  quantise(out, src.id + uint64_t(o.rate.num), ram.pcm, gain);ram.gain = src.gain * gain;
  if (!kept.empty()) { std::vector<float>().swap(out);std::string why;orchestraWriteWav(kept, ram.pcm, why, &ram.gain); }
  return Ready;
}

void OrchestraBank::run(int which) {
  auto &w = worker[which];
#if defined(__linux__)
  setpriority(PRIO_PROCESS, id_t(syscall(SYS_gettid)), which ? 12 : 5);
#endif
  for (;;) {
    {
      std::unique_lock<std::mutex> lock(mutex);const Item *next = nullptr;
      wake.wait(lock, [&] {
        if (quit.load()) return true;
        next = nullptr;
        // a loop to read before one to work on
        int least = 9;for (auto &i : items) if (i.wanted && i.state == Making && !i.ram && slow(i.order) == (which == 1)) { const int r = i.order.rate.one() ? 0 : 1;if (r < least) { least = r;next = &i; } }
        return next != nullptr;
      });
      if (quit.load()) return;
      w.current = next->order;w.making = true;w.cancel = false;w.done = 0;
    }
    // (a hand still turning SPEED: it is made where it comes to rest)
    if (which) for (int k = 0; k < 20 && !w.cancel.load(); ++k) std::this_thread::sleep_for(std::chrono::milliseconds(15));
    auto ram = std::make_unique<OrchestraRam>();
    const auto began = std::chrono::steady_clock::now();const int got = w.cancel.load() ? int(Failed) : make(w.current, *ram, w);
    if (which && got == Ready) std::fprintf(stderr, "ORCHESTRA: loop at %.3f stretched in %.1f s\n", double(w.current.rate.num) / double(w.current.rate.den), std::chrono::duration<double>(std::chrono::steady_clock::now() - began).count());
    std::lock_guard<std::mutex> lock(mutex);w.making = false;
    if (w.cancel.load() && got != Ready) { w.current = Order{};continue; }
    for (auto &i : items) if (same(i.order, w.current.source.id, w.current.rate, w.current.stretch, w.current.draft) && !i.ram) { i.state = got;if (got == Ready) { i.ram = std::move(ram);i.order.source.pcm.reset(); } break; }
    w.current = Order{};
  }
}
} // namespace amalthea
