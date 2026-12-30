#pragma once
// STUDIO recorder (docs/STUDIO.md): records the appliance that is playing, live and
// unprocessed. The audio thread only copies blocks into a lock-free ring; a writer
// thread turns them into 32-bit float WAV files. No allocation, lock or system call
// happens on the audio thread.
#include <atomic>
#include <cstdint>
#include <mutex>
#include <string>
#include <thread>
#include <vector>
namespace amalthea {
enum class StudioSource : uint8_t { Tracker, FxRack, Lifeblood, UsbDirect, Granola, Drumatic, Arsonist, Parliament, Attic, Plexus, Universe, Vault, Orchestra, Fireflies, Seance };
const char *studioSourceName(StudioSource);
constexpr int StudioStemSlots = 12;          // Tracker tracks; FX RACK and GRANOLA use 6, LIFEBLOOD 2
constexpr int StudioRate = 44100;
constexpr float StudioSilence = 3.1623e-5f; // -90 dBFS: the tail has ended below this
// The stem file name of one slot of a source (without "stem-NN-" and ".wav").
std::string studioStemName(StudioSource, int slot);

// Recorder states, as the UI shows them.
enum StudioRecordState : int { RecordOff, RecordArmed, RecordRunning, RecordTail };

struct StudioTakeResult {
  std::string folder, name;   // the take folder, and its name (TAKE-001)
  uint64_t frames = 0, droppedFrames = 0;
  int stems = 0;
  bool failed = false;
  std::string error;
};

class StudioRecorder {
public:
  StudioRecorder();
  ~StudioRecorder();
  StudioRecorder(const StudioRecorder &) = delete;
  StudioRecorder &operator=(const StudioRecorder &) = delete;

  // --- UI thread ---
  // Arms the recorder: takes are written into `sessionFolder`. A take starts when the source's
  // transport runs (at once if it already runs). tailMaxSeconds caps the tail after Stop.
  bool arm(const std::string &sessionFolder, StudioSource, bool stems, int tailMaxSeconds, std::string &err);
  // Disarms: a take in progress ends at once (the file is kept).
  void disarm();
  bool armed() const { return armedFlag.load(std::memory_order_acquire); }
  int state() const { return stateValue.load(std::memory_order_acquire); }
  StudioSource source() const { return armedSource; }
  double seconds() const { return double(takeFrames.load(std::memory_order_relaxed)) / StudioRate; }
  bool dropout() const { return takeDropout.load(std::memory_order_relaxed); }
  bool writeFailed() const { return writerFailed.load(std::memory_order_relaxed); }
  // A finished take (writer thread results), oldest first.
  bool poll(StudioTakeResult &);
  // True while the writer still has data or an open take.
  bool busy() const;

  // --- audio thread ---
  // One rendered block: the stereo mix and, per stem slot, a stereo buffer or nullptr.
  // `running`: the source's transport. Blocks of any size up to MaxBlock frames.
  static constexpr int MaxBlock = 1024;
  void block(const float *mix, int frames, const float *const *stems, bool running);

private:
  enum Packet : uint32_t { PacketStart = 1, PacketData, PacketGap, PacketEnd };
  bool push(const float *header, int headerCount, const float *const *streams, int streamCount, int frames);
  void writer();
  // ring (single producer: audio; single consumer: writer)
  std::vector<float> ring;
  size_t mask = 0;
  std::atomic<uint64_t> head{0}, tail{0};
  // control
  std::atomic<bool> armedFlag{false}, quit{false};
  std::atomic<uint32_t> disarmRequests{0};
  std::atomic<uint32_t> config{0};   // source (bits 0-7), stems (bit 8), tail seconds (16-31)
  StudioSource armedSource = StudioSource::Tracker;
  bool armedStems = false;
  int armedTailMax = 30;
  std::string folder;              // writer reads it at each take start (under folderMutex)
  std::mutex folderMutex;
  // audio thread state
  int audioState = RecordOff;
  uint32_t disarmSeen = 0;
  uint64_t tailFrames = 0, silentFrames = 0, pendingGap = 0;
  bool endPending = false;
  uint32_t takeMask = 0;
  std::atomic<int> stateValue{RecordOff};
  std::atomic<uint64_t> takeFrames{0};
  std::atomic<bool> takeDropout{false}, writerFailed{false};
  // writer results
  std::mutex resultMutex;
  std::vector<StudioTakeResult> results;
  std::atomic<bool> writerOpen{false};
  std::thread thread;
};

// Streams a take's stereo float WAV to the audio thread (TAKES page audition).
class StudioPlayer {
public:
  StudioPlayer();
  ~StudioPlayer();
  // UI thread.
  // Plays a stereo WAV (float, 24 or 16-bit) from `fromFrame`, scaled by `gain`.
  bool start(const std::string &wav, std::string &err, uint64_t fromFrame = 0, float gain = 1);
  void stop();
  bool active() const { return activeFlag.load(std::memory_order_acquire); }
  double position() const { return double(startFrame + played.load(std::memory_order_relaxed)) / StudioRate; }
  uint64_t frame() const { return startFrame + played.load(std::memory_order_relaxed); }
  double length() const { return double(totalFrames) / StudioRate; }
  // Audio thread: fills `frames` stereo frames (silence where none are ready, and once the
  // take has ended). Returns the frames of the take it delivered.
  int render(float *out, int frames);

private:
  void reader(std::string path, uint64_t from, float gain);
  std::vector<float> ring;
  size_t mask = 0;
  std::atomic<uint64_t> head{0}, tail{0}, played{0};
  std::atomic<bool> activeFlag{false}, stopFlag{false}, readerDone{false};
  uint64_t totalFrames = 0, startFrame = 0;
  std::thread thread;
};

// 32-bit float stereo WAV header (58 bytes: fmt with cbSize, fact, data).
constexpr int StudioWavHeader = 58;
void studioWavHeader(uint8_t (&header)[StudioWavHeader], uint64_t frames);
// Reads a stereo float (or 16/24-bit PCM) WAV's layout. False if it is not one STUDIO can play.
struct StudioWavInfo { int channels = 0, bits = 0, format = 0, rate = 0; uint64_t dataOffset = 0, frames = 0; };
bool studioReadWavInfo(const std::string &path, StudioWavInfo &, std::string &err);
// Reads a stereo WAV as float frames: 32-bit float, or 16/24-bit PCM.
class StudioWavReader {
public:
  ~StudioWavReader();
  bool open(const std::string &path, std::string &err);
  bool seek(uint64_t frame);
  // Fills n frames (silence past the end); returns the frames read.
  size_t read(float *stereo, size_t n);
  uint64_t frames() const { return info.frames; }
  const StudioWavInfo &layout() const { return info; }
private:
  FILE *file = nullptr; StudioWavInfo info; uint64_t at = 0; std::vector<uint8_t> raw;
};
// Writes a stereo WAV: 32-bit float, or 24/16-bit PCM with TPDF dither (16-bit adds
// Lipshitz error-feedback noise shaping). Sizes are fixed up on close.
class StudioWavWriter {
public:
  ~StudioWavWriter();
  bool open(const std::string &path, int bits, std::string &err);   // bits: 32 (float), 24, 16
  bool write(const float *stereo, size_t n);
  bool close();
  uint64_t frames() const { return written; }
private:
  FILE *file = nullptr; int bits = 32; uint64_t written = 0; bool ok = true;
  uint32_t rng = 0x9e3779b9u; float error[2][5] = {};
  std::vector<uint8_t> buffer;
};
} // namespace amalthea
