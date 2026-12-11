// clone_check: CLONE (one repeater, stereo) against the Replicant 3 reference (~/tools/rep_re/impl, bit-exact with the
// plug-in): the same input, settings, seed and tempo, 64-sample blocks. Exit 0: identical, sample for sample.
//   clang++ -std=c++17 -O2 -ffp-contract=off -I src -I ~/tools/rep_re/impl tools/clone_check.cpp src/attic_clone_dsp.cpp \
//     src/attic_params.cpp ~/tools/rep_re/impl/replicant.cpp -o /tmp/clone_check
//   BPM=120 SEED=7 [NOISE=1] /tmp/clone_check SECONDS ["AU Name=value" ...]   (AU values, as rep_render takes them)
// The factory presets: every one in ~/tools/rep_re/presets_exact.tsv matched (build 176).
#define private public
#include "replicant.hpp"
#undef private
#include "attic_internal.hpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
using namespace amalthea; using namespace amalthea::attic;
struct Src : ParamSource {
  AtticProcessor p; const AtticKindDef *d;
  float value(int s, int) override {
    for (int i = 0; i < d->count; ++i) for (int u = 0; u < ((d->params[i].flags & ApfUnit) ? d->units : 1); ++u)
      if (atticSlot(*d, i, u) == s) return p.v[size_t(s)];
    return 0;
  }
  bool on(int s, int u) override { return value(s, u) >= 0.5f; }
};
static const char *M[][2] = {
  {"size_","Loop Size"},{"size_random_","Size Random"},{"ignore_trigger","Ignore Trigger"},{"repeats_","Loop Repeats"},
  {"repeats_random_","Repeats Random"},{"dir_random_","Dir Random"},{"dir_scatter","Dir Scatter"},{"size_mode_","Size Mode"},
  {"stutter_chance","Effector: Stutter"},{"delay_chance","Effector: Delay"},{"redukt_chance","Effector: Redukt"},{"ring_chance","Effector: Ringmod"},
  {"stutter_length","Stutter Length"},{"stutter_pitch","Stutter Pitch"},{"stutter_division","Stutter Division"},
  {"delay_time","Delay Time"},{"delay_color","Delay Color"},{"delay_feedback","Delay Feedback"},{"delay_level","Delay Level"},
  {"redukt_rate","Redukt Samples"},{"redukt_bits","Redukt Bits"},{"lp_freq","Filter LP Freq"},{"lp_res","Filter LP Res"},
  {"hp_freq","Filter HP Freq"},{"hp_res","Filter HP Res"},{"filter_static","Filter Static"},{"ring_freq","Ringmod Freq"},
  {"ring_amount","Ringmod Amount"},{"pan_","Pan Position"},{"pan_speed_","Pan Speed"},{"pan_width","Pan Width"},
  {"pan_wrap","Pan Wrap"},{"gain_","Effect Level"},{"repeat_decay","Effect Decay"},{"mode","Effect Mode"},{"divisions_","Seq Divisions"},
  {"selected_","Seq Selected"},{"seq_random_","Seq Random"},{"attack","Env Attack"},{"hold","Env Hold"},{"release","Env Release"},
};
int main(int argc, char **argv) {
  const double bpm = getenv("BPM") ? atof(getenv("BPM")) : 120, secs = argc > 1 ? atof(argv[1]) : 6;
  const uint64_t seed = getenv("SEED") ? strtoull(getenv("SEED"), 0, 0) : 12345;
  Replicant r; r.setRandomState(seed);
  std::map<std::string, float> au;
  for (int a = 2; a < argc; ++a) { const char *eq = strchr(argv[a], '='); au[std::string(argv[a], eq - argv[a])] = atof(eq + 1); }
  for (auto &[k, v] : au) if (!r.setParam(k, v)) { fprintf(stderr, "no %s\n", k.c_str()); return 1; }
  r.prepare(48000);
  r.setTempo(bpm);
  Src s; s.d = &atticKind(AkClone); s.p = atticDefaultProcessor(AkClone); s.bpm = float(bpm);
  const auto &d = *s.d;
  // every control as the reference holds it now (birth or set): AU -> native
  for (auto &m : M) {
    const int i = atticParamIndex(d, m[0]); if (i < 0) { fprintf(stderr, "no CLONE id %s\n", m[0]); return 2; } const auto &P = d.params[i];
    (void)P; s.p.v[size_t(atticSlot(d, i, 0))] = r.last_[Replicant::paramIndex(m[1])];   // (the value the plug-in's handler got)
  }
  {   // (the plug-in keeps the delay time it had before prepare: the one in use)
    int t = 0; for (int k = 0; k < 13; ++k) if (r.dFracCur_ == (float[]){0.015625f, 0.03125f, 0.041666668f, 0.0625f, 0.083333336f, 0.09375f, 0.125f, 0.16666667f, 0.1875f, 0.25f, 0.33333334f, 0.375f, 0.5f}[k]) t = k;
    s.p.v[size_t(atticSlot(d, atticParamIndex(d, "delay_time"), 0))] = float(t);
  }
  for (int k = 0; k < 16; ++k) s.p.v[size_t(atticSlot(d, atticParamIndex(d, ("step" + std::to_string(k + 1) + "_").c_str()), 0))] = r.getParam("Seq Trigger " + std::to_string(k + 1));
  atticCloneSeed(seed);
  auto m = makeClone(); m->prepare(48000, 2); m->configure(s.p);
  srand(7);
  const int N = int(secs * 48000);
  double worst = 0, sum = 0; long first = -1; float peak = 0;
  for (int at = 0; at < N; at += 64) {
    float l[64], rr[64], l2[64], r2[64];
    for (int i = 0; i < 64; ++i) {
      const double t = (at + i) / 48000.0;
      const float x = getenv("NOISE") ? (rand() / float(RAND_MAX) * 2 - 1) * .5f : float(0.5 * sin(2 * M_PI * 220 * t) * (fmod(t, 0.5) < 0.25 ? 1 : 0.3));
      l[i] = l2[i] = x; rr[i] = r2[i] = x * 0.7f;
    }
    float *io[2] = {l, rr}; r.process(io, 2, 64);
    Bus b; b.channels = 2; b.n = 64; b.ch[0] = l2; b.ch[1] = r2; m->block(s, b);
    for (int i = 0; i < 64; ++i) {
      const double e = std::max(fabs(l[i] - l2[i]), fabs(rr[i] - r2[i]));
      if (e > 0 && first < 0) first = at + i;
      if (getenv("DUMP") && at + i >= atoi(getenv("DUMP")) && at + i < atoi(getenv("DUMP")) + 12) printf("%d %.9g %.9g | %.9g %.9g\n", at + i, l[i], l2[i], rr[i], r2[i]);
      worst = std::max(worst, e); sum += e; peak = std::max(peak, fabsf(l[i]));
    }
  }
  printf("peak %.3f  worst diff %.3g  mean %.3g  first diff at %ld (%.3f s)\n", peak, worst, sum / N, first, first / 48000.0);
  return worst > 0;
}
