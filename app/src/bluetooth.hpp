#pragma once
// Bluetooth LE MIDI on the Brick, both ways at once:
//  - the Brick advertises the BLE-MIDI service, so a phone, tablet or computer connects to it;
//  - the Brick connects to BLE-MIDI controllers it finds (and reconnects to the last one).
// The XR829 radio is brought up with the stock firmware loader (hciattach, run in a private mount
// namespace that shows it the firmware); the kernel's Bluetooth stack does the rest through its
// management socket and L2CAP ATT sockets. No bluetoothd and no D-Bus.
#include "midi_port.hpp"
#include <algorithm>
#include <array>
#include <atomic>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
namespace amalthea {

struct BleDevice {
  std::string name, address;   // address as AA:BB:CC:DD:EE:FF
  uint8_t addressType = 1;     // 1 public, 2 random (LE); 0 BR/EDR: a speaker or headphones
  int rssi = -127;
  bool connected = false, connecting = false;
  bool audio = false;          // a speaker or headphones (A2DP sink): the stereo output goes there
  bool streaming = false;      // (audio) the sound is going to it now
  int speaker = -1;            // (audio) its place among the speakers (BluetoothAudio's reader): which channels it plays
  int channels = 0;            // (audio, streaming) the channels it takes, as the stream was set up with it: 2 stereo, 1 mono
  bool known = false;          // paired before (a remembered speaker or controller): listed first, whether it is there or not
};
struct BleLink { std::string name, address; bool central = false, ready = false; };

struct BluetoothStatus {
  enum class Power { Off, Starting, On, Failed } power = Power::Off;
  std::string failure;
  std::string audioFailure;       // why the speaker did not take the sound (the last time)
  bool scanning = false;
  std::vector<BleDevice> found;   // BLE-MIDI devices seen recently (and the ones connected)
  std::vector<BleLink> links;     // connections, both roles
  uint64_t serial = 0;            // changes whenever anything above does
};

// The output on its way to the Bluetooth speakers (build 158: up to BluetoothSpeakers at once): the audio thread
// pushes every block (nothing while no speaker plays); the radio's thread takes it, a reader for each speaker playing,
// each at its own pace. Lock-free, one writer and a reader a speaker.
// Each speaker has its own two channels in the ring (build 186): the whole stereo mix on both (push without lanes), or
// an appliance's own channels (ATTIC with two speakers playing: four channels, speaker k on lanes 2k and 2k+1).
constexpr int BluetoothSpeakers = 2, BluetoothLanes = 2 * BluetoothSpeakers;
class BluetoothAudio {
public:
  static constexpr int Rate = 44100, Size = 32768;   // frames (0.74 s)
  // Audio thread. lanes (optional, `stride` floats a frame): speaker k plays lanes[2k] and lanes[2k + 1]; without
  // them every speaker plays the stereo mix.
  void push(const float *stereo, int frames, const float *lanes = nullptr, int stride = 0);
  int available(int reader = 0) const { return int(w.load(std::memory_order_acquire) - r[size_t(reader)].load(std::memory_order_relaxed)); }
  int pop(float *stereo, int frames, int reader = 0);   // radio thread
  void skip(int frames, int reader = 0) { r[size_t(reader)].fetch_add(uint32_t(std::min(frames, available(reader))), std::memory_order_release); }
  void take(bool on, int reader = 0);                // radio thread: start (from now) or stop taking the output
  bool taking() const { for (auto &x : on) if (x.load(std::memory_order_acquire)) return true; return false; }
  bool taking(int reader) const { return on[size_t(reader)].load(std::memory_order_acquire); }
  uint8_t playing() const { uint8_t m = 0; for (int k = 0; k < BluetoothSpeakers; ++k) m |= uint8_t(taking(k)) << k; return m; }   // bit k: speaker k
  // The Brick's volume (the codec's digital volume, raw 0 loudest, 1.16 dB a step; 38 and beyond shown as 0 %, silent
  // here): what goes to the speaker is scaled by it, smoothly, so the volume keys work over Bluetooth too.
  void volume(long raw) { gain.store(gainOf(raw), std::memory_order_relaxed); }
  static float gainOf(long raw);
  std::atomic<uint32_t> overruns{0};
private:
  std::array<float, Size * BluetoothLanes> buffer{};
  std::atomic<uint32_t> w{0};
  std::array<std::atomic<uint32_t>, BluetoothSpeakers> r{};
  std::array<std::atomic<bool>, BluetoothSpeakers> on{};
  std::atomic<float> gain{1.f};
  float applied = 1.f;   // audio thread: the gain reached, ramped to `gain` over a block
};
BluetoothAudio &bluetoothAudio();   // the one the audio thread feeds

class Bluetooth {
public:
  // assets: the folder holding hciattach and firmware/fw_xr829_bt.bin.
  Bluetooth(MidiPort &, std::string assets, std::string name = "AMALTHEA");
  ~Bluetooth();
  void enable(bool on);
  enum Look : uint8_t { LookNowhere = 0, LookSpeakers = 1, LookMidi = 6, LookAll = 7 };   // (the kernel's discovery types: BR/EDR, LE, both)
  void scan(uint8_t what);                                      // look for controllers or speakers (while a page shows them)
  void connect(const std::string &address, uint8_t type);       // and remember it
  void disconnect(const std::string &address);                  // and forget it
  void remember(const std::string &address, uint8_t type);      // reconnect whenever it is seen
  // Type 0 to connect / disconnect: a speaker (its address remembered among the speakers, up to BluetoothSpeakers,
  // reconnected whenever the radio is on; each plays the stereo output). Their pairing keys are kept in `keys` (a file).
  void rememberSpeakers(const std::vector<std::string> &addresses);
  void keys(const std::string &path);
  // The names of the devices the Brick paired with, kept in a file (one "ADDRESS NAME" a line): a paired speaker is
  // listed by its name from the start, even before it answers.
  void names(const std::string &path);
  BluetoothStatus status() const;
private:
  struct Impl;
  std::unique_ptr<Impl> impl;
};

} // namespace amalthea
