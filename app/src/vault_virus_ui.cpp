// SPDX-License-Identifier: GPL-3.0-or-later
// The Virus C's panel, black with white lettering: seven rows of its knobs. As on the instrument several units share a place, and SELECT
// (ENTER here) shows the next of them: its three oscillators, its LFOs and the matrix, its patch and its effects.
#include "vault_virus.hpp"
#include "kept_canvas.hpp"
#include "vault_ui.hpp"
#include <cstring>
namespace amalthea {
using namespace vault_look;
namespace {
constexpr uint32_t Face = 0x0c0d0f, Raised = 0x15171a, Edge = 0x33373c, Print = 0xf2f3f4, Knob = 0x212429, Rim = 0x4a4f56, Red = 0xff4438, Dark = 0x3a1512, Glass = 0x0f0605, Dead = 0x6d7379;
constexpr float Left = 126, Cell = 73.8f, Top = 176, Pitch = 84.5f, Radius = 21;
constexpr int RowsShown = 7;
int shown[ViGroups] = {0, 3, 5, 6, 9, 0, 15};   // the unit each place shows
bool sharing(int u) { const int g = virusUnit(u).group; return g == 0 || g == 4 || g == 6; }
struct Spot { float x, y; int row; };
Spot spotOf(int k) {
  const int u = virusUnitOf(k); const auto &q = virusUnit(u); int i = k - q.first, row = q.row, col = i;
  if (u == 4) col = 7 + i; if (u == 7) col = 6 + i; if (u == 8) col = 11;
  if (u == 9 || u == 10) { if (i >= 8) { ++row; col = i - 8; } } if (u == 12) { if (i >= 8) { ++row; col = i - 8; } }
  return {Left + (float(col) + .5f) * Cell, Top + float(row) * Pitch + 48, row};
}
bool visible(int k) { const int u = virusUnitOf(k); return !sharing(u) || shown[virusUnit(u).group] == u; }
void show(int k) { const int u = virusUnitOf(k); if (sharing(u)) shown[virusUnit(u).group] = u; }
const VaultMachine &M() { return vaultVirus(); }
int whole(const VaultPatch &p, int number) { const int k = virusOf(number); return virusWhole(k, p.v[size_t(k)]); }
void knob(Canvas &c, float x, float y, float r, const VaultParam &q, float v, bool hot, bool dead, float glow) {   // black, a white line, its travel lit around it
  constexpr float From = Pi * .75f, Way = Pi * 1.5f; auto arc = [&](float a, float b, uint32_t col, float t) { const int n = std::max(1, int(std::fabs(b - a) * 24)); float px = 0, py = 0; for (int i = 0; i <= n; ++i) { const float w = From + Way * (a + (b - a) * float(i) / float(n)), nx = x + std::cos(w) * (r + 4), ny = y + std::sin(w) * (r + 4); if (i) smoothLine(c, px, py, nx, ny, t, col); px = nx; py = ny; } };
  const uint32_t lit = hot ? VaultAccent : dead ? 0x59302c : blend(Red, Bone, glow); arc(0, 1, 0x2a2d32, 3); const float zero = q.unit == VuBipolar ? .5f : 0; if (std::fabs(v - zero) > .006f) arc(zero, v, lit, 3.6f);
  smoothDisc(c, x, y, r, hot ? 0x3a4652 : Knob); smoothRing(c, x, y, r, 1.8f, hot ? VaultAccent : Rim); const float a = From + Way * v; smoothLine(c, x + std::cos(a) * r * .25f, y + std::sin(a) * r * .25f, x + std::cos(a) * (r - 2), y + std::sin(a) * (r - 2), 3.4f, dead && !hot ? Dead : Print);
}
void control(Canvas &c, const VaultState &g, int k, bool hot, bool stuck) {
  const auto &q = M().param[k]; const Spot s = spotOf(k); const float v = g.patch.v[size_t(k)], glow = g.lit[size_t(k)]; const bool dead = M().idle(g.patch.v.data(), k); const uint32_t ink = hot ? VaultAccent : dead ? Dead : Print;
  centre(c, s.x, s.y - 29, Cell - 4, q.label, 18, ink);
  if (q.steps) { const float w = Cell - 6, h = 38; smoothBox(c, s.x - w / 2, s.y - h / 2 + 1, w, h, 4, hot ? VaultAccent : blend(Glass, VaultAccent, glow * .6f)); smoothFrame(c, s.x - w / 2, s.y - h / 2 + 1, w, h, 4, 1.5f, hot ? VaultAccent : Edge); centre(c, s.x, s.y + 8, w - 6, vaultValueText(g.patch, k), 21, hot ? 0x0b0d10 : dead ? 0x8a3c36 : Red); }
  else knob(c, s.x, s.y + 2, Radius - 3, q, v, hot, dead, glow);
  if (stuck) smoothFrame(c, s.x - Cell / 2 + 1, s.y - 46, Cell - 2, 75, 6, 2.4f, Bone);
}
// ---- the display's picture: what is in hand, drawn
void line(Canvas &c, const std::vector<float> &q, float x, float y, float w, float h, uint32_t col, float t) { for (size_t i = 1; i < q.size(); ++i) smoothLine(c, x + w * float(i - 1) / float(q.size() - 1), y + h / 2 - q[i - 1] * h * .46f, x + w * float(i) / float(q.size() - 1), y + h / 2 - q[i] * h * .46f, t, col); }
float table(int wave, float at) { at -= std::floor(at); const float *t = virusWave(wave); if (!t) return std::sin(2 * Pi * at); const float f = at * ViShape; const int i = int(f) % ViShape; return t[i] + (t[(i + 1) % ViShape] - t[i]) * (f - std::floor(f)); }
std::vector<float> oscillator(int shape, int width, int wave) {   // from its wave through a sawtooth to a pulse, as SHAPE goes
  std::vector<float> o; const float duty = .5f - float(width) / 127 * .48f; for (int i = 0; i < 200; ++i) { const float a = float(i) / 199 * 2, p = a - std::floor(a), saw = 1 - 2 * p, pulse = p < duty ? 1.f : -1.f; o.push_back(shape <= 64 ? table(wave, a) + (saw - table(wave, a)) * float(shape) / 64 : saw + (pulse - saw) * float(shape - 64) / 63); } return o;
}
std::vector<float> lfo(int shape, int contour) { std::vector<float> o; const float mid = std::clamp(float(contour) / 127, .02f, .98f); for (int i = 0; i < 200; ++i) { const float a = float(i) / 199 * 2, p = a - std::floor(a), w = p < mid ? p / mid * .5f : .5f + (p - mid) / (1 - mid) * .5f; const int s = int(a * 5); static const float held[] = {.3f, -.6f, .9f, -.2f, .5f, -.9f, .1f, .7f, -.4f, .8f, 0}; o.push_back(shape == 0 ? std::sin(2 * Pi * w) : shape == 1 ? 1 - 4 * std::fabs(w - .5f) : shape == 2 ? 1 - 2 * p : shape == 3 ? (p < mid ? 1.f : -1.f) : shape == 4 ? held[s] : shape == 5 ? held[s] + (held[s + (s < 10)] - held[s]) * (a * 5 - float(s)) : table(shape - 4, a)); } return o; }
void envelope(Canvas &c, const VaultPatch &p, int first, float x, float y, float w, float h, uint32_t col) {   // attack, decay, sustain with its slope, release
  const float a = float(whole(p, first)) / 127, d = float(whole(p, first + 1)) / 127, s = float(whole(p, first + 2)) / 127, t = float(whole(p, first + 3) - 64) / 64, r = float(whole(p, first + 4)) / 127; const float e = whole(p, first + 3) == 64 ? s : std::clamp(s + (t > 0 ? 1 - s : -s) * std::fabs(t), 0.f, 1.f); const float at[] = {0, a * .24f, a * .24f + d * .24f, a * .24f + d * .24f + .24f, a * .24f + d * .24f + .24f + r * .26f}, up[] = {0, 1, s, e, 0};
  for (int i = 1; i < 5; ++i) { float px = x + at[i - 1] * w, py = y + h - up[i - 1] * h; for (int j = 1; j <= 10; ++j) { const float f = float(j) / 10, u = i == 2 || i == 4 ? 1 - std::pow(1 - f, 2.6f) : f, nx = x + (at[i - 1] + (at[i] - at[i - 1]) * f) * w, ny = y + h - (up[i - 1] + (up[i] - up[i - 1]) * u) * h; smoothLine(c, px, py, nx, ny, 3, col); px = nx; py = ny; } }
}
void filters(Canvas &c, const VaultPatch &p, float x, float y, float w, float h, uint32_t col) {   // the two of them, each as it lets through
  const bool link = whole(p, 128 + 32); for (int f = 1; f >= 0; --f) { const int mode = whole(p, 51 + f), cut = f ? (link ? std::clamp(whole(p, 40) + whole(p, 41) - 64, 0, 127) : whole(p, 41)) : whole(p, 40); const float fc = float(cut) / 127, q = float(whole(p, 42 + f)) / 127; float px = 0, py = 0;
    for (int i = 0; i <= 90; ++i) { const float o = float(i) / 90, d = (o - fc) * 10, r = std::exp2(d), k = 1.5f - q * 1.4f, den = std::sqrt((1 - r * r) * (1 - r * r) + k * k * r * r); const int kind = mode > 3 ? 0 : mode; const float g = kind == 0 ? 1 / den : kind == 1 ? r * r / den : kind == 2 ? 1.2f * r / den : std::fabs(1 - r * r) / den; const float ny = y + h - std::clamp(.62f + .17f * std::log2(std::max(g, 1e-3f)), 0.f, 1.f) * h, nx = x + o * w; if (i) smoothLine(c, px, py, nx, ny, f ? 2 : 3, f ? dimmed(col, .5f) : col); px = nx; py = ny; } }
}
void picture(Canvas &c, const VaultPatch &p, int k, float x, float y, float w, float h) {
  const int u = virusUnitOf(k); switch (u) {
    case 0: line(c, oscillator(whole(p, 17), whole(p, 18), whole(p, 19)), x, y, w, h, Red, 3); return; case 1: line(c, oscillator(whole(p, 22), whole(p, 23), whole(p, 24)), x, y, w, h, Red, 3); return;
    case 2: case 3: { const int m = whole(p, 128 + 41), b = whole(p, 33); if (u == 2 && !m) return; if (u == 2) { line(c, m == 1 ? oscillator(whole(p, 22), whole(p, 23), whole(p, 24)) : m == 2 ? oscillator(64, 0, 0) : m == 3 ? oscillator(127, 0, 0) : oscillator(0, 0, m - 4), x, y, w, h, Red, 3); return; } auto one = oscillator(whole(p, 17), whole(p, 18), whole(p, 19)), two = oscillator(whole(p, 22), whole(p, 23), whole(p, 24)); for (size_t i = 0; i < one.size(); ++i) one[i] = one[i] * (1 - float(b) / 127) + two[i] * float(b) / 127; line(c, one, x, y, w, h, Red, 3); return; }
    case 4: case 5: filters(c, p, x, y, w, h, Red); return; case 6: envelope(c, p, 54, x, y, w, h, Red); return; case 7: case 8: envelope(c, p, 59, x, y, w, h, Red); return;
    case 9: line(c, lfo(whole(p, 68), whole(p, 71)), x, y, w, h, Red, 3); return; case 10: line(c, lfo(whole(p, 80), whole(p, 83)), x, y, w, h, Red, 3); return; case 11: line(c, lfo(whole(p, 128 + 8), 64), x, y, w, h, Red, 3); return; case 17: line(c, lfo(whole(p, 110), 64), x, y, w, h, Red, 3); return;
    case 12: case 13: { static const int way[][3] = {{64, 65, 66}, {67, 68, 69}, {67, 70, 71}, {72, 73, 74}, {72, 75, 76}, {72, 77, 78}, {103, 104, 105}, {106, 107, 108}, {109, 110, 111}}; const int first = u == 12 ? 0 : 6, n = u == 12 ? 6 : 3; for (int i = 0; i < n; ++i) { const auto &a = way[first + i]; const bool live = whole(p, 128 + a[0]) && whole(p, 128 + a[1]); const float ly = y + h * (float(i) + .5f) / float(n), am = float(whole(p, 128 + a[2]) - 64) / 64; smoothDisc(c, x + 8, ly, live ? 5 : 3, live ? Red : Dark); smoothLine(c, x + w / 2 + 8, ly, x + w / 2 + 8 + am * (w / 2 - 16), ly, 6, live ? Red : Dark); } smoothLine(c, x + w / 2 + 8, y, x + w / 2 + 8, y + h, 1.4f, Dark); return; }
    default: { const auto &q = virusUnit(u); for (int i = 0; i < q.count; ++i) { const float v = p.v[size_t(q.first + i)], bx = x + w * float(i) / float(q.count); smoothBox(c, bx, y, w / float(q.count) - 4, h, 2, Dark); smoothBox(c, bx, y + h * (1 - v), w / float(q.count) - 4, std::max(2.f, h * v), 2, q.first + i == k ? VaultAccent : Red); } return; }
  }
}
void panel(Canvas &c, const Editor &, VaultState &g) {
  const auto &m = M(); smoothBox(c, 0, 46, Wide, High - 46, 0, 0x000000); smoothBox(c, 4, 48, 1016, 718, 8, Face); smoothFrame(c, 4, 48, 1016, 718, 8, 2, Edge); g.at = std::clamp(g.at, 0, m.params - 1); const int k = g.at; show(k); auto stuck = [&](int id) { for (auto &s : g.patch.stick) if (s.param == id) return true; return false; };
  smoothBox(c, 14, 57, 740, 110, 6, Glass); smoothFrame(c, 14, 57, 740, 110, 6, 2, Edge);
  if (!virusThere()) { centre(c, 384, 108, 710, "VIRUS C NEEDS ITS ROM", 42, 0xf0b454); centre(c, 384, 147, 710, "AMALTHEA / VIRUS / first_c_650x352.mid", 26, Print); }
  else { text(c, 28, 91, 430, m.param[k].name, 26, Red); text(c, 28, 153, 430, vaultValueText(g.patch, k), 62, Red); picture(c, g.patch, k, 478, 70, 262, 84); }
  smoothText(c, 770, 90, "access", 25, Print); text(c, 770, 136, 236, "VIRUS C", 50, Print); for (int i = 0; i < 16; ++i) smoothDisc(c, 776 + float(i) * 15.4f, 155, 5, blend(Dark, Red, std::sqrt(std::clamp(g.view.voice[size_t(i)], 0.f, 1.f))));
  static const char *const name[RowsShown] = {"OSC", "MIXER", "FILTERS", "FILTER ENV", "", "", ""}; const int hotGroup = virusUnit(virusUnitOf(k)).group;
  for (int r = 0; r < RowsShown; ++r) { const float y = Top + float(r) * Pitch; if (r != 5) { const float h = r == 4 ? Pitch * 2 - 4 : Pitch - 4; smoothBox(c, 10, y, 1004, h, 5, Raised); smoothBox(c, 10, y, Left - 14, h, 5, 0x1e2125); if (r == 0 || r == 4 || r == 6) { const int group = r, u = shown[group]; const auto &q = virusUnit(u); centre(c, 66, y + (r == 4 ? 52.f : 40.f), 104, q.name, 24, hotGroup == group ? VaultAccent : Print); int n = 0; for (int i = 0; i < ViUnits; ++i) n += virusUnit(i).count && virusUnit(i).group == group; int at = 0; for (int i = 0; i < ViUnits; ++i) if (virusUnit(i).count && virusUnit(i).group == group) { smoothDisc(c, 66 + (float(at) - float(n - 1) / 2) * 17, y + (r == 4 ? 84.f : 62.f), 5.5f, i == u ? Red : Dark); ++at; } } else centre(c, 66, y + 49, 104, name[r], 24, hotGroup == r ? VaultAccent : Print); } }
  centre(c, Left + 5.5f * Cell, Top + 3 * Pitch + 49, Cell - 6, "AMP ENV", 22, Print); smoothLine(c, Left + 7 * Cell - 1, Top + Pitch + 8, Left + 7 * Cell - 1, Top + 2 * Pitch - 12, 1.6f, Edge);
  for (int i = 0; i < m.params; ++i) if (visible(i) && i != k) control(c, g, i, false, stuck(i)); control(c, g, k, true, stuck(k));
}
void portrait(Canvas &c, float x, float y, float w, float h) {   // the whole of it, small, with a sound on it
  static KeptCanvas card; Canvas &small = card.c; static bool there = false; if (small.w != int(w) || small.h != int(h) || there != virusThere()) {
    there = virusThere(); VaultState g; g.patch.machine = VmVirus; vaultRecall(g.patch, VmVirus, 0); g.at = virusOf(40); int was[ViGroups]; std::copy(std::begin(shown), std::end(shown), was); Canvas big(Wide, High); Editor e; panel(big, e, g); std::copy(std::begin(was), std::end(was), shown); small = Canvas(int(w), int(h)); const float top = 48, tall = 720, scale = std::min(w / 1024.f, h / tall), ox = (w - 1024 * scale) / 2, oy = (h - tall * scale) / 2, step = 1 / scale;
    for (int j = 0; j < int(h); ++j) for (int i = 0; i < int(w); ++i) { const float u = (float(i) - ox) * step, t = (float(j) - oy) * step; uint32_t &o = small.pixels[size_t(j) * size_t(small.w) + size_t(i)]; o = 0xff07090c; if (u < 0 || t < 0 || u >= 1024 || t >= tall) continue; float s[3]{}, n = 0; for (float b = 0; b < step; b += 1) for (float a = 0; a < step; a += 1) { const int px = std::min(1023, int(u + a)), py = std::min(767, int(top + t + b)); const uint32_t q = big.pixels[size_t(py) * Wide + size_t(px)]; for (int k = 0; k < 3; ++k) s[k] += float(q >> (8 * k) & 255); n += 1; } o = 0xff000000u | uint32_t(s[2] / n) << 16 | uint32_t(s[1] / n) << 8 | uint32_t(s[0] / n); }
  }
  for (int j = 0; j < small.h; ++j) std::memcpy(&c.pixels[size_t(int(y) + j) * Wide + size_t(x)], &small.pixels[size_t(j) * size_t(small.w)], size_t(small.w) * 4);
}
void thumb(Canvas &c, const VaultPatch &p, float x, float y, float w, float h) { filters(c, p, x, y, w * .48f, h, Red); envelope(c, p, 59, x + w * .52f, y, w * .48f, h, Red); }
} // namespace
void virusPlace(int k, float &x, float &y) { const Spot s = spotOf(std::clamp(k, 0, M().params - 1)); x = s.x; y = std::min(s.y, 440.f); }
int virusRow(int k, int d) {   // the row above or below, the nearest of what it shows; round at the ends
  show(k); const Spot at = spotOf(k); for (int step = 1; step <= RowsShown; ++step) { const int r = ((at.row + d * step) % RowsShown + RowsShown) % RowsShown; int best = -1; float near = 1e9f; for (int i = 0; i < M().params; ++i) if (visible(i)) { const Spot s = spotOf(i); if (s.row == r && std::fabs(s.x - at.x) < near) { near = std::fabs(s.x - at.x); best = i; } } if (best >= 0) return best; } return k;
}
int virusPress(int k) {   // SELECT: the next unit in that place, at the same knob if it has one; where nothing shares it, the envelope or half beside it
  const int u = virusUnitOf(k), group = virusUnit(u).group, i = k - virusUnit(u).first; for (int d = 1; d < ViUnits; ++d) { const int n = (u + d) % ViUnits; if (virusUnit(n).count && virusUnit(n).group == group) return virusUnit(n).first + std::min(i, virusUnit(n).count - 1); } return k;
}
const VaultLook vaultVirusLook = {panel, portrait, thumb};
} // namespace amalthea
