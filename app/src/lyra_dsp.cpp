// LYRA's engine (lyra.hpp, docs/LYRA.md): eight voices, their sensors and envelopes, the HYPER LFO, the MOD DELAY and
// the DISTORTION, at 44.1 kHz; the voices four times faster.
//
// A voice is a Schmitt-trigger RC oscillator (the instrument's 4093): a capacitor charges towards one rail until it
// crosses the upper threshold, the gate flips, it charges towards the other. Its voltage is a curved triangle, the gate a
// square; SHARP blends them. FM is a current injected into the capacitor: a fixed number of hertz, so a low voice is
// bent far more than a high one, and pushed against its charge it stalls.
//
// A sensor is two contacts; a finger across them is a resistance of skin (lower the harder it presses and the moister
// it is). Every finger touching the instrument is joined through the body: a lower contact feeds the body from the
// control voltage, an upper contact draws from it into its voice's envelope. The envelope is a 2.2 uF capacitor charged
// through the skin and a 750k resistor and drained by 3M (FAST: 330k besides) towards the sensor's input, so a finger
// holding the input up keeps it from draining, and FAST's resistor loads that input: a fast release, and a sensor that
// asks for more pressure, as SOMA's manual has it. HOLD charges it through a diode to its own level. Its voltage opens the voice through a saturating stage with a threshold, bends its pitch up a few cents and
// sharpens its wave. Nothing closes after it: silent voices are heard faintly beneath, and so is the noise.
//
// Two hands play the sensors (as GARDEN's hands play its strings), a finger of the player's with the stick.
#include "lyra.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <vector>
namespace amalthea {
namespace {
constexpr float Rate = 44100;
constexpr int Over = 4;                    // the voices' oversampling
constexpr float OverRate = Rate * Over;
constexpr int Block = 32;                  // frames between two looks at the hands and the sensors
constexpr float Tau = 6.2831853f, Pi = 3.14159265f;
constexpr int DelayLen = 1 << 17;          // 2.97 s at 44.1 kHz
constexpr int DelayMask = DelayLen - 1;
constexpr double syncBars[LyraSyncs] = {4, 2, 1, .75, .5, .375, .25, .1875, 1. / 6, .125, 1. / 12, .0625, 1. / 24, .03125};

float clamp01(float v) { return std::clamp(v, 0.f, 1.f); }
// a cheap tanh, exact enough for a clipper
float softclip(float x) { x = std::clamp(x, -3.f, 3.f);return x * (27 + x * x) / (27 + 9 * x * x); }
uint32_t hash(uint32_t a, uint32_t b, uint32_t c) {
  uint32_t h = a * 0x9e3779b1u ^ (b + 0x7f4a7c15u) * 0x85ebca6bu ^ (c + 0x165667b1u) * 0xc2b2ae35u;
  h ^= h >> 15;h *= 0x2c1b3c6du;h ^= h >> 12;h *= 0x297a2d39u;h ^= h >> 15;
  return h;
}
float unitOf(int64_t step, int hand, int use) { return float(hash(uint32_t(step), uint32_t(hand * 31 + 7), uint32_t(use)) >> 8) / 16777216.f; }

// A biquad (direct form I), set by the cookbook.
struct Biquad {
  float b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0, x1 = 0, x2 = 0, y1 = 0, y2 = 0;
  void clear() { x1 = x2 = y1 = y2 = 0; }
  void set(int kind, float hz, float q, float rate, float db = 0) {   // 0 low-pass, 1 high-pass, 2 low shelf, 3 high shelf
    const float w = Tau * std::clamp(hz, 5.f, rate * .49f) / rate, c = std::cos(w), s = std::sin(w), al = s / (2 * q), A = std::pow(10.f, db / 40);
    float B0, B1, B2, A0, A1, A2;
    switch (kind) {
    case 0: B0 = (1 - c) / 2;B1 = 1 - c;B2 = B0;A0 = 1 + al;A1 = -2 * c;A2 = 1 - al;break;
    case 1: B0 = (1 + c) / 2;B1 = -(1 + c);B2 = B0;A0 = 1 + al;A1 = -2 * c;A2 = 1 - al;break;
    case 2: { const float r = 2 * std::sqrt(A) * al;B0 = A * ((A + 1) - (A - 1) * c + r);B1 = 2 * A * ((A - 1) - (A + 1) * c);B2 = A * ((A + 1) - (A - 1) * c - r);
              A0 = (A + 1) + (A - 1) * c + r;A1 = -2 * ((A - 1) + (A + 1) * c);A2 = (A + 1) + (A - 1) * c - r;break; }
    default: { const float r = 2 * std::sqrt(A) * al;B0 = A * ((A + 1) + (A - 1) * c + r);B1 = -2 * A * ((A - 1) + (A + 1) * c);B2 = A * ((A + 1) + (A - 1) * c - r);
               A0 = (A + 1) - (A - 1) * c + r;A1 = 2 * ((A - 1) - (A + 1) * c);A2 = (A + 1) - (A - 1) * c - r;break; }
    }
    b0 = B0 / A0;b1 = B1 / A0;b2 = B2 / A0;a1 = A1 / A0;a2 = A2 / A0;
  }
  float run(float x) { const float y = b0 * x + b1 * x1 + b2 * x2 - a1 * y1 - a2 * y2;x2 = x1;x1 = x;y2 = y1;y1 = y;return y; }
};
struct OnePole { float y = 0, a = 1;void set(float hz, float rate) { a = 1 - std::exp(-Tau * hz / rate); } float run(float x) { return y += a * (x - y); } };

// ---- the sensor's circuit, in megohms and microfarads (seconds)
constexpr float Cenv = 2.2f, Ratt = .75f, Rslow = 3.f, Rfast = .33f, Rhold = 1.f;
constexpr float Gin = .33f;                // an upper contact's input to ground (its 3M)
constexpr float Beta = 10;                 // the input transistor's gain on the skin's current
constexpr float Threshold = .08f;          // where the output stage starts to conduct
// what the output stage makes of the envelope: nothing under its threshold, then a level that saturates early
float opening(float e) { const float x = std::max(0.f, (e - Threshold) / (1 - Threshold));return (1 - std::exp(-2.5f * x)) / (1 - std::exp(-2.5f)); }

// ---- a voice
struct Osc {
  float v = -1, up = 1;                    // the capacitor (the thresholds at -1 and +1, the rails at -5 and +5); the gate (+1 charging up)
  float k = .01f;                          // the charge's step (from the frequency)
  float sqWas = 1, triWas = -1;            // the square and the triangle, a sample late (the square's edges corrected on both sides)
  float e = 0;                             // the envelope (volts of 1)
  float out = 0;                           // its last sample (after the envelope)
  float raw = 0;                           // its wave before the envelope (the bleed)
  float vibPhase = 0, vibRate = 3;
};
// The time from one threshold to the other, charging from -1 to +1 towards +5: ln(6/4) of the time constant.
const float HalfPeriod = std::log(1.5f);

// ---- a delay line (a PT2399): its buffer, its loop's filters, its held sample (the clock's grit at long times)
struct Line {
  float buf[DelayLen];
  int w = 0;
  float time = .2f;                        // seconds, gliding to what the knob and the modulation ask
  float y = 0;                             // its last output
  Biquad lp, lp2;OnePole hp, selfLp;
  float held = 0;int holdLeft = 0;
  float read(float d) const {             // d samples back, cubic
    float pos = float(w) - d;while (pos < 0) pos += DelayLen;
    const int i1 = int(pos);const float fr = pos - float(i1);
    const float y0 = buf[(i1 - 1) & DelayMask], y1 = buf[i1 & DelayMask], y2 = buf[(i1 + 1) & DelayMask], y3 = buf[(i1 + 2) & DelayMask];
    const float c1 = .5f * (y2 - y0), c2 = y0 - 2.5f * y1 + 2 * y2 - .5f * y3, c3 = .5f * (y3 - y0) + 1.5f * (y1 - y2);
    return ((c3 * fr + c2) * fr + c1) * fr + y1;
  }
};

// ---- a finger on the instrument: where (in plates, 0 .. 7), how hard, where on the pair of contacts (0 upper .. 1 lower)
struct Finger { float x = 0, press = 0, place = .5f;int hand = 0; };
struct HandState {
  double phase = 0;int64_t step = INT64_MIN;
  int plate = -2, reach = 0, gesture = -1;   // what it plays now (-2: never placed)
  std::array<float, LyraFingers> press{}, x{};
  float drift[2]{}, driftTo[2]{}, flicker[LyraFingers]{};
  bool fresh = false;
};
uint32_t xorshift(uint32_t &s) { s ^= s << 13;s ^= s >> 17;s ^= s << 5;return s; }
} // namespace

struct LyraVoice::Impl {
  std::array<Osc, LyraVoices> osc{};
  std::array<HandState, LyraHands> hand{};
  Line line[2];
  uint32_t rng = 1;
  // the knobs as the circuit sees them (gliding)
  std::array<float, LyraValues> knob{};bool knobSet = false;
  // the HYPER LFO
  double phA = 0, phB = 0;float orLevel = 0, lfo = 0, lfoWas = 0, click = 0;
  float pairOut[LyraPairs]{}, pairDc[LyraPairs]{}, total = 0;   // each pair's last sample (the FM buses), the output's (TOTAL FB)
  float holdLevel[LyraSides]{};            // HOLD's voltage (falls away when stopped)
  // the sensors: each plate's voltage at its upper contact and the conductance it charges through
  float plateV[LyraVoices]{}, plateY[LyraVoices]{}, plateSkin[LyraVoices]{};
  // the stick's finger, and the one it left latched
  bool latched = false;Finger latch{};uint32_t latchesWas = 0;bool latchSeen = false;
  // after the voices: the decimator, the distortion, the output's shelves
  Biquad dec[2], distLp, lowShelf, highShelf, dcBlock;
  float decHist = 0;
  float fade = 0;
  int64_t frames = 0;
  float levelDelay = 0, levelOut = 0;
  LyraView seen;

  float random() { return float(xorshift(rng) >> 8) / 16777216.f; }
  float noise() { return random() * 2 - 1; }
  void hands(const LyraPatch &, const LyraCtx &, float dt, std::vector<Finger> &);
  void sensors(const LyraPatch &, const std::vector<Finger> &);
};

// ---- the hands: each its fingers on `reach` plates from its first, playing its gesture on its cycle
void LyraVoice::Impl::hands(const LyraPatch &p, const LyraCtx &ctx, float dt, std::vector<Finger> &out) {
  auto moved = [&](int v, int m, float by = .5f) { return clamp01(p.v[size_t(v)] + by * ctx.macro[size_t(m)]); };
  const float land = 1 - std::exp(-dt / .012f), lift = 1 - std::exp(-dt / .03f), wander = 1 - std::exp(-dt / .25f);
  for (int h = 0; h < LyraHands; ++h) {
    auto &hd = hand[size_t(h)];
    const int want = p.plate(h), reach = p.choice(lyraHand(h, LhReach)) + 1, gesture = p.choice(lyraHand(h, LhGesture));
    for (int k = 0; k < 2; ++k) { if (random() < dt * 2) hd.driftTo[k] = noise();hd.drift[k] += (hd.driftTo[k] - hd.drift[k]) * wander; }
    const float pressure = clamp01(moved(lyraHand(h, LhPressure), 0) * (1 + .06f * hd.drift[0]));
    const float place = clamp01(p.v[size_t(lyraHand(h, LhPlace))] + .05f * hd.drift[1]);
    const float chanceOf = p.v[size_t(lyraHand(h, LhChance))];
    const float rate = moved(lyraHand(h, LhRate), 1);
    double cycle;float hz;
    if (p.choice(lyraHand(h, LhSync))) {
      const double bars = syncBars[std::clamp(int(rate * (LyraSyncs - .001f)), 0, LyraSyncs - 1)];
      cycle = ctx.seconds * ctx.tempo / (240 * bars);hz = float(ctx.tempo / (240 * bars));
    } else { hz = lyraRateHz(rate);hd.phase += double(hz * (1 + .03f * hd.drift[0])) * dt;cycle = hd.phase; }
    const int64_t step = int64_t(std::floor(cycle));const float at = float(cycle - double(step));
    const bool newStep = step != hd.step;hd.step = step;
    // it lifts every finger before it lands elsewhere or plays otherwise
    const bool moving = want != hd.plate || reach != hd.reach || gesture != hd.gesture;
    if (moving) {
      bool up = true;for (int f = 0; f < LyraFingers; ++f) up &= hd.press[size_t(f)] < .01f;
      if (up || hd.plate == -2) { hd.plate = want;hd.reach = reach;hd.gesture = gesture;hd.fresh = true; }
    }
    const int first = std::clamp(hd.plate, 0, LyraVoices - hd.reach);
    std::array<float, LyraFingers> target{};
    std::array<float, LyraFingers> xs{};
    for (int f = 0; f < LyraFingers; ++f) xs[size_t(f)] = float(first + std::min(f, hd.reach - 1));
    if (hd.plate >= 0 && ctx.running && !moving) {
      const int n = hd.reach;
      auto played = [&](int f, int use) { return hd.fresh || unitOf(step, h, use * 8 + f) < chanceOf; };
      switch (hd.gesture) {
      case LgRest:   // resting, breathing; now and then a finger lifts for a cycle
        for (int f = 0; f < n; ++f) target[size_t(f)] = played(f, 1) ? pressure * (1 + .12f * std::sin(Tau * (at + .21f * float(f)))) : 0.f;
        break;
      case LgStroke:   // fast light strokes, each finger in turn: the envelope climbs by steps
        for (int f = 0; f < n; ++f) {
          const float ph = std::fmod(at * 3 + float(f) / float(n), 1.f);
          target[size_t(f)] = ph < .3f && played(f, 2) ? pressure * .55f : 0.f;
        }
        break;
      case LgTap: {   // one finger a cycle, pressed briefly: long enough (about half a second, at most half the cycle) to open its voice
        const int f = int(unitOf(step, h, 3) * float(n)) % n;
        if (at < std::clamp(.55f * hz, .16f, .5f) && played(0, 4)) target[size_t(f)] = pressure;
        break;
      }
      case LgRoll: {   // across the plates and back by turns, each a little over its share
        const float slot = at * float(n);
        for (int f = 0; f < n; ++f) {
          const int k = step & 1 ? n - 1 - f : f;
          const float d = slot - float(k);
          target[size_t(f)] = d > -.05f && d < 1.3f && played(f, 5) ? pressure : 0.f;
        }
        break;
      }
      case LgSwell:   // slowly in and out
        for (int f = 0; f < n; ++f) { const float s = std::sin(Pi * std::fmod(at + .07f * float(f), 1.f));target[size_t(f)] = played(f, 6) ? pressure * s * s : 0.f; }
        break;
      case LgSlide: {   // one finger sliding across its plates (one plate: rocking over its edges)
        const float tri = at < .5f ? at * 2 : 2 - at * 2;
        xs[0] = n > 1 ? float(first) + tri * float(n - 1) : float(first) + .42f * std::sin(Tau * at);
        target[0] = played(0, 7) ? pressure : 0.f;
        break;
      }
      case LgChord: {   // a few of its plates together, another few the next cycle
        uint32_t mask = hash(uint32_t(step), uint32_t(h), 9u) & ((1u << n) - 1);
        if (!mask) mask = 1u << (int(unitOf(step, h, 10) * float(n)) % n);
        if (n >= 2 && !(mask & (mask - 1))) mask |= 1u << ((int(std::log2(float(mask))) + 1 + int(unitOf(step, h, 11) * float(n - 1))) % n);
        for (int f = 0; f < n; ++f) target[size_t(f)] = (mask >> f & 1) && at < .85f && played(0, 12) ? pressure : 0.f;
        break;
      }
      default:   // GRAZE: barely there, flickering
        for (int f = 0; f < n; ++f) {
          if (random() < dt * 18) hd.flicker[size_t(f)] = random();
          target[size_t(f)] = played(f, 13) ? pressure * .4f * hd.flicker[size_t(f)] : 0.f;
        }
        break;
      }
      if (newStep) hd.fresh = false;
    }
    for (int f = 0; f < LyraFingers; ++f) {
      float &pr = hd.press[size_t(f)];
      const float t = clamp01(target[size_t(f)] * (1 + .04f * std::sin(Tau * 6.3f * float(frames) / Rate + float(f) * 1.7f)));   // (a living finger trembles)
      pr += (t - pr) * (t > pr ? land : lift);
      if (pr < 1e-4f && t == 0) pr = 0;
      hd.x[size_t(f)] += (xs[size_t(f)] - hd.x[size_t(f)]) * (hd.gesture == LgSlide ? 1.f : 1 - std::exp(-dt / .02f));
      if (pr > 0) out.push_back({hd.x[size_t(f)], pr, hd.gesture == LgGraze ? clamp01(place + .2f * (hd.flicker[size_t(f)] - .5f)) : place, h});
    }
    // where the hand presses most (the screen's)
    float best = 0, at2 = -1;
    for (int f = 0; f < LyraFingers; ++f) if (hd.press[size_t(f)] > best) { best = hd.press[size_t(f)];at2 = hd.x[size_t(f)]; }
    seen.at[size_t(h)] = hd.plate >= 0 ? (best > .01f ? at2 : float(first)) : -1.f;
  }
}

// ---- the sensors: every finger's skin on the contacts it covers, the body joining them, each upper contact's voltage
void LyraVoice::Impl::sensors(const LyraPatch &p, const std::vector<Finger> &fingers) {
  float gu[LyraVoices]{}, gl[LyraVoices]{};
  const float skinK = .25f + 1.6f * knob[LvSkin];   // dry skin conducts poorly
  for (const auto &f : fingers) {
    const float width = .26f + .3f * f.press;     // the finger's pad, in plates (a tab is .68 of the spacing)
    const float g = skinK * (.06f + 9.9f * f.press * f.press);   // microsiemens: about 100k pressed hard, 10M barely touching
    const float su = clamp01((.92f - f.place) * 1.8f), sl = clamp01((f.place - .08f) * 1.8f);   // (a finger at one edge touches that contact alone)
    for (int k = std::max(0, int(f.x) - 1); k <= std::min(LyraVoices - 1, int(f.x) + 2); ++k) {
      const float cover = clamp01((width * .5f + .34f - std::fabs(f.x - float(k))) / width);
      if (cover <= 0) continue;
      gu[k] += g * cover * su;gl[k] += g * cover * sl;
    }
  }
  float sl = 0, load = 0;
  for (int k = 0; k < LyraVoices; ++k) { sl += gl[k];load += gu[k] * Gin / (gu[k] + Gin); }
  const float body = sl > 0 ? sl / (sl + load + .01f) : 0.f;
  for (int k = 0; k < LyraVoices; ++k) {
    const float fast = p.choice(lyraPair(k / 2, LpFast)) ? 2.f : 1.f;   // (FAST: an input less sensitive, so it asks for more pressure)
    plateV[k] = gu[k] > 0 ? body * gu[k] / (gu[k] + Gin * fast) : 0.f;
    plateY[k] = gu[k] > 0 ? 1 / (Ratt + 1 / (Beta * gu[k])) : 0.f;
    plateSkin[k] = clamp01((gu[k] + gl[k]) / (2 * skinK * 9.96f) * 1.4f);
  }
}

LyraVoice::LyraVoice() : impl(new Impl) { reset(1); }
LyraVoice::~LyraVoice() { delete impl; }
const LyraView &LyraVoice::view() const { return impl->seen; }

void LyraVoice::reset(uint32_t seed) {
  auto &m = *impl;
  m.rng = seed * 0x9e3779b9u + 1;if (!m.rng) m.rng = 1;
  // the vibrato's eight oscillators: 10 uF and each voice's resistor (51k .. 30k), at 1 / (.7 RC)
  static const float vibR[LyraVoices] = {51, 56, 47, 43, 36, 39, 33, 30};
  for (int k = 0; k < LyraVoices; ++k) {
    auto &o = m.osc[size_t(k)];o = Osc{};
    o.v = -1 + 2 * m.random();o.up = m.random() < .5f ? 1.f : -1.f;
    o.vibRate = 1 / (.7f * vibR[k] * .01f) * (.97f + .06f * m.random());o.vibPhase = m.random();
  }
  for (auto &h : m.hand) h = HandState{};
  for (auto &l : m.line) {
    std::memset(l.buf, 0, sizeof l.buf);l.w = 0;l.time = .2f;l.y = 0;l.lp.clear();l.lp2.clear();l.hp = OnePole{};l.hp.set(45, Rate);l.selfLp = OnePole{};l.selfLp.set(700, Rate);l.held = 0;l.holdLeft = 0;
  }
  m.knobSet = false;
  m.phA = m.random();m.phB = m.random();m.orLevel = 0;m.lfo = m.lfoWas = 0;m.click = 0;
  std::fill(std::begin(m.pairOut), std::end(m.pairOut), 0.f);std::fill(std::begin(m.pairDc), std::end(m.pairDc), 0.f);m.total = 0;
  std::fill(std::begin(m.holdLevel), std::end(m.holdLevel), 0.f);
  std::fill(std::begin(m.plateV), std::end(m.plateV), 0.f);std::fill(std::begin(m.plateY), std::end(m.plateY), 0.f);std::fill(std::begin(m.plateSkin), std::end(m.plateSkin), 0.f);
  m.latched = false;m.latchSeen = false;
  for (auto &d : m.dec) { d.set(0, 17000, .5412f, OverRate);d.clear(); }
  m.dec[1].set(0, 17000, 1.3066f, OverRate);
  m.distLp.clear();m.lowShelf.set(2, 110, .7f, Rate, 3);m.lowShelf.clear();m.highShelf.set(3, 6000, .7f, Rate, -3);m.highShelf.clear();
  m.dcBlock.set(1, 20, .7f, Rate);m.dcBlock.clear();
  m.fade = 0;m.frames = 0;m.levelDelay = m.levelOut = 0;
  m.seen = LyraView{};
}

void LyraVoice::render(const LyraPatch &p, const LyraCtx &ctx, float *out, int n) {
  auto &m = *impl;
  // ---- the knobs, their macros in them, gliding (about 20 ms): the circuit never jumps
  {
    std::array<float, LyraValues> want{};
    for (int k = 0; k < LyraValues; ++k) {
      float v = p.v[size_t(k)];
      if (const int mc = lyraMacroOf(k); mc >= 0) v = clamp01(v + .5f * ctx.macro[size_t(mc)]);
      want[size_t(k)] = v;
    }
    const float glide = m.knobSet ? 1 - std::exp(-float(n) / (Rate * .02f)) : 1.f;
    for (int k = 0; k < LyraValues; ++k) m.knob[size_t(k)] += (want[size_t(k)] - m.knob[size_t(k)]) * (lyraSteps(k) ? 1.f : glide);
    m.knobSet = true;
  }
  const auto &K = m.knob;
  // ---- what each voice is tuned to (TUNE, PITCH, TUNE of the track; IN KEY to the nearest note of GRANOLA's key)
  float f0[LyraVoices];
  const bool key = p.choice(LvKey) && ctx.scaleMask;
  for (int k = 0; k < LyraVoices; ++k) {
    float f = lyraVoiceHz(k, K[size_t(LvTune + k)], K[size_t(LvPitch + k / 4)]) * std::exp2(ctx.transpose / 12);
    if (key) {
      const float midi = 69 + 12 * std::log2(std::max(f, 1.f) / 440);
      int best = int(std::lround(midi));float far = 99;
      for (int q = int(midi) - 7; q <= int(midi) + 7; ++q) {
        const int pc = ((q - ctx.root) % 12 + 12) % 12;
        if (!(ctx.scaleMask >> pc & 1)) continue;
        if (std::fabs(float(q) - midi) < far) { far = std::fabs(float(q) - midi);best = q; }
      }
      f = 440 * std::exp2((float(best) - 69) / 12);
    }
    f0[k] = std::clamp(f, .5f, 9000.f);
  }
  // each voice's small pitch rise as its envelope opens (cents at full), as fixed in each unit
  static const float envCents[LyraVoices] = {22, 14, 18, 9, 25, 12, 16, 20};
  static const int partner[2][LyraPairs] = {{1, 0, 3, 2}, {3, 0, 1, 2}};
  const int structure = p.choice(LvStructure);
  const bool totalFb = p.choice(LvTotalFb), vibrato = p.choice(LvVibrato), andOr = p.choice(LvAndOr), link = p.choice(LvLink);
  const bool self = p.choice(LvSelf), square = p.choice(LvWave);
  const float fa = lyraLfoHz(K[LvFreqA]), fb = lyraLfoHz(K[LvFreqB]);
  float sharp[LyraPairs], depth[LyraPairs];int source[LyraPairs];bool fast[LyraPairs];
  for (int q = 0; q < LyraPairs; ++q) {
    const float s = K[size_t(lyraPair(q, LpSharp))], md = K[size_t(lyraPair(q, LpMod))];
    sharp[q] = s * s;
    depth[q] = 1800 * md * md * md;   // hertz of injected current at a full-scale source
    source[q] = p.choice(lyraPair(q, LpSource));fast[q] = p.choice(lyraPair(q, LpFast));
  }
  // the delay's knobs
  const float fbGain = 2.1f * std::pow(K[LvFeedback], 1.15f);   // the loop's gain: past 1 just over the middle
  const float mix = K[LvDelayMix];
  const float dmod[2] = {K[LvMod1] * K[LvMod1], K[LvMod2] * K[LvMod2]};
  const float tBase[2] = {lyraDelaySeconds(K[LvTime1]), lyraDelaySeconds(K[LvTime2])};
  for (int i = 0; i < 2; ++i) {
    // the PT2399's band falls as its clock slows (longer times), the board's capacitor besides
    const float fc = std::clamp(1750 / std::sqrt(std::max(m.line[i].time, .001f)), 900.f, 6500.f);
    m.line[i].lp.set(0, fc, .62f, Rate);m.line[i].lp2.set(0, fc * 1.6f, .55f, Rate);
  }
  const float drive = std::pow(10.f, 2 * K[LvDrive]);   // 1 .. 100 (40 dB)
  m.distLp.set(0, 7000 - 3800 * K[LvDrive], .7f, Rate);
  const float distMix = K[LvDistMix], volume = K[LvVolume] * K[LvVolume];
  const float inGain = .25f + 1.5f * K[LvInput];
  // HOLD's voltage: its knob (a steep taper), gone when stopped
  for (int s = 0; s < LyraSides; ++s) {
    const float want = ctx.running ? std::pow(K[size_t(LvHold + s)], 2.5f) : 0.f;
    m.holdLevel[s] += (want - m.holdLevel[s]) * (1 - std::exp(-float(n) / (Rate * (ctx.running ? .05f : .4f))));
  }

  std::vector<Finger> fingers;fingers.reserve(LyraHands * LyraFingers + 2);
  for (int at = 0; at < n; at += Block) {
    const int len = std::min(Block, n - at);const float dt = float(len) / Rate;   // (a host's block may be cut anywhere)
    // ---- the fingers: the hands', the stick's, the latched one; then the sensors
    fingers.clear();
    m.hands(p, ctx, dt, fingers);
    const auto &st = ctx.stick;
    Finger mine{std::clamp((st.x + 1) * .5f, 0.f, 1.f) * float(LyraVoices - 1), clamp01(st.y), .5f, LyraHands};
    if (m.latchSeen && st.latches != m.latchesWas) {
      if (st.latches & 1) { m.latched = true;m.latch = mine;if (m.latch.press < .05f) m.latch.press = .6f; }
      else m.latched = false;
    }
    m.latchesWas = st.latches;m.latchSeen = true;
    if (st.on && mine.press > .02f) fingers.push_back(mine);
    if (m.latched) fingers.push_back(m.latch);
    m.seen.at[LyraHands] = st.on && mine.press > .02f ? mine.x : m.latched ? m.latch.x : -1.f;
    m.sensors(p, fingers);
    // ---- the voices' charge steps and vibrato for this block
    float kStep[LyraVoices], inj[LyraVoices], grel[LyraVoices];
    for (int k = 0; k < LyraVoices; ++k) {
      auto &o = m.osc[size_t(k)];
      o.vibPhase += o.vibRate * dt;o.vibPhase -= std::floor(o.vibPhase);
      const float tri = o.vibPhase < .5f ? o.vibPhase * 4 - 1 : 3 - o.vibPhase * 4;
      const float vib = vibrato ? .012f * (tri + .3f * tri * tri * tri) : 0.f;   // (about 20 cents, the capacitor's curved triangle)
      const float f = f0[k] * (1 + vib) * std::exp2(envCents[k] * o.e / 1200);
      o.k = 1 - std::exp(-2 * HalfPeriod * f / OverRate);
      kStep[k] = o.k;
      inj[k] = 4 * depth[k / 2] / OverRate;   // (a source of 1 at `depth` hertz: the slope of a voice at that pitch, 4f volts a second)
      grel[k] = 1 / Rslow + (fast[k / 2] ? 1 / Rfast : 0.f);
    }
    for (int i = 0; i < len; ++i) {
      const int f = at + i;
      // ---- the HYPER LFO: two squares, summed (OR, with its slope) or multiplied (AND); LINK: A bends B
      const float sqA = m.phA < .5 ? 1.f : 0.f;
      m.phA += fa / Rate;m.phA -= std::floor(m.phA);
      m.phB += fb * (link ? 1 + .6f * sqA : 1.f) / Rate;m.phB -= std::floor(m.phB);
      const float sqB = m.phB < .5 ? 1.f : 0.f;
      m.orLevel += ((sqA + sqB) * .5f - m.orLevel) * .004f;   // (about 6 ms)
      m.lfo = andOr ? sqA * sqB : m.orLevel;
      if (std::fabs(m.lfo - m.lfoWas) > .3f) m.click = .0025f * (m.lfo > m.lfoWas ? 1.f : -1.f);   // (its switching heard faintly, as the designer admits)
      m.lfoWas = m.lfo;
      const float triA = float(m.phA < .5 ? m.phA * 4 - 1 : 3 - m.phA * 4), triB = float(m.phB < .5 ? m.phB * 4 - 1 : 3 - m.phB * 4);
      // ---- the FM sources, a sample late
      float src[LyraPairs];
      const float cv = totalFb ? m.total : m.lfo;
      for (int q = 0; q < LyraPairs; ++q) src[q] = source[q] == LsVoices ? m.pairOut[partner[structure][q]] : source[q] == LsLfo ? cv : 0.f;
      float crosstalk = 0;for (int q = 0; q < LyraPairs; ++q) crosstalk += m.pairOut[q];crosstalk *= .003f;   // (-50 dB of everything into every input)
      // ---- the voices, four steps a sample, then one decimated sample
      float mixOver = 0, bleed = 0;
      float pairNow[LyraPairs]{};
      for (int s = 0; s < Over; ++s) {
        float sum = 0;
        for (int k = 0; k < LyraVoices; ++k) {
          auto &o = m.osc[size_t(k)];
          // the envelope (once a sample is enough: its fastest time is tens of milliseconds)
          if (s == 0) {
            // the release drains it towards the sensor's input (nothing while a finger holds that up), the touch charges it
            float d = m.plateV[k] < o.e ? -(o.e - m.plateV[k]) * grel[k] : m.plateY[k] * (m.plateV[k] - o.e);
            const float hv = m.holdLevel[k / 4];
            if (hv > o.e) d += (hv - o.e) / Rhold;
            o.e = std::clamp(o.e + d / (Cenv * Rate), 0.f, 1.f);
          }
          // the capacitor, charging towards the rail the gate sets, the injected current on it (with it, one half
          // hurries and the other drags; past the charge the capacitor stalls until the current turns)
          const float targetV = o.up * 5;
          const float was = o.v;
          o.v = std::clamp(o.v + (targetV - o.v) * kStep[k] + inj[k] * (src[k / 2] + crosstalk), -5.f, 5.f);
          float sqNow = o.up;
          if ((o.up > 0 && o.v >= 1) || (o.up < 0 && o.v <= -1)) {   // the gate flips; its step band-limited (poly-BLEP, a sample late)
            const float edge = o.up > 0 ? 1.f : -1.f;
            const float d = std::clamp((o.v - edge) / std::max(1e-6f, std::fabs(o.v - was)) * (o.up > 0 ? 1.f : -1.f), 0.f, 1.f);   // the step's part after the edge
            o.up = -o.up;
            const float half = o.up;   // half the jump (from -up to +up)
            o.sqWas += half * d * d;
            sqNow = o.up - half * (1 - d) * (1 - d);
          }
          const float sq = o.sqWas, tri = o.triWas;
          o.sqWas = sqNow;o.triWas = std::clamp(o.v, -1.f, 1.f);
          const float sh = sharp[k / 2] + .15f * o.e * (1 - sharp[k / 2]);
          o.raw = (1 - sh) * tri + sh * sq * .85f;
          const float amp = opening(o.e);
          o.out = o.raw * amp;
          sum += o.out;pairNow[k / 2] += o.out * (1.f / Over);
          if (s == 0) bleed += o.raw * (.0025f + f0[k] * 2.5e-6f);   // (silent voices heard beneath, higher ones more)
        }
        // the decimator's two sections (17 kHz, Butterworth)
        const float y = m.dec[1].run(m.dec[0].run(sum));
        if (s == Over - 1) mixOver = y;
      }
      // (each bus through its coupling capacitor, about 4 Hz: a stalled pair holds no current on its partner for long,
      // so a chain driven past its charge stutters and starts again, slow as an LFO, and never stays stuck)
      for (int q = 0; q < LyraPairs; ++q) { const float b = pairNow[q] * .5f;m.pairDc[q] += (b - m.pairDc[q]) * 5.7e-4f;m.pairOut[q] = b - m.pairDc[q]; }
      // ---- the voices summed, EXT IN beside them
      float x = (mixOver * .22f + bleed * .22f) + (m.random() - .5f) * 2.4e-4f + m.click;m.click *= .5f;
      if (ctx.in) x += (ctx.in[f * 2] + ctx.in[f * 2 + 1]) * .5f * inGain * m.fade;
      // ---- the MOD DELAY: two PT2399 lines, each fed by the other's output and a little its own; the loop clips
      const float lfoDelay = square ? m.lfo : (triA + triB) * .25f + .5f;   // (unipolar, as a positive CV)
      float wet = 0;
      for (int i2 = 0; i2 < 2; ++i2) {
        auto &L = m.line[i2];auto &O = m.line[1 - i2];
        const float mod = self ? L.selfLp.run(L.y) * 2.2f : lfoDelay;
        const float want = std::clamp(tBase[i2] * (1 + (self ? .9f : 1.6f) * dmod[i2] * mod), .0012f, 2.6f);
        L.time += (want - L.time) * .0012f;   // (the clock glides: a turned TIME bends pitch, as a tape)
        const float grain = std::max(0.f, L.time - .34f);
        float tap = L.read(std::min(L.time * Rate, float(DelayLen - 8)));
        if (grain > .15f) {   // past about half a second the clock is slow enough to hear its steps
          if (L.holdLeft-- <= 0) { L.held = tap;L.holdLeft = int(grain * 6); }
          tap = L.held;
        }
        L.y = L.lp2.run(L.lp.run(tap));
        wet += L.y;
        const float hiss = (m.random() - .5f) * (6e-5f + 9e-4f * grain * grain);
        const float feed = x + hiss + fbGain * (.72f * O.y + .28f * L.y);
        L.buf[L.w] = softclip((feed - L.hp.run(feed)) * .9f) / .9f;
        L.w = (L.w + 1) & DelayMask;
      }
      wet *= .5f;
      const float z = x * (1 - mix) + wet * mix;
      // ---- the DISTORTION, last: driven into soft diodes, its capacitor taking the top off; MIX the clean beside it
      const float d = m.distLp.run(softclip(drive * z * 1.6f + .04f) - softclip(.04f));
      const float dz = d * (.55f + .45f / std::sqrt(drive));
      const float o = z * (1 - distMix) + dz * distMix;
      m.total = std::clamp(o * 2.5f, -1.5f, 1.5f);   // (TOTAL FB: the output before VOLUME)
      // ---- the output: the bass lifted a little, the top softened, balanced
      float y = m.highShelf.run(m.lowShelf.run(m.dcBlock.run(o))) * volume * 7.6f;
      y = softclip(y * .8f) / .8f;
      out[f * 2] = out[f * 2 + 1] = y;
      m.levelDelay += (std::fabs(wet) - m.levelDelay) * .0015f;
      m.levelOut += (std::fabs(y) - m.levelOut) * .0015f;
      m.fade = std::min(1.f, m.fade + 1 / (Rate * .005f));
    }
    m.frames += len;
  }
  // ---- what the screen shows
  for (int k = 0; k < LyraVoices; ++k) { m.seen.env[size_t(k)] = opening(m.osc[size_t(k)].e);m.seen.skin[size_t(k)] = m.plateSkin[k]; }
  m.seen.knob = m.knob;
  m.seen.lfo = m.lfo;m.seen.delay = clamp01(m.levelDelay * 4);m.seen.out = clamp01(m.levelOut * 3);
  ++m.seen.serial;
}
} // namespace amalthea
