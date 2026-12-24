#pragma once
// ATTIC's modulation system (attic_mod.cpp, spec/modulation.md).
#include "attic_internal.hpp"
#include "core.hpp"
#include <climits>
#include <limits>
#include <memory>
#include <random>
#include <vector>
namespace amalthea {
namespace attic {
struct ModSystem {
  struct Inst;
  // One place a parameter is evaluated: its own instance of every modulator wired to it.
  struct Conn { std::unique_ptr<Inst> inst; int wire = 0; };   // the wire's depth read live (MORPH moves it)
  struct View {
    std::vector<Conn> conns;
    uint64_t block = ~0ull;
    float cached = 0;
    // The value this block (evaluated once a block, whoever asks again): wires summed onto the normalised base.
    float eval(ModSystem &, const AtticParamDef &, float baseNorm, bool isBool);
    // The state of the same view in another system, whose wire wireFrom[k] is this one's wire k (-1: a new one).
    void take(View &, const std::vector<int> &wireFrom);
  };
  struct Inst {
    ModSystem &sys;
    int mod;
    uint32_t rng = 0;
    std::vector<View> views;   // one a parameter slot of its modulator
    // AGITATION
    uint32_t phase = 0; bool dir = false, running = true; float jit = 1, from = 0, to = 0;
    // PEAK
    bool prevTrig = false, ok = true; float lastAmp = 0, y = 0, dc = -std::numeric_limits<float>::infinity(); int stage = 0, idx = INT32_MAX;
    // CONTROL
    std::vector<float> buf; long long w = 0; float v = 0, d = 0, y1 = 0, y2 = 0;
    // LFO, STEPS: the phase; FOLLOW: the envelope; STEPS: the step and its glide; CHAOS: the attractor
    double ph = 0; float env = 0; int si = 0; float sy = 0; double cx = 0.1, cy = 0, cz = 20;
    Inst(ModSystem &, int mod, int depth);
    float value();   // this block's output (one tick), or the shared one when not polyadic
    float step();    // run the algorithm one tick
    float param(int slot);
    void init();
    void take(Inst &, const std::vector<int> &wireFrom);
  };
  struct Shared { std::unique_ptr<Inst> inst; bool wanted = false; float out = 0; };

  const AtticPatch *patch = nullptr;
  double fs = 48000;
  float cr = 750;              // ticks a second
  uint64_t block = 0;
  std::vector<Shared> shared;  // a modulator's unison engine
  std::vector<float> lastOut;  // each modulator's latest output, any instance (the screen's)
  float level = 0;             // FOLLOW: the patch's output, the block before (RMS over every channel)
  std::mt19937 seeder{chanceSeed()};

  uint32_t seed();
  void rebuild(const AtticPatch &, double fs);
  void beginBlock();
  View makeView(int processor, int slot);
  // Go on from where another system is (modFrom[m]: its modulator that is this one's m, -1 a new one). The views are
  // the caller's (View::take). Audio thread: nothing allocated.
  void inherit(ModSystem &, const std::vector<int> &modFrom, const std::vector<int> &wireFrom);
};
} // namespace attic
} // namespace amalthea
