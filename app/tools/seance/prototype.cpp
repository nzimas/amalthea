// SEANCE, a test of the planner (docs/research/EXPANSION-2026-12.md): one source, a family of transformations, a plan
// with returns and an ending, a montage. Every piece has a twin: the same events, sound for sound, at random times.
// Offline, on the Mac only, no part of the application. tools/seance/make.sh builds and runs it.
#include "../../src/harvest_dsp.hpp"
#include <algorithm>
#include <cmath>
#include <complex>
#include <cstdio>
#include <functional>
#include <map>
#include <string>
#include <vector>
using namespace amalthea::harvest;
using std::string; using std::vector;
constexpr int Sr = 44100; constexpr double Pi = 3.14159265358979;
static Rng R(1);
static double u(double a, double b) { return R.range(a, b); }
struct St { vector<float> l, r; size_t n() const { return l.size(); } double sec() const { return double(l.size()) / Sr; } void size(size_t k) { l.resize(k); r.resize(k); } };
static double db(double x) { return 20 * std::log10(std::max(1e-9, x)); }
static float lin(double d) { return float(std::pow(10, d / 20)); }

// ---- tools
static St load(const string &path) {
  vector<float> x; int rate = 0; string e; if (!readWav(path, x, rate, e) || rate != Sr) { fprintf(stderr, "%s: %s %d\n", path.c_str(), e.c_str(), rate); exit(1); }
  St s; for (size_t i = 0; i + 1 < x.size(); i += 2) { s.l.push_back(x[i]); s.r.push_back(x[i + 1]); } return s;
}
struct Svf { double a = 0, b = 0; double run(double x, double hz, int mode, double q = .707) { const double g = std::tan(Pi * std::min(hz, 20000.) / Sr), k = 1 / q, v0 = x, a1 = 1 / (1 + g * (g + k)), v3 = v0 - b, v1 = a1 * a + g * a1 * v3, v2 = b + g * a1 * a + g * g * a1 * v3; a = 2 * v1 - a; b = 2 * v2 - b; return mode == 0 ? v2 : mode == 1 ? v0 - k * v1 - v2 : v1 * k; } };
static void filter(St &s, double from, double to, int mode) { for (auto *c : {&s.l, &s.r}) { Svf f, h; const double n = double(c->size()); for (size_t i = 0; i < c->size(); ++i) { const double hz = from * std::pow(to / from, i / n); (*c)[i] = float(h.run(f.run((*c)[i], hz, mode), hz, mode)); } } }
static void fades(St &s, double in, double out, double power = 1) {
  const size_t a = std::min(s.n(), size_t(in * Sr)), b = std::min(s.n(), size_t(out * Sr));
  for (auto *c : {&s.l, &s.r}) { for (size_t i = 0; i < a; ++i) (*c)[i] *= float(std::pow(std::sin(Pi / 2 * i / a), 2 * power)); for (size_t i = 0; i < b; ++i) (*c)[c->size() - 1 - i] *= float(std::pow(std::sin(Pi / 2 * i / b), 2 * power)); }
}
static St cut(const St &s, double from, double len) { St o; const size_t a = std::min(s.n(), size_t(std::max(0., from) * Sr)), b = std::min(s.n(), a + size_t(len * Sr)); o.l.assign(s.l.begin() + long(a), s.l.begin() + long(b)); o.r.assign(s.r.begin() + long(a), s.r.begin() + long(b)); fades(o, .004, .02); return o; }
// loudness of what sounds: 50 ms blocks above 120 Hz, the louder third
static vector<double> blocks(const St &s, double ms = 50) { vector<double> v; Svf a, b; const size_t k = size_t(ms * Sr / 1000); double e = 0; size_t c = 0; for (size_t i = 0; i < s.n(); ++i) { const double x = a.run(s.l[i], 120, 1), y = b.run(s.r[i], 120, 1); e += x * x + y * y; if (++c == k) { v.push_back(std::sqrt(e / double(2 * k))); e = 0; c = 0; } } if (v.empty()) v.push_back(std::sqrt(e / double(std::max<size_t>(1, 2 * c)))); return v; }
static double loud(const St &s) { auto v = blocks(s); std::sort(v.rbegin(), v.rend()); const size_t k = std::max<size_t>(1, v.size() / 3); double e = 0; for (size_t i = 0; i < k; ++i) e += v[i] * v[i]; return db(std::sqrt(e / double(k))); }
static void gain(St &s, float g) { for (auto &x : s.l) x *= g; for (auto &x : s.r) x *= g; }
static void level(St &s, double to) { gain(s, lin(to - loud(s))); }
static void reverse(St &s) { std::reverse(s.l.begin(), s.l.end()); std::reverse(s.r.begin(), s.r.end()); }
// one fixed ratio, never a slide
static St transpose(const St &in, double semis) {
  St s = in; const double k = std::pow(2, semis / 12); if (k > 1) filter(s, 19000 / k, 19000 / k, 0);
  St o; o.size(size_t(s.n() / k)); auto at = [](const vector<float> &v, double p) { const long i = long(p); const double f = p - double(i); auto g = [&](long j) { return j < 0 || j >= long(v.size()) ? 0. : double(v[size_t(j)]); }; const double a = g(i - 1), b = g(i), c = g(i + 1), d = g(i + 2); return b + .5 * f * (c - a + f * (2 * a - 5 * b + 4 * c - d + f * (3 * (b - c) + d - a))); };
  for (size_t i = 0; i < o.n(); ++i) { o.l[i] = float(at(s.l, i * k)); o.r[i] = float(at(s.r, i * k)); } return o;
}
using C = std::complex<float>;
static void fft(vector<C> &a, bool inv) {
  const size_t n = a.size(); for (size_t i = 1, j = 0; i < n; ++i) { size_t b = n >> 1; for (; j & b; b >>= 1) j ^= b; j ^= b; if (i < j) std::swap(a[i], a[j]); }
  static std::map<size_t, vector<C>> tw; auto &t = tw[n]; if (t.empty()) for (size_t i = 0; i < n / 2; ++i) t.push_back(std::polar(1.f, float(-2 * Pi * double(i) / double(n))));
  for (size_t len = 2; len <= n; len <<= 1) for (size_t i = 0; i < n; i += len) for (size_t j = 0; j < len / 2; ++j) { const C w = inv ? std::conj(t[j * (n / len)]) : t[j * (n / len)], x = a[i + j], y = a[i + j + len / 2] * w; a[i + j] = x + y; a[i + j + len / 2] = x - y; }
}
// a stretch by random phases (the same turn for both sides); smear: the spectrum averaged over that many bins, tones to
// breath; keep: only the strongest partials, breath to tones. Position from `a` to `b` seconds of the source.
static St stretch(const St &s, double a, double b, double outSec, int win, int smear = 0, int keep = 0) {
  St o; o.size(size_t(outSec * Sr) + size_t(win)); const size_t W = size_t(win), hop = W / 4; vector<C> x(W), y(W); vector<float> w(W); for (size_t i = 0; i < W; ++i) w[i] = float(.5 - .5 * std::cos(2 * Pi * double(i) / win));
  const size_t steps = size_t(outSec * Sr) / hop;
  for (size_t k = 0; k < steps; ++k) {
    const double p = (a + (b - a) * (steps < 2 ? 0 : double(k) / double(steps - 1))) * Sr + u(-.15, .15) * win - win / 2.;
    for (size_t i = 0; i < W; ++i) { const long j = long(p) + long(i); const bool in = j >= 0 && j < long(s.n()); x[i] = in ? s.l[size_t(j)] * w[i] : 0; y[i] = in ? s.r[size_t(j)] * w[i] : 0; }
    fft(x, false); fft(y, false);
    if (smear) for (auto *v : {&x, &y}) { double e = 0; vector<float> m(W / 2); for (size_t i = 0; i < W / 2; ++i) m[i] = std::norm((*v)[i]); const int half = smear; for (int i = 0; i < half; ++i) e += m[size_t(i)]; for (int i = 0; i < int(W / 2); ++i) { if (i + half < int(W / 2)) e += m[size_t(i + half)]; if (i - half - 1 >= 0) e -= m[size_t(i - half - 1)]; (*v)[size_t(i)] = float(std::sqrt(std::max(0., e) / (2 * half + 1))); } }
    if (keep) { vector<std::pair<float, size_t>> pk; for (size_t i = 3; i + 3 < W / 2; ++i) { const float m = std::norm(x[i]) + std::norm(y[i]); if (m > std::norm(x[i - 1]) + std::norm(y[i - 1]) && m >= std::norm(x[i + 1]) + std::norm(y[i + 1]) && m > std::norm(x[i - 3]) + std::norm(y[i - 3]) && m > std::norm(x[i + 3]) + std::norm(y[i + 3])) pk.push_back({m, i}); } std::sort(pk.rbegin(), pk.rend()); vector<char> on(W / 2); for (size_t j = 0; j < pk.size() && j < size_t(keep); ++j) for (long q = -2; q <= 2; ++q) on[size_t(long(pk[j].second) + q)] = 1; for (size_t i = 0; i < W / 2; ++i) if (!on[i]) x[i] = y[i] = 0; }
    x[0] = y[0] = 0; for (size_t i = 1; i < W / 2; ++i) { const C t = std::polar(1.f, float(u(0, 2 * Pi))); x[i] *= t; y[i] *= t; x[W - i] = std::conj(x[i]); y[W - i] = std::conj(y[i]); } x[W / 2] = y[W / 2] = 0;
    fft(x, true); fft(y, true); for (size_t i = 0; i < W; ++i) { const size_t j = k * hop + i; if (j < o.n()) { o.l[j] += x[i].real() * w[i] / float(W); o.r[j] += y[i].real() * w[i] / float(W); } }
  }
  o.size(size_t(outSec * Sr)); return o;
}
// grains from a slow walk through the source; every grain at one of a few fixed intervals
static St grains(const St &s, double outSec, double msLo, double msHi, double perSec, const vector<double> &semis, double spread) {
  St o; o.size(size_t(outSec * Sr)); vector<St> t; for (double x : semis) t.push_back(x == 0 ? s : transpose(s, x)); double p = u(0, .6), v = u(.1, .35) * (u(0, 1) < .5 ? -1 : 1);
  for (double at = 0; at < outSec;) {
    const auto &q = t[size_t(R.below(int(t.size())))]; const double len = msLo * std::pow(msHi / msLo, u(0, 1)) / 1000, pan = u(-spread, spread); const size_t n = size_t(len * Sr); double pos = p + v * at / outSec + u(-.03, .03); pos = pos < 0 ? -pos : pos > .97 ? 1.94 - pos : pos;
    const size_t from = size_t(std::clamp(pos, 0., 1.) * std::max(0., double(q.n()) - double(n) - 1)), a = size_t(at * Sr); const float gl = float(std::cos((pan + 1) * Pi / 4) * 1.41 * u(.4, 1)), gr = float(std::sin((pan + 1) * Pi / 4) * 1.41 * u(.4, 1));
    for (size_t i = 0; i < n && a + i < o.n() && from + i < q.n(); ++i) { const float w = float(.5 - .5 * std::cos(2 * Pi * std::min(1., std::sqrt(double(i) / double(n))))); o.l[a + i] += q.l[from + i] * w * gl; o.r[a + i] += q.r[from + i] * w * gr; }
    at += -std::log(1 - u(0, .98)) / perSec;
  } return o;
}
// each waveset said several times: a rough surface with the source's own outline
static St wavesets(const St &s, int times) { St low = s; filter(low, 900, 900, 0); St o; size_t last = 0; for (size_t i = 1; i < s.n(); ++i) if (low.l[i - 1] <= 0 && low.l[i] > 0) { if (i - last > 40) { for (int k = 0; k < times; ++k) { o.l.insert(o.l.end(), s.l.begin() + long(last), s.l.begin() + long(i)); o.r.insert(o.r.end(), s.r.begin() + long(last), s.r.begin() + long(i)); } last = i; } } if (!o.n()) return s; filter(o, 5200, 5200, 0); return o; }
// the strongest partials of `body`, rung by `hand`
static St resonate(const St &hand, const St &body, int many, double ring) {
  const size_t W = 16384; vector<C> x(W); vector<double> m(W / 2); for (size_t p = 0; p + W < body.n(); p += W / 2) { for (size_t i = 0; i < W; ++i) x[i] = (body.l[p + i] + body.r[p + i]) * float(.5 - .5 * std::cos(2 * Pi * double(i) / W)); fft(x, false); for (size_t i = 0; i < W / 2; ++i) m[i] += std::norm(x[i]); }
  vector<std::pair<double, double>> pk; for (size_t i = 20; i < 1800; ++i) if (m[i] > m[i - 1] && m[i] >= m[i + 1]) pk.push_back({m[i], double(i) * Sr / W}); std::sort(pk.rbegin(), pk.rend()); vector<std::pair<double, double>> use; for (auto &q : pk) { bool ok = true; for (auto &z : use) ok &= std::fabs(std::log2(z.second / q.second)) > .08; if (ok) use.push_back(q); if (int(use.size()) == many) break; }
  St o; o.size(hand.n() + size_t(ring * Sr)); for (size_t c = 0; c < use.size(); ++c) { const double f = use[c].second, r = std::pow(.001, 1 / (ring * Sr * std::min(1., 400 / f + .3))), a1 = 2 * r * std::cos(2 * Pi * f / Sr), a2 = -r * r, g = (1 - r) * std::pow(use[c].first / use[0].first, .25), pan = (double(c % 5) - 2) * .3; double p1 = 0, p2 = 0; for (size_t i = 0; i < o.n(); ++i) { const double in = i < hand.n() ? hand.l[i] + hand.r[i] : 0, y = in * g + a1 * p1 + a2 * p2; p2 = p1; p1 = y; o.l[i] += float(y * std::cos((pan + 1) * Pi / 4)); o.r[i] += float(y * std::sin((pan + 1) * Pi / 4)); } }
  return o;
}
static void wear(St &s, const St &env) { double a = 0, b = 0; for (size_t i = 0; i < s.n(); ++i) { const size_t j = i % env.n(); a += (std::fabs(env.l[j]) + std::fabs(env.r[j]) - a) * .0008; b += (std::fabs(s.l[i]) + std::fabs(s.r[i]) - b) * .0008; const float g = float(std::min(8., a / (b + 1e-4))); s.l[i] *= g; s.r[i] *= g; } }
static St layer(St a, const St &b, double at, float g) { const size_t o = size_t(at * Sr); if (a.n() < o + b.n()) a.size(o + b.n()); for (size_t i = 0; i < b.n(); ++i) { a.l[o + i] += b.l[i] * g; a.r[o + i] += b.r[i] * g; } return a; }
static St trimmed(const St &s) { size_t a = 0, b = s.n(); float pk = 0; for (size_t i = 0; i < s.n(); ++i) pk = std::max({pk, std::fabs(s.l[i]), std::fabs(s.r[i])}); while (a < b && std::fabs(s.l[a]) + std::fabs(s.r[a]) < pk * .01f) ++a; while (b > a && std::fabs(s.l[b - 1]) + std::fabs(s.r[b - 1]) < pk * .002f) --b; return cut(s, std::max(0., double(a) / Sr - .01), double(b - a) / Sr + .02); }

// ---- the family
enum Fn { Frame, Grain, Figure, Swell, Strike, Fall, Residue, Fns };
static const char *FnName[] = {"frame", "grain", "figure", "swell", "strike", "fall", "residue"};
static const double FnLevel[] = {-29, -27, -21, -20, -16, -26, -34};
struct Snd { St s; Fn fn; string name; int steps = 0; double kin = 0; std::array<double, 10> v{}; };
struct Parent { St s; string name; double attack = 0; };
static std::array<double, 10> measure(const St &s) { vector<float> m((s.n()) / 2); for (size_t i = 0; i < m.size(); ++i) m[i] = .25f * (s.l[2 * i] + s.r[2 * i] + s.l[2 * i + 1] + s.r[2 * i + 1]); if (m.size() < 6000) m.resize(6000); const auto f = analyseFrames(m); const auto on = detectOnsets(f.flux, f.hop); return aggregate(f, 0, f.count(), on, double(m.size()) / 22050).vector(); }
static double apart(const std::array<double, 10> &a, const std::array<double, 10> &b) { double e = 0; for (size_t i = 0; i < 10; ++i) e += (a[i] - b[i]) * (a[i] - b[i]); return std::sqrt(e); }
struct Family { vector<Snd> all; St recording; std::array<double, 10> centre{}; int made = 0; };
static Family family(const vector<Parent> &ps, double low, const vector<string> &order) {
  Family F; const double FrameLen = 62;
  { St rec; double at = 0; for (auto &n : order) for (auto &p : ps) if (p.name == n) { St s = p.s; if (s.sec() > 7) { s = cut(s, 0, 7); fades(s, .004, 2.5); } rec = layer(rec, s, at, 1); at += std::min(s.sec() * .72, 5.); } level(rec, -21); fades(rec, .01, 2); F.recording = rec; }
  vector<const Parent *> hits, held; for (auto &p : ps) (p.attack < .12 ? hits : held).push_back(&p); if (held.empty()) held = hits; if (hits.empty()) hits = held;
  auto H = [&]() -> const Parent & { return *hits[size_t(R.below(int(hits.size())))]; }; auto L = [&]() -> const Parent & { return *held[size_t(R.below(int(held.size())))]; }; auto A = [&]() -> const Parent & { return ps[size_t(R.below(int(ps.size())))]; };
  vector<Snd> c; auto add = [&](St s, Fn f, string n, int steps) { ++F.made; if (s.n() < 4000) return; filter(s, 28, 28, 1); double e = 0; for (float x : s.l) e += x * x; if (!(e > 0) || !std::isfinite(e)) return; Snd k; k.fn = f; k.name = std::move(n); k.steps = steps; level(s, FnLevel[f]); float pk = 0; for (size_t i = 0; i < s.n(); ++i) pk = std::max({pk, std::fabs(s.l[i]), std::fabs(s.r[i])}); if (pk > .7f) gain(s, .7f / pk); k.v = measure(s); k.s = std::move(s); c.push_back(std::move(k)); };
  const vector<double> steady[] = {{0}, {0, -12}, {-12}, {0, 7}, {-5, 0}};
  for (int i = 0; i < 5; ++i) { const auto &p = L(); const double n = p.s.sec(); St s = stretch(p.s, n * .12, n * .8, FrameLen, i % 2 ? 16384 : 32768); if (i > 2) s = transpose(stretch(p.s, n * .12, n * .7, FrameLen / 2, 16384), -12); add(s, Frame, p.name + " stretched", 1); }
  for (int i = 0; i < 3; ++i) { const auto &p = H(); const double n = p.s.sec(); add(stretch(p.s, n * .1, n * .16, FrameLen, 32768), Frame, p.name + " frozen", 1); }
  for (int i = 0; i < 3; ++i) { const auto &p = A(); const double n = p.s.sec(); add(stretch(p.s, n * .1, n * .6, FrameLen, 32768, 0, 7 + 4 * i), Frame, p.name + " its tones alone", 2); }
  for (int i = 0; i < 2; ++i) { const auto &p = A(); const double n = p.s.sec(); add(stretch(p.s, n * .05, n * .8, FrameLen, 8192, 90), Frame, p.name + " its breath alone", 2); }
  for (int i = 0; i < 3; ++i) { const auto &p = L(), &q = A(); St g = grains(p.s, FrameLen - 6, 90, 260, 7, {0}, .8); add(resonate(g, q.s, 9, 5), Frame, p.name + " grains ringing " + q.name, 2); }
  for (int i = 0; i < 6; ++i) { const auto &p = i % 2 ? L() : H(); add(grains(p.s, 26, 25, 90 + 40 * i, 9 + 3 * i, steady[size_t(R.below(5))], .9), Grain, p.name + " in grains", 1); }
  for (int i = 0; i < 4; ++i) { const auto &p = A(); St s = wavesets(cut(p.s, 0, std::min(8., p.s.sec())), 3 + i); while (s.sec() < 18) s = layer(s, cut(s, 1, 10), s.sec() - .4, 1); s = cut(s, 0, 26); wear(s, grains(p.s, 26, 60, 400, 3, {0}, .2)); add(s, Grain, p.name + " wavesets", 2); }
  for (int i = 0; i < 4; ++i) { const auto &p = H(), &q = L(); add(resonate(grains(p.s, 22, 8, 30, 5 + 2 * i, {0}, .9), q.s, 8, 1.2), Grain, p.name + " drops ringing " + q.name, 2); }
  for (int i = 0; i < 14; ++i) {   // figures: two to five cuts of one or two parents, a short outline
    const auto &p = i % 3 ? A() : H(); const auto &q = i % 2 ? p : A(); St s; double at = 0; const int n = 2 + R.below(3); static const double gaps[4][5] = {{.38, .38, .76, .38, .38}, {.9, .3, .3, .6, .3}, {.22, .22, .66, .22, .4}, {1.1, .55, .28, .55, .5}}; const auto &g = gaps[R.below(4)];
    for (int k = 0; k < n; ++k) { const auto &w = k % 2 ? q : p; St e = cut(w.s, k && w.attack > .12 ? u(0, .5) * w.s.sec() : 0, k == n - 1 ? u(1.5, 3.5) : u(.15, .6)); if (i > 8 && k) e = transpose(e, -12); fades(e, .003, k == n - 1 ? 1.2 : .06); const float lv = lin(-14 - loud(e)) * (k == n - 1 ? 1.f : float(u(.5, .9))); s = layer(s, e, at, lv); at += g[k]; }
    add(s, Figure, p.name + " + " + q.name + " cut", 1); }
  for (int i = 0; i < 5; ++i) { const auto &p = H(), &q = A(); add(resonate(cut(p.s, 0, .25), q.s, 6 + i, 3.5), Figure, p.name + " striking " + q.name, 2); }
  for (int i = 0; i < 5; ++i) { const auto &p = H(); St s = cut(p.s, 0, u(4, 8)); fades(s, .001, 2); if (i > 2) s = transpose(s, -12); reverse(s); add(s, Swell, p.name + " backwards", 1); }
  for (int i = 0; i < 5; ++i) { const auto &p = L(); const double n = p.s.sec(); St s = stretch(p.s, n * .1, n * .9, u(6, 11), 8192, i > 2 ? 40 : 0); for (size_t k = 0; k < s.n(); ++k) { const float g = float(std::pow(double(k) / double(s.n()), 3)); s.l[k] *= g; s.r[k] *= g; } fades(s, .5, .01); add(s, Swell, p.name + " gathering", 2); }
  for (int i = 0; i < 8; ++i) { const auto &p = H(); St s = p.s; if (i % 2) s = layer(s, transpose(p.s, -12), 0, .8f); if (i > 3) { const auto &q = H(); s = layer(s, q.s, .012, .6f); } if (s.sec() > 13) s = cut(s, 0, 13); fades(s, .001, std::min(4., s.sec() * .5)); add(s, Strike, p.name + (i % 2 ? " doubled below" : " struck"), i % 2); }
  for (int i = 0; i < 5; ++i) { const auto &p = A(); const double n = p.s.sec(); St s = stretch(p.s, n * .25, n * .95, u(9, 15), 16384, i > 2 ? 30 : 0); for (size_t k = 0; k < s.n(); ++k) { const float g = float(std::pow(1 - double(k) / double(s.n()), 2)); s.l[k] *= g; s.r[k] *= g; } fades(s, .4, 1); add(s, Fall, p.name + " falling away", 2); }
  for (int i = 0; i < 5; ++i) { const auto &p = A(); St s = grains(p.s, 20, 5, 18, 3 + i, {0}, .95); filter(s, 1500, 1500, 1); add(s, Residue, p.name + " dust", 2); }
  // how far from the source: the way measured, and the steps taken
  vector<std::array<double, 10>> pv; for (auto &p : ps) pv.push_back(measure(p.s)); for (auto &v : pv) for (size_t i = 0; i < 10; ++i) F.centre[i] += v[i] / double(pv.size());
  const int want[] = {9, 6, 9, 5, 5, 3, 3};
  for (int f = 0; f < Fns; ++f) {   // the most different of each function; near doubles out
    vector<Snd *> pool, kept; for (auto &k : c) if (k.fn == f) pool.push_back(&k);
    while (int(kept.size()) < want[f] && !pool.empty()) { size_t best = 0; double bd = -1; for (size_t i = 0; i < pool.size(); ++i) { double d = kept.empty() ? 1 : 9; for (auto *k : kept) d = std::min(d, apart(k->v, pool[i]->v)); if (d > bd) { bd = d; best = i; } } if (bd < .06) break; kept.push_back(pool[best]); pool.erase(pool.begin() + long(best)); }
    double most = 1e-6; for (auto *k : kept) { double d = 9; for (auto &v : pv) d = std::min(d, apart(k->v, v)); k->kin = d; most = std::max(most, d); } for (auto *k : kept) k->kin = .6 * k->kin / most + .2 * k->steps;
    std::sort(kept.begin(), kept.end(), [](Snd *a, Snd *b) { return a->kin < b->kin; }); for (size_t i = 0; i < kept.size(); ++i) { kept[i]->kin = kept.size() < 2 ? .5 : double(i) / double(kept.size() - 1); F.all.push_back(std::move(*kept[i])); }
  }
  (void)low; return F;
}

// ---- the plan and the montage
struct Ev { St s; double at; string say; };
struct Section { double len, near, far, lv0, lv1; int phrases; bool regular; double bright0, bright1; int mix; int join; const char *say; };   // mix: 0 sparse, 1 figures, 2 build, 3 grain bed; join: 0 overlap, 1 strike, 2 silence
struct Piece {
  Family &F; vector<Ev> ev; std::map<const Snd *, int> used; double T = 0;
  explicit Piece(Family &f) : F(f) {}
  Snd &pick(Fn f, double near, double far) { Snd *b = nullptr; double bs = 1e9; for (auto &k : F.all) if (k.fn == f) { const double out = k.kin < near ? near - k.kin : k.kin > far ? k.kin - far : 0, s = out * 3 + used[&k] * .6 + u(0, .3); if (s < bs) { bs = s; b = &k; } } ++used[b]; return *b; }
  void put(St s, double at, double g, string say) { if (at < 0) { s = cut(s, -at, s.sec()); at = 0; } gain(s, lin(g)); T = std::max(T, at + s.sec()); ev.push_back({std::move(s), at, std::move(say)}); }
  St frame(const Snd &k, double len, double in, double out, double b0, double b1, bool thin) { St s; const double piece = k.s.sec() - 6; double at = 0; while (at < len) { St e = k.s; fades(e, at == 0 ? .02 : 6, 6); s = layer(s, e, at, 1); at += piece; } s.size(size_t(len * Sr)); filter(s, b0, b1, 0); if (thin) filter(s, 260, 260, 1); fades(s, in, out); return s; }
  static St panned(St s, double p) { gain(s, 1); const float a = float(std::cos((p + 1) * Pi / 4) * 1.41), b = float(std::sin((p + 1) * Pi / 4) * 1.41); for (size_t i = 0; i < s.n(); ++i) { s.l[i] *= a; s.r[i] *= b; } return s; }
};
static string stamp(double t) { char b[16]; snprintf(b, sizeof b, "%d:%04.1f", int(t / 60), std::fmod(t, 60)); return b; }
static Piece compose(Family &F, int plan, string &log) {
  Piece P(F); vector<Section> S;
  if (plan == 0) S = {{70, .7, 1, -7, -4, 3, false, 700, 1600, 0, 0, "far, dark, almost nothing"}, {46, .5, .9, -4, -2, 4, true, 1800, 1200, 1, 1, "steady calls"}, {70, .35, .7, -4, 1, 3, false, 1200, 4500, 2, 1, "gathering"}, {46, .1, .5, 2, 4, 3, false, 6000, 9000, 2, 2, "high point"}, {62, 0, .35, -7, -5, 4, false, 2500, 5000, 1, 0, "near"}, {0, 0, 0, 0, 0, 0, false, 0, 0, 0, 0, ""}};
  if (plan == 1) S = {{44, 0, .3, -5, -3, 3, false, 5000, 6500, 1, 0, "what was heard, kept close"}, {66, .15, .5, -4, 0, 4, true, 5500, 3500, 3, 1, "first loss"}, {44, .3, .6, 1, 4, 3, false, 3000, 8000, 2, 2, "high point"}, {66, .55, .9, -6, -5, 3, false, 2600, 1300, 0, 0, "tones and breath"}, {80, .8, 1, -7, -13, 2, false, 1300, 500, 0, 0, "residue"}};
  if (plan == 2) S = {{42, .2, .6, -6, -5, 3, false, 1500, 1500, 0, 2, "block A"}, {63, 0, .4, -3, -1, 6, true, 5000, 5000, 1, 2, "block B"}, {42, .6, 1, -7, -7, 1, false, 900, 2200, 3, 0, "block C"}, {63, .3, .8, -2, 4, 4, false, 2000, 8000, 2, 1, "block D, high point"}, {42, .2, .6, -7, -6, 3, false, 1500, 1200, 0, 2, "block A again"}, {63, 0, .5, -4, 1, 4, true, 3000, 6000, 2, 1, "block E, to the end"}};
  auto say = [&](double t, const string &s) { log += stamp(t) + "  " + s + "\n"; };
  // reserved in the opening, to come back
  Snd &motif = P.pick(Figure, plan == 0 ? .3 : 0, plan == 0 ? .7 : .3), &answer = P.pick(Figure, .2, .7), &toll = P.pick(Strike, 0, 1);
  vector<St> motifs{motif.s};
  { const double n = motif.s.sec(); St a = stretch(motif.s, 0, n, n * 1.6, 4096); level(a, -23); motifs.push_back(a); St b = stretch(motif.s, 0, n, n * 2.4, 16384, 0, 8); level(b, -25); motifs.push_back(b); St c = stretch(motif.s, 0, n, n * 2.4, 4096, 60); filter(c, 1200, 1200, 1); level(c, -30); motifs.push_back(c); }
  double t = 0; const Snd *blockA = nullptr;
  if (plan == 1) { St r = cut(F.recording, 0, 24); fades(r, .01, 6); P.put(r, 0, 0, "the recording"); say(0, "the recording, untouched"); t = 19; }
  double hush = 0;
  for (size_t k = 0; k < S.size(); ++k) {
    const auto &q = S[k]; if (q.len == 0) break; const double end = t + q.len; const bool last = k + 1 == S.size();
    say(t, string("== ") + q.say); auto at = [&](double x) { return q.lv0 + (q.lv1 - q.lv0) * std::clamp((x - t) / q.len, 0., 1.); };
    // the frame: held by one sound; its brightness is what moves
    const Snd *fr = plan == 2 && k == 4 && blockA ? blockA : &P.pick(Frame, q.near, q.far); if (plan == 2 && k == 0) blockA = fr;
    const double in = k == 0 ? (plan == 1 ? 9 : 4) : S[k - 1].join == 1 ? 4 : 7, late = k && S[k - 1].join == 1 ? 3 : 0, out = q.join == 0 ? 9 : q.join == 1 ? .12 : .35, over = q.join == 0 ? 6 : 0;
    St f = P.frame(*fr, q.len + over - late - hush, in, last ? (plan == 1 ? 30 : .2) : out, q.bright0, q.bright1, false); { const size_t n = f.n(); for (size_t i = 0; i < n; ++i) { const float g = lin(q.lv0 + (q.lv1 - q.lv0) * double(i) / double(n)); f.l[i] *= g; f.r[i] *= g; } }
    P.put(f, t + late + hush, 0, fr->name); say(t + late + hush, "frame  " + fr->name);
    if (q.len > 60 || q.mix == 2) { const Snd &g2 = P.pick(Frame, q.near, q.far); const double a = t + q.len * .4; P.put(P.frame(g2, end - a, 10, last && plan == 1 ? 20 : out, q.bright1, q.bright1, true), a, at(a) - 5, g2.name); say(a, "second frame, thin  " + g2.name); }
    double x = t + (k == 0 ? 11 : 6) + hush; hush = 0; const double room = end - x - (q.join == 1 || last ? 9 : 5), each = room / std::max(1, q.phrases); int back = 0; double struck = -9;
    for (int ph = 0; ph < q.phrases; ++ph) {
      const double p = x + each * (ph + (q.regular ? 0 : u(-.12, .18))), g = at(p); const double side = (ph % 2 ? 1 : -1) * u(.15, .55);
      const bool theirs = (plan == 0 && (k == 0 || k == 2 || k == 4) && ph == 1) || (plan == 1 && ph == (k == 0 ? 1 : 0)) || (plan == 2 && (k == 0 || k == 4) && ph == 0) || (plan == 2 && k == 5 && ph == 1);
      if (theirs && !back) { back = 1; const size_t form = plan == 1 ? std::min<size_t>(3, k) : 0; P.put(Piece::panned(motifs[form], 0), p, g + 2, "motif"); say(p, "MOTIF " + std::to_string(form) + "  " + motif.name); if (k && plan != 1) { P.put(Piece::panned(answer.s, side), p + motif.s.sec() + .9, g, "answer"); say(p + motif.s.sec() + .9, "its answer"); } continue; }
      if (q.mix == 2 || (q.mix == 0 && ph == q.phrases - 1 && q.phrases > 1)) {   // grain gathers, a swell carries it over, the strike ends both
        Snd &sw = P.pick(Swell, q.near, q.far), &st = ph % 2 || q.mix == 0 ? toll : P.pick(Strike, q.near, q.far); const double hit = std::max(p + std::max(5., sw.s.sec()), struck + 11); if (hit > end - 5) continue;
        if (q.mix == 2) { Snd &gr = P.pick(Grain, q.near, q.far); const double from = std::max({t + 2, hit - 14, struck + 3}); St e = cut(gr.s, 0, hit - from); fades(e, std::min(9., e.sec() * .7), .03); P.put(Piece::panned(e, side), from, g - 2, "grain"); say(from, "grain, cut by the strike  " + gr.name); }
        struck = hit; P.put(sw.s, hit - sw.s.sec(), g, "swell"); P.put(st.s, hit, g + 1, "strike"); say(hit - sw.s.sec(), "swell  " + sw.name); say(hit, "STRIKE  " + st.name);
        if (each > 13) { Snd &fg = P.pick(Figure, q.near, q.far); P.put(Piece::panned(fg.s, -side), hit + 3.4, g - 3, "after"); say(hit + 3.4, "figure in its tail  " + fg.name); }
      } else if (q.mix == 3 && ph % 2 == 0) { Snd &gr = P.pick(Grain, q.near, q.far); St e = cut(gr.s, 0, std::min(24., end - p)); fades(e, 7, 8); P.put(Piece::panned(e, side * .5), p, g, "grain"); say(p, "grain bed  " + gr.name); }
      else if (q.mix == 0 && ph % 2 == 0) { Snd &d = P.pick(k + 1 >= S.size() - 1 ? Residue : Fall, q.near, q.far); St e = d.s; fades(e, .6, 3); P.put(Piece::panned(e, side), p, g + 1, "fall"); say(p, string(FnName[d.fn]) + "  " + d.name); }
      else { Snd &fg = P.pick(Figure, q.near, q.far); P.put(Piece::panned(fg.s, side), p, g, "figure"); say(p, "figure  " + fg.name); if (each > 9 && ph % 2) { Snd &r = P.pick(Figure, q.near, q.far); P.put(Piece::panned(r.s, -side), p + fg.s.sec() + u(.6, 1.4), g - 3, "reply"); say(p + fg.s.sec() + 1, "reply  " + r.name); } }
    }
    if (q.join == 1 || (last && plan == 2)) { Snd &sw = P.pick(Swell, q.near, q.far); P.put(sw.s, end - sw.s.sec(), at(end), "swell"); P.put(toll.s, end, at(end) + 2, "strike"); say(end - sw.s.sec(), "swell into the join  " + sw.name); say(end, "STRIKE, the frame changes  " + toll.name); }
    if (q.join == 2 && !last) hush = 2.6;
    t = end;
  }
  if (plan == 0) { say(t, "the recording, untouched, to the end"); St r = F.recording; r = cut(r, 0, 34); fades(r, .3, 5); P.put(r, t + 3.5, 1, "the recording"); }
  if (plan == 1) { St d = motifs[3]; fades(d, .3, 2); P.put(d, t - 9, -5, "last of the motif"); say(t - 9, "what is left of the motif"); }
  return P;
}
static St mixdown(const vector<Ev> &ev, const vector<double> &at, double T) { St o; o.size(size_t(T * Sr) + 1); for (size_t k = 0; k < ev.size(); ++k) { const size_t a = size_t(at[k] * Sr); for (size_t i = 0; i < ev[k].s.n() && a + i < o.n(); ++i) { o.l[a + i] += ev[k].s.l[i]; o.r[a + i] += ev[k].s.r[i]; } } return o; }
static double whole(const St &s) { auto v = blocks(s, 400); double e = 0; int n = 0; double all = 0; for (double x : v) all += x * x; const double gate = std::sqrt(all / double(v.size())) * .1; for (double x : v) if (x > gate) { e += x * x; ++n; } return db(std::sqrt(e / std::max(1, n))); }
static void master(St &s) {   // one level for all six; peaks held under -1 dB, 5 ms ahead
  gain(s, lin(-23 - whole(s))); const size_t A = 220; const float top = lin(-2.2); vector<float> need(s.n() + A, 1); for (size_t i = 0; i < s.n(); ++i) { const float p = std::max(std::fabs(s.l[i]), std::fabs(s.r[i])); need[i] = p > top ? top / p : 1; }
  vector<float> g(s.n(), 1); float now = 1; for (size_t i = s.n(); i-- > 0;) { now = std::min(need[i], now + (1 - now) / float(A) + 1e-5f); g[i] = now; } now = 1; for (size_t i = 0; i < s.n(); ++i) { now = std::min(g[i], now + (1 - now) * .00012f + 1e-7f); s.l[i] *= now; s.r[i] *= now; }
}
static void save(const St &s, const string &path) { vector<float> x; for (size_t i = 0; i < s.n(); ++i) { x.push_back(s.l[i]); x.push_back(s.r[i]); } string e; if (!writeWav24(path, x, e)) { fprintf(stderr, "%s\n", e.c_str()); exit(1); } }

int main(int argc, char **argv) {   // seance <library> <source 0..2> <out folder> <seed>
  if (argc < 5) return 2; const string lib = string(argv[1]) + "/", out = string(argv[3]) + "/"; const int which = atoi(argv[2]); R = Rng(uint64_t(atoll(argv[4])) * 7919 + uint64_t(which)); vector<Parent> ps;
  auto take = [&](const string &file, const string &name) { Parent p; p.s = trimmed(load(lib + file)); p.name = name; auto b = blocks(p.s, 10); double top = 0; for (double x : b) top = std::max(top, x); for (size_t i = 0; i < b.size(); ++i) if (b[i] > top * .7) { p.attack = double(i) * .01; break; } level(p.s, -18); ps.push_back(std::move(p)); };
  vector<string> order;
  if (which == 0) { const string d = "Percussion/"; for (auto &q : vector<std::pair<string, string>>{{"gongscrape_mf", "gong scraped"}, {"gongscrape_pp", "gong scraped softly"}, {"gongHit_mf", "gong"}, {"gongHit_p", "gong soft"}, {"gongHit_f", "gong loud"}, {"susCymb1-bow-1", "cymbal bowed"}, {"susCymb1-bow-3", "cymbal bowed 2"}, {"susCymb1-scrape1_v1", "cymbal scraped"}, {"susCymb1-scrape2_v1", "cymbal scraped 2"}, {"susCymb1-hit_mp_rr1", "cymbal"}, {"bassdrum_rub2_v1", "skin rubbed"}, {"bassdrum_rub3_v1", "skin rubbed 2"}, {"Anvil_Hit1_v2_Sum", "anvil"}}) take(d + q.first + ".wav", q.second); order = {"gong scraped softly", "cymbal bowed", "gong soft", "skin rubbed", "cymbal scraped", "gong", "cymbal bowed 2"}; }
  if (which == 1) { const string d = "Strings/Solo Contrabass/"; for (auto &q : vector<std::pair<string, string>>{{"SusNV/BKCtbss_SusNV_E0_v1_rr1", "low E soft"}, {"SusNV/BKCtbss_SusNV_E0_v3_rr1", "low E loud"}, {"SusNV/BKCtbss_SusNV_F#1_v1_rr1", "F sharp"}, {"SusNV/BKCtbss_SusNV_A1_v1_rr1", "A"}, {"SusNV/BKCtbss_SusNV_E2_v1_rr1", "high E"}, {"SusNV/BKCtbss_SusNV_B2_v1_rr1", "high B"}, {"Trem/BKCtbss_Trem_E1_v1_rr1", "E trembling"}, {"Trem/BKCtbss_Trem_B2_v1_rr1", "B trembling"}, {"Trem/BKCtbss_Trem_G#2_v2_rr1", "G sharp trembling"}, {"Pizz/BKCtbss_Pizz_E0_v3_rr1", "low E plucked"}, {"Pizz/BKCtbss_Pizz_F#1_v1_rr1", "F sharp plucked"}, {"Pizz/BKCtbss_Pizz_B2_v1_rr1", "B plucked"}, {"Spic/BKCtbss_Spic_E1_v3_rr1", "E thrown"}, {"Spic/BKCtbss_Spic_A1_v1_rr1", "A thrown"}}) take(d + q.first + ".wav", q.second); order = {"low E soft", "low E plucked", "F sharp", "B trembling", "A thrown", "high E", "low E plucked", "A"}; }
  if (which == 2) { const string d = "Keys/Upright Nr1/UR1_"; for (auto &q : vector<std::pair<string, string>>{{"C1_f_RR1", "C1 loud"}, {"C1_pp_RR1", "C1 soft"}, {"G1_mf_RR1", "G1"}, {"C2_mf_RR1", "C2"}, {"G2_f_RR1", "G2 loud"}, {"C3_pp_RR1", "C3 soft"}, {"G3_mf_RR1", "G3"}, {"C4_mf_RR1", "C4"}, {"G4_pp_RR1", "G4 soft"}, {"C5_mf_RR1", "C5"}, {"G5_mf_RR1", "G5"}, {"C6_pp_RR1", "C6 soft"}, {"G7_f_RR1", "G7 loud"}}) take(d + q.first + ".wav", q.second); order = {"G4 soft", "C5", "C1 soft", "G5", "C3 soft", "C6 soft", "G1"}; }
  Family F = family(ps, 120, order); string log = "made " + std::to_string(F.made) + ", kept " + std::to_string(F.all.size()) + "\n"; for (auto &k : F.all) { char b[200]; snprintf(b, sizeof b, "  %-8s kin %.2f  %5.1f s  %s\n", FnName[k.fn], k.kin, k.s.sec(), k.name.c_str()); log += b; }
  Piece P = compose(F, which, log); vector<double> at, mixed; for (auto &e : P.ev) at.push_back(e.at);
  // the twin: the same sounds, each as it is. The long ones in a random order, spread so that no hole is left; the rest
  // anywhere they fit
  { mixed.assign(P.ev.size(), 0); vector<size_t> beds; for (size_t k = 0; k < P.ev.size(); ++k) if (P.ev[k].s.sec() > 27) beds.push_back(k); else mixed[k] = u(0, std::max(0., P.T - P.ev[k].s.sec()));
    for (size_t k = beds.size(); k > 1; --k) std::swap(beds[k - 1], beds[size_t(R.below(int(k)))]); double sum = 0; for (size_t k = 0; k + 1 < beds.size(); ++k) sum += P.ev[beds[k]].s.sec(); const double scale = beds.size() < 2 ? 0 : (P.T - P.ev[beds.back()].s.sec()) / sum; double x = 0; for (size_t k : beds) { mixed[k] = std::min(x, P.T - P.ev[k].s.sec()); x += P.ev[k].s.sec() * scale; } }
  St a = mixdown(P.ev, at, P.T), b = mixdown(P.ev, mixed, P.T); master(a); master(b);
  for (auto *q : {&a, &b}) { size_t f = 0, e = q->n(); auto on = [&](size_t i) { return std::fabs(q->l[i]) + std::fabs(q->r[i]) > .003f; }; while (f < e && !on(f)) ++f; while (e > f && !on(e - 1)) --e; *q = cut(*q, double(f) / Sr - .05, double(e - f) / Sr + .6); fades(*q, .01, .5); }
  const string n = std::to_string(which); save(a, out + "planned-" + n + ".wav"); save(b, out + "random-" + n + ".wav"); if (FILE *f = fopen((out + "plan-" + n + ".txt").c_str(), "w")) { fputs(log.c_str(), f); fclose(f); }
}
