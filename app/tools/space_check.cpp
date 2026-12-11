// space_check: SPACE (one unit, stereo, 64-sample blocks) on a SpaceFields state, for comparison with the reference
// renderer ~/tools/sf_re/sf_ref (which matches the plug-in to its FFT rounding) given the same state, input and random
// numbers:
//   clang++ -std=c++17 -O2 -ffp-contract=off -DAMALTHEA_SPACE -I src tools/space_check.cpp src/attic_space_dsp.cpp src/attic_params.cpp \
//     src/space/*.cpp -o /tmp/space_check
//   AMALTHEA_SPACE_DATA=dir [BPM=120] [RNDQ=u0,u1,...] /tmp/space_check STATE in.wav out.wav SECONDS
//   (sf_ref: STATE=... BPM=... BLOCK=64 RNDQ=... sf_ref render in.wav ref.wav SECONDS)
// The two match to the FFT's rounding (the convolution's float FFT against the reference's own).
#include "attic_internal.hpp"
#include "space/space_data.hpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>
using namespace amalthea;
using namespace amalthea::attic;

struct Src : ParamSource {
  AtticProcessor p;
  float value(int s, int) override { return p.v[size_t(s)]; }
  bool on(int s, int u) override { return value(s, u) >= 0.5f; }
};
static uint64_t rs = 1;
static std::vector<uint32_t> rq;
static size_t rqi = 0;
static uint32_t rnd(void *) {   // (as sf_ref's)
  if (rqi < rq.size()) return rq[rqi++];
  rs = rs * 6364136223846793005ULL + 1442695040888963407ULL;
  return uint32_t(rs >> 33);
}
static std::string slurp(const char *p) {
  std::ifstream f(p);
  std::string s((std::istreambuf_iterator<char>(f)), {});
  while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) s.pop_back();
  return s;
}
static std::string pct(const std::string &s) {
  std::string o;
  for (size_t i = 0; i < s.size(); ++i)
    if (s[i] == '%' && i + 2 < s.size()) { o += char(std::strtol(s.substr(i + 1, 2).c_str(), nullptr, 16)); i += 2; }
    else o += s[i];
  return o;
}
static bool readWav(const char *path, std::vector<float> &x) {
  std::ifstream f(path, std::ios::binary);
  std::vector<char> b((std::istreambuf_iterator<char>(f)), {});
  for (size_t i = 12; i + 8 <= b.size();) {
    uint32_t sz; std::memcpy(&sz, &b[i + 4], 4);
    if (!std::memcmp(&b[i], "data", 4)) { x.resize(std::min<size_t>(sz, b.size() - i - 8) / 4); std::memcpy(x.data(), &b[i + 8], x.size() * 4); return true; }
    i += 8 + sz + (sz & 1);
  }
  return false;
}

int main(int argc, char **argv) {
  if (argc < 5) { std::fprintf(stderr, "usage: space_check STATE in.wav out.wav SECONDS\n"); return 2; }
  if (!sf::data().ok) { std::fprintf(stderr, "no SpaceFields data (AMALTHEA_SPACE_DATA)\n"); return 2; }
  if (const char *q = std::getenv("RNDQ"))
    for (const char *s = q; *s;) { rq.push_back(uint32_t(std::strtoul(s, nullptr, 0))); const char *c = std::strchr(s, ','); if (!c) break; s = c + 1; }
  atticSpaceTools(rnd, nullptr, true);
  // the state: its IR and side 0 (v0 the algorithm, v1..v99 CTRL C01..C99)
  const std::string st = slurp(argv[1]);
  const size_t r0 = st.find("//");
  std::vector<std::string> head;
  for (size_t a = 0, b; (b = st.find(':', a)) != std::string::npos && head.size() < 4; a = b + 1) head.push_back(st.substr(a, b - a));
  const std::string irName = pct(head.size() >= 4 ? head[3] : "");
  std::vector<float> v;
  {
    const std::string s0 = st.substr(r0 + 2, st.find("//", r0 + 2) - r0 - 2);
    for (size_t a = s0.find(':') + 1, b; (b = s0.find(',', a)) != std::string::npos && v.size() < 100; a = b + 1) v.push_back(std::strtof(s0.c_str() + a, nullptr));
  }
  Src s;
  s.p = atticDefaultProcessor(AkSpace);
  const auto &d = atticKind(AkSpace);
  auto set = [&](const char *id, float x) { s.p.v[size_t(atticSlot(d, atticParamIndex(d, id), 0))] = x; };
  set("active_", 1);
  set("ir", float(std::max(0, sf::irIndex(irName))));
  set("tempo", std::getenv("BPM") ? std::strtof(std::getenv("BPM"), nullptr) : 120.f);
  // (SPACE's ids against the CTRL numbers, as attic_space_dsp.cpp maps them; the buttons as their steps)
  static const struct { const char *id; int c, steps; } map[] = {
#include "../src/attic_space_ctl.inc"
  };
  for (const auto &m : map) set(m.id, m.steps ? float(std::lround(v[size_t(m.c)] * 10.f)) : v[size_t(m.c)]);
  auto mod = makeSpace();
  mod->prepare(44100, 2);
  mod->configure(s.p);
  std::vector<float> in;
  readWav(argv[2], in);
  const long N = long(std::atof(argv[4]) * 44100.0), n = long(in.size() / 2);
  std::vector<float> out(size_t(N) * 2);
  float l[64], r[64];
  for (long at = 0; at < N; at += 64) {
    const int m = int(std::min<long>(64, N - at));
    for (int i = 0; i < m; ++i) { const long k = at + i; l[i] = k < n ? in[size_t(2 * k)] : 0.f; r[i] = k < n ? in[size_t(2 * k + 1)] : 0.f; }
    Bus b; b.channels = 2; b.n = m; b.ch[0] = l; b.ch[1] = r;
    mod->block(s, b);
    for (int i = 0; i < m; ++i) { out[size_t(2 * (at + i))] = l[i]; out[size_t(2 * (at + i) + 1)] = r[i]; }
  }
  FILE *f = std::fopen(argv[3], "wb");
  const uint32_t bytes = uint32_t(N * 8);
  auto w32 = [&](uint32_t x) { std::fwrite(&x, 4, 1, f); };
  auto w16 = [&](uint16_t x) { std::fwrite(&x, 2, 1, f); };
  std::fwrite("RIFF", 1, 4, f); w32(36 + bytes); std::fwrite("WAVEfmt ", 1, 8, f); w32(16); w16(3); w16(2); w32(44100); w32(44100 * 8); w16(8); w16(32);
  std::fwrite("data", 1, 4, f); w32(bytes); std::fwrite(out.data(), 4, out.size(), f);
  std::fclose(f);
  return 0;
}
