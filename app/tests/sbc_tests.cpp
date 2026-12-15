// SBC encoder tests: the frame's layout and CRC, and (where ffmpeg is installed) the sound decoded again by ffmpeg's
// own SBC decoder, which must match what went in.
#include "sbc.hpp"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <string>
#include <vector>
using namespace amalthea;
static void check(bool b, const std::string &m) { if (!b) { std::fprintf(stderr, "FAIL: %s\n", m.c_str()); std::exit(1); } }

static std::vector<float> signal(int frames) {
  std::vector<float> v(size_t(frames) * 2);
  uint32_t z = 1;
  for (int i = 0; i < frames; ++i) {
    const double t = i / 44100.0;
    const double sweep = std::sin(2 * M_PI * (80 * t + 900 * t * t));   // 80 Hz rising
    z = z * 1664525u + 1013904223u;const double noise = (double(z >> 8) / 16777216.0 - .5) * .05;
    v[size_t(i) * 2] = float(.45 * sweep + .2 * std::sin(2 * M_PI * 440 * t) + noise);
    v[size_t(i) * 2 + 1] = float(.45 * sweep - .25 * std::sin(2 * M_PI * 1250 * t) + noise * .5);
  }
  return v;
}

int main() {
  // ---- the frame: header, length, CRC (a known frame: silence)
  {
    SbcEncoder e;
    check(e.frameBytes() == 4 + 8 + (8 + 16 * 53 + 7) / 8, "a frame: 4 + 8 + ceil((8 + 16 x 53) / 8) bytes (joint stereo, bitpool 53)");
    std::vector<float> zero(SbcSamples * 2, 0.f);std::vector<uint8_t> f(size_t(e.frameBytes()));
    const int n = e.encode(zero.data(), f.data());
    check(n == e.frameBytes() && f[0] == 0x9c && f[1] == 0xbd && f[2] == 53, "the header: 44.1 kHz, 16 blocks, joint stereo, loudness, 8 subbands, the bitpool");
    SbcEncoder plain(SbcSettings{44100, 35, false, true});check(plain.frameBytes() == 4 + 8 + (16 * 35 + 7) / 8, "stereo: no join bits");
    // the CRC over a known bit string: the A2DP spec's example (header 0x9c 0xbd 0x35, all scale factors 0)
    uint8_t bits[11]{0xbd, 0x35};
    check(sbcCrc(bits, 88) == f[3], "the CRC covers the header, the join bits and the scale factors");
    e.setBitpool(29);
    check(e.frameBytes() == 4 + 8 + (8 + 16 * 29 + 7) / 8 && e.encode(zero.data(), f.data()) == e.frameBytes() && f[2] == 29,
          "a new bitpool from the next frame: shorter frames that name it");
  }
  // ---- the sound, decoded by ffmpeg's own decoder
  const char *ffmpeg = nullptr;
  for (const char *p : {"/opt/homebrew/bin/ffmpeg", "/usr/local/bin/ffmpeg", "/usr/bin/ffmpeg"}) if (std::filesystem::exists(p)) { ffmpeg = p; break; }
  if (!ffmpeg) { std::printf("sbc ok (no ffmpeg: the decoder check skipped)\n"); return 0; }
  for (int bitpool : {53, 35}) {
    const int frames = 44100 * 2 / SbcSamples * SbcSamples;
    auto in = signal(frames);
    SbcEncoder e(SbcSettings{44100, bitpool, true, true});
    const auto dir = std::filesystem::temp_directory_path();
    const auto sbcPath = (dir / "amalthea-sbc-test.sbc").string(), rawPath = (dir / "amalthea-sbc-test.raw").string();
    { FILE *f = std::fopen(sbcPath.c_str(), "wb");std::vector<uint8_t> b(size_t(e.frameBytes()));
      for (int at = 0; at < frames; at += SbcSamples) { const int n = e.encode(in.data() + size_t(at) * 2, b.data());std::fwrite(b.data(), 1, size_t(n), f); }
      std::fclose(f); }
    const std::string cmd = std::string(ffmpeg) + " -v error -y -f sbc -i " + sbcPath + " -f f32le -ac 2 " + rawPath;
    check(std::system(cmd.c_str()) == 0, "ffmpeg decodes the stream");
    std::vector<float> out;
    { FILE *f = std::fopen(rawPath.c_str(), "rb");float b[2048];size_t n;while ((n = std::fread(b, sizeof(float), 2048, f)) > 0) out.insert(out.end(), b, b + n);std::fclose(f); }
    check(out.size() >= size_t(frames), "as long as it went in");
    // the codec's delay, found; then the error against what went in
    double best = -1e9;int lag = 0;
    for (int d = 0; d < 400; ++d) {
      double s = 0;for (int i = 2000; i < 20000; ++i) s += double(in[size_t(i) * 2]) * double(out[size_t(i + d) * 2]);
      if (s > best) { best = s; lag = d; }
    }
    double sig = 0, err = 0;
    for (int i = 4000; i + lag < frames - 2000; ++i) for (int c = 0; c < 2; ++c) {
      const double a = in[size_t(i) * 2 + size_t(c)], b = out[size_t(i + lag) * 2 + size_t(c)];
      sig += a * a; err += (a - b) * (a - b);
    }
    const double snr = 10 * std::log10(sig / std::max(err, 1e-20));
    std::printf("SBC bitpool %d: %d bytes a frame, delay %d samples, SNR %.1f dB\n", bitpool, e.frameBytes(), lag, snr);
    check(snr > (bitpool >= 50 ? 25 : 18), "decoded, it sounds as it went in (bitpool " + std::to_string(bitpool) + ")");
    std::filesystem::remove(sbcPath);std::filesystem::remove(rawPath);
  }
  std::printf("sbc ok\n");
  return 0;
}
