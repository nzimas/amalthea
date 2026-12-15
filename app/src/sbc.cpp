// The SBC encoder (sbc.hpp): A2DP 1.3 appendix B, the analysis filter, scale factors, joint stereo, the bit allocation,
// the quantiser and the frame's bits.
#include "sbc.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
namespace amalthea {
namespace {
constexpr int M = 8, B = 16;
// The prototype filter for eight subbands (appendix B, table 12.?: Proto_8_80)
constexpr float Proto[80] = {
   0.00000000E+00f,  1.56575398E-04f,  3.43256425E-04f,  5.54620202E-04f,  8.23919506E-04f,  1.13992507E-03f,  1.47640169E-03f,  1.78371725E-03f,
   2.01182542E-03f,  2.10371989E-03f,  1.99454554E-03f,  1.61656283E-03f,  9.02154502E-04f, -1.78805361E-04f, -1.64973098E-03f, -3.49717454E-03f,
   5.65949473E-03f,  8.02941163E-03f,  1.04584443E-02f,  1.27472335E-02f,  1.46525263E-02f,  1.59045603E-02f,  1.62208471E-02f,  1.53184106E-02f,
   1.29371806E-02f,  8.85757540E-03f,  2.92408442E-03f, -4.91578024E-03f, -1.46404076E-02f, -2.61098752E-02f, -3.90751381E-02f, -5.31873032E-02f,
   6.79989431E-02f,  8.29847578E-02f,  9.75753918E-02f,  1.11196689E-01f,  1.23264548E-01f,  1.33264415E-01f,  1.40753505E-01f,  1.45389847E-01f,
   1.46955068E-01f,  1.45389847E-01f,  1.40753505E-01f,  1.33264415E-01f,  1.23264548E-01f,  1.11196689E-01f,  9.75753918E-02f,  8.29847578E-02f,
  -6.79989431E-02f, -5.31873032E-02f, -3.90751381E-02f, -2.61098752E-02f, -1.46404076E-02f, -4.91578024E-03f,  2.92408442E-03f,  8.85757540E-03f,
   1.29371806E-02f,  1.53184106E-02f,  1.62208471E-02f,  1.59045603E-02f,  1.46525263E-02f,  1.27472335E-02f,  1.04584443E-02f,  8.02941163E-03f,
  -5.65949473E-03f, -3.49717454E-03f, -1.64973098E-03f, -1.78805361E-04f,  9.02154502E-04f,  1.61656283E-03f,  1.99454554E-03f,  2.10371989E-03f,
   2.01182542E-03f,  1.78371725E-03f,  1.47640169E-03f,  1.13992507E-03f,  8.23919506E-04f,  5.54620202E-04f,  3.43256425E-04f,  1.56575398E-04f};
struct Matrix { float m[M][16]; Matrix() { for (int k = 0; k < M; ++k) for (int i = 0; i < 16; ++i) m[k][i] = float(std::cos((k + .5) * (i - 4) * M_PI / 8)); } };
const Matrix Cos;
// LOUDNESS: each subband's offset, by sampling rate (16, 32, 44.1, 48 kHz)
constexpr int Offset8[4][M] = {{-2, 0, 0, 0, 0, 0, 0, 1}, {-3, 0, 0, 0, 0, 0, 1, 2}, {-4, 0, 0, 0, 0, 0, 1, 2}, {-4, 0, 0, 0, 0, 0, 1, 2}};
int rateIndex(int rate) { return rate == 16000 ? 0 : rate == 32000 ? 1 : rate == 48000 ? 3 : 2; }

struct Bits {
  uint8_t *p;int at = 0;
  void put(uint32_t v, int n) { for (int i = n - 1; i >= 0; --i) { if (v >> i & 1) p[at >> 3] |= uint8_t(0x80 >> (at & 7)); ++at; } }
};
int scaleOf(float peak) { int sf = 0; while (sf < 15 && peak >= float(2 << sf)) ++sf; return sf; }   // the least sf with |x| < 2^(sf+1)
} // namespace

uint8_t sbcCrc(const uint8_t *bits, int count) {
  uint8_t crc = 0x0f;
  for (int i = 0; i < count; ++i) {
    const bool bit = bits[i >> 3] >> (7 - (i & 7)) & 1;
    const bool top = crc & 0x80;
    crc = uint8_t(crc << 1);
    if (top != bit) crc ^= 0x1d;
  }
  return crc;
}

SbcEncoder::SbcEncoder(const SbcSettings &settings) : s(settings) { s.bitpool = std::clamp(s.bitpool, 2, 250); }
void SbcEncoder::setBitpool(int bitpool) { s.bitpool = std::clamp(bitpool, 2, 250); }
void SbcEncoder::reset() { for (auto &c : x) c.fill(0); }
int SbcEncoder::frameBytes() const { return 4 + (4 * M * 2) / 8 + (((s.joint ? M : 0) + B * s.bitpool) + 7) / 8; }

int SbcEncoder::encode(const float *in, uint8_t *out) {
  float sb[B][2][M];
  // ---- the analysis filter: eight new samples a block, windowed, folded, matrixed
  for (int b = 0; b < B; ++b)
    for (int c = 0; c < 2; ++c) {
      auto &X = x[size_t(c)];
      std::memmove(X.data() + 8, X.data(), sizeof(float) * 72);
      for (int i = 7; i >= 0; --i) X[size_t(i)] = std::clamp(in[(b * 8 + (7 - i)) * 2 + c], -1.f, 1.f) * 32767.f;
      float Y[16];
      for (int i = 0; i < 16; ++i) { float y = 0; for (int j = 0; j < 5; ++j) y += Proto[i + j * 16] * X[size_t(i + j * 16)]; Y[i] = y; }
      for (int k = 0; k < M; ++k) { float v = 0; for (int i = 0; i < 16; ++i) v += Cos.m[k][i] * Y[i]; sb[b][c][k] = v; }
    }
  // ---- scale factors; joint stereo where mid and side are cheaper (never the top subband)
  int sf[2][M];int join = 0;
  for (int k = 0; k < M; ++k) {
    float pl = 0, pr = 0, pm = 0, ps = 0;
    for (int b = 0; b < B; ++b) {
      const float l = sb[b][0][k], r = sb[b][1][k];
      pl = std::max(pl, std::fabs(l)); pr = std::max(pr, std::fabs(r)); pm = std::max(pm, std::fabs((l + r) * .5f)); ps = std::max(ps, std::fabs((l - r) * .5f));
    }
    sf[0][k] = scaleOf(pl); sf[1][k] = scaleOf(pr);
    if (s.joint && k < M - 1) {
      const int m = scaleOf(pm), d = scaleOf(ps);
      if (m + d < sf[0][k] + sf[1][k]) {
        join |= 1 << (M - 1 - k);
        sf[0][k] = m; sf[1][k] = d;
        for (int b = 0; b < B; ++b) { const float l = sb[b][0][k], r = sb[b][1][k]; sb[b][0][k] = (l + r) * .5f; sb[b][1][k] = (l - r) * .5f; }
      }
    }
  }
  // ---- the bit allocation (stereo and joint stereo: both channels share the bitpool)
  int need[2][M], bits[2][M], maxNeed = 0;
  const int ri = rateIndex(s.rate);
  for (int c = 0; c < 2; ++c)
    for (int k = 0; k < M; ++k) {
      int n;
      if (!s.loudness) n = sf[c][k];
      else if (sf[c][k] == 0) n = -5;
      else { const int loud = sf[c][k] - Offset8[ri][k]; n = loud > 0 ? loud / 2 : loud; }
      need[c][k] = n; maxNeed = std::max(maxNeed, n);
    }
  int bitcount = 0, slicecount = 0, bitslice = maxNeed + 1;
  do {
    --bitslice; bitcount += slicecount; slicecount = 0;
    for (int c = 0; c < 2; ++c) for (int k = 0; k < M; ++k) {
      if (need[c][k] > bitslice + 1 && need[c][k] < bitslice + 16) ++slicecount;
      else if (need[c][k] == bitslice + 1) slicecount += 2;
    }
  } while (bitcount + slicecount < s.bitpool);
  if (bitcount + slicecount == s.bitpool) { bitcount += slicecount; --bitslice; }
  for (int c = 0; c < 2; ++c) for (int k = 0; k < M; ++k) bits[c][k] = need[c][k] < bitslice + 2 ? 0 : std::min(need[c][k] - bitslice, 16);
  { int c = 0, k = 0;
    while (bitcount < s.bitpool && k < M) {
      if (bits[c][k] >= 2 && bits[c][k] < 16) { ++bits[c][k]; ++bitcount; }
      else if (need[c][k] == bitslice + 1 && s.bitpool > bitcount + 1) { bits[c][k] = 2; bitcount += 2; }
      if (c == 1) { c = 0; ++k; } else c = 1;
    } }
  { int c = 0, k = 0;
    while (bitcount < s.bitpool && k < M) {
      if (bits[c][k] < 16) { ++bits[c][k]; ++bitcount; }
      if (c == 1) { c = 0; ++k; } else c = 1;
    } }
  // ---- the frame: the header, the join bits and scale factors (with their CRC), the samples
  const int bytes = frameBytes();
  std::memset(out, 0, size_t(bytes));
  out[0] = 0x9c;
  out[1] = uint8_t(ri << 6 | 3 << 4 | (s.joint ? 3 : 2) << 2 | (s.loudness ? 0 : 1) << 1 | 1);
  out[2] = uint8_t(s.bitpool);
  Bits w{out, 32};
  if (s.joint) w.put(uint32_t(join), M);
  for (int c = 0; c < 2; ++c) for (int k = 0; k < M; ++k) w.put(uint32_t(sf[c][k]), 4);
  { // the CRC: the header's second and third bytes, then the join bits and scale factors
    uint8_t crcBits[2 + 9]{};const int covered = 16 + (s.joint ? M : 0) + 2 * M * 4;
    crcBits[0] = out[1]; crcBits[1] = out[2];
    for (int i = 0; i < covered - 16; ++i) if (out[(32 + i) >> 3] >> (7 - ((32 + i) & 7)) & 1) crcBits[(16 + i) >> 3] |= uint8_t(0x80 >> ((16 + i) & 7));
    out[3] = sbcCrc(crcBits, covered);
  }
  for (int b = 0; b < B; ++b)
    for (int c = 0; c < 2; ++c)
      for (int k = 0; k < M; ++k) {
        const int n = bits[c][k];
        if (!n) continue;
        const float levels = float((1 << n) - 1), scale = float(2 << sf[c][k]);
        int q = int(std::floor((sb[b][c][k] / scale + 1.f) * levels * .5f));
        q = std::clamp(q, 0, (1 << n) - 2 >= 0 ? (1 << n) - 2 : 0);
        w.put(uint32_t(q), n);
      }
  return bytes;
}

} // namespace amalthea
