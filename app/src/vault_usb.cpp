// SPDX-License-Identifier: GPL-3.0-or-later
// MIDI off a wire, and the devices on the USB port (vault_dsp.hpp).
#include "vault_dsp.hpp"
#include <chrono>
#include <cstring>
#include <thread>
#ifdef AMALTHEA_USB_HOST
#include <algorithm>
#include <alsa/asoundlib.h>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <mutex>
#include <poll.h>
#include <string>
#include <vector>
#endif
namespace amalthea {
bool MidiWire::byte(uint8_t b, MidiEvent &o) {
  if (b >= 0xf8) { o = MidiEvent{}; o.bytes[0] = b; o.length = 1; return true; }   // real time, wherever it falls
  if (b == 0xf0) { sysex = true; status = 0; return false; }
  if (b >= 0xf0) { sysex = false; status = 0; return false; }                      // (system common: nothing VAULT needs, and it ends running status)
  if (b & 0x80) { sysex = false; status = b; have = 0; return false; }
  if (sysex || !status) return false;
  data[have++] = b; const int need = (status & 0xe0) == 0xc0 ? 1 : 2; if (have < need) return false;
  o = MidiEvent{}; o.bytes[0] = status; o.bytes[1] = data[0]; o.bytes[2] = need == 2 ? data[1] : 0; o.length = uint8_t(need + 1); have = 0; return true;
}

#ifdef AMALTHEA_USB_HOST
struct UsbMidi::Impl {
  struct Port { snd_rawmidi_t *in = nullptr; std::string id, name; MidiWire wire; };
  MidiPort &port; std::atomic<bool> alive{true}, wanted{false}; mutable std::mutex mutex; std::string shown; std::vector<Port> open; std::thread worker;
  explicit Impl(MidiPort &p) : port(p) { worker = std::thread([this] { run(); }); }
  ~Impl() { alive = false; if (worker.joinable()) worker.join(); }
  static std::string line(const std::string &path) { std::ifstream f(path); std::string s; std::getline(f, s); return s; }
  void shut() { for (auto &q : open) if (q.in) snd_rawmidi_close(q.in); open.clear(); show(); }
  void show() { std::string s; for (auto &q : open) if (s.find(q.name) == std::string::npos) s += (s.empty() ? "" : " + ") + q.name; std::lock_guard<std::mutex> l(mutex); shown = s; }
  // Every raw MIDI input of every USB sound card: its subdevices are a multi-port interface's sockets. (Not the OUTBOX 8's:
  // its setup travels there, and it plays nothing. Not the Brick's own side of a computer's cable: it has no usbid.)
  void look() {
    bool changed = false; int card = -1;
    while (snd_card_next(&card) >= 0 && card >= 0) {
      const std::string usb = line("/proc/asound/card" + std::to_string(card) + "/usbid"); if (usb.empty()) continue;
      char *text = nullptr; std::string name = snd_card_get_name(card, &text) >= 0 && text ? text : "USB MIDI"; free(text); if (usb.rfind("1935:", 0) == 0 && name.find("Outbox") != std::string::npos) continue;
      snd_ctl_t *ctl = nullptr; char hw[32]; std::snprintf(hw, sizeof hw, "hw:%d", card); if (snd_ctl_open(&ctl, hw, SND_CTL_NONBLOCK) < 0) continue;
      int device = -1;
      while (snd_ctl_rawmidi_next_device(ctl, &device) >= 0 && device >= 0) {
        snd_rawmidi_info_t *info; snd_rawmidi_info_alloca(&info); snd_rawmidi_info_set_device(info, unsigned(device)); snd_rawmidi_info_set_subdevice(info, 0); snd_rawmidi_info_set_stream(info, SND_RAWMIDI_STREAM_INPUT); if (snd_ctl_rawmidi_info(ctl, info) < 0) continue;
        const int subs = int(snd_rawmidi_info_get_subdevices_count(info));
        for (int s = 0; s < std::max(1, subs) && open.size() < 16; ++s) {
          char at[48]; std::snprintf(at, sizeof at, "hw:%d,%d,%d", card, device, s); const std::string id = std::string(at) + " " + usb; bool have = false; for (auto &q : open) have |= q.id == id; if (have) continue;
          Port q; q.id = id; q.name = name; for (auto &c : q.name) c = char(std::toupper(static_cast<unsigned char>(c))); if (snd_rawmidi_open(&q.in, nullptr, at, SND_RAWMIDI_NONBLOCK) < 0) continue;
          snd_rawmidi_params_t *rp; snd_rawmidi_params_alloca(&rp); if (snd_rawmidi_params_current(q.in, rp) >= 0) { snd_rawmidi_params_set_buffer_size(q.in, rp, 16384); snd_rawmidi_params_set_avail_min(q.in, rp, 1); snd_rawmidi_params(q.in, rp); }
          std::fprintf(stderr, "VAULT: MIDI from %s (%s)\n", name.c_str(), at); open.push_back(std::move(q)); changed = true;
        }
      }
      snd_ctl_close(ctl);
    }
    if (changed) show();
  }
  static uint32_t milliseconds() { return uint32_t(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count()); }
  void run() {
    auto next = std::chrono::steady_clock::now(); pollfd fds[32];
    while (alive) {
      if (!wanted) { if (!open.empty()) shut(); std::this_thread::sleep_for(std::chrono::milliseconds(100)); continue; }
      if (std::chrono::steady_clock::now() >= next) { look(); next = std::chrono::steady_clock::now() + std::chrono::seconds(1); }
      int n = 0; for (auto &q : open) if (n < 30) n += snd_rawmidi_poll_descriptors(q.in, fds + n, unsigned(32 - n));
      if (!n) { std::this_thread::sleep_for(std::chrono::milliseconds(50)); continue; }
      poll(fds, nfds_t(n), 100); const uint32_t now = milliseconds(); bool lost = false;
      for (size_t k = 0; k < open.size();) {
        auto &q = open[k]; uint8_t b[512]; const auto got = snd_rawmidi_read(q.in, b, sizeof b);
        if (got < 0 && got != -EAGAIN) { std::fprintf(stderr, "VAULT: %s gone\n", q.name.c_str()); snd_rawmidi_close(q.in); open.erase(open.begin() + long(k)); lost = true; continue; }
        for (long i = 0; i < got; ++i) { MidiEvent e; if (q.wire.byte(b[i], e) && e.bytes[0] < 0xf8) { e.milliseconds = now; port.usb.push(e); } }
        ++k;
      }
      if (lost) { MidiEvent e; for (int c = 0; c < 16; ++c) { e.bytes[0] = uint8_t(0xb0 | c); e.bytes[1] = 123; e.length = 3; e.milliseconds = now; port.usb.push(e); } show(); }   // (pulled out with a key down: let go)
    }
    shut();
  }
};
UsbMidi::UsbMidi(MidiPort &p) : impl(new Impl(p)) {}
void UsbMidi::want(bool on) { impl->wanted = on; }
std::string UsbMidi::name() const { std::lock_guard<std::mutex> l(impl->mutex); return impl->shown; }
#else
struct UsbMidi::Impl {};
UsbMidi::UsbMidi(MidiPort &) {}
void UsbMidi::want(bool) {}
std::string UsbMidi::name() const { return ""; }
#endif
UsbMidi::~UsbMidi() = default;
} // namespace amalthea
