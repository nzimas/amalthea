#pragma once
// The appliances' engines are made when an appliance is opened and let go when it is left: the home screen holds none of
// them. While they are let go and made, the audio thread stays out: it plays silence. (The player of TAKES is not theirs.)
#include <atomic>
#include <chrono>
#include <thread>
namespace amalthea {
struct AudioDoor {
  std::atomic<bool> shut{false}, inside{false};
  // main thread: when close() returns, the audio thread is out and stays out until open()
  void close() { shut.store(true); while (inside.load()) std::this_thread::sleep_for(std::chrono::milliseconds(1)); }
  void open() { shut.store(false); }
  // audio thread, around a block
  struct Pass {
    AudioDoor &d; const bool open;
    // Turned away, it is out at once: on the Brick a block lasts until the sound card takes it, and the next begins right
    // after, so close() would never find it out.
    explicit Pass(AudioDoor &q) : d(q), open((q.inside.store(true), !q.shut.load())) { if (!open) d.inside.store(false); }
    ~Pass() { if (open) d.inside.store(false); }
    Pass(const Pass &) = delete;
    Pass &operator=(const Pass &) = delete;
  };
};
inline AudioDoor &audioDoor() { static AudioDoor d; return d; }
}
