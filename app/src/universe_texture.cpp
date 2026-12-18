// SPDX-License-Identifier: GPL-3.0-or-later
// UNIVERSE's RESONATOR and TEXTURE: Rings and Clouds as the repository has them (third_party), each at its own rate.
#include "universe_mod.hpp"
#include "mi_resampler.hpp"
#include "clouds/dsp/granular_processor.h"
#include "rings/dsp/part.h"
#include "rings/dsp/strummer.h"
#include "stmlib/utils/random.h"
namespace amalthea {
namespace uni {
namespace {
using R = stmlib::Random;
struct Resonator final : Mod {
  static constexpr int B = int(rings::kMaxBlockSize);
  uint16_t reverb[32768]; rings::Part part; rings::Strummer strummer; MiResampler<B> rs; rings::Patch p; rings::PerformanceState ps; float fifo[256]{}; int w = 0, n = 0; double pos = 0; float last = 0, lvl = 0; uint32_t rnd = 1; bool hit = false; int model = -1;
  Resonator() { resonates = true; std::memset(reverb, 0, sizeof reverb); std::memset(static_cast<void *>(&part), 0, sizeof part); std::memset(static_cast<void *>(&strummer), 0, sizeof strummer); std::memset(&ps, 0, sizeof ps); part.Init(reverb); strummer.Init(.01f, rings::kSampleRate / rings::kMaxBlockSize); part.set_polyphony(2); rs.reset(); }
  void run() override {
    const uint32_t was = R::state(); R::Seed(rnd); float b[N]; const float *x = au(0, b); const bool fed = x != nullptr; if (edge[2] || (!has(2) && !fed && h->started)) hit = true;
    // what goes in, brought to Rings' 48 kHz a sample at a time
    if (fed) for (int i = 0; i < N; ++i) { while (pos < 1) { if (n < 256) { fifo[(w + n) & 255] = last + (x[i] - last) * float(pos); ++n; } pos += 44100. / 48000.; } pos -= 1; last = x[i]; }
    const int md = int(V(1)); if (md != model) { model = md; part.set_model(static_cast<rings::ResonatorModel>(std::clamp(md, 0, 5))); }
    const float note = 60 + 12 * octs(0, 1); p.structure = clampf(V(2), 0, .9995f); p.brightness = V(3); p.damping = V(4); p.position = V(5); float *l = ao(0), *r2 = ao(1);
    rs.process(l, r2, N, [&](float *ol, float *orr) {
      float in[B]; for (int i = 0; i < B; ++i) { float v = 0; if (n > 0) { v = fifo[w]; w = (w + 1) & 255; --n; } in[i] = clampf(v * .5f, -1, 1); }
      ps.fm = 0; ps.tonic = 12 + 24; ps.note = note - ps.tonic; ps.chord = std::clamp(int(p.structure * 10.5f), 0, 10); ps.internal_note = false; ps.internal_strum = false; ps.internal_exciter = !fed; ps.strum = hit; hit = false; strummer.Process(in, B, &ps); part.Process(ps, p, in, ol, orr, B);
    });
    for (int i = 0; i < N; ++i) { l[i] = clampf(l[i] * 1.3f, -2, 2); r2[i] = clampf(r2[i] * 1.3f, -2, 2); } rnd = R::state(); R::Seed(was);
  }
};
struct Texture final : Mod {
  clouds::GranularProcessor g; alignas(16) uint8_t large[118784], small[65408]; clouds::ShortFrame in[N], o[N]; uint32_t rnd = 1; int mode = -1;
  Texture() { std::memset(static_cast<void *>(&g), 0, sizeof g); std::memset(large, 0, sizeof large); std::memset(small, 0, sizeof small); g.Init(large, sizeof large, small, sizeof small); g.set_playback_mode(clouds::PLAYBACK_MODE_GRANULAR); g.set_quality(0); g.Prepare(); g.set_grain_limit(20); }
  void run() override {
    const uint32_t was = R::state(); R::Seed(rnd); float b1[N], b2[N]; const float *x = au(0, b1), *y = au(1, b2); if (!y) y = x;
    for (int i = 0; i < N; ++i) { in[i].l = int16_t(clampf((x ? x[i] : 0) * 24000, -32000, 32000)); in[i].r = int16_t(clampf((y ? y[i] : 0) * 24000, -32000, 32000)); }
    auto &p = *g.mutable_parameters(); const int m = int(V(0)); if (m != mode) { mode = m; g.set_playback_mode(static_cast<clouds::PlaybackMode>(std::clamp(m, 0, 2))); } p.position = V(1); p.size = V(2); p.density = V(3); p.texture = V(4); p.pitch = V(5); p.feedback = V(6); p.reverb = .25f; p.stereo_spread = .6f; p.dry_wet = 1; p.freeze = high[2]; p.trigger = edge[3]; p.gate = high[3];
    g.Prepare(); g.Process(in, o, N); float *L = ao(0), *R2 = ao(1); const float mx = V(7); for (int i = 0; i < N; ++i) { L[i] = (x ? x[i] : 0) * (1 - mx) + float(o[i].l) / 22000 * mx; R2[i] = (y ? y[i] : 0) * (1 - mx) + float(o[i].r) / 22000 * mx; } rnd = R::state(); R::Seed(was);
  }
};
} // namespace
std::unique_ptr<Mod> makeResonator() { return std::make_unique<Resonator>(); }
std::unique_ptr<Mod> makeTexture() { return std::make_unique<Texture>(); }
} // namespace uni
} // namespace amalthea
