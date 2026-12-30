// SPDX-License-Identifier: GPL-3.0-or-later
// Fizmo's controls: what is heard of them, how far the SEQUENCER and the draws take them, how each is written (vault_fizmo.cpp).
enum { SrOff, SrFull, SrLfo, SrNoise, SrSmooth, SrEnv1, SrEnv2, SrEnv3, SrVelocity, SrTouch = 12, SrBend, SrWheel, SrWheelTouch, SrKnobF = 21, SrKnobO };
struct Route { int8_t section, source, amount; };
constexpr Route Routes[] = {{ZsWave, ZwSource, ZwAmount}, {ZsMotion, ZmSource, ZmAmount}, {ZsMotion, ZmVolSource, ZmVolAmount}, {ZsMotion, ZmPanSource, ZmPanAmount}, {ZsFilter, ZfSource, ZfAmount}, {ZsFilter, ZfSource2, ZfAmount2}, {ZsLfo, ZlDepthSource, ZlDepthAmount}, {ZsLfo, ZlRateSource, ZlRateAmount}};
bool routed(const float *v, int o, const Route &r) { return X(v, o, r.section, r.source) != SrOff && X(v, o, r.section, r.amount) != 0 && (r.source != ZmSource || r.section != ZsMotion || X(v, o, ZsMotion, ZmRange) > 0); }
bool moved(const float *v, int o, int source) { for (auto &r : Routes) if (r.section != ZsLfo && X(v, o, r.section, r.source) == source && routed(v, o, r)) return true; return false; }
bool lfoHeard(const float *v, int o) { return X(v, o, ZsMotion, ZmLfo) > 0 || moved(v, o, SrLfo); }
bool lfoDeep(const float *v, int o) { return X(v, o, ZsLfo, ZlDepth) > 0 || routed(v, o, Routes[6]); }
bool idle(const float *v, int k) {
  const auto q = whereOf(k); if (q.osc < 0) { const auto any = [&](auto f) { for (int o = 0; o < FzOscs; ++o) if (fzOn(v, o) && f(o)) return true; return false; };
    switch (q.control) {
      case ZpF: case ZpO: { const int s = q.control == ZpF ? SrKnobF : SrKnobO; return !any([&](int o) { return moved(v, o, s) || (lfoHeard(v, o) && (X(v, o, ZsLfo, ZlDepthSource) == s || X(v, o, ZsLfo, ZlRateSource) == s)); }); }
      case ZpZ: return !any([&](int o) { return X(v, o, ZsFilter, ZfMode) != 6; }); case ZpMix: case ZpEffect: case ZpSetting: return !any([&](int o) { return X(v, o, ZsWave, ZwBus) == 0; }); case ZpTempo: return W(v, ZpClock) == 0 && !any([&](int o) { return X(v, o, ZsLfo, ZlSync) || X(v, o, ZsLfo, ZlNoiseSync); }); default: return false; } }
  if (q.section == ZsWave && (q.control == ZwOn || (q.control == ZwVolume && X(v, q.osc, ZsWave, ZwOn)))) return false; if (!fzOn(v, q.osc)) return true; const int o = q.osc, c = q.control; const auto x = [&](int s, int i) { return X(v, o, s, i); };
  switch (q.section) {
    case ZsWave: return c == ZwAmount ? x(ZsWave, ZwSource) == SrOff : false;
    case ZsMotion: switch (c) { case ZmLfo: return !lfoDeep(v, o); case ZmAmount: case ZmRange: return x(ZsMotion, ZmSource) == SrOff; case ZmVolAmount: return x(ZsMotion, ZmVolSource) == SrOff; case ZmPanAmount: return x(ZsMotion, ZmPanSource) == SrOff; case ZmGlideTime: return !x(ZsMotion, ZmGlide); default: return false; }
    case ZsFilter: if (c == ZfMode) return false; if (x(ZsFilter, ZfMode) == 6) return true; if (c >= ZfCut2 && x(ZsFilter, ZfLink)) return c == ZfReso2; switch (c) { case ZfAmount: return x(ZsFilter, ZfSource) == SrOff; case ZfAmount2: return x(ZsFilter, ZfSource2) == SrOff; case ZfReso: return x(ZsFilter, ZfMode) < 4; case ZfReso2: return true; case ZfBreak: return !x(ZsFilter, ZfTrack); case ZfBreak2: return !x(ZsFilter, ZfTrack2); default: return false; }
    case ZsPitchEnv: return !(x(ZsMotion, ZmEnv) || moved(v, o, SrEnv1) || (lfoHeard(v, o) && (x(ZsLfo, ZlDepthSource) == SrEnv1 || x(ZsLfo, ZlRateSource) == SrEnv1)));
    case ZsFilterEnv: return !((x(ZsFilter, ZfMode) != 6 && (x(ZsFilter, ZfEnv) || x(ZsFilter, ZfEnv2))) || moved(v, o, SrEnv2)); case ZsAmpEnv: return false;
    case ZsLfo: if (c == ZlNoiseRate) return !(moved(v, o, SrNoise) || moved(v, o, SrSmooth)) || x(ZsLfo, ZlNoiseSync); if (c == ZlNoiseSync) return !(moved(v, o, SrNoise) || moved(v, o, SrSmooth)); if (!lfoHeard(v, o)) return true; if (c == ZlDepth) return false; if (!lfoDeep(v, o)) return true; if (c == ZlRate) return x(ZsLfo, ZlSync) != 0; if (c == ZlPhase) return !x(ZsLfo, ZlRestart); if (c == ZlDepthAmount) return x(ZsLfo, ZlDepthSource) == SrOff; if (c == ZlRateAmount) return x(ZsLfo, ZlRateSource) == SrOff; return false;
    default: if (c == ZkRolloffKey || c == ZkRolloffSlope) return !x(ZsKeys, ZkRolloff); return false;
  }
}
bool fixed(const float *, int k) {   // the tuning and what bends it, the keys, and who moves what
  const auto q = whereOf(k); if (q.osc < 0) return q.control == ZpLevel || q.control == ZpClock || q.control == ZpTempo; switch (q.section) { case ZsWave: return q.control == ZwOn || (q.control >= ZwSemi && q.control <= ZwTrack) || q.control == ZwBus || q.control == ZwPlay || q.control == ZwShiftMode; case ZsMotion: return q.control <= ZmRange || q.control >= ZmGlide; case ZsPitchEnv: case ZsKeys: return true; default: return false; }
}
VaultSway sway(int k) {
  if (P(k).steps) return {}; const auto q = whereOf(k);
  if (q.osc < 0) switch (q.control) { case ZpF: case ZpO: return {3, .3f}; case ZpI: return {4, .3f}; case ZpZ: return {4, .16f}; case ZpM: return {3, .25f}; case ZpMix: return {1, .15f}; case ZpReverbMix: return {.5f, .15f}; default: return {}; }
  switch (q.section) {
    case ZsWave: switch (q.control) { case ZwStart: return {1.5f, .25f}; case ZwAmount: return {1, .2f}; case ZwShift: return {.2f, .1f}; case ZwVolume: return {.3f, .06f}; case ZwPan: return {.4f, .2f}; default: return {}; }
    case ZsMotion: return q.control == ZmPanAmount ? VaultSway{.4f, .2f} : VaultSway{}; case ZsFilter: switch (q.control) { case ZfCut: return {1.2f, .15f}; case ZfReso: return {.8f, .2f}; case ZfEnv: return {.8f, .15f}; case ZfAmount: return {.6f, .15f}; case ZfCut2: return {.4f, .15f}; default: return {}; }
    case ZsLfo: return q.control == ZlRate ? VaultSway{.4f, .12f} : q.control == ZlDepth ? VaultSway{.4f, .15f} : VaultSway{}; default: return {};
  }
}
// The SEQUENCER's MODULATION: a short list, of what gives a sound its movement and leaves it what it is. Never a pitch, an attack, a level, or what is not heard.
VaultSway modulate(const float *v, int k) {
  if (k == VaultSeqTouch) { for (int o = 0; o < FzOscs; ++o) if (fzOn(v, o) && (moved(v, o, SrTouch) || moved(v, o, SrWheelTouch))) return {1, .5f}; return {}; }
  if (P(k).steps || idle(v, k)) return {}; const auto q = whereOf(k); const float x = v[k];
  if (q.osc < 0) switch (q.control) { case ZpF: case ZpO: return {2.5f, .18f}; case ZpI: return {4, .2f}; case ZpZ: return {3.5f, .09f}; case ZpM: return {2.5f, .14f}; case ZpMix: return x > .05f ? VaultSway{.7f, .1f} : VaultSway{}; default: return {}; }
  for (int o = 0; o < q.osc; ++o) if (fzOn(v, o) && q.osc % 2 && o == q.osc - 1 && X(v, o, ZsWave, ZwWave) == X(v, q.osc, ZsWave, ZwWave)) return {};   // (a pair is moved by its first)
  switch (q.section) {
    case ZsWave: switch (q.control) { case ZwStart: return {1, .16f}; case ZwAmount: return {.7f, .12f}; case ZwPan: return {.3f, .14f}; default: return {}; }
    case ZsMotion: return q.control == ZmPanAmount ? VaultSway{.3f, .14f} : VaultSway{}; case ZsFilter: switch (q.control) { case ZfCut: return {.8f, std::min(.09f, .04f + .2f * x)}; case ZfReso: return {.4f, .12f}; case ZfEnv: return x > .05f ? VaultSway{.5f, .08f} : VaultSway{}; case ZfAmount: return {.4f, .08f}; default: return {}; }
    case ZsLfo: return q.control == ZlRate && x > .1f ? VaultSway{.25f, .07f} : q.control == ZlDepth && x > .08f ? VaultSway{.25f, .1f} : VaultSway{}; default: return {};
  }
}
// A new tone out of several. An oscillator is its wave with how it moves through it, its filter with that envelope, its LFO: each comes over whole. How it is tuned,
// where it lies on the keyboard and how it begins and ends stay.
void cross(float *v, const VaultParents &p) {
  auto part = [&](int to, const float *o, int from, int section) { for (int c = 0; c < FzCounts[section]; ++c) if (!fixed(v, fzAt(to, section, c))) v[fzAt(to, section, c)] = o[fzAt(from, section, c)]; };
  auto pick = [&](const float *o) { int n = 0, which[FzOscs]; for (int i = 0; i < FzOscs; ++i) if (fzOn(o, i)) which[n++] = i; return n ? which[std::min(n - 1, int(p.chance() * float(n)))] : -1; }; int have = 0; for (int o = 0; o < FzOscs; ++o) have += fzOn(v, o);
  for (int s = 0; s < FzOscs; ++s) if (fzOn(v, s)) {
    if (p.chance() < .4f) { const float *o = p.other(p.chance() < .6f); if (const int t = pick(o); t >= 0) { const float vol = v[fzAt(s, ZsWave, ZwVolume)], pan = v[fzAt(s, ZsWave, ZwPan)]; part(s, o, t, ZsWave); v[fzAt(s, ZsWave, ZwVolume)] = vol; v[fzAt(s, ZsWave, ZwPan)] = pan; } }
    if (p.chance() < .35f) { const float *o = p.other(p.chance() < .5f); if (const int t = pick(o); t >= 0) { part(s, o, t, ZsFilter); part(s, o, t, ZsFilterEnv); } }
    if (p.chance() < .3f) { const float *o = p.other(p.chance() < .5f); if (const int t = pick(o); t >= 0) part(s, o, t, ZsLfo); }
  }
  if (have && have <= 3 && p.chance() < .5f) for (int s = 1; s < FzOscs; ++s) if (!fzOn(v, s)) {   // a layer from elsewhere, if it is in tune by octaves and for the whole keyboard
    const float *o = p.other(p.chance() < .5f); const int t = pick(o); if (t < 0 || X(o, t, ZsWave, ZwSemi) % 12 || std::abs(X(o, t, ZsWave, ZwFine)) > 24 || X(o, t, ZsWave, ZwTrack) != 17 || X(o, t, ZsKeys, ZkLow) > 36 || X(o, t, ZsKeys, ZkHigh) < 84 || X(o, t, ZsKeys, ZkVelLow) > 1) break;
    std::copy(o + fzOsc(t, 0), o + fzOsc(t, 0) + FzOscControls, v + fzOsc(s, 0)); break;
  }
  if (p.chance() < .35f) { const float *o = p.other(p.chance() < .4f); for (int k : {int(ZpEffect), int(ZpSetting), int(ZpMix)}) v[k] = o[k]; }
}
float rise(const float *v) {   // seconds until the first of its oscillators is there
  float first = 99; for (int o = 0; o < FzOscs; ++o) if (fzOn(v, o)) { const auto x = [&](int c) { return X(v, o, ZsAmpEnv, c); }; float t = 0; const int top = std::max({x(ZeL1), x(ZeL2), x(ZeL3), x(ZeSustain)}); for (int i = 0; i < 4; ++i) { const int to = i < 3 ? x(ZeL1 + 2 * i) : x(ZeSustain); t += x(ZeT1 + 2 * i) ? fzSeconds(x(ZeT1 + 2 * i)) : 0; if (to >= top - 20) break; } first = std::min(first, t); } return first > 90 || first < .12f ? 0 : first;
}
std::string number(const char *f, double x) { char b[24]; std::snprintf(b, sizeof b, f, x); return b; }
std::string note(int n) { static const char *const name[] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"}; return std::string(name[n % 12]) + std::to_string(n / 12 - 1); }
std::string text(const VaultPatch &p, int k) {
  if (P(k).steps) return ""; const float *v = p.v.data(); const auto q = whereOf(k); const int x = W(v, k); const auto both = [&] { return x ? number("%+.0f", x) : std::string("0"); };
  if (q.osc < 0) switch (q.control) { case ZpVolume: return ""; case ZpI: case ZpZ: return both(); case ZpSetting: { const int e = W(v, ZpEffect), n = fzSettings(e); return std::to_string(std::min(x + 1, n)) + " / " + std::to_string(n); } case ZpTempo: return std::to_string(x) + " BPM"; case ZpLevel: return x ? number("%+.1f dB", x * .5) : "0 dB"; default: return std::to_string(x); }
  switch (q.section) {
    case ZsWave: if (q.control == ZwPan) return x ? (x < 0 ? "L" : "R") + std::to_string(std::abs(x)) : "CENTER"; if (q.control == ZwVolume) return x <= -72 ? "OFF" : x ? number("%+.0f dB", x) : "0 dB"; break;
    case ZsFilter: if (q.control == ZfBreak || q.control == ZfBreak2) return note(x); break;
    case ZsPitchEnv: case ZsFilterEnv: case ZsAmpEnv: if (q.control == ZeRelease || (q.control <= ZeT4 && q.control % 2 == 0)) { const float s = x ? fzSeconds(x) : 0; return s < 1 ? number("%.0f ms", s * 1000) : number(s < 10 ? "%.1f s" : "%.0f s", s); } break;
    case ZsKeys: if (q.control == ZkLow || q.control == ZkHigh || q.control == ZkRolloffKey) return note(x); break; default: break;
  }
  return P(k).unit == VuBipolar ? both() : std::to_string(x);
}
