// HARVESTER's screens (docs/HARVESTER.md): the harvest as a grid of waveforms, SETTINGS as big rows,
// the LIBRARY as shelves of kept samples. No descriptors anywhere: a sample is its shape.
#include "harvester.hpp"
#include "ui.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
namespace amalthea {
int harvestSettingsRows(const HarvestSettings &);
int harvestSettingsField(const HarvestSettings &, int row);

// An ear of grain: a stalk and paired grains, in a size x size square.
void drawHarvesterMark(Canvas &c, int x, int y, int size, uint32_t accent) {
  const float u = size / 128.f;
  auto grain = [&](float cx, float cy, float a, float b, float angle, uint32_t color) {
    const float ca = std::cos(angle), sa = std::sin(angle), r = std::max(a, b);
    for (int py = int(cy - r - 1); py <= int(cy + r + 1); ++py)
      for (int px = int(cx - r - 1); px <= int(cx + r + 1); ++px) {
        const float dx = px + .5f - cx, dy = py + .5f - cy;
        const float p = (dx * ca + dy * sa) / a, q = (-dx * sa + dy * ca) / b;
        if (p * p + q * q <= 1) c.rect(px, py, 1, 1, color);
      }
  };
  const float cx = x + 64 * u;
  c.rect(int(cx - 2.5f * u), int(y + 30 * u), std::max(2, int(5 * u)), int(92 * u), 0xe6edf4);   // the stalk
  for (int k = 0; k < 4; ++k) {
    const float cy = y + (40 + k * 19) * u;
    grain(cx - 15 * u, cy, 17 * u, 8 * u, 0.85f, k % 2 ? accent : 0xe6edf4);
    grain(cx + 15 * u, cy, 17 * u, 8 * u, -0.85f, k % 2 ? 0xe6edf4 : accent);
  }
  grain(cx, y + 20 * u, 8 * u, 16 * u, 0, accent);   // the tip
}

void drawHarvestUI(Canvas &c, const Editor &e) {
  c.rect(0, 0, c.w, c.h, 0);
  const float scale = c.w / 1024.f;
  auto X = [&](int n) { return int(n * scale); };
  auto box = [&](int x, int y, int w, int h, uint32_t color) { c.rect(X(x), X(y), X(w), X(h), color); };
  auto frame = [&](int x, int y, int w, int h, int t, uint32_t color) { box(x, y, w, t, color); box(x, y + h - t, w, t, color); box(x, y, t, h, color); box(x + w - t, y, t, h, color); };
  auto text = [&](int x, int y, int width, const std::string &s, int size, uint32_t color) { c.textFit(X(x), X(y), X(width), s, X(size), color); };
  auto centre = [&](int x, int y, int w, const std::string &s, int size, uint32_t color) {
    size = std::min(size, (w - 8) * 32 / (24 * std::max(1, int(s.size()))));
    text(x + (w - int(s.size()) * size * 24 / 32) / 2, y, w, s, size, color);
  };
  constexpr uint32_t accent = HarvestAccent, dim = 0x7f8c78, ink = 0x0d140a, bright = 0xf3f5fa, panel = 0x141a12, line = 0x26301f, warn = 0xff7a4a;
  static const HarvestState none{};
  const auto &h = e.harvest ? *e.harvest : none;
  const auto &s = h.settings;
  const double now = std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
  auto seconds = [](double v) { char b[16]; std::snprintf(b, sizeof b, v < 10 && std::fabs(v - std::round(v)) > 0.05 ? "%.1fS" : "%.0fS", v); return std::string(b); };
  // A waveform from its 48 peaks, mirrored about the middle; a playhead when it plays.
  auto wave = [&](int x, int y, int w, int hgt, const std::array<uint8_t, 48> &p, uint32_t color, double played) {
    const float bar = float(w) / 48;
    for (int i = 0; i < 48; ++i) {
      const int half = std::max(1, int(p[size_t(i)] / 255.f * (hgt / 2 - 2)));
      box(x + int(i * bar), y + hgt / 2 - half, std::max(2, int(bar) - 2), half * 2, color);
    }
    if (played >= 0) box(x + int(std::clamp(played, 0.0, 1.0) * w), y - 6, 4, hgt + 12, bright);
  };
  // ---- header
  drawHarvesterMark(c, X(24), X(14), X(80), accent);
  text(124, 28, 500, "HARVESTER", 48, bright);
  drawBattery(c, X(880), X(36), X(26), e.battery, e.charging, dim);
  const std::string what = s.mode == HarvestMode::Voices ? std::string("VOICES  ") + harvestTopicName(s.topic)
                           : s.type == MusicType::OneShots ? std::string("ONE-SHOTS  ") + harvestKindName(s.kind)
                                                           : std::string("MUSIC  ") + harvest::characterName(s.music.character);
  // ================= LIBRARY
  if (e.page == Page::HarvestLibrary) {
    for (int t = 0; t < 2; ++t) {
      const bool on = h.shelf == t;
      box(24 + t * 250, 100, 236, 62, on ? accent : panel);
      centre(24 + t * 250, 112, 236, t ? "VOICES" : "MUSIC", 36, on ? ink : dim);
    }
    if (!h.problem.empty()) text(560, 114, 440, h.problem, 32, warn);
    else text(560, 112, 440, std::to_string(h.library.size()), 40, dim);
    box(24, 176, 976, 3, line);
    if (h.library.empty()) { drawHarvesterMark(c, X(412), X(320), X(200), line); return; }
    const int columns = 4, tw = 232, th = 168, gap = 16;
    const int row = h.libraryItem / columns, first = std::max(0, row - 2) * columns;
    for (int i = first; i < int(h.library.size()) && i < first + 12; ++i) {
      const auto &smp = h.library[size_t(i)];
      const int k = i - first, x = 24 + (k % columns) * (tw + gap), y = 200 + (k / columns) * (th + gap);
      const bool selected = i == h.libraryItem, playing = h.playingEntry == i;
      box(x, y, tw, th, selected ? 0x1f2a18 : panel);
      wave(x + 12, y + 50, tw - 24, 78, smp.peaks, playing ? bright : accent, playing && h.playLength > 0 ? h.playPosition / h.playLength : -1);
      text(x + 12, y + 8, tw - 24, smp.name().substr(0, 5), 30, selected ? bright : dim);
      text(x + 12, y + th - 38, tw - 24, smp.label, 28, selected ? accent : dim);
      if (selected) frame(x - 5, y - 5, tw + 10, th + 10, 4, bright);
    }
    if (h.confirmDelete && h.libraryItem < int(h.library.size())) {
      box(120, 250, 784, 330, accent); box(124, 254, 776, 322, 0x0b1009);
      centre(124, 290, 776, "DELETE " + h.library[size_t(h.libraryItem)].name().substr(0, 5), 64, bright);
      for (int b = 0; b < 2; ++b) {
        const bool chosen = (b == 0) == h.deleteYes;
        const int x = b ? 532 : 160;
        box(x, 430, 332, 110, chosen ? accent : 0x26303c);
        centre(x, 456, 332, b ? "NO" : "YES", 60, chosen ? ink : bright);
      }
    }
    return;
  }
  // ================= SOURCES: four switches, lit when on.
  if (e.page == Page::HarvestSources) {
    text(28, 112, 600, "SOURCES", 38, accent);
    box(24, 172, 976, 3, line);
    for (int i = 0; i < HarvestSettings::Sources; ++i) {
      const int w = 309, ht = 250, row = i < 3 ? 0 : 1, column = row ? i - 3 : i;
      const int x = (row ? 24 + (976 - 2 * w - 24) / 2 : 24) + column * (w + 24), y = 200 + row * (ht + 30);
      const bool on = s.sources[size_t(i)], selected = h.sourceItem == i;
      box(x, y, w, ht, on ? accent : panel);
      centre(x, y + 74, w, harvestSourceName(i), 54, on ? ink : dim);
      std::string tag;
      if (i == HarvestSettings::YouTube && !h.youtube) tag = "NOT ON CARD";
      else if (i == HarvestSettings::Commons) tag = "MUSIC";
      else if (i >= HarvestSettings::Podcasts) tag = "VOICES";
      if (!tag.empty()) centre(x, y + 166, w, tag, 30, on ? ink : i == HarvestSettings::YouTube ? warn : dim);
      if (selected) frame(x - 6, y - 6, w + 12, ht + 12, 5, bright);
    }
    return;
  }
  text(28, 112, 600, what, 38, accent);
  // ================= SETTINGS
  if (e.page == Page::HarvestSettings) {
    box(24, 172, 976, 3, line);
    static const char *labels[] = {"MODE", "CHARACTER", "TOPIC", "LENGTH", "PULSE", "SURPRISE", "VARIETY", "COUNT", "MIN", "MAX", "TYPE", "KIND"};
    const int rows = harvestSettingsRows(s), rowH = std::min(96, 560 / rows);
    for (int r = 0; r < rows; ++r) {
      const int f = harvestSettingsField(s, r), y = 192 + r * rowH;
      const bool on = h.settingsField == r;
      const int labelSize = std::min(34, (rowH - 10) * 3 / 5), valueSize = std::min(50, (rowH - 10) * 4 / 5);
      const int ly = y + (rowH - 10 - labelSize * 44 / 32) / 2 + 2;
      if (f == 8 || f == 9) {
        // DURATION: one panel holding MINIMUM and MAXIMUM.
        if (f == 8) box(24, y, 976, 2 * rowH - 10, panel);
        if (on) { box(24, y - (f == 9 ? 5 : 0), 976, rowH - 5, 0x1f2a18); box(24, y - (f == 9 ? 5 : 0), 8, rowH - 5, accent); }
        if (f == 8) text(52, ly, 220, "DURATION", labelSize, h.settingsField == r || h.settingsField == r + 1 ? bright : dim);
        text(252, ly, 170, f == 8 ? "MINIMUM" : "MAXIMUM", labelSize, on ? bright : dim);
      } else {
        box(24, y, 976, rowH - 10, on ? 0x1f2a18 : panel);
        if (on) box(24, y, 8, rowH - 10, accent);
        text(52, ly, 320, labels[f], labelSize, on ? bright : dim);
      }
      const int vy = y + (rowH - 10 - valueSize * 44 / 32) / 2 + 2;
      double bar = -1;
      std::string value;
      switch (f) {
      case 0: value = s.mode == HarvestMode::Music ? "MUSIC" : "VOICES"; break;
      case 1: value = harvest::characterName(s.music.character); break;
      case 2: value = harvestTopicName(s.topic); break;
      case 3: value = harvest::voiceLengthName(s.voiceLength); break;
      case 8: case 9: {
        // The length steps exactly as they are: 0.25S, 1.5S, 30S.
        const double v = f == 8 ? (s.type == MusicType::OneShots ? s.shotMin : s.music.minSeconds) : (s.type == MusicType::OneShots ? s.shotMax : s.music.maxSeconds);
        char b[16]; std::snprintf(b, sizeof b, "%gS", v); value = b;
        break;
      }
      case 10: value = s.type == MusicType::OneShots ? "ONE-SHOTS" : "PASSAGES"; break;
      case 11: value = harvestKindName(s.kind); break;
      case 4: bar = s.music.pulse; break;
      case 5: bar = s.mode == HarvestMode::Music ? s.music.surprise : s.voiceSurprise; break;
      case 6: bar = s.music.variety; break;
      default: break;
      }
      if (f == 7) {
        for (int k = 0; k < 3; ++k) {
          const bool chosen = HarvestCounts[k] == s.count;
          box(420 + k * 190, y + 8, 170, rowH - 26, chosen ? accent : 0x26301f);
          centre(420 + k * 190, y + (rowH - 10 - valueSize * 40 / 32) / 2 + 2, 170, std::to_string(HarvestCounts[k]), valueSize * 7 / 8, chosen ? ink : dim);
        }
      } else if (bar >= 0) {
        box(420, y + (rowH - 10) / 2 - 14, 540, 28, 0x26301f);
        box(420, y + (rowH - 10) / 2 - 14, int(540 * bar), 28, on ? accent : 0x5f7a4a);
      } else centre(420, vy, 540, value, valueSize, on ? accent : bright);
    }
    return;
  }
  // ================= HARVEST
  int kept = 0;
  for (auto &t : h.tiles) kept += t.state == HarvestTile::Ready && t.sample.kept;
  if (!h.problem.empty()) text(600, 116, 400, h.problem, 32, warn);
  else if (kept) text(760, 112, 240, std::to_string(kept) + " KEPT", 38, accent);
  else if (!h.youtube) text(600, 120, 400, "WITHOUT YOUTUBE", 28, dim);
  box(24, 172, 976, 3, line);
  const int n = int(h.tiles.size());
  if (!n) {
    drawHarvesterMark(c, X(397), X(220), X(230), h.problem.empty() ? accent : line);
    if (h.problem.empty()) { box(312, 520, 400, 130, accent); centre(312, 552, 400, "HARVEST", 62, ink); }
    else centre(0, 560, 1024, h.problem, 64, warn);
    return;
  }
  const int columns = n <= 4 ? 2 : 4, rowsN = (n + columns - 1) / columns, gap = 18;
  const int tw = (976 - (columns - 1) * gap) / columns, th = (548 - (rowsN - 1) * gap) / rowsN;
  for (int i = 0; i < n; ++i) {
    const auto &t = h.tiles[size_t(i)];
    const int x = 24 + (i % columns) * (tw + gap), y = 196 + (i / columns) * (th + gap);
    const bool selected = i == h.selected, keptTile = t.state == HarvestTile::Ready && t.sample.kept;
    box(x, y, tw, th, keptTile ? accent : panel);
    const int wx = x + 14, wy = y + 18, ww = tw - 28, wh = th - 70;
    switch (t.state) {
    case HarvestTile::Ready: {
      const bool playing = h.playingTile == i;
      wave(wx, wy, ww, wh, t.sample.peaks, keptTile ? ink : playing ? bright : accent, playing && h.playLength > 0 ? h.playPosition / h.playLength : -1);
      text(x + 14, y + th - 46, tw - 28, seconds(t.sample.seconds), 30, keptTile ? ink : dim);
      break;
    }
    case HarvestTile::Waiting: box(x + tw / 2 - 6, y + th / 2 - 6, 12, 12, line); break;
    case HarvestTile::Searching: {
      // Three dots, breathing in turn: looking.
      for (int k = 0; k < 3; ++k) {
        const float v = 0.5f + 0.5f * float(std::sin(now * 5 - k * 0.9));
        const int r = 8 + int(8 * v);
        box(x + tw / 2 - 60 + k * 60 - r / 2, y + th / 2 - r / 2, r, r, v > 0.6f ? accent : 0x5f7a4a);
      }
      break;
    }
    case HarvestTile::Fetching: {
      // Bars arriving from the right: sound coming in.
      const int bars = 16;
      for (int k = 0; k < bars; ++k) {
        const float v = 0.5f + 0.5f * float(std::sin(now * 7 + k * 0.7));
        const int bh = int(wh * 0.15f + wh * 0.5f * v);
        box(wx + k * ww / bars, wy + wh / 2 - bh / 2, std::max(3, ww / bars - 6), bh, 0x5f7a4a);
      }
      break;
    }
    case HarvestTile::Cutting: {
      // A blade sweeping across: the cut being chosen.
      const float p = float(std::fmod(now * 0.8, 1.0));
      box(wx, wy + wh / 2 - 2, ww, 4, 0x5f7a4a);
      box(wx + int(p * ww), wy, 6, wh, accent);
      break;
    }
    case HarvestTile::Failed:
      for (int k = -20; k <= 20; ++k) { box(x + tw / 2 + k - 3, y + th / 2 + k - 3, 6, 6, 0x4a3a30); box(x + tw / 2 + k - 3, y + th / 2 - k - 3, 6, 6, 0x4a3a30); }
      break;
    default: break;
    }
    if (selected) frame(x - 6, y - 6, tw + 12, th + 12, 5, bright);
  }
}
} // namespace amalthea
