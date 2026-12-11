// hole_render: ATTIC's HOLE on a stereo WAV with Other Desert Cities' own parameter names and normalised values, so
// one argument list drives both it and ~/tools/odc_re/odcrender (the real plug-in) for comparison.
//   hole_render IN.wav OUT.wav SECONDS ["ODC Name=value" ...]
// Values are normalised 0..1, except indexed ones (Algorithm, Quantize, # Taps) which are their raw index, as
// odcrender takes them. ODC's LFOs, envelope, sync and levels have no HOLE counterpart: ignored.
// Build: clang++ -std=c++17 -O2 -Isrc tools/hole_render.cpp build/mac/libamalthea_core.a -o build/mac/hole_render
#include "attic_engine.hpp"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>
using namespace amalthea;

static bool readWav(const char *path, std::vector<float> &l, std::vector<float> &r) {
  std::ifstream f(path, std::ios::binary);
  if (!f) return false;
  std::string d((std::istreambuf_iterator<char>(f)), {});
  size_t i = 12;
  int ch = 2, fmt = 3, bits = 32;
  while (i + 8 <= d.size()) {
    uint32_t len;
    std::memcpy(&len, d.data() + i + 4, 4);
    if (!d.compare(i, 4, "fmt ")) {
      uint16_t v; std::memcpy(&v, d.data() + i + 8, 2); fmt = v; std::memcpy(&v, d.data() + i + 10, 2); ch = v;
      std::memcpy(&v, d.data() + i + 22, 2); bits = v;
    }
    if (!d.compare(i, 4, "data")) {
      if (fmt != 3 || bits != 32) return false;
      const size_t frames = std::min<size_t>(len, d.size() - i - 8) / 4 / size_t(ch);
      const float *s = reinterpret_cast<const float *>(d.data() + i + 8);
      for (size_t k = 0; k < frames; ++k) { l.push_back(s[k * ch]); r.push_back(s[k * ch + (ch > 1 ? 1 : 0)]); }
      return true;
    }
    i += 8 + len + (len & 1);
  }
  return false;
}
static void writeWav(const char *path, const std::vector<float> &l, const std::vector<float> &r) {
  FILE *f = std::fopen(path, "wb");
  if (!f) return;
  const uint32_t n = uint32_t(l.size()), bytes = n * 8;
  auto w32 = [&](uint32_t v) { std::fwrite(&v, 4, 1, f); };
  auto w16 = [&](uint16_t v) { std::fwrite(&v, 2, 1, f); };
  std::fwrite("RIFF", 1, 4, f); w32(36 + bytes); std::fwrite("WAVEfmt ", 1, 8, f); w32(16); w16(3); w16(2); w32(48000);
  w32(48000 * 8); w16(8); w16(32); std::fwrite("data", 1, 4, f); w32(bytes);
  for (uint32_t k = 0; k < n; ++k) { std::fwrite(&l[k], 4, 1, f); std::fwrite(&r[k], 4, 1, f); }
  std::fclose(f);
}

int main(int argc, char **argv) {
  if (argc < 4) { std::fprintf(stderr, "usage: hole_render IN.wav OUT.wav SECONDS [NAME=VALUE ...]\n"); return 2; }
  std::vector<float> inL, inR;
  if (!readWav(argv[1], inL, inR)) { std::fprintf(stderr, "can't read %s (stereo float wav)\n", argv[1]); return 1; }
  AtticProcessor p = atticDefaultProcessor(AkHole);
  const auto &D = atticKind(AkHole);
  auto setN = [&](const char *id, float n, int u = 0) {
    const int i = atticParamIndex(D, id);
    p.v[size_t(atticSlot(D, i, u))] = atticFromNorm(D.params[i], n);
  };
  auto setV = [&](const char *id, float v, int u = 0) { p.v[size_t(atticSlot(D, atticParamIndex(D, id), u))] = v; };
  for (int a = 4; a < argc; ++a) {
    const char *eq = std::strchr(argv[a], '=');
    if (!eq) continue;
    std::string name(argv[a], size_t(eq - argv[a]));
    while (!name.empty() && name[0] == ' ') name.erase(0, 1);
    const float v = float(std::atof(eq + 1));
    const auto colon = name.find(": ");
    const std::string tail = colon == std::string::npos ? name : name.substr(colon + 2);
    const bool algo = name.rfind("Algo0", 0) == 0;
    if (name == "Time 1") setN("delay_", v, 0);
    else if (name == "Time 2") setN("delay_", v, 1);
    else if (name == "Regen") setN("regen", v);
    else if (name == "Mix") setN("mix", v);
    else if (name == "Loop") setN("freeze", v);
    else if (name == "Algorithm") setV("algorithm", v);
    else if (algo && tail == "Low Cut") setN("low_cut", v);
    else if (algo && tail == "High Cut") setN("high_cut", v);
    else if (algo && tail == "Saturation") setN("saturation", v);
    else if (algo && tail == "Spread") setN("spread", v);
    else if (algo && tail == "Crossfeed") setN("crossfeed", v);
    else if (algo && tail == "Smoothing") setN("smoothing", v);
    else if (algo && tail == "Reflect") setN("reflect", v);
    else if (algo && tail == "Speed 1") setN("speed_", v, 0);
    else if (algo && tail == "Speed 2") setN("speed_", v, 1);
    else if (algo && tail == "Speed") setN("speed_", v, 0);
    else if (algo && tail == "Color") setN("color", v);
    else if (algo && tail == "Random") setN("random", v);
    else if (algo && tail == "Regen Pre") setN("regen_pre", v);
    else if (algo && tail == "Quantize") setV("quantize", v);
    else if (algo && tail == "# Taps 1") setV("taps_", v + 1, 0);
    else if (algo && tail == "# Taps 2") setV("taps_", v + 1, 1);
    else if (algo && tail.rfind("Dly ", 0) == 0) {   // "Dly 1 Tap 3"
      const int line = std::atoi(tail.c_str() + 4) - 1, k = std::atoi(tail.c_str() + 10);
      setN(("tap" + std::to_string(k) + "_").c_str(), v, line);
    }
    else if (algo && tail == "Window") setN("window", v);
    else if (algo && tail == "Heads") setN("heads", v);
    else if (algo && tail == "Repitch") setN("repitch", v);
    else if (algo && tail == "Pitch") setN("grain_pitch", v);
    else if (algo && tail == "Pitch Random") setN("pitch_random", v);
    else if (algo && tail == "Size") setN("grain_size", v);
    else if (algo && tail == "Scatter") setN("scatter", v);
    else if (algo && tail == "Regrain") setN("regrain", v);
    else if (name == "Diffuser: Size") setN("diffuse_size", v);
    else if (name == "Diffuser: Diffusion") setN("diffusion", v);
    else if (name == "Diffuser: Mod Rate") setN("diffuse_rate", v);
    else if (name == "Diffuser: Mod Depth") setN("diffuse_depth", v);
    else if (name == "Diffuser: Mix") setN("diffuse_mix", v);
    else if (name == "Diffuser: Low Cut") setN("diffuse_low_cut", v);
    else if (name == "Levels: Input Balance") setN("input_balance", v);
    else if (name == "Levels: Delay 1 Pan" || name == "Levels: Delay 2 Pan") {}   // (lines sit on their channels: SPREAD 0 is ODC's hard pans)
    else if (name == "Levels: Width") setN("width", v);
    else if (name == "Levels: Regen Balance") setN("regen_balance", v);
    else if (name == "Levels: Wet Balance") setN("wet_balance", v);
    else std::fprintf(stderr, "(ignored: %s)\n", name.c_str());
  }
  AtticPatch patch;
  patch.chain.push_back(p);
  AtticEngine e;
  e.prepare(48000, 2);
  e.setPatch(patch);
  const int B = 512;
  std::vector<float> l(B), r(B);
  for (int k = 0; k < 100; ++k) {   // a silent warm-up (the ramps settle)
    std::fill(l.begin(), l.end(), 0.f); std::fill(r.begin(), r.end(), 0.f);
    float *io[2] = {l.data(), r.data()};
    e.process(io, B);
  }
  const size_t total = size_t(std::atof(argv[3]) * 48000);
  std::vector<float> oL(total), oR(total);
  for (size_t at = 0; at < total; at += B) {
    const int n = int(std::min<size_t>(B, total - at));
    for (int i = 0; i < n; ++i) { l[size_t(i)] = at + i < inL.size() ? inL[at + i] : 0; r[size_t(i)] = at + i < inR.size() ? inR[at + i] : 0; }
    float *io[2] = {l.data(), r.data()};
    e.process(io, n);
    std::copy(l.begin(), l.begin() + n, oL.begin() + long(at));
    std::copy(r.begin(), r.begin() + n, oR.begin() + long(at));
  }
  writeWav(argv[2], oL, oR);
  return 0;
}
