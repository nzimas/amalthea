// SPDX-License-Identifier: GPL-3.0-or-later
// The VCS3's two panels, one above the other, as on the instrument, on black: the upright one with the modules in their order, and the lying one
// with the pin matrix, the joystick and the output channels. The page goes with the hand. The still parts are drawn once.
#include "vault_ui.hpp"
#include "kept_canvas.hpp"
#include "vault_vcs3.hpp"
#include <cstdio>
#include <cstring>
namespace amalthea {
using namespace vault_look;
namespace {
constexpr int Top = 46, Page = 722, Tall = Top + 2 * 678 + 44;   // (each page is 678 high; the second begins at 768)
constexpr uint32_t Face = 0x0b0c0e, Rule = 0x4a4e54, Print = 0xf0f1f2, Dim = 0x9aa0a8, Hole = 0x1d2024, Amber = 0xf0b050, Cap = 0x25282c, Red = 0xe8443a, Green = 0x46c06a, White = 0xf4f3ee;
constexpr float PinX = 152, PinY = 875, Step = 36;
const VaultMachine &M() { return vaultVcs3(); }
bool vernier(int k) { return k == EmF1 || k == EmF2 || k == EmF3; }
float radius(int k) { return vernier(k) ? 38.f : k == EmStickX || k == EmStickY ? 0.f : k == EmIn1 || k == EmIn2 ? 24.f : k == EmVelocity || k == EmVolume ? 23.f : k == EmPan1 || k == EmPan2 || k == EmRangeX || k == EmRangeY ? 25.f : 29.f; }
void wave(Canvas &c, float x, float y, int kind, uint32_t col) {   // sine, ramp, square, triangle
  constexpr float w = 14, h = 8; auto l = [&](float a, float b, float d, float e) { smoothLine(c, x + a * w, y + b * h, x + d * w, y + e * h, 2.4f, col); };
  if (kind == 0) { float px = -1, py = 0; for (int i = 1; i <= 16; ++i) { const float q = -1 + float(i) / 8, r = -std::sin(float(i) / 16 * 2 * Pi); l(px, py, q, r); px = q; py = r; } } else if (kind == 1) { l(-1, 1, 0, -1); l(0, -1, 0, 1); l(0, 1, 1, -1); l(1, -1, 1, 1); } else if (kind == 2) { l(-1, 1, -1, -1); l(-1, -1, 0, -1); l(0, -1, 0, 1); l(0, 1, 1, 1); l(1, 1, 1, -1); } else { l(-1, 1, -.5f, -1); l(-.5f, -1, .5f, 1); l(.5f, 1, 1, 0); }
}
void upright(Canvas &c, float x, float foot, float high, const std::string &s, float size, uint32_t col) {   // read from below
  size = fitted(s, size, high); const int w = int(smoothWidth(s, size)) + 4, h = int(size * 1.4f); Canvas t(w, h); t.rect(0, 0, w, h, Face); smoothText(t, 1, size, s, size, col);
  for (int j = 0; j < h; ++j) for (int i = 0; i < w; ++i) { const int u = int(x - size * .36f) - int(size * .64f) + j + int(size * .36f), v = int(foot) - i; if (u >= 0 && v >= 0 && u < c.w && v < c.h) c.pixels[size_t(v) * size_t(c.w) + size_t(u)] = t.pixels[size_t(j) * size_t(w) + size_t(i)]; }
}
void ticks(Canvas &c, float x, float y, float r, bool numbers) {
  for (int i = 0; i <= 10; ++i) { const float t = (-.75f + .15f * float(i)) * Pi, s = std::sin(t), k = std::cos(t); smoothLine(c, x + s * (r + 5), y - k * (r + 5), x + s * (r + (i % 5 ? 10 : 13)), y - k * (r + (i % 5 ? 10 : 13)), i % 5 ? 1.8f : 2.6f, i % 5 ? Dim : Print); }
  if (numbers) { text(c, x - r - 11, y + r + 14, 16, "0", 15, Dim); text(c, x + r - 4, y + r + 14, 22, "10", 15, Dim); }
}
const char *const Rows[EmRows] = {"OSC 1", "OSC 1", "OSC 2", "OSC 2", "OSC 3", "OSC 3", "NOISE", "INPUT 1", "INPUT 2", "FILTER", "TRAPEZOID", "ENVELOPE", "RING MOD", "REVERB", "STICK", "STICK"};
const char *const Columns[EmColumns] = {"METER", "OUT 1", "OUT 2", "ENVEL.", "RING A", "RING B", "REVERB", "FILTER", "OSC 1", "OSC 2", "OSC 3", "DECAY", "MIX", "FILTER", "OUT 1", "OUT 2"};
constexpr int RowWave[EmRows] = {0, 1, 2, 3, 2, 3, -1, -1, -1, -1, -1, -1, -1, -1, 4, 5};
void rowName(Canvas &c, int r, uint32_t col) {
  const float y = PinY + Step * float(r); const int w = RowWave[r]; if (w < 0) { ending(c, PinX - 29, y + 6, 112, Rows[r], 19, col); return; } ending(c, PinX - 66, y + 6, 78, Rows[r], 19, col); const float x = PinX - 44;
  if (w < 4) wave(c, x, y, w, col); else { const float a = w == 4 ? 1.f : 0.f, b = 1 - a; smoothLine(c, x - 13 * a, y - 13 * b, x + 13 * a, y + 13 * b, 2.4f, col); for (float e : {-1.f, 1.f}) for (float d : {-1.f, 1.f}) smoothLine(c, x + 13 * a * e, y + 13 * b * e, x + (a > 0 ? 7 * e : 6 * d), y + (a > 0 ? 6 * d : 7 * e), 2.4f, col); }
}
void columnName(Canvas &c, int k, uint32_t col) { upright(c, PinX + Step * float(k), PinY - 22, 78, Columns[k], 18, col); }
const Canvas &still() {
  static KeptCanvas drawn; const Canvas &face = drawn.of([] {
    Canvas c(Wide, Tall); c.rect(0, 0, Wide, Tall, 0x000000); smoothBox(c, 2, Top + 2, Wide - 4, 674, 8, Face); smoothBox(c, 2, 770, Wide - 4, 674, 8, Face);
    auto rule = [&](float a, float b, float d, float e) { smoothLine(c, a, b, d, e, 1.8f, Rule); }; auto title = [&](float x, float y, const char *s) { const float w = smoothWidth(s, 19) + 20; smoothBox(c, x, y, w, 26, 3, 0x2b2f35); text(c, x + 10, y + 20, w, s, 19, Print); };
    for (float y : {216.f, 385.f, 554.f}) rule(8, y, Wide - 8, y); rule(504, 52, 504, 716); rule(638, 52, 638, 216); rule(767, 385, 767, 554); rule(222, 554, 222, 716); rule(846, 554, 846, 716);
    title(12, 54, "OSCILLATOR 1"); title(12, 223, "OSCILLATOR 2"); title(12, 392, "OSCILLATOR 3"); title(12, 561, "NOISE"); title(230, 561, "INPUT LEVEL"); title(512, 54, "RING MOD"); title(646, 54, "FILTER / OSCILLATOR"); title(512, 223, "ENVELOPE SHAPER"); title(512, 392, "REVERBERATION"); title(775, 392, "ENVELOPE LEVELS"); title(512, 561, "OUTPUT FILTERS"); title(854, 561, "METER");
    for (int k = 0; k < Vcs3Params; ++k) {
      if (emIsPin(k)) continue; const auto &q = M().param[k]; float x, y; emPlace(k, x, y); const float r = radius(k); if (k == EmStickX || k == EmStickY) continue;
      if (q.control == VcSwitch) { if (k == EmFrom1 || k == EmFrom2 || k == EmButton) continue; const bool tall = k == EmPriority; if (k == EmMute1 || k == EmMute2) centre(c, x, y + 52, 40, q.label, 19, Print); else centre(c, x, y + (k == EmGate || tall ? 48.f : 52.f), 64, q.label, 17, Print); continue; }
      ticks(c, x, y, r, k != EmVelocity && k != EmVolume && k != EmIn1 && k != EmIn2 && k != EmRangeX && k != EmRangeY && k != EmLevel1 && k != EmLevel2 && k != EmPan1 && k != EmPan2); if (k == EmIn1 || k == EmIn2) { centre(c, x - 52, y + 7, 20, k == EmIn1 ? "1" : "2", 22, Print); continue; }
      const int w = k == EmSine ? 0 : k == EmRamp ? 1 : k == EmSquare2 || k == EmSquare3 ? 2 : k == EmTri2 || k == EmTri3 ? 3 : -1; if (w >= 0) { wave(c, x, y - r - 27, w, Print); continue; }
      const bool low = k >= EmStickX; centre(c, x, y + r + (vernier(k) ? 34.f : low ? 29.f : 34.f), k == EmVelocity ? 76.f : 104.f, k == EmTone1 ? "1" : k == EmTone2 ? "2" : vernier(k) ? "FREQUENCY" : q.label, 18, Print);
    }
    // the meter's window
    smoothBox(c, 866, 596, 142, 112, 6, 0x050607); smoothFrame(c, 866, 596, 142, 112, 6, 2, Rule); for (int i = 0; i <= 10; ++i) { const float t = (-.25f + .05f * float(i)) * Pi, s = std::sin(t), k = std::cos(t); smoothLine(c, 937 + s * 78, 700 - k * 78, 937 + s * (i % 5 ? 85 : 91), 700 - k * (i % 5 ? 85 : 91), i % 5 ? 2.f : 3.f, i > 8 ? Red : Print); }
    // the matrix: signal columns, then what controls
    smoothBox(c, PinX - 21, PinY - 21, 16 * Step + 6, 16 * Step + 6, 4, 0x060708); smoothFrame(c, PinX - 21, PinY - 21, 16 * Step + 6, 16 * Step + 6, 4, 1.8f, Rule); const float cut = PinX + Step * 7.5f; smoothLine(c, cut, PinY - 98, cut, PinY + 15.5f * Step, 2, Rule); for (float r : {5.5f, 8.5f, 13.5f}) smoothLine(c, 10, PinY + Step * r, PinX + 15.5f * Step, PinY + Step * r, 1.6f, 0x33373c);
    for (int r = 0; r < EmRows; ++r) for (int k = 0; k < EmColumns; ++k) { const float x = PinX + Step * float(k), y = PinY + Step * float(r); smoothRing(c, x, y, 8, 2, 0x5a5f66); smoothDisc(c, x, y, 5, 0x000000); } for (int r = 0; r < EmRows; ++r) rowName(c, r, Print); for (int k = 0; k < EmColumns; ++k) columnName(c, k, k < EcF1 ? Print : Amber);
    title(734, 778, "JOYSTICK"); rule(728, 776, 728, 1440); rule(728, 1094, 1016, 1094); rule(728, 1328, 1016, 1328); smoothBox(c, 850, 834, 152, 152, 8, 0x050607); smoothFrame(c, 850, 834, 152, 152, 8, 2, Rule); smoothLine(c, 926, 842, 926, 978, 1.4f, 0x33373c); smoothLine(c, 858, 910, 994, 910, 1.4f, 0x33373c);
    return c;
  });
  return face;
}
void knob(Canvas &c, int k, float v, float glow, float dy) {
  float x, y; emPlace(k, x, y); y -= dy; const float r = radius(k), t = (-.75f + 1.5f * v) * Pi, s = std::sin(t), q = std::cos(t); if (glow > 0) smoothDisc(c, x, y, r + 6, blend(Face, VaultAccent, glow));
  if (vernier(k)) {   // a dial with its scale on a silver rim, the number in the middle
    smoothDisc(c, x, y, r, 0x9ba0a6); smoothDisc(c, x, y, r - 5, 0x000000); smoothDisc(c, x, y, r - 7, Cap); smoothLine(c, x + s * (r - 8), y - q * (r - 8), x + s * (r + 4), y - q * (r + 4), 5, White); char b[8]; std::snprintf(b, sizeof b, "%.2f", double(v) * 10); centre(c, x, y + 8, 2 * r - 14, b, 24, Print); return;
  }
  smoothDisc(c, x, y + 2, r, 0x000000); smoothDisc(c, x, y, r - 1, 0x383c42); smoothDisc(c, x, y, r - 4, Cap); smoothDisc(c, x, y, r * .42f, 0x3b3f45); smoothLine(c, x + s * r * .3f, y - q * r * .3f, x + s * (r - 3), y - q * (r - 3), 4.5f, White);
}
void toggle(Canvas &c, const VaultPatch &p, int k, float glow, float dy, bool lamp) {
  const auto &q = M().param[k]; float x, y; emPlace(k, x, y); y -= dy; const int at = vaultPlace(q, p.v[size_t(k)]);
  if (k == EmFrom1 || k == EmFrom2) { smoothBox(c, x - 60, y - 16, 120, 32, 5, blend(0x1d2024, VaultAccent, glow)); centre(c, x, y + 7, 112, q.words[at], 20, Print); return; }
  if (k == EmButton) { smoothBox(c, x - 104, y - 20, 208, 40, 6, blend(at ? 0x7a221c : 0x1d2024, VaultAccent, glow)); smoothDisc(c, x - 82, y, 9, lamp || at ? Red : 0x3c1512); centre(c, x + 10, y + 7, 150, at ? "ATTACK HELD" : "ATTACK", 20, Print); return; }
  const float h = q.steps == 3 ? 13.f : 18.f, top = y - h * float(q.steps) / 2; if (glow > 0) smoothBox(c, x - 18, top - 6, 36, h * q.steps + 12, 8, blend(Face, VaultAccent, glow)); smoothBox(c, x - 12, top, 24, h * q.steps, 5, 0x000000); smoothFrame(c, x - 12, top, 24, h * q.steps, 5, 1.8f, Rule); const bool on = q.words[0][0] == 'O' && q.words[0][1] == 'F'; const int slot = on ? 1 - at : at; smoothBox(c, x - 9, top + h * float(slot) + 2, 18, h - 4, 3, on && at ? VaultAccent : 0xb8bcc0);
  if (k == EmGate || k == EmPriority) centre(c, x, y - 26, 70, q.words[at], 15, Dim);
}
void frame(Canvas &c, int k, float dy) {
  float x, y; emPlace(k, x, y); y -= dy; const auto &q = M().param[k]; if (k == EmFrom1 || k == EmFrom2) { smoothFrame(c, x - 65, y - 21, 130, 42, 8, 4, VaultAccent); return; } if (k == EmButton) { smoothFrame(c, x - 109, y - 25, 218, 50, 9, 4, VaultAccent); return; } if (k == EmStickX) { smoothFrame(c, 844, y - 20, 164, 26, 8, 4, VaultAccent); return; } if (k == EmStickY) { smoothFrame(c, 844, 828 - dy, 164, 164, 10, 4, VaultAccent); return; }
  if (q.control == VcSwitch) { smoothFrame(c, x - 20, y - 26, 40, 52, 8, 4, VaultAccent); return; } smoothRing(c, x, y, radius(k) + (k == EmVelocity || k == EmVolume ? 12.f : 17.f), 4, VaultAccent);
}
void matrix(Canvas &c, const VaultState &g, float dy) {
  const float *v = g.patch.v.data(); const bool here = emIsPin(g.at); const int hr = here ? (g.at - EmPins) / EmColumns : -1, hc = here ? (g.at - EmPins) % EmColumns : -1;
  if (here) { smoothBox(c, PinX - 19, PinY - dy + Step * float(hr) - 4, PinX + Step * float(hc) - PinX + 19, 8, 2, 0x5a3a12); smoothBox(c, PinX + Step * float(hc) - 4, PinY - dy - 19, 8, Step * float(hr) + 19, 2, 0x5a3a12); for (int k = 0; k <= hc; ++k) if (!emPinAt(v, hr, k)) smoothDisc(c, PinX + Step * float(k), PinY - dy + Step * float(hr), 5, 0x000000); for (int r = 0; r < hr; ++r) if (!emPinAt(v, r, hc)) smoothDisc(c, PinX + Step * float(hc), PinY - dy + Step * float(r), 5, 0x000000); }
  for (int r = 0; r < EmRows; ++r) for (int k = 0; k < EmColumns; ++k) { const int p = emPinAt(v, r, k); const float x = PinX + Step * float(k), y = PinY - dy + Step * float(r), glow = g.lit[size_t(emPin(r, k))]; if (glow > 0) smoothDisc(c, x, y, 17, blend(0x060708, VaultAccent, glow)); if (!p) continue; const uint32_t col = p == EpWhite ? White : p == EpRed ? Red : Green; smoothDisc(c, x + 1, y + 2, 13, 0x000000); smoothDisc(c, x, y, 12, dimmed(col, .55f)); smoothDisc(c, x, y, 9, col); }
}
void lit(Canvas &c, const VaultState &g, float dy) {   // the names of the row and the column the hand is on
  if (!emIsPin(g.at)) return; const int r = (g.at - EmPins) / EmColumns, k = (g.at - EmPins) % EmColumns; const float x = PinX + Step * float(k), y = PinY - dy + Step * float(r); smoothRing(c, x, y, 18, 4, VaultAccent);
  smoothFrame(c, 8, y - 16, PinX - 32, 32, 6, 3, VaultAccent); smoothFrame(c, x - 16, PinY - dy - 103, 32, 80, 6, 3, VaultAccent);
}
void everything(Canvas &c, const VaultState &g, float dy) {
  const auto &p = g.patch; const bool one = dy < Page - 8, two = dy > 8; if (two) matrix(c, g, dy);
  for (int k = 0; k < Vcs3Params; ++k) { if (emIsPin(k) || k == EmStickX || k == EmStickY || !(k < EmPins ? one : two)) continue; if (M().param[k].control == VcSwitch) toggle(c, p, k, g.lit[size_t(k)], dy, g.view.voice[1] > .5f); else knob(c, k, p.v[size_t(k)], g.lit[size_t(k)], dy); }
  if (one) {   // the lamp of the envelope shaper, its trapezoid as it goes, the meter's needle
    const float l = g.view.voice[1], z = std::clamp(g.view.voice[3], 0.f, 1.f); smoothDisc(c, 728, 236 - dy, 9, l > .5f ? 0xff4a36 : l > .1f ? 0x7a221c : 0x3c1512); smoothBox(c, 750, 230 - dy, 258, 12, 5, 0x050607); if (z > .01f) smoothBox(c, 750, 230 - dy, 258 * z, 12, 5, VaultAccent);
    const float t = (-.25f + .5f * std::clamp(g.view.voice[2], 0.f, 1.f)) * Pi; smoothLine(c, 937, 700 - dy, 937 + std::sin(t) * 74, 700 - dy - std::cos(t) * 74, 3.4f, Amber); smoothDisc(c, 937, 700 - dy, 7, 0x3b3f45);
  }
  if (two) { const float x = 926 + (p.v[EmStickX] * 2 - 1) * 60, y = 910 - dy - (p.v[EmStickY] * 2 - 1) * 60, glow = std::max(g.lit[EmStickX], g.lit[EmStickY]); smoothLine(c, 926, 910 - dy, x, y, 9, 0x6a7078); smoothDisc(c, x, y, 17, 0x000000); smoothDisc(c, x, y, 15, blend(0x8b9198, VaultAccent, glow)); smoothDisc(c, x - 4, y - 4, 5, 0xd8dcdf); }
}
void strip(Canvas &c, const VaultState &g) {
  smoothBox(c, 0, 722, Wide, 46, 0, 0x000000); smoothBox(c, 2, 724, Wide - 4, 44, 6, Face); const auto &v = g.view; const float l = std::sqrt(std::clamp(v.voice[0], 0.f, 1.f)); smoothBox(c, 18, 729, 64, 32, 4, blend(0x0a0c0e, VaultAccent, l)); if (l > .05f && v.note[0] >= 0) centre(c, 50, 753, 58, noteName(v.note[0]), 24, l > .6f ? 0x0b0d11 : Bone);
  centre(c, Wide / 2, 757, 300, "VCS3", 32, Print); const bool low = g.at >= EmPins; for (int k = 0; k < 2; ++k) smoothBox(c, 976, 730 + 17 * float(k), 30, 13, 3, (k == 1) == low ? VaultAccent : 0x2b2f35);
}
void panel(Canvas &c, const Editor &, VaultState &g) {
  const auto &face = still(); static float scroll = -1; static uint64_t whose = 0; const float want = g.at >= EmPins ? float(Page) : 0.f; if (scroll < 0 || whose != g.born) { scroll = want; whose = g.born; }
  scroll += (want - scroll) * .45f; if (std::fabs(want - scroll) < 1.5f) scroll = want; const int sy = int(std::lround(scroll)); const float dy = float(sy); Canvas &d = c; std::vector<uint32_t> head(c.pixels.begin(), c.pixels.begin() + Top * Wide);
  for (int r = Top; r < Page; ++r) std::memcpy(&d.pixels[size_t(r) * Wide], &face.pixels[size_t(std::min(r + sy, Tall - 1)) * Wide], Wide * 4);
  everything(c, g, dy); for (auto &t : g.patch.stick) { if (emIsPin(t.param)) continue; float x, y; emPlace(t.param, x, y); y -= dy; if (y < Top - 40 || y > Page + 40) continue; if (t.param == EmStickX || t.param == EmStickY) smoothFrame(c, 850, 834 - dy, 152, 152, 8, 3, Bone); else smoothRing(c, x, y, radius(t.param) + 4, 3, Bone); }
  if (emIsPin(g.at)) lit(c, g, dy); else frame(c, g.at, dy); std::copy(head.begin(), head.end(), c.pixels.begin()); strip(c, g);
}
void portrait(Canvas &c, float x, float y, float w, float h) {   // both panels with a patch on them, side by side, drawn once, made small
  static KeptCanvas card; Canvas &small = card.c; if (small.w != int(w)) {
    VaultState g; int r = 0; for (int k = 0; k < M().recipes; ++k) if (std::string(M().recipe[k].name) == "UNATTENDED LAB") r = k; vaultRecall(g.patch, VmVcs3, r); g.at = -1; const auto &face = still(); std::vector<uint32_t> all(size_t(2 * Wide) * 676); Canvas part(Wide, High);
    for (int n = 0; n < 2; ++n) { const int sy = n * Page; for (int q = Top; q < Page; ++q) std::memcpy(&part.pixels[size_t(q) * Wide], &face.pixels[size_t(q + sy) * Wide], Wide * 4); everything(part, g, float(sy)); for (int q = 0; q < 676; ++q) std::memcpy(&all[size_t(q) * 2 * Wide + size_t(n * Wide)], &part.pixels[size_t(q + Top) * Wide], Wide * 4); }
    small = Canvas(int(w), int(h)); const float ux = float(2 * Wide) / w, uy = 676 / h; for (int j = 0; j < int(h); ++j) for (int i = 0; i < int(w); ++i) { float s[3]{}, n = 0; for (float v = 0; v < uy; v += 1) for (float u = 0; u < ux; u += 1) { const uint32_t q = all[std::min(size_t(675), size_t(float(j) * uy + v)) * 2 * Wide + std::min(size_t(2 * Wide - 1), size_t(float(i) * ux + u))]; for (int b = 0; b < 3; ++b) s[b] += float(q >> (8 * b) & 255); n += 1; } small.pixels[size_t(j) * size_t(small.w) + size_t(i)] = 0xff000000u | uint32_t(s[2] / n) << 16 | uint32_t(s[1] / n) << 8 | uint32_t(s[0] / n); }
  }
  for (int j = 0; j < small.h; ++j) std::memcpy(&c.pixels[size_t(int(y) + j) * Wide + size_t(x)], &small.pixels[size_t(j) * size_t(small.w)], size_t(small.w) * 4);
}
void thumb(Canvas &c, const VaultPatch &p, float x, float y, float w, float h) {   // its matrix, the pins in their colours
  const float a = w / 16, b = h / 16, dot = std::max(3.f, std::min(a, b) * .42f); for (int r = 0; r < EmRows; ++r) for (int k = 0; k < EmColumns; ++k) { const int q = emPinAt(p.v.data(), r, k); const float u = x + a * (float(k) + .5f), v = y + b * (float(r) + .5f); if (q) smoothDisc(c, u, v, dot, q == EpWhite ? White : q == EpRed ? Red : Green); else smoothDisc(c, u, v, 1, 0x3a3e44); }
}
} // namespace
const VaultLook vaultVcs3Look = {panel, portrait, thumb};
} // namespace amalthea
