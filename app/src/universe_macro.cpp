// SPDX-License-Identifier: GPL-3.0-or-later
// UNIVERSE's MACRO: Plaits as the repository has it (third_party/vascular), at its own 48 kHz in its own blocks.
#include "universe_mod.hpp"
#include "mi_resampler.hpp"
#include "plaits/dsp/voice.h"
#include "vascular_stmlib/utils/random.h"
namespace amalthea {
namespace uni {
namespace {
struct Macro final : Mod {
  alignas(16) char shared[16384]; plaits::Voice voice; MiResampler<int(plaits::kBlockSize)> rs; uint32_t rnd = 1; bool hit = false; float dl = 0, dr = 0;
  Macro() { resonates = true; std::memset(shared, 0, sizeof shared); std::memset(static_cast<void *>(&voice), 0, sizeof voice); new (&voice) plaits::Voice(); vascular_stmlib::BufferAllocator a(shared, sizeof shared); voice.Init(&a); rs.reset(); }
  void run() override {
    using R = vascular_stmlib::Random; const uint32_t was = R::state(); R::Seed(rnd); if (edge[1]) hit = true; const bool patched = has(1), lev = has(2); const float level = clampf(cv(2), 0, 1);
    plaits::Patch p{}; plaits::Modulations m{}; p.note = 60 + 12 * octs(0, 0); p.engine = std::clamp(int(V(1)), 0, 23); p.harmonics = V(2); p.timbre = V(3); p.morph = V(4); p.decay = V(5); p.lpg_colour = V(6); m.trigger_patched = patched; m.level_patched = lev; m.level = level;
    float *l = ao(0), *r2 = ao(1);
    rs.process(l, r2, N, [&](float *a, float *b) { m.trigger = hit ? 1.f : 0.f; hit = false; plaits::Voice::Frame f[plaits::kBlockSize]; voice.Render(p, m, f, plaits::kBlockSize); for (size_t i = 0; i < plaits::kBlockSize; ++i) { a[i] = float(f[i].out) / 32768; b[i] = float(f[i].aux) / 32768; } });
    const float g0 = patched || lev ? 1.f : h->run, g1 = patched || lev ? 1.f : h->runTo; for (int i = 0; i < N; ++i) { const float g = g0 + (g1 - g0) * float(i) / N; dl += (l[i] - dl) * .0005f; dr += (r2[i] - dr) * .0005f; l[i] = (l[i] - dl) * g; r2[i] = (r2[i] - dr) * g; }
    rnd = R::state(); R::Seed(was);
  }
};
} // namespace
std::unique_ptr<Mod> makeMacro() { return std::make_unique<Macro>(); }
} // namespace uni
} // namespace amalthea
