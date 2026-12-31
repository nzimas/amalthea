// SPDX-License-Identifier: GPL-3.0-or-later
// UNIVERSE's screen (docs/UNIVERSE.md): the rack, two rows of black panels from the thin strip on top to the bottom of the
// screen, and nothing else. A panel's face is drawn once a kind and kept; the rack with its cables is kept until
// something in it moves place; over it, every time, what lives: the knobs' pointers as they are moved, lamps, pictures.
#include "core.hpp"
#include "kept_canvas.hpp"
#include "smooth.hpp"
#include "ui.hpp"
#include "universe.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <map>
#include <memory>
namespace amalthea {
int uniPanelWidth(int kind);
namespace {
constexpr uint32_t Ink = 0x050607, Panel = 0x12161c, Lit = 0x1a212b, Well = 0x0b0e12, Line = 0x262c35, Ash = 0x8a929c, Pale = 0xb4bac2, Bone = 0xeef0f2, Danger = 0xff5050;
constexpr int Wide = 1024, High = 768, Top = 46, RowHigh = (High - Top) / 2;
constexpr float Pi = 3.14159265f;
uint32_t dimmed(uint32_t c, float f) { f = std::clamp(f, 0.f, 1.f); return uint32_t(float(c >> 16 & 255) * f) << 16 | uint32_t(float(c >> 8 & 255) * f) << 8 | uint32_t(float(c & 255) * f); }
uint32_t blend(uint32_t a, uint32_t b, float t) { auto m = [&](int s) { return uint32_t(float(a >> s & 255) + (float(b >> s & 255) - float(a >> s & 255)) * t) << s; }; return m(16) | m(8) | m(0); }
float fitted(const std::string &s, float size, float w) { const float is = smoothWidth(s, size); return is > w ? size * w / is : size; }
void text(Canvas &c, float x, float base, float w, const std::string &s, float size, uint32_t col) { smoothText(c, x, base, s, fitted(s, size, w), col); }
void centre(Canvas &c, float mid, float base, float w, const std::string &s, float size, uint32_t col) { size = fitted(s, size, w); smoothText(c, mid - smoothWidth(s, size) / 2, base, s, size, col); }
void ending(Canvas &c, float x, float base, float w, const std::string &s, float size, uint32_t col) { size = fitted(s, size, w); smoothText(c, x - smoothWidth(s, size), base, s, size, col); }

// ---- where things are on a panel
bool picture(int kind) { return kind == UkScope || kind == UkEuclid || kind == UkTuring || kind == UkOut; }
struct Spot { float x, y, r; };
int columns(const UniKindDef &d, int kind) { return picture(kind) ? 3 : std::max({2, (d.params + 1) / 2, (d.ins + d.outs + 1) / 2}); }
Spot knobSpot(int kind, int k) {
  const auto &d = uniKind(kind); const float w = float(uniPanelWidth(kind)); const int cols = columns(d, kind);
  if (picture(kind)) return {10 + (float(k) + .5f) * (w - 20) / float(d.params), 186, 23};
  if (d.params <= cols) return {10 + (float(k) + .5f) * (w - 20) / float(d.params), 124, 42};
  const int c = (d.params + 1) / 2; return {10 + (float(k / 2) + .5f) * (w - 20) / float(c), k % 2 ? 176.f : 82.f, 30};
}
// OUTPUT's jacks as they are now: LEFT and RIGHT, and one a speaker when there are more than two (or a cable still is in one
// whose speaker is gone). Their names are the channels' numbers.
struct Outlets { int speakers = 2, jacks = 2; std::array<int, UniSpeakers> channel{}; bool operator==(const Outlets &o) const { return speakers == o.speakers && jacks == o.jacks && channel == o.channel; } };
Outlets outlets;
int insOf(int kind) { return kind == UkOut ? outlets.jacks : uniKind(kind).ins; }
Spot jackSpot(int kind, bool out, int k) {
  const auto &d = uniKind(kind); const float w = float(uniPanelWidth(kind)); const int ins = insOf(kind), cols = columns(d, kind), all = ins + d.outs, i = out ? ins + k : k;
  if (all <= cols) return {10 + (float(i) + .5f) * (w - 20) / float(all), 312, 17};
  const int top = (all + 1) / 2, row = i >= top; const int n = row ? all - top : top; return {10 + (float(row ? i - top : i) + .5f) * (w - 20) / float(n), row ? 334.f : 276.f, 15};
}
Spot cvSpot(int kind, int k) { const auto s = knobSpot(kind, k); return {s.x + s.r * .95f, s.y + s.r * .85f, 6}; }

void screw(Canvas &c, float x, float y, float turn) { smoothDisc(c, x, y, 6, 0x5a6068); smoothDisc(c, x, y, 4.6f, 0x33383f); smoothLine(c, x - 3.4f * std::cos(turn), y - 3.4f * std::sin(turn), x + 3.4f * std::cos(turn), y + 3.4f * std::sin(turn), 1.6f, 0x0a0b0d); }
void knobBody(Canvas &c, const Spot &s, int look, uint32_t colour) {
  const float r = s.r;
  for (int k = 0; k <= 10; ++k) { const float a = (-.75f + 1.5f * float(k) / 10) * Pi; const float x = std::sin(a), y = -std::cos(a); const bool far = look == 3 || k % 5 == 0; smoothLine(c, s.x + x * (r + 3), s.y + y * (r + 3), s.x + x * (r + (far ? 8 : 6)), s.y + y * (r + (far ? 8 : 6)), far ? 2 : 1.4f, far ? 0xc8ccd2 : 0x7a818a); }
  smoothDisc(c, s.x, s.y + 3, r + 1, 0x000000);
  switch (look) {
    case 1: smoothDisc(c, s.x, s.y, r, 0x8d949c); smoothDisc(c, s.x - r * .08f, s.y - r * .1f, r * .9f, 0xb4bac1); smoothDisc(c, s.x, s.y, r * .78f, 0x767d85); smoothDisc(c, s.x, s.y - r * .06f, r * .7f, 0x9da4ab); break;        // silver
    case 2: smoothDisc(c, s.x, s.y, r, 0x3b4149); smoothDisc(c, s.x, s.y - r * .05f, r * .92f, 0x565d67); smoothDisc(c, s.x, s.y - r * .12f, r * .74f, 0x666e79); break;                                                                       // soft and big
    case 3: { smoothDisc(c, s.x, s.y, r * .98f, 0x1b1511); for (int k = 0; k < 12; ++k) { const float a = float(k) * Pi / 6; smoothDisc(c, s.x + std::cos(a) * r * .84f, s.y + std::sin(a) * r * .84f, r * .18f, 0x241c16); } smoothDisc(c, s.x, s.y, r * .68f, 0x3a2d24); smoothDisc(c, s.x, s.y - r * .06f, r * .56f, 0x4a3a2e); break; }   // bakelite
    case 4: smoothDisc(c, s.x, s.y, r, 0x17191d); smoothDisc(c, s.x, s.y, r * .66f, dimmed(colour, .62f)); smoothDisc(c, s.x, s.y - r * .06f, r * .56f, dimmed(colour, .8f)); break;                                                            // a coloured cap
    default: smoothDisc(c, s.x, s.y, r, 0x24282e); smoothDisc(c, s.x, s.y - r * .05f, r * .86f, 0x31363d); smoothRing(c, s.x, s.y, r, 1.6f, 0x4d545d); break;
  }
}
void jack(Canvas &c, const Spot &s, uint8_t type, bool out) {
  static const uint32_t ring[] = {0xa9b0b8, 0x9fb6d6, 0x9fd6b4, 0xd6b49f}; smoothDisc(c, s.x, s.y + 2, s.r + 2, 0x000000); smoothDisc(c, s.x, s.y, s.r, dimmed(ring[type & 3], out ? 1.f : .72f)); smoothDisc(c, s.x, s.y, s.r * .74f, 0x3a3f46); smoothDisc(c, s.x, s.y, s.r * .52f, 0x000000);
}
// A panel as its maker left it, nothing turned, nothing lit.
const Canvas &face(int kind) {
  static std::array<KeptCanvas, UniKinds> kept; static Outlets drawn; auto &slot = kept[size_t(kind)]; if (kind == UkOut && !(drawn == outlets)) { drawn = outlets; slot.drop(); } if (slot.there()) return slot.c;
  const auto &d = uniKind(kind); const int w = uniPanelWidth(kind); Canvas &c = slot.sized(w, RowHigh); const float W = float(w); static const uint32_t paint[] = {0x101215, 0x0d0f12, 0x14161a, 0x110f0d, 0x0a0b0d}; const uint32_t base = paint[d.look % 5];
  c.rect(0, 0, w, RowHigh, base); c.rect(0, 0, 2, RowHigh, 0x2b3036); c.rect(w - 2, 0, 2, RowHigh, 0x000000); c.rect(0, 0, w, 2, 0x2b3036); c.rect(0, RowHigh - 2, w, 2, 0x000000);
  const uint32_t ink = blend(d.colour, 0xffffff, .12f);
  switch (d.look) {   // each maker's hand
    case 1: c.rect(10, 41, w - 20, 2, dimmed(d.colour, .8f)); break;
    case 2: smoothFrame(c, 7, 46, W - 14, 184, 16, 1.6f, 0x3c424a); break;
    case 3: c.rect(10, 40, w - 20, 1, 0xb9b2a4); c.rect(10, 44, w - 20, 1, 0x6d675c); for (int x = 16; x < w - 12; x += 12) c.rect(x, 40, 1, x % 48 == 16 ? 9 : 5, 0x6d675c); break;
    case 4: smoothShape(c, {{0, 0}, {W * .5f, 0}, {W * .34f, 44}, {0, 44}}, dimmed(d.colour, .3f)); break;
    default: c.rect(2, 2, w - 4, 4, dimmed(d.colour, .85f)); break;
  }
  screw(c, 12, 14, .6f); screw(c, W - 12, 14, 2.1f); screw(c, 12, RowHigh - 11, 1.2f); screw(c, W - 12, RowHigh - 11, .2f);
  centre(c, W / 2, 33, W - 52, d.name, 25, Bone);
  // the sockets' plate: what goes in on black, what comes out on grey
  const int all = insOf(kind) + d.outs; const bool two = all > columns(d, kind);
  for (int o = 0; o < d.outs; ++o) { const auto s = jackSpot(kind, true, o); smoothBox(c, s.x - 42, s.y - (two ? 38.f : 44.f), 84, two ? 56.f : 66.f, 7, 0x2a2e34); }
  for (int k = 0; k < d.params; ++k) { const auto s = knobSpot(kind, k); const int look = kind == UkSeq ? 4 : d.look; knobBody(c, s, look, d.colour); const float w1 = picture(kind) ? (W - 20) / float(d.params) : (W - 20) / float(std::max(1, d.params <= columns(d, kind) ? d.params : (d.params + 1) / 2)); centre(c, s.x, s.y + s.r + (s.r > 40 ? 34.f : 24.f), w1 - 8, d.p[size_t(k)].name, s.r > 40 ? 23.f : 19.f, 0xe2e5e9); }
  for (int out = 0; out < 2; ++out) for (int k = 0; k < (out ? d.outs : insOf(kind)); ++k) { const auto s = jackSpot(kind, out, k); const auto &j = out ? d.out[size_t(k)] : d.in[size_t(k)]; jack(c, s, j.type, out); const bool one = kind == UkOut && k >= 2; const std::string name = one ? std::to_string(outlets.channel[size_t(k - 2)]) : j.name; centre(c, s.x, s.y - s.r - 6, one ? 56 : kind == UkOut && two ? 58 : 80, name, one ? 22 : 17, one ? k - 2 < outlets.speakers ? UniverseAccent : 0x6d747d : out ? Bone : Pale); }
  if (picture(kind)) { smoothBox(c, 12, 50, W - 24, 102, 6, 0x000000); smoothFrame(c, 12, 50, W - 24, 102, 6, 2, 0x3c424a); }
  (void)ink; return c;
}

// ---- the cables: a sagging line with its light side, seen through a little
struct Mask { std::vector<uint8_t> a = std::vector<uint8_t>(size_t(Wide) * High); int x0 = Wide, y0 = High, x1 = 0, y1 = 0; };
void cable(Canvas &c, float ax, float ay, float bx, float by, uint32_t colour, float alpha, float thick, int seed) {
  if (std::max(ax, bx) < -20 || std::min(ax, bx) > Wide + 20) return; static Mask m; const float dist = std::hypot(bx - ax, by - ay), sag = std::min(150.f, 26 + dist * .2f) * (.8f + .07f * float(seed % 7));
  const float cx = (ax + bx) / 2 + float(seed % 5 - 2) * 6, cy = std::max(ay, by) * .35f + (ay + by) / 2 * .65f + sag * 1.6f; const int n = std::clamp(int(dist / 14), 8, 70); const float r = thick / 2; float px = ax, py = ay;
  for (int k = 1; k <= n; ++k) {
    const float t = float(k) / float(n), u = 1 - t, x = u * u * ax + 2 * u * t * cx + t * t * bx, y = u * u * ay + 2 * u * t * cy + t * t * by;
    const int lx = std::max(0, int(std::min(px, x) - r - 1)), hx = std::min(Wide - 1, int(std::max(px, x) + r + 2)), ly = std::max(Top, int(std::min(py, y) - r - 1)), hy = std::min(High - 1, int(std::max(py, y) + r + 2));
    const float dx = x - px, dy = y - py, l2 = std::max(1e-4f, dx * dx + dy * dy);
    if (lx <= hx && ly <= hy) { m.x0 = std::min(m.x0, lx); m.x1 = std::max(m.x1, hx); m.y0 = std::min(m.y0, ly); m.y1 = std::max(m.y1, hy);
      for (int j = ly; j <= hy; ++j) for (int i = lx; i <= hx; ++i) { const float qx = float(i) + .5f - px, qy = float(j) + .5f - py, f = std::clamp((qx * dx + qy * dy) / l2, 0.f, 1.f), ex = qx - f * dx, ey = qy - f * dy, e = r + .5f - std::sqrt(ex * ex + ey * ey); if (e <= 0) continue; const uint8_t v = uint8_t(std::min(1.f, e / std::max(1.f, r + .5f)) * 255); auto &q = m.a[size_t(j) * Wide + size_t(i)]; if (v > q) q = v; } }
    px = x; py = y;
  }
  const float edge = 255 / std::max(1.f, r + .5f); uint32_t shade[256]; float part[256]; for (int v = 0; v < 256; ++v) { const float in = float(v) / 255; part[v] = std::min(1.f, float(v) / edge) * alpha; shade[v] = blend(dimmed(colour, .45f), blend(colour, 0xffffff, .18f), std::min(1.f, in * 1.25f)); }
  for (int j = m.y0; j <= m.y1; ++j) { uint8_t *q = &m.a[size_t(j) * Wide]; uint32_t *o = &c.pixels[size_t(j) * Wide]; for (int i = m.x0; i <= m.x1; ++i) if (q[i]) { o[i] = blend(o[i] & 0xffffff, shade[q[i]], part[q[i]]) | 0xff000000u; q[i] = 0; } }
  m.x0 = Wide; m.y0 = High; m.x1 = m.y1 = 0;
}
void plug(Canvas &c, float x, float y, float r, uint32_t colour) { smoothDisc(c, x, y + 1, r, 0x000000); smoothDisc(c, x, y, r * .86f, dimmed(colour, .75f)); smoothDisc(c, x, y - r * .1f, r * .46f, 0x1a1c20); }
uint32_t cableColour(const UniPatch &p, const UniCable &q) { static const uint32_t w[] = {0xe04038, 0xf0b030, 0x3aa860, 0x4080e8, 0xb060d8, 0xf07830, 0x40b8c8, 0xd8d8d8, 0xe070a0}; const auto &m = p.mod[size_t(q.from)]; return w[(m.uid * 7u + uint32_t(q.out) * 3u) % 9]; }

struct Rack { std::vector<int> x, w; int length = 0; };
Rack rackOf(const UniPatch &p) { Rack r; int at[2] = {0, 0}; for (auto &m : p.mod) { const int w = uniPanelWidth(m.kind); r.x.push_back(at[m.row & 1]); r.w.push_back(w); at[m.row & 1] += w; } r.length = std::max(at[0], at[1]); return r; }
uint64_t mix(uint64_t h, uint64_t v) { return (h ^ v) * 1099511628211ull; }
uint32_t bits(float f) { uint32_t u; std::memcpy(&u, &f, 4); return u; }
} // namespace


void drawUniverseMark(Canvas &c, int x, int y, int size, uint32_t accent) {
  const float u = float(size) / 128, X = float(x), Y = float(y);
  smoothRing(c, X + 30 * u, Y + 40 * u, 22 * u, 8 * u, accent); smoothRing(c, X + 98 * u, Y + 52 * u, 22 * u, 8 * u, dimmed(accent, .6f));
  float px = X + 30 * u, py = Y + 40 * u; for (int k = 1; k <= 24; ++k) { const float t = float(k) / 24, s = 1 - t, qx = X + (s * s * 30 + 2 * s * t * 62 + t * t * 98) * u, qy = Y + (s * s * 40 + 2 * s * t * 176 + t * t * 52) * u; smoothLine(c, px, py, qx, qy, 9 * u, 0xf3ece4); px = qx; py = qy; }
  smoothDisc(c, X + 30 * u, Y + 40 * u, 8 * u, 0xf3ece4); smoothDisc(c, X + 98 * u, Y + 52 * u, 8 * u, 0xf3ece4);
}

namespace {
void drawRack(Canvas &c, const Editor &e, UniverseState &g) {
  const auto &p = g.patch; const int n = int(p.mod.size());
  { Outlets o; int count = 0; for (int ch = 0; ch < SpeakerChannels && count < UniSpeakers; ++ch) if (e.speakerMap.present >> ch & 1) o.channel[size_t(count++)] = ch + 1; o.speakers = std::max(1, count); for (int q = count; q < UniSpeakers; ++q) o.channel[size_t(q)] = q + 1;
    int most = count > 2 && !e.inParliament() ? 2 + count : 2; for (auto &q : p.cable) if (p.mod[size_t(q.to)].kind == UkOut && q.in >= 2 && q.in < UniKnob) most = std::max(most, q.in + 1); o.jacks = most; outlets = o; }
  const auto rack = rackOf(p); const int sel = std::clamp(g.selected, 0, std::max(0, n - 1));
  // the chosen module in the middle, the rack's ends at the screen's
  float want = 0; if (n) want = float(rack.x[size_t(sel)]) + float(rack.w[size_t(sel)]) / 2 - Wide / 2; want = rack.length <= Wide ? float(rack.length - Wide) / 2 : std::clamp(want, 0.f, float(rack.length - Wide));
  if (g.scroll < -2000 || g.scroll == -1) g.scroll = want; g.scroll += (want - g.scroll) * .4f; if (std::fabs(want - g.scroll) < 1.5f) g.scroll = want; const int sx = int(std::lround(g.scroll));
  static KeptCanvas ground; static uint64_t kept = 0; if (!ground.there()) kept = 0; Canvas &still = ground.sized(Wide, High); uint64_t key = mix(mix(mix(14695981039346656037ull, uint64_t(uint32_t(sx))), uint64_t(n)), uint64_t(g.cables) << 8 | uint64_t(g.cableGlow > 0) << 4); if (g.cables == 1) key = mix(key, uint64_t(sel) + 99); key = mix(key, uint64_t(outlets.jacks) << 8 | uint64_t(outlets.speakers)); for (int q : outlets.channel) key = mix(key, uint64_t(q)); for (auto &m : p.mod) key = mix(key, uint64_t(m.kind) << 33 | uint64_t(m.row) << 32 | m.uid); for (auto &q : p.cable) key = mix(key, uint64_t(uint8_t(q.from)) << 24 | uint64_t(uint8_t(q.out)) << 16 | uint64_t(uint8_t(q.to)) << 8 | uint8_t(q.in));
  auto at = [&](int k, const Spot &s) { return Spot{float(rack.x[size_t(k)] - sx) + s.x, float(Top + (p.mod[size_t(k)].row ? RowHigh : 0)) + s.y, s.r}; };
  auto seen = [&](int k) { const int x = rack.x[size_t(k)] - sx; return x < Wide && x + rack.w[size_t(k)] > 0; };
  auto from = [&](const UniCable &q) { return at(q.from, jackSpot(p.mod[size_t(q.from)].kind, true, q.out)); }; auto to = [&](const UniCable &q) { const int k = p.mod[size_t(q.to)].kind; return at(q.to, q.in >= UniKnob ? cvSpot(k, q.in - UniKnob) : jackSpot(k, false, q.in)); };
  if (key != kept) {
    kept = key; still.rect(0, 0, Wide, High, Ink);
    for (int row = 0; row < 2; ++row) { const int y = Top + row * RowHigh; for (int r : {y, y + RowHigh - 16}) { still.rect(0, r, Wide, 15, 0x1b1e22); still.rect(0, r, Wide, 2, 0x33383e); for (int x = 12 - ((sx % 26) + 26) % 26; x < Wide; x += 26) smoothDisc(still, float(x), float(r) + 8, 3, 0x050607); } }
    for (int k = 0; k < n; ++k) if (seen(k)) { const Canvas &f = face(p.mod[size_t(k)].kind); const int x0 = rack.x[size_t(k)] - sx, y0 = Top + (p.mod[size_t(k)].row ? RowHigh : 0); const int l = std::max(0, -x0), r = std::min(f.w, Wide - x0); for (int y = 0; y < f.h && y0 + y < High; ++y) std::memcpy(&still.pixels[size_t(y0 + y) * Wide + size_t(x0 + l)], &f.pixels[size_t(y) * size_t(f.w) + size_t(l)], size_t(r - l) * 4); }
    for (auto &q : p.cable) { const auto a = from(q), b = to(q); const uint32_t col = cableColour(p, q); if (q.in >= UniKnob) smoothDisc(still, b.x, b.y, 9, 0x000000); plug(still, a.x, a.y, a.r * .8f, col); plug(still, b.x, b.y, q.in >= UniKnob ? 8 : b.r * .8f, col); }
    const bool last = g.cableGlow > 0; int i = 0;
    for (auto &q : p.cable) { ++i; const bool mine = q.from == sel || q.to == sel; if (g.cables == 2 || (g.cables == 1 && !mine)) continue; const auto a = from(q), b = to(q); cable(still, a.x, a.y, b.x, b.y, cableColour(p, q), last ? .22f : .72f, q.in >= UniKnob ? 6 : 8, i); }
  }
  c.pixels = still.pixels;
  if (g.cableGlow > 0) { for (auto &q : p.cable) if (q.from == g.lastCable.from && q.out == g.lastCable.out && q.to == g.lastCable.to && q.in == g.lastCable.in) { const auto a = from(q), b = to(q); cable(c, a.x, a.y, b.x, b.y, cableColour(p, q), 1, 11, 3); smoothRing(c, a.x, a.y, 24, 4, Bone); smoothRing(c, b.x, b.y, 20, 4, Bone); } else for (auto &m : g.movedCables) if (q.from == m.from && q.out == m.out && q.to == m.to && q.in == m.in) { const auto a = from(q), b = to(q); cable(c, a.x, a.y, b.x, b.y, cableColour(p, q), 1, 9, 2); } g.cableGlow = std::max(0.f, g.cableGlow - .025f); }
  // what lives
  for (int k = 0; k < n; ++k) {
    if (!seen(k)) continue; const auto &m = p.mod[size_t(k)]; const auto &d = uniKind(m.kind); int v = -1; for (int j = 0; j < UniModulesMax; ++j) if (g.view.uid[size_t(j)] == m.uid) v = j; const bool here = k == sel; const float x0 = float(rack.x[size_t(k)] - sx), y0 = float(Top + (m.row ? RowHigh : 0)), W = float(rack.w[size_t(k)]);
    for (int q = 0; q < d.params; ++q) {
      const auto s = at(k, knobSpot(m.kind, q)); const float set = m.v[size_t(q)], now = v >= 0 && g.playing ? g.view.knob[size_t(v)][size_t(q)] : set; const float a = (-.75f + 1.5f * now) * Pi, sa = std::sin(a), ca = -std::cos(a);
      smoothLine(c, s.x + sa * s.r * .3f, s.y + ca * s.r * .3f, s.x + sa * s.r * .86f, s.y + ca * s.r * .86f, s.r > 40 ? 6 : 4.5f, d.look == 1 ? 0x101215 : Bone);
      if (std::fabs(now - set) > .015f) { const float b = (-.75f + 1.5f * set) * Pi; smoothDisc(c, s.x + std::sin(b) * (s.r + 5), s.y - std::cos(b) * (s.r + 5), 3.6f, d.colour); }
      for (auto &t : p.stick) if (t.mod == k && t.knob == q) smoothRing(c, s.x, s.y, s.r + 10, 2.5f, Bone);   // (the right stick's)
      if (here && q == g.knob) { smoothRing(c, s.x, s.y, s.r + 13, 5, UniverseAccent); }
      if (m.kind == UkSeq && v >= 0 && int(g.view.step[size_t(v)]) == q && g.playing) smoothDisc(c, s.x, s.y, s.r * .34f, 0xff5a3c);
    }
    const float lamp = v >= 0 ? std::clamp(std::fabs(g.view.lamp[size_t(v)]) * 1.3f, 0.f, 1.f) : 0; smoothDisc(c, x0 + W - 28, y0 + 14, 6, 0x000000); smoothDisc(c, x0 + W - 28, y0 + 14, 4.6f, blend(0x2a1512, 0xff5a3c, lamp));
    if (picture(m.kind)) {
      const float px = x0 + 20, py = y0 + 56, pw = W - 40, ph = 90;
      if (m.kind == UkScope) { float lx = px, ly = py + ph / 2; for (int i = 0; i < 96; ++i) { const float nx = px + pw * float(i) / 95, ny = py + ph / 2 - std::clamp(g.view.scope[size_t(i)], -1.f, 1.f) * ph * .46f; if (i) smoothLine(c, lx, ly, nx, ny, 2.6f, 0x60ff90); lx = nx; ly = ny; } }
      else if (m.kind == UkOut) {   // a meter a speaker; more than four in two columns
        const int all = e.inParliament() ? 2 : std::max(2, outlets.speakers), across = all > 4 ? 2 : 1, rows = (all + across - 1) / across, bars = across == 2 ? 8 : 18; const bool many = all > 2; const float high = many ? (ph + 4) / float(rows) : 40, top = many ? 0.f : 12.f, number = many ? 28.f : 0.f, wide = pw / float(across), bar = (wide - number - (across == 2 ? 6 : 0)) / float(bars);
        for (int s = 0; s < all; ++s) { const float bx = px + float(s / rows) * wide, by = py + top + float(s % rows) * high; if (many) ending(c, bx + 18, by + high * .5f + 5, 24, std::to_string(outlets.channel[size_t(s)]), 19, Pale); const float q = std::sqrt(std::clamp(many ? g.view.speaker[size_t(s)] : s ? g.view.right : g.view.left, 0.f, 1.f)); for (int i = 0; i < bars; ++i) { const float at = float(i) / float(bars); c.rect(int(bx + number + float(i) * bar), int(by), int(bar) - 3, many ? int(high) - 5 : 28, at < q ? at > .84f ? 0xff5a3c : at > .67f ? 0xf0b030 : 0x40c880 : 0x14181c); } } }
      else { const int steps = std::clamp(int(uniValue(d.p[m.kind == UkEuclid ? 0 : 1], m.v[m.kind == UkEuclid ? 0 : 1])), 1, 32), per = steps > 16 ? (steps + 1) / 2 : steps, rows = steps > 16 ? 2 : 1; const float cw = pw / float(per); for (int i = 0; i < steps; ++i) { const bool on = v >= 0 && (g.view.pattern[size_t(v)] >> i & 1), play = v >= 0 && g.playing && int(g.view.step[size_t(v)]) == i; const float bx = px + float(i % per) * cw, bh = rows == 2 ? 40.f : 64.f, by = py + (rows == 2 ? float(i / per) * 46 : 13); c.rect(int(bx + 1), int(by), std::max(3, int(cw) - 3), int(bh), play ? Bone : on ? d.colour : 0x1c2126); } }
    }
    if (here) smoothFrame(c, x0 + 1, y0 + 1, W - 2, float(RowHigh) - 2, 4, 4, UniverseAccent);
  }
  // the strip on top: what plays, how loud, the knob chosen and where it stands
  c.rect(0, 0, Wide, Top, 0x000000); if (g.playing) smoothShape(c, {{14, 10}, {14, 36}, {38, 23}}, UniverseAccent); else smoothBox(c, 14, 12, 22, 22, 3, Ash);
  text(c, 52, 33, 500, n <= 1 ? "EMPTY RACK" : uniRecipeName(p.recipe), 28, Bone); if (g.building) ending(c, 640, 33, 90, std::to_string(p.cable.size()), 30, UniverseAccent);
  if (n) { const auto &d = uniKind(p.mod[size_t(sel)].kind); if (d.params) { const int q = std::clamp(g.knob, 0, d.params - 1); ending(c, 1010, 34, 170, uniValueText(d.p[size_t(q)], p.mod[size_t(sel)].v[size_t(q)]), 31, Bone); ending(c, 830, 33, 180, d.p[size_t(q)].name, 25, UniverseAccent); } }
  (void)e;
}
void drawBank(Canvas &c, const UniverseState &g, bool snaps) {
  const uint32_t accent = UniverseAccent; text(c, 24, 64, 600, snaps ? "SNAPSHOTS" : "SESSIONS", 46, accent); const int active = snaps ? g.activeSnap : g.activeSession; if (active >= 0) ending(c, snaps ? 1000 : 850, 64, 240, std::to_string(active + 1), 46, Bone);
  if (!snaps) { smoothBox(c, 885, 18, 115, 72, 6, g.sessionNew ? dimmed(accent, .35f) : Panel); smoothLine(c, 924, 54, 960, 54, 6, g.sessionNew ? Bone : accent); smoothLine(c, 942, 36, 942, 72, 6, g.sessionNew ? Bone : accent); if (g.sessionNew) smoothFrame(c, 885, 18, 115, 72, 6, 4, accent); }
  for (int k = 0; k < 64; ++k) {
    const float x = 24 + float(k % 8) * 123, y = 106 + float(k / 8) * 82, w = 115, h = 74; const bool on = k == (snaps ? g.snapSlot : g.sessionSlot) && !(g.sessionNew && !snaps), full = snaps ? bool(g.snap[size_t(k)]) : g.sessionState[size_t(k)] == 1, now = full && k == active;
    smoothBox(c, x, y, w, h, 6, full ? now || !snaps ? dimmed(accent, .32f) : Panel : Well); if (on) smoothFrame(c, x, y, w, h, 6, 4, accent); const bool map = snaps && full;
    centre(c, x + w / 2, map ? y + 30 : y + h / 2 + 11, w - 8, std::to_string(k + 1), map ? 28 : 32, on ? Bone : full ? 0xd8dcdf : 0x3a4048);
    if (map) { const auto r = rackOf(g.snap[size_t(k)]->patch); const auto &p = g.snap[size_t(k)]->patch; const float s = (w - 20) / float(std::max(1, r.length)); for (size_t m = 0; m < p.mod.size(); ++m) c.rect(int(x + 10 + float(r.x[m]) * s), int(y + 39 + (p.mod[m].row ? 15 : 0)), std::max(2, int(float(r.w[m]) * s) - 1), 12, uniKind(p.mod[m].kind).colour); if (g.snap[size_t(k)]->playing) smoothBox(c, x + 10, y + h - 6, w - 20, 4, 2, Bone); }
  }
}
void drawSettings(Canvas &c, const Editor &e, const UniverseState &g) {
  const uint32_t accent = UniverseAccent; const bool hosted = e.inParliament(); const int tabs = hosted ? 1 : int(UniSettingsTabs), tab = std::clamp(g.settingsTab, 0, tabs - 1); text(c, 24, 78, 480, hosted ? "TRACK" : tab == UstSpeakers ? "SPEAKERS" : tab == UstReverb ? "REVERB" : "SETTINGS", 46, accent);
  if (tabs > 1) for (int t = 0; t < tabs; ++t) { const float x = 594 + float(t) * 138; static const char *const tabNames[] = {"SETUP", "VERB", "SPKR"}; smoothBox(c, x, 34, 130, 56, 6, t == tab ? accent : Panel); centre(c, x + 65, 71, 122, tabNames[t], 26, t == tab ? 0x0b0d11 : Ash); }
  if (tab == UstSpeakers) { float meters[SpeakerOutputs]; for (int k = 0; k < SpeakerOutputs; ++k) meters[k] = speakerMeters()[size_t(k)].load(std::memory_order_relaxed); drawSpeakersTab(c, e.speakerMap, g.outboxField, accent, meters, 112, true); return; }
  const bool verb = tab == UstReverb;   // (the tab's rows are the REVERB's fields, SETUP's the settings)
  int f[8]{}; const int n = verb ? UniReverbFields : uniSettingFields(hosted, f); const float h = (636 - 12 * float(n - 1)) / float(n); static const char *const names[] = {"CABLE BY CABLE", "LEVEL", "EVOLVE", "CROSSFADE", "ROOT", "SCALE", "PAN", "DELAY", "REVERB", "REVERB"};
  for (int k = 0; k < n; ++k) {
    const bool on = k == std::clamp(verb ? g.reverbField : g.settingsField, 0, n - 1); const float y = 120 + float(k) * (h + 12), b = y + h / 2 + 13; smoothBox(c, 24, y, 976, h, 6, on ? Lit : Panel); if (on) smoothFrame(c, 24, y, 976, h, 6, 3, accent); text(c, 56, b, 330, verb ? uniReverbName(k) : names[f[k]], 34, on ? accent : Ash); std::string v; float q = -9; bool bi = false;
    if (verb) { UniReverb r = g.reverb; q = float(uniReverbField(r, k)) * .01f; }
    else switch (f[k]) { case UsfMaster: q = float(g.reverb.level) * .01f; break; case UsfBuild: v = g.building ? "ON" : "OFF"; break; case UsfLevel: q = g.level; break; case UsfEvolve: q = g.patch.evolve; break; case UsfFade: { char t[16]; std::snprintf(t, sizeof t, "%.1f s", double(g.fade)); v = t; break; } case UsfRoot: v = noteName(60 + g.root).substr(0, 2); break; case UsfScale: v = scaleName(g.scale); break; case UsfPan: q = g.pan; bi = true; break; case UsfDelay: q = g.delaySend; break; default: q = g.reverbSend; }
    if (q < -5) { ending(c, 968, b + 3, 560, v, 42, on ? Bone : Pale); continue; }
    const int z = int(std::lround(q * 100)); ending(c, 540, b + 3, 150, bi ? z == 0 ? "CENTRE" : (z < 0 ? "L " : "R ") + std::to_string(std::abs(z)) : std::to_string(z) + "%", 42, on ? Bone : Pale); const uint32_t col = on ? accent : dimmed(accent, .5f); smoothBox(c, 570, y + h / 2 - 9, 400, 18, 9, Line); if (bi) { const float mid = 770, to = mid + 200 * q; if (std::fabs(q) > .01f) smoothBox(c, std::min(mid, to), y + h / 2 - 9, std::fabs(to - mid), 18, 4, col); c.rect(769, int(y + h / 2 - 13), 3, 26, Bone); } else if (q > 0) smoothBox(c, 570, y + h / 2 - 9, std::max(18.f, 400 * q), 18, 9, col);
  }
}
} // namespace

void drawUniverseUI(Canvas &screen, const Editor &e) {
  if (!e.universe) { screen.rect(0, 0, screen.w, screen.h, Ink); return; }
  static KeptCanvas sheet; const bool same = screen.w == Wide && screen.h == High; Canvas &own = same ? sheet.c : sheet.sized(Wide, High); Canvas &c = same ? screen : own; auto &g = *e.universe;
  if (e.page == Page::UniverseRack) drawRack(c, e, g); else { c.rect(0, 0, Wide, High, 0x07090c); if (e.page == Page::UniverseSettings) drawSettings(c, e, g); else drawBank(c, g, e.page == Page::UniverseSnapshots); }
  const bool rack = e.page == Page::UniverseRack, stick = e.universeStickBig && !g.patch.stick.empty(); int row = 0; if (rack && !g.patch.mod.empty()) row = g.patch.mod[size_t(std::clamp(g.selected, 0, int(g.patch.mod.size()) - 1))].row;
  if (rack && g.confirmRemove && !g.patch.mod.empty()) { const float y = row ? 130 : 494; smoothBox(c, 152, y, 720, 190, 8, 0x0b0d10); smoothFrame(c, 152, y, 720, 190, 8, 5, Danger); centre(c, 512, y + 74, 660, "REMOVE", 40, Ash); centre(c, 512, y + 144, 660, std::string(uniKind(g.patch.mod[size_t(std::clamp(g.selected, 0, int(g.patch.mod.size()) - 1))].kind).name) + "?", 62, Bone); }
  else if (stick) {   // the right stick being turned: its knob, big, over the row the hand is not on
    constexpr float x = 512, r = 138, reach = 2.4f; const float y = rack ? float(Top + (row ? 0 : RowHigh)) + RowHigh / 2 : 384, turn = std::clamp(g.patch.stickTurn, -1.f, 1.f), a = turn * reach;
    auto arc = [&](float from, float to, float thick, uint32_t col) { const int n = std::max(1, int(std::fabs(to - from) * 24)); for (int k = 0; k < n; ++k) { const float a0 = from + (to - from) * float(k) / float(n), a1 = from + (to - from) * float(k + 1) / float(n); smoothLine(c, x + std::sin(a0) * (r - 8), y - std::cos(a0) * (r - 8), x + std::sin(a1) * (r - 8), y - std::cos(a1) * (r - 8), thick, col); } };
    smoothDisc(c, x, y, r + 24, 0x0b0d10); smoothRing(c, x, y, r + 24, 4, UniverseAccent); arc(-reach, reach, 10, Line); if (std::fabs(turn) > .001f) arc(0, a, 14, Bone); smoothDisc(c, x, y, r - 32, Panel);
    smoothLine(c, x + std::sin(a) * 18, y - std::cos(a) * 18, x + std::sin(a) * (r - 48), y - std::cos(a) * (r - 48), 14, Bone); smoothDisc(c, x, y, 12, Bone);
  }
  else if (!e.notice.empty()) {   // over the row the hand is not on
    const bool detail = e.noticeDetailSerial == e.noticeSerial && !e.noticeDetail.empty(); const float h = detail ? 170 : 108, w = rack ? 720 : 976, x = (Wide - w) / 2, y = rack ? float(Top + (row ? 0 : RowHigh)) + (RowHigh - h) / 2 : High - h - 14;
    smoothBox(c, x, y, w, h, 8, 0x0b0d10); smoothFrame(c, x, y, w, h, 8, 4, UniverseAccent); if (detail) { text(c, x + 34, y + 54, w - 68, e.notice, 34, Ash); text(c, x + 34, y + 136, w - 68, e.noticeDetail, 72, Bone); } else centre(c, 512, y + h / 2 + 20, w - 40, e.notice, 56, Bone);
  }
  if (!same) for (int y = 0; y < screen.h; ++y) for (int x = 0; x < screen.w; ++x) screen.pixels[size_t(y) * size_t(screen.w) + size_t(x)] = own.pixels[size_t(y * High / screen.h) * Wide + size_t(x * Wide / screen.w)];
}
} // namespace amalthea
