// SPDX-License-Identifier: GPL-3.0-or-later
// ATTIC's screens (docs/ATTIC.md, the CHAIN layout): the chain as tiles; the selected processor's units as discs on a
// field (x pitch or delay, y level, size decay, a halo for spread, each in its channel's colour), moving as they are
// modulated; the modulators as pulsing dots at the right, threads into what they move; a strip of big bars below.
// Big type, no instructions. The REFINED look (docs/LOOK.md): a few sizes of type, round corners, smooth edges.
#include "core.hpp"
#include "attic.hpp"
#include "attic_perf.hpp"
#include "ui.hpp"
#include "smooth.hpp"
#include <algorithm>
#include <cctype>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <cmath>
namespace amalthea {
namespace {
constexpr uint32_t PerfRed = 0xff3b5c;   // PERFORMANCE's colour
constexpr uint32_t Ink = 0x07090c, Panel = 0x12161c, Lit = 0x1a212b, Well = 0x0b0e12, Line = 0x262c35, Ash = 0x8a929c, Pale = 0xb4bac2, Bone = 0xeef0f2, Danger = 0xff5050;
// The sizes of type: a title, a module's name, a value, a row's name, a tab, a small label.
constexpr float Title = 46, Name = 42, Value = 38, Row = 34, Tab = 26, Small = 24;
constexpr float Round = 6;   // (the corners')
// Atelier's channel colours: 1 green, 2 red, 3 blue, 4 yellow, 5 cyan, 6 magenta, 7 orange, 8 white.
constexpr uint32_t KindColour[AtticKinds] = {0x6ee7a0, 0xe8b04a, 0x7fb2ff, 0xd98cff, 0x5fd3e0, 0xff8a5c, 0xc8c8c8, 0xff6f91, 0xf2e35b, 0xb8ef5a, 0x8a7dff, 0xff3b1f, 0xff4fd8, 0x3fe0b0, 0x55c8ff, 0xbfe6ff, 0xe6c27a, 0xa0ff3c, 0x9a8cff, 0xff7a45, 0x46f0d0, 0xffa8b8, 0xd9a066, 0xc9a24a, 0x7dffb8, 0xff5a4a, 0xf4f4ec};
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
float normAt(const AtticKindDef &d, int param, float v) { return param >= 0 && param < d.count ? atticToNorm(d.params[param], v) : 0.5f; }
// A value as it is shown: its unit in its own letters ("-10.2 DB" -> "-10.2 dB"), "X2" -> "x2"
std::string shownValue(std::string v) {
  static const char *units[][2] = {{" KHZ", " kHz"}, {" HZ", " Hz"}, {" DB", " dB"}, {" MS", " ms"}, {" S", " s"}};
  for (const auto &u : units) {
    const std::string from = u[0];
    if (v.size() > from.size() && v.compare(v.size() - from.size(), from.size(), from) == 0 && std::isdigit(static_cast<unsigned char>(v[v.size() - from.size() - 1]))) { v.replace(v.size() - from.size(), from.size(), u[1]); break; }
  }
  if (v.size() > 1 && v[0] == 'X' && std::isdigit(static_cast<unsigned char>(v[1]))) v[0] = 'x';
  return v;
}
// A parameter's name in `width` at `size`: whole if it fits, else its long words cut to their short forms, one by one
std::string shortName(std::string name, float size, float width) {
  static const char *words[][2] = {
    {"ENVELOPE", "ENV"}, {"RECTANGLE", "RECT"}, {"TRIANGLE", "TRI"}, {"RESONANCE", "RES"}, {"TRANSPORT", "TRANS"}, {"TRANSPOSITION", "TRANSP"},
    {"INHARMONICITY", "INHARM"}, {"DURATION", "DUR"}, {"POSITION", "POS"}, {"REPEATS", "REPS"}, {"DIVISION", "DIV"}, {"DIFFUSE", "DIFF"},
    {"CROSSFADE", "XFADE"}, {"FEEDBACK", "FDBK"}, {"BALANCE", "BAL"}, {"THRESHOLD", "THRESH"}, {"TRANSITION", "TRANS"}, {"IGNORE", "IGN"},
    {"STUTTER", "STUT"}, {"GLOBAL", "GLOB"}, {"LENGTH", "LEN"}, {"RANDOM", "RAND"}, {"REVERB", "VERB"}, {"CHANCE", "CHNC"}};
  for (const auto &w : words) {
    if (smoothWidth(name, size) <= width) break;
    const std::string from = w[0];
    const size_t at = name.find(from);
    if (at == std::string::npos || (at > 0 && name[at - 1] != ' ') || (at + from.size() < name.size() && name[at + from.size()] != ' ')) continue;
    name.replace(at, from.size(), w[1]);
  }
  return name;
}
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
  // The look's parts: boxes and frames with round corners, text by its base line (its em; a capital is 0.69 of it)
  auto box = [&](float x, float y, float w, float h, uint32_t col, float r = Round) { smoothBox(c, x * S, y * S, w * S, h * S, r * S, col); };
  auto frame = [&](float x, float y, float w, float h, float t, uint32_t col, float r = Round) { smoothFrame(c, x * S, y * S, w * S, h * S, r * S, t * S, col); };
  auto fitted = [&](const std::string &s, float size, float w) { const float is = smoothWidth(s, size * S); return is > w * S ? size * w * S / is : size; };
  auto text = [&](float x, float base, float w, const std::string &s, float size, uint32_t col) { smoothText(c, x * S, base * S, s, fitted(s, size, w) * S, col); };
  auto centre = [&](float x, float base, float w, const std::string &s, float size, uint32_t col) {
    size = fitted(s, size, w - 8);
    smoothText(c, (x + w / 2) * S - smoothWidth(s, size * S) / 2, base * S, s, size * S, col);
  };
  auto ending = [&](float x, float base, float w, const std::string &s, float size, uint32_t col) {   // (it ends at x)
    size = fitted(s, size, w);
    smoothText(c, x * S - smoothWidth(s, size * S), base * S, s, size * S, col);
  };
  auto D = [&](float cx, float cy, float r, uint32_t col) { smoothDisc(c, cx * S, cy * S, r * S, col); };
  auto R = [&](float cx, float cy, float r, float t, uint32_t col) { smoothRing(c, cx * S, cy * S, r * S, t * S, col); };
  auto T = [&](float x0, float y0, float x1, float y1, float t, uint32_t col) { smoothLine(c, x0 * S, y0 * S, x1 * S, y1 * S, std::max(1.f, t * S), col); };
  // a bar: its track, and q (0 .. 1) of it; from its middle when bipolar (q -1 .. 1)
  auto bar = [&](float x, float y, float w, float h, float q, uint32_t col, bool bipolar = false) {
    box(x, y, w, h, Line, h / 2);
    if (bipolar) {
      const float mid = x + w / 2, to = mid + w / 2 * std::clamp(q, -1.f, 1.f);
      if (std::fabs(q) > .001f) box(std::min(mid, to), y, std::max(h, std::fabs(to - mid)), h, col, h / 2);
      box(mid - 1.5f, y - 4, 3, h + 8, Bone, 1);
    } else if (q > 0) box(x, y, std::max(h, w * std::min(1.f, q)), h, col, h / 2);
  };
  // a field chosen: lighter, framed
  auto field = [&](float x, float y, float w, float h, bool on, uint32_t col) { box(x, y, w, h, on ? Lit : Panel); if (on) frame(x, y, w, h, 3, col); };
  constexpr uint32_t accent = AtticAccent;
  const bool popup = !e.notice.empty();
  const int procs = int(g.patch.chain.size()), mods = int(g.patch.mods.size());
  const int sel = std::clamp(g.selected, 0, std::max(0, procs - 1));
  const int C = std::clamp(g.channels, 1, 8);
  // A unit's colour is its speaker's (build 186): the channel the unit plays (its rank among the units on, mod C, as
  // the units are placed), followed through the routing of its module and of every module after it in the chain (a
  // bypassed one routes nothing). Speaker colours: 1 green, 2 red (the jack's or the first Bluetooth speaker's left and
  // right), 3 blue, 4 yellow (the second Bluetooth speaker's) ... the OUTBOX 8's channels in order.
  // ATTIC's lanes are the lowest channels some output plays (up to eight; as the main loop gives them): lane k's colour
  // is its channel's (speakers.hpp).
  int laneChannel[8] = {0, 1, 2, 3, 4, 5, 6, 7};
  { int n = 0; for (int ch = 0; ch < SpeakerChannels && n < 8; ++ch) if (e.speakerMap.present >> ch & 1) laneChannel[n++] = ch; }
  auto laneColour = [&](int lane) { return speakerChannelColour(laneChannel[std::clamp(lane, 0, 7)] + 1); };
  auto unitColour = [&](int proc, int u) {
    const auto &chain = g.patch.chain;
    if (proc < 0 || proc >= int(chain.size())) return laneColour(0);
    int rank = 0;
    for (int j = 0; j < u; ++j) rank += atticUnitOn(chain[size_t(proc)], j);
    int lane = rank % C;
    for (size_t j = size_t(proc); j < chain.size(); ++j) {
      if (chain[j].bypass) continue;
      uint8_t l[8];
      atticRouteLanes(chain[j].route, C, l);
      lane = l[std::clamp(lane, 0, C - 1)];
    }
    return laneColour(lane & 7);
  };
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
      if (&def == &atticKind(AkPlay) && std::strcmp(p.id, "global_play") == 0 && procs) {   // LOAD in GLOBAL PLAY's place: a tray, an arrow into it, the sample's name
        field(x, y, w, h, on, col);
        text(x + 14, y + 38, w - 24, "LOAD", Small, on ? col : Ash);
        const uint32_t ink = on ? Bone : Pale;
        const float ix = x + 14, iy = y + 58;
        box(ix + 13, iy, 6, 22, ink, 2);
        smoothShape(c, {{(ix + 4) * S, (iy + 18) * S}, {(ix + 28) * S, (iy + 18) * S}, {(ix + 16) * S, (iy + 32) * S}}, ink);
        box(ix, iy + 36, 32, 5, ink, 2); box(ix, iy + 26, 5, 15, ink, 2); box(ix + 27, iy + 26, 5, 15, ink, 2);
        const std::string &src = g.patch.chain[size_t(sel)].source;
        text(x + 56, y + 96, w - 66, shortName(atticSoundShown(src), Row * S, (w - 66) * S), Row, src.empty() ? Ash : on ? Bone : Pale);
        bar(x + 14, y + h - 38, w - 28, 12, src.empty() ? .01f : 1.f, on ? col : dimmed(col, .5f));
        continue;
      }
      if (&def == &atticKind(AkPlay) && std::strcmp(p.id, "record") == 0) {   // RECORD: a button, a red disc while it records, and how long
        const bool rec = v > 0.5f;
        field(x, y, w, h, on, rec ? Danger : col);
        text(x + 14, y + 38, w - 24, "RECORD", Small, rec ? Danger : on ? col : Ash);
        if (rec) D(x + 40, y + 84, 20, Danger); else R(x + 40, y + 84, 18, 4, on ? Bone : Ash);
        if (rec && atticTakeArmed()) { char t[16]; std::snprintf(t, sizeof t, "%.1f s", double(atticTakeSeconds())); text(x + 74, y + 96, w - 84, t, Row, Bone); }
        else text(x + 74, y + 96, w - 84, rec ? "REC" : "OFF", Row, rec ? Bone : Pale);
        continue;
      }
      field(x, y, w, h, on, col);
      text(x + 14, y + 38, w - 24, shortName(atticParamName(p), Small * S, (w - 24) * S), Small, on ? col : Ash);
      text(x + 14, y + 96, w - 24, shownValue(atticValueText(p, v)), Value, on ? Bone : Pale);
      bar(x + 14, y + h - 38, w - 28, 12, (p.flags & ApfBool) ? (v > 0.5f ? 1.f : 0.f) : std::max(q, .01f), on ? col : dimmed(col, .5f));
    }
    if (first > 0) box(14, y + h / 2 - 20, 4, 40, Ash, 2);
    if (first + shown < n) box(1006, y + h / 2 - 20, 4, 40, Ash, 2);
  };

  // ================================================================== the CHAIN
  if (e.page == Page::AtticChain) {
    // ---- the chain: a tile a processor, joined left to right
    const float tileGap = 8, tileH = 104, top = 16;
    // after the chain: CLEAR (a bin: empties the chain)
    const int toolTiles = 1;
    const bool onTool = g.selected >= procs, onClear = onTool;
    const int tiles = procs + toolTiles;
    const float tileW = std::min(200.f, (976 - (tiles - 1) * tileGap) / float(tiles));
    const float chainW = tiles * tileW + std::max(0, tiles - 1) * tileGap, left = 24 + (976 - chainW) / 2;
    const int removing = g.confirmRemove && procs ? std::clamp(g.selected, 0, procs - 1) : -1;
    {
      const float x = left + procs * (tileW + tileGap), cx = x + tileW / 2, cy = top + tileH / 2;
      const uint32_t ink = onClear ? Danger : Ash;
      if (onClear) box(x, top, tileW, tileH, Lit);
      frame(x, top, tileW, tileH, onClear ? 5 : 2, onClear ? ink : Line);
      // a bin: its lid and handle, its body, two ribs
      T(cx - 22, cy - 16, cx + 22, cy - 16, 4, ink);
      T(cx - 8, cy - 16, cx - 8, cy - 24, 4, ink); T(cx - 8, cy - 24, cx + 8, cy - 24, 4, ink); T(cx + 8, cy - 24, cx + 8, cy - 16, 4, ink);
      T(cx - 16, cy - 16, cx - 13, cy + 24, 4, ink); T(cx - 13, cy + 24, cx + 13, cy + 24, 4, ink); T(cx + 13, cy + 24, cx + 16, cy - 16, 4, ink);
      T(cx - 5, cy - 6, cx - 5, cy + 14, 3, ink); T(cx + 5, cy - 6, cx + 5, cy + 14, 3, ink);
    }
    // the names all at one size, the widest one's
    float named = Name;
    for (const auto &p : g.patch.chain) named = std::min(named, fitted(atticKindName(p.kind), Name, tileW - 14));
    for (int k = 0; k < procs; ++k) {
      const auto &p = g.patch.chain[size_t(k)];
      const uint32_t kc = KindColour[std::clamp(p.kind, 0, AtticKinds - 1)];
      const float x = left + k * (tileW + tileGap);
      const bool on = k == sel && !onTool;
      const uint32_t col = p.bypass ? dimmed(kc, .3f) : kc;
      if (k > 0) box(x - tileGap, top + tileH / 2 - 2, tileGap, 4, Line, 0);
      box(x, top, tileW, tileH, on ? dimmed(col, .24f) : Panel);
      if (onClear) frame(x, top, tileW, tileH, 4, Danger);   // (all of it goes)
      else if (on) frame(x, top, tileW, tileH, g.row < 0 ? 5 : 3, g.row < 0 ? Bone : col);
      if (k == removing) frame(x, top, tileW, tileH, 5, Danger);   // (what FUNC + DOWN would take away)
      centre(x, top + 52, tileW, atticKindName(p.kind), named, on ? Bone : col);
      // its units: a pip each, lit when on
      const int units = atticKind(p.kind).units;
      if (units > 0) {
        const float pw = std::min(13.f, (tileW - 20) / float(units)), from = x + (tileW - units * pw) / 2;
        for (int u = 0; u < units; ++u) box(from + u * pw, top + 72, std::max(2.f, pw - 3), 12, atticUnitOn(p, u) && !p.bypass ? unitColour(k, u) : Line, 2);
      }
      { bool held = false; for (const auto &h : g.patch.stick) held |= h.target == k; if (held) D(x + tileW - 14, top + 14, 5, Bone); }   // (the right stick moves something in it)
      if (p.bypass) T(x + 12, top + tileH / 2 - 14, x + tileW - 12, top + tileH / 2 - 14, 3, dimmed(Bone, .5f));
    }
    if (!procs) { centre(24, 400, 976, "EMPTY", 84, Ash); goto popups; }
    {
      const auto &p = g.patch.chain[size_t(sel)];
      const auto &def = atticKind(p.kind);
      const uint32_t kc = KindColour[std::clamp(p.kind, 0, AtticKinds - 1)];
      const auto fp = atticFieldParams(p.kind);
      const bool live = g.liveProcessor == sel && g.playing;
      // ---- the field
      const float fx = 24, fy = 144, fw = 836, fh = 416;
      box(fx, fy, fw, fh, Well);
      for (int k = 1; k < 4; ++k) box(fx + 16, fy + fh * k / 4, fw - 32, 1, 0x171c23, 0);   // (level lines)
      frame(fx, fy, fw, fh, 2, g.row == 0 ? kc : Line);
      std::array<float, AtticUnitsMax> ux{}, uy{}, ur{}, us{};
      std::array<bool, AtticUnitsMax> shown{};
      const bool bank = p.kind == Ak914;   // (914: its bands stand in their places, a fader each)
      const bool discs = def.units > 0 && (fp.x >= 0 || bank);
      if (discs) {
        for (int u = 0; u < std::min(def.units, AtticUnitsMax); ++u) {
          const bool on = atticUnitOn(p, u);
          shown[size_t(u)] = on || g.row == u + 1 || bank;
          auto val = [&](int which, int param) { return live ? g.live[size_t(u)][size_t(which)] : param >= 0 ? p.v[size_t(atticSlot(def, param, u))] : 0.f; };
          const float nx = bank ? float(u) / float(def.units - 1) : normAt(def, fp.x, val(0, fp.x)), ny = fp.y >= 0 ? normAt(def, fp.y, val(1, fp.y)) : 0.5f;
          const float ns = fp.size >= 0 ? normAt(def, fp.size, val(2, fp.size)) : 0.4f;
          float spread = 0;
          if (fp.spread >= 0) spread = std::fabs(val(3, fp.spread));
          else { const int gs = atticParamIndex(def, "spread"); if (gs >= 0) spread = p.v[size_t(atticSlot(def, gs))]; }
          ux[size_t(u)] = fx + 40 + (fw - 80) * std::clamp(nx, 0.f, 1.f);
          uy[size_t(u)] = fy + fh - 40 - (fh - 80) * std::clamp(ny, 0.f, 1.f);
          ur[size_t(u)] = 12 + 22 * std::clamp(ns, 0.f, 1.f);
          if (p.kind == AkMelt) ur[size_t(u)] = 14;   // (its length is its line's)
          if (bank) { ur[size_t(u)] = 17; spread = 0; uy[size_t(u)] = fy + fh - 60 - (fh - 100) * std::clamp(ny, 0.f, 1.f); }   // (SPREAD is the whole bank's: no halos)
          us[size_t(u)] = spread;
        }
      }
      if (!discs && def.count > 1) { ux[0] = fx + fw / 2; uy[0] = fy + fh / 2; }
      // ---- the modulators' threads into what they move here, under the units
      const bool stick = !g.patch.stick.empty();   // (the right stick has the top of the column, as a knob, while it holds something)
      const float mx = 942, my0 = stick ? 252 : 180, mgap = mods > 1 ? std::min(60.f, (544 - my0) / float(mods - 1)) : 0;
      const float gx = fx + 26, gy = fy + 62;   // where a wire into a global value lands
      bool globalWire = false;
      for (const auto &w : g.patch.wires) {
        if (w.toMod || w.target != sel || w.source < 0 || w.source >= mods) continue;
        int param = -1, unit = 0;
        for (int i = 0; i < def.count && param < 0; ++i)
          for (int u = 0; u < ((def.params[i].flags & ApfUnit) ? def.units : 1); ++u) if (atticSlot(def, i, u) == w.slot) { param = i; unit = u; break; }
        if (param < 0) continue;
        const uint32_t col = dimmed(ModColour[w.source % AtticModsMax], .6f + .25f * modPulse(w.source));   // (clear, a little under full: owner)
        const float sy = my0 + w.source * mgap;
        if ((def.params[param].flags & ApfUnit) && unit < AtticUnitsMax && shown[size_t(unit)] && (!bank || atticUnitOn(p, unit))) T(mx - 20, sy, ux[size_t(unit)], uy[size_t(unit)], 4, col);
        else if (!(def.params[param].flags & ApfUnit)) { T(mx - 20, sy, gx, gy, 4, col); globalWire = true; }
      }
      if (stick) {   // its threads, in white, into what it moves here; the knob, its turn round its rim
        constexpr float ky = 182, kr = 26;
        for (const auto &h : g.patch.stick) {
          if (h.target != sel) continue;
          int param = -1, unit = 0;
          for (int i = 0; i < def.count && param < 0; ++i)
            for (int u = 0; u < ((def.params[i].flags & ApfUnit) ? def.units : 1); ++u) if (atticSlot(def, i, u) == h.slot) { param = i; unit = u; break; }
          if (param < 0) continue;
          const uint32_t col = dimmed(Bone, .55f);
          if (!(def.params[param].flags & ApfUnit)) { T(mx - kr - 6, ky, gx, gy, 4, col); globalWire = true; }
          else if (unit < AtticUnitsMax && shown[size_t(unit)] && (!bank || atticUnitOn(p, unit))) T(mx - kr - 6, ky, ux[size_t(unit)], uy[size_t(unit)], 4, col);
        }
        R(mx, ky, kr, 4, dimmed(Bone, .55f));
        const float a = std::clamp(g.patch.stickTurn, -1.f, 1.f) * 2.4f;   // (straight up in the middle)
        T(mx + std::sin(a) * 6, ky - std::cos(a) * 6, mx + std::sin(a) * (kr - 4), ky - std::cos(a) * (kr - 4), 6, Bone);
      }
      if (globalWire) box(gx - 8, gy - 8, 16, 16, Bone, 4);
      for (int m = 0; m < mods; ++m) D(mx, my0 + m * mgap, 11 + 13 * modPulse(m), ModColour[m % AtticModsMax]);
      // ---- the units
      if (discs) {
        for (int u = 0; u < std::min(def.units, AtticUnitsMax); ++u) {
          if (!shown[size_t(u)]) continue;
          const bool on = atticUnitOn(p, u);
          const uint32_t col = unitColour(sel, u);
          const float x = ux[size_t(u)], y = uy[size_t(u)], r = ur[size_t(u)];
          if (bank) {   // 914: its fader, from the floor up, and its frequency under it
            const bool here = g.row == u + 1;
            if (on) T(x, fy + fh - 60, x, y, 8, dimmed(col, p.bypass ? .2f : .5f));
            const int hz = int(atti914Hz(u));
            centre(x - 30, fy + fh - 9, 60, hz >= 1000 ? std::to_string(hz / 1000) + (hz % 1000 ? "." + std::to_string(hz % 1000 / 100) : "") + "K" : std::to_string(hz), Small, here ? Bone : on ? Ash : dimmed(Ash, .5f));
          }
          if (p.kind == AkMelt) {   // MELT: its line across time and frequency, as the sound is read
            auto val = [&](int which, int param) { return live ? g.live[size_t(u)][size_t(which)] : p.v[size_t(atticSlot(def, param, u))]; };
            const float nx = normAt(def, fp.x, val(0, fp.x)), ny = normAt(def, fp.y, val(1, fp.y)), ns = normAt(def, fp.size, val(2, fp.size));
            const int an = atticParamIndex(def, "angle_"), ln = fp.size;
            const float turn = (p.v[size_t(atticSlot(def, an, u))] / 180 + .5f) * 3.14159265f, half = (def.params[ln].min + (def.params[ln].max - def.params[ln].min) * ns) * .70710678f;
            const float dn = nx * nx, hd = half * std::cos(turn), hf = half * std::sin(turn);
            float px = 0, py = 0;
            bool have = false;
            for (int k = 0; k <= 24; ++k) {
              const float t = float(k) / 12 - 1, d = dn + t * hd, f = ny + t * hf;
              const bool in = d >= 0 && d <= 1 && f >= 0 && f <= 1;
              const float qx = fx + 40 + (fw - 80) * std::sqrt(std::max(0.f, d)), qy = fy + fh - 40 - (fh - 80) * f;
              if (in && have) T(px, py, qx, qy, 6, dimmed(col, !on ? .25f : p.bypass ? .2f : .7f));
              px = qx; py = qy; have = in;
            }
          }
          if (!on) { R(x, y, r, 3, dimmed(col, .4f)); continue; }
          if (us[size_t(u)] > 0.02f) R(x, y, r + 6 + 34 * std::clamp(us[size_t(u)], 0.f, 1.f), 2, dimmed(col, p.bypass ? .2f : .5f));
          D(x, y, r, p.bypass ? dimmed(col, .3f) : col);
        }
        if (g.row > 0 && g.row - 1 < AtticUnitsMax) {
          const int u = g.row - 1;
          const float x = ux[size_t(u)], y = uy[size_t(u)], r = ur[size_t(u)];
          R(x, y, r + 7, 4, Bone);
          const std::string n = std::to_string(u + 1);
          if (bank) {}   // (its frequency is its name)
          else if (x + r + 60 < fx + fw) text(x + r + 14, y + 12, 60, n, Row, Bone); else ending(x - r - 14, y + 12, 60, n, Row, Bone);
        }
      } else if (def.count > 1) {
        // no units (GAIN): one disc, its size the first value
        const float q = atticToNorm(def.params[0], p.v[size_t(atticSlot(def, 0))]);
        D(ux[0], uy[0], 30 + 150 * q, p.bypass ? dimmed(kc, .3f) : kc);
      } else centre(fx, fy + fh / 2 + 28, fw, atticKindName(p.kind), 84, dimmed(kc, .4f));
      // PLAY, at the top left of the field: playing, or stopped
      if (g.playing) smoothShape(c, {{(fx + 18) * S, (fy + 18) * S}, {(fx + 40) * S, (fy + 31) * S}, {(fx + 18) * S, (fy + 44) * S}}, accent);
      else box(fx + 18, fy + 20, 22, 22, 0x3a424d, 3);
      if (p.kind == AkGong) if (const char *why = atticGongStatus()) centre(fx, fy + 84, fw, why, Name, why[0] == 'N' ? Danger : Ash);   // (its responses: being read, or not on the card)
      // ---- the strip: the row's values (the chain row: the chain's picture in words)
      const float sy = 584, sh = 168;
      if (g.row < 0) {
        box(24, sy, 976, sh, Panel);
        text(52, sy + 76, 560, std::string(atticKindName(p.kind)) + " " + std::to_string(sel + 1), 64, kc);
        text(52, sy + 130, 560, atticRecipeName(g.recipe), Row, Ash);
        if (def.units > 0) ending(968, sy + 114, 340, std::to_string(atticUnitsUsed(p)), 84, Bone);
      } else {
        int params[64];
        const int n = g.row > 0 ? atticUnitParams(p.kind, params, &p) : atticGlobalParams(p.kind, params, &p);
        const uint32_t col = g.row > 0 ? unitColour(sel, g.row - 1) : kc;
        valueStrip(sy, sh, def, params, n, std::max(0, g.row - 1), p.v.data(), g.focus, col);
      }
    }
    goto popups;
  }

  // ================================================================== MODULATORS
  if (e.page == Page::AtticMods) {
    text(24, 64, 700, "MODULATORS", Title, accent);
    const bool modTools = true, modPlus = mods < AtticModsMax;
    const bool onModMinus = modTools && g.modSelected == mods, onModPlus = modTools && modPlus && g.modSelected == mods + 1;
    for (int t = 0; t < (modTools ? (modPlus ? 2 : 1) : 0); ++t) {   // - and + at the top right
      const bool minus = t == 0, on = minus ? onModMinus : onModPlus;
      const float w = 110, h = 64, x = 1000 - (modPlus ? 2 : 1) * (w + 12) + 12 + t * (w + 12), y = 16;
      const uint32_t ink = on ? (minus ? Danger : Bone) : Ash;
      if (on) box(x, y, w, h, Lit);
      frame(x, y, w, h, on ? 4 : 2, on ? ink : Line);
      T(x + w / 2 - 18, y + h / 2, x + w / 2 + 18, y + h / 2, 6, ink);
      if (!minus) T(x + w / 2, y + h / 2 - 18, x + w / 2, y + h / 2 + 18, 6, ink);
    }
    if (!mods) { centre(24, 400, 976, "NONE", 84, Ash); goto popups; }
    const int modRemoving = onModMinus ? std::clamp(g.modRemoveTarget, 0, mods - 1) : -1;
    const int msel = onModMinus || onModPlus ? std::clamp(g.modRemoveTarget, 0, mods - 1) : std::clamp(g.modSelected, 0, mods - 1);
    const float top = 96, rowH = std::clamp(480.f / float(mods), 80.f, 120.f);   // (more than six: they scroll)
    const int shown = std::max(1, int(480 / rowH));
    const int first = std::clamp(msel - shown / 2, 0, std::max(0, mods - shown));
    for (int k = first; k < std::min(mods, first + shown); ++k) {
      const auto &m = g.patch.mods[size_t(k)];
      const float y = top + (k - first) * rowH, h = rowH - 8;
      const bool on = k == msel && !onModMinus && !onModPlus;
      const uint32_t col = ModColour[k % AtticModsMax];
      field(24, y, 976, h, on, col);
      if (k == modRemoving) frame(24, y, 976, h, 5, Danger);   // (what - takes away)
      D(62, y + h / 2, std::min(h / 2 - 8, 11 + 13 * modPulse(k)), col);
      text(100, y + h / 2 + 11, 210, atticModName(m.kind), 32, on ? Bone : Ash);
      // its trace: the last moments of its output
      const float tx = 324, tw = 300, th = h - 20, ty = y + 10;
      box(tx, ty, tw, th, Well, 4);
      box(tx + 6, ty + th * (1 - 1 / 1.5f), tw - 12, 1, Line, 0);   // (zero)
      float px = 0, py = 0;
      for (int i = 0; i < AtticTrace; ++i) {
        const int at = (g.traceAt + 1 + i) % AtticTrace;
        const float v = std::clamp(g.trace[size_t(k)][size_t(at)], -0.5f, 1.f);
        const float qx = tx + 8 + (tw - 16) * float(i) / float(AtticTrace - 1), qy = ty + 5 + (th - 10) * (1 - (v + 0.5f) / 1.5f);
        if (i) T(px, py, qx, qy, 3, col);
        px = qx; py = qy;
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
      constexpr float chipH = 32;
      float cy = y + 8;
      for (const auto &ch : chips) {
        const std::string s = ch.first + (ch.second > 1 ? " x" + std::to_string(ch.second) : "");
        const float cw = std::min(344.f, smoothWidth(s, 22 * S) / S + 20);
        if (cx + cw > 992) { cx = 646; cy += chipH + 6; }
        if (cy + chipH > y + h - 2) break;
        box(cx, cy, cw, chipH, dimmed(col, .3f), 4);
        text(cx + 10, cy + 24, cw - 16, s, 22, Bone);
        cx += cw + 6;
      }
    }
    if (first > 0) box(1006, top, 4, 40, Ash, 2);
    if (first + shown < mods) box(1006, top + 432, 4, 40, Ash, 2);
    // the strip: the chosen modulator's values
    const auto &m = g.patch.mods[size_t(msel)];
    const auto &def = atticModKindDef(m.kind);
    int params[64], n = 0;
    for (int i = 0; i < def.count && n < 64; ++i) params[n++] = i;
    valueStrip(584, 168, def, params, n, 0, m.v.data(), g.modFocus, ModColour[msel % AtticModsMax]);
    goto popups;
  }

  // ================================================================== SNAPSHOTS
  if (e.page == Page::AtticSnapshots) {
    text(24, 64, 600, "SNAPSHOTS", Title, accent);
    if (g.activeSnap >= 0 && g.snap[size_t(g.activeSnap)]) ending(1000, 64, 240, std::to_string(g.activeSnap + 1), Title, Bone);
    constexpr float gap = 8, cw = 115, ch = 74;
    for (int k = 0; k < AtticSnapshots; ++k) {
      const auto &sn = g.snap[size_t(k)];
      const float x = 24 + (k % 8) * (cw + gap), y = 106 + (k / 8) * (ch + gap);
      const bool on = k == g.snapSlot, active = k == g.activeSnap && sn;
      box(x, y, cw, ch, sn ? (active ? dimmed(accent, .35f) : Panel) : Well);
      if (on) frame(x, y, cw, ch, 4, accent);
      centre(x, sn ? y + 32 : y + ch / 2 + 11, cw, std::to_string(k + 1), sn ? 28 : 32, on ? Bone : sn ? 0xd8d2cc : 0x3a4048);
      if (!sn) continue;
      // its chain, as coloured bars, and its modulators
      const int n = int(sn->patch.chain.size()), m = int(sn->patch.mods.size());
      const float bw = (cw - 20) / float(std::max(1, n)), mw = std::min(10.f, (cw - 20) / float(std::max(1, m)));
      for (int i = 0; i < n; ++i) box(x + 10 + i * bw, y + 40, std::max(3.f, bw - 3), 12, KindColour[std::clamp(sn->patch.chain[size_t(i)].kind, 0, AtticKinds - 1)], 3);
      for (int i = 0; i < m; ++i) D(x + cw / 2 + (float(i) - float(m - 1) / 2) * mw, y + 60, 3, ModColour[i % AtticModsMax]);
      if (sn->playing) box(x + 10, y + ch - 7, cw - 20, 4, accent, 2);
    }
    if (g.morphProgress >= 0 && g.morphToSnap >= 0 && g.morph > 0) {   // a morph under way: the slot it left, how far it is, the slot it goes to
      const float q = std::clamp(g.morphProgress, 0.f, 1.f), oy = 676, oh = 84;   // (over the last row alone)
      box(24, oy, 976, oh, 0x0d0f13); frame(24, oy, 976, oh, 3, accent);
      auto slotTile = [&](float x, int slot, float there) {   // (as bright as there is of it)
        box(x, oy + 12, 112, oh - 24, dimmed(accent, .12f + .38f * there));
        centre(x, oy + 56, 112, slot >= 0 ? std::to_string(slot + 1) : "LIVE", Name, dimmed(Bone, .45f + .55f * there));
      };
      slotTile(42, g.morphFromSnap, 1 - q);
      slotTile(870, g.morphToSnap, q);
      bar(178, oy + oh / 2 - 7, 668, 14, q, accent);
      D(178 + 14 + 640 * q, oy + oh / 2, 14, Bone);
    }
    goto popups;
  }

  // ================================================================== SESSIONS
  if (e.page == Page::AtticSessions) {
    text(24, 64, 600, "SESSIONS", Title, accent);
    if (g.activeSession >= 0) ending(850, 64, 240, std::to_string(g.activeSession + 1), Title, Bone);
    {   // + : a blank session
      const float px = 885, py = 18, pw = 115, ph = 72;
      const bool pon = g.sessionNew;
      box(px, py, pw, ph, pon ? dimmed(accent, .35f) : Panel);
      T(px + pw / 2 - 18, py + ph / 2, px + pw / 2 + 18, py + ph / 2, 6, pon ? Bone : accent);
      T(px + pw / 2, py + ph / 2 - 18, px + pw / 2, py + ph / 2 + 18, 6, pon ? Bone : accent);
      if (pon) frame(px, py, pw, ph, 4, accent);
    }
    constexpr float top = 106, gap = 8, cellW = 115, cellH = 74;
    for (int k = 0; k < AtticSessionSlots; ++k) {
      const float x = 24 + (k % 8) * (cellW + gap), y = top + (k / 8) * (cellH + gap);
      const bool full = g.sessionState[size_t(k)] == 1, on = k == g.sessionSlot && !g.sessionNew;
      box(x, y, cellW, cellH, full ? dimmed(accent, .35f) : Panel);
      if (k == g.activeSession) box(x + 10, y + cellH - 12, cellW - 20, 5, Bone, 2);
      if (on) frame(x, y, cellW, cellH, 4, accent);
      centre(x, y + cellH / 2 + 11, cellW, std::to_string(k + 1), 32, on ? Bone : full ? 0xf4c6d6 : Ash);
    }
    goto popups;
  }

  // ================================================================== SETTINGS: SESSION, MORPH, REVERB, SPEAKERS (a seat: its TRACK)
  if (e.page == Page::AtticSettings) {
    // the mark in line: the roof, the walls, the window
    T(30, 56, 64, 26, 5, accent); T(64, 26, 98, 56, 5, accent); T(40, 52, 40, 92, 5, accent); T(40, 92, 88, 92, 5, accent); T(88, 92, 88, 52, 5, accent);
    R(64, 62, 11, 5, accent);
    // standalone: F1 / F2 between the tabs
    const int ntabs = e.inParliament() ? 1 : int(AtticSettingsTabs), tab = ntabs > 1 ? std::clamp(g.settingsTab, 0, ntabs - 1) : 0;
    const bool speakersTab = tab == AtbSpeakers, reverbTab = tab == AtbReverb, morphTab = tab == AtbMorph;
    text(124, 78, 310, e.inParliament() ? "TRACK" : speakersTab ? "SPEAKERS" : reverbTab ? "REVERB" : morphTab ? "MORPH" : "SETTINGS", Title, accent);
    if (ntabs > 1) {
      const char *names[] = {"SETUP", "MORPH", "VERB", "SPKR"};   // (five letters at most: one size for all)
      const float w = 130, x0 = 1000 - ntabs * (w + 8) + 8;
      for (int t = 0; t < ntabs; ++t) {
        const bool on = t == tab;
        box(x0 + t * (w + 8), 34, w, 56, on ? accent : Panel);
        centre(x0 + t * (w + 8), 71, w, names[t], Tab, on ? 0x0b0d11 : Ash);
      }
    }
    if (morphTab) {   // a time each: how long a snapshot recalled, or a draw, takes to become what it is
      constexpr float gap = 12, last = 132, h = (768 - 120 - 12 - last - gap * float(AtticMorphs)) / float(AtticMorphs);
      const int chosen = std::clamp(g.morphField, 0, AtticMorphRows - 1);
      for (int k = 0; k < AtticMorphs; ++k) {
        const bool on = k == chosen;
        const float y = 120 + float(k) * (h + gap), v = k == AmtRandom ? g.randomMorph : g.morph;
        field(24, y, 976, h, on, accent);
        text(56, y + 54, 880, atticMorphName(k), Row, on ? accent : Ash);
        text(56, y + 146, 880, shownValue(atticMorphText(v)), 84, on ? Bone : Ash);
        bar(56, y + h - 52, 912, 22, v > 0 ? std::max(.01f, atticMorphNorm(v)) : 0.f, on ? accent : dimmed(accent, .5f));
      }
      {   // PITCH GLIDE: two notes, a slope between them (ON) or a step (OFF)
        const bool on = chosen == AtticMorphGlideRow;
        const float y = 120 + (h + gap) * float(AtticMorphs), lo = y + last - 42, hi = y + 42;
        field(24, y, 976, last, on, accent);
        text(56, y + last / 2 + 12, 440, "PITCH GLIDE", Row, on ? accent : Ash);
        const uint32_t ink = on ? accent : dimmed(accent, .65f);
        T(560, lo, 640, lo, 8, ink); T(700, hi, 780, hi, 8, ink);
        if (g.pitchGlide) T(640, lo, 700, hi, 8, ink);
        ending(968, y + last / 2 + 18, 170, g.pitchGlide ? "ON" : "OFF", 52, on ? Bone : Pale);
      }
      goto popups;
    }
    if (reverbTab) {   // six bars: DECAY, PREDELAY, WIDTH, LOW, HIGH, LEVEL
      const float gap = 10, h = (768 - 112 - 16 - gap * (AtticReverbFields - 1)) / float(AtticReverbFields);
      for (int k = 0; k < AtticReverbFields; ++k) {
        const bool on = k == std::clamp(g.reverbField, 0, AtticReverbFields - 1);
        const float y = 112 + k * (h + gap);
        const int v = atticReverbField(const_cast<AtticReverb &>(g.reverb), k);
        field(24, y, 976, h, on, accent);
        text(56, y + h / 2 + 12, 270, atticReverbFieldName(k), Row, on ? accent : Ash);
        ending(500, y + h / 2 + 15, 160, std::to_string(v) + "%", Name, on ? Bone : Pale);
        bar(548, y + h / 2 - 9, 420, 18, float(v) / 100, on ? accent : dimmed(accent, .5f));
      }
      goto popups;
    }
    if (speakersTab) {   // every output there is and the channel it plays (the same tab in every appliance)
      float meters[SpeakerOutputs];for (int k = 0; k < SpeakerOutputs; ++k) meters[k] = speakerMeters()[size_t(k)].load(std::memory_order_relaxed);
      drawSpeakersTab(c, e.speakerMap, g.outboxField, accent, meters, 112, true);
      goto popups;
    }
    int fields[8];
    const int nf = atticSettingFields(e.inParliament(), fields);
    const float gap = nf > 7 ? 8 : 12, h = (768 - 120 - 12 - gap * float(nf - 1)) / float(nf);
    for (int k = 0; k < nf; ++k) {
      const int f = fields[k];
      const bool on = k == std::clamp(g.settingsField, 0, nf - 1);
      const float y = 120 + k * (h + gap);
      field(24, y, 976, h, on, accent);
      const char *name = f == AsfMorph ? "SNAP MORPH" : f == AsfRandomMorph ? "RANDOM MORPH" : f == AsfPitchGlide ? "PITCH GLIDE" : f == AsfOutput ? (e.inParliament() ? "LEVEL" : "OUTPUT") : f == AsfPan ? "PAN" : f == AsfDelay ? "DELAY" : f == AsfRouting ? "ROUTING" : "REVERB";
      char b[32];
      float q = 0;
      bool bipolar = false;
      switch (f) {
        case AsfMorph: std::snprintf(b, sizeof b, "%s", atticMorphText(g.morph).c_str()); q = atticMorphNorm(g.morph); break;
        case AsfRandomMorph: std::snprintf(b, sizeof b, "%s", atticMorphText(g.randomMorph).c_str()); q = atticMorphNorm(g.randomMorph); break;
        case AsfPitchGlide: std::snprintf(b, sizeof b, "%s", g.pitchGlide ? "ON" : "OFF"); q = g.pitchGlide ? 1.f : 0.f; break;
        case AsfOutput: std::snprintf(b, sizeof b, "%d%%", int(std::lround(g.level * 100))); q = g.level; break;
        case AsfPan: { const int p = int(std::lround(g.pan * 100)); if (p == 0) std::snprintf(b, sizeof b, "CENTRE"); else std::snprintf(b, sizeof b, "%s %d", p < 0 ? "L" : "R", std::abs(p)); q = g.pan; bipolar = true; break; }
        case AsfDelay: std::snprintf(b, sizeof b, "%d%%", int(std::lround(g.delaySend * 100))); q = g.delaySend; break;
        case AsfRouting: std::snprintf(b, sizeof b, "%s", atticRoutingName(g.routing)); q = float(g.routing + 1) / float(AtticRoutings); break;
        default: std::snprintf(b, sizeof b, "%d%%", int(std::lround(g.reverbSend * 100))); q = g.reverbSend; break;
      }
      const std::string value = shownValue(b);
      const uint32_t ink = on ? accent : dimmed(accent, .5f);
      if (nf > 4) {   // (a seat's eight rows: the name, the value and the bar side by side)
        text(52, y + h / 2 + 10, 270, name, 30, on ? accent : Ash);
        ending(540, y + h / 2 + 12, 210, value, Row, on ? Bone : Pale);
        bar(580, y + h / 2 - 8, 388, 16, q, ink, bipolar);
        continue;
      }
      text(56, y + 60, 880, name, Row, on ? accent : Ash);
      text(56, y + 158, 900, value, 84, on ? Bone : Ash);
      bar(56, y + h - 60, 912, 22, q, ink, bipolar);
    }
    goto popups;
  }

  // ================================================================== PERFORMANCE (Brick Pro: the side button)
  if (e.page == Page::AtticPerf && e.atticPerf) {
    const auto &pf = *e.atticPerf;
    const int lanes = atticPerfLanes(pf), modeRows = (AtticPerfTiles + 2) / 3, paceRow = 1 + modeRows;
    const int row = std::clamp(pf.row, 0, paceRow);
    text(24, 64, 600, "PERFORMANCE", Title, PerfRed);
    ending(1000, 64, 400, pf.mode >= 0 ? atticGateModeName(pf.mode) : "", Title, Bone);
    auto lv = [&](int lane) { return float(pf.level[size_t(std::clamp(lane, 0, AtticPerfLanes - 1))]) / 255.f; };
    // ---- the channels: a tile each, as bright as its gate is open; muted by hand: crossed
    {
      const float gap = 12, y = 92, h = 144, w = (976 - gap * float(lanes - 1)) / float(lanes);
      for (int k = 0; k < lanes; ++k) {
        const float x = 24 + k * (w + gap), q = lv(k);
        const uint32_t col = speakerChannelColour(atticPerfLaneChannel(pf, k));
        const bool held = pf.held >> k & 1, on = row == 0 && pf.col == k;
        box(x, y, w, h, held ? Well : dimmed(col, .12f + .78f * q));
        centre(x, y + h / 2 + 26, w, std::to_string(atticPerfLaneChannel(pf, k)), 76, held ? dimmed(col, .5f) : q > .5f ? Ink : Bone);
        if (held) { T(x + 22, y + 22, x + w - 22, y + h - 22, 8, dimmed(col, .7f)); T(x + w - 22, y + 22, x + 22, y + h - 22, 8, dimmed(col, .7f)); }
        if (on) frame(x, y, w, h, 5, Bone);
      }
    }
    // ---- the MODE tiles, three across: the one playing lit, its dots the gates now; the others their idea
    {
      const float gap = 12, top = 256, h = 116, w = (976 - gap * 2) / 3;
      static const uint8_t idea[AtticPerfTiles] = {0xb2, 0x04, 0x55, 0x20, 0xd6, 0x07, 0xad, 0x00, 0xff};
      for (int t = 0; t < AtticPerfTiles; ++t) {
        const float x = 24 + (t % 3) * (w + gap), y = top + (t / 3) * (h + gap);
        const bool playing = t == pf.mode || (t == AgmOpen && pf.mode < 0), on = row == 1 + t / 3 && pf.col == t % 3;
        box(x, y, w, h, playing ? dimmed(PerfRed, .28f) : Panel);
        centre(x, y + 48, w, atticGateModeName(t), 36, playing ? Bone : on ? Pale : Ash);
        const int n = lanes;
        const float dg = std::min(34.f, (w - 40) / float(n)), dx = x + w / 2 - dg * float(n - 1) / 2, dy = y + 86;
        for (int k = 0; k < n; ++k) {
          const float q = t == pf.mode ? lv(k) : float(idea[t] >> (k % 8) & 1);
          const uint32_t col = speakerChannelColour(atticPerfLaneChannel(pf, k));
          if (t == AgmDrops && t != pf.mode) R(dx + k * dg, dy, 9, 3, dimmed(col, .6f));
          else if (q > .02f) D(dx + k * dg, dy, 4 + 7 * q, dimmed(col, playing ? .4f + .6f * q : .55f));
          else D(dx + k * dg, dy, 3, Line);
        }
        if (playing) frame(x, y, w, h, 3, PerfRed);
        if (on) frame(x, y, w, h, 5, Bone);
      }
    }
    // ---- PACE: slow at the left, frantic at the right
    {
      const float y = 656, h = 92;
      const bool on = row == paceRow;
      box(24, y, 976, h, on ? Lit : Panel);
      text(52, y + 58, 200, "PACE", Row, on ? PerfRed : Ash);
      bar(220, y + h / 2 - 10, 740, 20, std::max(.01f, pf.pace), on ? PerfRed : dimmed(PerfRed, .5f));
      if (on) frame(24, y, 976, h, 5, Bone);
    }
    goto popups;
  }

popups:
  if (e.atticPerfOn()) frame(2, 2, 1020, 764, 4, PerfRed);   // (PERFORMANCE on: the screen framed, on every page)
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
        box(24, 180, 976, 400, 0x0d0f13); frame(24, 180, 976, 400, 4, kc);
        text(60, 254, 600, std::string(atticKindName(q.kind)) + " " + std::to_string(g.selected + 1), Title, kc);
        text(60, 328, 400, word, Row, Ash);
        text(60, 440, 900, shownValue(atticValueText(def.params[pi], v)), 104, Bone);
        bar(60, 500, 904, 30, n, kc);
      } else if (q.kind == AkPlay && e.atticSounds && !e.atticSounds->empty()) {   // PLAY: LEVEL, SEND and its SAMPLE (name and shape), the row chosen lit
        box(0, 0, 1024, 768, Ink, 0);
        box(24, 24, 976, 720, 0x0d0f13); frame(24, 24, 976, 720, 4, kc);
        text(60, 88, 600, std::string(atticKindName(q.kind)) + " " + std::to_string(g.selected + 1), Title, kc);
        const int row = std::clamp(g.moduleRow, 0, 2);
        for (int r = 0; r < 2; ++r) {
          const int p = r ? si : pi;
          const bool on = r == row;
          const float v = q.v[size_t(atticSlot(def, p))], n = std::clamp(atticToNorm(def.params[p], v), 0.f, 1.f);
          const float y = 116 + r * 176;
          if (on) { box(44, y, 936, 164, Lit); frame(44, y, 936, 164, 3, kc); }
          text(72, y + 44, 400, r ? "SEND" : word, Row, on ? kc : Ash);
          text(72, y + 110, 860, shownValue(atticValueText(def.params[p], v)), 64, on ? Bone : Ash);
          bar(72, y + 132, 880, 18, n, on ? kc : dimmed(kc, .5f));
        }
        const AtticSoundEntry *now = nullptr;
        int at = -1;
        const auto &list = *e.atticSounds;
        for (size_t k = 0; k < list.size(); ++k) if (list[k].path == q.source) { now = &list[k]; at = int(k); break; }
        const bool on = row == 2;
        const float y = 468;
        if (on) { box(44, y, 936, 256, Lit); frame(44, y, 936, 256, 3, kc); }
        text(72, y + 44, 400, "SAMPLE", Row, on ? kc : Ash);
        if (at >= 0) ending(952, y + 44, 300, std::to_string(at + 1) + " / " + std::to_string(list.size()), Small, Ash);
        std::string name = now ? now->name : q.source.substr(q.source.find_last_of('/') + 1);
        text(72, y + 110, 860, name.empty() ? "NONE" : name, 64, on ? Bone : Ash);
        if (now) {   // its shape, as HARVESTER draws it
          const float wx = 72, ww = 880, mid = y + 186, hh = 52, cw = ww / 48;
          for (int k = 0; k < 48; ++k) {
            const float h = std::max(2.f, hh * float(now->peaks[size_t(k)]) / 255.f);
            box(wx + k * cw + 2, mid - h, cw - 4, 2 * h, on ? kc : dimmed(kc, .5f), 2);
          }
        }
        if (on) {   // LEFT / RIGHT walk the library
          T(60, y + 186, 50, y + 196, 4, Bone); T(60, y + 206, 50, y + 196, 4, Bone);
          T(964, y + 186, 974, y + 196, 4, Bone); T(964, y + 206, 974, y + 196, 4, Bone);
        }
      } else {   // a source: LEVEL and its REVERB SEND, the row chosen lit
        box(0, 560, 1024, 208, Ink, 0);   // (what shows under the panel's edge goes)
        box(24, 140, 976, 520, 0x0d0f13); frame(24, 140, 976, 520, 4, kc);
        text(60, 206, 600, std::string(atticKindName(q.kind)) + " " + std::to_string(g.selected + 1), Title, kc);
        for (int r = 0; r < 2; ++r) {
          const int p = r ? si : pi;
          const bool on = r == std::clamp(g.moduleRow, 0, 1);
          const float v = q.v[size_t(atticSlot(def, p))], n = std::clamp(atticToNorm(def.params[p], v), 0.f, 1.f);
          const float y = 240 + r * 205;
          if (on) { box(44, y, 936, 190, Lit); frame(44, y, 936, 190, 3, kc); }
          text(72, y + 48, 400, r ? "SEND" : word, Row, on ? kc : Ash);
          text(72, y + 124, 860, shownValue(atticValueText(def.params[p], v)), 76, on ? Bone : Ash);
          bar(72, y + 150, 880, 20, n, on ? kc : dimmed(kc, .5f));
        }
      }
    }
  }
  if (g.loading && e.page == Page::AtticChain && e.atticShelves && !e.atticShelves->empty()) {   // PLAY's LOAD: the folders, then a folder's samples
    const auto &shelves = *e.atticShelves;
    const int ns = int(shelves.size()), cur = std::clamp(g.loadShelf, 0, ns - 1);
    const uint32_t kc = KindColour[AkPlay];
    box(0, 0, 1024, 768, Ink, 0);
    // rows: seven around the cursor, a scroll bar when there are more
    auto rowsOf = [&](int count, int cursor, auto &&draw) {
      const int rows = 7, first = std::clamp(cursor - rows / 2, 0, std::max(0, count - rows));
      for (int i = first; i < count && i < first + rows; ++i) {
        const float y = 112 + (i - first) * 92;
        const bool on = i == cursor;
        field(24, y, 976, 82, on, kc);
        draw(i, y, on);
      }
      if (count > rows) { const float h = 640.f * rows / float(count), at = 112 + 640.f * float(first) / float(count); box(1008, at, 6, h, Ash, 3); }
    };
    if (g.loadFolder) {
      const auto groups = atticShelfGroups(shelves);
      int gi = 0;
      while (gi + 1 < int(groups.size()) && groups[size_t(gi + 1)].second <= cur) ++gi;
      const int firstTab = std::clamp(gi - 3, 0, std::max(0, int(groups.size()) - 4));   // (the groups as tabs, four at a time)
      for (int k = firstTab; k < int(groups.size()) && k < firstTab + 4; ++k) {
        const float x = 24 + (k - firstTab) * 246;
        const bool on = k == gi;
        field(x, 14, 238, 78, on, kc);
        centre(x, 66, 238, groups[size_t(k)].first, Name, on ? Bone : Ash);
      }
      const int first = groups[size_t(gi)].second, end = gi + 1 < int(groups.size()) ? groups[size_t(gi + 1)].second : ns;
      rowsOf(end - first, cur - first, [&](int i, float y, bool on) {
        const auto &shelf = shelves[size_t(first + i)];
        const uint32_t ink = on ? kc : dimmed(kc, .5f);
        if (shelf.entries.empty()) { R(74, y + 41, 20, 4, ink); T(60, y + 55, 88, y + 27, 4, ink); }   // (NONE: a circle struck through)
        else { box(48, y + 24, 22, 8, ink, 2); box(48, y + 30, 52, 34, ink, 3); }   // (a folder)
        text(124, y + 56, 700, shelf.name, Name, on ? Bone : Ash);
        if (!shelf.entries.empty()) ending(984, y + 54, 160, std::to_string(shelf.entries.size()), Row, on ? Bone : Ash);
      });
    } else {
      const auto &shelf = shelves[size_t(cur)];   // the folder's name between the arrows to the folders before and after
      field(24, 14, 976, 78, true, kc);
      T(60, 53, 76, 37, 5, Ash); T(60, 53, 76, 69, 5, Ash); T(964, 53, 948, 37, 5, Ash); T(964, 53, 948, 69, 5, Ash);
      centre(100, 66, 824, shelf.name, Name, Bone);
      const int n = int(shelf.entries.size());
      if (n) rowsOf(n, std::clamp(g.loadEntry, 0, n - 1), [&](int i, float y, bool on) {
        text(56, y + 56, 820, shelf.entries[size_t(i)].name, Name, on ? Bone : Ash);
        if (on && g.playing) {   // heard: three bars
          const float now = float(std::fmod(std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(), 10.0));
          for (int b = 0; b < 3; ++b) { const float hh = 18 + 22 * (.5f + .5f * std::sin(now * 9 + b * 1.7f)); box(920 + b * 22, y + 41 - hh / 2, 14, hh, kc, 3); }
        }
      });
    }
  }
  if (g.confirmRemove && e.page == Page::AtticChain && g.selected < procs) {   // FUNC + DOWN: remove this module?
    const auto &q = g.patch.chain[size_t(g.selected)];
    const uint32_t kc = KindColour[std::clamp(q.kind, 0, AtticKinds - 1)];
    box(124, 200, 776, 380, 0x0d0f13); frame(124, 200, 776, 380, 5, Danger);
    box(362, 240, 300, 140, dimmed(kc, .24f)); frame(362, 240, 300, 140, 4, kc);
    centre(362, 326, 300, std::string(atticKindName(q.kind)) + " " + std::to_string(g.selected + 1), 48, Bone);
    centre(124, 500, 776, "REMOVE?", 84, Danger);
  }
  if (g.picking && e.page == (g.pickMods ? Page::AtticMods : Page::AtticChain)) {   // the kind picker: three across, as the home screen; the processors in three tabs
    box(0, 560, 1024, 208, Ink, 0);   // (what shows under the panel's edge goes)
    box(24, 140, 976, 576, 0x0d0f13); frame(24, 140, 976, 576, 4, accent);
    int list[AtticKinds + AtticModKinds];
    const int kinds = atticPickerKinds(g.pickMods, list);   // (SPACE: the owner's Brick only)
    int at = 0;
    for (int k = 0; k < kinds; ++k) if (list[k] == g.pickItem) at = k;
    int first = 0, last = kinds - 1;
    float y0 = 160, h = 170;
    if (!g.pickMods) {   // GENS, FX, HYBRID (F1 / F2)
      const int tab = atticKindGroup(g.pickItem);
      first = last = at;
      while (first > 0 && atticKindGroup(list[first - 1]) == tab) --first;
      while (last + 1 < kinds && atticKindGroup(list[last + 1]) == tab) ++last;
      for (int t = 0; t < AtticGroups; ++t) {
        const float x = 48 + float(t) * 312;
        box(x, 160, 296, 64, t == tab ? accent : Panel);
        centre(x, 206, 296, atticGroupName(t), 40, t == tab ? 0x0b0d11 : Ash);
      }
      y0 = 240; h = 142;
    }
    const int here = last - first + 1, rows = (here + 2) / 3, top = std::clamp((at - first) / 3 - 2, 0, std::max(0, rows - 3));   // (three rows shown: they scroll)
    if (rows > 3) {   // where the rows shown sit among them all
      const float all = 3 * h + 32, th = all / float(rows);
      box(988, y0, 6, all, Line, 3); box(988, y0 + th * float(top), 6, th * 3, accent, 3);
    }
    for (int t = top * 3; t < std::min(here, (top + 3) * 3); ++t) {
      const int k = list[first + t];
      const float w = 296, x = 48 + float(t % 3) * (w + 16), y = y0 + float(t / 3 - top) * (h + 16);
      const bool on = k == g.pickItem;
      const uint32_t kc = g.pickMods ? ModColour[k] : KindColour[k];
      box(x, y, w, h, on ? dimmed(kc, .24f) : Panel);
      centre(x, y + h / 2 + 18, w, g.pickMods ? atticModName(k) : atticKindName(k), g.pickMods ? Name : 52, on ? Bone : kc);
      if (on) frame(x, y, w, h, 4, kc);
    }
  }
  if (e.atticStickBig && !g.patch.stick.empty()) {   // the right stick being turned: its knob, big, in the middle (owner)
    constexpr float kx = 512, ky = 360, kr = 170, reach = 2.4f;   // (reach: either way from straight up, as the small one)
    const float turn = std::clamp(g.patch.stickTurn, -1.f, 1.f), a = turn * reach;
    D(kx, ky, kr + 26, 0x0d0f13);
    R(kx, ky, kr + 26, 4, accent);
    auto arc = [&](float from, float to, float r, float t, uint32_t col) {   // (from straight up, clockwise positive)
      const int n = std::max(1, int(std::fabs(to - from) * 24));
      for (int i = 0; i < n; ++i) {
        const float a0 = from + (to - from) * float(i) / float(n), a1 = from + (to - from) * float(i + 1) / float(n);
        T(kx + std::sin(a0) * r, ky - std::cos(a0) * r, kx + std::sin(a1) * r, ky - std::cos(a1) * r, t, col);
      }
    };
    arc(-reach, reach, kr - 8, 10, Line);                // its whole travel
    if (std::fabs(turn) > .001f) arc(0, a, kr - 8, 14, Bone);   // and how far it is turned from the middle
    T(kx, ky - kr + 2, kx, ky - kr + 22, 4, Ash);        // (the middle)
    D(kx, ky, kr - 34, Panel);
    T(kx + std::sin(a) * 20, ky - std::cos(a) * 20, kx + std::sin(a) * (kr - 50), ky - std::cos(a) * (kr - 50), 16, Bone);
    D(kx, ky, 14, Bone);
  }
  if (popup) {
    const bool detail = e.noticeDetailSerial == e.noticeSerial && !e.noticeDetail.empty();
    const float y = 560, h = 200;
    box(24, y, 976, h, 0x0d0f13); frame(24, y, 976, h, 4, accent);
    if (detail) { text(60, y + 64, 900, e.notice, Row, Ash); text(60, y + 154, 900, shownValue(e.noticeDetail), 84, Bone); }
    else centre(24, y + h / 2 + 20, 976, e.notice, 56, Bone);
  }
}
} // namespace amalthea
