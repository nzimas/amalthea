// SPDX-License-Identifier: GPL-3.0-or-later
// The FS1R's controls: what is heard of them, how far the SEQUENCER and the draws take them, how each is written (vault_fs1r.cpp).
bool sequenced(const float *v) { return Q(v, FsSequence, FqWhich) > 0; }
bool moves(const float *v, int dest) { for (int h = 0; h < 4; ++h) if (DestOf[Q(v, FsPlay, FpWheel + 2 * h)] == dest && Q(v, FsPlay, FpWheel + 2 * h + 1) != 64) return true; return false; }
bool aims(const float *v, int knob, int kind = 0, int unvoiced = -1, int op = -1) {   // knob 0 FORMANT, 1 FM, 2 either; kind 1 level, 2 frequency, 3 width
  for (int k = 0; k < 10; ++k) { if (knob < 2 && k / 5 != knob) continue; const int d = T().aimOf[size_t(Q(v, FsControl, 2 * k))]; if (!d || Q(v, FsControl, 2 * k + 1) == 64) continue; if ((!kind || d >> 4 == kind) && (unvoiced < 0 || (d >> 3 & 1) == unvoiced) && (op < 0 || (d & 7) == op)) return true; } return false;
}
bool heard(const float *v, bool voiced, int o) { if (sequenced(v) && Q(v, FsSequence, (voiced ? FqVoiced : FqUnvoiced) + o)) return true; return (voiced ? V(v, o, VoLevel) : U(v, o, UnLevel)) > 0 || aims(v, 2, 1, !voiced, o); }
bool sings(const float *v, bool voiced) { for (int o = 0; o < 8; ++o) if (heard(v, voiced, o)) return true; return false; }
bool carries(const float *v, int o) { return fs1r::routes().row[1][Q(v, FsAlgorithm, FaAlgorithm)].out[o]; }
bool lfo1(const float *v) { return Q(v, FsLfo, FlPitch) || Q(v, FsLfo, FlAmp) || Q(v, FsLfo, FlFreq) || Q(v, FsPlay, FpPanLfo) || (Q(v, FsFilter, FfOn) && Q(v, FsFilter, FfLfo1)) || moves(v, 39) || moves(v, 40) || moves(v, 41) || moves(v, 42); }
bool lfo2(const float *v) { return Q(v, FsFilter, FfOn) && (Q(v, FsFilter, FfLfo2) || moves(v, 44)); }
bool idle(const float *v, int k) {
  const int s = P(k).section, c = k - fs1rAt(s, 0);
  if (s >= FsUnvoiced) {
    const int o = s - FsUnvoiced; if (c == UnLevel) return sequenced(v) && Q(v, FsSequence, FqUnvoiced + o); if (!heard(v, false, o)) return true; const bool runs = sequenced(v) && Q(v, FsSequence, FqUnvoiced + o), normal = !U(v, o, UnMode); const bool still = U(v, o, UnPitch0) == 50 && U(v, o, UnPitch1) == 50;
    switch (c) { case UnCoarse: case UnFine: case UnNoteScale: case UnVelFreq: return runs || !normal; case UnPitch0: case UnPitch1: return !normal; case UnPitchT1: case UnPitchT2: return !normal || still; case UnLfoAmp: return !Q(v, FsLfo, FlAmp) && !moves(v, 40); case UnLfoFreq: return runs || !normal || (!Q(v, FsLfo, FlFreq) && !moves(v, 41)); case UnBiasLevel: return !moves(v, 35); case UnBiasFreq: return !normal || !moves(v, 36); case UnBiasWidth: return !moves(v, 38) && !aims(v, 2, 3, 1, o); case UnLevelKey: case UnVelLevel: return runs; default: return false; }
  }
  if (s >= FsVoiced) {
    const int o = s - FsVoiced; if (c == VoLevel) return sequenced(v) && Q(v, FsSequence, FqVoiced + o); if (!heard(v, true, o)) return true; const bool runs = sequenced(v) && Q(v, FsSequence, FqVoiced + o), own = fs1rFrequencyFixed(v, o); const int form = V(v, o, VoForm); const bool still = V(v, o, VoPitch0) == 50 && V(v, o, VoPitch1) == 50, plain = V(v, o, VoFixed);
    switch (c) { case VoSkirt: return form == 0; case VoWidth: return form < 5; case VoTranspose: return form != 7; case VoCoarse: case VoFine: return runs; case VoNoteScale: case VoVelFreq: return runs || !own; case VoPitch0: case VoPitch1: return plain; case VoPitchT1: case VoPitchT2: return plain || still; case VoLfoAmp: return !Q(v, FsLfo, FlAmp) && !moves(v, 40); case VoLfoPitch: return !Q(v, FsLfo, FlPitch) && !moves(v, 39); case VoLfoFreq: return runs || !own || (!Q(v, FsLfo, FlFreq) && !moves(v, 41)); case VoBiasLevel: return !moves(v, 35); case VoBiasFreq: return !own || !moves(v, 36); case VoBiasWidth: return form != 7 || (!moves(v, 37) && !aims(v, 2, 3, 0, o)); case VoTrack: return !sequenced(v) || !(runs || Q(v, FsSequence, FqUnvoiced + o)); case VoBreak: case VoLeft: case VoRight: case VoLeftCurve: case VoRightCurve: case VoVelLevel: return runs; default: return false; }
  }
  const bool filter = Q(v, FsFilter, FfOn), seq = sequenced(v);
  switch (s) {
    case FsPlay: if (c == FpFormant) return !aims(v, 0); if (c == FpFm) return !aims(v, 1); if (c == FpBalance) return !sings(v, false) || !sings(v, true); if (c == FpPriority) return Q(v, s, FpKeys) == 1; if (c == FpPortaTime) return !Q(v, s, FpPorta); if (c >= FpWheel && (c - FpWheel) % 2) return !Q(v, s, c - 1); return false;
    case FsSequence: if (c == FqWhich) return false; if (!seq) return true; if (c == FqScratch) return Q(v, s, FqPlay) != 1; if (c == FqSpeed || c == FqStart || c == FqLoopA || c == FqLoopB || c == FqLoop || c == FqDelay || c == FqVelSpeed) return Q(v, s, FqPlay) == 1; return false;
    case FsAlgorithm: if (c == FaFeedback) return fs1r::routes().row[1][Q(v, s, FaAlgorithm)].reads < 0; if (c >= FaCorrect) return !carries(v, c - FaCorrect) || !heard(v, true, c - FaCorrect); return false;
    case FsLfo: if (c == FlPitch || c == FlAmp || c == FlFreq) return false; return c < FlWave2 ? !lfo1(v) : !lfo2(v);
    case FsPitch: if (c == FgRange || c == FgVel || c == FgScale || c == FgT1 || c == FgT2 || c == FgT3 || c == FgT4) { for (int l : {FgL0, FgL1, FgL2, FgL3, FgL4}) if (Q(v, s, l) != 50) return false; return true; } return false;
    case FsControl: { const int pair = c / 2; return c % 2 && !Q(v, s, pair * 2); }
    case FsFilter: { if (c == FfOn) return false; if (!filter) return true; const bool deep = Q(v, s, FfDepth) != 64 || moves(v, 23); if (c == FfKeyPoint) return Q(v, s, FfKey) == 64; if ((c >= FfL0 && c <= FfScale) || c == FfVelDepth) return !deep; return false; }
    default: return false;
  }
}
bool pitched(int dest) { return dest == 34 || dest == 39 || (dest >= 27 && dest <= 30); }
bool fixed(const float *v, int k) {   // the tuning, and what bends it
  const int s = P(k).section, c = k - fs1rAt(s, 0); if (s == FsPitch) return true;
  if (s == FsLfo) return c == FlPitch; if (s == FsControl) { const int pair = c / 2, d = T().aimOf[size_t(Q(v, s, pair * 2))]; return d >> 4 == 2 && !(d >> 3 & 1) && !fs1rFrequencyFixed(v, d & 7); }
  if (s >= FsVoiced && s < FsUnvoiced) { const int o = s - FsVoiced; if (c == VoDetune || c == VoTranspose || c == VoLfoPitch) return true; if (c == VoCoarse) return true; if (c == VoFine || c == VoPitch0 || c == VoPitch1) return !fs1rFrequencyFixed(v, o) || (V(v, o, VoFixed) && V(v, o, VoForm) != 7 && carries(v, o)); } return false;
}
VaultSway sway(int k) {
  if (P(k).steps) return {}; const int s = P(k).section, c = k - fs1rAt(s, 0);
  if (s >= FsUnvoiced) switch (c) { case UnLevel: return {.5f, .15f}; case UnFine: return {1.2f, .3f}; case UnWidth: return {1, .25f}; case UnReso: return {.5f, .3f}; case UnSkirt: return {.5f, .3f}; default: return {}; }
  if (s >= FsVoiced) switch (c) { case VoLevel: return {.7f, .1f}; case VoFine: return {1.4f, .3f}; case VoWidth: return {1.2f, .2f}; case VoSkirt: return {.8f, .3f}; default: return {}; }
  switch (s) {
    case FsPlay: switch (c) { case FpFormant: return {5, .3f}; case FpFm: return {4, .25f}; case FpBalance: return {2, .15f}; case FpDecay: return {.8f, .12f}; default: return {}; }
    case FsSequence: switch (c) { case FqSpeed: return {5, .15f}; case FqScratch: return {9, .45f}; case FqStart: return {1, .2f}; default: return {}; }
    case FsAlgorithm: return c == FaFeedback ? VaultSway{1.5f, .25f} : VaultSway{}; case FsLfo: return c == FlSpeed1 || c == FlSpeed2 ? VaultSway{.8f, .15f} : c == FlFreq ? VaultSway{.8f, .2f} : VaultSway{};
    case FsControl: return c % 2 ? VaultSway{.4f, .2f} : VaultSway{}; case FsFilter: switch (c) { case FfCutoff: return {5, .2f}; case FfReso: return {2.5f, .15f}; case FfDepth: return {2.5f, .15f}; case FfLfo1: case FfLfo2: return {.8f, .15f}; default: return {}; } default: return {};
  }
}
// The SEQUENCER's MODULATION: a short list, of what gives a patch its movement and leaves it what it is. Never a pitch, an attack, or what is not heard.
VaultSway modulate(const float *v, int k) {
  if (k == VaultSeqTouch) return Q(v, FsPlay, FpTouch) && !pitched(DestOf[Q(v, FsPlay, FpTouch)]) && Q(v, FsPlay, FpTouch + 1) != 64 ? VaultSway{1.2f, .5f} : VaultSway{};
  if (P(k).steps || idle(v, k)) return {}; const int s = P(k).section, c = k - fs1rAt(s, 0); const float x = v[k];
  auto tuned = [&](int knob) { for (int q = 0; q < 5; ++q) { const int i = 2 * (q + 5 * knob); const int d = T().aimOf[size_t(Q(v, FsControl, i))]; if (d >> 4 == 2 && !(d >> 3 & 1) && !fs1rFrequencyFixed(v, d & 7) && Q(v, FsControl, i + 1) != 64) return true; } return false; };   // (it would put an operator out of tune)
  if (s >= FsUnvoiced) { switch (c) { case UnFine: return {.8f, .16f}; case UnWidth: return {.7f, .15f}; default: return {}; } }
  if (s >= FsVoiced) { const int o = s - FsVoiced; const bool on = carries(v, o); switch (c) { case VoFine: return !fixed(v, k) ? VaultSway{1.3f, .14f} : VaultSway{}; case VoWidth: return {1, .1f}; case VoLevel: return !on && x > .3f ? VaultSway{1.1f, .05f} : VaultSway{}; case VoSkirt: return x > .1f ? VaultSway{.6f, .2f} : VaultSway{}; default: return {}; } }
  switch (s) {
    case FsPlay: if (c == FpFormant) return tuned(0) ? VaultSway{} : VaultSway{4, .2f}; if (c == FpFm) return tuned(1) ? VaultSway{} : VaultSway{3, .18f}; if (c == FpBalance) return {1, .07f}; if (c == FpDecay) return {.7f, .07f}; return {};
    case FsSequence: if (c == FqSpeed) return {3, std::min(.12f, .5f * x)}; if (c == FqScratch) return {9, .35f}; return {};
    case FsAlgorithm: return c == FaFeedback && x > .2f ? VaultSway{1, .14f} : VaultSway{}; case FsLfo: return (c == FlSpeed1 || c == FlSpeed2) && x > .1f ? VaultSway{.4f, .06f} : VaultSway{};
    case FsFilter: switch (c) { case FfCutoff: return Q(v, s, FfType) == 3 ? VaultSway{2, .07f} : VaultSway{4, std::min(.13f, .28f * x)}; case FfReso: return x > .16f ? VaultSway{1.3f, .08f} : VaultSway{}; case FfDepth: return {1.2f, .08f}; default: return {}; } default: return {};
  }
}
// A new tone out of several. An FM voice is its algorithm with all its operators: that stays; what goes over it whole comes from elsewhere.
void cross(float *v, const VaultParents &p) {
  auto whole = [&](int s, const float *o) { const auto &q = T().section[size_t(s)]; std::copy(o + q.first, o + q.first + q.count, v + q.first); };
  if (p.chance() < .4f) { const float *o = p.other(p.chance() < .5f); for (int u = 0; u < 8; ++u) whole(FsUnvoiced + u, o); }   // (its noise)
  if (p.chance() < .5f) whole(FsFilter, p.other(p.chance() < .8f)); if (p.chance() < .4f) { const float *o = p.other(p.chance() < .8f); for (int c = 0; c < FsLfoControls; ++c) if (c != FlPitch) { const int k = fs1rAt(FsLfo, c); v[k] = o[k]; } }
  for (int o = 0; o < 8; ++o) if (p.chance() < .35f) {   // an operator's colour, or, where it is a formant in both, all of it
    const float *q = p.other(p.chance() < .6f); if (V(v, o, VoForm) == 7 && V(q, o, VoForm) == 7) { const int level = fs1rAt(FsVoiced + o, VoLevel); const float was = v[level]; whole(FsVoiced + o, q); if (was > v[level]) v[level] = was; } else if (V(v, o, VoForm) != 7 && V(q, o, VoForm) != 7 && !V(v, o, VoFixed)) for (int c : {VoForm, VoSkirt, VoWidth}) { const int k = fs1rAt(FsVoiced + o, c); v[k] = q[k]; }
  }
  if (p.chance() < .3f) { const float *q = p.other(true); for (int o = 0; o < 8; ++o) if (heard(q, true, o)) for (int c = VoHold; c <= VoTimeScale; ++c) { const int k = fs1rAt(FsVoiced + o, c); v[k] = q[k]; } }
  if (p.chance() < .25f || sequenced(v)) { const float *q = p.other(p.chance() < .8f); if (sequenced(q) && (sequenced(v) || p.chance() < .5f)) { const auto &sec = T().section[FsSequence]; std::copy(q + sec.first, q + sec.first + (sequenced(v) ? int(FqVoiced) : sec.count), v + sec.first); } }   // (one that speaks says something else; one that does not may begin to)
}
float rise(const float *v) {   // only what may be slow is played to find out
  bool slow = Q(v, FsPlay, FpAttack) > 90; for (int o = 0; o < 8; ++o) { slow |= heard(v, true, o) && carries(v, o) && (V(v, o, VoT1) > 30 || V(v, o, VoHold) > 30 || V(v, o, VoL1) < 80); slow |= heard(v, false, o) && (U(v, o, UnT1) > 30 || U(v, o, UnHold) > 30 || U(v, o, UnL1) < 80); } slow |= Q(v, FsFilter, FfOn) && Q(v, FsFilter, FfDepth) > 70 && Q(v, FsFilter, FfT1) > 30; return slow ? fs1rRise(v) : 0;
}
std::string number(const char *f, double x) { char b[24]; std::snprintf(b, sizeof b, f, x); return b; }
std::string note(int n) { static const char *const name[] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"}; return std::string(name[n % 12]) + std::to_string(n / 12 - 1); }
std::string text(const VaultPatch &q, int k) {
  const auto &p = P(k); if (p.steps) return ""; const float *v = q.v.data(); const int s = p.section, c = k - fs1rAt(s, 0), x = fs1rWhole(k, v[k]); const auto &f = T().f[size_t(k)];
  auto both = [&](int mid) { return x == mid ? std::string("0") : number("%+.0f", x - mid); };
  if (s >= FsVoiced && s < FsUnvoiced && (c == VoCoarse || c == VoFine)) { const double h = fs1rHertz(v, k); if (!fs1rFrequencyFixed(v, s - FsVoiced)) return number(h < 10 ? "x %.2f" : "x %.1f", h); return h < 1000 ? number(h < 10 ? "%.2f Hz" : "%.0f Hz", h) : number("%.2f kHz", h / 1000); }
  if (s >= FsUnvoiced && (c == UnCoarse || c == UnFine)) { const double h = fs1rHertz(v, k); return h < 1000 ? number(h < 10 ? "%.2f Hz" : "%.0f Hz", h) : number("%.2f kHz", h / 1000); }
  if (s >= FsVoiced && s < FsUnvoiced && c == VoBreak) return note(x + 21); if (s == FsFilter && c == FfKeyPoint) return note(x); if (s == FsFilter && c == FfReso) return both(16);
  if (s == FsPlay && c == FpPan) return x == 0 ? "RANDOM" : x == 64 ? "CENTER" : (x < 64 ? "L" : "R") + std::to_string(std::abs(x - 64));
  if (s == FsSequence && c == FqSpeed) return std::to_string(x) + "%"; if (s == FsSequence && (c == FqStart || c == FqLoopA || c == FqLoopB)) { const auto z = fs1rSequence(Q(v, FsSequence, FqWhich) - 1); return z.frames ? std::to_string(std::min(x, z.frames - 1)) + " / " + std::to_string(z.frames - 1) : std::to_string(x); } if (s == FsSequence && c == FqScratch) return std::to_string((x + 128) * 100 / 255) + "%";
  if (s == FsPlay && c == FpVolume) return ""; if (p.unit == VuBipolar) { const int mid = f.high == 100 ? 50 : f.high == 14 ? 7 : f.high == 24 ? 12 : f.high == 30 ? 15 : f.high == 48 ? 24 : 64; return both(mid); } return std::to_string(x);
}
