// SPDX-License-Identifier: GPL-3.0-or-later
// UNIVERSE: which voices go on being heard. A voice with a cable in its GATE or TRIG waits for it, a VCA for what opens
// it, a knob pulled down by a cable may close: worked out from the patch alone, on the low side, so that what is put in
// cable by cable never silences the rest, and EVOLVE never sends away the last voice there is.
#include "universe.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
namespace amalthea {
namespace {
constexpr float Often = .25f;              // triggers a second, for a voice that waits for them to count as there
struct Look {
  const UniPatch &p; const int n;
  explicit Look(const UniPatch &q) : p(q), n(int(q.mod.size())) {}
  const UniKindDef &def(int k) const { return uniKind(p.mod[size_t(k)].kind); }
  int kind(int k) const { return p.mod[size_t(k)].kind; }
  int knob(int k, const char *name) const { const auto &d = def(k); for (int j = 0; j < d.params; ++j) if (!std::strcmp(d.p[size_t(j)].name, name)) return j; return 0; }
  int jack(int k, const char *name) const { const auto &d = def(k); for (int j = 0; j < d.ins; ++j) if (!std::strcmp(d.in[size_t(j)].name, name)) return j; return -1; }
  bool fed(int k, int in) const { for (auto &q : p.cable) if (q.to == k && q.in == in) return true; return false; }
  // a knob's place with everything that moves it pulling one way
  float place(int k, int j, float way) const { float x = p.mod[size_t(k)].v[size_t(j)]; for (auto &q : p.cable) if (q.to == k && q.in == UniKnob + j) x += way * .4f * std::fabs(q.depth); return std::clamp(x, 0.f, 1.f); }
  float low(int k, const char *name) const { const int j = knob(k, name); return uniValue(def(k).p[size_t(j)], place(k, j, -1)); }
  float high(int k, const char *name) const { const int j = knob(k, name); return uniValue(def(k).p[size_t(j)], place(k, j, 1)); }
  // triggers a second into a jack, and out of one
  float into(int k, int in, int deep) const { float f = 0; for (auto &q : p.cable) if (q.to == k && q.in == in && q.depth > .45f) f = std::max(f, out(q.from, q.out, deep + 1)); return f; }
  float into(int k, const char *name, int deep) const { return into(k, jack(k, name), deep); }
  // started over faster than it gets anywhere?
  bool held(int k, const char *name, float f, int deep) const { const int j = jack(k, name); return j >= 0 && fed(k, j) && deep < 5 && into(k, j, deep + 4) > f * .5f; }
  float out(int k, int o, int deep) const {
    if (deep > 8) return 0;
    switch (kind(k)) {
      case UkDust: return o == 2 ? low(k, "DENSITY") : 0;
      case UkPulses: return o == 2 ? fed(k, jack(k, "HIT")) ? into(k, "HIT", deep) : low(k, "RATE") : 0;
      case UkLfo: return o == 2 && !held(k, "RESET", low(k, "RATE"), deep) ? low(k, "RATE") : 0;
      case UkFunction: return o == 0 ? 0 : fed(k, 0) || low(k, "CYCLE") <= .5f ? into(k, 0, deep) : 1 / (high(k, "RISE") + high(k, "FALL"));
      case UkRandom: return o == 2 ? (fed(k, 0) ? into(k, 0, deep) : low(k, "RATE")) * low(k, "CHANCE") : 0;
      case UkBounce: return o != 0 ? 0 : fed(k, 0) ? into(k, 0, deep) : 1 / (high(k, "HEIGHT") + 1.5f * high(k, "AGAIN"));
      case UkConduct: return o == 3 ? .6f / high(k, "SCENE") : 0;
      case UkClock: { static const float m[] = {1, 2, 4, .25f}; const float f = low(k, "TEMPO") / 60 * m[std::clamp(o, 0, 3)] * (1 - high(k, "SKIP")) * std::exp2(-.8f * high(k, "DRIFT")); return held(k, "RESET", f, deep) ? 0 : f; }
      case UkDivide: { static const char *w[] = {"A", "B", "C", "D"}; const float f = into(k, 0, deep) / std::max(2.f, high(k, w[std::clamp(o, 0, 3)])); return held(k, "RESET", f, deep) ? 0 : f; }
      case UkEuclid: { const float f = into(k, 0, deep), s = std::max(2.f, high(k, "STEPS")); if (held(k, "RESET", f / s, deep)) return 0; const float h = std::min(low(k, "HITS"), s) / s, c = low(k, "CHANCE"); return o == 0 ? f * h * c : o == 1 ? f * (1 - std::min(1.f, high(k, "HITS") / std::max(2.f, low(k, "STEPS")))) : f * c / s; }
      case UkTuring: return o == 1 && low(k, "CHANGE") > .03f ? into(k, 0, deep) * .3f : 0;
      case UkMarbles: return o == 0 ? into(k, 0, deep) * low(k, "BIAS") : o == 1 ? into(k, 0, deep) * (1 - high(k, "BIAS")) : 0;
      case UkSeq: return o == 1 ? into(k, 0, deep) : o == 2 ? into(k, 0, deep) / 8 : 0;
      case UkBurst: return o == 0 ? into(k, 0, deep) * std::min(1.f, low(k, "CHANCE") * std::max(1.f, low(k, "HITS")) * .5f) : o == 2 ? into(k, 0, deep) : 0;
      case UkCoin: return into(k, 0, deep) * (o == 0 ? low(k, "HEADS") : 1 - high(k, "HEADS"));
      default: return 0;                   // (what listens, or compares, may never fire)
    }
  }
  // does a source sound by itself, or is it struck often enough?
  bool sounds(int k) const {
    const auto &d = def(k); const int kd = kind(k); if (d.role != UrSource || kd == UkAttract || kd == UkChaos) return false;   // (a map may settle on one value)
    bool waits = false; float f = 0; for (int j = 0; j < d.ins; ++j) if (d.in[size_t(j)].type == JtGate && fed(k, j)) { waits = true; f = std::max(f, into(k, j, 0)); }
    if (waits && f < (kd == UkGrains ? 1.f : Often)) return false;   // (a grain is short)
    if (kd == UkDust && low(k, "DENSITY") < .6f) return false;
    if (kd == UkPulses && !waits && low(k, "RATE") < .6f) return false;
    if ((kd == UkRings || kd == UkString || kd == UkBody) && !waits && (kd == UkRings || low(k, "BOW") < .3f)) return false;
    if (kd == UkTape && low(k, "SPEED") < .25f && high(k, "SPEED") > -.25f) return false;   // (a tape that may stand still)
    if (kd == UkNoInput && low(k, "GAIN") < .4f) return false;
    if (kd == UkMacro && fed(k, jack(k, "LEVEL"))) return false;
    if (kd == UkFriction && (low(k, "SPEED") < .25f || low(k, "PRESSURE") < .15f)) return false;
    if (kd == UkThroat && (low(k, "EFFORT") < .25f || high(k, "MOUTH") > .7f || fed(k, 0))) return false;   // (fed, it says what it is told)
    for (int j = 0; j < d.params; ++j) if (!std::strcmp(d.p[size_t(j)].name, "LEVEL") && place(k, j, -1) < .2f) return false;
    return true;
  }
  // does something move often enough to open what it is in?
  bool opens(int k, int in) const {
    for (auto &q : p.cable) if (q.to == k && q.in == in && std::fabs(q.depth) > .3f) { const int a = kind(q.from);
      if ((a == UkLfo && q.out < 2 && low(q.from, "RATE") >= Often) || (a == UkRandom && out(q.from, 2, 0) >= Often)) return true;
      if ((a == UkEnv || a == UkFunction) && q.out == 0 && q.depth > 0 && (into(q.from, 0, 0) >= Often || (a == UkFunction && out(q.from, 2, 0) >= Often))) return true; }
    return false;
  }
  // does what comes in at a jack come out again?
  bool through(const UniCable &in) const {
    const int k = in.to, j = in.in; const auto &d = def(k); static const char *const four[] = {"A", "B", "C", "D"}; if (j >= UniKnob || d.in[size_t(j)].type != JtAudio) return false;
    for (int q = 0; q < d.params; ++q) if ((!std::strcmp(d.p[size_t(q)].name, "LEVEL") || !std::strcmp(d.p[size_t(q)].name, "MASTER")) && place(k, q, -1) < .2f) return false;
    switch (kind(k)) {
      case UkVca: { const int cv = j == 0 ? 1 : fed(k, 3) ? 3 : 1; return place(k, 0, -1) >= .2f || (low(k, "DEPTH") > .3f && opens(k, cv)); }
      case UkLpg: return place(k, 0, -1) >= .2f || opens(k, 1) || into(k, 2, 0) >= Often;
      case UkSwitch: { if (into(k, 4, 0) <= 0 && !fed(k, 4)) return j == 0; for (int q = 0; q < int(high(k, "STEPS")); ++q) if (!fed(k, q)) return false; return true; }
      case UkFade: return j == 0 ? (fed(k, 2) ? .8f : high(k, "FADE")) < .85f : (fed(k, 2) ? .2f : low(k, "FADE")) > .15f;
      case UkMixer: case UkStereo: return j > 3 || low(k, four[j]) >= .15f;
      case UkMatrix: return std::max(std::fabs(uniValue(d.p[size_t(j)], p.mod[size_t(k)].v[size_t(j)])), std::fabs(uniValue(d.p[size_t(j + 4)], p.mod[size_t(k)].v[size_t(j + 4)]))) > .15f;
      case UkOffset: return std::fabs(uniValue(d.p[0], p.mod[size_t(k)].v[0])) > .15f;
      case UkVocoder: return false;        // (both sides of it would have to sound)
      case UkRing: return !fed(k, 1) || high(k, "MIX") < .8f;
      case UkClouds: case UkLoop: for (int q = 0; q < d.ins; ++q) if (d.in[size_t(q)].type == JtGate && fed(k, q)) return high(k, "MIX") < .8f; return true;
      case UkWavesets: return j == 0 && (high(k, "MIX") < .8f || int(low(k, "KIND")) != 0 || low(k, "AMOUNT") < .6f);
      case UkSeparate: return in.in == 0 && low(k, "TONES") > .15f && low(k, "ATTACKS") > .1f && low(k, "BREATH") > .1f;
      case UkSpiral: case UkMemory: return j == 0 && high(k, "MIX") < .85f;   // (between one memory and the next there is only what comes in)
      default: { const int r = d.role; return r == UrColour || r == UrSpace || r == UrMix || r == UrOut; }
    }
  }
};
} // namespace
std::vector<uint8_t> uniSteady(const UniPatch &p) {
  const Look l(p); std::vector<uint8_t> to(p.mod.size()), o(p.mod.size()); for (size_t k = 0; k < p.mod.size(); ++k) if (p.mod[k].kind == UkOut) to[k] = p.mod[k].v[0] > .1f;
  std::vector<uint8_t> open(p.cable.size()); for (size_t k = 0; k < p.cable.size(); ++k) { const auto &q = p.cable[k]; open[k] = std::fabs(q.depth) > .1f && uniKind(p.mod[size_t(q.from)].kind).out[size_t(q.out)].type == JtAudio && l.through(q); }
  for (bool more = true; more;) { more = false; for (size_t k = 0; k < p.cable.size(); ++k) { const auto &q = p.cable[k]; if (open[k] && to[size_t(q.to)] && !to[size_t(q.from)]) to[size_t(q.from)] = more = true; } }
  for (int k = 0; k < l.n; ++k) o[size_t(k)] = to[size_t(k)] && l.sounds(k); return o;
}
int uniVoices(const UniPatch &p) { int n = 0; for (uint8_t x : uniSteady(p)) n += x; return n; }
} // namespace amalthea
