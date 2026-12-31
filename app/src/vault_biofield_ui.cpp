// SPDX-License-Identifier: GPL-3.0-or-later
// The Biofield's panel, the black one: its display with the two dials under it, the matrix of parameters with its lamps and its
// four dials. As on the instrument a control is either in the matrix, on the dial under its column, or on a page of the display.
#include "vault_biofield.hpp"
#include "kept_canvas.hpp"
#include "vault_ui.hpp"
#include <cstring>
namespace amalthea {
using namespace vault_look;
namespace {
constexpr uint32_t Face = 0x0f1012, Inset = 0x1b1d20, Edge = 0x33363a, Print = 0xe8e9ea, Sage = 0xa9c4a4, SageInk = 0x101410, Faint = 0x4a4e53, Glass = 0x0a0f0d, Pixel = 0xd6e6da, Half = 0x5d7066, Low = 0x1c2622;
constexpr const float (&Col)[4] = BloPanelX, (&Rows)[6] = BloPanelY; constexpr float DialY = 604, LeftDial[2] = {216, 398}, LeftY = 484;
constexpr float Lx = 130, Ly = 78, Lw = 352, Lh = 308;   // the display
const VaultMachine &M() { return vaultBiofield(); }
struct Line3 { const char *name[4]; int leds; const char *led[4]; };
void wave(Canvas &c, float x, float y, float w, float h, const float *v, int n, uint32_t col, float thick) { for (int i = 1; i < n; ++i) smoothLine(c, x + w * float(i - 1) / float(n - 1), y - v[i - 1] * h, x + w * float(i) / float(n - 1), y - v[i] * h, thick, col); }
void tag(Canvas &c, float mid, float y, const char *s, float x0, float x1) { const float w = smoothWidth(s, 21) + 26; smoothLine(c, x0, y, x1, y, 2, dimmed(Sage, .55f)); smoothBox(c, mid - w / 2, y - 14, w, 28, 5, Sage); centre(c, mid, y + 7.5f, w, s, 21, SageInk); }
void metal(Canvas &c, float x, float y, float r) { smoothDisc(c, x + 2, y + 5, r + 3, 0x040405); smoothDisc(c, x, y, r + 2, 0x3a3d41); smoothDisc(c, x, y, r, 0x8f9499); smoothDisc(c, x, y, r - 4, 0xb9bec3); smoothDisc(c, x, y, r - 9, 0xa3a8ad); }
void key(Canvas &c, float x, float y) { smoothBox(c, x - 27, y - 14, 54, 28, 14, 0x55595e); smoothBox(c, x - 24, y - 11, 48, 22, 11, 0x24262a); smoothRing(c, x, y, 8, 1.6f, 0x6a6f75); }
const Canvas &still() {
  static KeptCanvas drawn; const Canvas &face = drawn.of([] {
    Canvas c(Wide, High); c.rect(0, 0, Wide, High, 0x000000); smoothBox(c, 4, 48, 1016, 716, 12, Face); smoothFrame(c, 4, 48, 1016, 716, 12, 2, Edge); smoothBox(c, 16, 60, 484, 344, 6, Inset); smoothFrame(c, 16, 60, 484, 344, 6, 1.6f, Edge);
    smoothBox(c, Lx - 8, Ly - 8, Lw + 16, Lh + 16, 6, 0x050606); smoothBox(c, Lx - 2, Ly - 2, Lw + 4, Lh + 4, 3, Glass); smoothFrame(c, 118, 402, 382, 162, 8, 2, Edge); smoothBox(c, 124, 396, 370, 12, 0, Inset);
    metal(c, 70, 158, 33); text(c, 84, 104, 40, "MIDI", 15, Print); key(c, 70, 270); centre(c, 70, 310, 90, "Play", 19, Print); centre(c, 70, 668, 112, "System Volume", 17, Print);
    text(c, 128, 668, 372, "biofield", 104, Print); ending(c, 492, 700, 240, "SYNTHESIZER", 26, Print); ending(c, 1000, 744, 220, "amalthea", 46, 0xb8bcc0);
    tag(c, 805, 78, "Oscillators", 516, 1010); tag(c, 805, 194, "Filters", 516, 1010); tag(c, 805, 300, "Modulation", 516, 1010); tag(c, 703, 470, "Effects", 516, 800); tag(c, 907, 470, "Arpeggiator", 812, 1010);
    for (float y : {128.f, 244.f, 376.f, 504.f}) key(c, 526, y); for (int r = 0; r < 6; ++r) for (int k = 0; k < 3; ++k) smoothLine(c, (Col[k] + Col[k + 1]) / 2, Rows[r] - 15, (Col[k] + Col[k + 1]) / 2, Rows[r] + 15, 1.6f, dimmed(Sage, .45f)); smoothLine(c, 604, 376, 1010, 376, 1.4f, dimmed(Sage, .35f)); smoothLine(c, 604, 421, 1010, 421, 1.4f, dimmed(Sage, .35f)); centre(c, 526, 542, 80, "Shift", 17, Sage);
    for (float x : Col) metal(c, x, DialY, 36); return c;
  });
  return face;
}
const char *const Names[6][4] = {{"Shape", "Semitone", "Detune", "Level"}, {"Cutoff", "Resonance", "Type", "Env Amount"}, {"Attack", "Decay", "Sustain", "Release"}, {"Shape 1", "Speed 1", "Shape 2", "Speed 2"}, {"Select", "Source", "Amount", "Destination"}, {"Mix 1", "Mix 2", "Mode", "Clock"}};
// the row its section has in the matrix, for the dials while the hand is on a page of the display
BloPage dialsOf(int k) {
  if (k < BbSync) return biofieldPage(k - k % BoCount); if (k < BloFilterBase) return biofieldPage(BoShape); if (k < BbRouting) return biofieldPage(bloFilter(k >= BloFilter2Base, 0)); if (k == BbRouting) return biofieldPage(bloFilter(1, 0)); if (k < bloEnv(2, 0)) return biofieldPage(bloEnv((k - BloEnvBase) / BeCount, 0)); if (k < BloLfoBase) return biofieldPage(bloEnv(1, 0)); if (k < BloMatrixBase) return biofieldPage(bloLfo(0, 0)); if (k < BloModifierBase) return biofieldPage(k); if (k < BbAmp) return biofieldPage(bloMatrix(0, 0)); return biofieldPage(BbFx1Mix);
}
void pointer(Canvas &c, float x, float y, float r, float v, uint32_t col) { const float t = (-.75f + 1.5f * std::clamp(v, 0.f, 1.f)) * Pi; smoothLine(c, x + std::sin(t) * r * .3f, y - std::cos(t) * r * .3f, x + std::sin(t) * (r - 5), y - std::cos(t) * (r - 5), 5, col); }
void ring(Canvas &c, float x, float y, float r, float v, bool mid, uint32_t col) {   // how far it is turned
  auto arc = [&](float a, float b, uint32_t q, float t) { const int n = std::max(1, int(std::fabs(b - a) * 9)); for (int i = 0; i < n; ++i) { const float u = a + (b - a) * float(i) / float(n), w = a + (b - a) * float(i + 1) / float(n); smoothLine(c, x + std::sin(u) * r, y - std::cos(u) * r, x + std::sin(w) * r, y - std::cos(w) * r, t, q); } };
  arc(-.75f * Pi, .75f * Pi, 0x2a2d31, 4); const float to = (-.75f + 1.5f * std::clamp(v, 0.f, 1.f)) * Pi, from = mid ? 0 : -.75f * Pi; if (std::fabs(to - from) > .01f) arc(from, to, col, 5);
}
bool wavy(const VaultParam &q) { return q.unit == VuBipolar || q.unit == VuSemis; }

// ---- the display's pictures
int at(const float *v, int k) { return vaultPlace(M().param[k], v[k]); }
void envelope(Canvas &c, const float *v, int e, float x, float y, float w, float h, int hot) {
  auto q = [&](int p) { return v[bloEnv(e, p)]; }; const int mode = at(v, bloEnv(e, BeMode)); const bool two = mode == 1 || mode >= 3; const float a = 4 + q(BeAttack) * w * .2f, d = 6 + q(BeDecay) * w * .22f, d2 = two ? 6 + q(BeDecay2) * w * .18f : 0, r = 6 + q(BeRelease) * w * .22f, peak = two ? q(BeAttackLevel) : 1.f, sus = q(BeSustain), hold = two ? q(BeSustain2) : sus, up = x + a, down = up + d, on = down + d2; float off = std::max(on, x + w - r - 6);
  auto Y = [&](float s) { return y + h - 4 - s * (h - 10); }; auto curve = [&](float x0, float s0, float x1, float s1) { float px = x0, py = Y(s0); for (int i = 1; i <= 12; ++i) { const float t = float(i) / 12, u = 1 - std::pow(1 - t, 2.6f), nx = x0 + (x1 - x0) * t, ny = Y(s0 + (s1 - s0) * u); smoothLine(c, px, py, nx, ny, 3, Pixel); px = nx; py = ny; } };
  curve(x, 0, up, peak); curve(up, peak, down, sus); if (two) curve(down, sus, on, hold); if (mode == 2) { curve(down, sus, down + r, 0); off = down; } else { smoothLine(c, on, Y(hold), off, Y(hold), 3, Pixel); for (float g = y + 2; g < y + h; g += 9) smoothLine(c, off, g, off, g + 3, 2, Half); curve(off, hold, off + r, 0); }
  auto knot = [&](float px, float s, bool lit) { smoothBox(c, px - 5, Y(s) - 5, 10, 10, 1, lit ? VaultAccent : Pixel); }; knot(up, peak, hot == BeAttack || hot == BeAttackLevel); knot(down, sus, hot == BeDecay || hot == BeSustain); if (two) knot(on, hold, hot == BeDecay2 || hot == BeSustain2); knot(off + r, 0, hot == BeRelease);
  if (mode >= 3) { const float s = mode == 3 ? up : x; smoothLine(c, s, y + 3, on, y + 3, 2.4f, VaultAccent); smoothLine(c, s, y + 3, s + 7, y - 2, 2.4f, VaultAccent); smoothLine(c, s, y + 3, s + 7, y + 8, 2.4f, VaultAccent); }
}
void lfo(Canvas &c, int s, float x, float y, float w, float h, float fast) {
  float o[161]; const float turns = 1 + std::floor(fast * 5); uint32_t rnd = 77; float held = .3f, next = -.6f; int last = -1; auto dice = [&] { rnd = rnd * 1103515245u + 12345u; return float(rnd >> 16 & 1023) / 511.5f - 1; };
  for (int i = 0; i <= 160; ++i) { const float p = float(i) / 160 * turns, f = p - std::floor(p); const int step = int(p * 3); if (step != last) { last = step; held = next; next = dice(); } const float u = p * 3 - std::floor(p * 3); o[i] = s == 0 ? std::sin(2 * Pi * f) : s == 1 ? (f < .25f ? 4 * f : f < .75f ? 2 - 4 * f : 4 * f - 4) : s == 2 ? (f < .5f ? 1.f : -1.f) : s == 3 ? 1 - 2 * f : s == 4 ? held + (next - held) * u : held; }
  wave(c, x, y + h / 2, w, h / 2 - 6, o, 161, Pixel, 3);
}
void oscillator(Canvas &c, const float *v, int o, float x, float y, float w, float h) {
  const int s = at(v, bloOsc(o, BoShape)); float q[129]; const float pw = v[bloOsc(o, BoWidth)];
  if (s >= BsTable) {   // the table behind, the wave it stands on in front
    static float all[128]; for (int k = 9; k >= 0; --k) { const float f = float(k) / 9; if (std::fabs(f - pw) < .04f) continue; biofieldFrame(s - BsTable, f * .999f, all); for (int i = 0; i <= 128; ++i) q[i] = all[i & 127]; wave(c, x + 4 + f * w * .3f, y + h - 34 - f * (h - 62), w * .64f, h * .13f, q, 129, Low + 0x101810, 1.6f); }
    biofieldFrame(s - BsTable, pw * .999f, all); for (int i = 0; i <= 128; ++i) q[i] = all[i & 127]; wave(c, x + 4 + pw * w * .3f, y + h - 34 - pw * (h - 62), w * .64f, h * .2f, q, 129, Pixel, 3); return;
  }
  for (int i = 0; i <= 128; ++i) { const float p = float(i) / 64, f = p - std::floor(p); q[i] = s == BsPulse ? (f < std::max(.03f, pw * .5f) ? 1.f : -1.f) : s == BsSaw ? 1 - 2 * f : s == BsTriangle ? (f < .25f ? 4 * f : f < .75f ? 2 - 4 * f : 4 * f - 4) : s == BsSine ? std::sin(2 * Pi * f) : 0; } wave(c, x + 6, y + h / 2, w - 12, h / 2 - 12, q, 129, Pixel, 3);
}
void response(Canvas &c, const float *v, int f, float x, float y, float w, float h) {
  const int type = at(v, bloFilter(f, BfType)); const float cut = v[bloFilter(f, BfCut)], res = v[bloFilter(f, BfRes)]; float q[121];
  for (int i = 0; i <= 120; ++i) {
    const float u = std::exp2((float(i) / 120 - cut) * 10), n = 1 + 11 * res * res, d1 = std::sqrt((1 - u * u) * (1 - u * u) + u * u * 2 / (n * n) * 1.f), lp = 1 / d1; float g = 1;
    switch (type) { case BftLP24: case BftPPG: g = lp / std::sqrt(1 + u * u); break; case BftLP12: g = lp; break; case BftBP24: g = u * lp * std::min(1.f, 2 / (1 + u * u) * u); g = std::max(g, .001f); break; case BftBP12: g = u * lp; break; case BftHP24: g = u * u * lp * u / std::sqrt(1 + u * u); break; case BftHP12: g = u * u * lp; break; case BftNotch24: case BftNotch12: g = std::fabs(1 - u * u) / std::sqrt((1 - u * u) * (1 - u * u) + u * u * (type == BftNotch24 ? 6 : 2)); break; case BftCombPlus: case BftCombMinus: { const float b = .25f + .7f * res, s = type == BftCombPlus ? 1.f : -1.f, z = 2 * Pi * u * .5f; g = .55f / std::sqrt(1 + b * b - 2 * b * s * std::cos(z)); break; } default: break; }
    q[i] = std::clamp((20 * std::log10(std::max(g, 1e-4f)) + 34) / 60, 0.f, 1.f);
  }
  for (int k = 1; k < 5; ++k) smoothLine(c, x + w * float(k) / 5, y + 4, x + w * float(k) / 5, y + h - 4, 1, Low); wave(c, x + 4, y + h - 6, w - 8, h - 12, q, 121, Pixel, 3);
}
void bars(Canvas &c, const float *v, float x, float y, float w, float h, int hot) {   // the mixer: five levels, each with its way to the filters
  static const char *const n[] = {"1", "2", "3", "R", "N"}; const int level[] = {bloOsc(0, BoLevel), bloOsc(1, BoLevel), bloOsc(2, BoLevel), BbRing, BbNoise}, side[] = {bloOsc(0, BoBalance), bloOsc(1, BoBalance), bloOsc(2, BoBalance), BbRingBalance, BbNoiseBalance};
  for (int k = 0; k < 5; ++k) { const float px = x + w * (float(k) + .5f) / 5, t = h - 40, l = v[level[k]] * (k < 3 && !at(v, bloOsc(k, BoShape)) ? 0 : 1); const bool on = hot == level[k] || hot == side[k]; smoothBox(c, px - 13, y + 4, 26, t, 2, Low); smoothBox(c, px - 13, y + 4 + t * (1 - l), 26, std::max(2.f, t * l), 2, on ? VaultAccent : Pixel); smoothLine(c, px - 20, y + t + 11, px + 20, y + t + 11, 2, Half); smoothDisc(c, px - 20 + 40 * v[side[k]], y + t + 11, 4.5f, on ? VaultAccent : Pixel); centre(c, px, y + h - 3, 40, n[k], 18, on ? VaultAccent : Half); }
}
void modulations(Canvas &c, const VaultPatch &p, int slot, float x, float y, float w, float h) {   // the matrix, five slots of it
  const int first = std::clamp(slot - 2, 0, BloSlots - 5); const float one = h / 5;
  for (int k = 0; k < 5; ++k) {
    const int m = first + k; const float b = y + one * float(k), mid = b + one / 2; const bool on = m == slot, used = at(p.v.data(), bloMatrix(m, BmSource)) > 0; if (on) smoothBox(c, x, b + 1, w, one - 2, 2, Low); const uint32_t col = on ? Pixel : used ? Half + 0x202820 : 0x34403a;
    ending(c, x + 24, mid + 6, 24, std::to_string(m + 1), 17, on ? VaultAccent : Half); if (!used) { text(c, x + 34, mid + 6, 80, "-", 17, col); continue; } text(c, x + 34, mid + 6, 104, vaultValueText(p, bloMatrix(m, BmSource)), 17, col); ending(c, x + w - 4, mid + 6, 110, vaultValueText(p, bloMatrix(m, BmDestination)), 17, col); const float a = p.v[size_t(bloMatrix(m, BmAmount))] * 2 - 1, z = x + 188; smoothLine(c, z - 38, mid, z + 38, mid, 1.6f, Half); if (std::fabs(a) > .01f) smoothBox(c, std::min(z, z + a * 38), mid - 4, std::fabs(a * 38), 8, 1, on ? VaultAccent : col); smoothLine(c, z, mid - 6, z, mid + 6, 1.6f, col);
  }
}
void picture(Canvas &c, const VaultState &g, float x, float y, float w, float h) {
  const auto &p = g.patch; const float *v = p.v.data(); const int k = g.at; auto say = [&](const std::string &s, float size = 34) { centre(c, x + w / 2, y + h / 2 + size * .34f, w - 16, s, size, Pixel); };
  if (k < BbSync) { oscillator(c, v, k / BoCount, x, y, w, h); return; }
  if (k < BbRing) {   // the voices beside each other, and the way from one note to the next
    if (k >= BbGlide) { const bool on = at(v, BbGlide), steps = at(v, BbGlideMode) >= 2; const float t = on ? .08f + .5f * v[BbGlideRate] : 0; float o[81]; for (int i = 0; i <= 80; ++i) { const float u = float(i) / 80; float s = u < .25f ? 0 : u > .25f + t ? 1 : (u - .25f) / std::max(t, .001f); if (steps) s = std::floor(s * 7) / 7; o[i] = s * 2 - 1; } wave(c, x + 8, y + h / 2, w - 16, h / 2 - 16, o, 81, Pixel, 3); return; }
    const int n = at(v, BbUnison) + 1; for (int i = 0; i < n; ++i) { const float off = n > 1 ? (float(i) / float(n - 1) - .5f) * v[BbUniDetune] * (h - 40) : 0; smoothLine(c, x + 14, y + h / 2, x + w - 14, y + h / 2 + off, 3, i ? Pixel : VaultAccent); } return;
  }
  if (k < BloFilterBase) { bars(c, v, x, y, w, h, k); return; } if (k == BbRouting) { auto box = [&](float bx, float by, const char *s) { smoothFrame(c, bx, by, 80, 40, 3, 3, Pixel); centre(c, bx + 40, by + 28, 70, s, 24, Pixel); }; if (at(v, BbRouting)) { box(x + 60, y + h / 2 - 20, "F1"); box(x + w - 140, y + h / 2 - 20, "F2"); smoothLine(c, x + 16, y + h / 2, x + 58, y + h / 2, 3, Pixel); smoothLine(c, x + 142, y + h / 2, x + w - 142, y + h / 2, 3, Pixel); smoothLine(c, x + w - 58, y + h / 2, x + w - 16, y + h / 2, 3, Pixel); } else for (int f = 0; f < 2; ++f) { const float my = y + h * (f ? .74f : .26f); box(x + w / 2 - 40, my - 20, f ? "F2" : "F1"); smoothLine(c, x + 60, my, x + w / 2 - 42, my, 3, Pixel); smoothLine(c, x + w / 2 + 42, my, x + w - 60, my, 3, Pixel); } return; }
  if (k < BbRouting) { response(c, v, k >= BloFilter2Base, x, y, w, h); return; } if (k < BloLfoBase) { envelope(c, v, (k - BloEnvBase) / BeCount, x + 4, y + 6, w - 8, h - 8, (k - BloEnvBase) % BeCount); return; }
  if (k < BloMatrixBase) { const int l = (k - BloLfoBase) / BlCount; lfo(c, at(v, bloLfo(l, BlShape)), x + 6, y, w - 12, h, v[bloLfo(l, BlSpeed)]); return; } if (k < BloModifierBase) { modulations(c, p, (k - BloMatrixBase) / BmCount, x, y, w, h); return; }
  if (k < BbAmp) { const int m = (k - BloModifierBase) / BdCount; text(c, x + 12, y + 44, w - 24, vaultValueText(p, bloModifier(m, BdA)), 28, Pixel); centre(c, x + w / 2, y + h / 2 + 14, 120, vaultValueText(p, bloModifier(m, BdOp)), 44, VaultAccent); ending(c, x + w - 12, y + h - 18, w - 24, at(v, bloModifier(m, BdB)) ? vaultValueText(p, bloModifier(m, BdB)) : vaultValueText(p, bloModifier(m, BdConstant)), 28, Pixel); return; }
  if (k < BbFx1) { const float t = w - 30; smoothBox(c, x + 15, y + h / 2 - 16, t, 32, 2, Low); smoothBox(c, x + 15, y + h / 2 - 16, std::max(2.f, t * v[BbAmp]), 32, 2, Pixel); return; }
  if (k < BbVolume) { const bool u = k >= BbFx2; const int first = u ? BbFx2 : BbFx1; say(vaultValueText(p, first), 46); const float t = w - 30; smoothBox(c, x + 15, y + h - 26, t, 12, 2, Low); smoothBox(c, x + 15, y + h - 26, std::max(2.f, t * v[first + 1]), 12, 2, at(v, first) ? Pixel : Half); return; }
  for (int s = 0; s < 2; ++s) { const float t = w - 30, l = std::sqrt(std::clamp(s ? g.view.right : g.view.left, 0.f, 1.f)); smoothBox(c, x + 15, y + h / 2 - 34 + float(s) * 40, t, 28, 2, Low); smoothBox(c, x + 15, y + h / 2 - 34 + float(s) * 40, std::max(2.f, t * l), 28, 2, Pixel); }
}
void panel(Canvas &c, const Editor &, VaultState &g) {
  std::memcpy(c.pixels.data(), still().pixels.data(), size_t(Wide) * High * 4); const auto &m = M(); const auto &p = g.patch; const float *v = p.v.data(); g.at = std::clamp(g.at, 0, m.params - 1); const int k = g.at; const BloPage here = biofieldPage(k), four = dialsOf(k); const bool matrix = here.row >= 0;
  auto glow = [&](int q) { return q >= 0 ? g.lit[size_t(q)] : 0.f; }; auto stuck = [&](int q) { for (auto &t : p.stick) if (t.param == q) return true; return false; };
  // the lamps
  struct Lamp { float x, y; const char *s; int row, led; }; static const Lamp lamps[] = {{566, 104, "1", 0, 0}, {566, 128, "2", 0, 1}, {566, 152, "3", 0, 2}, {566, 232, "1", 1, 0}, {566, 256, "2", 1, 1}, {566, 338, "FE", 2, 0}, {566, 362, "AE", 2, 1}, {566, 402, "LFO", 3, 2}, {566, 440, "MTX", 4, 3}, {566, 504, "", 5, 0}};
  for (auto &l : lamps) { const bool on = four.row == l.row && four.led == l.led; if (on) smoothDisc(c, l.x, l.y, 11, dimmed(0xff4a36, .35f)); smoothDisc(c, l.x, l.y, 7, on ? 0xff6a50 : 0x2a1412); smoothRing(c, l.x, l.y, 8, 1.6f, 0x6a6f75); text(c, l.x + 11, l.y + 5, 25, l.s, 15, on ? Print : Ash); }
  const bool midi = g.view.lastChannel > 0 && g.view.events % 2; smoothDisc(c, 70, 104, 7, midi ? 0x6fe08a : 0x14281a); smoothRing(c, 70, 104, 8, 1.6f, 0x6a6f75); if (g.playing) smoothRing(c, 70, 270, 13, 4, VaultAccent);
  // the matrix: the row in hand bright, the others as printed
  for (int r = 0; r < 6; ++r) for (int q = 0; q < 4; ++q) {
    const bool now = r == four.row, hot = matrix && now && here.four[q] == k && k >= 0; const bool dead = r == 5 && q >= 2; int id = now ? four.four[q] : -1; if (hot) smoothBox(c, Col[q] - 49, Rows[r] - 16, 98, 32, 5, VaultAccent); else if (glow(id) > 0) smoothBox(c, Col[q] - 49, Rows[r] - 16, 98, 32, 5, blend(Face, VaultAccent, glow(id) * .7f));
    centre(c, Col[q], Rows[r] + 7, 94, Names[r][q], 20, hot ? 0x0b0d10 : dead ? Faint : now ? Print : 0x9a9ea3);
  }
  for (int q = 0; q < 4; ++q) {   // the four dials, on the row in hand
    const int id = four.four[q]; const bool select = four.row == 4 && !q; if (id < 0 && !select) { pointer(c, Col[q], DialY, 34, .5f, 0x5a5f64); continue; } const bool hot = matrix && id == k; const float x = select ? float((k >= BloMatrixBase && k < BloModifierBase ? (k - BloMatrixBase) / BmCount : 0)) / 15 : v[id];
    ring(c, Col[q], DialY, 44, x, id >= 0 && wavy(m.param[id]), hot ? VaultAccent : glow(id) > 0 ? blend(0x9aa0a6, VaultAccent, glow(id)) : 0x9aa0a6); pointer(c, Col[q], DialY, 34, x, hot ? 0x1d5f86 : 0x202327); if (stuck(id)) smoothRing(c, Col[q], DialY, 40, 3, Bone);
    centre(c, Col[q], DialY + 72, 98, select ? std::to_string(int(std::lround(x * 15)) + 1) : vaultValueText(p, id), 24, hot ? VaultAccent : Pale);
  }
  // the display
  text(c, Lx + 8, Ly + 26, Lw - 90, here.name, 25, Pixel); if (here.page) ending(c, Lx + Lw - 8, Ly + 26, 70, std::to_string(here.page) + "/" + std::to_string(here.of), 23, Pixel); smoothLine(c, Lx + 6, Ly + 36, Lx + Lw - 6, Ly + 36, 2, Half); smoothFrame(c, Lx + 6, Ly + 44, Lw - 12, 176, 2, 2, Half); picture(c, g, Lx + 10, Ly + 48, Lw - 20, 168);
  const int pair[2] = {matrix || here.row == -2 ? k : here.left, matrix || here.row == -2 ? -1 : here.right}; const bool one = pair[1] < 0;
  for (int s = 0; s < (one ? 1 : 2); ++s) {
    const int id = pair[s]; const float x = Lx + 6 + float(s) * (Lw - 12) / 2, w = one ? Lw - 12 : (Lw - 12) / 2 - 3; const bool hot = id == k; std::string n = m.param[id].label; if (id >= BbFx1 && id < BbVolume) { const int first = id >= BbFx2 ? BbFx2 : BbFx1; if (id > first + 1) { const auto *part = biofieldFxPart(at(v, first), id - first - 2); n = part ? part->name : "-"; } }
    smoothBox(c, x, Ly + 226, w, 34, 2, hot ? VaultAccent : Pixel); centre(c, x + w / 2, Ly + 252, w - 10, n, 25, 0x0a100d); centre(c, x + w / 2, Ly + 296, w - 6, vaultValueText(p, id), one ? 38 : 32, hot ? Bone : Pixel);
  }
  // its two dials
  for (int s = 0; s < 2; ++s) {
    const int id = matrix || here.row == -2 ? -1 : s ? here.right : here.left; const float x = LeftDial[s]; metal(c, x, LeftY, 38); if (id < 0) { pointer(c, x, LeftY, 36, .5f, 0x5a5f64); continue; } const bool hot = id == k; ring(c, x, LeftY, 47, v[id], wavy(m.param[id]), hot ? VaultAccent : 0x9aa0a6); pointer(c, x, LeftY, 36, v[id], hot ? 0x1d5f86 : 0x202327); if (hot) smoothRing(c, x, LeftY, 57, 4, VaultAccent); if (stuck(id)) smoothRing(c, x, LeftY, 42, 3, Bone);
  }
  metal(c, 70, 596, 36); ring(c, 70, 596, 45, v[BbVolume], false, k == BbVolume ? VaultAccent : 0x9aa0a6); pointer(c, 70, 596, 34, v[BbVolume], 0x202327); if (k == BbVolume) smoothRing(c, 70, 596, 53, 4, VaultAccent);
  // its sixteen voices
  for (int i = 0; i < 16; ++i) { const float l = std::sqrt(std::clamp(g.view.voice[size_t(i)], 0.f, 1.f)), x = 24 + float(i) * 45; smoothBox(c, x, 722, 40, 28, 3, blend(0x17191c, VaultAccent, l)); if (l > .05f && g.view.note[size_t(i)] >= 0) centre(c, x + 20, 743, 36, noteName(g.view.note[size_t(i)]), 17, l > .6f ? 0x0b0d11 : Bone); }
}
void portrait(Canvas &c, float x, float y, float w, float h) {   // the whole of it, small, with a sound on it
  static KeptCanvas card; Canvas &small = card.c; if (small.w != int(w)) {
    VaultState g; g.patch.machine = VmBiofield; vaultRecall(g.patch, VmBiofield, 0); g.at = BoShape; Canvas big(Wide, High); Editor e; panel(big, e, g); small = Canvas(int(w), int(h)); const float top = 48, tall = 656, scale = std::min(w / 1024.f, h / tall), ox = (w - 1024 * scale) / 2, oy = (h - tall * scale) / 2, step = 1 / scale;
    for (int j = 0; j < int(h); ++j) for (int i = 0; i < int(w); ++i) { const float u = (float(i) - ox) * step, t = (float(j) - oy) * step; uint32_t &o = small.pixels[size_t(j) * size_t(small.w) + size_t(i)]; o = 0xff07090c; if (u < 0 || t < 0 || u >= 1024 || t >= tall) continue; float s[3]{}, n = 0; for (float b = 0; b < step; b += 1) for (float a = 0; a < step; a += 1) { const int px = std::min(1023, int(u + a)), py = std::min(767, int(top + t + b)); const uint32_t q = big.pixels[size_t(py) * Wide + size_t(px)]; for (int k = 0; k < 3; ++k) s[k] += float(q >> (8 * k) & 255); n += 1; } o = 0xff000000u | uint32_t(s[2] / n) << 16 | uint32_t(s[1] / n) << 8 | uint32_t(s[0] / n); }
  }
  for (int j = 0; j < small.h; ++j) std::memcpy(&c.pixels[size_t(int(y) + j) * Wide + size_t(x)], &small.pixels[size_t(j) * size_t(small.w)], size_t(small.w) * 4);
}
void thumb(Canvas &c, const VaultPatch &p, float x, float y, float w, float h) {   // its three waves, its filter, how loud it is in time
  const float *v = p.v.data(), one = w / 3; for (int o = 0; o < 3; ++o) {
    const int s = at(v, bloOsc(o, BoShape)); if (!s || v[bloOsc(o, BoLevel)] < .01f) continue; float q[25], all[128]; if (s >= BsTable) biofieldFrame(s - BsTable, v[bloOsc(o, BoWidth)] * .999f, all); const float pw = v[bloOsc(o, BoWidth)]; for (int i = 0; i <= 24; ++i) { const float f = float(i % 24) / 24; q[i] = s >= BsTable ? all[int(f * 128)] : s == BsPulse ? (f < std::max(.08f, pw * .5f) ? 1.f : -1.f) : s == BsSaw ? 1 - 2 * f : s == BsTriangle ? (f < .25f ? 4 * f : f < .75f ? 2 - 4 * f : 4 * f - 4) : std::sin(2 * Pi * f); }
    wave(c, x + 1, y + h * (float(o) + .5f) / 3, one - 5, h / 6 - 1, q, 25, 0x9fb8a8, 1.4f);
  }
  const float cut = v[bloFilter(0, BfCut)], res = v[bloFilter(0, BfRes)], fx = x + one + 2, fw = one - 6; const float kx = fx + fw * cut, top = y + h * .35f; smoothLine(c, fx, top, std::max(fx, kx - 5), top, 1.6f, VaultAccent); smoothLine(c, std::max(fx, kx - 5), top, kx, top - h * .3f * res, 1.6f, VaultAccent); smoothLine(c, kx, top - h * .3f * res, std::min(fx + fw, kx + 8), y + h - 1, 1.6f, VaultAccent);
  const float ex = x + 2 * one + 2, ew = one - 4, a = v[bloEnv(1, BeAttack)] * ew * .3f, d = v[bloEnv(1, BeDecay)] * ew * .3f, r = v[bloEnv(1, BeRelease)] * ew * .3f, s = y + h - 1 - v[bloEnv(1, BeSustain)] * (h - 2); smoothLine(c, ex, y + h - 1, ex + a, y + 1, 1.6f, Bone); smoothLine(c, ex + a, y + 1, ex + a + d, s, 1.6f, Bone); smoothLine(c, ex + a + d, s, ex + ew - r, s, 1.6f, Bone); smoothLine(c, ex + ew - r, s, ex + ew, y + h - 1, 1.6f, Bone);
}
} // namespace
const VaultLook vaultBiofieldLook = {panel, portrait, thumb};
} // namespace amalthea
