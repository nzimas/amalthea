// SPDX-License-Identifier: GPL-3.0-or-later
// STEAMPIPE's panel on black, two pages one under the other. The first has the pipe in its middle as it sounds: steam from the left, as much of it as the
// breath gives, what goes round in the pipe, its end open or stopped, the joint where it is SPLIT. The second: five slow oscillators, a line each, with
// their shape drawn; what the hands move; the eight voices from left to right. What would not be heard is dimmed.
#include "vault_steam.hpp"
#include "kept_canvas.hpp"
#include "vault_ui.hpp"
#include <cstdio>
#include <cstring>
namespace amalthea {
using namespace vault_look;
namespace {
constexpr int Top = 46, Foot = 722, Tall = Foot + SteamPage;
constexpr uint32_t Face = 0x08090b, Glass = 0x030405, Rule = 0x30353c, Print = 0xf0f1f2, Dim = 0x8a9098, Dead = 0x464b52, Cap = 0x24282d, Hot = 0xf0a050, White = 0xf4f3ee;
constexpr float PipeL = 236, PipeR = 950, PipeY = 386, PipeH = 32;   // the pipe: its ends, its middle, half its height
const VaultMachine &M() { return vaultSteam(); }
bool lfo(int k) { return k >= StLfo && k < StVoices; }
int key(int k) { return (k - StLfo) % SteamLfoKeys; }
bool figure(int k) { return lfo(k) && key(k) == SlShape; }   // drawn as what it is
bool small(int k) { return lfo(k); }
float radius(int k) { return small(k) ? 24.f : 33.f; }
float wordWide(int k) { return lfo(k) ? (key(k) == SlTo ? 168.f : key(k) == SlFrom ? 110.f : 72.f) : 108.f; }
constexpr float FigureW = 96, FigureH = 50;
int place(const VaultPatch &p, int k) { return steamPlace(k, p.v[size_t(k)]); }
void ticks(Canvas &c, float x, float y, float r) { for (int i = 0; i <= 10; i += r < 30 ? 5 : 1) { const float t = (-.75f + .15f * float(i)) * Pi, s = std::sin(t), k = std::cos(t); smoothLine(c, x + s * (r + 4), y - k * (r + 4), x + s * (r + (i % 5 ? 8 : 11)), y - k * (r + (i % 5 ? 8 : 11)), i % 5 ? 1.6f : 2.4f, i % 5 ? Dim : Print); } }
const Canvas &still() {
  static KeptCanvas drawn; return drawn.of([] {
    Canvas c(Wide, Tall); c.rect(0, 0, Wide, Tall, 0x000000); for (float y : {float(Top) + 2, float(Foot) + 48}) smoothBox(c, 2, y, Wide - 4, 674, 8, Face);
    const auto title = [&](float x, float y, const char *s) { text(c, x, y, 400, s, 26, VaultAccent); }; const auto rule = [&](float y) { smoothLine(c, 14, y, Wide - 14, y, 1.8f, Rule); };
    title(20, 74, "BREATH"); rule(196); title(20, 222, "FILTER"); title(650, 222, "INTO PIPE"); rule(342); rule(428); title(20, 448, "PIPE"); rule(564); title(20, 590, "NOTE"); title(272, 590, "CUTS"); title(776, 590, "KEYS");
    const float p = Foot; static const char *const heads[SteamLfoKeys] = {"MOVES", "AMOUNT", "SPEED", "SYNC", "SHAPE", "DELAY", "BY HAND", "HAND"}; static constexpr int at[SteamLfoKeys] = {SlTo, SlAmount, SlSpeed, SlSync, SlShape, SlDelay, SlBy, SlFrom}; for (int i = 0; i < SteamLfoKeys; ++i) { float x, y; steamSpot(stLfo(0, at[i]), x, y); centre(c, x, p + 69, 104, heads[i], 22, Print); }
    for (int l = 1; l < SteamLfos; ++l) { float x, y; steamSpot(stLfo(l, SlTo), x, y); smoothLine(c, 14, y - 36, Wide - 14, y - 36, 1.4f, 0x1c2025); } rule(p + 438); title(20, p + 463, "HANDS"); rule(p + 582); title(20, p + 606, "VOICES");
    for (int k = 0; k < SteamParams; ++k) { float x, y; steamSpot(k, x, y); const auto &q = M().param[k]; if (!q.steps && !figure(k)) ticks(c, x, y, radius(k)); if (!lfo(k)) centre(c, x, y + 61, 122, q.label, 23, Print); }
    return c;
  });
}
void knob(Canvas &c, const VaultPatch &p, int k, float glow, bool dead, float dy) {
  float x, y; steamSpot(k, x, y); y -= dy; const float r = radius(k), v = p.v[size_t(k)], t = (-.75f + 1.5f * v) * Pi, s = std::sin(t), q = std::cos(t); if (glow > 0) smoothDisc(c, x, y, r + 6, blend(Face, VaultAccent, glow));
  smoothDisc(c, x, y + 2, r, 0x000000); smoothDisc(c, x, y, r - 1, 0x383c42); smoothDisc(c, x, y, r - 4, Cap); smoothLine(c, x + s * r * .25f, y - q * r * .25f, x + s * (r - 4), y - q * (r - 4), small(k) ? 4.5f : 5.5f, dead ? Dead : White);
}
void word(Canvas &c, const VaultPatch &p, int k, float glow, bool dead, float dy) {
  const auto &q = M().param[k]; float x, y; steamSpot(k, x, y); y -= dy; const float w = wordWide(k); const int at = place(p, k); const bool on = q.steps == 2 ? at == 1 : !lfo(k) || key(k) != SlTo || at; smoothBox(c, x - w / 2, y - 22, w, 44, 6, blend(on && !dead ? 0x1d2c38 : 0x15181c, VaultAccent, glow)); smoothFrame(c, x - w / 2, y - 22, w, 44, 6, 1.6f, on && !dead ? 0x3c5a72 : Rule); centre(c, x, y + 9, w - 10, q.words[at], 27, dead ? Dead : on ? Print : Dim);
}
void shape(Canvas &c, const VaultState &g, int l, bool dead, float dy) {   // the oscillator's figure, and where it is
  float x, y; steamSpot(stLfo(l, SlShape), x, y); y -= dy; const float w = FigureW, h = FigureH, v = g.patch.v[size_t(stLfo(l, SlShape))]; smoothBox(c, x - w / 2, y - h / 2, w, h, 5, Glass); smoothFrame(c, x - w / 2, y - h / 2, w, h, 5, 1.6f, Rule); static constexpr float chance[] = {.4f, -.7f, .9f, -.2f}; float px = 0, py = 0; const uint32_t col = dead ? Dead : VaultAccent;
  for (int i = 0; i <= 40; ++i) { const float t = float(i) / 40.01f, turns = v > .84f ? t * 4 : t * 1; const float s = steamLfoShape(v, turns - std::floor(turns), chance[std::min(3, int(turns))]), ax = x - w / 2 + 6 + (w - 12) * t, ay = y - s * (h / 2 - 7); if (i) smoothLine(c, px, py, ax, ay, 2.8f, col); px = ax; py = ay; }
}
void ringed(Canvas &c, int k, float dy, uint32_t col, float thick, float out) {
  float x, y; steamSpot(k, x, y); y -= dy; if (figure(k)) { smoothFrame(c, x - FigureW / 2 - out / 2, y - FigureH / 2 - out / 2, FigureW + out, FigureH + out, 8, thick, col); return; } if (M().param[k].steps) { const float w = wordWide(k) + out; smoothFrame(c, x - w / 2, y - 22 - out / 2, w, 44 + out, 9, thick, col); return; } smoothRing(c, x, y, radius(k) + out, thick, col);
}
void pipe(Canvas &c, const VaultState &g, float dy) {
  const auto &p = g.patch; const float *v = p.v.data(); const float y = PipeY - dy, top = y - PipeH, wide = PipeR - PipeL, breath = std::clamp(g.view.voice[9], 0.f, 1.f), loud = std::sqrt(std::clamp(g.view.voice[8], 0.f, 1.f)); const bool stopped = place(p, ScTurned), split = place(p, ScSplit);
  // the boiler and its jet: smooth where it is pressure, torn where it is noise
  smoothBox(c, 34, y - 37, 118, 74, 14, 0x1b1f24); smoothFrame(c, 34, y - 37, 118, 74, 14, 3, 0x4a5058); const float level = 58 * breath; if (level > 2) smoothBox(c, 42, y + 29 - level, 102, level, 8, blend(0x2a1a10, Hot, .35f + .4f * breath)); smoothBox(c, 150, y - 13, 30, 26, 3, 0x2a2f35);
  if (breath > .01f) { static uint32_t dust = 7; const float torn = v[ScNoise]; for (int i = -3; i <= 3; ++i) { float ax = 182, ay = y + float(i) * 2.5f; for (int s = 1; s <= 6; ++s) { dust = dust * 1664525u + 1013904223u; const float r = float(int(dust >> 16 & 255) - 128) / 128, bx = 182 + 10 * float(s), by = y + float(i) * (2.5f + .6f * float(s)) + r * torn * 2.6f * float(s); smoothLine(c, ax, ay, bx, by, 2.2f, blend(Face, White, breath * (1 - .1f * float(s)))); ax = bx; ay = by; } } }
  // the pipe itself, and what is in it
  smoothBox(c, PipeL, top, wide, 2 * PipeH, 6, Glass); const uint32_t wall = blend(0x59616a, VaultAccent, .5f * loud); smoothLine(c, PipeL, top, PipeR, top, 5, wall); smoothLine(c, PipeL, y + PipeH, PipeR, y + PipeH, 5, wall); smoothLine(c, PipeL, top, PipeL, y - 15, 5, wall); smoothLine(c, PipeL, y + 15, PipeL, y + PipeH, 5, wall); if (stopped) smoothBox(c, PipeR - 4, top - 2, 12, 2 * PipeH + 4, 3, wall);
  const auto &f = g.view.form; float most = 60; for (int8_t x : f) most = std::max(most, std::fabs(float(x))); const auto at = [&](int k) { return y - float(f[size_t(k)]) / most * (PipeH - 8); }; const float step = (wide - 16) / 63; for (int over = 0; over < 2; ++over) for (int k = 0; k < 63; ++k) { const float a = PipeL + 8 + step * float(k); smoothLine(c, a, at(k), a + step, at(k + 1), over ? 3.2f : 8, !over ? dimmed(VaultAccent, .32f) : loud > .01f ? VaultAccent : 0x50606e); }
  if (split) { const float x = PipeL + wide * (1 - v[ScPoint]); smoothBox(c, x - 7, top - 7, 14, 2 * PipeH + 14, 3, 0x6b747e); smoothBox(c, x - 3, top + 5, 6, 2 * PipeH - 10, 2, Glass); }
  if (!stopped && loud > .02f) for (int i = 1; i <= 3; ++i) smoothLine(c, PipeR + 6 + 13 * float(i), y - 9 * float(i) * loud - 4, PipeR + 6 + 13 * float(i), y + 9 * float(i) * loud + 4, 3, blend(Face, VaultAccent, loud * (1.1f - .25f * float(i))));
}
void voices(Canvas &c, const VaultState &g, float dy) {   // from left to right, as SPREAD has them
  static constexpr float Side[SteamVoices] = {-.25f, .5f, -1, .75f, .25f, -.5f, 1, -.75f}; const float y = Foot + 656 - dy, mid = 660, half = 300 * (.06f + .94f * g.patch.v[StSpread]); const int mode = place(g.patch, StVoices); smoothLine(c, 344, y, 976, y, 2, Rule); centre(c, 322, y + 9, 30, "L", 24, Dim); centre(c, 998, y + 9, 30, "R", 24, Dim);
  for (int k = 0; k < (mode == SvMono ? 1 : SteamVoices); ++k) { const float l = std::sqrt(std::clamp(g.view.voice[size_t(k)], 0.f, 1.f)), x = mode == SvMono ? mid : mid + half * Side[k]; smoothDisc(c, x, y, 9 + 17 * l, blend(0x2b3138, VaultAccent, l)); smoothRing(c, x, y, 9 + 17 * l, 2, 0x5a636d); }
}
void everything(Canvas &c, const VaultState &g, float dy) {
  const float *v = g.patch.v.data(); for (int k = 0; k < SteamParams; ++k) { float x, y; steamSpot(k, x, y); if (y - dy < Top - 60 || y - dy > Foot + 60) continue; const bool dead = steamIdle(v, k); const float glow = g.lit[size_t(k)]; if (figure(k)) shape(c, g, (k - StLfo) / SteamLfoKeys, dead, dy); else if (M().param[k].steps) word(c, g.patch, k, glow, dead, dy); else knob(c, g.patch, k, glow, dead, dy); }
  if (dy < Foot - 8) pipe(c, g, dy); if (dy > 8) { for (int l = 0; l < SteamLfos; ++l) { float x, y; steamSpot(stLfo(l, SlTo), x, y); const bool on = place(g.patch, stLfo(l, SlTo)) != 0; const float at = g.view.voice[size_t(10 + l)]; centre(c, 40, y - dy + 12, 40, std::to_string(l + 1), 34, on ? Print : Dead); if (on && at > 0) smoothDisc(c, 62, y - dy + 22 - 44 * std::clamp(at, 0.f, 1.f), 5, Hot); } voices(c, g, dy); }
}
void strip(Canvas &c, const VaultState &g) {
  smoothBox(c, 0, Foot, Wide, High - Foot, 0, 0x000000); smoothBox(c, 2, Foot + 2, Wide - 4, 44, 6, Face); const auto &v = g.view; for (int k = 0; k < SteamVoices; ++k) { const float l = std::sqrt(std::clamp(v.voice[size_t(k)], 0.f, 1.f)), x = 14 + float(k) * 45; smoothBox(c, x, 729, 41, 32, 4, blend(0x0a0c0e, VaultAccent, l)); if (v.note[size_t(k)] >= 0) centre(c, x + 20, 753, 38, noteName(v.note[size_t(k)]), 20, l > .6f ? 0x0b0d11 : Bone); }
  centre(c, 560, 757, 300, "STEAMPIPE", 32, Print); const int on = steamPage(g.at); for (int k = 0; k < 2; ++k) smoothBox(c, 976, 731 + 15 * float(k), 30, 11, 3, k == on ? VaultAccent : 0x2b2f35);
}
void onto(Canvas &c, const Canvas &face, int down) { for (int r = Top; r < Foot; ++r) std::memcpy(&c.pixels[size_t(r) * Wide], &face.pixels[size_t(std::min(r + down, Tall - 1)) * Wide], Wide * 4); }
void panel(Canvas &c, const Editor &, VaultState &g) {
  const auto &face = still(); static float scroll = -1; static uint64_t whose = 0; const float want = float(SteamPage * steamPage(g.at)); if (scroll < 0 || whose != g.born) { scroll = want; whose = g.born; } scroll += (want - scroll) * .45f; if (std::fabs(want - scroll) < 1.5f) scroll = want; const float dy = std::round(scroll);
  std::vector<uint32_t> head(c.pixels.begin(), c.pixels.begin() + Top * Wide); onto(c, face, int(dy)); everything(c, g, dy); for (auto &t : g.patch.stick) if (t.param >= 0 && t.param < SteamParams) { float x, y; steamSpot(t.param, x, y); if (y - dy > Top - 40 && y - dy < Foot + 40) ringed(c, t.param, dy, Bone, 3, 5); }
  ringed(c, g.at, dy, VaultAccent, 5, 10); std::copy(head.begin(), head.end(), c.pixels.begin()); strip(c, g);
}
void portrait(Canvas &c, float x, float y, float w, float h) {   // its first page as it sounds, drawn once, made small
  static KeptCanvas card; Canvas &to = card.c; if (to.w != int(w)) {
    VaultState g; vaultRecall(g.patch, VmSteam, std::max(0, vaultRecipeOf(VmSteam, "TWO HOLES"))); g.view.voice[8] = .8f; g.view.voice[9] = .8f; for (int k = 0; k < 64; ++k) g.view.form[size_t(k)] = int8_t(58 * std::sin(float(k) / 32 * Pi) + 20 * std::sin(float(k) / 32 * 3 * Pi + .6f)); Canvas full(Wide, High); onto(full, still(), 0); everything(full, g, 0); to = Canvas(int(w), int(h)); const float ux = float(Wide) / w, uy = 676 / h;
    for (int j = 0; j < int(h); ++j) for (int i = 0; i < int(w); ++i) { float s[3]{}, n = 0; for (float b = 0; b < uy; b += 1) for (float a = 0; a < ux; a += 1) { const uint32_t q = full.pixels[std::min(size_t(Foot - 1), size_t(float(Top) + float(j) * uy + b)) * Wide + std::min(size_t(Wide - 1), size_t(float(i) * ux + a))]; for (int k = 0; k < 3; ++k) s[k] += float(q >> (8 * k) & 255); n += 1; } to.pixels[size_t(j) * size_t(to.w) + size_t(i)] = 0xff000000u | uint32_t(s[2] / n) << 16 | uint32_t(s[1] / n) << 8 | uint32_t(s[0] / n); }
  }
  for (int j = 0; j < to.h; ++j) std::memcpy(&c.pixels[size_t(int(y) + j) * Wide + size_t(x)], &to.pixels[size_t(j) * size_t(to.w)], size_t(to.w) * 4);
}
void thumb(Canvas &c, const VaultPatch &p, float x, float y, float w, float h) {   // the pipe, as wide as it is pushed, its joint, its end, and how it is blown
  const float *v = p.v.data(), mid = y + h / 2, up = h * (.16f + .3f * v[ScPush]), a = x + w * .2f, b = x + w * .96f; smoothLine(c, a, mid - up, b, mid - up, 2.4f, VaultAccent); smoothLine(c, a, mid + up, b, mid + up, 2.4f, VaultAccent); if (place(p, ScTurned)) smoothLine(c, b, mid - up, b, mid + up, 3, VaultAccent); if (place(p, ScSplit)) { const float s = a + (b - a) * (1 - v[ScPoint]); smoothLine(c, s, mid - up - 3, s, mid + up + 3, 3, Bone); }
  const float torn = v[ScNoise] * h * .16f; float px = x + 2, py = mid; for (int k = 1; k <= 12; ++k) { const float ax = x + 2 + (a - x + w * .1f) * float(k) / 12, ay = mid + (k % 2 ? torn : -torn); smoothLine(c, px, py, ax, ay, 2, Hot); px = ax; py = ay; } const float turns = 2 + 3 * std::fabs(v[ScOvertones] * 2 - 1), dies = 3 * (1 - v[ScRing]); px = 0; for (int k = 0; k <= 30; ++k) { const float t = float(k) / 30, ax = a + w * .1f + (b - a - w * .12f) * t, ay = mid - std::sin(t * turns * 2 * Pi) * up * .6f * std::exp(-dies * t); if (k) smoothLine(c, px, py, ax, ay, 2, Bone); px = ax; py = ay; }
}
} // namespace
const VaultLook vaultSteamLook = {panel, portrait, thumb};
} // namespace amalthea
