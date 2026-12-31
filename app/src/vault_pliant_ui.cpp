// SPDX-License-Identifier: GPL-3.0-or-later
// PLIANT's panel on black: the VCS3's chassis again, a page of modules, the pin matrix with the stick, and a page of what follows. The body is drawn as
// it moves. A pin's colour is what it is made of, its size how deep it goes, a hollow one turns the signal over. The page goes with the hand.
#include "vault_pliant.hpp"
#include "kept_canvas.hpp"
#include "vault_ui.hpp"
#include <cstdio>
#include <cstring>
namespace amalthea {
using namespace vault_look;
namespace {
constexpr int Top = 46, Page = 722, Tall = Top + 2 * Page + 678;   // (each page is 678 high; they begin at 46, 768 and 1490)
constexpr uint32_t Face = 0x0b0c0e, Rule = 0x4a4e54, Print = 0xf0f1f2, Dim = 0x9aa0a8, Amber = 0xf0b050, Cap = 0x25282c, White = 0xf4f3ee;
constexpr uint32_t Made[PlMaterials] = {0x3a3e44, White, 0xe8443a, Amber, 0x4a9ae8, 0x46c06a};
constexpr float PinX = 152, PinY = 875, Step = 36;
const VaultMachine &M() { return vaultPliant(); }
bool vernier(int k) { return k == PlTune1 || k == PlTune2 || k == PlTune3 || k == PlCut; }
bool worded(int k) { return M().param[k].control == VcSwitch && M().param[k].steps > 2; }
bool stick(int k) { return k == PlStickX || k == PlStickY; }
float wordWide(int k) { return k == PlFrom ? 122.f : k == PlKind ? 104.f : k == PlVoices ? 64.f : k == PlShape ? 100.f : k == PlWeave ? 88.f : 86.f; }
float radius(int k) { return vernier(k) ? 38.f : k == PlStick ? 27.f : k >= PlTension && k <= PlReturn ? 23.f : 28.f; }
void upright(Canvas &c, float x, float foot, float high, const std::string &s, float size, uint32_t col) {   // read from below
  size = fitted(s, size, high); const int w = int(smoothWidth(s, size)) + 4, h = int(size * 1.4f); Canvas t(w, h); t.rect(0, 0, w, h, Face); smoothText(t, 1, size, s, size, col);
  for (int j = 0; j < h; ++j) for (int i = 0; i < w; ++i) { const int u = int(x - size) + j + int(size * .36f), v = int(foot) - i; if (u >= 0 && v >= 0 && u < c.w && v < c.h) c.pixels[size_t(v) * size_t(c.w) + size_t(u)] = t.pixels[size_t(j) * size_t(w) + size_t(i)]; }
}
void ticks(Canvas &c, float x, float y, float r) { for (int i = 0; i <= 10; ++i) { const float t = (-.75f + .15f * float(i)) * Pi, s = std::sin(t), k = std::cos(t); smoothLine(c, x + s * (r + 5), y - k * (r + 5), x + s * (r + (i % 5 ? 9 : 12)), y - k * (r + (i % 5 ? 9 : 12)), i % 5 ? 1.8f : 2.6f, i % 5 ? Dim : Print); } }
const char *const Rows[PlRows] = {"READER 1", "SLOPE 1", "READER 2", "SLOPE 2", "READER 3", "NOISE", "TIDE", "INPUT", "BODY A", "BODY B", "ENVELOPE", "RING", "FILTER", "SHIVER", "SMEAR", "STICK"};
const char *const Columns[PlColumns] = {"OUT 1", "OUT 2", "PUSH A", "PUSH B", "RING A", "RING B", "FILTER", "SHIVER", "SMEAR", "READ 1", "READ 2", "READ 3", "BEND", "TENSION", "FRICTION", "CUTOFF"};
const Canvas &still() {
  static KeptCanvas drawn; const Canvas &face = drawn.of([] {
    Canvas c(Wide, Tall); c.rect(0, 0, Wide, Tall, 0x000000); for (float y : {float(Top) + 2, 770.f, 1492.f}) smoothBox(c, 2, y, Wide - 4, 674, 8, Face);
    auto rule = [&](float a, float b, float d, float e) { smoothLine(c, a, b, d, e, 1.8f, Rule); }; auto title = [&](float x, float y, const char *s) { const float w = smoothWidth(s, 20) + 20; smoothBox(c, x, y, w, 27, 3, 0x2b2f35); text(c, x + 10, y + 21, w, s, 20, Print); };
    for (float y : {216.f, 385.f}) rule(8, y, 504, y); rule(8, 554, Wide - 8, 554); rule(504, 52, 504, 554); rule(504, 396, Wide - 8, 396); for (float x : {222.f, 562.f, 846.f}) rule(x, 554, x, 716);
    title(12, 54, "READER 1"); title(12, 223, "READER 2"); title(12, 392, "READER 3"); title(512, 54, "BODY"); title(512, 403, "STRIKE"); title(12, 561, "NOISE"); title(230, 561, "TIDE"); title(570, 561, "INPUT"); title(854, 561, "RING");
    for (float y : {1660.f, 1829.f, 1998.f}) rule(8, y, Wide - 8, y); rule(254, 1660, 254, 1829); rule(500, 1829, 500, 2160); title(12, 1498, "ENVELOPE"); title(12, 1667, "DRIVE"); title(262, 1667, "FILTER"); title(12, 1836, "SHIVER"); title(508, 1836, "SMEAR"); title(12, 2005, "OUTPUTS"); title(508, 2005, "KEYBOARD");
    for (int k = 0; k < PlHole; ++k) {
      const auto &q = M().param[k]; float x, y; plPlace(k, x, y); if (stick(k)) continue; if (q.control == VcSwitch) { centre(c, x, y + 54, 100, q.label, 19, Print); continue; }
      const float r = radius(k); ticks(c, x, y, r); centre(c, x, y + r + (r < 25 ? 30.f : 34.f), r < 25 ? 66.f : k <= PlWidth && !vernier(k) ? 70.f : 104.f, q.label, r < 25 ? 18 : 20, Print);
    }
    smoothBox(c, 512, 88, 500, 196, 6, 0x050607); smoothFrame(c, 512, 88, 500, 196, 6, 2, Rule); smoothBox(c, 640, 1500, 372, 152, 6, 0x050607); smoothFrame(c, 640, 1500, 372, 152, 6, 2, Rule);
    // the matrix: what sounds, then what moves
    smoothBox(c, PinX - 21, PinY - 21, 16 * Step + 6, 16 * Step + 6, 4, 0x060708); smoothFrame(c, PinX - 21, PinY - 21, 16 * Step + 6, 16 * Step + 6, 4, 1.8f, Rule); const float cut = PinX + Step * 8.5f; smoothLine(c, cut, PinY - 98, cut, PinY + 15.5f * Step, 2, Rule); for (float r : {4.5f, 10.5f, 14.5f}) smoothLine(c, 10, PinY + Step * r, PinX + 15.5f * Step, PinY + Step * r, 1.6f, 0x33373c);
    for (int r = 0; r < PlRows; ++r) for (int k = 0; k < PlColumns; ++k) { const float x = PinX + Step * float(k), y = PinY + Step * float(r); smoothRing(c, x, y, 8, 2, 0x5a5f66); smoothDisc(c, x, y, 5, 0x000000); }
    for (int r = 0; r < PlRows; ++r) ending(c, PinX - 29, PinY + Step * float(r) + 7, 116, Rows[r], 21, Print); for (int k = 0; k < PlColumns; ++k) upright(c, PinX + Step * float(k), PinY - 25, 72, Columns[k], 20, k < PcPhase1 ? Print : Amber);
    rule(728, 776, 728, 1440); rule(728, 1100, 1016, 1100); { float x, y; plPlace(PlStick, x, y); ticks(c, x, y, 27); centre(c, x, y + 61, 100, "LEVEL", 20, Print); }
    return c;
  });
  return face;
}
void knob(Canvas &c, int k, float v, float glow, float dy) {
  float x, y; plPlace(k, x, y); y -= dy; const float r = radius(k), t = (-.75f + 1.5f * v) * Pi, s = std::sin(t), q = std::cos(t); if (glow > 0) smoothDisc(c, x, y, r + 6, blend(Face, VaultAccent, glow));
  if (vernier(k)) {   // a dial with its scale on a silver rim, the number in the middle
    smoothDisc(c, x, y, r, 0x9ba0a6); smoothDisc(c, x, y, r - 5, 0x000000); smoothDisc(c, x, y, r - 7, Cap); smoothLine(c, x + s * (r - 8), y - q * (r - 8), x + s * (r + 4), y - q * (r + 4), 5, White); char b[8]; std::snprintf(b, sizeof b, "%.2f", double(v) * 10); centre(c, x, y + 8, 2 * r - 14, b, 24, Print); return;
  }
  smoothDisc(c, x, y + 2, r, 0x000000); smoothDisc(c, x, y, r - 1, 0x383c42); smoothDisc(c, x, y, r - 4, Cap); smoothDisc(c, x, y, r * .42f, 0x3b3f45); smoothLine(c, x + s * r * .3f, y - q * r * .3f, x + s * (r - 3), y - q * (r - 3), 4.5f, White);
}
void toggle(Canvas &c, const VaultPatch &p, int k, float glow, float dy) {
  const auto &q = M().param[k]; float x, y; plPlace(k, x, y); y -= dy; const int at = vaultPlace(q, p.v[size_t(k)]);
  if (worded(k)) { const float w = wordWide(k); smoothBox(c, x - w / 2, y - 19, w, 38, 5, blend(0x1d2024, VaultAccent, glow)); centre(c, x, y + 8, w - 10, q.words[at], 24, Print); return; }
  constexpr float h = 18; const float top = y - h; if (glow > 0) smoothBox(c, x - 18, top - 6, 36, h * 2 + 12, 8, blend(Face, VaultAccent, glow)); smoothBox(c, x - 12, top, 24, h * 2, 5, 0x000000); smoothFrame(c, x - 12, top, 24, h * 2, 5, 1.8f, Rule); smoothBox(c, x - 9, top + h * float(1 - at) + 2, 18, h - 4, 3, at ? VaultAccent : 0xb8bcc0);
}
void ringed(Canvas &c, int k, float dy, uint32_t col, float thick, float out) {
  float x, y; plPlace(k, x, y); y -= dy; if (k == PlStickX) { smoothFrame(c, 734, 1376 - dy, 282, 62, 8, thick, col); return; } if (k == PlStickY) { smoothFrame(c, 734, 1226 - dy, 110, 140, 8, thick, col); return; }
  if (M().param[k].control == VcSwitch) { if (worded(k)) { const float w = wordWide(k); smoothFrame(c, x - w / 2 - 5, y - 24, w + 10, 48, 8, thick, col); } else smoothFrame(c, x - 20, y - 26, 40, 52, 8, thick, col); return; } smoothRing(c, x, y, radius(k) + out, thick, col);
}
void pinned(Canvas &c, float x, float y, int made, float deep, bool dark, float size) {   // what it is made of, how deep, which way
  const float r = (5 + 9 * std::min(1.f, std::fabs(deep))) * size; const uint32_t col = dark ? dimmed(Made[made], .38f) : Made[made]; smoothDisc(c, x + 1, y + 2, r + 1, 0x000000); smoothDisc(c, x, y, r, dimmed(col, .55f)); smoothDisc(c, x, y, r * .8f, col); if (deep < 0) smoothDisc(c, x, y, r * .5f, 0x000000);
}
bool resting(const VaultState &g, int h) { const int b = plBeat(g.patch.v.data(), h); return b && !(plBeatSteps[b] >> (15 - (int(g.view.voice[11] * 16 + .5f) & 15)) & 1); }
void matrix(Canvas &c, const VaultState &g, float dy) {
  const float *v = g.patch.v.data(); const bool here = plIsPin(g.at); const int hr = here ? plHoleOf(g.at) / PlSide : -1, hc = here ? plHoleOf(g.at) % PlSide : -1; const float y0 = PinY - dy;
  if (here) {   // a cross right over it, as far as both names
    smoothBox(c, PinX - 19, y0 + Step * float(hr) - 4, Step * 15 + 38, 8, 2, 0x4a3010); smoothBox(c, PinX + Step * float(hc) - 4, y0 - 19, 8, Step * 15 + 38, 2, 0x4a3010); for (int k = 0; k < PlColumns; ++k) smoothDisc(c, PinX + Step * float(k), y0 + Step * float(hr), 5, 0x000000); for (int r = 0; r < PlRows; ++r) smoothDisc(c, PinX + Step * float(hc), y0 + Step * float(r), 5, 0x000000);
  }
  for (int h = 0; h < PlHoles; ++h) { const float x = PinX + Step * float(h % PlSide), y = y0 + Step * float(h / PlSide), glow = std::max({g.lit[size_t(PlHole + h)], g.lit[size_t(PlDeepA + h)], g.lit[size_t(PlDeepB + h)]}); if (glow > 0) smoothDisc(c, x, y, 17, blend(0x060708, VaultAccent, glow)); if (const int m = plMade(v, h)) { pinned(c, x, y, m, plDeep(v, h), resting(g, h), 1); if (plBy(v, h) && m != PmTimes) smoothRing(c, x, y, 16, 2, dimmed(Made[m], .7f)); } }
}
void names(Canvas &c, const VaultState &g, float dy) {
  if (!plIsPin(g.at)) return; const int h = plHoleOf(g.at), r = h / PlSide, k = h % PlSide; const float x = PinX + Step * float(k), y = PinY - dy + Step * float(r); if (plIsHole(g.at)) smoothRing(c, x, y, 18, 4, VaultAccent); else smoothRing(c, x, y, 18, 3, Bone); smoothFrame(c, 5, y - 17, PinX - 29, 34, 6, 3, VaultAccent); smoothFrame(c, x - 16, PinY - dy - 107, 32, 84, 6, 3, VaultAccent);
}
void bodyShape(Canvas &c, const VaultState &g, float x, float y, float w, float h, bool places) {   // the ring laid out: 64 of its masses
  const auto &f = g.view.form; const float mid = y + h / 2, up = h * .47f / 100; const float *v = g.patch.v.data(); smoothLine(c, x, mid, x + w, mid, 1.4f, 0x2b2f35);
  if (places) { const float s = x + w * (v[PlWhere] - std::floor(v[PlWhere])), wide = std::max(4.f, w * (.012f + .45f * v[PlSpread] * v[PlSpread])); for (float a = std::max(x, s - wide); a < std::min(x + w, s + wide); a += 6) { const float t = (a - s) / wide; smoothLine(c, a, mid - 6, a, mid - 6 - h * .3f * (.5f + .5f * std::cos(Pi * t)) * v[PlForce], 2, 0x3a2c14); } }
  auto at = [&](int k) { return mid - std::clamp(float(f[size_t(k & 63)]), -100.f, 100.f) * up; }; for (int k = 0; k < 64; ++k) { const float a = x + w * float(k) / 64, b = x + w * float(k + 1) / 64; smoothLine(c, a, at(k), b, at(k + 1), 5, 0x35506a); smoothLine(c, a, at(k), b, at(k + 1), 2.6f, VaultAccent); } for (int k = 0; k < 64; k += 2) smoothDisc(c, x + w * float(k) / 64, at(k), 4, Bone);
}
void contour(Canvas &c, const VaultState &g, float dy) {
  const float *v = g.patch.v.data(); const float x0 = 660, foot = 1638 - dy, high = 122, room = 332; auto wide = [](float s) { return .12f + .88f * std::min(1.f, std::log2(1 + s * 8) / 6.5f); }; const float a = wide(plAttack(v[PlAttack])) * room * .27f, d = wide(plFall(v[PlDecay])) * room * .3f, r = wide(plFall(v[PlRelease])) * room * .27f, s = v[PlSustain], hold = room * .14f; float px = x0, py = foot;
  auto to = [&](float x, float y) { smoothLine(c, px, py, x, y, 3.4f, VaultAccent); px = x; py = y; }; to(x0 + a, foot - high); for (int k = 1; k <= 12; ++k) { const float t = float(k) / 12; to(x0 + a + d * t, foot - high * (s + (1 - s) * std::exp(-4 * t))); } to(px + hold, foot - high * s); const float from = px; for (int k = 1; k <= 12; ++k) { const float t = float(k) / 12; to(from + r * t, foot - high * s * std::exp(-5 * t)); }
  const float z = std::clamp(g.view.voice[9], 0.f, 1.f); if (z > .01f) smoothDisc(c, 650, foot - high * z, 7, Amber);
}
void cell(Canvas &c, const VaultState &g, int k, const std::string &label, const std::string &value, float dy, uint32_t col) {
  float x, y; plPlace(k, x, y); y -= dy; smoothBox(c, x - 66, y - 29, 132, 58, 6, g.at == k ? 0x1f3040 : 0x15181c); if (g.at == k) smoothFrame(c, x - 66, y - 29, 132, 58, 6, 4, VaultAccent); centre(c, x, y - 7, 120, label, 18, Dim); centre(c, x, y + 20, 120, value, 28, col);
}
void inspector(Canvas &c, const VaultState &g, float dy) {   // the pin under the hand; else the body as it goes
  const float *v = g.patch.v.data(); if (!plIsPin(g.at)) { bodyShape(c, g, 740, 790 - dy, 268, 290, false); return; } const int h = plHoleOf(g.at), m = plMade(v, h); centre(c, 872, 808 - dy, 274, Rows[h / PlSide], 32, Print); centre(c, 872, 846 - dy, 274, std::string("> ") + plColumnName[h % PlSide], 28, h % PlSide < PcPhase1 ? Print : Amber);
  if (!m) { bodyShape(c, g, 740, 880 - dy, 268, 200, false); return; } auto value = [&](int f) { return vaultValueText(g.patch, PlHole + f * PlHoles + h); };
  cell(c, g, PlMade + h, "MADE OF", value(1), dy, Made[m]); cell(c, g, PlDeepA + h, "A", value(2), dy, Print); cell(c, g, PlDeepB + h, "B", value(3), dy, Print); cell(c, g, PlWait + h, m == PmDelay ? "TIME" : "LAG", value(4), dy, Print); cell(c, g, PlVia + h, "BY", value(5), dy, Print); cell(c, g, PlBeat + h, "RHYTHM", value(6), dy, Print);
  const int b = plBeat(v, h), now = int(g.view.voice[11] * 16 + .5f) & 15; for (int k = 0; k < 16; ++k) { const bool on = plBeatSteps[b] >> (15 - k) & 1; smoothBox(c, 738 + float(k) * 17 + float(k / 4) * 1.5f, 1074 - dy, 13, 16, 3, b && k == now ? (on ? VaultAccent : 0x4a5058) : on ? (b ? Made[m] : 0x4a5058) : 0x1d2024); }
}
void joystick(Canvas &c, const VaultState &g, float dy) {
  const float *v = g.patch.v.data(); const float x = 789, y = 1300 - dy, up = (v[PlStickY] * 2 - 1) * 46, glow = g.lit[PlStickY]; centre(c, 872, 1136 - dy, 270, "STICK", 28, Print); smoothBox(c, x - 5, y - 58, 10, 116, 4, 0x000000); smoothFrame(c, x - 5, y - 58, 10, 116, 4, 1.6f, Rule); smoothLine(c, x - 26, y, x + 26, y, 1.6f, Rule); smoothDisc(c, x, y - up, 20, 0x000000); smoothDisc(c, x, y - up, 18, blend(0x8b9198, VaultAccent, glow)); smoothDisc(c, x - 5, y - up - 5, 6, 0xd8dcdf);
  const float a = 786, b = 964, at = a + (b - a) * v[PlStickX], z = 1407 - dy; centre(c, 755, z + 11, 34, "A", 32, v[PlStickX] < .5f ? VaultAccent : Dim); centre(c, 995, z + 11, 34, "B", 32, v[PlStickX] >= .5f ? VaultAccent : Dim); smoothBox(c, a - 8, z - 5, b - a + 16, 10, 4, 0x000000); smoothFrame(c, a - 8, z - 5, b - a + 16, 10, 4, 1.6f, Rule); smoothDisc(c, at, z, 20, 0x000000); smoothDisc(c, at, z, 18, blend(0x8b9198, VaultAccent, g.lit[PlStickX])); smoothDisc(c, at - 5, z - 5, 6, 0xd8dcdf);
}
void everything(Canvas &c, const VaultState &g, float dy) {
  for (int k = 0; k < PlHole; ++k) { if (stick(k)) continue; float x, y; plPlace(k, x, y); if (y - dy < Top - 60 || y - dy > Page + 60) continue; if (M().param[k].control == VcSwitch) toggle(c, g.patch, k, g.lit[size_t(k)], dy); else knob(c, k, g.patch.v[size_t(k)], g.lit[size_t(k)], dy); }
  if (dy < Page - 8) { bodyShape(c, g, 524, 96 - dy, 476, 180, true); const float t = g.view.voice[10]; smoothDisc(c, 338, 575 - dy, 9, blend(0x1d2024, Amber, t)); } if (dy > 8 && dy < 2 * Page - 8) { matrix(c, g, dy); inspector(c, g, dy); joystick(c, g, dy); } if (dy > Page + 8) contour(c, g, dy);
}
void strip(Canvas &c, const VaultState &g) {
  smoothBox(c, 0, 722, Wide, 46, 0, 0x000000); smoothBox(c, 2, 724, Wide - 4, 44, 6, Face); const auto &v = g.view; for (int k = 0; k < 4; ++k) { const float l = std::sqrt(std::clamp(v.voice[size_t(k)], 0.f, 1.f)), x = 18 + float(k) * 70; smoothBox(c, x, 729, 64, 32, 4, blend(0x0a0c0e, VaultAccent, l)); if (l > .05f && v.note[size_t(k)] >= 0) centre(c, x + 32, 753, 58, noteName(v.note[size_t(k)]), 24, l > .6f ? 0x0b0d11 : Bone); }
  centre(c, Wide / 2, 757, 300, "PLIANT", 32, Print); const int on = plPage(g.at); for (int k = 0; k < 3; ++k) smoothBox(c, 976, 728 + 12 * float(k), 30, 9, 3, k == on ? VaultAccent : 0x2b2f35);
}
void onto(Canvas &c, const Canvas &face, int sy) { for (int r = Top; r < Page; ++r) std::memcpy(&c.pixels[size_t(r) * Wide], &face.pixels[size_t(std::min(r + sy, Tall - 1)) * Wide], Wide * 4); }
void panel(Canvas &c, const Editor &, VaultState &g) {
  const auto &face = still(); static float scroll = -1; static uint64_t whose = 0; const float want = float(Page * plPage(g.at)); if (scroll < 0 || whose != g.born) { scroll = want; whose = g.born; }
  scroll += (want - scroll) * .45f; if (std::fabs(want - scroll) < 1.5f) scroll = want; const float dy = std::round(scroll); std::vector<uint32_t> head(c.pixels.begin(), c.pixels.begin() + Top * Wide); onto(c, face, int(dy)); everything(c, g, dy);
  for (auto &t : g.patch.stick) { if (plIsPin(t.param)) { const int h = plHoleOf(t.param); const float y = PinY - dy + Step * float(h / PlSide); if (dy > 8 && dy < 2 * Page - 8) smoothRing(c, PinX + Step * float(h % PlSide), y, 17, 3, Bone); continue; } float x, y; plPlace(t.param, x, y); if (y - dy > Top - 40 && y - dy < Page + 40) ringed(c, t.param, dy, Bone, 3, 4); }
  if (plIsPin(g.at)) names(c, g, dy); else ringed(c, g.at, dy, VaultAccent, 4, 16); std::copy(head.begin(), head.end(), c.pixels.begin()); strip(c, g);
}
void portrait(Canvas &c, float x, float y, float w, float h) {   // the modules and the matrix with a patch on it, side by side, drawn once, made small
  static KeptCanvas card; Canvas &small = card.c; if (small.w != int(w)) {
    VaultState g; vaultRecall(g.patch, VmPliant, std::max(0, vaultRecipeOf(VmPliant, "TIDAL GLASS"))); g.at = -1; for (int k = 0; k < 64; ++k) g.view.form[size_t(k)] = int8_t(70 * std::sin(float(k) / 32 * Pi) + 40 * std::sin(float(k) / 32 * 3 * Pi + 1) + 14 * std::sin(float(k) / 32 * 7 * Pi)); const auto &face = still(); std::vector<uint32_t> all(size_t(2 * Wide) * 676); Canvas part(Wide, High);
    for (int n = 0; n < 2; ++n) { onto(part, face, n * Page); everything(part, g, float(n * Page)); for (int q = 0; q < 676; ++q) std::memcpy(&all[size_t(q) * 2 * Wide + size_t(n * Wide)], &part.pixels[size_t(q + Top) * Wide], Wide * 4); }
    small = Canvas(int(w), int(h)); const float ux = float(2 * Wide) / w, uy = 676 / h; for (int j = 0; j < int(h); ++j) for (int i = 0; i < int(w); ++i) { float s[3]{}, n = 0; for (float v = 0; v < uy; v += 1) for (float u = 0; u < ux; u += 1) { const uint32_t q = all[std::min(size_t(675), size_t(float(j) * uy + v)) * 2 * Wide + std::min(size_t(2 * Wide - 1), size_t(float(i) * ux + u))]; for (int b = 0; b < 3; ++b) s[b] += float(q >> (8 * b) & 255); n += 1; } small.pixels[size_t(j) * size_t(small.w) + size_t(i)] = 0xff000000u | uint32_t(s[2] / n) << 16 | uint32_t(s[1] / n) << 8 | uint32_t(s[0] / n); }
  }
  for (int j = 0; j < small.h; ++j) std::memcpy(&c.pixels[size_t(int(y) + j) * Wide + size_t(x)], &small.pixels[size_t(j) * size_t(small.w)], size_t(small.w) * 4);
}
void thumb(Canvas &c, const VaultPatch &p, float x, float y, float w, float h) {   // its matrix, the pins in their colours
  const float a = w / 16, b = h / 16, dot = std::max(3.f, std::min(a, b) * .42f); for (int k = 0; k < PlHoles; ++k) { const int m = plMade(p.v.data(), k); const float u = x + a * (float(k % PlSide) + .5f), v = y + b * (float(k / PlSide) + .5f); if (m) smoothDisc(c, u, v, dot * (.6f + .4f * std::fabs(plDeep(p.v.data(), k))), Made[m]); else smoothDisc(c, u, v, 1, 0x3a3e44); }
}
} // namespace
const VaultLook vaultPliantLook = {panel, portrait, thumb};
} // namespace amalthea
