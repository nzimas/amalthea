// BAND (spec/band.md): a linear-phase multiband filter in one STFT per channel (N 2048, hop 1024, square-root Hann
// analysis and synthesis windows). Up to 16 bands are summed into one real mask per channel; the mix is applied
// inside the mask, so dry and wet stay aligned. Latency 1984 samples (N - 64).
#include "attic_internal.hpp"
#include "attic_fft.hpp"
#include <cstring>
namespace amalthea {
namespace attic {
namespace {
enum BandParam { BActive, BPitch, BWidth, BGain, BGlobalGain, BTranspose, BSlope, BBump, BSpread, BMix };
constexpr int Bands = 16;
constexpr int N = 2048, Hop = 1024, M = N / 2, Bins = M + 1;
constexpr int Latency = N - Block;   // 1984

inline float smooth(float x) { return x * x * (3 - 2 * x); }

class BandModule final : public Module {
public:
  void prepare(double rate, int channels) override {
    sr = float(rate);
    C = std::clamp(channels, 1, MaxChannels);
    fft.init();
    win.resize(N);
    for (int i = 0; i < N; ++i) win[size_t(i)] = float(std::sqrt(0.5 - 0.5 * std::cos(2 * M_PI * i / (N - 1))));
    pk.assign(Bins, 0.f); minS.assign(Bins, 0.f);
    for (int k = 1; k < Bins; ++k) {
      pk[size_t(k)] = 12 * std::log2(float(k) * sr / N / 8.175799f);
      minS[size_t(k)] = 12 * std::log2(1 + 2.f / float(k));
    }
    for (int c = 0; c < C; ++c) { hist[c].assign(N, 0.f); ola[c].assign(2 * N, 0.f); mask[c].assign(Bins, 1.f); }
    frame.assign(N, 0.f); spec.assign(2 * Bins, 0.f); scratch.assign(N, 0.f);
    t = 0; started = 0;
  }
  void reset() override {}
  void block(ParamSource &P, Bus &io) override {
    const int n = io.n;
    const auto &def = atticKind(AkBand);
    auto slot = [&](int p, int u = 0) { return atticSlot(def, p, u); };
    // Atelier reads the band parameters once a frame; ours are read every block (the modulators keep their own
    // pace) and only the frame's block uses them.
    Band bd[Bands];
    int A = 0;
    for (int i = 0; i < Bands; ++i) {
      if (!P.on(slot(BActive, i), i)) continue;
      Band &b = bd[A++];
      b.c = keyNote(P, P.value(slot(BPitch, i), i) + P.value(slot(BTranspose), i));
      b.w = P.value(slot(BWidth, i), i);
      b.g = dbToGain(P.value(slot(BGain, i), i) + P.value(slot(BGlobalGain), i));
      if (b.g < 1.f / 65536) b.g = 0;
      b.slope = P.value(slot(BSlope), i);
      b.bump = P.value(slot(BBump), i);
    }
    const float spread = P.value(slot(BSpread), 0), mix = P.value(slot(BMix), 0);
    // Input: the unit's 20 ms fade-in after a start (infra §2.3), then into the history; a frame every 1024 inputs.
    const int64_t t0 = t;
    for (int k = 0; k < n; ++k) {
      const float ramp = std::min(1.f, float(started + k + 1) / (0.02f * sr));
      for (int c = 0; c < C; ++c) hist[c][size_t((t0 + k) & (N - 1))] = io.ch[c][k] * ramp;
      if (((t0 + k + 1) & (Hop - 1)) == 0) { t = t0 + k + 1; runFrame(bd, A, spread, mix); }
    }
    started += n;
    t = t0 + n;
    // Output: the sample at time t' comes from ola at (t' + Latency)... stored by output time.
    for (int c = 0; c < C; ++c) {
      float *o = ola[c].data();
      for (int k = 0; k < n; ++k) {
        float &v = o[size_t((t0 + k) & (2 * N - 1))];
        io.ch[c][k] = v;
        v = 0;
      }
    }
  }

private:
  struct Band { float c = 0, w = 0, g = 0, slope = 0, bump = 0; };
  // One frame: the last N inputs (ending at time t - 1), its output starting at time t - N + Latency.
  void runFrame(const Band *bd, int A, float spread, float mix) {
    // The mask, per channel: Σ bands shape^3 g w_c / sqrt(1 + bump), then the mix law.
    for (int c = 0; c < C; ++c) std::fill(mask[c].begin(), mask[c].end(), 0.f);
    for (int i = 0; i < A; ++i) {
      const Band &b = bd[i];
      if (!(std::fabs(b.w) < 1) || b.g <= 0) continue;
      float wc[MaxChannels];
      spreadTargets(i, A, C, spread, wc);
      const float d = b.w < 0 ? b.w : 1 - b.w;
      const float hw = std::fabs(120 * d * std::fabs(d));
      const float lo = b.c - hw, hi = b.c + hw, B = std::min(b.bump, hw);
      const bool notch = b.w < 0;
      const float base = notch ? 0.f : -1.f, scale = b.g / std::sqrt(1 + b.bump);
      for (int k = 1; k < Bins; ++k) {
        const float p = pk[size_t(k)], S = std::max(b.slope, minS[size_t(k)]);
        const float a = notch ? lo - p : p - lo, e = notch ? p - hi : hi - p;
        float v;
        if (std::fabs(a) >= S && std::fabs(e) >= S) {   // away from both edges: 0 or 1
          v = (a > 0 ? 1.f : 0.f) + (e > 0 ? 1.f : 0.f) + base;
        } else {
          const float ua = std::clamp(0.5f * a / S + 0.5f, 0.f, 1.f), ue = std::clamp(0.5f * e / S + 0.5f, 0.f, 1.f);
          const float va = std::min(std::fabs(a / S), 1.f), ve = std::min(std::fabs(e / S), 1.f);
          v = (2 - smooth(va) - smooth(ve)) * B + smooth(ua) + smooth(ue) + base;
        }
        if (v <= 0) continue;
        const float m = v * v * v * scale;
        for (int c = 0; c < C; ++c) if (wc[c] > 0) mask[c][size_t(k)] += m * wc[c];
      }
    }
    const float s = smooth(mix), gd = 1 - s * s, gw = s * (2 - s);
    for (int c = 0; c < C; ++c) {
      float *Mk = mask[c].data();
      for (int k = 0; k < Bins; ++k) Mk[k] = gd + gw * Mk[k];
      // (DC takes the dry part only; Nyquist its own gain, measured.)
      // Analysis.
      const float *h = hist[c].data();
      for (int j = 0; j < N; ++j) frame[size_t(j)] = h[size_t((t - N + j) & (N - 1))] * win[size_t(j)];
      fft.forward(frame.data(), spec.data(), scratch.data());
      for (int k = 0; k < Bins; ++k) { spec[size_t(2 * k)] *= Mk[k]; spec[size_t(2 * k + 1)] *= Mk[k]; }
      fft.inverse(spec.data(), frame.data(), scratch.data());
      float *o = ola[c].data();
      const int64_t out0 = t - N + Latency;
      for (int j = 0; j < N; ++j) o[size_t((out0 + j) & (2 * N - 1))] += frame[size_t(j)] * win[size_t(j)];
    }
  }

  float sr = 48000;
  int C = 2;
  RealFft<N> fft;
  std::vector<float> win, pk, minS, frame, spec, scratch;
  std::vector<float> hist[MaxChannels], ola[MaxChannels], mask[MaxChannels];
  int64_t t = 0;
  long long started = 0;
};
} // namespace
std::unique_ptr<Module> makeBand() { return std::make_unique<BandModule>(); }
} // namespace attic
} // namespace amalthea
