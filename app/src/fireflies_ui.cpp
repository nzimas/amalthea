// SPDX-License-Identifier: GPL-3.0-or-later
// FIREFLIES' screen (docs/FIREFLIES.md). The ring: every pulse a light going round, brighter as it strikes; a thread between two
// that hear each other, brighter the more they are pulled and agree. In the middle a flower: a petal for each partial of the
// last strike, so a full sound looks full and a hollow one hollow; and the control being moved. Two that make a third sound are joined by a flash. Above, what the hands hold; below, the pulses, the chosen one lit.
#include "core.hpp"
#include "kept_canvas.hpp"
#include "fireflies.hpp"
#include "fireflies_group.hpp"
#include "fireflies_sound.hpp"
#include "habits.hpp"
#include "parliament.hpp"
#include "smooth.hpp"
#include "ui.hpp"
#include "vault_ui.hpp"
#include <chrono>
#include <cmath>
namespace amalthea {
using namespace vault_look;
uint32_t firefliesLight(int b) { static const uint32_t c[FirefliesMost] = {0xffb347, 0x6fd3ff, 0xff6f61, 0xa6e36a, 0xc79bff, 0xffe066, 0x4fe0b8, 0xff9ad1}; return c[b & 7]; }
namespace {
constexpr uint32_t Amber = FirefliesAccent, Push = 0x5fa8ff;   // (pulled amber, pushed blue)
constexpr float Tau = 6.2831853f;
struct { uint32_t operator[](int b) const { return firefliesLight(b); } uint32_t operator[](size_t b) const { return firefliesLight(int(b)); } } constexpr Lights;
double clockNow() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
std::string percent(float v) { return std::to_string(int(std::lround(v * 100))) + "%"; }
std::string panText(float v) { const int q = int(std::lround(v * 100)); return q == 0 ? "CENTRE" : (q < 0 ? "L " : "R ") + std::to_string(std::abs(q)); }
std::string pullText(float v) { const int q = int(std::lround(v * 100)); return q == 0 ? "FREE" : std::to_string(std::abs(q)) + "%"; }

// Where every light is now: the audio's last word, carried on at each one's own speed between two reports.
void follow(FirefliesState &g, double now) {
  auto &s = g.seen; const float dt = s.at > 0 ? float(std::clamp(now - s.at, 0., .2)) : 0; s.at = now; const bool news = g.view.serial != s.serial; s.serial = g.view.serial;
  for (int b = 0; b < FirefliesMost; ++b) {
    const size_t k = size_t(b); s.rate[k] = g.view.rate[k]; if (g.playing) s.phase[k] += s.rate[k] * dt;
    if (news) { float off = g.view.phase[k] - s.phase[k]; off -= std::round(off); s.phase[k] += std::fabs(off) > .12f ? off : off * .35f; }
    s.phase[k] -= std::floor(s.phase[k]); s.light[k] = std::max(0.f, s.light[k] - dt * 3.2f); if (g.view.hits[k] != s.hits[k]) { s.hits[k] = g.view.hits[k]; s.light[k] = 1; }
  }
  const int late = [&] { int b = 0; for (int k = 1; k < g.patch.bodies; ++k) if (s.light[size_t(k)] > s.light[size_t(b)]) b = k; return b; }();
  for (int b = 0; b < FirefliesMost; ++b) { const size_t k = size_t(b); s.took[k] += ((g.view.from[k] >= 0 ? g.view.took[k] : 0) - s.took[k]) * std::min(1.f, dt * 5); } if (g.view.hits[size_t(late)]) for (int m = 0; m < 16; ++m) s.petal[0][size_t(m)] += (g.view.petal[size_t(late ? late : g.patch.bodies > 1 ? 1 : 0)][size_t(m)] - s.petal[0][size_t(m)]) * std::min(1.f, dt * 12);   // (pulse 1 is the anchor: its own petals say less)
  s.born = std::max(0.f, s.born - dt * 1.8f); if (g.view.thirds != s.thirds) { s.thirds = g.view.thirds; s.born = 1; }
  s.whole += (g.view.whole - s.whole) * std::min(1.f, dt * 7);
}
void glow(Canvas &c, float x, float y, float r, uint32_t col, float strength) { for (int k = 5; k >= 1; --k) { const float t = 1 - float(k) / 6; smoothDisc(c, x, y, r + float(k) * r * .2f, blend(0x050608, col, strength * .42f * t * t)); } }
std::string keyName(int root) { auto n = noteName(60 + root).substr(0, 2); if (n[1] == '-') n.pop_back(); return n; }
// two camps' or a tone's picture: a slider with a middle or without
void slider(Canvas &c, float x, float y, float w, float v, bool middle, uint32_t col) {
  smoothBox(c, x, y, w, 12, 6, Line); const float from = middle ? x + w / 2 : x, to = middle ? x + w / 2 + v * w / 2 : x + v * w; if (std::fabs(to - from) > 3) smoothBox(c, std::min(from, to), y, std::fabs(to - from), 12, 6, col); if (middle) c.rect(int(x + w / 2) - 1, int(y) - 5, 3, 22, Ash); smoothDisc(c, to, y + 6, 11, Bone);
}
// A petal for each partial, the first at the top
void flower(Canvas &c, float cx, float cy, const std::array<float, 16> &p, uint32_t col, float lit, float size) {
  for (int m = 15; m >= 0; --m) { const float v = std::clamp(p[size_t(m)], 0.f, 1.f); if (v < .015f) continue; const float a = Tau * float(m) / 16, x = std::sin(a), y = -std::cos(a), from = 34, to = from + 12 + size * std::sqrt(v), w = 5 + 9 * v; const uint32_t q = blend(dimmed(col, .3f), blend(col, 0xffffff, .35f * lit), .25f + .75f * v);
    smoothShape(c, {{cx + x * from, cy + y * from}, {cx + x * (from + to) * .55f + y * w, cy + y * (from + to) * .55f - x * w}, {cx + x * to, cy + y * to}, {cx + x * (from + to) * .55f - y * w, cy + y * (from + to) * .55f + x * w}}, q); }
}
void drawRing(Canvas &c, const Editor &e, FirefliesState &g) {
  const double now = clockNow(); follow(g, now); const auto &p = g.patch; auto &s = g.seen;
  const float cx = 512, cy = 368, R = 262; const float pull = g.playing ? g.view.pull : p.pull; const uint32_t kind = pull < 0 ? Push : Amber; const float strong = std::min(1.f, std::fabs(pull));
  // Lights at one place would hide each other: they stand in a line from the ring towards the middle, so a group in step is a hand
  std::array<float, FirefliesMost> x{}, y{}; const float step = std::min(46.f, 150 / float(std::max(1, p.bodies - 1)));
  for (int b = 0; b < p.bodies; ++b) { float in = 0; for (int a = 0; a < b; ++a) { float d = s.phase[size_t(a)] - s.phase[size_t(b)]; d = std::fabs(d - std::round(d)); in += std::clamp(1.4f - d / .035f, 0.f, 1.f); } const float a = s.phase[size_t(b)] * Tau, q = R - in * step; x[size_t(b)] = cx + std::sin(a) * q; y[size_t(b)] = cy - std::cos(a) * q; }
  auto size = [&](int b) { return 17 + 6 * p.body[size_t(b)].level + 15 * s.light[size_t(b)]; }; for (int b = 0; b < p.bodies; ++b) if (s.light[size_t(b)] > .02f) glow(c, x[size_t(b)], y[size_t(b)], size(b), Lights[b], s.light[size_t(b)]);
  // the ring, brighter the more the group is one
  smoothRing(c, cx, cy, R + 3, 6, blend(0x1c2129, kind, .55f * s.whole * strong + (g.playing ? .06f : 0)));
  smoothBox(c, cx - 3, cy - R - 16, 6, 24, 3, Ash);   // (the top of a round)
  // who hears whom
  for (int a = 0; a < p.bodies; ++a) for (int b = a + 1; b < p.bodies; ++b) {
    const float w = std::max(pulseHears(p.net, p.bodies, a, b), pulseHears(p.net, p.bodies, b, a)); if (w <= 0) continue;
    const float both = .5f * (g.view.agree[size_t(a)] + g.view.agree[size_t(b)]), lit = strong * (.4f + .6f * both) * (.6f + .4f * std::min(1.f, w)); if (std::hypot(x[size_t(a)] - x[size_t(b)], y[size_t(a)] - y[size_t(b)]) < 6) continue;
    smoothLine(c, x[size_t(a)], y[size_t(a)], x[size_t(b)], y[size_t(b)], 2 + 5 * lit, blend(0x1a1f27, kind, lit));
  }
  // two that have made a third
  if (s.born > .02f && g.view.thirdA < p.bodies && g.view.thirdB < p.bodies) { const size_t a = size_t(g.view.thirdA), b = size_t(g.view.thirdB); const float mx = (x[a] + x[b]) / 2, my = (y[a] + y[b]) / 2; const uint32_t col = blend(Lights[a], Lights[b], .5f); smoothRing(c, mx, my, 34 + 70 * (1 - s.born), 3 + 7 * s.born, blend(0x050608, col, s.born)); if (std::hypot(x[a] - x[b], y[a] - y[b]) > 6) smoothLine(c, x[a], y[a], x[b], y[b], 4 + 12 * s.born, blend(0x1a1f27, blend(col, 0xffffff, .5f), s.born)); }
  // a pulse that strikes several times a round: its places on the ring, those of the chosen one
  { const auto q = pulseRatio(p.agreement, g.selected); const int n = std::max(1, int(q.up)); if (n > 1 && n <= 16) for (int k = 0; k < n; ++k) { const float a = Tau * float(k) / float(n); smoothDisc(c, cx + std::sin(a) * (R - 26), cy - std::cos(a) * (R - 26), 4, Lights[g.selected]); } }
  for (int b = p.bodies - 1; b >= 0; --b) {
    const size_t k = size_t(b); const float f = s.light[k], r = size(b); const uint32_t col = g.view.from[k] >= 0 ? blend(Lights[b], Lights[g.view.from[k] & 7], .8f * s.took[k]) : Lights[b];
    if (b == g.selected) smoothRing(c, x[k], y[k], r + 11, 4, Bone); smoothDisc(c, x[k], y[k], r, blend(dimmed(col, .55f), blend(col, 0xffffff, .55f), f));
  }
  // the middle: the control in the hand, or what the group agrees on
  if (g.frozen) {   // FREEZE: the ring in ice, how far round it is, a padlock
    constexpr uint32_t Ice = 0x7fd4ff; const float to = g.view.frozen == 2 ? g.view.loopAt : 0; smoothRing(c, cx, cy, R + 22, 4, dimmed(Ice, .35f)); for (int k = 0; k < 96 && float(k) / 96 < to; ++k) { const float a = Tau * float(k) / 96, b = Tau * std::min(to, float(k + 1) / 96); smoothLine(c, cx + std::sin(a) * (R + 22), cy - std::cos(a) * (R + 22), cx + std::sin(b) * (R + 22), cy - std::cos(b) * (R + 22), 9, Ice); }
    const float px = cx - 74, py = cy + 104; smoothRing(c, px, py - 12, 11, 5, Ice); smoothBox(c, px - 16, py - 9, 32, 26, 5, Ice); text(c, px + 26, py + 16, 180, "FROZEN", 34, Ice);
  }
  const bool held = now - g.touchedAt < 1.1 && g.touched != PtNone;
  if (held) {
    std::string name, v; float q = 0; bool middle = true; uint32_t col = Amber;
    switch (g.touched) { case PtPull: name = p.pull < -.005f ? "APART" : p.pull > .005f ? "TOGETHER" : "PULL"; v = pullText(p.pull); q = p.pull; col = p.pull < 0 ? Push : Amber; break; case PtAgreement: name = "AGREE ON"; v = pulseAgreementName(p.agreement); q = float(p.agreement) / float(PulseAgreements - 1); middle = false; break; case PtShape: name = "SHAPE"; v = percent(p.shape); q = p.shape; middle = false; break; case PtSpeed: { const float now_ = firefliesSpeedOf(p, false, 100); name = "SPEED"; char t[16]; std::snprintf(t, sizeof t, now_ < .167f ? "%.1f / min" : "%.0f / min", double(now_ * 60)); v = now_ <= 0 ? "HALT" : t; q = now_ <= 0 ? 0.f : std::clamp(std::log2(now_ / FirefliesSlowest) / std::log2(4 / FirefliesSlowest), 0.f, 1.f); middle = false; break; } default: name = p.open < .5f ? "TICK" : "TONE"; v = percent(p.open); q = p.open; middle = false; }
    smoothBox(c, cx - 190, cy - 108, 380, 200, 14, 0x0b0d11); smoothFrame(c, cx - 190, cy - 108, 380, 200, 14, 4, col); centre(c, cx, cy - 58, 340, name, 36, col); centre(c, cx, cy + 20, 340, v, 76, Bone); slider(c, cx - 150, cy + 50, 300, q, middle, col);
  } else {
    float first, second; groupShares(p.shape, first, second); const float r = second > .05f ? 26.f + 8 * s.whole : 26 + 44 * s.whole; if (second > .05f && g.playing) { int late = 0; for (int b = 1; b < p.bodies; ++b) if (s.light[size_t(b)] > s.light[size_t(late)]) late = b; flower(c, cx, cy, s.petal[0], blend(kind, Lights[late], .5f), s.light[size_t(late)], 118); } smoothDisc(c, cx, cy, r + 5, 0x0b0d11); smoothDisc(c, cx, cy, r, blend(0x14181f, kind, .15f + .75f * s.whole * strong)); if (!g.playing) smoothShape(c, {{cx - 13, cy - 19}, {cx - 13, cy + 19}, {cx + 20, cy}}, Bone);
  }
  // the corners: what each hand holds
  auto corner = [&](float px, float py, bool right, const char *name, const std::string &v, uint32_t col) { if (right) { ending(c, px, py, 230, name, 27, Ash); ending(c, px, py + 46, 230, v, 44, col); } else { text(c, px, py, 230, name, 27, Ash); text(c, px, py + 46, 230, v, 44, col); } };
  corner(24, 92, false, p.pull < -.005f ? "APART" : p.pull > .005f ? "TOGETHER" : "PULL", pullText(p.pull), p.pull < -.005f ? Push : p.pull > .005f ? Amber : Bone); slider(c, 34, 160, 170, p.pull, true, p.pull < 0 ? Push : Amber);
  corner(24, 546, false, "AGREE ON", pulseAgreementName(p.agreement), Bone); corner(24, 630, false, "GATHER", pulseStandName(p.stands), Bone);
  corner(1000, 92, true, "SHAPE", percent(p.shape), p.shape > .005f ? Amber : Bone); slider(c, 820, 160, 170, p.shape, false, Amber); if (p.shape > .02f) ending(c, 1000, 226, 200, pulseObjectName(p.object), 38, Bone);
  corner(1000, 546, true, "TICK / TONE", percent(p.open), Bone); slider(c, 820, 614, 170, p.open, false, Amber);
  if (p.breath > .02f) { smoothRing(c, 976, 660, 24, 4, Line); smoothDisc(c, 976, 660, 4 + 15 * strong, kind); ending(c, 940, 670, 150, "BREATH", 27, Ash); }
  // the strip on top
  c.rect(0, 0, Wide, 46, 0); if (g.playing) smoothShape(c, {{14, 10}, {14, 36}, {38, 23}}, Amber); else smoothBox(c, 14, 12, 22, 22, 3, Ash); text(c, 52, 33, 520, firefliesSystemName(p), 28, Bone);
  { const bool seat = e.inParliament() && e.parliament; const int root = seat ? e.parliament->root : g.root, scale = seat ? e.parliament->scale : g.scale; ending(c, 1010, 33, 440, keyName(root) + " " + scaleName(scale) + "   " + (!g.clock ? std::string("FREE") : std::to_string(seat ? e.parliament->tempo : g.bpm())), 28, Pale); }
  // the pulses
  const int places = std::max(4, std::min(FirefliesMost, p.bodies + 1)); const float gap = 8, w = (976 - gap * float(places - 1)) / float(places);
  for (int b = 0; b < p.bodies; ++b) {
    const size_t k = size_t(b); const float px = 24 + float(b) * (w + gap); const bool on = b == g.selected; const uint32_t col = Lights[b]; smoothBox(c, px, 700, w, 60, 6, blend(on ? Lit : Panel, col, .55f * s.light[k])); if (on) smoothFrame(c, px, 700, w, 60, 6, 4, col); else smoothBox(c, px, 754, w, 6, 3, dimmed(col, .6f));
    centre(c, px + w / 2, 739, w - 14, pulseTimbre(p.body[k].voice).name, 25, on || s.light[k] > .4f ? Bone : Pale);
  }
}
void drawMixer(Canvas &c, const Editor &e, FirefliesState &g) {
  follow(g, clockNow()); const auto &p = g.patch; text(c, 24, 64, 220, "MIXER", 46, Amber); static const char *const fields[] = {"LEVEL", "PAN", "DELAY", "REVERB", "OUT"}; const bool hosted = e.inParliament(); const int many = hosted ? 4 : 5; for (int k = 0; k < many; ++k) { const float x = 1000 - float(many - k) * 146 + 8; const bool on = k == g.mixerField; smoothBox(c, x, 22, 138, 56, 6, on ? Amber : Panel); centre(c, x + 69, 60, 126, fields[k], 29, on ? 0x0b0d11 : Ash); }
  const int places = std::max(4, p.bodies); const float gap = 8, w = (976 - gap * float(places - 1)) / float(places);
  for (int b = 0; b < p.bodies; ++b) {
    const auto &q = p.body[size_t(b)]; const float x = 24 + float(b) * (w + gap), mid = x + w / 2; const bool on = b == g.selected; const uint32_t col = Lights[b]; smoothBox(c, x, 100, w, 644, 8, on ? Lit : Panel); if (on) smoothFrame(c, x, 100, w, 644, 8, 4, col);
    smoothDisc(c, mid, 142, 20 + 8 * g.seen.light[size_t(b)], blend(dimmed(col, .55f), 0xffffff, .6f * g.seen.light[size_t(b)])); centre(c, mid, 150, 40, std::to_string(b + 1), 25, 0x0b0d11); centre(c, mid, 200, w - 12, pulseTimbre(q.voice).name, 24, Pale);
    const float top = 224, h = 216, fx = mid - 26; smoothBox(c, fx, top, 14, h, 7, Well); const float to = top + h * (1 - q.level); smoothBox(c, fx, to, 14, top + h - to, 7, on && g.mixerField == 0 ? col : dimmed(col, .6f)); smoothBox(c, fx - 18, to - 9, 50, 18, 5, Bone);
    const float m = std::clamp(1 + std::log10(std::max(1e-3f, g.view.meter[size_t(b)])) / 2.4f, 0.f, 1.f); smoothBox(c, mid + 24, top, 10, h, 5, Well); if (m > .02f) smoothBox(c, mid + 24, top + h * (1 - m), 10, h * m, 5, col);
    auto here = [&](int f) { return on && g.mixerField == f; }; const float bx = x + 14, bw = w - 28; centre(c, mid, 482, w - 10, percent(q.level), 34, here(0) ? Bone : Pale);
    centre(c, mid, 532, w - 14, panText(q.pan), w < 150 ? 22 : 27, here(1) ? Bone : Pale); smoothBox(c, bx, 546, bw, 10, 5, Line); smoothDisc(c, bx + bw * (q.pan + 1) / 2, 551, 10, here(1) ? Bone : col);
    auto sent = [&](int f, float y, const char *name, float v) { text(c, bx, y, bw * .5f, w < 150 ? std::string(name, 1) : std::string(name), 24, here(f) ? col : Ash); ending(c, bx + bw, y, bw * .6f, std::to_string(int(std::lround(v * 100))), 29, here(f) ? Bone : v > 0 ? Pale : Ash); smoothBox(c, bx, y + 12, bw, 10, 5, Line); if (v > 0) smoothBox(c, bx, y + 12, std::max(10.f, bw * v), 10, 5, here(f) ? col : dimmed(col, .6f)); };
    sent(2, 604, "DLY", q.delay); sent(3, 662, "REV", q.reverb); if (!hosted) centre(c, mid, 728, w - 10, trackOutName(q.out), 29, here(4) ? Bone : Ash);
  }
}
void small(Canvas &c, const FirefliesPatch &p, float x, float y, float r) { smoothRing(c, x, y, r, 2, blend(0x2a3038, p.pull < 0 ? Push : Amber, std::fabs(p.pull))); uint32_t h = p.seed; for (int b = 0; b < p.bodies; ++b) { h = h * 1664525u + 1013904223u; const float a = Tau * float(h >> 16) / 65536; smoothDisc(c, x + std::sin(a) * r, y - std::cos(a) * r, 4, Lights[b]); } }
void drawBank(Canvas &c, const FirefliesState &g, bool snaps) {
  text(c, 24, 64, 600, snaps ? "SNAPSHOTS" : "SESSIONS", 46, Amber); const int active = snaps ? g.activeSnap : g.activeSession; if (active >= 0) ending(c, snaps ? 1000 : 850, 64, 240, std::to_string(active + 1), 46, Bone);
  if (!snaps) { smoothBox(c, 885, 18, 115, 72, 6, g.sessionNew ? dimmed(Amber, .35f) : Panel); smoothLine(c, 924, 54, 960, 54, 6, g.sessionNew ? Bone : Amber); smoothLine(c, 942, 36, 942, 72, 6, g.sessionNew ? Bone : Amber); if (g.sessionNew) smoothFrame(c, 885, 18, 115, 72, 6, 4, Amber); }
  for (int k = 0; k < 64; ++k) {
    const float x = 24 + float(k % 8) * 123, y = 106 + float(k / 8) * 82, w = 115, h = 74; const bool on = k == (snaps ? g.snapSlot : g.sessionSlot) && !(g.sessionNew && !snaps), full = snaps ? bool(g.snap[size_t(k)]) : g.sessionState[size_t(k)] == 1, now = full && k == active, map = snaps && full;
    smoothBox(c, x, y, w, h, 6, full ? now || !snaps ? dimmed(Amber, .3f) : Panel : Well); if (on) smoothFrame(c, x, y, w, h, 6, 4, Amber); centre(c, map ? x + 30 : x + w / 2, y + h / 2 + 11, 48, std::to_string(k + 1), 32, on ? Bone : full ? 0xd8dcdf : 0x3a4048);
    if (map) { small(c, g.snap[size_t(k)]->patch, x + 80, y + h / 2, 24); if (g.snap[size_t(k)]->playing) smoothShape(c, {{x + 75, y + h / 2 - 8}, {x + 75, y + h / 2 + 8}, {x + 89, y + h / 2}}, Bone); }
  }
}
void drawSettings(Canvas &c, const Editor &e, FirefliesState &g) {
  const bool hosted = e.inParliament(); const int tabs = hosted ? 5 : int(FirefliesTabs), tab = std::clamp(g.settingsTab, 0, tabs - 1); auto &p = g.patch; static const char *const titles[] = {"PULSE", "STAGES", "PLAY", "GROUP", "SOUND", "FX", "SPKR"}; const int body_ = std::clamp(g.selected, 0, p.bodies - 1); const uint32_t light = tab == PtabPulse || tab == PtabStages ? Lights[body_] : Amber;
  if (tab == PtabPulse || tab == PtabStages) { smoothDisc(c, 52, 62, 24, light); centre(c, 52, 73, 40, std::to_string(body_ + 1), 32, 0x0b0d11); for (int b = 0; b < p.bodies; ++b) smoothDisc(c, 96 + float(b % 4) * 24, 50 + float(b / 4) * 24, b == body_ ? 9 : 6, b == body_ ? Lights[b] : dimmed(Lights[b], .55f)); } else text(c, 24, 78, 210, "SETTINGS", 46, Amber);
  for (int t = 0; t < tabs; ++t) { const float w = 104, x = 1000 - float(tabs - t) * (w + 6) + 6; smoothBox(c, x, 34, w, 56, 6, t == tab ? Amber : Panel); centre(c, x + w / 2, 72, w - 10, titles[t], 27, t == tab ? 0x0b0d11 : Ash); }
  if (tab == PtabSpeakers) { float meters[SpeakerOutputs]; for (int k = 0; k < SpeakerOutputs; ++k) meters[k] = speakerMeters()[size_t(k)].load(std::memory_order_relaxed); drawSpeakersTab(c, e.speakerMap, g.outboxField, Amber, meters, 112, true); return; }
  if (tab == PtabFx) {
    for (int side = 0; side < 2; ++side) {
      const int first = side ? FirefliesReverbFields : 0, n = side ? FirefliesFxFields - FirefliesReverbFields : FirefliesReverbFields; const float x = side ? 520 : 24, w = 480, h = 78; const bool here = (g.fxField >= FirefliesReverbFields) == (side == 1), live = side ? g.delay.mix > 0 : g.reverb.level > 0 && g.reverb.mix > 0; text(c, x + 8, 148, 300, side ? "DELAY" : "REVERB", 38, here ? Amber : Ash); smoothDisc(c, x + w - 20, 135, 9, live ? Amber : Line);
      for (int k = 0; k < n; ++k) {
        const int field = first + k; const bool on = field == std::clamp(g.fxField, 0, FirefliesFxFields - 1); const float y = 166 + float(k) * (h + 6), q = float(firefliesFxField(g.reverb, g.delay, field)) * .01f; smoothBox(c, x, y, w, h, 6, on ? Lit : Panel); if (on) smoothFrame(c, x, y, w, h, 6, 3, Amber);
        text(c, x + 22, y + 44, 210, firefliesFxName(field), 31, on ? Amber : Ash); ending(c, x + w - 22, y + 45, 230, firefliesFxText(g.reverb, g.delay, field), 36, on ? Bone : Pale); const uint32_t col = on ? Amber : dimmed(Amber, .5f); const float bx = x + 22, bw = w - 44; smoothBox(c, bx, y + 58, bw, 9, 4, Line); if (q > 0) smoothBox(c, bx, y + 58, std::max(9.f, bw * q), 9, 4, col);
      }
    } return;
  }
  int f[12]; const int n = firefliesSettingFields(tab, hosted, g.clock, f); const float h = std::min(96.f, (636 - 10 * float(n - 1)) / float(n)); static const char *const names[] = {"CLOCK", "TEMPO", "ROUND", "ROOT", "SCALE", "BREATH", "BREATH LENGTH", "HEARS", "BLOOM", "LEVEL", "PAN", "DELAY", "REVERB", "MIDI OUT", "DELAY", "REVERB", "CHORDS", "SOUND", "GATHER", "OBJECT", "COLOUR", "SHAPE", "MEMORY", "SHARE", "THIRD", "AIR", "NOTE", "SPEED", "TONE", "LENGTH", "LEVEL", "PAN", "DELAY", "REVERB", "FILTER", "CUTOFF", "RESONANCE", "SWEEP", "DRIVE", "AMOUNT", "BITS", "RATE", "CHORUS", "GROWTH", "HABIT", "SWELL"};
  for (int k = 0; k < n; ++k) {
    const bool on = k == std::clamp(g.settingsField, 0, n - 1); const float y = 112 + float(k) * (h + 10), b = y + h / 2 + 13; std::string v; float q = -9; bool middle = false; char t[24]; const auto &body = p.body[size_t(std::clamp(g.selected, 0, p.bodies - 1))]; std::string name = names[f[k]];
    switch (f[k]) {
      case PsClock: v = g.clock ? hosted ? "PARLIAMENT'S" : "ON" : "FREE"; break; case PsTempo: v = std::to_string(g.bpm()); break; case PsRound: if (g.clock) v = pulseBeatsName(p.beats); else v = firefliesRoundText(p.speed); break; case PsRoot: v = keyName(g.root); break; case PsScale: v = scaleName(g.scale); break;
      case PsBreath: q = p.breath; break; case PsBars: v = std::to_string(PulseBars[p.bars]) + " BARS"; break; case PsNet: v = pulseNetName(p.net); break; case PsBloom: q = p.bloom; break; case PsStand: v = pulseStandName(p.stands); break; case PsObject: v = pulseObjectName(p.object); break; case PsColour: q = p.colour; middle = true; break; case PsShape: q = p.shape; break; case PsMemory: q = p.memory; break; case PsShare: q = p.share; break; case PsThird: q = p.third; break; case PsAir: q = p.air; break; case PsGrowth: v = growthName(p.growth); break; case PsHabit: q = p.habit; break; case PsSwell: q = p.swell; break; case PsLevel: q = g.level; break; case PsPan: q = g.pan; middle = true; break; case PsDelay: q = g.delaySend; break; case PsReverb: q = g.reverbSend; break; case PsMidi: v = g.midiOut ? "ON" : "OFF"; break;
      case PsEcho: q = float(g.delay.mix) * .01f; break; case PsVerb: q = float(g.reverb.level) * .01f; break; case PsChords: v = firefliesChordsText(p.chords); break; case PsVoice: v = pulseTimbre(body.voice).name; break;
      case PsNote: v = body.own ? noteName(pulseStep(body.note, 0, scaleMask(hosted && e.parliament ? e.parliament->scale : g.scale), hosted && e.parliament ? e.parliament->root : g.root)) : "FROM THE CHORD"; break; case PsSpeed: if (body.drift <= PulseHalt) { v = "HALT"; break; } std::snprintf(t, sizeof t, "x %.2f", double(std::exp2(body.drift))); v = t; break;
      case PsTone: q = body.tone; middle = true; break; case PsLength: q = body.length; break; case PsPulseLevel: q = body.level; break; case PsPulsePan: q = body.pan; middle = true; break; case PsPulseDelay: q = body.delay; break; case PsPulseReverb: q = body.reverb; break;
      case PsFilter: case PsDrive: v = firefliesStageText(body.stages, f[k]); break; case PsCutoff: q = body.stages.cutoff; break; case PsReso: q = body.stages.reso; break; case PsSweep: q = body.stages.sweep; middle = true; break; case PsAmount: q = body.stages.amount; break; case PsBits: q = body.stages.bits; break; case PsRate: q = body.stages.rate; break; case PsChorus: q = body.stages.chorus; break;
    }
    const bool stage = f[k] >= PsFilter && f[k] <= PsChorus, idle = stage && (f[k] == PsAmount ? !body.stages.drive : f[k] >= PsCutoff && f[k] <= PsSweep && !body.stages.filter); if (stage) name = firefliesStageName(body.stages, f[k]); if (idle) { q = 0; middle = false; }
    smoothBox(c, 24, y, 976, h, 6, on ? Lit : Panel); if (on) smoothFrame(c, 24, y, 976, h, 6, 3, light); text(c, 56, b, 340, name, 33, on ? light : Ash);
    if (q < -5) { ending(c, 968, b + 2, 560, v, 42, on ? Bone : Pale); continue; }
    ending(c, 540, b + 2, stage ? 200 : 150, stage ? firefliesStageText(body.stages, f[k]) : f[k] == PsTone ? std::string(q < -.005f ? "LOW " : q > .005f ? "HIGH " : "") + std::to_string(int(std::lround(std::fabs(q) * 100))) : f[k] == PsColour ? (q < -.005f ? "DARK " : q > .005f ? "BRIGHT " : "") + std::to_string(int(std::lround(std::fabs(q) * 100))) : middle ? panText(q) : f[k] == PsBreath && q <= 0 ? "OFF" : percent(q), 42, on ? Bone : Pale); const uint32_t col = on ? light : dimmed(light, .5f); smoothBox(c, 570, y + h / 2 - 9, 400, 18, 9, Line); if (middle) { const float to = 770 + 200 * q; if (std::fabs(q) > .01f) smoothBox(c, std::min(770.f, to), y + h / 2 - 9, std::fabs(to - 770), 18, 4, col); c.rect(769, int(y + h / 2 - 13), 3, 26, Bone); } else if (q > 0) smoothBox(c, 570, y + h / 2 - 9, std::max(18.f, 400 * q), 18, 9, col);
  }
}
} // namespace

void drawFirefliesMark(Canvas &c, int x, int y, int size, uint32_t accent) {   // three lights on their ring, a thread between each two
  const float u = float(size) / 128, X = float(x), Y = float(y); smoothRing(c, X + 64 * u, Y + 66 * u, 46 * u, 4 * u, dimmed(accent, .45f)); float px[3], py[3]; const float at[] = {.03f, .36f, .62f}, r[] = {15, 11, 9};
  for (int k = 0; k < 3; ++k) { px[k] = X + (64 + 44 * std::sin(at[k] * Tau)) * u; py[k] = Y + (66 - 44 * std::cos(at[k] * Tau)) * u; } for (int k = 0; k < 3; ++k) smoothLine(c, px[k], py[k], px[(k + 1) % 3], py[(k + 1) % 3], 3 * u, dimmed(accent, .7f)); for (int k = 0; k < 3; ++k) smoothDisc(c, px[k], py[k], r[k] * u, k ? accent : Bone);
}
void drawFirefliesUI(Canvas &screen, const Editor &e) {
  if (!e.fireflies) { screen.rect(0, 0, screen.w, screen.h, Ink); return; }
  static KeptCanvas sheet; const bool same = screen.w == Wide && screen.h == High; Canvas &own = same ? sheet.c : sheet.sized(Wide, High); Canvas &c = same ? screen : own; auto &g = *e.fireflies; c.rect(0, 0, Wide, High, 0x050608); const bool ring = e.page == Page::FirefliesRing;
  if (e.page == Page::FirefliesMixer) drawMixer(c, e, g); else if (e.page == Page::FirefliesSettings) drawSettings(c, e, g); else if (e.page == Page::FirefliesSnapshots || e.page == Page::FirefliesSessions) drawBank(c, g, e.page == Page::FirefliesSnapshots); else drawRing(c, e, g);
  if (!e.notice.empty() && e.page != Page::FirefliesSettings && e.page != Page::FirefliesMixer) {
    const bool detail = e.noticeDetailSerial == e.noticeSerial && !e.noticeDetail.empty(); const float h = ring ? detail ? 150 : 96 : detail ? 170 : 108, w = ring ? 440 : 976, x = (Wide - w) / 2, y = ring ? 368 - h / 2 : High - h - 14;
    smoothBox(c, x, y, w, h, 10, 0x0b0d10); smoothFrame(c, x, y, w, h, 10, 4, Amber); if (detail) { centre(c, 512, y + 48, w - 40, e.notice, 32, Ash); centre(c, 512, y + h - 32, w - 40, e.noticeDetail, 62, Bone); } else centre(c, 512, y + h / 2 + 18, w - 40, e.notice, 52, Bone);
  }
  if (!same) for (int y = 0; y < screen.h; ++y) for (int x = 0; x < screen.w; ++x) screen.pixels[size_t(y) * size_t(screen.w) + size_t(x)] = own.pixels[size_t(y * High / screen.h) * Wide + size_t(x * Wide / screen.w)];
}
} // namespace amalthea
