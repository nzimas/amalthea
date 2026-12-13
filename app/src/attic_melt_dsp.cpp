// SPDX-License-Identifier: GPL-3.0-or-later
// MELT (docs/MELT.md): GRM Tools' Fusion, recreated from our own study of the plug-in (~/development/grm-dsp-research,
// ~/tools/grm_re: its own code run in an emulator gives the numbers tools/grm_check.cpp compares with).
//   memory    every channel's spectra, frame after frame, ten seconds of them (441000 samples, whatever the frame size:
//             13 frames of 131072, 6890 of 256);
//   players   up to eight, each a line across (time, frequency): its middle at DELAY and FREQUENCY, its LENGTH, its ANGLE
//             (0: the whole band at one delay; tilted: lows and highs from different times, up to a band of one pitch
//             spread over time). Bin by bin a player reads the memory at its line's delay, weighted by SMOOTH's fades at
//             its ends; FEEDBACK writes what it reads into the newest frame, for the players after it and for later
//             (a bin takes it only while its energy is under 0.8); GAIN; PAN and WIDTH place the two inputs;
//   mix       in the spectrum: the players by MIX, the input by 1 - MIX.
// One pair of channels is the plug-in in stereo. On more, unit k of the ones on plays the pair (2k, 2k + 1) mod C, from
// that pair's own memory; a pair nothing plays passes through, in time with the others.
// The two channels of a pair are kept side by side (Lre Lim Rre Rim, one vector a bin): a player reads, feeds back and
// pans them together. Its line (a delay and a weight a bin) is worked out when it changes, not every frame. Frames from
// 2048 up are computed over N / 8 samples, not at once (attic_stft.hpp).
// Memory: 23 MB in stereo, 80 MB on eight channels, allocated when the module is built.
#include "attic_stft.hpp"
#include <cstring>
namespace amalthea {
namespace attic {
namespace {
enum MeltParam { MActive, MDelay, MFreq, MLength, MAngle, MGain, MFeedback, MPan, MWidth, MSmooth, MSize, MOut, MMix };
constexpr int Units = 8, MinLog = 8, Sizes = 10, MaxN = 1 << (MinLog + Sizes - 1), Pairs = MaxChannels / 2;
constexpr int HistoryFloats = 2 * 1764000;   // a pair's memory: the plug-in's 1764000 a channel
constexpr float Through = 1.f / 1.5f;        // (the two windows, overlapped: 1.5)

struct Player {
  // the line as last worked out
  float dc = -1, fc = -1, len = -1, ang = -1, smooth = -1;
  const StftPlan *plan = nullptr;
  int frames = 0;
  double f1 = 0, f2 = 0, d1 = 0, d2 = 0;   // its two ends
  float scale = 1, off = 0;                // where a bin stands along it
  int lo = 0, hi = 0;                      // its bins, [lo, hi)
  std::vector<int16_t> delay;              // a bin's delay, in frames
  std::vector<float> weight;
  // this frame's
  float gain = 0, feedback = 0, pan = 0.5f, width = 0.5f;
  int pair = 0;
  bool fresh = true, flat = false, silent = false;   // its line to be worked out; no height; no band
};

class MeltModule final : public Module {
public:
  void prepare(double rate, int channels) override {
    fs = float(rate);
    C = std::clamp(channels, 1, MaxChannels);
    pairs = (C + 1) / 2;
    for (int i = 0; i < Sizes; ++i) plans[i] = stftPlan(MinLog + i);
    for (auto &p : player) { p = Player{}; p.delay.assign(MaxN / 2, 0); p.weight.assign(MaxN / 2, 0.f); }
    for (int p = 0; p < Pairs; ++p) {
      history[p].assign(p < pairs ? size_t(HistoryFloats) : 0, 0.f);
      sum[p].assign(p < pairs ? size_t(2 * MaxN) : 0, 0.f);
    }
    for (int c = 0; c < MaxChannels; ++c) { ringIn[c].assign(c < C ? size_t(2 * MaxN) : 0, 0.f); ringOut[c].assign(c < C ? size_t(2 * MaxN) : 0, 0.f); }
    a.assign(MaxN, 0.f); b.assign(MaxN, 0.f);
    ticks = Ticks{};
    plan = nullptr;
    entry = 0;
    arriving = true;
  }
  void block(ParamSource &P, Bus &io) override { ticks.run(io, C, [&] { tick(P); }); }

  // A share of the frame's work (FrameJob).
  enum What { WGather, WPass, WSplit, WPlain, WLine, WPlay, WJoin, WPassBack, WLay };
  void step(int what, int i, int j, int from, int to) {
    switch (what) {
      case WGather: {   // channel i's frame, windowed
        const float *r = ringIn[i].data(), *w = plan->win.data();
        for (int k = from; k < to; ++k) a[size_t(k)] = r[(start + k) & mask] * w[k];
        break;
      }
      case WPass: stftPass<false>(*plan, j, (j & 1) ? b.data() : a.data(), (j & 1) ? a.data() : b.data(), from, to); break;
      case WPassBack: stftPass<true>(*plan, j, (j & 1) ? b.data() : a.data(), (j & 1) ? a.data() : b.data(), from, to); break;
      case WSplit: {   // its spectrum, into the memory's newest frame; the dry's share of it starts the sum
        float *h = frameAt(i / 2, newest) + 2 * (i & 1), *s = sum[i / 2].data() + 2 * (i & 1);
        const float d = dry;
        stftSplit(*plan, result(), from, to, [=](int k, float re, float im) { h[4 * k] = re; h[4 * k + 1] = im; s[4 * k] = re * d; s[4 * k + 1] = im * d; });
        break;
      }
      case WPlain: {   // a channel nothing plays: the frame as it came, overlapped as the others are
        const float *r = ringIn[i].data(), *w = plan->win.data();
        for (int k = from; k < to; ++k) lay(i, k, r[(start + k) & mask] * w[k] * w[k] * Through);
        break;
      }
      case WLine: line(player[i], from, to); break;
      case WPlay: play(player[i], from, to); break;
      case WJoin: {
        const float *s = sum[i / 2].data() + 2 * (i & 1);
        stftJoin(*plan, a.data(), from, to, [=](int k, float &re, float &im) { re = s[4 * k]; im = s[4 * k + 1]; });
        break;
      }
      case WLay: {
        const float *x = result(), *w = plan->win.data();
        for (int k = from; k < to; ++k) lay(i, k, x[k] * w[k]);
        break;
      }
    }
  }

private:
  const float *result() const { return (plan->passes & 1) ? b.data() : a.data(); }
  float *frameAt(int pair, int f) { return history[pair].data() + size_t(f) * size_t(2 * plan->N); }
  // Into the output: added to the frames before, its last quarter new (and the first frame all of it: nothing is cleared).
  void lay(int c, int k, float x) {
    float &o = ringOut[c][size_t((start + k) & mask)];
    if (k < over && !first) o += x; else o = x;
  }

  void resize(int log) {
    plan = plans[log - MinLog];
    mask = 2 * plan->N - 1;
    over = plan->N - plan->N / 4;
    frames = 1764000 / plan->N;
    latency = stftLatency(plan->N);
    now = start = 0;
    newest = frames - 1;
    written = 0;
    first = true;
    job.start();
  }

  void tick(ParamSource &P) {
    const auto &def = atticKind(AkMelt);
    auto slot = [&](int p, int u = 0) { return atticSlot(def, p, u); };
    const int want = MinLog + std::clamp(int(std::lround(P.value(slot(MSize), 0))), 0, Sizes - 1);
    if (!plan) resize(want);
    const bool leaving = plan->log != want;   // (a new size starts again with nothing in it, as the plug-in: this tick fades)
    const int N = plan->N, hop = N / 4;
    for (int c = 0; c < C; ++c) std::copy(ticks.in[c], ticks.in[c] + Block, ringIn[c].data() + (now & mask));
    now += Block;
    // the frame whose last sample has come: its players as they are now, then its work over the ticks it has
    while (start + N <= now) {
      const int ticksLeft = (start + N + stftSpare(N) - now) / Block + 1;
      if (job.idle()) set(P);
      job.run(*this, ticksLeft);
      if (!job.idle()) break;
      start += hop;
      first = false;
      if (start + N > now) break;
    }
    const int64_t at = now - Block - latency;
    for (int c = 0; c < C; ++c) {
      const float *r = ringOut[c].data();
      for (int i = 0; i < Block; ++i) ticks.out[c][i] = at + i >= 0 ? r[(at + i) & mask] : 0.f;
      if (leaving) for (int i = 0; i < Block; ++i) ticks.out[c][i] *= 1.f - float(i + 1) / float(Block);
    }
    // the module's first seconds: the sound goes on untouched until its frames come out, then crosses into them (20 ms)
    if (arriving) {
      const bool ready = at >= 3 * hop;
      const float inc = ready ? 1.f / (0.02f * fs) : 0.f;
      float x = entry;
      for (int i = 0; i < Block; ++i) {
        x = std::min(1.f, x + inc);
        for (int c = 0; c < C; ++c) ticks.out[c][i] = ticks.in[c][i] + x * (ticks.out[c][i] - ticks.in[c][i]);
      }
      entry = x;
      if (x >= 1) arriving = false;
    }
    if (leaving) resize(want);
  }

  // A frame begins: its values, and the list of its work.
  void set(ParamSource &P) {
    const auto &def = atticKind(AkMelt);
    auto slot = [&](int p, int u = 0) { return atticSlot(def, p, u); };
    const int N = plan->N, half = plan->M;
    const float mix = std::clamp(P.value(slot(MMix), 0), 0.f, 1.f), out = dbToGain(P.value(slot(MOut), 0)) * mix;
    newest = (newest + 1) % frames;
    if (written < frames) ++written;
    int order[Units], on = 0;
    bool played[Pairs] = {};
    for (int u = 0; u < Units; ++u) {
      if (!P.on(slot(MActive, u), u)) continue;
      Player &p = player[u];
      p.pair = on % pairs;
      played[p.pair] = true;
      order[on++] = u;
      p.gain = dbToGain(P.value(slot(MGain, u), u)) * out;
      p.feedback = std::clamp(P.value(slot(MFeedback, u), u), 0.f, 1.f);
      p.pan = std::clamp(P.value(slot(MPan, u), u), -1.f, 1.f);
      p.width = std::clamp(P.value(slot(MWidth, u), u), 0.f, 1.f);
      const float dc = std::clamp(P.value(slot(MDelay, u), u) * 0.1f, 1e-6f, 1.f), fc = std::clamp(P.value(slot(MFreq, u), u), 0.f, 1.f);
      const float len = std::clamp(P.value(slot(MLength, u), u), 0.001f, 1.f), ang = std::clamp(P.value(slot(MAngle, u), u) / 180.f + 0.5f, 0.001f, 0.999f);
      const float smooth = std::clamp(P.value(slot(MSmooth), u), 0.f, 1.f);
      p.fresh = p.dc != dc || p.fc != fc || p.len != len || p.ang != ang || p.smooth != smooth || p.plan != plan;
      if (p.fresh) { p.dc = dc; p.fc = fc; p.len = len; p.ang = ang; p.smooth = smooth; p.plan = plan; ends(p); }
    }
    dry = (1 - mix) * 0.707f;
    job.start();
    for (int c = 0; c < C; ++c) {
      job.add(WGather, c, 0, N, 1);
      for (int t = 0; t < plan->passes; ++t) job.add(WPass, c, t, plan->count(t), 12);
      job.add(WSplit, c, 0, half / 2 + 1, 8);
      if (!played[c / 2]) job.add(WPlain, c, 0, N, 2);
    }
    for (int k = 0; k < on; ++k) {
      const Player &p = player[order[k]];
      if (p.fresh) job.add(WLine, order[k], 0, p.hi - p.lo, 16);
      job.add(WPlay, order[k], 0, p.hi - p.lo, 10);
    }
    for (int c = 0; c < C; ++c) {
      if (!played[c / 2]) continue;
      job.add(WJoin, c, 0, half / 2 + 1, 8);
      for (int t = 0; t < plan->passes; ++t) job.add(WPassBack, c, t, plan->count(t), 12);
      job.add(WLay, c, 0, N, 2);
    }
  }

  // The line's ends, in the plug-in's order and precision (its frame numbers are cut, not rounded: a hair decides).
  void ends(Player &p) {
    const float h = float(double(p.len) / 1.4142135623730951), turn = float(double(p.ang) * 3.141592653589793);
    const float s = std::sin(turn), c = std::cos(turn);
    const float f2 = h * s + p.fc, d2 = h * c + p.dc, f1 = -h * s + p.fc, d1 = -h * c + p.dc;
    p.f1 = f1; p.f2 = f2; p.d1 = d1; p.d2 = d2;
    p.frames = frames;
    const float c1 = std::clamp(f1, 0.f, 1.f), c2 = std::clamp(f2, 0.f, 1.f);
    const int half = plan->M;
    int lo = std::min(int(c1 * c1 * float(half)), half - 1), hi = std::min(int(c2 * c2 * float(half)), half - 1);
    if (lo > hi) std::swap(lo, hi);
    if (lo == hi) { if (lo > 0) --lo; else hi = 1; }
    p.lo = lo; p.hi = hi;
    const double span = p.f2 - p.f1;
    p.flat = !(span > 0);
    p.silent = c1 == c2;
    p.scale = p.flat ? 1.f : float(double(c2 - c1) / span);
    p.off = p.f1 < 0 && !p.flat ? float(p.f1 / span) : 0.f;
  }
  // Its bins [from, to), counted from its lowest: the delay (in frames, towards zero) and the weight.
  void line(Player &p, int from, int to) {
    const float *root = plan->root.data();
    const double slope = p.flat ? 0 : (p.d2 - p.d1) / (p.f2 - p.f1), H = double(p.frames), least = std::min(p.d1, p.d2);
    const float n = float(p.hi - p.lo), edge = 0.5f * p.smooth, turn = p.smooth > 0 ? 3.14159265f / p.smooth : 0.f;
    for (int k = from; k < to; ++k) {
      const double x = root[p.lo + k];
      const double d = p.flat ? least : x < p.f1 ? p.d1 : x > p.f2 ? p.d2 : (x - p.f1) * slope + p.d1;
      p.delay[size_t(k)] = int16_t(float(d) * float(H));
      float w = 1;
      if (p.silent) w = 0;
      else {
        const float at = p.scale * (float(k) / n) - p.off;
        float s, c;
        if (at < edge) { stftSinCos(at * turn, s, c); w = s; }
        else if (at > 1 - edge && p.smooth > 0) { stftSinCos((1 - at) * turn, s, c); w = s; }
      }
      p.weight[size_t(k)] = w;
    }
  }
  // The frame a delay reads. Past the memory's ends (a tilted line leaves it) the plug-in's unsigned remainder decides.
  int frameOf(int delay) const {
    if (unsigned(delay) < unsigned(frames)) { const int f = newest - delay; return f < 0 ? f + frames : f; }
    return int(uint64_t(int64_t((newest + 1) % frames) + frames - 1 - delay) % uint64_t(frames));
  }
  void play(const Player &p, int from, int to) {
    const size_t stride = size_t(2 * plan->N);
    const float *base = history[p.pair].data();
    float *fresh = frameAt(p.pair, newest) + 4 * p.lo, *out = sum[p.pair].data() + 4 * p.lo;
    const int16_t *delay = p.delay.data();
    const float *weight = p.weight.data();
    const float fb = p.feedback;
    const bool feeds = fb > 0.01f, mono = 2 * p.pair + 1 >= C;
    // the two inputs on the two outputs: the left's place PAN - WIDTH, the right's PAN + WIDTH
    float ll = p.gain, lr = 0, rl = 0, rr = 0;
    if (!mono) {
      const float a1 = 0.5f * (std::clamp(p.pan - p.width, -1.f, 1.f) + 1), a2 = 0.5f * (std::clamp(p.pan + p.width, -1.f, 1.f) + 1), g = p.gain / 1.414f;
      ll = (1 - a1) * g; lr = a1 * g; rl = (1 - a2) * g; rr = a2 * g;
    }
    int had = -100000, f = 0;
    for (int k = from; k < to; ++k) {
      if (delay[k] != had) {
        had = delay[k]; f = frameOf(had);
#if defined(__GNUC__)
        if (k + 8 < to) __builtin_prefetch(base + size_t(frameOf(delay[k + 8])) * stride + 4 * (p.lo + k + 8));
#endif
      }
      if (f >= written) continue;   // (a frame not heard yet: silence)
      const float *h = base + size_t(f) * stride + 4 * (p.lo + k);
      const float w = weight[k], a0 = h[0] * w, a1 = h[1] * w, b0 = h[2] * w, b1 = h[3] * w;
      if (feeds) {
        float *q = fresh + 4 * k;
        if (q[0] * q[0] + q[1] * q[1] < 0.8f) { q[0] += fb * a0; q[1] += fb * a1; }
        if (q[2] * q[2] + q[3] * q[3] < 0.8f) { q[2] += fb * b0; q[3] += fb * b1; }
      }
      float *o = out + 4 * k;
      o[0] += a0 * ll + b0 * rl; o[1] += a1 * ll + b1 * rl;
      o[2] += a0 * lr + b0 * rr; o[3] += a1 * lr + b1 * rr;
    }
  }

  float fs = 44100;
  int C = 2, pairs = 1;
  const StftPlan *plans[Sizes] = {}, *plan = nullptr;
  Player player[Units];
  std::vector<float> history[Pairs], sum[Pairs], ringIn[MaxChannels], ringOut[MaxChannels], a, b;
  Ticks ticks;
  FrameJob job;
  int mask = 0, over = 0, frames = 1, latency = 0, newest = 0, written = 0;
  int64_t now = 0, start = 0;   // samples since the size was chosen; where the next frame begins
  bool first = true, arriving = true;
  float dry = 0, entry = 0;
};
} // namespace
std::unique_ptr<Module> makeMelt() { return std::make_unique<MeltModule>(); }
} // namespace attic
} // namespace amalthea
