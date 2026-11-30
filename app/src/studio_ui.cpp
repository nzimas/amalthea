// STUDIO screens and the REC badge every recording appliance shows (docs/STUDIO.md).
#include "studio.hpp"
#include "ui.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
namespace amalthea {
namespace {
std::string clock(double seconds) {
  int s = int(std::max(0.0, seconds)); char b[16];
  if (s >= 3600) std::snprintf(b, sizeof b, "%d:%02d:%02d", s / 3600, s / 60 % 60, s % 60);
  else std::snprintf(b, sizeof b, "%02d:%02d", s / 60, s % 60);
  return b;
}
std::string sessionLabel(int session) { return session < 0 ? "RECORDINGS" : "SESSION " + std::to_string(session + 1); }
} // namespace
// Two tape reels joined by the tape: rings with three spokes, in a size x size square.
void drawStudioMark(Canvas &c, int x, int y, int size, uint32_t accent) {
  auto ring = [&](float cx, float cy, float r, float width, uint32_t color) {
    int x0 = int(cx - r - 1), x1 = int(cx + r + 1), y0 = int(cy - r - 1), y1 = int(cy + r + 1);
    for (int py = y0; py <= y1; py++) for (int px = x0; px <= x1; px++) {
      float d = std::hypot(px + .5f - cx, py + .5f - cy);
      if (d <= r && d >= r - width) c.rect(px, py, 1, 1, color);
    }
  };
  float u = size / 128.f, r = 26 * u;
  float lx = x + 34 * u, rx = x + 94 * u, cy = y + 58 * u;
  for (float cx : {lx, rx}) {
    ring(cx, cy, r, std::max(2.f, 6 * u), 0xe6edf4);
    ring(cx, cy, 7 * u, std::max(2.f, 4 * u), accent);
    for (int k = 0; k < 3; k++) {
      float a = k * 2.0944f - 1.5708f;
      for (float t = 9 * u; t < r - 6 * u; t += .5f) c.rect(int(cx + std::cos(a) * t), int(cy + std::sin(a) * t), std::max(1, int(3 * u)), std::max(1, int(3 * u)), 0xe6edf4);
    }
  }
  int thick = std::max(2, int(5 * u));
  c.rect(int(lx), int(cy + r - thick), int(rx - lx), thick, accent);           // the tape between the reels
  c.rect(int(x + 22 * u), int(y + 100 * u), int(84 * u), std::max(2, int(6 * u)), accent);  // the head
}
namespace {
// Short, one-word names for findings worth acting on (notes such as LOUDNESS are not shown).
const char *issueWord(const std::string &label) {
  static const std::pair<const char *, const char *> map[] = {
    {"CLIPPING", "CLIPPED"}, {"DC OFFSET", "DC"}, {"LOW END NOT MONO-SAFE", "BASS WIDE"}, {"SUB RUMBLE", "RUMBLE"},
    {"MUD", "MUDDY"}, {"BOXINESS", "BOXY"}, {"HARSHNESS / SIBILANCE", "HARSH"}, {"LACKS PRESENCE", "DISTANT"},
    {"TOP OCTAVE MISSING", "DULL"}, {"LACKS AIR", "DULL"}, {"NARROW", "NARROW"}, {"PHASE RISK", "PHASE"},
    {"WIDE DYNAMICS", "UNEVEN"}, {"ALREADY DENSE", "SQUASHED"}};
  for (auto &m : map) if (label == m.first) return m.second;
  return nullptr;
}
const char *stageShort(int st) {
  static const char *n[MasterStages] = {"SUB", "MONO", "EQ", "MUD", "DE-ESS", "AIR", "WIDTH", "GLUE", "CLIP", "LIMIT"};
  return n[std::clamp(st, 0, MasterStages - 1)];
}
} // namespace
void drawStudioUI(Canvas &c, const Editor &e) {
  c.rect(0, 0, c.w, c.h, 0);
  float scale = c.w / 1024.f; auto X = [&](int n) { return int(n * scale); };
  auto box = [&](int x, int y, int w, int h, uint32_t color) { c.rect(X(x), X(y), X(w), X(h), color); };
  auto frame = [&](int x, int y, int w, int h, int t, uint32_t color) { box(x, y, w, t, color); box(x, y + h - t, w, t, color); box(x, y, t, h, color); box(x + w - t, y, t, h, color); };
  auto text = [&](int x, int y, int width, const std::string &s, int size, uint32_t color = 0xf3f5fa) { c.textFit(X(x), X(y), X(width), s, X(size), color); };
  // Centred in [x, x + w]; a glyph is size * 24/32 wide.
  auto centre = [&](int x, int y, int w, const std::string &s, int size, uint32_t color) {
    size = std::min(size, (w - 8) * 32 / (24 * std::max(1, int(s.size()))));
    text(x + (w - int(s.size()) * size * 24 / 32) / 2, y, w, s, size, color);
  };
  constexpr uint32_t accent = StudioAccent, dim = 0x8a8170, ink = 0x14100a, bright = 0xf3f5fa, panel = 0x1a1710, line = 0x2f2a1e, warn = 0xff7a4a, bad = 0xff4a4a;
  static const StudioState none{};
  const auto &s = e.studio ? *e.studio : none;
  auto bigProgress = [&](int y, float v) {
    centre(0, y, 1024, std::to_string(int(std::clamp(v, 0.f, 1.f) * 100 + .5f)) + "%", 120, accent);
    box(112, y + 150, 800, 18, line); box(112, y + 150, int(800 * std::clamp(v, 0.f, 1.f)), 18, accent);
  };
  auto tile = [&](int x, int y, int w, int h, const std::string &label, bool on, bool focus, int size = 34) {
    box(x, y, w, h, on ? accent : panel);
    if (focus) frame(x - 5, y - 5, w + 10, h + 10, 4, bright);
    centre(x, y + (h - size * 44 / 32) / 2 + 2, w, label, size, on ? ink : bright);
  };
  // ---- header
  if (e.inTakeWorkspace()) {
    std::string takeName = s.take < int(s.takes.size()) ? s.takes[size_t(s.take)].name : "";
    text(28, 22, 600, takeName, 48, accent);
    drawBattery(c, X(880), X(36), X(26), e.battery, e.charging, dim);
    static const char *work[] = {"PROFILE", "MASTER", "MIX", "EXPORT"};
    int current = e.page == Page::StudioProfile ? 0 : e.page == Page::StudioMaster ? 1 : e.page == Page::StudioMix ? 2 : 3;
    for (int t = 0; t < 4; t++) {
      int x = 24 + t * 246; bool on = current == t;
      box(x, 98, 236, 66, on ? accent : panel);
      centre(x, 112, 236, work[t], 34, on ? ink : dim);
    }
  } else {
    drawStudioMark(c, X(24), X(14), X(80), accent);
    text(124, 28, 500, "RECORDER", 48, bright);
    drawBattery(c, X(880), X(36), X(26), e.battery, e.charging, dim);
    text(28, 112, 520, s.activeSession < 0 ? "RECORDINGS" : "SESSION " + std::to_string(s.activeSession + 1), 38, accent);
    std::string right = s.direct ? s.directStatus : s.drive ? "CARD ON COMPUTER" : s.cardReady ? s.storage.substr(s.storage.find("CARD") == std::string::npos ? 0 : std::min(s.storage.size(), s.storage.find("CARD") + 5)) : "NO SD CARD";
    text(560, 116, 440, right, 30, s.direct ? accent : s.cardReady || s.drive ? dim : warn);
    box(24, 172, 976, 3, line);
  }
  // ---- SESSIONS
  if (e.page == Page::StudioSessions) {
    for (int i = 0; i < StudioSessionSlots; i++) {
      int x = 24 + (i % 8) * 122, y = 200 + (i / 8) * 70; bool selected = s.sessionSlot == i, active = s.activeSession == i;
      box(x, y, 112, 60, selected ? accent : s.sessionState[i] ? 0x3a3324 : panel);
      if (active) box(x + 4, y + 4, 104, 6, 0x73b5ff);
      centre(x, y + 12, 112, std::to_string(i + 1), 34, selected ? ink : s.sessionState[i] == 2 ? bad : s.sessionState[i] ? bright : dim);
    }
    return;
  }
  if (e.page == Page::StudioSessionSettings) {
    centre(0, 210, 1024, "SESSION " + std::to_string(s.sessionSlot + 1), 52, accent);
    tile(112, 320, 380, 110, "MIX ONLY", !s.stems, s.sessionField == 0 && !s.stems, 40);
    tile(532, 320, 380, 110, "+ STEMS", s.stems, s.sessionField == 0 && s.stems, 40);
    tile(112, 500, 380, 120, "LOAD", false, s.sessionField == 1, 48);
    tile(532, 500, 380, 120, "SAVE", false, s.sessionField == 2, 48);
    return;
  }
  // ---- SETTINGS
  if (e.page == Page::StudioSettings) {
    const char *name[] = {"USB DRIVE", "TAIL", "CARD"};
    for (int f = 0; f < 3; f++) {
      int y = 210 + f * 170; bool sel = s.settingsField == f;
      box(24, y, 976, 140, sel ? 0x2a2416 : panel);
      if (sel) frame(24, y, 976, 140, 4, accent);
      text(56, y + 44, 360, name[f], 44, sel ? accent : dim);
      std::string v = f == 0 ? (s.drive ? "ON" : "OFF") : f == 1 ? std::to_string(s.tailMax) + " S" : (s.cardReady ? s.storage.substr(s.storage.find("CARD") == std::string::npos ? 0 : std::min(s.storage.size(), s.storage.find("CARD") + 5)) : s.drive ? "ON COMPUTER" : "NONE");
      if (f == 0) { box(560, y + 30, 400, 80, s.drive ? accent : line); centre(560, y + 44, 400, v, 48, s.drive ? ink : bright); }
      else text(560, y + 44, 420, v, 48, bright);
    }
    return;
  }
  // ---- PROFILE: how loud, what it is closest to, the spectrum, and what to fix
  if (e.page == Page::StudioProfile) {
    const auto &pr = s.profile;
    if (s.profiling) { bigProgress(260, s.profileProgress); return; }
    if (!s.profileReady) { centre(0, 360, 1024, s.profileError.empty() ? "NOT MEASURED" : s.profileError, 48, s.profileError.empty() ? dim : warn); return; }
    char b[32];
    std::snprintf(b, sizeof b, "%.1f", pr.integrated);
    text(40, 196, 420, b, 120, bright);
    text(44, 360, 300, "LUFS", 32, dim);
    // loudness against the target: a bar from -30 to -6 LUFS with the target marked
    auto xOf = [&](float lufs) { return 40 + int(std::clamp((lufs + 30.f) / 24.f, 0.f, 1.f) * 420); };
    box(40, 410, 420, 16, line); box(40, 410, xOf(pr.integrated) - 40, 16, bright);
    box(xOf(pr.targetLoudness) - 3, 398, 6, 40, accent);
    // the closest family
    int top = 0; for (int k = 1; k < ProfileFamilies; k++) if (pr.family[k] > pr.family[top]) top = k;
    centre(520, 220, 470, pr.neutral ? "NEUTRAL" : profileFamilyName(top), 64, accent);
    int x = 540;
    for (int k = 0; k < ProfileFamilies; k++) { int w = std::max(6, int(430 * pr.family[k])); box(x, 330, w - 4, 26, k == top && !pr.neutral ? accent : 0x4a4232); x += w; }
    // the spectrum: 31 bars against the target
    constexpr int X0 = 40, Y0 = 470, W = 944, H = 190, Zero = Y0 + H / 2;
    int bw = W / ProfileBands;
    auto yOf = [&](float v) { return Zero - int(std::clamp(v, -24.f, 24.f) * (H / 2) / 24.f); };
    for (int bnd = 0; bnd < ProfileBands; bnd++) {
      int bx = X0 + bnd * bw, ym = yOf(pr.total[bnd]), yt = yOf(pr.target[bnd]);
      float dev = pr.deviation[bnd];
      uint32_t col = dev > 2 ? warn : dev < -2 ? 0x73b5ff : 0x6e6656;
      box(bx + 3, std::min(ym, Zero), bw - 6, std::max(3, std::abs(ym - Zero)), col);
      box(bx + 1, yt - 3, bw - 2, 6, accent);
    }
    // what to fix: up to four one-word chips (CLEAN when there is nothing)
    std::vector<std::pair<const char *, int>> chips;
    for (auto &f : pr.findings) if (const char *w = issueWord(f.label)) {
      bool dup = false; for (auto &ch : chips) dup |= std::string(ch.first) == w;
      if (!dup && chips.size() < 4) chips.push_back({w, f.severity});
    }
    if (chips.empty()) chips.push_back({"CLEAN", 0});
    for (size_t i = 0; i < chips.size(); i++) {
      int cx = 40 + int(i) * 240; uint32_t col = chips[i].second >= 3 ? bad : chips[i].second == 2 ? warn : 0x5fd38a;
      box(cx, 684, 226, 66, col); centre(cx, 698, 226, chips[i].first, 34, ink);
    }
    return;
  }
  // ---- MASTER: result, target, character, stages, MASTER
  if (e.page == Page::StudioMaster) {
    if (!s.planReady) {
      if (s.profiling) bigProgress(260, s.profileProgress);
      else centre(0, 360, 1024, s.profileError.empty() ? "PREPARING" : s.profileError, 48, s.profileError.empty() ? dim : warn);
      return;
    }
    const auto &p = s.plan;
    if (s.busy) { bigProgress(240, s.busyProgress); return; }
    char b[48];
    // The number at the top: what the current settings reach. Gold when that master is
    // rendered (what Play plays); dim while the settings on screen are not rendered yet.
    bool stale = s.latestMaster.empty() || masterSignature(p) != s.masterSignature;
    std::snprintf(b, sizeof b, "%.1f", stale ? masterReach(p, p.target) : s.masterLoudness);
    text(40, 182, 330, b, 96, stale ? 0x6e6656 : accent);
    text(44, 306, 200, "LUFS", 28, dim);
    if (!stale) {
      bool playing = e.studioPlaying;
      tile(560, 196, 200, 100, "RAW", playing && !s.abMaster, false, 40);
      tile(780, 196, 200, 100, "MASTER", playing && s.abMaster, false, 36);
    }
    // target tiles, each with the loudness it reaches
    static const char *targets[] = {"AUTO", "STREAM", "LOUD"};
    for (int t = 0; t < 3; t++) {
      int x = 24 + t * 330, y = 340; bool on = p.target == t;
      box(x, y, 316, 104, on ? accent : panel);
      if (s.masterField == 0 && on) frame(x - 5, y - 5, 326, 114, 4, bright);
      centre(x, y + 12, 316, targets[t], 34, on ? ink : bright);
      std::snprintf(b, sizeof b, "%.1f", masterReach(p, t));
      centre(x, y + 58, 316, b, 30, on ? ink : dim);
    }
    // character: WARM ... BRIGHT
    {
      int y = 474; bool sel = s.masterField == 1;
      text(24, y + 8, 160, "WARM", 30, p.character < 0 ? accent : dim);
      text(860, y + 8, 160, "BRIGHT", 30, p.character > 0 ? accent : dim);
      box(190, y + 22, 650, 10, line); box(512, y + 10, 4, 34, dim);
      int kx = 190 + int((p.character + 2) / 4 * 650);
      box(kx - 18, y + 4, 36, 46, sel ? bright : accent);
      if (sel) frame(180, y - 6, 670, 66, 3, bright);
    }
    // stages: ten chips, lit when on
    for (int st = 0; st < MasterStages; st++) {
      int cx = 24 + (st % 5) * 198, cy = 556 + (st / 5) * 64;
      bool on = p.on[size_t(st)], focus = s.masterField == 2 && s.masterChip == st;
      box(cx, cy, 186, 54, on ? 0x4a3c1c : panel);
      if (on) box(cx, cy, 8, 54, accent);
      if (focus) frame(cx - 4, cy - 4, 194, 62, 4, bright);
      centre(cx + 8, cy + 11, 178, stageShort(st), 28, on ? bright : 0x5a5446);
    }
    // source (with a remix) and MASTER
    bool remix = !s.latestRemix.empty();
    int by = 698;
    if (remix) {
      tile(24, by, 150, 64, "MIX", p.source == 0, s.masterField == 3 && p.source == 0, 30);
      tile(184, by, 150, 64, "REMIX", p.source == 1, s.masterField == 3 && p.source == 1, 30);
    }
    int bx = remix ? 354 : 24, bw = 1000 - bx;
    box(bx, by, bw, 64, s.masterField == 4 ? accent : 0x3a3020);
    if (s.masterField == 4) frame(bx - 5, by - 5, bw + 10, 74, 4, bright);
    centre(bx, by + 10, bw, "MASTER", 42, s.masterField == 4 ? ink : accent);
    return;
  }
  // ---- MIX: a channel strip per stem
  if (e.page == Page::StudioMix) {
    int n = int(s.stemMix.size());
    if (!n) { centre(0, 360, 1024, "NO STEMS", 64, 0x5a5446); return; }
    if (s.busy) { bigProgress(240, s.busyProgress); return; }
    int gap = 12, width = std::max(64, (976 - gap * (n - 1)) / n);
    for (int i = 0; i < n; i++) {
      const auto &st = s.stemMix[size_t(i)]; int x = 24 + i * (width + gap); bool sel = s.stem == i;
      // a colour per stem: the Tracker's track colour where the stem is a track
      int track = -1; if (st.name.rfind("TRACK ", 0) == 0) track = std::atoi(st.name.c_str() + 6) - 1;
      uint32_t col = track >= 0 ? trackColor(track) : (i % 2 ? 0x73b5ff : accent);
      box(x, 190, width, 560, sel ? 0x262116 : panel);
      box(x, 190, width, 58, col);
      std::string label = track >= 0 ? std::to_string(track + 1) : st.name;
      centre(x, 200, width, label, 38, ink);
      if (sel) frame(x - 4, 186, width + 8, 568, 4, s.mixEdit ? accent : bright);
      // fader: -48 .. +12 dB, unity marked
      int fy = 280, fh = 330, cxm = x + width / 2;
      auto yOfDb = [&](float d) { return fy + int((12 - std::clamp(d, -48.f, 12.f)) / 60 * fh); };
      box(cxm - 4, fy, 8, fh, line); box(cxm - 16, yOfDb(0) - 1, 32, 3, dim);
      bool editVol = sel && s.mixEdit && s.mixRow == 0, focusVol = sel && s.mixRow == 0;
      int ky = yOfDb(st.volOn ? st.vol : 0);
      box(cxm - std::min(40, width / 2 - 8), ky - 14, 2 * std::min(40, width / 2 - 8), 28, editVol ? accent : st.volOn ? bright : 0x6e6656);
      if (focusVol && !s.mixEdit) frame(cxm - std::min(44, width / 2 - 4), ky - 18, 2 * std::min(44, width / 2 - 4), 36, 3, bright);
      char b[16];
      if (st.volOn) std::snprintf(b, sizeof b, "%+.1f", st.vol); else std::snprintf(b, sizeof b, "0");
      centre(x, 622, width, b, 32, st.volOn ? accent : dim);
      // pan: a bar with its knob
      bool editPan = sel && s.mixEdit && s.mixRow == 1, focusPan = sel && s.mixRow == 1;
      int py = 680, pw = width - 24, px = x + 12;
      box(px, py + 14, pw, 8, line); box(px + pw / 2 - 1, py + 4, 3, 28, dim);
      int kx = px + int((st.panOn ? st.pan + 1 : 1) / 2 * pw);
      box(kx - 10, py, 20, 36, editPan ? accent : st.panOn ? bright : 0x6e6656);
      if (focusPan && !s.mixEdit) frame(px - 6, py - 6, pw + 12, 48, 3, bright);
    }
    return;
  }
  // ---- EXPORT: what, format, go
  if (e.page == Page::StudioExport) {
    if (s.busy) { bigProgress(240, s.busyProgress); return; }
    static const char *what[] = {"MASTER", "MIX", "REMIX", "STEMS"};
    for (int k = 0; k < 4; k++) tile(24 + k * 248, 220, 232, 110, what[k], s.exportWhat == k, s.exportField == 0 && s.exportWhat == k, 38);
    tile(24, 380, 482, 110, "24-BIT", s.exportBits == 24, s.exportField == 1 && s.exportBits == 24, 44);
    tile(518, 380, 482, 110, "16-BIT", s.exportBits == 16, s.exportField == 1 && s.exportBits == 16, 44);
    box(24, 560, 976, 140, s.exportField == 2 ? accent : 0x3a3020);
    if (s.exportField == 2) frame(19, 555, 986, 150, 4, bright);
    centre(24, 594, 976, "EXPORT", 64, s.exportField == 2 ? ink : accent);
    return;
  }
  // ---- TAKES
  if (s.drive) { centre(0, 330, 1024, "CARD ON COMPUTER", 60, accent); return; }
  if (!s.cardReady) { centre(0, 330, 1024, s.storage.empty() ? "CHECKING CARD" : s.storage, 52, warn); return; }
  if (s.takes.empty()) { centre(0, 360, 1024, "NO TAKES", 72, 0x5a5446); return; }
  constexpr int Rows = 5;
  int count = int(s.takes.size()), sel = std::clamp(s.take, 0, count - 1);
  int first = std::clamp(sel - Rows / 2, 0, std::max(0, count - Rows));
  for (int r = 0; r < Rows && first + r < count; r++) {
    const auto &t = s.takes[size_t(first + r)]; int y = 196 + r * 100; bool selected = first + r == sel;
    box(24, y, 976, 88, selected ? accent : panel);
    uint32_t main = selected ? ink : bright, side = selected ? 0x3a2f12 : dim;
    std::string num = t.name.size() > 5 ? t.name.substr(5) : t.name;
    text(44, y + 18, 150, num, 50, main);
    if (t.damaged) { text(220, y + 24, 760, "DAMAGED", 40, selected ? ink : bad); continue; }
    text(220, y + 24, 300, t.source, 34, side);
    text(560, y + 20, 220, clock(double(t.frames) / 44100), 46, main);
    if (t.stems) text(800, y + 24, 180, "+" + std::to_string(t.stems), 40, selected ? ink : accent);
    if (t.dropped) box(970, y + 10, 16, 68, warn);
  }
  if (e.studioPlaying) {
    double len = std::max(0.001, e.studioLength);
    box(24, 708, 976, 22, line); box(24, 708, int(976 * std::clamp(e.studioPosition / len, 0.0, 1.0)), 22, accent);
  }
}
// The recorder's state over any appliance page: a red frame round the screen (dim while
// armed, solid while a take runs) and a small pill at the bottom centre, a place every
// appliance leaves free, with ARMED, REC and the take's time, or TAIL.
void drawRecordBadge(Canvas &c, const Editor &e) {
  if (e.recordState <= 0 && !e.recordFailed) return;
  float k = c.w / 1024.f; auto X = [&](int n) { return int(n * k); };
  constexpr uint32_t red = 0xff3b3b, dark = 0x5a1414;
  bool solid = e.recordState == 2 || e.recordFailed;
  uint32_t frame = solid ? red : dark;
  int t = std::max(2, X(5));
  c.rect(0, 0, c.w, t, frame); c.rect(0, c.h - t, c.w, t, frame); c.rect(0, 0, t, c.h, frame); c.rect(c.w - t, 0, t, c.h, frame);
  std::string label = e.recordFailed ? "REC FAILED" : e.recordState == 1 ? "ARMED" : e.recordState == 3 ? "TAIL " + clock(e.recordSeconds) : "REC " + clock(e.recordSeconds);
  if (e.recordDropout && !e.recordFailed) label += " !";
  int w = 210, h = 34, x = (1024 - w) / 2, y = 768 - h - 2;
  c.rect(X(x - 2), X(y - 2), X(w + 4), X(h + 4), 0x000000);
  c.rect(X(x), X(y), X(w), X(h), solid ? red : 0x2a0e0e);
  c.rect(X(x + 12), X(y + 10), X(14), X(14), solid ? 0xffffff : red);
  c.textFit(X(x + 36), X(y + 5), X(w - 44), label, X(24), solid ? 0xffffff : 0xffd0d0);
}
} // namespace amalthea
