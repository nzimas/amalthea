// ORCHESTRA's screens (docs/ORCHESTRA.md): the HALL (a donut a seat: its loop's shape round it, lit as far as it has
// played), the appliances to open, a seat's strip, the MIXER, SNAPSHOTS, SESSIONS, SESSION SETTINGS, and the LOOP
// RECORDER over an open appliance's own screen. In the REFINED look (docs/LOOK.md).
#include "core.hpp"
#include "orchestra.hpp"
#include "smooth.hpp"
#include "ui.hpp"
#include <algorithm>
#include <cmath>
#include <map>
#include <utility>
namespace amalthea {
namespace {
constexpr uint32_t Bright = 0xf4efe6, Dim = 0x8f8779, Panel = 0x15120d, Line = 0x37302a, Ink = 0x0b0906, Chosen = 0x262017, Red = 0xff4a3d, Green = 0x5fe08a, Accent = OrchestraAccent;

uint32_t blend(uint32_t a, uint32_t b, float t) {
  uint32_t o = 0;for (int s = 0; s < 24; s += 8) o |= uint32_t(std::lround(float(a >> s & 255) + (float(b >> s & 255) - float(a >> s & 255)) * t)) << s;
  return o;
}
// The donut: each pixel's place on it (its turn from the top, clockwise, and its distance), worked out once a size.
struct Polar { int size = 0;std::vector<uint16_t> turn;std::vector<float> far; };
const Polar &polar(int r) {
  static std::map<int, Polar> made;
  auto &p = made[r];
  if (p.size) return p;
  p.size = 2 * r + 1;p.turn.resize(size_t(p.size * p.size));p.far.resize(p.turn.size());
  for (int y = -r; y <= r; ++y) for (int x = -r; x <= r; ++x) {
    const size_t i = size_t((y + r) * p.size + x + r);
    double a = std::atan2(double(x), double(-y)) / (2 * 3.14159265358979);if (a < 0) a += 1;
    p.turn[i] = uint16_t(std::min(65535., a * 65536));p.far[i] = float(std::sqrt(double(x * x + y * y)));
  }
  return p;
}
// wave: OrchestraWave shapes, 0 .. 255. Lit up to `at` (0 .. 1; `whole`: all of it).
void donut(Canvas &c, float cx, float cy, float radius, const std::array<uint8_t, OrchestraWave> &wave, float at, bool whole, uint32_t lit, uint32_t rest, int bars) {
  const int r = std::max(8, int(radius));const auto &p = polar(r);
  const float middle = radius * .76f, least = radius * .035f, most = radius * .235f;
  const uint16_t head = uint16_t(std::clamp(at, 0.f, .9999f) * 65536);
  for (int y = 0; y < p.size; ++y) {
    const int py = int(cy) - r + y;if (py < 0 || py >= c.h) continue;
    for (int x = 0; x < p.size; ++x) {
      const int px = int(cx) - r + x;if (px < 0 || px >= c.w) continue;
      const size_t i = size_t(y * p.size + x);const float d = std::fabs(p.far[i] - middle);
      if (d > most + 1) continue;
      const uint32_t t = p.turn[i];
      const float in = float(t) * OrchestraWave / 65536.f;const int k = int(in) % OrchestraWave;const float f = in - std::floor(in);
      const float h = least + (most - least) * (float(wave[size_t(k)]) * (1 - f) + float(wave[size_t((k + 1) % OrchestraWave)]) * f) / 255.f;
      const float edge = h - d + .5f;if (edge <= 0) continue;
      const uint32_t col = whole || t <= head ? lit : rest;
      auto &q = c.pixels[size_t(py * c.w + px)];
      q = (edge >= 1 ? col : blend(q & 0xffffff, col, edge)) | 0xff000000u;
    }
  }
  if (bars > 1 && bars <= 32) for (int b = 0; b < bars; ++b) {   // the bars: a tick each, inside
    const float a = 2 * 3.14159265f * float(b) / float(bars), s = std::sin(a), k = -std::cos(a);
    smoothLine(c, cx + s * radius * .44f, cy + k * radius * .44f, cx + s * radius * .5f, cy + k * radius * .5f, std::max(1.5f, radius * .02f), rest);
  }
  if (!whole) {
    const float a = 2 * 3.14159265f * at, s = std::sin(a), k = -std::cos(a);
    smoothLine(c, cx + s * radius * .5f, cy + k * radius * .5f, cx + s * radius * .99f, cy + k * radius * .99f, std::max(2.f, radius * .03f), Bright);
  }
}
// The playheads: a hand each, as long as it is loud.
void hands(Canvas &c, float cx, float cy, float radius, const std::array<OrchestraState::Head, OrchestraHeads::Shown> &heads) {
  for (size_t k = heads.size(); k-- > 0;) {
    const auto &h = heads[k];if (h.loud <= 0) continue;
    const float a = 2 * 3.14159265f * h.at, s = std::sin(a), t = -std::cos(a), from = k ? .5f + .24f * (1 - std::min(1.f, h.loud)) : .5f;
    smoothLine(c, cx + s * radius * from, cy + t * radius * from, cx + s * radius * .99f, cy + t * radius * .99f, std::max(2.f, radius * (k ? .022f : .034f)), k ? blend(Bright, Accent, .55f) : Bright);
  }
}
struct Draw {
  Canvas &c;float S;
  void box(float x, float y, float w, float h, uint32_t col, float r = 6) const { smoothBox(c, x * S, y * S, w * S, h * S, r * S, col); }
  void frame(float x, float y, float w, float h, float t, uint32_t col) const { smoothFrame(c, x * S, y * S, w * S, h * S, 6 * S, t * S, col); }
  void text(float x, float y, float w, std::string s, float size, uint32_t col) const {   // (y: the top of its capitals; cut to w)
    while (s.size() > 1 && smoothWidth(s, size * S) > w * S) { s.pop_back();while (!s.empty() && s.back() == ' ') s.pop_back(); }
    smoothText(c, x * S, (y + size * .69f) * S, s, size * S, col);
  }
  void centre(float x, float y, float w, std::string s, float size, uint32_t col) const {
    while (s.size() > 1 && smoothWidth(s, size * S) > w * S) { s.pop_back();while (!s.empty() && s.back() == ' ') s.pop_back(); }
    smoothText(c, x * S + (w * S - smoothWidth(s, size * S)) / 2, (y + size * .69f) * S, s, size * S, col);
  }
  void play(float x, float y, float h, uint32_t col) const { smoothShape(c, {{x * S, y * S}, {(x + h * .9f) * S, (y + h / 2) * S}, {x * S, (y + h) * S}}, col); }
};
} // namespace

// The mark: a loop's ring with its shape, and the point where it begins.
void drawOrchestraMark(Canvas &c, int x, int y, int size, uint32_t accent) {
  std::array<uint8_t, OrchestraWave> w{};
  for (int k = 0; k < OrchestraWave; ++k) { const float t = float(k) / OrchestraWave;w[size_t(k)] = uint8_t(60 + 180 * std::fabs(std::sin(t * 3.14159265f * 4)) * (1 - .4f * t)); }
  donut(c, float(x) + size * .5f, float(y) + size * .5f, size * .47f, w, .68f, false, accent, blend(accent, 0, .62f), 0);
  smoothDisc(c, float(x) + size * .5f, float(y) + size * .5f, size * .1f, Bright);
}

void drawOrchestraRecorder(Canvas &c, const Editor &e) {
  if (!e.orchestra || e.orchestra->focus < 0) return;
  const auto &s = *e.orchestra;const Draw d{c, c.w / 1024.f};
  const bool mine = s.recordSeat == s.focus && s.recordKind == e.parliamentFocusKind();
  if (s.panelUp) {   // armed: the bars to record
    d.box(172, 54, 680, 660, 0x0c0a07);d.frame(172, 54, 680, 660, 5, Red);
    std::array<uint8_t, OrchestraWave> flat;flat.fill(20);
    donut(c, 512 * d.S, 384 * d.S, 290 * d.S, flat, 1, true, 0x8e2a22, 0x8e2a22, s.bars);
    d.centre(372, 246, 280, std::to_string(s.bars), s.bars > 99 ? 130 : 160, Bright);
    d.centre(372, 382, 280, s.bars == 1 ? "BAR" : "BARS", 42, Dim);
    d.centre(372, 430, 280, std::to_string(s.measure.steps) + " STEPS", 40, s.measure.steps != 16 ? Accent : Dim);   // (a bar's)
    smoothDisc(c, 512 * d.S, 520 * d.S, 20 * d.S, Red);
    const auto side = [&](float x, bool on) { d.play(x, 368, 32, on ? Bright : Line); };
    side(806, s.bars < orchestraBarsMax(s.tempo, s.measure));
    if (s.bars > 1) smoothShape(c, {{218 * d.S, 368 * d.S}, {189 * d.S, 384 * d.S}, {218 * d.S, 400 * d.S}}, Bright);
    return;
  }
  if (!mine || s.recorder == OrOff || s.recorder == OrArmed) return;
  // recording, then looping: a small one in the corner; the appliance keeps its screen and its controls
  const float x = 822, y = 8, w = 194, cx = x + w / 2, cy = y + w / 2;
  d.box(x, y, w, w, 0x0c0a07);
  if (s.recorder == OrLooping) {
    const auto *l = s.loopOf(s.focus);const bool on = s.seat[size_t(s.focus)].playing;
    d.frame(x, y, w, w, 4, on ? Green : Line);
    if (l) donut(c, cx * d.S, cy * d.S, 88 * d.S, l->wave, s.position[size_t(s.focus)], !on, on ? Green : 0x2c5a3a, 0x2c5a3a, l->bars);
    if (on) d.play(cx - 14, cy - 17, 34, Bright); else d.box(cx - 15, cy - 15, 30, 30, Dim, 3);
    return;
  }
  const bool waiting = s.recorder == OrWaiting, blink = int(std::floor(s.beat * 2)) & 1;
  d.frame(x, y, w, w, 4, waiting && blink ? Line : Red);
  donut(c, cx * d.S, cy * d.S, 88 * d.S, s.recordWave, waiting ? 0 : s.recordAt, false, Red, 0x5a231e, s.takeBars);
  const int left = waiting ? s.takeBars : std::max(1, s.takeBars - int(s.recordAt * float(s.takeBars)));
  d.centre(cx - 40, cy - 19, 80, std::to_string(left), left > 99 ? 40 : 54, Bright);
}

void drawOrchestraUI(Canvas &c, const Editor &e) {
  c.rect(0, 0, c.w, c.h, 0x070604);
  if (!e.orchestra) return;
  const auto &s = *e.orchestra;const Draw d{c, c.w / 1024.f};const float S = d.S;
  auto X = [&](float v) { return int(v * S); };
  auto beats = [&](float x, float y, float r) {
    const int now = int(std::floor(s.beat));
    for (int b = 0; b < 4; ++b) smoothDisc(c, (x + b * (r * 2 + 10)) * S, y * S, r * S, s.running && now >= 0 && now % 4 == b ? (b ? Accent : Bright) : Line);
  };
  const bool grid = e.page == Page::OrchestraSnapshots || e.page == Page::OrchestraSessions;

  // ================= SNAPSHOTS and SESSIONS
  if (grid) {
    const bool snaps = e.page == Page::OrchestraSnapshots;
    const int slot = snaps ? s.snapshotSlot : s.sessionSlot, active = snaps ? s.activeSnapshot : s.activeSession;
    drawOrchestraMark(c, X(24), X(14), X(80), Accent);
    d.text(124, 38, 500, snaps ? "SNAPSHOTS" : "SESSIONS", 46, Accent);
    if (active >= 0) d.text(snaps ? 900 : 760, 36, 110, std::to_string(active + 1), 50, Bright);
    if (!snaps) {
      const bool on = s.sessionNew;
      d.box(882, 18, 118, 80, on ? Chosen : Panel);d.box(936, 34, 10, 48, on ? Bright : Accent, 2);d.box(917, 53, 48, 10, on ? Bright : Accent, 2);
      if (on) d.frame(882, 18, 118, 80, 4, Accent);
    }
    for (int k = 0; k < 64; ++k) {
      const float x = 24 + (k % 8) * 122.f, y = 112 + (k / 8) * 80.f;
      const bool full = snaps ? s.stored[size_t(k)] : s.sessionState[size_t(k)] == 1, damaged = !snaps && s.sessionState[size_t(k)] == 2, on = k == slot && (snaps || !s.sessionNew);
      d.box(x, y, 118, 76, full ? 0x4d3d1f : damaged ? 0x5a1414 : Panel);
      if (k == active) d.box(x + 6, y + 68, 106, 6, Accent, 2);
      if (snaps && k == s.cuedSnapshot && int(std::floor(s.beat * 2)) % 2 == 0) d.box(x + 6, y + 68, 106, 6, Bright, 2);
      if (on) d.frame(x, y, 118, 76, 4, Accent);
      d.centre(x, y + 25, 118, std::to_string(k + 1), 34, on || full ? Bright : Dim);
    }
  }
  // ================= SESSION SETTINGS
  else if (e.page == Page::OrchestraSettings) {
    const float tabW = 976.f / OrchestraSettingsTabs;
    for (int k = 0; k < OrchestraSettingsTabs; ++k) {
      const bool on = k == s.settingsTab;
      d.box(24 + k * tabW, 14, tabW - 6, 78, on ? Accent : Panel);
      d.centre(24 + k * tabW, 41, tabW - 10, orchestraSettingsTabName(k), 30, on ? Ink : Dim);
    }
    if (s.settingsTab == OtSpeakers) {
      float meters[SpeakerOutputs];for (int k = 0; k < SpeakerOutputs; ++k) meters[k] = speakerMeters()[size_t(k)].load(std::memory_order_relaxed);
      drawSpeakersTab(c, e.speakerMap, s.settingsField, Accent, meters, 108, true);
    } else {
      const int fields = orchestraSettingsFields(s.settingsTab);const float rowH = s.settingsTab == OtTempo || s.settingsTab == OtMix ? 180 : fields > 6 ? 91 : 104;
      for (int f = 0; f < fields; ++f) {
        const float y = 112 + f * rowH;const bool on = s.settingsField == f, locked = orchestraSettingsLocked(s, s.settingsTab, f);
        d.box(24, y, 976, rowH - 10, on ? Chosen : Panel);
        if (on) d.frame(24, y, 976, rowH - 10, 4, Accent);
        const std::string value = orchestraSettingsValue(s, s.settingsTab, f);const float bar = orchestraSettingsBar(s, s.settingsTab, f), mid = y + (rowH - 10) / 2;
        d.text(52, mid - 14, 300, orchestraSettingsFieldName(s.settingsTab, f), 40, on ? Accent : Dim);
        if (bar < 0) {
          float size = rowH < 100 ? 60 : 88;while (size > 40 && smoothWidth(value, size * S) > (locked ? 520 : 610) * S) size -= 4;
          d.text(360, mid - size * .345f, 620, value, size, locked ? Dim : on ? Bright : Dim);
          if (locked) { smoothRing(c, 930 * S, (mid - 12) * S, 18 * S, 7 * S, Accent);d.box(904, mid - 8, 52, 38, Accent); }
        } else {
          d.box(360, mid - 9, 420, 18, Line, 4);d.box(360, mid - 13, std::max(8.f, 420 * bar), 26, on ? Accent : Dim, 4);
          d.text(810, mid - 14, 180, value, 40, on ? Bright : Dim);
        }
      }
    }
  }
  // ================= the MIXER: eight strips across, those of the seat chosen
  else if (e.page == Page::OrchestraMixer) {
    drawOrchestraMark(c, X(24), X(10), X(80), Accent);
    d.text(124, 34, 400, "MIXER", 46, Accent);
    const int pages = (s.seats() + 7) / 8, first = s.selected / 8 * 8;
    for (int k = 0; k < pages && pages > 1; ++k) smoothDisc(c, (1000 - (pages - 1 - k) * 26) * S, 50 * S, 8 * S, k == first / 8 ? Bright : Line);
    for (int k = first; k < std::min(s.seats(), first + 8); ++k) {
      const auto &q = s.seat[size_t(k)];const auto *l = s.loopOf(k);const float x = 24 + (k - first) * 122.f, w = 118;
      const bool on = k == s.selected;const uint32_t col = l ? parliamentKindAccent(l->kind) : Line;
      d.box(x, 100, w, 650, on ? Chosen : Panel);d.box(x, 100, w, 6, col, 3);
      d.centre(x, 122, w, std::to_string(k + 1), 46, on ? Accent : l ? Bright : Dim);
      if (l) donut(c, (x + w / 2) * S, 206 * S, 38 * S, l->wave, s.position[size_t(k)], !q.playing, q.playing ? col : blend(col, 0, .6f), blend(col, 0, .6f), 0);
      d.centre(x, 258, w, std::to_string(int(std::lround(q.level * 100))), 34, l ? Bright : Dim);
      const float top = 306, rail = 340, fy = top + (1 - q.level) * rail;
      d.box(x + 40, top, 8, rail, Ink, 3);
      for (int t = 0; t <= 10; ++t) d.box(x + 14, top + t * rail / 10, 16, t % 5 ? 1 : 2, Line, 0);
      const float m = std::min(1.f, s.meter[size_t(k)] * 1.2f);
      d.box(x + 88, top, 12, rail, Line, 3);if (m > .01f) d.box(x + 88, top + rail - m * rail, 12, m * rail, m > .95f ? Red : col, 3);
      d.box(x + 14, fy - 11, 60, 22, l ? col : 0x4a4a4a, 4);d.box(x + 18, fy - 1, 52, 2, Ink, 0);
      const bool heardOut = trackOutHeard(q.out, e.speakerMap.present) == q.out;
      d.box(x + 8, 676, w - 16, 62, heardOut ? speakerChannelColour(trackOutLeft(q.out) + 1) : Line);
      d.centre(x + 8, 694, w - 16, trackOutName(q.out), 34, heardOut ? 0x111111 : Dim);
      if (on) d.frame(x, 100, w, 650, 4, Accent);
    }
  }
  // ================= a seat's strip: MIX; and its playheads, on the loop's ring
  else if (e.page == Page::OrchestraStrip) {
    const int k = std::clamp(s.selected, 0, s.seats() - 1), tab = s.stripTab;const auto &q = s.seat[size_t(k)];const auto *l = s.loopOf(k);
    const uint32_t col = l ? parliamentKindAccent(l->kind) : Accent, rest = blend(col, 0, .62f);const auto &heads = s.heads[size_t(k)];
    const bool many = heads[0].loud > 0, sounds = s.heard[size_t(k)] == 1;
    d.text(32, 26, 80, std::to_string(k + 1), 50, Accent);
    d.text(124, 28, 780, l ? l->name : "EMPTY", 46, l ? Bright : Dim);
    if (l && tab == OpMix) { donut(c, 958 * S, 46 * S, 42 * S, l->wave, s.position[size_t(k)], !sounds || many, sounds ? col : rest, rest, 0);if (many) hands(c, 958 * S, 46 * S, 42 * S, heads); }
    const float tabW = 976.f / OrchestraStripTabs;
    for (int t = 0; t < OrchestraStripTabs; ++t) {
      const bool here = t == tab;const bool lit = (t == OpPlay && (q.play.direction || q.play.speed != OrchestraSpeedOne || q.play.fit || q.play.fadeIn || q.play.fadeOut)) || (t == OpWander && q.play.wander) || (t == OpCopies && q.play.copies) || (t == OpGlitch && q.play.glitch);
      d.box(24 + t * tabW, 94, tabW - 6, 62, here ? col : Panel);
      d.centre(24 + t * tabW, 112, tabW - 6, orchestraStripTabName(t), 36, here ? Ink : lit ? Bright : Dim);
      if (lit && !here) d.box(24 + t * tabW, 150, tabW - 6, 6, col, 3);   // (it is in use)
    }
    if (tab == OpMix) for (int f = 0; f < OrchestraStripFields; ++f) {
      const float y = 168 + f * 119;const bool on = s.stripField == f;
      d.box(24, y, 976, 111, on ? Chosen : Panel);if (on) d.frame(24, y, 976, 111, 4, col);
      d.text(52, y + 42, 240, orchestraStripName(f), 40, on ? Bright : Dim);
      const std::string v = orchestraStripValue(q, f);
      if (f == OsOut) { drawTrackOut(c, q.out, e.speakerMap.present, X(300), X(y + 22), X(66));continue; }
      const float a = f == OsLevel ? q.level : f == OsDelay ? q.delay : f == OsReverb ? q.reverb : 0;
      d.box(300, y + 45, 470, 22, Line, 5);
      if (f == OsPan) { d.box(534, y + 37, 2, 38, Dim, 0);d.box(535 + std::min(0.f, q.pan) * 235, y + 41, std::max(6.f, std::fabs(q.pan) * 235), 30, on ? col : Dim, 5); }
      else if (a > 0) d.box(300, y + 41, std::max(10.f, a * 470), 30, on ? col : Dim, 5);
      d.text(800, y + 40, 190, v, 44, on ? Bright : Dim);
    } else {
      const int rows = orchestraPlayRows(q.play, tab);const float pitch = rows > 5 ? 99 : 119, tall = pitch - 8, up = (111 - tall) / 2;const bool fits = orchestraFits(s, k);
      for (int f = 0; f < rows; ++f) {
        const float y = 168 + f * pitch;const bool on = std::clamp(s.stripField, 0, rows - 1) == f;const float bar = orchestraPlayBar(q.play, tab, f);
        const bool idle = tab == OpPlay && f == OrStretch && q.play.speed == OrchestraSpeedOne && !fits;   // (at the loop's own speed: nothing to do)
        d.box(24, y, 606, tall, on ? Chosen : Panel);if (on) d.frame(24, y, 606, tall, 4, col);
        d.text(48, y + 43 - up, 236, orchestraPlayName(q.play, tab, f), 36, on ? Bright : Dim);
        d.text(290, y + (bar < 0 ? 38 : 24) - up, 326, orchestraPlayValue(q.play, tab, f), 50, idle ? 0x6b655b : on ? Bright : 0xc8c0b2);
        if (bar >= 0) { d.box(290, y + 78 - up, 310, 14, Line, 4);if (bar > 0) d.box(290, y + 76 - up, std::max(8.f, 310 * bar), 18, on ? col : Dim, 4); }
      }
      const float cx = 818, cy = 440, r = 176;d.box(642, 168, 358, 587, Panel);
      if (l) {
        donut(c, cx * S, cy * S, r * S, l->wave, s.position[size_t(k)], !sounds || many, sounds ? col : rest, rest, l->bars);
        if (many) hands(c, cx * S, cy * S, r * S, heads);
        const float making = s.making[size_t(k)];
        if (making >= 0 && (q.play.speed != OrchestraSpeedOne || fits)) {   // the loop being made at its SPEED
          const bool plays = s.drafted[size_t(k)];   // (heard at that SPEED already; the better one follows)
          d.centre(cx - 76, cy - (plays ? 26 : 24), 152, plays ? orchestraPlayValue(q.play, OpPlay, 1) : std::to_string(int(making * 100)) + "%", plays ? 66 : 62, plays ? sounds ? Bright : Dim : Accent);
          d.centre(652, 672, 338, plays ? "REFINING " + std::to_string(int(making * 100)) + "%" : q.play.stretch ? "STRETCHING" : "LOADING", 38, Accent);
          d.box(672, 726, 298, 12, Line, 4);d.box(672, 726, std::max(8.f, 298 * making), 12, Accent, 4);
        } else if (s.refused[size_t(k)]) d.centre(652, 672, 338, s.refused[size_t(k)] == 1 ? "TOO LONG" : "NOT READ", 42, Red);
        else {
          d.centre(cx - 76, cy - 26, 152, orchestraPlayValue(q.play, OpPlay, 1), 66, sounds ? Bright : Dim);
          if (l->tempo != s.tempo) d.centre(652, 672, 338, std::to_string(l->tempo) + (fits ? " > " + std::to_string(s.tempo) : " BPM"), 50, fits ? Accent : Dim);   // (its own tempo)
        }
      } else smoothRing(c, cx * S, cy * S, (r - 12) * S, 8 * S, Line);
    }
  }
  // ================= the HALL
  else {
    drawOrchestraMark(c, X(24), X(10), X(88), Accent);
    d.text(130, 30, 190, std::to_string(s.tempo), 74, Bright);
    if (s.locked()) { const float lx = 306;   // (the key's)
      smoothRing(c, (lx + 15) * S, 50 * S, 12 * S, 5 * S, Dim);d.box(lx, 52, 30, 24, Dim, 4); }
    d.text(350, 38, 300, std::string(granolaRootName(s.root)) + " " + scaleName(s.scale), 42, Accent);
    beats(684, 54, 13);
    for (int b = 1; b <= 2; ++b) {   // - and +
      const float x = 824 + (b - 1) * 92;const bool on = s.onBar && s.bar == b;const uint32_t ink = on ? Bright : Accent;
      d.box(x, 16, 84, 78, on ? Chosen : Panel);d.box(x + 20, 50, 44, 10, ink, 2);if (b == 2) d.box(x + 37, 33, 10, 44, ink, 2);
      if (on) d.frame(x, 16, 84, 78, 4, Accent);
    }
    const int rows = (s.seats() + 3) / 4, row = s.selected / 4, first = std::clamp(row - (row > 0 ? 1 : 0), 0, std::max(0, rows - 2));
    const float cw = 238, ch = 318, gap = 8;
    for (int k = first * 4; k < std::min(s.seats(), first * 4 + 8); ++k) {
      const auto &q = s.seat[size_t(k)];const auto *l = s.loopOf(k);
      const float x = 24 + (k % 4) * (cw + gap), y = 108 + (k / 4 - first) * (ch + gap), cx = x + cw / 2, cy = y + 142;
      const bool on = k == s.selected && !s.onBar, taking = s.recording() && s.recordSeat == k;
      const uint32_t col = taking ? Red : l ? parliamentKindAccent(l->kind) : Line;
      d.box(x, y, cw, ch, on ? Chosen : Panel);
      if (taking) {
        donut(c, cx * S, cy * S, 108 * S, s.recordWave, s.recorder == OrWaiting ? 0 : s.recordAt, false, Red, 0x5a231e, s.takeBars);
        d.centre(cx - 50, cy - 19, 100, std::to_string(std::max(1, s.takeBars - int(s.recordAt * float(s.takeBars)))), 54, Bright);
        d.centre(x + 8, y + 268, cw - 16, parliamentKindName(s.recordKind), 32, Bright);
      } else if (l) {
        const int heard = s.heard[size_t(k)];const uint32_t rest = blend(col, 0, .62f);
        const bool turning = q.playing != (heard == 1) && int(std::floor(s.beat * 2)) & 1;   // (waiting for its bar: it blinks)
        const bool many = heard == 1 && s.heads[size_t(k)][0].loud > 0;
        donut(c, cx * S, cy * S, 108 * S, l->wave, s.position[size_t(k)], heard != 1 || many, heard == 1 ? turning ? rest : col : turning ? col : rest, rest, l->bars);
        if (many) hands(c, cx * S, cy * S, 108 * S, s.heads[size_t(k)]);
        d.centre(cx - 50, cy - (l->steps == 16 ? 19 : 36), 100, std::to_string(l->bars), 54, heard == 1 ? Bright : Dim);
        if (l->steps != 16) d.centre(cx - 50, cy + 12, 100, "x " + std::to_string(l->steps), 32, heard == 1 ? Accent : Dim);   // (a bar's steps)
        d.centre(x + 8, y + 268, cw - 16, l->name, 32, on || heard == 1 ? Bright : 0xc8c0b2);
        const float m = std::min(1.f, s.meter[size_t(k)] * 1.2f);if (m > .01f) d.box(x + 16, y + ch - 14, (cw - 32) * m, 6, col, 3);
      } else {
        smoothRing(c, cx * S, cy * S, 100 * S, 6 * S, on ? 0x6d5a38 : Line);
        d.box(cx - 5, cy - 36, 10, 72, on ? Accent : Line, 2);d.box(cx - 36, cy - 5, 72, 10, on ? Accent : Line, 2);
      }
      d.text(x + 14, y + 16, 70, std::to_string(k + 1), 38, on ? Bright : Dim);
      if (l && !taking && l->tempo != s.tempo && !q.play.fit) { const auto its = std::to_string(l->tempo);d.text(x + cw - 14 - smoothWidth(its, 34 * S) / S, y + 18, 90, its, 34, on ? Bright : Dim); }   // (it goes at a tempo of its own)
      if (on) d.frame(x, y, cw, ch, 5, Accent);
    }
    for (int r = 0; r < rows && rows > 2; ++r) d.box(1008, 420 - rows * 9 + r * 18, 8, 12, r >= first && r < first + 2 ? Bright : Line, 3);
    if (s.choosing) {   // the appliances, five across
      constexpr int Choices = ParliamentKinds - 1;
      d.box(24, 150, 976, 560, 0x0c0a07);d.frame(24, 150, 976, 560, 5, Accent);
      for (int i = 0; i < Choices; ++i) {
        const int kind = PkTracker + i;const float w = 179, h = 252, x = 44 + (i % 5) * (w + 10), y = 172 + (i / 5) * (h + 12);const bool on = i == s.chooseItem;
        d.box(x, y, w, h, on ? Chosen : Panel);
        drawKindMark(c, kind, X(x + w / 2 - 60), X(y + 34), X(120));
        d.centre(x + 6, y + 190, w - 12, parliamentKindName(kind), 27, on ? Bright : 0xc8c0b2);
        if (on) d.frame(x, y, w, h, 5, parliamentKindAccent(kind));
      }
    }
    if (s.ask) {
      d.box(112, 230, 800, 330, 0x0c0a07);d.frame(112, 230, 800, 330, 5, Accent);
      d.centre(132, 290, 760, (s.ask == 1 ? "CLEAR SEAT " : "REMOVE SEAT ") + std::to_string(s.ask == 1 ? s.selected + 1 : s.seats()) + "?", 60, Bright);
      for (int b = 0; b < 2; ++b) {
        const bool yes = b == 1, on = yes == s.askYes;const float x = 152 + b * 370;
        d.box(x, 400, 350, 120, on ? (yes ? Red : Accent) : Line);
        d.centre(x, 442, 350, yes ? (s.ask == 1 ? "CLEAR" : "REMOVE") : "KEEP", 50, on ? Ink : Bright);
      }
    }
  }
  if (!e.notice.empty()) {
    const bool detail = e.noticeDetailSerial == e.noticeSerial && !e.noticeDetail.empty();const float y = detail ? 230 : 300, h = detail ? 300 : 150;
    d.box(24, y, 976, h, 0x120f0a);d.frame(24, y, 976, h, 5, Accent);
    if (detail) { d.text(60, y + 50, 900, e.notice, 42, Dim);d.text(60, y + 140, 900, e.noticeDetail, 116, Bright); }
    else d.centre(44, y + h / 2 - 22, 936, e.notice, 64, Bright);
  }
}
} // namespace amalthea
