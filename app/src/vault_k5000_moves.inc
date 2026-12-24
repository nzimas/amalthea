// SPDX-License-Identifier: GPL-3.0-or-later
// The K5000's controls: what is heard of them, how far the SEQUENCER and the draws take them, how each is written (vault_k5000.cpp).
int sourceOf(int section) { return (section - KsSource) / KsEach; }
int kindOf(int section) { return section == KsPlay ? int(KsPlay) : KsSource + (section - KsSource) % KsEach; }
bool on(const float *v, int s) { return S(v, s, KsSource, KoOn) && S(v, s, KsSource, KoVolume); }
bool moves(const float *v, int s, int dest) { for (int h = 0; h < 4; ++h) if (S(v, s, KsHand, 2 * h) == dest && S(v, s, KsHand, 2 * h + 1) != 64) return true; return false; }
bool sings(const float *v, int s) { return S(v, s, KsFormant, KfBy) ? S(v, s, KsFormant, KfSwing) || moves(v, s, 14) : S(v, s, KsFormant, KfDepth) != 64 || moves(v, s, 14); }
bool sweeps(const float *v, int s) { return S(v, s, KsLfo, KLfoVibrato) || S(v, s, KsLfo, KLfoTremolo) || moves(v, s, 3) || moves(v, s, 5) || ((S(v, s, KsLfo, KLfoGrowl) || moves(v, s, 4)) && S(v, s, KsFilter, KcOn) == 0); }
bool idle(const float *v, int k) {
  const int sec = P(k).section, c = k - k5At(sec, 0); if (sec == KsPlay) {
    const auto any = [&](auto f) { for (int s = 0; s < KSources; ++s) if (on(v, s) && f(s)) return true; return false; };
    switch (c) { case KpCutoff: case KpResonance: return !any([&](int s) { return S(v, s, KsFilter, KcOn) == 0; }); case KpDepth: return !any([&](int s) { return sings(v, s) && !S(v, s, KsFormant, KfBy); }); case KpSpeed: return !any([&](int s) { return sings(v, s) && S(v, s, KsFormant, KfBy); }); case KpPortaTime: return !Q(v, KsPlay, KpPorta); default: return false; }
  }
  const int s = sourceOf(sec); if (kindOf(sec) == KsSource && (c == KoOn || (c == KoVolume && S(v, s, KsSource, KoOn)))) return false; if (!on(v, s)) return true;
  switch (kindOf(sec)) {
    case KsSource: if (c == KoVeloAt) return !S(v, s, KsSource, KoVeloType); if (c == KoPan) return S(v, s, KsSource, KoPanType) == 3; if (c == KoPitchT1 || c == KoPitchT2) return S(v, s, KsSource, KoPitch0) == 64 && S(v, s, KsSource, KoPitch1) == 64; if (c == KoCoarse) return S(v, s, KsSource, KoFixed) != 0; return false;
    case KsHarmonics: if (S(v, s, KsHarmonics, KhMorph)) return c == KhSoft || c == KhLoud || c == KhVelocity; return false;
    case KsFormant: if (c < KfBy || c == KfKey) return false; if (c == KfBy) return !sings(v, s); if (S(v, s, KsFormant, KfBy)) return c < KfShape || !S(v, s, KsFormant, KfSwing) ? c != KfSwing : false; if (c >= KfShape) return true; return c != KfDepth && S(v, s, KsFormant, KfDepth) == 64;
    case KsFilter: if (c == KcOn) return false; if (S(v, s, KsFilter, KcOn)) return true; return c > KcDepth && S(v, s, KsFilter, KcDepth) == 64 && !(c == KcVelDepth); case KsLfo: if (c == KLfoGrowl) return S(v, s, KsFilter, KcOn) != 0; if (c >= KLfoVibrato) return false; if (!sweeps(v, s)) return true; return c == KLfoSlower && !S(v, s, KsLfo, KLfoFade); case KsHand: return c % 2 == 0 && S(v, s, KsHand, c + 1) == 64;
    default: return false;
  }
}
bool fixed(const float *, int k) {   // the tuning, what bends it, and what a source keeps with it
  const int sec = P(k).section, c = k - k5At(sec, 0); if (sec == KsPlay) return c == KpPorta || c == KpPortaTime || c == KpLevel || c == KpPatch || c == KpAm || c == KpKeys; switch (kindOf(sec)) { case KsSource: return c == KoOn || c == KoCoarse || c == KoFine || c == KoFixed || c == KoLow || c == KoHigh || c == KoVeloType || c == KoVeloAt || (c >= KoPitch0 && c <= KoTouch); case KsHarmonics: return c == KhGroup || c == KhMorph; case KsLfo: return c == KLfoVibrato; case KsHand: return true; default: return false; }
}
VaultSway sway(int k) {
  if (P(k).steps) return {}; const int sec = P(k).section, c = k - k5At(sec, 0);
  switch (kindOf(sec)) {
    case KsPlay: switch (c) { case KpCutoff: return {5, .2f}; case KpResonance: return {1.5f, .25f}; case KpDecay: return {1, .12f}; case KpLow: case KpHigh: return {4, .2f}; case KpEvenOdd: return {3, .25f}; case KpBias: return {4, .12f}; case KpDepth: return {3, .25f}; case KpSpeed: return {3, .25f}; default: return {}; }
    case KsSource: return c == KoVolume ? VaultSway{.5f, .12f} : c == KoPan ? VaultSway{.4f, .2f} : VaultSway{};
    case KsHarmonics: if (c >= KhZone && c < KhEvenOdd) return {.9f, .22f}; return c == KhEvenOdd ? VaultSway{.8f, .25f} : c == KhDecay ? VaultSway{.4f, .15f} : VaultSway{};
    case KsFormant: if (c >= KfZone && c < KfBias) return {.5f, .25f}; switch (c) { case KfBias: return {1.4f, .1f}; case KfDepth: return {.8f, .15f}; case KfSpeed: return {.5f, .15f}; case KfSwing: return {.6f, .2f}; default: return {}; }
    case KsFilter: return c == KcCutoff ? VaultSway{1, .15f} : c == KcDepth ? VaultSway{.7f, .12f} : VaultSway{}; case KsLfo: return c == KLfoGrowl || c == KLfoTremolo ? VaultSway{.4f, .15f} : c == KLfoSpeed ? VaultSway{.3f, .12f} : VaultSway{}; default: return {};
  }
}
// The SEQUENCER's MODULATION: a short list, of what gives a patch its movement and leaves it what it is. Never a pitch, an attack, or what is not heard.
VaultSway modulate(const float *v, int k) {
  if (k == VaultSeqTouch) { for (int s = 0; s < KSources; ++s) if (on(v, s)) for (int h = 2; h < 4; ++h) { const int d = S(v, s, KsHand, 2 * h); if (S(v, s, KsHand, 2 * h + 1) != 64 && (d == 1 || d == 4 || d == 5 || d >= 11)) return {1, .5f}; } return {}; }
  if (P(k).steps || idle(v, k)) return {}; const int sec = P(k).section, c = k - k5At(sec, 0); const float x = v[k];
  switch (kindOf(sec)) {
    case KsPlay: switch (c) { case KpCutoff: return {4, .13f}; case KpResonance: return {1, .15f}; case KpDecay: return {.7f, .08f}; case KpLow: case KpHigh: return {3, .12f}; case KpEvenOdd: return {2.5f, .15f}; case KpBias: return {3, .07f}; case KpDepth: return {2, .15f}; case KpSpeed: return {2, .15f}; default: return {}; }
    case KsSource: return c == KoPan ? VaultSway{.3f, .15f} : VaultSway{}; case KsHarmonics: if (c >= KhZone && c < KhEvenOdd) return {.5f, .14f}; return c == KhEvenOdd ? VaultSway{.5f, .16f} : VaultSway{};
    case KsFormant: switch (c) { case KfBias: return {1.2f, .06f}; case KfDepth: return {.6f, .1f}; case KfSpeed: return x > .1f ? VaultSway{.3f, .06f} : VaultSway{}; case KfSwing: return {.5f, .12f}; default: return {}; }
    case KsFilter: return c == KcCutoff ? VaultSway{.7f, std::min(.1f, .28f * x)} : c == KcDepth ? VaultSway{.4f, .08f} : VaultSway{}; case KsLfo: return (c == KLfoGrowl || c == KLfoTremolo) && x > .1f ? VaultSway{.3f, .1f} : VaultSway{}; default: return {};
  }
}
// A new tone out of several. A source is its harmonics with their envelopes, its formants, its filter, its level's course: each comes over whole.
// How it is tuned, the keys it has and what it does to the next one stay.
void cross(float *v, const VaultParents &p) {
  auto whole = [&](int to, const float *o, int from) { const auto &q = T().section[size_t(from)]; std::copy(o + q.first, o + q.first + q.count, v + T().section[size_t(to)].first); };
  const int am = Q(v, KsPlay, KpAm); auto pick = [&](const float *o) { int n = 0, which[KSources]; for (int s = 0; s < KSources; ++s) if (on(o, s)) which[n++] = s; return n ? which[std::min(n - 1, int(p.chance() * float(n)))] : -1; }; int have = 0; for (int s = 0; s < KSources; ++s) have += on(v, s);
  for (int s = 0; s < KSources; ++s) if (on(v, s)) {
    const bool bound = am && (s == am || s == am - 1);   // (one the other multiplies)
    if (!bound && p.chance() < .4f) { const float *o = p.other(p.chance() < .55f); if (const int t = pick(o); t >= 0) { const bool same = S(o, t, KsHarmonics, KhGroup) == S(v, s, KsHarmonics, KhGroup); if (same) whole(k5Sec(s, KsHarmonics), o, k5Sec(t, KsHarmonics)); } }
    if (p.chance() < .4f) { const float *o = p.other(p.chance() < .4f); if (const int t = pick(o); t >= 0) whole(k5Sec(s, KsFormant), o, k5Sec(t, KsFormant)); }
    if (p.chance() < .3f) { const float *o = p.other(p.chance() < .6f); if (const int t = pick(o); t >= 0) whole(k5Sec(s, KsFilter), o, k5Sec(t, KsFilter)); }
    if (p.chance() < .25f) { const float *o = p.other(true); if (const int t = pick(o); t >= 0) { const int vib = k5At(k5Sec(s, KsLfo), KLfoVibrato); const float was = v[vib]; whole(k5Sec(s, KsLfo), o, k5Sec(t, KsLfo)); v[vib] = was; } }
  }
  if (have && have < 4 && p.chance() < .35f) for (int s = 1; s < KSources; ++s) if (!on(v, s) && !(am && (s == am || s == am - 1))) {   // a layer from elsewhere, if it is in tune by octaves and for the whole keyboard
    const float *o = p.other(p.chance() < .5f); const int t = pick(o); if (t < 0 || (S(o, t, KsSource, KoCoarse) - 64) % 12 || std::abs(S(o, t, KsSource, KoFine) - 64) > 12 || S(o, t, KsSource, KoFixed) || S(o, t, KsSource, KoLow) > 36 || S(o, t, KsSource, KoHigh) < 84 || (Q(o, KsPlay, KpAm) && t == Q(o, KsPlay, KpAm) - 1)) break;
    for (int c = KsSource; c <= KsHand; ++c) whole(k5Sec(s, c), o, k5Sec(t, c)); float &x = v[k5At(k5Sec(s, KsSource), KoVolume)]; x *= .93f; break;
  }
}
float rise(const float *v) {   // only what may be slow is played to find out
  bool slow = Q(v, KsPlay, KpAttack) > 90; for (int s = 0; s < KSources && !slow; ++s) if (on(v, s)) { slow |= S(v, s, KsAmp, KaA) > 45 || S(v, s, KsSource, KoDelay) > 12 || S(v, s, KsHarmonics, KhAttack) > 20 || (S(v, s, KsFilter, KcOn) == 0 && S(v, s, KsFilter, KcDepth) > 70 && S(v, s, KsFilter, KcA) > 40) || (S(v, s, KsFormant, KfDepth) != 64 && S(v, s, KsFormant, KfT1) < 90); const auto l = k5Library(2); const uint8_t *e = l.data + size_t(S(v, s, KsHarmonics, KhEnvelope)) * size_t(l.size); int late = 0; for (int h = 0; h < 8; ++h) late += e[8 * h] < 100; slow |= late > 2; } return slow ? k5Rise(v) : 0;
}
std::string number(const char *f, double x) { char b[24]; std::snprintf(b, sizeof b, f, x); return b; }
std::string note(int n) { static const char *const name[] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"}; return std::string(name[n % 12]) + std::to_string(n / 12 - 1); }
std::string text(const VaultPatch &q, int k) {
  const auto &p = P(k); if (p.steps) return ""; const float *v = q.v.data(); const int sec = p.section, c = k - k5At(sec, 0), x = k5Whole(k, v[k]);
  if (sec == KsPlay) { if (c == KpVolume) return ""; if (c == KpLevel) return x == 64 ? "0 dB" : number("%+.1f dB", (x - 64) * .75); if (p.unit == VuBipolar) return x == 64 ? "0" : number("%+.0f", x - 64); return std::to_string(x); }
  const auto from = [&](const uint16_t *who) { return std::string(Recipes[who[x]].name); };
  switch (kindOf(sec)) {
    case KsSource: switch (c) { case KoPan: return x == 64 ? "CENTER" : (x < 64 ? "L" : "R") + std::to_string(std::abs(x - 64)); case KoFine: return x == 64 ? "0" : number("%+.0f ct", (x - 64) * 50 / 64.); case KoFixed: return x ? note(x) : "OFF"; case KoLow: case KoHigh: return note(x); case KoDelay: return x < 63 ? number("%.0f ms", x * 16.) : number("%.2f s", x * .016); case KoVeloAt: return std::to_string(std::max(1, x * 4)); case KoTouch: return "SET " + std::to_string(x + 1); default: break; } break;
    case KsHarmonics: if (c == KhSoft || c == KhLoud) return from(SpectrumOf); if (c == KhEnvelope) return from(EnvelopeOf); if (c == KhCurve) return std::to_string(x + 1); if (c >= KhZone && c <= KhEvenOdd) return x ? number("%+.1f dB", x * .75) : "0"; break;
    case KsFormant: if (c == KfBands) return from(FormantOf); if (c >= KfZone && c < KfBias) return x ? number("%+.1f dB", x * .75) : "0"; break; case KsFilter: if (c == KcCurve) return std::to_string(x + 1); if (c == KcLevel) return std::to_string(7 - x); break;
    case KsAmp: if (c == KaCurve) return std::to_string(x + 1); break; case KsLfo: if (c == KLfoSpeed) return number("%.1f Hz", (16 + (x & 15)) * double(1 << (x >> 4)) * 44100 / (1 << 23)); if (c == KLfoDelay || c == KLfoFade) return number("%.1f s", x * 2. / 127); break; case KsHand: return x == 64 ? "0" : number("%+.0f", x - 64); default: break;
  }
  if (p.unit == VuBipolar) { const int mid = c >= 0 && T().f[size_t(k)].home == HmTrim ? 0 : 64; return x == mid ? "0" : number("%+.0f", x - mid); } return std::to_string(x);
}
