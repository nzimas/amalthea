// MORPHINE's voice in a row (morphine.hpp): the waves read from the card, the row's clock and steps, the voice itself
// (src/morphine/, 32 kHz in blocks of 64), and its way up to 44.1 kHz.
//
// A hit begins with the voice's next block, two milliseconds at most from its step. A new hit cuts the last one: the
// voice fades it over a block and begins, as the instrument does. This file is compiled without fused or reordered
// arithmetic: the voice depends on it.
#include "morphine.hpp"
#include "morphine/voices.hpp"
#include "core.hpp"
#include "habits.hpp"
#include "vault_rom.hpp"
#include "walk.h"
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <new>
#include <thread>
namespace amalthea {
namespace {
constexpr double Sr = 44100;
uint32_t mix32(uint32_t h) { h ^= h >> 16; h *= 0x85ebca6bu; h ^= h >> 13; h *= 0xc2b2ae35u; h ^= h >> 16; return h; }

// ---------------------------------------------------------------- the waves
constexpr size_t WaveSamples = size_t(MorphineWaves) << 19, FileHead = 0x1e00, FileBytes = 67116544;
static_assert(FileHead + WaveSamples * 2 == FileBytes, "a header, then 64 tables of a megabyte");
std::atomic<int16_t *> mine{nullptr};   // the waves read here
std::atomic<int> state{-1};   // -1: never asked for
std::atomic<int64_t> askedAt{0};
int64_t seconds() { return std::chrono::duration_cast<std::chrono::seconds>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
std::string wavesPath() { return vaultRomFolder("MORPHINE", "MORPHINE_WAVES") + "/SystemCore.bin"; }
bool onCard() { std::error_code ec; return std::filesystem::file_size(wavesPath(), ec) == FileBytes && !ec; }
void readWaves() {
  int16_t *to = nullptr; bool ok = false;
  if (onCard()) if (FILE *in = std::fopen(wavesPath().c_str(), "rb")) {
    to = new (std::nothrow) int16_t[WaveSamples];
    ok = to && std::fseek(in, long(FileHead), SEEK_SET) == 0;
    for (size_t at = 0; ok && at < WaveSamples; at += 1u << 19) ok = std::fread(to + at, 2, 1u << 19, in) == 1u << 19;
    std::fclose(in);
  }
  if (ok) { mine.store(to);mor::wavesNow.store(to, std::memory_order_release); } else delete[] to;   // (they stay until morphineRest: every row reads them)
  state.store(ok ? MwReady : MwMissing, std::memory_order_release);
}

// ---------------------------------------------------------------- 32 kHz to 44.1: 441 places between two samples
constexpr int Taps = 48, Up = 441, Down = 320;
struct Rise {
  float k[Up][Taps];
  Rise() {
    auto bessel = [](double x) { double sum = 1, t = 1; for (int i = 1; i < 40; ++i) { t *= x / (2 * i); sum += t * t; } return sum; };
    const double Pi = 3.141592653589793, beta = 7, cut = .945;   // (15.1 kHz)
    for (int p = 0; p < Up; ++p) {
      double sum = 0, row[Taps];
      for (int i = 0; i < Taps; ++i) {
        const double x = i - (Taps / 2 - 1) - p / double(Up), w = x / (Taps / 2), a = Pi * cut * x;
        row[i] = (std::fabs(a) < 1e-9 ? 1 : std::sin(a) / a) * (std::fabs(w) < 1 ? bessel(beta * std::sqrt(1 - w * w)) : 0); sum += row[i];
      }
      for (int i = 0; i < Taps; ++i) k[p][i] = float(row[i] / sum);
    }
  }
};
const Rise &rising() { static const Rise r; return r; }   // (made with the first voice, never by the audio)
} // namespace

int morphineWaves() {
  int now = state.load(std::memory_order_acquire);
  if (now == MwReady || now == MwLoading) return now;
  if (now == MwMissing && seconds() - askedAt.load() < 4) return now;   // (a card put in later is found)
  if (state.compare_exchange_strong(now, MwLoading)) { askedAt.store(seconds()); try { std::thread(readWaves).detach(); } catch (...) { state.store(MwMissing); return MwMissing; } }
  return now == MwMissing ? MwMissing : MwLoading;
}
bool morphineRest() {
  const int now = state.load(std::memory_order_acquire);
  if (now == MwLoading) return false;
  if (int16_t *was = mine.exchange(nullptr)) {
    if (now == MwReady && mor::wavesNow.load() == was) { mor::wavesNow.store(nullptr);state.store(-1); }
    delete[] was;
  }
  return true;
}
bool morphineReady() { return state.load(std::memory_order_acquire) == MwReady; }
bool morphineThere() { return state.load(std::memory_order_acquire) == MwReady || onCard(); }
void morphineUseWaves(const int16_t *w) { mor::wavesNow.store(w, std::memory_order_release); state.store(w ? MwReady : MwMissing, std::memory_order_release); }
const int16_t *morphineWave(int w, int frame) { const int16_t *t = mor::tb().table(w); return t ? t + size_t(std::clamp(frame, 0, 255)) * 2048 : nullptr; }

// How loud one hard hit is, by its loudest twentieth of a second, the low end counted for less, and its peak.
bool morphineLoudness(const MorphinePatch &p, float &loud, float &peak) {
  loud = peak = 0;
  if (state.load(std::memory_order_acquire) != MwReady) return false;
  auto t = std::make_unique<mor::Track>();
  t->patch(p.v.data(), mix32(p.seed) | 1); t->note(60, 110);
  float sum[8]{}, low = 0; const int most = p.v[MqAttack] > 40 ? 600 : 300;   // (0.6 s; a slow one 1.2)
  for (int b = 0; b < most; ++b) {
    float l[mor::N]{}, r[mor::N]{}, e = 0;
    t->block(l, r);
    for (int i = 0; i < mor::N; ++i) { const float x = .5f * (l[i] + r[i]); low += .027f * (x - low); const float y = x - .85f * low; e += y * y; peak = std::max(peak, std::fabs(x)); }
    sum[(b / 3) % 8] = b % 3 ? sum[(b / 3) % 8] + e : e;
    float all = 0; for (float q : sum) all += q;
    loud = std::max(loud, std::sqrt(all / (24 * mor::N)));
    if (b > 40 && t->voice && !t->voice->active()) break;
  }
  if (!std::isfinite(loud) || !std::isfinite(peak)) loud = peak = 0;
  return true;
}

struct MorphineCore {
  static constexpr int Room = 1024;
  struct Hit { double at = 0; int8_t slot = -1; float velocity = 1; };
  mor::Track track;
  std::array<int16_t, MorphineValues> given{};   // the patch the track has
  uint32_t givenSeed = 0; bool any = false;
  float in[2][Room]{}; int read = 0, filled = Taps - 1, phase = 0;
  Hit pending[32]; int pendingN = 0;
  Hit late; bool isLate = false;                 // a hit that fell in a block already made: the next one's
  double gate = -1;                              // frames until the note is let go (< 0: none)
  long long lastStep = -(1LL << 62); double lastStepLen = 0;
  uint32_t seenTrigger = 0; bool triggerSeen = false;
  FeelTurns turns; uint32_t turnsOf = 0;
  AmaltheaWalk walk{}; int walkDirection = -1; uint32_t walkSeed = 0;
};
MorphineVoice::MorphineVoice() : core(std::make_unique<MorphineCore>()) { rising(); }
MorphineVoice::~MorphineVoice() = default;

void MorphineVoice::render(const MorphinePatch &p0, const MorphineCtx &c, float *out, int n) {
  auto &m = *core;
  n = std::min(n, 512); sig.hits = 0;
  MorphinePatch p = p0;
  morphineMacro(p, c.macro);
  if (!m.any || m.givenSeed != p.seed || !std::equal(m.given.begin(), m.given.end(), p.v.begin())) {
    if (m.givenSeed != p.seed) m.track.random.seed = mix32(p.seed ^ 0x2f6e2b1u) | 1;   // (each row its own noise)
    std::copy_n(p.v.begin(), MorphineValues, m.given.begin()); m.givenSeed = p.seed; m.any = true;
    m.track.patch(m.given.data(), mix32(p.seed) | 1);
  }
  const int len = morphineLength(p);
  const float gateSteps = morphineGateSteps(p.v[MqGate]);

  // ---- the clock: this render's hits (a ratchet's later ones wait in `pending`)
  using Hit = MorphineCore::Hit;
  struct Ev { int at; Hit h; } ev[34]; int evN = 0;
  auto add = [&](double t, double from, const Hit &h) {
    if (t < from + n) { if (evN < 32) ev[evN++] = {std::clamp(int(t - from), 0, n - 1), h}; }
    else if (m.pendingN < 32) { m.pending[m.pendingN] = h; m.pending[m.pendingN++].at = t; }
  };
  if (m.isLate) { m.isLate = false; ev[evN++] = {0, m.late}; }
  const bool clocked = c.running && c.frame >= 0;
  double stepLen = 60.0 / std::max(1.f, c.bpm) / 4.0 * Sr;
  view.length = len;
  if (m.turnsOf != p.seed) { m.turnsOf = p.seed; m.turns = FeelTurns{}; m.turns.r = mix32(p.seed) | 1; }
  if (c.direction != m.walkDirection || m.walkSeed != p.seed || !clocked) { amalthea_walk_start(&m.walk, p.seed ^ 0x51ed27u); m.walkDirection = c.direction; m.walkSeed = p.seed; }
  if (clocked) {
    const double from = c.frame, to = from + n;
    const float ratio = morphineClockRatio(p.v[MqClock]); stepLen /= ratio;
    const double swing = ratio == 1 || ratio == .5f ? std::clamp(c.swing, 0.f, .9f) * .5 * stepLen : 0;
    const long long never = -(1LL << 62), some = -(1LL << 61);
    if (c.rewind) { m.lastStep = never; m.pendingN = 0; }
    if (m.lastStep > some && m.lastStepLen > 0 && stepLen != m.lastStepLen) m.lastStep = (long long)std::floor(double(m.lastStep) * m.lastStepLen / stepLen + 1e-6);
    m.lastStepLen = stepLen;
    if (m.lastStep > some && double(m.lastStep) * stepLen > to + stepLen) { m.lastStep = never; m.pendingN = 0; }   // (the transport went back)
    for (int i = 0; i < m.pendingN;) {
      if (m.pending[i].at < to) { const Hit q = m.pending[i]; m.pending[i] = m.pending[--m.pendingN]; if (q.at >= from - 1 && evN < 32) ev[evN++] = {std::clamp(int(q.at - from), 0, n - 1), q}; }
      else ++i;
    }
    for (long long st = (long long)std::floor((from - swing) / stepLen) - 1; double(st) * stepLen < to; ++st) {
      const double t = double(st) * stepLen + ((st & 1) ? swing : 0.0);
      if (t < from || t >= to || st <= m.lastStep) continue;
      m.lastStep = st;
      const int at = c.direction == 0 ? int(((st % len) + len) % len) : std::clamp(amalthea_walk_next(&m.walk, c.direction, len), 0, len - 1);
      view.step = at;
      long long play[2]; double later[2];
      const int plays = m.turns.map(st, len, c.complexity, play, later);
      for (int k = 0; k < plays; ++k) {
        const int slot = int(((at + (play[k] - st)) % len + len) % len);
        const auto &s = morphineStepAt(p, slot);
        bool on = morphinePlays(p, slot), fill = false; float vel = s.accent ? 1.f : .72f;
        if (c.complexity > 0) {
          const bool now = m.turns.flip(on, c.complexity, 0); fill = !k && m.turns.fill(st, len, slot, c.complexity);
          if (!on && (now || fill)) vel = fill ? .8f : .45f;
          on = now || fill;
        }
        if (!on) continue;
        view.step = slot;
        Hit h; h.slot = int8_t(slot); h.velocity = swellHit(p.seed, double(st) + later[k], vel, c.swell);
        const double tk = t + later[k] * stepLen; const int times = m.turns.repeats(c.ratchet, fill);
        for (int j = 0; j < times; ++j) { Hit q = h; if (j) q.velocity *= .8f; add(tk + j * stepLen / times, from, q); }
      }
    }
  } else { m.lastStep = -(1LL << 62); m.pendingN = 0; view.step = -1; if (m.gate < 0 && morphineTonal(p)) m.gate = 0; }   // (stopped: an open note is let go)
  if (!m.triggerSeen) { m.triggerSeen = true; m.seenTrigger = c.trigger; }
  else if (c.trigger != m.seenTrigger) { m.seenTrigger = c.trigger; if (evN < 33) ev[evN++] = {0, Hit{}}; }
  std::stable_sort(ev, ev + evN, [](const Ev &a, const Ev &b) { return a.at < b.at; });
  if (c.hush) evN = 0;   // (GATE)

  auto strike = [&](const Hit &h, int f) {
    int key = 60 + c.transpose + int(std::lround(c.macro[2] * 12)) + (h.slot >= 0 ? morphineStepAt(p, h.slot).note : 0);
    if (morphineTonal(p)) {   // what it sounds, in the session's key
      const uint16_t mask = scaleMask(c.scale); const int off = p.v[MqNote] - 60;
      for (int d = 0; d < 12; ++d) {
        if (mask & (1 << (((key + off - c.root - d) % 12 + 12) % 12))) { key -= d; break; }
        if (mask & (1 << (((key + off - c.root + d) % 12 + 12) % 12))) { key += d; break; }
      }
    }
    m.track.note(std::clamp(key, 0, 127), std::clamp(int(std::lround(h.velocity * 127)), 1, 127));
    m.gate = gateSteps > 0 ? gateSteps * stepLen : h.slot < 0 && morphineTonal(p) ? stepLen * 4 : -1;
    if (gateSteps > 0 || m.gate > 0) m.gate = std::max(m.gate, 400.0);
    view.trigLed = 1; view.since = 0;
    if (sig.hits < 16) { sig.at[size_t(sig.hits)] = std::max(0.0, c.frame) + f; sig.velocity[size_t(sig.hits)] = h.velocity; ++sig.hits; }
  };

  const Rise &rise = rising();
  float peak = 0; int e = 0, letGo = 0;
  for (int f = 0; f < n; ++f) {
    while (m.read + Taps > m.filled) {   // a block of the voice: what falls in it begins with it
      if (m.filled + mor::N > MorphineCore::Room) {
        for (auto &x : m.in) std::copy(x + m.read, x + m.filled, x);
        m.filled -= m.read; m.read = 0;
      }
      if (m.gate >= 0) { m.gate -= f - letGo; letGo = f; if (m.gate <= 0) { m.track.release(); m.gate = -1; } }
      int newest = -1; while (e < evN && ev[e].at <= f + 44) newest = e++;
      if (newest >= 0) strike(ev[newest].h, ev[newest].at);
      std::fill(m.in[0] + m.filled, m.in[0] + m.filled + mor::N, 0.f); std::fill(m.in[1] + m.filled, m.in[1] + m.filled + mor::N, 0.f);
      m.track.block(m.in[0] + m.filled, m.in[1] + m.filled);
      m.filled += mor::N;
    }
    const float *k = rise.k[m.phase], *a = m.in[0] + m.read, *b = m.in[1] + m.read;
    float x[4]{}, y[4]{};
    for (int i = 0; i < Taps; i += 4) for (int j = 0; j < 4; ++j) { x[j] += k[i + j] * a[i + j]; y[j] += k[i + j] * b[i + j]; }
    out[f * 2] = x[0] + x[1] + x[2] + x[3]; out[f * 2 + 1] = y[0] + y[1] + y[2] + y[3];
    peak = std::max(peak, std::max(std::fabs(out[f * 2]), std::fabs(out[f * 2 + 1])));
    m.phase += Down; if (m.phase >= Up) { m.phase -= Up; ++m.read; }
  }
  if (m.gate >= 0) m.gate = std::max(0.0, m.gate - (n - letGo));
  if (e < evN) { m.late = ev[evN - 1].h; m.isLate = true; }
  if (!std::isfinite(peak) || peak > 64) {   // (a voice gone astray: made anew, silent)
    m.~MorphineCore(); new (&m) MorphineCore; std::fill(out, out + n * 2, 0.f); peak = 0;
  }
  view.amp = std::max(peak, view.amp * .9f); view.trigLed *= .8f; view.since += float(n / Sr);
  sig.level = std::max(peak, sig.level * .9f); sig.env = std::min(1.f, view.amp * 1.5f);
  for (int i = 0; i < MorphineLoopMax; ++i) view.steps[size_t(i)] = int8_t(i < len && morphinePlays(p, i) ? 1 + morphineStepAt(p, i).accent : 0);
  if (!clocked || view.step >= len) view.step = -1;
}

// ---------------------------------------------------------------- one voice for a host's notes
namespace {
struct NoteVoice {
  static constexpr int Room = 192;
  mor::Track track;
  std::array<int16_t, MorphineValues> given{};
  uint32_t seed = 0, turn = 0; bool any = false, still = true, letGo = false;   // letGo: let go before it had begun
  float in[2][Room]{}; int read = 0, filled = Taps - 1, phase = 0, quiet = 0;
};
static_assert(sizeof(NoteVoice) <= MorphineNoteBytes && alignof(NoteVoice) <= 16, "it fits its place");
NoteVoice &noteVoice(void *at) { return *static_cast<NoteVoice *>(at); }
} // namespace
void morphineNoteReset(void *at) { rising(); new (at) NoteVoice; }   // (what was there owned nothing: it is only left)
void morphineNoteTurn(void *at, uint32_t turn) { noteVoice(at).turn = turn; }
void morphineNoteOn(void *at, const std::array<int16_t, MorphineValues> &v, uint32_t seed, int key, int velocity) {
  auto &m = noteVoice(at);
  if (!morphineReady()) return;
  if (!m.any || m.seed != seed || m.given != v) {
    if (!m.any || m.seed != seed) m.track.random.seed = mix32(seed ^ 0x2f6e2b1u ^ m.turn * 0x9e3779b9u) | 1;
    m.given = v; m.seed = seed; m.any = true;
    m.track.patch(m.given.data(), mix32(seed ^ m.turn * 0x85ebca6bu) | 1);
  }
  m.track.note(std::clamp(key, 0, 127), std::clamp(velocity, 1, 127));
  m.still = m.letGo = false; m.quiet = 0;
}
void morphineNoteOff(void *at) { auto &m = noteVoice(at); if (m.track.wait) m.letGo = true; else m.track.release(); }   // (still fading the last note: once this one has begun)
bool morphineNoteRender(void *at, float *l, float *r, int n) {
  auto &m = noteVoice(at);
  if (m.still) { std::fill(l, l + n, 0.f); std::fill(r, r + n, 0.f); return false; }
  const Rise &rise = rising();
  bool astray = false;
  for (int f = 0; f < n; ++f) {
    while (m.read + Taps > m.filled) {
      if (m.filled + mor::N > NoteVoice::Room) {
        for (auto &x : m.in) std::copy(x + m.read, x + m.filled, x);
        m.filled -= m.read; m.read = 0;
      }
      float *a = m.in[0] + m.filled, *b = m.in[1] + m.filled;
      std::fill(a, a + mor::N, 0.f); std::fill(b, b + mor::N, 0.f);
      m.track.block(a, b);
      if (m.letGo && !m.track.wait) { m.letGo = false; m.track.release(); }
      m.filled += mor::N;
      float peak = 0; for (int i = 0; i < mor::N; ++i) { peak = std::max(peak, std::max(std::fabs(a[i]), std::fabs(b[i]))); astray |= !std::isfinite(a[i] + b[i]); }
      astray |= peak > 64;
      const bool sounds = (m.track.voice && m.track.voice->active()) || m.track.wait;
      m.quiet = sounds ? 0 : peak > 1e-5f ? m.quiet + 1 : m.quiet + 25;   // (the filter rings on: a second at most)
    }
    const float *k = rise.k[m.phase], *a = m.in[0] + m.read, *b = m.in[1] + m.read;
    float x[4]{}, y[4]{};
    for (int i = 0; i < Taps; i += 4) for (int j = 0; j < 4; ++j) { x[j] += k[i + j] * a[i + j]; y[j] += k[i + j] * b[i + j]; }
    l[f] = x[0] + x[1] + x[2] + x[3]; r[f] = y[0] + y[1] + y[2] + y[3];
    m.phase += Down; if (m.phase >= Up) { m.phase -= Up; ++m.read; }
  }
  if (astray) { const uint32_t turn = m.turn; morphineNoteReset(at); morphineNoteTurn(at, turn + 1); std::fill(l, l + n, 0.f); std::fill(r, r + n, 0.f); return false; }
  if (m.quiet >= 500) m.still = true;   // (its last samples are out by then)
  return !m.still;
}
} // namespace amalthea
