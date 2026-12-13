#pragma once
// The REFINED look's drawing (docs/LOOK.md): text at its own size from the font's outlines, and round shapes, all with
// smooth edges. For every appliance; ATTIC is the first. In pixels of the canvas. One thread only (the screen's).
#include "ui.hpp"
#include <initializer_list>
#include <string>
#include <utility>
namespace amalthea {
// Text: `size` the em in pixels (a capital is 0.69 of it), `base` the line it stands on. Each glyph is worked out once
// a size and kept. track: more between the letters, in ems.
constexpr float SmoothTrack = 0.02f;
float smoothWidth(const std::string &, float size, float track = SmoothTrack);
void smoothText(Canvas &, float x, float base, const std::string &, float size, uint32_t color, float track = SmoothTrack);
void smoothBox(Canvas &, float x, float y, float w, float h, float radius, uint32_t color);
void smoothFrame(Canvas &, float x, float y, float w, float h, float radius, float thick, uint32_t color);
void smoothDisc(Canvas &, float cx, float cy, float r, uint32_t color);
void smoothRing(Canvas &, float cx, float cy, float r, float thick, uint32_t color);   // (r: its outside)
void smoothLine(Canvas &, float x0, float y0, float x1, float y1, float thick, uint32_t color);   // (round ends)
void smoothShape(Canvas &, std::initializer_list<std::pair<float, float>> corners, uint32_t color);   // (a filled polygon)
} // namespace amalthea
