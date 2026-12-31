// SPDX-License-Identifier: GPL-3.0-or-later
// The K5000's panel. The instrument has twelve knobs and a small display, and thousands of values behind it; here they are pictures the hand
// goes through. A face for the whole (its knobs, all its sources), four for a source: its harmonics with their envelopes, its formant filter
// with what moves it, filter, amplifier and LFO, and where it lies. ENTER on a source's control goes to the same control of the next source.
#include "vault_k5000.hpp"
#include "kept_canvas.hpp"
#include "vault_k5000_core.hpp"
#include "vault_ui.hpp"
namespace amalthea {
using namespace vault_look;
namespace {
constexpr uint32_t Face = 0x08090b, Edge = 0x32363a, Print = 0xf0f1f2, Key = 0x1b1e21, Glass = 0x0e1218, Dim = 0x8a9098, Off = 0x3c434c;
constexpr uint32_t Hue[KSources] = {0xf0a040, 0x58c4e8, 0x9fd85a, 0xe8709a, 0xb08cf0, 0xe8dc6a};   // a source's colour wherever it is
enum Faces { FcPlay, FcHarmonics, FcFormant, FcShape, FcSource, FcCount };
enum Shape : uint8_t { Dial, Plate, Zone, Spot };       // a knob, a key with a word on it, a part of a picture, a point of a curve
struct Item { int kind, control; float x, y, w, h; Shape shape; };   // (the middle of it)
int value(const float *v, int section, int c) { const int k = k5At(section, c); return k5Whole(k, v[k]); }
int sectionOf(int k) { return vaultK5000().param[k].section; }
int kindOf(int s) { return s == KsPlay ? int(KsPlay) : KsSource + (s - KsSource) % KsEach; }
int sourceOf(int s) { return s == KsPlay ? -1 : (s - KsSource) / KsEach; }
int faceOf(int s) { switch (kindOf(s)) { case KsPlay: return FcPlay; case KsHarmonics: return FcHarmonics; case KsFormant: return FcFormant; case KsSource: case KsHand: return FcSource; default: return FcShape; } }
// ---- where things are
constexpr float BarX = 20, BarW = 984, SpecY = 178, SpecH = 300, FormY = 178, FormH = 292;
constexpr float ZoneX[] = {0, 74, 148, 262, 410, 590, 780, 984};   // the harmonics' zones, the low ones wide: 1, 2, 3-4, 5-8 ..
float barAt(int h) { const int z = k5ZoneOf(h), first = z < 2 ? z + 1 : (1 << (z - 1)) + 1, many = z < 2 ? 1 : 1 << (z - 1); return BarX + ZoneX[z] + (ZoneX[z + 1] - ZoneX[z]) * float(h - first) / float(many); }
struct Box { float x, y, w, h; };
constexpr Box FormEnv{14, 520, 500, 236}, CutEnv{352, 194, 300, 158}, AmpEnv{14, 396, 638, 158}, PitchEnv{14, 594, 400, 164};
float level(float l, const Box &b) { return b.y + b.h - 18 - l * (b.h - 44); }
std::vector<Item> layout(int face) {
  std::vector<Item> q; auto dials = [&](int kind, std::initializer_list<int> c, float x, float y, float step, Shape s = Dial) { for (int k : c) { q.push_back({kind, k, x + step / 2, y, step - 8, s == Dial ? 104.f : 62.f, s}); x += step; } };
  switch (face) {
    case FcPlay: dials(KsPlay, {KpCutoff, KpResonance, KpAttack, KpDecay, KpRelease, KpVelocity}, 214, 500, 133); dials(KsPlay, {KpLow, KpHigh, KpEvenOdd, KpBias, KpDepth, KpSpeed}, 214, 616, 133); q.push_back({KsPlay, KpVolume, 112, 560, 170, 200, Dial}); dials(KsPlay, {KpLevel, KpPatch, KpKeys, KpAm, KpPorta, KpPortaTime}, 14, 722, 166, Plate); break;
    case FcHarmonics: {
      for (int z = 0; z < 7; ++z) q.push_back({KsHarmonics, KhZone + z, BarX + (ZoneX[z] + ZoneX[z + 1]) / 2, SpecY + SpecH / 2, ZoneX[z + 1] - ZoneX[z] - 4, SpecH, Zone});
      dials(KsHarmonics, {KhSoft, KhLoud, KhEnvelope}, 430, 520, 194, Plate); dials(KsHarmonics, {KhAttack, KhDecay, KhRelease, KhEvenOdd, KhGain}, 430, 614, 116); dials(KsHarmonics, {KhVelocity, KhCurve, KhKeyGain}, 430, 714, 116); dials(KsHarmonics, {KhGroup, KhMorph}, 778, 716, 116, Plate); break; }
    case FcFormant: {
      for (int z = 0; z < 8; ++z) q.push_back({KsFormant, KfZone + z, BarX + BarW * (float(z) + .5f) / 8, FormY + FormH / 2, BarW / 8 - 4, FormH, Zone});
      for (int i = 0; i < 4; ++i) { const float x = FormEnv.x + 40 + float(i) * 118; q.push_back({KsFormant, KfT1 + 2 * i, x, FormEnv.y + FormEnv.h - 26, 52, 30, Spot}); q.push_back({KsFormant, KfL1 + 2 * i, x + 56, FormEnv.y + 30, 52, 30, Spot}); }
      dials(KsFormant, {KfBands}, 524, 520, 194, Plate); dials(KsFormant, {KfBy, KfLoop}, 720, 520, 146, Plate); dials(KsFormant, {KfBias, KfDepth, KfVelocity, KfKey}, 524, 616, 122); dials(KsFormant, {KfSwing, KfSpeed}, 524, 714, 122); dials(KsFormant, {KfShape}, 770, 716, 242, Plate); break; }
    case FcShape: {
      dials(KsFilter, {KcOn, KcMode}, 660, 212, 117, Plate); q.push_back({KsFilter, KcLevel, 953, 212, 110, 62, Plate}); dials(KsFilter, {KcCutoff, KcReso, KcDepth}, 660, 310, 117); dials(KsFilter, {KcKey, KcVelocity, KcCurve, KcVelDepth}, 14, 0, 0);   // (its last four stand under the curve)
      for (int i = 0; i < 4; ++i) q[q.size() - 4 + size_t(i)] = {KsFilter, std::array<int, 4>{KcKey, KcVelocity, KcCurve, KcVelDepth}[size_t(i)], 55 + float(i) * 82, 326, 78, 50, Plate};
      static const int cx[] = {KcA, KcT1, KcL1, KcT2, KcL2, KcR}, ax[] = {KaA, KaT1, KaL1, KaT2, KaL2, KaR}; for (int i = 0; i < 6; ++i) { const bool up = i == 2 || i == 4; q.push_back({KsFilter, cx[i], CutEnv.x + 28 + float(i) * 48, up ? CutEnv.y + 28 : CutEnv.y + CutEnv.h - 22, 46, 26, Spot}); q.push_back({KsAmp, ax[i], AmpEnv.x + 58 + float(i) * 104, up ? AmpEnv.y + 28 : AmpEnv.y + AmpEnv.h - 22, 70, 26, Spot}); }
      dials(KsAmp, {KaVelocity, KaCurve, KaKey}, 660, 442, 117); dials(KsAmp, {KaVelAttack, KaVelRelease}, 660, 526, 175, Plate); dials(KsLfo, {KLfoSpeed, KLfoVibrato, KLfoGrowl, KLfoTremolo}, 396, 640, 154); dials(KsLfo, {KLfoWave, KLfoDelay, KLfoFade, KLfoSlower}, 396, 728, 154, Plate); break; }
    case FcSource: {
      dials(KsSource, {KoOn}, 14, 220, 150, Plate); dials(KsSource, {KoPanType}, 14, 290, 150, Plate); dials(KsSource, {KoVolume, KoPan, KoDelay, KoCoarse, KoFine}, 176, 254, 140); dials(KsSource, {KoFixed}, 880, 220, 132, Plate); dials(KsSource, {KoTouch}, 880, 290, 132, Plate);
      q.push_back({KsSource, KoLow, 180, 512, 320, 36, Spot}); q.push_back({KsSource, KoHigh, 520, 512, 320, 36, Spot}); dials(KsSource, {KoVeloType, KoVeloAt}, 700, 500, 156, Plate);
      static const int px[] = {KoPitch0, KoPitchT1, KoPitch1, KoPitchT2}; for (int i = 0; i < 4; ++i) q.push_back({KsSource, px[i], PitchEnv.x + 52 + float(i) * 98, i % 2 ? PitchEnv.y + PitchEnv.h - 22 : PitchEnv.y + 30, 84, 28, Spot});
      for (int h = 0; h < 8; ++h) q.push_back({KsHand, h, 424 + (float(h % 4) + .5f) * 147, h < 4 ? 638.f : 726.f, 139, 62, Plate}); break; }
    default: break;
  }
  return q;
}
const std::vector<Item> &items(int face) { static const std::array<std::vector<Item>, FcCount> all = [] { std::array<std::vector<Item>, FcCount> a; for (int f = 0; f < FcCount; ++f) a[size_t(f)] = layout(f); return a; }(); return all[size_t(face)]; }
const Item &itemOf(int k) { const int s = sectionOf(k), c = k - k5At(s, 0), kind = kindOf(s); for (auto &i : items(faceOf(s))) if (i.kind == kind && i.control == c) return i; static const Item none{0, 0, 512, 400, 60, 60, Plate}; return none; }
int shown = 0;                                          // the source last on the panel
// ---- its pictures
const uint8_t *of(const float *v, int s, int section, int c, int library) { const auto l = k5Library(library); return l.data + size_t(std::clamp(value(v, k5Sec(s, section), c), 0, l.count - 1)) * size_t(l.size); }
float loudOf(const float *v, int s, int h, bool hard) { const uint8_t *l = of(v, s, KsHarmonics, hard ? KhLoud : KhSoft, 0); const int x = l[h - 1]; if (!x) return 0; const int eo = value(v, k5Sec(s, KsHarmonics), KhEvenOdd); return std::clamp((float(x + value(v, k5Sec(s, KsHarmonics), KhZone + k5ZoneOf(h)) - ((h % 2 ? eo < 0 : eo > 0) ? std::abs(eo) : 0)) - 40) / 87, .012f, 1.f); }
float mostOf(const float *v, int s, int h) {   // where the levels are in the envelopes: the highest its harmonic comes to
  if (!value(v, k5Sec(s, KsHarmonics), KhMorph)) return std::max(loudOf(v, s, h, true), loudOf(v, s, h, false));   // (a patch that velocity does not move leaves the loud ones empty)
  const uint8_t *e = of(v, s, KsHarmonics, KhEnvelope, 2) + 8 * (h - 1); int m = 0; for (int i = 0; i < 3; ++i) m = std::max(m, e[2 * i + 1] & 63); return float(m) / 63;
}
float bandOf(const float *v, int s, int b) { const int x = of(v, s, KsFormant, KfBands, 1)[b]; return x ? std::clamp(float(x + value(v, k5Sec(s, KsFormant), KfZone + b / 16)) / 127, 0.f, 1.f) : 0; }
void glass(Canvas &c, float x, float y, float w, float h) { smoothBox(c, x, y, w, h, 6, Glass); smoothFrame(c, x, y, w, h, 6, 2, Edge); }
void head(Canvas &c, float x0, float x1, float y, const char *s) { smoothLine(c, x0, y, x1, y, 1.6f, Edge); const float w = smoothWidth(s, 20); smoothBox(c, x0 + 10, y - 9, w + 14, 18, 0, Face); smoothText(c, x0 + 17, y + 7, s, 20, Print); }
void bars(Canvas &c, const float *v, int s, float x, float y, float w, float h, uint32_t col) { const float one = w / 64; for (int k = 1; k <= 64; ++k) { const float a = mostOf(v, s, k); if (a > .02f) smoothBox(c, x + float(k - 1) * one, y + h * (1 - a), std::max(1.f, one * .72f), h * a, 0, col); } }
struct Course { std::array<uint16_t, 5> key{}; std::array<std::array<uint8_t, 96>, 64> loud{}; };
const Course &course(const float *v, int s) {   // how loud each harmonic is from the key's start, held 4 s and let go: the times are the chip's
  static std::array<Course, KSources> kept; auto &q = kept[size_t(s)]; const int sec = k5Sec(s, KsHarmonics); const std::array<uint16_t, 5> now{uint16_t(value(v, sec, KhEnvelope) + 1), uint16_t(value(v, sec, KhAttack) + 200), uint16_t(value(v, sec, KhDecay) + 200), uint16_t(value(v, sec, KhRelease) + 200), 1}; if (now == q.key) return q; q.key = now; const auto &env = k5000::curves().env; const uint8_t *e = of(v, s, KsHarmonics, KhEnvelope, 2);
  const auto time = [&](float d, int rate) { if (d < 1) return 0.; uint32_t b; std::memcpy(&b, &d, 4); const int code = rate << 2 & 511; return double(uint64_t(b - (127u << 23)) << 3) / double((32 + (code & 31)) << (code >> 5)) / 44100; };
  for (int h = 0; h < 64; ++h, e += 8) {
    std::array<double, 4> long_{}; std::array<float, 4> to{}; float at = 0; for (int i = 0; i < 4; ++i) { const int rate = std::clamp(int(e[2 * i]) - (int(now[i == 0 ? 1 : i == 3 ? 3 : 2]) - 200), 0, 127); to[size_t(i)] = env[size_t(e[2 * i + 1] & 63)]; long_[size_t(i)] = time(std::fabs(to[size_t(i)] - at), rate); at = to[size_t(i)]; }
    for (int x = 0; x < 96; ++x) { const double t = .02 * std::exp2(double(x) / 95 * 9) - .02; double left = t; float from = 0, y = 0; int i = 0; for (; i < 3; ++i) { if (left < long_[size_t(i)]) { const float way = from - to[size_t(i)]; y = to[size_t(i)] + way * std::exp2(-float(left / long_[size_t(i)]) * std::log2(std::max(2.f, std::fabs(way) * 32768))); break; } left -= long_[size_t(i)]; from = to[size_t(i)]; } if (i == 3) y = from; q.loud[size_t(h)][size_t(x)] = uint8_t(std::clamp(y / env[63], 0.f, 1.f) * 255); }
  }
  return q;
}
void courses(Canvas &c, const float *v, int s, float x, float y, float w, float h, uint32_t col, int at) {   // harmonics upwards, time across
  const auto &q = course(v, s); const float ox = w / 96; const bool morph = value(v, k5Sec(s, KsHarmonics), KhMorph); for (int k = 0; k < 64; ++k) { const float own = morph ? 1 : std::max(loudOf(v, s, k + 1, true), loudOf(v, s, k + 1, false)); if (own <= .02f) continue; const float y0 = y + h * (1 - float(std::log2(double(k + 2))) / 6.03f), y1 = y + h * (1 - float(std::log2(double(k + 1))) / 6.03f), tall = std::max(1.2f, y1 - y0 - 1); for (int t = 0; t < 96;) { int e = t + 1; const int a = q.loud[size_t(k)][size_t(t)] >> 3; while (e < 96 && q.loud[size_t(k)][size_t(e)] >> 3 == a) ++e; if (a) smoothBox(c, x + float(t) * ox, y0, float(e - t) * ox, tall, 0, blend(Glass, col, std::sqrt(float(a) / 31) * (.25f + .75f * own))); t = e; } } (void)at;
}
void curve(Canvas &c, const float *v, int s, float x, float y, float w, float h, uint32_t col, float thick) {   // the formant filter, where BIAS puts it: its bands are semitones
  const float shift = float(value(v, k5Sec(s, KsFormant), KfBias) - 64), one = w / 127; float px = 0, py = 0; for (int b = 0; b < 128; ++b) { const float at = float(b) + shift; if (at < 0 || at > 127) continue; const float a = bandOf(v, s, int(at)), nx = x + float(b) * one, ny = y + h * (1 - a); if (px > 0) { smoothBox(c, px, std::min(py, ny), one + .5f, y + h - std::min(py, ny), 0, blend(Glass, col, .3f)); smoothLine(c, px, py, nx, ny, thick, col); } px = nx; py = ny; }
}
void dot(Canvas &c, float x, float y, bool on, uint32_t col) { smoothDisc(c, x, y, on ? 10 : 6, on ? VaultAccent : col); }
struct Leg { float t, l; int tk, lk; };                 // how long, to where (0 .. 1), and whose controls they are
void course(Canvas &c, const std::vector<Leg> &q, float start, const Box &b, bool both, int at, uint32_t col, int sustainAfter) {
  const float x0 = b.x + 16, w = b.w - 32; float px = x0, py = level(start, b); if (both) smoothLine(c, x0, level(.5f, b), x0 + w, level(.5f, b), 1.4f, Off); const float one = w / (float(q.size()) + .6f); for (size_t i = 0; i < q.size(); ++i) { if (int(i) == sustainAfter) { smoothLine(c, px, py, px + one * .5f, py, 3, col); px += one * .5f; } const float nx = px + 4 + q[i].t * one, ny = level(q[i].l, b); smoothLine(c, px, py, nx, ny, 3.4f, at == q[i].tk ? VaultAccent : col); dot(c, nx, ny, at == q[i].lk || at == q[i].tk, Print); px = nx; py = ny; }
}
void wave(Canvas &c, int shape, float speed, float x, float y, float w, float h, uint32_t col) {
  const float turns = 1.5f + speed * 7; float px = x, py = y + h / 2; const int n = int(w / 2); for (int i = 0; i <= n; ++i) { const float t = float(i) / float(n) * turns, f = t - std::floor(t); float a; switch (shape) { case 0: a = f < .25f ? 4 * f : f < .75f ? 2 - 4 * f : 4 * f - 4; break; case 1: a = f < .5f ? 1.f : -1.f; break; case 2: a = 1 - 2 * f; break; case 3: a = std::sin(2 * Pi * f); break; default: a = float((uint32_t(t) * 2654435761u >> 8 & 255)) / 127.5f - 1; } const float nx = x + w * float(i) / float(n), ny = y + h / 2 - a * h * .42f; if (i) smoothLine(c, px, py, nx, ny, 2.8f, col); px = nx; py = ny; }
}
void filter(Canvas &c, const float *v, int s, float x, float y, float w, float h, uint32_t col) {   // two sections one after another, as the engine has them
  const int sec = k5Sec(s, KsFilter); const k5000::Laws laws; const bool off = value(v, sec, KcOn), high = value(v, sec, KcMode); const int r = value(v, sec, KcReso); static constexpr int Pair[8][2] = {{0, 0}, {1, 0}, {1, 1}, {2, 1}, {2, 2}, {3, 2}, {3, 3}, {3, 3}}; const double f0 = laws.cutoff * std::exp2(value(v, sec, KcCutoff) / 18.); float px = 0, py = 0;
  for (int i = 0; i <= 90; ++i) { const double hz = 40 * std::exp2(9. * i / 90), z = hz / f0; double g = 1; if (!off) for (int k = 0; k < 2; ++k) { const double q = laws.q[size_t(Pair[r][k])]; g *= (high ? z * z : 1) / std::sqrt((1 - z * z) * (1 - z * z) + z * z / (q * q)); } const float nx = x + w * float(i) / 90, ny = std::clamp(y + h * (.34f - float(20 * std::log10(g + 1e-6)) / 66), y, y + h); if (i && (ny < y + h || py < y + h)) smoothLine(c, px, py, nx, ny, 3.4f, off ? Off : col); px = nx; py = ny; }
}
// ---- its controls
void dial(Canvas &c, const VaultState &g, int k, const Item &i, bool hot, float glow, bool dead, uint32_t col) {
  const auto &q = vaultK5000().param[k]; const bool big = i.h > 150; const float r = big ? 62 : std::min(30.f, i.w * .28f), cy = i.y - (big ? 14 : 8), v = std::clamp(g.patch.v[size_t(k)], 0.f, 1.f); auto at = [&](float t) { return (-225 + 270 * t) * Pi / 180; }; const uint32_t lit = hot ? VaultAccent : dead ? Off : blend(col, VaultAccent, glow);
  smoothDisc(c, i.x, cy, r - 5, hot ? 0x3a3424 : Key); const float from = q.unit == VuBipolar ? .5f : 0; const int n = big ? 64 : 34; float px = 0, py = 0; for (int s = 0; s <= n; ++s) { const float t = float(s) / float(n), a = at(t), x = i.x + std::cos(a) * r, y = cy + std::sin(a) * r; const float m = t - .5f / float(n); if (s) smoothLine(c, px, py, x, y, big ? 9 : 5.5f, (m > std::min(from, v) && m < std::max(from, v)) ? lit : 0x262b31); px = x; py = y; }
  const float a = at(v); smoothLine(c, i.x + std::cos(a) * r * .3f, cy + std::sin(a) * r * .3f, i.x + std::cos(a) * r * .74f, cy + std::sin(a) * r * .74f, big ? 6 : 4, hot ? VaultAccent : dead ? Dim : Print);
  centre(c, i.x, cy + r + (big ? 22 : 13), i.w, q.label, big ? 30 : 21, hot ? VaultAccent : dead ? Dim : Print); if (!big) centre(c, i.x, cy - r - 5, i.w, vaultValueText(g.patch, k), 20, hot ? VaultAccent : dead ? Dim : lit); else centre(c, i.x, cy + r + 50, i.w, vaultValueText(g.patch, k), 26, lit);
}
void plate(Canvas &c, const VaultState &g, int k, const Item &i, bool hot, float glow, bool dead, uint32_t col) {
  const auto &q = vaultK5000().param[k]; const float x = i.x - i.w / 2, y = i.y - i.h / 2; smoothBox(c, x, y, i.w, i.h, 6, hot ? VaultAccent : blend(Key, VaultAccent, glow * .6f)); smoothFrame(c, x, y, i.w, i.h, 6, 1.6f, hot ? VaultAccent : 0x43474b); const float up = i.h < 56 ? 19 : 23; centre(c, i.x, y + up, i.w - 8, q.label, i.h < 56 ? 19 : 20, hot ? 0x0b0d10 : dead ? Dim : Print); centre(c, i.x, y + i.h - (i.h < 56 ? 8 : 10), i.w - 8, vaultValueText(g.patch, k), i.h < 56 ? 21 : 26, hot ? 0x0b0d10 : dead ? Dim : col);
}
void zone(Canvas &c, const VaultState &g, int k, const Item &i, bool hot, uint32_t col) {   // its own part of the picture: how much more or less of it
  const auto &q = vaultK5000().param[k]; const float x = i.x - i.w / 2, y = i.y - i.h / 2; const int by = k5Whole(k, g.patch.v[size_t(k)]); if (hot) smoothFrame(c, x, y + 2, i.w, i.h - 4, 6, 3, VaultAccent); centre(c, i.x, y + i.h - 9, i.w - 4, q.label, 21, hot ? VaultAccent : Dim); if (by || hot) centre(c, i.x, y + 26, i.w - 4, vaultValueText(g.patch, k), 22, hot ? VaultAccent : col);
}
void panel(Canvas &c, const Editor &, VaultState &g) {
  smoothBox(c, 0, 46, Wide, High - 46, 0, 0x000000); smoothBox(c, 4, 48, 1016, 716, 8, Face); smoothFrame(c, 4, 48, 1016, 716, 8, 2, Edge); const auto &m = vaultK5000(); const auto &t = g.patch; const float *v = t.v.data(); g.at = std::clamp(g.at, 0, m.params - 1); const int k = g.at, sec = sectionOf(k), face = faceOf(sec); if (sourceOf(sec) >= 0) shown = sourceOf(sec); const int s = shown; const uint32_t col = face == FcPlay ? 0xf0a040 : Hue[s];
  auto key = [&](int section, int control) { return k5At(section, control); };
  // the display, then the whole and its six sources, then a source's four faces
  glass(c, 14, 56, 452, 108); text(c, 28, 88, 424, m.param[k].name, 26, col); ending(c, 452, 150, 330, vaultValueText(t, k).empty() ? std::to_string(int(std::lround(v[k] * 100))) : vaultValueText(t, k), 58, Print); for (int i = 0; i < 16; ++i) smoothBox(c, 28 + float(i) * 6, 122, 4, 30, 1, blend(0x20262e, col, std::sqrt(std::clamp(g.view.voice[size_t(i)], 0.f, 1.f))));
  { const bool on = face == FcPlay; smoothBox(c, 476, 56, 78, 62, 6, on ? VaultAccent : Key); smoothFrame(c, 476, 56, 78, 62, 6, 1.6f, on ? VaultAccent : 0x43474b); centre(c, 515, 97, 70, "PLAY", 28, on ? 0x0b0d10 : Print); }
  for (int i = 0; i < KSources; ++i) { const float x = 562 + float(i) * 75; const bool on = face != FcPlay && i == s, live = k5On(v, i); smoothBox(c, x, 56, 71, 62, 6, on ? 0x2a2a20 : Key); smoothFrame(c, x, 56, 71, 62, 6, on ? 3 : 1.6f, on ? VaultAccent : live ? dimmed(Hue[i], .7f) : 0x2a2e33); if (live) bars(c, v, i, x + 5, 78, 62, 36, Hue[i]); smoothText(c, x + 6, 76, std::to_string(i + 1), 22, on ? VaultAccent : live ? Print : Off); }
  static const char *const tab[] = {"HARMONICS", "FORMANT", "FILTER + AMP", "SOURCE"}; for (int i = 0; i < 4; ++i) { const float x = 476 + float(i) * 134; const bool on = face == i + 1; smoothBox(c, x, 126, 130, 38, 5, on ? VaultAccent : Key); smoothFrame(c, x, 126, 130, 38, 5, 1.6f, on ? VaultAccent : 0x43474b); centre(c, x + 65, 153, 120, tab[i], 24, on ? 0x0b0d10 : face == FcPlay ? Dim : Print); }
  switch (face) {
    case FcPlay: {   // every source's harmonics through its formant filter, one behind another
      glass(c, 14, 174, 996, 258); int n = 0; for (int i = 0; i < KSources; ++i) n += k5On(v, i); int at = 0; const float tall = n > 1 ? 236 / (1 + float(n - 1) * .55f) : 236; for (int i = 0; i < KSources; ++i) if (k5On(v, i)) { const float y = 184 + float(at++) * tall * .55f; for (int h = 1; h <= 64; ++h) { const float a = mostOf(v, i, h); if (a <= .02f) continue; const float x = barAt(h), w = std::max(3.f, (h < 64 ? barAt(h + 1) - x : 6) - 3), top = y + tall * (1 - a); smoothBox(c, x - 1, top - 2, w + 2, tall * a + 2, 1, Glass); smoothBox(c, x, top, w, tall * a, 1, blend(Glass, Hue[i], .35f + .65f * a)); } } break; }
    case FcHarmonics: {
      glass(c, 14, 174, 996, SpecH + 8); const float base = SpecY + SpecH - 32, tall = SpecH - 66; const bool live = k5On(v, s), morph = value(v, sec, KhMorph); for (int h = 1; h <= 64; ++h) { const float x = barAt(h), w = std::max(3.f, (h < 64 ? barAt(h + 1) : BarX + BarW) - x - (h < 17 ? 8 : 4)), a = mostOf(v, s, h), b = morph ? a : loudOf(v, s, h, false); const float hi = std::max(a, b), lo = std::min(a, b); if (hi > 0) smoothBox(c, x + 2, base - tall * hi, w, tall * hi, 2, dimmed(live ? col : Dim, a >= b ? .95f : .4f)); if (lo > 0 && hi - lo > .005f) smoothBox(c, x + 2, base - tall * lo, w, tall * lo, 0, dimmed(live ? col : Dim, .6f)); }
      for (int z = 1; z < 7; ++z) smoothLine(c, BarX + ZoneX[z] - 2, base, BarX + ZoneX[z] - 2, base + 28, 1.4f, Off); glass(c, 14, 494, 402, 262); courses(c, v, s, 22, 502, 386, 246, live ? col : Dim, k); break; }
    case FcFormant: {
      glass(c, 14, 174, 996, FormH + 8); const float base = FormY + FormH - 32, tall = FormH - 66; const bool live = k5On(v, s); const uint32_t w = live ? col : Dim; const float one = BarW / 128; float px = 0, py = 0; for (int b = 0; b < 128; ++b) { const float a = bandOf(v, s, b), x = BarX + (float(b) + .5f) * one, y = base - tall * a; smoothBox(c, x - one / 2, y, one + .4f, base - y, 0, blend(Glass, w, .38f)); if (b) smoothLine(c, px, py, x, y, 3, w); px = x; py = y; }
      const int bias = value(v, sec, KfBias) - 64; for (int h = 1; h <= 16; ++h) { const float at = 60 + float(bias) + 12 * std::log2(float(h)); if (at < 0 || at > 127 || mostOf(v, s, h) <= .02f) continue; const float x = BarX + (at + .5f) * one; smoothLine(c, x, base, x, base - tall * bandOf(v, s, int(at)), 1.6f, Print); smoothDisc(c, x, base - tall * bandOf(v, s, int(at)), 4.5f, Print); }   // (the first harmonics of C 4 where they meet it)
      glass(c, FormEnv.x, FormEnv.y - 26, FormEnv.w, FormEnv.h + 26); if (value(v, sec, KfBy)) wave(c, std::array<int, 3>{0, 2, 4}[size_t(value(v, sec, KfShape))], v[key(sec, KfSpeed)], 28, 560, 470, 40 + 110 * v[key(sec, KfSwing)], w); else { std::vector<Leg> q; for (int i = 0; i < 4; ++i) { const int tk = key(sec, KfT1 + 2 * i), lk = key(sec, KfL1 + 2 * i); q.push_back({1 - v[tk], v[lk], tk, lk}); } course(c, q, .5f, FormEnv, true, k, value(v, sec, KfDepth) == 64 ? Dim : w, 3); } break; }
    case FcShape: {
      const int f = k5Sec(s, KsFilter), a = k5Sec(s, KsAmp), l = k5Sec(s, KsLfo); const bool live = k5On(v, s); const uint32_t w = live ? col : Dim; head(c, 14, 1010, 180, "FILTER"); glass(c, 14, CutEnv.y, 330, 100); filter(c, v, s, 22, CutEnv.y + 6, 314, 88, w); glass(c, CutEnv.x, CutEnv.y, CutEnv.w, CutEnv.h); const bool deep = value(v, f, KcDepth) != 64 && !value(v, f, KcOn);
      auto leg = [&](int x, int t, int to, float fixed) { const int tk = key(x, t); return Leg{v[tk], to < 0 ? fixed : v[key(x, to)], tk, to < 0 ? -1 : key(x, to)}; }; course(c, {leg(f, KcA, -1, 1), leg(f, KcT1, KcL1, 0), leg(f, KcT2, KcL2, 0), leg(f, KcR, -1, .5f)}, .5f, CutEnv, true, k, deep ? w : Dim, 3);
      head(c, 14, 1010, 380, "AMPLIFIER"); glass(c, AmpEnv.x, AmpEnv.y, AmpEnv.w, AmpEnv.h); course(c, {leg(a, KaA, -1, 1), leg(a, KaT1, KaL1, 0), leg(a, KaT2, KaL2, 0), leg(a, KaR, -1, 0)}, 0, AmpEnv, false, k, w, 3); head(c, 14, 1010, 578, "LFO"); glass(c, 14, 596, 370, 160); wave(c, value(v, l, KLfoWave), v[key(l, KLfoSpeed)], 24, 612, 350, 128, m.idle(v, key(l, KLfoSpeed)) ? Dim : w); break; }
    case FcSource: {
      const int o = k5Sec(s, KsSource); const uint32_t w = k5On(v, s) ? col : Dim; head(c, 14, 1010, 180, "SOURCE"); head(c, 14, 1010, 344, "KEYS"); glass(c, 14, 362, 670, 174); const int lo = value(v, o, KoLow), hi = value(v, o, KoHigh); const float one = 646.f / 75; int white = 0; for (int pass = 0; pass < 2; ++pass) { white = 0; for (int n = 0; n < 128; ++n) { const int p = n % 12; const bool black = p == 1 || p == 3 || p == 6 || p == 8 || p == 10, in = n >= lo && n <= hi; const float x = 26 + float(white) * one; if (black && pass) smoothBox(c, x - one * .32f, 372, one * .64f, 66, 0, in ? dimmed(w, .45f) : 0x15181c); if (!black && !pass) smoothBox(c, x, 372, one - 1, 112, 0, in ? w : 0x2a2e34); white += !black; } }
      const int fixedKey = value(v, o, KoFixed); if (fixedKey) smoothDisc(c, 26 + 646 * float(fixedKey) / 128, 470, 7, VaultAccent); text(c, 28, 526, 300, "FROM " + vaultValueText(t, key(o, KoLow)), 26, k == key(o, KoLow) ? VaultAccent : Print); ending(c, 672, 526, 300, "TO " + vaultValueText(t, key(o, KoHigh)), 26, k == key(o, KoHigh) ? VaultAccent : Print);
      if (value(v, o, KoVeloType)) { glass(c, 700, 366, 310, 90); const float at = 712 + 286 * float(value(v, o, KoVeloAt)) / 31; if (value(v, o, KoVeloType) == 1) smoothBox(c, at, 378, 998 - at, 66, 2, w); else smoothBox(c, 712, 378, at - 712, 66, 2, w); } else { glass(c, 700, 366, 310, 90); smoothBox(c, 712, 378, 286, 66, 2, dimmed(w, .7f)); }
      head(c, 14, 414, 574, "PITCH"); glass(c, PitchEnv.x, PitchEnv.y, PitchEnv.w, PitchEnv.h); { const int l0 = key(o, KoPitch0), t1 = key(o, KoPitchT1), l1 = key(o, KoPitch1), t2 = key(o, KoPitchT2); course(c, {{v[t1], v[l1], t1, l1}, {v[t2], .5f, t2, -1}}, v[l0], PitchEnv, true, k, w, 9); dot(c, PitchEnv.x + 16, level(v[l0], PitchEnv), k == l0, Print); } head(c, 424, 1010, 574, "WHEEL, THEN TOUCH"); break; }
  }
  auto stuck = [&](int id) { for (auto &q : t.stick) if (q.param == id) return true; return false; };
  for (auto &i : items(face)) { const int id = key(i.kind == KsPlay ? int(KsPlay) : k5Sec(s, i.kind), i.control); const bool hot = id == k, dead = m.idle(v, id); const float glow = g.lit[size_t(id)]; if (i.shape == Dial) dial(c, g, id, i, hot, glow, dead, col); else if (i.shape == Plate) plate(c, g, id, i, hot, glow, dead, col); else if (i.shape == Zone) zone(c, g, id, i, hot, col); if (stuck(id)) { if (i.shape == Spot) smoothBox(c, i.x - 12, i.y - 3, 24, 5, 2, Bone); else smoothFrame(c, i.x - i.w / 2 - 2, i.y - i.h / 2 - 2, i.w + 4, i.h + 4, 7, 3, Bone); } }
}
void portrait(Canvas &c, float x, float y, float w, float h) {   // the whole of it, small, with a sound on it
  static KeptCanvas card; Canvas &small = card.c; if (small.w != int(w) || small.h != int(h)) {
    VaultState g; g.patch.machine = VmK5000; vaultRecall(g.patch, VmK5000, 0); g.at = k5At(KsPlay, KpCutoff); const int was = shown; Canvas big(Wide, High); Editor e; panel(big, e, g); shown = was; small = Canvas(int(w), int(h)); const float top = 48, tall = 720, scale = std::min(w / 1024.f, h / tall), ox = (w - 1024 * scale) / 2, oy = (h - tall * scale) / 2, step = 1 / scale;
    for (int j = 0; j < int(h); ++j) for (int i = 0; i < int(w); ++i) { const float u = (float(i) - ox) * step, t = (float(j) - oy) * step; uint32_t &o = small.pixels[size_t(j) * size_t(small.w) + size_t(i)]; o = 0xff07090c; if (u < 0 || t < 0 || u >= 1024 || t >= tall) continue; float s[3]{}, n = 0; for (float b = 0; b < step; b += 1) for (float a = 0; a < step; a += 1) { const int px = std::min(1023, int(u + a)), py = std::min(767, int(top + t + b)); const uint32_t q = big.pixels[size_t(py) * Wide + size_t(px)]; for (int k = 0; k < 3; ++k) s[k] += float(q >> (8 * k) & 255); n += 1; } o = 0xff000000u | uint32_t(s[2] / n) << 16 | uint32_t(s[1] / n) << 8 | uint32_t(s[0] / n); }
  }
  for (int j = 0; j < small.h; ++j) std::memcpy(&c.pixels[size_t(int(y) + j) * Wide + size_t(x)], &small.pixels[size_t(j) * size_t(small.w)], size_t(small.w) * 4);
}
void thumb(Canvas &c, const VaultPatch &p, float x, float y, float w, float h) {   // its sources' harmonics, a colour each
  const float *v = p.v.data(); int n = 0, at = 0; for (int s = 0; s < KSources; ++s) n += k5On(v, s); if (!n) return; const float tall = h / float(n); for (int s = 0; s < KSources; ++s) if (k5On(v, s)) bars(c, v, s, x, y + tall * float(at++), w, tall - 2, Hue[s]); (void)curve;
}
} // namespace
void k5Place(int k, float &x, float &y) { const Item &i = itemOf(std::clamp(k, 0, vaultK5000().params - 1)); x = i.x; y = std::min(i.y, 440.f); }
int k5Row(int k, int d) {   // the nearest control above or below on the same face; round at the ends
  const Item &at = itemOf(k); const int sec = sectionOf(k), face = faceOf(sec), s = sourceOf(sec); const Item *best = nullptr, *far = nullptr; float near = 1e9f, end = 1e9f;
  for (auto &i : items(face)) { const float dy = (i.y - at.y) * float(d); if (dy > 24) { const float q = dy + 2.2f * std::max(0.f, std::fabs(i.x - at.x) - (i.w + at.w) * .3f) + .1f * std::fabs(i.x - at.x); if (q < near) { near = q; best = &i; } } const float e = i.y * float(d) + .3f * std::fabs(i.x - at.x); if (e < end) { end = e; far = &i; } }
  const Item &to = best ? *best : *far; return k5At(to.kind == KsPlay ? int(KsPlay) : k5Sec(s, to.kind), to.control);
}
int k5Press(int k) {   // ENTER: the same control of the next source; from the whole, to the first source that sounds
  const int sec = sectionOf(k); if (sec == KsPlay) return k5At(k5Sec(0, KsHarmonics), KhZone); return k5At(k5Sec((sourceOf(sec) + 1) % KSources, kindOf(sec)), k - k5At(sec, 0));
}
const VaultLook vaultK5000Look = {panel, portrait, thumb};
} // namespace amalthea
