#pragma once
// ARSONIST's sample packs (.arsn, made by tools/arsonist/make_pack.py; the format is described there). A pack is
// mapped read-only: its pages are the kernel's file cache, never the app's heap, so gigabytes of samples cost no RAM
// that cannot be given back. The audio thread must not wait for the card: the sequencer knows its notes ahead, so it
// asks for them (prefetch) a beat early, and every zone's first frames are kept resident (lockHeads).
#include <atomic>
#include <cstdint>
#include <memory>
#include <string>
#include <thread>
#include <vector>
namespace amalthea {

struct ArsInstrument {
  char name[24];
  uint8_t role, choke, pad[2];
  uint32_t firstZone, zoneCount;
  float gain;
};
struct ArsZone {
  uint32_t instrument;
  uint8_t lokey, hikey, keycenter, lovel, hivel, rr, artic, flags;
  float power, tune, gain;
  uint64_t offset;
  uint32_t length, loopStart, loopEnd, pad;
};
static_assert(sizeof(ArsInstrument) == 40 && sizeof(ArsZone) == 48, "pack layout");

class ArsPack {
 public:
  ArsPack() = default;
  ~ArsPack();
  ArsPack(const ArsPack &) = delete;
  ArsPack &operator=(const ArsPack &) = delete;
  bool open(const std::string &path, std::string &error);
  bool ok() const { return base != nullptr; }
  int channels() const { return chans; }
  const std::string &name() const { return title; }
  int instruments() const { return int(inst.size()); }
  const ArsInstrument &instrument(int k) const { return inst[size_t(k)]; }
  int zones() const { return int(zone.size()); }
  const ArsZone &zoneAt(int k) const { return zone[size_t(k)]; }
  const int16_t *pcm(const ArsZone &z) const { return pcmBase + z.offset * uint64_t(chans); }
  // Ask the kernel for a zone's frames [from, from + frames) now, off the audio thread (asynchronous: it returns at
  // once). Safe from any thread.
  void prefetch(const ArsZone &z, uint32_t from = 0, uint32_t frames = 0xffffffffu) const;
  void touch(const ArsZone &, uint32_t from, uint32_t frames) const;   // waits until those pages are in
  // Keep the first `frames` of every zone in memory (mlock; what fails to lock is still read once).
  void lockHeads(uint32_t frames);
  // The zone for a note: the instrument's zones whose key and velocity ranges hold it, `artic` preferred (0 any),
  // the round robin `rr` (mod the zones that match). -1: none.
  int find(int instrumentIndex, int key, int velocity, int artic, uint32_t rr) const;
  // A drum hit: the instrument's zone whose power is nearest `power` (0 .. 1), skipping the `recent` (a mask of the
  // last zone indices used, by zone index & 63), the DrumGizmo way. -1: none.
  int findHit(int instrumentIndex, float power, uint64_t recent, uint32_t random) const;
  // Every hit findHit might choose for a power (its window, widened by `spread` for the performer's wobble), for the
  // prefetcher: up to `max` into out, the count returned.
  int hitCandidates(int instrumentIndex, float power, float spread, int *out, int max) const;
 private:
  void *base = nullptr;
  size_t size = 0;
  int chans = 1;
  std::string title;
  std::vector<ArsInstrument> inst;
  std::vector<ArsZone> zone;
  const int16_t *pcmBase = nullptr;
};

// The prefetcher: a thread that reads ahead what the sequencer will play (the pages touched, so the audio finds them
// in memory). push() never blocks: a full queue drops the request.
// Whether bytes [a, a + n) of a mapping are in memory (mincore): the audio never waits on the card. `okUntil` (the
// caller's) remembers how far it was last found in, so most calls cost nothing.
bool arsResident(const void *a, size_t n, uintptr_t &okFrom, uintptr_t &okUntil);

class ArsPrefetcher {
 public:
  ArsPrefetcher();
  ~ArsPrefetcher();
  void push(const ArsPack *pack, const ArsZone *z, uint32_t frames, uint32_t from = 0);
 private:
  struct Job { const ArsPack *pack; const ArsZone *zone; uint32_t frames, from; };
  static constexpr int Size = 512;
  Job ring[Size];
  std::atomic<uint32_t> head{0}, tail{0};
  std::atomic<bool> stop{false};
  std::thread worker;
  void run();
};
} // namespace amalthea
