// MEKANOS's oscillator (mekanos_osc.hpp).
//
// The macro oscillator's tables are made for 96 kHz; here it runs at 88.2 kHz, so every pitch is given 1.47 semitones
// higher to sound where it should. Its random numbers come from stmlib's generator, which is one per thread: rows
// rendered on different threads never share it.
#include "mekanos_osc.hpp"
#include "braids/macro_oscillator.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <new>
namespace amalthea {
namespace {
constexpr int Block = MekanosTick * 2;                    // 24: the module's
constexpr float RateUp = 1.4670f;                         // 12 log2(96000 / 88200)
static_assert(int(braids::MACRO_OSC_SHAPE_QUESTION_MARK) == MekanosModels, "every model but the module's joke");
// The half-band filter's odd taps (23 taps, Blackman): flat to 15 kHz, 11 dB down at 24 kHz, 45 at 30 kHz (what is
// left folds back above 18 kHz).
constexpr int Half = 6;
struct HalfBand {
  float tap[Half]{};
  HalfBand() {
    float sum = 0;
    for (int i = 0; i < Half; ++i) {
      const int n = 2 * i + 1;                            // 1, 3 .. 11 from the middle
      const float x = float(M_PI) * n / 2, w = .42f + .5f * std::cos(float(M_PI) * n / 12) + .08f * std::cos(2 * float(M_PI) * n / 12);
      tap[i] = .5f * std::sin(x) / x * w; sum += tap[i];
    }
    for (float &t : tap) t *= .25f / sum;                 // (the odd taps of both sides add up to a half)
  }
};
const HalfBand filter;
}
struct MekanosOsc::Impl {
  // (Init() leaves some of the oscillator's fields as they were: its memory starts as zeros)
  alignas(16) unsigned char room[sizeof(braids::MacroOscillator)];
  braids::MacroOscillator *osc = nullptr;
  int model = 0;float pitch = 60;
  float line[Half * 4]{};                                 // the last 24 samples of the block before
  float phase = 0;                                        // the cycle this oscillator would be in, for the other's SYNC
  Impl() { fresh(); }
  void fresh() {
    std::memset(room, 0, sizeof room);
    osc = new (room) braids::MacroOscillator;
    osc->Init();
    osc->set_shape(braids::MACRO_OSC_SHAPE_CSAW);
    std::fill(line, line + Half * 4, 0.f); phase = 0;
  }
};
MekanosOsc::MekanosOsc() : impl(std::make_unique<Impl>()) {}
MekanosOsc::~MekanosOsc() = default;
void MekanosOsc::reset() { impl->fresh(); }
void MekanosOsc::strike() { impl->osc->Strike(); impl->phase = 0; }
void MekanosOsc::set(int model, float pitch, float timbre, float color) {
  auto &m = *impl;
  m.model = std::clamp(model, 0, MekanosModels - 1);
  m.pitch = std::clamp(std::isfinite(pitch) ? pitch : 60.f, 0.f, 124.f);
  auto p15 = [](float v) { return int16_t(std::clamp(int(std::isfinite(v) ? v * 32767.f : 0.f), 0, 32767)); };
  m.osc->set_shape(braids::MacroOscillatorShape(m.model));
  m.osc->set_pitch(int16_t((m.pitch + RateUp) * 128.f));
  m.osc->set_parameters(p15(timbre), p15(color));
}
void MekanosOsc::render(float *out, const float *sync, float *cycles) {
  auto &m = *impl;
  uint8_t in[Block] = {};int16_t buf[Block];
  if (sync)
    for (int i = 0; i < MekanosTick; ++i)
      if (sync[i] > 0) {                                  // (the module's way: 1 + the fraction of the sample, in 1/128)
        const float at = std::min(sync[i], .999f) * 2;const int half = at >= 1;
        in[i * 2 + half] = uint8_t(1 + int((at - half) * 127));
      }
  m.osc->Render(in, buf, Block);
  if (cycles) {
    const float inc = 440.f * std::exp2((m.pitch - 69.f) / 12.f) / 44100.f;
    for (int i = 0; i < MekanosTick; ++i) {
      m.phase += inc;cycles[i] = 0;
      if (m.phase >= 1) { m.phase -= std::floor(m.phase); cycles[i] = std::clamp(1 - m.phase / inc, .001f, .999f); }
    }
  }
  float x[Half * 4 + Block];
  std::copy(m.line, m.line + Half * 4, x);
  for (int i = 0; i < Block; ++i) x[Half * 4 + i] = buf[i] * (1.f / 32768.f);
  for (int i = 0; i < MekanosTick; ++i) {
    const float *c = x + Half * 2 + i * 2;                // the middle tap
    float y = c[0] * .5f;
    for (int k = 0; k < Half; ++k) y += filter.tap[k] * (c[2 * k + 1] + c[-(2 * k + 1)]);
    out[i] = y;
  }
  std::copy(x + Block, x + Block + Half * 4, m.line);
}
bool mekanosStruck(int model) {
  using namespace braids;
  switch (model) {
  case MACRO_OSC_SHAPE_PLUCKED: case MACRO_OSC_SHAPE_STRUCK_BELL: case MACRO_OSC_SHAPE_STRUCK_DRUM:
  case MACRO_OSC_SHAPE_KICK: case MACRO_OSC_SHAPE_SNARE: return true;
  default: return false;
  }
}
} // namespace amalthea
