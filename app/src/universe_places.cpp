// SPDX-License-Identifier: GPL-3.0-or-later
// UNIVERSE's places and times (build 233): SPIRAL, MEMORY, CHAMBER, and what moves a patch as one thing, FIELD and FORM.
// After the modules named in universe_modules.cpp, each written here from what it does.
#include "universe_mod.hpp"
namespace amalthea {
namespace uni {
namespace {
// SPIRAL: a piece of what has just sounded goes round, and each turn is shorter (or longer) than the last, until the
// turns are so short that they are a tone.
struct Spiral final : Mod {
  static constexpr int Size = 1 << 20, Mask = Size - 1;   // 23.8 s
  struct Arm { bool on = false; int64_t at = 0; float w = 0, rate = 1, g = 0, gT = 0, l = 0, r = 0, z = 0, k = 1, p = 0; float since = 0, first = 0; };
  std::vector<int16_t> b; int64_t w = 0; std::array<Arm, 6> arm; float c = .97f;
  Spiral() : b(size_t(Size)) {}
  float read(int64_t at, float p) const { const int i = int(p); const float f = p - float(i), x = b[size_t((at + i) & Mask)], y = b[size_t((at + i + 1) & Mask)]; return (x + (y - x) * f) * (1.f / 24000); }
  bool born() {
    Arm *a = nullptr; for (auto &x : arm) if (!x.on) { a = &x; break; } if (!a) return true; const float n = clampf(V(0) * Sr * std::exp2(r.bi() * V(6)), 64, 5 * Sr); if (w < int64_t(n) + 8) return false; const float ps = r.bi() * .8f;
    *a = Arm{}; a->on = true; a->w = a->first = n; a->at = w - int64_t(n) - 4; a->gT = 1; a->l = std::sqrt(.5f * (1 - ps)); a->r = std::sqrt(.5f * (1 + ps)); a->k = .12f + .88f * V(4) * V(4); return true;
  }
  void run() override {
    float b1[N]; const float *x = au(0, b1); float *L = ao(0), *R = ao(1); const float m = V(7); if (!high[2]) for (int i = 0; i < N; ++i) b[size_t((w + i) & Mask)] = int16_t(clampf(x ? x[i] : 0, -1.36f, 1.36f) * 24000);
    if (!high[2]) w += N; if (edge[1]) born(); else if (!has(1)) { c += V(5) / Cr * (.5f + r.uni()); if (c >= 1) c = born() ? 0.f : .999f; }
    for (int i = 0; i < N; ++i) { const float d = x ? x[i] * (1 - m) : 0; L[i] = d; R[i] = d; } bool hit = false; const float turn = V(1), dies = 1 - V(3) * V(3) * .5f;
    for (auto &a : arm) if (a.on) {
      for (int i = 0; i < N; ++i) {
        const float edgeN = std::min(220.f, a.w * .25f), e = std::min(1.f, std::min(a.p + 1, a.w - a.p) / edgeN); a.g += (a.gT - a.g) * .004f; a.z += (read(a.at, a.p * a.rate) * e * a.g - a.z) * a.k; L[i] += a.z * a.l * m * 1.5f; R[i] += a.z * a.r * m * 1.5f; a.p += 1; a.since += 1;
        if (a.p >= a.w) {
          a.p = 0; hit = true; if (a.since < 900) continue;   // (short turns stay a while, so that the tone they make is heard climbing)
          a.since = 0; if (a.gT <= 0 || (a.w < 30 && turn < 1) || a.w > 5 * Sr) { a.on = false; break; } a.w = std::max(20.f, a.w * turn * (1 + V(6) * .3f * r.bi())); a.rate = std::exp2(std::log2(a.first / a.w) * V(2)); if (a.rate > 8) a.rate = 8; if (a.w * a.rate > a.first) a.rate = std::max(.1f, a.first / a.w); a.gT *= dies; a.k = std::max(.02f, a.k * (1 - (1 - V(4)) * .12f)); if (a.gT < .02f) a.gT = 0;
        }
      }
    }
    go(2, hit); lamp = std::fabs(L[0]) + std::fabs(R[0]);
  }
};

// MEMORY: a minute of what was said, and the machine goes back to it: when it hears something, when something resembles
// it, or when all falls quiet. What has been recalled often is worn.
struct Memory final : Mod {
  static constexpr int Frames = 64 * 1024 * 41, Piece = 1024, Pieces = Frames / Piece;   // 61 s
  struct Voice { bool on = false; int at = 0, len = 0, n = 0, dir = 1; float l = 0, r = 0, z = 0, k = 1, g = 0; };
  struct Note { float e = 0, z = 0, worn = 0, bite = 0; };
  std::vector<int16_t> b; std::vector<Note> s; std::array<Voice, 5> v; int w = 0, seen = 0, zc = 0; float e = 0, was = 0, before = 0, quick = 0, slow = 0, c = .75f, hold = 0; bool up = false; int rest = 0;
  Memory() : b(size_t(Frames)), s(size_t(Pieces)) {}
  bool recall() {
    Voice *o = nullptr; for (auto &x : v) if (!x.on) { o = &x; break; } if (!o || seen < 6) return false; const int mode = int(V(0)), now = w / Piece; const Note &here = s[size_t((now + Pieces - 1) % Pieces)]; int best = -1; float top = -1e9f;
    for (int t = 0; t < 28; ++t) { const int back = 3 + r.below(std::max(1, std::min(seen, Pieces - 4) - 3)), k = (now + Pieces - back) % Pieces; const Note &q = s[size_t(k)]; if (q.e < .004f) continue; const float old = float(back) / float(Pieces); float score = r.uni() * .5f - q.worn * .08f + (V(4) - .5f) * 1.6f * old;
      if (mode == 1) score -= std::fabs(std::log2((q.e + .001f) / (here.e + .001f))) * .35f + std::fabs(q.z - here.z) * 3; else if (mode == 2) score += old * .8f; else score += std::min(1.f, q.bite) * .8f; if (score > top) { top = score; best = k; } }
    if (best < 0) return false; auto &x = *o; x = Voice{}; x.on = true; x.len = std::clamp(int(V(3) * Sr * (.5f + r.uni())), 2048, Frames / 4); const bool rev = r.uni() < V(5) + (mode == 2 ? .15f : 0); x.dir = rev ? -1 : 1; x.at = (best * Piece + (rev ? std::min(x.len, (((now - best + Pieces) % Pieces) - 2) * Piece) : 0)) % Frames;
    const float pn = V(6) * r.bi(), worn = std::min(1.f, s[size_t(best)].worn * .12f + V(4) * .35f * r.uni()); x.l = std::sqrt(.5f * (1 - pn)); x.r = std::sqrt(.5f * (1 + pn)); x.k = lpCoef(14000 * std::exp2(-worn * 4)); x.g = std::min(3.f, .13f / std::max(.04f, s[size_t(best)].e)) * .5f + .6f; for (int k = 0; k < x.len / Piece; ++k) s[size_t((best + k) % Pieces)].worn += 1; return true;
  }
  void run() override {
    float b1[N]; const float *x = au(0, b1); float *L = ao(0), *R = ao(1); const float m = V(7), keep = int(V(1)) == 0 ? 0.f : int(V(1)) == 1 ? .4f : .88f; const bool stop = high[2];
    for (int i = 0; i < N; ++i) { const float u = x ? x[i] : 0, a = std::fabs(u); L[i] = R[i] = u * (1 - m); e += u * u; zc += (u >= 0) != (was >= 0); was = u; quick += (a - quick) * .004f; slow += (a - slow) * .0002f; }
    if (!stop) {
      for (int i = 0; i < N; ++i) { auto &q = b[size_t(w + i)]; q = int16_t(clampf(float(q) * keep + (x ? x[i] : 0) * 20000, -32000, 32000)); } w += N;
      if (w % Piece == 0) { auto &q = s[size_t(w / Piece - 1)]; const float lv = std::sqrt(e / Piece); q.bite = lv / (before + .01f) * .25f; before = lv; q.e = keep > 0 ? std::max(lv, q.e * keep) : lv; q.z = std::min(1.f, float(zc) / (Piece * .3f)); q.worn *= keep; e = 0; zc = 0; seen = std::min(seen + 1, Pieces - 1); if (w >= Frames) w = 0; }
    } else if ((hold += 1) > 31) { hold = 0; e = 0; zc = 0; }
    // when: asked, or by itself, more of it as the mode has it
    bool ask = edge[1]; if (!has(1)) { const int mode = int(V(0)); float f = V(2) / Cr; if (mode == 2) f *= .3f + 3.5f * (1 - std::min(1.f, quick * 14)); if (mode == 0) { const bool hit = quick > slow * 1.9f + .01f; if (hit && !up && rest > int(Cr * .12f)) c += .25f + V(2); up = hit; f *= .25f; } c += f * (.4f + 1.2f * r.uni()); if (c >= 1) { c = 0; ask = true; } } ++rest; bool said = false; if (ask) { said = recall(); if (said) rest = 0; else if (!has(1)) c = .95f; }
    for (auto &q : v) if (q.on) { const float fade = float(std::min(3000, q.len / 3)); for (int i = 0; i < N; ++i) { const float a = std::min(1.f, std::min(float(q.n), float(q.len - q.n)) / fade); q.z += (float(b[size_t(q.at)]) * (1.f / 20000) * q.g - q.z) * q.k; const float y = q.z * a * m; L[i] += y * q.l * 1.3f; R[i] += y * q.r * 1.3f; q.at += q.dir; if (q.at >= Frames) q.at = 0; if (q.at < 0) q.at = Frames - 1; if (++q.n >= q.len) { q.on = false; break; } } }
    go(2, said); bool any = false; for (auto &q : v) any |= q.on; lamp = any ? .8f : 0;
  }
};

// CHAMBER: a room with slanted walls, the sound going round in it, and four who listen from where they stand. Every wall
// is a mirror: what is heard is the sound's images, each as far as it is, so a sound that moves bends its pitch.
struct Wall { float nx, ny, d; };   // (a point p is inside where nx x + ny y < d)
struct Chamber final : Mod {
  static constexpr int Ears = 4, Taps = 9; struct Image { float a = 1, b = 0, c = 0, d = 1, x = 0, y = 0, g = 1; };   // (where an image stands, from where the sound does)
  Line line; std::vector<Image> im; float tap[Ears][Taps]{}, gain[Ears][Taps]{}, z[Ears]{}, z2[Ears]{}, fb = 0, fz = 0, ph = 0, sx = 0, sy = 0; int pick[Ears][Taps]{}; int shape = -1, ear = 0; bool on = false; float ex[Ears]{}, ey[Ears]{};
  Chamber() { line.make(5.9f); im.reserve(64); }
  void room(int s) {
    static const struct { int n; float turn, slant, flat; } kinds[] = {{4, .05f, .12f, 4.2f}, {4, .785f, 0, 1}, {3, .2f, .25f, 1.3f}, {6, .1f, .05f, 1}, {5, .4f, .45f, 1.8f}, {4, .785f, .03f, 7}, {3, .52f, 0, 1}, {7, .3f, .6f, 1.2f}};
    const auto &q = kinds[std::clamp(s, 0, 7)]; Wall wall[7]; for (int k = 0; k < q.n; ++k) { const float a = TwoPi * float(k) / float(q.n) + q.turn + q.slant * std::sin(float(k) * 2.3f + 1), x = std::cos(a) / q.flat, y = std::sin(a), l = std::sqrt(x * x + y * y); wall[k] = {x / l, y / l, .5f / l * (1 + q.slant * .4f * std::cos(float(k) * 3.1f))}; }
    auto mirror = [&](const Image &i, const Wall &w0) { Image o; const float xx = 1 - 2 * w0.nx * w0.nx, xy = -2 * w0.nx * w0.ny, yy = 1 - 2 * w0.ny * w0.ny; o.a = xx * i.a + xy * i.c; o.b = xx * i.b + xy * i.d; o.c = xy * i.a + yy * i.c; o.d = xy * i.b + yy * i.d; o.x = xx * i.x + xy * i.y + 2 * w0.d * w0.nx; o.y = xy * i.x + yy * i.y + 2 * w0.d * w0.ny; o.g = i.g; return o; };
    im.clear(); im.push_back({}); for (int k = 0; k < q.n; ++k) { auto o = mirror({}, wall[k]); o.g = 1; im.push_back(o); } const size_t once = im.size(); for (size_t j = 1; j < once; ++j) for (int k = 0; k < q.n && im.size() < 64; ++k) if (size_t(k) != j - 1) { auto o = mirror(im[j], wall[k]); o.g = 2; im.push_back(o); }
    static const float px[] = {-.32f, .3f, -.18f, .22f}, py[] = {.24f, .2f, -.3f, -.26f}; for (int e = 0; e < Ears; ++e) { ex[e] = px[e] * (q.flat > 2 ? std::min(2.5f, q.flat * .5f) : 1); ey[e] = py[e] / (q.flat > 2 ? 1.6f : 1);
      // the sound itself, the walls once, then some of those twice, not the same for all
      pick[e][0] = 0; int n = 1; for (size_t j = 1; j < once && n < Taps - 2; ++j) pick[e][n++] = int(j); for (int t = 0; n < Taps; ++t) pick[e][n++] = int(once + size_t(e * 5 + t * 7) % std::max<size_t>(1, im.size() - once)); }
  }
  void run() override {
    const int s = int(V(0)); if (s != shape) { shape = s; room(s); }
    float b1[N]; const float *x = au(0, b1); ph = wrap(ph + V(4) / Cr); const float far = V(3) * .42f, mv = has(1) ? cv(1) * .4f : 0; const float tx = far * sinp(ph) + mv, ty = far * sinw(ph * 1 + .25f + .07f * sinp(ph)) - mv * .5f; if (!on) { sx = tx; sy = ty; } sx += (tx - sx) * .02f; sy += (ty - sy) * .02f;
    // metres into samples; STRETCH takes the same shape out to seconds
    const float st = V(2), scale = V(1) * Sr / 343 * std::exp2(st * st * 5.5f), hard = .35f + V(5) * .6f, k = lpCoef(2200 * std::exp2(V(5) * 2.8f)), again = V(6) * .82f, m = V(7), most = float(line.mask) - 80; float *o[Ears] = {ao(0), ao(1), ao(2), ao(3)}; float mix[N]{}; const float slow = st > .02f ? .012f + .05f * (1 - st) : .08f;
    alignas(16) float in[N]; for (int i = 0; i < N; ++i) in[i] = x ? x[i] : 0;
    const int w0 = line.w; { float f = fb; for (int i = 0; i < N; ++i) line.push(in[i] + back[i]); (void)f; }
    for (int e = 0; e < Ears; ++e) {
      if (e >= 2 && !wants(e)) { std::fill(o[e], o[e] + N, 0.f); continue; } alignas(16) float sum[N]{}, one[N]{};
      for (int t = 0; t < Taps; ++t) {
        const Image &q = im[size_t(pick[e][t])]; const float ix = q.a * sx + q.b * sy + q.x - ex[e], iy = q.c * sx + q.d * sy + q.y - ey[e], d = std::sqrt(ix * ix + iy * iy + .004f), to = clampf(d * scale, 1, most), gT = (t == 0 ? .75f : q.g > 1.5f ? hard * hard : hard) / (.45f + d * 1.15f) * (t & 1 ? -.62f : .62f);
        if (!on) { tap[e][t] = to; gain[e][t] = gT; } const float from = tap[e][t], next = from + clampf((to - from) * slow, -14, 14), g0 = gain[e][t]; gain[e][t] += (gT - g0) * .05f; tap[e][t] = next; const float ds = (next - from) / N, dg = (gain[e][t] - g0) / N; float p = from, g = g0; float *u = t == 0 ? one : sum;
        for (int i = 0; i < N; ++i) { p += ds; g += dg; const int n = int(p); const float f = p - float(n); const int at = w0 + i - n; const float a = line.b[size_t(at & line.mask)], c = line.b[size_t((at - 1) & line.mask)]; u[i] += (a + (c - a) * f) * g; }
      }
      for (int i = 0; i < N; ++i) { z[e] += (sum[i] - z[e]) * k; const float y = one[i] + z[e]; mix[i] += z[e]; o[e][i] = in[i] * (1 - m) * (e < 2 ? 1.f : 0.f) + y * m; }
    }
    const float bg = again * .42f; for (int i = 0; i < N; ++i) { fz += (mix[i] - fz) * .0012f; back[i] = tanhish((mix[i] - fz) * bg); } on = true;
  }
  float back[N]{};
};

// FIELD: a plane of sixteen by sixteen that lives by a law of its own, and five places where it is read.
struct Field final : Mod {
  static constexpr int W = 16; float g[W * W]{}, q[W * W]{}; uint8_t s[W * W]{}; float c = 1, x = 8, y = 8, dir = 0, o[5]{}, act = 0; int law = -1, stale = 0, sum = 0; 
  static int at(int a, int b) { return ((b & 15) << 4) | (a & 15); }
  void start() { for (int k = 0; k < W * W; ++k) { g[k] = r.bi(); q[k] = law == 1 ? 0 : g[k]; s[k] = uint8_t(law == 2 ? r.below(4) : law == 5 ? r.below(9) : r.next() & 1); } if (law == 1) std::fill(g, g + W * W, 0.f); }
  bool stepped(bool drop) {
    const float heat = V(4); bool ev = false; const int dx = r.below(W), dy = r.below(W);
    switch (law) {
      case 0: {   // air: every place drifts towards its neighbours and is pushed by chance
        for (int b = 0; b < W; ++b) for (int a = 0; a < W; ++a) q[at(a, b)] = clampf((g[at(a, b)] * 2 + g[at(a + 1, b)] + g[at(a - 1, b)] + g[at(a, b + 1)] + g[at(a, b - 1)]) / 6 + r.bi() * (.12f + .75f * heat), -1.4f, 1.4f); std::swap_ranges(g, g + W * W, q); if (drop) for (int k = 0; k < 9; ++k) g[at(dx + k % 3, dy + k / 3)] = 1.4f * (r.next() & 1 ? 1.f : -1.f); ev = drop || r.uni() < .06f; break; }
      case 1: {   // water: rings from each drop, crossing
        if (drop || r.uni() < .03f + heat * .3f) { const float v = 1.6f * (r.next() & 1 ? 1.f : -1.f); g[at(dx, dy)] += v; g[at(dx + 1, dy)] += v * .5f; g[at(dx, dy + 1)] += v * .5f; ev = true; }
        for (int b = 0; b < W; ++b) for (int a = 0; a < W; ++a) { const int k = at(a, b); q[k] = clampf(((g[at(a + 1, b)] + g[at(a - 1, b)] + g[at(a, b + 1)] + g[at(a, b - 1)]) * .5f - q[k]) * .985f, -2, 2); } std::swap_ranges(g, g + W * W, q); break; }
      case 2: {   // sand: a grain at a time, for long nothing, then a slide
        for (int k = 0; k < 1 + int(heat * 6) + (drop ? 12 : 0); ++k) ++s[at(6 + r.below(5), 6 + r.below(5))]; int fell = 0;
        for (int pass = 0; pass < 24; ++pass) { bool any = false; for (int b = 0; b < W; ++b) for (int a = 0; a < W; ++a) { const int k = at(a, b); if (s[k] < 4) continue; s[k] = uint8_t(s[k] - 4); ++fell; any = true; g[k] = 1; if (a < W - 1) ++s[k + 1]; if (a > 0) ++s[k - 1]; if (b < W - 1) ++s[k + W]; if (b > 0) ++s[k - W]; } if (!any) break; }
        for (int k = 0; k < W * W; ++k) g[k] += ((float(s[k]) * .5f - 1) * .8f - g[k]) * .25f; ev = fell > 14; break; }
      case 3: {   // magnets: each leans to its neighbours, the heat upsets them
        const float T = .6f + heat * heat * 4.5f; int up = 0; for (int t = 0; t < W * W; ++t) { const int a = r.below(W), b = r.below(W), k = at(a, b); const int me = s[k] & 1 ? 1 : -1, nb = (s[at(a + 1, b)] & 1) + (s[at(a - 1, b)] & 1) + (s[at(a, b + 1)] & 1) + (s[at(a, b - 1)] & 1); const float d = float(2 * me * (2 * nb - 4)); if (d <= 0 ? r.uni() < .6f : r.uni() < std::exp(-d / T)) s[k] ^= 1; } if (drop || r.uni() < .006f) for (int k = 0; k < 49; ++k) s[at(dx + k % 7, dy + k / 7)] ^= 1; for (int k = 0; k < W * W; ++k) { up += s[k] & 1; g[k] += ((s[k] & 1 ? 1.f : -1.f) - g[k]) * .4f; } ev = (up > 128) != (sum > 128); sum = up; break; }
      case 4: {   // life, with a handful of new cells when it has settled
        uint8_t n[W * W]; int born = 0, live = 0; for (int b = 0; b < W; ++b) for (int a = 0; a < W; ++a) { int k = 0; for (int j = -1; j < 2; ++j) for (int i = -1; i < 2; ++i) if (i || j) k += s[at(a + i, b + j)] & 1; const bool was = s[at(a, b)] & 1, is = k == 3 || (was && k == 2); n[at(a, b)] = is; born += is && !was; live += is; } std::copy(n, n + W * W, s); stale = born < 5 ? stale + 1 : 0;
        if (drop || stale > 6 + int((1 - heat) * 20) || live < 8) { for (int k = 0; k < 40; ++k) s[at(dx + r.below(8), dy + r.below(8))] = 1; stale = 0; ev = true; } for (int k = 0; k < W * W; ++k) g[k] += ((s[k] & 1 ? 1.3f : -.5f) - g[k]) * .5f; break; }
      default: {  // spirals: each state is eaten by the next
        uint8_t n[W * W]; int eaten = 0; for (int b = 0; b < W; ++b) for (int a = 0; a < W; ++a) { const uint8_t me = s[at(a, b)], to = uint8_t((me + 1) % 9); const bool e = s[at(a + 1, b)] == to || s[at(a - 1, b)] == to || s[at(a, b + 1)] == to || s[at(a, b - 1)] == to || r.uni() < heat * .02f; n[at(a, b)] = e ? to : me; eaten += e; } ev = n[at(8, 8)] == 0 && s[at(8, 8)] != 0; std::copy(n, n + W * W, s); if (drop || eaten < 6) for (int k = 0; k < 64; ++k) s[at(dx + k % 8, dy + k / 8)] = uint8_t(r.below(9)); for (int k = 0; k < W * W; ++k) g[k] = sinp(float(s[k]) / 9); break; }
    }
    return ev;
  }
  float look(float a, float b) const { const int i = int(std::floor(a)), j = int(std::floor(b)); const float u = a - float(i), v = b - float(j); return (g[at(i, j)] * (1 - u) + g[at(i + 1, j)] * u) * (1 - v) + (g[at(i, j + 1)] * (1 - u) + g[at(i + 1, j + 1)] * u) * v; }
  void run() override {
    const int l = int(V(0)); if (l != law) { law = l; start(); for (int k = 0; k < 12; ++k) stepped(false); } bool ev = false;
    if (h->running && !high[1]) { c += V(1) / Cr; if (c >= 1 || edge[0]) { c = std::min(.5f, std::max(0.f, c - 1)); ev = stepped(edge[0]); } const float f = V(3) * V(3) * 10 / Cr; dir += r.bi() * .004f; x += f * sinw(dir); y += f * sinw(dir + .25f); if (x < 0) x += 16; if (x >= 16) x -= 16; if (y < 0) y += 16; if (y >= 16) y -= 16; }
    const float apart = .4f + (1 - V(2)) * 6, k = coefBlock(V(6)), up = law == 0 ? 2.2f : law == 1 ? 1.6f : 1.15f; static const float px[] = {0, 1, -.31f, -.81f, .59f}, py[] = {0, .1f, .95f, -.59f, -.81f};
    for (int j = 0; j < 5; ++j) { const float v = look(x + px[j] * apart + 16, y + py[j] * apart + 16) * up * V(5); o[j] += (clampf(v, -1, 1) - o[j]) * k; co(j, o[j]); } go(5, ev); lamp = std::fabs(o[0]);
  }
};

// FORM: a piece with a beginning, a climax and an end. Its LEVEL is also the patch's own, put on after the leveller, as
// far as DYNAMICS says.
struct Form final : Mod {
  struct Part { float len = 1, level = .5f, dense = .5f, tense = .5f; bool sudden = false; }; std::array<Part, 9> part; int n = 0, at = 0; float t = 0, rest = 0, from[3]{}, now[3]{}, bridge[3]{}; bool on = false, over = false; int shape = 0;
  void draw(bool same) {
    if (same && n) return; shape = int(V(1)); const float cl = clampf(V(2), .1f, .95f); auto set = [&](std::initializer_list<Part> l) { n = 0; for (auto &p : l) part[size_t(n++)] = p; };
    switch (shape) {
      case 0: set({{cl * .35f, .45f, .35f, .25f}, {cl * .4f, .62f, .55f, .5f}, {cl * .25f, 1, 1, 1}, {(1 - cl) * .35f, .7f, .6f, .6f}, {(1 - cl) * .65f, .12f, .1f, .1f}}); break;
      case 1: set({{.3f, .35f, .3f, .3f}, {.3f, .55f, .5f, .55f}, {.4f, 1, 1, 1}}); break;
      case 2: set({{.06f, 1, 1, .8f, true}, {.3f, .72f, .75f, .9f}, {.34f, .45f, .4f, .6f}, {.3f, .1f, .08f, .2f}}); break;
      case 3: set({{.16f, .6f, .6f, .45f}, {.12f, .3f, .2f, .2f}, {.2f, .8f, .75f, .7f}, {.12f, .35f, .25f, .3f}, {.22f, 1, 1, 1}, {.18f, .12f, .1f, .1f}}); break;
      case 4: set({{.02f, .45f, .3f, .15f, true}, {cl * .9f, .5f, .35f, .25f}, {.02f, .95f, .95f, .85f, true}, {(1 - cl) * .9f, 1, 1, 1}, {.05f, .3f, .2f, .4f}}); break;
      default: { n = 4 + r.below(5); const int top = std::clamp(int(cl * float(n)), 1, n - 1); for (int k = 0; k < n; ++k) { auto &p = part[size_t(k)]; const float near = 1 - std::fabs(float(k - top)) / float(n); p = {.25f + r.uni() * 1.2f, k == top ? 1 : clampf(near * (.4f + .6f * r.uni()), .1f, .85f), clampf(near * (.3f + .9f * r.uni()), 0, 1), k == top ? 1 : clampf(near * (.3f + .8f * r.uni()), 0, 1), r.uni() < V(4) * .6f}; } break; }
    }
    float s = 0; for (int k = 0; k < n; ++k) { auto &p = part[size_t(k)]; p.len *= std::exp2(r.bi() * .35f); s += p.len; } for (int k = 0; k < n; ++k) part[size_t(k)].len /= s;
  }
  void begin(bool same) { draw(same); at = 0; t = 0; over = false; rest = 0; for (float &x : bridge) x = 0; from[0] = .34f; from[1] = .1f; from[2] = .1f; }
  void run() override {
    bool fresh = false, end = false; if (!on || h->started || edge[0]) { begin(on && int(V(6)) == 1); on = true; fresh = true; }
    if (h->running) {
      if (over) { rest += 1 / Cr; if (int(V(6)) != 2 && rest > V(5)) { begin(int(V(6)) == 1); fresh = true; } }
      else {
        auto &p = part[size_t(at)]; t += 1 / (std::max(1.f, p.len * V(0)) * Cr); if (edge[1]) t = 1; const float to[3] = {p.level, p.dense, p.tense}, u = std::min(1.f, t), e = p.sudden ? std::min(1.f, u * p.len * V(0) / .05f) : u * u * (3 - 2 * u);
        // an uneven way there, that arrives all the same
        const float un = V(3) * .5f, left = std::max(.002f, (1 - u)); for (int k = 0; k < 3; ++k) { bridge[k] += r.bi() * un * .03f - bridge[k] * std::min(1.f, .0012f + 1 / (left * p.len * V(0) * Cr)); now[k] = clampf(from[k] + (to[k] - from[k]) * e + bridge[k] * (u < 1 ? 1.f : 0.f), 0, 1); }
        if (t >= 1) { for (int k = 0; k < 3; ++k) from[k] = to[k]; t = 0; fresh = true; if (++at >= n) { at = n - 1; over = end = true; fresh = false; rest = 0; } }
      }
    }
    if (over) { const float k = coefBlock(.015f + (1 - (shape == 1 ? 1.f : V(4))) * 1.6f); for (float &x : now) x += (0 - x) * k; }
    co(0, now[0] * 2 - 1); co(1, now[1] * 2 - 1); co(2, now[2] * 2 - 1); go(3, fresh); go(4, end); const float dy = V(7), lv = now[0] < .002f ? 0 : .14f + .86f * std::pow(now[0], 1.3f), aim = dy < .12f ? 1.f : lv <= 0 ? (dy > .45f ? 0.f : .1f) : std::pow(lv, std::min(1.f, dy)); shade += clampf(aim - shade, -.02f, .02f); step = uint8_t(at); lamp = now[0];
  }
};
} // namespace
std::unique_ptr<Mod> makePlace(int kind) {
  switch (kind) {
    case UkSpiral: return std::make_unique<Spiral>(); case UkMemory: return std::make_unique<Memory>(); case UkChamber: return std::make_unique<Chamber>(); case UkField: return std::make_unique<Field>(); case UkForm: return std::make_unique<Form>(); default: return nullptr;
  }
}
} // namespace uni
} // namespace amalthea
