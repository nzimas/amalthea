// SPEAKERS on screen: the tab and a track's OUT (speakers.hpp). Apart from speakers.cpp so code that only mixes
// (the audio thread, the tests) links without the drawing.
#include "speakers.hpp"
#include "ui.hpp"
#include "smooth.hpp"
#include <algorithm>
#include <cmath>
#include <string>
#include <utility>
#include <vector>
namespace amalthea {
namespace {
// the devices in order, each a row: its name and its outputs
std::vector<std::pair<std::string, std::vector<int>>> deviceRows(const SpeakerMap &m) {
  std::vector<std::pair<std::string, std::vector<int>>> rows;
  for (int k = 0; k < int(m.outputs.size()); ++k) {
    const auto &o = m.outputs[size_t(k)];
    const std::string id = o.kind == SkBluetooth ? o.key.substr(0, o.key.size() - 2) : o.device;
    if (rows.empty() || rows.back().first != id) rows.push_back({id, {}});
    rows.back().second.push_back(k);
  }
  return rows;
}
// The tab in the REFINED look: the same rows and cells
void drawRefinedTab(Canvas &c, const SpeakerMap &m, int field, uint32_t accent, const float *meter, int top, bool align) {
  const float S = c.w / 1024.f;
  auto box = [&](float x, float y, float w, float h, float r, uint32_t col) { smoothBox(c, x * S, y * S, w * S, h * S, r * S, col); };
  auto frame = [&](float x, float y, float w, float h, float t, uint32_t col) { smoothFrame(c, x * S, y * S, w * S, h * S, 6 * S, t * S, col); };
  auto fitted = [&](const std::string &t, float size, float w) { const float is = smoothWidth(t, size * S); return is > w * S ? size * w * S / is : size; };
  auto text = [&](float x, float base, float w, const std::string &t, float size, uint32_t col) { smoothText(c, x * S, base * S, t, fitted(t, size, w) * S, col); };
  auto centre = [&](float x, float base, float w, const std::string &t, float size, uint32_t col) {
    size = fitted(t, size, w - 8);
    smoothText(c, (x + w / 2) * S - smoothWidth(t, size * S) / 2, base * S, t, size * S, col);
  };
  auto ending = [&](float x, float base, float w, const std::string &t, float size, uint32_t col) {
    size = fitted(t, size, w);
    smoothText(c, x * S - smoothWidth(t, size * S), base * S, t, size * S, col);
  };
  constexpr uint32_t bone = 0xeef0f2, ash = 0x8a929c, faint = 0x5a626c, panel = 0x12161c, lit = 0x1a212b, line = 0x262c35, ink = 0x0b0d11;
  const auto rows = deviceRows(m);
  const float rowH = rows.size() > 3 ? 116 : 136;
  float y = float(top);
  const uint32_t says = m.outboxStatus.rfind("OS ", 0) == 0 ? ash : 0xff7a4a;
  const bool tight = y + rowH * float(rows.size()) + 88 > 732;   // no room under ALIGN: OUTBOX says it in its own row
  for (const auto &row : rows) {
    const auto &first = m.outputs[size_t(row.second.front())];
    bool here = false;
    for (int k : row.second) here |= k == field;
    box(24, y, 976, rowH - 8, 6, here ? lit : panel);
    text(44, y + 34, 580, first.device, 28, here ? accent : ash);
    if (first.kind == SkBrick) ending(976, y + 34, 320, "JACK OR SPEAKER", 22, faint);
    if (first.kind == SkOutbox && tight && !m.outboxStatus.empty()) ending(976, y + 34, 600, m.outboxStatus, 22, says);
    const int cells = int(row.second.size());
    const float cellW = cells > 2 ? 110 : 200, cy = y + 48, ch = rowH - 64;
    for (int i = 0; i < cells; ++i) {
      const int k = row.second[size_t(i)];
      const auto &o = m.outputs[size_t(k)];
      const float x = 44 + float(i) * (cellW + 8);
      const bool quiet = o.kind == SkBrick && m.brickQuiet, plays = o.channel && !quiet;
      box(x, cy, cellW, ch, 6, plays ? speakerChannelColour(o.channel) : line);
      if (k == field) frame(x - 5, cy - 5, cellW + 10, ch + 10, 3, bone);
      text(x + 10, cy + 24, 40, o.side, 22, plays ? ink : ash);
      centre(x, cy + ch / 2 + (o.channel ? 14 : 10), cellW, o.channel ? std::to_string(o.channel) : "OFF", o.channel ? 42 : 28, plays ? ink : ash);
      if (meter) {
        const float v = std::min(1.f, meter[speakerMeterIndex(o.kind, o.index)] * 1.4f);
        if (v > .01f) box(x + 8, cy + ch - 10, (cellW - 16) * v, 5, 2, plays ? ink : ash);
      }
    }
    if (first.kind == SkBrick && m.brickQuiet) ending(976, y + 92, 480, "QUIET: BLUETOOTH PLAYS IT", 22, ash);
    y += rowH;
  }
  // ALIGN
  if (align) {
    const bool on = field == int(m.outputs.size());
    box(24, y, 976, 88, 6, on ? lit : panel);
    if (on) frame(24, y, 976, 88, 3, accent);
    text(44, y + 56, 200, "ALIGN", 34, on ? accent : ash);
    text(250, y + 58, 280, m.alignSet ? std::to_string(m.alignSet) + " ms" : "OFF", 42, on ? bone : ash);
    ending(976, y + 53, 430, m.bluetooth ? (m.alignSet ? "WIRED WAITS FOR BLUETOOTH" : "WIRED PLAYS AT ONCE") : "NO BLUETOOTH SPEAKER", 22, ash);
  }
  if (!m.outboxStatus.empty() && !tight) text(44, 756, 930, "OUTBOX 8  " + m.outboxStatus, 24, says);
}
} // namespace
void drawSpeakersTab(Canvas &c, const SpeakerMap &m, int field, uint32_t accent, const float *meter, int top, bool refined, bool align) {
  if (refined) { drawRefinedTab(c, m, field, accent, meter, top, align); return; }
  const float S = c.w / 1024.f;
  auto X = [&](float n) { return int(n * S); };
  auto box = [&](float x, float y, float w, float h, uint32_t col) { c.rect(X(x), X(y), std::max(1, X(w)), std::max(1, X(h)), col); };
  auto frame = [&](float x, float y, float w, float h, float t, uint32_t col) { box(x, y, w, t, col); box(x, y + h - t, w, t, col); box(x, y, t, h, col); box(x + w - t, y, t, h, col); };
  auto text = [&](float x, float y, float w, const std::string &t, int size, uint32_t col) { c.textFit(X(x), X(y), X(w), t, X(float(size)), col); };
  auto centre = [&](float x, float y, float w, const std::string &t, int size, uint32_t col) {
    const int tw = std::min(int(w), int(t.size()) * size * 24 / 32);
    text(x + (w - tw) / 2, y, w, t, size, col);
  };
  constexpr uint32_t bright = 0xf6f1e7, dim = 0x8c8577, panel = 0x1c1a17, line = 0x34302a, ink = 0x111111;
  const auto rows = deviceRows(m);
  const int rowH = rows.size() > 3 ? 116 : 136;
  int y = top;
  for (const auto &row : rows) {
    const auto &first = m.outputs[size_t(row.second.front())];
    bool here = false;for (int k : row.second) here |= k == field;
    box(24, y, 976, rowH - 8, here ? 0x26221b : panel);
    text(40, y + 10, 600, first.device, 30, here ? accent : dim);
    if (first.kind == SkBrick) text(640, y + 14, 340, "JACK OR SPEAKER", 22, 0x5a554c);
    const int cells = int(row.second.size()), cellW = cells > 2 ? 112 : 200, x0 = 40;
    for (int i = 0; i < cells; ++i) {
      const int k = row.second[size_t(i)];
      const auto &o = m.outputs[size_t(k)];
      const float x = x0 + i * (cellW + 8), cy = y + 48, ch = rowH - 64;
      const bool on = k == field, quiet = o.kind == SkBrick && m.brickQuiet;
      const uint32_t col = speakerChannelColour(o.channel);
      box(x, cy, cellW, ch, o.channel ? (quiet ? line : col) : line);
      if (on) frame(x - 5, cy - 5, cellW + 10, ch + 10, 4, bright);
      text(x + 8, cy + 4, 60, o.side, 22, o.channel && !quiet ? ink : dim);
      centre(x, cy + (ch - 46) / 2 + 4, cellW, o.channel ? std::to_string(o.channel) : "OFF", o.channel ? 46 : 30, o.channel && !quiet ? ink : dim);
      if (meter) {
        const float v = std::min(1.f, meter[speakerMeterIndex(o.kind, o.index)] * 1.4f);
        if (v > .01f) box(x + 6, cy + ch - 10, (cellW - 12) * v, 5, o.channel && !quiet ? ink : dim);
      }
    }
    if (first.kind == SkBrick && m.brickQuiet) text(500, y + 60, 480, "QUIET: BLUETOOTH PLAYS IT", 24, dim);
    y += rowH;
  }
  // ALIGN
  const bool on = field == int(m.outputs.size());
  box(24, y, 976, 92, on ? 0x26221b : panel);
  if (on) frame(24, y, 976, 92, 4, accent);
  text(40, y + 20, 300, "ALIGN", 44, on ? accent : dim);
  text(250, y + 20, 300, m.alignSet ? std::to_string(m.alignSet) + " MS" : "OFF", 44, on ? bright : dim);
  text(560, y + 30, 430, m.bluetooth ? (m.alignSet ? "WIRED WAITS FOR BLUETOOTH" : "WIRED PLAYS AT ONCE") : "NO BLUETOOTH SPEAKER", 24, dim);
  if (!m.outboxStatus.empty()) text(40, 730, 940, "OUTBOX 8  " + m.outboxStatus, 26, m.outboxStatus.rfind("OS ", 0) == 0 ? dim : 0xff7a4a);
}

void drawTrackOut(Canvas &c, int out, uint16_t present, int x, int y, int h) {
  const float S = c.w / 1024.f;
  auto X = [&](float n) { return int(n * S); };
  const bool heard = trackOutHeard(out, present) == out;
  const int size = std::max(16, h - 18);
  for (int k = 0; k < 2; ++k) {
    const int ch = k ? trackOutRight(out) : trackOutLeft(out);
    if (k && ch == trackOutLeft(out)) break;
    c.rect(X(float(x)), X(float(y)), X(110), X(float(h)), heard ? speakerChannelColour(ch + 1) : 0x34302a);
    const std::string t = std::to_string(ch + 1);
    const int tw = int(t.size()) * size * 24 / 32;
    c.textFit(X(float(x + (110 - tw) / 2)), X(float(y + (h - size) / 2)), X(110), t, X(float(size)), heard ? 0x111111 : 0x8c8577);
    x += 120;
  }
  if (!heard) c.textFit(X(float(x + 20)), X(float(y + (h - 30) / 2)), X(360), "PLAYS ON 1-2", X(30), 0x8c8577);
}
} // namespace amalthea
