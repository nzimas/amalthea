// BYTEME's voice (byteme.hpp): BITSTREAM on DRUMATIC's clock, playing the twelve generated sounds through twelve
// samplers the way Relic Waves' SunVox Sampler plays them (docs/BYTEME-DECODE.md section 6): 4-point spline, forward
// or ping-pong loops, the instrument's volume envelope on its tick clock (Relic's ENVELOPE stretches the tick), the
// fadeout after the key is let go, the slow instrument vibrato, the anticlick. Each hit holds its key for the STATE's
// GATE. Then, as Relic's chain: a DC block, VOLUME and the sin() saturator; the REVERB and ECHO sends go to the one
// RELIC FX bus (ByteFx, below), Relic's reverb branch and XEcho, shared by every BYTEME row.
//
// What makes it cheap: integers for the clock and the envelope, the gain worked out once a tick and ramped, one
// spline per voice per frame, nothing at all for a voice at rest; the bus runs once for all rows and sleeps when quiet.
#include "byteme.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <vector>
namespace amalthea {
namespace {
constexpr float Sr = 44100.f;
constexpr float Pi = 3.14159265358979f;
inline float clampf(float x, float a, float b) { return x < a ? a : x > b ? b : x; }
inline uint32_t mix32(uint32_t h) { h ^= h >> 16; h *= 0x85ebca6bu; h ^= h >> 13; h *= 0xc2b2ae35u; h ^= h >> 16; return h; }
// smp.sunsynth's volume envelope: (tick, level) up to the sustain at tick 6, then down to 0 at tick 24
constexpr int EnvAttack[7] = {0, 16384, 24576, 28672, 31232, 32256, 32768};
inline int envAt(int tick) { return tick <= 6 ? EnvAttack[tick < 0 ? 0 : tick] : tick >= 24 ? 0 : 32768 * (24 - tick) / 18; }
// the half-sine table SunVox's instrument vibrato reads (g_hsin_tab)
struct HalfSine { uint8_t t[256]; HalfSine() { for (int i = 0; i < 256; ++i) t[i] = uint8_t(std::lround(std::sin(i * Pi / 256.f) * 255.f)); } };
const HalfSine hsin;
// Relic's ENVELOPE slider (0 .. 1000) to the Sampler's tick scale: raw = (int)(v * 32768), scale = raw * 2048 >> 15
inline int tickScaleOf(float slider) {
  const float s = clampf(slider / 1000.f, 0, 1), v = 1.f - std::cbrt(1.f - s);
  return (int(v * 32768.f) * 2048) >> 15;
}
// samples per envelope tick at Relic's 125 BPM, speed-independent: max(64, 882 * scale / 128)
inline int tickLenOf(int scale) { return std::max(64, 882 * scale / 128); }
// a pad's pan in Relic: STEREO spreads four positions, repeating every four pads (0 .. 255, 128 the centre)
inline float relicPan(int pad, int stereo) {
  const int l1 = int(stereo * 20480 * .01f), l2 = l1 / 3, l3 = 16384 - l1 / 2;
  return float(((l3 + (pad & 3) * l2) * 256) >> 15);
}
} // namespace

void ByteVoice::render(const BytePatch &p, const ByteCtx &c, float *out, float *rev, float *echo, int n) {
  sig.hits = 0;
  std::fill(out, out + n * 2, 0.f);std::fill(rev, rev + n * 2, 0.f);std::fill(echo, echo + n * 2, 0.f);
  const ByteKit *kit = c.kit;
  // ---- a pad's sound swapped (a new CODE, ALG, a lock): what plays it fades out (the old kit is let go after)
  for (int k = 0; k < BytePads; ++k) {
    const ByteSound *now = kit ? kit->pad[size_t(k)].get() : nullptr;
    if (now == seen[size_t(k)]) continue;
    for (auto &s : v) if (s.on && s.snd == seen[size_t(k)] && !s.stopping) { s.stopping = true; s.click = s.clickLen; }
    seen[size_t(k)] = now;
  }
  // ---- the macros (an LFO's full swing): moves on the STATE playing
  const auto &M = c.macro;
  const int len = byteLength(p), direction = std::clamp(c.direction, 0, 18);
  BytePatch q = p;
  if (M[7] != 0) q.v[YpEvolve] = int16_t(std::clamp(int(q.v[YpEvolve] + std::lround(M[7] * 50)), 0, 100));
  const float rolls = c.noRatchets ? 0.f : clampf(c.ratchet, 0, 1);   // drill rolls: RATCHETS on only
  const uint32_t key = q.seed ^ uint32_t(q.v[YpGen] * 131 + q.v[YpForm] * 7 + q.v[YpA] * 1009 + q.v[YpB] * 9176 + q.v[YpEvolve] * 31337 + q.v[YpLoop] * 777 + q.v[YpSource] * 55 + q.v[YpWander] * 3 + len * 11 + q.v[YpRotate] * 101)
                     ^ uint32_t(c.density * 1000) * 0x9e3779b9u ^ uint32_t(rolls * 1000) * 0x85ebca6bu;
  uint32_t stepsKey = 0;for (int i = 0; i < len; ++i) stepsKey = stepsKey * 31 + uint32_t(p.step[size_t(i)].state * 4 + p.step[size_t(i)].lock * 2 + p.step[size_t(i)].glide);
  auto stateOf = [&](int s) {
    std::array<float, ByteStateParams> x{};
    for (int k = 0; k < ByteStateParams; ++k) x[size_t(k)] = p.st[size_t(std::clamp(s, 0, ByteStates - 1))][size_t(k)];
    return x;
  };
  if (!curSet) { cur = stateOf(0); curSet = true; }
  // ---- the clock: this render's steps (a state recalled, a hit struck)
  struct Ev { int at;float vel;int state;bool glide, hit;double stepLen;int pad; };
  constexpr int EvMax = 96;
  Ev ev[EvMax];int evN = 0;
  const bool clocked = c.running && c.frame >= 0;
  double stepLenNow = 60.0 / std::max(1.f, c.bpm) / 4.0 * Sr / std::max(.01f, c.clock);
  if (clocked) {
    const double p0f = c.frame, p1 = p0f + n, stepLen = stepLenNow;
    const double swing = (c.clock == 1 || c.clock == .5f) ? clampf(c.swing, 0, .9f) * .5 * stepLen : 0;
    if (c.rewind) { lastStep = -(1LL << 62); pendN = 0; }
    if (lastStep > -(1LL << 61) && lastStepLen > 0 && stepLen != lastStepLen) lastStep = (long long)std::floor(double(lastStep) * lastStepLen / stepLen + 1e-6);
    lastStepLen = stepLen;
    if (lastStep > -(1LL << 61) && double(lastStep) * stepLen > p1 + stepLen) { lastStep = -(1LL << 62); pendN = 0; }
    {   // the hits held over from the last renders, now due
      int m = 0;
      for (int i = 0; i < pendN; ++i) {
        const auto &q2 = pend[size_t(i)];
        if (q2.at < p1) { if (evN < EvMax) ev[evN++] = {std::clamp(int(q2.at - p0f), 0, n - 1), q2.vel, q2.state, q2.glide, q2.hit, q2.len, -1}; }
        else if (q2.at < p1 + stepLen * 8) pend[size_t(m++)] = q2;
      }
      pendN = m;
    }
    if (walkSeed != p.seed || direction != walkDirection) { amalthea_walk_start(&walk, p.seed ^ 0x51ed27u); walkDirection = direction; walkSeed = p.seed; }
    for (long long st = (long long)std::floor((p0f - swing) / stepLen) - 1; double(st) * stepLen < p1; ++st) {
      const double t = double(st) * stepLen + ((st & 1) ? swing : 0.0);
      if (t < p0f || t >= p1 || st <= lastStep) continue;
      lastStep = st;
      const int at = direction == 0 ? int(((st % len) + len) % len) : std::clamp(amalthea_walk_next(&walk, direction, len), 0, len - 1);
      view.step = at;
      long long play[2];double later[2];
      const int plays = turns.map(st, len, c.complexity, play, later);
      bool any = false;
      for (int k = 0; k < plays; ++k) {
        const long long ps = play[k];
        const int slot = direction == 0 ? int(((ps % len) + len) % len) : int(((at + (ps - st)) % len + len) % len);
        const long long pn = ps >= 0 ? ps / len : (ps - len + 1) / len;
        if (pn != passNo || (key ^ stepsKey) != passKey) { pass = bytePassAt(q, pn, c.density, rolls); passNo = pn; passKey = key ^ stepsKey; }
        // the step's hits, each at its own time inside it (triplets, 32nds, off-beats); COMPLEXITY drops one now
        // and then, or fills an empty step
        const int h0 = pass.first[size_t(slot)], h1 = pass.first[size_t(slot + 1)];
        bool first = true;
        for (int j = h0; j < h1; ++j) {
          const auto &hh = pass.hit[size_t(j)];
          const bool play = c.complexity > 0 ? turns.flip(true, c.complexity) : true;
          const double when = t + (later[k] + double(hh.pos - float(slot))) * stepLen;
          const float vel = swellHit(p.seed, double(st) + later[k] + double(hh.pos - float(slot)), hh.vel, c.swell);
          const bool glide = first && p.step[size_t(slot)].glide, sound = play && !c.hush;
          if (when < p1) { if (evN < EvMax) ev[evN++] = {std::clamp(int(when - p0f), 0, n - 1), vel, hh.state, glide, sound, stepLen * hh.dur, -1}; }
          else if (pendN < 64) pend[size_t(pendN++)] = {when, vel, hh.state, glide, sound, stepLen * hh.dur};
          first = false;
        }
        if (h0 == h1 && c.complexity > 0 && !k && turns.fill(st, len, slot, c.complexity)) {
          const int at2 = std::clamp(int(t + later[k] * stepLen - p0f), 0, n - 1);
          if (evN < EvMax) ev[evN++] = {at2, .7f, pass.state[size_t(slot)], false, !c.hush, stepLen, -1};
        }
        any = true;
      }
      (void)any;
    }
  } else { lastStep = -(1LL << 62); walkDirection = -1; view.step = -1; pendN = 0; }
  if (!triggerSeen) { triggerSeen = true; seenTrigger = c.trigger; }
  else if (c.trigger != seenTrigger) { seenTrigger = c.trigger; if (evN < EvMax) ev[evN++] = {0, 1.f, stateNow, false, true, stepLenNow, std::clamp(c.triggerPad, 0, BytePads - 1)}; }
  std::stable_sort(ev, ev + evN, [](const Ev &a, const Ev &b) { return a.at < b.at; });

  // ---- block by block between the events
  const float volume = p.v[YpVolume] / 100.f;   // Relic's VOLUME (its Amplifier: 2.56 p of 256)
  const int stereo = p.v[YpStereo], transpose = p.v[YpTranspose] + c.transpose;
  float peak = 0;
  int e = 0;
  for (int f0 = 0; f0 < n;) {
    while (e < evN && ev[e].at <= f0) {
      const auto &h = ev[e++];
      // the STATE: snapped, or glided to over the step
      if (h.pad < 0 && h.state != stateNow) {
        stateNow = h.state; view.state = h.state;
        if (h.glide) {
          from = cur; to = stateOf(h.state); glideLen = glideLeft = std::max(1, int(h.stepLen));
          for (auto &s : v) if (s.on && !s.stopping) { s.follow = true; s.base[0] = cur[SpPitch]; s.base[1] = std::max(1.f, cur[SpLevel]); s.base[2] = cur[SpPan]; }
        } else { cur = stateOf(h.state); glideLeft = 0; for (auto &s : v) s.follow = false; }
      }
      if (!h.hit || !kit) continue;
      const int pad = h.pad >= 0 ? h.pad : std::clamp(int(cur[SpPad]), 0, BytePads - 1);
      const ByteSound *snd = kit->pad[size_t(pad)].get();
      if (!snd || snd->pcm.empty()) continue;
      // a free voice, else the oldest (released first): it fades out in a spare slot
      int vi = -1;
      for (int i = 0; i < ByteVoices; ++i) if (!v[i].on) { vi = i; break; }
      if (vi < 0) {
        vi = 0;
        for (int i = 1; i < ByteVoices; ++i) { const bool a = !v[i].keyDown, b = !v[vi].keyDown; if ((a && !b) || (a == b && v[i].age < v[vi].age)) vi = i; }
        for (int sp = ByteVoices; sp < ByteVoices + 2; ++sp) if (!v[sp].on || sp == ByteVoices + 1) { v[sp] = v[vi]; v[sp].stopping = true; v[sp].click = v[sp].clickLen; v[sp].follow = false; break; }
      }
      auto &s = v[vi];
      s = ByteSampler{};
      s.snd = snd; s.pad = pad; s.age = ++started; s.on = true; s.keyDown = true;
      s.vel = clampf(h.vel, 0, 1);
      s.pitchBase = cur[SpPitch] + M[0] * 12.f;
      s.note = float(48 + pad + transpose) + s.pitchBase;
      s.lvl = clampf(cur[SpLevel] / 100.f + M[1] * .5f, 0, 1);
      s.pan = clampf(relicPan(pad, stereo) + (cur[SpPan] + M[4] * 50.f) * 1.28f, 0, 255);
      s.rev = clampf(cur[SpReverb] / 100.f + M[5] * .5f, 0, 1);
      { const float a = clampf(cur[SpEcho] / 100.f + M[6] * .5f, 0, 1); s.echo = a * a * .5f; }
      s.tickScale = tickScaleOf(cur[SpEnvelope] + M[2] * 500.f); s.tickLen = tickLenOf(s.tickScale);
      s.tick = 0; s.tickPos = 0; s.gFrom = 0; s.gTo = 0;
      { const float gate = std::exp2((clampf(cur[SpGate] + M[3] * 50.f, 0, 100) - 50) / 50.f * 3.f) * .5f; s.gateLeft = std::max(1, int(gate * h.stepLen)); }
      s.click = 0; s.clickLen = 32;
      view.padLed[size_t(pad)] = 1; view.trigLed = 1;
      if (sig.hits < 16) { sig.at[size_t(sig.hits)] = std::max(0.0, c.frame) + f0; sig.velocity[size_t(sig.hits)] = s.vel; ++sig.hits; }
    }
    int f1 = e < evN ? std::min(n, std::max(f0 + 1, ev[e].at)) : n;
    // the glide, once per block
    if (glideLeft > 0) {
      const int m = f1 - f0;glideLeft = std::max(0, glideLeft - m);
      const float k = 1.f - float(glideLeft) / float(glideLen);
      for (int i = 0; i < ByteStateParams; ++i) cur[size_t(i)] = i == SpPad ? to[size_t(i)] : from[size_t(i)] + (to[size_t(i)] - from[size_t(i)]) * k;
    }
    for (auto &s : v) {
      if (!s.on) continue;
      const ByteSound &snd = *s.snd;
      const int16_t *pcm = snd.pcm.data();const int N = int(snd.pcm.size());
      const int ls = std::clamp(snd.loopStart, 0, N - 1), le = std::clamp(snd.loopStart + snd.loopLen, ls + 1, N), ll = le - ls;
      const bool pingpong = snd.loopType == 2;
      float note = s.note, lvlMul = 1, panNow = s.pan;
      if (s.follow) { note += cur[SpPitch] - s.base[0]; lvlMul = cur[SpLevel] / s.base[1]; panNow = clampf(s.pan + (cur[SpPan] - s.base[2]) * 1.28f, 0, 255); }
      const float panQ = 16384.f + (panNow - 128.f) * 128.f;
      const float lp = std::min(32768.f - panQ, 16384.f) / 16384.f, rp = std::min(panQ, 16384.f) / 16384.f;
      const float g0 = s.lvl * lvlMul * s.vel;
      float *o = out + f0 * 2, *ro = rev + f0 * 2, *eo = echo + f0 * 2;
      double pos = s.pos;bool back = s.back;
      double inc = double(snd.rate) / double(Sr) * double(std::exp2((note - 60.f + s.vib / 3072.f) / 12.f));
      for (int f = f0; f < f1; ++f) {
        // a tick: the envelope (and the fadeout once the key is up), the vibrato
        if (s.tickPos == 0) {
          s.gFrom = s.gTo;
          if (s.keyDown && s.tick >= 6) s.tick = 6;   // (the sustain)
          int env = envAt(s.tick);
          if (!s.keyDown) { s.fade -= 5200; if (s.fade <= 0) { s.fade = 0; } }
          s.gTo = float(env) / 32768.f * float(s.fade) / 65536.f;
          if (!s.keyDown && (s.fade <= 0 || s.tick >= 24)) s.gTo = 0;
          int vp = s.vibPos;int vb = (hsin.t[vp & 255] * 4) >> 8;if (vp > 0) vb = -vb;
          s.vib = float(vb * 4);
          s.vibPos += 2; if (s.vibPos > 255) s.vibPos -= 512;
          ++s.tick;
          inc = double(snd.rate) / double(Sr) * double(std::exp2((note - 60.f + s.vib / 3072.f) / 12.f));
        }
        if (++s.tickPos >= s.tickLen) {
          s.tickPos = 0;
          if (!s.keyDown && s.tick > 1 && s.gTo <= 0 && s.gFrom <= 0) { s.on = false; break; }
        }
        if (s.keyDown && --s.gateLeft <= 0) { s.keyDown = false; }
        float g = s.gFrom + (s.gTo - s.gFrom) * (float(s.tickPos) / float(s.tickLen));
        // the anticlick: in at the start, out when stolen or swapped
        if (s.stopping) { if (s.click <= 0) { s.on = false; break; } g *= float(s.click--) / float(s.clickLen); }
        else if (s.click < s.clickLen) g *= float(++s.click) / float(s.clickLen);
        // the play head: spline between four samples, the loop folded in
        const int i0 = int(pos);const float t = float(pos - double(i0));
        auto at = [&](int i) {
          if (i >= le) i = pingpong ? 2 * le - 1 - i : ls + (i - le) % ll;
          else if (back && i < ls) i = 2 * ls - 1 - i;
          return float(pcm[std::clamp(i, 0, N - 1)]) * (1.f / 32768.f);
        };
        const float a0 = at(i0 - 1), a1 = at(i0), a2 = at(i0 + 1), a3 = at(i0 + 2);
        const float y = a1 + .5f * t * ((a2 - a0) + t * ((2.f * a0 - 5.f * a1 + 4.f * a2 - a3) + t * (3.f * (a1 - a2) + a3 - a0)));
        const float sig2 = y * g * g0;
        const float L = sig2 * lp, R = sig2 * rp;
        o[0] += L; o[1] += R; ro[0] += L * s.rev; ro[1] += R * s.rev; eo[0] += L * s.echo; eo[1] += R * s.echo;
        o += 2; ro += 2; eo += 2;
        // on: the sample's own rate at note 60 (the vibrato's pitch with it, once a tick), the loop
        if (!back) { pos += inc; if (pos >= le) { if (pingpong) { pos = 2.0 * le - pos; back = true; } else pos -= ll * std::floor((pos - ls) / ll); } }
        else { pos -= inc; if (pos < ls) { pos = 2.0 * ls - pos; back = false; } }
      }
      s.pos = pos; s.back = back;
    }
    f0 = f1;
  }
  // ---- Relic's chain on the row: DC block (5 Hz), VOLUME, the sin() saturator; the sends after VOLUME
  const float R5 = 1.f - 2.f * Pi * 5.f / Sr;
  for (int f = 0; f < n; ++f)
    for (int ch = 0; ch < 2; ++ch) {
      const float x = out[f * 2 + ch];
      const float y = x - dcX[ch] + R5 * dcY[ch];dcX[ch] = x; dcY[ch] = y;
      const float o = std::sin(clampf(y * volume, -8.f, 8.f));
      out[f * 2 + ch] = o; peak = std::max(peak, std::fabs(o));
      rev[f * 2 + ch] *= volume; echo[f * 2 + ch] *= volume;
    }
  if (!std::isfinite(dcY[0]) || !std::isfinite(dcY[1])) { dcX[0] = dcX[1] = dcY[0] = dcY[1] = 0; std::fill(out, out + n * 2, 0.f); }
  // ---- what the screens and the other rows see
  for (auto &l : view.padLed) l *= .85f;
  view.trigLed *= .8f; view.out = peak;
  sig.level = std::max(peak, sig.level * .9f);
  float env = 0;for (const auto &s : v) if (s.on) env = std::max(env, s.gTo * s.lvl);
  sig.env = env;
  view.length = len;
  if (passNo == LLONG_MIN || passKey != (key ^ stepsKey)) { pass = bytePassAt(q, passNo == LLONG_MIN ? 0 : passNo, c.density, rolls); if (passNo == LLONG_MIN) passNo = 0; passKey = key ^ stepsKey; }
  for (int i = 0; i < ByteLoopMax; ++i) view.steps[size_t(i)] = int8_t(i >= len ? -1 : (pass.hits >> i & 1) ? pass.state[size_t(i)] + ((pass.accents >> i & 1) ? 8 : 0) : -1);
  if (!clocked || view.step >= len) view.step = -1;
}

// ---- the RELIC FX bus: Relic Waves' reverb branch and its XEcho (docs/BYTEME-DECODE.md section 7), once for all rows
namespace {
struct OnePole3Band {   // SunVox's EQ: two cascades of four one-pole lowpasses (1 kHz, 5 kHz), the input 3 samples late
  float f1[4]{}, f2[4]{}, d[3]{};float lf = 2 * std::sin(Pi * 1000 / Sr), hf = 2 * std::sin(Pi * 5000 / Sr);
  float run(float x, float low, float mid, float high) {
    f1[0] += lf * (x - f1[0]); f1[1] += lf * (f1[0] - f1[1]); f1[2] += lf * (f1[1] - f1[2]); f1[3] += lf * (f1[2] - f1[3]);
    f2[0] += hf * (x - f2[0]); f2[1] += hf * (f2[0] - f2[1]); f2[2] += hf * (f2[1] - f2[2]); f2[3] += hf * (f2[2] - f2[3]);
    const float l = f1[3], h = d[2] - f2[3], m = d[2] - (h + l);
    d[2] = d[1]; d[1] = d[0]; d[0] = x;
    return l * low + m * mid + h * high;
  }
};
struct Vibrato {   // a modulated delay: the read point sweeps back up to amp/256 of a 40 ms buffer, linear between samples
  std::vector<float> buf = std::vector<float>(size_t(Sr / 25) + 2);int w = 0;double ph = 0;float amp, hz;
  Vibrato(float a, float f) : amp(a), hz(f) {}
  float run(float x, double phase) {
    const int B = int(buf.size()) - 2;buf[size_t(w)] = x;
    const float a = (std::sin(2 * Pi * float(phase)) + 1) * .5f, back = a * float(B) * amp / 256.f;
    float rp = float(w) - back;if (rp < 0) rp += float(B);
    const int i = int(rp);const float t = rp - float(i);
    const float y = buf[size_t(i)] * (1 - t) + buf[size_t((i + 1) % B)] * t;
    if (++w >= B) w = 0;
    return y;
  }
};
struct Echo { std::vector<float> buf;int p = 0; float run(float x, float fb) { const float v = buf[size_t(p)];buf[size_t(p)] = v * fb + x;if (++p >= int(buf.size())) p = 0;return v * .5f; } };
} // namespace
struct ByteFx::Impl {
  // the reverb branch
  float dcX[2]{}, dcY[2]{};
  Vibrato vib{32, 22 / 64.f};double vibPh = 0;
  std::vector<float> pre = std::vector<float>(size_t(.170f * Sr) + 1);int preW = 0;
  OnePole3Band eq;
  static constexpr int CombL[8] = {2232, 2376, 2554, 2712, 2844, 2982, 3114, 3234}, ApL[4] = {1112, 882, 682, 450};
  std::vector<float> comb[2][8], ap[2][4];int combP[2][8]{}, apP[2][4]{};float fs[2][8]{};float rdcX = 0, rdcY = 0;
  // XEcho
  Vibrato xvib[2] = {{6, 81 / 64.f}, {6, 81 / 64.f}};double xvibPh = 0;
  Echo echo[3][2];double lfoPh[3]{};
  OnePole3Band eq2[2];
  double nb1[2]{}, nb2[2]{}, na1[2]{}, na2[2]{}, nx1[2]{}, nx2[2]{}, ny1[2]{}, ny2[2]{};double notchPh = 0;int notchAt = 0;
  double b0 = 1, b1 = 0, b2 = 1, a1 = 0, a2 = 0;
  int quietFor = 1 << 30;
  Impl() {
    for (int c = 0; c < 2; ++c) {
      for (int i = 0; i < 8; ++i) comb[c][i].assign(size_t(CombL[i] + c * 46), 0.f);
      for (int i = 0; i < 4; ++i) ap[c][i].assign(size_t(ApL[i] + c * 46), 0.f);
    }
    const float d[3] = {158 / 256.f, 89 / 256.f, 123 / 256.f};
    for (int k = 0; k < 3; ++k) for (int c = 0; c < 2; ++c) echo[k][c].buf.assign(size_t(Sr * d[k]), 0.f);
  }
};
constexpr int ByteFx::Impl::CombL[8];
constexpr int ByteFx::Impl::ApL[4];
ByteFx::ByteFx() : impl(std::make_unique<Impl>()) {}
ByteFx::~ByteFx() = default;
bool ByteFx::quiet() const { return impl->quietFor > int(Sr) * 20; }
void ByteFx::render(const float *rev, const float *echoIn, float *out, int n, float reverb, float echoP) {
  auto &m = *impl;
  bool input = false;for (int f = 0; f < n * 2; ++f) if (rev[f] != 0 || echoIn[f] != 0) { input = true; break; }
  const float aE = (echoP / 100.f) * (echoP / 100.f);
  if (input) m.quietFor = 0; else m.quietFor += n;
  if (m.quietFor > int(Sr) * 20 && aE < .9f) return;   // (asleep: the tails have long died)
  // the reverb's feedback and damping: Relic's REVERB
  const float a = clampf(reverb / 100.f, 0, 1);
  const int ctlFb = int(a * 256), ctlDamp = int(256 - a * 224);
  const float fb = (float(ctlFb * 71) / 256.f + 179.f) / 256.f;
  const float lpHz = float((256 - ctlDamp) * 128 + 128), dt = 1.f / Sr;
  float damp1 = dt / (1.f / (2 * Pi * lpHz) + dt);damp1 = std::round(damp1 * 256.f) / 256.f;
  const float wet = 12.f / 256.f * 4.f / 16.f;
  const float R5 = 1.f - 2.f * Pi * 5.f / Sr;
  const double vibInc = (22 / 64.0) / Sr, xvibInc = (81 / 64.0) / Sr, lfoInc[3] = {57 / 64.0 / Sr, 155 / 64.0 / Sr, 87 / 64.0 / Sr}, notchInc = .34 / Sr;
  const int preLen = int(m.pre.size());
  for (int f = 0; f < n; ++f) {
    // ---- the reverb branch: DC block, mono, vibrato, 170 ms, EQ (no lows, high 180), the reverb
    float mono = 0;
    for (int c = 0; c < 2; ++c) { const float x = rev[f * 2 + c], y = x - m.dcX[c] + R5 * m.dcY[c]; m.dcX[c] = x; m.dcY[c] = y; mono += y; }
    mono *= .5f;
    float v = m.vib.run(mono, m.vibPh);m.vibPh += vibInc; if (m.vibPh >= 1) m.vibPh -= 1;
    const float dl = m.pre[size_t(m.preW)];m.pre[size_t(m.preW)] = v;if (++m.preW >= preLen) m.preW = 0;
    float in = m.eq.run(dl, 0.f, 1.f, 180.f / 256.f);
    { const float y = in - m.rdcX + R5 * m.rdcY; m.rdcX = in; m.rdcY = y; in = y; }
    float rv[2];
    for (int c = 0; c < 2; ++c) {
      float sum = 0;
      for (int i = 0; i < 8; ++i) {
        auto &b = m.comb[c][i];int &p = m.combP[c][i];
        const float o = b[size_t(p)];
        m.fs[c][i] = o * damp1 + m.fs[c][i] * (1 - damp1);
        b[size_t(p)] = in + m.fs[c][i] * fb;
        if (++p >= int(b.size())) p = 0;
        sum += o;
      }
      for (int i = 0; i < 4; ++i) {
        auto &b = m.ap[c][i];int &p = m.apP[c][i];
        const float bo = b[size_t(p)], o = -sum + bo;
        b[size_t(p)] = sum + bo * .5f;
        if (++p >= int(b.size())) p = 0;
        sum = o;
      }
      rv[c] = sum * wet;
    }
    // ---- XEcho: vibrato, three echoes panned by their own LFOs, EQ2, the sweeping notch
    float ex[2] = {0, 0};
    float xi[2];for (int c = 0; c < 2; ++c) xi[c] = m.xvib[c].run(echoIn[f * 2 + c], m.xvibPh);
    m.xvibPh += xvibInc; if (m.xvibPh >= 1) m.xvibPh -= 1;
    for (int k = 0; k < 3; ++k) {
      const float o0 = m.echo[k][0].run(xi[0], aE), o1 = m.echo[k][1].run(xi[1], aE);
      const float th = float(m.lfoPh[k]) * 2 * Pi;
      const float gl = 1 - (1 + std::sin(th + Pi * .5f)) * .5f, gr = 1 - (1 + std::sin(th + Pi)) * .5f;
      ex[0] += o0 * gl; ex[1] += o1 * gr;
      m.lfoPh[k] += lfoInc[k]; if (m.lfoPh[k] >= 1) m.lfoPh[k] -= 1;
    }
    if (m.notchAt-- <= 0) {   // (the notch's coefficients every 32 frames)
      m.notchAt = 32;
      const double fc = std::clamp(11025.0 + 10900.0 * std::sin(2 * 3.141592653589793 * m.notchPh), 40.0, 21000.0);
      const double w0 = 2 * 3.141592653589793 * fc / Sr, al = std::sin(w0) / 2.0, cs = std::cos(w0), a0 = 1 + al;
      m.b0 = 1 / a0; m.b1 = -2 * cs / a0; m.b2 = 1 / a0; m.a1 = -2 * cs / a0; m.a2 = (1 - al) / a0;
    }
    m.notchPh += notchInc; if (m.notchPh >= 1) m.notchPh -= 1;
    for (int c = 0; c < 2; ++c) {
      const double x = m.eq2[c].run(ex[c], 0.f, 197.f / 256.f, 1.f);
      const double y = m.b0 * x + m.b1 * m.nx1[c] + m.b2 * m.nx2[c] - m.a1 * m.ny1[c] - m.a2 * m.ny2[c];
      m.nx2[c] = m.nx1[c]; m.nx1[c] = x; m.ny2[c] = m.ny1[c]; m.ny1[c] = std::isfinite(y) ? y : 0;
      ex[c] = float(m.ny1[c]);
    }
    // ---- the returns, through Relic's sin() saturator
    for (int c = 0; c < 2; ++c) out[f * 2 + c] += std::sin(clampf(rv[c] + ex[c], -8.f, 8.f));
  }
}
} // namespace amalthea
