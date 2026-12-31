// SPDX-License-Identifier: GPL-3.0-or-later
// Fizmo's panel, after the instrument's own: five big knobs and a red display, and above them the waves it is made of, drawn as they are in its
// memory, one behind another. A face for the whole; four for an oscillator: its wave, its filter, its three envelopes, its LFO with its keys.
// ENTER on an oscillator's control goes to the same control of the next one.
#include "vault_fizmo.hpp"
#include "kept_canvas.hpp"
#include "vault_ui.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <memory>
#include <vector>
namespace amalthea {
using namespace vault_look;
namespace {
constexpr uint32_t Face = 0x08090b, Edge = 0x32363a, Print = 0xf0f1f2, Key = 0x1b1e21, Glass = 0x0e1218, Dim = 0x8a9098, Off = 0x3c434c, Red = 0xff4a3c, RedGlass = 0x1c0706;
constexpr uint32_t Hue[FzOscs] = {0xff6a4a, 0xf0b040, 0x9fd85a, 0x48d0b0, 0x58b4f0, 0x9a90f4, 0xe078d0, 0xd8d8d0};   // an oscillator's colour wherever it is
enum Faces { FcPlay, FcWave, FcFilter, FcEnvelopes, FcLfo, FcCount };
enum Shape : uint8_t { Dial, Plate, Spot };             // a knob, a key with a word on it, a point of a curve
struct Item { int section, control; float x, y, w, h; Shape shape; };   // (the middle of it)
struct Box { float x, y, w, h; };
struct Where { int osc, section, control; };
Where whereOf(int k) { if (k < FzPlayControls) return {-1, ZsPlay, k}; const int o = (k - FzPlayControls) / FzOscControls, i = (k - FzPlayControls) % FzOscControls; int s = ZsKeys; while (i < fzFirst(s)) --s; return {o, s, i - fzFirst(s)}; }
int idOf(int osc, int section, int control) { return section == ZsPlay ? control : fzAt(std::max(osc, 0), section, control); }
int faceOf(int s) { switch (s) { case ZsPlay: return FcPlay; case ZsWave: case ZsMotion: return FcWave; case ZsFilter: return FcFilter; case ZsLfo: case ZsKeys: return FcLfo; default: return FcEnvelopes; } }
int value(const float *v, int osc, int section, int control) { const int k = idOf(osc, section, control); return fzWhole(k, v[k]); }
// ---- where things are
constexpr Box Waves{14, 174, 996, 176}, One{14, 174, 560, 262}, Curve{14, 174, 716, 262}, LfoBox{14, 196, 320, 178}, KeyBox{14, 418, 996, 122};
Box envelope(int i) { return {14, 196 + 192.f * float(i), 640, 164}; }
std::vector<Item> layout(int face) {
  std::vector<Item> q; auto row = [&](int section, std::initializer_list<int> c, float x, float y, float step, Shape s = Dial) { for (int k : c) { if (k >= 0) q.push_back({section, k, x + step / 2, y, step - 8, s == Dial ? 104.f : 62.f, s}); x += step; } };
  auto plate = [&](int section, int c, float x, float y, float w) { q.push_back({section, c, x + w / 2, y, w - 8, 62, Plate}); };
  switch (face) {
    case FcPlay:
      for (int i = 0; i < 5; ++i) q.push_back({ZsPlay, ZpF + i, 113.6f + 199.2f * float(i), 456, 190, 196, Dial});
      plate(ZsPlay, ZpEffect, 14, 610, 350); plate(ZsPlay, ZpSetting, 364, 610, 134); row(ZsPlay, {ZpMix}, 498, 616, 116); plate(ZsPlay, ZpReverb, 614, 610, 280); row(ZsPlay, {ZpReverbMix}, 894, 616, 116);
      row(ZsPlay, {ZpVolume}, 14, 716, 190); plate(ZsPlay, ZpLevel, 204, 716, 200); plate(ZsPlay, ZpClock, 404, 716, 200); plate(ZsPlay, ZpTempo, 604, 716, 200); break;
    case FcWave:
      plate(ZsWave, ZwOn, 586, 206, 116); plate(ZsWave, ZwWave, 702, 206, 308); plate(ZsWave, ZwPlay, 586, 278, 172); plate(ZsWave, ZwShift, 758, 278, 126); plate(ZsWave, ZwShiftMode, 884, 278, 126);
      row(ZsWave, {ZwStart}, 586, 384, 140); plate(ZsWave, ZwSource, 726, 380, 158); row(ZsWave, {ZwAmount}, 884, 384, 126);
      row(ZsWave, {ZwSemi, ZwFine, ZwTrack}, 14, 532, 104); row(ZsMotion, {ZmEnv, ZmLfo}, 326, 532, 104); plate(ZsMotion, ZmSource, 534, 528, 150); row(ZsMotion, {ZmAmount, ZmRange}, 684, 532, 104); plate(ZsMotion, ZmGlide, 892, 497, 118); plate(ZsMotion, ZmGlideTime, 892, 567, 118);
      row(ZsWave, {ZwVolume}, 14, 700, 130); plate(ZsMotion, ZmVolSource, 144, 696, 170); row(ZsMotion, {ZmVolAmount}, 314, 700, 124); row(ZsWave, {ZwPan}, 438, 700, 124); plate(ZsMotion, ZmPanSource, 562, 696, 170); row(ZsMotion, {ZmPanAmount}, 732, 700, 124); plate(ZsWave, ZwBus, 856, 696, 154); break;
    case FcFilter:
      plate(ZsFilter, ZfMode, 742, 226, 268); plate(ZsFilter, ZfLink, 742, 310, 268);
      for (int i = 0; i < 2; ++i) { const int b = i ? ZfCut2 - ZfCut : 0; const float y = i ? 690.f : 532.f; row(ZsFilter, {ZfCut + b, ZfReso + b, ZfEnv + b}, 14, y, 136); plate(ZsFilter, ZfSource + b, 422, y - 4, 180); row(ZsFilter, {ZfAmount + b, ZfTrack + b, ZfBreak + b}, 602, y, 136); } break;
    case FcEnvelopes:
      for (int e = 0; e < 3; ++e) { const Box b = envelope(e); const int s = ZsPitchEnv + e; const float step = (b.w - 20) / 9; for (int c = ZeT1; c <= ZeRelease; ++c) { const bool high = c == ZeSustain || (c < ZeT4 && c % 2); q.push_back({s, c, b.x + 10 + step * (float(c) + .5f), high ? b.y + 24 : b.y + b.h - 20, step - 4, 30, Spot}); }
        static const int side[] = {ZeVelLevels, ZeVelAttack, ZeVelRelease, ZeKeys, ZeMode, ZeCurve}; for (int i = 0; i < 6; ++i) q.push_back({s, side[i], 664 + 116.f * (float(i % 3) + .5f), b.y + 42 + 82.f * float(i / 3), 108, 66, Plate}); } break;
    default:
      plate(ZsLfo, ZlShape, 344, 242, 150); row(ZsLfo, {ZlRate}, 494, 246, 100); plate(ZsLfo, ZlSync, 594, 242, 100); row(ZsLfo, {ZlDepth, ZlDelay, ZlPhase}, 694, 246, 106);
      plate(ZsLfo, ZlRestart, 344, 342, 78); plate(ZsLfo, ZlDepthSource, 422, 342, 116); plate(ZsLfo, ZlDepthAmount, 538, 342, 84); plate(ZsLfo, ZlRateSource, 622, 342, 116); plate(ZsLfo, ZlRateAmount, 738, 342, 84); plate(ZsLfo, ZlNoiseRate, 822, 342, 94); plate(ZsLfo, ZlNoiseSync, 916, 342, 94);
      q.push_back({ZsKeys, ZkLow, 200, 566, 340, 36, Spot}); q.push_back({ZsKeys, ZkHigh, 824, 566, 340, 36, Spot});
      row(ZsKeys, {ZkVelLow, ZkVelHigh, ZkDelayLow, ZkDelayHigh, ZkMono, ZkGroup, ZkBend}, 14, 632, 142.2f, Plate); row(ZsKeys, {ZkTrigger, ZkTriggerLow, ZkTriggerHigh, ZkSustain, ZkRolloff, ZkRolloffKey, ZkRolloffSlope}, 14, 712, 142.2f, Plate); break;
  }
  return q;
}
const std::vector<Item> &items(int face) { static const std::array<std::vector<Item>, FcCount> all = [] { std::array<std::vector<Item>, FcCount> a; for (int f = 0; f < FcCount; ++f) a[size_t(f)] = layout(f); return a; }(); return all[size_t(face)]; }
const Item &itemOf(int k) { const auto q = whereOf(k); for (auto &i : items(faceOf(q.section))) if (i.section == q.section && i.control == q.control) return i; static const Item none{0, 0, 512, 400, 60, 60, Plate}; return none; }
int shown = 0;                                          // the oscillator last on the panel
// ---- its pictures
void glass(Canvas &c, const Box &b) { smoothBox(c, b.x, b.y, b.w, b.h, 6, Glass); smoothFrame(c, b.x, b.y, b.w, b.h, 6, 2, Edge); }
void head(Canvas &c, float x0, float x1, float y, const char *s) { smoothLine(c, x0, y, x1, y, 1.6f, Edge); const float w = smoothWidth(s, 20); smoothBox(c, x0 + 10, y - 9, w + 14, 18, 0, Face); smoothText(c, x0 + 17, y + 7, s, 20, Print); }
constexpr int Frames = 16;
using Frame = std::array<float, FzShape>; using Pictures = std::array<Frame, Frames>;
const Pictures *pictures(int wave) {                    // a wave from its first frame to its last, read once
  static std::array<std::unique_ptr<Pictures>, FzWaves> have; if (wave < 0 || wave >= FzWaves || !fizmoThere()) return nullptr; auto &p = have[size_t(wave)]; if (p) return p.get();
  auto q = std::make_unique<Pictures>(); for (int f = 0; f < Frames; ++f) if (!fizmoShape(wave, float(f) / float(Frames - 1), (*q)[size_t(f)])) return nullptr; p = std::move(q); return p.get();
}
// a wave's frames one behind another, the first in front; the one it stands on is lit
void stack(Canvas &c, int wave, const Box &b, uint32_t col, float at, int count, float thick) {
  const auto *p = pictures(wave); if (!p) return; const float dx = b.w * .2f / float(count - 1), dy = b.h * .55f / float(count - 1), w = b.w * .8f, h = b.h * .2f, base = b.y + b.h - h - 2; const int lit = at < 0 ? -1 : std::clamp(int(std::lround(at * float(count - 1))), 0, count - 1); constexpr int step = 2;
  for (int f = count - 1; f >= 0; --f) { const auto &q = (*p)[size_t(f * (Frames - 1) / (count - 1))]; const float x0 = b.x + dx * float(f), y0 = base - dy * float(f), deep = 1 - .72f * float(f) / float(count); const bool on = f == lit; const uint32_t ink = on ? Print : blend(Glass, col, deep); float px = 0, py = 0;
    for (int i = 0; i < FzShape; i += step) { const float x = x0 + w * float(i) / float(FzShape - step), y = y0 - h * std::clamp(q[size_t(i)], -1.f, 1.f); if (i) smoothLine(c, px, py, x, y, on ? thick * 1.7f : thick, ink); px = x; py = y; } }
}
void filter(Canvas &c, const float *v, int o, const Box &b, uint32_t col) {   // what is left of each frequency: two filters one after another
  const int mode = value(v, o, ZsFilter, ZfMode), cut = value(v, o, ZsFilter, ZfCut), cut2 = value(v, o, ZsFilter, ZfLink) && (mode == 2 || mode == 3) ? cut : value(v, o, ZsFilter, ZfCut2), reso = value(v, o, ZsFilter, ZfReso); auto hz = [](int x) { return 20 * std::exp2(float(x) / 127 * 9.8f); };
  const float f1 = hz(cut), f2 = hz(cut2), q = .7f + float(reso) * .16f; auto low = [](float f, float at, int poles) { return float(-10 * poles) * std::log10(1 + f * f / (at * at)); }; auto high = [](float f, float at, int poles) { return float(-10 * poles) * std::log10(1 + at * at / (f * f)); };
  auto loud = [&](float f) { switch (mode) { case 0: return low(f, f1, 2) + high(f, f2, 2); case 1: return low(f, f1, 3) + high(f, f2, 1); case 2: return low(f, f1, 2) + low(f, f2, 2); case 3: return low(f, f1, 3) + low(f, f2, 1); case 4: case 5: { const float z = f / f1, d = std::sqrt((1 - z * z) * (1 - z * z) + z * z / (q * q)); return 20 * std::log10((mode == 5 ? z / q : 1) / d + 1e-6f); } default: return 0.f; } };
  const int n = int(b.w / 6); float px = 0, py = 0; for (int i = 0; i <= n; ++i) { const float t = float(i) / float(n), y = std::clamp(b.y + b.h * .32f - loud(20 * std::exp2(10 * t)) / 66 * b.h, b.y + 4, b.y + b.h - 2), x = b.x + 4 + (b.w - 8) * t; if (i) { smoothBox(c, px, std::max(py, y), x - px + .5f, b.y + b.h - 2 - std::max(py, y), 0, blend(Glass, col, .22f)); smoothLine(c, px, py, x, y, 3.6f, col); } px = x; py = y; }
}
void course(Canvas &c, const float *v, int o, int section, const Box &b, uint32_t col, int hot) {   // the envelope: five times across, each as wide as it is long
  const auto x = [&](int k) { return value(v, o, section, k); }; const float base = b.y + b.h - 46, tall = b.h - 92; float all = 60; for (int k : {ZeT1, ZeT2, ZeT3, ZeT4, ZeRelease}) all += float(x(k)); const float one = (b.w - 28) / all; float px = b.x + 14, py = base; auto to = [&](float t, float l, int tk, int lk) { const float nx = px + (8 + t * 99) * one, ny = base - tall * l; const bool lit = hot >= 0 && (hot == tk || hot == lk); for (float z = px; z < nx; z += 3) smoothBox(c, z, py + (ny - py) * (z - px) / (nx - px), std::min(3.f, nx - z), base - py - (ny - py) * (z - px) / (nx - px), 0, blend(Glass, col, .2f)); smoothLine(c, px, py, nx, ny, 3.4f, lit ? VaultAccent : col); smoothDisc(c, nx, ny, lit ? 8 : 5, lit ? VaultAccent : Print); px = nx; py = ny; };
  for (int i = 0; i < 4; ++i) to(float(x(ZeT1 + 2 * i)) / 99, float(i < 3 ? x(ZeL1 + 2 * i) : x(ZeSustain)) / 127, ZeT1 + 2 * i, i < 3 ? ZeL1 + 2 * i : ZeSustain); smoothBox(c, px, py, one * 20, base - py, 0, blend(Glass, col, .2f)); smoothLine(c, px, py, px + one * 20, py, 3.4f, col); px += one * 20; to(float(x(ZeRelease)) / 99, 0, ZeRelease, -2);
}
void turns(Canvas &c, int shape, float speed, float deep, const Box &b, uint32_t col) {
  const float n = 1.5f + 7 * speed; float px = 0, py = 0; const int steps = int(b.w / 2.5f); for (int i = 0; i <= steps; ++i) { const float t = float(i) / float(steps) * n, f = t - std::floor(t), tri = f < .25f ? 4 * f : f < .75f ? 2 - 4 * f : 4 * f - 4, sin = std::sin(2 * Pi * f); float a; switch (shape) { case 0: a = tri; break; case 1: a = (tri + sin) / 2; break; case 2: a = sin; break; case 3: a = (tri + 1) / 2; break; case 4: a = (sin + 1) / 2; break; case 5: a = 1 - 2 * f; break; case 6: a = f < .5f ? 1.f : -1.f; break; case 7: a = 1 - f; break; default: a = f; } const float x = b.x + b.w * float(i) / float(steps), y = b.y + b.h / 2 - a * deep * b.h * .44f; if (i) smoothLine(c, px, py, x, y, 3, col); px = x; py = y; }
}
// ---- its controls
void dial(Canvas &c, const VaultState &g, int k, const Item &i, bool hot, float glow, bool dead, uint32_t col) {
  const auto &q = vaultFizmo().param[k]; const bool big = i.h > 150; const float r = big ? 68 : std::min(30.f, i.w * .28f), cy = i.y - (big ? 12 : 8), v = std::clamp(g.patch.v[size_t(k)], 0.f, 1.f); auto at = [&](float t) { return (-225 + 270 * t) * Pi / 180; }; const uint32_t lit = hot ? VaultAccent : dead ? Off : blend(col, VaultAccent, glow);
  smoothDisc(c, i.x, cy, r - 5, hot ? 0x3a3424 : Key); const float from = q.unit == VuBipolar ? .5f : 0; const int n = big ? 64 : 34; float px = 0, py = 0; for (int s = 0; s <= n; ++s) { const float t = float(s) / float(n), a = at(t), x = i.x + std::cos(a) * r, y = cy + std::sin(a) * r; const float m = t - .5f / float(n); if (s) smoothLine(c, px, py, x, y, big ? 9 : 5.5f, (m > std::min(from, v) && m < std::max(from, v)) ? lit : 0x262b31); px = x; py = y; }
  const float a = at(v); smoothLine(c, i.x + std::cos(a) * r * (big ? .62f : .3f), cy + std::sin(a) * r * (big ? .62f : .3f), i.x + std::cos(a) * r * .8f, cy + std::sin(a) * r * .8f, big ? 7 : 4, hot ? VaultAccent : dead ? Dim : Print);
  if (big) { centre(c, i.x, cy + 22, r, q.label, 64, hot ? VaultAccent : dead ? Dim : Print); centre(c, i.x, cy + r + 24, i.w, vaultValueText(g.patch, k), 28, lit); return; }   // (its letter is on the knob)
  centre(c, i.x, cy + r + 13, i.w, q.label, 21, hot ? VaultAccent : dead ? Dim : Print); centre(c, i.x, cy - r - 5, i.w, vaultValueText(g.patch, k).empty() ? std::to_string(int(std::lround(v * 100))) : vaultValueText(g.patch, k), 20, hot ? VaultAccent : dead ? Dim : lit);
}
void plate(Canvas &c, const VaultState &g, int k, const Item &i, bool hot, float glow, bool dead, uint32_t col) {
  const auto &q = vaultFizmo().param[k]; const float x = i.x - i.w / 2, y = i.y - i.h / 2; smoothBox(c, x, y, i.w, i.h, 6, hot ? VaultAccent : blend(Key, VaultAccent, glow * .6f)); smoothFrame(c, x, y, i.w, i.h, 6, 1.6f, hot ? VaultAccent : 0x43474b); centre(c, i.x, y + 23, i.w - 8, q.label, 20, hot ? 0x0b0d10 : dead ? Dim : Print); centre(c, i.x, y + i.h - 10, i.w - 8, vaultValueText(g.patch, k), 26, hot ? 0x0b0d10 : dead ? Dim : col);
}
void spot(Canvas &c, const VaultState &g, int k, const Item &i, bool hot, bool dead, uint32_t col) { const auto &q = vaultFizmo().param[k]; const std::string s = vaultValueText(g.patch, k); if (i.w > 200) { centre(c, i.x, i.y + 10, i.w, std::string(q.label) + "  " + s, 28, hot ? VaultAccent : Print); return; } centre(c, i.x, i.y + 8, i.w, s, 22, hot ? VaultAccent : dead ? Dim : col); }
void panel(Canvas &c, const Editor &, VaultState &g) {
  smoothBox(c, 0, 46, Wide, High - 46, 0, 0x000000); smoothBox(c, 4, 48, 1016, 716, 8, Face); smoothFrame(c, 4, 48, 1016, 716, 8, 2, Edge); const auto &m = vaultFizmo(); const auto &t = g.patch; const float *v = t.v.data(); g.at = std::clamp(g.at, 0, m.params - 1);
  const int k = g.at; const auto w = whereOf(k); const int face = faceOf(w.section); if (w.osc >= 0) shown = w.osc; const int o = shown; const bool live = fzOn(v, o); const uint32_t col = face == FcPlay ? Red : Hue[o], ink = live ? col : Dim;
  // the red display, then the whole and its eight oscillators, then an oscillator's four faces
  smoothBox(c, 14, 56, 452, 108, 6, RedGlass); smoothFrame(c, 14, 56, 452, 108, 6, 2, Edge); text(c, 28, 88, 424, m.param[k].name, 26, dimmed(Red, .85f)); ending(c, 452, 150, 400, vaultValueText(t, k).empty() ? std::to_string(int(std::lround(v[k] * 100))) : vaultValueText(t, k), 58, Red); for (int i = 0; i < 16; ++i) if (const float a = std::sqrt(std::clamp(g.view.voice[size_t(i)], 0.f, 1.f)); a > .02f) smoothBox(c, 28 + float(i) * 6, 122, 4, 30, 1, blend(RedGlass, Red, a));
  { const bool on = face == FcPlay; smoothBox(c, 476, 56, 78, 62, 6, on ? VaultAccent : Key); smoothFrame(c, 476, 56, 78, 62, 6, 1.6f, on ? VaultAccent : 0x43474b); centre(c, 515, 97, 70, "PLAY", 28, on ? 0x0b0d10 : Print); }
  for (int i = 0; i < FzOscs; ++i) { const float x = 562 + float(i) * 56.2f; const bool on = face != FcPlay && i == o, plays = fzOn(v, i); smoothBox(c, x, 56, 52, 62, 6, on ? 0x2a2a20 : Key); smoothFrame(c, x, 56, 52, 62, 6, on ? 3 : 1.6f, on ? VaultAccent : plays ? dimmed(Hue[i], .7f) : 0x2a2e33); centre(c, x + 26, 98, 44, std::to_string(i + 1), 34, plays ? Hue[i] : Off); }
  static const char *const tab[] = {"WAVE", "FILTER", "ENVELOPES", "LFO + KEYS"}; for (int i = 0; i < 4; ++i) { const float x = 476 + float(i) * 134; const bool on = face == i + 1; smoothBox(c, x, 126, 130, 38, 5, on ? VaultAccent : Key); smoothFrame(c, x, 126, 130, 38, 5, 1.6f, on ? VaultAccent : 0x43474b); centre(c, x + 65, 153, 120, tab[i], 24, on ? 0x0b0d10 : face == FcPlay ? Dim : Print); }
  switch (face) {
    case FcPlay: {
      glass(c, Waves); if (!fizmoThere()) { centre(c, 512, 252, 960, "FIZMO NEEDS ITS SYSTEM AND ITS WAVES", 44, 0xf0b454); centre(c, 512, 300, 960, "TWO FILES IN AMALTHEA / FIZMO", 27, Print); break; }
      int n = 0, at = 0; for (int i = 0; i < FzOscs; ++i) n += fzOn(v, i); const float step = (Waves.w - 16) / float(std::max(n, 2)), pad = n < 2 ? step / 2 : 0; for (int i = 0; i < FzOscs; ++i) if (fzOn(v, i)) { const Box b{Waves.x + 8 + pad + step * float(at++) + 6, Waves.y + 8, step - 12, Waves.h - 38}; const int wave = value(v, i, ZsWave, ZwWave); stack(c, wave, b, Hue[i], float(value(v, i, ZsWave, ZwStart)) / 127, n > 4 ? 6 : 8, 1.8f); centre(c, b.x + b.w / 2, Waves.y + Waves.h - 9, b.w, fzWaveName(wave), 21, Hue[i]); } break; }
    case FcWave: glass(c, One); stack(c, value(v, o, ZsWave, ZwWave), {One.x + 14, One.y + 10, One.w - 28, One.h - 20}, ink, float(value(v, o, ZsWave, ZwStart)) / 127, Frames, 2.2f); head(c, 14, 1010, 454, "PITCH"); head(c, 14, 1010, 622, "LEVEL + PAN"); break;
    case FcFilter: glass(c, Curve); filter(c, v, o, Curve, value(v, o, ZsFilter, ZfMode) == 6 ? Dim : ink); head(c, 14, 1010, 454, "FILTER 1"); head(c, 14, 1010, 612, "FILTER 2"); break;
    case FcEnvelopes: for (int e = 0; e < 3; ++e) { const Box b = envelope(e); static const char *const name[] = {"ENVELOPE 1   PITCH", "ENVELOPE 2   FILTER", "ENVELOPE 3   LEVEL"}; head(c, 14, 1010, b.y - 14, name[e]); glass(c, b); const int s = ZsPitchEnv + e; course(c, v, o, s, b, m.idle(v, fzAt(o, s, ZeT1)) ? Dim : ink, w.section == s ? w.control : -1); } break;
    default: {
      head(c, 14, 1010, 182, "LFO"); glass(c, LfoBox); const int rate = fzAt(o, ZsLfo, ZlRate); turns(c, value(v, o, ZsLfo, ZlShape), v[rate], .35f + .65f * v[fzAt(o, ZsLfo, ZlDepth)], {LfoBox.x + 10, LfoBox.y + 10, LfoBox.w - 20, LfoBox.h - 20}, m.idle(v, fzAt(o, ZsLfo, ZlShape)) ? Dim : ink);
      head(c, 14, 1010, 400, "KEYS"); glass(c, KeyBox); const int lo = value(v, o, ZsKeys, ZkLow), hi = value(v, o, ZsKeys, ZkHigh); const float one = 972.f / 75; for (int pass = 0; pass < 2; ++pass) { int white = 0; for (int n = 0; n < 128; ++n) { const int p = n % 12; const bool black = p == 1 || p == 3 || p == 6 || p == 8 || p == 10, in = n >= lo && n <= hi; const float x = 26 + float(white) * one; if (black && pass) smoothBox(c, x - one * .32f, KeyBox.y + 10, one * .64f, 58, 0, in ? dimmed(ink, .45f) : 0x15181c); if (!black && !pass) smoothBox(c, x, KeyBox.y + 10, one - 1, 102, 0, in ? ink : 0x2a2e34); white += !black; } } break; }
  }
  auto stuck = [&](int id) { for (auto &q : t.stick) if (q.param == id) return true; return false; };
  for (auto &i : items(face)) { const int id = idOf(o, i.section, i.control); const bool hot = id == k, dead = m.idle(v, id); const float glow = g.lit[size_t(id)]; if (i.shape == Dial) dial(c, g, id, i, hot, glow, dead, col); else if (i.shape == Plate) plate(c, g, id, i, hot, glow, dead, col); else spot(c, g, id, i, hot, dead, col); if (stuck(id)) { if (i.shape == Spot) smoothBox(c, i.x - 12, i.y + 12, 24, 4, 2, Bone); else smoothFrame(c, i.x - i.w / 2 - 2, i.y - i.h / 2 - 2, i.w + 4, i.h + 4, 7, 3, Bone); } }
}
void portrait(Canvas &c, float x, float y, float w, float h) {   // the whole of it, small, with a sound on it
  static KeptCanvas card; Canvas &small = card.c; static bool there = false; if (small.w != int(w) || small.h != int(h) || there != fizmoThere()) {
    there = fizmoThere(); VaultState g; g.patch.machine = VmFizmo; vaultRecall(g.patch, VmFizmo, 0); g.at = ZpF; const int was = shown; Canvas big(Wide, High); Editor e; panel(big, e, g); shown = was; small = Canvas(int(w), int(h)); const float top = 48, tall = 720, scale = std::min(w / 1024.f, h / tall), ox = (w - 1024 * scale) / 2, oy = (h - tall * scale) / 2, step = 1 / scale;
    for (int j = 0; j < int(h); ++j) for (int i = 0; i < int(w); ++i) { const float u = (float(i) - ox) * step, t = (float(j) - oy) * step; uint32_t &o = small.pixels[size_t(j) * size_t(small.w) + size_t(i)]; o = 0xff07090c; if (u < 0 || t < 0 || u >= 1024 || t >= tall) continue; float s[3]{}, n = 0; for (float b = 0; b < step; b += 1) for (float a = 0; a < step; a += 1) { const int px = std::min(1023, int(u + a)), py = std::min(767, int(top + t + b)); const uint32_t q = big.pixels[size_t(py) * Wide + size_t(px)]; for (int k = 0; k < 3; ++k) s[k] += float(q >> (8 * k) & 255); n += 1; } o = 0xff000000u | uint32_t(s[2] / n) << 16 | uint32_t(s[1] / n) << 8 | uint32_t(s[0] / n); }
  }
  for (int j = 0; j < small.h; ++j) std::memcpy(&c.pixels[size_t(int(y) + j) * Wide + size_t(x)], &small.pixels[size_t(j) * size_t(small.w)], size_t(small.w) * 4);
}
void thumb(Canvas &c, const VaultPatch &p, float x, float y, float w, float h) {   // its waves, each in its colour
  const float *v = p.v.data(); int n = 0, at = 0; for (int o = 0; o < FzOscs; ++o) n += fzOn(v, o); if (!n) return; n = std::min(n, 4); const float step = w / float(n);
  for (int o = 0; o < FzOscs && at < n; ++o) if (fzOn(v, o)) { const Box b{x + step * float(at++) + 2, y + 2, step - 4, h - 4}; if (fizmoThere()) stack(c, value(v, o, ZsWave, ZwWave), b, Hue[o], float(value(v, o, ZsWave, ZwStart)) / 127, 4, 1.6f); else course(c, v, o, ZsAmpEnv, {b.x - 10, b.y - 40, b.w + 20, b.h + 84}, Hue[o], -1); }
}
} // namespace
void fzPlace(int k, float &x, float &y) { const Item &i = itemOf(std::clamp(k, 0, FizmoParams - 1)); x = i.x; y = std::min(i.y, 440.f); }
int fzRow(int k, int d) {   // the nearest control above or below on the same face; round at the ends
  const Item &at = itemOf(k); const auto w = whereOf(k); const Item *best = nullptr, *far = nullptr; float near = 1e9f, end = 1e9f;
  for (auto &i : items(faceOf(w.section))) { const float dy = (i.y - at.y) * float(d); if (dy > 24) { const float q = dy + 2.2f * std::max(0.f, std::fabs(i.x - at.x) - (i.w + at.w) * .3f) + .1f * std::fabs(i.x - at.x); if (q < near) { near = q; best = &i; } } const float e = i.y * float(d) + .3f * std::fabs(i.x - at.x); if (e < end) { end = e; far = &i; } }
  const Item &to = best ? *best : *far; return idOf(w.osc, to.section, to.control);
}
int fzPress(int k) { const auto w = whereOf(k); return w.osc < 0 ? fzAt(0, ZsWave, ZwWave) : fzAt((w.osc + 1) % FzOscs, w.section, w.control); }   // ENTER: the same control of the next oscillator; from the whole, to the first one's wave
const VaultLook vaultFizmoLook = {panel, portrait, thumb};
} // namespace amalthea
