#pragma once
// SBC, the codec every A2DP sink takes (A2DP 1.3, appendix B): the encoder only. Eight subbands, sixteen blocks,
// joint stereo (each subband's left and right sent as mid and side when that is cheaper), LOUDNESS bit allocation.
// A frame is 128 stereo samples. Plain floats; about 30 multiplies a sample.
#include <array>
#include <cstddef>
#include <cstdint>
namespace amalthea {

struct SbcSettings {
  int rate = 44100;      // 16000, 32000, 44100 or 48000
  int bitpool = 53;      // 2 .. 250 (53: A2DP's "high quality" at 44.1 kHz, 328 kbit/s)
  bool joint = true;     // joint stereo (else plain stereo)
  bool loudness = true;  // LOUDNESS allocation (else SNR)
};
constexpr int SbcSamples = 128;   // stereo samples in a frame (16 blocks of 8 subbands)

class SbcEncoder {
public:
  explicit SbcEncoder(const SbcSettings & = {});
  void reset();
  int frameBytes() const;                                   // every frame is this long
  // One frame from 128 interleaved stereo samples (-1 .. 1); returns its length (frameBytes()).
  int encode(const float *stereo, uint8_t *out);
  const SbcSettings &settings() const { return s; }
  // A new bitpool from the next frame on (each frame names its own, so a sink follows); the filter keeps its history.
  void setBitpool(int bitpool);
private:
  SbcSettings s;
  std::array<std::array<float, 80>, 2> x{};   // each channel's last 80 samples (newest first)
};
uint8_t sbcCrc(const uint8_t *bits, int count);   // the frame CRC over `count` bits (MSB first)

} // namespace amalthea
