// phase_check: PHASE (one unit, stereo) against the PhaseThree reference (~/tools/ph3_re/impl, bit-exact with the
// plug-in): the same input and settings, 64-sample blocks. Exit 0: identical, sample for sample.
//   clang++ -std=c++17 -O2 -ffp-contract=off -I src -I ~/tools/ph3_re/impl tools/phase_check.cpp src/attic_phase_dsp.cpp \
//     src/attic_params.cpp ~/tools/ph3_re/impl/phase3.cpp -o /tmp/phase_check
//   [RATE=48000] [NOISE=1] [PRESET=k] /tmp/phase_check SECONDS ["AU id=value" ...]   (AU values, as p3_render takes them)
// The reference is born, loads PRESET (or takes the values, in PhaseThree's own order), then is prepared: PHASE gets the
// same native values.
#include "phase3.hpp"
#include "attic_internal.hpp"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
using namespace amalthea; using namespace amalthea::attic;
struct Src : ParamSource {
  AtticProcessor p;
  float value(int s, int) override { return p.v[size_t(s)]; }
  bool on(int s, int u) override { return value(s, u) >= 0.5f; }
};
static const char *ids[18] = {"gen1_rate_", "gen1_ctrl", "gen1_shape", "gen2_rate_", "gen2_shape", "a_active", "a_stages", "depth_a_",
                              "a_feedback", "a_sweep", "b_active", "b_stages", "b_input", "depth_b_", "b_feedback", "b_sweep", "b_dir", "mod"};
int main(int argc, char **argv) {
  const double rate = getenv("RATE") ? atof(getenv("RATE")) : 48000, secs = argc > 1 ? atof(argv[1]) : 4;
  PhaseThree r;
  if (getenv("PRESET")) r.loadPreset(atoi(getenv("PRESET")));
  std::map<int, float> au;
  for (int a = 2; a < argc; ++a) { const char *eq = strchr(argv[a], '='); au[PhaseThree::paramIndex(std::string(argv[a], eq - argv[a]))] = atof(eq + 1); }
  static const int lex[18] = {0, 1, 10, 11, 12, 13, 14, 15, 16, 17, 2, 3, 4, 5, 6, 7, 8, 9};
  for (int id : lex) if (au.count(id)) r.setParam(std::to_string(id), au[id]);
  r.prepare(rate);
  Src s; s.p = atticDefaultProcessor(AkPhase);
  const auto &d = atticKind(AkPhase);
  for (int i = 0; i < 18; ++i) s.p.v[size_t(atticSlot(d, atticParamIndex(d, ids[i]), 0))] = r.nativeValue(i);
  auto m = makePhase(); m->prepare(rate, 2);
  srand(7);
  const int N = int(secs * rate);
  double worst = 0; long first = -1; float peak = 0, inPeak = 0;
  for (int at = 0; at < N; at += 64) {
    float l[64], rr[64], l2[64], r2[64];
    for (int i = 0; i < 64; ++i) {
      const double t = (at + i) / rate;
      const float x = getenv("NOISE") ? (rand() / float(RAND_MAX) * 2 - 1) * .5f : float(0.4 * std::sin(2 * M_PI * 110 * t) + 0.2 * std::sin(2 * M_PI * 1650 * t));
      l[i] = l2[i] = x; rr[i] = r2[i] = getenv("NOISE") ? (rand() / float(RAND_MAX) * 2 - 1) * .5f : x * 0.8f;
      inPeak = std::max(inPeak, std::fabs(x));
    }
    float *io[2] = {l, rr}; r.process(io, 2, 64);
    Bus b; b.channels = 2; b.n = 64; b.ch[0] = l2; b.ch[1] = r2; m->block(s, b);
    for (int i = 0; i < 64; ++i) {
      const double e = std::max(std::fabs(l[i] - l2[i]), std::fabs(rr[i] - r2[i]));
      if (e > 0 && first < 0) first = at + i;
      worst = std::max(worst, e); peak = std::max(peak, std::fabs(l[i]));
    }
  }
  printf("peak %.3f  worst diff %.3g  first diff at %ld\n", peak, worst, first);
  return worst > 0;
}
