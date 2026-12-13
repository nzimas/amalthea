// SPDX-License-Identifier: GPL-3.0-or-later
// smooth.hpp: glyphs and shapes with smooth edges, drawn by the CPU. Only the edges are blended; what is inside is
// written straight, as Canvas::rect does.
#include "smooth.hpp"
#include "font_outlines.hpp"
#include <algorithm>
#include <cmath>
#include <unordered_map>
#include <vector>
namespace amalthea {
namespace {
// color over what is there, a 0 .. 256 of it
inline uint32_t over(uint32_t under, uint32_t color, uint32_t a) {
  const uint32_t b = 256 - a;
  const uint32_t rb = ((color & 0xff00ff) * a + (under & 0xff00ff) * b) >> 8 & 0xff00ff;
  const uint32_t g = ((color & 0x00ff00) * a + (under & 0x00ff00) * b) >> 8 & 0x00ff00;
  return 0xff000000u | rb | g;
}
inline void dot(Canvas &c, int x, int y, uint32_t color, float part) {
  if (part <= 0 || x < 0 || y < 0 || x >= c.w || y >= c.h) return;
  uint32_t &p = c.pixels[size_t(y) * size_t(c.w) + size_t(x)];
  p = over(p, color, uint32_t(std::min(1.f, part) * 256));
}

// The part of each pixel an outline covers: every edge leaves its signed area in the row, and their running sum is the
// cover (contours that overlap count once).
struct Cover {
  int w = 0, h = 0;
  std::vector<float> a;
  void start(int width, int height) { w = width; h = height; a.assign(size_t(w + 2) * size_t(h), 0.f); }
  void edge(float x0, float y0, float x1, float y1) {
    if (y0 == y1) return;
    const float dir = y0 < y1 ? 1.f : -1.f;
    if (y0 > y1) { std::swap(x0, x1); std::swap(y0, y1); }
    const float slope = (x1 - x0) / (y1 - y0);
    float x = y0 < 0 ? x0 - y0 * slope : x0;
    for (int y = std::max(0, int(y0)); y < std::min(h, int(std::ceil(y1))); ++y) {
      const float dy = std::min(float(y + 1), y1) - std::max(float(y), y0);
      if (dy <= 0) continue;
      const float next = x + slope * dy, d = dy * dir, xa = std::clamp(std::min(x, next), 0.f, float(w)), xb = std::clamp(std::max(x, next), 0.f, float(w));
      float *row = a.data() + size_t(y) * size_t(w + 2);
      const int i0 = int(xa), i1 = int(std::ceil(xb));
      if (i1 <= i0 + 1) {
        const float m = 0.5f * (xa + xb) - float(i0);
        row[i0] += d - d * m; row[i0 + 1] += d * m;
      } else {
        const float s = 1 / (xb - xa), f0 = xa - float(i0), a0 = 0.5f * s * (1 - f0) * (1 - f0), f1 = xb - float(i1) + 1, am = 0.5f * s * f1 * f1;
        row[i0] += d * a0;
        if (i1 == i0 + 2) row[i0 + 1] += d * (1 - a0 - am);
        else {
          const float a1 = s * (1.5f - f0);
          row[i0 + 1] += d * (a1 - a0);
          for (int i = i0 + 2; i < i1 - 1; ++i) row[i] += d * s;
          row[i1 - 1] += d * (1 - (a1 + float(i1 - i0 - 3) * s) - am);
        }
        row[i1] += d * am;
      }
      x = next;
    }
  }
  template <class F> void each(F put) const {   // put(x, y, part) for every pixel touched
    for (int y = 0; y < h; ++y) {
      float sum = 0;
      const float *row = a.data() + size_t(y) * size_t(w + 2);
      for (int x = 0; x < w; ++x) { sum += row[x]; const float p = std::min(1.f, std::fabs(sum)); if (p > 0.004f) put(x, y, p); }
    }
  }
};

struct Glyph { int x = 0, y = 0, w = 0, h = 0; std::vector<uint8_t> part; };   // (x, y: its corner from the pen, y down)
Glyph makeGlyph(int k, int size) {
  const float s = float(size) / 1000;
  const int16_t *p = fontOutline + fontOutlineFirst[k], *end = fontOutline + fontOutlineFirst[k + 1];
  float left = 1e9f, right = -1e9f, top = 1e9f, bottom = -1e9f;
  for (const int16_t *q = p; q < end;) {
    const int kind = *q++, points = kind == 4 ? 0 : kind == 2 ? 2 : 1;
    for (int i = 0; i < points; ++i, q += 2) {
      left = std::min(left, float(q[0]) * s); right = std::max(right, float(q[0]) * s);
      top = std::min(top, -float(q[1]) * s); bottom = std::max(bottom, -float(q[1]) * s);
    }
  }
  Glyph g;
  if (right <= left) return g;   // (a space)
  g.x = int(std::floor(left)); g.y = int(std::floor(top));
  g.w = int(std::ceil(right)) - g.x; g.h = int(std::ceil(bottom)) - g.y;
  Cover cover;
  cover.start(g.w, g.h);
  const float ox = float(-g.x), oy = float(-g.y);
  float x = 0, y = 0, x0 = 0, y0 = 0;
  auto to = [&](float nx, float ny) { cover.edge(x, y, nx, ny); x = nx; y = ny; };
  auto at = [&](const int16_t *q, float &px, float &py) { px = float(q[0]) * s + ox; py = -float(q[1]) * s + oy; };
  while (p < end) {
    const int kind = *p++;
    float ax, ay, bx, by;
    if (kind == 4) { to(x0, y0); continue; }
    at(p, ax, ay); p += 2;
    if (kind == 0) { x = x0 = ax; y = y0 = ay; }
    else if (kind == 1) to(ax, ay);
    else {
      at(p, bx, by); p += 2;
      const float sx = x, sy = y;
      const int steps = std::clamp(int(std::sqrt(std::fabs(sx - 2 * ax + bx) + std::fabs(sy - 2 * ay + by)) * 2) + 1, 1, 16);
      for (int i = 1; i <= steps; ++i) {
        const float t = float(i) / float(steps), u = 1 - t;
        to(u * u * sx + 2 * u * t * ax + t * t * bx, u * u * sy + 2 * u * t * ay + t * t * by);
      }
    }
  }
  g.part.assign(size_t(g.w) * size_t(g.h), 0);
  cover.each([&](int px, int py, float v) { g.part[size_t(py) * size_t(g.w) + size_t(px)] = uint8_t(std::lround(v * 255)); });
  return g;
}
const Glyph &glyph(int k, int size) {
  static std::unordered_map<int, Glyph> kept;
  const int key = size * 128 + k;
  const auto it = kept.find(key);
  if (it != kept.end()) return it->second;
  if (kept.size() > 4096) kept.clear();   // (never in practice: a few sizes, the letters used)
  return kept.emplace(key, makeGlyph(k, size)).first->second;
}
int place(unsigned char ch) { return ch < 32 || ch > 126 ? '?' - 32 : ch - 32; }
int pixels(float size) { return std::max(4, int(std::lround(size))); }

// A ring (in 0: a disc): the pixels between, row by row
void round(Canvas &c, float cx, float cy, float r, float in, uint32_t color) {
  if (r <= 0) return;
  const float out2 = (r + .5f) * (r + .5f), full2 = r > .5f ? (r - .5f) * (r - .5f) : 0;
  const float hole2 = in > .5f ? (in - .5f) * (in - .5f) : 0, clear2 = in > 0 ? (in + .5f) * (in + .5f) : 0;
  for (int y = std::max(0, int(std::floor(cy - r - .5f))); y <= std::min(c.h - 1, int(std::ceil(cy + r + .5f))); ++y) {
    const float dy = float(y) + .5f - cy, dy2 = dy * dy;
    if (dy2 >= out2) continue;
    const float far = std::sqrt(out2 - dy2), near = hole2 > dy2 ? std::sqrt(hole2 - dy2) : 0;
    uint32_t *row = c.pixels.data() + size_t(y) * size_t(c.w);
    auto run = [&](int x0, int x1) {
      for (int x = std::max(0, x0); x < std::min(c.w, x1); ++x) {
        const float dx = float(x) + .5f - cx, d2 = dx * dx + dy2;
        if (d2 <= full2 && d2 >= clear2) { row[x] = color | 0xff000000u; continue; }
        const float d = std::sqrt(d2), part = std::clamp(r - d + .5f, 0.f, 1.f) - (in > 0 ? std::clamp(in - d + .5f, 0.f, 1.f) : 0.f);
        if (part > 0) row[x] = over(row[x], color, uint32_t(part * 256));
      }
    };
    const int a = int(std::floor(cx - far)), b = int(std::ceil(cx + far));
    if (near > 1) { run(a, int(std::ceil(cx - near))); run(int(std::floor(cx + near)), b); } else run(a, b);
  }
}
// A rounded box's four corners, `thick` of them (0: filled)
void corners(Canvas &c, int x, int y, int w, int h, int r, float thick, uint32_t color) {
  for (int j = 0; j < r; ++j)
    for (int i = 0; i < r; ++i) {
      const float dx = float(r - i) - .5f, dy = float(r - j) - .5f, d = std::sqrt(dx * dx + dy * dy);
      float part = std::clamp(float(r) - d + .5f, 0.f, 1.f);
      if (thick > 0) part -= std::clamp(float(r) - thick - d + .5f, 0.f, 1.f);
      if (part <= 0) continue;
      dot(c, x + i, y + j, color, part); dot(c, x + w - 1 - i, y + j, color, part);
      dot(c, x + i, y + h - 1 - j, color, part); dot(c, x + w - 1 - i, y + h - 1 - j, color, part);
    }
}
} // namespace

float smoothWidth(const std::string &s, float size, float track) {
  float w = 0;
  for (unsigned char ch : s) w += float(fontAdvance[place(ch)]) / 1000 + track;
  return s.empty() ? 0 : (w - track) * float(pixels(size));
}
void smoothText(Canvas &c, float x, float base, const std::string &s, float size, uint32_t color, float track) {
  const int px = pixels(size), by = int(std::lround(base));
  for (unsigned char ch : s) {
    const int k = place(ch);
    const Glyph &g = glyph(k, px);
    const int gx = int(std::lround(x)) + g.x, gy = by + g.y;
    const int x0 = std::max(0, -gx), x1 = std::min(g.w, c.w - gx);
    for (int j = std::max(0, -gy); j < std::min(g.h, c.h - gy); ++j) {
      uint32_t *row = c.pixels.data() + size_t(gy + j) * size_t(c.w) + gx;
      const uint8_t *part = g.part.data() + size_t(j) * size_t(g.w);
      for (int i = x0; i < x1; ++i) {
        const uint32_t a = part[i];
        if (a == 255) row[i] = color | 0xff000000u;
        else if (a) row[i] = over(row[i], color, a);
      }
    }
    x += (float(fontAdvance[k]) / 1000 + track) * float(px);
  }
}
void smoothBox(Canvas &c, float fx, float fy, float fw, float fh, float radius, uint32_t color) {
  const int x = int(std::lround(fx)), y = int(std::lround(fy)), w = std::max(1, int(std::lround(fw))), h = std::max(1, int(std::lround(fh)));
  const int r = std::clamp(int(std::lround(radius)), 0, std::min(w, h) / 2);
  c.rect(x, y + r, w, h - 2 * r, color);
  if (r <= 0) return;
  c.rect(x + r, y, w - 2 * r, r, color); c.rect(x + r, y + h - r, w - 2 * r, r, color);
  corners(c, x, y, w, h, r, 0, color);
}
void smoothFrame(Canvas &c, float fx, float fy, float fw, float fh, float radius, float thick, uint32_t color) {
  const int x = int(std::lround(fx)), y = int(std::lround(fy)), w = std::max(1, int(std::lround(fw))), h = std::max(1, int(std::lround(fh)));
  const int t = std::max(1, int(std::lround(thick))), r = std::min(std::max(int(std::lround(radius)), t), std::min(w, h) / 2);
  c.rect(x + r, y, w - 2 * r, t, color); c.rect(x + r, y + h - t, w - 2 * r, t, color);
  c.rect(x, y + r, t, h - 2 * r, color); c.rect(x + w - t, y + r, t, h - 2 * r, color);
  corners(c, x, y, w, h, r, float(t), color);
}
void smoothDisc(Canvas &c, float cx, float cy, float r, uint32_t color) { round(c, cx, cy, r, 0, color); }
void smoothRing(Canvas &c, float cx, float cy, float r, float thick, uint32_t color) { round(c, cx, cy, r, std::max(0.f, r - thick), color); }
void smoothLine(Canvas &c, float x0, float y0, float x1, float y1, float thick, uint32_t color) {
  const float half = std::max(.5f, thick / 2), reach = half + .5f, dx = x1 - x0, dy = y1 - y0, len2 = dx * dx + dy * dy;
  if (len2 < 1e-6f) { round(c, x0, y0, half, 0, color); return; }
  const float len = std::sqrt(len2);
  const int top = std::max(0, int(std::floor(std::min(y0, y1) - reach))), bottom = std::min(c.h - 1, int(std::ceil(std::max(y0, y1) + reach)));
  const float minX = std::min(x0, x1) - reach, maxX = std::max(x0, x1) + reach;
  const float wide = std::fabs(dy) > 1e-3f ? reach * len / std::fabs(dy) : 1e9f;   // (how far along the row the line reaches)
  for (int y = top; y <= bottom; ++y) {
    const float py = float(y) + .5f;
    float a = minX, b = maxX;
    if (wide < 1e8f) {
      const float at = x0 + (py - y0) * dx / dy;
      a = std::max(a, at - wide); b = std::min(b, at + wide);
      // (past an end: the round end reaches a little further than the line would)
      if (py < std::min(y0, y1) || py > std::max(y0, y1)) { const float ex = std::fabs(py - y0) < std::fabs(py - y1) ? x0 : x1; a = std::min(a, ex - reach); b = std::max(b, ex + reach); }
    }
    uint32_t *row = c.pixels.data() + size_t(y) * size_t(c.w);
    for (int x = std::max(0, int(std::floor(a))); x <= std::min(c.w - 1, int(std::ceil(b))); ++x) {
      const float px = float(x) + .5f, t = std::clamp(((px - x0) * dx + (py - y0) * dy) / len2, 0.f, 1.f);
      const float ex = px - x0 - t * dx, ey = py - y0 - t * dy, d2 = ex * ex + ey * ey;
      if (d2 >= reach * reach) continue;
      const float part = std::min(1.f, reach - std::sqrt(d2));
      row[x] = over(row[x], color, uint32_t(part * 256));
    }
  }
}
void smoothShape(Canvas &c, std::initializer_list<std::pair<float, float>> p, uint32_t color) {
  if (p.size() < 3) return;
  float left = 1e9f, right = -1e9f, top = 1e9f, bottom = -1e9f;
  for (const auto &q : p) { left = std::min(left, q.first); right = std::max(right, q.first); top = std::min(top, q.second); bottom = std::max(bottom, q.second); }
  const int ox = int(std::floor(left)), oy = int(std::floor(top));
  Cover cover;
  cover.start(int(std::ceil(right)) - ox, int(std::ceil(bottom)) - oy);
  auto was = *(p.end() - 1);
  for (const auto &q : p) { cover.edge(was.first - float(ox), was.second - float(oy), q.first - float(ox), q.second - float(oy)); was = q; }
  cover.each([&](int x, int y, float part) { dot(c, ox + x, oy + y, color, part); });
}
} // namespace amalthea
