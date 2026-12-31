// SPDX-License-Identifier: GPL-3.0-or-later
// The JD-990's panel: a black front with one big blue display, and everything on it at a glance. Three faces for the whole: its four tones with how
// they are joined, effects A, effects B, each a chain drawn in its order. Five for a tone: wave and pitch, filter, level, its two LFOs, what the hand moves.
// ENTER on a tone's control goes to the same control of the next tone.
#include "vault_jd990.hpp"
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
constexpr uint32_t Face = 0x07090c, Edge = 0x2f363f, Print = 0xf0f1f2, Key = 0x181c21, Glass = 0x0a1019, Dim = 0x8a9098, Off = 0x3c434c, Blue = 0x6ec4ff, BlueGlass = 0x05131f;
constexpr uint32_t Hue[JdTones] = {0x58b8f8, 0x62d9a0, 0xf2b84a, 0xf07a9a}, HueA[4] = {0xf07050, 0xc890f4, 0x9fd85a, 0xf0c050}, HueB[3] = {0x58d8d0, 0xf2b84a, 0x8aa8fa};   // a tone's colour, an effect's, wherever they are
enum Faces { FcPlay, FcA, FcB, FcWave, FcFilter, FcLevel, FcLfo, FcControl, FcCount };
enum Shape : uint8_t { Dial, Plate, Spot };             // a knob, a key with a word on it, a point of a curve
struct Item { int section, control; float x, y, w, h; Shape shape; };   // (the middle of it)
struct Box { float x, y, w, h; };
int idOf(int tone, int section, int control) { return jdAt(std::max(tone, 0), section, control); }
int faceOf(int s) { switch (s) { case JsPlay: return FcPlay; case JsEffectsA: return FcA; case JsEffectsB: return FcB; case JsWave: case JsPitch: return FcWave; case JsFilter: case JsFilterEnv: return FcFilter; case JsLevel: case JsLevelEnv: return FcLevel; case JsLfo1: case JsLfo2: return FcLfo; default: return FcControl; } }
int value(const float *v, int tone, int section, int control) { const int k = idOf(tone, section, control); return jdWhole(k, v[k]); }
// ---- where things are
constexpr Box Tones{14, 174, 996, 186}, ChainA{14, 174, 996, 92}, ChainB{14, 174, 996, 92}, Wave{14, 174, 500, 230}, Pitch{14, 502, 700, 150}, Curve{14, 174, 600, 314}, FilterEnv{14, 500, 996, 160}, LevelEnv{14, 194, 996, 246}, KeyBox{14, 578, 996, 68};
Box lfoBox(int i) { return {14, 196 + 290.f * float(i), 340, 246}; }
struct Course { int times, level[4], time[4], start, sustain; };   // an envelope's stages, by its section's controls
Course courseOf(int s) { return s == JsPitch ? Course{3, {JiL1, JiSustain, JiL3}, {JiT1, JiT2, JiT3}, JiL0, 1} : s == JsFilterEnv ? Course{4, {JeL1, JeL2, JeSustain, JeL4}, {JeT1, JeT2, JeT3, JeT4}, -1, 2} : Course{4, {JeL1, JeL2, JeSustain, -1}, {JeT1, JeT2, JeT3, JeT4}, -1, 2}; }
Box boxOf(int s) { return s == JsPitch ? Pitch : s == JsFilterEnv ? FilterEnv : LevelEnv; }
std::vector<Item> layout(int face) {
  std::vector<Item> q; auto row = [&](int section, std::initializer_list<int> c, float x, float y, float step, Shape s = Dial) { for (int k : c) { if (k >= 0) q.push_back({section, k, x + step / 2, y, step - 8, s == Dial ? 104.f : 62.f, s}); x += step; } };
  auto plate = [&](int section, int c, float x, float y, float w) { q.push_back({section, c, x + w / 2, y, w - 8, 62, Plate}); };
  auto points = [&](int s) { const Course e = courseOf(s); const Box b = boxOf(s); const int n = 2 * e.times + (e.start >= 0) - (e.times == 4 && e.level[3] < 0); const float step = (b.w - 20) / float(n); int at = 0; auto put = [&](int c, bool high) { q.push_back({s, c, b.x + 10 + step * (float(at++) + .5f), high ? b.y + 24 : b.y + b.h - 20, step - 4, 30, Spot}); }; if (e.start >= 0) put(e.start, true); for (int i = 0; i < e.times; ++i) { put(e.time[i], false); if (e.level[i] >= 0) put(e.level[i], true); } };
  switch (face) {
    case FcPlay:
      row(JsPlay, {JpVolume, JpLevel, JpPan, JpFeel}, 14, 450, 110); row(JsPlay, {JpLowGain, JpMidGain, JpHighGain}, 474, 450, 178.6f);
      plate(JsPlay, JpPairAB, 14, 538, 220); plate(JsPlay, JpPairCD, 234, 538, 220); plate(JsPlay, JpLowFreq, 474, 538, 134); plate(JsPlay, JpMidFreq, 608, 538, 134); plate(JsPlay, JpMidQ, 742, 538, 134); plate(JsPlay, JpHighFreq, 876, 538, 134);
      row(JsPlay, {JpGlide, JpGlideMode, JpGlideType, JpGlideTime}, 14, 634, 124.5f, Plate); row(JsPlay, {JpSolo, JpLegato, JpSync}, 512, 634, 166, Plate);
      plate(JsPlay, JpTrim, 14, 716, 249); plate(JsPlay, JpPriority, 263, 716, 249); plate(JsPlay, JpSource1, 512, 716, 249); plate(JsPlay, JpSource2, 761, 716, 249); break;
    case FcA:
      plate(JsEffectsA, JaOrder, 14, 306, 996);
      plate(JsEffectsA, JaDist, 14, 410, 150); plate(JsEffectsA, JaDistType, 164, 410, 200); row(JsEffectsA, {JaDrive, JaDistLevel}, 364, 416, 100); plate(JsEffectsA, JaEnhancer, 584, 410, 200); row(JsEffectsA, {JaSens, JaEnhancerMix}, 784, 416, 113);
      plate(JsEffectsA, JaPhaser, 14, 532, 200); row(JsEffectsA, {JaManual, JaRate, JaDepth, JaReso, JaPhaserMix}, 214, 536, 159.2f);
      plate(JsEffectsA, JaSpectrum, 14, 672, 200); row(JsEffectsA, {JaBand1, JaBand2, JaBand3, JaBand4, JaBand5, JaBand6}, 214, 676, 112); plate(JsEffectsA, JaWidth, 886, 672, 124); break;
    case FcB:
      plate(JsEffectsB, JbOrder, 14, 306, 746); row(JsEffectsB, {JbBalance}, 780, 318, 230);
      plate(JsEffectsB, JbChorus, 14, 412, 170); row(JsEffectsB, {JbRate, JbDepth, JbChorusTime, JbChorusBack, JbChorusLevel}, 184, 418, 165.2f);
      plate(JsEffectsB, JbDelay, 14, 512, 170); row(JsEffectsB, {JbLeft, JbLeftLevel, JbCentre, JbCentreLevel, JbRight, JbRightLevel, JbBack}, 184, 518, 118);
      plate(JsEffectsB, JbReverb, 14, 612, 170); plate(JsEffectsB, JbRoom, 184, 612, 170); plate(JsEffectsB, JbDamp, 354, 612, 146); row(JsEffectsB, {JbPredelay, JbEarly, JbTime, JbRoomLevel}, 500, 618, 127.5f);
      row(JsEffectsB, {JbSource1, JbDest1, JbAmount1}, 14, 718, 166, Plate); row(JsEffectsB, {JbSource2, JbDest2, JbAmount2}, 512, 718, 166, Plate); break;
    case FcWave:
      plate(JsWave, JwOn, 524, 206, 120); plate(JsWave, JwWave, 644, 206, 366); plate(JsWave, JwDelayMode, 524, 280, 264); plate(JsWave, JwDelay, 788, 280, 222); plate(JsWave, JwColour, 524, 372, 128); row(JsWave, {JwFxm}, 652, 372, 116); plate(JsWave, JwSync, 768, 372, 121); plate(JsWave, JwBend, 889, 372, 121);
      points(JsPitch); row(JsPitch, {JiDepth}, 724, 552, 143); plate(JsPitch, JiVelocity, 867, 536, 143); plate(JsPitch, JiVelTime, 724, 624, 143); plate(JsPitch, JiKeyTime, 867, 624, 143);
      row(JsWave, {JwCoarse, JwFine, JwRandom}, 14, 712, 200); plate(JsWave, JwTrack, 614, 710, 396); break;
    case FcFilter:
      plate(JsFilter, JfMode, 624, 206, 386); row(JsFilter, {JfCutoff, JfReso}, 624, 330, 193); row(JsFilter, {JfEnv}, 624, 446, 193); plate(JsFilter, JfTrack, 817, 442, 193); points(JsFilterEnv); row(JsFilterEnv, {JeVelocity, JeVelTime, JeKeyTime}, 14, 718, 332); break;
    case FcLevel:
      points(JsLevelEnv); row(JsLevelEnv, {JeVelocity, JeVelTime, JeKeyTime}, 14, 500, 199.2f); plate(JsLevel, JvCurve, 611.6f, 496, 199.2f); plate(JsLevel, JvHold, 810.8f, 496, 199.2f);
      row(JsLevel, {JvLevel, JvPan}, 14, 662, 170); plate(JsLevel, JvPanTrack, 354, 658, 164); plate(JsLevel, JvBiasWay, 518, 658, 164); plate(JsLevel, JvBiasKey, 682, 658, 164); row(JsLevel, {JvBias}, 846, 662, 164); break;
    case FcLfo:
      for (int i = 0; i < 2; ++i) { const int s = JsLfo1 + i; const Box b = lfoBox(i); plate(s, JlShape, 364, b.y + 38, 246); plate(s, JlOffset, 610, b.y + 38, 200); plate(s, JlKey, 810, b.y + 38, 200); row(s, {JlRate, JlDelay, JlFade, JlPitch, JlFilter, JlLevel}, 364, b.y + 168, 107.6f); } break;
    default:
      for (int i = 0; i < 2; ++i) for (int r = 0; r < 4; ++r) { const float x = 14 + 502.f * float(i), y = 244 + 76.f * float(r); plate(JsControl1 + i, JcDest1 + 2 * r, x, y, 318); plate(JsControl1 + i, JcDepth1 + 2 * r, x + 318, y, 176); }
      q.push_back({JsKeys, JkLow, 200, 662, 340, 32, Spot}); q.push_back({JsKeys, JkHigh, 824, 662, 340, 32, Spot}); row(JsKeys, {JkVelocity, JkPoint, JkFade}, 14, 720, 332, Plate); break;
  }
  return q;
}
const std::vector<Item> &items(int face) { static const std::array<std::vector<Item>, FcCount> all = [] { std::array<std::vector<Item>, FcCount> a; for (int f = 0; f < FcCount; ++f) a[size_t(f)] = layout(f); return a; }(); return all[size_t(face)]; }
const Item &itemOf(int k) { const auto q = jdWhere(k); for (auto &i : items(faceOf(q.section))) if (i.section == q.section && i.control == q.control) return i; static const Item none{0, 0, 512, 400, 60, 60, Plate}; return none; }
int shown = 0;                                          // the tone last on the panel
// ---- its pictures
void glass(Canvas &c, const Box &b) { smoothBox(c, b.x, b.y, b.w, b.h, 6, Glass); smoothFrame(c, b.x, b.y, b.w, b.h, 6, 2, Edge); }
void head(Canvas &c, float x0, float x1, float y, const char *s) { smoothLine(c, x0, y, x1, y, 1.6f, Edge); const float w = smoothWidth(s, 20); smoothBox(c, x0 + 10, y - 9, w + 14, 18, 0, Face); smoothText(c, x0 + 17, y + 7, s, 20, Print); }
using Picture = std::array<float, JdShape>;
const Picture *picture(int wave) {                      // read once
  static std::array<std::unique_ptr<Picture>, JdWaves> have; if (wave < 0 || wave >= JdWaves || !jd990There()) return nullptr; auto &p = have[size_t(wave)]; if (p) return p.get(); auto q = std::make_unique<Picture>(); if (!jd990Shape(wave, *q)) return nullptr; p = std::move(q); return p.get();
}
void trace(Canvas &c, int wave, const Box &b, uint32_t col, float thick) {
  const auto *p = picture(wave); if (!p) return; float px = 0, py = 0; for (int i = 0; i < JdShape; ++i) { const float x = b.x + b.w * float(i) / float(JdShape - 1), y = b.y + b.h / 2 - b.h * .46f * std::clamp((*p)[size_t(i)], -1.f, 1.f); if (i) { smoothBox(c, px, std::min(py, b.y + b.h / 2), x - px + .5f, std::fabs(py - b.y - b.h / 2), 0, blend(Glass, col, .16f)); smoothLine(c, px, py, x, y, thick, col); } px = x; py = y; }
}
void filter(Canvas &c, const float *v, int t, const Box &b, uint32_t col) {
  const int mode = value(v, t, JsFilter, JfMode), cut = value(v, t, JsFilter, JfCutoff), reso = value(v, t, JsFilter, JfReso); const float f0 = 30 * std::exp2(float(cut) / 100 * 9.2f), q = .7f + float(reso) * .13f;
  auto loud = [&](float f) { const float z = f / f0, d = std::sqrt((1 - z * z) * (1 - z * z) + z * z / (q * q)); return 20 * std::log10((mode == 0 ? z * z : mode == 1 ? z / .7f : 1) / d + 1e-6f); }; const int n = int(b.w / 5); float px = 0, py = 0;
  for (int i = 0; i <= n; ++i) { const float s = float(i) / float(n), y = std::clamp(b.y + b.h * .36f - loud(20 * std::exp2(10 * s)) / 70 * b.h, b.y + 4, b.y + b.h - 2), x = b.x + 4 + (b.w - 8) * s; if (i) { smoothBox(c, px, std::max(py, y), x - px + .5f, b.y + b.h - 2 - std::max(py, y), 0, blend(Glass, col, .22f)); smoothLine(c, px, py, x, y, 3.6f, col); } px = x; py = y; }
}
void course(Canvas &c, const float *v, int t, int section, const Box &b, uint32_t col, int hot) {   // an envelope, its times as wide as they are long
  const Course e = courseOf(section); const auto x = [&](int k) { return value(v, t, section, k); }; const bool both = section == JsPitch; const float tall = b.h - 88, base = b.y + b.h - 44, zero = both ? base - tall / 2 : base; float all = 40; for (int i = 0; i < e.times; ++i) all += 8 + float(x(e.time[i])); const float one = (b.w - 28) / all; auto up = [&](int k) { return k < 0 ? base : base - tall * float(x(k)) / 100; };
  float px = b.x + 14, py = e.start >= 0 ? up(e.start) : base; if (both) smoothLine(c, b.x + 8, zero, b.x + b.w - 8, zero, 1.2f, Edge);
  auto to = [&](float nx, float ny, bool lit, bool dot) { for (float z = px; z < nx; z += 3) { const float y = py + (ny - py) * (z - px) / std::max(nx - px, .01f); smoothBox(c, z, std::min(y, zero), std::min(3.f, nx - z), std::fabs(zero - y), 0, blend(Glass, col, .2f)); } smoothLine(c, px, py, nx, ny, 3.4f, lit ? VaultAccent : col); if (dot) smoothDisc(c, nx, ny, lit ? 8 : 5, lit ? VaultAccent : Print); px = nx; py = ny; };
  if (e.start >= 0) smoothDisc(c, px, py, hot == e.start ? 8 : 5, hot == e.start ? VaultAccent : Print); for (int i = 0; i < e.times; ++i) { to(px + (8 + float(x(e.time[i]))) * one, up(e.level[i]), hot >= 0 && (hot == e.time[i] || hot == e.level[i]), true); if (i == e.sustain) to(px + 40 * one, py, false, false); }
}
void wander(Canvas &c, int shape, float speed, const Box &b, uint32_t col) {   // an LFO's turns; by chance, steps that are the same each time it is drawn
  const float n = 1.5f + 7 * speed; float px = 0, py = 0; const int steps = int(b.w); auto chance = [](int i) { return float((uint32_t(i + 3) * 2654435761u >> 12) % 2001) / 1000 - 1; };
  for (int i = 0; i <= steps; ++i) {
    const float t = float(i) / float(steps) * n, f = t - std::floor(t), tri = f < .25f ? 4 * f : f < .75f ? 2 - 4 * f : 4 * f - 4; const int at = int(t); float a = 0;
    switch (shape) { case 0: a = tri; break; case 1: a = std::sin(2 * Pi * f); break; case 2: a = 1 - 2 * f; break; case 3: a = f < .5f ? 1.f : -1.f; break; case 4: a = std::clamp(tri * 1.8f, -1.f, 1.f); break; case 5: a = chance(at); break; case 6: a = chance(at) + (chance(at + 1) - chance(at)) * f; break; default: a = chance(int(t * 2.7f)) * (.3f + .7f * std::fabs(chance(at))); break; }
    const float x = b.x + b.w * float(i) / float(steps), y = b.y + b.h / 2 - a * b.h * .46f; if (i) smoothLine(c, px, py, x, y, 3, col); px = x; py = y; }
}
void chain(Canvas &c, const float *v, bool second, const Box &b) {   // the effects in the order the sound goes through them, those that are on lit
  static const char *const a[] = {"DISTORTION", "PHASER", "SPECTRUM", "ENHANCER"}, *const z[] = {"CHORUS", "DELAY", "REVERB"}; const int n = second ? 3 : 4, s = second ? int(JsEffectsB) : int(JsEffectsA); const uint8_t *o = second ? jdOrderB(value(v, 0, s, JbOrder)) : jdOrder(value(v, 0, s, JaOrder)); glass(c, b); const float step = (b.w - 40) / float(n), mid = b.y + b.h / 2; smoothLine(c, b.x + 6, mid, b.x + b.w - 6, mid, 4, Print);
  for (int i = 0; i < n; ++i) { const bool on = value(v, 0, s, (second ? int(JbChorus) : int(JaDist)) + o[i]); const uint32_t col = second ? HueB[o[i]] : HueA[o[i]]; const float x = b.x + 20 + step * float(i) + 16, w = step - 32; smoothBox(c, x, b.y + 14, w, b.h - 28, 8, on ? blend(Glass, col, .28f) : Glass); smoothFrame(c, x, b.y + 14, w, b.h - 28, 8, on ? 3.5f : 1.6f, on ? col : Off); centre(c, x + w / 2, mid + 10, w - 14, second ? z[o[i]] : a[o[i]], 28, on ? Print : Dim); }
}
// how two tones are joined, drawn between them
void join(Canvas &c, int pair, float x, float y, uint32_t col) { static const char *const sign[] = {"+", ">", "x", "x+", "xx", "xx+"}; smoothDisc(c, x, y, 25, pair ? col : Edge); smoothDisc(c, x, y, 21, Glass); centre(c, x, y + 11, 38, sign[std::clamp(pair, 0, 5)], 32, pair ? Print : Dim); }
// ---- its controls
void dial(Canvas &c, const VaultState &g, int k, const Item &i, bool hot, float glow, bool dead, uint32_t col) {
  const auto &q = vaultJd990().param[k]; const float r = std::min(30.f, i.w * .28f), cy = i.y - 8, v = std::clamp(g.patch.v[size_t(k)], 0.f, 1.f); auto at = [&](float t) { return (-225 + 270 * t) * Pi / 180; }; const uint32_t lit = hot ? VaultAccent : dead ? Off : blend(col, VaultAccent, glow);
  smoothDisc(c, i.x, cy, r - 5, hot ? 0x3a3424 : Key); const float from = q.unit == VuBipolar ? .5f : 0; const int n = 34; float px = 0, py = 0; for (int s = 0; s <= n; ++s) { const float t = float(s) / float(n), a = at(t), x = i.x + std::cos(a) * r, y = cy + std::sin(a) * r; const float m = t - .5f / float(n); if (s) smoothLine(c, px, py, x, y, 5.5f, (m > std::min(from, v) && m < std::max(from, v)) ? lit : 0x262b31); px = x; py = y; }
  const float a = at(v); smoothLine(c, i.x + std::cos(a) * r * .3f, cy + std::sin(a) * r * .3f, i.x + std::cos(a) * r * .8f, cy + std::sin(a) * r * .8f, 4, hot ? VaultAccent : dead ? Dim : Print);
  centre(c, i.x, cy + r + 13, i.w, q.label, 21, hot ? VaultAccent : dead ? Dim : Print); centre(c, i.x, cy - r - 5, i.w, vaultValueText(g.patch, k).empty() ? std::to_string(int(std::lround(v * 100))) : vaultValueText(g.patch, k), 20, hot ? VaultAccent : dead ? Dim : lit);
}
void plate(Canvas &c, const VaultState &g, int k, const Item &i, bool hot, float glow, bool dead, uint32_t col) {
  const auto &q = vaultJd990().param[k]; const float x = i.x - i.w / 2, y = i.y - i.h / 2; smoothBox(c, x, y, i.w, i.h, 6, hot ? VaultAccent : blend(Key, VaultAccent, glow * .6f)); smoothFrame(c, x, y, i.w, i.h, 6, 1.6f, hot ? VaultAccent : 0x43474b); centre(c, i.x, y + 23, i.w - 8, q.label, 20, hot ? 0x0b0d10 : dead ? Dim : Print); centre(c, i.x, y + i.h - 10, i.w - 8, vaultValueText(g.patch, k), 26, hot ? 0x0b0d10 : dead ? Dim : col);
}
void spot(Canvas &c, const VaultState &g, int k, const Item &i, bool hot, bool dead, uint32_t col) { const auto &q = vaultJd990().param[k]; const std::string s = vaultValueText(g.patch, k); if (i.w > 200) { centre(c, i.x, i.y + 10, i.w, std::string(q.label) + "  " + s, 26, hot ? VaultAccent : Print); return; } centre(c, i.x, i.y + 8, i.w, s, 24, hot ? VaultAccent : dead ? Dim : col); }
uint32_t inkOf(int section, int control, int tone) {
  if (section == JsEffectsA) return control == JaOrder ? Blue : control == JaDist || (control >= JaDistType && control <= JaDistLevel) ? HueA[0] : control == JaPhaser || (control >= JaManual && control <= JaPhaserMix) ? HueA[1] : control == JaSpectrum || (control >= JaBand1 && control <= JaWidth) ? HueA[2] : HueA[3];
  if (section == JsEffectsB) return control == JbChorus || (control >= JbRate && control <= JbChorusLevel) ? HueB[0] : control == JbDelay || (control >= JbCentre && control <= JbBack) ? HueB[1] : control == JbReverb || (control >= JbRoom && control <= JbRoomLevel) ? HueB[2] : Blue;
  return section == JsPlay ? Blue : Hue[tone];
}
void panel(Canvas &c, const Editor &, VaultState &g) {
  smoothBox(c, 0, 46, Wide, High - 46, 0, 0x000000); smoothBox(c, 4, 48, 1016, 716, 8, Face); smoothFrame(c, 4, 48, 1016, 716, 8, 2, Edge); const auto &m = vaultJd990(); const auto &t = g.patch; const float *v = t.v.data(); g.at = std::clamp(g.at, 0, m.params - 1);
  const int k = g.at; const auto w = jdWhere(k); const int face = faceOf(w.section); if (w.tone >= 0) shown = w.tone; const int o = shown; const bool live = jdOn(v, o); const uint32_t ink = live ? Hue[o] : Dim;
  auto key = [&](float x, float y, float wide, float tall, const char *s, float size, bool on, uint32_t col, uint32_t rim) { smoothBox(c, x, y, wide, tall, 6, on ? VaultAccent : Key); smoothFrame(c, x, y, wide, tall, 6, 1.6f, on ? VaultAccent : rim); centre(c, x + wide / 2, y + tall / 2 + size * .36f, wide - 8, s, size, on ? 0x0b0d10 : col); };
  // the display, then the whole's three faces and the four tones, then a tone's five faces
  { std::string s = vaultValueText(t, k); if (s.empty()) s = std::to_string(int(std::lround(v[k] * 100))); smoothBox(c, 14, 56, 452, 108, 6, BlueGlass); smoothFrame(c, 14, 56, 452, 108, 6, 2, Edge); text(c, 28, 88, 424, m.param[k].name, 26, dimmed(Blue, .85f)); ending(c, 452, 150, 316, s, 58, Blue); }
  for (int i = 0; i < 16; ++i) if (const float a = std::sqrt(std::clamp(g.view.voice[size_t(i)], 0.f, 1.f)); a > .02f) smoothBox(c, 28 + float(i) * 6, 122, 4, 30, 1, blend(BlueGlass, Blue, a));
  key(476, 56, 84, 62, "PLAY", 28, face == FcPlay, Print, 0x43474b); key(564, 56, 84, 62, "FX A", 28, face == FcA, Print, 0x43474b); key(652, 56, 84, 62, "FX B", 28, face == FcB, Print, 0x43474b);
  for (int i = 0; i < JdTones; ++i) { const float x = 748 + float(i) * 66; const bool on = face >= FcWave && i == o, plays = jdOn(v, i); smoothBox(c, x, 56, 62, 62, 6, on ? 0x2a2a20 : Key); smoothFrame(c, x, 56, 62, 62, 6, on ? 3 : 1.6f, on ? VaultAccent : plays ? dimmed(Hue[i], .7f) : 0x2a2e33); const char s[2] = {char('A' + i), 0}; centre(c, x + 31, 99, 50, s, 36, plays ? Hue[i] : Off); }
  static const char *const tab[] = {"WAVE", "FILTER", "LEVEL", "LFO", "CONTROL"}; for (int i = 0; i < 5; ++i) key(476 + float(i) * 107, 126, 103, 38, tab[i], 24, face == FcWave + i, face < FcWave ? Dim : Print, 0x43474b);
  switch (face) {
    case FcPlay: {
      glass(c, Tones); if (!jd990There()) { centre(c, 512, 256, 960, "JD-990 NEEDS ITS SYSTEM AND ITS WAVES", 44, 0xf0b454); centre(c, 512, 306, 960, "FOUR FILES IN AMALTHEA / JD990", 27, Print); break; }
      for (int i = 0; i < JdTones; ++i) { const float x = Tones.x + 14 + 250 * float(i) - (i % 2 ? 8 : 0) + (i > 1 ? 6 : 0); const Box b{x, Tones.y + 12, 218, Tones.h - 54}; if (!jdOn(v, i)) { centre(c, b.x + b.w / 2, b.y + b.h / 2 + 12, b.w, std::string(1, char('A' + i)), 34, Off); continue; } const int wave = value(v, i, JsWave, JwWave); trace(c, wave, b, Hue[i], 2.6f); centre(c, b.x + b.w / 2, Tones.y + Tones.h - 13, b.w, jdWaveName(wave), 25, Hue[i]); }
      for (int p = 0; p < 2; ++p) join(c, jdOn(v, 2 * p) && jdOn(v, 2 * p + 1) ? value(v, 0, JsPlay, p ? JpPairCD : JpPairAB) : 0, Tones.x + (p ? 744.f : 239.f), Tones.y + 78, Blue);
      head(c, 14, 454, 378, "PATCH"); head(c, 474, 1010, 378, "EQUALIZER"); head(c, 14, 1010, 588, "PLAYED"); break; }
    case FcA: chain(c, v, false, ChainA); head(c, 14, 554, 350, "DISTORTION"); head(c, 584, 1010, 350, "ENHANCER"); head(c, 14, 1010, 476, "PHASER"); head(c, 14, 1010, 616, "SPECTRUM"); break;
    case FcB: chain(c, v, true, ChainB); break;
    case FcWave: { const int wave = value(v, o, JsWave, JwWave); glass(c, Wave); trace(c, wave, {Wave.x + 14, Wave.y + 12, Wave.w - 28, Wave.h - 24}, ink, 3.4f); head(c, 14, 1010, 482, "PITCH ENVELOPE"); glass(c, Pitch); course(c, v, o, JsPitch, Pitch, value(v, o, JsPitch, JiDepth) == 12 ? Dim : ink, w.section == JsPitch ? w.control : -1); smoothText(c, 14, 446, (o < 2 ? "A AND B  " : "C AND D  ") + vaultValueText(t, jdAt(-1, JsPlay, o < 2 ? JpPairAB : JpPairCD)), 26, Dim); break; }
    case FcFilter: glass(c, Curve); filter(c, v, o, Curve, ink); glass(c, FilterEnv); course(c, v, o, JsFilterEnv, FilterEnv, value(v, o, JsFilter, JfEnv) == 50 ? Dim : ink, w.section == JsFilterEnv ? w.control : -1); break;
    case FcLevel: head(c, 14, 1010, 182, "LEVEL ENVELOPE"); glass(c, LevelEnv); course(c, v, o, JsLevelEnv, LevelEnv, ink, w.section == JsLevelEnv ? w.control : -1); head(c, 14, 1010, 580, "LEVEL + PAN"); break;
    case FcLfo: for (int i = 0; i < 2; ++i) { const int s = JsLfo1 + i; const Box b = lfoBox(i); head(c, 14, 1010, b.y - 13, i ? "LFO 2" : "LFO 1"); glass(c, b); const int at = value(v, o, s, JlShape); wander(c, at, v[idOf(o, s, JlRate)], {b.x + 12, b.y + 20, b.w - 24, b.h - 40}, m.idle(v, idOf(o, s, JlShape)) ? Dim : ink); } break;
    default: {
      for (int i = 0; i < 2; ++i) head(c, 14 + 502.f * float(i), 508 + 502.f * float(i), 190, ((i ? "CONTROL 2  " : "CONTROL 1  ") + vaultValueText(t, i ? JpSource2 : JpSource1)).c_str()); head(c, 14, 1010, 558, "KEYS"); glass(c, KeyBox);
      const int lo = value(v, o, JsKeys, JkLow), hi = value(v, o, JsKeys, JkHigh); const float one = 972.f / 75; for (int pass = 0; pass < 2; ++pass) { int white = 0; for (int n = 0; n < 128; ++n) { const int p = n % 12; const bool black = p == 1 || p == 3 || p == 6 || p == 8 || p == 10, in = n >= lo && n <= hi; const float x = 26 + float(white) * one; if (black && pass) smoothBox(c, x - one * .32f, KeyBox.y + 8, one * .64f, 32, 0, in ? dimmed(ink, .45f) : 0x15181c); if (!black && !pass) smoothBox(c, x, KeyBox.y + 8, one - 1, 56, 0, in ? ink : 0x2a2e34); white += !black; } } break; }
  }
  auto stuck = [&](int id) { for (auto &q : t.stick) if (q.param == id) return true; return false; };
  for (auto &i : items(face)) { const int id = idOf(o, i.section, i.control); const bool hot = id == k, dead = m.idle(v, id); const float glow = g.lit[size_t(id)]; const uint32_t col = inkOf(i.section, i.control, o); if (i.shape == Dial) dial(c, g, id, i, hot, glow, dead, col); else if (i.shape == Plate) plate(c, g, id, i, hot, glow, dead, col); else spot(c, g, id, i, hot, dead, col); if (stuck(id)) { if (i.shape == Spot) smoothBox(c, i.x - 12, i.y + 12, 24, 4, 2, Bone); else smoothFrame(c, i.x - i.w / 2 - 2, i.y - i.h / 2 - 2, i.w + 4, i.h + 4, 7, 3, Bone); } }
}
void portrait(Canvas &c, float x, float y, float w, float h) {   // the whole of it, small, with a sound on it
  static KeptCanvas card; Canvas &small = card.c; static bool there = false; if (small.w != int(w) || small.h != int(h) || there != jd990There()) {
    there = jd990There(); VaultState g; g.patch.machine = VmJd990; vaultRecall(g.patch, VmJd990, 0); g.at = JpVolume; const int was = shown; Canvas big(Wide, High); Editor e; panel(big, e, g); shown = was; small = Canvas(int(w), int(h)); const float top = 48, tall = 720, scale = std::min(w / 1024.f, h / tall), ox = (w - 1024 * scale) / 2, oy = (h - tall * scale) / 2, step = 1 / scale;
    for (int j = 0; j < int(h); ++j) for (int i = 0; i < int(w); ++i) { const float u = (float(i) - ox) * step, t = (float(j) - oy) * step; uint32_t &o = small.pixels[size_t(j) * size_t(small.w) + size_t(i)]; o = 0xff07090c; if (u < 0 || t < 0 || u >= 1024 || t >= tall) continue; float s[3]{}, n = 0; for (float b = 0; b < step; b += 1) for (float a = 0; a < step; a += 1) { const int px = std::min(1023, int(u + a)), py = std::min(767, int(top + t + b)); const uint32_t q = big.pixels[size_t(py) * Wide + size_t(px)]; for (int k = 0; k < 3; ++k) s[k] += float(q >> (8 * k) & 255); n += 1; } o = 0xff000000u | uint32_t(s[2] / n) << 16 | uint32_t(s[1] / n) << 8 | uint32_t(s[0] / n); }
  }
  for (int j = 0; j < small.h; ++j) std::memcpy(&c.pixels[size_t(int(y) + j) * Wide + size_t(x)], &small.pixels[size_t(j) * size_t(small.w)], size_t(small.w) * 4);
}
void thumb(Canvas &c, const VaultPatch &p, float x, float y, float w, float h) {   // its waves, each in its colour
  const float *v = p.v.data(); int n = 0, at = 0; for (int t = 0; t < JdTones; ++t) n += jdOn(v, t); if (!n) return; const float step = w / float(n);
  for (int t = 0; t < JdTones; ++t) if (jdOn(v, t)) { const Box b{x + step * float(at++) + 2, y + 2, step - 4, h - 4}; if (jd990There()) trace(c, value(v, t, JsWave, JwWave), b, Hue[t], 1.8f); else course(c, v, t, JsLevelEnv, {b.x - 10, b.y - 40, b.w + 20, b.h + 84}, Hue[t], -1); }
}
} // namespace
void jdPlace(int k, float &x, float &y) { const Item &i = itemOf(std::clamp(k, 0, Jd990Params - 1)); x = i.x; y = std::min(i.y, 440.f); }
int jdRow(int k, int d) {   // the nearest control above or below on the same face; round at the ends
  const Item &at = itemOf(k); const auto w = jdWhere(k); const Item *best = nullptr, *far = nullptr; float near = 1e9f, end = 1e9f;
  for (auto &i : items(faceOf(w.section))) { const float dy = (i.y - at.y) * float(d); if (dy > 24) { const float q = dy + 2.2f * std::max(0.f, std::fabs(i.x - at.x) - (i.w + at.w) * .3f) + .1f * std::fabs(i.x - at.x); if (q < near) { near = q; best = &i; } } const float e = i.y * float(d) + .3f * std::fabs(i.x - at.x); if (e < end) { end = e; far = &i; } }
  const Item &to = best ? *best : *far; return idOf(w.tone, to.section, to.control);
}
int jdPress(int k) { const auto w = jdWhere(k); return w.tone >= 0 ? jdAt((w.tone + 1) % JdTones, w.section, w.control) : w.section == JsPlay ? jdAt(-1, JsEffectsA, JaDist) : w.section == JsEffectsA ? jdAt(-1, JsEffectsB, JbChorus) : jdAt(0, JsWave, JwWave); }   // ENTER: the same control of the next tone; of the whole, the next face
const VaultLook vaultJd990Look = {panel, portrait, thumb};
} // namespace amalthea
