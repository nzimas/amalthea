// SPDX-License-Identifier: GPL-3.0-or-later
// FIREFLIES offline (docs/FIREFLIES.md).
//   fireflies_render check [PART PARTS] every recipe drawn: loudness, processor, how long the group is one and is not
//   fireflies_render voices             each voice's loudness (tools/fireflies_loudness.py writes the table from it)
//   fireflies_render makes              each voice's, out of its stages
//   fireflies_render drives             how much louder each DRIVE makes a sound, 0 .. 1 (driveMake, fireflies_stages.cpp)
//   fireflies_render recipes [PART PARTS]   each recipe's loudness, likewise
//   fireflies_render wav RECIPE SEED SECONDS FILE [PULL]        PULL: held there, no breath
//   fireflies_render states RECIPE SEED BASE [SECONDS]          BASE-f.wav free, -t together, -x interlocked
//   fireflies_render move RECIPE SEED FILE                      from apart, through free, to together, by hand
//   fireflies_render camps RECIPE SEED FILE [OBJECT [SHAPE]]     nothing but the grouping changes: free, together, two camps, three, 12 s each
//   fireflies_render shape RECIPE SEED FILE                     SHAPE from 0 to 1 in five steps, 8 s each
#include "fireflies_engine.hpp"
#include "core.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>
using namespace amalthea;
static void wav(const std::string &path, std::vector<float> x, float gain = 1) {
  float pk = 0; for (float &v : x) { v *= gain; pk = std::max(pk, std::fabs(v)); } if (pk > .89f) for (float &v : x) v *= .89f / pk; std::ofstream f(path, std::ios::binary); auto w = [&](auto v) { f.write(reinterpret_cast<const char *>(&v), sizeof v); }; const uint32_t n = uint32_t(x.size() * 2);
  f.write("RIFF", 4); w(uint32_t(36 + n)); f.write("WAVEfmt ", 8); w(uint32_t(16)); w(uint16_t(1)); w(uint16_t(2)); w(uint32_t(44100)); w(uint32_t(44100 * 4)); w(uint16_t(4)); w(uint16_t(16)); f.write("data", 4); w(n); for (float v : x) w(int16_t(std::lround(std::clamp(v, -1.f, 1.f) * 32767)));
}
static int recipeOf(const char *s) { for (int k = 0; k < firefliesRecipes(); ++k) if (!std::strcmp(s, firefliesRecipeName(k))) return k; return std::atoi(s); }
int main(int c, char **v) {
  const std::string what = c > 1 ? v[1] : "check";
  if (what == "voices" || what == "makes") {   // makes: through its stages, 0 where it has none
    const bool staged = what == "makes";
    // as loud as the ear has it, roughly: a high shelf and a low cut, the loudest tenth of a second
    for (int k = 0; k < pulseTimbres(); ++k) {
      const auto &t = pulseTimbre(k); const bool slow = t.attack > .05f; double all = 0, top = 0; int n = 0;
      for (float where : {.3f, .5f, .7f}) { auto e = pulseVoice(0); PulseChain chain; if (staged) chain.set(t.stages, 1); e->shape({k, 5, 0, 0, .8f}); PulseHit h; h.hz = 440 * std::exp2((float(t.low) + where * float(t.high - t.low) - 69) / 12); h.open = slow ? .85f : .35f; h.agree = .5f; e->strike(h); chain.strike(0, h.hz, t.attack, h.open); float l[PulseBlock], r[PulseBlock]; double lp = 0, hp = 0, was = 0, sum = 0, best = 0; int in = 0; const int blocks = int((slow ? 5.f : .6f) * 1378); for (int b = 0; b < blocks; ++b) { if (!e->render(l, r)) std::fill(l, l + PulseBlock, 0.f), std::fill(r, r + PulseBlock, 0.f); if (staged) chain.run(l, r, true); for (int i = 0; i < PulseBlock; ++i) { const double x = (double(l[i]) + r[i]) / 2; top = std::max(top, std::max(std::fabs(double(l[i])), std::fabs(double(r[i])))); hp = .981 * (hp + x - was); was = x; lp += (hp - lp) * .2; const double y = hp + .6 * (hp - lp); sum += y * y; if (++in == 4410) { best = std::max(best, sum / 4410); sum = 0; in = 0; } } } all += std::sqrt(best); ++n; }
      if (staged && !t.stages.any()) std::printf("0 %s\n", t.name); else std::printf("%.6f %s\n", std::max(all / n, top * .15) / (staged ? 1.f : pulseTimbreGain(k)), t.name);   // (a very short one is held back by its peak)
    }
    return 0;
  }
  if (what == "drives") {
    for (int d = 1; d < PulseDrives; ++d) { std::printf("%s", pulseDriveName(d)); for (int a = 0; a <= 10; ++a) { double sum = 0; int n = 0; for (int k = 0; k < 47; k += 5) { double e0 = 0, e1 = 0; auto e = pulseVoice(0); PulseChain c; PulseStages s; s.drive = uint8_t(d); s.amount = std::max(.06f, float(a) * .1f); c.set(s, 1); const auto &t = pulseTimbre(k); e->shape({k, 5, 0, 0, .8f}); PulseHit h; h.hz = 440 * std::exp2((float(t.low + t.high) * .5f - 69) / 12); h.open = .5f; e->strike(h); for (int b = 0; b < 700; ++b) { float l[PulseBlock], r[PulseBlock]; e->render(l, r); for (float x : l) e0 += double(x) * x; c.run(l, r, true); for (float x : l) e1 += double(x) * x; } if (e0 > 0) { sum += .5 * std::log(e1 / e0); ++n; } } std::printf(" %.3ff,", std::exp(sum / n)); } std::printf("\n"); } return 0;
  }
  if (what == "recipes") {   // four draws of each, PART of PARTS
    const int part = c > 2 ? std::atoi(v[2]) : 0, parts = c > 3 ? std::atoi(v[3]) : 1; for (int r = part; r < firefliesRecipes(); r += parts) { double e = 0; for (uint32_t s = 1; s <= 4; ++s) { int k = r; const auto h = firefliesRenderOffline(firefliesDraw(k, s * 65537u + uint32_t(r)), 40, nullptr); e += std::log10(double(h.rms) + 1e-6); } std::printf("%d %.6f %s\n", r, std::pow(10, e / 4) / double(firefliesRecipeGain(r)), firefliesRecipeName(r)); } return 0;
  }
  if (what == "wav" || what == "move") {
    int r = recipeOf(v[2]); auto p = firefliesDraw(r, uint32_t(std::atoi(v[3]))); std::vector<float> x; FirefliesHeard h; const char *file;
    if (what == "wav") { file = v[5]; if (c > 6) { p.pull = float(std::atof(v[6])); p.breath = 0; } h = firefliesRenderOffline(p, std::atof(v[4]), &x); }
    else { file = v[4]; p.breath = 0; h = firefliesRenderOffline(p, 80, &x, 2, 1, false, 100, 76, [](FirefliesPatch &q, double t) { q.pull = t < 18 ? 0 : t < 42 ? .95f : t < 56 ? 0 : -1; }); }
    wav(file, x); std::printf("%s: %d pulses, %s, %s, %.2f rounds a second; rms %.3f peak %.3f, together %.0f%% apart %.0f%%, %.1f strikes a second\n", firefliesRecipeName(r), p.bodies, pulseNetName(p.net), pulseAgreementName(p.agreement), double(p.speed), double(h.rms), double(h.peak), double(h.together) * 100, double(h.apart) * 100, double(h.strikes)); return 0;
  }
  if (what == "even") {   // the first sound alone against the second alone, in dB, each recipe
    double sum = 0, sq = 0; int n = 0; for (int r = 0; r < firefliesRecipes(); r += 2) { float at[3]; int i = 0; for (float shape : {0.f, .3f, 1.f}) { int k = r; auto p = firefliesDraw(k, 5u + uint32_t(r)); p.shape = shape; p.memory = std::min(p.memory, .5f); at[i++] = float(20 * std::log10(double(firefliesRenderOffline(p, 30, nullptr).rms) + 1e-6)); } std::printf("%-22s %6.1f %6.1f %6.1f\n", firefliesRecipeName(r), double(at[0]), double(at[1]), double(at[2])); sum += at[2] - at[0]; sq += (at[2] - at[0]) * (at[2] - at[0]); ++n; } std::printf("second over first: %.1f dB, spread %.1f\n", sum / n, std::sqrt(sq / n - sum * sum / n / n)); return 0;
  }
  if (what == "gaps") {   // how the strikes of a group lie: chains of three or more, 25 to 83 ms apart, like a strum; and how firmly each grouping stands
    for (int stands = 0; stands <= 4; ++stands) { int strums = 0, hits = 0, n = 0; double order[4]{}, inside = 0; for (int r = 0; r < firefliesRecipes(); ++r) { int k = r; auto p = firefliesDraw(k, 77u + uint32_t(r)); if (stands) { p.stands = stands; p.breath = 0; p.pull = .9f; } if (p.pull < 0) continue; PulseField f; f.reset(p.seed); const auto s = firefliesField(p, false, 100); PulseStrike q[24]; double last = -9; int run = 0; for (int b = 0; b < 30000; ++b) { const int c = f.step(s, .002f, 0, q, 24); for (int i = 0; i < c; ++i) { const double at = (b + double(q[i].at)) * .002, gap = at - last; if (gap < .025) continue; ++hits; run = gap < .083 ? run + 1 : 0; strums += run == 2; last = at; } if (b > 15000 && b % 50 == 0) { float ph[8], m[4]; for (int i = 0; i < p.bodies; ++i) ph[i] = f.phase(i); groupMoments(ph, p.bodies, m, 4); for (int i = 0; i < 4; ++i) order[i] += m[i]; inside += f.whole(); ++n; } } } std::printf("stands %d: %d strums in %d hits; moments %.2f %.2f %.2f %.2f, stands as asked %.2f\n", stands, strums, hits, order[0] / n, order[1] / n, order[2] / n, order[3] / n, inside / n); } return 0;
  }
  if (what == "camps" || what == "shape") {
    int r = recipeOf(v[2]); auto p = firefliesDraw(r, uint32_t(std::atoi(v[3]))); std::vector<float> x; if (what == "camps") { p.breath = 0; p.chords = 0; if (c > 5) p.object = std::atoi(v[5]); if (c > 6) p.shape = float(std::atof(v[6])); }
    const auto h = firefliesRenderOffline(p, what == "camps" ? 48 : 40, &x, 2, 1, false, 100, -1, what == "camps" ? [](FirefliesPatch &q, double t) { q.pull = t < 12 ? 0 : 1; q.stands = t < 24 ? 1 : t < 36 ? 2 : 3; } : [](FirefliesPatch &q, double t) { q.shape = float(int(t / 8)) * .25f; });
    wav(v[4], x); std::printf("%s: %d pulses, %s, shape %.2f; rms %.3f peak %.3f, %.1f strikes a second, sines %d, starved %u, cpu %.2f%%\n", firefliesRecipeName(r), p.bodies, pulseObjectName(p.object), double(p.shape), double(h.rms), double(h.peak), double(h.strikes), h.sines, h.starved, h.cpu * 100); return 0;
  }
  if (what == "states") {   // one system held free, together and apart: three files
    int r = recipeOf(v[2]); const std::string base = v[4]; int k = 0; for (float pull : {0.f, 1.f, -1.f}) { auto p = firefliesDraw(r, uint32_t(std::atoi(v[3]))); p.pull = pull; p.breath = 0; if (pull < 0 && p.agreement > 2) p.agreement = 0; std::vector<float> x; firefliesRenderOffline(p, c > 5 ? std::atof(v[5]) : 26, &x, 2, 1); wav(base + "-" + "ftx"[k++] + ".wav", x); } return 0;
  }
  for (auto &s : firefliesFaults()) std::printf("FAULT %s\n", s.c_str());
  const int part = c > 2 ? std::atoi(v[2]) : 0, parts = c > 3 ? std::atoi(v[3]) : 1; double cpu = 0, most = 0; int all = 0; for (int r = part; r < firefliesRecipes(); r += parts) { for (uint32_t seed : {11u, 12u}) { int k = r; const auto p = firefliesDraw(k, seed * 7919u + uint32_t(r)); const auto h = firefliesRenderOffline(p, 40, nullptr); cpu += h.cpu; most = std::max(most, h.cpu); ++all; std::printf("%-22s n%d %-11s %-9s %.2f/s pull %5.2f rms %5.1f dB peak %5.1f dB quietest s %5.1f bright %.2f tog %3.0f%% apart %3.0f%% %4.1f/s cpu %.2f%%%s\n", firefliesRecipeName(r), p.bodies, pulseNetName(p.net), pulseAgreementName(p.agreement), double(p.speed), double(p.pull), 20 * std::log10(double(h.rms) + 1e-9), 20 * std::log10(double(h.peak) + 1e-9), 20 * std::log10(double(h.quietest) + 1e-9), double(h.bright), double(h.together) * 100, double(h.apart) * 100, double(h.strikes), h.cpu * 100, h.bad ? " BAD" : ""); } }
  std::printf("processor: mean %.2f%% most %.2f%% of one core here\n", cpu / all * 100, most * 100);
}
