// attic_render: ATTIC's engine on an Atelier patch, for comparison with tools/attic_ref/au_render (same arguments,
// same input signals). usage: attic_render patch.grmtools out.wav seconds channels [silence|impulse|noise|sine:HZ|wav:PATH] [sr]
#include "attic_engine.hpp"
#include "attic_recipes.hpp"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <random>
#include <sstream>
#include <vector>
using namespace amalthea;

static std::vector<float> wavIn; static int wavCh = 1;
// A WAV file (16/24-bit PCM or 32-bit float) as interleaved floats.
static bool loadWav(const std::string &path, std::vector<float> &out, int &ch, double &rate) {
  std::ifstream f(path, std::ios::binary); if (!f) return false;
  std::string d((std::istreambuf_iterator<char>(f)), {}); size_t i = 12; int fmt = 1, bits = 16; ch = 1; rate = 48000;
  while (i + 8 <= d.size()) {
    uint32_t len; std::memcpy(&len, d.data() + i + 4, 4);
    if (!d.compare(i, 4, "fmt ")) { uint16_t v; uint32_t r; std::memcpy(&v, d.data() + i + 8, 2); fmt = v; std::memcpy(&v, d.data() + i + 10, 2); ch = v; std::memcpy(&r, d.data() + i + 12, 4); rate = r; std::memcpy(&v, d.data() + i + 22, 2); bits = v; if (fmt == 0xfffe) { std::memcpy(&v, d.data() + i + 32, 2); fmt = v; } }
    if (!d.compare(i, 4, "data")) {
      const unsigned char *s = (const unsigned char *)d.data() + i + 8;
      len = uint32_t(std::min<size_t>(len, d.size() - i - 8));
      if (fmt == 3 && bits == 32) { out.resize(len / 4); std::memcpy(out.data(), s, out.size() * 4); }
      else if (bits == 16) { out.resize(len / 2); for (size_t k = 0; k < out.size(); k++) { int16_t v; std::memcpy(&v, s + 2 * k, 2); out[k] = v / 32768.f; } }
      else if (bits == 24) { out.resize(len / 3); for (size_t k = 0; k < out.size(); k++) { int32_t v = (s[3*k] << 8) | (s[3*k+1] << 16) | (s[3*k+2] << 24); out[k] = float(v) / 2147483648.f; } }
      else return false;
      return true;
    }
    i += 8 + len + (len & 1);
  }
  return false;
}
static bool readWav(const char *path) { double r; return loadWav(path, wavIn, wavCh, r); }

int main(int argc, char **argv) {
  if (argc < 5) { std::fprintf(stderr, "usage: attic_render patch out.wav seconds channels [input] [sr]\n"); return 1; }
  AtticPatch patch; std::string why;
  if (std::strncmp(argv[1], "recipe:", 7) == 0) {   // recipe:K:SEED[:vary] - a drawn patch (K -1: any)
    int k = std::atoi(argv[1] + 7); const char *sd = std::strchr(argv[1] + 7, ':'); uint32_t seed = sd ? uint32_t(std::strtoul(sd + 1, nullptr, 10)) : 1;
    if (const char *snd = std::getenv("ATTIC_SOUND")) { std::string s = snd; atticSetSoundPicker([s](uint32_t) { return s; }); }
    const auto d0 = std::chrono::steady_clock::now();
    patch = atticDrawPatch(k, seed);
    std::fprintf(stderr, "draw took %.0f ms\n", 1000 * std::chrono::duration<double>(std::chrono::steady_clock::now() - d0).count());
    if (sd && std::strstr(sd + 1, ":vary")) patch = atticVary(patch, k, seed + 1);
    std::fprintf(stderr, "%s: %zu processors, %zu modulators, %zu wires, cost %.2f (8 ch)\n", atticRecipeName(k), patch.chain.size(), patch.mods.size(), patch.wires.size(), atticCost(patch, 8));
  } else {
    std::ifstream f(argv[1]); std::stringstream ss; ss << f.rdbuf();
    if (!atticReadGrmtools(ss.str(), patch, why)) { std::fprintf(stderr, "%s\n", why.c_str()); return 1; }
  }
  if (std::getenv("ATTIC_DUMP")) {   // the patch, value by value (non-default ones)
    std::fprintf(stderr, "in %.1f dB out %.1f dB level %.1f dB\n", patch.inputGain, patch.outputGain, patch.level);
    for (size_t k = 0; k < patch.chain.size(); ++k) {
      const auto &p = patch.chain[k]; const auto &d = atticKind(p.kind);
      std::fprintf(stderr, "P%zu %s%s:", k, atticKindName(p.kind), p.bypass ? " (bypass)" : "");
      for (int i = 0; i < d.count; ++i) for (int u = 0; u < ((d.params[i].flags & ApfUnit) ? d.units : 1); ++u) {
        const float v = p.v[size_t(atticSlot(d, i, u))];
        if (v != d.params[i].def) std::fprintf(stderr, " %s%s=%g", d.params[i].id, (d.params[i].flags & ApfUnit) ? std::to_string(u).c_str() : "", v);
      }
      std::fprintf(stderr, "\n");
    }
    for (size_t m = 0; m < patch.mods.size(); ++m) {
      const auto &x = patch.mods[m]; const auto &d = atticModKindDef(x.kind);
      std::fprintf(stderr, "M%zu %s:", m, atticModName(x.kind));
      for (int i = 0; i < d.count; ++i) std::fprintf(stderr, " %s=%g", d.params[i].id, x.v[size_t(i)]);
      std::fprintf(stderr, "\n");
    }
    for (auto &w : patch.wires) {
      const auto &d = w.toMod ? atticModKindDef(patch.mods[size_t(w.target)].kind) : atticKind(patch.chain[size_t(w.target)].kind);
      int acc = 0, pi = 0; for (; pi < d.count; ++pi) { int span = (d.params[pi].flags & ApfUnit) ? d.units : 1; if (w.slot < acc + span) break; acc += span; }
      std::fprintf(stderr, "  M%d -> %s%d.%s%s x%.3f\n", w.source, w.toMod ? "M" : "P", w.target, pi < d.count ? d.params[pi].id : "?", pi < d.count && (d.params[pi].flags & ApfUnit) ? std::to_string(w.slot - acc).c_str() : "", w.scale);
    }
  }
  const int C = std::atoi(argv[4]); std::string input = argc > 5 ? argv[5] : "silence"; const double sr = argc > 6 ? std::atof(argv[6]) : 48000;
  if (input.rfind("wav:", 0) == 0 && !readWav(input.c_str() + 4)) { std::fprintf(stderr, "can't read wav\n"); return 1; }
  AtticEngine e; e.prepare(sr, C); e.setPatch(patch);
  for (auto &p : patch.chain)   // PLAY's sounds: a path, or a name beside the patch
    if (!p.source.empty()) {
      auto smp = std::make_shared<AtticSample>();
      std::string path = p.source;
      if (path[0] != '/') { std::string pp = argv[1]; auto cut = pp.find_last_of('/'); path = (cut == std::string::npos ? "" : pp.substr(0, cut + 1)) + path; }
      if (loadWav(path, smp->data, smp->channels, smp->rate)) { smp->frames = int(smp->data.size() / size_t(std::max(1, smp->channels))); e.setSample(p.source, smp); }
      else std::fprintf(stderr, "can't read %s\n", path.c_str());
    }
  // Like-for-like with au_render2: PREROLL seconds of silence on this patch first (au_render2's preroll lets the AU
  // load its sound; play is off in that patch), then PATCH2's values; PATCH3 at SWITCH_AT s, PATCH4 at SWITCH2_AT s.
  auto readPatch = [&](const char *path, AtticPatch &out) {
    std::ifstream pf(path); std::stringstream ps; ps << pf.rdbuf(); std::string w2;
    if (!atticReadGrmtools(ps.str(), out, w2)) { std::fprintf(stderr, "%s: %s\n", path, w2.c_str()); std::exit(1); }
  };
  AtticPatch p3, p4; const bool has3 = getenv("PATCH3") != nullptr, has4 = getenv("PATCH4") != nullptr;
  if (has3) readPatch(getenv("PATCH3"), p3);
  if (has4) readPatch(getenv("PATCH4"), p4);
  const long long sw1 = getenv("SWITCH_AT") ? (long long)(std::atof(getenv("SWITCH_AT")) * sr) : -1;
  const long long sw2 = getenv("SWITCH2_AT") ? (long long)(std::atof(getenv("SWITCH2_AT")) * sr) : -1;
  if (getenv("PATCH2")) {
    const long long pre = (long long)((getenv("PREROLL") ? std::atof(getenv("PREROLL")) : 1.0) * sr / 512) * 512;
    std::vector<std::vector<float>> z(C, std::vector<float>(512));
    for (long long at = 0; at < pre; at += 512) {
      float *io[8]; for (int c = 0; c < C; ++c) { std::fill(z[c].begin(), z[c].end(), 0.f); io[c] = z[c].data(); }
      e.process(io, 512);
    }
    AtticPatch p2; readPatch(getenv("PATCH2"), p2); e.setValues(p2);
  }
  const long long total = (long long)(std::atof(argv[3]) * sr); const int B = 512;
  std::vector<float> out(size_t(total) * C); std::vector<std::vector<float>> buf(C, std::vector<float>(B));
  std::mt19937 rng(1); std::uniform_real_distribution<float> dist(-0.5f, 0.5f);
 
  double dspSeconds = 0;
  for (long long at = 0; at < total;) {
    int n = int(std::min<long long>(B, total - at));
    if (has3 && at == sw1) e.setValues(p3);
    if (has4 && at == sw2) e.setValues(p4);
    if (sw1 > at && sw1 - at < n) n = int(sw1 - at);
    if (sw2 > at && sw2 - at < n) n = int(sw2 - at);
    for (int i = 0; i < n; ++i) for (int c = 0; c < C; ++c) {   // the same signals, in the same order, as au_render
      const long long k = at + i; float v = 0;
      if (input == "impulse") v = k == (long long)(sr / 2) ? 1.f : 0.f;
      else if (input == "noise") v = dist(rng);
      else if (input.rfind("sine:", 0) == 0) v = 0.5f * float(std::sin(2 * M_PI * std::atof(input.c_str() + 5) * k / sr));
      else if (input.rfind("wav:", 0) == 0) { long long j = k * wavCh + (c % wavCh); v = j < (long long)wavIn.size() ? wavIn[size_t(j)] : 0; }
      buf[c][i] = v;
    }
    float *io[8]; for (int c = 0; c < C; ++c) io[c] = buf[c].data();
    const auto t0 = std::chrono::steady_clock::now();
    e.process(io, n);
    dspSeconds += std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    for (int i = 0; i < n; ++i) for (int c = 0; c < C; ++c) out[size_t((at + i) * C + c)] = buf[c][i];
    at += n;
  }
  FILE *w = std::fopen(argv[2], "wb");
  if (!w) { std::fprintf(stderr, "can't write %s\n", argv[2]); return 1; }
  uint32_t data = uint32_t(out.size() * 4), riff = 36 + data, fmtLen = 16, rate = uint32_t(sr), br = rate * C * 4; uint16_t fmt = 3, ch = C, bits = 32, align = C * 4;
  std::fwrite("RIFF", 1, 4, w); std::fwrite(&riff, 4, 1, w); std::fwrite("WAVEfmt ", 1, 8, w); std::fwrite(&fmtLen, 4, 1, w);
  std::fwrite(&fmt, 2, 1, w); std::fwrite(&ch, 2, 1, w); std::fwrite(&rate, 4, 1, w); std::fwrite(&br, 4, 1, w); std::fwrite(&align, 2, 1, w); std::fwrite(&bits, 2, 1, w);
  std::fwrite("data", 1, 4, w); std::fwrite(&data, 4, 1, w); std::fwrite(out.data(), 4, out.size(), w); std::fclose(w);
  double peak = 0, sq = 0; for (float v : out) { peak = std::max(peak, double(std::fabs(v))); sq += double(v) * v; }
  std::fprintf(stderr, "rendered %.1f s, %d ch: peak %.4f rms %.5f; dsp %.1f %% of real time\n", total / sr, C, peak, std::sqrt(sq / std::max<size_t>(1, out.size())), 100 * dspSeconds / (total / sr));
}
