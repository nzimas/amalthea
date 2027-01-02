// DRUMATIC's screens (docs/DRUMATIC.md): eight ROWS across the top (their steps, their hits, the cables between the
// rows that listen to each other), the selected row's rack beneath. Gunmetal, steel and a molten orange; hazard
// stripes. Big type, no instructions.
#include "core.hpp"
#include "drumatic.hpp"
#include "parliament.hpp"
#include "thrifty_ui.hpp"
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
    const bool seat = e.hostSeat() >= 0;   // a PARLIAMENT seat: its row alone, the width of the screen, no numbers
    const float w = seat ? 976 : 118, gap = 4;
    auto left = [&](int k) { return seat ? 24.f : 24 + k * (w + gap); };
    for (int k = 0; k < g.rows; ++k) {
      if (seat && k != sel) continue;
      const auto &rw = g.row[size_t(k)];
      const auto &v = g.view[size_t(k)];
      const float x = left(k);
      const bool on = !seat && k == sel && !g.plus, heard = g.audible(k);
      box(x, y, w, 118, on ? accent : panel);
      box(x, y, w, 4, on ? hazard : line);
      // screws
      for (int s = 0; s < 2; ++s) disc(c, X(s ? x + w - 9 : x + 9), X(y + 12), X(3), on ? ink : 0x5a6068);
      if (seat) centre(x + 48, y + 6, w - 96, parliamentSeatName(e, e.hostSeat()), 40, heard ? bright : dim);
      else centre(x + 18, y + 6, w - 36, std::to_string(k + 1), 44, on ? ink : heard ? bright : dim);
      // the hit lamp
      const float hit = std::clamp(g.hit[size_t(k)], 0.f, 1.f);
      disc(c, X(x + w - 18), X(y + 34), X(8), on ? (hit > .05f ? 0xffffff : 0x5a2a10) : (hit > .05f ? accent : 0x3a2014));
      if (hit > .05f) disc(c, X(x + w - 18), X(y + 34), X(8 * hit), on ? ink : 0xffd0a0);
      if (rw.playing) for (int q = 0; q < 20; ++q) box(x + 10, y + 26 + q, 1 + (q < 10 ? q : 20 - q) * 1.1f, 1, on ? ink : accent);
      // the steps: what its SEQ plays (the one playing lit); a NEURAL row: its seven neurons, firing
      const int n = rw.engine == DeNeural ? 0 : std::min(v.drumLength, 32);
      if (rw.engine == DeNeural) {
        const auto &nv = g.neView[size_t(k)];
        const float mx = x + w / 2, my = y + 82, mr = 22;
        auto at = [&](int i, float &px, float &py) { if (!i) { px = mx; py = my; return; } const float a = (-90 + (i - 1) * 60) * 3.14159265f / 180; px = mx + std::cos(a) * mr; py = my + std::sin(a) * mr; };
        for (int i = 0; i < NeuralNeurons; ++i) for (int j = 0; j < NeuralNeurons; ++j) if (rw.ne.to[size_t(i)] >> j & 1) {
          float ax, ay, bx, by; at(i, ax, ay); at(j, bx, by);
          thick(c, ax * S, ay * S, bx * S, by * S, 2 * S, on ? 0x6a2a08 : 0x4a5058);
        }
        for (int i = 0; i < NeuralNeurons; ++i) {
          float px, py; at(i, px, py);
          const float f = std::clamp(nv.fire[size_t(i)], 0.f, 1.f);
          disc(c, X(px), X(py), X(6), f > .05f ? (on ? 0xffffff : accent) : on ? 0x6a2a08 : 0x3a4048);
          if (f > .05f) disc(c, X(px), X(py), X(6 * f), on ? ink : 0xffd0a0);
        }
      }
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
    // the + at the far end of the top line: one row more (while there are fewer than eight)
    if (seat) return;   // (no + and no cables to rows of other seats)
    if (g.rows < DrumaticRows) {
      const float x = left(DrumaticRows - 1);
      const bool on = g.plus;
      box(x, y, w, 118, on ? accent : 0x1b1e22);
      frame(x, y, w, 118, 3, on ? hazard : line);
      const float cx = x + w / 2, cy = y + 59;
      box(cx - 30, cy - 6, 60, 12, on ? ink : bright);
      box(cx - 6, cy - 30, 12, 60, on ? ink : bright);
    }
    if (!cables) return;
    // the cables: from the row a row listens to, over the plates, plugged into its top
    int lane = 0;
    for (int k = 0; k < g.rows; ++k) {
      const uint32_t mask = drumaticListensTo(g.row[size_t(k)]);
      for (int j = 0; j < g.rows; ++j) {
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
  // ---- MEKANOS's panel (the ROW page when the row plays MEKANOS): VOICE, ENVELOPE, LFO, CROSS above; RHYTHM (its loop
  // as a ring of lamps round the STEPS knob, each lamp in its step's model's colour, the pointer white), ROLLS and LOGIC
  // below. The envelopes glow in DECAY and P DECAY, the lanes in their DEPTH, the RULE in COUNT when it fires.
  auto mekanosPanel = [&] {
    const auto &mk = r.mk;const auto &mv = g.mkView[size_t(sel)];
    const int section = std::clamp(int(g.mkSection[size_t(sel)]), 0, MekanosSections - 1);
    int chosenList[8];const int chosenN = mekanosSectionControls(section, chosenList);
    const int chosen = chosenList[std::clamp(int(g.mkCell[size_t(sel)][size_t(section)]), 0, chosenN - 1)];
    auto modelColour = [](int m) {   // a colour a model family: analog, digital, physical, noise
      static const uint32_t fam[4] = {0xd8742c, 0x3fa7d6, 0x8bc34a, 0xc06bd8};
      return fam[m < 17 ? 0 : m < 28 ? 1 : m < 37 ? 2 : 3];
    };
    auto soundColour = [](int k) {   // a colour a sound of the kit
      static const uint32_t col[MekanosSounds] = {0xd8742c, 0x3fa7d6, 0x8bc34a, 0xc06bd8, 0xe0c040, 0xe05a6a};
      return col[std::clamp(k, 0, MekanosSounds - 1)];
    };
    auto control = [&](int k, float x, float y, float w, float h) {
      const bool on = k == chosen;
      const float cx = x + w / 2;
      if (on) box(x + 2, y + 2, w - 4, h - 4, 0x221a14);
      const int steps = mekanosParamSteps(k);
      const bool knobLike = !steps || k == MpNote || k == MpSteps || k == MpHits || k == MpRotate || k == MpRuleCount;
      if (!knobLike) {   // a switch: its setting on a chip (smaller letters for a long name)
        const std::string v = k == MpModel ? mekanosModelName(mk.v[MpModel]) : mekanosParamText(mk, k, sel);
        const int size = v.size() > 9 ? 18 : v.size() > 6 ? 22 : 28;
        box(x + 6, y + h / 2 - 36, w - 12, 46, on ? 0x2b2219 : 0x15171a);
        frame(x + 6, y + h / 2 - 36, w - 12, 46, 3, k == MpModel ? modelColour(mk.v[MpModel]) : k == MpSound ? soundColour(mk.v[MpSound]) : on ? hazard : line);
        centre(x + 6, y + h / 2 - 13 - size / 2, w - 12, v, size, on ? bright : 0xc0c6cc);
      } else if (k == MpNote) centre(x, y + h / 2 - 36, w, mekanosParamText(mk, k), 34, on ? hazard : bright);   // a note: its name, big
      else {
        float glow = 0;
        if (k == MpDecay) glow = mv.amp; else if (k == MpPitchAmt) glow = mv.pitch;
        else if (k == MpDepthA) glow = std::fabs(mv.lfoA); else if (k == MpDepthB) glow = std::fabs(mv.lfoB);
        else if (k == MpX1Depth) glow = mv.cross1; else if (k == MpX2Depth) glow = mv.cross2; else if (k == MpRuleCount) glow = mv.rule;
        knob(cx, y + h / 2 - 14, std::min(w, h) * .25f, mekanosBar(mk, k), on, glow);
      }
      centre(x, y + h - 30, w, mekanosParamLabel(k), 22, on ? hazard : dim);
    };
    struct Sec { float x, y, w, h; int cols; };
    const Sec sec[MekanosSections] = {{24, 182, 240, 264, 3}, {268, 182, 240, 264, 3}, {512, 182, 240, 264, 3}, {756, 182, 244, 264, 3},
                                      {24, 452, 500, 252, 0}, {528, 452, 200, 252, 2}, {732, 452, 268, 252, 3}};
    for (int q = 0; q < MekanosSections; ++q) {
      const auto &z = sec[q];
      box(z.x, z.y, z.w, z.h, panel);
      box(z.x, z.y, z.w, 4, q == section ? accent : line);
      if (q == section) frame(z.x, z.y, z.w, z.h, 4, accent);
      text(z.x + 12, z.y + 10, z.w - 24, mekanosSectionName(q), 26, q == section ? accent : dim);
      int list[8];const int count = mekanosSectionControls(q, list);
      if (q == MsecRhythm) {   // the loop round the STEPS knob, then HITS .. YIELD in a grid to its right
        const float cx = z.x + 124, cy = z.y + 142, rad = 46;
        const int n = std::clamp(mv.length, 1, MekanosLoopMax);
        for (int i = 0; i < n; ++i) {
          const float a = (-90 + i * 360.f / n) * 3.14159265f / 180, rr = rad + 34;
          const int st = mv.steps[size_t(i)];
          const uint32_t col = i == mv.step && r.playing ? 0xffffff : st ? soundColour(mv.sound[size_t(i)]) : 0x2a2f35;   // (each step its sound's colour)
          disc(c, X(cx + std::cos(a) * rr), X(cy + std::sin(a) * rr), X(st == 2 ? 9.f : st ? 6.f : 3.5f), col);
        }
        knob(cx, cy, rad, mekanosBar(mk, MpSteps), chosen == MpSteps, 0);
        centre(cx - 50, cy - 20, 100, mekanosParamText(mk, MpSteps), 40, chosen == MpSteps ? hazard : bright);
        disc(c, X(z.x + z.w - 30), X(z.y + 24), X(11), mv.trigLed > .1f ? 0xff4020 : 0x3a1a14);   // the TRIGGER lamp
        for (int i = 1; i < count; ++i) control(list[i], z.x + 244 + ((i - 1) % 3) * 85, z.y + 40 + ((i - 1) / 3) * 106, 85, 106);
        continue;
      }
      if (q == MsecVoice && mk.bentPreset) text(z.x + z.w - 80, z.y + 12, 70, "BENT", 22, hazard);   // (BENT on: the ENGINE tab)
      if (q == MsecLogic && mk.v[MpRuleWhen] > 0) {   // the RULE's count so far: a lamp a hit
        const int of = mk.v[MpRuleCount] + 2;
        for (int i = 0; i < of; ++i) disc(c, X(z.x + z.w - 16 - (of - 1 - i) * 12), X(z.y + 24), X(4), i < mv.count ? hazard : line);
      }
      const int rowsN = (count + z.cols - 1) / z.cols;
      const float cw = z.w / z.cols, ch = (z.h - 40) / rowsN;
      for (int i = 0; i < count; ++i) control(list[i], z.x + (i % z.cols) * cw, z.y + 40 + (i / z.cols) * ch, cw, ch);
    }
  };
  // ---- MORPHINE's panel (the ROW page when the row plays MORPHINE): its ten parts as pictures in two lines (the waves as
  // they are scanned, the noise and tick, the envelopes, the filter's curve, the loop), and beneath them the controls of
  // the chosen one, large.
  auto morphinePanel = [&] {
    const auto &mo = r.mo;const auto &mv = g.moView[size_t(sel)];
    const auto &v = mo.v;
    const int waves = morphineWaves();
    int list[MorphineCells];
    int section = std::clamp(int(g.moSection[size_t(sel)]), 0, MorphineSections - 1);
    if (!morphineSectionControls(mo, section, list)) section = MsWave1;
    const auto path = [&](float x, float y, const float (*pt)[2], int n, float t, uint32_t col) { for (int i = 1; i < n; ++i) thick(c, (x + pt[i - 1][0]) * S, (y + pt[i - 1][1]) * S, (x + pt[i][0]) * S, (y + pt[i][1]) * S, t * S, col); };
    auto wave = [&](float x, float y, float w, float h, int at, int rows, uint32_t front) {   // the scan: START at the back, END in front
      if (waves != MwReady) return;
      const int a = v[size_t(at + 2)] * 2, b = std::min(255, v[size_t(at + 4)] * 2 + 1), points = w > 300 ? 72 : 40;
      const float rise = h * .4f / float(rows), high = (h - rise * float(rows - 1)) * .5f;
      for (int q = 0; q < rows; ++q) {
        const int16_t *s = morphineWave(v[size_t(at)], a + (b - a) * q / std::max(1, rows - 1)); if (!s) return;
        float pt[80][2]; for (int i = 0; i <= points; ++i) { pt[i][0] = w * float(i) / float(points); pt[i][1] = high + rise * float(q) - s[i * 2047 / points] / 32768.f * high; }
        path(x, y, pt, points + 1, q == rows - 1 ? 3.f : 2.f, q == rows - 1 ? front : q * 2 < rows ? 0x3a3f45 : 0x62686f);
      }
    };
    auto rise = [&](float x, float y, float w, float h, float at, float down, float high, uint32_t col) {   // up, down (0 .. 1 each), as high as it reaches
      const float pt[3][2] = {{0, h}, {4 + at * w * .45f, h - high * h}, {std::min(w, 14 + (at * .45f + down * .52f) * w), h}}; path(x, y, pt, 3, 4, col);
    };
    const float tw = 192, th = 104, step = 196;
    for (int q = 0; q < MorphineSections; ++q) {
      const float x = 24 + step * float(q % 5), y = 182 + (th + 4) * float(q / 5), px = x + 14, py = y + 40, pw = tw - 28, ph = th - 54;
      const bool on = q == section, has = morphineSectionControls(mo, q, list) > 0;
      const uint32_t ink2 = !has ? line : on ? accent : 0xa8aeb5;
      box(x, y, tw, th, on ? 0x221a14 : panel); frame(x, y, tw, th, on ? 4 : 2, on ? accent : line);
      text(x + 12, y + 8, tw - 40, morphineSectionName(q), 24, !has ? line : on ? bright : dim);
      if (!has) continue;
      switch (q) {
      case MsWave1: wave(px, py, pw, ph, MqWave1, 3, ink2); break;
      case MsWave2: wave(px, py, pw, ph, MqWave2, 3, ink2); break;
      case MsBody: centre(x + 6, py + 8, tw - 12, morphineParamText(mo, MqStructure), 32, on ? hazard : bright); break;
      case MsHit: {
        int l[MorphineCells];const int n = morphineSectionControls(mo, MsHit, l);const bool noise = l[0] == MqNoiseType, tick = l[n - 1] == MqTickTime;
        if (noise) rise(px, py, pw, ph, 0, .2f + v[MqNoiseTime] / 160.f, v[MqNoise] / 127.f, 0x62686f);
        if (tick) rise(px, py, pw, ph, 0, v[MqTickTime] / 400.f, v[MqTick] / 127.f, ink2);
        break;
      }
      case MsAmp: {
        const float at = v[MqAttack] / 127.f, dc = v[MqDecay] / 127.f, br = v[MqBreak] / 127.f, rl = v[MqRelease] / 127.f, x1 = 4 + at * pw * .3f, x2 = x1 + dc * (1 - br) * pw * .4f;
        const float pt[4][2] = {{0, ph}, {x1, 0}, {x2, ph * (1 - br)}, {std::min(pw, x2 + 6 + rl * br * pw * .4f), ph}}; path(px, py, pt, 4, 4, mv.amp > .05f && r.playing ? hazard : ink2);
        break;
      }
      case MsFilter: {
        const int kind = v[MqFilter];const float f = v[MqCutoff] / 127.f, top = v[MqResonance] / 127.f, gain = v[MqGain] / 63.f;
        float pt[25][2];
        for (int i = 0; i < 25; ++i) {
          const float d = (i / 24.f - f) * 6, bell = std::exp(-d * d * 3);float a = .5f;
          if (kind == 1) a = .5f / (1 + std::exp(d * 4)) + bell * top * .4f; else if (kind == 2) a = .5f / (1 + std::exp(-d * 4)) + bell * top * .4f; else if (kind == 3) a = .7f * std::exp(-d * d * (1 + top * 4));
          else if (kind == 4) a = .5f + .42f * gain / (1 + std::exp(d * 4)); else if (kind == 5) a = .5f + .42f * gain / (1 + std::exp(-d * 4)); else if (kind == 6) a = .5f + .42f * gain * std::exp(-d * d * (1 + top * 4));
          pt[i][0] = pw * i / 24.f; pt[i][1] = ph * (1 - std::min(a, 1.f));
        }
        path(px, py, pt, 25, 4, kind ? ink2 : line);
        break;
      }
      case MsFilterEnv: case MsModEnv: {
        const bool f = q == MsFilterEnv;const int depth = v[size_t(f ? MqFilterEnv : MqEnvDepth)], a = v[size_t(f ? MqFilterAttack : MqEnvAttack)], d = v[size_t(f ? MqFilterDecay : MqEnvDecay)];
        const bool live = f ? v[MqFilter] && depth : v[MqEnvTo] > 0;const float high = std::fabs(depth / 63.f);
        if (!live) { box(px, py + ph / 2, pw, 3, line); break; }
        const float s = depth < 0 ? -1.f : 1.f, mid = ph / 2, pt[3][2] = {{0, mid}, {4 + a / 127.f * pw * .45f, mid - s * high * mid}, {std::min(pw, 14 + (a / 127.f * .45f + d / 127.f * .52f) * pw), mid}};
        box(px, py + mid, pw, 2, line); path(px, py, pt, 3, 4, ink2);
        break;
      }
      case MsVelocity:
        for (int l = 0; l < 2; ++l) {   // each velocity: from which strength on, and how far it moves its value
          const int to = v[size_t(MqVelTo1 + 3 * l)];const float from = v[size_t(MqVelFrom1 + 3 * l)] / 127.f, by = v[size_t(MqVelAmount1 + 3 * l)] / 63.f, mid = ph / 2;
          const float pt[3][2] = {{0, mid}, {from * pw, mid}, {pw, mid - by * mid}}; path(px, py, pt, 3, 4, !to ? line : l ? 0x7f868d : ink2);
        }
        break;
      case MsRhythm: {
        const int n = morphineLength(mo), across = n > 16 ? 16 : n;const float cw = pw / float(across);
        for (int i = 0; i < n; ++i) {
          const int st = morphinePlays(mo, i) ? 1 + morphineStepAt(mo, i).accent : 0;const float h = n > 16 ? ph / 2 - 3 : ph, tall = h * (st == 2 ? 1 : st ? .66f : .16f), bx = px + cw * float(i % across), by = py + float(i / across) * (h + 6);
          box(bx, by + h - tall, std::max(3.f, cw - 3), tall, i == mv.step && r.playing ? 0xffffff : st == 2 ? hazard : st ? accent : 0x3a3f45);
        }
        break;
      }
      }
      if (q == MsAmp) disc(c, X(x + tw - 20), X(y + 20), X(9), mv.trigLed > .1f ? 0xff4020 : 0x3a1a14);   // the TRIGGER lamp
    }
    // ---- the chosen part's controls
    const float top = 402, high = 302;
    box(24, top, 976, high, panel); box(24, top, 976, 4, accent);
    const int count = morphineSectionControls(mo, section, list), at = std::clamp(int(g.moCell[size_t(sel)][size_t(section)]), 0, count - 1);
    const bool scan = section == MsWave1 || section == MsWave2;const int cols = scan ? 3 : count > 8 ? 5 : count > 6 ? 4 : count > 4 ? 3 : count, lines = (count + cols - 1) / cols;
    const float wide = scan ? 976 * .62f : 976, cw = wide / float(cols), ch = (high - 8) / float(lines);
    if (waves != MwReady) {   // (said where the waves would be)
      const float mx = scan ? 24 + wide : 24, mw = scan ? 976 - wide : 392;
      if (scan) { centre(mx + 8, top + 96, mw - 16, waves == MwMissing ? "NEEDS ITS WAVES" : "READING WAVES", 34, hazard); if (waves == MwMissing) { centre(mx + 8, top + 146, mw - 16, "AMALTHEA / MORPHINE", 26, bright); centre(mx + 8, top + 180, mw - 16, "SystemCore.bin", 26, bright); } }
      else centre(24, 216, mw, waves == MwMissing ? "NEEDS ITS WAVES" : "READING WAVES", 34, hazard);
    } else if (scan) wave(24 + wide + 12, top + 28, 976 - wide - 34, high - 56, section == MsWave1 ? MqWave1 : MqWave2, 7, accent);
    for (int i = 0; i < count; ++i) {
      const int k = list[i];const bool on = i == at, quiet = morphineQuiet(mo, k);const float x = 24 + float(i % cols) * cw, y = top + 6 + float(i / cols) * ch;
      if (on) { box(x + 4, y + 2, cw - 8, ch - 6, 0x221a14); frame(x + 4, y + 2, cw - 8, ch - 6, 3, accent); }
      const std::string t = morphineParamText(mo, k);const uint32_t col = quiet ? line : on ? hazard : bright;
      const float my = y + (ch - 40) / 2;
      if (morphineParamListed(k) || k == MqNote) chip(x + 14, my - 28, cw - 28, 60, "", on && !quiet, false), centre(x + 18, my - 12, cw - 36, t, t.size() > 14 ? 20 : t.size() > 10 ? 24 : 32, col);
      else {
        const float rad = std::min(cw * .2f, ch * .27f);
        float glow = 0;if (k == MqDecay && r.playing) glow = mv.amp; else if (k == MqTick || k == MqNoise) glow = mv.trigLed * .6f;
        knob(x + cw * .32f, my + 4, rad, morphineBar(mo, k), on && !quiet, quiet ? 0 : glow);
        text(x + cw * .32f + rad + 18, my - 14, cw * .68f - rad - 24, t, 36, col);
      }
      centre(x + 6, y + ch - 38, cw - 12, morphineParamLabel(k), 24, quiet ? line : on ? bright : dim);
    }
  };
  // ---- THRIFTY's panel (thrifty_ui.cpp; GRANOLA's too)
  ThriftyLook thriftyLook{accent, hazard, bright, dim, panel, line, ink}; thriftyLook.playing = r.playing;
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

  // ---- BYTEME's panel (the ROW page of a row that plays BYTEME). Above: CODE (the twelve pads, each a picture of its
  // sound; lit as it plays; a locked pad keeps a yellow corner), SOUND and BITS. Below: the eight STATES as glyphs (the
  // column's height its LEVEL, the dot its PITCH, the tail its ENVELOPE and GATE), each in its own colour, and STEPS,
  // the loop as the pass plays it: each step in the colour of the STATE it recalls, accents tall.
  auto bytemePanel = [&] {
    const auto &bt = r.bt;const auto &bv = g.btView[size_t(sel)];const auto &th = g.btThumbs[size_t(sel)];
    const int section = std::clamp(int(g.btSection[size_t(sel)]), 0, ByteSections - 1);
    const int pad = std::clamp(int(g.btPad[size_t(sel)]), 0, BytePads - 1), state = std::clamp(int(g.btState[size_t(sel)]), 0, ByteStates - 1);
    const int len = byteLength(bt), step = std::clamp(int(g.btStep[size_t(sel)]), 0, len - 1);
    int chosenList[12];const int chosenN = byteSectionControls(section, chosenList);
    const int chosen = chosenList[std::clamp(int(g.btCell[size_t(sel)][size_t(section)]), 0, chosenN - 1)];
    static const uint32_t stateCol[ByteStates] = {0xe0602a, 0xf2c230, 0x5fa8d3, 0x6cc070, 0xd05fa0, 0xe8ecef, 0xe04030, 0x9a7fe0};
    struct Sec { float x, y, w, h; };
    const Sec sec[ByteSections] = {{24, 182, 476, 264}, {504, 182, 244, 264}, {752, 182, 248, 264}, {24, 452, 476, 252}, {504, 452, 496, 252}};
    auto head = [&](int q) {
      const auto &z = sec[q];
      box(z.x, z.y, z.w, z.h, panel);
      box(z.x, z.y, z.w, 4, q == section ? accent : line);
      if (q == section) frame(z.x, z.y, z.w, z.h, 4, accent);
      text(z.x + 12, z.y + 10, z.w - 24, byteSectionName(q), 28, q == section ? accent : dim);
    };
    auto cellBg = [&](int k, float x, float y, float w, float h) { if (k == chosen) box(x + 2, y + 2, w - 4, h - 4, 0x221a14); };
    auto label = [&](int k, float x, float y, float w, const char *name) { centre(x, y, w, name, 24, k == chosen ? hazard : dim); };
    // CODE: the code big; the pads, two rows of six
    {
      const auto &z = sec[BsecCode];head(BsecCode);
      const bool onCode = chosen == BcCode;
      if (onCode) box(z.x + 150, z.y + 6, z.w - 160, 40, 0x221a14);
      text(z.x + 160, z.y + 6, z.w - 170, byteCodeText(bt.code), 40, onCode ? hazard : bright);
      const float tw = (z.w - 24) / 6, tht = (z.h - 64) / 2;
      for (int i = 0; i < BytePads; ++i) {
        const float x = z.x + 12 + (i % 6) * tw, y = z.y + 54 + (i / 6) * tht;
        const float led = std::clamp(bv.padLed[size_t(i)], 0.f, 1.f);
        const bool picked = i == pad;
        box(x + 3, y + 3, tw - 6, tht - 6, led > .15f ? 0x3a2414 : 0x15171a);
        const auto &pk = th.peak[size_t(i)];
        const float mid = y + tht / 2, half = tht / 2 - 12, bw = (tw - 18) / ByteThumb;
        const uint32_t wave = th.alg[size_t(i)] < 0 ? line : led > .15f ? 0xffd27a : picked ? bright : th.alg[size_t(i)] == BaFractal ? accent : th.alg[size_t(i)] == BaSpectrum ? 0x5fa8d3 : 0xc0c6cc;
        for (int b = 0; b < ByteThumb; ++b) { const float hgt = std::max(2.f, pk[size_t(b)] / 255.f * half); box(x + 9 + b * bw, mid - hgt, std::max(1.f, bw - 1), hgt * 2, wave); }
        if (bt.locked >> i & 1) box(x + 3, y + 3, 16, 16, hazard);
        if (picked) frame(x + 1, y + 1, tw - 2, tht - 2, 4, chosen == BcPad || chosen == BcLock ? hazard : accent);
      }
      if (chosen == BcLock) { const float x = z.x + 12 + (pad % 6) * tw, y = z.y + 54 + (pad / 6) * tht; box(x + 3, y + 3, 16, 16, (bt.locked >> pad & 1) ? hazard : accent); }
      disc(c, X(z.x + 130), X(z.y + 24), X(10), bv.trigLed > .1f ? 0xff4020 : 0x3a1a14);   // the TRIGGER lamp
    }
    // SOUND: ALGORITHM as a chip, VOLUME, TRANSPOSE, STEREO as knobs
    {
      const auto &z = sec[BsecSound];head(BsecSound);
      const int ks[4] = {YpAlg, YpVolume, YpTranspose, YpStereo};
      const float cw = z.w / 2, ch = (z.h - 40) / 2;
      for (int i = 0; i < 4; ++i) {
        const int k = ks[i];const float x = z.x + (i % 2) * cw, y = z.y + 40 + (i / 2) * ch;
        cellBg(k, x, y, cw, ch);
        if (k == YpAlg) chip(x + 8, y + ch / 2 - 36, cw - 16, 46, byteParamText(bt, k), k == chosen, false);
        else knob(x + cw / 2, y + ch / 2 - 14, std::min(cw, ch) * .22f, byteParamBar(bt, k), k == chosen, k == YpVolume ? bv.out : 0.f);
        label(k, x, y + ch - 30, cw, byteParamLabel(k));
      }
    }
    // BITS: the GENERATOR and its FORM as words, A, B, EVOLVE as knobs, LOOP as its passes
    {
      const auto &z = sec[BsecBits];head(BsecBits);
      const int ks[6] = {YpGen, YpForm, YpA, YpB, YpEvolve, YpLoop};
      const float cw = z.w / 2, ch = (z.h - 40) / 3;
      for (int i = 0; i < 6; ++i) {
        const int k = ks[i];const float x = z.x + (i % 2) * cw, y = z.y + 40 + (i / 2) * ch;
        cellBg(k, x, y, cw, ch);
        const bool on = k == chosen;
        if (k == YpGen || k == YpForm || k == YpLoop) {
          std::string v = byteParamText(bt, k);
          if (k == YpLoop) v = std::to_string(byteLoopPasses(bt)) + "X";
          centre(x, y + 6, cw, v, 32, on ? hazard : bright);
        } else {
          const float bw = cw - 28;
          box(x + 14, y + 18, bw, 10, line); box(x + 14, y + 14, std::max(6.f, byteParamBar(bt, k) * bw), 18, on ? hazard : accent);
        }
        label(k, x, y + ch - 30, cw, byteParamLabel(k));
      }
    }
    // STATES: eight glyphs; under them the chosen STATE's eight values as bars
    {
      const auto &z = sec[BsecStates];head(BsecStates);
      const float gw = (z.w - 24) / ByteStates, gy = z.y + 44, gh = 112;
      for (int i = 0; i < ByteStates; ++i) {
        const float x = z.x + 12 + i * gw;
        const auto &q = bt.st[size_t(i)];
        const uint32_t col = stateCol[i];
        const bool picked = i == state, playing = bv.state == i && r.playing;
        box(x + 3, gy, gw - 6, gh, playing ? 0x2b2219 : 0x15171a);
        const float lvl = q[SpLevel] / 100.f, hgt = std::max(4.f, lvl * (gh - 20));
        box(x + 10, gy + gh - 6 - hgt, 10, hgt, col);                              // LEVEL
        const float tail = std::clamp(byteStateBar(bt, i, SpEnvelope) * .6f + byteStateBar(bt, i, SpGate) * .4f, 0.f, 1.f);
        box(x + 20, gy + gh - 12, std::max(3.f, tail * (gw - 30)), 6, col);         // ENVELOPE and GATE: the tail
        const float py = gy + gh - 10 - byteStateBar(bt, i, SpPitch) * (gh - 20);
        disc(c, X(x + gw - 16), X(py), X(6), col);                                  // PITCH
        centre(x, gy + 4, gw, std::to_string(i + 1), 26, picked ? hazard : dim);
        if (picked) frame(x + 1, gy - 2, gw - 2, gh + 4, 4, chosen == BcState ? hazard : accent);
      }
      static const char *shortName[ByteStateParams] = {"PAD", "PIT", "LVL", "ENV", "GAT", "PAN", "REV", "ECH"};
      const float bw = (z.w - 24) / ByteStateParams, by = gy + gh + 14;
      for (int sp = 0; sp < ByteStateParams; ++sp) {
        const int k = BcStateParam + sp;const bool on = k == chosen;
        const float x = z.x + 12 + sp * bw, h = 50, v = byteStateBar(bt, state, sp);
        if (on) box(x + 2, by - 4, bw - 4, h + 38, 0x221a14);
        box(x + bw / 2 - 5, by, 10, h, line);
        if (sp == SpPitch || sp == SpPan) { const float m = by + h / 2, d = (v - .5f) * h; box(x + bw / 2 - 9, std::min(m, m - d), 18, std::max(4.f, std::fabs(d)), on ? hazard : stateCol[state]); }
        else box(x + bw / 2 - 9, by + h - std::max(4.f, v * h), 18, std::max(4.f, v * h), on ? hazard : stateCol[state]);
        centre(x, by + h + 6, bw, shortName[sp], 22, on ? hazard : dim);
      }
    }
    // STEPS: the SOURCE and WANDER; the loop, one cell a step (two rows past sixteen)
    {
      const auto &z = sec[BsecSteps];head(BsecSteps);
      const bool onSrc = chosen == YpSource, onW = chosen == YpWander;
      if (onSrc) box(z.x + 132, z.y + 6, 150, 40, 0x221a14);
      text(z.x + 142, z.y + 8, 136, byteParamText(bt, YpSource), 32, onSrc ? hazard : bright);
      text(z.x + 290, z.y + 12, 80, byteParamLabel(YpWander), 22, onW ? hazard : dim);
      box(z.x + 380, z.y + 20, 100, 8, line); box(z.x + 380, z.y + 16, std::max(6.f, byteParamBar(bt, YpWander) * 100), 16, onW ? hazard : accent);
      const int perRow = len > 16 ? 16 : len, rowsN = len > 16 ? 2 : 1;
      const float cw = (z.w - 24) / std::max(perRow, 8), rh = rowsN == 2 ? 70 : 140, top = z.y + 56;
      const bool stepCtl = chosen == BcStep || chosen == BcStepState || chosen == BcStepLock || chosen == BcStepGlide;
      for (int i = 0; i < len; ++i) {
        const float x = z.x + 12 + (i % perRow) * cw, y = top + (i / perRow) * (rh + 8);
        const int v = i < ByteLoopMax ? bv.steps[size_t(i)] : -1;
        const bool now = i == bv.step && r.playing;
        box(x + 2, y, cw - 4, rh, now ? 0x3a3f45 : 0x15171a);
        if (v >= 0) {
          const int stn = v & 7;const bool acc = v >= 8;
          const float hgt = acc ? rh - 22 : (rh - 22) * .55f;
          box(x + 5, y + rh - 14 - hgt, cw - 10, hgt, now ? 0xffffff : stateCol[stn]);
        }
        const auto &st = bt.step[size_t(i)];
        if (st.lock) box(x + 5, y + rh - 10, cw - 10, 6, hazard);                  // locked to its own STATE
        if (st.glide) thick(c, (x + 6) * S, (y + 14) * S, (x + cw - 6) * S, (y + 4) * S, 4 * S, bright);   // a glide into it
        if (i == step && stepCtl) frame(x, y - 2, cw, rh + 4, 4, hazard);
      }
      if (stepCtl) {   // the chosen step's own STATE, LOCK and GLIDE
        const auto &st = bt.step[size_t(step)];
        const float y = z.y + z.h - 40;
        text(z.x + 14, y - 2, 130, "STEP " + std::to_string(step + 1), 26, chosen == BcStep ? hazard : bright);
        const int sn = std::clamp(int(st.state), 0, ByteStates - 1);
        box(z.x + 150, y - 4, 44, 32, stateCol[sn]);
        if (chosen == BcStepState) frame(z.x + 146, y - 8, 52, 40, 3, hazard);
        centre(z.x + 150, y - 1, 44, std::to_string(sn + 1), 26, ink);
        text(z.x + 226, y - 2, 110, st.lock ? "LOCK" : "FREE", 26, chosen == BcStepLock ? hazard : st.lock ? bright : dim);
        text(z.x + 350, y - 2, 130, st.glide ? "GLIDE" : "SNAP", 26, chosen == BcStepGlide ? hazard : st.glide ? bright : dim);
      }
    }
  };

  // ---- NEURAL's panel (the ROW page of a row that plays NEURAL): Axon's network on the left: neuron 1 (it hears the
  // clock) in the middle, 2 to 7 round it; the connections drawn with a lamp at the listener's end; round each neuron
  // its THRESHOLD as marks, its count lit; a firing flashes it. The selected neuron ringed; on NETWORK the target too.
  // On the right the selected neuron's sections: tabs, then its knobs.
  auto neuralPanel = [&] {
    const auto &ne = r.ne;const auto &nv = g.neView[size_t(sel)];
    const int section = std::clamp(int(g.neSection[size_t(sel)]), 0, NeuralSections - 1);
    const int neuron = std::clamp(int(g.neNeuron[size_t(sel)]), 0, NeuralNeurons - 1);
    int target = std::clamp(int(g.neTarget[size_t(sel)]), 0, NeuralNeurons - 1);
    if (target == neuron) target = (neuron + 1) % NeuralNeurons;
    const bool wiring = section == NsecNetwork;
    // the network
    box(24, 182, 480, 522, panel);
    box(24, 182, 480, 4, wiring ? accent : line);
    if (wiring) frame(24, 182, 480, 522, 4, accent);
    const float cx = 264, cy = 452, R = 178, nr = 38;
    auto at = [&](int i, float &px, float &py) { if (!i) { px = cx; py = cy; return; } const float a = (-90 + (i - 1) * 60) * 3.14159265f / 180; px = cx + std::cos(a) * R; py = cy + std::sin(a) * R; };
    const uint8_t reached = neuralReached(ne);
    // the clock, into neuron 1: a lamp that blinks on each pulse
    const bool tick = r.playing && nv.pulse >= 0 && (nv.pulse & 1) == 0;
    disc(c, X(52), X(212), X(10), tick ? hazard : 0x3a3f45);
    thick(c, 52 * S, 212 * S, (cx - nr * .7f) * S, (cy - nr * .7f) * S, 2 * S, tick ? 0x8a6a20 : line);
    for (int i = 0; i < NeuralNeurons; ++i) for (int j = 0; j < NeuralNeurons; ++j) {
      const bool wired = ne.to[size_t(i)] >> j & 1, candidate = wiring && i == neuron && j == target;
      if (!wired && !candidate) continue;
      float ax, ay, bx, by; at(i, ax, ay); at(j, bx, by);
      const float dx = bx - ax, dy = by - ay, d = std::max(1.f, std::sqrt(dx * dx + dy * dy)), ux = dx / d, uy = dy / d;
      const float sx = ax + ux * nr, sy = ay + uy * nr, ex = bx - ux * (nr + 8), ey = by - uy * (nr + 8);
      const bool mine = i == neuron || j == neuron;
      const float glow = std::clamp(nv.fire[size_t(i)], 0.f, 1.f);
      const uint32_t col = candidate && !wired ? 0xe8ecef : glow > .3f ? 0xffd0a0 : mine ? hazard : 0x8a6a4a;
      if (candidate && !wired) { for (int q = 0; q < 12; q += 2) thick(c, (sx + (ex - sx) * q / 12) * S, (sy + (ey - sy) * q / 12) * S, (sx + (ex - sx) * (q + 1) / 12) * S, (sy + (ey - sy) * (q + 1) / 12) * S, 4 * S, col); }
      else thick(c, sx * S, sy * S, ex * S, ey * S, (mine ? 5 : 3) * S, col);
      disc(c, X(ex), X(ey), X(7), col);   // the listener's end
    }
    for (int i = 0; i < NeuralNeurons; ++i) {
      float px, py; at(i, px, py);
      const auto &q = ne.n[size_t(i)];
      const int thr = std::clamp(int(q[NnThreshold]), 0, NeuralMaxThreshold), count = std::min(int(nv.count[size_t(i)]), thr);
      const float f = std::clamp(nv.fire[size_t(i)], 0.f, 1.f), rt = std::clamp(nv.ratchet[size_t(i)], 0.f, 1.f);
      const bool me = i == neuron, tgt = wiring && i == target, live = reached >> i & 1;
      const bool muted = ne.v[size_t(i)][NvMute] != 0;
      if (me) disc(c, X(px), X(py), X(nr + 12), hazard);
      else if (tgt) disc(c, X(px), X(py), X(nr + 10), bright);
      disc(c, X(px), X(py), X(nr + 4), f > .05f ? accent : line);
      disc(c, X(px), X(py), X(nr), f > .05f ? 0x4a2410 : 0x15171a);
      if (f > .05f) disc(c, X(px), X(py), X(nr * f), accent);
      if (rt > .05f) disc(c, X(px), X(py), X(nr * .35f * rt), 0xffffff);
      // the threshold: a mark round it for each pulse it waits for, those counted lit
      const int marks = thr + 1;
      for (int t = 0; t < marks; ++t) {
        const float a = (-90 + t * 360.f / marks) * 3.14159265f / 180, rr = nr + (me ? 22 : 18);
        disc(c, X(px + std::cos(a) * rr), X(py + std::sin(a) * rr), X(4), t < count ? hazard : t == marks - 1 ? 0x9aa2aa : 0x3a3f45);
      }
      centre(px - nr, py - 24, nr * 2, std::to_string(i + 1), 44, !live ? line : f > .5f ? ink : muted ? dim : bright);
      if (muted) box(px - nr + 8, py + 22, nr * 2 - 16, 4, 0x8a3020);
    }
    // the neuron's sections
    const float tw = 488.f / NeuralSections;
    for (int q = 0; q < NeuralSections; ++q) {
      const bool on = q == section;
      box(512 + q * tw, 182, tw - 4, 52, on ? accent : panel);
      centre(512 + q * tw, 194, tw - 4, neuralSectionShort(q), 28, on ? ink : dim);
    }
    box(512, 242, 488, 462, panel);
    text(528, 252, 120, std::to_string(neuron + 1), 52, hazard);
    text(584, 260, 400, neuralRoleName(ne.role[size_t(neuron)]), 36, bright);
    const float envv = std::clamp(nv.env[size_t(neuron)], 0.f, 1.f);
    box(528, 314, 456, 6, line);
    if (envv > .01f) box(528, 314, 456 * envv, 6, accent);
    if (wiring) {   // whom it listens to and who listens to it; the target big, connected or not
      const bool on = ne.to[size_t(neuron)] >> target & 1;
      centre(512, 352, 488, std::to_string(neuron + 1) + " > " + std::to_string(target + 1), 96, on ? hazard : bright);
      chip(612, 480, 288, 70, on ? "CONNECTED" : "CUT", on, on);
      std::string from;
      for (int i = 0; i < NeuralNeurons; ++i) if (ne.to[size_t(i)] >> neuron & 1) from += (from.empty() ? "" : " ") + std::to_string(i + 1);
      if (!neuron) from = "CLOCK";
      text(528, 590, 120, "HEARS", 28, dim);
      text(650, 584, 340, from.empty() ? "-" : from, 40, from.empty() ? line : bright);
      std::string to;
      for (int j = 0; j < NeuralNeurons; ++j) if (ne.to[size_t(neuron)] >> j & 1) to += (to.empty() ? "" : " ") + std::to_string(j + 1);
      text(528, 646, 120, "SENDS", 28, dim);
      text(650, 640, 340, to.empty() ? "-" : to, 40, to.empty() ? line : bright);
      return;
    }
    int list[12];const int count = neuralSectionControls(section, list);
    const int cell = std::clamp(int(g.neCell[size_t(sel)][size_t(section)]), 0, std::max(0, count - 1));
    const int cols = 3, rowsN = (count + cols - 1) / cols;
    const float cw = 488.f / cols, ch = std::min(128.f, 376.f / rowsN);
    for (int i = 0; i < count; ++i) {
      const int k = list[i];const bool on = i == cell, nk = k >= NeuralNeuronControl;
      const float x = 512 + (i % cols) * cw, y = 326 + (i / cols) * ch;
      if (on) box(x + 2, y + 2, cw - 4, ch - 4, 0x221a14);
      const int pk = nk ? k - NeuralNeuronControl : k;
      const int steps = nk ? neuralNeuronSteps(pk) : neuralVoiceSteps(pk);
      const std::string v = nk ? neuralNeuronText(ne, neuron, pk) : neuralVoiceText(ne, neuron, pk);
      if (steps && steps <= 4) chip(x + 10, y + ch / 2 - 36, cw - 20, 46, v, on, false);
      else if (steps) centre(x, y + ch / 2 - 40, cw, v, 40, on ? hazard : bright);   // a count: the number, big
      else {
        float glow = 0;
        if (pk == NvOscDecay && !nk) glow = envv;
        knob(x + cw / 2, y + ch / 2 - 14, std::min(cw, ch) * .22f, nk ? neuralNeuronBar(ne, neuron, pk) : neuralVoiceBar(ne, neuron, pk), on, glow);
      }
      centre(x, y + ch - 30, cw, nk ? neuralNeuronLabel(pk) : neuralVoiceLabel(pk), 24, on ? hazard : dim);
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
    const int top = 112, cellW = 118, cellH = 76, gap = 4;
    for (int k = 0; k < count; ++k) {
      const int x = 24 + (k % 8) * (cellW + gap), y = top + (k / 8) * (cellH + gap);
      const bool full = snapshots ? g.stored[size_t(k)] : g.sessionState[size_t(k)] == 1, damaged = !snapshots && g.sessionState[size_t(k)] == 2;
      const bool on = k == slot && (snapshots || !g.sessionNew);
      box(x, y, cellW, cellH, full ? 0x4a2a14 : damaged ? 0x5a1414 : panel);
      if (k == active) box(x, y + cellH - 8, cellW, 8, hazard);
      if (on) frame(x, y, cellW, cellH, 5, accent);
      centre(x, y + cellH / 2 - 20, cellW, std::to_string(k + 1), 34, on ? bright : full ? 0xf0c8a0 : dim);
    }
    goto popups;
  }
  // ================= MIXER: a strip per row
  if (e.page == Page::DrumaticMixer) {
    stripes(24, 22, 40, 64);
    text(80, 24, 660, "MIXER", 52, accent);
    const bool anySolo = g.anySolo();
    for (int k = 0; k < g.rows; ++k) {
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
    if (g.settingsTab == DtSpeakers) {   // SPEAKERS: every output there is and the channel it plays (every appliance's)
      float meters[SpeakerOutputs];for (int k = 0; k < SpeakerOutputs; ++k) meters[k] = speakerMeters()[size_t(k)].load(std::memory_order_relaxed);
      drawSpeakersTab(c, e.speakerMap, g.settingsField, accent, meters);
      goto popups;
    }
    const int fields = drumaticSettingsFields(g.settingsTab), rowH = g.settingsTab == DtTempo ? 150 : fields > 6 ? 91 : 104;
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
      if (bar < 0) { text(360, y + 13, 620, value, 60, on ? bright : dim); continue; }   // (ON / OFF, a PROFILE)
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
    if (e.hostSeat() < 0) {   // (a PARLIAMENT seat: no track number)
      box(24, 14, 120, 78, accent);
      centre(24, 22, 120, std::to_string(sel + 1), 48, ink);
    }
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
        text(36, y + 6, nameW - 24, d <= GdTone ? std::to_string(d + 1) + " " + drumaticMacroName(r, d) : std::string(drumaticDestName(d)), 26, here ? accent : moving ? bright : dim);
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
    const int setting = drumaticRowTabPlace(r.engine, drumaticRowTab(g.setting)) < 0 ? int(DsEngine) : g.setting;   // (ENGINE's tab gone with MEKANOS)
    const int tab = drumaticRowTab(setting), tabs = drumaticRowTabsOf(r.engine), tabW = 976 / tabs;
    for (int k = 0; k < tabs; ++k) {
      const bool here = drumaticRowTabShown(r.engine, k) == tab;
      box(24 + k * tabW, 142, tabW - 6, 60, here ? accent : panel);
      centre(24 + k * tabW, 150, tabW - 6, drumaticRowTabName(drumaticRowTabShown(r.engine, k)), 38, here ? ink : dim);
    }
    const int first = drumaticRowTabFirst(tab), count = drumaticRowTabCount(tab, r.engine);
    const bool tight = count > 6;   // (a HOLOS row's RHYTHM: eight)
    const int rowH = tight ? 67 : count > 5 ? 88 : 104, h = rowH - 8, o = (h - 96) / 2, nameSize = tight ? 36 : 40;   // (six on SOUND: ENGINE first)
    for (int i = 0; i < count; ++i) {
      const int s = first + i, y = 216 + i * rowH;
      const bool on = setting == s, quiet = s >= DsEngineTab ? mekanosEngineQuiet(r.mk, s - DsEngineTab) : (s == DsCutoff || s == DsResonance) && r.filter == GfOff;
      box(24, y, 976, h, on ? chosen : panel);
      if (on) frame(24, y, 976, h, 5, accent);
      text(52, y + 26 + o, 300, drumaticSettingName(s, r.engine), nameSize, on ? accent : quiet ? line : dim);
      const std::string value = drumaticSettingValue(r, s, r.engine);
      const float bar = drumaticSettingBar(r, s, r.engine);
      if (s == DsOut) { drawTrackOut(c, r.out, e.speakerMap.present, 360, y + 8, h - 16); continue; }   // OUT: its channels in their colours
      if (s == DsRatchets) {   // OFF | ON, and their share when on
        for (int k = 0; k < 2; ++k) {
          const bool lit = (k == 1) == r.feel.ratchets;
          box(360 + k * 110, y + 8, 100, h - 16, lit ? (on ? accent : 0x6a3a1a) : ink);
          centre(360 + k * 110, y + h / 2 - 14, 100, k ? "ON" : "OFF", 30, lit ? (on ? ink : bright) : line);
        }
        if (r.feel.ratchets) {
          const uint32_t fill = on ? accent : dim;
          box(600, y + 42 + o, 200, 14, line); box(600, y + 38 + o, std::max(6.f, 200 * bar), 22, fill);
          text(830, y + 26 + o, 160, value, nameSize, on ? bright : dim);
        }
      } else if (bar < 0 || s == DsTune) text(360, y + 20 + o, 620, value, tight ? 44 : 52, on ? bright : quiet ? line : dim);
      else {
        const uint32_t fill = on ? accent : quiet ? line : dim;
        box(360, y + 42 + o, 440, 14, line);
        if (drumaticSettingCentred(s)) box(360 + 220 + std::min(0.f, (bar - .5f) * 440), y + 38 + o, std::max(6.f, std::fabs(bar - .5f) * 440), 22, fill);
        else box(360, y + 38 + o, std::max(6.f, 440 * bar), 22, fill);
        text(830, y + 26 + o, 160, value, nameSize, on ? bright : quiet ? line : dim);
      }
    }
    goto popups;
  }
  // ================= the ROW page: the rows above, the selected row's rack beneath
  {
    rows(52, true);
    const int wx = 24, wy = 182, ww = 976, wh = 520;
    if (r.engine == DeBdsm) bdsmPanel();
    else if (r.engine == DeGleetch) gleetchPanel();
    else if (r.engine == DeNeural) neuralPanel();
    else if (r.engine == DeByteme) bytemePanel();
    else if (r.engine == DeMekanos) mekanosPanel();
    else if (r.engine == DeMorphine) morphinePanel();
    else if (r.engine == DeThrifty) thriftyPanel(c, r.th, g.thView[size_t(sel)], g.thSection[size_t(sel)], g.thCell[size_t(sel)][size_t(std::min<int>(g.thSection[size_t(sel)], ThriftySections - 1))], thriftyLook);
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
    } else centre(100, 714, 440, drumaticRowName(r), 38, bright);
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
    const bool knob = detail && r.engine == DeHolos && e.page == Page::DrumaticRow && g.holPanel[size_t(sel)] < HolosUnits && count && e.notice == holosParamName(m, pr);
    // a control of BDSM's panel just turned: its bar (or its choices) under the value
    int bdk = -1;
    if (detail && r.engine == DeBdsm && e.page == Page::DrumaticRow) {
      const int sc = std::clamp(int(g.bdSection[size_t(sel)]), 0, BdsmSections - 1);
      int l[8];const int ln = bdsmSectionControls(sc, l);
      const int k = l[std::clamp(int(g.bdCell[size_t(sel)][size_t(sc)]), 0, ln - 1)];
      if (e.notice == bdsmParamName(k)) bdk = k;
    }
    // a control of GLEETCH's panel just turned (or its RANDOM range): its bar, its choices, or the range from the middle
    int glk = -1;bool glRange = false;
    if (detail && r.engine == DeGleetch && e.page == Page::DrumaticRow) {
      const int sc = std::clamp(int(g.glSection[size_t(sel)]), 0, GleetchSections - 1);
      int l[8];const int ln = gleetchSectionControls(r.gl, sc, l);
      const int k = l[std::clamp(int(g.glCell[size_t(sel)][size_t(sc)]), 0, ln - 1)];
      if (e.notice == gleetchParamName(k)) glk = k;
      else if (e.notice == std::string(gleetchParamName(k)) + " RANGE") { glk = k; glRange = true; }
    }
    // a control of NEURAL's panel just turned: its bar, or its choices
    int nek = -1;bool neN = false;
    if (detail && r.engine == DeNeural && e.page == Page::DrumaticRow) {
      const int sc = std::clamp(int(g.neSection[size_t(sel)]), 0, NeuralSections - 1);
      int l[12];const int ln = neuralSectionControls(sc, l);
      if (ln) {
        const int k = l[std::clamp(int(g.neCell[size_t(sel)][size_t(sc)]), 0, ln - 1)];
        neN = k >= NeuralNeuronControl;
        const int pk = neN ? k - NeuralNeuronControl : k;
        if (e.notice == (neN ? neuralNeuronName(pk) : neuralVoiceName(pk))) nek = pk;
      }
    }
    // a control of BYTEME's panel just turned: its bar (centred for PITCH, TRANSPOSE, PAN)
    int btk = -1;
    if (detail && r.engine == DeByteme && e.page == Page::DrumaticRow) {
      const int sc = std::clamp(int(g.btSection[size_t(sel)]), 0, ByteSections - 1);
      int l[12];const int ln = byteSectionControls(sc, l);
      const int k = l[std::clamp(int(g.btCell[size_t(sel)][size_t(sc)]), 0, ln - 1)];
      if ((k < ByteParams || k >= BcStateParam) && e.notice == byteControlName(k)) btk = k;
    }
    // a control of MEKANOS's panel just turned: its bar, its choices, or centred
    int mkk = -1;
    if (detail && r.engine == DeMekanos && e.page == Page::DrumaticRow) {
      const int sc = std::clamp(int(g.mkSection[size_t(sel)]), 0, MekanosSections - 1);
      int l[8];const int ln = mekanosSectionControls(sc, l);
      const int k = l[std::clamp(int(g.mkCell[size_t(sel)][size_t(sc)]), 0, ln - 1)];
      if (e.notice == mekanosParamName(k)) mkk = k;
    }
    int mok = -1;   // a control of MORPHINE's panel just turned: the same
    if (detail && r.engine == DeMorphine && e.page == Page::DrumaticRow) {
      const int sc = std::clamp(int(g.moSection[size_t(sel)]), 0, MorphineSections - 1);
      int l[MorphineCells];const int ln = morphineSectionControls(r.mo, sc, l);
      if (ln) { const int k = l[std::clamp(int(g.moCell[size_t(sel)][size_t(sc)]), 0, ln - 1)]; if (e.notice == morphineParamName(k)) mok = k; }
    }
    int thk = -1;   // and of THRIFTY's
    if (detail && r.engine == DeThrifty && e.page == Page::DrumaticRow) {
      const int sc = std::clamp(int(g.thSection[size_t(sel)]), 0, ThriftySections - 1);
      int l[ThriftyCells];const int ln = thriftySectionControls(sc, l), k = l[std::clamp(int(g.thCell[size_t(sel)][size_t(sc)]), 0, ln - 1)];
      if (e.notice == thriftyParamName(k)) thk = k;
    }
    if (thk >= 0) {
      text(60, y + 34, 900, e.notice, 40, dim);
      text(60, y + 84, 900, e.noticeDetail, 96, bright);
      thriftyPopupBar(c, r.th, thk, thriftyLook, 60, y + 214, 904, 30);
    }
    else if (mok >= 0) {
      text(60, y + 34, 900, e.notice, 40, dim);
      text(60, y + 84, 900, e.noticeDetail, e.noticeDetail.size() > 12 ? 72 : 96, bright);
      const int bx = 60, by = y + 214, bw = 904, bh = 30, choices = morphineParamListed(mok) ? morphineParamMax(mok) + 1 : 0;
      const float bar = morphineBar(r.mo, mok);
      box(bx, by, bw, bh, line);
      if (choices && choices <= 16) { const int now = r.mo.v[size_t(mok)]; for (int k = 0; k < choices; ++k) box(bx + k * bw / choices + 2, by, bw / choices - 4, bh, k == now ? accent : 0x3a3f45); }
      else if (morphineParamCentred(mok)) { box(bx + bw / 2 + std::min(0.f, (bar - .5f) * bw), by, std::max(6.f, std::fabs(bar - .5f) * bw), bh, accent); box(bx + bw / 2 - 2, by - 8, 4, bh + 16, dim); }
      else box(bx, by, std::max(6.f, bar * bw), bh, accent);
    }
    else if (mkk >= 0) {
      text(60, y + 34, 900, e.notice, 40, dim);
      text(60, y + 84, 900, e.noticeDetail, e.noticeDetail.size() > 12 ? 72 : 96, bright);
      const int bx = 60, by = y + 214, bw = 904, bh = 30, steps = mekanosParamSteps(mkk);
      const float bar = mekanosBar(r.mk, mkk);
      box(bx, by, bw, bh, line);
      if (steps && steps <= 16) { const int at = r.mk.v[size_t(mkk)]; for (int k = 0; k < steps; ++k) box(bx + k * bw / steps + 2, by, bw / steps - 4, bh, k == at ? accent : 0x3a3f45); }
      else if (mekanosParamCentred(mkk)) { box(bx + bw / 2 + std::min(0.f, (bar - .5f) * bw), by, std::max(6.f, std::fabs(bar - .5f) * bw), bh, accent); box(bx + bw / 2 - 2, by - 8, 4, bh + 16, dim); }
      else box(bx, by, std::max(6.f, bar * bw), bh, accent);
    }
    else if (btk >= 0) {
      const bool stp = btk >= BcStateParam;const int sp = btk - BcStateParam, stn = std::clamp(int(g.btState[size_t(sel)]), 0, ByteStates - 1);
      text(60, y + 34, 900, (stp ? "STATE " + std::to_string(stn + 1) + "  " : std::string()) + e.notice, 40, dim);
      text(60, y + 84, 900, e.noticeDetail, 96, bright);
      const int bx = 60, by = y + 214, bw = 904, bh = 30;
      const float bar = stp ? byteStateBar(r.bt, stn, sp) : byteParamBar(r.bt, btk);
      const bool centred = stp ? (sp == SpPitch || sp == SpPan) : btk == YpTranspose;
      const int steps = stp ? (sp == SpPad ? BytePads : 0) : (byteParamMax(btk) - byteParamMin(btk) + 1 <= 12 ? byteParamMax(btk) - byteParamMin(btk) + 1 : 0);
      box(bx, by, bw, bh, line);
      if (steps) { const int at = int(std::lround(bar * (steps - 1))); for (int k = 0; k < steps; ++k) box(bx + k * bw / steps + 2, by, bw / steps - 4, bh, k == at ? accent : 0x3a3f45); }
      else if (centred) { box(bx + bw / 2 + std::min(0.f, (bar - .5f) * bw), by, std::max(6.f, std::fabs(bar - .5f) * bw), bh, accent); box(bx + bw / 2 - 2, by - 8, 4, bh + 16, dim); }
      else box(bx, by, std::max(6.f, bar * bw), bh, accent);
    }
    else if (nek >= 0) {
      const int nn = std::clamp(int(g.neNeuron[size_t(sel)]), 0, NeuralNeurons - 1);
      text(60, y + 34, 900, std::to_string(nn + 1) + "  " + e.notice, 40, dim);
      text(60, y + 84, 900, e.noticeDetail, 96, bright);
      const int bx = 60, by = y + 214, bw = 904, bh = 30, steps = neN ? neuralNeuronSteps(nek) : neuralVoiceSteps(nek);
      const float bar = neN ? neuralNeuronBar(r.ne, nn, nek) : neuralVoiceBar(r.ne, nn, nek);
      box(bx, by, bw, bh, line);
      if (steps && steps <= 6) { const int at = int(std::lround(bar * (steps - 1))); for (int k = 0; k < steps; ++k) box(bx + k * bw / steps + 2, by, bw / steps - 4, bh, k == at ? accent : 0x3a3f45); }
      else if (!neN && neuralVoiceCentred(nek)) { box(bx + bw / 2 + std::min(0.f, (bar - .5f) * bw), by, std::max(6.f, std::fabs(bar - .5f) * bw), bh, accent); box(bx + bw / 2 - 2, by - 8, 4, bh + 16, dim); }
      else box(bx, by, std::max(6.f, bar * bw), bh, accent);
    }
    else if (glk >= 0) {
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
