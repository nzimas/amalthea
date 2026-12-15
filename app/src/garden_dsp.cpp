// GARDEN's engine (garden.hpp, docs/GARDEN.md): twenty strings, four contact microphones, a preamplifier and three
// effect processors, at 44.1 kHz.
//
// A string is a loop of delay: a fractional read, a low-pass for its losses, two all-passes for the stiffness of a short
// wound string (its overtones sharp of the harmonics), a gain for how long it rings. A pluck lays a shape in the loop
// (a triangle peaked where the finger pulls, rounder the softer it pulls); a tap lays a narrow one and the finger rests
// on the string a moment; a bow and a rub push it through a friction curve; a scrape is a train of small knocks along
// the winding. The five strings of a sprout share a bridge: what one does reaches the others (SYMPATHY).
//
// Each sprout's bridge sits on a panel with a contact microphone: three resonances of the panel and the box (BODY),
// then the microphone's own colour, dark and boomy (the recordings of the instrument hear almost nothing above 2 kHz),
// then the preamplifier's gain, which clips softly when pushed (MIC GAIN).
//
// A processor is a small DSP in the manner of the chips in effect pedals: a ring of 32768 words of memory that turns one
// word a tick, three knobs (X, Y, SIFT), a word size, every value held within -1 .. 1 (pushed past it, feedback breaks
// up instead of exploding). It ticks at its CLOCK: slowed, its delays and reverbs grow, its band narrows, its words
// shorten. The sound goes in and comes out through filters set to half the clock, as a codec's, no sharper than two
// poles: some of what lies above folds back. MIX is the dry and the wet after it, as an analog pot.
#include "garden.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
namespace amalthea {
namespace {
constexpr float Rate = 44100, Pi = 3.14159265f, Tau = 6.2831853f;
constexpr int Block = 32;                  // frames between two looks at the hands
constexpr int StringLen = 2048, StringMask = StringLen - 1;
constexpr int Mem = 32768, MemMask = Mem - 1;
float clamp01(float x) { return std::clamp(x, 0.f, 1.f); }
float sat(float x) { return std::clamp(x, -1.f, 1.f); }   // a processor's word
// One number of 0 .. 1 for a step, a hand and a use: the same each time the clock passes there (synced patterns repeat)
float chance(int64_t step, int hand, int use) {
  uint32_t x = uint32_t(step) * 0x9e3779b1u ^ uint32_t(hand + 1) * 0x85ebca6bu ^ uint32_t(use + 1) * 0xc2b2ae35u;
  x ^= x >> 15;x *= 0x2c1b3c6du;x ^= x >> 12;x *= 0x297a2d39u;x ^= x >> 15;
  return float(x >> 8) / 16777216.f;
}
float hashUnit(int a, int b) { return chance(a * 7919 + 13, b, 99); }
constexpr double syncBars[GardenSyncs] = {4, 2, 1, .75, .5, .375, .25, .1875, 1. / 6, .125, 1. / 12, .0625, 1. / 24, .03125};

// A biquad (direct form I), set by the cookbook.
struct Biquad {
  float b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0, x1 = 0, x2 = 0, y1 = 0, y2 = 0;
  float run(float x) { const float y = b0 * x + b1 * x1 + b2 * x2 - a1 * y1 - a2 * y2;x2 = x1;x1 = x;y2 = y1;y1 = y;return y; }
  void clear() { x1 = x2 = y1 = y2 = 0; }
  void set(int kind, float hz, float q, float rate, float db = 0) {   // 0 low-pass, 1 high-pass, 2 band-pass (peak 1), 3 peak
    const float w = Tau * std::clamp(hz, 10.f, rate * .49f) / rate, c = std::cos(w), s = std::sin(w), al = s / (2 * q);
    float n0, n1, n2, d0, d1, d2;
    switch (kind) {
    case 0: n0 = (1 - c) / 2;n1 = 1 - c;n2 = n0;d0 = 1 + al;d1 = -2 * c;d2 = 1 - al;break;
    case 1: n0 = (1 + c) / 2;n1 = -(1 + c);n2 = n0;d0 = 1 + al;d1 = -2 * c;d2 = 1 - al;break;
    case 2: n0 = al;n1 = 0;n2 = -al;d0 = 1 + al;d1 = -2 * c;d2 = 1 - al;break;
    default: { const float A = std::pow(10.f, db / 40);n0 = 1 + al * A;n1 = -2 * c;n2 = 1 - al * A;d0 = 1 + al / A;d1 = -2 * c;d2 = 1 - al / A;break; }
    }
    b0 = n0 / d0;b1 = n1 / d0;b2 = n2 / d0;a1 = d1 / d0;a2 = d2 / d0;
  }
};

// ---- a string
struct String {
  float buf[StringLen]{};int w = 0;
  float len = 0, lenTo = 200;       // the loop in samples (it glides to lenTo; 0: not yet tuned)
  float lp = 0, lpA = .5f, gain = .999f;
  float ax[2]{}, ay[2]{}, apA = 0;  // the stiffness
  float damp = 0, palm = 0;         // a finger resting on it (it lifts), a palm on the sprout (held)
  float env = 0;int idle = 0;       // asleep once quiet
  float bowV = 0, bowP = 0, rub = 0, scrape = 0;   // what pushes it now (set each block by the hands)
  float bend = 0;                   // how far a hard pull has stretched it sharp (it settles)
  float out = 0;                    // its last sample at the bridge
  float dcX = 0, dcY = 0;           // the loop's DC blocker (a pluck's shape has a mean; the loop would keep it)
  bool asleep() const { return idle > 4096 && bowV == 0 && rub == 0 && scrape == 0; }
  void wake() { idle = 0; }
  float read(float d) const {       // d samples back from the write point
    const float p = float(w) - d;const float f = std::floor(p);const int i = int(f);const float t = p - f;
    return buf[i & StringMask] + (buf[(i + 1) & StringMask] - buf[i & StringMask]) * t;
  }
};

// ---- a processor (LEFT, MIDDLE or RIGHT)
struct Shift { int base = 0, size = 4096;float at = 0; };   // a pitch shifter's two heads over a stretch of memory
struct Fx {
  float *mem = nullptr;int ptr = 0;
  int effect = 0, program = -1;
  // the clock and what follows it: the ratio to the host, the codec filters, the word size
  float hz = 32768, ratio = .74f, acc = 0, quant = 0;
  Biquad pre, post[2];float lastIn = 0, out0[2]{}, out1[2]{};
  float px = .5f, py = .5f, ps = .5f;   // the knobs as the program reads them (smoothed)
  float fade = 1;int changing = 0, nextProgram = 0;
  // the programs' state
  float lp[4]{}, hp[2]{}, z[4]{}, lfo = 0, lfo2 = 0, env = 0, wet = 0;
  float head[2]{}, phase[2]{}, grain = 0, freeze = 0;
  int count = 0, slice = 0, mode = 0;uint32_t rng = 1;
  Shift sh;
  Biquad dirt;
  float clip = 0;   // the peak light
  float rnd() { rng ^= rng << 13;rng ^= rng >> 17;rng ^= rng << 5;return float(rng >> 8) / 16777216.f; }
  float rd(int a) const { return mem[(ptr + a) & MemMask]; }
  void wr(int a, float v) { mem[(ptr + a) & MemMask] = sat(v); }
  float rdf(int base, float d) const { const int i = int(d);const float t = d - float(i);const float a = rd(base + i), b = rd(base + i + 1);return a + (b - a) * t; }
  // a delay of `len` at `base`: what was written d ticks ago (written now at base: read at base + d)
  float ap(int base, int len, float k, float x) { const float d = rd(base + len - 1), v = sat(x + k * d);wr(base, v);return d - k * v; }
  float low(int i, float x, float a) { lp[i] += a * (x - lp[i]);return lp[i]; }
  float pitch(float x, float ratio) {   // two heads crossfaded over sh.size; ratio > 1: up
    wr(sh.base, x);
    const float n = float(sh.size - 2);
    sh.at -= ratio - 1;
    while (sh.at < 0) sh.at += n;
    while (sh.at >= n) sh.at -= n;
    const float a = sh.at, b = std::fmod(sh.at + n / 2, n);
    const float wa = 1 - std::fabs(2 * a / n - 1), wb = 1 - std::fabs(2 * b / n - 1);
    return rdf(sh.base, a + 1) * wa + rdf(sh.base, b + 1) * wb;
  }
  void tick(float in, float &l, float &r);
  void choose(int p) {   // a new program: the memory cleared, the state from rest
    program = p;std::memset(mem, 0, sizeof(float) * Mem);
    std::fill(std::begin(lp), std::end(lp), 0.f);std::fill(std::begin(hp), std::end(hp), 0.f);std::fill(std::begin(z), std::end(z), 0.f);
    lfo = lfo2 = env = wet = grain = freeze = 0;head[0] = head[1] = 0;phase[0] = 0;phase[1] = .5f;count = slice = mode = 0;
    sh = Shift{};
  }
};

// The plate's tank (Dattorro's figure, its lengths as they stand: at the processor's own clock they grow and shrink).
constexpr int TankIn[4] = {142, 107, 379, 277};
constexpr int TankLen[8] = {672, 4453, 1800, 3720, 908, 4217, 2656, 3163};
struct TankAt { int in[4], len[8], end; };
constexpr TankAt tankAt(int from) {
  TankAt t{};int a = from;
  for (int i = 0; i < 4; ++i) { t.in[i] = a;a += TankIn[i] + 1; }
  for (int i = 0; i < 8; ++i) { t.len[i] = a;a += TankLen[i] + 1; }
  t.end = a;return t;
}
// in: what goes into the tank; decay; damping (a low-pass's coefficient); l / r what it gives
inline void tank(Fx &f, const TankAt &t, float in, float decay, float damping, float &l, float &r) {
  float x = in;
  for (int i = 0; i < 4; ++i) x = f.ap(t.in[i], TankIn[i], i < 2 ? .75f : .625f, x);
  // the two halves, each fed by the other's end
  const float endA = f.rd(t.len[3] + TankLen[3] - 1), endB = f.rd(t.len[7] + TankLen[7] - 1);
  float a = f.ap(t.len[0], TankLen[0], -.7f, x + endB * decay);
  f.wr(t.len[1], a);a = f.rd(t.len[1] + TankLen[1] - 1);
  a = f.low(0, a, damping) * decay;
  a = f.ap(t.len[2], TankLen[2], .5f, a);f.wr(t.len[3], a);
  float b = f.ap(t.len[4], TankLen[4], -.7f, x + endA * decay);
  f.wr(t.len[5], b);b = f.rd(t.len[5] + TankLen[5] - 1);
  b = f.low(1, b, damping) * decay;
  b = f.ap(t.len[6], TankLen[6], .5f, b);f.wr(t.len[7], b);
  // the taps (after Dattorro's, scaled to these lengths)
  l = .6f * (f.rd(t.len[5] + 266) + f.rd(t.len[5] + 2974) - f.rd(t.len[6] + 1913) + f.rd(t.len[7] + 1996) - f.rd(t.len[1] + 1990) - f.rd(t.len[2] + 187) - f.rd(t.len[3] + 1066));
  r = .6f * (f.rd(t.len[1] + 353) + f.rd(t.len[1] + 3627) - f.rd(t.len[2] + 1228) + f.rd(t.len[3] + 2673) - f.rd(t.len[5] + 2111) - f.rd(t.len[6] + 335) - f.rd(t.len[7] + 121));
}
constexpr TankAt PlateTank = tankAt(8200), Tank = tankAt(0), ChoirTank = tankAt(4200);

// One tick of the program: `in` the word that came in, l / r what goes out (wet).
void Fx::tick(float in, float &l, float &r) {
  in = sat(in);
  const bool middle = effect == 1;
  switch (middle ? program + GardenPrograms : program) {
  case 0: {   // LONG DELAY: X time (to the whole memory), Y feedback (past 1 it loops for ever, held by the words), SIFT low-pass
    const float d = 64 + px * px * 32500;
    const float y = rdf(0, d), y2 = rdf(0, std::max(32.f, d * .985f - 37));
    wr(0, in + low(0, y, .03f + .97f * ps * ps) * py * 1.03f);
    { const float a = .06f + .94f * ps;l = low(1, y, a);r = low(2, y2, a); }break;
  }
  case 1: {   // GRAIN DELAY: X time in note values of the memory, Y feedback, SIFT low-pass; two windowed heads at places within it
    static const float notes[8] = {1 / 16.f, 1 / 8.f, 3 / 16.f, 1 / 4.f, 3 / 8.f, 1 / 2.f, 3 / 4.f, 1};
    const float d = 400 + notes[std::clamp(int(px * 7.999f), 0, 7)] * 31000;
    const float g = std::clamp(d * .3f, 600.f, 5000.f);
    float y[2];
    for (int k = 0; k < 2; ++k) {
      phase[k] += 1 / g;
      if (phase[k] >= 1) { phase[k] -= 1;head[k] = d * (.5f + .5f * rnd());if (rnd() < .25f) head[k] = d; }
      const float win = std::sin(Pi * phase[k]);
      y[k] = rdf(0, std::max(2.f, head[k])) * win * win;
    }
    wr(0, in + low(0, y[0] + y[1], .03f + .97f * ps * ps) * py * .98f);
    { const float a = .06f + .94f * ps;l = low(1, y[0] + .35f * y[1], a);r = low(2, y[1] + .35f * y[0], a); }break;
  }
  case 2: {   // PLATE: X pre-delay, Y decay, SIFT damping
    const float pre = 1 + px * 8000;
    wr(0, in);
    const float x = rdf(0, pre);
    tank(*this, PlateTank, x * .6f, .2f + .78f * py, 1 - .92f * ps, l, r);
    l = low(2, l, 1 - .9f * ps);r = low(3, r, 1 - .9f * ps);
    break;
  }
  case 3: {   // SHIMMER: X decay, Y feedback (an octave up, back into the tank), SIFT damping
    sh.base = Tank.end + 8;sh.size = 4096;
    const float up = pitch(wet, 2);
    float a, b;tank(*this, Tank, in * .6f + up * py * .95f, .3f + .685f * px, 1 - .9f * ps, a, b);
    wet = .5f * (a + b);
    l = low(2, a, 1 - .9f * ps);r = low(3, b, 1 - .9f * ps);break;
  }
  case 4: {   // DIRT: X gain, Y low pass, SIFT high shelf
    const float gain = std::exp2(px * 6.5f);
    const float x = std::tanh(in * gain + .12f) - .1194f;   // (leaning: even harmonics)
    if (++count >= 32) { count = 0;dirt.set(0, 60 * std::exp2(py * 8.2f), .9f + 1.6f * py, hz); }
    const float y = dirt.run(x), body = low(0, y, .25f), top = y - body;
    const float shelf = std::exp2((ps - .55f) * 6);
    l = r = (body + top * shelf) * .8f / std::sqrt(std::max(1.f, gain * .5f));
    r = (body + top * shelf * .9f) * .8f / std::sqrt(std::max(1.f, gain * .5f));
    break;
  }
  case 5: {   // PITCH DELAY: X time, Y feedback (each repeat a fifth up), SIFT damping
    sh.base = 26100;sh.size = 4096;
    const float d = 200 + px * px * 25800;
    const float y = rdf(0, d);
    const float up = pitch(low(0, y, 1 - .9f * ps), 1.4983f);
    wr(0, in + up * py * .97f);
    { const float a = .06f + .94f * ps;l = low(1, y, a);r = low(2, .7f * up + .3f * y, a); }break;
  }
  case 6: {   // STUTTER: X how long a slice, Y the LFO that catches slices, SIFT low-pass
    wr(0, in);
    lfo += .15f * std::exp2(py * 6.5f) / hz;
    if (lfo >= 1) {   // the LFO turns: a slice caught, or let go
      lfo -= 1;
      mode = rnd() < .7f ? 1 : 0;
      static const float part[4] = {1, .5f, .25f, .75f};
      slice = int(std::max(120.f, (160 + px * hz * .45f) * part[int(rnd() * 3.999f)]));
      count = 0;
    }
    float y = in;
    if (mode) {
      const int n = count++, at = n % slice;
      if (n + slice > Mem - 64) mode = 0;
      float d = float(n + slice - at);
      const float edge = std::min(1.f, std::min(float(at), float(slice - at)) / 48);
      y = rd(int(d)) * edge;
    }
    y = low(0, y, .04f + .96f * ps * ps);
    l = y;r = low(1, mode ? y : in, .04f + .96f * ps * ps);break;
  }
  case GardenPrograms + 0: {   // TAPE DELAY: X time, Y feedback (it saturates), SIFT low-pass; the tape wobbles
    lfo += .7f / hz;if (lfo >= 1) lfo -= 1;lfo2 += 6.1f / hz;if (lfo2 >= 1) lfo2 -= 1;
    const float base = 120 + px * 16200;
    const float d = base * (1 + .0025f * std::sin(Tau * lfo) + .0006f * std::sin(Tau * lfo2));
    const float y = low(0, rdf(0, d), .45f);
    wr(0, in + std::tanh(low(1, y, .03f + .97f * ps * ps) * py * 1.15f));
    { const float a = .06f + .94f * ps;l = low(3, y, a);r = low(2, rdf(0, d + 60), .45f * a); }break;
  }
  case GardenPrograms + 1: {   // CAPTURE: X decay to infinity (the top holds what is there), Y high-pass, SIFT low-pass
    const bool hold = px > .96f;
    freeze += ((hold ? 1.f : 0.f) - freeze) * .002f;
    float a, b;tank(*this, Tank, in * .6f * (1 - freeze), (.3f + .69f * px) * (1 - freeze) + freeze, 1 - .85f * (1 - freeze) * .5f, a, b);
    const float ha = .0005f + .2f * py * py;
    hp[0] += ha * (a - hp[0]);hp[1] += ha * (b - hp[1]);
    l = low(2, a - hp[0], .05f + .95f * ps * ps);r = low(3, b - hp[1], .05f + .95f * ps * ps);   // (the tank's own low-passes are 0 and 1)
    break;
  }
  case GardenPrograms + 2: {   // CHOIR: X the pitch it sings back, Y decay, SIFT low-pass; voices wavering
    static const float interval[7] = {-12, -7, -5, 0, 5, 7, 12};
    const float st = interval[std::clamp(int(px * 6.999f), 0, 6)];
    sh.base = ChoirTank.end + 8;sh.size = 4096;
    lfo += .31f / hz;if (lfo >= 1) lfo -= 1;lfo2 += .53f / hz;if (lfo2 >= 1) lfo2 -= 1;
    const float back = pitch(wet, std::exp2(st / 12));
    // the voices: three wavering taps of what comes in
    wr(0, in);
    const float v = rdf(0, 900 + 300 * std::sin(Tau * lfo)) + rdf(0, 1500 + 420 * std::sin(Tau * lfo2)) + rdf(0, 2400 + 350 * std::sin(Tau * (lfo + .33f)));
    float a, b;tank(*this, ChoirTank, (in + v * .5f) * .45f + back * .45f, .35f + .63f * py, .5f, a, b);
    wet = .5f * (a + b);
    l = low(2, a, .05f + .95f * ps * ps);r = low(3, b, .05f + .95f * ps * ps);break;
  }
  case GardenPrograms + 3: {   // PALINDROME: X a stretch's length, played forwards then backwards; Y feedback; SIFT low-pass
    const int t = int(300 + px * 13800);
    if (++count >= t) { count = 0;mode ^= 1; }
    const float u = float(count);
    const float d = mode ? 2 * u + 2 : float(t);
    const float edge = std::min(1.f, std::min(u, float(t) - u) / 96);
    const float y = rdf(0, std::min(d, float(Mem - 8))) * edge;
    wr(0, in + low(0, y, .03f + .97f * ps * ps) * py * .95f);
    { const float a = .06f + .94f * ps;l = low(2, y, a);r = low(1, y, .5f * a); }break;
  }
  case GardenPrograms + 4: case GardenPrograms + 6: {   // STRETCH (and its GLITCH): X how far slowed, Y feedback, SIFT damping
    const bool glitch = program == 6;
    const float speed = 1 - .96f * std::pow(px, .7f);
    const float g = 1400;
    grain += 1 - speed;   // (how far behind the reading place falls)
    if (grain > Mem - 3 * g) grain = g;
    float y = 0;
    for (int k = 0; k < 2; ++k) {
      phase[k] += 1 / g;
      if (phase[k] >= 1) {
        phase[k] -= 1;head[k] = grain + g;z[k] = 0;
        if (glitch && rnd() < .3f) head[k] = g + rnd() * (Mem - 3 * g);
        z[k] = glitch && rnd() < .2f ? 2.f : 0.f;   // (a grain backwards)
      }
      const float win = std::sin(Pi * phase[k]);
      y += rdf(0, head[k] + z[k] * phase[k] * g) * win * win;
    }
    const float dry = low(0, y, 1 - .9f * ps);
    wr(0, in + dry * py * .9f);
    l = dry;r = low(1, y, 1 - .9f * ps * .8f);break;
  }
  case GardenPrograms + 5: {   // PITCH: X semitones (-12 .. 12), Y feedback (each pass shifted again), SIFT low-pass
    sh.base = 24000;sh.size = 4096;
    const float st = std::round(px * 24) - 12;
    const float back = rdf(0, 2000);
    const float y = pitch(in + back * py * .9f, std::exp2(st / 12));
    wr(0, y);
    l = low(0, y, .04f + .96f * ps * ps);r = low(1, rdf(0, 300) * .7f + y * .3f, .04f + .96f * ps * ps);break;
  }
  default: l = r = 0;break;
  }
  --ptr;if (ptr < 0) ptr += Mem;
}

struct Pending { int string = -1, wait = 0;float amp = 0, place = .3f, soft = .5f;bool tap = false; };
struct Hand {
  double phase = 0;int64_t step = INT64_MIN;
  float drift[2]{}, driftTo[2]{};
  float level = 0;           // a continuous gesture's (rub, bow, scrape)
  int sprout = -1, gesture = -1;
  std::array<Pending, 8> queue{};
  float scrapeAt = 1, scrapeLen = .5f, scrapeTick = 0;
  int lastString = -1;
  bool fresh = false;        // just landed: its first stroke is played, whatever CHANCE says
};

uint32_t xorshift(uint32_t &s) { s ^= s << 13;s ^= s >> 17;s ^= s << 5;return s; }
} // namespace

struct GardenVoice::Impl {
  std::array<String, GardenStrings> str{};
  std::array<Fx, GardenEffects> fx{};
  float memory[GardenEffects][Mem];
  std::array<Hand, GardenHands> hand{};
  uint32_t rng = 1;
  float bridge[GardenSprouts]{}, knock[GardenSprouts]{}, knockAt[GardenSprouts]{};
  Biquad mode[GardenSprouts][3];
  Biquad micHp, micBoom, micLp, micLp2;
  float body = .4f, mic = .5f, sym = .3f, scrapeMic = 0, scrapeLp = 0;
  float follow[GardenEffects]{};
  float level = .0144f, levelGain = 1;   // the leveller's (a power; the gain)
  float fade = 0;
  // the stick's hand
  float stickWas = -2;uint32_t knocksWas = 0;bool stickSeen = false;
  int64_t frames = 0;
  GardenView seen;int scopeAt = 0, scopeSkip = 0;

  float random() { return float(xorshift(rng) >> 8) / 16777216.f; }
  void pluck(int s, float amp, float place, float soft, bool tap);
  void hands(const GardenPatch &, const GardenCtx &, float dt);
  void strings(const GardenPatch &, const GardenCtx &);
  void stick(const GardenCtx &, float dt);
};

// Lay a pluck (or a tap) in a string: the shape of the string pulled at `place`, softened by `soft`, a little grit.
void GardenVoice::Impl::pluck(int s, float amp, float place, float soft, bool tap) {
  if (s < 0 || s >= GardenStrings) return;
  auto &st = str[size_t(s)];st.wake();
  const int L = std::max(4, int(st.len));
  const float at = std::clamp(place, .03f, .5f) * float(L);
  float smooth = 0;const float a = tap ? .9f : std::min(.97f, (.08f + .9f * (1 - soft) * (1 - soft)) * (2.f - 3.4f * std::clamp(place, .03f, .5f)));
  for (int i = 0; i < L; ++i) {
    float shape;
    if (tap) shape = std::fabs(float(i) - at) < std::max(2.5f, float(L) * .06f) ? 1.f : 0.f;
    else shape = float(i) < at ? float(i) / at : float(L - i) / float(L - at);
    shape += (random() - .5f) * .12f * (1 - soft);
    smooth += a * (shape - smooth);
    st.buf[(st.w - L + i) & StringMask] += amp * smooth * (tap ? .9f : .35f);
  }
  if (tap) st.damp = std::max(st.damp, .2f);
  else st.bend = std::max(st.bend, .03f * amp * amp * (1 - soft));   // (up to half a semitone)
}

void GardenVoice::Impl::strings(const GardenPatch &p, const GardenCtx &ctx) {
  // The tunings: from TENSION's lowest string up by SCATTER's intervals, each string a little apart (it is the same
  // instrument for the same recipe); IN KEY each to the nearest note of the key.
  auto moved = [&](int v, int m, float by = .5f) { return clamp01(p.v[size_t(v)] + by * ctx.macro[size_t(m)]); };
  const float tension = p.v[GvTension], scatter = p.v[GvScatter], damp = moved(GvDamp, 3), metal = p.v[GvMetal];
  const bool key = p.choice(GvTuning) && ctx.scaleMask;
  const float t60 = 12 * std::exp2(-damp * 6.5f);
  const float base = 55 * std::exp2(tension * 3.6f);
  for (int s = 0; s < GardenSprouts; ++s)
    for (int j = 0; j < GardenStringsPer; ++j) {
      auto &st = str[size_t(s * GardenStringsPer + j)];
      float semis = scatter * (float(j) * 2.6f + float(s) * 4.1f + (hashUnit(s, j) - .5f) * 5) + (hashUnit(j, s + 9) - .5f) * .4f + ctx.transpose;
      if (key) {   // to the nearest note of the key, counted from A (MIDI 57 is A3, the lowest TENSION's 55 Hz is A1)
        const float midi = 33 + semis + 12 * std::log2(base / 55);
        int best = int(std::lround(midi));float far = 99;
        for (int n = int(midi) - 7; n <= int(midi) + 7; ++n) {
          const int pc = ((n - ctx.root) % 12 + 12) % 12;
          if (!(ctx.scaleMask >> pc & 1)) continue;
          if (std::fabs(float(n) - midi) < far) { far = std::fabs(float(n) - midi);best = n; }
        }
        semis += float(best) - midi;
      }
      const float hz = std::clamp(base * std::exp2(semis / 12), 30.f, 2600.f);
      st.apA = -.62f * metal;
      const float apDelay = 2 * (1 - st.apA) / (1 + st.apA);
      st.lpA = std::clamp(.32f + .55f * metal + .12f * (1 - damp) + .06f * float(j) / 4, .2f, .985f);
      const float lpDelay = (1 - st.lpA) / st.lpA;
      st.lenTo = std::clamp(Rate / hz - apDelay - lpDelay, 4.f, float(StringLen - 8));
      if (st.len < 4.5f) st.len = st.lenTo;
      st.gain = std::pow(10.f, -3 * (Rate / hz) / (Rate * t60));
    }
}

void GardenVoice::Impl::hands(const GardenPatch &p, const GardenCtx &ctx, float dt) {
  auto moved = [&](int v, int m, float by = .5f) { return clamp01(p.v[size_t(v)] + by * ctx.macro[size_t(m)]); };
  for (auto &st : str) { st.bowV = st.rub = st.scrape = 0; }
  const float down = 1 - std::exp(-dt / .05f), up = 1 - std::exp(-dt / .02f), wander = 1 - std::exp(-dt / .2f);
  for (int h = 0; h < GardenHands; ++h) {
    auto &hd = hand[size_t(h)];
    const int want = p.sprout(h), gesture = p.choice(gardenHand(h, GhGesture));
    for (int k = 0; k < 2; ++k) { if (random() < dt * 2.5f) hd.driftTo[k] = random() * 2 - 1;hd.drift[k] += (hd.driftTo[k] - hd.drift[k]) * wander; }
    for (auto &q : hd.queue) if (q.string >= 0 && (q.wait -= int(dt * Rate)) <= 0) { pluck(q.string, q.amp, q.place, q.soft, q.tap);q.string = -1; }   // (a strum's strings, each in its turn)
    const float force = clamp01(moved(gardenHand(h, GhForce), 0) * (1 + .05f * hd.drift[0]));
    const float place = clamp01(moved(gardenHand(h, GhPlace), 2) + .04f * hd.drift[1]);
    const int count = 1 + int(std::lround(p.v[size_t(gardenHand(h, GhSpread))] * (GardenStringsPer - 1)));
    const float chanceOf = p.v[size_t(gardenHand(h, GhChance))];
    const float rate = moved(gardenHand(h, GhRate), 1);
    double cycle, seconds;
    if (p.choice(gardenHand(h, GhSync))) {
      const double bars = syncBars[std::clamp(int(rate * (GardenSyncs - .001f)), 0, GardenSyncs - 1)];
      cycle = ctx.seconds * ctx.tempo / (240 * bars);seconds = 240 * bars / ctx.tempo;
    } else { const float hz = gardenRateHz(rate) * (1 + .02f * hd.drift[0]);hd.phase += double(hz) * dt;cycle = hd.phase;seconds = 1 / hz; }
    const int64_t step = int64_t(std::floor(cycle));const float at = float(cycle - double(step));
    // it lifts before it lands elsewhere, or plays otherwise
    const bool moving = want != hd.sprout || gesture != hd.gesture;
    float to = ctx.running && hd.sprout >= 0 && !moving ? force : 0.f;
    const bool continuous = hd.gesture == GgRub || hd.gesture == GgBow;
    if (moving && (!continuous || hd.level < .004f)) { hd.sprout = want;hd.gesture = gesture;hd.level = 0;hd.step = step;hd.fresh = hd.sprout >= 0; }
    const int first = std::max(0, hd.sprout) * GardenStringsPer + (GardenStringsPer - count) / 2;
    const bool newStep = step != hd.step;hd.step = step;
    // the strings it reaches: `count` about the middle of its sprout
    auto stringOf = [&](int k) { return first + std::clamp(k, 0, count - 1); };
    if (hd.sprout >= 0 && ctx.running && !moving) {
      const bool fires = hd.fresh || (newStep && chance(step, h, 0) < chanceOf);hd.fresh = false;
      switch (hd.gesture) {
      case GgPluck: if (fires) pluck(stringOf(int(chance(step, h, 1) * float(count))), .25f + .75f * force, place * .5f, 1 - .9f * force, false);break;
      case GgTap: if (fires) pluck(stringOf(int(chance(step, h, 1) * float(count))), .2f + .6f * force, place * .5f, 1, true);break;
      case GgStrum:
        if (fires) {   // across them, down and up by turns, faster the harder
          const bool upward = step & 1;const int gap = int(Rate * (.045f - .035f * force));
          for (int k = 0; k < count; ++k) for (auto &q : hd.queue) if (q.string < 0) { q.string = stringOf(upward ? count - 1 - k : k);q.wait = k * gap;q.amp = (.2f + .7f * force) * (1 - .1f * float(k));q.place = place * .5f;q.soft = 1 - .9f * force;q.tap = false;break; }
        }
        break;
      case GgKnock: if (fires) { knock[size_t(hd.sprout)] += .4f + 1.6f * force;knockAt[size_t(hd.sprout)] = place;for (int k = 0; k < GardenStringsPer; ++k) pluck(hd.sprout * GardenStringsPer + k, .04f * force * chance(step, h, 2 + k), .2f, .3f, true); } break;
      case GgScrape:
        if (fires) { hd.scrapeAt = 0;hd.scrapeLen = float(std::min(1.2, std::max(.12, seconds * .8))); }
        break;
      default: break;
      }
    }
    // the continuous ones: a rub, a bow (its strokes turn at the cycle), a scrape under way
    if (hd.gesture == GgRub || hd.gesture == GgBow) {
      const float stroke = hd.gesture == GgBow ? std::min(1.f, std::min(at, 1 - at) * 14) : .55f + .45f * std::sin(Tau * at);
      const float target = to * (chance(step, h, 3) >= chanceOf ? 0.f : 1.f) * stroke;   // (CHANCE: the strokes that are played)
      hd.level += (target - hd.level) * (target > hd.level ? up : down);
      if (hd.level < .001f && target == 0) hd.level = 0;
      if (hd.level > 0 && hd.sprout >= 0)
        for (int k = 0; k < count; ++k) {
          auto &st = str[size_t(stringOf(k))];st.wake();
          const float share = 1.f / std::sqrt(float(count));
          if (hd.gesture == GgBow) { st.bowV = (at < .5f ? 1.f : -1.f) * (.05f + .2f * hd.level) * share;st.bowP = .25f + .5f * place + .2f * force; }   // (PLACE: where the bow sits)
          else st.rub = hd.level * share * (.6f + .4f * std::sin(Tau * (at * (1 + 6 * place) + float(k) * .3f)));   // (PLACE: how quickly the fingers wander)
        }
    } else hd.level += (0 - hd.level) * down;
    if (hd.scrapeAt < 1 && hd.sprout >= 0) {
      hd.scrapeAt += dt / hd.scrapeLen;
      const float speed = std::sin(Pi * std::min(1.f, hd.scrapeAt));
      for (int k = 0; k < count; ++k) { auto &st = str[size_t(stringOf(k))];st.wake();st.scrape = speed * (.3f + .7f * force) * (180 + 900 * force * speed) * (.25f + 2.5f * place * place); }
      if (!ctx.running) hd.scrapeAt = 1;
    }
    hd.lastString = hd.sprout >= 0 ? stringOf(count / 2) : -1;
    seen.hand[size_t(h)] = hd.sprout >= 0 ? std::max({hd.level, hd.scrapeAt < 1 ? force : 0.f, (hd.gesture <= GgTap || hd.gesture == GgKnock) ? force * std::exp(-at * 6) : 0.f}) : 0.f;
    seen.at[size_t(h)] = int8_t(hd.sprout >= 0 ? hd.lastString : -1);
  }
}

// The player's hand on the stick: across the strings (each crossed is plucked as hard as the hand moves), up a bow, down
// the palm, the click a knock.
void GardenVoice::Impl::stick(const GardenCtx &ctx, float dt) {
  const auto &k = ctx.stick;
  if (!k.on) { stickSeen = false;seen.at[GardenHands] = -1;seen.hand[GardenHands] = 0;for (auto &st : str) st.palm = 0;knocksWas = k.knocks;return; }
  const float pos = std::clamp((k.x + 1) * .5f, 0.f, .9999f) * GardenStrings;
  const int now = int(pos);
  if (stickSeen && stickWas >= 0) {
    const int was = int(stickWas);
    const float speed = std::fabs(pos - stickWas) / std::max(dt, 1e-4f);   // strings a second
    if (now != was) {
      const int dir = now > was ? 1 : -1;
      for (int s = was + dir; s != now + dir; s += dir) pluck(s, std::clamp(.15f + speed * .012f, .15f, 1.f), .18f, 1 - std::clamp(speed * .01f, .1f, .9f), false);
    }
  }
  if (knocksWas != k.knocks) { knock[size_t(now / GardenStringsPer)] += 1.5f;knocksWas = k.knocks; }
  stickWas = pos;stickSeen = true;
  for (int i = 0; i < GardenStrings; ++i) str[size_t(i)].palm = k.y < -.15f && i / GardenStringsPer == now / GardenStringsPer ? std::min(1.f, -k.y) * .8f : 0.f;
  if (k.y > .15f) { auto &st = str[size_t(now)];st.wake();st.bowV = .05f + .2f * k.y;st.bowP = .4f + .5f * k.y; }
  seen.at[GardenHands] = int8_t(now);seen.hand[GardenHands] = std::max(.25f, std::fabs(k.y));
}

GardenVoice::GardenVoice() : impl(new Impl) { reset(1); }
GardenVoice::~GardenVoice() { delete impl; }
const GardenView &GardenVoice::view() const { return impl->seen; }

void GardenVoice::reset(uint32_t seed) {
  auto &m = *impl;
  for (auto &st : m.str) st = String{};
  for (auto &h : m.hand) h = Hand{};
  std::fill(std::begin(m.knockAt), std::end(m.knockAt), .5f);
  for (int e = 0; e < GardenEffects; ++e) {
    auto &f = m.fx[size_t(e)];f = Fx{};f.mem = m.memory[e];f.effect = e;f.rng = seed * 2654435761u + uint32_t(e) * 40503u + 1;
    std::memset(m.memory[e], 0, sizeof m.memory[e]);
  }
  m.rng = seed * 0x9e3779b9u ^ 0x7f4a7c15u;if (!m.rng) m.rng = 1;
  std::fill(std::begin(m.bridge), std::end(m.bridge), 0.f);std::fill(std::begin(m.knock), std::end(m.knock), 0.f);
  // each panel's three resonances: the box low, the panel, a ring higher up (a little different on each)
  for (int s = 0; s < GardenSprouts; ++s) {
    m.mode[s][0].set(2, 118 + 60 * hashUnit(s, 1), 2.5f, Rate);
    m.mode[s][1].set(2, 290 + 170 * hashUnit(s, 2), 3.5f, Rate);
    m.mode[s][2].set(2, 880 + 600 * hashUnit(s, 3), 4.5f, Rate);
    for (auto &b : m.mode[s]) b.clear();
  }
  // the contact microphone and the preamplifier: the recordings sit almost all below 1 kHz, with a boom near 150 Hz
  m.micHp.set(1, 42, .7f, Rate);m.micBoom.set(3, 155, .8f, Rate, 6);m.micLp.set(0, 2100, .6f, Rate);m.micLp2.set(0, 5200, .7f, Rate);
  m.micHp.clear();m.micBoom.clear();m.micLp.clear();m.micLp2.clear();
  m.scrapeMic = m.scrapeLp = 0;std::fill(std::begin(m.follow), std::end(m.follow), 0.f);
  m.level = .0144f;m.levelGain = 1;m.fade = 0;m.stickWas = -2;m.stickSeen = false;m.knocksWas = 0;m.frames = 0;
  m.seen = GardenView{};for (auto &a : m.seen.at) a = -1;
  m.scopeAt = m.scopeSkip = 0;
}

void GardenVoice::render(const GardenPatch &p, const GardenCtx &ctx, float *out, int n) {
  auto &m = *impl;
  auto moved = [&](int v, int mc, float by = .5f) { return clamp01(p.v[size_t(v)] + by * ctx.macro[size_t(mc)]); };
  m.strings(p, ctx);
  m.body = p.v[GvBody];m.sym = p.v[GvSympathy];
  const float micGain = .25f * std::exp(p.v[GvMic] * 4.2f) * (p.v[GvMic] > .5f ? std::exp(4 * (p.v[GvMic] - .5f)) : 1.f);
  const float inGain = 2 * p.v[GvInput] * p.v[GvInput];
  const int route = p.choice(GvRoute), follow = p.choice(GvFollow);const float depth = p.v[GvDepth];
  // the leveller's loudness follows the hands' FORCE: a garden played softly stays softer
  float force = 0;int playing = 0;
  for (int h = 0; h < GardenHands; ++h) if (p.sprout(h) >= 0) { force += moved(gardenHand(h, GhForce), 0);++playing; }
  const float loud = .12f * std::exp2(((playing ? force / float(playing) : .6f) - .6f) * 2);
  // the processors' knobs and clocks (set per block; a program change fades out and in)
  float mix[GardenEffects], level[GardenEffects], back[GardenEffects], knobs[GardenEffects][3];
  for (int e = 0; e < GardenEffects; ++e) {
    auto &f = m.fx[size_t(e)];
    const int want = p.program(e);
    if (f.program < 0) f.choose(want);
    else if (want != f.program && !f.changing) { f.changing = 1;f.nextProgram = want; }
    const float hz = gardenClockHz(moved(gardenEffect(e, GeClock), 8));
    if (std::fabs(hz - f.hz) > 1 || f.quant == 0) {
      f.hz = hz;f.ratio = hz / Rate;
      const float edge = std::min(hz * .45f, 19000.f);
      f.pre.set(0, edge, .65f, Rate);f.post[0].set(0, edge, .65f, Rate);f.post[1].set(0, edge, .65f, Rate);
      // the word: 16 bits at the clock's own rate, shorter as it slows
      const float bits = 9 + 7 * clamp01((hz - 5000) / 27768);
      f.quant = std::exp2(bits - 1);
    }
    knobs[e][0] = moved(gardenEffect(e, GeX), 4 + e);knobs[e][1] = p.v[size_t(gardenEffect(e, GeY))];knobs[e][2] = p.v[size_t(gardenEffect(e, GeSift))];
    mix[e] = moved(gardenEffect(e, GeMix), 7);
    const float lv = p.v[size_t(gardenEffect(e, GeLevel))];
    level[e] = lv <= .5f ? 4 * lv * lv : std::exp2((lv - .5f) * 10);back[e] = lv <= .5f ? 1.f : 1 / std::sqrt(level[e]);
  }
  // FOLLOW: each processor's loudness on a knob of the next (as the instrument's envelope follower patched into CV)
  if (follow != GfwOff)
    for (int e = 1; e < GardenEffects; ++e) {
      const float by = depth * std::min(1.f, m.follow[e - 1] * m.levelGain * 6);
      if (follow == GfwMix) mix[e] = clamp01(mix[e] + by);else knobs[e][follow - GfwX] = clamp01(knobs[e][follow - GfwX] + by);
    }
  GardenCtx now = ctx;
  for (int f0 = 0; f0 < n; ++f0) {
    if (f0 % Block == 0) { now.seconds = ctx.seconds + f0 / Rate;const float dt = float(std::min(Block, n - f0)) / Rate;m.hands(p, now, dt);m.stick(now, dt); }
    // ---- the strings, sprout by sprout, and their bridges
    float micSum = 0;
    for (int s = 0; s < GardenSprouts; ++s) {
      float sum = 0;
      const float couple = m.sym * (.008f + .012f * m.sym);   // (more and the strings drive each other for ever)
      for (int j = 0; j < GardenStringsPer; ++j) {
        auto &st = m.str[size_t(s * GardenStringsPer + j)];
        if (st.asleep()) { st.out = 0;continue; }
        st.len += (st.lenTo - st.len) * .002f;
        st.bend *= .99985f;   // (about 150 ms)
        float y = st.read(st.len * (1 - st.bend));
        st.lp += st.lpA * (y - st.lp);
        float v = st.lp * st.gain * (1 - std::max(st.damp, st.palm));
        { const float d = v - st.dcX + .9985f * st.dcY;st.dcX = v;st.dcY = d;v = d; }   // (about 10 Hz)
        for (int k = 0; k < 2; ++k) { const float o = st.apA * v + st.ax[k] - st.apA * st.ay[k];st.ax[k] = v;st.ay[k] = o;v = o; }
        float push = couple * (m.bridge[s] - st.out);
        if (st.bowV != 0) {   // the bow: what it drags against how the string moves, through the friction curve
          const float dv = st.bowV - y, slope = 5 - 4 * st.bowP;
          const float table = std::min(1.f, std::pow(std::fabs(dv * slope) + .75f, -4.f));
          push += dv * table * .5f;
        }
        if (st.rub > 0) push += (m.random() - .5f) * st.rub * .05f * (1 + std::min(1.f, std::fabs(y)) * 2);
        if (st.scrape > 0) {   // the winding under a nail: a knock each turn passed
            const float rate = st.scrape / Rate;
          if (m.random() < rate) { const float k = (m.random() * .5f + .5f) * .04f;push += k;m.scrapeMic += k * .6f; }
        }
        st.damp *= .9993f;
        st.buf[st.w & StringMask] = std::clamp(v + push, -4.f, 4.f);
        st.w = (st.w + 1) & StringMask;
        st.out = y;sum += y;
        const float a = std::fabs(y);
        st.env = std::max(st.env * .9995f, a);
        st.idle = a < 2e-5f && st.bowV == 0 && st.rub == 0 && st.scrape == 0 ? st.idle + 1 : 0;
      }
      m.bridge[s] = sum;
      // the panel under it, and the microphone on it
      const float kn = m.knock[s];m.knock[s] = 0;
      const float excite = sum + kn, deep = m.knockAt[s];
      const float res = m.mode[s][0].run(excite) * (.4f + 2 * deep) + m.mode[s][1].run(excite) + m.mode[s][2].run(excite) * (1.4f - 1.2f * deep);
      m.scrapeMic += kn * (1 - deep) * .25f;   // (the edge: a click the microphone hears direct)
      const float here = sum * (1 - .7f * m.body) + m.body * 2.6f * res;
      micSum += here;
    }
    // the scrape's grit, brighter than the strings, into the microphones directly
    m.scrapeLp += .35f * (m.scrapeMic - m.scrapeLp);const float grit = m.scrapeMic - m.scrapeLp;m.scrapeMic *= .6f;
    float x = m.micHp.run((micSum * .5f + grit * 1.5f));
    x = m.micLp2.run(m.micLp.run(m.micBoom.run(x)));
    x = std::tanh(x * micGain * .9f) / .9f;   // the preamplifier
    // ---- what is fed comes in with it (into every processor that hears the microphones)
    float inL = x, inR = x;
    if (ctx.in) { inL += ctx.in[f0 * 2] * inGain;inR += ctx.in[f0 * 2 + 1] * inGain; }
    // ---- the processors
    float o[GardenEffects][2];
    auto stage = [&](int e, float l, float r) {
      auto &f = m.fx[size_t(e)];
      const float dl = l, dr = r;   // (the dry, as it came)
      l *= level[e];r *= level[e];
      f.clip = std::max(f.clip * .9995f, std::max(std::fabs(l), std::fabs(r)));
      // the knobs smoothed as the program reads them, per tick
      float wl = 0, wr = 0;
      const float mono = f.pre.run(std::clamp(.5f * (l + r), -1.f, 1.f));
      f.acc += f.ratio;
      const float knobA = 1 - std::exp(-1 / (.02f * f.hz));
      while (f.acc >= 1) {
        f.acc -= 1;
        const float t = 1 - f.acc / f.ratio;   // where between the last host sample and this one the tick falls
        float word = f.lastIn + (mono - f.lastIn) * std::clamp(t, 0.f, 1.f);
        word = std::round(word * f.quant) / f.quant;
        f.px += knobA * (knobs[e][0] - f.px);f.py += knobA * (knobs[e][1] - f.py);f.ps += knobA * (knobs[e][2] - f.ps);
        float a, b;f.tick(word, a, b);
        if (f.changing) {   // a program change: out, the new one, in
          f.fade = std::max(0.f, f.fade - 1 / (.01f * f.hz));
          if (f.fade <= 0) { f.choose(f.nextProgram);f.changing = 0; }
        } else f.fade = std::min(1.f, f.fade + 1 / (.01f * f.hz));
        f.out1[0] = f.out0[0];f.out1[1] = f.out0[1];
        f.out0[0] = std::round(sat(a) * f.quant) / f.quant * f.fade;f.out0[1] = std::round(sat(b) * f.quant) / f.quant * f.fade;
      }
      f.lastIn = mono;
      const float k = std::clamp(f.acc / std::max(f.ratio, 1e-3f), 0.f, 1.f);   // (one tick late: between the last two)
      wl = f.post[0].run(f.out1[0] + (f.out0[0] - f.out1[0]) * k) * 1.6f * back[e];
      wr = f.post[1].run(f.out1[1] + (f.out0[1] - f.out1[1]) * k) * 1.6f * back[e];
      o[e][0] = dl * (1 - mix[e]) + wl * mix[e];o[e][1] = dr * (1 - mix[e]) + wr * mix[e];
      const float lv = .5f * (std::fabs(o[e][0]) + std::fabs(o[e][1]));
      m.follow[e] += (lv - m.follow[e]) * (lv > m.follow[e] ? .004f : .0002f);
    };
    float l = 0, r = 0;
    auto pan = [&](const float *s, float left, float right) { l += s[0] * left + s[1] * (1 - right) * .3f;r += s[1] * right + s[0] * (1 - left) * .3f; };
    switch (route) {
    case GrParallel: stage(0, inL, inR);stage(1, inL, inR);stage(2, inL, inR);pan(o[0], 1, .4f);pan(o[1], .8f, .8f);pan(o[2], .4f, 1);l *= .6f;r *= .6f;break;
    case GrTwoOne: stage(0, inL, inR);stage(1, o[0][0], o[0][1]);stage(2, inL, inR);pan(o[1], 1, .5f);pan(o[2], .5f, 1);l *= .75f;r *= .75f;break;
    case GrOneTwo: stage(0, inL, inR);stage(1, inL, inR);stage(2, o[1][0], o[1][1]);pan(o[0], 1, .5f);pan(o[2], .5f, 1);l *= .75f;r *= .75f;break;
    default: stage(0, inL, inR);stage(1, o[0][0], o[0][1]);stage(2, o[1][0], o[1][1]);l = o[2][0];r = o[2][1];break;
    }
    // ---- the leveller: slowly to one loudness (quiet passages are left quiet), the peaks rounded off
    const float e2 = .5f * (l * l + r * r);
    m.level += (e2 - m.level) * .00005f;   // (about half a second)
    const float rms = std::sqrt(m.level);
    const float want = rms > .0015f ? std::clamp(loud / rms, .3f, 8.f) : m.levelGain;
    m.levelGain += (want - m.levelGain) * (want < m.levelGain ? .0002f : .00004f);   // (down at once, up in about half a second)
    m.fade = std::min(1.f, m.fade + 1.f / 1323);
    float ol = std::tanh(l * m.levelGain * .9f) / .9f * m.fade, orr = std::tanh(r * m.levelGain * .9f) / .9f * m.fade;
    if (!std::isfinite(ol) || !std::isfinite(orr)) { const uint32_t s = m.rng;const auto was = m.seen;reset(s);m.seen = was;ol = orr = 0; }
    out[f0 * 2] = ol;out[f0 * 2 + 1] = orr;
    if (++m.scopeSkip >= 8) {
      m.scopeSkip = 0;
      const size_t k = size_t(m.scopeAt);m.scopeAt = (m.scopeAt + 1) % GardenScope;
      m.seen.left[k] = ol;m.seen.right[k] = orr;
    }
  }
  m.frames += n;
  for (int i = 0; i < GardenStrings; ++i) m.seen.string[size_t(i)] = std::min(1.f, std::sqrt(m.str[size_t(i)].env * 8));
  for (int s = 0; s < GardenSprouts; ++s) m.seen.mic[size_t(s)] = std::min(1.f, std::fabs(m.bridge[s]) * 4);
  for (int e = 0; e < GardenEffects; ++e) { m.seen.effect[size_t(e)] = std::min(1.f, m.follow[e] * 4);m.seen.clip[size_t(e)] = std::min(1.f, m.fx[size_t(e)].clip); }
  ++m.seen.serial;
}
} // namespace amalthea
