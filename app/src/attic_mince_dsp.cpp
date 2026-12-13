// SPDX-License-Identifier: GPL-3.0-or-later
// MINCE (docs/MINCE.md): GRM Tools' Grinder, recreated from our own study of the plug-in (~/development/grm-dsp-research,
// ~/tools/grm_re: its own code run in an emulator gives the numbers tools/grm_check.cpp compares with).
// A phase vocoder whose two halves are held separately. Each frame (4 to 8192 samples, hop a quarter) is taken apart into
// every bin's AMPLITUDE and FREQUENCY; each of the two follows the sound through its own one-pole:
//   held = now (1 - w) + held w,   w = (0.5 - 0.5 cos(pi x)) ^ (0.0918 ln N - 0.0273)
// x, the control: 0 follows at once (the sound resynthesised), 1 holds for ever (one spectrum, one set of pitches), and
// each of the two may be frozen while the other goes on: one sound's pitches under another's movement. SAMPLE takes in a
// new spectrum while it is on. With both at 0 the phases are the sound's own.
// The AUX: another sound (one from the card, or the channel NEXT to it) taken apart the same way; DEPTH how much of it,
// BALANCE whether it gives its pitches (0) or its amplitudes (1).
// What makes its long frames rough is kept: each bin's phase is summed in single precision and brought back into one turn
// only once every N / 2 frames, so at 8192 the high bins lose their exact place between two of those.
// One unit in stereo is the plug-in. Unit k of the ones on (up to four) takes the pair (2k, 2k + 1) mod C; units sharing
// a pair are summed (1 / sqrt of how many) over its dry, which the first of them carries. A pair nothing plays is untouched.
#include "attic_stft.hpp"
#include <cstring>
namespace amalthea {
namespace attic {
namespace {
enum MinceParam { NActive, NAmp, NFreq, NSize, NSample, NGain, NAux, NNext, NBalance, NDepth, NAuxGain, NOn, NLoop, NBegin, NEnd, NAgain, NMix };
constexpr int Units = 4, MinLog = 2, Sizes = 12, MaxN = 1 << (MinLog + Sizes - 1), MaxBins = MaxN / 2, RingSize = 2 * MaxN;

struct Lane {   // one channel of a unit
  float in[RingSize] = {}, aux[RingSize] = {}, out[RingSize] = {};
  float seen[MaxBins] = {}, auxSeen[MaxBins] = {};        // the phases of the frame before
  float amp[MaxBins] = {}, freq[MaxBins] = {}, phase[MaxBins] = {};   // held
  void clear() {
    std::fill(std::begin(seen), std::end(seen), 0.f); std::fill(std::begin(auxSeen), std::end(auxSeen), 0.f);
    std::fill(std::begin(amp), std::end(amp), 0.f); std::fill(std::begin(freq), std::end(freq), 0.f); std::fill(std::begin(phase), std::end(phase), 0.f);
    std::fill(std::begin(aux), std::end(aux), 0.f);
  }
};

struct Unit {
  const StftPlan *plan = nullptr;
  Lane lane[2];
  float a[MaxN] = {}, b[MaxN] = {}, spec[MaxN] = {};      // the transform's two buffers; the bins
  float na[MaxBins] = {}, nf[MaxBins] = {};               // this frame's amplitudes and frequencies
  FrameJob job;
  int64_t now = 0, start = 0;
  int latency = Block, over = 0, turn = 0;
  bool first = true, primed = false, take = true, live = false, arriving = true;
  int rank = 0;
  float level = 0;                   // its place in its pair's sum, as it goes in and out
  // the controls, and what they give at this size
  float cAmp = -1, cFreq = -1;
  int cLog = -1;
  float kAmp = 0, kFreq = 0;
  // this frame's
  float wAmp = 0, wFreq = 0, wet = 1, dry = 0, depth = 0, balance = 0, auxGain = 0;
  bool withAux = false, follow = false;

  void resize(const StftPlan *p) {
    plan = p;
    over = p->N - p->N / 4;
    latency = stftLatency(p->N);
    now = start = 0;
    turn = 0;
    first = true; primed = false;
    take = true;                     // (a held control would hold silence: the first frames, a tick of them, are let in, as the plug-in does)
    for (auto &l : lane) l.clear();
    job.start();
  }
  const float *result() const { return (plan->passes & 1) ? b : a; }

  enum What { WGather, WPass, WSplit, WLook, WLookAux, WHold, WJoin, WPassBack, WLay };
  void step(int what, int c, int t, int from, int to) {
    Lane &l = lane[c];
    const int mask = RingSize - 1;
    switch (what) {
      case WGather: {
        const float *r = t ? l.aux : l.in, *w = plan->win.data();
        for (int k = from; k < to; ++k) a[k] = r[(start + k) & mask] * w[k];
        break;
      }
      case WPass: stftPass<false>(*plan, t, (t & 1) ? b : a, (t & 1) ? a : b, from, to); break;
      case WPassBack: stftPass<true>(*plan, t, (t & 1) ? b : a, (t & 1) ? a : b, from, to); break;
      case WSplit: stftSplit(*plan, result(), from, to, [this](int k, float re, float im) { spec[2 * k] = re; spec[2 * k + 1] = im; }); break;
      case WLook:
        for (int k = from; k < to; ++k) look(k, l.seen, na[k], nf[k]);
        break;
      case WLookAux:
        for (int k = from; k < to; ++k) {   // the aux's frame blended in: to the amplitudes by BALANCE, to the frequencies by the rest
          float xa, xf;
          look(k, l.auxSeen, xa, xf);
          na[k] = na[k] * (1 - balance) + ((1 - depth) * na[k] + depth * xa * auxGain) * balance;
          nf[k] = ((1 - depth) * nf[k] + depth * xf) * (1 - balance) + nf[k] * balance;
        }
        break;
      case WHold: {
        const float ta = 1 - wAmp, tf = 1 - wFreq;
        const bool own = follow || !primed;   // (the phases taken from the sound: its first frame, and while both controls are at 0)
        for (int k = from; k < to; ++k) {
          const float A = na[k] * ta + l.amp[k] * wAmp, F = nf[k] * tf + l.freq[k] * wFreq;
          l.amp[k] = A; l.freq[k] = F;
          const float ph = own ? l.seen[k] : l.phase[k] + F * 1.57079633f;   // (frequencies counted in bins: a quarter turn a hop each)
          l.phase[k] = ph;
          float s, co;
          stftSinCos(ph, s, co);
          const float m = A * 0.70710678f;
          spec[2 * k] = m * co; spec[2 * k + 1] = m * s;
        }
        if (turn >= from && turn < to) l.phase[turn] = std::fmod(l.phase[turn], 6.28318531f);   // (one bin a frame)
        break;
      }
      case WJoin: stftJoin(*plan, a, from, to, [this](int k, float &re, float &im) { re = spec[2 * k]; im = spec[2 * k + 1]; }); break;
      case WLay: {
        const float *x = result(), *w = plan->win.data();
        for (int k = from; k < to; ++k) {
          const size_t p = size_t((start + k) & mask);
          const float y = x[k] * w[k] * wet + l.in[p] * dry;
          if (k < over && !first) l.out[p] += y; else l.out[p] = y;
        }
        break;
      }
    }
  }
  // A bin's amplitude and true frequency (in bins): how far its phase went past the quarter turns its place gives it.
  void look(int k, float *seen, float &amp, float &freq) const {
    const float re = spec[2 * k], im = spec[2 * k + 1];
    amp = std::sqrt(re * re + im * im);
    float d = 0;
    if (amp >= 1e-9f) { const float ph = stftAtan2(im, re); d = ph - seen[k]; seen[k] = ph; }
    const float x = (d - 1.57079633f * float(k)) / 3.1415927f;   // (divided, as the plug-in: in silence every fourth bin falls on a half turn, and the rounding decides its side)
    int n = int(x);
    n += n >= 0 ? (n & 1) : -(n & 1);
    freq = (x - float(n)) * 2.f + float(k);
  }
  void list(int lanes) {
    const int N = plan->N, half = plan->M;
    job.start();
    auto there = [&](int c, int aux) {
      job.add(WGather, c, aux, N, 1);
      for (int t = 0; t < plan->passes; ++t) job.add(WPass, c, t, plan->count(t), 12);
      job.add(WSplit, c, 0, half / 2 + 1, 8);
    };
    for (int c = 0; c < lanes; ++c) {
      there(c, 0); job.add(WLook, c, 0, half, 20);
      if (withAux) { there(c, 1); job.add(WLookAux, c, 0, half, 26); }
      job.add(WHold, c, 0, half, 24);
      job.add(WJoin, c, 0, half / 2 + 1, 8);
      for (int t = 0; t < plan->passes; ++t) job.add(WPassBack, c, t, plan->count(t), 12);
      job.add(WLay, c, 0, N, 3);
    }
  }
  // The shortest frames: the same steps, run through at once (a frame a sample at 4).
  void whole(int lanes) {
    const int N = plan->N, half = plan->M;
    for (int c = 0; c < lanes; ++c) {
      step(WGather, c, 0, 0, N);
      for (int t = 0; t < plan->passes; ++t) step(WPass, c, t, 0, plan->count(t));
      step(WSplit, c, 0, 0, half / 2 + 1);
      step(WLook, c, 0, 0, half);
      if (withAux) {
        step(WGather, c, 1, 0, N);
        for (int t = 0; t < plan->passes; ++t) step(WPass, c, t, 0, plan->count(t));
        step(WSplit, c, 0, 0, half / 2 + 1);
        step(WLookAux, c, 0, 0, half);
      }
      step(WHold, c, 0, 0, half);
      step(WJoin, c, 0, 0, half / 2 + 1);
      for (int t = 0; t < plan->passes; ++t) step(WPassBack, c, t, 0, plan->count(t));
      step(WLay, c, 0, 0, N);
    }
  }
  void finish() {
    primed = true;
    first = false;
    if (++turn >= plan->M) turn = 0;
    start += plan->N / 4;
  }
};

class MinceModule final : public Module {
public:
  void prepare(double rate, int channels) override {
    fs = float(rate);
    C = std::clamp(channels, 1, MaxChannels);
    pairs = (C + 1) / 2;
    for (int i = 0; i < Sizes; ++i) plans[i] = stftPlan(MinLog + i);
    unit.reset(new Unit[Units]);
    ticks = Ticks{};
    for (auto &p : pair) p = 0;
    at = -1; rising = false; stopped = false;
  }
  void block(ParamSource &P, Bus &io) override { ticks.run(io, C, [&] { tick(P); }); }

private:
  void tick(ParamSource &P) {
    const auto &def = atticKind(AkMince);
    auto slot = [&](int p, int u = 0) { return atticSlot(def, p, u); };
    int count[MaxChannels / 2] = {}, on = 0;
    bool sound = false;
    for (int u = 0; u < Units; ++u) {
      Unit &U = unit[size_t(u)];
      const bool want = P.on(slot(NActive, u), u);
      if (want) {
        if (!U.live) { U.live = true; U.arriving = true; U.level = 0; U.plan = nullptr; }
        U.rank = on++;
        ++count[U.rank % pairs];
        sound |= std::lround(P.value(slot(NAux, u), u)) == 1;
      } else if (U.live && U.level <= 0) U.live = false;
      wanted[u] = want;
    }
    if (sound) play(P);
    const float mix = std::clamp(P.value(slot(NMix), 0), 0.f, 1.f), glide = float(Block) / (0.01f * fs);
    float wet[MaxChannels][Block] = {};
    bool ready[MaxChannels / 2] = {}, carried[MaxChannels / 2] = {};
    for (int u = 0; u < Units; ++u) {
      Unit &U = unit[size_t(u)];
      if (!U.live) continue;
      const int pr = U.rank % pairs, lanes = std::min(2, C - 2 * pr);
      const int log = MinLog + std::clamp(int(std::lround(P.value(slot(NSize, u), u))), 0, Sizes - 1);
      if (!U.plan) U.resize(plans[log - MinLog]);
      const bool leaving = U.plan->log != log;   // (a new size starts again with nothing in it, as the plug-in: this tick fades)
      const int N = U.plan->N, mask = RingSize - 1;
      const int aux = int(std::lround(P.value(slot(NAux, u), u))), next = int(std::lround(P.value(slot(NNext, u), u)));
      for (int c = 0; c < lanes; ++c) {
        const int from = int(U.now & mask);
        std::copy(ticks.in[2 * pr + c], ticks.in[2 * pr + c] + Block, U.lane[c].in + from);
        const float *x = aux == 1 ? file[c] : aux == 2 ? ticks.in[(2 * pr + c + next) % C] : nullptr;
        if (x) std::copy(x, x + Block, U.lane[c].aux + from); else std::fill(U.lane[c].aux + from, U.lane[c].aux + from + Block, 0.f);
      }
      U.now += Block;
      if (U.start + N <= U.now && U.job.idle()) {   // a frame (or several) begins: the values as they are now
        const float ca = std::clamp(P.value(slot(NAmp, u), u), 0.f, 1.f), cf = std::clamp(P.value(slot(NFreq, u), u), 0.f, 1.f);
        if (ca != U.cAmp || cf != U.cFreq || U.cLog != U.plan->log) {
          const float e = std::log(float(N)) * 0.09180787f - 0.02727274f;
          U.kAmp = std::pow(0.5f - 0.5f * std::cos(ca * 3.14159265f), e);
          U.kFreq = std::pow(0.5f - 0.5f * std::cos(cf * 3.14159265f), e);
          U.cAmp = ca; U.cFreq = cf; U.cLog = U.plan->log;
        }
        const bool taking = P.on(slot(NSample, u), u);
        U.wAmp = taking || U.take ? 0.f : U.kAmp;
        U.wFreq = taking || U.take ? 0.f : U.kFreq;
        U.follow = ca == 0 && cf == 0;
        U.wet = mix * dbToGain(P.value(slot(NGain, u), u));
        U.dry = 0;
        U.withAux = aux == 1 || aux == 2;
        U.depth = std::clamp(P.value(slot(NDepth, u), u), 0.f, 1.f);
        U.balance = std::clamp(P.value(slot(NBalance, u), u), 0.f, 1.f);
        U.auxGain = dbToGain(P.value(slot(NAuxGain, u), u));
        if (U.withAux && U.depth <= 0) U.withAux = false;
        if (wanted[u] && U.rank < pairs) U.dry = 0.25f * (1 - mix) * std::sqrt(float(std::max(1, count[pr])));   // (its level in the sum undone)
      }
      const int spare = stftSpare(N);
      bool done = false;
      while (U.start + N <= U.now) {
        if (!spare) { U.whole(lanes); U.finish(); done = true; continue; }
        if (U.job.idle()) U.list(lanes);
        U.job.run(U, int((U.start + N + spare - U.now) / Block) + 1);
        if (!U.job.idle()) break;
        U.finish();
        done = true;
      }
      if (done) U.take = false;
      const int64_t pos = U.now - Block - U.latency;
      if (U.arriving && pos >= 3 * (N / 4)) U.arriving = false;
      const float to = wanted[u] && !U.arriving ? 1.f / std::sqrt(float(std::max(1, count[pr]))) : 0.f;
      const float g0 = pair[pr] > 0 ? U.level : to, g1 = to > g0 ? std::min(to, g0 + glide) : std::max(to, g0 - glide);
      U.level = g1;
      ready[pr] |= wanted[u] && !U.arriving;
      carried[pr] = true;
      for (int c = 0; c < lanes; ++c) {
        const float *r = U.lane[c].out;
        float *o = wet[2 * pr + c];
        for (int i = 0; i < Block; ++i) {
          const float k = float(i + 1) / float(Block);
          const float x = pos + i >= 0 ? r[(pos + i) & mask] : 0.f;
          o[i] += x * (g0 + (g1 - g0) * k) * (leaving ? 1 - k : 1.f);
        }
      }
      if (leaving) U.resize(plans[log - MinLog]);
    }
    for (int p = 0; p < pairs; ++p) {   // a pair goes over to its units once their sound has come, and back when they go
      const float x0 = pair[p], x1 = std::clamp(x0 + (ready[p] ? glide : -glide), 0.f, 1.f);
      pair[p] = x1;
      for (int c = 2 * p; c < std::min(C, 2 * p + 2); ++c)
        for (int i = 0; i < Block; ++i) {
          const float x = x0 + (x1 - x0) * float(i + 1) / float(Block);
          ticks.out[c][i] = ticks.in[c][i] * (1 - x) + (carried[p] ? wet[c][i] : 0.f);
        }
    }
  }
  // The aux's sound: at its own speed from BEGIN to END (LOOP: round again), stopped and started by PLAY, AGAIN from BEGIN.
  void play(ParamSource &P) {
    const auto &def = atticKind(AkMince);
    auto slot = [&](int p) { return atticSlot(def, p, 0); };
    for (auto &f : file) std::fill(std::begin(f), std::end(f), 0.f);
    const AtticSample *s = P.sample();
    if (!s || s->frames < 2 || s->channels < 1) return;
    const bool again = P.on(slot(NAgain), 0);
    double lo = std::clamp(P.value(slot(NBegin), 0), 0.f, 1.f) * double(s->frames), hi = std::clamp(P.value(slot(NEnd), 0), 0.f, 1.f) * double(s->frames);
    if (lo > hi) std::swap(lo, hi);
    hi = std::max(hi, std::min(double(s->frames), lo + 64)); lo = std::min(lo, hi - 64 > 0 ? hi - 64 : 0);
    if (at < 0 || (again && !rising)) { at = lo; stopped = false; }
    rising = again;
    const bool loop = P.on(slot(NLoop), 0);
    if (loop) stopped = false;
    if (!P.on(slot(NOn), 0) || stopped) return;
    const double step = s->rate / double(fs);
    const int ch = s->channels, n = s->frames;
    const float *d = s->data.data();
    for (int i = 0; i < Block; ++i) {
      if (at >= hi || at < lo) {
        if (at >= hi && !loop) { stopped = true; break; }
        at = lo;
      }
      const int k = int(at);
      const float f = float(at - k);
      for (int c = 0; c < 2; ++c) {
        auto x = [&](int j) { return d[size_t(std::clamp(k + j, 0, n - 1)) * size_t(ch) + size_t(std::min(c, ch - 1))]; };
        const float a = x(-1), b = x(0), e = x(1), g = x(2);
        file[c][i] = b + 0.5f * f * (e - a + f * (2 * a - 5 * b + 4 * e - g + f * (3 * (b - e) + g - a)));
      }
      at += step;
    }
  }

  float fs = 44100;
  int C = 2, pairs = 1;
  const StftPlan *plans[Sizes] = {};
  std::unique_ptr<Unit[]> unit;
  bool wanted[Units] = {};
  Ticks ticks;
  float pair[MaxChannels / 2] = {};   // each pair: 0 untouched, 1 its units'
  float file[2][Block] = {};
  double at = -1;
  bool rising = false, stopped = false;
};
} // namespace
std::unique_ptr<Module> makeMince() { return std::make_unique<MinceModule>(); }
} // namespace attic
} // namespace amalthea
