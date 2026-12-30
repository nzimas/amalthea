// GLEETCH's voice (gleetch.hpp): one Ephemere part on DRUMATIC's clock. The signal path is Ephemere's own, sample for
// sample (EphemereSynthVoice::renderNextBlock): a sine modulator whose pitch is pushed by a sine fed back (MODE 1 the
// carrier's, MODE 2 its own), swinging a sine carrier by FM (up to 3 kHz) and by the pitch envelope (from the carrier
// up toward 3 kHz, by DEPTH); the carrier into a state-variable filter whose band integrator saturates, its cutoff
// opened by the pitch envelope or the amp envelope (FILTER ENV); the amp envelope (attack, then release, each a power
// curve: the SNAPs), the velocity if it is tracked and RANDOM VELOCITY's share, DRIVE into a saturation, a DC block,
// then LEVEL. A hit restarts the sines and both envelopes; the filter and the feedback ring on from the last hit, as
// Ephemere's do. RANDOM: each hit moves the ranged knobs, upward or downward, by its own draw (keyed to its place in
// the loop).
//
// What makes it cheap: floats, a polynomial sine, rational saturations, the amp envelope worked out exactly every 16
// frames and drawn straight between (its pow at the nodes only), the pitch envelope by a fast power, the filter's
// tangent by a Pade fraction (once a block when its cutoff stands still).
#include "gleetch.hpp"
#include "rhythm_feel.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
namespace amalthea {
namespace {
constexpr float Sr = 44100.f;
constexpr float Pi = 3.14159265358979f;
constexpr int Ctl = 16;   // frames between control updates
inline float clampf(float x, float a, float b) { return x < a ? a : x > b ? b : x; }
// tanh, near enough: x (27 + x^2) / (27 + 9 x^2), +-1 beyond +-3
inline float sat(float x) { if (x > 3.f) return 1.f; if (x < -3.f) return -1.f; const float x2 = x * x; return x * (27.f + x2) / (27.f + 9.f * x2); }
// sin(2 pi ph), ph any real: a parabola and its correction (error about 0.001)
inline float sine(float ph) { const float t = ph - std::floor(ph + .5f), y = 8.f * t * (1.f - 2.f * std::fabs(t)); return y + .225f * (y * std::fabs(y) - y); }
// tan(w) for 0 .. 1.3 (the filter's): Pade's (15 w - w^3) / (15 - 6 w^2)
inline float tanw(float w) { w = std::min(w, 1.45f); const float w2 = w * w; return w * (15.f - w2) / (15.f - 6.f * w2); }
inline uint32_t mix32(uint32_t h) { h ^= h >> 16; h *= 0x85ebca6bu; h ^= h >> 13; h *= 0xc2b2ae35u; h ^= h >> 16; return h; }
// x^c for 0 <= x <= 1, c >= 0 (the pitch envelope, every frame): 2^(c log2 x), each by its bits and a cubic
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
// the amp envelope at frame n of a hit: its attack while the counter is at most the attack, then its release from 1;
// -1 when it has ended
inline float ampAt(float n, float att, float ca, float rel, float cr) {
  if (att > 0) { if (n <= att) return std::pow(n / att, ca); n -= std::floor(att) + 1; }
  if (rel <= 0 || n > rel) return -1;
  return std::pow(1 - n / rel, cr);
}
} // namespace

void GleetchVoice::render(const GleetchPatch &p0, const GleetchCtx &c, float *out, int n) {
  sig.hits = 0;
  // ---- the knobs, with the MOD MATRIX's macros (an LFO's full swing moves a knob half its travel each way)
  GleetchPatch p = p0;
  {
    auto move = [&](int k, float m) { p.v[size_t(k)] = int16_t(std::clamp(int(std::lround(p.v[size_t(k)] + m * .5f * GleetchKnob)), 0, GleetchKnob)); };
    auto note = [&](int k, float m) { p.v[size_t(k)] = int16_t(std::clamp(int(p.v[size_t(k)]) + int(std::lround(m * 12)), 0, 127)); };
    for (int m = 0; m < GleetchMacros; ++m) {
      const float x = c.macro[size_t(m)];
      if (x == 0) continue;
      switch (m) {
      case 0: move(GpCarrier, x * .5f); move(GpMod, x * .5f); note(GpCarrierNote, x); note(GpModNote, x); break;
      case 1: move(GpMod, x * .5f); note(GpModNote, x); break;
      case 2: move(GpFm, x); break;
      case 3: move(GpFeedback, x); break;
      case 4: move(GpCutoff, x); break;
      case 5: move(GpFilterEnv, x); break;
      case 6: move(GpRelease, x * .6f); move(GpPitchRelease, x * .6f); break;
      case 7: move(GpDrive, x); break;
      default: for (int k : {GpRatchet, GpGhost, GpJump}) move(k, x * .6f); break;
      }
    }
  }
  GleetchValues v;gleetchValues(p, v);
  // the ranged knobs' values (in Ephemere's order) and their ranges' ends
  float base[GleetchRanged], lo[GleetchRanged], hi[GleetchRanged], amt[GleetchRanged];
  {
    const float vals[GleetchRanged] = {v.tuned ? 0.f : v.carrier, v.tuned ? 0.f : v.mod, v.carrierNote, v.modNote, v.fm, v.feedback, v.attack, v.release,
                                       v.attackSnap, v.releaseSnap, v.cutoff, v.resonance, v.filterEnv, v.pitchDepth, v.pitchRelease, v.pitchSnap};
    for (int i = 0; i < GleetchRanged; ++i) {
      const int k = GleetchRangedParams[i];
      base[i] = vals[i];
      gleetchRangeLimits(k, lo[i], hi[i]);
      if (k == GpFeedback) hi[i] = .99f;
      amt[i] = p.range[size_t(k)] / float(GleetchKnob);
    }
  }
  const float levelTarget = v.level;
  if (level < 0) level = levelTarget;
  const float transpose = std::exp2(c.transpose / 12.f);
  const int len = gleetchLength(p), direction = std::clamp(c.direction, 0, 18);

  // ---- the clock: this render's hits (a roll's later hits wait in `pending`)
  struct Ev { int at;float velocity;int8_t jump;uint32_t key; };
  Ev ev[32];int evN = 0;
  auto add = [&](double t, double p0f, float vel, int8_t jump, uint32_t key) {
    if (t < p0f + n) { if (evN < 32) ev[evN++] = {std::clamp(int(t - p0f), 0, n - 1), vel, jump, key}; }
    else if (pendingN < 16) pending[pendingN++] = {t, vel, jump, key};
  };
  const bool clocked = c.running && c.frame >= 0;
  if (clocked) {
    const double p0f = c.frame, p1 = p0f + n;
    const float ratio = gleetchClockRatio(p.v[GpClock]);
    const double stepLen = 60.0 / std::max(1.f, c.bpm) / 4.0 * Sr / ratio;
    const double swing = (ratio == 1 || ratio == .5f) ? clampf(c.swing, 0, .9f) * .5 * stepLen : 0;
    if (c.rewind) { lastStep = -(1LL << 62); pendingN = 0; }
    // (the step's length changed: a SHUFFLE's source, HALF, DOUBLE: the last step's number kept on the clock)
    if (lastStep > -(1LL << 61) && lastStepLen > 0 && stepLen != lastStepLen) lastStep = (long long)std::floor(double(lastStep) * lastStepLen / stepLen + 1e-6);
    lastStepLen = stepLen;
    if (lastStep > -(1LL << 61) && double(lastStep) * stepLen > p1 + stepLen) { lastStep = -(1LL << 62); pendingN = 0; }   // (the transport went back)
    for (int i = 0; i < pendingN;) {   // a roll's hits that fall here
      if (pending[i].at < p1) { const auto q = pending[i]; pending[i] = pending[--pendingN]; if (q.at >= p0f - 1 && evN < 32) ev[evN++] = {std::clamp(int(q.at - p0f), 0, n - 1), q.velocity, q.jump, q.key}; }
      else ++i;
    }
    if (walkSeed != p.seed || direction != walkDirection) { amalthea_walk_start(&walk, p.seed ^ 0x51ed27u); walkDirection = direction; walkSeed = p.seed; }
    for (long long st = (long long)std::floor((p0f - swing) / stepLen) - 1; double(st) * stepLen < p1; ++st) {
      const double t = double(st) * stepLen + ((st & 1) ? swing : 0.0);
      if (t < p0f || t >= p1 || st <= lastStep) continue;
      lastStep = st;
      const int at = direction == 0 ? int(((st % len) + len) % len) : std::clamp(amalthea_walk_next(&walk, direction, len), 0, len - 1);
      view.step = at;
      // COMPLEXITY: now and then a bar plays up (rhythm_feel.hpp); RATCHETS off: never a roll
      long long play[2];double later[2];
      const int plays = turns.map(st, len, c.complexity, play, later);
      for (int k = 0; k < plays; ++k) {
        const long long ps = play[k];
        const int slot = direction == 0 ? int(((ps % len) + len) % len) : int(((at + (ps - st)) % len + len) % len);
        const long long pass = ps >= 0 ? ps / len : (ps - len + 1) / len;
        GleetchStep s = gleetchStepAt(p, slot, pass);
        const double tk = t + later[k] * stepLen;
        if (c.complexity > 0) {
          const bool was = s.kind != GkRest, now = turns.flip(was, c.complexity, 0);
          const bool fill = !k && turns.fill(st, len, slot, c.complexity);
          if (!now && !fill) continue;
          if (!was) { s.kind = GkGhost; s.velocity = fill ? .8f : .5f; s.roll = int8_t(fill && p.v[GpRatchet] > 0 ? 2 + int(turns.uni() * 2.f) : 1); s.key = mix32(uint32_t(ps) * 0x9e3779b9u ^ p.seed) | 1; }
        } else if (s.kind == GkRest) continue;
        s.velocity = swellHit(p.seed, double(st) + later[k], s.velocity, c.swell);
        const int roll = c.noRatchets ? 1 : std::max(1, int(s.roll));
        for (int j = 0; j < roll; ++j) {
          const float ramp = roll == 1 ? 1.f : s.rampUp ? .45f + .55f * float(j + 1) / float(roll) : 1.f - .55f * float(j) / float(roll);
          add(tk + double(j) * stepLen / roll, p0f, s.velocity * ramp, s.jump, mix32(s.key + uint32_t(j) * 0x9e3779b9u));
        }
      }
    }
  } else { lastStep = -(1LL << 62); pendingN = 0; walkDirection = -1; }
  if (!triggerSeen) { triggerSeen = true; seenTrigger = c.trigger; }
  else if (c.trigger != seenTrigger) { seenTrigger = c.trigger; if (evN < 32) ev[evN++] = {0, 1.f, 0, mix32(c.trigger * 0x2545f491u ^ p.seed)}; }
  std::sort(ev, ev + evN, [](const Ev &a, const Ev &b) { return a.at < b.at; });
  if (c.hush) evN = 0;   // (GATE)

  // ---- frame by frame, 16 at a time
  float peak = 0;
  int e = 0;
  const float glide16 = 1 - std::pow(.999f, float(Ctl));
  const float k2ms = Sr * .001f;
  for (int f0 = 0; f0 < n; f0 += Ctl) {
    int f1 = std::min(n, f0 + Ctl);
    // a hit inside this block: the block ends there, and the hit starts the next
    while (e < evN && ev[e].at <= f0) {
      const auto &h = ev[e++];
      int vi = 0;   // MONO: the one voice; POLY: a free one, else the oldest
      if (!v.mono) for (int q = 1; q < GleetchVoices; ++q) if ((!hit[q].on && hit[vi].on) || (hit[q].on == hit[vi].on && hit[q].age < hit[vi].age)) vi = q;
      auto &H = hit[vi];H.age = ++hitsStarted;
      uint32_t r = h.key | 1;
      auto u = [&] { r = mix32(r + 0x9e3779b9u); return float(r >> 8) * (1.f / 16777216.f); };
      H.velGain = clampf(1 - u() * v.randomVel, 0, 1);
      for (int i = 0; i < GleetchRanged; ++i) {   // RANDOM: one-sided, a share of the way to the end, this hit's own
        const float a = std::fabs(amt[i]);
        H.off[i] = 0;
        if (a <= .01f) continue;
        const float U = u();
        H.off[i] = amt[i] >= 0 ? (hi[i] - base[i]) * a * U : -(base[i] - lo[i]) * a * U;
      }
      auto at = [&](int i) { return base[i] + H.off[i]; };
      H.velocity = clampf(h.velocity, 0, 1); H.pitch = transpose * std::exp2(h.jump / 12.f);
      H.att = std::max(0.f, at(6)) * k2ms; H.rel = std::max(1.f, at(7)) * k2ms;
      H.attSnap = at(8) > 0 ? at(8) : v.attackSnap; H.relSnap = at(9) > 0 ? at(9) : v.releaseSnap;
      H.prel = std::max(1.f, at(14)) * k2ms; H.pSnap = at(15) > 0 ? at(15) : v.pitchSnap;
      H.cut = clampf(at(10), 40, 18000); H.res = clampf(at(11), 0, 1);
      H.pc = H.pm = 0; H.dcX = H.dcY = 0; H.n = H.pn = 0; H.release = false; H.pitchOn = true; H.on = true;
      view.trigLed = 1;
      if (sig.hits < 16) { sig.at[size_t(sig.hits)] = std::max(0.0, c.frame) + f0 + (h.at - f0); sig.velocity[size_t(sig.hits)] = H.velocity; ++sig.hits; }
    }
    if (e < evN && ev[e].at < f1) f1 = ev[e].at;
    const int m = f1 - f0;
    float acc[Ctl] = {};
    for (auto &H : hit) {
      if (!H.on) continue;
      auto at = [&](int i) { return base[i] + H.off[i]; };
      // the envelopes at this block's ends; the voice rests once its release has run out
      const float a0 = ampAt(float(H.n), H.att, H.attSnap, H.rel, H.relSnap), a1 = ampAt(float(H.n + m), H.att, H.attSnap, H.rel, H.relSnap);
      if (a0 < 0) { H.on = false; continue; }
      const float aEnd = a1 < 0 ? 0.f : a1, dA = (aEnd - a0) / float(m);
      // the pitches (TUNED: the notes and cents), FM, the feedback, the pitch envelope's reach, the filter's
      float car = v.tuned ? 440.f * std::exp2((at(2) + v.carrierCents * .01f - 69.f) / 12.f) : at(0);
      float mod = v.tuned ? 440.f * std::exp2((at(3) + v.modCents * .01f - 69.f) / 12.f) : at(1);
      car = clampf(car * H.pitch, 1, 20000); mod = clampf(mod * H.pitch, 1, 20000);
      const float fm = clampf(at(4), 0, 1) * 3000.f, fb = clampf(at(5), 0, .99f);
      const float depthHz = (3000.f - car) * clampf(at(13), 0, 1);
      const float fmod = clampf(at(12), -1, 1), fmod2 = fmod * fmod;const bool byPitch = fmod > 0, moving = fmod2 > 1e-6f;
      H.cut += (clampf(at(10), 40, 18000) - H.cut) * glide16; H.res += (clampf(at(11), 0, 1) - H.res) * glide16;
      const float cs = H.cut, kq = 1.f / (.5f + 9.5f * H.res * H.res), span = (18000.f - cs) * fmod2;
      float gb = tanw(Pi * cs / Sr), ib = 1.f / (1.f + gb * kq + gb * gb);
      const float carInc = car / Sr, modInc = mod / Sr, fmInc = fm / Sr, depthInc = depthHz / Sr;
      const bool loop = v.pitchLoop, velTrack = v.velTrack, feedCar = v.feedMode == 0;
      const float vel = velTrack ? H.velocity : 1.f, gain = vel * H.velGain, drive = v.drive;
      const int mode = v.filter;
      float pc = H.pc, pm = H.pm, pfb = H.fb, s1 = H.s1, s2 = H.s2, dcX = H.dcX, dcY = H.dcY;
      int pn = H.pn;bool pitchOn = H.pitchOn;
      const float prel = H.prel, pSnap = H.pSnap, invPrel = 1.f / prel;
      for (int i = 0; i < m; ++i) {
        // the pitch envelope: from 1 down to 0 over its release; LOOP starts it again
        float pe = 0;
        if (pitchOn) {
          if (float(pn) > prel) { pn = 0; if (!loop) pitchOn = false; }
          else { pe = fastPow(1.f - float(pn) * invPrel, pSnap); ++pn; }
        }
        // the modulator, its pitch pushed by the sine fed back; the carrier, swung by it and by the pitch envelope
        const float mo = sine(pm), co = sine(pc);
        pm += modInc * (1.f + fb * pfb); pm -= std::floor(pm);
        pc += carInc + depthInc * pe + fmInc * mo; pc -= std::floor(pc);
        pfb = feedCar ? co : mo;
        const float env = (a0 + dA * float(i)) * gain;
        // the filter, its cutoff opened by an envelope
        float g = gb, iv = ib;
        if (moving) { const float fc = clampf(cs + (byPitch ? pe : env) * span, 40.f, 18000.f); g = tanw(Pi * fc / Sr); iv = 1.f / (1.f + g * kq + g * g); }
        const float hp = (co - (g + kq) * s1 - s2) * iv;
        const float bp = sat(1.05f * (g * hp + s1));
        const float lp = g * bp + s2;
        s1 = g * hp + bp; s2 = g * bp + lp;
        const float y0 = mode == GfltLow ? lp : mode == GfltHigh ? hp : mode == GfltBand ? bp : .5f * (lp + hp);
        // DRIVE into the saturation; the voice's DC block
        const float y = sat(env * y0 * drive);
        dcY = y - dcX + .9997f * dcY; dcX = y;
        acc[i] += dcY;
      }
      if (!std::isfinite(s1) || !std::isfinite(s2) || !std::isfinite(dcY) || !std::isfinite(pfb)) { s1 = s2 = dcX = dcY = pfb = 0; }
      H.pc = pc; H.pm = pm; H.fb = pfb; H.s1 = clampf(s1, -8, 8); H.s2 = clampf(s2, -8, 8); H.dcX = dcX; H.dcY = dcY; H.pn = pn; H.pitchOn = pitchOn;
      H.n += m;
      if (a1 < 0) H.on = false;
    }
    // LEVEL (gliding); the level found again when the row runs dense and loud (a hit never touches it); the bounds
    for (int i = 0; i < m; ++i) {
      const float x = acc[i];
      level = levelTarget + (level - levelTarget) * .9996f;
      lowTone += (x - lowTone) * .0309f;   // (measured by ear, as BDSM's: lows count for less; how bright the drum is)
      { const float heard = x - .65f * lowTone, high = x - lowTone;
        ms += (heard * heard - ms) * (1 / (.3f * Sr)); allMs += (x * x - allMs) * (1 / (.3f * Sr)); highMs += (high * high - highMs) * (1 / (.3f * Sr)); }
      trimNow += (trim - trimNow) * .002f;
      const float o = .98f * sat(x * trimNow * level * 1.05f);
      out[f0 + i] = o;
      peak = std::max(peak, std::fabs(o));
    }
    if (f1 < std::min(n, f0 + Ctl)) f0 = f1 - Ctl;   // (resume at the hit)
  }
  if (!std::isfinite(ms) || !std::isfinite(allMs)) { ms = allMs = highMs = lowTone = 0; for (auto &H : hit) H.on = false; for (int f = 0; f < n; ++f) out[f] = 0; }
  { const float want = std::min(1.f, .24f / std::sqrt(ms + 1e-9f)) * (1.f - .4f * clampf((highMs + 1e-7f) / (allMs + 2e-7f), 0, 1)); trim += (want - trim) * (want < trim ? .3f : .01f); }
  // ---- what the screens and the other rows see
  float amp = 0, pitch = 0;
  for (const auto &H : hit) if (H.on) {
    amp = std::max(amp, std::max(0.f, ampAt(float(H.n), H.att, H.attSnap, H.rel, H.relSnap)) * (v.velTrack ? H.velocity : 1.f));
    if (H.pitchOn) pitch = std::max(pitch, std::pow(clampf(1.f - float(H.pn) / H.prel, 0, 1), H.pSnap));
  }
  view.amp = amp; view.pitch = pitch; view.out = peak;
  view.trigLed *= .8f;
  sig.level = std::max(peak, sig.level * .9f); sig.env = amp;
  view.length = len;
  const long long pass = clocked && lastStep > -(1LL << 61) ? (lastStep >= 0 ? lastStep / len : 0) : 0;
  for (int i = 0; i < len; ++i) { const GleetchStep s = gleetchStepAt(p, i, pass); view.steps[size_t(i)] = s.kind == GkHit && s.roll > 1 ? GkRoll : s.kind; }
  if (!clocked || view.step >= len) view.step = -1;
}
} // namespace amalthea
