// PARLIAMENT's screens (docs/PARLIAMENT.md): the CHAMBER (eight seats, each its appliance's mark and colour, its
// sound's name, a lamp while it plays, its level), the appliances to seat, SNAPSHOTS, SESSIONS, SESSION SETTINGS and
// the MIXER. A seat's own pages are its appliance's.
#include "core.hpp"
#include "parliament.hpp"
#include "ui.hpp"
#include <utility>
#include <algorithm>
#include <cmath>
namespace amalthea {
namespace {
void disc(Canvas &c, float cx, float cy, float r, uint32_t col) {
  for (int y = int(-r); y <= int(r); ++y) { const int w = int(std::sqrt(std::max(0.f, r * r - float(y * y)))); c.rect(int(cx) - w, int(cy) + y, 2 * w + 1, 1, col); }
}
} // namespace
void drawKindMark(Canvas &c, int kind, int x, int y, int size) {
  const uint32_t a = parliamentKindAccent(kind);
  switch (kind) {
    case PkTracker: drawAmaltheaMark(c, x, y, size, a, 1);break;
    case PkDrumatic: drawDrumaticMark(c, x, y, size, a);break;
    case PkGranola: drawGranolaMark(c, x, y, size, a);break;
    case PkArsonist: drawArsonistMark(c, x, y, size, a);break;
    case PkAttic: drawAtticMark(c, x, y, size, a);break;
    case PkPlexus: drawPlexusMark(c, x, y, size, a);break;
    case PkUniverse: drawUniverseMark(c, x, y, size, a);break;
    case PkVault: drawVaultMark(c, x, y, size, a);break;
    case PkFireflies: drawFirefliesMark(c, x, y, size, a);break;
    case PkSeance: drawSeanceMark(c, x, y, size, a);break;
    default: break;
  }
}

// The mark: a hemicycle, three rows of seats around the floor, the front row lit.
void drawParliamentMark(Canvas &c, int x, int y, int size, uint32_t accent) {
  const float u = size / 128.f, cx = x + 64 * u, cy = y + 104 * u;
  const int rows[] = {5, 7, 9};
  for (int r = 0; r < 3; ++r) {
    const float radius = (40 + r * 22) * u;
    for (int k = 0; k < rows[r]; ++k) {
      const float t = 3.14159265f * (float(k) + .5f) / float(rows[r]);
      disc(c, cx - std::cos(t) * radius, cy - std::sin(t) * radius, (7.5f - r * .8f) * u, r == 0 ? accent : r == 1 ? 0xd8cdf5 : 0x8f84ad);
    }
  }
  c.rect(int(cx - 18 * u), int(cy - 6 * u), int(36 * u), std::max(2, int(10 * u)), 0xe8ecef);   // the floor's table
  c.rect(int(x + 8 * u), int(cy + 12 * u), int(112 * u), std::max(2, int(6 * u)), accent);
}

void drawParliamentUI(Canvas &c, const Editor &e) {
  c.rect(0, 0, c.w, c.h, 0x07060b);
  if (!e.parliament) return;
  const auto &p = *e.parliament;
  const float S = c.w / 1024.f;
  auto X = [&](float n) { return int(n * S); };
  auto box = [&](float x, float y, float w, float h, uint32_t col) { c.rect(X(x), X(y), std::max(1, X(w)), std::max(1, X(h)), col); };
  auto frame = [&](float x, float y, float w, float h, float t, uint32_t col) { box(x, y, w, t, col); box(x, y + h - t, w, t, col); box(x, y, t, h, col); box(x + w - t, y, t, h, col); };
  auto text = [&](float x, float y, float w, const std::string &s, int size, uint32_t col) { c.textFit(X(x), X(y), X(w), s, X(float(size)), col); };
  auto centre = [&](float x, float y, float w, const std::string &s, int size, uint32_t col) {
    size = std::min(size, int((w - 8) * 32 / (24 * std::max<size_t>(1, s.size()))));
    text(x + (w - float(s.size()) * size * 24 / 32) / 2, y, w, s, size, col);
  };
  constexpr uint32_t accent = ParliamentAccent, bright = 0xeeeaf6, dim = 0x847d93, panel = 0x16131e, line = 0x302a3d, ink = 0x0b0910, chosen = 0x231d33, gold = 0xe8c060;
  auto play = [&](float x, float y, float h, uint32_t col) { for (int q = 0; q < int(h); ++q) box(x, y + q, 1 + (q < h / 2 ? q : h - q) * 1.1f, 1, col); };
  // the beat: four lamps, the first gold
  auto beats = [&](float x, float y, float s) {
    for (int b = 0; b < 4; ++b) { const bool lit = p.running && int(p.beat) % 4 == b; box(x + b * (s + 8), y, s, s, lit ? (b ? accent : gold) : line); }
  };

  // ================= SNAPSHOTS and SESSIONS
  if (e.page == Page::ParliamentSnapshots || e.page == Page::ParliamentSessions) {
    const bool snapshots = e.page == Page::ParliamentSnapshots;
    const int count = snapshots ? ParliamentSnapshots : ParliamentSessionSlots, slot = snapshots ? p.snapshotSlot : p.sessionSlot;
    const int active = snapshots ? p.activeSnapshot : p.activeSession;
    drawParliamentMark(c, X(24), X(14), X(80), accent);
    text(120, 24, 620, snapshots ? "SNAPSHOTS" : "SESSIONS", 52, accent);
    if (active >= 0) text(snapshots ? 760 : 620, 30, 240, std::to_string(active + 1), 44, bright);
    if (!snapshots) {   // + : a blank slate
      const int px = 882, py = 18, pw = 118, ph = 80;const bool pon = p.sessionNew;
      box(px, py, pw, ph, pon ? 0x3a2c5a : panel);
      box(px + pw / 2 - 5, py + 16, 10, ph - 32, pon ? bright : accent);
      box(px + pw / 2 - 24, py + ph / 2 - 5, 48, 10, pon ? bright : accent);
      if (pon) frame(px, py, pw, ph, 5, accent);
    }
    const int top = 112, cellW = 118, cellH = 76, gap = 4;
    for (int k = 0; k < count; ++k) {
      const int x = 24 + (k % 8) * (cellW + gap), y = top + (k / 8) * (cellH + gap);
      const bool full = snapshots ? p.stored[size_t(k)] : p.sessionState[size_t(k)] == 1, damaged = !snapshots && p.sessionState[size_t(k)] == 2;
      const bool on = k == slot && (snapshots || !p.sessionNew);
      box(x, y, cellW, cellH, full ? 0x3a2c5a : damaged ? 0x5a1414 : panel);
      if (k == active) box(x, y + cellH - 8, cellW, 8, gold);
      if (snapshots && k == p.cuedSnapshot && int(p.beat * 2) % 2 == 0) box(x, y + cellH - 8, cellW, 8, accent);   // (cued: on the next bar)
      if (on) frame(x, y, cellW, cellH, 5, accent);
      centre(x, snapshots && full ? y + 2 : y + cellH / 2 - 20, cellW, std::to_string(k + 1), snapshots && full ? 30 : 34, on ? bright : full ? 0xd8cdf5 : dim);
      if (snapshots && full) {   // the seats it holds: a dot each, in its appliance's colour
        for (int s = 0; s < ParliamentSeats; ++s) {
          const int kind = std::as_const(p.snapshots)[size_t(k)].seat[size_t(s)].kind;
          box(x + 12 + (s % 4) * 25, y + 45 + (s / 4) * 11, 20, 8, kind ? parliamentKindAccent(kind) : line);
        }
      }
    }
  }
  // ================= SESSION SETTINGS: TEMPO (TEMPO, ROOT, SCALE), DELAY, REVERB, COMP
  else if (e.page == Page::ParliamentSettings) {
    const int tabW = 980 / ParliamentSettingsTabs;
    for (int k = 0; k < ParliamentSettingsTabs; ++k) {
      const bool on = k == p.settingsTab;
      box(24 + k * tabW, 14, tabW - 6, 78, on ? accent : panel);
      centre(24 + k * tabW, 24, tabW - 6, parliamentSettingsTabName(k), 44, on ? ink : dim);
    }
    if (p.settingsTab == PtSpeakers) {   // SPEAKERS: every output there is and the channel it plays (every appliance's)
      float meters[SpeakerOutputs];for (int k = 0; k < SpeakerOutputs; ++k) meters[k] = speakerMeters()[size_t(k)].load(std::memory_order_relaxed);
      drawSpeakersTab(c, e.speakerMap, p.settingsField, accent, meters);
    }
    const int fields = p.settingsTab == PtSpeakers ? 0 : parliamentSettingsFields(p.settingsTab), rowH = p.settingsTab == PtTempo ? 180 : fields > 6 ? 91 : 104;
    for (int f = 0; f < fields; ++f) {
      const int y = 112 + f * rowH;
      const bool on = p.settingsField == f;
      box(24, y, 976, rowH - 10, on ? chosen : panel);
      if (on) frame(24, y, 976, rowH - 10, 5, accent);
      const std::string value = parliamentSettingsValue(p, p.settingsTab, f);
      const float bar = parliamentSettingsBar(p, p.settingsTab, f);
      if (p.settingsTab == PtTempo) {
        text(52, y + 20, 300, parliamentSettingsFieldName(p.settingsTab, f), 40, on ? accent : dim);
        text(360, y + 40, 620, value, 88, on ? bright : dim);
        if (f == 0) beats(840, y + 128, 26);
        continue;
      }
      text(52, y + 26, 300, parliamentSettingsFieldName(p.settingsTab, f), 40, on ? accent : dim);
      if (bar < 0) { text(360, y + 13, 620, value, 60, on ? bright : dim); continue; }   // (ON / OFF, a PROFILE)
      box(360, y + 38, 420, 18, line);
      box(360, y + 34, std::max(6.f, 420 * bar), 26, on ? accent : dim);
      text(810, y + 24, 180, value, 40, on ? bright : dim);
    }
  }
  // ================= MIXER: a strip per seat, in its appliance's colour; its OUT at the foot (ENTER)
  else if (e.page == Page::ParliamentMixer) {
    drawParliamentMark(c, X(24), X(14), X(80), accent);
    text(120, 24, 620, "MIXER", 52, accent);
    for (int k = 0; k < ParliamentSeats; ++k) {
      const auto &s = p.seat[size_t(k)];
      const int x = 24 + k * 122, w = 118;
      const bool on = k == p.selected, heard = p.audible(k) && s.kind != PkEmpty;
      const uint32_t col = s.kind ? parliamentKindAccent(s.kind) : line;
      box(x, 100, w, 650, on ? chosen : panel);
      box(x, 100, w, 6, col);
      centre(x, 114, w, std::to_string(k + 1), 52, on ? accent : s.kind ? bright : dim);
      if (s.kind == PkEmpty) continue;
      if (s.playing) play(x + 10, 126, 22, col);
      centre(x, 184, w, std::to_string(int(std::lround(s.level * 100))) + "%", 34, heard ? bright : dim);
      const int top = 248, rail = 390, fy = top + int((1 - s.level) * rail);
      {   // OUT: the channels it plays on, in the first one's colour (grey: no output plays them, so 1-2)
        const bool heardOut = trackOutHeard(s.out, e.speakerMap.present) == s.out;
        box(x + 8, 668, w - 16, 70, heardOut ? speakerChannelColour(trackOutLeft(s.out) + 1) : line);
        centre(x + 8, 680, w - 16, trackOutName(s.out), 40, heardOut ? 0x111111 : dim);
      }
      if (on) frame(x + 10, top - 18, w - 20, rail + 36, 4, accent);
      box(x + 52, top, 8, rail, ink);
      for (int tick = 0; tick <= 10; ++tick) box(x + 24, top + tick * rail / 10, 18, tick % 5 ? 1 : 2, line);
      box(x + 30, fy - 8, 52, 16, heard ? col : 0x4a4a4a);
      box(x + 34, fy - 1, 44, 2, ink);
      const float m = std::min(1.f, p.meter[size_t(k)] * 1.4f);
      box(x + 94, top, 6, rail, line);
      if (m > .01f) box(x + 94, top + rail - int(m * rail), 6, int(m * rail), col);
    }
  }
  // ================= the CHAMBER: the session along the top, the eight seats in two rows of four
  else {
    drawParliamentMark(c, X(24), X(10), X(88), accent);
    text(128, 18, 300, std::to_string(p.tempo), 72, bright);
    text(128 + 24 * 3 * 72 / 32 + 12, 44, 120, "BPM", 32, dim);
    text(420, 22, 420, std::string(granolaRootName(p.root)) + " " + scaleName(p.scale), 56, accent);
    beats(860, 46, 26);
    const float cw = 238, ch = 316, gap = 10, top = 112;
    for (int k = 0; k < ParliamentSeats; ++k) {
      const auto &s = p.seat[size_t(k)];
      const float x = 24 + (k % 4) * (cw + gap), y = top + (k / 4) * (ch + gap);
      const bool on = k == p.selected;
      const uint32_t col = s.kind ? parliamentKindAccent(s.kind) : line;
      box(x, y, cw, ch, on ? chosen : panel);
      box(x, y, cw, 8, col);
      text(x + 14, y + 18, 80, std::to_string(k + 1), 48, on ? bright : dim);
      if (s.kind == PkEmpty) {   // an empty seat: a +
        box(x + cw / 2 - 6, y + 110, 12, 92, on ? accent : line);
        box(x + cw / 2 - 46, y + 150, 92, 12, on ? accent : line);
      } else {
        drawKindMark(c, s.kind, X(x + cw / 2 - 64), X(y + 24), X(128));
        centre(x + 8, y + 172, cw - 16, parliamentSeatName(e, k), 40, on ? bright : 0xc8c2d4);
        centre(x + 8, y + 220, cw - 16, parliamentSeatDetail(e, k), 28, dim);
        // playing: the triangle lit (waiting for the bar: it blinks with the beat)
        const bool waiting = s.playing && !p.heard[size_t(k)];
        if (s.playing && (!waiting || int(p.beat * 2) % 2 == 0)) play(x + 16, y + 266, 32, waiting ? gold : col);
        else if (!s.playing) box(x + 16, y + 270, 24, 24, line);
        // its level and what it sounds now
        const float m = std::min(1.f, p.meter[size_t(k)] * 1.4f);
        box(x + 64, y + 278, cw - 84, 12, line);
        if (m > .01f && p.audible(k)) box(x + 64, y + 278, (cw - 84) * m, 12, col);
      }
      if (on) frame(x, y, cw, ch, 6, accent);
    }
    // ENTER on an empty seat: the appliances as on the home screen, three across, two rows a page
    if (p.choosing) {
      box(24, 150, 976, 560, 0x0e0b16);frame(24, 150, 976, 560, 6, accent);
      constexpr int Choices = ParliamentChoices, PerPage = 6;
      const int first = p.chooseItem / PerPage * PerPage;
      for (int i = first; i < std::min(Choices, first + PerPage); ++i) {
        const int kind = PkTracker + i, cell = i - first;
        const float w = 296, h = 254, x = 48 + (cell % 3) * (w + 16), y = 174 + (cell / 3) * (h + 16);
        const bool on = i == p.chooseItem;
        bool full = true;
        for (int t = 0; t < parliamentCapacity(kind); ++t) if (p.seatOf(kind, t) < 0) full = false;
        box(x, y, w, h, on ? chosen : panel);
        box(x, y, w, 8, full ? line : parliamentKindAccent(kind));
        drawKindMark(c, kind, X(x + w / 2 - 56), X(y + 24), X(112));
        centre(x + 6, y + 150, w - 12, parliamentKindName(kind), 40, full ? dim : on ? bright : 0xc8c2d4);
        centre(x + 6, y + 204, w - 12, std::to_string(p.count(kind)) + " / " + std::to_string(parliamentCapacity(kind)), 32, full ? 0xc8402a : dim);
        if (on) frame(x, y, w, h, 6, parliamentKindAccent(kind));
      }
      if (Choices > PerPage) {   // the pages: a dot each
        const int pages = (Choices + PerPage - 1) / PerPage;
        for (int k = 0; k < pages; ++k) box(512 - pages * 14 + k * 28, 692, 14, 8, k == first / PerPage ? bright : line);
      }
    }
    // SHIFT + ENTER: EMPTY the seat? KEEP / EMPTY
    if (p.emptyAsk) {
      box(112, 230, 800, 330, 0x0e0b16);frame(112, 230, 800, 330, 6, accent);
      centre(132, 262, 760, "EMPTY SEAT " + std::to_string(p.selected + 1) + "?", 56, bright);
      for (int b = 0; b < 2; ++b) {
        const bool yes = b == 1, on = yes == p.emptyYes;
        const float x = 152 + b * 370;
        box(x, 400, 350, 120, on ? (yes ? 0xc8402a : accent) : line);
        centre(x, 432, 350, yes ? "EMPTY" : "KEEP", 56, on ? ink : bright);
      }
    }
  }
  // ---- popups: a value (name, then the value big), or a short notice
  if (!e.notice.empty()) {
    const bool detail = e.noticeDetailSerial == e.noticeSerial && !e.noticeDetail.empty();
    const float y = detail ? 230 : 300, h = detail ? 300 : 150;
    box(24, y, 976, h, accent);box(30, y + 6, 964, h - 12, 0x100d18);
    if (detail) { text(60, y + 34, 900, e.notice, 40, dim);text(60, y + 100, 900, e.noticeDetail, 110, bright); }
    else centre(24, y + h / 2 - 34, 976, e.notice, 64, bright);
  }
}
} // namespace amalthea
