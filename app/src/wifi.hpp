#pragma once
// Wi-Fi on the Brick: joins one WPA/WPA2 (or open) network and takes an address by DHCP.
// The XR829's Wi-Fi half is the stock driver (xradio_mac, xradio_core, xradio_wlan) and its
// firmware, loaded from the app's own folder on the data partition; the stock wpa_supplicant
// does the association, driven through its control socket. The DHCP client is our own. No
// root image change: the read-only root and the system's mounts are never touched.
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
namespace amalthea {

struct WifiNetwork {
  std::string ssid;          // raw bytes (may be any octets)
  int signal = -100;         // dBm
  bool secured = false;      // WPA / WPA2 personal
  bool supported = true;     // false: WEP or enterprise (not offered)
};
struct WifiStatus {
  enum class Power { Off, Starting, On, Failed } power = Power::Off;
  enum class Link { Idle, Joining, Address, Connected, WrongPassword, NotFound } link = Link::Idle;
  std::string failure;
  std::string ssid;          // the network joined (or being joined)
  int signal = -100;
  std::string address, gateway;   // dotted, once DHCP gave them
  std::vector<std::string> dns;
  std::vector<WifiNetwork> found; // strongest first, one entry per name
  uint64_t serial = 0;            // changes whenever anything above does
};

class Wifi {
public:
  // assets: the folder holding the modules, wpa_supplicant, libnl-tiny.so and firmware/.
  explicit Wifi(std::string assets);
  ~Wifi();
  void enable(bool on);
  void scan(bool on);                                              // keep the list fresh (while a page shows it)
  void join(const std::string &ssid, const std::string &passphrase);   // empty passphrase: open network
  void forget();                                                   // leave and forget the network
  WifiStatus status() const;
private:
  struct Impl;
  std::unique_ptr<Impl> impl;
};

// ---- the parts with no radio in them (tested on the host)
namespace wifi {
// wpa_supplicant writes SSIDs printf-escaped (\xNN, \\, \", \n ...): back to raw bytes.
std::string unescape(const std::string &);
std::string hex(const std::string &);
std::string unhex(const std::string &);   // empty on malformed input
// SCAN_RESULTS: "bssid / frequency / signal level / flags / ssid" lines; hidden networks dropped,
// one entry per name (the strongest), strongest first.
std::vector<WifiNetwork> parseScan(const std::string &);
// A WPA passphrase: 8 .. 63 printable ASCII characters (or none, for an open network).
bool validPassphrase(const std::string &);
// DHCP (RFC 2131) packets: a DISCOVER / REQUEST, and the fields of an OFFER / ACK / NAK.
struct Lease { uint32_t address = 0, server = 0, mask = 0, router = 0, seconds = 0, renew = 0; std::vector<uint32_t> dns; int type = 0; };
std::vector<uint8_t> dhcpPacket(int type, uint32_t xid, const uint8_t mac[6], uint32_t requested, uint32_t server, uint32_t client);
bool parseDhcp(const uint8_t *, size_t, uint32_t xid, const uint8_t mac[6], Lease &);
std::string dotted(uint32_t);   // host order
} // namespace wifi
} // namespace amalthea
