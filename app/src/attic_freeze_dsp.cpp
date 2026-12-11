// SPDX-License-Identifier: GPL-3.0-or-later
// FREEZE (docs/FREEZE.md): a spectral freeze and smear, after the platform's spectral effects (SMR's held resonances,
// BROKENFFT's bin holds, Geometer's windowing), on BAND's STFT (attic_fft.hpp: one implementation) as a phase vocoder.
// Each channel is analysed once (N 2048, hop 512, square-root Hann windows) and resynthesised once, whatever the
// units: the units are spectra held on that analysis, summed into the channel's one inverse FFT (and SPREAD's share
// into the others'). Nothing is computed twice.
//   a unit (up to eight)  its own spectrum of each channel it plays: every bin's magnitude and true frequency (the
//                         phase vocoder's: the bin's phase advance against the hop's) followed with SMEAR seconds of
//                         lag (0: as it comes, the sound resynthesised; longer: a spectral sustain, a blur in time);
//                         FREEZE: held as it is, for as long as it is on. SHIFT moves the held spectrum (semitones,
//                         in a key its intervals), DRIFT scatters each bin's phase a little every hop (0: the held
//                         sound keeps its partials; more: a wash). GAIN, SPREAD.
//   the module            LOW and HIGH: the band held (the rest of the spectrum is left out of the wet); LEVEL, MIX.
// Latency: one frame (2048 samples, 46 ms). The dry is delayed to meet it, so MIX lines up. The channels' frames are
// staggered a block apart, so no block computes more than its share.
#include "attic_internal.hpp"
#include "attic_fft.hpp"
#include <memory>
namespace amalthea {
namespace attic {
namespace {
enum FreezeParam { ZActive, ZSmear, ZFreeze, ZShift, ZDrift, ZGain, ZSpread, ZLow, ZHigh, ZLevel, ZMix };
constexpr int N = 2048, Hop = 512, Bins = N / 2 + 1, Units = 8;
constexpr float TwoPi = 6.28318531f, Pi = 3.14159265f;

inline float wrapPi(float x) { x -= TwoPi * std::floor((x + Pi) / TwoPi); return x; }

struct Held {   // one unit's spectrum of one channel
  float mag[Bins] = {}, adv[Bins] = {}, phase[Bins] = {}, out[Bins] = {};   // (out: the shifted magnitudes last made)
  bool primed = false;
  void clear() { std::fill(std::begin(mag), std::end(mag), 0.f); std::fill(std::begin(phase), std::end(phase), 0.f); std::fill(std::begin(out), std::end(out), 0.f); primed = false; }
};
struct Channel {
  float ring[N] = {}, out[N] = {}, dryLine[N] = {};
  float lastPhase[Bins] = {}, mag[Bins] = {}, adv[Bins] = {};
  float spec[2 * Bins] = {};   // the frame's resynthesis, summed over the units
  int fill = 0;                // samples since the last frame (staggered)
  int at = 0;                  // the ring's write place
};

class FreezeModule final : public Module {
public:
  void prepare(double rate, int channels) override {
    sr = float(rate);
    C = std::clamp(channels, 1, MaxChannels);
    fft.init();
    for (int i = 0; i < N; ++i) win[i] = std::sqrt(0.5f - 0.5f * std::cos(TwoPi * float(i) / float(N)));
    if (!ch) ch.reset(new Channel[MaxChannels]);
    if (!held) held.reset(new Held[Units * MaxChannels]);
    for (int c = 0; c < MaxChannels; ++c) { ch[size_t(c)] = Channel{}; ch[size_t(c)].fill = (c * Block) % Hop; }
    for (int i = 0; i < Units * MaxChannels; ++i) held[size_t(i)].clear();
    for (auto &t : track) t = Track{};
    for (int k = 0; k < Bins; ++k) expected[k] = TwoPi * float(k) * float(Hop) / float(N);
    mixPrev = -1;
    seed = 0x9e3779b9u;
  }
  void block(ParamSource &P, Bus &io) override {
    const auto &def = atticKind(AkFreeze);
    auto slot = [&](int p, int u = 0) { return atticSlot(def, p, u); };
    const int n = io.n;
    // the units sounding: their ranks place them on the channels (DIST's rule), their values for this block
    int list[Units], A = 0;
    for (int i = 0; i < Units; ++i) {
      Track &t = track[i];
      const bool want = P.on(slot(ZActive, i), i);
      if (want && !t.on) { t.on = true; t.gain = -1; for (int c = 0; c < MaxChannels; ++c) at(i, c).clear(); }
      if (t.on) list[A++] = i;
      if (!t.on) continue;
      t.want = want;
      const float smear = std::max(0.f, P.value(slot(ZSmear, i), i));
      t.keep = smear <= 0.001f ? 0.f : std::exp(-float(Hop) / (smear * sr));
      t.frozen = P.on(slot(ZFreeze, i), i);
      t.ratio = std::exp2(keyShift(P, P.value(slot(ZShift, i), i)) / 12);
      t.drift = std::clamp(P.value(slot(ZDrift, i), i), 0.f, 1.f);
      const float gdb = P.value(slot(ZGain, i), i);
      t.target = gdb <= -40 + 0.01f ? 0.f : dbToGain(gdb);
      t.spread = std::clamp(P.value(slot(ZSpread, i), i), 0.f, 1.f);
      t.lo = std::clamp(int(P.value(slot(ZLow), i) * N / sr), 1, Bins - 1);
      t.hi = std::clamp(int(P.value(slot(ZHigh), i) * N / sr), t.lo, Bins - 1);
    }
    for (int r = 0; r < A; ++r) track[list[r]].rank = r;
    float wet[MaxChannels][Block];
    for (int c = 0; c < C; ++c) {
      Channel &q = ch[size_t(c)];
      for (int k = 0; k < n; ++k) {
        const float x = io.ch[c][k];
        const float d = q.dryLine[q.at];   // (the dry, a frame late: with the wet)
        q.dryLine[q.at] = x;
        q.ring[q.at] = x;
        wet[c][k] = q.out[q.at];
        q.out[q.at] = 0;
        io.ch[c][k] = d;
        q.at = (q.at + 1) % N;
        if (++q.fill == Hop) { q.fill = 0; frame(c, list, A); }
      }
    }
    for (int r = 0; r < A; ++r) {   // the fades (a frame each way): a unit off once its last frame has gone
      Track &t = track[list[r]];
      if (!t.want && t.fade <= 0) { t.on = false; for (int c = 0; c < MaxChannels; ++c) at(list[r], c).clear(); }
    }
    // LEVEL on the wet, then MIX (dry and wet a frame late alike)
    const float level = P.value(slot(ZLevel), 0), lg = level <= -40 + 0.01f ? 0.f : dbToGain(level);
    float dryBuf[MaxChannels][Block];
    Bus d = io;
    for (int c = 0; c < C; ++c) {
      std::copy(io.ch[c], io.ch[c] + n, dryBuf[c]);
      d.ch[c] = dryBuf[c];
      for (int k = 0; k < n; ++k) io.ch[c][k] = std::isfinite(wet[c][k]) ? wet[c][k] * lg : 0.f;
    }
    const float m = P.value(slot(ZMix), 0);
    mixDryWet(d, io, mixPrev < 0 ? m : mixPrev, m);
    mixPrev = m;
  }

private:
  struct Track {
    bool on = false, want = false, frozen = false;
    float fade = 0, gain = -1, target = 0, keep = 0, ratio = 1, drift = 0, spread = 0;
    int lo = 1, hi = Bins - 1, rank = 0;
  };
  Held &at(int u, int c) { return held[size_t(u * MaxChannels + c)]; }
  float rnd() { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; return float(seed >> 8) * (1.f / 16777216.f) * 2 - 1; }
  // Channel c's frame: analysed once, every unit's spectrum followed, all of them summed and resynthesised once.
  void frame(int c, const int *list, int A) {
    Channel &q = ch[size_t(c)];
    float x[N], X[2 * Bins], z[N];   // (on the stack: 20 KB)
    for (int i = 0; i < N; ++i) x[i] = q.ring[(q.at + i) % N] * win[i];
    fft.forward(x, X, z);
    for (int k = 0; k < Bins; ++k) {   // magnitude and true advance a hop (the phase vocoder)
      const float re = X[2 * k], im = X[2 * k + 1], ph = std::atan2(im, re);
      q.mag[k] = std::sqrt(re * re + im * im);
      q.adv[k] = expected[k] + wrapPi(ph - q.lastPhase[k] - expected[k]);
      q.lastPhase[k] = ph;
    }
    // what reaches this channel: its own units' spectra (norm), the others' SPREAD
    std::fill(q.spec, q.spec + 2 * Bins, 0.f);
    for (int r = 0; r < A; ++r) {
      const int u = list[r];
      Track &t = track[u];
      bool own = false;
      int owned = 0;
      for (int cc = 0; cc < C; ++cc) { const bool o = (r % C) == (cc % A); owned += o; if (cc == c) own = o; }
      const int others = C - owned;
      const float s2 = t.spread * t.spread, norm = 1 / std::sqrt(1 + s2 * s2 * float(others) / float(std::max(1, owned)));
      // the fade and gain move a frame at a time (the overlap smooths them); channel 0 of the module steps them
      if (c == 0) {
        t.fade = std::clamp(t.fade + (t.want ? 0.25f : -0.25f), 0.f, 1.f);
        t.gain = t.gain < 0 ? t.target : t.gain + (t.target - t.gain) * 0.5f;
      }
      if (own) { follow(at(u, c), q, t); add(at(u, c), t, q.spec, norm * t.gain * t.fade, true); }
      else if (s2 > 0) {   // SPREAD: this channel hears the unit's spectra of its own channels
        const float w = s2 * norm * t.gain * t.fade / float(std::max(1, owned));
        for (int cc = 0; cc < C; ++cc) if ((r % C) == (cc % A)) add(at(u, cc), t, q.spec, w, false);
      }
    }
    fft.inverse(q.spec, x, z);
    for (int i = 0; i < N; ++i) q.out[(q.at + i) % N] += x[i] * win[i] * 0.5f;   // (sqrt-Hann twice at 75 %: 2)
  }
  // a unit's spectrum follows the channel's (SMEAR's lag), or holds (FREEZE)
  void follow(Held &h, const Channel &q, const Track &t) {
    if (t.frozen && h.primed) return;
    const float a = h.primed ? t.keep : 0.f;
    for (int k = 0; k < Bins; ++k) {
      h.mag[k] = a * h.mag[k] + (1 - a) * q.mag[k];
      h.adv[k] = a * h.adv[k] + (1 - a) * q.adv[k];
    }
    h.primed = true;
  }
  // the held spectrum, SHIFTed, added into a channel's frame. advance: its own channel's frame, once a hop: every bin's
  // phase moves on by its true advance (DRIFT scattering it); SPREAD's copies to other channels take the phases as
  // they are.
  void add(Held &h, const Track &t, float *spec, float w, bool advance) {
    if (!h.primed) return;
    if (advance) {
      std::fill(std::begin(tmpMag), std::end(tmpMag), 0.f);
      for (int k = t.lo; k <= t.hi; ++k) {   // (bins landing together: their magnitudes summed, one advance)
        const int to = int(float(k) * t.ratio + 0.5f);
        if (to < 1 || to >= Bins) continue;
        if (h.mag[k] > tmpMag[to]) tmpAdv[to] = h.adv[k] * t.ratio;
        tmpMag[to] += h.mag[k];
      }
      const float scatter = t.drift * Pi;
      for (int k = 1; k < Bins; ++k) {
        h.out[k] = tmpMag[k];
        if (tmpMag[k] <= 0) continue;
        h.phase[k] = wrapPi(h.phase[k] + tmpAdv[k] + (scatter > 0 ? scatter * rnd() : 0.f));
      }
    }
    if (w <= 0) return;
    for (int k = 1; k < Bins; ++k) {
      if (h.out[k] <= 0) continue;
      const float m = h.out[k] * w;
      spec[2 * k] += m * std::cos(h.phase[k]);
      spec[2 * k + 1] += m * std::sin(h.phase[k]);
    }
  }
  float tmpMag[Bins] = {}, tmpAdv[Bins] = {};
  float sr = 44100;
  int C = 2;
  RealFft<N> fft;
  float win[N] = {}, expected[Bins] = {};
  std::unique_ptr<Channel[]> ch;
  std::unique_ptr<Held[]> held;
  Track track[Units];
  float mixPrev = -1;
  uint32_t seed = 1;
};
} // namespace
std::unique_ptr<Module> makeFreeze() { return std::make_unique<FreezeModule>(); }
} // namespace attic
} // namespace amalthea
