// SPDX-License-Identifier: GPL-3.0-or-later
// Listens to every recipe of one engine and says which SEANCE may use, and for what (seance_voice.hpp): on a Mac, beforehand, so that no
// device has to. listen <engine choice> prints its rows for seance_voice.inc; listen: how many choices there are. A recipe is out if
// its name says that it is a rhythm, a voice or a slide, or if at any key tried it is silent, slides, or comes and goes in equal steps.
#include "seance_voice.hpp"
#include "granola.hpp"
#include "vault.hpp"
#include "vault_luna.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <string>
using namespace amalthea; using namespace seance_make;
namespace {
constexpr int Sr = 44100;
struct NoteTrait { Trait t; float attack = 0, beat = 0; bool heard = false, pitched = false; };
bool steady(const std::string &n) { for (auto *w : {"RHYTHM", "ARP", "1/16", "GRV", "GROOVE", "GRUV", "VOWEL", "THROAT", "MOUTH", "VOICE", "CHOIR", "VOCODER", "SCREAMING", "SIREN", "SWEEP", "GLIDE", "SEQUENCE", "LOOP", "FORMANT"}) if (n.find(w) != std::string::npos) return false; return true; }
uint16_t hashOf(const std::string &s) { uint32_t h = 2166136261u; for (unsigned char c : s) h = (h ^ c) * 16777619u; return uint16_t(h ^ h >> 16); }
float lasts(const std::vector<float> &x) { const int hop = Sr / 20, N = int(x.size() / 2) / hop; std::vector<float> e; float most = 0; for (int k = 0; k < N; ++k) { double p = 0; for (int i = 0; i < hop * 2; ++i) { const float v = x[size_t(k * hop * 2 + i)]; p += double(v) * v; } e.push_back(float(std::sqrt(p / (hop * 2)))); most = std::max(most, e.back()); } int last = 0; for (int k = 0; k < N; ++k) if (e[size_t(k)] > most * .06f) last = k + 1; return last / 20.f; }
NoteTrait measure(const std::vector<float> &x, int key) {
  NoteTrait n; n.t = measureTrait(x); n.heard = n.t.peak > .004f && n.t.rms > .0008f; if (!n.heard) return n; const int hop = Sr / 100, fine = Sr / 1000, N = int(x.size() / 2) / hop; std::vector<float> e;   // (over 60 ms each time: a low note's own waves are not steps)
  std::vector<double> q; for (size_t i = 0; i + size_t(fine) * 2 <= x.size(); i += size_t(fine) * 2) { double p = 0; for (int k = 0; k < fine * 2; ++k) p += double(x[i + size_t(k)]) * x[i + size_t(k)]; q.push_back(p / (fine * 2)); }
  double w[61], all = 0; for (int k = 0; k < 61; ++k) all += w[k] = .5 - .5 * std::cos(6.283185 * (k + .5) / 61); for (int k = 0; k < N; ++k) { double p = 0; const int mid = int(double(k) * hop / fine); for (int i = 0; i < 61; ++i) { const int at = mid + i - 30; if (at >= 0 && at < int(q.size())) p += w[i] * q[size_t(at)]; } e.push_back(float(std::sqrt(p / all))); }
  const float most = *std::max_element(e.begin(), e.end()); for (size_t k = 0; k < e.size(); ++k) if (e[k] > most * .5f) { n.attack = float(k) / 100; break; }
  // what comes and goes in equal steps, .1 to 1.5 s: the level against its own surroundings, and that against itself a step later, and two
  std::vector<float> u; const int W = 80; for (int k = 0; k < N; ++k) { double s = 0; int c = 0; for (int i = std::max(0, k - W); i <= std::min(N - 1, k + W); ++i) { s += e[size_t(i)]; ++c; } const float m = float(s / c); u.push_back(m > most * .01f ? e[size_t(k)] / m - 1 : 0); } u.erase(u.begin(), u.begin() + std::min(N, 40)); const int M = int(u.size()); double p = 0; for (float v : u) p += double(v) * v; const float deep = M ? float(std::sqrt(p / M)) : 0;
  if (M > 300 && deep > .2f) { std::vector<float> ac(305, 0.f); for (int lag = 1; lag < 305 && lag < M * 2 / 3; ++lag) { double a = 0, b = 0, c = 0; for (int k = 0; k + lag < M; ++k) { const double y = u[size_t(k)], z = u[size_t(k + lag)]; a += y * z; b += y * y; c += z * z; } ac[size_t(lag)] = float(a / std::sqrt(b * c + 1e-12)); }
    float dip = 1; for (size_t lag = 3; lag <= 150; ++lag) { dip = std::min(dip, ac[lag]); if (lag >= 10 && dip < .25f && ac[lag] > ac[lag - 1] && ac[lag] >= ac[lag + 1]) n.beat = std::max(n.beat, std::min(ac[lag], std::max({ac[lag * 2 - 1], ac[lag * 2], ac[lag * 2 + 1]}))); } }
  SeanceSound s; s.frames = int(x.size() / 2); s.pcm.resize(x.size()); for (size_t i = 0; i < x.size(); ++i) s.pcm[i] = int16_t(std::clamp(x[i] / n.t.peak, -1.f, 1.f) * 32000); seanceMeasure(s); const float hz = 440 * std::exp2(float(key - 69) / 12); int good = 0, some = 0; for (const auto &r : s.partials) { if (some >= 5) break; ++some; const float f = r.hz / hz, h = f < 1 ? std::round(1 / f) : std::round(f), off = f < 1 ? 1200 * std::log2(f * h) : 1200 * std::log2(f / h); good += std::fabs(off) < 45; } n.pitched = some && good * 5 >= some * 3; return n;
}
}
int main(int c, char **v) {
  if (c < 2) { std::printf("%d\n", seanceEngineChoices()); return 0; } const auto e = seanceEngineAt(std::atoi(v[1]), 1); if (!playsNotes(e) && e.engine != seanceLuna() && e.engine != seanceSteam()) { std::fprintf(stderr, "%s: plays no notes, or its files are not there\n", seanceEngineName(e).c_str()); return 0; }
  const int machine = e.engine == seanceLuna() ? int(VmLuna) : e.engine >= GranolaSynthChoices && e.engine < granolaEngines() ? granolaEngineMachine(e.engine) : -1; const bool vault = machine >= 0; const int n = voiceRecipes(e), takes = std::max(1, vault ? n < 90 ? 2 : 1 : std::min(24, 120 / n)); int got = 0, count[5]{}; double dear = 0;
  std::string name = seanceEngineName(e), id; for (char k : name) id += std::isalnum(static_cast<unsigned char>(k)) ? k : '_'; std::printf("constexpr Row Of_%s[] = {", id.c_str());
  for (int r = 0; r < n; ++r) for (int t = 0; t < takes; ++t) {
    const auto s = voiceMade(e, r, (uint32_t(r + 1) * 2654435761u + uint32_t(t) * 40503u) | 1u); const std::string family = vault ? vaultRecipeFamily(machine, r) : ""; if (!s || !steady(s.recipe) || !steady(family)) continue;
    int kinds = 0; bool out = false, pitched = true, stays = true, struck = true, low = false; float least = 99; double spent = 0, seconds = 0;
    for (int key : {57, 45, 72, 33}) { const auto a = clock(); const auto x = perform(s, {{0, 4, key, .75f}}, 5.5f); spent += double(clock() - a) / CLOCKS_PER_SEC; seconds += 5.5; const auto m = measure(x, key); if (key == 33) { low = m.heard && m.pitched && m.t.siren <= .03f && m.beat <= .5f; continue; } if (!m.heard || m.t.siren > .03f || m.beat > .5f) { out = true; break; } const float there = lasts(x); pitched &= m.pitched; stays &= there > 3.9f; struck &= m.attack < .08f && there < 3.6f; least = std::min(least, there); }
    if (out) continue;
    if (stays && pitched) { const auto a = clock(); const auto x = perform(s, {{0, 15, 57, .75f}}, 16); spent += double(clock() - a) / CLOCKS_PER_SEC; seconds += 16; const auto m = measure(x, 57); if (!m.heard || m.t.siren > .03f || m.beat > .5f) continue; least = std::min(lasts(x), 15.f); if (least > 13) kinds |= VkLong; }
    if (struck) kinds |= VkStruck; if (low) kinds |= VkLow; if (pitched) kinds |= VkPitched; else kinds |= VkOdd; for (int k = 0; k < 5; ++k) count[k] += kinds >> k & 1; const double cost = spent / seconds * 1000; dear += cost;
    std::printf("%s{%d,%d,%u,%d,%d,%d}", got++ ? "," : "", r, t, unsigned(hashOf(s.recipe)), kinds, int(std::clamp(least, .1f, 25.f) * 10), int(std::clamp(cost * 10, 1., 60000.)));
  }
  if (!got) std::printf("{0,0,0,0,0,0}"); std::printf("};\n"); std::fprintf(stderr, "%-14s %d of %d fit: long %d, struck %d, low %d, odd %d, pitched %d; cost %.1f ms a second\n", name.c_str(), got, n * takes, count[0], count[1], count[2], count[3], count[4], got ? dear / got : 0);
}
