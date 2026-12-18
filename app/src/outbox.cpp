#include "outbox.hpp"
#include "usb_audio_out.hpp"
#include "usb_role.hpp"
#include "fx_rack.hpp"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstring>
#include <mutex>
#ifdef AMALTHEA_USB_HOST
#include <alsa/asoundlib.h>
#include <cerrno>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <dirent.h>
#include <iterator>
#include <pthread.h>
#include <thread>
#include <unistd.h>
#endif
namespace amalthea {

std::string outboxDestinationName(int d) {
  if (d <= OutboxOff || d >= OutboxDestinations) return "OFF";
  if (d < OutboxFirstPair) return std::to_string(d);
  int a = (d - OutboxFirstPair) * 2 + 1;
  return std::to_string(a) + "-" + std::to_string(a + 1);
}
uint8_t outboxDestinationMask(int d) {
  if (d <= OutboxOff || d >= OutboxDestinations) return 0;
  if (d < OutboxFirstPair) return uint8_t(1u << (d - 1));
  return uint8_t(3u << ((d - OutboxFirstPair) * 2));
}
void outboxAdd(const float *in, int frames, int d, float *out) {
  if (d <= OutboxOff || d >= OutboxDestinations) return;
  if (d < OutboxFirstPair) {
    const int o = d - 1;
    for (int i = 0; i < frames; ++i) out[i * OutboxOutputs + o] += (in[i * 2] + in[i * 2 + 1]) * .70710678f;
    return;
  }
  const int o = (d - OutboxFirstPair) * 2;
  for (int i = 0; i < frames; ++i) { out[i * OutboxOutputs + o] += in[i * 2]; out[i * OutboxOutputs + o + 1] += in[i * 2 + 1]; }
}

// ---- the setup protocol
std::vector<uint8_t> outboxPack(const std::vector<uint8_t> &d) {
  std::vector<uint8_t> o;
  for (size_t i = 0; i < d.size(); i += 7) {
    size_t n = std::min<size_t>(7, d.size() - i);
    uint8_t h = 0;
    for (size_t k = 0; k < n; ++k) if (d[i + k] & 0x80) h |= uint8_t(1u << (6 - k));
    o.push_back(h);
    for (size_t k = 0; k < n; ++k) o.push_back(d[i + k] & 0x7f);
  }
  return o;
}
std::vector<uint8_t> outboxUnpack(const std::vector<uint8_t> &d) {
  std::vector<uint8_t> o;uint8_t h = 0;
  for (size_t i = 0; i < d.size(); ++i) {
    size_t k = i % 8;
    if (!k) h = d[i]; else o.push_back(uint8_t(d[i] | ((h << k) & 0x80)));
  }
  return o;
}
std::vector<uint8_t> outboxMessage(uint8_t command, const std::vector<uint8_t> &payload) {
  std::vector<uint8_t> m = {0xf0, 0x00, 0x20, 0x3c, 0x17, 0x00, command};
  auto p = outboxPack(payload);
  m.insert(m.end(), p.begin(), p.end());
  m.push_back(0xf7);
  return m;
}
bool outboxReply(const std::vector<uint8_t> &m, int &command, int &status, std::vector<uint8_t> &payload) {
  if (m.size() < 9 || m[0] != 0xf0 || m.back() != 0xf7 || m[1] != 0 || m[2] != 0x20 || m[3] != 0x3c || m[4] != 0x17) return false;
  command = m[6]; status = m[7];
  payload = outboxUnpack(std::vector<uint8_t>(m.begin() + 8, m.end() - 1));
  return true;
}
bool outboxParseHandshake(const std::vector<uint8_t> &p, std::string &version, std::vector<int> &slots) {
  std::string s(p.begin(), p.end());
  auto zero = s.find('\0');
  if (zero != std::string::npos) s.resize(zero);
  auto field = [&](const char *key) -> std::string {
    auto at = s.find(std::string("\"") + key + "\"");
    if (at == std::string::npos) at = s.find(std::string("'") + key + "'");
    if (at == std::string::npos) return "";
    at = s.find(':', at);
    if (at == std::string::npos) return "";
    return s.substr(at + 1);
  };
  std::string v = field("version");
  auto q = v.find_first_of("\"'");
  if (q == std::string::npos) return false;
  auto e = v.find_first_of("\"'", q + 1);
  if (e == std::string::npos) return false;
  version = v.substr(q + 1, e - q - 1);
  slots.clear();
  std::string sl = field("slots");
  auto open = sl.find('['), close = sl.find(']');
  if (open != std::string::npos && close != std::string::npos && close > open) {
    int n = -1;
    for (size_t i = open + 1; i <= close; ++i) {
      char c = sl[i];
      if (c >= '0' && c <= '9') n = (n < 0 ? 0 : n * 10) + (c - '0');
      else { if (n >= 0 && n < 128) slots.push_back(n); n = -1; }
    }
  }
  return !version.empty();
}
bool outboxParseProfile(const std::vector<uint8_t> &payload, OutboxProfile &out) {
  // Record (the web app's storage container, version 0): version, name[32], VID, PID, audio
  // outputs, stereo pairs, channels, 8 x u64 routing masks @40, 8 x 22 CV @104, 8 x u16 volume
  // @280, 4 x i16 balance @296. Some replies lead with the slot number.
  auto parse = [&](const uint8_t *p, size_t n) {
    if (n < 104 || p[0] != 0 || p[37] > 8) return false;
    OutboxProfile r;
    r.read = true;
    size_t len = 0;
    while (len < 32 && p[1 + len]) ++len;
    r.name.assign(reinterpret_cast<const char *>(p + 1), len);
    r.audioOuts = p[37]; r.stereo = p[38];
    for (int k = 0; k < OutboxOutputs; ++k) {
      uint64_t m = 0;
      for (int b = 0; b < 8; ++b) m |= uint64_t(p[40 + k * 8 + b]) << (8 * b);
      r.route[size_t(k)] = m;
      r.volume[size_t(k)] = n >= 296 ? p[280 + k * 2] | p[281 + k * 2] << 8 : -1;
    }
    out = r;
    return true;
  };
  if (parse(payload.data(), payload.size())) return true;
  return payload.size() > 1 && parse(payload.data() + 1, payload.size() - 1);
}
std::string outboxProfileProblem(const OutboxProfile &p) {
  if (!p.read) return "";
  if (p.audioOuts < OutboxOutputs) {
    int first = p.audioOuts + 1;
    return first == OutboxOutputs ? "OUT 8 IS CV" : "OUT " + std::to_string(first) + "-8 ARE CV";
  }
  for (int k = 0; k < OutboxOutputs; ++k)
    if (p.route[size_t(k)] != (uint64_t(1) << k)) return "OUT " + std::to_string(k + 1) + " ROUTED ELSEWHERE";
  if (p.stereo) return "STEREO PAIRS SET";
  return "";
}

int usbCaptureChannels(const std::string &s) {
  auto at = s.find("Capture:");
  if (at == std::string::npos) return 0;
  const auto end = std::min(s.size(), s.find("Playback:", at));
  int most = 0;
  while ((at = s.find("Channels:", at)) != std::string::npos && at < end) {
    at += 9;
    int n = 0;
    while (at < end && s[at] == ' ') ++at;
    while (at < end && s[at] >= '0' && s[at] <= '9' && n < 1000) n = n * 10 + (s[at++] - '0');
    most = std::max(most, n);
  }
  return most;
}

#ifdef AMALTHEA_USB_HOST
namespace {
double seconds() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
std::string readLine(const std::string &path) { std::ifstream f(path); std::string s; std::getline(f, s); return s; }
// The Outbox 8's ALSA card (Elektron's vendor id 0x1935), or -1.
int findCard() {
  int card = -1;
  while (snd_card_next(&card) >= 0 && card >= 0) {
    std::string id = readLine("/proc/asound/card" + std::to_string(card) + "/usbid");
    if (id.rfind("1935:", 0) != 0) continue;
    char *name = nullptr;
    if (snd_card_get_longname(card, &name) >= 0 && name) {
      bool outbox = strstr(name, "Outbox") != nullptr;
      free(name);
      if (outbox) return card;
    }
  }
  return -1;
}
} // namespace

// The first device on the bus that is not a hub: its name, and what its sound card takes in.
static OutboxOut::Found findDevice() {
  OutboxOut::Found r;
  DIR *d = opendir("/sys/bus/usb/devices");
  if (!d) return r;
  while (auto *e = readdir(d)) {
    const std::string id = e->d_name, dir = "/sys/bus/usb/devices/" + id;
    if (id.empty() || id[0] < '0' || id[0] > '9' || id.find('-') == std::string::npos || id.find(':') != std::string::npos) continue;
    if (readLine(dir + "/bDeviceClass") == "09") continue;
    const std::string usb = readLine(dir + "/idVendor") + ":" + readLine(dir + "/idProduct");
    std::string product = readLine(dir + "/product"), words = product;
    int channels = 0; bool card = false;
    for (int k = 0; k < 16; ++k) {
      const std::string at = "/proc/asound/card" + std::to_string(k);
      if (readLine(at + "/usbid") != usb) continue;
      card = true;
      words += " " + readLine("/sys/class/sound/card" + std::to_string(k) + "/device/interface");   // (another Brick's name)
      std::ifstream f(at + "/stream0");
      channels = std::max(channels, usbCaptureChannels(std::string(std::istreambuf_iterator<char>(f), {})));
    }
    const int firmware = fm1Firmware(words);
    r.name = firmware ? fm1Name(firmware) : product.empty() ? "USB " + usb : product;
    for (auto &c : r.name) c = char(std::toupper(static_cast<unsigned char>(c)));
    r.detail = channels == 2 ? "STEREO" : channels == 1 ? "MONO" : channels ? std::to_string(channels) + " CHANNELS" : card ? "NO AUDIO INPUT" : "NOT AN AUDIO DEVICE";
    break;
  }
  closedir(d);
  return r;
}

struct OutboxOut::Impl {
  // 44.1 kHz in, 48 kHz out: 2048 input frames (46 ms) of fill, read through the sinc.
  DriftBridge bridge{OutboxOutputs, 16384, 2048, 44100.0 / OutboxRate, true};
  std::atomic<bool> alive{true}, wanted{false}, open{false}, looking{false};
  Found onPort;   // (under textMutex)
  std::atomic<int> current{int(OutboxState::Absent)}, portState{0};
  std::mutex textMutex;std::string text;
  std::thread worker;
  Impl() { worker = std::thread([this] { run(); }); }
  ~Impl() { alive = false; if (worker.joinable()) worker.join(); }
  void say(const std::string &s) { std::lock_guard<std::mutex> lock(textMutex); text = s; }
  void log(const std::string &s) {
    fprintf(stderr, "OUTBOX 8: %s\n", s.c_str());
    // Kept in /tmp until the next boot: the laptop is unplugged while the Outbox is on the port.
    if (FILE *f = fopen("/tmp/amalthea-outbox.log", "a")) {
      fseek(f, 0, SEEK_END);long size = ftell(f);
      if (size < 256 * 1024) fprintf(f, "%.1f %s\n", seconds(), s.c_str());
      fclose(f);
    }
  }
  // The read-only handshake and profile request, on the Outbox's MIDI port.
  void identify(int card) {
    char name[32]; snprintf(name, sizeof name, "hw:%d,0,0", card);
    snd_rawmidi_t *in = nullptr, *out = nullptr;
    if (snd_rawmidi_open(&in, &out, name, SND_RAWMIDI_NONBLOCK) < 0) { log("no MIDI port"); return; }
    std::vector<uint8_t> partial;
    auto exchange = [&](uint8_t command, const std::vector<uint8_t> &payload, std::vector<uint8_t> &reply) {
      auto m = outboxMessage(command, payload);
      if (snd_rawmidi_write(out, m.data(), m.size()) < 0) return -1;
      snd_rawmidi_drain(out);
      double until = seconds() + 1.5;
      while (seconds() < until) {
        uint8_t b[256];
        auto n = snd_rawmidi_read(in, b, sizeof b);
        if (n <= 0) { usleep(2000); continue; }
        for (ssize_t i = 0; i < n; ++i) {
          if (b[i] == 0xf0) partial.assign(1, 0xf0);
          else if (!partial.empty()) {
            partial.push_back(b[i]);
            if (b[i] == 0xf7) {
              int c = 0, s = 0;
              if (outboxReply(partial, c, s, reply) && c == command + 0x40) { partial.clear(); return s; }
              partial.clear();
            }
          }
        }
      }
      return -1;
    };
    std::vector<uint8_t> reply, hello = {'B', 'O', 'N', 'J', 'O', 'U', 'R', 0};
    std::string version;std::vector<int> slots;
    if (exchange(6, hello, reply) == 0 && outboxParseHandshake(reply, version, slots)) {
      std::string problem;OutboxProfile profile;
      // The Computer/Host profile is the one the Outbox uses as a USB interface.
      for (int slot : slots) {
        OutboxProfile p;
        if (exchange(4, {uint8_t(slot)}, reply) == 0 && outboxParseProfile(reply, p)) {
          if (!profile.read || p.name == "Computer/Host") profile = p;
        }
      }
      problem = outboxProfileProblem(profile);
      say(problem.empty() ? "OS " + version : problem);
      log("OS " + version + ", profile " + (profile.read ? "'" + profile.name + "' " + std::to_string(profile.audioOuts) + " audio outputs" : "unread") + (problem.empty() ? "" : ", " + problem));
    } else log("no handshake reply");
    snd_rawmidi_close(in);
    snd_rawmidi_close(out);
  }
  void run() {
    sched_param param{};param.sched_priority = 11;pthread_setschedparam(pthread_self(), SCHED_FIFO, &param);
    BrickUsbRole role;
    role.sourceOnly = true;
    snd_pcm_t *pcm = nullptr;
    snd_pcm_format_t format = SND_PCM_FORMAT_S32_LE;int channels = OutboxOutputs, bytes = 4;
    double nextScan = 0, nextAlive = 0, nextLook = 0;
    snd_pcm_uframes_t period = 256;
    std::vector<float> frames, dcIn(OutboxOutputs), dcOut(OutboxOutputs);
    std::vector<uint8_t> samples;
    snd_pcm_status_t *status;snd_pcm_status_alloca(&status);
    auto closePcm = [&](const char *why) {
      if (pcm) { snd_pcm_close(pcm); log(why); }
      pcm = nullptr;open = false;current = int(OutboxState::Absent);
    };
    while (alive) {
      double now = seconds();
      const bool look = looking.load(std::memory_order_relaxed);
      role.hold = look;
      role.poll(wanted.load(std::memory_order_relaxed), now);
      if (now >= nextLook) {
        nextLook = now + .5;
        Found f;
        if (look) f = findDevice();
        std::lock_guard<std::mutex> lock(textMutex); onPort = std::move(f);
      }
      portState = role.state;
      if (!pcm) {
        if (now < nextScan) { usleep(40000); continue; }
        nextScan = now + .5;
        int card = findCard();
        if (card < 0) continue;
        char name[32]; snprintf(name, sizeof name, "hw:%d,0", card);
        if (snd_pcm_open(&pcm, name, SND_PCM_STREAM_PLAYBACK, SND_PCM_NONBLOCK) < 0) { pcm = nullptr; current = int(OutboxState::Error); nextScan = now + 2; continue; }
        snd_pcm_hw_params_t *hw;snd_pcm_hw_params_alloca(&hw);
        bool ok = snd_pcm_hw_params_any(pcm, hw) >= 0 && snd_pcm_hw_params_set_access(pcm, hw, SND_PCM_ACCESS_RW_INTERLEAVED) >= 0;
        // The Outbox 8 offers 32-bit; take what the descriptor has.
        const std::pair<snd_pcm_format_t, int> formats[] = {{SND_PCM_FORMAT_S32_LE, 4}, {SND_PCM_FORMAT_S24_3LE, 3}, {SND_PCM_FORMAT_S16_LE, 2}};
        bool formatOk = false;
        for (auto f : formats) if (ok && snd_pcm_hw_params_test_format(pcm, hw, f.first) == 0) { format = f.first; bytes = f.second; formatOk = true; break; }
        unsigned maxChannels = 0;
        ok = ok && formatOk && snd_pcm_hw_params_set_format(pcm, hw, format) >= 0 && snd_pcm_hw_params_get_channels_max(hw, &maxChannels) >= 0;
        channels = int(std::min<unsigned>(maxChannels, OutboxOutputs));
        unsigned rate = OutboxRate;
        snd_pcm_uframes_t buffer = 1024;period = 256;
        ok = ok && channels > 0 && snd_pcm_hw_params_set_channels(pcm, hw, unsigned(channels)) >= 0 && snd_pcm_hw_params_set_rate(pcm, hw, rate, 0) >= 0 &&
             snd_pcm_hw_params_set_period_size_near(pcm, hw, &period, nullptr) >= 0 && snd_pcm_hw_params_set_buffer_size_near(pcm, hw, &buffer) >= 0 && snd_pcm_hw_params(pcm, hw) >= 0;
        snd_pcm_sw_params_t *sw;snd_pcm_sw_params_alloca(&sw);
        ok = ok && snd_pcm_sw_params_current(pcm, sw) >= 0 && snd_pcm_sw_params_set_start_threshold(pcm, sw, period) >= 0 && snd_pcm_sw_params_set_avail_min(pcm, sw, period) >= 0 && snd_pcm_sw_params(pcm, sw) >= 0;
        if (!ok) { snd_pcm_close(pcm); pcm = nullptr; current = int(OutboxState::Error); say("CANNOT OPEN"); log("cannot configure " + std::string(name)); nextScan = now + 2; continue; }
        log(std::string(name) + ": " + std::to_string(channels) + " ch, " + std::to_string(bytes * 8) + "-bit, 48000 Hz, period " + std::to_string(period) + ", buffer " + std::to_string(buffer));
        say("");
        identify(card);
        frames.assign(size_t(period) * OutboxOutputs, 0.f);samples.assign(size_t(period) * size_t(channels) * size_t(bytes), 0);
        std::fill(dcIn.begin(), dcIn.end(), 0.f);std::fill(dcOut.begin(), dcOut.end(), 0.f);
        bridge.restart();open = true;current = int(OutboxState::Streaming);
      }
      snd_pcm_wait(pcm, 100);
      if (seconds() >= nextAlive) {
        nextAlive = seconds() + .25;
        if (snd_pcm_status(pcm, status) < 0 || snd_pcm_state(pcm) == SND_PCM_STATE_DISCONNECTED) { closePcm("closed: disconnected"); continue; }
      }
      auto avail = snd_pcm_avail_update(pcm);
      if (avail < 0) {
        if (avail == -EPIPE || avail == -ESTRPIPE) { snd_pcm_prepare(pcm); bridge.restart(); log("underrun"); continue; }
        closePcm("closed: unplugged");continue;
      }
      while (avail >= snd_pcm_sframes_t(period)) {
        const int n = int(period);
        bridge.pull(frames.data(), n);
        // The outputs are DC-coupled: a 4 Hz high-pass keeps any offset off them.
        constexpr float R = .99948f;
        for (int i = 0; i < n; ++i)
          for (int c = 0; c < channels; ++c) {
            float x = frames[size_t(i) * OutboxOutputs + size_t(c)], y = x - dcIn[size_t(c)] + R * dcOut[size_t(c)];
            dcIn[size_t(c)] = x;dcOut[size_t(c)] = std::isfinite(y) ? y : 0.f;
            double v = std::clamp(double(dcOut[size_t(c)]), -1.0, 1.0);
            uint8_t *d = &samples[(size_t(i) * size_t(channels) + size_t(c)) * size_t(bytes)];
            if (bytes == 4) { int32_t s = int32_t(std::lrint(v * 2147483392.0)); memcpy(d, &s, 4); }
            else if (bytes == 3) { int32_t s = int32_t(std::lrint(v * 8388607.0)); d[0] = uint8_t(s); d[1] = uint8_t(s >> 8); d[2] = uint8_t(s >> 16); }
            else { int16_t s = int16_t(std::lrint(v * 32767.0)); memcpy(d, &s, 2); }
          }
        auto written = snd_pcm_writei(pcm, samples.data(), period);
        if (written == -EAGAIN) break;
        if (written < 0) { if (snd_pcm_recover(pcm, int(written), 1) < 0) closePcm("closed: write failed"); else bridge.restart(); break; }
        avail -= written;
      }
    }
    closePcm("closed");
  }
};
OutboxOut::OutboxOut() : impl(std::make_unique<Impl>()) {}
OutboxOut::~OutboxOut() = default;
void OutboxOut::push(const float *in, int frames) { if (impl->open.load(std::memory_order_relaxed)) impl->bridge.push(in, frames); }
void OutboxOut::want(bool on) { impl->wanted.store(on, std::memory_order_relaxed); }
bool OutboxOut::present() const { return impl->open.load(std::memory_order_relaxed); }
OutboxState OutboxOut::state() const { return OutboxState(impl->current.load(std::memory_order_relaxed)); }
std::string OutboxOut::status() const { std::lock_guard<std::mutex> lock(impl->textMutex); return impl->text; }
int OutboxOut::port() const { return impl->portState.load(std::memory_order_relaxed); }
void OutboxOut::look(bool on) { impl->looking.store(on, std::memory_order_relaxed); }
OutboxOut::Found OutboxOut::found() const { std::lock_guard<std::mutex> lock(impl->textMutex); return impl->onPort; }
#else
struct OutboxOut::Impl {};
OutboxOut::OutboxOut() {}
OutboxOut::~OutboxOut() = default;
void OutboxOut::push(const float *, int) {}
void OutboxOut::want(bool) {}
bool OutboxOut::present() const { return false; }
OutboxState OutboxOut::state() const { return OutboxState::Absent; }
std::string OutboxOut::status() const { return ""; }
int OutboxOut::port() const { return 0; }
void OutboxOut::look(bool) {}
OutboxOut::Found OutboxOut::found() const { return {}; }
#endif
} // namespace amalthea
