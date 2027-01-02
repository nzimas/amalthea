// GRANOLA's screens (docs/GRANOLA.md): the selected track's waveform is the picture, with its
// playhead and its grains; the ten parameters sit beneath it as bars. Big type, no instructions.
#include "core.hpp"
#include "granola.hpp"
#include "granola_dsp.hpp"
#include "granola_luna.hpp"
#include "thrifty_ui.hpp"
#include "granola_synth.h"
#include "outbox.hpp"
#include "parliament.hpp"
#include "ui.hpp"
#include <algorithm>
#include <cctype>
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
// A LOCK's padlock, w pixels wide and a little taller, on a dark edge so that it reads over anything.
constexpr uint32_t LockColour = 0x8fd0ff;
void padlock(Canvas &c, int x, int y, int w, uint32_t col = LockColour) {
  const int bar = std::max(2, w / 6), body = std::max(4, w * 13 / 20), neck = std::max(3, w / 2), in = w / 8, edge = std::max(1, w / 12);
  c.rect(x - edge, y - edge, w + 2 * edge, neck + body + 2 * edge, 0x0b1116);
  c.rect(x + in, y, w - 2 * in, bar, col);c.rect(x + in, y, bar, neck, col);c.rect(x + w - in - bar, y, bar, neck, col);
  c.rect(x, y + neck, w, body, col);
  c.rect(x + (w - bar) / 2, y + neck + body / 4, bar, std::max(2, body / 2), 0x0b1116);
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

// FUGITIVE: the subject as a row of notes (high notes high, the key's roots lighter), each lit in the colour of the
// head that plays it; the heads themselves, a line and a disc each, sliding from note to note as they walk.
void drawFugitive(Canvas &c, const GranolaState &g, int sel, int wx, int wy, int ww, int wh) {
  constexpr uint32_t bright = 0xf6f1e7, panel = 0x16130e, line = 0x2c271e;
  const float S = c.w / 1024.f;
  auto X = [&](float n) { return int(n * S); };
  auto box = [&](float x, float y, float w, float h, uint32_t col) { c.rect(X(x), X(y), std::max(1, X(w)), std::max(1, X(h)), col); };
  const auto &t = g.track[size_t(sel)];
  const auto &f = g.fugitive[size_t(sel)];
  c.textFit(X(wx + 16), X(wy + 10), X(560), t.name, X(28), 0x8c8577);
  const int count = std::clamp(f.count, 0, FugitiveSubjectMax);
  // (before the audio has reported: the subject as the controls ask for it)
  std::array<int8_t, FugitiveSubjectMax> deg = f.degree;int n = count;
  int scaleSize = 0;{ const uint16_t m = scaleMask(g.scale); for (int i = 0; i < 12; ++i) scaleSize += m >> i & 1; }
  scaleSize = std::max(1, scaleSize);
  if (n <= 0) {
    auto st = [&](int p) { return granolaFugitiveStep(t.at(p), granolaFugitiveSteps(p)); };
    n = granolaFugitiveSubject(st(FgChord), st(FgPattern), st(FgRoot), st(FgSpan) + 1, scaleSize, deg.data());
  }
  n = std::max(1, n);
  int lo = deg[0], hi = deg[0];
  for (int i = 0; i < n; ++i) { lo = std::min(lo, int(deg[size_t(i)])); hi = std::max(hi, int(deg[size_t(i)])); }
  const float rx0 = float(wx + 84), rx1 = float(wx + ww - 28), top = float(wy + 100), bottom = float(wy + wh - 58);
  const float colW = (rx1 - rx0) / float(n), rows = float(hi - lo + 1);
  const float bh = std::clamp((bottom - top) / rows - 3, 8.f, 30.f);
  auto yOf = [&](int d) { return bottom - (float(d - lo) + .5f) / rows * (bottom - top); };
  auto xOf = [&](float k) { return rx0 + (k + .5f) * colW; };
  // Each note's light: the head that struck it last, fading.
  std::array<float, FugitiveSubjectMax> glow{};std::array<uint32_t, FugitiveSubjectMax> glowCol{};
  for (const auto &nt : f.notes) {
    const float age = f.now - nt.at;
    if (nt.at < -50 || age < 0 || age > nt.length + .5f || nt.k < 0 || nt.k >= n) continue;
    const float v = (.4f + .6f * nt.velocity / 127.f) * (age < nt.length ? 1.f - .3f * age / std::max(.01f, nt.length) : .7f * std::exp(-(age - nt.length) * 7));
    if (v > glow[size_t(nt.k)]) { glow[size_t(nt.k)] = v; glowCol[size_t(nt.k)] = granolaFugitiveColour(nt.head); }
  }
  // The subject's line: the notes joined in playing order, then the notes.
  for (int i = 0; i + 1 < n; ++i) thick(c, xOf(float(i)) * S, yOf(deg[size_t(i)]) * S, xOf(float(i + 1)) * S, yOf(deg[size_t(i + 1)]) * S, 3 * S, line);
  for (int i = 0; i < n; ++i) {
    const int d = deg[size_t(i)];
    const bool root = ((d % scaleSize) + scaleSize) % scaleSize == 0;
    const uint32_t rest = root ? 0x9a8a6a : 0x5a5244;
    const float lit = glow[size_t(i)];
    const uint32_t col = lit > 0 ? mix(rest, glowCol[size_t(i)], std::min(1.f, lit * 1.5f)) : rest;
    const float w = std::max(6.f, colW - std::min(10.f, colW * .25f)), grow = lit > 0 ? 6 * lit : 0;
    box(xOf(float(i)) - w / 2, yOf(d) - bh / 2 - grow / 2, w, bh + grow, col);
  }
  // The heads: each slides to its note (a quick glide), a line through the subject and a disc on the note.
  const int heads = std::clamp(t.fugitive ? granolaFugitiveStep(t.at(FgHeads), FugitiveHeads) + 1 : f.heads, 1, FugitiveHeads);
  const int chosen = t.fugSelected();
  for (int pass = 0; pass < 2; ++pass)
    for (int h = 0; h < heads; ++h) {
      const auto &hd = f.head[size_t(h)];
      const int at = hd.at >= 0 && hd.at < n ? hd.at : 0, from = hd.from >= 0 && hd.from < n ? hd.from : at;
      const float q = std::clamp((f.now - hd.moved) / .07f, 0.f, 1.f);
      const float k = float(from) + (float(at) - float(from)) * (q * q * (3 - 2 * q));
      const float spread = std::min(14.f, colW / 4), x = xOf(k) + (float(h) - float(heads - 1) / 2) * spread;
      const float y = yOf(deg[size_t(from)]) + (yOf(deg[size_t(at)]) - yOf(deg[size_t(from)])) * (q * q * (3 - 2 * q));
      const uint32_t col = granolaFugitiveColour(h), quiet = mix(col, panel, f.running ? .6f : .78f);
      if (pass == 0) { box(x - 2, top - 34, 4, bottom - top + 46, quiet); continue; }   // the lines under every disc
      const bool picked = h == chosen;
      disc(c, X(x), X(y), X(picked ? 22 : 16), panel);   // (a rim: the disc stands out from a note lit in its own colour)
      if (picked) disc(c, X(x), X(y), X(19), bright);
      disc(c, X(x), X(y), X(picked ? 15 : 12), f.running ? col : mix(col, panel, .35f));
      box(x - 11, top - 48, 22, 16, col);   // its tab above the subject
    }
}

// BRICKLAYER: the steps (sixteen a row), a note's filled and named, an empty one an outline, the one playing white, and
// CLEAR at the end of them while the hand is there; beneath, two octaves of the key, its notes only: sharps short, roots
// light and numbered, a mark on each key laid, each lit while it sounds.
void drawBricks(Canvas &c, const GranolaState &g, int sel, int wx, int wy, int ww, int wh) {
  constexpr uint32_t bright = 0xf6f1e7, dim = 0x8c8577, line = 0x3a3428, ink = 0x14100a, accent = GranolaAccent, blue = 0x10283a;
  const float S = c.w / 1024.f;
  auto X = [&](float n) { return int(n * S); };
  auto box = [&](float x, float y, float w, float h, uint32_t col) { c.rect(X(x), X(y), std::max(1, X(w)), std::max(1, X(h)), col); };
  auto frame = [&](float x, float y, float w, float h, float t, uint32_t col) { box(x, y, w, t, col); box(x, y + h - t, w, t, col); box(x, y, t, h, col); box(x + w - t, y, t, h, col); };
  auto centre = [&](float x, float y, float w, const std::string &s, float size, uint32_t col) {   // (fitted: never wider than its key)
    const float fit = std::min(size, (w - 2) * 32 / (24 * float(std::max<size_t>(1, s.size()))));
    c.text(X(x + (w - float(s.size()) * fit * 24 / 32) / 2), X(y + (size - fit) / 2), s, std::max(1, X(fit)), col);
  };
  const auto &t = g.track[size_t(sel)];
  const auto &b = g.bricks[size_t(sel)];
  const int size = granolaScaleSize(g.scale), area = granolaBrickArea(g, sel), chosen = std::min<int>(g.brickAt[size_t(sel)], t.brickCount);
  const bool locked = t.locked(granolaLockOfNotes());
  auto nameOf = [&](int degree) { return std::string(granolaRootName(g.root + granolaBrickSemitones(degree, g.scale))); };
  if (locked) box(float(wx), float(wy), float(ww), float(wh), blue);
  c.textFit(X(wx + 16), X(wy + 10), X(420), t.name, X(28), dim);
  if (locked) padlock(c, X(wx + 450), X(wy + 8), X(26));
  // ---- the steps
  const int length = granolaBrickLength(t), rows = length > 16 ? 2 : 1;
  const bool clear = area == BaNotes;
  const float x0 = float(wx + 16), full = float(ww - 32), room = clear ? full - 124 : full, cw = room / 16, top = float(wy + 48), rh = rows > 1 ? 41.f : 84.f;
  for (int i = 0; i < length; ++i) {
    const float x = x0 + float(i % 16) * cw, y = top + float(i / 16) * (rh + 2), w = cw - 5, h = rh - 4;
    const int k = granolaBrickAt(t.brickCount, length, i);
    const bool playing = t.playing && b.running && b.step == i && t.brickCount;
    const bool here = clear && k >= 0 && k == chosen;
    if (k < 0) frame(x, y, w, h, playing ? 5.f : 2.f, playing ? bright : line);
    else {
      box(x, y, w, h, playing ? bright : here ? accent : mix(accent, ink, .35f));
      centre(x, y + (h - 24) / 2, w, nameOf(granolaBrickDegree(t.brickNote[size_t(k)], size)), 24, ink);
    }
    if (here) frame(x - 3, y - 3, w + 6, h + 6, 4, bright);
  }
  if (clear) {
    const bool on = chosen == t.brickCount;const float x = x0 + full - 112, h = 80;
    box(x, top, 112, h, on ? accent : line);centre(x, top + h / 2 - 14, 112, "CLEAR", 28, on ? ink : dim);
    if (on) frame(x - 3, top - 3, 118, h + 6, 4, bright);
  }
  // ---- the keyboard
  const int low = granolaBrickLow(g, sel) * size, keys = BricksKeyOctaves * size + 1, at = granolaBrickKey(g, sel);
  const float kw = full / float(keys), ky = float(wy + 142), kh = 138;
  const int lowest = 48 + g.root + 12 * granolaSynthOctave(t.syn) + 12 * t.octave;
  for (int i = 0; i < keys; ++i) {
    const int degree = low + i, semis = granolaBrickSemitones(degree, g.scale), pc = ((g.root + semis) % 12 + 12) % 12;
    const bool sharp = pc == 1 || pc == 3 || pc == 6 || pc == 8 || pc == 10, root = degree % size == 0;
    const float x = x0 + float(i) * kw, w = kw - std::min(5.f, kw * .12f), h = sharp ? kh * .72f : kh;
    float lit = 0;
    for (const auto &n : b.notes) {
      const float age = b.now - n.at;
      if (n.degree == degree && n.at > -50 && age >= 0 && age < n.length + .3f) lit = std::max(lit, age < n.length ? 1.f : 1 - (age - n.length) / .3f);
    }
    const bool here = area == BaKeys && degree == at;
    const uint32_t rest = here ? accent : root ? 0x6e6249 : sharp ? 0x2a261e : 0x463f32, col = mix(rest, bright, lit);
    const uint32_t lettering = here || lit > .5f ? ink : bright;
    box(x, ky, w, h, col);
    centre(x, ky + h - 38, w, root ? nameOf(degree) + std::to_string((lowest + semis) / 12 - 1) : nameOf(degree), 28, lettering);
    bool laid = false;for (int k = 0; k < t.brickCount; ++k) laid |= granolaBrickDegree(t.brickNote[size_t(k)], size) == degree;
    if (laid) box(x + w / 2 - 7, ky + 12, 14, 14, here || lit > .5f ? ink : accent);
    if (here) frame(x - 2, ky - 3, w + 4, h + 6, 4, bright);
    else if (degree == at) frame(x, ky, w, h, 2, dim);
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
// WEASEL: its eight modules as tiles, four across and two down, each a picture of what it does now, framed in its
// colour (brighter as it works). A module's inputs are jacks on its top edge (lit in the colour of what is patched in),
// its outputs on its bottom edge; the leads are drawn for the chosen module only (in the PATCH, the chosen source's).
void drawWeasel(Canvas &c, const GranolaState &g, int sel, int wx, int wy, int ww, int wh) {
  (void)wh;
  const float S = c.w / 1024.f;
  auto X = [&](float n) { return int(n * S); };
  auto box = [&](float x, float y, float w, float h, uint32_t col) { c.rect(X(x), X(y), std::max(1, X(w)), std::max(1, X(h)), col); };
  auto frame = [&](float x, float y, float w, float h, float t, uint32_t col) { box(x, y, w, t, col); box(x, y + h - t, w, t, col); box(x, y, t, h, col); box(x + w - t, y, t, h, col); };
  auto text = [&](float x, float y, float w, const std::string &t, int size, uint32_t col) { c.textFit(X(x), X(y), X(w), t, X(float(size)), col); };
  constexpr uint32_t bright = 0xf6f1e7, dim = 0x8c8577, line = 0x2c271e, strip = 0x1f1b14, off = 0x4a4438, ground = 0x14110c;
  const auto &t = g.track[size_t(sel)];
  const auto &p = t.wsl;
  const auto &v = g.wsl[size_t(sel)];
  const int chosen = std::clamp(int(g.wslModule[size_t(sel)]), 0, WSL_MODULES - 1);
  constexpr int tw = 232, th = 132, gap = 10, top = 10;
  auto tileX = [&](int m) { return wx + 10 + (m % 4) * (tw + (ww - 20 - 4 * tw) / 3); };
  auto tileY = [&](int m) { return wy + top + (m / 4) * (th + gap); };
  // the jacks: a module's destinations along its top edge, its sources along its bottom edge (the right part of each)
  auto jackOf = [&](int m, int i, int n) { return float(tileX(m) + tw - 22 - (n - 1 - i) * 30); };
  auto dstJack = [&](int d, float &x, float &y) {
    const int m = wsl_dst_module(d);int i = 0, n = 0;
    for (int k = 0; k < WSL_NDST; ++k) if (wsl_dst_module(k) == m) { if (k == d) i = n; ++n; }
    x = jackOf(m, i, n); y = float(tileY(m));
  };
  auto srcJack = [&](int s, float &x, float &y) {
    const int m = wsl_src_module(s);int i = 0, n = 0;
    for (int k = 0; k < WSL_NSRC; ++k) if (wsl_src_module(k) == m) { if (k == s) i = n; ++n; }
    x = jackOf(m, i, n); y = float(tileY(m) + th);
  };
  auto cable = [&](float x0, float y0, float x1, float y1, float w, uint32_t col) {
    // out of a bottom edge downwards, into a top edge from above: a lead hanging between them
    const float drop = 46 + std::abs(x1 - x0) * .08f;
    const float c0x = x0, c0y = y0 + drop, c1x = x1, c1y = y1 - std::min(drop, 28.f);   // (never above the panel)
    for (int pass = 0; pass < 2; ++pass) {
      float px = x0, py = y0;
      for (int i = 1; i <= 40; ++i) {
        const float q = i / 40.f, r = 1 - q;
        const float x = r * r * r * x0 + 3 * r * r * q * c0x + 3 * r * q * q * c1x + q * q * q * x1;
        const float y = r * r * r * y0 + 3 * r * r * q * c0y + 3 * r * q * q * c1y + q * q * q * y1;
        thick(c, px * S, py * S, x * S, y * S, pass ? w : w + 4 * S, pass ? col : ground);   // (a dark edge: it reads over the pictures)
        px = x; py = y;
      }
    }
  };
  // ---- the tiles
  for (int m = 0; m < WSL_MODULES; ++m) {
    const int x = tileX(m), y = tileY(m);
    const bool here = m == chosen && !g.wslPatch;
    const float act = std::clamp(v.module[m], 0.f, 1.f);
    const uint32_t col = granolaWslColour(m), lit = mix(mix(col, ground, .55f), col, .3f + .7f * act);
    box(x, y, tw, th, here ? 0x2a2214 : strip);
    frame(x, y, tw, th, here ? 6 : 3, here ? GranolaAccent : lit);
    text(x + 12, y + 10, tw - 24, wsl_module_name(m), 24, here ? bright : col);
    const float px = x + 14, py = y + 42, pw = tw - 28, ph = th - 54, mid = py + ph / 2;
    switch (m) {
    case WSL_PRINCIPAL:   // its wave, folded as the patch has it, two cycles
      box(px, mid, pw, 1, line);
      for (int i = 0; i < int(pw); i += 2) {
        const float y0 = wsl_principal_shape(&p, i / pw * 2.f - float(int(i / pw * 2.f)));
        box(px + i, mid - y0 * ph * .45f - 2, 3, 4, lit);
      }
      break;
    case WSL_MODULATOR: {   // its wave, and where it is now
      box(px, mid, pw, 1, line);
      const int wave = std::clamp(int(p.v[WP_MWAVE]), 0, WW_N - 1);
      for (int i = 0; i < int(pw - 20); i += 2) {
        const float q = i / (pw - 20) * 2.f, f = q - std::floor(q);
        const float y0 = wave == WW_SINE ? std::sin(f * 6.2831853f) : wave == WW_TRI ? 1 - 4 * std::fabs(f - .5f) : wave == WW_SAW ? 2 * f - 1 : (f < .5f ? 1.f : -1.f);
        box(px + i, mid - y0 * ph * .42f - 2, 3, 4, lit);
      }
      disc(c, X(px + pw - 8), X(mid - std::clamp(v.src[WS_MOD], -1.f, 1.f) * ph * .42f), X(7), bright);
      break;
    }
    case WSL_GATES:   // the two vactrols, lit as they open; BALANCE between them
      for (int k = 0; k < 2; ++k) {
        const int cx = X(px + pw * (k ? .78f : .22f)), cy = X(mid - 6);
        ring(c, cx, cy, X(28), X(22), off);
        disc(c, cx, cy, X(21), mix(ground, col, std::clamp(v.gate[k], 0.f, 1.f)));
      }
      box(px + pw * .4f, mid - 8, pw * .2f, 6, line);
      box(px + pw * .4f + pw * .2f * p.v[WP_BALANCE] / 1000.f - 3, mid - 16, 6, 22, dim);
      break;
    case WSL_REELS: {   // two reels, the tape between, the heads on it (each a splice long)
      ring(c, X(px + 16), X(mid), X(16), X(6), lit);
      ring(c, X(px + pw - 16), X(mid), X(16), X(6), lit);
      const float bx = px + 38, bw = pw - 76;
      box(bx, mid - 6, bw, 12, line);
      for (int h = 0; h < WSL_HEADS; ++h) {
        if (v.head[h] < 0) continue;
        const float hx = bx + std::clamp(v.head[h], 0.f, 1.f) * bw;
        box(hx, mid - 6, std::max(3.f, v.splice * bw), 12, mix(col, ground, .3f));
        box(hx - 2, mid - 18, 4, 36, bright);
      }
      break;
    }
    case WSL_ENVELOPES:   // the two shapes (attack, decay), each filled to where it is now
      for (int k = 0; k < 2; ++k) {
        const int b = k ? WP_E2ATT : WP_E1ATT;
        const float a = .08f + .92f * p.v[b] / 1000.f, dcy = .08f + .92f * p.v[b + 1] / 1000.f, ex = px + k * (pw / 2 + 6), ew = pw / 2 - 6;
        const float ax = ew * a / (a + dcy), level = std::clamp(v.env[k], 0.f, 1.f);
        box(ex, py + ph - 2, ew, 2, line);
        for (int i = 0; i < int(ew); i += 2) {
          const float e = i < ax ? i / ax : 1 - (i - ax) / (ew - ax);
          const float hgt = e * (ph - 4);
          box(ex + i, py + ph - 2 - hgt, 2, std::max(1.f, std::min(hgt, level * (ph - 4))), mix(col, ground, .1f));
          box(ex + i, py + ph - 3 - hgt, 2, 3, lit);
        }
      }
      break;
    case WSL_RANDOM: {   // its memory: a bar a value, where it is now bright
      const int n = std::clamp(v.mem_len, 1, 16);
      const float bw = pw / n;
      box(px, mid, pw, 1, line);
      for (int i = 0; i < n; ++i) {
        const float q = std::clamp(v.memory[i], -1.f, 1.f) * ph * .45f;
        box(px + i * bw + 1, q > 0 ? mid - q : mid, std::max(2.f, bw - 3), std::max(2.f, std::fabs(q)), i == (v.mem_at + n - 1) % n ? bright : lit);
      }
      break;
    }
    case WSL_SEQUENCER: {   // the five steps (those beyond STEPS dark), the one playing bright
      const int len = std::clamp(int(p.v[WP_SLENGTH]) + 1, 1, WSL_STEPS);
      const float bw = pw / WSL_STEPS;
      for (int i = 0; i < WSL_STEPS; ++i) {
        const float q = (.12f + .88f * p.v[WP_S1 + i] / 1000.f) * (ph - 4);
        box(px + i * bw + 3, py + ph - q, bw - 8, q, i >= len ? line : i == v.step ? bright : lit);
      }
      break;
    }
    default: {   // SPACE: the orbit (its depth the ellipse's width), the sound on it, the output's level
      const float dep = p.v[WP_DEPTH] / 1000.f, rx = 18 + (pw / 2 - 30) * dep, ry = ph * .36f;
      for (int i = 0; i < 48; ++i) { const float a = i / 48.f * 6.2831853f; box(px + pw / 2 + std::cos(a) * rx - 1, mid + std::sin(a) * ry - 1, 3, 3, lit); }
      const float a = v.orbit * 6.2831853f;
      disc(c, X(px + pw / 2 + std::sin(a) * rx), X(mid + std::cos(a) * ry * .6f), X(8), bright);
      box(px, py + ph - 4, std::max(3.f, std::min(1.f, v.out) * pw), 4, col);
      break;
    }
    }
  }
  // ---- the jacks: lit where patched (an input in the colour of the strongest source; an output in its own)
  for (int d = 0; d < WSL_NDST; ++d) {
    float x, y;dstJack(d, x, y);
    int best = -1, amt = 0;
    for (int s = 0; s < WSL_NSRC; ++s) if (std::abs(int(p.pin[s][d])) > amt) { amt = std::abs(int(p.pin[s][d])); best = s; }
    ring(c, X(x), X(y), X(9), X(4), best < 0 ? off : granolaWslColour(wsl_src_module(best)));
    disc(c, X(x), X(y), X(4), best < 0 ? ground : granolaWslColour(wsl_src_module(best)));
  }
  for (int s = 0; s < WSL_NSRC; ++s) {
    float x, y;srcJack(s, x, y);
    bool used = false;for (int d = 0; d < WSL_NDST; ++d) used |= p.pin[s][d] != 0;
    ring(c, X(x), X(y), X(9), X(4), used ? granolaWslColour(wsl_src_module(s)) : off);
    disc(c, X(x), X(y), X(4), used ? bright : ground);
  }
  // ---- the leads: the chosen module's (in and out), or in the PATCH the chosen source's (the chosen pin thicker)
  for (int s = 0; s < WSL_NSRC; ++s)
    for (int d = 0; d < WSL_NDST; ++d) {
      if (!p.pin[s][d]) continue;
      if (g.wslPatch ? s != g.wslSrc : wsl_src_module(s) != chosen && wsl_dst_module(d) != chosen) continue;
      float x0, y0, x1, y1;srcJack(s, x0, y0);dstJack(d, x1, y1);
      const bool main = g.wslPatch && d == g.wslDst;
      const uint32_t col = mix(mix(granolaWslColour(wsl_src_module(s)), ground, .3f), granolaWslColour(wsl_src_module(s)), std::abs(int(p.pin[s][d])) / 100.f);
      cable(x0, y0, x1, y1, (main ? 8.f : 5.f) * S, col);
      disc(c, X(x0), X(y0), X(7), col);
      disc(c, X(x1), X(y1), X(7), col);
    }
}
// HOLOS: the rack, one row of it at a time (SHIFT + UP / DOWN the other), as a Eurorack case: two rails with their
// screw holes, the modules screwed across them at their widths, each faceplate its knobs (turning as the sound moves
// them), its jacks and a lamp; the patch leads between the jacks in the layout's wiring, and the modulators' leads to
// the knobs they move (a lead to the other row leaves at the edge). The chosen module is framed, its chosen knob ringed.
namespace {
uint32_t holLead(int i) { static const uint32_t c[] = {0xe2463b, 0xf2c14e, 0x3b8ee2, 0x5ac25a, 0xf28a3b, 0xb36ae2, 0xe6e6e6, 0x3fd9d0}; return c[(i % 8 + 8) % 8]; }
bool holLight(uint32_t col) { return ((col >> 16 & 255) * 3 + (col >> 8 & 255) * 5 + (col & 255) * 2) / 10 > 120; }
}
// A HOLOS rack (GRANOLA's HOLOS track, a DRUMATIC row): one of its two rows, the chosen panel framed in `accent`, the
// chosen knob of each unit (`cells`) ringed.
void drawHolosRack(Canvas &c, const HolosPatch &h, const HolosView &v, int row, int chosen, const std::array<uint8_t, HolosUnits> &cells, uint32_t accent,
                   int wx, int wy, int ww, int wh) {
  const float S = c.w / 1024.f;
  auto X = [&](float n) { return int(n * S); };
  auto box = [&](float x, float y, float w, float h, uint32_t col) { c.rect(X(x), X(y), std::max(1, X(w)), std::max(1, X(h)), col); };
  auto frame = [&](float x, float y, float w, float h, float t, uint32_t col) { box(x, y, w, t, col); box(x, y + h - t, w, t, col); box(x, y, t, h, col); box(x + w - t, y, t, h, col); };
  auto text = [&](float x, float y, float w, const std::string &t, int size, uint32_t col) { c.textFit(X(x), X(y), X(w), t, X(float(size)), col); };
  auto centre = [&](float x, float y, float w, const std::string &s, int size, uint32_t col) {
    size = std::min(size, int((w - 6) * 32 / (24 * std::max<size_t>(1, s.size()))));
    text(x + (w - float(s.size()) * size * 24 / 32) / 2, y, w, s, size, col);
  };
  const bool live = v.serial != 0;
  row &= 1;
  int list[16];const int count = granolaHolosRowUnits(h, row, list);
  if (std::find(list, list + count, chosen) == list + count) chosen = list[0];
  // ---- the case: dark, two rails with a hole every 5 HP
  constexpr float Hp = 12.6f;
  const float top = float(wy), bottom = float(wy + wh), railH = 20;
  box(wx, top, ww, wh, 0x0b0b0d);
  for (int r = 0; r < 2; ++r) {
    const float ry = r ? bottom - railH : top;
    box(wx, ry, ww, railH, 0x8e9196); box(wx, ry, ww, 2, 0xc9ccd0); box(wx, ry + railH - 3, ww, 3, 0x4d5054);
    for (float x = wx + 6; x < wx + ww - 10; x += Hp * 5) box(x, ry + 7, 8, 6, 0x2a2c30);
  }
  // ---- where each panel sits; scrolled so the chosen one is in view
  float px[16], pw[16], total = 0;
  for (int i = 0; i < count; ++i) {
    const int u = list[i];
    const int hp = u == HolosPanelMacros ? 22 : u == HolosPanelScope ? 16 : holosModuleHp(h.unit[size_t(u)]);
    px[i] = total; pw[i] = hp * Hp; total += pw[i] + 2;
  }
  float scroll = 0;
  for (int i = 0; i < count; ++i) if (list[i] == chosen) scroll = std::clamp(px[i] + pw[i] / 2 - ww / 2.f, 0.f, std::max(0.f, total - ww + 8));
  for (int i = 0; i < count; ++i) px[i] = wx + 4 + px[i] - scroll;
  auto panelOf = [&](int u) { for (int i = 0; i < count; ++i) if (list[i] == u) return i; return -1; };
  // the knobs' places on a panel: two columns on a wide one, one on a narrow one
  struct Knob { float x, y, r;int param; };
  auto knobsOf = [&](int i, Knob *out) {
    const int u = list[i];
    if (u >= HolosUnits) return 0;
    int shown[16];const int n = holosShown(h.unit[size_t(u)], shown);
    const int cols = pw[i] >= 8 * Hp - 1 ? 2 : 1, rows = (n + cols - 1) / cols;
    const float y0 = top + 64, y1 = bottom - 70, cw = pw[i] / cols, rh = rows ? (y1 - y0) / rows : 0;
    const float r = std::min(std::min(cw * .34f, rh * .40f), 24.f);
    for (int k = 0; k < n; ++k) out[k] = {px[i] + cw * (k % cols + .5f), y0 + rh * (k / cols + .5f), r, shown[k]};
    return n;
  };
  auto jackX = [&](int i, int k, int n) { return px[i] + pw[i] * (k + .5f) / n; };
  const float jackY = bottom - 38;
  // a lead: a sagging curve, a dark edge so it reads over the panels, a plug at each end
  auto lead = [&](float x0, float y0, float x1, float y1, uint32_t col, float sag) {
    const float drop = std::min(sag * .6f + std::abs(x1 - x0) * .06f, (bottom + 2 - std::max(y0, y1)) / .75f);   // (kept above the strip beneath)
    for (int pass = 0; pass < 2; ++pass) {
      float lx = x0, ly = y0;
      for (int k = 1; k <= 36; ++k) {
        const float q = k / 36.f, r = 1 - q;
        const float x = r * r * r * x0 + 3 * r * r * q * x0 + 3 * r * q * q * x1 + q * q * q * x1;
        const float y = r * r * r * y0 + 3 * r * r * q * (y0 + drop) + 3 * r * q * q * (y1 + drop) + q * q * q * y1;
        thick(c, lx * S, ly * S, x * S, y * S, pass ? 5 * S : 9 * S, pass ? col : 0x050505);
        lx = x; ly = y;
      }
    }
    disc(c, X(x0), X(y0), X(7), col); disc(c, X(x0), X(y0), X(3), 0x101010);
    disc(c, X(x1), X(y1), X(7), col); disc(c, X(x1), X(y1), X(3), 0x101010);
  };
  auto jack = [&](float x, float y, bool lit) {
    ring(c, X(x), X(y), X(10), X(7), 0xb8bbc0);
    disc(c, X(x), X(y), X(7), 0x1a1a1a);
    disc(c, X(x), X(y), X(3), lit ? 0x4a4a4a : 0x000000);
  };
  // ---- the panels
  Knob knobs[16][16];int nk[16]{};
  for (int i = 0; i < count; ++i) {
    const int u = list[i];
    if (px[i] + pw[i] < wx || px[i] > wx + ww) continue;
    const bool here = u == chosen;
    const HolosModule *m = u < HolosUnits ? &h.unit[size_t(u)] : nullptr;
    const uint32_t plate = m ? holosColour(m->kind) : u == HolosPanelScope ? 0x1c1f22 : 0xa9adb2;
    const bool light = holLight(plate);
    const uint32_t ink = light ? 0x17181a : 0xe9e6df, faint = light ? 0x5a5c60 : 0x7a7870;
    const float x = px[i], w = pw[i];
    box(x, top + 1, w, wh - 2, plate);
    box(x, top + 1, 2, wh - 2, light ? 0xffffff : mix(plate, 0xffffff, .12f)); box(x + w - 2, top + 1, 2, wh - 2, mix(plate, 0x000000, .45f));
    // the screws on the rails
    for (int s = 0; s < 2; ++s) { const float sx = s ? x + w - 13 : x + 13, sy = s ? bottom - 10 : top + 10; disc(c, X(sx), X(sy), X(5), 0xbfc2c6); box(sx - 4, sy - 1, 8, 2, 0x55585c); }
    // the name, and a lamp that lights as the module works
    const std::string name = m ? (m->kind == HkEngine ? std::string(granolaSynthEngineName(m->sub)) : std::string(holosKindName(m->kind, m->sub))) : holosUnitName(u);
    centre(x + 4, top + 22, w - 8, name, 22, ink);
    const float act = u < HolosUnits && live ? std::clamp(v.act[size_t(u)], 0.f, 1.f) : 0.f;
    disc(c, X(x + w - 12), X(top + 54), X(5), mix(0x3a0f0f, u >= HuMod1 && u < HolosUnits ? holLead(u - HuMod1 + 1) : 0xff4a3a, act));
    if (m && m->kind == HkEngine) {   // the engine's recipe, small, under its name
      GranolaSynth s;s.engine = m->sub; s.recipe = m->sub2;
      centre(x + 4, top + 46, w - 22, granolaSynthRecipeName(s), 16, faint);
    }
    if (u == HuSeq && v.drumLength > 0) {   // a drum SEQ: its steps, accents taller, the one playing bright
      const int n = std::min(v.drumLength, 32);
      const float sw = std::min(10.f, (w - 16) / n);
      for (int k = 0; k < n; ++k) {
        const int s = v.drum[size_t(k)];
        const float hh = s == 2 ? 12.f : 7.f;
        box(x + 8 + k * sw, top + 58 - hh, std::max(1.f, sw - 2), hh, k == v.drumStep ? accent : s ? 0x9a9690 : 0x2a2826);
      }
    } else if (u == HuSeq && v.patternLength > 0) {   // the steps: a lamp each, the one playing bright
      const int n = std::min(v.patternLength, 16);
      const float sw = std::min(10.f, (w - 16) / n);
      for (int k = 0; k < n; ++k) box(x + 8 + k * sw, top + 50, sw - 2, 6, k == v.step ? 0xff5040 : v.pattern[size_t(k)] < 0 ? 0x2a1210 : 0x7a2a20);
    }
    // ---- the picture panels: MACROS (nine faders, their caps where the LFOs push them), SCOPE (the output)
    if (u == HolosPanelMacros) {
      const float fw = (w - 16) / HolosMacros;
      for (int k = 0; k < HolosMacros; ++k) {
        const bool used = h.macro[size_t(k)].unit >= 0;
        const float fx = x + 8 + k * fw + fw / 2, fy0 = top + 70, fy1 = bottom - 76;
        box(fx - 2, fy0, 4, fy1 - fy0, used ? 0x2a2c30 : 0x6a6d72);
        const float at = std::clamp(.5f - (live ? v.macro[size_t(k)] : 0.f) * .5f, 0.f, 1.f);
        box(fx - fw * .38f, fy0 + at * (fy1 - fy0) - 7, fw * .76f, 14, used ? (std::fabs(v.macro[size_t(k)]) > .01f ? accent : 0x26282c) : 0x8a8d92);
        centre(fx - fw / 2, bottom - 64, fw, std::to_string(k + 1), 18, used ? 0x17181a : 0x6a6d72);
      }
    } else if (u == HolosPanelScope) {
      const float sx = x + 10, sy = top + 68, sw = w - 20, sh = wh - 150;
      box(sx, sy, sw, sh, 0x0c2a1c); frame(sx, sy, sw, sh, 2, 0x050505);
      box(sx + 4, sy + sh / 2, sw - 8, 1, 0x1c4a32);
      float lx = sx + 4, ly = sy + sh / 2;
      for (int k = 0; k < HolosScope; ++k) {
        const float xx = sx + 4 + (sw - 8) * k / float(HolosScope - 1), yy = sy + sh / 2 - (live ? v.scope[size_t(k)] : 0.f) * sh * .45f;
        thick(c, lx * S, ly * S, xx * S, yy * S, 3 * S, 0x6af0a8);
        lx = xx; ly = yy;
      }
    }
    // ---- the knobs: a ring of travel, the cap, the pointer where the sound has it now (a tick where it is set)
    nk[i] = knobsOf(i, knobs[i]);
    for (int k = 0; k < nk[i]; ++k) {
      const auto &kb = knobs[i][k];
      const int p = kb.param;
      const float set = holosBar(*m, p), now = live && u < HolosUnits && p < HolosValues && !(holosIsMod(m->kind) && p == HolosTargetParam) ? std::clamp(v.knob[size_t(u)][size_t(p)], 0.f, 1.f) : set;
      const bool on = here && cells[size_t(u)] == k;
      const float r = kb.r;
      const int steps = holosParamSteps(*m, p);
      for (int d = 0; d <= 20; ++d) {   // the scale around it
        const float a = (-135.f + 270.f * d / 20.f) * 3.14159265f / 180.f;
        if (steps && steps <= 10 && d % std::max(1, 20 / std::max(1, steps - 1)) != 0) continue;
        box(kb.x + std::sin(a) * (r + 5) - 1, kb.y - std::cos(a) * (r + 5) - 1, 2, 2, faint);
      }
      if (on) ring(c, X(kb.x), X(kb.y), X(r + 9), X(r + 5), accent);
      disc(c, X(kb.x), X(kb.y), X(r), 0x101012);
      disc(c, X(kb.x), X(kb.y), X(r * .82f), steps ? 0x3a3c40 : (light ? 0x2a2b2e : 0xd8d6d0));
      const float a = (-135.f + 270.f * now) * 3.14159265f / 180.f, a0 = (-135.f + 270.f * set) * 3.14159265f / 180.f;
      const uint32_t pointer = steps ? 0xf6f1e7 : (light ? 0xf6f1e7 : 0x101012);
      thick(c, kb.x * S, kb.y * S, (kb.x + std::sin(a) * r * .8f) * S, (kb.y - std::cos(a) * r * .8f) * S, 3 * S, pointer);
      if (std::fabs(now - set) > .02f) box(kb.x + std::sin(a0) * (r + 5) - 2, kb.y - std::cos(a0) * (r + 5) - 2, 4, 4, accent);
      if (granolaHolosDestOfParam(h, u, p) >= 0) disc(c, X(kb.x + r * .9f), X(kb.y - r * .9f), X(3), accent);   // a macro reaches it
    }
    // ---- the jacks: what each module takes in and gives out
    int jn = 2;
    if (u == HuSeq) jn = 2; else if (u == HuVca) jn = 3; else if (u >= HuMod1 && u < HolosUnits) jn = 1; else if (u >= HolosUnits) jn = 0;
    for (int k = 0; k < jn; ++k) jack(jackX(i, k, jn), jackY, act > .05f);
    if (here) frame(x - 1, top, w + 2, wh, 5, accent);
  }
  // ---- the leads of the sound's row: the layout's wiring
  if (row == 0) {
    auto j = [&](int u, int k, int n, float &xo) { const int i = panelOf(u); if (i < 0) return false; xo = jackX(i, k, n); return true; };
    float a, b;
    int col = 0;
    auto patch = [&](int u0, int k0, int n0, int u1, int k1, int n1, float sag) { if (j(u0, k0, n0, a) && j(u1, k1, n1, b)) lead(a, jackY, b, jackY, holLead(col), sag); ++col; };
    patch(HuSeq, 0, 2, HuVoice, 0, 2, 34);   // pitch
    patch(HuSeq, 1, 2, HuVca, 0, 3, 52);     // gate
    if (h.unit[HuPartner].kind != HkNone) patch(HuPartner, 1, 2, HuVoice, 0, 2, 24); else ++col;
    patch(HuVoice, 1, 2, HuVca, 1, 3, 40);
    int stages[3], ns = 0;for (int s = HuStageA; s <= HuStageC; ++s) if (h.unit[size_t(s)].kind != HkNone) stages[ns++] = s;
    const int last = ns ? stages[ns - 1] : HuVca;
    if (h.layout == HlSplit && ns >= 2) {
      patch(HuVca, 2, 3, stages[0], 0, 2, 30); patch(HuVca, 2, 3, stages[1], 0, 2, 60);
      if (ns == 3) { patch(stages[0], 1, 2, stages[2], 0, 2, 44); patch(stages[1], 1, 2, stages[2], 0, 2, 24); patch(stages[2], 1, 2, HuOut, 0, 2, 30); }
      else { patch(stages[0], 1, 2, HuOut, 0, 2, 64); patch(stages[1], 1, 2, HuOut, 1, 2, 30); }
    } else {
      int from = HuVca, fk = 2, fn = 3;
      for (int s = 0; s < ns; ++s) { patch(from, fk, fn, stages[s], 0, 2, 26 + 8 * s); from = stages[s]; fk = 1; fn = 2; }
      patch(last, last == HuVca ? 2 : 1, last == HuVca ? 3 : 2, HuOut, 0, 2, 30);
      if (h.layout == HlFeedback && ns >= 2 && j(stages[1], 1, 2, a) && j(stages[0], 0, 2, b)) lead(a, jackY, b, jackY - 2, 0xe2463b, 96);   // round the loop, a long red lead
    }
  }
  // ---- the modulators' leads: to the knob they move (ringed in the lead's colour); to the other row, off the edge
  for (int mi = 0; mi < HolosMods; ++mi) {
    const int mu = HuMod1 + mi;
    const auto &m = h.unit[size_t(mu)];
    if (m.kind == HkNone) continue;
    const int target = m.v[HolosTargetParam], tu = target / 16, tp = target % 16;
    if (tu < 0 || tu >= HolosUnits) continue;
    const uint32_t col = holLead(mi + 1);
    const int si = panelOf(mu), ti = panelOf(tu);
    float kx = 0, ky = 0;bool knob = false;
    if (ti >= 0) for (int k = 0; k < nk[ti]; ++k) if (knobs[ti][k].param == tp) { kx = knobs[ti][k].x; ky = knobs[ti][k].y; knob = true; ring(c, X(kx), X(ky), X(knobs[ti][k].r + 4), X(knobs[ti][k].r + 1), col); }
    if (si >= 0 && knob) lead(jackX(si, 0, 1), jackY, kx, ky + 14, col, 30);
    else if (si >= 0) {   // to the other row: a short lead to the rail, an arrow up
      const float x0 = jackX(si, 0, 1), x1 = x0 + 26;
      lead(x0, jackY, x1, bottom - 10, col, 4);
      for (int k = 0; k < 7; ++k) box(x1 - 1 - k, bottom - 52 + k * 2, 2 + 2 * k, 2, col);
      box(x1 - 2, bottom - 38, 4, 12, col);
    }
    else if (knob) lead(kx - 40 + mi * 26, bottom - 4, kx, ky + 14, col, 18);
  }
  // the two rows, as two lamps on the top rail's right end
  for (int r = 0; r < 2; ++r) box(wx + ww - 58 + r * 26, top + 5, 18, 10, r == row ? accent : 0x3a3c40);
}
// ATOMSMASH's colours: its panels, and its five envelopes (GATE, PITCH, GLITCH, COMB, FILTER).
uint32_t atomPanelColour(int panel) { static const uint32_t c[GranolaAtomPanels] = {0x7fb0e0, 0xf2b25c, 0xe0784c, 0xb48cf0}; return c[std::clamp(panel, 0, GranolaAtomPanels - 1)]; }
uint32_t atomEnvColour(int e) { static const uint32_t c[AtomEnvelopes] = {0xf2b25c, 0x8fc9a8, 0xe0784c, 0xd9a0c8, 0x7fb0e0}; return c[std::clamp(e, 0, AtomEnvelopes - 1)]; }
// ATOMSMASH's top: the sequence as two rings (the first layer's steps outside, the second layer's within, the pulses
// lit, the step playing bright; the TEMPO at the centre), and the five envelopes as their shapes, each lit as it moves.
void drawAtom(Canvas &c, const GranolaState &g, int sel, int wx, int wy, int ww, int wh) {
  const float S = c.w / 1024.f;
  auto X = [&](float n) { return int(n * S); };
  auto box = [&](float x, float y, float w, float h, uint32_t col) { c.rect(X(x), X(y), std::max(1, X(w)), std::max(1, X(h)), col); };
  auto text = [&](float x, float y, float w, const std::string &t, int size, uint32_t col) { c.textFit(X(x), X(y), X(w), t, X(float(size)), col); };
  constexpr uint32_t bright = 0xf6f1e7, dim = 0x8c8577, line = 0x2c271e;
  const auto &t = g.track[size_t(sel)];
  const auto &v = g.atom[size_t(sel)];
  const AtomView pat = atomPattern(t.atm);
  const bool live = t.playing && v.serial;
  // ---- the rings
  const float cx = float(wx + 178), cy = float(wy + 158);
  auto ring = [&](float radius, int count, uint64_t pulses, int now, uint32_t col) {
    const float r = std::clamp(300.f / float(std::max(1, count)), 5.f, 15.f);
    for (int k = 0; k < count; ++k) {
      const float a = -1.5707963f + 6.2831853f * float(k) / float(count);
      const bool on = pulses >> k & 1, here = live && k == now;
      disc(c, X(cx + radius * std::cos(a)), X(cy + radius * std::sin(a)), X(here ? r + 4 : on ? r : r * .45f), here ? bright : on ? col : line);
    }
  };
  ring(136, pat.steps, live ? v.pulses : pat.pulses, v.step, 0x7fb0e0);
  ring(88, pat.over, live ? v.overPulses : pat.overPulses, v.overStep, atomEnvColour(0));
  const std::string bpm = std::to_string(granolaAtomTempo(g));
  text(cx - float(bpm.size()) * 15, cy - 34, 120, bpm, 40, bright);
  text(cx - 27, cy + 12, 80, "BPM", 22, dim);
  // ---- the five envelopes
  const int ex = wx + 360, ew = ww - 360 - 60, rows = AtomEnvelopes, rh = (wh - 76) / rows;
  for (int e = 0; e < rows; ++e) {
    const int y0 = wy + 12 + e * rh, h = rh - 12;
    const int shape = t.atm.v[size_t(AvGateShape + 2 * e)];
    const float at = t.atm.v[size_t(AvGateAt + 2 * e)] / 127.f, level = live ? v.env[size_t(e)] : 0.f;
    const uint32_t col = atomEnvColour(e);
    const bool used = e == 0 || (e == 1 && t.atm.v[AvFreqMod]) || (e == 2 && t.atm.v[AvGlitch]) || (e == 3 && t.atm.v[AvComb]) || (e == 4 && t.atm.v[AvFilter]);
    box(ex, y0 + h, ew, 2, line);
    float px = 0, py = 0;
    for (int i = 0; i <= 96; ++i) {
      const float x = float(i) / 96, yv = atomShape(shape, at, std::min(x, .999f));
      const float sx = float(ex) + x * float(ew), sy = float(y0 + h) - yv * float(h - 4);
      if (i) thick(c, px * S, py * S, sx * S, sy * S, 3 * S, used ? col : 0x4a4438);
      px = sx; py = sy;
    }
    box(ex + ew + 16, y0 + h - level * h, 26, std::max(2.f, level * h), used ? col : 0x4a4438);
    box(ex + ew + 16, y0, 26, 2, line);
  }
  (void)text;
}
// TESTY's colours: its panels (the ARGUMENT's amber, the GENERATOR's blue, the FILTER's green).
uint32_t testyPanelColour(int panel) { static const uint32_t c[GranolaTestyPanels] = {0xf2b25c, 0x7fb0e0, 0x8fc9a8}; return c[std::clamp(panel, 0, GranolaTestyPanels - 1)]; }
// TESTY's top: A and B as they come in, the ARGUMENT that joins them written under both, and what comes out with the
// FUNCTION that bent it. Each on its own scope; an input that is off is a flat line.
void drawTesty(Canvas &c, const Editor &e, const GranolaState &g, int sel, int wx, int wy, int ww) {
  const float S = c.w / 1024.f;
  auto X = [&](float n) { return int(n * S); };
  auto box = [&](float x, float y, float w, float h, uint32_t col) { c.rect(X(x), X(y), std::max(1, X(w)), std::max(1, X(h)), col); };
  auto text = [&](float x, float y, float w, const std::string &t, int size, uint32_t col) { c.textFit(X(x), X(y), X(w), t, X(float(size)), col); };
  constexpr uint32_t bright = 0xf6f1e7, dim = 0x8c8577, line = 0x2c271e, ground = 0x0d0b08;
  const auto &t = g.track[size_t(sel)];
  const auto &v = g.tst[size_t(sel)];
  const bool live = v.serial != 0;
  const float gap = 34, w = (float(ww) - 24 - 2 * gap) / 3, h = 150, y = float(wy) + 52;
  const uint32_t col[3] = {testyPanelColour(TpnArgument), testyPanelColour(TpnGenerator), testyPanelColour(TpnFilter)};
  const std::string name[3] = {"A  " + granolaTestyInputName(e, t.tstA, false), "B  " + granolaTestyInputName(e, t.tstB, true), "OUT"};
  for (int k = 0; k < 3; ++k) {
    const float x = float(wx) + 12 + float(k) * (w + gap);
    const bool off = k == 0 && t.tstA == TinOff;
    text(x, float(wy) + 12, w, name[k], 30, off ? dim : col[k]);
    box(x, y, w, h, ground);
    box(x, y + h / 2, w, 1, line);
    const auto &d = k == 0 ? v.a : k == 1 ? v.b : v.out;
    float before = y + h / 2;
    const float scale = k == 2 ? 2.f : 1.f;
    for (int i = 0; i < TestyScope; ++i) {
      const float s = live ? std::clamp(d[size_t(i)] * scale, -1.f, 1.f) : 0.f, at = y + h / 2 - s * (h / 2 - 6);
      const float lo = std::min(at, before), hi = std::max(at, before);
      box(x + float(i) * w / TestyScope, lo - 2, w / TestyScope + 1, hi - lo + 4, off ? line : col[k]);
      before = at;
    }
    if (k == 2 && t.tst.choice(TvFilterOn)) box(x + std::clamp(live ? v.cutoff : t.tst.v[TvCutoff], 0.f, 1.f) * (w - 6), y + h - 10, 6, 10, bright);   // the filter, where it is now
  }
  // the argument under A and B, the function under what comes out
  auto word = [&](float x, float width, const std::string &s, uint32_t colour) { c.textFit(X(x) + std::max(0, (X(width) - int(s.size()) * X(27.f)) / 2), X(y + h + 18), X(width), s, X(46.f), colour); };
  const bool roulette = t.tst.choice(TvRoulette);
  word(float(wx) + 12, 2 * w + gap, roulette ? "ROULETTE" : testyArgumentName(t.tst.choice(TvArgument)), bright);
  word(float(wx) + 12 + 2 * (w + gap), w, roulette ? "" : testyFunctionName(t.tst.choice(TvFunction)), bright);
}
// CIRCUITS's colours: the left hand's fingers and the right's; the HANDS and CIRCUIT panels' own.
uint32_t circuitsHandColour(int finger) { return finger < CircuitsFingers / 2 ? 0xff8f5a : 0x5fc8e8; }
uint32_t circuitsPanelColour(int panel) { static const uint32_t c[GranolaCircuitsPanels] = {0xff8f5a, 0x5fc8e8, 0xd8a6e0, 0x9fd06c}; return c[std::clamp(panel, 0, GranolaCircuitsPanels - 1)]; }
// CIRCUITS's top: the two circuits as two fans of plates, each half a channel: the bright plates at the bottom, the deep
// ones at the top. The fingers on them, as wide as they press now, are joined by the skin: each hand's to its palm, the
// palms to each other. A channel's plates glow with what it puts out; the GROUND is the bar between the fans. Beside
// them what goes in.
void drawCircuits(Canvas &c, const Editor &e, const GranolaState &g, int sel, int wx, int wy, int ww, int wh) {
  const float S = c.w / 1024.f;
  auto X = [&](float n) { return int(n * S); };
  auto box = [&](float x, float y, float w, float h, uint32_t col) { c.rect(X(x), X(y), std::max(1, X(w)), std::max(1, X(h)), col); };
  auto text = [&](float x, float y, float w, const std::string &t, int size, uint32_t col) { c.textFit(X(x), X(y), X(w), t, X(float(size)), col); };
  auto stroke = [&](float x0, float y0, float x1, float y1, float t, uint32_t col) { thick(c, x0 * S, y0 * S, x1 * S, y1 * S, std::max(1.f, t * S), col); };
  constexpr uint32_t bright = 0xf6f1e7, dim = 0x8c8577, line = 0x2c271e, ink = 0x0a0a0b;
  const auto &t = g.track[size_t(sel)];
  const auto &v = g.crc[size_t(sel)];
  const bool live = t.playing && v.serial;
  const float base = float(wy + wh) - 58, middle = float(wx) + float(ww) / 2, apart = 236;
  static const float radius[3] = {78, 152, 226}, angle[3] = {.20f, .72f, 1.26f};
  static const uint8_t ring[CircuitsPerChannel] = {0, 2, 2, 2, 0, 1, 1, 1, 0}, turn[CircuitsPerChannel] = {0, 0, 1, 2, 1, 1, 0, 2, 2};   // by plate: how far out, how high up
  auto place = [&](int plate, float &x, float &y) {
    if (plate >= CircuitsGround) { x = middle;y = base - 10;return; }
    const int channel = plate / CircuitsPerChannel, k = plate % CircuitsPerChannel;
    const bool right = channel == 1 || channel == 2;   // (its half of the fan)
    const float r = radius[ring[k]], a = angle[turn[k]];
    x = middle + (channel < 2 ? -apart : apart) + (right ? 1.f : -1.f) * r * std::cos(a);y = base - r * std::sin(a);
  };
  // the fans: each channel's arcs, then its plates
  for (int ch = 0; ch < CircuitsChannels; ++ch) {
    const bool right = ch == 1 || ch == 2;
    const float cx = middle + (ch < 2 ? -apart : apart), lit = live ? std::sqrt(v.level[size_t(ch)]) : 0.f;
    for (float r : radius) {
      float px = 0, py = 0;
      for (int i = 0; i <= 14; ++i) {
        const float a = .04f + 1.47f * float(i) / 14, x = cx + (right ? 1.f : -1.f) * r * std::cos(a), y = base - r * std::sin(a);
        if (i) stroke(px, py, x, y, 3, mix(line, dim, lit));
        px = x;py = y;
      }
    }
    for (int k = 0; k < CircuitsPerChannel; ++k) { float x, y;place(ch * CircuitsPerChannel + k, x, y);disc(c, X(x), X(y), X(11), mix(0x4a4234, 0xd8b878, lit)); }
  }
  box(middle - 5, base - 34, 10, 40, 0x4a4234);   // the GROUND
  // the hands: from each finger to its palm, from palm to palm
  float fx[CircuitsFingers]{}, fy[CircuitsFingers]{}, press[CircuitsFingers]{}, palmX[2]{}, palmY[2]{};int on[2]{};
  for (int i = 0; i < CircuitsFingers; ++i) {
    const int plate = t.crc.plate(i);
    if (plate < 0) continue;
    place(plate, fx[i], fy[i]);press[i] = live ? v.press[size_t(i)] : t.crc.v[size_t(CiPress + i)];
    const int hand = i / (CircuitsFingers / 2);palmX[hand] += fx[i];palmY[hand] += fy[i];++on[hand];
  }
  for (int hand = 0; hand < 2; ++hand) if (on[hand]) { palmX[hand] /= float(on[hand]);palmY[hand] /= float(on[hand]); }
  if (on[0] && on[1]) stroke(palmX[0], palmY[0], palmX[1], palmY[1], 2 + 6 * (1 - t.crc.v[CiApart]), 0x6a5a4c);
  for (int i = 0; i < CircuitsFingers; ++i) if (t.crc.plate(i) >= 0) stroke(fx[i], fy[i], palmX[i / 3], palmY[i / 3], 1 + 9 * press[i], mix(0x3a3428, circuitsHandColour(i), .25f + .5f * press[i]));
  const int pn = std::clamp(int(g.crcPanel[size_t(sel)]), 0, GranolaCircuitsPanels - 1);
  const int chosen = pn <= CrnPressure ? int(g.crcCell[size_t(sel)][size_t(pn)]) : -1;
  for (int i = 0; i < CircuitsFingers; ++i) {
    if (t.crc.plate(i) < 0) continue;
    const float r = 13 + 15 * press[i];
    if (i == chosen) disc(c, X(fx[i]), X(fy[i]), X(r + 6), bright);
    disc(c, X(fx[i]), X(fy[i]), X(r), circuitsHandColour(i));
    c.text(X(fx[i] - 7), X(fy[i] - 10), std::to_string(i + 1), X(20.f), ink);
  }
  // what goes in
  text(float(wx) + 12, float(wy) + 10, 300, "A  " + granolaCircuitsInputName(e, t.crcA, false), 26, t.crcA == TinOff ? dim : bright);
  text(float(wx + ww) - 212, float(wy) + 10, 200, "B  " + granolaCircuitsInputName(e, t.crcB, true), 26, t.crcB == TinOff ? dim : bright);
}
// GARDEN's colours: the hands' (the first warm, the second cold, the stick's white); the panels'.
uint32_t gardenHandColour(int hand) { return hand == 0 ? 0xff8f5a : hand == 1 ? 0x5fc8e8 : 0xf6f1e7; }
uint32_t gardenPanelColour(int panel) { static const uint32_t c[GardenPanels] = {0xff8f5a, 0x5fc8e8, 0xd8b878, 0x9fd06c, 0xd8a6e0, 0x9fd06c, 0x8fb0ff}; return c[std::clamp(panel, 0, GardenPanels - 1)]; }
// GARDEN's top: the four sprouts, five strings each rising from one root, glowing as they move; the hands as discs on
// the strings they play, as wide as they press. Beside them the three processors as flowers of seven petals, the program
// chosen lit, glowing with what each puts out; a line from one to the next where the sound goes on.
void drawGarden(Canvas &c, const Editor &e, const GranolaState &g, int sel, int wx, int wy, int ww, int wh) {
  const float S = c.w / 1024.f;
  auto X = [&](float n) { return int(n * S); };
  auto text = [&](float x, float y, float w, const std::string &t, int size, uint32_t col) { c.textFit(X(x), X(y), X(w), t, X(float(size)), col); };
  auto stroke = [&](float x0, float y0, float x1, float y1, float t, uint32_t col) { thick(c, x0 * S, y0 * S, x1 * S, y1 * S, std::max(1.f, t * S), col); };
  constexpr uint32_t bright = 0xf6f1e7, dim = 0x8c8577, line = 0x2c271e, ink = 0x0a0a0b, accent = GranolaAccent;
  const auto &t = g.track[size_t(sel)];
  const auto &v = g.gdn[size_t(sel)];
  const bool live = v.serial != 0;
  // the processors' column sits against the right edge, as wide as its longest name (the font: about .73 of its size a
  // letter); the sprouts take the rest
  float names = 0;
  for (int f = 0; f < GardenEffects; ++f) names = std::max(names, float(std::string(gardenProgramName(f, t.gdn.program(f))).size()) * .73f * 27);
  const float fx = std::clamp(float(wx + ww) - 14 - names - 44, float(wx) + 600, float(wx + ww) - 150);
  // the sprouts
  const float sw = (fx - 52 - float(wx) - 20) / GardenSprouts, base = float(wy + wh) - 76, top = float(wy) + 34;
  auto tip = [&](int string, float &x, float &y, float along) {   // a point along a string, 0 (its root) .. 1 (its tip)
    const int sp = string / GardenStringsPer, k = string % GardenStringsPer;
    const float rx = float(wx) + 20 + sw * (float(sp) + .5f), tx = rx + (float(k) - 2) * 26 * sw / 150, ty = top + std::abs(float(k) - 2) * 18;
    x = rx + (tx - rx) * along;y = base + (ty - base) * along;
  };
  for (int i = 0; i < GardenStrings; ++i) {
    const float lit = live ? v.string[size_t(i)] : 0.f;
    float x0, y0, x1, y1;tip(i, x0, y0, 0);tip(i, x1, y1, 1);
    stroke(x0, y0, x1, y1, 3 + 4 * lit, mix(0x5a4a34, 0xffe2a8, lit));
    disc(c, X(x1), X(y1), X(6 + 5 * lit), mix(0x6a5a40, 0xffe2a8, lit));
  }
  for (int sp = 0; sp < GardenSprouts; ++sp) {   // the roots, glowing with the microphones
    float x, y;tip(sp * GardenStringsPer + 2, x, y, 0);
    disc(c, X(x), X(y + 8), X(14), mix(0x3a3428, 0xd8b878, live ? v.mic[size_t(sp)] : 0.f));
  }
  // the hands
  const int pn = std::clamp(int(g.gdnPanel[size_t(sel)]), 0, GardenPanels - 1);
  for (int h = 0; h <= GardenHands; ++h) {
    int at = live ? int(v.at[size_t(h)]) : -1;
    if (!live && h < GardenHands && t.gdn.sprout(h) >= 0) at = t.gdn.sprout(h) * GardenStringsPer + 2;
    if (at < 0 || at >= GardenStrings) continue;
    const float place = h < GardenHands ? t.gdn.v[size_t(gardenHand(h, GhPlace))] : .5f;
    float x, y;tip(at, x, y, .2f + .7f * place);
    const float r = 13 + 15 * (live ? std::min(1.f, v.hand[size_t(h)]) : .3f);
    if (h == pn) disc(c, X(x), X(y), X(r + 6), bright);
    disc(c, X(x), X(y), X(r), gardenHandColour(h));
    if (h < GardenHands) c.text(X(x - 7), X(y - 10), std::to_string(h + 1), X(20.f), ink);
  }
  // the processors
  const float fy0 = float(wy) + 58, gap = 104;
  const int route = t.gdn.choice(GvRoute);
  const bool on[2] = {route == GrSeries || route == GrTwoOne, route == GrSeries || route == GrOneTwo};   // L into M, M into R
  for (int e2 = 0; e2 < 2; ++e2) if (on[e2]) stroke(fx, fy0 + gap * float(e2) + 34, fx, fy0 + gap * float(e2 + 1) - 34, 6, 0x6a5a4c);
  for (int f = 0; f < GardenEffects; ++f) {
    const float cy = fy0 + gap * float(f), lit = live ? std::sqrt(v.effect[size_t(f)]) : 0.f;
    const int chosen = t.gdn.program(f);
    for (int k = 0; k < GardenPrograms; ++k) {   // the petals: the first in the middle, six around it
      const float a = float(k - 1) * 1.0471976f, px = k ? fx + 23 * std::cos(a) : fx, py = k ? cy + 23 * std::sin(a) : cy;
      const bool here = k == chosen;
      disc(c, X(px), X(py), X(here ? 13 : 10), here ? mix(0x8a6a2a, accent, .4f + .6f * lit) : mix(line, 0x5a5040, .5f + .5f * lit));
    }
    if (live && v.clip[size_t(f)] > .5f) disc(c, X(fx + 36), X(cy - 26), X(6), 0xff4a3a);   // (the peak light)
    const bool shown = pn == GpLeft + f;
    text(fx + 44, cy - 30, float(wx + ww) - 14 - fx - 44, gardenEffectName(f), 20, shown ? gardenPanelColour(GpLeft + f) : dim);
    text(fx + 44, cy - 6, float(wx + ww) - 14 - fx - 44, gardenProgramName(f, chosen), 27, shown ? bright : 0xc8b48a);
  }
  // what goes in
  if (t.gdnIn != TinOff) text(float(wx) + 12, float(wy) + 6, 300, "IN  " + granolaTestyInputName(e, t.gdnIn, false), 22, bright);
}
float verbLit(const GranolaTrackState &t, const AudreyView &v, bool live) { return live ? std::clamp(v.knob[AvDryWet] * (.4f + v.loop), 0.f, 1.f) : t.aud.v[AvDryWet] * .5f; }
// AUDREY's colours: the panels' (LOOP the panel's own white, REVERB cold, DELAY violet, OUT green).
uint32_t audreyPanelColour(int panel) { static const uint32_t c[AudreyPanels] = {0xe8e2d4, 0x8fb0ff, 0xd8a6e0, 0x9fd06c}; return c[std::clamp(panel, 0, AudreyPanels - 1)]; }
int audreyPanelOf(int value) {
  for (int p = 0; p < AudreyPanels; ++p) { int list[8];const int n = audreyPanelCells(p, list);for (int i = 0; i < n; ++i) if (list[i] == value) return p; }
  return 0;
}
// AUDREY's page: the instrument's face as its maker drew it, black between two wooden cheeks, as tall as the screen leaves
// it. FEEDBACK the big knob in its spiral, FREQUENCY below it with its key, the loop's LOWPASS, BODY and HIGHPASS along the
// bottom, the reverb's DRY/WET and DECAY above BODY, the delay's REPEATS, MIX and TIME at the right with the !! switch,
// VOLUME at the top right by the jacks, how loud what is fed comes in around the lower one. White knobs turning as the patch
// (and its macros and the sticks) turn them, each with its sweep around it; the spiral lit by the loop, TIME's arcs by the
// echoes, VOLUME's by what comes out. The section shown in its colour, the control chosen ringed; a white ring is the right
// stick's, a dot where a knob is set while something moves it.
void drawAudrey(Canvas &c, const Editor &e, const GranolaState &g, int sel, int wx, int wy, int ww, int wh) {
  const float S = c.w / 1024.f;
  auto X = [&](float n) { return int(n * S); };
  auto box = [&](float x, float y, float w, float h, uint32_t col) { c.rect(X(x), X(y), std::max(1, X(w)), std::max(1, X(h)), col); };
  auto text = [&](float x, float y, float w, const std::string &t, int size, uint32_t col) { c.textFit(X(x), X(y), X(w), t, X(float(size)), col); };
  auto label = [&](float cx, float y, const std::string &t, int size, uint32_t col) { const float w = float(int(t.size()) * (size * 24 / 32));text(cx - w / 2, y, w + 4, t, size, col); };
  auto stroke = [&](float x0, float y0, float x1, float y1, float t, uint32_t col) { thick(c, x0 * S, y0 * S, x1 * S, y1 * S, std::max(1.f, t * S), col); };
  constexpr uint32_t face = 0x0c0c0d, white = 0xf0ede6, art = 0x8a867e, dark = 0x2a2724, bright = 0xf6f1e7, dim = 0x8c8577, accent = GranolaAccent;
  const auto &t = g.track[size_t(sel)];
  const auto &v = g.audView[size_t(sel)];
  const bool live = v.serial != 0;
  // the face and its cheeks
  box(float(wx), float(wy), float(ww), float(wh), face);
  for (int side = 0; side < 2; ++side) {
    const float x = side ? float(wx + ww) - 14 : float(wx);
    box(x, float(wy), 14, float(wh), 0x7a4e26);box(x + (side ? 2 : 9), float(wy), 3, float(wh), 0x9a6a3a);
  }
  // the panel's drawing: across, in its own pixels (1200 wide); down, its rows (222 the lowest), the recipe's name beneath
  constexpr float V = 2.05f, R = 1.55f;
  const float sx = (float(ww) - 28) / 1200;
  auto px = [&](float x) { return float(wx) + 14 + x * sx; };
  auto py = [&](float y) { return float(wy) + y * V; };
  auto arc = [&](float cx, float cy, float r, float a0, float a1, float w, uint32_t col) {   // angles in radians, 0 up, clockwise
    const int n = std::max(3, int(std::fabs(a1 - a0) * r / 7));
    float x0 = cx + r * std::sin(a0), y0 = cy - r * std::cos(a0);
    for (int i = 1; i <= n; ++i) {
      const float a = a0 + (a1 - a0) * float(i) / float(n), x1 = cx + r * std::sin(a), y1 = cy - r * std::cos(a);
      stroke(x0, y0, x1, y1, w, col);x0 = x1;y0 = y1;
    }
  };
  const float loop = live ? std::sqrt(v.loop) : 0.f, echo = live ? std::sqrt(v.echo) : 0.f, out = live ? std::sqrt(v.out) : 0.f;
  struct Knob { int value;float x, y, r; };
  static const Knob knobs[] = {{AvFeedback, 272, 122, 31}, {AvFrequency, 137, 222, 28}, {AvLowpass, 420, 178, 17}, {AvBody, 565, 222, 30},
    {AvHighpass, 706, 178, 17}, {AvDryWet, 563, 44, 19}, {AvDecay, 566, 134, 17}, {AvRepeats, 850, 178, 17}, {AvMix, 990, 134, 17},
    {AvTime, 990, 222, 30}, {AvVolume, 996, 44, 17}};
  // the spiral around FEEDBACK, lit by the loop
  for (int k = 0; k < 13; ++k) {
    const float r = 54 + 4.6f * float(k), w = k % 3 == 0 ? 2.f : 1.f;
    arc(px(272) + .9f * float(k % 4), py(122) - .7f * float(k % 3), r, 0, 6.2832f, w, mix(0x4a4740, white, (.25f + .75f * loop) * (1 - float(k) / 20)));
  }
  // BODY's arcs below it, TIME's at its lower right, VOLUME's quarter at its upper right
  for (int k = 0; k < 4; ++k) arc(px(565), py(222), 62 + 9 * float(k), 1.9f, 4.4f, 1, mix(0x3a3732, art, .4f + .6f * loop));
  for (int k = 0; k < 5; ++k) arc(px(990), py(222), 62 + 7 * float(k), 1.3f + .12f * float(k), 3.0f, 1, mix(0x3a3732, white, .3f + .7f * echo));
  for (int k = 0; k < 5; ++k) arc(px(996), py(44), 38 + 5 * float(k), 0, 1.5708f, 1, mix(0x3a3732, white, .3f + .7f * out));
  // the panel's lines: from BODY back round to FREQUENCY (the loop closing), the reverb's ladder and triangle, the delay's path
  stroke(px(470), py(262), px(300), py(262), 1, art);stroke(px(300), py(262), px(290), py(208), 1, art);
  for (int k = 0; k < 7; ++k) stroke(px(470 + 5 * float(k)), py(40 + 4 * float(k)), px(470 + 5 * float(k)), py(190), 1, 0x5a5650);
  for (int k = 0; k < 5; ++k) { const float y = 88 + 4 * float(k), hw = 8 + 6 * float(k); stroke(px(565) - hw, py(y), px(565) + hw, py(y), 1, mix(art, white, verbLit(t, v, live))); }
  stroke(px(850), py(214), px(850), py(248), 1, art);stroke(px(850), py(248), px(905), py(248), 1, art);
  stroke(px(880), py(160), px(950), py(140), 1, art);
  // the knobs
  const int pn = std::clamp(int(g.audPanel[size_t(sel)]), 0, AudreyPanels - 1);
  int list[8];const int count = audreyPanelCells(pn, list);
  const int at = list[std::clamp(int(g.audCell[size_t(sel)][size_t(pn)]), 0, count - 1)];
  struct Held { float x, y; };std::vector<Held> held;   // the padlocks, drawn over everything
  auto lockAt = [&](int value, float x, float y) { if (t.locked(granolaLockOfCell(PlayAudrey, value))) held.push_back({x, y}); };
  auto sweep = [&](int value, float cx, float cy, float r) {   // how far it is turned, around it, and what moves it
    const float val = live ? v.knob[size_t(value)] : t.aud.v[size_t(value)], set = t.aud.v[size_t(value)];
    const bool here = value == at;const uint32_t lit = audreyPanelOf(value) == pn ? audreyPanelColour(pn) : 0x6a665e;
    arc(cx, cy, r + 9, -2.356f, 2.356f, 3, 0x34312c);
    if (val > .005f) arc(cx, cy, r + 9, -2.356f, -2.356f + 4.712f * val, 5, here ? accent : lit);
    const int d = granolaAudreyDestOfValue(value);const bool stick = d >= 0 && granolaStickMoves(t, d);
    if (stick) ring(c, X(cx), X(cy), X(r + 5), X(r + 3), 0xe8e8e8);
    if (live && d >= 0 && (stick || t.modulates(d)) && std::fabs(val - set) > .015f) { const float a = -2.356f + 4.712f * set;disc(c, X(cx + (r + 9) * std::sin(a)), X(cy - (r + 9) * std::cos(a)), X(6), bright); }
    if (here) ring(c, X(cx), X(cy), X(r + 21), X(r + 15), accent);
    lockAt(value, cx + r * .75f + 6, cy + r * .5f);
    return val;
  };
  for (const auto &k : knobs) {
    const float cx = px(k.x), cy = py(k.y), r = k.r * R;
    const bool mine = audreyPanelOf(k.value) == pn, here = k.value == at;
    const float a = -2.356f + 4.712f * sweep(k.value, cx, cy, r);
    disc(c, X(cx), X(cy + 4), X(r), 0x000000);   // (its shadow)
    disc(c, X(cx), X(cy), X(r), white);
    stroke(cx + r * .3f * std::sin(a), cy - r * .3f * std::cos(a), cx + r * .92f * std::sin(a), cy - r * .92f * std::cos(a), std::max(4.f, r * .14f), dark);
    if (k.value == AvFeedback) continue;   // (the panel leaves the big knob unnamed)
    std::string name = audreyValueName(k.value);for (auto &ch : name) ch = char(std::tolower((unsigned char)ch));
    label(cx, cy + r + 14, name, 21, here ? accent : mine ? bright : dim);
  }
  // the jacks: the output, and the input the stereo mod adds (lit when fed), its level around it
  for (int j = 0; j < 2; ++j) {
    const float cx = px(1112), cy = py(j ? 82.f : 30.f);
    const bool on = j == 0 ? out > .02f : t.audIn != TinOff;
    if (j) { sweep(AvInput, cx, cy, 22);label(cx, cy + 46, "in", 21, at == AvInput ? accent : pn == ApOut ? bright : dim); }
    ring(c, X(cx), X(cy), X(21), X(16), mix(0x4a4740, white, on ? .9f : .3f));
    ring(c, X(cx), X(cy), X(14), X(10), 0x5a5650);disc(c, X(cx), X(cy), X(6), 0x050505);
  }
  // FREQUENCY's ends; above it, whether it keeps GRANOLA's key
  text(px(137) - 70, py(222) + 24, 16, "0", 20, dim);text(px(137) + 54, py(222) + 24, 34, "8K", 20, dim);
  {
    const float cx = px(137), y = py(222) - 104;const bool key = t.aud.choice(AvKey), here = at == AvKey;
    if (here) { box(cx - 62, y - 6, 124, 3, accent);box(cx - 62, y + 35, 124, 3, accent);box(cx - 62, y - 6, 3, 44, accent);box(cx + 59, y - 6, 3, 44, accent); }
    lockAt(AvKey, cx + 66, y - 2);
    label(cx, y, key ? "IN KEY" : "FREE", 23, here ? accent : pn == ApLoop ? audreyPanelColour(ApLoop) : key ? bright : dim);
  }
  // the !! switch: its lever up when the delay runs at half its time
  {
    const float cx = px(1112), cy = py(170);const bool half = t.aud.choice(AvHalf), here = at == AvHalf;
    if (here) ring(c, X(cx), X(cy), X(42), X(36), accent);
    ring(c, X(cx), X(cy), X(20), X(14), 0x9a968e);disc(c, X(cx), X(cy), X(12), 0x5a5650);
    stroke(cx, cy, cx + 14, cy + (half ? -30.f : 30.f), 9, here ? accent : 0xd8d4cc);
    lockAt(AvHalf, cx + 24, cy + 10);
    label(cx, cy + 46, "!!", 24, here ? accent : half || pn == ApDelay ? bright : dim);
  }
  // what goes in; the recipe's name
  if (t.audIn != TinOff) text(float(wx) + 22, float(wy) + 8, 300, "IN  " + granolaTestyInputName(e, t.audIn, false), 24, bright);
  {
    const int size = std::min(28, int(700 * 32 / (24 * std::max<size_t>(1, t.name.size()))));
    label(float(wx) + float(ww) / 2, float(wy + wh) - 42, t.name, size, dim);
  }
  for (const auto &h : held) padlock(c, X(h.x), X(h.y), X(24));
}
// HUMUS's colours: each looper's (the first moss, the second loam), the panels'.
uint32_t humusLooperColour(int l) { return l == 0 ? 0x9fc46a : 0xd89a5a; }
uint32_t humusPanelColour(int panel) {
  static const uint32_t c[HumusPanels] = {0x9fc46a, 0x6fae7c, 0xd89a5a, 0xc0785a, 0x8fb0d8, 0xc8b48a};
  return c[std::clamp(panel, 0, HumusPanels - 1)];
}
// HUMUS's top: the two loopers as lanes on dark soil, the first above. Each lane: its number and its light (red
// recording or overdubbing, green playing, orange stopped, blinking while a press waits for the loop to come round), the
// loop's picture with the slice lit and the head across it, and what it does (SPEED, its effect, its SAMPLE or INPUT).
// A recording grows across its lane. At the right, LINK, WAIT, SYNC and SPREAD as lights; the recipe above.
void drawHumus(Canvas &c, const Editor &e, const GranolaState &g, int sel, int wx, int wy, int ww, int wh) {
  const float S = c.w / 1024.f;
  auto X = [&](float n) { return int(n * S); };
  auto box = [&](float x, float y, float w, float h, uint32_t col) { c.rect(X(x), X(y), std::max(1, X(w)), std::max(1, X(h)), col); };
  auto text = [&](float x, float y, float w, const std::string &t, int size, uint32_t col) { c.textFit(X(x), X(y), X(w), t, X(float(size)), col); };
  auto dot = [&](float x, float y, float r, uint32_t col) { disc(c, X(x), X(y), std::max(1, X(r)), col); };
  constexpr uint32_t soil = 0x17120c, ink = 0xe8e0cc, dim = 0x8c8070, bright = 0xf6f1e7, accent = GranolaAccent;
  const auto &t = g.track[size_t(sel)];
  const auto &v = g.humView[size_t(sel)];
  const auto &p = t.hum;
  const bool live = v.serial != 0;
  const float x0 = float(wx) + 66, x1 = float(wx + ww) - 150;
  box(x0 - 4, float(wy) + 2, float(wx + ww) - x0 - 8, float(wh) - 4, 0x3a3024);
  box(x0, float(wy) + 4, float(wx + ww) - x0 - 16, float(wh) - 8, soil);
  {  // the recipe: family above, name beside
    const size_t cut = t.name.find(" / ");
    const std::string family = cut == std::string::npos ? std::string("HUMUS") : t.name.substr(0, cut), name = cut == std::string::npos ? t.name : t.name.substr(cut + 3);
    text(x0 + 14, float(wy) + 10, 200, "HUMUS", 26, ink);
    text(x0 + 150, float(wy) + 14, x1 - x0 - 160, family + "  " + name, 22, dim);
  }
  const int pn = std::clamp(int(g.humPanel[size_t(sel)]), 0, HumusPanels - 1);
  const int link = p.choice(KvLink);
  const float laneH = (float(wh) - 64) / 2;
  const bool blink = std::fmod(std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(), .5) < .25;
  for (int l = 0; l < HumusLoopers; ++l) {
    const auto &lv = v.looper[size_t(l)];
    const float y0 = float(wy) + 48 + float(l) * laneH, y1 = y0 + laneH - 8;
    const bool shown = humusPanelLooper(pn) == l && pn <= KpEffect2;
    const uint32_t col = humusLooperColour(l);
    if (shown) box(x0 + 6, y0 - 2, x1 - x0 - 2, y1 - y0 + 4, mix(soil, col, .18f));
    // its number and its light
    text(x0 + 14, y0 + 6, 40, std::to_string(l + 1), 44, shown ? col : dim);
    uint32_t light = 0x3a3024;
    if (live) switch (lv.state) {
      case KsRecording: case KsOverdub: light = 0xff4a3a; break;
      case KsPlaying: light = 0x5aff6a; break;
      case KsStopped: light = 0xffa53a; break;
      default: break;
    }
    if (live && lv.pending && blink) light = mix(light, soil, .7f);
    dot(x0 + 30, y1 - 22, 14, 0x5a4a3a);dot(x0 + 30, y1 - 22, 11, light);
    // the loop
    const float lx = x0 + 64, lw = x1 - lx - 10, mid = (y0 + y1) / 2 - 8, half = (y1 - y0) / 2 - 26;
    box(lx, y0 + 4, lw, y1 - y0 - 40, 0x221a12);
    if (live && lv.state == KsRecording) {   // a recording: a red bar growing across the lane, a second a step
      const float share = std::min(1.f, lv.seconds / HumusSeconds);
      box(lx, mid - 3, lw * share, 6, 0xff4a3a);
      for (int s = 0; s <= HumusSeconds; s += 5) box(lx + lw * float(s) / HumusSeconds, mid + 8, 1, 8, dim);
    } else if (live && lv.seconds > 0) {
      if (lv.slice < .999f) {   // the slice lit (it may wrap past the end)
        const float a = lv.start, b = lv.start + lv.slice;
        box(lx + lw * a, y0 + 4, lw * (std::min(b, 1.f) - a), y1 - y0 - 40, mix(0x221a12, col, .22f));
        if (b > 1) box(lx, y0 + 4, lw * (b - 1), y1 - y0 - 40, mix(0x221a12, col, .22f));
      }
      const float cw = lw / HumusPeaks;
      for (int k = 0; k < HumusPeaks; ++k) {
        const float h = std::max(1.f, std::min(1.f, lv.peaks[size_t(k)] * 1.4f) * half);
        box(lx + float(k) * cw + 1, mid - h, std::max(1.f, cw - 2), 2 * h, lv.state == KsStopped ? mix(col, soil, .5f) : col);
      }
      box(lx + lw * lv.at - 2, y0 + 4, 4, y1 - y0 - 40, lv.state == KsOverdub ? 0xff4a3a : bright);   // the head
    } else text(lx + 16, mid - 16, lw - 32, t.humA == TinOff && t.humB == TinOff && (l == 0 ? t.path : t.path2).empty() ? "NOTHING TO LOOP: INPUT OR SAMPLE IN TRACK SETTINGS" : "EMPTY: ENTER RECORDS", 22, dim);
    // what it does: its time, SPEED, the effect, where the sound comes from
    std::string line = live && lv.seconds > 0 ? std::to_string(int(lv.seconds * 10) / 10) + "." + std::to_string(int(lv.seconds * 10) % 10) + " S" : "";
    const int ls = link == KkControls || link == KkBoth ? 0 : l;   // (LINK CONTROLS: looper 1's speed and effect)
    if (p.choice(humusLooper(ls, KlSpeedOn))) line += (line.empty() ? "" : "   ") + humusValueText(p, humusLooper(ls, KlSpeed));
    if (p.choice(humusLooper(ls, KlFxOn))) line += (line.empty() ? "" : "   ") + std::string(humusEffectName(p.choice(humusLooper(ls, KlEffect))));
    if (p.choice(humusLooper(l, KlOther))) line += l == 0 ? "   RECORDS 2" : "   RECORDS 1";
    const std::string &path = l == 0 ? t.path : t.path2;
    std::string from = !path.empty() ? "SAMPLE " + [&] { auto n = path.substr(path.find_last_of('/') + 1);n = n.substr(0, n.find_last_of('.'));for (auto &ch : n) ch = char(std::toupper((unsigned char)ch));return n; }()
                     : granolaHumusInputName(e, l == 0 ? t.humA : t.humB, l == 1);
    if (l == 1 && path.empty() && t.humB == TinOff) from = t.humA == TinOff ? "OFF" : granolaHumusInputName(e, t.humA, false);
    text(lx, y1 - 32, lw * .6f, line, 22, shown ? ink : dim);
    text(lx + lw * .6f, y1 - 32, lw * .4f, from, 22, path.empty() ? dim : col);
  }
  // the global lights
  const float gx = x1 + 14;
  auto lamp = [&](float y, const char *name, bool on, uint32_t col) { dot(gx + 10, y + 12, 9, on ? col : 0x3a3024);text(gx + 26, y, float(wx + ww) - gx - 46, name, 20, on ? ink : dim); };
  static const char *links[HumusLinks] = {"LINK", "LINK FEET", "LINK KNOBS", "LINK ALL"};
  lamp(float(wy) + 60, links[std::clamp(link, 0, HumusLinks - 1)], link != KkOff, 0x8fb0ff);
  lamp(float(wy) + 96, "WAIT", p.choice(KvWait), accent);
  lamp(float(wy) + 132, "SYNC", p.choice(KvSync), 0xffffff);
  lamp(float(wy) + 168, "SPREAD", p.choice(KvSpread), 0x6fd0c0);
  lamp(float(wy) + 204, "TAILS", p.choice(KvTails), 0xc8a6e0);
}
// KNOSSOS's colours: the panels'.
uint32_t knossosPanelColour(int panel) {
  static const uint32_t c[KnossosPanels] = {0xe8c080, 0xc8ccd0, 0xff9f5a, 0x6fc0f0, 0x9fd06c, 0xe0a0a0, 0x4ad0a0, 0xff5a4a, 0xff3a30, 0xd8d070, 0xd88ae0, 0xd88ae0, 0xd88ae0};
  return c[std::clamp(panel, 0, KnossosPanels - 1)];
}
// The control chosen on KNOSSOS's and AUDREY's panels, and whether it lies in the lower half of the screen.
int knossosChosen(const GranolaState &g, int sel) {
  const int pn = std::clamp(int(g.knoPanel[size_t(sel)]), 0, KnossosPanels - 1);
  int list[16];const int count = knossosPanelCells(pn, list);
  return list[std::clamp(int(g.knoCell[size_t(sel)][size_t(pn)]), 0, count - 1)];
}
bool knossosLow(const GranolaState &g, int sel) {
  const int pn = std::clamp(int(g.knoPanel[size_t(sel)]), 0, KnossosPanels - 1);
  return pn == KpClock || pn == KpButtons || pn == KpSeq || pn == KpBits || pn == KpEnv || pn == KpPatch3;
}
int audreyChosen(const GranolaState &g, int sel) {
  const int pn = std::clamp(int(g.audPanel[size_t(sel)]), 0, AudreyPanels - 1);
  int list[8];const int count = audreyPanelCells(pn, list);
  return list[std::clamp(int(g.audCell[size_t(sel)][size_t(pn)]), 0, count - 1)];
}
bool audreyLow(const GranolaState &g, int sel) {
  const int c = audreyChosen(g, sel);
  return c != AvFeedback && c != AvDryWet && c != AvDecay && c != AvMix && c != AvVolume && c != AvInput;
}
// KNOSSOS's page: the Labyrinth's panel with everything where Moog put it, to scale: brushed black between walnut cheeks,
// the big knobs with their spun silver caps, the little trimmers, the ORDER toggle, the coloured buttons, the two rows of
// eight lights, the thirty-two jacks with what is patched hanging between them. Knobs stand where the sound has them (the
// MOD MATRIX and the sticks turn them); the lights are the sequencers as they play: red on, grey off, green where the
// head is, orange a sounding step under it, a white tick where CORRUPT writes. The section shown has its
// controls haloed in its colour, the one chosen ringed; a white ring is the right stick's, a dot where a knob stands that
// something moves. SPREAD (ours) sits beside ORDER, SYNC under TEMPO, WRITE under each row, QTZ along the bottom.
// It is as tall as the screen leaves it and wider than the screen: it slides to the section shown, as UNIVERSE's rack.
void drawKnossos(Canvas &c, GranolaState &g, int sel, int top0, int high0) {
  constexpr float Tall = 340, Wide = 782.3f;   // the panel in its own units
  const float S = c.w / 1024.f * float(high0) / Tall, down = float(top0) * c.w / 1024.f;
  {
    static const float middle[KnossosPanels] = {234, 371, 559, 599, 760, 200, 348, 553, 553, 780, 941, 941, 941};   // each section's, in the manual's points
    const float want = std::clamp((16 + (middle[std::clamp(int(g.knoPanel[size_t(sel)]), 0, KnossosPanels - 1)] - 117) * .82f) * S - float(c.w) / 2, 0.f, std::max(0.f, Wide * S - float(c.w)));
    if (g.knoScrolled != sel || g.knoScroll < 0) g.knoScroll = want;
    g.knoScrolled = sel;g.knoScroll += (want - g.knoScroll) * .4f;if (std::fabs(want - g.knoScroll) < 1.5f) g.knoScroll = want;
  }
  const float side0 = std::round(g.knoScroll);
  auto X = [&](float n) { return int(n * S); };
  auto PX = [&](float x) { return int(std::floor(x * S - side0)); };
  auto PY = [&](float y) { return int(y * S + down); };
  auto box = [&](float x, float y, float w, float h, uint32_t col) { c.rect(PX(x), PY(y), std::max(1, X(w)), std::max(1, X(h)), col); };
  auto text = [&](float x, float y, float w, const std::string &t, int size, uint32_t col) { c.textFit(PX(x), PY(y), X(w), t, X(float(size)), col); };
  auto label = [&](float cx, float y, const std::string &t, int size, uint32_t col) { const float w = float(t.size()) * .73f * float(size) + 4;text(cx - w / 2, y, w, t, size, col); };
  auto stroke = [&](float x0, float y0, float x1, float y1, float t, uint32_t col) { thick(c, x0 * S - side0, y0 * S + down, x1 * S - side0, y1 * S + down, std::max(1.f, t * S), col); };
  auto dot = [&](float x, float y, float r, uint32_t col) { disc(c, PX(x), PY(y), std::max(1, X(r)), col); };
  auto hoop = [&](float x, float y, float r, float inner, uint32_t col) { ring(c, PX(x), PY(y), X(r), X(inner), col); };
  auto at = [&](float cx, float cy, float r, float a, float &x, float &y) { x = cx + r * std::sin(a);y = cy - r * std::cos(a); };
  constexpr uint32_t face = 0x131314, ink = 0xe4e4e0, accent = GranolaAccent;
  const auto &t = g.track[size_t(sel)];const auto &track = t;const auto &v = g.knoView[size_t(sel)];const auto &p = t.kno;
  const bool live = v.serial != 0;
  // the manual's drawing of the panel (915 x 385 of its points)
  const float pl = 16, s = .82f;
  auto mx = [&](float x) { return pl + (x - 117) * s; };
  auto my = [&](float y) { return 4 + (y - 152) * s * 1.025f; };
  const float top = 4, high = Tall - 8, x0 = mx(117), x1 = mx(1032);
  for (int side = 0; side < 2; ++side) {   // the walnut
    const float x = side ? x1 + 2 : x0 - 14;
    box(x, top, 12, high, 0x7a4a30);
    for (int k = 0; k < 4; ++k) box(x + 1 + 3 * float(k), top, 1, high, k % 2 ? 0x5e3622 : 0x8d5a3c);
  }
  box(x0 - 2, top, x1 - x0 + 4, high, 0x2c2c2e);box(x0, top + 2, x1 - x0, high - 4, face);
  for (int k = 0; k < int(high) - 6; k += 3) box(x0, top + 3 + float(k), x1 - x0, 1, 0x18181a);   // brushed
  for (float sx : {154.f, 431.f, 720.f, 993.f}) for (float sy : {168.f, 537.f}) { dot(mx(sx), my(sy), 4, 0x3a3a3c);dot(mx(sx), my(sy), 2, 0x0a0a0a); }
  const int pn = std::clamp(int(g.knoPanel[size_t(sel)]), 0, KnossosPanels - 1);
  int list[16];const int count = knossosPanelCells(pn, list);
  const int chosen = list[std::clamp(int(g.knoCell[size_t(sel)][size_t(pn)]), 0, count - 1)];
  auto shows = [&](int k) { return std::find(list, list + count, k) != list + count; };
  auto value = [&](int k) { return live ? v.knob[size_t(k)] : p.v[size_t(k)]; };
  struct Held { float x, y, w; };std::vector<Held> held;   // the padlocks, drawn over everything
  auto mark = [&](int k, float cx, float cy, float r) {
    if (t.locked(granolaLockOfCell(PlayKnossos, k))) {
      if (k >= KnossosCellBit) { hoop(cx, cy, r + 4, r + 2, LockColour);held.push_back({cx - 3, cy + 7, 6}); } else held.push_back({cx + r * .72f, cy + r * .5f, r > 12 ? 14.f : 10.f});
    }
    if (shows(k) && k < KnossosCellBit) dot(cx, cy, r + 3, mix(face, knossosPanelColour(pn), .75f));   // (the lights stay what they say)
    if (k == chosen) hoop(cx, cy, r + 8, r + 4.5f, accent);
  };
  // what a knob carries besides: the right stick's ring, a dot at what it is set to while something moves it
  auto moved = [&](int k, float cx, float cy, float r) {
    const int d = granolaKnossosDestOfValue(k);if (d < 0) return;
    const bool stick = granolaStickMoves(t, d);
    if (stick) hoop(cx, cy, r + 4.4f, r + 3, 0xe8e8e8);
    if (live && (stick || t.modulates(d)) && std::fabs(v.knob[size_t(k)] - p.v[size_t(k)]) > .015f) { float x, y;at(cx, cy, r + 3, -2.618f + 5.236f * p.v[size_t(k)], x, y);dot(x, y, 2.4f, k == chosen ? accent : knossosPanelColour(knossosPanelOf(k))); }
  };
  // a choice the panel only tells in words: framed when it is the one chosen
  auto plate = [&](int k, float x, float y, float w, const std::string &t, int size) {
    const float h = float(size) * 1.375f;
    if (k == chosen) { box(x - 4, y - 3, w + 8, 2, accent);box(x - 4, y + h + 1, w + 8, 2, accent);box(x - 4, y - 3, 2, h + 6, accent);box(x + w + 2, y - 3, 2, h + 6, accent); }
    text(x, y, w, t, size, shows(k) ? knossosPanelColour(pn) : ink);
    if (track.locked(granolaLockOfCell(PlayKnossos, k))) held.push_back({x + w + 3, y - 2, 9});
  };
  auto bigKnob = [&](int k, float hx, float hy, const char *name, bool framed) {
    const float cx = mx(hx), cy = my(hy), r = 21;
    if (framed) { hoop(cx, cy, r + 6, r + 5, 0xb8b8b4); }
    else for (int i = 0; i <= 20; ++i) { float a0, b0, a1, b1;const float a = -2.618f + 5.236f * float(i) / 20;at(cx, cy, r + 2, a, a0, b0);at(cx, cy, r + (i % 5 ? 5.f : 8.f), a, a1, b1);stroke(a0, b0, a1, b1, 1, 0xb8b8b4); }
    mark(k, cx, cy, r);
    dot(cx, cy, r + 1, 0x38383a);dot(cx, cy, r, 0x070707);
    const float a = -2.618f + 5.236f * value(k);
    for (int i = 0; i < 6; ++i) { float x, y;at(cx, cy, r - 2, a + .524f + 1.047f * float(i), x, y);dot(x, y, 2, 0x2a2a2c); }   // the lobes' shine
    dot(cx, cy, r * .6f, 0x9a9c9e);dot(cx, cy, r * .53f, 0xc8cacc);
    stroke(cx - r * .3f, cy - r * .3f, cx + r * .3f, cy + r * .3f, 4, 0xf0f2f2);   // (spun)
    float x, y;at(cx, cy, r * .82f, a, x, y);dot(x, y, 2.8f, 0xffffff);
    moved(k, cx, cy, r);
    const int size = name[0] == 'R' ? 10 : 11;
    label(std::max(cx, x0 + 4 + (float(std::string(name).size()) * .73f * float(size) + 4) / 2), my(hy) - r - 21, name, size, ink);   // (never over the walnut)
  };
  auto trim = [&](int k, float hx, float hy, const char *name) {
    const float cx = mx(hx), cy = my(hy), r = 8;
    mark(k, cx, cy, r);
    dot(cx, cy, r + 1, 0x5a5a5c);dot(cx, cy, r, 0x0a0a0a);
    float a0, b0;at(cx, cy, r, -2.618f + 5.236f * value(k), a0, b0);stroke(cx, cy, a0, b0, 2.5f, 0xffffff);
    moved(k, cx, cy, r);
    if (*name) label(cx, cy - r - 13, name, 9, ink);
  };
  // ---- the oscillators, the mixer between them
  for (float y : {231.f, 345.f}) for (float x : {214.f, 504.f}) {   // the arrows from the amounts
    const float a = mx(x), b = mx(x + (x < 400 ? 82.f : 81.f));
    stroke(a, my(y), b, my(y), 1, ink);stroke(a, my(y), a + 4, my(y) - 3, 1, ink);stroke(a, my(y), a + 4, my(y) + 3, 1, ink);
  }
  bigKnob(KnVco, 171, 231, "VCO FREQUENCY", true);trim(KnVcoEg, 243, 231, "EG1");trim(KnVcoSeq, 296, 231, "SEQ1");
  bigKnob(KnMod, 171, 345, "MOD VCO FREQ", true);trim(KnModEg, 243, 345, "EG1");trim(KnModSeq, 296, 345, "SEQ2");
  label(mx(312), my(241), "QTZ", 8, value(KnVcoSeq) > .99f ? accent : ink);label(mx(312), my(355), "QTZ", 8, value(KnModSeq) > .99f ? accent : ink);
  trim(KnFm, 269, 290, "MOD-VCO FM");
  trim(KnVcoLvl, 350, 212, "VCO LVL");trim(KnNoiseLvl, 392, 252, "NOISE");trim(KnRingLvl, 350, 290, "RING");trim(KnTone, 392, 325, "TONE");trim(KnModLvl, 350, 362, "MOD LVL");
  // ---- the wavefolder, the filter, ORDER, what comes out
  bigKnob(KnFold, 461, 231, "VCW FOLD", false);trim(KnFoldEg, 533, 231, "EG1/CV");trim(KnFoldSeq, 585, 231, "SEQ1");
  bigKnob(KnCut, 461, 345, "VCF CUTOFF", false);trim(KnCutEg, 533, 345, "EG1/CV");trim(KnCutSeq, 585, 345, "SEQ2");
  bigKnob(KnBias, 657, 231, "VCW BIAS", false);bigKnob(KnBlend, 739, 231, "BLEND", false);bigKnob(KnVolume, 822, 231, "VOLUME", false);
  bigKnob(KnRes, 657, 345, "RESONANCE", false);bigKnob(KnMode, 739, 345, "MODE", false);bigKnob(KnUmix, 822, 345, "U MIX 1", false);
  label(mx(739) - 22, my(231) + 21, "W", 8, ink);label(mx(739) + 22, my(231) + 21, "F", 8, ink);
  label(mx(739) - 22, my(345) + 21, "LP", 8, ink);label(mx(739) + 22, my(345) + 21, "BP", 8, ink);
  {
    const float cx = mx(540), cy = my(290);const int o = p.choice(KnOrder);
    mark(KnOrder, cx, cy, 8);
    dot(cx, cy, 8, 0xb0a898);dot(cx, cy, 5, 0x4a4640);
    const float ty = cy + (o == KoParallel ? 0.f : o == KoVcwVcf ? -9.f : 9.f);
    stroke(cx, cy, cx, ty, 4, 0xa8a8a8);dot(cx, ty, 4, 0xf0f0f0);
    text(cx + 14, cy - 14, 60, "VCW-VCF", 8, o == KoVcwVcf ? accent : ink);text(cx + 14, cy - 4, 60, "PARALLEL", 8, o == KoParallel ? accent : ink);text(cx + 14, cy + 6, 60, "VCF-VCW", 8, o == KoVcfVcw ? accent : ink);
  }
  trim(KnSpread, 698, 282, "");text(mx(698) + 13, my(282) - 5, 60, "SPREAD", 9, ink);   // (clear of RESONANCE below)
  // ---- TRIGGER, RUN / STOP (the light above it: the track playing), TEMPO
  auto push = [&](int cell, float hx, float hy, float r, uint32_t col, const char *name) {
    const float cx = mx(hx), cy = my(hy);
    if (cell >= 0) mark(cell, cx, cy, r);
    dot(cx, cy, r + 1.5f, 0x050505);dot(cx, cy, r, col);dot(cx - r * .25f, cy - r * .3f, r * .35f, mix(col, 0xffffff, .3f));
    if (*name) label(cx, cy - r - 12, name, 8, ink);
  };
  push(KnossosCellButton + KbTrigger, 165, 430, 11, mix(0x8a8c90, 0xffffff, live ? std::min(1.f, v.eg[1]) * .8f : 0.f), "TRIGGER");
  push(-1, 165, 494, 11, 0xd83a34, "RUN/STOP");dot(mx(137), my(494), 3.5f, t.playing ? 0xff4a3a : 0x6a6a6c);
  bigKnob(KnTempo, 234, 462, "TEMPO", true);
  plate(KnSync, mx(234) - 15, my(501), 31, p.choice(KnSync) ? "SYNC" : "FREE", 10);
  // ---- the buttons
  constexpr uint32_t blue = 0x3aa8e8, red = 0xf0563a, green = 0x3ab894, black = 0x3a3a3e;
  push(KnossosCellButton + KbBuffer, 294, 430, 5, p.buffer.used ? 0xe8e8e8 : black, "BUF");push(KnLength1, 330, 430, 5, blue, "LEN");push(KnossosCellButton + KbShift1, 366, 430, 5, red, "SHIFT");push(KnossosCellButton + KbFlip1, 402, 430, 5, green, "FLIP");
  push(KnossosCellButton + KbReset, 294, 462, 5, black, "RST");push(KnChain, 330, 462, 5, p.choice(KnChain) ? 0xffd040 : black, "CHAIN");push(-1, 366, 462, 4, p.choice(KnQtz) ? 0xffd040 : 0x6a6a6c, "");
  push(-1, 294, 494, 5, black, "ADV");push(KnLength2, 330, 494, 5, blue, "LEN");push(KnossosCellButton + KbShift2, 366, 494, 5, red, "SHIFT");push(KnossosCellButton + KbFlip2, 402, 494, 5, green, "FLIP");
  // ---- CORRUPT, the lights, CV RANGE
  trim(KnCorrupt1, 446, 430, "");trim(KnCorrupt2, 446, 494, "");for (float y : {430.f, 494.f}) text(mx(446) - 14, my(y) - 21, 60, "CORRUPT", 8, ink);trim(KnRange1, 660, 430, "CV RANGE");trim(KnRange2, 660, 494, "CV RANGE");
  const auto &q = live && v.stamp == p.stamp ? v.seq : p.seq;
  for (int r = 0; r < 2; ++r) {
    const float y = r ? 494.f : 430.f;
    text(mx(464), my(y) - 4, 20, r ? "2" : "1", 9, ink);
    for (int b = 0; b < KnossosBits; ++b) {
      const int step = r * KnossosBits + b;const bool chain = p.choice(KnChain), in = b < p.length(r), on = q.on(r, b);
      const bool here = live && (chain ? v.play[0] == step || v.play[1] == step : v.play[size_t(r)] == b), write = live && (chain ? v.write[0] == step : v.write[size_t(r)] == b);
      const float x = mx(488 + 18.2f * float(b)), cy = my(y);
      mark(KnossosCellBit + step, x, cy, 4.5f);
      if (here) dot(x, cy, 8, on ? 0x7a3a08 : 0x1c5a10);
      dot(x, cy, 5.5f, here ? (on ? 0xffa020 : 0x7cf038) : on ? (in ? 0xff3a32 : 0x6a2420) : in ? 0x8a8a8c : 0x38383a);
      if (write) box(x - 4, cy + 10, 8, 2, 0xffffff);
      if (!r) label(x, my(462), std::to_string(b + 1), 8, ink);
    }
    plate(KnWrite1 + r, mx(488) - 5, my(y) + 13, 46, "WRITE +" + std::to_string(p.choice(KnWrite1 + r)), 7);
  }
  bigKnob(KnTrig, 739, 462, "TRIG MIX", false);label(mx(739) - 26, my(462) + 21, "S1", 8, ink);label(mx(739) + 26, my(462) + 21, "S2", 8, ink);
  trim(KnEg1, 822, 430, "EG1 DECAY");trim(KnEg2, 822, 494, "EG2 DECAY");
  // ---- the name, and at the right how it is clocked and what it is tuned to
  {
    const size_t cut = t.name.find(" / ");
    const std::string family = cut == std::string::npos ? std::string("GENERATIVE") : t.name.substr(0, cut), name = cut == std::string::npos ? t.name : t.name.substr(cut + 3);
    text(mx(170), my(522), 96, "KNOSSOS", 17, ink);box(mx(170) + 100, my(521), 1, 18, ink);
    text(mx(170) + 108, my(520), 190, family, 10, ink);text(mx(170) + 108, my(520) + 11, 100, name, 10, ink);   // (up to the screw)
    plate(KnQtz, mx(512), my(522), 160, std::string("QTZ ") + knossosQuantizerName(p.choice(KnQtz)), 12);
  }
  // ---- the patch bay: what goes in by its name, what comes out by its name on white; the cables hang over it
  struct Jack { bool out;int id;const char *name; };
  static const Jack bay[8][4] = {{{false, KiVco, "VCO"}, {false, KiSync, "SYNC"}, {false, KiMod, "MOD"}, {true, KjVca, "VCA"}},
    {{false, KiBlend, "BLND"}, {true, KjMod, "MOD"}, {true, KjNoise, "NOIS"}, {true, KjMixer, "MIX"}}, {{false, KiVcw, "VCW"}, {false, KiFold, "FOLD"}, {false, KiVcwVca, "WVCA"}, {true, KjEg1, "EG1"}},
    {{false, KiVcf, "VCF"}, {false, KiCut, "CUT"}, {false, KiVcfVca, "FVCA"}, {true, KjEg2, "EG2"}}, {{false, KiUmix1, "UM1"}, {false, KiUmix2, "UM2"}, {true, KjUmix, "UMIX"}, {false, KiEg2, "TRG2"}},
    {{false, KiClock1, "CLK1"}, {false, KiFlip1, "FLP1"}, {true, KjCv1, "CV1"}, {true, KjTrig1, "TR1"}}, {{false, KiClock2, "CLK2"}, {false, KiFlip2, "FLP2"}, {true, KjCv2, "CV2"}, {true, KjTrig2, "TR2"}},
    {{false, -1, "MIDI"}, {false, KiTrigger, "TRIG"}, {false, KiReset, "RSET"}, {true, KjClock, "CLK"}}};
  float ix[KnossosIns] = {}, iy[KnossosIns] = {}, ox[KnossosOuts] = {}, oy[KnossosOuts] = {};
  for (int r = 0; r < 8; ++r) for (int k = 0; k < 4; ++k) {
    const auto &j = bay[r][k];const float cx = mx(880 + 40.5f * float(k)), cy = my(204 + 42.6f * float(r));
    if (j.out) { ox[j.id] = cx;oy[j.id] = cy; } else if (j.id >= 0) { ix[j.id] = cx;iy[j.id] = cy;mark(KnossosCellIn + j.id, cx, cy, 8); }
    dot(cx, cy, 9, 0xb8b09c);dot(cx, cy, 7, 0xe0d8c4);dot(cx, cy, 4.5f, 0x080808);
    const float w = float(std::string(j.name).size()) * 6.4f + 3;
    if (j.out) { box(cx - w / 2 - 1, cy - 20, w + 2, 10, ink);text(cx - w / 2 + 1, cy - 19, w + 4, j.name, 8, 0x0a0a0a); }
    else text(cx - w / 2 + 1, cy - 19, w + 4, j.name, 8, ink);
  }
  label(mx(940), my(164), "IN / OUT", 9, ink);
  static const uint32_t wire[] = {0xff5a4a, 0x4ab0ff, 0xffd040, 0x5ad890, 0xd88ae0, 0xff9a3a, 0xe8e8e8};
  for (int pass = 0; pass < 2; ++pass) for (int i = 0; i < KnossosIns; ++i) {
    const int o = p.cable[size_t(i)];if (o < 0 || (KnossosCellIn + i == chosen) != bool(pass)) continue;   // (the one chosen over the others)
    const uint32_t col = wire[size_t(o) % 7];
    const float ax = ox[o], ay = oy[o], bx = ix[i], by = iy[i], sag = 12 + std::hypot(bx - ax, by - ay) * .16f;
    float lx = ax, ly = ay;
    for (int k = 1; k <= 14; ++k) {
      const float u = float(k) / 14, x = ax + (bx - ax) * u, y = std::min(top + high - 4, ay + (by - ay) * u + sag * 4 * u * (1 - u));
      stroke(lx, ly + 1.5f, x, y + 1.5f, 3, 0x0a0a0a);stroke(lx, ly, x, y, pass ? 4 : 3, col);lx = x;ly = y;
    }
    for (int e = 0; e < 2; ++e) { const float x = e ? bx : ax, y = e ? by : ay;dot(x, y, 6, mix(col, 0, .4f));dot(x, y, 4.5f, col); }
  }
  for (const auto &h : held) padlock(c, PX(h.x), PY(h.y), X(h.w));
}
// LYRA's colours: the hands' (the first warm, the second cold, the stick's white, as GARDEN's), the panels'.
uint32_t lyraHandColour(int hand) { return hand == 0 ? 0xff8f5a : hand == 1 ? 0x5fc8e8 : 0xf6f1e7; }
uint32_t lyraPanelColour(int panel) {
  static const uint32_t c[LyraPanels] = {0xff8f5a, 0x5fc8e8, 0xd8b878, 0xc89a5a, 0x9fd06c, 0x6fb08c, 0x7fd8a0, 0xd8a6e0, 0x8fb0ff};
  return c[std::clamp(panel, 0, LyraPanels - 1)];
}
// LYRA's top: the LYRA-8's face as SOMA draws it, in its black finish, on its 32 mm grid (the columns kept, the rows pressed together:
// the screen is wider than the instrument is tall). Along the top the HYPER LFO, MOD DELAY and DISTORTION boxes with
// their black tabs and big black knobs; below them the two HOLDs, TOTAL FB and VIBRATO, the logo with the recipe's name
// beneath; the FM source switches with their lines down to the MODs they feed, the PITCHes, the 34>56 78>12 switch; the
// four pair boxes with MOD and SHARP on their starbursts, the silver TUNE dials and FAST; along the bottom the eight
// sensors, each a black tab with two discs. A finger lies across a sensor's discs as wide as the skin on it, in its
// hand's colour (the stick's white); a sensor glows as its voice's envelope opens. The panel shown has its controls
// haloed in its colour, the cell chosen ringed.
void drawLyra(Canvas &c, const Editor &e, const GranolaState &g, int sel, int wx, int wy, int ww, int wh) {
  const float S = c.w / 1024.f;
  auto X = [&](float n) { return int(n * S); };
  auto box = [&](float x, float y, float w, float h, uint32_t col) { c.rect(X(x), X(y), std::max(1, X(w)), std::max(1, X(h)), col); };
  auto text = [&](float x, float y, float w, const std::string &t, int size, uint32_t col) { c.textFit(X(x), X(y), X(w), t, X(float(size)), col); };
  auto label = [&](float cx, float y, const std::string &t, int size, uint32_t col) {   // centred on cx (the font: about .73 of its size a letter)
    const float w = float(t.size()) * .73f * float(size) + 4;text(cx - w / 2, y, w, t, size, col);
  };
  auto stroke = [&](float x0, float y0, float x1, float y1, float t, uint32_t col) { thick(c, x0 * S, y0 * S, x1 * S, y1 * S, std::max(1.f, t * S), col); };
  auto dot = [&](float x, float y, float r, uint32_t col) { disc(c, X(x), X(y), std::max(1, X(r)), col); };
  auto at = [&](float cx, float cy, float r, float a, float &x, float &y) { x = cx + r * std::sin(a);y = cy - r * std::cos(a); };   // (0 up, clockwise)
  constexpr uint32_t face = 0x121212, ink = 0xe8e6e0, pad = 0x262626, bright = 0xf6f1e7, dim = 0x8c8577, accent = GranolaAccent;
  const auto &t = g.track[size_t(sel)];
  const auto &v = g.lyrView[size_t(sel)];
  const bool live = v.serial != 0;
  const auto &p = t.lyr;
  // the face: the grid's 254 mm across the width the corners leave (PLAY at the left, LB at the right)
  const float pl = float(wx) + 66, s = (float(ww) - 202) / 254;
  auto mx = [&](float mm) { return pl + mm * s; };
  auto my = [&](float y) { return float(wy) + y; };
  box(pl - 4, float(wy) + 2, 254 * s + 8, float(wh) - 4, 0x4a4a48);   // (the case's edge)
  box(pl, float(wy) + 4, 254 * s, float(wh) - 8, face);
  const int pn = std::clamp(int(g.lyrPanel[size_t(sel)]), 0, LyraPanels - 1);
  int list[LyraMaxCells];const int count = lyraPanelCells(pn, list);
  const int chosen = list[std::clamp(int(g.lyrCell[size_t(sel)][size_t(pn)]), 0, count - 1)];
  auto value = [&](int k) { return live ? v.knob[size_t(k)] : p.v[size_t(k)]; };
  auto mark = [&](int k, float cx, float cy, float r) {   // the panel shown: a halo; the cell chosen: a ring
    if (lyraPanelOf(k) == pn) dot(cx, cy, r + 8, mix(face, lyraPanelColour(pn), .7f));
    if (k == chosen) ring(c, X(cx), X(cy), X(r + 11), X(r + 7), accent);
  };
  // the knobs: the boxes' big glossy black ones; the starburst ones (a black skirt, a grey cap); the TUNE dials
  auto bigKnob = [&](int k, float cx, float cy, float r) {
    mark(k, cx, cy, r);
    dot(cx, cy, r + 1.5f, 0x6a6a66);dot(cx, cy, r, 0x0a0a0a);dot(cx - r * .3f, cy - r * .35f, r * .32f, 0x3a3a3a);
    const float a = -2.618f + 5.236f * value(k);float x0, y0, x1, y1;at(cx, cy, r * .3f, a, x0, y0);at(cx, cy, r * .95f, a, x1, y1);
    stroke(x0, y0, x1, y1, 3, 0xf4f4f4);
  };
  auto starKnob = [&](int k, float cx, float cy, float r) {
    mark(k, cx, cy, r);
    for (int i = 0; i < 7; ++i) { float x0, y0, x1, y1;const float a = -2.618f + 5.236f * float(i) / 6;at(cx, cy, r + 1, a, x0, y0);at(cx, cy, r + 6, a, x1, y1);stroke(x0, y0, x1, y1, 1.5f, ink);dot(x1, y1, 1.8f, ink); }
    dot(cx, cy, r + 1, 0x5a5a56);dot(cx, cy, r, 0x0a0a0a);dot(cx, cy, r * .66f, 0xd4d6d2);
    const float a = -2.618f + 5.236f * value(k);float x0, y0, x1, y1;at(cx, cy, r * .1f, a, x0, y0);at(cx, cy, r * .62f, a, x1, y1);
    stroke(x0, y0, x1, y1, 2.5f, 0x111111);
  };
  auto tuneKnob = [&](int k, float cx, float cy, float r) {
    mark(k, cx, cy, r);
    dot(cx, cy, r + 1, 0x5a5a56);dot(cx, cy, r, 0x0a0a0a);   // the numbered skirt
    for (int i = 0; i < 10; ++i) { float x, y;at(cx, cy, r - 2.5f, -2.618f + 5.236f * float(i) / 9, x, y);dot(x, y, 1, 0xc8c8c8); }
    dot(cx, cy, r * .74f, 0x8a8c8e);   // knurled, brushed
    for (int i = 0; i < 24; ++i) { float x, y;at(cx, cy, r * .74f, float(i) * .2618f, x, y);dot(x, y, 1, 0x5a5c5e); }
    dot(cx, cy, r * .62f, 0xc4c6c8);dot(cx - r * .15f, cy - r * .2f, r * .3f, 0xdcdedf);
    float x, y;at(cx, cy, r * .42f, -2.618f + 5.236f * value(k), x, y);dot(x, y, std::max(1.5f, r * .12f), 0x111111);
  };
  // a chrome toggle: up, centre (its bat towards us) or down
  auto toggle = [&](int k, float cx, float cy, int pos) {
    mark(k, cx, cy, 7);
    dot(cx, cy, 7, 0x8a8a8a);dot(cx, cy, 5, 0xb8b8b8);dot(cx, cy, 3, 0x4a4a4a);
    if (pos == 0) { dot(cx, cy, 4, 0xe4e4e4);return; }
    const float ty = cy + float(pos) * 13;
    stroke(cx, cy, cx, ty, 4, 0xa8a8a8);dot(cx, ty, 3.5f, 0xececec);
  };
  // ---- the top boxes, their black tabs on their bottom lines
  auto frame = [&](float x0, float x1, float y0, float y1) { stroke(x0, y0, x1, y0, 2, ink);stroke(x0, y1, x1, y1, 2, ink);stroke(x0, y0, x0, y1, 2, ink);stroke(x1, y0, x1, y1, 2, ink); };
  auto tab = [&](float x0, float x1, float y, const char *name, bool lit) {
    const float w = float(std::string(name).size()) * .73f * 13 + 16;const float x = std::clamp((x0 + x1 - w) / 2, x0, x1 - w);
    box(x, y - 8, w, 17, lit ? mix(ink, lyraPanelColour(pn), .5f) : ink);label(x + w / 2, y - 7, name, 13, 0x111111);
  };
  const float bt = 6, bb = 74, ky = 36;
  frame(mx(1.5f), mx(62.5f), my(bt), my(bb));frame(mx(62.5f), mx(190.6f), my(bt), my(bb));frame(mx(190.6f), mx(252.5f), my(bt), my(bb));
  {  // HYPER LFO: AND/OR, FREQ A, the LED, FREQ B, LINK (its arrow from A towards B)
    toggle(LvAndOr, mx(8), my(ky), p.choice(LvAndOr) ? -1 : 1);label(mx(8), my(ky - 24), "AND", 10, ink);label(mx(8), my(ky + 16), "OR", 10, ink);
    bigKnob(LvFreqA, mx(21.5f), my(ky), 15);label(mx(21.5f), my(ky + 19), "FREQ A", 10, ink);
    const float lfo = live ? std::clamp(v.lfo, 0.f, 1.f) : 0.f;
    dot(mx(31.5f), my(ky - 12), 4, mix(0x203a20, 0x5aff6a, lfo));
    if (p.choice(LvLink)) { stroke(mx(26), my(ky - 2), mx(36.5f), my(ky - 2), 1.5f, ink); }
    bigKnob(LvFreqB, mx(41.5f), my(ky), 15);label(mx(41.5f), my(ky + 19), "FREQ B", 10, ink);
    toggle(LvLink, mx(55), my(ky), p.choice(LvLink) ? -1 : 1);label(mx(55), my(ky - 24), "LINK", 10, ink);
  }
  {  // MOD DELAY: TIME 1 and its MOD, TIME 2 and its MOD, SELF/LFO, the wave, FB, MIX
    const float xs[] = {77, 92, 108, 123, 139, 155, 168.5f, 182};
    const int ks[] = {LvTime1, LvMod1, LvTime2, LvMod2};
    const char *ns[] = {"TIME 1", "MOD", "TIME 2", "MOD"};
    for (int i = 0; i < 4; ++i) { bigKnob(ks[i], mx(xs[i]), my(ky), i % 2 ? 12.f : 15.f);label(mx(xs[i]), my(ky + 19), ns[i], 10, ink); }
    toggle(LvSelf, mx(xs[4]), my(ky), p.choice(LvSelf) ? -1 : 1);label(mx(xs[4]), my(ky - 24), "SELF", 10, ink);label(mx(xs[4]), my(ky + 16), "LFO", 10, ink);
    toggle(LvWave, mx(xs[5]), my(ky), p.choice(LvWave) ? -1 : 1);
    for (int i = 0; i < 2; ++i) {   // its two marks: the square above, the triangles below
      const float x = mx(xs[5]) - 8, y = my(ky - 22);
      if (i == 0) { stroke(x, y + 6, x + 4, y + 6, 1.2f, ink);stroke(x + 4, y + 6, x + 4, y, 1.2f, ink);stroke(x + 4, y, x + 10, y, 1.2f, ink);stroke(x + 10, y, x + 10, y + 6, 1.2f, ink);stroke(x + 10, y + 6, x + 16, y + 6, 1.2f, ink); }
      else for (int k = 0; k < 2; ++k) { stroke(x + 8 * float(k), my(ky + 24), x + 4 + 8 * float(k), my(ky + 17), 1.2f, ink);stroke(x + 4 + 8 * float(k), my(ky + 17), x + 8 + 8 * float(k), my(ky + 24), 1.2f, ink); }
    }
    bigKnob(LvFeedback, mx(xs[6]), my(ky), 15);label(mx(xs[6]), my(ky + 19), "FB", 10, ink);
    bigKnob(LvDelayMix, mx(xs[7]), my(ky), 15);label(mx(xs[7]), my(ky + 19), "MIX", 10, ink);
  }
  {  // DISTORTION: DRIVE, MIX, VOLUME, the LED lit by what comes out
    bigKnob(LvDrive, mx(202), my(ky), 15);label(mx(202), my(ky + 19), "DRIVE", 10, ink);
    bigKnob(LvDistMix, mx(219), my(ky), 15);label(mx(219), my(ky + 19), "MIX", 10, ink);
    bigKnob(LvVolume, mx(236), my(ky), 15);label(mx(236), my(ky + 19), "VOLUME", 10, ink);
    dot(mx(248), my(ky - 12), 3.5f, mix(0x3a3418, 0xffd84a, live ? v.out : 0.f));
  }
  tab(mx(1.5f), mx(62.5f), my(bb), "HYPER LFO", pn == LyLfo);tab(mx(62.5f), mx(190.6f), my(bb), "MOD DELAY", pn == LyDelay);tab(mx(190.6f), mx(252.5f), my(bb), "DISTORTION", pn == LyOut);
  // ---- HOLD, TOTAL FB and VIBRATO, the logo with the recipe beneath
  const float hy = 106;
  for (int side = 0; side < 2; ++side) { const float x = mx(side ? 190.6f : 62.5f);starKnob(LvHold + side, x, my(hy), 12);label(x + (side ? -34.f : 34.f), my(hy - 6), "HOLD", 10, ink); }   // (the right one's at its left, clear of the logo)
  toggle(LvTotalFb, mx(110.6f), my(hy + 2), p.choice(LvTotalFb) ? -1 : 1);label(mx(110.6f), my(hy - 24), "TOTAL FB", 10, ink);
  toggle(LvVibrato, mx(142.6f), my(hy + 2), p.choice(LvVibrato) ? -1 : 1);label(mx(142.6f), my(hy - 24), "VIBRATO", 10, ink);
  {
    const size_t cut = t.name.find(" / ");
    const std::string family = cut == std::string::npos ? std::string("ORGANISMIC") : t.name.substr(0, cut), name = cut == std::string::npos ? t.name : t.name.substr(cut + 3);
    text(mx(206), my(82), mx(253) - mx(206), "LYRA", 24, ink);
    text(mx(206), my(104), mx(253) - mx(206), family, 11, ink);text(mx(206), my(115), mx(253) - mx(206), name, 11, ink);
  }
  // ---- the FM source switches (the pair above, LFO CV below; their lines down to the MOD each feeds), PITCH, the structure
  const float sy = 150, my2 = 194, ty = 234;
  static const float pairX[LyraPairs] = {30.5f, 94.6f, 158.6f, 222.6f}, modX[LyraPairs] = {14.5f, 110.6f, 142.6f, 238.6f}, sharpX[LyraPairs] = {46.5f, 78.6f, 174.6f, 206.6f};
  static const int partner[2][LyraPairs] = {{1, 0, 3, 2}, {3, 0, 1, 2}};
  static const char *pairName[LyraPairs] = {"12", "34", "56", "78"};
  const int structure = p.choice(LvStructure);
  for (int q = 0; q < LyraPairs; ++q) {
    const float x = mx(pairX[q]), tx = mx(modX[q]);
    stroke(x, my(sy), tx, my(sy), 1.5f, ink);stroke(tx, my(sy), tx, my(my2 - 20), 1.5f, ink);
    stroke(tx - 4, my(my2 - 25), tx, my(my2 - 19), 1.5f, ink);stroke(tx + 4, my(my2 - 25), tx, my(my2 - 19), 1.5f, ink);
    const int src = p.choice(lyraPair(q, LpSource));
    toggle(lyraPair(q, LpSource), x, my(sy), src == LsVoices ? -1 : src == LsOff ? 0 : 1);
    label(x, my(sy - 26), pairName[partner[structure][q]], 10, ink);label(x, my(sy + 15), p.choice(LvTotalFb) ? "FB CV" : "LFO CV", 9, ink);
  }
  for (int side = 0; side < 2; ++side) { const float x = mx(side ? 190.6f : 62.5f);starKnob(LvPitch + side, x, my(sy), 12);label(x, my(sy + 16), "PITCH", 10, ink); }
  toggle(LvStructure, mx(126.6f), my(sy + 4), structure ? -1 : 1);
  label(mx(126.6f), my(sy - 30), "34>56", 9, ink);label(mx(126.6f), my(sy - 20), "78>12", 9, ink);
  // ---- the pairs: MOD and SHARP above each box, the TUNE dials and FAST inside it
  for (int q = 0; q < LyraPairs; ++q) {
    const float x0 = mx(pairX[q] - 30), x1 = mx(pairX[q] + 30), y1 = my(ty + 40);
    stroke(x0, my(my2), x0, y1, 1.5f, ink);stroke(x1, my(my2), x1, y1, 1.5f, ink);stroke(x0, y1, x1, y1, 1.5f, ink);
    starKnob(lyraPair(q, LpMod), mx(modX[q]), my(my2), 12);label(mx(modX[q]), my(my2 + 15), "MOD", 10, ink);
    starKnob(lyraPair(q, LpSharp), mx(sharpX[q]), my(my2), 12);label(mx(sharpX[q]), my(my2 + 15), "SHARP", 10, ink);
    toggle(lyraPair(q, LpFast), mx(pairX[q]), my(ty + 22), p.choice(lyraPair(q, LpFast)) ? 1 : -1);
    label(mx(pairX[q]) + 26, my(ty + 26), "FAST", 9, ink);
  }
  for (int k = 0; k < LyraVoices; ++k) { const float x = mx(14.5f + 32.02f * float(k));tuneKnob(LvTune + k, x, my(ty), 14);label(x, my(ty + 15), "TUNE", 9, ink); }
  if (p.choice(LvKey)) label(mx(126.6f), my(ty - 6), "IN KEY", 9, pn == LyLfo ? accent : ink);
  // ---- the sensors: who covers which (a hand its reach from its first plate; the stick where it presses)
  int whose[LyraVoices];std::fill(std::begin(whose), std::end(whose), -1);
  for (int h = 0; h < LyraHands; ++h) {
    if (p.plate(h) < 0) continue;
    const int reach = p.choice(lyraHand(h, LhReach)) + 1, first = std::clamp(p.plate(h), 0, LyraVoices - reach);
    for (int k = first; k < first + reach; ++k) whose[k] = h;
  }
  if (live && v.at[LyraHands] >= 0) { const int k = std::clamp(int(v.at[LyraHands] + .5f), 0, LyraVoices - 1);whose[k] = LyraHands; }
  const float py0 = 280, py1 = float(wh) - 4;
  for (int k = 0; k < LyraVoices; ++k) {
    const float x = mx(14.5f + 32.02f * float(k)), w = 22 * s, env = live ? v.env[size_t(k)] : 0.f;
    const bool hers = pn <= LyHand2 && whose[k] == pn;
    if (env > .01f) box(x - w / 2 - 5, my(py0) - 5, w + 10, py1 - py0 + 5, mix(face, 0xffa53a, .25f + .75f * env));   // (its voice sounding)
    if (hers) box(x - w / 2 - 3, my(py0) - 3, w + 6, py1 - py0 + 3, accent);
    box(x - w / 2 - 1.5f, my(py0) - 1.5f, w + 3, py1 - py0 + 1.5f, 0x5a5a56);box(x - w / 2, my(py0), w, py1 - py0, pad);
    label(x, my(py0 + 1), std::to_string(k + 1), 11, bright);
    const float d0 = my(py0 + 24), d1 = my(py0 + 46);
    for (float dy : {d0, d1}) { dot(x, dy, 10, 0x6a6a6a);dot(x, dy, 9, 0xb4b4b4);dot(x - 2, dy - 2, 5, 0xd6d6d6); }
    const float skin = live ? v.skin[size_t(k)] : whose[k] >= 0 && whose[k] < LyraHands ? p.v[size_t(lyraHand(whose[k], LhPressure))] * .5f : 0.f;
    if (skin > .02f && whose[k] >= 0) {   // the finger across both discs, as wide as the skin on them
      const float r = 4 + 10 * std::min(1.f, skin);
      box(x - r, (d0 + d1) / 2 - 12, 2 * r, 24, lyraHandColour(whose[k]));dot(x, d0 + 4, r, lyraHandColour(whose[k]));dot(x, d1 - 4, r, lyraHandColour(whose[k]));
    }
  }
  // what goes in, at the right beside the face
  if (t.lyrIn != TinOff) text(mx(254) + 8, float(wy) + 8, float(wx + ww) - mx(254) - 12, "IN  " + granolaTestyInputName(e, t.lyrIn, false), 18, bright);
  (void)dim;
}
// CHOWN's colours: its pad cyan, apart from GRANOLA's amber (which marks what is selected); the other panels in quieter
// tints of what they shape.
constexpr uint32_t ChownPad = 0x2fc6ff;
uint32_t chownPanelColour(int panel) {
  static const uint32_t c[GranolaChownPanels] = {ChownPad, 0x8fd06c, 0xa596f0, 0xb4b4bc, 0xe0675a, 0xcfcf6a, 0x6f8fd0, 0x9ea6b6};
  return c[std::clamp(panel, 0, GranolaChownPanels - 1)];
}
// CHOWN's top: its one pad across the whole width, an XY field over its pitch grid (a line per entry, the notes the
// cursor plays lit). The cursor on a crosshair, rings for the notes sounding, HOLD lit when held, the stick's touch
// (SHIFT + the left stick) as a halo.
void drawChown(Canvas &c, const GranolaState &g, int sel, int wx, int wy, int ww, int wh) {
  const float S = c.w / 1024.f;
  auto X = [&](float n) { return int(n * S); };
  auto box = [&](float x, float y, float w, float h, uint32_t col) { c.rect(X(x), X(y), std::max(1, X(w)), std::max(1, X(h)), col); };
  auto frame = [&](float x, float y, float w, float h, float t, uint32_t col) { box(x, y, w, t, col); box(x, y + h - t, w, t, col); box(x, y, t, h, col); box(x + w - t, y, t, h, col); };
  auto text = [&](float x, float y, float w, const std::string &t, int size, uint32_t col) { c.textFit(X(x), X(y), X(w), t, X(float(size)), col); };
  constexpr uint32_t bright = 0xf6f1e7, ground = 0x050506, ink = 0x08080a;
  const auto &t = g.track[size_t(sel)];
  const auto &p = t.chw;
  const auto &v = g.chw[size_t(sel)];
  const bool live = t.playing && v.serial;
  const float posX = live ? v.pos[0] : p.v[CvPad1X], posY = live ? v.pos[1] : p.v[CvPad1Y];
  const int x0 = wx + 12, y0 = wy + 14, pw = ww - 24, ph = wh - 82;
  const uint32_t hue = ChownPad, deep = mix(ground, hue, .07f), faint = mix(ground, hue, .22f), mid = mix(ground, hue, .5f);
  const bool held = p.v[CvHold1] >= .5f, touched = g.chwTouch[size_t(sel)][0];
  const bool on = held || touched;
  box(x0, y0, pw, ph, deep);
  {   // the grid: an entry a line (a dense grid as a tint), the notes the cursor plays lit, its root brightest
    ChownPatch q = p;float grid[ChownGridMax];int topIndex = 0;
    chownGridBuild(q, grid, ChownGridMax, &topIndex);
    const int n = std::max(1, topIndex);
    const float step = float(pw - 8) / float(n);
    if (step >= 3) for (int i = 0; i < n; ++i) box(x0 + 4 + i * step, y0 + 6, 2, ph - 12, faint);
    else box(x0 + 4, y0 + 6, pw - 8, ph - 12, mix(deep, faint, .5f));
    const int b = int(posX * float(n)), st = std::clamp(int(p.v[CvStep]), 1, 9), voices = std::clamp(int(p.v[CvVoices]), 1, 8);
    for (int k = 0; k < voices; ++k) {
      const int i = b + k * st;
      if (i >= n) break;
      box(x0 + 4 + i * step + std::max(0.f, step / 2 - 2), y0 + 6, std::max(3.f, std::min(6.f, step)), ph - 12, k ? mid : hue);
    }
    text(x0 + 14, y0 + ph - 42, pw - 28, chownGridName(int(p.v[CvGrid])), 26, mid);
  }
  // the cursor on its crosshair: rings for the notes sounding, a halo while the stick touches it
  const float cx = x0 + posX * pw, cy = y0 + (1 - posY) * ph;
  box(x0 + 2, cy - 1, pw - 4, 2, on ? mid : faint);
  box(cx - 1, y0 + 2, 2, ph - 4, on ? mid : faint);
  const int notes = live ? std::min(8, int(v.notes[0])) : 0;
  for (int r = 0; r < notes; ++r) ring(c, X(cx), X(cy), X(26 + 9 * r), X(24 + 9 * r), r % 2 ? mid : hue);
  if (touched) ring(c, X(cx), X(cy), X(23), X(19), bright);
  disc(c, X(cx), X(cy), X(15), on ? hue : mid);
  disc(c, X(cx), X(cy), X(6), ground);
  frame(x0, y0, pw, ph, 3, on ? hue : faint);
  if (held) { box(x0 + pw - 114, y0 + 12, 100, 36, hue); text(x0 + pw - 106, y0 + 17, 84, "HOLD", 26, ink); }
}
void drawHolos(Canvas &c, const GranolaState &g, int sel, int wx, int wy, int ww, int wh) {
  drawHolosRack(c, g.track[size_t(sel)].hol, g.hol[size_t(sel)], g.holRow[size_t(sel)], g.holPanel[size_t(sel)], g.holCell[size_t(sel)], GranolaAccent, wx, wy, ww, wh);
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

  // THRIFTY's page: in GRANOLA's colours; a control locked, moved by an LFO (a wave) or by the right stick (a square)
  ThriftyLook thriftyLook{accent, 0xf2c230, bright, dim, panel, line, ink};
  thriftyLook.top = 104; thriftyLook.tall = 248; thriftyLook.low = 358; thriftyLook.high = 346; thriftyLook.playing = t.playing;
  thriftyLook.mark = [&](int k, float x, float y, float w, float) {
    const int d = granolaThriftyDestOfValue(k);
    if (t.locked(granolaLockOfCell(PlayThrifty, k))) padlock(c, X(x + w - 36), X(y + 8), X(24));
    if (d >= 0 && t.modulates(d)) for (int i = 0; i < 28; ++i) box(x + 12 + i, y + 14 + 5 * std::sin(i * .45f), 2, 3, bright);
    if (granolaStickMoves(t, d)) box(x + 46, y + 10, 9, 9, 0xe8e8e8);
  };
  // ---- track tabs: the number, big; a level bar beneath; the selected one filled.
  auto tabs = [&](int y) {
    if (e.hostSeat() >= 0) {   // a PARLIAMENT seat: its track alone, one band (its name, PLAY, its meter), no numbers
      const int x = 24, w = 976;
      box(x, y, w, 78, panel);
      box(x, y, 8, 78, accent);
      centre(x + 60, y + 14, w - 200, parliamentSeatName(e, e.hostSeat()), 44, t.filled() ? bright : dim);
      if (t.playing) for (int r = 0; r < 22; ++r) box(x + 24, y + 14 + r, 1 + (r < 11 ? r : 22 - r) * 1.2f, 1, accent);
      const float m = std::min(1.f, g.meter[size_t(sel)] * 1.4f);
      if (m > .01f) box(x + 16, y + 68, (w - 24) * m, 5, accent);
      if (const int o = t.octave) text(x + w - 80, y + 18, 72, (o > 0 ? "+" : "") + std::to_string(o), 36, accent);
      return;
    }
    for (int k = 0; k < g.tracks; ++k) {
      const int x = 24 + k * 164, w = 156;
      const bool on = k == sel && !g.plus, filled = g.track[size_t(k)].filled();
      box(x, y, w, 78, on ? accent : panel);
      centre(x, y + 8, w, std::to_string(k + 1), 48, on ? ink : filled ? bright : dim);
      // Playing: a small triangle in the corner.
      if (g.track[size_t(k)].playing) for (int r = 0; r < 22; ++r) box(x + 10, y + 14 + r, 1 + (r < 11 ? r : 22 - r) * 1.2f, 1, on ? ink : accent);
      float m = std::min(1.f, g.meter[size_t(k)] * 1.4f);
      if (m > .01f) box(x + 8, y + 68, (w - 16) * m, 5, on ? ink : accent);
      // OCTAVE moved: a small badge in the corner.
      if (const int o = g.track[size_t(k)].octave) text(x + w - 46, y + 8, 42, (o > 0 ? "+" : "") + std::to_string(o), 26, on ? ink : accent);
    }
    // the + after the last track shown: one track more (while there are fewer than six)
    if (g.tracks < GranolaTracks) {
      const int x = 24 + g.tracks * 164, w = 156;
      const bool on = g.plus;
      box(x, y, w, 78, on ? accent : panel);
      if (!on) frame(x, y, w, 78, 3, line);
      const int cx = x + w / 2, cy = y + 39;
      box(cx - 24, cy - 5, 48, 10, on ? ink : bright);
      box(cx - 5, cy - 24, 10, 48, on ? ink : bright);
    }
  };

  // ================= SNAPSHOTS and SESSIONS: a grid of numbered cells, as in LIFEBLOOD
  if (e.page == Page::GranolaSnapshots || e.page == Page::GranolaSessions) {
    const bool snapshots = e.page == Page::GranolaSnapshots;
    const int count = snapshots ? GranolaSnapshots : GranolaSessionSlots, rows = count / 8, slot = snapshots ? g.snapshotSlot : g.sessionSlot;
    const int active = snapshots ? g.activeSnapshot : g.activeSession;
    text(24, 24, 700, snapshots ? "SNAPSHOTS" : "SESSIONS", 52, accent);
    if (active >= 0) text(snapshots ? 760 : 620, 30, 240, std::to_string(active + 1), 44, bright);
    if (!snapshots) {   // + : a blank slate
      const int px = 882, py = 18, pw = 118, ph = 80;const bool pon = g.sessionNew;
      box(px, py, pw, ph, pon ? 0x4a3a1c : panel);
      box(px + pw / 2 - 5, py + 16, 10, ph - 32, pon ? bright : accent);
      box(px + pw / 2 - 24, py + ph / 2 - 5, 48, 10, pon ? bright : accent);
      if (pon) frame(px, py, pw, ph, 5, accent);
    }
    const int top = 112, cellW = 118, cellH = 76, gap = 4;
    for (int k = 0; k < count; ++k) {
      const int x = 24 + (k % 8) * (cellW + gap), y = top + (k / 8) * (cellH + gap);
      const bool full = snapshots ? g.stored[size_t(k)] : g.sessionState[size_t(k)] == 1, damaged = !snapshots && g.sessionState[size_t(k)] == 2;
      const bool on = k == slot && (snapshots || !g.sessionNew);
      box(x, y, cellW, cellH, full ? 0x4a3a1c : damaged ? 0x4a1c1c : panel);
      if (k == active) box(x, y + cellH - 8, cellW, 8, bright);
      if (on) frame(x, y, cellW, cellH, 5, accent);
      centre(x, y + cellH / 2 - 20, cellW, std::to_string(k + 1), 34, on ? bright : full ? 0xe6d2a8 : dim);
    }
    (void)rows;
    goto popups;
  }
  // ================= MIXER: a strip per track (a fader and its meter), the selected one framed
  if (e.page == Page::GranolaMixer) {
    text(24, 24, 700, "MIXER", 52, accent);
    for (int k = 0; k < g.tracks; ++k) {
      const auto &tr = g.track[size_t(k)];
      const int x = 24 + k * 164, w = 156;
      const bool on = k == sel;
      box(x, 100, w, 650, on ? 0x2a2214 : panel);
      box(x, 100, w, 6, on ? accent : tr.filled() ? 0x6a5428 : line);
      if (on) frame(x, 100, w, 650, 5, accent);
      centre(x, 114, w, std::to_string(k + 1), 52, on ? accent : tr.filled() ? bright : dim);
      if (tr.playing) for (int r = 0; r < 22; ++r) box(x + 12, 126 + r, 1 + (r < 11 ? r : 22 - r) * 1.2f, 1, accent);
      const float level = tr.value[GLevel];
      centre(x, 184, w, granolaParamValue(GLevel, level), 34, bright);
      // The fader: a recessed rail with ticks (the long one at unity), a handle and the meter beside.
      const int top = 256, rail = 460, fy = top + int((1 - level) * rail);
      box(x + 74, top, 8, rail, 0x050403);
      for (int tick = 0; tick <= 10; ++tick) box(x + 40, top + tick * rail / 10, 18, tick % 5 ? 1 : 2, line);
      box(x + 34, top + int(.25f * rail), 30, 3, dim);   // unity
      box(x + 48, fy - 12, 60, 24, on ? accent : 0xc9a050);
      box(x + 52, fy - 1, 52, 2, ink);
      const float m = std::min(1.f, g.meter[size_t(k)] * 1.4f);
      box(x + 122, top, 8, rail, line);
      if (m > .01f) box(x + 122, top + rail - int(m * rail), 8, int(m * rail), accent);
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
    // SPEAKERS: every output there is and the channel it plays (the same tab in every appliance)
    if (g.settingsTab == GtSpeakers) {
      float meters[SpeakerOutputs];for (int k = 0; k < SpeakerOutputs; ++k) meters[k] = speakerMeters()[size_t(k)].load(std::memory_order_relaxed);
      drawSpeakersTab(c, e.speakerMap, g.settingsField, accent, meters);
      goto popups;
    }
    const int fields = granolaSettingsFields(g.settingsTab), rowH = g.settingsTab == GtKey ? (fields > 2 ? 212 : 290) : fields > 6 ? 91 : 104;
    for (int f = 0; f < fields; ++f) {
      const int y = 112 + f * rowH;
      const bool on = g.settingsField == f;
      box(24, y, 976, rowH - 10, on ? 0x2a2214 : panel);
      if (on) frame(24, y, 976, rowH - 10, 5, accent);
      const std::string value = granolaSettingsValue(g, g.settingsTab, f);
      if (g.settingsTab == GtKey) {
        const bool tight = fields > 2;   // (ROOT, SCALE and TEMPO: three to a screen)
        text(60, y + (tight ? 14 : 20), 400, granolaSettingsFieldName(g.settingsTab, f), tight ? 34 : 40, on ? accent : dim);
        text(60, y + (tight ? 62 : 86), 900, value, tight ? (f ? 88 : 116) : f ? 96 : 140, on ? bright : dim);
        continue;
      }
      text(52, y + 26, 300, granolaSettingsFieldName(g.settingsTab, f), 40, on ? accent : dim);
      const float bar = granolaSettingsBar(g, g.settingsTab, f);
      if (bar < 0) { text(360, y + 13, 620, value, 60, on ? bright : dim); continue; }   // (ON / OFF, a PROFILE: a word, large)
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
    if (e.hostSeat() < 0) {   // (a PARLIAMENT seat: no track number)
      box(24, 14, 156, 78, accent);
      centre(24, 22, 156, std::to_string(sel + 1), 48, ink);
    }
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
    if (e.hostSeat() < 0) {   // (a PARLIAMENT seat: no track number)
      box(24, 14, 120, 78, accent);
      centre(24, 22, 120, std::to_string(sel + 1), 48, ink);
    }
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
      // Columns: the four LFOs (their shape, small, moving), then the right stick's (read-only: its click draws them, its
      // turn shown on top); rows: the destinations.
      const int nameW = 280, cx = 24 + nameW + 8, cw = 133, top = 150, rh = 40;
      constexpr uint32_t stickColour = 0xe8e8e8;
      for (int c = 0; c < GranolaLfos; ++c) {
        const auto &l = t.lfo[size_t(c)];
        const bool off = l.shape == GLfoOff, paused = t.lfoOff;
        const int x = cx + c * (cw + 4);
        box(x, 104, cw, 40, panel);
        text(x + 10, 110, 40, std::to_string(c + 1), 30, off || paused ? line : g.lfoColumn == c ? accent : bright);
        if (!off) { wave(l.shape, x + 44, 108, cw - 54, 32, paused ? line : 0x9a8a6a); if (!paused) box(x + cw - 12, 124 - now[size_t(c)] * 13 - 3, 8, 8, bright); }
      }
      { const int x = cx + GranolaLfos * (cw + 4), n = t.stickTargets();   // the stick: S, and its turn as a bar from the middle
        box(x, 104, cw, 40, panel);
        text(x + 10, 110, 40, "S", 30, n ? stickColour : line);
        const float bw = cw - 54.f, mid = x + 44 + bw / 2;
        box(x + 44, 122, bw, 4, line);
        if (n && t.stickTurn != 0) box(mid + std::min(0.f, t.stickTurn * bw / 2), 118, std::max(3.f, std::fabs(t.stickTurn) * bw / 2), 12, stickColour);
        box(mid - 1, 112, 2, 24, dim); }
      for (int r = 0; r < GranolaDests; ++r) {
        const int y = top + r * rh;
        const bool row = g.lfoRow == r, moving = t.modulates(r) || t.stick[size_t(r)];
        box(24, y, nameW, rh - 4, row ? 0x2a2214 : panel);
        text(36, y + 6, nameW - 24, t.holos && r <= GdTone ? std::to_string(r + 1) + " " + holosMacroName(t.hol, r) : std::string(granolaDestName(r, t.play())), 26, row ? accent : moving ? bright : dim);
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
        { const int x = cx + GranolaLfos * (cw + 4), a = t.stick[size_t(r)];   // the stick's cell
          box(x, y, cw, rh - 4, panel);
          const float bw = cw - 70.f, mid = x + 8 + bw / 2;
          box(x + 8, y + 15, bw, 6, line);
          if (a) box(mid + std::min(0.f, a / 100.f * bw / 2), y + 11, std::max(4.f, std::fabs(a / 100.f) * bw / 2), 14, stickColour);
          box(mid - 1, y + 7, 2, 22, dim);
          if (a) text(x + cw - 58, y + 8, 56, (a > 0 ? "+" : "") + std::to_string(a), 22, stickColour); }
      }
    }
    goto popups;
  }
  // ================= TRACK SETTINGS
  if (e.page == Page::GranolaSettings) {
    tabs(14);
    auto percent = [](float v) { return std::to_string(int(std::lround(v * 100))) + "%"; };
    // The tabs (SHIFT + F1 / F2), under the tracks'.
    const int shownTabs = granolaHasTab(t, TtParents) ? int(GranolaTrackTabs) : int(TtParents);   // (PARENTS, the last, is CORPUS's)
    const int tab = granolaSettingTab(g.setting), tabW = 976 / shownTabs;
    for (int k = 0; k < shownTabs; ++k) {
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
      text(52, y + 22, 300, r >= GsPartA && r <= GsPartC ? corpusRoleName(t.heard ? t.heardRecipe : t.syn.recipe, r - GsPartA) : t.humus && r == GsTape ? "SAMPLE 1" : t.humus && r == GsInputA ? "INPUT 1" : t.humus && r == GsInputB ? "INPUT 2" : r == GsSample && (t.humus || t.lilliput || t.weasel || t.holos || t.atom || t.chown || t.testy || t.circuits || t.garden || t.audrey || t.lyra || t.knossos || t.luna || t.thrifty || t.metalbox() || t.corpus()) ? "RECIPE" : r == GsTape && (t.testy || t.circuits || t.garden || t.audrey || t.lyra) ? "SAMPLE" : r == GsInputA && (t.garden || t.audrey || t.lyra) ? "INPUT" : r == GsSample && t.synth ? "SYNTH" : granolaSettingName(r), 40, on ? accent : filterOff ? line : dim);
      std::string value;
      switch (r) {
      case GsSource: value = granolaSourceName(granolaSourceOf(t)); break;
      case GsFamily: value = granolaVaultFamily(t.syn); break;
      case GsTape: case GsTape2: {   // the sample WEASEL's REELS read (its name from the file's); HUMUS's loopers' two
        const std::string &path = r == GsTape2 ? t.path2 : t.path;
        auto n = path.substr(path.find_last_of('/') + 1);n = n.substr(0, n.find_last_of('.'));
        for (auto &ch : n) ch = char(std::toupper((unsigned char)ch));
        value = path.empty() ? "NONE" : n;
        break;
      }
      case GsInputA: value = t.humus ? granolaHumusInputName(e, t.humA, false) : t.lyra ? granolaTestyInputName(e, t.lyrIn, false) : t.audrey ? granolaTestyInputName(e, t.audIn, false) : t.garden ? granolaTestyInputName(e, t.gdnIn, false) : t.circuits ? granolaCircuitsInputName(e, t.crcA, false) : granolaTestyInputName(e, t.tstA, false); break;
      case GsInputB: value = t.humus ? granolaHumusInputName(e, t.humB, true) : t.circuits ? granolaCircuitsInputName(e, t.crcB, true) : granolaTestyInputName(e, t.tstB, true); break;
      case GsMode: value = t.laying() ? "BRICKLAYER" : t.fleeing() ? "FUGITIVE" : t.bouncing() ? "BALLSY" : t.mangling() ? "MANGLER" : "GRAINS"; break;
      case GsEngine: value = granolaEngineName(granolaEngineOf(t.syn)); break;
      case GsSample: value = t.thrifty || t.luna || t.knossos || t.humus || t.lilliput || t.weasel || t.holos || t.atom || t.chown || t.testy || t.circuits || t.garden || t.audrey || t.lyra ? t.name : t.synth ? granolaSynthRecipeName(t.syn) : t.name.empty() ? "EMPTY" : t.name; break;
      case GsTune: value = (t.tune > 0 ? "+" : "") + std::to_string(t.tune); break;
      case GsFine: value = (t.fine > 0 ? "+" : "") + std::to_string(t.fine); break;
      case GsLevel: value = granolaParamValue(GLevel, t.value[GLevel]); break;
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
      case GsOut: value = trackOutName(t.out); break;
      case GsCurate: value = t.syn.curate ? "ON" : "OFF"; break;
      }
      if (r == GsCreature) {   // the brood: three squares, the one that plays lit
        for (int k = 0; k < CorpusBrood; ++k) { const bool here = k == t.syn.wish.pick;box(360 + k * 104, y + 15, 92, 60, here ? (on ? accent : dim) : line);centre(360 + k * 104, y + 22, 92, std::to_string(k + 1), 40, here ? ink : dim); }
        continue;
      }
      if (r >= GsPartA && r <= GsPartC) {   // a part: the sample it came from, and its lock
        const bool locked = t.syn.partLocks >> (r - GsPartA) & 1;const uint32_t lockColour = locked ? accent : line;
        text(360, y + 18, 480, t.parents[size_t(r - GsPartA)].empty() ? "-" : t.parents[size_t(r - GsPartA)], 48, on ? bright : dim);
        const int lx = 892;   // a padlock, its shackle lifted when it is open
        box(lx, y + 42, 56, 34, lockColour);
        box(lx + 8, y + (locked ? 18 : 10), 7, locked ? 26 : 20, lockColour);box(lx + 41, y + (locked ? 18 : 10), 7, locked ? 26 : 34, lockColour);box(lx + 8, y + (locked ? 14 : 6), 40, 7, lockColour);
        continue;
      }
      if (r == GsOut) { drawTrackOut(c, t.out, e.speakerMap.present, 360, y + 16, 58); continue; }   // OUT: its channels in their colours
      if (r == GsSource || r == GsEngine || r == GsFamily || r == GsSample || r == GsTape || r == GsTape2 || r == GsInputA || r == GsInputB || r == GsMode || r == GsCurate || r == GsTune || r == GsFine || r == GsFilter) {
        const bool breeding = r == GsSample && t.corpus() && !g.corpus.barren && (g.corpus.waiting >> sel & 1);   // (CORPUS: the creature on its way)
        text(360, y + 18, breeding ? 400 : 620, value, 48, on ? bright : filterOff ? line : dim);
        if (breeding) { centre(770, y + 12, 220, "BREEDING", 34, accent);box(780, y + 60, 200, 14, line);box(780, y + 60, std::max(6, 2 * std::min<int>(100, g.corpus.progress[size_t(sel)])), 14, accent); }
      }
      else {   // a bar, and its number
        const float v = r == GsLevel ? t.value[GLevel] : r == GsPan ? (t.pan + 1) / 2 : r == GsWidth ? t.width : r == GsRing ? t.ring : r == GsCutoff ? t.cutoff : r == GsResonance ? t.resonance : r == GsDelay ? t.delay : r == GsMinLoop ? float(t.minLoop) / (GranolaMinLoopSteps - 1)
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
    // (KNOSSOS, AUDREY: the instrument's panel is the page, Face high and the screen wide; the strip beneath tells the control chosen)
    constexpr int Face = 596;
    const bool whole = t.knossos || t.audrey || t.luna || t.thrifty;
    const int wx = 24, wy = 104, ww = 976, wh = whole ? 660 : 340;
    box(wx, wy, ww, wh, panel);
    const auto &live = g.live[size_t(sel)];
    const float head = g.head[size_t(sel)];
    if (t.laying()) drawBricks(c, g, sel, wx, wy, ww, wh);
    else if (t.fleeing()) drawFugitive(c, g, sel, wx, wy, ww, wh);
    else if (t.bouncing()) drawBallsy(c, g, sel, wx, wy, ww, wh);
    else if (t.humus) drawHumus(c, e, g, sel, wx, wy, ww, wh);   // (its recipe's name in its title)
    else if (t.thrifty) {
      const int q = std::min<int>(g.thrSection[size_t(sel)], ThriftySections - 1);
      thriftyPanel(c, t.thr, g.thrView[size_t(sel)], q, g.thrCell[size_t(sel)][size_t(q)], thriftyLook);
      centre(wx + 80, wy + wh - 46, ww - 440, t.name, 30, dim);   // (the recipe's name, between PLAY and LB)
    }
    else if (t.luna) granolaLunaPanel(c, e, *e.granola, sel, wy, Face);
    else if (t.knossos) drawKnossos(c, *e.granola, sel, wy, Face);   // (its recipe's name along the bottom)
    else if (t.lyra) drawLyra(c, e, g, sel, wx, wy, ww, wh);   // (its recipe's name beneath the logo)
    else if (t.audrey) drawAudrey(c, e, g, sel, 0, wy, 1024, Face);   // (likewise)
    else if (t.garden) {
      drawGarden(c, e, g, sel, wx, wy, ww, wh);
      centre(wx + 80, wy + wh - 42, ww - 360, t.name, 30, dim);   // (the recipe's name, between PLAY and LB)
    }
    else if (t.circuits) {
      drawCircuits(c, e, g, sel, wx, wy, ww, wh);
      centre(wx + 80, wy + wh - 42, ww - 360, t.name, 30, dim);   // (the recipe's name, between PLAY and LB)
    }
    else if (t.testy) {
      drawTesty(c, e, g, sel, wx, wy, ww);
      centre(wx + 80, wy + wh - 50, ww - 360, t.name, 30, dim);   // (the recipe's name, between PLAY and LB)
    }
    else if (t.chown) {
      drawChown(c, g, sel, wx, wy, ww, wh);
      centre(wx + 80, wy + wh - 50, ww - 360, t.name, 30, dim);   // (the recipe's name, between PLAY and LB)
    }
    else if (t.atom) {
      drawAtom(c, g, sel, wx, wy, ww, wh);
      centre(wx + 80, wy + wh - 50, ww - 360, t.name, 30, dim);   // (the recipe's name, between PLAY and LB)
    }
    else if (t.holos) {
      drawHolos(c, g, sel, wx, wy, ww, wh - 58);
      centre(wx + 80, wy + wh - 50, ww - 360, t.name, 30, dim);   // (the recipe's name, between PLAY and LB)
    }
    else if (t.weasel) {
      drawWeasel(c, g, sel, wx, wy, ww, wh);
      centre(wx + 80, wy + wh - 50, ww - 360, t.name, 30, dim);   // (the recipe's name, between PLAY and LB)
    }
    else if (t.lilliput) drawLilliput(c, g, sel, wx, wy, ww, wh);
    else if (t.peaks.empty()) {
      box(wx + 40, wy + wh / 2 - 2, ww - 80, 4, line);
      const bool busy = t.synth || g.loading;
      if (!t.corpus()) centre(wx, wy + wh / 2 - 90, ww, t.synth ? "RENDERING" : g.loading ? "LOADING" : "EMPTY", 56, busy ? accent : dim);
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
    if ((t.bouncing() || t.fleeing() || t.laying()) && g.rendering && !t.corpus() && t.peaks.empty()) centre(wx + 400, wy + wh / 2 - 30, ww - 400, "RENDERING", 48, accent);
    if (t.corpus() && (g.corpus.waiting >> sel & 1 || t.peaks.empty())) {   // CORPUS: a creature on its way, over whatever plays meanwhile, and how far it has come
      const int bw = 600, bh = 164, bx = wx + (ww - bw) / 2, by = wy + (wh - bh) / 2;
      box(bx, by, bw, bh, 0x14110b);frame(bx, by, bw, bh, 5, accent);
      if (g.corpus.barren) centre(bx, by + 50, bw, "NO SAMPLES", 60, bright);
      else {
        centre(bx, by + 22, bw, "BREEDING", 64, bright);
        const int full = bw - 60;box(bx + 30, by + 110, full, 26, line);
        box(bx + 30, by + 110, std::max(10, full * std::min<int>(100, g.corpus.progress[size_t(sel)]) / 100), 26, accent);
      }
    }
    if (t.thrifty) {}   // (its controls are their own strip)
    else if (t.luna) {   // LUNA's strip: the control chosen; with a cable in hand the socket it goes to and the output it is over
      const bool hand = g.lunCable >= 0;const int ce = hand ? g.lunCable : std::clamp(int(g.lunAt[size_t(sel)]), 0, granolaLunaCells() - 1), dest = granolaLunaDestOfValue(ce);const float bv = hand ? -1.f : granolaLunaBar(t, ce);
      text(84, 714, 290, granolaLunaCellName(ce), 30, accent);
      if (t.locked(granolaLockOfCell(PlayLuna, ce))) padlock(c, X(752), X(712), X(34));
      if (dest >= 0 && t.modulates(dest)) for (int k = 0; k < 28; ++k) box(350 + k, 748 + 5 * std::sin(k * .45f), 2, 3, bright);
      text(392, bv >= 0 ? 708 : 714, 336, hand ? granolaLunaOutName(g.lunCableAt) : granolaLunaCellText(t, ce), 34, hand ? accent : bright);
      if (bv >= 0) { box(392, 754, 336, 6, line);box(392, 754, std::max(4.f, bv * 336), 6, accent); }
    } else if (whole) {   // the strip: the control chosen, where it stands, a wave where an LFO moves it
      const int ce = t.knossos ? knossosChosen(g, sel) : audreyChosen(g, sel), dest = t.knossos ? granolaKnossosDestOfValue(ce) : granolaAudreyDestOfValue(ce);
      const bool knob = t.knossos ? ce < KnossosKnobs : audreySteps(ce) == 0;
      text(84, 714, 260, t.knossos ? knossosCellName(ce) : audreyValueName(ce), 32, accent);
      if (t.locked(granolaLockOfCell(t.play(), ce))) padlock(c, X(752), X(712), X(34));
      if (dest >= 0 && t.modulates(dest)) for (int k = 0; k < 28; ++k) box(350 + k, 732 + 7 * std::sin(k * .45f), 2, 3, bright);
      text(392, knob ? 708 : 714, 336, t.knossos ? knossosCellText(t.kno, ce) : audreyValueText(t.aud, ce), 34, bright);
      if (knob) {
        const float bv = t.knossos ? knossosBar(t.kno, ce) : audreyBar(t.aud, ce);
        box(392, 754, 336, 6, line);
        if (t.knossos && knossosCentred(ce)) { box(392 + 168 + std::min(0.f, (bv - .5f) * 336), 754, std::max(4.f, std::fabs(bv - .5f) * 336), 6, accent);box(392 + 167, 752, 2, 10, dim); }
        else box(392, 754, std::max(4.f, bv * 336), 6, accent);
      }
    }
    // Playing: a triangle; stopped: a square (bottom-left of the waveform).
    if (t.playing) for (int r = 0; r < 36; ++r) box(wx + 18, wy + wh - 54 + r, 2 + (r < 18 ? r : 36 - r) * 1.3f, 1, accent);
    else box(wx + 18, wy + wh - 52, 30, 30, dim);
    if (!t.lilliput && !t.weasel && !t.holos && !t.atom && !t.chown && !t.testy && !t.circuits && !t.garden && !t.audrey && !t.lyra && !t.humus && !t.knossos && !t.luna && !t.thrifty) {   // (LILLIPUT plays in no key; WEASEL's tiles, HOLOS's rack and ATOMSMASH's rings fill the top)
      const std::string key = std::string(granolaRootName(g.root)) + " " + scaleName(g.scale);
      text(wx + ww - 16 - int(key.size()) * 28 * 24 / 32, wy + 10, 420, key, 28, g.keySet ? dim : line);
    }
    if (g.lifeblood) { box(wx + ww - 128, wy + wh - 50, 112, 36, 0x3fd9d0); centre(wx + ww - 128, wy + wh - 48, 112, "LB", 30, ink); }
    if (g.perf) {   // PERFORMANCE: beside LB (in its place without it), what changes now is undone by B held
      const int px = wx + ww - (g.lifeblood ? 128 + 136 : 144);
      box(px, wy + wh - 50, 128, 36, 0xf2785c); centre(px, wy + wh - 48, 128, "PERF", 30, ink);
    }
    if (g.loading && !t.peaks.empty()) centre(wx, wy + wh / 2 - 40, ww, "LOADING", 56, accent);

    // A parameter's cell: its ground, bluish with a padlock when it is locked (LOCKS); a small quiet one when only its SHIFT second is.
    int besides = 24;   // what the cell's value leaves free: more beside a padlock
    auto cellBox = [&](int x, int y, int w, int h, bool here, int lock, int second = -1) {
      const bool locked = t.locked(lock);
      besides = locked ? 58 : 24;
      box(x, y, w, h, locked ? here ? 0x1c3a50 : 0x10283a : here ? 0x2a2214 : panel);
      if (locked) padlock(c, X(x + w - 38), X(y + h - 42), X(26));
      else if (t.locked(second)) padlock(c, X(x + w - 28), X(y + h - 32), X(16), 0x5a8098);
    };
    // ---- LILLIPUT: the selected channel's ten cells, its colour along their tops; a bright tick where the sound has
    // the value now (its motion, the LFOs, the trim), a wave by the name where an LFO moves it
    if (!popup && t.lilliput) {
      const int ch = g.lilChannel[size_t(sel)];
      const auto &q = t.lil.ch[ch], &now = g.lil[size_t(sel)].now[size_t(ch)];
      for (int cell = 0; cell < GranolaLilCells; ++cell) {
        const int x = 24 + (cell % 5) * 198, y = 462 + (cell / 5) * 148, w = 188, h = 138;
        const bool here = g.lilCell == cell;
        cellBox(x, y, w, h, here, granolaLockOfLil(ch, cell));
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
        if (t.modulates(granolaLilDestOfCell(cell))) for (int i = 0; i < 28; ++i) box(x + w - 46 + i, y + 28 + 7 * std::sin(i * .45f), 2, 3, bright); if (granolaStickMoves(t, granolaLilDestOfCell(cell))) box(x + w - 62, y + 24, 9, 9, 0xe8e8e8);   // (the right stick: a white mark)
        text(x + 12, y + 96, w - besides, value, 28, here ? bright : dim);
      }
    }
    // ---- WEASEL: the chosen module's cells (its colour along their tops), a wave by the name where an LFO moves it;
    // in the PATCH, the chosen source (large, in its module's colour) and its twelve destinations, each its amount
    if (!popup && t.weasel && !g.wslPatch) {
      const int m = std::clamp(int(g.wslModule[size_t(sel)]), 0, WSL_MODULES - 1);
      int list[16];const int count = wsl_module_params(m, list);
      const int at = std::clamp(int(g.wslCell[size_t(m)]), 0, std::max(0, count - 1));
      for (int i = 0; i < count && i < 10; ++i) {
        const int pr = list[i];
        const int x = 24 + (i % 5) * 198, y = 462 + (i / 5) * 148, w = 188, h = 138;
        const bool here = at == i;
        cellBox(x, y, w, h, here, granolaLockOfCell(PlayWeasel, pr));
        box(x, y, w, 6, granolaWslColour(m));
        if (here) { box(x, y + h - 5, w, 5, accent); box(x, y, 5, h, accent); box(x + w - 5, y, 5, h, accent); }
        text(x + 12, y + 12, w - 24, wsl_param_name(pr), 28, here ? accent : dim);
        const std::string value = granolaWslValue(t.wsl, pr);
        if (t.modulates(granolaWslDestOfParam(pr))) for (int k = 0; k < 28; ++k) box(x + w - 46 + k, y + 28 + 7 * std::sin(k * .45f), 2, 3, bright); if (granolaStickMoves(t, granolaWslDestOfParam(pr))) box(x + w - 62, y + 24, 9, 9, 0xe8e8e8);   // (the right stick: a white mark)
        if (wsl_param_steps(pr) && !wsl_param_centred(pr)) { text(x + 12, y + 60, w - 24, value, 40, here ? bright : 0xc8b48a); continue; }
        const int bx = x + 12, by = y + 64, bw = w - 24, bh = 22;
        const float vv = granolaWslBar(t.wsl, pr);
        box(bx, by, bw, bh, line);
        if (wsl_param_centred(pr)) { box(bx + bw / 2 + std::min(0.f, (vv - .5f) * bw), by, std::max(4.f, std::fabs(vv - .5f) * bw), bh, here ? accent : 0x9a8a6a); box(bx + bw / 2 - 1, by - 6, 3, bh + 12, dim); }
        else box(bx, by, std::max(4.f, vv * bw), bh, here ? accent : 0x9a8a6a);
        text(x + 12, y + 96, w - besides, value, 28, here ? bright : dim);
      }
    }
    if (!popup && t.weasel && g.wslPatch) {
      const int src = std::clamp(g.wslSrc, 0, WSL_NSRC - 1), dsel = std::clamp(g.wslDst, 0, WSL_NDST - 1);
      const uint32_t col = granolaWslColour(wsl_src_module(src));
      box(24, 462, 976, 58, panel);
      box(24, 462, 10, 58, col);
      text(48, 468, 560, wsl_src_name(src), 44, col);
      for (int k = 0; k < WSL_NSRC; ++k) box(640 + k * 34, 480, 24, 24, k == src ? col : line);   // which of the ten
      for (int d = 0; d < WSL_NDST; ++d) {
        const int x = 24 + (d % 6) * 164, y = 530 + (d / 6) * 112, w = 156, h = 104;
        const bool here = d == dsel;
        const int amt = t.wsl.pin[src][d];
        cellBox(x, y, w, h, here, granolaLockOfPin(src, d));
        box(x, y, w, 5, granolaWslColour(wsl_dst_module(d)));
        if (here) { box(x, y + h - 5, w, 5, accent); box(x, y, 5, h, accent); box(x + w - 5, y, 5, h, accent); }
        text(x + 10, y + 12, w - 20, wsl_dst_name(d), 24, here ? accent : amt ? bright : dim);
        const int bx = x + 10, by = y + 48, bw = w - 20, bh = 18;
        box(bx, by, bw, bh, line);
        if (amt) box(bx + bw / 2 + std::min(0, amt * bw / 200), by, std::max(4, std::abs(amt) * bw / 200), bh, here ? accent : col);
        box(bx + bw / 2 - 1, by - 5, 3, bh + 10, dim);
        text(x + 10, y + 74, w - 20, amt ? (amt > 0 ? "+" : "") + std::to_string(amt) : "OFF", 24, here ? bright : amt ? 0xc8b48a : 0x4a4438);
      }
    }
    // ---- the parameters: two rows of five bars
    // ---- HOLOS: the chosen module's knobs as cells (its plate's colour along their tops; a bright tick where the sound
    // has the knob now; a wave by the name where a macro the LFOs move reaches it). MACROS: the nine, each the knob it
    // moves. SCOPE: the patch in a line, its pieces in signal order.
    if (!popup && t.holos) {
      const auto &h = t.hol;const auto &hv = g.hol[size_t(sel)];
      const int panelSel = g.holPanel[size_t(sel)];
      auto plateCol = [&](int kind) { const uint32_t c0 = holosColour(kind); return holLight(c0) ? c0 : mix(c0, 0xd8d6d0, .45f); };
      if (panelSel == HolosPanelScope) {
        std::string line = std::string(h.unit[HuVoice].kind == HkEngine ? granolaSynthEngineName(h.unit[HuVoice].sub) : holosKindName(h.unit[HuVoice].kind));
        if (h.unit[HuPartner].kind != HkNone) line += " X " + std::string(holosKindName(h.unit[HuPartner].kind));
        std::string fx;
        for (int u = HuStageA; u <= HuStageC; ++u) if (h.unit[size_t(u)].kind != HkNone) {
          const bool join = (h.layout == HlFeedback || h.layout == HlSplit) && u == HuStageB;
          fx += (fx.empty() ? "" : join ? (h.layout == HlFeedback ? " <> " : " | ") : " > ") + std::string(holosKindName(h.unit[size_t(u)].kind, h.unit[size_t(u)].sub));
        }
        static const char *layouts[] = {"CHAIN", "CROSSED", "FEEDBACK", "SPLIT"};
        box(24, 462, 976, 286, panel);
        text(48, 480, 920, line, 48, bright);
        text(48, 560, 920, fx.empty() ? "-" : fx, 40, 0xc8b48a);
        text(48, 650, 920, layouts[std::clamp(int(h.layout), 0, 3)], 40, dim);
      } else if (panelSel == HolosPanelMacros) {
        for (int i = 0; i < HolosMacros; ++i) {
          const int x = 24 + (i % 5) * 198, y = 462 + (i / 5) * 148, w = 188, hh = 138;
          const auto &r = h.macro[size_t(i)];
          const bool moving = t.modulates(GdPosition + i) || granolaStickMoves(t, GdPosition + i);
          box(x, y, w, hh, panel);
          box(x, y, w, 6, r.unit >= 0 ? GranolaAccent : line);
          text(x + 12, y + 12, 40, std::to_string(i + 1), 40, moving ? accent : dim);
          if (r.unit < 0) continue;
          const auto &m = h.unit[size_t(r.unit)];
          text(x + 12, y + 60, w - 24, holosParamName(m, r.param), 28, moving ? bright : 0xc8b48a);
          text(x + 12, y + 96, w - besides, m.kind == HkEngine ? granolaSynthEngineName(m.sub) : holosKindName(m.kind, m.sub), 24, dim);
          const float lo = r.lo / float(HolosPMax), hi = r.hi / float(HolosPMax);
          box(x + 60, y + 30, w - 76, 8, line); box(x + 60 + std::min(lo, hi) * (w - 76), y + 26, std::max(4.f, std::fabs(hi - lo) * (w - 76)), 16, moving ? accent : 0x9a8a6a);
          if (moving) box(x + 60 + (lo + (hi - lo) * (.5f + hv.macro[size_t(i)] * .5f)) * (w - 76) - 3, y + 20, 6, 28, bright);
        }
      } else if (panelSel < HolosUnits) {
        const auto &m = h.unit[size_t(panelSel)];
        int shown[16];const int count = holosShown(m, shown);
        const int at = std::clamp(int(g.holCell[size_t(sel)][size_t(panelSel)]), 0, std::max(0, count - 1));
        for (int i = 0; i < count && i < 10; ++i) {
          const int pr = shown[i];
          const int x = 24 + (i % 5) * 198, y = 462 + (i / 5) * 148, w = 188, hh = 138;
          const bool here = at == i;
          cellBox(x, y, w, hh, here, granolaLockOfHolos(panelSel, pr));
          box(x, y, w, 6, holosIsMod(m.kind) && pr == HolosTargetParam ? holLead(panelSel - HuMod1 + 1) : plateCol(m.kind));
          if (here) { box(x, y + hh - 5, w, 5, accent); box(x, y, 5, hh, accent); box(x + w - 5, y, 5, hh, accent); }
          text(x + 12, y + 12, w - 24, holosParamName(m, pr), 28, here ? accent : dim);
          if (t.modulates(granolaHolosDestOfParam(h, panelSel, pr))) for (int k = 0; k < 28; ++k) box(x + w - 46 + k, y + 28 + 7 * std::sin(k * .45f), 2, 3, bright); if (granolaStickMoves(t, granolaHolosDestOfParam(h, panelSel, pr))) box(x + w - 62, y + 24, 9, 9, 0xe8e8e8);   // (the right stick: a white mark)
          const std::string value = granolaHolosValue(h, panelSel, pr);
          const int steps = holosParamSteps(m, pr);
          if ((steps && !holosParamCentred(m, pr)) || (holosIsMod(m.kind) && pr == HolosTargetParam)) { text(x + 12, y + 56, w - 24, value, holosIsMod(m.kind) && pr == HolosTargetParam ? 28 : 40, here ? bright : 0xc8b48a); continue; }
          const int bx = x + 12, by = y + 64, bw = w - 24, bh = 22;
          const float vv = holosBar(m, pr), vn = hv.serial && pr < HolosValues ? hv.knob[size_t(panelSel)][size_t(pr)] : vv;
          box(bx, by, bw, bh, line);
          if (holosParamCentred(m, pr)) { box(bx + bw / 2 + std::min(0.f, (vv - .5f) * bw), by, std::max(4.f, std::fabs(vv - .5f) * bw), bh, here ? accent : 0x9a8a6a); box(bx + bw / 2 - 1, by - 6, 3, bh + 12, dim); }
          else box(bx, by, std::max(4.f, vv * bw), bh, here ? accent : 0x9a8a6a);
          if (std::fabs(vn - vv) > .01f) box(bx + vn * bw - 3, by - 8, 6, bh + 16, bright);
          text(x + 12, y + 96, w - besides, value, 28, here ? bright : dim);
        }
      }
    }
    // ---- ATOMSMASH: the panel's cells (its colour along their tops; the panel's name and the others' marks above the
    // first); an envelope's cell its shape with the change point marked, a choice its word, a count its number
    if (!popup && t.atom) {
      const int pn = std::clamp(int(g.atomPanel[size_t(sel)]), 0, GranolaAtomPanels - 1);
      int list[10];const int count = granolaAtomCells(pn, list);
      const int at = std::clamp(int(g.atomCell[size_t(sel)][size_t(pn)]), 0, count - 1), perRow = count / 2;
      const int cw = (976 - (perRow - 1) * 10) / perRow;
      for (int i = 0; i < count; ++i) {
        const int ce = list[i];
        const int x = 24 + (i % perRow) * (cw + 10), y = 462 + (i / perRow) * 148, w = cw, h = 138;
        const bool here = at == i;
        cellBox(x, y, w, h, here, granolaLockOfCell(PlayAtom, ce));
        const bool env = ce >= GranolaAtomEnv && ce < GranolaAtomOption;
        box(x, y, w, 6, env ? atomEnvColour(ce - GranolaAtomEnv) : atomPanelColour(pn));
        if (here) frame(x, y, w, h, 5, accent);
        text(x + 12, y + 12, w - 24, granolaAtomCellName(ce), 28, here ? accent : dim);
        if (t.modulates(granolaAtomDestOfCell(ce))) for (int k = 0; k < 28; ++k) box(x + w - 46 + k, y + 28 + 7 * std::sin(k * .45f), 2, 3, bright); if (granolaStickMoves(t, granolaAtomDestOfCell(ce))) box(x + w - 62, y + 24, 9, 9, 0xe8e8e8);   // (the right stick: a white mark)
        if (env) {   // its shape, and where it changes
          const int e = ce - GranolaAtomEnv, sh = t.atm.v[size_t(AvGateShape + 2 * e)];
          const float cp = t.atm.v[size_t(AvGateAt + 2 * e)] / 127.f;
          const int gx = x + 14, gy = y + 52, gw = w - 28, gh = 70;
          float px = 0, py = 0;
          for (int k = 0; k <= 40; ++k) {
            const float q = float(k) / 40, yv = atomShape(sh, cp, std::min(q, .999f)), sx = float(gx) + q * float(gw), sy = float(gy + gh) - yv * float(gh);
            if (k) thick(c, px * scale, py * scale, sx * scale, sy * scale, 3 * scale, here ? accent : atomEnvColour(e));
            px = sx; py = sy;
          }
          box(gx + cp * gw - 2, gy - 6, 4, gh + 10, here ? bright : dim);
          continue;
        }
        const std::string value = granolaAtomCellText(t.atm, ce);
        const bool choice = ce >= GranolaAtomOption || atomSteps(ce) > 0;
        const bool count = ce == AvBeats || ce == AvSteps || ce == AvPulses || ce == AvOver || ce == AvOverPulses;
        if (choice || count) { text(x + 12, y + 56, w - 24, value, count ? 56 : 40, here ? bright : 0xc8b48a); continue; }
        const int bx = x + 12, by = y + 64, bw = w - 24, bh = 22;
        const float vv = granolaAtomCellBar(t.atm, ce);
        box(bx, by, bw, bh, line);
        if (atomCentred(ce)) { box(bx + bw / 2 + std::min(0.f, (vv - .5f) * bw), by, std::max(4.f, std::fabs(vv - .5f) * bw), bh, here ? accent : 0x9a8a6a); box(bx + bw / 2 - 1, by - 6, 3, bh + 12, dim); }
        else box(bx, by, std::max(4.f, vv * bw), bh, here ? accent : 0x9a8a6a);
        text(x + 12, y + 96, w - besides, value, 28, here ? bright : dim);
      }
      // the four panels, as marks along the bottom edge (the one shown lit, in its colour)
      for (int k = 0; k < GranolaAtomPanels; ++k) box(24 + k * 247, 752, 235, 8, k == pn ? atomPanelColour(k) : line);
    }
    // ---- CIRCUITS: the panel's cells (its colour along their tops, a finger's its hand's; the panels as marks along the bottom edge)
    if (!popup && t.circuits) {
      const int pn = std::clamp(int(g.crcPanel[size_t(sel)]), 0, GranolaCircuitsPanels - 1);
      int list[10];const int count = granolaCircuitsCells(pn, list);
      const int at = std::clamp(int(g.crcCell[size_t(sel)][size_t(pn)]), 0, count - 1), perRow = (count + 1) / 2;
      const int cw = (976 - (perRow - 1) * 10) / perRow;
      for (int i = 0; i < count; ++i) {
        const int ce = list[i];
        const int x = 24 + (i % perRow) * (cw + 10), y = 462 + (i / perRow) * 148, w = cw, h = 138;
        const bool here = at == i, lifted = pn <= CrnPressure && t.crc.plate(i) < 0;
        cellBox(x, y, w, h, here, granolaLockOfCell(PlayCircuits, ce));
        box(x, y, w, 6, pn <= CrnPressure ? circuitsHandColour(i) : circuitsPanelColour(pn));
        if (here) frame(x, y, w, h, 5, accent);
        text(x + 12, y + 12, w - 24, circuitsValueName(ce), 28, here ? accent : dim);
        if (t.modulates(granolaCircuitsDestOfValue(ce))) for (int k = 0; k < 28; ++k) box(x + w - 46 + k, y + 28 + 7 * std::sin(k * .45f), 2, 3, bright); if (granolaStickMoves(t, granolaCircuitsDestOfValue(ce))) box(x + w - 62, y + 24, 9, 9, 0xe8e8e8);   // (the right stick: a white mark)
        const std::string value = circuitsValueText(t.crc, ce);
        if (circuitsSteps(ce)) { text(x + 12, y + 56, w - 24, value, 40, lifted ? line : here ? bright : 0xc8b48a); continue; }
        const int bx = x + 12, by = y + 64, bw = w - 24, bh = 22;
        box(bx, by, bw, bh, line);
        box(bx, by, std::max(4.f, circuitsBar(t.crc, ce) * bw), bh, lifted ? 0x3a3428 : here ? accent : 0x9a8a6a);
        text(x + 12, y + 96, w - besides, value, 28, here ? bright : dim);
      }
      const int mw = 976 / GranolaCircuitsPanels;
      for (int k = 0; k < GranolaCircuitsPanels; ++k) box(24 + k * mw, 752, mw - 10, 8, k == pn ? circuitsPanelColour(k) : line);
    }
    // ---- LYRA: the panel's cells (its colour along their tops; the panels as marks along the bottom edge)
    // ---- HUMUS: the panel's cells (its colour along their tops; the panels as marks along the bottom edge)
    if (!popup && t.humus) {
      const int pn = std::clamp(int(g.humPanel[size_t(sel)]), 0, HumusPanels - 1);
      int list[HumusMaxCells];const int count = humusPanelCells(pn, list);
      const int at = std::clamp(int(g.humCell[size_t(sel)][size_t(pn)]), 0, count - 1), perRow = std::max(2, (count + 1) / 2);
      const int cw = (976 - (perRow - 1) * 10) / perRow;
      for (int i = 0; i < count; ++i) {
        const int ce = list[i], role = humusRole(ce), l = humusLooperOf(ce);
        const int x = 24 + (i % perRow) * (cw + 10), y = 462 + (i / perRow) * 148, w = cw, h = 138;
        // a control its button leaves out waits, dimmed (SPEED with SPEED off, the slice with SLICE off, the effect's with it off)
        const bool off = l >= 0 && ((role == KlSpeed && !t.hum.choice(humusLooper(l, KlSpeedOn))) || ((role == KlLength || role == KlStart) && !t.hum.choice(humusLooper(l, KlSliceOn)))
                                    || (role >= KlEffect && role <= KlDryStretch && !t.hum.choice(humusLooper(l, KlFxOn))) || (role == KlDryStretch && t.hum.choice(humusLooper(l, KlEffect)) != KeStretch));
        const bool here = at == i;
        cellBox(x, y, w, h, here, granolaLockOfCell(PlayHumus, ce));
        box(x, y, w, 6, humusPanelColour(pn));
        if (here) frame(x, y, w, h, 5, accent);
        text(x + 12, y + 12, w - 24, humusValueName(t.hum, ce), 28, here ? accent : dim);
        if (t.modulates(granolaHumusDestOfValue(ce))) for (int k = 0; k < 28; ++k) box(x + w - 46 + k, y + 28 + 7 * std::sin(k * .45f), 2, 3, bright); if (granolaStickMoves(t, granolaHumusDestOfValue(ce))) box(x + w - 62, y + 24, 9, 9, 0xe8e8e8);   // (the right stick: a white mark)
        const std::string value = humusValueText(t.hum, ce);
        if (humusSteps(ce)) { text(x + 12, y + 56, w - 24, value, 40, off ? line : here ? bright : 0xc8b48a); continue; }
        const int bx = x + 12, by = y + 64, bw = w - 24, bh = 22;
        box(bx, by, bw, bh, line);
        const bool centred = (role == KlFx2 && (t.hum.choice(humusLooper(l, KlEffect)) == KeStretch || t.hum.choice(humusLooper(l, KlEffect)) == KeFilter)) || role == KlDirect || role == KlLoop;
        const float bv = humusBar(t.hum, ce);
        if (centred) { box(bx + bw / 2 + std::min(0, int((bv - .5f) * bw)), by, std::max(4, int(std::fabs(bv - .5f) * bw)), bh, off ? 0x3a3428 : here ? accent : 0x9a8a6a); box(bx + bw / 2 - 2, by - 6, 4, bh + 12, dim); }
        else box(bx, by, std::max(4.f, bv * bw), bh, off ? 0x3a3428 : here ? accent : 0x9a8a6a);
        text(x + 12, y + 96, w - besides, value, 28, off ? line : here ? bright : dim);
      }
      const int mw = 976 / HumusPanels;
      for (int k = 0; k < HumusPanels; ++k) box(24 + k * mw, 752, mw - 10, 8, k == pn ? humusPanelColour(k) : line);
    }
    if (!popup && t.lyra) {
      const int pn = std::clamp(int(g.lyrPanel[size_t(sel)]), 0, LyraPanels - 1);
      int list[LyraMaxCells];const int count = lyraPanelCells(pn, list);
      const int at = std::clamp(int(g.lyrCell[size_t(sel)][size_t(pn)]), 0, count - 1), perRow = std::max(2, (count + 1) / 2);
      const int cw = (976 - (perRow - 1) * 10) / perRow;
      const bool lifted = pn <= LyHand2 && t.lyr.plate(pn) < 0;   // (a lifted hand: its other cells wait, dimmed)
      for (int i = 0; i < count; ++i) {
        const int ce = list[i];
        const int x = 24 + (i % perRow) * (cw + 10), y = 462 + (i / perRow) * 148, w = cw, h = 138;
        const bool here = at == i, off = lifted && i > 0;
        cellBox(x, y, w, h, here, granolaLockOfCell(PlayLyra, ce));
        box(x, y, w, 6, lyraPanelColour(pn));
        if (here) frame(x, y, w, h, 5, accent);
        text(x + 12, y + 12, w - 24, lyraValueName(ce), 28, here ? accent : dim);
        if (t.modulates(granolaLyraDestOfValue(ce))) for (int k = 0; k < 28; ++k) box(x + w - 46 + k, y + 28 + 7 * std::sin(k * .45f), 2, 3, bright); if (granolaStickMoves(t, granolaLyraDestOfValue(ce))) box(x + w - 62, y + 24, 9, 9, 0xe8e8e8);   // (the right stick: a white mark)
        const std::string value = lyraValueText(t.lyr, ce);
        if (lyraSteps(ce)) { text(x + 12, y + 56, w - 24, value, 40, off ? line : here ? bright : 0xc8b48a); continue; }
        const int bx = x + 12, by = y + 64, bw = w - 24, bh = 22;
        box(bx, by, bw, bh, line);
        box(bx, by, std::max(4.f, lyraBar(t.lyr, ce) * bw), bh, off ? 0x3a3428 : here ? accent : 0x9a8a6a);
        text(x + 12, y + 96, w - besides, value, 28, off ? line : here ? bright : dim);
      }
      const int mw = 976 / LyraPanels;
      for (int k = 0; k < LyraPanels; ++k) box(24 + k * mw, 752, mw - 10, 8, k == pn ? lyraPanelColour(k) : line);
    }
    // ---- GARDEN: the panel's cells (its colour along their tops; the panels as marks along the bottom edge)
    if (!popup && t.garden) {
      const int pn = std::clamp(int(g.gdnPanel[size_t(sel)]), 0, GardenPanels - 1);
      int list[10];const int count = granolaGardenCells(pn, list);
      const int at = std::clamp(int(g.gdnCell[size_t(sel)][size_t(pn)]), 0, count - 1), perRow = (count + 1) / 2;
      const int cw = (976 - (perRow - 1) * 10) / perRow;
      const bool lifted = pn <= GpHand2 && t.gdn.sprout(pn) < 0;
      for (int i = 0; i < count; ++i) {
        const int ce = list[i];
        const int x = 24 + (i % perRow) * (cw + 10), y = 462 + (i / perRow) * 148, w = cw, h = 138;
        const bool here = at == i, off = (lifted && i > 0) || (ce == GvDepth && t.gdn.choice(GvFollow) == GfwOff);   // (DEPTH: nothing to follow)
        cellBox(x, y, w, h, here, granolaLockOfCell(PlayGarden, ce));
        box(x, y, w, 6, gardenPanelColour(pn));
        if (here) frame(x, y, w, h, 5, accent);
        text(x + 12, y + 12, w - 24, gardenValueName(ce), 28, here ? accent : dim);
        if (t.modulates(granolaGardenDestOfValue(ce))) for (int k = 0; k < 28; ++k) box(x + w - 46 + k, y + 28 + 7 * std::sin(k * .45f), 2, 3, bright); if (granolaStickMoves(t, granolaGardenDestOfValue(ce))) box(x + w - 62, y + 24, 9, 9, 0xe8e8e8);   // (the right stick: a white mark)
        const std::string value = gardenValueText(t.gdn, ce);
        if (gardenSteps(ce)) { text(x + 12, y + 56, w - 24, value, 40, off ? line : here ? bright : 0xc8b48a); continue; }
        const int bx = x + 12, by = y + 64, bw = w - 24, bh = 22;
        box(bx, by, bw, bh, line);
        box(bx, by, std::max(4.f, gardenBar(t.gdn, ce) * bw), bh, off ? 0x3a3428 : here ? accent : 0x9a8a6a);
        text(x + 12, y + 96, w - besides, value, 28, here ? bright : dim);
      }
      const int mw = 976 / GardenPanels;
      for (int k = 0; k < GardenPanels; ++k) box(24 + k * mw, 752, mw - 10, 8, k == pn ? gardenPanelColour(k) : line);
    }
    // ---- TESTY: the panel's cells (its colour along their tops; the panels as marks along the bottom edge)
    if (!popup && t.testy) {
      const int pn = std::clamp(int(g.tstPanel[size_t(sel)]), 0, GranolaTestyPanels - 1);
      int list[10];const int count = granolaTestyCells(t.tst, pn, list);
      const int at = std::clamp(int(g.tstCell[size_t(sel)][size_t(pn)]), 0, count - 1), perRow = (count + 1) / 2;
      const int cw = (976 - (perRow - 1) * 10) / perRow;
      for (int i = 0; i < count; ++i) {
        const int ce = list[i];
        const int x = 24 + (i % perRow) * (cw + 10), y = 462 + (i / perRow) * 148, w = cw, h = 138;
        const bool here = at == i;
        cellBox(x, y, w, h, here, granolaLockOfCell(PlayTesty, ce));
        box(x, y, w, 6, testyPanelColour(pn));
        if (here) frame(x, y, w, h, 5, accent);
        text(x + 12, y + 12, w - 24, testyValueName(ce), 28, here ? accent : dim);
        if (t.modulates(granolaTestyDestOfValue(ce))) for (int k = 0; k < 28; ++k) box(x + w - 46 + k, y + 28 + 7 * std::sin(k * .45f), 2, 3, bright); if (granolaStickMoves(t, granolaTestyDestOfValue(ce))) box(x + w - 62, y + 24, 9, 9, 0xe8e8e8);   // (the right stick: a white mark)
        const std::string value = testyValueText(t.tst, ce);
        if (testySteps(ce)) { text(x + 12, y + 56, w - 24, value, 40, here ? bright : 0xc8b48a); continue; }
        const int bx = x + 12, by = y + 64, bw = w - 24, bh = 22;
        const float vv = testyBar(t.tst, ce);
        box(bx, by, bw, bh, line);
        if (testyCentred(ce)) box(bx + bw / 2 + std::min(0.f, (vv - .5f) * bw), by, std::max(4.f, std::fabs(vv - .5f) * bw), bh, here ? accent : 0x9a8a6a);
        else box(bx, by, std::max(4.f, vv * bw), bh, here ? accent : 0x9a8a6a);
        text(x + 12, y + 96, w - besides, value, 28, here ? bright : dim);
      }
      const int mw = 976 / GranolaTestyPanels;
      for (int k = 0; k < GranolaTestyPanels; ++k) box(24 + k * mw, 752, mw - 10, 8, k == pn ? testyPanelColour(k) : line);
    }
    // ---- CHOWN: the panel's cells (its colour along their tops; the panels as marks along the bottom edge); a choice its
    // word, a value its bar; a wave beside the name of one an LFO of its own or the MOD MATRIX sweeps
    if (!popup && t.chown) {
      const int pn = std::clamp(int(g.chwPanel[size_t(sel)]), 0, GranolaChownPanels - 1);
      int list[10];const int count = granolaChownCells(t.chw, pn, list);
      const int at = std::clamp(int(g.chwCell[size_t(sel)][size_t(pn)]), 0, count - 1), perRow = (count + 1) / 2;
      const int cw = (976 - (perRow - 1) * 10) / perRow;
      for (int i = 0; i < count; ++i) {
        const int ce = list[i];
        const int x = 24 + (i % perRow) * (cw + 10), y = 462 + (i / perRow) * 148, w = cw, h = 138;
        const bool here = at == i;
        cellBox(x, y, w, h, here, granolaLockOfCell(PlayChown, ce));
        box(x, y, w, 8, chownPanelColour(pn));
        if (here) frame(x, y, w, h, 5, accent);
        text(x + 12, y + 14, w - 24, chownValueName(ce), 28, here ? accent : dim);
        if (t.modulates(granolaChownDestOfValue(ce)) || granolaChownSwept(t.chw, ce)) for (int k = 0; k < 28; ++k) box(x + w - 46 + k, y + 28 + 7 * std::sin(k * .45f), 2, 3, bright); if (granolaStickMoves(t, granolaChownDestOfValue(ce))) box(x + w - 62, y + 24, 9, 9, 0xe8e8e8);   // (the right stick: a white mark)
        const std::string value = chownValueText(t.chw, ce);
        if (chownRange(ce).steps > 0) { text(x + 12, y + 56, w - 24, value, 40, here ? bright : 0xc8b48a); continue; }
        const int bx = x + 12, by = y + 64, bw = w - 24, bh = 22;
        const float vv = chownBar(t.chw, ce);
        box(bx, by, bw, bh, line);
        box(bx, by, std::max(4.f, vv * bw), bh, here ? accent : 0x9a8a6a);
        text(x + 12, y + 96, w - besides, value, 28, here ? bright : dim);
      }
      const int mw = 976 / GranolaChownPanels;
      for (int k = 0; k < GranolaChownPanels; ++k) box(24 + k * mw, 752, mw - 10, 8, k == pn ? chownPanelColour(k) : line);
    }
    if (!popup && !t.lilliput && !t.weasel && !t.holos && !t.atom && !t.chown && !t.testy && !t.circuits && !t.garden && !t.audrey && !t.lyra && !t.humus && !t.knossos && !t.luna && !t.thrifty)
      for (int cell = 0; cell < GranolaCells; ++cell) {
        const int own = granolaCellParam(cell, t.play());
        const int x = 24 + (cell % 5) * 198, y = 462 + (cell / 5) * 148, w = 188, h = 138;
        const bool on = granolaCellOf(g.param) == cell && !(t.laying() && granolaBrickArea(g, sel) != BaCells);
        // SHIFT on the selected cell shows (and edits) its second parameter: TONE, PAN.
        const int p = on ? granolaShifted(own, e.shift, t.play()) : own;
        cellBox(x, y, w, h, on, granolaLockOfParam(t, p), granolaLockOfParam(t, granolaShifted(own, true, t.play())));
        if (on) frame(x, y, w, h, 5, accent);
        if (p == GranolaWidthCell) {   // the spread: a span growing out from the centre
          text(x + 12, y + 10, w - 24, "WIDTH", 28, accent);
          const int bx = x + 12, by = y + 64, bw = w - 24, bh = 22;
          box(bx, by, bw, bh, line);
          box(bx + bw / 2 - std::max(2.f, t.width * bw / 2), by, std::max(4.f, t.width * bw), bh, accent);
          box(bx + bw / 2 - 1, by - 6, 3, bh + 12, dim);
          text(x + 12, y + 96, w - besides, t.width < .01f ? "MONO" : std::to_string(int(std::lround(t.width * 100))) + "%", 28, bright);
          continue;
        }
        if (p == GranolaPanCell) {
          text(x + 12, y + 10, w - 24, "PAN", 28, accent);
          const int bx = x + 12, by = y + 64, bw = w - 24, bh = 22;
          box(bx, by, bw, bh, line);
          box(bx + bw / 2 + std::min(0.f, t.pan * bw / 2), by, std::max(4.f, std::fabs(t.pan) * bw / 2), bh, accent);
          box(bx + bw / 2 - 1, by - 6, 3, bh + 12, dim);
          const std::string value = std::fabs(t.pan) < .01f ? "CENTRE" : (t.pan < 0 ? "L " : "R ") + std::to_string(int(std::lround(std::fabs(t.pan) * 100))) + "%";
          text(x + 12, y + 96, w - besides, value, 28, bright);
          continue;
        }
        text(x + 12, y + 10, w - 24, granolaParamName(p), 28, on ? accent : dim);
        if (granolaIsFugitiveHead(p)) box(x, y, w, 6, granolaFugitiveColour(t.fugSelected()));   // whose: the selected head's colour
        if (p == FgHead || p == FgHeads) {   // the heads themselves: the selected one ringed, the resting ones hollow
          const int heads = granolaFugitiveStep(t.at(FgHeads), FugitiveHeads) + 1, chosen = t.fugSelected();
          for (int k = 0; k < FugitiveHeads; ++k) {
            const int cx = x + 30 + k * 42, cy = y + 74;
            const uint32_t col = granolaFugitiveColour(k);
            if (p == FgHead && k == chosen) disc(c, X(cx), X(cy), X(17), 0xf6f1e7);
            if (k < heads) disc(c, X(cx), X(cy), X(13), col);
            else ring(c, X(cx), X(cy), X(13), X(9), p == FgHead && k == chosen ? col : line);
          }
          text(x + 12, y + 96, w - besides, p == FgHead && chosen >= heads ? "RESTING" : granolaParamValue(g, sel, p, t.at(p)), 28, on ? 0xf6f1e7 : dim);
          continue;
        }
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
          text(x + 12, y + 96, w - besides, granolaParamValue(g, sel, p, t.at(p)), 28, on ? bright : dim);
          if (t.modulates(granolaDestOfParam(p))) for (int i = 0; i < 28; ++i) box(x + w - 46 + i, y + 26 + 7 * std::sin(i * .45f), 2, 3, bright); if (granolaStickMoves(t, granolaDestOfParam(p))) box(x + w - 62, y + 22, 9, 9, 0xe8e8e8);   // (the right stick: a white mark)
          continue;
        }
        if (p == MgDirection || p == MgVoices || p == FgDirection || p == BrDirection) {   // pictures, not bars: the way it reads, the voices sounding
          const uint32_t col = on ? accent : 0x9a8a6a;
          const int bx = x + 12, by = y + 52, bw = w - 24, bh = 40, mid = by + bh / 2;
          auto arrow = [&](int x0, int x1, bool head) {   // a shaft from x0 to x1, its head at x1
            box(std::min(x0, x1), mid - 3, std::abs(x1 - x0), 6, col);
            if (head) for (int r = 0; r < 16; ++r) { const int hx = x1 > x0 ? x1 - 16 : x1 + 15 - r; box(hx, mid - 16 + r, r + 1, 1, col); box(hx, mid + 16 - r, r + 1, 1, col); }
          };
          if (p != MgVoices) {
            switch (p != MgDirection ? granolaFugitiveStep(t.at(p), FugitiveDirections) : granolaMangleDirection(t.at(p))) {
            case MdForward: arrow(bx, bx + bw, true); break;
            case MdReverse: arrow(bx + bw, bx, true); break;
            case MdPingPong: arrow(bx + bw / 2, bx + bw, true); arrow(bx + bw / 2, bx, true); break;
            default: for (int k = 0; k < 7; ++k) box(bx + k * bw / 7 + (k % 2) * 6, mid - 14 + (k * 37 % 5) * 6, 10, 10, col); break;
            }
          } else for (int k = 0; k < 3; ++k) box(bx + k * (bw / 3), by + 4, bw / 3 - 10, bh - 8, k < granolaMangleVoices(t.at(p)) ? col : line);
          text(x + 12, y + 96, w - besides, granolaParamValue(p, t.at(p)), 28, on ? bright : dim);
          if (t.modulates(granolaDestOfParam(p))) for (int i = 0; i < 28; ++i) box(x + w - 46 + i, y + 26 + 7 * std::sin(i * .45f), 2, 3, bright); if (granolaStickMoves(t, granolaDestOfParam(p))) box(x + w - 62, y + 22, 9, 9, 0xe8e8e8);   // (the right stick: a white mark)
          continue;
        }
        const float base = p == BrLength ? granolaFugitiveValue(granolaBrickLength(t) - 1, BricksMax) : t.at(p), now = p == GPosition || p == MgPosition ? (p == MgPosition ? (t.playing ? g.mangle[size_t(sel)].start : base) : live[GPosition]) : live[size_t(p)];
        const bool centred = p == GTone || p == GScan || p == GPitch || p == MgTravel || p == BySpin || p == FgTranspose || p == FgOctave || p == BrClimb;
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
        if (granolaStickMoves(t, granolaDestOfParam(p))) { if (!moved) box(bx + now * bw - 3, by - 8, 6, bh + 16, 0xe8e8e8); box(x + w - 62, y + 22, 9, 9, 0xe8e8e8); }
        const std::string value = granolaParamValue(g, sel, p, p == GPosition || p == MgPosition ? now : base);
        text(x + 12, y + 96, w - besides, value, 28, on ? bright : dim);
      }
  }
popups:
  // Value popups sit over the parameters, never over the waveform: the name, then the value large.
  if (popup) {
    const bool detail = e.noticeDetailSerial == e.noticeSerial && !e.noticeDetail.empty();
    // (KNOSSOS, AUDREY: over the half of the panel the hand is not on, as in UNIVERSE)
    const bool above = e.page == Page::GranolaTrack && ((t.knossos && knossosLow(g, sel)) || (t.audrey && audreyLow(g, sel)) || (t.luna && granolaLunaLow(g, sel)) || t.thrifty);
    const int y = above ? 112 : e.page == Page::GranolaTrack ? 462 : 470, h = e.page == Page::GranolaTrack ? 286 : 280;
    box(24, y, 976, h, accent);
    box(30, y + 6, 964, h - 12, 0x14110c);
    // A parameter's popup also carries its bar, so a change can be seen as well as read.
    const bool bar = detail && e.page == Page::GranolaTrack && g.shownSerial == e.noticeSerial && g.shown != -2;
    // The right stick: where it is turned, as a bar from the middle (left down, right up); its targets as squares.
    // FUNC: a row for each track, dark where it has no SOURCE.
    if (detail && g.stickSerial == e.noticeSerial) {
      constexpr uint32_t stickInk = 0xe8e8e8;   // (the stick's colour, as its column on the MATRIX page)
      auto bipolar = [&](int bx, int by, int bw, int bh, float v, bool on) {
        box(bx, by, bw, bh, line);
        const int cx = bx + bw / 2, reach = int(std::lround(std::min(1.f, std::fabs(v)) * float(bw / 2)));
        if (on && reach > 0) box(v < 0 ? cx - reach : cx, by, reach, bh, stickInk);
        box(cx - 2, by - bh / 4, 4, bh + bh / 2, on ? accent : dim);
      };
      text(60, y + 24, 900, "STICK  " + e.noticeDetail, 40, dim);
      if (!g.stickAll) {
        bipolar(60, y + 110, 904, 84, t.stickTurn, true);
        for (int i = 0; i < t.stickTargets(); ++i) box(60 + i * 40, y + 226, 28, 28, stickInk);
      } else for (int k = 0; k < g.tracks; ++k) {
        const auto &u = g.track[size_t(k)];const int ry = y + 80 + k * 32, n = u.sourced() ? u.stickTargets() : 0;
        text(60, ry - 2, 40, std::to_string(k + 1), 28, u.sourced() ? bright : line);
        bipolar(110, ry + 2, 700, 22, u.stickTurn, n > 0);
        for (int i = 0; i < n; ++i) box(836 + i * 13, ry + 5, 9, 16, stickInk);
      }
    }
    else if (bar && g.shown == GranolaOctaveCell) {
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
    else if (bar && g.shown == GranolaWslShown && t.weasel) {   // a WEASEL cell (its bar in the module's colour), or a pin
      const int bx = 60, by = y + 210, bw = 904, bh = 34;
      if (g.wslPatch) {
        const int src = std::clamp(g.wslSrc, 0, WSL_NSRC - 1), amt = t.wsl.pin[src][std::clamp(g.wslDst, 0, WSL_NDST - 1)];
        text(60, y + 24, 900, e.notice, 40, granolaWslColour(wsl_src_module(src)));
        text(60, y + 74, 900, e.noticeDetail, 96, bright);
        box(bx, by, bw, bh, line);
        if (amt) box(bx + bw / 2 + std::min(0, amt * bw / 200), by, std::max(6, std::abs(amt) * bw / 200), bh, accent);
        box(bx + bw / 2 - 2, by - 8, 4, bh + 16, dim);
      } else {
        const int m = std::clamp(int(g.wslModule[size_t(sel)]), 0, WSL_MODULES - 1);
        int list[16];const int count = wsl_module_params(m, list);
        const int pr = list[std::clamp(int(g.wslCell[size_t(m)]), 0, std::max(0, count - 1))];
        const float vv = granolaWslBar(t.wsl, pr);
        text(60, y + 24, 900, e.notice, 40, granolaWslColour(m));
        text(60, y + 74, 900, e.noticeDetail, 96, bright);
        box(bx, by, bw, bh, line);
        if (const int steps = wsl_param_steps(pr); steps && steps <= 12) { for (int k = 0; k < steps; ++k) box(bx + k * bw / steps + 2, by, bw / steps - 4, bh, k == t.wsl.v[pr] ? accent : 0x3a3428); }
        else if (wsl_param_centred(pr)) { box(bx + bw / 2 + std::min(0.f, (vv - .5f) * bw), by, std::max(6.f, std::fabs(vv - .5f) * bw), bh, accent); box(bx + bw / 2 - 2, by - 8, 4, bh + 16, dim); }
        else box(bx, by, std::max(6.f, vv * bw), bh, accent);
      }
    }
    else if (bar && g.shown == GranolaHolosShown && t.holos) {   // a HOLOS knob: its bar, or its choices
      const int bx = 60, by = y + 210, bw = 904, bh = 34;
      const int pu = std::clamp(int(g.holPanel[size_t(sel)]), 0, HolosUnits - 1);
      const auto &m = t.hol.unit[size_t(pu)];
      int shown[16];const int count = holosShown(m, shown);
      const int pr = shown[std::clamp(int(g.holCell[size_t(sel)][size_t(pu)]), 0, std::max(0, count - 1))];
      const float vv = holosBar(m, pr);
      text(60, y + 24, 900, e.notice, 40, holLight(holosColour(m.kind)) ? holosColour(m.kind) : mix(holosColour(m.kind), 0xd8d6d0, .5f));
      text(60, y + 74, 900, e.noticeDetail, holosIsMod(m.kind) && pr == HolosTargetParam ? 64 : 96, bright);
      if (!(holosIsMod(m.kind) && pr == HolosTargetParam)) {
        box(bx, by, bw, bh, line);
        if (const int steps = holosParamSteps(m, pr); steps && steps <= 16) { for (int k = 0; k < steps; ++k) box(bx + k * bw / steps + 2, by, bw / steps - 4, bh, k == m.v[size_t(pr)] ? accent : 0x3a3428); }
        else if (holosParamCentred(m, pr)) { box(bx + bw / 2 + std::min(0.f, (vv - .5f) * bw), by, std::max(6.f, std::fabs(vv - .5f) * bw), bh, accent); box(bx + bw / 2 - 2, by - 8, 4, bh + 16, dim); }
        else box(bx, by, std::max(6.f, vv * bw), bh, accent);
      }
    }
    else if (bar && g.shown == GranolaHumusShown && t.humus) {   // a HUMUS cell: its bar or its choices
      const int bx = 60, by = y + 210, bw = 904, bh = 34;
      const int pn = std::clamp(int(g.humPanel[size_t(sel)]), 0, HumusPanels - 1);
      int list[HumusMaxCells];const int count = humusPanelCells(pn, list);
      const int at = std::clamp(int(g.humCell[size_t(sel)][size_t(pn)]), 0, count - 1), ce = list[at], steps = humusSteps(ce);
      text(60, y + 24, 900, e.notice, 40, humusPanelColour(pn));
      text(60, y + 74, 900, e.noticeDetail, 96, bright);
      box(bx, by, bw, bh, line);
      if (steps) { for (int k = 0; k < steps; ++k) box(bx + k * bw / steps + 2, by, bw / steps - 4, bh, k == t.hum.choice(ce) ? accent : 0x3a3428); }
      else box(bx, by, std::max(6.f, humusBar(t.hum, ce) * bw), bh, accent);
    }
    else if (bar && g.shown == GranolaThriftyShown && t.thrifty) {   // a THRIFTY control: its bar or its choices
      const int q = std::min<int>(g.thrSection[size_t(sel)], ThriftySections - 1);int list[ThriftyCells];const int count = thriftySectionControls(q, list);
      text(60, y + 24, 900, e.notice, 40, accent);
      text(60, y + 74, 900, e.noticeDetail, 96, bright);
      thriftyPopupBar(c, t.thr, list[std::clamp(int(g.thrCell[size_t(sel)][size_t(q)]), 0, count - 1)], thriftyLook, 60, y + 210, 904, 34);
    }
    else if (bar && g.shown == GranolaLunaShown && t.luna) {   // a LUNA control: its bar, if it is a knob
      const float bv = granolaLunaBar(t, g.lunAt[size_t(sel)]);
      text(60, y + 24, 900, e.notice, 40, accent);
      text(60, y + 74, 900, e.noticeDetail, 96, bright);
      if (bv >= 0) { box(60, y + 210, 904, 34, line);box(60, y + 210, std::max(6.f, bv * 904), 34, accent); }
    }
    else if (bar && g.shown == GranolaKnossosShown && t.knossos) {   // a KNOSSOS cell: its bar or its choices
      const int bx = 60, by = y + 210, bw = 904, bh = 34;
      const int pn = std::clamp(int(g.knoPanel[size_t(sel)]), 0, KnossosPanels - 1);
      int list[16];const int count = knossosPanelCells(pn, list);
      const int at = std::clamp(int(g.knoCell[size_t(sel)][size_t(pn)]), 0, count - 1), ce = list[at], steps = knossosSteps(ce);
      text(60, y + 24, 900, e.notice, 40, knossosPanelColour(pn));
      text(60, y + 74, 900, e.noticeDetail, 96, bright);
      const float bv = knossosBar(t.kno, ce);
      const bool input = ce >= KnossosCellIn && ce < KnossosCellButton;
      const int now = input ? t.kno.cable[size_t(ce - KnossosCellIn)] + 1 : ce < KnossosValues && steps ? t.kno.choice(ce) : 0;
      if (ce < KnossosCellButton) box(bx, by, bw, bh, line);
      if (ce >= KnossosCellButton) {}
      else if (steps) box(bx + now * bw / steps + 2, by, bw / steps - 4, bh, accent);
      else if (knossosCentred(ce)) { box(bx + bw / 2 + std::min(0.f, (bv - .5f) * bw), by, std::max(6.f, std::fabs(bv - .5f) * bw), bh, accent);box(bx + bw / 2 - 2, by - 8, 4, bh + 16, dim); }
      else box(bx, by, std::max(6.f, bv * bw), bh, accent);
    }
    else if (bar && g.shown == GranolaLyraShown && t.lyra) {   // a LYRA cell: its bar or its choices
      const int bx = 60, by = y + 210, bw = 904, bh = 34;
      const int pn = std::clamp(int(g.lyrPanel[size_t(sel)]), 0, LyraPanels - 1);
      int list[LyraMaxCells];const int count = lyraPanelCells(pn, list);
      const int at = std::clamp(int(g.lyrCell[size_t(sel)][size_t(pn)]), 0, count - 1), ce = list[at], steps = lyraSteps(ce);
      text(60, y + 24, 900, e.notice, 40, lyraPanelColour(pn));
      text(60, y + 74, 900, e.noticeDetail, 96, bright);
      box(bx, by, bw, bh, line);
      if (steps && steps <= 16) { for (int k = 0; k < steps; ++k) box(bx + k * bw / steps + 2, by, bw / steps - 4, bh, k == t.lyr.choice(ce) ? accent : 0x3a3428); }
      else if (steps) box(bx + t.lyr.choice(ce) * bw / steps, by, bw / steps, bh, accent);
      else box(bx, by, std::max(6.f, lyraBar(t.lyr, ce) * bw), bh, accent);
    }
    else if (bar && g.shown == GranolaAudreyShown && t.audrey) {   // an AUDREY knob: its bar or its switch
      const int bx = 60, by = y + 210, bw = 904, bh = 34;
      const int pn = std::clamp(int(g.audPanel[size_t(sel)]), 0, AudreyPanels - 1);
      int list[8];const int count = audreyPanelCells(pn, list);
      const int at = std::clamp(int(g.audCell[size_t(sel)][size_t(pn)]), 0, count - 1), ce = list[at], steps = audreySteps(ce);
      text(60, y + 24, 900, e.notice, 40, audreyPanelColour(pn));
      text(60, y + 74, 900, e.noticeDetail, 96, bright);
      box(bx, by, bw, bh, line);
      if (steps) { for (int k = 0; k < steps; ++k) box(bx + k * bw / steps + 2, by, bw / steps - 4, bh, k == t.aud.choice(ce) ? accent : 0x3a3428); }
      else box(bx, by, std::max(6.f, audreyBar(t.aud, ce) * bw), bh, accent);
    }
    else if (bar && g.shown == GranolaGardenShown && t.garden) {   // a GARDEN cell: its bar or its choices
      const int bx = 60, by = y + 210, bw = 904, bh = 34;
      const int pn = std::clamp(int(g.gdnPanel[size_t(sel)]), 0, GardenPanels - 1);
      int list[10];const int count = granolaGardenCells(pn, list);
      const int at = std::clamp(int(g.gdnCell[size_t(sel)][size_t(pn)]), 0, count - 1), ce = list[at], steps = gardenSteps(ce);
      text(60, y + 24, 900, e.notice, 40, gardenPanelColour(pn));
      text(60, y + 74, 900, e.noticeDetail, 96, bright);
      box(bx, by, bw, bh, line);
      if (steps && steps <= 16) { for (int k = 0; k < steps; ++k) box(bx + k * bw / steps + 2, by, bw / steps - 4, bh, k == t.gdn.choice(ce) ? accent : 0x3a3428); }
      else if (steps) box(bx + t.gdn.choice(ce) * bw / steps, by, bw / steps, bh, accent);
      else box(bx, by, std::max(6.f, gardenBar(t.gdn, ce) * bw), bh, accent);
    }
    else if (bar && g.shown == GranolaCircuitsShown && t.circuits) {   // a CIRCUITS cell: its bar or its choices
      const int bx = 60, by = y + 210, bw = 904, bh = 34;
      const int pn = std::clamp(int(g.crcPanel[size_t(sel)]), 0, GranolaCircuitsPanels - 1);
      int list[10];const int count = granolaCircuitsCells(pn, list);
      const int at = std::clamp(int(g.crcCell[size_t(sel)][size_t(pn)]), 0, count - 1), ce = list[at], steps = circuitsSteps(ce);
      text(60, y + 24, 900, e.notice, 40, pn <= CrnPressure ? circuitsHandColour(at) : circuitsPanelColour(pn));
      text(60, y + 74, 900, e.noticeDetail, 96, bright);
      box(bx, by, bw, bh, line);
      if (steps && steps <= 16) { for (int k = 0; k < steps; ++k) box(bx + k * bw / steps + 2, by, bw / steps - 4, bh, k == t.crc.choice(ce) ? accent : 0x3a3428); }
      else if (steps) box(bx + t.crc.choice(ce) * bw / steps, by, bw / steps, bh, accent);   // (a finger: where it is along the plates)
      else box(bx, by, std::max(6.f, circuitsBar(t.crc, ce) * bw), bh, accent);
    }
    else if (bar && g.shown == GranolaTestyShown && t.testy) {   // a TESTY cell: its bar or its choices
      const int bx = 60, by = y + 210, bw = 904, bh = 34;
      const int pn = std::clamp(int(g.tstPanel[size_t(sel)]), 0, GranolaTestyPanels - 1);
      int list[10];const int count = granolaTestyCells(t.tst, pn, list);
      const int ce = list[std::clamp(int(g.tstCell[size_t(sel)][size_t(pn)]), 0, count - 1)], steps = testySteps(ce);
      text(60, y + 24, 900, e.notice, 40, testyPanelColour(pn));
      text(60, y + 74, 900, e.noticeDetail, 96, bright);
      const float vv = testyBar(t.tst, ce);
      box(bx, by, bw, bh, line);
      if (steps) { for (int k = 0; k < steps; ++k) box(bx + k * bw / steps + 2, by, bw / steps - 4, bh, k == t.tst.choice(ce) ? accent : 0x3a3428); }
      else if (testyCentred(ce)) { box(bx + bw / 2 + std::min(0.f, (vv - .5f) * bw), by, std::max(6.f, std::fabs(vv - .5f) * bw), bh, accent); box(bx + bw / 2 - 2, by - 8, 4, bh + 16, dim); }
      else box(bx, by, std::max(6.f, vv * bw), bh, accent);
    }
    else if (bar && g.shown == GranolaChownShown && t.chown) {   // a CHOWN cell: its bar or its choices
      const int bx = 60, by = y + 210, bw = 904, bh = 34;
      const int pn = std::clamp(int(g.chwPanel[size_t(sel)]), 0, GranolaChownPanels - 1);
      int list[10];const int count = granolaChownCells(t.chw, pn, list);
      const int ce = list[std::clamp(int(g.chwCell[size_t(sel)][size_t(pn)]), 0, count - 1)];
      text(60, y + 24, 900, e.notice, 40, chownPanelColour(pn));
      text(60, y + 74, 900, e.noticeDetail, 96, bright);
      const auto &r = chownRange(ce);
      const float vv = chownBar(t.chw, ce);
      box(bx, by, bw, bh, line);
      if (r.steps > 0 && r.steps <= 16) { const int now = int(t.chw.v[size_t(ce)] - r.lo); for (int k = 0; k < r.steps; ++k) box(bx + k * bw / r.steps + 2, by, bw / r.steps - 4, bh, k == now ? accent : 0x3a3428); }
      else box(bx, by, std::max(6.f, vv * bw), bh, accent);
    }
    else if (bar && g.shown == GranolaAtomShown && t.atom) {   // an ATOMSMASH cell: its bar, its choices, or its shape
      const int bx = 60, by = y + 210, bw = 904, bh = 34;
      const int pn = std::clamp(int(g.atomPanel[size_t(sel)]), 0, GranolaAtomPanels - 1);
      int list[10];const int count = granolaAtomCells(pn, list);
      const int ce = list[std::clamp(int(g.atomCell[size_t(sel)][size_t(pn)]), 0, count - 1)];
      const bool env = ce >= GranolaAtomEnv && ce < GranolaAtomOption;
      text(60, y + 24, 900, e.notice, 40, env ? atomEnvColour(ce - GranolaAtomEnv) : atomPanelColour(pn));
      text(60, y + 74, env ? 560 : 900, e.noticeDetail, env ? 64 : 96, bright);
      const int steps = ce >= GranolaAtomOption ? 3 : env ? 0 : atomSteps(ce);
      const float vv = granolaAtomCellBar(t.atm, ce);
      if (env) {   // the shape, large, its change point marked
        const int k = ce - GranolaAtomEnv, sh = t.atm.v[size_t(AvGateShape + 2 * k)];
        const int gx = 640, gy = y + 40, gw = 320, gh = 150;
        float px = 0, py = 0;
        for (int i = 0; i <= 80; ++i) {
          const float q = float(i) / 80, yv = atomShape(sh, vv, std::min(q, .999f)), sx = float(gx) + q * float(gw), sy = float(gy + gh) - yv * float(gh);
          if (i) thick(c, px * scale, py * scale, sx * scale, sy * scale, 4 * scale, accent);
          px = sx; py = sy;
        }
      }
      box(bx, by, bw, bh, line);
      if (steps && steps <= 15) { const int now = ce >= GranolaAtomOption ? t.atm.option[size_t(ce - GranolaAtomOption)] : t.atm.v[size_t(ce)]; for (int k = 0; k < steps; ++k) box(bx + k * bw / steps + 2, by, bw / steps - 4, bh, k == now ? accent : 0x3a3428); }
      else if (atomCentred(ce)) { box(bx + bw / 2 + std::min(0.f, (vv - .5f) * bw), by, std::max(6.f, std::fabs(vv - .5f) * bw), bh, accent); box(bx + bw / 2 - 2, by - 8, 4, bh + 16, dim); }
      else box(bx, by, std::max(6.f, vv * bw), bh, accent);
    }
    else if (bar && g.shown != GranolaLilShown && g.shown != GranolaWslShown && g.shown != GranolaHolosShown && g.shown != GranolaAtomShown && g.shown != GranolaChownShown && g.shown != GranolaTestyShown && g.shown != GranolaCircuitsShown && g.shown != GranolaGardenShown && g.shown != GranolaAudreyShown && g.shown != GranolaLyraShown && g.shown != GranolaKnossosShown && g.shown != GranolaLunaShown && g.shown != GranolaThriftyShown && g.shown != GranolaHumusShown) {
      const int p = g.shown;
      const float v = p == GranolaPanCell ? (t.pan + 1) / 2 : p == GranolaWidthCell ? t.width : p == BrLength ? granolaFugitiveValue(granolaBrickLength(t) - 1, BricksMax) : t.at(p);
      const bool centred = p == GranolaPanCell || p == GTone || p == GScan || p == GPitch || p == MgTravel || p == BySpin || p == BrClimb;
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
