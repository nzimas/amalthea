// grm_check: MELT and MINCE against GRM Tools' Fusion and Grinder: numbers the plug-ins' own code gave when run in an
// emulator (~/tools/grm_re: emu.sh, ref/fusion.txt, ref/grinder.txt). The modules' own code is run on the same inputs:
// the transform and its window, the players' lines, 40 whole frames of a stereo Fusion with three players feeding back,
// and Grinder's frames at 4, 8 and 64 samples. Then both run as modules, timed. Exit 0: everything within a float's noise.
//   clang++ -std=c++17 -O3 -fno-math-errno -I src tools/grm_check.cpp src/attic_params.cpp -o /tmp/grm_check && /tmp/grm_check
#include "attic_stft.hpp"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <random>
#include <sstream>
// (both files in one program, their insides open: this tool reads the modules' spectra)
#define private public
#define Units MeltUnits
#define MinLog MeltMinLog
#define Sizes MeltSizes
#define MaxN MeltMaxN
#include "../src/attic_melt_dsp.cpp"
#undef Units
#undef MinLog
#undef Sizes
#undef MaxN
#include "../src/attic_mince_dsp.cpp"
#undef private
using namespace amalthea;
using namespace amalthea::attic;

struct Line { std::string tag; std::vector<float> v; int size = 0; };
static std::vector<Line> load(const char *name) {
  std::vector<Line> out;
  std::ifstream in(std::string(std::getenv("HOME") ? std::getenv("HOME") : ".") + "/tools/grm_re/ref/" + name);
  std::string row;
  while (std::getline(in, row)) {
    std::istringstream s(row);
    Line l; std::string w;
    if (!(s >> l.tag)) continue;
    while (s >> w) {
      if (l.tag == "size") { l.size = std::atoi(w.c_str()); continue; }
      const uint32_t b = uint32_t(std::strtoul(w.c_str(), nullptr, 16));
      float f; std::memcpy(&f, &b, 4); l.v.push_back(f);
    }
    out.push_back(std::move(l));
  }
  return out;
}
static int bad = 0;
static void report(const char *what, double worst, double limit, int n) {
  const bool ok = n > 0 && worst <= limit;
  bad += !ok;
  std::printf("%-44s %9.2g  (limit %.0g, %d compared) %s\n", what, worst, limit, n, ok ? "ok" : "WRONG");
}
static double apart(const std::vector<float> &a, const std::vector<float> &b) {
  if (a.size() != b.size()) return 1e9;
  double w = 0;
  for (size_t i = 0; i < a.size(); ++i) w = std::max(w, std::fabs(double(a[i]) - b[i]));
  return w;
}
static int logOf(size_t n) { int l = 0; while ((size_t(1) << l) < n) ++l; return l; }
static std::vector<float> spectrum(const std::vector<float> &x) {
  const StftPlan &P = *stftPlan(logOf(x.size()));
  std::vector<float> a = x, b(x.size()), z(x.size());
  for (int t = 0; t < P.passes; ++t) (t & 1) ? stftPass<false>(P, t, b.data(), a.data(), 0, P.count(t)) : stftPass<false>(P, t, a.data(), b.data(), 0, P.count(t));
  stftSplit(P, (P.passes & 1) ? b.data() : a.data(), 0, P.M / 2 + 1, [&](int k, float re, float im) { z[size_t(2 * k)] = re; z[size_t(2 * k + 1)] = im; });
  return z;
}
static std::vector<float> samples(const std::vector<float> &z) {
  const StftPlan &P = *stftPlan(logOf(z.size()));
  std::vector<float> a(z.size()), b(z.size());
  stftJoin(P, a.data(), 0, P.M / 2 + 1, [&](int k, float &re, float &im) { re = z[size_t(2 * k)]; im = z[size_t(2 * k + 1)]; });
  for (int t = 0; t < P.passes; ++t) (t & 1) ? stftPass<true>(P, t, b.data(), a.data(), 0, P.count(t)) : stftPass<true>(P, t, a.data(), b.data(), 0, P.count(t));
  return (P.passes & 1) ? b : a;
}
// A player's line from the plug-in's own five values (delay and angle 0 .. 1).
static void aim(Player &p, const StftPlan *plan, float delay, float freq, float len, float ang, float smooth) {
  p.plan = plan;
  p.dc = delay < 0.001f ? 0.f : delay * delay;
  p.fc = std::clamp(freq, 0.f, 1.f);
  p.len = std::clamp(len, 0.001f, 1.f);
  p.ang = std::clamp(ang, 0.001f, 0.999f);
  p.smooth = smooth;
}

static void fusion() {
  const auto F = load("fusion.txt");
  double fwd = 0, inv = 0, win = 0, ends = 0, edges = 0;
  int nf = 0, nw = 0, nb = 0;
  for (size_t i = 0; i + 2 < F.size(); ++i) {
    if (F[i].tag == "fft_in") {
      float most = 1;
      for (float v : F[i + 1].v) most = std::max(most, std::fabs(v));
      fwd = std::max(fwd, apart(spectrum(F[i].v), F[i + 1].v) / most); inv = std::max(inv, apart(samples(F[i + 1].v), F[i + 2].v)); ++nf;
    }
    if (F[i].tag == "window") { win = apart(stftPlan(logOf(F[i].v.size()))->win, F[i].v); ++nw; }
  }
  MeltModule m;
  m.prepare(44100, 2);
  for (size_t i = 0; i + 2 < F.size(); ++i) {
    if (F[i].tag != "bar" || F[i + 1].tag != "ends") continue;
    const auto &b = F[i].v;
    m.plan = stftPlan(10); m.frames = 1764000 / 1024;
    Player &p = m.player[0];
    aim(p, m.plan, b[0], b[1], b[2], b[3], b[4]);
    m.ends(p);
    ends = std::max(ends, apart({float(p.f1), float(p.d1), float(p.f2), float(p.d2)}, F[i + 1].v));
    const float c1 = std::clamp(float(p.f1), 0.f, 1.f), c2 = std::clamp(float(p.f2), 0.f, 1.f);
    edges = std::max(edges, apart({c1 * c1, c2 * c2}, F[i + 2].v));
    ++nb;
  }
  report("transform there", fwd, 1e-6, nf); report("transform back", inv, 1e-6, nf); report("window", win, 1e-6, nw);
  report("MELT: a player's ends", ends, 1e-6, nb); report("MELT: a player's band", edges, 1e-6, nb);

  // whole frames: 64 samples, 24 frames of memory, gain 1.5, mix 0.8
  std::vector<const Line *> in, out, pl;
  for (const auto &l : F) { if (l.tag == "t_in") in.push_back(&l); if (l.tag == "t_out") out.push_back(&l); if (l.tag == "player") pl.push_back(&l); }
  const int N = 64, half = 32, H = 24;
  m.plan = stftPlan(6); m.frames = H; m.newest = H - 1; m.written = H;   // (an empty memory: silence, as the plug-in's)
  for (size_t u = 0; u < pl.size(); ++u) {
    const auto &v = pl[u]->v;   // delay freq length angle smooth amplitude feedback pan width
    Player &p = m.player[u];
    aim(p, m.plan, v[0], v[1], v[2], v[3], v[4]);
    m.ends(p);
    m.line(p, 0, p.hi - p.lo);
    p.gain = std::pow(10.f, 2 * v[5] - 2) * 1.5f * 0.8f;
    p.feedback = v[6]; p.pan = (v[7] - 0.5f) * 2; p.width = v[8]; p.pair = 0;
  }
  double worst = 0;
  int frames = 0;
  for (size_t f = 0; 2 * f + 1 < std::min(in.size(), out.size()); ++f) {
    m.newest = (m.newest + 1) % H;
    float *h = m.frameAt(0, m.newest);
    for (int c = 0; c < 2; ++c)
      for (int k = 0; k < half; ++k)
        for (int j = 0; j < 2; ++j) {
          const float x = in[2 * f + size_t(c)]->v[size_t(2 * k + j)];
          h[4 * k + 2 * c + j] = x; m.sum[0][size_t(4 * k + 2 * c + j)] = x * 0.2f * 0.707f;
        }
    for (size_t u = 0; u < pl.size(); ++u) m.play(m.player[u], 0, m.player[u].hi - m.player[u].lo);
    for (int c = 0; c < 2; ++c)
      for (int k = 0; k < half; ++k)
        for (int j = 0; j < 2; ++j)
          worst = std::max(worst, std::fabs(double(m.sum[0][size_t(4 * k + 2 * c + j)]) - out[2 * f + size_t(c)]->v[size_t(2 * k + j)]));
    ++frames;
  }
  (void)N;
  report("MELT: whole frames, three players, feedback", worst, 2e-6, frames);
}

static void grinder() {
  const auto G = load("grinder.txt");
  static Unit U;
  int compared = 0;
  double amp = 0, out = 0;
  for (size_t i = 0; i < G.size();) {
    if (G[i].tag != "size") { ++i; continue; }
    const int N = G[i++].size;
    U.resize(stftPlan(logOf(size_t(N))));
    U.wAmp = 0.6f; U.wFreq = 0.85f; U.wet = 1; U.dry = 0; U.withAux = false; U.follow = false;
    while (i + 3 < G.size() && G[i].tag == "g_in") {
      for (int k = 0; k < N; ++k) U.lane[0].in[(U.start + k) & (RingSize - 1)] = G[i].v[size_t(k)];
      // (the frame alone: what it lays down with nothing before it)
      const bool was = U.first;
      U.first = true;
      U.whole(1);
      U.first = was;
      std::vector<float> a(U.na, U.na + N / 2), y(size_t(N), 0.f);
      for (int k = 0; k < N; ++k) y[size_t(k)] = U.lane[0].out[(U.start + k) & (RingSize - 1)];
      amp = std::max(amp, apart(a, G[i + 1].v));
      out = std::max(out, apart(y, G[i + 3].v));
      U.finish();
      i += 4; ++compared;
    }
  }
  report("MINCE: the bins' amplitudes", amp, 1e-5, compared); report("MINCE: the frames resynthesised", out, 1e-5, compared);
}

// The modules whole, in stereo and on eight channels: their time (a fraction of real time on this machine).
struct Src : ParamSource {
  AtticProcessor p;
  float value(int s, int) override { return p.v[size_t(s)]; }
  bool on(int s, int) override { return p.v[size_t(s)] > 0.5f; }
};
static void timed(int kind, int channels, int units, int size) {
  const auto &d = atticKind(kind);
  Src P;
  P.p = atticDefaultProcessor(kind);
  auto at = [&](const char *id, int u) -> float & { return P.p.v[size_t(atticSlot(d, atticParamIndex(d, id), u))]; };
  for (int u = 0; u < d.units; ++u) {
    at("active_", u) = u < units;
    if (kind == AkMelt) at("length_", u) = 1; else at("size_", u) = float(size);
  }
  if (kind == AkMelt) at("size", 0) = float(size);
  auto m = kind == AkMelt ? makeMelt() : makeMince();
  m->prepare(44100, channels);
  std::mt19937 g(1);
  std::uniform_real_distribution<float> r(-0.3f, 0.3f);
  std::vector<std::vector<float>> b;
  b.assign(size_t(channels), std::vector<float>(Block));
  Bus io; io.channels = channels; io.n = Block;
  for (int c = 0; c < channels; ++c) io.ch[c] = b[size_t(c)].data();
  double total = 0, most = 0;
  const int blocks = 10 * 44100 / Block;
  bool finite = true;
  for (int k = 0; k < blocks; ++k) {
    for (auto &c : b) for (float &x : c) x = r(g);
    const auto t0 = std::chrono::steady_clock::now();
    m->block(P, io);
    const double s = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    total += s; most = std::max(most, s);
    for (auto &c : b) for (float x : c) finite = finite && std::isfinite(x);
  }
  const double real = double(Block) / 44100;
  bad += !finite;
  std::printf("%-6s %d ch, %d units, %6d samples: %.4f of real time, the worst block %.3f%s\n", kind == AkMelt ? "MELT" : "MINCE", channels, units,
              kind == AkMelt ? 256 << size : 4 << size, total / (blocks * real), most / real, finite ? "" : "  NOT FINITE");
}
int main() {
  fusion();
  grinder();
  for (int size : {0, 2, 3, 5, 9}) { timed(AkMelt, 2, 1, size); timed(AkMelt, 2, 8, size); }
  timed(AkMelt, 8, 8, 2);
  for (int size : {0, 2, 4, 6, 8, 9, 11}) timed(AkMince, 2, 1, size);
  timed(AkMince, 8, 4, 8);
  std::printf(bad ? "%d WRONG\n" : "all within a float's noise\n", bad);
  return bad != 0;
}
