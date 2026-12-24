#pragma once
// ORCHESTRA's loops in memory, each at a SPEED (docs/ORCHESTRA.md): what the playheads of orchestra_heads.hpp read.
// Two threads make them, the loops playing first: read from the card, and at another SPEED either stretched (SELEBI,
// loop_stretch.hpp: slow, so it is kept on the card beside the loop as ID-sNNa.wav, or ID-rAxBa.wav where FIT is on) or resampled as a tape would be.
// Until SELEBI has done its work a DRAFT is played: the loop stretched simply, made in a moment by a thread of its own.
#include "orchestra_heads.hpp"
#include "orchestra_loops.hpp"
#include <condition_variable>
#include <mutex>
#include <thread>
namespace amalthea {

// The loop played NUM/DEN times as fast, pitch and all, joined to itself: out holds orchestraSpeedFrames() frames.
void orchestraResample(const std::vector<int16_t> &in, OrchestraRatio, std::vector<float> &out);
void orchestraDraft(const std::vector<int16_t> &in, int64_t outFrames, std::vector<int16_t> &out);   // stretched, at once: overlapped pieces
int64_t orchestraSpeedFrames(int64_t frames, OrchestraRatio);
std::string orchestraSpeedPath(const std::string &card, uint64_t id, OrchestraRatio);

class OrchestraBank {
public:
  enum : int { Ready, Making, NoRoom, Failed };
  struct Order { OrchestraSource source;OrchestraRatio rate;bool stretch = false, draft = false; };
  OrchestraBank();
  ~OrchestraBank();
  OrchestraBank(const OrchestraBank &) = delete;
  OrchestraBank &operator=(const OrchestraBank &) = delete;
  // --- main thread
  void setCard(const std::string &root);
  void order(const std::vector<Order> &);        // all that is wanted, the most urgent first; what is not is given up
  const OrchestraRam *find(uint64_t id, OrchestraRatio rate, bool stretch, bool draft = false) const;
  int state(uint64_t id, OrchestraRatio rate, bool stretch, float *progress = nullptr) const;
  // `used`: what the state numbered `serial` names; `adopted`: the state the audio has. What neither can reach is freed.
  void settle(const std::vector<const OrchestraRam *> &used, uint64_t serial, uint64_t adopted);
  void clear();                                  // (the audio off: everything)
  bool busy() const;
private:
  struct Item { Order order;std::unique_ptr<OrchestraRam> ram;int state = Making;bool wanted = true;uint64_t last = 0; };
  static bool same(const Order &a, uint64_t id, OrchestraRatio rate, bool stretch, bool draft = false) { return a.source.id == id && a.rate == rate && a.stretch == stretch && a.draft == draft; }
  static bool slow(const Order &o) { return o.stretch && !o.rate.one() && !o.draft; }
  struct Worker { Order current;bool making = false;std::atomic<bool> cancel{false};std::atomic<float> done{0};std::thread thread; };
  void run(int which);
  int make(const Order &, OrchestraRam &, Worker &);
  bool load(const std::string &path, int64_t frames, std::vector<int16_t> &to, float *gain, const std::atomic<bool> &cancel);
  mutable std::mutex mutex;std::condition_variable wake;
  std::vector<Item> items;std::string root;
  std::atomic<bool> quit{false};
  Worker worker[2];                              // what is quick; what is slow (SELEBI)
};
} // namespace amalthea
