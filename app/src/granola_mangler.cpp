// MANGLER's audio (granola_mangler.hpp; docs/GRANOLA.md).
#include "granola_mangler.hpp"
#include "core.hpp"
#include "native_fx.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
namespace amalthea {
namespace {
constexpr double Rate = GranolaRate;
constexpr int Fade = 132;                 // 3 ms: every jump of the read is crossfaded over it
constexpr int Patience = int(Rate / 4);   // a new loop waits for a piece's end at most 250 ms
uint32_t mix32(uint32_t h) { h ^= h >> 16; h *= 0x7feb352du; h ^= h >> 15; h *= 0x846ca68bu; h ^= h >> 16; return h; }
uint32_t next(uint32_t &s) { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
float unit(uint32_t &s) { return float(next(s) >> 8) * (1.f / 16777216.f); }
} // namespace

struct Mangler::Voice {
  bool on = false;
  float gain = 0;                 // rises and falls over Fade (a voice coming or going, a drop-out)
  int step = 0, pass = 0;         // the piece played in this pass, and the pass
  int slot = 0;                   // which piece of the loop
  double base = 0, span = 0;      // what this pass of the piece reads: from `base`, `span` frames
  double into = 0;                // frames into the span
  int repeats = 1, repeat = 0;    // a stutter plays the span `repeats` times
  int dir = 1, level = 0;double ratio = 1, factor = 1;   // factor: a glitch's octave on top of PITCH
  bool drop = false;
  double last = -1, lastStep = 0;int lastLevel = 0;   // where the read was, to notice a jump
  float fade = 0;double fadeAt = 0, fadeStep = 0;int fadeLevel = 0;
  float resL = 0, resR = 0;       // what an interrupted crossfade still owed, dying away
  uint32_t rng = 1;
  double interval = 1;            // this voice's own interval
  float gl = 1, gr = 1;
};

Mangler::Mangler() : voices(new Voice[MaxVoices]) {
  for (int k = 0; k < MaxVoices; ++k) voices[size_t(k)].rng = 0x2545f491u * uint32_t(k + 3);
  echo = makeNativeFx(FxType::Transverb);   // its buffers are made here, never on the audio thread
}
Mangler::~Mangler() = default;

void Mangler::reset(const GranolaSample *s) {
  sample = s;layout = Layout{};waiting = false;travelled = 0;idle = true;shortest = 1e9;
  for (int k = 0; k < MaxVoices; ++k) { auto &v = voices[size_t(k)]; uint32_t r = v.rng; v = Voice{}; v.rng = r; }
  if (echo) echo->clear();
  echoOn = false;
}
void Mangler::restart() { travelled = 0; jump = true; }

Mangler::Layout Mangler::makeLayout(const ManglerControls &c) const {
  Layout l;
  const double frames = sample ? sample->frames : 0;
  // MIN LOOP: the loop is never shorter, nor cut into pieces shorter (granolaManglePiecesFit, for the screen).
  const double least = std::max(64.0, double(c.minLoop) * Rate);
  l.length = std::clamp(double(granolaMangleLengthSeconds(c.length)) * Rate, std::min(least, frames), frames);
  double start = std::fmod(double(c.position) * frames + travelled, frames);
  if (start < 0) start += frames;
  l.start = std::floor(start);
  l.pieces = std::clamp(std::min(granolaManglePieces(c.splice), int(l.length / least + 1e-6)), 1, MaxPieces);
  l.piece = l.length / l.pieces;
  for (int i = 0; i < l.pieces; ++i) l.order[size_t(i)] = int8_t(i);
  // Spliced in an order of its own for the design and the number of pieces: the same order for as
  // long as both are left, which is what a spliced loop is.
  for (int i = l.pieces - 1; i > 0; --i) {
    int j = int(mix32(c.seed ^ uint32_t(i * 7919 + l.pieces * 104729)) % uint32_t(i + 1));
    std::swap(l.order[size_t(i)], l.order[size_t(j)]);
  }
  l.key = long(l.start) * 64 + long(l.length) % 1000003 * 17 + l.pieces * 131 + long(c.seed % 9973);
  return l;
}

void Mangler::apply(const Layout &l) { layout = l; waiting = false; waited = 0; }

// A piece begins: which piece, which way, at what pitch, and whether GLITCH breaks it.
void Mangler::beginPiece(Voice &v, const ManglerControls &c, bool lead) {
  const int pieces = layout.pieces, mode = granolaMangleDirection(c.direction);
  if (v.step >= pieces) {
    v.step = 0; ++v.pass;
    if (lead) {   // a pass is over: TRAVEL moves the loop, and a loop that was waiting takes over
      const double move = double(granolaMangleTravel(c.travel)) * layout.length;
      if (std::fabs(move) >= 1) { travelled += move; pending = makeLayout(c); waiting = true; }
    }
  }
  if (lead && waiting) { apply(pending); v.step %= layout.pieces; }
  const int n = layout.pieces;
  bool backwards = mode == MdReverse || (mode == MdPingPong && v.pass % 2);
  v.slot = backwards ? n - 1 - v.step % n : v.step % n;
  if (mode == MdScatter) { v.slot = int(next(v.rng) % uint32_t(n)); backwards = unit(v.rng) < .5f; }
  v.dir = backwards ? -1 : 1;
  v.factor = 1;
  v.repeats = 1; v.drop = false;
  double length = layout.piece;
  // GLITCH: the chance a piece is broken, and at the top a second break on top of the first.
  const float g = std::clamp(c.glitch, 0.f, 1.f);
  bool marked = false;
  // A stutter or a stick repeats a span no shorter than MIN LOOP: fewer repeats, or none.
  const double least = std::max(16.0, double(c.minLoop) * Rate);
  auto fit = [&](int repeats) { repeats = std::min(repeats, int(length / least)); return repeats < 2 ? 1 : repeats; };
  for (int roll = 0; roll < 2; ++roll) {
    if (unit(v.rng) >= (roll ? g * g * .6f : g * .85f)) break;
    const float kind = unit(v.rng);
    if (kind < .30f) { static const int r[] = {2, 2, 3, 4, 4, 6, 8, 16}; v.repeats = fit(r[next(v.rng) % 8]); }          // a stutter
    else if (kind < .50f) v.dir = -v.dir;                                                                       // turned round
    else if (kind < .64f) {                                                                                     // stuck, like a scratched disc
      const double stick = std::max(least, Rate * (.008 + .037 * unit(v.rng)));
      v.repeats = fit(std::min(48, int(length / stick)));
    } else if (kind < .80f) {                                                                                   // an octave (or a fifth) away, at once
      const int iv = c.harmonyCount ? c.harmony[size_t(next(v.rng) % uint32_t(c.harmonyCount))] : 12;
      v.factor = std::pow(2.0, (unit(v.rng) < .35f ? -std::abs(iv) : iv) / 12.0);
    } else if (kind < .92f) v.drop = true;                                                                      // a drop-out
    else v.slot = int(next(v.rng) % uint32_t(n));                                                               // a skip to another piece
    marked = true;
  }
  tune(v, c);
  v.span = std::max(8.0, length / v.repeats);
  // The shortest thing played: the span a stutter or a stick repeats, else the piece.
  shortest = std::min(shortest, (v.repeats > 1 ? v.span : layout.piece) / Rate);
  v.base = layout.start + layout.order[size_t(v.slot)] * layout.piece;
  v.repeat = 0; v.into = 0;
  if (marked && eventCount < 16 && sample && sample->frames) eventAt[eventCount++] = float(std::fmod(v.base, double(sample->frames)) / sample->frames);
}

// The voice's pitch: PITCH (with TUNE and FINE), its interval, a glitch's octave. A change of PITCH
// is heard at once (crossfaded, never slid).
void Mangler::tune(Voice &v, const ManglerControls &c) {
  v.ratio = std::clamp(std::pow(2.0, std::clamp(c.semis, -36.0, 36.0) / 12) * v.interval * v.factor, 1.0 / 8, 8.0);
  v.level = v.ratio > 1.9 ? (v.ratio > 3.8 ? 2 : 1) : 0;   // pitched up: the band-limited copies, as the grains read them
}

// The sample, stereo, cubically interpolated, round its end; `level` is a band-limited copy.
void Mangler::sampleAt(double pos, int level, float &l, float &r) const {
  const auto &d = sample->level[size_t(level)];
  const long frames = long(d.size() / 2);
  double p = pos / double(1 << level);
  p = std::fmod(p, double(frames));
  if (p < 0) p += double(frames);
  const long i = long(p);
  const float f = float(p - double(i));
  float y[2];
  if (i >= 1 && i + 2 < frames) {
    const int16_t *q = d.data() + (i - 1) * 2;
    for (int c = 0; c < 2; ++c) {
      float xm = q[c], x0 = q[2 + c], x1 = q[4 + c], x2 = q[6 + c];
      float c1 = .5f * (x1 - xm), c2 = xm - 2.5f * x0 + 2 * x1 - .5f * x2, c3 = .5f * (x2 - xm) + 1.5f * (x0 - x1);
      y[c] = ((c3 * f + c2) * f + c1) * f + x0;
    }
  } else {
    for (int c = 0; c < 2; ++c) {
      auto at = [&](long j) { j %= frames; if (j < 0) j += frames; return float(d[size_t(j) * 2 + size_t(c)]); };
      float xm = at(i - 1), x0 = at(i), x1 = at(i + 1), x2 = at(i + 2);
      float c1 = .5f * (x1 - xm), c2 = xm - 2.5f * x0 + 2 * x1 - .5f * x2, c3 = .5f * (x2 - xm) + 1.5f * (x0 - x1);
      y[c] = ((c3 * f + c2) * f + c1) * f + x0;
    }
  }
  l = y[0] * (1.f / 32768.f); r = y[1] * (1.f / 32768.f);
}

// The ECHO: TRANSVERB's two heads, each at an interval in the key (one often a plain echo), at
// distances and feedbacks drawn from the design; ECHO TIME is its buffer, ECHO how much comes back.
void Mangler::configureEcho(const ManglerControls &c) {
  uint32_t s = c.seed ^ 0x51ed270bu;
  auto pick = [&](bool plainOften) {
    if (plainOften && unit(s) < .4f) return 0;
    static const int pool[] = {12, -12, 7, 19, 24, 12, -12};
    int iv = pool[next(s) % 7];
    if (c.harmonyCount && unit(s) < .5f) iv = c.harmony[size_t(next(s) % uint32_t(c.harmonyCount))];
    return iv;
  };
  const int speed1 = pick(true), speed2 = pick(false);
  const float amount = std::round(std::clamp(c.echo, 0.f, 1.f) * 40) / 40;
  uint8_t v[12] = {};
  const double ms = granolaMangleEchoSeconds(c.echoTime) * 1000;
  v[0] = uint8_t(std::clamp(std::lround(100 * std::log(ms) / std::log(3000.0)), 0L, 100L));
  v[1] = uint8_t(36 + speed1);
  v[2] = uint8_t(std::lround((20 + 50 * amount) * (.6f + .4f * unit(s))));
  v[3] = uint8_t(30 + next(s) % 71);
  v[4] = uint8_t(70 + next(s) % 31);
  v[5] = uint8_t(36 + speed2);
  v[6] = uint8_t(std::lround((15 + 50 * amount) * (.6f + .4f * unit(s))));
  v[7] = uint8_t(next(s) % 101);
  v[8] = uint8_t(50 + next(s) % 51);
  v[9] = 50;                                     // HI-FI
  v[10] = unit(s) < .15f ? 100 : 0;              // now and then TOMSOUND, Transverb's own double-stepping
  if (!echoOn || std::memcmp(v, echoValues, sizeof v)) { echo->configure(v, 120); std::memcpy(echoValues, v, sizeof v); }
}

void Mangler::render(float *out, int n, const ManglerControls &c) {
  if (!sample || sample->frames < 64) return;
  const double frames = sample->frames;
  // Stopped, with nothing left sounding: only the ECHO's tail rings on (twelve seconds at most).
  if (idle && !c.playing) {
    if (!echoOn) return;
    if ((quiet += n) > int(Rate * 12) || c.echo <= .005f) { echo->clear(); echoOn = false; return; }
    float wet[512] = {};
    for (int at = 0; at < n; at += 32) echo->process(wet + at * 2, std::min(32, n - at));
    const float g = .8f * std::clamp(c.echo, 0.f, 1.f);
    for (int f = 0; f < n * 2; ++f) out[f] += wet[f] * g;
    return;
  }
  quiet = 0;
  // ---- the loop: a new one waits for a piece to end (or a quarter of a second)
  if (idle) {
    apply(makeLayout(c));
    for (int k = 0; k < MaxVoices; ++k) { auto &v = voices[size_t(k)]; v.on = false; v.gain = 0; v.last = -1; v.fade = 0; v.resL = v.resR = 0; }
    idle = false;
  } else if (jump) {   // POSITION by hand: the loop starts again there, at once
    apply(makeLayout(c));
    for (int k = 0; k < MaxVoices; ++k) { auto &v = voices[size_t(k)]; if (!v.on) continue; v.pass = 0; v.step = k ? k * std::max(1, layout.pieces / std::max(1, c.voices)) % layout.pieces : 0; beginPiece(v, c, false); }
  } else {
    Layout want = makeLayout(c);
    if (want.key != layout.key && (!waiting || want.key != pending.key)) { pending = want; waiting = true; waited = 0; }
    if (waiting && (waited += n) > Patience) {
      apply(pending);
      for (int k = 0; k < MaxVoices; ++k) { auto &v = voices[size_t(k)]; if (v.on) { v.step %= layout.pieces; beginPiece(v, c, false); } }
    }
  }
  // ---- the voices: their intervals and places from the design
  const int count = std::clamp(c.voices, 1, MaxVoices);
  float tmp[512];
  std::fill(tmp, tmp + n * 2, 0.f);
  for (int k = 0; k < MaxVoices; ++k) {
    auto &v = voices[size_t(k)];
    const bool wanted = k < count && c.playing;
    if (k == 0) v.interval = 1;
    else {
      // Two different intervals of the key for the second and third voices.
      const int h = std::max(1, c.harmonyCount);
      int a = int(mix32(c.seed + 11) % uint32_t(h)), b = int(mix32(c.seed + 23) % uint32_t(h));
      if (b == a && h > 1) b = (b + 1) % h;
      const int iv = c.harmonyCount ? c.harmony[size_t(k == 1 ? a : b)] : (k == 1 ? 12 : 7);
      v.interval = std::pow(2.0, iv / 12.0);
    }
    const float place = k == 0 ? 0.f : (k == 1 ? -1.f : 1.f) * std::clamp(c.width, 0.f, 1.f);
    const float ang = (place + 1) * 3.14159265f / 4, norm = 1.f / std::sqrt(float(count));
    v.gl = std::min(1.f, std::cos(ang) * 1.4142f) * norm; v.gr = std::min(1.f, std::sin(ang) * 1.4142f) * norm;
    if (wanted && !v.on) {
      // A voice joining starts its own way into the loop: another piece, or another place in a whole one.
      v.on = true; v.gain = 0; v.last = -1; v.fade = 0;
      const auto &lead = voices[0];
      v.pass = lead.pass; v.step = k == 0 ? 0 : (lead.step + k * std::max(1, layout.pieces / count)) % layout.pieces;
      beginPiece(v, c, k == 0);
      if (layout.pieces == 1 && k) v.into = v.span * k / count;
    }
    if (!v.on) continue;
    tune(v, c);
    for (int f = 0; f < n; ++f) {
      const double pos = v.dir > 0 ? v.base + v.into : v.base + v.span - v.into;
      const double step = v.dir * v.ratio;
      // A jump: anything but the next frame along the way it was going, or another pitch. The old read
      // carries on under the new one for 3 ms.
      if (v.last >= 0 && (std::fabs(pos - (v.last + v.lastStep)) > 1.5 || std::fabs(step - v.lastStep) > 1e-9 || v.level != v.lastLevel)) {
        if (v.fade > 0) { float ol, orr, nl, nr; sampleAt(v.fadeAt, v.fadeLevel, ol, orr); sampleAt(v.last, v.lastLevel, nl, nr); v.resL += v.fade * (ol - nl); v.resR += v.fade * (orr - nr); }
        v.fade = 1; v.fadeAt = v.last; v.fadeStep = v.lastStep; v.fadeLevel = v.lastLevel;
      }
      float l, r;
      sampleAt(pos, v.level, l, r);
      if (v.fade > 0) {
        v.fadeAt += v.fadeStep;
        float ol, orr;sampleAt(v.fadeAt, v.fadeLevel, ol, orr);
        l += (ol - l) * v.fade; r += (orr - r) * v.fade;
        v.fade = std::max(0.f, v.fade - 1.f / Fade);
      }
      l += v.resL; r += v.resR; v.resL *= .985f; v.resR *= .985f;
      const float target = wanted && !v.drop ? 1.f : 0.f;
      v.gain += std::clamp(target - v.gain, -1.f / Fade, 1.f / Fade);
      tmp[f * 2] += l * v.gain * v.gl;
      tmp[f * 2 + 1] += r * v.gain * v.gr;
      v.last = pos; v.lastStep = step; v.lastLevel = v.level;
      // ---- on along the span; its end is the next repeat, the next piece or the next pass
      v.into += v.ratio;
      while (v.into >= v.span) {
        v.into -= v.span;
        if (++v.repeat >= v.repeats) { ++v.step; beginPiece(v, c, k == 0); v.into = std::min(v.into, v.span - 1); }
      }
    }
    if (!wanted && v.gain <= 0) v.on = false;
  }
  jump = false;
  if (!c.playing && !voices[0].on && !voices[1].on && !voices[2].on) idle = true;
  // ---- CRUSH: fewer bits (16 to 4) and a lower rate (to 1/24) together
  const float crush = std::clamp(c.crush, 0.f, 1.f);
  if (crush > .005f) {
    const float levels = std::pow(2.f, 15 - 11 * crush), hold = 1 + 23 * crush * crush;
    for (int f = 0; f < n; ++f) {
      crushPhase += 1;
      if (crushPhase >= hold) { crushPhase -= hold; for (int ch = 0; ch < 2; ++ch) crushHold[ch] = std::round(tmp[f * 2 + ch] * levels) / levels; }
      tmp[f * 2] = crushHold[0]; tmp[f * 2 + 1] = crushHold[1];
    }
  }
  // ---- ECHO (TRANSVERB), on what has been mangled and crushed; off, it costs nothing
  const float amount = std::clamp(c.echo, 0.f, 1.f);
  if (amount > .005f && echo) {
    configureEcho(c);
    echoOn = true;
    float wet[512];
    std::copy(tmp, tmp + n * 2, wet);
    for (int at = 0; at < n; at += 32) echo->process(wet + at * 2, std::min(32, n - at));
    const float g = .8f * amount;
    for (int f = 0; f < n * 2; ++f) tmp[f] += wet[f] * g;
  } else if (echoOn) { echo->clear(); echoOn = false; }
  for (int f = 0; f < n * 2; ++f) out[f] += tmp[f];
  (void)frames;
}

GranolaState::Mangle Mangler::view() const {
  GranolaState::Mangle m;
  const double frames = sample && sample->frames ? sample->frames : 1;
  m.start = float(layout.start / frames); m.length = float(layout.length / frames); m.pieces = layout.pieces;
  m.voices = 0;
  for (int k = 0; k < MaxVoices; ++k) {
    const auto &v = voices[size_t(k)];
    if (!v.on || idle) continue;
    double pos = v.dir > 0 ? v.base + v.into : v.base + v.span - v.into;
    pos = std::fmod(pos, frames); if (pos < 0) pos += frames;
    m.head[size_t(m.voices++)] = float(pos / frames);
  }
  return m;
}

int Mangler::events(float *at, int most) {
  const int k = std::min(most, eventCount);
  std::copy(eventAt, eventAt + k, at);
  eventCount = 0;
  return k;
}
} // namespace amalthea
