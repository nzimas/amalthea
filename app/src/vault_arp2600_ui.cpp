// SPDX-License-Identifier: GPL-3.0-or-later
// The ARP 2600's panel after ARP's own drawing, in the black of its last years: every slider, jack and box at its place, the
// keyboard's controls where the left speaker was. Its cables hang over it. Wider than the screen: it slides under the cursor.
#include "vault_arp2600.hpp"
#include "kept_canvas.hpp"
#include "vault_ui.hpp"
#include <cstring>
namespace amalthea {
using namespace vault_look;
namespace {
constexpr int Length = 2560, Top = 46;
constexpr uint32_t Face = 0x131416, Edge = 0x63676c, Print = 0xe6e4de, Orange = 0xf08a3c, Slot = 0x020202;
constexpr float X(float u) { return 10 + 2.54f * u; }
constexpr float Y(float u) { return 50 + 1.36f * u; }
struct At { float x, y, half; bool across; };   // its middle and half its way, in pixels
At where(int k) { const auto &s = arpSpot(k); return {X(s.x), Y(s.y), s.across ? s.length * 1.27f : s.length * .68f, s.across != 0}; }
const VaultMachine &M() { return vaultArp2600(); }
void wave(Canvas &c, float x, float y, int kind, uint32_t col, float s = 1) {   // saw, square, triangle, sine, pulse
  const float w = 11 * s, h = 6 * s, t = 2; auto l = [&](float a, float b, float d, float e) { smoothLine(c, x + a * w, y + b * h, x + d * w, y + e * h, t, col); };
  switch (kind) {
    case 1: l(-1, 1, 0, -1); l(0, -1, 0, 1); l(0, 1, 1, -1); l(1, -1, 1, 1); break; case 2: l(-1, 1, -1, -1); l(-1, -1, 0, -1); l(0, -1, 0, 1); l(0, 1, 1, 1); l(1, 1, 1, -1); break; case 3: l(-1, 1, -.5f, -1); l(-.5f, -1, 0, 1); l(0, 1, .5f, -1); l(.5f, -1, 1, 1); break;
    case 4: { float px = -1, py = 0; for (int i = 1; i <= 14; ++i) { const float q = -1 + float(i) / 7, r = -std::sin(float(i) / 14 * 2 * Pi); l(px, py, q, r); px = q; py = r; } break; } case 5: l(-1, 1, -.75f, 1); l(-.75f, 1, -.75f, -1); l(-.75f, -1, -.35f, -1); l(-.35f, -1, -.35f, 1); l(-.35f, 1, .35f, 1); l(.35f, 1, .35f, -1); l(.35f, -1, .75f, -1); l(.75f, -1, .75f, 1); l(.75f, 1, 1, 1); break; default: break; }
}
void socket(Canvas &c, float x, float y, float r = 13) { smoothDisc(c, x, y, r, 0x8b9095); smoothDisc(c, x, y, r - 2.5f, 0x3a3e42); smoothDisc(c, x, y, r - 5.5f, 0x000000); }
void box(Canvas &c, float u0, float v0, float u1, float v1, std::initializer_list<const char *> lines, float size = 18) {
  const float x = X(u0), y = Y(v0), w = X(u1) - x, h = Y(v1) - y; smoothBox(c, x, y, w, h, 3, 0x0a0b0c); smoothFrame(c, x, y, w, h, 3, 2, Print); const float step = size + 1, n = float(lines.size()); float b = y + h / 2 - step * n / 2 + size * .84f; for (auto *s : lines) { centre(c, x + w / 2, b, w - 8, s, size, Print); b += step; }
}
void line(Canvas &c, float u0, float v0, float u1, float v1, uint32_t col = 0x787c82) { smoothLine(c, X(u0), Y(v0), X(u1), Y(v1), 1.6f, col); }
void arrow(Canvas &c, float u0, float v0, float u1, float v1) { line(c, u0, v0, u1, v1); const float a = std::atan2(Y(v1) - Y(v0), X(u1) - X(u0)); for (float d : {2.6f, -2.6f}) smoothLine(c, X(u1), Y(v1), X(u1) + std::cos(a + d) * 8, Y(v1) + std::sin(a + d) * 8, 1.6f, 0x787c82); }
void bracket(Canvas &c, int n0, int n1, const char *s) { const float a = X(13.5f + 26.1f * float(n0)), b = X(13.5f + 26.1f * float(n1)), y = Y(277), w = smoothWidth(s, 16), m = (a + b) / 2; if (b - a > w + 20) { smoothLine(c, a, y, m - w / 2 - 6, y, 1.6f, Edge); smoothLine(c, m + w / 2 + 6, y, b, y, 1.6f, Edge); smoothLine(c, a, y, a, y + 7, 1.6f, Edge); smoothLine(c, b, y, b, y + 7, 1.6f, Edge); } centre(c, m, y + 6, b - a + 60, s, 16, Orange); }
const Canvas &still() {
  static KeptCanvas drawn; const Canvas &face = drawn.of([] {
    const auto &m = M(); Canvas c(Length, High); c.rect(0, 0, Length, High, 0x000000); smoothBox(c, 2, Top + 2, Length - 4, 674, 8, Face); smoothFrame(c, 5, Top + 5, Length - 10, 668, 6, 1.6f, 0x3a3d41); smoothBox(c, 2, 724, Length - 4, 44, 6, Face);
    for (float u : {130.f, 235.f, 365.f, 468.f, 680.f, 786.f, 891.f}) smoothLine(c, X(u), Y(4), X(u), Y(343), 1.6f, 0x50545a); for (float u : {286.f, 366.f, 573.f, 669.f, 721.f, 768.f}) smoothLine(c, X(u), Y(351), X(u), Y(484), 1.6f, 0x50545a); smoothLine(c, X(0) + 4, Y(347), X(1000) - 4, Y(347), 1.6f, 0x50545a);
    // the signal's ways, as printed
    auto col = [](int n) { return 13.5f + 26.1f * float(n); };
    arrow(c, 19, 40, 52, 40); arrow(c, 66, 54, 66, 73); arrow(c, 94, 84, 112, 84); arrow(c, col(0), 190, col(0), 149); arrow(c, 39.6f, 149, 39.6f, 215); line(c, col(2), 190, 70, 149); line(c, col(4), 190, 94, 149); arrow(c, 104, 136, 111, 136);
    struct V { float u0, u1, a, b; int first; }; for (const V &v : {V{149, 197, 222, 222, 5}, V{249, 298, 325, 352, 9}, V{383, 432, 456, 456, 14}}) { for (int k = 1; k < 4; ++k) line(c, col(v.first + k), 190, v.u0 + (v.u1 - v.u0) * (.2f + .22f * float(k)), 152); arrow(c, v.u1, 127, v.a - 7, 115); arrow(c, v.u1, 141, v.a - 7, 154); }
    line(c, col(13), 190, 345, 170); for (int k = 0; k < 5; ++k) line(c, col(18 + k), 190, 572, 121 + 5 * float(k)); for (int k = 0; k < 2; ++k) line(c, col(24 + k), 190, 636 + 8 * float(k), 151); arrow(c, 648, 133, 660, 133); arrow(c, 755, 133, 764, 133); arrow(c, 745, 209, 745, 204); for (int k = 0; k < 4; ++k) line(c, col(30 + k), 190, 815 + 13 * float(k), 151); arrow(c, 861, 133, 869, 133);
    line(c, col(34), 190, 910, 124); line(c, col(35), 190, 925, 124); line(c, 917, 106, 935, 90); arrow(c, 943, 78, 943, 60); line(c, 907, 52, 907, 78); line(c, 979, 52, 979, 78); arrow(c, 909, 46, 917, 31); arrow(c, 977, 46, 972, 31); line(c, 956, 184, 960, 215); line(c, 982, 184, 978, 215); line(c, col(36), 290, 958, 241);
    // the boxes
    box(c, 40, 74, 94, 94, {"PREAMPLIFIER"}); box(c, 4, 125, 49, 147, {"ENVELOPE", "FOLLOWER"}, 15); box(c, 58, 125, 104, 147, {"RING", "MODULATOR"}, 15);
    box(c, 149, 119, 197, 150, {"VOLTAGE", "CONTROLLED", "OSCILLATOR"}, 12); box(c, 249, 119, 298, 150, {"VOLTAGE", "CONTROLLED", "OSCILLATOR"}, 12); box(c, 383, 119, 432, 150, {"VOLTAGE", "CONTROLLED", "OSCILLATOR"}, 12); for (auto &[u, s] : {std::pair{173.f, "VCO 1"}, {273.f, "VCO 2"}, {407.f, "VCO 3"}}) centre(c, X(u), Y(113), 110, s, 25, Orange);
    box(c, 573, 118, 648, 149, {"VOLTAGE CONTROLLED", "FILTER / RESONATOR"}, 17); centre(c, X(610), Y(113), 120, "VCF", 25, Orange); box(c, 686, 118, 755, 149, {"ATTACK DECAY", "SUSTAIN RELEASE"}, 17); box(c, 706, 210, 758, 234, {"ATTACK", "RELEASE"}, 16); box(c, 806, 117, 861, 149, {"VOLTAGE", "CONTROLLED", "AMPLIFIER"}, 12); centre(c, X(833), Y(112), 120, "VCA", 25, Orange); box(c, 900, 107, 935, 122, {"MIXER"}, 17); box(c, 948, 215, 992, 240, {"REVERBERATOR"}, 15);
    bracket(c, 5, 8, "FM CONTROL"); bracket(c, 9, 12, "FM CONTROL"); centre(c, X(col(13)), Y(281), 60, "PWM", 16, Orange); bracket(c, 14, 17, "FM CONTROL"); bracket(c, 18, 22, "AUDIO"); bracket(c, 23, 25, "CONTROL"); bracket(c, 30, 31, "AUDIO"); centre(c, X(col(32)), Y(281), 62, "LINEAR", 15, Orange); centre(c, X(col(33)), Y(281), 62, "EXP", 15, Orange); bracket(c, 34, 35, "AUDIO");
    // the lower half
    auto head = [&](float u, const char *s) { centre(c, X(u), Y(357), 320, s, 17, Orange); }; head(180, "KEYBOARD"); head(325, "NOISE"); head(455, "VOLTAGE PROCESSORS"); head(632, "SAMPLE & HOLD"); head(695, "SWITCH"); head(745, "OUT");
    for (float v : {368.f, 395.f, 422.f, 449.f}) line(c, 389, v, 424, v); line(c, 484, 368, 553, 368); line(c, 484, 395, 520, 395); line(c, 520, 395, 520, 368); line(c, 533, 363, 533, 377); arrow(c, 484, 422, 553, 420); arrow(c, 484, 449, 553, 449); text(c, X(508), Y(440), 80, "INVERT", 13, Print); text(c, X(508), Y(464), 60, "LAG", 15, Print); text(c, X(505), Y(390), 60, "", 13, Print);
    line(c, 690, 374, 696, 408); line(c, 690, 444, 696, 408); smoothFrame(c, X(696) - 8, Y(408) - 8, 16, 16, 8, 2, Edge);
    for (int a = 0; a < 15; ++a) for (int b = 0; b < 8; ++b) if (b < 2 || b > 5) smoothDisc(c, X(786 + 14 * float(a)), Y(364 + 14.5f * float(b)), 8, 0x050505); smoothBox(c, X(786) - 8, Y(398), 104, 50, 4, Orange); centre(c, X(786) + 44, Y(398) + 38, 92, "ARP", 38, 0x0b0b0c); text(c, X(786) + 112, Y(398) + 40, 420, "MODEL 2600 SYNTHESIZER", 34, Print);
    for (int s = 0; s < m.sources; ++s) {   // the outputs
      const auto &o = m.source[s]; socket(c, o.x, o.y); smoothRing(c, o.x, o.y, 15, 1.6f, dimmed(o.colour, .8f)); const int w = arpWave(s); const bool keys = s >= AsKbd && s <= AsPressure, vco = s >= As1Saw && s <= As3Pulse;
      if (keys || s == AsPlug) { if (w) { wave(c, o.x + 32, o.y, w, Print, .9f); } else text(c, o.x + 18, o.y + 5, 42, s == AsKbd ? "KBD" : arpBrief(s), 14, Print); continue; }
      if (vco) { wave(c, o.x, o.y - 24, w, Print, .9f); continue; } const bool side = s == AsClock || s == AsSh || s == AsInv1 || s == AsInv2 || s == AsLag || s >= AsSwA; if (s == AsLag || s == AsInv1 || s == AsInv2) continue; if (s >= AsSwA) { if (s < AsPlug) text(c, o.x + 17, o.y + 6, 20, s == AsSwA ? "A" : s == AsSwB ? "B" : "C", 17, Print); continue; }
      if (s == AsLeft) { ending(c, o.x - 18, o.y + 5, 60, "L OUT", 14, Print); continue; } if (s == AsRight) { text(c, o.x + 18, o.y + 5, 56, "R OUT", 14, Print); continue; } if (s == AsAr) { centre(c, o.x, o.y - 20, 76, "OUTPUT", 14, Print); continue; }
      if (side) { text(c, o.x + 18, o.y + 5, 60, s == AsClock ? "CLOCK" : "S/H OUT", 13, Print); continue; } centre(c, o.x, o.y + 30, 76, s == AsNoise ? "OUT" : s == AsGate ? "GATE" : s == AsTrig ? "TRIG" : "OUTPUT", 14, Print);
    }
    for (int k = 0; k < m.params; ++k) {
      const auto &q = m.param[k]; const auto a = where(k); const float y0 = a.y - a.half, y1 = a.y + a.half;
      if (q.control == VcJack) {
        socket(c, a.x, a.y); const bool row = arpSpot(k).y == 297; if (!row) { if (q.label[0] && k != ArShJ) { if (k >= ArVp2 && k <= ArLagJ) centre(c, a.x - 25, a.y + 6, 20, q.label, 17, Print); else if (arpSpot(k).y == 84) text(c, a.x + 17, a.y + 5, k == ArRightJ ? 36 : 56, q.label, 13, Print); else centre(c, a.x, a.y + 29, 70, q.label, 14, Print); } else if (k == ArShJ) text(c, a.x + 18, a.y + 5, 60, "IN", 14, Print); continue; }
        if (k == ArGateJ) { } const int n = arpNormal(k); const float by = Y(323); smoothLine(c, a.x, a.y + 14, a.x, by, 1.6f, 0x787c82); smoothBox(c, a.x - 31, by, 62, 24, 2, 0x0a0b0c); smoothFrame(c, a.x - 31, by, 62, 24, 2, 1.6f, 0x9a9c9e); const int w = arpWave(n); const std::string s = arpBrief(n); if (w && n < ArpSources && n != AsClock) { const std::string d = s.substr(s.size() - 1); text(c, a.x - 27, by + 18, 12, d, 18, Print); wave(c, a.x + 8, by + 12, w, Print); } else centre(c, a.x, by + 18, 56, s, 15, Print); continue;
      }
      if (q.control == VcKnob) { for (int i = 0; i <= 10; ++i) { const float t = (-.75f + .15f * float(i)) * Pi; smoothLine(c, a.x + std::sin(t) * 27, a.y - std::cos(t) * 27, a.x + std::sin(t) * 33, a.y - std::cos(t) * 33, 2, Edge); } text(c, a.x + 34, a.y - 22, 60, q.label, 15, Print); continue; }
      if (q.control == VcSwitch) {
        smoothBox(c, a.x - 13, y0 - 3, 26, y1 - y0 + 6, 4, 0x000000); smoothFrame(c, a.x - 13, y0 - 3, 26, y1 - y0 + 6, 4, 1.6f, Edge); if (k >= ArPorta) centre(c, a.x, Y(464), 50, q.label, 14, Print); else if (k == ArManual) ending(c, a.x - 18, a.y + 5, 60, "START", 13, Print); else if (k == ArPreRange) centre(c, a.x, y0 - 8, 70, q.label, 14, Print);
        if (k == Ar1Range || k == Ar2Range || k == Ar3Range) { centre(c, a.x, y0 - 9, 60, "AUDIO", 14, Print); centre(c, a.x, y1 + 17, 60, "L F", 14, Print); } else if (k == ArRingMode) { centre(c, a.x, y0 - 9, 60, "AUDIO", 14, Print); centre(c, a.x, y1 + 17, 60, "D C", 14, Print); } else if (k == ArType) { ending(c, a.x - 18, y0 + 14, 50, "4012", 15, Print); ending(c, a.x - 18, y1 - 2, 50, "4072", 15, Print); } else if (k == ArGateFrom) { text(c, a.x + 18, y0 + 11, 56, "KBD", 14, Print); text(c, a.x + 18, y1 + 2, 56, "S/H", 14, Print); } continue;
      }
      if (a.across) {
        smoothBox(c, a.x - a.half - 6, a.y - 4, a.half * 2 + 12, 8, 4, Slot); const bool two = q.unit == VuBipolar || k == Ar2Pw || k == Ar3Pw; const int marks = k == Ar1Freq || k == Ar2Freq || k == Ar3Freq || k == ArCut ? 4 : two ? 3 : 0; for (int i = 0; i < marks; ++i) { const float x = a.x - a.half + 2 * a.half * float(i) / float(marks - 1); smoothLine(c, x, a.y - 15, x, a.y - 8, 2, Edge); }
        if (marks == 4) { static const char *const hz[] = {"10", "100", "1K", "10K"}; for (int i = 0; i < 4; ++i) centre(c, a.x - a.half + 2 * a.half * float(i) / 3, a.y - 18, 44, hz[i], 13, Print); } else if (k >= ArVp2 && k <= ArLag) { } else if (k == ArGain) centre(c, a.x, a.y + 38, 180, q.label, 15, Print); else if (k == ArPan) centre(c, a.x, a.y - 22, 60, "PAN", 14, Print); else ending(c, a.x - a.half - 12, a.y + 5, k < ArCut ? 44 : 84, q.label, 14, Print); continue;
      }
      for (int i = 0; i < 5; ++i) { const float y = y0 + (y1 - y0) * float(i) / 4; smoothLine(c, a.x - 19, y, a.x - 12, y, 1.6f, Edge); smoothLine(c, a.x + 12, y, a.x + 19, y, 1.6f, Edge); } smoothBox(c, a.x - 4, y0 - 6, 8, y1 - y0 + 12, 4, Slot);
      if (!q.label[0]) continue; const bool low = arpSpot(k).y == 410; centre(c, a.x, low ? Y(464) : k == ArArA || k == ArArR ? y1 + 22 : y0 - 15, low && k <= ArVibJ && k >= ArPorta ? 46 : 64, q.label, k == ArA || k == ArD || k == ArS || k == ArR ? 13 : 15, Print);
    }
    return c;
  });
  return face;
}
void cap(Canvas &c, const At &a, float v, uint32_t col, float glow) {
  const float x = a.across ? a.x - a.half + 2 * a.half * v : a.x, y = a.across ? a.y : a.y + a.half - 2 * a.half * v, w = a.across ? 11 : 15, h = a.across ? 14 : 10;
  if (glow > 0) smoothBox(c, x - w - 5, y - h - 5, 2 * w + 10, 2 * h + 10, 7, blend(0x101214, VaultAccent, glow)); smoothBox(c, x - w, y - h + 3, 2 * w, 2 * h, 3, 0x000000); smoothBox(c, x - w, y - h, 2 * w, 2 * h, 3, 0x2c2f33); smoothFrame(c, x - w, y - h, 2 * w, 2 * h, 3, 1.6f, 0x55595e); if (a.across) smoothBox(c, x - 2.5f, y - h + 2, 5, 2 * h - 4, 2, col); else smoothBox(c, x - w + 2, y - 2.5f, 2 * w - 4, 5, 2, col);
}
void live(Canvas &c, const VaultPatch &p, int k, float sx, float glow) {
  const auto &q = M().param[k]; auto a = where(k); a.x -= sx; if (a.x < -120 || a.x > Wide + 120) return; const float v = p.v[size_t(k)];
  if (q.control == VcJack) { if (glow > 0) smoothRing(c, a.x, a.y, 18, 4, blend(0x101214, VaultAccent, glow)); return; }
  if (q.control == VcKnob) { const float t = (-.75f + 1.5f * v) * Pi; if (glow > 0) smoothDisc(c, a.x, a.y, 28, blend(0x101214, VaultAccent, glow)); smoothDisc(c, a.x, a.y + 2, 23, 0x000000); smoothDisc(c, a.x, a.y, 22, 0x2c2f33); smoothDisc(c, a.x, a.y, 16, 0x3c4045); smoothLine(c, a.x + std::sin(t) * 5, a.y - std::cos(t) * 5, a.x + std::sin(t) * 20, a.y - std::cos(t) * 20, 4, Print); return; }
  if (q.control == VcSwitch) { const int at = vaultPlace(q, v), n = q.steps; const float h = 2 * a.half / float(n), y = a.y - a.half + h * float(at); if (glow > 0) smoothFrame(c, a.x - 17, a.y - a.half - 7, 34, a.half * 2 + 14, 6, 4, blend(0x101214, VaultAccent, glow)); smoothBox(c, a.x - 10, y, 20, h, 3, k == ArManual ? (at ? 0xff5a3c : 0x7c2a22) : 0xc9c7c1); smoothLine(c, a.x - 6, y + h / 2, a.x + 6, y + h / 2, 2, 0x202226); return; }
  cap(c, a, v, q.colour, glow);
}
// A cable: it hangs between its two plugs, lower the further they are apart; each output has its colour.
void cable(Canvas &c, float x0, float y0, float x1, float y1, uint32_t col, bool near, float sag = 1) {
  const float far = std::hypot(x1 - x0, y1 - y0), drop = (26 + far * .16f) * sag, lo = std::min(x0, x1), hi = std::max(x0, x1); if (hi < -20 || lo > Wide + 20) return; const int n = std::clamp(int(far / 14), 8, 60); float px = x0, py = y0; const uint32_t body = near ? col : dimmed(col, .78f);
  for (int pass = 0; pass < 2; ++pass) { px = x0; py = y0; for (int i = 1; i <= n; ++i) { const float t = float(i) / float(n), x = x0 + (x1 - x0) * t, y = std::min(y0 + (y1 - y0) * t + 4 * drop * t * (1 - t), 720.f); if (std::max(x, px) > -12 && std::min(x, px) < Wide + 12) smoothLine(c, px, py, x, y, pass ? (near ? 6.f : 4.5f) : (near ? 10.f : 8.f), pass ? body : 0x08090a); px = x; py = y; } }
  for (auto &[x, y] : {std::pair{x0, y0}, {x1, y1}}) if (x > -20 && x < Wide + 20) { smoothDisc(c, x, y, 11, 0x08090a); smoothDisc(c, x, y, 9, body); smoothDisc(c, x, y, 4, 0x1c1e21); }
}
void cables(Canvas &c, const VaultState &g, float sx) {
  const auto &m = M(); const float *v = g.patch.v.data(); for (int pass = 0; pass < 2; ++pass) for (int k = 0; k < m.params; ++k) { if (m.param[k].control != VcJack) continue; const bool near = k == g.at; if (near != (pass == 1) || g.cable == k) continue; const int s = arpPlug(v, k); if (s < 0) continue; const auto a = where(k); const auto &o = m.source[s]; if (s == AsPlug) { smoothDisc(c, a.x - sx, a.y, 11, 0x08090a); smoothDisc(c, a.x - sx, a.y, 9, 0x8a9098); smoothLine(c, a.x - sx - 4, a.y - 4, a.x - sx + 4, a.y + 4, 2, 0x1c1e21); continue; } cable(c, o.x - sx, o.y, a.x - sx, a.y, o.colour, near); }
}
void frame(Canvas &c, int k, float sx) {
  auto a = where(k); a.x -= sx; const auto &q = M().param[k]; if (q.control == VcJack) { smoothRing(c, a.x, a.y, 20, 4, VaultAccent); return; } if (q.control == VcKnob) { smoothRing(c, a.x, a.y, 38, 4, VaultAccent); return; }
  if (q.control == VcSwitch) { smoothFrame(c, a.x - 21, a.y - a.half - 11, 42, 2 * a.half + 22, 7, 4, VaultAccent); return; } if (a.across) smoothFrame(c, a.x - a.half - 18, a.y - 20, 2 * a.half + 36, 40, 8, 4, VaultAccent); else smoothFrame(c, a.x - 23, a.y - a.half - 16, 46, 2 * a.half + 32, 8, 4, VaultAccent);
}
void strip(Canvas &c, const VaultState &g) {   // what sounds, the bend, the touch, and the patch's cables counted
  const auto &v = g.view; for (int k = 0; k < 2; ++k) { const float l = std::sqrt(std::clamp(v.voice[size_t(k)], 0.f, 1.f)); smoothBox(c, 18 + float(k) * 62, 729, 56, 32, 4, blend(0x0a0c0e, VaultAccent, l)); if (l > .05f && v.note[size_t(k)] >= 0) centre(c, 46 + float(k) * 62, 753, 50, noteName(v.note[size_t(k)]), 24, l > .6f ? 0x0b0d11 : Bone); }
  centre(c, 400, 757, 300, "ARP 2600", 32, Print); smoothBox(c, 660, 737, 340, 16, 8, 0x050505); const float bend = std::clamp(v.bend, -1.f, 1.f); smoothLine(c, 830, 733, 830, 757, 2, Edge); if (std::fabs(bend) > .004f) smoothBox(c, std::min(830.f, 830 + bend * 163), 739, std::fabs(bend * 163), 12, 4, VaultAccent); smoothDisc(c, 830 + bend * 163, 745, 9, Bone); const float press = v.touch; smoothBox(c, 1008, 728, 8, 34, 3, 0x050505); if (press > .01f) smoothBox(c, 1008, 728 + 34 * (1 - press), 8, 34 * press, 3, VaultAccent);
}
void panel(Canvas &c, const Editor &, VaultState &g) {
  const auto &face = still(); static float scroll = -1; static uint64_t whose = 0; const bool held = g.cable >= 0; const auto &o = M().source[std::clamp(g.cableAt, 0, int(ArpSources) - 1)]; const auto a = where(g.at); const float want = std::clamp((held ? o.x : a.x) - Wide / 2, 0.f, float(Length - Wide)); if (scroll < 0 || whose != g.born) { scroll = want; whose = g.born; }
  scroll += (want - scroll) * .45f; if (std::fabs(want - scroll) < 1.5f) scroll = want; const int sx = int(std::lround(scroll)); const float s = float(sx);
  for (int r = 0; r < High; ++r) std::memcpy(&c.pixels[size_t(r) * Wide], &face.pixels[size_t(r) * Length + size_t(sx)], Wide * 4);
  for (int k = 0; k < Arp2600Params; ++k) live(c, g.patch, k, s, g.lit[size_t(k)]);
  for (auto &t : g.patch.stick) { auto p = where(t.param); p.x -= s; if (p.x < -120 || p.x > Wide + 120) continue; if (M().param[t.param].control == VcKnob) { smoothRing(c, p.x, p.y, 30, 3, Bone); continue; } const float v = g.patch.v[size_t(t.param)], x = p.across ? p.x - p.half + 2 * p.half * v : p.x, y = p.across ? p.y : p.y + p.half - 2 * p.half * v; smoothFrame(c, x - (p.across ? 16 : 20), y - (p.across ? 19 : 15), p.across ? 32 : 40, p.across ? 38 : 30, 7, 3, Bone); }
  cables(c, g, s); if (held) { const uint32_t col = o.colour; if (g.cableAt != AsPlug) cable(c, o.x - s, o.y, a.x - s, a.y, col, true, 1.2f); smoothRing(c, o.x - s, o.y, 21, 4, VaultAccent); smoothRing(c, a.x - s, a.y, 18, 3, Bone); } else frame(c, g.at, s);
  strip(c, g);
}
void portrait(Canvas &c, float x, float y, float w, float h) {   // the whole of it with a patch on it, drawn once, made small
  static KeptCanvas card; Canvas &small = card.c; if (small.w != int(w)) {
    VaultState g; int r = 0; for (int k = 0; k < M().recipes; ++k) if (std::string(M().recipe[k].name) == "POLYRHYTHM ENGINE") r = k; vaultRecall(g.patch, VmArp2600, r); g.at = -1; const auto &face = still(); std::vector<uint32_t> all(size_t(Length) * High); Canvas part(Wide, High);
    for (int sx = 0; sx < Length; sx += Wide) { const int from = std::min(sx, Length - Wide); for (int q = 0; q < High; ++q) std::memcpy(&part.pixels[size_t(q) * Wide], &face.pixels[size_t(q) * Length + size_t(from)], Wide * 4); for (int k = 0; k < Arp2600Params; ++k) live(part, g.patch, k, float(from), 0); cables(part, g, float(from)); for (int q = 0; q < High; ++q) std::memcpy(&all[size_t(q) * Length + size_t(from)], &part.pixels[size_t(q) * Wide], Wide * 4); }
    small = Canvas(int(w), int(h)); const float ux = float(Length) / w, uy = float(724 - Top) / h; for (int j = 0; j < int(h); ++j) for (int i = 0; i < int(w); ++i) { float s[3]{}, n = 0; for (float v = 0; v < uy; v += 1) for (float u = 0; u < ux; u += 1) { const uint32_t q = all[std::min(size_t(High - 1), size_t(float(Top) + (float(j) * uy + v))) * Length + std::min(size_t(Length - 1), size_t(float(i) * ux + u))]; for (int b = 0; b < 3; ++b) s[b] += float(q >> (8 * b) & 255); n += 1; } small.pixels[size_t(j) * size_t(small.w) + size_t(i)] = 0xff000000u | uint32_t(s[2] / n) << 16 | uint32_t(s[1] / n) << 8 | uint32_t(s[0] / n); }
  }
  for (int j = 0; j < small.h; ++j) std::memcpy(&c.pixels[size_t(int(y) + j) * Wide + size_t(x)], &small.pixels[size_t(j) * size_t(small.w)], size_t(small.w) * 4);
}
void thumb(Canvas &c, const VaultPatch &p, float x, float y, float w, float h) {   // its sliders, and its cables over them
  const auto &m = M(); auto at = [&](float px, float py) { return std::pair{x + px / Length * w, y + (py - Top) / 680 * h}; }; for (int k = 0; k < Arp2600Params; ++k) { const auto &q = m.param[k]; if (q.control != VcLever) continue; const auto a = where(k); const float v = p.v[size_t(k)]; const auto [u, t] = at(a.across ? a.x - a.half + 2 * a.half * v : a.x, a.across ? a.y : a.y + a.half - 2 * a.half * v); c.rect(int(u) - 1, int(t) - 1, 3, 3, q.colour); }
  for (int k = 0; k < Arp2600Params; ++k) { if (m.param[k].control != VcJack) continue; const int s = arpPlug(p.v.data(), k); if (s < 0 || s == AsPlug) continue; const auto a = where(k); const auto [u0, v0] = at(m.source[s].x, m.source[s].y); const auto [u1, v1] = at(a.x, a.y); const float mx = (u0 + u1) / 2, my = std::min(y + h - 1, (v0 + v1) / 2 + 5); smoothLine(c, u0, v0, mx, my, 1.8f, m.source[s].colour); smoothLine(c, mx, my, u1, v1, 1.8f, m.source[s].colour); }
}
} // namespace
const VaultLook vaultArp2600Look = {panel, portrait, thumb};
} // namespace amalthea
