// HARVESTER's AAC decoder (docs/HARVESTER.md): the stations that send AAC in ADTS frames, through
// FAAD2 (third_party/faad2). In a file of its own: neaacdec.h defines macros with very short names.
#include "harvest_decode.hpp"
#include <memory>
#include <neaacdec.h>
namespace amalthea::harvest {
namespace {
// The length of the ADTS frame at `at` (its header included), 0 when none starts there.
size_t adtsLength(const unsigned char *p, size_t n, size_t at) {
  if (at + 7 > n || p[at] != 0xFF || (p[at + 1] & 0xF6) != 0xF0 || ((p[at + 2] >> 2) & 15) > 12) return 0;
  const size_t length = size_t(p[at + 3] & 3) << 11 | size_t(p[at + 4]) << 3 | size_t(p[at + 5]) >> 5;
  return length > 7 ? length : 0;
}
} // namespace

bool decodeAac(const std::string &bytes, double from, double seconds, Pcm &out, std::string &error) {
  out = Pcm{};
  std::unique_ptr<void, void (*)(void *)> decoder(NeAACDecOpen(), [](void *d) { if (d) NeAACDecClose(d); });
  if (!decoder) { error = "NO DECODER"; return false; }
  NeAACDecConfigurationPtr config = NeAACDecGetCurrentConfiguration(decoder.get());
  config->outputFormat = FAAD_FMT_16BIT;
  config->downMatrix = 1;   // 5.1 to stereo
  NeAACDecSetConfiguration(decoder.get(), config);
  const auto *p = reinterpret_cast<const unsigned char *>(bytes.data());
  const size_t n = bytes.size();
  size_t at = 0;
  double t = 0;
  bool open = false, inStep = false;
  while (at < n && t < from + seconds) {
    const size_t length = adtsLength(p, n, at);
    if (!length) { ++at; inStep = false; continue; }
    if (at + length > n) { if (inStep) break; ++at; continue; }   // the download stopped inside this frame
    // The stream is entered anywhere: a header is believed once another follows it.
    if (!inStep && !adtsLength(p, n, at + length)) { ++at; continue; }
    inStep = true;
    auto *frame = const_cast<unsigned char *>(p + at);   // (FAAD2 only reads it)
    at += length;
    if (!open) {
      unsigned long rate = 0; unsigned char channels = 0;
      if (NeAACDecInit(decoder.get(), frame, (unsigned long)length, &rate, &channels) < 0) continue;
      open = true;
    }
    NeAACDecFrameInfo info{};
    const auto *pcm = static_cast<const int16_t *>(NeAACDecDecode(decoder.get(), &info, frame, (unsigned long)length));
    if (info.error || !pcm || !info.samples || !info.channels || !info.samplerate) continue;
    if (!out.rate) { out.rate = int(info.samplerate); out.channels = 2; }
    if (int(info.samplerate) != out.rate) continue;
    const size_t frames = size_t(info.samples) / info.channels;
    const double dur = double(frames) / out.rate;
    if (t + dur > from)
      for (size_t i = 0; i < frames; ++i) {
        const int16_t l = pcm[i * info.channels], r = info.channels > 1 ? pcm[i * info.channels + 1] : l;
        out.data.push_back(l); out.data.push_back(r);
      }
    t += dur;
  }
  if (!out.rate || out.frames() < size_t(out.rate / 20)) { error = "NOT AUDIO"; return false; }
  return true;
}
} // namespace amalthea::harvest
