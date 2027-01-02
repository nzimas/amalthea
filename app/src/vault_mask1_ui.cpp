// SPDX-License-Identifier: GPL-3.0-or-later
// MASK1's panel on black. An oscillator's page is its wave as it stands this moment and, under it, the nine bits that make it. The other pages:
// the filter's curve, the four envelopes, the two LFOs and the pitch, the two effects, the hand. A control whose turning would not be heard is dimmed.
#include "vault_mask1.hpp"
#include "kept_canvas.hpp"
#include "vault_ui.hpp"
#include <cstring>
namespace amalthea {
using namespace vault_look;
namespace {
constexpr uint32_t Face = 0x08090b, Glass = 0x030405, Rule = 0x2c3138, Print = 0xf0f1f2, Dim = 0x8a9098, Dead = 0x4a5058, Hue[] = {0xf2f3f4, 0xe8a24c, 0x9cc4e4, 0xd8685c};   // oscillator 1, 2, the filter, the noise
const VaultMachine &M() { return vaultMask1(); }
int place(const VaultPatch &p, int k) { return mkNative(k, p.v[size_t(k)]); }
bool dead(const VaultPatch &p, int k) { return k != MkVolume && k != MkVoices && M().idle(p.v.data(), k); }
bool running(const VaultState &g) { return g.view.voice[8] >= 0; }
void window(Canvas &c, float x, float y, float w, float h) { smoothBox(c, x, y, w, h, 8, Glass); smoothFrame(c, x, y, w, h, 8, 2, Rule); }
void column(Canvas &c, int x, float a, float b, uint32_t col) {   // one column of a curve, its ends as soft as they fall
  if (x < 0 || x >= c.w) return; const int from = std::max(0, int(std::floor(a))), to = std::min(c.h - 1, int(std::ceil(b)) - 1); for (int y = from; y <= to; ++y) { const float t = std::min(b, float(y + 1)) - std::max(a, float(y)); auto &p = c.pixels[size_t(y) * size_t(c.w) + size_t(x)]; p = t >= .999f ? col | 0xff000000u : blend(p & 0xffffff, col, std::clamp(t, 0.f, 1.f)) | 0xff000000u; }
}
template <class F> void curve(Canvas &c, float x, float y, float w, float h, float thick, uint32_t col, F &&at) {   // at(0 .. 1) gives -1 .. 1; its jumps are drawn
  const int n = int(w); const float mid = y + h / 2, up = h / 2 - thick / 2; float was = at(0.f); for (int i = 0; i < n; ++i) { const float now = at((float(i) + .5f) / float(n)), a = mid - std::max(was, now) * up, b = mid - std::min(was, now) * up; column(c, int(x) + i, a - thick / 2, b + thick / 2, col); was = now; }
}
// An oscillator's mask now, and where it set out
int maskOf(const VaultState &g, int n) { const float live = g.view.voice[size_t(8 + n)]; return running(g) && live >= 0 ? std::clamp(int(live), 0, 511) : place(g.patch, mkOsc(n, MkMask)); }
void wave(Canvas &c, int mask, float x, float y, float w, float h, float thick, uint32_t col, float turns = 1) { curve(c, x, y, w, h, thick, col, [&](float t) { t *= turns; return mkAt(mask, t - std::floor(t)); }); }
void bits(Canvas &c, int mask, int ghost, float x, float y, float w, float h, uint32_t col) {   // nine, the highest on the left
  const float one = w / 9; for (int k = 0; k < 9; ++k) { const int bit = 256 >> k; const bool on = mask & bit; smoothBox(c, x + float(k) * one + 4, y, one - 8, h, 6, on ? col : 0x14171b); if (!on) smoothFrame(c, x + float(k) * one + 4, y, one - 8, h, 6, 2, ghost & bit ? dimmed(col, .55f) : Rule); }
}
void oscPicture(Canvas &c, const VaultState &g, int n) {
  window(c, 12, 56, 1000, 458); const int set = place(g.patch, mkOsc(n, MkMask)), now = maskOf(g, n), far = place(g.patch, mkOsc(n, MkStart)); const bool there = !dead(g.patch, mkOsc(n, MkMask)); const uint32_t col = there ? Hue[n] : dimmed(Hue[n], .3f); smoothLine(c, 32, 236, 992, 236, 1, Rule);
  if (far && there) wave(c, std::clamp(set + far, 0, 511), 32, 76, 960, 320, 2, dimmed(Hue[n], .22f)); wave(c, now, 32, 76, 960, 320, 5, col); bits(c, now, set, 190, 428, 804, 68, col); centre(c, 104, 482, 140, std::to_string(now), 62, there ? Print : Dead);
}
float passed(const VaultPatch &p, float hz, float cut) {   // how much of hz comes through
  const auto one = [&](float f, int kind, float k) { const float r = hz / std::max(20.f, f), den = std::sqrt((1 - r * r) * (1 - r * r) + k * k * r * r) + 1e-5f; return (kind == MfLow ? 1 : kind == MfHigh ? r * r : kind == MfBand ? k * r : std::fabs(1 - r * r)) / den; }; const float res = 1 - float(place(p, MkResonance)) * .03226f; float m = one(cut, place(p, MkFilter), std::max(.06f, res * res * 1.4f));
  if (const int e = place(p, MkExtra)) m *= e == 1 ? one(cut, place(p, MkFilter), 1) : one(mask1Extra(e), e < 9 ? MfLow : MfHigh, 1); return m;
}
float cutHz(int cut) { return std::clamp(std::pow(float(cut + 12) / 127, 3.f) * 18149.f, 27.f, 18000.f); }
void filterPicture(Canvas &c, const VaultState &g) {
  window(c, 12, 56, 1000, 314); const auto draw = [&](int cut, float thick, uint32_t col) { const float hz = cutHz(cut); curve(c, 32, 72, 960, 282, thick, col, [&](float t) { return std::clamp(.35f + .75f * std::log10(std::max(1e-4f, passed(g.patch, 25 * std::exp2(t * 9.5f), hz))), -1.f, 1.f); }); };
  for (int n = 1; n < 10; ++n) smoothLine(c, 32 + 960 * std::log2(float(40 << n) / 50) / 9.5f, 72, 32 + 960 * std::log2(float(40 << n) / 50) / 9.5f, 354, 1, 0x15181c); const int cut = place(g.patch, MkCutoff), by = place(g.patch, MkFilterEnv); if (by) { draw(std::clamp(cut + by, 0, 115), 2, dimmed(Hue[2], .35f)); const float e = running(g) ? std::clamp(g.view.voice[14], 0.f, 1.f) : 0; draw(std::clamp(cut + int(std::lround(float(by) * e)), 0, 115), 5, Hue[2]); } else draw(cut, 5, Hue[2]);
  if (!dead(g.patch, MkNoiseRate)) { uint32_t d = 77; const int every = 1 + (place(g.patch, MkNoiseRate) - 1) / 3; float v = 0; for (int i = 0; i < 960; ++i) { if (i % std::max(2, every) == 0) { d ^= d << 13; d ^= d >> 17; d ^= d << 5; v = float(d >> 8) / 8388608.f - 1; } column(c, 32 + i, 332 - 16 * v - 1, 332 - 16 * v + 1, dimmed(Hue[3], .6f)); } }
}
void envelope(Canvas &c, const VaultPatch &p, int n, float x, float y, float w, float h, float thick, uint32_t col, float now) {
  static constexpr float held[16] = {0, .007f, .01f, .02f, .03f, .05f, .075f, .1f, .15f, .2f, .3f, .4f, .5f, .75f, .8f, 1}; const auto at = [&](int k) { return place(p, mkEnv(n, k)); }; const float a = .03f + .27f * float(at(MkAttack)) / 15, d = a + .08f + .24f * float(at(MkDecay)) / 15, hold = d + .08f, s = held[size_t(std::clamp(at(MkSustain), 0, 15))], r = .05f + .25f * float(at(MkRelease)) / 15; const bool again = at(MkAgain);
  curve(c, x, y, w, h, thick, col, [&](float t) { float v; if (again && t < hold) { const float one = hold / 3, q = std::fmod(t, one) / one, rise = a / d; v = q < rise ? std::max(t < one ? 0.f : s, 0.f) + (1 - (t < one ? 0.f : s)) * q / rise : s + (1 - s) * std::exp(-3 * (q - rise) / (1 - rise)); } else v = t < a ? t / a : t < hold ? s + (1 - s) * std::exp(-4 * (t - a) / (d - a)) : s * std::exp(-4 * (t - hold) / r); return 2 * v - 1; }); if (now >= 0) smoothDisc(c, x + w + 10, y + h - 3 - std::clamp(now, 0.f, 1.f) * (h - 6), 7, VaultAccent);
}
void envsPicture(Canvas &c, const VaultState &g) {
  static const char *const name[] = {"OSC 1", "OSC 2", "FILTER", "NOISE"}; for (int n = 0; n < 4; ++n) { const float y = 56 + float(n) * 162; const bool off = dead(g.patch, mkEnv(n, MkAttack)); window(c, 12, y, 312, 154); envelope(c, g.patch, n, 24, y + 42, 270, 102, 4, off ? Dead : Hue[n], !off && running(g) ? g.view.voice[size_t(12 + n)] : -1); text(c, 26, y + 30, 280, name[n], 24, off ? Dead : Hue[n]); }
}
float lfoAt(int shape, float t) { const float f = t - std::floor(t); switch (shape) { case MwSquare: return f < .5f ? 1.f : -1.f; case MwUp: return 2 * f - 1; case MwDown: return 1 - 2 * f; case MwSaws: { const float q = f * 2 - std::floor(f * 2); return (f < .5f ? 1.f : -1.f) * (1 - q); } case MwStep: { static constexpr float s[] = {.25f, .75f, .25f, .9f, -.25f, -.75f, -.25f, -.9f}; return s[int(f * 8) & 7]; } case MwHalf: return 2 * std::fabs(std::sin(Pi * f)) - 1; case MwRandom: { static constexpr float s[] = {.3f, -.7f, .9f, -.2f, .5f, -1, .1f, -.5f}; return s[int(t * 4) & 7]; } default: return std::sin(2 * Pi * f); } }
void lfosPicture(Canvas &c, const VaultState &g) {
  for (int n = 0; n < 2; ++n) { const float y = 56 + float(n) * 228, d = float(place(g.patch, mkLfo(n, MkDepth))) / 15; const bool off = dead(g.patch, mkLfo(n, MkSpeed)); const int shape = place(g.patch, mkLfo(n, MkWave)); window(c, 12, y, 312, 218); text(c, 26, y + 32, 280, n ? "LFO 2" : "LFO 1", 24, off ? Dead : Hue[n]); curve(c, 24, y + 46, 268, 158, 4, off ? Dead : Hue[n], [&](float t) { return lfoAt(shape, t * 2) * (.15f + .85f * d); }); if (!off && running(g)) smoothDisc(c, 306, y + 125 - std::clamp(g.view.voice[size_t(10 + n)], -1.f, 1.f) * 72, 8, VaultAccent); }
  window(c, 12, 540, 312, 156); const float from = float(place(g.patch, MkPitchFrom)) / 48, to = float(place(g.patch, MkPitchTo)) / 48, fast = 3 + float(place(g.patch, MkPitchTime)) * .6f; const bool off = dead(g.patch, MkPitchTime); text(c, 26, 570, 280, "PITCH", 24, off ? Dead : Print); smoothLine(c, 24, 622, 312, 622, 1, Rule); curve(c, 24, 560, 288, 124, 4, off ? Dead : Print, [&](float t) { return t < .6f ? from * std::exp(-fast * t) : to * (1 - std::exp(-fast * (t - .6f))); });
}
void effectsPicture(Canvas &c, const VaultState &g) {   // what each does to a wave
  const auto &p = g.patch; const int kind = place(p, MkEffect); const float set = float(place(p, MkSetting) - 1) / 15, much = float(place(p, MkSend)) / 20, drive = float(place(p, MkDrive)) / 20, mix = float(place(p, MkDirtMix)) / 20; const int n = dead(p, mkOsc(0, MkMask)) ? 1 : 0, mask = maskOf(g, n); const auto dry = [&](float t) { t = t * 2; return mkAt(mask, t - std::floor(t)) * .8f; };
  const auto pane = [&](float x, const char *name, bool off, uint32_t col, auto wet) { window(c, x, 56, 494, 430); text(c, x + 18, 92, 460, name, 26, off ? Dead : col); curve(c, x + 20, 110, 454, 356, 2, 0x343a42, dry); curve(c, x + 20, 110, 454, 356, 4, off ? Dead : col, wet); };
  const auto send = [&](float t) { const float x = dry(t); float y = x; switch (kind) { case MeChorus: y = .5f * (dry(std::fmod(t + .03f + .05f * set, 1.f)) + dry(std::fmod(t + 1 - .02f - .05f * set, 1.f))); break; case MeCrush: y = std::clamp(x * (1.5f + 5 * set) * drive, -.9f, .9f); break; case MeBits: { const float s = 3 + 9 * (1 - set); y = std::round(x * s) / s; break; } default: y = x * std::sin(2 * Pi * t * (3 + 14 * set)); } return x + (y - x) * much; };
  pane(12, M().param[MkEffect].words[kind], dead(p, MkSetting), Hue[1], send); pane(518, "DIRT", dead(p, MkDirt), Hue[3], [&](float t) { const float x = send(t), y = std::tanh(x * (2 + 5 * float(place(p, MkDirt)) / 16) * drive) * .95f; return x + (y - x) * mix; });
}
void handPicture(Canvas &c, const VaultState &) { for (int k = 0; k < 3; ++k) window(c, 12 + float(k) * 335, 56, 330, 400); }

// ---- the little pictures of what is chosen
void picture(Canvas &c, const VaultState &g, int k, float x, float y, float w, float h, uint32_t col) {   // (x, y: its middle)
  const int at = place(g.patch, k); const float a = x - w / 2, b = y - h / 2;
  if (k < MkFilter) { curve(c, a, b, w, h, 4, col, [&](float t) { t *= 2.4f; return at == MoOnce ? (t < 1 ? 1 - 2 * t : -1.f) : at == MoAgain ? 1 - 2 * (t - std::floor(t)) : 1 - 2 * std::fabs(t - 2 * std::floor(t / 2 + .5f)); }); return; }
  if (k == MkFilter || k == MkExtra) { const int kind = k == MkFilter ? at : at == 1 ? place(g.patch, MkFilter) : at == 0 ? -1 : at < 9 ? int(MfLow) : int(MfHigh); const float mid = k == MkExtra && at > 1 ? .12f + .76f * std::clamp(std::log2(mask1Extra(at) / 40) / 9, 0.f, 1.f) : .5f; curve(c, a, b, w, h, 4, col, [&](float t) { if (kind < 0) return .4f; const float r = std::exp2((t - mid) * 7), k2 = .7f, den = std::sqrt((1 - r * r) * (1 - r * r) + k2 * k2 * r * r) + 1e-5f, m = (kind == MfLow ? 1 : kind == MfHigh ? r * r : kind == MfBand ? k2 * r : std::fabs(1 - r * r)) / den; return std::clamp(1.1f * std::min(1.4f, m) - .95f, -1.f, 1.f); }); return; }
  if (k >= MkLfos && k < MkPitchFrom) { curve(c, a, b, w, h, 4, col, [&](float t) { return lfoAt(at, t * 2); }); return; }
  if (k == MkEffect) curve(c, a, b, w, h, 4, col, [&](float t) { const float s = std::sin(4 * Pi * t); return at == MeChorus ? .6f * s + .4f * std::sin(5 * Pi * t + .7f) : at == MeCrush ? std::clamp(s * 3, -.85f, .85f) : at == MeBits ? std::round(s * 2.4f) / 2.4f : s * std::sin(22 * Pi * t); });
}
void dial(Canvas &c, const VaultParam &q, float v, float x, float y, float r, uint32_t col) {   // a knob in a ring of lights
  constexpr int Dots = 21; const bool both = q.unit == VuBipolar || q.unit == VuSemis || q.unit == VuCents; const auto turn = [](float t) { return (225 - 270 * t) * Pi / 180; };
  for (int k = 0; k < Dots; ++k) { const float t = float(k) / (Dots - 1), a = turn(t); const bool on = both ? (t >= std::min(v, .5f) - .02f && t <= std::max(v, .5f) + .02f) : t <= v + .001f && v > .004f; smoothDisc(c, x + std::cos(a) * r, y - std::sin(a) * r, on ? 3.2f : 2, on ? col : Rule); } const float a = turn(v), k = r - 9; smoothDisc(c, x, y, k, 0x1a1e24); smoothLine(c, x + std::cos(a) * k * .35f, y - std::sin(a) * k * .35f, x + std::cos(a) * k * .9f, y - std::sin(a) * k * .9f, 4, col);
}
bool target(int k) { return k == MkVelocityTo || k == MkWheelTo || k == MkTouchTo || k == mkLfo(0, MkTo) || k == mkLfo(1, MkTo); }
void control(Canvas &c, const VaultState &g, int k) {
  const auto &q = M().param[k]; float x, y; M().place(k, x, y); const int s = q.section, i = k - M().section[s].first; const bool on = g.at == k, off = dead(g.patch, k), flat = s == MkInLfos && i < 12; float w = 138, h = 156;
  if (s == MkInFilter) { w = i < 5 ? 194.f : 244.f; } else if (s == MkInEnvs) { w = 130; h = 154; } else if (s == MkInLfos) { w = 216; h = i < 12 ? 102.f : 156.f; } else if (s == MkInEffects) w = 160; else if (s == MkInHand) { w = i < 6 ? 306.f : 194.f; h = i < 6 ? 182.f : 190.f; }
  const uint32_t hue = s < MkInFilter ? Hue[s] : s == MkInFilter ? i < 6 ? Hue[2] : Hue[3] : s == MkInEnvs ? Hue[i / MkEnvKeys] : s == MkInLfos && i < 12 ? Hue[i / MkLfoKeys] : s == MkInEffects ? i < 3 ? Hue[1] : Hue[3] : Print, col = off ? Dead : blend(hue, VaultAccent, g.lit[size_t(k)]); if (on) { smoothBox(c, x - w / 2, y - h / 2, w, h, 8, 0x14202b); smoothFrame(c, x - w / 2, y - h / 2, w, h, 8, 4, VaultAccent); } const std::string value = vaultValueText(g.patch, k); const float v = g.patch.v[size_t(k)];
  const auto lamps = [&](float mx, float my, float wide) { const int n = q.steps, now = place(g.patch, k); for (int t = 0; t < n; ++t) smoothBox(c, mx - wide / 2 + float(t) * wide / float(n), my - (t == now ? 16.f : 5.f), std::max(5.f, wide / float(n) - 3), t == now ? 32.f : 10.f, 2, t == now ? col : Rule); };
  if (flat) { const float mx = x - w / 2 + 52; if (!q.steps) dial(c, q, v, mx, y, 34, col); else if (target(k)) lamps(mx, y, 84); else picture(c, g, k, mx, y, 78, 56, col); text(c, x - w / 2 + 104, y - 10, w - 110, q.label, 21, off ? Dead : on ? VaultAccent : Dim); text(c, x - w / 2 + 104, y + 24, w - 110, value, 27, off ? Dead : Print); }
  else {
    const float top = y - h / 2, foot = y + h / 2; centre(c, x, top + 25, w - 12, q.label, 22, off ? Dead : on ? VaultAccent : Dim); centre(c, x, foot - 13, w - 12, value, s == MkInHand ? 32.f : 28.f, off ? Dead : Print); const float mid = (top + 32 + foot - 40) / 2, room = foot - top - 78;
    if (k >= MkEnvs && k < MkLfos && (k - MkEnvs) % MkEnvKeys == MkAgain) { const bool is = place(g.patch, k); smoothBox(c, x - 34, mid - 17, 68, 34, 17, is ? col : 0x1a1e24); smoothDisc(c, x + (is ? 17.f : -17.f), mid, 12, is ? Glass : Dead); } else if (!q.steps) dial(c, q, v, x, mid + 2, std::min(44.f, room * .5f), col); else if (target(k)) lamps(x, mid, 240); else picture(c, g, k, x, mid, std::min(w - 28, 120.f), room * .82f, col);
  }
  for (auto &t : g.patch.stick) if (t.param == k) smoothDisc(c, x + w / 2 - 13, y - h / 2 + 13, 5, Bone);
}
void panel(Canvas &c, const Editor &, VaultState &g) {
  smoothBox(c, 0, 46, Wide, High - 46, 0, Face); g.at = std::clamp(g.at, 0, M().params - 1); const int d = M().param[g.at].section;
  switch (d) { case MkInOne: case MkInTwo: oscPicture(c, g, d); break; case MkInFilter: filterPicture(c, g); break; case MkInEnvs: envsPicture(c, g); break; case MkInLfos: lfosPicture(c, g); break; case MkInEffects: effectsPicture(c, g); break; default: handPicture(c, g); }
  const auto &s = M().section[d]; for (int k = s.first; k < s.first + s.count; ++k) if (k != g.at) control(c, g, k); control(c, g, g.at);
  static const char *const names[MkSections] = {"OSC 1", "OSC 2", "FILTER", "ENVS", "LFOS", "EFFECTS", "HAND"}; for (int k = 0; k < MkSections; ++k) { const float x = 12 + float(k) * 143.3f, w = 139; const bool on = k == d, there = k > MkInTwo || !dead(g.patch, mkOsc(k, MkMask)); const uint32_t hue = k < 2 ? Hue[k] : Print; smoothBox(c, x, 714, w, 44, 6, on ? 0x223140 : 0x101317); if (on) smoothFrame(c, x, 714, w, 44, 6, 3, VaultAccent); centre(c, x + w / 2, 746, w - 12, names[k], 28, there ? hue : dimmed(hue, .3f)); }
}
void portrait(Canvas &c, float x, float y, float w, float h) {   // three waves of one sine, each over its bits
  static KeptCanvas card; if (card.c.w != int(w)) { Canvas t{int(w), int(h)}; t.rect(0, 0, t.w, t.h, 0x000000); smoothBox(t, 0, 0, w, h, 8, Face); static constexpr int mask[] = {154, 47, 85}; for (int n = 0; n < 3; ++n) { const float one = (h - 24) / 3, top = 14 + float(n) * one, wide = w * .62f; wave(t, mask[n], 20, top, wide, one - 14, 4, Hue[n]); bits(t, mask[n], 0, wide + 36, top + one * .22f, w - wide - 52, one * .42f, Hue[n]); } card.c = std::move(t); }
  for (int j = 0; j < card.c.h; ++j) std::memcpy(&c.pixels[size_t(int(y) + j) * Wide + size_t(x)], &card.c.pixels[size_t(j) * size_t(card.c.w)], size_t(card.c.w) * 4);
}
void thumb(Canvas &c, const VaultPatch &p, float x, float y, float w, float h) {   // its waves
  for (int n = 1; n >= 0; --n) if (place(p, mkOsc(n, MkLevel))) wave(c, place(p, mkOsc(n, MkMask)), x + 2, y + 2, w - 4, h - 4, 2, Hue[n]); if (!place(p, mkOsc(0, MkLevel)) && !place(p, mkOsc(1, MkLevel))) envelope(c, p, 3, x + 2, y + 4, w - 4, h - 8, 3, Hue[3], -1);
}
} // namespace
const VaultLook vaultMask1Look = {panel, portrait, thumb};
} // namespace amalthea
