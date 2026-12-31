// SPDX-License-Identifier: GPL-3.0-or-later
// The Synclavier II's panel after its keyboard unit: a red digital display, one large silver knob, rows of black buttons with a
// red lamp each, and four PARTIAL SELECT buttons. One partial timbre at a time, the one in hand; what is common to all below it.
#include "vault_synclavier.hpp"
#include "kept_canvas.hpp"
#include "vault_ui.hpp"
#include <cstring>
namespace amalthea {
using namespace vault_look;
namespace {
constexpr uint32_t Face = 0x0c0d0f, Inset = 0x141619, Edge = 0x303439, Print = 0xf0f1f2, Key = 0x1d2024, KeyLit = 0x2b3036, Red = 0xff3b2a, RedDim = 0x3a100c, Digit = 0xff4a35, Ghost = 0x1f0806;
constexpr float EnvY = 315, TuneY = 395, MoveY = 475, HarmY = 634, CommonY = 709, Tall = 54;   // the middle of each row
struct Spot { float x, y, w; };
// where each button is, by its number in a partial or among the common ones
Spot spot(int q) {
  if (q < SpRatio) return {52 + float(q % 6) * 81 + (q >= SpHDelay ? 512.f : 0.f), EnvY, 77}; if (q < SpVibWave) return {66 + float(q - SpRatio) * 111.5f, TuneY, 107}; if (q < SpHarmonic) return {55 + float(q - SpVibWave) * 91.4f, MoveY, 87}; return {33 + float(q - SpHarmonic) * 41.65f, HarmY, 39};
}
Spot common(int k) { return {49 + float(k - ScVelVolume) * 77.2f, CommonY, 73}; }
Spot spotOf(int k) { return k >= ScVelVolume ? common(k) : spot(k % SpCount); }
int shown = 0;   // the partial on the panel while the hand is on what is common
int partialOf(int k) { if (k < ScVelVolume) shown = k / SpCount; return shown; }
const char *const EnvNames[] = {"Delay", "Attack", "Decay", "Final", "Peak", "Sustain"}, *const TuneNames[] = {"FM Ratio", "Ratio Fine", "Pitch", "Tuning", "Fine Tune", "Chorus", "Volume", "Decay Adj", "Harm Adj"}, *const MoveNames[] = {"Wave", "Rate", "Depth", "Attack", "Mode", "Center", "Rate", "Depth", "Frames", "Waves", "Splice"}, *const CommonNames[] = {"Vel Vol", "Vel FM", "Prs Vol", "Prs FM", "Prs Vib", "Decays", "Phases", "Poly", "Glide", "Rate", "Chorus", "Tune", "Volume"};
const char *name(int k) { if (k >= ScVelVolume) return CommonNames[k - ScVelVolume]; const int q = k % SpCount; return q < SpRatio ? EnvNames[q % 6] : q < SpVibWave ? TuneNames[q - SpRatio] : q < SpHarmonic ? MoveNames[q - SpVibWave] : ""; }
void head(Canvas &c, float x0, float x1, float y, const char *s) { const float w = smoothWidth(s, 19); smoothLine(c, x0, y, x1, y, 1.6f, Edge); smoothBox(c, x0 + 12, y - 9, w + 16, 18, 0, Face); smoothText(c, x0 + 20, y + 7, s, 19, Print); }
const Canvas &still() {
  static KeptCanvas drawn; const Canvas &face = drawn.of([] {
    Canvas c(Wide, High); c.rect(0, 0, Wide, High, 0x000000); smoothBox(c, 4, 48, 1016, 716, 8, Face); smoothFrame(c, 4, 48, 1016, 716, 8, 2, Edge);
    smoothBox(c, 14, 58, 560, 108, 6, 0x000000); smoothFrame(c, 14, 58, 560, 108, 6, 2, Edge); smoothBox(c, 584, 58, 148, 108, 6, 0x000000); smoothFrame(c, 584, 58, 148, 108, 6, 2, Edge);
    text(c, 838, 162, 172, "Synclavier II", 27, Print);
    head(c, 12, 502, 181, "VOLUME ENVELOPE"); head(c, 524, 1012, 181, "HARMONIC ENVELOPE"); head(c, 12, 676, 356, "TUNING"); head(c, 684, 1012, 356, "LEVEL"); head(c, 12, 370, 436, "VIBRATO"); head(c, 378, 736, 436, "STEREO"); head(c, 744, 1012, 436, "TIMBRE FRAMES"); head(c, 12, 1012, 516, "HARMONICS"); head(c, 12, 392, 669, "REAL TIME EFFECTS"); head(c, 400, 1012, 669, "TIMBRE");
    for (float x : {14.f, 526.f}) smoothBox(c, x, 193, 486, 90, 4, 0x000000); return c;
  });
  return face;
}
void knob(Canvas &c, float x, float y, float r, float v, bool hot) {
  auto at = [&](float t) { return (-.78f + 1.56f * std::clamp(t, 0.f, 1.f)) * Pi; }; for (int i = 0; i <= 20; ++i) { const float a = at(float(i) / 20); smoothLine(c, x + std::sin(a) * (r + 5), y - std::cos(a) * (r + 5), x + std::sin(a) * (r + 9), y - std::cos(a) * (r + 9), 2.4f, float(i) / 20 <= v + .001f ? Digit : 0x44484e); }
  smoothDisc(c, x, y + 3, r + 2, 0x030303); smoothDisc(c, x, y, r + 1, 0x5d6166); smoothDisc(c, x, y, r - 1, 0xa7abb0); smoothDisc(c, x, y, r - 6, 0xc9cdd1); smoothDisc(c, x, y, r - 12, 0xb8bcc1); const float a = at(v); smoothDisc(c, x + std::sin(a) * (r - 14), y - std::cos(a) * (r - 14), 6, hot ? 0x1d5f86 : 0x55595f);
}
void envelope(Canvas &c, const float *v, int p, bool harmonic, float x, float y, float w, float h, int hot) {   // time by its cube root, as the knobs go
  auto q = [&](int k) { return v[synPart(p, (harmonic ? SpHDelay : SpVDelay) + k)]; }; const float d = q(0) * w * .16f, a = q(1) * w * .24f + 2, i = q(2) * w * .27f + 2, f = q(3) * w * .27f + 2, peak = q(4), sus = q(5), x1 = x + d, x2 = x1 + a, x3 = x2 + i, x4 = std::max(x3 + 4, x + w - f); auto Y = [&](float s) { return y + h - s * h; };
  const uint32_t line = Digit; auto curve = [&](float a0, float s0, float a1, float s1) { float px = a0, py = Y(s0); for (int k = 1; k <= 14; ++k) { const float t = float(k) / 14, u = 1 - std::pow(1 - t, 2.4f), nx = a0 + (a1 - a0) * t, ny = Y(s0 + (s1 - s0) * u); smoothLine(c, px, py, nx, ny, 3.4f, line); px = nx; py = ny; } };
  smoothLine(c, x, Y(0), x + w, Y(0), 1.4f, 0x3a3d42); smoothLine(c, x, Y(0), x1, Y(0), 3.4f, line); smoothLine(c, x1, Y(0), x2, Y(peak), 3.4f, line); curve(x2, peak, x3, sus); smoothLine(c, x3, Y(sus), x4, Y(sus), 3.4f, line); curve(x4, sus, std::min(x + w, x4 + f), 0);
  const float kx[6] = {x1, x2, x3, std::min(x + w, x4 + f), x2, x4}, ks[6] = {0, peak, sus, 0, peak, sus}; for (int k = 0; k < 6; ++k) { const bool on = hot == k; smoothDisc(c, kx[k], Y(ks[k]), on ? 8 : 5, on ? VaultAccent : Print); }
}
void button(Canvas &c, const VaultState &g, int k, bool hot, float glow, bool stuck, bool dead) {
  const Spot s = spotOf(k); const float x = s.x - s.w / 2, y = s.y - Tall / 2; smoothBox(c, x, y, s.w, Tall, 5, hot ? VaultAccent : blend(Key, VaultAccent, glow * .6f)); smoothFrame(c, x, y, s.w, Tall, 5, 1.6f, hot ? VaultAccent : 0x43484f);
  centre(c, s.x, y + 21, s.w - 8, name(k), 19, hot ? 0x0b0d10 : dead ? 0x8a9098 : Print); centre(c, s.x, y + 45, s.w - 8, vaultValueText(g.patch, k), 21, hot ? 0x0b0d10 : dead ? 0x8a3a30 : Digit); if (stuck) smoothFrame(c, x - 2, y - 2, s.w + 4, Tall + 4, 7, 3, Bone);
}
void trace(Canvas &c, const float *v, int p, int frame, float x, float y, float w, float h, uint32_t col, float thick) { int co[SynHarmonics], ph[SynHarmonics]; uint8_t o[256]; synFrame(v, p, frame, co, ph); synWave(co, ph, o, !frame); const int n = std::max(16, std::min(128, int(w))); float px = x, py = y + h * (1 - float(o[0]) / 255); for (int i = 1; i <= n; ++i) { const float nx = x + w * float(i) / float(n), ny = y + h * (1 - float(o[(i * 256 / n) & 255]) / 255); smoothLine(c, px, py, nx, ny, thick, col); px = nx; py = ny; } }
void panel(Canvas &c, const Editor &, VaultState &g) {
  std::memcpy(c.pixels.data(), still().pixels.data(), size_t(Wide) * High * 4); const auto &m = vaultSynclavier(); const auto &t = g.patch; const float *v = t.v.data(); g.at = std::clamp(g.at, 0, m.params - 1); const int k = g.at, p = partialOf(k); const auto &q = m.param[k];
  auto stuck = [&](int id) { for (auto &s : t.stick) if (s.param == id) return true; return false; }; auto id = [&](int part) { return synPart(p, part); };
  // the display: what is in hand, in red
  std::string label = q.name; text(c, 28, 90, 532, label, 25, Digit); const std::string value = vaultValueText(t, k); ending(c, 560, 154, 520, value, 68, Digit); if (k < ScVelVolume) { smoothText(c, 28, 154, std::to_string(p + 1), 68, dimmed(Digit, .55f)); }
  // the wave of its carrier, and those of its timbre frames behind it
  if (const int n = synFrameCount(v, p); n > 1) for (int f = n - 1; f > 0; --f) trace(c, v, p, f, 592 + float(f) * 5, 66 + float(n - 1 - f) * 2, 132 - float(n) * 5, 78, dimmed(Digit, .28f), 1.4f); trace(c, v, p, 0, 592, 72, 132, 80, Digit, 3);
  knob(c, 784, 108, 37, q.steps ? float(vaultPlace(q, v[k])) / float(std::max(1, q.steps - 1)) : v[k], true);
  for (int i = 0; i < SynPartials; ++i) {   // PARTIAL SELECT
    const float x = 838 + float(i) * 44; const bool on = i == p, live = synSounds(v, i); smoothBox(c, x, 62, 40, 58, 5, on ? VaultAccent : Key); smoothFrame(c, x, 62, 40, 58, 5, 1.6f, on ? VaultAccent : 0x43484f); if (live) smoothDisc(c, x + 20, 74, 8, dimmed(Red, .4f)); smoothDisc(c, x + 20, 74, 5, live ? Red : RedDim); centre(c, x + 20, 112, 36, std::to_string(i + 1), 32, on ? 0x0b0d10 : live ? Print : 0x8a9098);
  }
  for (int i = 0; i < 16; ++i) { const float l = std::sqrt(std::clamp(g.view.voice[size_t(i)], 0.f, 1.f)); smoothBox(c, 838 + float(i) * 10.9f, 126, 8, 9, 1, blend(RedDim, Red, l)); }
  // both envelopes, over their buttons
  const int here = k < ScVelVolume ? k % SpCount : -1; envelope(c, v, p, false, 26, 204, 462, 68, here >= SpVDelay && here <= SpVSustain ? here : -1); envelope(c, v, p, true, 538, 204, 462, 68, here >= SpHDelay && here <= SpHSustain ? here - SpHDelay : -1);
  for (int i = 0; i < SpHarmonic; ++i) button(c, g, id(i), id(i) == k, g.lit[size_t(id(i))], stuck(id(i)), i != SpVolume && m.idle(v, id(i))); for (int i = ScVelVolume; i < SynclavierParams; ++i) button(c, g, i, i == k, g.lit[size_t(i)], stuck(i), m.idle(v, i));
  for (int h = 0; h < SynHarmonics; ++h) {   // twenty-four harmonics, a bar each over its button
    const int j = id(SpHarmonic + h); const Spot s = spot(SpHarmonic + h); const bool hot = j == k; const float x = s.x - 15, y = 529, tall = 84, l = std::clamp(v[j], 0.f, 1.f); smoothBox(c, x, y, 30, tall, 2, Ghost); const int cells = int(std::lround(l * 14)); for (int i = 0; i < std::max(l > .004f ? 1 : 0, cells); ++i) smoothBox(c, x, y + tall - 6 * float(i + 1), 30, 4.6f, 1, hot ? VaultAccent : Red);
    smoothBox(c, s.x - 19.5f, 617, 39, 34, 4, hot ? VaultAccent : blend(Key, VaultAccent, g.lit[size_t(j)] * .6f)); smoothFrame(c, s.x - 19.5f, 617, 39, 34, 4, 1.6f, hot ? VaultAccent : 0x43484f); centre(c, s.x, 642, 35, std::to_string(h + 1), 22, hot ? 0x0b0d10 : l > .004f ? Print : 0x8a9098); if (stuck(j)) smoothFrame(c, s.x - 21.5f, 615, 43, 38, 6, 3, Bone);
  }
}
void portrait(Canvas &c, float x, float y, float w, float h) {   // the whole of it, small, with a sound on it
  static KeptCanvas card; Canvas &small = card.c; if (small.w != int(w) || small.h != int(h)) {
    VaultState g; g.patch.machine = VmSynclavier; vaultRecall(g.patch, VmSynclavier, 0); g.at = SpHPeak; const int was = shown; Canvas big(Wide, High); Editor e; panel(big, e, g); shown = was; small = Canvas(int(w), int(h)); const float top = 48, tall = 720, scale = std::min(w / 1024.f, h / tall), ox = (w - 1024 * scale) / 2, oy = (h - tall * scale) / 2, step = 1 / scale;
    for (int j = 0; j < int(h); ++j) for (int i = 0; i < int(w); ++i) { const float u = (float(i) - ox) * step, t = (float(j) - oy) * step; uint32_t &o = small.pixels[size_t(j) * size_t(small.w) + size_t(i)]; o = 0xff07090c; if (u < 0 || t < 0 || u >= 1024 || t >= tall) continue; float s[3]{}, n = 0; for (float b = 0; b < step; b += 1) for (float a = 0; a < step; a += 1) { const int px = std::min(1023, int(u + a)), py = std::min(767, int(top + t + b)); const uint32_t q = big.pixels[size_t(py) * Wide + size_t(px)]; for (int k = 0; k < 3; ++k) s[k] += float(q >> (8 * k) & 255); n += 1; } o = 0xff000000u | uint32_t(s[2] / n) << 16 | uint32_t(s[1] / n) << 8 | uint32_t(s[0] / n); }
  }
  for (int j = 0; j < small.h; ++j) std::memcpy(&c.pixels[size_t(int(y) + j) * Wide + size_t(x)], &small.pixels[size_t(j) * size_t(small.w)], size_t(small.w) * 4);
}
void thumb(Canvas &c, const VaultPatch &p, float x, float y, float w, float h) {   // each partial: its wave, how loud it is and how deep its FM goes, in time
  const float *v = p.v.data(), one = w / 4; for (int i = 0; i < SynPartials; ++i) {
    const float px = x + one * float(i); if (!synSounds(v, i)) { smoothLine(c, px + 2, y + h - 2, px + one - 4, y + h - 2, 1.4f, 0x3a3d42); continue; } trace(c, v, i, 0, px + 1, y + 1, one - 5, h * .42f, 0xd8dade, 1.4f);
    for (int e = 0; e < 2; ++e) { auto q = [&](int k) { return v[synPart(i, (e ? SpHDelay : SpVDelay) + k)]; }; const float a = q(1) * one * .3f, d = q(2) * one * .35f, r = q(3) * one * .3f, tall = h * .48f, b = y + h - 1, top = b - tall * q(4), s = b - tall * q(5); const uint32_t col = e ? VaultAccent : Digit; if (e && q(4) < .003f && q(5) < .003f) continue; smoothLine(c, px + 1, b, px + 1 + a, top, 1.6f, col); smoothLine(c, px + 1 + a, top, px + 1 + a + d, s, 1.6f, col); smoothLine(c, px + 1 + a + d, s, std::max(px + 1 + a + d, px + one - 4 - r), s, 1.6f, col); smoothLine(c, std::max(px + 1 + a + d, px + one - 4 - r), s, px + one - 3, b, 1.6f, col); }
  }
}
} // namespace
void synPlace(int k, float &x, float &y) { const Spot s = spotOf(std::clamp(k, 0, SynclavierParams - 1)); x = s.x; y = std::min(s.y, 399.f); if (s.y >= 480) y = 440; }
int synRow(int k, int d) {   // the row above or below on the panel, at the nearest place; round at the ends
  const int p = partialOf(k); static const float rows[] = {EnvY, TuneY, MoveY, HarmY, CommonY}; const Spot at = spotOf(k); int r = 0; for (int i = 0; i < 5; ++i) if (at.y == rows[i]) r = i; r = (r + d + 5) % 5; int best = k; float near = 1e9f;
  for (int i = 0; i < SpCount + SynclavierParams - ScVelVolume; ++i) { const int q = i < SpCount ? synPart(p, i) : ScVelVolume + i - SpCount; const Spot s = spotOf(q); if (s.y == rows[r] && std::fabs(s.x - at.x) < near) { near = std::fabs(s.x - at.x); best = q; } } return best;
}
int synPress(int k) { return k >= ScVelVolume ? k : synPart((k / SpCount + 1) % SynPartials, k % SpCount); }   // ENTER: PARTIAL SELECT
const VaultLook vaultSynclavierLook = {panel, portrait, thumb};
} // namespace amalthea
