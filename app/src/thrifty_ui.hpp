#pragma once
// THRIFTY's panel (thrifty.hpp), drawn for DRUMATIC's ROW page and GRANOLA's TRACK page alike.
#include "thrifty.hpp"
#include "ui.hpp"
#include <functional>
namespace amalthea {
struct ThriftyLook {
  uint32_t accent, hot, bright, dim, panel, line, ink;     // hot: the chosen control, a full tank, an accent
  float top = 182, tall = 216, low = 402, high = 302;      // the tank and the voices; the chosen one's controls
  bool playing = false;
  std::function<void(int param, float x, float y, float w, float h)> mark;   // over each control's cell (a lock, what moves it)
};
void thriftyPanel(Canvas &, const ThriftyPatch &, const ThriftyView &, int section, int cell, const ThriftyLook &);
// A value popup's bar: its choices, from its middle, or from the left.
void thriftyPopupBar(Canvas &, const ThriftyPatch &, int param, const ThriftyLook &, float x, float y, float w, float h);
} // namespace amalthea
