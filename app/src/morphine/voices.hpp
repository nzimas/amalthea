#pragma once
// Every structure by its number in a patch.
#include "bass.hpp"
#include "bd.hpp"
#include "clap.hpp"
#include "hatcym.hpp"
#include "hats.hpp"
#include "metal.hpp"
#include "ride.hpp"
#include "rim.hpp"
#include "snares.hpp"
#include "track.hpp"
#include <new>
namespace amalthea::mor {
template <class V> Voice *put(void *at) { static_assert(sizeof(V) <= VoiceBytes && alignof(V) <= 16, "a voice fits its place"); return new (at) V; }
inline Voice *make(u32 code, void *at) {
  switch (code) {
  case 0x0000: return put<BdStandard>(at);
  case 0x0001: return put<fm::BdFm<0>>(at);
  case 0x0002: return put<fm::BdFm<1>>(at);
  case 0x0100: return put<snare::SdStandard>(at);
  case 0x0101: return put<fm::SdFm>(at);
  case 0x0102: return put<snare::SdTone>(at);
  case 0x0200: return put<ring::ClosedHat>(at);
  case 0x0201: return put<metal::HatClosed>(at);
  case 0x0202: return put<cluster::HatClosed>(at);
  case 0x0300: return put<ring::OpenHat>(at);
  case 0x0301: return put<metal::HatOpen>(at);
  case 0x0400: return put<ring::Cymbal>(at);
  case 0x0401: return put<cluster::Cymbal>(at);
  case 0x0402: return put<cluster::Ride>(at);
  case 0x0500: return put<ring::RimShot>(at);
  case 0x0600: return put<metal::Clap>(at);
  case 0x0700: return put<fm::Synth>(at);
  case 0x0701: return put<fm::Bass>(at);
  case 0x0800: return put<snare::TomStandard>(at);
  case 0x0900: return put<fm::BdFm<2>>(at);
  case 0x0901: return put<metal::Cowbell>(at);
  case 0x0a00: return put<snare::Accent>(at);
  }
  return nullptr;
}
} // namespace amalthea::mor
