// SPDX-License-Identifier: GPL-3.0-or-later
// LUNA's panel after the maker's own picture of it: knobs, switches and sockets where they are, gold rings round the outputs, a lamp by
// each. To its right the menu laid open and the two sequences. Wider than the screen: it slides under the cursor. Cables hang over it.
#include "vault_luna.hpp"
#include "kept_canvas.hpp"
#include "vault_ui.hpp"
#include <cstring>
namespace amalthea {
using namespace vault_look;
namespace {
constexpr int Length = LunaLength, Top = 46, Foot = 722;
constexpr uint32_t Face = 0x101113, Edge = 0x5a5e64, Print = 0xeeece6, Gold = 0xe2b64e, Lamp = 0xff8a2a, BlueLamp = 0x4a9cff;
const VaultMachine &M() { return vaultLuna(); }
bool boxed(int k) { const auto a = lnSpot(k); return M().param[k].control != VcJack && a.x >= LunaMenuAt && k < LnStep; }
void socket(Canvas &c, float x, float y, bool out) { if (out) { smoothDisc(c, x, y, 21, Gold); smoothDisc(c, x, y, 17, Face); } smoothDisc(c, x, y, 15, 0x8b9095); smoothDisc(c, x, y, 12, 0x34383c); smoothDisc(c, x, y, 8, 0x000000); }
const Canvas &still() {
  static KeptCanvas drawn; return drawn.of([] {
    const auto &m = M(); Canvas c(Length, High); c.rect(0, 0, Length, High, 0x000000); smoothBox(c, 2, Top + 2, LunaMenuAt - 12, Foot - Top - 4, 8, Face); smoothFrame(c, 5, Top + 5, LunaMenuAt - 18, Foot - Top - 10, 6, 1.6f, 0x3a3d41);
    smoothBox(c, LunaMenuAt - 4, Top + 2, LunaStepsAt - LunaMenuAt - 4, Foot - Top - 4, 8, Face); smoothBox(c, LunaStepsAt - 2, Top + 2, Length - LunaStepsAt, Foot - Top - 4, 8, Face); smoothBox(c, 2, 724, Length - 4, 44, 6, Face);
    const auto out = [&](int o) { return LnSpot{m.source[o].x, m.source[o].y}; }; const auto jack = [&](int in) { return lnSpot(lnJack(in)); }; const auto link = [&](LnSpot a, LnSpot b) { smoothLine(c, a.x, a.y, b.x, b.y, 2, 0x4a4e54); };
    // what belongs together is joined, as printed
    for (int g = 0; g < 2; ++g) { link(jack(LiNot1 + g), out(LoNot1 + g)); link(jack(LiXor1A + 2 * g), out(LoXor1 + g)); link(jack(LiAnd1A + 2 * g), out(LoAnd1 + g)); } link(jack(LiBinClock), out(LoBin + 3)); link(jack(LiRingClock), out(LoRing + 4)); link(jack(LiSr1Clock), out(LoSr1 + 3)); link(jack(LiSr2Clock), out(LoSr2 + 3)); link(jack(LiMuxS0), out(LoMux));
    for (int k = 0; k < 5; ++k) link(lnSpot(LnOsc + k), out(LoOsc1 + k)); for (int ch = 0; ch < 3; ++ch) link(lnSpot(lnChannel(ch, LcMixJ)), lnSpot(lnChannel(ch, LcVolume))); for (float x : {(out(LoMux).x + lnSpot(lnChannel(0, LcMixJ)).x) / 2}) smoothLine(c, x, Top + 24, x, Foot - 20, 2, 0x3a3d41);
    text(c, 26, Top + 74, 210, "LUNA", 62, Print); const auto head = [&](float x, float y, const char *s, float size = 20) { const float w = smoothWidth(s, size); smoothBox(c, x - w / 2 - 6, y - size * .84f, w + 12, size * 1.1f, 4, Face); centre(c, x, y, 200, s, size, Gold); };
    const auto middle = [](LnSpot a, LnSpot b) { return (a.x + b.x) / 2; }; for (int g = 0; g < 2; ++g) { head(middle(jack(LiNot1 + g), out(LoNot1 + g)), out(LoNot1).y - 24, "NOT"); head(jack(LiXor1B).x, jack(LiXor1A + 2 * g).y - 25, "XOR"); head(jack(LiAnd1B).x, jack(LiAnd1A + 2 * g).y - 25, "AND"); }
    for (auto &[in, s] : {std::pair{int(LiBinClock), "BIN"}, {int(LiRingClock), "RING"}, {int(LiSr1Clock), "SR 1"}, {int(LiSr2Clock), "SR 2"}, {int(LiMuxS0), "MUX"}}) head(jack(in).x, 68, s); for (int ch = 0; ch < 3; ++ch) head(lnSpot(lnChannel(ch, LcMixJ)).x, 68, ch == 0 ? "1" : ch == 1 ? "2" : "3");
    for (int o = 0; o < m.sources; ++o) { const auto a = out(o); socket(c, a.x, a.y, true); const bool pad = o >= LoPad1 && o <= LoPad3; std::string s; if (o >= LoBin && o < LoMux) { const int n = o < LoRing ? o - LoBin : o < LoSr1 ? o - LoRing : o < LoSr2 ? o - LoSr1 : o - LoSr2; s = std::to_string(n + 1); } else if (o == LoMux) s = "OUT"; if (!s.empty()) text(c, a.x + 24, a.y + 24, 40, s, 17, Print); if (pad) { smoothBox(c, a.x - 40, a.y + 40, 80, 78, 10, 0x24262a); smoothFrame(c, a.x - 40, a.y + 40, 80, 78, 10, 2, Gold); centre(c, a.x, a.y + 89, 70, std::to_string(o - LoPad1 + 1), 32, Print); } }
    for (int k = 0; k < LnStep; ++k) {
      const auto &q = m.param[k]; const auto a = lnSpot(k); if (boxed(k)) { centre(c, a.x, a.y - 27, 124, q.label, 18, Gold); smoothBox(c, a.x - 61, a.y - 21, 122, 46, 6, 0x08090a); smoothFrame(c, a.x - 61, a.y - 21, 122, 46, 6, 1.6f, Edge); continue; }
      if (q.control == VcJack) { socket(c, a.x, a.y, false); const bool row = k >= lnJack(LiXor1A) && k <= lnJack(LiAnd2B); if (k == lnJack(LiNot1) || k == lnJack(LiNot2)) continue; text(c, a.x + (row ? 14 : 18), a.y + 26, 46, q.label, 17, Print); continue; }
      if (q.control == VcSwitch) { const float h = k < LnCvJ ? 52 : 40; smoothBox(c, a.x - 14, a.y - h / 2, 28, h, 6, 0x000000); smoothFrame(c, a.x - 14, a.y - h / 2, 28, h, 6, 1.6f, Edge); text(c, a.x + 19, a.y + 27, 46, q.label, 16, Print); continue; }
      for (int i = 0; i <= 10; ++i) { const float t = (-.75f + .15f * float(i)) * Pi; smoothLine(c, a.x + std::sin(t) * 29, a.y - std::cos(t) * 29, a.x + std::sin(t) * 34, a.y - std::cos(t) * 34, 2, Edge); } if (k >= LnFx) continue; text(c, a.x + 32, a.y + 33, 52, q.label, 16, Print);
    }
    for (int s = 0; s < 2; ++s) { const auto a = lnSpot(lnStep(s, 0)); text(c, a.x - 24, a.y - 38, 300, s ? "SEQ 2" : "SEQ 1", 26, Gold); }
    return c;
  });
}
struct Shown { const VaultPatch &p; const float *v; float sx; const VaultState *g; };   // what a drawing of the moment needs
void live(Canvas &c, const Shown &s, int k, float glow) {
  const auto &q = M().param[k]; auto a = lnSpot(k); a.x -= s.sx; if (a.x < -90 || a.x > Wide + 90) return; const float v = s.v[k]; const uint32_t shine = blend(Face, VaultAccent, glow);
  if (k >= LnStep) {   // a bar as high as its note, its octave lines behind it
    const int seq = (k - LnStep) / LunaSteps, i = (k - LnStep) % LunaSteps, length = 1 + int(std::lround(s.v[LnLength + seq] * 63)); const bool in = i < length, here = s.g && s.g->view.form[size_t(LunaOuts + seq)] == i + 1; const float h = 58, y = a.y - h / 2; smoothBox(c, a.x - 24, y, 48, h, 5, here ? 0x3a3222 : i % 4 ? 0x17181b : 0x202226); if (glow > 0) smoothFrame(c, a.x - 26, y - 2, 52, h + 4, 6, 3, shine);
    if (in) { const float top = 6 + v * (h - 10); smoothBox(c, a.x - 20, y + h - top, 40, top - 3, 3, here ? Lamp : Gold); } else smoothDisc(c, a.x, a.y, 3, Edge); return;
  }
  if (boxed(k)) { const std::string w = vaultValueText(s.p, k); if (glow > 0) smoothFrame(c, a.x - 65, a.y - 25, 130, 54, 8, 4, shine); if (!q.steps) { smoothBox(c, a.x - 55, a.y + 15, 110, 5, 2, 0x26282c); if (q.unit == VuBipolar) { const float x = (v - .5f) * 110; smoothBox(c, a.x + std::min(0.f, x) - 1, a.y + 15, std::fabs(x) + 2, 5, 2, Gold); } else if (v > .01f) smoothBox(c, a.x - 55, a.y + 15, 110 * v, 5, 2, Gold); } centre(c, a.x, a.y + (q.steps ? 11 : 7), 112, w, 26, Print); return; }
  if (q.control == VcJack) { if (glow > 0) smoothRing(c, a.x, a.y, 20, 4, shine); return; }
  if (q.control == VcSwitch) { const int n = q.steps, at = vaultPlace(q, v); const float all = k < LnCvJ ? 46.f : 34.f, h = all / float(n), up = k < LnCvJ ? float(n - 1 - at) : float(at); if (glow > 0) smoothFrame(c, a.x - 18, a.y - all / 2 - 7, 36, all + 14, 8, 4, shine); smoothBox(c, a.x - 10, a.y - all / 2 + h * up, 20, h, 4, 0xd2d0ca); text(c, a.x + 19, a.y + 7, 50, k < LnCvJ ? std::string(at == 0 ? "LO" : at == 1 ? "MID" : "HI") : std::string(at ? "TRG" : "SUS"), 17, Gold); return; }
  const float t = (-.75f + 1.5f * v) * Pi; if (glow > 0) smoothDisc(c, a.x, a.y, 29, shine); smoothDisc(c, a.x, a.y + 2, 25, 0x000000); smoothDisc(c, a.x, a.y, 24, 0x2a2d31); smoothDisc(c, a.x, a.y, 17, 0x3a3e43); smoothLine(c, a.x + std::sin(t) * 5, a.y - std::cos(t) * 5, a.x + std::sin(t) * 22, a.y - std::cos(t) * 22, 5, Print);
  if (k < LnDiv) centre(c, a.x, a.y - 37, 96, vaultValueText(s.p, k), 19, Gold); else if (k >= LnFx) centre(c, a.x, a.y + 50, 96, k == LnMix ? "FX MIX" : lunaCtlName(lnPlaceOf(s.v, lnFx(0, LfKind)), k - lnFx(0, LfCtl1)), 17, Print);
}
void cable(Canvas &c, float x0, float y0, float x1, float y1, uint32_t col, bool near, float sag = 1) {   // it hangs between its plugs, lower the further they are apart
  const float far = std::hypot(x1 - x0, y1 - y0), drop = (22 + far * .15f) * sag; if (std::max(x0, x1) < -20 || std::min(x0, x1) > Wide + 20) return; const int n = std::clamp(int(far / 14), 8, 70); const uint32_t body = near ? col : dimmed(col, .8f);
  for (int pass = 0; pass < 2; ++pass) { float px = x0, py = y0; for (int i = 1; i <= n; ++i) { const float t = float(i) / float(n), x = x0 + (x1 - x0) * t, y = std::min(y0 + (y1 - y0) * t + 4 * drop * t * (1 - t), float(Foot - 4)); if (std::max(x, px) > -12 && std::min(x, px) < Wide + 12) smoothLine(c, px, py, x, y, pass ? (near ? 6.f : 4.5f) : (near ? 10.f : 8.f), pass ? body : 0x08090a); px = x; py = y; } }
  for (auto &[x, y] : {std::pair{x0, y0}, {x1, y1}}) if (x > -20 && x < Wide + 20) { smoothDisc(c, x, y, 12, 0x08090a); smoothDisc(c, x, y, 10, body); smoothDisc(c, x, y, 4, 0x1c1e21); }
}
void cables(Canvas &c, const float *v, float sx, int at, int held) {
  const auto &m = M(); for (int pass = 0; pass < 2; ++pass) for (int i = 0; i < LunaIns; ++i) { const int k = lnJack(i); if ((k == at) != (pass == 1) || k == held) continue; const int s = lnPlug(v, k); if (s < 0) continue; const auto a = lnSpot(k); const auto &o = m.source[s]; cable(c, o.x - sx, o.y, a.x - sx, a.y, o.colour, k == at); }
}
void lamps(Canvas &c, const VaultState::View &w, float sx) {
  const auto &m = M(); for (int o = LoPad1; o < m.sources; ++o) { const float x = m.source[o].x - sx, y = m.source[o].y; if (x < -60 || x > Wide + 60) continue; const float l = std::clamp(float(w.form[size_t(o)]) / 100, 0.f, 1.f); const bool pad = o <= LoPad3; const float lx = x - 27, ly = y - 20; smoothDisc(c, lx, ly, 7, 0x000000); smoothDisc(c, lx, ly, 5.5f, blend(0x2a1c12, pad ? BlueLamp : Lamp, std::sqrt(l))); if (pad && l > .05f) smoothFrame(c, x - 40, y + 40, 80, 78, 10, 4, blend(Gold, BlueLamp, l)); }
  for (int k = 0; k < 3; ++k) { const auto a = lnSpot(lnChannel(k, LcLpgJ)); const float x = a.x - sx - 27, l = std::clamp(w.voice[size_t(k)], 0.f, 1.f); if (x < -20 || x > Wide + 20) continue; smoothDisc(c, x, a.y - 20, 8, 0x000000); smoothDisc(c, x, a.y - 20, 6.5f, blend(0x10182a, BlueLamp, std::sqrt(l))); }
}
void frame(Canvas &c, int k, float sx) {
  auto a = lnSpot(k); a.x -= sx; const auto &q = M().param[k]; if (k >= LnStep) { smoothFrame(c, a.x - 28, a.y - 33, 56, 66, 7, 4, VaultAccent); return; } if (boxed(k)) { smoothFrame(c, a.x - 66, a.y - 26, 132, 56, 9, 4, VaultAccent); return; }
  if (q.control == VcJack) { smoothRing(c, a.x, a.y, 23, 4, VaultAccent); return; } if (q.control == VcKnob) { smoothRing(c, a.x, a.y, 39, 4, VaultAccent); return; } smoothFrame(c, a.x - 21, a.y - 34, 42, 68, 9, 4, VaultAccent);
}
void strip(Canvas &c, const VaultState &g) {   // the three gates, the cables counted, the touch
  const auto &v = g.view; for (int k = 0; k < 3; ++k) { const float l = std::sqrt(std::clamp(v.voice[size_t(k)], 0.f, 1.f)); smoothBox(c, 18 + float(k) * 62, 729, 56, 32, 4, blend(0x0a0c0e, BlueLamp, l)); centre(c, 46 + float(k) * 62, 753, 50, std::to_string(k + 1), 24, l > .6f ? 0x0b0d11 : Bone); }
  int n = 0; for (int i = 0; i < LunaIns; ++i) n += lnPlug(g.patch.v.data(), lnJack(i)) >= 0; centre(c, 512, 757, 300, "LUNA", 32, Print); ending(c, 990, 755, 260, std::to_string(n) + (n == 1 ? " CABLE" : " CABLES"), 24, Gold); smoothBox(c, 1006, 728, 8, 34, 3, 0x050505); if (v.touch > .01f) smoothBox(c, 1006, 728 + 34 * (1 - v.touch), 8, 34 * v.touch, 3, VaultAccent);
}
void panel(Canvas &c, const Editor &, VaultState &g) {
  const auto &face = still(); static float scroll = -1; static uint64_t whose = 0; const bool held = g.cable >= 0; const auto &o = M().source[std::clamp(g.cableAt, 0, int(LunaOuts) - 1)]; const auto a = lnSpot(g.at); const float want = std::clamp((held ? o.x : a.x) - Wide / 2, 0.f, float(Length - Wide)); if (scroll < 0 || whose != g.born) { scroll = want; whose = g.born; }
  scroll += (want - scroll) * .45f; if (std::fabs(want - scroll) < 1.5f) scroll = want; const int sx = int(std::lround(scroll)); const float s = float(sx); for (int r = 0; r < High; ++r) std::memcpy(&c.pixels[size_t(r) * Wide], &face.pixels[size_t(r) * Length + size_t(sx)], Wide * 4);
  const Shown now{g.patch, g.patch.v.data(), s, &g}; for (int k = 0; k < LunaParams; ++k) live(c, now, k, g.lit[size_t(k)]);
  for (auto &t : g.patch.stick) { auto p = lnSpot(t.param); p.x -= s; if (p.x < -90 || p.x > Wide + 90) continue; if (boxed(t.param)) smoothFrame(c, p.x - 64, p.y - 24, 128, 52, 8, 3, Bone); else smoothRing(c, p.x, p.y, 32, 3, Bone); }
  cables(c, g.patch.v.data(), s, g.at, g.cable); lamps(c, g.view, s); if (held) { const auto j = lnSpot(g.cable); cable(c, o.x - s, o.y, j.x - s, j.y, o.colour, true, 1.2f); smoothRing(c, o.x - s, o.y, 26, 4, VaultAccent); smoothRing(c, j.x - s, j.y, 21, 3, Bone); } else frame(c, g.at, s);
  strip(c, g);
}
void portrait(Canvas &c, float x, float y, float w, float h) {   // the front of it with a patch on it, drawn once, made small
  static KeptCanvas card; Canvas &small = card.c; if (small.w != int(w)) {
    constexpr int Front = LunaMenuAt - 8; VaultPatch p; int r = 0; for (int k = 0; k < M().recipes; ++k) if (std::string(M().recipe[k].name) == "RELAY HUT") r = k; vaultRecall(p, VmLuna, r); const auto &face = still(); std::vector<uint32_t> all(size_t(Front) * High); Canvas part(Wide, High);
    for (int sx = 0; sx < Front; sx += Wide) { const int from = std::min(sx, Front - Wide); for (int q = 0; q < High; ++q) std::memcpy(&part.pixels[size_t(q) * Wide], &face.pixels[size_t(q) * Length + size_t(from)], Wide * 4); const Shown s{p, p.v.data(), float(from), nullptr}; for (int k = 0; k < LnStep; ++k) live(part, s, k, 0); cables(part, p.v.data(), float(from), -1, -1); for (int q = 0; q < High; ++q) std::memcpy(&all[size_t(q) * Front + size_t(from)], &part.pixels[size_t(q) * Wide], Wide * 4); }
    small = Canvas(int(w), int(h)); const float ux = float(Front) / w, uy = float(Foot - Top) / h; for (int j = 0; j < int(h); ++j) for (int i = 0; i < int(w); ++i) { float s[3]{}, n = 0; for (float v = 0; v < uy; v += 1) for (float u = 0; u < ux; u += 1) { const uint32_t q = all[std::min(size_t(High - 1), size_t(float(Top) + (float(j) * uy + v))) * Front + std::min(size_t(Front - 1), size_t(float(i) * ux + u))]; for (int b = 0; b < 3; ++b) s[b] += float(q >> (8 * b) & 255); n += 1; } small.pixels[size_t(j) * size_t(small.w) + size_t(i)] = 0xff000000u | uint32_t(s[2] / n) << 16 | uint32_t(s[1] / n) << 8 | uint32_t(s[0] / n); }
  }
  for (int j = 0; j < small.h; ++j) std::memcpy(&c.pixels[size_t(int(y) + j) * Wide + size_t(x)], &small.pixels[size_t(j) * size_t(small.w)], size_t(small.w) * 4);
}
void thumb(Canvas &c, const VaultPatch &p, float x, float y, float w, float h) {   // its cables, over dots for the outputs
  const auto &m = M(); const float *v = p.v.data(); const auto at = [&](float px, float py) { return std::pair{x + px / float(LunaMenuAt) * w, y + (py - Top) / float(Foot - Top) * h}; }; for (int o = 0; o < m.sources; ++o) { const auto [u, t] = at(m.source[o].x, m.source[o].y); c.rect(int(u) - 1, int(t) - 1, 3, 3, dimmed(Gold, .5f)); }
  for (int i = 0; i < LunaIns; ++i) { const int k = lnJack(i), s = lnPlug(v, k); if (s < 0) continue; const auto a = lnSpot(k); const auto [u0, v0] = at(m.source[s].x, m.source[s].y); const auto [u1, v1] = at(a.x, a.y); const float mx = (u0 + u1) / 2, my = std::min(y + h - 1, (v0 + v1) / 2 + 5); smoothLine(c, u0, v0, mx, my, 1.8f, m.source[s].colour); smoothLine(c, mx, my, u1, v1, 1.8f, m.source[s].colour); }
}
} // namespace
const VaultLook vaultLunaLook = {panel, portrait, thumb};
} // namespace amalthea
