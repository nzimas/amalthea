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

// ---- raster helpers (device pixels): spans, so a disc or a ring costs its rows
namespace {
void span(Canvas &c, int x0, int x1, int y, uint32_t col) {
  if (y < 0 || y >= c.h) return;
  x0 = std::max(0, x0); x1 = std::min(c.w - 1, x1);
  col |= 0xff000000u;   // opaque, as Canvas::rect writes (the screen shows a pixel without it black)
  for (int x = x0; x <= x1; ++x) c.pixels[size_t(y * c.w + x)] = col;
}
void disc(Canvas &c, int cx, int cy, int r, uint32_t col) {
  for (int dy = -r; dy <= r; ++dy) { const int h = int(std::sqrt(float(r * r - dy * dy)) + .5f); span(c, cx - h, cx + h, cy + dy, col); }
}
void ring(Canvas &c, int cx, int cy, int r, int inner, uint32_t col) {
  inner = std::max(0, inner);
  for (int dy = -r; dy <= r; ++dy) {
    const int h = int(std::sqrt(float(r * r - dy * dy)) + .5f);
    if (std::abs(dy) >= inner) { span(c, cx - h, cx + h, cy + dy, col); continue; }
    const int hi = int(std::sqrt(float(inner * inner - dy * dy)) + .5f);
    span(c, cx - h, cx - hi, cy + dy, col); span(c, cx + hi, cx + h, cy + dy, col);
  }
}
void thick(Canvas &c, float x0, float y0, float x1, float y1, float t, uint32_t col) {
  const float len = std::hypot(x1 - x0, y1 - y0);
  const int steps = std::max(1, int(len));
  const int r = std::max(0, int(t / 2));
  for (int i = 0; i <= steps; ++i) {
    const float q = float(i) / float(steps);
    const int x = int(x0 + (x1 - x0) * q + .5f), y = int(y0 + (y1 - y0) * q + .5f);
    for (int dy = -r; dy <= r; ++dy) span(c, x - r, x + r, y + dy, col);
  }
}
uint32_t mix(uint32_t a, uint32_t b, float q) {   // a .. b
  q = std::clamp(q, 0.f, 1.f);
  auto ch = [&](int s) { return uint32_t(float(a >> s & 255) * (1 - q) + float(b >> s & 255) * q + .5f) << s; };
  return ch(16) | ch(8) | ch(0);
}

// BALLSY: the box at the left turning, its walls the key (each lit while its note sounds, the roots marked),
// the balls with their trails, a ripple where each hit lands, sparks where balls meet; at the right the notes
// flow out of the box, high notes high, coloured by what made them (a hit, an echo, a chord, a scattered note).
void drawBallsy(Canvas &c, const GranolaState &g, int sel, int wx, int wy, int ww, int wh) {
  c.textFit(int((wx + 400) * c.w / 1024.f), int((wy + 10) * c.w / 1024.f), int(420 * c.w / 1024.f), g.track[size_t(sel)].name, int(28 * c.w / 1024.f), 0x8c8577);
  constexpr uint32_t accent = GranolaAccent, bright = 0xf6f1e7, panel = 0x16130e, line = 0x2c271e;
  constexpr uint32_t hitCol = 0xf2b25c, echoCol = 0x9c7a48, chordCol = 0xd9774a, scatterCol = 0xf6f1e7;
  const float S = c.w / 1024.f;
  const auto &b = g.ballsy[size_t(sel)];
  const float now = b.now;
  int scaleSize = 0;{ const uint16_t m = scaleMask(g.scale); for (int i = 0; i < 12; ++i) scaleSize += m >> i & 1; }
  scaleSize = std::max(1, scaleSize);
  const int segments = std::max(1, b.segments);
  const bool circle = b.sides > 8;
  const float R = 150, cx = float(wx + 206), cy = float(wy + wh / 2);
  auto P = [&](float x, float y, float &px, float &py) { px = (cx + x * R) * S; py = (cy + y * R) * S; };
  auto colourOf = [&](int kind) { return kind == GranolaState::Ballsy::Echo ? echoCol : kind == GranolaState::Ballsy::Harmony ? chordCol : kind == GranolaState::Ballsy::Scattered ? scatterCol : hitCol; };
  // Each wall segment's light: its notes now sounding or just struck.
  std::array<float, 256> glow{};std::array<uint32_t, 256> glowCol{};
  for (const auto &n : b.notes) {
    if (n.where < 0) continue;
    const float age = now - n.at;
    if (age < 0 || age > n.length + .6f) continue;
    const int k = std::clamp(int(n.where * float(segments)), 0, std::min(segments, 256) - 1);
    const float v = (.35f + .65f * n.velocity / 127.f) * (age < n.length ? 1.f - .4f * age / std::max(.01f, n.length) : .6f * std::exp(-(age - n.length) * 6));
    if (v > glow[size_t(k)]) { glow[size_t(k)] = v; glowCol[size_t(k)] = colourOf(n.kind); }
  }
  // The walls, segment by segment.
  auto wallPoint = [&](float u, float &x, float &y) {   // u: 0 .. 1 clockwise round the walls (the physics' own)
    if (circle) { const float a = b.angle + 1.5707963f + u * 6.2831853f; x = std::cos(a); y = std::sin(a); return; }
    const float f = u * float(b.sides);
    const int w = std::min(b.sides - 1, int(f));
    const float along = (f - float(w)) * 2 - 1;
    const float mid = b.angle + 1.5707963f + float(w) * 6.2831853f / float(b.sides);
    const float inner = std::cos(3.14159265f / float(b.sides)), half = std::sin(3.14159265f / float(b.sides));
    x = std::cos(mid) * inner - std::sin(mid) * along * half;
    y = std::sin(mid) * inner + std::cos(mid) * along * half;
  };
  for (int k = 0; k < segments; ++k) {
    const float lit = k < 256 ? glow[size_t(k)] : 0;
    const bool root = k % scaleSize == 0;
    const uint32_t rest = root ? 0x9a8a6a : (k % 2 ? 0x6a604e : 0x5a5244);
    const uint32_t col = lit > 0 ? mix(rest, glowCol[size_t(k)], std::min(1.f, lit * 1.4f)) : rest;
    const float t = (lit > 0 ? 10 + 8 * lit : 8) * S;
    const int pieces = circle ? std::max(2, 48 / segments + 1) : 1;
    const float gap = .0025f;
    for (int q = 0; q < pieces; ++q) {
      float x0, y0, x1, y1, px0, py0, px1, py1;
      wallPoint((float(k) + gap + (1 - 2 * gap) * float(q) / float(pieces)) / float(segments), x0, y0);
      wallPoint((float(k) + gap + (1 - 2 * gap) * float(q + 1) / float(pieces)) / float(segments), x1, y1);
      P(x0, y0, px0, py0); P(x1, y1, px1, py1);
      thick(c, px0, py0, px1, py1, t, col);
    }
    if (root) {   // the key's root: a notch pointing in
      float x, y, px, py, qx, qy;wallPoint(float(k) / float(segments), x, y);
      P(x, y, px, py); P(x * .9f, y * .9f, qx, qy);
      thick(c, px, py, qx, qy, 5 * S, lit > 0 ? bright : 0xc8b48a);
    }
  }
  // Ripples where hits land, and sparks where balls meet.
  for (const auto &n : b.notes) {
    const float age = now - n.at;
    if (n.kind != GranolaState::Ballsy::Hit || age < 0 || age > .45f) continue;
    float px, py;P(n.hx, n.hy, px, py);
    const float r = (6 + age * 90) * S;
    ring(c, int(px), int(py), int(r), int(r - 3 * S), mix(hitCol, panel, age / .45f));
  }
  for (const auto &sp : b.sparks) {
    const float age = now - sp.at;
    if (age < 0 || age > .3f) continue;
    float px, py;P(sp.x, sp.y, px, py);
    const float r = (8 + age * 50) * S;const uint32_t col = mix(bright, panel, age / .3f);
    for (int k = 0; k < 4; ++k) { const float a = .785f + k * 1.5708f; thick(c, px + std::cos(a) * r * .4f, py + std::sin(a) * r * .4f, px + std::cos(a) * r, py + std::sin(a) * r, 2 * S, col); }
  }
  // The balls, each with a short trail (the last places this screen saw it).
  static std::array<std::array<std::array<float, 2>, 8>, GranolaTracks * BallsyMaxBalls> trail{};
  static std::array<float, GranolaTracks> seen{};
  const bool moved = now != seen[size_t(sel)];
  seen[size_t(sel)] = now;
  for (int i = 0; i < b.balls && i < BallsyMaxBalls; ++i) {
    auto &tr = trail[size_t(sel * BallsyMaxBalls + i)];
    if (moved && b.running) { std::move_backward(tr.begin(), tr.end() - 1, tr.end()); tr[0] = {b.x[size_t(i)], b.y[size_t(i)]}; }
    if (!b.running) for (auto &p : tr) p = {b.x[size_t(i)], b.y[size_t(i)]};
    for (int k = int(tr.size()) - 1; k >= 1; --k) {   // a streak, thinning and fading behind it
      float px, py, qx, qy;P(tr[size_t(k)][0], tr[size_t(k)][1], px, py);P(tr[size_t(k - 1)][0], tr[size_t(k - 1)][1], qx, qy);
      if (std::hypot(qx - px, qy - py) > 60 * S) continue;   // (thrown again: no streak across the box)
      thick(c, px, py, qx, qy, (18 - k * 1.8f) * S, mix(accent, panel, .1f + k * .09f));
    }
    float px, py;P(b.x[size_t(i)], b.y[size_t(i)], px, py);
    disc(c, int(px), int(py), int(14 * S), b.running ? bright : 0xb0a898);
  }
  // The notes flowing out: newest at the box, drifting right; high notes high.
  const float rx0 = float(wx + 400), rx1 = float(wx + ww - 24), ry0 = float(wy + 58), ry1 = float(wy + wh - 70);
  constexpr float Span = 4.f;   // seconds across
  const int lowDeg = -2, highDeg = segments + 2;   // (an FX note past the walls sits at the edge)
  auto yOf = [&](int degree) { return ry1 - (float(std::clamp(degree, lowDeg, highDeg - 1) - lowDeg) + .5f) / float(highDeg - lowDeg) * (ry1 - ry0); };
  for (int d = 0; d <= segments; d += scaleSize) { const float y = yOf(d) + 6; for (float x = rx0; x < rx1; x += 10) c.rect(int(x * S), int(y * S), std::max(1, int(4 * S)), std::max(1, int(2 * S)), line); }
  for (const auto &n : b.notes) {
    const float age = now - n.at;
    if (n.at < -50 || age < 0 || age > Span) continue;
    const float x = rx0 + age / Span * (rx1 - rx0), w = std::max(10.f, n.length / Span * (rx1 - rx0));
    const float y = yOf(n.degree), h = std::min(5 + 7 * n.velocity / 127.f, (ry1 - ry0) / float(highDeg - lowDeg) - 1);
    const float fade = std::min(1.f, age / Span * 1.2f);
    const uint32_t col = mix(colourOf(n.kind), panel, .15f + .7f * fade);
    const float xe = std::min(rx1, x + w);
    if (xe > x) c.rect(int(x * S), int((y - h / 2) * S), std::max(1, int((xe - x) * S)), std::max(1, int(h * S)), col);
    if (age < .12f) c.rect(int(x * S), int((y - h / 2 - 3) * S), std::max(1, int(5 * S)), std::max(1, int((h + 6) * S)), bright);
  }
}
} // namespace

// LILLIPUT: two racks of four channel modules (1 .. 4 left, 5 .. 8 right), each always framed in its colour. Between
// them only what connects channel to channel: a line in the listening channel's colour from the channel it hears.
// The buses, the sends and the rack's other slots stay hidden (a module names its input, and its insert).
uint32_t lilColour(int c) {
  static const uint32_t col[LIL_NCH] = {0xf2b25c, 0xe0784c, 0xd9a0c8, 0x8fc9a8, 0x7fb0e0, 0xf0d070, 0xb48cf0, 0x5cd0c8};
  return col[std::clamp(c, 0, LIL_NCH - 1)];
}
void drawLilliput(Canvas &c, const GranolaState &g, int sel, int wx, int wy, int ww, int wh) {
  (void)wh;
  const float S = c.w / 1024.f;
  auto X = [&](float n) { return int(n * S); };
  auto box = [&](float x, float y, float w, float h, uint32_t col) { c.rect(X(x), X(y), std::max(1, X(w)), std::max(1, X(h)), col); };
  auto frame = [&](float x, float y, float w, float h, float t, uint32_t col) { box(x, y, w, t, col); box(x, y + h - t, w, t, col); box(x, y, t, h, col); box(x + w - t, y, t, h, col); };
  auto text = [&](float x, float y, float w, const std::string &t, int size, uint32_t col) { c.textFit(X(x), X(y), X(w), t, X(float(size)), col); };
  auto textW = [](const std::string &t, int size) { return int(t.size()) * size * 24 / 32; };
  constexpr uint32_t bright = 0xf6f1e7, dim = 0x8c8577, line = 0x2c271e, strip = 0x1f1b14, off = 0x4a4438;
  const auto &t = g.track[size_t(sel)];
  const auto &p = t.lil;
  const auto &rep = g.lil[size_t(sel)];
  const int chosen = g.lilChannel[size_t(sel)];
  constexpr int stripW = 270, stripH = 72, pitch = 80, top = 8;
  auto stripX = [&](int ch) { return ch < 4 ? wx + 10 : wx + ww - 10 - stripW; };
  auto stripY = [&](int ch) { return wy + top + (ch % 4) * pitch; };
  auto portX = [&](int ch) { return float(ch < 4 ? wx + 10 + stripW : wx + ww - 10 - stripW); };
  auto portY = [&](int ch) { return float(stripY(ch) + stripH / 2); };
  auto on = [&](int ch) { return rep.alive[size_t(ch)] || p.ch[ch].level > 0 || p.ch[ch].send1 > 0 || p.ch[ch].send2 > 0; };
  // a link glows as the listening channel sounds
  auto glow = [&](int ch) { const float m = std::min(1.f, rep.meter[size_t(ch)]); return mix(mix(lilColour(ch), 0x14110c, .5f), lilColour(ch), ch == chosen ? 1.f : .4f + .6f * m); };
  // a cable: a cubic curve that sags a little, as a patch lead hangs
  auto cable = [&](float x0, float y0, float x1, float y1, float c0x, float c0y, float c1x, float c1y, float w, uint32_t col) {
    float px = x0, py = y0;
    for (int i = 1; i <= 32; ++i) {
      const float q = i / 32.f, r = 1 - q;
      const float x = r * r * r * x0 + 3 * r * r * q * c0x + 3 * r * q * q * c1x + q * q * q * x1;
      const float y = r * r * r * y0 + 3 * r * r * q * c0y + 3 * r * q * q * c1y + q * q * q * y1;
      thick(c, px * S, py * S, x * S, y * S, w, col);
      px = x; py = y;
    }
  };
  // ---- the patch bay in the middle: the buses as jacks, a column for each rack
  enum { JMixL, JMixR, JSend1, JSend2, JRet1, JRet2, Jacks };
  static const char *jackName[Jacks] = {"MIX L", "MIX R", "SEND 1", "SEND 2", "RTN 1", "RTN 2"};
  constexpr int bayW = 168, jackPitch = 48;
  const int bayX = wx + ww / 2 - bayW / 2, rackMid = wy + top + (3 * pitch + stripH) / 2;
  const int bayY = rackMid - Jacks * jackPitch / 2 - 10, bayH = Jacks * jackPitch + 20;
  auto jackY = [&](int j) { return float(rackMid + (j - (Jacks - 1) / 2.f) * jackPitch); };
  auto jackX = [&](int ch) { return float(ch < 4 ? bayX + 20 : bayX + bayW - 20); };
  auto jackOf = [](int src) {
    switch (src) {
    case LIL_SRC_MIXL: return int(JMixL); case LIL_SRC_MIXR: return int(JMixR); case LIL_SRC_SND1: return int(JSend1);
    case LIL_SRC_SND2: return int(JSend2); case LIL_SRC_RET1: return int(JRet1); case LIL_SRC_RET2: return int(JRet2);
    default: return -1;
    }
  };
  auto bay = [&] {
    box(bayX, bayY, bayW, bayH, 0x18150f);
    frame(bayX, bayY, bayW, bayH, 2, 0x3a342a);
    for (int j = 0; j < Jacks; ++j) {
      const std::string n = jackName[j];
      text(float(bayX + (bayW - textW(n, 20)) / 2), jackY(j) - 10, bayW - 50, n, 20, dim);
      for (int side = 0; side < 2; ++side) {
        const int jx = X(side ? bayX + bayW - 20 : bayX + 20);
        ring(c, jx, X(jackY(j)), X(11), X(6), 0x5a5246);
      }
    }
  };
  // ---- each channel's input as a lead: from a jack, from another channel, or looped back on itself. A lead from
  // the other rack runs behind the bay (drawn first), the rest in front of it.
  for (int pass = 0; pass < 2; ++pass) {
  if (pass) bay();
  for (int ch = 0; ch < LIL_NCH; ++ch) {
    const int src = p.ch[ch].src;
    if (!on(ch) && ch != chosen) continue;
    const bool across = src >= LIL_SRC_CH1 && ((src - LIL_SRC_CH1 < 4) != (ch < 4));
    if (across != !pass) continue;   // (the chosen channel's, even silent: what it would hear)
    const uint32_t col = on(ch) ? glow(ch) : off;
    const float w = (ch == chosen ? 6.f : 4.f) * S, out = ch < 4 ? 1.f : -1.f;
    const float x0 = portX(ch), y0 = portY(ch);
    if (const int j = jackOf(src); j >= 0) {
      const float x1 = jackX(ch), y1 = jackY(j), sag = 18 + std::abs(y1 - y0) * .15f, dx = (x1 - x0) * .45f;
      cable(x0, y0, x1, y1, x0 + dx, y0 + sag, x1 - dx, y1 + sag, w, col);
      disc(c, X(x1), X(y1), X(7), col);
      disc(c, X(x0), X(y0), X(7), col);
    } else if (src == LIL_SRC_PRE || src == LIL_SRC_POST) {   // its own output back in: a short loop at its door
      const float ya = y0 - 16, yb = y0 + 16, reach = out * 56;
      cable(x0, ya, x0, yb, x0 + reach, ya - 10, x0 + reach, yb + 10, w, col);
      disc(c, X(x0), X(ya), X(6), col);
      disc(c, X(x0), X(yb), X(6), col);
    } else if (src >= LIL_SRC_CH1) {
      const int from = src - LIL_SRC_CH1;
      const float x1 = portX(from), y1 = portY(from);
      if ((from < 4) == (ch < 4)) {   // one rack: out and back, a C
        const float reach = out * float(60 + 14 * (ch % 4) + 6 * (from % 4));
        cable(x1, y1, x0, y0, x1 + reach, y1, x0 + reach, y0, w, col);
      } else {
        const float dx = (x0 - x1) * .35f, sag = 30;
        cable(x1, y1, x0, y0, x1 + dx, y1 + sag, x0 - dx, y0 + sag, w, col);
      }
      disc(c, X(x1), X(y1), X(7), col);
      disc(c, X(x0), X(y0), X(7), col);
    }
  }
  }
  // ---- the modules
  for (int ch = 0; ch < LIL_NCH; ++ch) {
    const int x = stripX(ch), y = stripY(ch);
    const bool here = ch == chosen, live = on(ch);
    const auto &q = p.ch[ch];
    box(x, y, stripW, stripH, here ? 0x2a2214 : strip);
    frame(x, y, stripW, stripH, here ? 6 : 3, here ? GranolaAccent : live ? mix(lilColour(ch), 0x14110c, .35f) : off);
    const std::string num = std::to_string(ch + 1);
    const int nx = ch < 4 ? x + 14 : x + stripW - 14 - textW(num, 56);
    text(float(nx), float(y + 8), 64, num, 56, live ? lilColour(ch) : off);
    // its meter, the fader's place on it (LEVEL); muted, the meter is dark
    const int mx = ch < 4 ? x + 66 : x + 18, mw = stripW - 84, my = y + 48;
    box(mx, my, mw, 12, line);
    const float m = std::min(1.f, rep.meter[size_t(ch)]);
    if (m > .005f && live) box(ch < 4 ? mx : mx + mw - std::max(2.f, m * mw), my, std::max(2.f, m * mw), 12, q.mute ? off : lilColour(ch));
    if (q.level) { const float lv = float(q.level) / float(LIL_LVL_MAX); const int lx = ch < 4 ? mx + int(lv * mw) : mx + mw - int(lv * mw); box(lx - 2, my - 6, 4, 24, live ? bright : dim); }
    // its input, and its insert
    text(float(mx), float(y + 12), 96, lil_src_name(q.src), 22, live ? (here ? bright : dim) : off);
    if (p.slot[ch].in == LIL_FI_INS && !p.slot[ch].bypass) {
      const std::string fx = lil_fx_name(p.slot[ch].fx);
      const int fw = std::min(86, textW(fx, 20) + 12), fx0 = ch < 4 ? x + stripW - 16 - fw : x + 120;
      box(fx0, y + 10, fw, 26, live ? mix(lilColour(ch), 0x14110c, .6f) : line);
      text(float(fx0 + 6), float(y + 13), float(fw - 8), fx, 20, live ? bright : dim);
    }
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
  // ================= PICKER: the folders (a group's, the groups as tabs), then a folder's samples
  if (e.page == Page::GranolaPicker) {
    box(24, 14, 156, 78, accent);
    centre(24, 22, 156, std::to_string(sel + 1), 48, ink);
    if (!g.problem.empty()) { text(220, 30, 780, g.problem, 44, 0xff7a4a); goto popups; }
    if (g.shelves.empty()) { drawGranolaMark(c, X(412), X(300), X(200), line); goto popups; }
    const int current = std::clamp(g.shelf, 0, int(g.shelves.size()) - 1);
    // A list of rows: seven at a time around the cursor, with a scroll bar when there are more.
    auto rowsOf = [&](int count, int cursor, auto &&draw) {
      const int rows = 7, first = std::clamp(cursor - rows / 2, 0, std::max(0, count - rows));
      for (int i = first; i < count && i < first + rows; ++i) {
        const int y = 112 + (i - first) * 92;
        const bool on = i == cursor;
        box(24, y, 976, 82, on ? 0x2a2214 : (i % 2 ? panel : 0x110f0b));
        if (on) frame(24, y, 976, 82, 5, accent);
        draw(i, y, on);
      }
      if (count > rows) { float h = 640.f * rows / float(count), at = 112 + 640.f * float(first) / float(count); box(1006, at, 10, h, line); }
    };
    if (g.pickFolder) {
      const auto groups = granolaShelfGroups(g.shelves);
      int gi = 0;while (gi + 1 < int(groups.size()) && groups[size_t(gi + 1)].second <= current) ++gi;
      // The groups as tabs (four at a time).
      const int firstTab = std::clamp(gi - 3, 0, std::max(0, int(groups.size()) - 4));
      for (int k = firstTab; k < int(groups.size()) && k < firstTab + 4; ++k) {
        const int x = 200 + (k - firstTab) * 202;const bool on = k == gi;
        box(x, 14, 192, 78, on ? 0x2a2214 : panel);
        if (on) frame(x, 14, 192, 78, 4, accent);
        centre(x, 26, 192, groups[size_t(k)].first, 36, on ? bright : dim);
      }
      // Its folders: the name, a folder's picture and how many samples it holds.
      const int first = groups[size_t(gi)].second, end = gi + 1 < int(groups.size()) ? groups[size_t(gi + 1)].second : int(g.shelves.size());
      rowsOf(end - first, current - first, [&](int i, int y, bool on) {
        const auto &shelf = g.shelves[size_t(first + i)];
        const uint32_t ink2 = on ? accent : 0x6a5f4a;
        box(48, y + 26, 22, 8, ink2);box(48, y + 32, 52, 34, ink2);   // a folder
        text(124, y + 14, 700, shelf.name, 44, on ? bright : dim);
        const std::string n = std::to_string(shelf.entries.size());
        text(990 - 24 * int(n.size()) - 12, y + 20, 24 * int(n.size()) + 8, n, 36, on ? bright : dim);
      });
      goto popups;
    }
    {
      // The folder: its name between the arrows to the folders before and after (LEFT / RIGHT).
      const auto &shelf = g.shelves[size_t(current)];
      box(200, 14, 800, 78, 0x2a2214);frame(200, 14, 800, 78, 4, accent);
      for (int r = 0; r < 30; ++r) { const float w = 1 + (r < 15 ? r : 30 - r) * 1.1f; box(232 - w, 38 + r, w, 1, dim); box(968, 38 + r, w, 1, dim); }
      centre(250, 20, 700, shelf.name, 44, bright);
      if (shelf.group != shelf.name) centre(250, 66, 700, shelf.group, 20, dim);
      if (shelf.entries.empty()) { drawGranolaMark(c, X(412), X(300), X(200), line); goto popups; }
      rowsOf(int(shelf.entries.size()), std::clamp(g.entry, 0, int(shelf.entries.size()) - 1), [&](int i, int y, bool on) {
        text(56, y + 14, 840, shelf.entries[size_t(i)].name, 44, on ? bright : dim);
        if (on && !g.auditionPath.empty()) {   // a sounding speaker: three bars
          float now = float(std::fmod(std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(), 10.0));
          for (int b = 0; b < 3; ++b) { float hgt = 18 + 22 * (.5f + .5f * std::sin(now * 9 + b * 1.7f)); box(920 + b * 22, y + 41 - hgt / 2, 14, hgt, accent); }
        }
      });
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
        text(36, y + 6, nameW - 24, granolaDestName(r, t.play()), 26, row ? accent : moving ? bright : dim);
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
      text(52, y + 22, 300, r == GsSample && t.lilliput ? "RECIPE" : r == GsSample && t.synth ? "SYNTH" : granolaSettingName(r), 40, on ? accent : filterOff ? line : dim);
      std::string value;
      switch (r) {
      case GsSource: value = t.lilliput ? "LILLIPUT" : t.synth ? "SYNTH" : "SAMPLE"; break;
      case GsMode: value = t.bouncing() ? "BALLSY" : t.mangling() ? "MANGLER" : "GRAINS"; break;
      case GsEngine: value = granolaSynthEngineName(t.syn.engine); break;
      case GsSample: value = t.lilliput ? t.name : t.synth ? granolaSynthRecipeName(t.syn) : t.name.empty() ? "EMPTY" : t.name; break;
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
    if (t.bouncing()) drawBallsy(c, g, sel, wx, wy, ww, wh);
    else if (t.lilliput) drawLilliput(c, g, sel, wx, wy, ww, wh);
    else if (t.peaks.empty()) {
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
    if (t.bouncing() && g.rendering && t.peaks.empty()) centre(wx + 400, wy + wh / 2 - 30, ww - 400, "RENDERING", 48, accent);
    // Playing: a triangle; stopped: a square (bottom-left of the waveform).
    if (t.playing) for (int r = 0; r < 36; ++r) box(wx + 18, wy + wh - 54 + r, 2 + (r < 18 ? r : 36 - r) * 1.3f, 1, accent);
    else box(wx + 18, wy + wh - 52, 30, 30, dim);
    if (!t.lilliput) {   // (LILLIPUT plays in no key)
      const std::string key = std::string(granolaRootName(g.root)) + " " + scaleName(g.scale);
      text(wx + ww - 16 - int(key.size()) * 28 * 24 / 32, wy + 10, 420, key, 28, g.keySet ? dim : line);
    }
    if (g.lifeblood) { box(wx + ww - 128, wy + wh - 50, 112, 36, 0x3fd9d0); centre(wx + ww - 128, wy + wh - 48, 112, "LB", 30, ink); }
    if (g.perf) {   // PERFORMANCE: beside LB (in its place without it), what changes now is undone by B held
      const int px = wx + ww - (g.lifeblood ? 128 + 136 : 144);
      box(px, wy + wh - 50, 128, 36, 0xf2785c); centre(px, wy + wh - 48, 128, "PERF", 30, ink);
    }
    if (g.loading && !t.peaks.empty()) centre(wx, wy + wh / 2 - 40, ww, "LOADING", 56, accent);

    // ---- LILLIPUT: the selected channel's ten cells, its colour along their tops; a bright tick where the sound has
    // the value now (its motion, the LFOs, the trim), a wave by the name where an LFO moves it
    if (!popup && t.lilliput) {
      const int ch = g.lilChannel[size_t(sel)];
      const auto &q = t.lil.ch[ch], &now = g.lil[size_t(sel)].now[size_t(ch)];
      for (int cell = 0; cell < GranolaLilCells; ++cell) {
        const int x = 24 + (cell % 5) * 198, y = 462 + (cell / 5) * 148, w = 188, h = 138;
        const bool here = g.lilCell == cell;
        box(x, y, w, h, here ? 0x2a2214 : panel);
        box(x, y, w, 6, lilColour(ch));
        if (here) { box(x, y + h - 5, w, 5, accent); box(x, y, 5, h, accent); box(x + w - 5, y, 5, h, accent); }
        text(x + 12, y + 12, w - 24, granolaLilCellName(cell), 28, here ? accent : dim);
        const std::string value = granolaLilCellValue(q, cell);
        if (cell == LcInput) { text(x + 12, y + 56, w - 24, value, 44, here ? bright : 0xc8b48a); continue; }
        const int bx = x + 12, by = y + 64, bw = w - 24, bh = 22;
        const float v = granolaLilCellBar(q, cell), vn = granolaLilCellBar(now, cell);
        const bool centred = granolaLilCellCentred(q, cell);
        box(bx, by, bw, bh, line);
        if (centred) { box(bx + bw / 2 + std::min(0.f, (v - .5f) * bw), by, std::max(4.f, std::fabs(v - .5f) * bw), bh, here ? accent : 0x9a8a6a); box(bx + bw / 2 - 1, by - 6, 3, bh + 12, dim); }
        else box(bx, by, std::max(4.f, v * bw), bh, here ? accent : 0x9a8a6a);
        if (std::fabs(vn - v) > .008f) box(bx + vn * bw - 3, by - 8, 6, bh + 16, bright);
        if (t.modulates(granolaLilDestOfCell(cell))) for (int i = 0; i < 28; ++i) box(x + w - 46 + i, y + 28 + 7 * std::sin(i * .45f), 2, 3, bright);
        text(x + 12, y + 96, w - 24, value, 28, here ? bright : dim);
      }
    }
    // ---- the parameters: two rows of five bars
    if (!popup && !t.lilliput)
      for (int cell = 0; cell < GranolaCells; ++cell) {
        const int own = granolaCellParam(cell, t.play());
        const int x = 24 + (cell % 5) * 198, y = 462 + (cell / 5) * 148, w = 188, h = 138;
        const bool on = granolaCellOf(g.param) == cell;
        // SHIFT on the selected cell shows (and edits) its second parameter: TONE, PAN.
        const int p = on ? granolaShifted(own, e.shift, t.play()) : own;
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
        if (p == ByBalls || p == ByWalls) {   // the balls themselves, the box's shape
          const uint32_t col = on ? accent : 0x9a8a6a;
          if (p == ByBalls) {
            const int count = granolaBallsyBalls(t.at(p));
            for (int k = 0; k < BallsyMaxBalls; ++k) disc(c, X(x + 24 + k * 20), X(y + 72), X(8), k < count ? col : line);
          } else {
            const int sides = granolaBallsySides(t.at(p));
            const float cx = float(x + w / 2), cy = float(y + 72), r = 26;
            if (sides > 8) ring(c, X(cx), X(cy), X(r), X(r - 5), col);
            else for (int k = 0; k < sides; ++k) {
              const float a0 = 1.5707963f + (k - .5f) * 6.2831853f / sides, a1 = a0 + 6.2831853f / sides;
              thick(c, X(cx + r * std::cos(a0)), X(cy + r * std::sin(a0)), X(cx + r * std::cos(a1)), X(cy + r * std::sin(a1)), X(4), col);
            }
          }
          text(x + 12, y + 96, w - 24, granolaParamValue(g, sel, p, t.at(p)), 28, on ? bright : dim);
          if (t.modulates(granolaDestOfParam(p))) for (int i = 0; i < 28; ++i) box(x + w - 46 + i, y + 26 + 7 * std::sin(i * .45f), 2, 3, bright);
          continue;
        }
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
        const bool centred = p == GTone || p == GScan || p == GPitch || p == MgTravel || p == BySpin;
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
    else if (bar && g.shown == GranolaLilShown && t.lilliput) {   // a LILLIPUT cell: its bar in the channel's colour
      const int ch = g.lilChannel[size_t(sel)];
      const auto &q = t.lil.ch[ch];
      const float v = granolaLilCellBar(q, g.lilCell);
      text(60, y + 24, 900, e.notice, 40, lilColour(ch));
      text(60, y + 74, 900, e.noticeDetail, 96, bright);
      const int bx = 60, by = y + 210, bw = 904, bh = 34;
      box(bx, by, bw, bh, line);
      if (granolaLilCellCentred(q, g.lilCell)) { box(bx + bw / 2 + std::min(0.f, (v - .5f) * bw), by, std::max(6.f, std::fabs(v - .5f) * bw), bh, accent); box(bx + bw / 2 - 2, by - 8, 4, bh + 16, dim); }
      else if (g.lilCell == LcInput) { for (int k = 0; k < LIL_SRC_N; ++k) box(bx + k * bw / LIL_SRC_N + 2, by, bw / LIL_SRC_N - 4, bh, k == q.src ? accent : k == LIL_SRC_CH1 + ch ? 0x14110c : line); }
      else box(bx, by, std::max(6.f, v * bw), bh, accent);
    }
    else if (bar && g.shown != GranolaLilShown) {
      const int p = g.shown;
      const float v = p == GranolaPanCell ? (t.pan + 1) / 2 : p == GranolaWidthCell ? t.width : t.at(p);
      const bool centred = p == GranolaPanCell || p == GTone || p == GScan || p == GPitch || p == MgTravel || p == BySpin;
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
