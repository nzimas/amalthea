// SPDX-License-Identifier: GPL-3.0-or-later
// The JD-990's controls: what is heard of them, how far the SEQUENCER and the draws take them, how each is written (vault_jd990.cpp).
enum { DsPitch, DsCutoff, DsReso, DsLevel, DsPitch1, DsPitch2, DsFilter1, DsFilter2, DsLevel1, DsLevel2, DsRate1, DsRate2 };
enum { SrWheel, SrTouch };
float jdDelay(int x) { return x <= 100 ? .01f * float(x) : x <= 120 ? 1.1f + .1f * float(x - 101) : x <= 125 ? 3.2f + .2f * float(x - 121) : 4.5f + .5f * float(x - 126); }   // a tone's delay, in seconds
int A(const float *v, int c) { return W(v, jdAt(-1, JsEffectsA, c)); }
int B(const float *v, int c) { return W(v, jdAt(-1, JsEffectsB, c)); }
int L(const float *v, int c) { return W(v, jdAt(-1, JsPlay, c)); }
bool routed(const float *v, int t, int dest, int source = -1) {   // one of its eight routes goes there, some way
  for (int s : {JsControl1, JsControl2}) if (source < 0 || L(v, s == JsControl1 ? JpSource1 : JpSource2) == source) for (int c = JcDest1; c < JdControlControls; c += 2) if (X(v, t, s, c) == dest && X(v, t, s, c + 1) != 50) return true; return false;
}
bool lfoHeard(const float *v, int t, int s) { const int n = s - JsLfo1; for (int c : {JlPitch, JlFilter, JlLevel}) if (X(v, t, s, c) != 50) return true; return routed(v, t, DsPitch1 + n) || routed(v, t, DsFilter1 + n) || routed(v, t, DsLevel1 + n); }
int pairOf(const float *v, int t) { return jdOn(v, t & 2) && jdOn(v, (t & 2) + 1) ? L(v, t < 2 ? JpPairAB : JpPairCD) : 0; }
bool level(const float *v, int t) { return pairOf(v, t) != 1 || t % 2; }   // (in series: the first one's amplifier is passed by)
bool fxRoute(const float *v, int dest) { return (B(v, JbDest1) == dest && B(v, JbAmount1) != 50) || (B(v, JbDest2) == dest && B(v, JbAmount2) != 50); }
bool idle(const float *v, int k) {
  const auto q = jdWhere(k); const int c = q.control, t = q.tone;
  if (q.section == JsPlay) switch (c) {
    case JpLowFreq: return L(v, JpLowGain) == 15; case JpMidFreq: case JpMidQ: return L(v, JpMidGain) == 15; case JpHighFreq: return L(v, JpHighGain) == 15; case JpPairAB: return !(jdOn(v, 0) && jdOn(v, 1)); case JpPairCD: return !(jdOn(v, 2) && jdOn(v, 3));
    case JpGlideMode: case JpGlideType: case JpGlideTime: return !L(v, JpGlide); case JpLegato: case JpSync: return !L(v, JpSolo); case JpPriority: return L(v, JpSolo) != 0; default: return false; }
  if (q.section == JsEffectsA) {
    if (c == JaOrder) return A(v, JaDist) + A(v, JaPhaser) + A(v, JaSpectrum) + A(v, JaEnhancer) < 2; if (c <= JaEnhancer) return false; if (c <= JaDistLevel) return !A(v, JaDist); if (c <= JaPhaserMix) return !A(v, JaPhaser) || (c != JaPhaserMix && !A(v, JaPhaserMix) && !fxRoute(v, 6)); if (c <= JaWidth) return !A(v, JaSpectrum); return !A(v, JaEnhancer); }
  if (q.section == JsEffectsB) {
    if (c == JbDest1) return B(v, JbAmount1) == 50; if (c == JbDest2) return B(v, JbAmount2) == 50; if (c >= JbSource1) return false; const int on = B(v, JbChorus) + B(v, JbDelay) + B(v, JbReverb); if (c == JbBalance || (c >= JbChorus && c <= JbReverb)) return c == JbBalance && !on; if (!B(v, JbBalance) && !fxRoute(v, 0)) return true; if (c == JbOrder) return on < 2;
    if (c <= JbChorusLevel) return !B(v, JbChorus) || (c != JbChorusLevel && !B(v, JbChorusLevel) && !fxRoute(v, 10)); if (c <= JbBack) return !B(v, JbDelay) || (c == JbCentre && !B(v, JbCentreLevel)) || (c == JbLeft && !B(v, JbLeftLevel)) || (c == JbRight && !B(v, JbRightLevel)); return !B(v, JbReverb) || (c != JbRoomLevel && !B(v, JbRoomLevel) && !fxRoute(v, 14)); }
  if (q.section == JsWave && c == JwOn) return false; if (!jdOn(v, t)) return true; const auto x = [&](int s, int i) { return X(v, t, s, i); };
  switch (q.section) {
    case JsWave: return c == JwColour ? !x(JsWave, JwFxm) : c == JwDelay ? !x(JsWave, JwDelayMode) && !x(JsWave, JwDelay) : c == JwSync ? !L(v, JpSync) || !L(v, JpSolo) : false;
    case JsPitch: return c != JiDepth && x(JsPitch, JiDepth) == 12; case JsFilterEnv: return x(JsFilter, JfEnv) == 50;
    case JsLevel: if (!level(v, t) && (c == JvLevel || c == JvBias || c == JvBiasKey || c == JvBiasWay)) return true; return (c == JvBiasWay || c == JvBiasKey) ? x(JsLevel, JvBias) == 10 : false; case JsLevelEnv: return !level(v, t);
    case JsLfo1: case JsLfo2: return c < JlPitch && !lfoHeard(v, t, q.section); case JsControl1: case JsControl2: return c % 2 == 0 && x(q.section, c + 1) == 50; case JsKeys: return (c == JkPoint || c == JkFade) && !x(JsKeys, JkVelocity); default: return false;
  }
}
bool fixed(const float *, int k) {   // the tuning and what bends it, how two tones are joined, the keys, and who moves what
  const auto q = jdWhere(k); const int c = q.control; switch (q.section) {
    case JsPlay: return c != JpVolume && !(c >= JpFeel && c <= JpHighGain); case JsEffectsA: return false; case JsEffectsB: return c >= JbSource1; case JsWave: return c == JwOn || c >= JwSync; case JsPitch: case JsKeys: case JsControl1: case JsControl2: return true;
    case JsLevel: return c != JvLevel && c != JvPan && c != JvPanTrack; case JsLfo1: case JsLfo2: return c == JlPitch || c == JlOffset; case JsLevelEnv: return c <= JeKeyTime; default: return false; }
}
constexpr int DrawnWaves = 107;                         // up to there they are waves; the others are instruments, drums and loops, as recorded
int drawn(int k) { const auto q = jdWhere(k); return q.section == JsWave && q.control == JwWave ? DrawnWaves : int(P(k).steps); }
bool fine(const float *v) { for (int t = 0; t < JdTones; ++t) if (jdOn(v, t) && X(v, t, JsLevel, JvLevel) > 20 && (level(v, t)) && (X(v, t, JsFilter, JfMode) != 2 || X(v, t, JsFilter, JfCutoff) + std::max(0, X(v, t, JsFilter, JfEnv) - 50) > 25)) return true; return false; }
VaultSway sway(int k) {
  if (P(k).steps) return {}; const auto q = jdWhere(k); const int c = q.control;
  switch (q.section) {
    case JsPlay: return c == JpMidGain ? VaultSway{.3f, .15f} : VaultSway{};
    case JsEffectsA: switch (c) { case JaDrive: return {.8f, .2f}; case JaManual: return {1.5f, .25f}; case JaRate: return {.4f, .08f}; case JaDepth: return {.6f, .2f}; case JaReso: return {.6f, .2f}; case JaPhaserMix: return {.6f, .25f}; case JaBand2: case JaBand3: case JaBand4: case JaBand5: return {.4f, .25f}; case JaEnhancerMix: return {.6f, .2f}; default: return {}; }
    case JsEffectsB: switch (c) { case JbBalance: return {.6f, .15f}; case JbDepth: return {.4f, .2f}; case JbCentreLevel: case JbLeftLevel: case JbRightLevel: return {.3f, .2f}; case JbBack: return {.4f, .12f}; case JbRoomLevel: return {.4f, .15f}; default: return {}; }
    case JsWave: return c == JwFxm ? VaultSway{1.2f, .2f} : VaultSway{}; case JsFilter: switch (c) { case JfCutoff: return {2, .16f}; case JfReso: return {1, .2f}; case JfEnv: return {1, .12f}; default: return {}; }
    case JsLevel: return c == JvPan ? VaultSway{.4f, .2f} : c == JvLevel ? VaultSway{.3f, .08f} : VaultSway{}; case JsLfo1: case JsLfo2: return c == JlRate ? VaultSway{.4f, .1f} : c == JlFilter ? VaultSway{.6f, .1f} : VaultSway{}; default: return {};
  }
}
// The SEQUENCER's MODULATION: a short list, of what gives a sound its movement and leaves it what it is. Never a pitch, an attack, a level, a time that slides, or what is not heard.
VaultSway modulate(const float *v, int k) {
  if (k == VaultSeqTouch) { for (int t = 0; t < JdTones; ++t) if (jdOn(v, t)) for (int d : {DsCutoff, DsReso, DsLevel, DsFilter1, DsFilter2, DsLevel1, DsLevel2}) if (routed(v, t, d, SrTouch)) return {1, .5f}; return {}; }
  if (P(k).steps || idle(v, k)) return {}; const auto q = jdWhere(k); const int c = q.control; const float x = v[k];
  if (q.tone >= 0) for (int t = 0; t < q.tone; ++t) if (jdOn(v, t) && X(v, t, JsWave, JwWave) == X(v, q.tone, JsWave, JwWave) && q.section != JsLevel) return {};   // (of several alike the first is moved)
  switch (q.section) {
    case JsEffectsA: switch (c) { case JaDrive: return {.6f, .14f}; case JaManual: return {1.2f, .16f}; case JaDepth: return {.4f, .14f}; case JaReso: return {.5f, .14f}; case JaPhaserMix: return {.4f, .16f}; case JaEnhancerMix: return {.4f, .14f}; default: return {}; }
    case JsEffectsB: switch (c) { case JbDepth: return {.3f, .14f}; case JbBack: return {.3f, .08f}; default: return {}; }
    case JsWave: return c == JwFxm && x > .02f ? VaultSway{1.2f, .12f} : VaultSway{};
    case JsFilter: switch (c) { case JfCutoff: return {1.6f, std::min(.1f, .04f + .2f * x)}; case JfReso: return {.7f, .14f}; case JfEnv: return std::fabs(x - .5f) > .05f ? VaultSway{.7f, .08f} : VaultSway{}; default: return {}; }
    case JsLevel: return c == JvPan && x < .96f ? VaultSway{.3f, .14f} : VaultSway{}; case JsLfo1: case JsLfo2: return c == JlRate && x > .1f ? VaultSway{.25f, .06f} : c == JlFilter && std::fabs(x - .5f) > .02f ? VaultSway{.5f, .07f} : VaultSway{}; default: return {};
  }
}
// A new tone out of several. A tone of it is its wave, its filter with that envelope, its two LFOs: each comes over whole, and so does each effect with its settings.
// How it is tuned, where it lies on the keyboard, how it begins and ends, and how two are joined stay.
void cross(float *v, const VaultParents &p) {
  auto part = [&](int to, const float *o, int from, int section) { for (int c = 0; c < JdCounts[section]; ++c) if (!fixed(v, jdAt(to, section, c))) v[jdAt(to, section, c)] = o[jdAt(from, section, c)]; };
  auto pick = [&](const float *o) { int n = 0, which[JdTones]; for (int i = 0; i < JdTones; ++i) if (jdOn(o, i)) which[n++] = i; return n ? which[std::min(n - 1, int(p.chance() * float(n)))] : -1; }; int have = 0; for (int t = 0; t < JdTones; ++t) have += jdOn(v, t);
  auto stays = [&](const float *o, int t) { return X(o, t, JsLevelEnv, JeSustain) > 30; };   // (what holds takes no wave of what falls)
  for (int s = 0; s < JdTones; ++s) if (jdOn(v, s)) {
    if (p.chance() < .45f) { const float *o = p.other(p.chance() < .6f); if (const int t = pick(o); t >= 0 && X(o, t, JsWave, JwWave) < DrawnWaves && stays(o, t) == stays(v, s)) part(s, o, t, JsWave); }
    if (p.chance() < .4f) { const float *o = p.other(p.chance() < .5f); if (const int t = pick(o); t >= 0) { part(s, o, t, JsFilter); part(s, o, t, JsFilterEnv); } }
    if (p.chance() < .3f) { const float *o = p.other(p.chance() < .5f); if (const int t = pick(o); t >= 0) { part(s, o, t, JsLfo1); part(s, o, t, JsLfo2); } }
  }
  if (have && have < JdTones && p.chance() < .5f) for (int s = 1; s < JdTones; ++s) if (!jdOn(v, s)) {   // a layer from elsewhere, if it stands by itself, is in tune by octaves and lies on the whole keyboard
    const float *o = p.other(p.chance() < .5f); const int t = pick(o); if (t < 0 || pairOf(o, t) || (X(o, t, JsWave, JwCoarse) - 48) % 12 || std::abs(X(o, t, JsWave, JwFine) - 50) > 12 || X(o, t, JsWave, JwTrack) != 12 || X(o, t, JsPitch, JiDepth) != 12 || X(o, t, JsKeys, JkVelocity) || X(o, t, JsKeys, JkLow) > 36 || X(o, t, JsKeys, JkHigh) < 84) break;
    std::copy(o + jdTone(t, 0), o + jdTone(t, 0) + JdToneControls, v + jdTone(s, 0)); v[jdAt(-1, JsPlay, s < 2 ? JpPairAB : JpPairCD)] = P(jdAt(-1, JsPlay, JpPairAB)).def; break;
  }
  if (p.chance() < .4f) { const float *o = p.other(p.chance() < .4f); for (int c = 0; c < JdEffectsAControls; ++c) v[jdAt(-1, JsEffectsA, c)] = o[jdAt(-1, JsEffectsA, c)]; }
  if (p.chance() < .4f) { const float *o = p.other(p.chance() < .4f); for (int c = 0; c < JbSource1; ++c) v[jdAt(-1, JsEffectsB, c)] = o[jdAt(-1, JsEffectsB, c)]; }
}
float rise(const float *v) {   // seconds until the first of its tones is there
  float first = 99; for (int t = 0; t < JdTones; ++t) if (jdOn(v, t) && level(v, t)) {
    const auto x = [&](int c) { return X(v, t, JsLevelEnv, c); }; const int top = std::max({x(JeL1), x(JeL2), x(JeSustain)}); float s = X(v, t, JsWave, JwDelayMode) == 0 ? jdDelay(X(v, t, JsWave, JwDelay)) : 0; if (top < 5 || X(v, t, JsLevel, JvLevel) < 20) continue;
    const int level[3] = {x(JeL1), x(JeL2), x(JeSustain)}, time[3] = {x(JeT1), x(JeT2), x(JeT3)}; for (int i = 0; i < 3; ++i) { s += jdSeconds(time[i]) * (level[i] >= top - 15 ? .7f : 1); if (level[i] >= top - 15) break; } first = std::min(first, s); }
  return first > 90 || first < .12f ? 0 : first;
}
std::string number(const char *f, double x) { char b[24]; std::snprintf(b, sizeof b, f, x); return b; }
std::string note(int n) { static const char *const name[] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"}; return std::string(name[n % 12]) + std::to_string(n / 12 - 1); }
std::string pan(int x) { return x > 103 ? "?" : x == 101 ? "RANDOM" : x == 102 ? "L R L R" : x == 103 ? "R L R L" : x == 50 ? "CENTER" : (x < 50 ? "L" : "R") + std::to_string(std::abs(x - 50)); }
std::string text(const VaultPatch &p, int k) {
  if (P(k).steps) return ""; const float *v = p.v.data(); const auto q = jdWhere(k); const int c = q.control, x = W(v, k); auto both = [](int n) { return n ? number("%+.0f", n) : std::string("0"); }; auto ms = [](float t) { return t == 0 ? std::string("0 ms") : t >= 1000 ? number("%.2f s", t / 1000) : number(t < 10 ? "%.1f ms" : "%.0f ms", t); };
  switch (q.section) {
    case JsPlay: if (c == JpVolume) return ""; if (c == JpTrim) return x ? number("%+.1f dB", x * .5) : "0 dB"; if (c == JpPan) return pan(x); if (c == JpLowGain || c == JpMidGain || c == JpHighGain) return both(x - 15) + " dB"; break;
    case JsEffectsA: if (c == JaManual) return x < 27 ? number("%.0f Hz", x < 26 ? 50 + 10 * x : 320) : x < 50 ? number(x < 49 ? "%.0f Hz" : "%.0f Hz", 350 + 30 * (x - 27)) : number("%.1f kHz", x < 86 ? 1.1 + .2 * (x - 50) : 8.5 + .5 * (x - 86)); if (c == JaRate) return number("%.1f Hz", (x + 1) * .1); if (c >= JaBand1 && c <= JaBand6) return both(x - 15) + " dB"; break;
    case JsEffectsB: switch (c) { case JbRate: return number("%.1f Hz", (x + 1) * .1); case JbChorusTime: return ms(x < 50 ? .1f * float(x + 1) : x < 60 ? 5.5f + .5f * float(x - 50) : float(11 + x - 60)); case JbChorusBack: case JbBack: return both(2 * x - 98) + " %"; case JbPredelay: return std::to_string(x) + " ms"; case JbAmount1: case JbAmount2: return both(x - 50);
        case JbCentre: case JbLeft: case JbRight: { static const char *const beat[] = {"1/16", "1/8 T", "1/8", "1/4 T", "1/8 .", "1/4", "1/2 T", "1/4 .", "1/2", "1/1"}; return x >= 246 ? beat[x - 246] : ms(jdTap(x, 120)); } case JbTime: return B(v, JbRoom) >= 6 ? std::to_string(5 + 5 * x) + " ms" : number("%.1f s", x < 80 ? .1 * (x + 1) : x < 96 ? 8.5 + .5 * (x - 80) : 17 + x - 96); default: break; } break;
    case JsWave: if (c == JwCoarse) return both(x - 48); if (c == JwFxm) return x ? std::to_string(x) : "OFF"; if (c == JwDelay) return X(v, q.tone, JsWave, JwDelayMode) == 4 ? std::to_string(x * 2) + " %" : ms(jdDelay(x) * 1000); break;
    case JsPitch: if (c == JiDepth) return both(x - 12); break; case JsFilter: if (c == JfTrack) return both(x <= 10 ? 10 * x - 100 : 5 * (x - 10)) + " %"; break; case JsLevel: if (c == JvPan) return pan(x); if (c == JvBiasKey) return note(x); if (c == JvBias) return both(x - 10); break;
    case JsLfo1: case JsLfo2: if (c == JlDelay && x > 100) return "KEY UP"; break; case JsKeys: if (c <= JkHigh) return note(x); break; default: break;
  }
  const Row &r = rowOf(k); return P(k).unit == VuBipolar ? both(x - (r.low + r.high) / 2) : std::to_string(x);
}
