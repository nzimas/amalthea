// THRIFTY's panel: the SUPPLY as a tank that empties and fills as the kit drinks, and the five voices beside it, each the
// curve of its step, its loop and the volts it is getting; beneath, large, the controls of the chosen one.
#include "thrifty_ui.hpp"
#include <algorithm>
#include <cmath>
namespace amalthea {
namespace {
struct Pen {
  Canvas &c; const ThriftyLook &k; const float S = c.w / 1024.f;
  int X(float n) const { return int(n * S); }
  void box(float x, float y, float w, float h, uint32_t col) { c.rect(X(x), X(y), std::max(1, X(w)), std::max(1, X(h)), col); }
  void frame(float x, float y, float w, float h, float t, uint32_t col) { box(x, y, w, t, col); box(x, y + h - t, w, t, col); box(x, y, t, h, col); box(x + w - t, y, t, h, col); }
  void text(float x, float y, float w, const std::string &s, int size, uint32_t col) { c.textFit(X(x), X(y), X(w), s, X(float(size)), col); }
  void centre(float x, float y, float w, const std::string &s, int size, uint32_t col) {
    size = std::min(size, int((w - 8) * 32 / (24 * std::max<size_t>(1, s.size()))));
    text(x + (w - float(s.size()) * size * 24 / 32) / 2, y, w, s, size, col);
  }
  void disc(float x, float y, float r, uint32_t col) {
    const float cx = x * S, cy = y * S, q = r * S;
    for (int dy = int(-q - 1); dy <= int(q + 1); ++dy) if (const float h = q * q - dy * dy; h > 0) { const int w = int(std::sqrt(h)); c.rect(int(cx) - w, int(cy) + dy, w * 2 + 1, 1, col); }
  }
  void knob(float cx, float cy, float rad, float v, bool on, float glow) {
    if (glow > .02f) disc(cx, cy, rad + 7, glow > .5f ? k.accent : 0x6a3010);
    disc(cx, cy, rad + 3, on ? k.hot : k.line); disc(cx, cy, rad, on ? 0x2b2219 : 0x15171a);
    for (int t = 0; t < 7; ++t) { const float a = (135 + t * 45) * 3.14159265f / 180; box(cx + std::cos(a) * (rad + 10) - 2, cy + std::sin(a) * (rad + 10) - 2, 4, 4, k.dim); }
    const float a = (135 + std::clamp(v, 0.f, 1.f) * 270) * 3.14159265f / 180;
    for (float q = 0; q <= rad * .9f; q += .5f) box(cx + std::cos(a) * q - 3.5f, cy + std::sin(a) * q - 3.5f, 7, 7, on ? k.hot : k.accent);
  }
  void chip(float x, float y, float w, float h, const std::string &v, bool on, bool lit) {
    box(x, y, w, h, lit ? k.accent : on ? 0x2b2219 : 0x15171a); frame(x, y, w, h, 3, on ? k.hot : k.line);
    centre(x, y + h / 2 - 16, w, v, 30, lit ? k.ink : on ? k.bright : 0xc0c6cc);
  }
};
}
void thriftyPanel(Canvas &canvas, const ThriftyPatch &p, const ThriftyView &tv, int section, int cell, const ThriftyLook &k) {
  Pen q{canvas, k};
  section = std::clamp(section, 0, ThriftySections - 1);
  const float ty = k.top, hh = k.tall;
  const float full = std::clamp(tv.tank / ThriftyKit::Top, 0.f, 1.f), low = std::clamp(tv.lowest / ThriftyKit::Top, 0.f, 1.f);
  const uint32_t water = full > .6f ? k.hot : full > .3f ? k.accent : 0xff4020;
  {   // the tank: as full as it is now, a mark at its lowest of late
    const float x = 24, w = 216, vx = x + 20, vy = ty + 46, vw = w - 40, vh = hh - 62; const bool on = section == 0;
    q.box(x, ty, w, hh, on ? 0x221a14 : k.panel); q.frame(x, ty, w, hh, on ? 4 : 2, on ? k.accent : k.line);
    q.text(x + 14, ty + 10, w - 28, "SUPPLY", 28, on ? k.bright : k.dim);
    q.box(vx, vy, vw, vh, k.ink);
    q.box(vx, vy + vh * (1 - full), vw, std::max(2.f, vh * full), water);
    for (int i = 1; i < 5; ++i) q.box(vx, vy + vh * float(i) / 5, 16, 3, 0x5a6068);
    q.box(vx, std::min(vy + vh - 4, vy + vh * (1 - low)), vw, 4, 0xff4020);
    q.frame(vx, vy, vw, vh, 4, on ? k.bright : 0xa8aeb5);
  }
  for (int v = 0; v < ThriftyVoices; ++v) {
    const float w = 148, x = 244 + 152 * float(v), px = x + 12, pw = w - 40, cy = ty + 48, ch = hh - 124;
    const bool on = section == v + 1, plays = p.of(v, TvOn) != 0;
    q.box(x, ty, w, hh, on ? 0x221a14 : k.panel); q.frame(x, ty, w, hh, on ? 4 : 2, on ? k.accent : k.line);
    q.text(x + 12, ty + 10, w - 42, thriftyVoiceName(v), 28, !plays ? k.line : on ? k.bright : k.dim);
    q.disc(x + w - 18, ty + 22, 9, tv.led[size_t(v)] > .1f ? 0xffd0a0 : 0x3a2014);
    // the curve of an accented step: as long as its GATE, a step at least
    const auto play = thriftyPlay(p, v, -1, 1); const int span = std::max(256, play.gate * 8), bars = int(pw / 4);
    for (int i = 0; i < bars; ++i) {
      int top = 0; for (int t = i * span / bars; t < (i + 1) * span / bars; ++t) top = std::max(top, thriftyCurve(t, play.gate, play.poke, play.tilt, play.melt, play.chop));
      if (const float tall = ch * float(top) / 255; tall >= 1) q.box(px + float(i) * 4, cy + ch - tall, 3, tall, !plays ? k.line : on ? k.accent : 0xa8aeb5);
    }
    q.box(px, cy + ch + 1, pw, 2, k.line);
    // its volts
    const float volts = std::clamp(tv.volts[size_t(v)] / ThriftyKit::Top, 0.f, 1.f);
    q.box(x + w - 22, cy, 10, ch, k.ink); if (volts > .02f) q.box(x + w - 22, cy + ch * (1 - volts), 10, ch * volts, water);
    // its loop
    const int n = thriftyLength(p, v), across = std::min(n, 16); const float cw = (w - 24) / float(across), sh = n > 16 ? 22.f : 46.f;
    for (int i = 0; i < n; ++i) {
      const int st = thriftyPlays(p, v, i) ? 1 + thriftyStepAt(p, v, i).accent : 0; const float tall = sh * (st == 2 ? 1.f : st ? .66f : .16f);
      q.box(px + cw * float(i % 16), ty + hh - 62 + float(i / 16) * (sh + 4) + sh - tall, std::max(3.f, cw - 2), tall, i == tv.at[size_t(v)] && k.playing ? 0xffffff : !plays ? k.line : st == 2 ? k.hot : st ? k.accent : 0x3a3f45);
    }
  }
  // ---- the chosen part's controls
  q.box(24, k.low, 976, k.high, k.panel); q.box(24, k.low, 976, 4, k.accent);
  int list[ThriftyCells]; const int count = thriftySectionControls(section, list), at = std::clamp(cell, 0, count - 1), lines = (count + 4) / 5;
  const float cw = 976 / 5.f, ch = (k.high - 8) / float(lines);
  for (int i = 0; i < count; ++i) {
    const int c = list[i], voice = thriftyParamVoice(c), kind = thriftyParamKind(c); const bool on = i == at, quiet = voice >= 0 && kind != TvOn && !p.of(voice, TvOn);
    const float x = 24 + float(i % 5) * cw, y = k.low + 6 + float(i / 5) * ch, my = y + (ch - 34) / 2;
    if (on) { q.box(x + 3, y + 1, cw - 6, ch - 3, 0x221a14); q.frame(x + 3, y + 1, cw - 6, ch - 3, 3, k.accent); }
    const std::string t = thriftyParamText(p, c);
    if (thriftyParamListed(c)) q.chip(x + 24, my - 22, cw - 48, 44, t, on, voice >= 0 && p.v[size_t(c)]);
    else {
      const float rad = std::min(cw * .2f, ch * .26f), glow = voice < 0 ? (c == TqThrift || c == TqTank ? 1 - full : 0) : kind == TvGate ? tv.led[size_t(voice)] : 0;
      q.knob(x + 52, my, rad, thriftyBar(p, c), on && !quiet, quiet || !k.playing ? 0 : glow);
      q.text(x + 62 + rad, my - 17, cw - rad - 70, t, 36, quiet ? k.line : on ? k.hot : k.bright);
    }
    q.centre(x + 6, y + ch - 30, cw - 12, thriftyParamLabel(c), 24, quiet ? k.line : on ? k.bright : k.dim);
    if (k.mark) k.mark(c, x, y, cw, ch);
  }
}
void thriftyPopupBar(Canvas &c, const ThriftyPatch &p, int param, const ThriftyLook &k, float x, float y, float w, float h) {
  Pen q{c, k}; const int choices = thriftyParamListed(param) ? thriftyParamMax(param) + 1 : 0; const float bar = thriftyBar(p, param);
  q.box(x, y, w, h, k.line);
  if (choices) for (int i = 0; i < choices; ++i) q.box(x + float(i) * w / float(choices) + 2, y, w / float(choices) - 4, h, i == p.v[size_t(param)] ? k.accent : 0x3a3f45);
  else if (thriftyParamCentred(param)) { q.box(x + w / 2 + std::min(0.f, (bar - .5f) * w), y, std::max(6.f, std::fabs(bar - .5f) * w), h, k.accent); q.box(x + w / 2 - 2, y - 8, 4, h + 16, k.dim); }
  else q.box(x, y, std::max(6.f, bar * w), h, k.accent);
}
} // namespace amalthea
