// GRANOLA's screens (docs/GRANOLA.md): the selected track's waveform is the picture, with its
// playhead and its grains; the ten parameters sit beneath it as bars. Big type, no instructions.
#include "core.hpp"
#include "granola.hpp"
#include "granola_synth.h"
#include "outbox.hpp"
#include "ui.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
namespace amalthea {

// Grains in a loose cloud above a wave, in a size x size square.
void drawGranolaMark(Canvas &c, int x, int y, int size, uint32_t accent) {
  const float u = size / 128.f;
  auto disc = [&](float cx, float cy, float r, uint32_t color) {
    for (int py = int(cy - r - 1); py <= int(cy + r + 1); ++py)
      for (int px = int(cx - r - 1); px <= int(cx + r + 1); ++px) {
        float dx = px + .5f - cx, dy = py + .5f - cy;
        if (dx * dx + dy * dy <= r * r) c.rect(px, py, 1, 1, color);
      }
  };
  static const float grains[][3] = {{30, 40, 9}, {52, 26, 12}, {78, 34, 10}, {100, 48, 8}, {44, 58, 7}, {66, 54, 9}, {88, 70, 6}, {24, 66, 5}, {112, 28, 5}, {60, 12, 5}};
  for (int i = 0; i < 10; ++i) disc(x + grains[i][0] * u, y + grains[i][1] * u, grains[i][2] * u, i % 3 ? accent : 0xf3ead8);
  for (int i = 0; i < 112; ++i) {
    float px = x + (8 + i) * u, py = y + (100 + 12 * std::sin(i * .11f) * std::sin(i * .031f + 1)) * u;
    c.rect(int(px), int(py - 2 * u), std::max(1, int(u + .5f)), std::max(2, int(4 * u)), 0xf3ead8);
  }
}

void drawGranolaUI(Canvas &c, const Editor &e) {
  c.rect(0, 0, c.w, c.h, 0);
  if (!e.granola) return;
  const auto &g = *e.granola;
  const float scale = c.w / 1024.f;
  auto X = [&](float n) { return int(n * scale); };
  auto box = [&](float x, float y, float w, float h, uint32_t color) { c.rect(X(x), X(y), std::max(1, X(w)), std::max(1, X(h)), color); };
  auto frame = [&](int x, int y, int w, int h, int t, uint32_t color) { box(x, y, w, t, color); box(x, y + h - t, w, t, color); box(x, y, t, h, color); box(x + w - t, y, t, h, color); };
  auto text = [&](int x, int y, int width, const std::string &s, int size, uint32_t color) { c.textFit(X(x), X(y), X(width), s, X(size), color); };
  auto centre = [&](int x, int y, int w, const std::string &s, int size, uint32_t color) {
    size = std::min(size, (w - 8) * 32 / (24 * std::max(1, int(s.size()))));
    text(x + (w - int(s.size()) * size * 24 / 32) / 2, y, w, s, size, color);
  };
  constexpr uint32_t accent = GranolaAccent, bright = 0xf6f1e7, dim = 0x8c8577, panel = 0x16130e, line = 0x2c271e, ink = 0x14100a;
  const int sel = g.selected;
  const auto &t = g.track[size_t(sel)];
  const bool popup = !e.notice.empty();

  // ---- track tabs: the number, big; a level bar beneath; the selected one filled.
  auto tabs = [&](int y) {
    for (int k = 0; k < GranolaTracks; ++k) {
      const int x = 24 + k * 164, w = 156;
      const bool on = k == sel, filled = g.track[size_t(k)].filled();
      box(x, y, w, 78, on ? accent : panel);
      centre(x, y + 8, w, std::to_string(k + 1), 48, on ? ink : filled ? bright : dim);
      // Playing: a small triangle in the corner.
      if (g.track[size_t(k)].playing) for (int r = 0; r < 22; ++r) box(x + 10, y + 14 + r, 1 + (r < 11 ? r : 22 - r) * 1.2f, 1, on ? ink : accent);
      float m = std::min(1.f, g.meter[size_t(k)] * 1.4f);
      if (m > .01f) box(x + 8, y + 68, (w - 16) * m, 5, on ? ink : accent);
      // OCTAVE moved: a small badge in the corner.
      if (const int o = g.track[size_t(k)].octave) text(x + w - 46, y + 8, 42, (o > 0 ? "+" : "") + std::to_string(o), 26, on ? ink : accent);
    }
  };

  // ================= SNAPSHOTS and SESSIONS: a grid of numbered cells, as in LIFEBLOOD
  if (e.page == Page::GranolaSnapshots || e.page == Page::GranolaSessions) {
    const bool snapshots = e.page == Page::GranolaSnapshots;
    const int count = snapshots ? GranolaSnapshots : GranolaSessionSlots, rows = count / 8, slot = snapshots ? g.snapshotSlot : g.sessionSlot;
    const int active = snapshots ? g.activeSnapshot : g.activeSession;
    text(24, 24, 700, snapshots ? "SNAPSHOTS" : "SESSIONS", 52, accent);
    if (active >= 0) text(760, 30, 240, std::to_string(active + 1), 44, bright);
    const int top = 112, cellW = 118, cellH = snapshots ? 150 : 76, gap = 4;
    for (int k = 0; k < count; ++k) {
      const int x = 24 + (k % 8) * (cellW + gap), y = top + (k / 8) * (cellH + gap);
      const bool full = snapshots ? g.stored[size_t(k)] : g.sessionState[size_t(k)] == 1, damaged = !snapshots && g.sessionState[size_t(k)] == 2;
      const bool on = k == slot;
      box(x, y, cellW, cellH, full ? 0x4a3a1c : damaged ? 0x4a1c1c : panel);
      if (k == active) box(x, y + cellH - 8, cellW, 8, bright);
      if (on) frame(x, y, cellW, cellH, 5, accent);
      centre(x, y + cellH / 2 - (snapshots ? 26 : 20), cellW, std::to_string(k + 1), snapshots ? 44 : 34, on ? bright : full ? 0xe6d2a8 : dim);
    }
    (void)rows;
    goto popups;
  }
  // ================= MIXER: a strip per track, the TRACKER's (a fader, its meter, MUTE and SOLO)
  if (e.page == Page::GranolaMixer) {
    text(24, 24, 700, "MIXER", 52, accent);
    const bool anySolo = g.anySolo();
    for (int k = 0; k < GranolaTracks; ++k) {
      const auto &tr = g.track[size_t(k)];
      const int x = 24 + k * 164, w = 156;
      const bool on = k == sel, heard = g.audible(k);
      box(x, 100, w, 650, on ? 0x2a2214 : panel);
      box(x, 100, w, 6, on ? accent : tr.filled() ? 0x6a5428 : line);
      centre(x, 114, w, std::to_string(k + 1), 52, on ? accent : tr.filled() ? bright : dim);
      if (tr.playing) for (int r = 0; r < 22; ++r) box(x + 12, 126 + r, 1 + (r < 11 ? r : 22 - r) * 1.2f, 1, accent);
      const float level = tr.value[GLevel];
      centre(x, 184, w, granolaParamValue(GLevel, level), 34, heard ? bright : dim);
      // The fader: a recessed rail with ticks (the long one at unity), a handle and the meter beside.
      const int top = 248, rail = 300, fy = top + int((1 - level) * rail);
      if (on && g.mixerField == 0) { frame(x + 18, top - 18, w - 36, rail + 36, 4, g.mixerEdit ? accent : dim); }
      box(x + 74, top, 8, rail, 0x050403);
      for (int tick = 0; tick <= 10; ++tick) box(x + 40, top + tick * rail / 10, 18, tick % 5 ? 1 : 2, line);
      box(x + 34, top + int(.25f * rail), 30, 3, dim);   // unity
      box(x + 50, fy - 8, 56, 16, heard ? (on ? accent : 0xc9a050) : 0x4a443a);
      box(x + 54, fy - 1, 48, 2, ink);
      const float m = std::min(1.f, g.meter[size_t(k)] * 1.4f);
      box(x + 120, top, 6, rail, line);
      if (m > .01f) box(x + 120, top + rail - int(m * rail), 6, int(m * rail), accent);
      for (int f = 1; f < 3; ++f) {
        const int y = 598 + (f - 1) * 72;
        const bool value = f == 1 ? tr.mute : tr.solo, focus = on && g.mixerField == f;
        if (focus) frame(x + 6, y - 6, w - 12, 64, 4, g.mixerEdit ? accent : dim);
        box(x + 12, y, w - 24, 52, value ? (f == 1 ? 0xc8643a : 0xd8c84a) : line);
        centre(x + 12, y + 9, w - 24, f == 1 ? "MUTE" : "SOLO", 32, value ? ink : bright);
      }
      if (anySolo && !tr.solo) box(x + 20, 230, w - 40, 3, dim);
    }
    goto popups;
  }
  // ================= SESSION SETTINGS: KEY, DELAY, REVERB
  if (e.page == Page::GranolaSessionSettings) {
    const int tabCount = granolaSettingsTabCount(g), tabW = 980 / tabCount;
    for (int k = 0; k < tabCount; ++k) {
      const bool on = k == g.settingsTab;
      box(24 + k * tabW, 14, tabW - 6, 78, on ? accent : panel);
      centre(24 + k * tabW, 24, tabW - 6, granolaSettingsTabName(k), 44, on ? ink : dim);
    }
    // OUTBOX: a source a row, the eight outputs across; where it goes is lit, with its level.
    if (g.settingsTab == GtOutbox) {
      const int rowH = 68, cellW = 88, x0 = 268;
      for (int f = 0; f < GranolaOutboxRows; ++f) {
        const int y = 108 + f * rowH;
        const bool on = g.settingsField == f;
        box(24, y, 976, rowH - 6, on ? 0x2a2214 : panel);
        if (on) frame(24, y, 976, rowH - 6, 4, accent);
        text(44, y + 12, 210, granolaSettingsFieldName(GtOutbox, f), 38, on ? accent : f < GranolaTracks ? bright : dim);
        const int dest = g.outbox[size_t(granolaOutboxSourceOfRow(f))];
        const uint8_t mask = outboxDestinationMask(dest);
        for (int o = 0; o < OutboxOutputs; ++o) {
          const int x = x0 + o * (cellW + 4);
          const bool lit = mask >> o & 1, joined = lit && (mask >> (o + 1) & 1) && dest >= OutboxFirstPair;
          box(x, y + 8, cellW + (joined ? 4 : 0), rowH - 22, lit ? (on ? accent : 0x8a6a2c) : line);
          centre(x, y + 12, cellW, std::to_string(o + 1), 34, lit ? ink : 0x4a443a);
          if (lit) { float m = std::min(1.f, g.outboxMeter[size_t(o)] * 1.4f); if (m > .01f) box(x + 6, y + rowH - 22, (cellW - 12) * m, 4, ink); }
        }
      }
      if (!g.outboxStatus.empty()) text(44, 724, 940, "OUTBOX 8  " + g.outboxStatus, 30, g.outboxStatus.rfind("OS ", 0) == 0 ? dim : 0xff7a4a);
      goto popups;
    }
    const int fields = granolaSettingsFields(g.settingsTab), rowH = g.settingsTab == GtKey ? 290 : 104;
    for (int f = 0; f < fields; ++f) {
      const int y = 112 + f * rowH;
      const bool on = g.settingsField == f;
      box(24, y, 976, rowH - 10, on ? 0x2a2214 : panel);
      if (on) frame(24, y, 976, rowH - 10, 5, accent);
      const std::string value = granolaSettingsValue(g, g.settingsTab, f);
      if (g.settingsTab == GtKey) {
        text(60, y + 20, 400, granolaSettingsFieldName(g.settingsTab, f), 40, on ? accent : dim);
        text(60, y + 86, 900, value, f ? 96 : 140, on ? bright : dim);
        continue;
      }
      text(52, y + 26, 300, granolaSettingsFieldName(g.settingsTab, f), 40, on ? accent : dim);
      const float bar = granolaSettingsBar(g, g.settingsTab, f);
      box(360, y + 38, 420, 18, line);
      if (granolaSettingsCentred(g.settingsTab, f)) {   // from the middle: left darker, right brighter
        const float mid = 360 + 210, to = 360 + 420 * bar;
        box(std::min(mid, to) - 3, y + 34, std::max(6.f, std::fabs(to - mid) + 6), 26, on ? accent : dim);
        box(mid - 2, y + 26, 4, 42, on ? bright : dim);
      } else box(360, y + 34, std::max(6.f, 420 * bar), 26, on ? accent : dim);
      text(810, y + 24, 180, value, 40, on ? bright : dim);
    }
    goto popups;
  }
  // ================= PICKER
  if (e.page == Page::GranolaPicker) {
    box(24, 14, 156, 78, accent);
    centre(24, 22, 156, std::to_string(sel + 1), 48, ink);
    if (!g.problem.empty()) { text(220, 30, 780, g.problem, 44, 0xff7a4a); goto popups; }
    for (int s = 0; s < int(g.shelves.size()) && s < 4; ++s) {
      const int first = std::max(0, g.shelf - 3), k = first + s;
      if (k >= int(g.shelves.size())) break;
      const bool on = k == g.shelf;
      box(200 + s * 202, 14, 192, 78, on ? 0x2a2214 : panel);
      if (on) frame(200 + s * 202, 14, 192, 78, 4, accent);
      centre(200 + s * 202, 26, 192, g.shelves[size_t(k)].name, 36, on ? bright : dim);
    }
    if (g.shelves.empty() || g.shelves[size_t(std::min<int>(g.shelf, int(g.shelves.size()) - 1))].entries.empty()) {
      drawGranolaMark(c, X(412), X(300), X(200), line);
      goto popups;
    }
    {
      const auto &list = g.shelves[size_t(g.shelf)].entries;
      const int rows = 7, first = std::clamp(g.entry - rows / 2, 0, std::max(0, int(list.size()) - rows));
      for (int i = first; i < int(list.size()) && i < first + rows; ++i) {
        const int y = 112 + (i - first) * 92;
        const bool on = i == g.entry;
        box(24, y, 976, 82, on ? 0x2a2214 : (i % 2 ? panel : 0x110f0b));
        if (on) frame(24, y, 976, 82, 5, accent);
        text(56, y + 14, 840, list[size_t(i)].name, 44, on ? bright : dim);
        if (on && !g.auditionPath.empty()) {   // a sounding speaker: three bars
          float now = float(std::fmod(std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(), 10.0));
          for (int b = 0; b < 3; ++b) { float hgt = 18 + 22 * (.5f + .5f * std::sin(now * 9 + b * 1.7f)); box(920 + b * 22, y + 41 - hgt / 2, 14, hgt, accent); }
        }
      }
      if (int(list.size()) > rows) {   // where in the list
        float h = 640.f * rows / float(list.size()), at = 112 + 640.f * float(first) / float(list.size());
        box(1006, at, 10, h, line);
      }
    }
    goto popups;
  }
  // ================= LFO page: LFOS and MATRIX (F1 / F2), the die top right
  if (e.page == Page::GranolaLfo) {
    // Tabs: the track's number, LFOS, MATRIX.
    box(24, 14, 120, 78, accent);
    centre(24, 22, 120, std::to_string(sel + 1), 48, ink);
    for (int k = 0; k < 2; ++k) {
      const bool on = k == g.lfoTab;
      box(156 + k * 300, 14, 288, 78, on ? 0x2a2214 : panel);
      if (on) frame(156 + k * 300, 14, 288, 78, 5, accent);
      centre(156 + k * 300, 24, 288, k ? "MATRIX" : "LFOS", 44, on ? bright : dim);
    }
    if (t.lfoOff) { box(756, 14, 128, 78, panel);frame(756, 14, 128, 78, 5, accent);centre(756, 24, 128, "OFF", 44, accent); }   // A held: switched off
    {   // the die: five pips; selected, it lights up
      const bool on = g.lfoRow < 0;
      const int x = 896, y = 14, s = 78;
      box(x, y, s, s, on ? accent : panel);
      if (on) frame(x, y, s, s, 4, bright);
      const uint32_t pip = on ? ink : dim;
      for (auto pt : {std::pair<int, int>{18, 18}, {60, 18}, {39, 39}, {18, 60}, {60, 60}}) box(x + pt.first - 6, y + pt.second - 6, 12, 12, pip);
    }
    const auto &now = g.lfoNow[size_t(sel)];
    // A shape's picture over one cycle (STEPS and DRIFT as a fixed pattern).
    auto wave = [&](int shape, float x, float y, float w, float h, uint32_t color) {
      static const float steps[] = {.4f, -.7f, .9f, -.2f, .6f, -.9f, .1f, .7f};
      for (int i = 0; i < int(w); i += 2) {
        const float ph = i / w;
        float v = shape == GLfoHold ? steps[int(ph * 8) % 8] : shape == GLfoDrift ? .8f * std::sin(ph * 6.283f * 1.3f + 1) * std::sin(ph * 6.283f * .45f + .3f)
                                                                                   : granolaLfoValue(shape, ph, 0, 0);
        box(x + i, y + h / 2 - v * (h / 2 - 3) - 2, 2, 5, color);
      }
    };
    if (g.lfoTab == 0) {
      static const char *fields[] = {"SHAPE", "RATE", "PHASE"};
      for (int k = 0; k < GranolaLfos; ++k) {
        const auto &l = t.lfo[size_t(k)];
        const int y = 104 + k * 164, h = 156;
        const bool off = l.shape == GLfoOff, mine = g.lfoRow >= 0 && g.lfoRow / 3 == k, paused = t.lfoOff;   // (switched off: drawn still and dim)
        box(24, y, 976, h, mine ? 0x221c12 : panel);
        // The number, then the shape's picture with a bright mark riding at its value now.
        text(44, y + 46, 60, std::to_string(k + 1), 64, off || paused ? line : accent);
        box(112, y + 14, 260, h - 28, 0x0e0c08);
        if (!off) {
          wave(l.shape, 120, y + 22, 244, h - 44, paused ? line : 0x9a8a6a);
          const float vy = y + 22 + (h - 44) / 2.f - now[size_t(k)] * ((h - 44) / 2.f - 3);
          if (!paused) box(352, vy - 8, 16, 16, bright);
        } else box(120, y + h / 2 - 2, 244, 4, line);
        for (int f = 0; f < 3; ++f) {
          const int fy = y + 8 + f * 48;
          const bool on = g.lfoRow == k * 3 + f;
          if (on) { box(392, fy, 600, 44, 0x2a2214); frame(392, fy, 600, 44, 4, accent); }
          text(408, fy + 7, 180, fields[f], 30, on ? accent : off && f ? line : dim);
          std::string value;float bar = -1;
          if (f == 0) value = granolaLfoShapeName(l.shape);
          else if (f == 1) { value = granolaRateText(l.rate); bar = std::log(l.rate / GranolaRateMin) / std::log(GranolaRateMax / GranolaRateMin); }
          else { value = std::to_string(int(std::lround(l.phase * 360))) + " DEG"; bar = l.phase; }
          if (bar >= 0) { box(600, fy + 16, 200, 12, line); box(600, fy + 14, std::max(4.f, 200 * bar), 16, on ? accent : off ? line : 0x9a8a6a); }
          text(f == 0 ? 600 : 816, fy + 7, f == 0 ? 380 : 170, value, 30, on ? bright : off ? line : dim);
        }
      }
    } else {
      // Columns: the four LFOs (their shape, small, moving); rows: the destinations.
      const int nameW = 300, cx = 24 + nameW + 8, cw = 164, top = 150, rh = 40;
      for (int c = 0; c < GranolaLfos; ++c) {
        const auto &l = t.lfo[size_t(c)];
        const bool off = l.shape == GLfoOff, paused = t.lfoOff;
        const int x = cx + c * (cw + 4);
        box(x, 104, cw, 40, panel);
        text(x + 10, 110, 40, std::to_string(c + 1), 30, off || paused ? line : g.lfoColumn == c ? accent : bright);
        if (!off) { wave(l.shape, x + 44, 108, cw - 54, 32, paused ? line : 0x9a8a6a); if (!paused) box(x + cw - 12, 124 - now[size_t(c)] * 13 - 3, 8, 8, bright); }
      }
      for (int r = 0; r < GranolaDests; ++r) {
        const int y = top + r * rh;
        const bool row = g.lfoRow == r, moving = t.modulates(r);
        box(24, y, nameW, rh - 4, row ? 0x2a2214 : panel);
        text(36, y + 6, nameW - 24, granolaDestName(r, t.mangling()), 26, row ? accent : moving ? bright : dim);
        for (int c = 0; c < GranolaLfos; ++c) {
          const int x = cx + c * (cw + 4), a = t.mod[size_t(r)][size_t(c)];
          const bool on = row && g.lfoColumn == c, editing = on && g.lfoEdit, off = t.lfo[size_t(c)].shape == GLfoOff || t.lfoOff;
          box(x, y, cw, rh - 4, editing ? accent : panel);
          if (on && !editing) frame(x, y, cw, rh - 4, 4, accent);
          const float bw = cw - 70.f, mid = x + 8 + bw / 2;
          box(x + 8, y + 15, bw, 6, editing ? ink : line);
          if (a) box(mid + std::min(0.f, a / 100.f * bw / 2), y + 11, std::max(4.f, std::fabs(a / 100.f) * bw / 2), 14, editing ? ink : off ? line : on ? accent : 0x9a8a6a);
          box(mid - 1, y + 7, 2, 22, editing ? ink : dim);
          if (a) text(x + cw - 58, y + 8, 56, (a > 0 ? "+" : "") + std::to_string(a), 22, editing ? ink : off ? line : bright);
        }
      }
    }
    goto popups;
  }
  // ================= TRACK SETTINGS
  if (e.page == Page::GranolaSettings) {
    tabs(14);
    auto percent = [](float v) { return std::to_string(int(std::lround(v * 100))) + "%"; };
    // The tabs (SHIFT + F1 / F2), under the tracks'.
    const int tab = granolaSettingTab(g.setting), tabW = 976 / GranolaTrackTabs;
    for (int k = 0; k < GranolaTrackTabs; ++k) {
      const bool here = k == tab;
      box(24 + k * tabW, 102, tabW - 6, 60, here ? accent : panel);
      centre(24 + k * tabW, 110, tabW - 6, granolaTrackTabName(k), 38, here ? ink : dim);
    }
    std::array<int, GranolaSettings> rows{};const int count = granolaSettingRows(t, tab, rows);
    for (int i = 0; i < count; ++i) {
      const int r = rows[size_t(i)], y = 176 + i * 98;
      const bool on = g.setting == r;
      // Shown quiet: the filter's settings with the filter off.
      const bool filterOff = (r == GsCutoff || r == GsResonance) && t.filter == GfOff;
      box(24, y, 976, 90, on ? 0x2a2214 : panel);
      if (on) frame(24, y, 976, 90, 5, accent);
      text(52, y + 22, 300, r == GsSample && t.synth ? "SYNTH" : granolaSettingName(r), 40, on ? accent : filterOff ? line : dim);
      std::string value;
      switch (r) {
      case GsSource: value = t.synth ? "SYNTH" : "SAMPLE"; break;
      case GsMode: value = t.mangling() ? "MANGLER" : "GRAINS"; break;
      case GsEngine: value = granolaSynthEngineName(t.syn.engine); break;
      case GsSample: value = t.synth ? granolaSynthRecipeName(t.syn) : t.name.empty() ? "EMPTY" : t.name; break;
      case GsTune: value = (t.tune > 0 ? "+" : "") + std::to_string(t.tune); break;
      case GsFine: value = (t.fine > 0 ? "+" : "") + std::to_string(t.fine); break;
      case GsPan: value = std::fabs(t.pan) < .01f ? "CENTRE" : (t.pan < 0 ? "L " : "R ") + percent(std::fabs(t.pan)); break;
      case GsWidth: value = percent(t.width); break;
      case GsRing: value = percent(t.ring); break;
      case GsFilter: value = granolaFilterName(t.filter); break;
      case GsCutoff: value = granolaCutoffText(t.cutoff); break;
      case GsResonance: value = percent(t.resonance); break;
      case GsDelay: value = percent(t.delay); break;
      case GsReverb: value = percent(t.reverb); break;
      case GsMinLoop: value = std::to_string(int(std::lround(granolaMinLoopSeconds(t.minLoop) * 1000))) + " MS"; break;
      case GsFadeIn: value = granolaFadeText(t.fadeIn); break;
      case GsFadeOut: value = granolaFadeText(t.fadeOut); break;
      }
      if (r == GsSource || r == GsEngine || r == GsSample || r == GsMode || r == GsTune || r == GsFine || r == GsFilter) text(360, y + 18, 620, value, 48, on ? bright : filterOff ? line : dim);
      else {   // a bar, and its number
        const float v = r == GsPan ? (t.pan + 1) / 2 : r == GsWidth ? t.width : r == GsRing ? t.ring : r == GsCutoff ? t.cutoff : r == GsResonance ? t.resonance : r == GsDelay ? t.delay : r == GsMinLoop ? float(t.minLoop) / (GranolaMinLoopSteps - 1)
                      : r == GsFadeIn ? float(t.fadeIn) / (GranolaFadeSteps - 1) : r == GsFadeOut ? float(t.fadeOut) / (GranolaFadeSteps - 1) : t.reverb;
        const uint32_t fill = on ? accent : filterOff ? line : dim;
        if (r == GsFadeIn || r == GsFadeOut) {   // the fade's shape: a ramp as long as it lasts
          const int x0 = 360, w = 440, h = 60, base = y + 75;
          box(x0, base, w, 2, line);
          const int len = std::max(4, int(w * v));
          for (int c = 0; c < len; ++c) {
            const float q = float(c + 1) / float(len), gain = q * q;
            const int x = r == GsFadeIn ? x0 + c : x0 + len - 1 - c;
            box(x, base - int(gain * h), 1, std::max(1, int(gain * h)), fill);
          }
          if (r == GsFadeIn) box(x0 + len, base - h, w - len, h, filterOff ? line : (on ? 0x5a4a2a : 0x3a3428));
        } else {
          box(360, y + 38, 440, 14, line);
          if (r == GsPan) box(360 + 220 + std::min(0.f, (v - .5f) * 440), y + 34, std::max(6.f, std::fabs(v - .5f) * 440), 22, fill);
          else box(360, y + 34, std::max(6.f, 440 * v), 22, filterOff && !on ? 0x3a3428 : fill);
        }
        text(830, y + 22, 160, value, 40, on ? bright : filterOff ? line : dim);
      }
    }
    goto popups;
  }
  // ================= TRACK
  {
    tabs(14);
    // ---- the waveform
    const int wx = 24, wy = 104, ww = 976, wh = 340;
    box(wx, wy, ww, wh, panel);
    const auto &live = g.live[size_t(sel)];
    const float head = g.head[size_t(sel)];
    if (t.peaks.empty()) {
      box(wx + 40, wy + wh / 2 - 2, ww - 80, 4, line);
      const bool busy = t.synth || g.loading;
      centre(wx, wy + wh / 2 - 90, ww, t.synth ? "RENDERING" : g.loading ? "LOADING" : "EMPTY", 56, busy ? accent : dim);
    } else {
      const int cols = int(t.peaks.size());
      const float colW = float(ww - 16) / float(cols);
      // The spray: where grains may start, around the playhead.
      const float spraySec = 2.f * live[GSpray] * live[GSpray];
      const float sprayShare = t.seconds > 0 ? float(spraySec / t.seconds) : 0;
      const float lo = live[GPosition] - sprayShare, hi = live[GPosition] + sprayShare;
      if (t.synth && !t.steps.empty() && t.stepTicks > 0) {
        // SYNTH: the line as a step sequence -- the beats and bars, each note a block at its pitch -- with
        // the sound's own contour faint behind it. The grains read the sound; the blocks show where its
        // notes fall.
        for (int i = 0; i < cols; ++i) {
          const float half = std::max(1.f, t.peaks[size_t(i)] * (wh / 2 - 14));
          box(wx + 8 + i * colW, wy + wh / 2 - half, std::max(1.f, colW - .5f), half * 2, 0x241f17);
        }
        int lowest = 1 << 20, highest = -(1 << 20);
        for (const auto &n : t.steps) { lowest = std::min(lowest, n.semitones); highest = std::max(highest, n.semitones); }
        const float span = float(std::max(highest - lowest, 7)), tw = float(ww - 16) / float(t.stepTicks);
        for (int b = 0; b < t.stepTicks; b += GranolaTicksPerBeat / 4) {
          const bool bar = b % GranolaTicksPerBar == 0, beat = b % GranolaTicksPerBeat == 0;
          box(wx + 8 + b * tw, wy + 54, bar ? 3 : beat ? 2 : 1, wh - 108, bar ? 0x5a5244 : beat ? 0x3a3428 : 0x2a251c);
        }
        for (const auto &n : t.steps) {
          const float at = (n.tick + .5f) / float(t.stepTicks);
          const bool near = at >= lo && at <= hi;
          const float y = wy + wh - 76 - (n.semitones - lowest) / span * (wh - 150);
          const float v = n.velocity / 127.f;
          box(wx + 8 + n.tick * tw + 1, y, std::max(6.f, n.duration * tw - 3), 20, near ? 0xe0b070 : (v > .7f ? 0x8a7a5a : 0x5a5244));
          box(wx + 8 + n.tick * tw + 1, y, 4, 20, near ? bright : 0x9a8a6a);
        }
      } else if (t.mangling()) {
        // MANGLER: the loop lit (round the end if it runs past it), cut into its pieces.
        const auto &mg = g.mangle[size_t(sel)];
        const float ls = mg.start, len = std::min(1.f, mg.length);
        auto inLoop = [&](float at) { float d = at - ls; d -= std::floor(d); return d < len; };
        for (int i = 0; i < cols; ++i) {
          const float at = (i + .5f) / float(cols);
          const float half = std::max(1.5f, t.peaks[size_t(i)] * (wh / 2 - 14));
          box(wx + 8 + i * colW, wy + wh / 2 - half, std::max(1.f, colW - .5f), half * 2, inLoop(at) ? 0xb09060 : 0x3a3428);
        }
        for (int k = 0; k <= mg.pieces; ++k) {
          float at = ls + len * k / float(std::max(1, mg.pieces));
          at -= std::floor(at);
          const bool edge = k == 0 || k == mg.pieces;
          box(wx + 8 + at * (ww - 16) - (edge ? 2 : 1), wy + (edge ? 30 : 60), edge ? 4 : 2, wh - (edge ? 60 : 120), edge ? accent : 0x8a7a5a);
        }
      } else
      for (int i = 0; i < cols; ++i) {
        const float at = (i + .5f) / float(cols);
        const bool near = at >= lo && at <= hi;
        const float half = std::max(1.5f, t.peaks[size_t(i)] * (wh / 2 - 14));
        box(wx + 8 + i * colW, wy + wh / 2 - half, std::max(1.f, colW - .5f), half * 2, near ? 0xb09060 : 0x5a5244);
      }
      // Recent grains: bright marks where they started, fading as they age.
      for (const auto &gr : g.grains[size_t(sel)]) {
        if (gr.age >= 1) continue;
        const float a = 1 - gr.age;
        const uint32_t col = (uint32_t(0xf6 * a + 0x16 * (1 - a)) << 16) | (uint32_t(0xd0 * a + 0x13 * (1 - a)) << 8) | uint32_t(0x80 * a + 0x0e * (1 - a));
        const float gx = wx + 8 + gr.at * (ww - 16);
        box(gx - 4, wy + 22 + (1 - a) * 40, 8, 26, col);
        box(gx - 4, wy + wh - 48 - (1 - a) * 40, 8, 26, col);
      }
      // The playhead (MANGLER: each voice's, the first brightest).
      if (t.mangling()) {
        const auto &mg = g.mangle[size_t(sel)];
        for (int k = mg.voices - 1; k >= 0; --k) {
          const float px = wx + 8 + mg.head[size_t(k)] * (ww - 16);
          const uint32_t col = k ? 0xc8b48a : bright;
          box(px - (k ? 2 : 3), wy + 6, k ? 4 : 6, wh - 12, col);
          box(px - 12, k == 1 ? wy + wh - 14 : wy + 6, 24, 8, col);
        }
      } else {
        const float px = wx + 8 + live[GPosition] * (ww - 16);
        box(px - 3, wy + 6, 6, wh - 12, bright);
        box(px - 12, wy + 6, 24, 8, bright);
      }
      (void)head;
      // The sample's name, and the session's key, small and quiet.
      text(wx + 16, wy + 10, 600, t.name, 28, dim);
    }
    // Playing: a triangle; stopped: a square (bottom-left of the waveform).
    if (t.playing) for (int r = 0; r < 36; ++r) box(wx + 18, wy + wh - 54 + r, 2 + (r < 18 ? r : 36 - r) * 1.3f, 1, accent);
    else box(wx + 18, wy + wh - 52, 30, 30, dim);
    {
      const std::string key = std::string(granolaRootName(g.root)) + " " + scaleName(g.scale);
      text(wx + ww - 16 - int(key.size()) * 28 * 24 / 32, wy + 10, 420, key, 28, g.keySet ? dim : line);
    }
    if (g.lifeblood) { box(wx + ww - 128, wy + wh - 50, 112, 36, 0x3fd9d0); centre(wx + ww - 128, wy + wh - 48, 112, "LB", 30, ink); }
    if (g.loading && !t.peaks.empty()) centre(wx, wy + wh / 2 - 40, ww, "LOADING", 56, accent);

    // ---- the parameters: two rows of five bars
    if (!popup)
      for (int cell = 0; cell < GranolaCells; ++cell) {
        const int own = granolaCellParam(cell, t.mangling());
        const int x = 24 + (cell % 5) * 198, y = 462 + (cell / 5) * 148, w = 188, h = 138;
        const bool on = granolaCellOf(g.param) == cell;
        // SHIFT on the selected cell shows (and edits) its second parameter: TONE, PAN.
        const int p = on ? granolaShifted(own, e.shift, t.mangling()) : own;
        box(x, y, w, h, on ? 0x2a2214 : panel);
        if (on) frame(x, y, w, h, 5, accent);
        if (p == GranolaWidthCell) {   // the spread: a span growing out from the centre
          text(x + 12, y + 10, w - 24, "WIDTH", 28, accent);
          const int bx = x + 12, by = y + 64, bw = w - 24, bh = 22;
          box(bx, by, bw, bh, line);
          box(bx + bw / 2 - std::max(2.f, t.width * bw / 2), by, std::max(4.f, t.width * bw), bh, accent);
          box(bx + bw / 2 - 1, by - 6, 3, bh + 12, dim);
          text(x + 12, y + 96, w - 24, t.width < .01f ? "MONO" : std::to_string(int(std::lround(t.width * 100))) + "%", 28, bright);
          continue;
        }
        if (p == GranolaPanCell) {
          text(x + 12, y + 10, w - 24, "PAN", 28, accent);
          const int bx = x + 12, by = y + 64, bw = w - 24, bh = 22;
          box(bx, by, bw, bh, line);
          box(bx + bw / 2 + std::min(0.f, t.pan * bw / 2), by, std::max(4.f, std::fabs(t.pan) * bw / 2), bh, accent);
          box(bx + bw / 2 - 1, by - 6, 3, bh + 12, dim);
          const std::string value = std::fabs(t.pan) < .01f ? "CENTRE" : (t.pan < 0 ? "L " : "R ") + std::to_string(int(std::lround(std::fabs(t.pan) * 100))) + "%";
          text(x + 12, y + 96, w - 24, value, 28, bright);
          continue;
        }
        text(x + 12, y + 10, w - 24, granolaParamName(p), 28, on ? accent : dim);
        if (p == MgDirection || p == MgVoices) {   // pictures, not bars: the way it reads, the voices sounding
          const uint32_t col = on ? accent : 0x9a8a6a;
          const int bx = x + 12, by = y + 52, bw = w - 24, bh = 40, mid = by + bh / 2;
          auto arrow = [&](int x0, int x1, bool head) {   // a shaft from x0 to x1, its head at x1
            box(std::min(x0, x1), mid - 3, std::abs(x1 - x0), 6, col);
            if (head) for (int r = 0; r < 16; ++r) { const int hx = x1 > x0 ? x1 - 16 : x1 + 15 - r; box(hx, mid - 16 + r, r + 1, 1, col); box(hx, mid + 16 - r, r + 1, 1, col); }
          };
          if (p == MgDirection) {
            switch (granolaMangleDirection(t.at(p))) {
            case MdForward: arrow(bx, bx + bw, true); break;
            case MdReverse: arrow(bx + bw, bx, true); break;
            case MdPingPong: arrow(bx + bw / 2, bx + bw, true); arrow(bx + bw / 2, bx, true); break;
            default: for (int k = 0; k < 7; ++k) box(bx + k * bw / 7 + (k % 2) * 6, mid - 14 + (k * 37 % 5) * 6, 10, 10, col); break;
            }
          } else for (int k = 0; k < 3; ++k) box(bx + k * (bw / 3), by + 4, bw / 3 - 10, bh - 8, k < granolaMangleVoices(t.at(p)) ? col : line);
          text(x + 12, y + 96, w - 24, granolaParamValue(p, t.at(p)), 28, on ? bright : dim);
          if (t.modulates(granolaDestOfParam(p))) for (int i = 0; i < 28; ++i) box(x + w - 46 + i, y + 26 + 7 * std::sin(i * .45f), 2, 3, bright);
          continue;
        }
        const float base = t.at(p), now = p == GPosition || p == MgPosition ? (p == MgPosition ? (t.playing ? g.mangle[size_t(sel)].start : base) : live[GPosition]) : live[size_t(p)];
        const bool centred = p == GTone || p == GScan || p == GPitch || p == MgTravel;
        const int bx = x + 12, by = y + 64, bw = w - 24, bh = 22;
        box(bx, by, bw, bh, line);
        const float shown = p == GPosition || p == MgPosition ? now : base;
        if (centred) box(bx + bw / 2 + std::min(0.f, (shown - .5f) * bw), by, std::max(4.f, std::fabs(shown - .5f) * bw), bh, on ? accent : 0x9a8a6a);
        else box(bx, by, std::max(4.f, shown * bw), bh, on ? accent : 0x9a8a6a);
        if (centred) box(bx + bw / 2 - 1, by - 6, 3, bh + 12, dim);
        // An LFO moving it: a bright marker riding on the bar, and a small wave by the name.
        bool moved = false;
        moved = t.modulates(granolaDestOfParam(p));
        if (moved) {
          box(bx + now * bw - 3, by - 8, 6, bh + 16, bright);
          for (int i = 0; i < 28; ++i) box(x + w - 46 + i, y + 26 + 7 * std::sin(i * .45f), 2, 3, bright);
        }
        const std::string value = granolaParamValue(g, sel, p, p == GPosition || p == MgPosition ? now : base);
        text(x + 12, y + 96, w - 24, value, 28, on ? bright : dim);
      }
  }
popups:
  // Value popups sit over the parameters, never over the waveform: the name, then the value large.
  if (popup) {
    const bool detail = e.noticeDetailSerial == e.noticeSerial && !e.noticeDetail.empty();
    const int y = e.page == Page::GranolaTrack ? 462 : 470, h = e.page == Page::GranolaTrack ? 286 : 280;
    box(24, y, 976, h, accent);
    box(30, y + 6, 964, h - 12, 0x14110c);
    // A parameter's popup also carries its bar, so a change can be seen as well as read.
    const bool bar = detail && e.page == Page::GranolaTrack && g.shownSerial == e.noticeSerial && g.shown != -2;
    if (bar && g.shown == GranolaOctaveCell) {
      // OCTAVE: an arrow the way it moved (a bar at the limit), the octave large, and the seven places.
      const int ax = 120, ay = y + 40, aw = 150, ah = 150;
      if (g.octaveMove) for (int r = 0; r < ah / 2; ++r) {   // the head
        const int yy = g.octaveMove > 0 ? ay + r : ay + ah - 1 - r, half = r * aw / ah;
        box(ax + aw / 2 - half, yy, 2 * half + 1, 1, accent);
      }
      if (g.octaveMove) box(ax + aw / 2 - 22, g.octaveMove > 0 ? ay + ah / 2 : ay + 8, 44, ah / 2 - 8, accent);   // the shaft
      else box(ax, ay + ah / 2 - 12, aw, 24, dim);
      text(330, y + 30, 600, "OCTAVE", 40, dim);
      text(330, y + 78, 600, e.noticeDetail, 120, bright);
      const int sx = 60, sy = y + 222, sw = 904 / (2 * GranolaOctaves + 1);
      for (int o = -GranolaOctaves; o <= GranolaOctaves; ++o) {
        const int x = sx + (o + GranolaOctaves) * sw;
        box(x + 4, sy, sw - 8, 34, o == t.octave ? accent : o == 0 ? 0x3a3428 : line);
      }
    }
    else if (bar) {
      const int p = g.shown;
      const float v = p == GranolaPanCell ? (t.pan + 1) / 2 : p == GranolaWidthCell ? t.width : t.at(p);
      const bool centred = p == GranolaPanCell || p == GTone || p == GScan || p == GPitch || p == MgTravel;
      text(60, y + 24, 900, e.notice, 40, dim);
      text(60, y + 74, p == GShape ? 560 : 900, e.noticeDetail, 96, bright);
      const int bx = 60, by = y + 210, bw = 904, bh = 34;
      box(bx, by, bw, bh, line);
      if (p == GranolaWidthCell) { box(bx + bw / 2 - std::max(3.f, v * bw / 2), by, std::max(6.f, v * bw), bh, accent); box(bx + bw / 2 - 2, by - 8, 4, bh + 16, dim); }
      else if (centred) { box(bx + bw / 2 + std::min(0.f, (v - .5f) * bw), by, std::max(6.f, std::fabs(v - .5f) * bw), bh, accent); box(bx + bw / 2 - 2, by - 8, 4, bh + 16, dim); }
      else box(bx, by, std::max(6.f, v * bw), bh, accent);
      if (p == GPitch) for (int s = -24; s <= 24; s += 12) box(bx + bw / 2 + s * bw / 48 - 1, by + bh, 3, 10, dim);   // octaves
      if (p == GShape) {
        // The three grain windows SHAPE morphs through (SMOOTH, FLAT, STRUCK) as ticks, and the
        // window itself as it is now, drawn beside the value.
        for (int k = 0; k <= 2; ++k) box(bx + k * bw / 2 - (k ? (k == 2 ? 4 : 2) : 0), by - 8, 4, bh + 16, dim);
        auto hann = [](float x) { return .5f - .5f * std::cos(2 * 3.14159265f * x); };
        auto tukey = [&](float x) { return x < .15f ? hann(x / .3f) : x > .85f ? hann((1 - x) / .3f) : 1.f; };
        auto struck = [](float x) { return x < .03f ? x / .03f : std::exp(-5 * (x - .03f)); };
        const int ex = 640, ey = y + 70, ew = 320, eh = 120;
        box(ex, ey + eh, ew, 3, line);
        for (int i = 0; i < ew; i += 2) {
          float xx = (i + .5f) / ew, a = v < .5f ? hann(xx) : tukey(xx), b = v < .5f ? tukey(xx) : struck(xx), m = v < .5f ? v * 2 : v * 2 - 1;
          float env = a + m * (b - a);
          box(ex + i, ey + eh - env * eh, 2, std::max(2.f, env * eh), accent);
        }
      }
    }
    else if (detail) { text(60, y + 24, 900, e.notice, 40, dim); text(60, y + 90, 900, e.noticeDetail, 110, bright); }
    else centre(24, y + h / 2 - 40, 976, e.notice, 64, bright);
  }
}
} // namespace amalthea
