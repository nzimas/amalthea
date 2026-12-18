// SPDX-License-Identifier: GPL-3.0-or-later
// UNIVERSE's modules of matter (build 233): what rubs, breaks, speaks and is taken apart. After the modules named in
// universe_modules.cpp, each written here from what it does.
#include "universe_mod.hpp"
#include "attic_stft.hpp"
namespace amalthea {
namespace uni {
namespace {
// WAVESETS: the sound cut where it crosses zero on its way up, and its cycles dropped, repeated, averaged, redrawn. The
// reader goes cycle by cycle a little behind; with nothing new to read it says the last one again.
struct Wavesets final : Mod {
  static constexpr int Size = 1 << 17, Mask = Size - 1, Marks = 4096;
  struct Cycle { int64_t at = 0; int len = 1; float peak = 0; };
  std::vector<float> b; std::vector<Cycle> q; int64_t w = 0, last = 0; int64_t head = 0, next = 0;   // (cycles written, the next to read)
  float lp = 0, pk = 0, dc = 0; bool low = false; float lp2 = 0; bool low2 = false; int since2 = 0, other = 0;   // OTHER's own cycles
  int64_t from = 0; int len = 64, pos = 0; float gain = 1, rate = 1, turn = 1e9f, peak = 0, was = 0, joint = 0; int shape = -1; bool back = false;
  int64_t first = 0; int group = 1, in = 0, again = 0; bool on = false; std::array<Cycle, 6> mean{}; int means = 0;
  Wavesets() : b(size_t(Size), 0.f), q(size_t(Marks)) {}
  const Cycle &cyc(int64_t k) const { return q[size_t(k & (Marks - 1))]; }
  float read(int64_t at, float p) const { const int i = int(p); const float f = p - float(i); const float x = b[size_t((at + i) & Mask)], y = b[size_t((at + i + 1) & Mask)]; return x + (y - x) * f; }
  int64_t behind(int n) const { int64_t k = head - 1; int total = cyc(k).len; while (n-- > 0 && k > 1 && total < 30000) total += cyc(--k).len; return k; }   // (so many cycles ago)
  bool cycle() {   // the next one to say; true: a group begins
    const int kind = int(V(0)); const float am = V(2); bool fresh = false;
    if (head < 2) { from = std::max<int64_t>(0, w - 64); len = 64; gain = 0; shape = -1; rate = 1; means = 0; return false; }
    if (in >= group) {
      fresh = true; in = 0; const int most = int(V(1));
      if (again > 0) --again; else {
        first = next; if (head - first < std::max(1, most / 2) || head - first > 2000 || w - cyc(first).at > 66000) first = behind(most + 2);   // (nothing left to read, or too far behind)
        first = std::min(first, head - 1); group = 1; int total = cyc(first).len; while (group < most && first + group < head && total < 30000) total += cyc(first + group++).len;
        next = first + group; on = r.uni() < V(3); if (on && kind == 1) again = 1 + int(am * 7 * r.uni() + am * 1.5f);
      }
    }
    int64_t k = first + in; if (on && kind == 6) k = first + group - 1 - in; k = clampi(k); Cycle c = cyc(k); from = c.at; len = c.len; peak = c.peak; gain = 1; rate = 1; turn = 1e9f; shape = -1; back = false; means = 0; const int n = in++;
    if (!on) return fresh;
    switch (kind) {
      case 0: if (float(n) < am * float(group) || (group == 1 && r.uni() < am)) gain = 0; break;
      case 2: means = std::min({6, group, 1 + int(am * 6)}); for (int j = 0; j < means; ++j) mean[size_t(j)] = cyc(clampi(first + (group * j) / means)); break;
      case 3: shape = int(V(4)); break;
      case 4: { int64_t best = first; for (int j = 1; j < group; ++j) if (cyc(first + j).peak > cyc(best).peak) best = first + j; if (r.uni() < .3f + .7f * am) { const Cycle &s = cyc(best); from = s.at; rate = float(s.len) / float(len); } break; }
      case 5: rate = std::exp2(r.bi() * 2 * am); turn = float(len); break;
      case 6: back = am > .6f; break;
      case 7: { const int to = has(1) ? other : cyc(clampi(first + r.below(group))).len; if (to > 4) { const float l = std::exp2(std::log2(float(len)) * (1 - am) + std::log2(float(to)) * am); rate = float(len) / l; len = std::max(4, int(l)); } break; }
      default: break;
    }
    return fresh;
  }
  int64_t clampi(int64_t k) const { return std::clamp<int64_t>(k, std::max<int64_t>(0, head - Marks + 8), head - 1); }
  void mark(float x) { pk = std::max(pk, std::fabs(x)); const float th = .0015f; if (lp < -th) low = true; const int n = int(w - last); if ((low && lp >= 0 && n > 12) || n > 2205) { q[size_t(head & (Marks - 1))] = {last, n, pk}; ++head; last = w; low = false; pk = 0; } }
  void run() override {
    float b1[N], b2[N]; const float *x = au(0, b1), *y = au(1, b2); float *o = ao(0); const float k = lpCoef(9000 * std::exp2(-V(5) * 5.5f)), mx = V(6); bool hit = false;
    for (int i = 0; i < N; ++i) {
      const float u = x ? x[i] : 0; dc += (u - dc) * .0008f; b[size_t(w & Mask)] = u; lp += (u - dc - lp) * k; mark(u); ++w;
      if (y) { lp2 += (y[i] - lp2) * k; ++since2; if (lp2 < -.002f) low2 = true; if ((low2 && lp2 >= 0 && since2 > 12) || since2 > 2205) { other = since2; since2 = 0; low2 = false; } }
      float v = 0;
      if (gain > 0) {
        if (shape >= 0) { const float t = float(pos) / float(len), g = peak * V(2) * 1.1f; float s = 0; switch (shape) { case 0: s = t < .5f ? .7f : -.7f; break; case 1: s = t < .25f ? 4 * t : t < .75f ? 2 - 4 * t : 4 * t - 4; break; case 2: s = pos < 12 ? 1 - float(pos) / 12 : 0; break; default: s = sinp(t); break; } v = s * g + read(from, float(pos)) * (1 - V(2)); }
        else if (means > 1) { const float t = float(pos) / float(len); for (int j = 0; j < means; ++j) v += read(mean[size_t(j)].at, t * float(mean[size_t(j)].len)); v /= float(means) * .75f; }
        else { float p = float(pos) * rate; if (back) p = float(len) - 1 - p; while (p >= turn) p -= turn; v = read(from, std::max(0.f, p)); }
      }
      if (pos == 0) joint = was - v; joint *= .93f; v += joint; was = v; o[i] = u * (1 - mx) + v * mx;
      if (++pos >= len) { pos = 0; hit |= cycle(); }
    }
    go(1, hit);
  }
};

// DUFFING: a forced spring with two places to rest, and 24 resonances between what it does and what it feels.
const float metal[5][24] = {   // (each body's partials, as multiples of its lowest)
  {1, 1.41f, 1.73f, 2.31f, 2.83f, 3.16f, 3.87f, 4.12f, 4.9f, 5.39f, 6.08f, 6.71f, 7.48f, 8.06f, 8.94f, 9.75f, 10.8f, 11.9f, 13.1f, 14.6f, 16.2f, 18.3f, 20.7f, 23.6f},
  {1, 2, 2.4f, 3, 4, 4.2f, 5.33f, 5.43f, 6.6f, 8, 8.2f, 9.3f, 10.9f, 12, 13.4f, 14.7f, 16.2f, 17.8f, 19.5f, 21.4f, 23.3f, 25.5f, 27.8f, 30.1f},
  {1, 2.76f, 2.79f, 5.4f, 5.5f, 8.93f, 9.02f, 11.3f, 13.34f, 13.5f, 16.1f, 18.64f, 18.8f, 21.7f, 24.8f, 25.1f, 28, 31.9f, 32.1f, 35.6f, 39.8f, 40.1f, 44.3f, 48.7f},
  {1, 2.08f, 3.41f, 3.89f, 5, 5.95f, 6.82f, 8.28f, 8.72f, 10.3f, 11.7f, 11.9f, 13.6f, 15.1f, 15.9f, 17.8f, 19.6f, 20.4f, 22.3f, 24.5f, 26.1f, 28, 30.6f, 33.2f},
  {1, 1.07f, 1.31f, 1.37f, 1.9f, 2.03f, 2.71f, 2.83f, 3.9f, 4.07f, 5.3f, 5.61f, 7.4f, 7.83f, 10.1f, 10.9f, 13.7f, 14.9f, 18.3f, 19.8f, 24.1f, 26.3f, 31.2f, 33.9f}};
struct Duffing final : Mod {
  Bands<24> f; float x = .3f, y = 0, t = 0, fb = 0, lp = 0, dc = 0, quiet = 0, odd[24]{}, hz[24]{}, tilt[24]{}, ring = 0, sway = 0, swayTo = 0, lean = 0, leanTo = 0; int turn = 0, idle = 0; bool on = false;
  void run() override {
    if (!on) { on = true; for (float &q : odd) q = r.bi(); x = r.bi(); y = r.bi(); for (int k = 0; k < 24; ++k) tune(k, true); }
    for (int j = 0; j < 3; ++j) { tune(turn, false); turn = (turn + 1) % 24; } if (edge[2]) { y += 1.6f * (r.next() & 1 ? 1.f : -1.f); idle = 0; }
    if (r.uni() < .0012f) swayTo = r.bi(); if (r.uni() < .0008f) leanTo = r.bi(); sway += (swayTo - sway) * .0016f; lean += (leanTo - lean) * .001f;   // (nothing is pushed twice in the same way: it holds a tone, then loses it)
    float b1[N]; const float *in = au(0, b1); const float w = hzOf(octs(1, 1)) * (1 + .05f * lean), step = std::min(.5f, w * TwoPi / Sr / (1.15f + .25f * lean)), force = (.24f + V(0) * 1.1f) * (1 + .4f * sway), damp = .06f + V(2) * .42f, back = V(6) * V(6) * 4.5f, k = lpCoef(14000 * std::exp2(-V(7) * 5)); float *o = ao(0), *raw = ao(1); float e = 0; const float bright = 1 - V(7), loop = V(6) * V(6) * 1.5f;
    alignas(16) float p[24];
    for (int i = 0; i < N; ++i) {
      t += w / Sr; if (t >= 1) t -= 1; const float push = in ? in[i] * 2.2f : sinp(t);
      y += step * (x - x * x * x - damp * y + force * push + back * fb); y = clampf(y, -3.5f, 3.5f); x = clampf(x + step * y, -2.6f, 2.6f);
      dc += (x - dc) * .0012f; const float s = (x - dc) * .6f;
      // the spring scrapes the body where it swings widest, and the body's own sound goes round through that contact: it screams when the two agree
      const float scrape = sinw(x * (.7f + .9f * bright) + y * .22f) , hold = x * x * .5f; f.run(scrape * (.25f + .5f * bright) + s * .3f + tanhish(ring * 2.2f) * loop * std::min(1.2f, hold), p);
      float u = 0, v = 0, m = 0, q = 0; for (int j = 0; j < 24; j += 2) { u += p[j]; v += p[j + 1]; m += p[j] * tilt[j]; q += p[j + 1] * tilt[j + 1]; } ring = m + q; fb = tanhish((u - v) * .5f); lp += (tanhish(ring * .8f) + s * .08f - lp) * k; o[i] = tanhish(lp * 1.1f) * .7f; raw[i] = x * .6f; e += std::fabs(o[i]);
    }
    // (caught in one of its two places it would say nothing: pushed out again)
    quiet += (e / N - quiet) * .01f; if (quiet < .02f && ++idle > 300) { y += 2.2f * r.bi(); x = -x; idle = 0; }
  }
  void tune(int k, bool now) { const int body = std::clamp(int(V(3)), 0, 4); static const float lowest[] = {118, 164, 92, 141, 310}; const float to = std::min(15500.f, lowest[body] * metal[body][k] * std::exp2(odd[k] * V(5) * .9f)); hz[k] = now ? to : hz[k] * std::exp2(std::log2(to / hz[k]) * .12f); f.set(k, hz[k], 3 + std::exp2(V(4) * 8)); tilt[k] = std::min(5.f, std::pow(hz[k] / 260, .62f)) * (.75f + .25f * odd[k]); }
};

// FRICTION: a hand pulls a spring, the spring holds until the grip gives way, and each slip strikes the object. What the
// object does moves the grip, so quick slips fall in with its tones and it sings.
struct Thing { float lowest; float p[10]; float q, dull; };
const Thing things[6] = {
  {62, {1, 2, 4, 4.03f, 8.1f, 12.2f, 12.6f, 19, 27, 41}, 5, .78f},                       // a door: wood
  {410, {1, 2.32f, 4.25f, 6.63f, 9.38f, 12.4f, 15.9f, 19.8f, 24, 28.6f}, 240, .8f},      // a glass
  {196, {1, 2.71f, 5.02f, 5.06f, 7.9f, 11.2f, 14.9f, 18.9f, 23.4f, 28}, 420, .7f},       // a bowl
  {88, {1, 1.6f, 2.3f, 3.1f, 4.4f, 5.9f, 8.1f, 11.3f, 15.2f, 21}, 70, .88f},             // a sheet
  {140, {1, 1.5f, 2.2f, 3.7f, 5.1f, 7.7f, 10, 13, 18, 25}, 3, .7f},                      // a rope
  {48, {1, 1.7f, 2.9f, 4.6f, 6.1f, 9.3f, 13.7f, 18, 26, 37}, 4, .62f}};                  // a floor
struct Friction final : Mod {
  Bands<12> b; alignas(16) float g[12]{}; float load = 0, grip = 1, y = 0, n1 = 0, burst = 0, dl = 0, sp = 0, pr = 0, spTo = .5f, prTo = .5f, rub = 0, hush = 1; int left = 0, turn = 0; bool on = false;
  void run() override {
    const Thing &o = things[std::clamp(int(V(4)), 0, 5)]; const float size = std::exp2((.5f - V(5)) * 4 + cv(1) * 5);
    for (int j = 0; j < (on ? 3 : 10); ++j) { const int k = turn; turn = (turn + 1) % 10; const float hz = o.lowest * o.p[k] * size; b.set(k, std::min(hz, 15000.f), std::max(2.f, o.q * std::exp2((V(6) - .4f) * 5) * (1 - .05f * float(k)))); const float bw = std::max(.0006f, hz / (Sr * std::max(2.f, o.q * std::exp2((V(6) - .4f) * 5)))); g[k] = hz < 15000 ? std::min(26.f, .42f / std::sqrt(bw)) * std::min(1.f, std::pow(hz / 260, .8f)) * std::pow(o.dull + (1 - o.dull) * .5f * V(0), float(k)) * (k & 1 ? -1.f : 1.f) : 0; } on = true;
    // GESTURE: an uneven hand, that also rests
    if (--left <= 0) { const float u = r.uni(); left = int(Cr * (.15f + 2.6f * r.uni() * r.uni())); spTo = r.uni(); prTo = r.uni(); hush = u < .22f ? .02f : 1; }
    const float ge = V(7); sp += (spTo - sp) * .006f; pr += (prTo - pr) * .004f; const float speed = clampf(V(1) + ge * (sp - .5f) * .9f, 0, 1), press = clampf(V(0) + (has(0) ? cv(0) * .5f : 0) + ge * (pr - .5f) * .6f, 0, 1.2f), rest = 1 - ge * (1 - hush);
    const float hand = 1.1f * std::exp2(speed * 9.4f) / Sr * rest, wet = V(3), hold = .35f + press * 1.1f, rough = V(2); float xb[N]; const float *in = au(2, xb); float *out0 = ao(0); bool slip = false; const float sings = o.q > 30 ? .3f : .7f, tone = .08f + .85f * press * (1 - wet * .6f), ring = 1 + wet * 1.4f;
    for (int i = 0; i < N; ++i) {
      load += hand * (1 + .25f * rough * n1); n1 += (r.bi() - n1) * tone;
      if (load + y * (.5f + 2.2f * wet) * .35f > grip * hold) { burst += std::sqrt(std::max(.02f, load)) * (.55f + .6f * press); load *= .12f + .25f * r.uni() * rough; grip = 1 + rough * .75f * r.bi(); slip = true; }
      burst *= .9f - .25f * (1 - rough); float e = burst * (1 - rough * .6f + rough * 1.5f * n1); rub += ((hand * 900 > .3f ? press : 0) - rub) * .0006f; e += n1 * rub * .05f * (1 - wet) * rest;
      if (wet > sings) { const float v = (wet - sings) * .6f * rest * speed - y * 1.9f; e += v / (1 + v * v * 16) * .5f * wet * rest; } if (in) e += in[i] * .8f;
      alignas(16) float p[12]; b.run(e, p); float s = 0; for (int k = 0; k < 10; ++k) s += p[k] * g[k]; y = tanhish(s * ring * .5f); dl += (y - dl) * .7f; out0[i] = tanhish((dl + e * .12f) * 2.2f);
    }
    go(1, slip);
  }
};

// BREAKPOINTS: the wave is some points; each time round every one of them takes a step, up or down, longer or shorter.
struct Breakpoints final : Mod {
  float a[48]{}, t[48]{}, sa[48]{}, st[48]{}; float from = 0, to = 0, ph = 1, inc = .1f, dc = 0, z = 0, corr = 1, length = 0, mean = 0; int at = 0; bool on = false;
  float law() { const float u = r.bi(); switch (int(V(6))) { case 1: return (u + r.bi() + r.bi()) * .5f; case 2: return clampf(std::tan(u * 1.45f) * .22f, -4, 4); case 3: return std::sin(u * Pi * .5f) * .9f; default: return u; } }
  static float mirror(float x, float m) { for (int k = 0; k < 4; ++k) { if (x > m) x = 2 * m - x; else if (x < -m) x = -2 * m - x; else break; } return clampf(x, -m, m); }
  void run() override {
    const int n = std::clamp(int(V(1)), 3, 48); if (!on) { on = true; for (int k = 0; k < 48; ++k) { a[k] = r.bi(); t[k] = r.bi() * .3f; } at = 0; }
    const float f = hzOf(octs(0, 0)), each = Sr / f / float(n), dh = V(2) * V(2) * .7f, dt = V(3) * V(3) * .5f, range = .02f + V(4) * 2.4f, keep = V(5) * .97f, lock = V(7); const bool still = high[1]; bool turnd = false; float *o = ao(0);
    for (int i = 0; i < N; ++i) {
      ph += inc;
      if (ph >= 1) {
        ph -= 1; if (ph >= 1) ph = 0; from = to; if (++at >= n) { at = 0; turnd = true; const float want = Sr / f; corr += (clampf(want / std::max(8.f, length) * corr, .05f, 20) - corr) * .5f; mean += (clampf(std::log2(want / std::max(8.f, length)) * .4f, -1, 1) - mean) * .1f; length = 0; }
        if (!still) { sa[at] = clampf(sa[at] * keep + law() * dh, -.6f, .6f); a[at] = mirror(a[at] + sa[at], 1); st[at] = clampf(st[at] * keep + law() * dt, -.5f, .5f); t[at] = mirror(t[at] + st[at], range); }
        to = a[at]; const float d = std::max(1.f, each * std::exp2(t[at]) * (1 + (corr - 1) * lock)); length += d / (1 + (corr - 1) * lock) * (1 + (corr - 1) * lock); inc = 1 / d;
      }
      const float y = from + (to - from) * ph; dc += (y - dc) * .0012f; z += (y - dc - z) * .75f; o[i] = z * .62f;
    }
    co(1, clampf(mean, -1, 1)); go(2, turnd); lamp = std::fabs(z);
  }
};

// THROAT: folds that open and shut, and a tube of some twenty pieces from there to the lips.
struct Throat final : Mod {
  static constexpr int Most = 40; alignas(16) float R[Most + 1]{}, L[Most + 1]{}, K[Most + 1]{}, A[Most + 1]{}, nR[Most + 1]{}, nL[Most + 1]{}; int n = 22, narrow = 10; float tight = 1;
  float ph = 0, oq = .6f, br = 0, jit = 0, amp = 0, tg = .5f, mo = 0, ef = 1, tgT = .5f, moT = 0, efT = 1, n1 = 0, n2 = 0, hp = 0, burst = 0, lip = 0, lo = 0; int left = 0; bool fry = false, shut = false; Svf nose, nose2; float nb = 0;
  Throat() { for (float &x : A) x = 1; }
  void run() override {
    const float un = V(7); if (--left <= 0) {   // UNREST: from one posture to the next
      const float u = r.uni(); left = int(Cr * (.05f + (u < .3f ? .12f : 1.1f) * r.uni())); tgT = r.uni(); moT = r.uni() < .35f ? 1.f : r.uni() * .7f; efT = r.uni() < .22f ? 0.f : .45f + .75f * r.uni(); }
    const float c = .02f + .03f * un; tg += (tgT - tg) * c; mo += (moT - mo) * c * 1.6f; ef += (efT - ef) * c;
    const float tongue = clampf(V(3) + (tg - .5f) * un, 0, 1), mouth = clampf(V(4) + (mo - .25f) * un * .9f, 0, 1), effort = clampf((.1f + .9f * V(1)) * (1 + (ef - 1) * un) + (has(2) ? cv(2) * .6f : 0), 0, 1.2f);
    const int want = 13 + int(V(5) * 26); if (want != n) { n = want; for (int k = n; k <= Most; ++k) R[k] = L[k] = 0; }
    // the tube: narrow over the folds, wide, the tongue somewhere in it, the lips
    float least = 9; for (int k = 0; k < n; ++k) { const float x = float(k) / float(n - 1), hill = (x - (.28f + tongue * .5f)) / .17f; float to = x < .12f ? .35f : 1.5f; to *= 1 - .93f * std::exp(-hill * hill) * (.45f + .55f * std::min(1.f, std::fabs(tongue - .42f) * 2.2f)); if (x > .12f) to *= 1 + .9f * (tongue < .42f ? x : 1 - x); if (x > .88f) to *= std::max(0.f, 1 - mouth * 1.08f) * 1.1f; to = std::max(.006f, to); A[k] += (to - A[k]) * .05f; if (k > 3 && A[k] < least) { least = A[k]; narrow = k; } }
    for (int k = 1; k < n; ++k) K[k] = (A[k - 1] - A[k]) / (A[k - 1] + A[k]);
    const bool closed = least < .03f; if (shut && !closed) burst = .5f * effort; shut = closed; tight = least;
    const float f = hzOf(octs(0, 1)), te = V(2), up = .75f / (.28f + std::min(1.f, effort)), na = V(6), hiss = least < .34f && !closed ? (1 - least / .34f) * .5f * effort : 0, to = h->running ? effort : 0; nose.set(260 * std::exp2((.5f - V(5)) * 1.2f), 4); nose2.set(1050 * std::exp2((.5f - V(5)) * 1.2f), 5);
    float b1[N]; const float *in = au(0, b1); const float slope = Sr / f * (.1f + .1f * te); float *o = ao(0), *folds = ao(1);
    for (int i = 0; i < N; ++i) {
      amp += (to - amp) * .002f; const float d = f * (1 + jit * .02f) / Sr; ph += d; if (ph >= 1) { ph -= 1; jit += (r.bi() - jit) * (.3f + .5f * (1 - te)); fry = effort < .34f && !fry; oq = .75f - .45f * te; }
      float g = 0; if (ph < oq) { const float q = ph / oq, rise = .68f; g = q < rise ? .5f - .5f * std::cos(Pi * q / rise) : std::cos(Pi * .5f * (q - rise) / (1 - rise)); } if (fry) g *= .12f;
      const float nz = r.bi(); n1 += (nz - n1) * .5f; const float air = n1 * (.04f + .22f * (1 - te)) * (.3f + g); float s = (g - br) * slope; br = g; s = clampf(s, -1.6f, 1.6f); s = (s + air) * amp; folds[i] = s; if (in) s = in[i] * .9f + air * amp * .4f;
      nR[0] = L[0] * .78f + s; for (int k = 1; k < n; ++k) { const float w = K[k] * (R[k - 1] + L[k]); nR[k] = R[k - 1] - w; nL[k] = L[k] + w; } nL[n] = R[n - 1] * -.86f; lip = R[n - 1];
      for (int k = 0; k < n; ++k) { R[k] = nR[k] * .997f; L[k] = nL[k + 1] * .997f; }
      n2 += (nz - n2) * .2f; const float spit = (nz - n2) * (hiss * (.4f + .6f * g) + burst) * .5f; burst *= .9975f; R[std::min(n - 1, narrow + 1)] += spit; 
      float y = lip * 1.1f; if (na > 0) { const float v = R[n / 2] + L[n / 2]; y = y * (1 - na * .4f) + (nose.band(v) + nose2.band(v) * .5f) * na * .8f; } hp += (y - hp) * .02f; lo += (y - hp - lo) * .62f; o[i] = tanhish(lo * 1.6f * up);
    }
  }
};

// SEPARATOR: what holds (the same from one moment to the next), what strikes (the same from low to high), and the rest.
struct Separate final : Mod {
  static constexpr int F = 2048, M = 1024, Hop = 512, Back = 9, Steps = 16; const attic::StftPlan *P = attic::stftPlan(11); alignas(16) std::vector<float> in, z, y, re, im, mag, hold, rot, t, p, acc[3], spec[3]; std::vector<float> win; int w = 0, hist = 0, job = -1; bool want3 = false, freeze = false; float ot[3]{}; float tiltv[M]; float tiltAt = 9; int phase = 0; std::vector<float> dry;
  Separate() : in(F), z(size_t(2 * M + 4)), y(size_t(2 * M + 4)), re(M), im(M), mag(size_t(M * Back)), hold(size_t(2 * M)), t(M), p(M), win(F) { for (auto &x : acc) x.assign(size_t(F * 2), 0.f); for (auto &x : spec) x.assign(size_t(2 * M), 0.f); for (int i = 0; i < F; ++i) win[size_t(i)] = .5f - .5f * std::cos(TwoPi * float(i) / F); }
  static void sorted(float &a, float &b) { const float x = std::min(a, b), z1 = std::max(a, b); a = x; b = z1; }
  // the middle of nine, for many bins at once
  static void middle(const float *const q[9], float *o, int from, int to) {
    for (int at = from; at < to; at += 16) { const int n = std::min(16, to - at); float v[9][16]; for (int k = 0; k < 9; ++k) for (int i = 0; i < n; ++i) v[k][i] = q[k][at + i];
      static const uint8_t s[19][2] = {{1, 2}, {4, 5}, {7, 8}, {0, 1}, {3, 4}, {6, 7}, {1, 2}, {4, 5}, {7, 8}, {0, 3}, {5, 8}, {4, 7}, {3, 6}, {1, 4}, {2, 5}, {4, 7}, {4, 2}, {6, 4}, {4, 2}};
      for (auto &c : s) for (int i = 0; i < n; ++i) sorted(v[c[0]][i], v[c[1]][i]); for (int i = 0; i < n; ++i) o[at + i] = v[4][i]; }
  }
  void fft(bool back, int from, int to) { for (int k = from; k < to; ++k) { const float *a = k & 1 ? y.data() : z.data(); float *b = k & 1 ? z.data() : y.data(); if (back) attic::stftPass<true>(*P, k, a, b, 0, P->count(k)); else attic::stftPass<false>(*P, k, a, b, 0, P->count(k)); } }
  void work(int s) {   // one sixteenth of a frame
    if (s == 0) { for (int i = 0; i < F; ++i) z[size_t(i)] = in[size_t((w + i) & (F - 1))] * win[size_t(i)]; fft(false, 0, 2); }
    else if (s == 1) { fft(false, 2, 5); attic::stftSplit(*P, y.data(), 0, M / 2 + 1, [&](int k, float a, float b) { re[size_t(k)] = a; im[size_t(k)] = b; }); }
    else if (s == 2) { hist = (hist + 1) % Back; float *m = &mag[size_t(hist * M)]; for (int k = 0; k < M; ++k) m[k] = std::sqrt(re[size_t(k)] * re[size_t(k)] + im[size_t(k)] * im[size_t(k)]); m[0] = 0; const float *q[9]; for (int k = 0; k < 9; ++k) q[k] = &mag[size_t(k * M)]; middle(q, t.data(), 0, M); }
    else if (s == 3) { const float *m = &mag[size_t(hist * M)]; const float *q[9]; for (int k = 0; k < 9; ++k) q[k] = m + k - 4; middle(q, p.data(), 8, M - 8); for (int k = 0; k < 8; ++k) { p[size_t(k)] = m[k]; p[size_t(M - 1 - k)] = m[M - 1 - k]; } }
    else if (s == 4) {
      const float sh = 1 + V(3) * 3.5f, sm = V(4) > .01f ? .55f + .447f * std::sqrt(V(4)) : 0; freeze = high[1]; if (tiltAt != V(5)) { tiltAt = V(5); for (int k = 0; k < M; ++k) tiltv[k] = clampf(std::exp2(tiltAt * .55f * std::log2((float(k) + 1) / 46)), .06f, 8); }
      for (int k = 1; k < M; ++k) {
        const size_t i = size_t(k); const float a = t[i] + 1e-9f, b = p[i] + 1e-9f, x = a / b; float ma = 0, mb = 0; if (x > 1) ma = clampf((x - 1) * sh * .7f, 0, 1); else mb = clampf((1 / x - 1) * sh * .7f, 0, 1); const float mc = 1 - ma - mb, g = tiltv[k]; const float u = re[i] * g, v = im[i] * g;
        // (the tones' tail turns by a quarter hop each frame, so that a held one goes on as itself)
        float hr = hold[2 * i], hi = hold[2 * i + 1]; const int c = k & 3; if (c == 1) { const float s2 = hr; hr = -hi; hi = s2; } else if (c == 2) { hr = -hr; hi = -hi; } else if (c == 3) { const float s2 = hr; hr = hi; hi = -s2; }
        if (!freeze) { hr = hr * sm + u * ma * (1 - sm * .85f); hi = hi * sm + v * ma * (1 - sm * .85f); } hold[2 * i] = hr; hold[2 * i + 1] = hi; spec[0][2 * i] = hr; spec[0][2 * i + 1] = hi; spec[1][2 * i] = u * mb; spec[1][2 * i + 1] = v * mb; spec[2][2 * i] = u * mc; spec[2][2 * i + 1] = v * mc; }
      for (auto &q : spec) q[0] = q[1] = 0; want3 = (used & 14) != 0; const float lv[3] = {V(0) * 1.4f, V(1) * 1.4f, V(2) * 1.4f}; if (!want3) for (int k = 0; k < 2 * M; ++k) spec[0][size_t(k)] = spec[0][size_t(k)] * lv[0] + spec[1][size_t(k)] * lv[1] + spec[2][size_t(k)] * lv[2];
    } else { const int c = (s - 5) / 3, d = (s - 5) % 3; if (c > 2 || (c > 0 && !want3)) return; auto &q = spec[c];
      if (d == 0) { attic::stftJoin(*P, z.data(), 0, M / 2 + 1, [&](int k, float &a, float &b) { a = q[size_t(2 * k)]; b = q[size_t(2 * k + 1)]; }); fft(true, 0, 1); } else if (d == 1) fft(true, 1, 4); else { fft(true, 4, 5); for (int i = 0; i < F; ++i) acc[c][size_t((phase + i) & (2 * F - 1))] += y[size_t(i)] * win[size_t(i)] * (2.f / 3); } }
  }
  void run() override {
    float b[N]; const float *x = au(0, b); for (int i = 0; i < N; ++i) { in[size_t(w)] = x ? x[i] : 0; w = (w + 1) & (F - 1); } if (job >= 0 && job < Steps) work(job); if (++job >= Steps) { job = 0; }
    // (the frame begun at job 0 is laid down from one hop on, when it is ready)
    float *o[4] = {ao(0), ao(1), ao(2), ao(3)}; const float lv[3] = {V(0) * 1.4f, V(1) * 1.4f, V(2) * 1.4f};
    for (int i = 0; i < N; ++i) { float s[3]; for (int c = 0; c < 3; ++c) { float &q = acc[c][size_t(out_)]; s[c] = q; q = 0; } out_ = (out_ + 1) & (2 * F - 1); if (wide) { o[0][i] = s[0] * lv[0] + s[1] * lv[1] + s[2] * lv[2]; o[1][i] = s[0]; o[2][i] = s[1]; o[3][i] = s[2]; } else { o[0][i] = s[0]; o[1][i] = o[2][i] = o[3][i] = 0; } }
    if (job == 0) { phase = (out_ + Hop) & (2 * F - 1); wide = want3; }
  }
  int out_ = 0; bool wide = false;
};

// TRANSMISSION: the sound bends a carrier, and a receiver with a clock of its own tries to follow it.
struct Transmit final : Mod {
  float a = 0, c = 0, b = 0, z1 = 0, z2 = 0, dc = 0, dr = 0, drT = 0, hs = 0, err = 0, edgeV = 0, env = 0; bool ua = false, ub = false, lost = false;
  void run() override {
    float b1[N]; const float *x = au(0, b1); float *o = ao(0), *e = ao(1); if (r.uni() < .004f) drT = r.bi(); dr += (drT - dr) * .004f;
    const float fa = V(0) / (Sr * 4), off = V(1) + (has(1) ? cv(1) : 0) + dr * V(5) * .6f, fb = fa * std::exp2(off * .9f), grip = .25f + V(2) * 1.5f, rc = std::min(.5f, TwoPi * fa * (.05f + .35f * V(2))), k = lpCoef(std::min(V(4), V(0) * .5f)), mx = V(7), hl = V(6) * .5f; const int how = int(V(3)); float worst = 0;
    for (int i = 0; i < N; ++i) {
      const float u = x ? x[i] : 0, m = 1 + .42f * clampf(u, -1.2f, 1.2f); float got = 0; env += (std::fabs(u) - env) * .002f;
      for (int s = 0; s < 4; ++s) {
        b += fa * m; if (b >= 1) b -= 1; a += std::min(.5f, std::max(0.f, fb * (1 + .42f * c * grip * 1.6f))); if (a >= 1) a -= 1; float d;
        if (how == 0) d = (b < .5f) != (a < .5f) ? 1.f : -1.f;                                             // both or neither
        else { const bool na = a < .5f, nb = b < .5f; if (nb && !ub) edgeV = std::min(1.f, edgeV + 1); if (na && !ua) edgeV = std::max(-1.f, edgeV - 1); ua = na; ub = nb; if (how == 2) edgeV *= .9995f; d = how == 1 ? edgeV : edgeV * .5f + c * .5f; }   // who came first
        c += (clampf(d, -1, 1) - c) * rc; got += c;
      }
      got *= .25f; hs += (r.bi() - hs) * .5f; const float dd = std::fabs(got) > .85f ? 1.f : 0.f; worst += dd; err += (dd - err) * .003f; const float y = got * .8f + hs * hl * (.06f + err); z1 += (y - z1) * k; z2 += (z1 - z2) * k; dc += (z2 - dc) * .0012f; const float v = (z2 - dc) * (.25f + std::min(1.f, env * 6) * .95f); o[i] = u * (1 - mx) + v * mx * 1.1f; e[i] = clampf(got - u, -1, 1);
    }
    const bool now = err > .35f; go(2, now); lost = now; (void)worst;
  }
};
} // namespace
std::unique_ptr<Mod> makeMatter(int kind) {
  switch (kind) {
    case UkWavesets: return std::make_unique<Wavesets>(); case UkDuffing: return std::make_unique<Duffing>(); case UkFriction: return std::make_unique<Friction>(); case UkBreak: return std::make_unique<Breakpoints>();
    case UkThroat: return std::make_unique<Throat>(); case UkSeparate: return std::make_unique<Separate>(); case UkTransmit: return std::make_unique<Transmit>(); default: return nullptr;
  }
}
} // namespace uni
} // namespace amalthea
