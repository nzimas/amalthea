#pragma once
// HARVESTER's decoders (docs/HARVESTER.md): YouTube's Opus-in-WebM (libopus, linked statically) and
// MP3 (minimp3) and AAC (FAAD2) to 16-bit PCM. All read a buffer that may stop anywhere: a download is cut short
// on purpose, so a truncated tail is normal, not an error.
#include "harvest_dsp.hpp"
#include <string>
namespace amalthea::harvest {
// Seconds of audio a WebM buffer holds (from its block timestamps, nothing decoded).
double webmSeconds(const std::string &bytes);
// Decode [from, from + seconds) of a WebM Opus stream to 48 kHz stereo.
bool decodeWebmOpus(const std::string &bytes, double from, double seconds, Pcm &out, std::string &error, size_t least = 48000);   // (fewer frames than `least`: refused)
// Decode up to `seconds` of MP3, skipping the first `from` seconds, at the stream's own rate.
// `midStream`: the bytes start inside a stream, so the first frames (missing their bit reservoir)
// are dropped; a whole file keeps them (its attack is there).
bool decodeMp3(const std::string &bytes, double from, double seconds, Pcm &out, std::string &error, bool midStream = true);
// The same for AAC in ADTS frames (what stations send; HE-AAC too), entered anywhere.
bool decodeAac(const std::string &bytes, double from, double seconds, Pcm &out, std::string &error);
} // namespace amalthea::harvest
