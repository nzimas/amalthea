#pragma once
// Bluetooth LE MIDI on the Brick, both ways at once:
//  - the Brick advertises the BLE-MIDI service, so a phone, tablet or computer connects to it;
//  - the Brick connects to BLE-MIDI controllers it finds (and reconnects to the last one).
// The XR829 radio is brought up with the stock firmware loader (hciattach, run in a private mount
// namespace that shows it the firmware); the kernel's Bluetooth stack does the rest through its
// management socket and L2CAP ATT sockets. No bluetoothd and no D-Bus.
#include "midi_port.hpp"
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
namespace amalthea {

struct BleDevice {
  std::string name, address;   // address as AA:BB:CC:DD:EE:FF
  uint8_t addressType = 1;     // 1 public, 2 random
  int rssi = -127;
  bool connected = false, connecting = false;
};
struct BleLink { std::string name, address; bool central = false, ready = false; };

struct BluetoothStatus {
  enum class Power { Off, Starting, On, Failed } power = Power::Off;
  std::string failure;
  bool scanning = false;
  std::vector<BleDevice> found;   // BLE-MIDI devices seen recently (and the ones connected)
  std::vector<BleLink> links;     // connections, both roles
  uint64_t serial = 0;            // changes whenever anything above does
};

class Bluetooth {
public:
  // assets: the folder holding hciattach and firmware/fw_xr829_bt.bin.
  Bluetooth(MidiPort &, std::string assets, std::string name = "AMALTHEA");
  ~Bluetooth();
  void enable(bool on);
  void scan(bool on);                                           // look for controllers (while a page shows them)
  void connect(const std::string &address, uint8_t type);       // and remember it
  void disconnect(const std::string &address);                  // and forget it
  void remember(const std::string &address, uint8_t type);      // reconnect whenever it is seen
  BluetoothStatus status() const;
private:
  struct Impl;
  std::unique_ptr<Impl> impl;
};

} // namespace amalthea
