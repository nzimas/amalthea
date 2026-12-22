#pragma once
// ORCHESTRA's loops between the card and the audio (docs/ORCHESTRA.md).
//
// A loop is two 16-bit 44.1 kHz stereo files: ID.wav, the loop as it sounds from its second pass on (its own tail laid
// over it: seamless in any sampler), and ID-start.wav, the first pass clean with the tail after it. A STREAM plays one:
// a ring of about three seconds the reader thread keeps full, counted in frames since the loop started, so the first
// pass, the passes while a long tail builds up and a stop at the loop's end (the tail alone) are all exact. The audio
// thread only copies out of the ring.
#include "orchestra.hpp"
#include <cmath>
#include <atomic>
#include <condition_variable>
#include <deque>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>
namespace amalthea {

// A loop's samples in memory, until (or, without a card, instead of) its files: folded: N frames; start: N + tail.
// Where a sound that never dies away meets itself: it passes into the loop's start over these frames, and adds nothing to it.
constexpr int64_t OrchestraSeam = 2205;
inline float orchestraSeamIn(int64_t i) { return i >= OrchestraSeam ? 1.f : std::sin(1.5707963f * float(i) / float(OrchestraSeam)); }
inline float orchestraSeamOut(int64_t i) { return i >= OrchestraSeam ? 0.f : std::cos(1.5707963f * float(i) / float(OrchestraSeam)); }

struct OrchestraPcm { std::vector<int16_t> folded, start; };
struct OrchestraSource {
  uint64_t id = 0;int64_t frames = 0, tail = 0;float gain = 1;
  std::shared_ptr<const OrchestraPcm> pcm;   // null: the files
};

struct OrchestraStream {
  static constexpr int64_t Ring = 131072, Chunk = 32768, Never = int64_t(1) << 60;
  enum : int { Free, Cued, Playing, Done, Closing };
  std::atomic<int> state{Free};
  int seat = -1;OrchestraSource source;bool fromCard = false;   // (set while Free, read after Cued)
  std::vector<int16_t> ring;
  // the audio thread's: where it reads next; the frame the loop stops at (a whole pass), Never while it plays on
  std::atomic<int64_t> pos{0}, stop{Never};
  // the reader's: the frames there are, [begin, end); the stop they were made for
  std::atomic<int64_t> begin{0}, end{0}, stopServed{Never}, stopGranted{Never};   // (granted: the tail alone follows it)
  std::atomic<bool> failed{false};
  int fd[2] = {-1, -1};uint32_t cardSeen = 0;   // (the reader's)
  bool covers(int64_t at, int n) const { return at >= begin.load() && at + n <= end.load(); }
  bool ready() const { return end.load() - begin.load() >= std::min<int64_t>(Chunk, source.frames); }
  // n frames from `at` into `to` (added), at the loop's gain times g. Only when covers().
  void add(int64_t at, int n, float *to) const;
};

// The streams, the thread that fills them, and the one that writes takes.
class OrchestraDeck {
public:
  static constexpr int Streams = OrchestraSeatsMax + 24;
  OrchestraDeck();
  ~OrchestraDeck();
  OrchestraDeck(const OrchestraDeck &) = delete;
  OrchestraDeck &operator=(const OrchestraDeck &) = delete;
  // --- main thread
  void setCard(const std::string &root);   // empty: no card (every file closed)
  std::string card() const;
  bool cue(int seat, const OrchestraSource &);   // a stream made ready at the loop's first frame
  void drop(int seat, uint64_t keep, uint64_t alsoKeep);   // the seat's cued streams of other loops let go
  bool cued(int seat, uint64_t id, bool fromCard, bool orPlaying = true) const;
  void reclaim();                          // the finished ones freed
  bool settled() const;                    // every cued stream is ready
  // A take made a loop (orchestraMake) and written; a loop already made, only written. `hold` keeps the take's samples.
  struct Job { OrchestraLoop loop;std::shared_ptr<const OrchestraPcm> pcm;std::shared_ptr<const void> hold;const float *clean = nullptr, *tail = nullptr;bool endless = false; };
  void write(Job);
  bool poll(Job &);                        // done: its loop measured, onCard true once its files are there, its pcm
  bool writing() const { return jobs.load() > 0; }
  // --- any thread
  OrchestraStream stream[Streams];
private:
  void reader();
  void writer();
  bool fill(OrchestraStream &, const std::string &root);
  void closeFiles(OrchestraStream &);
  mutable std::mutex cardMutex;std::string root;std::atomic<uint32_t> cardSerial{0};
  std::atomic<bool> quit{false};
  std::vector<int16_t> scratch;std::vector<int32_t> mix;
  std::mutex jobMutex;std::condition_variable jobReady;
  std::deque<Job> queue, results;
  std::atomic<int> jobs{0};
  std::thread readThread, writeThread;
};

// A take (stereo float: the loop, then its tail) as a loop: levelled to the file's full scale, dithered to 16 bits,
// the tail laid over the loop, and measured for CLARITY. Off the audio thread.
std::shared_ptr<const OrchestraPcm> orchestraMake(OrchestraLoop &, const float *clean, const float *tail, bool endless = false);
bool orchestraWriteWav(const std::string &path, const std::vector<int16_t> &, std::string &error, const float *gain = nullptr);   // (gain: kept after the samples)
bool orchestraWavFrames(const std::string &path, int64_t &frames);   // false: not one of ORCHESTRA's files, whole
} // namespace amalthea
