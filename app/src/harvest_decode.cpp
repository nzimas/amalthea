#include "harvest_decode.hpp"
#include <algorithm>
#include <cstring>
#include <vector>
#include <opus/opus.h>
// This minimp3 copy asks for its frame scratch through TVS_MALLOC / TVS_FREE (third_party/minimp3/README):
// one buffer per thread, reused for every frame.
namespace { void *mp3Scratch(size_t n) { thread_local std::vector<unsigned char> b; if (b.size() < n) b.resize(n); return b.data(); } }
#define TVS_MALLOC(n) static_cast<mp3dec_scratch_t *>(mp3Scratch(n))
#define TVS_FREE(p) ((void)(p))
#define MINIMP3_IMPLEMENTATION
#define MINIMP3_NO_SIMD_IF_UNSUPPORTED
#include "../third_party/minimp3/minimp3.h"
namespace amalthea::harvest {
namespace {
// ---- EBML, read flat: masters are transparent (their children follow them directly), so a buffer
// cut anywhere still yields every whole block before the cut.
constexpr uint32_t Segment = 0x18538067, Cluster = 0x1F43B675, Tracks = 0x1654AE6B, TrackEntry = 0xAE,
                   BlockGroup = 0xA0, Info = 0x1549A966, Audio = 0xE1, Timecode = 0xE7, SimpleBlock = 0xA3,
                   Block = 0xA1, TimecodeScale = 0x2AD7B1, TrackNumber = 0xD7, CodecId = 0x86, CodecPrivate = 0x63A2;
bool master(uint32_t id) { return id == Segment || id == Cluster || id == Tracks || id == TrackEntry || id == BlockGroup || id == Info || id == Audio; }
// An element ID keeps its length marker; a size drops it (all ones: unknown).
bool readId(const unsigned char *p, size_t n, size_t &at, uint32_t &id) {
  if (at >= n) return false;
  const unsigned char b = p[at];
  int len = b & 0x80 ? 1 : b & 0x40 ? 2 : b & 0x20 ? 3 : b & 0x10 ? 4 : 0;
  if (!len || at + size_t(len) > n) return false;
  id = 0; for (int i = 0; i < len; ++i) id = id << 8 | p[at + size_t(i)];
  at += size_t(len);
  return true;
}
bool readSize(const unsigned char *p, size_t n, size_t &at, uint64_t &size, bool &unknown) {
  if (at >= n) return false;
  const unsigned char b = p[at];
  int len = 1; while (len <= 8 && !(b & (0x80 >> (len - 1)))) ++len;
  if (len > 8 || at + size_t(len) > n) return false;
  uint64_t v = b & (0xff >> len);
  bool ones = v == uint64_t(0xff >> len);
  for (int i = 1; i < len; ++i) { v = v << 8 | p[at + size_t(i)]; ones = ones && p[at + size_t(i)] == 0xff; }
  at += size_t(len);
  size = v; unknown = ones;
  return true;
}
uint64_t readUint(const unsigned char *p, uint64_t n) { uint64_t v = 0; for (uint64_t i = 0; i < n && i < 8; ++i) v = v << 8 | p[i]; return v; }

struct Packet { double time; const unsigned char *data; size_t size; };
struct Stream { int channels = 2, preSkip = 0; bool opus = false; std::vector<Packet> packets; };

// Every Opus packet of the (first) audio track, in order, with its time in seconds.
Stream scan(const std::string &bytes) {
  Stream s;
  const auto *p = reinterpret_cast<const unsigned char *>(bytes.data());
  const size_t n = bytes.size();
  uint64_t scale = 1000000, track = 0, entryTrack = 0, cluster = 0;
  std::string entryCodec;
  size_t at = 0;
  while (at < n) {
    uint32_t id; uint64_t size; bool unknown;
    if (!readId(p, n, at, id) || !readSize(p, n, at, size, unknown)) break;
    if (master(id)) { if (id == TrackEntry) { entryTrack = 0; entryCodec.clear(); } continue; }
    if (unknown || size > n - at) {
      // A leaf running past the end: the buffer was cut inside it.
      break;
    }
    const unsigned char *body = p + at;
    switch (id) {
    case TimecodeScale: scale = readUint(body, size); break;
    case TrackNumber: entryTrack = readUint(body, size); if (entryCodec == "A_OPUS" && !track) track = entryTrack; break;
    case CodecId:
      entryCodec.assign(reinterpret_cast<const char *>(body), size_t(size));
      while (!entryCodec.empty() && !entryCodec.back()) entryCodec.pop_back();
      if (entryCodec == "A_OPUS") { s.opus = true; if (entryTrack && !track) track = entryTrack; }
      break;
    case CodecPrivate:
      if (size >= 19 && !std::memcmp(body, "OpusHead", 8)) { s.channels = std::clamp(int(body[9]), 1, 2); s.preSkip = body[10] | body[11] << 8; s.opus = true; }
      break;
    case Timecode: cluster = readUint(body, size); break;
    case SimpleBlock: case Block: {
      size_t b = 0; uint64_t number; bool u2;
      if (!readSize(body, size_t(size), b, number, u2) || b + 3 > size) break;
      if (track && number != track) break;
      const int16_t rel = int16_t(body[b] << 8 | body[b + 1]);
      const int lacing = (body[b + 2] >> 1) & 3;
      b += 3;
      const double t = double(int64_t(cluster) + rel) * double(scale) / 1e9;
      if (!lacing) { s.packets.push_back({t, body + b, size_t(size) - b}); break; }
      // Laced: several frames share the block (Xiph or fixed sizes; EBML lacing is not used by Opus muxers).
      if (b >= size) break;
      const int frames = body[b++] + 1;
      std::vector<size_t> sizes;
      if (lacing == 1) {
        for (int f = 0; f + 1 < frames && b < size; ++f) { size_t v = 0; while (b < size && body[b] == 255) { v += 255; ++b; } if (b < size) v += body[b++]; sizes.push_back(v); }
      } else if (lacing == 2) {
        const size_t each = (size_t(size) - b) / size_t(frames);
        sizes.assign(size_t(frames - 1), each);
      } else break;
      size_t used = 0; for (auto v : sizes) used += v;
      if (b + used > size) break;
      sizes.push_back(size_t(size) - b - used);
      for (auto v : sizes) { s.packets.push_back({t, body + b, v}); b += v; }
      break;
    }
    default: break;
    }
    at += size_t(size);
  }
  return s;
}
} // namespace

double webmSeconds(const std::string &bytes) {
  const auto s = scan(bytes);
  return s.packets.empty() ? 0 : s.packets.back().time - s.packets.front().time;
}

bool decodeWebmOpus(const std::string &bytes, double from, double seconds, Pcm &out, std::string &error, size_t least) {
  out = Pcm{};
  const auto s = scan(bytes);
  if (!s.opus || s.packets.empty()) { error = "NOT OPUS"; return false; }
  int status = 0;
  OpusDecoder *dec = opus_decoder_create(48000, s.channels, &status);
  if (!dec || status != OPUS_OK) { error = "OPUS FAILED"; return false; }
  const double origin = s.packets.front().time;
  const double begin = origin + std::max(0.0, from), end = begin + seconds;
  // 80 ms of decoding before the window lets the decoder converge; that output is dropped.
  const double warm = begin - 0.08;
  out.rate = 48000; out.channels = 2;
  out.data.reserve(size_t(std::min(seconds, 600.0) * 48000 * 2));
  std::vector<int16_t> frame(5760 * 2);
  int skip = s.preSkip;
  for (const auto &pk : s.packets) {
    if (pk.time < warm && pk.time > origin + 0.001) continue;
    if (pk.time >= end) break;
    const int got = opus_decode(dec, pk.data, opus_int32(pk.size), frame.data(), 5760, 0);
    if (got <= 0) continue;
    int first = 0;
    if (skip) { first = std::min(skip, got); skip -= first; }
    // Samples before `begin` are the warm-up.
    if (pk.time < begin) first = std::max(first, std::min(got, int((begin - pk.time) * 48000)));
    for (int i = first; i < got; ++i) {
      const int16_t l = frame[size_t(i * s.channels)], r = s.channels > 1 ? frame[size_t(i * s.channels + 1)] : l;
      out.data.push_back(l); out.data.push_back(r);
    }
  }
  opus_decoder_destroy(dec);
  if (out.frames() < least) { error = "TOO SHORT"; return false; }
  return true;
}

bool decodeMp3(const std::string &bytes, double from, double seconds, Pcm &out, std::string &error, bool midStream) {
  out = Pcm{};
  mp3dec_t dec; mp3dec_init(&dec);
  mp3dec_frame_info_t info;
  std::vector<int16_t> pcm(MINIMP3_MAX_SAMPLES_PER_FRAME);
  const auto *p = reinterpret_cast<const uint8_t *>(bytes.data());
  size_t at = 0;
  double t = 0;
  int frames = 0;
  while (at < bytes.size()) {
    const int remaining = int(std::min<size_t>(bytes.size() - at, 1 << 20));
    const int samples = mp3dec_decode_frame(&dec, p + at, remaining, pcm.data(), &info);
    if (!info.frame_bytes) break;
    at += size_t(info.frame_bytes);
    if (!samples) continue;
    // The first frames after a mid-stream entry can be garbage (bit reservoir): skip two.
    if (midStream && ++frames <= 2) continue;
    if (!out.rate) { out.rate = info.hz; out.channels = 2; }
    if (info.hz != out.rate) continue;
    const double dur = double(samples) / info.hz;
    if (t + dur <= from) { t += dur; continue; }
    for (int i = 0; i < samples; ++i) {
      const int16_t l = pcm[size_t(i * info.channels)], r = info.channels > 1 ? pcm[size_t(i * info.channels + 1)] : l;
      out.data.push_back(l); out.data.push_back(r);
    }
    t += dur;
    if (t >= from + seconds) break;
  }
  if (!out.rate || out.frames() < size_t(out.rate / 20)) { error = "NOT AUDIO"; return false; }
  return true;
}
} // namespace amalthea::harvest
