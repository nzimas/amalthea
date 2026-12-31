// SPDX-License-Identifier: GPL-3.0-or-later
// ACXEL's Grapher on black: 64 by 32 red lights, which are the picture and the place the hand is in at once; keys above and below them with what they
// stand at; a display of two lines; the voices. A curve has two columns a point. What is heard now moves in the lights.
#include "vault_acxel.hpp"
#include "kept_canvas.hpp"
#include "vault_ui.hpp"
#include <cstring>
namespace amalthea {
using namespace vault_look;
namespace {
constexpr int Cols = 64, Rows = 32, Pitch = 14, GridX = 64, GridY = 120;
constexpr uint32_t Face = 0x0a0a0c, Key = 0x17191d, Rule = 0x3a3e44, Print = 0xf0f1f2, Dim = 0x8a9098, Glow = 0x7fe6c8;
enum : uint8_t { LOff, LFaint, LOther, LFill, LOn, LNow, LHand, Lights };
constexpr uint32_t Lamp[Lights] = {0x1c0c0b, 0x3a1210, 0x6a1d18, 0x8c241c, 0xff4030, 0xffb0a0, VaultAccent};
using Grid = std::array<uint8_t, Cols * Rows>;
const VaultMachine &M() { return vaultAcxel(); }
int place(const VaultPatch &p, int k) { return vaultPlace(M().param[k], p.v[size_t(k)]); }
void light(Grid &g, int x, int y, uint8_t l) { if (x >= 0 && x < Cols && y >= 0 && y < Rows) { auto &q = g[size_t((Rows - 1 - y) * Cols + x)]; q = std::max(q, l); } }   // (y: from below)
int high(float v) { return std::clamp(int(std::lround(v * float(Rows - 1))), 0, Rows - 1); }
std::shared_ptr<const VaultSound> soundAt(const VaultPatch &p, int which) { const int k = place(p, AxSoundA + which); return k == 0 ? nullptr : k == AxOwnSound ? p.sound[size_t(which)] : axModel(k - 1); }
// a sound's cells over its time: where each sounds, as bright as it is loud
void tracks(const VaultSound &s, int cols, int rows, const std::function<void(int, int, float)> &dot) {
  for (int x = 0; x < cols; ++x) { const int f = std::min(s.frames - 1, x * s.frames / cols); for (int c = 0; c < std::min(s.cells, 96); ++c) { const size_t at = size_t(c) * size_t(s.frames) + size_t(f); const float a = axLevel(s.level[at]); if (a < .004f) continue; const float o = float(s.pitch[at]) / 3072; const int y = int((o + 1) / 6 * float(rows)); if (y >= 0 && y < rows) dot(x, y, a); } }
}
void bars(Grid &g, const float *v, int now, bool middle) {   // 32 values, two columns each
  for (int k = 0; k < 32; ++k) { const int y = high(v[k]), mid = Rows / 2; for (int x = 2 * k; x < 2 * k + 2; ++x) { if (middle) for (int q = std::min(y, mid); q <= std::max(y, mid); ++q) light(g, x, q, LFill); else for (int q = 0; q < y; ++q) light(g, x, q, LFill); light(g, x, y, k == now ? LHand : LOn); } }
}
void line(Grid &g, const float *v, uint8_t l, int now) {   // a curve, its points joined
  for (int x = 0; x < Cols; ++x) { const float t = float(x) / 2; const int a = std::min(31, int(t)), b = std::min(31, a + 1); const float f = t - float(a); const int y = high(v[a] + (v[b] - v[a]) * f), z = high(v[a]); light(g, x, x & 1 ? y : z, l); if (x & 1 && std::abs(high(v[b]) - z) > 2) for (int q = std::min(z, high(v[b])) + 1; q < std::max(z, high(v[b])); ++q) light(g, x, q, l == LOn ? uint8_t(LFill) : uint8_t(LFaint)); if (a == now) light(g, x, z, LHand); }
}
void spectrum(Grid &g, const VaultState &s) { for (int x = 0; x < Cols; ++x) { const int h = int(s.view.form[size_t(x)]) * Rows / 101; for (int q = 0; q < h; ++q) light(g, x, q, q == h - 1 ? LOn : LFill); light(g, x, 0, LFaint); } }
int envelopeOf(int d) { return d == AdCellVolume ? EnCells : d == AdCellPitch ? EnPitch : d == AdVolume ? EnVolume : d == AdFilter ? EnFilter : d == AdFm ? EnFm : d == AdColour ? EnColour : -1; }
void lights(Grid &g, const VaultState &s, int k) {
  g.fill(LOff); const auto &p = s.patch; const float *v = p.v.data(); const int d = M().param[k].section, row = axRowOf(k), now = row >= 0 ? axColumnOf(k) : -1; int first = 0; const int keys = axKeysOf(d, first), base = first + keys, shown = row >= 0 ? row : axHome(d); const bool running = s.view.voice[8] >= 0;
  auto column = [&](float t) { if (t < 0) return; const int x = std::clamp(int(t * float(Cols - 1) + .5f), 0, Cols - 1); for (int q = 0; q < Rows; ++q) light(g, x, q, q % 2 ? uint8_t(LOff) : uint8_t(LOther)); };
  switch (d) {
    case AdSound: { const int which = k == AxSoundB ? 1 : k == AxSoundA ? 0 : v[AxMorph] > .5f; auto one = soundAt(p, which); if (one) { tracks(*one, Cols, Rows, [&](int x, int y, float a) { light(g, x, y, a > .12f ? LOn : a > .03f ? LFill : LOther); }); if (running) for (int q = 0; q < Rows; q += 2) light(g, int(s.view.voice[8] * 63), q, LNow); } else bars(g, v + AxAmp, -1, false); break; }
    case AdCells: case AdPlay: spectrum(g, s); break;
    case AdAmp: bars(g, v + base, now, false); break; case AdBeat: bars(g, v + base, now, true); break; case AdPhase: bars(g, v + base, now, false); break;
    case AdInt: for (int c = 0; c < 32; ++c) { light(g, 2 * c, c, LFaint); light(g, 2 * c + 1, c, LFaint); const int y = place(p, base + c); for (int x = 0; x < 2; ++x) light(g, 2 * c + x, y, c == now ? LHand : LOn); } break;
    case AdWave: for (int c = 0; c < 32; ++c) { const int y = std::min(31, place(p, base + c)); for (int x = 0; x < 2; ++x) { for (int q = 0; q < y; q += 4) light(g, 2 * c + x, q, LFaint); light(g, 2 * c + x, y, c == now ? LHand : LOn); } } break;
    case AdDrawn: for (int x = 0; x < Cols; x += 2) light(g, x, 15, LFaint); line(g, v + base, LOn, now); break;
    case AdLfo1: case AdLfo2: { if (shown == 0) { for (int x = 0; x < Cols; x += 2) light(g, x, 15, LFaint); if (d == AdLfo1 && running) column(s.view.voice[15]); } line(g, v + base + shown * AxPoints, LOn, now); break; }
    default: {   // an envelope: the one of its two shapes that is chosen, the other behind it; where the newest note is; where it holds and loops
      const int e = envelopeOf(d); const auto &c = AxCurves[e]; if (d == AdCellPitch) for (int x = 0; x < Cols; x += 2) light(g, x, 15, LFaint); line(g, v + base + (shown ^ 1) * AxPoints, LOther, -1); const int hold = place(p, c.hold), loop = place(p, c.loop); if (hold) for (int q = 0; q < Rows; q += 3) light(g, 2 * hold - 2, q, LFill); if (hold && loop && loop < hold) for (int x = 2 * loop - 2; x <= 2 * hold - 2; ++x) light(g, x, 0, LFill); if (running) column(s.view.voice[size_t(9 + e)]); line(g, v + base + shown * AxPoints, LOn, now); }
  }
}
const Canvas &tile(int size) {   // the lights, side by side, dark to bright
  static KeptCanvas big, small; auto &kept = size == Pitch ? big : small; if (kept.c.h != size) { Canvas t(size * Lights, size); t.rect(0, 0, t.w, t.h, 0x060405); for (int k = 0; k < Lights; ++k) smoothDisc(t, (float(k) + .5f) * float(size), float(size) / 2, float(size) * .36f, Lamp[k]); kept.c = std::move(t); } return kept.c;
}
void matrix(Canvas &c, const Grid &g, int x0, int y0, int pitch) {
  const auto &t = tile(pitch); for (int r = 0; r < Rows; ++r) for (int q = 0; q < Cols; ++q) { const int l = g[size_t(r * Cols + q)]; for (int j = 0; j < pitch; ++j) std::memcpy(&c.pixels[size_t(y0 + r * pitch + j) * size_t(c.w) + size_t(x0 + q * pitch)], &t.pixels[size_t(j) * size_t(t.w) + size_t(l * pitch)], size_t(pitch) * 4); }
}
void key(Canvas &c, const VaultState &g, int k, float x, float y, float w) {
  const auto &q = M().param[k]; const bool on = g.at == k, dead = M().idle(g.patch.v.data(), k) && k != AxVolume && k != AxVoiceMost && k != AxCards; const float v = g.patch.v[size_t(k)], x0 = x - w / 2; const uint32_t body = blend(on ? 0x223140 : Key, VaultAccent, g.lit[size_t(k)] * .7f);
  smoothBox(c, x0, y - 32, w, 64, 6, body); if (on) smoothFrame(c, x0, y - 32, w, 64, 6, 4, VaultAccent); centre(c, x, y - 10, w - 14, q.label, 19, dead ? 0x565c64 : on ? VaultAccent : Dim); centre(c, x, y + 17, w - 14, vaultValueText(g.patch, k), 27, dead ? 0x6a7078 : Print);
  if (!q.steps) { const float a = x0 + 10, b = w - 20; smoothBox(c, a, y + 23, b, 4, 2, 0x2b2f35); const uint32_t col = dead ? 0x565c64 : 0xff4030; if (q.unit == VuBipolar || q.unit == VuSemis) { const float m = a + b / 2, t = a + b * v; if (std::fabs(t - m) > 1.5f) smoothBox(c, std::min(m, t), y + 23, std::fabs(t - m), 4, 2, col); smoothBox(c, m - 1.5f, y + 21, 3, 8, 1, Dim); } else if (v > .01f) smoothBox(c, a, y + 23, std::max(4.f, b * v), 4, 2, col); }
  for (auto &t : g.patch.stick) if (t.param == k) smoothDisc(c, x0 + w - 12, y - 20, 5, Bone);
}
std::string curveName(int k) { std::string n = M().param[k].name; while (!n.empty() && (std::isdigit(static_cast<unsigned char>(n.back())) || n.back() == ' ')) n.pop_back(); return n; }
std::string soundLine(const VaultPatch &p) {
  const auto name = [&](int w) { const int k = place(p, AxSoundA + w); return k == 0 ? std::string("CELLS") : k == AxOwnSound ? p.sound[size_t(w)] ? p.sound[size_t(w)]->name : std::string("CELLS") : std::string(axModelName(k - 1)); };
  const std::string a = name(0), b = name(1); return p.v[AxMorph] > .01f && a != b ? a + " > " + b + "  " + vaultValueText(p, AxSwap) : a;
}
void panel(Canvas &c, const Editor &, VaultState &g) {
  smoothBox(c, 0, 46, Wide, High - 46, 0, 0x000000); smoothBox(c, 2, 48, Wide - 4, High - 50, 8, Face); g.at = std::clamp(g.at, 0, M().params - 1); const int k = g.at, d = M().param[k].section; int first = 0; const int keys = axKeysOf(d, first), row = axRowOf(k), rows = axRows(d);
  Grid grid; lights(grid, g, k); smoothBox(c, GridX - 6, GridY - 6, Cols * Pitch + 12, Rows * Pitch + 12, 6, 0x060405); smoothFrame(c, GridX - 6, GridY - 6, Cols * Pitch + 12, Rows * Pitch + 12, 6, 2, row >= 0 ? VaultAccent : Rule); matrix(c, grid, GridX, GridY, Pitch);
  for (int q = first; q < first + keys; ++q) { float x, y; M().place(q, x, y); int same = 0; for (int o = first; o < first + keys; ++o) { float u, w; M().place(o, u, w); same += w == y; } key(c, g, q, x, y, 1000.f / float(std::max(same, 4)) - 8); }
  if (!keys) { centre(c, Wide / 2, 98, 900, M().section[d].name, 46, Print); const int col = axColumnOf(k); centre(c, Wide / 2, 620, 900, d == AdDrawn ? std::to_string(col + 1) : "CELL " + std::to_string(col + 1), 40, VaultAccent); }
  else if (row >= 0 && rows > 1 && d != AdLfo1 && d != AdLfo2 && (d == AdCellVolume || d == AdCellPitch)) {   // which of its curves
    const int n = rows; const float w = 1000.f / float(n); static const char *const z4[] = {"LOW", "LOW MID", "HIGH MID", "HIGH"}, *const z2[] = {"LOW", "HIGH"}; for (int q = 0; q < n; ++q) { const float x = 12 + (float(q) + .5f) * w; const bool on = q == row; smoothBox(c, x - w / 2 + 3, 576, w - 6, 60, 6, on ? 0x223140 : Key); centre(c, x, 600, w - 16, n > 4 ? z4[q / 2] : z2[q / 2], 21, on ? VaultAccent : Dim); centre(c, x, 628, w - 16, q & 1 ? "HARD" : "SOFT", 25, on ? Print : Dim); }
  }
  smoothBox(c, 12, 646, 1000, 70, 5, 0x03100d); smoothFrame(c, 12, 646, 1000, 70, 5, 2, 0x20443c); const bool untouched = !g.touched && !g.playing && !g.view.events; const std::string head = row >= 0 ? curveName(k) : M().section[d].name;
  text(c, 30, 677, 560, head, 29, Glow); ending(c, 996, 677, 380, vaultRecipeName(g.patch), 29, Glow); text(c, 30, 709, 700, untouched ? "FORGET TECHNOLOGY : THINK MUSIC" : soundLine(g.patch), 28, dimmed(Glow, .8f)); ending(c, 996, 709, 230, vaultValueText(g.patch, AxSpectra), 28, dimmed(Glow, .8f));
  for (int q = 0; q < 8; ++q) { const float l = std::sqrt(std::clamp(g.view.voice[size_t(q)], 0.f, 1.f)), x = 16 + float(q) * 84; smoothBox(c, x, 725, 78, 34, 4, blend(0x121417, VaultAccent, l)); if (l > .05f && g.view.note[size_t(q)] >= 0) centre(c, x + 39, 750, 70, noteName(g.view.note[size_t(q)]), 25, l > .6f ? 0x0b0d11 : Bone); }
  for (int q = 0; q < AxDisplays; ++q) smoothBox(c, 702 + float(q) * 18, 734, 13, 16, 3, q == d ? VaultAccent : 0x2b2f35);
}
void portrait(Canvas &c, float x, float y, float w, float h) {   // the Grapher with a voice talking on it
  static KeptCanvas card; if (card.c.w != int(w)) {
    Canvas t{int(w), int(h)}; t.rect(0, 0, t.w, t.h, 0x000000); smoothBox(t, 0, 0, w, h, 8, Face); Grid g; g.fill(LOff); if (const auto s = axModel(18)) tracks(*s, Cols, Rows, [&](int a, int b, float l) { light(g, a, b, l > .1f ? LOn : l > .025f ? LFill : LOther); }); matrix(t, g, 6, 5, 10);
    smoothBox(t, 660, 14, 270, 96, 5, 0x03100d); smoothFrame(t, 660, 14, 270, 96, 5, 2, 0x20443c); centre(t, 795, 56, 250, "FORGET TECHNOLOGY :", 27, Glow); centre(t, 795, 94, 250, "THINK MUSIC", 27, Glow);
    static const char *const n[] = {"AMP", "INT", "BEAT", "PHASE", "VOL", "FL", "FM", "COLOR"}; for (int k = 0; k < 8; ++k) { const float a = 660 + float(k % 2) * 138, b = 126 + float(k / 2) * 49; smoothBox(t, a, b, 132, 42, 5, Key); centre(t, a + 66, b + 30, 120, n[k], 26, Print); } card.c = std::move(t);
  }
  for (int j = 0; j < card.c.h; ++j) std::memcpy(&c.pixels[size_t(int(y) + j) * Wide + size_t(x)], &card.c.pixels[size_t(j) * size_t(card.c.w)], size_t(card.c.w) * 4);
}
void thumb(Canvas &c, const VaultPatch &p, float x, float y, float w, float h) {   // its sound in lights, or its levels
  const auto a = soundAt(p, 0), b = p.v[AxMorph] > .02f ? soundAt(p, 1) : nullptr; const int cols = std::max(8, int(w / 4)), rows = std::max(4, int(h / 4)); const float dx = w / float(cols), dy = h / float(rows);
  auto lay = [&](const VaultSound &s, uint32_t col) { tracks(s, cols, rows, [&](int q, int r, float l) { if (l > .012f) c.rect(int(x + float(q) * dx), int(y + h - float(r + 1) * dy), std::max(2, int(dx) - 1), std::max(2, int(dy) - 1), l > .08f ? col : dimmed(col, .5f)); }); };
  if (!a) for (int k = 0; k < AxCells; ++k) { const float l = p.v[size_t(AxAmp + k)] * h, u = w / AxCells; if (l > 1) c.rect(int(x + float(k) * u), int(y + h - l), std::max(2, int(u) - 1), int(l), b ? 0x8c241c : 0xff4030); } if (b) lay(*b, 0xffa030); if (a) lay(*a, 0xff4030);
}
} // namespace
const VaultLook vaultAcxelLook = {panel, portrait, thumb};
} // namespace amalthea
