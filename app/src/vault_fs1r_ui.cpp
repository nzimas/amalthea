// SPDX-License-Identifier: GPL-3.0-or-later
// The FS1R's panel. The instrument is a box a rack unit high with a small display and four knobs; here everything it holds is on the
// front: a face for what is played and its formant sequence, one for what the operators share, one for the filter, one for an operator at
// a time, eight voiced and eight unvoiced. ENTER on an operator's control goes to the same control of the next one.
#include "vault_fs1r.hpp"
#include "kept_canvas.hpp"
#include "vault_fs1r_core.hpp"
#include "vault_ui.hpp"
#include <cstring>
namespace amalthea {
using namespace vault_look;
namespace {
constexpr uint32_t Face = 0x0a0b0c, Edge = 0x32363a, Print = 0xf0f1f2, Key = 0x1b1e21, Glass = 0x10160a, Glow = 0xb9e45a, Deep = 0x2b3a14, Dim = 0x8a9098, Noise = 0x7fd3c8;
constexpr float RowY[5] = {354, 442, 530, 618, 706}, Tall = 64;   // the middle of each row
enum Faces { FcPlay, FcVoice, FcFilter, FcVoiced, FcUnvoiced, FcCount };
struct Run { int section, first, count, row; float x0, x1; const char *head; float lead = 1; };   // (lead: how much wider its first key is, where a name goes)
const std::vector<Run> Runs[FcCount] = {
  {{FsPlay, FpVolume, 9, 0, 12, 1012, "PLAY"}, {FsPlay, FpKeys, 3, 1, 12, 340, "KEYS"}, {FsPlay, FpPortaTime, 1, 1, 346, 440, ""}, {FsPlay, FpVelDepth, 2, 1, 450, 644, "VELOCITY"}, {FsPlay, FpPan, 3, 1, 654, 1012, "PLACE"}, {FsPlay, FpWheel, 4, 2, 12, 506, "WHEEL"}, {FsPlay, FpTouch, 4, 2, 518, 1012, "TOUCH"}, {FsSequence, FqWhich, 13, 3, 12, 1012, "FORMANT SEQUENCE", 1.9f}, {FsSequence, FqVoiced, 8, 4, 12, 506, "RUNS THE VOICED"}, {FsSequence, FqUnvoiced, 8, 4, 518, 1012, "RUNS THE UNVOICED"}},
  {{FsAlgorithm, FaAlgorithm, 2, 0, 12, 240, "ALGORITHM"}, {FsAlgorithm, FaCorrect, 8, 0, 252, 1012, "CARRIERS TURNED DOWN"}, {FsLfo, FlWave1, 7, 1, 12, 676, "LFO 1", 1.3f}, {FsLfo, FlWave2, 4, 1, 688, 1012, "LFO 2", 1.3f}, {FsPitch, 0, 12, 2, 12, 1012, "PITCH ENVELOPE"}, {FsControl, 0, 10, 3, 12, 1012, "WHAT FORMANT MOVES"}, {FsControl, 10, 10, 4, 12, 1012, "WHAT FM MOVES"}},
  {{FsFilter, FfOn, 7, 2, 12, 1012, "FILTER"}, {FsFilter, FfDepth, 9, 3, 12, 1012, "ENVELOPE"}, {FsFilter, FfAttackVel, 6, 4, 12, 1012, "MODULATION"}},
  {{FsVoiced, VoLevel, 4, 1, 12, 390, "SPECTRUM"}, {FsVoiced, VoFixed, 7, 1, 402, 1012, "FREQUENCY"}, {FsVoiced, VoHold, 10, 2, 12, 1012, "ENVELOPE"}, {FsVoiced, VoBreak, 5, 3, 12, 556, "BY KEY"}, {FsVoiced, VoPitch0, 4, 3, 568, 1012, "FREQUENCY ENVELOPE"}, {FsVoiced, VoVelLevel, 2, 4, 12, 224, "VELOCITY"}, {FsVoiced, VoLfoAmp, 3, 4, 236, 562, "LFO 1"}, {FsVoiced, VoBiasLevel, 3, 4, 574, 900, "UNDER CONTROL"}, {FsVoiced, VoTrack, 1, 4, 912, 1012, "SEQ"}},
  {{FsUnvoiced, UnLevel, 6, 2, 12, 670, "FREQUENCY"}, {FsUnvoiced, UnWidth, 3, 2, 682, 1012, "BAND"}, {FsUnvoiced, UnHold, 11, 3, 12, 1012, "ENVELOPE"}, {FsUnvoiced, UnPitch0, 4, 4, 12, 372, "FREQUENCY ENVELOPE"}, {FsUnvoiced, UnVelLevel, 2, 4, 384, 556, "VELOCITY"}, {FsUnvoiced, UnLfoAmp, 2, 4, 568, 740, "LFO 1"}, {FsUnvoiced, UnBiasLevel, 3, 4, 752, 1012, "UNDER CONTROL"}}};
struct Spot { float x, y, w; };
int faceOf(int section) { return section <= FsSequence ? FcPlay : section < FsFilter ? FcVoice : section == FsFilter ? FcFilter : section < FsUnvoiced ? FcVoiced : FcUnvoiced; }
int sectionOf(int k) { return vaultFs1r().param[k].section; }
int family(int section) { return section >= FsUnvoiced ? FsUnvoiced : section >= FsVoiced ? FsVoiced : section; }
Spot spotOf(int k) { const int s = sectionOf(k), q = k - fs1rAt(s, 0); for (auto &a : Runs[faceOf(s)]) if (a.section == family(s) && q >= a.first && q < a.first + a.count) { const float one = (a.x1 - a.x0 + 5) / (float(a.count - 1) + a.lead), w = q == a.first ? one * a.lead : one, x = q == a.first ? a.x0 : a.x0 + one * (float(q - a.first - 1) + a.lead); return {x + (w - 5) / 2, RowY[a.row], w - 5}; } return {512, 400, 60}; }
int shown[2] = {};   // the voiced and the unvoiced operator last on the panel
int value(const float *v, int s, int c) { const int k = fs1rAt(s, c); return fs1rWhole(k, v[k]); }
void head(Canvas &c, float x0, float x1, float y, const char *s) { smoothLine(c, x0, y, x1, y, 1.6f, Edge); if (!*s) return; const float w = smoothWidth(s, 19); smoothBox(c, x0 + 10, y - 9, w + 14, 18, 0, Face); smoothText(c, x0 + 17, y + 7, s, 19, Print); }
void glass(Canvas &c, float x, float y, float w, float h) { smoothBox(c, x, y, w, h, 6, Glass); smoothFrame(c, x, y, w, h, 6, 2, Edge); }
void button(Canvas &c, const VaultState &g, int k, bool hot, float glow, bool stuck, bool dead) {
  const Spot s = spotOf(k); const auto &q = vaultFs1r().param[k]; const float x = s.x - s.w / 2, y = s.y - Tall / 2; smoothBox(c, x, y, s.w, Tall, 5, hot ? VaultAccent : blend(Key, VaultAccent, glow * .6f)); smoothFrame(c, x, y, s.w, Tall, 5, 1.6f, hot ? VaultAccent : 0x43474b);
  centre(c, s.x, y + 25, s.w - 6, q.label, 20, hot ? 0x0b0d10 : dead ? Dim : Print); centre(c, s.x, y + 53, s.w - 6, vaultValueText(g.patch, k), 24, hot ? 0x0b0d10 : dead ? 0x5f7434 : Glow); if (stuck) smoothFrame(c, x - 2, y - 2, s.w + 4, Tall + 4, 7, 3, Bone);
}
// ---- pictures
void dot(Canvas &c, float x, float y, bool on) { smoothDisc(c, x, y, on ? 8 : 5, on ? VaultAccent : Print); }
void algorithm(Canvas &c, const float *v, float x, float y, float w, float h, int hot, bool words) {   // carriers at the bottom, what modulates them above
  const auto &way = fs1r::routes().row[1][value(v, FsAlgorithm, FaAlgorithm)]; int depth[8]; for (int &d : depth) d = -1; for (int o = 0; o < 8; ++o) if (way.out[o]) depth[o] = 0;
  for (int turn = 0; turn < 8; ++turn) for (int o = 0; o < 8; ++o) if (depth[o] >= 0) for (int m = 0; m < 8; ++m) if (way.in[o] >> m & 1 && m != o && depth[m] < depth[o] + 1 && depth[o] < 7) depth[m] = depth[o] + 1;
  int deep = 0; for (int o = 0; o < 8; ++o) { if (depth[o] < 0) depth[o] = 0; deep = std::max(deep, depth[o]); } float px[8], py[8]; const float size = std::min({w / 9.5f, h / (float(deep + 1) * 1.45f), 40.f});
  float place[8]; int n = 0; for (int o = 0; o < 8; ++o) if (!depth[o]) place[o] = float(n++); for (int d = 1; d <= deep; ++d) { float last = -9; for (int o = 0; o < 8; ++o) if (depth[o] == d) { float sum = 0; int m = 0; for (int t = 0; t < 8; ++t) if (way.in[t] >> o & 1 && depth[t] == d - 1) { sum += place[t]; ++m; } float at = m ? sum / float(m) : 0; at = std::max(at, last + 1); place[o] = last = at; } }
  float low = 99, high = -99; for (float p : place) { low = std::min(low, p); high = std::max(high, p); } const float step = std::min(size * 1.7f, high > low ? (w - size) / (high - low) : 0); for (int o = 0; o < 8; ++o) { px[o] = x + w / 2 + (place[o] - (low + high) / 2) * step; py[o] = y + h - size * .75f - float(depth[o]) * (deep ? std::min(size * 1.55f, (h - size * 1.4f) / float(deep)) : 0); }
  for (int o = 0; o < 8; ++o) { for (int m = 0; m < 8; ++m) if (way.in[o] >> m & 1) smoothLine(c, px[m], py[m], px[o], py[o], std::max(1.2f, size * .08f), dimmed(Glow, .65f)); if (way.out[o]) smoothLine(c, px[o], py[o], px[o], y + h - 1, std::max(1.2f, size * .08f), Glow); }
  if (way.reads >= 0 && way.writes >= 0) { const float a = px[way.reads], b = py[way.reads] - size * .8f, e = px[way.writes] + size * .72f; smoothLine(c, a, py[way.reads], a, b, 1.6f, Print); smoothLine(c, a, b, e, b, 1.6f, Print); smoothLine(c, e, b, e, py[way.writes], 1.6f, Print); smoothLine(c, e, py[way.writes], px[way.writes], py[way.writes], 1.6f, Print); }
  for (int o = 0; o < 8; ++o) { const bool live = fs1rHeard(v, true, o), on = o == hot; smoothBox(c, px[o] - size / 2, py[o] - size / 2, size, size, 3, on ? VaultAccent : live ? Deep : Glass); smoothFrame(c, px[o] - size / 2, py[o] - size / 2, size, size, 3, 1.5f, on ? VaultAccent : live ? Glow : 0x4a5a2a); if (words) centre(c, px[o], py[o] + size * .33f, size, std::to_string(o + 1), size * .85f, on ? 0x0b0d10 : live ? Print : 0x5f7434); }
}
float across(double hz) { return std::clamp(float(std::log2(std::max(1., hz) / 40) / 9), 0.f, 1.f); }   // 40 Hz .. 20 kHz
void ruler(Canvas &c, float x, float y, float w, float h) { for (int hz : {100, 1000, 10000}) { const float a = x + across(hz) * w; smoothLine(c, a, y, a, y + h, 1.2f, Deep); smoothText(c, a + 4, y + 15, hz == 100 ? "100" : hz == 1000 ? "1 k" : "10 k", 17, 0x6f8a3c); } }
void sequence(Canvas &c, const float *v, float x, float y, float w, float h, bool words) {   // eight formants across the time it takes, as bright as they are loud; the noise's beneath
  const auto q = fs1rSequence(value(v, FsSequence, FqWhich) - 1); if (!q.frames) return; const fs1r::Fseq f(q.head, q.frames); const int step = std::max(1, int(float(q.frames) / w * 3)); const float one = w / float(q.frames);
  for (int u = 1; u >= 0; --u) for (int o = 0; o < 8; ++o) for (int i = 0; i + 1 < q.frames; i += step) { const uint8_t *a = q.head + 32 + 50 * i; const int hi = u ? a[2 + 24 + o] : a[2 + o], lo = u ? a[2 + 32 + o] : a[2 + 8 + o], lv = u ? a[2 + 40 + o] : a[2 + 16 + o]; const float loud = std::clamp(1.1f - float(lv) / 80, 0.f, 1.f); if (loud < .05f) continue; const double hz = 440 * std::exp2(((hi << 7 | lo) * 2 - 26861) / 1024.); smoothBox(c, x + float(i) * one, y + h - across(hz) * h, std::max(1.5f, one * float(step)), u ? 2.f : 1.6f + 2 * loud, 0, blend(Glass, u ? Noise : Glow, loud)); }
  if (words) { auto mark = [&](int k, uint32_t col) { const float a = x + float(std::min(value(v, FsSequence, k), q.frames - 1)) * one; smoothLine(c, a, y, a, y + h, 2, col); }; if (value(v, FsSequence, FqPlay) == 1) { const float a = x + v[fs1rAt(FsSequence, FqScratch)] * w; smoothLine(c, a, y, a, y + h, 3, VaultAccent); } else { mark(FqStart, Print); mark(FqLoopA, VaultAccent); mark(FqLoopB, VaultAccent); } }
}
void envelope(Canvas &c, const float *l, const float *t, float x, float y, float w, float h, const int *lk, const int *tk, int at, bool both) {   // five levels, four times
  smoothLine(c, x, both ? y + h / 2 : y + h, x + w, both ? y + h / 2 : y + h, 1.4f, Deep); float px = x, py = y + h - l[0] * h; for (int i = 0; i < 4; ++i) { if (i == 3) { smoothLine(c, px, py, px + w * .1f, py, 3, Glow); px += w * .1f; } const float nx = px + 3 + t[i] * w * .215f, ny = y + h - l[i + 1] * h; smoothLine(c, px, py, nx, ny, 3, Glow); if (!i && lk[0] >= 0) dot(c, px, py, at == lk[0]); px = nx; py = ny; dot(c, px, py, at == tk[i] || at == lk[i + 1]); }
}
void operatorEnvelope(Canvas &c, const float *v, int s, bool un, float x, float y, float w, float h, int at) {
  const int t1 = un ? int(UnT1) : int(VoT1), l1 = un ? int(UnL1) : int(VoL1); float l[5], t[4]; int lk[5] = {-1}, tk[4]; for (int i = 0; i < 4; ++i) { tk[i] = fs1rAt(s, t1 + 2 * i); lk[i + 1] = fs1rAt(s, l1 + 2 * i); t[i] = v[tk[i]]; l[i + 1] = v[lk[i + 1]]; } l[0] = l[4]; envelope(c, l, t, x, y, w, h, lk, tk, at, false);
}
struct Trace { std::array<uint8_t, 70> of{}; std::vector<float> y; };
const std::vector<float> &heard(const float *v, int o) {   // the operator alone, as the engine makes it: a few turns of it at C 4
  static std::array<Trace, 8> kept; static fs1r::Synth<fs1r::Fast> s; FsMemory m = fs1rStart(); const int first = fs1rAt(FsVoiced + o, 0); for (int k = 0; k < FsVoicedControls; ++k) fs1rWrite(m, first + k, fs1rWhole(first + k, v[first + k])); uint8_t *p = m.voice + 112 + 62 * o; for (int i = 8; i < 22; ++i) p[i] = uint8_t(i < 10 ? 50 : i < 15 ? (i > 11 ? 99 : 0) : 0); p[22] = 99; p[24] = p[25] = 0; auto &k = kept[size_t(o)]; std::array<uint8_t, 70> now{}; std::memcpy(now.data(), p, 35); now[69] = 1; if (now == k.of) return k.y; k.of = now;
  if (o) m.voice[112 + 22] = 0; m.voice[0x2c] = 87; for (int a = 0; a < 88; ++a) if (fs1r::routes().row[1][a].out[o] && !fs1r::routes().row[1][a].in[o]) { m.voice[0x2c] = uint8_t(a); break; } m.part[7] = 0;
  s = fs1r::Synth<fs1r::Fast>(); std::memcpy(s.V.raw, m.voice, 608); std::memcpy(s.part, m.part, 52); std::memcpy(s.common, m.common, 80); s.changed(); s.noteOn(1, 60, 100, 0); constexpr int Turns = 3, N = 552; std::vector<float> l(size_t(4096 + 64)), r = l; for (int i = 0; i + 16 <= 4096; i += 16) s.render(l.data() + i, r.data() + i, 16);
  size_t from = 2400; for (size_t i = from; i < from + 200; ++i) if (l[i - 1] <= 0 && l[i] > 0) { from = i; break; } k.y.assign(l.begin() + long(from), l.begin() + long(from) + N); (void)Turns; float most = 1e-9f; for (float a : k.y) most = std::max(most, std::fabs(a)); for (float &a : k.y) a /= most; return k.y;
}
void wave(Canvas &c, const float *v, int o, float x, float y, float w, float h, uint32_t col, float thick) { const auto &q = heard(v, o); const int n = std::max(24, int(w / 2)); float px = x, py = y + h / 2; for (int i = 0; i < n; ++i) { const float a = q[size_t(i) * (q.size() - 1) / size_t(n - 1)], nx = x + w * float(i) / float(n - 1), ny = y + h / 2 - a * h * .47f; if (i) smoothLine(c, px, py, nx, ny, thick, col); px = nx; py = ny; } }
void band(Canvas &c, const float *v, int o, float x, float y, float w, float h, uint32_t col, float thick) {   // where an unvoiced operator's noise lies, and how wide
  const int s = FsUnvoiced + o; const int mode = value(v, s, UnMode); const double hz = mode ? fs1rHertz(v, fs1rAt(FsVoiced + o, VoCoarse)) * (fs1rFrequencyFixed(v, o) ? 1 : 261.6) : fs1rHertz(v, fs1rAt(s, UnCoarse)); const float at = across(hz), wide = .012f + .3f * std::pow(float(value(v, s, UnWidth)) / 99, 1.6f), edge = 1.5f + .5f * float(value(v, s, UnSkirt)); float px = x, py = y + h; const int n = std::max(30, int(w / 4));
  for (int i = 0; i <= n; ++i) { const float a = float(i) / float(n), d = std::fabs(a - at) / wide, k = 1 / (1 + std::pow(d, edge)) + .25f * float(value(v, s, UnReso)) / 7 * std::exp(-d * d * 60), nx = x + a * w, ny = y + h - std::min(1.f, k * .8f) * h; if (i) { smoothLine(c, nx, y + h, nx, ny, std::max(1.f, w / float(n) * .5f), dimmed(col, .28f)); smoothLine(c, px, py, nx, ny, thick, col); } px = nx; py = ny; }
}
void filter(Canvas &c, const float *v, float x, float y, float w, float h) {   // the engine's own filter, asked for its curve
  const int type = value(v, FsFilter, FfType); fs1r::Filter f; const double cut = value(v, FsFilter, FfCutoff); f.setup(type, 17.4 * std::exp2(cut / 12), value(v, FsFilter, FfReso) - 16); static std::array<int, 3> was{-1, -1, -1}; static std::array<float, 90> curve{}; const std::array<int, 3> now{type, int(cut), value(v, FsFilter, FfReso)};
  if (now != was) { was = now; constexpr int N = 8192; std::vector<double> r(N); r[0] = 1; f.clear(); f.run(r.data(), 1., N); for (size_t i = 0; i < curve.size(); ++i) { const double hz = 40 * std::exp2(9. * double(i) / double(curve.size() - 1)), t = 2 * M_PI * std::min(hz, 21000.) / 48000; double a = 0, b = 0; for (int k = 0; k < N; ++k) { a += r[size_t(k)] * std::cos(t * k); b += r[size_t(k)] * std::sin(t * k); } curve[i] = float(20 * std::log10(std::hypot(a, b) + 1e-6)); } }
  const bool on = value(v, FsFilter, FfOn); float px = 0, py = 0; for (size_t i = 0; i < curve.size(); ++i) { const float nx = x + w * float(i) / float(curve.size() - 1), ny = std::clamp(y + h * (.3f - curve[i] / 60), y, y + h); if (i && (ny < y + h || py < y + h)) smoothLine(c, px, py, nx, ny, 3, on ? Glow : 0x4a5a2a); px = nx; py = ny; }
}
void lfo(Canvas &c, int shape, float speed, float x, float y, float w, float h, bool live) {
  const float turns = 1.5f + speed * 6; float px = x, py = y + h / 2; const int n = int(w / 2); for (int i = 0; i <= n; ++i) { const float t = float(i) / float(n) * turns, f = t - std::floor(t); float a; switch (shape) { case 0: a = 1 - 4 * std::fabs(f - .5f); break; case 1: a = 1 - 2 * f; break; case 2: a = 2 * f - 1; break; case 3: a = f < .5f ? 1.f : -1.f; break; case 4: a = std::sin(2 * Pi * f); break; default: a = float((uint32_t(t) * 2654435761u >> 8 & 255)) / 127.5f - 1; } const float nx = x + w * float(i) / float(n), ny = y + h / 2 - a * h * .42f; if (i) smoothLine(c, px, py, nx, ny, 2.4f, live ? Glow : 0x4a5a2a); px = nx; py = ny; }
}
void caption(Canvas &c, float x, float y, const char *s) { smoothText(c, x, y, s, 19, dimmed(Glow, .8f)); }
void panel(Canvas &c, const Editor &, VaultState &g) {
  smoothBox(c, 0, 46, Wide, High - 46, 0, 0x000000); smoothBox(c, 4, 48, 1016, 716, 8, Face); smoothFrame(c, 4, 48, 1016, 716, 8, 2, Edge); const auto &m = vaultFs1r(); const auto &t = g.patch; const float *v = t.v.data(); g.at = std::clamp(g.at, 0, m.params - 1); const int k = g.at, s = sectionOf(k), face = faceOf(s), local = k - fs1rAt(s, 0); if (face == FcVoiced) shown[0] = s - FsVoiced; if (face == FcUnvoiced) shown[1] = s - FsUnvoiced;
  auto stuck = [&](int id) { for (auto &q : t.stick) if (q.param == id) return true; return false; };
  // the display: what is in hand
  glass(c, 14, 58, 560, 108); text(c, 28, 90, 532, m.param[k].name, 25, Glow); ending(c, 560, 152, 400, vaultValueText(t, k), 62, Glow); for (int i = 0; i < 16; ++i) smoothBox(c, 28 + float(i) * 8, 122, 6, 30, 1, blend(Deep, Glow, std::sqrt(std::clamp(g.view.voice[size_t(i)], 0.f, 1.f))));
  // its faces: three, and one for each operator
  static const char *const tab[] = {"PLAY", "VOICE", "FILTER"}; for (int i = 0; i < 3; ++i) { const float x = 584 + float(i) * 92; const bool on = i == face; smoothBox(c, x, 58, 88, 34, 5, on ? VaultAccent : Key); smoothFrame(c, x, 58, 88, 34, 5, 1.6f, on ? VaultAccent : 0x43474b); centre(c, x + 44, 84, 80, tab[i], 24, on ? 0x0b0d10 : Print); }
  smoothText(c, 866, 74, "YAMAHA", 19, Print); smoothText(c, 866, 93, "FS1R", 20, Glow);
  for (int u = 0; u < 2; ++u) for (int o = 0; o < 8; ++o) { const float x = 616 + float(o) * 49.5f, y = u ? 133.f : 97.f; if (!o) smoothText(c, 588, y + 25, u ? "U" : "V", 25, u ? Noise : Glow); const bool on = face == FcVoiced + u && o == shown[u], live = fs1rHeard(v, !u, o); smoothBox(c, x, y, 46, 33, 5, on ? VaultAccent : live ? Deep : Key); smoothFrame(c, x, y, 46, 33, 5, 1.5f, on ? VaultAccent : live ? (u ? Noise : Glow) : 0x43474b); centre(c, x + 23, y + 25, 40, std::to_string(o + 1), 25, on ? 0x0b0d10 : live ? Print : 0x5a6068); }
  const int seq = value(v, FsSequence, FqWhich);
  switch (face) {
    case FcPlay:
      glass(c, 14, 174, 716, 128); if (seq) sequence(c, v, 22, 182, 700, 112, true); else { int n = 0; for (int o = 0; o < 8; ++o) n += fs1rHeard(v, true, o); float x = 24; const float one = n ? 696 / float(n) : 0; for (int o = 0; o < 8; ++o) if (fs1rHeard(v, true, o)) { wave(c, v, o, x + 4, 200, one - 12, 94, Glow, 2.2f); smoothText(c, x + 4, 197, std::to_string(o + 1), 20, dimmed(Glow, .8f)); x += one; } }
      glass(c, 738, 174, 272, 128); algorithm(c, v, 748, 180, 252, 116, -1, true); break;
    case FcVoice: {
      glass(c, 14, 174, 380, 128); algorithm(c, v, 24, 180, 360, 116, -1, true); glass(c, 402, 174, 300, 128); lfo(c, value(v, FsLfo, FlWave1), v[fs1rAt(FsLfo, FlSpeed1)], 412, 194, 280, 46, !m.idle(v, fs1rAt(FsLfo, FlSpeed1))); lfo(c, value(v, FsLfo, FlWave2), v[fs1rAt(FsLfo, FlSpeed2)], 412, 250, 280, 46, !m.idle(v, fs1rAt(FsLfo, FlSpeed2))); caption(c, 412, 194, "1"); caption(c, 412, 254, "2");
      glass(c, 710, 174, 300, 128); float l[5], tt[4]; int lk[5], tk[4]; for (int i = 0; i < 5; ++i) { lk[i] = fs1rAt(FsPitch, FgL0 + 2 * i); l[i] = v[lk[i]]; if (i < 4) { tk[i] = fs1rAt(FsPitch, FgT1 + 2 * i); tt[i] = v[tk[i]]; } } envelope(c, l, tt, 728, 190, 264, 96, lk, tk, k, true); caption(c, 722, 197, "PITCH"); break; }
    case FcFilter: { glass(c, 14, 174, 600, 304); ruler(c, 24, 182, 580, 288); filter(c, v, 24, 190, 580, 272); glass(c, 622, 174, 388, 304); static const int L[] = {FfL0, FfL1, FfL2, FfL3, FfL0}, Ts[] = {FfT1, FfT2, FfT3, FfT4}; float l[5], tt[4]; int lk[5], tk[4]; for (int i = 0; i < 5; ++i) { lk[i] = fs1rAt(FsFilter, L[i]); l[i] = v[lk[i]]; if (i < 4) { tk[i] = fs1rAt(FsFilter, Ts[i]); tt[i] = v[tk[i]]; } } envelope(c, l, tt, 644, 214, 344, 230, lk, tk, k, true); caption(c, 636, 200, "ENVELOPE"); break; }
    case FcVoiced: {
      const int o = shown[0]; glass(c, 14, 174, 420, 216); wave(c, v, o, 24, 200, 400, 180, Glow, 3); caption(c, 26, 199, "ALONE, AT C 4"); glass(c, 442, 174, 312, 216); operatorEnvelope(c, v, s, false, 460, 216, 276, 156, k); caption(c, 454, 199, "ENVELOPE"); glass(c, 762, 174, 248, 216); algorithm(c, v, 770, 182, 232, 200, o, true); break; }
    case FcUnvoiced: { const int o = shown[1]; glass(c, 14, 174, 600, 304); ruler(c, 24, 182, 580, 288); band(c, v, o, 24, 204, 580, 266, Noise, 3); glass(c, 622, 174, 388, 304); operatorEnvelope(c, v, s, true, 644, 224, 344, 230, k); caption(c, 636, 200, "ENVELOPE"); break; }
  }
  (void)local; for (auto &a : Runs[face]) { const int section = a.section == FsVoiced || a.section == FsUnvoiced ? s : a.section; head(c, a.x0, a.x1, RowY[a.row] - 43, a.head); for (int i = 0; i < a.count; ++i) { const int id = fs1rAt(section, a.first + i); button(c, g, id, id == k, g.lit[size_t(id)], stuck(id), m.idle(v, id)); } }
}
void portrait(Canvas &c, float x, float y, float w, float h) {   // the whole of it, small, with a sound on it
  static KeptCanvas card; Canvas &small = card.c; static bool there = false; if (small.w != int(w) || small.h != int(h) || there != fs1rThere()) {
    there = fs1rThere(); VaultState g; g.patch.machine = VmFs1r; vaultRecall(g.patch, VmFs1r, 0); g.at = fs1rAt(FsPlay, FpFormant); const int was[2] = {shown[0], shown[1]}; Canvas big(Wide, High); Editor e; panel(big, e, g); shown[0] = was[0]; shown[1] = was[1]; small = Canvas(int(w), int(h)); const float top = 48, tall = 720, scale = std::min(w / 1024.f, h / tall), ox = (w - 1024 * scale) / 2, oy = (h - tall * scale) / 2, step = 1 / scale;
    for (int j = 0; j < int(h); ++j) for (int i = 0; i < int(w); ++i) { const float u = (float(i) - ox) * step, t = (float(j) - oy) * step; uint32_t &o = small.pixels[size_t(j) * size_t(small.w) + size_t(i)]; o = 0xff07090c; if (u < 0 || t < 0 || u >= 1024 || t >= tall) continue; float s[3]{}, n = 0; for (float b = 0; b < step; b += 1) for (float a = 0; a < step; a += 1) { const int px = std::min(1023, int(u + a)), py = std::min(767, int(top + t + b)); const uint32_t q = big.pixels[size_t(py) * Wide + size_t(px)]; for (int k = 0; k < 3; ++k) s[k] += float(q >> (8 * k) & 255); n += 1; } o = 0xff000000u | uint32_t(s[2] / n) << 16 | uint32_t(s[1] / n) << 8 | uint32_t(s[0] / n); }
  }
  for (int j = 0; j < small.h; ++j) std::memcpy(&c.pixels[size_t(int(y) + j) * Wide + size_t(x)], &small.pixels[size_t(j) * size_t(small.w)], size_t(small.w) * 4);
}
void thumb(Canvas &c, const VaultPatch &p, float x, float y, float w, float h) {   // its formant sequence, or its algorithm with the operators it uses
  const float *v = p.v.data(); if (value(v, FsSequence, FqWhich) && fs1rThere()) sequence(c, v, x, y, w, h, false); else algorithm(c, v, x, y, w, h, -1, false);
}
} // namespace
void fs1rPlace(int k, float &x, float &y) { const Spot s = spotOf(std::clamp(k, 0, vaultFs1r().params - 1)); x = s.x; y = std::min(s.y, 440.f); }
int fs1rRow(int k, int d) {   // the row above or below on the same face, at the nearest place; round at the ends
  const Spot at = spotOf(k); const int s = sectionOf(k), face = faceOf(s); std::vector<float> rows; for (auto &a : Runs[face]) if (rows.empty() || rows.back() != RowY[a.row]) rows.push_back(RowY[a.row]); int r = 0; const int n = int(rows.size()); for (int i = 0; i < n; ++i) if (at.y == rows[size_t(i)]) r = i; const float to = rows[size_t((r + d % n + n) % n)]; int best = k; float near = 1e9f;
  for (auto &a : Runs[face]) if (RowY[a.row] == to) for (int i = 0; i < a.count; ++i) { const int id = fs1rAt(a.section == FsVoiced || a.section == FsUnvoiced ? s : a.section, a.first + i); const float q = std::fabs(spotOf(id).x - at.x); if (q < near) { near = q; best = id; } } return best;
}
int fs1rPress(int k) {   // ENTER: the same control of the next operator; on the other faces, to the next face
  const int s = sectionOf(k), c = k - fs1rAt(s, 0); if (s >= FsUnvoiced) return fs1rAt(FsUnvoiced + (s - FsUnvoiced + 1) % 8, c); if (s >= FsVoiced) return fs1rAt(FsVoiced + (s - FsVoiced + 1) % 8, c);
  switch (faceOf(s)) { case FcPlay: return fs1rAt(FsAlgorithm, FaAlgorithm); case FcVoice: return fs1rAt(FsFilter, FfCutoff); default: return fs1rAt(FsVoiced, VoLevel); }
}
const VaultLook vaultFs1rLook = {panel, portrait, thumb};
} // namespace amalthea
