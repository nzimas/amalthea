// SPDX-License-Identifier: GPL-3.0-or-later
// ATTIC's screens (docs/ATTIC.md, the CHAIN layout): the chain as tiles; the selected processor's units as discs on a
// field (x pitch or delay, y level, size decay, a halo for spread, each in its channel's colour), moving as they are
// modulated; the modulators as pulsing dots at the right, threads into what they move; a strip of big bars below.
// Big type, no instructions.
#include "core.hpp"
#include "attic.hpp"
#include "ui.hpp"
#include <algorithm>
#include <cmath>
namespace amalthea {
namespace {
constexpr uint32_t Ink = 0x07090c, Panel = 0x12161c, Line = 0x262c35, Ash = 0x8a929c, Bone = 0xeef0f2;
// Atelier's channel colours: 1 green, 2 red, 3 blue, 4 yellow, 5 cyan, 6 magenta, 7 orange, 8 white.
constexpr uint32_t ChannelColour[8] = {0x3ad65a, 0xe84848, 0x4a7dff, 0xf2d23a, 0x3ae0e0, 0xe04ad0, 0xff9a30, 0xf0f0f0};
constexpr uint32_t KindColour[AtticKinds] = {0x6ee7a0, 0xe8b04a, 0x7fb2ff, 0xd98cff, 0x5fd3e0, 0xff8a5c, 0xc8c8c8, 0xff6f91, 0xf2e35b, 0xb8ef5a, 0x8a7dff, 0xff3b1f, 0xff4fd8, 0x3fe0b0, 0x55c8ff, 0xbfe6ff, 0xe6c27a, 0xa0ff3c, 0x9a8cff};
constexpr uint32_t ModColour[AtticModsMax] = {0xff5d8f, 0x5dd0ff, 0xffd25d, 0x9dff5d, 0xc77dff, 0xff9f43, 0x4dffd2, 0xff6b6b,
                                               0x8fa8ff, 0xf5f17a, 0x7affb0, 0xffa6e1};
uint32_t dimmed(uint32_t c, float f) {
  f = std::clamp(f, 0.f, 1.f);
  const uint32_t r = uint32_t(float(c >> 16 & 255) * f), g = uint32_t(float(c >> 8 & 255) * f), b = uint32_t(float(c & 255) * f);
  return r << 16 | g << 8 | b;
}
// Circles from rects, a row at a time.
void disc(Canvas &c, float cx, float cy, float r, uint32_t col) {
  if (r <= 0) return;
  for (int y = int(std::floor(cy - r)); y <= int(std::ceil(cy + r)); ++y) {
    const float dy = float(y) + .5f - cy;
    if (dy * dy > r * r) continue;
    const float w = std::sqrt(r * r - dy * dy);
    c.rect(int(cx - w), y, std::max(1, int(2 * w)), 1, col);
  }
}
void ring(Canvas &c, float cx, float cy, float r, float t, uint32_t col) {
  if (r <= 0) return;
  const float ri = std::max(0.f, r - t);
  for (int y = int(std::floor(cy - r)); y <= int(std::ceil(cy + r)); ++y) {
    const float dy = float(y) + .5f - cy;
    if (dy * dy > r * r) continue;
    const float wo = std::sqrt(r * r - dy * dy), wi = dy * dy < ri * ri ? std::sqrt(ri * ri - dy * dy) : 0.f;
    if (wi <= 0) { c.rect(int(cx - wo), y, std::max(1, int(2 * wo)), 1, col); continue; }
    c.rect(int(cx - wo), y, std::max(1, int(wo - wi)), 1, col);
    c.rect(int(cx + wi), y, std::max(1, int(wo - wi)), 1, col);
  }
}
// A thread: a line of small squares (stepped), every `gap` pixels.
void thread(Canvas &c, float x0, float y0, float x1, float y1, float t, int gap, uint32_t col) {
  const float len = std::max(std::fabs(x1 - x0), std::fabs(y1 - y0));
  const int steps = std::max(1, int(len) / std::max(1, gap));
  for (int k = 0; k <= steps; ++k) {
    const float q = float(k) / float(steps);
    c.rect(int(x0 + (x1 - x0) * q - t / 2), int(y0 + (y1 - y0) * q - t / 2), std::max(1, int(t)), std::max(1, int(t)), col);
  }
}
float normAt(const AtticKindDef &d, int param, float v) { return param >= 0 && param < d.count ? atticToNorm(d.params[param], v) : 0.5f; }
} // namespace

// ATTIC's mark: a gable roof over a round window and the floor beam, in a size x size square.
void drawAtticMark(Canvas &c, int x, int y, int size, uint32_t accent) {
  const float u = size / 128.f;
  const uint32_t bone = 0xf3ece4, dark = 0x101216;
  // the roof: a triangle of rows, its eaves past the walls
  const float apexX = x + 64 * u, apexY = y + 10 * u, baseY = y + 70 * u;
  for (int r = 0; r < int(baseY - apexY); ++r) {
    const float half = 58 * u * float(r) / (baseY - apexY);
    c.rect(int(apexX - half), int(apexY + r), std::max(1, int(2 * half)), 1, accent);
  }
  // under the roof: the gable's dark inside, and a round window in it
  for (int r = int(10 * u); r < int(baseY - apexY); ++r) {
    const float half = 58 * u * float(r) / (baseY - apexY) - 12 * u;
    if (half > 0) c.rect(int(apexX - half), int(apexY + r), std::max(1, int(2 * half)), 1, dark);
  }
  disc(c, apexX, y + 50 * u, 11 * u, bone);
  c.rect(int(apexX - 1 * u), int(y + 39 * u), std::max(1, int(2 * u)), int(22 * u), dark);
  c.rect(int(apexX - 11 * u), int(y + 49 * u), int(22 * u), std::max(1, int(2 * u)), dark);
  // the walls and the floor beam
  c.rect(int(x + 18 * u), int(baseY), int(10 * u), int(44 * u), accent);
  c.rect(int(x + 100 * u), int(baseY), int(10 * u), int(44 * u), accent);
  c.rect(int(x + 6 * u), int(y + 114 * u), int(116 * u), std::max(2, int(8 * u)), bone);
  // three dusty boxes in the attic
  c.rect(int(x + 34 * u), int(y + 92 * u), int(20 * u), int(22 * u), dimmed(accent, .6f));
  c.rect(int(x + 58 * u), int(y + 100 * u), int(16 * u), int(14 * u), dimmed(accent, .45f));
  c.rect(int(x + 78 * u), int(y + 86 * u), int(18 * u), int(28 * u), dimmed(accent, .75f));
}

void drawAtticUI(Canvas &c, const Editor &e) {
  c.rect(0, 0, c.w, c.h, Ink);
  if (!e.attic) return;
  const auto &g = *e.attic;
  const float S = c.w / 1024.f;
  auto X = [&](float n) { return int(n * S); };
  auto box = [&](float x, float y, float w, float h, uint32_t col) { c.rect(X(x), X(y), std::max(1, X(w)), std::max(1, X(h)), col); };
  auto frame = [&](float x, float y, float w, float h, float t, uint32_t col) { box(x, y, w, t, col); box(x, y + h - t, w, t, col); box(x, y, t, h, col); box(x + w - t, y, t, h, col); };
  auto text = [&](float x, float y, float w, const std::string &s, int size, uint32_t col) { c.textFit(X(x), X(y), X(w), s, std::max(2, X(float(size))), col); };
  auto centre = [&](float x, float y, float w, const std::string &s, int size, uint32_t col) {
    size = std::min(size, int((w - 8) * 32 / (24 * std::max<size_t>(1, s.size()))));
    text(x + (w - float(s.size()) * size * 24 / 32) / 2, y, w, s, size, col);
  };
  auto D = [&](float cx, float cy, float r, uint32_t col) { disc(c, cx * S, cy * S, r * S, col); };
  auto R = [&](float cx, float cy, float r, float t, uint32_t col) { ring(c, cx * S, cy * S, r * S, t * S, col); };
  auto T = [&](float x0, float y0, float x1, float y1, float t, uint32_t col) { thread(c, x0 * S, y0 * S, x1 * S, y1 * S, std::max(1.f, t * S), std::max(1, X(4)), col); };
  constexpr uint32_t accent = AtticAccent;
  const bool popup = !e.notice.empty();
  const int procs = int(g.patch.chain.size()), mods = int(g.patch.mods.size());
  const int sel = std::clamp(g.selected, 0, std::max(0, procs - 1));
  const int C = g.channels == 8 ? 8 : 2;
  auto modPulse = [&](int m) { return m >= 0 && m < AtticModsMax ? std::clamp(std::fabs(g.modNow[size_t(m)]), 0.f, 1.f) : 0.f; };
  // a value strip: big bars side by side, the focused one framed (up to five shown, around the focus)
  auto valueStrip = [&](float y, float h, const AtticKindDef &def, const int *params, int n, int unit, const float *values, int focus, uint32_t col) {
    if (n <= 0) return;
    focus = std::clamp(focus, 0, n - 1);
    const int shown = std::min(n, 5), first = std::clamp(focus - shown / 2, 0, n - shown);
    const float w = (976 - (shown - 1) * 8.f) / float(shown);
    for (int k = 0; k < shown; ++k) {
      const int i = first + k;
      const auto &p = def.params[params[i]];
      const float v = values[atticSlot(def, params[i], unit)], q = atticToNorm(p, v);
      const float x = 24 + k * (w + 8);
      const bool on = i == focus;
      box(x, y, w, h, on ? 0x1d2430 : Panel);
      if (on) frame(x, y, w, h, 5, col);
      text(x + 14, y + 12, w - 28, atticParamName(p), 30, on ? col : Ash);
      text(x + 14, y + 52, w - 28, atticValueText(p, v), 44, on ? Bone : Ash);
      box(x + 14, y + h - 40, w - 28, 22, Line);
      if (p.flags & ApfBool) { if (v > 0.5f) box(x + 14, y + h - 40, w - 28, 22, on ? col : dimmed(col, .5f)); }
      else box(x + 14, y + h - 40, std::max(4.f, (w - 28) * q), 22, on ? col : dimmed(col, .5f));
    }
    if (first > 0) box(16, y + h / 2 - 20, 4, 40, Ash);
    if (first + shown < n) box(1004, y + h / 2 - 20, 4, 40, Ash);
  };

  // ================================================================== the CHAIN
  if (e.page == Page::AtticChain) {
    // ---- the chain: a tile a processor, joined left to right
    const float tileGap = 14, tileH = 112, top = 14;
    // after the chain: CLEAR (a bin: empties the chain)
    const int toolTiles = 1;
    const bool onTool = g.selected >= procs, onClear = onTool;
    const int tiles = procs + toolTiles;
    const float tileW = std::min(220.f, (976 - (tiles - 1) * tileGap) / float(tiles));
    const float chainW = tiles * tileW + std::max(0, tiles - 1) * tileGap, left = 24 + (976 - chainW) / 2;
    const int removing = g.confirmRemove && procs ? std::clamp(g.selected, 0, procs - 1) : -1;
    {
      const float x = left + procs * (tileW + tileGap), cx = x + tileW / 2, cy = top + tileH / 2;
      const uint32_t ink = onClear ? 0xff5050 : Ash;
      box(x, top, tileW, tileH, onClear ? 0x1d2430 : 0x0b0e12);
      frame(x, top, tileW, tileH, onClear ? 7 : 3, onClear ? ink : Line);
      // a bin: its lid and handle, its body, three ribs
      box(cx - 30, cy - 30, 60, 8, ink); box(cx - 10, cy - 38, 20, 8, ink);
      frame(cx - 22, cy - 18, 44, 52, 5, ink);
      for (int k = -1; k <= 1; ++k) box(cx + k * 11 - 2, cy - 10, 4, 36, ink);
    }
    if (onClear) for (int k = 0; k < procs; ++k) frame(left + k * (tileW + tileGap), top, tileW, tileH, 5, 0xff5050);   // (all of it goes)
    for (int k = 0; k < procs; ++k) {
      const auto &p = g.patch.chain[size_t(k)];
      const uint32_t kc = KindColour[std::clamp(p.kind, 0, AtticKinds - 1)];
      const float x = left + k * (tileW + tileGap);
      const bool on = k == sel && !onTool;
      const uint32_t col = p.bypass ? dimmed(kc, .3f) : kc;
      if (k > 0) box(x - tileGap, top + tileH / 2 - 3, tileGap, 6, Line);
      box(x, top, tileW, tileH, on ? dimmed(col, .28f) : Panel);
      box(x, top + tileH - 10, tileW, 10, col);
      if (on) frame(x, top, tileW, tileH, g.row < 0 ? 7 : 4, g.row < 0 ? Bone : col);
      if (k == removing) frame(x, top, tileW, tileH, 7, 0xff5050);   // (what FUNC + DOWN would take away)
      centre(x, top + 16, tileW, atticKindName(p.kind), 48, on ? Bone : col);
      // its units: a pip each, lit when on
      const int units = atticKind(p.kind).units;
      if (units > 0) {
        const float pw = std::min(12.f, (tileW - 24) / float(units));
        for (int u = 0; u < units; ++u) box(x + 12 + u * pw, top + 76, std::max(2.f, pw - 3), 14, atticUnitOn(p, u) && !p.bypass ? ChannelColour[u % C] : Line);
      }
      if (p.bypass) box(x + 8, top + tileH / 2 - 2, tileW - 16, 4, dimmed(Bone, .5f));
    }
    if (!procs) { centre(24, 300, 976, "EMPTY", 80, Ash); goto popups; }
    {
      const auto &p = g.patch.chain[size_t(sel)];
      const auto &def = atticKind(p.kind);
      const uint32_t kc = KindColour[std::clamp(p.kind, 0, AtticKinds - 1)];
      const auto fp = atticFieldParams(p.kind);
      const bool live = g.liveProcessor == sel && g.playing;
      // ---- the field
      const float fx = 24, fy = 144, fw = 836, fh = 420;
      box(fx, fy, fw, fh, 0x0b0e12);
      frame(fx, fy, fw, fh, 2, g.row == 0 ? kc : Line);
      for (int k = 1; k < 4; ++k) box(fx + 2, fy + fh * k / 4, fw - 4, 1, 0x161b22);   // (level lines)
      std::array<float, AtticUnitsMax> ux{}, uy{}, ur{};
      std::array<bool, AtticUnitsMax> shown{};
      if (def.units > 0 && fp.x >= 0) {
        for (int u = 0; u < std::min(def.units, AtticUnitsMax); ++u) {
          const bool on = atticUnitOn(p, u);
          shown[size_t(u)] = on || g.row == u + 1;
          auto val = [&](int which, int param) { return live ? g.live[size_t(u)][size_t(which)] : param >= 0 ? p.v[size_t(atticSlot(def, param, u))] : 0.f; };
          const float nx = normAt(def, fp.x, val(0, fp.x)), ny = fp.y >= 0 ? normAt(def, fp.y, val(1, fp.y)) : 0.5f;
          const float ns = fp.size >= 0 ? normAt(def, fp.size, val(2, fp.size)) : 0.4f;
          float spread = 0;
          if (fp.spread >= 0) spread = std::fabs(val(3, fp.spread));
          else { const int gs = atticParamIndex(def, "spread"); if (gs >= 0) spread = p.v[size_t(atticSlot(def, gs))]; }
          ux[size_t(u)] = fx + 40 + (fw - 80) * std::clamp(nx, 0.f, 1.f);
          uy[size_t(u)] = fy + fh - 40 - (fh - 80) * std::clamp(ny, 0.f, 1.f);
          ur[size_t(u)] = 12 + 22 * std::clamp(ns, 0.f, 1.f);
          if (!shown[size_t(u)]) continue;
          const uint32_t col = ChannelColour[u % C];
          if (!on) { R(ux[size_t(u)], uy[size_t(u)], ur[size_t(u)], 3, dimmed(col, .4f)); continue; }
          if (spread > 0.02f) R(ux[size_t(u)], uy[size_t(u)], ur[size_t(u)] + 6 + 34 * std::clamp(spread, 0.f, 1.f), 3, dimmed(col, p.bypass ? .15f : .35f));
          D(ux[size_t(u)], uy[size_t(u)], ur[size_t(u)], p.bypass ? dimmed(col, .3f) : col);
        }
        if (g.row > 0 && g.row - 1 < AtticUnitsMax) {
          const int u = g.row - 1;
          R(ux[size_t(u)], uy[size_t(u)], ur[size_t(u)] + 6, 4, Bone);
          text(ux[size_t(u)] + ur[size_t(u)] + 12, uy[size_t(u)] - 18, 80, std::to_string(u + 1), 32, Bone);
        }
      } else if (def.count > 1) {
        // no units (GAIN): one disc, its size the first value
        const float q = atticToNorm(def.params[0], p.v[size_t(atticSlot(def, 0))]);
        D(fx + fw / 2, fy + fh / 2, 30 + 150 * q, p.bypass ? dimmed(kc, .3f) : kc);
        ux[0] = fx + fw / 2; uy[0] = fy + fh / 2;
      } else centre(fx, fy + fh / 2 - 40, fw, atticKindName(p.kind), 80, dimmed(kc, .4f));
      // ---- the modulators: a column of dots at the right, threads into what they move here
      const float mx = 942, my0 = 168, mgap = mods > 1 ? std::min(60.f, 380.f / float(mods - 1)) : 0;
      const float gx = fx + 14, gy = fy + 14;   // where a wire into a global value lands
      bool globalWire = false;
      for (const auto &w : g.patch.wires) {
        if (w.toMod || w.target != sel || w.source < 0 || w.source >= mods) continue;
        int param = -1, unit = 0;
        for (int i = 0; i < def.count && param < 0; ++i)
          for (int u = 0; u < ((def.params[i].flags & ApfUnit) ? def.units : 1); ++u) if (atticSlot(def, i, u) == w.slot) { param = i; unit = u; break; }
        if (param < 0) continue;
        const uint32_t col = dimmed(ModColour[w.source % AtticModsMax], .6f + .25f * modPulse(w.source));   // (clear, a little under full: owner)
        const float sy = my0 + w.source * mgap;
        if ((def.params[param].flags & ApfUnit) && unit < AtticUnitsMax && shown[size_t(unit)]) T(mx - 18, sy, ux[size_t(unit)], uy[size_t(unit)], 5, col);
        else if (!(def.params[param].flags & ApfUnit)) { T(mx - 18, sy, gx, gy, 5, col); globalWire = true; }
      }
      if (globalWire) { box(gx - 8, gy - 8, 16, 16, Bone); }
      for (int m = 0; m < mods; ++m) {
        const float y = my0 + m * mgap, pulse = modPulse(m);
        const uint32_t col = ModColour[m % AtticModsMax];
        box(mx - 50, y - 1, 32, 2, Line);
        D(mx, y, 10 + 14 * pulse, col);
      }
      // ---- the strip: the row's values (the chain row: the chain's picture in words)
      const float sy = 584, sh = 170;
      if (g.row < 0) {
        box(24, sy, 976, sh, Panel);
        text(48, sy + 18, 600, std::string(atticKindName(p.kind)) + " " + std::to_string(sel + 1), 64, kc);
        text(48, sy + 100, 600, atticRecipeName(g.recipe), 44, Ash);
        if (def.units > 0) text(640, sy + 40, 340, std::to_string(atticUnitsUsed(p)), 96, Bone);
      } else {
        int params[64];
        const int n = g.row > 0 ? atticUnitParams(p.kind, params, &p) : atticGlobalParams(p.kind, params, &p);
        const uint32_t col = g.row > 0 ? ChannelColour[(g.row - 1) % C] : kc;
        valueStrip(sy, sh, def, params, n, std::max(0, g.row - 1), p.v.data(), g.focus, col);
      }
      // PLAY: a lamp at the top right of the field
      D(fx + fw - 24, fy + 24, 12, g.playing ? accent : Line);
    }
    goto popups;
  }

  // ================================================================== MODULATORS
  if (e.page == Page::AtticMods) {
    text(24, 16, 700, "MODULATORS", 56, accent);
    const bool modTools = true, modPlus = mods < AtticModsMax;
    const bool onModMinus = modTools && g.modSelected == mods, onModPlus = modTools && modPlus && g.modSelected == mods + 1;
    for (int t = 0; t < (modTools ? (modPlus ? 2 : 1) : 0); ++t) {   // - and + at the top right
      const bool minus = t == 0, on = minus ? onModMinus : onModPlus;
      const float w = 110, h = 64, x = 1000 - (modPlus ? 2 : 1) * (w + 12) + 12 + t * (w + 12), y = 16;
      const uint32_t ink = on ? (minus ? 0xff5050 : Bone) : Ash;
      box(x, y, w, h, on ? 0x1d2430 : 0x0b0e12);
      frame(x, y, w, h, on ? 6 : 3, on ? ink : Line);
      box(x + w / 2 - 22, y + h / 2 - 4, 44, 8, ink);
      if (!minus) box(x + w / 2 - 4, y + h / 2 - 22, 8, 44, ink);
    }
    if (!mods) { centre(24, 320, 976, "NONE", 80, Ash); goto popups; }
    const int modRemoving = onModMinus ? std::clamp(g.modRemoveTarget, 0, mods - 1) : -1;
    const int msel = onModMinus || onModPlus ? std::clamp(g.modRemoveTarget, 0, mods - 1) : std::clamp(g.modSelected, 0, mods - 1);
    const float top = 96, rowH = std::min(120.f, 470.f / float(mods));
    const int shown = std::max(1, int(470 / rowH));
    const int first = std::clamp(msel - shown / 2, 0, std::max(0, mods - shown));
    for (int k = first; k < std::min(mods, first + shown); ++k) {
      const auto &m = g.patch.mods[size_t(k)];
      const float y = top + (k - first) * rowH, h = rowH - 6;
      const bool on = k == msel && !onModMinus && !onModPlus;
      const uint32_t col = ModColour[k % AtticModsMax];
      box(24, y, 976, h, on ? 0x1b2029 : Panel);
      if (on) frame(24, y, 976, h, 4, col);
      if (k == modRemoving) frame(24, y, 976, h, 6, 0xff5050);   // (what - takes away)
      D(60, y + h / 2, std::min(h / 2 - 6, 10 + 16 * modPulse(k)), col);
      text(96, y + h / 2 - 20, 230, atticModName(m.kind), std::min(36, int(h * .5f)), on ? Bone : Ash);
      // its trace: the last moments of its output
      const float tx = 330, tw = 300, th = h - 16, ty = y + 8;
      box(tx, ty, tw, th, 0x0b0e12);
      box(tx, ty + th * (1 - 1 / 1.5f), tw, 1, Line);   // (zero)
      for (int i = 0; i < AtticTrace; ++i) {
        const int at = (g.traceAt + 1 + i) % AtticTrace;
        const float v = std::clamp(g.trace[size_t(k)][size_t(at)], -0.5f, 1.f);
        const float py = ty + th * (1 - (v + 0.5f) / 1.5f);
        box(tx + tw * i / AtticTrace, py - 2, std::max(2.f, tw / AtticTrace), 4, col);
      }
      // its destinations, as chips: a processor and a value (and how many units)
      float cx = 646;
      std::vector<std::pair<std::string, int>> chips;
      for (const auto &w : g.patch.wires) {
        if (w.source != k) continue;
        std::string name;
        if (w.toMod) { if (w.target >= 0 && w.target < mods) name = std::string(atticModName(g.patch.mods[size_t(w.target)].kind)).substr(0, 3) + std::to_string(w.target + 1); }
        else if (w.target >= 0 && w.target < procs) {
          const auto &d = atticKind(g.patch.chain[size_t(w.target)].kind);
          for (int i = 0; i < d.count && name.empty(); ++i)
            for (int u = 0; u < ((d.params[i].flags & ApfUnit) ? d.units : 1); ++u)
              if (atticSlot(d, i, u) == w.slot) { name = std::string(atticKindName(g.patch.chain[size_t(w.target)].kind)) + std::to_string(w.target + 1) + " " + atticParamName(d.params[i]); break; }
        }
        if (name.empty()) continue;
        bool found = false;
        for (auto &ch : chips) if (ch.first == name) { ++ch.second; found = true; }
        if (!found) chips.push_back({name, 1});
      }
      const int chipSize = std::min(24, int(h * .3f));
      float cy = y + 8;
      for (const auto &ch : chips) {
        const std::string s = ch.first + (ch.second > 1 ? " X" + std::to_string(ch.second) : "");
        const float cw = float(s.size()) * chipSize * 24 / 32 + 16;
        if (cx + cw > 990) { cx = 646; cy += chipSize * 1.6f; }
        if (cy + chipSize * 1.4f > y + h) break;
        box(cx, cy, cw, chipSize * 1.4f, dimmed(col, .3f));
        text(cx + 8, cy + chipSize * .2f, cw - 10, s, chipSize, Bone);
        cx += cw + 6;
      }
    }
    // the strip: the chosen modulator's values
    const auto &m = g.patch.mods[size_t(msel)];
    const auto &def = atticModKindDef(m.kind);
    int params[64], n = 0;
    for (int i = 0; i < def.count && n < 64; ++i) params[n++] = i;
    valueStrip(584, 170, def, params, n, 0, m.v.data(), g.modFocus, ModColour[msel % AtticModsMax]);
    goto popups;
  }

  // ================================================================== SNAPSHOTS
  if (e.page == Page::AtticSnapshots) {
    text(24, 16, 600, "SNAPSHOTS", 56, accent);
    if (g.activeSnap >= 0 && g.snap[size_t(g.activeSnap)]) text(620, 26, 240, std::to_string(g.activeSnap + 1), 44, Bone);
    constexpr float cw = 118, ch = 156, gap = 4;
    for (int k = 0; k < AtticSnapshots; ++k) {
      const auto &sn = g.snap[size_t(k)];
      const float x = 24 + (k % 8) * (cw + gap), y = 108 + (k / 8) * (ch + gap);
      const bool on = k == g.snapSlot, active = k == g.activeSnap && sn;
      box(x, y, cw, ch, sn ? (active ? dimmed(accent, .35f) : Panel) : 0x0b0d10);
      if (on) frame(x, y, cw, ch, 5, accent);
      centre(x, y + 8, cw, std::to_string(k + 1), 44, on ? Bone : sn ? 0xd8d2cc : 0x30343a);
      if (!sn) continue;
      // its chain, as coloured bars
      const int n = int(sn->patch.chain.size());
      for (int i = 0; i < n; ++i) box(x + 10 + i * (cw - 20) / std::max(1, n), y + 74, (cw - 20) / std::max(1, n) - 3, 34, KindColour[std::clamp(sn->patch.chain[size_t(i)].kind, 0, AtticKinds - 1)]);
      for (int i = 0; i < int(sn->patch.mods.size()); ++i) D(x + 14 + i * 9, y + 126, 3.5f, ModColour[i % AtticModsMax]);
      if (sn->playing) box(x, y + ch - 8, cw, 8, accent);
    }
    goto popups;
  }

  // ================================================================== SESSIONS
  if (e.page == Page::AtticSessions) {
    text(24, 16, 600, "SESSIONS", 56, accent);
    if (g.activeSession >= 0) text(620, 26, 240, std::to_string(g.activeSession + 1), 44, Bone);
    {   // + : a blank session
      const float px = 882, py = 18, pw = 118, ph = 80;
      const bool pon = g.sessionNew;
      box(px, py, pw, ph, pon ? dimmed(accent, .35f) : Panel);
      box(px + pw / 2 - 5, py + 16, 10, ph - 32, pon ? Bone : accent);
      box(px + pw / 2 - 24, py + ph / 2 - 5, 48, 10, pon ? Bone : accent);
      if (pon) frame(px, py, pw, ph, 5, accent);
    }
    constexpr float top = 112, cellW = 118, cellH = 76, gap = 4;
    for (int k = 0; k < AtticSessionSlots; ++k) {
      const float x = 24 + (k % 8) * (cellW + gap), y = top + (k / 8) * (cellH + gap);
      const bool full = g.sessionState[size_t(k)] == 1, on = k == g.sessionSlot && !g.sessionNew;
      box(x, y, cellW, cellH, full ? dimmed(accent, .35f) : Panel);
      if (k == g.activeSession) box(x, y + cellH - 8, cellW, 8, Bone);
      if (on) frame(x, y, cellW, cellH, 5, accent);
      centre(x, y + cellH / 2 - 20, cellW, std::to_string(k + 1), 34, on ? Bone : full ? 0xf4c6d6 : Ash);
    }
    goto popups;
  }

  // ================================================================== SETTINGS: MORPH, OUTPUT, MODE (a seat: LEVEL, PAN, DELAY, REVERB, MORPH)
  if (e.page == Page::AtticSettings) {
    drawAtticMark(c, X(24), X(16), X(84), accent);
    // standalone: F1 / F2 between SESSION, REVERB and (an OUTBOX 8 streaming) OUTBOX
    const int ntabs = e.inParliament() ? 1 : g.outboxPresent ? 3 : 2, tab = ntabs > 1 ? std::clamp(g.settingsTab, 0, ntabs - 1) : 0;
    const bool outboxTab = tab == 2, reverbTab = tab == 1;
    text(124, 30, 400, e.inParliament() ? "TRACK" : outboxTab ? "OUTBOX 8" : reverbTab ? "REVERB" : "SETTINGS", 56, accent);
    if (ntabs > 1) {
      static const char *names[] = {"SESSION", "REVERB", "OUTBOX"};
      const float w = 150, x0 = 1000 - ntabs * (w + 8) + 8;
      for (int t = 0; t < ntabs; ++t) {
        const bool on = t == tab;
        box(x0 + t * (w + 8), 30, w, 56, on ? accent : Panel);
        centre(x0 + t * (w + 8), 42, w, names[t], 28, on ? 0x101216 : Ash);
      }
    }
    if (reverbTab) {   // six bars: DECAY, PREDELAY, WIDTH, LOW, HIGH, LEVEL
      const float gap = 10, h = (768 - 112 - 16 - gap * (AtticReverbFields - 1)) / float(AtticReverbFields);
      for (int k = 0; k < AtticReverbFields; ++k) {
        const bool on = k == std::clamp(g.reverbField, 0, AtticReverbFields - 1);
        const float y = 112 + k * (h + gap);
        const int v = atticReverbField(const_cast<AtticReverb &>(g.reverb), k);
        box(24, y, 976, h, on ? 0x1d2430 : Panel);
        if (on) frame(24, y, 976, h, 5, accent);
        text(52, y + h * 0.22f, 330, atticReverbFieldName(k), 40, on ? accent : Ash);
        text(370, y + h * 0.18f, 200, std::to_string(v) + "%", 52, on ? Bone : Ash);
        box(580, y + h / 2 - 12, 390, 24, Line);
        if (v > 0) box(580, y + h / 2 - 12, std::max(4.f, 390 * float(v) / 100), 24, on ? accent : dimmed(accent, .55f));
      }
      goto popups;
    }
    if (outboxTab) {   // the eight outputs: a speaker lit (and the channel it plays), its level
      const float rowH = 72, gap = 6, top = 112;
      int channel = 0;
      for (int k = 0; k < 8; ++k) {
        const bool spk = e.device.outboxSpeakers >> k & 1, on = k == std::clamp(g.outboxField, 0, 7);
        const float y = top + k * (rowH + gap);
        const uint32_t col = ChannelColour[spk ? channel % 8 : 0];
        box(24, y, 976, rowH, on ? 0x1d2430 : Panel);
        if (on) frame(24, y, 976, rowH, 5, accent);
        text(52, y + 12, 200, "OUT " + std::to_string(k + 1), 44, on ? Bone : Ash);
        box(250, y + 10, 200, rowH - 20, spk ? col : Line);
        centre(250, y + 18, 200, spk ? "CH " + std::to_string(channel + 1) : "OFF", 36, spk ? 0x101216 : Ash);
        const float lv = spk ? std::clamp(1 + 20 * std::log10(std::max(g.outboxMeter[size_t(k)], 1e-4f)) / 60, 0.f, 1.f) : 0.f;
        box(480, y + rowH / 2 - 10, 490, 20, Line);
        if (lv > 0) box(480, y + rowH / 2 - 10, std::max(4.f, 490 * lv), 20, dimmed(col, .8f));
        channel += spk;
      }
      if (!g.outboxStatus.empty()) text(24, 736, 976, g.outboxStatus, 26, Ash);
      goto popups;
    }
    int fields[8];
    const int nf = atticSettingFields(e.inParliament(), fields);
    const float gap = 12, h = (768 - 120 - 12 - gap * float(nf - 1)) / float(nf);
    for (int k = 0; k < nf; ++k) {
      const int f = fields[k];
      const bool on = k == std::clamp(g.settingsField, 0, nf - 1);
      const float y = 120 + k * (h + gap);
      box(24, y, 976, h, on ? 0x1d2430 : Panel);
      if (on) frame(24, y, 976, h, 5, accent);
      const char *name = f == AsfMorph ? "MORPH" : f == AsfOutput ? (e.inParliament() ? "LEVEL" : "OUTPUT") : f == AsfPan ? "PAN" : f == AsfDelay ? "DELAY" : f == AsfRouting ? "ROUTING" : "REVERB";
      const int title = int(std::min(40.f, h * 0.22f));
      text(60, y + h * 0.1f, 600, name, title, on ? accent : Ash);
      char b[32];
      float q = 0;
      bool bipolar = false;
      switch (f) {
        case AsfMorph: std::snprintf(b, sizeof b, g.morph < 10 ? "%.2f S" : "%.1f S", double(g.morph)); q = atticToNorm(AtticParamDef{"morph", 0, AtticMorphMax, 1, 0.25f, 0}, g.morph); break;
        case AsfOutput: std::snprintf(b, sizeof b, "%d%%", int(std::lround(g.level * 100))); q = g.level; break;
        case AsfPan: { const int p = int(std::lround(g.pan * 100)); if (p == 0) std::snprintf(b, sizeof b, "CENTRE"); else std::snprintf(b, sizeof b, "%s %d", p < 0 ? "L" : "R", std::abs(p)); q = g.pan; bipolar = true; break; }
        case AsfDelay: std::snprintf(b, sizeof b, "%d%%", int(std::lround(g.delaySend * 100))); q = g.delaySend; break;
        case AsfRouting: std::snprintf(b, sizeof b, "%s", atticRoutingName(g.routing)); q = float(g.routing + 1) / float(AtticRoutings); break;
        default: std::snprintf(b, sizeof b, "%d%%", int(std::lround(g.reverbSend * 100))); q = g.reverbSend; break;
      }
      text(60, y + h * 0.32f, 900, b, int(std::min(84.f, h * 0.38f)), on ? Bone : Ash);
      const float by = y + h - std::max(14.f, h * 0.1f) - h * 0.08f, bh = std::max(10.f, h * 0.1f);
      box(60, by, 900, bh, Line);
      if (bipolar) { const float mid = 60 + 450; box(std::min(mid, mid + 450 * q), by, std::max(4.f, 450 * std::fabs(q)), bh, on ? accent : dimmed(accent, .5f)); box(mid - 1, by - 4, 2, bh + 8, Bone); }
      else box(60, by, std::max(4.f, 900 * q), bh, on ? accent : dimmed(accent, .5f));
    }
    goto popups;
  }

popups:
  if (g.moduleOpen && e.page == Page::AtticChain && g.selected < procs) {   // B: the module's LEVEL or MIX, one big slider
    const auto &q = g.patch.chain[size_t(g.selected)];
    const char *word = "";
    const int pi = atticModuleSetting(q.kind, &word);
    if (pi >= 0) {
      const auto &def = atticKind(q.kind);
      const uint32_t kc = KindColour[std::clamp(q.kind, 0, AtticKinds - 1)];
      const int si = atticModuleSend(q.kind);
      if (si < 0) {
        const float v = q.v[size_t(atticSlot(def, pi))], n = std::clamp(atticToNorm(def.params[pi], v), 0.f, 1.f);
        box(24, 180, 976, 400, 0x0d0f13); frame(24, 180, 976, 400, 6, kc);
        text(60, 206, 600, std::string(atticKindName(q.kind)) + " " + std::to_string(g.selected + 1), 56, kc);
        text(60, 290, 400, word, 44, Ash);
        text(60, 350, 900, atticValueText(def.params[pi], v), 110, Bone);
        box(60, 500, 900, 44, Line);
        box(60, 500, std::max(6.f, 900 * n), 44, kc);
      } else {   // a source: LEVEL and its REVERB SEND, the row chosen lit
        box(24, 140, 976, 520, 0x0d0f13); frame(24, 140, 976, 520, 6, kc);
        text(60, 160, 600, std::string(atticKindName(q.kind)) + " " + std::to_string(g.selected + 1), 56, kc);
        for (int r = 0; r < 2; ++r) {
          const int p = r ? si : pi;
          const bool on = r == std::clamp(g.moduleRow, 0, 1);
          const float v = q.v[size_t(atticSlot(def, p))], n = std::clamp(atticToNorm(def.params[p], v), 0.f, 1.f);
          const float y = 240 + r * 205;
          box(44, y, 936, 190, on ? 0x1d2430 : 0x0d0f13);
          if (on) frame(44, y, 936, 190, 5, kc);
          text(70, y + 14, 400, r ? "SEND" : word, 40, on ? kc : Ash);
          text(70, y + 58, 860, atticValueText(def.params[p], v), 80, on ? Bone : Ash);
          box(70, y + 146, 880, 28, Line);
          box(70, y + 146, std::max(6.f, 880 * n), 28, on ? kc : dimmed(kc, .5f));
        }
      }
    }
  }
  if (g.confirmRemove && e.page == Page::AtticChain && g.selected < procs) {   // FUNC + DOWN: remove this module?
    const auto &q = g.patch.chain[size_t(g.selected)];
    const uint32_t kc = KindColour[std::clamp(q.kind, 0, AtticKinds - 1)];
    box(124, 200, 776, 380, 0x0d0f13); frame(124, 200, 776, 380, 8, 0xff5050);
    box(362, 240, 300, 150, dimmed(kc, .28f)); box(362, 376, 300, 14, kc); frame(362, 240, 300, 150, 7, 0xff5050);
    centre(362, 280, 300, std::string(atticKindName(q.kind)) + " " + std::to_string(g.selected + 1), 56, Bone);
    centre(124, 430, 776, "REMOVE?", 96, 0xff5050);
  }
  if (g.picking && e.page == (g.pickMods ? Page::AtticMods : Page::AtticChain)) {   // the kind picker: three across, as the home screen
    box(24, 140, 976, 576, 0x0d0f13); frame(24, 140, 976, 576, 6, accent);
    int list[AtticKinds + AtticModKinds];
    const int kinds = atticPickerKinds(g.pickMods, list);   // (SPACE: the owner's Brick only)
    int at = 0;
    for (int k = 0; k < kinds; ++k) if (list[k] == g.pickItem) at = k;
    const int rows = (kinds + 2) / 3, top = std::clamp(at / 3 - 2, 0, std::max(0, rows - 3));   // (three rows shown: they scroll)
    if (rows > 3) {   // where the rows shown sit among them all
      const float th = 536.f / float(rows);
      box(990, 160, 6, 536, Panel); box(990, 160 + th * float(top), 6, th * 3, accent);
    }
    for (int t = top * 3; t < std::min(kinds, (top + 3) * 3); ++t) {
      const int k = list[t];
      const float w = 296, h = 170, x = 48 + (t % 3) * (w + 16), y = 160 + (t / 3 - top) * (h + 16);
      const bool on = k == g.pickItem;
      const uint32_t kc = g.pickMods ? ModColour[k] : KindColour[k];
      box(x, y, w, h, on ? dimmed(kc, .28f) : Panel);
      box(x, y + h - 14, w, 14, kc);
      centre(x, y + 52, w, g.pickMods ? atticModName(k) : atticKindName(k), g.pickMods ? 44 : 56, on ? Bone : kc);
      if (on) frame(x, y, w, h, 7, Bone);
    }
  }
  if (popup) {
    const bool detail = e.noticeDetailSerial == e.noticeSerial && !e.noticeDetail.empty();
    const float y = 560, h = 200;
    box(24, y, 976, h, accent);
    box(30, y + 6, 964, h - 12, 0x0d0f13);
    if (detail) { text(60, y + 24, 900, e.notice, 40, Ash); text(60, y + 80, 900, e.noticeDetail, 88, Bone); }
    else centre(24, y + h / 2 - 34, 976, e.notice, 64, Bone);
  }
}
} // namespace amalthea
