// SPDX-License-Identifier: GPL-3.0-or-later
// The Wavestation's panel: its wide display, its vector stick in a square turned on its corner with A, B, C, D at the points, and rows
// of keys. One face for a wave at a time, one for what is common to all four; ENTER goes from one to the next.
#include "vault_wavestation.hpp"
#include "kept_canvas.hpp"
#include "vault_ui.hpp"
#include <cstring>
namespace amalthea {
using namespace vault_look;
namespace {
constexpr uint32_t Face = 0x0b0c0e, Edge = 0x303439, Print = 0xf0f1f2, Key = 0x1c1f23, Glass = 0x06161c, Glow = 0x63d6e8, Deep = 0x11343e, Dim = 0x8a9098;
constexpr float RowY[5] = {354, 442, 530, 618, 706}, Tall = 64;   // the middle of each row
struct Run { int first, count, row; float x0, x1; const char *head; float lead = 1; };   // (lead: how much wider its first key is, where a name goes)
const Run WaveRuns[] = {{WwWave, 5, 0, 12, 574, "OSCILLATOR", 1.7f}, {WwPitchSource, 4, 0, 584, 1012, "PITCH"}, {WwCut, 7, 1, 12, 1012, "FILTER"}, {WwE0, 9, 2, 12, 1012, "ENVELOPE 1"}, {WwA1, 11, 3, 12, 1012, "AMPLIFIER"}, {WwRate1, 7, 4, 12, 508, "LFO"}, {WwSteps, 7, 4, 518, 1012, "WAVE SEQUENCE"}};
const Run CommonRuns[] = {{WcWaves, 6, 0, 12, 756, "PATCH"}, {WcStickX, 2, 0, 766, 1012, "VECTOR STICK"}, {WcX, 8, 1, 12, 1012, "MIX ENVELOPE"}, {WcT, 9, 2, 12, 1012, "MIX TIMES AND MODULATION"}, {WcPlace, 3, 3, 12, 342, "PLACEMENT AND BUSES"}, {WcFx1, 6, 3, 352, 1012, "EFFECT 1", 2}, {WcFx2, 6, 4, 352, 1012, "EFFECT 2", 2}};
struct Spot { float x, y, w; };
template <size_t N> Spot in(const Run (&r)[N], int q) { for (auto &a : r) if (q >= a.first && q < a.first + a.count) { const float one = (a.x1 - a.x0 + 5) / (float(a.count - 1) + a.lead), w = q == a.first ? one * a.lead : one, x = q == a.first ? a.x0 : a.x0 + one * (float(q - a.first - 1) + a.lead); return {x + (w - 5) / 2, RowY[a.row], w - 5}; } return {0, 0, 10}; }
Spot spotOf(int k) { return k >= WcWaves ? in(CommonRuns, k) : in(WaveRuns, k % WsWaveControls); }
int shown = 0;   // the wave on the panel
const char *short_(int k) {
  static const char *const wave[] = {"Wave", "Semi", "Fine", "Level", "Bus", "Source", "Amount", "Ramp", "Time", "Cutoff", "Exciter", "Tracking", "Source 1", "Amount 1", "Source 2", "Amount 2", "Level 0", "Time 1", "Level 1", "Time 2", "Level 2", "Time 3", "Level 3", "Time 4", "Velocity", "Time 1", "Level 1", "Time 2", "Level 2", "Time 3", "Level 3", "Time 4", "Velocity", "Source", "Amount", "Key Pan", "1 Rate", "Amount", "Delay", "Shape", "2 Rate", "Amount", "Shape", "Steps", "Waves", "Tuning", "Rhythm", "Time", "Fade", "Dice"};
  static const char *const common[] = {"Waves", "Keys", "Tune", "Volume", "All Cutoff", "All Times", "A-C 0", "A-C 1", "A-C 2", "A-C 3", "B-D 0", "B-D 1", "B-D 2", "B-D 3", "Time 1", "Time 2", "Time 3", "Time 4", "Loop", "A-C Source", "Amount", "B-D Source", "Amount", "A - C", "B - D", "Placement", "Mix C", "Mix D", "Effect"}; static_assert(std::size(wave) == WsWaveControls);
  return k < WcWaves ? wave[k % WsWaveControls] : k <= WcFx1 ? common[k - WcWaves] : k == WcFx2 ? "Effect" : "";
}
const auto &dial(const float *v, int k) { const int u = k > WcFx2 ? WcFx2 : WcFx1; return wavestationFx(vaultPlace(vaultWavestation().param[u], v[u])).dial[k - u - 1]; }
std::string label(const float *v, int k) { if (k > WcFx1 && k != WcFx2) { const auto &d = dial(v, k); if (d.param < 0) return "-"; std::string s = d.name; bool start = true; for (char &x : s) { if (!start && x >= 'A' && x <= 'Z') x = char(x + 32); start = x == ' ' || x == '-'; } return s; } return short_(k); }
void head(Canvas &c, float x0, float x1, float y, const char *s) { const float w = smoothWidth(s, 19); smoothLine(c, x0, y, x1, y, 1.6f, Edge); smoothBox(c, x0 + 10, y - 9, w + 14, 18, 0, Face); smoothText(c, x0 + 17, y + 7, s, 19, Print); }
void glass(Canvas &c, float x, float y, float w, float h) { smoothBox(c, x, y, w, h, 6, Glass); smoothFrame(c, x, y, w, h, 6, 2, Edge); }
void button(Canvas &c, const VaultState &g, int k, bool hot, float glow, bool stuck, bool dead) {
  const Spot s = spotOf(k); const float x = s.x - s.w / 2, y = s.y - Tall / 2; smoothBox(c, x, y, s.w, Tall, 5, hot ? VaultAccent : blend(Key, VaultAccent, glow * .6f)); smoothFrame(c, x, y, s.w, Tall, 5, 1.6f, hot ? VaultAccent : 0x43484f);
  centre(c, s.x, y + 25, s.w - 6, label(g.patch.v.data(), k), 20, hot ? 0x0b0d10 : dead ? Dim : Print); centre(c, s.x, y + 53, s.w - 6, vaultValueText(g.patch, k), 24, hot ? 0x0b0d10 : dead ? 0x3f7480 : Glow); if (stuck) smoothFrame(c, x - 2, y - 2, s.w + 4, Tall + 4, 7, 3, Bone);
}
void shape(Canvas &c, int wave, float x, float y, float w, float h, uint32_t col, float thick) {
  const float *q = wavestationShape(wave); if (!q) { smoothLine(c, x, y + h / 2, x + w, y + h / 2, thick, dimmed(col, .5f)); return; } const bool turn = wavestationSound(wave).kind == 2; const int n = std::min(WsShape, std::max(12, int(w / 2))); float px = x, py = y + h / 2;
  for (int i = 0; i < n; ++i) { const float a = q[i * WsShape / n], nx = x + w * float(i) / float(n - 1); if (turn) { const float ny = y + h / 2 - a * h * .46f; if (i) smoothLine(c, px, py, nx, ny, thick, col); px = nx; py = ny; } else { const float t = std::max(.8f, std::fabs(a) * h * .46f); smoothLine(c, nx, y + h / 2 - t, nx, y + h / 2 + t, std::max(1.4f, w / float(n) * .6f), col); } }
}
// levels against times, as its own display draws an envelope
void envelope(Canvas &c, const float *v, int w, bool amp, float x, float y, float wide, float h, int hot) {
  auto q = [&](int k) { return v[wsWave(w, k)]; }; float l[5], t[4]; if (amp) { l[0] = q(WwA1) > .005f ? 0 : q(WwAL1); l[1] = q(WwAL1); l[2] = q(WwAL2); l[3] = q(WwAL3); l[4] = 0; for (int i = 0; i < 4; ++i) t[i] = q(WwA1 + 2 * i); } else { for (int i = 0; i < 4; ++i) { l[i] = q(WwE0 + 2 * i); t[i] = q(WwT1 + 2 * i); } l[4] = 0; }
  const float hold = wide * .1f; float px = x, py = y + h - l[0] * h; const int first = amp ? int(WwA1) : int(WwE0); auto dot = [&](float a, float b, bool on) { smoothDisc(c, a, b, on ? 8 : 5, on ? VaultAccent : Print); }; smoothLine(c, x, y + h, x + wide, y + h, 1.4f, Deep); if (!amp) dot(px, py, hot == first);
  for (int i = 0; i < 4; ++i) { if (i == 3) { smoothLine(c, px, py, px + hold, py, 3.2f, Glow); px += hold; } const float nx = px + 3 + t[i] * wide * .215f, ny = y + h - l[i + 1] * h; smoothLine(c, px, py, nx, ny, 3.2f, Glow); px = nx; py = ny; const int tk = amp ? WwA1 + 2 * i : WwT1 + 2 * i, lk = amp ? WwAL1 + 2 * i : WwE1 + 2 * i; dot(px, py, hot == tk || (i < 3 && hot == lk)); }
}
void steps(Canvas &c, const float *v, int w, float x, float y, float wide, float h, uint32_t col) {   // a step's length its time, its height its level, its place its pitch
  WsSeqStep s[WsStepsMost]; int how = 0; const int n = wavestationSequence(v, w, s, how); if (n < 2) return; float all = 0, low = 99, high = -99; for (int i = 0; i < n; ++i) { all += float(s[i].time); low = std::min(low, float(s[i].semis)); high = std::max(high, float(s[i].semis)); } const float each = std::min(.017f, .56f / std::max(1.f, high - low)); float at = x;
  for (int i = 0; i < n; ++i) { const float one = wide * float(s[i].time) / all, mid = y + h * .5f - (float(s[i].semis) - (low + high) / 2) * h * each, tall = h * .42f * float(s[i].level) / 99; smoothBox(c, at + 1, mid - tall / 2, std::max(2.f, one - 2), std::max(2.f, tall), 2, Deep); if (one > 10 && s[i].level) shape(c, s[i].wave, at + 3, mid - tall / 2, one - 6, tall, col, 1.6f); at += one; }
}
void diamond(Canvas &c, const VaultState &g, float mx, float my, float r, bool words) {   // the vector: A left, C right, B above, D below
  const float *v = g.patch.v.data(); const int n = wavestationCount(v); smoothLine(c, mx - r, my, mx, my - r, 2, Deep); smoothLine(c, mx, my - r, mx + r, my, 2, Deep); smoothLine(c, mx + r, my, mx, my + r, 2, Deep); smoothLine(c, mx, my + r, mx - r, my, 2, Deep); smoothLine(c, mx - r, my, mx + r, my, 1.2f, Deep); smoothLine(c, mx, my - r, mx, my + r, 1.2f, Deep);
  auto at = [&](int i, float &x, float &y) { const float a = v[WcX + i] * 2 - 1, b = v[WcY + i] * 2 - 1, k = std::max(1.f, std::fabs(a) + std::fabs(b)); x = mx + a / k * r; y = my + b / k * r; };
  if (n > 1) { float px, py; at(0, px, py); for (int i = 1; i < WsPoints; ++i) { float x, y; at(i, x, y); smoothLine(c, px, py, x, y, 2.6f, dimmed(Glow, .7f)); px = x; py = y; } for (int i = 0; i < WsPoints; ++i) { float x, y; at(i, x, y); const bool on = g.at == WcX + i || g.at == WcY + i; smoothDisc(c, x, y, on ? 9 : words ? 6.f : 3.f, on ? VaultAccent : Print); } }
  if (words) { const float a = v[WcStickX] * 2 - 1, b = v[WcStickY] * 2 - 1, k = std::max(1.f, std::fabs(a) + std::fabs(b)); smoothRing(c, mx + a / k * r, my + b / k * r, 9, 3, VaultAccent); const float px[4] = {mx - r - 16, mx, mx + r + 16, mx}, py[4] = {my + 9, my - r - 6, my + 9, my + r + 24}; for (int i = 0; i < 4; ++i) centre(c, px[i], py[i], 30, std::string(1, char('A' + i)), 26, wavestationSounds(v, i) ? Print : 0x4a4f56); }
}
void panel(Canvas &c, const Editor &, VaultState &g) {
  smoothBox(c, 0, 46, Wide, High - 46, 0, 0x000000); smoothBox(c, 4, 48, 1016, 716, 8, Face); smoothFrame(c, 4, 48, 1016, 716, 8, 2, Edge); const auto &m = vaultWavestation(); const auto &t = g.patch; const float *v = t.v.data(); g.at = std::clamp(g.at, 0, m.params - 1); const int k = g.at; const bool face = k < WcWaves; if (face) shown = k / WsWaveControls; const int w = shown; const auto &q = m.param[k];
  auto stuck = [&](int id) { for (auto &s : t.stick) if (s.param == id) return true; return false; };
  // the display: what is in hand; beneath it the wave or the sequence
  glass(c, 14, 58, 560, 108); const std::string name = k > WcFx1 && k != WcFx2 ? std::string(k > WcFx2 ? "EFFECT 2 " : "EFFECT 1 ") + (dial(v, k).param < 0 ? "-" : dial(v, k).name) : std::string(q.name); text(c, 28, 90, 532, name, 25, Glow); ending(c, 560, 152, 520, vaultValueText(t, k), 62, Glow);
  // the five faces: A, B, C, D, and what is common
  for (int i = 0; i <= WsWaves; ++i) { const float x = 584 + float(i) * 57, wide = i == WsWaves ? 82.f : 52.f; const bool on = i == WsWaves ? !face : face && i == w, live = i == WsWaves || wavestationSounds(v, i); smoothBox(c, x, 58, wide, 72, 6, on ? VaultAccent : Key); smoothFrame(c, x, 58, wide, 72, 6, 1.6f, on ? VaultAccent : 0x43484f); centre(c, x + wide / 2, i == WsWaves ? 104 : 108, wide - 8, i == WsWaves ? "PATCH" : std::string(1, char('A' + i)), i == WsWaves ? 25 : 42, on ? 0x0b0d10 : live ? Print : 0x5a6068); }
  for (int i = 0; i < 16; ++i) smoothBox(c, 584 + float(i) * 19.6f, 140, 16, 12, 2, blend(Deep, Glow, std::sqrt(std::clamp(g.view.voice[size_t(i)], 0.f, 1.f))));
  smoothText(c, 906, 86, "KORG", 24, Print); text(c, 906, 108, 108, "WAVESTATION", 19, Print);
  if (!wavestationThere()) { glass(c, 14, 174, 996, 128); centre(c, 512, 232, 960, "WAVESTATION NEEDS ITS ROMS", 44, 0xf0b454); centre(c, 512, 276, 960, "SIX FILES IN AMALTHEA / WAVESTATION", 27, Print); }
  else if (face) {
    glass(c, 14, 174, 382, 128); WsSeqStep s[WsStepsMost]; int how = 0; if (wavestationSequence(v, w, s, how) > 1) steps(c, v, w, 24, 182, 362, 112, Glow); else shape(c, vaultPlace(m.param[WwWave], v[wsWave(w, WwWave)]), 26, 182, 358, 112, Glow, 2.6f);
    glass(c, 404, 174, 300, 128); envelope(c, v, w, false, 420, 208, 268, 80, k % WsWaveControls >= WwE0 && k % WsWaveControls < WwEVelocity ? k % WsWaveControls : -1); smoothText(c, 416, 197, "ENV 1", 19, dimmed(Glow, .8f)); glass(c, 712, 174, 298, 128); envelope(c, v, w, true, 728, 208, 266, 80, k % WsWaveControls >= WwA1 && k % WsWaveControls < WwAVelocity ? k % WsWaveControls : -1); smoothText(c, 724, 197, "AMP", 19, dimmed(Glow, .8f));
  } else {
    glass(c, 14, 174, 200, 128); diamond(c, g, 114, 238, 35, true);
    for (int i = 0; i < WsWaves; ++i) { const float x = 222 + float(i) * 197.5f; const bool live = wavestationSounds(v, i); glass(c, x, 174, 191, 128); smoothText(c, x + 10, 201, std::string(1, char('A' + i)), 26, live ? Glow : 0x35525a); if (!live) continue; WsSeqStep s[WsStepsMost]; int how = 0; const int n = wavestationSequence(v, i, s, how); text(c, x + 36, 199, 146, n > 1 ? "SEQUENCE" : wavestationSound(s[0].wave).name, 20, dimmed(Glow, .85f)); if (n > 1) steps(c, v, i, x + 10, 210, 171, 84, Glow); else shape(c, s[0].wave, x + 12, 212, 167, 80, Glow, 2.2f); }
  }
  auto runs = [&](const auto &r, int base) { for (auto &a : r) { head(c, a.x0, a.x1, RowY[a.row] - 43, a.head); for (int i = 0; i < a.count; ++i) { const int id = base + a.first + i; button(c, g, id, id == k, g.lit[size_t(id)], stuck(id), m.idle(v, id) && !(id < WcWaves && id % WsWaveControls == WwLevel)); } } };
  if (face) runs(WaveRuns, w * WsWaveControls); else runs(CommonRuns, 0);
}
void portrait(Canvas &c, float x, float y, float w, float h) {   // the whole of it, small, with a sound on it
  static KeptCanvas card; Canvas &small = card.c; static bool there = false; if (small.w != int(w) || small.h != int(h) || there != wavestationThere()) {
    there = wavestationThere(); VaultState g; g.patch.machine = VmWavestation; vaultRecall(g.patch, VmWavestation, 0); g.at = WwCut; const int was = shown; Canvas big(Wide, High); Editor e; panel(big, e, g); shown = was; small = Canvas(int(w), int(h)); const float top = 48, tall = 720, scale = std::min(w / 1024.f, h / tall), ox = (w - 1024 * scale) / 2, oy = (h - tall * scale) / 2, step = 1 / scale;
    for (int j = 0; j < int(h); ++j) for (int i = 0; i < int(w); ++i) { const float u = (float(i) - ox) * step, t = (float(j) - oy) * step; uint32_t &o = small.pixels[size_t(j) * size_t(small.w) + size_t(i)]; o = 0xff07090c; if (u < 0 || t < 0 || u >= 1024 || t >= tall) continue; float s[3]{}, n = 0; for (float b = 0; b < step; b += 1) for (float a = 0; a < step; a += 1) { const int px = std::min(1023, int(u + a)), py = std::min(767, int(top + t + b)); const uint32_t q = big.pixels[size_t(py) * Wide + size_t(px)]; for (int k = 0; k < 3; ++k) s[k] += float(q >> (8 * k) & 255); n += 1; } o = 0xff000000u | uint32_t(s[2] / n) << 16 | uint32_t(s[1] / n) << 8 | uint32_t(s[0] / n); }
  }
  for (int j = 0; j < small.h; ++j) std::memcpy(&c.pixels[size_t(int(y) + j) * Wide + size_t(x)], &small.pixels[size_t(j) * size_t(small.w)], size_t(small.w) * 4);
}
void thumb(Canvas &c, const VaultPatch &p, float x, float y, float w, float h) {   // its waves, or their sequences, side by side
  const float *v = p.v.data(); int live = 0, n = 0; for (int i = 0; i < WsWaves; ++i) live += wavestationSounds(v, i); if (!live) return; const float one = w / float(live);
  for (int i = 0; i < WsWaves; ++i) if (wavestationSounds(v, i)) { const float a = x + one * float(n++); WsSeqStep s[WsStepsMost]; int how = 0; if (wavestationSequence(v, i, s, how) > 1) steps(c, v, i, a + 1, y, one - 4, h, Glow); else shape(c, s[0].wave, a + 2, y + 2, one - 6, h - 4, Glow, 1.5f); }
}
} // namespace
void wavestationPlace(int k, float &x, float &y) { const Spot s = spotOf(std::clamp(k, 0, WavestationParams - 1)); x = s.x; y = std::min(s.y, 440.f); }
int wavestationRow(int k, int d) {   // the row above or below on the same face, at the nearest place; round at the ends
  const Spot at = spotOf(k); int r = 0; for (int i = 0; i < 5; ++i) if (at.y == RowY[i]) r = i; r = (r + d + 5) % 5; int best = k; float near = 1e9f; const int first = k >= WcWaves ? int(WcWaves) : k / WsWaveControls * WsWaveControls, last = k >= WcWaves ? int(WavestationParams) : first + WsWaveControls;
  for (int i = first; i < last; ++i) { const Spot s = spotOf(i); if (s.y == RowY[r] && std::fabs(s.x - at.x) < near) { near = std::fabs(s.x - at.x); best = i; } } return best;
}
int wavestationPress(int k) { static int from = WwCut; if (k >= WcWaves) return from; from = k % WsWaveControls; const int w = k / WsWaveControls; return w + 1 < WsWaves ? wsWave(w + 1, from) : int(WcX); }   // ENTER: the next face, the patch's last
const VaultLook vaultWavestationLook = {panel, portrait, thumb};
} // namespace amalthea
