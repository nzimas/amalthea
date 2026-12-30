// BDSM's voice (bdsm.hpp): a Metal Fetishist on DRUMATIC's clock. Everything per frame is a handful of multiplies;
// what needs an exp or a tan (the envelopes' falls, the filter's coefficients, the pitch) is worked out every 16 frames.
#include "bdsm.hpp"
#include <algorithm>
#include <cmath>
namespace amalthea {
namespace {
constexpr float Sr = 44100.f;
constexpr float Pi = 3.14159265358979f;
constexpr int Ctl = 16;                    // frames between control updates
constexpr int PulseLen = int(Sr * .005f);  // the CLOCK and TRIGGER outputs' pulses: 5 ms
inline float clampf(float x, float a, float b) { return x < a ? a : x > b ? b : x; }
inline float fastTanh(float x) { x = clampf(x, -3.f, 3.f); return x * (27 + x * x) / (27 + 9 * x * x); }
// VOLUME's clip: soft above, earlier and harder below (asymmetric, so even harmonics and a lean)
inline float asym(float x) { return x >= 0 ? fastTanh(x) : -.72f * fastTanh(-x * (1 / .72f)); }
// the digital distortion: a hard knee with a slight bias, crunchy
inline float crunch(float x) { return clampf(x + .1f, -1.f, 1.f) - .1f; }
inline float blep(float t, float dt) {
  if (t < dt) { t /= dt; return t + t - t * t - 1; }
  if (t > 1 - dt) { t = (t - 1) / dt; return t * t + t + t + 1; }
  return 0;
}
inline float sine(float ph) { const float t = ph - std::floor(ph + .5f), y = 8 * t * (1 - 2 * std::fabs(t)); return y + .225f * (y * std::fabs(y) - y); }   // sin(2 pi ph)
inline uint32_t mix32(uint32_t h) { h ^= h >> 16; h *= 0x85ebca6bu; h ^= h >> 13; h *= 0xc2b2ae35u; h ^= h >> 16; return h; }
inline float fallCoef(float knob) { const float t = .002f + 3.f * knob * knob * std::sqrt(knob); return std::exp(-6.9f / (t * Sr)); }   // (to -60 dB: 2 ms .. 3 s)
} // namespace

void BdsmVoice::render(const BdsmPatch &p, const BdsmCtx &c, float *out, int n) {
  sig.hits = 0;
  auto K = [&](int k) { return p.v[size_t(k)] / float(BdsmKnob); };
  // the knobs, with the MOD MATRIX's macros (an LFO's full swing moves a knob half its travel each way)
  float kv[BdsmParams];
  for (int k = 0; k < BdsmParams; ++k) kv[k] = K(k);
  for (int m = 0; m < BdsmMacros; ++m) if (c.macro[size_t(m)] != 0) { const int k = bdsmMacroParam(m); kv[k] = clampf(kv[k] + c.macro[size_t(m)] * .5f, 0, 1); }
  const int effect = p.v[BpEffect], fxMode = p.v[BpFxMode], dest = p.v[BpModDest], assign = p.v[BpModAssign];
  const bool hp = p.v[BpFilter] != 0, square = p.v[BpWave] != 0, rust = fxMode != 0;
  const int cable[2] = {p.v[BpCable1], p.v[BpCable2]};
  const bool clockTrigger = cable[0] == BcClockTrigger || cable[1] == BcClockTrigger;
  const bool clockInput = cable[0] == BcClockInput || cable[1] == BcClockInput, deadInput = cable[0] == BcDeadInput || cable[1] == BcDeadInput;
  const float skips = kv[BpSkips];
  const int len = bdsmLoopLength(p), direction = std::clamp(c.direction, 0, 18);

  // ---- the clock: this render's steps (frame offset, the generators' values, whether it triggers). COMPLEXITY's turns
  // (rhythm_feel.hpp) and the RATCHETS (DRUMATIC's FEEL) come in here; a ratchet's repeats and a rush's later half wait
  // in `pending`.
  struct Ev { int at;float sk, md;bool repeat, led; };
  Ev ev[32];int evN = 0;
  const bool clocked = c.running && c.frame >= 0;
  if (direction != walkDirection || !clocked) { amalthea_walk_start(&walk, p.seed ^ 0x51ed27u); walkDirection = direction; }
  auto values = [&](long long step, int slot, float &sk, float &md) {
    if (len) bdsmStepValues(p, slot, sk, md);
    else {   // OFF: the generators run free
      const uint32_t h = mix32(p.seed ^ uint32_t(step) * 0x9e3779b1u ^ uint32_t(step >> 32) * 0x7feb352du ^ 0xa5a5a5a5u);
      sk = float(h >> 8) * (1.f / 16777216.f); md = float(mix32(h ^ 0x27d4eb2fu) >> 8) * (1.f / 16777216.f);
    }
  };
  if (clocked) {
    const double p0 = c.frame, p1 = p0 + n;
    const double stepLen = 60.0 / std::max(1.f, c.bpm) / 4.0 * Sr / bdsmTempoRatio(p.v[BpTempo]);
    const float ratio = bdsmTempoRatio(p.v[BpTempo]);
    const double swing = (ratio == 1 || ratio == .5f) ? clampf(c.swing, 0, .9f) * .5 * stepLen : 0;
    if (c.rewind) { lastStep = -(1LL << 62); pendingN = 0; }
    // (the step's length changed: a SHUFFLE's source, HALF, DOUBLE: the last step's number kept on the clock)
    if (lastStep > -(1LL << 61) && lastStepLen > 0 && stepLen != lastStepLen) lastStep = (long long)std::floor(double(lastStep) * lastStepLen / stepLen + 1e-6);
    lastStepLen = stepLen;
    if (lastStep > -(1LL << 61) && double(lastStep) * stepLen > p1 + stepLen) { lastStep = -(1LL << 62); pendingN = 0; }   // (the transport went back)
    auto add = [&](double t, float sk, float md, bool repeat, bool led) {
      if (t < p1) { if (evN < 32) ev[evN++] = {std::clamp(int(t - p0), 0, n - 1), sk, md, repeat, led}; }
      else if (pendingN < 16) pending[pendingN++] = {t, sk, md, repeat, led};
    };
    for (int i = 0; i < pendingN;) {
      if (pending[i].at < p1) { const auto q = pending[i]; pending[i] = pending[--pendingN]; if (q.at >= p0 - 1 && evN < 32) ev[evN++] = {std::clamp(int(q.at - p0), 0, n - 1), q.sk, q.md, q.repeat, q.led}; }
      else ++i;
    }
    for (long long st = (long long)std::floor((p0 - swing) / stepLen) - 1; double(st) * stepLen < p1; ++st) {
      const double t = double(st) * stepLen + ((st & 1) ? swing : 0.0);
      if (t < p0 || t >= p1 || st <= lastStep) continue;
      lastStep = st;
      const int at = len ? (direction == 0 ? int(((st % len) + len) % len) : std::clamp(amalthea_walk_next(&walk, direction, len), 0, len - 1)) : 0;
      if (len) view.step = at;
      long long play[2];double later[2];
      const int plays = turns.map(st, len, c.complexity, play, later);
      if (!plays) { add(t, 0, modRaw, false, true); continue; }   // (a quiet step: the clock still ticks)
      for (int k = 0; k < plays; ++k) {
        const int slot = len ? (direction == 0 ? int(((play[k] % len) + len) % len) : int(((at + (play[k] - st)) % len + len) % len)) : 0;
        float sk, md;values(play[k], slot, sk, md);
        const double tk = t + later[k] * stepLen;
        bool hit = sk >= skips;
        bool fill = false;
        if (c.complexity > 0) { hit = turns.flip(hit, c.complexity, 0); fill = !k && turns.fill(st, len ? len : 16, len ? slot : int(((st % 16) + 16) % 16), c.complexity); }
        // a step that does not trigger: sk below SKIPS (the CLOCK -> TRIGGER cable still triggers it)
        add(tk, hit || fill ? 1.f : 0.f, md, false, true);
        if (!(hit || fill || clockTrigger)) continue;
        const int rat = turns.repeats(c.ratchet, fill);
        for (int j = 1; j < rat; ++j) add(tk + double(j) * stepLen / rat, 1.f, md, true, false);
      }
    }
  } else { lastStep = -(1LL << 62); pendingN = 0; }
  bool manual = false;
  if (!triggerSeen) { triggerSeen = true; seenTrigger = c.trigger; }
  else if (c.trigger != seenTrigger) { seenTrigger = c.trigger; manual = true; }

  // ---- what stays put this render
  const float atk = 1.f / (.001f * Sr);
  const float drive = 1.4f;
  const float rk = 2.f - 2.05f * kv[BpResonance];   // the filter's damping: below zero it sings on its own
  const float transpose = std::exp2(c.transpose / 12.f);
  // the effects' LFO: a division of the tempo, on the bar
  const double cycle = holosSyncBeats(holosSyncOfKnob(kv[BpFxAmount])) * 60.0 / std::max(1.f, c.bpm) * Sr;
  const double frame0 = std::max(0.0, c.frame);
  float peak = 0;
  int e = 0;

  float coefV = 0, coefP = 0, coefC = 0, baseHz = 100, pAmtHz = 0, noiseMix = 0, volGain = 1, fxK = 0;
  float a1 = 0, a2 = 0, a3 = 0, apA = 0, osc2 = 1, holdRate = 1, dGain = 1;
  for (int f0 = 0; f0 < n; f0 += Ctl) {
    const int f1 = std::min(n, f0 + Ctl);
    // ---- the control voltages and modulations (every 16 frames)
    const float clk = clockPulse > 0 ? 1.f : 0.f, trg = trigPulse > 0 ? 1.f : 0.f, smod = modRaw * kv[BpModAmount];
    float cvPitch = 0, cvNoise = 0, cvCut = 0;
    for (int q : cable) switch (q) {
      case BcClockPitch: cvPitch += clk; break; case BcClockNoise: cvNoise += clk; break; case BcClockCutoff: cvCut += clk; break;
      case BcModPitch: cvPitch += smod; break; case BcModNoise: cvNoise += smod; break; case BcModCutoff: cvCut += smod; break;
      case BcTriggerPitch: cvPitch += trg; break; case BcTriggerNoise: cvNoise += trg; break; case BcTriggerCutoff: cvCut += trg; break;
      default: break;
    }
    // (a CV of 1 is the interface's 5 V: PITCH follows 1 V / octave)
    const float pitchOct = (dest == 0 ? smod * 5 : 0) + cvPitch * 5;
    noiseMix = clampf(kv[BpNoise] + (dest == 1 ? smod : 0) + cvNoise, 0, 1);
    // the CUTOFF switch position and the CUTOFF input go to the MOD ASSIGN: the knob the minimum, the modulation the most
    const float a = (dest == 2 ? smod : 0) + cvCut;
    float cut = kv[BpCutoff], dec = kv[BpDecay], pAmt = kv[BpPitchAmount], cAmt = kv[BpCutoffAmount], vol = kv[BpVolume];
    fxK = kv[BpFxAmount];
    auto up = [&](float &x) { x = clampf(x + a * (1 - x), 0, 1); };
    switch (assign) {
    case BaDecay: up(dec); break; case BaPitchAmount: up(pAmt); break; case BaCutoffAmount: up(cAmt); break;
    case BaVolume: vol = vol * clampf(1 - a, 0, 1); break;   // the knob the most, the modulation the least
    case BaEffect: up(fxK); break;
    default: cut += a; break;
    }
    coefV = fallCoef(dec); coefP = fallCoef(kv[BpPitchDecay]); coefC = fallCoef(kv[BpCutoffDecay]);
    baseHz = 30.f * std::pow(50.f, kv[BpPitch]) * transpose * std::exp2(std::min(pitchOct, 7.f));
    pAmtHz = pAmt * 600.f;
    volGain = .25f + vol * 3.f;
    // the filter: the knob, the envelope, the modulation, over ten octaves from 20 Hz
    const float hz = std::min(20.f * std::exp2(clampf(cut + envC * cAmt, 0, 1.2f) * 10.f), Sr * .45f);
    const float g = std::tan(Pi * hz / Sr);
    a1 = 1 / (1 + g * (g + rk)); a2 = g * a1; a3 = g * a2;
    switch (effect) {
    case BeDistortion: dGain = 1 + fxK * fxK * 40; holdRate = rust ? std::exp2(-fxK * 8.f) : 1.f; break;
    case BeSecondOsc: osc2 = std::exp2(rust ? fxK : fxK - 1); break;
    case BePhaser: {
      const double ph = (frame0 + f0) / cycle;
      const float s = .5f + .5f * sine(float(ph - std::floor(ph)));
      const float fc = rust ? 120.f * std::exp2(s * 5.5f) : 350.f * std::exp2(s * 2.5f);
      const float t = std::tan(Pi * fc / Sr);
      apA = (t - 1) / (t + 1);
      break;
    }
    default: break;
    }
    // ---- frame by frame
    for (int f = f0; f < f1; ++f) {
      while (e < evN && ev[e].at == f) {   // a step of the clock (or a ratchet's repeat)
        const auto &E = ev[e++];
        const bool skipped = E.sk < .5f;   // (decided on the clock: SKIPS, COMPLEXITY)
        if (!skipped && !E.repeat) modRaw = E.md;   // a skip holds the last modulation
        if (E.led) { clockPulse = PulseLen; view.clockLed = 1; }
        if (!len && E.led) { history[size_t(historyAt)] = int8_t(skipped ? 0 : E.md * kv[BpModAmount] > .5f ? 2 : 1); historyMod[size_t(historyAt)] = E.md; historyAt = (historyAt + 1) % 16; }
        if ((!skipped || (clockTrigger && E.led)) && !c.hush) {
          rising = true; trigPulse = PulseLen; view.trigLed = 1;
          if (sig.hits < 16) { sig.at[size_t(sig.hits)] = c.frame + f; sig.velocity[size_t(sig.hits)] = E.repeat ? .8f : 1; ++sig.hits; }
          hardTo = swellHit(p.seed, (c.frame + f) * double(c.bpm) / 60 * 4 / Sr, .9f, c.swell) / .9f;
        }
      }
      if (manual && f == 0) { rising = true; trigPulse = PulseLen; view.trigLed = 1; manual = false; }
      if (clockPulse > 0) --clockPulse;
      if (trigPulse > 0) --trigPulse;
      // the three envelopes: a 1 ms rise, an exponential fall
      if (rising) {
        envV = std::min(1.f, envV + atk); envP = std::min(1.f, envP + atk); envC = std::min(1.f, envC + atk);
        if (envV >= 1 && envP >= 1 && envC >= 1) rising = false;
      } else { envV *= coefV; envP *= coefP; envC *= coefC; }
      // the oscillator (PITCH, its envelope added in Hz)
      const float inc = std::min((baseHz + envP * pAmtHz) * (1 / Sr), .45f);
      phase += inc; if (phase >= 1) phase -= 1;
      const float ph = float(phase);
      float o;
      if (square) { float h2 = ph + .5f; if (h2 >= 1) h2 -= 1; o = (ph < .5f ? 1.f : -1.f) + blep(ph, inc) - blep(h2, inc); }
      else o = 2 * ph - 1 - blep(ph, inc);
      if (effect == BeSecondOsc) {
        const float inc2 = std::min(inc * osc2, .45f);
        phase2 += inc2; if (phase2 >= 1) phase2 -= 1;
        const float q = float(phase2);
        float o2;
        if (square) { float h2 = q + .5f; if (h2 >= 1) h2 -= 1; o2 = (q < .5f ? 1.f : -1.f) + blep(q, inc2) - blep(h2, inc2); }
        else o2 = 2 * q - 1 - blep(q, inc2);
        const float w = .5f * kv[BpFxMix];   // mixed at 50 % (the MIX takes it away)
        o = o * (1 - w) + o2 * w;
      }
      // the mixer: the oscillator against the noise (or what the INPUT is fed: the clock's pulses, or nothing)
      noise ^= noise << 13; noise ^= noise >> 17; noise ^= noise << 5;
      const float src = clockInput ? (clockPulse > 0 ? .8f : -.8f) : deadInput ? 0.f : float(int32_t(noise)) * (1.f / 2147483648.f);
      const float m = o + (src - o) * noiseMix;
      // the filter: a fixed drive at its input, a state-variable core whose band state is held back as it sings
      const float x = fastTanh(m * drive) + float(int32_t(noise) >> 16) * 3e-9f;
      const float v3 = x - ic2, v1 = a1 * ic1 + a2 * v3, v2 = ic2 + a2 * ic1 + a3 * v3;
      ic1 = 2 * v1 - ic1; ic2 = 2 * v2 - ic2;
      if (ic1 > 1.5f || ic1 < -1.5f) ic1 = 1.5f * fastTanh(ic1 * (1 / 1.5f));
      float y = hp ? x - rk * v1 - v2 : v2;
      y = clampf(y, -4.f, 4.f);
      // the RUST / CORROSION section, or the effect put in its place
      switch (effect) {
      case BeDistortion: {
        float d = crunch(y * dGain);
        if (rust) { holdPhase += holdRate; if (holdPhase >= 1) { holdPhase -= std::floor(holdPhase); held = d; } d = held; }
        y += (d - y) * kv[BpFxMix];
        break;
      }
      case BePhaser: {
        const int stages = rust ? 8 : 4;
        float s = y + fb * (rust ? .7f : 0.f);
        for (int k = 0; k < stages; ++k) { const float o2 = apA * s + apZ[k]; apZ[k] = s - apA * o2; s = o2; }
        fb = s;
        y += (.5f * (y + s) - y) * kv[BpFxMix];
        break;
      }
      case BeFlanger: case BeChorus: {
        const double phd = (frame0 + f) / cycle;
        const float lfo = .5f + .5f * sine(float(phd - std::floor(phd)));
        float wet;
        auto tap = [&](float ms) {
          const float d = std::min(ms * .001f * Sr, 2040.f);
          const float r = float(dlAt) - d + 2048.f;
          const int i = int(r);const float fr = r - float(i);
          return dl[size_t(i & 2047)] * (1 - fr) + dl[size_t((i + 1) & 2047)] * fr;
        };
        if (effect == BeFlanger) {
          const float t = tap(rust ? .3f + 6.7f * lfo : 1.f + 2.f * lfo);
          dl[size_t(dlAt)] = y + t * (rust ? .85f : .3f);
          wet = .5f * (y + t);
        } else {
          const float t1 = tap(rust ? 10.f + 12.f * lfo : 14.f + 4.f * lfo);
          const float t2 = rust ? tap(20.f + 16.f * (1 - lfo)) : t1;
          dl[size_t(dlAt)] = y;
          wet = rust ? .4f * y + .3f * (t1 + t2) : .5f * (y + t1);
        }
        dlAt = (dlAt + 1) & 2047;
        y += (wet - y) * kv[BpFxMix];
        break;
      }
      default: break;
      }
      // VOLUME: the envelope, the level, the asymmetric clip; a DC block after it
      hard += (hardTo - hard) * .02f;   // (this hit's share of the swell)
      const float v = asym(y * envV * volGain * hard);
      dcY = v - dcX + .995f * dcY; dcX = v;
      // measured by ear: a kick's lows count for less, so the leveller leaves it its weight; how bright the drum is
      lowTone += (dcY - lowTone) * .0309f;   // (about 220 Hz)
      { const float heard = dcY - .65f * lowTone, high = dcY - lowTone;
        ms += (heard * heard - ms) * (1 / (.3f * Sr)); allMs += (dcY * dcY - allMs) * (1 / (.3f * Sr)); highMs += (high * high - highMs) * (1 / (.3f * Sr)); }
      trimNow += (trim - trimNow) * .002f;
      const float outv = clampf(dcY * .58f * trimNow, -.98f, .98f);
      out[f] = outv;
      peak = std::max(peak, std::fabs(outv));
    }
  }
  if (!std::isfinite(ic1) || !std::isfinite(ic2) || !std::isfinite(dcY)) { ic1 = ic2 = dcX = dcY = fb = ms = allMs = highMs = lowTone = 0; trim = trimNow = 1; for (auto &z : apZ) z = 0; std::fill(std::begin(dl), std::end(dl), 0.f); for (int f = 0; f < n; ++f) out[f] = 0; }
  // the level found again when it runs dense and loud (a drone, a wall): down quickly, up slowly; a hit never touches it
  { const float want = std::min(1.f, .22f / std::sqrt(ms + 1e-9f)) * (1.f - .4f * clampf((highMs + 1e-7f) / (allMs + 2e-7f), 0, 1)); trim += (want - trim) * (want < trim ? .3f : .01f); }
  // ---- what the screens and the other rows see
  sig.level = std::max(peak, sig.level * .9f); sig.env = envV;
  view.volume = envV; view.pitch = envP; view.cutoff = envC; view.modNow = modRaw * kv[BpModAmount]; view.out = peak;
  view.trigLed *= .8f; view.clockLed *= .7f;
  if (len) {
    view.length = len;
    for (int i = 0; i < len; ++i) { float sk, md; bdsmStepValues(p, i, sk, md); view.steps[size_t(i)] = int8_t(sk < skips ? 0 : md * kv[BpModAmount] > .5f ? 2 : 1); view.mod[size_t(i)] = md; }
    if (view.step >= len) view.step = -1;
  } else {
    view.length = 16;
    for (int i = 0; i < 16; ++i) { const int h = (historyAt + i) % 16; view.steps[size_t(i)] = history[size_t(h)]; view.mod[size_t(i)] = historyMod[size_t(h)]; }
    view.step = clocked ? 15 : -1;
  }
}
} // namespace amalthea
