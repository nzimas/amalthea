// GRANOLA's CPU on the device: six tracks with random clouds (X's draws), BODY on half of them,
// LFOs on all, then six MANGLER tracks at their heaviest, rendered in 256-frame blocks. Prints the mean and worst block against the 5.8 ms
// deadline. Run on the Brick: benchmark_granola [seconds]
#include "granola.hpp"
#include "granola_ballsy.hpp"
#include "granola_dsp.hpp"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <string>
#include <vector>
#ifdef __linux__
#include <pthread.h>
#endif
using namespace amalthea;
int main(int argc, char **argv) {
  const double seconds = argc > 1 ? std::atof(argv[1]) : 20;
#ifdef __linux__
  sched_param priority{};priority.sched_priority = 12;   // as the app's audio thread
  if (pthread_setschedparam(pthread_self(), SCHED_FIFO, &priority)) std::printf("(no realtime priority)\n");
#endif
  std::vector<float> src(44100 * 30 * 2);
  uint32_t n = 1;
  for (size_t i = 0; i < src.size() / 2; ++i) {
    n = n * 1664525u + 1013904223u;
    float v = float(.3 * std::sin(i * .0314) + .2 * std::sin(i * .0471) + .1 * (int32_t(n) >> 8) / 8388608.0);
    src[i * 2] = v; src[i * 2 + 1] = v * .9f;
  }
  auto sample = granolaFromFrames(src, 44100, "BENCH");
  GranolaAudio a;a.activate(true);
  GranolaState st;st.playAll(true);
  std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};
  uint32_t seed = 12345;
  for (int k = 0; k < GranolaTracks; ++k) {
    samples[size_t(k)] = sample;
    granolaRandomize(st.track[size_t(k)], seed);
    granolaRandomizeLfos(st.track[size_t(k)], seed);
    st.track[size_t(k)].value[GBody] = k % 2 ? .6f : 0.f;
    st.track[size_t(k)].value[GHarmony] = .4f;
  }
  // The worst case X can draw: long grains, as dense as its bound allows.
  for (int k = 0; k < 2; ++k) { st.track[size_t(k)].value[GSize] = .88f; st.track[size_t(k)].value[GDensity] = .9f; }
  auto measure = [&](GranolaAudio &a, const char *name) {
    std::vector<float> out(256 * 2);
    const int blocks = int(seconds * 44100 / 256);
    double total = 0, worst = 0;std::vector<double> all;
    for (int b = 0; b < blocks; ++b) {
      auto t0 = std::chrono::steady_clock::now();
      a.render(out.data(), 256);
      double us = std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t0).count();
      if (b > 50) { total += us; worst = std::max(worst, us); all.push_back(us); }
    }
    std::sort(all.begin(), all.end());
    auto at = [&](double q) { return all.empty() ? 0.0 : all[size_t(q * double(all.size() - 1))]; };
    std::printf("%s: mean %.0f us, 99%% %.0f us, 99.9%% %.0f us, worst %.0f us per 256-frame block (deadline 5805 us)\n", name, total / std::max(1, blocks - 51), at(.99), at(.999), worst);
  };
  a.submit(st, samples);
  measure(a, "granola");
  // MANGLER's worst case on every track: three voices, thick glitches, CRUSH and the ECHO (TRANSVERB).
  GranolaAudio m;m.activate(true);
  for (int k = 0; k < GranolaTracks; ++k) {
    auto &t = st.track[size_t(k)];t.mangler = true;granolaRandomizeMangler(t, seed);
    t.at(MgVoices) = 1;t.at(MgGlitch) = .9f;t.at(MgSplice) = .8f;t.at(MgEcho) = .7f;t.at(MgCrush) = .4f;t.at(MgLength) = .3f + .1f * k;
  }
  m.submit(st, samples);
  measure(m, "mangler");
  // BALLSY's worst case on every track: eight fast balls, every hit a chord with its echoes, each track's SYNTH
  // played live (each engine across all six tracks, then the six together).
  for (int engine = -1; engine < GranolaSynthEngines; ++engine) {
    GranolaAudio b;b.activate(true);
    std::array<std::shared_ptr<GranolaInstrument>, GranolaTracks> inst{};
    for (int k = 0; k < GranolaTracks; ++k) {
      auto &t = st.track[size_t(k)];t.mangler = false;t.synth = true;t.ballsy = true;t.ballsySeed = uint32_t(k + 1);
      granolaSetSynthEngine(t.syn, engine < 0 ? k % GranolaSynthEngines : engine);granolaDrawSynthSound(t.syn, k, uint32_t(k + 7));
      t.at(ByBalls) = 1;t.at(BySpeed) = .85f;t.at(ByEcho) = 1;t.at(ByHarmony) = 1;t.at(ByScatter) = .3f;t.at(ByChaos) = .5f;t.at(ByLength) = .7f;
      std::vector<GranolaNote> steps;int ticks = 0;float level = 1;
      samples[size_t(k)] = granolaRenderSynth(t.syn, st.root, st.scale, steps, ticks, &level);
      inst[size_t(k)] = GranolaInstrument::make(t.syn, st.root, level);
    }
    b.submit(st, samples, inst);
    measure(b, engine < 0 ? "ballsy (six engines)" : (std::string("ballsy ") + granolaSynthEngineName(engine)).c_str());
  }
  // FUGITIVE's worst case on every track: four heads at their fastest over a long subject, every ornament often,
  // each track's SYNTH played live (each engine across all six tracks, then the six together).
  for (int engine = -1; engine < GranolaSynthEngines; ++engine) {
    GranolaAudio f;f.activate(true);
    std::array<std::shared_ptr<GranolaInstrument>, GranolaTracks> inst{};
    for (int k = 0; k < GranolaTracks; ++k) {
      auto &t = st.track[size_t(k)];t.ballsy = false;t.fugitive = true;uint32_t fs = uint32_t(k + 21);granolaRandomizeFugitive(t, fs);
      granolaSetSynthEngine(t.syn, engine < 0 ? k % GranolaSynthEngines : engine);granolaDrawSynthSound(t.syn, k, uint32_t(k + 7));
      t.fugSubject[FgHeads - FgHead] = 1;t.fugSubject[FgRate - FgHead] = granolaFugitiveValue(3, FugitiveRates);t.fugSubject[FgChord - FgHead] = granolaFugitiveValue(2, FugitiveChords);
      t.fugSubject[FgPattern - FgHead] = granolaFugitiveValue(2, FugitivePatterns);t.fugSubject[FgSpan - FgHead] = 1;t.fugSubject[FgGate - FgHead] = 1;
      for (auto &h : t.fugHead) { h[FgSpeed - FgDirection] = granolaFugitiveValue(5 + (&h - &t.fugHead[0]) % 3, FugitiveSpeeds);
        h[FgRatchet - FgDirection] = h[FgOrnament - FgDirection] = h[FgEcho - FgDirection] = h[FgLoop - FgDirection] = .8f; }
      std::vector<GranolaNote> steps;int ticks = 0;float level = 1;
      samples[size_t(k)] = granolaRenderSynth(t.syn, st.root, st.scale, steps, ticks, &level);
      inst[size_t(k)] = GranolaInstrument::make(t.syn, st.root, level);
    }
    f.submit(st, samples, inst);
    measure(f, engine < 0 ? "fugitive (six engines)" : (std::string("fugitive ") + granolaSynthEngineName(engine)).c_str());
  }
  for (auto &t : st.track) t.fugitive = false;
  // LILLIPUT on every track: drawn patches with LFOs on the macros, then the heaviest one can be: all eight channels
  // sounding, every slot a six-band RESONATOR, the output's a DIFFUSER.
  for (int heavy = 0; heavy < 2; ++heavy) {
    GranolaAudio l;l.activate(true);
    for (int k = 0; k < GranolaTracks; ++k) {
      auto &t = st.track[size_t(k)];t.synth = false;t.ballsy = false;t.lilliput = true;
      granolaLilDraw(t, uint32_t(100 + k), heavy ? 24 : k * 4);granolaRandomizeLfos(t, seed);
      if (heavy) {
        for (int c = 0; c < LIL_NCH; ++c) { auto &q = t.lil.ch[c];if (!q.level) q.level = 500;q.send1 = 600;q.noise = 500; }
        for (int s2 = 0; s2 < LIL_NSLOT; ++s2) { auto &sl = t.lil.slot[s2];sl.fx = 7;sl.p1 = int16_t(s2 * 3);sl.p2 = 0;sl.in = s2 == LIL_SLOT_OUT ? LIL_FI_INS : LIL_FI_INS;sl.pres = 800;sl.bypass = 0; }
        t.lil.slot[LIL_SLOT_OUT].fx = 13;
      }
    }
    l.submit(st, {}, {});
    measure(l, heavy ? "lilliput (heaviest)" : "lilliput");
  }
  // WEASEL on every track: drawn patches (each recipe in turn) reading the sample, LFOs on the macros; then the
  // heaviest: four heads reading at speed, the folder at its hardest, every resonator and the smear and the orbit.
  for (int heavy = 0; heavy < 2; ++heavy) {
    GranolaAudio w;w.activate(true);
    for (int k = 0; k < GranolaTracks; ++k) {
      auto &t = st.track[size_t(k)];t.synth = false;t.ballsy = false;t.lilliput = false;t.weasel = true;
      granolaWslDraw(t, uint32_t(300 + k), (k * 7) % wsl_families());granolaRandomizeLfos(t, seed);
      if (heavy) {
        auto &v = t.wsl.v;v[WP_HEADS] = WSL_HEADS - 1;v[WP_RLEVEL] = 600;v[WP_SPEED] = 900;v[WP_FOLDER] = WF_BUCHLA;v[WP_TIMBRE] = 900;
        v[WP_FM] = 700;v[WP_RESON] = 600;v[WP_SMEAR] = 800;v[WP_DEPTH] = 800;v[WP_G1MODE] = WG_BOTH;v[WP_G2MODE] = WG_BOTH;v[WP_BALANCE] = 500;
        v[WP_TAPE] = k % 2 ? WT_SELF : WT_SAMPLE;v[WP_RECORD] = 500;
      }
    }
    w.submit(st, samples, {});
    measure(w, heavy ? "weasel (heaviest)" : "weasel");
  }
  for (auto &t : st.track) t.weasel = false;
  // HOLOS on every track: drawn synthesizers (a recipe each), LFOs on the macros; then the six costliest of sixty
  // draws (each rack timed alone first), one on every track.
  struct Cost { double us; uint32_t seed; int recipe; };
  std::vector<Cost> costs;
  for (int r = 0; r < holosRecipes(); ++r)
    for (int k = 0; k < 2; ++k) {
      HolosPatch p;const uint32_t sd = uint32_t(500 + r * 11 + k);holosDraw(p, sd, r);
      auto rack = HolosRack::make(p, 0, 0, 1);HolosCtx c;c.running = true;c.trim = 1;
      std::vector<float> o(512);double total = 0;
      for (int b = 0; b < 44100 / 256; ++b) {
        auto t0 = std::chrono::steady_clock::now();rack->render(p, c, o.data(), 256);
        if (b > 20) total += std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t0).count();
      }
      costs.push_back({total / (44100 / 256 - 21), sd, r});
    }
  std::sort(costs.begin(), costs.end(), [](const Cost &a, const Cost &b) { return a.us > b.us; });
  std::printf("holos racks alone: costliest %.0f us (%s), %.0f, %.0f; cheapest %.0f us per block\n", costs[0].us, holosRecipeName(costs[0].recipe), costs[1].us, costs[2].us, costs.back().us);
  for (int heavy = 0; heavy < 2; ++heavy) {
    GranolaAudio h;h.activate(true);
    std::array<std::shared_ptr<HolosRack>, GranolaTracks> racks{};
    for (int k = 0; k < GranolaTracks; ++k) {
      auto &t = st.track[size_t(k)];t.synth = false;t.ballsy = false;t.lilliput = false;t.weasel = false;t.holos = true;
      if (heavy) granolaHolDraw(t, costs[size_t(k)].seed, costs[size_t(k)].recipe);
      else granolaHolDraw(t, uint32_t(700 + k), (k * 5) % holosRecipes());
      granolaRandomizeLfos(t, seed);
      racks[size_t(k)] = HolosRack::make(t.hol, st.root, st.scale, uint64_t(k + 1));
    }
    h.submit(st, {}, {}, racks);
    measure(h, heavy ? "holos (six costliest)" : "holos");
  }
  return 0;
}
