#include "studio_recorder.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <unistd.h>
namespace amalthea {
namespace fs = std::filesystem;
namespace {
float tag(uint32_t v) { float f; std::memcpy(&f, &v, 4); return f; }
uint32_t untag(float f) { uint32_t v; std::memcpy(&v, &f, 4); return v; }
constexpr size_t RecorderRing = size_t(1) << 22;   // floats: ~3.6 s of the mix and 12 stems
constexpr size_t PlayerRing = size_t(1) << 18;     // floats: ~3 s of stereo
constexpr uint64_t HeaderRefresh = uint64_t(StudioRate) * 5;  // rewrite WAV sizes every 5 s of audio
// config: source (bits 0-7), stems (bit 8), tail seconds (bits 16-31)
uint32_t packConfig(StudioSource s, bool stems, int tail) { return uint32_t(s) | (stems ? 1u << 8 : 0) | uint32_t(std::clamp(tail, 1, 600)) << 16; }
void put16(uint8_t *p, uint32_t v) { p[0] = v & 255; p[1] = v >> 8 & 255; }
void put32(uint8_t *p, uint32_t v) { for (int i = 0; i < 4; i++) p[i] = v >> (8 * i) & 255; }
uint32_t get16(const uint8_t *p) { return p[0] | uint32_t(p[1]) << 8; }
uint32_t get32(const uint8_t *p) { return p[0] | uint32_t(p[1]) << 8 | uint32_t(p[2]) << 16 | uint32_t(p[3]) << 24; }
} // namespace

const char *studioSourceName(StudioSource s) {
  switch (s) { case StudioSource::Tracker: return "TRACKER"; case StudioSource::FxRack: return "FX RACK"; case StudioSource::Lifeblood: return "LIFEBLOOD"; case StudioSource::UsbDirect: return "USB DIRECT"; case StudioSource::Granola: return "GRANOLA"; case StudioSource::Drumatic: return "DRUMATIC"; case StudioSource::Arsonist: return "ARSONIST"; case StudioSource::Parliament: return "PARLIAMENT"; case StudioSource::Attic: return "ATTIC"; case StudioSource::Plexus: return "PLEXUS"; case StudioSource::Universe: return "UNIVERSE"; case StudioSource::Vault: return "VAULT"; case StudioSource::Orchestra: return "ORCHESTRA"; case StudioSource::Fireflies: return "FIREFLIES"; case StudioSource::Seance: return "SEANCE"; }
  return "?";
}
std::string studioStemName(StudioSource s, int slot) {
  char b[16];
  if (s == StudioSource::Plexus) return slot == 0 ? "input" : "loop";
  if (s == StudioSource::Universe || s == StudioSource::Vault || s == StudioSource::Seance) return "mix";
  if (s == StudioSource::Lifeblood) return slot == 0 ? "in" : "out";
  std::snprintf(b, sizeof b, s == StudioSource::Drumatic ? "row-%02d" : s == StudioSource::Fireflies ? "pulse-%02d" : s == StudioSource::Parliament || s == StudioSource::Orchestra ? "seat-%02d" : s == StudioSource::Tracker || s == StudioSource::Granola || s == StudioSource::Arsonist ? "track-%02d" : "channel-%d", slot + 1);
  return b;
}

void studioWavHeader(uint8_t (&h)[StudioWavHeader], uint64_t frames) {
  uint64_t bytes64 = frames * 8;
  uint32_t bytes = bytes64 > 0xffffffffull - StudioWavHeader ? uint32_t(0xffffffffu - StudioWavHeader) : uint32_t(bytes64);
  std::memcpy(h, "RIFF", 4); put32(h + 4, bytes + StudioWavHeader - 8); std::memcpy(h + 8, "WAVE", 4);
  std::memcpy(h + 12, "fmt ", 4); put32(h + 16, 18);
  put16(h + 20, 3); put16(h + 22, 2); put32(h + 24, StudioRate); put32(h + 28, StudioRate * 8); put16(h + 32, 8); put16(h + 34, 32); put16(h + 36, 0);
  std::memcpy(h + 38, "fact", 4); put32(h + 42, 4); put32(h + 46, uint32_t(std::min<uint64_t>(frames, 0xffffffffu)));
  std::memcpy(h + 50, "data", 4); put32(h + 54, bytes);
}

bool studioReadWavInfo(const std::string &path, StudioWavInfo &info, std::string &err) {
  info = {};
  FILE *f = std::fopen(path.c_str(), "rb");
  if (!f) { err = "CANNOT OPEN TAKE"; return false; }
  uint8_t riff[12];
  bool ok = std::fread(riff, 1, 12, f) == 12 && !std::memcmp(riff, "RIFF", 4) && !std::memcmp(riff + 8, "WAVE", 4);
  uint64_t at = 12; bool fmt = false;
  while (ok) {
    uint8_t c[8];
    if (std::fread(c, 1, 8, f) != 8) { ok = false; break; }
    uint32_t size = get32(c + 4); at += 8;
    if (!std::memcmp(c, "fmt ", 4)) {
      uint8_t b[16];
      if (size < 16 || std::fread(b, 1, 16, f) != 16) { ok = false; break; }
      info.format = int(get16(b)); info.channels = int(get16(b + 2)); info.rate = int(get32(b + 4)); info.bits = int(get16(b + 14));
      fmt = true;
      if (std::fseek(f, long(at + size + (size & 1)), SEEK_SET)) { ok = false; break; }
    } else if (!std::memcmp(c, "data", 4)) {
      info.dataOffset = at;
      int width = info.channels * info.bits / 8;
      if (!fmt || width <= 0) { ok = false; break; }
      std::fseek(f, 0, SEEK_END); uint64_t end = uint64_t(std::ftell(f));
      uint64_t bytes = std::min<uint64_t>(size, end > at ? end - at : 0);
      // A take interrupted before its sizes were final: trust the file length.
      if (size == 0 || size == 0xffffffffu) bytes = end > at ? end - at : 0;
      info.frames = bytes / uint64_t(width);
      break;
    } else if (std::fseek(f, long(at + size + (size & 1)), SEEK_SET)) { ok = false; break; }
    at += size + (size & 1);
  }
  std::fclose(f);
  if (!ok) { err = "NOT A WAV FILE"; return false; }
  return true;
}

// ---------------------------------------------------------------- recorder
StudioRecorder::StudioRecorder() { thread = std::thread([this] { writer(); }); }
StudioRecorder::~StudioRecorder() {
  armedFlag.store(false, std::memory_order_release);
  quit.store(true, std::memory_order_release);
  if (thread.joinable()) thread.join();
}

bool StudioRecorder::arm(const std::string &sessionFolder, StudioSource source, bool stems, int tailMaxSeconds, std::string &err) {
  if (armed()) return true;
  if (busy()) { err = "FINISHING THE LAST TAKE"; return false; }
  std::error_code ec;
  fs::create_directories(sessionFolder, ec);
  if (ec || !fs::is_directory(sessionFolder)) { err = "CANNOT WRITE TO THE CARD"; return false; }
  if (ring.empty()) { ring.assign(RecorderRing, 0.f); mask = RecorderRing - 1; }
  { std::lock_guard<std::mutex> lock(folderMutex); folder = sessionFolder; }
  armedSource = source; armedStems = stems; armedTailMax = tailMaxSeconds;
  writerFailed.store(false, std::memory_order_relaxed);
  config.store(packConfig(source, stems, tailMaxSeconds), std::memory_order_release);
  armedFlag.store(true, std::memory_order_release);
  return true;
}
void StudioRecorder::disarm() {
  if (!armedFlag.exchange(false, std::memory_order_acq_rel)) return;
  disarmRequests.fetch_add(1, std::memory_order_acq_rel);
}
bool StudioRecorder::poll(StudioTakeResult &r) {
  std::lock_guard<std::mutex> lock(resultMutex);
  if (results.empty()) return false;
  r = std::move(results.front()); results.erase(results.begin()); return true;
}
bool StudioRecorder::busy() const {
  return writerOpen.load(std::memory_order_acquire) || head.load(std::memory_order_acquire) != tail.load(std::memory_order_acquire);
}

bool StudioRecorder::push(const float *header, int headerCount, const float *const *streams, int streamCount, int frames) {
  if (ring.empty()) return false;
  uint64_t h = head.load(std::memory_order_relaxed), t = tail.load(std::memory_order_acquire);
  size_t need = size_t(headerCount) + size_t(streamCount) * size_t(frames) * 2;
  if (need > ring.size() - size_t(h - t)) return false;
  auto copy = [&](const float *src, size_t n) {
    size_t at = size_t(h) & mask, first = std::min(n, ring.size() - at);
    std::memcpy(ring.data() + at, src, first * 4);
    if (n > first) std::memcpy(ring.data(), src + first, (n - first) * 4);
    h += n;
  };
  copy(header, size_t(headerCount));
  for (int s = 0; s < streamCount; s++) copy(streams[s], size_t(frames) * 2);
  head.store(h, std::memory_order_release);
  return true;
}

void StudioRecorder::block(const float *mix, int frames, const float *const *stems, bool running) {
  if (frames <= 0 || frames > MaxBlock || ring.empty()) return;
  auto finish = [&] {
    float h[2] = {tag(PacketEnd), 0};
    endPending = !push(h, 2, nullptr, 0, 0);
  };
  if (endPending) finish();
  uint32_t requests = disarmRequests.load(std::memory_order_acquire);
  bool armedNow = armedFlag.load(std::memory_order_acquire);
  if (requests != disarmSeen) {
    disarmSeen = requests;
    if (audioState == RecordRunning || audioState == RecordTail) finish();
    audioState = RecordOff;
  }
  if (!armedNow) {
    if (audioState == RecordRunning || audioState == RecordTail) finish();
    audioState = RecordOff; stateValue.store(RecordOff, std::memory_order_release); return;
  }
  uint32_t cfg = config.load(std::memory_order_acquire);
  auto source = StudioSource(cfg & 255); bool stemsOn = cfg >> 8 & 1; uint64_t tailMax = uint64_t(cfg >> 16) * StudioRate;
  if (audioState == RecordOff) audioState = RecordArmed;
  if (audioState == RecordTail && running) { finish(); audioState = RecordArmed; }   // a new transport start: a new take
  if (audioState == RecordArmed && running && !endPending) {
    uint32_t m = 0;
    if (stemsOn && stems) for (int s = 0; s < StudioStemSlots; s++) if (stems[s]) m |= 1u << s;
    float h[4] = {tag(PacketStart), tag(m), tag(uint32_t(source)), 0};
    if (push(h, 4, nullptr, 0, 0)) {
      takeMask = m; audioState = RecordRunning; pendingGap = 0; tailFrames = silentFrames = 0;
      takeFrames.store(0, std::memory_order_relaxed); takeDropout.store(false, std::memory_order_relaxed);
    }
  }
  if (audioState == RecordRunning && !running) { audioState = RecordTail; tailFrames = silentFrames = 0; }
  if (audioState == RecordRunning || audioState == RecordTail) {
    static const float silence[MaxBlock * 2] = {};
    const float *streams[1 + StudioStemSlots]; int count = 0;
    streams[count++] = mix;
    for (int s = 0; s < StudioStemSlots; s++) if (takeMask >> s & 1) streams[count++] = stems && stems[s] ? stems[s] : silence;
    if (pendingGap) {
      float h[2] = {tag(PacketGap), tag(uint32_t(std::min<uint64_t>(pendingGap, 0xffffffffu)))};
      if (push(h, 2, nullptr, 0, 0)) pendingGap = 0;
    }
    float h[2] = {tag(PacketData), tag(uint32_t(frames))};
    if (pendingGap || !push(h, 2, streams, count, frames)) { pendingGap += uint64_t(frames); takeDropout.store(true, std::memory_order_relaxed); }
    takeFrames.fetch_add(uint64_t(frames), std::memory_order_relaxed);
    if (audioState == RecordTail) {
      float peak = 0;
      for (int i = 0; i < frames * 2; i++) peak = std::max(peak, std::abs(mix[i]));
      tailFrames += uint64_t(frames);
      silentFrames = peak < StudioSilence ? silentFrames + uint64_t(frames) : 0;
      if (silentFrames >= uint64_t(StudioRate) || tailFrames >= tailMax) { finish(); audioState = RecordArmed; }
    }
  }
  stateValue.store(audioState, std::memory_order_release);
}

void StudioRecorder::writer() {
  struct Out { FILE *file = nullptr; std::string path; };
  std::vector<Out> outs;
  std::string takeFolder, takeName, error;
  uint64_t frames = 0, dropped = 0, sinceHeader = 0;
  bool open = false, failed = false;
  StudioSource source = StudioSource::Tracker;
  uint32_t takeStems = 0;
  std::vector<float> scratch(size_t(MaxBlock) * 2);
  std::vector<char> buffers;
  auto fail = [&](const std::string &why) {
    if (!failed) { failed = true; error = why; writerFailed.store(true, std::memory_order_relaxed); }
    for (auto &o : outs) if (o.file) { std::fclose(o.file); o.file = nullptr; }
  };
  auto writeHeaders = [&](bool final) {
    for (auto &o : outs) {
      if (!o.file) continue;
      uint8_t h[StudioWavHeader]; studioWavHeader(h, frames);
      long end = std::ftell(o.file);
      if (std::fseek(o.file, 0, SEEK_SET) || std::fwrite(h, 1, StudioWavHeader, o.file) != StudioWavHeader || std::fseek(o.file, end, SEEK_SET)) { fail("CARD WRITE FAILED"); return; }
      if (final) { std::fflush(o.file); fsync(fileno(o.file)); }
    }
  };
  auto take = [&](size_t n, float *dst) {   // consume n floats from the ring
    uint64_t t = tail.load(std::memory_order_relaxed);
    size_t at = size_t(t) & mask, first = std::min(n, ring.size() - at);
    if (dst) { std::memcpy(dst, ring.data() + at, first * 4); if (n > first) std::memcpy(dst + first, ring.data(), (n - first) * 4); }
    tail.store(t + n, std::memory_order_release);
  };
  auto startTake = [&](uint32_t stemMask, StudioSource src) {
    failed = false; error.clear(); frames = dropped = sinceHeader = 0; outs.clear(); source = src; takeStems = stemMask;
    std::string base; { std::lock_guard<std::mutex> lock(folderMutex); base = folder; }
    std::error_code ec; fs::create_directories(base, ec);
    int next = 1;
    for (auto &e : fs::directory_iterator(base, ec)) {
      auto n = e.path().filename().string();
      if (n.size() == 8 && n.compare(0, 5, "TAKE-") == 0 && std::isdigit((unsigned char)n[5]) && std::isdigit((unsigned char)n[6]) && std::isdigit((unsigned char)n[7])) next = std::max(next, std::stoi(n.substr(5)) + 1);
    }
    char name[16]; std::snprintf(name, sizeof name, "TAKE-%03d", std::min(next, 999));
    takeName = name; takeFolder = (fs::path(base) / takeName).string();
    open = true; writerOpen.store(true, std::memory_order_release);
    if (next > 999) { fail("999 TAKES IN THIS SESSION"); return; }
    fs::create_directories(takeFolder, ec);
    if (ec) { fail("CANNOT WRITE TO THE CARD"); return; }
    outs.push_back({nullptr, (fs::path(takeFolder) / "mix.wav").string()});
    for (int s = 0; s < StudioStemSlots; s++) if (stemMask >> s & 1) {
      char p[64]; std::snprintf(p, sizeof p, "stem-%02d-%s.wav", s + 1, studioStemName(src, s).c_str());
      outs.push_back({nullptr, (fs::path(takeFolder) / p).string()});
    }
    buffers.assign(outs.size() * (size_t(1) << 18), 0);
    for (size_t i = 0; i < outs.size(); i++) {
      outs[i].file = std::fopen(outs[i].path.c_str(), "wb");
      if (!outs[i].file) { fail("CANNOT WRITE TO THE CARD"); return; }
      std::setvbuf(outs[i].file, buffers.data() + i * (size_t(1) << 18), _IOFBF, size_t(1) << 18);
      uint8_t h[StudioWavHeader]; studioWavHeader(h, 0);
      if (std::fwrite(h, 1, StudioWavHeader, outs[i].file) != StudioWavHeader) { fail("CARD WRITE FAILED"); return; }
    }
  };
  auto endTake = [&] {
    if (!open) return;
    if (!failed) writeHeaders(true);
    for (auto &o : outs) if (o.file) { if (std::fclose(o.file)) fail("CARD WRITE FAILED"); o.file = nullptr; }
    StudioTakeResult r; r.folder = takeFolder; r.name = takeName; r.frames = frames; r.droppedFrames = dropped;
    r.stems = int(outs.size()) - 1; r.failed = failed; r.error = error;
    if (!failed) {
      std::string stems;
      for (int s = 0; s < StudioStemSlots; s++) if (takeStems >> s & 1) { if (!stems.empty()) stems += ','; stems += studioStemName(source, s); }
      if (FILE *f = std::fopen((fs::path(takeFolder) / "take.txt").string().c_str(), "w")) {
        std::fprintf(f, "STUDIO TAKE 1\nsource=%s\nframes=%llu\nrate=%d\nformat=float32\nstems=%s\ndropped=%llu\n",
                     studioSourceName(source), (unsigned long long)frames, StudioRate, stems.c_str(), (unsigned long long)dropped);
        std::fflush(f); fsync(fileno(f)); std::fclose(f);
      }
    }
    { std::lock_guard<std::mutex> lock(resultMutex); results.push_back(std::move(r)); }
    outs.clear(); open = false; writerOpen.store(false, std::memory_order_release);
  };
  auto writeStreams = [&](uint32_t n, bool zeros) {
    for (auto &o : outs) {
      size_t left = size_t(n) * 2;
      while (left) {
        size_t chunk = std::min(left, scratch.size());
        if (zeros) std::fill(scratch.begin(), scratch.begin() + chunk, 0.f); else take(chunk, scratch.data());
        if (o.file && std::fwrite(scratch.data(), 4, chunk, o.file) != chunk) fail("CARD WRITE FAILED");
        left -= chunk;
      }
    }
    frames += n; sinceHeader += n;
    if (!failed && sinceHeader >= HeaderRefresh) { sinceHeader = 0; writeHeaders(false); }
  };
  while (true) {
    uint64_t t = tail.load(std::memory_order_relaxed), h = head.load(std::memory_order_acquire);
    if (t == h) {
      if (quit.load(std::memory_order_acquire)) break;
      std::this_thread::sleep_for(std::chrono::milliseconds(10));
      continue;
    }
    float type; take(1, &type);
    switch (untag(type)) {
    case PacketStart: { float b[3]; take(3, b); if (open) endTake(); startTake(untag(b[0]), StudioSource(untag(b[1]))); break; }
    case PacketData: { float b; take(1, &b); uint32_t n = untag(b);
      if (!open) { take(size_t(n) * 2 * size_t(1 + __builtin_popcount(takeStems)), nullptr); break; }   // (cannot happen: data follows a start)
      writeStreams(n, false); break; }
    case PacketGap: { float b; take(1, &b); uint32_t n = untag(b); if (open) { dropped += n; writeStreams(n, true); } break; }
    case PacketEnd: { float b; take(1, &b); endTake(); break; }
    default: tail.store(h, std::memory_order_release); break;   // corrupt: drop everything queued
    }
  }
  endTake();
}

// ---------------------------------------------------------------- WAV reader / writer
StudioWavReader::~StudioWavReader() { if (file) std::fclose(file); }
bool StudioWavReader::open(const std::string &path, std::string &err) {
  if (!studioReadWavInfo(path, info, err)) return false;
  bool fl = info.format == 3 && info.bits == 32, pcm = info.format == 1 && (info.bits == 16 || info.bits == 24);
  if (info.channels != 2 || info.rate != StudioRate || !(fl || pcm)) { err = "UNSUPPORTED WAV FORMAT"; return false; }
  file = std::fopen(path.c_str(), "rb");
  if (!file || std::fseek(file, long(info.dataOffset), SEEK_SET)) { err = "CANNOT READ THE FILE"; return false; }
  at = 0; return true;
}
bool StudioWavReader::seek(uint64_t frame) {
  at = std::min(frame, info.frames);
  return file && !std::fseek(file, long(info.dataOffset + at * uint64_t(info.bits / 8) * 2), SEEK_SET);
}
size_t StudioWavReader::read(float *dst, size_t n) {
  size_t want = size_t(std::min<uint64_t>(n, info.frames - at)), width = size_t(info.bits / 8) * 2, got = 0;
  if (want && file) {
    raw.resize(want * width);
    got = std::fread(raw.data(), width, want, file);
    const uint8_t *p = raw.data();
    for (size_t i = 0; i < got * 2; i++) {
      float v;
      if (info.bits == 32) std::memcpy(&v, p + i * 4, 4);
      else if (info.bits == 24) { int32_t x = int32_t(uint32_t(p[i * 3]) << 8 | uint32_t(p[i * 3 + 1]) << 16 | uint32_t(p[i * 3 + 2]) << 24) >> 8; v = float(x) / 8388608.f; }
      else { int16_t x = int16_t(uint16_t(p[i * 2]) | uint16_t(p[i * 2 + 1]) << 8); v = float(x) / 32768.f; }
      dst[i] = std::isfinite(v) ? v : 0.f;
    }
  }
  std::fill(dst + got * 2, dst + n * 2, 0.f);
  at += got; return got;
}
StudioWavWriter::~StudioWavWriter() { if (file) close(); }
bool StudioWavWriter::open(const std::string &path, int b, std::string &err) {
  bits = b == 24 || b == 16 ? b : 32; written = 0; ok = true;
  file = std::fopen(path.c_str(), "wb");
  if (!file) { err = "CANNOT WRITE TO THE CARD"; return false; }
  uint8_t h[StudioWavHeader]{}; ok = std::fwrite(h, 1, StudioWavHeader, file) == StudioWavHeader;   // fixed on close
  if (!ok) err = "CARD WRITE FAILED";
  return ok;
}
bool StudioWavWriter::write(const float *in, size_t n) {
  if (!file) return false;
  int width = bits / 8; buffer.resize(n * 2 * size_t(width));
  uint8_t *p = buffer.data();
  auto uniform = [&] { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return float(rng) / 4294967296.f - 0.5f; };
  // Lipshitz 5-tap error feedback at 44.1 kHz (SoX's table), for 16-bit only.
  static const float shape[5] = {2.033f, -2.165f, 1.959f, -1.590f, 0.6149f};
  for (size_t i = 0; i < n * 2; i++) {
    float v = in[i]; if (!std::isfinite(v)) v = 0;
    if (bits == 32) { std::memcpy(p + i * 4, &v, 4); continue; }
    int c = int(i & 1);
    float scale = bits == 24 ? 8388608.f : 32768.f, x = v * scale;
    if (bits == 16) for (int k = 0; k < 5; k++) x -= shape[k] * error[c][k];
    float dithered = x + uniform() + uniform();   // TPDF, +-1 LSB
    float q = std::round(dithered);
    q = std::clamp(q, -scale, scale - 1);
    if (bits == 16) { for (int k = 4; k > 0; k--) error[c][k] = error[c][k - 1]; error[c][0] = std::clamp(q - x, -4.f, 4.f); }
    int32_t s = int32_t(q);
    if (bits == 24) { p[i * 3] = uint8_t(s); p[i * 3 + 1] = uint8_t(s >> 8); p[i * 3 + 2] = uint8_t(s >> 16); }
    else { p[i * 2] = uint8_t(s); p[i * 2 + 1] = uint8_t(s >> 8); }
  }
  if (std::fwrite(p, 1, buffer.size(), file) != buffer.size()) ok = false;
  written += n; return ok;
}
bool StudioWavWriter::close() {
  if (!file) return ok;
  uint8_t h[StudioWavHeader]; studioWavHeader(h, written);
  if (bits != 32) {   // PCM: format 1, its own sizes (the fact chunk stays harmless)
    uint32_t align = uint32_t(bits / 8) * 2, bytes = uint32_t(std::min<uint64_t>(written * align, 0xffffffffu - StudioWavHeader));
    put16(h + 20, 1); put32(h + 28, StudioRate * align); put16(h + 32, align); put16(h + 34, uint32_t(bits));
    put32(h + 54, bytes); put32(h + 4, bytes + StudioWavHeader - 8);
  }
  if (std::fseek(file, 0, SEEK_SET) || std::fwrite(h, 1, StudioWavHeader, file) != StudioWavHeader) ok = false;
  std::fflush(file); fsync(fileno(file));
  if (std::fclose(file)) ok = false;
  file = nullptr; return ok;
}

// ---------------------------------------------------------------- player
StudioPlayer::StudioPlayer() {}
StudioPlayer::~StudioPlayer() { stop(); }
bool StudioPlayer::start(const std::string &wav, std::string &err, uint64_t fromFrame, float gain) {
  stop();
  StudioWavReader probe;
  if (!probe.open(wav, err)) return false;
  if (ring.empty()) { ring.assign(PlayerRing, 0.f); mask = PlayerRing - 1; }
  head.store(0); tail.store(0); played.store(0); totalFrames = probe.frames(); startFrame = std::min(fromFrame, totalFrames);
  stopFlag.store(false); readerDone.store(false);
  thread = std::thread([this, wav, gain] { reader(wav, startFrame, gain); });
  activeFlag.store(true, std::memory_order_release);
  return true;
}
void StudioPlayer::stop() {
  activeFlag.store(false, std::memory_order_release);
  stopFlag.store(true, std::memory_order_release);
  if (thread.joinable()) thread.join();
  // Let a render that saw the player active finish before the ring is reused.
  std::this_thread::sleep_for(std::chrono::milliseconds(15));
}
void StudioPlayer::reader(std::string path, uint64_t from, float gain) {
  StudioWavReader in; std::string err;
  if (!in.open(path, err) || !in.seek(from)) { readerDone.store(true, std::memory_order_release); return; }
  std::vector<float> chunk(8192);
  while (!stopFlag.load(std::memory_order_acquire)) {
    uint64_t h = head.load(std::memory_order_relaxed), t = tail.load(std::memory_order_acquire);
    size_t space = ring.size() - size_t(h - t);
    if (space < chunk.size()) { std::this_thread::sleep_for(std::chrono::milliseconds(5)); continue; }
    size_t got = in.read(chunk.data(), chunk.size() / 2) * 2;
    if (!got) break;
    for (size_t i = 0; i < got; i++) ring[size_t(h + i) & mask] = std::clamp(chunk[i] * gain, -1.f, 1.f);
    head.store(h + got, std::memory_order_release);
  }
  readerDone.store(true, std::memory_order_release);
}
int StudioPlayer::render(float *out, int frames) {
  if (!activeFlag.load(std::memory_order_acquire)) { std::fill(out, out + frames * 2, 0.f); return 0; }
  uint64_t t = tail.load(std::memory_order_relaxed), h = head.load(std::memory_order_acquire);
  size_t n = std::min<size_t>(size_t(frames) * 2, size_t(h - t));
  for (size_t i = 0; i < n; i++) out[i] = ring[size_t(t + i) & mask];
  std::fill(out + n, out + frames * 2, 0.f);
  tail.store(t + n, std::memory_order_release);
  played.fetch_add(n / 2, std::memory_order_relaxed);
  if (n == 0 && readerDone.load(std::memory_order_acquire)) activeFlag.store(false, std::memory_order_release);
  return int(n / 2);
}
} // namespace amalthea
