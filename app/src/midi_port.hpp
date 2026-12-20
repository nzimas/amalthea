#pragma once
// MIDI between the Bluetooth thread and the audio thread, without locks: one ring each way, one
// writer and one reader per ring. Settings and transport travel in atomics (the UI thread).
#include <array>
#include <atomic>
#include <cstdint>
namespace amalthea {

struct MidiEvent { uint8_t bytes[3]{}; uint8_t length=0; uint32_t milliseconds=0; };

template<class T,size_t N> class SpscRing {
public:
  bool push(const T &v){
    size_t w=write.load(std::memory_order_relaxed),next=(w+1)%N;
    if(next==read.load(std::memory_order_acquire))return false;   // full: dropped
    items[w]=v;write.store(next,std::memory_order_release);return true;
  }
  bool pop(T &v){
    size_t r=read.load(std::memory_order_relaxed);
    if(r==write.load(std::memory_order_acquire))return false;
    v=items[r];read.store((r+1)%N,std::memory_order_release);return true;
  }
private:
  std::array<T,N> items{};
  std::atomic<size_t> write{0},read{0};
};

struct MidiPort {
  // In: channel messages from every connected device (Bluetooth thread -> audio thread).
  SpscRing<MidiEvent,512> in;
  // In: the same from a USB device (the USB MIDI thread -> audio thread), for VAULT.
  SpscRing<MidiEvent,1024> usb;
  std::atomic<bool> vault{false};          // VAULT is played: what comes in is its own, the tracker leaves it
  // Out: the tracker's notes, clock and transport (audio thread -> Bluetooth thread).
  SpscRing<MidiEvent,1024> out;
  std::atomic<bool> connected{false};      // something can take MIDI out
  std::atomic<int> liveTrack{0};           // incoming notes play this track's instrument (-1: none)
  std::atomic<bool> clockOut{true};        // send clock, start and stop while the tracker plays
  std::atomic<bool> notesOut{true};        // send each track's notes on its own channel (1..12)
  // From incoming real-time messages (Bluetooth thread -> UI thread).
  std::atomic<float> clockBpm{0};          // an external clock's tempo while one is running, else 0
  std::atomic<uint32_t> starts{0},stops{0};   // Start or Continue, and Stop, as counted
};

} // namespace amalthea
