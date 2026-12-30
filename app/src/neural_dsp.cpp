// NEURAL's sequencer and voices (neural.hpp): seven neurons on DRUMATIC's clock, seven voices rendered together, frame
// by frame, so that the FM BUSS and the AM BUSS carry each voice's last frame to the others.
//
// The voice after Axon 3's guide: a sine modulator (its ratio and depth the FM pad, its depth under the FM ENV) that
// phase-modulates the oscillator (sine, or a rounded triangle), the oscillator's pitch bent by the BEND ENV and moved
// by the FM BUSS; the TIMBRE pad (X a fold, the tone of a resonant filter; Y a bit crusher); the OSC AMP envelope and
// the AM BUSS (a ring modulator); the noise: six square oscillators at the 606/808 cymbal's ratios (NOISE PITCH an
// octave each way) blended with white, under the NOISE AMP envelope; OSC / NOISE mixes the two, into the multimode
// filter (LP / BP / HP, its FREQ moved by the noise envelope, the bend envelope or the oscillator itself), or only the
// noise through it (ROUTING); the KLIK, a struck click through its own low-pass; LEVEL, PAN and the DELAY send.
//
// What makes it cheap: floats; a polynomial sine; every envelope worked out every 16 frames (a fast power) and drawn
// straight between; the filter's tangent by a Pade fraction, per frame only while the oscillator itself moves it; a
// voice that has fallen silent costs nothing.
#include "neural.hpp"
#include "core.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
namespace amalthea {
namespace {
constexpr float Sr = 44100.f;
constexpr float Pi = 3.14159265358979f;
constexpr int Ctl = 16;
inline float clampf(float x, float a, float b) { return x < a ? a : x > b ? b : x; }
inline float sat(float x) { if (x > 3.f) return 1.f; if (x < -3.f) return -1.f; const float x2 = x * x; return x * (27.f + x2) / (27.f + 9.f * x2); }
inline float sine(float ph) { const float t = ph - std::floor(ph + .5f), y = 8.f * t * (1.f - 2.f * std::fabs(t)); return y + .225f * (y * std::fabs(y) - y); }
inline float tanw(float w) { w = std::min(w, 1.4f); const float w2 = w * w; return w * (15.f - w2) / (15.f - 6.f * w2); }
inline uint32_t mix32(uint32_t h) { h ^= h >> 16; h *= 0x85ebca6bu; h ^= h >> 13; h *= 0xc2b2ae35u; h ^= h >> 16; return h; }
inline float fastPow(float x, float c) {
  if (x <= 0.f) return 0.f;
  if (x >= 1.f) return 1.f;
  uint32_t b;std::memcpy(&b, &x, 4);
  const float e = float(int((b >> 23) & 255) - 127);
  b = (b & 0x7fffffu) | 0x3f800000u;float m;std::memcpy(&m, &b, 4);
  const float lg = e + (((.15824871f * m - 1.051875f) * m + 3.0478842f) * m - 2.1536207f);
  const float y = std::max(-126.f, c * lg), i = std::floor(y), f = y - i;
  const float p = ((.0790077f * f + .2243842f) * f + .6964085f) * f + 1.f;
  uint32_t r = uint32_t(int(i) + 127) << 23;float s;std::memcpy(&s, &r, 4);
  return s * p;
}
// SHAPE (-1 .. 1) as the power a falling envelope is raised to: -1 falls fast (x^5.7), 0 is a straight line, +1 holds
// and then drops (x^0.18)
inline float shapePower(int shape) { return std::exp2(-shape * .025f); }
// a decay from 1 to 0 over `len` frames, `n` frames in
inline float fall(float n, float len, float pw) { return n >= len ? 0.f : fastPow(1.f - n / len, pw); }
// an amp envelope: a straight rise over `att`, then the fall
inline float ampEnv(float n, float att, float len, float pw) { if (n < att) return n / att; return fall(n - att, len, pw); }
const float Metal[6] = {205.3f, 304.4f, 369.6f, 522.7f, 540.f, 800.f};   // the 606/808 cymbal's six oscillators (Hz)

// A voice's settings for this render, in the units the frames use.
struct Coef {
  float hz = 100, ratio = 1, fm = 0, bendOct = 0;
  float bendLen = 1, bendPw = 1, modLen = 1, modPw = 1, att = 0, oscLen = 1, oscPw = 1, natt = 0, noiseLen = 1, noisePw = 1;
  float klikA = .5f, klik = 0;
  float metalInc[6] = {};float noiseMix = .5f, oscNoise = 0;
  float fc = 20000, k = 2, modOct = 0;int modSrc = 0, type = NfLow;bool routeAll = true;
  float foldX = 0, crush = 0;bool tri = false;
  float gainL = 1, gainR = 1, send = 0, fmOut = 0, fmIn = 0, amOut = 0, amIn = 0;
  bool heard = true;
  float lastFrame = 0;   // when every envelope has ended (frames)
};
} // namespace

void NeuralVoices::render(const NeuralPatch &p0, const NeuralCtx &c, float *out, float *send, int n) {
  sig.hits = 0;
  std::fill(out, out + n * 2, 0.f);std::fill(send, send + n * 2, 0.f);
  // ---- the macros (the LFOs through the MOD MATRIX) on a copy of the patch
  NeuralPatch p = p0;
  float likelihood = 1;
  for (int m = 0; m < NeuralMacros; ++m) {
    const float x = c.macro[size_t(m)];
    if (x == 0) continue;
    for (int i = 0; i < NeuralNeurons; ++i) {
      auto &v = p.v[size_t(i)];
      auto add = [&](int k, float d, int lo, int hi) { v[size_t(k)] = int16_t(std::clamp(int(std::lround(v[size_t(k)] + d)), lo, hi)); };
      auto mul = [&](int k, float f, int lo, int hi) { v[size_t(k)] = int16_t(std::clamp(int(std::lround(v[size_t(k)] * f)), lo, hi)); };
      switch (m) {
      case 0: add(NvTune, x * 120, 155, 902); break;
      case 1: add(NvFmAmount, x * 500, 0, 1000); break;
      case 2: add(NvBendAmount, x * 50, -100, 100); break;
      case 3: { const float f = std::exp2(x * 1.5f); for (int k : {NvBendDecay, NvOscDecay, NvModDecay, NvNoiseDecay}) mul(k, f, 10, 2000); break; }
      case 4: add(NvOscNoise, x * 50, 0, 100); break;
      case 5: mul(NvFilterFreq, std::exp2(x * 3), 28, 20000); break;
      case 6: add(NvFilterRes, x * 50, 0, 100); break;
      case 7: add(NvShaperX, x * 50, 0, 100); break;
      default: break;
      }
    }
    if (m == 8) likelihood = 1 + x;
  }
  // ---- each voice's settings
  Coef C[NeuralNeurons];
  bool anySolo = false;
  for (int i = 0; i < NeuralNeurons; ++i) anySolo |= p.v[size_t(i)][NvSolo] != 0;
  const uint16_t mask = scaleMask(c.scale);
  for (int i = 0; i < NeuralNeurons; ++i) {
    const auto &v = p.v[size_t(i)];auto &K = C[i];
    if (v[NvQuant]) {   // NOTES: the semitone, moved by TUNE (the row's), onto the session's key
      int note = int(std::lround(v[NvTune] / 10.f)) + c.transpose;
      for (int d = 0; d < 12; ++d) {
        if (mask & (1 << (((note - c.root - d) % 12 + 12) % 12))) { note -= d; break; }
        if (mask & (1 << (((note - c.root + d) % 12 + 12) % 12))) { note += d; break; }
      }
      K.hz = 440.f * std::exp2((note - 69.f) / 12.f);
    } else K.hz = 440.f * std::exp2((v[NvTune] * .1f + c.transpose - 69.f) / 12.f);
    K.ratio = v[NvFmRatio] * .01f; K.fm = v[NvFmAmount] * .01f / (2 * Pi);   // radians, as cycles of the phase
    K.bendOct = v[NvBendAmount] * .04f;                                    // up to four octaves
    const float ms = Sr * .001f;
    K.bendLen = std::max(1.f, v[NvBendDecay] * ms); K.bendPw = shapePower(v[NvBendShape]);
    K.modLen = std::max(1.f, v[NvModDecay] * ms); K.modPw = shapePower(v[NvModShape]);
    K.att = v[NvOscAttack] * .1f * ms; K.oscLen = std::max(1.f, v[NvOscDecay] * ms); K.oscPw = shapePower(v[NvOscShape]);
    K.natt = v[NvNoiseAttack] * .1f * ms; K.noiseLen = std::max(1.f, v[NvNoiseDecay] * ms); K.noisePw = shapePower(v[NvNoiseShape]);
    K.klikA = 1 - std::exp(-2 * Pi * std::min(18000.f, 150.f * std::exp2(v[NvKlikTone] * .067f)) / Sr); K.klik = v[NvKlikLevel] * .01f;
    const float np = std::exp2(v[NvNoisePitch] / 12.f);
    for (int q = 0; q < 6; ++q) K.metalInc[q] = Metal[q] * np / Sr;
    K.noiseMix = v[NvNoiseMix] * .01f; K.oscNoise = v[NvOscNoise] * .01f;
    K.fc = float(v[NvFilterFreq]); K.k = 2.f * (1.f - .95f * v[NvFilterRes] * .01f); K.modOct = v[NvFilterModDepth] * .05f;   // up to five octaves
    K.modSrc = v[NvFilterModSrc]; K.type = v[NvFilterType]; K.routeAll = v[NvRouting] != 0;
    K.foldX = v[NvShaperX] * .01f; K.crush = v[NvShaperY] * .01f; K.tri = v[NvWave] != 0;
    const float level = v[NvLevel] * .01f, a = (v[NvPan] * .01f + 1) * Pi / 4;
    K.gainL = level * std::min(1.f, std::cos(a) * 1.4142f); K.gainR = level * std::min(1.f, std::sin(a) * 1.4142f);
    K.send = v[NvSend] * .01f;
    K.fmOut = v[NvFmOut] * .01f; K.fmIn = v[NvFmIn] * .01f; K.amOut = v[NvAmOut] * .01f; K.amIn = v[NvAmIn] * .01f;
    K.heard = !v[NvMute] && (!anySolo || v[NvSolo]);
    K.lastFrame = std::max({K.att + K.oscLen, K.natt + K.noiseLen, .004f * Sr});
  }

  // ---- the clock: this render's pulses into the network, its hits (the ratchets' later hits wait in `pending`)
  struct Ev { int at;int8_t neuron;bool repeat;float velocity; };
  Ev ev[64];int evN = 0;
  auto add = [&](double t, double p0f, int neuron, float vel, bool repeat) {
    if (t < p0f + n) { if (evN < 64) ev[evN++] = {std::clamp(int(t - p0f), 0, n - 1), int8_t(neuron), repeat, vel}; }
    else if (pendingN < 48) pending[pendingN++] = {t, int8_t(neuron), repeat, vel};
  };
  const bool clocked = c.running && c.frame >= 0;
  if (seenSeed != p.seed || c.rewind) { seenSeed = p.seed; seqAt = -(1LL << 62); for (auto &m : memo) m.at = -1; }   // (a new draw: the counts start again)
  if (clocked) {
    const double p0f = c.frame, p1 = p0f + n;
    const float ratio = std::clamp(c.clock, .125f, 4.f);
    const double stepLen = 60.0 / std::max(1.f, c.bpm) / 4.0 * Sr / ratio;
    const double swing = (ratio == 1 || ratio == .5f) ? clampf(c.swing, 0, .9f) * .5 * stepLen : 0;
    if (c.rewind) { lastStep = -(1LL << 62); pendingN = 0; }
    if (lastStep > -(1LL << 61) && lastStepLen > 0 && stepLen != lastStepLen) { lastStep = (long long)std::floor(double(lastStep) * lastStepLen / stepLen + 1e-6); seqAt = -(1LL << 62); }
    lastStepLen = stepLen;
    if (lastStep > -(1LL << 61) && double(lastStep) * stepLen > p1 + stepLen) { lastStep = -(1LL << 62); pendingN = 0; }   // (the transport went back)
    for (int i = 0; i < pendingN;) {
      if (pending[i].at < p1) { const auto q = pending[i]; pending[i] = pending[--pendingN]; if (q.at >= p0f - 1 && evN < 64) ev[evN++] = {std::clamp(int(q.at - p0f), 0, n - 1), q.neuron, q.repeat, q.velocity}; }
      else ++i;
    }
    const long long perBar = std::max(1LL, (long long)std::lround(16 * ratio));
    const long long resetLen = neuralResetBars(p.reset) * perBar;
    for (long long st = (long long)std::floor((p0f - swing) / stepLen) - 1; double(st) * stepLen < p1; ++st) {
      const double t = double(st) * stepLen + ((st & 1) ? swing : 0.0);
      if (t < p0f || t >= p1 || st <= lastStep || st < 0) continue;
      const bool first = lastStep < -(1LL << 61);
      lastStep = st;
      // the counts as they stand after the last pulse: a reset is where they start (every RESET bars; NEVER: the row's
      // first pulse); a jump (the row starting, a STUTTER) counts from there again
      if (first && !resetLen) { startStep = st; for (auto &m : memo) m.at = -1; }
      // the network's fires at a pulse: counted on from the last, or remembered (a turn plays one again), or counted
      // again from the reset
      auto firedAt = [&](long long q) -> uint8_t {
        if (q < 0) q = 0;
        auto &m = memo[size_t(q & 63)];
        if (m.at == q) return m.fired;
        const long long b = resetLen ? q / resetLen * resetLen : std::min(startStep, q);
        if (q == b) seq.reset(p);
        else if (seqAt != q - 1) { seq.reset(p); for (long long x = std::max(b, q - 8192); x < q; ++x) seq.pulse(p); }
        const uint8_t f = seq.pulse(p);seqAt = q;
        m.at = q; m.fired = f;
        return f;
      };
      // COMPLEXITY: now and then a bar plays up (rhythm_feel.hpp); RATCHETS off: never a repeat
      long long play[2];double later[2];
      const int plays = turns.map(st, int(perBar), c.complexity, play, later);
      if (plays == 0 || play[0] != st) firedAt(st);   // (the counts move on with the clock)
      view.pulse = st;
      for (int k = 0; k < plays; ++k) {
        const long long q = play[k];
        uint8_t fired = firedAt(q);
        const double tk = t + later[k] * stepLen;
        const long long base = resetLen ? q / resetLen * resetLen : std::min(startStep, q);
        if (c.complexity > 0) {   // a neuron now and then otherwise: more often quiet than added
          for (int i = 0; i < NeuralNeurons; ++i) {
            const bool on = fired >> i & 1, now = turns.flip(on, c.complexity * (on ? 1.f : .3f), i);
            fired = uint8_t(now ? fired | 1u << i : fired & ~(1u << i));
          }
        }
        for (int i = 0; i < NeuralNeurons; ++i) {
          if (!(fired >> i & 1)) continue;
          view.fire[size_t(i)] = 1;
          NeuralHit h = neuralHitAt(p, i, q - base, likelihood);
          if (!h.sound) continue;
          h.velocity = swellHit(p.seed + uint32_t(i) * 0x9e37u, double(st) + later[k], h.velocity, c.swell);
          add(tk, p0f, i, h.velocity, false);
          const int repeats = c.noRatchets ? 0 : h.repeats;
          for (int j = 1; j <= repeats; ++j) {   // the RATCHET: its repeats at SIZE steps apart, fading a little
            add(tk + double(j) * h.spacing * stepLen, p0f, i, h.velocity * (h.spacing >= 1 ? std::pow(.82f, float(j)) : 1.f), true);
          }
        }
      }
    }
  } else { lastStep = -(1LL << 62); pendingN = 0; seqAt = -(1LL << 62); view.pulse = -1; }
  if (!triggerSeen) { triggerSeen = true; seenTrigger = c.trigger; }
  else if (c.trigger != seenTrigger) { seenTrigger = c.trigger; if (evN < 64) ev[evN++] = {0, int8_t(std::clamp(c.triggerNeuron, 0, NeuralNeurons - 1)), false, 1.f}; }
  std::sort(ev, ev + evN, [](const Ev &a, const Ev &b) { return a.at < b.at; });
  if (c.hush) evN = 0;   // (GATE: the network counts on, nothing sounds)

  // ---- frame by frame, the seven voices together
  int e = 0;
  float peak = 0;
  for (int f = 0; f < n; ++f) {
    while (e < evN && ev[e].at <= f) {   // a hit: the voice starts from the top (monophonic: it cuts its own last note)
      const auto &h = ev[e++];
      auto &V = voice[h.neuron];
      V.on = true; V.quiet = 0; V.n = 0; V.ctl = 0; V.pc = 0; V.pm = 0; V.velocity = clampf(h.velocity, 0, 1);
      if (V.white == 1) V.white = 0x9e3779b9u * uint32_t(h.neuron + 1) | 1;
      if (!h.repeat && sig.hits < 16) { sig.at[size_t(sig.hits)] = std::max(0.0, c.frame) + f; sig.velocity[size_t(sig.hits)] = V.velocity; ++sig.hits; }
      if (h.repeat) view.ratchet[size_t(h.neuron)] = 1;
    }
    float fmNext = 0, amNext = 0, L = 0, R = 0, SL = 0, SR = 0;
    for (int i = 0; i < NeuralNeurons; ++i) {
      auto &V = voice[i];
      if (!V.on) continue;
      const auto &K = C[i];
      if (V.ctl <= 0) {   // the envelopes and the pitch, now and in 16 frames
        const float a = float(V.n), b = a + Ctl;
        const float be0 = fall(a, K.bendLen, K.bendPw), be1 = fall(b, K.bendLen, K.bendPw);
        V.bend = be0; V.dBend = (be1 - be0) / Ctl;
        const float m0 = fall(a, K.modLen, K.modPw), m1 = fall(b, K.modLen, K.modPw);
        V.mod = m0; V.dMod = (m1 - m0) / Ctl;
        const float o0 = ampEnv(a, K.att, K.oscLen, K.oscPw), o1 = ampEnv(b, K.att, K.oscLen, K.oscPw);
        V.amp = o0; V.dAmp = (o1 - o0) / Ctl;
        const float q0 = ampEnv(a, K.natt, K.noiseLen, K.noisePw), q1 = ampEnv(b, K.natt, K.noiseLen, K.noisePw);
        V.namp = q0; V.dNamp = (q1 - q0) / Ctl;
        const float i0 = K.hz * std::exp2(K.bendOct * be0) / Sr, i1 = K.hz * std::exp2(K.bendOct * be1) / Sr;
        V.inc = std::min(i0, .45f); V.dInc = (std::min(i1, .45f) - V.inc) / Ctl;
        V.ctl = Ctl;
      }
      --V.ctl;
      // the oscillator: the modulator's phase into its own, the FM BUSS on top
      const float mo = sine(V.pm);
      V.pm += V.inc * K.ratio; V.pm -= std::floor(V.pm);
      const float ph = V.pc + K.fm * V.mod * mo + K.fmIn * fmBus * .35f;
      float osc;
      if (K.tri) { const float t = ph - std::floor(ph); osc = .85f * (1.f - 4.f * std::fabs(t - .5f)) + .15f * sine(ph - .25f); }   // (rounded)
      else osc = sine(ph);
      V.pc += V.inc; V.pc -= std::floor(V.pc);
      // TIMBRE: X folds, Y crushes
      if (K.foldX > 0) osc = sine(osc * (1.f + 6.f * K.foldX) * .25f);
      if (K.crush > 0) { const float lv = std::exp2(8.f * (1.f - K.crush)); osc = std::round(osc * lv) / lv; }
      osc *= V.amp;
      if (K.amIn > 0) osc *= (1.f - K.amIn) + K.amIn * clampf(amBus * 2.f, -1.5f, 1.5f);   // the AM BUSS: a ring modulator
      // the noise: the cymbal's six squares and the white
      float noise = 0;
      if (K.oscNoise > 0) {
        float metal = 0;
        for (int q = 0; q < 6; ++q) { V.metal[q] += K.metalInc[q]; V.metal[q] -= std::floor(V.metal[q]); metal += V.metal[q] < .5f ? 1.f : -1.f; }
        V.white ^= V.white << 13; V.white ^= V.white >> 17; V.white ^= V.white << 5;
        const float white = float(int32_t(V.white)) * (1.f / 2147483648.f);
        noise = (metal * (1.f / 6.f) * (1.f - K.noiseMix) + white * K.noiseMix) * V.namp;
      }
      // the filter: on both (OSC+NOISE) or the noise alone; its cutoff moved by the noise env, the bend env or the oscillator
      float fc = K.fc;
      if (K.modOct != 0) {
        const float src = K.modSrc == NmNoiseEnv ? V.namp : K.modSrc == NmBendEnv ? V.bend : osc;
        fc *= std::exp2(K.modOct * src);
      }
      fc = clampf(fc, 20.f, 18000.f);
      const float g = tanw(Pi * fc / Sr), a1 = 1.f / (1.f + g * (g + K.k)), a2 = g * a1, a3 = g * a2;
      const float x = K.routeAll ? osc * (1.f - K.oscNoise) + noise * K.oscNoise : noise;
      const float v3 = x - V.s2, v1 = a1 * V.s1 + a2 * v3, v2 = V.s2 + a2 * V.s1 + a3 * v3;
      V.s1 = 2 * v1 - V.s1; V.s2 = 2 * v2 - V.s2;
      float y = K.type == NfLow ? v2 : K.type == NfBand ? v1 * K.k : x - K.k * v1 - v2;
      if (!K.routeAll) y = osc * (1.f - K.oscNoise) + y * K.oscNoise * 1.4f;
      // the KLIK: a struck click, low-passed
      if (K.klik > 0 && V.n < 200) {
        V.white ^= V.white << 13; V.white ^= V.white >> 17; V.white ^= V.white << 5;
        const float k = float(int32_t(V.white)) * (1.f / 2147483648.f) * std::exp(-float(V.n) * (1.f / 40.f)) * 3.f;
        V.klikLp += (k - V.klikLp) * K.klikA;
      } else V.klikLp *= .9f;
      y += V.klikLp * K.klik;
      y *= .25f + .75f * V.velocity;
      V.last = y;
      fmNext += y * K.fmOut; amNext += y * K.amOut;
      if (K.heard) { L += y * K.gainL; R += y * K.gainR; SL += y * K.gainL * K.send; SR += y * K.gainR * K.send; }
      V.bend += V.dBend; V.mod += V.dMod; V.amp = std::max(0.f, V.amp + V.dAmp); V.namp = std::max(0.f, V.namp + V.dNamp); V.inc += V.dInc;
      ++V.n;
      if (float(V.n) > K.lastFrame) {   // every envelope has ended: once the filter has rung out, the voice rests
        if (std::fabs(y) < 1e-4f) { if (++V.quiet > 256) { V.on = false; V.s1 = V.s2 = V.klikLp = 0; } } else V.quiet = 0;
      }
      if (!std::isfinite(V.s1) || !std::isfinite(V.s2)) { V.s1 = V.s2 = 0; V.on = false; }
    }
    fmBus = clampf(fmNext, -2.f, 2.f); amBus = clampf(amNext, -2.f, 2.f);
    // the row: the level found again when it runs dense and loud (a hit never touches it), the bounds
    lowTone += ((L + R) * .5f - lowTone) * .0309f;   // (measured by ear: a kick's lows count for less, so it is not what turns the kit down)
    { const float hl = L - .65f * lowTone, hr = R - .65f * lowTone; ms += ((hl * hl + hr * hr) * .5f - ms) * (1 / (.3f * Sr)); }
    trimNow += (trim - trimNow) * .002f;
    const float gl = .7f * trimNow;
    out[f * 2] = .98f * sat(L * gl); out[f * 2 + 1] = .98f * sat(R * gl);
    send[f * 2] = SL * gl; send[f * 2 + 1] = SR * gl;
    peak = std::max(peak, std::max(std::fabs(out[f * 2]), std::fabs(out[f * 2 + 1])));
  }
  if (!std::isfinite(ms)) { ms = lowTone = 0; for (auto &V : voice) V.on = false; std::fill(out, out + n * 2, 0.f); std::fill(send, send + n * 2, 0.f); }
  { const float want = std::min(1.f, .3f / std::sqrt(ms + 1e-9f)); trim += (want - trim) * (want < trim ? .3f : .01f); }
  // ---- what the screens and the other rows see
  float env = 0;
  for (int i = 0; i < NeuralNeurons; ++i) {
    const auto &V = voice[i];
    const float a = V.on ? std::max(V.amp * (1.f - C[i].oscNoise), V.namp * C[i].oscNoise) * V.velocity : 0.f;
    view.env[size_t(i)] = std::max(a, view.env[size_t(i)] * .8f);
    view.fire[size_t(i)] *= .82f; view.ratchet[size_t(i)] *= .8f;
    view.count[size_t(i)] = seq.count[size_t(i)];
    env = std::max(env, a);
  }
  view.out = peak;
  sig.level = std::max(peak, sig.level * .9f); sig.env = env;
}
} // namespace amalthea
