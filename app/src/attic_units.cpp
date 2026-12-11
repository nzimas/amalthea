// SPDX-License-Identifier: GPL-3.0-or-later
// ATTIC's effect units on their channels (attic_units.hpp): DIST's rule, for the modules that share it.
#include "attic_units.hpp"
namespace amalthea {
namespace attic {

UnitEffect::UnitEffect(int k) : kind(k), def(&atticKind(k)) {
  pActive = index("active_"); pGain = index("gain_"); pSpread = index("spread_"); pLevel = index("level"); pMix = index("mix");
}

void UnitEffect::prepare(double rate, int channels) {
  sr = float(rate);
  C = std::clamp(channels, 1, MaxChannels);
  for (auto &t : track) t = Track{};
  mixPrev = -1;
  prepared();
}

void UnitEffect::block(ParamSource &P, Bus &io) {
  const int n = io.n;
  float wet[MaxChannels][Block] = {};
  for (int c = 0; c < C; ++c) std::copy(io.ch[c], io.ch[c] + n, dry[c]);
  // the units sounding (switched on, or fading out): their ranks place them on the channels
  int list[EffectUnits], A = 0;
  bool fresh[EffectUnits] = {};
  for (int i = 0; i < EffectUnits && i < def->units; ++i) {
    Track &t = track[i];
    if (P.on(slot(pActive, i), i) && !t.on) { t.on = true; t.gain = -1; fresh[i] = true; }
    if (t.on) list[A++] = i;
  }
  std::fill(owners, owners + MaxChannels, 0);
  for (int r = 0; r < A; ++r)
    for (int c = 0; c < C; ++c) owners[c] += (r % C) == (c % A);
  begin(P, n);
  float y[Block], leak[Block];
  for (int r = 0; r < A; ++r) {
    const int i = list[r];
    Track &t = track[i];
    const bool want = P.on(slot(pActive, i), i);
    const float f0 = t.fade, f1 = std::clamp(t.fade + (want ? 1280.f : -1280.f) / sr, 0.f, 1.f);
    t.fade = f1;
    const float gdb = P.value(slot(pGain, i), i), gain = gdb <= -40 + 0.01f ? 0.f : dbToGain(gdb);
    const float g0 = t.gain < 0 ? gain : t.gain;
    t.gain = gain;
    const float spread = pSpread >= 0 ? P.value(slot(pSpread, i), i) : 0.f;
    unit(P, i, fresh[i]);
    bool own[MaxChannels];
    int owned = 0;
    for (int c = 0; c < C; ++c) { own[c] = (r % C) == (c % A); owned += own[c]; }
    const int others = C - owned;
    const float s2 = spread * spread, norm = 1 / std::sqrt(1 + s2 * s2 * float(others) / float(std::max(1, owned)));
    std::fill(leak, leak + n, 0.f);
    for (int c = 0; c < C; ++c) {
      if (!own[c]) continue;
      cell(i, c, input(c), y, n);
      for (int k = 0; k < n; ++k) {
        const float tt = float(k + 1) / float(n);
        const float v = y[k] * (g0 + (gain - g0) * tt) * (f0 + (f1 - f0) * tt);
        wet[c][k] += v * norm;
        leak[k] += v / float(owned);
      }
    }
    if (s2 > 0 && others > 0)
      for (int c = 0; c < C; ++c) if (!own[c]) for (int k = 0; k < n; ++k) wet[c][k] += leak[k] * s2 * norm;
    if (!want && f1 <= 0) { t.on = false; t.fade = 0; clearUnit(i); }
  }
  end(wet, n);
  // LEVEL on the wet, then MIX
  const float level = P.value(slot(pLevel), 0), lg = level <= -40 + 0.01f ? 0.f : dbToGain(level);
  Bus d = io;
  for (int c = 0; c < C; ++c) {
    d.ch[c] = dry[c];
    for (int k = 0; k < n; ++k) io.ch[c][k] = std::isfinite(wet[c][k]) ? wet[c][k] * lg : 0.f;
  }
  const float m = P.value(slot(pMix), 0);
  mixDryWet(d, io, mixPrev < 0 ? m : mixPrev, m);
  mixPrev = m;
}

} // namespace attic
} // namespace amalthea
