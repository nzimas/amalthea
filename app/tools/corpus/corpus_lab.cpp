// CORPUS's workbench: a Mac program outside the app (docs/research/CORPUS.md, order of work).
//   corpus_lab measure <samples>            what each recording is worth
//   corpus_lab make <samples> <out> <seed>  twelve creatures, their parents beside them, six curated and six not
#include "../../src/corpus_dsp.hpp"
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <future>
#include <map>
#include <set>
#include <thread>
namespace fs = std::filesystem;
using namespace amalthea;
using namespace amalthea::corpus;
static std::vector<std::string> paths;
static std::vector<Stereo> sound;
static Collection all;
static Stereo load(const std::string &p) {
  std::vector<float> v; int rate = 0; std::string e; Stereo s;
  if (!harvest::readWav(p, v, rate, e) || rate < 8000) return s;
  if (rate != Rate) {
    harvest::Pcm q; q.rate = rate; q.channels = 2; for (float f : v) q.data.push_back(int16_t(std::lrint(std::clamp(f, -1.f, 1.f) * 32767)));
    s.l = harvest::resample(q, 0, Rate); s.r = harvest::resample(q, 1, Rate); s.resize(std::min(s.l.size(), s.r.size())); return s;
  }
  s.resize(v.size() / 2); for (size_t i = 0; i < s.size(); ++i) { s.l[i] = v[2 * i]; s.r[i] = v[2 * i + 1]; }
  return s;
}
static void save(const fs::path &p, const Stereo &s) { std::vector<float> v(s.size() * 2); for (size_t i = 0; i < s.size(); ++i) { v[2 * i] = s.l[i]; v[2 * i + 1] = s.r[i]; } std::string e; if (!harvest::writeWav24(p.string(), v, e)) std::printf("%s: %s\n", p.c_str(), e.c_str()); }
static void add(Stereo &to, const Stereo &s, double at, float g) { const size_t o = size_t(at * Rate); if (to.size() < o + s.size()) to.resize(o + s.size()); for (size_t i = 0; i < s.size(); ++i) { to.l[o + i] += g * s.l[i]; to.r[o + i] += g * s.r[i]; } }
static float midiHz(int m) { return 440 * std::pow(2.f, float(m - 69) / 12); }

struct Made { Creature c; Voice v; Verdict d; int middle = 60; double seconds = 0; };
static const int Scale[7] = {0, 2, 3, 5, 7, 8, 10};   // the session key: A minor
static int degree(int middle, int steps) { int m = middle; const int dir = steps < 0 ? -1 : 1; for (int k = std::abs(steps); k > 0;) { m += dir; for (int s : Scale) if ((m - 57 + 120) % 12 == s) { --k; break; } } return m; }
static Stereo excerpt(int f, long from, long n) { Stereo y; y.resize(size_t(n)); const Stereo &x = sound[size_t(f)]; for (long i = std::max(0L, -from); i < n && from + i < long(x.size()); ++i) { y.l[size_t(i)] = x.l[size_t(from + i)]; y.r[size_t(i)] = x.r[size_t(from + i)]; } return y; }
static void finish(Made &m) {
  m.v = prepare(all, m.c, excerpt);
  // its middle note: the nearest of A, C and E
  int best = 57; float near = 99;
  for (int n = 24; n < 96; ++n) if (const int q = (n - 57 + 120) % 12; q == 0 || q == 3 || q == 7) if (const float d = std::fabs(12 * std::log2(midiHz(n) / m.c.middle)); d < near) { near = d; best = n; }
  m.middle = best;
}
static bool make(int recipe, uint32_t seed, Made &m) {
  const auto t = std::chrono::steady_clock::now();
  if (!choose(all, recipe, seed, m.c)) return false;
  finish(m);
  const float hz = midiHz(m.middle); const Stereo n = render(m.v, hz, 1.6f);
  std::vector<Colour> parents{all.files[size_t(m.c.b.file)].held[size_t(m.c.b.index)].colour, all.files[size_t(m.c.a.file)].colour};
  m.d = judge(m.v, n, hz, parents);
  m.seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - t).count();
  return true;
}
// One long note, then a line in the key, then a chord.
static Stereo tune(const Made &m, int which) {
  struct E { double at; int step; double len; float vel; };
  static const std::vector<E> struck[2] = {
    {{0, 0, .5, 1}, {2.4, 0, .4, .8f}, {2.9, 2, .4, .9f}, {3.4, 4, .4, 1}, {3.9, 3, .4, .7f}, {4.65, 1, .4, .85f}, {5.4, -1, .4, .9f}, {5.9, -3, .4, 1}, {6.9, -3, .5, .8f}, {6.9, 0, .5, .8f}, {6.9, 2, .5, .8f}},
    {{0, 0, .5, 1}, {2.4, 0, .4, 1}, {2.65, 0, .4, .5f}, {3.15, 4, .4, .9f}, {3.65, -3, .4, 1}, {4.4, 1, .4, .8f}, {4.65, 2, .4, .6f}, {5.4, -2, .4, 1}, {6.9, -4, .5, .8f}, {6.9, 0, .5, .8f}, {6.9, 4, .5, .8f}}};
  static const std::vector<E> sung[2] = {
    {{0, 0, 2.2, 1}, {3, 0, .9, .9f}, {4, 2, .45, .8f}, {4.5, 1, .9, .9f}, {5.5, -1, 1.2, 1}, {7.1, -3, 2.4, .8f}, {7.1, 0, 2.4, .8f}, {7.1, 2, 2.4, .8f}},
    {{0, 0, 2.2, 1}, {3, 4, 1.2, .9f}, {4.3, 3, .45, .8f}, {4.8, 1, 1.4, 1}, {6.3, 0, .6, .8f}, {7.1, -4, 2.4, .8f}, {7.1, 0, 2.4, .8f}, {7.1, 4, 2.4, .8f}}};
  Stereo out; const auto &line = (m.v.recipe.sustains ? sung : struck)[which & 1];
  for (auto &e : line) { const bool chord = &e - line.data() >= long(line.size()) - 3; add(out, render(m.v, midiHz(degree(m.middle, e.step)), float(e.len), e.vel), e.at, chord ? .6f : .85f); }
  float top = 0; for (size_t i = 0; i < out.size(); ++i) top = std::max({top, std::fabs(out.l[i]), std::fabs(out.r[i])});
  if (top > .95f) for (auto *c : {&out.l, &out.r}) for (auto &s : *c) s *= .95f / top;
  return out;
}
// ---- PLAY MODES to choose from by ear (docs/research/CORPUS.md)
static void level(Stereo &s) { float top = 1e-6f; for (size_t i = 0; i < s.size(); ++i) top = std::max({top, std::fabs(s.l[i]), std::fabs(s.r[i])}); for (auto *c : {&s.l, &s.r}) for (auto &x : *c) x *= .8f / top; }
static int near(float hz) { int best = 57; float d = 99; for (int n = 33; n < 88; ++n) for (int q : Scale) if ((n - 57 + 120) % 12 == q) if (const float e = std::fabs(12 * std::log2(midiHz(n) / hz)); e < d) { d = e; best = n; } return best; }
// ROAM: a walk through the collection by likeness. Each step is a long held stretch of a recording, put in the key; now and then a leap.
static Stereo roam(uint32_t seed) {
  harvest::Rng rng(seed); Stereo out; std::set<int> been; int recipe = 0;
  while (std::string(recipes()[size_t(recipe)].name) != "HUSK") ++recipe;
  struct At { int f, i; }; std::vector<At> all;
  for (int f = 0; f < int(::all.files.size()); ++f) for (int i = 0; i < int(::all.files[size_t(f)].held.size()); ++i) { const Held &h = ::all.files[size_t(f)].held[size_t(i)]; if (h.confidence > .5f && h.steady > .6f && h.seconds > 1.4f && h.partials > 3 && h.hz < 500) all.push_back({f, i}); }
  if (all.empty()) return out;
  At now = all[size_t(rng.below(int(all.size())))]; double at = 0;
  for (int step = 0; step < 9; ++step) {
    const Held &h = ::all.files[size_t(now.f)].held[size_t(now.i)]; been.insert(now.f);
    Made m; m.c.recipe = recipe; m.c.seed = uint32_t(rng.next()); m.c.b = {now.f, now.i}; m.c.a = {now.f, 0}; m.c.c = {}; m.c.middle = h.hz;
    if (::all.files[size_t(now.f)].hits.empty()) for (int f = 0; f < int(::all.files.size()); ++f) if (!::all.files[size_t(f)].hits.empty()) { m.c.a = {f, 0}; break; }
    m.v = prepare(::all, m.c, excerpt); m.v.recipe.attack = .5f; m.v.recipe.sustain = 1; m.v.recipe.release = .9f; m.v.recipe.leak = .6f;
    const double len = rng.range(2.4, 3.6); add(out, render(m.v, midiHz(near(h.hz)), float(len), 1, 1 << Main), at, .7f); at += len - .4;
    std::vector<At> to; std::vector<float> d; for (auto &q : all) if (!been.count(q.f)) { to.push_back(q); d.push_back(colourDistance(h.colour, ::all.files[size_t(q.f)].held[size_t(q.i)].colour)); }
    if (to.empty()) break;
    std::vector<size_t> order(to.size()); for (size_t i = 0; i < order.size(); ++i) order[i] = i;
    std::sort(order.begin(), order.end(), [&](size_t p, size_t q) { return d[p] < d[q]; });
    now = to[order[step == 4 ? order.size() - 1 - size_t(rng.below(3)) : size_t(rng.below(int(std::min<size_t>(3, order.size()))))]];
  }
  level(out); return out;
}
// LINEAGE: a creature, its child, its grandchild .. one role changed at each birth. The line moves along the family.
static Stereo lineage(uint32_t seed) {
  harvest::Rng rng(seed); std::vector<Made> family; int recipe = 0; while (std::string(recipes()[size_t(recipe)].name) != "KEYS") ++recipe;
  Made m; for (int t = 0; t < 40; ++t) if (make(recipe, uint32_t(rng.next()), m) && !m.d.refused) break;
  family.push_back(m);
  for (int k = 0; k < 4; ++k) { Made n = family.back(); for (int t = 0; t < 12; ++t) { n = family.back(); breed(all, n.c, std::array<int, 4>{Attack, Main, Noise, Main}[size_t(k)], uint32_t(rng.next())); finish(n); n.d = judge(n.v, render(n.v, midiHz(n.middle), 1.6f), midiHz(n.middle), {}); if (!n.d.refused) break; } family.push_back(std::move(n)); }
  static const int line[20] = {0, 2, 4, 1, 0, -3, 2, 1, 0, 4, 3, 2, -1, 0, 2, 5, 4, 2, 1, 0};
  static const int who[20] = {0, 0, 0, 1, 0, 1, 1, 1, 2, 1, 2, 2, 3, 2, 3, 3, 4, 3, 4, 4};
  Stereo out; double at = 0;
  for (int k = 0; k < 20; ++k) { const double len = k % 5 == 4 ? 1.7 : k % 5 == 2 ? .85 : .55; add(out, render(family[size_t(who[k])].v, midiHz(degree(m.middle, line[k])), float(len) + .3f, k % 5 ? .75f : 1.f), at, .8f); at += len; }
  level(out); return out;
}
// ANATOMY: one creature taken apart: its body sings long notes, its attack keeps a rhythm, its noise breathes, each in its own time.
static Stereo anatomy(uint32_t seed) {
  harvest::Rng rng(seed); int recipe = 0; while (std::string(recipes()[size_t(recipe)].name) != "HUSK") ++recipe;
  Made m; for (int t = 0; t < 40; ++t) if (make(recipe, uint32_t(rng.next()), m) && !m.d.refused) break;
  Stereo out; const double beat = .5;
  static const int song[5] = {0, 2, 1, -1, 0}; Voice slow = m.v; slow.recipe.attack = .15f; slow.recipe.release = .8f; slow.recipe.sustain = .8f;
  for (int k = 0; k < 5; ++k) add(out, render(slow, midiHz(degree(m.middle, song[k])), float(beat * 6.4), 1, 1 << Main), k * beat * 7, .8f);
  for (int k = 0; k < 24; ++k) if (k % 5 != 3) add(out, render(m.v, midiHz(degree(m.middle, k % 3 ? 0 : 4)), .3f, k % 3 ? .6f : 1.f, 1 << Attack), k * beat * 1.5, k % 3 ? .35f : .55f);
  Voice air = m.v; air.recipe.attack = .9f; air.recipe.release = 1.f; air.recipe.sustain = 1;
  for (int k = 0; k < 7; ++k) add(out, render(air, midiHz(m.middle), 1.3f, 1, 1 << Noise), k * beat * 5, .3f);
  // whole again at the end
  add(out, render(m.v, midiHz(m.middle), 2.5f), 35 * beat + .2, .9f);
  level(out); return out;
}
static std::string label(int f) { std::string s = fs::path(paths[size_t(f)]).stem().string(); return s; }

int main(int argc, char **argv) {
  if (argc < 3) return 1;
  for (auto &e : fs::recursive_directory_iterator(argv[2])) if (e.path().extension() == ".wav") paths.push_back(e.path().string());
  std::sort(paths.begin(), paths.end());
  sound.resize(paths.size()); all.files.resize(paths.size());
  measure(Stereo{std::vector<float>(Rate), std::vector<float>(Rate)}, "");   // tables
  const auto t = std::chrono::steady_clock::now();
  std::atomic<size_t> next{0}; std::vector<std::thread> pool;
  for (int k = 0; k < 6; ++k) pool.emplace_back([&] { for (size_t i; (i = next++) < paths.size();) { sound[i] = load(paths[i]); all.files[i] = measure(sound[i], fs::path(paths[i]).stem().string()); } });
  for (auto &p : pool) p.join();
  std::printf("measured %zu files in %.1f s\n", paths.size(), std::chrono::duration<double>(std::chrono::steady_clock::now() - t).count());
  if (std::string(argv[1]) == "measure") {
    for (auto &m : all.files) { std::printf("%-12s %4.1fs hits", m.name.c_str(), m.seconds); for (auto &h : m.hits) std::printf(" %.0f", h.rise); std::printf(" | held"); for (auto &h : m.held) std::printf(" %.0fHz/%.2f/%.1f", h.hz, h.confidence, h.steady); std::printf(" | air"); for (auto &a : m.air) std::printf(" %.2f", a.noise); std::puts(""); }
    return 0;
  }
  if (argc < 5) return 1;
  if (std::string(argv[1]) == "modes") {   // three play modes, two of each
    fs::create_directories(argv[3]); const uint32_t s = uint32_t(std::atoi(argv[4])); int k = 0;
    for (auto &m : std::vector<std::pair<const char *, Stereo (*)(uint32_t)>>{{"ROAM", roam}, {"LINEAGE", lineage}, {"ANATOMY", anatomy}}) for (int n = 1; n <= 2; ++n) save(fs::path(argv[3]) / (std::string(m.first) + "-" + std::to_string(n) + ".wav"), m.second(s + uint32_t(++k)));
    return 0;
  }
  const std::string methods = argc > 5 ? argv[5] : "01";
  const fs::path out = argv[3]; const uint32_t seed = uint32_t(std::atoi(argv[4]));
  fs::create_directories(out / "parents");
  FILE *list = std::fopen((out / "list.tsv").c_str(), "w");
  std::set<int> used;
  const int R = int(recipes().size());
  int number = 0;
  auto keep = [&](const Made &m, bool curated, int tried) {
    ++number; char id[8]; std::snprintf(id, sizeof id, "%02d", number);
    save(out / (std::string(id) + ".wav"), tune(m, number));
    std::fprintf(list, "%s\t%s\t%s\t%d\t%d", id, methodName(m.v.recipe.method), m.v.recipe.name, curated, tried);
    std::vector<Part> from{m.c.a, m.c.b, m.c.c};
    if (!m.c.pieces.empty()) { from.clear(); if (m.v.recipe.method == Gesture) from.push_back(m.c.a); std::set<int> seen; for (auto &p : m.c.pieces) if (seen.insert(p.file).second && from.size() < 7) from.push_back(p); }
    for (auto &p : from) { if (p.file < 0) { std::fprintf(list, "\t-"); continue; } save(out / "parents" / (label(p.file) + ".wav"), sound[size_t(p.file)]); std::fprintf(list, "\t%s", label(p.file).c_str()); }
    std::fputc('\n', list);
    std::printf("%s %-5s %-9s %s | %-9s %-9s %-9s %4.0f Hz (body %4.0f) cents %5.1f conf %.2f novelty %.1f rise %.3f quiet %.2f clicks %.0f %s | %.2f s\n", id, methodName(m.v.recipe.method), m.v.recipe.name, curated ? "CUR" : "raw",
      label(m.c.a.file).c_str(), label(m.c.b.file).c_str(), m.c.c.file >= 0 ? label(m.c.c.file).c_str() : "-", midiHz(m.middle), m.v.bodyHz, m.d.cents, m.d.confidence, m.d.novelty, m.d.rise, m.d.quiet, m.d.clicks, m.d.refused ? m.d.refused : "", m.seconds);
  };
  for (char which : methods) { const int method = which - '0';
    std::vector<int> mine; for (int r = 0; r < R; ++r) if (recipes()[size_t(r)].method == method) mine.push_back(r);
    harvest::Rng rng(seed * 7919u + uint32_t(method));
    for (size_t i = mine.size(); i > 1; --i) std::swap(mine[i - 1], mine[size_t(rng.below(int(i)))]);
    // Not curated: the first draw of three recipes, whatever it is.
    for (int k = 0; k < 3; ++k) { Made m; if (make(mine[size_t(k)], uint32_t(rng.next()), m)) keep(m, false, 1); }
    // Curated: 24 draws over the recipes, the refused dropped, the best three unlike each other.
    std::vector<std::future<Made>> jobs;
    for (int k = 0; k < 24; ++k) { const uint32_t s = uint32_t(rng.next()); const int r = mine[size_t(k) % mine.size()]; jobs.push_back(std::async(std::launch::async, [r, s] { Made m; if (!make(r, s, m)) m.d.refused = "NOTHING"; return m; })); }
    std::vector<Made> good; std::map<std::string, int> why;
    for (auto &j : jobs) { Made m = j.get(); if (m.d.refused) ++why[m.d.refused]; else good.push_back(std::move(m)); }
    for (auto &w : why) std::printf("   refused %d %s\n", w.second, w.first.c_str());
    std::vector<Made> kept;
    while (kept.size() < 3 && !good.empty()) {
      size_t best = 0; float most = -1e9f;
      for (size_t i = 0; i < good.size(); ++i) {
        float s = good[i].d.score;
        for (auto &q : kept) { s += .12f * std::min(8.f, colourDistance(q.d.colour, good[i].d.colour)) / float(kept.size()); if (q.c.recipe == good[i].c.recipe) s -= 1; if (q.v.recipe.sustains == good[i].v.recipe.sustains) s -= .3f; if (q.c.b.file == good[i].c.b.file) s -= 1; if (q.c.a.file == good[i].c.a.file) s -= .5f; }
        if (s > most) { most = s; best = i; }
      }
      kept.push_back(std::move(good[best])); good.erase(good.begin() + long(best));
    }
    for (auto &m : kept) keep(m, true, 24);
  }
  std::fclose(list);
}
