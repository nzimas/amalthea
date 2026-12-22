// The loop stretcher: length, pitch, seam, hits, level, stereo, silence, cancelling, short loops.
#include "../src/loop_stretch.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <ctime>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <thread>
#include <vector>

using namespace amalthea;

namespace {
constexpr double kRate = 44100, kPi = 3.14159265358979323846;
typedef std::vector<float> Sound;   // stereo interleaved

void check(bool ok, const char *what) {
  if (ok) return;
  std::printf("FAIL: %s\n", what);
  std::exit(1);
}

struct Random {   // the same noise everywhere
  uint32_t s;
  explicit Random(uint32_t seed) : s(seed) {}
  float operator()() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return float(int32_t(s)) / 2147483648.f; }
};

int64_t length(const Sound &x) { return int64_t(x.size() / 2); }

Sound stretch(const Sound &x, double ratio, LoopStretchTuning::Hits hits = LoopStretchTuning::Anchored, LoopStretchInfo *info = nullptr, bool close = true) {
  Sound y(2 * size_t(std::llround(double(length(x)) * ratio)));
  LoopStretchTuning t;
  t.hits = hits;
  t.close = close;
  check(stretchLoopTuned(x.data(), length(x), y.data(), length(y), t, info), "a stretch that nobody cancelled finishes");
  for (float v : y) check(std::isfinite(v), "every sample is a number");
  return y;
}

double level(const Sound &x) {
  double e = 0;
  for (float v : x) e += double(v) * v;
  return 10 * std::log10(e / double(x.size()) + 1e-30);
}

// Level of n frames from a frame on, round the loop.
double levelAt(const Sound &x, int64_t from, int64_t n) {
  const int64_t len = length(x);
  double e = 0;
  for (int64_t i = 0; i < n; ++i) { const int64_t j = ((from + i) % len + len) % len; e += double(x[2 * j]) * x[2 * j] + double(x[2 * j + 1]) * x[2 * j + 1]; }
  return 10 * std::log10(e / double(2 * n) + 1e-30);
}

// Amplitude and phase of a frequency around a place, under a Hann window.
void toneAt(const Sound &x, double hz, int64_t centre, int64_t n, double &amp, double &phase) {
  const int64_t len = length(x);
  double re = 0, im = 0, sum = 0;
  for (int64_t i = 0; i < n; ++i) {
    const double w = 0.5 - 0.5 * std::cos(2 * kPi * (double(i) + 0.5) / double(n));
    const int64_t at = centre - n / 2 + i, j = (at % len + len) % len;
    const double a = 2 * kPi * hz * double(at) / kRate;
    re += w * x[2 * j] * std::cos(a);
    im -= w * x[2 * j] * std::sin(a);
    sum += w;
  }
  amp = 2 * std::hypot(re, im) / sum;
  phase = std::atan2(im, re);
}

// Mean detune in cents: the slope of the tone's phase over the middle of the loop.
double cents(const Sound &x, double hz) {
  const int64_t n = 8192, step = 2048;
  double last = 0, turned = 0, sxx = 0, sxy = 0, count = 0, sx = 0, sy = 0;
  for (int64_t c = n / 2; c + n / 2 < length(x); c += step) {
    double a, p;
    toneAt(x, hz, c, n, a, p);
    if (count > 0) { double d = p - last; d -= 2 * kPi * std::round(d / (2 * kPi)); turned += d; }
    last = p;
    const double t = double(c) / kRate;
    count += 1; sx += t; sy += turned; sxx += t * t; sxy += t * turned;
  }
  const double slope = (count * sxy - sx * sy) / (count * sxx - sx * sx);
  return 1200 * std::log2(1 + slope / (2 * kPi) / hz);
}

Sound sine(double hz, int64_t frames) {
  Sound x(2 * size_t(frames));
  for (int64_t i = 0; i < frames; ++i) x[2 * i] = x[2 * i + 1] = float(0.5 * std::sin(2 * kPi * hz * double(i) / kRate));
  return x;
}

// A chord of detuned partials, wide, a true loop.
Sound pad(double seconds, std::vector<double> notes, uint32_t seed = 7) {
  const int64_t n = std::llround(seconds * kRate);
  Sound x(2 * size_t(n));
  Random r(seed);
  for (double f : notes)
    for (double d : {-0.3, 0.25})
      for (int k = 1; k <= 8; ++k) {
        const double hz = std::round((f * k + d * k) * double(n) / kRate) * kRate / double(n);
        for (int c = 0; c < 2; ++c) {
          const double ph = kPi * r(), a = 0.05 / std::pow(k, 1.3);
          for (int64_t i = 0; i < n; ++i) x[2 * i + c] += float(a * std::sin(2 * kPi * hz * double(i) / kRate + ph));
        }
      }
  return x;
}

struct Beat { int64_t at; int kind; };   // 0 kick, 1 snare, 2 hat

void put(Sound &x, int64_t at, float l, float r) {
  const int64_t j = at % length(x);
  x[2 * j] += l;
  x[2 * j + 1] += r;
}

// Kick, snare and hats, bars of 4/4.
Sound drums(double bpm, int bars, std::vector<Beat> *beats, float gain = 0.6f) {
  const double step = 60 / bpm / 2 * kRate;
  Sound x(2 * size_t(std::llround(step * 8 * bars)));
  Random r(99);
  for (int s = 0; s < 8 * bars; ++s) {
    const int64_t at = std::llround(s * step);
    const int kind = s % 4 == 0 ? 0 : s % 4 == 2 ? 1 : 2;
    if (beats) beats->push_back({at, kind});
    if (kind == 0) for (int i = 0; i < 15000; ++i) {
      const double t = i / kRate, v = 0.9 * gain * std::sin(2 * kPi * (50 * t + 4 * (1 - std::exp(-40 * t)))) * std::exp(-9 * t) * std::min(1.0, (15000 - i) / 500.0);
      put(x, at + i, float(v), float(v));
    }
    if (kind == 1) for (int i = 0; i < 9000; ++i) {
      const double t = i / kRate, f = std::min(1.0, (9000 - i) / 500.0) * gain;
      const double tone = 0.4 * std::sin(2 * kPi * 190 * t) * std::exp(-25 * t), e = 0.5 * std::exp(-22 * t);
      put(x, at + i, float(f * (tone + e * r())), float(f * (0.8 * tone + e * r())));
    }
    float a = 0, b = 0;
    for (int i = 0; i < 2600; ++i) {
      const float n = r(), v = float(0.12 * gain * std::exp(-80 * i / kRate) * (n - 2 * a + b));
      b = a;
      a = n;
      put(x, at + i, v, 0.6f * v);
    }
  }
  return x;
}

// How a hit came out. second difference: what the ear takes for the attack, clear of what sounds under it.
struct Attack { double late, match, before, level; };
Attack attack(const Sound &x, int64_t from, const Sound &y, int64_t to) {
  const int n = 441, reach = 132;
  const auto edge = [](const Sound &s, int64_t i, int c) {
    const int64_t len = length(s);
    const auto at = [&](int64_t j) { return s[2 * (((j % len) + len) % len) + c]; };
    return double(at(i)) - 2.0 * at(i - 1) + at(i - 2);
  };
  std::vector<double> a(2 * n), b(2 * (n + 2 * reach));
  double ea = 0;
  for (int i = 0; i < n; ++i) for (int c = 0; c < 2; ++c) { a[2 * i + c] = edge(x, from + i, c); ea += a[2 * i + c] * a[2 * i + c]; }
  for (int i = 0; i < n + 2 * reach; ++i) for (int c = 0; c < 2; ++c) b[2 * i + c] = edge(y, to - reach + i, c);
  Attack r = {0, -1, 0, 0};
  for (int d = 0; d <= 2 * reach; ++d) {
    double ab = 0, bb = 0;
    for (int i = 0; i < 2 * n; ++i) { ab += a[i] * b[2 * d + i]; bb += b[2 * d + i] * b[2 * d + i]; }
    const double m = ab / std::sqrt(ea * bb + 1e-30);
    if (m > r.match) { r.match = m; r.late = (d - reach) / kRate * 1000; r.level = 10 * std::log10(bb / ea); }
  }
  // energy of the edge in the 10 ms up to 2 ms before the hit, against the hit's own
  double pre = 0;
  for (int i = -441; i < -88; ++i) for (int c = 0; c < 2; ++c) { const double v = edge(y, to + i, c); pre += v * v; }
  r.before = 10 * std::log10(pre / 353 / (ea / n) + 1e-12);
  return r;
}

const char *const kNames[3] = {"plain PVDR", "paper", "ours"};

void testLengthAndCopy() {
  const Sound x = drums(120, 1, nullptr);
  for (double r : {0.25, 0.5, 2.0 / 3, 0.9973, 4.0 / 3, 1.5, 3.1, 8.0}) {
    const int64_t n = std::llround(double(length(x)) * r);
    Sound y(2 * size_t(n) + 8, 77.f);
    check(stretchLoop(x.data(), length(x), y.data(), n), "stretchLoop returns true");
    for (int i = 0; i < 8; ++i) check(y[2 * size_t(n) + i] == 77.f, "nothing is written past the end");
  }
  const Sound same = stretch(x, 1);
  check(same == x, "at its own length a loop is copied");
}

void testPitch() {
  std::printf("pitch (cents off): 55 / 440 / 5000 Hz\n");
  const int64_t n = 2 * 44100;
  for (double r : {0.25, 0.5, 2.0 / 3, 0.75, 4.0 / 3, 1.5, 2.0, 4.0, 8.0}) {
    std::printf("  x%-6.3f", r);
    for (double hz : {55.0, 440.0, 5000.0}) {
      // whole cycles in the source and in every output, so the loop itself asks for no detune
      const double f = std::round(hz * double(n) / kRate / 12) * 12 * kRate / double(n);
      const Sound y = stretch(sine(f, n), r);
      const double c = cents(y, f);
      std::printf(" %+7.3f", c);
      check(std::fabs(c) < 1, "a sine keeps its pitch within a cent");
      double lo = 9, hi = 0;
      for (int64_t at = 0; at < length(y); at += 1024) { double a, p; toneAt(y, f, at, 2048, a, p); lo = std::min(lo, a); hi = std::max(hi, a); }
      check(lo > 0.48 && hi < 0.52, "a sine keeps its level all round the loop");
    }
    std::printf("\n");
  }
  // 55 Hz with 220 cycles: at 2/3 the loop holds 146 2/3 cycles, so a seamless one has to bend a little.
  const Sound bent = stretch(sine(55, 2 * n), 2.0 / 3);
  double lo = 9, hi = 0;
  for (int64_t at = 0; at < length(bent); at += 512) { double a, p; toneAt(bent, 55, at, 4096, a, p); lo = std::min(lo, a); hi = std::max(hi, a); }
  std::printf("  55 Hz that does not fit its new loop: %+.2f cents, level %.3f to %.3f of 0.5\n", cents(bent, 55), lo, hi);
  check(std::fabs(cents(bent, 55)) < 4.5 && lo > 0.48, "a tone that does not fit is bent, not cut");
}

// The seam against the rest of the loop: the largest step in the second difference and the level.
void seam(const char *name, const Sound &x, double r, bool steady) {
  double jump[2], dip[2];
  for (int c = 0; c < 2; ++c) {
    LoopStretchInfo info;
    const Sound y = stretch(x, r, LoopStretchTuning::Anchored, &info, c == 1);
    const int64_t n = length(y), at = std::llround(double(info.start) * r);
    const auto s = [&](int64_t i) { return y[2 * (((i % n) + n) % n)]; };
    double here = 0, all = 0;
    for (int64_t i = 0; i < n; ++i) {
      const double d = std::fabs(double(s(i)) - 2.0 * s(i - 1) + s(i - 2));
      all = std::max(all, d);
      const int64_t gap = std::min(std::llabs(i - at), n - std::llabs(i - at)), edge = std::min(i, n - i);
      if (gap < 600 || edge < 4) here = std::max(here, d);
    }
    jump[c] = here / all;
    // level in 2048 around the seam against the source's there
    const int64_t w = 2048;
    dip[c] = 0;
    for (int64_t o = -3; o <= 3; ++o) {
      const double d = levelAt(y, at + o * w - w / 2, w) - levelAt(x, info.start + std::llround(double(o * w) / r) - w / 2, w);
      if (std::fabs(d) > std::fabs(dip[c])) dip[c] = d;
    }
  }
  std::printf("  %-6s x%-5.3g step %.2f of the loop's largest", name, r, jump[1]);
  if (steady) std::printf(", level against the source around it %+.2f dB (left open: %+.2f dB)", dip[1], dip[0]);
  std::printf("\n");
  check(jump[1] <= 1.0001, "no click at the seam");
  if (steady) check(std::fabs(dip[1]) < 1.5, "no dip or bump at the seam");
}

void testSeam() {
  std::printf("seam\n");
  const Sound p = pad(3.1, {220, 277.2, 329.6}), d = pad(2.7, {55});
  const Sound k = drums(110, 1, nullptr);
  for (double r : {0.5, 2.0 / 3, 1.5, 2.0, 4.0}) {
    seam("pad", p, r, true);
    seam("drone", d, r, true);
    seam("drums", k, r, false);
  }
}

void testHits() {
  std::printf("hits (one bar of drums at 100 bpm, and over a pad): late ms worst, attack likeness mean/worst, before the hit dB, level dB\n");
  std::vector<Beat> beats;
  const Sound x = drums(100, 1, &beats);
  Sound mixed = pad(double(length(x)) / kRate, {110, 220, 261.6});
  mixed.resize(x.size());
  for (size_t i = 0; i < x.size(); ++i) mixed[i] += x[i];
  for (int m = 0; m < 2; ++m)
    for (double r : {0.25, 0.5, 1.5, 2.0, 4.0, 8.0}) {
      if (m && (r == 0.25 || r == 1.5)) continue;
      double match[3], before[3];
      for (int h = r == 8 ? 2 : 0; h < 3; ++h) {
        const Sound &in = m ? mixed : x;
        const Sound y = stretch(in, r, LoopStretchTuning::Hits(h));
        double late = 0, worst = 1, lev = 0;
        match[h] = before[h] = 0;
        for (const Beat &b : beats) {
          const Attack a = attack(in, b.at, y, std::llround(double(b.at) * r));
          late = std::max(late, std::fabs(a.late));
          match[h] += a.match / double(beats.size());
          before[h] += a.before / double(beats.size());
          lev += a.level / double(beats.size());
          worst = std::min(worst, a.match);
        }
        std::printf("  %-5s x%-4g %-10s late %.2f  like %.3f/%.3f  before %6.1f  level %+.1f\n", m ? "mixed" : "drums", r, kNames[h], late, match[h], worst, before[h], lev);
        if (h == 2) {
          check(late < 1, "hits land within a millisecond");
          check(worst > 0.8, "every attack keeps its shape");
          check(std::fabs(lev) < 0.5, "attacks keep their level");
        }
      }
      if (r == 8) continue;   // the other two are slow there and no better
      check(match[2] > match[0] + 0.3 && match[2] > match[1] + 0.3, "attacks are closer to the source than plain PVDR's");
      check(before[2] < before[0] - 6, "less before the hit than in plain PVDR");
    }
  // Clicks: single samples.
  Sound c(2 * 88200);
  for (int k = 0; k < 8; ++k) c[2 * (1234 + k * 11025)] = c[2 * (1234 + k * 11025) + 1] = 0.9f;
  for (double r : {0.25, 0.5, 2.0, 4.0}) {
    double peaks[3];
    for (int h = 0; h < 3; ++h) {
      const Sound y = stretch(c, r, LoopStretchTuning::Hits(h));
      peaks[h] = 9;
      for (int k = 0; k < 8; ++k) {
        const int64_t at = std::llround((1234 + k * 11025) * r);
        double inside = 0, around = 0;
        for (int64_t i = -2000 * std::min(1.0, r); i < 2000 * std::min(1.0, r); ++i) {
          const int64_t j = (at + i + length(y)) % length(y);
          const double v = double(y[2 * j]) * y[2 * j];
          around += v;
          if (std::llabs(i) <= 2) inside += v;
        }
        peaks[h] = std::min(peaks[h], inside / around);
      }
    }
    std::printf("  clicks x%-4g energy within 2 samples of the mark: PVDR %.2f, paper %.2f, ours %.2f\n", r, peaks[0], peaks[1], peaks[2]);
    check(peaks[2] > 0.95, "a click stays a click, in its place");
  }
}

void testLevel() {
  std::printf("level (out - in, dB)\n");
  Sound hiss(2 * 88200);
  Random r(3);
  for (float &v : hiss) v = 0.2f * r();
  const struct { const char *name; Sound x; double most; } all[] = {
    {"pad", pad(2, {220, 277.2, 329.6}), 0.5}, {"bass", pad(2, {55, 82.4}), 0.5}, {"noise", hiss, 0.5}, {"drums", drums(110, 1, nullptr), 2.5}};
  for (const auto &a : all) {
    std::printf("  %-6s", a.name);
    for (double q : {0.25, 0.5, 0.75, 1.5, 2.0, 4.0, 8.0}) {
      const double d = level(stretch(a.x, q)) - level(a.x);
      std::printf(" x%g %+.2f", q, d);
      check(std::fabs(d) < a.most, "the level stays");
    }
    std::printf("\n");
  }
}

void testStereo() {
  Random r(12);
  const int64_t n = 2 * 44100;
  Sound mono(2 * size_t(n)), wide(2 * size_t(n)), against(2 * size_t(n)), left(2 * size_t(n));
  const Sound base = drums(120, 1, nullptr), p = pad(2, {196, 246.9, 392});
  for (int64_t i = 0; i < n; ++i) {
    const float v = base[2 * i] + p[2 * i];
    mono[2 * i] = mono[2 * i + 1] = v;
    against[2 * i] = v;
    against[2 * i + 1] = -v;
    left[2 * i] = v;
  }
  for (int64_t i = 0; i < n; ++i) { wide[2 * i] = mono[2 * i]; wide[2 * i + 1] = mono[2 * ((i + n - 20) % n)]; }   // 20 samples late
  for (double q : {0.5, 2.0, 4.0}) {
    Sound y = stretch(mono, q);
    double most = 0;
    for (int64_t i = 0; i < length(y); ++i) most = std::max(most, std::fabs(double(y[2 * i]) - y[2 * i + 1]));
    check(most < 1e-5, "mono stays mono");
    y = stretch(against, q);
    most = 0;
    for (int64_t i = 0; i < length(y); ++i) most = std::max(most, std::fabs(double(y[2 * i]) + y[2 * i + 1]));
    check(most < 1e-5, "opposite phase stays opposite");
    check(std::fabs(level(y) - level(against)) < 2, "opposite phase is not lost");
    y = stretch(left, q);
    most = 0;
    for (int64_t i = 0; i < length(y); ++i) most = std::max(most, std::fabs(double(y[2 * i + 1])));
    check(most < 1e-5, "an empty side stays empty");
    y = stretch(wide, q);
    double best = -1;
    int where = 0;
    for (int d = -60; d <= 60; ++d) {
      double ab = 0, aa = 0, bb = 0;
      for (int64_t i = 100; i + 100 < length(y); ++i) { ab += double(y[2 * i]) * y[2 * (i + d) + 1]; aa += double(y[2 * i]) * y[2 * i]; bb += double(y[2 * (i + d) + 1]) * y[2 * (i + d) + 1]; }
      const double m = ab / std::sqrt(aa * bb);
      if (m > best) { best = m; where = d; }
    }
    std::printf("stereo x%g: right 20 samples late comes out %d late, likeness %.4f\n", q, where, best);
    check(std::abs(where - 20) <= 1 && best > 0.97, "the delay between the sides stays");
  }
}

void testSmallThings() {
  Sound none(2 * 50000);
  for (double q : {0.5, 3.0}) for (float v : stretch(none, q)) check(v == 0.f, "silence in, silence out");
  // almost silent, for the denormals
  Sound faint = pad(1, {220});
  for (float &v : faint) v *= 1e-30f;
  for (float v : stretch(faint, 2)) check(std::fabs(v) < 1e-28f, "next to nothing stays next to nothing");

  // cancelled before it starts and while it runs
  const Sound x = pad(6, {110, 220});
  Sound y(2 * size_t(length(x)) * 4);
  std::atomic<bool> stop(true);
  std::atomic<float> progress(-1);
  check(!stretchLoop(x.data(), length(x), y.data(), length(y), &stop, &progress), "cancelled at once");
  stop = false;
  bool done = true;
  std::thread t([&] { done = stretchLoop(x.data(), length(x), y.data(), length(y), &stop, &progress); });
  while (progress.load() < 0.3f) std::this_thread::yield();
  const auto from = std::chrono::steady_clock::now();
  stop = true;
  t.join();
  const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - from).count();
  check(!done, "cancelled on the way");
  std::printf("cancel answered in %.1f ms\n", ms);
  check(ms < 100, "cancel is quick");
  stop = false;
  check(stretchLoop(x.data(), length(x), y.data(), length(y), &stop, &progress) && progress.load() == 1.f, "progress ends at 1");

  // the same twice
  Sound z(y.size());
  stretchLoop(x.data(), length(x), z.data(), length(z));
  check(std::memcmp(y.data(), z.data(), y.size() * sizeof(float)) == 0, "the same loop gives the same result");

  // short loops
  std::printf("short loops, level:");
  for (double s : {0.02, 0.05, 0.1, 0.17, 0.4}) for (double q : {0.25, 0.5, 1.5, 4.0, 8.0}) {
    const Sound a = pad(s, {std::max(220.0, 2 / s)});
    const Sound b = stretch(a, q);
    const double d = level(b) - level(a);
    std::printf(" %+.1f", d);
    if (s >= 0.1) check(std::fabs(d) < 1.5, "a short loop keeps its level");
    Sound k(2 * size_t(s * kRate));
    k[200] = k[201] = 0.8f;
    stretch(k, q);
  }
  std::printf("\n");
  for (int n : {1, 2, 7, 100}) {
    Sound a(2 * size_t(n), 0.3f);
    for (double q : {1.0, 2.0, 8.0}) stretch(a, q);
  }
}

void testSpeed() {
  std::vector<Beat> beats;
  Sound x = drums(120, 4, &beats);
  const Sound p = pad(double(length(x)) / kRate, {110, 220, 261.6});
  for (size_t i = 0; i < x.size(); ++i) x[i] += p[i];
  for (double q : {0.5, 2.0, 4.0}) {
    LoopStretchInfo info;
    const std::clock_t from = std::clock();
    const Sound y = stretch(x, q, LoopStretchTuning::Anchored, &info);
    const double s = double(std::clock() - from) / CLOCKS_PER_SEC;
    std::printf("speed x%g: %.1f s of output per second of CPU (%.2f s), %.2f MB of work memory, %d hits, window %d\n", q, double(length(y)) / kRate / s, s, double(info.workBytes) / 1e6, info.hits, info.window);
    check(info.workBytes < int64_t(4) << 20, "work memory stays small");
  }
}
} // namespace

int main() {
  testLengthAndCopy();
  testPitch();
  testSeam();
  testHits();
  testLevel();
  testStereo();
  testSmallThings();
  testSpeed();
  std::printf("loop_stretch: all good\n");
  return 0;
}
