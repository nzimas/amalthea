// PLEXUS's screens (docs/PLEXUS.md). The panel is the pedal's: its white enclosure, the two encoders beside their red
// figures, the blue display and its five lamps, the two edit buttons, DRY / LOOP and DECAY, the four small switches and
// the five footswitches where a foot finds them. In the middle, where the pedal has its drawing, the loop itself. The
// other pages are in the REFINED look (docs/LOOK.md).
#include "core.hpp"
#include "parliament.hpp"
#include "plexus.hpp"
#include "smooth.hpp"
#include "ui.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
namespace amalthea {
namespace {
constexpr uint32_t Ink = 0x07090c, Panel = 0x12161c, Lit = 0x1a212b, Well = 0x0b0e12, Line = 0x262c35, Ash = 0x8a929c, Pale = 0xb4bac2, Bone = 0xeef0f2, Danger = 0xff5050;
constexpr float Title = 46, Name = 42, Row = 34, Tab = 26, Small = 24, Round = 6;
// The enclosure, a black edition: black paint, white print, dark steel switches, a deep blue display, red figures.
// Nothing large on it is bright (the owner plays in the dark).
constexpr uint32_t Paint = 0x000000, Shade = 0x262a30, Print = 0xf2f3f5, Faint = 0x8d949d, Steel = 0x3a4047, SteelDark = 0x5c636c, Knob = 0x17191d, Glass = 0x0b2a6b, GlassText = 0xe9f3ff, SegOn = 0xff3a2a, SegOff = 0x35100d,
                   Cursor = 0xff7a1a, Red = 0xff4a36, Green = 0x2fbf4f, Orange = 0xff9a1f, Dull = 0x2b2e33, Blue = 0x4f8dff;
uint32_t dimmed(uint32_t c, float f) {
  f = std::clamp(f, 0.f, 1.f);
  return uint32_t(float(c >> 16 & 255) * f) << 16 | uint32_t(float(c >> 8 & 255) * f) << 8 | uint32_t(float(c & 255) * f);
}
uint32_t lamp(int k) { return k == PlexusLight::Red ? Red : k == PlexusLight::Orange ? Orange : k == PlexusLight::Green ? Green : Dull; }
uint32_t funcColour(int f) {
  switch (f) {
    case PfRecord: return Red; case PfOverdub: case PfHalfDub: return 0xff7a3c; case PfReadFx: return Blue;
    case PfReplace: case PfSubstitute: return 0xf070c8; case PfInsert: case PfInstut: case PfRevins: return 0x35c99a;
    case PfMultiply: case PfStack: return 0xe0a530; default: return 0x8d949d;
  }
}
const char *pads[PlexusSwitches] = {"Y", "FUNC B", "FUNC A", "B", "A", "SHIFT Y", "X", "FUNC X", "FUNC Y"};
// what a switch does as it is printed
int printed(int sw) { static const int f[] = {PfMultiply, PfInsert, PfReplace, PfOverdub, PfRecord, PfReadFx, PfUndo, PfReset, PfMutrig}; return f[sw]; }
double seconds() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
std::string length(double s) { char b[24]; std::snprintf(b, sizeof b, "%.1f s", s); return b; }
} // namespace

// The mark: a loop that comes back across itself, a head running on it.
void drawPlexusMark(Canvas &c, int x, int y, int size, uint32_t accent) {
  const float u = float(size) / 128;
  float px = 0, py = 0;
  for (int k = 0; k <= 96; ++k) {
    const float t = float(k) / 96 * 6.2831853f, d = 1 + std::sin(t) * std::sin(t);
    const float qx = float(x) + (64 + 54 * std::cos(t) / d) * u, qy = float(y) + (64 + 92 * std::sin(t) * std::cos(t) / d) * u;
    if (k) smoothLine(c, px, py, qx, qy, 11 * u, k < 48 ? accent : dimmed(accent, .6f));
    px = qx; py = qy;
  }
  smoothDisc(c, float(x) + 118 * u, float(y) + 64 * u, 10 * u, 0xf3ece4);
  smoothRing(c, float(x) + 64 * u, float(y) + 64 * u, 13 * u, 4 * u, 0xf3ece4);
}

void drawPlexusUI(Canvas &c, const Editor &e) {
  c.rect(0, 0, c.w, c.h, Ink);
  if (!e.plexus) return;
  const auto &g = *e.plexus;
  const auto &rep = g.report;
  const auto &game = g.now.game;
  const float S = float(c.w) / 1024.f;
  auto box = [&](float x, float y, float w, float h, uint32_t col, float r = Round) { smoothBox(c, x * S, y * S, w * S, h * S, r * S, col); };
  auto frame = [&](float x, float y, float w, float h, float t, uint32_t col, float r = Round) { smoothFrame(c, x * S, y * S, w * S, h * S, r * S, t * S, col); };
  auto fitted = [&](const std::string &s, float size, float w) { const float is = smoothWidth(s, size * S); return is > w * S ? size * w * S / is : size; };
  auto text = [&](float x, float base, float w, const std::string &s, float size, uint32_t col) { smoothText(c, x * S, base * S, s, fitted(s, size, w) * S, col); };
  auto centre = [&](float x, float base, float w, const std::string &s, float size, uint32_t col) { size = fitted(s, size, w - 4); smoothText(c, (x + w / 2) * S - smoothWidth(s, size * S) / 2, base * S, s, size * S, col); };
  auto ending = [&](float x, float base, float w, const std::string &s, float size, uint32_t col) { size = fitted(s, size, w); smoothText(c, x * S - smoothWidth(s, size * S), base * S, s, size * S, col); };
  auto D = [&](float x, float y, float r, uint32_t col) { smoothDisc(c, x * S, y * S, r * S, col); };
  auto R = [&](float x, float y, float r, float t, uint32_t col) { smoothRing(c, x * S, y * S, r * S, t * S, col); };
  auto T = [&](float x0, float y0, float x1, float y1, float t, uint32_t col) { smoothLine(c, x0 * S, y0 * S, x1 * S, y1 * S, std::max(1.f, t * S), col); };
  auto bar = [&](float x, float y, float w, float h, float q, uint32_t col, bool bipolar = false) {
    box(x, y, w, h, Line, h / 2);
    if (bipolar) {
      const float mid = x + w / 2, to = mid + w / 2 * std::clamp(q, -1.f, 1.f);
      if (std::fabs(q) > .001f) box(std::min(mid, to), y, std::max(h, std::fabs(to - mid)), h, col, h / 2);
      box(mid - 1.5f, y - 4, 3, h + 8, Bone, 1);
    } else if (q > 0) box(x, y, std::max(h, w * std::min(1.f, q)), h, col, h / 2);
  };
  auto field = [&](float x, float y, float w, float h, bool on, uint32_t col) { box(x, y, w, h, on ? Lit : Panel); if (on) frame(x, y, w, h, 3, col); };
  constexpr uint32_t accent = PlexusAccent;
  const double now = seconds();
  const bool flash = std::fmod(now, .5) < .3;
  // the loop: its waveform, the dry head, the ReadFX's, the trig point
  auto loopView = [&](float x, float y, float w, float h, uint32_t wave, uint32_t dry, uint32_t fx, uint32_t trig) {
    const float mid = y + h / 2, cw = w / PlexusPicture;
    const float at = rep.length > 0 ? float(double(rep.phase) / double(rep.length)) : 0;
    if (rep.length <= 0) { T(x, mid, x + w, mid, 3, dimmed(wave, .5f)); }
    else {
      for (int k = 0; k < PlexusPicture; ++k) {
        const float a = std::max(1.5f, float(rep.picture[size_t(k)]) / 255 * h / 2);
        c.rect(int((x + float(k) * cw) * S), int((mid - a) * S), std::max(1, int(cw * S) - 1), std::max(1, int(2 * a * S)), float(k) / PlexusPicture < at ? wave : dimmed(wave, .62f));
      }
      const int bars = rep.bar > 0 ? int((rep.length + rep.bar / 2) / rep.bar) : 1;   // (its bars)
      for (int k = 1; k < bars && bars <= 64; ++k) { const float bx = x + w * float(double(k) * double(rep.bar) / double(rep.length)); if (bx < x + w) c.rect(int(bx * S), int(y * S), 1, int(h * S), dimmed(wave, .4f)); }
      const float tx = x + w * float(double(rep.trig) / double(rep.length));
      T(tx, y, tx, y + 14, 5, trig);
      if (rep.fxPhase >= 0) { const float fx_ = x + w * float(rep.fxPhase / double(rep.length)); box(fx_ - 3, y - 4, 6, h + 8, fx, 2); }
      box(x + w * at - 2.5f, y - 4, 5, h + 8, dry, 2);
    }
  };
  // a ReadFX's LFO as it runs: its steps, the length and the start marked
  auto waveView = [&](float x, float y, float w, float h, const PlexusFx &fx, uint32_t col) {
    if (!fx.wave) return;
    const auto &v = plexusWave(fx.wave);
    float top = .01f;
    for (int k = 0; k < fx.length; ++k) { const auto &q = v.step[size_t((fx.start + k) & 15)]; top = std::max({top, plexusStepValue(q, 0), plexusStepValue(q, 1)}); }
    float px = 0, py = 0;
    for (int k = 0; k < fx.length; ++k) for (int i = 0; i <= 6; ++i) {
      const float qx = x + w * (float(k) + float(i) / 6) / float(fx.length), qy = y + h - h * plexusStepValue(v.step[size_t((fx.start + k) & 15)], float(i) / 6) / top;
      if (k || i) T(px, py, qx, qy, 3, col);
      px = qx; py = qy;
    }
  };

  // ================================================================== GAME EDIT
  if (e.page == Page::PlexusGame) {
    const int number = g.now.gameNumber;
    text(24, 72, 130, (number ? std::to_string(number) : std::string("--")) + (g.gameChanged ? "*" : ""), Title, accent);
    text(124, 72, 560, game.name, Title, Bone);
    const char *names[] = {"SWCH", "PARAM"};
    for (int t = 0; t < 2; ++t) { const bool on = (t == 1) == g.gameParams; box(724 + t * 138.f, 30, 130, 56, on ? accent : Panel); centre(724 + t * 138.f, 67, 130, names[t], Tab, on ? 0x0b0d11 : Ash); }
    if (g.gameParams) {
      constexpr float w = 320, gap = 8, h = 124;
      for (int k = 0; k < PlexusParamCount; ++k) {
        const float x = 24 + float(k % 3) * (w + gap), y = 106 + float(k / 3) * (h + gap);
        const bool on = k == g.gameParam;
        field(x, y, w, h, on, g.grab ? Bone : accent);
        if (on && g.grab) box(x + 6, y + 6, w - 12, h - 12, dimmed(accent, .3f));
        text(x + 20, y + 38, w - 40, plexusParamName(k), 28, on ? accent : Ash);
        text(x + 20, y + 86, w - 40, plexusParamText(game.p, k), 40, on ? Bone : Pale);
        const int lo = plexusParamLow(k), hi = plexusParamHigh(k);
        bar(x + 20, y + 100, w - 40, 8, float(plexusParamGet(game.p, k) - lo) / float(std::max(1, hi - lo)), on ? accent : dimmed(accent, .5f));
      }
      goto popups;
    }
    for (int k = 0; k < PlexusSwitches; ++k) {
      const auto &s = game.sw[size_t(k)];
      const bool on = k == g.editSwitch;
      const float y = 104 + float(k) * 73, h = 66;
      field(24, y, 976, h, on, accent);
      box(24, y, 10, h, funcColour(s.func), 3);
      text(52, y + 45, 200, plexusSwitchPrint(k), Row, on ? accent : Ash);
      auto cell = [&](int col, float x, float w, const std::string &v, uint32_t ink) {
        const bool here = on && g.gameCol == col;
        if (here) { box(x, y + 7, w, h - 14, g.grab ? accent : dimmed(accent, .25f)); frame(x, y + 7, w, h - 14, 3, accent); }
        centre(x, y + 45, w, v, 32, here && g.grab ? 0x0b0d11 : here ? Bone : ink);
      };
      static const char *const when[PlexusWhens] = {"NOW", "/B", "/Q", "/R", "/BPM"};
      cell(0, 270, 270, plexusFuncName(s.func), s.func == PfNone ? Ash : Bone);
      cell(1, 552, 110, when[std::min<int>(s.when, PlexusWhens - 1)], s.when ? Bone : Ash);
      cell(2, 674, 130, s.sustain ? "HOLD" : "PRESS", s.sustain ? Bone : Ash);
      cell(3, 816, 172, s.func == PfReadFx ? "FX" : "-", s.func == PfReadFx ? accent : Ash);
      if (k == g.copyFrom) R(1008, y + h / 2, 7, 3, accent);
    }
    goto popups;
  }

  // ================================================================== FX EDIT
  if (e.page == Page::PlexusFx) {
    const auto &s = game.sw[size_t(g.editSwitch)];
    text(24, 72, 520, plexusSwitchPrint(g.editSwitch), Title, accent);
    text(560, 72, 120, s.when == PwBar ? "/B" : s.when == PwQuant ? "/Q" : "", Title, Bone);
    if (g.preview) { box(700, 26, 300, 60, accent); centre(700, 67, 300, "PREVIEW", Row, 0x0b0d11); }
    else if (rep.length > 0) loopView(700, 28, 300, 56, accent, Bone, Orange, Red);
    constexpr float w = 320, gap = 8, h = 124;
    for (int k = 0; k < PlexusFxParams; ++k) {
      const float x = 24 + float(k % 3) * (w + gap), y = 106 + float(k / 3) * (h + gap);
      const bool on = k == g.fxParam, set = plexusFxGet(s.fx, k) != plexusFxRest(k);
      field(x, y, w, h, on, accent);
      if (on && g.grab) box(x + 6, y + 6, w - 12, h - 12, dimmed(accent, .3f));
      text(x + 20, y + 38, w - 40, plexusFxParamName(k), 28, on ? accent : Ash);
      text(x + 20, y + 88, k == PxWave ? 130 : w - 40, plexusFxText(s.fx, k), 42, on ? Bone : set ? Pale : 0x565d66);
      if (k == PxWave) { waveView(x + 160, y + 24, w - 180, 72, s.fx, set ? accent : Ash); continue; }
      const int lo = plexusFxLow(k), hi = plexusFxHigh(k), v = plexusFxGet(s.fx, k);
      if (lo < 0) bar(x + 20, y + 102, w - 40, 8, float(v) / float(hi), on ? accent : dimmed(accent, .5f), true);
      else bar(x + 20, y + 102, w - 40, 8, float(v - lo) / float(std::max(1, hi - lo)), on ? accent : dimmed(accent, .5f));
    }
    goto popups;
  }

  // ================================================================== SNAPSHOTS, SESSIONS
  if (e.page == Page::PlexusSnapshots) {
    text(24, 64, 600, "SNAPSHOTS", Title, accent);
    if (g.activeSnap >= 0 && g.stored[size_t(g.activeSnap)]) ending(1000, 64, 240, std::to_string(g.activeSnap + 1), Title, Bone);
    constexpr float gap = 8, cw = 115, ch = 74;
    for (int k = 0; k < PlexusSnapshots; ++k) {
      const bool has = g.stored[size_t(k)], on = k == g.snapSlot, active = has && k == g.activeSnap;
      const float x = 24 + float(k % 8) * (cw + gap), y = 106 + float(k / 8) * (ch + gap);
      box(x, y, cw, ch, has ? active ? dimmed(accent, .35f) : Panel : Well);
      if (on) frame(x, y, cw, ch, 4, accent);
      centre(x, has ? y + 32 : y + ch / 2 + 11, cw, std::to_string(k + 1), has ? 28 : 32, on ? Bone : has ? 0xd8d2cc : 0x3a4048);
      if (!has) continue;
      const auto &n = g.snapshots[size_t(k)];
      for (int i = 0; i < PlexusSwitches; ++i) box(x + 10 + float(i) * 10.6f, y + 40, 8, 12, funcColour(n.game.sw[size_t(i)].func), 2);   // its Game, a bar a switch
      if (n.loop) box(x + 10, y + 57, std::max(6.f, (cw - 20) * std::min(1.f, float(n.loop->frames()) / float(20 * PlexusRate))), 5, accent, 2);   // its loop, as long as it is
      if (n.playing) box(x + 10, y + ch - 7, cw - 20, 4, Bone, 2);
    }
    goto popups;
  }
  if (e.page == Page::PlexusSessions) {
    text(24, 64, 600, "SESSIONS", Title, accent);
    if (g.activeSession >= 0) ending(850, 64, 240, std::to_string(g.activeSession + 1), Title, Bone);
    const bool pon = g.sessionNew;
    box(885, 18, 115, 72, pon ? dimmed(accent, .35f) : Panel);
    T(924, 54, 960, 54, 6, pon ? Bone : accent); T(942, 36, 942, 72, 6, pon ? Bone : accent);
    if (pon) frame(885, 18, 115, 72, 4, accent);
    constexpr float gap = 8, cw = 115, ch = 74;
    for (int k = 0; k < PlexusSessionSlots; ++k) {
      const float x = 24 + float(k % 8) * (cw + gap), y = 106 + float(k / 8) * (ch + gap);
      const bool full = g.sessionState[size_t(k)] == 1, on = k == g.sessionSlot && !g.sessionNew;
      box(x, y, cw, ch, full ? dimmed(accent, .35f) : Panel);
      if (k == g.activeSession) box(x + 10, y + ch - 12, cw - 20, 5, Bone, 2);
      if (on) frame(x, y, cw, ch, 4, accent);
      centre(x, y + ch / 2 + 11, cw, std::to_string(k + 1), 32, on ? Bone : full ? 0xcfe4ff : Ash);
    }
    goto popups;
  }

  // ================================================================== SETTINGS: SESSION, INPUT, SPEAKERS (a seat: TRACK, INPUT)
  if (e.page == Page::PlexusSettings) {
    const bool hosted = e.inParliament();
    const int tabs = hosted ? 2 : int(PlexusSettingsTabs), tab = std::clamp(g.settingsTab, 0, tabs - 1);
    text(24, 78, 480, tab == PstInput ? "INPUT" : tab == PstSpeakers ? "SPEAKERS" : hosted ? "TRACK" : "SETTINGS", Title, accent);
    const char *names[] = {hosted ? "TRACK" : "SETUP", "INPUT", "SPKR"};
    const float tx = 1000 - float(tabs) * 138 + 8;
    for (int t = 0; t < tabs; ++t) { box(tx + float(t) * 138, 34, 130, 56, t == tab ? accent : Panel); centre(tx + float(t) * 138, 71, 130, names[t], Tab, t == tab ? 0x0b0d11 : Ash); }
    if (tab == PstSpeakers) {
      float meters[SpeakerOutputs]; for (int k = 0; k < SpeakerOutputs; ++k) meters[k] = speakerMeters()[size_t(k)].load(std::memory_order_relaxed);
      drawSpeakersTab(c, e.speakerMap, g.speakersField, accent, meters, 112, true);
      goto popups;
    }
    if (tab == PstInput) {
      const int lanes = hosted ? 8 : std::clamp(g.inputTracks, 0, 16);
      const std::string from = hosted ? "SEATS" : lanes ? g.inputName : !e.device.usbAudio ? "USB AUDIO IN IS OFF" : "NOTHING CONNECTED";
      text(40, 152, 940, from, Name, lanes ? Bone : Ash);
      const bool row = g.inputRow == PirTracks;
      const int rows = std::max(1, (lanes + 3) / 4);
      const float w = 238, gap = 8, h = std::min(150.f, (330 - float(rows - 1) * gap) / float(rows));
      for (int k = 0; k < lanes; ++k) {   // what may be heard: a tile each, lit when it is let in
        const float x = 24 + float(k % 4) * (w + gap), y = 176 + float(k / 4) * (h + gap);
        const bool on = row && k == std::clamp(g.inputCol, 0, lanes - 1), self = hosted && e.parliament && e.parliament->focus == k;
        const bool in = (g.now.input.mask >> k & 1) && !self;
        int kind = PkEmpty; float level = 0; std::string name;
        if (hosted && e.parliament) { kind = e.parliament->seat[size_t(k)].kind; level = e.parliament->meter[size_t(k)]; name = self ? "ITSELF" : kind == PkEmpty ? "EMPTY" : parliamentKindName(kind); }
        else { level = g.inputMeter[size_t(k)]; name = g.inputStereo ? "STEREO" : g.inputNames[size_t(k)]; }
        const uint32_t col = hosted && kind != PkEmpty ? parliamentKindAccent(kind) : accent;
        box(x, y, w, h, in ? dimmed(col, .3f) : Well);
        if (on) frame(x, y, w, h, 4, Bone); else if (in) frame(x, y, w, h, 2, col);
        text(x + 18, y + h / 2 - 2, 60, std::to_string(k + 1), Name, in ? Bone : Ash);
        text(x + 70, y + h / 2 - 4, w - 84, name, 28, in ? Bone : Ash);
        bar(x + 18, y + h - 30, w - 36, 12, std::sqrt(std::clamp(level, 0.f, 1.f)), in ? col : Ash);
      }
      const bool gain = g.inputRow == PirGain, mono = g.inputRow == PirMono;
      field(24, 526, 976, 108, gain, accent);
      text(56, 592, 220, "GAIN", Row, gain ? accent : Ash); ending(470, 596, 170, std::to_string(int(std::lround(g.now.input.gain * 100))) + "%", Name, gain ? Bone : Pale);
      bar(510, 572, 460, 18, g.now.input.gain / 2, gain ? accent : dimmed(accent, .5f));
      field(24, 646, 976, 108, mono, accent);
      text(56, 712, 300, "MONO", Row, mono ? accent : Ash); ending(968, 718, 200, g.now.input.mono ? "ON" : "OFF", 52, mono ? Bone : Pale);
      goto popups;
    }
    int f[8]; const int nf = plexusSettingFields(hosted, f);
    const float gap = 12, h = (636 - gap * float(nf - 1)) / float(nf);
    for (int k = 0; k < nf; ++k) {
      const bool on = k == std::clamp(g.settingsField, 0, nf - 1);
      const float y = 120 + float(k) * (h + gap);
      field(24, y, 976, h, on, accent);
      static const char *const n[] = {"LEVEL", "PAN", "DELAY", "REVERB", "LOOP OUT", "DRY OUT", "AUTO PACE"};
      text(56, y + h / 2 + 12, 260, n[f[k]], Row, on ? accent : Ash);
      const auto &s = g.now;
      if (f[k] == PlfLoopOut || f[k] == PlfDryOut) { drawTrackOut(c, s.out[f[k] == PlfLoopOut ? 1 : 0], e.speakerMap.present, int(510 * S), int((y + h / 2 - 32) * S), int(64 * S)); continue; }
      const float v = f[k] == PlfLevel ? s.level : f[k] == PlfPan ? s.pan : f[k] == PlfDelay ? s.delaySend : f[k] == PlfPace ? s.autoPace : s.reverbSend;
      const int q = int(std::lround(v * 100));
      ending(470, y + h / 2 + 15, 190, f[k] == PlfPan ? q == 0 ? "CENTRE" : (q < 0 ? "L " : "R ") + std::to_string(std::abs(q)) : std::to_string(q) + "%", Name, on ? Bone : Pale);
      bar(510, y + h / 2 - 9, 460, 18, v, on ? accent : dimmed(accent, .5f), f[k] == PlfPan);
    }
    goto popups;
  }

  // ================================================================== the PANEL
  {
    box(4, 4, 1016, 760, Shade, 22); box(8, 4, 1008, 752, Paint, 20);
    auto at = [&](int spot, float &x, float &y) { int px, py; plexusSpotPlace(spot, px, py); x = float(px); y = float(py); };
    auto cursor = [&](int spot, float x, float y, float w, float h) {
      if (g.spot != spot) return;
      if (g.grab) frame(x - 4, y - 4, w + 8, h + 8, 9, Cursor, 14); else frame(x, y, w, h, 5, Cursor, 12);
    };
    float x, y;
    // the sockets on the edge
    for (int spot : {int(SpInput), int(SpPedal)}) {
      at(spot, x, y);
      D(x - 92, y + 4, 15, SteelDark); D(x - 92, y + 4, 8, 0x000000);
      text(x - 68, y + 14, 150, spot == SpInput ? "AUDIO IN" : "EXP IN", 26, Print);
      const float v = spot == SpInput ? std::sqrt(std::clamp(rep.inPeak, 0.f, 1.f)) : std::max(g.stick, g.now.knob[PkPedal]);
      box(x + 62, y - 4, 60, 16, 0x2b2e33, 8); if (v > .01f) box(x + 62, y - 4, std::max(16.f, 60 * v), 16, spot == SpInput ? v > .97f ? Red : Green : Blue, 8);
      cursor(spot, x - 116, y - 18, 250, 46);
    }
    // the encoders, and the figures beside them
    auto digits = [&](float dx, float dy, int value, bool on) {
      static const uint8_t seg[10] = {0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d, 0x07, 0x7f, 0x6f};
      box(dx - 58, dy - 44, 116, 88, 0x180a09, 6);
      for (int d = 0; d < 2; ++d) {
        const int q = value < 0 ? 0 : d ? value % 10 : value / 10 % 10;
        const bool blank = !on || (d == 0 && value < 10), dash = value < 0;
        const float X = dx - 44 + float(d) * 50, Y = dy - 32, w = 34, hh = 32;
        auto s = [&](int bit, float x0, float y0, float x1, float y1) { T(X + x0, Y + y0, X + x1, Y + y1, 6, (dash ? on && bit == 6 : !blank && (seg[q] >> bit & 1)) ? SegOn : SegOff); };
        s(0, 5, 0, w - 5, 0); s(1, w, 5, w, hh - 5); s(2, w, hh + 5, w, 2 * hh - 5); s(3, 5, 2 * hh, w - 5, 2 * hh); s(4, 0, hh + 5, 0, 2 * hh - 5); s(5, 0, 5, 0, hh - 5); s(6, 5, hh, w - 5, hh);
      }
    };
    auto encoder = [&](int spot, const char *name, float turnAngle) {
      at(spot, x, y);
      D(x, y, 44, SteelDark); D(x, y, 40, Knob);
      for (int k = 0; k < 12; ++k) { const float t = turnAngle + float(k) * .5235988f; T(x + 35 * std::cos(t), y + 35 * std::sin(t), x + 40 * std::cos(t), y + 40 * std::sin(t), 3, 0x4a4e55); }
      D(x, y, 24, 0x262a2f);
      centre(x - 60, y - 54, 120, name, 26, Print);
      cursor(spot, x - 56, y - 82, 112, 136);
    };
    encoder(SpGame, "GAME", float(g.turnGame ? g.turnGame : g.now.gameNumber) * .26f);
    encoder(SpScroll, "SCROLL", -float(rep.scroll) * .26f);
    digits(196, 118, g.turnGame ? g.turnGame : g.now.gameNumber ? g.now.gameNumber : -1, !g.turnGame || flash);   // (--: a drawn one)
    // beside SCROLL: the loop's bars; while SCROLL is turned, how many takes back (0: now)
    const bool takes = rep.scrolling || (g.spot == SpScroll && g.grab);
    digits(828, 118, std::min(99, takes ? rep.scroll : rep.cycles), takes || rep.cycles > 0);
    // the display
    {
      const float lx = 276, ly = 62, lw = 472, lh = 108;
      box(lx - 10, ly - 10, lw + 20, lh + 20, 0x2b2f36, 8); box(lx, ly, lw, lh, Glass, 3);
      std::string a, b;
      const double secs = double(rep.length) / PlexusRate;
      const bool said = now - g.messageAt < 1.6 && rep.message[0][0];
      const auto &sw = game.sw;
      if (g.turnGame) { a = "Game " + std::to_string(g.turnGame); b = plexusGameAt(g, g.turnGame).name; }
      else if (said) { a = rep.message[0]; b = rep.message[1]; }
      else {
        static const char *const modes[] = {"Ready", "Sample", "Tails", "Overdub", "", "Scroll", "Stopped", "Pause"};
        a = rep.mode == PmFunction ? plexusFuncText(rep.func, rep.when) : modes[std::min<int>(rep.mode, 7)];
        if (takes) a = rep.scrollMost <= 0 ? "Nothing earlier" : "Scroll " + std::to_string(rep.scroll) + " / " + std::to_string(rep.scrollMost);
        else if (rep.muted) a = "Mute";
        if (takes && rep.scrollMost > 0) b = rep.scroll ? "" : "Now";
        else if (rep.mode == PmReset) b = game.name;
        else if (rep.recorded > 0) b = length(double(rep.recorded) / PlexusRate);
        else if (game.p.sync && rep.bar > 0) { char t[24]; std::snprintf(t, sizeof t, "%.1f BPM", 240.0 * PlexusRate / double(rep.bar)); b = t; }
        else b = length(secs) + "   " + game.name;
        if (g.now.autoOn && g.now.playing && !takes) b = (rep.recorded > 0 ? length(double(rep.recorded) / PlexusRate) : rep.length > 0 ? length(secs) : std::string("AUTO")) + "   " + (rep.hand ? "YOU" : plexusAutoWord(g));
        if (rep.fxSwitch >= 0 && !takes) b = "[" + plexusFxSummary(sw[size_t(std::clamp(rep.fxSwitch == PlexusSwitches ? g.editSwitch : rep.fxSwitch, 0, PlexusSwitches - 1))].fx) + "]";
        if (game.p.killDry) a += "  KD"; else if (game.p.forceDry) a += "  FD";
        if (game.p.exp) a += "  EXP";
      }
      text(lx + 20, ly + 48, lw - 40, a, 42, GlassText); text(lx + 20, ly + 94, lw - 40, b, 38, GlassText);
      if (takes && rep.scrollMost > 0 && !g.turnGame && !said) {   // where in the memory: now at the right
        const float x0 = lx + 130, x1 = lx + lw - 30, py = ly + 82, at = x1 - (x1 - x0) * float(rep.scroll) / float(rep.scrollMost);
        T(x0, py, x1, py, 4, dimmed(GlassText, .45f));
        if (rep.scrollMost <= 24) for (int k = 0; k <= rep.scrollMost; ++k) { const float q = x1 - (x1 - x0) * float(k) / float(rep.scrollMost); T(q, py - 8, q, py + 8, 3, dimmed(GlassText, .45f)); }
        D(at, py, 11, GlassText);
      }
      static const char *const n[5] = {"MULT", "INS", "REP", "DUB", "REC"};
      for (int k = 0; k < 5; ++k) { const float X = 306 + float(k) * 103; D(X, 208, 10, 0x4a4f57); D(X, 208, 8, lamp(rep.led[size_t(k)])); centre(X - 48, 241, 96, n[k], 26, Print); }
    }
    for (int spot : {int(SpGameEdit), int(SpFxEdit)}) {
      at(spot, x, y);
      D(x - 44, y, 15, SteelDark); D(x - 44, y, 11, 0x1d2025);
      const char *one = spot == SpGameEdit ? "GAME" : "FX"; text(x - 20, y - 2, 90, one, 25, Print); text(x - 20, y + 22, 90, "EDIT", 25, Print);
      cursor(spot, x - 68, y - 30, 132, 62);
    }
    // the knobs
    for (int spot : {int(SpDryLoop), int(SpDecay)}) {
      at(spot, x, y);
      const float v = g.now.knob[spot == SpDryLoop ? PkDryLoop : PkDecay], t = 2.356f + v * 4.712f;
      D(x, y, 54, SteelDark); D(x, y, 50, Knob); D(x, y, 34, 0x262a2f);
      T(x + 16 * std::cos(t), y + 16 * std::sin(t), x + 46 * std::cos(t), y + 46 * std::sin(t), 7, Bone);
      for (int k = 0; k <= 10; ++k) { const float q = 2.356f + float(k) * .4712f; T(x + 59 * std::cos(q), y + 59 * std::sin(q), x + 64 * std::cos(q), y + 64 * std::sin(q), 3, Print); }
      if (spot == SpDryLoop) { text(x - 66, y + 78, 60, "DRY", 25, Print); ending(x + 72, y + 78, 66, "LOOP", 25, Print); }
      else {
        centre(x - 70, y - 72, 140, rep.decayHeld ? "DECAY *" : "DECAY", 26, Print);
        R(x + 60, y + 60, 8, 3, Print); R(x + 73, y + 60, 8, 3, Print);   // (infinite, at its end)
      }
      cursor(spot, x - 76, y - (spot == SpDecay ? 100.f : 72.f), spot == SpDecay ? 162 : 152, spot == SpDecay ? 182 : 160);
    }
    // the name, engraved in the plate: the cut's upper wall in shadow, its lower edge catching the light, the metal between.
    // In the middle while there is no loop; then smaller, above the loop.
    auto engraved = [&](float middle, float base, const std::string &s, float size) {
      constexpr float track = .12f;
      const float px = size * S, x = middle * S - smoothWidth(s, px, track) / 2;
      smoothText(c, x + 1, base * S + 1, s, px, 0x969ea7, track);
      smoothText(c, x - 1, base * S - 1, s, px, 0x24282d, track);
      smoothText(c, x, base * S, s, px, 0x5c636c, track);
    };
    if (rep.length <= 0) engraved(512, 349, "PLEXUS", 44);
    else {
      engraved(512, 299, "PLEXUS", 30);
      box(204, 316, 616, 98, 0x0d0f12, 10);
      loopView(224, 326, 576, 78, 0xc3c9d1, Red, Blue, Orange);
    }
    // the switches
    auto held = [&](int sw) { if (g.enterSwitch == sw) return true; for (auto p : g.padSwitch) if (p == sw) return true; return false; };
    auto lit = [&](int sw) -> uint32_t {   // a ring while what it does is on
      auto s = game.sw[size_t(sw)]; if (g.now.autoOn) s.func = uint8_t(printed(sw));
      if (s.func == PfReadFx && g.now.autoOn) return rep.fxSwitch >= 0 ? Blue : 0;
      if (s.func == PfReadFx) return rep.fxSwitch == sw ? Blue : rep.fxOn >> sw & 1 ? dimmed(Blue, .6f) : 0;
      if (s.func == PfOverdub && rep.overdub) return Red;
      if (s.func != PfNone && plexusTwoStep(s.func) && rep.func == s.func && rep.mode != PmReset && rep.mode != PmStopped) return Red;
      return 0;
    };
    auto badge = [&](float bx, float by, const std::string &s) { const float w = smoothWidth(s, 24 * S) / S + 14; box(bx, by, w, 30, 0x2b3037, 5); text(bx + 7, by + 24, w, s, 24, 0xf2f2ee); };
    for (int spot : {int(SpReadFx), int(SpUndo), int(SpReset), int(SpMutrig)}) {
      at(spot, x, y); const int sw = plexusSpotSwitch(spot), fn = g.now.autoOn ? printed(sw) : int(game.sw[size_t(sw)].func);
      if (const uint32_t r = lit(sw)) R(x, y, 34, 7, r);
      D(x, y, 25, SteelDark); D(x, y, held(sw) ? 17.f : 21.f, held(sw) ? 0x6b737d : 0x1d2025);
      centre(x - 57, y - 38, 114, plexusSwitchPrint(sw), 26, Print);
      if (fn != printed(sw)) centre(x - 57, y + 52, 114, plexusFuncName(fn), 25, funcColour(fn));
      else centre(x - 57, y + 52, 114, pads[sw], 24, Faint);
      cursor(spot, x - 57, y - 66, 114, 128);
    }
    for (int spot : {int(SpInsert), int(SpOverdub), int(SpMultiply), int(SpReplace), int(SpRecord)}) {
      at(spot, x, y); const int sw = plexusSpotSwitch(spot), fn = g.now.autoOn ? printed(sw) : int(game.sw[size_t(sw)].func);
      const bool h = held(sw);
      if (const uint32_t r = lit(sw)) R(x, y, 47, 7, r);
      D(x, y, 39, SteelDark); D(x, y, 35, Steel); D(x, y, h ? 24.f : 28.f, h ? 0x7a828c : 0x565d66); if (!h) R(x, y, 28, 2, 0x828a94);
      text(x + 56, y - 6, 190, plexusSwitchPrint(sw), 32, Print);
      const std::string does = g.now.autoOn ? plexusSwitchPrint(sw) : plexusFuncText(fn, game.sw[size_t(sw)].when);
      float bx = x + 56;
      if (sw != PsMultiply || !e.inParliament()) { badge(bx, y + 6, pads[sw]); bx += smoothWidth(pads[sw], 24 * S) / S + 24; }   // (a seat's Y is LIFEBLOOD)
      if (does != plexusSwitchPrint(sw)) text(bx, y + 30, x + 262 - bx, does, 26, funcColour(fn));
      cursor(spot, x - 50, y - 48, 318, 96);
    }
    {   // PAN: the next layer's, or the take's while SCROLL is in the past
      at(SpLayerPan, x, y); const bool take = rep.scrolling && rep.scroll > 0; const float v = take ? rep.takePan : g.now.layerPan, t = -1.5708f + v * 2.356f;
      centre(x - 70, y - 38, 140, take ? "TAKE" : "PAN", 26, Print);
      D(x, y, 27, SteelDark); D(x, y, 23, 0x1d2025); T(x + std::cos(t) * 7, y + std::sin(t) * 7, x + std::cos(t) * 21, y + std::sin(t) * 21, 5, take ? Orange : 0xf2f2ee);
      centre(x - 70, y + 52, 140, plexusPanText(v), 25, v == 0 ? Faint : Print);
      cursor(SpLayerPan, x - 66, y - 66, 132, 128);
    }
    for (int spot : {int(SpResample), int(SpAuto)}) {   // slide switches: RESAMPLE, the pedal fed its own layers; AUTO, the pedal playing itself
      at(spot, x, y); const bool self = spot == SpAuto, on = self ? g.now.autoOn : g.now.resample;
      centre(x - 70, y - 38, 140, self ? "AUTO" : "RESAMPLE", self ? 26 : 24, on ? Green : Print);
      box(x - 46, y - 22, 92, 44, SteelDark, 22); box(x - 42, y - 18, 84, 36, on ? dimmed(Green, .55f) : 0x1d2025, 18);
      D(x + (on ? 24.f : -24.f), y, 16, on ? 0xf2f2ee : 0x7a828c);
      if (self) centre(x - 70, y + 52, 140, "HOLD A", 24, Faint);
      else if (on) centre(x - 70, y + 52, 140, std::to_string(rep.feeding) + " / " + std::to_string(rep.layers), 25, rep.feeding ? Print : Faint);   // (layers it plays, of those there are)
      cursor(spot, x - (self ? 66.f : 71.f), y - 66, self ? 132 : 142, 128);
    }
    // LED6 the quant clock; LED7 the bar, the trig point (both: orange)
    D(176, 590, 9, rep.quantLed ? Green : Dull); D(204, 590, 9, rep.barLed && rep.trigLed ? Orange : rep.trigLed ? Red : rep.barLed ? Green : Dull);
    if (g.now.playing) { const float px = 46, py = 590; for (int r = 0; r < 26; ++r) c.rect(int((px) * S), int((py - 13 + float(r)) * S), int(float(r < 13 ? r : 26 - r) * 1.7f * S) + 1, 2, Green); text(80, 600, 120, "PLAY", 28, Print); }
    else { box(46, 578, 24, 24, Faint, 3); text(80, 600, 120, "STOP", 28, Faint); }
  }

popups:
  if (g.saving) {   // the pedal's "Overwrite?": the Game to keep it as
    box(124, 190, 776, 390, 0x0d0f13); frame(124, 190, 776, 390, 5, accent);
    const bool full = g.user[size_t(std::clamp(g.saveNumber, 51, 99) - 51)] != nullptr;
    centre(124, 262, 776, "SAVE AS GAME", Title, Ash);
    T(220, 400, 244, 376, 7, Ash); T(220, 400, 244, 424, 7, Ash); T(804, 400, 780, 376, 7, Ash); T(804, 400, 780, 424, 7, Ash);
    centre(250, 440, 524, std::to_string(g.saveNumber), 130, Bone);
    centre(124, 540, 776, full ? "OVERWRITE " + g.user[size_t(g.saveNumber - 51)]->name : "EMPTY", Row, full ? Danger : Ash);
  }
  if (!e.notice.empty()) {   // a value dialled, what was just done
    const bool detail = e.noticeDetailSerial == e.noticeSerial && !e.noticeDetail.empty(), panel = e.page == Page::PlexusPanel;
    const float h = detail ? 180 : 110, y = panel ? 262 : 768 - h - 14, x = panel ? 180 : 24, w = panel ? 664 : 976;
    box(x, y, w, h, 0x0d0f13); frame(x, y, w, h, 4, accent);
    if (detail) { text(x + 36, y + 58, w - 72, e.notice, Row, Ash); text(x + 36, y + 144, w - 72, e.noticeDetail, 76, Bone); }
    else centre(x, y + h / 2 + 20, w, e.notice, 56, Bone);
  }
}
} // namespace amalthea
