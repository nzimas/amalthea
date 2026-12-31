// SPDX-License-Identifier: GPL-3.0-or-later
// The CS-80's panel: all that is above its keys, in its own order and proportions, its left-hand panel brought up beside the
// rows. Wider than the screen: it slides under the cursor. What never moves is drawn once and kept; caps, lights, over it.
#include "vault_cs80.hpp"
#include "kept_canvas.hpp"
#include "vault_ui.hpp"
#include <cstring>
namespace amalthea {
using namespace vault_look;
namespace {
constexpr int Length = 2560, Top = 46;
constexpr uint32_t Face = 0x1b1d1c, Edge = 0x70747a, Mark = 0xc9ccd0, Slot = 0x030303;
constexpr float UpTop = 98, UpEnd = 204, DownTop = 308, DownEnd = 414, RowTop = 540, RowEnd = 650;
struct Track { float top, end; };
Track track(int k) { if (k >= CsPitch) return {RowTop, RowEnd}; float x, y; vaultCs80().place(k, x, y); return y < 200 ? Track{UpTop, UpEnd} : Track{DownTop, DownEnd}; }
bool rocker(int k) { const auto &q = vaultCs80().param[k]; return q.control == VcSwitch; }
bool knob(int k) { return vaultCs80().param[k].control == VcKnob; }
float tip(float v, const VaultParam &q, const Track &t) { const float u = q.steps ? float(vaultPlace(q, v)) / float(q.steps - 1) : v; return q.down ? t.top + (t.end - t.top) * u : t.end - (t.end - t.top) * u; }
void wave(Canvas &c, float x, float y, int kind, uint32_t col, float s = 1) {   // sine, square, saw down, saw up
  const float w = 13 * s, h = 8 * s, t = 2.4f; switch (kind) {
    case 0: { float px = x - w, py = y; for (int i = 1; i <= 16; ++i) { const float a = float(i) / 16, qx = x - w + 2 * w * a, qy = y - std::sin(a * 2 * Pi) * h; smoothLine(c, px, py, qx, qy, t, col); px = qx; py = qy; } break; }
    case 1: smoothLine(c, x - w, y + h, x - w, y - h, t, col); smoothLine(c, x - w, y - h, x, y - h, t, col); smoothLine(c, x, y - h, x, y + h, t, col); smoothLine(c, x, y + h, x + w, y + h, t, col); smoothLine(c, x + w, y + h, x + w, y - h, t, col); break;
    case 2: smoothLine(c, x - w, y + h, x - w, y - h, t, col); smoothLine(c, x - w, y - h, x, y + h, t, col); smoothLine(c, x, y + h, x, y - h, t, col); smoothLine(c, x, y - h, x + w, y + h, t, col); break;
    default: smoothLine(c, x - w, y + h, x, y - h, t, col); smoothLine(c, x, y - h, x, y + h, t, col); smoothLine(c, x, y + h, x + w, y - h, t, col); smoothLine(c, x + w, y - h, x + w, y + h, t, col); }
}
void bracket(Canvas &c, float x0, float x1, float y, const std::string &s, float size = 21) {   // a section's name on its line
  const float w = smoothWidth(s, size), mid = (x0 + x1) / 2; if (x1 - x0 > w + 36) { smoothLine(c, x0, y - 7, mid - w / 2 - 12, y - 7, 2, Edge); smoothLine(c, mid + w / 2 + 12, y - 7, x1, y - 7, 2, Edge); } centre(c, mid, y, x1 - x0, s, size, Mark);
}
constexpr float ToneX = 1124, ToneW = 51, ToneY = 538, ToneH = 60;
uint32_t toneColour(int row, int t) { static const uint32_t y = 0xd9bf2e, r = 0xb5202a, g = 0x0a7a62, w = 0xe8e6e2; static const uint32_t a[2][12] = {{y, y, r, w, y, y, y, w, y, g, g, w}, {y, y, r, r, y, y, y, w, y, g, g, w}}; return a[row][t]; }
const Canvas &still() {
  static KeptCanvas drawn; const Canvas &face = drawn.of([] {
    const auto &m = vaultCs80(); Canvas c(Length, High); c.rect(0, 0, Length, High, 0x000000);
    auto plate = [&](float x, float y, float w, float h) { smoothBox(c, x, y, w, h, 12, Face); smoothFrame(c, x + 4, y + 4, w - 8, h - 8, 9, 2, Edge); };
    plate(4, Top + 2, 596, 430); plate(606, Top + 2, Length - 610, 430); plate(4, Top + 436, Length - 8, 236); smoothBox(c, 4, 722, Length - 8, 46, 8, Face);
    // the rows' sections, named between them as on the instrument
    bracket(c, 624, 1026, 266, "VCO"); bracket(c, 1062, 1648, 266, "VCF"); bracket(c, 1690, 2144, 266, "VCA"); bracket(c, 2186, 2444, 266, "TOUCH RESPONSE");
    for (int r = 0; r < 2; ++r) { const float y = r ? 292.f : 82.f; text(c, 2214 - 16, y, 100, "INITIAL", 18, Mark); text(c, 2346 - 10, y, 100, "AFTER", 18, Mark); for (float x : {616.f, 2500.f}) text(c, x + (x > 1000 ? 14 : 4), r ? 366.f : 156.f, 40, r ? "II" : "I", 30, Mark); }
    bracket(c, 36, 320, 82, "SUSTAIN, GLIDE", 18); bracket(c, 360, 540, 82, "TREMOLO, CHORUS", 18); text(c, 44, 292, 180, "FOOT SWITCH", 18, Mark);
    bracket(c, 40, 280, 510, "PITCH"); bracket(c, 306, 596, 510, "RING MODULATOR"); bracket(c, 636, 936, 510, "SUB OSCILLATOR"); centre(c, 1032, 510, 130, "FEET", 21, Mark); bracket(c, ToneX, ToneX + 12 * ToneW, 510, "TONE SELECTOR"); bracket(c, 1764, 1932, 510, "MIX"); bracket(c, 1966, 2194, 510, "TOUCH"); bracket(c, 2224, 2446, 510, "KEYBOARD");
    text(c, 2226, 531, 110, "BRILLIANCE", 16, Mark); text(c, 2352, 531, 100, "LEVEL", 16, Mark);
    for (int r = 0; r < 2; ++r) text(c, ToneX - 24, ToneY + ToneH * float(r) + 42, 24, r ? "II" : "I", 26, Mark);
    for (int k = 0; k < m.params; ++k) {
      const auto &q = m.param[k]; if (q.control == VcButton) continue; float x, y; m.place(k, x, y); const auto t = track(k); const float base = k >= CsPitch ? 690.f : t.end + 33;
      if (q.label[0] == '~') { if (!std::strcmp(q.label, "~square")) wave(c, x, base - 7, 1, Mark); else if (!std::strcmp(q.label, "~saw")) wave(c, x, base - 7, 2, Mark); else wave(c, x, base - 7, 0, Mark); }
      else centre(c, x, base, k == CsWah || k == CsVolume ? 58 : 66, q.label, k >= CsRingAttack && k <= CsRingMod ? 17 : k >= CsDetune && k < CsVolume ? 19 : 21, Mark);
      if (knob(k)) { const float r = 32, cy = (t.top + t.end) / 2; for (int i = 0; i <= 10; ++i) { const float a = (-.75f + .15f * float(i)) * Pi; smoothLine(c, x + std::sin(a) * (r + 5), cy - std::cos(a) * (r + 5), x + std::sin(a) * (r + 11), cy - std::cos(a) * (r + 11), 2, Edge); } continue; }
      if (rocker(k)) { smoothBox(c, x - 18, t.top - 4, 36, t.end - t.top + 8, 5, 0x000000); smoothFrame(c, x - 18, t.top - 4, 36, t.end - t.top + 8, 5, 2, 0x3a3e42); continue; }
      const int marks = q.steps ? q.steps : q.unit == VuBipolar || k == CsDetune ? 3 : 6; for (int i = 0; i < marks; ++i) { const float yy = t.top + (t.end - t.top) * float(i) / float(marks - 1); const bool mid = marks == 3 && i == 1; smoothLine(c, x - (mid ? 28 : 24), yy, x - 14, yy, 2, mid ? Mark : Edge); smoothLine(c, x + 14, yy, x + (mid ? 28 : 24), yy, 2, mid ? Mark : Edge); }
      smoothBox(c, x - 4, t.top - 8, 8, t.end - t.top + 16, 4, Slot);
    }
    static const char *const feet[] = {"16", "8", "5 1/3", "4", "2 2/3", "2"}; for (int i = 0; i < 6; ++i) centre(c, 1032, RowTop + (RowEnd - RowTop) * float(i) / 5 + 6, 30, feet[i], 16, Mark);
    for (int i = 0; i < 4; ++i) wave(c, 690, RowTop + (RowEnd - RowTop) * float(i) / 5, i == 1 ? 2 : i == 2 ? 3 : i == 3 ? 1 : 0, Mark, .55f); text(c, 682, RowTop + (RowEnd - RowTop) * .8f + 5, 20, "N", 15, Mark); text(c, 682, RowEnd + 5, 20, "E", 15, Mark);
    return c;
  });
  return face;
}
void cap(Canvas &c, float x, float y, uint32_t col, float glow) {
  if (glow > 0) smoothBox(c, x - 21, y - 14, 42, 28, 8, blend(0x101214, VaultAccent, glow)); const bool black = col == 0x23262a; smoothBox(c, x - 16, y - 9 + 3, 32, 18, 4, 0x000000); smoothBox(c, x - 16, y - 10, 32, 19, 4, black ? 0x30343a : col); smoothBox(c, x - 14, y - 9, 28, 6, 3, blend(black ? 0x30343a : col, 0xffffff, black ? .16f : .35f)); smoothLine(c, x - 12, y, x + 12, y, 2, black ? 0xaab0b6 : dimmed(col, .45f));
}
void live(Canvas &c, const VaultPatch &p, int k, float sx, float glow) {
  const auto &m = vaultCs80(); const auto &q = m.param[k]; float x, y; m.place(k, x, y); x -= sx; const auto t = track(k); const float v = p.v[size_t(k)];
  if (q.control == VcButton) {
    const int row = k == CsTone2, on = vaultPlace(q, v); for (int i = 0; i < Cs80Tones; ++i) {
      const float bx = ToneX - sx + float(i) * ToneW, by = ToneY + float(row) * ToneH; if (bx > Wide || bx + ToneW < 0) continue; const uint32_t col = toneColour(row, i); const bool lit = i == on; smoothBox(c, bx + 1, by + 1, ToneW - 2, ToneH - 2, 4, lit ? blend(col, 0xffffff, .45f) : dimmed(col, .52f)); if (lit) smoothFrame(c, bx + 1, by + 1, ToneW - 2, ToneH - 2, 4, 3, 0xffffff);
      const uint32_t ink = lit || (col != 0xb5202a && col != 0x0a7a62) ? 0x08090a : 0xe8e6e2; const std::string n = cs80ToneName(row, i); static const char *const brief[2][12] = {{"STR", "STR", "BRS", "FLT", "E.P", "CLV", "HPS", "ORG", "GTR", "FNK", "FNK", "PNL"}, {"STR", "STR", "BRS", "BRS", "BASS", "CLV", "HPS", "ORG", "GTR", "FNK", "FNK", "PNL"}}; const char last = n.back(); const bool number = last >= '1' && last <= '9'; centre(c, bx + ToneW / 2, by + (number ? 26 : 36), ToneW - 8, brief[row][i], 20, ink); if (number) centre(c, bx + ToneW / 2, by + 50, ToneW, std::string(1, last), 22, ink);
    }
    return;
  }
  if (x < -60 || x > Wide + 60) return;
  if (q.control == VcKnob) { const float cy = (t.top + t.end) / 2, a = (-.75f + 1.5f * v) * Pi; if (glow > 0) smoothDisc(c, x, cy, 37, blend(0x101214, VaultAccent, glow)); smoothDisc(c, x, cy + 3, 32, 0x000000); smoothDisc(c, x, cy, 31, 0x24272b); smoothDisc(c, x, cy, 24, 0x34383d); smoothLine(c, x + std::sin(a) * 8, cy - std::cos(a) * 8, x + std::sin(a) * 27, cy - std::cos(a) * 27, 5, Bone); return; }
  if (q.control == VcSwitch) {
    const int at = vaultPlace(q, v); const float mid = (t.top + t.end) / 2; const bool lever = k == CsWah; const uint32_t up = lever ? 0x8a8a94 : 0x2b2f34; if (glow > 0) smoothFrame(c, x - 21, t.top - 7, 42, t.end - t.top + 14, 7, 4, blend(0x101214, VaultAccent, glow));
    smoothBox(c, x - 15, t.top - 1, 30, mid - t.top, 3, at ? blend(up, 0xffffff, .22f) : dimmed(up, .55f)); smoothBox(c, x - 15, mid + 1, 30, t.end - mid, 3, at ? dimmed(up, .55f) : blend(up, 0xffffff, .22f));   // (the half pressed in lies in shadow)
    const bool lamp = k == CsTremolo || k == CsChorus || k == CsEffectOn || ((k >= CsRow1 && k < CsPitch)); if (lamp && at) smoothBox(c, x - 9, mid + 16, 18, 8, 3, 0xff5a3c); return;
  }
  cap(c, x, tip(v, q, t), q.colour, glow);
}
void frame(Canvas &c, int k, float sx) {   // the cursor
  const auto &q = vaultCs80().param[k]; float x, y; vaultCs80().place(k, x, y); const auto t = track(k);
  if (q.control == VcButton) { smoothFrame(c, ToneX - sx - 4, ToneY + (k == CsTone2 ? ToneH : 0) - 3, ToneW * 12 + 8, ToneH + 6, 7, 4, VaultAccent); return; }
  const float base = k >= CsPitch ? 702.f : t.end + 44; smoothFrame(c, x - sx - 34, t.top - 22, 68, base - t.top + 22, 8, 4, VaultAccent);
}

void panel(Canvas &c, const Editor &e, VaultState &g) {
  (void)e; const auto &face = still(); static float scroll = -1; static uint64_t whose = 0; float x, y; vaultCs80().place(g.at, x, y); const float want = std::clamp(x - Wide / 2, 0.f, float(Length - Wide)); if (scroll < 0 || whose != g.born) { scroll = want; whose = g.born; }
  scroll += (want - scroll) * .45f; if (std::fabs(want - scroll) < 1.5f) scroll = want; const int sx = int(std::lround(scroll));
  for (int r = 0; r < High; ++r) std::memcpy(&c.pixels[size_t(r) * Wide], &face.pixels[size_t(r) * Length + size_t(sx)], Wide * 4);
  for (int k = 0; k < Cs80Params; ++k) live(c, g.patch, k, float(sx), g.lit[size_t(k)]);
  for (auto &t : g.patch.stick) { const auto &q = vaultCs80().param[t.param]; float px, py; vaultCs80().place(t.param, px, py); px -= float(sx); if (px < -60 || px > Wide + 60) continue; const auto w = track(t.param); if (knob(t.param)) smoothRing(c, px, (w.top + w.end) / 2, 38, 3, Bone); else smoothFrame(c, px - 22, tip(g.patch.v[size_t(t.param)], q, w) - 16, 44, 31, 8, 3, Bone); }   // (the right stick's)
  frame(c, g.at, float(sx));
  // the ribbon's strip: the voices sounding, and where the bend is
  const auto &v = g.view; for (int k = 0; k < 8; ++k) { const float l = std::sqrt(std::clamp(v.voice[size_t(k)], 0.f, 1.f)); smoothBox(c, 18 + float(k) * 38, 731, 32, 28, 4, blend(0x0a0c0e, VaultAccent, l)); if (l > .05f && v.note[size_t(k)] >= 0) centre(c, 34 + float(k) * 38, 752, 30, noteName(v.note[size_t(k)]), 17, l > .6f ? 0x0b0d11 : Bone); }
  centre(c, 490, 757, 300, "CS-80", 34, Mark);
  smoothBox(c, 660, 737, 346, 16, 8, 0x050505); const float bend = std::clamp(v.bend, -1.f, 1.f); smoothLine(c, 833, 733, 833, 757, 2, Edge); if (std::fabs(bend) > .004f) smoothBox(c, std::min(833.f, 833 + bend * 166), 739, std::fabs(bend * 166), 12, 4, VaultAccent); smoothDisc(c, 833 + bend * 166, 745, 9, Bone);
  const float press = v.touch; smoothBox(c, 1012, 728, 8, 34, 3, 0x050505); if (press > .01f) smoothBox(c, 1012, 728 + 34 * (1 - press), 8, 34 * press, 3, VaultAccent);
}
void portrait(Canvas &c, float x, float y, float w, float h) {   // the whole panel with a recipe on it, drawn once, made small
  static KeptCanvas card; Canvas &small = card.c; if (small.w != int(w)) {
    VaultPatch p; vaultRecall(p, VmCs80, 0); Canvas all = still(); centre(all, float(Length) / 2, 757, 300, "CS-80", 36, Mark); for (int k = 0; k < Cs80Params; ++k) { Canvas *a = &all; const auto &m = vaultCs80(); float px, py; m.place(k, px, py); Canvas part(Wide, High); const int sx = std::clamp(int(px) - Wide / 2, 0, Length - Wide); if (m.param[k].control == VcButton || px < 1e9f) { for (int r = 0; r < High; ++r) std::memcpy(&part.pixels[size_t(r) * Wide], &a->pixels[size_t(r) * Length + size_t(sx)], Wide * 4); live(part, p, k, float(sx), 0); for (int r = 0; r < High; ++r) std::memcpy(&a->pixels[size_t(r) * Length + size_t(sx)], &part.pixels[size_t(r) * Wide], Wide * 4); } }
    small = Canvas(int(w), int(h)); const float ux = float(Length) / w, uy = float(High - Top) / h; for (int j = 0; j < int(h); ++j) for (int i = 0; i < int(w); ++i) { float s[3]{}, n = 0; for (float v = 0; v < uy; v += 1) for (float u = 0; u < ux; u += 1) { const uint32_t q = all.pixels[std::min(size_t(High - 1), size_t(Top + (float(j) * uy + v))) * Length + std::min(size_t(Length - 1), size_t(float(i) * ux + u))]; for (int b = 0; b < 3; ++b) s[b] += float(q >> (8 * b) & 255); n += 1; } small.pixels[size_t(j) * size_t(small.w) + size_t(i)] = 0xff000000u | uint32_t(s[2] / n) << 16 | uint32_t(s[1] / n) << 8 | uint32_t(s[0] / n); }
  }
  for (int j = 0; j < small.h; ++j) std::memcpy(&c.pixels[size_t(int(y) + j) * Wide + size_t(x)], &small.pixels[size_t(j) * size_t(small.w)], size_t(small.w) * 4);
}
void thumb(Canvas &c, const VaultPatch &p, float x, float y, float w, float h) {   // the two rows' levers
  const auto &m = vaultCs80(); const float s = w / Cs80Rows; for (int r = 0; r < 2; ++r) for (int k = 0; k < Cs80Rows; ++k) { const int q = (r ? CsRow2 : CsRow1) + k; const float v = p.v[size_t(q)], t = h / 2 - 2; const uint32_t col = m.param[q].colour; c.rect(int(x + float(k) * s), int(y + float(r) * (h / 2) + t * (1 - v)), std::max(2, int(s) - 1), 3, col == 0x23262a ? 0x707880 : col); }
}
} // namespace
const VaultLook vaultCs80Look = {panel, portrait, thumb};
} // namespace amalthea
