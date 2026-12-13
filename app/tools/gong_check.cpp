// SPDX-License-Identifier: GPL-3.0-or-later
// GONG against Gong Amp: a unit (attic_gong_core.cpp) renders the research kit's settled impulse fixtures and is
// measured against the plug-in's own renders (reference/renders/steady-*.f32: 98304 stereo frames, an impulse of 0.125
// on the left at frame 32768, Dry 0, Wet 0.5, Soft Clip off, Modulation, Howl, Chains and Trip off, one microphone).
// Not a ctest: the responses and renders stay in the kit, outside this repository.
//   cmake --build build --target gong_check && build/gong_check [path to gongamp-dsp-research]
#include "attic_gong.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

using namespace amalthea::attic;

namespace {
struct Fixture { const char *name; int pitch; bool pillow, high; int mic; float drive; };
const Fixture fixtures[] = {
  {"steady-d0-mono", 1, false, false, 0, 0}, {"steady-d0-stereo", 1, false, false, 1, 0}, {"steady-d0-resonate", 1, false, false, 2, 0},
  {"steady-d1-mono", 1, false, true, 0, 0}, {"steady-d1-stereo", 1, false, true, 1, 0}, {"steady-d1-resonate", 1, false, true, 2, 0},
  {"steady-low-pillow", 0, true, false, 0, 0}, {"steady-high-drive", 2, false, false, 0, 0.85f},
};
constexpr int Frames = 98304, At = 32768;

bool readF32(const std::string &path, std::vector<float> &out) {
  FILE *f = std::fopen(path.c_str(), "rb");
  if (!f) return false;
  std::fseek(f, 0, SEEK_END);
  const long bytes = std::ftell(f);
  std::fseek(f, 0, SEEK_SET);
  out.resize(size_t(bytes / 4));
  const bool ok = std::fread(out.data(), 4, out.size(), f) == out.size();
  std::fclose(f);
  return ok;
}
} // namespace

int main(int argc, char **argv) {
  const char *home = std::getenv("HOME");
  const std::string kit = argc > 1 ? argv[1] : std::string(home ? home : ".") + "/development/gongamp-dsp-research";
  const std::string kernels = kit + "/reference/prepared-kernels", renders = kit + "/reference/renders";
  int failed = 0;
  for (const auto &fx : fixtures) {
    std::vector<float> want;
    if (!readF32(renders + "/" + fx.name + ".f32", want) || want.size() != size_t(2 * Frames)) { std::printf("%-20s no render\n", fx.name); ++failed; continue; }
    GongAsset asset;
    asset.key.pitch = fx.pitch; asset.key.pillow = fx.pillow; asset.key.high = fx.high; asset.key.mic = fx.mic;
    asset.key.frames = gongFileFrames(fx.pitch, fx.pillow, fx.high, fx.mic);
    if (!gongLoad(asset, kernels)) { std::printf("%-20s no response (%s)\n", fx.name, gongFileName(asset.key).c_str()); ++failed; continue; }
    GongPatch p;
    p.pitch = GongPitch(fx.pitch); p.pillow = fx.pillow; p.dynamicHigh = fx.high;
    p.drive = fx.drive; p.wet = 0.5f; p.dry = 0; p.softClip = false;
    for (int m = 0; m < GongMics; ++m) { p.mic[m] = 1; p.micEnabled[m] = m == fx.mic; }
    int frames[GongMics] = {};
    frames[fx.mic] = asset.key.frames;
    GongUnit unit;
    unit.prepare(2, 1, p, frames);
    unit.attach(fx.mic, asset.response.get());
    std::vector<float> l(Frames, 0.f), r(Frames, 0.f), ol(Frames), orr(Frames);
    l[At] = 0.125f;
    for (int at = 0; at < Frames; at += 64) {
      const float *in[2] = {l.data() + at, r.data() + at};
      float *out[2] = {ol.data() + at, orr.data() + at};
      unit.render(in, out, 64, 120);   // (the wet alone: Dry 0, no soft clip, as the fixture)
    }
    double err = 0, ref = 0, peak = 0;
    for (int i = 0; i < Frames; ++i) {
      const double a = want[size_t(2 * i)], b = want[size_t(2 * i + 1)];
      err += (ol[size_t(i)] - a) * (ol[size_t(i)] - a) + (orr[size_t(i)] - b) * (orr[size_t(i)] - b);
      ref += a * a + b * b;
      peak = std::max(peak, std::max(std::fabs(a), std::fabs(b)));
    }
    const double rel = std::sqrt(err / std::max(ref, 1e-30));
    const bool ok = rel < 1e-3;
    failed += !ok;
    std::printf("%-20s relative rms %.3g  (peak %.3g)  %s\n", fx.name, rel, peak, ok ? "ok" : "FAIL");
  }
  std::printf(failed ? "%d failed\n" : "all match\n", failed);
  return failed ? 1 : 0;
}
