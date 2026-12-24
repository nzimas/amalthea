// SPDX-License-Identifier: GPL-3.0-or-later
// ARSONIST's screens (docs/ARSONIST.md): the six band members as plates under the song; a member's instrument (the
// fretboard lit where the strings ring, the kit) over its pedalboard, amp and cabinet. Black, bone and blood; big
// type, no instructions.
#include "core.hpp"
#include "arsonist.hpp"
#include "arsonist_gen.hpp"
#include "ui.hpp"
#include <algorithm>
#include <cmath>
namespace amalthea {
namespace {
void disc(Canvas &c, float cx, float cy, float r, uint32_t col) {
  for (int y = int(cy - r - 1); y <= int(cy + r + 1); ++y)
    for (int x = int(cx - r - 1); x <= int(cx + r + 1); ++x) { const float dx = x + .5f - cx, dy = y + .5f - cy; if (dx * dx + dy * dy <= r * r) c.rect(x, y, 1, 1, col); }
}
void ring(Canvas &c, float cx, float cy, float r, float t, uint32_t col) {
  for (int y = int(cy - r - 1); y <= int(cy + r + 1); ++y)
    for (int x = int(cx - r - 1); x <= int(cx + r + 1); ++x) { const float dx = x + .5f - cx, dy = y + .5f - cy, d = std::sqrt(dx * dx + dy * dy); if (d <= r && d >= r - t) c.rect(x, y, 1, 1, col); }
}
void thick(Canvas &c, float x0, float y0, float x1, float y1, float t, uint32_t col) {
  const float len = std::max(std::fabs(x1 - x0), std::fabs(y1 - y0));
  const int steps = std::max(1, int(len));
  for (int k = 0; k <= steps; ++k) { const float q = float(k) / float(steps); c.rect(int(x0 + (x1 - x0) * q - t / 2), int(y0 + (y1 - y0) * q - t / 2), std::max(1, int(t)), std::max(1, int(t)), col); }
}
// A flame: a teardrop whose edge flickers, filled from `col` at the root to `tip` at the top.
void flame(Canvas &c, float cx, float base, float w, float h, uint32_t col, uint32_t tip) {
  for (int y = 0; y < int(h); ++y) {
    const float q = float(y) / h;                    // 0 base .. 1 tip
    const float half = w * 0.5f * std::sqrt(std::max(0.f, 1 - q)) * (0.55f + 0.45f * std::sin(3.1416f * std::min(1.f, q * 1.6f)));
    const uint32_t k = q > 0.55f ? tip : col;
    c.rect(int(cx - half), int(base - y), std::max(1, int(2 * half)), 1, k);
  }
}
uint32_t dimmed(uint32_t c, float f) {
  const uint32_t r = uint32_t(float(c >> 16 & 255) * f), g = uint32_t(float(c >> 8 & 255) * f), b = uint32_t(float(c & 255) * f);
  return r << 16 | g << 8 | b;
}
} // namespace

// ARSONIST's mark: three tongues of fire rising from a thorned ring, in a size x size square.
void drawArsonistMark(Canvas &c, int x, int y, int size, uint32_t accent) {
  const float u = size / 128.f;
  const uint32_t bone = 0xe9e2d0, coal = 0x1b1414;
  flame(c, x + 64 * u, y + 104 * u, 58 * u, 96 * u, accent, 0xf08a24);
  flame(c, x + 38 * u, y + 106 * u, 30 * u, 60 * u, accent, 0xf08a24);
  flame(c, x + 90 * u, y + 106 * u, 30 * u, 64 * u, accent, 0xf08a24);
  flame(c, x + 64 * u, y + 104 * u, 22 * u, 44 * u, 0xf6d36a, bone);
  c.rect(int(x + 10 * u), int(y + 104 * u), int(108 * u), std::max(2, int(10 * u)), bone);
  for (int k = 0; k < 9; ++k) {   // the thorns along the bar
    const float tx = x + (14 + k * 12.5f) * u;
    for (int r = 0; r < int(10 * u); ++r) c.rect(int(tx + r * 0.3f), int(y + 114 * u + r), std::max(1, int((10 * u - r) * 0.4f)), 1, bone);
  }
  c.rect(int(x + 10 * u), int(y + 102 * u), int(108 * u), std::max(1, int(2 * u)), coal);
}

void drawArsonistUI(Canvas &c, const Editor &e) {
  c.rect(0, 0, c.w, c.h, 0x050404);
  if (!e.arsonist) return;
  const auto &g = *e.arsonist;
  const float S = c.w / 1024.f;
  auto X = [&](float n) { return int(n * S); };
  auto box = [&](float x, float y, float w, float h, uint32_t col) { c.rect(X(x), X(y), std::max(1, X(w)), std::max(1, X(h)), col); };
  auto frame = [&](float x, float y, float w, float h, float t, uint32_t col) { box(x, y, w, t, col); box(x, y + h - t, w, t, col); box(x, y, t, h, col); box(x + w - t, y, t, h, col); };
  auto text = [&](float x, float y, float w, const std::string &s, int size, uint32_t col) { c.textFit(X(x), X(y), X(w), s, X(float(size)), col); };
  auto centre = [&](float x, float y, float w, const std::string &s, int size, uint32_t col) {
    size = std::min(size, int((w - 8) * 32 / (24 * std::max<size_t>(1, s.size()))));
    text(x + (w - float(s.size()) * size * 24 / 32) / 2, y, w, s, size, col);
  };
  auto right = [&](float x, float y, float w, const std::string &s, int size, uint32_t col) { text(x + w - float(s.size()) * size * 24 / 32, y, w, s, size, col); };
  constexpr uint32_t blood = ArsonistAccent, bone = 0xe9e2d0, ash = 0x8a817a, coal = 0x161212, line = 0x2e2626, ember = 0xf08a24, ink = 0x050404, chosen = 0x2a1010;
  const int sel = std::clamp(g.selected, 0, ArsonistTracks - 1);
  const auto &tr = g.track[size_t(sel)];
  const bool popup = !e.notice.empty();
  // The riff the screen is about: the one playing, else the one shown.
  const int riffShown = arsRiffShown(g);
  const ArsRiff &rf = g.riff[size_t(riffShown)];
  auto bar = [&](float x, float y, float w, float h, float v, uint32_t col) { box(x, y, w, h, line); if (v > 0) box(x, y, std::max(4.f, w * std::clamp(v, 0.f, 1.f)), h, col); };

  // ---- an engine's picture, in a w x h box
  auto glyph = [&](int engine, float x, float y, float w, float h, uint32_t col, float glow) {
    const float cx = x + w / 2, cy = y + h / 2;
    switch (engine) {
      case AeRhythm: case AeLead: case AeBass: {   // a pointed body, its neck to the right, strings
        const bool bass = engine == AeBass;
        const float bw = w * 0.36f, bh = h * 0.8f, bx = x + w * 0.06f;
        for (int r = 0; r < int(bh); ++r) {   // a wedge: wide at the left, its horns
          const float q = float(r) / bh, half = q < 0.5f ? q : 1 - q;
          box(bx + bw * (0.5f - half), y + (h - bh) / 2 + r, bw * (0.3f + half * 1.4f), 1, col);
        }
        const float nx = bx + bw * 0.8f, nw = w - (nx - x) - w * 0.04f;
        box(nx, cy - h * 0.07f, nw, h * 0.14f, dimmed(col, 0.7f));
        box(x + w * 0.9f, cy - h * 0.16f, w * 0.08f, h * 0.32f, col);   // the headstock
        for (int s = 0; s < (bass ? 4 : 6); ++s) box(bx + bw * 0.3f, cy - h * 0.06f + s * h * 0.12f / (bass ? 3 : 5), nw + bw * 0.5f, 1, glow > 0.05f ? ember : bone);
        break;
      }
      case AeDrums:
        ring(c, X(cx), X(cy + h * 0.1f), X(h * 0.32f), X(5), col);
        disc(c, X(cx), X(cy + h * 0.1f), X(h * 0.08f * (1 + glow)), glow > 0.05f ? ember : col);
        thick(c, X(x + w * 0.08f), X(y + h * 0.18f), X(x + w * 0.36f), X(y + h * 0.1f), X(5), col);
        thick(c, X(x + w * 0.64f), X(y + h * 0.1f), X(x + w * 0.92f), X(y + h * 0.18f), X(5), col);
        break;
      case AeOrchestra:   // organ pipes
        for (int k = 0; k < 7; ++k) { const float ph = h * (0.45f + 0.5f * (1 - std::fabs(k - 3) / 3.5f)); box(x + w * 0.1f + k * w * 0.12f, y + h - ph, w * 0.08f, ph, k % 2 ? dimmed(col, 0.75f) : col); }
        break;
      case AeVap: {   // a sawtooth over two knobs
        const float top = y + h * 0.12f, bot = y + h * 0.52f;
        for (int k = 0; k < 3; ++k) {
          const float x0 = x + w * (0.08f + k * 0.28f), x1 = x0 + w * 0.28f;
          thick(c, X(x0), X(bot), X(x1), X(top), X(5), glow > 0.05f ? ember : col);
          thick(c, X(x1), X(top), X(x1), X(bot), X(5), glow > 0.05f ? ember : col);
        }
        for (int k = 0; k < 2; ++k) { ring(c, X(x + w * (0.32f + k * 0.36f)), X(y + h * 0.78f), X(h * 0.15f), X(4), bone); thick(c, X(x + w * (0.32f + k * 0.36f)), X(y + h * 0.78f), X(x + w * (0.32f + k * 0.36f) + h * 0.1f), X(y + h * 0.68f), X(4), bone); }
        break;
      }
      case AeFmDrums: {   // a drum machine: sixteen pads, a few lit (all of them on the beat)
        const float pw = w * 0.18f, gap = w * 0.04f, x0 = cx - 2 * pw - 1.5f * gap, ph = h * 0.18f, y0 = cy - 2 * ph - 1.5f * gap * 0.6f;
        static const int Lit[16] = {1, 0, 0, 1, 0, 0, 1, 0, 1, 0, 1, 0, 0, 1, 0, 0};
        for (int k = 0; k < 16; ++k) box(x0 + (k % 4) * (pw + gap), y0 + (k / 4) * (ph + gap * 0.6f), pw, ph, Lit[k] ? (glow > 0.05f ? ember : col) : dimmed(col, 0.45f));
        break;
      }
      case AeOff:   // nobody: an empty ring, struck through
        ring(c, X(cx), X(cy), X(h * 0.32f), X(4), dimmed(col, 0.6f));
        thick(c, X(cx - h * 0.26f), X(cy + h * 0.26f), X(cx + h * 0.26f), X(cy - h * 0.26f), X(4), dimmed(col, 0.6f));
        break;
      default:   // keys
        for (int k = 0; k < 7; ++k) box(x + w * 0.06f + k * w * 0.126f, y + h * 0.2f, w * 0.11f, h * 0.7f, bone);
        for (int k : {0, 1, 3, 4, 5}) box(x + w * 0.06f + k * w * 0.126f + w * 0.08f, y + h * 0.2f, w * 0.07f, h * 0.42f, ink);
        box(x + w * 0.06f, y + h * 0.1f, w * 0.88f, h * 0.08f, col);
        break;
    }
  };

  // ---- the song across the top: a block per section (as long as it plays), the one playing lit, its progress
  auto songStrip = [&](float y, float h) {
    const int n = g.sections();
    double total = 0;
    for (int k = 0; k < n; ++k) { const auto &s = g.song[size_t(k)]; total += double(g.riff[size_t(s.riff)].steps()) * s.repeats; }
    if (total <= 0) return;
    float x = 24;const float W = 976;
    for (int k = 0; k < n; ++k) {
      const auto &s = g.song[size_t(k)];
      const float w = float(double(g.riff[size_t(s.riff)].steps()) * s.repeats / total * W);
      const bool now = g.playing && !g.loopRiff && k == g.nowSection;
      box(x, y, std::max(2.f, w - 3), h, now ? blood : (s.riff % 2 ? 0x3a2a2a : 0x2a2020));
      if (w > 34) centre(x, y + (h - 30) / 2, w - 3, arsPartLabel(g, k), 30, now ? bone : ash);
      if (now) {
        const double steps = g.riff[size_t(s.riff)].steps();
        const float q = float((g.nowRepeat + g.nowStep / std::max(1.0, steps)) / std::max(1, int(s.repeats)));
        box(x + q * (w - 3), y - 6, 4, h + 12, bone);
      }
      x += w;
    }
  };

  // ================= the BAND
  if (e.page == Page::ArsonistBand) {
    drawArsonistMark(c, X(20), X(10), X(84), blood);
    text(116, 20, 380, arsStyleTitle(g), 56, blood);
    int rowShown = g.playing && g.nowSection >= 0 ? g.nowSection : g.songRow;
    rowShown = std::clamp(rowShown, 0, std::max(0, g.sections() - 1));
    const std::string where = arsPartLabel(g, rowShown) + (g.loopRiff ? " LOOP" : "");
    text(116, 82, 400, where, 30, ash);
    right(500, 18, 420, std::to_string(rf.tempo), 64, bone);
    right(500, 86, 420, rf.bar() == 16 ? std::string(arsonistFeelName(rf.feel)) : std::string(arsonistFeelName(rf.feel)) + " " + arsMeterName(rf), 28, ash);
    // PLAY: a triangle; stopped: a square
    if (g.playing) for (int r = 0; r < 56; ++r) box(940, 30 + r, float(28 - std::abs(r - 28)) * 1.6f, 1, blood);
    else box(940, 34, 48, 48, ash);
    songStrip(124, 44);
    constexpr float pw = 235, ph = 268, gap = 12;
    for (int k = 0; k < ArsonistTracks; ++k) {
      const auto &t = g.track[size_t(k)];
      const float x = 24 + (k % 4) * (pw + gap), y = 190 + (k / 4) * (ph + gap);
      const bool on = k == sel, heard = !t.mute_ && (t.solo || std::none_of(g.track.begin(), g.track.end(), [](const ArsTrack &o) { return o.solo; }));
      box(x, y, pw, ph, on ? chosen : coal);
      if (on) frame(x, y, pw, ph, 6, blood);
      text(x + 14, y + 14, 50, std::to_string(k + 1), 44, on ? blood : ash);
      text(x + 56, y + 20, pw - 70, arsonistEngineName(t.engine), 34, heard && t.engine != AeOff ? bone : ash);
      if (arsHasOwnStyle(g, k) && t.engine != AeOff) text(x + 56, y + 54, pw - 70, arsonistStyleName(arsTrackStyle(g, k)), 20, ember);   // (a style of its own)
      const float glow = std::clamp(g.meter[size_t(k)] * 3, 0.f, 1.f);
      const auto &part = rf.part[size_t(k)];
      const bool out = !(rf.lineup >> k & 1);   // (not in this part's lineup: waiting)
      glyph(t.engine, x + 22, y + 76, pw - 44, 112, heard && !out && t.engine != AeOff ? (on ? blood : 0x9a2a22) : 0x3a2c2c, out ? 0 : glow);
      centre(x + 8, y + 196, pw - 16, t.engine == AeOff ? "" : out ? "WAITING" : part.kind == ApTacet ? "SILENT" : arsPartText(part), 28, out || part.kind == ApTacet ? 0x5a4e48 : ash);
      bar(x + 18, y + ph - 26, pw - 36, 10, glow, blood);
      if (t.mute_) text(x + pw - 44, y + 18, 40, "M", 36, ember);
      else if (t.solo) text(x + pw - 44, y + 18, 40, "S", 36, ember);
    }
    if (g.packsMissing) { box(24, 700, 976, 52, 0x3a0a0a); centre(24, 708, 976, "NO SAMPLES: " + g.missing, 32, bone); }
    goto popups;
  }

  // ================= a member's TRACK page: the instrument above, the board below, the unit's knobs at the bottom
  if (e.page == Page::ArsonistTrack) {
    const bool seat = e.hostSeat() >= 0;   // (a PARLIAMENT seat: its member alone, no number)
    if (!seat) text(24, 16, 120, std::to_string(sel + 1), 56, blood);
    text(seat ? 24 : 96, 22, seat ? 632 : 560, arsHasOwnStyle(g, sel) ? std::string(arsonistEngineName(tr.engine)) + " " + arsonistStyleName(arsTrackStyle(g, sel)) : std::string(arsonistEngineName(tr.engine)), 48, bone);
    right(560, 26, 440, arsPartText(rf.part[size_t(sel)]), 32, ash);
    if (tr.hasLfos()) {   // (its LFOS: a wave, struck dim while switched off)
      const uint32_t col = tr.lfoOff ? line : ember;
      for (int i = 0; i < 40; i += 2) box(958 + i, 76 - 6 * std::sin(float(i) * 0.157f) - 1.5f, 2, 3, col);
    }
    const bool strings = tr.engine == AeRhythm || tr.engine == AeLead || tr.engine == AeBass;
    if (strings) {   // the fretboard: the strings ringing lit at their frets
      const int n = tr.engine == AeBass ? 5 : 6, frets = 15;
      const float fx = 60, fy = 96, fw = 940, fh = 170;
      box(fx - 36, fy - 8, 36, fh + 16, 0x2a2420);   // the nut's end
      box(fx, fy, fw, fh, 0x1e1712);
      for (int f = 0; f <= frets; ++f) box(fx + f * fw / frets, fy, f ? 4 : 10, fh, f ? 0x6a625a : bone);
      for (int f : {3, 5, 7, 9, 12, 15}) if (f <= frets) disc(c, X(fx + (f - 0.5f) * fw / frets), X(fy + fh / 2), X(f == 12 ? 9 : 7), 0x4a423a);
      for (int s = 0; s < n; ++s) {
        const float sy = fy + fh - 12 - s * (fh - 24) / (n - 1);
        const bool ringing = g.strings[size_t(sel)] >> s & 1;
        box(fx - 30, sy - 1.5f - (n - s) * 0.3f, fw + 30, 3 + (n - s) * 0.5f, ringing ? ember : 0x9a928a);
        if (ringing) {
          const int f = std::clamp(int(g.frets[size_t(sel)][size_t(s)]), 0, frets);
          disc(c, X(f ? fx + (f - 0.5f) * fw / frets : fx - 18), X(sy), X(14), blood);
        }
      }
    } else if (tr.engine == AeDrums) {   // the kit, its shells flashing with the meter
      const float glow = std::clamp(g.meter[size_t(sel)] * 3, 0.f, 1.f);
      ring(c, X(512), X(200), X(76), X(8), glow > 0.1f ? ember : bone);   // the kick
      disc(c, X(512), X(200), X(22 * (1 + glow)), blood);
      for (int k = 0; k < 4; ++k) ring(c, X(300 + k * 140 + (k > 1 ? 130 : 0)), X(k > 1 ? 210 : 130), X(40), X(6), ash);
      thick(c, X(80), X(110), X(260), X(90), X(8), ember);thick(c, X(760), X(90), X(960), X(110), X(8), ember);
      centre(300, 246, 424, arsonistKitName(tr.kit), 36, bone);
    } else glyph(tr.engine, 300, 96, 424, 170, blood, std::clamp(g.meter[size_t(sel)] * 3, 0.f, 1.f));

    // the board: the pedals as stompboxes, then the amp head and the cabinet (or the engine's panel)
    // (a guitar or bass: its RIFF panel first, unit -1)
    const int panel = std::clamp(int(g.unit[size_t(sel)]), 0, arsPanels(tr) - 1);
    const int units = arsUnits(tr), unit = arsPanelUnit(tr, panel), firstUnit = arsPanelUnit(tr, 0), riffAt = arsRiffShown(g);
    const bool guitarRig = strings, synthRig = tr.engine == AeObrador || tr.engine == AeHive || tr.engine == AeVap;
    const float by = 290, bh = 220;
    box(24, by, 976, bh, 0x120e0e);
    float x = 36;
    for (int u = firstUnit; u < units; ++u) {
      const int pedal = guitarRig ? (u < RigPedals ? u : -1) : synthRig ? u - 1 : -1;
      const bool on = u == unit;
      float w;
      if (u < 0) {
        w = 166;
        const float y0 = by + (on ? 14 : 28);
        box(x, y0, w, 170, on ? chosen : coal);
        centre(x, y0 + 16, w, "RIFF", 40, on ? blood : ash);
        centre(x, y0 + 76, w, arsMemberKnobText(g, riffAt, sel, 1), 30, bone);
        centre(x, y0 + 122, w, arsMemberKnobText(g, riffAt, sel, 2), 28, ash);
        if (on) frame(x - 4, y0 - 4, w + 8, 178, 4, blood);
      } else if (pedal >= 0 && pedal < RigPedals) {
        const RigPedal &p = tr.rig.pedal[size_t(pedal)];
        w = guitarRig ? 70 : 120;
        const float y0 = by + (on ? 14 : 28);
        if (p.kind == RpNone) { frame(x, y0, w, 170, 3, on ? blood : line); centre(x, y0 + 64, w, "+", 44, on ? bone : line); }
        else {
          const uint32_t col = rigPedalColour(p.kind);
          box(x, y0, w, 170, p.on ? col : dimmed(col, 0.35f));
          disc(c, X(x + w * 0.3f), X(y0 + 30), X(11), ink);disc(c, X(x + w * 0.7f), X(y0 + 30), X(11), ink);
          disc(c, X(x + w / 2), X(y0 + 64), X(7), p.on ? 0xff2a1a : 0x401010);   // the LED
          box(x + 8, y0 + 86, w - 16, 40, ink);
          centre(x + 8, y0 + 92, w - 16, rigPedalShort(p.kind), 28, bone);
          disc(c, X(x + w / 2), X(y0 + 148), X(14), 0xb8b0a8);   // the footswitch
        }
        if (on) frame(x - 4, y0 - 4, w + 8, 178, 4, blood);
      } else if (guitarRig && u == AuAmp) {
        w = 176;
        const float y0 = by + (on ? 14 : 28);
        box(x, y0, w, 110, 0x2a2420);box(x + 6, y0 + 6, w - 12, 36, 0xc8b88a);
        for (int k = 0; k < 6; ++k) disc(c, X(x + 22 + k * (w - 45) / 5), X(y0 + 24), X(8), ink);
        centre(x, y0 + 54, w, tr.rig.amp == RaTube ? rigStackName(tr.rig.stack) : rigAmpName(tr.rig.amp), 30, bone);
        box(x, y0 + 116, w, 54, 0x1a1414);   // the cabinet below the head when the cab is not chosen
        if (on) frame(x - 4, y0 - 4, w + 8, 118, 4, blood);
      } else if (guitarRig && u == AuCab) {
        w = 104;
        const float y0 = by + (on ? 14 : 28);
        box(x, y0, w, 170, 0x2a2420);box(x + 8, y0 + 8, w - 16, 154, 0x14100e);
        for (int k = 0; k < 4; ++k) ring(c, X(x + w * (k % 2 ? 0.72f : 0.28f)), X(y0 + (k / 2 ? 124 : 48)), X(w * 0.215f), X(4), ash);
        if (on) frame(x - 4, y0 - 4, w + 8, 178, 4, blood);
      } else {   // the engine's own panel: KIT, VOICE, SECTION
        w = synthRig ? 220 : 952;
        const float y0 = by + (on ? 14 : 28);
        box(x, y0, w, 170, on ? chosen : coal);
        centre(x, y0 + 30, w, arsUnitName(tr, u), 40, on ? blood : ash);
        if (u == 0 && arsPanelLead(tr, 0)) {
          centre(x, y0 + 80, w, (synthRig ? std::string() : std::string(arsonistStyleName(arsTrackStyle(g, sel))) + "  ") + arsKnobText(tr, u, 0), 32, bone);
          centre(x, y0 + 122, w, arsMemberKnobText(g, riffAt, sel, 2), 32, ash);
        } else centre(x, y0 + 96, w, arsKnobText(tr, u, 0), 32, bone);
        if (on) frame(x - 4, y0 - 4, w + 8, 178, 4, blood);
      }
      x += w + 10;
    }
    // the unit's knobs: a dial each, the chosen one big with its name and value
    // (GENRE, STYLE and PART first)
    const int lead = arsPanelLead(tr, panel);
    const int knobs = lead + (unit < 0 ? 0 : arsUnitKnobs(tr, unit)), knob = std::clamp(int(g.knob[size_t(sel)][size_t(panel)]), 0, knobs - 1);
    auto knobName = [&](int k) { return k < lead ? std::string(arsMemberKnobName(k)) : arsKnobName(tr, unit, k - lead); };
    auto knobText = [&](int k) { return k < lead ? arsMemberKnobText(g, riffAt, sel, k) : arsKnobText(tr, unit, k - lead); };
    // the LFO destination a knob is (-1: none): a pedal's movable knobs, the amp's, the cabinet's, ROOM, the GRAINS
    auto knobDest = [&](int u, int k) {
      const bool gr = tr.granular && (tr.engine == AeObrador || tr.engine == AeHive);
      const int pedal = guitarRig ? (u < RigPedals ? u : -1) : synthRig ? (u >= (gr ? 2 : 1) && u < (gr ? 2 : 1) + RigPedals ? u - (gr ? 2 : 1) : -1) : -1;
      if (pedal >= 0) return k >= 2 && (arsPedalMovable(tr.rig.pedal[size_t(pedal)].kind) >> (k - 2) & 1) ? AlPedal1 + pedal : -1;
      if (guitarRig && u == AuAmp) return k >= 3 && k - 3 <= RkPresence ? AlAmpGain + (k - 3) : -1;
      if (guitarRig && u == AuCab) return k == 1 ? AlCabMix : k == 2 ? AlLowCut : k == 3 ? AlHighCut : -1;
      if (tr.engine == AeDrums) return k == 1 ? AlRoom : -1;
      if (gr && u == 1) return k < AgrPitch ? AlGrPosition + k : k == AgrDry ? AlGrDry : -1;
      return -1;
    };
    const float ky = 530;
    text(24, ky, 500, unit < 0 ? "RIFF" : arsUnitName(tr, unit), 44, blood);
    const float dw = std::min(90.f, 470.f / float(std::max(1, knobs)));
    for (int k = 0; k < knobs; ++k) {
      const float cx = 530 + k * dw + dw / 2, cy = ky + 30;
      const bool here = k == knob;
      ring(c, X(cx), X(cy), X(dw * 0.4f), X(here ? 5 : 3), here ? blood : line);
      const float v = k < lead ? -1.f : arsKnobBar(tr, unit, k - lead);
      if (v >= 0) { const float a = 3.1416f * (0.75f + 1.5f * v); thick(c, X(cx), X(cy), X(cx + std::cos(a) * dw * 0.34f), X(cy + std::sin(a) * dw * 0.34f), X(4), here ? bone : ash); }
      else disc(c, X(cx), X(cy), X(dw * 0.12f), here ? bone : ash);
      // (an LFO moves it: a small wave over the dial)
      const int dest = k < lead ? -1 : knobDest(unit, k - lead);
      if (dest >= 0 && tr.modulates(dest) && arsLfoDestValid(tr, dest))
        for (int i = 0; i < 24; i += 2) box(cx - 12 + i, cy - dw * 0.4f - 10 - 5 * std::sin(float(i) * 0.2618f) - 1.5f, 2, 3, ember);
    }
    text(24, ky + 80, 976, knobName(knob), 40, ash);
    text(24, ky + 132, 976, knobText(knob), 72, bone);
    goto popups;
  }

  // ================= the LFOS (A): LFOS and MATRIX (F1 / F2), the die top right, OFF beside it (A held)
  if (e.page == Page::ArsonistLfo) {
    const bool seat = e.hostSeat() >= 0;   // (a PARLIAMENT seat: its member alone, no number)
    if (!seat) { box(24, 14, 110, 78, blood); centre(24, 22, 110, std::to_string(sel + 1), 48, ink); }
    const float tx = seat ? 24 : 146;
    for (int k = 0; k < 2; ++k) {
      const bool on = k == g.lfoTab;
      box(tx + k * 300, 14, 288, 78, on ? chosen : coal);
      if (on) frame(tx + k * 300, 14, 288, 78, 5, blood);
      centre(tx + k * 300, 24, 288, k ? "MATRIX" : "LFOS", 44, on ? bone : ash);
    }
    if (tr.lfoOff) { box(756, 14, 128, 78, coal); frame(756, 14, 128, 78, 5, ember); centre(756, 24, 128, "OFF", 44, ember); }
    {   // the die
      const bool on = g.lfoRow < 0;
      const float x = 896, y = 14, s = 78;
      box(x, y, s, s, on ? blood : coal);
      if (on) frame(x, y, s, s, 4, bone);
      for (auto pt : {std::pair<int, int>{18, 18}, {60, 18}, {39, 39}, {18, 60}, {60, 60}}) box(x + pt.first - 6, y + pt.second - 6, 12, 12, on ? ink : ash);
    }
    const auto &now = g.lfoNow[size_t(sel)];
    auto wave = [&](int shape, float x, float y, float w, float h, uint32_t col) {
      static const float steps[] = {.4f, -.7f, .9f, -.2f, .6f, -.9f, .1f, .7f};
      for (int i = 0; i < int(w); i += 2) {
        const float ph = float(i) / w;
        const float v = shape == GLfoHold ? steps[int(ph * 8) % 8] : shape == GLfoDrift ? .8f * std::sin(ph * 6.283f * 1.3f + 1) * std::sin(ph * 6.283f * .45f + .3f) : granolaLfoValue(shape, ph, 0, 0);
        box(x + float(i), y + h / 2 - v * (h / 2 - 3) - 2, 2, 5, col);
      }
    };
    if (g.lfoTab == 0) {
      static const char *const fields[] = {"SHAPE", "RATE", "PHASE"};
      for (int k = 0; k < ArsLfos; ++k) {
        const auto &l = tr.lfo[size_t(k)];
        const float y = 104 + k * 164, h = 156;
        const bool off = l.shape == GLfoOff, mine = g.lfoRow >= 0 && g.lfoRow / 3 == k, paused = tr.lfoOff;
        box(24, y, 976, h, mine ? chosen : coal);
        text(44, y + 46, 60, std::to_string(k + 1), 64, off || paused ? line : blood);
        box(112, y + 14, 260, h - 28, ink);
        if (!off) {
          wave(l.shape, 120, y + 22, 244, h - 44, paused ? line : ash);
          const float vy = y + 22 + (h - 44) / 2.f - now[size_t(k)] * ((h - 44) / 2.f - 3);
          if (!paused) box(352, vy - 8, 16, 16, ember);
        } else box(120, y + h / 2 - 2, 244, 4, line);
        for (int f = 0; f < 3; ++f) {
          const float fy = y + 8 + f * 48;
          const bool on = g.lfoRow == k * 3 + f;
          if (on) { box(392, fy, 600, 44, chosen); frame(392, fy, 600, 44, 4, blood); }
          text(408, fy + 7, 180, fields[f], 30, on ? blood : off && f ? line : ash);
          std::string value;float v = -1;
          if (f == 0) value = granolaLfoShapeName(l.shape);
          else if (f == 1) { const int dv = tr.lfoDiv[size_t(k)]; value = holosSyncName(dv); v = float(dv) / float(HolosSyncDivisions - 1); }
          else { value = std::to_string(int(std::lround(l.phase * 360))) + " DEG"; v = l.phase; }
          if (v >= 0) { box(600, fy + 16, 200, 12, line); box(600, fy + 14, std::max(4.f, 200 * v), 16, on ? blood : off ? line : ash); }
          text(f == 0 ? 600 : 816, fy + 7, f == 0 ? 380 : 170, value, 30, on ? bone : off ? line : ash);
        }
      }
    } else {
      std::array<int, ArsLfoDests> dests{};
      const int n = arsLfoDests(tr, dests);
      const float nameW = 300, cx = 24 + nameW + 8, cw = 164, top = 150, rh = 40;
      for (int k = 0; k < ArsLfos; ++k) {   // the columns: each LFO's number and its wave, its value now
        const auto &l = tr.lfo[size_t(k)];
        const bool off = l.shape == GLfoOff, paused = tr.lfoOff;
        const float x = cx + k * (cw + 4);
        box(x, 104, cw, 40, coal);
        text(x + 10, 110, 40, std::to_string(k + 1), 30, off || paused ? line : g.lfoColumn == k ? blood : bone);
        if (!off) { wave(l.shape, x + 44, 108, cw - 54, 32, paused ? line : ash); if (!paused) box(x + cw - 12, 124 - now[size_t(k)] * 13 - 3, 8, 8, ember); }
      }
      const int shown = 15, first = std::clamp(g.lfoRow - shown / 2, 0, std::max(0, n - shown));
      for (int i = first; i < std::min(n, first + shown); ++i) {
        const int d = dests[size_t(i)];
        const float y = top + float(i - first) * rh;
        const bool here = g.lfoRow == i, moving = tr.modulates(d);
        box(24, y, nameW, rh - 4, here ? chosen : coal);
        text(36, y + 6, nameW - 24, arsLfoDestName(tr, d), 26, here ? blood : moving ? bone : ash);
        for (int k = 0; k < ArsLfos; ++k) {
          const float x = cx + k * (cw + 4);
          const int a = tr.mod[size_t(d)][size_t(k)];
          const bool on = here && g.lfoColumn == k, editing = on && g.lfoEdit, off = tr.lfo[size_t(k)].shape == GLfoOff || tr.lfoOff;
          box(x, y, cw, rh - 4, editing ? blood : coal);
          if (on && !editing) frame(x, y, cw, rh - 4, 4, blood);
          const float bw = cw - 70.f, mid = x + 8 + bw / 2;
          box(x + 8, y + 15, bw, 6, editing ? ink : line);
          if (a) box(mid + std::min(0.f, float(a) / 100.f * bw / 2), y + 11, std::max(4.f, std::fabs(float(a) / 100.f) * bw / 2), 14, editing ? ink : off ? line : on ? ember : ash);
          box(mid - 1, y + 7, 2, 22, editing ? ink : ash);
          if (a) text(x + cw - 58, y + 8, 56, (a > 0 ? "+" : "") + std::to_string(a), 22, editing ? ink : off ? line : bone);
        }
      }
      if (first > 0) for (int r = 0; r < 10; ++r) box(24 + nameW / 2 - r, top - 12 + r, 2 * r + 1, 1, ash);   // (more above)
      if (first + shown < n) for (int r = 0; r < 10; ++r) box(24 + nameW / 2 - (9 - r), top + shown * rh + r, 2 * (9 - r) + 1, 1, ash);   // (more below)
    }
    goto popups;
  }

  // ================= TRACK SETTINGS
  if (e.page == Page::ArsonistSettings) {
    const bool seat = e.hostSeat() >= 0;
    if (!seat) text(24, 16, 120, std::to_string(sel + 1), 56, blood);
    text(seat ? 24 : 96, 22, 900, "TRACK SETTINGS", 48, bone);
    // the tabs (SHIFT + F1 / F2): PLAY and MIX
    const int tab = arsSettingTab(g.setting), tabW = 976 / ArsTrackTabs;
    for (int k = 0; k < ArsTrackTabs; ++k) {
      const bool here = k == tab;
      box(24 + k * tabW, 96, tabW - 6, 64, here ? chosen : coal);
      if (here) box(24 + k * tabW, 96, tabW - 6, 6, blood);
      centre(24 + k * tabW, 106, tabW - 6, arsTrackTabName(k), 40, here ? bone : ash);
    }
    int rows[ArsSettings] = {};const int count = arsSettingRows(tr, tab, rows);
    for (int i = 0; i < count; ++i) {
      const int k = rows[i];const float y = 178 + i * 96;
      const bool on = k == g.setting;
      box(24, y, 976, 86, on ? chosen : coal);
      if (on) box(24, y, 8, 86, blood);
      text(48, y + 20, 400, arsSettingName(k), 44, on ? bone : ash);
      const float v = arsSettingBar(tr, k);
      if (k == AsOut) { drawTrackOut(c, tr.out, e.speakerMap.present, 440, int(y) + 12, 62); continue; }   // OUT: its channels in their colours
      if (k == AsPan) {   // bipolar: a mark at the centre, filled from it towards the side the track leans to
        const float bx = 440, bw = 280, cx = bx + bw / 2, p = std::clamp(tr.pan, -1.f, 1.f) * bw / 2;
        box(bx, y + 34, bw, 18, line);
        if (std::fabs(p) >= 1) box(p < 0 ? cx + p : cx, y + 34, std::fabs(p), 18, on ? blood : 0x5a2a2a);
        box(cx - 2, y + 26, 4, 34, on ? bone : ash);
      } else if (v >= 0) bar(440, y + 34, 280, 18, v, on ? blood : 0x5a2a2a);
      right(730, y + 18, 250, arsSettingText(tr, k), 46, on ? bone : ash);
    }
    goto popups;
  }

  // ================= the SONG: its parts, in order; + top right; the lineup overlay
  if (e.page == Page::ArsonistSong) {
    // (MANUAL: the ARRANGER, the song of snapshots; PARTS, the machine's own parts)
    text(24, 16, 430, g.arranging() ? "ARRANGER" : g.manual() ? "PARTS" : "SONG", g.arranging() ? 48 : 56, blood);
    if (!g.arranging()) right(170, 30, 280, arsStyleTitle(g), 36, ash);
    // The bar, left to right: CLEAR ALL, COPY, PASTE, -, +
    auto tool = [&](float px, bool on) { box(px, 14, 100, 72, on ? 0x4a1414 : coal); if (on) frame(px, 14, 100, 72, 5, blood); return on ? bone : ash; };
    {   // CLEAR ALL: an eraser over its line
      const float px = 460;const uint32_t pen = tool(px, g.songClear);
      frame(px + 22, 26, 56, 30, 5, pen);box(px + 22, 26, 20, 30, pen);box(px + 18, 66, 64, 5, pen);
    }
    {   // COPY: two sheets, one over the other
      const float px = 570;const bool on = g.songCopy;const uint32_t pen = tool(px, on);
      frame(px + 28, 24, 34, 38, 5, pen);box(px + 39, 35, 34, 38, on ? 0x4a1414 : coal);frame(px + 39, 35, 34, 38, 5, pen);
    }
    {   // PASTE: a clipboard (dim while nothing is copied)
      const float px = 680;const bool full = g.arranging() ? g.planClipped : bool(g.clip);const uint32_t lit = tool(px, g.songPaste), pen = full ? lit : line;
      frame(px + 30, 28, 40, 46, 5, pen);box(px + 40, 22, 20, 12, pen);
      if (full) { box(px + 39, 46, 22, 5, pen); box(px + 39, 57, 22, 5, pen); }
    }
    {   // - : the part chosen deleted
      const uint32_t pen = tool(790, g.songMinus);
      box(790 + 50 - 24, 14 + 36 - 5, 48, 10, pen);
    }
    {   // + : a part added
      const uint32_t pen = tool(900, g.songPlus);
      box(900 + 50 - 5, 14 + 14, 10, 44, pen);box(900 + 50 - 24, 14 + 36 - 5, 48, 10, pen);
    }
    if (g.arranging()) {
      const int n = g.planSections();
      auto snapOf = [&](int k) -> const ArsonistState * { const int i = g.plan[size_t(k)].riff; return i >= 0 && i < ArsonistSnapshots ? g.snap[size_t(i)].get() : nullptr; };
      auto riffOf = [&](const ArsonistState &sn) -> const ArsRiff & { return sn.riff[size_t(std::clamp(arsSnapshotRiff(sn), 0, ArsonistRiffs - 1))]; };
      {   // the strip: each row as long as it plays
        double total = 0;
        for (int k = 0; k < n; ++k) if (auto *sn = snapOf(k)) total += double(riffOf(*sn).steps()) * g.plan[size_t(k)].repeats;
        float x = 24;
        for (int k = 0; k < n && total > 0; ++k) {
          const auto *sn = snapOf(k);if (!sn) continue;
          const ArsRiff &pr = riffOf(*sn);
          const float w = float(double(pr.steps()) * g.plan[size_t(k)].repeats / total * 976);
          const bool now = g.playing && !g.loopRiff && k == g.nowSection;
          box(x, 100, std::max(2.f, w - 3), 32, now ? blood : (g.plan[size_t(k)].riff % 2 ? 0x3a2a2a : 0x2a2020));
          if (w > 34) centre(x, 101, w - 3, std::to_string(g.plan[size_t(k)].riff + 1), 30, now ? bone : ash);
          if (now) { const float q = float((g.nowRepeat + g.nowStep / std::max(1, pr.steps())) / std::max(1, int(g.plan[size_t(k)].repeats))); box(x + q * (w - 3), 94, 4, 44, bone); }
          x += w;
        }
      }
      const int rows = 8, first = std::clamp(g.planRow - rows / 2, 0, std::max(0, n - rows));
      float y = 148;
      static const char *const columns[] = {"SNAPSHOT", "TIMES", "THEN", "TEMPO"};
      static const float cx[] = {96, 470, 610, 830}, cw[] = {366, 132, 212, 170};
      for (int k = 0; k < 4; ++k) text(cx[k] + 4, y, cw[k], columns[k], 26, g.planColumn == k ? blood : ash);
      text(44, y, 50, "#", 26, g.planColumn == 4 ? blood : ash);
      y += 36;
      bool any = false;for (auto &x : g.snap) any |= bool(x);
      if (!n) centre(24, 330, 976, any ? "" : "NO SNAPSHOTS", 44, line);
      for (int k = first; k < std::min(n, first + rows); ++k) {
        const bool on = k == g.planRow && !g.songIcon(), now = g.playing && !g.loopRiff && k == g.nowSection;
        const auto &row = g.plan[size_t(k)];const auto *sn = snapOf(k);
        box(24, y, 976, 64, on ? chosen : coal);
        if (k == g.planRow && g.songIcon()) frame(24, y, 976, 64, 3, 0x6a2a22);
        if (now) box(24, y, 10, 64, blood);
        { const bool hot = on && g.planColumn == 4; if (hot) box(38, y + 4, 56, 56, 0x4a1414); text(44, y + 14, 50, std::to_string(k + 1), 34, hot ? bone : ash); }
        // the snapshot: its number in a tile, its part's name
        { const bool hot = on && g.planColumn == 0;
          if (hot) box(cx[0], y + 4, cw[0], 56, 0x4a1414);
          box(cx[0] + 4, y + 10, 52, 44, hot ? blood : 0x3a2020);centre(cx[0] + 4, y + 14, 52, std::to_string(row.riff + 1), 34, bone);
          text(cx[0] + 68, y + 12, cw[0] - 72, sn ? arsPartLabel(*sn, sn->songRow) : "-", 38, hot ? bone : on ? 0xd8cfc4 : ash); }
        const std::string cells[] = {"x" + std::to_string(row.repeats), arsonistTransitionName(row.transition), sn ? std::to_string(riffOf(*sn).tempo) : "-"};
        for (int col = 1; col < 4; ++col) {
          const bool hot = on && col == g.planColumn;
          if (hot) box(cx[col], y + 4, cw[col], 56, 0x4a1414);
          text(cx[col] + 4, y + 12, cw[col] - 8, cells[col - 1], 38, hot ? bone : on ? 0xd8cfc4 : ash);
        }
        if (sn) for (int t = 0; t < ArsonistTracks; ++t) if (sn->track[size_t(t)].engine != AeOff) box(cx[0] + 68 + t * 22, y + 54, 16, 5, riffOf(*sn).lineup >> t & 1 ? (on ? blood : 0x7a2a22) : line);
        y += 68;
      }
      // the questions: CLEAR or KEEP, OVERWRITE or KEEP, DELETE or KEEP
      const int q = g.songClearAsk ? g.songClearAsk : g.songPasteAsk ? g.songPasteAsk : g.songDeleteAsk;
      if (q) {
        box(124, 280, 776, 260, blood);box(130, 286, 764, 248, 0x0e0909);
        const std::string what = g.songClearAsk ? "ALL " + std::to_string(n) + " ROWS"
                               : g.songPasteAsk ? std::to_string(g.planClip.riff + 1) + "  >  ROW " + std::to_string(g.planRow + 1)
                               : "ROW " + std::to_string(g.planRow + 1);
        centre(130, 300, 764, what, 40, ash);
        const char *yes = g.songClearAsk ? "CLEAR" : g.songPasteAsk ? "OVERWRITE" : "DELETE";
        for (int k = 0; k < 2; ++k) {
          const bool sel2 = q == k + 1;const float bx = 160 + k * 360;
          box(bx, 370, 344, 130, sel2 ? 0x4a1414 : coal);
          if (sel2) frame(bx, 370, 344, 130, 6, blood);
          centre(bx, 408, 344, k ? "KEEP" : yes, 52, sel2 ? bone : ash);
        }
      }
      goto popups;
    }
    songStrip(100, 32);
    const int n = g.sections(), rows = 8;
    const int first = std::clamp(g.songRow - rows / 2, 0, std::max(0, n - rows));
    float y = 148;
    static const char *const columns[] = {"TYPE", "TIMES", "THEN", "TEMPO"};
    static const float cx[] = {96, 470, 610, 830}, cw[] = {366, 132, 212, 170};
    for (int k = 0; k < 4; ++k) text(cx[k] + 4, y, cw[k], columns[k], 26, g.songColumn == k ? blood : ash);
    text(44, y, 50, "#", 26, g.songColumn == 4 ? blood : ash);   // (the part's place: ORDER)
    y += 36;
    for (int k = first; k < std::min(n, first + rows); ++k) {
      const bool on = k == g.songRow && !g.songIcon(), now = g.playing && k == g.nowSection;
      const auto &sc = g.song[size_t(k)];
      const ArsRiff &pr = g.riff[size_t(std::max(0, int(sc.riff)))];
      box(24, y, 976, 64, on ? chosen : coal);
      if (k == g.songRow && g.songIcon()) frame(24, y, 976, 64, 3, 0x6a2a22);   // (the part the bar's icon acts on)
      if (now) box(24, y, 10, 64, g.loopRiff ? ember : blood);
      { const bool hot = on && g.songColumn == 4;
        if (hot) box(38, y + 4, 56, 56, 0x4a1414);
        text(44, y + 14, 50, std::to_string(k + 1), 34, hot ? bone : ash); }
      const std::string cells[] = {arsPartLabel(g, k) + (pr.bar() == 16 ? std::string() : " " + arsMeterName(pr)), "x" + std::to_string(sc.repeats), arsonistTransitionName(sc.transition), std::to_string(pr.tempo)};
      for (int col = 0; col < 4; ++col) {
        const bool hot = on && col == g.songColumn;
        if (hot) box(cx[col], y + 4, cw[col], 56, 0x4a1414);
        text(cx[col] + 4, y + 12, cw[col] - 8, cells[col], 38, hot ? bone : on ? 0xd8cfc4 : ash);
      }
      // the tracks playing in it: eight marks under the type
      for (int t = 0; t < ArsonistTracks; ++t) if (g.track[size_t(t)].engine != AeOff) box(cx[0] + 4 + t * 22, y + 54, 16, 5, pr.lineup >> t & 1 ? (on ? blood : 0x7a2a22) : line);
      y += 68;
    }
    // NEW or DUPLICATE
    if (g.songAsk) {
      box(124, 300, 776, 220, blood);box(130, 306, 764, 208, 0x0e0909);
      static const char *const ask[] = {"NEW", "DUPLICATE"};
      for (int k = 0; k < 2; ++k) {
        const bool on = g.songAsk == k + 1;
        const float bx = 160 + k * 360;
        box(bx, 350, 344, 130, on ? 0x4a1414 : coal);
        if (on) frame(bx, 350, 344, 130, 6, blood);
        centre(bx, 388, 344, ask[k], 52, on ? bone : ash);
      }
    }
    // CLEAR or KEEP: the whole song
    if (g.songClearAsk) {
      box(124, 280, 776, 260, blood);box(130, 286, 764, 248, 0x0e0909);
      centre(130, 300, 764, "ALL " + std::to_string(n) + " PARTS", 40, ash);
      static const char *const ask[] = {"CLEAR", "KEEP"};
      for (int k = 0; k < 2; ++k) {
        const bool on = g.songClearAsk == k + 1;
        const float bx = 160 + k * 360;
        box(bx, 370, 344, 130, on ? 0x4a1414 : coal);
        if (on) frame(bx, 370, 344, 130, 6, blood);
        centre(bx, 408, 344, ask[k], 52, on ? bone : ash);
      }
    }
    // OVERWRITE or KEEP: the part copied over the part chosen
    if (g.songPasteAsk) {
      box(124, 280, 776, 260, blood);box(130, 286, 764, 248, 0x0e0909);
      centre(130, 300, 764, g.clipName + "  >  " + std::to_string(g.songRow + 1) + " " + arsPartLabel(g, g.songRow), 40, ash);
      static const char *const ask[] = {"OVERWRITE", "KEEP"};
      for (int k = 0; k < 2; ++k) {
        const bool on = g.songPasteAsk == k + 1;
        const float bx = 160 + k * 360;
        box(bx, 370, 344, 130, on ? 0x4a1414 : coal);
        if (on) frame(bx, 370, 344, 130, 6, blood);
        centre(bx, 408, 344, ask[k], 52, on ? bone : ash);
      }
    }
    // DELETE or KEEP
    if (g.songDeleteAsk) {
      box(124, 280, 776, 260, blood);box(130, 286, 764, 248, 0x0e0909);
      centre(130, 300, 764, arsPartLabel(g, g.songRow), 40, ash);
      static const char *const ask[] = {"DELETE", "KEEP"};
      for (int k = 0; k < 2; ++k) {
        const bool on = g.songDeleteAsk == k + 1;
        const float bx = 160 + k * 360;
        box(bx, 370, 344, 130, on ? 0x4a1414 : coal);
        if (on) frame(bx, 370, 344, 130, 6, blood);
        centre(bx, 408, 344, ask[k], 52, on ? bone : ash);
      }
    }
    // The lineup: the eight tracks, those in this part lit
    if (g.lineupOpen && n > 0) {
      const ArsRiff &pr = g.riff[size_t(std::max(0, int(g.song[size_t(std::clamp(g.songRow, 0, n - 1))].riff)))];
      box(24, 150, 976, 610, blood);box(30, 156, 964, 598, 0x0e0909);
      text(60, 172, 600, arsPartLabel(g, g.songRow), 48, bone);
      right(560, 180, 400, std::to_string(pr.tempo), 40, ash);
      constexpr float tw = 220, th = 250, gap = 14;
      for (int k = 0; k < ArsonistTracks; ++k) {
        const float x = 60 + (k % 4) * (tw + gap), y2 = 240 + (k / 4) * (th + gap);
        const bool in = pr.lineup >> k & 1, cur = k == g.lineupTile;
        box(x, y2, tw, th, in ? chosen : 0x0a0808);
        if (cur) frame(x, y2, tw, th, 6, in ? blood : ash);
        const bool off = g.track[size_t(k)].engine == AeOff;
        text(x + 14, y2 + 12, 44, std::to_string(k + 1), 38, in && !off ? blood : 0x4a3a3a);
        text(x + 54, y2 + 18, tw - 64, arsonistEngineName(g.track[size_t(k)].engine), 30, in && !off ? bone : 0x5a4e48);
        glyph(g.track[size_t(k)].engine, x + 24, y2 + 70, tw - 48, 120, in && !off ? blood : 0x3a2c2c, 0);
        centre(x, y2 + th - 46, tw, off ? "" : in ? "IN" : "OUT", 34, in ? bone : 0x5a4e48);
      }
    }
    goto popups;
  }

  // ================= SNAPSHOTS: sixty-four, the whole machine each
  if (e.page == Page::ArsonistSnapshots) {
    text(24, 16, 600, "SNAPSHOTS", 56, blood);
    if (g.activeSnap >= 0 && g.snap[size_t(g.activeSnap)]) text(620, 26, 240, std::to_string(g.activeSnap + 1), 44, bone);
    constexpr float cw = 118, ch = 76, gap = 4;
    for (int k = 0; k < ArsonistSnapshots; ++k) {
      const auto &sn = g.snap[size_t(k)];
      const float x = 24 + (k % 8) * (cw + gap), y = 112 + (k / 8) * (ch + gap);
      const bool on = k == g.snapSlot, live = k == g.activeSnap && sn;
      box(x, y, cw, ch, sn ? (live ? 0x4a1414 : coal) : 0x0c0a0a);
      if (on) frame(x, y, cw, ch, 5, blood);
      if (!sn) { centre(x, y + 18, cw, std::to_string(k + 1), 34, on ? bone : 0x3a3030); continue; }
      text(x + 10, y + 2, 50, std::to_string(k + 1), 30, on ? bone : 0xd8cfc4);
      const int row = std::clamp(sn->songRow, 0, std::max(0, sn->sections() - 1));
      const ArsRiff &pr = sn->riff[size_t(std::max(0, int(sn->song[size_t(row)].riff)))];
      centre(x + 2, y + 37, cw - 4, arsPartLabel(*sn, row), 18, ash);
      text(x + 62, y + 6, 50, std::to_string(pr.tempo), 24, live ? blood : bone);
      for (int t = 0; t < ArsonistTracks; ++t) box(x + 8 + t * (cw - 16) / 8, y + 61, (cw - 16) / 8 - 2, 6, sn->track[size_t(t)].engine == AeOff ? 0x0c0a0a : pr.lineup >> t & 1 ? (live ? blood : 0x6a3a3a) : line);
      if (live && g.loopRiff) box(x, y + ch - 6, cw, 6, ember);
    }
    goto popups;
  }

  // ================= SESSIONS
  if (e.page == Page::ArsonistSessions) {
    text(24, 16, 600, "SESSIONS", 56, blood);
    if (g.activeSession >= 0) text(620, 26, 240, std::to_string(g.activeSession + 1), 44, bone);
    {   // + : a blank session
      const float px = 882, py = 18, pw = 118, ph = 80;const bool pon = g.sessionNew;
      box(px, py, pw, ph, pon ? 0x4a1414 : coal);
      box(px + pw / 2 - 5, py + 16, 10, ph - 32, pon ? bone : blood);
      box(px + pw / 2 - 24, py + ph / 2 - 5, 48, 10, pon ? bone : blood);
      if (pon) frame(px, py, pw, ph, 5, blood);
    }
    constexpr float top = 112, cellW = 118, cellH = 76, gap = 4;
    for (int k = 0; k < ArsonistSessionSlots; ++k) {
      const float x = 24 + (k % 8) * (cellW + gap), y = top + (k / 8) * (cellH + gap);
      const bool full = g.sessionState[size_t(k)] == 1, on = k == g.sessionSlot && !g.sessionNew;
      box(x, y, cellW, cellH, full ? 0x4a1414 : coal);
      if (k == g.activeSession) box(x, y + cellH - 8, cellW, 8, ember);
      if (on) frame(x, y, cellW, cellH, 5, blood);
      centre(x, y + cellH / 2 - 20, cellW, std::to_string(k + 1), 34, on ? bone : full ? 0xf0b0a0 : ash);
    }
    goto popups;
  }

  // ================= SESSION SETTINGS
  if (e.page == Page::ArsonistSessionSettings) {
    const int tab = std::clamp(g.settingsTab, 0, ArsSettingsTabs - 1), tabW = 980 / ArsSettingsTabs;
    for (int k = 0; k < ArsSettingsTabs; ++k) {
      const bool on = k == tab;
      box(24 + k * tabW, 14, tabW - 6, 78, on ? blood : coal);
      centre(24 + k * tabW, 34, tabW - 6, arsSettingsTabName(k), 32, on ? bone : ash);
    }
    const int rows = arsSettingsTabFields(tab);
    if (tab == AstSpeakers) {   // SPEAKERS: every output there is and the channel it plays (every appliance's)
      float meters[SpeakerOutputs];for (int k = 0; k < SpeakerOutputs; ++k) meters[k] = speakerMeters()[size_t(k)].load(std::memory_order_relaxed);
      drawSpeakersTab(c, e.speakerMap, g.speakersField, blood, meters);
      goto popups;
    }
    if (tab == AstCredits) {   // the credits behind ENTER
      drawArsonistMark(c, X(412), X(220), X(200), blood);
      centre(24, 480, 976, "CREDITS", 56, bone);
      goto popups;
    }
    const bool big = tab == AstStyle || tab == AstKey;   // two rows, their values large
    const float rowH = big ? 300 : std::min(200.f, 640.f / float(std::max(1, rows)));
    const bool line1 = rowH < 180;   // many rows (DELAY, REVERB, SONG): the name and the value on one line
    for (int k = 0; k < rows; ++k) {
      const int f = arsSettingsTabField(tab, k);
      const bool on = k == g.settingsField;
      const float y = 112 + k * rowH;
      box(24, y, 976, rowH - 12, on ? chosen : coal);
      if (on) frame(24, y, 976, rowH - 12, 5, blood);
      if (line1) {
        text(60, y + (rowH - 12) / 2 - 22, 420, arsSessionSettingName(f), 40, on ? blood : ash);
        text(480, y + (rowH - 12) / 2 - 32, 500, arsSessionSettingText(g, f), 60, on ? bone : ash);
        continue;
      }
      text(60, y + 20, 600, arsSessionSettingName(f), 40, on ? blood : ash);
      text(60, y + (big ? 90 : 84), 900, arsSessionSettingText(g, f), big ? (f == AxsRoot ? 140 : 84) : 72, on ? bone : ash);
    }
    goto popups;
  }

  // ================= CREDITS
  if (e.page == Page::ArsonistCredits) {
    drawArsonistMark(c, X(24), X(16), X(84), blood);
    text(124, 30, 800, "CREDITS", 56, blood);
    for (int k = 0; k < ArsonistCreditLines; ++k) text(40, 120 + k * 60.f, 960, ArsonistCredits[k], 28, k < 5 ? bone : ash);
    goto popups;
  }

  // ================= the MIXER: a strip per member
  if (e.page == Page::ArsonistMixer) {
    text(24, 16, 600, "MIXER", 56, blood);
    constexpr float sw = 116, gap = 6;
    for (int k = 0; k < ArsonistTracks; ++k) {
      const auto &t = g.track[size_t(k)];
      const float x = 24 + k * (sw + gap), y = 100;
      const bool on = k == sel;
      box(x, y, sw, 640, on ? chosen : coal);
      if (on) frame(x, y, sw, 640, 5, blood);
      centre(x, y + 12, sw, std::to_string(k + 1), 48, on ? blood : ash);
      centre(x + 4, y + 70, sw - 8, arsonistEngineName(t.engine), 28, bone);
      const float fh = 330, fy = y + 120;
      box(x + sw / 2 - 20, fy, 40, fh, line);
      box(x + sw / 2 - 20, fy + fh * (1 - t.level), 40, fh * t.level, on && g.mixerField == 0 ? blood : 0x7a2a22);
      const float m = std::clamp(g.meter[size_t(k)] * 2, 0.f, 1.f);
      box(x + sw - 26, fy + fh * (1 - m), 10, fh * m, ember);
      const bool editLevel = on && g.mixerEdit && g.mixerField == 0;
      centre(x, fy + fh + 12, sw, std::to_string(int(std::lround(t.level * 100))), 36, editLevel ? blood : bone);
      for (int b = 0; b < 2; ++b) {
        const bool lit = b == 0 ? t.mute_ : t.solo, cur = on && g.mixerField == b + 1;
        const float yy = fy + fh + 64 + b * 64;
        box(x + 14, yy, sw - 28, 54, lit ? (b ? ember : blood) : line);
        if (cur) frame(x + 10, yy - 4, sw - 20, 62, 4, g.mixerEdit ? bone : blood);
        centre(x + 14, yy + 10, sw - 28, b ? "SOLO" : "MUTE", 30, lit ? ink : ash);
      }
    }
    goto popups;
  }

popups:
  if (popup) {
    const bool detail = e.noticeDetailSerial == e.noticeSerial && !e.noticeDetail.empty();
    const float y = 500, h = 250;
    box(24, y, 976, h, blood);
    box(30, y + 6, 964, h - 12, 0x0e0909);
    if (detail) { text(60, y + 30, 900, e.notice, 40, ash); text(60, y + 90, 900, e.noticeDetail, 96, bone); }
    else centre(24, y + h / 2 - 34, 976, e.notice, 64, bone);
  }
}
} // namespace amalthea
