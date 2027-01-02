// SPDX-License-Identifier: GPL-3.0-or-later
// STEAMPIPE alone, without the rest of Amalthea (docs/STEAMPIPE.md): every recipe read, played and measured.
//   clang++ -std=c++17 -O2 -Isrc tools/steam_render.cpp src/steam_synth.cpp src/steam_core.cpp -o steam_render
//   steam_render check [part parts] : a line a recipe: loudness, peak, DC, silence after, a held note's cents off, left against right, what it costs
//   steam_render wav FILE RECIPE    : its phrase, eight bars
//   steam_render draw N             : N settings thrown anywhere, for numbers that are none
#include "steam_synth.hpp"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
using namespace amalthea;
namespace {
struct Note { int at, length, note; float velocity; };
// what each kind is heard with, in sixteenths at 100 BPM
const std::vector<Note> Phrase[SteamPhrases] = {{{0, 24, 60, .8f}}, {{0, 6, 60, .8f}, {8, 3, 67, .7f}, {12, 10, 63, .85f}, {24, 7, 58, .7f}}, {{0, 3, 36, .9f}, {4, 1, 48, .65f}, {7, 2, 39, .8f}, {14, 4, 34, .85f}, {22, 3, 43, .8f}}, {{0, 1, 36, .9f}, {2, 1, 48, .7f}, {3, 1, 55, .8f}, {6, 1, 58, .8f}, {9, 1, 51, .7f}, {12, 1, 46, .8f}, {16, 1, 36, .9f}, {20, 1, 60, .8f}, {26, 1, 43, .8f}},
  {{0, 2, 48, .95f}, {3, 1, 63, .7f}, {6, 1, 55, .8f}, {8, 2, 41, .9f}, {13, 1, 52, .8f}, {19, 1, 58, .7f}, {22, 1, 44, .9f}}, {{0, 30, 48, .8f}}, {{0, 28, 43, .75f}, {0, 28, 55, .7f}, {1, 27, 62, .7f}, {2, 26, 70, .7f}}, {{0, 4, 60, .8f}, {2, 4, 67, .7f}, {6, 3, 63, .8f}, {12, 5, 58, .85f}, {15, 4, 70, .7f}, {20, 3, 55, .8f}}, {{0, 20, 48, .7f}, {16, 14, 55, .75f}}, {{0, 5, 48, .9f}, {13, 3, 65, .75f}, {22, 2, 56, .8f}}};
constexpr int Block = 32; constexpr float Sixteenth = 44100 * .15f;
struct Out { std::vector<float> l, r; };
Out play(SteamSynth &s, const std::vector<Note> &p, int frames) {
  Out o; o.l.resize(size_t(frames / Block * Block)); o.r.resize(o.l.size()); s.tempo(100);
  for (int f = 0; f + Block <= frames; f += Block) { for (size_t k = 0; k < p.size(); ++k) { const int a = int(float(p[k].at) * Sixteenth) / Block * Block, b = int(float(p[k].at + p[k].length) * Sixteenth) / Block * Block; if (f == b) s.off(int(k)); if (f == a) s.on(int(k), float(p[k].note), p[k].velocity); } s.render(&o.l[size_t(f)], &o.r[size_t(f)], Block); } return o;
}
void use(SteamSynth &s, const float *v) { for (int k = 0; k < SteamParams; ++k) s.set(k, v[k], true); s.clear(); }
float pitchOff(const std::vector<float> &x, size_t from, float hz, float &sure) {   // cents from the note, by the best repeat near a turn of it
  const int turn = int(44100 / hz), n = 8192; double best = -1, y[3] = {}; int at = 0; std::vector<double> c(size_t(turn * 2), 0); const int lo = std::max(2, int(float(turn) * .93f)), hi = int(float(turn) * 1.07f) + 2;
  for (int t = lo; t <= hi; ++t) { double a = 0, b = 0, d = 0; for (int i = 0; i < n; ++i) { const double u = x[from + size_t(i)], w = x[from + size_t(i + t)]; a += u * w; b += u * u; d += w * w; } c[size_t(t)] = a / std::sqrt(b * d + 1e-20); } for (int t = lo + 1; t < hi; ++t) if (c[size_t(t)] > best) { best = c[size_t(t)]; at = t; } y[0] = c[size_t(at - 1)]; y[1] = c[size_t(at)]; y[2] = c[size_t(at + 1)];
  sure = float(best); const double bow = y[0] - 2 * y[1] + y[2]; return float(1200 * std::log2(44100 / (at + (bow < 0 ? .5 * (y[0] - y[2]) / bow : 0)) / hz));
}
void check(int part, int parts) {
  auto s = std::make_unique<SteamSynth>();
  for (int n = part; n < steamRecipes(); n += parts) {
    float v[SteamParams]; const auto &q = steamRecipe(n); steamRead(n, v); v[StVolume] = .8f; use(*s, v); const int frames = int(Sixteenth * 32); const auto t0 = std::chrono::steady_clock::now(); const Out o = play(*s, Phrase[q.phrase], frames); const double took = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    double peak = 0, dc = 0, l = 0, r = 0; int loudest = 0; std::vector<double> part4; for (size_t i = 0; i < o.l.size(); ++i) { const double a = o.l[i], b = o.r[i]; if (!std::isfinite(a + b)) { std::printf("%d NOT A NUMBER %s\n", n, q.name); break; } l += a * a; r += b * b; dc += a; peak = std::max({peak, std::fabs(a), std::fabs(b)}); if (i % 4410 == 0) part4.push_back(0); part4.back() += (a * a + b * b) / 8820; } for (size_t i = 0; i < part4.size(); ++i) if (part4[i] > part4[size_t(loudest)]) loudest = int(i);
    std::sort(part4.rbegin(), part4.rend()); double loud = 0; const size_t some = std::max<size_t>(1, part4.size() / 3); for (size_t i = 0; i < some; ++i) loud += part4[i]; loud = std::sqrt(loud / double(some));
    s->letGo(); float a[Block], b[Block]; int tail = 0; bool on = true; while (on && tail < 44100 * 60) { on = s->render(a, b, Block); tail += Block; }
    use(*s, v); const float tune = 72 * v[ScTune] - 36; const Out h = play(*s, {{0, 30, 60, .8f}}, 44100 * 2); float sure = 0; const size_t from = v[ScSustain] < .05f ? 2205 : 44100; const float off = pitchOff(h.l, from, 261.6256f * std::pow(2.f, tune / 12), sure); double hs = 0; for (size_t i = from; i < from + 8192; ++i) hs += double(h.l[i]) * h.l[i];
    std::printf("%3d %-18s %-8s loud %.4f peak %.3f dc %+.4f tail %5.1fs C4 %+6.1f cents (%.2f) held %.4f balance %+.1f dB cost %.2f%%\n", n, q.name, q.family, loud, peak, dc / double(o.l.size()), float(tail) / 44100, double(off), double(sure), std::sqrt(hs / 8192), 10 * std::log10((l + 1e-12) / (r + 1e-12)), 100 * took / (double(frames) / 44100));
  }
  for (auto &f : steamFaults()) std::printf("FAULT %s\n", f.c_str());
}
void draw(int n) {
  auto s = std::make_unique<SteamSynth>(); uint32_t x = 88172645; const auto chance = [&] { x ^= x << 13; x ^= x >> 17; x ^= x << 5; return float(x >> 8) / 16777216.f; }; int bad = 0, soft = 0; double worst = 0, peak = 0;
  for (int k = 0; k < n; ++k) { float v[SteamParams]; for (float &q : v) q = chance(); v[StVolume] = .8f; use(*s, v); const auto t0 = std::chrono::steady_clock::now(); std::vector<Note> p; for (int i = 0; i < 8; ++i) p.push_back({i / 3, 8, 24 + int(chance() * 84), chance()}); const Out o = play(*s, p, 44100); worst = std::max(worst, std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count()); double m = 0; for (size_t i = 0; i < o.l.size(); ++i) { if (!std::isfinite(o.l[i] + o.r[i])) { ++bad; break; } m = std::max(m, double(std::fabs(o.l[i]))); } peak = std::max(peak, m); soft += m < .003; }
  std::printf("%d thrown: %d not numbers, %d nearly silent, highest peak %.2f, eight voices at most %.2f%% of a core\n", n, bad, soft, peak, 100 * worst);
}
void put(FILE *f, uint32_t v, int n) { for (int k = 0; k < n; ++k) std::fputc(int(v >> (8 * k) & 255), f); }
int wav(const char *path, const char *name) {
  for (int n = 0; n < steamRecipes(); ++n) { const auto &q = steamRecipe(n); if (std::strcmp(q.name, name)) continue; auto s = std::make_unique<SteamSynth>(); float v[SteamParams]; steamRead(n, v); use(*s, v); auto p = Phrase[q.phrase]; const size_t once = p.size(); for (int t = 1; t < 4; ++t) for (size_t k = 0; k < once; ++k) { Note e = p[k]; e.at += 32 * t; p.push_back(e); } const Out o = play(*s, p, int(Sixteenth * 150)); FILE *f = std::fopen(path, "wb"); if (!f) return 1;
    const uint32_t bytes = uint32_t(o.l.size() * 4); std::fputs("RIFF", f); put(f, 36 + bytes, 4); std::fputs("WAVEfmt ", f); put(f, 16, 4); put(f, 1, 2); put(f, 2, 2); put(f, 44100, 4); put(f, 176400, 4); put(f, 4, 2); put(f, 16, 2); std::fputs("data", f); put(f, bytes, 4); for (size_t i = 0; i < o.l.size(); ++i) for (float y : {o.l[i], o.r[i]}) put(f, uint32_t(int(std::clamp(y, -1.f, 1.f) * 32767)) & 0xffff, 2); std::fclose(f); return 0; } std::fprintf(stderr, "no recipe %s\n", name); return 1;
}
} // namespace
int main(int c, char **a) {
  if (c >= 2 && !std::strcmp(a[1], "check")) { check(c > 3 ? std::atoi(a[2]) : 0, c > 3 ? std::max(1, std::atoi(a[3])) : 1); return steamFaults().empty() ? 0 : 1; } if (c == 3 && !std::strcmp(a[1], "draw")) { draw(std::atoi(a[2])); return 0; } if (c == 4 && !std::strcmp(a[1], "wav")) return wav(a[2], a[3]); std::fprintf(stderr, "steam_render check [part parts] | draw N | wav FILE RECIPE\n"); return 2;
}
