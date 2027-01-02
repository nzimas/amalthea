// SPDX-License-Identifier: GPL-3.0-or-later
// SEANCE's screen (docs/SEANCE.md). The piece from left to right: a section a slope, as wide as it is long, as high as it is loud, as pale as
// it is near its source, each starting from where the last one ended; a stroke between two of them; a light where it is now. Below, what is heard, and the voices that make it.
#include "core.hpp"
#include "kept_canvas.hpp"
#include "seance.hpp"
#include "smooth.hpp"
#include "ui.hpp"
#include "vault_ui.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <vector>
namespace amalthea {
using namespace vault_look;
namespace {
constexpr uint32_t Veil = SeanceAccent, Deep = 0x4a3a78;
std::string clock(float s) { const int t = std::max(0, int(s)); return std::to_string(t / 60) + (t % 60 < 10 ? ":0" : ":") + std::to_string(t % 60); }
uint32_t toneOf(const SeanceSection &s) { return blend(Veil, Deep, std::clamp((s.near + s.far) * .5f, 0.f, 1.f)); }
float tall(float db) { return std::clamp((db + 18) / 21, .06f, 1.f); }
// the slopes of a plan in a box; on: the section chosen (-1: none)
void slopes(Canvas &c, const SeancePlan &p, const SeanceSteer &q, float x, float y, float w, float h, int on, int playing, float along, bool names, bool lit = true) {   // lit: not while it waits for its sounds
  float total = 0; for (const auto &s : p.sections) total += seanceSeconds(s, q); if (total <= 0) return; const float gap = names ? 3 : 1; float at = x; const float room = w - gap * float(p.sections.size() - 1);
  for (int k = 0; k < int(p.sections.size()); ++k) {
    const auto &s = p.sections[size_t(k)]; const float wide = room * seanceSeconds(s, q) / total, from = tall(k ? p.sections[size_t(k - 1)].to : s.from) * h, a = tall(s.from + (s.to - s.from) * .35f) * h, b = tall(s.to) * h; const bool here = k == playing, chosen = k == on; const uint32_t col = dimmed(toneOf(s), (here ? 1.f : chosen ? .8f : .5f) * (lit ? 1.f : .3f));
    smoothShape(c, {{at, y + h}, {at, y + h - from}, {at + wide * .35f, y + h - a}, {at + wide, y + h - b}, {at + wide, y + h}}, col); if (here && along >= 0) { const float px = at + wide * std::clamp(along, 0.f, 1.f); smoothLine(c, px, y - 14, px, y + h + 6, 5, Bone); smoothDisc(c, px, y - 14, 10, Bone); }
    if (names) { if (chosen) smoothBox(c, at, y + h + 12, wide, 8, 4, Bone); if (s.join == KjStrike) smoothDisc(c, at + wide + gap / 2, y + h - std::max(a, b) - 14, 7, Veil); }
    at += wide + gap;
  }
}
// From PLAY to the first sound: a cell a recording, and a light going along them while the engines are built
void drawWaiting(Canvas &c, const SeanceState &g, float y, float h) {
  const auto &v = g.view; smoothBox(c, 24, y, 976, h, 6, Well); const int n = std::clamp(v.toLoad, 1, 48); const float w = 952.f / float(n), sweep = std::fmod(v.waited * .8f, 1.3f) * float(n);
  for (int k = 0; k < n; ++k) { const bool in = v.stage != SgSounds || k < v.loaded; const float near_ = v.stage == SgSounds ? (k == v.loaded ? .5f + .5f * std::sin(v.waited * 7) : 0) : std::max(0.f, 1 - std::fabs(float(k) - sweep) * 8 / float(n)); smoothBox(c, 36 + float(k) * w, y + 14, std::max(4.f, w - 6), h - 28, 4, in ? blend(Deep, Veil, near_) : blend(Panel, Deep, near_)); }
}
// What can be drawn of a title or a name: capitals without accents
std::string drawable(const std::string &s) {
  static const char *const plain = "AAAAAAACEEEEIIIIDNOOOOOXOUUUUYTSAAAAAAACEEEEIIIIDNOOOOO/OUUUUYTY"; std::string o; for (size_t i = 0; i < s.size(); ++i) { const unsigned char a = static_cast<unsigned char>(s[i]); if (a < 128) { o += a >= 'a' && a <= 'z' ? char(a - 32) : char(a); continue; } if (a == 0xc3 && i + 1 < s.size()) { const unsigned char b = static_cast<unsigned char>(s[i + 1]); if (b >= 0x80 && b < 0xc0) o += plain[b - 0x80]; } while (i + 1 < s.size() && (static_cast<unsigned char>(s[i + 1]) & 0xc0) == 0x80) ++i; }
  int letters = 0; for (char a : o) letters += (a >= 'A' && a <= 'Z') || (a >= '0' && a <= '9'); return letters > 1 ? o : std::string(); }
// A found piece was asked for before there were sounds for it: a cell a form, lit where it can be made; what is being fetched, or why nothing is
void drawCollecting(Canvas &c, const SeanceState &g, float y) {
  const auto &v = g.collecting; constexpr int n = KfLastFound - KfFound + 1; smoothBox(c, 24, y, 976, 116, 6, Well); const float w = 952.f / float(n); for (int k = 0; k < n; ++k) { const float x = 36 + float(k) * w; smoothBox(c, x, y + 12, w - 6, 40, 4, k < v.forms ? Veil : Panel); if (k == v.forms && v.busy) smoothBox(c, x, y + 12, std::max(5.f, (w - 6) * std::clamp(v.done, 0.f, 1.f)), 40, 4, Deep); }
  text(c, 36, y + 98, 720, v.why ? v.why : v.busy ? std::string("COLLECTING  ") + v.what : std::string("COLLECTING"), 38, v.why ? Bone : Pale); ending(c, 988, y + 98, 200, std::to_string(v.forms) + " / " + std::to_string(n), 38, Bone); }
// Top right: its instruments; and by turns what was found for it, with who made it. What is missing comes before all
void drawOf(Canvas &c, const SeanceState &g) {
  const auto &p = g.plan; const std::string sets = seanceFormUses(p.form, SnSounds1) ? seanceSetNames(p, "  ") : std::string(); if (p.found.empty()) { ending(c, 1000, 64, 630, sets, 48, Bone); return; }
  auto two = [&](const std::string &a, const std::string &b, uint32_t first) { ending(c, 1000, 48, 630, a, 36, first); ending(c, 1000, 82, 630, b, 28, Ash); };
  if (const auto gone = seanceFoundMissing(p); !gone.empty()) { const auto t = drawable(gone[0]); two("MISSING", (t.empty() ? std::string("FOUND SOUND") : t) + (gone.size() > 1 ? "  + " + std::to_string(gone.size() - 1) : ""), 0xff8a6a); return; }
  const size_t all = p.found.size() + (sets.empty() ? 0 : 1); const size_t k = (size_t(g.playing ? std::max(0.f, g.view.at) / 6 : 0) + (seanceFoundForm(p.form) || sets.empty() ? 0 : p.found.size())) % all; if (k >= p.found.size()) { ending(c, 1000, 64, 630, sets, 48, Bone); return; }
  const auto &f = p.found[k]; const auto t = drawable(f.title); two(t.empty() ? f.slot : t, drawable(f.who), Bone); }
void drawPiece(Canvas &c, const SeanceState &g) {
  const auto &p = g.plan; const auto &v = g.view; const int k = std::clamp(g.section, 0, std::max(0, int(p.sections.size()) - 1)), now = std::clamp(v.section, 0, std::max(0, int(p.sections.size()) - 1));
  text(c, 24, 66, 330, seanceFormName(p.form), 54, Veil); drawOf(c, g); if (v.engine && v.sounds && g.playing) { const std::string by = v.engine; const float size = fitted(by, 32, 260); smoothText(c, 24, 116, by, size, Ash); const float x = 24 + smoothWidth(by, size) + 22; if (by != v.sounds) text(c, x, 116, 754 - x, v.sounds, 32, Bone); }   // (an engine that is heard now, and its recipe)
  else { std::string e; std::vector<std::string> had; for (const auto *from : {&p.engines, &p.voices}) for (const auto &q : *from) { const auto n = seanceEngineName(q); if (had.size() < 4 && std::find(had.begin(), had.end(), n) == had.end()) { had.push_back(n); e += (e.empty() ? "" : "  ") + n; } } text(c, 24, 116, 730, e, 32, Ash); }
  ending(c, 1000, 116, 230, p.form >= SeanceWrittenForms ? seanceFormKindName(seanceFormKind(p.form)) : seanceMannerName(p.manner), 32, Pale);
  float total = 0, gone = 0; for (int i = 0; i < int(p.sections.size()); ++i) { const float s = seanceSeconds(p.sections[size_t(i)], g.steer); if (i < now) gone += s; total += s; }
  const bool waits = v.waiting && v.waited > .35f; const char *const chip = v.keeping == 1 ? "WILL SAVE" : v.keeping == 2 ? "SAVED" : nullptr;
  slopes(c, p, g.steer, 24, 160, 976, 312, k, g.playing ? now : -1, g.playing ? v.at / std::max(1.f, seanceSeconds(p.sections[size_t(now)], g.steer)) : -1, true, !waits);
  if (!p.sections.empty()) { text(c, 24, 548, waits ? 280 : 390, seancePartName(p.sections[size_t(k)].part), 44, Bone); ending(c, 1000, 548, 470, g.playing ? clock(gone + v.at) + " / " + clock(total) : clock(total), 44, g.playing ? Bone : Ash); if (waits) {   // what it is at, filling up
      const float full = v.stage == SgSounds && v.toLoad > 0 ? std::clamp(float(v.loaded) / float(v.toLoad), 0.f, 1.f) : 0; smoothBox(c, 322, 508, 380, 52, 6, Line); if (full > 0) smoothBox(c, 322, 508, std::max(12.f, 380 * full), 52, 6, Deep);
      centre(c, 512, 546, 360, v.stage == SgEngines ? "ENGINES" : v.stage == SgSounds && v.toLoad > 0 ? "SOUNDS  " + std::to_string(v.loaded) + " / " + std::to_string(v.toLoad) : "SOUNDS", 34, Bone); }
    else if (chip) { smoothBox(c, 432, 508, 160, 52, 6, Veil); centre(c, 512, 546, 146, chip, 34, Ink); } }
  if (waits) drawWaiting(c, g, 574, 116); else if (g.foundAsked) drawCollecting(c, g, 574);
  else for (int i = 0; i < 96; ++i) { const float a = std::max(2.f, std::min(1.f, v.wave[size_t(i)]) * 48); smoothBox(c, 26 + float(i) * 10.2f, 630 - a, 7, a * 2, 3, blend(Deep, Veil, float(i) / 95)); }
  for (int i = 0; i < 6; ++i) { const float x = 24 + float(i) * 164.f; const char *say = v.say[size_t(i)]; const float m = std::min(1.f, v.meter[size_t(i)] * 2.5f); smoothBox(c, x, 702, 156, 60, 6, say ? blend(Panel, Deep, std::sqrt(m)) : Well); if (say) centre(c, x + 78, 743, 140, say, 27, Bone); }
}
void drawSettings(Canvas &c, const Editor &e) {
  const auto &g = *e.seance; const bool seated = e.parliamentMode; static const char *const titles[] = {"PIECE", "SOUNDS", "PLAY", "FX", "SPEAKERS"}; for (int t = 0; t < seanceTabs(seated); ++t) { const float x = 24 + float(t) * 196.5f; smoothBox(c, x, 34, 190, 56, 6, t == g.settingsTab ? Veil : Panel); centre(c, x + 95, 73, 174, titles[t], 32, t == g.settingsTab ? Ink : Ash); }
  if (g.settingsTab == StSpeakers) {   // where each part goes, then the outputs
    const uint16_t present = e.speakerMap.present; const int parts = seanceSpeakerParts(g, present);
    if (parts) { const bool on = g.speakersField == 0; smoothBox(c, 24, 100, 150, 84, 6, g.dealt ? on ? Veil : dimmed(Veil, .75f) : on ? Lit : Panel); centre(c, 99, 153, 130, "AUTO", 38, g.dealt ? Ink : on ? Bone : Ash); if (on) smoothFrame(c, 24, 100, 150, 84, 6, 4, g.dealt ? Bone : Veil); }
    for (int k = 0; parts && k < SeanceOuts; ++k) { const float x = 182 + float(k) * 206.f, w = 200; const bool on = k + 1 == g.speakersField && k + 1 < parts, there = k + 1 < parts; if (!there) continue; smoothBox(c, x, 100, w, 84, 6, on ? Lit : Panel);
      if (g.dealt) {   // a light a place it comes out of: SOUNDS has more than one when there are more places than parts
        const auto lanes = seanceLaneOuts(g, present); uint32_t in = 0; for (int q = 0; q < SeanceLanes; ++q) if (q == k || (!k && q >= parts - 1)) in |= 1u << lanes[size_t(q)]; std::vector<int> v; for (int o : seancePlaces(present)) if (in >> o & 1) v.push_back(o); centre(c, x + w / 2, 127, w - 16, k ? seanceEngineName(g.plan.engines[size_t(k - 1)]) : "SOUNDS", 25, on ? Veil : Ash);
        const float each = (w - 20 + 4) / float(std::max<size_t>(1, v.size())); for (size_t q = 0; q < v.size(); ++q) { smoothBox(c, x + 10 + each * float(q), 136, each - 4, 40, 5, speakerChannelColour(trackOutLeft(v[q]) + 1)); if (v.size() < 4) centre(c, x + 10 + each * float(q) + (each - 4) / 2, 168, each - 8, trackOutName(v[q]), v.size() < 3 ? 32 : 26, Ink); } if (on) smoothFrame(c, x, 100, w, 84, 6, 4, Veil); continue; }
      const int o = g.out[size_t(k)]; const bool heard = trackOutHeard(o, e.speakerMap.present) == o; centre(c, x + w / 2, 127, w - 16, k ? seanceEngineName(g.plan.engines[size_t(k - 1)]) : "SOUNDS", 25, on ? Veil : Ash); smoothBox(c, x + 10, 136, w - 20, 40, 5, heard ? speakerChannelColour(trackOutLeft(o) + 1) : Line); centre(c, x + w / 2, 168, w - 30, trackOutName(o), 34, heard ? Ink : Ash); if (on) smoothFrame(c, x, 100, w, 84, 6, 4, Veil); }
    float meters[SpeakerOutputs]; for (int k = 0; k < SpeakerOutputs; ++k) meters[k] = speakerMeters()[size_t(k)].load(std::memory_order_relaxed); drawSpeakersTab(c, e.speakerMap, g.speakersField - parts, Veil, meters, parts ? 192 : 104, true, e.speakerMap.bluetooth); return; }
  if (g.settingsTab == StFx) {   // REVERB over DELAY, the COMPRESSOR beside them, and whether files have them
    const auto shown = seanceRows(g, StFx, seated); auto right = [](int f) { return f >= SnFx + 10; }; int left = 0, other = 0; for (int f : shown) ++(right(f) ? other : left); const float step = std::clamp(640.f / float(std::max({left, other, 1})), 64.f, 106.f), h = step - 6; float at[2] = {106, 106};
    for (size_t k = 0; k < shown.size(); ++k) { const int f = shown[k]; const bool r = right(f), on = int(k) == std::min(g.settingsField, int(shown.size()) - 1), head = f == SnFx || f == SnFx + 6 || f == SnFx + 10 || f == SnInFile; const float x = r ? 516 : 24, w = 484, y = at[r], bar = seanceFieldBar(g, f), base = y + h / 2 + (bar >= 0 ? 6 : 11) + (h - 58) * .06f, size = 28 + (h - 58) * .2f; at[r] += step; smoothBox(c, x, y, w, h, 5, on ? Lit : Panel); if (bar >= 0) smoothBox(c, x + 14, y + h - 10, std::max(5.f, (w - 28) * std::min(1.f, bar)), 5, 2, on ? Veil : dimmed(Veil, .45f)); if (on) smoothFrame(c, x, y, w, h, 5, 4, Veil);
      text(c, x + 16, base, 250, seanceFieldName(f), size + (head ? 4 : 0), on ? Veil : head ? Bone : Ash); ending(c, x + w - 16, base, 200, seanceFieldText(g, f), size + 4, on ? Bone : Pale); }
    return;
  }
  const auto fields = seanceRows(g, g.settingsTab, seated); const int rows = std::max(1, int(fields.size())); const float step = std::min(106.f, 644.f / float(rows)), high = step - 8, mid = high / 2;   // (as many as there are fill the page)
  for (int k = 0; k < int(fields.size()); ++k) { const int f = fields[size_t(k)]; const bool on = k == std::min(g.settingsField, rows - 1); const float y = 112 + float(k) * step, bar = seanceFieldBar(g, f), under = y + high - (high < 90 ? 15 : 22), base = y + mid + (bar >= 0 ? high < 90 ? 9 : 7 : 15); smoothBox(c, 24, y, 976, high, 6, on ? Lit : Panel); if (on) smoothFrame(c, 24, y, 976, high, 6, 4, Veil); text(c, 50, base, 380, seanceFieldName(f), 40, on ? Veil : Ash); ending(c, 974, base + 2, 540, seanceFieldText(g, f), high < 90 ? 44 : 48, on ? Bone : Pale); if (bar >= 0) { smoothBox(c, 50, under, 924, 10, 4, Line); smoothBox(c, 50, under, std::max(10.f, 924 * std::min(1.f, bar)), 10, 4, on ? Veil : dimmed(Veil, .5f)); } }
}
void drawBank(Canvas &c, const SeanceState &g, bool snaps) {
  text(c, 24, 64, 600, snaps ? "SNAPSHOTS" : "SESSIONS", 46, Veil); const int active = snaps ? g.activeSnap : g.activeSession; if (active >= 0) ending(c, snaps ? 1000 : 850, 64, 240, std::to_string(active + 1), 46, Bone);
  if (!snaps) { smoothBox(c, 885, 18, 115, 72, 6, g.sessionNew ? dimmed(Veil, .35f) : Panel); smoothLine(c, 924, 54, 960, 54, 6, g.sessionNew ? Bone : Veil); smoothLine(c, 942, 36, 942, 72, 6, g.sessionNew ? Bone : Veil); if (g.sessionNew) smoothFrame(c, 885, 18, 115, 72, 6, 4, Veil); }
  for (int k = 0; k < 64; ++k) {
    const float x = 24 + float(k % 8) * 123, y = 106 + float(k / 8) * 82, w = 115, h = 74; const bool on = k == (snaps ? g.snapSlot : g.sessionSlot) && !(g.sessionNew && !snaps), full = snaps ? bool(g.snap[size_t(k)]) : g.sessionState[size_t(k)] == 1, map = snaps && full;
    smoothBox(c, x, y, w, h, 6, full ? k == active || !snaps ? dimmed(Veil, .3f) : Panel : Well); if (map) slopes(c, g.snap[size_t(k)]->plan, g.snap[size_t(k)]->steer, x + 8, y + 38, w - 16, 28, -1, g.snap[size_t(k)]->section, -1, false); if (on) smoothFrame(c, x, y, w, h, 6, 4, Veil); centre(c, x + w / 2, map ? y + 30 : y + h / 2 + 11, 60, std::to_string(k + 1), map ? 27 : 32, on ? Bone : full ? 0xd8dcdf : 0x3a4048);
  }
}
}
void drawSeanceUI(Canvas &screen, const Editor &e) {
  if (!e.seance) { screen.rect(0, 0, screen.w, screen.h, Ink); return; } static KeptCanvas sheet; const bool same = screen.w == Wide && screen.h == High; Canvas &own = same ? sheet.c : sheet.sized(Wide, High); Canvas &c = same ? screen : own; const auto &g = *e.seance; c.rect(0, 0, Wide, High, 0x050608);
  if (e.page == Page::SeanceSettings) drawSettings(c, e); else if (e.page == Page::SeanceSnapshots || e.page == Page::SeanceSessions) drawBank(c, g, e.page == Page::SeanceSnapshots); else drawPiece(c, g);
  if (!e.notice.empty() && e.page != Page::SeanceSettings) { const bool detail = e.noticeDetailSerial == e.noticeSerial && !e.noticeDetail.empty(); const float h = detail ? 170 : 108, y = High - h - 14; smoothBox(c, 24, y, 976, h, 10, 0x0b0d10); smoothFrame(c, 24, y, 976, h, 10, 4, Veil); if (detail) { centre(c, 512, y + 56, 930, e.notice, 34, Ash); centre(c, 512, y + h - 34, 930, e.noticeDetail, 66, Bone); } else centre(c, 512, y + h / 2 + 18, 930, e.notice, 52, Bone); }
  if (!same) for (int y = 0; y < screen.h; ++y) for (int x = 0; x < screen.w; ++x) screen.pixels[size_t(y) * size_t(screen.w) + size_t(x)] = own.pixels[size_t(y * High / screen.h) * Wide + size_t(x * Wide / screen.w)];
}
// its mark: hands' worth of lights around a table, one of them lit from elsewhere
void drawSeanceMark(Canvas &c, int x, int y, int size, uint32_t accent) {
  const float s = float(size), cx = float(x) + s * .5f, cy = float(y) + s * .52f; smoothRing(c, cx, cy, s * .24f, std::max(2.f, s * .035f), dimmed(accent, .55f)); for (int k = 0; k < 7; ++k) { const float a = -Pi / 2 + float(k) * 2 * Pi / 7; smoothDisc(c, cx + std::cos(a) * s * .38f, cy + std::sin(a) * s * .38f, s * (k ? .042f : .075f), k ? dimmed(accent, .75f) : 0xffffff); } smoothDisc(c, cx, cy, s * .07f, accent);
}
} // namespace amalthea
