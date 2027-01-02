// SPDX-License-Identifier: GPL-3.0-or-later
// GENDYN's panel on black. A strand's page is its wave as it stands this moment, every point between its two barriers, and its knobs and little pictures
// around it: what it began as, the chances of a step, how points are joined. The other pages show all four strands, their time fields, the envelope and
// the filter, the two motions. A knob whose turning would not be heard is dimmed.
#include "vault_gendyn.hpp"
#include "kept_canvas.hpp"
#include "vault_ui.hpp"
#include <cstring>
namespace amalthea {
using namespace vault_look;
namespace {
constexpr uint32_t Face = 0x08090b, Glass = 0x030405, Rule = 0x2c3138, Print = 0xf0f1f2, Dim = 0x8a9098, Dead = 0x4a5058, Hue[] = {0xf2f3f4, 0x9cc4e4, 0xe8a24c, 0xd8685c};
const VaultMachine &M() { return vaultGendyn(); }
int place(const VaultPatch &p, int k) { return vaultPlace(M().param[k], p.v[size_t(k)]); }
bool dead(const VaultPatch &p, int k) { return k != GyVolume && k != GyVoiceMost && M().idle(p.v.data(), k); }
struct Wave { int points = 0; std::array<float, GyMost + 1> x{}, y{}, lo{}, hi{}; };   // x 0 .. 1, y -1 .. 1; and the barriers of each point's height
Wave wave(const VaultPatch &p, int s, const VaultState::View *view) {
  const float *v = p.v.data(); Wave w; const int turn = place(p, gy(s, GyTurn)), shape = place(p, gy(s, GyShape)); w.points = std::min(GyMost, gyWhole(gyPoints(v[gy(s, GyPoints)]), turn)); const int8_t *live = view ? &view->wave[size_t(s * GyPicture)] : nullptr; const bool now = live && live[0] >= 2 && live[0] <= GyMost; if (now) w.points = live[0];
  const int n = w.points, half = n / 2; const float wide = gySpread(v[gy(s, GySpread)]), walls = 2 * v[gy(s, GyWalls)]; std::array<float, GyMost> share{}; float total = 0; for (int k = 0; k < n; ++k) { const int own = turn == TnHollow ? k % half : turn == TnMirror && k >= half ? n - 1 - k : k; total += share[size_t(k)] = std::exp2(gyHomeLength(shape, own) * wide); } float at = 0;
  for (int k = 0; k < n; ++k) {
    const bool under = turn == TnHollow && k >= half; const int own = under ? k - half : turn == TnMirror && k > half ? n - k : k; const float h = gyHome(shape, float(own) / float(n), own), a = std::max(-1.f, h - walls), b = std::min(1.f, h + walls), sign = under ? -1.f : 1.f;
    w.x[size_t(k)] = now ? float(live[1 + 2 * k]) / 127 : at / total; w.y[size_t(k)] = now ? float(live[2 + 2 * k]) / 127 : h * sign; w.lo[size_t(k)] = under ? -b : a; w.hi[size_t(k)] = under ? -a : b; at += share[size_t(k)];
  }
  w.x[size_t(n)] = 1; w.y[size_t(n)] = w.y[0]; w.lo[size_t(n)] = w.lo[0]; w.hi[size_t(n)] = w.hi[0]; return w;
}
void joined(Canvas &c, float x0, float y0, float x1, float y1, float mid, float up, int join, float thick, uint32_t col) {   // from one point to the next
  switch (join) {
    case JnHold: smoothLine(c, x0, y0, x1, y0, thick, col); smoothLine(c, x1, y0, x1, y1, thick, col); break;
    case JnArc: case JnSpike: { float px = x0, py = y0; const int n = std::clamp(int((x1 - x0) / 8), 3, 12); for (int k = 1; k <= n; ++k) { const float t = float(k) / float(n), h = y0 - mid, y = std::clamp(join == JnArc ? y0 + (y1 - y0) * t + 2.4f * h * t * (1 - t) : mid + h * (1 - t) * (1 - t), mid - up, mid + up), x = x0 + (x1 - x0) * t; smoothLine(c, px, py, x, y, thick, col); px = x; py = y; } if (join == JnSpike) smoothLine(c, x1, mid, x1, y1, thick, col); break; }
    default: smoothLine(c, x0, y0, x1, y1, thick, col);
  }
}
void trace(Canvas &c, const Wave &w, int join, float x, float y, float wide, float high, float thick, uint32_t col) { const float mid = y + high / 2, up = high / 2; for (int k = 0; k < w.points; ++k) joined(c, x + w.x[size_t(k)] * wide, mid - w.y[size_t(k)] * up, x + w.x[size_t(k + 1)] * wide, mid - w.y[size_t(k + 1)] * up, mid, up, join, thick, col); }
void window(Canvas &c, float x, float y, float w, float h) { smoothBox(c, x, y, w, h, 8, Glass); smoothFrame(c, x, y, w, h, 8, 2, Rule); }
const VaultState::View *running(const VaultState &g) { return g.view.voice[8] >= 0 && (g.view.wave[0] || g.view.wave[GyPicture] || g.view.wave[2 * GyPicture] || g.view.wave[3 * GyPicture]) ? &g.view : nullptr; }

// ---- the big pictures
void strandPicture(Canvas &c, const VaultState &g, int s) {
  const auto *view = running(g); const auto w = wave(g.patch, s, view); const float x = 214, y = 74, wide = 780, high = 278, mid = y + high / 2, up = high / 2; window(c, 196, 56, 816, 314); const bool there = g.patch.v[size_t(gy(s, GyLevel))] >= .01f, sounds = there && (!view || view->voice[size_t(8 + s)] > 0); const uint32_t hue = sounds ? Hue[s] : dimmed(Hue[s], .35f); smoothLine(c, x, mid, x + wide, mid, 1, Rule);
  const float gap = std::clamp(wide / float(w.points) * .5f, 8.f, 34.f); for (int k = 0; k <= w.points; ++k) { const float px = x + w.x[size_t(k)] * wide, a = mid - w.hi[size_t(k)] * up, b = mid - w.lo[size_t(k)] * up; smoothBox(c, px - gap / 2, a, gap, std::max(2.f, b - a), 3, dimmed(Hue[s], .11f)); smoothBox(c, px - gap / 2, a - 2, gap, 4, 2, dimmed(Hue[s], .5f)); smoothBox(c, px - gap / 2, b - 2, gap, 4, 2, dimmed(Hue[s], .5f)); }
  trace(c, w, place(g.patch, gy(s, GyJoin)), x, y, wide, high, 4, hue); for (int k = 0; k <= w.points; ++k) smoothDisc(c, x + w.x[size_t(k)] * wide, mid - w.y[size_t(k)] * up, 7, hue);
}
void allStrands(Canvas &c, const VaultState &g, float x, float y, float w, float h, float bright) {
  const auto *view = running(g); for (int s = GyStrands - 1; s >= 0; --s) if (g.patch.v[size_t(gy(s, GyLevel))] >= .01f) { const bool on = !view || view->voice[size_t(8 + s)] > 0; auto q = wave(g.patch, s, view); const float l = .35f + .65f * g.patch.v[size_t(gy(s, GyLevel))]; for (float &v : q.y) v *= l; trace(c, q, place(g.patch, gy(s, GyJoin)), x, y, w, h, 3, dimmed(Hue[s], on ? bright : bright * .3f)); }
}
void fieldsPicture(Canvas &c, const VaultState &g) {   // sound and silence as chance would have them, higher or lower by steps of the scale; the lamp is now
  const auto *view = running(g); for (int s = 0; s < GyStrands; ++s) {
    const float x = 12, y = 60 + float(s) * 134, w = 540, h = 126, mid = y + h / 2; window(c, x, y, w, h); const bool there = g.patch.v[size_t(gy(s, GyLevel))] >= .01f; const float length = gyLength(g.patch.v[size_t(gyField(s, GfLength))]), silence = g.patch.v[size_t(gyField(s, GfSilence))]; const int leap = gyLeap(g.patch.v[size_t(gyField(s, GfLeap))]); const uint32_t col = there ? Hue[s] : dimmed(Hue[s], .2f);
    const bool on = view ? view->voice[size_t(8 + s)] > 0 : there; smoothDisc(c, x + 32, mid, 15, on ? Hue[s] : dimmed(Hue[s], .2f)); const float a = x + 64, wide = w - 80; if (length <= 0) { smoothBox(c, a, mid - 9, wide, 18, 5, dimmed(col, .75f)); continue; }
    uint32_t d = 0x9e3779b9u * uint32_t(s + 3); auto chance = [&] { d ^= d << 13; d ^= d >> 17; d ^= d << 5; return float(d >> 8) / 16777216.f; }; const float one = 16 + 150 * std::sqrt(length / 8); float at = 0; for (int k = 0; k < 64 && at < wide; ++k) { const float is = std::min(wide - at, std::max(5.f, one * std::clamp(-std::log(1 - .9999f * chance()), .25f, 4.f))), up = std::round((2 * chance() - 1) * float(leap)) / 9 * (h / 2 - 16); if (chance() >= silence) smoothBox(c, a + at, mid - up - 8, std::max(3.f, is - 3), 16, 4, col); else smoothBox(c, a + at, mid - 1, std::max(3.f, is - 3), 2, 1, Rule); at += is; }
  }
}
void bodyPicture(Canvas &c, const VaultState &g) {
  window(c, 12, 56, 1000, 314); const auto &v = g.patch.v; allStrands(c, g, 30, 84, 964, 258, .22f); const float x = 40, base = 346, high = 262; auto len = [](float s) { return 40 + 120 * std::clamp(std::log10(s * 1000) / 4.3f, 0.f, 1.f); }; const float a = x + len(gyAttack(v[GyAttack])) - 30, d = a + len(gyDecay(v[GyDecay])), hold = d + 80, e = hold + len(gyDecay(v[GyRelease])), s = base - high * v[GySustain] * v[GySustain];
  float px = a, py = base - high; smoothLine(c, x, base, a, py, 5, Print); for (int k = 1; k <= 16; ++k) { const float t = float(k) / 16, y = s + (base - high - s) * std::exp(-4 * t), q = a + (d - a) * t; smoothLine(c, px, py, q, y, 5, Print); px = q; py = y; } smoothLine(c, px, py, hold, s, 5, Print); py = s; px = hold; for (int k = 1; k <= 12; ++k) { const float t = float(k) / 12, y = base + (s - base) * std::exp(-5 * t), q = hold + (e - hold) * t; smoothLine(c, px, py, q, y, 5, Print); px = q; py = y; }
  if (running(g)) smoothDisc(c, x - 8, base - high * std::clamp(g.view.voice[13], 0.f, 1.f), 9, VaultAccent);
  const int kind = place(g.patch, GyKind); const float fx = 580, fw = 410, cut = std::log2(gyCut(v[GyCut]) / 30) / 9.3f, k = 1.42f - 1.2f * v[GyRes]; const uint32_t col = kind == GkOff ? Dead : VaultAccent; float qx = 0, qy = 0; for (int i = 0; i <= 60; ++i) { const float u = float(i) / 60, r = std::exp2((u - cut) * 9.3f), den = std::sqrt((1 - r * r) * (1 - r * r) + k * k * r * r) + 1e-6f, m = kind == GkOff ? 1 : (kind == GkLow ? 1 : kind == GkBand ? k * r : r * r) / den, y = std::clamp(230 - 62 * std::log10(std::max(m, 1e-3f)) * 2, 74.f, 352.f), q = fx + u * fw; if (i) smoothLine(c, qx, qy, q, y, 5, col); qx = q; qy = y; }
}
float motionAt(int shape, float t, int turn) { switch (shape) { case GsFall: return 1 - 2 * t; case GsClimb: return 2 * t - 1; case GsSquare: return t < .5f ? 1.f : -1.f; case GsSteps: { static constexpr float s[] = {.3f, -.7f, .9f, -.2f, .5f, -1, .1f, -.5f}; return s[turn & 7]; } default: return std::sin(2 * Pi * t); } }
void curve(Canvas &c, int shape, float x, float y, float w, float h, float turns, float depth, float thick, uint32_t col) { float px = 0, py = 0; const int n = 64; for (int k = 0; k <= n; ++k) { const float t = float(k) / float(n) * turns, f = t - std::floor(t), qx = x + float(k) / float(n) * w, qy = y + h / 2 - motionAt(shape, f, int(t)) * depth * h / 2; if (k) smoothLine(c, px, py, qx, qy, thick, col); px = qx; py = qy; } }
void motionPicture(Canvas &c, const VaultState &g) {
  window(c, 12, 56, 1000, 204); for (int n = 0; n < 2; ++n) { const auto &v = g.patch.v; const float d = v[size_t(gyMotion(n, GmDepth))]; const uint32_t col = d < .02f ? Dead : Hue[n + 1]; const float x = 32 + float(n) * 490, w = 470; const int shape = place(g.patch, gyMotion(n, GmShape)); smoothLine(c, x, 158, x + w, 158, 1, Rule); curve(c, shape, x, 72, w, 172, 2, .15f + .85f * d, 4, col); if (running(g) && d >= .02f) { const float t = g.view.voice[size_t(14 + n)]; smoothDisc(c, x + t * w / 2, 158 - (shape == GsSteps ? 0 : motionAt(shape, t, 0)) * (.15f + .85f * d) * 86, 9, Print); } }
}

// ---- the little pictures of what is chosen
void picture(Canvas &c, const VaultState &g, int k, float x, float y, float w, float h, uint32_t col) {   // (x, y: its middle)
  const int at = place(g.patch, k); const float a = x - w / 2, b = y - h / 2; auto law = [&](float u) { switch (at) { case LwCauchy: return 1 / (1 + 20.7f * u * u); case LwLogistic: { const float s = 1 / std::cosh(u * 1.56f); return s * s; } case LwHyperbolic: return 1 / std::cosh(u * 2.5f); case LwArcsine: return .3f / std::sqrt(std::max(.09f, 1 - u * u)); case LwExponential: return u < -.6f ? 0.f : std::exp(-(u + .6f) * 1.7f); case LwGauss: return std::exp(-u * u * 1.65f); default: return .6f; } };
  auto laws = [&] { if (at == LwCoin) { smoothBox(c, a + 4, b, 10, h, 3, col); smoothBox(c, a + w - 14, b, 10, h, 3, col); return; } const int n = 15; for (int q = 0; q < n; ++q) { const float u = 2 * (float(q) + .5f) / float(n) - 1, l = std::max(2.f, law(u) * h); smoothBox(c, a + float(q) * w / float(n) + 1, b + h - l, w / float(n) - 2, l, 1, col); } };
  if (k < GyFields) {
    switch (k % GyKeys) {
      case GyShape: { const int n = 12; float px = 0, py = 0; for (int q = 0; q <= n; ++q) { const float qx = a + float(q) / float(n) * w, qy = y - gyHome(at, float(q % n) / float(n), q % n) * h / 2; if (q) smoothLine(c, px, py, qx, qy, 3, col); px = qx; py = qy; } break; }
      case GyLaw: case GyTimeLaw: laws(); break;
      case GyJoin: joined(c, a + 6, b + 6, a + w / 2, b + h - 8, y, h / 2, at, 3, col); joined(c, a + w / 2, b + h - 8, a + w - 6, b + 14, y, h / 2, at, 3, col); smoothDisc(c, a + 6, b + 6, 5, col); smoothDisc(c, a + w / 2, b + h - 8, 5, col); smoothDisc(c, a + w - 6, b + 14, 5, col); break;
      case GyTurn: { static constexpr float q[3][7] = {{.2f, .9f, -.3f, .5f, -.9f, .1f, .2f}, {.2f, .9f, .4f, -.2f, -.9f, -.4f, .2f}, {-.6f, .3f, .1f, .9f, .1f, .3f, -.6f}}; for (int i = 0; i < 6; ++i) smoothLine(c, a + float(i) * w / 6, y - q[at][i] * h / 2, a + float(i + 1) * w / 6, y - q[at][i + 1] * h / 2, 3, i >= 3 && at ? dimmed(col, .55f) : col); break; }
      case GyOrder: { uint32_t d = 77; float v = 0, up = 0; float py = y; for (int i = 0; i < 24; ++i) { d ^= d << 13; d ^= d >> 17; d ^= d << 5; const float r = float(d >> 8) / 8388608.f - 1; if (at) { up = std::clamp(up + r * .16f, -.34f, .34f); v += up; if (std::fabs(v) > 1) { v = (v > 0 ? 2.f : -2.f) - v; up = -up; } } else v = std::clamp(v * .8f + r * .8f, -1.f, 1.f); const float qy = y - v * h / 2; smoothLine(c, a + float(i) * w / 24, py, a + float(i + 1) * w / 24, qy, 3, col); py = qy; } break; }
      case GyPace: { const int n = std::min(16, gyPace(at)); for (int i = 0; i < 16; ++i) smoothBox(c, a + float(i) * w / 16, i % n ? y + 6 : b + 4, w / 16 - 2, i % n ? h / 2 - 8 : h - 6, 1, i % n ? dimmed(col, .4f) : col); break; }
      case GyClock: { const int n = at ? std::max(2, 12 >> std::max(0, at - 1)) : 0; if (!n) { smoothLine(c, a, b + h - 6, a + w, b + 6, 3, col); break; } for (int i = 0; i < n; ++i) smoothBox(c, a + float(i) * w / float(n), b + h - 6 - (h - 10) * float(i) / float(n), w / float(n), 4, 1, col); break; }
      default: break;
    }
    return;
  }
  if (k == GyHow) { static constexpr int order[][8] = {{0, 1, 2, 3, 0, 1, 2, 3}, {0, 1, 2, 3, 0, 1, 2, 3}, {2, 0, 3, 3, 1, 0, 2, 1}, {0, 1, 1, 2, 3, 2, 2, 1}, {0, 2, 0, 2, 3, 0, 2, 3}}; if (at == HwTogether) for (int s = 0; s < 4; ++s) smoothBox(c, a, b + float(s) * h / 4 + 1, w, h / 4 - 3, 2, col == Dead ? Dead : Hue[s]); else for (int i = 0; i < 8; ++i) { const int s = order[at][i]; smoothBox(c, a + float(i) * w / 8 + 1, b + float(s) * h / 4 + 1, w / 8 - 2, h / 4 - 3, 2, col == Dead ? Dead : Hue[s]); } return; }
  if (k == GyMemory) { for (int i = 0; i < 3; ++i) { const float qx = a + float(i) * w / 3 + 4, qw = w / 3 - 8; const int seed = at == MmAnew ? i * 5 + 9 : 9; float py = y; for (int q = 1; q <= 5; ++q) { const float qy = y - gyHome(seed, 0, at == MmOn ? i * 5 + q : q) * h / 2; smoothLine(c, qx + float(q - 1) * qw / 5, py, qx + float(q) * qw / 5, qy, 3, col); py = qy; } if (at == MmOn && i < 2) smoothLine(c, qx + qw, py, qx + qw + 8, y, 3, dimmed(col, .6f)); } return; }
  if (k == GyKind) { float px = 0, py = 0; for (int i = 0; i <= 20; ++i) { const float u = float(i) / 20, m = at == GkOff ? .6f : at == GkLow ? (u < .5f ? .6f + .4f * std::exp(-90 * (u - .45f) * (u - .45f)) : std::max(0.f, 1 - (u - .47f) * 3)) : at == GkBand ? std::exp(-30 * (u - .5f) * (u - .5f)) : (u > .5f ? .6f + .4f * std::exp(-90 * (u - .55f) * (u - .55f)) : std::max(0.f, 1 - (.53f - u) * 3)), qx = a + u * w, qy = b + h - 2 - std::min(m, 1.f) * (h - 4); if (i) smoothLine(c, px, py, qx, qy, 3, col); px = qx; py = qy; } return; }
  if (k == GyPulse) { const int n = at == 1 ? 32 : at == 2 ? 16 : at == 3 ? 8 : 0; if (!n) smoothLine(c, a, y, a + w, y, 3, col); for (int i = 0; i < n; ++i) smoothBox(c, a + float(i) * w / float(n), b, 3, h, 1, i % (n / 4) ? dimmed(col, .5f) : col); return; }
  for (int n = 0; n < 2; ++n) if (k == gyMotion(n, GmShape)) { curve(c, at, a, b, w, h, 2, 1, 3, col); return; }
}
void dial(Canvas &c, const VaultParam &q, float v, float x, float y, float r, uint32_t col) {   // a knob in a ring of lights
  constexpr int Dots = 21; const bool both = q.unit == VuBipolar || q.unit == VuSemis || q.unit == VuCents; const auto turn = [](float t) { return (225 - 270 * t) * Pi / 180; };
  for (int k = 0; k < Dots; ++k) { const float t = float(k) / (Dots - 1), a = turn(t); const bool on = both ? (t >= std::min(v, .5f) - .02f && t <= std::max(v, .5f) + .02f) : t <= v + .001f && v > .004f; smoothDisc(c, x + std::cos(a) * r, y - std::sin(a) * r, on ? 3.2f : 2, on ? col : Rule); } const float a = turn(v), k = r - 9; smoothDisc(c, x, y, k, 0x1a1e24); smoothLine(c, x + std::cos(a) * k * .35f, y - std::sin(a) * k * .35f, x + std::cos(a) * k * .9f, y - std::sin(a) * k * .9f, 4, col);
}
void control(Canvas &c, const VaultState &g, int k) {
  const auto &q = M().param[k]; float x, y; M().place(k, x, y); const int s = q.section, i = k - M().section[s].first; const bool on = g.at == k, off = dead(g.patch, k), tall = !(s < GyStrands && i < 4); float w = 138, h = 156; if (!tall) { w = 172; h = 74; } else if (s == GyInFields) { w = i == 12 ? 420.f : 140.f; h = i == 12 ? 104.f : 126.f; } else if (s == GyInVoice) w = 244; else if (s == GyInBody) w = 194; else if (s == GyInMotion) { w = i < 8 ? 244.f : 162.f; h = i < 8 ? 138.f : 156.f; }
  const uint32_t hue = s < GyStrands ? Hue[s] : s == GyInFields && i < 12 ? Hue[i / 3] : Print, col = off ? Dead : blend(hue, VaultAccent, g.lit[size_t(k)]); if (on) { smoothBox(c, x - w / 2, y - h / 2, w, h, 8, 0x14202b); smoothFrame(c, x - w / 2, y - h / 2, w, h, 8, 4, VaultAccent); } const std::string value = vaultValueText(g.patch, k); const float v = g.patch.v[size_t(k)];
  if (!tall) { dial(c, q, v, x - 48, y, 27, col); text(c, x - 12, y - 8, 92, q.label, 20, off ? Dead : on ? VaultAccent : Dim); text(c, x - 12, y + 21, 92, value, 25, off ? Dead : Print); }
  else {
    const float top = y - h / 2, foot = y + h / 2; centre(c, x, top + 24, w - 12, q.label, 21, off ? Dead : on ? VaultAccent : Dim); centre(c, x, foot - 12, w - 12, value, 27, off ? Dead : Print); const float mid = (top + 32 + foot - 38) / 2, room = foot - top - 78; const bool target = k == GyTouchTo || k == GyWheelTo || k == gyMotion(0, GmTo) || k == gyMotion(1, GmTo);
    if (!q.steps) dial(c, q, v, x, mid + 2, std::min(38.f, room * .52f), col); else if (target) { const int n = q.steps, now = place(g.patch, k); for (int t = 0; t < n; ++t) smoothBox(c, x - 60 + float(t) * 120 / float(n), mid - (t == now ? 16.f : 5.f), 11, t == now ? 32.f : 10.f, 3, t == now ? col : Rule); } else picture(c, g, k, x, mid, std::min(w - 28, i == 12 && s == GyInFields ? 330.f : 104.f), room * .82f, col);
  }
  for (auto &t : g.patch.stick) if (t.param == k) smoothDisc(c, x + w / 2 - 13, y - h / 2 + 13, 5, Bone);
}
void panel(Canvas &c, const Editor &, VaultState &g) {
  smoothBox(c, 0, 46, Wide, High - 46, 0, Face); g.at = std::clamp(g.at, 0, M().params - 1); const int d = M().param[g.at].section;
  if (d < GyStrands) strandPicture(c, g, d); else if (d == GyInFields) fieldsPicture(c, g); else if (d == GyInVoice) { window(c, 12, 56, 1000, 314); smoothLine(c, 30, 213, 994, 213, 1, Rule); allStrands(c, g, 30, 78, 964, 270, 1); } else if (d == GyInBody) bodyPicture(c, g); else motionPicture(c, g);
  const auto &s = M().section[d]; for (int k = s.first; k < s.first + s.count; ++k) if (k != g.at) control(c, g, k); control(c, g, g.at);
  static const char *const names[GySections] = {"A", "B", "C", "D", "FIELDS", "VOICE", "BODY", "MOTION"}; for (int k = 0; k < GySections; ++k) { const float x = 12 + float(k) * 125.4f, w = 121; const bool on = k == d, there = k >= GyStrands || g.patch.v[size_t(gy(k, GyLevel))] >= .01f; const uint32_t hue = k < GyStrands ? Hue[k] : Print; smoothBox(c, x, 714, w, 44, 6, on ? 0x223140 : 0x101317); if (on) smoothFrame(c, x, 714, w, 44, 6, 3, VaultAccent); centre(c, x + w / 2, 746, w - 12, names[k], 28, there ? hue : dimmed(hue, .3f)); }
}
void portrait(Canvas &c, float x, float y, float w, float h) {   // four waves between their barriers
  static KeptCanvas card; if (card.c.w != int(w)) {
    Canvas t{int(w), int(h)}; t.rect(0, 0, t.w, t.h, 0x000000); smoothBox(t, 0, 0, w, h, 8, Face); static constexpr int shape[] = {17, 12, 29, 9}, count[] = {13, 9, 17, 7}; VaultPatch p; vaultRecall(p, VmGendyn, 0);
    for (int s = 3; s >= 0; --s) { p.v[size_t(gy(s, GyShape))] = vaultAt(M().param[gy(s, GyShape)], shape[s]); p.v[size_t(gy(s, GyPoints))] = float(count[s] - 2) / (GyMost - 2); p.v[size_t(gy(s, GySpread))] = .45f; p.v[size_t(gy(s, GyWalls))] = .14f; p.v[size_t(gy(s, GyTurn))] = vaultAt(M().param[gy(s, GyTurn)], TnWhole); const auto q = wave(p, s, nullptr); const float up = (h - 60) / 2, mid = h / 2; if (!s) for (int k = 0; k <= q.points; ++k) { const float px = 24 + q.x[size_t(k)] * (w - 48), a = mid - q.hi[size_t(k)] * up, b = mid - q.lo[size_t(k)] * up; smoothBox(t, px - 13, a, 26, b - a, 3, 0x1c1f23); smoothBox(t, px - 13, a - 2, 26, 4, 2, Dim); smoothBox(t, px - 13, b - 2, 26, 4, 2, Dim); } trace(t, q, JnLine, 24, 30, w - 48, h - 60, s ? 3.f : 5.f, s ? dimmed(Hue[s], .6f) : Hue[0]); if (!s) for (int k = 0; k <= q.points; ++k) smoothDisc(t, 24 + q.x[size_t(k)] * (w - 48), mid - q.y[size_t(k)] * up, 8, Hue[0]); }
    card.c = std::move(t);
  }
  for (int j = 0; j < card.c.h; ++j) std::memcpy(&c.pixels[size_t(int(y) + j) * Wide + size_t(x)], &card.c.pixels[size_t(j) * size_t(card.c.w)], size_t(card.c.w) * 4);
}
void thumb(Canvas &c, const VaultPatch &p, float x, float y, float w, float h) {   // where its strands begin
  for (int s = GyStrands - 1; s >= 0; --s) if (p.v[size_t(gy(s, GyLevel))] >= .01f) trace(c, wave(p, s, nullptr), JnLine, x + 2, y + 2, w - 4, h - 4, 2, Hue[s]);
}
} // namespace
const VaultLook vaultGendynLook = {panel, portrait, thumb};
} // namespace amalthea
