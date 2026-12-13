// SPDX-License-Identifier: GPL-3.0-or-later
// The REFINED look's drawing (smooth.hpp): what is covered, what is not, and nothing outside the canvas.
#include "smooth.hpp"
#include <cmath>
#include <iostream>
#include <stdexcept>
using namespace amalthea;
static void check(bool ok, const std::string &what) { if (!ok) throw std::runtime_error(what); }
// How much of the canvas is white, in pixels (white on black: a half covered one counts a half)
static double covered(const Canvas &c) { double s = 0; for (auto p : c.pixels) s += double(p & 255) / 255; return s; }
static Canvas black(int w = 400, int h = 300) { Canvas c(w, h); c.rect(0, 0, w, h, 0); return c; }
static bool near(double a, double b, double by) { return std::fabs(a - b) <= by; }
int main() {
  try {
    constexpr uint32_t white = 0xffffff;
    { auto c = black(); smoothDisc(c, 100.3f, 90.7f, 40, white); check(near(covered(c), M_PI * 1600, 30), "a disc's area"); check((c.pixels[90 * 400 + 100] & 255) == 255, "filled"); }
    { auto c = black(); smoothRing(c, 100, 90, 40, 4, white); check(near(covered(c), M_PI * (1600 - 1296), 25), "a ring's area"); check((c.pixels[90 * 400 + 100] & 255) == 0, "empty inside"); }
    { auto c = black(); smoothLine(c, 20, 20, 320, 220, 6, white); check(near(covered(c), std::hypot(300, 200) * 6 + M_PI * 9, 60), "a line's area"); }
    { auto c = black(); smoothLine(c, 20, 50, 320, 50, 6, white); check(near(covered(c), 300 * 6 + M_PI * 9, 20), "a level line's"); }
    { auto c = black(); smoothLine(c, 50, 20, 50, 220, 6, white); check(near(covered(c), 200 * 6 + M_PI * 9, 20), "an upright line's"); }
    { auto c = black(); smoothBox(c, 20, 30, 200, 100, 10, white); check(near(covered(c), 20000 - (4 - M_PI) * 100, 12), "a rounded box's area"); check((c.pixels[30 * 400 + 20] & 255) == 0, "its corner is cut"); }
    { auto c = black(); smoothFrame(c, 20, 30, 200, 100, 6, 3, white); check(near(covered(c), 200 * 100 - 194 * 94 - (4 - M_PI) * (36 - 9), 12), "a frame's area"); check((c.pixels[80 * 400 + 100] & 255) == 0, "empty inside"); }
    { auto c = black(); smoothShape(c, {{20, 20}, {120, 70}, {20, 120}}, white); check(near(covered(c), 5000, 30), "a triangle's area"); }
    // text: each letter there, as wide as it says, inside its line
    for (float size : {22.f, 46.f, 104.f}) {
      for (char ch = 33; ch < 127; ++ch) {
        auto c = black();
        smoothText(c, 100, 150, std::string(1, ch), size, white);
        const double a = covered(c);
        check(a > size * size * .004 && a < size * size * .6, std::string("drawn: ") + ch);
        for (int y = 0; y < c.h; ++y) for (int x = 0; x < c.w; ++x)
          if (c.pixels[size_t(y * c.w + x)] & 255) check(float(x) > 100 - size * .12f && float(x) < 100 + smoothWidth(std::string(1, ch), size) + size * .12f && float(y) > 150 - size && float(y) < 150 + size * .35f, std::string("in its place: ") + ch);
      }
      { auto c = black(); smoothText(c, 100, 150, "I", size, white); check((c.pixels[size_t((150 - int(size * .35f)) * 400 + 100 + int(size * .135f))] & 255) > 200, "a stem is solid"); }
      { auto c = black(); smoothText(c, 100, 150, "O", size, white); const int mid = 100 + int(smoothWidth("O", size) / 2); check((c.pixels[size_t((150 - int(size * .345f)) * 400 + mid)] & 255) == 0, "an O is open"); }
      check(smoothWidth("IIII", size) < smoothWidth("MMMM", size), "proportional");
    }
    check(smoothWidth("", 40) == 0, "nothing is as wide as nothing");
    // over the edges, and of no size: nothing is written outside
    { auto c = black(60, 40);
      smoothText(c, -30, 20, "AMALTHEA", 46, white); smoothText(c, 20, 60, "A", 104, white); smoothText(c, 500, 20, "A", 46, white);
      smoothDisc(c, 0, 0, 30, white); smoothDisc(c, 60, 40, 500, white); smoothRing(c, -5, 20, 20, 3, white); smoothLine(c, -100, -50, 200, 90, 8, white);
      smoothLine(c, 10, 10, 10, 10, 4, white); smoothBox(c, -10, -10, 30, 30, 6, white); smoothBox(c, 50, 30, 40, 40, 6, white); smoothFrame(c, -10, -10, 100, 100, 6, 4, white);
      smoothBox(c, 5, 5, 1, 1, 6, white); smoothDisc(c, 10, 10, 0, white); smoothShape(c, {{-10, -10}, {90, 20}, {20, 90}}, white);
      for (auto p : c.pixels) check(p >> 24 == 255, "opaque"); }
    std::cout << "smooth tests passed\n";
  } catch (const std::exception &x) { std::cerr << "FAILED: " << x.what() << "\n"; return 1; }
}
