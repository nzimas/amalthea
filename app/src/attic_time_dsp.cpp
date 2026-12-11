// TIME (spec/time.md): one tape (about 12 s a channel) written at the transport speed and read by up to 32 taps,
// each with two crossfading heads and its own band-pass; the taps feed back, inverted, through a soft clip, and
// the feedback can rotate from channel to channel.
#include "attic_internal.hpp"
#include <cstring>
namespace amalthea {
namespace attic {
namespace {
enum TimeParam { TActive, TDelay, TCutoff, TGain, TGlobalGain, TDelayScale, TTransposition, TFeedback, TRotate, TReso,
                 TXfade, TSpeed, TSpread, TMix };
constexpr int Taps = 32;
constexpr int64_t One = int64_t(1) << 32;
constexpr int Hist = 65539;

float invsqrt(float x) {   // the bit trick and two Newton steps, as the feedback normaliser computes it
  uint32_t i;
  std::memcpy(&i, &x, 4);
  i = 0x5f3759dfu - (i >> 1);
  float y;
  std::memcpy(&y, &i, 4);
  const float h = x * 0.5f;
  y = y * (1.5f - h * y * y);
  y = y * (1.5f - h * y * y);
  return y;
}
inline float cr(float y0, float y1, float y2, float y3, float f) {
  const float c1 = 0.5f * (y2 - y0), c2 = y0 - 2.5f * y1 + 2 * y2 - 0.5f * y3, c3 = 0.5f * (y3 - y0) + 1.5f * (y1 - y2);
  return ((c3 * f + c2) * f + c1) * f + y1;
}
inline float softClip(float x) { return std::clamp(x * (27 + x * x) / (27 + 9 * x * x), -1.f, 1.f); }

struct Tap {
  int64_t cur = 0, A = 0, B = 0;
  uint32_t ph = 0xffffffffu, inc = 0xffffffffu, incp = 0xffffffffu;
  float fb = 0, fade = 0;
  bool on = false;
  float g[MaxChannels] = {}, s1[MaxChannels] = {}, s2[MaxChannels] = {};
  // the last values (a tap switched off fades with them)
  float delay = 0, cutoff = 102, gain = 0;
};

class TimeModule final : public Module {
public:
  void prepare(double rate, int channels) override {
    sr = float(rate);
    C = std::clamp(channels, 1, MaxChannels);
    L = int(sr * 0.02f) + int(std::ceil(sr * 12)) + 131;
    for (int c = 0; c < C; ++c) { tape[c].assign(size_t(L), 0.f); hist[c].assign(Hist, 0.f); }
    W = 0; ridx = Hist - 1; rph = 0;
    std::memset(bus, 0, sizeof bus);
    for (auto &t : tap) t = Tap{};
    started = 0;
  }
  void block(ParamSource &P, Bus &io) override {
    const int n = io.n;
    const auto &def = atticKind(AkTime);
    auto slot = [&](int p, int u = 0) { return atticSlot(def, p, u); };
    float dry[MaxChannels][Block];
    for (int c = 0; c < C; ++c) std::copy(io.ch[c], io.ch[c] + n, dry[c]);
    const float speed = P.value(slot(TSpeed), 0), rot = P.value(slot(TRotate), 0), xfade = P.value(slot(TXfade), 0);
    const float scale = P.value(slot(TDelayScale), 0), transp = keyShift(P, P.value(slot(TTransposition), 0));
    const float feedback = P.value(slot(TFeedback), 0), reso = P.value(slot(TReso), 0), gg = P.value(slot(TGlobalGain), 0);
    const float spread = P.value(slot(TSpread), 0);
    // 5.1 rotate the feedback, 5.2 add the input
    const float R = rot * rot * rot * (rot * (6 * rot - 15) + 10);
    for (int k = 0; k < n; ++k) {
      if (R != 0 && C > 1) {
        const float tmp = bus[C - 1][k];
        for (int c = C - 1; c >= 1; --c) bus[c][k] += R * (bus[c - 1][k] - bus[c][k]);
        bus[0][k] += R * (tmp - bus[0][k]);
      }
      const float ramp = std::min(1.f, float(started + k + 1) / (0.02f * sr));   // infra §2.3: the unit fades in as it starts
      for (int c = 0; c < C; ++c) bus[c][k] += dry[c][k] * ramp;
    }
    started += n;
    // 5.3 write the bus to tape at the transport speed
    const float step = std::min(1.f / std::max(speed, 1e-30f), 65536.f);
    float ph = 0;
    int written = 0;
    for (int c = 0; c < C; ++c) {
      auto &h = hist[c];
      for (int k = 0; k < n; ++k) h[size_t((ridx + 1 + k) % Hist)] = bus[c][k];
      const int w = ridx + n;
      ph = std::min(rph + float(n), step * float(n) + 0.8f);
      int m = 0;
      while (ph >= step) {
        ph -= step;
        const int ip = int(ph);
        const float f = ph - float(ip);
        auto at = [&](int j) { return h[size_t(((w - ip - j) % Hist + Hist) % Hist)]; };
        tape[c][size_t((W + 1 + m) % L)] = cr(at(0), at(1), at(2), at(3), f);
        ++m;
      }
      written = m;
    }
    W += written;
    ridx = (ridx + n) % Hist;
    rph = ph;
    const int64_t x27 = int64_t((ph * -4294967296.f) / step);
    std::memset(bus, 0, sizeof bus);
    float wet[MaxChannels][Block] = {};
    // 5.6 the taps
    float acc = 1e-8f;
    struct Act { Tap *t; float Lg, fn; int64_t D; float gl, Q; };
    Act act[Taps];
    int nA = 0;
    for (int i = 0; i < Taps; ++i) {
      Tap &t = tap[i];
      const bool want = P.on(slot(TActive, i), i);
      if (want) {
        t.delay = P.value(slot(TDelay, i), i); t.cutoff = P.value(slot(TCutoff, i), i); t.gain = P.value(slot(TGain, i), i);
      }
      const float Lg = xfade * sr + 2;
      const int64_t D = int64_t(sr * 4294967296.f * t.delay * scale);
      if (want && !t.on) { t.on = true; t.cur = std::max(D, 65 * One); }   // (a tap off is reset: it starts at its delay)
      if (!t.on) continue;
      t.fade += (want ? 1280.f : -1280.f) / sr;
      if (t.fade > 1) t.fade = 1;
      if (t.fade < 0) { const float d = t.delay, cu = t.cutoff, ga = t.gain; t = Tap{}; t.delay = d; t.cutoff = cu; t.gain = ga; continue; }
      const float fn = std::exp2((t.cutoff + transp) / 12) * 8.175799f / sr;
      float gl = dbToGain(t.gain + gg);
      if (gl < 1.9073486e-6f) gl = 0;
      const float Q = reso + 0.005f;
      acc += invsqrt(1 + Q);
      act[nA++] = {&t, Lg, fn, D, gl, Q};
    }
    const int64_t sp = int64_t(speed * -4294967296.f);
    for (int i = 0; i < nA; ++i) {
      Tap &t = *act[i].t;
      const int64_t Dt = std::max(act[i].D, 65 * One);
      int64_t st = Dt - t.cur;
      st = st < 0 ? (st + 63) >> 6 : st >> 6;
      const uint32_t q = uint32_t(4294967296.f / act[i].Lg);
      const uint32_t incn = 2u * q - 1u;
      const int64_t Lmin = int64_t(double(act[i].Lg) * double(One)) + One;
      uint32_t phO = t.ph, incO = t.inc, incpO = t.incp;
      int64_t x15o = t.A, x28o = t.B;
      float tb[MaxChannels][Block];
      for (int c = 0; c < C; ++c) {
        int64_t cur = t.cur, x15 = t.A, x28 = t.B, x12 = 0;
        uint32_t ph2 = t.ph, inc = t.inc, incp = t.incp;
        const float *tp = tape[c].data();
        auto rd = [&](int64_t Pp) {
          const int64_t Pt = Pp + x27;
          const int64_t i0 = W - (Pt >> 32);
          const float f = float(uint32_t(Pt & 0xffffffff)) * 2.3283064e-10f;
          auto at = [&](int64_t j) { int64_t k = (i0 - j) % L; if (k < 0) k += L; return tp[k]; };
          return cr(at(0), at(1), at(2), at(3), f);
        };
        for (int k = 0; k < n; ++k) {
          const int64_t Dn = std::max(cur, Lmin);
          const uint32_t im = std::max(inc, incp);
          const uint32_t before = ph2;
          ph2 += im;
          int64_t A, Bp;
          if (ph2 < before) {   // carried: a new grain on head A
            A = Dn + x12; Bp = x15; incp = inc; inc = incn;
          } else { A = x15; Bp = x28; }
          cur += st;
          x12 += sp;
          const float a = rd(A);
          const float pp = float(ph2) * 2.3283064e-10f, sm = pp * pp * (3 - 2 * pp);
          float y;
          if (sm >= 1.f) y = a;
          else { const float b = rd(Bp); y = b + sm * (a - b); }
          tb[c][k] = y;
          x28 = Bp - One;
          x15 = A - One;
        }
        phO = ph2; incO = inc; incpO = incp; x15o = x15; x28o = x28;
      }
      t.cur += st * n;
      t.ph = phO; t.inc = incO; t.incp = incpO;
      t.A = x15o - int64_t(n) * sp;
      t.B = x28o - int64_t(n) * sp;
      float w[MaxChannels];
      float S = 0;
      for (int j = 0; j < C; ++j) { w[j] = (i % C) == (j % nA) ? 1.f : spread * spread; S += w[j] * w[j]; }
      for (int j = 0; j < C; ++j) w[j] *= std::sqrt(2 / S);
      const float Q = act[i].Q, fbinc = (feedback / Q - t.fb) / 128.f;
      const float kk = 1 / Q, fn = act[i].fn, g = fn * (3.14159265f + 11.58398f * fn * fn), a1 = 1 / (1 + g * (g + kk));
      float fbc = t.fb;
      for (int c = 0; c < C; ++c) {
        const float gi = (act[i].gl * w[c] * t.fade - t.g[c]) / 128.f;
        fbc = t.fb;
        float s1 = t.s1[c], s2 = t.s2[c], gc = t.g[c];
        for (int k = 0; k < n; ++k) {
          const float tt = tb[c][k] - (g + kk) * s1 - s2;
          const float bp = a1 * g * tt + s1;
          s1 = a1 * g * tt + bp;
          s2 = 2 * g * bp + s2;
          fbc += fbinc;
          bus[c][k] -= bp * fbc;
          gc += gi;
          wet[c][k] += bp * (1 + kk) * gc;
        }
        t.s1[c] = s1; t.s2[c] = s2; t.g[c] = gc;
      }
      t.fb = fbc;
    }
    // 5.7 the feedback normalised and soft-clipped
    const float gn = invsqrt(acc);
    for (int c = 0; c < C; ++c) for (int k = 0; k < n; ++k) bus[c][k] = softClip(gn * bus[c][k]);
    float dryBuf[MaxChannels][Block];
    Bus d = io;
    for (int c = 0; c < C; ++c) { std::copy(dry[c], dry[c] + n, dryBuf[c]); d.ch[c] = dryBuf[c]; std::copy(wet[c], wet[c] + n, io.ch[c]); }
    const float m = P.value(slot(TMix), 0);
    mixDryWet(d, io, mixPrev < 0 ? m : mixPrev, m);
    mixPrev = m;
  }

private:
  float sr = 48000;
  int C = 2, L = 1;
  std::vector<float> tape[MaxChannels], hist[MaxChannels];
  int64_t W = 0;
  int ridx = Hist - 1;
  float rph = 0;
  float bus[MaxChannels][Block];
  Tap tap[Taps];
  float mixPrev = -1;
  long long started = 0;
};
} // namespace
std::unique_ptr<Module> makeTime() { return std::make_unique<TimeModule>(); }
} // namespace attic
} // namespace amalthea
