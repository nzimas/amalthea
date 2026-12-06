// DRUMATIC's screens (docs/DRUMATIC.md): eight ROWS across the top (their steps, their hits, the cables between the
// rows that listen to each other), the selected row's rack beneath. Gunmetal, steel and a molten orange; hazard
// stripes. Big type, no instructions.
#include "core.hpp"
#include "drumatic.hpp"
#include "ui.hpp"
#include <algorithm>
#include <cmath>
namespace amalthea {
namespace {
void disc(Canvas &c, float cx, float cy, float r, uint32_t col) {
  for (int y = int(cy - r - 1); y <= int(cy + r + 1); ++y)
    for (int x = int(cx - r - 1); x <= int(cx + r + 1); ++x) { const float dx = x + .5f - cx, dy = y + .5f - cy; if (dx * dx + dy * dy <= r * r) c.rect(x, y, 1, 1, col); }
}
void thick(Canvas &c, float x0, float y0, float x1, float y1, float t, uint32_t col) {
  const float len = std::max(std::fabs(x1 - x0), std::fabs(y1 - y0));
  const int steps = std::max(1, int(len));
  for (int k = 0; k <= steps; ++k) { const float q = float(k) / float(steps); c.rect(int(x0 + (x1 - x0) * q - t / 2), int(y0 + (y1 - y0) * q - t / 2), std::max(1, int(t)), std::max(1, int(t)), col); }
}
}

// DRUMATIC's mark: a hex nut round a struck pad, eight steps beneath, in a size x size square.
void drawDrumaticMark(Canvas &c, int x, int y, int size, uint32_t accent) {
  const float u = size / 128.f;
  const uint32_t steel = 0xc9ced3, dark = 0x2a2e33;
  const float cx = x + 64 * u, cy = y + 50 * u, R = 44 * u;
  for (int py = int(cy - R); py <= int(cy + R); ++py)
    for (int px = int(cx - R); px <= int(cx + R); ++px) {
      const float dx = std::fabs(px + .5f - cx), dy = std::fabs(py + .5f - cy);
      const bool hex = dy <= R * .866f && dx * .866f + dy * .5f <= R * .866f;   // a flat-topped hexagon
      if (!hex) continue;
      const float d = std::sqrt(dx * dx + dy * dy);
      c.rect(px, py, 1, 1, d < 22 * u ? accent : d < 27 * u ? dark : steel);
    }
  disc(c, cx, cy, 8 * u, 0xf6f1e7);
  for (int k = 0; k < 8; ++k) {
    const bool hit = k == 0 || k == 3 || k == 4 || k == 6;
    c.rect(int(x + (8 + k * 14.5f) * u), int(y + (hit ? 102 : 108) * u), std::max(2, int(11 * u)), std::max(2, int((hit ? 20 : 14) * u)), hit ? accent : steel);
  }
}

void drawDrumaticUI(Canvas &c, const Editor &e) {
  c.rect(0, 0, c.w, c.h, 0);
  if (!e.drumatic) return;
  const auto &g = *e.drumatic;
  const float S = c.w / 1024.f;
  auto X = [&](float n) { return int(n * S); };
  auto box = [&](float x, float y, float w, float h, uint32_t col) { c.rect(X(x), X(y), std::max(1, X(w)), std::max(1, X(h)), col); };
  auto frame = [&](float x, float y, float w, float h, float t, uint32_t col) { box(x, y, w, t, col); box(x, y + h - t, w, t, col); box(x, y, t, h, col); box(x + w - t, y, t, h, col); };
  auto text = [&](float x, float y, float w, const std::string &s, int size, uint32_t col) { c.textFit(X(x), X(y), X(w), s, X(float(size)), col); };
  auto centre = [&](float x, float y, float w, const std::string &s, int size, uint32_t col) {
    size = std::min(size, int((w - 8) * 32 / (24 * std::max<size_t>(1, s.size()))));
    text(x + (w - float(s.size()) * size * 24 / 32) / 2, y, w, s, size, col);
  };
  constexpr uint32_t accent = DrumaticAccent, bright = 0xe8ecef, dim = 0x7d868f, panel = 0x1a1d21, line = 0x343a41, ink = 0x0c0d0f, hazard = 0xf2c230, chosen = 0x2b2219;
  // hazard stripes: a band of yellow and black diagonals
  auto stripes = [&](float x, float y, float w, float h) {
    box(x, y, w, h, ink);
    for (float k = -h; k < w; k += 24) for (int r = 0; r < int(h); ++r) { const float sx = x + k + r; if (sx >= x && sx + 12 <= x + w) box(sx, y + r, 12, 1, hazard); }
  };
  const int sel = g.selected;
  const auto &r = g.row[size_t(sel)];
  const bool popup = !e.notice.empty();

  // ---- the rows: a plate each, its number big, its steps, a lamp that flashes on each hit; the cables above
  auto rows = [&](float y, bool cables) {
    constexpr float w = 118, gap = 4;
    auto left = [&](int k) { return 24 + k * (w + gap); };
    for (int k = 0; k < DrumaticRows; ++k) {
      const auto &rw = g.row[size_t(k)];
      const auto &v = g.view[size_t(k)];
      const float x = left(k);
      const bool on = k == sel, heard = g.audible(k);
      box(x, y, w, 118, on ? accent : panel);
      box(x, y, w, 4, on ? hazard : line);
      // screws
      for (int s = 0; s < 2; ++s) disc(c, X(s ? x + w - 9 : x + 9), X(y + 12), X(3), on ? ink : 0x5a6068);
      centre(x + 18, y + 6, w - 36, std::to_string(k + 1), 44, on ? ink : heard ? bright : dim);
      // the hit lamp
      const float hit = std::clamp(g.hit[size_t(k)], 0.f, 1.f);
      disc(c, X(x + w - 18), X(y + 34), X(8), on ? (hit > .05f ? 0xffffff : 0x5a2a10) : (hit > .05f ? accent : 0x3a2014));
      if (hit > .05f) disc(c, X(x + w - 18), X(y + 34), X(8 * hit), on ? ink : 0xffd0a0);
      if (rw.playing) for (int q = 0; q < 20; ++q) box(x + 10, y + 26 + q, 1 + (q < 10 ? q : 20 - q) * 1.1f, 1, on ? ink : accent);
      // the steps: what its SEQ plays (the one playing lit)
      const int n = std::min(v.drumLength, 32);
      if (n > 0) {
        const float sw = (w - 12) / float(std::min(n, 16));
        for (int s = 0; s < n; ++s) {
          const int col = s % 16, line2 = s / 16;
          const int st = v.drum[size_t(s)];
          const float hh = st == 2 ? 14.f : st ? 9.f : 3.f;
          const uint32_t lit = on ? ink : accent, mid = on ? 0x6a2a08 : 0x9aa2aa, rest = on ? 0xb8501a : 0x2a2f35;
          box(x + 6 + col * sw, y + 76 + line2 * 18 - hh, std::max(1.f, sw - 1.5f), hh, s == v.drumStep && rw.playing ? lit : st ? mid : rest);
        }
      }
      // its role, small, at the foot; muted: a bar across
      const float m = std::min(1.f, g.meter[size_t(k)] * 1.4f);
      if (m > .01f) box(x + 6, y + 108, (w - 12) * m, 5, on ? ink : accent);
      if (!heard) box(x + 8, y + 56, w - 16, 4, on ? ink : 0x8a3020);
      // PERFORMANCE: whose steps it plays (SHUFFLE), a twist (a frame), the WOBBLE (a wave across it)
      if (g.perf) {
        const int src = g.perfSource[size_t(k)];
        if (src >= 0) { box(x + 4, y + 80, 44, 34, hazard); centre(x + 4, y + 80, 44, std::to_string(src + 1), 30, ink); }
        if (g.perfTwisted >> k & 1) frame(x, y, w, 118, 5, hazard);
        if (g.perfGated >> k & 1) for (int q = 0; q < 5; ++q) box(x + 4, y + 6 + q * 23, w - 8, 13, 0x14171a);   // GATE: shut
        if (g.perfWobbling >> k & 1) {
          const float ph = float(g.beat) * 6.2831853f;
          float lx = x + 8, ly = y + 46;
          for (int q = 1; q <= 24; ++q) {
            const float xx = x + 8 + (w - 16) * q / 24.f, yy = y + 46 + 9 * std::sin(q * .55f + ph * (1 + k % 3));
            thick(c, lx * S, ly * S, xx * S, yy * S, 3 * S, on ? ink : hazard);
            lx = xx; ly = yy;
          }
        }
      }
    }
    if (!cables) return;
    // the cables: from the row a row listens to, over the plates, plugged into its top
    int lane = 0;
    for (int k = 0; k < DrumaticRows; ++k) {
      const uint32_t mask = drumaticListensTo(g.row[size_t(k)]);
      for (int j = 0; j < DrumaticRows; ++j) {
        if (!(mask >> j & 1) || j == k) continue;
        const float x0 = left(j) + w * .5f + 10, x1 = left(k) + w * .5f - 10, top = y - 4;
        const float lift = 12 + 6 * (lane++ % 3) + std::fabs(x1 - x0) * .02f;
        const uint32_t col = k == sel || j == sel ? hazard : 0xb0763a;
        float lx = x0, ly = top;
        for (int s = 1; s <= 30; ++s) {
          const float q = s / 30.f, xx = x0 + (x1 - x0) * q, yy = top - lift * 4 * q * (1 - q);
          thick(c, lx * S, ly * S, xx * S, yy * S, 4 * S, col);
          lx = xx; ly = yy;
        }
        disc(c, X(x0), X(top), X(5), col); disc(c, X(x1), X(top), X(5), col);
      }
    }
  };

  // ---- a panel's knob (its marks round it, its pointer, a glow when its envelope runs) and a switch's chip
  auto knob = [&](float cx, float cy, float rad, float v, bool on, float glow) {
    if (glow > .02f) disc(c, X(cx), X(cy), X(rad + 7), glow > .5f ? accent : 0x6a3010);
    disc(c, X(cx), X(cy), X(rad + 3), on ? hazard : line);
    disc(c, X(cx), X(cy), X(rad), on ? 0x2b2219 : 0x15171a);
    for (int t = 0; t < 7; ++t) {   // the seven marks round it
      const float a = (135 + t * 45) * 3.14159265f / 180;
      box(cx + std::cos(a) * (rad + 10) - 2, cy + std::sin(a) * (rad + 10) - 2, 4, 4, dim);
    }
    const float a = (135 + std::clamp(v, 0.f, 1.f) * 270) * 3.14159265f / 180;
    thick(c, cx * S, cy * S, (cx + std::cos(a) * rad * .9f) * S, (cy + std::sin(a) * rad * .9f) * S, 7 * S, on ? hazard : accent);
  };
  auto chip = [&](float x, float y, float w, float h, const std::string &v, bool on, bool lit) {
    box(x, y, w, h, lit ? accent : on ? 0x2b2219 : 0x15171a);
    frame(x, y, w, h, 3, on ? hazard : line);
    centre(x, y + h / 2 - 16, w, v, 30, lit ? ink : on ? bright : 0xc0c6cc);
  };
  // ---- BDSM's panel (the ROW page when the session plays BDSM): six sections in two rows, as the instrument's front
  // panel is grouped (OSCILLATOR, FILTER, VOLUME, EFFECT above; SEQUENCER, PATCH below). Knobs point where they are;
  // the envelopes glow in their DECAY knobs; the loop runs round the STEPS knob.
  auto bdsmPanel = [&] {
    const auto &bd = r.bd;const auto &bv = g.bdView[size_t(sel)];
    const int section = std::clamp(int(g.bdSection[size_t(sel)]), 0, BdsmSections - 1);
    int chosenList[8];const int chosenN = bdsmSectionControls(section, chosenList);
    const int chosen = chosenList[std::clamp(int(g.bdCell[size_t(sel)][size_t(section)]), 0, chosenN - 1)];
    static const char *label[BdsmParams] = {"WAVE", "PITCH", "DECAY", "AMOUNT", "NOISE", "MODE", "CUTOFF", "RESO", "DECAY", "AMOUNT", "DECAY", "VOLUME",
                                            "EFFECT", "MODE", "AMOUNT", "MIX", "STEPS", "LENGTHS", "SKIPS", "MOD TO", "STEP MOD", "ASSIGN", "TEMPO", "CABLE 1", "CABLE 2"};
    // a control in its cell: a knob, or a switch shown as a chip with its setting
    auto control = [&](int k, float x, float y, float w, float h) {
      const bool on = k == chosen;
      const float cx = x + w / 2;
      if (on) box(x + 2, y + 2, w - 4, h - 4, chosen == k ? 0x221a14 : panel);
      const bool sw = bdsmParamSteps(k) && k != BpSteps && k != BpTempo;
      if (sw) {   // (short names on the chips; the popup says it whole)
        static const char *effect[BdsmEffects] = {"DIST", "OSC 2", "PHASE", "FLANGE", "CHORUS"};
        static const char *cables[BdsmCables] = {"-", "CLK>TRIG", "CLK>PITCH", "CLK>NOISE", "CLK>CUT", "MOD>PITCH", "MOD>NOISE", "MOD>CUT",
                                                 "TRG>PITCH", "TRG>NOISE", "TRG>CUT", "CLK>IN", "DEAD IN"};
        std::string v = bdsmParamText(bd, k);
        if (k == BpAltSteps) v = bd.v[BpAltSteps] ? "ODD" : "EVEN";
        if (k == BpEffect) v = effect[std::clamp(int(bd.v[BpEffect]), 0, BdsmEffects - 1)];
        if (k == BpFxMode) v = bd.v[BpFxMode] ? "RUST" : "CORR";
        if (k == BpCable1 || k == BpCable2) v = cables[std::clamp(int(bd.v[size_t(k)]), 0, BdsmCables - 1)];
        chip(x + 8, y + h / 2 - 34, w - 16, 50, v, on, false);
      } else {
        float glow = 0;
        if (k == BpPitchDecay) glow = bv.pitch; else if (k == BpCutoffDecay) glow = bv.cutoff; else if (k == BpDecay) glow = bv.volume;
        knob(cx, y + h / 2 - 12, std::min(w, h) * .26f, bdsmBar(bd, k), on, glow);
      }
      centre(x, y + h - 34, w, label[k], 28, on ? hazard : dim);
    };
    struct Sec { float x, y, w, h; int cols; };
    const Sec sec[BdsmSections] = {{24, 182, 230, 264, 2}, {258, 182, 330, 264, 3}, {592, 182, 150, 264, 1}, {746, 182, 254, 264, 2},
                                   {24, 452, 620, 252, 0}, {648, 452, 352, 252, 2}};
    for (int q = 0; q < BdsmSections; ++q) {
      const auto &z = sec[q];
      box(z.x, z.y, z.w, z.h, panel);
      box(z.x, z.y, z.w, 4, q == section ? accent : line);
      if (q == section) frame(z.x, z.y, z.w, z.h, 4, accent);
      text(z.x + 12, z.y + 10, z.w - 24, bdsmSectionName(q), 28, q == section ? accent : dim);
      int list[8];const int count = bdsmSectionControls(q, list);
      if (q == 4) {   // the SEQUENCER: the STEPS knob big, its loop round it; the two lamps; SKIPS, MOD TO, STEP MOD, TEMPO
        const float cx = z.x + 130, cy = z.y + 138, rad = 50;
        const int n = std::clamp(bv.length, 0, BdsmLoopMax);
        for (int i = 0; i < n; ++i) {   // the loop: a lamp per step round the knob (lit: a hit; the one playing white)
          const float a = (-90 + i * 360.f / n) * 3.14159265f / 180, rr = rad + 28;
          const int st = bv.steps[size_t(i)];
          const uint32_t col = i == bv.step && r.playing ? 0xffffff : st == 2 ? hazard : st ? accent : 0x2a2f35;
          disc(c, X(cx + std::cos(a) * rr), X(cy + std::sin(a) * rr), X(st ? 7.f : 4.f), col);
        }
        knob(cx, cy, rad, bdsmBar(bd, BpSteps), chosen == BpSteps, 0);
        centre(cx - 50, cy - 20, 100, bdsmParamText(bd, BpSteps), 40, chosen == BpSteps ? hazard : bright);
        // the lamps: TRIGGER (left), CLOCK (right), by the section's name
        disc(c, X(z.x + z.w - 64), X(z.y + 24), X(11), bv.trigLed > .1f ? 0xff4020 : 0x3a1a14);
        disc(c, X(z.x + z.w - 30), X(z.y + 24), X(11), bv.clockLed > .1f ? 0xffffff : 0x30343a);
        const int rest[4] = {BpSkips, BpModDest, BpModAmount, BpTempo};
        for (int i = 0; i < 4; ++i) control(rest[i], z.x + 250 + (i % 2) * 185, z.y + 40 + (i / 2) * 106, 185, 106);
        continue;
      }
      const int rowsN = (count + z.cols - 1) / z.cols;
      const float cw = z.w / z.cols, ch = (z.h - 40) / rowsN;
      for (int i = 0; i < count; ++i) control(list[i], z.x + (i % z.cols) * cw, z.y + 40 + (i / z.cols) * ch, cw, ch);
    }
  };

  // ---- GLEETCH's panel (the ROW page when the session plays GLEETCH): Ephemere's modules above (OSC, FILTER, AMP ENV,
  // PITCH ENV), OUT, RHYTHM and GLITCH below. Under each knob that has one, its RANDOM range as Ephemere shows it: a
  // little bar from the middle, right for upward, left for downward. The envelopes glow in their RELEASE knobs; the loop
  // runs round the STEPS knob.
  auto gleetchPanel = [&] {
    const auto &gl = r.gl;const auto &gv = g.glView[size_t(sel)];
    const int section = std::clamp(int(g.glSection[size_t(sel)]), 0, GleetchSections - 1);
    int chosenList[8];const int chosenN = gleetchSectionControls(gl, section, chosenList);
    const int chosen = chosenList[std::clamp(int(g.glCell[size_t(sel)][size_t(section)]), 0, chosenN - 1)];
    auto control = [&](int k, float x, float y, float w, float h) {
      const bool on = k == chosen;
      const float cx = x + w / 2;
      if (on) box(x + 2, y + 2, w - 4, h - 4, 0x221a14);
      const int steps = gleetchParamSteps(k);
      if (steps && steps <= 8) chip(x + 8, y + h / 2 - 38, w - 16, 50, k == GpFeedMode ? std::to_string(gl.v[GpFeedMode] + 1) : gleetchParamText(gl, k), on, k == GpPitchLoop && gl.v[GpPitchLoop] && gv.pitch > .05f);
      else if (steps) centre(x, y + h / 2 - 40, w, gleetchParamText(gl, k), 40, on ? hazard : bright);   // a note: its name, big
      else {
        float glow = 0;
        if (k == GpRelease) glow = gv.amp; else if (k == GpPitchRelease) glow = gv.pitch;
        const float rad = std::min(w, h) * .23f;
        knob(cx, y + h / 2 - 16, rad, gleetchBar(gl, k), on, glow);
      }
      if (gleetchHasRange(k)) {   // the RANDOM range
        const float bw = w - 28, bx = x + 14, by = y + h - 46, mid = bx + bw / 2, a = gl.range[size_t(k)] / float(GleetchKnob);
        box(bx, by + 3, bw, 4, line);
        if (a != 0) box(a > 0 ? mid : mid + a * bw / 2, by, std::max(4.f, std::fabs(a) * bw / 2), 10, on ? hazard : accent);
        box(mid - 1, by - 2, 2, 14, dim);
      }
      centre(x, y + h - 34, w, gleetchParamLabel(k), 28, on ? hazard : dim);
    };
    struct Sec { float x, y, w, h; };
    const Sec sec[GleetchSections] = {{24, 182, 340, 264}, {368, 182, 208, 264}, {580, 182, 208, 264}, {792, 182, 208, 264},
                                      {24, 452, 290, 252}, {318, 452, 348, 252}, {670, 452, 330, 252}};
    for (int q = 0; q < GleetchSections; ++q) {
      const auto &z = sec[q];
      box(z.x, z.y, z.w, z.h, panel);
      box(z.x, z.y, z.w, 4, q == section ? accent : line);
      if (q == section) frame(z.x, z.y, z.w, z.h, 4, accent);
      text(z.x + 12, z.y + 10, z.w - 24, gleetchSectionName(q), 28, q == section ? accent : dim);
      int list[8];const int count = gleetchSectionControls(gl, q, list);
      if (q == GsecRhythm) {   // the STEPS knob big, the loop's lamps round it; PULSES, ROTATE, ACCENT, CLOCK beside it
        const float cx = z.x + 82, cy = z.y + 142, rad = 34;
        const int len = std::clamp(gv.length, 0, GleetchLoopMax);
        for (int i = 0; i < len; ++i) {
          const float a = (-90 + i * 360.f / len) * 3.14159265f / 180, rr = rad + 28;
          const int st = gv.steps[size_t(i)];
          const uint32_t col = i == gv.step && r.playing ? 0xffffff : st == GkAccent || st == GkRoll ? hazard : st == GkGhost ? 0x6a3010 : st ? accent : 0x2a2f35;
          disc(c, X(cx + std::cos(a) * rr), X(cy + std::sin(a) * rr), X(st ? 7.f : 4.f), col);
        }
        knob(cx, cy, rad, gleetchBar(gl, GpSteps), chosen == GpSteps, 0);
        centre(cx - 34, cy - 20, 68, gleetchParamText(gl, GpSteps), 40, chosen == GpSteps ? hazard : bright);
        disc(c, X(z.x + z.w - 24), X(z.y + 24), X(11), gv.trigLed > .1f ? 0xff4020 : 0x3a1a14);   // the TRIGGER lamp
        const int rest[4] = {GpPulses, GpRotate, GpAccents, GpClock};
        for (int i = 0; i < 4; ++i) {
          const int k = rest[i];const bool on = k == chosen;
          const float y = z.y + 46 + i * 50;
          if (on) box(z.x + 152, y, z.w - 158, 46, 0x221a14);
          text(z.x + 158, y + 8, 114, gleetchParamLabel(k), 28, on ? hazard : dim);
          text(z.x + 272, y + 6, z.w - 278, gleetchParamText(gl, k), 32, on ? hazard : bright);
        }
        continue;
      }
      const int cols = q == GsecOsc ? (count > 6 ? 4 : 3) : q >= GsecOut ? 3 : 2;
      const int rowsN = (count + cols - 1) / cols;
      const float cw = z.w / cols, ch = (z.h - 40) / rowsN;
      for (int i = 0; i < count; ++i) control(list[i], z.x + (i % cols) * cw, z.y + 40 + (i / cols) * ch, cw, ch);
    }
  };

  // ================= SNAPSHOTS and SESSIONS
  if (e.page == Page::DrumaticSnapshots || e.page == Page::DrumaticSessions) {
    const bool snapshots = e.page == Page::DrumaticSnapshots;
    const int count = snapshots ? DrumaticSnapshots : DrumaticSessionSlots, slot = snapshots ? g.snapshotSlot : g.sessionSlot;
    const int active = snapshots ? g.activeSnapshot : g.activeSession;
    stripes(24, 22, 40, 64);
    text(80, 24, 660, snapshots ? "SNAPSHOTS" : "SESSIONS", 52, accent);
    if (active >= 0) text(snapshots ? 760 : 620, 30, 240, std::to_string(active + 1), 44, bright);
    if (!snapshots) {   // + : a blank slate
      const int px = 882, py = 18, pw = 118, ph = 80;const bool pon = g.sessionNew;
      box(px, py, pw, ph, pon ? 0x4a2a14 : panel);
      box(px + pw / 2 - 5, py + 16, 10, ph - 32, pon ? bright : accent);
      box(px + pw / 2 - 24, py + ph / 2 - 5, 48, 10, pon ? bright : accent);
      if (pon) frame(px, py, pw, ph, 5, accent);
    }
    const int top = 112, cellW = 118, cellH = snapshots ? 150 : 76, gap = 4;
    for (int k = 0; k < count; ++k) {
      const int x = 24 + (k % 8) * (cellW + gap), y = top + (k / 8) * (cellH + gap);
      const bool full = snapshots ? g.stored[size_t(k)] : g.sessionState[size_t(k)] == 1, damaged = !snapshots && g.sessionState[size_t(k)] == 2;
      const bool on = k == slot && (snapshots || !g.sessionNew);
      box(x, y, cellW, cellH, full ? 0x4a2a14 : damaged ? 0x5a1414 : panel);
      if (k == active) box(x, y + cellH - 8, cellW, 8, hazard);
      if (on) frame(x, y, cellW, cellH, 5, accent);
      centre(x, y + cellH / 2 - (snapshots ? 26 : 20), cellW, std::to_string(k + 1), snapshots ? 44 : 34, on ? bright : full ? 0xf0c8a0 : dim);
    }
    goto popups;
  }
  // ================= MIXER: a strip per row
  if (e.page == Page::DrumaticMixer) {
    stripes(24, 22, 40, 64);
    text(80, 24, 660, "MIXER", 52, accent);
    const bool anySolo = g.anySolo();
    for (int k = 0; k < DrumaticRows; ++k) {
      const auto &rw = g.row[size_t(k)];
      const int x = 24 + k * 122, w = 118;
      const bool on = k == sel, heard = g.audible(k);
      box(x, 100, w, 650, on ? chosen : panel);
      box(x, 100, w, 6, on ? accent : line);
      centre(x, 114, w, std::to_string(k + 1), 52, on ? accent : bright);
      if (rw.playing) for (int q = 0; q < 22; ++q) box(x + 10, 126 + q, 1 + (q < 11 ? q : 22 - q) * 1.2f, 1, accent);
      const float level = rw.value[GLevel];
      centre(x, 184, w, std::to_string(int(std::lround(level * 100))) + "%", 34, heard ? bright : dim);
      const int top = 248, rail = 300, fy = top + int((1 - level) * rail);
      if (on && g.mixerField == 0) frame(x + 10, top - 18, w - 20, rail + 36, 4, g.mixerEdit ? accent : dim);
      box(x + 52, top, 8, rail, ink);
      for (int tick = 0; tick <= 10; ++tick) box(x + 24, top + tick * rail / 10, 18, tick % 5 ? 1 : 2, line);
      box(x + 30, fy - 8, 52, 16, heard ? (on ? accent : 0xc07040) : 0x4a4a4a);
      box(x + 34, fy - 1, 44, 2, ink);
      const float m = std::min(1.f, g.meter[size_t(k)] * 1.4f);
      box(x + 94, top, 6, rail, line);
      if (m > .01f) box(x + 94, top + rail - int(m * rail), 6, int(m * rail), accent);
      for (int f = 1; f < 3; ++f) {
        const int y = 598 + (f - 1) * 72;
        const bool value = f == 1 ? rw.mute : rw.solo, focus = on && g.mixerField == f;
        if (focus) frame(x + 4, y - 6, w - 8, 64, 4, g.mixerEdit ? accent : dim);
        box(x + 10, y, w - 20, 52, value ? (f == 1 ? 0xc8402a : hazard) : line);
        centre(x + 10, y + 9, w - 20, f == 1 ? "MUTE" : "SOLO", 30, value ? ink : bright);
      }
      if (anySolo && !rw.solo) box(x + 16, 230, w - 32, 3, dim);
    }
    goto popups;
  }
  // ================= SESSION SETTINGS: TEMPO, DELAY, REVERB, COMP
  if (e.page == Page::DrumaticSessionSettings) {
    const int tabW = 980 / DrumaticSettingsTabs;
    for (int k = 0; k < DrumaticSettingsTabs; ++k) {
      const bool on = k == g.settingsTab;
      box(24 + k * tabW, 14, tabW - 6, 78, on ? accent : panel);
      centre(24 + k * tabW, 24, tabW - 6, drumaticSettingsTabName(k), 44, on ? ink : dim);
    }
    if (g.settingsTab == DtEngine) {   // ENGINE: the three drum machines, the one played lit
      for (int k = 0; k < DrumaticEngines; ++k) {
        const bool on = g.engine == k;
        const int x = 24 + k * 330, y = 150, w = 316, h = 420;
        box(x, y, w, h, on ? accent : panel);
        frame(x, y, w, h, 6, on ? hazard : line);
        centre(x, y + 170, w, drumaticEngineName(k), 72, on ? ink : dim);
      }
      goto popups;
    }
    const int fields = drumaticSettingsFields(g.settingsTab), rowH = g.settingsTab == DtTempo ? 150 : 104;
    for (int f = 0; f < fields; ++f) {
      const int y = 112 + f * rowH;
      const bool on = g.settingsField == f;
      box(24, y, 976, rowH - 10, on ? chosen : panel);
      if (on) frame(24, y, 976, rowH - 10, 5, accent);
      const std::string value = drumaticSettingsValue(g, g.settingsTab, f);
      const float bar = drumaticSettingsBar(g, g.settingsTab, f);
      if (g.settingsTab == DtTempo) {
        text(52, y + 20, 300, drumaticSettingsFieldName(g.settingsTab, f), 40, on ? accent : dim);
        text(360, y + 30, 620, value, 80, on ? bright : dim);
        if (f == 0) for (int b = 0; b < 4; ++b) { const bool lit = g.anyPlaying() && int(g.beat) % 4 == b; box(860 + b * 32, y + 100, 24, 24, lit ? (b ? accent : hazard) : line); }
        continue;
      }
      text(52, y + 26, 300, drumaticSettingsFieldName(g.settingsTab, f), 40, on ? accent : dim);
      box(360, y + 38, 420, 18, line);
      if (drumaticSettingsCentred(g.settingsTab, f)) {
        const float mid = 360 + 210, to = 360 + 420 * bar;
        box(std::min(mid, to) - 3, y + 34, std::max(6.f, std::fabs(to - mid) + 6), 26, on ? accent : dim);
        box(mid - 2, y + 26, 4, 42, on ? bright : dim);
      } else box(360, y + 34, std::max(6.f, 420 * bar), 26, on ? accent : dim);
      text(810, y + 24, 180, value, 40, on ? bright : dim);
    }
    goto popups;
  }
  // ================= the LFO page: LFOS and MATRIX (F1 / F2), the die top right
  if (e.page == Page::DrumaticLfo) {
    box(24, 14, 120, 78, accent);
    centre(24, 22, 120, std::to_string(sel + 1), 48, ink);
    for (int k = 0; k < 2; ++k) {
      const bool on = k == g.lfoTab;
      box(156 + k * 300, 14, 288, 78, on ? chosen : panel);
      if (on) frame(156 + k * 300, 14, 288, 78, 5, accent);
      centre(156 + k * 300, 24, 288, k ? "MATRIX" : "LFOS", 44, on ? bright : dim);
    }
    if (r.lfoOff) { box(756, 14, 128, 78, panel); frame(756, 14, 128, 78, 5, accent); centre(756, 24, 128, "OFF", 44, accent); }
    {
      const bool on = g.lfoRow < 0;
      const int x = 896, y = 14, s = 78;
      box(x, y, s, s, on ? accent : panel);
      if (on) frame(x, y, s, s, 4, bright);
      const uint32_t pip = on ? ink : dim;
      for (auto pt : {std::pair<int, int>{18, 18}, {60, 18}, {39, 39}, {18, 60}, {60, 60}}) box(x + pt.first - 6, y + pt.second - 6, 12, 12, pip);
    }
    const auto &now = g.lfoNow[size_t(sel)];
    auto wave = [&](int shape, float x, float y, float w, float h, uint32_t color) {
      static const float steps[] = {.4f, -.7f, .9f, -.2f, .6f, -.9f, .1f, .7f};
      for (int i = 0; i < int(w); i += 2) {
        const float ph = i / w;
        const float v = shape == GLfoHold ? steps[int(ph * 8) % 8] : shape == GLfoDrift ? .8f * std::sin(ph * 6.283f * 1.3f + 1) * std::sin(ph * 6.283f * .45f + .3f) : granolaLfoValue(shape, ph, 0, 0);
        box(x + i, y + h / 2 - v * (h / 2 - 3) - 2, 2, 5, color);
      }
    };
    if (g.lfoTab == 0) {
      static const char *fields[] = {"SHAPE", "RATE", "PHASE"};
      for (int k = 0; k < GranolaLfos; ++k) {
        const auto &l = r.lfo[size_t(k)];
        const int y = 104 + k * 164, h = 156;
        const bool off = l.shape == GLfoOff, mine = g.lfoRow >= 0 && g.lfoRow / 3 == k, paused = r.lfoOff;
        box(24, y, 976, h, mine ? chosen : panel);
        text(44, y + 46, 60, std::to_string(k + 1), 64, off || paused ? line : accent);
        box(112, y + 14, 260, h - 28, ink);
        if (!off) {
          wave(l.shape, 120, y + 22, 244, h - 44, paused ? line : 0x9aa2aa);
          const float vy = y + 22 + (h - 44) / 2.f - now[size_t(k)] * ((h - 44) / 2.f - 3);
          if (!paused) box(352, vy - 8, 16, 16, accent);
        } else box(120, y + h / 2 - 2, 244, 4, line);
        for (int f = 0; f < 3; ++f) {
          const int fy = y + 8 + f * 48;
          const bool on = g.lfoRow == k * 3 + f;
          if (on) { box(392, fy, 600, 44, chosen); frame(392, fy, 600, 44, 4, accent); }
          text(408, fy + 7, 180, fields[f], 30, on ? accent : off && f ? line : dim);
          std::string value;float bar = -1;
          if (f == 0) value = granolaLfoShapeName(l.shape);
          else if (f == 1) { const int dv = r.lfoDiv[size_t(k)]; value = holosSyncName(dv); bar = dv / float(HolosSyncDivisions - 1); }
          else { value = std::to_string(int(std::lround(l.phase * 360))) + " DEG"; bar = l.phase; }
          if (bar >= 0) { box(600, fy + 16, 200, 12, line); box(600, fy + 14, std::max(4.f, 200 * bar), 16, on ? accent : off ? line : 0x9aa2aa); }
          text(f == 0 ? 600 : 816, fy + 7, f == 0 ? 380 : 170, value, 30, on ? bright : off ? line : dim);
        }
      }
    } else {
      const int nameW = 300, cx = 24 + nameW + 8, cw = 164, top = 150, rh = 40;
      for (int k = 0; k < GranolaLfos; ++k) {
        const auto &l = r.lfo[size_t(k)];
        const bool off = l.shape == GLfoOff, paused = r.lfoOff;
        const int x = cx + k * (cw + 4);
        box(x, 104, cw, 40, panel);
        text(x + 10, 110, 40, std::to_string(k + 1), 30, off || paused ? line : g.lfoColumn == k ? accent : bright);
        if (!off) { wave(l.shape, x + 44, 108, cw - 54, 32, paused ? line : 0x9aa2aa); if (!paused) box(x + cw - 12, 124 - now[size_t(k)] * 13 - 3, 8, 8, accent); }
      }
      for (int d = 0; d < GranolaDests; ++d) {
        const int y = top + d * rh;
        const bool here = g.lfoRow == d, moving = r.modulates(d);
        box(24, y, nameW, rh - 4, here ? chosen : panel);
        text(36, y + 6, nameW - 24, d <= GdTone ? std::to_string(d + 1) + " " + drumaticMacroName(r, d, g.engine) : std::string(drumaticDestName(d)), 26, here ? accent : moving ? bright : dim);
        for (int k = 0; k < GranolaLfos; ++k) {
          const int x = cx + k * (cw + 4), a = r.mod[size_t(d)][size_t(k)];
          const bool on = here && g.lfoColumn == k, editing = on && g.lfoEdit, off = r.lfo[size_t(k)].shape == GLfoOff || r.lfoOff;
          box(x, y, cw, rh - 4, editing ? accent : panel);
          if (on && !editing) frame(x, y, cw, rh - 4, 4, accent);
          const float bw = cw - 70.f, mid = x + 8 + bw / 2;
          box(x + 8, y + 15, bw, 6, editing ? ink : line);
          if (a) box(mid + std::min(0.f, a / 100.f * bw / 2), y + 11, std::max(4.f, std::fabs(a / 100.f) * bw / 2), 14, editing ? ink : off ? line : on ? accent : 0x9aa2aa);
          box(mid - 1, y + 7, 2, 22, editing ? ink : dim);
          if (a) text(x + cw - 58, y + 8, 56, (a > 0 ? "+" : "") + std::to_string(a), 22, editing ? ink : off ? line : bright);
        }
      }
    }
    goto popups;
  }
  // ================= ROW SETTINGS (B)
  if (e.page == Page::DrumaticSettings) {
    rows(14, false);
    const int tab = drumaticRowTab(g.setting), tabW = 976 / DrumaticRowTabs;
    for (int k = 0; k < DrumaticRowTabs; ++k) {
      const bool here = k == tab;
      box(24 + k * tabW, 142, tabW - 6, 60, here ? accent : panel);
      centre(24 + k * tabW, 150, tabW - 6, drumaticRowTabName(k), 38, here ? ink : dim);
    }
    const int first = drumaticRowTabFirst(tab), count = drumaticRowTabCount(tab);
    for (int i = 0; i < count; ++i) {
      const int s = first + i, y = 216 + i * 104;
      const bool on = g.setting == s, quiet = (s == DsCutoff || s == DsResonance) && r.filter == GfOff;
      box(24, y, 976, 96, on ? chosen : panel);
      if (on) frame(24, y, 976, 96, 5, accent);
      text(52, y + 26, 300, drumaticSettingName(s, g.engine), 40, on ? accent : quiet ? line : dim);
      const std::string value = drumaticSettingValue(r, s, g.engine);
      const float bar = drumaticSettingBar(r, s, g.engine);
      if (bar < 0 || s == DsTune) text(360, y + 20, 620, value, 52, on ? bright : quiet ? line : dim);
      else {
        const uint32_t fill = on ? accent : quiet ? line : dim;
        box(360, y + 42, 440, 14, line);
        if (drumaticSettingCentred(s)) box(360 + 220 + std::min(0.f, (bar - .5f) * 440), y + 38, std::max(6.f, std::fabs(bar - .5f) * 440), 22, fill);
        else box(360, y + 38, std::max(6.f, 440 * bar), 22, fill);
        text(830, y + 26, 160, value, 40, on ? bright : quiet ? line : dim);
      }
    }
    goto popups;
  }
  // ================= the ROW page: the rows above, the selected row's rack beneath
  {
    rows(52, g.engine == DeHolos);
    const int wx = 24, wy = 182, ww = 976, wh = 520;
    if (g.engine == DeBdsm) bdsmPanel();
    else if (g.engine == DeGleetch) gleetchPanel();
    else drawHolosRack(c, r.hol, g.view[size_t(sel)], g.holRow[size_t(sel)], g.holPanel[size_t(sel)], g.holCell[size_t(sel)], accent, wx, wy, ww, wh);
    // the foot: hazard ends, the recipe's name, the bar's four beats
    stripes(24, 712, 60, 44); stripes(940, 712, 60, 44);
    if (g.perf && (g.pad[DpX] || g.pad[DpA] || g.pad[DpY] || g.pad[DpB])) {   // what the held pads do, in place of the name
      std::string what;int parts = 0;
      auto add = [&](const std::string &s) { what += (parts++ ? " + " : "") + s; };
      if (g.pad[DpX]) add(g.perfWarp ? drumaticWarpName(g.perfWarp) : "SHUFFLE");
      if (g.pad[DpA]) add("WOBBLE");
      if (g.pad[DpY]) add("GATE");
      if (g.pad[DpB]) add("FREEZE");
      centre(100, parts > 2 ? 722 : parts > 1 ? 718 : 714, 440, what, parts > 2 ? 22 : parts > 1 ? 30 : 38, hazard);
    } else centre(100, 714, 440, drumaticRowName(r, g.engine), 38, bright);
    if (g.perf && g.perfFrozen) frame(20, 48, 984, 126, 4, 0x9fe8ff);   // FREEZE: the rows iced over
    if (g.perf) {   // PERF, and the four pads lit while held
      box(800, 6, 200, 40, hazard); text(810, 9, 90, "PERF", 32, ink);
      static const char *const pads[DrumaticPads] = {"X", "A", "B", "Y"};
      for (int i = 0; i < DrumaticPads; ++i) { const bool held = g.pad[size_t(i)]; disc(c, X(902 + i * 24), X(26), X(10), held ? ink : 0xb8501a); if (held) centre(892 + i * 24, 15, 20, pads[i], 16, hazard); }
    }
    text(560, 716, 150, std::to_string(g.tempo), 40, hazard);   // the master TEMPO (SESSION SETTINGS)
    for (int b = 0; b < 4; ++b) { const bool lit = g.anyPlaying() && int(g.beat) % 4 == b; box(720 + b * 52, 718, 40, 32, lit ? (b ? accent : hazard) : line); }
    if (r.lfoOff && r.hasLfos()) text(24, 8, 300, "LFO OFF", 26, dim);
  }
popups:
  if (popup) {
    const bool detail = e.noticeDetailSerial == e.noticeSerial && !e.noticeDetail.empty();
    const int y = 470, h = 280;
    stripes(24, y, 976, 12);
    box(24, y + 12, 976, h - 12, accent);
    box(30, y + 18, 964, h - 24, 0x111316);
    // a knob of the rack just turned: its bar under the value
    const int pu = std::clamp(int(g.holPanel[size_t(sel)]), 0, HolosUnits - 1);
    const auto &m = r.hol.unit[size_t(pu)];
    int shown[16];const int count = holosShown(m, shown);
    const int pr = count ? shown[std::clamp(int(g.holCell[size_t(sel)][size_t(pu)]), 0, count - 1)] : 0;
    const bool knob = detail && g.engine == DeHolos && e.page == Page::DrumaticRow && g.holPanel[size_t(sel)] < HolosUnits && count && e.notice == holosParamName(m, pr);
    // a control of BDSM's panel just turned: its bar (or its choices) under the value
    int bdk = -1;
    if (detail && g.engine == DeBdsm && e.page == Page::DrumaticRow) {
      const int sc = std::clamp(int(g.bdSection[size_t(sel)]), 0, BdsmSections - 1);
      int l[8];const int ln = bdsmSectionControls(sc, l);
      const int k = l[std::clamp(int(g.bdCell[size_t(sel)][size_t(sc)]), 0, ln - 1)];
      if (e.notice == bdsmParamName(k)) bdk = k;
    }
    // a control of GLEETCH's panel just turned (or its RANDOM range): its bar, its choices, or the range from the middle
    int glk = -1;bool glRange = false;
    if (detail && g.engine == DeGleetch && e.page == Page::DrumaticRow) {
      const int sc = std::clamp(int(g.glSection[size_t(sel)]), 0, GleetchSections - 1);
      int l[8];const int ln = gleetchSectionControls(r.gl, sc, l);
      const int k = l[std::clamp(int(g.glCell[size_t(sel)][size_t(sc)]), 0, ln - 1)];
      if (e.notice == gleetchParamName(k)) glk = k;
      else if (e.notice == std::string(gleetchParamName(k)) + " RANGE") { glk = k; glRange = true; }
    }
    if (glk >= 0) {
      text(60, y + 34, 900, e.notice, 40, dim);
      text(60, y + 84, 900, e.noticeDetail, 96, bright);
      const int bx = 60, by = y + 214, bw = 904, bh = 30, steps = gleetchParamSteps(glk);
      box(bx, by, bw, bh, line);
      if (glRange || gleetchParamCentred(glk)) {
        const float a = glRange ? r.gl.range[size_t(glk)] / float(GleetchKnob) : gleetchBar(r.gl, glk) * 2 - 1;
        box(bx + bw / 2 + std::min(0.f, a * bw / 2), by, std::max(6.f, std::fabs(a) * bw / 2), bh, accent);
        box(bx + bw / 2 - 2, by - 8, 4, bh + 16, dim);
      } else if (steps && steps <= 16) { for (int k = 0; k < steps; ++k) box(bx + k * bw / steps + 2, by, bw / steps - 4, bh, k == r.gl.v[size_t(glk)] ? accent : 0x3a3f45); }
      else box(bx, by, std::max(6.f, gleetchBar(r.gl, glk) * bw), bh, accent);
    }
    else if (bdk >= 0) {
      text(60, y + 34, 900, e.notice, 40, dim);
      text(60, y + 84, 900, e.noticeDetail, bdsmParamSteps(bdk) > 4 ? 72 : 96, bright);
      const int bx = 60, by = y + 214, bw = 904, bh = 30, steps = bdsmParamSteps(bdk);
      box(bx, by, bw, bh, line);
      if (steps) for (int k = 0; k < steps; ++k) box(bx + k * bw / steps + 2, by, bw / steps - 4, bh, k == r.bd.v[size_t(bdk)] ? accent : 0x3a3f45);
      else box(bx, by, std::max(6.f, bdsmBar(r.bd, bdk) * bw), bh, accent);
    }
    else if (knob) {
      text(60, y + 34, 900, e.notice, 40, dim);
      text(60, y + 84, 900, e.noticeDetail, holosIsMod(m.kind) && pr == HolosTargetParam ? 64 : 96, bright);
      if (!(holosIsMod(m.kind) && pr == HolosTargetParam)) {
        const int bx = 60, by = y + 214, bw = 904, bh = 30;
        const float vv = holosBar(m, pr);
        box(bx, by, bw, bh, line);
        if (const int steps = holosParamSteps(m, pr); steps && steps <= 16) { for (int k = 0; k < steps; ++k) box(bx + k * bw / steps + 2, by, bw / steps - 4, bh, k == m.v[size_t(pr)] ? accent : 0x3a3f45); }
        else if (holosParamCentred(m, pr)) { box(bx + bw / 2 + std::min(0.f, (vv - .5f) * bw), by, std::max(6.f, std::fabs(vv - .5f) * bw), bh, accent); box(bx + bw / 2 - 2, by - 8, 4, bh + 16, dim); }
        else box(bx, by, std::max(6.f, vv * bw), bh, accent);
      }
    }
    else if (detail) { text(60, y + 34, 900, e.notice, 40, dim); text(60, y + 100, 900, e.noticeDetail, 110, bright); }
    else centre(24, y + h / 2 - 34, 976, e.notice, 64, bright);
  }
}
} // namespace amalthea
