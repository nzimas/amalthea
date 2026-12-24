// SPDX-License-Identifier: GPL-3.0-or-later
// The Wavestation's controls: what is heard of them, how far the SEQUENCER and the draws take them, how each is written (vault_wavestation.cpp).
bool uses(const float *v, int w, int source) {   // something of this wave goes by that source
  static const int pairs[][2] = {{WwPitchSource, WwPitchAmount}, {WwCutSource1, WwCutAmount1}, {WwCutSource2, WwCutAmount2}, {WwAmpSource, WwAmpAmount}}; for (auto &q : pairs) if (place(v, wsWave(w, q[0])) == source && whole(wsWave(w, q[1]), v[wsWave(w, q[1])])) return true;
  return w == 0 && wavestationCount(v) > 1 && ((place(v, WcSourceAC) == source && whole(WcAmountAC, v[WcAmountAC])) || (place(v, WcSourceBD) == source && whole(WcAmountBD, v[WcAmountBD])));
}
bool idle(const float *v, int k) {
  if (k >= WcWaves) {
    const int count = wavestationCount(v); if (k >= WcX && k < WcPlace) { if (count == 1) return true; if (count == 2 && ((k >= WcY && k < WcT) || k == WcStickY || k == WcSourceBD || k == WcAmountBD)) return true; return (k == WcSourceAC && !whole(WcAmountAC, v[WcAmountAC])) || (k == WcSourceBD && !whole(WcAmountBD, v[WcAmountBD])); }
    if (k == WcMixC || k == WcMixD) { for (int w = 0; w < WsWaves; ++w) if (wavestationSounds(v, w)) { const int b = place(v, wsWave(w, WwBus)); if (b == 6 || b == 5 || b == (k == WcMixC ? 3 : 4)) return false; } return true; }
    for (int u : {int(WcFx1), int(WcFx2)}) if (k > u && k <= u + WsFxDials) return Fx[place(v, u)].dial[k - u - 1].param < 0;
    if (k == WcFx2 && !place(v, WcPlace)) return idle(v, WcMixC) && idle(v, WcMixD);   // (side by side, the second hears only C and D)
    return false;
  }
  const int w = k / WsWaveControls, q = k % WsWaveControls; auto x = [&](int i) { return whole(wsWave(w, i), v[wsWave(w, i)]); }; if (!wavestationSounds(v, w)) return true;
  switch (q) {
    case WwPitchSource: return !x(WwPitchAmount); case WwRampTime: return !x(WwRamp); case WwCutSource1: return !x(WwCutAmount1); case WwCutSource2: return !x(WwCutAmount2); case WwAmpSource: return !x(WwAmpAmount);
    case WwRate1: case WwDepth1: case WwDelay1: case WwShape1: return !uses(v, w, 4); case WwRate2: case WwDepth2: case WwShape2: return !uses(v, w, 5);
    case WwSeries: case WwTunes: case WwRhythm: case WwTime: case WwFade: case WwDice: return !x(WwSteps); default: return q >= WwE0 && q <= WwEVelocity && !uses(v, w, 6);
  }
}
bool fixed(const float *, int k) { if (k >= WcWaves) return k == WcTune; const int q = k % WsWaveControls; return q == WwSemi || q == WwFine || q == WwTunes || q == WwRamp; }
VaultSway sway(int k) {
  if (P(k).steps) return {}; if (k >= WcWaves) { if (k == WcCut) return {4, .12f}; if (k == WcStickX || k == WcStickY) return {4, .35f}; if (k > WcFx1 && k != WcFx2) { const int d = k < WcFx2 ? k - WcFx1 - 1 : k - WcFx2 - 1; return d ? VaultSway{} : VaultSway{.4f, .1f}; } return {}; }
  switch (k % WsWaveControls) { case WwCut: return {2, .15f}; case WwExcite: return {.4f, .2f}; case WwLevel: return {.7f, .2f}; case WwCutAmount1: case WwCutAmount2: return {1, .12f}; case WwRate1: case WwRate2: return {.6f, .08f}; case WwAmpAmount: return {.4f, .1f}; default: return {}; }
}
VaultSway modulate(const float *v, int k) {   // only what the patch uses, and what a note that sounds hears at once
  if (k == VaultSeqTouch) { for (int w = 0; w < WsWaves; ++w) if (wavestationSounds(v, w) && (uses(v, w, 7) || uses(v, w, 8))) return {1.2f, .5f}; return {}; }
  if (P(k).steps || idle(v, k)) return {}; const float x = v[k];
  if (k >= WcWaves) { if (k == WcCut) return {2.4f, .07f}; if (k == WcStickX || k == WcStickY) return {5, .3f}; return {}; }
  const int w = k / WsWaveControls; if (v[wsWave(w, WwLevel)] < .15f) return {};
  switch (k % WsWaveControls) { case WwCut: return {2, .1f}; case WwLevel: return wavestationCount(v) > 1 ? VaultSway{.8f, .15f} : VaultSway{}; case WwCutAmount1: case WwCutAmount2: return {1, .07f}; case WwRate1: case WwRate2: return {.5f, .06f}; case WwExcite: return x > .05f ? VaultSway{.4f, .12f} : VaultSway{}; default: return {}; }
}
void moved(VaultPatch &p, int k) { for (int u : {0, 1}) if (k == (u ? int(WcFx2) : int(WcFx1))) fxAt(p.v.data(), u, place(p.v.data(), k)); }   // another effect begins as the instrument has it
// A new tone out of several: a whole wave from elsewhere, or its sound, filter, envelopes, sequence; the vector's way; an effect with its dials.
void cross(float *v, const VaultParents &p) {
  auto part = [&](int w, int from, int first, int last, const float *o) { std::copy(o + wsWave(from, first), o + wsWave(from, last), v + wsWave(w, first)); }; const int count = wavestationCount(v);
  for (int w = 0; w < WsWaves; ++w) {
    if (!wavestationSounds(v, w)) continue; auto from = [&](const float *o) { int f = int(p.chance() * 3.99f); return wavestationSounds(o, f) ? f : 0; };
    if (p.chance() < .3f) { const float *o = p.other(p.chance() < .8f); const int f = from(o); const float semi = v[wsWave(w, WwSemi)], level = v[wsWave(w, WwLevel)]; part(w, f, 0, WsWaveControls, o); if (w) { v[wsWave(w, WwSemi)] = semi; v[wsWave(w, WwLevel)] = std::max(level, .3f); } }
    if (p.chance() < .35f) { const float *o = p.other(p.chance() < .5f); v[wsWave(w, WwWave)] = o[wsWave(from(o), WwWave)]; } else if (p.chance() < .2f) v[wsWave(w, WwWave)] = vaultAt(P(WwWave), 89 + int(p.chance() * 29.99f));
    if (p.chance() < .3f) { const float *o = p.other(p.chance() < .7f); part(w, from(o), WwCut, WwE0, o); } if (p.chance() < .2f) { const float *o = p.other(true); part(w, from(o), WwA1, WwAmpSource, o); } if (p.chance() < .25f) { const float *o = p.other(p.chance() < .6f); part(w, from(o), WwE0, WwA1, o); } if (p.chance() < .2f) { const float *o = p.other(p.chance() < .6f); part(w, from(o), WwRate1, WwSteps, o); }
    if (place(v, wsWave(w, WwSteps))) { v[wsWave(w, WwDice)] = p.chance(); if (p.chance() < .5f) v[wsWave(w, WwSeries)] = p.chance(); if (p.chance() < .5f) v[wsWave(w, WwRhythm)] = p.chance(); if (p.chance() < .3f) v[wsWave(w, WwFade)] = p.chance(); }
  }
  if (count > 1 && p.chance() < .6f) for (int k = WcX; k < WcT + 4; ++k) v[k] = k < WcT ? p.chance() : .3f + .5f * p.chance();
  for (int u : {int(WcFx1), int(WcFx2)}) if (p.chance() < .4f) { const float *o = p.other(p.chance() < .6f); std::copy(o + u, o + u + 1 + WsFxDials, v + u); }
}
std::string number(const char *f, double x) { char b[24]; std::snprintf(b, sizeof b, f, x); return b; }
std::string text(const VaultPatch &q, int k) {
  const float x = q.v[size_t(k)]; const auto &p = P(k); if (p.steps) return ""; const int n = whole(k, x);
  for (int u : {int(WcFx1), int(WcFx2)}) if (k > u && k <= u + WsFxDials) { const auto &f = Fx[place(q.v.data(), u)]; const auto &d = f.dial[k - u - 1]; if (d.param < 0) return "-"; const int y = wavestationFxValue(f, k - u - 1, x); return d.least < 0 ? number("%+.0f", y) : std::to_string(y); }
  if (k == WcTune) return number("%+.0f c", n); if (k == WcStickX || k == WcStickY) return number("%+.0f", n - 64); if (k < WcWaves && k % WsWaveControls == WwSemi) return number("%+.0f st", n); if (k < WcWaves && k % WsWaveControls == WwFine) return number("%+.0f c", n);
  return p.unit == VuBipolar ? number("%+.0f", n) : std::to_string(n);
}
float rise(const float *v) {   // until a wave that matters is up, by the table of times and 28 ms a step
  float least = 99; for (int w = 0; w < WsWaves; ++w) if (wavestationSounds(v, w) && v[wsWave(w, WwLevel)] > .3f) { auto x = [&](int k) { return whole(wsWave(w, k), v[wsWave(w, k)]); }; auto t = [&](int a) { return a < 81 ? float(a) * .028f : 2.3f + float(a - 80) * .35f; }; least = std::min(least, x(WwAL1) > 40 ? t(x(WwA1)) * .7f : t(x(WwA1)) + t(x(WwA2)) * .6f); } return least > 98 || least < .12f ? 0 : least;
}
